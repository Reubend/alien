# [Alien pure view (python) | 149 fns, 0 structs | 18 effectful]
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
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Up-front program validation (parity with the compiler's xa-check-no-internal-ops): the whole program is walked
# before anything runs, so malformed special-form shapes (let/case/cond/lambda/... anywhere in a body, reachable or not),
# duplicate else clauses and forbidden internal compiler names are rejected exactly like the compilers do.
# Returns proper list length or -1 for improper tails during up-front AST validation.
def xae_pv_plen(xs, n):
    if pairp(xs):
        return xae_pv_plen(tail(xs), (n + 1))
    elif (xs is None):
        return n
    else:
        return -1

# String-equality membership check over small fixed keyword and internal-op lists.
def xae_pv_member(s: str, names: XaeStrList) -> bool:
    return xae_list_any_p((lambda nm: al_equal(s, nm)), names)

# Recognizes compiler-internal __xa_* operator names forbidden in user code.
def xae_pv_internal_op_p(hn):
    return xae_pv_member(hn, [
        "__xa_raw_f64_struct",
        "__xa_raw_f64_ref",
        "__xa_raw_i64_struct",
        "__xa_raw_i64_ref",
        "__xa_recv_stash_take",
        "__xa_recv_stash_put",
        "__xa_recv_deadline",
        "__xa_recv_mbox_raw",
        "__xa_uniq",
        "__xa_while",
        "__xa_setq",
        "__xa_str_range_to_sym",
        "__xa_map_get_str_range",
        "__xa_mod_priv_meta",
        "__xa_mod_top",
        "__xa_contract_fail",
        "__xa_contract_nonnegative",
        "__xa_str_range_eq",
        "__xa_str_range_to_str",
        "__xa_slice_chk",
        "__xa_struct_meta",
        "__xa_data_meta",
        "__xa_par_run",
        "__xa_future",
        "__xa_par_vec",
        "__xa_par_ref"
    ])

# Checks whether a symbol name carries the reserved __xa_ compiler prefix.
def xae_pv_xa_pfx_p(s):
    return (al_bool((al_len(s) >= 5)) and al_equal(al_sub(string_downcase(s), 0, 5), "__xa_"))

# Checks whether a symbol name carries the __xa_licm_ loop-invariant code motion prefix allowed in let/setq.
def xae_pv_licm_pfx_p(s):
    return (al_bool((al_len(s) >= 10)) and al_equal(al_sub(string_downcase(s), 0, 10), "__xa_licm_"))

# Rejects forbidden internal names (__xa_*, __xae_b_*, __xam_*, quote, __xa_vec_lit) in binder positions.
def xae_pv_bad_bind_p(s, allow_licm):
    low = string_downcase(s)
    if (al_equal(low, "quote") or al_equal(low, "__xa_vec_lit")):
        return True
    elif al_truthy(xae_pv_internal_op_p(low)):
        return True
    elif al_truthy(xae_mac_xam_pfx_p(low)):
        return True
    elif ((al_len(low) >= 8) and al_equal(al_sub(low, 0, 8), "__xae_b_")):
        return True
    elif al_truthy(xae_pv_xa_pfx_p(low)):
        if al_truthy(allow_licm):
            return al_bool((xae_pv_licm_pfx_p(low) is None))
        else:
            return True
    else:
        return None

# Rejects forbidden internal compiler symbols appearing in expression value positions.
def xae_pv_bad_val_sym_p(s):
    low = string_downcase(s)
    return (
        True
        if al_equal(low, "__xa_vec_lit")
        else al_or(
            xae_pv_internal_op_p(low),
            lambda: al_or(
                xae_mac_xam_pfx_p(low),
                lambda: (
                    True
                    if ((al_len(low) >= 8) and al_equal(al_sub(low, 0, 8), "__xae_b_"))
                    else (al_bool((xae_pv_licm_pfx_p(low) is None)) if al_truthy(xae_pv_xa_pfx_p(low)) else None)
                )
            )
        )
    )

# Rejects forbidden internal compiler symbols in call-head position (permitting __xa_vec_lit and shielded hygienic builtin aliases).
def xae_pv_bad_op_head_p(s):
    low = string_downcase(s)
    return al_or(
        xae_pv_internal_op_p(low),
        lambda: al_or(
            xae_mac_xam_pfx_p(low),
            lambda: (
                True
                if ((al_len(low) >= 8) and al_equal(al_sub(low, 0, 8), "__xae_b_"))
                else (
                    (
                        al_bool((not al_equal(low, "__xa_vec_lit"))) and
                        al_bool((xae_shielded_bi_alias_name(low) is None))
                    )
                    if al_truthy(xae_pv_xa_pfx_p(low))
                    else None
                )
            )
        )
    )

# Raises the compiler-parity error for forbidden internal compiler operators in user code.
def xae_pv_forbid(s):
    return xae_raise(("Forbidden internal compiler op in user code: " + s))

# Recognizes case default clause heads else and t for duplicate-else detection.
def xae_pv_case_else_p(hd):
    if (symbolp(hd) is None):
        return None
    else:
        nm = str(hd)
        return (al_equal(nm, "else") or al_equal(nm, "t"))

# Identifies special forms whose argument list shape is validated up front before execution.
def xae_pv_shape_special_p(hn):
    return xae_pv_member(hn, [
        "if",
        "let",
        "par-let",
        "let*",
        "quote",
        "setq",
        "while",
        "lambda",
        "bind",
        "mv-let",
        "case",
        "cond",
        "defvar",
        "match",
        "recv-match",
        "if-some",
        "when-some",
        "if-match",
        "when-match",
        "def",
        "defun",
        "def-",
        "defun-local",
        "return-val",
        "progn",
        "and",
        "or",
        "with-arena",
        "catch-return",
        "values",
        "future",
        "->>"
    ])

# Validates that every let/par-let/let* binding entry is a proper 2-element (lhs init) pair.
def xae_pv_shape_let_bnds(bnds, hn):
    if (bnds is None):
        return True
    elif (pairp(bnds) is None):
        return xae_raise(("Malformed " + hn + " bindings list"))
    else:
        b = head(bnds)
        n = (xae_pv_plen(b, 0) if pairp(b) else -1)
        if (al_equal(n, 2) and
            (al_bool((head(b) is None)) is None) and
            (symbolp(head(b)) or (pairp(head(b)) and symbolp(head(head(b)))))):
            return xae_pv_shape_let_bnds(tail(bnds), hn)
        else:
            return xae_raise(("Invalid " + hn + " binding: " + xae_format_sexp(b)))

# Validates that a parameter/binder list is a proper list of non-nil symbols or (name ...) pairs.
def xae_pv_shape_params(ps):
    if (ps is None):
        return True
    elif (pairp(ps) is None):
        return xae_raise("Malformed argument list")
    else:
        p = head(ps)
        if ((symbolp(p) and (al_bool((p is None)) is None)) or (pairp(p) and symbolp(head(p)))):
            return xae_pv_shape_params(tail(ps))
        else:
            return xae_raise("Malformed argument list")

# Validates lambda binders (bare non-nil symbol, 2-elem (sym Type), or 3-elem (sym Type pred)) while rejecting top-level ! unique types.
def xae_pv_shape_lambda_params(ps):
    if (ps is None):
        return True
    elif (pairp(ps) is None):
        return xae_raise("Malformed argument list")
    else:
        p = head(ps)
        if (symbolp(p) and (not (p is None))):
            if al_equal(string_downcase(str(p)), "&rest"):
                return xae_pv_shape_lambda_bind_params(tail(ps))
            else:
                return xae_pv_shape_lambda_params(tail(ps))
        elif (pairp(p) and
            symbolp(head(p)) and
            (not (head(p) is None)) and
            pairp(tail(p)) and
            ((tail(tail(p)) is None) or
                (pairp(tail(tail(p))) and (tail(tail(tail(p))) is None) and pairp(nth(2, p))))):
            if al_truthy(xae_type_has_top_bang_p(head(tail(p)))):
                return xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind")
            else:
                return xae_pv_shape_lambda_params(tail(ps))
        else:
            return xae_raise("Malformed argument list")

# Validates bind/mv-let binders (bare non-nil symbol or 2-elem (sym Type)) while rejecting top-level ! unique types.
def xae_pv_shape_lambda_bind_params(ps):
    if (ps is None):
        return True
    elif (pairp(ps) is None):
        return xae_raise("Malformed argument list")
    else:
        p = head(ps)
        if (symbolp(p) and (not (p is None))):
            return xae_pv_shape_lambda_bind_params(tail(ps))
        elif (pairp(p) and
            symbolp(head(p)) and
            (not (head(p) is None)) and
            pairp(tail(p)) and
            (tail(tail(p)) is None)):
            if al_truthy(xae_type_has_top_bang_p(head(tail(p)))):
                return xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind")
            else:
                return xae_pv_shape_lambda_bind_params(tail(ps))
        else:
            return xae_raise("Malformed argument list")

# Validates case clause shapes, proper datum lists, and rejects duplicate else/t clauses.
def xae_pv_shape_case_cls(cls, seen):
    if (cls is None):
        return True
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            return xae_raise("Malformed case clauses")
        elif (xae_pv_plen(cl, 0) < 1):
            return xae_raise("Malformed case clauses")
        elif (pairp(head(cl)) and (xae_pv_plen(head(cl), 0) < 0)):
            return xae_raise("Malformed case datum list")
        elif al_truthy(xae_pv_case_else_p(head(cl))):
            if al_truthy(seen):
                return xae_raise("Duplicate else clause in case")
            else:
                return xae_pv_shape_case_cls(tail(cls), True)
        else:
            return xae_pv_shape_case_cls(tail(cls), seen)

# Validates that every cond clause is a non-empty proper list.
def xae_pv_shape_cond_cls(cls):
    if (cls is None):
        return True
    else:
        cl = head(cls)
        if (cl is None):
            return xae_raise("Empty cond clause")
        elif (xae_pv_plen(cl, 0) < 1):
            return xae_raise("Malformed cond clauses")
        else:
            return xae_pv_shape_cond_cls(tail(cls))

# Validates that every match clause is a non-empty proper list.
def xae_pv_shape_match_cls(cls):
    if (cls is None):
        return True
    elif (xae_pv_plen(head(cls), 0) < 1):
        return xae_raise("Malformed match clauses")
    elif (symbolp(head(head(cls))) and
        (not (head(head(cls)) is None)) and
        al_equal(string_downcase(str(head(head(cls)))), "quote")):
        return xae_pv_forbid("quote")
    else:
        return xae_pv_shape_match_cls(tail(cls))

# Validates arity and sub-clause structure for case, cond, defvar, match, recv-match, def*, return-val, future, and ->>.
def xae_pv_shape_form_b(hn, args, n):
    if al_equal(hn, "case"):
        if (n < 1):
            return xae_raise("case requires a key expression")
        else:
            return xae_pv_shape_case_cls(tail(args), None)
    elif al_equal(hn, "cond"):
        return xae_pv_shape_cond_cls(args)
    elif al_equal(hn, "defvar"):
        if (al_equal(n, 2) and symbolp(head(args)) and (al_bool((head(args) is None)) is None)):
            return True
        else:
            return xae_raise("defvar requires name and value")
    elif al_equal(hn, "match"):
        if (n < 1):
            return xae_raise("match requires a scrutinee expression")
        else:
            return xae_pv_shape_match_cls(tail(args))
    elif al_equal(hn, "recv-match"):
        if (n < 1):
            return xae_raise("recv-match: expected at least one clause")
        else:
            return xae_pv_shape_match_cls(args)
    elif (al_equal(hn, "if-some") or al_equal(hn, "when-some")):
        xae_t18_parse_some(hn, args)
        return True
    elif (al_equal(hn, "if-match") or al_equal(hn, "when-match")):
        xae_t18_parse_ifmatch(hn, args)
        return True
    elif (al_equal(hn, "def") or
        al_equal(hn, "defun") or
        al_equal(hn, "def-") or
        al_equal(hn, "defun-local")):
        if (n < 3):
            return xae_raise("defun requires name, params, and body")
        else:
            _h = xae_parse_fn_hdr(head(args))
            return xae_pv_shape_params(nth(1, args))
    elif al_equal(hn, "return-val"):
        if (n > 1):
            return xae_raise("return-val expects at most 1 arg")
        else:
            return True
    elif al_equal(hn, "future"):
        if al_equal(n, 1):
            return True
        else:
            return xae_raise("future expects 1 arg")
    elif al_equal(hn, "->>"):
        if (n < 1):
            return xae_raise("Syntax error: ->> requires at least 1 argument")
        else:
            return xae_thread_validate_steps(tail(args))
    else:
        return True

# Validates arity and binder structure for if, let*, quote, setq, while, lambda, and bind/mv-let.
def xae_pv_shape_form_a(hn, args, n):
    if al_equal(hn, "if"):
        if ((n < 2) or (n > 3)):
            return xae_raise("Malformed if")
        else:
            return True
    elif (al_equal(hn, "let") or al_equal(hn, "par-let") or al_equal(hn, "let*")):
        if (n < 2):
            return xae_raise(("Malformed " + hn))
        else:
            return xae_pv_shape_let_bnds(head(args), hn)
    elif al_equal(hn, "quote"):
        if al_equal(n, 1):
            return True
        else:
            return xae_raise("quote expects 1 arg")
    elif al_equal(hn, "setq"):
        if (al_equal(n, 2) is None):
            return xae_raise("Malformed setq")
        elif (symbolp(head(args)) and (al_bool((head(args) is None)) is None)):
            return True
        else:
            return xae_raise(("setq target must be symbol: " + xae_format_sexp(head(args))))
    elif al_equal(hn, "while"):
        if (n < 1):
            return xae_raise("Malformed while")
        else:
            return True
    elif al_equal(hn, "lambda"):
        if (n < 2):
            return xae_raise("lambda requires params and body")
        else:
            _p = xae_pv_shape_lambda_params(head(args))
            after = tail(args)
            has_ret = (pairp(after) and (symbolp(head(after)) and al_equal(string_downcase(str(head(after))), "->")))
            if al_truthy(has_ret):
                if (n < 4):
                    return xae_raise("lambda -> requires return type and body")
                elif al_truthy(xae_type_has_top_bang_p(head(tail(after)))):
                    return xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind")
                else:
                    return True
            else:
                return True
    elif (al_equal(hn, "bind") or al_equal(hn, "mv-let")):
        if (n < 3):
            return xae_raise("mv-let requires vars, producer, and body")
        else:
            return xae_pv_shape_lambda_bind_params(head(args))
    else:
        return xae_pv_shape_form_b(hn, args, n)

# Rejects impure setq/while/defvar up front and delegates remaining special-form shape checks.
def xae_pv_shape_form(hn, args):
    if (al_equal(hn, "setq") or al_equal(hn, "while") or al_equal(hn, "defvar")):
        return xae_raise(("Pure error: Alien is strictly pure; " + hn + " is not supported"))
    else:
        return xae_pv_shape_form_c(hn, args)

# Verifies proper argument lists on recognized special forms before dispatching shape validation.
def xae_pv_shape_form_c(hn, args):
    if al_truthy(xae_pv_shape_special_p(hn)):
        n = xae_pv_plen(args, 0)
        if (n < 0):
            return xae_raise(("Malformed " + hn + ": improper argument list"))
        else:
            return xae_pv_shape_form_a(hn, args, n)
    else:
        return True

# declarations (type names, binder heads, and vector literals inside refinement predicates): every symbol is checked
# as a binder name, skipping quoted payloads (a normalized `(quote <f64>)` literal and a Wave-T12 singleton symbol type).
def xae_pv_decl(d):
    if symbolp(d):
        if al_truthy(xae_pv_bad_bind_p(str(d), None)):
            return xae_pv_forbid(str(d))
        else:
            return True
    elif vecp(d):
        return xae_pv_decl_vec(d, 0, al_len(d))
    elif (pairp(d) and al_eq(head(d), sym("quote")) and pairp(tail(d)) and (tail(tail(d)) is None)):
        return True
    elif pairp(d):
        return xae_pv_decl_list(d)
    else:
        return True

# Walks elements of a vector literal inside a declaration with xae-pv-decl.
def xae_pv_decl_vec(v, i: int, n: int):
    if (i >= n):
        return True
    else:
        _a = xae_pv_decl(al_at(v, i))
        return xae_pv_decl_vec(v, al_wrap((i + 1)), n)

# Walks a declaration list or dotted pair validating every symbol with xae-pv-decl.
def xae_pv_decl_list(d):
    if pairp(d):
        _a = xae_pv_decl(head(d))
        return xae_pv_decl_list(tail(d))
    elif (d is None):
        return True
    else:
        return xae_pv_decl(d)

# Recursively runs up-front program validation over every expression in a list.
def xae_pv_exprs(xs, istop):
    if pairp(xs):
        _a = xae_pv_expr(head(xs), istop)
        return xae_pv_exprs(tail(xs), istop)
    elif (xs is None):
        return True
    else:
        return xae_pv_expr(xs, istop)

# Validates only the body expressions of case/match clauses (skipping literal keys/patterns).
def xae_pv_clauses_bodies(cls):
    if pairp(cls):
        cl = head(cls)
        _a = (xae_pv_exprs(tail(cl), None) if pairp(cl) else xae_pv_expr(cl, None))
        return xae_pv_clauses_bodies(tail(cls))
    else:
        return True

# Validates both test and body expressions of every cond clause.
def xae_pv_clauses_all(cls):
    if pairp(cls):
        cl = head(cls)
        _a = (xae_pv_exprs(cl, None) if pairp(cl) else xae_pv_expr(cl, None))
        return xae_pv_clauses_all(tail(cls))
    else:
        return True

# Validates recv-match clause timeouts (:after), guards (:when), and bodies while skipping pattern heads.
def xae_pv_recv_clauses(cls):
    if pairp(cls):
        cl = head(cls)
        _a = (
            xae_pv_expr(cl, None)
            if (pairp(cl) is None)
            else (
                lambda pat:
                    (
                        (lambda _b: xae_pv_exprs(tail(cl), None))(xae_pv_exprs(tail(pat), None))
                        if (pairp(pat) and symbolp(head(pat)) and al_equal(string_downcase(str(head(pat))), ":after"))
                        else (
                            lambda rest:
                                xae_pv_exprs((
                                    tail(rest)
                                    if (pairp(rest) and symbolp(head(rest)) and al_equal(string_downcase(str(head(rest))), ":when"))
                                    else rest
                                ), None)
                        )(tail(cl))
                    )
            )(head(cl))
        )
        return xae_pv_recv_clauses(tail(cls))
    else:
        return True

# Validates let/par-let/let* binding names against forbidden internal symbols and checks initializer expressions.
def xae_pv_let_bnds(bnds):
    if pairp(bnds):
        b = head(bnds)
        _a = ((
            lambda v:
                (
                    lambda _n:
                        xae_pv_exprs(tail(b), None)
                )(((xae_pv_forbid(str(v)) if al_truthy(xae_pv_bad_bind_p(str(v), True)) else True) if symbolp(v) else ((
                        lambda _h:
                            xae_pv_decl_list(tail(v))
                    )((xae_pv_forbid(str(head(v))) if al_truthy(xae_pv_bad_bind_p(str(head(v)), True)) else True)) if (pairp(v) and symbolp(head(v))) else (xae_pv_decl(v) if pairp(v) else True))))
        )(head(b)) if pairp(b) else (xae_pv_forbid(str(b)) if (symbolp(b) and al_truthy(xae_pv_bad_bind_p(str(b), True))) else True))
        return xae_pv_let_bnds(tail(bnds))
    else:
        return True

# Validates lambda/mv-let/bind/export binder lists against forbidden internal symbols.
def xae_pv_syms_or_exprs(xs, allow_licm):
    if (xs is None):
        return True
    elif (pairp(xs) is None):
        if symbolp(xs):
            if al_truthy(xae_pv_bad_bind_p(str(xs), allow_licm)):
                return xae_pv_forbid(str(xs))
            else:
                return True
        else:
            return xae_pv_expr(xs, None)
    else:
        x = head(xs)
        _a = (
            (xae_pv_forbid(str(x)) if al_truthy(xae_pv_bad_bind_p(str(x), allow_licm)) else True)
            if symbolp(x)
            else xae_pv_expr(x, None)
        )
        return xae_pv_syms_or_exprs(tail(xs), allow_licm)

# Validates def/defun typed parameter lists (plain, (name type), or (name type pred)) against forbidden internal names.
def xae_pv_typed_params(ps):
    if (ps is None):
        return True
    elif (pairp(ps) is None):
        if (symbolp(ps) and al_truthy(xae_pv_bad_bind_p(str(ps), None))):
            return xae_pv_forbid(str(ps))
        else:
            return True
    else:
        p = head(ps)
        _a = ((xae_pv_forbid(str(p)) if al_truthy(xae_pv_bad_bind_p(str(p), None)) else True) if symbolp(p) else ((
            lambda _n, _t:
                xae_pv_expr(nth(2, p), None)
        )((
                (xae_pv_forbid(str(head(p))) if al_truthy(xae_pv_bad_bind_p(str(head(p)), None)) else True)
                if symbolp(head(p))
                else xae_pv_decl(head(p))
            ), xae_pv_decl(head(tail(p)))) if (pairp(p) and pairp(tail(p)) and pairp(tail(tail(p))) and (tail(tail(tail(p))) is None)) else (xae_pv_decl(p) if pairp(p) else True)))
        return xae_pv_typed_params(tail(ps))

# Checks whether a def parameter list has valid bare-symbol, (name type), or (name type pred) entries.
def xae_pv_param_list_p(ps):
    if (ps is None):
        return True
    elif (pairp(ps) is None):
        return None
    else:
        p = head(ps)
        if (symbolp(p) or
            (pairp(p) and symbolp(head(p)) and pairp(tail(p)) and (tail(tail(p)) is None)) or
            (pairp(p) and
                symbolp(head(p)) and
                pairp(tail(p)) and
                pairp(tail(tail(p))) and
                (tail(tail(tail(p))) is None))):
            return xae_pv_param_list_p(tail(ps))
        else:
            return None

# Fails closed when user source defines a name inside the `__xat_` namespace the trait lowering owns: such a
# definition would silently take the place of a generated impl helper or specialization. Calls stay legal.
def xae_pv_chk_xat_name(s: str) -> bool:
    low = string_downcase(s)
    if (string_find(low, "__xat_", 0) >= 0):
        return xae_raise(("Trait error: forbidden internal compiler name " + low + ": the __xat_ prefix is reserved for trait lowering"))
    else:
        return True

# Validates a top-level def/defun name (or generic header), parameter list, optional -> return type, and body expressions;
# a dotted parameter entry such as `(x i64 . 3)` gets the compiler frontend scan's improper-list diagnostic.
def xae_pv_def_form(args):
    fn = (xae_def_hdr_name(head(args)) if pairp(args) else None)
    _x = (True if (fn is None) else xae_pv_chk_xat_name(str(fn)))
    if ((not (fn is None)) and pairp(tail(args)) and al_truthy(xae_pv_param_list_p(nth(1, args)))):
        _f = (xae_pv_forbid(str(fn)) if al_truthy(xae_pv_bad_bind_p(str(fn), None)) else True)
        _tp = (xae_pv_decl_list(tail(head(args))) if pairp(head(args)) else True)
        _p = xae_pv_typed_params(nth(1, args))
        rest = tail(tail(args))
        if (pairp(rest) and symbolp(head(rest)) and al_equal(str(head(rest)), "->") and pairp(tail(rest))):
            _r = xae_pv_decl(nth(1, rest))
            return xae_pv_exprs(tail(tail(rest)), None)
        else:
            return xae_pv_exprs(rest, None)
    else:
        _d = (xae_pv_chk_dotted_params(tail(args)) if pairp(args) else True)
        return xae_pv_exprs(args, None)

# Rejects a dotted entry in a proper def parameter list (the head of the forms after the def name) with the compiler's message.
def xae_pv_chk_dotted_params(rest):
    if (pairp(rest) and al_truthy(xae_proper_list_p(head(rest)))):
        return xae_pv_chk_dotted_entries(head(rest))
    else:
        return True

# Walks parameter entries, raising "Malformed expression: improper argument list" at the first improper pair.
def xae_pv_chk_dotted_entries(ps):
    if (not pairp(ps)):
        return True
    elif (pairp(head(ps)) and (not al_truthy(xae_proper_list_p(head(ps))))):
        return xae_raise("Malformed expression: improper argument list")
    else:
        return xae_pv_chk_dotted_entries(tail(ps))

# Body forms of one impl method clause, skipping its `-> Type` return annotation.
def xae_pv_impl_body(after):
    if (pairp(after) and
        symbolp(head(after)) and
        al_equal(string_downcase(str(head(after))), "->") and
        pairp(tail(after))):
        return tail(tail(after))
    else:
        return after

# Validates the executable bodies of every impl method clause up front, like any other top-level code.
def xae_pv_impl_clauses(cls):
    if (not pairp(cls)):
        return True
    else:
        if (pairp(head(cls)) and (xae_pv_plen(head(cls), 0) >= 4)):
            xae_pv_exprs(xae_pv_impl_body(tail(tail(tail(head(cls))))), None)
        else:
            True
        return xae_pv_impl_clauses(tail(cls))

# Up-front validation of a Wave-T9C declaration: a trait block holds signatures and (Wave-T11) default method
# bodies, an impl holds method bodies; every body is validated like any other top-level code.
def xae_pv_trait_form(hn, args):
    if al_equal(hn, "trait"):
        return xae_pv_impl_clauses(xae_pv_def_items(xae_trait_body_items((tail(args) if pairp(args) else None)), None))
    else:
        return xae_pv_impl_clauses(xae_pv_def_items((tail(args) if pairp(args) else None), None))

# The `(def ...)` default-method items of a trait body.
def xae_pv_def_items(xs, acc):
    if (not pairp(xs)):
        return reverse(acc)
    elif (pairp(head(xs)) and al_truthy(xae_impl_def_head_p(head(head(xs))))):
        return xae_pv_def_items(tail(xs), cons(head(xs), acc))
    else:
        return xae_pv_def_items(tail(xs), acc)

# Dispatches AST validation for lambda, bind, setq/defvar, top-level defs, struct/data/type, export, and module forms.
def xae_pv_form_b(hn, args, istop):
    if al_equal(hn, "lambda"):
        if pairp(args):
            _a = xae_pv_typed_params(head(args))
            after = tail(args)
            if (pairp(after) and
                symbolp(head(after)) and
                al_equal(string_downcase(str(head(after))), "->") and
                pairp(tail(after))):
                _r = xae_pv_decl(head(tail(after)))
                return xae_pv_exprs(tail(tail(after)), None)
            else:
                return xae_pv_exprs(after, None)
        else:
            return xae_pv_exprs(args, None)
    elif (al_equal(hn, "mv-let") or al_equal(hn, "bind")):
        if pairp(args):
            _a = xae_pv_typed_params(head(args))
            return xae_pv_exprs(tail(args), None)
        else:
            return xae_pv_exprs(args, None)
    elif (al_equal(hn, "setq") or al_equal(hn, "defvar")):
        if (pairp(args) and symbolp(head(args))):
            if al_truthy(xae_pv_bad_bind_p(str(head(args)), al_equal(hn, "setq"))):
                return xae_pv_forbid(str(head(args)))
            else:
                return xae_pv_exprs(tail(args), None)
        else:
            return xae_pv_exprs(args, None)
    elif (al_truthy(istop) and al_equal(hn, "progn")):
        return xae_pv_exprs(args, True)
    elif (al_truthy(istop) and
        (al_equal(hn, "defun") or
            al_equal(hn, "def") or
            al_equal(hn, "def-") or
            al_equal(hn, "defun-local"))):
        return xae_pv_def_form(args)
    elif (al_truthy(istop) and
        (al_equal(hn, "defstruct") or al_equal(hn, "struct") or al_equal(hn, "data"))):
        return xae_pv_decl_list(args)
    elif (al_truthy(istop) and (al_equal(hn, "trait") or al_equal(hn, "impl"))):
        return xae_pv_trait_form(hn, args)
    elif (al_equal(hn, "pack-dyn") and pairp(args)):
        xae_pv_decl(head(args))
        return xae_pv_exprs(tail(args), None)
    elif (al_truthy(istop) and al_equal(hn, "type")):
        n = xae_pv_plen(args, 0)
        if (not al_equal(n, 2)):
            return xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))")
        else:
            _h = xae_parse_type_alias_hdr(head(args))
            return xae_pv_decl_list(args)
    elif (al_truthy(istop) and al_equal(hn, "export")):
        return xae_pv_syms_or_exprs(args, None)
    elif (al_truthy(istop) and al_equal(hn, "module")):
        return xae_pv_exprs((tail(args) if pairp(args) else args), True)
    else:
        return xae_pv_exprs(args, None)

# Walks elements of a quasiquote list during up-front program validation.
def xae_pv_qq_list(xs, depth):
    if pairp(xs):
        _a = xae_pv_qq_walk(head(xs), depth)
        return xae_pv_qq_list(tail(xs), depth)
    elif (xs is None):
        return True
    else:
        return xae_pv_qq_walk(xs, depth)

# Walks elements of a quasiquote vector during up-front program validation.
def xae_pv_qq_vec(v, i, n, depth):
    if (i >= n):
        return True
    else:
        _a = xae_pv_qq_walk(al_at(v, i), depth)
        return xae_pv_qq_vec(v, al_wrap((i + 1)), n, depth)

# Tracks quasiquote nesting depth so only depth-0 unquote/unquote-splicing holes are validated as code.
def xae_pv_qq_walk(e, depth):
    if vecp(e):
        return xae_pv_qq_vec(e, 0, al_len(e), depth)
    elif (pairp(e) is None):
        return True
    else:
        hd = head(e)
        tl = tail(e)
        if symbolp(hd):
            hn = string_downcase(str(hd))
            if ((al_equal(hn, "unquote") or al_equal(hn, "unquote-splicing")) and
                pairp(tl) and
                (tail(tl) is None)):
                if al_num_eq(depth, 0):
                    return xae_pv_expr(head(tl), None)
                else:
                    return xae_pv_qq_walk(head(tl), al_wrap((depth - 1)))
            elif (al_equal(hn, "quasiquote") and pairp(tl) and (tail(tl) is None)):
                return xae_pv_qq_walk(head(tl), al_wrap((depth + 1)))
            else:
                _a = xae_pv_qq_walk(hd, depth)
                return xae_pv_qq_list(tl, depth)
        else:
            _a = xae_pv_qq_walk(hd, depth)
            return xae_pv_qq_list(tl, depth)

# Duplicate binder / case-key checks (mirror of the compiler's xa-chk-dup-form; same messages)
# Extracts the bare symbol name from a plain or (name ...) binder form for duplicate-binder checking.
def xae_pv_binder_name(b):
    if symbolp(b):
        return b
    elif (pairp(b) and symbolp(head(b))):
        return head(b)
    else:
        return None

# Rejects case-insensitive duplicate parameter or variable names in def/lambda/bind/mv-let forms.
def xae_pv_dup_binders(xs, seen, what, ctx):
    if (pairp(xs) is None):
        return True
    else:
        nm = xae_pv_binder_name(head(xs))
        if (nm is None):
            return xae_pv_dup_binders(tail(xs), seen, what, ctx)
        else:
            key = string_downcase(str(nm))
            if (key in seen):
                return xae_raise(("Duplicate " + what + " " + str(nm) + " in " + ctx))
            else:
                return xae_pv_dup_binders(tail(xs), map_put(seen, key, True), what, ctx)

# Rejects case-insensitive duplicate binding names in let and par-let forms.
def xae_pv_dup_let_bnds(bnds, seen, hn):
    if (pairp(bnds) is None):
        return True
    else:
        b = head(bnds)
        nm = (xae_pv_binder_name(head(b)) if pairp(b) else xae_pv_binder_name(b))
        if (nm is None):
            return xae_pv_dup_let_bnds(tail(bnds), seen, hn)
        else:
            key = string_downcase(str(nm))
            if (key in seen):
                return xae_raise(("Duplicate binding " + str(nm) + " in " + hn))
            else:
                return xae_pv_dup_let_bnds(tail(bnds), map_put(seen, key, True), hn)

# Encodes a case datum with a type prefix (y:/n:/s:/o:) so distinct types with matching string forms do not collide.
def xae_pv_case_key_tag(k):
    if (k is None):
        return "o:nil"
    elif symbolp(k):
        return ("y:" + string_downcase(str(k)))
    elif numberp(k):
        return ("n:" + str(k))
    elif stringp(k):
        return ("s:" + k)
    else:
        return ("o:" + str(k))

# Checks a clause's case keys against already-seen tags, raising on duplicate case keys.
def xae_pv_case_keys(ks, seen):
    if (pairp(ks) is None):
        return seen
    else:
        tag = xae_pv_case_key_tag(head(ks))
        if (tag in seen):
            return xae_raise(("Duplicate case key " + ("nil" if (head(ks) is None) else str(head(ks)))))
        else:
            return xae_pv_case_keys(tail(ks), map_put(seen, tag, True))

# Scans all non-else clauses of a case form to reject duplicate datum keys across arms.
def xae_pv_case_dups(cls, seen):
    if (pairp(cls) is None):
        return True
    else:
        cl = head(cls)
        if (pairp(cl) and (xae_pv_case_else_p(head(cl)) is None)):
            hd = head(cl)
            return xae_pv_case_dups(tail(cls), xae_pv_case_keys((hd if pairp(hd) else (None if (hd is None) else [hd])), seen))
        else:
            return xae_pv_case_dups(tail(cls), seen)

# Dispatches up-front duplicate binder and duplicate case-key checks for binding and case forms.
def xae_pv_dup_form(hn, args):
    if (al_equal(hn, "def") or
        al_equal(hn, "defun") or
        al_equal(hn, "def-") or
        al_equal(hn, "defun-local")):
        fn = (xae_def_hdr_name(head(args)) if pairp(args) else None)
        if ((not (fn is None)) and pairp(tail(args))):
            return xae_pv_dup_binders(nth(1, args), {}, "parameter", str(fn))
        else:
            return True
    elif al_equal(hn, "lambda"):
        if pairp(args):
            return xae_pv_dup_binders(head(args), {}, "parameter", "lambda")
        else:
            return True
    elif (al_equal(hn, "bind") or al_equal(hn, "mv-let")):
        if pairp(args):
            return xae_pv_dup_binders(head(args), {}, "variable", hn)
        else:
            return True
    elif (al_equal(hn, "let") or al_equal(hn, "par-let")):
        if pairp(args):
            return xae_pv_dup_let_bnds(head(args), {}, hn)
        else:
            return True
    elif (al_equal(hn, "case") and pairp(args)):
        return xae_pv_case_dups(tail(args), {})
    else:
        return True

# Validates one special form or call expression for shape, duplicates, forbidden ops, and sub-expressions.
def xae_pv_form(hd, hn, args, istop):
    _shape = xae_pv_shape_form(hn, args)
    _dup = (True if al_equal(hn, "quote") else xae_pv_dup_form(hn, args))
    if al_equal(hn, "quote"):
        return True
    elif al_equal(hn, "quasiquote"):
        if (pairp(args) and (tail(args) is None)):
            return xae_pv_qq_walk(head(args), 0)
        else:
            return xae_raise("quasiquote expects 1 arg")
    elif al_equal(hn, "__xa_vec_lit"):
        if (xae_pv_plen(args, 0) < 0):
            return xae_raise("Malformed vector literal: improper argument list")
        else:
            return True
    elif al_truthy(xae_pv_bad_op_head_p(hn)):
        return xae_pv_forbid(str(hd))
    elif (al_equal(hn, "let") or al_equal(hn, "par-let") or al_equal(hn, "let*")):
        if pairp(args):
            _a = xae_pv_let_bnds(head(args))
            return xae_pv_exprs(tail(args), None)
        else:
            return xae_pv_exprs(args, None)
    elif al_equal(hn, "cond"):
        return xae_pv_clauses_all(args)
    elif al_equal(hn, "case"):
        if pairp(args):
            _a = xae_pv_expr(head(args), None)
            return xae_pv_clauses_bodies(tail(args))
        else:
            return xae_pv_exprs(args, None)
    elif al_equal(hn, "match"):
        if pairp(args):
            _a = xae_pv_expr(head(args), None)
            _d = xae_t18_walk_cls_dflts(tail(args), (lambda e: xae_pv_expr(e, None)))
            return xae_pv_clauses_bodies(tail(args))
        else:
            return xae_pv_exprs(args, None)
    elif al_equal(hn, "recv-match"):
        xae_t18_walk_cls_dflts(args, (lambda e: xae_pv_expr(e, None)))
        return xae_pv_recv_clauses(args)
    elif (al_equal(hn, "if-some") or al_equal(hn, "when-some")):
        return xae_t18_pv_some(hn, args)
    elif (al_equal(hn, "if-match") or al_equal(hn, "when-match")):
        return xae_t18_pv_ifmatch(hn, args)
    else:
        return xae_pv_form_b(hn, args, istop)

# Recursively validates a single expression node for forbidden symbols and malformed special forms.
def xae_pv_expr(e, istop):
    if symbolp(e):
        if ((al_bool((e is None)) is None) and al_truthy(xae_pv_bad_val_sym_p(str(e)))):
            return xae_pv_forbid(str(e))
        else:
            return True
    elif (pairp(e) is None):
        return True
    elif symbolp(head(e)):
        return xae_pv_form(head(e), string_downcase(str(head(e))), tail(e), istop)
    else:
        return xae_pv_exprs(e, None)

# Entry point running full up-front compiler-parity program validation across top-level forms.
def xae_prevalidate(forms):
    return xae_pv_exprs(forms, True)

# Pre-macro internal-op scan (runs even when defmacro is present so unexpanded
# defmacro bodies, discarded macro args, and def/def- __xam_* names are checked).
# Walks a quasiquote list during the pre-macro internal-op scan.
def xae_pvi_qq_list(xs, depth):
    if pairp(xs):
        _a = xae_pvi_qq_walk(head(xs), depth)
        return xae_pvi_qq_list(tail(xs), depth)
    elif (xs is None):
        return True
    else:
        return xae_pvi_qq_walk(xs, depth)

# Walks a quasiquote vector during the pre-macro internal-op scan.
def xae_pvi_qq_vec(v, i, n, depth):
    if (i >= n):
        return True
    else:
        _a = xae_pvi_qq_walk(al_at(v, i), depth)
        return xae_pvi_qq_vec(v, al_wrap((i + 1)), n, depth)

# Tracks quasiquote nesting depth during the pre-macro scan to check depth-0 unquote holes for forbidden ops.
def xae_pvi_qq_walk(e, depth):
    if vecp(e):
        return xae_pvi_qq_vec(e, 0, al_len(e), depth)
    elif (pairp(e) is None):
        return True
    else:
        hd = head(e)
        tl = tail(e)
        if symbolp(hd):
            hn = string_downcase(str(hd))
            if ((al_equal(hn, "unquote") or al_equal(hn, "unquote-splicing")) and
                pairp(tl) and
                (tail(tl) is None)):
                if al_num_eq(depth, 0):
                    return xae_pvi_expr(head(tl))
                else:
                    return xae_pvi_qq_walk(head(tl), al_wrap((depth - 1)))
            elif (al_equal(hn, "quasiquote") and pairp(tl) and (tail(tl) is None)):
                return xae_pvi_qq_walk(head(tl), al_wrap((depth + 1)))
            else:
                _a = xae_pvi_qq_walk(hd, depth)
                return xae_pvi_qq_list(tl, depth)
        else:
            _a = xae_pvi_qq_walk(hd, depth)
            return xae_pvi_qq_list(tl, depth)

# Checks let/par-let/let* bindings for forbidden __xa_/__xam_ symbols before macro expansion runs.
def xae_pvi_let_bnds(bnds):
    if pairp(bnds):
        b = head(bnds)
        _a = ((
            lambda v:
                (
                    lambda _n:
                        xae_pvi_list(tail(b))
                )(((xae_pv_forbid(str(v)) if al_truthy(xae_pv_bad_bind_p(str(v), True)) else True) if symbolp(v) else ((
                        lambda _h:
                            xae_pv_decl_list(tail(v))
                    )((xae_pv_forbid(str(head(v))) if al_truthy(xae_pv_bad_bind_p(str(head(v)), True)) else True)) if (pairp(v) and symbolp(head(v))) else (xae_pv_decl(v) if pairp(v) else True))))
        )(head(b)) if pairp(b) else (xae_pv_forbid(str(b)) if (symbolp(b) and al_truthy(xae_pv_bad_bind_p(str(b), True))) else True))
        return xae_pvi_let_bnds(tail(bnds))
    else:
        return True

# Runs the pre-macro internal-op scan across every form in a list.
def xae_pvi_list(xs):
    if pairp(xs):
        _a = xae_pvi_expr(head(xs))
        return xae_pvi_list(tail(xs))
    elif (xs is None):
        return True
    else:
        return xae_pvi_expr(xs)

# Rejects forbidden internal prefixes in defmacro parameter lists before macro registration.
def xae_pvi_mac_params(ps):
    if (ps is None):
        return True
    elif symbolp(ps):
        low = string_downcase(str(ps))
        if (al_truthy(xae_pv_xa_pfx_p(low)) or
            al_truthy(xae_mac_xam_pfx_p(low)) or
            al_truthy(xae_pv_internal_op_p(low))):
            return xae_pv_forbid(str(ps))
        else:
            return True
    elif pairp(ps):
        _a = xae_pvi_mac_params(head(ps))
        return xae_pvi_mac_params(tail(ps))
    else:
        return True

# Rejects forbidden internal prefixes in def/defun parameter names, types, and refinement predicates pre-macro.
def xae_pvi_def_params(ps):
    if (ps is None):
        return True
    elif symbolp(ps):
        if al_truthy(xae_pv_bad_bind_p(str(ps), None)):
            return xae_pv_forbid(str(ps))
        else:
            return True
    elif pairp(ps):
        p = head(ps)
        _a = ((xae_pv_forbid(str(p)) if al_truthy(xae_pv_bad_bind_p(str(p), None)) else True) if symbolp(p) else ((
            lambda _n, _t:
                xae_pvi_list(tail(tail(p)))
        )((
                (xae_pv_forbid(str(head(p))) if al_truthy(xae_pv_bad_bind_p(str(head(p)), None)) else True)
                if symbolp(head(p))
                else xae_pv_decl(head(p))
            ), xae_pv_decl(head(tail(p)))) if (pairp(p) and pairp(tail(p)) and pairp(tail(tail(p)))) else (xae_pv_decl(p) if pairp(p) else True)))
        return xae_pvi_def_params(tail(ps))
    else:
        return True

# Pre-macro AST walker rejecting forbidden internal ops and malformed quote/quasiquote/vector literals even in unexpanded code.
def xae_pvi_expr(e):
    if symbolp(e):
        if ((not (e is None)) and al_truthy(xae_pv_bad_val_sym_p(str(e)))):
            return xae_pv_forbid(str(e))
        else:
            return True
    elif (not pairp(e)):
        return True
    elif symbolp(head(e)):
        hd = head(e)
        hn = string_downcase(str(hd))
        tl = tail(e)
        if al_equal(hn, "quote"):
            if (pairp(tl) and (tail(tl) is None)):
                return True
            else:
                return xae_raise("Malformed quote: expects 1 argument")
        elif al_equal(hn, "__xa_vec_lit"):
            if (xae_pv_plen(tl, 0) < 0):
                return xae_raise("Malformed vector literal: improper argument list")
            else:
                return True
        elif al_equal(hn, "quasiquote"):
            if (pairp(tl) and (tail(tl) is None)):
                return xae_pvi_qq_walk(head(tl), 0)
            else:
                return xae_raise("quasiquote expects 1 arg")
        elif al_truthy(xae_pv_bad_op_head_p(hn)):
            return xae_pv_forbid(str(hd))
        elif (al_equal(hn, "let") or al_equal(hn, "par-let") or al_equal(hn, "let*")):
            if pairp(tl):
                _a = xae_pvi_let_bnds(head(tl))
                return xae_pvi_list(tail(tl))
            else:
                return xae_pvi_list(tl)
        elif al_equal(hn, "defmacro"):
            _n = (
                xae_pv_forbid(str(head(tl)))
                if (pairp(tl) and symbolp(head(tl)) and al_truthy(xae_pv_bad_bind_p(str(head(tl)), None)))
                else True
            )
            if (pairp(tl) and pairp(tail(tl))):
                _p = xae_pvi_mac_params(head(tail(tl)))
                return xae_pvi_list(tail(tail(tl)))
            else:
                return xae_pvi_list((tail(tl) if pairp(tl) else tl))
        elif (al_equal(hn, "def") or
            al_equal(hn, "defun") or
            al_equal(hn, "def-") or
            al_equal(hn, "defun-local")):
            fn = (xae_def_hdr_name(head(tl)) if pairp(tl) else None)
            _n = (
                xae_pv_forbid(str(fn))
                if ((not (fn is None)) and al_truthy(xae_pv_bad_bind_p(str(fn), None)))
                else True
            )
            _tp = (xae_pv_decl_list(tail(head(tl))) if (pairp(tl) and pairp(head(tl))) else True)
            if (pairp(tl) and pairp(tail(tl))):
                _p = xae_pvi_def_params(head(tail(tl)))
                return xae_pvi_list(tail(tail(tl)))
            else:
                return xae_pvi_list((tail(tl) if pairp(tl) else tl))
        else:
            return xae_pvi_list(tl)
    else:
        return xae_pvi_list(e)

# Pre-macro internal-op scan for one top-level form, treating only top-level/module/progn `(type ...)` as declarations.
def xae_pvi_top(e):
    if (pairp(e) and symbolp(head(e))):
        hn = string_downcase(str(head(e)))
        tl = tail(e)
        if al_equal(hn, "type"):
            return xae_pv_decl_list(tl)
        elif al_equal(hn, "progn"):
            return xae_pvi_top_list(tl)
        elif (al_equal(hn, "module") and pairp(tl)):
            return xae_pvi_top_list(tail(tl))
        else:
            return xae_pvi_expr(e)
    else:
        return xae_pvi_expr(e)

# Runs the top-level pre-macro internal-op scan across a sequence of top-level forms.
def xae_pvi_top_list(xs):
    if pairp(xs):
        _a = xae_pvi_top(head(xs))
        return xae_pvi_top_list(tail(xs))
    elif (xs is None):
        return True
    else:
        return xae_pvi_expr(xs)

# Entry point running the pre-macro internal-op scan over a raw program before defmacro expansion.
def xae_pvi_forms(forms):
    return xae_pvi_top_list(forms)

# Evaluates a sequence of top-level forms in order, threading genv and returning the final form's value.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_forms_loop(forms, genv, last):
    if (forms is None):
        return (last, genv)
    else:
        v, ng = xae_eval(head(forms), genv)
        return xae_eval_forms_loop(tail(forms), ng, v)

# Adds one non-&rest parameter or binding symbol into a macro-shadowing lexical map.
def xae_mac_bind_one(p, lex):
    s = (head(p) if pairp(p) else p)
    if (symbolp(s) and (not (s is None)) and (not al_eq(s, sym("&rest")))):
        return map_put(lex, string_downcase(str(s)), True)
    else:
        return lex

# Adds a proper or dotted parameter list into a macro-shadowing lexical map.
def xae_mac_bind_ps(ps, lex):
    if (ps is None):
        return lex
    elif pairp(ps):
        return xae_mac_bind_ps(tail(ps), xae_mac_bind_one(head(ps), lex))
    else:
        return xae_mac_bind_one(ps, lex)

# Fast-path check testing whether a program (including inside modules) defines any defmacro.
def xae_has_defmacro_p(forms):
    if (not pairp(forms)):
        return None
    elif (pairp(head(forms)) and symbolp(head(head(forms)))):
        hn = string_downcase(str(head(head(forms))))
        if al_equal(hn, "defmacro"):
            return True
        elif (al_equal(hn, "module") and pairp(tail(head(forms))) and pairp(tail(tail(head(forms))))):
            return al_or(xae_has_defmacro_p(tail(tail(head(forms)))), lambda: xae_has_defmacro_p(tail(forms)))
        else:
            return xae_has_defmacro_p(tail(forms))
    else:
        return xae_has_defmacro_p(tail(forms))

# Detects !cap annotations on defmacro bodies so impure macros can be rejected.
def xae_mac_cap_spec_p(x):
    return al_or(xae_sym_bang_p(x), lambda: (xae_sym_bang_p(head(x)) if pairp(x) else None))

# Checks whether a symbol carries the reserved __xam_ internal macro-expander prefix.
def xae_mac_xam_pfx_p(s):
    low = string_downcase(s)
    return (al_bool((al_len(low) >= 6)) and al_equal(al_sub(low, 0, 6), "__xam_"))

# Lists special forms, contract/proof keywords, and reserved prefixes that cannot be named by defmacro.
def xae_mac_reserved_p(hn):
    return (
        al_equal(hn, "nil") or
        (
            al_equal(hn, "t") or
            (
                al_equal(hn, "quote") or
                (
                    al_equal(hn, "quasiquote") or
                    (
                        al_equal(hn, "unquote") or
                        (
                            al_equal(hn, "unquote-splicing") or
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
                                                                                                                        al_equal(hn, "defmacro") or
                                                                                                                        (
                                                                                                                            al_equal(hn, "struct") or
                                                                                                                            (
                                                                                                                                al_equal(hn, "defstruct") or
                                                                                                                                (
                                                                                                                                    al_equal(hn, "data") or
                                                                                                                                    (
                                                                                                                                        al_equal(hn, "newtype") or
                                                                                                                                        (
                                                                                                                                            al_equal(hn, "type") or
                                                                                                                                            (
                                                                                                                                                al_equal(hn, "trait") or
                                                                                                                                                (
                                                                                                                                                    al_equal(hn, "impl") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(hn, "pack-dyn") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(hn, "module") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(hn, "import") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(hn, "export") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(hn, "law") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(hn, "bidi-law") or
                                                                                                                                                                            (
                                                                                                                                                                                al_equal(hn, "verify-theorem") or
                                                                                                                                                                                (
                                                                                                                                                                                    al_equal(hn, "requires") or
                                                                                                                                                                                    (
                                                                                                                                                                                        al_equal(hn, "ensures") or
                                                                                                                                                                                        (
                                                                                                                                                                                            al_equal(hn, "decreases") or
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
                                                                                                                                                                                                                                        (al_bool((al_len(hn) >= 5)) and al_equal(al_sub(hn, 0, 5), "__xa_")) or
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            (al_bool((al_len(hn) >= 6)) and al_equal(al_sub(hn, 0, 6), "__xam_")) or
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                (al_bool((al_len(hn) >= 7)) and al_equal(al_sub(hn, 0, 7), "xa-std-")) or
                                                                                                                                                                                                                                                (al_bool((al_len(hn) >= 8)) and al_equal(al_sub(hn, 0, 8), "xa-pvec-"))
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

# Parses the numeric expansion id out of a __mg_<id>_... gensym name (bounded 61-bit fixnum), returning -1 if malformed or overflow.
def xae_mac_mgid_loop(s: str, i: int, n: int, acc: int) -> int:
    if (i >= n):
        return -1
    else:
        c = al_at(s, i)
        if al_num_eq(c, 95):
            if (i > 5):
                return acc
            else:
                return -1
        elif ((c >= 48) and (c <= 57)):
            d = al_wrap((c - 48))
            if ((acc > 115292150460684697) or (al_num_eq(acc, 115292150460684697) and (d > 5))):
                return -1
            else:
                return xae_mac_mgid_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + d)))
        else:
            return -1

# Collects all __mg_<id>_... gensym symbols passed into a macro via its arguments as legitimate pass-throughs.
def xae_mac_mg_collect(stk: list[Any], am: XaeStrSet) -> XaeStrSet:
    if (stk is None):
        return am
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            s = string_downcase(str(x))
            if ((al_len(s) >= 7) and
                al_equal(al_sub(s, 0, 5), "__mg_") and
                (xae_mac_mgid_loop(s, 5, al_len(s), 0) >= 0)):
                return xae_mac_mg_collect(rem, map_put(am, s, True))
            else:
                return xae_mac_mg_collect(rem, am)
        elif pairp(x):
            return xae_mac_mg_collect(cons(head(x), cons(tail(x), rem)), am)
        elif vecp(x):
            return xae_mac_mg_collect(xae_push_vec_work(x, al_wrap((al_len(x) - 1)), rem), am)
        else:
            return xae_mac_mg_collect(rem, am)

# Macro output may only contain gensym-prefixed (__mg_<id>_...) symbols that this expansion generated itself
# (id == its own expansion id) or that were handed to it in its arguments; anything else is a forged name.
# Inserts a list of allowed keys into a membership set map.
def xae_mac_ids_put[K](ids: list[K], am: dict[K, bool]) -> dict[K, bool]:
    if (ids is None):
        return am
    else:
        return xae_mac_ids_put(tail(ids), map_put(am, head(ids), True))

# a name derived from a received/defined gensym: the full name followed by a suffix whose first character is not alphanumeric
def xae_mac_derived_p(s: str, am: XaeStrSet, i: int, n: int) -> bool:
    if (i >= n):
        return None
    elif al_truthy((
        lambda c:
            al_bool((not (((c >= 48) and (c <= 57)) or ((c >= 97) and (c <= 122)) or ((c >= 65) and (c <= 90)))))
    )(al_at(s, i))):
        if (al_sub(s, 0, i) in am):
            return True
        else:
            return xae_mac_derived_p(s, am, al_wrap((i + 1)), n)
    else:
        return xae_mac_derived_p(s, am, al_wrap((i + 1)), n)

# Checks whether a lowercased symbol name already appears anywhere in a macro's call arguments (pass-through check).
def xae_mac_sym_in_loop(stk: list[Any], target: str) -> bool:
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            if al_equal(string_downcase(str(x)), target):
                return True
            else:
                return xae_mac_sym_in_loop(rem, target)
        elif pairp(x):
            return xae_mac_sym_in_loop(cons(head(x), cons(tail(x), rem)), target)
        elif al_truthy(xae_raw_struct_p(x)):
            return xae_mac_sym_in_loop(cons(xae_raw_struct_inner(x), rem), target)
        elif vecp(x):
            return xae_mac_sym_in_loop(xae_push_vec_work(x, al_wrap((al_len(x) - 1)), rem), target)
        else:
            return xae_mac_sym_in_loop(rem, target)

# Audits macro expansion output, rejecting emitted __xa_/__xam_ internals, another module's private symbols not passed
# in args, forged/colliding __mg_ gensyms and values with no source syntax; returns the gensym map.
def xae_mac_chk_out_loop(stk: list[Any], args, mid, am, dids: XaeStrList, gm: dict[str, Any], privmap: XaeStrMap, mac_own) -> dict[str, Any]:
    if (stk is None):
        return gm
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            s = string_downcase(str(x))
            if (((al_len(s) >= 5) and al_equal(al_sub(s, 0, 5), "__xa_")) or
                ((al_len(s) >= 6) and al_equal(al_sub(s, 0, 6), "__xam_"))):
                return xae_raise(("Macro output cannot emit internal symbol " + str(x)))
            elif ((al_len(privmap) > 0) and
                al_truthy((
                    lambda pm:
                        (
                            al_bool((not (pm is None))) and
                            (
                                (al_bool((mac_own is None)) or al_bool((not al_equal(pm, mac_own)))) and
                                al_bool((not al_truthy(xae_mac_sym_in_loop([args], s))))
                            )
                        )
                )(privmap.get(s)))):
                pm = privmap.get(s)
                return xae_raise(("Module error: symbol " + al_sub(s, al_wrap((al_len(pm) + 1)), al_len(s)) + " is not exported by module " + pm))
            elif ((al_len(s) >= 7) and al_equal(al_sub(s, 0, 5), "__mg_")):
                id = xae_mac_mgid_loop(s, 5, al_len(s), 0)
                if (id < 0):
                    return xae_mac_chk_out_loop(rem, args, mid, am, dids, gm, privmap, mac_own)
                elif al_num_eq(id, mid):
                    return xae_mac_chk_out_loop(rem, args, mid, am, dids, map_put(gm, s, mid), privmap, mac_own)
                else:
                    am2 = (xae_mac_ids_put(dids, xae_mac_mg_collect([args], {})) if numberp(am) else am)
                    if (s in am2):
                        return xae_mac_chk_out_loop(rem, args, mid, am2, dids, gm, privmap, mac_own)
                    elif (al_truthy(xae_mac_derived_p(s, am2, 7, al_len(s))) and
                        al_truthy((lambda ow: (al_bool((ow is None)) or al_equal(ow, mid)))(gm.get(s)))):
                        return xae_mac_chk_out_loop(rem, args, mid, am2, dids, map_put(gm, s, mid), privmap, mac_own)
                    else:
                        return xae_raise(("Macro output cannot emit reserved gensym symbol " + str(x)))
            else:
                return xae_mac_chk_out_loop(rem, args, mid, am, dids, gm, privmap, mac_own)
        elif pairp(x):
            if (symbolp(head(x)) and
                al_truthy((
                    lambda sh:
                        (al_equal(sh, "__xa_vec_lit") or al_bool((not (xae_shielded_bi_alias_name(sh) is None))))
                )(string_downcase(str(head(x)))))):
                return xae_mac_chk_out_loop(cons(tail(x), rem), args, mid, am, dids, gm, privmap, mac_own)
            else:
                return xae_mac_chk_out_loop(cons(head(x), cons(tail(x), rem)), args, mid, am, dids, gm, privmap, mac_own)
        elif al_truthy(xae_raw_struct_p(x)):
            return xae_mac_chk_out_loop(cons(xae_raw_struct_inner(x), rem), args, mid, am, dids, gm, privmap, mac_own)
        elif vecp(x):
            return xae_mac_chk_out_loop(xae_push_vec_work(x, al_wrap((al_len(x) - 1)), rem), args, mid, am, dids, gm, privmap, mac_own)
        elif ((x is None) or numberp(x) or f64p(x) or stringp(x)):
            return xae_mac_chk_out_loop(rem, args, mid, am, dids, gm, privmap, mac_own)
        else:
            return xae_raise(("Macro output cannot contain a value with no source syntax: " + ("#<future>" if al_truthy(xae_futurep(x)) else format_sexp(x))))

# Push each form of a proper or dotted list onto `stk` as `(in-progn . form)` for `xae-mac-chk-progn-defmacro`.
def xae_mac_tag_forms(xs, in_pg, stk):
    if pairp(xs):
        return xae_mac_tag_forms(tail(xs), in_pg, cons(cons(in_pg, head(xs)), stk))
    elif (xs is None):
        return stk
    else:
        return cons(cons(in_pg, xs), stk)

# Splices every proper `progn` nested in forms the macro expander walks, as the compiler's walker splices each progn
# it reaches (`__xam_tl`); only a top-level progn mentioning a macro of the current wave enters it (a user progn that
# mentions none stays one top-level expression, see `xae-chk-top-progn-decls`).
def xae_mac_flat_progns(xs, acc):
    if (not pairp(xs)):
        return reverse(acc)
    elif (al_equal(xae_top_head(head(xs)), "progn") and al_truthy(xae_proper_list_p(head(xs)))):
        return xae_mac_flat_progns(append(tail(head(xs)), tail(xs)), acc)
    else:
        return xae_mac_flat_progns(tail(xs), cons(head(xs), acc))

# Top-level-only declaration heads: one directly inside a top-level progn that is no macro-expansion container is
# compiled as a call of that unbound name (a top-level user function of the same name is called instead).
def xae_progn_decl_head_p(hn: str, defs: XaeStrSet) -> bool:
    return (
        al_bool((not (hn in defs))) and
        (
            al_equal(hn, "def") or
            (
                al_equal(hn, "def-") or
                (
                    al_equal(hn, "defun") or
                    (
                        al_equal(hn, "defun-local") or
                        (
                            al_equal(hn, "struct") or
                            (
                                al_equal(hn, "defstruct") or
                                (
                                    al_equal(hn, "data") or
                                    (
                                        al_equal(hn, "type") or
                                        (al_equal(hn, "export") or (al_equal(hn, "extern-c") or al_equal(hn, "export-c")))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Names of the top-level definitions among `forms` (module-wrapped ones included), lowercased.
def xae_top_def_names(forms, acc: XaeStrSet) -> XaeStrSet:
    if (not pairp(forms)):
        return acc
    else:
        f = xae_unwrap_mod_top(head(forms))
        nm = (
            xae_def_hdr_name(head(tail(f)))
            if (al_truthy(xae_impl_def_head_p((head(f) if pairp(f) else None))) and pairp(tail(f)))
            else None
        )
        return xae_top_def_names(tail(forms), (map_put(acc, string_downcase(str(nm)), True) if (symbolp(nm) and (not (nm is None))) else acc))

# Rejects a declaration inside a user-written top-level or module-level `(progn ...)` left after macro expansion. The
# compiler splices a progn only when its macro expander walks it (it mentions a macro); any other progn is one
# top-level expression, so `(progn (def f () 1))` fails with `Unbound variable: def` instead of defining `f`.
def xae_chk_top_progn_decls(forms, defs: XaeStrSet) -> bool:
    if (not pairp(forms)):
        return True
    else:
        f = xae_unwrap_mod_top(head(forms))
        if (al_equal(xae_top_head(f), "progn") and al_truthy(xae_proper_list_p(f))):
            xae_chk_progn_body(tail(f), defs)
        else:
            True
        return xae_chk_top_progn_decls(tail(forms), defs)

# Walks the elements of a non-spliced progn, nested progns included, for a top-level-only declaration head.
def xae_chk_progn_body(xs, defs: XaeStrSet) -> bool:
    if (not pairp(xs)):
        return True
    else:
        x = head(xs)
        hn = xae_top_head(x)
        if (al_equal(hn, "progn") and al_truthy(xae_proper_list_p(x))):
            return xae_chk_progn_body(append(tail(x), tail(xs)), defs)
        elif al_truthy(xae_progn_decl_head_p(hn, defs)):
            return xae_raise(("Unbound variable: " + hn))
        else:
            return xae_chk_progn_body(tail(xs), defs)

# Rejects a user `defmacro`, `trait`, or `impl` inside a top-level or module-level `(progn ...)` with the compiler's
# diagnostic (`xa-umac-chk-progn-defmacro-loop`); macro-emitted progns are spliced and collected later.
def xae_mac_chk_progn_defmacro(stk):
    if (not pairp(stk)):
        return True
    else:
        it = head(stk)
        f = tail(it)
        rem = tail(stk)
        if (pairp(f) and symbolp(head(f)) and pairp(tail(f))):
            hn = string_downcase(str(head(f)))
            if (al_truthy(head(it)) and al_equal(hn, "defmacro")):
                return xae_raise(("defmacro must be a top-level form, not inside (progn ...): " + format_sexp(head(tail(f)))))
            elif (al_truthy(head(it)) and (al_equal(hn, "trait") or al_equal(hn, "impl"))):
                return xae_raise(("Trait error: " + hn + " must be a top-level form, not inside (progn ...)"))
            elif (al_equal(hn, "module") and pairp(tail(tail(f)))):
                return xae_mac_chk_progn_defmacro(xae_mac_tag_forms(tail(tail(f)), head(it), rem))
            elif al_equal(hn, "progn"):
                return xae_mac_chk_progn_defmacro(xae_mac_tag_forms(tail(f), True, rem))
            else:
                return xae_mac_chk_progn_defmacro(rem)
        else:
            return xae_mac_chk_progn_defmacro(rem)

# Verifies user source code contains no forbidden __xam_ internal macro symbols.
def xae_mac_chk_no_xam(stk):
    if (stk is None):
        return True
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            if al_truthy(xae_mac_xam_pfx_p(str(x))):
                return xae_raise(("Forbidden internal macro symbol in user code: " + str(x)))
            else:
                return xae_mac_chk_no_xam(rem)
        elif pairp(x):
            return xae_mac_chk_no_xam(cons(head(x), cons(tail(x), rem)))
        elif vecp(x):
            return xae_mac_chk_no_xam(xae_push_vec_work(x, al_wrap((al_len(x) - 1)), rem))
        else:
            return xae_mac_chk_no_xam(rem)

# Parses defmacro fixed and &rest/dotted parameters, rejecting reserved, internal, and duplicate names.
def xae_mac_parse_params(ps, seen, fixed, mname):
    if (ps is None):
        return cons(reverse(fixed), None)
    elif symbolp(ps):
        pn = string_downcase(str(ps))
        if (al_equal(pn, "nil") or
            al_equal(pn, "t") or
            al_equal(pn, "&rest") or
            al_truthy(xae_mac_xam_pfx_p(pn)) or
            al_truthy(xae_pv_bad_bind_p(pn, None))):
            return xae_raise(("Invalid defmacro rest parameter in " + mname))
        elif (pn in seen):
            return xae_raise(("Duplicate defmacro parameter " + pn + " in " + mname))
        else:
            return cons(reverse(fixed), ps)
    elif pairp(ps):
        p = head(ps)
        tl = tail(ps)
        if ((symbolp(p) is None) or (p is None) or al_eq(p, True)):
            return xae_raise(("Invalid defmacro parameter in " + mname))
        else:
            pn = string_downcase(str(p))
            if al_equal(pn, "&rest"):
                if ((not pairp(tl)) or
                    (not (tail(tl) is None)) or
                    (not symbolp(head(tl))) or
                    (head(tl) is None) or
                    al_eq(head(tl), True)):
                    return xae_raise(("Malformed &rest parameter in defmacro " + mname))
                else:
                    rn = string_downcase(str(head(tl)))
                    if (al_equal(rn, "&rest") or
                        al_truthy(xae_mac_xam_pfx_p(rn)) or
                        al_truthy(xae_pv_bad_bind_p(rn, None))):
                        return xae_raise(("Invalid &rest parameter name in defmacro " + mname))
                    elif (rn in seen):
                        return xae_raise(("Duplicate defmacro parameter " + rn + " in " + mname))
                    else:
                        return cons(reverse(fixed), head(tl))
            elif (al_truthy(xae_mac_xam_pfx_p(pn)) or al_truthy(xae_pv_bad_bind_p(pn, None))):
                return xae_raise(("Invalid defmacro parameter " + pn + " in " + mname))
            elif (pn in seen):
                return xae_raise(("Duplicate defmacro parameter " + pn + " in " + mname))
            else:
                return xae_mac_parse_params(tl, map_put(seen, pn, True), cons(p, fixed), mname)
    else:
        return xae_raise(("Malformed parameter list in defmacro " + mname))

# Rewrites auto-gensym foo# symbols inside quasiquoted vectors within a defmacro body.
def xae_mac_rw_gs_vec(v, i, n, depth, acc):
    if (i >= n):
        return vec(*reverse(acc))
    else:
        return xae_mac_rw_gs_vec(v, al_wrap((i + 1)), n, depth, cons(xae_mac_rw_gs(al_at(v, i), True, depth), acc))

# Rewrites depth-0 quasiquoted foo# symbols into ,(sym (cat "__mg_" (str __xam_mid) "_foo")) hygiene forms.
def xae_mac_rw_gs(form, in_qq, depth):
    if symbolp(form):
        if (al_truthy(in_qq) and al_num_eq(depth, 0)):
            st = str(form)
            n = al_len(st)
            if ((n >= 2) and al_num_eq(al_at(st, al_wrap((n - 1))), 35)):
                return [
                    sym("unquote"),
                    [
                        sym("sym"),
                        [sym("cat"), "__mg_", [sym("str"), sym("__xam_mid")], ("_" + al_sub(st, 0, al_wrap((n - 1))))]
                    ]
                ]
            else:
                return form
        else:
            return form
    elif vecp(form):
        if al_truthy(in_qq):
            return xae_mac_rw_gs_vec(form, 0, al_len(form), depth, None)
        else:
            return form
    elif (not pairp(form)):
        return form
    else:
        hd = head(form)
        tl = tail(form)
        if (not al_truthy(in_qq)):
            if (symbolp(hd) and
                al_truthy((lambda hn: (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")))(string_downcase(str(hd))))):
                return form
            elif (symbolp(hd) and
                al_equal(string_downcase(str(hd)), "quasiquote") and
                pairp(tl) and
                (tail(tl) is None)):
                return [hd, xae_mac_rw_gs(head(tl), True, 0)]
            else:
                return cons(xae_mac_rw_gs(hd, None, 0), xae_mac_rw_gs(tl, None, 0))
        elif (symbolp(hd) and
            al_truthy((
                lambda hn:
                    (al_equal(hn, "unquote") or al_equal(hn, "unquote-splicing"))
            )(string_downcase(str(hd)))) and
            pairp(tl) and
            (tail(tl) is None)):
            if al_num_eq(depth, 0):
                return [hd, xae_mac_rw_gs(head(tl), None, 0)]
            else:
                return [hd, xae_mac_rw_gs(head(tl), True, al_wrap((depth - 1)))]
        elif (symbolp(hd) and
            al_equal(string_downcase(str(hd)), "quasiquote") and
            pairp(tl) and
            (tail(tl) is None)):
            return [hd, xae_mac_rw_gs(head(tl), True, al_wrap((depth + 1)))]
        else:
            return cons(xae_mac_rw_gs(hd, True, depth), xae_mac_rw_gs(tl, True, depth))

# Parses the numeric expansion id from a __mg_<id>_... symbol (bounded 61-bit fixnum), returning -1 on overflow.
def xae_mac_parse_mg_id(s: str, i: int, n: int, acc: int) -> int:
    return xae_mac_mgid_loop(s, i, n, acc)

# Collects all pre-existing __mg_<id>_... symbol names embedded in a defmacro's own definition body.
def xae_mac_mg_ids(stk, acc):
    if (stk is None):
        return acc
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            s = string_downcase(str(x))
            n = al_len(s)
            v = (xae_mac_parse_mg_id(s, 5, n, 0) if ((n > 6) and al_equal(al_sub(s, 0, 5), "__mg_")) else -1)
            return xae_mac_mg_ids(rem, (cons(s, acc) if (v >= 0) else acc))
        elif pairp(x):
            return xae_mac_mg_ids(cons(head(x), cons(tail(x), rem)), acc)
        elif vecp(x):
            return xae_mac_mg_ids(xae_push_vec_work(x, al_wrap((al_len(x) - 1)), rem), acc)
        else:
            return xae_mac_mg_ids(rem, acc)

# Finds the highest __mg_<id>_... expansion id already present in source so fresh gensym ids never collide.
def xae_mac_max_mg(stk, best):
    if (stk is None):
        return best
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            s = string_downcase(str(x))
            n = al_len(s)
            if ((n > 6) and al_equal(al_sub(s, 0, 5), "__mg_")):
                v = xae_mac_parse_mg_id(s, 5, n, 0)
                return xae_mac_max_mg(rem, (v if (v > best) else best))
            else:
                return xae_mac_max_mg(rem, best)
        elif pairp(x):
            return xae_mac_max_mg(cons(head(x), cons(tail(x), rem)), best)
        elif vecp(x):
            return xae_mac_max_mg(xae_push_vec_work(x, al_wrap((al_len(x) - 1)), rem), best)
        else:
            return xae_mac_max_mg(rem, best)

# Checks whether any depth-0 unquote hole inside a quasiquoted vector references a macro in mset.
def xae_mac_uses_code_qq_vec(v, i, n, depth, mset, lex):
    if (i >= n):
        return None
    elif al_truthy(xae_mac_uses_code_qq(al_at(v, i), depth, mset, lex)):
        return True
    else:
        return xae_mac_uses_code_qq_vec(v, al_wrap((i + 1)), n, depth, mset, lex)

# Walks a quasiquote template to detect unshadowed macro references inside evaluated unquote holes.
def xae_mac_uses_code_qq(form, depth, mset, lex):
    if vecp(form):
        return xae_mac_uses_code_qq_vec(form, 0, al_len(form), depth, mset, lex)
    elif (not pairp(form)):
        return None
    else:
        hd = head(form)
        tl = tail(form)
        if (symbolp(hd) and
            al_truthy((
                lambda hn:
                    (al_equal(hn, "unquote") or al_equal(hn, "unquote-splicing"))
            )(string_downcase(str(hd)))) and
            pairp(tl) and
            (tail(tl) is None)):
            if al_num_eq(depth, 0):
                return xae_mac_uses_code([cons(head(tl), lex)], mset)
            else:
                return xae_mac_uses_code_qq(head(tl), al_wrap((depth - 1)), mset, lex)
        elif (symbolp(hd) and
            al_equal(string_downcase(str(hd)), "quasiquote") and
            pairp(tl) and
            (tail(tl) is None)):
            return xae_mac_uses_code_qq(head(tl), al_wrap((depth + 1)), mset, lex)
        else:
            return al_or(
                xae_mac_uses_code_qq(hd, depth, mset, lex),
                lambda: xae_mac_uses_code_qq(tl, depth, mset, lex)
            )

# Pushes each sub-expression paired with the current lexical map onto the macro-usage search work stack.
def xae_mac_push_lex(xs, lex, stk):
    if (xs is None):
        return stk
    elif pairp(xs):
        return xae_mac_push_lex(tail(xs), lex, cons(cons(head(xs), lex), stk))
    else:
        return cons(cons(xs, lex), stk)

# Pushes let/let*/par-let initializers with appropriate shadowing maps onto the macro-usage work stack.
def xae_mac_uses_let_bnds(bnds, lex, blex, is_star, stk):
    if (not pairp(bnds)):
        return cons(stk, blex)
    else:
        b = head(bnds)
        if (pairp(b) and pairp(tail(b)) and (tail(tail(b)) is None)):
            return xae_mac_uses_let_bnds(tail(bnds), lex, xae_mac_bind_one(head(b), blex), is_star, cons(cons(head(tail(b)), (blex if al_truthy(is_star) else lex)), stk))
        else:
            nb = (xae_mac_bind_one(head(b), blex) if pairp(b) else xae_mac_bind_one(b, blex))
            return xae_mac_uses_let_bnds(tail(bnds), lex, nb, is_star, stk)

# Pushes case clause bodies (skipping literal keys) onto the macro-usage work stack.
def xae_mac_uses_case_cls(cls, lex, stk):
    if (not pairp(cls)):
        return stk
    else:
        cl = head(cls)
        return xae_mac_uses_case_cls(tail(cls), lex, (xae_mac_push_lex(tail(cl), lex, stk) if pairp(cl) else stk))

# Pushes match/recv-match arm bodies (and :after timeouts) with pattern-bound shadowing onto the work stack.
def xae_mac_uses_match_cls(cls, isrecv, lex, stk):
    if (not pairp(cls)):
        return stk
    else:
        cl = head(cls)
        if (not pairp(cl)):
            return xae_mac_uses_match_cls(tail(cls), isrecv, lex, stk)
        else:
            pat = head(cl)
            crem = tail(cl)
            if (al_truthy(isrecv) and
                pairp(pat) and
                symbolp(head(pat)) and
                al_equal(string_downcase(str(head(pat))), ":after") and
                pairp(tail(pat))):
                return xae_mac_uses_match_cls(tail(cls), isrecv, lex, cons(cons(head(tail(pat)), lex), xae_mac_push_lex(crem, lex, stk)))
            else:
                nlex = xae_mac_clause_pat_lex(pat, lex)
                s0 = xae_t18_mac_uses_pat_dflts(pat, lex, stk)
                return xae_mac_uses_match_cls(tail(cls), isrecv, lex, xae_mac_push_lex(crem, nlex, s0))

# Scope-aware check testing whether an AST contains any unshadowed reference to a macro in mset.
def xae_mac_uses_code(stk, mset):
    if (stk is None):
        return None
    else:
        it = head(stk)
        rem = tail(stk)
        x = head(it)
        lex = tail(it)
        if symbolp(x):
            sn = string_downcase(str(x))
            if ((sn in mset) and (not (sn in lex))):
                return True
            else:
                return xae_mac_uses_code(rem, mset)
        elif (not pairp(x)):
            return xae_mac_uses_code(rem, mset)
        elif (not symbolp(head(x))):
            return xae_mac_uses_code(xae_mac_push_lex(x, lex, rem), mset)
        else:
            hd = head(x)
            tl = tail(x)
            hn = string_downcase(str(head(x)))
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return xae_mac_uses_code(rem, mset)
            elif (al_equal(hn, "quasiquote") and pairp(tl) and (tail(tl) is None)):
                if al_truthy(xae_mac_uses_code_qq(head(tl), 0, mset, lex)):
                    return True
                else:
                    return xae_mac_uses_code(rem, mset)
            elif ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and pairp(tl)):
                pr = xae_mac_uses_let_bnds(head(tl), lex, lex, al_equal(hn, "let*"), rem)
                return xae_mac_uses_code(xae_mac_push_lex(tail(tl), tail(pr), head(pr)), mset)
            elif ((al_equal(hn, "mv-let") or al_equal(hn, "bind")) and pairp(tl) and pairp(tail(tl))):
                nlex = xae_mac_bind_ps(head(tl), lex)
                return xae_mac_uses_code(cons(cons(head(tail(tl)), lex), xae_mac_push_lex(tail(tail(tl)), nlex, rem)), mset)
            elif (al_equal(hn, "lambda") and pairp(tl)):
                after = tail(tl)
                body = (
                    tail(tail(after))
                    if (pairp(after) and
                        symbolp(head(after)) and
                        al_equal(string_downcase(str(head(after))), "->") and
                        pairp(tail(after)))
                    else after
                )
                return xae_mac_uses_code(xae_mac_push_lex(body, xae_mac_bind_ps(head(tl), lex), rem), mset)
            elif (al_equal(hn, "case") and pairp(tl)):
                return xae_mac_uses_code(cons(cons(head(tl), lex), xae_mac_uses_case_cls(tail(tl), lex, rem)), mset)
            elif (al_equal(hn, "match") and pairp(tl)):
                return xae_mac_uses_code(cons(cons(head(tl), lex), xae_mac_uses_match_cls(tail(tl), None, lex, rem)), mset)
            elif al_equal(hn, "recv-match"):
                return xae_mac_uses_code(xae_mac_uses_match_cls(tl, True, lex, rem), mset)
            elif ((al_equal(hn, "if-some") or al_equal(hn, "when-some")) and pairp(tl)):
                return xae_mac_uses_code(xae_t18_mac_uses_some(hn, tl, lex, rem), mset)
            elif ((al_equal(hn, "if-match") or al_equal(hn, "when-match")) and
                pairp(tl) and
                pairp(tail(tl)) and
                pairp(tail(tail(tl)))):
                return xae_mac_uses_code(xae_t18_mac_uses_ifmatch(hn, tl, lex, rem), mset)
            else:
                return xae_mac_uses_code(cons(cons(hd, lex), xae_mac_push_lex(tl, lex, rem)), mset)

# Fast syntactic pre-check testing whether any symbol in an AST matches a registered macro name.
def xae_mac_uses_any(stk: list[Any], mset: XaeStrSet) -> bool:
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            if (string_downcase(str(x)) in mset):
                return True
            else:
                return xae_mac_uses_any(rem, mset)
        elif pairp(x):
            return xae_mac_uses_any(cons(head(x), cons(tail(x), rem)), mset)
        elif vecp(x):
            return xae_mac_uses_any(xae_push_vec_work(x, al_wrap((al_len(x) - 1)), rem), mset)
        else:
            return xae_mac_uses_any(rem, mset)

# Pre-scans top-level defmacro forms to validate names, purity, uniqueness, and parameters before expansion.
def xae_mac_collect_set(forms: list[Any], acc: XaeStrSet) -> XaeStrSet:
    if (forms is None):
        return acc
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f)) and al_equal(string_downcase(str(head(f))), "defmacro")):
            if ((not al_truthy(xae_proper_list_p(f))) or
                (xae_proper_list_len_loop(f, 0) < 4) or
                (not symbolp(head(tail(f))))):
                return xae_raise("Malformed defmacro")
            else:
                mn = string_downcase(str(head(tail(f))))
                body = tail(tail(tail(f)))
                if al_truthy(xae_mac_reserved_p(mn)):
                    return xae_raise(("Cannot define defmacro with reserved name: " + mn))
                elif (mn in acc):
                    return xae_raise(("Duplicate defmacro: " + mn))
                elif (pairp(tail(body)) and al_truthy(xae_mac_cap_spec_p(head(body)))):
                    return xae_raise(("defmacro must be pure; capability annotations are not allowed on " + mn))
                else:
                    _p = xae_mac_parse_params(nth(2, f), {}, None, mn)
                    return xae_mac_collect_set(tail(forms), map_put(acc, mn, True))
        else:
            return xae_mac_collect_set(tail(forms), acc)

# Binds macro call arguments to fixed parameters and an optional &rest parameter, raising on arity mismatch.
def xae_mac_bind_args(fixed, rest_sym, args, lenv, mname):
    if (fixed is None):
        if (rest_sym is None):
            if (args is None):
                return lenv
            else:
                return xae_raise(("Macro " + mname + " arity mismatch"))
        else:
            return cons(cons(rest_sym, args), lenv)
    elif (not pairp(args)):
        return xae_raise(("Macro " + mname + " expects more arguments"))
    else:
        return xae_mac_bind_args(tail(fixed), rest_sym, tail(args), cons(cons(head(fixed), head(args)), lenv), mname)

# Executes one defmacro invocation in the sandboxed macro env with a fresh __xam_mid and audits its output against gm.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_mac_apply(mrec, args, mid, menv, gm):
    mname = al_at(mrec, 0)
    fixed = al_at(mrec, 1)
    rest_sym = al_at(mrec, 2)
    body = al_at(mrec, 3)
    lenv0 = [cons(sym("__xam_mid"), mid)]
    nargs = xae_proper_list_len_loop(args, 0)
    nfix = xae_proper_list_len_loop(fixed, 0)
    _arity = (True if (nargs < 0) else (xae_raise(("Macro " + mname + " expects " + str(nfix) + " arg(s)")) if ((rest_sym is None) and (not al_num_eq(nargs, nfix))) else (xae_raise(("Macro " + mname + " expects at least " + str(nfix) + " arg(s)")) if ((not (rest_sym is None)) and (nargs < nfix)) else True)))
    lenv = xae_mac_bind_args(fixed, rest_sym, args, lenv0, mname)
    res, _ng = xae_eval_nt(body, lenv, menv)
    gm2 = xae_mac_chk_out_loop([res], args, mid, 0, al_vec_get_or(mrec, 4, None), gm, al_vec_get_or(mrec, 5, {}), al_vec_get_or(mrec, 6, None))
    return (res, gm2)

# Macro-expands a list of expressions left-to-right, preserving any improper tail for downstream validation.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_mac_exp_list(xs, mmap, lex, mid, tot, menv, acc):
    if (not pairp(xs)):
        return (xae_rev_append_tail(acc, xs), mid, tot)
    else:
        v, m1, t1 = xae_mac_exp_expr(head(xs), mmap, lex, 0, mid, tot, menv)
        return xae_mac_exp_list(tail(xs), mmap, lex, m1, t1, menv, cons(v, acc))

# Macro-expands unquote holes inside a quasiquoted vector literal.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_mac_exp_qq_vec(v, i, n, depth, mmap, lex, mid, tot, menv, acc):
    if (i >= n):
        return (vec(*reverse(acc)), mid, tot)
    else:
        ev, m1, t1 = xae_mac_exp_qq(al_at(v, i), depth, mmap, lex, mid, tot, menv)
        return xae_mac_exp_qq_vec(v, al_wrap((i + 1)), n, depth, mmap, lex, m1, t1, menv, cons(ev, acc))

# Macro-expands only depth-0 unquote/unquote-splicing holes inside quasiquote templates.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_mac_exp_qq(form, depth, mmap, lex, mid, tot, menv):
    if vecp(form):
        return xae_mac_exp_qq_vec(form, 0, al_len(form), depth, mmap, lex, mid, tot, menv, None)
    elif (not pairp(form)):
        return (form, mid, tot)
    else:
        hd = head(form)
        tl = tail(form)
        if (symbolp(hd) and
            al_truthy((
                lambda hn:
                    (al_equal(hn, "unquote") or al_equal(hn, "unquote-splicing"))
            )(string_downcase(str(hd)))) and
            pairp(tl) and
            (tail(tl) is None)):
            if al_num_eq(depth, 0):
                v, m1, t1 = xae_mac_exp_expr(head(tl), mmap, lex, 0, mid, tot, menv)
                return ([hd, v], m1, t1)
            else:
                v, m1, t1 = xae_mac_exp_qq(head(tl), al_wrap((depth - 1)), mmap, lex, mid, tot, menv)
                return ([hd, v], m1, t1)
        elif (symbolp(hd) and
            al_equal(string_downcase(str(hd)), "quasiquote") and
            pairp(tl) and
            (tail(tl) is None)):
            v, m1, t1 = xae_mac_exp_qq(head(tl), al_wrap((depth + 1)), mmap, lex, mid, tot, menv)
            return ([hd, v], m1, t1)
        else:
            a, m1, t1 = xae_mac_exp_qq(hd, depth, mmap, lex, mid, tot, menv)
            d, m2, t2 = xae_mac_exp_qq(tl, depth, mmap, lex, m1, t1, menv)
            return (cons(a, d), m2, t2)

# Macro-expands let/let*/par-let initializers while tracking shadowing and preserving any improper tail for validation.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_mac_exp_let_bnds(bnds, mmap, lex, blex, is_star, mid, tot, menv, acc):
    if (not pairp(bnds)):
        return (xae_rev_append_tail(acc, bnds), blex, mid, tot)
    else:
        b = head(bnds)
        if (pairp(b) and pairp(tail(b)) and (tail(tail(b)) is None)):
            v, m1, t1 = xae_mac_exp_expr(head(tail(b)), mmap, (blex if al_truthy(is_star) else lex), 0, mid, tot, menv)
            return xae_mac_exp_let_bnds(tail(bnds), mmap, lex, xae_mac_bind_one(head(b), blex), is_star, m1, t1, menv, cons([head(b), v], acc))
        elif (pairp(b) and (tail(b) is None)):
            return xae_mac_exp_let_bnds(tail(bnds), mmap, lex, xae_mac_bind_one(head(b), blex), is_star, mid, tot, menv, cons(b, acc))
        elif symbolp(b):
            return xae_mac_exp_let_bnds(tail(bnds), mmap, lex, xae_mac_bind_one(b, blex), is_star, mid, tot, menv, cons(b, acc))
        else:
            return xae_mac_exp_let_bnds(tail(bnds), mmap, lex, blex, is_star, mid, tot, menv, cons(b, acc))

# Macro-expands test and body forms across all clauses of a cond expression, preserving any improper tail.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_mac_exp_cond(cls, mmap, lex, mid, tot, menv, acc):
    if (not pairp(cls)):
        return (xae_rev_append_tail(acc, cls), mid, tot)
    else:
        cl = head(cls)
        if pairp(cl):
            ncl, m1, t1 = xae_mac_exp_list(cl, mmap, lex, mid, tot, menv, None)
            return xae_mac_exp_cond(tail(cls), mmap, lex, m1, t1, menv, cons(ncl, acc))
        else:
            return xae_mac_exp_cond(tail(cls), mmap, lex, mid, tot, menv, cons(cl, acc))

# Macro-expands body expressions of case clauses while leaving datum keys unexpanded and preserving improper tails.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_mac_exp_case(cls, mmap, lex, mid, tot, menv, acc):
    if (not pairp(cls)):
        return (xae_rev_append_tail(acc, cls), mid, tot)
    else:
        cl = head(cls)
        if pairp(cl):
            nb, m1, t1 = xae_mac_exp_list(tail(cl), mmap, lex, mid, tot, menv, None)
            return xae_mac_exp_case(tail(cls), mmap, lex, m1, t1, menv, cons(cons(head(cl), nb), acc))
        else:
            return xae_mac_exp_case(tail(cls), mmap, lex, mid, tot, menv, cons(cl, acc))

# Pushes all elements (and dotted tail) of a pattern list onto the pattern-binder extraction stack.
def xae_mac_push_any(xs, stk):
    if (xs is None):
        return stk
    elif pairp(xs):
        return xae_mac_push_any(tail(xs), cons(head(xs), stk))
    else:
        return cons(xs, stk)

# Extracts pattern-bound variable names into the lexical map so macro calls shadowed by match vars are skipped; a
# nested `else` binds like any name (a bare top-level `else` head is handled by `xae-mac-clause-pat-lex`).
def xae_mac_pat_lex(stk, lex):
    if (stk is None):
        return lex
    else:
        p = head(stk)
        rem = tail(stk)
        if ((p is None) or al_eq(p, True) or numberp(p) or stringp(p)):
            return xae_mac_pat_lex(rem, lex)
        elif symbolp(p):
            s = string_downcase(str(p))
            if al_equal(s, "_"):
                return xae_mac_pat_lex(rem, lex)
            else:
                return xae_mac_pat_lex(rem, map_put(lex, s, True))
        elif pairp(p):
            if (symbolp(head(p)) and (al_eq(head(p), sym("quote")) or al_eq(head(p), sym("__xa_vec_lit")))):
                return xae_mac_pat_lex(rem, lex)
            elif al_truthy(xae_t18_ty_pat_p(p)):
                return xae_mac_pat_lex((cons(head(tail(p)), rem) if pairp(tail(p)) else rem), lex)
            elif al_truthy(xae_t18_rec_pat_p(p)):
                it = xae_t18_rec_extract_items(tail(p), None, None)
                return xae_mac_pat_lex(xae_mac_push_any(tail(it), rem), xae_t18_add_binders_set(head(it), lex))
            else:
                return xae_mac_pat_lex(xae_mac_push_any(tail(p), rem), lex)
        else:
            return xae_mac_pat_lex(rem, lex)

# Shadowing scope of one clause pattern: a bare top-level `else` catch-all binds nothing, mirroring the compiler.
def xae_mac_clause_pat_lex(pat, lex):
    if (symbolp(pat) and (not (pat is None)) and al_equal(string_downcase(str(pat)), "else")):
        return lex
    else:
        return xae_mac_pat_lex([pat], lex)

# Macro-expands match/recv-match guards, bodies, and :after timeouts under per-arm scopes, preserving improper tails.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_mac_exp_match(cls, isrecv, mmap, lex, mid, tot, menv, acc):
    if (not pairp(cls)):
        return (xae_rev_append_tail(acc, cls), mid, tot)
    else:
        cl = head(cls)
        if (not (pairp(cl) and pairp(tail(cl)))):
            return xae_mac_exp_match(tail(cls), isrecv, mmap, lex, mid, tot, menv, cons(cl, acc))
        else:
            pat = head(cl)
            crem = tail(cl)
            if (al_truthy(isrecv) and
                pairp(pat) and
                symbolp(head(pat)) and
                al_equal(string_downcase(str(head(pat))), ":after") and
                pairp(tail(pat))):
                nt, m1, t1 = xae_mac_exp_expr(head(tail(pat)), mmap, lex, 0, mid, tot, menv)
                nb, m2, t2 = xae_mac_exp_list(crem, mmap, lex, m1, t1, menv, None)
                return xae_mac_exp_match(tail(cls), isrecv, mmap, lex, m2, t2, menv, cons(cons([head(pat), nt], nb), acc))
            else:
                npat, m0, t0 = xae_t18_mac_exp_pat(pat, mmap, lex, mid, tot, menv)
                nlex = xae_mac_clause_pat_lex(npat, lex)
                if (symbolp(head(crem)) and
                    al_equal(string_downcase(str(head(crem))), ":when") and
                    pairp(tail(crem)) and
                    pairp(tail(tail(crem)))):
                    ng, m1, t1 = xae_mac_exp_expr(head(tail(crem)), mmap, nlex, 0, m0, t0, menv)
                    nb, m2, t2 = xae_mac_exp_list(tail(tail(crem)), mmap, nlex, m1, t1, menv, None)
                    return xae_mac_exp_match(tail(cls), isrecv, mmap, lex, m2, t2, menv, cons(cons(npat, cons(head(crem), cons(ng, nb))), acc))
                else:
                    nb, m1, t1 = xae_mac_exp_list(crem, mmap, nlex, m0, t0, menv, None)
                    return xae_mac_exp_match(tail(cls), isrecv, mmap, lex, m1, t1, menv, cons(cons(npat, nb), acc))

# Macro-expands ->> pipeline steps, preserving any improper tail for downstream validation.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_mac_exp_tsteps(sts, mmap, lex, mid, tot, menv, acc):
    if (not pairp(sts)):
        return (xae_rev_append_tail(acc, sts), mid, tot)
    else:
        st = head(sts)
        if (pairp(st) and symbolp(head(st))):
            na, m1, t1 = xae_mac_exp_list(tail(st), mmap, lex, mid, tot, menv, None)
            return xae_mac_exp_tsteps(tail(sts), mmap, lex, m1, t1, menv, cons(cons(head(st), na), acc))
        elif (pairp(st) and pairp(head(st)) and al_truthy(xae_proper_list_p(st))):
            ns, m1, t1 = xae_mac_exp_list(st, mmap, lex, mid, tot, menv, None)
            return xae_mac_exp_tsteps(tail(sts), mmap, lex, m1, t1, menv, cons(ns, acc))
        else:
            return xae_mac_exp_tsteps(tail(sts), mmap, lex, mid, tot, menv, cons(st, acc))

# Core recursive macro expander enforcing lexical shadowing, depth limit (256), and total count limit (200,000).
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_mac_exp_expr(expr, mmap, lex, step, mid, tot, menv):
    if (not pairp(expr)):
        return (expr, mid, tot)
    elif (al_num_eq(step, 0) and (not al_truthy(xae_mac_uses_any([expr], mmap)))):
        return (expr, mid, tot)
    elif (not al_truthy(xae_proper_list_p(expr))):
        if (symbolp(head(expr)) and
            al_truthy((
                lambda hn:
                    (al_bool((hn in mmap)) and al_bool((not (hn in lex))))
            )(string_downcase(str(head(expr)))))):
            return xae_raise(("Malformed macro call: improper argument list in " + str(head(expr))))
        else:
            return (expr, mid, tot)
    else:
        hd = head(expr)
        args = tail(expr)
        if (not symbolp(hd)):
            return xae_mac_exp_list(expr, mmap, lex, mid, tot, menv, None)
        else:
            hn = string_downcase(str(hd))
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return (expr, mid, tot)
            elif (al_equal(hn, "quasiquote") and pairp(args) and (tail(args) is None)):
                v, m1, t1 = xae_mac_exp_qq(head(args), 0, mmap, lex, mid, tot, menv)
                return ([hd, v], m1, t1)
            elif ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and pairp(args)):
                nb, blex, m1, t1 = xae_mac_exp_let_bnds(head(args), mmap, lex, lex, al_equal(hn, "let*"), mid, tot, menv, None)
                nbody, m2, t2 = xae_mac_exp_list(tail(args), mmap, blex, m1, t1, menv, None)
                return (cons(hd, cons(nb, nbody)), m2, t2)
            elif ((al_equal(hn, "bind") or al_equal(hn, "mv-let")) and pairp(args) and pairp(tail(args))):
                np, m1, t1 = xae_mac_exp_expr(head(tail(args)), mmap, lex, 0, mid, tot, menv)
                nbody, m2, t2 = xae_mac_exp_list(tail(tail(args)), mmap, xae_mac_bind_ps(head(args), lex), m1, t1, menv, None)
                return (cons(hd, cons(head(args), cons(np, nbody))), m2, t2)
            elif (al_equal(hn, "lambda") and pairp(args)):
                after = tail(args)
                hasret = (
                    pairp(after) and
                    (
                        symbolp(head(after)) and
                        (al_equal(string_downcase(str(head(after))), "->") and pairp(tail(after)))
                    )
                )
                nlex = xae_mac_bind_ps(head(args), lex)
                if al_truthy(hasret):
                    nbody, m1, t1 = xae_mac_exp_list(tail(tail(after)), mmap, nlex, mid, tot, menv, None)
                    return (cons(hd, cons(head(args), cons(head(after), cons(head(tail(after)), nbody)))), m1, t1)
                else:
                    nbody, m1, t1 = xae_mac_exp_list(after, mmap, nlex, mid, tot, menv, None)
                    return (cons(hd, cons(head(args), nbody)), m1, t1)
            elif al_equal(hn, "cond"):
                ncls, m1, t1 = xae_mac_exp_cond(args, mmap, lex, mid, tot, menv, None)
                return (cons(hd, ncls), m1, t1)
            elif (al_equal(hn, "case") and pairp(args)):
                nk, m1, t1 = xae_mac_exp_expr(head(args), mmap, lex, 0, mid, tot, menv)
                ncls, m2, t2 = xae_mac_exp_case(tail(args), mmap, lex, m1, t1, menv, None)
                return (cons(hd, cons(nk, ncls)), m2, t2)
            elif (al_equal(hn, "match") and pairp(args)):
                ns, m1, t1 = xae_mac_exp_expr(head(args), mmap, lex, 0, mid, tot, menv)
                ncls, m2, t2 = xae_mac_exp_match(tail(args), None, mmap, lex, m1, t1, menv, None)
                return (cons(hd, cons(ns, ncls)), m2, t2)
            elif al_equal(hn, "recv-match"):
                ncls, m1, t1 = xae_mac_exp_match(args, True, mmap, lex, mid, tot, menv, None)
                return (cons(hd, ncls), m1, t1)
            elif ((al_equal(hn, "if-some") or al_equal(hn, "when-some")) and pairp(args)):
                return xae_t18_mac_exp_some(hd, hn, args, mmap, lex, mid, tot, menv)
            elif ((al_equal(hn, "if-match") or al_equal(hn, "when-match")) and
                pairp(args) and
                pairp(tail(args)) and
                pairp(tail(tail(args)))):
                return xae_t18_mac_exp_ifmatch(hd, hn, args, mmap, lex, mid, tot, menv)
            elif (al_equal(hn, "->>") and pairp(args)):
                nf, m1, t1 = xae_mac_exp_expr(head(args), mmap, lex, 0, mid, tot, menv)
                nsts, m2, t2 = xae_mac_exp_tsteps(tail(args), mmap, lex, m1, t1, menv, None)
                return (cons(hd, cons(nf, nsts)), m2, t2)
            elif ((hn in mmap) and (not (hn in lex))):
                if (step >= 256):
                    return xae_raise(("Macro expansion depth limit exceeded in " + hn))
                elif (head(tot) >= 200000):
                    return xae_raise("Macro expansion count limit exceeded")
                else:
                    ex, gm2 = xae_mac_apply(mmap.get(hn), args, mid, menv, tail(tot))
                    return xae_mac_exp_expr(xae_mres_out(ex, mmap.get(hn), lex), mmap, lex, al_wrap((step + 1)), (mid + 1), cons(al_wrap((head(tot) + 1)), gm2), menv)
            else:
                na, m1, t1 = xae_mac_exp_list(args, mmap, lex, mid, tot, menv, None)
                return (cons(hd, na), m1, t1)

# Repeatedly expands a top-level macro call until its head is no longer a macro, enforcing depth/count limits; each
# output of a macro of the module the call sits in resolves against `lex` (xae-mres-out).
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_mac_exp_top_mac(f, mmap, step, mid, tot, menv, lex):
    if (pairp(f) and symbolp(head(f)) and (string_downcase(str(head(f))) in mmap)):
        hn = string_downcase(str(head(f)))
        if (not al_truthy(xae_proper_list_p(f))):
            return xae_raise(("Malformed macro call in " + hn))
        elif (step >= 256):
            return xae_raise(("Macro expansion depth limit exceeded in " + hn))
        elif (head(tot) >= 200000):
            return xae_raise("Macro expansion count limit exceeded")
        else:
            ex, gm2 = xae_mac_apply(mmap.get(hn), tail(f), mid, menv, tail(tot))
            return xae_mac_exp_top_mac(xae_mres_out(ex, mmap.get(hn), lex), mmap, al_wrap((step + 1)), (mid + 1), cons(al_wrap((head(tot) + 1)), gm2), menv, lex)
    else:
        return (f, mid, tot)

# Macro-expands inline refinement predicates on typed (name type pred) parameters.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_mac_exp_params(ps, mmap, lex, mid, tot, menv, acc):
    if (not pairp(ps)):
        return (reverse(acc), mid, tot)
    else:
        p = head(ps)
        if (pairp(p) and al_num_eq(xae_proper_list_len_loop(p, 0), 3)):
            np, m1, t1 = xae_mac_exp_expr(nth(2, p), mmap, lex, 0, mid, tot, menv)
            return xae_mac_exp_params(tail(ps), mmap, lex, m1, t1, menv, cons([head(p), head(tail(p)), np], acc))
        else:
            return xae_mac_exp_params(tail(ps), mmap, lex, mid, tot, menv, cons(p, acc))

# Re-wraps macro-expanded forms emitted inside a module body with __xa_mod_top ownership tags.
def xae_mac_wrap_mtop_onto(own, xs, acc):
    if (xs is None):
        return acc
    else:
        return xae_mac_wrap_mtop_onto(own, tail(xs), cons([sym("__xa_mod_top"), own, head(xs)], acc))

# Checks whether a 2-element return-type form (t0 p0) carries a refinement predicate eligible for macro expansion rather than a compound type constructor.
def xae_mac_ret_refinement_p(rawret) -> bool:
    if (pairp(rawret) and
        al_num_eq(xae_proper_list_len_loop(rawret, 0), 2) and
        pairp(head(tail(rawret)))):
        t0 = head(rawret)
        p0 = head(tail(rawret))
        if (symbolp(t0) and (not (t0 is None))):
            ts = string_downcase(str(t0))
            if (al_equal(ts, "values") or
                al_equal(ts, "fn") or
                al_equal(ts, "function") or
                al_equal(ts, "struct") or
                al_equal(ts, "?") or
                al_equal(ts, "tuple")):
                return None
            elif (al_equal(ts, "list") or
                al_equal(ts, "vec") or
                al_equal(ts, "pvec") or
                al_equal(ts, "!vec") or
                al_equal(ts, "map") or
                al_equal(ts, "!map") or
                al_equal(ts, "pair") or
                al_equal(ts, "future")):
                return al_or(xae_ret_mentions_result_p(p0), lambda: xae_ret_pred_head_p(p0))
            else:
                return True
        else:
            return True
    else:
        return None

# Expands user macros inside every `def` member of an impl block (its parameters, return refinement and body),
# leaving any other member for the impl validation to reject, as the compiler expands an impl method once Pass A
# has lowered it to an ordinary definition.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_mac_exp_impl_members(ms, mmap, mid, tot, menv, acc, own, cmap):
    if (not pairp(ms)):
        return (reverse(acc), mid, tot)
    else:
        m = head(ms)
        if (pairp(m) and al_truthy(xae_impl_def_head_p(head(m)))):
            out, m1, t1 = xae_mac_exp_top_loop([m], mmap, mid, tot, menv, None, own, cmap)
            return xae_mac_exp_impl_members(tail(ms), mmap, m1, t1, menv, xae_rev_append(out, acc), own, cmap)
        else:
            return xae_mac_exp_impl_members(tail(ms), mmap, mid, tot, menv, cons(m, acc), own, cmap)

# Expands top-level forms (splicing progn outputs, rejecting emitted modules and imports, and expanding defs/laws).
# `own` names the module whose `__xa_mod_top` form is being expanded (nil elsewhere) and `cmap` is the wave's
# resolution candidate map (xae-mres-cands): together they seed the module context of each definition and expression.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_mac_exp_top_loop(todo, mmap, mid, tot, menv, acc, own, cmap):
    if (todo is None):
        return (reverse(acc), mid, tot)
    else:
        f = head(todo)
        rem = tail(todo)
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "module"):
                return xae_raise("Macro expansion cannot emit (module ...) declarations")
            elif al_equal(hn, "import"):
                return xae_raise("Macro expansion cannot emit (import ...) declarations")
            elif al_equal(hn, "defmacro"):
                if (pairp(tail(f)) and symbolp(head(tail(f))) and (string_downcase(str(head(tail(f)))) in mmap)):
                    return xae_mac_exp_top_loop(rem, mmap, mid, tot, menv, acc, own, cmap)
                elif (al_truthy(xae_mac_uses_any([f], mmap)) and (xae_proper_list_len_loop(f, 0) >= 4)):
                    mlex = xae_mac_bind_ps(nth(2, f), {})
                    nb, m1, t1 = xae_mac_exp_list(tail(tail(tail(f))), mmap, mlex, mid, tot, menv, None)
                    return xae_mac_exp_top_loop(rem, mmap, m1, t1, menv, cons(cons(head(f), cons(head(tail(f)), cons(nth(2, f), nb))), acc), own, cmap)
                else:
                    return xae_mac_exp_top_loop(rem, mmap, mid, tot, menv, cons(f, acc), own, cmap)
            elif (hn in mmap):
                ef, m1, t1 = xae_mac_exp_top_mac(f, mmap, 0, mid, tot, menv, xae_mres_ctx(own, cmap))
                if (pairp(ef) and
                    symbolp(head(ef)) and
                    al_equal(string_downcase(str(head(ef))), "progn") and
                    al_truthy(xae_proper_list_p(ef))):
                    return xae_mac_exp_top_loop(append(xae_mac_flat_progns(tail(ef), None), rem), mmap, m1, t1, menv, acc, own, cmap)
                else:
                    return xae_mac_exp_top_loop(cons(ef, rem), mmap, m1, t1, menv, acc, own, cmap)
            elif (al_equal(hn, "progn") and
                al_truthy(xae_proper_list_p(f)) and
                al_truthy(xae_mac_uses_any([f], mmap))):
                return xae_mac_exp_top_loop(append(xae_mac_flat_progns(tail(f), None), rem), mmap, mid, tot, menv, acc, own, cmap)
            elif ((al_equal(hn, "impl") or al_equal(hn, "trait")) and
                al_truthy(xae_proper_list_p(f)) and
                pairp(tail(f)) and
                al_truthy(xae_mac_uses_any([f], mmap))):
                ms, m1, t1 = xae_mac_exp_impl_members(tail(tail(f)), mmap, mid, tot, menv, None, own, cmap)
                return xae_mac_exp_top_loop(rem, mmap, m1, t1, menv, cons(cons(head(f), cons(head(tail(f)), ms)), acc), own, cmap)
            elif (al_equal(hn, "struct") or
                al_equal(hn, "defstruct") or
                al_equal(hn, "data") or
                al_equal(hn, "type") or
                al_equal(hn, "export") or
                al_equal(hn, "extern-c") or
                al_equal(hn, "export-c") or
                al_equal(hn, "trait") or
                al_equal(hn, "impl")):
                return xae_mac_exp_top_loop(rem, mmap, mid, tot, menv, cons(f, acc), own, cmap)
            elif (not al_truthy(xae_mac_uses_any([f], mmap))):
                return xae_mac_exp_top_loop(rem, mmap, mid, tot, menv, cons(f, acc), own, cmap)
            elif (al_equal(hn, "__xa_mod_top") and al_num_eq(xae_proper_list_len_loop(f, 0), 3)):
                own2 = head(tail(f))
                inn = nth(2, f)
                eout, m1, t1 = xae_mac_exp_top_loop([inn], mmap, mid, tot, menv, None, own2, cmap)
                return xae_mac_exp_top_loop(rem, mmap, m1, t1, menv, xae_mac_wrap_mtop_onto(own2, eout, acc), own, cmap)
            elif ((al_equal(hn, "law") or al_equal(hn, "bidi-law") or al_equal(hn, "verify-theorem")) and
                al_num_eq(xae_proper_list_len_loop(f, 0), 5)):
                lex = xae_mac_bind_ps(nth(2, f), xae_mres_ctx(own, cmap))
                e1, m1, t1 = xae_mac_exp_expr(nth(3, f), mmap, lex, 0, mid, tot, menv)
                e2, m2, t2 = xae_mac_exp_expr(nth(4, f), mmap, lex, 0, m1, t1, menv)
                return xae_mac_exp_top_loop(rem, mmap, m2, t2, menv, cons([head(f), head(tail(f)), nth(2, f), e1, e2], acc), own, cmap)
            elif ((al_equal(hn, "def") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun-local")) and
                pairp(tail(f)) and
                pairp(tail(tail(f))) and
                pairp(tail(tail(tail(f))))):
                ps = nth(2, f)
                lex = xae_mac_bind_ps(ps, xae_mres_ctx(xae_mres_def_mod(own, head(tail(f))), cmap))
                after = tail(tail(tail(f)))
                has_ret = (
                    pairp(after) and
                    (
                        symbolp(head(after)) and
                        (
                            al_equal(string_downcase(str(head(after))), "->") and
                            (pairp(tail(after)) and pairp(tail(tail(after))))
                        )
                    )
                )
                after1 = (tail(tail(after)) if al_truthy(has_ret) else after)
                has_cap = ((xae_mac_cap_spec_p(head(after1)) if pairp(tail(after1)) else None) if pairp(after1) else None)
                body = (tail(after1) if al_truthy(has_cap) else after1)
                nps, m0, t0 = xae_mac_exp_params(ps, mmap, lex, mid, tot, menv, None)
                nret, m1, t1 = (
    (
        lambda rp, mr, tr:
            ([head(head(tail(after))), rp], mr, tr)
    )(*(xae_mac_exp_expr(head(tail(head(tail(after)))), mmap, map_put(lex, "result", True), 0, m0, t0, menv)))
    if (al_truthy(has_ret) and al_truthy(xae_mac_ret_refinement_p(head(tail(after)))))
    else ((head(tail(after)) if al_truthy(has_ret) else None), m0, t0)
)
                nb, m2, t2 = xae_mac_exp_list(body, mmap, lex, m1, t1, menv, None)
                wcap = (cons(head(after1), nb) if al_truthy(has_cap) else nb)
                wret = (cons(head(after), cons(nret, wcap)) if al_truthy(has_ret) else wcap)
                nf = cons(head(f), cons(head(tail(f)), cons(nps, wret)))
                return xae_mac_exp_top_loop(rem, mmap, m2, t2, menv, cons(nf, acc), own, cmap)
            else:
                ef, m1, t1 = xae_mac_exp_expr(f, mmap, xae_mres_ctx(own, cmap), 0, mid, tot, menv)
                return xae_mac_exp_top_loop(rem, mmap, m1, t1, menv, cons(ef, acc), own, cmap)
        else:
            return xae_mac_exp_top_loop(rem, mmap, mid, tot, menv, cons(f, acc), own, cmap)

# Checks whether a def/defun carries a capability annotation so impure helpers are excluded from the macro env.
def xae_mac_def_has_cap_p(f):
    after = tail(tail(tail(f)))
    has_ret = (
        pairp(after) and
        (
            symbolp(head(after)) and
            (
                al_equal(string_downcase(str(head(after))), "->") and
                (pairp(tail(after)) and pairp(tail(tail(after))))
            )
        )
    )
    after1 = (tail(tail(after)) if al_truthy(has_ret) else after)
    return ((xae_mac_cap_spec_p(head(after1)) if pairp(tail(after1)) else None) if pairp(after1) else None)

# Single pass marking helper functions as blocked if they reference any currently blocked macro or helper.
def xae_mac_blocked_pass(forms, blocked, changed):
    if (forms is None):
        return cons(blocked, changed)
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            pairp(tail(f)) and
            (not (xae_def_hdr_name(head(tail(f))) is None))):
            hn = string_downcase(str(head(f)))
            if ((al_equal(hn, "def") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun-local")) and
                pairp(tail(tail(f))) and
                pairp(tail(tail(tail(f))))):
                nm = string_downcase(str(xae_def_hdr_name(head(tail(f)))))
                hlex = xae_mac_bind_ps(nth(2, f), {})
                if ((not (nm in blocked)) and
                    al_truthy(xae_mac_uses_code(xae_mac_push_lex(tail(tail(tail(f))), hlex, None), blocked))):
                    return xae_mac_blocked_pass(tail(forms), map_put(blocked, nm, True), True)
                else:
                    return xae_mac_blocked_pass(tail(forms), blocked, changed)
            else:
                return xae_mac_blocked_pass(tail(forms), blocked, changed)
        else:
            return xae_mac_blocked_pass(tail(forms), blocked, changed)

# Computes the transitive closure of definitions depending on active macros so wave expansion orders dependencies.
def xae_mac_blocked_closure(forms, blocked):
    r = xae_mac_blocked_pass(forms, blocked, None)
    if al_truthy(tail(r)):
        return xae_mac_blocked_closure(forms, head(r))
    else:
        return head(r)

# Evaluates a pure helper or type form into the sandboxed macro env, skipping forms that depend on unexpanded macro types.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_mac_try_eval(f, menv):
    res = catch_return(lambda: (lambda _v, ng: cons(xae_ok_sentinel, ng))(*(xae_eval(f, menv))))
    if (pairp(res) and al_eq(head(res), xae_ok_sentinel)):
        return tail(res)
    else:
        return menv

# Registers unblocked defmacros (consuming `mac:` authcounts and rejecting forged `/` macros) and evaluates pure helpers into the macro env.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_mac_prep_wave(forms, blocked, menv, mmap, privmap, hasauth, authcounts):
    if (forms is None):
        return (menv, mmap, authcounts)
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "defmacro"):
                mname = string_downcase(str(head(tail(f))))
                raw_body = tail(tail(tail(f)))
                body0 = (head(raw_body) if (tail(raw_body) is None) else cons(sym("progn"), raw_body))
                mlex = xae_mac_bind_ps(nth(2, f), {})
                if al_truthy(xae_mac_uses_code([cons(body0, mlex)], blocked)):
                    return xae_mac_prep_wave(tail(forms), blocked, menv, mmap, privmap, hasauth, authcounts)
                else:
                    _nx = xae_mac_chk_no_xam([f])
                    ps = xae_mac_parse_params(nth(2, f), {}, None, mname)
                    body1 = xae_mac_rw_gs(body0, None, 0)
                    own0 = xae_mod_priv_of_fn(mname)
                    mkey = (("mac:" + mname) if ((not (own0 is None)) and al_truthy(hasauth)) else "")
                    has_mkey = (al_bool((al_len(mkey) > 0)) and al_bool((mkey in authcounts)))
                    mcnt = (authcounts.get(mkey) if al_truthy(has_mkey) else 0)
                    _redef = (
                        xae_raise(("Module error: identifier cannot contain '/': " + str(head(tail(f)))))
                        if (al_truthy(has_mkey) and (mcnt <= 0))
                        else True
                    )
                    mac_own = (own0 if (al_truthy(has_mkey) and (mcnt > 0)) else None)
                    ac2 = (authcounts if (mac_own is None) else map_put(authcounts, mkey, al_wrap((mcnt - 1))))
                    return xae_mac_prep_wave(tail(forms), blocked, menv, map_put(mmap, mname, [mname, head(ps), tail(ps), body1, xae_mac_mg_ids([body0], None), privmap, mac_own]), privmap, hasauth, ac2)
            elif (al_equal(hn, "def") or
                al_equal(hn, "defun") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun-local")):
                fnm = (xae_def_hdr_name(head(tail(f))) if pairp(tail(f)) else None)
                nm = (string_downcase(str(fnm)) if (not (fnm is None)) else "")
                if (al_truthy(xae_mac_xam_pfx_p(nm)) or
                    al_truthy(xae_mac_def_has_cap_p(f)) or
                    (pairp(tail(tail(f))) and
                        pairp(tail(tail(tail(f)))) and
                        al_truthy(xae_mac_uses_code(xae_mac_push_lex(tail(tail(tail(f))), xae_mac_bind_ps(nth(2, f), {}), None), blocked)))):
                    return xae_mac_prep_wave(tail(forms), blocked, menv, mmap, privmap, hasauth, authcounts)
                else:
                    return xae_mac_prep_wave(tail(forms), blocked, xae_mac_try_eval(f, menv), mmap, privmap, hasauth, authcounts)
            elif (al_equal(hn, "struct") or
                al_equal(hn, "defstruct") or
                al_equal(hn, "data") or
                al_equal(hn, "type")):
                if al_truthy(xae_mac_uses_code([cons(f, {})], blocked)):
                    return xae_mac_prep_wave(tail(forms), blocked, menv, mmap, privmap, hasauth, authcounts)
                else:
                    return xae_mac_prep_wave(tail(forms), blocked, xae_mac_try_eval(f, menv), mmap, privmap, hasauth, authcounts)
            else:
                return xae_mac_prep_wave(tail(forms), blocked, menv, mmap, privmap, hasauth, authcounts)
        else:
            return xae_mac_prep_wave(tail(forms), blocked, menv, mmap, privmap, hasauth, authcounts)

# Rejects programs that define the same symbol as both a function and a defmacro.
def xae_mac_chk_fn_clash(forms, mset):
    if (not pairp(forms)):
        return True
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            pairp(tail(f)) and
            (not (xae_def_hdr_name(head(tail(f))) is None))):
            hn = string_downcase(str(head(f)))
            nm = string_downcase(str(xae_def_hdr_name(head(tail(f)))))
            if ((al_equal(hn, "def") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun-local")) and
                (nm in mset)):
                return xae_raise(("Name defined as both a function and a macro: " + nm))
            else:
                return xae_mac_chk_fn_clash(tail(forms), mset)
        else:
            return xae_mac_chk_fn_clash(tail(forms), mset)

# Iterates multi-wave macro expansion (up to 16 meta-passes), consuming `mac:` authcounts per wave, enforcing
# per-expansion module privacy, and returning `(values final-forms remaining-authcounts)`.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_mac_run_waves_acc(forms, start_id, pass_num, seen_macs, unqual, privmap, hasauth, authcounts):
    seen2 = xae_trait_macro_names(forms, seen_macs)
    _tchk = (
        ((xae_trait_chk_macros(forms, seen2) if (al_len(seen2) > 0) else True), (xae_trait_chk_unqual_imports(forms, unqual) if (al_len(unqual) > 0) else True), (xae_trait_chk_unqual_names(forms, unqual) if (al_len(unqual) > 0) else True))[-1]
        if al_truthy(xae_has_trait_p(forms))
        else True
    )
    if (not al_truthy(xae_has_defmacro_p(forms))):
        return (forms, authcounts)
    elif (pass_num >= 16):
        return xae_raise("Macro expansion meta-pass limit exceeded (max 16)")
    else:
        all_mset = xae_mac_collect_set(forms, {})
        _clash = xae_mac_chk_fn_clash(forms, all_mset)
        blocked = xae_mac_blocked_closure(forms, all_mset)
        menv0 = xae_make_pure_env()
        menv1 = xae_genv_with_structs(menv0, xae_prescan_type_decls_soft(forms, xae_genv_structs(menv0)))
        menv, mmap, ac2 = xae_mac_prep_wave(forms, blocked, menv1, {}, privmap, hasauth, authcounts)
        if al_num_eq(al_len(mmap), 0):
            return xae_raise("Macro dependency cycle: no defmacro can expand without another active defmacro")
        else:
            nforms, nid, _tot = xae_mac_exp_top_loop(forms, mmap, start_id, cons(0, xae_mac_mg_collect([forms], {})), menv, None, None, xae_mres_cands(forms))
            return xae_mac_run_waves_acc(nforms, nid, al_wrap((pass_num + 1)), seen2, unqual, privmap, hasauth, ac2)

# Rejects a top-level `(export ...)` of a private module symbol (impl helpers and specializations included, through
# `xae-mod-priv-hit`) with the compiler's `xa-mod-chk-export-priv` diagnostic.
def xae_mod_chk_export_priv(syms, privmap: XaeStrMap) -> bool:
    if (not pairp(syms)):
        return True
    elif (symbolp(head(syms)) and
        (not (head(syms) is None)) and
        (not (xae_mod_priv_hit(string_downcase(str(head(syms))), privmap) is None))):
        return xae_raise(("Module error: cannot export private module symbol " + str(head(syms))))
    else:
        return xae_mod_chk_export_priv(tail(syms), privmap)

# Normalize f64 literals in code position -> (quote <f64>) before macro expansion
# (matching the compiler's xa-norm-vec-lits AST view while keeping vecp as vecp).
# Iteratively scans an AST to check whether any f64 literal is present before running normalization.
def xae_nfl_has_f64(stk):
    if (stk is None):
        return None
    else:
        x = head(stk)
        if pairp(x):
            return xae_nfl_has_f64(cons(head(x), cons(tail(x), tail(stk))))
        elif vecp(x):
            return xae_nfl_has_f64(xae_push_vec_work(x, al_wrap((al_len(x) - 1)), tail(stk)))
        elif f64p(x):
            return True
        else:
            return xae_nfl_has_f64(tail(stk))

# Pushes vector elements in index order paired with their normalization mode onto the iterative f64-literal stack.
def xae_nfl_push_vec_elems(v, i, mode, acc):
    if (i < 0):
        return acc
    else:
        return xae_nfl_push_vec_elems(v, al_wrap((i - 1)), mode, cons(cons(mode, al_at(v, i)), acc))

# Collects pair-chain elements in reverse order for iterative f64-literal AST traversal.
def xae_nfl_rev_kids(x, acc):
    if pairp(x):
        return xae_nfl_rev_kids(tail(x), cons(head(x), acc))
    else:
        return acc

# Pushes reversed list children onto the f64-literal normalization stack with distinct modes for positions 0, 1, and >=2.
def xae_nfl_pk3(rev, i, ma, mb, mc, stk):
    if (rev is None):
        return stk
    else:
        m = (ma if al_num_eq(i, 0) else (mb if al_num_eq(i, 1) else mc))
        return xae_nfl_pk3(tail(rev), al_wrap((i - 1)), ma, mb, mc, cons(cons(m, head(rev)), stk))

# Counts cons cells along the spine of a possibly improper list for iterative f64-literal reconstruction.
def xae_nfl_list_len(x, n):
    if pairp(x):
        return xae_nfl_list_len(tail(x), al_wrap((n + 1)))
    else:
        return n

# Returns the terminating tail (nil or dotted cdr) of a pair chain for f64-literal reconstruction.
def xae_nfl_list_tail(x):
    if pairp(x):
        return xae_nfl_list_tail(tail(x))
    else:
        return x

# Pops n reconstructed child values from a value stack onto a target tail (list or dotted atom).
def xae_nfl_pop_n(n: int, vals: list[Any], acc) -> tuple[Any, Any]:
    if al_num_eq(n, 0):
        return cons(acc, vals)
    else:
        return xae_nfl_pop_n(al_wrap((n - 1)), tail(vals), cons(head(vals), acc))

# True when rebuilt spine `a` has every element and its terminal tail `eq` to `b` (for O(n) copy-on-write).
def xae_nfl_same_p(a, b):
    if al_eq(a, b):
        return True
    elif (pairp(a) and pairp(b) and al_eq(head(a), head(b))):
        return xae_nfl_same_p(tail(a), tail(b))
    else:
        return None

# True when rebuilt element list `xs` matches vector `v` from index `i` elementwise by `eq`.
def xae_nfl_vec_same_p(xs, v, i):
    if (xs is None):
        return True
    else:
        return (xae_nfl_vec_same_p(tail(xs), v, al_wrap((i + 1))) if al_eq(head(xs), al_at(v, i)) else None)

# Wraps an f64 literal as (quote x) in code position, leaves it bare in quoted data and quasiquote templates, and rejects it as a case key.
def xae_nfl_f64_atom(kind, x):
    if (al_num_eq(kind, 4) or (kind >= 10)):
        return x
    elif al_num_eq(kind, 6):
        return xae_raise("Float literal not allowed as a case key (case keys are symbols, integers and strings; compare floats with f64= in an if)")
    else:
        return [sym("quote"), x]

# Keeps case-key rejection mode and quasiquote nesting mode inside vectors while treating other vector contents as quoted data.
def xae_nfl_vec_mode(kind):
    if al_num_eq(kind, 6):
        return kind
    elif (kind >= 10):
        return kind
    else:
        return 4

# Selects child traversal modes (code, quoted data, quasiquote template, case clause, case key) based on parent mode and head symbol.
def xae_nfl_modes(kind, hn):
    if al_num_eq(kind, 4):
        return [4, 4, 4]
    elif al_num_eq(kind, 6):
        return [6, 6, 6]
    elif al_num_eq(kind, 5):
        return [6, 1, 1]
    elif al_equal(hn, "quote"):
        return [1, 4, 4]
    elif al_equal(hn, "quasiquote"):
        return [1, 10, 10]
    elif al_equal(hn, "case"):
        return [1, 1, 5]
    elif al_equal(hn, "__xa_vec_lit"):
        return [4, 4, 4]
    else:
        return [1, 1, 1]

# Schedules child normalization for a pair inside a quasiquote template (kind >= 10), keeping __xa_vec_lit
# elements at kind, stepping depth on 1-arg unquote/unquote-splicing/quasiquote, and walking ordinary pairs cons-by-cons.
def xae_nfl_visit_qq_pair(kind, x, stk, vals):
    hd = head(x)
    tl = tail(x)
    hn = (string_downcase(str(hd)) if symbolp(hd) else "")
    if al_equal(hn, "__xa_vec_lit"):
        n = xae_nfl_list_len(x, 0)
        dtl = xae_nfl_list_tail(x)
        stk1 = (
            cons(cons(kind, dtl), cons(cons(7, cons(n, x)), stk))
            if (not (dtl is None))
            else cons(cons(2, [n, None, x]), stk)
        )
        return xae_nfl_loop(xae_nfl_pk3(xae_nfl_rev_kids(x, None), al_wrap((n - 1)), kind, kind, kind, stk1), vals)
    elif ((al_equal(hn, "unquote") or al_equal(hn, "unquote-splicing")) and
        pairp(tl) and
        (tail(tl) is None)):
        nk = (1 if al_num_eq(kind, 10) else al_wrap((kind - 1)))
        return xae_nfl_loop(cons(cons(1, hd), cons(cons(nk, head(tl)), cons(cons(2, [2, None, x]), stk))), vals)
    elif (al_equal(hn, "quasiquote") and pairp(tl) and (tail(tl) is None)):
        return xae_nfl_loop(cons(cons(1, hd), cons(cons(al_wrap((kind + 1)), head(tl)), cons(cons(2, [2, None, x]), stk))), vals)
    else:
        return xae_nfl_loop(cons(cons(kind, hd), cons(cons(kind, tl), cons(cons(8, x), stk))), vals)

# Expands a pair node into child work items and a reconstruction frame on the iterative f64-literal normalizer stack.
def xae_nfl_visit_pair(kind, x, stk, vals):
    if (kind >= 10):
        return xae_nfl_visit_qq_pair(kind, x, stk, vals)
    else:
        n = xae_nfl_list_len(x, 0)
        tl = xae_nfl_list_tail(x)
        hn = (string_downcase(str(head(x))) if symbolp(head(x)) else "")
        md = xae_nfl_modes(kind, hn)
        stk1 = (
            cons(cons(nth(2, md), tl), cons(cons(7, cons(n, x)), stk))
            if ((not (tl is None)) and (al_num_eq(kind, 4) or (al_num_eq(kind, 6) and f64p(tl))))
            else cons(cons(2, [n, tl, x]), stk)
        )
        return xae_nfl_loop(xae_nfl_pk3(xae_nfl_rev_kids(x, None), al_wrap((n - 1)), head(md), nth(1, md), nth(2, md), stk1), vals)

# Dispatches a single node (pair, vector, f64, or other atom) during iterative f64-literal normalization.
def xae_nfl_visit(kind, x, stk, vals):
    if pairp(x):
        return xae_nfl_visit_pair(kind, x, stk, vals)
    elif vecp(x):
        n = al_len(x)
        return xae_nfl_loop(xae_nfl_push_vec_elems(x, al_wrap((n - 1)), xae_nfl_vec_mode(kind), cons(cons(3, cons(n, x)), stk)), vals)
    elif f64p(x):
        return xae_nfl_loop(stk, cons(xae_nfl_f64_atom(kind, x), vals))
    else:
        return xae_nfl_loop(stk, cons(x, vals))

# Iterative stack machine normalizing code-position f64 literals to (quote <f64>) and rejecting float case keys,
# reusing unchanged pairs and vectors by identity (`eq`) so shared datums never split.
def xae_nfl_loop(stk, vals):
    if (stk is None):
        return head(vals)
    else:
        fr = head(stk)
        kind = head(fr)
        x = tail(fr)
        if al_num_eq(kind, 2):
            pr = xae_nfl_pop_n(head(x), vals, nth(1, x))
            return xae_nfl_loop(tail(stk), cons((nth(2, x) if al_truthy(xae_nfl_same_p(head(pr), nth(2, x))) else head(pr)), tail(pr)))
        elif al_num_eq(kind, 3):
            pr = xae_nfl_pop_n(head(x), vals, None)
            return xae_nfl_loop(tail(stk), cons((tail(x) if al_truthy(xae_nfl_vec_same_p(head(pr), tail(x), 0)) else vec(*head(pr))), tail(pr)))
        elif al_num_eq(kind, 7):
            pr = xae_nfl_pop_n(head(x), tail(vals), head(vals))
            return xae_nfl_loop(tail(stk), cons((tail(x) if al_truthy(xae_nfl_same_p(head(pr), tail(x))) else head(pr)), tail(pr)))
        elif al_num_eq(kind, 8):
            a = head(tail(vals))
            d = head(vals)
            return xae_nfl_loop(tail(stk), cons((x if (al_eq(a, head(x)) and al_eq(d, tail(x))) else cons(a, d)), tail(tail(vals))))
        else:
            return xae_nfl_visit(kind, x, tail(stk), vals)

# Fast-path entry normalizing code-position f64 literals only when the program actually contains an f64 value.
def xae_norm_f64_lits(forms):
    if al_truthy(xae_nfl_has_f64([forms])):
        return xae_nfl_loop([cons(1, forms)], None)
    else:
        return forms

# macro-time helper copies only serve the macro expansion: drop them from the expanded program
def xae_mh_copy_form_p(f):
    fnm = (
        xae_def_hdr_name(head(tail(f)))
        if (pairp(f) and symbolp(head(f)) and pairp(tail(f)))
        else None
    )
    return (
        (
            al_bool((string_find(string_downcase(str(fnm)), "/__xa_mh_", 0) >= 0))
            if al_truthy((
                lambda hn:
                    (
                        al_equal(hn, "def") or
                        (al_equal(hn, "defun") or (al_equal(hn, "def-") or al_equal(hn, "defun-local")))
                    )
            )(string_downcase(str(head(f)))))
            else None
        )
        if (not (fnm is None))
        else None
    )

# Strips temporary /__xa_mh_* macro-time helper copies out of the form list after macro expansion completes.
def xae_mh_strip_loop(forms, acc):
    if (forms is None):
        return reverse(acc)
    elif al_truthy(xae_mh_copy_form_p(head(forms))):
        return xae_mh_strip_loop(tail(forms), acc)
    else:
        return xae_mh_strip_loop(tail(forms), cons(head(forms), acc))

