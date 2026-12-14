# [Alien pure view (python) | 70 fns, 0 structs | 0 effectful]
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
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Emit a rendered Go expression as a `return` statement in return mode or a bare call / `_ =` statement in void mode.
def xar_go_emit_ret_str(s, mode, lvl, _multi_ret):
    pad = xar_go_indent(lvl)
    s2 = xar_indent_cont(s, pad)
    if al_equal(mode, "void"):
        if al_truthy(xar_go_call_stmt_p(s)):
            return (pad + s2 + "\n")
        else:
            return (pad + "_ = " + s2 + "\n")
    else:
        return (pad + "return " + s2 + "\n")

# Emit a fallback return statement for empty return-mode blocks, or empty text in void mode.
def xar_go_emit_pass(mode, lvl, multi_ret):
    return xar_go_emit_nil_fallback(mode, lvl, multi_ret)

# Format a single Go local binding as `_ =`, typed `var`, or short `:=` declaration with optional `// !unique` marker.
def xar_go_emit_let_line(nm, rstr, ty_s, is_u, pad):
    r2 = xar_indent_cont(rstr, pad)
    ucmt = (" // !unique" if al_truthy(is_u) else "")
    if al_equal(nm, "_"):
        return (pad + "_ = " + r2 + ucmt + "\n")
    elif (not (ty_s is None)):
        return (pad + "var " + nm + " " + ty_s + " = " + r2 + ucmt + "\n")
    else:
        return (pad + nm + " := " + r2 + ucmt + "\n")

# Evaluate parallel `let`/`par-let` RHS expressions in the outer scope before allocating fresh Go names for the LHS bindings.
def xar_go_let_prep_loop(bnds, outer_env, env, stbl, acc):
    if (bnds is None):
        return (reverse(acc), env, stbl)
    else:
        b = head(bnds)
        lhs = (head(b) if pairp(b) else b)
        rhs = (head(tail(b)) if (pairp(b) and pairp(tail(b))) else None)
        rstr = xar_go_render_expr(rhs, outer_env, stbl)
        sym_2, has_ty, ty = xar_split_let_lhs(lhs)
        nm, env2 = xar_go_env_alloc_wild(sym_2, env)
        ty_s = (xar_go_render_type(ty, xar_env_kw(env), outer_env, stbl) if al_truthy(has_ty) else None)
        ity = (
            al_or(
                xar_t18_go_let_type(sym_2, rhs, outer_env, stbl),
                lambda: xar_t15_go_let_inferred_ty(rhs, outer_env, stbl)
            )
            if (ty_s is None)
            else ty_s
        )
        stbl2 = (
            map_put(stbl, ("__go_ltype_" + nm), ity)
            if ((not (stbl is None)) and
                stringp(ity) and
                (not al_equal(nm, "_")) and
                (not al_equal(ity, "any")))
            else stbl
        )
        is_u = (xar_ty_is_unique_p(ty) if al_truthy(has_ty) else None)
        return xar_go_let_prep_loop(tail(bnds), outer_env, env2, stbl2, cons([nm, rstr, ty_s, is_u], acc))

# Emit prepared `let`/`par-let` variable declarations at the requested Go indentation level.
def xar_go_emit_let_bnds(pbnds, lvl, acc):
    if (pbnds is None):
        return bytes_concat(reverse(acc))
    else:
        b = head(pbnds)
        line = xar_go_emit_let_line(al_at(b, 0), al_at(b, 1), al_at(b, 2), al_at(b, 3), xar_go_indent(lvl))
        return xar_go_emit_let_bnds(tail(pbnds), lvl, cons(line, acc))

# Emit sequential `let*` bindings in Go, extending the lexical scope after each binding so later RHS forms see earlier names.
def xar_go_letstar_emit_loop(bnds, lvl, env, stbl, acc):
    if (bnds is None):
        return (env, stbl, bytes_concat(reverse(acc)))
    else:
        b = head(bnds)
        lhs = (head(b) if pairp(b) else b)
        rhs = (head(tail(b)) if (pairp(b) and pairp(tail(b))) else None)
        rstr = xar_go_render_expr(rhs, env, stbl)
        sym_2, has_ty, ty = xar_split_let_lhs(lhs)
        ty_s = (xar_go_render_type(ty, xar_env_kw(env), env, stbl) if al_truthy(has_ty) else None)
        is_u = (xar_ty_is_unique_p(ty) if al_truthy(has_ty) else None)
        nm, env2 = xar_go_env_alloc_wild(sym_2, env)
        ity = (xar_t15_go_let_inferred_ty(rhs, env, stbl) if (ty_s is None) else ty_s)
        stbl2 = (
            map_put(stbl, ("__go_ltype_" + nm), ity)
            if ((not (stbl is None)) and
                stringp(ity) and
                (not al_equal(nm, "_")) and
                (not al_equal(ity, "any")))
            else stbl
        )
        line = xar_go_emit_let_line(nm, rstr, ty_s, is_u, xar_go_indent(lvl))
        return xar_go_letstar_emit_loop(tail(bnds), lvl, env2, stbl2, cons(line, acc))

# Check whether raw symbol `sym` appears anywhere inside AST `x` so unused Go `bind` variables can emit `_`.
# local
def xar_go_sym_in_body_p(sym_2, x) -> bool:
    if symbolp(x):
        return al_eq(x, sym_2)
    elif pairp(x):
        return al_or(xar_go_sym_in_body_p(sym_2, head(x)), lambda: xar_go_sym_in_body_p(sym_2, tail(x)))
    else:
        return None

# Allocate Go target variable names for `mv-let`/`bind` and track whether at least one non-blank variable requires `:=`.
def xar_go_mvlet_bind_loop(vars, body, env, acc, has_nonwild):
    if (vars is None):
        return (reverse(acc), env, has_nonwild)
    else:
        sym_2, _ht, _ty = xar_split_let_lhs(head(vars))
        use_sym = (
            sym("_")
            if (symbolp(sym_2) and
                (not al_equal(str(sym_2), "_")) and
                (not al_truthy(xar_go_sym_in_body_p(sym_2, body))))
            else sym_2
        )
        nm, env2 = xar_go_env_alloc_wild(use_sym, env)
        return xar_go_mvlet_bind_loop(tail(vars), body, env2, cons(nm, acc), (has_nonwild if al_truthy(has_nonwild) else al_bool((not al_equal(nm, "_")))))

# Emit a Go multi-value destructuring assignment for `mv-let`/`bind`, unpacking direct `(values ...)` producers cleanly.
def xar_go_emit_mvlet(vars, prod, body, lvl, env, stbl):
    pad = xar_go_indent(lvl)
    if ((vars is None) or (not al_truthy(xar_proper_list_p(vars)))):
        return (env, xar_go_emit_ret_str(xar_go_render_expr(prod, env, stbl), "void", lvl, None))
    else:
        nms, env2, has_nw = xar_go_mvlet_bind_loop(vars, body, env, None, None)
        op = (" := " if al_truthy(has_nw) else " = ")
        rhs = (
            string_join(xar_go_render_expr_list(tail(prod), env, stbl, None), ", ")
            if (pairp(prod) and
                symbolp(head(prod)) and
                al_eq(head(prod), sym("values")) and
                al_num_eq(xar_proper_list_len(tail(prod)), xar_proper_list_len(nms)))
            else xar_go_render_expr(prod, env, stbl)
        )
        return (env2, (pad + string_join(nms, ", ") + op + rhs + "\n"))

# Tail-recursively render arbitrarily deep nested Go `if`/`cond` statements in O(1) stack and O(N) time.
# local
def xar_go_ifcond_loop(work, mode, stbl, multi_ret, acc) -> str:
    if (work is None):
        return bytes_concat(reverse(acc))
    else:
        fr = head(work)
        rem = tail(work)
        tag = al_at(fr, 0)
        if al_eq(tag, sym("raw")):
            return xar_go_ifcond_loop(rem, mode, stbl, multi_ret, cons(al_at(fr, 1), acc))
        elif al_eq(tag, sym("stmts")):
            return xar_go_ifcond_loop(rem, mode, stbl, multi_ret, cons(
                xar_go_render_stmts(al_at(fr, 1), mode, al_at(fr, 2), al_at(fr, 3), stbl, multi_ret, None),
                acc
            ))
        elif al_eq(tag, sym("stmt")):
            e = al_at(fr, 1)
            lvl = al_at(fr, 2)
            env = al_at(fr, 3)
            ip = xar_if_parts(e)
            if (not (ip is None)):
                return xar_go_ifcond_loop(cons([sym("if-chain"), al_at(ip, 0), al_at(ip, 1), al_at(ip, 2), lvl, True, env], rem), mode, stbl, multi_ret, acc)
            elif (pairp(e) and symbolp(head(e)) and al_eq(head(e), sym("cond"))):
                return xar_go_ifcond_loop(cons([sym("cond-chain"), tail(e), lvl, True, env], rem), mode, stbl, multi_ret, acc)
            else:
                return xar_go_ifcond_loop(rem, mode, stbl, multi_ret, cons(xar_go_render_stmts([e], mode, lvl, env, stbl, multi_ret, None), acc))
        elif al_eq(tag, sym("if-chain")):
            tst = al_at(fr, 1)
            thn = al_at(fr, 2)
            els = al_at(fr, 3)
            lvl = al_at(fr, 4)
            is_first = al_at(fr, 5)
            env = al_at(fr, 6)
            pad = xar_go_indent(lvl)
            cstr = xar_indent_cont(xar_go_render_cond(tst, env, stbl), pad)
            hdr = (pad + ("if " if al_truthy(is_first) else "} else if ") + cstr + " {\n")
            eip = xar_if_parts(els)
            after = (cons([sym("if-chain"), al_at(eip, 0), al_at(eip, 1), al_at(eip, 2), lvl, None, env], rem) if (not (eip is None)) else (cons([sym("raw"), (pad + "}\n")], rem) if ((els is None) and al_equal(mode, "void")) else (cons(
                [
                    sym("raw"),
                    (pad + "} else {\n" + xar_go_emit_nil_fallback(mode, al_wrap((lvl + 1)), multi_ret) + pad + "}\n")
                ],
                rem
            ) if ((els is None) and al_equal(mode, "ret-typed")) else cons(
                [sym("raw"), (pad + "} else {\n")],
                cons([sym("stmt"), els, al_wrap((lvl + 1)), env], cons([sym("raw"), (pad + "}\n")], rem))
            ))))
            return xar_go_ifcond_loop(cons([sym("stmt"), thn, al_wrap((lvl + 1)), env], after), mode, stbl, multi_ret, cons(hdr, acc))
        else:
            clauses = al_at(fr, 1)
            lvl = al_at(fr, 2)
            is_first = al_at(fr, 3)
            env = al_at(fr, 4)
            if (not pairp(clauses)):
                tail_2 = ((
                    lambda pad:
                        (
                            xar_go_emit_nil_fallback(mode, lvl, multi_ret)
                            if al_truthy(is_first)
                            else (pad + "} else {\n" + xar_go_emit_nil_fallback(mode, al_wrap((lvl + 1)), multi_ret) + pad + "}\n")
                        )
                )(xar_go_indent(lvl)) if (not al_equal(mode, "void")) else ("" if al_truthy(is_first) else (xar_go_indent(lvl) + "}\n")))
                return xar_go_ifcond_loop(rem, mode, stbl, multi_ret, (acc if al_num_eq(al_len(tail_2), 0) else cons(tail_2, acc)))
            else:
                cl = head(clauses)
                crem = tail(clauses)
                if (not pairp(cl)):
                    return xar_go_ifcond_loop(cons([sym("cond-chain"), crem, lvl, is_first, env], rem), mode, stbl, multi_ret, acc)
                else:
                    tst = head(cl)
                    no_body = al_bool((tail(cl) is None))
                    body = ([tst] if al_truthy(no_body) else tail(cl))
                    is_else = (
                        (al_eq(tst, True) and al_bool((xar_env_rmap(env).get("t") is None))) or
                        (pairp(tst) and (al_eq(head(tst), sym("quote")) and al_eq(head(tail(tst)), True)))
                    )
                    pad = xar_go_indent(lvl)
                    bfr = (
                        [
                            sym("stmt"),
                            head(body),
                            (lvl if (al_truthy(is_else) and al_truthy(is_first)) else al_wrap((lvl + 1))),
                            env
                        ]
                        if (pairp(body) and (tail(body) is None))
                        else [
                            sym("stmts"),
                            body,
                            (lvl if (al_truthy(is_else) and al_truthy(is_first)) else al_wrap((lvl + 1))),
                            env
                        ]
                    )
                    if al_truthy(is_else):
                        if al_truthy(is_first):
                            return xar_go_ifcond_loop(cons(bfr, rem), mode, stbl, multi_ret, acc)
                        else:
                            return xar_go_ifcond_loop(cons(bfr, cons([sym("raw"), (pad + "}\n")], rem)), mode, stbl, multi_ret, cons((pad + "} else {\n"), acc))
                    elif al_truthy(no_body):
                        cv, env2 = xar_go_env_alloc(sym("__xar_cond"), env)
                        tstr = xar_indent_cont(xar_go_render_expr(tst, env, stbl), pad)
                        hdr = (pad + ("if " if al_truthy(is_first) else "} else if ") + cv + " := " + tstr + "; alTruthy(" + cv + ") {\n")
                        bstr = xar_go_emit_ret_str(cv, mode, al_wrap((lvl + 1)), multi_ret)
                        return xar_go_ifcond_loop(cons([sym("cond-chain"), crem, lvl, None, env2], rem), mode, stbl, multi_ret, cons(bstr, cons(hdr, acc)))
                    else:
                        cstr = xar_indent_cont(xar_go_render_cond(tst, env, stbl), pad)
                        hdr = (pad + ("if " if al_truthy(is_first) else "} else if ") + cstr + " {\n")
                        return xar_go_ifcond_loop(cons(bfr, cons([sym("cond-chain"), crem, lvl, None, env], rem)), mode, stbl, multi_ret, cons(hdr, acc))

# Render nested `(if ...)` trees as flat Go `if` / `else if` / `else` chains, omitting empty `else` blocks in void mode.
def xar_go_render_if_chain(tst, thn, els, mode, lvl, env, stbl, is_first, multi_ret, acc):
    return xar_go_ifcond_loop([[sym("if-chain"), tst, thn, els, lvl, is_first, env]], mode, stbl, multi_ret, acc)

# Render `(cond ...)` clauses as Go `if` / `else if` / `else` statements, preserving single-eval test-only clauses.
def xar_go_render_cond_chain(clauses, mode, lvl, env, stbl, is_first, multi_ret, acc):
    return xar_go_ifcond_loop([[sym("cond-chain"), clauses, lvl, is_first, env]], mode, stbl, multi_ret, acc)

# Render a list of `(case ...)` datum keys as comma-separated Go `case` literal expressions.
def xar_go_switch_keys_list(ks, acc):
    if (not pairp(ks)):
        return string_join(reverse(acc), ", ")
    else:
        return xar_go_switch_keys_list(tail(ks), cons(xar_go_render_quote(head(ks)), acc))

# Emit Go `switch` `case`/`default` arms, dropping unreachable clauses after the first `t`/`else` default and filling missing returns.
def xar_go_render_switch_clauses(clauses, mode, lvl, env, stbl, has_def, multi_ret, acc):
    if (not pairp(clauses)):
        acc2 = (
            cons(
                (xar_go_indent(lvl) + "default:\n" + xar_go_emit_nil_fallback(mode, al_wrap((lvl + 1)), multi_ret)),
                acc
            )
            if ((not al_truthy(has_def)) and (not al_equal(mode, "void")))
            else acc
        )
        return bytes_concat(reverse(acc2))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_go_render_switch_clauses(rem, mode, lvl, env, stbl, has_def, multi_ret, acc)
        else:
            kpat = head(cl)
            body = ([None] if (tail(cl) is None) else tail(cl))
            is_else = xar_case_default_p(kpat)
            pad = xar_go_indent(lvl)
            keys = (None if al_truthy(is_else) else xar_case_keys(kpat))
            if ((not al_truthy(is_else)) and (keys is None)):
                return xar_go_render_switch_clauses(rem, mode, lvl, env, stbl, has_def, multi_ret, acc)
            elif (al_truthy(is_else) and al_truthy(has_def)):
                return xar_go_render_switch_clauses(None, mode, lvl, env, stbl, has_def, multi_ret, acc)
            else:
                lbl = (
                    (pad + "default:\n")
                    if al_truthy(is_else)
                    else (pad + "case " + xar_go_switch_keys_list(keys, None) + ":\n")
                )
                bstr = xar_go_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, multi_ret, None)
                return xar_go_render_switch_clauses((None if al_truthy(is_else) else rem), mode, lvl, env, stbl, (has_def if al_truthy(has_def) else is_else), multi_ret, cons(bstr, cons(lbl, acc)))

# Render `(case ...)` as a Go `switch`, binding the key to a local variable first so composite literals cannot collide with `{`.
def xar_go_render_case_stmt(key, clauses, mode, lvl, env, stbl, multi_ret):
    pad = xar_go_indent(lvl)
    kstr = xar_indent_cont(xar_go_render_expr(key, env, stbl), pad)
    kv, env2 = xar_go_env_alloc(sym("__xar_case_k"), env)
    return (pad + kv + " := " + kstr + "\n" + pad + "switch " + kv + " {\n" + xar_go_render_switch_clauses(clauses, mode, lvl, env2, stbl, None, multi_ret, None) + pad + "}\n")

# Render `(match ...)` in Go by binding the scrutinee once (widening direct ADT constructor
# literals to `any` so Go type assertions stay valid), propagating any known local struct type,
# and emitting the clause `if`/`else if` chain.
def xar_go_render_match_stmt(scrut, clauses, mode, lvl, env, stbl, multi_ret):
    pad = xar_go_indent(lvl)
    sstr = xar_indent_cont(xar_go_render_expr(scrut, env, stbl), pad)
    is_adt = xar_match_adt_in_p(clauses, env, stbl)
    is_adt_lit = al_or(
        (
            (xar_adt_ctor_head_p(str(head(scrut)), env, stbl) if symbolp(head(scrut)) else None)
            if pairp(scrut)
            else None
        ),
        lambda: (
            (
                xar_adt_zero_field_in_p(scrut, env, stbl)
                if (xar_env_rmap(env).get(str(scrut)) is None)
                else None
            )
            if symbolp(scrut)
            else None
        )
    )
    mv, env2 = xar_go_env_alloc(sym("__xar_m"), env)
    slt = (stbl.get(("__go_ltype_" + sstr)) if (symbolp(scrut) and (not (stbl is None))) else None)
    stbl2 = (map_put(stbl, ("__go_ltype_" + mv), slt) if stringp(slt) else stbl)
    mstr = xar_go_render_match_clauses(mv, clauses, mode, lvl, env2, stbl2, True, is_adt, multi_ret, None)
    bind_s = ((pad + "_ = " + sstr + "\n") if (not al_truthy(xar_str_contains_p(mstr, mv))) else ((pad + "var " + mv + " any = " + sstr + "\n") if al_truthy(is_adt_lit) else (pad + mv + " := " + sstr + "\n")))
    return (bind_s + mstr)

# Render `(recv-match ...)` in Go using `alRecv()` or `alRecvTimeout(...)` with timeout and message-matching branches.
def xar_go_render_recv_match_stmt(clauses, mode, lvl, env, stbl, multi_ret):
    pcls, has_after, to_e, abody = xar_split_recv_clauses(clauses, None)
    pad = xar_go_indent(lvl)
    is_adt = xar_match_adt_in_p(pcls, env, stbl)
    if (not al_truthy(has_after)):
        mv, env2 = xar_go_env_alloc(sym("__xar_msg"), env)
        return (pad + mv + " := alRecv() // recv-match\n" + (
            xar_go_emit_pass(mode, lvl, multi_ret)
            if (pcls is None)
            else xar_go_render_match_clauses(mv, pcls, mode, lvl, env2, stbl, True, is_adt, multi_ret, None)
        ))
    else:
        msgv, env1 = xar_go_env_alloc(sym("__xar_msg"), env)
        mv, env2 = xar_go_env_alloc(sym("__xar_m"), env1)
        tstr = xar_go_render_expr(to_e, env, stbl)
        pad1 = xar_go_indent(al_wrap((lvl + 1)))
        astr = xar_go_render_stmts(abody, mode, al_wrap((lvl + 1)), env1, stbl, multi_ret, None)
        mstr = (
            xar_go_emit_pass(mode, al_wrap((lvl + 1)), multi_ret)
            if (pcls is None)
            else xar_go_render_match_clauses(
                mv,
                pcls,
                mode,
                al_wrap((lvl + 1)),
                env2,
                stbl,
                True,
                is_adt,
                multi_ret,
                None
            )
        )
        return (pad + msgv + " := alRecvTimeout(" + tstr + ") // recv-match\n" + pad + "if " + msgv + " == nil {\n" + astr + pad + "} else {\n" + ("" if (pcls is None) else (pad1 + mv + " := alAt(" + msgv + ", 1)\n")) + mstr + pad + "}\n")

# Render a sequence of Alien body forms into Go statements in either `ret` or `void` mode, wrapping
# non-tail binding blocks in `{ ... }` so sequential `let`/`let*` bindings never redeclare Go locals.
def xar_go_render_stmts(stmts, mode, lvl, env, stbl, multi_ret, acc):
    if (not pairp(stmts)):
        return bytes_concat(reverse(cons(xar_go_emit_pass(mode, lvl, multi_ret), acc)))
    else:
        cur = head(stmts)
        rem = tail(stmts)
        if pairp(rem):
            s1 = (
                (
                    lambda pad:
                        (pad + "{\n" + xar_go_render_stmts([cur], "void", al_wrap((lvl + 1)), env, stbl, None, None) + pad + "}\n")
                )(xar_go_indent(lvl))
                if al_truthy(xar_stmt_needs_block_p(cur, True))
                else xar_go_render_stmts([cur], "void", lvl, env, stbl, None, None)
            )
            return xar_go_render_stmts(rem, mode, lvl, env, stbl, multi_ret, cons(s1, acc))
        elif (pairp(cur) and symbolp(head(cur))):
            hn = str(head(cur))
            args = tail(cur)
            if al_equal(hn, "progn"):
                if (args is None):
                    return bytes_concat(reverse(cons(xar_go_emit_pass(mode, lvl, multi_ret), acc)))
                else:
                    return xar_go_render_stmts(args, mode, lvl, env, stbl, multi_ret, acc)
            elif al_equal(hn, "with-arena"):
                pad = xar_go_indent(lvl)
                cbody = ([None] if (args is None) else args)
                return bytes_concat(
                    reverse(
                        cons(
                            (pad + "// with-arena\n" + xar_go_render_stmts(cbody, mode, lvl, env, stbl, multi_ret, None)),
                            acc
                        )
                    )
                )
            elif (al_truthy(xar_str_eq2(hn, "let", "par-let")) and pairp(args)):
                bnds = head(args)
                body = ([None] if (tail(args) is None) else tail(args))
                is_par = al_equal(hn, "par-let")
                pad = xar_go_indent(lvl)
                if (not al_truthy(xar_proper_list_p(bnds))):
                    return xar_go_render_stmts(body, mode, lvl, env, stbl, multi_ret, acc)
                else:
                    pbnds, env2, stbl2 = xar_go_let_prep_loop(bnds, env, env, stbl, None)
                    cmt = ((pad + "// par-let\n") if al_truthy(is_par) else "")
                    bstr = (cmt + xar_go_emit_let_bnds(pbnds, lvl, None))
                    return xar_go_render_stmts(body, mode, lvl, env2, stbl2, multi_ret, cons(bstr, acc))
            elif (al_equal(hn, "let*") and pairp(args)):
                bnds = head(args)
                body = ([None] if (tail(args) is None) else tail(args))
                if (not al_truthy(xar_proper_list_p(bnds))):
                    return xar_go_render_stmts(body, mode, lvl, env, stbl, multi_ret, acc)
                else:
                    env2, stbl2, bstr = xar_go_letstar_emit_loop(bnds, lvl, env, stbl, None)
                    return xar_go_render_stmts(body, mode, lvl, env2, stbl2, multi_ret, cons(bstr, acc))
            elif (al_truthy(xar_str_eq2(hn, "mv-let", "bind")) and pairp(args) and pairp(tail(args))):
                vars = head(args)
                prod = head(tail(args))
                body = ([None] if (tail(tail(args)) is None) else tail(tail(args)))
                env2, bstr = xar_go_emit_mvlet(vars, prod, body, lvl, env, stbl)
                return xar_go_render_stmts(body, mode, lvl, env2, stbl, multi_ret, cons(bstr, acc))
            elif al_equal(hn, "if"):
                n = xar_proper_list_len(args)
                if (n < 2):
                    return bytes_concat(reverse(cons(xar_go_emit_pass(mode, lvl, multi_ret), acc)))
                else:
                    tst = head(args)
                    thn = head(tail(args))
                    els = (head(tail(tail(args))) if (n >= 3) else None)
                    s = xar_go_render_if_chain(tst, thn, els, mode, lvl, env, stbl, True, multi_ret, None)
                    return bytes_concat(reverse(cons(s, acc)))
            elif al_equal(hn, "cond"):
                return bytes_concat(reverse(cons(xar_go_render_cond_chain(args, mode, lvl, env, stbl, True, multi_ret, None), acc)))
            elif al_equal(hn, "->>"):
                return xar_go_render_stmts([xar_desugar_thread(args, env)], mode, lvl, env, stbl, multi_ret, acc)
            elif (al_equal(hn, "case") and pairp(args)):
                return bytes_concat(reverse(cons(xar_go_render_case_stmt(head(args), tail(args), mode, lvl, env, stbl, multi_ret), acc)))
            elif (al_equal(hn, "match") and pairp(args)):
                return bytes_concat(reverse(cons(xar_go_render_match_stmt(head(args), tail(args), mode, lvl, env, stbl, multi_ret), acc)))
            elif (al_equal(hn, "recv-match") and pairp(args)):
                return bytes_concat(reverse(cons(xar_go_render_recv_match_stmt(args, mode, lvl, env, stbl, multi_ret), acc)))
            elif al_equal(hn, "error"):
                pad = xar_go_indent(lvl)
                vals = xar_go_render_expr_list(args, env, stbl, None)
                arg_s = al_list_head_or(vals, "\"error\"")
                return bytes_concat(reverse(cons((pad + "panic(" + arg_s + ")\n"), acc)))
            elif (al_equal(hn, "setq") and al_num_eq(xar_proper_list_len(args), 2) and symbolp(head(args))):
                pad = xar_go_indent(lvl)
                vnm = xar_go_env_lookup(str(head(args)), env, stbl)
                val = xar_indent_cont(xar_go_render_expr(head(tail(args)), env, stbl), pad)
                asgn = (pad + vnm + " = " + val + "\n")
                tail_2 = ("" if al_equal(mode, "void") else (pad + "return " + vnm + "\n"))
                return bytes_concat(reverse(cons((asgn + tail_2), acc)))
            elif (al_equal(hn, "while") and pairp(args)):
                pad = xar_go_indent(lvl)
                cstr = xar_indent_cont(xar_go_render_cond(head(args), env, stbl), pad)
                bstr = xar_go_render_stmts(tail(args), "void", al_wrap((lvl + 1)), env, stbl, None, None)
                loop_s = (pad + "for " + cstr + " {\n" + bstr + pad + "}\n")
                tail_2 = ("" if al_equal(mode, "void") else xar_go_emit_ret_str("nil", mode, lvl, multi_ret))
                return bytes_concat(reverse(cons((loop_s + tail_2), acc)))
            elif al_equal(hn, "catch-return"):
                pad = xar_go_indent(lvl)
                cbody = ([None] if (args is None) else args)
                stbl_any = (None if (stbl is None) else map_put(stbl, "__go_cur_ret_ty", None))
                bstr = xar_go_render_stmts(cbody, "ret", al_wrap((lvl + 1)), env, stbl_any, None, None)
                call = ("alCatchReturn(func() any {\n" + bstr + pad + "})")
                return bytes_concat(reverse(cons(xar_go_emit_ret_str(call, mode, lvl, multi_ret), acc)))
            elif al_equal(hn, "return-val"):
                pad = xar_go_indent(lvl)
                vstr = ("nil" if (args is None) else xar_indent_cont(xar_go_render_expr(head(args), env, stbl), pad))
                return bytes_concat(reverse(cons((pad + "alReturnVal(" + vstr + ")\n"), acc)))
            elif al_equal(hn, "values"):
                vals = xar_go_render_expr_list(args, env, stbl, None)
                n = xar_proper_list_len(vals)
                pad = xar_go_indent(lvl)
                if al_equal(mode, "void"):
                    return bytes_concat(reverse(cons((pad + "_ = alValues(" + xar_indent_cont(string_join(vals, ", "), pad) + ")\n"), acc)))
                elif al_num_eq(n, 0):
                    return bytes_concat(reverse(cons((pad + "return nil\n"), acc)))
                elif al_num_eq(n, 1):
                    return bytes_concat(reverse(cons((pad + "return " + xar_indent_cont(head(vals), pad) + "\n"), acc)))
                elif al_truthy(multi_ret):
                    return bytes_concat(reverse(cons((pad + "return " + xar_indent_cont(string_join(vals, ", "), pad) + "\n"), acc)))
                else:
                    return bytes_concat(reverse(cons((pad + "return alValues(" + xar_indent_cont(string_join(vals, ", "), pad) + ")\n"), acc)))
            else:
                estr = (
                    xar_go_render_expr(cur, env, stbl)
                    if al_equal(mode, "void")
                    else xar_go_render_ret_expr(cur, env, stbl)
                )
                return bytes_concat(reverse(cons(xar_go_emit_ret_str(estr, mode, lvl, multi_ret), acc)))
        else:
            estr = (
                xar_go_render_expr(cur, env, stbl)
                if al_equal(mode, "void")
                else xar_go_render_ret_expr(cur, env, stbl)
            )
            return bytes_concat(reverse(cons(xar_go_emit_ret_str(estr, mode, lvl, multi_ret), acc)))

xar_cge_m_twin(
    def_(
        xar_l_bind_params_loop,
        ps(is_macro, env, stbl, acc_n, acc_t, acc_p, acc_u),
        (
            lambda kw:
                ((reverse(acc_n), reverse(acc_t), None, reverse(acc_p), reverse(acc_u), env) if (ps is None) else ((
                    (
                        lambda sym_2, has_ty, ty, has_pred, pred:
                            (
                                lambda nm, env2:
                                    (
                                        lambda tys, nacc_p:
                                            (reverse(cons(nm, acc_n)), reverse(cons(tys, acc_t)), True, reverse(nacc_p), reverse(acc_u), env2)
                                    )((
                                            xar_l_render_type(xar_rest_elem_ty(ty, env, stbl), kw, env, stbl)
                                            if al_truthy(has_ty)
                                            else xar_l_pick("any", "AlVal")
                                        ), (cons(pred, acc_p) if al_truthy(has_pred) else acc_p))
                            )(*(xar_l_env_alloc_wild(sym_2, env)))
                    )(*(xar_split_typed_param(head(tail(ps)))))
                    if pairp(tail(ps))
                    else (reverse(acc_n), reverse(acc_t), None, reverse(acc_p), reverse(acc_u), env)
                ) if (pairp(ps) and symbolp(head(ps)) and al_equal(string_downcase(str(head(ps))), "&rest")) else ((
                    lambda sym_2, has_ty, ty, has_pred, pred:
                        (
                            lambda nm, env2:
                                (
                                    lambda tys:
                                        (
                                            lambda nacc_p:
                                                (
                                                    lambda nacc_u:
                                                        xar_l_bind_params_loop(
                                                            tail(ps),
                                                            is_macro,
                                                            env2,
                                                            stbl,
                                                            cons(nm, acc_n),
                                                            cons(tys, acc_t),
                                                            nacc_p,
                                                            nacc_u
                                                        )
                                                )((
                                                        cons((nm + ": " + str(ty)), acc_u)
                                                        if (al_truthy(has_ty) and al_truthy(xar_ty_is_unique_p(ty)))
                                                        else acc_u
                                                    ))
                                        )((cons(pred, acc_p) if al_truthy(has_pred) else acc_p))
                                )((
                                        (xar_l_pick(xar_l_render_type, xar_l_render_param_type))(
                                            xar_l_pick(xar_t21_bor_erase(ty), ty),
                                            kw,
                                            env,
                                            stbl
                                        )
                                        if al_truthy(has_ty)
                                        else xar_l_pick("any", "auto")
                                    ))
                        )(*(xar_l_env_alloc_wild(sym_2, env)))
                )(*(xar_split_typed_param(head(ps)))) if pairp(ps) else ((
                    lambda nm, env2:
                        (reverse(cons(nm, acc_n)), reverse(cons(xar_l_pick("any", "auto"), acc_t)), is_macro, reverse(acc_p), reverse(acc_u), env2)
                )(*(xar_l_env_alloc_wild(ps, env))) if symbolp(ps) else (reverse(acc_n), reverse(acc_t), None, reverse(acc_p), reverse(acc_u), env)))))
        )(xar_env_kw(env))
    )
)

xar_cge_m_twin(
    def_(
        xar_l_bind_params,
        params(is_macro, env0, stbl),
        (
            lambda top_used:
                (
                    lambda param_env0:
                        (
                            lambda pnames, ptypes, has_rest, preqs, uniq_ps, env1_raw:
                                (
                                    lambda env1:
                                        (pnames, ptypes, has_rest, preqs, uniq_ps, env1)
                                )(xar_env_with_used(env1_raw, xar_merge_used_loop(map_keys(xar_env_used(env1_raw)), top_used)))
                        )(*(xar_l_bind_params_loop(params, is_macro, param_env0, stbl, None, None, None, None)))
                )(xar_env_with_used(env0, {}))
        )(xar_env_used(env0))
    )
)

# Record rendered Go parameter types in the function-local symbol table so `match` can recognize
# concrete 1-variant struct scrutinees.
def xar_go_record_param_types(pnames, ptypes, stbl):
    if ((pnames is None) or (ptypes is None)):
        return stbl
    else:
        nm = head(pnames)
        ty = head(ptypes)
        return xar_go_record_param_types(tail(pnames), tail(ptypes), (
            map_put(stbl, ("__go_ltype_" + nm), ty)
            if (stringp(ty) and (not al_equal(ty, "any")))
            else stbl
        ))

# Format bound parameter names and Go types into a parameter list, emitting `...T` for variadic `&rest` parameters.
def xar_go_fmt_params(pnames, ptypes, has_rest, acc):
    if (pnames is None):
        return string_join(reverse(acc), ", ")
    else:
        nm = head(pnames)
        ty = head(ptypes)
        is_last = al_bool((tail(pnames) is None))
        entry = ((nm + " ..." + ty) if (al_truthy(has_rest) and al_truthy(is_last)) else (nm + " " + ty))
        return xar_go_fmt_params(tail(pnames), tail(ptypes), has_rest, cons(entry, acc))

xar_cge_m_twin(
    def_(
        xar_l_render_contract_asserts,
        exprs(kind, env, stbl, acc),
        (
            bytes_concat(reverse(acc))
            if (exprs is None)
            else (
                lambda es:
                    (
                        lambda line:
                            xar_l_render_contract_asserts(tail(exprs), kind, env, stbl, cons(line, acc))
                    )((xar_l_pick("\talAssert(", "  al_assert(") + es + ", \"" + kind + xar_l_pick("\")\n", "\");\n")))
            )(xar_l_render_cond(head(exprs), env, stbl))
        )
    ),
    def_(
        xar_l_render_contract_comments,
        exprs(kind, env, stbl, acc),
        (
            bytes_concat(reverse(acc))
            if (exprs is None)
            else (
                lambda es:
                    (
                        lambda line:
                            xar_l_render_contract_comments(tail(exprs), kind, env, stbl, cons(line, acc))
                    )((xar_l_pick("\t// ", "  // ") + kind + ": " + es + "\n"))
            )((xar_l_pick(xar_sanitize_comment, xar_l_sanitize_comment))(
                    xar_l_render_expr(head(exprs), env, stbl),
                    None
                ))
        )
    )
)

# Render a top-level or module `def`/`defun`/`def-`/`defmacro` as a Go `func` (with optional generic type params) or `var` constant.
def xar_go_render_defun_env(form, kind_tag, env0, stbl):
    _fn_sym, fn_raw, tparams0 = xar_split_fn_hdr(head(tail(form)))
    tparams_all, evars = xar_partition_tparams(tparams0)
    lenvs = xar_t12_len_tparams(form, tparams_all)
    tparams = xar_t12_strip_len_tps(tparams_all, lenvs, None)
    params = head(tail(tail(form)))
    rest = tail(tail(tail(form)))
    kw = xar_env_kw(env0)
    cm = xar_env_curmod(env0)
    base_fn = xar_go_sanitize_ident(fn_raw, kw)
    fn_name = (
        xar_go_fix_head((xar_go_mod_flat_pfx(cm, kw) + "__" + base_fn), kw)
        if ((not (cm is None)) and (not al_truthy(xar_go_sole_mod_p(cm, stbl))))
        else base_fn
    )
    mod_ctx = xar_env_to_mod_ctx(env0)
    tvars0, tpset0 = xar_disambig_tparams(tparams, kw, True)
    tpset = xar_t12_tpset_with_lens(tpset0, lenvs)
    bounds = xar_tparam_bounds(tparams, xar_hdr_constraints(head(tail(form))), None)
    evset = (None if (evars is None) else xar_tparam_strs_to_set(evars, {}))
    stbl_tp0 = xar_stbl_with_evset(xar_stbl_with_tpset(stbl, tpset), evset)
    tvars, dnames, dtypes, stbl_tp = xar_t15_go_defun_where(head(tail(form)), tvars0, tpset, env0, stbl_tp0)
    tdecl = xar_go_fmt_tparams_decl(tvars, None)
    req_note = (
        ("// requires: " + xar_sanitize_comment(xar_bounds_note(tvars0, bounds, stbl, kw, None), None) + " (checked by Alien; Go reaches impls through the trait forwarders)\n")
        if al_truthy(xar_any_bounds_p(bounds))
        else ""
    )
    if (not ((params is None) or pairp(params) or symbolp(params))):
        return ("var " + fn_name + " = " + xar_go_render_expr(params, env0, stbl) + "\n\n")
    else:
        has_ret, raw_ret, has_cap, cap_spec, reqs0, ens0, decs, body = xar_split_defun_parts_ev(rest, evset)
        ret_ty_expr, has_rpred, rpred = (
    xar_split_ret_refinement_tp(raw_ret, stbl_tp, tpset, mod_ctx)
    if al_truthy(has_ret)
    else (None, None, None)
)
        pnames0, ptypes0, has_rest, param_reqs, uniq_ps, env1_raw = xar_go_bind_params(params, al_equal(kind_tag, "macro"), env0, stbl_tp)
        pnames = xar_append_fast(dnames, pnames0)
        ptypes = xar_append_fast(dtypes, ptypes0)
        env1 = xar_t15_go_bind_dicts_env(dnames, env1_raw)
        stbl_fn0 = xar_go_record_param_types(pnames, ptypes, stbl_tp)
        stbl_fn = xar_t15_go_record_param_atys(pnames0, params, stbl_fn0)
        reqs = xar_append_fast(param_reqs, reqs0)
        ens = (cons(rpred, ens0) if al_truthy(has_rpred) else ens0)
        inferred_mv = (0 if al_truthy(has_ret) else xar_go_body_values_arity(body))
        multi_ret = al_or(
            (xar_go_multi_ret_ty_p(ret_ty_expr) if al_truthy(has_ret) else None),
            lambda: al_bool((inferred_mv >= 2))
        )
        ret_ann = (xar_go_render_ret_type_tp(ret_ty_expr, kw, env1, stbl_fn, tpset) if al_truthy(has_ret) else (xar_go_any_tuple(inferred_mv, None) if (inferred_mv >= 2) else "any"))
        ret_mode = ("ret" if (al_equal(ret_ann, "any") or al_num_eq(al_len(ret_ann), 0)) else "ret-typed")
        stbl_body = (
            map_put(stbl_fn, "__go_cur_ret_ty", ret_ann)
            if (al_equal(ret_mode, "ret-typed") and (not al_truthy(multi_ret)))
            else map_put(stbl_fn, "__go_cur_ret_ty", None)
        )
        ret_sp = ("" if al_num_eq(al_len(ret_ann), 0) else (" " + ret_ann))
        uniq_all = (
            xar_append_fast(uniq_ps, [("-> " + str(ret_ty_expr))])
            if (al_truthy(has_ret) and al_truthy(xar_ty_is_unique_p(ret_ty_expr)))
            else uniq_ps
        )
        cap_s = (xar_fmt_cap_spec(cap_spec) if al_truthy(has_cap) else (string_join(evars, " ") if (not (evars is None)) else None))
        kind_cmt = ("// local\n" if al_equal(kind_tag, "local") else ("// macro\n" if al_equal(kind_tag, "macro") else ""))
        cap_cmt = ("" if (cap_s is None) else ("// !caps: " + xar_sanitize_comment(cap_s, None) + "\n"))
        uniq_cmt = (
            ""
            if (uniq_all is None)
            else ("// !unique: " + xar_sanitize_comment(string_join(uniq_all, ", "), None) + "\n")
        )
        bor_cmt = xar_t21_bor_comment(params, pnames0, "// &borrow: ")
        dec_s = xar_go_render_contract_comments(decs, "decreases", env1, stbl_fn, None)
        req_s = xar_go_render_contract_asserts(reqs, "requires", env1, stbl_fn, None)
        pstr = xar_go_fmt_params(pnames, ptypes, has_rest, None)
        bstr = (xar_go_render_stmts(body, ret_mode, 1, env1, stbl_body, multi_ret, None) if (ens is None) else ((xar_go_render_contract_comments(ens, "ensures", env1, stbl_fn, None) + xar_go_render_stmts(body, ret_mode, 1, env1, stbl_body, multi_ret, None)) if al_truthy(multi_ret) else (
            lambda res_nm, env_ens:
                (
                    lambda res_bind:
                        (res_bind + xar_go_render_contract_asserts(ens, "ensures", env_ens, stbl_fn, None) + "\treturn " + res_nm + "\n")
                )((
                        ("\t" + res_nm + " := " + xar_go_render_ret_expr(head(body), env1, stbl_body) + "\n")
                        if ((tail(body) is None) and (not al_truthy(xar_go_compound_form_p(head(body)))))
                        else ("\t" + res_nm + " := func()" + ret_sp + " {\n" + xar_go_render_stmts(body, ret_mode, 2, env1, stbl_body, None, None) + "\t}()\n")
                    ))
        )(*(xar_go_env_alloc(sym("result"), env1)))))
        return (kind_cmt + req_note + cap_cmt + uniq_cmt + bor_cmt + "func " + fn_name + tdecl + "(" + pstr + ")" + ret_sp + " {\n" + dec_s + req_s + bstr + "}\n\n")

# Format Go generic type parameter declarations as `[T any, U any]` when non-empty.
def xar_go_fmt_tparams_decl(tvars, acc):
    if (tvars is None):
        if (acc is None):
            return ""
        else:
            return ("[" + string_join(reverse(acc), ", ") + "]")
    else:
        return xar_go_fmt_tparams_decl(tail(tvars), cons((head(tvars) + " any"), acc))

# Exported Go name of a trait resolved in `env`, prefixing non-sole inline modules (`M__Ord`)
# and honoring the declaration's own casing.
def xar_go_trait_name_in(traw: str, env, stbl, kw) -> str:
    tkey = xar_resolve_trait_key_env(traw, env, stbl)
    tmod = xar_trait_key_mod(tkey, stbl)
    tbase = xar_trait_key_base(tkey, stbl)
    pbase = xar_go_pascal_ident(al_map_get_or(stbl, ("__trait_pascal_" + tkey), tbase), kw)
    if ((not (tmod is None)) and (not al_truthy(xar_go_sole_mod_p(tmod, stbl)))):
        return xar_go_fix_head((xar_go_mod_pascal_pfx(tmod, kw) + "__" + pbase), kw)
    else:
        return pbase

# Format the `name Type` parameters of a Go trait method or generated forwarder.
def xar_go_sig_params(params, env, stbl, kw, tpset, acc: XarStrlist) -> str:
    if (not pairp(params)):
        return string_join(reverse(acc), ", ")
    else:
        psym, has_ty, ty = xar_split_typed_item(head(params))
        return xar_go_sig_params(tail(params), env, stbl, kw, tpset, cons(
            (xar_go_sanitize_ident(str(psym), kw) + " " + (xar_go_render_type_tp(ty, kw, env, stbl, tpset) if al_truthy(has_ty) else "any")),
            acc
        ))

# Argument list of a generated Go forwarder, the parameter names in declaration order.
def xar_go_sig_args(params, kw, acc: XarStrlist) -> str:
    if (not pairp(params)):
        return string_join(reverse(acc), ", ")
    else:
        psym, _ht, _ty = xar_split_typed_item(head(params))
        return xar_go_sig_args(tail(params), kw, cons(xar_go_sanitize_ident(str(psym), kw), acc))

# Emit the method set of a Go trait interface.
def xar_go_trait_methods(ms, env, stbl, kw, tpset, acc: XarStrlist) -> str:
    if (ms is None):
        return bytes_concat(reverse(acc))
    else:
        mraw, params, has_ret, ret = xar_trait_method_parts(head(ms))
        return xar_go_trait_methods(tail(ms), env, stbl, kw, tpset, cons(
            ("\t" + xar_go_sanitize_ident(mraw, kw) + "(" + xar_go_sig_params(params, env, stbl, kw, tpset, None) + ") " + (xar_go_render_ret_type_tp(ret, kw, env, stbl, tpset) if al_truthy(has_ret) else "any") + "\n"),
            acc
        ))

# Render a Wave-T9C trait as a Go constraint interface embedding its supertraits, plus the defaults
# struct its impls embed.
def xar_go_render_trait_env(f, env, stbl):
    if al_truthy(xar_t15_trait_p(f)):
        return (xar_t18b_trait_eff_comment(f, "// ") + xar_t15_go_render_trait(f, env, stbl) + xar_t18b_go_t15_dyn_iface(f, env, stbl))
    elif al_truthy(xar_t18b_trait_is_dyn_p(f)):
        return xar_t18b_go_dyn_trait(f, env, stbl)
    else:
        traw, tyvar = xar_trait_hdr(f)
        kw = xar_env_kw(env)
        tname = xar_go_trait_name_in(traw, env, stbl, kw)
        tv = ("" if al_equal(tyvar, "") else xar_go_pascal_ident(tyvar, kw))
        tpset = (None if al_equal(tyvar, "") else map_put({}, tyvar, tv))
        stbl_tp = xar_stbl_with_tpset(stbl, tpset)
        body = xar_go_trait_methods(xar_trait_methods(f), env, stbl_tp, kw, tpset, None)
        sups = xar_map_list(
            xar_trait_super_raws(f),
            (lambda r: ("\t" + xar_go_trait_name_in(r, env, stbl, kw) + ("" if al_equal(tv, "") else ("[" + tv + "]")) + "\n"))
        )
        return ("// " + xar_sanitize_comment(xar_trait_note(tname), None) + "\n" + xar_t18b_trait_eff_comment(f, "// ") + "type " + tname + ("" if al_equal(tv, "") else ("[" + tv + " any]")) + " interface {\n" + bytes_concat(sups) + body + "}\n\n" + xar_go_trait_defaults(f, tname, tv, env, stbl_tp, kw, tpset))

# Go spelling of the reference a trait's defaults struct makes to one default's shared function,
# resolved through the scope like any call so a module-homed function gets its flattened name.
def xar_go_default_ref(tf, mlow: str, env, stbl, kw) -> str:
    return xar_go_render_expr(xar_trait_default_ref(tf, mlow), env, stbl)

# Collision-free Go name of the struct carrying a trait's default methods (`OrdDefaults`).
def xar_go_defaults_name(tname: str, stbl) -> str:
    return xar_t11_fresh((tname + "Defaults"), stbl)

# Emit a trait's Go default-method helper: an empty generic struct whose methods forward to the
# shared default functions, which every impl struct embeds so an omitted method is promoted from it.
def xar_go_trait_defaults(f, tname: str, tv: str, env, stbl, kw, tpset) -> str:
    ds = xar_filter(xar_trait_defaults(f), (lambda d: al_bool((not al_truthy(xar_default_mono_p(f, d))))))
    if (ds is None):
        return ""
    else:
        traw, _tyv = xar_trait_hdr(f)
        dn = xar_go_defaults_name(tname, stbl)
        recv = (dn if al_equal(tv, "") else (dn + "[" + tv + "]"))
        tlow = string_downcase(traw)
        return ("// " + dn + " supplies " + tname + "'s default methods: an impl struct embeds it and inherits each method it omits.\n" + "type " + dn + ("" if al_equal(tv, "") else ("[" + tv + " any]")) + " struct{}\n\n" + bytes_concat(
            xar_map_list(
                ds,
                (lambda d: (
                    lambda params, has_ret, ret, _body:
                        ("func (" + recv + ") " + xar_go_sanitize_ident(str(head(tail(d))), kw) + "(" + xar_go_sig_params(params, env, stbl, kw, tpset, None) + ") " + (xar_go_render_ret_type_tp(ret, kw, env, stbl, tpset) if al_truthy(has_ret) else "any") + " {\n" + "\treturn " + xar_go_default_ref(f, string_downcase(str(head(tail(d)))), env, stbl, kw) + "(" + xar_go_sig_args(params, kw, None) + ")\n}\n\n")
                )(*(xar_default_parts(d))))
            )
        ))

# Resolve a per-impl or forwarder function name in Go for module `mod`, applying the flattened
# inline-module prefix when `mod` is non-nil and not the sole package module.
def xar_go_mod_fn_name_for(raw: str, mod, stbl, kw) -> str:
    base = xar_go_sanitize_ident(raw, kw)
    if ((not (mod is None)) and (not al_truthy(xar_go_sole_mod_p(mod, stbl)))):
        return xar_go_fix_head((xar_go_mod_flat_pfx(mod, kw) + "__" + base), kw)
    else:
        return base

# Resolve a per-impl function name in Go using the active scope's enclosing module.
def xar_go_mod_fn_name(raw: str, env, stbl, kw) -> str:
    return xar_go_mod_fn_name_for(raw, xar_env_curmod(env), stbl, kw)

# Emit the Go dictionary methods of one impl, each forwarding to the per-impl function that carries
# the rendered body (instantiated explicitly with a parameterized impl's type parameters).
def xar_go_impl_methods(ds, recv: str, base: str, env, stbl, kw, acc: XarStrlist) -> str:
    if (ds is None):
        return bytes_concat(reverse(acc))
    else:
        d = head(ds)
        mlow = string_downcase(xar_impl_member_name(d))
        lb = string_find(recv, "[", 0)
        fn = (xar_go_mod_fn_name((base + "-" + mlow), env, stbl, kw) + ("" if (lb < 0) else al_sub(recv, lb, al_len(recv))))
        params, has_ret, ret = xar_def_sig_parts(d)
        return xar_go_impl_methods(tail(ds), recv, base, env, stbl, kw, cons(
            ("func (" + recv + ") " + xar_go_sanitize_ident(mlow, kw) + "(" + xar_go_sig_params(params, env, stbl, kw, None, None) + ") " + (xar_go_render_ret_type(ret, kw, env, stbl) if al_truthy(has_ret) else "any") + " {\n" + "\treturn " + fn + "(" + xar_go_sig_args(params, kw, None) + ")\n}\n\n"),
            acc
        ))

# Format the `x any, y any` parameter list a Go forwarder declares: one forwarder spans every impl
# of the method, so its parameters stay dynamically typed and each clause asserts its own types.
def xar_go_any_params(params, kw, acc: XarStrlist) -> str:
    if (not pairp(params)):
        return string_join(reverse(acc), ", ")
    else:
        psym, _ht, _ty = xar_split_typed_item(head(params))
        return xar_go_any_params(tail(params), kw, cons((xar_go_sanitize_ident(str(psym), kw) + " any"), acc))

# Format one impl clause's arguments using the forwarder's own parameter names `fnames`, asserting
# each argument to the type that impl declares so impls with different parameter names stay valid.
def xar_go_assert_args(fnames: XarStrlist, params, env, stbl, kw, acc: XarStrlist) -> str:
    if ((fnames is None) or (not pairp(params))):
        return string_join(reverse(acc), ", ")
    else:
        _psym, has_ty, ty = xar_split_typed_item(head(params))
        nm = head(fnames)
        return xar_go_assert_args(tail(fnames), tail(params), env, stbl, kw, cons(((nm + ".(" + xar_go_render_type(ty, kw, env, stbl) + ")") if al_truthy(has_ty) else nm), acc))

# Emit one type-asserted `if` clause per impl record in a Go multi-impl forwarder, resolving each
# impl's helper function and target type in that impl's own module scope, adding a `len(...)` check
# for a length-indexed vector impl, instantiating a parameterized impl's function at `any` explicitly
# (Go cannot infer it through a generic interface ADT), and leaving the last impl unguarded.
def xar_go_forwarder_clauses(recs, tkey: str, mlow: str, fnames: XarStrlist, vn: str, env, stbl, kw, acc: XarStrlist) -> str:
    if (recs is None):
        return bytes_concat(reverse(acc))
    else:
        rec = head(recs)
        f = xar_impl_rec_form(rec)
        imod = xar_impl_rec_mod(rec)
        ienv = xar_impl_rec_env(rec, env)
        _traw, ty = xar_impl_hdr(f)
        last = al_bool((tail(recs) is None))
        d = head(xar_filter(
            xar_impl_members(f),
            (lambda m: al_equal(string_downcase(xar_impl_member_name(m)), mlow))
        ))
        cs = xar_impl_cons(f)
        fn = (xar_go_mod_fn_name_for((xar_impl_base_raw_in(tkey, imod, ty) + "-" + mlow), imod, stbl, kw) + ("" if (cs is None) else ("[" + string_join(xar_map_list(cs, (lambda _c: "any")), ", ") + "]")))
        stbl_a = xar_go_any_tparams_stbl(f, stbl)
        gty = xar_go_render_type(ty, kw, ienv, stbl_a)
        vlen = xar_ty_sized_len(ty)
        lchk = ((" && len(" + vn + ".(" + gty + ")) == " + str(vlen)) if (vlen >= 0) else "")
        params, _hr, _rt = xar_def_sig_parts(d)
        pclause = xar_t18b_go_pstruct_fwd_clause(f, d, tkey, mlow, fnames, vn, last, ienv, stbl, kw)
        call = (fn + "(" + xar_go_assert_args(fnames, params, ienv, stbl_a, kw, None) + ")")
        return xar_go_forwarder_clauses(tail(recs), tkey, mlow, fnames, vn, env, stbl, kw, cons(
            (pclause if (not (pclause is None)) else (("\treturn " + call + "\n") if al_truthy(last) else ("\tif _, ok := " + vn + ".(" + gty + "); ok" + lchk + " {\n" + "\t\treturn " + call + "\n\t}\n"))),
            acc
        ))

# Symbol table spelling a parameterized impl's type parameters as `any`, the element type a Go
# forwarder asserts (`x.([]any)`) since a type switch cannot name a generic instantiation.
def xar_go_any_tparams_stbl(impl, stbl):
    cs = xar_impl_cons(impl)
    if (cs is None):
        return stbl
    else:
        return xar_stbl_with_tpset(stbl, xar_go_impl_tpset(cs, xar_map_list(cs, (lambda _c: "any")), {}))

# Check whether every impl record in `recs` renders the same Go return type for `mlow`; return that
# common type, or `"any"` when impls disagree (such as a method returning the trait's type parameter `a`).
def xar_go_common_ret_type(recs, mlow: str, cur: str, env, stbl, kw) -> str:
    if (recs is None):
        return cur
    else:
        rec = head(recs)
        f = xar_impl_rec_form(rec)
        ienv = xar_impl_rec_env(rec, env)
        d = head(xar_filter(
            xar_impl_members(f),
            (lambda m: al_equal(string_downcase(xar_impl_member_name(m)), mlow))
        ))
        _p, has_ret, ret = xar_def_sig_parts(d)
        rty = (
            xar_go_render_ret_type(ret, kw, ienv, xar_go_any_tparams_stbl(f, stbl))
            if al_truthy(has_ret)
            else "any"
        )
        if al_equal(cur, ""):
            return xar_go_common_ret_type(tail(recs), mlow, rty, env, stbl, kw)
        elif al_equal(xar_strip_blk_cmts(cur), xar_strip_blk_cmts(rty)):
            return xar_go_common_ret_type(tail(recs), mlow, cur, env, stbl, kw)
        else:
            return "any"

# Emit the Go monomorphic forwarders of a trait: one package-level function per method (prefixed with
# the trait's declaring module when non-sole), forwarding to the single impl or asserting types across several.
def xar_go_trait_forwarders(mlows, tkey: str, tf, recs, env, stbl, kw, acc: XarStrlist) -> str:
    if (mlows is None):
        return bytes_concat(reverse(acc))
    else:
        mlow = head(mlows)
        tmod = xar_trait_key_mod(tkey, stbl)
        defs = xar_filter(recs, (lambda r: xar_impl_has_member_p(xar_impl_rec_form(r), mlow)))
        skip = (al_bool((defs is None)) or al_bool((not al_truthy(xar_trait_owns_method_p(tkey, mlow, stbl)))))
        return xar_go_trait_forwarders(tail(mlows), tkey, tf, recs, env, stbl, kw, (
            acc
            if al_truthy(skip)
            else (
                lambda r0:
                    (
                        lambda f0:
                            (
                                lambda d:
                                    (
                                        lambda params, _has_ret, _ret:
                                            (
                                                lambda didx:
                                                    (
                                                        lambda names:
                                                            (
                                                                lambda vn:
                                                                    (
                                                                        lambda ordered:
                                                                            (
                                                                                lambda ret_s:
                                                                                    (
                                                                                        lambda fwd_nm:
                                                                                            cons(
                                                                                                ("// " + xar_sanitize_comment(
                                                                                                    ("Alien resolves trait method " + mlow + " statically; this view forwards to the impls."),
                                                                                                    None
                                                                                                ) + "\n" + "func " + fwd_nm + "(" + xar_go_any_params(params, kw, None) + ") " + ret_s + " {\n" + xar_go_forwarder_clauses(ordered, tkey, mlow, names, vn, env, stbl, kw, None) + "}\n\n"),
                                                                                                acc
                                                                                            )
                                                                                    )(xar_go_mod_fn_name_for(mlow, tmod, stbl, kw))
                                                                            )(xar_go_common_ret_type(ordered, mlow, "", env, stbl, kw))
                                                                    )((defs if (tail(defs) is None) else ([r0] if al_equal(vn, "") else defs)))
                                                            )(("" if ((didx < 0) or (didx >= xar_proper_list_len(names))) else nth(didx, names)))
                                                    )(xar_map_list(xar_param_syms(params, None), (lambda ps: xar_go_sanitize_ident(str(ps), kw))))
                                            )(xar_trait_dispatch_idx(mlow, tf))
                                    )(*(xar_def_sig_parts(d)))
                            )(head(xar_filter(
                                    xar_impl_members(f0),
                                    (lambda m: al_equal(string_downcase(xar_impl_member_name(m)), mlow))
                                )))
                    )(xar_impl_rec_form(r0))
            )(head(defs))
        ))

# Flatten an impl target type into a Go label resolved in `env`/`stbl`, qualifying non-sole module
# types (`m-pt` -> `MPt`, `n-pt` -> `NPt`) so Go impl dict types never collide across modules.
def xar_go_impl_ty_label(ty, env, stbl) -> str:
    if symbolp(ty):
        raw = str(ty)
        if ((env is None) or (stbl is None)):
            return string_downcase(raw)
        else:
            tmod, mem = xar_resolve_mod_sym(raw, True, env, stbl)
            if (tmod is None):
                return string_downcase(raw)
            elif al_truthy(xar_go_sole_mod_p(tmod, stbl)):
                return string_downcase(mem)
            else:
                return (xar_slash_to_dash(tmod) + "-" + string_downcase(mem))
    elif (ty is None):
        return "nil"
    elif pairp(ty):
        return string_join(xar_map_list(ty, (lambda x: xar_go_impl_ty_label(x, env, stbl))), "-")
    else:
        return string_downcase(str(ty))

# Render a Wave-T9C impl in Go: the per-impl functions, a dictionary type (generic for a parameterized
# impl, embedding supertrait impls and inherited defaults) carrying the trait methods and prefixed by
# the trait's and target type's modules when non-sole, a compile-time conformance check (concrete
# impls of declared traits), and the monomorphic forwarders.
def xar_go_render_impl_env(f, env, stbl):
    if al_truthy(xar_t15_impl_p(f, env, stbl)):
        return (xar_t15_go_render_impl(f, env, stbl) + xar_t18b_go_dyn_impl_extra(f, env, stbl))
    else:
        traw, ty = xar_impl_hdr(f)
        kw = xar_env_kw(env)
        cm = xar_env_curmod(env)
        tkey = xar_resolve_trait_key_env(traw, env, stbl)
        tname = xar_go_trait_name_in(traw, env, stbl, kw)
        base = xar_impl_base_raw_in(tkey, cm, ty)
        cs = xar_impl_cons(f)
        tvars = xar_map_list(cs, (lambda c: xar_go_pascal_ident(string_downcase(str(head(c))), kw)))
        tpset = xar_go_impl_tpset(cs, tvars, {})
        stbl_ip = (stbl if (cs is None) else xar_stbl_with_tpset(stbl, tpset))
        recv0 = xar_go_impl_recv_in(f, env, stbl, kw)
        recv = (recv0 if (tvars is None) else (recv0 + "[" + string_join(tvars, ", ") + "]"))
        ds = xar_filter(
            xar_impl_members(f),
            (lambda d: (
                True
                if (not al_truthy(xar_impl_member_stub_p(f, d)))
                else xar_str_in_list_p(string_downcase(xar_impl_member_name(d)), xar_impl_mono_stub_lows(f))
            ))
        )
        bodies = xar_go_render_impl_bodies(xar_impl_renamed_members_in(f, tkey, cm), env, stbl, None)
        tf = xar_trait_form_of(tkey, stbl)
        is_dyn = (xar_t18b_trait_is_dyn_p(tf) if (not (tf is None)) else None)
        recs = xar_trait_impl_recs(tkey, stbl)
        gen = (
            None
            if (tf is None)
            else (lambda _tr, tyv: al_bool((not al_equal(tyv, ""))))(*(xar_trait_hdr(tf)))
        )
        tystr = xar_go_render_type(ty, kw, env, stbl_ip)
        embeds = (None if (tf is None) else xar_go_impl_embeds(f, tf, ty, tystr, gen, tpset, env, stbl, kw))
        conf = (
            ""
            if ((tf is None) or (not (cs is None)) or al_truthy(is_dyn))
            else ("var _ " + tname + (("[" + tystr + "]") if al_truthy(gen) else "") + " = " + recv0 + "{}\n\n")
        )
        dyn_extra = (xar_t18b_go_dyn_impl_extra(f, env, stbl) if al_truthy(is_dyn) else "")
        pstruct_extra = xar_t18b_go_pstruct_methods(f, tkey, base, tvars, stbl_ip, env, stbl, kw)
        fwd = (
            xar_go_trait_forwarders(xar_trait_method_lows(tf, xar_trait_impls(tkey, stbl)), tkey, tf, recs, env, stbl, kw, None)
            if al_truthy(xar_impl_is_last_rec_p(f, cm, recs))
            else ""
        )
        return (bodies + pstruct_extra + "// " + xar_sanitize_comment(("Alien impl (" + tname + " " + xar_ty_expr_label(ty) + ")"), None) + "\n" + (
            ""
            if al_truthy(is_dyn)
            else ("type " + recv0 + (
                ""
                if (tvars is None)
                else ("[" + string_join(xar_map_list(tvars, (lambda v: (v + " any"))), ", ") + "]")
            ) + (
                " struct{}\n\n"
                if (embeds is None)
                else (" struct {\n" + bytes_concat(xar_map_list(embeds, (lambda e: ("\t" + e + "\n")))) + "}\n\n")
            ) + xar_go_impl_methods(ds, recv, base, env, stbl_ip, kw, None))
        ) + conf + dyn_extra + fwd)

# Map each lowercased parameterized-impl type parameter to its Go name.
# local
def xar_go_impl_tpset(cs, tvars, m):
    if ((cs is None) or (tvars is None)):
        return m
    else:
        return xar_go_impl_tpset(tail(cs), tail(tvars), map_put(m, string_downcase(str(head(head(cs)))), head(tvars)))

# Fields a Go impl struct embeds: the same type's impl structs of every supertrait (so the struct
# satisfies the embedded interfaces) and the trait's defaults struct when the impl inherits a default.
def xar_go_impl_embeds(f, tf, ty, tystr: str, gen, tpset, env, stbl, kw):
    lab = xar_ty_expr_label(ty)
    sup_recs = xar_go_super_impl_recs(xar_trait_super_raws(tf), lab, env, stbl, None)
    sup_fields = xar_map_list(
        sup_recs,
        (lambda r: (
            lambda i:
                (
                    lambda ienv:
                        (
                            lambda cs:
                                (xar_go_impl_recv_in(i, ienv, stbl, kw) + (
                                    ""
                                    if (cs is None)
                                    else ("[" + string_join(
                                        xar_map_list(
                                            cs,
                                            (lambda c: (lambda v: al_map_get_or(tpset, v, xar_go_pascal_ident(v, kw)))(string_downcase(str(head(c)))))
                                        ),
                                        ", "
                                    ) + "]")
                                ))
                        )(xar_impl_cons(i))
                )(xar_impl_rec_env(r, env))
        )(xar_impl_rec_form(r)))
    )
    dflt = (
        None
        if al_num_eq(xar_proper_list_len(xar_impl_default_stub_lows(f)), xar_proper_list_len(xar_impl_mono_stub_lows(f)))
        else (
            lambda traw, _tv:
                [(xar_go_defaults_name(xar_go_trait_name_in(traw, env, stbl, kw), stbl) + (("[" + tystr + "]") if al_truthy(gen) else ""))]
        )(*(xar_trait_hdr(tf)))
    )
    return xar_append_fast(sup_fields, dflt)

# For each supertrait, the impl record of it for the same type (matched by type label) resolved in
# `env`, when one exists, so a module-scoped supertrait's impl is found under its canonical key.
# local
def xar_go_super_impl_recs(raws, lab: str, env, stbl, acc):
    if (raws is None):
        return reverse(acc)
    else:
        hit = head(xar_filter(
            xar_trait_impl_recs(xar_resolve_trait_key_env(head(raws), env, stbl), stbl),
            (lambda r: (lambda _t, ity: al_equal(xar_ty_expr_label(ity), lab))(*(xar_impl_hdr(xar_impl_rec_form(r)))))
        ))
        return xar_go_super_impl_recs(tail(raws), lab, env, stbl, (acc if (hit is None) else cons(hit, acc)))

# Collision-free Go name of an impl's dictionary struct resolved in `env` (`OrdI64`, `M__OrdPt`),
# qualifying a non-sole module's trait and target type so dict types never collide across modules.
def xar_go_impl_recv_in(impl, env, stbl, kw) -> str:
    traw, ty = xar_impl_hdr(impl)
    return xar_t11_fresh(
        xar_go_fix_head(
            (xar_go_trait_name_in(traw, env, stbl, kw) + xar_go_pascal_ident(xar_go_impl_ty_label(ty, env, stbl), kw)),
            kw
        ),
        stbl
    )

# Render the per-impl member functions of an impl with the ordinary Go function renderer.
def xar_go_render_impl_bodies(ds, env, stbl, acc: XarStrlist) -> str:
    if (ds is None):
        return bytes_concat(reverse(acc))
    else:
        return xar_go_render_impl_bodies(tail(ds), env, stbl, cons(xar_go_render_defun_env(head(ds), "pub", env, stbl), acc))

# Format Go generic type argument applications as `[T, U]` when non-empty.
def xar_go_fmt_tparams_use(tvars):
    if (tvars is None):
        return ""
    else:
        return ("[" + string_join(tvars, ", ") + "]")

# Prepare deduplicated exported Go field names, constructor param names, and field types, adding `*` on direct self-recursive fields.
def xar_go_prep_struct_fields(fields, env, stbl, kw, slow, tpset, acc_fn, acc_pn, acc_t, seen_f):
    if (not pairp(fields)):
        return (reverse(acc_fn), reverse(acc_pn), reverse(acc_t))
    else:
        fsym, has_ty, ty = xar_split_typed_item(head(fields))
        fbase = xar_go_field_name(str(fsym), kw)
        fnm = (xar_mangle_fresh(fbase, 2, seen_f, seen_f) if (fbase in seen_f) else fbase)
        pnm = xar_go_sanitize_ident(str(fsym), kw)
        fty0 = (xar_go_render_type_tp(ty, kw, env, stbl, tpset) if al_truthy(has_ty) else "any")
        is_self = (
            (
                al_bool((not (slow is None))) and
                (
                    (symbolp(ty) and al_equal(string_downcase(str(ty)), slow)) or
                    (pairp(ty) and (symbolp(head(ty)) and al_equal(string_downcase(str(head(ty))), slow)))
                )
            )
            if al_truthy(has_ty)
            else None
        )
        fty = (("*" + fty0) if al_truthy(is_self) else fty0)
        return xar_go_prep_struct_fields(tail(fields), env, stbl, kw, slow, tpset, cons(fnm, acc_fn), cons(pnm, acc_pn), cons(fty, acc_t), map_put(seen_f, fnm, True))

# Format Go struct field declarations as tab-indented `Field Type` lines.
def xar_go_struct_field_lines(fnames, ftypes, acc):
    if (fnames is None):
        return bytes_concat(reverse(acc))
    else:
        return xar_go_struct_field_lines(tail(fnames), tail(ftypes), cons(("\t" + head(fnames) + " " + head(ftypes) + "\n"), acc))

xar_cge_m_twin(
    def_(
        xar_l_ctor_params,
        pnames(ftypes, acc),
        (
            string_join(reverse(acc), ", ")
            if (pnames is None)
            else xar_l_ctor_params(
                tail(pnames),
                tail(ftypes),
                cons(xar_l_pick((head(pnames) + " " + head(ftypes)), (head(ftypes) + " " + head(pnames))), acc)
            )
        )
    )
)

# Render `(struct ...)` / `(defstruct ...)` as a Go `type ... struct` declaration plus a `make*` constructor unless user-defined.
def xar_go_render_defstruct_env(form, env, stbl):
    _ssym, sname_raw, tparams = xar_split_type_hdr(head(tail(form)))
    kw = xar_env_kw(env)
    cm = xar_env_curmod(env)
    slow = string_downcase(sname_raw)
    cname = xar_go_lookup_pascal(sname_raw, env, stbl, kw)
    tvars, tpset = xar_disambig_tparams(tparams, kw, True)
    tdecl = xar_go_fmt_tparams_decl(tvars, None)
    tuse = xar_go_fmt_tparams_use(tvars)
    stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams)
    fields = xar_struct_fields_ctx(form, stbl_tp, ({} if (tpset is None) else tpset), xar_env_to_mod_ctx(env))
    fnames, pnames, ftypes = xar_go_prep_struct_fields(fields, env, stbl_tp, kw, slow, tpset, None, None, None, {})
    tdef = (
        ("type " + cname + tdecl + " struct{}\n\n")
        if (fnames is None)
        else ("type " + cname + tdecl + " struct {\n" + xar_go_struct_field_lines(fnames, ftypes, None) + "}\n\n")
    )
    make_raw = ("make-" + sname_raw)
    user_has_make = al_bool((not (xar_env_rmap(env).get(make_raw) is None)))
    make_base = xar_go_sanitize_ident(make_raw, kw)
    make_fn = (
        xar_go_fix_head((xar_go_mod_flat_pfx(cm, kw) + "__" + make_base), kw)
        if ((not (cm is None)) and (not al_truthy(xar_go_sole_mod_p(cm, stbl))))
        else make_base
    )
    ctor = (
        ""
        if al_truthy(user_has_make)
        else ("func " + make_fn + tdecl + "(" + xar_go_ctor_params(pnames, ftypes, None) + ") " + cname + tuse + " {\n" + "\treturn " + cname + tuse + "{" + xar_fmt_rust_closure_params(fnames, pnames, None) + "}\n" + "}\n\n")
    )
    return (tdef + ctor)

# Render each `(data ...)` ADT variant as a Go struct type, omitting the marker method for 1-variant
# same-name ADTs and disambiguating any colliding variant struct name in multi-variant ADTs.
def xar_go_render_data_variants(variants, env, tname, tvars, tpset, stbl, kw, omit_iface, acc):
    if (variants is None):
        return bytes_concat(reverse(acc))
    else:
        v = head(variants)
        vraw = (str(head(v)) if pairp(v) else str(v))
        vname0 = xar_go_lookup_pascal(vraw, env, stbl, kw)
        vname = ((vname0 + "Variant") if ((not al_truthy(omit_iface)) and al_equal(vname0, tname)) else vname0)
        fields = (tail(v) if pairp(v) else None)
        tdecl = xar_go_fmt_tparams_decl(tvars, None)
        tuse = xar_go_fmt_tparams_use(tvars)
        marker = ("is" + tname + "()")
        fnames, _pnames, ftypes = xar_go_prep_struct_fields(fields, env, stbl, kw, None, tpset, None, None, None, {})
        mdef = ("" if al_truthy(omit_iface) else ("func (" + vname + tuse + ") " + marker + " {}\n\n"))
        vdef = (
            ("type " + vname + tdecl + " struct{}\n\n" + mdef)
            if (fnames is None)
            else ("type " + vname + tdecl + " struct {\n" + xar_go_struct_field_lines(fnames, ftypes, None) + "}\n\n" + mdef)
        )
        return xar_go_render_data_variants(tail(variants), env, tname, tvars, tpset, stbl, kw, omit_iface, cons(vdef, acc))

# Render an algebraic `(data ...)` type as a Go sealed marker interface followed by concrete variant
# struct types, or directly as a concrete struct when a single variant shares the ADT's exact name.
def xar_go_render_data_env(form, env, stbl):
    _tsym, tname_raw, tparams = xar_split_type_hdr(head(tail(form)))
    kw = xar_env_kw(env)
    tname = xar_go_lookup_pascal(tname_raw, env, stbl, kw)
    tvars, tpset = xar_disambig_tparams(tparams, kw, True)
    stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams)
    tdecl = xar_go_fmt_tparams_decl(tvars, None)
    vs = tail(tail(form))
    single_same = (
        (
            (
                lambda v0:
                    (
                        lambda vraw:
                            al_equal(xar_go_lookup_pascal(vraw, env, stbl, kw), tname)
                    )((str(head(v0)) if pairp(v0) else str(v0)))
            )(head(vs))
            if (tail(vs) is None)
            else None
        )
        if pairp(vs)
        else None
    )
    iface = (
        ""
        if al_truthy(single_same)
        else ("type " + tname + tdecl + " interface {\n\tis" + tname + "()\n}\n\n")
    )
    vdefs = xar_go_render_data_variants(vs, env, tname, tvars, tpset, stbl_tp, kw, single_same, None)
    return (iface + vdefs)

# Render a `(type Alias Target)` or generic `(type (Alias tp1 ...) Target)` declaration as a Go type alias.
def xar_go_render_type_alias_env(form, env, stbl):
    _tsym, tname_raw, tparams = xar_split_type_hdr(head(tail(form)))
    kw = xar_env_kw(env)
    cname = xar_go_lookup_pascal(tname_raw, env, stbl, kw)
    tvars, tpset = xar_disambig_tparams(tparams, kw, True)
    tdecl = xar_go_fmt_tparams_decl(tvars, None)
    stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams)
    rhs = xar_go_render_type_tp(head(tail(tail(form))), kw, env, stbl_tp, tpset)
    return ("type " + cname + tdecl + " = " + rhs + "\n\n")

# Render external `(import ...)` forms as Go comments while eliding imports of inline modules defined in the same file.
def xar_go_render_import(args, stbl):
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
            return ("// import " + xar_sanitize_comment((mraw + ap + op), None) + "\n\n")

# Render a `(module ...)` block in Go by seeding a module-scoped environment and emitting its comment header and flattened body.
def xar_go_render_module_env(form, env, stbl, annotate, docmap, doc_pfx):
    mname = str(head(tail(form)))
    mlow = string_downcase(mname)
    body = tail(tail(form))
    menv0 = xar_env_with_mod(xar_env_with_used(xar_go_env_empty(stbl), xar_env_used(env)), mlow, {}, {})
    menv = xar_go_env_seed_top_defs(body, menv0, stbl)
    bstr = xar_go_render_top_loop(body, stbl, annotate, menv, docmap, doc_pfx, 0, None)
    return ("// module " + xar_sanitize_comment(mname, None) + "\n\n" + bstr)

# Dispatch a top-level or module form to its Go renderer, wrapping bare expressions in `func init()` blocks.
def xar_go_render_top_form(f, env, stbl, annotate, docmap, doc_pfx, idx):
    if (pairp(f) and symbolp(head(f))):
        hn = str(head(f))
        flen = xar_proper_list_len(f)
        if ((flen >= 3) and
            (((al_equal(hn, "defun") or
                        al_equal(hn, "defun-local") or
                        al_equal(hn, "def") or
                        al_equal(hn, "def-")) and
                    al_truthy(xar_fn_hdr_p(head(tail(f))))) or
                (al_equal(hn, "defmacro") and symbolp(head(tail(f)))))):
            ktag = ("local" if al_truthy(xar_str_eq2(hn, "defun-local", "def-")) else ("macro" if al_equal(hn, "defmacro") else "pub"))
            return xar_go_render_defun_env(f, ktag, env, stbl)
        elif (al_truthy(xar_str_eq2(hn, "defstruct", "struct")) and
            (flen >= 2) and
            (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
            return xar_go_render_defstruct_env(f, env, stbl)
        elif (al_equal(hn, "data") and
            (flen >= 2) and
            (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
            return xar_go_render_data_env(f, env, stbl)
        elif ((al_equal(hn, "type") or al_equal(hn, "newtype")) and
            (flen >= 3) and
            (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
            if al_equal(hn, "newtype"):
                return xar_t21a_render_go_decl(f, env, stbl)
            else:
                return xar_go_render_type_alias_env(f, env, stbl)
        elif (al_equal(hn, "defvar") and (flen >= 2) and symbolp(head(tail(f)))):
            vnm = xar_go_sanitize_ident(str(head(tail(f))), xar_env_kw(env))
            vval = (xar_go_render_expr(head(tail(tail(f))), env, stbl) if (flen >= 3) else "nil")
            return ("var " + vnm + " = " + vval + "\n\n")
        elif al_equal(hn, "export"):
            return ("// export: " + xar_sanitize_comment(string_join(xar_export_names(tail(f), None), ", "), None) + "\n\n")
        elif al_equal(hn, "extern-c"):
            return xar_render_extern_c(f, env, "go")
        elif al_equal(hn, "export-c"):
            return xar_render_export_c(f, env, "go")
        elif al_equal(hn, "import"):
            return xar_go_render_import(tail(f), stbl)
        elif (al_equal(hn, "module") and (flen >= 2) and symbolp(head(tail(f)))):
            cpfx = (("m:" + str(idx) + ":") if al_equal(doc_pfx, "t:") else "")
            return xar_go_render_module_env(f, env, stbl, annotate, docmap, cpfx)
        elif al_truthy(xar_trait_form_p(f)):
            return xar_go_render_trait_env(f, env, stbl)
        elif al_truthy(xar_impl_form_p(f)):
            return xar_go_render_impl_env(f, env, stbl)
        else:
            return ("func init() {\n" + xar_go_render_stmts([f], "void", 1, env, stbl, None, None) + "}\n\n")
    else:
        return ("func init() {\n" + xar_go_render_stmts([f], "void", 1, env, stbl, None, None) + "}\n\n")

# Walk top-level or module forms in order, applying imports to the scope and prepending positional docblocks and optional `--annotate` lines.
def xar_go_render_top_loop(forms, stbl, annotate, env, docmap, doc_pfx, idx, acc):
    if (forms is None):
        return bytes_concat(reverse(acc))
    else:
        f = head(forms)
        is_imp = (pairp(f) and (symbolp(head(f)) and al_equal(str(head(f)), "import")))
        env2 = (xar_go_env_apply_import(env, f, stbl) if al_truthy(is_imp) else env)
        code = xar_go_render_top_form(f, env, stbl, annotate, docmap, doc_pfx, idx)
        if (al_truthy(is_imp) and al_num_eq(al_len(code), 0)):
            return xar_go_render_top_loop(tail(forms), stbl, annotate, env2, docmap, doc_pfx, al_wrap((idx + 1)), acc)
        else:
            ann = (xar_annotate_line(f, "go") if al_truthy(annotate) else "")
            doc = xar_render_docblock_for(f, docmap, doc_pfx, idx, "go")
            return xar_go_render_top_loop(tail(forms), stbl, annotate, env2, docmap, doc_pfx, al_wrap((idx + 1)), cons(code, cons(doc, cons(ann, acc))))

# ---- Selective Zero-Import Go Prelude ----
# Emit Go value types, truthiness, equality and fixnum helpers.
# local
def xar_go_prelude_values(used: dict[Any, Any]) -> str:
    return xar_cge_m_prelude(
        used,
        "AlSym"("alSym")("type AlSym string\n\n"),
        "AlPid"("type AlPid[M any] any\n\n"),
        ("AlPair"("alCons", "alHead", "alTail", "alIsPair"))("type AlPair struct {\n\tHead any\n\tTail any\n}\n\n"),
        "alSym"("func alSym(s string) AlSym { return AlSym(s) }\n"),
        "alTruthy"("func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, \"\", [] are true)\n"),
        "alAnd"("func alAnd(a any, b func() any) any { if alTruthy(a) { return b() }; return nil }\n"),
        "alOr"("func alOr(a any, b func() any) any { if alTruthy(a) { return a }; return b() }\n"),
        "alEq"(
            "func alEq(a, b any) (eq bool) {\n",
            "\tswitch a.(type) {\n",
            "\tcase []any, map[any]any:\n",
            "\t\treturn false\n",
            "\t}\n",
            "\tdefer func() {\n",
            "\t\tif recover() != nil {\n",
            "\t\t\teq = false\n",
            "\t\t}\n",
            "\t}()\n",
            "\treturn a == b\n",
            "}\n"
        ),
        "alEqual"(
            "func alEqual(a, b any) bool { // structural equality\n",
            "\tswitch x := a.(type) {\n",
            "\tcase []any:\n",
            "\t\ty, ok := b.([]any)\n",
            "\t\tif !ok || len(x) != len(y) {\n",
            "\t\t\treturn false\n",
            "\t\t}\n",
            "\t\tfor i := range x {\n",
            "\t\t\tif !alEqual(x[i], y[i]) {\n",
            "\t\t\t\treturn false\n",
            "\t\t\t}\n",
            "\t\t}\n",
            "\t\treturn true\n",
            "\tcase map[any]any:\n",
            "\t\ty, ok := b.(map[any]any)\n",
            "\t\tif !ok || len(x) != len(y) {\n",
            "\t\t\treturn false\n",
            "\t\t}\n",
            "\t\tfor k, v := range x {\n",
            "\t\t\tyv, exists := y[k]\n",
            "\t\t\tif !exists || !alEqual(v, yv) {\n",
            "\t\t\t\treturn false\n",
            "\t\t\t}\n",
            "\t\t}\n",
            "\t\treturn true\n",
            "\tcase AlPair:\n",
            "\t\ty, ok := b.(AlPair)\n",
            "\t\treturn ok && alEqual(x.Head, y.Head) && alEqual(x.Tail, y.Tail)\n",
            "\tdefault:\n",
            "\t\treturn alEq(a, b)\n",
            "\t}\n",
            "}\n"
        ),
        "alDiv"("func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored\n"),
        "alMod"("func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored\n"),
        "alWrap"("func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap\n"),
        "alShl"("func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }\n"),
        "alShr"("func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }\n")
    )

# Emit indexing and vector construction before vector operations.
# local
def xar_go_prelude_vector_access(used: dict[Any, Any]) -> str:
    return xar_cge_m_prelude(
        used,
        "alAt"(
            "func alAt(v any, i int64) any {\n",
            "\tswitch x := v.(type) {\n",
            "\tcase string:\n",
            "\t\tif i < 0 { i += int64(len(x)) }\n",
            "\t\treturn int64(x[i])\n",
            "\tcase []any:\n",
            "\t\tif i < 0 { i += int64(len(x)) }\n",
            "\t\treturn x[i]\n",
            "\tcase []float64:\n",
            "\t\tif i < 0 { i += int64(len(x)) }\n",
            "\t\treturn x[i]\n",
            "\tcase []int64:\n",
            "\t\tif i < 0 { i += int64(len(x)) }\n",
            "\t\treturn x[i]\n",
            "\tcase []float32:\n",
            "\t\tif i < 0 { i += int64(len(x)) }\n",
            "\t\treturn float64(x[i])\n",
            "\tcase []int32:\n",
            "\t\tif i < 0 { i += int64(len(x)) }\n",
            "\t\treturn int64(x[i])\n",
            "\tcase []uint8:\n",
            "\t\tif i < 0 { i += int64(len(x)) }\n",
            "\t\treturn int64(x[i])\n",
            "\tdefault:\n",
            "\t\treturn nil\n",
            "\t}\n",
            "}\n"
        ),
        "alVecRef"("func alVecRef(v any, i int64) any { return alAt(v, i) }\n"),
        "alVecFromList"(
            "func alVecFromList(xs any) []any {\n",
            "\tif s, ok := xs.([]any); ok {\n",
            "\t\tout := make([]any, len(s))\n",
            "\t\tcopy(out, s)\n",
            "\t\treturn out\n",
            "\t}\n",
            "\tvar out []any\n",
            "\tfor p, ok := xs.(AlPair); ok; p, ok = xs.(AlPair) {\n",
            "\t\tout = append(out, p.Head)\n",
            "\t\txs = p.Tail\n",
            "\t}\n",
            "\treturn out\n",
            "}\n"
        )
    )

# Emit vector reduction, safe lookup, length and slicing helpers.
# local
def xar_go_prelude_vector_ops(used: dict[Any, Any]) -> str:
    return xar_cge_m_prelude(
        used,
        "alVecSum"(
            "func alVecSum(v any) any {\n",
            "\tswitch xs := v.(type) {\n",
            "\tcase []float64:\n",
            "\t\tvar s float64\n",
            "\t\tfor _, x := range xs {\n",
            "\t\t\ts += x\n",
            "\t\t}\n",
            "\t\treturn s\n",
            "\tcase []float32:\n",
            "\t\tvar s float64\n",
            "\t\tfor _, x := range xs {\n",
            "\t\t\ts += float64(x)\n",
            "\t\t}\n",
            "\t\treturn s\n",
            "\tcase []int64:\n",
            "\t\tvar s int64\n",
            "\t\tfor _, x := range xs {\n",
            "\t\t\ts += x\n",
            "\t\t}\n",
            "\t\treturn s\n",
            "\tcase []int32:\n",
            "\t\tvar s int64\n",
            "\t\tfor _, x := range xs {\n",
            "\t\t\ts += int64(x)\n",
            "\t\t}\n",
            "\t\treturn s\n",
            "\tcase []uint8:\n",
            "\t\tvar s int64\n",
            "\t\tfor _, x := range xs {\n",
            "\t\t\ts += int64(x)\n",
            "\t\t}\n",
            "\t\treturn s\n",
            "\tcase []any:\n",
            "\t\tvar sf float64\n",
            "\t\tvar si int64\n",
            "\t\tisF := false\n",
            "\t\tfor _, e := range xs {\n",
            "\t\t\tswitch n := e.(type) {\n",
            "\t\t\tcase float64:\n",
            "\t\t\t\tif !isF {\n",
            "\t\t\t\t\tsf = float64(si)\n",
            "\t\t\t\t\tisF = true\n",
            "\t\t\t\t}\n",
            "\t\t\t\tsf += n\n",
            "\t\t\tcase int64:\n",
            "\t\t\t\tif isF {\n",
            "\t\t\t\t\tsf += float64(n)\n",
            "\t\t\t\t} else {\n",
            "\t\t\t\t\tsi += n\n",
            "\t\t\t\t}\n",
            "\t\t\tcase int:\n",
            "\t\t\t\tif isF {\n",
            "\t\t\t\t\tsf += float64(n)\n",
            "\t\t\t\t} else {\n",
            "\t\t\t\t\tsi += int64(n)\n",
            "\t\t\t\t}\n",
            "\t\t\t}\n",
            "\t\t}\n",
            "\t\tif isF {\n",
            "\t\t\treturn sf\n",
            "\t\t}\n",
            "\t\treturn si\n",
            "\tdefault:\n",
            "\t\treturn int64(0)\n",
            "\t}\n",
            "}\n"
        ),
        "alVecGetOr"(
            "func alVecGetOr(v any, i any, d any) any {\n",
            "\txs, ok := v.([]any)\n",
            "\tif !ok {\n",
            "\t\tpanic(\"vec-get-or: expected vec\")\n",
            "\t}\n",
            "\tvar idx int64\n",
            "\tswitch iv := i.(type) {\n",
            "\tcase int64:\n",
            "\t\tidx = iv\n",
            "\tcase int:\n",
            "\t\tidx = int64(iv)\n",
            "\tdefault:\n",
            "\t\tpanic(\"vec-get-or: expected integer index\")\n",
            "\t}\n",
            "\tif idx < 0 {\n",
            "\t\tidx += int64(len(xs))\n",
            "\t}\n",
            "\tif idx < 0 || idx >= int64(len(xs)) {\n",
            "\t\treturn d\n",
            "\t}\n",
            "\treturn xs[idx]\n",
            "}\n"
        ),
        "alLen"(
            "func alLen(v any) int64 {\n",
            "\tswitch x := v.(type) {\n",
            "\tcase string:\n",
            "\t\treturn int64(len(x))\n",
            "\tcase []any:\n",
            "\t\treturn int64(len(x))\n",
            "\tcase []float64:\n",
            "\t\treturn int64(len(x))\n",
            "\tcase []int64:\n",
            "\t\treturn int64(len(x))\n",
            "\tcase []float32:\n",
            "\t\treturn int64(len(x))\n",
            "\tcase []int32:\n",
            "\t\treturn int64(len(x))\n",
            "\tcase []uint8:\n",
            "\t\treturn int64(len(x))\n",
            "\tcase map[any]any:\n",
            "\t\treturn int64(len(x))\n",
            "\tcase AlPair:\n",
            "\t\tvar n int64\n",
            "\t\tcur := v\n",
            "\t\tfor p, ok := cur.(AlPair); ok; p, ok = cur.(AlPair) {\n",
            "\t\t\tn++\n",
            "\t\t\tcur = p.Tail\n",
            "\t\t}\n",
            "\t\tif s, ok := cur.([]any); ok {\n",
            "\t\t\tn += int64(len(s))\n",
            "\t\t}\n",
            "\t\treturn n\n",
            "\tdefault:\n",
            "\t\treturn 0\n",
            "\t}\n",
            "}\n"
        ),
        "alSub"(
            "func alSub(s any, i, j int64) any {\n",
            "\tswitch x := s.(type) {\n",
            "\tcase string:\n",
            "\t\treturn x[i:j]\n",
            "\tcase []any:\n",
            "\t\treturn x[i:j]\n",
            "\tdefault:\n",
            "\t\treturn nil\n",
            "\t}\n",
            "}\n"
        )
    )

# Emit conversions, list/map operations and control helpers.
# local
def xar_go_prelude_runtime(used: dict[Any, Any]) -> str:
    return xar_cge_m_prelude(
        used,
        "alInt"(
            "func alInt(x any) int64 {\n",
            "\tswitch v := x.(type) {\n",
            "\tcase int64:\n",
            "\t\treturn v\n",
            "\tcase int:\n",
            "\t\treturn int64(v)\n",
            "\tcase float64:\n",
            "\t\treturn int64(v)\n",
            "\tcase string:\n",
            "\t\tvar n int64\n",
            "\t\tneg := false\n",
            "\t\ti := 0\n",
            "\t\tif i < len(v) && v[i] == '-' { neg = true; i++ }\n",
            "\t\tfor ; i < len(v) && v[i] >= '0' && v[i] <= '9'; i++ { n = n*10 + int64(v[i]-'0') }\n",
            "\t\tif neg { return -n }\n",
            "\t\treturn n\n",
            "\tdefault:\n",
            "\t\treturn 0\n",
            "\t}\n",
            "}\n"
        ),
        "alStr"(
            "func alStr(x any) string {\n",
            "\tswitch v := x.(type) {\n",
            "\tcase string:\n",
            "\t\treturn v\n",
            "\tcase int64:\n",
            "\t\tif v == 0 { return \"0\" }\n",
            "\t\tneg := v < 0\n",
            "\t\tvar u uint64\n",
            "\t\tif neg { u = uint64(-v) } else { u = uint64(v) }\n",
            "\t\tvar buf [20]byte\n",
            "\t\ti := len(buf)\n",
            "\t\tfor u > 0 { i--; buf[i] = byte('0' + u%10); u /= 10 }\n",
            "\t\tif neg { i--; buf[i] = '-' }\n",
            "\t\treturn string(buf[i:])\n",
            "\tcase int:\n",
            "\t\treturn alStr(int64(v))\n",
            "\tcase bool:\n",
            "\t\tif v { return \"t\" }\n",
            "\t\treturn \"nil\"\n",
            "\tcase nil:\n",
            "\t\treturn \"nil\"\n",
            "\tdefault:\n",
            "\t\treturn \"\"\n",
            "\t}\n",
            "}\n"
        ),
        "alCat"("func alCat(parts ...any) string { out := \"\"; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }\n"),
        "alCons"("func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }\n"),
        "alHead"("func alHead(x any) any { return x.(AlPair).Head }\n"),
        "alListHeadOr"(
            "func alListHeadOr(xs any, d any) any {\n",
            "\tif xs == nil {\n",
            "\t\treturn d\n",
            "\t}\n",
            "\tswitch v := xs.(type) {\n",
            "\tcase AlPair:\n",
            "\t\treturn v.Head\n",
            "\tcase []any:\n",
            "\t\tif len(v) == 0 {\n",
            "\t\t\treturn d\n",
            "\t\t}\n",
            "\t\treturn v[0]\n",
            "\tdefault:\n",
            "\t\tpanic(\"list-head-or: expected list\")\n",
            "\t}\n",
            "}\n"
        ),
        "alTail"("func alTail(x any) any { return x.(AlPair).Tail }\n"),
        "alIsPair"("func alIsPair(x any) bool { _, ok := x.(AlPair); return ok }\n"),
        "alIsVec"("func alIsVec(x any) bool { _, ok := x.([]any); return ok }\n"),
        "alList"("func alList(xs ...any) []any { return xs }\n"),
        "alGet"("func alGet(m any, k any) any { if mp, ok := m.(map[any]any); ok { return mp[k] }; panic(\"get: expected map[any]any\") }\n"),
        "alMapGetOr"(
            "func alMapGetOr(m any, k any, d any) any {\n",
            "\tmp, ok := m.(map[any]any)\n",
            "\tif !ok {\n",
            "\t\tpanic(\"map-get-or: expected map\")\n",
            "\t}\n",
            "\tif v, found := mp[k]; found {\n",
            "\t\treturn v\n",
            "\t}\n",
            "\treturn d\n",
            "}\n"
        ),
        "alMapFold"(
            "func alMapFold[A any, K comparable, V any](fn func(A, K, V) A, init A, m map[K]V) A {\n",
            "\tacc := init\n",
            "\tfor k, v := range m {\n",
            "\t\tacc = fn(acc, k, v)\n",
            "\t}\n",
            "\treturn acc\n",
            "}\n"
        ),
        "alPut"(
            "func alPut(m any, k, v any) any {\n",
            "\tif mp, ok := m.(map[any]any); ok {\n",
            "\t\tout := make(map[any]any, len(mp)+1)\n",
            "\t\tfor mk, mv := range mp { out[mk] = mv }\n",
            "\t\tout[k] = v\n",
            "\t\treturn out\n",
            "\t}\n",
            "\treturn m\n",
            "}\n"
        ),
        "alHas"("func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic(\"map-has: expected map\") }\n"),
        "alDel"(
            "func alDel(m any, k any) map[any]any {\n",
            "\tmp, ok := m.(map[any]any)\n",
            "\tif !ok { panic(\"map-del: expected map\") }\n",
            "\tout := make(map[any]any, len(mp))\n",
            "\tfor mk, mv := range mp { if mk != k { out[mk] = mv } }\n",
            "\treturn out\n",
            "}\n"
        ),
        "alApply"("func alApply(fn any, args any) any { _ = args; return fn }\n"),
        "alAssert"("func alAssert(ok bool, kind string) { if !ok { panic(kind + \" contract failed\") } }\n"),
        "alBigInt"("func alBigInt(s string) any { panic(\"Alien integer literal \" + s + \" exceeds the Go view's 64-bit range\") }\n"),
        "alNaN"("func alNaN() float64 { var z float64; return z / z }\n"),
        "alInf"("func alInf(sign float64) float64 { var z float64; return sign / z }\n"),
        "alNegZero"("func alNegZero() float64 { var z float64; return -z }\n"),
        "alCatchReturn"(
            "func alCatchReturn(fn func() any) (res any) {\n",
            "\tdefer func() {\n",
            "\t\tif r := recover(); r != nil {\n",
            "\t\t\tres = r\n",
            "\t\t}\n",
            "\t}()\n",
            "\treturn fn()\n",
            "}\n"
        ),
        "alReturnVal"("func alReturnVal(v any) any { panic(v) }\n"),
        "alFuture"("func alFuture(fn func() any) chan any { ch := make(chan any, 1); go func() { ch <- fn() }(); return ch }\n"),
        "alForce"("func alForce(ch chan any) any { return <-ch }\n"),
        "alRecv"("func alRecv() any { return nil }\n"),
        "alRecvTimeout"("func alRecvTimeout(ms int64) any { _ = ms; return nil }\n"),
        "alQuasiquote"("func alQuasiquote(x any) any { return x }\n"),
        "alUnquote"("func alUnquote(x any) any { return x }\n"),
        "alUnquoteSplice"("func alUnquoteSplice(x any) any { return x }\n"),
        "alValues"("func alValues(xs ...any) []any { return xs }\n")
    )

# Emit selected Go helpers in declaration dependency order.
def xar_go_prelude_code(used):
    return (xar_go_prelude_values(used) + xar_go_prelude_vector_access(used) + xar_go_prelude_vector_ops(used) + xar_go_prelude_runtime(used) + xar_go_fpx_prelude(used) + xar_t15_go_prelude_narrow(used))

# Emit native binary64 FMA, exact binary32 FMA via round-to-odd, and binary16 bit converters.
# local
def xar_go_fpx_prelude(used: dict[Any, Any]) -> str:
    return xar_cge_m_prelude(
        used,
        "alF64Fma"("func alF64Fma(a, b, c float64) float64 { return alMath.FMA(a, b, c) }\n"),
        "alF64Floor"("func alF64Floor(x float64) float64 { return alMath.Floor(x) }\n"),
        "alF64Ceil"("func alF64Ceil(x float64) float64 { return alMath.Ceil(x) }\n"),
        "alF64Trunc"("func alF64Trunc(x float64) float64 { return alMath.Trunc(x) }\n"),
        "alF32Fma"(
            "func alF32Fma(a, b, c float64) float64 {\n",
            "\ta, b, c = float64(float32(a)), float64(float32(b)), float64(float32(c))\n",
            "\tp := a * b // The binary32 product is exact in binary64.\n",
            "\tif alMath.Abs(p) < alMath.Abs(c) { p, c = c, p }\n",
            "\ts := p + c\n",
            "\tif alMath.IsInf(s, 0) || alMath.IsNaN(s) { return s }\n",
            "\terr := c - (s - p) // FastTwoSum residual.\n",
            "\tif err != 0 && alMath.Float64bits(s)&1 == 0 { s = alMath.Nextafter(s, alMath.Copysign(alMath.Inf(1), err)) }\n",
            "\treturn float64(float32(s)) // Round-to-odd above prevents double rounding.\n}\n"
        ),
        "alF16Widen"(
            "func alF16Widen(h int64) float64 {\n",
            "\tsign, exp, frac := (uint64(h)&0x8000)<<48, (uint64(h)>>10)&31, uint64(h)&1023\n",
            "\tif exp == 0 { return alMath.Float64frombits(sign | alMath.Float64bits(float64(frac) * 0x1p-24)) }\n",
            "\tif exp == 31 {\n",
            "\t\texp = 2047\n",
            "\t\tif frac != 0 { frac |= 512 } // Quiet, preserving sign and payload.\n",
            "\t} else { exp += 1008 }\n",
            "\treturn alMath.Float64frombits(sign | exp<<52 | frac<<42)\n}\n"
        ),
        "alF16Narrow"(
            "func alF16Narrow(x float64) int64 {\n",
            "\tbits := alMath.Float32bits(float32(x))\n",
            "\tsign, exp, frac := (bits>>16)&0x8000, (bits>>23)&255, bits&0x7fffff\n",
            "\tif exp == 255 && frac != 0 { return 0x7e00 }\n",
            "\tif exp >= 143 { return int64(sign | 0x7c00) }\n",
            "\tif exp < 102 { return int64(sign) }\n",
            "\tvar base, shift, mant uint32 = 0, 126 - exp, frac | 0x800000\n",
            "\tif exp >= 113 { base, shift, mant = (exp-112)<<10, 13, frac }\n",
            "\t// Add half minus one, plus the retained bit for ties-to-even.\n",
            "\trounded := (mant + ((1<<(shift-1))-1) + ((mant>>shift)&1)) >> shift\n",
            "\treturn int64(sign | (base + rounded))\n}\n"
        )
    )

# Scan rendered Go body text for referenced helpers and types before emitting the selective prelude.
def xar_go_render_prelude(body):
    names = xar_helpers_used_loop(xar_go_helper_names(), body, None)
    u0 = xar_list_to_set(names)
    u0b = (map_put(u0, "alNarrow", True) if al_truthy(xar_str_contains_p(body, "alNarrow[")) else u0)
    u1 = (map_put(u0b, "alTruthy", True) if (("alAnd" in u0b) or ("alOr" in u0b)) else u0b)
    u2 = (map_put(u1, "alAt", True) if ("alVecRef" in u1) else u1)
    u2b = (map_put(u2, "alEq", True) if ("alEqual" in u2) else u2)
    u3 = (map_put(u2b, "AlSym", True) if al_truthy(xar_str_contains_p(body, "AlSym")) else u2b)
    u4 = (map_put(u3, "AlPid", True) if al_truthy(xar_str_contains_p(body, "AlPid")) else u3)
    u5 = (
        map_put(u4, "AlPair", True)
        if (al_truthy(xar_str_contains_p(body, "AlPair")) or
            ("alListHeadOr" in u4) or
            ("alVecFromList" in u4) or
            ("alLen" in u4) or
            ("alEqual" in u4))
        else u4
    )
    t21 = xar_t21_go_prelude(body)
    if (al_num_eq(al_len(map_keys(u5)), 0) and al_num_eq(al_len(t21), 0)):
        return ""
    else:
        return ("// Alien semantics helpers used below\n" + xar_go_prelude_code(u5) + t21 + "\n")

# Emit the Go view summary header comment, optional effect list, and `package <name>` declaration.
def xar_go_render_banner(stats, pkg_name):
    df = al_at(stats, 0)
    st = al_at(stats, 1)
    ef = al_at(stats, 2)
    head_2 = ("// [Alien pure view (go) | " + str(df) + " fns, " + str(st) + " structs | " + str(ef) + " effectful]\n")
    eff = xar_format_effects(stats)
    eff_line = ("" if (eff is None) else ("// effects: " + eff + "\n"))
    return (head_2 + eff_line + "package " + pkg_name + "\n\n")

# Extract raw parameter type annotations (or nil for untyped params) from a Go function parameter list.
def xar_go_extract_param_tys(ps, stbl, acc):
    if (not pairp(ps)):
        return reverse(acc)
    elif (symbolp(head(ps)) and al_equal(string_downcase(str(head(ps))), "&rest")):
        if pairp(tail(ps)):
            _sym, has_ty, ty, _hp, _pred = xar_split_typed_param(head(tail(ps)))
            return reverse(cons((xar_rest_elem_ty(ty, None, stbl) if al_truthy(has_ty) else None), acc))
        else:
            return reverse(acc)
    else:
        _sym, has_ty, ty, _hp, _pred = xar_split_typed_param(head(ps))
        return xar_go_extract_param_tys(tail(ps), stbl, cons((ty if al_truthy(has_ty) else None), acc))

# Record Go generic-ADT parent links and colliding multi-variant `<Name>Variant` renames for every
# variant of a `(data ...)` declaration in `stbl`.
def xar_go_prescan_data_variants(vs, mod_pfx, tlow, tname, is_multi, is_gen, menv, kw, stbl):
    if (not pairp(vs)):
        return stbl
    else:
        v = head(vs)
        vraw = (str(head(v)) if pairp(v) else str(v))
        vlow = string_downcase(vraw)
        vkey = (vlow if (mod_pfx is None) else (mod_pfx + "/" + vlow))
        vname = xar_go_lookup_pascal(vraw, menv, stbl, kw)
        same = (al_equal(tlow, vlow) or al_equal(tname, vname))
        s1 = (map_put(stbl, ("__go_single___adt_" + vkey), True) if (al_truthy(same) and (not al_truthy(is_multi))) else (map_put(stbl, ("__go_vrename___adt_" + vkey), (vname + "Variant")) if (al_truthy(same) and al_truthy(is_multi)) else stbl))
        s2 = (map_put(s1, ("__go_vgeneric___adt_" + vkey), tname) if al_truthy(is_gen) else s1)
        return xar_go_prescan_data_variants(tail(vs), mod_pfx, tlow, tname, is_multi, is_gen, menv, kw, s2)

# Prescan Go single-variant and multi-variant same-name ADTs, generic ADT variant links, and function
# parameter type lists into `stbl` so constructors and matches emit `go vet`-clean Go code.
def xar_go_prescan_extras(forms, mod_pfx, kw, stbl):
    if (forms is None):
        return stbl
    else:
        f = head(forms)
        rem = tail(forms)
        if (not (pairp(f) and symbolp(head(f)))):
            return xar_go_prescan_extras(rem, mod_pfx, kw, stbl)
        else:
            hn = str(head(f))
            flen = xar_proper_list_len(f)
            if (al_equal(hn, "module") and (flen >= 2) and symbolp(head(tail(f)))):
                mpfx = string_downcase(str(head(tail(f))))
                s1 = xar_go_prescan_extras(tail(tail(f)), mpfx, kw, stbl)
                return xar_go_prescan_extras(rem, mod_pfx, kw, s1)
            elif (al_equal(hn, "data") and
                (flen >= 3) and
                (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
                _tsym, traw, tps = xar_split_type_hdr(head(tail(f)))
                vs = tail(tail(f))
                tlow = string_downcase(traw)
                menv = xar_env_with_mod(xar_go_env_empty(stbl), mod_pfx, {}, {})
                tname = xar_go_lookup_pascal(traw, menv, stbl, kw)
                is_multi = (pairp(vs) and pairp(tail(vs)))
                is_gen = al_bool((not (tps is None)))
                s1 = xar_go_prescan_data_variants(vs, mod_pfx, tlow, tname, is_multi, is_gen, menv, kw, stbl)
                return xar_go_prescan_extras(rem, mod_pfx, kw, s1)
            elif ((flen >= 3) and
                (al_equal(hn, "def") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun-local")) and
                al_truthy(xar_fn_hdr_p(head(tail(f))))):
                _fsym, fraw, _tps = xar_split_fn_hdr(head(tail(f)))
                params = head(tail(tail(f)))
                ptys = (xar_go_extract_param_tys(params, stbl, None) if pairp(params) else None)
                flow = string_downcase(fraw)
                fkey = (flow if (mod_pfx is None) else (mod_pfx + "/" + flow))
                wcs = xar_t15_where(head(tail(f)))
                s0 = (stbl if (ptys is None) else map_put(stbl, ("__go_fn_ptys_" + fkey), ptys))
                s1 = (s0 if (wcs is None) else map_put(s0, ("__go_fn_where_" + fkey), wcs))
                return xar_go_prescan_extras(rem, mod_pfx, kw, s1)
            else:
                return xar_go_prescan_extras(rem, mod_pfx, kw, stbl)

# Full Go rendering pipeline combining the Wave-T11 preparation, prescan, injective mangling, sole-module package
# detection, selective prelude, the checked exact-numeric preamble, and UTF-8 sanitization.
def xar_render_go_program_full(forms0, annotate, cases, docs):
    r = (
        lambda forms, info:
            (
                lambda stats:
                    (
                        lambda kw:
                            (
                                lambda sole_mod:
                                    (
                                        lambda pkg_name:
                                            (
                                                lambda stbl0:
                                                    (
                                                        lambda stbl1:
                                                            (
                                                                lambda stbl:
                                                                    (
                                                                        lambda banner:
                                                                            (
                                                                                lambda env0:
                                                                                    (
                                                                                        lambda body:
                                                                                            (
                                                                                                lambda prelude:
                                                                                                    (
                                                                                                        lambda numpre:
                                                                                                            (
                                                                                                                lambda out:
                                                                                                                    [out, al_at(stats, 0), al_at(stats, 1), al_at(stats, 2), xar_count_lines(out)]
                                                                                                            )(xar_go_fix_utf8(
                                                                                                                    (
                                                                                                                        banner
                                                                                                                        if al_num_eq(al_len(body), 0)
                                                                                                                        else (banner + ("import alMath \"math\"\n\n" if al_truthy(xar_str_contains_p(prelude, "alMath.")) else "") + prelude + numpre + body)
                                                                                                                    )
                                                                                                                ))
                                                                                                    )(xar_t11_num_prelude("go", stbl))
                                                                                            )(xar_go_render_prelude(body))
                                                                                    )(xar_go_render_top_loop(forms, stbl, annotate, env0, docs, "t:", 0, None))
                                                                            )(xar_go_env_seed_top_defs(forms, xar_go_env_empty(stbl), stbl))
                                                                    )(xar_go_render_banner(stats, pkg_name))
                                                            )(xar_go_prescan_extras(forms, None, kw, stbl1))
                                                    )((stbl0 if (sole_mod is None) else map_put(stbl0, "__go_sole_mod", sole_mod)))
                                            )(xar_t11_stbl(xar_fix_pascal_collisions(map_put(al_at(stats, 7), "__kw_go", kw)), info, "go"))
                                    )(xar_go_pkg_name(sole_mod, kw))
                            )(xar_go_detect_sole_mod(forms))
                    )(xar_go_build_mangle(forms, al_at(stats, 7)))
            )(xar_prescan_with_cases(forms, cases))
    )(*(xar_t11_prepare(forms0, "go")))
    return (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3), al_at(r, 4))

# Render an Alien file to Go using raw source text to preserve declaration casing and `;;` docblocks.
def xar_render_go_program_src(src, forms, annotate):
    return xar_render_go_program_full(forms, annotate, xar_scan_decl_cases(src), xar_scan_docblocks(src))

