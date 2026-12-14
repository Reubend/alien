# [Alien pure view (python) | 99 fns, 0 structs | 0 effectful]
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
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Remove one layer of wrapping parentheses around a Kotlin condition string when safe (string-aware balanced check).
# local
def xar_kt_strip_outer_parens(s: str) -> str:
    if al_truthy(xar_balanced_wrap_p(s, 40, 41)):
        return al_sub(s, 1, al_wrap((al_len(s) - 1)))
    else:
        return s

# Emit a rendered Kotlin expression as a `return` statement, a tail expression (in `run`/lambda), or a bare statement.
# local
def xar_kt_emit_ret_str(s: str, mode: str, lvl: int) -> str:
    pad = xar_kt_indent(lvl)
    s2 = xar_indent_cont(s, pad)
    if (al_equal(mode, "void") or al_equal(mode, "expr") or al_equal(mode, "expr-typed")):
        return (pad + s2 + "\n")
    else:
        return (pad + "return " + s2 + "\n")

# Emit a fallback statement for empty return/expression blocks, or empty text in void mode.
# local
def xar_kt_emit_pass(mode: str, lvl: int) -> str:
    if al_equal(mode, "void"):
        return ""
    elif al_equal(mode, "expr"):
        return (xar_kt_indent(lvl) + "null\n")
    elif (al_equal(mode, "ret-typed") or al_equal(mode, "expr-typed")):
        return (xar_kt_indent(lvl) + "error(\"non-exhaustive\")\n")
    else:
        return (xar_kt_indent(lvl) + "return null\n")

# Format a single Kotlin local `val` or mutable `var` binding line, emitting a bare expression for `_` discards.
# local
def xar_kt_emit_let_line(nm: str, rstr: str, ty_s, is_mut: bool, is_u: bool, pad: str) -> str:
    r2 = xar_indent_cont(rstr, pad)
    kw = ("var " if al_truthy(is_mut) else "val ")
    ucmt = (" // !unique" if al_truthy(is_u) else "")
    if al_equal(nm, "_"):
        return (pad + r2 + ucmt + "\n")
    elif (not (ty_s is None)):
        return (pad + kw + nm + ": " + ty_s + " = " + r2 + ucmt + "\n")
    else:
        return (pad + kw + nm + " = " + r2 + ucmt + "\n")

# Evaluate parallel `let`/`par-let` RHS expressions in the outer scope before allocating fresh Kotlin names.
# local
def xar_kt_let_prep_loop(bnds, body, outer_env, env, stbl, acc):
    if (bnds is None):
        return (reverse(acc), env, stbl)
    else:
        b = head(bnds)
        lhs = (head(b) if pairp(b) else b)
        rhs = (head(tail(b)) if (pairp(b) and pairp(tail(b))) else None)
        rstr = xar_kt_render_expr(rhs, outer_env, stbl)
        sym_2, has_ty, ty = xar_split_let_lhs(lhs)
        nm, env2 = xar_kt_env_alloc_wild(sym_2, env)
        ty_s = (xar_kt_render_type(ty, xar_env_kw(env), outer_env, stbl) if al_truthy(has_ty) else None)
        is_mut = xar_sk_sym_mut_p(sym_2, body, "__kt_muts", stbl)
        is_u = (xar_ty_is_unique_p(ty) if al_truthy(has_ty) else None)
        is_str = (
            (xar_kt_is_string_ty_p(ty_s) if stringp(ty_s) else xar_kt_str_expr_p(rhs, outer_env, stbl))
            if (not al_equal(nm, "_"))
            else None
        )
        stbl2 = xar_t15_sk_bind_var_ty(
            (xar_kt_put_in(stbl, "__kt_lstrs", nm, True) if al_truthy(is_str) else stbl),
            sym_2,
            has_ty,
            ty,
            rhs
        )
        return xar_kt_let_prep_loop(tail(bnds), body, outer_env, env2, stbl2, cons([nm, rstr, ty_s, is_mut, is_u], acc))

# Emit prepared Kotlin `val`/`var` declarations at the requested indentation level.
# local
def xar_kt_emit_let_bnds(pbnds, lvl: int, acc) -> str:
    if (pbnds is None):
        return bytes_concat(reverse(acc))
    else:
        b = head(pbnds)
        line = xar_kt_emit_let_line(al_at(b, 0), al_at(b, 1), al_at(b, 2), al_at(b, 3), al_at(b, 4), xar_kt_indent(lvl))
        return xar_kt_emit_let_bnds(tail(pbnds), lvl, cons(line, acc))

# Emit sequential `let*` bindings in Kotlin, extending lexical scope and string-type tracking after each binding.
# local
def xar_kt_letstar_emit_loop(bnds, body, lvl: int, env, stbl, acc):
    if (bnds is None):
        return (env, stbl, bytes_concat(reverse(acc)))
    else:
        b = head(bnds)
        lhs = (head(b) if pairp(b) else b)
        rhs = (head(tail(b)) if (pairp(b) and pairp(tail(b))) else None)
        rstr = xar_kt_render_expr(rhs, env, stbl)
        sym_2, has_ty, ty = xar_split_let_lhs(lhs)
        ty_s = (xar_kt_render_type(ty, xar_env_kw(env), env, stbl) if al_truthy(has_ty) else None)
        is_mut = xar_sk_sym_mut_p(sym_2, cons(tail(bnds), body), "__kt_muts", stbl)
        is_u = (xar_ty_is_unique_p(ty) if al_truthy(has_ty) else None)
        nm, env2 = xar_kt_env_alloc_wild(sym_2, env)
        is_str = (
            (xar_kt_is_string_ty_p(ty_s) if stringp(ty_s) else xar_kt_str_expr_p(rhs, env, stbl))
            if (not al_equal(nm, "_"))
            else None
        )
        stbl2 = xar_t15_sk_bind_var_ty(
            (xar_kt_put_in(stbl, "__kt_lstrs", nm, True) if al_truthy(is_str) else stbl),
            sym_2,
            has_ty,
            ty,
            rhs
        )
        line = xar_kt_emit_let_line(nm, rstr, ty_s, is_mut, is_u, xar_kt_indent(lvl))
        return xar_kt_letstar_emit_loop(tail(bnds), body, lvl, env2, stbl2, cons(line, acc))

# Check whether any `mv-let`/`bind` target symbol is mutated by `setq` inside `body`.
# local
def xar_kt_mvlet_any_mut_p(vars, body, stbl) -> bool:
    if (vars is None):
        return None
    else:
        sym_2, _ht, _ty = xar_split_let_lhs(head(vars))
        if al_truthy(xar_sk_sym_mut_p(sym_2, body, "__kt_muts", stbl)):
            return True
        else:
            return xar_kt_mvlet_any_mut_p(tail(vars), body, stbl)

# Allocate Kotlin destructuring target variable names for `mv-let`/`bind`.
# local
def xar_kt_mvlet_bind_loop(vars, env, acc):
    if (vars is None):
        return (reverse(acc), env)
    else:
        sym_2, _ht, _ty = xar_split_let_lhs(head(vars))
        nm, env2 = xar_kt_env_alloc_wild(sym_2, env)
        return xar_kt_mvlet_bind_loop(tail(vars), env2, cons(nm, acc))

# Emit a Kotlin destructuring `val (a, b) = ...` (or `var` when mutated) declaration for `mv-let`/`bind`.
# local
def xar_kt_emit_mvlet(vars, prod, body, lvl: int, env, stbl):
    pad = xar_kt_indent(lvl)
    if ((vars is None) or (not al_truthy(xar_proper_list_p(vars)))):
        return (env, xar_kt_emit_ret_str(xar_kt_render_expr(prod, env, stbl), "void", lvl))
    else:
        nms, env2 = xar_kt_mvlet_bind_loop(vars, env, None)
        rhs = xar_indent_cont(xar_kt_render_expr(prod, env, stbl), pad)
        kw = ("var " if al_truthy(xar_kt_mvlet_any_mut_p(vars, body, stbl)) else "val ")
        lhs = (head(nms) if (tail(nms) is None) else ("(" + string_join(nms, ", ") + ")"))
        return (env2, (pad + kw + lhs + " = " + rhs + "\n"))

# Tail-recursively render arbitrarily deep nested Kotlin `if`/`when` statements in O(1) stack and O(N) time.
# local
def xar_kt_ifcond_loop(work, mode: str, env, stbl, acc) -> str:
    if (work is None):
        return bytes_concat(reverse(acc))
    else:
        fr = head(work)
        rem = tail(work)
        tag = al_at(fr, 0)
        if al_eq(tag, sym("raw")):
            return xar_kt_ifcond_loop(rem, mode, env, stbl, cons(al_at(fr, 1), acc))
        elif al_eq(tag, sym("stmts")):
            return xar_kt_ifcond_loop(rem, mode, env, stbl, cons(xar_kt_render_stmts(al_at(fr, 1), mode, al_at(fr, 2), env, stbl, None), acc))
        elif al_eq(tag, sym("stmt")):
            e = al_at(fr, 1)
            lvl = al_at(fr, 2)
            ip = xar_if_parts(e)
            if (not (ip is None)):
                return xar_kt_ifcond_loop(cons([sym("if-chain"), al_at(ip, 0), al_at(ip, 1), al_at(ip, 2), lvl, True], rem), mode, env, stbl, acc)
            elif (pairp(e) and symbolp(head(e)) and al_eq(head(e), sym("cond"))):
                pad = xar_kt_indent(lvl)
                return xar_kt_ifcond_loop(cons([sym("cond-br"), tail(e), al_wrap((lvl + 1)), None], cons([sym("raw"), (pad + "}\n")], rem)), mode, env, stbl, cons((pad + "when {\n"), acc))
            else:
                return xar_kt_ifcond_loop(rem, mode, env, stbl, cons(xar_kt_render_stmts([e], mode, lvl, env, stbl, None), acc))
        elif al_eq(tag, sym("if-chain")):
            tst = al_at(fr, 1)
            thn = al_at(fr, 2)
            els = al_at(fr, 3)
            lvl = al_at(fr, 4)
            is_first = al_at(fr, 5)
            pad = xar_kt_indent(lvl)
            cstr = xar_indent_cont(xar_kt_strip_outer_parens(xar_kt_render_cond(tst, env, stbl)), pad)
            hdr = (pad + ("if (" if al_truthy(is_first) else "} else if (") + cstr + ") {\n")
            eip = xar_if_parts(els)
            after = (cons([sym("if-chain"), al_at(eip, 0), al_at(eip, 1), al_at(eip, 2), lvl, None], rem) if (not (eip is None)) else (cons([sym("raw"), (pad + "}\n")], rem) if ((els is None) and al_equal(mode, "void")) else cons(
                [sym("raw"), (pad + "} else {\n")],
                cons([sym("stmt"), els, al_wrap((lvl + 1))], cons([sym("raw"), (pad + "}\n")], rem))
            )))
            return xar_kt_ifcond_loop(cons([sym("stmt"), thn, al_wrap((lvl + 1))], after), mode, env, stbl, cons(hdr, acc))
        else:
            clauses = al_at(fr, 1)
            lvl = al_at(fr, 2)
            has_def = al_at(fr, 3)
            if (not pairp(clauses)):
                acc2 = (
                    acc
                    if (al_truthy(has_def) or al_equal(mode, "void"))
                    else (
                        lambda pad:
                            cons((pad + "else -> {\n" + xar_kt_emit_pass(mode, al_wrap((lvl + 1))) + pad + "}\n"), acc)
                    )(xar_kt_indent(lvl))
                )
                return xar_kt_ifcond_loop(rem, mode, env, stbl, acc2)
            else:
                cl = head(clauses)
                crem = tail(clauses)
                if (not pairp(cl)):
                    return xar_kt_ifcond_loop(cons([sym("cond-br"), crem, lvl, has_def], rem), mode, env, stbl, acc)
                else:
                    tst = head(cl)
                    body = ([tst] if (tail(cl) is None) else tail(cl))
                    is_else = (
                        (al_eq(tst, True) and al_bool((xar_env_rmap(env).get("t") is None))) or
                        (pairp(tst) and (al_eq(head(tst), sym("quote")) and al_eq(head(tail(tst)), True)))
                    )
                    pad = xar_kt_indent(lvl)
                    lhs = ("else" if al_truthy(is_else) else xar_indent_cont(xar_kt_render_cond(tst, env, stbl), pad))
                    next_br = [
                        sym("cond-br"),
                        (None if al_truthy(is_else) else crem),
                        lvl,
                        (has_def if al_truthy(has_def) else is_else)
                    ]
                    return xar_kt_ifcond_loop(xar_ifcond_push_body(
                        body,
                        al_wrap((lvl + 1)),
                        cons([sym("raw"), (pad + "}\n")], cons(next_br, rem))
                    ), mode, env, stbl, cons((pad + lhs + " -> {\n"), acc))

# Render nested `(if ...)` trees as flat Kotlin `if (...) { ... } else if (...) { ... } else { ... }` chains.
# local
def xar_kt_render_if_chain(tst, thn, els, mode: str, lvl: int, env, stbl, is_first: bool, acc) -> str:
    return xar_kt_ifcond_loop([[sym("if-chain"), tst, thn, els, lvl, is_first]], mode, env, stbl, acc)

# Render `(cond ...)` as an idiomatic Kotlin `when { ... }` block in O(1) stack and O(N) time.
# local
def xar_kt_render_cond_stmt(clauses, mode: str, lvl: int, env, stbl) -> str:
    pad = xar_kt_indent(lvl)
    return xar_kt_ifcond_loop([[sym("cond-br"), clauses, al_wrap((lvl + 1)), None], [sym("raw"), (pad + "}\n")]], mode, env, stbl, [(pad + "when {\n")])

# Render a list of `(case ...)` datum keys as comma-separated Kotlin `when` branch keys.
# local
def xar_kt_case_keys_list(ks, acc) -> str:
    if (not pairp(ks)):
        return string_join(reverse(acc), ", ")
    else:
        return xar_kt_case_keys_list(tail(ks), cons(xar_kt_render_quote(head(ks)), acc))

# Emit Kotlin `when (key)` arms for `(case ...)`, adding `else ->` when needed in value-returning modes.
# local
def xar_kt_render_case_clauses(clauses, mode: str, lvl: int, env, stbl, has_def: bool, acc) -> str:
    if (not pairp(clauses)):
        pad = xar_kt_indent(lvl)
        acc2 = (
            acc
            if (al_truthy(has_def) or al_equal(mode, "void"))
            else cons((pad + "else -> {\n" + xar_kt_emit_pass(mode, al_wrap((lvl + 1))) + pad + "}\n"), acc)
        )
        return bytes_concat(reverse(acc2))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_kt_render_case_clauses(rem, mode, lvl, env, stbl, has_def, acc)
        else:
            kpat = head(cl)
            body = ([None] if (tail(cl) is None) else tail(cl))
            is_else = xar_case_default_p(kpat)
            pad = xar_kt_indent(lvl)
            keys = (None if al_truthy(is_else) else xar_case_keys(kpat))
            if ((not al_truthy(is_else)) and (keys is None)):
                return xar_kt_render_case_clauses(rem, mode, lvl, env, stbl, has_def, acc)
            elif (al_truthy(is_else) and al_truthy(has_def)):
                return xar_kt_render_case_clauses(None, mode, lvl, env, stbl, has_def, acc)
            else:
                lhs = ("else" if al_truthy(is_else) else xar_kt_case_keys_list(keys, None))
                bstr = xar_kt_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, None)
                return xar_kt_render_case_clauses((None if al_truthy(is_else) else rem), mode, lvl, env, stbl, (has_def if al_truthy(has_def) else is_else), cons((pad + lhs + " -> {\n" + bstr + pad + "}\n"), acc))

# Render `(case key ...)` as a native Kotlin `when (key) { ... }` statement.
# local
def xar_kt_render_case_stmt(key, clauses, mode: str, lvl: int, env, stbl) -> str:
    pad = xar_kt_indent(lvl)
    kstr = xar_indent_cont(xar_kt_render_expr(key, env, stbl), pad)
    return (pad + "when (" + kstr + ") {\n" + xar_kt_render_case_clauses(clauses, mode, al_wrap((lvl + 1)), env, stbl, None, None) + pad + "}\n")

# Test whether a pattern symbol is a plain variable/wildcard binder (not `nil`, `t`, or an ADT constructor).
# local
def xar_kt_plain_var_pat_p(p, env, stbl) -> bool:
    return (
        (
            lambda nm:
                (
                    al_bool((not al_equal(nm, "nil"))) and
                    (
                        al_bool((not al_equal(nm, "t"))) and
                        al_bool((xar_sw_prescan_lookup("__kt_adts", nm, env, stbl) is None))
                    )
                )
        )(str(p))
        if symbolp(p)
        else None
    )

# Check whether a single pattern can be used directly as a Kotlin `when (expr)` subject branch (no nested conditions).
# local
def xar_kt_when_subj_pat_p(pat, env, stbl) -> bool:
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or f64p(pat) or stringp(pat)):
        return True
    elif symbolp(pat):
        return True
    elif (not pairp(pat)):
        return None
    elif (symbolp(head(pat)) and al_eq(head(pat), sym("quote"))):
        return True
    elif (symbolp(head(pat)) and
        al_truthy(xar_proper_list_p(tail(pat))) and
        (not (xar_sw_prescan_lookup("__kt_adts", str(head(pat)), env, stbl) is None))):
        return xar_all_p(tail(pat), (lambda p: xar_kt_plain_var_pat_p(p, env, stbl)))
    else:
        return None

# Record unguarded ADT variants covered by one pattern (including `or` alternatives) using bare lowercase names.
# local
def xar_kt_collect_pat_adt(pat, env, stbl, owner_key, seen):
    if (pairp(pat) and symbolp(head(pat)) and al_eq(head(pat), sym("or"))):
        return xar_kt_collect_pat_adt_list(tail(pat), env, stbl, owner_key, seen)
    else:
        vraw = (str(pat) if symbolp(pat) else (str(head(pat)) if (pairp(pat) and
            symbolp(head(pat)) and
            al_truthy(xar_proper_list_p(tail(pat))) and
            al_truthy(xar_all_p(tail(pat), (lambda a: xar_kt_plain_var_pat_p(a, env, stbl))))) else None))
        vinfo = (None if (vraw is None) else xar_sw_prescan_lookup("__kt_adts", vraw, env, stbl))
        if (vinfo is None):
            return (owner_key, seen)
        else:
            ok2 = (al_at(vinfo, 6) if (owner_key is None) else owner_key)
            if (not al_equal(ok2, al_at(vinfo, 6))):
                return (owner_key, seen)
            else:
                _tm, mem = xar_resolve_mod_sym(vraw, None, env, stbl)
                bare = (vraw if (mem is None) else mem)
                return (ok2, map_put(seen, string_downcase(bare), True))

# Fold `xar-kt-collect-pat-adt` across the alternatives of an unguarded `(or ...)` pattern.
# local
def xar_kt_collect_pat_adt_list(pats, env, stbl, owner_key, seen):
    if (not pairp(pats)):
        return (owner_key, seen)
    else:
        ok2, seen2 = xar_kt_collect_pat_adt(head(pats), env, stbl, owner_key, seen)
        return xar_kt_collect_pat_adt_list(tail(pats), env, stbl, ok2, seen2)

# Collect unguarded ADT variant names covered by a `(match ...)` clause list to detect exhaustiveness.
# local
def xar_kt_collect_adt_covered(clauses, env, stbl, owner_key, seen):
    if (not pairp(clauses)):
        return (owner_key, seen)
    else:
        cl = head(clauses)
        if (not pairp(cl)):
            return xar_kt_collect_adt_covered(tail(clauses), env, stbl, owner_key, seen)
        else:
            pat, has_g, _g, _b = xar_split_match_clause(cl)
            if al_truthy(has_g):
                return xar_kt_collect_adt_covered(tail(clauses), env, stbl, owner_key, seen)
            else:
                ok2, seen2 = xar_kt_collect_pat_adt(pat, env, stbl, owner_key, seen)
                return xar_kt_collect_adt_covered(tail(clauses), env, stbl, ok2, seen2)

# Check whether all variants of the matched ADT are unconditionally covered (so no `else ->` is needed).
# local
def xar_kt_adt_exhaustive_p(clauses, env, stbl) -> bool:
    okey, seen = xar_kt_collect_adt_covered(clauses, env, stbl, None, {})
    if ((okey is None) or (stbl is None)):
        return None
    else:
        vraws = stbl.get(("__adt_vraws_" + okey))
        return (
            xar_all_p(vraws, (lambda vr: al_bool((string_downcase(str(vr)) in seen))))
            if pairp(vraws)
            else None
        )

# Extract a canonical deduplication key for a Kotlin `when (expr)` branch head (or nil if wildcard/default).
# local
def xar_kt_pat_head_key(pat, env, stbl):
    vraw = (str(pat) if symbolp(pat) else (str(head(pat)) if (pairp(pat) and symbolp(head(pat))) else None))
    vinfo = (None if (vraw is None) else xar_sw_prescan_lookup("__kt_adts", vraw, env, stbl))
    if (vinfo is None):
        return None
    else:
        return ("adt:" + al_at(vinfo, 6) + ":" + al_at(vinfo, 2))

# Verify that all `match` clauses are unguarded, subject-compatible, and have distinct ADT branch heads.
# local
def xar_kt_when_subj_ok_p(clauses, env, stbl, seen) -> bool:
    if (clauses is None):
        return True
    elif (not pairp(clauses)):
        return None
    else:
        cl = head(clauses)
        if (not pairp(cl)):
            return xar_kt_when_subj_ok_p(tail(clauses), env, stbl, seen)
        else:
            pat, has_g, _g, _b = xar_split_match_clause(cl)
            if (al_truthy(has_g) or (not al_truthy(xar_kt_when_subj_pat_p(pat, env, stbl)))):
                return None
            else:
                hk = xar_kt_pat_head_key(pat, env, stbl)
                if (hk is None):
                    return xar_kt_when_subj_ok_p(tail(clauses), env, stbl, seen)
                elif (hk in seen):
                    return None
                else:
                    return xar_kt_when_subj_ok_p(tail(clauses), env, stbl, map_put(seen, hk, True))

# Collect Kotlin `val x = scrut.field` bindings for an ADT or struct pattern's positional arguments.
# local
def xar_kt_pat_field_binds(fnames, pats, access: str, env, stbl, acc):
    if ((not pairp(fnames)) or (not pairp(pats))):
        return acc
    else:
        return xar_kt_pat_field_binds(tail(fnames), tail(pats), access, env, stbl, xar_kt_pat_binds(head(pats), (access + "." + head(fnames)), env, stbl, acc))

# Collect indexed element bindings for `(list ...)` / `(vec ...)` patterns in Kotlin.
# local
def xar_kt_pat_idx_binds(pats, idx: int, access: str, env, stbl, acc):
    if (not pairp(pats)):
        return acc
    else:
        return xar_kt_pat_idx_binds(tail(pats), al_wrap((idx + 1)), access, env, stbl, xar_kt_pat_binds(head(pats), (access + "[" + str(idx) + "]"), env, stbl, acc))

# Collect `(sym . access-expr)` bindings from any Alien `match` pattern for Kotlin.
# local
def xar_kt_pat_binds(pat, access: str, env, stbl, acc):
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or f64p(pat) or stringp(pat)):
        return acc
    elif symbolp(pat):
        nm = str(pat)
        if (al_equal(nm, "_") or
            al_equal(nm, "nil") or
            al_equal(nm, "t") or
            (not (xar_sw_prescan_lookup("__kt_adts", nm, env, stbl) is None))):
            return acc
        else:
            return cons(cons(pat, access), acc)
    elif (not pairp(pat)):
        return acc
    elif (symbolp(head(pat)) and (al_eq(head(pat), sym("quote")) or al_eq(head(pat), sym("or")))):
        return acc
    elif (symbolp(head(pat)) and
        al_eq(head(pat), sym("cons")) and
        al_num_eq(xar_proper_list_len(tail(pat)), 2)):
        return xar_kt_pat_binds(head(tail(tail(pat))), (access + ".second"), env, stbl, xar_kt_pat_binds(head(tail(pat)), (access + ".first"), env, stbl, acc))
    elif (symbolp(head(pat)) and (al_eq(head(pat), sym("list")) or al_eq(head(pat), sym("vec")))):
        return xar_kt_pat_idx_binds(tail(pat), 0, access, env, stbl, acc)
    elif symbolp(head(pat)):
        vinfo = xar_sw_prescan_lookup("__kt_adts", str(head(pat)), env, stbl)
        if (not (vinfo is None)):
            return xar_kt_pat_field_binds(al_at(vinfo, 5), tail(pat), access, env, stbl, acc)
        elif al_truthy(xar_stbl_has_in_p(str(head(pat)), env, stbl)):
            fnms = xar_kt_collect_field_names(xar_stbl_get_fields_in(str(head(pat)), env, stbl), xar_env_kw(env), None)
            return xar_kt_pat_field_binds(fnms, tail(pat), access, env, stbl, acc)
        else:
            return acc
    else:
        return acc

# Emit Kotlin `val x = expr` statements for collected pattern bindings.
# local
def xar_kt_emit_pat_binds(bnds, lvl: int, env, acc):
    if (bnds is None):
        return (env, bytes_concat(reverse(acc)))
    else:
        nm, env2 = xar_kt_env_alloc_wild(head(head(bnds)), env)
        line = (
            ""
            if al_equal(nm, "_")
            else (xar_kt_indent(lvl) + "val " + nm + " = " + tail(head(bnds)) + "\n")
        )
        return xar_kt_emit_pat_binds(tail(bnds), lvl, env2, cons(line, acc))

# Render the Kotlin `when (scrut)` branch header (`is Foo.Bar`, literal, or `else`) for a subject-compatible pattern.
# local
def xar_kt_when_subj_lhs(pat, env, stbl, is_adt: bool) -> str:
    kw = xar_env_kw(env)
    if (pat is None):
        return "null"
    elif al_eq(pat, True):
        if al_truthy(is_adt):
            return "else"
        else:
            return "true"
    elif (numberp(pat) or f64p(pat) or stringp(pat)):
        return xar_kt_render_expr(pat, env, stbl)
    elif symbolp(pat):
        nm = str(pat)
        vinfo = xar_sw_prescan_lookup("__kt_adts", nm, env, stbl)
        if (not (vinfo is None)):
            return ("is " + xar_kt_qual_type(al_at(vinfo, 0), al_at(vinfo, 1), env, kw) + "." + al_at(vinfo, 2))
        elif al_equal(nm, "nil"):
            return "null"
        elif al_equal(nm, "t"):
            if al_truthy(is_adt):
                return "else"
            else:
                return "true"
        else:
            return "else"
    elif (pairp(pat) and symbolp(head(pat)) and al_eq(head(pat), sym("quote"))):
        return xar_kt_render_quote(head(tail(pat)))
    elif (pairp(pat) and symbolp(head(pat))):
        vinfo = xar_sw_prescan_lookup("__kt_adts", str(head(pat)), env, stbl)
        if (not (vinfo is None)):
            return ("is " + xar_kt_qual_type(al_at(vinfo, 0), al_at(vinfo, 1), env, kw) + "." + al_at(vinfo, 2))
        else:
            return "else"
    else:
        return "else"

# Emit Kotlin `when (scrut)` branches for unguarded distinct ADT/literal `(match ...)` clauses.
# local
def xar_kt_render_match_subj_clauses(scrut: str, clauses, mode: str, lvl: int, env, stbl, is_adt: bool, is_exh: bool, has_def: bool, acc) -> str:
    if (not pairp(clauses)):
        pad = xar_kt_indent(lvl)
        acc2 = (
            acc
            if (al_truthy(has_def) or al_truthy(is_exh) or al_equal(mode, "void"))
            else cons((pad + "else -> {\n" + xar_kt_emit_pass(mode, al_wrap((lvl + 1))) + pad + "}\n"), acc)
        )
        return bytes_concat(reverse(acc2))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_kt_render_match_subj_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, is_exh, has_def, acc)
        else:
            pat, _hg, _g, raw_body = xar_split_match_clause(cl)
            body = ([None] if (raw_body is None) else raw_body)
            pad = xar_kt_indent(lvl)
            lhs = xar_kt_when_subj_lhs(pat, env, stbl, is_adt)
            is_else = al_equal(lhs, "else")
            bnds = reverse(xar_kt_pat_binds(pat, scrut, env, stbl, None))
            env2, bs = xar_kt_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, None)
            bstr = xar_kt_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl, None)
            return xar_kt_render_match_subj_clauses(scrut, (None if al_truthy(is_else) else rem), mode, lvl, env, stbl, is_adt, is_exh, (has_def if al_truthy(has_def) else is_else), cons((pad + lhs + " -> {\n" + bs + bstr + pad + "}\n"), acc))

# Conjoin non-trivial Kotlin boolean predicates with ` && `, collapsing to `"true"` when empty.
# local
def xar_kt_join_conds(cs) -> str:
    kept = xar_filter(cs, (lambda c: al_bool((not al_equal(c, "true")))))
    if (kept is None):
        return "true"
    elif (tail(kept) is None):
        return head(kept)
    else:
        return string_join(kept, " && ")

# Build element sub-pattern predicates for `(list ...)` / `(vec ...)` patterns in Kotlin.
# local
def xar_kt_pat_idx_conds(pats, idx: int, scrut: str, env, stbl, acc):
    if (not pairp(pats)):
        return reverse(acc)
    else:
        c = xar_kt_pat_cond(head(pats), (scrut + "[" + str(idx) + "]"), env, stbl)
        return xar_kt_pat_idx_conds(tail(pats), al_wrap((idx + 1)), scrut, env, stbl, (acc if al_equal(c, "true") else cons(c, acc)))

# Build field sub-pattern predicates for ADT or struct patterns in Kotlin.
# local
def xar_kt_pat_field_conds(fnames, pats, scrut: str, env, stbl, acc):
    if ((not pairp(fnames)) or (not pairp(pats))):
        return reverse(acc)
    else:
        c = xar_kt_pat_cond(head(pats), (scrut + "." + head(fnames)), env, stbl)
        return xar_kt_pat_field_conds(tail(fnames), tail(pats), scrut, env, stbl, (acc if al_equal(c, "true") else cons(c, acc)))

# Compile any Alien `match` pattern (including nested sub-patterns) to a Kotlin boolean predicate over `scrut`.
# local
def xar_kt_pat_cond(pat, scrut: str, env, stbl) -> str:
    kw = xar_env_kw(env)
    if (pat is None):
        return (scrut + " == null")
    elif al_eq(pat, True):
        return (scrut + " == true")
    elif (numberp(pat) or f64p(pat) or stringp(pat)):
        return (scrut + " == " + xar_kt_render_expr(pat, env, stbl))
    elif symbolp(pat):
        nm = str(pat)
        vinfo = xar_sw_prescan_lookup("__kt_adts", nm, env, stbl)
        if (not (vinfo is None)):
            return (scrut + " is " + xar_kt_qual_type(al_at(vinfo, 0), al_at(vinfo, 1), env, kw) + "." + al_at(vinfo, 2))
        elif al_equal(nm, "nil"):
            return (scrut + " == null")
        elif al_equal(nm, "t"):
            return (scrut + " == true")
        else:
            return "true"
    elif (not pairp(pat)):
        return "true"
    elif (symbolp(head(pat)) and al_eq(head(pat), sym("quote"))):
        return (scrut + " == " + xar_kt_render_quote(head(tail(pat))))
    elif (symbolp(head(pat)) and al_eq(head(pat), sym("or"))):
        return ("(" + string_join(
            xar_map_list(xar_proper_prefix(tail(pat)), (lambda p: xar_kt_pat_cond(p, scrut, env, stbl))),
            " || "
        ) + ")")
    elif (symbolp(head(pat)) and
        al_eq(head(pat), sym("cons")) and
        al_num_eq(xar_proper_list_len(tail(pat)), 2)):
        return xar_kt_join_conds([
            (scrut + " is Pair<*, *>"),
            xar_kt_pat_cond(head(tail(pat)), (scrut + ".first"), env, stbl),
            xar_kt_pat_cond(head(tail(tail(pat))), (scrut + ".second"), env, stbl)
        ])
    elif (symbolp(head(pat)) and (al_eq(head(pat), sym("list")) or al_eq(head(pat), sym("vec")))):
        return xar_kt_join_conds(cons(
            (scrut + " is List<*> && " + scrut + ".size == " + str(xar_proper_list_len(tail(pat)))),
            xar_kt_pat_idx_conds(tail(pat), 0, scrut, env, stbl, None)
        ))
    elif symbolp(head(pat)):
        vinfo = xar_sw_prescan_lookup("__kt_adts", str(head(pat)), env, stbl)
        if (not (vinfo is None)):
            return xar_kt_join_conds(cons(
                (scrut + " is " + xar_kt_qual_type(al_at(vinfo, 0), al_at(vinfo, 1), env, kw) + "." + al_at(vinfo, 2)),
                xar_kt_pat_field_conds(al_at(vinfo, 5), tail(pat), scrut, env, stbl, None)
            ))
        elif al_truthy(xar_stbl_has_in_p(str(head(pat)), env, stbl)):
            fnms = xar_kt_collect_field_names(xar_stbl_get_fields_in(str(head(pat)), env, stbl), kw, None)
            return xar_kt_join_conds(cons(
                (scrut + " is " + xar_kt_lookup_pascal(str(head(pat)), env, stbl, kw)),
                xar_kt_pat_field_conds(fnms, tail(pat), scrut, env, stbl, None)
            ))
        else:
            return "true"
    else:
        return "true"

# Emit Kotlin subjectless `when { ... }` branches for guarded or complex `(match ...)` clauses.
# local
def xar_kt_render_match_when_clauses(scrut: str, clauses, mode: str, lvl: int, env, stbl, is_adt: bool, has_def: bool, acc) -> str:
    if (not pairp(clauses)):
        pad = xar_kt_indent(lvl)
        acc2 = (
            acc
            if (al_truthy(has_def) or al_equal(mode, "void"))
            else cons((pad + "else -> {\n" + xar_kt_emit_pass(mode, al_wrap((lvl + 1))) + pad + "}\n"), acc)
        )
        return bytes_concat(reverse(acc2))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_kt_render_match_when_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, has_def, acc)
        else:
            pat, has_g, guard, raw_body = xar_split_match_clause(cl)
            body = ([None] if (raw_body is None) else raw_body)
            pad = xar_kt_indent(lvl)
            is_wild = (True if al_eq(pat, sym("_")) else (al_eq(pat, True) if al_truthy(is_adt) else None))
            cbase = ("true" if al_truthy(is_wild) else xar_kt_pat_cond(pat, scrut, env, stbl))
            bnds = (None if al_truthy(is_wild) else reverse(xar_kt_pat_binds(pat, scrut, env, stbl, None)))
            is_else = (al_bool((not al_truthy(has_g))) and al_equal(cbase, "true"))
            genv = (xar_sw_guard_env(bnds, env) if al_truthy(has_g) else env)
            gstr = (xar_kt_render_cond(guard, genv, stbl) if al_truthy(has_g) else None)
            lhs = ("else" if al_truthy(is_else) else (cbase if (not al_truthy(has_g)) else (gstr if al_equal(cbase, "true") else (cbase + " && " + gstr))))
            env2, bs = xar_kt_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, None)
            bstr = xar_kt_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl, None)
            return xar_kt_render_match_when_clauses(scrut, (None if al_truthy(is_else) else rem), mode, lvl, env, stbl, is_adt, (has_def if al_truthy(has_def) else is_else), cons((pad + lhs + " -> {\n" + bs + bstr + pad + "}\n"), acc))

# Check whether any pattern in `pats` binds a variable in Kotlin matching.
# local
def xar_kt_pats_any_bind_p(pats, env, stbl) -> bool:
    if (not pairp(pats)):
        return None
    elif al_truthy(xar_kt_pat_has_bind_p(head(pats), env, stbl)):
        return True
    else:
        return xar_kt_pats_any_bind_p(tail(pats), env, stbl)

# Return true when a Kotlin match pattern binds at least one variable (excluding wildcards, literals, and ADT constructors).
# local
def xar_kt_pat_has_bind_p(pat, env, stbl) -> bool:
    if symbolp(pat):
        nm = str(pat)
        return (
            al_bool((not al_equal(nm, "_"))) and
            (
                al_bool((not al_equal(nm, "nil"))) and
                (
                    al_bool((not al_equal(nm, "t"))) and
                    al_bool((xar_sw_prescan_lookup("__kt_adts", nm, env, stbl) is None))
                )
            )
        )
    elif (not pairp(pat)):
        return None
    elif (symbolp(head(pat)) and al_eq(head(pat), sym("quote"))):
        return None
    else:
        return xar_kt_pats_any_bind_p(tail(pat), env, stbl)

# Prepend reversed elements of `xs` onto `acc` for tail-safe list concatenation.
# local
def xar_kt_rev_prepend(xs, acc):
    if (xs is None):
        return acc
    else:
        return xar_kt_rev_prepend(tail(xs), cons(head(xs), acc))

# Flatten expanded alternatives of a binding `(or ...)` pattern for Kotlin matching.
# local
def xar_kt_expand_or_alts(alts, env, stbl, acc):
    if (not pairp(alts)):
        return reverse(acc)
    else:
        return xar_kt_expand_or_alts(tail(alts), env, stbl, xar_kt_rev_prepend(xar_kt_expand_binding_or_pat(head(alts), env, stbl), acc))

# Form `(cons h tc)` combinations across `tail-combos` for one head pattern `h`.
# local
def xar_kt_pat_prod_one(h, tail_combos, acc):
    if (tail_combos is None):
        return acc
    else:
        return xar_kt_pat_prod_one(h, tail(tail_combos), cons(cons(h, head(tail_combos)), acc))

# Compute the Cartesian product of head pattern choices and tail argument combinations.
# local
def xar_kt_pat_product(heads, tail_combos, acc):
    if (heads is None):
        return reverse(acc)
    else:
        return xar_kt_pat_product(tail(heads), tail_combos, xar_kt_pat_prod_one(head(heads), tail_combos, acc))

# Expand each sub-pattern of a compound pattern into argument-list combinations.
# local
def xar_kt_expand_pat_args(args, env, stbl):
    if (not pairp(args)):
        return [None]
    else:
        hs = xar_kt_expand_binding_or_pat(head(args), env, stbl)
        tcs = xar_kt_expand_pat_args(tail(args), env, stbl)
        if (pairp(hs) and (tail(hs) is None) and pairp(tcs) and (tail(tcs) is None)):
            return [cons(head(hs), head(tcs))]
        else:
            return xar_kt_pat_product(hs, tcs, None)

# Expand binding `(or ...)` patterns into per-alternative patterns while keeping non-binding `or` compact.
# local
def xar_kt_expand_binding_or_pat(pat, env, stbl):
    if ((not pairp(pat)) or (not symbolp(head(pat))) or al_eq(head(pat), sym("quote"))):
        return [pat]
    elif al_eq(head(pat), sym("or")):
        if al_truthy(xar_kt_pats_any_bind_p(tail(pat), env, stbl)):
            return xar_kt_expand_or_alts(tail(pat), env, stbl, None)
        else:
            return [pat]
    elif (not al_truthy(xar_kt_pats_any_bind_p(tail(pat), env, stbl))):
        return [pat]
    else:
        combos = xar_kt_expand_pat_args(tail(pat), env, stbl)
        if (pairp(combos) and (tail(combos) is None)):
            return [pat]
        else:
            return xar_map_list(combos, (lambda as_: cons(head(pat), as_)))

# Prepend `(cons p tail)` for each expanded pattern `p` onto reversed clause accumulator `acc`.
# local
def xar_kt_prepend_expanded(pats, tail_2, acc):
    if (pats is None):
        return acc
    else:
        return xar_kt_prepend_expanded(tail(pats), tail_2, cons(cons(head(pats), tail_2), acc))

# Expand Kotlin match clauses containing binding `(or ...)` patterns into separate per-alternative clauses.
# local
def xar_kt_expand_match_clauses(clauses, env, stbl, acc):
    if (not pairp(clauses)):
        return reverse(acc)
    else:
        cl = head(clauses)
        if (not pairp(cl)):
            return xar_kt_expand_match_clauses(tail(clauses), env, stbl, cons(cl, acc))
        else:
            pats = xar_kt_expand_binding_or_pat(head(cl), env, stbl)
            return xar_kt_expand_match_clauses(tail(clauses), env, stbl, xar_kt_prepend_expanded(pats, tail(cl), acc))

# Render `(match scrut ...)` as Kotlin `when (scrut)` when unguarded/distinct or `when { ... }` otherwise.
# local
def xar_kt_render_match_stmt(scrut, raw_clauses, mode: str, lvl: int, env, stbl) -> str:
    clauses = xar_kt_expand_match_clauses(raw_clauses, env, stbl, None)
    pad = xar_kt_indent(lvl)
    sstr = xar_indent_cont(xar_kt_render_expr(scrut, env, stbl), pad)
    is_adt = xar_match_adt_in_p(clauses, env, stbl)
    is_simple_var = symbolp(scrut)
    use_subj = xar_kt_when_subj_ok_p(clauses, env, stbl, {})
    is_exh = (xar_kt_adt_exhaustive_p(clauses, env, stbl) if al_truthy(is_adt) else None)
    if al_truthy(is_simple_var):
        if al_truthy(use_subj):
            return (pad + "when (" + sstr + ") {\n" + xar_kt_render_match_subj_clauses(sstr, clauses, mode, al_wrap((lvl + 1)), env, stbl, is_adt, is_exh, None, None) + pad + "}\n")
        else:
            return (pad + "when {\n" + xar_kt_render_match_when_clauses(sstr, clauses, mode, al_wrap((lvl + 1)), env, stbl, is_adt, None, None) + pad + "}\n")
    else:
        mv, env2 = xar_kt_env_alloc(sym("__match"), env)
        if al_truthy(use_subj):
            return (pad + "val " + mv + " = " + sstr + "\n" + pad + "when (" + mv + ") {\n" + xar_kt_render_match_subj_clauses(mv, clauses, mode, al_wrap((lvl + 1)), env2, stbl, is_adt, is_exh, None, None) + pad + "}\n")
        else:
            return (pad + "val " + mv + " = " + sstr + "\n" + pad + "when {\n" + xar_kt_render_match_when_clauses(mv, clauses, mode, al_wrap((lvl + 1)), env2, stbl, is_adt, None, None) + pad + "}\n")

# Render `(recv-match ...)` in Kotlin via `alRecv()` / `alRecvTimeout(...)` followed by pattern matching.
# local
def xar_kt_render_recv_match_stmt(clauses, mode: str, lvl: int, env, stbl) -> str:
    pcls, has_after, to_e, abody = xar_split_recv_clauses(clauses, None)
    pad = xar_kt_indent(lvl)
    if (not al_truthy(has_after)):
        mv, env2 = xar_kt_env_alloc(sym("__msg"), env)
        return (pad + "val " + mv + " = alRecv() // recv-match\n" + (
            xar_kt_emit_pass(mode, lvl)
            if (pcls is None)
            else xar_kt_render_match_stmt(string_to_symbol(mv), pcls, mode, lvl, env2, stbl)
        ))
    else:
        mv, env2 = xar_kt_env_alloc(sym("__msg"), env)
        tstr = xar_kt_render_expr(to_e, env, stbl)
        astr = xar_kt_render_stmts(abody, mode, al_wrap((lvl + 1)), env2, stbl, None)
        mstr = (
            xar_kt_emit_pass(mode, al_wrap((lvl + 1)))
            if (pcls is None)
            else xar_kt_render_match_stmt(string_to_symbol(mv), pcls, mode, al_wrap((lvl + 1)), env2, stbl)
        )
        return (pad + "val " + mv + " = alRecvTimeout(" + tstr + ") // recv-match\n" + pad + "if (" + mv + " == null) {\n" + astr + pad + "} else {\n" + mstr + pad + "}\n")

# Render a single tail, expression, or void Kotlin statement form.
# local
def xar_kt_render_one_stmt(cur, mode: str, lvl: int, env, stbl, acc) -> str:
    if (not (pairp(cur) and symbolp(head(cur)))):
        return bytes_concat(reverse(cons(xar_kt_emit_ret_str(xar_kt_render_expr(cur, env, stbl), mode, lvl), acc)))
    else:
        hn = str(head(cur))
        args = tail(cur)
        if al_equal(hn, "progn"):
            if (args is None):
                return bytes_concat(reverse(cons(xar_kt_emit_pass(mode, lvl), acc)))
            else:
                return xar_kt_render_stmts(args, mode, lvl, env, stbl, acc)
        elif al_equal(hn, "with-arena"):
            pad = xar_kt_indent(lvl)
            return bytes_concat(
                reverse(
                    cons(
                        (pad + "// with-arena\n" + xar_kt_render_stmts(([None] if (args is None) else args), mode, lvl, env, stbl, None)),
                        acc
                    )
                )
            )
        elif al_truthy(xar_str_eq2(hn, "let", "par-let")):
            if (not pairp(args)):
                return bytes_concat(reverse(cons(xar_kt_emit_pass(mode, lvl), acc)))
            else:
                bnds = head(args)
                body = ([None] if (tail(args) is None) else tail(args))
                if (not al_truthy(xar_proper_list_p(bnds))):
                    return xar_kt_render_stmts(body, mode, lvl, env, stbl, acc)
                else:
                    pbnds, env2, stbl2 = xar_kt_let_prep_loop(bnds, body, env, env, stbl, None)
                    cmt = ((xar_kt_indent(lvl) + "// par-let\n") if al_equal(hn, "par-let") else "")
                    bstr = (cmt + xar_kt_emit_let_bnds(pbnds, lvl, None))
                    return xar_kt_render_stmts(body, mode, lvl, env2, stbl2, cons(bstr, acc))
        elif al_equal(hn, "let*"):
            if (not pairp(args)):
                return bytes_concat(reverse(cons(xar_kt_emit_pass(mode, lvl), acc)))
            else:
                bnds = head(args)
                body = ([None] if (tail(args) is None) else tail(args))
                if (not al_truthy(xar_proper_list_p(bnds))):
                    return xar_kt_render_stmts(body, mode, lvl, env, stbl, acc)
                else:
                    env2, stbl2, bstr = xar_kt_letstar_emit_loop(bnds, body, lvl, env, stbl, None)
                    return xar_kt_render_stmts(body, mode, lvl, env2, stbl2, cons(bstr, acc))
        elif al_truthy(xar_str_eq2(hn, "mv-let", "bind")):
            if (not (pairp(args) and pairp(tail(args)))):
                return bytes_concat(reverse(cons(xar_kt_emit_pass(mode, lvl), acc)))
            else:
                body = ([None] if (tail(tail(args)) is None) else tail(tail(args)))
                env2, bstr = xar_kt_emit_mvlet(head(args), head(tail(args)), body, lvl, env, stbl)
                return xar_kt_render_stmts(body, mode, lvl, env2, stbl, cons(bstr, acc))
        elif (al_equal(hn, "if") and (xar_proper_list_len(args) >= 2)):
            els = (head(tail(tail(args))) if pairp(tail(tail(args))) else None)
            return bytes_concat(
                reverse(
                    cons(
                        xar_kt_render_if_chain(head(args), head(tail(args)), els, mode, lvl, env, stbl, True, None),
                        acc
                    )
                )
            )
        elif al_equal(hn, "cond"):
            return bytes_concat(reverse(cons(xar_kt_render_cond_stmt(args, mode, lvl, env, stbl), acc)))
        elif al_equal(hn, "->>"):
            return xar_kt_render_stmts([xar_desugar_thread(args, env)], mode, lvl, env, stbl, acc)
        elif al_equal(hn, "case"):
            if (not pairp(args)):
                return bytes_concat(reverse(cons(xar_kt_emit_pass(mode, lvl), acc)))
            else:
                return bytes_concat(reverse(cons(xar_kt_render_case_stmt(head(args), tail(args), mode, lvl, env, stbl), acc)))
        elif al_equal(hn, "match"):
            if (not pairp(args)):
                return bytes_concat(reverse(cons(xar_kt_emit_pass(mode, lvl), acc)))
            else:
                return bytes_concat(reverse(cons(xar_kt_render_match_stmt(head(args), tail(args), mode, lvl, env, stbl), acc)))
        elif al_equal(hn, "recv-match"):
            return bytes_concat(reverse(cons(xar_kt_render_recv_match_stmt(args, mode, lvl, env, stbl), acc)))
        elif al_equal(hn, "error"):
            vals = xar_kt_render_expr_list(args, env, stbl, None)
            return bytes_concat(reverse(cons((xar_kt_indent(lvl) + "error(" + al_list_head_or(vals, "\"error\"") + ")\n"), acc)))
        elif al_equal(hn, "setq"):
            if (not (al_num_eq(xar_proper_list_len(args), 2) and symbolp(head(args)))):
                return bytes_concat(reverse(cons(xar_kt_emit_pass(mode, lvl), acc)))
            else:
                pad = xar_kt_indent(lvl)
                vnm = xar_kt_env_lookup(str(head(args)), env, stbl)
                val = xar_indent_cont(xar_kt_render_expr(head(tail(args)), env, stbl), pad)
                tail_2 = ("" if al_equal(mode, "void") else xar_kt_emit_ret_str(vnm, mode, lvl))
                return bytes_concat(reverse(cons((pad + vnm + " = " + val + "\n" + tail_2), acc)))
        elif al_equal(hn, "while"):
            if (not pairp(args)):
                return bytes_concat(reverse(cons(xar_kt_emit_pass(mode, lvl), acc)))
            else:
                pad = xar_kt_indent(lvl)
                cstr = xar_indent_cont(xar_kt_render_cond(head(args), env, stbl), pad)
                bstr = xar_kt_render_stmts(tail(args), "void", al_wrap((lvl + 1)), env, stbl, None)
                tail_2 = ("" if al_equal(mode, "void") else xar_kt_emit_ret_str("null", mode, lvl))
                return bytes_concat(reverse(cons((pad + "while (" + cstr + ") {\n" + bstr + pad + "}\n" + tail_2), acc)))
        else:
            es0 = xar_kt_render_expr(cur, env, stbl)
            es = (
                (es0 + ".toLong()")
                if ((al_equal(mode, "ret-typed") or al_equal(mode, "expr-typed")) and
                    (not (stbl is None)) and
                    al_truthy(stbl.get("__kt_ret_long")) and
                    al_truthy(xar_t15_kt_len_call_p(cur)))
                else es0
            )
            return bytes_concat(reverse(cons(xar_kt_emit_ret_str(es, mode, lvl), acc)))

# Render a sequence of Alien body forms into Kotlin statements in return, expression, or void mode.
def xar_kt_render_stmts(stmts, mode: str, lvl: int, env, stbl, acc) -> str:
    if (not pairp(stmts)):
        return bytes_concat(reverse(cons(xar_kt_emit_pass(mode, lvl), acc)))
    else:
        cur = head(stmts)
        rem = tail(stmts)
        if pairp(rem):
            s1 = xar_kt_render_one_stmt(cur, "void", lvl, env, stbl, None)
            return xar_kt_render_stmts(rem, mode, lvl, env, stbl, cons(s1, acc))
        else:
            return xar_kt_render_one_stmt(cur, mode, lvl, env, stbl, acc)

# Allocate a Kotlin function parameter name, renaming bare `_` to a valid identifier (`_unused`) since Kotlin forbids `fun f(_: T)`.
# local
def xar_kt_alloc_fn_param(sym_2, env):
    if (symbolp(sym_2) and (not al_equal(str(sym_2), "_"))):
        return xar_kt_env_alloc(sym_2, env)
    else:
        return xar_kt_env_alloc(sym("_unused"), env)

# Bind function/lambda parameters into Kotlin scope, collecting names, types, `&rest` flag, refinements, and `!unique`.
# local
def xar_kt_bind_params_loop(ps, is_macro, env, stbl, acc_n, acc_t, acc_p, acc_u):
    kw = xar_env_kw(env)
    if (ps is None):
        return (reverse(acc_n), reverse(acc_t), None, reverse(acc_p), reverse(acc_u), env)
    elif (pairp(ps) and symbolp(head(ps)) and al_equal(string_downcase(str(head(ps))), "&rest")):
        if pairp(tail(ps)):
            sym_2, has_ty, ty, has_pred, pred = xar_split_typed_param(head(tail(ps)))
            nm, env2 = xar_kt_alloc_fn_param(sym_2, env)
            tys = (
                xar_kt_render_type(xar_rest_elem_ty(ty, env, stbl), kw, env, stbl)
                if al_truthy(has_ty)
                else "Any?"
            )
            np = (cons(pred, acc_p) if al_truthy(has_pred) else acc_p)
            return (reverse(cons(nm, acc_n)), reverse(cons(tys, acc_t)), True, reverse(np), reverse(acc_u), env2)
        else:
            return (reverse(acc_n), reverse(acc_t), None, reverse(acc_p), reverse(acc_u), env)
    elif pairp(ps):
        sym_2, has_ty, ty, has_pred, pred = xar_split_typed_param(head(ps))
        nm, env2 = xar_kt_alloc_fn_param(sym_2, env)
        tys = (xar_kt_render_type(xar_t21_bor_erase(ty), kw, env, stbl) if al_truthy(has_ty) else "Any?")
        np = (cons(pred, acc_p) if al_truthy(has_pred) else acc_p)
        nu = (
            cons((nm + ": " + str(ty)), acc_u)
            if (al_truthy(has_ty) and al_truthy(xar_ty_is_unique_p(ty)))
            else acc_u
        )
        return xar_kt_bind_params_loop(tail(ps), is_macro, env2, stbl, cons(nm, acc_n), cons(tys, acc_t), np, nu)
    elif symbolp(ps):
        nm, env2 = xar_kt_alloc_fn_param(ps, env)
        return (reverse(cons(nm, acc_n)), reverse(cons("Any?", acc_t)), is_macro, reverse(acc_p), reverse(acc_u), env2)
    else:
        return (reverse(acc_n), reverse(acc_t), None, reverse(acc_p), reverse(acc_u), env)

# Bind a parameter list in a fresh local used-set and merge bound names into the outer scope.
def xar_kt_bind_params(params, is_macro, env0, stbl):
    top_used = xar_env_used(env0)
    param_env0 = xar_env_with_used(env0, {})
    pnames, ptypes, has_rest, preqs, uniq_ps, env1_raw = xar_kt_bind_params_loop(params, is_macro, param_env0, stbl, None, None, None, None)
    env1 = xar_env_with_used(env1_raw, xar_merge_used_loop(map_keys(xar_env_used(env1_raw)), top_used))
    return (pnames, ptypes, has_rest, preqs, uniq_ps, env1)

# Format Kotlin function parameter declarations (`a: Long`, or `vararg rest: T` for `&rest`).
# local
def xar_kt_fmt_fn_params(pnames, ptypes, has_rest, acc) -> str:
    if (pnames is None):
        return string_join(reverse(acc), ", ")
    else:
        nm = head(pnames)
        ty = head(ptypes)
        is_last = al_bool((tail(pnames) is None))
        entry = (
            ("vararg " + nm + ": " + ty)
            if (al_truthy(has_rest) and al_truthy(is_last))
            else (nm + ": " + ty)
        )
        return xar_kt_fmt_fn_params(tail(pnames), tail(ptypes), has_rest, cons(entry, acc))

# Emit Kotlin `require(...)` or `check(...)` contract assertions at indentation `lvl`.
# local
def xar_kt_render_contracts(exprs, fn_nm: str, kind: str, lvl: int, env, stbl, acc) -> str:
    if (exprs is None):
        return bytes_concat(reverse(acc))
    else:
        es = xar_kt_render_cond(head(exprs), env, stbl)
        line = (xar_kt_indent(lvl) + fn_nm + "(" + es + ") { \"" + kind + " contract failed\" }\n")
        return xar_kt_render_contracts(tail(exprs), fn_nm, kind, lvl, env, stbl, cons(line, acc))

# Emit Kotlin `// decreases: ...` contract notes at indentation `lvl`.
# local
def xar_kt_render_contract_cmts(exprs, kind: str, lvl: int, env, stbl, acc) -> str:
    if (exprs is None):
        return bytes_concat(reverse(acc))
    else:
        es = xar_sanitize_comment(xar_kt_render_expr(head(exprs), env, stbl), None)
        line = (xar_kt_indent(lvl) + "// " + kind + ": " + es + "\n")
        return xar_kt_render_contract_cmts(tail(exprs), kind, lvl, env, stbl, cons(line, acc))

# Render a Kotlin function body, wrapping in a `val result = ...` check block when `ensures` contracts exist.
# local
def xar_kt_render_fn_body(body, ret_mode: str, ret_ann: str, lvl: int, ens, env1, stbl) -> str:
    if (ens is None):
        return xar_kt_render_stmts(body, ret_mode, lvl, env1, stbl, None)
    else:
        res_nm, env_ens = xar_kt_env_alloc(sym("result"), env1)
        pad = xar_kt_indent(lvl)
        res_bind = (
            (pad + "val " + res_nm + " = " + xar_kt_render_expr(head(body), env1, stbl) + "\n")
            if ((tail(body) is None) and (not al_truthy(xar_go_compound_form_p(head(body)))))
            else (pad + "val " + res_nm + ": " + ret_ann + " = run {\n" + xar_kt_render_stmts(body, ("expr-typed" if al_equal(ret_mode, "ret-typed") else "expr"), al_wrap((lvl + 1)), env1, stbl, None) + pad + "}\n")
        )
        return (res_bind + xar_kt_render_contracts(ens, "check", "ensures", lvl, env_ens, stbl, None) + pad + "return " + res_nm + "\n")

# Record `Boolean` and `String`-typed Kotlin parameters in `stbl` so conditions and `len` lower natively.
def xar_kt_record_param_types(pnames, ptypes, stbl):
    if ((pnames is None) or (ptypes is None)):
        return stbl
    else:
        nm = head(pnames)
        ty = head(ptypes)
        s1 = (xar_kt_put_in(stbl, "__kt_lbools", nm, True) if al_equal(ty, "Boolean") else stbl)
        s2 = (xar_kt_put_in(s1, "__kt_lstrs", nm, True) if al_truthy(xar_kt_is_string_ty_p(ty)) else s1)
        return xar_kt_record_param_types(tail(pnames), tail(ptypes), s2)

# Render a `def`/`def-`/`defun`/`defmacro` form as an idiomatic Kotlin `fun` or `private fun`.
# local
def xar_kt_render_defun_env(form, kind_tag: str, lvl: int, env0, stbl) -> str:
    _fn_sym, fn_raw, tparams0 = xar_split_fn_hdr(head(tail(form)))
    tparams_all, evars = xar_partition_tparams(tparams0)
    lenvs = xar_t12_len_tparams(form, tparams_all)
    tparams = xar_t12_strip_len_tps(tparams_all, lenvs, None)
    params = head(tail(tail(form)))
    rest = tail(tail(tail(form)))
    kw = xar_env_kw(env0)
    pad = xar_kt_indent(lvl)
    fn_name = xar_kt_sanitize_ident(fn_raw, kw)
    mod_ctx = xar_env_to_mod_ctx(env0)
    tvars, tpset0 = xar_disambig_tparams(tparams, kw, True)
    tpset_own = xar_t12_tpset_with_lens(tpset0, lenvs)
    tpset = xar_t15_sk_merge_tpset((None if (stbl is None) else stbl.get("__cur_tpset")), tpset_own)
    evset = (None if (evars is None) else xar_tparam_strs_to_set(evars, {}))
    stbl_tp = xar_stbl_with_evset(xar_stbl_with_tpset(stbl, tpset), evset)
    vis = ("private " if al_equal(kind_tag, "local") else ("override " if al_equal(kind_tag, "override") else ""))
    if (not ((params is None) or pairp(params) or symbolp(params))):
        return (pad + vis + "val " + fn_name + " = " + xar_kt_render_expr(params, env0, stbl) + "\n\n")
    else:
        tvars_all, wparams, stbl_w = xar_t15_kt_prep_where(xar_t15_where(head(tail(form))), tvars, params, tpset, env0, stbl_tp)
        has_ret, raw_ret, has_cap, cap_spec, reqs0, ens0, decs, body = xar_split_defun_parts_ev(rest, evset)
        ret_ty_expr, has_rpred, rpred = (
    xar_split_ret_refinement_tp(raw_ret, stbl_w, tpset, mod_ctx)
    if al_truthy(has_ret)
    else (None, None, None)
)
        pnames, ptypes, has_rest, param_reqs, uniq_ps, env1 = xar_kt_bind_params(params, al_equal(kind_tag, "macro"), env0, stbl_w)
        tdecl = ("" if (tvars_all is None) else ("<" + string_join(tvars_all, ", ") + "> "))
        stbl_m = map_put(map_put(map_put(stbl_w, "__kt_lbools", {}), "__kt_lstrs", {}), "__kt_muts", xar_sk_collect_muts(body, {}))
        stbl_fn0 = xar_stbl_with_param_tys(xar_kt_record_param_types(pnames, ptypes, stbl_m), params)
        reqs = xar_append_fast(param_reqs, reqs0)
        ens = (cons(rpred, ens0) if al_truthy(has_rpred) else ens0)
        ret_ann = (
            xar_kt_render_type_tp(ret_ty_expr, kw, env1, stbl_fn0, tpset)
            if al_truthy(has_ret)
            else "Any?"
        )
        stbl_fn = (map_put(stbl_fn0, "__kt_ret_long", True) if al_equal(ret_ann, "Long") else stbl_fn0)
        ret_mode = ("ret" if al_equal(ret_ann, "Any?") else "ret-typed")
        cap_s = (xar_fmt_cap_spec(cap_spec) if al_truthy(has_cap) else (string_join(evars, " ") if (not (evars is None)) else None))
        m_cmt = ((pad + "// macro\n") if al_equal(kind_tag, "macro") else "")
        c_cmt = ("" if (cap_s is None) else (pad + "// !caps: " + xar_sanitize_comment(cap_s, None) + "\n"))
        u_all = (
            xar_append_fast(uniq_ps, [("-> " + str(ret_ty_expr))])
            if (al_truthy(has_ret) and al_truthy(xar_ty_is_unique_p(ret_ty_expr)))
            else uniq_ps
        )
        u_cmt = (
            ""
            if (u_all is None)
            else (pad + "// !unique: " + xar_sanitize_comment(string_join(u_all, ", "), None) + "\n")
        )
        pstr = xar_t15_sk_join_params(wparams, xar_kt_fmt_fn_params(pnames, ptypes, has_rest, None))
        blvl = al_wrap((lvl + 1))
        return (m_cmt + c_cmt + u_cmt + pad + vis + "fun " + tdecl + fn_name + "(" + pstr + "): " + ret_ann + " {\n" + xar_kt_render_contract_cmts(decs, "decreases", blvl, env1, stbl_fn, None) + xar_kt_render_contracts(reqs, "require", "requires", blvl, env1, stbl_fn, None) + xar_kt_render_fn_body(body, ret_mode, ret_ann, blvl, ens, env1, stbl_fn) + pad + "}\n\n")

# Format Kotlin `data class` constructor properties (`val field: Type`).
# local
def xar_kt_struct_prop_list(fields, env, stbl, kw, tpset, idx: int, acc):
    if (not pairp(fields)):
        return reverse(acc)
    else:
        fsym, has_ty, ty = xar_split_typed_item(head(fields))
        fnm = (xar_kt_field_ident(str(fsym), kw) if symbolp(fsym) else ("v" + str(idx)))
        fty = (xar_kt_render_type_tp(ty, kw, env, stbl, tpset) if al_truthy(has_ty) else "Any?")
        return xar_kt_struct_prop_list(tail(fields), env, stbl, kw, tpset, al_wrap((idx + 1)), cons(("val " + fnm + ": " + fty), acc))

# Render `(struct ...)` / `(defstruct ...)` as a Kotlin `data class` (or `class` when empty).
# local
def xar_kt_render_struct_env(form, lvl: int, env, stbl) -> str:
    _ssym, sname_raw, tparams = xar_split_type_hdr(head(tail(form)))
    kw = xar_env_kw(env)
    pad = xar_kt_indent(lvl)
    cname = xar_kt_lookup_pascal(sname_raw, env, stbl, kw)
    tvars, tpset = xar_disambig_tparams(tparams, kw, True)
    tdecl = ("" if (tvars is None) else ("<" + string_join(tvars, ", ") + ">"))
    stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams)
    fields = xar_struct_fields_ctx(form, stbl_tp, ({} if (tpset is None) else tpset), xar_env_to_mod_ctx(env))
    props = xar_kt_struct_prop_list(fields, env, stbl_tp, kw, tpset, 0, None)
    if (props is None):
        return (pad + "class " + cname + tdecl + "\n\n")
    elif ((xar_proper_list_len(props) <= 2) and (al_len(string_join(props, ", ")) <= 72)):
        return (pad + "data class " + cname + tdecl + "(" + string_join(props, ", ") + ")\n\n")
    else:
        pad1 = xar_kt_indent(al_wrap((lvl + 1)))
        return (pad + "data class " + cname + tdecl + "(\n" + pad1 + string_join(props, (",\n" + pad1)) + "\n" + pad + ")\n\n")

# Check whether a type expression places any declared type variable in a contravariant `(fn (args...) ...)` parameter position.
# local
def xar_kt_contra_ty_p(ty, tpset) -> bool:
    if (not pairp(ty)):
        return None
    elif (symbolp(head(ty)) and
        al_truthy(xar_str_eq2(string_downcase(str(head(ty))), "fn", "function")) and
        pairp(tail(ty))):
        return al_or(
            xar_kt_mentions_any_tp_p(head(tail(ty)), tpset),
            lambda: (xar_kt_contra_ty_p(head(tail(tail(ty))), tpset) if pairp(tail(tail(ty))) else None)
        )
    else:
        return al_or(xar_kt_contra_ty_p(head(ty), tpset), lambda: xar_kt_contra_ty_p(tail(ty), tpset))

# Check whether a type expression mentions any type parameter key in `tpset`.
# local
def xar_kt_mentions_any_tp_p(ty, tpset) -> bool:
    if (tpset is None):
        return None
    elif symbolp(ty):
        return al_bool((string_downcase(str(ty)) in tpset))
    elif pairp(ty):
        return al_or(
            xar_kt_mentions_any_tp_p(head(ty), tpset),
            lambda: xar_kt_mentions_any_tp_p(tail(ty), tpset)
        )
    else:
        return None

# Build `<out A, out B>` or `<A, B>` type parameter header for a Kotlin `sealed interface`.
# local
def xar_kt_fmt_sealed_tparams(tvars, covar: bool) -> str:
    if (tvars is None):
        return ""
    else:
        return ("<" + string_join(xar_map_list(tvars, (lambda v: (("out " + v) if al_truthy(covar) else v))), ", ") + ">")

# Build `<Nothing, ...>` supertype arguments for a covariant Kotlin `data object` ADT variant.
# local
def xar_kt_nothing_args(tvars) -> str:
    if (tvars is None):
        return ""
    else:
        return ("<" + string_join(xar_map_list(tvars, (lambda _v: "Nothing")), ", ") + ">")

# Render each variant of a `(data ...)` declaration inside a Kotlin `sealed interface`.
# local
def xar_kt_render_data_variants(vs, lvl: int, tname: str, tvars, covar: bool, env, stbl, kw, tpset, acc) -> str:
    if (not pairp(vs)):
        return bytes_concat(reverse(acc))
    else:
        v = head(vs)
        vraw = (str(head(v)) if pairp(v) else str(v))
        vcls = xar_kt_pascal_ident(vraw, kw)
        fields = (tail(v) if pairp(v) else None)
        pad = xar_kt_indent(lvl)
        tuse = ("" if (tvars is None) else ("<" + string_join(tvars, ", ") + ">"))
        tdecl = xar_kt_fmt_sealed_tparams(tvars, covar)
        line = (
            (
                (pad + "data object " + vcls + " : " + tname + xar_kt_nothing_args(tvars) + "\n")
                if ((tvars is None) or al_truthy(covar))
                else (pad + "class " + vcls + tdecl + " : " + tname + tuse + "\n")
            )
            if (fields is None)
            else (
                lambda props:
                    (pad + "data class " + vcls + tdecl + "(" + string_join(props, ", ") + ") : " + tname + tuse + "\n")
            )(xar_kt_struct_prop_list(fields, env, stbl, kw, tpset, 0, None))
        )
        return xar_kt_render_data_variants(tail(vs), lvl, tname, tvars, covar, env, stbl, kw, tpset, cons(line, acc))

# Render `(data ...)` as an idiomatic Kotlin `sealed interface` with nested `data class` / `data object` variants.
# local
def xar_kt_render_data_env(form, lvl: int, env, stbl) -> str:
    _tsym, tname_raw, tparams = xar_split_type_hdr(head(tail(form)))
    kw = xar_env_kw(env)
    pad = xar_kt_indent(lvl)
    tname = xar_kt_lookup_pascal(tname_raw, env, stbl, kw)
    vs = tail(tail(form))
    tvars, tpset = xar_disambig_tparams(tparams, kw, True)
    stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams)
    covar = (al_bool((not (tvars is None))) and al_bool((not al_truthy(xar_kt_contra_ty_p(vs, tpset)))))
    tdecl = xar_kt_fmt_sealed_tparams(tvars, covar)
    return (pad + "sealed interface " + tname + tdecl + " {\n" + xar_kt_render_data_variants(vs, al_wrap((lvl + 1)), tname, tvars, covar, env, stbl_tp, kw, tpset, None) + pad + "}\n\n")

# Render `(type Alias Target)` as a Kotlin `typealias`.
# local
def xar_kt_render_type_alias_env(form, lvl: int, env, stbl) -> str:
    _tsym, tname_raw, tparams = xar_split_type_hdr(head(tail(form)))
    kw = xar_env_kw(env)
    pad = xar_kt_indent(lvl)
    cname = xar_kt_lookup_pascal(tname_raw, env, stbl, kw)
    tvars, tpset = xar_disambig_tparams(tparams, kw, True)
    tdecl = ("" if (tvars is None) else ("<" + string_join(tvars, ", ") + ">"))
    stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams)
    rhs = xar_kt_render_type_tp(head(tail(tail(form))), kw, env, stbl_tp, tpset)
    return (pad + "typealias " + cname + tdecl + " = " + rhs + "\n\n")

# Render trait method signatures inside a Kotlin `interface`.
# local
def xar_kt_trait_methods(ms, lvl: int, env, stbl, kw, tpset, acc) -> str:
    if (ms is None):
        return bytes_concat(reverse(acc))
    else:
        mraw, params, has_ret, ret = xar_trait_method_parts(head(ms))
        pn, pt, _hr, _pr, _uq, _e2 = xar_kt_bind_params(params, None, env, stbl)
        rty = (xar_kt_render_type_tp(ret, kw, env, stbl, tpset) if al_truthy(has_ret) else "Any?")
        return xar_kt_trait_methods(tail(ms), lvl, env, stbl, kw, tpset, cons(
            (xar_kt_indent(lvl) + "fun " + xar_kt_sanitize_ident(mraw, kw) + "(" + xar_kt_fmt_fn_params(pn, pt, None, None) + "): " + rty + "\n"),
            acc
        ))

# Render a `(trait ...)` declaration as a Kotlin `interface` (dispatching Wave-T15 traits to multi-param/assoc interfaces).
# local
def xar_kt_render_trait_env(f, lvl: int, env, stbl) -> str:
    if al_truthy(xar_t18b_trait_is_dyn_p(f)):
        return xar_t18b_kt_dyn_trait(f, lvl, env, stbl)
    elif al_truthy(xar_t15_trait_p(f)):
        return (xar_t18b_trait_eff_comment(f, (xar_kt_indent(lvl) + "// ")) + xar_t15_kt_render_trait(f, lvl, env, stbl))
    else:
        traw, tyvar = xar_trait_hdr(f)
        kw = xar_env_kw(env)
        pad = xar_kt_indent(lvl)
        tname = xar_kt_lookup_pascal(traw, env, stbl, kw)
        tv = ("" if al_equal(tyvar, "") else xar_kt_pascal_ident(tyvar, kw))
        tpset = (None if al_equal(tyvar, "") else map_put({}, tyvar, tv))
        stbl_tp = xar_stbl_with_tpset(stbl, tpset)
        return (xar_t18b_trait_eff_comment(f, (pad + "// ")) + pad + "interface " + tname + ("" if al_equal(tv, "") else ("<" + tv + ">")) + " {\n" + xar_kt_trait_methods(xar_trait_methods(f), al_wrap((lvl + 1)), env, stbl_tp, kw, tpset, None) + pad + "}\n\n")

# Extract bare type-parameter symbols from a parameterized impl's constraint list (`((s Store))` -> `(s)`).
# local
def xar_kt_impl_tp_syms(cs, acc):
    if (not pairp(cs)):
        return reverse(acc)
    else:
        c = head(cs)
        s = (head(c) if pairp(c) else c)
        return xar_kt_impl_tp_syms(tail(cs), (cons(s, acc) if symbolp(s) else acc))

# Attach enclosing impl type-parameter symbols onto an impl member's `def` header when non-empty.
# local
def xar_kt_impl_add_tparams(d, tps):
    if (tps is None):
        return d
    else:
        hdr = head(tail(d))
        if symbolp(hdr):
            return cons(head(d), cons(cons(hdr, tps), tail(tail(d))))
        elif pairp(hdr):
            return cons(head(d), cons(cons(head(hdr), xar_append_fast(tps, tail(hdr))), tail(tail(d))))
        else:
            return d

# Check whether raw Alien type expression `ty` mentions lowercased trait type variable `tyvar`.
# local
def xar_kt_mentions_tyvar_p(ty, tyvar: str) -> bool:
    if symbolp(ty):
        return al_equal(string_downcase(str(ty)), tyvar)
    elif pairp(ty):
        return al_or(
            xar_kt_mentions_tyvar_p(head(ty), tyvar),
            lambda: xar_kt_mentions_tyvar_p(tail(ty), tyvar)
        )
    else:
        return None

# Return the 0-based index of the first parameter whose raw type equals `tyvar`, or -1 if absent.
# local
def xar_kt_find_tyvar_param(ps, tyvar: str, idx: int) -> int:
    if (not pairp(ps)):
        return -1
    else:
        _psym, has_ty, ty = xar_split_typed_item(head(ps))
        if (al_truthy(has_ty) and symbolp(ty) and al_equal(string_downcase(str(ty)), tyvar)):
            return idx
        else:
            return xar_kt_find_tyvar_param(tail(ps), tyvar, al_wrap((idx + 1)))

# Count top-level commas at nesting depth 1 inside `<...>` of a Kotlin type string, or -1 if unbalanced.
# local
def xar_kt_count_targs_loop(s: str, i: int, end: int, depth: int, commas: int) -> int:
    if (i >= end):
        if al_num_eq(depth, 1):
            return commas
        else:
            return -1
    else:
        c = al_at(s, i)
        if al_num_eq(c, 60):
            return xar_kt_count_targs_loop(s, al_wrap((i + 1)), end, al_wrap((depth + 1)), commas)
        elif al_num_eq(c, 62):
            if (depth <= 1):
                return -1
            else:
                return xar_kt_count_targs_loop(s, al_wrap((i + 1)), end, al_wrap((depth - 1)), commas)
        elif (al_num_eq(c, 44) and al_num_eq(depth, 1)):
            return xar_kt_count_targs_loop(s, al_wrap((i + 1)), end, depth, al_wrap((commas + 1)))
        else:
            return xar_kt_count_targs_loop(s, al_wrap((i + 1)), end, depth, commas)

# Build `n` star-projection tokens joined by `", "` (`1` -> `"*"`, `2` -> `"*, *"`).
# local
def xar_kt_stars(n: int, acc) -> str:
    if (n <= 0):
        return string_join(acc, ", ")
    else:
        return xar_kt_stars(al_wrap((n - 1)), cons("*", acc))

# Erase top-level Kotlin generic type arguments to star projections (`Wrap<S>` -> `Wrap<*>`); nil if invalid in `is`.
# local
def xar_kt_erased_ty(raw: str):
    s = xar_trim(xar_strip_blk_cmts(raw))
    n = al_len(s)
    if al_num_eq(n, 0):
        return None
    elif (al_equal(s, "Any") or al_equal(s, "Any?")):
        return "Any?"
    elif (al_num_eq(al_at(s, 0), 40) or al_num_eq(al_at(s, al_wrap((n - 1))), 63)):
        return None
    else:
        lt = bytes_find_byte(s, 0, 60)
        if (lt < 0):
            return s
        elif (not al_num_eq(al_at(s, al_wrap((n - 1))), 62)):
            return None
        else:
            commas = xar_kt_count_targs_loop(s, al_wrap((lt + 1)), al_wrap((n - 1)), 1, 0)
            if (commas < 0):
                return None
            else:
                return (al_sub(s, 0, al_wrap((lt + 1))) + xar_kt_stars(al_wrap((commas + 1)), None) + ">")

# Check whether an impl form defines a member whose lowercased name equals `mlow`.
# local
def xar_kt_impl_has_method_p(ifrm, mlow: str) -> bool:
    return al_bool((not (head(xar_filter(
        xar_impl_members(ifrm),
        (lambda d: al_equal(string_downcase(xar_impl_member_name(d)), mlow))
    )) is None)))

# Build argument expressions for one `when` branch of a Kotlin unary-trait fallback dispatcher.
# local
def xar_kt_fwd_call_args(pnames, raw_ps, ridx: int, tyvar: str, full_ty: str, erased: str, is_param: bool, idx: int, acc):
    if ((not pairp(pnames)) or (not pairp(raw_ps))):
        return reverse(acc)
    else:
        pnm = head(pnames)
        _ps, has_ty, pty = xar_split_typed_item(head(raw_ps))
        arg = ((
            ("(" + pnm + " as " + full_ty + ")")
            if ((not al_truthy(is_param)) and (not al_equal(erased, full_ty)))
            else pnm
        ) if al_num_eq(idx, ridx) else (("(" + pnm + " as " + (erased if al_truthy(is_param) else full_ty) + ")") if (al_truthy(has_ty) and symbolp(pty) and al_equal(string_downcase(str(pty)), tyvar)) else pnm))
        return xar_kt_fwd_call_args(tail(pnames), tail(raw_ps), ridx, tyvar, full_ty, erased, is_param, al_wrap((idx + 1)), cons(arg, acc))

# Build `is T -> method(...)` branches across all impl records for one unary trait method, or `'skip`.
# local
def xar_kt_fwd_branches(recs, mlow: str, mname: str, ridx: int, tyvar: str, pnames, raw_ps, cm, pad1: str, env, stbl, kw, seen, acc):
    if (not pairp(recs)):
        return reverse(acc)
    else:
        r = head(recs)
        ifrm = xar_impl_rec_form(r)
        imod = xar_impl_rec_mod(r)
        if (not al_truthy(xar_kt_impl_has_method_p(ifrm, mlow))):
            return xar_kt_fwd_branches(tail(recs), mlow, mname, ridx, tyvar, pnames, raw_ps, cm, pad1, env, stbl, kw, seen, acc)
        else:
            _tr, ity = xar_impl_hdr(ifrm)
            cs = xar_impl_cons(ifrm)
            is_param = pairp(cs)
            raw_tps = (xar_tparam_strs(xar_kt_impl_tp_syms(cs, None), None) if al_truthy(is_param) else None)
            _tvs, tpset = xar_disambig_tparams(raw_tps, kw, True)
            stbl_i = (stbl if (tpset is None) else xar_stbl_with_tpset(stbl, tpset))
            full_ty = xar_trim(xar_strip_blk_cmts(xar_kt_render_type_tp(ity, kw, env, stbl_i, tpset)))
            erased = xar_kt_erased_ty(full_ty)
            if ((erased is None) or al_equal(erased, "Any?")):
                return sym("skip")
            elif (erased in seen):
                return xar_kt_fwd_branches(tail(recs), mlow, mname, ridx, tyvar, pnames, raw_ps, cm, pad1, env, stbl, kw, seen, acc)
            else:
                cpfx = ("" if ((imod is None) or al_equal(imod, cm)) else (xar_kt_mod_ns(imod, kw) + "."))
                cargs = xar_kt_fwd_call_args(pnames, raw_ps, ridx, tyvar, full_ty, erased, is_param, 0, None)
                line = (pad1 + "is " + erased + " -> " + cpfx + mname + "(" + string_join(cargs, ", ") + ")\n")
                return xar_kt_fwd_branches(tail(recs), mlow, mname, ridx, tyvar, pnames, raw_ps, cm, pad1, env, stbl, kw, map_put(seen, erased, True), cons(line, acc))

# Build parameter type strings for a Kotlin unary-trait fallback dispatcher (`Any?` wherever `tyvar` appears).
# local
def xar_kt_fwd_param_tys(raw_ps, tyvar: str, kw, env, stbl, acc):
    if (not pairp(raw_ps)):
        return reverse(acc)
    else:
        _ps, has_ty, pty = xar_split_typed_item(head(raw_ps))
        tstr = ("Any?" if (not al_truthy(has_ty)) else ("Any?" if al_truthy(xar_kt_mentions_tyvar_p(pty, tyvar)) else xar_kt_render_type_tp(pty, kw, env, stbl, None)))
        return xar_kt_fwd_param_tys(tail(raw_ps), tyvar, kw, env, stbl, cons(tstr, acc))

# Find the trait method declaration matching lowercased name `mlow` inside `ms`, or `nil`.
# local
def xar_kt_find_trait_method(ms, mlow: str):
    if (not pairp(ms)):
        return None
    elif al_equal(string_downcase(str(head(head(ms)))), mlow):
        return head(ms)
    else:
        return xar_kt_find_trait_method(tail(ms), mlow)

# Emit `when`-based `Any?` fallback dispatchers for a unary trait's methods so generic callers resolve in Kotlin.
# local
def xar_kt_trait_forwarders(mlows, tf, recs, lvl: int, env, stbl, kw, acc) -> str:
    if ((not pairp(mlows)) or (tf is None)):
        return bytes_concat(reverse(acc))
    else:
        mlow = head(mlows)
        md = xar_kt_find_trait_method(xar_trait_methods(tf), mlow)
        if (md is None):
            return xar_kt_trait_forwarders(tail(mlows), tf, recs, lvl, env, stbl, kw, acc)
        else:
            _tr, tyvar = xar_trait_hdr(tf)
            mraw, params, has_ret, ret = xar_trait_method_parts(md)
            ridx = (-1 if al_equal(tyvar, "") else xar_kt_find_tyvar_param(params, tyvar, 0))
            if (ridx < 0):
                return xar_kt_trait_forwarders(tail(mlows), tf, recs, lvl, env, stbl, kw, acc)
            else:
                pn, _pt, _hr, _pr, _uq, _e2 = xar_kt_bind_params(params, None, env, stbl)
                mname = xar_kt_sanitize_ident(mraw, kw)
                ptys = xar_kt_fwd_param_tys(params, tyvar, kw, env, stbl, None)
                rty = ("Any?" if (not al_truthy(has_ret)) else ("Any?" if al_truthy(xar_kt_mentions_tyvar_p(ret, tyvar)) else xar_kt_render_type_tp(ret, kw, env, stbl, None)))
                pad = xar_kt_indent(lvl)
                pad1 = xar_kt_indent(al_wrap((lvl + 1)))
                cm = xar_env_curmod(env)
                rnm = nth(ridx, pn)
                brs = xar_kt_fwd_branches(recs, mlow, mname, ridx, tyvar, pn, params, cm, pad1, env, stbl, kw, {}, None)
                if (al_eq(brs, sym("skip")) or (brs is None)):
                    return xar_kt_trait_forwarders(tail(mlows), tf, recs, lvl, env, stbl, kw, acc)
                else:
                    fn_s = (pad + "fun " + mname + "(" + xar_kt_fmt_fn_params(pn, ptys, None, None) + "): " + rty + " = when (" + rnm + ") {\n" + bytes_concat(brs) + pad1 + "else -> error(\"no impl for " + mname + "\")\n" + pad + "}\n\n")
                    return xar_kt_trait_forwarders(tail(mlows), tf, recs, lvl, env, stbl, kw, cons(fn_s, acc))

# Render an `(impl ...)` block in Kotlin (dispatching Wave-T15 impls to witness `object` or generic `class` declarations).
# local
def xar_kt_render_impl_env(f, lvl: int, env, stbl) -> str:
    if al_truthy(xar_t15_impl_p(f, env, stbl)):
        tkey = xar_resolve_trait_key_env(str(xar_t15_impl_trait(f)), env, stbl)
        tf = xar_trait_form_of(tkey, stbl)
        if ((not (tf is None)) and al_truthy(xar_t18b_trait_is_dyn_p(tf))):
            return xar_t18b_kt_dyn_t15_impl(f, lvl, env, stbl)
        else:
            return xar_t15_kt_render_impl(f, lvl, env, stbl)
    else:
        traw, ty = xar_impl_hdr(f)
        kw = xar_env_kw(env)
        cm = xar_env_curmod(env)
        pad = xar_kt_indent(lvl)
        tkey = xar_resolve_trait_key_env(traw, env, stbl)
        tf = xar_trait_form_of(tkey, stbl)
        recs = xar_trait_impl_recs(tkey, stbl)
        tps = xar_kt_impl_tp_syms(xar_impl_cons(f), None)
        hdr = (pad + "// impl (" + xar_sanitize_comment((traw + " " + xar_ty_expr_label(ty)), None) + ")\n")
        bodies = xar_kt_render_impl_bodies(xar_impl_members(f), tps, lvl, env, stbl, None)
        fwd = (
            xar_kt_trait_forwarders(xar_trait_method_lows(tf, xar_trait_impls(tkey, stbl)), tf, recs, lvl, env, stbl, kw, None)
            if ((not (tf is None)) and al_truthy(xar_impl_is_last_rec_p(f, cm, recs)))
            else ""
        )
        return (hdr + bodies + fwd)

# Render each method of an `(impl ...)` block as a Kotlin `fun`, carrying enclosing impl type parameters.
# local
def xar_kt_render_impl_bodies(ds, tps, lvl: int, env, stbl, acc) -> str:
    if (ds is None):
        return bytes_concat(reverse(acc))
    else:
        return xar_kt_render_impl_bodies(tail(ds), tps, lvl, env, stbl, cons(xar_kt_render_defun_env(xar_kt_impl_add_tparams(head(ds), tps), "pub", lvl, env, stbl), acc))

# Render an external `(import ...)` form as a Kotlin comment while eliding inline module imports.
# local
def xar_kt_render_import(args, lvl: int, stbl) -> str:
    if ((args is None) or (not symbolp(head(args)))):
        return ""
    else:
        mraw = str(head(args))
        mlow = string_downcase(mraw)
        if al_truthy(xar_inline_mod_p(mlow, stbl)):
            return ""
        else:
            has_al, alias, has_on, onlys = xar_parse_import_opts(tail(args), None, None, None, None)
            ap = ((" as " + str(alias)) if al_truthy(has_al) else "")
            op = (
                (" (" + string_join(xar_export_names(onlys, None), ", ") + ")")
                if (al_truthy(has_on) and al_truthy(xar_proper_list_p(onlys)))
                else ""
            )
            return (xar_kt_indent(lvl) + "// import " + xar_sanitize_comment((mraw + ap + op), None) + "\n\n")

# Render an inline `(module M ...)` block as a Kotlin `object ModName { ... }` namespace.
# local
def xar_kt_render_module_env(form, lvl: int, env, stbl, annotate, docmap, doc_pfx) -> str:
    mname = str(head(tail(form)))
    mlow = string_downcase(mname)
    kw = xar_env_kw(env)
    pad = xar_kt_indent(lvl)
    ns = xar_kt_mod_ns(mlow, kw)
    body = tail(tail(form))
    menv0 = xar_env_with_mod(xar_env_with_used(xar_kt_env_empty(stbl), xar_env_used(env)), mlow, {}, {})
    menv = xar_kt_env_seed_top_defs(body, menv0, stbl)
    bstr = xar_kt_render_top_loop(body, stbl, annotate, menv, docmap, doc_pfx, al_wrap((lvl + 1)), 0, None)
    return (pad + "object " + ns + " {\n" + bstr + pad + "}\n\n")

# Dispatch a top-level or module form to its Kotlin declaration renderer.
# local
def xar_kt_render_top_form(f, lvl: int, env, stbl, annotate, docmap, doc_pfx, idx) -> str:
    if (pairp(f) and symbolp(head(f))):
        hn = str(head(f))
        flen = xar_proper_list_len(f)
        pad = xar_kt_indent(lvl)
        if ((flen >= 3) and
            (((al_equal(hn, "defun") or
                        al_equal(hn, "defun-local") or
                        al_equal(hn, "def") or
                        al_equal(hn, "def-")) and
                    al_truthy(xar_fn_hdr_p(head(tail(f))))) or
                (al_equal(hn, "defmacro") and symbolp(head(tail(f)))))):
            ktag = ("local" if al_truthy(xar_str_eq2(hn, "defun-local", "def-")) else ("macro" if al_equal(hn, "defmacro") else "pub"))
            return xar_kt_render_defun_env(f, ktag, lvl, env, stbl)
        elif (al_truthy(xar_str_eq2(hn, "defstruct", "struct")) and
            (flen >= 2) and
            (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
            return xar_kt_render_struct_env(f, lvl, env, stbl)
        elif (al_equal(hn, "data") and
            (flen >= 2) and
            (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
            return xar_kt_render_data_env(f, lvl, env, stbl)
        elif (al_equal(hn, "type") and
            (flen >= 3) and
            (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
            return xar_kt_render_type_alias_env(f, lvl, env, stbl)
        elif al_truthy(xar_t21a_newtype_form_p(f)):
            return xar_t21a_render_kt_decl(f, lvl, env, stbl)
        elif (al_equal(hn, "defvar") and (flen >= 2) and symbolp(head(tail(f)))):
            vnm = xar_kt_sanitize_ident(str(head(tail(f))), xar_env_kw(env))
            vval = (xar_kt_render_expr(head(tail(tail(f))), env, stbl) if (flen >= 3) else "null")
            return (pad + "var " + vnm + " = " + vval + "\n\n")
        elif al_equal(hn, "export"):
            return (pad + "// export: " + xar_sanitize_comment(string_join(xar_export_names(tail(f), None), ", "), None) + "\n\n")
        elif al_equal(hn, "extern-c"):
            return xar_kt_indent_block(xar_render_extern_c(f, env, "kotlin"), pad)
        elif al_equal(hn, "export-c"):
            return xar_kt_indent_block(xar_render_export_c(f, env, "kotlin"), pad)
        elif al_equal(hn, "import"):
            return xar_kt_render_import(tail(f), lvl, stbl)
        elif (al_equal(hn, "module") and (flen >= 2) and symbolp(head(tail(f)))):
            cpfx = (("m:" + str(idx) + ":") if al_equal(doc_pfx, "t:") else "")
            return xar_kt_render_module_env(f, lvl, env, stbl, annotate, docmap, cpfx)
        elif al_truthy(xar_trait_form_p(f)):
            return xar_kt_render_trait_env(f, lvl, env, stbl)
        elif al_truthy(xar_impl_form_p(f)):
            return xar_kt_render_impl_env(f, lvl, env, stbl)
        else:
            return xar_kt_render_bare_top(f, lvl, idx, env, stbl)
    else:
        return xar_kt_render_bare_top(f, lvl, idx, env, stbl)

# Wrap a bare top-level or module-level expression in Kotlin (`init { ... }` inside an `object`, `private fun alInit<idx>()` at file top level).
# local
def xar_kt_render_bare_top(f, lvl: int, idx: int, env, stbl) -> str:
    pad = xar_kt_indent(lvl)
    hdr = ("init {\n" if (lvl > 0) else ("private fun alInit" + str(idx) + "() {\n"))
    return (pad + hdr + xar_kt_render_stmts([f], "void", al_wrap((lvl + 1)), env, stbl, None) + pad + "}\n\n")

# Indent each line of a docblock or annotation comment block by `pad` when rendering inside a Kotlin module object.
# local
def xar_kt_indent_block(s: str, pad: str) -> str:
    if (al_num_eq(al_len(s), 0) or al_num_eq(al_len(pad), 0)):
        return s
    else:
        return (pad + xar_indent_cont(
            (
                al_sub(s, 0, al_wrap((al_len(s) - 1)))
                if al_num_eq(al_at(s, al_wrap((al_len(s) - 1))), 10)
                else s
            ),
            pad
        ) + "\n")

# Walk top-level or module forms in order, applying imports and prepending docblocks and optional `--annotate` lines.
# local
def xar_kt_render_top_loop(forms, stbl, annotate, env, docmap, doc_pfx, lvl: int, idx: int, acc) -> str:
    if (forms is None):
        return bytes_concat(reverse(acc))
    else:
        f = head(forms)
        is_imp = (pairp(f) and (symbolp(head(f)) and al_equal(str(head(f)), "import")))
        env2 = (xar_kt_env_apply_import(env, f, stbl) if al_truthy(is_imp) else env)
        code = xar_kt_render_top_form(f, lvl, env, stbl, annotate, docmap, doc_pfx, idx)
        if (al_truthy(is_imp) and al_num_eq(al_len(code), 0)):
            return xar_kt_render_top_loop(tail(forms), stbl, annotate, env2, docmap, doc_pfx, lvl, al_wrap((idx + 1)), acc)
        else:
            pad = xar_kt_indent(lvl)
            ann = (xar_kt_indent_block(xar_annotate_line(f, "kotlin"), pad) if al_truthy(annotate) else "")
            doc = xar_kt_indent_block(xar_render_docblock_for(f, docmap, doc_pfx, idx, "kotlin"), pad)
            return xar_kt_render_top_loop(tail(forms), stbl, annotate, env2, docmap, doc_pfx, lvl, al_wrap((idx + 1)), cons(code, cons(doc, cons(ann, acc))))

# Insert `key -> val` into nested prescan table `stbl[tbl]`.
# local
def xar_kt_put_in(stbl, tbl: str, key: str, val):
    m0 = stbl.get(tbl)
    return map_put(stbl, tbl, map_put(({} if (m0 is None) else m0), key, val))

# Collect rendered Kotlin property names from a struct or ADT variant field list.
def xar_kt_collect_field_names(fields, kw, acc):
    if (not pairp(fields)):
        return reverse(acc)
    else:
        fsym, _ht, _ty = xar_split_typed_item(head(fields))
        fnm = (xar_kt_field_ident(str(fsym), kw) if symbolp(fsym) else ("v" + str(xar_proper_list_len(acc))))
        return xar_kt_collect_field_names(tail(fields), kw, cons(fnm, acc))

# Check whether a raw Alien type expression denotes a `String` type (including refined `(str ...)` and `'sym`).
# local
def xar_kt_alien_str_ty_p(ty) -> bool:
    if symbolp(ty):
        _b, nm = xar_strip_bang(string_downcase(str(ty)))
        return (
            al_equal(nm, "str") or
            (
                al_equal(nm, "string") or
                (al_equal(nm, "slice") or (al_equal(nm, "sym") or al_equal(nm, "symbol")))
            )
        )
    elif al_truthy(xar_t12_sym_lit_p(ty)):
        return True
    elif (pairp(ty) and symbolp(head(ty))):
        hn = string_downcase(str(head(ty)))
        if (al_equal(hn, "str") or
            al_equal(hn, "string") or
            al_equal(hn, "slice") or
            al_equal(hn, "sym") or
            al_equal(hn, "symbol")):
            return True
        elif (al_equal(hn, "?") and pairp(tail(ty))):
            return xar_kt_alien_str_ty_p(head(tail(ty)))
        elif al_equal(hn, "or"):
            return al_bool((not (xar_t12_sym_union_names(xar_flatten_or_args(tail(ty))) is None)))
        else:
            return None
    else:
        return None

# Register Kotlin `<struct>-<field>` accessors, string-field markers, and `<struct>-with-<field>` `.copy(...)` updaters in `stbl`.
# local
def xar_kt_prescan_struct_fields(mod_pfx, slow: str, fields, kw, stbl):
    if (not pairp(fields)):
        return stbl
    else:
        fsym, has_ty, ty = xar_split_typed_item(head(fields))
        flow = string_downcase(str(fsym))
        fnm = xar_kt_field_ident(str(fsym), kw)
        akey = ((slow + "-" + flow) if (mod_pfx is None) else (mod_pfx + "/" + slow + "-" + flow))
        ukey = ((slow + "-with-" + flow) if (mod_pfx is None) else (mod_pfx + "/" + slow + "-with-" + flow))
        s1 = xar_kt_put_in(stbl, "__kt_accs", akey, fnm)
        s2 = xar_kt_put_in(s1, "__kt_upds", ukey, fnm)
        s3 = (
            xar_kt_put_in(s2, "__kt_saccs", akey, True)
            if (al_truthy(has_ty) and al_truthy(xar_kt_alien_str_ty_p(ty)))
            else s2
        )
        return xar_kt_prescan_struct_fields(mod_pfx, slow, tail(fields), kw, s3)

# Register Kotlin ADT variant constructors `(vec mod owner variant-class is-zero is-data-object field-names owner-key)` in `stbl`.
# local
def xar_kt_prescan_data_variants(vs, mod_pfx, tname: str, okey: str, is_obj_ok: bool, kw, stbl):
    if (not pairp(vs)):
        return stbl
    else:
        v = head(vs)
        vraw = (str(head(v)) if pairp(v) else str(v))
        vlow = string_downcase(vraw)
        vkey = (vlow if (mod_pfx is None) else (mod_pfx + "/" + vlow))
        vcls = xar_kt_pascal_ident(vraw, kw)
        fields = (tail(v) if pairp(v) else None)
        is_zero = al_bool((fields is None))
        fnms = xar_kt_collect_field_names(fields, kw, None)
        s1 = xar_kt_put_in(stbl, "__kt_adts", vkey, [mod_pfx, tname, vcls, is_zero, (is_obj_ok if al_truthy(is_zero) else None), fnms, okey])
        return xar_kt_prescan_data_variants(tail(vs), mod_pfx, tname, okey, is_obj_ok, kw, s1)

# Register `-> bool` and `-> str` trait method signatures in `stbl` for Kotlin expression type tracking.
# local
def xar_kt_prescan_trait_methods(ms, mod_pfx, stbl):
    if (ms is None):
        return stbl
    else:
        mraw, _ps, has_ret, ret = xar_trait_method_parts(head(ms))
        mkey = (string_downcase(mraw) if (mod_pfx is None) else (mod_pfx + "/" + string_downcase(mraw)))
        is_b = (
            (xar_str_eq2(string_downcase(str(ret)), "bool", "boolean") if symbolp(ret) else None)
            if al_truthy(has_ret)
            else None
        )
        is_s = (xar_kt_alien_str_ty_p(ret) if al_truthy(has_ret) else None)
        s1 = (xar_kt_put_in(stbl, "__kt_bfns", mkey, True) if al_truthy(is_b) else stbl)
        s2 = (xar_kt_put_in(s1, "__kt_sfns", mkey, True) if al_truthy(is_s) else s1)
        return xar_kt_prescan_trait_methods(tail(ms), mod_pfx, s2)

# Prescan structs, ADTs, traits/impls, and `-> bool`/`-> str` functions across top-level and inline module forms.
# local
def xar_kt_prescan_extras(forms, mod_pfx, kw, stbl):
    if (forms is None):
        return stbl
    else:
        f = head(forms)
        rem = tail(forms)
        if (not (pairp(f) and symbolp(head(f)))):
            return xar_kt_prescan_extras(rem, mod_pfx, kw, stbl)
        else:
            hn = str(head(f))
            flen = xar_proper_list_len(f)
            if (al_equal(hn, "module") and (flen >= 2) and symbolp(head(tail(f)))):
                s1 = xar_kt_prescan_extras(tail(tail(f)), string_downcase(str(head(tail(f)))), kw, stbl)
                return xar_kt_prescan_extras(rem, mod_pfx, kw, s1)
            elif al_truthy(xar_impl_form_p(f)):
                s1 = xar_kt_prescan_extras(xar_impl_members(f), mod_pfx, kw, stbl)
                return xar_kt_prescan_extras(rem, mod_pfx, kw, s1)
            elif al_truthy(xar_trait_form_p(f)):
                s1 = xar_kt_prescan_trait_methods(xar_trait_methods(f), mod_pfx, stbl)
                return xar_kt_prescan_extras(rem, mod_pfx, kw, s1)
            elif ((flen >= 3) and
                (al_equal(hn, "def") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun-local")) and
                al_truthy(xar_fn_hdr_p(head(tail(f))))):
                _fsym, fraw, _tps = xar_split_fn_hdr(head(tail(f)))
                has_ret, raw_ret, _hc, _cs, _rq, _en, _dc, _bd = xar_split_defun_parts_ev(tail(tail(tail(f))), None)
                is_b = (
                    (xar_str_eq2(string_downcase(str(raw_ret)), "bool", "boolean") if symbolp(raw_ret) else None)
                    if al_truthy(has_ret)
                    else None
                )
                is_s = (xar_kt_alien_str_ty_p(raw_ret) if al_truthy(has_ret) else None)
                fkey = (string_downcase(fraw) if (mod_pfx is None) else (mod_pfx + "/" + string_downcase(fraw)))
                s1 = (xar_kt_put_in(stbl, "__kt_bfns", fkey, True) if al_truthy(is_b) else stbl)
                s2 = (xar_kt_put_in(s1, "__kt_sfns", fkey, True) if al_truthy(is_s) else s1)
                s3 = (map_put(s2, ("__t15_ret_" + fkey), raw_ret) if al_truthy(has_ret) else s2)
                return xar_kt_prescan_extras(rem, mod_pfx, kw, s3)
            elif (al_truthy(xar_str_eq2(hn, "struct", "defstruct")) and
                (flen >= 2) and
                (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
                _ssym, sraw, _tps = xar_split_type_hdr(head(tail(f)))
                slow = string_downcase(sraw)
                menv = xar_env_with_mod(xar_kt_env_empty(stbl), mod_pfx, {}, {})
                sname = xar_kt_lookup_pascal(sraw, menv, stbl, kw)
                fields = xar_struct_fields_ctx(f, stbl, {}, xar_env_to_mod_ctx(menv))
                mkey = (("make-" + slow) if (mod_pfx is None) else (mod_pfx + "/make-" + slow))
                pkey = ((slow + "-p") if (mod_pfx is None) else (mod_pfx + "/" + slow + "-p"))
                s1 = xar_kt_put_in(stbl, "__kt_ctors", mkey, [mod_pfx, sname])
                __th_1 = sname
                __th_2 = [mod_pfx, __th_1]
                __th_3 = xar_kt_put_in(s1, "__kt_preds", pkey, __th_2)
                __th_4 = xar_kt_prescan_struct_fields(mod_pfx, slow, fields, kw, __th_3)
                return xar_kt_prescan_extras(rem, mod_pfx, kw, __th_4)
            elif (al_equal(hn, "data") and
                (flen >= 3) and
                (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
                _tsym, traw, tparams = xar_split_type_hdr(head(tail(f)))
                tvars, tpset = xar_disambig_tparams(tparams, kw, True)
                menv = xar_env_with_mod(xar_kt_env_empty(stbl), mod_pfx, {}, {})
                tname = xar_kt_lookup_pascal(traw, menv, stbl, kw)
                tlow = string_downcase(traw)
                okey = (tlow if (mod_pfx is None) else (mod_pfx + "/" + tlow))
                vs = tail(tail(f))
                is_obj_ok = (al_bool((tvars is None)) or al_bool((not al_truthy(xar_kt_contra_ty_p(vs, tpset)))))
                s1 = xar_kt_prescan_data_variants(vs, mod_pfx, tname, okey, is_obj_ok, kw, stbl)
                return xar_kt_prescan_extras(rem, mod_pfx, kw, s1)
            else:
                return xar_kt_prescan_extras(rem, mod_pfx, kw, stbl)

# Emit the Kotlin header banner comment with function/struct/effect counts.
# local
def xar_kt_render_banner(stats) -> str:
    df = al_at(stats, 0)
    st = al_at(stats, 1)
    ef = al_at(stats, 2)
    eff = xar_format_effects(stats)
    eff_line = ("" if (eff is None) else ("// effects: " + eff + "\n"))
    return ("// Generated by alien-render --lang kotlin\n" + "// [Alien pure view (kotlin) | " + str(df) + " fns, " + str(st) + " structs | " + str(ef) + " effectful]\n" + eff_line + "\n")

# Full Kotlin rendering pipeline combining prescan, injective mangling, native struct/ADT lowering, and UTF-8 hygiene.
def xar_render_kotlin_program_full(forms0, annotate, cases, docs):
    r = (
        lambda forms, info:
            (
                lambda stats:
                    (
                        lambda kw:
                            (
                                lambda stbl0:
                                    (
                                        lambda stbl:
                                            (
                                                lambda env0:
                                                    (
                                                        lambda banner:
                                                            (
                                                                lambda body:
                                                                    (
                                                                        lambda out:
                                                                            [out, al_at(stats, 0), al_at(stats, 1), al_at(stats, 2), xar_count_lines(out)]
                                                                    )(xar_go_fix_utf8((banner + xar_t21_kotlin_prelude(body) + body)))
                                                            )(xar_kt_render_top_loop(forms, stbl, annotate, env0, docs, "t:", 0, 0, None))
                                                    )(xar_kt_render_banner(stats))
                                            )(xar_kt_env_seed_top_defs(forms, xar_kt_env_empty(stbl), stbl))
                                    )(xar_kt_prescan_extras(forms, None, kw, stbl0))
                            )(xar_t11_stbl(xar_fix_pascal_collisions(map_put(al_at(stats, 7), "__kw_kotlin", kw)), info, "kotlin"))
                    )(xar_kt_build_mangle(forms, al_at(stats, 7)))
            )(xar_prescan_with_cases(forms, cases))
    )(*(xar_t11_prepare(forms0, "kotlin")))
    return (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3), al_at(r, 4))

