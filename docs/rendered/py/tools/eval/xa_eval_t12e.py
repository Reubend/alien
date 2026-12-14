# [Alien pure view (python) | 108 fns, 0 structs | 6 effectful]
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

# Capability names a definite effect clause may carry (`!dyn` admits every effect, so it is never definite).
def xae_t12e_cap_name_p(s) -> bool:
    return (
        stringp(s) and
        (
            al_equal(s, "!io") or
            (
                al_equal(s, "!fs-ro") or
                (
                    al_equal(s, "!fs-rw") or
                    (
                        al_equal(s, "!fs") or
                        (
                            al_equal(s, "!net") or
                            (
                                al_equal(s, "!exec") or
                                (
                                    al_equal(s, "!actors") or
                                    (al_equal(s, "!jit") or (al_equal(s, "!try") or al_equal(s, "!ffi")))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# True when every element of a proper list is a capability name.
def xae_t12e_all_caps_p(xs) -> bool:
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    elif al_truthy(xae_t12e_cap_name_p(xae_t12s_nm(head(xs)))):
        return xae_t12e_all_caps_p(tail(xs))
    else:
        return None

# Lowercase capability names of a capability list.
def xae_t12e_cap_names(xs, acc):
    if (not pairp(xs)):
        return xae_t12s_uniq(reverse(acc), None)
    else:
        return xae_t12e_cap_names(tail(xs), cons(xae_t12s_nm(head(xs)), acc))

# Definite effect set of an effect clause or effect type argument: `!pure` is the empty set (nil), a capability
# or a non-empty capability list is its names; an effect variable, `!dyn`, `()` or anything else is `unk`.
def xae_t12e_eff_of(x):
    nm = xae_t12s_nm(x)
    if al_equal(nm, "!pure"):
        return None
    elif al_truthy(xae_t12e_cap_name_p(nm)):
        return [nm]
    elif (pairp(x) and al_truthy(xae_proper_list_p(x)) and al_truthy(xae_t12e_all_caps_p(x))):
        return xae_t12e_cap_names(x, None)
    else:
        return sym("unk")

# Union of two effect name lists.
def xae_t12e_union(a, b):
    return xae_t12s_uniq(append(a, b), None)

# Compiler-style display of an effect set: `()` when empty, the single name, or a parenthesized list.
def xae_t12e_eff_disp(effs) -> str:
    if (effs is None):
        return "()"
    elif (tail(effs) is None):
        return head(effs)
    else:
        return ("(" + xae_t12e_join(effs, "") + ")")

# Space-separated join of effect names in O(N) time.
def xae_t12e_join(xs, acc: str) -> str:
    joined = string_join(xs, " ")
    if al_equal(acc, ""):
        return joined
    elif al_equal(joined, ""):
        return acc
    else:
        return (acc + " " + joined)

# Key under which the audit stores its struct table in its private copy of the declaration map.
def xae_t12e_skey():
    return sym("__xa_t12s_structs")

# Struct table entry #(params fields) of a lowercase struct name, or nil (params are lowercase strings, `!e` kept).
def xae_t12e_struct(nm, smap):
    tbl = smap.get(xae_t12e_skey())
    if (tbl is None):
        return None
    else:
        return tbl.get(nm)

# Field type expressions of a struct form's field list, or `bad` when a field is not a plain `(name T ...)` spec.
def xae_t12e_field_tys(fs, acc):
    if (fs is None):
        return reverse(acc)
    elif (pairp(fs) and
        pairp(head(fs)) and
        al_truthy(xae_t12s_nm(head(head(fs)))) and
        pairp(tail(head(fs))) and
        al_truthy(xae_proper_list_p(head(fs)))):
        return xae_t12e_field_tys(tail(fs), cons(head(tail(head(fs))), acc))
    else:
        return sym("bad")

# Lowercase names of a struct header's parameters.
def xae_t12e_hdr_params(ps, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        return xae_t12e_hdr_params(tail(ps), cons(xae_t12s_nm(head(ps)), acc))

# Records one `struct` / `defstruct` form in the struct table; a malformed one, or a name declared twice, is
# recorded as `bad` so no check relies on it.
def xae_t12e_add_struct(f, acc):
    hdr = head(tail(f))
    nm = (xae_t12s_nm(head(hdr)) if pairp(hdr) else xae_t12s_nm(hdr))
    ps = (xae_t12e_hdr_params(tail(hdr), None) if pairp(hdr) else None)
    fs = xae_t12e_field_tys(tail(tail(f)), None)
    if (nm is None):
        return acc
    elif ((nm in acc) or al_eq(fs, sym("bad")) or (not al_truthy(xae_proper_list_p(f)))):
        return map_put(acc, nm, sym("bad"))
    else:
        return map_put(acc, nm, [ps, fs])

# Collects every top-level struct declaration (inside `progn`, `module` and `__xa_mod_top` wrappers).
def xae_t12e_collect_structs(forms, acc):
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        hn = xae_t12s_hd(f)
        if ((al_equal(hn, "progn") or al_equal(hn, "module")) and al_truthy(xae_proper_list_p(f))):
            return xae_t12e_collect_structs(tail(forms), xae_t12e_collect_structs(tail(f), acc))
        elif (al_equal(hn, "__xa_mod_top") and (xae_proper_list_len_loop(f, 0) >= 3)):
            return xae_t12e_collect_structs(tail(forms), xae_t12e_collect_structs([nth(2, f)], acc))
        elif ((al_equal(hn, "struct") or al_equal(hn, "defstruct")) and pairp(tail(f))):
            return xae_t12e_collect_structs(tail(forms), xae_t12e_add_struct(f, acc))
        else:
            return xae_t12e_collect_structs(tail(forms), acc)

# The one effect parameter of a struct whose header declares exactly that (`(struct (Router !e) ...)`), or nil.
def xae_t12e_sole_eff_param(st):
    if (vecp(st) and
        pairp(al_at(st, 0)) and
        (tail(al_at(st, 0)) is None) and
        stringp(head(al_at(st, 0))) and
        (al_len(head(al_at(st, 0))) > 1) and
        al_num_eq(al_at(head(al_at(st, 0)), 0), 33)):
        return head(al_at(st, 0))
    else:
        return None

# Static type of an annotation the T12 table does not cover: `(S E)` on a struct whose only parameter is an effect
# parameter, with a definite effect argument, is `#(nom s effs)`; a `fn` type with a definite effect clause is
# `#(fnref effs)`; anything else is unknown.
def xae_t12e_app_sty(et, hd: str, smap, tpset):
    n = xae_proper_list_len_loop(tail(et), 0)
    if (hd in tpset):
        return None
    elif ((al_equal(hd, "fn") or al_equal(hd, "function")) and al_num_eq(n, 3)):
        ef = xae_t12e_eff_of(nth(3, et))
        if al_eq(ef, sym("unk")):
            return None
        else:
            return [sym("fnref"), ef]
    elif (al_num_eq(n, 1) and (not (xae_t12e_sole_eff_param(xae_t12e_struct(hd, smap)) is None))):
        ef = xae_t12e_eff_of(head(tail(et)))
        if al_eq(ef, sym("unk")):
            return None
        else:
            return [sym("nom"), hd, ef]
    else:
        return None

# Display of a nominal effect type, `(router !io)`.
def xae_t12e_nom_disp(s) -> str:
    return ("(" + al_at(s, 1) + " " + xae_t12e_eff_disp(al_at(s, 2)) + ")")

# Lower bound on the effects a reference to top-level function `nm` carries (nil when none is known).
def xae_t12e_fn_effs(nm: str, cx):
    return al_map_get_or(xae_t12s_cx_effmap(cx), nm, None)

# Static type of a free symbol naming a top-level function with a known non-empty effect, or nil.
def xae_t12e_sym_sty(nm: str, cx):
    ef = xae_t12e_fn_effs(nm, cx)
    if (ef is None):
        return None
    else:
        return [sym("fnref"), ef]

# Static type of a `lambda` literal whose body definitely performs an effect, or nil.
def xae_t12e_lambda_sty(args, env, cx):
    if (not pairp(args)):
        return None
    else:
        ef = xae_t12e_scan(xae_t12e_push_all(xae_t12s_body(tail(args)), xae_t12s_bind_params(head(args), env, cx), None), cx, None)
        if (ef is None):
            return None
        else:
            return [sym("fnref"), ef]

# Effects one constructor argument lends the struct's effect parameter `ep` through field type `fty`: a `fn`
# field whose effect clause is `ep` takes the argument's function effects, a `(S2 ep)` field its nominal effects.
def xae_t12e_field_effs(fty, ep: str, s):
    if (not (pairp(fty) and al_truthy(xae_proper_list_p(fty)))):
        return None
    elif ((al_equal(xae_t12s_hd(fty), "fn") or al_equal(xae_t12s_hd(fty), "function")) and
        al_num_eq(xae_proper_list_len_loop(fty, 0), 4) and
        al_equal(xae_t12s_nm(nth(3, fty)), ep) and
        al_eq(xae_t12s_tag(s), sym("fnref"))):
        return al_at(s, 1)
    elif (al_num_eq(xae_proper_list_len_loop(fty, 0), 2) and
        al_equal(xae_t12s_nm(head(tail(fty))), ep) and
        al_eq(xae_t12s_tag(s), sym("nom")) and
        al_equal(xae_t12s_hd(fty), al_at(s, 1))):
        return al_at(s, 2)
    else:
        return None

# Union of the effects every constructor argument lends the effect parameter, a lower bound on the instance's.
def xae_t12e_ctor_effs(ftys, args, ep: str, env, cx, acc):
    if ((not pairp(ftys)) or (not pairp(args))):
        return acc
    else:
        return xae_t12e_ctor_effs(tail(ftys), tail(args), ep, env, cx, xae_t12e_union(acc, xae_t12e_field_effs(head(ftys), ep, xae_t12s_sty(head(args), env, cx))))

# Static type of `(make-S a ...)` for a struct whose only parameter is an effect parameter: `#(nom s effs)` with
# the effects its arguments lend that parameter (a lower bound), or nil for any other call.
def xae_t12e_ctor_sty(hn: str, args, env, cx):
    if (not ((al_len(hn) > 5) and al_equal(al_sub(hn, 0, 5), "make-"))):
        return None
    else:
        sn = al_sub(hn, 5, al_len(hn))
        st = xae_t12e_struct(sn, xae_t12s_cx_smap(cx))
        ep = xae_t12e_sole_eff_param(st)
        if ((ep is None) or
            (al_map_get_or(xae_t12s_cx_counts(cx), hn, 0) > 0) or
            (not al_num_eq(xae_proper_list_len_loop(args, 0), xae_proper_list_len_loop(al_at(st, 1), 0)))):
            return None
        else:
            return [sym("nom"), sn, xae_t12e_ctor_effs(al_at(st, 1), args, ep, env, cx, None)]

# Nominal element type shared by every element of a container literal, effects unioned, or nil when an element
# is not a nominal effect type of the same struct.
def xae_t12e_noms_join(xs, env, cx, acc):
    if (not pairp(xs)):
        return acc
    else:
        s = xae_t12s_sty(head(xs), env, cx)
        if (not al_eq(xae_t12s_tag(s), sym("nom"))):
            return None
        elif (acc is None):
            return xae_t12e_noms_join(tail(xs), env, cx, s)
        elif al_equal(al_at(s, 1), al_at(acc, 1)):
            return xae_t12e_noms_join(tail(xs), env, cx, [sym("nom"), al_at(s, 1), xae_t12e_union(al_at(acc, 2), al_at(s, 2))])
        else:
            return None

# Static type of a `(vec e ...)` / `(list e ...)` literal of nominal effect values: `#(vlit nom n)` or `#(llit nom)`
# (flow checks only: `car` of a heterogeneous list keeps its first element's type, never this join).
def xae_t12e_lit_sty(hn: str, args, env, cx):
    j = (xae_t12e_noms_join(args, env, cx, None) if pairp(args) else None)
    if (j is None):
        return None
    elif al_equal(hn, "vec"):
        return [sym("vlit"), j, xae_proper_list_len_loop(args, 0)]
    else:
        return [sym("llit"), j]

# Effects every call of a builtin performs, from the capability table the runtime check uses (`xae-bi-cap-name`,
# mirroring the compiler's `xa-op-required-cap`): `!io`, `!fs-rw`, ... or the parts of a composite such as `io+fs-ro`.
def xae_t12e_bi_effs(hn: str):
    cn = xae_bi_cap_name(hn)
    if (cn is None):
        return None
    else:
        return xae_t12e_cap_parts(cn, 0, 0, None)

# Splits a capability name on `+` into `!`-prefixed effect names.
def xae_t12e_cap_parts(cn: str, start: int, i: int, acc):
    if (i >= al_len(cn)):
        return reverse(cons(("!" + al_sub(cn, start, i)), acc))
    elif al_num_eq(al_at(cn, i), 43):
        return xae_t12e_cap_parts(cn, al_wrap((i + 1)), al_wrap((i + 1)), cons(("!" + al_sub(cn, start, i)), acc))
    else:
        return xae_t12e_cap_parts(cn, start, al_wrap((i + 1)), acc)

# Pushes every expression of a body onto the effect-scan worklist under scope `env`.
def xae_t12e_push_all(xs, env, rem):
    if (not pairp(xs)):
        return rem
    else:
        return xae_t12e_push_all(tail(xs), env, cons(cons(head(xs), env), rem))

# Scope with every symbol of a binder list or pattern bound as an unknown local (over-shadowing only hides calls).
def xae_t12e_shadow(x, env):
    return xae_t12s_bind_all_syms([x], env)

# Scope with the name of every `let` binding bound as an unknown local.
def xae_t12e_shadow_bnds(bnds, env):
    if (not pairp(bnds)):
        return env
    else:
        nm = xae_t12s_bnd_name(head(bnds))
        return xae_t12e_shadow_bnds(tail(bnds), (env if (nm is None) else map_put(env, nm, None)))

# Pushes every `let` binding initializer onto the effect-scan worklist under scope `env`.
def xae_t12e_push_inits(bnds, env, rem):
    if (not pairp(bnds)):
        return rem
    else:
        return xae_t12e_push_inits(tail(bnds), env, (
            cons(cons(head(tail(head(bnds))), env), rem)
            if (pairp(head(bnds)) and pairp(tail(head(bnds))))
            else rem
        ))

# Pushes the bodies of `case` clauses (never their unevaluated keys) onto the effect-scan worklist.
def xae_t12e_push_arms(cls, env, rem):
    if (not pairp(cls)):
        return rem
    else:
        return xae_t12e_push_arms(tail(cls), env, (xae_t12e_push_all(tail(head(cls)), env, rem) if pairp(head(cls)) else rem))

# Effects the head call of one form performs itself: an unshadowed effectful builtin, a top-level function with a
# known effect, or `funcall` / `apply` of a local whose declared `fn` type carries one.
def xae_t12e_head_effs(hn: str, args, env, cx):
    if (hn in env):
        return None
    elif al_truthy(xae_t12s_bi_p(hn, env, cx)):
        if ((al_equal(hn, "funcall") or al_equal(hn, "apply")) and pairp(args) and symbolp(head(args))):
            s = xae_t12s_sty(head(args), env, cx)
            if al_eq(xae_t12s_tag(s), sym("fnref")):
                return al_at(s, 1)
            else:
                return None
        else:
            return xae_t12e_bi_effs(hn)
    else:
        return xae_t12e_fn_effs(hn, cx)

# Worklist scan collecting a lower bound on the effects evaluating the queued `(expr . scope)` items performs.
# Bodies of `lambda`s an expression merely creates are latent and skipped, except a `lambda` applied directly by
# `funcall`; quoted data, `case` keys, nested definitions and pattern-binding forms are skipped too.
def xae_t12e_scan(stk, cx, acc):
    if (not pairp(stk)):
        return acc
    else:
        e = head(head(stk))
        env = tail(head(stk))
        rem = tail(stk)
        hn = xae_t12s_hd(e)
        if (not pairp(e)):
            return xae_t12e_scan(rem, cx, acc)
        elif (hn is None):
            return xae_t12e_scan(xae_t12e_push_all(e, env, rem), cx, acc)
        elif (hn in env):
            return xae_t12e_scan(xae_t12e_push_all(tail(e), env, rem), cx, acc)
        elif (al_truthy(xae_t12s_opaque_p(hn)) or
            al_truthy(xae_t12s_def_head_p(hn)) or
            al_equal(hn, "lambda") or
            al_equal(hn, "match") or
            al_equal(hn, "recv-match")):
            return xae_t12e_scan(rem, cx, acc)
        elif ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and pairp(tail(e))):
            env2 = xae_t12e_shadow_bnds(head(tail(e)), env)
            return xae_t12e_scan(xae_t12e_push_inits(head(tail(e)), (env2 if al_equal(hn, "let*") else env), xae_t12e_push_all(tail(tail(e)), env2, rem)), cx, acc)
        elif ((al_equal(hn, "bind") or al_equal(hn, "mv-let")) and pairp(tail(e)) and pairp(tail(tail(e)))):
            return xae_t12e_scan(cons(
                cons(nth(2, e), env),
                xae_t12e_push_all(tail(tail(tail(e))), xae_t12e_shadow(head(tail(e)), env), rem)
            ), cx, acc)
        elif (al_equal(hn, "let") or
            al_equal(hn, "let*") or
            al_equal(hn, "par-let") or
            al_equal(hn, "bind") or
            al_equal(hn, "mv-let")):
            return xae_t12e_scan(rem, cx, acc)
        elif al_equal(hn, "case"):
            return xae_t12e_scan((
                cons(cons(head(tail(e)), env), xae_t12e_push_arms(tail(tail(e)), env, rem))
                if pairp(tail(e))
                else rem
            ), cx, acc)
        elif (al_equal(hn, "funcall") and
            al_truthy(xae_t12s_bi_p(hn, env, cx)) and
            pairp(tail(e)) and
            al_equal(xae_t12s_hd(head(tail(e))), "lambda") and
            pairp(tail(head(tail(e))))):
            return xae_t12e_scan(xae_t12e_push_all(xae_t12s_body(tail(tail(head(tail(e))))), xae_t12s_bind_params(head(tail(head(tail(e)))), env, cx), xae_t12e_push_all(tail(tail(e)), env, rem)), cx, acc)
        else:
            return xae_t12e_scan(xae_t12e_push_all(tail(e), env, rem), cx, xae_t12e_union(acc, xae_t12e_head_effs(hn, tail(e), env, cx)))

# Top-level definitions in program order (inside `progn`, `module` and `__xa_mod_top` wrappers).
def xae_t12e_top_defs(forms, acc):
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        hn = xae_t12s_hd(f)
        if ((al_equal(hn, "progn") or al_equal(hn, "module")) and al_truthy(xae_proper_list_p(f))):
            return xae_t12e_top_defs(tail(forms), xae_t12e_top_defs(tail(f), acc))
        elif (al_equal(hn, "__xa_mod_top") and (xae_proper_list_len_loop(f, 0) >= 3)):
            return xae_t12e_top_defs(tail(forms), xae_t12e_top_defs([nth(2, f)], acc))
        elif (al_truthy(xae_t12s_def_head_p(hn)) and (not (xae_t12s_def_name(f) is None))):
            return xae_t12e_top_defs(tail(forms), cons(f, acc))
        else:
            return xae_t12e_top_defs(tail(forms), acc)

# Effects one top-level definition's body definitely performs, under the current effect table; nil for a name
# defined more than once or a header with effect parameters (its effect depends on the call).
def xae_t12e_def_effs(f, cx):
    hinfo = xae_parse_fn_hdr(head(tail(f)))
    nm = xae_t12s_def_name(f)
    if ((al_map_get_or(xae_t12s_cx_counts(cx), nm, 0) > 1) or (not (al_at(hinfo, 3) is None))):
        return None
    else:
        cx2 = [
            str(al_at(hinfo, 0)),
            al_at(hinfo, 2),
            xae_t12s_cx_sigs(cx),
            xae_t12s_cx_smap(cx),
            xae_t12s_cx_counts(cx),
            xae_t12s_cx_effmap(cx)
        ]
        return xae_t12e_scan(xae_t12e_push_all(xae_t12s_body(tail(tail(tail(f)))), xae_t12s_bind_params(nth(2, f), {}, cx2), None), cx2, None)

# One round over the top-level definitions: returns (values effmap changed).
def xae_t12e_effs_round(defs, cx, effmap, changed: bool):
    if (not pairp(defs)):
        return (effmap, changed)
    else:
        cx1 = [None, {}, xae_t12s_cx_sigs(cx), xae_t12s_cx_smap(cx), xae_t12s_cx_counts(cx), effmap]
        nm = xae_t12s_def_name(head(defs))
        old = al_map_get_or(effmap, nm, None)
        new = xae_t12e_union(old, xae_t12e_def_effs(head(defs), cx1))
        if al_num_eq(xae_proper_list_len_loop(new, 0), xae_proper_list_len_loop(old, 0)):
            return xae_t12e_effs_round(tail(defs), cx, effmap, changed)
        else:
            return xae_t12e_effs_round(tail(defs), cx, map_put(effmap, nm, new), True)

# Least fixpoint of the per-definition effect lower bounds across the call graph (bounded rounds; stopping early
# only leaves effects out, which never refuses a program).
def xae_t12e_effmap(defs, cx, effmap, rounds: int):
    if (rounds <= 0):
        return effmap
    else:
        m2, changed = xae_t12e_effs_round(defs, cx, effmap, None)
        if al_truthy(changed):
            return xae_t12e_effmap(defs, cx, m2, al_wrap((rounds - 1)))
        else:
            return m2

# True when an annotation makes a definite POSITIVE effect claim that the compiler's `xa-gtyp-eff-claim-p` also
# sees: a definite effect argument of a declared struct, a `fn` type with a definite effect clause (or a claiming
# result), a builtin container, nullable or handle wrapping one, or a declared struct whose fields claim one.
def xae_t12e_claim_p(te, tps, cx, depth: int) -> bool:
    et = xae_t12s_resolve(te, xae_t12s_cx_smap(cx), tps, 32)
    if ((depth <= 0) or (et is None)):
        return None
    elif symbolp(et):
        if (xae_t12s_nm(et) in tps):
            return None
        else:
            return xae_t12e_struct_claim_p(xae_t12s_nm(et), cx, depth)
    elif (not (pairp(et) and al_truthy(xae_proper_list_p(et)) and al_truthy(xae_t12s_nm(head(et))))):
        return None
    elif (xae_t12s_hd(et) in tps):
        return None
    else:
        return xae_t12e_claim_app_p(et, xae_t12s_hd(et), tps, cx, depth)

# `xae-t12e-claim-p` for a type constructor application.
def xae_t12e_claim_app_p(et, hd: str, tps, cx, depth: int) -> bool:
    n = xae_proper_list_len_loop(tail(et), 0)
    if (al_equal(hd, "fn") or al_equal(hd, "function")):
        if al_num_eq(n, 3):
            return (
                True
                if (not al_eq(xae_t12e_eff_of(nth(3, et)), sym("unk")))
                else xae_t12e_claim_p(nth(2, et), tps, cx, al_wrap((depth - 1)))
            )
        elif al_num_eq(n, 2):
            return xae_t12e_claim_p(nth(2, et), tps, cx, al_wrap((depth - 1)))
        else:
            return None
    elif (al_equal(hd, "vec") or
        al_equal(hd, "list") or
        al_equal(hd, "pvec") or
        al_equal(hd, "?") or
        al_equal(hd, "pid")):
        return (xae_t12e_claim_p(head(tail(et)), tps, cx, al_wrap((depth - 1))) if (n >= 1) else None)
    elif al_equal(hd, "map"):
        return (xae_t12e_claim_p(nth(2, et), tps, cx, al_wrap((depth - 1))) if al_num_eq(n, 2) else None)
    elif vecp(xae_t12e_struct(hd, xae_t12s_cx_smap(cx))):
        return al_or(
            xae_t12e_pos_eff_arg_p(hd, tail(et), 0, xae_t12s_cx_smap(cx)),
            lambda: xae_t12e_struct_claim_p(hd, cx, depth)
        )
    else:
        return None

# True when some definite effect argument (`!pure`, a capability or a capability list) of `(S a0 a1 ...)` sits at a
# parameter of struct `S` that occurs in a positive position of its fields: an effect parameter used only where the
# holder supplies values (a callback's parameter) makes no positive claim, as in the compiler's variance rule.
def xae_t12e_pos_eff_arg_p(sn: str, args, idx: int, smap) -> bool:
    if (not pairp(args)):
        return None
    elif ((symbolp(head(args)) or pairp(head(args))) and
        (not al_eq(xae_t12e_eff_of(head(args)), sym("unk"))) and
        al_truthy(head(xae_t12e_param_pol(sn, idx, smap, 6)))):
        return True
    else:
        return xae_t12e_pos_eff_arg_p(sn, tail(args), al_wrap((idx + 1)), smap)

# Polarity of parameter `idx` of declared struct `sn` across its field types, as `(positive-p . negative-p)`: a field
# reads positively, a function type's parameters flip, its result and effect keep the polarity, builtin containers
# keep it, a nested declared struct applies its own parameter's polarity, and any other type constructor is not
# looked into (no occurrence). Depth-bounded; an unknown struct or index is `(nil . nil)`.
def xae_t12e_param_pol(sn: str, idx: int, smap, depth: int):
    st = xae_t12e_struct(sn, smap)
    if ((depth <= 0) or (not vecp(st)) or (idx >= xae_proper_list_len_loop(al_at(st, 0), 0))):
        return cons(None, None)
    else:
        return xae_t12e_occ(xae_t12e_push_pol(al_at(st, 1), True, None), nth(idx, al_at(st, 0)), smap, depth, cons(None, None))

# Pushes each type of a list onto the polarity worklist with polarity `pol`.
def xae_t12e_push_pol(xs, pol: bool, rem):
    if (not pairp(xs)):
        return rem
    else:
        return xae_t12e_push_pol(tail(xs), pol, cons(cons(head(xs), pol), rem))

# Pushes the arguments of a nested declared struct application, each with the polarity its parameter has there.
def xae_t12e_push_nested(sn: str, args, idx: int, pol: bool, smap, depth: int, rem):
    if (not pairp(args)):
        return rem
    else:
        pp = xae_t12e_param_pol(sn, idx, smap, al_wrap((depth - 1)))
        r1 = (cons(cons(head(args), pol), rem) if al_truthy(head(pp)) else rem)
        r2 = (cons(cons(head(args), al_bool((not al_truthy(pol)))), r1) if al_truthy(tail(pp)) else r1)
        return xae_t12e_push_nested(sn, tail(args), al_wrap((idx + 1)), pol, smap, depth, r2)

# Worklist of `(type . positive-p)` items accumulating whether parameter `target` occurs positively / negatively.
def xae_t12e_occ(stk, target, smap, depth: int, acc):
    if (not pairp(stk)):
        return acc
    else:
        ty = head(head(stk))
        pol = tail(head(stk))
        rem = tail(stk)
        hd = xae_t12s_hd(ty)
        if symbolp(ty):
            return xae_t12e_occ(rem, target, smap, depth, (
                (cons(True, tail(acc)) if al_truthy(pol) else cons(head(acc), True))
                if al_equal(xae_t12s_nm(ty), target)
                else acc
            ))
        elif (not (pairp(ty) and al_truthy(xae_proper_list_p(ty)))):
            return xae_t12e_occ(rem, target, smap, depth, acc)
        elif (hd is None):
            return xae_t12e_occ(xae_t12e_push_pol(ty, pol, rem), target, smap, depth, acc)
        elif (al_equal(hd, "fn") or al_equal(hd, "function")):
            return xae_t12e_occ(xae_t12e_push_pol((tail(tail(ty)) if pairp(tail(ty)) else None), pol, xae_t12e_push_pol((head(tail(ty)) if pairp(tail(ty)) else None), al_bool((not al_truthy(pol))), rem)), target, smap, depth, acc)
        elif (al_equal(hd, "vec") or
            al_equal(hd, "list") or
            al_equal(hd, "pvec") or
            al_equal(hd, "?") or
            al_equal(hd, "map") or
            al_equal(hd, "or")):
            return xae_t12e_occ(xae_t12e_push_pol(tail(ty), pol, rem), target, smap, depth, acc)
        elif vecp(xae_t12e_struct(hd, smap)):
            return xae_t12e_occ(xae_t12e_push_nested(hd, tail(ty), 0, pol, smap, depth, rem), target, smap, depth, acc)
        else:
            return xae_t12e_occ(rem, target, smap, depth, acc)

# True when a declared struct's own field types make a definite positive claim (its own parameters claim nothing).
def xae_t12e_struct_claim_p(nm, cx, depth: int) -> bool:
    st = (None if (nm is None) else xae_t12e_struct(nm, xae_t12s_cx_smap(cx)))
    return (
        xae_t12e_fields_claim_p(al_at(st, 1), xae_t12e_tpset(al_at(st, 0), {}), cx, al_wrap((depth - 1)))
        if vecp(st)
        else None
    )

# Set of a struct header's parameter names.
def xae_t12e_tpset(ps, acc):
    if (not pairp(ps)):
        return acc
    else:
        return xae_t12e_tpset(tail(ps), (acc if (head(ps) is None) else map_put(acc, head(ps), True)))

# True when some field type makes a definite positive claim.
def xae_t12e_fields_claim_p(ftys, tps, cx, depth: int) -> bool:
    if (not pairp(ftys)):
        return None
    elif al_truthy(xae_t12e_claim_p(head(ftys), tps, cx, depth)):
        return True
    else:
        return xae_t12e_fields_claim_p(tail(ftys), tps, cx, depth)

# True when nominal source `s` (`#(nom n effs)`) with a non-empty effect lower bound meets a target that resolves
# to the same struct applied to `!pure`.
def xae_t12e_nom_pure_bad_p(te, tps, s, cx) -> bool:
    et = xae_t12s_resolve(te, xae_t12s_cx_smap(cx), tps, 32)
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        head(xae_t12e_param_pol(al_at(s, 1), 0, xae_t12s_cx_smap(cx), 6))
                                        if (not al_eq(xae_t12e_eff_of(head(tail(et))), sym("unk")))
                                        else None
                                    )
                                    if (xae_t12e_eff_of(head(tail(et))) is None)
                                    else None
                                )
                                if (not (al_at(s, 1) in tps))
                                else None
                            )
                            if al_equal(xae_t12s_hd(et), al_at(s, 1))
                            else None
                        )
                        if al_num_eq(xae_proper_list_len_loop(et, 0), 2)
                        else None
                    )
                    if al_truthy(xae_proper_list_p(et))
                    else None
                )
                if pairp(et)
                else None
            )
            if (not (al_at(s, 2) is None))
            else None
        )
        if al_eq(xae_t12s_tag(s), sym("nom"))
        else None
    )

# Element type of a resolved `(vec T ...)` / `(list T)` target with head `hd`, or nil.
def xae_t12e_elem_of(te, tps, cx, hd: str):
    et = xae_t12s_resolve(te, xae_t12s_cx_smap(cx), tps, 32)
    if (pairp(et) and
        al_truthy(xae_proper_list_p(et)) and
        al_equal(xae_t12s_hd(et), hd) and
        pairp(tail(et)) and
        (al_equal(hd, "vec") or (tail(tail(et)) is None))):
        return head(tail(et))
    else:
        return None

# Element type of a source container type: a vector or list literal's join, or a declared container's element.
def xae_t12e_src_elem(s):
    tg = xae_t12s_tag(s)
    if (al_eq(tg, sym("vlit")) or al_eq(tg, sym("llit")) or al_eq(tg, sym("lst"))):
        return al_at(s, 1)
    elif (al_eq(tg, sym("bare")) and (al_len(s) > 3)):
        return al_at(s, 3)
    elif (al_eq(tg, sym("vn")) and (al_len(s) > 4)):
        return al_at(s, 4)
    else:
        return None

# Display of a source type for an effect-flow diagnostic, `(vec (router !io))` style.
def xae_t12e_src_disp(s) -> str:
    tg = xae_t12s_tag(s)
    if al_eq(tg, sym("nom")):
        return xae_t12e_nom_disp(s)
    elif al_eq(tg, sym("vlit")):
        return ("(vec " + xae_t12e_nom_disp(al_at(s, 1)) + ")")
    elif (al_eq(tg, sym("llit")) or al_eq(tg, sym("lst"))):
        return ("(list " + xae_t12e_src_disp(al_at(s, 1)) + ")")
    elif al_eq(tg, sym("any")):
        return "any"
    else:
        return xae_t12s_disp(s)

# True when a source value carrying a definite effect cannot flow into the target: a nominal effect value, or a
# vector / list whose nominal elements carry one, against the same struct applied to `!pure`.
def xae_t12e_eff_src_bad_p(te, tps, s, cx) -> bool:
    tg = xae_t12s_tag(s)
    if al_eq(tg, sym("nom")):
        return xae_t12e_nom_pure_bad_p(te, tps, s, cx)
    elif (al_eq(tg, sym("vlit")) or al_eq(tg, sym("bare")) or al_eq(tg, sym("vn"))):
        el = xae_t12e_elem_of(te, tps, cx, "vec")
        return (xae_t12e_nom_pure_bad_p(el, tps, xae_t12e_src_elem(s), cx) if (not (el is None)) else None)
    elif (al_eq(tg, sym("llit")) or al_eq(tg, sym("lst"))):
        el = xae_t12e_elem_of(te, tps, cx, "list")
        return (xae_t12e_nom_pure_bad_p(el, tps, xae_t12e_src_elem(s), cx) if (not (el is None)) else None)
    else:
        return None

# Display of a target annotation: call-site length and type parameters print as `_`, and a bare declared struct
# prints as `struct:<name>`, as in the compiler's diagnostics.
def xae_t12e_tgt_disp(te, tps, cx, call: bool) -> str:
    et = xae_t12s_resolve(te, xae_t12s_cx_smap(cx), tps, 32)
    if (symbolp(et) and
        (not (xae_t12s_nm(et) in tps)) and
        vecp(xae_t12e_struct(xae_t12s_nm(et), xae_t12s_cx_smap(cx)))):
        return ("struct:" + xae_t12s_nm(et))
    elif (et is None):
        return xae_t12s_fmt(te)
    elif al_truthy(call):
        return xae_t12s_fmt(xae_t12s_subst(et, xae_t12e_under_map(map_keys(tps), {})))
    else:
        return xae_t12s_fmt(et)

# Maps each type parameter name to the `_` placeholder.
def xae_t12e_under_map(ks, acc):
    if (not pairp(ks)):
        return acc
    else:
        return xae_t12e_under_map(tail(ks), map_put(acc, head(ks), sym("_")))

# Error text when source type `s` cannot flow into target annotation `te` for an effect reason, else nil: a value
# with a definite effect against a `!pure` claim, or a definitely-`any` value against any definite positive claim.
def xae_t12e_flow_bad(te, tps, s, cx, call: bool):
    if ((te is None) or (s is None)):
        return None
    elif al_eq(xae_t12s_tag(s), sym("any")):
        if al_truthy(xae_t12e_claim_p(te, tps, cx, 8)):
            return ("expected " + xae_t12e_tgt_disp(te, tps, cx, call) + ", got any")
        else:
            return None
    elif al_truthy(xae_t12e_eff_src_bad_p(te, tps, s, cx)):
        return ("expected " + xae_t12e_tgt_disp(te, tps, cx, call) + ", got " + xae_t12e_src_disp(s))
    else:
        return None

# Definite effect set of a target that resolves to a `fn` type with a definite effect clause (nil for `!pure`),
# or `unk` for every other target.
def xae_t12e_fn_eff(te, tps, cx):
    et = xae_t12s_resolve(te, xae_t12s_cx_smap(cx), tps, 32)
    if (pairp(et) and
        al_truthy(xae_proper_list_p(et)) and
        (al_equal(xae_t12s_hd(et), "fn") or al_equal(xae_t12s_hd(et), "function")) and
        al_num_eq(xae_proper_list_len_loop(et, 0), 4)):
        return xae_t12e_eff_of(nth(3, et))
    else:
        return sym("unk")

# Checks one call argument of static type `s` against parameter annotation `te`. A `fn` parameter with a definite
# effect clause refuses a definitely-`any` value, and a pure one also a function with a definite effect, with the
# compiler's capability diagnostics; every other target goes through `xae-t12e-flow-bad`.
def xae_t12e_chk_arg(callee: str, te, tps, s, cx):
    fe = (sym("unk") if (te is None) else xae_t12e_fn_eff(te, tps, cx))
    if (te is None):
        return True
    elif al_eq(fe, sym("unk")):
        bad = xae_t12e_flow_bad(te, tps, s, cx, True)
        if (bad is None):
            return True
        else:
            return xae_t12s_fail(cx, ("argument to " + callee + " " + bad))
    elif al_eq(xae_t12s_tag(s), sym("any")):
        return xae_raise(("Capability error in " + xae_t12s_cx_fn(cx) + ": polymorphic or dynamic effect argument to " + callee + " exceeds expected " + xae_t12e_eff_disp(fe)))
    elif ((fe is None) and al_eq(xae_t12s_tag(s), sym("fnref")) and (not (al_at(s, 1) is None))):
        return xae_raise(("Capability error in " + xae_t12s_cx_fn(cx) + ": argument to " + callee + " has effect " + xae_t12e_eff_disp(al_at(s, 1)) + " exceeding expected ()"))
    else:
        return True

# Constructor signatures for structs without parameters: `make-<s>` takes the declared field types in order
# (a generic struct's fields mention its parameters, so its constructor is not checked this way).
def xae_t12e_ctor_sigs(ks, smap, counts, sigs):
    if (not pairp(ks)):
        return sigs
    else:
        st = xae_t12e_struct(head(ks), smap)
        cn = ("make-" + head(ks))
        return xae_t12e_ctor_sigs(tail(ks), smap, counts, (
            map_put(sigs, cn, [
                {},
                xae_t12s_param_stys(xae_t12e_pseudo_params(al_at(st, 1), None), smap, {}, None),
                None,
                xae_proper_list_len_loop(al_at(st, 1), 0),
                al_at(st, 1)
            ])
            if (vecp(st) and
                (al_at(st, 0) is None) and
                (not (cn in sigs)) and
                al_num_eq(al_map_get_or(counts, cn, 0), 0))
            else sigs
        ))

# Field types as `(f T)` pseudo parameter specs, for `xae-t12s-param-stys`.
def xae_t12e_pseudo_params(ftys, acc):
    if (not pairp(ftys)):
        return reverse(acc)
    else:
        return xae_t12e_pseudo_params(tail(ftys), cons([sym("f"), head(ftys)], acc))

# Raw parameter annotations and type-parameter set of a callee form whose signature is certain: an unshadowed
# top-level definition (or generated constructor) name, or a `lambda` literal with a positional parameter list.
def xae_t12e_callee_ptes(f, env, cx):
    if symbolp(f):
        nm = xae_t12s_nm(f)
        sig = (None if ((nm is None) or (nm in env)) else xae_t12s_cx_sigs(cx).get(nm))
        if vecp(sig):
            return cons(al_at(sig, 4), al_at(sig, 0))
        else:
            return None
    elif (al_equal(xae_t12s_hd(f), "lambda") and
        (not ("lambda" in env)) and
        pairp(tail(f)) and
        (not al_truthy(xae_t12s_variadic_p(head(tail(f)))))):
        return cons(xae_t12_raw_param_tys(head(tail(f)), None), xae_t12s_cx_tps(cx))
    else:
        return None

# Checks each argument against the matching parameter annotation for the effect-claim rules only.
def xae_t12e_chk_each(callee: str, ptes, tps, args, env, cx):
    if ((not pairp(ptes)) or (not pairp(args))):
        return True
    else:
        xae_t12e_chk_arg(callee, head(ptes), tps, xae_t12s_sty(head(args), env, cx), cx)
        return xae_t12e_chk_each(callee, tail(ptes), tps, tail(args), env, cx)

# Checks `(funcall f a ...)` of a callee with a certain signature against its parameters' effect claims, reporting
# the compiler's `argument to funcall` / `argument to apply` diagnostics.
def xae_t12e_chk_funcall(callee: str, f, args, env, cx):
    pr = xae_t12e_callee_ptes(f, env, cx)
    if ((pr is None) or
        (not al_num_eq(xae_proper_list_len_loop(head(pr), 0), xae_proper_list_len_loop(args, 0)))):
        return True
    else:
        return xae_t12e_chk_each(callee, head(pr), tail(pr), args, env, cx)

# Checks `(apply f a ... (list b ...))` whose spread argument is a literal list, as the call it spreads into.
def xae_t12e_chk_apply(f, rest, env, cx):
    lst = xae_t12s_last(rest)
    if (al_equal(xae_t12s_hd(lst), "list") and
        (not ("list" in env)) and
        al_truthy(xae_proper_list_p(lst))):
        return xae_t12e_chk_funcall("apply", f, append(xae_t12e_butlast(rest, None), tail(lst)), env, cx)
    else:
        return True

# All but the last element of a non-empty proper list.
def xae_t12e_butlast(xs, acc):
    if (not pairp(tail(xs))):
        return reverse(acc)
    else:
        return xae_t12e_butlast(tail(xs), cons(head(xs), acc))

# Validates type annotations inside any 3-element `(x T pred)` inline predicate of a `lambda` parameter list.
def xae_t12e_validate_lam_preds(ps, smap, tpset, effset) -> bool:
    if (not pairp(ps)):
        return True
    else:
        p = head(ps)
        if (pairp(p) and pairp(tail(p)) and pairp(tail(tail(p))) and (tail(tail(tail(p))) is None)):
            xae_validate_expr_types(nth(2, p), smap, tpset, effset)
        else:
            True
        return xae_t12e_validate_lam_preds(tail(ps), smap, tpset, effset)

# Splits a `lambda` `-> rawret` annotation into `(base-ret . pred-over-__xa_lrr-or-nil)`, mirroring `xa-ref-lam-ret-pred`.
def xae_t12e_split_lam_ret(rawret, smap, tpset):
    ps = xae_t12_preds_for(rawret, smap, tpset, sym("__xa_lrr"))
    if pairp(ps):
        return cons(
            (head(rawret) if al_truthy(xae_t12_refine_p(rawret, smap, tpset)) else rawret),
            xae_t12_conj(ps)
        )
    elif (pairp(rawret) and
        al_truthy(xae_proper_list_p(rawret)) and
        al_num_eq(xae_proper_list_len_loop(rawret, 0), 2) and
        (not (head(rawret) is None)) and
        al_truthy(xae_t12_ret_pred_form_p(head(tail(rawret)), smap, tpset))):
        ps2 = xae_t12_preds_for(head(rawret), smap, tpset, sym("__xa_lrr"))
        if (ps2 is None):
            return cons(rawret, None)
        else:
            p2 = xae_t12_rebind_pred(head(tail(rawret)), "result", sym("__xa_lrr"))
            return cons(
                (head(head(rawret)) if al_truthy(xae_t12_refine_p(head(rawret), smap, tpset)) else head(rawret)),
                xae_t12_conj(append(ps2, [p2]))
            )
    else:
        return cons(rawret, None)

# Builds always-on entry guard forms for every refined parameter `(x T)` or `(x T pred)` of a `lambda`.
# local
def xae_t12e_lam_param_guards(ps, smap, tpset, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        p = head(ps)
        if al_truthy(xae_rest_marker_p(p)):
            return reverse(acc)
        elif (pairp(p) and symbolp(head(p)) and (not (head(p) is None)) and pairp(tail(p))):
            nm = head(p)
            tps = xae_t12_preds_for(head(tail(p)), smap, tpset, nm)
            preds = (append(tps, [nth(2, p)]) if (pairp(tail(tail(p))) and (tail(tail(tail(p))) is None)) else tps)
            g = (
                None
                if (preds is None)
                else [
                    sym("if"),
                    xae_t12_conj(preds),
                    None,
                    [sym("__xa_b_error"), ("Type error: lambda parameter " + str(nm) + " failed refinement check")]
                ]
            )
            return xae_t12e_lam_param_guards(tail(ps), smap, tpset, (acc if (g is None) else cons(g, acc)))
        else:
            return xae_t12e_lam_param_guards(tail(ps), smap, tpset, acc)

# Wraps a `lambda` body with its always-on parameter and return refinement checks, mirroring `xa-ref-rw-lam`.
def xae_t12e_wrap_lam_body(ps, ret_pred, body, smap, tpset):
    gs = xae_t12e_lam_param_guards(ps, smap, tpset, None)
    body1 = (
        body
        if (ret_pred is None)
        else (
            lambda bexpr:
                [
                    [
                        sym("let"),
                        [[sym("__xa_lrr"), bexpr]],
                        [
                            sym("if"),
                            ret_pred,
                            sym("__xa_lrr"),
                            [sym("__xa_b_error"), "Type error: lambda return failed refinement check"]
                        ]
                    ]
                ]
        )((head(body) if (pairp(body) and (tail(body) is None)) else cons(sym("progn"), body)))
    )
    if (gs is None):
        return body1
    else:
        return append(gs, body1)

# Splits a container type into `#(kind key-type elem-type)` (`kind` in `'list`, `'vec`, `'pvec`, `'map`, `'uniq`), or nil.
def xae_t12e_ctr_parts(u, smap):
    if (not (pairp(u) and al_truthy(xae_proper_list_p(u)) and symbolp(head(u)) and (not (head(u) is None)))):
        return None
    else:
        h = string_downcase(str(head(u)))
        n = xae_proper_list_len_loop(u, 0)
        if (not (xae_lookup_tdecl_arity(h, smap) is None)):
            return None
        elif (al_num_eq(n, 2) and al_equal(h, "list")):
            return [sym("list"), None, head(tail(u))]
        elif (al_num_eq(n, 2) and (al_equal(h, "vec") or al_equal(h, "vector"))):
            return [sym("vec"), None, head(tail(u))]
        elif (al_num_eq(n, 2) and al_equal(h, "pvec")):
            return [sym("pvec"), None, head(tail(u))]
        elif (al_num_eq(n, 3) and
            (al_equal(h, "vec") or al_equal(h, "vector")) and
            al_truthy(xae_t12_len_idx_p(nth(2, u)))):
            return [sym("vec"), None, head(tail(u))]
        elif (al_num_eq(n, 3) and al_equal(h, "map")):
            return [sym("map"), head(tail(u)), nth(2, u)]
        elif (al_num_eq(n, 2) and al_equal(h, "!vec")):
            return [sym("uniq"), None, head(tail(u))]
        elif (al_num_eq(n, 3) and al_equal(h, "!vec") and al_truthy(xae_t12_len_idx_p(nth(2, u)))):
            return [sym("uniq"), None, head(tail(u))]
        elif (al_num_eq(n, 3) and al_equal(h, "!map")):
            return [sym("uniq"), head(tail(u)), nth(2, u)]
        else:
            return None

# Cycle-safe wrapper around `xae-t12-preds-for` for container elements, keeping visited alias names in `seen`.
# local
def xae_t12e_el_preds(texpr, smap, tpset, to, seen):
    if al_truthy(xae_t12_opt_type_p(texpr)):
        inner = xae_t12e_el_preds(head(tail(texpr)), smap, tpset, to, seen)
        if (inner is None):
            return None
        else:
            return [[sym("if"), [sym("null"), to], True, xae_t12_conj(inner)]]
    elif (symbolp(texpr) and (not (texpr is None)) and (string_downcase(str(texpr)) in seen)):
        return None
    else:
        r = xae_t12_refine_of(texpr, smap, tpset)
        if (not (r is None)):
            return xae_t12_lvl_preds(tail(r), head(r), to, None)
        else:
            rnm = xae_t12_recal_name(texpr, smap, tpset)
            if ((not al_equal(rnm, "")) and (rnm in seen)):
                return None
            elif (not (xae_t15_rec_refine_preds(texpr, smap, tpset, to) is None)):
                return xae_t15_rec_refine_preds(texpr, smap, tpset, to)
            else:
                return xae_t12e_ctr_preds_for(texpr, smap, tpset, to, seen)

# Builds the `__xae_b_ref_all` predicate list for a container type or container-alias name bound to `to`, or nil.
def xae_t12e_ctr_preds_for(texpr, smap, tpset, to, seen):
    if (symbolp(texpr) and (not (texpr is None)) and (not al_truthy(xae_sym_bang_p(texpr)))):
        nm = string_downcase(str(texpr))
        if ((nm in tpset) or (nm in seen)):
            return None
        else:
            arec = xae_lookup_alias(nm, smap)
            if ((arec is None) or (not (al_at(arec, 0) is None))):
                return None
            else:
                rhs = al_at(arec, 1)
                if al_truthy(xae_t12_opt_type_p(rhs)):
                    inner = xae_t12e_ctr_preds_for(head(tail(rhs)), smap, tpset, to, map_put(seen, nm, True))
                    if (inner is None):
                        return None
                    else:
                        return [[sym("if"), [sym("null"), to], True, xae_t12_conj(inner)]]
                else:
                    return xae_t12e_ctr_preds_for(rhs, smap, tpset, to, map_put(seen, nm, True))
    elif al_truthy(xae_t12_opt_type_p(texpr)):
        inner = xae_t12e_ctr_preds_for(head(tail(texpr)), smap, tpset, to, seen)
        if (inner is None):
            return None
        else:
            return [[sym("if"), [sym("null"), to], True, xae_t12_conj(inner)]]
    else:
        parts = xae_t12e_ctr_parts(texpr, smap)
        if (parts is None):
            return None
        else:
            kind = al_at(parts, 0)
            kt = al_at(parts, 1)
            vt = al_at(parts, 2)
            kps = (None if (kt is None) else xae_t12e_el_preds(kt, smap, tpset, sym("__xa_re"), seen))
            vps = (None if (vt is None) else xae_t12e_el_preds(vt, smap, tpset, sym("__xa_re"), seen))
            if al_eq(kind, sym("uniq")):
                if (pairp(kps) or pairp(vps)):
                    return xae_raise("Type error: refined element type in a unique container is not supported; use (vec T) / (map K V)")
                else:
                    return None
            elif ((kps is None) and (vps is None)):
                return None
            else:
                return [
                    [
                        sym("__xae_b_ref_all"),
                        [sym("quote"), kind],
                        to,
                        (None if (kps is None) else [sym("lambda"), [sym("__xa_re")], xae_t12_conj(kps)]),
                        (None if (vps is None) else [sym("lambda"), [sym("__xa_re")], xae_t12_conj(vps)])
                    ]
                ]

# Tail-recursive list element refinement loop for internal `__xae_b_ref_all`.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_t12e_all_list_d(xs, vf, genv, d: int):
    if (not pairp(xs)):
        return (True, genv)
    else:
        r, ng = xae_apply_tail_d(vf, [head(xs)], genv, d)
        if al_truthy(xae_single(r)):
            return xae_t12e_all_list_d(tail(xs), vf, ng, d)
        else:
            return (None, ng)

# Tail-recursive vector element refinement loop for internal `__xae_b_ref_all`.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_t12e_all_vec_d(v, vf, i: int, n: int, genv, d: int):
    if (i >= n):
        return (True, genv)
    else:
        r, ng = xae_apply_tail_d(vf, [al_at(v, i)], genv, d)
        if al_truthy(xae_single(r)):
            return xae_t12e_all_vec_d(v, vf, al_wrap((i + 1)), n, ng, d)
        else:
            return (None, ng)

# Tail-recursive persistent-vector element refinement loop using unshadowable `xa-pvec-ref`.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_t12e_all_pvec_d(v, vf, i: int, n: int, genv, d: int):
    if (i >= n):
        return (True, genv)
    else:
        r, ng = xae_apply_tail_d(vf, [xa_pvec_ref(v, i)], genv, d)
        if al_truthy(xae_single(r)):
            return xae_t12e_all_pvec_d(v, vf, al_wrap((i + 1)), n, ng, d)
        else:
            return (None, ng)

# Tail-recursive map key/value refinement loop for internal `__xae_b_ref_all`.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_t12e_all_map_d(m, ks, kf, vf, genv, d: int):
    if (not pairp(ks)):
        return (True, genv)
    else:
        k = head(ks)
        kok, ng1 = ((True, genv) if (kf is None) else xae_apply_tail_d(kf, [k], genv, d))
        if (not al_truthy(xae_single(kok))):
            return (None, ng1)
        else:
            vok, ng2 = ((True, ng1) if (vf is None) else xae_apply_tail_d(vf, [m.get(k)], ng1, d))
            if (not al_truthy(xae_single(vok))):
                return (None, ng2)
            else:
                return xae_t12e_all_map_d(m, tail(ks), kf, vf, ng2, d)

# Tail-recursive `(key . val)` pair refinement loop for wrapped nan-map entries.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_t12e_all_pairs_d(ps, kf, vf, genv, d: int):
    if (not pairp(ps)):
        return (True, genv)
    else:
        p = head(ps)
        kok, ng1 = ((True, genv) if (kf is None) else xae_apply_tail_d(kf, [head(p)], genv, d))
        if (not al_truthy(xae_single(kok))):
            return (None, ng1)
        else:
            vok, ng2 = ((True, ng1) if (vf is None) else xae_apply_tail_d(vf, [tail(p)], ng1, d))
            if (not al_truthy(xae_single(vok))):
                return (None, ng2)
            else:
                return xae_t12e_all_pairs_d(tail(ps), kf, vf, ng2, d)

# Evaluates internal `(__xae_b_ref_all kind container key-fn val-fn)` shadow-proof element checks.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_t12e_eval_ref_all_d(args, lenv, genv, d: int):
    vals, ng = xae_eval_args_d(args, lenv, genv, d)
    kind = head(vals)
    ctr = head(tail(vals))
    kf = nth(2, vals)
    vf = nth(3, vals)
    if al_eq(kind, sym("list")):
        return xae_t12e_all_list_d(ctr, vf, ng, d)
    elif al_eq(kind, sym("vec")):
        if al_truthy(xae_vecp(ctr)):
            u = xae_vec_unwrap(ctr)
            return xae_t12e_all_vec_d(u, vf, 0, al_len(u), ng, d)
        else:
            return (True, ng)
    elif al_eq(kind, sym("pvec")):
        if al_truthy(xa_pvec_ok_p(ctr)):
            return xae_t12e_all_pvec_d(ctr, vf, 0, xa_pvec_len(ctr), ng, d)
        else:
            return (True, ng)
    elif al_eq(kind, sym("map")):
        if al_truthy(xae_nan_map_p(ctr)):
            bm = xae_nan_map_base(ctr)
            bok, ng1 = xae_t12e_all_map_d(bm, map_keys(bm), kf, vf, ng, d)
            if al_truthy(bok):
                return xae_t12e_all_pairs_d(xae_nan_map_entries(ctr), kf, vf, ng1, d)
            else:
                return (None, ng1)
        elif al_truthy(xae_mapp(ctr)):
            return xae_t12e_all_map_d(ctr, map_keys(ctr), kf, vf, ng, d)
        else:
            return (True, ng)
    else:
        return (True, ng)

# Resolves a declared binder type (peeling `?` and following container-alias chains) to `#(kind kt vt)` or nil.
# local
def xae_t12e_wr_parts(rawt, smap, tpset, depth: int):
    if ((rawt is None) or (depth > 16)):
        return None
    else:
        u = xae_t12_unwrap_opt(rawt)
        if (symbolp(u) and (not (u is None)) and (not (string_downcase(str(u)) in tpset))):
            arec = xae_lookup_alias(string_downcase(str(u)), smap)
            if ((not (arec is None)) and (al_at(arec, 0) is None)):
                return xae_t12e_wr_parts(al_at(arec, 1), smap, tpset, al_wrap((depth + 1)))
            else:
                return None
        else:
            return xae_t12e_ctr_parts(u, smap)

# Peels `(progn ... last)` wrappers off a write receiver expression so `(vec-set (progn xs) 0 v)` stays tracked.
# local
def xae_t12e_wr_recv(c):
    if (pairp(c) and
        symbolp(head(c)) and
        (not (head(c) is None)) and
        al_equal(string_downcase(str(head(c))), "progn") and
        pairp(tail(c)) and
        al_truthy(xae_proper_list_p(c))):
        return xae_t12e_wr_recv(head(reverse(c)))
    else:
        return c

# Extends write-check scope `env` with a parameter or `bind` variable list.
# local
def xae_t12e_wr_env_params(ps, env):
    if (not pairp(ps)):
        return env
    else:
        p = head(ps)
        if (pairp(p) and symbolp(head(p)) and (not (head(p) is None)) and pairp(tail(p))):
            return xae_t12e_wr_env_params(tail(ps), map_put(env, string_downcase(str(head(p))), head(tail(p))))
        elif (symbolp(p) and (not (p is None))):
            return xae_t12e_wr_env_params(tail(ps), map_put(env, string_downcase(str(p)), sym("shadow")))
        else:
            return xae_t12e_wr_env_params(tail(ps), env)

# Extends write-check scope `env` with one `let`/`let*` binding `(lhs init)`, propagating untyped aliases of tracked vars.
# local
def xae_t12e_wr_env_let1(b, oenv, env):
    if (not (pairp(b) and pairp(tail(b)) and (tail(tail(b)) is None))):
        return env
    else:
        lhs = head(b)
        if (pairp(lhs) and symbolp(head(lhs)) and (not (head(lhs) is None)) and pairp(tail(lhs))):
            return map_put(env, string_downcase(str(head(lhs))), head(tail(lhs)))
        elif (symbolp(lhs) and (not (lhs is None))):
            rc = xae_t12e_wr_recv(head(tail(b)))
            ty = (
                al_map_get_or(oenv, string_downcase(str(rc)), None)
                if (symbolp(rc) and (not (rc is None)))
                else None
            )
            return map_put(env, string_downcase(str(lhs)), (sym("shadow") if ((ty is None) or al_eq(ty, sym("shadow"))) else ty))
        else:
            return env

# Wraps a written element or merged map expression in a runtime refinement check under `--check-contracts`.
# local
def xae_t12e_wr_wrap(expr, etype, smap, tpset, hs: str, rc, mid: str):
    ps = (None if (etype is None) else xae_t12_preds_for(etype, smap, tpset, sym("__xa_rv")))
    if (ps is None):
        return expr
    else:
        return [
            sym("let"),
            [[sym("__xa_rv"), expr]],
            [
                sym("if"),
                xae_t12_conj(ps),
                sym("__xa_rv"),
                [
                    sym("__xa_b_error"),
                    ("Contract violation: " + hs + " " + mid + " " + str(rc) + " failed refinement check")
                ]
            ]
        ]

# Rewrites a direct container write node (`vec-set`, `put`, `map-put`, `pvec-set`, `pvec-push`, `map-merge`).
# local
def xae_t12e_wr_fix_direct(node, env, smap, tpset):
    hs = (
        string_downcase(str(head(node)))
        if (pairp(node) and symbolp(head(node)) and (not (head(node) is None)))
        else ""
    )
    is_wr = (
        al_equal(hs, "vec-set") or
        (
            al_equal(hs, "put") or
            (
                al_equal(hs, "map-put") or
                (al_equal(hs, "pvec-set") or (al_equal(hs, "pvec-push") or al_equal(hs, "map-merge")))
            )
        )
    )
    n = (xae_proper_list_len_loop(node, 0) if al_truthy(is_wr) else 0)
    c = (head(tail(node)) if (n > 2) else None)
    rc = xae_t12e_wr_recv(c)
    ty = (
        al_map_get_or(env, string_downcase(str(rc)), None)
        if (al_truthy(is_wr) and symbolp(rc) and (not (rc is None)) and (not (hs in env)))
        else None
    )
    parts = (None if ((ty is None) or al_eq(ty, sym("shadow"))) else xae_t12e_wr_parts(ty, smap, tpset, 0))
    kind = (None if (parts is None) else al_at(parts, 0))
    if (al_num_eq(n, 4) and
        al_eq(kind, sym("vec")) and
        (al_equal(hs, "vec-set") or al_equal(hs, "put"))):
        return [
            head(node),
            c,
            nth(2, node),
            xae_t12e_wr_wrap(nth(3, node), al_at(parts, 2), smap, tpset, hs, rc, "element written into")
        ]
    elif (al_num_eq(n, 4) and
        al_eq(kind, sym("map")) and
        (al_equal(hs, "put") or al_equal(hs, "map-put"))):
        return [
            head(node),
            c,
            xae_t12e_wr_wrap(nth(2, node), al_at(parts, 1), smap, tpset, hs, rc, "element written into"),
            xae_t12e_wr_wrap(nth(3, node), al_at(parts, 2), smap, tpset, hs, rc, "element written into")
        ]
    elif (al_num_eq(n, 4) and al_eq(kind, sym("pvec")) and al_equal(hs, "pvec-set")):
        return [
            head(node),
            c,
            nth(2, node),
            xae_t12e_wr_wrap(nth(3, node), al_at(parts, 2), smap, tpset, hs, rc, "element written into")
        ]
    elif (al_num_eq(n, 3) and al_eq(kind, sym("pvec")) and al_equal(hs, "pvec-push")):
        return [
            head(node),
            c,
            xae_t12e_wr_wrap(nth(2, node), al_at(parts, 2), smap, tpset, hs, rc, "element written into")
        ]
    elif (al_num_eq(n, 3) and al_eq(kind, sym("map")) and al_equal(hs, "map-merge")):
        return [
            head(node),
            c,
            xae_t12e_wr_wrap(nth(2, node), [sym("map"), al_at(parts, 1), al_at(parts, 2)], smap, tpset, hs, rc, "entries merged into")
        ]
    else:
        return node

# Rewrites a rebuilt call node (direct or via unshadowed `funcall`) when it writes into a refined container binder.
# local
def xae_t12e_wr_fix(node, env, smap, tpset):
    hs = (
        string_downcase(str(head(node)))
        if (pairp(node) and symbolp(head(node)) and (not (head(node) is None)))
        else ""
    )
    if (al_equal(hs, "funcall") and
        pairp(tail(node)) and
        symbolp(head(tail(node))) and
        (not (head(tail(node)) is None)) and
        (not ("funcall" in env))):
        return cons(head(node), xae_t12e_wr_fix_direct(tail(node), env, smap, tpset))
    else:
        return xae_t12e_wr_fix_direct(node, env, smap, tpset)

# Shadows every variable symbol of a pattern in write-check scope `env`.
# Extracts the keyword name `:k` of a record pattern key symbol, or nil.
# local
def xae_t12e_kw_name(x):
    if (symbolp(x) and (not (x is None)) and (not al_eq(x, True))):
        s = str(x)
        if ((al_len(s) >= 2) and al_num_eq(al_at(s, 0), 58)):
            return s
        else:
            return None
    else:
        return None

# Pushes the binder sub-patterns (and punned key binders) of a `(record ...)` pattern onto `stk`, skipping keys and defaults.
def xae_t12e_pat_rec_items(its, stk):
    if (not pairp(its)):
        return stk
    else:
        it = head(its)
        if (not (pairp(it) and al_truthy(xae_proper_list_p(it)))):
            return xae_t12e_pat_rec_items(tail(its), stk)
        else:
            n = xae_proper_list_len_loop(it, 0)
            if (al_num_eq(n, 1) and al_truthy(xae_t12e_kw_name(head(it)))):
                kw = xae_t12e_kw_name(head(it))
                return xae_t12e_pat_rec_items(tail(its), cons(string_to_symbol(al_sub(kw, 1, al_len(kw))), stk))
            elif al_num_eq(n, 2):
                return xae_t12e_pat_rec_items(tail(its), cons(nth(1, it), stk))
            elif (al_num_eq(n, 3) or al_num_eq(n, 4)):
                return xae_t12e_pat_rec_items(tail(its), cons(nth(2, it), stk))
            else:
                return xae_t12e_pat_rec_items(tail(its), stk)

# Collects record default expressions `("D" expr)` and type pattern annotations `("T" texpr)` from a pattern stack.
# local
def xae_t12e_pat_slots_l(stk, acc):
    if (not pairp(stk)):
        return reverse(acc)
    else:
        p = head(stk)
        rem = tail(stk)
        if (not (pairp(p) and symbolp(head(p)) and (not (head(p) is None)) and al_truthy(xae_proper_list_p(p)))):
            return xae_t12e_pat_slots_l(rem, acc)
        else:
            hs = string_downcase(str(head(p)))
            if (al_equal(hs, "quote") or al_equal(hs, "__xa_vec_lit")):
                return xae_t12e_pat_slots_l(rem, acc)
            elif (al_equal(hs, ":") and al_num_eq(xae_proper_list_len_loop(p, 0), 3)):
                return xae_t12e_pat_slots_l(cons(nth(1, p), rem), cons(["T", nth(2, p)], acc))
            elif al_equal(hs, "record"):
                return xae_t12e_pat_slots_rec(tail(p), rem, acc)
            else:
                return xae_t12e_pat_slots_l(xae_t12_push_elems(tail(p), rem), acc)

# Steps through `(record ...)` items collecting default expressions and pushing nested sub-patterns for `xae-t12e-pat-slots-l`.
# local
def xae_t12e_pat_slots_rec(its, rem, acc):
    if (not pairp(its)):
        return xae_t12e_pat_slots_l(rem, acc)
    else:
        it = head(its)
        if (not (pairp(it) and al_truthy(xae_proper_list_p(it)))):
            return xae_t12e_pat_slots_rec(tail(its), rem, acc)
        else:
            n = xae_proper_list_len_loop(it, 0)
            if al_num_eq(n, 4):
                return xae_t12e_pat_slots_rec(tail(its), rem, cons(["D", nth(3, it)], acc))
            elif al_num_eq(n, 3):
                return xae_t12e_pat_slots_rec(tail(its), cons(nth(2, it), rem), acc)
            elif al_num_eq(n, 2):
                return xae_t12e_pat_slots_rec(tail(its), cons(nth(1, it), rem), acc)
            else:
                return xae_t12e_pat_slots_rec(tail(its), rem, acc)

# Pushes record default expressions and inline type-pattern specs of `pat` onto the free-variable scan worklist under `sc`.
def xae_t12e_fv_push_pat_code(pat, sc, smap, stk):
    return xae_t12e_fv_push_slots(xae_t12e_pat_slots_l([pat], None), sc, smap, stk)

# Worker pushing `("D" expr)` and `("T" texpr)` pattern slots for `xae-t12e-fv-push-pat-code`.
# local
def xae_t12e_fv_push_slots(slots, sc, smap, stk):
    if (not pairp(slots)):
        return stk
    else:
        s = head(slots)
        return xae_t12e_fv_push_slots(tail(slots), sc, smap, (cons(cons(nth(1, s), sc), stk) if al_equal(head(s), "D") else (xae_t12_fv_push_spec(nth(1, s), sc, smap, stk) if al_equal(head(s), "T") else stk)))

# Pushes record default expressions and inline type-pattern specs of `pat` onto the hygiene scan worklist under `env`.
def xae_t12e_sc_push_pat_code(pat, env, smap, stk):
    return xae_t12e_sc_push_slots(xae_t12e_pat_slots_l([pat], None), env, smap, stk)

# Worker pushing `("D" expr)` and `("T" texpr)` pattern slots for `xae-t12e-sc-push-pat-code`.
# local
def xae_t12e_sc_push_slots(slots, env, smap, stk):
    if (not pairp(slots)):
        return stk
    else:
        s = head(slots)
        return xae_t12e_sc_push_slots(tail(slots), env, smap, (cons(cons(nth(1, s), env), stk) if al_equal(head(s), "D") else (xae_t12_sc_push_spec(nth(1, s), env, stk, smap) if al_equal(head(s), "T") else stk)))

# Shadows every variable bound by a pattern (handling `record` puns/sub-patterns and `(: pat T)` without shadowing defaults).
# local
def xae_t12e_wr_shadow_pat(pat, env):
    return xae_t12e_wr_shadow_stk([pat], env)

# Explicit-stack worker for `xae-t12e-wr-shadow-pat`.
# local
def xae_t12e_wr_shadow_stk(stk, env):
    if (not pairp(stk)):
        return env
    elif pairp(head(stk)):
        p = head(stk)
        hs = (string_downcase(str(head(p))) if (symbolp(head(p)) and (not (head(p) is None))) else "")
        if (al_equal(hs, "quote") or al_equal(hs, "__xa_vec_lit")):
            return xae_t12e_wr_shadow_stk(tail(stk), env)
        elif al_equal(hs, "record"):
            return xae_t12e_wr_shadow_stk(xae_t12e_pat_rec_items(tail(p), tail(stk)), env)
        elif (al_equal(hs, ":") and
            al_truthy(xae_proper_list_p(p)) and
            al_num_eq(xae_proper_list_len_loop(p, 0), 3)):
            return xae_t12e_wr_shadow_stk(cons(nth(1, p), tail(stk)), env)
        else:
            return xae_t12e_wr_shadow_stk(cons(head(p), cons(tail(p), tail(stk))), env)
    elif (symbolp(head(stk)) and (not (head(stk) is None))):
        return xae_t12e_wr_shadow_stk(tail(stk), map_put(env, string_downcase(str(head(stk))), sym("shadow")))
    else:
        return xae_t12e_wr_shadow_stk(tail(stk), env)

# Rewrites record default expressions inside a pattern under outer scope `env`.
# local
def xae_t12e_wr_pat(pat, env, smap, tpset):
    if (not (pairp(pat) and
        symbolp(head(pat)) and
        (not (head(pat) is None)) and
        al_truthy(xae_proper_list_p(pat)))):
        return pat
    else:
        hs = string_downcase(str(head(pat)))
        if (al_equal(hs, "quote") or al_equal(hs, "__xa_vec_lit")):
            return pat
        elif al_equal(hs, "record"):
            return cons(head(pat), xae_t12e_wr_pat_rec(tail(pat), env, smap, tpset, None))
        elif (al_equal(hs, ":") and al_num_eq(xae_proper_list_len_loop(pat, 0), 3)):
            return [head(pat), xae_t12e_wr_pat(nth(1, pat), env, smap, tpset), nth(2, pat)]
        else:
            return cons(head(pat), xae_t12e_wr_pat_list(tail(pat), env, smap, tpset, None))

# Rewrites sub-patterns of a compound pattern for `xae-t12e-wr-pat`.
# local
def xae_t12e_wr_pat_list(ps, env, smap, tpset, acc):
    if (not pairp(ps)):
        return xae_rev_onto(acc, ps)
    else:
        return xae_t12e_wr_pat_list(tail(ps), env, smap, tpset, cons(xae_t12e_wr_pat(head(ps), env, smap, tpset), acc))

# Rewrites record field items inside a pattern, applying write-checks to `(:k :opt b dflt)` default expressions.
# local
def xae_t12e_wr_pat_rec(its, env, smap, tpset, acc):
    if (not pairp(its)):
        return xae_rev_onto(acc, its)
    else:
        it = head(its)
        if (not (pairp(it) and al_truthy(xae_proper_list_p(it)))):
            return xae_t12e_wr_pat_rec(tail(its), env, smap, tpset, cons(it, acc))
        else:
            n = xae_proper_list_len_loop(it, 0)
            nit = ([nth(0, it), nth(1, it), nth(2, it), xae_t12e_wr_expr(nth(3, it), env, smap, tpset)] if al_num_eq(n, 4) else ([nth(0, it), nth(1, it), xae_t12e_wr_pat(nth(2, it), env, smap, tpset)] if al_num_eq(n, 3) else ([nth(0, it), xae_t12e_wr_pat(nth(1, it), env, smap, tpset)] if al_num_eq(n, 2) else it)))
            return xae_t12e_wr_pat_rec(tail(its), env, smap, tpset, cons(nit, acc))

# Rewrites a list of expressions for element write checks under `env`.
# local
def xae_t12e_wr_exprs(xs, env, smap, tpset, acc):
    if (not pairp(xs)):
        return xae_rev_onto(acc, xs)
    else:
        return xae_t12e_wr_exprs(tail(xs), env, smap, tpset, cons(xae_t12e_wr_expr(head(xs), env, smap, tpset), acc))

# Rewrites parallel `let`/`par-let` bindings under outer `oenv` and returns `(nbnds . body-env)`.
# local
def xae_t12e_wr_let_bnds(bs, oenv, cur, smap, tpset, acc):
    if (not pairp(bs)):
        return cons(reverse(acc), cur)
    else:
        b = head(bs)
        nb = (
            [head(b), xae_t12e_wr_expr(head(tail(b)), oenv, smap, tpset)]
            if (pairp(b) and pairp(tail(b)) and (tail(tail(b)) is None))
            else b
        )
        return xae_t12e_wr_let_bnds(tail(bs), oenv, xae_t12e_wr_env_let1(b, oenv, cur), smap, tpset, cons(nb, acc))

# Rewrites sequential `let*` bindings and returns `(nbnds . body-env)`.
# local
def xae_t12e_wr_letstar_bnds(bs, env, smap, tpset, acc):
    if (not pairp(bs)):
        return cons(reverse(acc), env)
    else:
        b = head(bs)
        nb = (
            [head(b), xae_t12e_wr_expr(head(tail(b)), env, smap, tpset)]
            if (pairp(b) and pairp(tail(b)) and (tail(tail(b)) is None))
            else b
        )
        return xae_t12e_wr_letstar_bnds(tail(bs), xae_t12e_wr_env_let1(b, env, env), smap, tpset, cons(nb, acc))

# Rewrites `cond` clauses (each clause is an expression sequence, never a call form).
# local
def xae_t12e_wr_cond(cls, env, smap, tpset, acc):
    if (not pairp(cls)):
        return reverse(acc)
    else:
        cl = head(cls)
        return xae_t12e_wr_cond(tail(cls), env, smap, tpset, cons((xae_t12e_wr_exprs(cl, env, smap, tpset, None) if pairp(cl) else cl), acc))

# Rewrites `case`/`match`/`recv-match` clauses, rewriting record pattern defaults and shadowing pattern vars when `pat-p`.
# local
def xae_t12e_wr_cls(cls, env, pat_p: bool, smap, tpset, acc):
    if (not pairp(cls)):
        return reverse(acc)
    else:
        cl = head(cls)
        if pairp(cl):
            npat = (xae_t12e_wr_pat(head(cl), env, smap, tpset) if al_truthy(pat_p) else head(cl))
            cenv = (xae_t12e_wr_shadow_pat(head(cl), env) if al_truthy(pat_p) else env)
            return xae_t12e_wr_cls(tail(cls), env, pat_p, smap, tpset, cons(cons(npat, xae_t12e_wr_exprs(tail(cl), cenv, smap, tpset, None)), acc))
        else:
            return xae_t12e_wr_cls(tail(cls), env, pat_p, smap, tpset, cons(cl, acc))

# Rewrites one expression inserting element write checks for refined container binders under `--check-contracts`.
# local
def xae_t12e_wr_expr(e, env, smap, tpset):
    if (not (pairp(e) and al_truthy(xae_proper_list_p(e)))):
        return e
    else:
        hd = head(e)
        args = tail(e)
        hs = (string_downcase(str(head(e))) if (symbolp(head(e)) and (not (head(e) is None))) else "")
        if (al_equal(hs, "quote") or al_equal(hs, "quasiquote") or al_equal(hs, "__xa_vec_lit")):
            return e
        elif ((al_equal(hs, "let") or al_equal(hs, "par-let")) and pairp(args) and pairp(tail(args))):
            r = xae_t12e_wr_let_bnds(head(args), env, env, smap, tpset, None)
            return cons(hd, cons(head(r), xae_t12e_wr_exprs(tail(args), tail(r), smap, tpset, None)))
        elif (al_equal(hs, "let*") and pairp(args) and pairp(tail(args))):
            r = xae_t12e_wr_letstar_bnds(head(args), env, smap, tpset, None)
            return cons(hd, cons(head(r), xae_t12e_wr_exprs(tail(args), tail(r), smap, tpset, None)))
        elif (al_equal(hs, "lambda") and pairp(args) and pairp(tail(args))):
            benv = xae_t12e_wr_env_params(head(args), env)
            rest = tail(args)
            has_ret = xae_return_arrow_p(rest)
            if al_truthy(has_ret):
                return cons(
                    hd,
                    cons(
                        head(args),
                        cons(
                            head(rest),
                            cons(head(tail(rest)), xae_t12e_wr_exprs(tail(tail(rest)), benv, smap, tpset, None))
                        )
                    )
                )
            else:
                return cons(hd, cons(head(args), xae_t12e_wr_exprs(rest, benv, smap, tpset, None)))
        elif ((al_equal(hs, "bind") or al_equal(hs, "mv-let")) and
            pairp(args) and
            pairp(tail(args)) and
            pairp(tail(tail(args)))):
            benv = xae_t12e_wr_env_params(head(args), env)
            return cons(
                hd,
                cons(
                    head(args),
                    cons(
                        xae_t12e_wr_expr(head(tail(args)), env, smap, tpset),
                        xae_t12e_wr_exprs(tail(tail(args)), benv, smap, tpset, None)
                    )
                )
            )
        elif al_equal(hs, "cond"):
            return cons(hd, xae_t12e_wr_cond(args, env, smap, tpset, None))
        elif ((al_equal(hs, "match") or al_equal(hs, "case")) and pairp(args)):
            return cons(
                hd,
                cons(
                    xae_t12e_wr_expr(head(args), env, smap, tpset),
                    xae_t12e_wr_cls(tail(args), env, al_equal(hs, "match"), smap, tpset, None)
                )
            )
        elif al_equal(hs, "recv-match"):
            return cons(hd, xae_t12e_wr_cls(args, env, True, smap, tpset, None))
        elif ((al_equal(hs, "if-some") or al_equal(hs, "when-some")) and pairp(args) and pairp(tail(args))):
            bnds = head(args)
            if (pairp(bnds) and symbolp(head(bnds)) and pairp(tail(bnds)) and (tail(tail(bnds)) is None)):
                ne = xae_t12e_wr_expr(head(tail(bnds)), env, smap, tpset)
                benv = xae_t12e_wr_env_let1(bnds, env, env)
                if al_equal(hs, "if-some"):
                    if pairp(tail(tail(args))):
                        return [
                            hd,
                            [head(bnds), ne],
                            xae_t12e_wr_expr(head(tail(args)), benv, smap, tpset),
                            xae_t12e_wr_expr(nth(2, args), env, smap, tpset)
                        ]
                    else:
                        return [hd, [head(bnds), ne], xae_t12e_wr_expr(head(tail(args)), benv, smap, tpset)]
                else:
                    return cons(hd, cons([head(bnds), ne], xae_t12e_wr_exprs(tail(args), benv, smap, tpset, None)))
            else:
                r = xae_t12e_wr_letstar_bnds(bnds, env, smap, tpset, None)
                if al_equal(hs, "if-some"):
                    if pairp(tail(tail(args))):
                        return [
                            hd,
                            head(r),
                            xae_t12e_wr_expr(head(tail(args)), tail(r), smap, tpset),
                            xae_t12e_wr_expr(nth(2, args), env, smap, tpset)
                        ]
                    else:
                        return [hd, head(r), xae_t12e_wr_expr(head(tail(args)), tail(r), smap, tpset)]
                else:
                    return cons(hd, cons(head(r), xae_t12e_wr_exprs(tail(args), tail(r), smap, tpset, None)))
        elif ((al_equal(hs, "if-match") or al_equal(hs, "when-match")) and
            pairp(args) and
            pairp(tail(args)) and
            pairp(tail(tail(args)))):
            npat = xae_t12e_wr_pat(head(args), env, smap, tpset)
            benv = xae_t12e_wr_shadow_pat(head(args), env)
            ne = xae_t12e_wr_expr(head(tail(args)), env, smap, tpset)
            if al_equal(hs, "if-match"):
                if pairp(tail(tail(tail(args)))):
                    return [
                        hd,
                        npat,
                        ne,
                        xae_t12e_wr_expr(nth(2, args), benv, smap, tpset),
                        xae_t12e_wr_expr(nth(3, args), env, smap, tpset)
                    ]
                else:
                    return [hd, npat, ne, xae_t12e_wr_expr(nth(2, args), benv, smap, tpset)]
            else:
                return cons(hd, cons(npat, cons(ne, xae_t12e_wr_exprs(tail(tail(args)), benv, smap, tpset, None))))
        else:
            return xae_t12e_wr_fix(xae_t12e_wr_exprs(e, env, smap, tpset, None), env, smap, tpset)

# Rewrites the body of a `def`/`def-`/`defun`/`defun-local` form while preserving signature, caps, and contracts.
# local
def xae_t12e_wr_def(f, smap):
    if ((not pairp(tail(f))) or (not pairp(tail(tail(f)))) or (not pairp(tail(tail(tail(f)))))):
        return f
    else:
        hinfo = xae_parse_fn_hdr(head(tail(f)))
        tpset = al_at(hinfo, 2)
        ps = nth(2, f)
        env0 = xae_t12e_wr_env_params(ps, {})
        after = tail(tail(tail(f)))
        has_ret = xae_return_arrow_p(after)
        after1 = (tail(tail(after)) if al_truthy(has_ret) else after)
        has_cap = (
            (xae_trait_cap_form_p(head(after1)) if pairp(tail(after1)) else None)
            if pairp(after1)
            else None
        )
        after2 = (tail(after1) if al_truthy(has_cap) else after1)
        ctrs, body = xae_t12e_wr_split_ctrs(after2, None)
        nbody = xae_t12e_wr_exprs(body, env0, smap, tpset, None)
        t1 = append(ctrs, nbody)
        t2 = (cons(head(after1), t1) if al_truthy(has_cap) else t1)
        t3 = (cons(head(after), cons(head(tail(after)), t2)) if al_truthy(has_ret) else t2)
        return cons(head(f), cons(head(tail(f)), cons(ps, t3)))

# Splits leading `requires`/`ensures`/`decreases` clauses from a definition body, leaving at least one body form.
# local
def xae_t12e_wr_split_ctrs(xs, acc):
    if (pairp(xs) and
        pairp(tail(xs)) and
        pairp(head(xs)) and
        symbolp(head(head(xs))) and
        (not (head(head(xs)) is None)) and
        al_truthy((
            lambda h:
                (al_equal(h, "requires") or (al_equal(h, "ensures") or al_equal(h, "decreases")))
        )(string_downcase(str(head(head(xs))))))):
        return xae_t12e_wr_split_ctrs(tail(xs), cons(head(xs), acc))
    else:
        return (reverse(acc), xs)

# Rewrites method definitions inside an `impl` block.
# local
def xae_t12e_wr_impl_items(xs, smap, acc):
    if (not pairp(xs)):
        return reverse(acc)
    else:
        it = head(xs)
        return xae_t12e_wr_impl_items(tail(xs), smap, cons(
            (xae_t12e_wr_def(it, smap) if (pairp(it) and al_truthy(xae_impl_def_head_p(head(it)))) else it),
            acc
        ))

# Rewrites one top-level form to enforce element write checks on refined containers under `--check-contracts`.
# local
def xae_t12e_wr_top(f, smap):
    if (not (pairp(f) and symbolp(head(f)) and (not (head(f) is None)))):
        return f
    else:
        h = string_downcase(str(head(f)))
        if al_equal(h, "progn"):
            return cons(head(f), xae_t12e_wr_program(tail(f), smap))
        elif (al_equal(h, "__xa_mod_top") and pairp(tail(f)) and pairp(tail(tail(f)))):
            return [head(f), head(tail(f)), xae_t12e_wr_top(nth(2, f), smap)]
        elif al_truthy(xae_impl_def_head_p(head(f))):
            return xae_t12e_wr_def(f, smap)
        elif al_equal(h, "impl"):
            return cons(head(f), xae_t12e_wr_impl_items(tail(f), smap, None))
        elif (al_equal(h, "struct") or
            al_equal(h, "defstruct") or
            al_equal(h, "data") or
            al_equal(h, "type") or
            al_equal(h, "trait") or
            al_equal(h, "export") or
            al_equal(h, "extern-c") or
            al_equal(h, "export-c") or
            al_equal(h, "defmacro")):
            return f
        else:
            return xae_t12e_wr_expr(f, {}, smap, {})

# Rewrites every top-level form of an expanded program with element write checks (called only under `--check-contracts`).
def xae_t12e_wr_program(forms, smap):
    if (not pairp(forms)):
        return None
    else:
        return cons(xae_t12e_wr_top(head(forms), smap), xae_t12e_wr_program(tail(forms), smap))

