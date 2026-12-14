# [Alien pure view (python) | 101 fns, 0 structs | 0 effectful]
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

# Scans a string slice for any ASCII uppercase byte (`A`–`Z`) so frontend and macro scanners can skip
# `string-downcase` on already-lowercase identifiers.
def xa_str_has_upper_p(s, i, n):
    if (i >= n):
        return None
    else:
        c = al_at(s, i)
        if ((c >= 65) and (c <= 90)):
            return True
        else:
            return xa_str_has_upper_p(s, al_wrap((i + 1)), n)

# Records any `__xm_`, `__pl_`, or `__th_` symbol (case-insensitively) into the used-name AVL set so
# macro gensyms never collide with user identifiers.
def xa_mac_used_sym(item, names):
    raw = str(item)
    n = al_len(raw)
    if ((n >= 5) and
        al_num_eq(al_at(raw, 0), 95) and
        al_num_eq(al_at(raw, 1), 95) and
        al_num_eq(al_at(raw, 4), 95)):
        name = string_downcase(raw)
        pfx = al_sub(name, 0, 5)
        if (al_equal(pfx, "__xm_") or al_equal(pfx, "__pl_") or al_equal(pfx, "__th_")):
            return xa_avl_put(name, True, names)
        else:
            return names
    else:
        return names

# Inner list-walking step of `xa-mac-used-names` that checks the 5-char `__*_` prefix inline before calling `xa-mac-used-sym`.
def xa_mac_used_list(xs, rest, names):
    if pairp(xs):
        hd = head(xs)
        tl = tail(xs)
        if symbolp(hd):
            raw = str(hd)
            if ((al_len(raw) >= 5) and
                al_num_eq(al_at(raw, 0), 95) and
                al_num_eq(al_at(raw, 1), 95) and
                al_num_eq(al_at(raw, 4), 95)):
                return xa_mac_used_list(tl, rest, xa_mac_used_sym(hd, names))
            else:
                return xa_mac_used_list(tl, rest, names)
        elif pairp(hd):
            return xa_mac_used_list(tl, cons(hd, rest), names)
        else:
            return xa_mac_used_list(tl, rest, names)
    elif symbolp(xs):
        raw = str(xs)
        if ((al_len(raw) >= 5) and
            al_num_eq(al_at(raw, 0), 95) and
            al_num_eq(al_at(raw, 1), 95) and
            al_num_eq(al_at(raw, 4), 95)):
            return xa_mac_used_names(rest, xa_mac_used_sym(xs, names))
        else:
            return xa_mac_used_names(rest, names)
    else:
        return xa_mac_used_names(rest, names)

# Explicit-stack scan recording existing `__xm_`/`__pl_`/`__th_` user symbols so macro gensyms never collide.
def xa_mac_used_names(stk, names):
    if (stk is None):
        return names
    else:
        item = head(stk)
        rest = tail(stk)
        if pairp(item):
            return xa_mac_used_list(item, rest, names)
        elif symbolp(item):
            raw = str(item)
            if ((al_len(raw) >= 5) and
                al_num_eq(al_at(raw, 0), 95) and
                al_num_eq(al_at(raw, 1), 95) and
                al_num_eq(al_at(raw, 4), 95)):
                return xa_mac_used_names(rest, xa_mac_used_sym(item, names))
            else:
                return xa_mac_used_names(rest, names)
        else:
            return xa_mac_used_names(rest, names)

# Generates a hygienic macro symbol with the requested prefix, realizing a lazy used-name set on first gensym.
def xa_mac_gensym_pfx(pfx, gid):
    u0 = tail(gid)
    used = (xa_mac_used_names(tail(u0), None) if (pairp(u0) and al_eq(head(u0), sym("lazy"))) else u0)
    name = (pfx + str(head(gid)))
    next = cons((head(gid) + 1), used)
    if al_truthy(xa_avl_get(name, used)):
        return xa_mac_gensym_pfx(pfx, next)
    else:
        return cons(string_to_symbol(name), next)

# Generates a fresh `__xm_<n>` hygienic macro temporary symbol.
def xa_mac_gensym(gid):
    return xa_mac_gensym_pfx("__xm_", gid)

# Checks whether a `let`/`let*` binding list contains any typed `((x T) init)` binder needing desugaring.
def xa_mac_bnds_typed_p(bnds):
    if (pairp(bnds) is None):
        return None
    elif (pairp(head(bnds)) and pairp(head(head(bnds)))):
        return True
    else:
        return xa_mac_bnds_typed_p(tail(bnds))

# Extracts the variable symbol from a plain `(x init)` or typed `((x T) init)` binding entry.
def xa_mac_bnd_var(b):
    v = head(b)
    if pairp(v):
        return head(v)
    else:
        return v

# Tests even list length to recognize `(map k1 v1 ...)` map-literal sugar.
def xa_mac_even_len_p(xs):
    if (xs is None):
        return True
    elif (pairp(xs) is None):
        return None
    elif (pairp(tail(xs)) is None):
        return None
    else:
        return xa_mac_even_len_p(tail(tail(xs)))

# Desugars alternating key/value pairs from `(map ...)` into shadow-proof nested `(__xa_b_map-put ...)` calls.
def xa_mac_build_map_put(kvs, acc):
    if ((kvs is None) or (tail(kvs) is None)):
        return acc
    else:
        return xa_mac_build_map_put(tail(tail(kvs)), [sym("__xa_b_map-put"), acc, head(kvs), head(tail(kvs))])

# Case-normalized fallback for `xa-mac-has-match-loop` that detects macro-expandable forms on mixed-case
# or `_`-prefixed heads and resumes the worklist scan.
def xa_mac_has_match_str(hn, args, rem):
    if (al_equal(hn, "match") or
        al_equal(hn, "bind") or
        al_equal(hn, "recv-match") or
        al_equal(hn, "par-let") or
        al_equal(hn, "future") or
        al_equal(hn, "->>") or
        al_equal(hn, "quasiquote") or
        al_equal(hn, "unquote") or
        al_equal(hn, "unquote-splicing")):
        return True
    elif (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
        return xa_mac_has_match_loop(rem)
    elif (al_equal(hn, "map") and al_truthy(xa_mac_even_len_p(args))):
        return True
    elif (al_equal(hn, "let") or al_equal(hn, "let*")):
        if (pairp(args) is None):
            return xa_mac_has_match_loop(rem)
        elif al_truthy(xa_mac_bnds_typed_p(head(args))):
            return True
        else:
            return xa_mac_has_match_loop(xa_ffi_push_any(tail(args), xa_push_mc_rhss_safe(head(args), rem)))
    elif al_equal(hn, "mv-let"):
        if (pairp(args) is None):
            return xa_mac_has_match_loop(rem)
        else:
            return xa_mac_has_match_loop(xa_ffi_push_any(tail(args), rem))
    elif al_equal(hn, "lambda"):
        if (pairp(args) is None):
            return xa_mac_has_match_loop(rem)
        else:
            return xa_mac_has_match_loop(xa_ffi_push_any(nth(4, xa_parse_lambda_hdr(args)), rem))
    elif al_equal(hn, "case"):
        if (pairp(args) is None):
            return xa_mac_has_match_loop(rem)
        else:
            return xa_mac_has_match_loop(cons(head(args), xa_ref_scan_push_case(tail(args), rem)))
    elif al_equal(hn, "cond"):
        return xa_mac_has_match_loop(xa_leaf_cond_push(args, rem))
    elif al_equal(hn, "__xa_setq"):
        if (pairp(args) and pairp(tail(args))):
            return xa_mac_has_match_loop(cons(nth(1, args), rem))
        else:
            return xa_mac_has_match_loop(rem)
    else:
        return xa_mac_has_match_loop(xa_ffi_push_any(args, rem))

# Fast-path scan detecting whether an AST contains sugar forms (`match`, `bind`, `->>`, quasiquote, typed `let`, etc.).
def xa_mac_has_match_loop(stk):
    if (stk is None):
        return None
    else:
        expr = head(stk)
        rem = tail(stk)
        if (pairp(expr) is None):
            return xa_mac_has_match_loop(rem)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_mac_has_match_loop(xa_ffi_push_any(expr, rem))
            elif al_truthy(xa_str_in(str(hd), "if-some", "when-some", "if-match", "when-match")):
                return True
            else:
                __xar_case_k = hd
                if al_equal(__xar_case_k, sym("match")) or al_equal(__xar_case_k, sym("bind")) or al_equal(__xar_case_k, sym("recv-match")) or al_equal(__xar_case_k, sym("par-let")) or al_equal(__xar_case_k, sym("future")) or al_equal(__xar_case_k, sym("->>")) or al_equal(__xar_case_k, sym("quasiquote")) or al_equal(__xar_case_k, sym("unquote")) or al_equal(__xar_case_k, sym("unquote-splicing")):
                    return True
                elif al_equal(__xar_case_k, sym("quote")):
                    return xa_mac_has_match_loop(rem)
                elif al_equal(__xar_case_k, sym("map")):
                    if al_truthy(xa_mac_even_len_p(args)):
                        return True
                    else:
                        return xa_mac_has_match_loop(xa_ffi_push_any(args, rem))
                elif al_equal(__xar_case_k, sym("let")) or al_equal(__xar_case_k, sym("let*")):
                    if (pairp(args) is None):
                        return xa_mac_has_match_loop(rem)
                    elif al_truthy(xa_mac_bnds_typed_p(head(args))):
                        return True
                    else:
                        return xa_mac_has_match_loop(xa_ffi_push_any(tail(args), xa_push_mc_rhss_safe(head(args), rem)))
                elif al_equal(__xar_case_k, sym("mv-let")):
                    if (pairp(args) is None):
                        return xa_mac_has_match_loop(rem)
                    else:
                        return xa_mac_has_match_loop(xa_ffi_push_any(tail(args), rem))
                elif al_equal(__xar_case_k, sym("lambda")):
                    if (pairp(args) is None):
                        return xa_mac_has_match_loop(rem)
                    else:
                        return xa_mac_has_match_loop(xa_ffi_push_any(nth(4, xa_parse_lambda_hdr(args)), rem))
                elif al_equal(__xar_case_k, sym("case")):
                    if (pairp(args) is None):
                        return xa_mac_has_match_loop(rem)
                    else:
                        return xa_mac_has_match_loop(cons(head(args), xa_ref_scan_push_case(tail(args), rem)))
                elif al_equal(__xar_case_k, sym("cond")):
                    return xa_mac_has_match_loop(xa_leaf_cond_push(args, rem))
                else:
                    raw = str(hd)
                    n = al_len(raw)
                    if ((n < 3) or (n > 16)):
                        return xa_mac_has_match_loop(xa_ffi_push_any(args, rem))
                    else:
                        __xar_case_k_2 = al_at(raw, 0)
                        if al_equal(__xar_case_k_2, 95) or al_equal(__xar_case_k_2, 66) or al_equal(__xar_case_k_2, 67) or al_equal(__xar_case_k_2, 70) or al_equal(__xar_case_k_2, 76) or al_equal(__xar_case_k_2, 77) or al_equal(__xar_case_k_2, 80) or al_equal(__xar_case_k_2, 81) or al_equal(__xar_case_k_2, 82) or al_equal(__xar_case_k_2, 85):
                            return xa_mac_has_match_str(string_downcase(raw), args, rem)
                        elif al_equal(__xar_case_k_2, 98) or al_equal(__xar_case_k_2, 99) or al_equal(__xar_case_k_2, 102) or al_equal(__xar_case_k_2, 108) or al_equal(__xar_case_k_2, 109) or al_equal(__xar_case_k_2, 112) or al_equal(__xar_case_k_2, 113) or al_equal(__xar_case_k_2, 114) or al_equal(__xar_case_k_2, 117):
                            if al_truthy(xa_str_has_upper_p(raw, 1, n)):
                                return xa_mac_has_match_str(string_downcase(raw), args, rem)
                            else:
                                return xa_mac_has_match_loop(xa_ffi_push_any(args, rem))
                        else:
                            return xa_mac_has_match_loop(xa_ffi_push_any(args, rem))

# Checks whether a `defun` signature tail begins with `-> <ret-type>` followed by body forms.
def xa_defun_has_ret_p(rest):
    return (
        pairp(rest) and
        (
            symbolp(head(rest)) and
            (al_equal(str(head(rest)), "->") and (pairp(tail(rest)) and pairp(tail(tail(rest)))))
        )
    )

# Parses a `lambda` argument tail `(params [-> RetType] body...)` into `(rawps pnames hasret rawret body)`.
def xa_parse_lambda_hdr(args):
    if (pairp(args) is None):
        return [None, None, None, None, None]
    else:
        rawps = head(args)
        pnames = xa_pure_param_names(rawps, None)
        rest = tail(args)
        hasret = xa_defun_has_ret_p(rest)
        rawret = (nth(1, rest) if al_truthy(hasret) else None)
        body = (tail(tail(rest)) if al_truthy(hasret) else rest)
        return [rawps, pnames, hasret, rawret, body]

# Tests whether a datum is a `!`-prefixed annotation symbol (capability or uniqueness).
def xa_sym_bang_p(x):
    return (
        (lambda s: (al_bool((al_len(s) > 0)) and al_equal(al_at(s, 0), 33)))(str(x))
        if symbolp(x)
        else None
    )

# Separates an optional `!cap` or `(!c1 !c2)` capability annotation from a `defun` body.
def xa_defun_split_cap(rest):
    if (pairp(rest) and pairp(tail(rest))):
        c0 = head(rest)
        if al_truthy(xa_sym_bang_p(c0)):
            return [True, c0, tail(rest)]
        elif (pairp(c0) and al_truthy(xa_sym_bang_p(head(c0)))):
            return [True, c0, tail(rest)]
        else:
            return [None, None, rest]
    else:
        return [None, None, rest]

# Parses a `defun` tail after its parameter list into `(has-ret raw-ret has-cap raw-cap body)`.
def xa_split_defun_sig(rest):
    hasret = xa_defun_has_ret_p(rest)
    rawret = (nth(1, rest) if al_truthy(hasret) else None)
    afterret = (tail(tail(rest)) if al_truthy(hasret) else rest)
    cr = xa_defun_split_cap(afterret)
    return [hasret, rawret, head(cr), nth(1, cr), nth(2, cr)]

# Names a refinement predicate head (`(= result 1)`, `(and ...)`): the vocabulary that tells a refinement
# apart from a nested type argument in a 2-element return spec.
def xa_ret_pred_head_sym_p(hd):
    return (
        (
            xa_str_in(
                string_downcase(str(hd)),
                "=",
                "<",
                ">",
                "<=",
                ">=",
                "fx=",
                "fx<",
                "fx>",
                "fx<=",
                "fx>=",
                "f64=",
                "f64<",
                "f64>",
                "and",
                "or",
                "not",
                "eq",
                "equal",
                "null",
                "pairp",
                "vecp",
                "pvecp",
                "mapp",
                "numberp",
                "stringp",
                "symbolp",
                "futurep"
            )
            if (not (hd is None))
            else None
        )
        if symbolp(hd)
        else None
    )

# Tests whether `hd` names a declared parameterized user type (a generic struct, ADT, or type alias) in the
# caller's declaration context `ctx`: `(tbl stbl isstypes)` for the scanner's type table, `(env env)` for
# module and template rewriting, `(ta sdmap tamap)` for the alias pass, or `nil` (no user types known).
# The reader folds symbol case, so only the declarations can tell `(Box i64)` from a predicate call.
def xa_ret_user_type_head_p(hd, ctx):
    if ((ctx is None) or (hd is None) or (symbolp(hd) is None)):
        return None
    else:
        nm = string_downcase(str(hd))
        k = head(ctx)
        if al_eq(k, sym("tbl")):
            td = xa_lookup_tdecl_info(nm, nth(1, ctx), nth(2, ctx))
            return (al_bool((not (td is None))) and (numberp(nth(1, td)) and al_bool((nth(1, td) > 0))))
        elif al_eq(k, sym("env")):
            ar = xa_mod_type_arity(hd, nth(1, ctx))
            return (numberp(ar) and al_bool((ar > 0)))
        elif al_eq(k, sym("ta")):
            sh = xa_avl_get(nm, nth(1, ctx))
            ah = xa_avl_get(nm, nth(2, ctx))
            return (
                (al_bool((not (sh is None))) and (numberp(tail(sh)) and al_bool((tail(sh) > 0)))) or
                (
                    al_bool((not (ah is None))) and
                    (pairp(tail(ah)) and (numberp(nth(0, tail(ah))) and al_bool((nth(0, tail(ah)) > 0))))
                )
            )
        else:
            return None

# Recognizes the shape of a closed union form `(or T1 T2 ...)`: a proper list with at least two arguments.
def xa_ret_or_union_shape_p(p0):
    return (
        (
            (
                (
                    (al_bool((xa_list_len(tail(p0)) >= 2)) if al_truthy(xa_asm_proper_list_p(p0)) else None)
                    if al_equal(string_downcase(str(head(p0))), "or")
                    else None
                )
                if (not (head(p0) is None))
                else None
            )
            if symbolp(head(p0))
            else None
        )
        if pairp(p0)
        else None
    )

# Explicit-stack check that every pending `(or ...)` argument reads as a type rather than as a predicate call: a bare
# symbol (`i64`), a quoted symbol literal (`'get`), the nullable `nil` member, a builtin container application, an
# application of a user type declared in `ctx` (see `xa-ret-user-type-head-p`), or a nested closed union, whose own
# arguments are pushed in turn.
def xa_ret_or_type_args_loop(stk, ctx):
    if (stk is None):
        return True
    else:
        a = head(stk)
        rem = tail(stk)
        if ((a is None) or symbolp(a)):
            return xa_ret_or_type_args_loop(rem, ctx)
        elif (pairp(a) is None):
            return None
        elif (symbolp(head(a)) is None):
            return None
        elif al_truthy(xa_ret_or_union_shape_p(a)):
            return xa_ret_or_type_args_loop(xa_ffi_push_any(tail(a), rem), ctx)
        elif al_truthy(xa_sym_type_quote_p(a)):
            return xa_ret_or_type_args_loop(rem, ctx)
        elif al_truthy(xa_ret_pred_head_sym_p(head(a))):
            return None
        elif (al_truthy(xa_ret_user_type_head_p(head(a), ctx)) or
            al_truthy(xa_str_in(
                string_downcase(str(head(a))),
                "list",
                "vec",
                "pvec",
                "!vec",
                "map",
                "!map",
                "pair",
                "tuple",
                "fn",
                "?",
                "pid",
                "future",
                "slice",
                "i64-vec",
                "f64-vec",
                "f32-vec",
                "i32-vec",
                "u8-vec",
                "!i64-vec",
                "!f64-vec",
                "!f32-vec",
                "!i32-vec",
                "!u8-vec",
                "record",
                "!record"
            ))):
            return xa_ret_or_type_args_loop(rem, ctx)
        else:
            return None

# Recognizes a closed union TYPE argument `(or T1 T2 ...)` (nested unions and `nil` members included), so the `or`
# refinement head never swallows the element type of `-> (<container> (or ...))`.
def xa_ret_or_type_union_p(p0, ctx):
    return (xa_ret_or_type_args_loop(tail(p0), ctx) if al_truthy(xa_ret_or_union_shape_p(p0)) else None)

# Tests whether a 2-element return spec's second item starts with a known refinement predicate head,
# distinguishing `(list (= x 999))` refinements from nested type arguments like `(list (or i64 str))` and
# `(list (or (Box i64) str))` (whose user type `ctx` declares; see `xa-ret-user-type-head-p`).
def xa_ret_pred_head_ctx_p(p0, ctx):
    return (
        (
            al_bool((xa_ret_or_type_union_p(p0, ctx) is None))
            if al_truthy(xa_ret_pred_head_sym_p(head(p0)))
            else None
        )
        if pairp(p0)
        else None
    )

# Context-free `xa-ret-pred-head-ctx-p`, for callers that know no user type declarations.
def xa_ret_pred_head_p(p0):
    return xa_ret_pred_head_ctx_p(p0, None)

# Splits a return refinement `(T (pred result ...))` under optional local `tpset` while leaving generic return types intact.
# A quoted datum is a singleton type, never a predicate: split, `(Port 'foo)` dropped `Port`'s refinement for an
# always-true `'foo`, and `(i64 'foo)` compiled while every `lambda` return of that shape was rejected.
def xa_split_ret_refinement_tp(rawret, stbl, isstypes, tpset):
    if (pairp(rawret) and
        al_truthy(xa_asm_proper_list_p(rawret)) and
        pairp(tail(rawret)) and
        (tail(tail(rawret)) is None)):
        t0 = head(rawret)
        p0 = nth(1, rawret)
        res_is_tp = (al_bool((not (tpset is None))) and al_bool((not (xa_sb_has_p("result", tpset) is None))))
        ment_res = (xa_ret_mentions_result_p(p0) if (res_is_tp is None) else None)
        if ((pairp(p0) is None) or al_truthy(xa_sym_type_quote_p(p0))):
            return cons(rawret, None)
        elif symbolp(t0):
            ts = string_downcase(str(t0))
            if (al_truthy(xa_xif_lenvec_ret_p(rawret)) or
                al_equal(ts, "values") or
                al_equal(ts, "fn") or
                al_equal(ts, "struct") or
                al_equal(ts, "?") or
                al_equal(ts, "tuple") or
                al_equal(ts, "record") or
                al_equal(ts, "!record")):
                return cons(rawret, None)
            else:
                td = xa_lookup_tdecl_info(ts, stbl, isstypes)
                if ((not (td is None)) and (nth(1, td) > 0)):
                    if (al_equal(nth(1, td), 1) and
                        (ment_res is None) and
                        al_truthy(xa_is_type_expr_loop([cons(p0, True)], stbl, isstypes, tpset, True, True))):
                        return cons(rawret, None)
                    elif al_truthy(ment_res):
                        return cons(t0, p0)
                    else:
                        return cons(rawret, None)
                elif (al_equal(ts, "list") or
                    al_equal(ts, "vec") or
                    al_equal(ts, "pvec") or
                    al_equal(ts, "!vec") or
                    al_equal(ts, "future") or
                    al_equal(ts, "pid")):
                    if (al_truthy(ment_res) or al_truthy(xa_ret_pred_head_ctx_p(p0, [sym("tbl"), stbl, isstypes]))):
                        return cons(t0, p0)
                    else:
                        return cons(rawret, None)
                else:
                    return cons(t0, p0)
        else:
            return cons(t0, p0)
    else:
        return cons(rawret, None)

# Splits a return refinement `(T (pred result ...))` while leaving generic return types like `(list T)` intact.
def xa_split_ret_refinement_in(rawret, stbl, isstypes):
    return xa_split_ret_refinement_tp(rawret, stbl, isstypes, None)

# Whitelist of valid capability annotation names (`io`, `fs-ro`, `fs-rw`, `fs`, `net`, `exec`, `actors`,
# `jit`, `try`, `dyn`, `ffi`).
def xa_cap_name_valid_p(low):
    return (
        al_equal(low, "io") or
        (
            al_equal(low, "fs-ro") or
            (
                al_equal(low, "fs-rw") or
                (
                    al_equal(low, "fs") or
                    (
                        al_equal(low, "net") or
                        (
                            al_equal(low, "exec") or
                            (
                                al_equal(low, "actors") or
                                (
                                    al_equal(low, "jit") or
                                    (al_equal(low, "try") or (al_equal(low, "dyn") or al_equal(low, "ffi")))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Formats a list of capability symbols into `(!c1 !c2)` syntax for diagnostics and metadata.
def xa_fmt_cap_list_loop(xs, acc):
    if (xs is None):
        return (acc + ")")
    else:
        sep = ("" if al_equal(al_len(acc), 1) else " ")
        return xa_fmt_cap_list_loop(tail(xs), (acc + (sep + str(head(xs)))))

# Validates one `!cap` or declared `!e` effect variable annotation against `effset`, returning `('cap . low)` or `('evar . low)`.
def xa_parse_one_cap_in(sym_2, effset):
    if (symbolp(sym_2) is None):
        raise RuntimeError(("Unknown capability annotation: " + str(sym_2)))
    else:
        raw = str(sym_2)
        if ((al_len(raw) < 2) or (not al_equal(al_at(raw, 0), 33))):
            raise RuntimeError(("Unknown capability annotation: " + raw))
        else:
            low = string_downcase(al_sub(raw, 1, al_len(raw)))
            if al_equal(low, "pure"):
                raise RuntimeError("Capability error: functions are pure by default; !pure is removed")
            elif al_truthy(xa_cap_name_valid_p(low)):
                return cons(sym("cap"), low)
            elif ((not (effset is None)) and al_truthy(xa_sb_has_p(low, effset))):
                return cons(sym("evar"), low)
            else:
                raise RuntimeError(("Unknown capability annotation: " + raw))

# Validates a list of `!cap`/`!e` capability annotations against `effset`, partitioning them into `(caps evars)`.
def xa_parse_cap_list_in(xs, effset, caps, evs):
    if (xs is None):
        return [reverse(caps), reverse(evs)]
    elif (pairp(xs) is None):
        raise RuntimeError("Unknown capability annotation: invalid capability list")
    else:
        pr = xa_parse_one_cap_in(head(xs), effset)
        if al_eq(head(pr), sym("evar")):
            return xa_parse_cap_list_in(tail(xs), effset, caps, cons(tail(pr), evs))
        else:
            return xa_parse_cap_list_in(tail(xs), effset, cons(tail(pr), caps), evs)

# Parses a `defun` capability annotation allowing declared effect variables in `effset`, returning `(list (cons caps rawstr) evars)`.
def xa_parse_fn_cap_spec_in(c0, effset):
    if symbolp(c0):
        pr = xa_parse_one_cap_in(c0, effset)
        if al_eq(head(pr), sym("evar")):
            return [cons(None, str(c0)), [tail(pr)]]
        else:
            return [cons([tail(pr)], str(c0)), None]
    elif pairp(c0):
        res = xa_parse_cap_list_in(c0, effset, None, None)
        caps = nth(0, res)
        evs = nth(1, res)
        if ((caps is None) and (evs is None)):
            raise RuntimeError("Unknown capability annotation: empty capability list")
        else:
            return [cons(caps, xa_fmt_cap_list_loop(c0, "(")), evs]
    else:
        raise RuntimeError("Unknown capability annotation: invalid capability spec")

# Peels leading `requires`, `ensures`, and `decreases` contract clauses off a function body.
def xa_split_defun_contracts(body, reqs, enss, decs):
    if (pairp(body) and pairp(tail(body))):
        form = head(body)
        if (pairp(form) and symbolp(head(form))):
            hn = string_downcase(str(head(form)))
            if al_equal(hn, "requires"):
                return xa_split_defun_contracts(tail(body), xa_append_fast(reqs, tail(form)), enss, decs)
            elif al_equal(hn, "ensures"):
                return xa_split_defun_contracts(tail(body), reqs, xa_append_fast(enss, tail(form)), decs)
            elif al_equal(hn, "decreases"):
                return xa_split_defun_contracts(tail(body), reqs, enss, xa_append_fast(decs, tail(form)))
            else:
                return [reqs, enss, decs, body]
        else:
            return [reqs, enss, decs, body]
    else:
        return [reqs, enss, decs, body]

# Wraps a return expression in runtime `ensures` checks triggering `__xa_contract_fail` on failure.
def xa_wrap_ensures_loop(revs, fname, acc):
    if (revs is None):
        return acc
    else:
        msg = ("Contract violation: ensures in " + fname)
        nacc = [sym("if"), head(revs), acc, [sym("__xa_contract_fail"), msg]]
        return xa_wrap_ensures_loop(tail(revs), fname, nacc)

# Wraps a function body in runtime `requires` precondition checks triggering `__xa_contract_fail`.
def xa_wrap_requires_loop(revs, fname, acc):
    if (revs is None):
        return acc
    else:
        msg = ("Contract violation: requires in " + fname)
        nacc = [sym("if"), head(revs), acc, [sym("__xa_contract_fail"), msg]]
        return xa_wrap_requires_loop(tail(revs), fname, nacc)

# Wraps a function body in runtime non-negativity checks for `decreases` termination measures.
def xa_wrap_decreases_loop(revs, fname, acc):
    if (revs is None):
        return acc
    else:
        msg = ("Contract violation: decreases < 0 in " + fname)
        nacc = [
            sym("if"),
            [sym("__xa_contract_nonnegative"), head(revs), 0],
            acc,
            [sym("__xa_contract_fail"), msg]
        ]
        return xa_wrap_decreases_loop(tail(revs), fname, nacc)

# Generates `(result __xa_cr1 ... __xa_cr<N-1>)` binder names for multi-value `ensures` contract checks.
def xa_contract_result_names(n, idx, acc):
    if (idx >= n):
        return reverse(acc)
    else:
        return xa_contract_result_names(n, al_wrap((idx + 1)), cons((sym("result") if al_num_eq(idx, 0) else string_to_symbol(("__xa_cr" + str(idx)))), acc))

# Emits a persistent vector update through the builtin closure, never the FBIP updater.
# The predicate and nonempty guard make the same-element update total on valid input.
# A `strbuf` has no `-ref`/`-set` pair and stays appendable when empty, so it is always cloned into a fresh builder
# from a `strbuf-to-str` snapshot taken through the builtin closure (never the consuming FBIP `strbuf-to-str`).
def xa_cc_copy_vec(v, base):
    if al_equal(base, "strbuf"):
        return [
            sym("if"),
            [sym("__xa_b_strbufp"), v],
            [
                sym("__xa_b_strbuf-push-str!"),
                [sym("__xa_b_strbuf-new"), 0],
                [sym("__xa_b_funcall"), sym("__xa_b_strbuf-to-str"), v]
            ],
            v
        ]
    else:
        pred = string_to_symbol(("__xa_b_" + (base + "p")))
        lenop = string_to_symbol(("__xa_b_" + (base + "-len")))
        refop = string_to_symbol(("__xa_b_" + (base + "-ref")))
        setop = string_to_symbol(("__xa_b_" + (base + "-set")))
        idx = ([sym("if"), [sym("__xa_b_fx>"), [lenop, v], 1], 1, 0] if al_equal(base, "vec") else 0)
        return [
            sym("if"),
            [sym("and"), [pred, v], [sym("__xa_b_fx>"), [lenop, v], 0]],
            [sym("__xa_b_funcall"), setop, v, idx, [refop, v, idx]],
            v
        ]

# Copy the body input, leaving the original handle in scope for `ensures`. Persistent insertion and
# deletion of a fresh identity key give the body a new HAMT header; its older shared nodes are not FBIP-owned.
def xa_cc_copy_map(v):
    key = sym("__xa_cc_key")
    return [
        sym("if"),
        [sym("__xa_b_mapp"), v],
        [
            sym("let"),
            [[key, [sym("lambda"), None, None]]],
            [sym("__xa_b_map-del"), [sym("__xa_b_funcall"), sym("__xa_b_map-put"), v, key, None], key]
        ],
        v
    ]

# Recognizes a contract snapshot wrapper tag `(cc-copy <param-sym>)` carrying the original parameter symbol.
def xa_cc_copy_tag_p(tag):
    return (
        pairp(tag) and
        (al_eq(head(tag), sym("cc-copy")) and (pairp(tail(tag)) and symbolp(nth(1, tag))))
    )

# Recognizes a contract wrapper's shared read `(__xa_uniq nil <param> cc-borrow)` of a `!T` parameter
# (xa-cc-copy-bind, xa-cc-shared-binds). A `!T` cast of it is a non-copying rebind of the very object an `ensures`
# reads after the body, so neither the type-annotation strip nor AIR lowering lets that rebind update it in place.
def xa_cc_borrow_read_p(e):
    return (
        pairp(e) and
        (
            al_eq(head(e), sym("__xa_uniq")) and
            (
                pairp(tail(e)) and
                (
                    al_bool((nth(1, e) is None)) and
                    (
                        pairp(tail(tail(e))) and
                        (
                            symbolp(nth(2, e)) and
                            (
                                pairp(tail(tail(tail(e)))) and
                                (al_eq(nth(3, e), sym("cc-borrow")) and al_bool((tail(tail(tail(tail(e)))) is None)))
                            )
                        )
                    )
                )
            )
        )
    )

# Unions two parameter-provenance string lists without duplicates.
def xa_cc_pset_union(a, b):
    if (a is None):
        return b
    elif (b is None):
        return a
    elif al_truthy(xa_air_dual_str_mem_p(head(a), b)):
        return xa_cc_pset_union(tail(a), b)
    else:
        return xa_cc_pset_union(tail(a), cons(head(a), b))

# Initializes provenance env mapping each `!T` parameter name to `(name)` and non-unique params to `nil`.
def xa_cc_mut_init_env(params, pu, env):
    if (params is None):
        return env
    else:
        nm = str(head(params))
        u = (head(pu) if pairp(pu) else None)
        rpu = (tail(pu) if pairp(pu) else None)
        return xa_cc_mut_init_env(tail(params), rpu, xa_avl_put(nm, ([nm] if al_truthy(u) else None), env))

# Shadows a list of local binder symbols in provenance `env` by mapping each to `nil`.
def xa_cc_mut_shadow_syms(syms, env):
    if (syms is None):
        return env
    else:
        return xa_cc_mut_shadow_syms(tail(syms), xa_avl_put(str(head(syms)), None, env))

# Marks parameter provenances for every argument passed to a callee's `!T` parameter slot.
def xa_cc_mut_mark_call(pvals, pu, mut):
    if ((pvals is None) or (pu is None)):
        return mut
    else:
        mut1 = (xa_str_list_to_avl(head(pvals), mut) if stringp(head(pu)) else mut)
        return xa_cc_mut_mark_call(tail(pvals), tail(pu), mut1)

# Evaluates a sequence of forms in the contract mutation-provenance scan, forwarding only the final provenance.
def xa_cc_mut_seq(forms, env, mut, kstk, state):
    if (forms is None):
        return xa_cc_mut_cont(None, mut, kstk, state)
    elif (tail(forms) is None):
        return xa_cc_mut_eval(head(forms), env, mut, kstk, state)
    else:
        return xa_cc_mut_eval(head(forms), env, mut, cons([sym("seq"), tail(forms), env], kstk), state)

# Starts parallel `let` provenance evaluation, binding all evaluated RHS provenances before scanning `body`.
def xa_cc_mut_eval_let(bnds, body, oenv, cenv, mut, kstk, state):
    if (bnds is None):
        return xa_cc_mut_seq(body, cenv, mut, kstk, state)
    else:
        b0 = head(bnds)
        if ((pairp(b0) is None) or (pairp(tail(b0)) is None)):
            return xa_cc_mut_eval_let(tail(bnds), body, oenv, cenv, mut, kstk, state)
        else:
            return xa_cc_mut_eval(nth(1, b0), oenv, mut, cons([sym("let-bnd"), str(xa_mac_bnd_var(b0)), tail(bnds), body, oenv, cenv], kstk), state)

# Starts sequential `let*` provenance evaluation, extending `cenv` after each binding RHS.
def xa_cc_mut_eval_letstar(bnds, body, cenv, mut, kstk, state):
    if (bnds is None):
        return xa_cc_mut_seq(body, cenv, mut, kstk, state)
    else:
        b0 = head(bnds)
        if ((pairp(b0) is None) or (pairp(tail(b0)) is None)):
            return xa_cc_mut_eval_letstar(tail(bnds), body, cenv, mut, kstk, state)
        else:
            return xa_cc_mut_eval(nth(1, b0), cenv, mut, cons([sym("letstar-bnd"), str(xa_mac_bnd_var(b0)), tail(bnds), body, cenv], kstk), state)

# Evaluates `cond` clauses in the mutation-provenance scan, unioning all arm provenances.
def xa_cc_mut_eval_cond(cls, env, acc, mut, kstk, state):
    if (cls is None):
        return xa_cc_mut_cont(acc, mut, kstk, state)
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            return xa_cc_mut_eval_cond(tail(cls), env, acc, mut, kstk, state)
        else:
            return xa_cc_mut_eval(head(cl), env, mut, cons([sym("cond-tst"), cl, tail(cls), env, acc], kstk), state)

# Evaluates `case` clauses in the mutation-provenance scan, unioning all arm provenances.
def xa_cc_mut_eval_case(cls, env, acc, mut, kstk, state):
    if (cls is None):
        return xa_cc_mut_cont(acc, mut, kstk, state)
    else:
        cl = head(cls)
        if ((pairp(cl) is None) or (pairp(tail(cl)) is None)):
            return xa_cc_mut_eval_case(tail(cls), env, acc, mut, kstk, state)
        else:
            return xa_cc_mut_seq(tail(cl), env, mut, cons([sym("case-cl"), tail(cls), env, acc], kstk), state)

# Evaluates `or` operands left-to-right in the mutation-provenance scan, unioning their provenances.
def xa_cc_mut_eval_or(args, env, acc, mut, kstk, state):
    if (args is None):
        return xa_cc_mut_cont(acc, mut, kstk, state)
    else:
        return xa_cc_mut_eval(head(args), env, mut, cons([sym("or-arg"), tail(args), env, acc], kstk), state)

# Applies callee `!T` parameter and FBIP updater mutation effects once all call arguments are evaluated. The updated
# container of an in-place SIMD/beam builtin (xa-uq-ro-upd-idx) counts as mutated like a `put`/`*-set` target.
def xa_cc_mut_finish_call(hn, pvals, env, mut, kstk, state):
    is_bi = xa_bi_alias_p(hn)
    bhn = (xa_bi_name(hn) if al_truthy(is_bi) else hn)
    funs = nth(0, state)
    if ((is_bi is None) and (not (xa_sb_has_p(hn, env) is None))):
        return xa_cc_mut_cont(None, mut, kstk, state)
    else:
        frec = (
            None
            if al_truthy(is_bi)
            else (
                lambda fh0:
                    (xa_sb_get_val(string_downcase(hn), funs) if (fh0 is None) else fh0)
            )(xa_sb_get_val(hn, funs))
        )
        if (not (frec is None)):
            utbl = nth(1, state)
            uhit = xa_uq_utbl_get(hn, utbl)
            pu = (None if ((uhit is None) or (tail(uhit) is None)) else head(tail(uhit)))
            mut1 = xa_cc_mut_mark_call(pvals, pu, mut)
            return xa_cc_mut_cont(None, mut1, kstk, state)
        else:
            argc = xa_list_len(pvals)
            tidx0 = xa_uq_upd_target_idx(bhn, argc)
            tidx = (tidx0 if (tidx0 >= 0) else xa_uq_ro_upd_idx(bhn, argc))
            if (tidx >= 0):
                tp = nth(tidx, pvals)
                return xa_cc_mut_cont(tp, xa_str_list_to_avl(tp, mut), kstk, state)
            elif (al_equal(bhn, "send") and al_equal(xa_list_len(pvals), 2)):
                return xa_cc_mut_cont(None, xa_str_list_to_avl(nth(1, pvals), mut), kstk, state)
            else:
                return xa_cc_mut_cont(None, mut, kstk, state)

# Explicit-stack provenance evaluator tracking which `!T` parameters reach an FBIP updater or `!T` callee slot.
def xa_cc_mut_eval(expr, env, mut, kstk, state):
    if ((expr is None) or numberp(expr) or stringp(expr) or al_eq(expr, True)):
        return xa_cc_mut_cont(None, mut, kstk, state)
    elif symbolp(expr):
        return xa_cc_mut_cont(xa_sb_get_val(str(expr), env), mut, kstk, state)
    elif (pairp(expr) is None):
        return xa_cc_mut_cont(None, mut, kstk, state)
    else:
        hd = head(expr)
        args = tail(expr)
        if (symbolp(hd) is None):
            return xa_cc_mut_seq(expr, env, mut, cons([sym("discard-nil")], kstk), state)
        else:
            hn = str(hd)
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit") or al_equal(hn, "function")):
                return xa_cc_mut_cont(None, mut, kstk, state)
            elif al_equal(hn, "__xa_uniq"):
                if pairp(tail(args)):
                    return xa_cc_mut_eval(nth(1, args), env, mut, kstk, state)
                else:
                    return xa_cc_mut_cont(None, mut, kstk, state)
            elif (al_equal(hn, "progn") or al_equal(hn, "with-arena") or al_equal(hn, "and")):
                return xa_cc_mut_seq(args, env, mut, kstk, state)
            elif al_equal(hn, "or"):
                return xa_cc_mut_eval_or(args, env, None, mut, kstk, state)
            elif al_equal(hn, "let"):
                if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                    return xa_cc_mut_cont(None, mut, kstk, state)
                else:
                    return xa_cc_mut_eval_let(head(args), tail(args), env, env, mut, kstk, state)
            elif al_equal(hn, "let*"):
                if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                    return xa_cc_mut_cont(None, mut, kstk, state)
                else:
                    return xa_cc_mut_eval_letstar(head(args), tail(args), env, mut, kstk, state)
            elif al_equal(hn, "mv-let"):
                if ((pairp(args) is None) or (pairp(tail(args)) is None) or (pairp(tail(tail(args))) is None)):
                    return xa_cc_mut_cont(None, mut, kstk, state)
                else:
                    return xa_cc_mut_eval(nth(1, args), env, mut, cons([sym("mvlet"), head(args), tail(tail(args)), env], kstk), state)
            elif al_equal(hn, "lambda"):
                if (pairp(args) is None):
                    return xa_cc_mut_cont(None, mut, kstk, state)
                else:
                    lh = xa_parse_lambda_hdr(args)
                    lenv = xa_cc_mut_shadow_syms(nth(1, lh), env)
                    return xa_cc_mut_seq(nth(4, lh), lenv, mut, cons([sym("discard-nil")], kstk), state)
            elif al_equal(hn, "__xa_while"):
                return xa_cc_mut_seq(args, env, mut, cons([sym("discard-nil")], kstk), state)
            elif al_equal(hn, "__xa_setq"):
                if pairp(tail(args)):
                    return xa_cc_mut_eval(nth(1, args), env, mut, kstk, state)
                else:
                    return xa_cc_mut_cont(None, mut, kstk, state)
            elif al_equal(hn, "if"):
                argc = xa_list_len(args)
                if ((argc < 2) or (argc > 3)):
                    return xa_cc_mut_seq(args, env, mut, cons([sym("discard-nil")], kstk), state)
                else:
                    return xa_cc_mut_eval(head(args), env, mut, cons(
                        [sym("if-thn"), nth(1, args), (nth(2, args) if al_equal(argc, 3) else None), al_equal(argc, 3), env],
                        kstk
                    ), state)
            elif al_equal(hn, "cond"):
                return xa_cc_mut_eval_cond(args, env, None, mut, kstk, state)
            elif al_equal(hn, "case"):
                if (pairp(args) is None):
                    return xa_cc_mut_cont(None, mut, kstk, state)
                else:
                    return xa_cc_mut_eval(head(args), env, mut, cons([sym("case-key"), tail(args), env], kstk), state)
            elif (al_equal(hn, "catch-return") or
                al_equal(hn, "return-val") or
                al_equal(hn, "values") or
                al_equal(hn, "__xa_par_run") or
                al_equal(hn, "__xa_future") or
                al_equal(hn, "__xa_par_vec") or
                al_equal(hn, "__xa_par_ref")):
                return xa_cc_mut_seq(args, env, mut, cons([sym("discard-nil")], kstk), state)
            elif (args is None):
                return xa_cc_mut_finish_call(hn, None, env, mut, kstk, state)
            else:
                return xa_cc_mut_eval(head(args), env, mut, cons([sym("call-arg"), hn, None, tail(args), env], kstk), state)

# Continuation machine for `xa-cc-mut-eval`, returning `(provenance . mutated-param-set)` when `kstk` empties.
def xa_cc_mut_cont(pval, mut, kstk, state):
    if (kstk is None):
        return cons(pval, mut)
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_eq(kind, sym("seq")):
            return xa_cc_mut_seq(nth(1, fr), nth(2, fr), mut, rem, state)
        elif al_eq(kind, sym("discard-nil")):
            return xa_cc_mut_cont(None, mut, rem, state)
        elif al_eq(kind, sym("let-bnd")):
            nenv = xa_avl_put(nth(1, fr), pval, nth(5, fr))
            return xa_cc_mut_eval_let(nth(2, fr), nth(3, fr), nth(4, fr), nenv, mut, rem, state)
        elif al_eq(kind, sym("letstar-bnd")):
            nenv = xa_avl_put(nth(1, fr), pval, nth(4, fr))
            return xa_cc_mut_eval_letstar(nth(2, fr), nth(3, fr), nenv, mut, rem, state)
        elif al_eq(kind, sym("mvlet")):
            nenv = xa_cc_mut_shadow_syms(nth(1, fr), nth(3, fr))
            return xa_cc_mut_seq(nth(2, fr), nenv, mut, rem, state)
        elif al_eq(kind, sym("if-thn")):
            return xa_cc_mut_eval(nth(1, fr), nth(4, fr), mut, cons([sym("if-els"), nth(2, fr), nth(3, fr), nth(4, fr)], rem), state)
        elif al_eq(kind, sym("if-els")):
            if al_truthy(nth(2, fr)):
                return xa_cc_mut_eval(nth(1, fr), nth(3, fr), mut, cons([sym("if-done"), pval], rem), state)
            else:
                return xa_cc_mut_cont(pval, mut, rem, state)
        elif al_eq(kind, sym("if-done")):
            return xa_cc_mut_cont(xa_cc_pset_union(nth(1, fr), pval), mut, rem, state)
        elif al_eq(kind, sym("cond-tst")):
            cl = nth(1, fr)
            if pairp(tail(cl)):
                return xa_cc_mut_seq(tail(cl), nth(3, fr), mut, cons([sym("cond-arm"), nth(2, fr), nth(3, fr), nth(4, fr)], rem), state)
            else:
                return xa_cc_mut_eval_cond(nth(2, fr), nth(3, fr), xa_cc_pset_union(nth(4, fr), pval), mut, rem, state)
        elif al_eq(kind, sym("cond-arm")):
            return xa_cc_mut_eval_cond(nth(1, fr), nth(2, fr), xa_cc_pset_union(nth(3, fr), pval), mut, rem, state)
        elif al_eq(kind, sym("case-key")):
            return xa_cc_mut_eval_case(nth(1, fr), nth(2, fr), None, mut, rem, state)
        elif al_eq(kind, sym("case-cl")):
            return xa_cc_mut_eval_case(nth(1, fr), nth(2, fr), xa_cc_pset_union(nth(3, fr), pval), mut, rem, state)
        elif al_eq(kind, sym("or-arg")):
            return xa_cc_mut_eval_or(nth(1, fr), nth(2, fr), xa_cc_pset_union(nth(3, fr), pval), mut, rem, state)
        else:
            ndone = cons(pval, nth(2, fr))
            todo = nth(3, fr)
            env = nth(4, fr)
            if (todo is None):
                return xa_cc_mut_finish_call(nth(1, fr), reverse(ndone), env, mut, rem, state)
            else:
                return xa_cc_mut_eval(head(todo), env, mut, cons([sym("call-arg"), nth(1, fr), ndone, tail(todo), env], rem), state)

# Checks whether any unique parameter appearing free in `ensures` was consumed in the body.
def xa_cc_any_consumed_free_p(params, pu, dead, free, uid):
    if ((params is None) or (pu is None)):
        return None
    elif (al_truthy(head(pu)) and
        al_truthy(xa_uq_dead_has_p(uid, dead)) and
        al_truthy(xa_sb_has_p(str(head(params)), free))):
        return True
    else:
        return xa_cc_any_consumed_free_p(tail(params), tail(pu), dead, free, al_wrap((uid + 1)))

# Give the body a private input when it may mutate a handle, keeping the original alive for `ensures`.
# Non-mutating moves only rebind ownership so pointer identity `(eq result p)` is preserved.
def xa_cc_copy_bind(p, base, copy_p):
    v = sym("__xa_cc_input")
    borrow = [sym("__xa_uniq"), None, p, sym("cc-borrow")]
    input = (
        [
            sym("let"),
            [[v, borrow]],
            (xa_cc_copy_map(v) if al_equal(base, "map") else xa_cc_copy_vec(v, base))
        ]
        if al_truthy(copy_p)
        else borrow
    )
    return [p, [sym("__xa_uniq"), base, input, [sym("cc-copy"), p]]]

# Rebind postcondition inputs as shared. Even an update in a predicate must not mutate the original
# handle or any HAMT nodes the body retained from it.
def xa_cc_shared_binds(copies, acc):
    if (copies is None):
        return reverse(acc)
    else:
        p = head(head(copies))
        return xa_cc_shared_binds(tail(copies), cons([p, [sym("__xa_uniq"), None, p, sym("cc-borrow")]], acc))

# Copies only array/map values that may be mutated in place; non-mutating moves and direct returns only rebind ownership.
# Postconditions still see the entry value and run after the body, in their original order.
def xa_cc_copy_binds_loop(params, pu, dead, val, free, mut, uid, acc):
    if ((params is None) or (pu is None)):
        return reverse(acc)
    else:
        p = head(params)
        base = head(pu)
        ps = str(p)
        consumed = xa_uq_dead_has_p(uid, dead)
        returned = (pairp(val) and (al_eq(head(val), sym("uvar")) and al_equal(uid, nth(2, val))))
        copy_p = al_bool((not (xa_sb_has_p(ps, mut) is None)))
        next = (
            cons(xa_cc_copy_bind(p, base, copy_p), acc)
            if (al_truthy(base) and
                (al_truthy(consumed) or al_truthy(returned)) and
                al_truthy(xa_sb_has_p(ps, free)))
            else acc
        )
        return xa_cc_copy_binds_loop(tail(params), tail(pu), dead, val, free, mut, al_wrap((uid + 1)), next)

# Reuse the affine checker (including lexical shadowing and callee ownership) to detect moves and
# potential in-place mutations in the body.
def xa_cc_copy_binds(fname, params, pu0, enss, body, results, state):
    pu = xa_bor_uniq_only(pu0)
    return xa_cc_copy_binds_u(fname, params, pu, enss, body, results, state)

# Worker of `xa-cc-copy-binds` over the owned (`!T`) slots only: a `&` borrow parameter is never mutated by its
# callee, so a postcondition reading it needs no pre-state copy.
def xa_cc_copy_binds_u(fname, params, pu, enss, body, results, state):
    if (pu is None):
        return None
    else:
        pset = xa_o2_uniq_param_names(params, pu, None)
        bnd = xa_sym_set_add_list(results, None)
        free = head(xa_free_vars_loop(xa_push_exprs_with(bnd, None, enss), pset, None, None))
        if (xa_cc_any_free_p(params, pu, free) is None):
            return None
        else:
            bp = xa_uq_bind_params(params, pu, None, 1)
            env = [head(bp), 0, 0, 0]
            r = xa_uq_eval_seq(
                body,
                env,
                cons(None, None),
                tail(bp),
                None,
                [nth(0, state), nth(1, state), nth(2, state), fname, nth(3, state)]
            )
            dead = nth(1, r)
            mut = (
                tail(xa_cc_mut_seq(body, xa_cc_mut_init_env(params, pu, None), None, None, state))
                if al_truthy(xa_cc_any_consumed_free_p(params, pu, dead, free, 1))
                else None
            )
            return xa_cc_copy_binds_loop(params, pu, dead, head(r), free, mut, 1, None)

# Skip the ownership walk when no unique parameter appears free in a postcondition.
def xa_cc_any_free_p(params, pu, free):
    if ((params is None) or (pu is None)):
        return None
    elif (al_truthy(head(pu)) and al_truthy(xa_sb_has_p(str(head(params)), free))):
        return True
    else:
        return xa_cc_any_free_p(tail(params), tail(pu), free)

# Lower runtime checks without moving postcondition evaluation across the body, guards, or earlier clauses.
def xa_wrap_contracts_mv_uq(fname, reqs, enss, decs, body, retcnt, copies, runiq):
    body1 = (
        body
        if (enss is None)
        else (
            lambda bexpr0:
                (
                    lambda ncap:
                        (
                            lambda results:
                                (
                                    lambda input:
                                        (
                                            lambda bexpr:
                                                (
                                                    lambda ret_expr:
                                                        (
                                                            lambda checks0:
                                                                (
                                                                    lambda checks:
                                                                        (
                                                                            [[sym("let"), [[sym("result"), bexpr]], checks]]
                                                                            if (ncap <= 1)
                                                                            else [[sym("mv-let"), results, bexpr, checks]]
                                                                        )
                                                                )((checks0 if (copies is None) else [sym("let"), xa_cc_shared_binds(copies, None), checks0]))
                                                        )(xa_wrap_ensures_loop(reverse(enss), fname, ret_expr))
                                                )((sym("result") if (ncap <= 1) else cons(sym("values"), results)))
                                        )(([sym("__xa_uniq"), runiq, input] if ((ncap <= 1) and (not (runiq is None))) else input))
                                )((bexpr0 if (copies is None) else [sym("let"), copies, bexpr0]))
                        )((None if (ncap <= 1) else xa_contract_result_names(ncap, 0, None)))
                )((8 if (retcnt > 8) else retcnt))
        )((head(body) if (tail(body) is None) else cons(sym("let"), cons(None, body))))
    )
    body2 = (
        body1
        if (decs is None)
        else (
            lambda inner1:
                [xa_wrap_decreases_loop(reverse(decs), fname, inner1)]
        )((head(body1) if (tail(body1) is None) else cons(sym("let"), cons(None, body1))))
    )
    if (reqs is None):
        return body2
    else:
        inner2 = (head(body2) if (tail(body2) is None) else cons(sym("let"), cons(None, body2)))
        return [xa_wrap_requires_loop(reverse(reqs), fname, inner2)]

# Checks whether any typed parameter default expression contains macro/sugar forms needing expansion.
def xa_mac_params_need_p(ps):
    if (ps is None):
        return None
    else:
        p = head(ps)
        if (pairp(p) and pairp(tail(p)) and pairp(tail(tail(p)))):
            if al_truthy(xa_mac_has_match_loop([nth(2, p)])):
                return True
            else:
                return xa_mac_params_need_p(tail(ps))
        else:
            return xa_mac_params_need_p(tail(ps))

# Checks whether a compound return-type or refinement expression contains sugar forms needing expansion.
def xa_mac_ret_needs_p(hasret, rawret):
    if (hasret is None):
        return None
    elif pairp(rawret):
        return xa_mac_has_match_loop([rawret])
    else:
        return None

# Whole-program fast path deciding whether the struct/data/match/sugar expansion pass can be skipped. A `defun` /
# `defun-local` carrying refinement syntax (`xa-ref-needs-p`) needs it too: the pass runs `xa-ref-desugar`, and a
# module a user-macro expansion had already flattened into `defun`s skipped it, so every inline spec failed.
def xa_mac_top_needs_p(forms):
    if (forms is None):
        return None
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "defstruct") or
                al_equal(hn, "struct") or
                al_equal(hn, "data") or
                al_equal(hn, "type") or
                al_equal(hn, "trait") or
                al_equal(hn, "impl") or
                al_equal(hn, "def") or
                al_equal(hn, "def-") or
                al_equal(hn, "__xa_mod_priv_meta") or
                al_equal(hn, "__xa_mod_top")):
                return True
            elif (al_equal(hn, "export") or
                al_equal(hn, "extern-c") or
                al_equal(hn, "export-c") or
                al_equal(hn, "__xa_type_meta") or
                al_equal(hn, "__xa_struct_meta") or
                al_equal(hn, "__xa_data_meta") or
                al_equal(hn, "__xa_newtype_meta")):
                return xa_mac_top_needs_p(tail(forms))
            elif (al_equal(hn, "defun") or al_equal(hn, "defun-local")):
                sig = xa_split_defun_sig(tail(tail(tail(f))))
                if (pairp(nth(1, f)) or
                    al_truthy(xa_mac_has_match_loop(nth(4, sig))) or
                    al_truthy(nth(2, sig)) or
                    al_truthy(xa_mac_params_need_p(nth(2, f))) or
                    al_truthy(xa_mac_ret_needs_p(head(sig), nth(1, sig))) or
                    al_truthy(xa_ref_needs_p([f]))):
                    return True
                else:
                    return xa_mac_top_needs_p(tail(forms))
            elif al_truthy(xa_mac_has_match_loop([f])):
                return True
            elif al_truthy(xa_ref_needs_p([f])):
                return True
            else:
                return xa_mac_top_needs_p(tail(forms))
        elif al_truthy(xa_mac_has_match_loop([f])):
            return True
        else:
            return xa_mac_top_needs_p(tail(forms))

# Extracts the field name symbol from a bare `f` or typed `(f T)` struct/variant field specification.
def xa_mac_field_name(spec):
    if pairp(spec):
        return head(spec)
    else:
        return spec

# Extracts and normalizes a field's optional type annotation within the active type and generic scope.
def xa_mac_field_type_in(spec, stbl, tpset):
    if (pairp(spec) and pairp(tail(spec))):
        _vchk = xa_chk_not_values_type(nth(1, spec))
        return xa_norm_type_in(nth(1, spec), stbl, None, tpset, None)
    else:
        return 0

# Rejects a `(values ...)` annotation on a parameter, binder or field: it is only valid as a function return type.
def xa_chk_not_values_type(rawt):
    if (pairp(rawt) and symbolp(head(rawt)) and al_equal(string_downcase(str(head(rawt))), "values")):
        raise RuntimeError(("Type error: (values ...) is only allowed as a return type, got " + format_sexp(rawt)))
    else:
        return True

# Heuristic identifying type expressions in 2-element lists to disambiguate `(defstruct S (x T))` vs
# `(defstruct S (x y))`.
def xa_mac_field_texpr_p_in(texpr, stbl, tpset):
    if al_truthy(xa_is_type_expr_loop([cons(texpr, None)], stbl, None, tpset, None, True)):
        return True
    elif (pairp(texpr) and al_truthy(xa_asm_proper_list_p(texpr)) and symbolp(head(texpr))):
        return True
    elif symbolp(texpr):
        nm = string_downcase(str(texpr))
        if (string_find(nm, "/", 0) >= 0):
            return True
        elif (not (stbl is None)):
            return (
                al_bool((not (xa_sb_has_p(nm, stbl) is None))) or
                (
                    al_bool((not (xa_sb_has_p(("__data_type:" + nm), stbl) is None))) or
                    al_bool((not (xa_sb_has_p(("__typ_decl:" + nm), stbl) is None)))
                )
            )
        else:
            return None
    else:
        return None

# Extracts field specs from either `(defstruct S (f1 f2))` or `(defstruct S (f1 T1) (f2 T2))` syntax.
def xa_mac_struct_fields_in_with(form, stbl, tpset):
    r2 = tail(tail(form))
    if (r2 is None):
        return None
    else:
        f0 = head(r2)
        if (tail(r2) is None):
            if (f0 is None):
                return None
            elif pairp(f0):
                if (symbolp(head(f0)) and
                    pairp(tail(f0)) and
                    al_truthy(xa_ref_field_tail_ok_p(tail(tail(f0)))) and
                    al_truthy(xa_mac_field_texpr_p_in(nth(1, f0), stbl, tpset))):
                    return r2
                else:
                    return f0
            else:
                return r2
        else:
            return r2

# Deterministic polynomial hash (mod 100000) seeding an ADT's variant discriminant base tag.
def xa_data_str_hash(s, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_data_str_hash(s, (i + 1), n, (((acc * 31) + al_at(s, i)) % 100000))

# Linear-probing allocator assigning each ADT a collision-free 64-tag discriminant range starting at 1000.
def xa_data_alloc_base_loop(h, cnt, stbl):
    if (cnt >= 100000):
        raise RuntimeError("Data error: exhausted ADT tag space")
    else:
        base = (1000 + (h * 64))
        if (xa_sb_has_p(("__data_base:" + str(base)), stbl) is None):
            return base
        else:
            return xa_data_alloc_base_loop(((h + 1) % 100000), (cnt + 1), stbl)

# Allocates a unique base integer tag for an ADT from its lowercased name. Under separate compilation the linker pins
# the base (`__data_base_pin:<name>`, seeded from `__xa_data_base`) to the whole-program allocation, failing closed if
# another type already holds that base in this unit.
def xa_data_alloc_base_tag(tname, stbl):
    low = string_downcase(tname)
    pin = xa_avl_get(("__data_base_pin:" + low), stbl)
    if (pin is None):
        return xa_data_alloc_base_loop(xa_data_str_hash(low, 0, al_len(low), 7), 0, stbl)
    else:
        owner = xa_avl_get(("__data_base:" + str(tail(pin))), stbl)
        if (owner is None):
            return tail(pin)
        else:
            raise RuntimeError(("Data error: pinned ADT tag base " + (str(tail(pin)) + (" of " + (low + (" is taken by " + tail(owner)))))))

# Collects and validates normalized field types for a struct or ADT variant.
def xa_mac_struct_ftypes_in(fields, stbl, tpset, acc):
    if (fields is None):
        return reverse(acc)
    else:
        return xa_mac_struct_ftypes_in(tail(fields), stbl, tpset, cons(xa_mac_field_type_in(head(fields), stbl, tpset), acc))

# Collects raw surface field type expressions for generic instantiation and static typechecking.
def xa_mac_struct_rawftypes(fields, acc):
    if (fields is None):
        return reverse(acc)
    else:
        sp = head(fields)
        rt = (nth(1, sp) if (pairp(sp) and pairp(tail(sp))) else 0)
        return xa_mac_struct_rawftypes(tail(fields), cons(rt, acc))

# Validates that every struct/variant field spec is either a bare symbol or a 2-element
# proper list `(field type)` with a symbol name, rejecting malformed or duplicate fields.
def xa_mac_validate_fields(fields, pfx, ctx, seen):
    if (fields is None):
        return True
    elif (not pairp(fields)):
        raise RuntimeError((pfx + (": malformed field list in " + ctx)))
    else:
        sp = head(fields)
        if (not (symbolp(sp) or
            (pairp(sp) and
                symbolp(head(sp)) and
                pairp(tail(sp)) and
                al_truthy(xa_ref_field_tail_ok_p(tail(tail(sp))))))):
            raise RuntimeError((pfx + (": invalid field specification in " + ctx)))
        else:
            fnm = string_downcase(str((head(sp) if pairp(sp) else sp)))
            _b = (xa_bor_chk_not_here(nth(1, sp)) if pairp(sp) else True)
            if (not (xa_sb_has_p(fnm, seen) is None)):
                raise RuntimeError((pfx + (": duplicate field name " + (fnm + (" in " + ctx)))))
            else:
                return xa_mac_validate_fields(tail(fields), pfx, ctx, xa_sb_put(fnm, True, seen))

# Recognizes nullary builtin/scalar value type names eligible for bare-field auto-promotion,
# excluding form-head keywords and compound-only type constructors (`?`, `tuple`, `or`, `record`, `dyn`).
def xa_mac_promotable_builtin_p(s):
    return (
        al_bool((xa_str_in(
            s,
            "type",
            "module",
            "import",
            "struct",
            "data",
            "values",
            "_",
            "t",
            "nil",
            "?",
            "tuple",
            "or",
            "record",
            "dyn"
        ) is None))
        if al_truthy(al_or(xa_builtin_type_name_p(s), lambda: xa_numeric_type_name_p(s)))
        else None
    )

# Opus-R479 / Neon-R479b: Auto-promotes a bare-symbol field spec whose name is a 0-arity declared type
# (newtype, struct, data, or type alias), an in-scope value generic type parameter, or a nullary builtin value
# type to the equivalent `(name type)` spec with the lowercase type as the field name. A bare-symbol spec in
# `(struct Box (OrderId))`, `(data MyBox (B OrderId))` or `(data (Box a) (B a))` otherwise reads as the FIELD
# NAME with NO type annotation, so the generated constructor's parameter `(def mkbox (OrderId) ...)` accepts
# ANY value and a later read casts into `OrderId` under gradual typing - a silent newtype forgery
# (`(take (B 42))` of the sort R434 sealed for `apply`). Form-head keywords, compound-only type constructors,
# parameterized (arity > 0) declared types, and non-type names keep their untyped field meaning, and improper
# field-list tails are preserved verbatim so `xa-mac-validate-fields` still rejects malformed dotted lists.
def xa_mac_rewrite_fields_type_promote(fields, stbl, tpset, acc):
    if (fields is None):
        return reverse(acc)
    elif (not pairp(fields)):
        return xa_rev_prepend(acc, fields)
    else:
        sp = head(fields)
        bare = (symbolp(sp) and (al_bool((not (sp is None))) and al_bool((not al_eq(sp, True)))))
        if (bare is None):
            return xa_mac_rewrite_fields_type_promote(tail(fields), stbl, tpset, cons(sp, acc))
        else:
            fnm = string_downcase(str(sp))
            td = xa_avl_get(("__typ_decl:" + fnm), stbl)
            nt = (xa_avl_get((" ?ntmeta:" + fnm), stbl) if (td is None) else None)
            prom = (al_equal(nth(1, tail(td)), 0) if (not (td is None)) else (al_equal(nth(1, tail(nt)), 0) if (not (nt is None)) else (True if ((not (xa_sb_has_p(fnm, tpset) is None)) and
                (al_len(fnm) > 0) and
                (not al_equal(al_at(fnm, 0), 33))) else xa_mac_promotable_builtin_p(fnm))))
            return xa_mac_rewrite_fields_type_promote(tail(fields), stbl, tpset, cons(([string_to_symbol(fnm), sp] if al_truthy(prom) else sp), acc))

# Validates up to 64 ADT variants (forbidding `nil`/`t`/`_`) and constructs variant tag and field metadata.
def xa_mac_data_build_vmeta_in(tname, vars, base, idx, acc, racc, stbl, tpset):
    if (vars is None):
        return cons(reverse(acc), reverse(racc))
    elif (not pairp(vars)):
        raise RuntimeError(("Data error: malformed data declaration in " + tname))
    elif (idx >= 64):
        raise RuntimeError(("Data error: too many variants (max 64) in " + tname))
    else:
        v = head(vars)
        if (not (symbolp(v) or (pairp(v) and al_truthy(xa_asm_proper_list_p(v)) and symbolp(head(v))))):
            raise RuntimeError(("Data error: invalid variant spec in " + tname))
        else:
            vname = (string_downcase(str(v)) if symbolp(v) else string_downcase(str(head(v))))
            if al_truthy(xa_str_in(vname, "nil", "t", "_", "record", ":")):
                raise RuntimeError(("Data error: reserved variant name " + vname))
            else:
                fspecs0 = (tail(v) if pairp(v) else None)
                fspecs = xa_mac_rewrite_fields_type_promote(fspecs0, stbl, tpset, None)
                _fchk = xa_mac_validate_fields(fspecs, "Data error", (tname + ("/" + vname)), None)
                fnames = xa_mac_struct_fnames(fspecs, None)
                ftypes = xa_mac_struct_ftypes_in(fspecs, stbl, tpset, None)
                rawftypes = xa_mac_struct_rawftypes(fspecs, None)
                entry = [vname, (base + idx), fnames, ftypes]
                return xa_mac_data_build_vmeta_in(tname, tail(vars), base, (idx + 1), cons(entry, acc), cons(cons(vname, rawftypes), racc), stbl, tpset)

# Registers every ADT variant in the macro table under `"__data_var:<vname>"`, rejecting duplicate variant names.
def xa_mac_data_put_vars(vmeta, tname, base, allv, stbl):
    if (vmeta is None):
        return stbl
    else:
        ent = head(vmeta)
        vname = head(ent)
        vkey = ("__data_var:" + vname)
        if (not (xa_sb_has_p(vkey, stbl) is None)):
            raise RuntimeError(("Data error: duplicate variant name " + vname))
        else:
            tagk = nth(1, ent)
            fnames = nth(2, ent)
            ftypes = nth(3, ent)
            vrec = [tname, base, tagk, fnames, ftypes, allv]
            return xa_mac_data_put_vars(tail(vmeta), tname, base, allv, xa_avl_put(vkey, vrec, stbl))

# Rejects a user `struct`/`data` name that is empty, starts with `!`, or is a builtin type name, which annotations
# would never resolve to (`i64` stays the builtin) yet generated constructors and guards would silently use.
def xa_chk_user_type_name(nm, pfx):
    if (al_equal(al_len(nm), 0) or al_equal(al_at(nm, 0), 33) or al_truthy(xa_builtin_type_name_p(nm))):
        raise RuntimeError((pfx + (": cannot redefine builtin type " + nm)))
    else:
        _b = xa_bor_chk_type_name(nm)
        return xa_rec_chk_decl_name(nm)

# Recognizes builtin names used in compiler-generated struct/ADT helpers that must switch to `__xa_b_*` if shadowed.
def xa_mac_shad_bi_p(nm):
    return xa_str_in(
        nm,
        "vec",
        "vecp",
        "vec-len",
        "vec-ref",
        "vec-set",
        "eq",
        "fx=",
        "numberp",
        ">=",
        "<",
        "error"
    )

# Marks a shadowed builtin name inside `stbl` so generated struct/ADT helpers emit its unshadowable `__xa_b_` alias.
def xa_mac_mark_shad_bi(nm, stbl):
    if ((not (nm is None)) and al_truthy(xa_mac_shad_bi_p(nm))):
        return xa_avl_put(("__shad_bi:" + nm), True, stbl)
    else:
        return stbl

# Records accessor and updater names that can shadow builtins in generated helpers.
def xa_mac_mark_field_shad(owner, fields, isstruct, stbl):
    if (pairp(fields) is None):
        return stbl
    else:
        field = xa_mac_field_name(head(fields))
        name = (string_downcase(str(field)) if symbolp(field) else None)
        s1 = (stbl if (name is None) else xa_mac_mark_shad_bi((owner + ("-" + name)), stbl))
        s2 = (
            xa_mac_mark_shad_bi((owner + ("-with-" + name)), s1)
            if (al_truthy(isstruct) and al_truthy(name))
            else s1
        )
        return xa_mac_mark_field_shad(owner, tail(fields), isstruct, s2)

# Records variant constructor, predicate and accessor names that shadow generated helper builtins.
def xa_mac_mark_data_shad(vars, stbl):
    if (pairp(vars) is None):
        return stbl
    else:
        v = head(vars)
        vs = (string_downcase(str(v)) if symbolp(v) else (string_downcase(str(head(v))) if (pairp(v) and symbolp(head(v))) else None))
        s1 = xa_mac_mark_shad_bi(vs, stbl)
        s2 = (s1 if (vs is None) else xa_mac_mark_shad_bi((vs + "-p"), s1))
        s3 = (xa_mac_mark_field_shad(vs, tail(v), None, s2) if (al_truthy(vs) and pairp(v)) else s2)
        return xa_mac_mark_data_shad(tail(vars), s3)

# Returns the builtin symbol `nm`, or its unshadowable `__xa_b_<nm>` alias whenever user code shadows `nm`.
def xa_mac_bi_sym(nm, stbl):
    if (not (xa_sb_has_p(("__shad_bi:" + nm), stbl) is None)):
        return string_to_symbol(("__xa_b_" + nm))
    else:
        return string_to_symbol(nm)

# Pass 1 of type collection: registers struct/data headers, cross-module metas, and generic type params for
# mutual recursion.
def xa_mac_collect_hdrs(forms, stbl, alltp):
    if (forms is None):
        return xa_avl_put("__all_tparams", alltp, stbl)
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f))):
            hn = str(head(f))
            if (al_equal(hn, "defstruct") or al_equal(hn, "struct")):
                if (pairp(tail(f)) is None):
                    raise RuntimeError("Struct error: expected struct name")
                else:
                    hinfo = xa_parse_type_hdr(nth(1, f), "Struct error")
                    nstr = nth(0, hinfo)
                    _bchk = xa_chk_user_type_name(nstr, "Struct error")
                    _dupchk = (raise_err(("Struct error: type " + (nstr + " conflicts with existing data type"))) if (not (xa_sb_has_p(("__data_type:" + nstr), stbl) is None)) else (raise_err(("Struct error: duplicate struct type " + nstr)) if (not (xa_sb_has_p(("__typ_decl:" + nstr), stbl) is None)) else True))
                    ntparams = nth(1, hinfo)
                    tparams = nth(2, hinfo)
                    st1 = xa_avl_put(("__typ_decl:" + nstr), [None, ntparams, tparams], stbl)
                    return xa_mac_collect_hdrs(tail(forms), st1, xa_str_list_to_avl(tparams, alltp))
            elif al_equal(hn, "data"):
                if (pairp(tail(f)) is None):
                    raise RuntimeError("Data error: expected type name")
                else:
                    hinfo = xa_parse_type_hdr(nth(1, f), "Data error")
                    tname = nth(0, hinfo)
                    _bchk = xa_chk_user_type_name(tname, "Data error")
                    ntparams = nth(1, hinfo)
                    tparams = nth(2, hinfo)
                    if (not (xa_sb_has_p(("__data_type:" + tname), stbl) is None)):
                        raise RuntimeError(("Data error: duplicate data type " + tname))
                    elif (not (xa_sb_has_p(("__typ_decl:" + tname), stbl) is None)):
                        raise RuntimeError(("Data error: type " + (tname + " conflicts with existing struct type")))
                    else:
                        base = xa_data_alloc_base_tag(tname, stbl)
                        st0 = xa_avl_put(("__data_base:" + str(base)), tname, stbl)
                        st1 = xa_avl_put(("__data_type:" + tname), [tname, base, None, ntparams, tparams, None], st0)
                        st2 = xa_avl_put(("__typ_decl:" + tname), [True, ntparams, tparams], st1)
                        st3 = xa_mac_mark_data_shad(tail(tail(f)), st2)
                        return xa_mac_collect_hdrs(tail(forms), st3, xa_str_list_to_avl(tparams, alltp))
            elif (al_equal(hn, "def") or
                al_equal(hn, "defun") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun-local")):
                fnm = (xa_def_hdr_name(nth(1, f)) if pairp(tail(f)) else None)
                st1 = (stbl if (fnm is None) else xa_mac_mark_shad_bi(string_downcase(str(fnm)), stbl))
                return xa_mac_collect_hdrs(tail(forms), st1, alltp)
            elif al_equal(hn, "__xa_struct_meta"):
                nstr = nth(1, f)
                ntparams = (nth(4, f) if (pairp(tail(tail(tail(tail(f))))) and numberp(nth(4, f))) else 0)
                tparams = (nth(6, f) if pairp(tail(tail(tail(tail(tail(tail(f))))))) else None)
                st1 = xa_avl_put(("__typ_decl:" + nstr), [None, ntparams, tparams], stbl)
                return xa_mac_collect_hdrs(tail(forms), st1, xa_str_list_to_avl(tparams, alltp))
            elif (al_equal(hn, "__xa_newtype_meta") and al_truthy(xa_nt_meta_form_p(f))):
                st1 = xa_avl_put(("__typ_decl:" + nth(1, f)), [None, nth(2, f), nth(3, f)], stbl)
                return xa_mac_collect_hdrs(tail(forms), st1, xa_str_list_to_avl(xa_nt_plain_tps(nth(3, f), None), alltp))
            elif al_equal(hn, "__xa_data_meta"):
                tname = nth(1, f)
                ntparams = (nth(4, f) if (pairp(tail(tail(tail(tail(f))))) and numberp(nth(4, f))) else 0)
                tparams = (nth(5, f) if pairp(tail(tail(tail(tail(tail(f)))))) else None)
                st1 = xa_avl_put(("__typ_decl:" + tname), [True, ntparams, tparams], stbl)
                return xa_mac_collect_hdrs(tail(forms), st1, xa_str_list_to_avl(tparams, alltp))
            else:
                return xa_mac_collect_hdrs(tail(forms), stbl, alltp)
        else:
            return xa_mac_collect_hdrs(tail(forms), stbl, alltp)

# Pass 2 of type collection: validates struct fields and ADT variants against all headers and fills the macro table.
def xa_mac_collect_bodies(forms, stbl):
    if (forms is None):
        return stbl
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f))):
            hn = str(head(f))
            if al_truthy(xa_nt_carrier_p(f)):
                return xa_mac_collect_bodies(tail(forms), stbl)
            elif (al_equal(hn, "defstruct") or al_equal(hn, "struct")):
                _pchk = (
                    True
                    if (al_truthy(xa_asm_proper_list_p(f)) and pairp(tail(f)))
                    else raise_err("Struct error: malformed struct form")
                )
                hinfo = xa_parse_type_hdr(nth(1, f), "Struct error")
                nstr = nth(0, hinfo)
                ntparams = nth(1, hinfo)
                tparams = nth(2, hinfo)
                tpset = xa_str_list_to_avl(tparams, None)
                fields0 = xa_mac_struct_fields_in_with(f, stbl, tpset)
                fields = xa_mac_rewrite_fields_type_promote(fields0, stbl, tpset, None)
                _fchk = xa_mac_validate_fields(fields, "Struct error", nstr, None)
                ftypes = xa_mac_struct_ftypes_in(fields, stbl, tpset, None)
                isf64raw = (xa_typ_all_f64_fields_p(ftypes) if al_equal(ntparams, 0) else None)
                isi64raw = (
                    None
                    if al_truthy(isf64raw)
                    else (xa_typ_all_i64_fields_p(ftypes) if al_equal(ntparams, 0) else None)
                )
                rk = (sym("f64") if al_truthy(isf64raw) else (sym("i64") if al_truthy(isi64raw) else None))
                tag = string_to_symbol(("__struct_" + nstr))
                nf = xa_list_len(fields)
                st1 = xa_mac_mark_field_shad(nstr, fields, True, stbl)
                st2 = (st1 if (rk is None) else xa_avl_put(("__struct_raw:" + nstr), rk, st1))
                return xa_mac_collect_bodies(tail(forms), xa_avl_put(nstr, cons(tag, nf), st2))
            elif al_equal(hn, "data"):
                hinfo = xa_parse_type_hdr(nth(1, f), "Data error")
                tname = nth(0, hinfo)
                ntparams = nth(1, hinfo)
                tparams = nth(2, hinfo)
                tpset = xa_str_list_to_avl(tparams, None)
                drec = tail(xa_avl_get(("__data_type:" + tname), stbl))
                base = nth(1, drec)
                vres = xa_mac_data_build_vmeta_in(tname, tail(tail(f)), base, 0, None, None, stbl, tpset)
                vmeta = head(vres)
                rawvars = tail(vres)
                __th_1 = stbl
                __th_2 = xa_avl_put(("__data_type:" + tname), [tname, base, vmeta, ntparams, tparams, rawvars], __th_1)
                __th_3 = xa_mac_data_put_vars(vmeta, tname, base, vmeta, __th_2)
                return xa_mac_collect_bodies(tail(forms), __th_3)
            else:
                return xa_mac_collect_bodies(tail(forms), stbl)
        else:
            return xa_mac_collect_bodies(tail(forms), stbl)

# Two-pass entry point collecting all `defstruct`/`struct`/`data` declarations before macro expansion.
def xa_mac_collect_structs(forms, stbl):
    st1 = xa_mac_collect_hdrs(forms, stbl, None)
    return xa_nt_collect_bodies(forms, xa_nt_collect_bases(forms, st1))

# Extracts the ordered list of field name symbols from a struct or variant field-spec list.
def xa_mac_struct_fnames(fields, acc):
    if (fields is None):
        return reverse(acc)
    else:
        return xa_mac_struct_fnames(tail(fields), cons(xa_mac_field_name(head(fields)), acc))

# Converts struct/variant field specs into typed formal parameters for the generated constructor.
def xa_mac_struct_mk_params(fields, acc):
    if (fields is None):
        return reverse(acc)
    else:
        sp = head(fields)
        item = xa_ref_mk_param(sp)
        return xa_mac_struct_mk_params(tail(fields), cons(item, acc))

# Rebuilds a struct around one replacement field so a functional updater never stores into a struct value,
# which keeps the Wave-T12 write seal absolute: every `vec-set` / `put` into a declared type is rejected.
def xa_mac_struct_update_fields(i, count, updated, refop, fts, stbl, acc):
    if (i > count):
        return reverse(acc)
    else:
        return xa_mac_struct_update_fields((i + 1), count, updated, refop, (tail(fts) if pairp(fts) else None), stbl, cons(
            (
                sym("__xa_snv")
                if al_equal(i, updated)
                else xa_nt_raw_read(refop, i, (head(fts) if pairp(fts) else None), stbl)
            ),
            acc
        ))

# Wraps a generated struct/ADT function name with generic type parameters when `tpsyms` is non-empty.
def xa_mac_gen_hdr(sym0, tpsyms):
    if (tpsyms is None):
        return sym0
    else:
        return cons(sym0, tpsyms)

# Collects the `!e` effect-parameter symbols of a generated type header, in declaration order.
def xa_mac_gen_eff_syms(tpsyms, acc):
    if (tpsyms is None):
        return reverse(acc)
    else:
        return xa_mac_gen_eff_syms(tail(tpsyms), (cons(head(tpsyms), acc) if stringp(xa_eff_token_name(head(tpsyms))) else acc))

# Capability annotation a generated struct/ADT helper carries: the type's own effect parameters, so an
# effect-carrying field may be constructed, read, or updated without `!dyn`; `nil` when there are none.
def xa_mac_gen_caps(tpsyms):
    es = xa_mac_gen_eff_syms(tpsyms, None)
    if (es is None):
        return None
    elif (tail(es) is None):
        return head(es)
    else:
        return es

# Builds one generated struct/ADT helper `defun` with a return type, inserting the effect-parameter
# capability annotation only when the type declares effect parameters. Used for the helpers that BIND an
# effect-carrying field value (constructors and updaters), whose parameter would otherwise escape into the
# built value without a declared effect variable.
def xa_mac_gen_defun(sym0, tpsyms, params, rett, body):
    caps = xa_mac_gen_caps(tpsyms)
    if (caps is None):
        return [sym("defun"), xa_mac_gen_hdr(sym0, tpsyms), params, sym("->"), rett, body]
    else:
        return [sym("defun"), xa_mac_gen_hdr(sym0, tpsyms), params, sym("->"), rett, caps, body]

# Builds one generated struct/ADT READER `defun` (a field accessor) with a return type and no capability
# annotation: reading a field is pure even when the type carries effect parameters, so
# `(def get-name ((r (Router !io))) -> str (Router-name r))` stays a pure function. The `!e` parameters stay
# in the header so the field type may still name them, which keeps CALLING the extracted callback checked.
def xa_mac_gen_defun_pure(sym0, tpsyms, params, rett, body):
    return [sym("defun"), xa_mac_gen_hdr(sym0, tpsyms), params, sym("->"), rett, body]

# Generates typed `<struct>-<field>` accessor and `<struct>-with-<field>` updater `defun`s using raw or boxed
# ops; the updater rebuilds the value with the type's constructor op rather than storing into it.
def xa_mac_struct_field_fns(nstr, ptsym, tpsyms, fields, idx, accop, mkop, tag, nf, allf, stbl, acc):
    if (fields is None):
        return acc
    else:
        sp = head(fields)
        fstr = string_downcase(str(xa_mac_field_name(sp)))
        accsym = string_to_symbol((nstr + ("-" + fstr)))
        updsym = string_to_symbol((nstr + ("-with-" + fstr)))
        hastyp = (pairp(sp) and pairp(tail(sp)))
        accfn = (
            xa_mac_gen_defun_pure(accsym, tpsyms, [[sym("__xa_sv"), ptsym]], xa_ref_acc_ret(sp), xa_nt_raw_read(accop, idx, sp, stbl))
            if al_truthy(hastyp)
            else [
                sym("defun"),
                xa_mac_gen_hdr(accsym, tpsyms),
                [[sym("__xa_sv"), ptsym]],
                [accop, sym("__xa_sv"), idx]
            ]
        )
        upd_body = cons(
            mkop,
            cons([sym("quote"), tag], xa_mac_struct_update_fields(1, nf, idx, accop, allf, stbl, None))
        )
        updfn = (
            xa_mac_gen_defun(updsym, tpsyms, [[sym("__xa_sv"), ptsym], xa_ref_upd_param(sp, sym("__xa_snv"))], ptsym, upd_body)
            if al_truthy(hastyp)
            else [
                sym("defun"),
                xa_mac_gen_hdr(updsym, tpsyms),
                [[sym("__xa_sv"), ptsym], sym("__xa_snv")],
                sym("->"),
                ptsym,
                upd_body
            ]
        )
        return xa_mac_struct_field_fns(nstr, ptsym, tpsyms, tail(fields), (idx + 1), accop, mkop, tag, nf, allf, stbl, cons(updfn, cons(accfn, acc)))

# Expands `defstruct`/`struct` into `__xa_struct_meta`, constructor (raw-f64/raw-i64 when eligible),
# predicate, and accessors.
def xa_mac_expand_defstruct(form, stbl, acc):
    hdr = nth(1, form)
    hinfo = xa_parse_type_hdr(hdr, "Struct error")
    nstr = nth(0, hinfo)
    ntparams = nth(1, hinfo)
    tparams = nth(2, hinfo)
    tpsyms = (tail(hdr) if pairp(hdr) else None)
    tpset = xa_str_list_to_avl(tparams, None)
    fields0 = xa_mac_struct_fields_in_with(form, stbl, tpset)
    fields = xa_mac_rewrite_fields_type_promote(fields0, stbl, tpset, None)
    tag = string_to_symbol(("__struct_" + nstr))
    nf = xa_list_len(fields)
    fnames = xa_mac_struct_fnames(fields, None)
    ftypes = xa_mac_struct_ftypes_in(fields, stbl, tpset, None)
    rawftypes = xa_mac_struct_rawftypes(fields, None)
    ptsym = hdr
    isf64raw = (xa_typ_all_f64_fields_p(ftypes) if al_equal(ntparams, 0) else None)
    isi64raw = (
        None
        if al_truthy(isf64raw)
        else (xa_typ_all_i64_fields_p(ftypes) if al_equal(ntparams, 0) else None)
    )
    vrefop = xa_mac_bi_sym("vec-ref", stbl)
    accop = (sym("__xa_raw_f64_ref") if al_truthy(isf64raw) else (sym("__xa_raw_i64_ref") if al_truthy(isi64raw) else vrefop))
    mkop = (sym("__xa_raw_f64_struct") if al_truthy(isf64raw) else (sym("__xa_raw_i64_struct") if al_truthy(isi64raw) else xa_mac_bi_sym("vec", stbl)))
    metafn = [sym("__xa_struct_meta"), nstr, nf, ftypes, ntparams, rawftypes, tparams]
    mp = xa_split_mod_prefix(nstr)
    mksym = string_to_symbol((head(mp) + ("make-" + tail(mp))))
    predsym = string_to_symbol((nstr + "-p"))
    mkparams = xa_mac_struct_mk_params(fields, None)
    mkbody = cons(mkop, cons([sym("quote"), tag], fnames))
    mkfn = xa_mac_gen_defun(mksym, tpsyms, mkparams, ptsym, mkbody)
    predbody = ([sym("__xa_raw_f64_struct_p"), sym("v"), nf, [sym("quote"), tag]] if al_truthy(isf64raw) else ([sym("__xa_raw_i64_struct_p"), sym("v"), nf, [sym("quote"), tag]] if al_truthy(isi64raw) else [
        sym("and"),
        [sym("__xa_plain_vec_p"), sym("v")],
        [
            sym("and"),
            [xa_mac_bi_sym("fx=", stbl), [xa_mac_bi_sym("vec-len", stbl), sym("v")], (nf + 1)],
            [xa_mac_bi_sym("eq", stbl), [vrefop, sym("v"), 0], [sym("quote"), tag]]
        ]
    ]))
    predfn = [sym("defun"), predsym, [sym("v")], sym("->"), sym("bool"), predbody]
    return xa_mac_struct_field_fns(nstr, ptsym, tpsyms, fields, 1, accop, mkop, tag, nf, fields, stbl, cons(predfn, cons(mkfn, cons(metafn, acc))))

# Generates tag-and-length-checked `<variant>-<field>` accessor `defun`s for each field of an ADT variant.
def xa_mac_data_field_fns(vname, tsym, tpsyms, tagk, nf, fspecs, idx, tpset, stbl, acc):
    if (fspecs is None):
        return acc
    else:
        sp = head(fspecs)
        fstr = string_downcase(str(xa_mac_field_name(sp)))
        accsym = string_to_symbol((vname + ("-" + fstr)))
        ftyp = xa_mac_field_type_in(sp, None, tpset)
        rawt = (nth(1, sp) if (pairp(sp) and pairp(tail(sp))) else None)
        istv = (
            al_bool((not (tpset is None))) and
            (symbolp(rawt) and al_bool((not (xa_sb_has_p(string_downcase(str(rawt)), tpset) is None))))
        )
        hastyp = (
            (
                (True if (not al_equal(ftyp, 0)) else (istv if al_truthy(istv) else pairp(rawt)))
                if pairp(tail(sp))
                else None
            )
            if pairp(sp)
            else None
        )
        vrefop = xa_mac_bi_sym("vec-ref", stbl)
        chk = [
            sym("if"),
            [
                sym("and"),
                [xa_mac_bi_sym("vecp", stbl), sym("__xa_sx")],
                [
                    sym("and"),
                    [xa_mac_bi_sym("fx=", stbl), [xa_mac_bi_sym("vec-len", stbl), sym("__xa_sx")], (nf + 1)],
                    [xa_mac_bi_sym("eq", stbl), [vrefop, sym("__xa_sx"), 0], tagk]
                ]
            ],
            [vrefop, sym("__xa_sx"), idx],
            [sym("__xa_b_error"), ("ADT accessor tag mismatch: " + (vname + ("-" + fstr)))]
        ]
        accfn = (
            xa_mac_gen_defun_pure(accsym, tpsyms, [[sym("__xa_sx"), tsym]], xa_ref_acc_ret(sp), chk)
            if al_truthy(hastyp)
            else [sym("defun"), xa_mac_gen_hdr(accsym, tpsyms), [[sym("__xa_sx"), tsym]], chk]
        )
        return xa_mac_data_field_fns(vname, tsym, tpsyms, tagk, nf, tail(fspecs), (idx + 1), tpset, stbl, cons(accfn, acc))

# Generates variant constructors, `<variant>-p` predicates, and field accessors for all variants of an ADT.
def xa_mac_data_expand_vars(vars, tsym, tpsyms, base, idx, tpset, stbl, acc):
    if (vars is None):
        return acc
    else:
        v = head(vars)
        vname = (string_downcase(str(v)) if symbolp(v) else string_downcase(str(head(v))))
        fspecs0 = (None if symbolp(v) else tail(v))
        fspecs = xa_mac_rewrite_fields_type_promote(fspecs0, stbl, tpset, None)
        tagk = (base + idx)
        m = xa_list_len(fspecs)
        fnames = xa_mac_struct_fnames(fspecs, None)
        mkparams = xa_mac_struct_mk_params(fspecs, None)
        vsym = string_to_symbol(vname)
        vpredsym = string_to_symbol((vname + "-p"))
        mkbody = (
            [sym("__xa_vec_lit"), tagk]
            if al_num_eq(m, 0)
            else cons(xa_mac_bi_sym("vec", stbl), cons(tagk, fnames))
        )
        mkfn = xa_mac_gen_defun(vsym, tpsyms, mkparams, tsym, mkbody)
        vpredfn = [
            sym("defun"),
            vpredsym,
            [sym("x")],
            sym("->"),
            sym("bool"),
            [
                sym("if"),
                [xa_mac_bi_sym("vecp", stbl), sym("x")],
                [
                    sym("if"),
                    [xa_mac_bi_sym("fx=", stbl), [xa_mac_bi_sym("vec-len", stbl), sym("x")], (m + 1)],
                    [xa_mac_bi_sym("eq", stbl), [xa_mac_bi_sym("vec-ref", stbl), sym("x"), 0], tagk],
                    None
                ],
                None
            ]
        ]
        acc1 = xa_mac_data_field_fns(vname, tsym, tpsyms, tagk, m, fspecs, 1, tpset, stbl, cons(vpredfn, cons(mkfn, acc)))
        return xa_mac_data_expand_vars(tail(vars), tsym, tpsyms, base, (idx + 1), tpset, stbl, acc1)

# Expands a `data` ADT declaration into `__xa_data_meta`, tag-range predicate `<type>-p`, and all variant helpers.
def xa_mac_expand_data(form, stbl, acc):
    hdr = nth(1, form)
    hinfo = xa_parse_type_hdr(hdr, "Data error")
    tname = nth(0, hinfo)
    dhit = xa_avl_get(("__data_type:" + tname), stbl)
    drec = tail(dhit)
    base = nth(1, drec)
    vmeta = nth(2, drec)
    ntparams = nth(3, drec)
    tparams = nth(4, drec)
    tpsyms = (tail(hdr) if pairp(hdr) else None)
    rawvars = nth(5, drec)
    tpset = xa_str_list_to_avl(tparams, None)
    nvars = xa_list_len(vmeta)
    tsym = hdr
    predsym = string_to_symbol((tname + "-p"))
    metafn = [sym("__xa_data_meta"), tname, base, vmeta, ntparams, tparams, rawvars]
    geop = xa_mac_bi_sym(">=", stbl)
    predfn = [
        sym("defun"),
        predsym,
        [sym("x")],
        sym("->"),
        sym("bool"),
        [
            sym("if"),
            [xa_mac_bi_sym("vecp", stbl), sym("x")],
            [
                sym("if"),
                [geop, [xa_mac_bi_sym("vec-len", stbl), sym("x")], 1],
                [
                    sym("let"),
                    [[sym("__dt"), [xa_mac_bi_sym("vec-ref", stbl), sym("x"), 0]]],
                    [
                        sym("if"),
                        [xa_mac_bi_sym("numberp", stbl), sym("__dt")],
                        [
                            sym("if"),
                            [geop, sym("__dt"), base],
                            [xa_mac_bi_sym("<", stbl), sym("__dt"), (base + nvars)],
                            None
                        ],
                        None
                    ]
                ],
                None
            ],
            None
        ]
    ]
    return xa_mac_data_expand_vars(tail(tail(form)), tsym, tpsyms, base, 0, tpset, stbl, cons(predfn, cons(metafn, acc)))

