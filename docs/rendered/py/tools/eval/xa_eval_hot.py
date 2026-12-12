# [Alien pure view (python) | 91 fns, 0 structs | 43 effectful]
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
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# The monomorphization chain cap, shared with xa-tr-depth-cap in src/xa_comp_traits.aln.
def xae_xat_depth_cap():
    return 16

# Adds the still unseen constrained generics one instance calls to the next breadth-first frontier.
def xae_xat_expand_one(calls, seen, smap, acc):
    if (not pairp(calls)):
        return (acc, seen)
    else:
        nm = head(calls)
        if ((nm in seen) or (smap.get(string_to_symbol(("__xat_gcons:" + nm))) is None)):
            return xae_xat_expand_one(tail(calls), seen, smap, acc)
        else:
            return xae_xat_expand_one(tail(calls), map_put(seen, nm, True), smap, cons(nm, acc))

# Expands a whole frontier into the instances it newly requires.
def xae_xat_expand(frontier, seen, smap, acc):
    if (not pairp(frontier)):
        return (acc, seen)
    else:
        a2, s2 = xae_xat_expand_one(smap.get(string_to_symbol(("__xat_gcalls:" + head(frontier)))), seen, smap, acc)
        return xae_xat_expand(tail(frontier), s2, smap, a2)

# Walks the specialization chain breadth first, failing closed past the depth cap exactly as the compiler's
# instantiation worklist does (an instance already queued is memoized and never deepens the chain).
def xae_xat_bfs(frontier, d: int, seen, smap):
    if (not pairp(frontier)):
        return True
    elif (d > xae_xat_depth_cap()):
        return xae_raise(("Type error: trait specialization depth exceeded while instantiating " + head(frontier)))
    else:
        nf, ns = xae_xat_expand(frontier, seen, smap, None)
        return xae_xat_bfs(nf, al_wrap((d + 1)), ns, smap)

# Seeds the chain walk with the instances one def requests directly, each at depth 1.
def xae_xat_roots(calls, seen, smap, acc):
    if (not pairp(calls)):
        return xae_xat_bfs(acc, 1, seen, smap)
    else:
        nm = head(calls)
        if ((nm in seen) or (smap.get(string_to_symbol(("__xat_gcons:" + nm))) is None)):
            return xae_xat_roots(tail(calls), seen, smap, acc)
        else:
            return xae_xat_roots(tail(calls), map_put(seen, nm, True), smap, cons(nm, acc))

# Stores one `__xat_` registry entry in the type metadata map.
def xae_xat_put(smap, k: str, v):
    return map_put(smap, string_to_symbol(k), v)

# Recognizes top-level declaration and progn forms that are audited by their own handlers rather than as bare expressions.
def xae_xat_decl_head_p(f) -> bool:
    return (
        (
            (
                lambda hn:
                    (
                        al_equal(hn, "defun") or
                        (
                            al_equal(hn, "defun-local") or
                            (
                                al_equal(hn, "def") or
                                (
                                    al_equal(hn, "def-") or
                                    (
                                        al_equal(hn, "struct") or
                                        (
                                            al_equal(hn, "defstruct") or
                                            (
                                                al_equal(hn, "data") or
                                                (
                                                    al_equal(hn, "type") or
                                                    (
                                                        al_equal(hn, "trait") or
                                                        (
                                                            al_equal(hn, "impl") or
                                                            (
                                                                al_equal(hn, "export") or
                                                                (
                                                                    al_equal(hn, "extern-c") or
                                                                    (
                                                                        al_equal(hn, "export-c") or
                                                                        (
                                                                            al_equal(hn, "defmacro") or
                                                                            (
                                                                                al_equal(hn, "progn") or
                                                                                (al_equal(hn, "__xa_mod_priv_meta") or al_equal(hn, "__xa_type_meta"))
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
            )(string_downcase(str(head(f))))
            if symbolp(head(f))
            else None
        )
        if pairp(f)
        else None
    )

# Collects optional refinement predicates from a parameter list so load-time trait audits check them too.
def xae_xat_param_preds(ps, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        p = head(ps)
        return xae_xat_param_preds(tail(ps), (cons(nth(2, p), acc) if (pairp(p) and pairp(tail(p)) and pairp(tail(tail(p)))) else acc))

# Collects type-parameter names from a raw `(name a (b Trait) !e ...)` def header into a lowercase set.
def xae_xat_hdr_tpset_loop(xs, acc):
    if (not pairp(xs)):
        return acc
    else:
        x = head(xs)
        return xae_xat_hdr_tpset_loop(tail(xs), (map_put(acc, string_downcase(str(x)), True) if (symbolp(x) and (not (x is None)) and (not al_truthy(xae_sym_bang_p(x)))) else (map_put(acc, string_downcase(str(head(x))), True) if (pairp(x) and
            symbolp(head(x)) and
            (not (head(x) is None)) and
            (not al_truthy(xae_sym_bang_p(head(x))))) else acc)))

# Prescans one top-level `def`/`def-`/`defun`/`defun-local` signature into `smap` before evaluation,
# recording every user-defined function under `__xat_fn:<name>` (and `__xat_noret:<name>` when untyped)
# so user defs shadowing builtins (including forward defs) never fall back to builtin return types.
def xae_xat_prescan_def(f, smap):
    if ((not pairp(tail(f))) or (not pairp(tail(tail(f)))) or (not pairp(tail(tail(tail(f)))))):
        return smap
    else:
        hdr = head(tail(f))
        fname = (hdr if (symbolp(hdr) and (not (hdr is None))) else (head(hdr) if (pairp(hdr) and symbolp(head(hdr)) and (not (head(hdr) is None))) else None))
        if (fname is None):
            return smap
        else:
            low = string_downcase(str(fname))
            tpset = (xae_xat_hdr_tpset_loop(tail(hdr), {}) if pairp(hdr) else xae_implicit_tpset(smap))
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
            rty = (
                (
                    lambda rpair:
                        xae_xat_decl_tyname(head(rpair), tpset, smap)
                )(xae_split_ret_refinement(head(tail(after)), smap, tpset))
                if (al_truthy(has_ret) and
                    (symbolp(head(tail(after))) or al_truthy(xae_proper_list_p(head(tail(after))))))
                else ""
            )
            s0 = xae_xat_put(smap, ("__xat_fn:" + low), rty)
            if al_truthy(has_ret):
                return s0
            else:
                return xae_xat_put(s0, ("__xat_noret:" + low), True)

# Prescans all top-level user definitions (unwrapping `progn` and `__xa_mod_top`) before evaluation,
# matching the compiler's `xa-tr-collect-sigs` pre-pass.
def xae_xat_prescan_defs(forms, smap):
    if (not pairp(forms)):
        return smap
    else:
        f = head(forms)
        if (not (pairp(f) and symbolp(head(f)))):
            return xae_xat_prescan_defs(tail(forms), smap)
        else:
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "defun") or
                al_equal(hn, "defun-local") or
                al_equal(hn, "def") or
                al_equal(hn, "def-")):
                return xae_xat_prescan_defs(tail(forms), xae_xat_prescan_def(f, smap))
            elif (al_equal(hn, "extern-c") and
                pairp(tail(f)) and
                symbolp(head(tail(f))) and
                (not (head(tail(f)) is None))):
                return xae_xat_prescan_defs(tail(forms), xae_xat_put(smap, ("__xat_fn:" + string_downcase(str(head(tail(f))))), ""))
            elif (al_equal(hn, "progn") and al_truthy(xae_proper_list_p(f))):
                return xae_xat_prescan_defs(tail(forms), xae_xat_prescan_defs(tail(f), smap))
            elif (al_equal(hn, "__xa_mod_top") and pairp(tail(f)) and pairp(tail(tail(f)))):
                return xae_xat_prescan_defs(tail(forms), xae_xat_prescan_defs([nth(2, f)], smap))
            else:
                return xae_xat_prescan_defs(tail(forms), smap)

# Records the metadata both audits read (which defs are untyped, concrete return types, and the constraints,
# parameters and call edges of each constrained generic) and runs static trait/generic audits over the def just added.
def xae_xat_register_def(fname: str, cns, params, tpset, has_ret: bool, rawret, reqs, ens, decs, body, genv):
    low = string_downcase(str(fname))
    smap = xae_genv_structs(genv)
    gen = al_bool((not (cns is None)))
    any_gen = al_bool((not (smap.get(sym("__xat_any_gen")) is None)))
    any_tr = al_bool((not (smap.get(sym("__xat_any_trait")) is None)))
    need = (gen if al_truthy(gen) else any_gen)
    rty = (xae_xat_decl_tyname(rawret, tpset, smap) if al_truthy(has_ret) else "")
    heads = (xae_xat_heads_all(body) if al_truthy(need) else None)
    _au = (
        xae_xat_audit_def_parts(
            body,
            reqs,
            ens,
            decs,
            xae_xat_shadow_params(params, {}, tpset, smap),
            rty,
            smap,
            None
        )
        if (al_truthy(any_gen) or al_truthy(any_tr))
        else True
    )
    _dc = (xae_xat_roots(heads, {}, smap, None) if al_truthy(need) else True)
    s0 = xae_xat_put(smap, ("__xat_fn:" + low), rty)
    s1 = (
        map_del(s0, string_to_symbol(("__xat_noret:" + low)))
        if al_truthy(has_ret)
        else xae_xat_put(s0, ("__xat_noret:" + low), True)
    )
    s2 = (
        s1
        if (not al_truthy(gen))
        else xae_xat_put(xae_xat_put(xae_xat_put(map_put(s1, sym("__xat_any_gen"), True), ("__xat_gcons:" + low), cns), ("__xat_gparams:" + low), params), ("__xat_gcalls:" + low), heads)
    )
    if al_eq(s2, smap):
        return genv
    else:
        return xae_genv_with_structs(genv, s2)

# Audits one top-level `def`/`defun`/`def-`/`defun-local` form during the post-load whole-program pass.
def xae_xat_audit_top_def(f, smap):
    if ((not pairp(tail(f))) or (not pairp(tail(tail(f)))) or (not pairp(tail(tail(tail(f)))))):
        return True
    else:
        args = tail(f)
        hinfo = xae_parse_fn_hdr(head(args))
        tpset = (al_at(hinfo, 2) if pairp(head(args)) else xae_implicit_tpset(smap))
        effset = al_at(hinfo, 4)
        params = head(tail(args))
        after = tail(tail(args))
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
        rpair = (
            xae_split_ret_refinement(head(tail(after)), smap, tpset)
            if al_truthy(has_ret)
            else cons(None, None)
        )
        rty = (xae_xat_decl_tyname(head(rpair), tpset, smap) if al_truthy(has_ret) else "")
        rpred = tail(rpair)
        after1 = (tail(tail(after)) if al_truthy(has_ret) else after)
        rem = xae_split_defun_cap(after1, effset)
        cinfo = xae_split_contracts_loop(rem, None, None, None)
        reqs = append(xae_xat_param_preds(params, None), al_at(cinfo, 0))
        ens0 = al_at(cinfo, 1)
        ens = (ens0 if (rpred is None) else cons(rpred, ens0))
        decs = al_at(cinfo, 2)
        body = al_at(cinfo, 3)
        sh0 = xae_xat_shadow_params(params, {}, tpset, smap)
        if (al_vec_get_or(hinfo, 6, None) is None):
            xae_tcall_chk_body(body, params, tpset, al_at(hinfo, 5), smap)
        else:
            True
        xae_xat_audit_def_parts(body, reqs, ens, decs, sh0, rty, smap, True)
        if (not (smap.get(sym("__xat_any_gen")) is None)):
            return xae_xat_roots(xae_xat_heads_all(body), {}, smap, None)
        else:
            return True

# Audits the method bodies of one top-level `impl` form during the post-load whole-program pass.
def xae_xat_audit_top_impl(dfs, smap):
    if (not pairp(dfs)):
        return True
    else:
        d = head(dfs)
        if (pairp(d) and al_truthy(xae_impl_def_head_p(head(d)))):
            xae_xat_audit_top_def(d, smap)
        else:
            True
        return xae_xat_audit_top_impl(tail(dfs), smap)

# Audits one top-level expanded form after all traits, impls, and constrained generics are registered.
def xae_xat_audit_top_form(f, smap):
    if (not (pairp(f) and symbolp(head(f)))):
        xae_xat_audit_form(f, {}, smap, True)
        return True
    else:
        hn = string_downcase(str(head(f)))
        if (al_equal(hn, "defun") or
            al_equal(hn, "defun-local") or
            al_equal(hn, "def") or
            al_equal(hn, "def-")):
            return xae_xat_audit_top_def(f, smap)
        elif al_equal(hn, "impl"):
            return xae_t18b_audit_top_impl(tail(f), smap)
        elif al_equal(hn, "progn"):
            return xae_xat_audit_program(tail(f), smap)
        elif al_equal(hn, "__xa_mod_top"):
            if (pairp(tail(f)) and pairp(tail(tail(f)))):
                return xae_xat_audit_top_form(nth(2, f), smap)
            else:
                return True
        elif (al_equal(hn, "struct") or
            al_equal(hn, "defstruct") or
            al_equal(hn, "data") or
            al_equal(hn, "type") or
            al_equal(hn, "trait") or
            al_equal(hn, "export") or
            al_equal(hn, "extern-c") or
            al_equal(hn, "export-c") or
            al_equal(hn, "defmacro") or
            al_equal(hn, "__xa_mod_priv_meta") or
            al_equal(hn, "__xa_type_meta")):
            return True
        else:
            xae_xat_audit_form(f, {}, smap, True)
            return True

# Post-load static trait/generic audit over all top-level forms once every trait, impl, and generic is registered.
def xae_xat_audit_program(forms, smap):
    if (not pairp(forms)):
        return True
    else:
        xae_xat_audit_top_form(head(forms), smap)
        return xae_xat_audit_program(tail(forms), smap)

# Prepends the constraint check to a constrained generic's body so every call verifies its traits first.
def xae_tcon_wrap_body(body, tspec):
    if (tspec is None):
        return body
    else:
        return cons([sym("__xae_b_tcon_chk"), [sym("quote"), tspec]], body)

# Parses recv-match clauses and optional trailing ((:after ms) body...) timeout arm.
def xae_parse_recv_clauses_loop(clauses, seen_after, pcls, after_spec):
    if (clauses is None):
        if ((pcls is None) and (seen_after is None)):
            return xae_raise("recv-match: expected at least one clause")
        else:
            return [reverse(pcls), seen_after, after_spec]
    else:
        cl = head(clauses)
        if (not pairp(cl)):
            return xae_raise("recv-match: invalid clause")
        elif al_truthy(seen_after):
            return xae_raise("recv-match: :after clause must be last")
        else:
            c0 = head(cl)
            if (symbolp(c0) and al_equal(string_downcase(str(c0)), ":after")):
                return xae_raise("recv-match: :after clause must be ((:after timeout-ms) body...)")
            elif (pairp(c0) and symbolp(head(c0)) and al_equal(string_downcase(str(head(c0))), ":after")):
                if ((not pairp(tail(c0))) or (not (tail(tail(c0)) is None))):
                    return xae_raise("recv-match: :after expects 1 timeout expression")
                else:
                    return xae_parse_recv_clauses_loop(tail(clauses), True, pcls, cons(head(tail(c0)), tail(cl)))
            else:
                sc = xae_split_match_clause(cl)
                return xae_parse_recv_clauses_loop(tail(clauses), None, cons(sc, pcls), after_spec)

# Detects whether any recv-match arm mentions an ADT variant to apply ADT pattern rules.
def xae_recv_match_adt_p(pcls, smap):
    if (pcls is None):
        return None
    else:
        pat = al_at(head(pcls), 0)
        if al_truthy(xae_is_adt_match_p([[pat]], smap)):
            return True
        else:
            return xae_recv_match_adt_p(tail(pcls), smap)

# Checks all parsed recv-match clauses up front for duplicate pattern binders and asymmetric or-patterns.
def xae_recv_check_pcls(pcls, genv, is_adt):
    if (pcls is None):
        return True
    else:
        npat = xae_norm_top_pat(al_at(head(pcls), 0), is_adt)
        xae_pat_check_dups(npat, genv, {})
        xae_pat_check_ors(npat, genv)
        return xae_recv_check_pcls(tail(pcls), genv, is_adt)

# Walks the post-guard stash `cur` against the pre-guard FIFO envelopes `sf` (which end at the peeked envelope
# `menv`) by envelope identity, returning `(sk-rev tail stolen)`: survivors of the skipped prefix stay tested.
def xae_recv_reconcile_prefix(sf, cur, menv, nsk):
    if (pairp(cur) and (not al_eq(head(sf), menv))):
        if al_eq(head(cur), head(sf)):
            return xae_recv_reconcile_prefix(tail(sf), tail(cur), menv, cons(head(cur), nsk))
        else:
            return xae_recv_reconcile_prefix(tail(sf), cur, menv, nsk)
    elif (pairp(cur) and al_eq(head(cur), menv)):
        return (nsk, tail(cur), None)
    else:
        return (nsk, cur, True)

# Reconciles the post-guard host stash against the installed `saved` envelope list (O(1) when untouched), so
# duplicate `eq`/`equal` messages are never confused across nested receives, rebuilds or unwinds.
def xae_recv_reconcile(post, saved, menv, sk_rev, q):
    if al_eq(post, saved):
        return (sk_rev, q, None)
    else:
        return xae_recv_reconcile_prefix(saved, post, menv, None)

# Tries recv-match arms and their :when guards against one message (envelope `menv`) using unboxed depth `d`,
# preserving the host TLS[65480] FIFO envelope stash across guard unwinds and threading genv updates.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_recv_match_first_arm_d(pcls, msg, menv, lenv, genv, is_adt, sk_rev, q, q0ok, d: int):
    if (pcls is None):
        return (None, genv, sk_rev, q, None, q0ok)
    else:
        sc = head(pcls)
        pat = al_at(sc, 0)
        hasg = al_at(sc, 1)
        guard = al_at(sc, 2)
        body = al_at(sc, 3)
        res = xae_match_pat(xae_norm_top_pat(pat, is_adt), msg, lenv, genv)
        if (res is None):
            return xae_recv_match_first_arm_d(tail(pcls), msg, menv, lenv, genv, is_adt, sk_rev, q, q0ok, d)
        else:
            alenv, ng0 = xae_t18_finish_arm_d(tail(res), lenv, genv, d)
            mg = (
                map_put(ng0, 16, 1)
                if (al_num_eq(xae_genv_hot_redef(ng0), 0) and al_truthy(xae_lenv_has_hot_bi_p(alenv, lenv)))
                else ng0
            )
            if (not al_truthy(hasg)):
                return (cons(alenv, body), mg, sk_rev, q, None, q0ok)
            else:
                saved = xae_rev_append(sk_rev, cons(menv, q))
                __xa_recv_stash_put(saved)
                gv, ng = xae_eval_nt_d(guard, alenv, mg, d)
                post = __xa_recv_stash_take()
                nq0ok = (q0ok if al_eq(post, saved) else None)
                nsk, nq, stolen = xae_recv_reconcile(post, saved, menv, sk_rev, q)
                if al_truthy(gv):
                    return (cons(alenv, body), ng, nsk, nq, stolen, nq0ok)
                elif al_truthy(stolen):
                    return (None, ng, nsk, nq, True, nq0ok)
                else:
                    return xae_recv_match_first_arm_d(tail(pcls), msg, menv, lenv, ng, is_adt, nsk, nq, nq0ok, d)

# Scans host TLS[65480] stashed envelopes, then newly arriving mailbox messages (enveloped on arrival), with depth
# `d`, reusing the untouched incoming stash list on MPSC matches and keeping FIFO order across guard unwinds.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_recv_match_loop_d(pcls, is_adt, deadline, q, sk_rev, q0st, has_after, abody, lenv, genv, d: int):
    q0 = head(q0st)
    q0ok = tail(q0st)
    if pairp(q):
        menv = head(q)
        msg = head(menv)
        nq = tail(q)
        hit, ng, nsk, nq2, stolen, nq0ok = xae_recv_match_first_arm_d(pcls, msg, menv, lenv, genv, is_adt, sk_rev, nq, q0ok, d)
        if al_truthy(hit):
            __xa_recv_stash_put(xae_rev_append(nsk, nq2))
            if (tail(hit) is None):
                return (None, ng)
            else:
                return xae_eval_seq_d(tail(hit), head(hit), ng, d)
        else:
            nq0st = (q0st if al_eq(nq0ok, q0ok) else cons(q0, nq0ok))
            return xae_recv_match_loop_d(pcls, is_adt, deadline, nq2, (nsk if al_truthy(stolen) else cons(menv, nsk)), nq0st, has_after, abody, lenv, ng, d)
    else:
        got, ng1 = xae_recv_mbox_until(deadline, genv)
        if (got is None):
            __xa_recv_stash_put((q0 if al_truthy(q0ok) else (None if (sk_rev is None) else reverse(sk_rev))))
            if (abody is None):
                return (None, ng1)
            else:
                return xae_eval_seq_d(abody, lenv, ng1, d)
        else:
            msg = tail(got)
            menv = cons(msg, None)
            hit, ng2, nsk, nq2, stolen, nq0ok = xae_recv_match_first_arm_d(pcls, msg, menv, lenv, ng1, is_adt, sk_rev, None, q0ok, d)
            if al_truthy(hit):
                __xa_recv_stash_put((q0 if al_truthy(nq0ok) else xae_rev_append(nsk, nq2)))
                if (tail(hit) is None):
                    return (None, ng2)
                else:
                    return xae_eval_seq_d(tail(hit), head(hit), ng2, d)
            else:
                nq0st = (q0st if (q0ok is None) else cons(q0, None))
                return xae_recv_match_loop_d(pcls, is_adt, deadline, nq2, (nsk if al_truthy(stolen) else cons(menv, nsk)), nq0st, has_after, abody, lenv, ng2, d)

# Evaluates selective actor receive (recv-match ...) with explicit depth `d`, host TLS[65480] stash
# preservation across unwinds, fixnum :after timeout parity, and TCO for arm bodies.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_recv_match_d(clauses, lenv, genv, d: int):
    parsed = xae_parse_recv_clauses_loop(clauses, None, None, None)
    pcls = al_at(parsed, 0)
    has_after = al_at(parsed, 1)
    aspec = al_at(parsed, 2)
    is_adt = xae_recv_match_adt_p(pcls, xae_genv_structs(genv))
    xae_recv_check_pcls(pcls, genv, is_adt)
    ams, ng1 = (
    (
        lambda av, ng0:
            (
                lambda iv:
                    ((iv, ng0) if al_truthy(xae_fix61p(iv)) else xae_raise("Expected integer"))
            )(xae_expect_int(av, "recv-match :after"))
    )(*(xae_eval_nt_d(head(aspec), lenv, genv, d)))
    if al_truthy(has_after)
    else (-1, genv)
)
    deadline = (-1 if (not al_truthy(has_after)) else (0 if (ams <= 0) else (lambda cms: (sys_time_ns() + (cms * 1000000)))((1000000000 if (ams > 1000000000) else ams))))
    abody = (tail(aspec) if al_truthy(has_after) else None)
    q = __xa_recv_stash_take()
    return xae_recv_match_loop_d(pcls, is_adt, deadline, q, None, cons(q, True), has_after, abody, lenv, ng1, d)

# Recognizes unshadowable control/effectful builtins that module macro templates shield via __xa_b_* aliases.
def xae_mtp_shielded_bi_p(nm: str) -> bool:
    return (
        al_bool((string_find(nm, "|", 0) < 0)) and
        al_bool((string_find(
            "|error|xa-try|read-file|mmap-file|write-file|append-file|bytes-write-file|sys-exec|proc-spawn|proc-write|proc-read-line|proc-wait|print|print-err|write-stdout|read-line|cli-args|sys-argv|sys-time-ns|sys-wall-seconds|sys-stat|sys-readdir|sys-lstat|sys-readlink|sys-getcwd|sys-mkdir|sys-rename|sys-unlink|make-pid|node-listen|node-connect|unix-listen|unix-accept|unix-connect|unix-read-line|unix-read-line-bounded|unix-write|unix-write-bounded|unix-close|spawn|self|send|recv|recv-timeout|monitor|pmap|xa-write-elf-raw|xa-jit-call|xa-jit-sandbox|xa-jit-sandbox-stats|xa-jit-sandbox-isolated|",
            ("|" + (nm + "|")),
            0
        ) >= 0))
    )

# Extracts the canonical builtin name from a shielded __xa_b_* alias string, or nil when not a shielded alias.
def xae_shielded_bi_alias_name(s: str):
    if ((al_len(s) > 7) and al_num_eq(al_at(s, 0), 95) and al_num_eq(al_at(s, 1), 95)):
        low = string_downcase(s)
        if al_equal(al_sub(low, 0, 7), "__xa_b_"):
            bn = al_sub(low, 7, al_len(low))
            if al_truthy(xae_mtp_shielded_bi_p(bn)):
                return bn
            else:
                return None
        else:
            return None
    else:
        return None

# Standard symbol-head function call path (used when a hot builtin is shadowed, redefined, or called with non-fast arity).
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_call_slow(hd, args, lenv, genv, d: int):
    s = str(hd)
    bn = (
        xae_shielded_bi_alias_name(s)
        if ((al_len(s) > 7) and al_num_eq(al_at(s, 0), 95) and al_num_eq(al_at(s, 1), 95))
        else None
    )
    if al_truthy(bn):
        if ((not al_equal(bn, "error")) and al_truthy(xae_genv_pure_p(genv))):
            return xae_raise(("Undefined variable: " + s))
        else:
            arg_vals, ng1 = xae_eval_args_d(args, lenv, genv, d)
            return xae_dispatch_builtin_d(string_to_symbol(bn), arg_vals, ng1, d)
    else:
        return xae_call_fn_direct_d(xae_env_lookup(hd, lenv, genv), args, lenv, genv, d)

# Inline check that no hot builtin has been globally redefined or lexically shadowed (slot 16 == 0).
# macro
def xae_hot_unshadowed_p(genv):
    return [sym("fx="), [sym("at"), genv, 16], 0]

# Evaluates a single hot operand once, using the caller's binder only inside the fast expression.
# macro
def xae_hot_unary(ctx, arg, expr):
    args = nth(1, ctx)
    lenv = nth(2, ctx)
    genv = nth(3, ctx)
    depth = nth(4, ctx)
    return [sym("if"), [sym("and"), [sym("pairp"), args], [sym("null"), [sym("cdr"), args]], [sym("fx="), [sym("at"), genv, 16], 0]], [sym("bind"), [arg, sym("ng#")], [sym("xae-eval-nt-d"), [sym("car"), args], lenv, genv, depth], [sym("values"), expr, sym("ng#")]], [sym("xae-eval-call-slow"), *ctx]]

# Binds two operands after shape validation, preserving operand order and the resulting environment.
# macro
def xae_bind_evaluated_pair(ctx, names, body):
    args = nth(1, ctx)
    lenv = nth(2, ctx)
    genv = nth(3, ctx)
    depth = nth(4, ctx)
    return [sym("bind"), [head(names), sym("ng#")], [sym("xae-eval-nt-d"), [sym("car"), args], lenv, genv, depth], [sym("bind"), [head(tail(names)), nth(2, names)], [sym("xae-eval-nt-d"), [sym("cadr"), args], lenv, sym("ng#"), depth], body]]

# Chooses direct evaluation only for an unshadowed builtin with exactly two operands.
# macro
def xae_hot_binary(ctx, names, body):
    args = nth(1, ctx)
    genv = nth(3, ctx)
    return [sym("if"), [sym("and"), [sym("pairp"), args], [sym("pairp"), [sym("cdr"), args]], [sym("null"), [sym("cddr"), args]], [sym("fx="), [sym("at"), genv, 16], 0]], [sym("xae-bind-evaluated-pair"), ctx, names, body], [sym("xae-eval-call-slow"), *ctx]]

# Keeps native numeric fast paths specialized and falls back to the original handler for type errors.
# macro
def xae_hot_binop(ctx, op, kind, fallback):
    a = sym("lhs#")
    b = sym("rhs#")
    g = sym("ng#")
    guard = (lambda __xar_k: ([sym("and"), [sym("numberp"), a], [sym("numberp"), b]] if al_equal(__xar_k, sym("int")) else ([sym("and"), [sym("f64p"), a], [sym("f64p"), b]] if al_equal(__xar_k, sym("float")) else ([sym("and"), [sym("fixnump"), a], [sym("fixnump"), b]] if al_equal(__xar_k, sym("fix")) else raise_err("xae-hot-binop: unknown operand kind")))))(kind)
    return [sym("xae-hot-binary"), ctx, [a, b, g], [sym("if"), guard, [sym("values"), [op, a, b], g], [sym("values"), [fallback, [sym("list"), a, b], g], g]]]

# Recognizes an explicit return annotation without consuming or normalizing its syntax.
# local
def xae_return_arrow_p(forms) -> bool:
    return (pairp(forms) and (symbolp(head(forms)) and al_equal(string_downcase(str(head(forms))), "->")))

# Reads the type after an arrow while preserving the caller's missing-body diagnostic.
# local
def xae_return_type_with_body(forms, who: str):
    if (pairp(tail(forms)) and pairp(tail(tail(forms)))):
        return head(tail(forms))
    else:
        return xae_raise((who + " -> requires return type and body"))

# Builds a closure from a lambda, validating its parameter and return annotations in the lexical type scope.
# local
def xae_eval_lambda_form(args, lenv, genv):
    if ((not pairp(args)) or (not pairp(tail(args)))):
        return xae_raise("lambda requires params and body")
    else:
        smap = xae_genv_structs(genv)
        tsent = xae_lenv_find(sym("__xa_tscope"), lenv)
        tpset = ({} if (tsent is None) else head(tail(tsent)))
        effset = ({} if (tsent is None) else tail(tail(tsent)))
        pinfo = xae_parse_lambda_params_rest(head(args), "lambda", smap, tpset, effset)
        params = head(pinfo)
        rest_idx = tail(pinfo)
        after = tail(args)
        has_ret = xae_return_arrow_p(after)
        rawret = (xae_return_type_with_body(after, "lambda") if al_truthy(has_ret) else None)
        rr = (xae_t12e_split_lam_ret(rawret, smap, tpset) if al_truthy(has_ret) else cons(None, None))
        _rchk = (xae_validate_ret_type_nobang(head(rr), smap, tpset, effset) if al_truthy(has_ret) else True)
        _mvchk = (xae_check_ret_values_arity(head(rr), smap, tpset) if al_truthy(has_ret) else True)
        body0 = (tail(tail(after)) if al_truthy(has_ret) else after)
        body = xae_t12e_wrap_lam_body(head(args), tail(rr), body0, smap, tpset)
        ptypes = xae_opt_pts(xae_params_ptypes(head(args), tpset, smap))
        rt = (xae_lam_ret_marker(head(rr), tpset, smap) if al_truthy(has_ret) else None)
        return (xae_make_lam_clo(params, body, lenv, genv, ptypes, rt, rest_idx), genv)

# Defines a global function with its validated signature, contracts, and trait constraints.
# local
def xae_eval_def_form(args, lenv, genv):
    if ((not pairp(args)) or (not pairp(tail(args))) or (not pairp(tail(tail(args))))):
        return xae_raise("defun requires name, params, and body")
    else:
        hinfo = xae_parse_fn_hdr(head(args))
        fname = al_at(hinfo, 0)
        _reserved = xae_chk_reserved_name(fname)
        smap = xae_genv_structs(genv)
        _trm = xae_chk_not_trait_method(fname, smap)
        cns = al_at(hinfo, 5)
        wcons = al_vec_get_or(hinfo, 6, None)
        _sh = xae_t18b_chk_hdr_shorthand(head(args), str(fname), smap)
        _cns = xae_validate_constraints(cns, str(fname), smap)
        _wcns = xae_t18b_validate_where_cons(wcons, str(fname), al_at(hinfo, 2), al_at(hinfo, 4), smap)
        tpset = (al_at(hinfo, 2) if pairp(head(args)) else xae_implicit_tpset(smap))
        effset = al_at(hinfo, 4)
        pinfo = xae_parse_params_with_reqs(head(tail(args)), "defun", smap, tpset, effset)
        params = al_at(pinfo, 0)
        preqs = al_at(pinfo, 1)
        rest_idx = al_at(pinfo, 2)
        after = tail(tail(args))
        has_ret = xae_return_arrow_p(after)
        rawret = (xae_return_type_with_body(after, "defun") if al_truthy(has_ret) else None)
        rpair = (xae_split_ret_refinement(rawret, smap, tpset) if al_truthy(has_ret) else cons(None, None))
        _retchk = (
            xae_validate_and_expand_ret_type(head(rpair), smap, tpset, effset)
            if al_truthy(has_ret)
            else True
        )
        rpred = tail(rpair)
        after1 = (tail(tail(after)) if al_truthy(has_ret) else after)
        rem = xae_split_defun_cap(after1, effset)
        cinfo = xae_split_contracts_loop(rem, None, None, None)
        reqs = append(preqs, al_at(cinfo, 0))
        ens0 = al_at(cinfo, 1)
        ens = (ens0 if (rpred is None) else cons(rpred, ens0))
        decs = al_at(cinfo, 2)
        body = al_at(cinfo, 3)
        _bchk = xae_validate_exprs_types(body, smap, tpset, effset)
        _qchk = xae_validate_exprs_types(reqs, smap, tpset, effset)
        _echk = xae_validate_exprs_types(ens, smap, tpset, effset)
        _dchk = xae_validate_exprs_types(decs, smap, tpset, effset)
        _tcall = (
            xae_tcall_chk_body(body, head(tail(args)), tpset, cns, smap)
            if (wcons is None)
            else xae_t15_chk_def_hdr_and_body(
                str(fname),
                al_at(hinfo, 1),
                cns,
                wcons,
                head(tail(args)),
                has_ret,
                head(rpair),
                body,
                smap
            )
        )
        cbody = xae_tcon_wrap_body(body, xae_tcon_spec(cns, head(tail(args)), None))
        clenv = (
            cons(cons(sym("__xa_tscope"), cons(tpset, effset)), lenv)
            if ((not al_num_eq(al_len(tpset), 0)) or (not al_num_eq(al_len(effset), 0)))
            else lenv
        )
        ptypes = xae_opt_pts(xae_params_ptypes(head(tail(args)), tpset, smap))
        rt = (xae_ret_marker(head(rpair), tpset, smap) if al_truthy(has_ret) else None)
        _vlinchk = xae_t21_chk_sig_anchors(ptypes, rt)
        clo = xae_make_clo_trc(
            params,
            cbody,
            clenv,
            genv,
            str(fname),
            reqs,
            ens,
            decs,
            ptypes,
            rt,
            rest_idx,
            xae_caps_of_def(
                after1,
                effset,
                al_at(hinfo, 3),
                (has_ret if al_truthy(has_ret) else xae_caps_typed_params_p(head(tail(args)))),
                head(tail(args)),
                wcons
            )
        )
        ng0 = xae_env_define_global(fname, clo, genv)
        ng = xae_xat_register_def(fname, cns, head(tail(args)), tpset, has_ret, head(rpair), reqs, ens, decs, body, ng0)
        return (fname, ng)

# Recognizes a plain untyped let binding with exactly one initializer.
# macro
def xae_simple_let_binding_p(binding):
    return [sym("let"), [[sym("b#"), binding]], [sym("and"), [sym("pairp"), sym("b#")], [sym("symbolp"), [sym("car"), sym("b#")]], [sym("pairp"), [sym("cdr"), sym("b#")]], [sym("null"), [sym("cddr"), sym("b#")]]]]

# Read a string byte directly when eligible; otherwise keep the builtin diagnostics.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_hot_byte_d(hd, args, lenv, genv, d: int):
    return xae_hot_binary(hd(args, lenv, genv, d), a(b, ng), (
        (al_at(a, b), ng)
        if (stringp(a) and numberp(b) and (b >= 0) and (b < al_len(a)))
        else (xae_b_byte([a, b], ng), ng)
    ))

# Evaluate only the selected if branch, preserving its tail position.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_if_d(args, lenv, genv, d: int):
    if ((not pairp(args)) or
        (not pairp(tail(args))) or
        (pairp(tail(tail(args))) and (not (tail(tail(tail(args))) is None)))):
        return xae_raise("Malformed if")
    else:
        cv, ng1 = xae_eval_nt_d(head(args), lenv, genv, d)
        if al_truthy(cv):
            return xae_eval_raw_d(head(tail(args)), lenv, ng1, d)
        else:
            rest2 = tail(tail(args))
            if pairp(rest2):
                return xae_eval_raw_d(head(rest2), lenv, ng1, d)
            else:
                return (None, ng1)

# Fast-path unshadowed two- and three-argument addition in evaluation order.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_hot_add_d(hd, args, lenv, genv, d: int):
    if (pairp(args) and pairp(tail(args)) and al_truthy(xae_hot_unshadowed_p(genv))):
        r2 = tail(tail(args))
        if (r2 is None):
            return xae_bind_evaluated_pair(hd(args, lenv, genv, d), a(b, ng), (((a + b), ng) if (numberp(a) and numberp(b)) else (xae_b_add([a, b], ng), ng)))
        elif (pairp(r2) and (tail(r2) is None)):
            return xae_bind_evaluated_pair(hd(args, lenv, genv, d), a(b, ng), (
                lambda c, ng3:
                    (
                        (((a + b) + c), ng3)
                        if (numberp(a) and numberp(b) and numberp(c))
                        else (xae_b_add([a, b, c], ng3), ng3)
                    )
            )(*(xae_eval_nt_d(head(r2), lenv, ng, d))))
        else:
            return xae_eval_call_slow(hd, args, lenv, genv, d)
    else:
        return xae_eval_call_slow(hd, args, lenv, genv, d)

# Fast-path numeric modulo without bypassing type or zero-divisor errors.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_hot_mod_d(hd, args, lenv, genv, d: int):
    return xae_hot_binary(hd(args, lenv, genv, d), a(b, ng), (
        ((a % b), ng)
        if (numberp(a) and numberp(b) and (not al_num_eq(b, 0)))
        else (xae_b_mod([a, b], ng), ng)
    ))

# Walk a list directly for eligible fixnum indices, retaining the general fallback.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_hot_nth_d(hd, args, lenv, genv, d: int):
    return xae_hot_binary(hd(args, lenv, genv, d), idx(lst, ng), (
        ((None if (idx < 0) else xae_nth_walk(idx, lst)), ng)
        if (numberp(idx) and al_truthy(xae_fix61p(idx)))
        else (xae_b_nth([idx, lst], ng), ng)
    ))

# Compare common scalar values directly and respect the current map representation.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_hot_equal_d(hd, args, lenv, genv, d: int):
    return xae_hot_binary(hd(args, lenv, genv, d), a(b, ng), ((al_bool(al_num_eq(a, b)), ng) if (numberp(a) and numberp(b)) else ((True, ng) if (al_eq(a, b) and ((a is None) or symbolp(a) or stringp(a))) else (xae_equal_mode(a, b, xae_genv_plain_maps_p(ng)), ng))))

# Use the plain-map lookup fast path only for eligible maps and environments.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_hot_map_get_d(hd, args, lenv, genv, d: int):
    return xae_hot_binary(hd(args, lenv, genv, d), m(k, ng), (
        (al_map_get_or(m, k, None), ng)
        if (mapp(m) and (not al_truthy(xae_nan_map_p(m))) and al_truthy(xae_genv_plain_maps_p(ng)))
        else (xae_map_get_mode(m, k, ng), ng)
    ))

# Use the plain-map update fast path without changing operand order or fallback.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_hot_map_put_d(hd, args, lenv, genv, d: int):
    if (pairp(args) and
        pairp(tail(args)) and
        pairp(tail(tail(args))) and
        (tail(tail(tail(args))) is None) and
        al_truthy(xae_hot_unshadowed_p(genv))):
        m, ng1 = xae_eval_nt_d(head(args), lenv, genv, d)
        k, ng2 = xae_eval_nt_d(head(tail(args)), lenv, ng1, d)
        v, ng3 = xae_eval_nt_d(head(tail(tail(args))), lenv, ng2, d)
        if (mapp(m) and
            (not al_truthy(xae_nan_map_p(m))) and
            al_truthy(xae_genv_plain_maps_p(ng3)) and
            (stringp(k) or symbolp(k) or numberp(k)) and
            (numberp(v) or stringp(v) or symbolp(v) or (v is None))):
            return (map_put(m, k, v), ng3)
        else:
            return (xae_b_map_put([m, k, v], ng3), ng3)
    else:
        return xae_eval_call_slow(hd, args, lenv, genv, d)

# Tail-call an evaluated callable directly when funcall is unshadowed.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_hot_funcall_d(hd, args, lenv, genv, d: int):
    if (pairp(args) and al_truthy(xae_hot_unshadowed_p(genv))):
        fn, ng1 = xae_eval_nt_d(head(args), lenv, genv, d)
        return xae_call_fn_direct_d(fn, tail(args), lenv, ng1, d)
    else:
        return xae_eval_call_slow(hd, args, lenv, genv, d)

# Tail-apply a callable after validating and flattening the evaluated arguments.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_hot_apply_d(hd, args, lenv, genv, d: int):
    if (pairp(args) and pairp(tail(args)) and al_truthy(xae_hot_unshadowed_p(genv))):
        fn, ng1 = xae_eval_nt_d(head(args), lenv, genv, d)
        if (tail(tail(args)) is None):
            last_l, ng2 = xae_eval_nt_d(head(tail(args)), lenv, ng1, d)
            _tot = xae_walk_apply_tail(last_l, 0, fn)
            return xae_apply_tail_d(fn, last_l, ng2, d)
        else:
            rest_vals, ng2 = xae_eval_args_d(tail(args), lenv, ng1, d)
            return xae_apply_tail_d(fn, xae_flatten_apply_args(fn, rest_vals, None, 0), ng2, d)
    else:
        return xae_eval_call_slow(hd, args, lenv, genv, d)

# Reject execution of opaque static C callbacks in the interpreter.
# local
def xae_eval_ffi_callback(args):
    return xae_raise(("FFI error: cannot execute ffi-callback '" + (str(head(args)) if (pairp(args) and symbolp(head(args))) else "?") + "' in alien-eval interpreter (static C callbacks are an opaque !ffi effect; compile with --out-obj)"))

# Fast-path one or two simple parallel bindings, keeping the body in tail position.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_let_d(args, lenv, genv, d: int):
    if ((not pairp(args)) or (not pairp(tail(args)))):
        return xae_raise("Malformed let")
    else:
        bnds = head(args)
        if (pairp(bnds) and (tail(bnds) is None) and al_truthy(xae_simple_let_binding_p(head(bnds)))):
            b = head(bnds)
            v1 = head(b)
            val1, ng1 = xae_eval_nt_d(head(tail(b)), lenv, genv, d)
            return xae_eval_seq_d(tail(args), cons(cons(v1, val1), lenv), xae_genv_mark_hot_if(v1, ng1), d)
        elif (pairp(bnds) and
            pairp(tail(bnds)) and
            (tail(tail(bnds)) is None) and
            al_truthy(xae_simple_let_binding_p(head(bnds))) and
            al_truthy(xae_simple_let_binding_p(head(tail(bnds)))) and
            (not al_eq(head(head(bnds)), head(head(tail(bnds))))) and
            (not al_equal(string_downcase(str(head(head(bnds)))), string_downcase(str(head(head(tail(bnds)))))))):
            b1 = head(bnds)
            v1 = head(b1)
            b2 = head(tail(bnds))
            v2 = head(b2)
            val1, ng1 = xae_eval_nt_d(head(tail(b1)), lenv, genv, d)
            val2, ng2 = xae_eval_nt_d(head(tail(b2)), lenv, ng1, d)
            ng3 = xae_genv_mark_hot_if(v2, xae_genv_mark_hot_if(v1, ng2))
            return xae_eval_seq_d(tail(args), cons(cons(v2, val2), cons(cons(v1, val1), lenv)), ng3, d)
        else:
            body_env, ng1 = xae_eval_let_bnds_d(bnds, lenv, genv, d, lenv, None, "let")
            return xae_eval_seq_d(tail(args), body_env, ng1, d)

# Evaluate the parallel bindings before running their body in tail position.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_par_let_d(args, lenv, genv, d: int):
    if ((not pairp(args)) or (not pairp(tail(args)))):
        return xae_raise("Malformed par-let")
    else:
        body_env, ng1 = xae_eval_par_let_bnds_d(head(args), lenv, genv, d)
        return xae_eval_seq_d(tail(args), body_env, ng1, d)

# Package evaluated arguments as zero, one, or multiple values.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_values_d(args, lenv, genv, d: int):
    vals, ng1 = xae_eval_args_d(args, lenv, genv, d)
    if (vals is None):
        return (None, ng1)
    elif (tail(vals) is None):
        return (head(vals), ng1)
    else:
        return (cons(xae_mv_sentinel, vals), ng1)

# Unpack the producer values and tail-evaluate the body with typed bindings in scope.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_bind_d(hd, args, lenv, genv, d: int):
    if ((not pairp(args)) or (not pairp(tail(args))) or (not pairp(tail(tail(args))))):
        return xae_raise("mv-let requires vars, producer, and body")
    else:
        smap = xae_genv_structs(genv)
        tsent = xae_lenv_find(sym("__xa_tscope"), lenv)
        tpset = ({} if (tsent is None) else head(tail(tsent)))
        effset = ({} if (tsent is None) else tail(tail(tsent)))
        vars = xae_parse_lambda_bind_params(head(args), string_downcase(str(hd)), smap, tpset, effset)
        prod_e = head(tail(args))
        body = tail(tail(args))
        prod, ng1 = xae_eval_nt_raw_d(prod_e, lenv, genv, d)
        mvals = (tail(prod) if al_truthy(xae_mvp(prod)) else [prod])
        nlenv = xae_bind_mv_vars(vars, mvals, lenv)
        ng2 = (
            map_put(ng1, 16, 1)
            if (al_num_eq(xae_genv_hot_redef(ng1), 0) and al_truthy(xae_any_hot_bi_p(vars)))
            else ng1
        )
        _ok, ng3 = xae_t12_check_bind_list(head(args), nlenv, ng2, string_downcase(str(hd)))
        return xae_eval_seq_d(body, nlenv, ng3, d)

# Evaluate the key once, then dispatch to a matching clause in tail position.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_case_d(args, lenv, genv, d: int):
    if (not pairp(args)):
        return xae_raise("case requires a key expression")
    else:
        kv, ng1 = xae_eval_nt_d(head(args), lenv, genv, d)
        return xae_eval_case_clauses_d(kv, tail(args), lenv, ng1, d)

# Extend the environment sequentially before tail-evaluating the body.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_letstar_d(args, lenv, genv, d: int):
    if ((not pairp(args)) or (not pairp(tail(args)))):
        return xae_raise("let* requires bindings and body")
    else:
        nlenv, ng1 = xae_eval_letstar_bnds_d(head(args), lenv, genv, d)
        return xae_eval_seq_d(tail(args), nlenv, ng1, d)

# Allocate an evaluator cache identity and capture the deferred expression.
# local
def xae_eval_future_form(args, lenv, genv):
    if (pairp(args) and (tail(args) is None)):
        fc = xae_genv_fcache(genv)
        fid = head(fc)
        ng = xae_genv_with_fcache(genv, cons(al_wrap((fid + 1)), tail(fc)))
        return (xae_make_future_id(fid, xae_make_clo(None, [head(args)], lenv, genv, "<future>")), ng)
    else:
        return xae_raise("future expects 1 arg")

# Expand quasiquote with synchronized depth and restore the threaded depth afterwards.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_quasiquote_d(args, lenv, genv, d: int):
    if (pairp(args) and (tail(args) is None)):
        g_sync = xae_sync_depth(genv, d)
        v, ng1 = xae_eval_qq(head(args), 0, lenv, g_sync)
        return (v, xae_unsync_depth(genv, g_sync, ng1))
    else:
        return xae_raise("quasiquote expects 1 arg")

# Validate pipeline steps before evaluation and keep the final step in tail position.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_thread_d(args, lenv, genv, d: int):
    if ((not pairp(args)) or (not al_truthy(xae_proper_list_p(args)))):
        return xae_raise("Syntax error: ->> requires at least 1 argument")
    elif (tail(args) is None):
        return xae_eval_raw_d(head(args), lenv, genv, d)
    else:
        _chk = xae_thread_validate_steps(tail(args))
        v0, ng1 = xae_eval_nt_d(head(args), lenv, genv, d)
        return xae_eval_thread_steps_d(tail(args), v0, lenv, ng1, d)

# Run the evaluator catch boundary with synchronized depth and restore it on return, together with the capability
# context (a `return-val` may unwind out of a callee that narrowed it).
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_catch_return_d(args, lenv, genv, d: int):
    g_sync = xae_sync_depth(genv, d)
    v, ng1 = xae_eval_catch(args, lenv, g_sync)
    return (v, xae_genv_with_caps(xae_unsync_depth(genv, g_sync, ng1), xae_genv_caps(genv)))

# Declare an extern-c binding whose body reports unsupported foreign execution. Every declaration of one binding must
# name the same C symbol and parameter and return types (the compiler's `xa-ffi-validate-externs-loop` rule), recorded
# under `__xae_ffi:<name>`, and may not take a generated newtype helper's name.
# local
def xae_eval_extern_c(args, genv):
    if (not (pairp(args) and symbolp(head(args)) and pairp(tail(args)) and stringp(head(tail(args))))):
        return xae_raise("FFI error: malformed extern-c form; expected (extern-c alien-name \"c_sym\" ((p ty) ...) -> ret)")
    else:
        aname = head(args)
        csym = head(tail(args))
        _rsv = xae_chk_reserved_name(aname)
        _trm = xae_chk_not_trait_method(aname, xae_genv_structs(genv))
        key = ("__xae_ffi:" + string_downcase(str(aname)))
        tl = tail(tail(args))
        sig = [
            csym,
            (nth(2, tl) if (pairp(tl) and pairp(tail(tl)) and pairp(tail(tail(tl)))) else None),
            xae_ffi_param_types((head(tl) if pairp(tl) else None), None)
        ]
        prev = al_map_get_or(xae_genv_structs(genv), string_to_symbol(key), None)
        _dup = (
            True
            if ((prev is None) or al_equal(prev, sig))
            else xae_raise(("FFI error: duplicate extern-c binding " + str(aname) + " with a different C symbol or signature"))
        )
        _nth = xae_t21a_chk_extern_name(aname, xae_genv_structs(genv))
        msg = ("FFI error: cannot execute extern-c function '" + str(aname) + "' (\"" + csym + "\") in alien-eval interpreter (compile with --out-obj)")
        clo = xae_make_clo_tr(
            [sym("_ffi_args")],
            [[sym("error"), msg]],
            None,
            genv,
            str(aname),
            None,
            None,
            None,
            None,
            None,
            0
        )
        ng = xae_env_define_global(aname, clo, genv)
        return (aname, xae_genv_with_structs(ng, xae_xat_put(xae_genv_structs(ng), key, sig)))

# The types of an extern-c parameter list `((p ty) ...)`, in order (names do not take part in a signature).
def xae_ffi_param_types(ps, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        return xae_ffi_param_types(tail(ps), cons((head(tail(head(ps))) if (pairp(head(ps)) and pairp(tail(head(ps)))) else head(ps)), acc))

# Validate the export-c shape without executing any foreign code.
# local
def xae_eval_export_c(args, genv):
    if (not (pairp(args) and stringp(head(args)) and pairp(tail(args)) and symbolp(head(tail(args))))):
        return xae_raise("FFI error: malformed export-c form; expected (export-c \"c_sym\" alien-fn ((p ty) ...) -> ret)")
    else:
        return (None, genv)

# Validate the constrained-generic check against the current environment.
# local
def xae_eval_trait_check_form(args, lenv, genv):
    xae_tcon_check(
        (
            head(tail(head(args)))
            if (pairp(args) and pairp(head(args)) and pairp(tail(head(args))))
            else None
        ),
        lenv,
        genv
    )
    return (True, genv)

# Validate match clauses after evaluating the scrutinee and tail-dispatch to the selected arm.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_match_d(args, lenv, genv, d: int):
    if (not pairp(args)):
        return xae_raise("match requires a scrutinee expression")
    else:
        scrut, ng1 = xae_eval_nt_d(head(args), lenv, genv, d)
        cls = tail(args)
        smap = xae_genv_structs(ng1)
        mode = (sym("typed") if al_truthy(xae_t18_typed_match_p(cls, smap)) else xae_is_adt_match_p(cls, smap))
        xae_validate_match_clauses(cls, ng1, mode, xae_t18_lenv_tpset(lenv))
        return xae_eval_match_clauses_d(scrut, cls, lenv, ng1, mode, d)

# Dispatch internal builtin names after evaluating operands in order.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_internal_builtin_d(hd, args, lenv, genv, d: int):
    arg_vals, ng1 = xae_eval_args_d(args, lenv, genv, d)
    s = str(hd)
    return xae_dispatch_builtin_d(string_to_symbol(al_sub(s, 8, al_len(s))), arg_vals, ng1, d)

# True iff `hd` is neither lexically shadowed in `lenv` nor globally redefined away from its builtin descriptor.
# local
def xae_unshadowed_builtin_p(hd: str, lenv, genv) -> bool:
    return (
        (
            lambda g:
                (
                    (
                        lambda desc:
                            (
                                vecp(desc) and
                                (
                                    al_bool((al_len(desc) >= 2)) and
                                    (al_eq(al_at(desc, 0), sym("xae-builtin")) and al_eq(al_at(desc, 1), hd))
                                )
                            )
                    )(g())
                    if al_truthy(functionp(g))
                    else None
                )
        )(al_map_get_or(xae_genv_bindings(genv), hd, None))
        if (xae_lenv_find(hd, lenv) is None)
        else None
    )

# Mask a literal BigInt shift count only when `hd` still resolves to the unshadowed builtin.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_literal_shift_d(hd, args, lenv, genv, d: int):
    if (pairp(args) and
        pairp(tail(args)) and
        (tail(tail(args)) is None) and
        numberp(head(tail(args))) and
        (not al_truthy(xae_fix61p(head(tail(args))))) and
        al_truthy(xae_unshadowed_builtin_p(hd, lenv, genv))):
        return xae_eval_raw_d([hd, head(args), (head(tail(args)) % 64)], lenv, genv, d)
    else:
        return xae_eval_call_slow(hd, args, lenv, genv, d)

# Dense integer jump-table dispatch (codes 1..65 from `genv` slot 19) for all secondary hot builtins and special forms.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_special_code_d(code: int, hd, args, lenv, genv, d: int):
    __xar_case_k = code
    if al_equal(__xar_case_k, 1):
        return xae_eval_hot_byte_d(hd, args, lenv, genv, d)
    elif al_equal(__xar_case_k, 2):
        return xae_eval_hot_mod_d(hd, args, lenv, genv, d)
    elif al_equal(__xar_case_k, 3):
        return xae_hot_binop(hd(args, lenv, genv, d), _star_, int, xae_b_mul)
    elif al_equal(__xar_case_k, 4):
        return xae_hot_binop(hd(args, lenv, genv, d), _lt_, int, xae_b_lt)
    elif al_equal(__xar_case_k, 5):
        return xae_hot_binop(hd(args, lenv, genv, d), _gt_, int, xae_b_gt)
    elif al_equal(__xar_case_k, 6):
        return xae_hot_binop(hd(args, lenv, genv, d), _lt__eq_, int, xae_b_le)
    elif al_equal(__xar_case_k, 7):
        return xae_hot_binop(hd(args, lenv, genv, d), _gt__eq_, int, xae_b_ge)
    elif al_equal(__xar_case_k, 8):
        return xae_hot_unary(hd(args, lenv, genv, d), a, xae_safe_car(xae_safe_cdr(a, "cadr"), "cadr"))
    elif al_equal(__xar_case_k, 9):
        return xae_hot_unary(hd(args, lenv, genv, d), a, xae_safe_cdr(xae_safe_cdr(a, "cddr"), "cddr"))
    elif al_equal(__xar_case_k, 10):
        return xae_eval_hot_nth_d(hd, args, lenv, genv, d)
    elif al_equal(__xar_case_k, 11):
        return xae_hot_unary(hd(args, lenv, genv, d), a, numberp(a))
    elif al_equal(__xar_case_k, 12):
        return xae_hot_unary(hd(args, lenv, genv, d), a, symbolp(a))
    elif al_equal(__xar_case_k, 13):
        return xae_hot_unary(hd(args, lenv, genv, d), a, pairp(a))
    elif al_equal(__xar_case_k, 14):
        return xae_hot_unary(hd(args, lenv, genv, d), a, stringp(a))
    elif al_equal(__xar_case_k, 15):
        return xae_eval_hot_equal_d(hd, args, lenv, genv, d)
    elif al_equal(__xar_case_k, 16):
        return xae_eval_hot_map_get_d(hd, args, lenv, genv, d)
    elif al_equal(__xar_case_k, 17):
        return xae_eval_hot_map_put_d(hd, args, lenv, genv, d)
    elif al_equal(__xar_case_k, 18):
        return xae_hot_binop(hd(args, lenv, genv, d), fx_star_, fix, xae_b_fx_mul)
    elif al_equal(__xar_case_k, 19):
        if al_truthy(xae_hot_unshadowed_p(genv)):
            return xae_eval_args_d(args, lenv, genv, d)
        else:
            return xae_eval_call_slow(hd, args, lenv, genv, d)
    elif al_equal(__xar_case_k, 20):
        return xae_hot_unary(hd(args, lenv, genv, d), a, al_bool((a is None)))
    elif al_equal(__xar_case_k, 21):
        return xae_hot_binary(hd(args, lenv, genv, d), a(b, ng2), (al_eq(a, b), ng2))
    elif al_equal(__xar_case_k, 22):
        return xae_eval_hot_funcall_d(hd, args, lenv, genv, d)
    elif al_equal(__xar_case_k, 23):
        return xae_eval_hot_apply_d(hd, args, lenv, genv, d)
    elif al_equal(__xar_case_k, 24):
        return xae_hot_binop(hd(args, lenv, genv, d), f64_plus_, float, xae_b_f64_add)
    elif al_equal(__xar_case_k, 25):
        return xae_hot_binop(hd(args, lenv, genv, d), f64_, float, xae_b_f64_sub)
    elif al_equal(__xar_case_k, 26):
        return xae_hot_binop(hd(args, lenv, genv, d), fx_gt_, fix, xae_b_fx_gt)
    elif al_equal(__xar_case_k, 27):
        return xae_hot_binop(hd(args, lenv, genv, d), fx_lt__eq_, fix, xae_b_fx_le)
    elif al_equal(__xar_case_k, 28):
        return xae_hot_binop(hd(args, lenv, genv, d), fx_gt__eq_, fix, xae_b_fx_ge)
    elif al_equal(__xar_case_k, 29):
        if (pairp(args) and (tail(args) is None)):
            return (head(args), genv)
        else:
            return xae_raise("quote expects 1 arg")
    elif al_equal(__xar_case_k, 30):
        return xae_eval_ffi_callback(args)
    elif al_equal(__xar_case_k, 31):
        return xae_eval_par_let_d(args, lenv, genv, d)
    elif al_equal(__xar_case_k, 32):
        return xae_eval_values_d(args, lenv, genv, d)
    elif al_equal(__xar_case_k, 33):
        return xae_eval_bind_d(hd, args, lenv, genv, d)
    elif al_equal(__xar_case_k, 34):
        return xae_eval_seq_d(args, lenv, genv, d)
    elif al_equal(__xar_case_k, 35):
        return xae_eval_with_arena_d(args, lenv, genv, d)
    elif al_equal(__xar_case_k, 36):
        return xae_eval_and_d(args, lenv, genv, d)
    elif al_equal(__xar_case_k, 37):
        return xae_eval_or_d(args, lenv, genv, d)
    elif al_equal(__xar_case_k, 38):
        return xae_eval_cond_clauses_d(args, lenv, genv, d)
    elif al_equal(__xar_case_k, 39):
        return xae_eval_case_d(args, lenv, genv, d)
    elif al_equal(__xar_case_k, 40):
        return xae_eval_lambda_form(args, lenv, genv)
    elif al_equal(__xar_case_k, 41):
        return xae_eval_letstar_d(args, lenv, genv, d)
    elif al_equal(__xar_case_k, 42):
        return xae_eval_future_form(args, lenv, genv)
    elif al_equal(__xar_case_k, 43):
        return xae_eval_quasiquote_d(args, lenv, genv, d)
    elif al_equal(__xar_case_k, 44):
        return xae_raise("unquote (,) outside quasiquote")
    elif al_equal(__xar_case_k, 45):
        return xae_raise("unquote-splicing (,@) outside quasiquote")
    elif al_equal(__xar_case_k, 46):
        return xae_eval_thread_d(args, lenv, genv, d)
    elif al_equal(__xar_case_k, 47):
        return xae_raise(("Pure error: Alien is strictly pure; " + str(hd) + " is not supported"))
    elif al_equal(__xar_case_k, 48):
        return xae_eval_catch_return_d(args, lenv, genv, d)
    elif al_equal(__xar_case_k, 49):
        g_sync = xae_sync_depth(genv, d)
        v, ng1 = (xae_eval_raw(head(args), lenv, g_sync) if pairp(args) else (None, g_sync))
        if al_truthy(xae_genv_barrier(ng1)):
            return xae_raise("return-val outside catch-return")
        else:
            raise ReturnVal([xae_ret_sentinel, v, ng1])
    elif al_equal(__xar_case_k, 50):
        xae_check_sym_list(args, "export")
        return (None, genv)
    elif al_equal(__xar_case_k, 51):
        return xae_eval_nontop_decl_d(hd, args, lenv, genv, d)
    elif al_equal(__xar_case_k, 52):
        return xae_t18b_eval_pack_dyn_d(args, lenv, genv, d)
    elif al_equal(__xar_case_k, 53):
        return xae_eval_trait_check_form(args, lenv, genv)
    elif al_equal(__xar_case_k, 54):
        return xae_t12e_eval_ref_all_d(args, lenv, genv, d)
    elif al_equal(__xar_case_k, 55):
        return xae_t21a_eval_nt_ok_p(args, lenv, genv, d)
    elif al_equal(__xar_case_k, 56):
        if (al_truthy(xae_lenv_find(hd, lenv)) or (hd in al_at(genv, 0))):
            return xae_eval_call_slow(hd, args, lenv, genv, d)
        elif (pairp(args) and pairp(tail(args))):
            return xae_raise("newtype: a newtype declaration is only allowed at top level or directly inside a module")
        else:
            return xae_eval_nontop_decl_d(hd, args, lenv, genv, d)
    elif al_equal(__xar_case_k, 57):
        return xae_eval_match_d(args, lenv, genv, d)
    elif al_equal(__xar_case_k, 58):
        return xae_eval_recv_match_d(args, lenv, (map_put(genv, 17, None) if al_eq(al_at(genv, 17), sym("plain-maps")) else genv), d)
    elif al_equal(__xar_case_k, 59):
        return xae_t18_eval_some_d(string_downcase(str(hd)), args, lenv, genv, d)
    elif al_equal(__xar_case_k, 60):
        return xae_t18_eval_ifmatch_d(string_downcase(str(hd)), args, lenv, genv, d)
    elif al_equal(__xar_case_k, 61):
        return xae_raise("Module error: module must be at top level")
    elif al_equal(__xar_case_k, 62):
        return xae_raise("Module error: (import ...) is only allowed at top level or inside (module ...)")
    elif al_equal(__xar_case_k, 63):
        return (vec(*args), genv)
    elif al_equal(__xar_case_k, 64):
        return xae_eval_internal_builtin_d(hd, args, lenv, genv, d)
    elif al_equal(__xar_case_k, 65):
        return xae_eval_literal_shift_d(hd, args, lenv, genv, d)
    else:
        return xae_eval_call_slow(hd, args, lenv, genv, d)

# Dispatches the top 12 hottest forms inline and routes all other symbols in O(1) via `genv` slot 19 jump table.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_special_d(hd, args, lenv, genv, d: int):
    __xar_case_k = hd
    if al_equal(__xar_case_k, sym("if")):
        return xae_eval_if_d(args, lenv, genv, d)
    elif al_equal(__xar_case_k, sym("=")):
        return xae_hot_binop(hd(args, lenv, genv, d), _eq_, int, xae_b_num_eq)
    elif al_equal(__xar_case_k, sym("-")):
        return xae_hot_binop(hd(args, lenv, genv, d), _, int, xae_b_sub)
    elif al_equal(__xar_case_k, sym("+")):
        return xae_eval_hot_add_d(hd, args, lenv, genv, d)
    elif al_equal(__xar_case_k, sym("let")):
        return xae_eval_let_d(args, lenv, genv, d)
    elif al_equal(__xar_case_k, sym("fx+")):
        return xae_hot_binop(hd(args, lenv, genv, d), fx_plus_, fix, xae_b_fx_add)
    elif al_equal(__xar_case_k, sym("fx-")):
        return xae_hot_binop(hd(args, lenv, genv, d), fx_, fix, xae_b_fx_sub)
    elif al_equal(__xar_case_k, sym("fx=")):
        return xae_hot_binop(hd(args, lenv, genv, d), fx_eq_, fix, xae_b_fx_eq)
    elif al_equal(__xar_case_k, sym("fx<")):
        return xae_hot_binop(hd(args, lenv, genv, d), fx_lt_, fix, xae_b_fx_lt)
    elif al_equal(__xar_case_k, sym("fx<=")):
        return xae_hot_binop(hd(args, lenv, genv, d), fx_lt__eq_, fix, xae_b_fx_le)
    elif al_equal(__xar_case_k, sym("cons")):
        return xae_hot_binary(hd(args, lenv, genv, d), a(b, ng2), (cons(a, b), ng2))
    elif al_equal(__xar_case_k, sym("car")):
        return xae_hot_unary(hd(args, lenv, genv, d), a, xae_safe_car(a, "car"))
    elif al_equal(__xar_case_k, sym("cdr")):
        return xae_hot_unary(hd(args, lenv, genv, d), a, xae_safe_cdr(a, "cdr"))
    else:
        code = al_map_get_or(al_at(genv, 19), hd, 0)
        if al_num_eq(code, 0):
            return xae_eval_call_slow(hd, args, lenv, genv, d)
        else:
            return xae_eval_special_code_d(code, hd, args, lenv, genv, d)

# Short-circuiting logical conjunction threading unboxed depth `d` and preserving tail position on the final form.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_and_d(args, lenv, genv, d: int):
    if (args is None):
        return (True, genv)
    elif (tail(args) is None):
        return xae_eval_raw_d(head(args), lenv, genv, d)
    else:
        v, ng = xae_eval_nt_d(head(args), lenv, genv, d)
        if (v is None):
            return (None, ng)
        else:
            return xae_eval_and_d(tail(args), lenv, ng, d)

# Short-circuiting logical disjunction threading unboxed depth `d` and preserving tail position on the final form.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_or_d(args, lenv, genv, d: int):
    if (args is None):
        return (None, genv)
    elif (tail(args) is None):
        return xae_eval_raw_d(head(args), lenv, genv, d)
    else:
        v, ng = xae_eval_nt_d(head(args), lenv, genv, d)
        if al_truthy(v):
            return (v, ng)
        else:
            return xae_eval_or_d(tail(args), lenv, ng, d)

# Evaluates cond clauses sequentially with explicit unboxed depth `d` and tail-position body evaluation.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_cond_clauses_d(cls, lenv, genv, d: int):
    if (cls is None):
        return (None, genv)
    elif pairp(cls):
        cl = head(cls)
        if (not pairp(cl)):
            return xae_raise("Empty cond clause")
        else:
            tst = head(cl)
            body = tail(cl)
            if (symbolp(tst) and al_truthy(xae_cond_default_p(tst, lenv, genv))):
                if (body is None):
                    return (True, genv)
                else:
                    return xae_eval_seq_d(body, lenv, genv, d)
            else:
                cv, ng = xae_eval_nt_d(tst, lenv, genv, d)
                if al_truthy(cv):
                    if (body is None):
                        return (cv, ng)
                    else:
                        return xae_eval_seq_d(body, lenv, ng, d)
                else:
                    return xae_eval_cond_clauses_d(tail(cls), lenv, ng, d)
    else:
        return xae_raise("Malformed cond clauses")

# Converts a parsed vector literal #(e0 ...) into a proper list of elements for AOT-parity case datum lists.
def xae_vec_to_list(v: list[Any], i: int, n: int, acc: list[Any]) -> list[Any]:
    if (i >= n):
        return reverse(acc)
    else:
        return xae_vec_to_list(v, al_wrap((i + 1)), n, cons(al_at(v, i), acc))

# Dispatches case clauses in order with explicit unboxed depth `d` and tail-position body evaluation.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_case_clauses_d(key, cls, lenv, genv, d: int):
    if (cls is None):
        return (None, genv)
    elif pairp(cls):
        cl = head(cls)
        if (not pairp(cl)):
            return xae_raise("Empty or malformed case clause")
        else:
            chd0 = head(cl)
            chd = (
                cons(sym("__xa_vec_lit"), xae_vec_to_list(chd0, 0, al_len(chd0), None))
                if al_truthy(xae_vecp(chd0))
                else chd0
            )
            cbody = tail(cl)
            hit = (True if (al_eq(chd, sym("else")) or al_eq(chd, True)) else (xae_raise("Float literal not allowed as a case key (case keys are symbols, integers and strings; compare floats with f64= in an if)") if al_truthy(xae_case_float_key_p(chd)) else (xae_case_match_list(key, xae_case_check_datums(chd)) if pairp(chd) else (None if (chd is None) else xae_equal(key, chd)))))
            if al_truthy(hit):
                if (cbody is None):
                    return (None, genv)
                else:
                    return xae_eval_seq_d(cbody, lenv, genv, d)
            else:
                return xae_eval_case_clauses_d(key, tail(cls), lenv, genv, d)
    else:
        return xae_raise("Malformed case clauses")

# Evaluates quasiquoted vector elements at nesting depth, handling ,@ splicing at depth 0.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_qq_vec_loop(v, i, n, depth, lenv, genv, acc):
    if (i >= n):
        return (vec(*reverse(acc)), genv)
    else:
        el = al_at(v, i)
        if (al_num_eq(depth, 0) and pairp(el) and al_eq(head(el), sym("unquote-splicing"))):
            if (not (pairp(tail(el)) and (tail(tail(el)) is None))):
                return xae_raise("Malformed unquote-splicing: expects 1 argument")
            else:
                sp, ng1 = xae_eval_nt(head(tail(el)), lenv, genv)
                xae_check_proper_list(sp, "unquote-splicing")
                return xae_eval_qq_vec_loop(v, al_wrap((i + 1)), n, depth, lenv, ng1, append(reverse(sp), acc))
        else:
            ev, ng1 = xae_eval_qq(el, depth, lenv, genv)
            return xae_eval_qq_vec_loop(v, al_wrap((i + 1)), n, depth, lenv, ng1, cons(ev, acc))

# Evaluates quasiquoted __xa_vec_lit element list at nesting depth, handling ,@ splicing at depth 0.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_qq_veclit_loop(xs, depth, lenv, genv, acc):
    if (xs is None):
        return (vec(*reverse(acc)), genv)
    elif (not pairp(xs)):
        return xae_raise("Malformed vector literal")
    else:
        el = head(xs)
        rest = tail(xs)
        if (al_num_eq(depth, 0) and pairp(el) and al_eq(head(el), sym("unquote-splicing"))):
            if (not (pairp(tail(el)) and (tail(tail(el)) is None))):
                return xae_raise("Malformed unquote-splicing: expects 1 argument")
            else:
                sp, ng1 = xae_eval_nt(head(tail(el)), lenv, genv)
                xae_check_proper_list(sp, "unquote-splicing")
                return xae_eval_qq_veclit_loop(rest, depth, lenv, ng1, append(reverse(sp), acc))
        else:
            ev, ng1 = xae_eval_qq(el, depth, lenv, genv)
            return xae_eval_qq_veclit_loop(rest, depth, lenv, ng1, cons(ev, acc))

# Evaluates quasiquote templates tracking nesting depth for nested `, ,, and ,@ forms and vector literals.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_qq(form, depth, lenv, genv):
    if vecp(form):
        return xae_eval_qq_vec_loop(form, 0, al_len(form), depth, lenv, genv, None)
    elif (not pairp(form)):
        return (form, genv)
    else:
        hd = head(form)
        tl = tail(form)
        if al_eq(hd, sym("__xa_vec_lit")):
            return xae_eval_qq_veclit_loop(tl, depth, lenv, genv, None)
        elif al_eq(hd, sym("unquote")):
            if (not (pairp(tl) and (tail(tl) is None))):
                return xae_raise("Malformed unquote: expects 1 argument")
            elif al_num_eq(depth, 0):
                return xae_eval_nt(head(tl), lenv, genv)
            else:
                v, ng = xae_eval_qq(head(tl), al_wrap((depth - 1)), lenv, genv)
                return ([sym("unquote"), v], ng)
        elif al_eq(hd, sym("unquote-splicing")):
            if (not (pairp(tl) and (tail(tl) is None))):
                return xae_raise("Malformed unquote-splicing: expects 1 argument")
            elif al_num_eq(depth, 0):
                return xae_raise("unquote-splicing (,@) only valid inside list quasiquote")
            else:
                v, ng = xae_eval_qq(head(tl), al_wrap((depth - 1)), lenv, genv)
                return ([sym("unquote-splicing"), v], ng)
        elif al_eq(hd, sym("quasiquote")):
            if (not (pairp(tl) and (tail(tl) is None))):
                return xae_raise("Malformed quasiquote: expects 1 argument")
            else:
                v, ng = xae_eval_qq(head(tl), al_wrap((depth + 1)), lenv, genv)
                return ([sym("quasiquote"), v], ng)
        elif (al_num_eq(depth, 0) and pairp(hd) and al_eq(head(hd), sym("unquote-splicing"))):
            if (not (pairp(tail(hd)) and (tail(tail(hd)) is None))):
                return xae_raise("Malformed unquote-splicing: expects 1 argument")
            else:
                sp, ng1 = xae_eval_nt(head(tail(hd)), lenv, genv)
                xae_check_proper_list(sp, "unquote-splicing")
                rest, ng2 = xae_eval_qq(tl, 0, lenv, ng1)
                return (append(sp, rest), ng2)
        else:
            a, ng1 = xae_eval_qq(hd, depth, lenv, genv)
            d, ng2 = xae_eval_qq(tl, depth, lenv, ng1)
            return (cons(a, d), ng2)

# Returns true iff a value is nil or a nil-terminated pair chain.
def xae_proper_list_p(xs):
    if (xs is None):
        return True
    elif pairp(xs):
        return xae_proper_list_p(tail(xs))
    else:
        return None

# Rejects special forms and reserved keywords as ->> thread-last step heads for compiler parity.
def xae_thread_bad_head_p(hn):
    return (
        al_equal(hn, "quote") or
        (
            al_equal(hn, "quasiquote") or
            (
                al_equal(hn, "unquote") or
                (
                    al_equal(hn, "unquote-splicing") or
                    (
                        al_equal(hn, "defmacro") or
                        (
                            al_equal(hn, "__xa_vec_lit") or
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
                                                                                                                        al_equal(hn, "struct") or
                                                                                                                        (
                                                                                                                            al_equal(hn, "defstruct") or
                                                                                                                            (
                                                                                                                                al_equal(hn, "data") or
                                                                                                                                (
                                                                                                                                    al_equal(hn, "newtype") or
                                                                                                                                    (
                                                                                                                                        al_equal(hn, "module") or
                                                                                                                                        (
                                                                                                                                            al_equal(hn, "trait") or
                                                                                                                                            (
                                                                                                                                                al_equal(hn, "impl") or
                                                                                                                                                (
                                                                                                                                                    al_equal(hn, "pack-dyn") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(hn, "import") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(hn, "export") or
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
                                                                                                                                                                                        (al_equal(hn, "future") or (al_equal(hn, "map") or al_equal(hn, "->>")))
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

# Validates that a single ->> pipeline step is a callable symbol or proper list with an allowed head.
def xae_thread_validate_step(step):
    if symbolp(step):
        if ((step is None) or al_truthy(xae_thread_bad_head_p(string_downcase(str(step))))):
            return xae_raise(("Invalid ->> step: " + xae_format_sexp(step)))
        else:
            return True
    elif (pairp(step) and al_truthy(xae_proper_list_p(step))):
        shd = head(step)
        if (pairp(shd) or
            (symbolp(shd) and
                (not (shd is None)) and
                (not al_truthy(xae_thread_bad_head_p(string_downcase(str(shd))))))):
            return True
        else:
            return xae_raise(("Invalid ->> step: " + xae_format_sexp(step)))
    else:
        return xae_raise(("Invalid ->> step: " + xae_format_sexp(step)))

# Validates every step in a ->> pipeline before evaluating its seed expression.
def xae_thread_validate_steps(steps):
    if (steps is None):
        return True
    else:
        xae_thread_validate_step(head(steps))
        return xae_thread_validate_steps(tail(steps))

# Rewrites one ->> step by appending the quoted prior result as its final argument.
def xae_thread_build_step(step, val):
    _chk = xae_thread_validate_step(step)
    qval = [sym("quote"), val]
    if symbolp(step):
        return [step, qval]
    else:
        return append(step, [qval])

# Evaluates a ->> pipeline step-by-step with explicit unboxed depth `d`, preserving tail position on the final step.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_thread_steps_d(steps, val, lenv, genv, d: int):
    if (tail(steps) is None):
        return xae_eval_raw_d(xae_thread_build_step(head(steps), val), lenv, genv, d)
    else:
        nv, ng1 = xae_eval_nt_d(xae_thread_build_step(head(steps), val), lenv, genv, d)
        return xae_eval_thread_steps_d(tail(steps), nv, lenv, ng1, d)

# Core tail-position expression evaluator threading unboxed depth `d` with inline 2-frame lexical hit fast path.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_raw_d(expr, lenv, genv, d: int):
    if symbolp(expr):
        if (pairp(lenv) and al_eq(head(head(lenv)), expr)):
            return (tail(head(lenv)), genv)
        elif (pairp(lenv) and pairp(tail(lenv)) and al_eq(head(head(tail(lenv))), expr)):
            return (tail(head(tail(lenv))), genv)
        else:
            v = xae_env_lookup(expr, lenv, genv)
            return ((xae_chk_not_trait_value(expr, v) if al_truthy(functionp(v)) else v), genv)
    elif (not pairp(expr)):
        return (expr, genv)
    else:
        hd = head(expr)
        args = tail(expr)
        if symbolp(hd):
            return xae_eval_special_d(hd, args, lenv, genv, d)
        else:
            fn, ng1 = xae_eval_nt_d(hd, lenv, genv, d)
            arg_vals, ng2 = xae_eval_args_d(args, lenv, ng1, d)
            return xae_apply_tail_d(fn, arg_vals, ng2, d)

# Core tail-position expression evaluator returning raw values (including multi-value envelopes) and updated genv.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_raw(expr, lenv, genv):
    return xae_eval_raw_d(expr, lenv, genv, xae_genv_depth(genv))

# Evaluates a top-level progn body sequentially, dispatching nested top-level type declarations via xae-eval.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_top_progn(forms, genv, last):
    if (forms is None):
        return (last, genv)
    else:
        v, ng = xae_eval(head(forms), genv)
        return xae_eval_top_progn(tail(forms), ng, v)

# Whether `hd` heads a definition, struct, data, trait, impl or FFI declaration, which only top level declares.
def xae_top_decl_head_p(hd) -> bool:
    __xar_case_k = hd
    if al_equal(__xar_case_k, sym("defun")) or al_equal(__xar_case_k, sym("defun-local")) or al_equal(__xar_case_k, sym("def")) or al_equal(__xar_case_k, sym("def-")) or al_equal(__xar_case_k, sym("extern-c")) or al_equal(__xar_case_k, sym("export-c")) or al_equal(__xar_case_k, sym("defstruct")) or al_equal(__xar_case_k, sym("struct")) or al_equal(__xar_case_k, sym("data")) or al_equal(__xar_case_k, sym("trait")) or al_equal(__xar_case_k, sym("impl")):
        return True
    else:
        return None

# Runs a top-level declaration (`xae-top-decl-head-p`) with its handler.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_top_decl(hd, args, genv):
    __xar_case_k = hd
    if al_equal(__xar_case_k, sym("defun")) or al_equal(__xar_case_k, sym("defun-local")) or al_equal(__xar_case_k, sym("def")) or al_equal(__xar_case_k, sym("def-")):
        return xae_eval_def_form(args, None, genv)
    elif al_equal(__xar_case_k, sym("extern-c")):
        return xae_eval_extern_c(args, genv)
    elif al_equal(__xar_case_k, sym("export-c")):
        return xae_eval_export_c(args, genv)
    elif al_equal(__xar_case_k, sym("defstruct")) or al_equal(__xar_case_k, sym("struct")):
        return xae_eval_defstruct(args, genv)
    elif al_equal(__xar_case_k, sym("data")):
        return xae_eval_data(args, genv)
    elif al_equal(__xar_case_k, sym("trait")):
        return xae_eval_trait(args, genv)
    else:
        return xae_eval_impl(args, genv)

# A declaration head below top level declares nothing: the compiler reads the form as a call, so a local or global
# function of that name is called and an unbound head raises the compiler's own diagnostic.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval_nontop_decl_d(hd, args, lenv, genv, d: int):
    if (al_truthy(xae_lenv_find(hd, lenv)) or (hd in xae_genv_bindings(genv))):
        return xae_eval_call_slow(hd, args, lenv, genv, d)
    else:
        return xae_raise(("Unbound variable: " + str(hd)))

# Top-level single-value expression evaluator in an empty lexical environment, dispatching top-level declarations.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_eval(expr, genv):
    if (pairp(expr) and symbolp(head(expr)) and al_eq(head(expr), sym("type"))):
        return xae_eval_type(tail(expr), genv)
    elif (pairp(expr) and
        symbolp(head(expr)) and
        al_eq(head(expr), sym("progn")) and
        al_truthy(xae_proper_list_p(expr))):
        return xae_eval_top_progn(tail(expr), genv, None)
    elif (pairp(expr) and symbolp(head(expr)) and al_truthy(xae_top_decl_head_p(head(expr)))):
        return xae_eval_top_decl(head(expr), tail(expr), genv)
    else:
        smap = xae_genv_structs(genv)
        if ((not al_truthy(xae_xat_decl_head_p(expr))) and
            ((not (smap.get(sym("__xat_any_gen")) is None)) or
                (not (smap.get(sym("__xat_any_trait")) is None)))):
            xae_xat_audit_form(expr, {}, smap, None)
        else:
            ""
        return xae_eval_nt(expr, None, genv)

# True for an exact borrow head name (lowercased), never a prefix: `&rest` and `&open` are not borrows.
def xae_t18c_bor_head_p(s: str) -> bool:
    return (
        al_equal(s, "&vec") or
        (
            al_equal(s, "&map") or
            (
                al_equal(s, "&record") or
                (
                    al_equal(s, "&strbuf") or
                    (
                        al_equal(s, "&i64-vec") or
                        (
                            al_equal(s, "&f64-vec") or
                            (al_equal(s, "&f32-vec") or (al_equal(s, "&i32-vec") or al_equal(s, "&u8-vec")))
                        )
                    )
                )
            )
        )
    )

# The base type of a borrow type (`(&vec T)` -> `(vec T)`, `&strbuf` -> `strbuf`); any other type unchanged.
def xae_t18c_erase_type(ty):
    if (symbolp(ty) and
        (not (ty is None)) and
        al_truthy(xae_t18c_bor_head_p(string_downcase(str(ty))))):
        return string_to_symbol(al_sub(str(ty), 1, al_len(str(ty))))
    elif (pairp(ty) and
        symbolp(head(ty)) and
        (not (head(ty) is None)) and
        al_truthy(xae_t18c_bor_head_p(string_downcase(str(head(ty)))))):
        return cons(string_to_symbol(al_sub(str(head(ty)), 1, al_len(str(head(ty))))), tail(ty))
    else:
        return ty

# A parameter list with the top-level type of every `(name Type ...)` parameter erased.
def xae_t18c_erase_params(ps, acc):
    if (not pairp(ps)):
        return xae_rev_append_tail(acc, ps)
    else:
        p = head(ps)
        return xae_t18c_erase_params(tail(ps), cons(
            (
                cons(head(p), cons(xae_t18c_erase_type(head(tail(p))), tail(tail(p))))
                if (pairp(p) and pairp(tail(p)))
                else p
            ),
            acc
        ))

# Reverses `acc` in front of an (improper) tail.
def xae_rev_append_tail(acc, tail_2):
    if (acc is None):
        return tail_2
    else:
        return xae_rev_append_tail(tail(acc), cons(head(acc), tail_2))

# One top-level form with borrow parameter types erased: a `def` / `def-` (or long-form alias) has its parameter list
# rewritten, a `(module ...)` has its body rewritten, anything else is unchanged.
def xae_t18c_erase_form(f):
    if (not (pairp(f) and symbolp(head(f)) and (not (head(f) is None)) and pairp(tail(f)))):
        return f
    else:
        h = string_downcase(str(head(f)))
        if ((al_equal(h, "def") or
                al_equal(h, "def-") or
                al_equal(h, "defun") or
                al_equal(h, "defun-local")) and
            pairp(tail(tail(f)))):
            return cons(
                head(f),
                cons(head(tail(f)), cons(xae_t18c_erase_params(head(tail(tail(f))), None), tail(tail(tail(f)))))
            )
        elif al_equal(h, "module"):
            return cons(head(f), cons(head(tail(f)), xae_t18c_erase_forms(tail(tail(f)), None)))
        else:
            return f

# Every top-level form with borrow parameter types erased (`xae-eval-program` runs it first).
def xae_t18c_erase_forms(forms, acc):
    if (not pairp(forms)):
        return xae_rev_append_tail(acc, forms)
    else:
        return xae_t18c_erase_forms(tail(forms), cons(xae_t18c_erase_form(head(forms)), acc))

# Wave-T18 evaluator suite ("t18c"): `&` borrow parameters (top level, `def-`, inside a module, `&record`) are
# validated, erased and evaluated with value semantics, including a lent value read after an update of its owner.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_test_t18c():
    return xae_assert_run(
        "t18c-borrow-params",
        "(def rd ((v (&vec i64)) (s &strbuf) (m (&map str i64)) (p &i64-vec)) -> i64\n         (+ (len v) (+ (strbuf-len s) (+ (map-get-or m \"k\" 0) (i64-vec-ref p 0)))))\n       (def- two ((a (&vec i64)) (b (&vec i64))) -> i64 (+ (len a) (len b)))\n       (module mb (export run) (def run ((r (&record (:a i64)))) -> i64 (get r ':a)))\n       (import mb :as m)\n       (let* ((v (vec 1 2 3)) (n (rd v (strbuf-push-str! (strbuf-new 4) \"ab\") (map \"k\" 5) (i64-vec-make 2 7)))\n              (w (vec-set v 0 9)))\n         (list n (two v w) (at v 0) (at w 0) (m/run (map ':a 4))))",
        [17, 6, 1, 9, 4],
        xae_make_env()
    )

