# [Alien pure view (python) | 89 fns, 0 structs | 0 effectful]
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

# Emit a rendered Swift expression as a `return` statement in return mode or a bare statement in void mode (eliding bare `nil`).
# local
def xar_sw_emit_ret_str(s: str, mode: str, lvl: int) -> str:
    pad = xar_sw_indent(lvl)
    s2 = xar_indent_cont(s, pad)
    if (al_equal(mode, "void") and al_equal(s, "nil")):
        return ""
    elif al_equal(mode, "void"):
        return (pad + s2 + "\n")
    else:
        return (pad + "return " + s2 + "\n")

# Ensure a Swift `case:` / `default:` arm body contains at least one executable statement (emitting `break` if empty).
# local
def xar_sw_nonempty_case_body(bstr: str, lvl: int) -> str:
    if al_num_eq(al_len(bstr), 0):
        return (xar_sw_indent(lvl) + "break\n")
    else:
        return bstr

# Emit a fallback statement for empty return-mode blocks (`return nil` or `fatalError`), or empty in void mode.
# local
def xar_sw_emit_pass(mode: str, lvl: int) -> str:
    if al_equal(mode, "void"):
        return ""
    elif al_equal(mode, "ret-typed"):
        return (xar_sw_indent(lvl) + "fatalError(\"non-exhaustive\")\n")
    else:
        return (xar_sw_indent(lvl) + "return nil\n")

# Format a single Swift local `let` or mutable `var` binding line, using `_ =` for wildcards and optional `: Type`.
# local
def xar_sw_emit_let_line(nm: str, rstr: str, ty_s, is_mut: bool, is_u: bool, pad: str) -> str:
    r2 = xar_indent_cont(rstr, pad)
    kw = ("var " if al_truthy(is_mut) else "let ")
    ucmt = (" // !unique" if al_truthy(is_u) else "")
    if al_equal(nm, "_"):
        return (pad + "_ = " + r2 + ucmt + "\n")
    elif (not (ty_s is None)):
        return (pad + kw + nm + ": " + ty_s + " = " + r2 + ucmt + "\n")
    else:
        return (pad + kw + nm + " = " + r2 + ucmt + "\n")

# Evaluate parallel `let`/`par-let` RHS expressions in the outer scope before allocating fresh Swift names.
# local
def xar_sw_let_prep_loop(bnds, body, outer_env, env, stbl, acc):
    if (bnds is None):
        return (reverse(acc), env, stbl)
    else:
        b = head(bnds)
        lhs = (head(b) if pairp(b) else b)
        rhs = (head(tail(b)) if (pairp(b) and pairp(tail(b))) else None)
        rstr = xar_sw_render_expr(rhs, outer_env, stbl)
        sym_2, has_ty, ty = xar_split_let_lhs(lhs)
        nm, env2 = xar_sw_env_alloc_wild(sym_2, env)
        ty_s = (xar_sw_render_type(ty, xar_env_kw(env), outer_env, stbl) if al_truthy(has_ty) else None)
        is_mut = xar_sk_sym_mut_p(sym_2, body, "__sw_muts", stbl)
        is_u = (xar_ty_is_unique_p(ty) if al_truthy(has_ty) else None)
        stbl2 = xar_t15_sk_bind_var_ty(stbl, sym_2, has_ty, ty, rhs)
        return xar_sw_let_prep_loop(tail(bnds), body, outer_env, env2, stbl2, cons([nm, rstr, ty_s, is_mut, is_u], acc))

# Emit prepared Swift `let`/`var` declarations at the requested indentation level.
# local
def xar_sw_emit_let_bnds(pbnds, lvl: int, acc) -> str:
    if (pbnds is None):
        return bytes_concat(reverse(acc))
    else:
        b = head(pbnds)
        line = xar_sw_emit_let_line(al_at(b, 0), al_at(b, 1), al_at(b, 2), al_at(b, 3), al_at(b, 4), xar_sw_indent(lvl))
        return xar_sw_emit_let_bnds(tail(pbnds), lvl, cons(line, acc))

# Emit sequential `let*` bindings in Swift, extending scope after each binding.
# local
def xar_sw_letstar_emit_loop(bnds, body, lvl: int, env, stbl, acc):
    if (bnds is None):
        return (env, stbl, bytes_concat(reverse(acc)))
    else:
        b = head(bnds)
        lhs = (head(b) if pairp(b) else b)
        rhs = (head(tail(b)) if (pairp(b) and pairp(tail(b))) else None)
        rstr = xar_sw_render_expr(rhs, env, stbl)
        sym_2, has_ty, ty = xar_split_let_lhs(lhs)
        ty_s = (xar_sw_render_type(ty, xar_env_kw(env), env, stbl) if al_truthy(has_ty) else None)
        is_mut = xar_sk_sym_mut_p(sym_2, cons(tail(bnds), body), "__sw_muts", stbl)
        is_u = (xar_ty_is_unique_p(ty) if al_truthy(has_ty) else None)
        stbl2 = xar_t15_sk_bind_var_ty(stbl, sym_2, has_ty, ty, rhs)
        nm, env2 = xar_sw_env_alloc_wild(sym_2, env)
        line = xar_sw_emit_let_line(nm, rstr, ty_s, is_mut, is_u, xar_sw_indent(lvl))
        return xar_sw_letstar_emit_loop(tail(bnds), body, lvl, env2, stbl2, cons(line, acc))

# Check whether any `mv-let`/`bind` target symbol is mutated by `setq` inside `body`.
# local
def xar_sw_mvlet_any_mut_p(vars, body, stbl) -> bool:
    if (vars is None):
        return None
    else:
        sym_2, _ht, _ty = xar_split_let_lhs(head(vars))
        if al_truthy(xar_sk_sym_mut_p(sym_2, body, "__sw_muts", stbl)):
            return True
        else:
            return xar_sw_mvlet_any_mut_p(tail(vars), body, stbl)

# Allocate Swift local variable names for `mv-let`/`bind` tuple destructuring.
# local
def xar_sw_mvlet_bind_loop(vars, env, acc):
    if (vars is None):
        return (reverse(acc), env)
    else:
        sym_2, _ht, _ty = xar_split_let_lhs(head(vars))
        nm, env2 = xar_sw_env_alloc_wild(sym_2, env)
        return xar_sw_mvlet_bind_loop(tail(vars), env2, cons(nm, acc))

# Emit a Swift tuple destructuring `let (a, b) = ...` (or `var` when mutated) for `mv-let`/`bind`.
# local
def xar_sw_emit_mvlet(vars, prod, body, lvl: int, env, stbl):
    pad = xar_sw_indent(lvl)
    if ((vars is None) or (not al_truthy(xar_proper_list_p(vars)))):
        return (env, xar_sw_emit_ret_str(xar_sw_render_expr(prod, env, stbl), "void", lvl))
    else:
        nms, env2 = xar_sw_mvlet_bind_loop(vars, env, None)
        rhs = xar_indent_cont(xar_sw_render_expr(prod, env, stbl), pad)
        kw = ("var " if al_truthy(xar_sw_mvlet_any_mut_p(vars, body, stbl)) else "let ")
        lhs = (head(nms) if (tail(nms) is None) else ("(" + string_join(nms, ", ") + ")"))
        return (env2, (pad + kw + lhs + " = " + rhs + "\n"))

# Tail-recursively render arbitrarily deep nested Swift `if`/`cond` statements in O(1) stack and O(N) time.
# local
def xar_sw_ifcond_loop(work, mode: str, env, stbl, acc) -> str:
    if (work is None):
        return bytes_concat(reverse(acc))
    else:
        fr = head(work)
        rem = tail(work)
        tag = al_at(fr, 0)
        if al_eq(tag, sym("raw")):
            return xar_sw_ifcond_loop(rem, mode, env, stbl, cons(al_at(fr, 1), acc))
        elif al_eq(tag, sym("stmts")):
            return xar_sw_ifcond_loop(rem, mode, env, stbl, cons(xar_sw_render_stmts(al_at(fr, 1), mode, al_at(fr, 2), env, stbl, None), acc))
        elif al_eq(tag, sym("stmt")):
            e = al_at(fr, 1)
            lvl = al_at(fr, 2)
            ip = xar_if_parts(e)
            if (not (ip is None)):
                return xar_sw_ifcond_loop(cons([sym("if-chain"), al_at(ip, 0), al_at(ip, 1), al_at(ip, 2), lvl, True], rem), mode, env, stbl, acc)
            elif (pairp(e) and symbolp(head(e)) and al_eq(head(e), sym("cond"))):
                return xar_sw_ifcond_loop(cons([sym("cond-chain"), tail(e), lvl, True], rem), mode, env, stbl, acc)
            else:
                return xar_sw_ifcond_loop(rem, mode, env, stbl, cons(xar_sw_render_stmts([e], mode, lvl, env, stbl, None), acc))
        elif al_eq(tag, sym("if-chain")):
            tst = al_at(fr, 1)
            thn = al_at(fr, 2)
            els = al_at(fr, 3)
            lvl = al_at(fr, 4)
            is_first = al_at(fr, 5)
            pad = xar_sw_indent(lvl)
            cstr = xar_indent_cont(xar_sw_render_cond(tst, env, stbl), pad)
            hdr = (pad + ("if " if al_truthy(is_first) else "} else if ") + cstr + " {\n")
            eip = xar_if_parts(els)
            after = (cons([sym("if-chain"), al_at(eip, 0), al_at(eip, 1), al_at(eip, 2), lvl, None], rem) if (not (eip is None)) else (cons([sym("raw"), (pad + "}\n")], rem) if ((els is None) and al_equal(mode, "void")) else cons(
                [sym("raw"), (pad + "} else {\n")],
                cons([sym("stmt"), els, al_wrap((lvl + 1))], cons([sym("raw"), (pad + "}\n")], rem))
            )))
            return xar_sw_ifcond_loop(cons([sym("stmt"), thn, al_wrap((lvl + 1))], after), mode, env, stbl, cons(hdr, acc))
        else:
            clauses = al_at(fr, 1)
            lvl = al_at(fr, 2)
            is_first = al_at(fr, 3)
            if (not pairp(clauses)):
                tail_2 = ((
                    lambda pad:
                        (
                            xar_sw_emit_pass(mode, lvl)
                            if al_truthy(is_first)
                            else (pad + "} else {\n" + xar_sw_emit_pass(mode, al_wrap((lvl + 1))) + pad + "}\n")
                        )
                )(xar_sw_indent(lvl)) if (not al_equal(mode, "void")) else ("" if al_truthy(is_first) else (xar_sw_indent(lvl) + "}\n")))
                return xar_sw_ifcond_loop(rem, mode, env, stbl, (acc if al_num_eq(al_len(tail_2), 0) else cons(tail_2, acc)))
            else:
                cl = head(clauses)
                crem = tail(clauses)
                if (not pairp(cl)):
                    return xar_sw_ifcond_loop(cons([sym("cond-chain"), crem, lvl, is_first], rem), mode, env, stbl, acc)
                else:
                    tst = head(cl)
                    body = ([tst] if (tail(cl) is None) else tail(cl))
                    is_else = (
                        (al_eq(tst, True) and al_bool((xar_env_rmap(env).get("t") is None))) or
                        (pairp(tst) and (al_eq(head(tst), sym("quote")) and al_eq(head(tail(tst)), True)))
                    )
                    pad = xar_sw_indent(lvl)
                    if al_truthy(is_else):
                        if al_truthy(is_first):
                            return xar_sw_ifcond_loop(xar_ifcond_push_body(body, lvl, rem), mode, env, stbl, acc)
                        else:
                            return xar_sw_ifcond_loop(xar_ifcond_push_body(body, al_wrap((lvl + 1)), cons([sym("raw"), (pad + "}\n")], rem)), mode, env, stbl, cons((pad + "} else {\n"), acc))
                    else:
                        cstr = xar_indent_cont(xar_sw_render_cond(tst, env, stbl), pad)
                        hdr = (pad + ("if " if al_truthy(is_first) else "} else if ") + cstr + " {\n")
                        return xar_sw_ifcond_loop(xar_ifcond_push_body(body, al_wrap((lvl + 1)), cons([sym("cond-chain"), crem, lvl, None], rem)), mode, env, stbl, cons(hdr, acc))

# Render nested `(if ...)` trees as flat Swift `if` / `else if` / `else` chains.
# local
def xar_sw_render_if_chain(tst, thn, els, mode: str, lvl: int, env, stbl, is_first: bool, acc) -> str:
    return xar_sw_ifcond_loop([[sym("if-chain"), tst, thn, els, lvl, is_first]], mode, env, stbl, acc)

# Render `(cond ...)` clauses as Swift `if` / `else if` / `else` statements.
# local
def xar_sw_render_cond_chain(clauses, mode: str, lvl: int, env, stbl, is_first: bool, acc) -> str:
    return xar_sw_ifcond_loop([[sym("cond-chain"), clauses, lvl, is_first]], mode, env, stbl, acc)

# Render a list of `(case ...)` datum keys as comma-separated Swift `case` literals.
# local
def xar_sw_case_keys_list(ks, acc) -> str:
    if (not pairp(ks)):
        return string_join(reverse(acc), ", ")
    else:
        return xar_sw_case_keys_list(tail(ks), cons(xar_sw_render_quote(head(ks)), acc))

# Emit Swift `switch` `case`/`default` arms for `(case ...)`, filling a `default:` arm for exhaustiveness.
# local
def xar_sw_render_case_clauses(clauses, mode: str, lvl: int, env, stbl, has_def: bool, acc) -> str:
    if (not pairp(clauses)):
        pad = xar_sw_indent(lvl)
        acc2 = (
            acc
            if al_truthy(has_def)
            else cons(
                (pad + "default:\n" + (
                    (xar_sw_indent(al_wrap((lvl + 1))) + "break\n")
                    if al_equal(mode, "void")
                    else xar_sw_emit_pass(mode, al_wrap((lvl + 1)))
                )),
                acc
            )
        )
        return bytes_concat(reverse(acc2))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_sw_render_case_clauses(rem, mode, lvl, env, stbl, has_def, acc)
        else:
            kpat = head(cl)
            body = ([None] if (tail(cl) is None) else tail(cl))
            is_else = xar_case_default_p(kpat)
            pad = xar_sw_indent(lvl)
            keys = (None if al_truthy(is_else) else xar_case_keys(kpat))
            if ((not al_truthy(is_else)) and (keys is None)):
                return xar_sw_render_case_clauses(rem, mode, lvl, env, stbl, has_def, acc)
            elif (al_truthy(is_else) and al_truthy(has_def)):
                return xar_sw_render_case_clauses(None, mode, lvl, env, stbl, has_def, acc)
            else:
                lbl = (
                    (pad + "default:\n")
                    if al_truthy(is_else)
                    else (pad + "case " + xar_sw_case_keys_list(keys, None) + ":\n")
                )
                bstr = xar_sw_nonempty_case_body(xar_sw_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, None), al_wrap((lvl + 1)))
                return xar_sw_render_case_clauses((None if al_truthy(is_else) else rem), mode, lvl, env, stbl, (has_def if al_truthy(has_def) else is_else), cons(bstr, cons(lbl, acc)))

# Render `(case key ...)` as a native Swift `switch key { ... }` statement.
# local
def xar_sw_render_case_stmt(key, clauses, mode: str, lvl: int, env, stbl) -> str:
    pad = xar_sw_indent(lvl)
    kstr = xar_indent_cont(xar_sw_render_expr(key, env, stbl), pad)
    return (pad + "switch " + kstr + " {\n" + xar_sw_render_case_clauses(clauses, mode, lvl, env, stbl, None, None) + pad + "}\n")

# Check whether a single pattern is valid inside a Swift `switch` `case` (`allow-or` permits top-level `or` only).
# local
def xar_sw_switch_pat_p(pat, env, stbl, allow_or: bool) -> bool:
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or f64p(pat) or stringp(pat)):
        return True
    elif symbolp(pat):
        return True
    elif (not pairp(pat)):
        return None
    elif (symbolp(head(pat)) and al_eq(head(pat), sym("quote"))):
        return True
    elif (al_truthy(allow_or) and
        symbolp(head(pat)) and
        al_eq(head(pat), sym("or")) and
        al_truthy(xar_proper_list_p(tail(pat)))):
        return xar_all_p(tail(pat), (lambda p: xar_sw_switch_pat_p(p, env, stbl, None)))
    elif (symbolp(head(pat)) and
        al_truthy(xar_proper_list_p(tail(pat))) and
        (not (xar_sw_prescan_lookup("__sw_adts", str(head(pat)), env, stbl) is None))):
        return xar_all_p(tail(pat), (lambda p: xar_sw_switch_pat_p(p, env, stbl, None)))
    else:
        return None

# Check whether every clause in a `(match ...)` is compatible with native Swift `switch` syntax.
# local
def xar_sw_switch_clauses_p(clauses, env, stbl) -> bool:
    if (clauses is None):
        return True
    elif (not pairp(clauses)):
        return None
    else:
        cl = head(clauses)
        if (not pairp(cl)):
            return xar_sw_switch_clauses_p(tail(clauses), env, stbl)
        else:
            pat, _hg, _g, _b = xar_split_match_clause(cl)
            if al_truthy(xar_sw_switch_pat_p(pat, env, stbl, True)):
                return xar_sw_switch_clauses_p(tail(clauses), env, stbl)
            else:
                return None

# Record unguarded ADT variants covered by one pattern (including `or` alternatives) using bare lowercase names.
# local
def xar_sw_collect_pat_adt(pat, env, stbl, owner_key, seen):
    if (pairp(pat) and symbolp(head(pat)) and al_eq(head(pat), sym("or"))):
        return xar_sw_collect_pat_adt_list(tail(pat), env, stbl, owner_key, seen)
    else:
        vraw = (str(pat) if symbolp(pat) else (str(head(pat)) if (pairp(pat) and
            symbolp(head(pat)) and
            al_truthy(xar_proper_list_p(tail(pat))) and
            al_truthy(xar_all_p(
                tail(pat),
                (lambda a: (
                    symbolp(a) and
                    (
                        al_bool((not al_equal(str(a), "nil"))) and
                        (
                            al_bool((not al_equal(str(a), "t"))) and
                            al_bool((xar_sw_prescan_lookup("__sw_adts", str(a), env, stbl) is None))
                        )
                    )
                ))
            ))) else None))
        vinfo = (None if (vraw is None) else xar_sw_prescan_lookup("__sw_adts", vraw, env, stbl))
        if (vinfo is None):
            return (owner_key, seen)
        else:
            ok2 = (al_at(vinfo, 4) if (owner_key is None) else owner_key)
            if (not al_equal(ok2, al_at(vinfo, 4))):
                return (owner_key, seen)
            else:
                _tm, mem = xar_resolve_mod_sym(vraw, None, env, stbl)
                bare = (vraw if (mem is None) else mem)
                return (ok2, map_put(seen, string_downcase(bare), True))

# Fold `xar-sw-collect-pat-adt` across the alternatives of an unguarded `(or ...)` pattern.
# local
def xar_sw_collect_pat_adt_list(pats, env, stbl, owner_key, seen):
    if (not pairp(pats)):
        return (owner_key, seen)
    else:
        ok2, seen2 = xar_sw_collect_pat_adt(head(pats), env, stbl, owner_key, seen)
        return xar_sw_collect_pat_adt_list(tail(pats), env, stbl, ok2, seen2)

# Collect unguarded ADT variant names covered by a `(match ...)` clause list to detect exhaustiveness.
# local
def xar_sw_collect_adt_covered(clauses, env, stbl, owner_key, seen):
    if (not pairp(clauses)):
        return (owner_key, seen)
    else:
        cl = head(clauses)
        if (not pairp(cl)):
            return xar_sw_collect_adt_covered(tail(clauses), env, stbl, owner_key, seen)
        else:
            pat, has_g, _g, _b = xar_split_match_clause(cl)
            if al_truthy(has_g):
                return xar_sw_collect_adt_covered(tail(clauses), env, stbl, owner_key, seen)
            else:
                ok2, seen2 = xar_sw_collect_pat_adt(pat, env, stbl, owner_key, seen)
                return xar_sw_collect_adt_covered(tail(clauses), env, stbl, ok2, seen2)

# Check whether all variants of the matched ADT are unconditionally covered (so no `default:` is needed).
# local
def xar_sw_adt_exhaustive_p(clauses, env, stbl) -> bool:
    okey, seen = xar_sw_collect_adt_covered(clauses, env, stbl, None, {})
    if ((okey is None) or (stbl is None)):
        return None
    else:
        vraws = stbl.get(("__adt_vraws_" + okey))
        return (
            xar_all_p(vraws, (lambda vr: al_bool((string_downcase(str(vr)) in seen))))
            if pairp(vraws)
            else None
        )

# Merge two Swift environments produced by sibling `(or ...)` pattern alternatives from a shared pre-`or` base.
# local
def xar_sw_merge_or_env(env1, env2):
    return [
        xar_merge_map(xar_env_rmap(env1), xar_env_rmap(env2)),
        xar_merge_map(xar_env_used(env1), xar_env_used(env2)),
        xar_env_kw(env1),
        xar_env_curmod(env1),
        xar_env_aliases(env1),
        xar_env_unqual(env1)
    ]

# Render each alternative of a Swift `switch` `(or ...)` pattern from the same pre-`or` `env` so shared binder names match.
# local
def xar_sw_render_switch_or_pats(pats, base_env, env_acc, stbl, acc):
    if (not pairp(pats)):
        return (reverse(acc), (base_env if (env_acc is None) else env_acc))
    else:
        ps, env2 = xar_sw_render_switch_pat(head(pats), base_env, stbl)
        next_env = (env2 if (env_acc is None) else xar_sw_merge_or_env(env_acc, env2))
        return xar_sw_render_switch_or_pats(tail(pats), base_env, next_env, stbl, cons(ps, acc))

# Render a list of Swift `switch` sub-patterns while accumulating newly bound pattern variables in `env`.
# local
def xar_sw_render_switch_subpats(pats, env, stbl, acc):
    if (not pairp(pats)):
        return (string_join(reverse(acc), ", "), env)
    else:
        ps, env2 = xar_sw_render_switch_pat(head(pats), env, stbl)
        return xar_sw_render_switch_subpats(tail(pats), env2, stbl, cons(ps, acc))

# Render a single pattern into Swift `switch` pattern syntax (`.bar(let x)`, literals, `_`, or `,`-joined `or`).
# local
def xar_sw_render_switch_pat(pat, env, stbl):
    if (pat is None):
        return ("nil", env)
    elif al_eq(pat, True):
        return ("true", env)
    elif numberp(pat):
        return (xar_sw_int_lit(pat), env)
    elif f64p(pat):
        return (xar_sw_f64_lit(pat), env)
    elif stringp(pat):
        return (xar_sw_escape_str(pat), env)
    elif symbolp(pat):
        nm = str(pat)
        if al_equal(nm, "_"):
            return ("_", env)
        elif al_equal(nm, "nil"):
            return ("nil", env)
        elif al_equal(nm, "t"):
            return ("true", env)
        else:
            vinfo = xar_sw_prescan_lookup("__sw_adts", nm, env, stbl)
            if ((not (vinfo is None)) and al_truthy(al_at(vinfo, 3))):
                return (("." + al_at(vinfo, 2)), env)
            else:
                vnm, env2 = xar_sw_env_alloc(pat, env)
                return (("let " + vnm), env2)
    elif (pairp(pat) and symbolp(head(pat)) and al_eq(head(pat), sym("quote"))):
        return (xar_sw_render_quote(head(tail(pat))), env)
    elif (pairp(pat) and symbolp(head(pat)) and al_eq(head(pat), sym("or"))):
        plist, env2 = xar_sw_render_switch_or_pats(tail(pat), env, None, stbl, None)
        return (string_join(plist, ", "), env2)
    elif (pairp(pat) and symbolp(head(pat))):
        vinfo = xar_sw_prescan_lookup("__sw_adts", str(head(pat)), env, stbl)
        if (not (vinfo is None)):
            cname = al_at(vinfo, 2)
            if (tail(pat) is None):
                return (("." + cname), env)
            else:
                args_s, env2 = xar_sw_render_switch_subpats(tail(pat), env, stbl, None)
                return (("." + cname + "(" + args_s + ")"), env2)
        else:
            return ("_", env)
    else:
        return ("_", env)

# Check whether a Swift switch pattern is an unconditional catch-all (`_` or bare variable `let x`).
# local
def xar_sw_catchall_pat_p(pstr: str, has_g: bool) -> bool:
    return (
        (
            True
            if al_equal(pstr, "_")
            else (string_eq_at(pstr, 0, "let ") if (al_len(pstr) > 4) else None)
        )
        if (not al_truthy(has_g))
        else None
    )

# Format a Swift `case ...:` header, attaching `where <guard>` to each alternative of a guarded `(or ...)` pattern.
# local
def xar_sw_fmt_switch_case_hdr(pat, has_g, guard, pad: str, env, stbl):
    if (al_truthy(has_g) and pairp(pat) and symbolp(head(pat)) and al_eq(head(pat), sym("or"))):
        plist, env2 = xar_sw_render_switch_or_pats(tail(pat), env, None, stbl, None)
        gstr = xar_sw_render_cond(guard, env2, stbl)
        items = xar_map_list(plist, (lambda p: (p + " where " + gstr)))
        return ((pad + "case " + string_join(items, ", ") + ":\n"), string_join(plist, ", "), env2)
    else:
        pstr, env2 = xar_sw_render_switch_pat(pat, env, stbl)
        gstr = ((" where " + xar_sw_render_cond(guard, env2, stbl)) if al_truthy(has_g) else "")
        hdr = (
            (pad + "default:\n")
            if (al_equal(pstr, "_") and (not al_truthy(has_g)))
            else (pad + "case " + pstr + gstr + ":\n")
        )
        return (hdr, pstr, env2)

# Emit Swift `switch` arms for a switch-compatible `(match ...)` with native `where` guards and exhaustiveness fallback.
# local
def xar_sw_render_match_switch_clauses(clauses, mode: str, lvl: int, env, stbl, is_adt: bool, is_exh: bool, has_def: bool, acc) -> str:
    if (not pairp(clauses)):
        pad = xar_sw_indent(lvl)
        acc2 = (
            acc
            if (al_truthy(has_def) or al_truthy(is_exh))
            else cons(
                (pad + "default:\n" + (
                    (xar_sw_indent(al_wrap((lvl + 1))) + "break\n")
                    if al_equal(mode, "void")
                    else xar_sw_emit_pass(mode, al_wrap((lvl + 1)))
                )),
                acc
            )
        )
        return bytes_concat(reverse(acc2))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_sw_render_match_switch_clauses(rem, mode, lvl, env, stbl, is_adt, is_exh, has_def, acc)
        else:
            pat, has_g, guard, raw_body = xar_split_match_clause(cl)
            body = ([None] if (raw_body is None) else raw_body)
            pad = xar_sw_indent(lvl)
            is_wild = (
                (True if al_eq(pat, sym("_")) else (al_eq(pat, True) if al_truthy(is_adt) else None))
                if (not al_truthy(has_g))
                else None
            )
            if al_truthy(is_wild):
                bstr = xar_sw_nonempty_case_body(xar_sw_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, None), al_wrap((lvl + 1)))
                return bytes_concat(reverse(cons(bstr, cons((pad + "default:\n"), acc))))
            else:
                hdr, pstr, env2 = xar_sw_fmt_switch_case_hdr(pat, has_g, guard, pad, env, stbl)
                bstr = xar_sw_nonempty_case_body(xar_sw_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl, None), al_wrap((lvl + 1)))
                now_def = (has_def if al_truthy(has_def) else xar_sw_catchall_pat_p(pstr, has_g))
                return xar_sw_render_match_switch_clauses((None if al_truthy(now_def) else rem), mode, lvl, env, stbl, is_adt, is_exh, now_def, cons(bstr, cons(hdr, acc)))

# Conjoin non-trivial Swift boolean predicates with ` && `, collapsing to `"true"` when empty.
# local
def xar_sw_join_conds(cs) -> str:
    kept = xar_filter(cs, (lambda c: al_bool((not al_equal(c, "true")))))
    if (kept is None):
        return "true"
    elif (tail(kept) is None):
        return head(kept)
    else:
        return string_join(kept, " && ")

# Build element predicates for a `(list ...)` or `(vec ...)` pattern in Swift fallback matching.
# local
def xar_sw_pat_idx_conds(pats, idx: int, scrut: str, env, stbl, acc):
    if (not pairp(pats)):
        return reverse(acc)
    else:
        c = xar_sw_pat_cond(head(pats), (scrut + "[" + str(idx) + "]"), env, stbl)
        return xar_sw_pat_idx_conds(tail(pats), al_wrap((idx + 1)), scrut, env, stbl, (acc if al_equal(c, "true") else cons(c, acc)))

# Build named field predicates for a struct pattern in Swift fallback matching.
# local
def xar_sw_pat_field_conds(fields, pats, scrut: str, env, stbl, acc):
    if ((not pairp(fields)) or (not pairp(pats))):
        return reverse(acc)
    else:
        fnm = xar_sw_member_ident(str(head(fields)), xar_env_kw(env))
        c = xar_sw_pat_cond(head(pats), (scrut + "." + fnm), env, stbl)
        return xar_sw_pat_field_conds(tail(fields), tail(pats), scrut, env, stbl, (acc if al_equal(c, "true") else cons(c, acc)))

# Build binder names `let _p0, let _p1` and sub-pattern predicates for an ADT fallback match in Swift.
# local
def xar_sw_pat_adt_cond_args(pats, idx: int, env, stbl, acc_b, acc_c):
    if (not pairp(pats)):
        return (string_join(reverse(acc_b), ", "), xar_sw_join_conds(reverse(acc_c)))
    else:
        vn = ("_p" + str(idx))
        c = xar_sw_pat_cond(head(pats), vn, env, stbl)
        return xar_sw_pat_adt_cond_args(tail(pats), al_wrap((idx + 1)), env, stbl, cons(("let " + vn), acc_b), cons(c, acc_c))

# Compile a general non-switch match pattern (`cons`, `list`, `vec`, `or`, ADT, struct) to a Swift boolean check.
# local
def xar_sw_pat_cond(pat, scrut: str, env, stbl) -> str:
    kw = xar_env_kw(env)
    if (pat is None):
        return (scrut + " == nil")
    elif al_eq(pat, True):
        return (scrut + " == true")
    elif (numberp(pat) or f64p(pat) or stringp(pat)):
        return (scrut + " == " + xar_sw_render_expr(pat, env, stbl))
    elif symbolp(pat):
        nm = str(pat)
        vinfo = xar_sw_prescan_lookup("__sw_adts", str(pat), env, stbl)
        if al_equal(nm, "nil"):
            return (scrut + " == nil")
        elif al_equal(nm, "t"):
            return (scrut + " == true")
        elif ((not (vinfo is None)) and al_truthy(al_at(vinfo, 3))):
            return ("({ if case " + xar_sw_qual_type(al_at(vinfo, 0), al_at(vinfo, 1), env, kw) + "." + al_at(vinfo, 2) + " = " + scrut + " { return true }; return false }())")
        else:
            return "true"
    elif (not pairp(pat)):
        return "true"
    elif (symbolp(head(pat)) and al_eq(head(pat), sym("quote"))):
        return (scrut + " == " + xar_sw_render_quote(head(tail(pat))))
    elif (symbolp(head(pat)) and al_eq(head(pat), sym("or"))):
        return ("(" + string_join(
            xar_map_list(xar_proper_prefix(tail(pat)), (lambda p: xar_sw_pat_cond(p, scrut, env, stbl))),
            " || "
        ) + ")")
    elif (symbolp(head(pat)) and
        al_eq(head(pat), sym("cons")) and
        al_num_eq(xar_proper_list_len(tail(pat)), 2)):
        return xar_sw_join_conds([
            xar_sw_pat_cond(head(tail(pat)), (scrut + ".0"), env, stbl),
            xar_sw_pat_cond(head(tail(tail(pat))), (scrut + ".1"), env, stbl)
        ])
    elif (symbolp(head(pat)) and (al_eq(head(pat), sym("list")) or al_eq(head(pat), sym("vec")))):
        return xar_sw_join_conds(cons(
            (scrut + ".count == " + str(xar_proper_list_len(tail(pat)))),
            xar_sw_pat_idx_conds(tail(pat), 0, scrut, env, stbl, None)
        ))
    elif symbolp(head(pat)):
        vinfo = xar_sw_prescan_lookup("__sw_adts", str(head(pat)), env, stbl)
        if (not (vinfo is None)):
            qcase = (xar_sw_qual_type(al_at(vinfo, 0), al_at(vinfo, 1), env, kw) + "." + al_at(vinfo, 2))
            if (tail(pat) is None):
                return ("({ if case " + qcase + " = " + scrut + " { return true }; return false }())")
            else:
                bstr, cstr = xar_sw_pat_adt_cond_args(tail(pat), 0, env, stbl, None, None)
                return ("({ if case " + qcase + "(" + bstr + ") = " + scrut + " { return " + cstr + " }; return false }())")
        elif al_truthy(xar_stbl_has_in_p(str(head(pat)), env, stbl)):
            return xar_sw_join_conds(cons(
                (scrut + " is " + xar_sw_lookup_pascal(str(head(pat)), env, stbl, kw)),
                xar_sw_pat_field_conds(xar_stbl_get_fields_in(str(head(pat)), env, stbl), tail(pat), scrut, env, stbl, None)
            ))
        else:
            return "true"
    else:
        return "true"

# Build Swift pattern-extraction IIFE for the `idx`-th payload element of an ADT case in fallback matching.
# local
def xar_sw_adt_extract_expr(qcase: str, arity: int, idx: int, access: str, cur: int, acc) -> str:
    if (cur >= arity):
        return ("({ if case " + qcase + "(" + string_join(reverse(acc), ", ") + ") = " + access + " { return _e }; fatalError(\"match\") }())")
    else:
        return xar_sw_adt_extract_expr(qcase, arity, idx, access, al_wrap((cur + 1)), cons(("let _e" if al_num_eq(cur, idx) else "_"), acc))

# Collect positional payload bindings for an ADT pattern in Swift fallback matching.
# local
def xar_sw_pat_adt_binds(qcase: str, arity: int, pats, idx: int, access: str, env, stbl, acc):
    if (not pairp(pats)):
        return acc
    else:
        ax = xar_sw_adt_extract_expr(qcase, arity, idx, access, 0, None)
        return xar_sw_pat_adt_binds(qcase, arity, tail(pats), al_wrap((idx + 1)), access, env, stbl, xar_sw_pat_binds(head(pats), ax, env, stbl, acc))

# Collect `(sym . access-expr)` bindings from a general non-switch pattern for Swift fallback matching.
# local
def xar_sw_pat_binds(pat, access: str, env, stbl, acc):
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or f64p(pat) or stringp(pat)):
        return acc
    elif symbolp(pat):
        nm = str(pat)
        if (al_equal(nm, "_") or
            al_equal(nm, "nil") or
            al_equal(nm, "t") or
            (not (xar_sw_prescan_lookup("__sw_adts", nm, env, stbl) is None))):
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
        return xar_sw_pat_binds(head(tail(tail(pat))), (access + ".1"), env, stbl, xar_sw_pat_binds(head(tail(pat)), (access + ".0"), env, stbl, acc))
    elif (symbolp(head(pat)) and (al_eq(head(pat), sym("list")) or al_eq(head(pat), sym("vec")))):
        return xar_sw_pat_idx_binds(tail(pat), 0, access, env, stbl, acc)
    elif symbolp(head(pat)):
        vinfo = xar_sw_prescan_lookup("__sw_adts", str(head(pat)), env, stbl)
        if (not (vinfo is None)):
            qcase = (xar_sw_qual_type(al_at(vinfo, 0), al_at(vinfo, 1), env, xar_env_kw(env)) + "." + al_at(vinfo, 2))
            return xar_sw_pat_adt_binds(qcase, xar_proper_list_len(tail(pat)), tail(pat), 0, access, env, stbl, acc)
        elif al_truthy(xar_stbl_has_in_p(str(head(pat)), env, stbl)):
            return xar_sw_pat_field_binds(xar_stbl_get_fields_in(str(head(pat)), env, stbl), tail(pat), access, env, stbl, acc)
        else:
            return acc
    else:
        return acc

# Collect indexed element bindings for `(list ...)` / `(vec ...)` fallback patterns in Swift.
# local
def xar_sw_pat_idx_binds(pats, idx: int, access: str, env, stbl, acc):
    if (not pairp(pats)):
        return acc
    else:
        return xar_sw_pat_idx_binds(tail(pats), al_wrap((idx + 1)), access, env, stbl, xar_sw_pat_binds(head(pats), (access + "[" + str(idx) + "]"), env, stbl, acc))

# Collect named struct field bindings for fallback struct patterns in Swift.
# local
def xar_sw_pat_field_binds(fields, pats, access: str, env, stbl, acc):
    if ((not pairp(fields)) or (not pairp(pats))):
        return acc
    else:
        fnm = xar_sw_member_ident(str(head(fields)), xar_env_kw(env))
        return xar_sw_pat_field_binds(tail(fields), tail(pats), access, env, stbl, xar_sw_pat_binds(head(pats), (access + "." + fnm), env, stbl, acc))

# Emit Swift `let` statements for collected fallback pattern bindings.
# local
def xar_sw_emit_pat_binds(bnds, lvl: int, env, acc):
    if (bnds is None):
        return (env, bytes_concat(reverse(acc)))
    else:
        nm, env2 = xar_sw_env_alloc_wild(head(head(bnds)), env)
        line = (xar_sw_indent(lvl) + "let " + nm + " = " + tail(head(bnds)) + "\n")
        return xar_sw_emit_pat_binds(tail(bnds), lvl, env2, cons(line, acc))

# Map pattern variable symbols directly to their access expressions inside a Swift fallback `:when` guard.
# local
def xar_sw_guard_env(bnds, env):
    if (bnds is None):
        return env
    else:
        sym_2 = head(head(bnds))
        ax = tail(head(bnds))
        rm = map_put(xar_env_rmap(env), str(sym_2), ax)
        return xar_sw_guard_env(tail(bnds), [
            rm,
            xar_env_used(env),
            xar_env_kw(env),
            xar_env_curmod(env),
            xar_env_aliases(env),
            xar_env_unqual(env)
        ])

# Check whether any pattern in `pats` binds a variable in Swift fallback matching.
# local
def xar_sw_pats_any_bind_p(pats, env, stbl) -> bool:
    if (not pairp(pats)):
        return None
    elif al_truthy(xar_sw_pat_has_bind_p(head(pats), env, stbl)):
        return True
    else:
        return xar_sw_pats_any_bind_p(tail(pats), env, stbl)

# Return true when a Swift fallback pattern binds at least one variable (excluding wildcards, literals, and ADT constructors).
# local
def xar_sw_pat_has_bind_p(pat, env, stbl) -> bool:
    if symbolp(pat):
        nm = str(pat)
        return (
            al_bool((not al_equal(nm, "_"))) and
            (
                al_bool((not al_equal(nm, "nil"))) and
                (
                    al_bool((not al_equal(nm, "t"))) and
                    al_bool((xar_sw_prescan_lookup("__sw_adts", nm, env, stbl) is None))
                )
            )
        )
    elif (not pairp(pat)):
        return None
    elif (symbolp(head(pat)) and al_eq(head(pat), sym("quote"))):
        return None
    else:
        return xar_sw_pats_any_bind_p(tail(pat), env, stbl)

# Flatten expanded alternatives of a binding `(or ...)` pattern for Swift fallback matching.
# local
def xar_sw_expand_or_alts(alts, env, stbl, acc):
    if (not pairp(alts)):
        return reverse(acc)
    else:
        return xar_sw_expand_or_alts(tail(alts), env, stbl, xar_rev_prepend(xar_sw_expand_binding_or_pat(head(alts), env, stbl), acc))

# Prepend reversed elements of `xs` onto `acc` for tail-safe list concatenation.
# local
def xar_rev_prepend(xs, acc):
    if (xs is None):
        return acc
    else:
        return xar_rev_prepend(tail(xs), cons(head(xs), acc))

# Form `(cons h tc)` combinations across `tail-combos` for one head pattern `h`.
# local
def xar_sw_pat_prod_one(h, tail_combos, acc):
    if (tail_combos is None):
        return acc
    else:
        return xar_sw_pat_prod_one(h, tail(tail_combos), cons(cons(h, head(tail_combos)), acc))

# Compute the Cartesian product of head pattern choices and tail argument combinations.
# local
def xar_sw_pat_product(heads, tail_combos, acc):
    if (heads is None):
        return reverse(acc)
    else:
        return xar_sw_pat_product(tail(heads), tail_combos, xar_sw_pat_prod_one(head(heads), tail_combos, acc))

# Expand each sub-pattern of a compound pattern into argument-list combinations.
# local
def xar_sw_expand_pat_args(args, env, stbl):
    if (not pairp(args)):
        return [None]
    else:
        hs = xar_sw_expand_binding_or_pat(head(args), env, stbl)
        tcs = xar_sw_expand_pat_args(tail(args), env, stbl)
        if (pairp(hs) and (tail(hs) is None) and pairp(tcs) and (tail(tcs) is None)):
            return [cons(head(hs), head(tcs))]
        else:
            return xar_sw_pat_product(hs, tcs, None)

# Expand binding `(or ...)` patterns into per-alternative patterns while keeping non-binding `or` compact.
# local
def xar_sw_expand_binding_or_pat(pat, env, stbl):
    if ((not pairp(pat)) or (not symbolp(head(pat))) or al_eq(head(pat), sym("quote"))):
        return [pat]
    elif al_eq(head(pat), sym("or")):
        if al_truthy(xar_sw_pats_any_bind_p(tail(pat), env, stbl)):
            return xar_sw_expand_or_alts(tail(pat), env, stbl, None)
        else:
            return [pat]
    elif (not al_truthy(xar_sw_pats_any_bind_p(tail(pat), env, stbl))):
        return [pat]
    else:
        combos = xar_sw_expand_pat_args(tail(pat), env, stbl)
        if (pairp(combos) and (tail(combos) is None)):
            return [pat]
        else:
            return xar_map_list(combos, (lambda as_: cons(head(pat), as_)))

# Prepend `(cons p tail)` for each expanded pattern `p` onto reversed clause accumulator `acc`.
# local
def xar_sw_prepend_expanded(pats, tail_2, acc):
    if (pats is None):
        return acc
    else:
        return xar_sw_prepend_expanded(tail(pats), tail_2, cons(cons(head(pats), tail_2), acc))

# Expand Swift fallback match clauses containing binding `(or ...)` patterns into per-alternative clauses.
# local
def xar_sw_expand_match_clauses(clauses, env, stbl, acc):
    if (not pairp(clauses)):
        return reverse(acc)
    else:
        cl = head(clauses)
        if (not pairp(cl)):
            return xar_sw_expand_match_clauses(tail(clauses), env, stbl, cons(cl, acc))
        else:
            pats = xar_sw_expand_binding_or_pat(head(cl), env, stbl)
            return xar_sw_expand_match_clauses(tail(clauses), env, stbl, xar_sw_prepend_expanded(pats, tail(cl), acc))

# Emit `if`/`else if`/`else` fallback clauses for non-switch `(match ...)` forms in Swift.
# local
def xar_sw_render_match_if_clauses(scrut: str, clauses, mode: str, lvl: int, env, stbl, first: bool, acc) -> str:
    if (not pairp(clauses)):
        pad = xar_sw_indent(lvl)
        if al_equal(mode, "void"):
            return bytes_concat(reverse((acc if al_truthy(first) else cons((pad + "}\n"), acc))))
        else:
            tail_2 = (
                xar_sw_emit_pass(mode, lvl)
                if al_truthy(first)
                else (pad + "} else {\n" + xar_sw_emit_pass(mode, al_wrap((lvl + 1))) + pad + "}\n")
            )
            return bytes_concat(reverse(cons(tail_2, acc)))
    else:
        pat, has_g, guard, raw_body = xar_split_match_clause(head(clauses))
        body = ([None] if (raw_body is None) else raw_body)
        pad = xar_sw_indent(lvl)
        is_wild = al_eq(pat, sym("_"))
        cond_base = ("true" if al_truthy(is_wild) else xar_sw_pat_cond(pat, scrut, env, stbl))
        bnds = (None if al_truthy(is_wild) else reverse(xar_sw_pat_binds(pat, scrut, env, stbl, None)))
        is_else = (al_bool((not al_truthy(has_g))) and al_equal(cond_base, "true"))
        if (al_truthy(first) and al_truthy(is_else)):
            env2, bs = xar_sw_emit_pat_binds(bnds, lvl, env, None)
            return bytes_concat(reverse(cons(xar_sw_render_stmts(body, mode, lvl, env2, stbl, None), cons(bs, acc))))
        elif al_truthy(is_else):
            env2, bs = xar_sw_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, None)
            bstr = xar_sw_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl, None)
            return bytes_concat(reverse(cons((pad + "}\n"), cons(bstr, cons(bs, cons((pad + "} else {\n"), acc))))))
        else:
            genv = (xar_sw_guard_env(bnds, env) if al_truthy(has_g) else env)
            gstr = (xar_sw_render_cond(guard, genv, stbl) if al_truthy(has_g) else None)
            cfull = (cond_base if (not al_truthy(has_g)) else (gstr if al_equal(cond_base, "true") else (cond_base + " && " + gstr)))
            hdr = (pad + ("if " if al_truthy(first) else "} else if ") + cfull + " {\n")
            env2, bs = xar_sw_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, None)
            bstr = xar_sw_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl, None)
            return xar_sw_render_match_if_clauses(scrut, tail(clauses), mode, lvl, env, stbl, None, cons(bstr, cons(bs, cons(hdr, acc))))

# Render `(match scrut ...)` in Swift as native `switch` when compatible or `if`/`else if` fallback otherwise.
# local
def xar_sw_render_match_stmt(scrut, clauses, mode: str, lvl: int, env, stbl) -> str:
    pad = xar_sw_indent(lvl)
    sstr = xar_indent_cont(xar_sw_render_expr(scrut, env, stbl), pad)
    is_adt = xar_match_adt_in_p(clauses, env, stbl)
    if al_truthy(xar_sw_switch_clauses_p(clauses, env, stbl)):
        is_exh = (xar_sw_adt_exhaustive_p(clauses, env, stbl) if al_truthy(is_adt) else None)
        return (pad + "switch " + sstr + " {\n" + xar_sw_render_match_switch_clauses(clauses, mode, lvl, env, stbl, is_adt, is_exh, None, None) + pad + "}\n")
    else:
        cls2 = xar_sw_expand_match_clauses(clauses, env, stbl, None)
        mv, env2 = xar_sw_env_alloc(sym("__match"), env)
        return (pad + "let " + mv + " = " + sstr + "\n" + xar_sw_render_match_if_clauses(mv, cls2, mode, lvl, env2, stbl, True, None))

# Render `(recv-match ...)` in Swift via `alRecv()` / `alRecvTimeout(...)` followed by pattern matching.
# local
def xar_sw_render_recv_match_stmt(clauses, mode: str, lvl: int, env, stbl) -> str:
    pcls, has_after, to_e, abody = xar_split_recv_clauses(clauses, None)
    pad = xar_sw_indent(lvl)
    if (not al_truthy(has_after)):
        mv, env2 = xar_sw_env_alloc(sym("__msg"), env)
        return (pad + "let " + mv + " = alRecv() // recv-match\n" + (
            xar_sw_emit_pass(mode, lvl)
            if (pcls is None)
            else xar_sw_render_match_stmt(string_to_symbol(mv), pcls, mode, lvl, env2, stbl)
        ))
    else:
        mv, env2 = xar_sw_env_alloc(sym("__msg"), env)
        tstr = xar_sw_render_expr(to_e, env, stbl)
        astr = xar_sw_render_stmts(abody, mode, al_wrap((lvl + 1)), env2, stbl, None)
        mstr = (
            xar_sw_emit_pass(mode, al_wrap((lvl + 1)))
            if (pcls is None)
            else xar_sw_render_match_stmt(string_to_symbol(mv), pcls, mode, al_wrap((lvl + 1)), env2, stbl)
        )
        return (pad + "let " + mv + " = alRecvTimeout(" + tstr + ") // recv-match\n" + pad + "if " + mv + " == nil {\n" + astr + pad + "} else {\n" + mstr + pad + "}\n")

# Render a single tail or void Swift statement form.
# local
def xar_sw_render_one_stmt(cur, mode: str, lvl: int, env, stbl, acc) -> str:
    if (not (pairp(cur) and symbolp(head(cur)))):
        return bytes_concat(reverse(cons(xar_sw_emit_ret_str(xar_sw_render_expr(cur, env, stbl), mode, lvl), acc)))
    else:
        hn = str(head(cur))
        args = tail(cur)
        if al_equal(hn, "progn"):
            if (args is None):
                return bytes_concat(reverse(cons(xar_sw_emit_pass(mode, lvl), acc)))
            else:
                return xar_sw_render_stmts(args, mode, lvl, env, stbl, acc)
        elif al_equal(hn, "with-arena"):
            pad = xar_sw_indent(lvl)
            return bytes_concat(
                reverse(
                    cons(
                        (pad + "// with-arena\n" + xar_sw_render_stmts(([None] if (args is None) else args), mode, lvl, env, stbl, None)),
                        acc
                    )
                )
            )
        elif al_truthy(xar_str_eq2(hn, "let", "par-let")):
            if (not pairp(args)):
                return bytes_concat(reverse(cons(xar_sw_emit_pass(mode, lvl), acc)))
            else:
                bnds = head(args)
                body = ([None] if (tail(args) is None) else tail(args))
                if (not al_truthy(xar_proper_list_p(bnds))):
                    return xar_sw_render_stmts(body, mode, lvl, env, stbl, acc)
                else:
                    pbnds, env2, stbl2 = xar_sw_let_prep_loop(bnds, body, env, env, stbl, None)
                    cmt = ((xar_sw_indent(lvl) + "// par-let\n") if al_equal(hn, "par-let") else "")
                    bstr = (cmt + xar_sw_emit_let_bnds(pbnds, lvl, None))
                    return xar_sw_render_stmts(body, mode, lvl, env2, stbl2, cons(bstr, acc))
        elif al_equal(hn, "let*"):
            if (not pairp(args)):
                return bytes_concat(reverse(cons(xar_sw_emit_pass(mode, lvl), acc)))
            else:
                bnds = head(args)
                body = ([None] if (tail(args) is None) else tail(args))
                if (not al_truthy(xar_proper_list_p(bnds))):
                    return xar_sw_render_stmts(body, mode, lvl, env, stbl, acc)
                else:
                    env2, stbl2, bstr = xar_sw_letstar_emit_loop(bnds, body, lvl, env, stbl, None)
                    return xar_sw_render_stmts(body, mode, lvl, env2, stbl2, cons(bstr, acc))
        elif al_truthy(xar_str_eq2(hn, "mv-let", "bind")):
            if (not (pairp(args) and pairp(tail(args)))):
                return bytes_concat(reverse(cons(xar_sw_emit_pass(mode, lvl), acc)))
            else:
                body = ([None] if (tail(tail(args)) is None) else tail(tail(args)))
                env2, bstr = xar_sw_emit_mvlet(head(args), head(tail(args)), body, lvl, env, stbl)
                return xar_sw_render_stmts(body, mode, lvl, env2, stbl, cons(bstr, acc))
        elif (al_equal(hn, "if") and (xar_proper_list_len(args) >= 2)):
            els = (head(tail(tail(args))) if pairp(tail(tail(args))) else None)
            return bytes_concat(
                reverse(
                    cons(
                        xar_sw_render_if_chain(head(args), head(tail(args)), els, mode, lvl, env, stbl, True, None),
                        acc
                    )
                )
            )
        elif al_equal(hn, "cond"):
            return bytes_concat(reverse(cons(xar_sw_render_cond_chain(args, mode, lvl, env, stbl, True, None), acc)))
        elif al_equal(hn, "->>"):
            return xar_sw_render_stmts([xar_desugar_thread(args, env)], mode, lvl, env, stbl, acc)
        elif al_equal(hn, "case"):
            if (not pairp(args)):
                return bytes_concat(reverse(cons(xar_sw_emit_pass(mode, lvl), acc)))
            else:
                return bytes_concat(reverse(cons(xar_sw_render_case_stmt(head(args), tail(args), mode, lvl, env, stbl), acc)))
        elif al_equal(hn, "match"):
            if (not pairp(args)):
                return bytes_concat(reverse(cons(xar_sw_emit_pass(mode, lvl), acc)))
            else:
                return bytes_concat(reverse(cons(xar_sw_render_match_stmt(head(args), tail(args), mode, lvl, env, stbl), acc)))
        elif al_equal(hn, "recv-match"):
            return bytes_concat(reverse(cons(xar_sw_render_recv_match_stmt(args, mode, lvl, env, stbl), acc)))
        elif al_equal(hn, "error"):
            vals = xar_sw_render_expr_list(args, env, stbl, None)
            return bytes_concat(reverse(cons((xar_sw_indent(lvl) + "fatalError(" + al_list_head_or(vals, "\"error\"") + ")\n"), acc)))
        elif al_equal(hn, "setq"):
            if (not (al_num_eq(xar_proper_list_len(args), 2) and symbolp(head(args)))):
                return bytes_concat(reverse(cons(xar_sw_emit_pass(mode, lvl), acc)))
            else:
                pad = xar_sw_indent(lvl)
                vnm = xar_sw_env_lookup(str(head(args)), env, stbl)
                val = xar_indent_cont(xar_sw_render_expr(head(tail(args)), env, stbl), pad)
                tail_2 = ("" if al_equal(mode, "void") else (pad + "return " + vnm + "\n"))
                return bytes_concat(reverse(cons((pad + vnm + " = " + val + "\n" + tail_2), acc)))
        elif al_equal(hn, "while"):
            if (not pairp(args)):
                return bytes_concat(reverse(cons(xar_sw_emit_pass(mode, lvl), acc)))
            else:
                pad = xar_sw_indent(lvl)
                cstr = xar_indent_cont(xar_sw_render_cond(head(args), env, stbl), pad)
                bstr = xar_sw_render_stmts(tail(args), "void", al_wrap((lvl + 1)), env, stbl, None)
                tail_2 = ("" if al_equal(mode, "void") else xar_sw_emit_ret_str("nil", mode, lvl))
                return bytes_concat(reverse(cons((pad + "while " + cstr + " {\n" + bstr + pad + "}\n" + tail_2), acc)))
        else:
            return bytes_concat(reverse(cons(xar_sw_emit_ret_str(xar_sw_render_expr(cur, env, stbl), mode, lvl), acc)))

# Render a sequence of Alien body forms into Swift statements in return or void mode.
def xar_sw_render_stmts(stmts, mode: str, lvl: int, env, stbl, acc) -> str:
    if (not pairp(stmts)):
        return bytes_concat(reverse(cons(xar_sw_emit_pass(mode, lvl), acc)))
    else:
        cur = head(stmts)
        rem = tail(stmts)
        if pairp(rem):
            s1 = xar_sw_render_one_stmt(cur, "void", lvl, env, stbl, None)
            return xar_sw_render_stmts(rem, mode, lvl, env, stbl, cons(s1, acc))
        else:
            return xar_sw_render_one_stmt(cur, mode, lvl, env, stbl, acc)

# Bind function/closure parameters into Swift scope, collecting names, types, `&rest` flag, refinements, and `!unique`.
# local
def xar_sw_bind_params_loop(ps, is_macro, env, stbl, acc_n, acc_t, acc_p, acc_u):
    kw = xar_env_kw(env)
    if (ps is None):
        return (reverse(acc_n), reverse(acc_t), None, reverse(acc_p), reverse(acc_u), env)
    elif (pairp(ps) and symbolp(head(ps)) and al_equal(string_downcase(str(head(ps))), "&rest")):
        if pairp(tail(ps)):
            sym_2, has_ty, ty, has_pred, pred = xar_split_typed_param(head(tail(ps)))
            nm, env2 = xar_sw_env_alloc_wild(sym_2, env)
            tys = (
                xar_sw_render_type(xar_rest_elem_ty(ty, env, stbl), kw, env, stbl)
                if al_truthy(has_ty)
                else "Any?"
            )
            np = (cons(pred, acc_p) if al_truthy(has_pred) else acc_p)
            return (reverse(cons(nm, acc_n)), reverse(cons(tys, acc_t)), True, reverse(np), reverse(acc_u), env2)
        else:
            return (reverse(acc_n), reverse(acc_t), None, reverse(acc_p), reverse(acc_u), env)
    elif pairp(ps):
        sym_2, has_ty, ty, has_pred, pred = xar_split_typed_param(head(ps))
        nm, env2 = xar_sw_env_alloc_wild(sym_2, env)
        tys = (xar_sw_render_type(xar_t21_bor_erase(ty), kw, env, stbl) if al_truthy(has_ty) else "Any?")
        np = (cons(pred, acc_p) if al_truthy(has_pred) else acc_p)
        nu = (
            cons((nm + ": " + str(ty)), acc_u)
            if (al_truthy(has_ty) and al_truthy(xar_ty_is_unique_p(ty)))
            else acc_u
        )
        return xar_sw_bind_params_loop(tail(ps), is_macro, env2, stbl, cons(nm, acc_n), cons(tys, acc_t), np, nu)
    elif symbolp(ps):
        nm, env2 = xar_sw_env_alloc_wild(ps, env)
        return (reverse(cons(nm, acc_n)), reverse(cons("Any?", acc_t)), is_macro, reverse(acc_p), reverse(acc_u), env2)
    else:
        return (reverse(acc_n), reverse(acc_t), None, reverse(acc_p), reverse(acc_u), env)

# Bind a parameter list in a fresh local used-set and merge bound names into the outer scope.
def xar_sw_bind_params(params, is_macro, env0, stbl):
    top_used = xar_env_used(env0)
    param_env0 = xar_env_with_used(env0, {})
    pnames, ptypes, has_rest, preqs, uniq_ps, env1_raw = xar_sw_bind_params_loop(params, is_macro, param_env0, stbl, None, None, None, None)
    env1 = xar_env_with_used(env1_raw, xar_merge_used_loop(map_keys(xar_env_used(env1_raw)), top_used))
    return (pnames, ptypes, has_rest, preqs, uniq_ps, env1)

# Format Swift function parameter declarations using unlabeled `_ name: Type` (or `_: Type` for wildcards and `Type...` for `&rest`).
# local
def xar_sw_fmt_fn_params(pnames, ptypes, has_rest, acc) -> str:
    if (pnames is None):
        return string_join(reverse(acc), ", ")
    else:
        nm = head(pnames)
        ty = head(ptypes)
        is_last = al_bool((tail(pnames) is None))
        pname = ("_" if al_equal(nm, "_") else ("_ " + nm))
        entry = (
            (pname + ": " + ty + "...")
            if (al_truthy(has_rest) and al_truthy(is_last))
            else (pname + ": " + ty)
        )
        return xar_sw_fmt_fn_params(tail(pnames), tail(ptypes), has_rest, cons(entry, acc))

# Emit Swift `precondition(...)` checks for `requires` or `ensures` contracts at indentation `lvl`.
# local
def xar_sw_render_preconds(exprs, kind: str, lvl: int, env, stbl, acc) -> str:
    if (exprs is None):
        return bytes_concat(reverse(acc))
    else:
        es = xar_sw_render_cond(head(exprs), env, stbl)
        line = (xar_sw_indent(lvl) + "precondition(" + es + ", \"" + kind + " contract failed\")\n")
        return xar_sw_render_preconds(tail(exprs), kind, lvl, env, stbl, cons(line, acc))

# Emit Swift `// decreases: ...` contract notes at indentation `lvl`.
# local
def xar_sw_render_contract_cmts(exprs, kind: str, lvl: int, env, stbl, acc) -> str:
    if (exprs is None):
        return bytes_concat(reverse(acc))
    else:
        es = xar_sanitize_comment(xar_sw_render_expr(head(exprs), env, stbl), None)
        line = (xar_sw_indent(lvl) + "// " + kind + ": " + es + "\n")
        return xar_sw_render_contract_cmts(tail(exprs), kind, lvl, env, stbl, cons(line, acc))

# Render a Swift function body, wrapping in a `let result = ...` check block when `ensures` contracts exist.
# local
def xar_sw_render_fn_body(body, ret_mode: str, ret_ann: str, lvl: int, ens, env1, stbl) -> str:
    if (ens is None):
        return xar_sw_render_stmts(body, ret_mode, lvl, env1, stbl, None)
    else:
        res_nm, env_ens = xar_sw_env_alloc(sym("result"), env1)
        pad = xar_sw_indent(lvl)
        res_bind = (
            (pad + "let " + res_nm + " = " + xar_sw_render_expr(head(body), env1, stbl) + "\n")
            if ((tail(body) is None) and (not al_truthy(xar_go_compound_form_p(head(body)))))
            else (pad + "let " + res_nm + ": " + ret_ann + " = {\n" + xar_sw_render_stmts(body, ret_mode, al_wrap((lvl + 1)), env1, stbl, None) + pad + "}()\n")
        )
        return (res_bind + xar_sw_render_preconds(ens, "ensures", lvl, env_ens, stbl, None) + pad + "return " + res_nm + "\n")

# Record `Bool`-typed Swift parameters in `stbl["__sw_lbools"]` so conditions test them directly without `!= nil`.
# local
def xar_sw_record_bool_params(pnames, ptypes, stbl):
    if ((pnames is None) or (ptypes is None)):
        return stbl
    else:
        s1 = (
            xar_sw_put_in(stbl, "__sw_lbools", head(pnames), True)
            if al_equal(head(ptypes), "Bool")
            else stbl
        )
        return xar_sw_record_bool_params(tail(pnames), tail(ptypes), s1)

# Render a `def`/`def-`/`defun`/`defmacro` form as an idiomatic Swift `func` or `private func` (or `static func` in a module).
# local
def xar_sw_render_defun_env(form, kind_tag: str, lvl: int, in_mod: bool, env0, stbl) -> str:
    _fn_sym, fn_raw, tparams0 = xar_split_fn_hdr(head(tail(form)))
    tparams_all, evars = xar_partition_tparams(tparams0)
    lenvs = xar_t12_len_tparams(form, tparams_all)
    tparams = xar_t12_strip_len_tps(tparams_all, lenvs, None)
    params = head(tail(tail(form)))
    rest = tail(tail(tail(form)))
    kw = xar_env_kw(env0)
    pad = xar_sw_indent(lvl)
    fn_name = xar_sw_sanitize_ident(fn_raw, kw)
    mod_ctx = xar_env_to_mod_ctx(env0)
    tvars, tpset0 = xar_disambig_tparams(tparams, kw, True)
    tpset_own = xar_t12_tpset_with_lens(tpset0, lenvs)
    tpset = xar_t15_sk_merge_tpset((None if (stbl is None) else stbl.get("__cur_tpset")), tpset_own)
    evset = (None if (evars is None) else xar_tparam_strs_to_set(evars, {}))
    stbl_tp = xar_stbl_with_evset(xar_stbl_with_tpset(stbl, tpset), evset)
    vis = ("private static " if (al_equal(kind_tag, "local") and al_truthy(in_mod)) else ("private " if al_equal(kind_tag, "local") else ("static " if al_truthy(in_mod) else "")))
    if (not ((params is None) or pairp(params) or symbolp(params))):
        return (pad + vis + "let " + fn_name + " = " + xar_sw_render_expr(params, env0, stbl) + "\n\n")
    else:
        tvars_all, wparams, wstr, stbl_w = xar_t15_sw_prep_where(xar_t15_where(head(tail(form))), tvars, params, tpset, env0, stbl_tp)
        has_ret, raw_ret, has_cap, cap_spec, reqs0, ens0, decs, body = xar_split_defun_parts_ev(rest, evset)
        ret_ty_expr, has_rpred, rpred = (
    xar_split_ret_refinement_tp(raw_ret, stbl_w, tpset, mod_ctx)
    if al_truthy(has_ret)
    else (None, None, None)
)
        pnames, ptypes, has_rest, param_reqs, uniq_ps, env1 = xar_sw_bind_params(params, al_equal(kind_tag, "macro"), env0, stbl_w)
        tdecl = ("" if (tvars_all is None) else ("<" + string_join(tvars_all, ", ") + ">"))
        stbl_m = map_put(map_put(stbl_w, "__sw_lbools", {}), "__sw_muts", xar_sk_collect_muts(body, {}))
        stbl_fn = xar_stbl_with_param_tys(xar_sw_record_bool_params(pnames, ptypes, stbl_m), params)
        reqs = xar_append_fast(param_reqs, reqs0)
        ens = (cons(rpred, ens0) if al_truthy(has_rpred) else ens0)
        ret_ann = (xar_sw_render_type_tp(ret_ty_expr, kw, env1, stbl_fn, tpset) if al_truthy(has_ret) else "Any?")
        ret_mode = ("ret" if (al_equal(ret_ann, "Any?") or al_equal(ret_ann, "Any")) else "ret-typed")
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
        pstr = xar_t15_sk_join_params(wparams, xar_sw_fmt_fn_params(pnames, ptypes, has_rest, None))
        blvl = al_wrap((lvl + 1))
        return (m_cmt + c_cmt + u_cmt + pad + vis + "func " + fn_name + tdecl + "(" + pstr + ") -> " + ret_ann + wstr + " {\n" + xar_sw_render_contract_cmts(decs, "decreases", blvl, env1, stbl_fn, None) + xar_sw_render_preconds(reqs, "requires", blvl, env1, stbl_fn, None) + xar_sw_render_fn_body(body, ret_mode, ret_ann, blvl, ens, env1, stbl_fn) + pad + "}\n\n")

# Format Swift `struct` field declarations (`let field: Type`) indented at `lvl`.
# local
def xar_sw_struct_field_lines(fields, lvl: int, env, stbl, kw, tpset, acc) -> str:
    if (not pairp(fields)):
        return bytes_concat(reverse(acc))
    else:
        fsym, has_ty, ty = xar_split_typed_item(head(fields))
        fnm = xar_sw_member_ident(str(fsym), kw)
        fty = (xar_sw_render_type_tp(ty, kw, env, stbl, tpset) if al_truthy(has_ty) else "Any")
        return xar_sw_struct_field_lines(tail(fields), lvl, env, stbl, kw, tpset, cons((xar_sw_indent(lvl) + "let " + fnm + ": " + fty + "\n"), acc))

# Render `(struct ...)` / `(defstruct ...)` as a clean Swift `struct` declaration.
# local
def xar_sw_render_struct_env(form, lvl: int, env, stbl) -> str:
    _ssym, sname_raw, tparams = xar_split_type_hdr(head(tail(form)))
    kw = xar_env_kw(env)
    pad = xar_sw_indent(lvl)
    cname = xar_sw_lookup_pascal(sname_raw, env, stbl, kw)
    tvars, tpset = xar_disambig_tparams(tparams, kw, True)
    tdecl = ("" if (tvars is None) else ("<" + string_join(tvars, ", ") + ">"))
    stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams)
    fields = xar_struct_fields_ctx(form, stbl_tp, ({} if (tpset is None) else tpset), xar_env_to_mod_ctx(env))
    if (fields is None):
        return (pad + "struct " + cname + tdecl + " {}\n\n")
    else:
        return (pad + "struct " + cname + tdecl + " {\n" + xar_sw_struct_field_lines(fields, al_wrap((lvl + 1)), env, stbl_tp, kw, tpset, None) + pad + "}\n\n")

# Test whether a type expression mentions `tlow` directly or recursively (requiring Swift `indirect enum`).
# local
def xar_sw_ty_mentions_p(ty, tlow: str) -> bool:
    if symbolp(ty):
        _b, nm = xar_strip_bang(string_downcase(str(ty)))
        return al_equal(nm, tlow)
    elif pairp(ty):
        return al_or(xar_sw_ty_mentions_p(head(ty), tlow), lambda: xar_sw_ty_mentions_p(tail(ty), tlow))
    else:
        return None

# Test whether any variant of a `(data ...)` declaration recursively references `tlow`.
# local
def xar_sw_data_recursive_p(variants, tlow: str) -> bool:
    if (not pairp(variants)):
        return None
    else:
        v = head(variants)
        if (pairp(v) and al_truthy(xar_sw_ty_mentions_p(tail(v), tlow))):
            return True
        else:
            return xar_sw_data_recursive_p(tail(variants), tlow)

# Format the associated-value types of a Swift `enum` `case` declaration.
# local
def xar_sw_enum_case_types(fields, env, stbl, kw, tpset, acc) -> str:
    if (not pairp(fields)):
        return string_join(reverse(acc), ", ")
    else:
        _fs, has_ty, ty = xar_split_typed_item(head(fields))
        return xar_sw_enum_case_types(tail(fields), env, stbl, kw, tpset, cons((xar_sw_render_type_tp(ty, kw, env, stbl, tpset) if al_truthy(has_ty) else "Any"), acc))

# Render each variant of a `(data ...)` declaration as a Swift `case name(...)` line.
# local
def xar_sw_render_data_cases(variants, lvl: int, env, stbl, kw, tpset, acc) -> str:
    if (not pairp(variants)):
        return bytes_concat(reverse(acc))
    else:
        v = head(variants)
        vraw = (str(head(v)) if pairp(v) else str(v))
        cname = xar_sw_member_ident(vraw, kw)
        fields = (tail(v) if pairp(v) else None)
        pad = xar_sw_indent(lvl)
        line = (
            (pad + "case " + cname + "\n")
            if (fields is None)
            else (pad + "case " + cname + "(" + xar_sw_enum_case_types(fields, env, stbl, kw, tpset, None) + ")\n")
        )
        return xar_sw_render_data_cases(tail(variants), lvl, env, stbl, kw, tpset, cons(line, acc))

# Render `(data ...)` as an idiomatic Swift `enum` (or `indirect enum` when self-recursive).
# local
def xar_sw_render_data_env(form, lvl: int, env, stbl) -> str:
    _tsym, tname_raw, tparams = xar_split_type_hdr(head(tail(form)))
    kw = xar_env_kw(env)
    pad = xar_sw_indent(lvl)
    tname = xar_sw_lookup_pascal(tname_raw, env, stbl, kw)
    vs = tail(tail(form))
    is_rec = xar_sw_data_recursive_p(vs, string_downcase(tname_raw))
    tvars, tpset = xar_disambig_tparams(tparams, kw, True)
    tdecl = ("" if (tvars is None) else ("<" + string_join(tvars, ", ") + ">"))
    stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams)
    return (pad + ("indirect enum " if al_truthy(is_rec) else "enum ") + tname + tdecl + " {\n" + xar_sw_render_data_cases(vs, al_wrap((lvl + 1)), env, stbl_tp, kw, tpset, None) + pad + "}\n\n")

# Render `(type Alias Target)` as a Swift `typealias`.
# local
def xar_sw_render_type_alias_env(form, lvl: int, env, stbl) -> str:
    _tsym, tname_raw, tparams = xar_split_type_hdr(head(tail(form)))
    kw = xar_env_kw(env)
    pad = xar_sw_indent(lvl)
    cname = xar_sw_lookup_pascal(tname_raw, env, stbl, kw)
    tvars, tpset = xar_disambig_tparams(tparams, kw, True)
    tdecl = ("" if (tvars is None) else ("<" + string_join(tvars, ", ") + ">"))
    stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams)
    rhs = xar_sw_render_type_tp(head(tail(tail(form))), kw, env, stbl_tp, tpset)
    return (pad + "typealias " + cname + tdecl + " = " + rhs + "\n\n")

# Render a trait method requirement line inside a Swift `protocol`.
# local
def xar_sw_trait_methods(ms, lvl: int, env, stbl, kw, tpset, acc) -> str:
    if (ms is None):
        return bytes_concat(reverse(acc))
    else:
        mraw, params, has_ret, ret = xar_trait_method_parts(head(ms))
        pn, pt, _hr, _pr, _uq, _e2 = xar_sw_bind_params(params, None, env, stbl)
        rty = (xar_sw_render_type_tp(ret, kw, env, stbl, tpset) if al_truthy(has_ret) else "Any")
        return xar_sw_trait_methods(tail(ms), lvl, env, stbl, kw, tpset, cons(
            (xar_sw_indent(lvl) + "func " + xar_sw_sanitize_ident(mraw, kw) + "(" + xar_sw_fmt_fn_params(pn, pt, None, None) + ") -> " + rty + "\n"),
            acc
        ))

# Render a `(trait ...)` declaration as a Swift `protocol` (dispatching Wave-T15 traits to witness protocols).
# local
def xar_sw_render_trait_env(f, lvl: int, env, stbl) -> str:
    if al_truthy(xar_t18b_trait_is_dyn_p(f)):
        return xar_t18b_sw_dyn_trait(f, lvl, env, stbl)
    elif al_truthy(xar_t15_trait_p(f)):
        return (xar_t18b_trait_eff_comment(f, (xar_sw_indent(lvl) + "// ")) + xar_t15_sw_render_trait(f, lvl, env, stbl))
    else:
        traw, tyvar = xar_trait_hdr(f)
        kw = xar_env_kw(env)
        pad = xar_sw_indent(lvl)
        tname = xar_sw_lookup_pascal(traw, env, stbl, kw)
        tpset = (None if al_equal(tyvar, "") else map_put({}, tyvar, "Self"))
        stbl_tp = xar_stbl_with_tpset(stbl, tpset)
        return (xar_t18b_trait_eff_comment(f, (pad + "// ")) + pad + "protocol " + tname + " {\n" + xar_sw_trait_methods(xar_trait_methods(f), al_wrap((lvl + 1)), env, stbl_tp, kw, tpset, None) + pad + "}\n\n")

# Render an `(impl ...)` block in Swift (dispatching Wave-T15 impls to concrete `enum` or generic `struct` witnesses).
# local
def xar_sw_render_impl_env(f, lvl: int, in_mod: bool, env, stbl) -> str:
    if al_truthy(xar_t15_impl_p(f, env, stbl)):
        return xar_t15_sw_render_impl(f, lvl, env, stbl)
    else:
        traw, ty = xar_impl_hdr(f)
        pad = xar_sw_indent(lvl)
        hdr = (pad + "// impl (" + xar_sanitize_comment((traw + " " + xar_ty_expr_label(ty)), None) + ")\n")
        ds = xar_impl_members(f)
        return (hdr + xar_sw_render_impl_bodies(ds, lvl, in_mod, env, stbl, None))

# Render each method of an `(impl ...)` block as a Swift function.
# local
def xar_sw_render_impl_bodies(ds, lvl: int, in_mod: bool, env, stbl, acc) -> str:
    if (ds is None):
        return bytes_concat(reverse(acc))
    else:
        return xar_sw_render_impl_bodies(tail(ds), lvl, in_mod, env, stbl, cons(xar_sw_render_defun_env(head(ds), "pub", lvl, in_mod, env, stbl), acc))

# Render an external `(import ...)` form as a Swift comment while eliding inline module imports.
# local
def xar_sw_render_import(args, lvl: int, stbl) -> str:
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
            return (xar_sw_indent(lvl) + "// import " + xar_sanitize_comment((mraw + ap + op), None) + "\n\n")

# Render an inline `(module M ...)` block as a Swift `enum ModName { ... }` namespace.
# local
def xar_sw_render_module_env(form, lvl: int, env, stbl, annotate, docmap, doc_pfx) -> str:
    mname = str(head(tail(form)))
    mlow = string_downcase(mname)
    kw = xar_env_kw(env)
    pad = xar_sw_indent(lvl)
    ns = xar_sw_mod_ns(mlow, kw)
    body = tail(tail(form))
    menv0 = xar_env_with_mod(xar_env_with_used(xar_sw_env_empty(stbl), xar_env_used(env)), mlow, {}, {})
    menv = xar_sw_env_seed_top_defs(body, menv0, stbl)
    bstr = xar_sw_render_top_loop(body, stbl, annotate, menv, docmap, doc_pfx, al_wrap((lvl + 1)), True, 0, None)
    return (pad + "enum " + ns + " {\n" + bstr + pad + "}\n\n")

# Dispatch a top-level or module form to its Swift declaration renderer.
# local
def xar_sw_render_top_form(f, lvl: int, in_mod: bool, env, stbl, annotate, docmap, doc_pfx, idx) -> str:
    if (pairp(f) and symbolp(head(f))):
        hn = str(head(f))
        flen = xar_proper_list_len(f)
        pad = xar_sw_indent(lvl)
        if ((flen >= 3) and
            (((al_equal(hn, "defun") or
                        al_equal(hn, "defun-local") or
                        al_equal(hn, "def") or
                        al_equal(hn, "def-")) and
                    al_truthy(xar_fn_hdr_p(head(tail(f))))) or
                (al_equal(hn, "defmacro") and symbolp(head(tail(f)))))):
            ktag = ("local" if al_truthy(xar_str_eq2(hn, "defun-local", "def-")) else ("macro" if al_equal(hn, "defmacro") else "pub"))
            return xar_sw_render_defun_env(f, ktag, lvl, in_mod, env, stbl)
        elif (al_truthy(xar_str_eq2(hn, "defstruct", "struct")) and
            (flen >= 2) and
            (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
            return xar_sw_render_struct_env(f, lvl, env, stbl)
        elif (al_equal(hn, "data") and
            (flen >= 2) and
            (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
            return xar_sw_render_data_env(f, lvl, env, stbl)
        elif (al_equal(hn, "type") and
            (flen >= 3) and
            (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
            return xar_sw_render_type_alias_env(f, lvl, env, stbl)
        elif al_truthy(xar_t21a_newtype_form_p(f)):
            return xar_t21a_render_sw_decl(f, lvl, env, stbl)
        elif (al_equal(hn, "defvar") and (flen >= 2) and symbolp(head(tail(f)))):
            vnm = xar_sw_sanitize_ident(str(head(tail(f))), xar_env_kw(env))
            vval = (xar_sw_render_expr(head(tail(tail(f))), env, stbl) if (flen >= 3) else "nil")
            return (pad + ("static " if al_truthy(in_mod) else "") + "var " + vnm + " = " + vval + "\n\n")
        elif al_equal(hn, "export"):
            return (pad + "// export: " + xar_sanitize_comment(string_join(xar_export_names(tail(f), None), ", "), None) + "\n\n")
        elif al_equal(hn, "extern-c"):
            return xar_sw_indent_block(xar_render_extern_c(f, env, "swift"), pad)
        elif al_equal(hn, "export-c"):
            return xar_sw_indent_block(xar_render_export_c(f, env, "swift"), pad)
        elif al_equal(hn, "import"):
            return xar_sw_render_import(tail(f), lvl, stbl)
        elif (al_equal(hn, "module") and (flen >= 2) and symbolp(head(tail(f)))):
            cpfx = (("m:" + str(idx) + ":") if al_equal(doc_pfx, "t:") else "")
            return xar_sw_render_module_env(f, lvl, env, stbl, annotate, docmap, cpfx)
        elif al_truthy(xar_trait_form_p(f)):
            return xar_sw_render_trait_env(f, lvl, env, stbl)
        elif al_truthy(xar_impl_form_p(f)):
            return xar_sw_render_impl_env(f, lvl, in_mod, env, stbl)
        else:
            return xar_sw_render_bare_top(f, lvl, in_mod, idx, env, stbl)
    else:
        return xar_sw_render_bare_top(f, lvl, in_mod, idx, env, stbl)

# Emit a bare top-level or module-level expression in Swift, wrapping inside `private static func` when inside a module enum.
# local
def xar_sw_render_bare_top(f, lvl: int, in_mod: bool, idx: int, env, stbl) -> str:
    if al_truthy(in_mod):
        pad = xar_sw_indent(lvl)
        return (pad + "private static func alInit" + str(idx) + "() {\n" + xar_sw_render_stmts([f], "void", al_wrap((lvl + 1)), env, stbl, None) + pad + "}\n\n")
    else:
        return xar_sw_render_stmts([f], "void", lvl, env, stbl, None)

# Indent each line of a docblock or annotation comment block by `pad` when rendering inside a Swift module enum.
# local
def xar_sw_indent_block(s: str, pad: str) -> str:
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
def xar_sw_render_top_loop(forms, stbl, annotate, env, docmap, doc_pfx, lvl: int, in_mod: bool, idx: int, acc) -> str:
    if (forms is None):
        return bytes_concat(reverse(acc))
    else:
        f = head(forms)
        is_imp = (pairp(f) and (symbolp(head(f)) and al_equal(str(head(f)), "import")))
        env2 = (xar_sw_env_apply_import(env, f, stbl) if al_truthy(is_imp) else env)
        code = xar_sw_render_top_form(f, lvl, in_mod, env, stbl, annotate, docmap, doc_pfx, idx)
        if (al_truthy(is_imp) and al_num_eq(al_len(code), 0)):
            return xar_sw_render_top_loop(tail(forms), stbl, annotate, env2, docmap, doc_pfx, lvl, in_mod, al_wrap((idx + 1)), acc)
        else:
            pad = xar_sw_indent(lvl)
            ann = (xar_sw_indent_block(xar_annotate_line(f, "swift"), pad) if al_truthy(annotate) else "")
            doc = xar_sw_indent_block(xar_render_docblock_for(f, docmap, doc_pfx, idx, "swift"), pad)
            return xar_sw_render_top_loop(tail(forms), stbl, annotate, env2, docmap, doc_pfx, lvl, in_mod, al_wrap((idx + 1)), cons(code, cons(doc, cons(ann, acc))))

# Insert `key -> val` into nested prescan table `stbl[tbl]`.
# local
def xar_sw_put_in(stbl, tbl: str, key: str, val):
    m0 = stbl.get(tbl)
    return map_put(stbl, tbl, map_put(({} if (m0 is None) else m0), key, val))

# Collect rendered Swift member field names from a struct field list.
# local
def xar_sw_collect_field_names(fields, kw, acc):
    if (not pairp(fields)):
        return reverse(acc)
    else:
        fsym, _ht, _ty = xar_split_typed_item(head(fields))
        return xar_sw_collect_field_names(tail(fields), kw, cons(xar_sw_member_ident(str(fsym), kw), acc))

# Register Swift `<struct>-<field>` accessors and `<struct>-with-<field>` updaters in `stbl`.
# local
def xar_sw_prescan_struct_fields(mod_pfx, slow: str, sname: str, all_fnms, fields, kw, stbl):
    if (not pairp(fields)):
        return stbl
    else:
        fsym, _ht, _ty = xar_split_typed_item(head(fields))
        flow = string_downcase(str(fsym))
        fnm = xar_sw_member_ident(str(fsym), kw)
        akey = ((slow + "-" + flow) if (mod_pfx is None) else (mod_pfx + "/" + slow + "-" + flow))
        ukey = ((slow + "-with-" + flow) if (mod_pfx is None) else (mod_pfx + "/" + slow + "-with-" + flow))
        s1 = xar_sw_put_in(stbl, "__sw_accs", akey, fnm)
        s2 = xar_sw_put_in(s1, "__sw_upds", ukey, [mod_pfx, sname, all_fnms, fnm])
        return xar_sw_prescan_struct_fields(mod_pfx, slow, sname, all_fnms, tail(fields), kw, s2)

# Register Swift ADT variant constructors (`(vec mod owner case-name is-zero-field owner-key)`) in `stbl`.
# local
def xar_sw_prescan_data_variants(vs, mod_pfx, tname: str, okey: str, kw, stbl):
    if (not pairp(vs)):
        return stbl
    else:
        v = head(vs)
        vraw = (str(head(v)) if pairp(v) else str(v))
        vlow = string_downcase(vraw)
        vkey = (vlow if (mod_pfx is None) else (mod_pfx + "/" + vlow))
        cname = xar_sw_member_ident(vraw, kw)
        is_zero = (al_bool((not pairp(v))) or al_bool((tail(v) is None)))
        s1 = xar_sw_put_in(stbl, "__sw_adts", vkey, [mod_pfx, tname, cname, is_zero, okey])
        return xar_sw_prescan_data_variants(tail(vs), mod_pfx, tname, okey, kw, s1)

# Prescan structs, ADTs, and `-> bool` functions across top-level and inline module forms.
# local
def xar_sw_prescan_extras(forms, mod_pfx, kw, stbl):
    if (forms is None):
        return stbl
    else:
        f = head(forms)
        rem = tail(forms)
        if (not (pairp(f) and symbolp(head(f)))):
            return xar_sw_prescan_extras(rem, mod_pfx, kw, stbl)
        else:
            hn = str(head(f))
            flen = xar_proper_list_len(f)
            if (al_equal(hn, "module") and (flen >= 2) and symbolp(head(tail(f)))):
                s1 = xar_sw_prescan_extras(tail(tail(f)), string_downcase(str(head(tail(f)))), kw, stbl)
                return xar_sw_prescan_extras(rem, mod_pfx, kw, s1)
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
                fkey = (string_downcase(fraw) if (mod_pfx is None) else (mod_pfx + "/" + string_downcase(fraw)))
                s1 = (xar_sw_put_in(stbl, "__sw_bfns", fkey, True) if al_truthy(is_b) else stbl)
                s2 = (map_put(s1, ("__t15_ret_" + fkey), raw_ret) if al_truthy(has_ret) else s1)
                return xar_sw_prescan_extras(rem, mod_pfx, kw, s2)
            elif (al_truthy(xar_str_eq2(hn, "struct", "defstruct")) and
                (flen >= 2) and
                (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
                _ssym, sraw, _tps = xar_split_type_hdr(head(tail(f)))
                slow = string_downcase(sraw)
                menv = xar_env_with_mod(xar_sw_env_empty(stbl), mod_pfx, {}, {})
                sname = xar_sw_lookup_pascal(sraw, menv, stbl, kw)
                fields = xar_struct_fields_ctx(f, stbl, {}, xar_env_to_mod_ctx(menv))
                fnms = xar_sw_collect_field_names(fields, kw, None)
                mkey = (("make-" + slow) if (mod_pfx is None) else (mod_pfx + "/make-" + slow))
                pkey = ((slow + "-p") if (mod_pfx is None) else (mod_pfx + "/" + slow + "-p"))
                s1 = xar_sw_put_in(stbl, "__sw_ctors", mkey, [mod_pfx, sname, fnms])
                __th_1 = sname
                __th_2 = [mod_pfx, __th_1]
                __th_3 = xar_sw_put_in(s1, "__sw_preds", pkey, __th_2)
                __th_4 = xar_sw_prescan_struct_fields(mod_pfx, slow, sname, fnms, fields, kw, __th_3)
                return xar_sw_prescan_extras(rem, mod_pfx, kw, __th_4)
            elif (al_equal(hn, "data") and
                (flen >= 3) and
                (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
                _tsym, traw, _tps = xar_split_type_hdr(head(tail(f)))
                menv = xar_env_with_mod(xar_sw_env_empty(stbl), mod_pfx, {}, {})
                tname = xar_sw_lookup_pascal(traw, menv, stbl, kw)
                tlow = string_downcase(traw)
                okey = (tlow if (mod_pfx is None) else (mod_pfx + "/" + tlow))
                s1 = xar_sw_prescan_data_variants(tail(tail(f)), mod_pfx, tname, okey, kw, stbl)
                return xar_sw_prescan_extras(rem, mod_pfx, kw, s1)
            else:
                return xar_sw_prescan_extras(rem, mod_pfx, kw, stbl)

# Emit the Swift header banner comment with function/struct/effect counts.
# local
def xar_sw_render_banner(stats) -> str:
    df = al_at(stats, 0)
    st = al_at(stats, 1)
    ef = al_at(stats, 2)
    eff = xar_format_effects(stats)
    eff_line = ("" if (eff is None) else ("// effects: " + eff + "\n"))
    return ("// Generated by alien-render --lang swift\n" + "// [Alien pure view (swift) | " + str(df) + " fns, " + str(st) + " structs | " + str(ef) + " effectful]\n" + eff_line + "\n")

# Full Swift rendering pipeline combining prescan, injective mangling, native struct/ADT lowering, and UTF-8 hygiene.
def xar_render_swift_program_full(forms0, annotate, cases, docs):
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
                                                                    )(xar_go_fix_utf8((banner + xar_t18_swift_prelude(body) + xar_t21_swift_prelude(body) + body)))
                                                            )(xar_sw_render_top_loop(forms, stbl, annotate, env0, docs, "t:", 0, None, 0, None))
                                                    )(xar_sw_render_banner(stats))
                                            )(xar_sw_env_seed_top_defs(forms, xar_sw_env_empty(stbl), stbl))
                                    )(xar_sw_prescan_extras(forms, None, kw, stbl0))
                            )(xar_t11_stbl(xar_fix_pascal_collisions(map_put(al_at(stats, 7), "__kw_swift", kw)), info, "swift"))
                    )(xar_sw_build_mangle(forms, al_at(stats, 7)))
            )(xar_prescan_with_cases(forms, cases))
    )(*(xar_t11_prepare(forms0, "swift")))
    return (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3), al_at(r, 4))

