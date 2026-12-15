# [Alien pure view (python) | 127 fns, 0 structs | 0 effectful]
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

# Lowercase name of a non-nil symbol, or nil for every other value.
def xae_t12s_nm(x):
    if (symbolp(x) and (not (x is None))):
        return string_downcase(str(x))
    else:
        return None

# Lowercase head name of a form whose head is a non-nil symbol, else nil.
def xae_t12s_hd(e):
    if pairp(e):
        return xae_t12s_nm(head(e))
    else:
        return None

# Tag of a static type record (`sym`, `syms`, `vn`, `bare`, `pid`, `lst`), or nil for an unknown type.
def xae_t12s_tag(s):
    if vecp(s):
        return al_at(s, 0)
    else:
        return None

# Wraps a known inner type in a `pid` / `lst` record; an unknown inner type leaves the whole type unknown.
def xae_t12s_wrap(tag, inner):
    if (inner is None):
        return None
    else:
        return [tag, inner]

# Seed a string membership map from a list of lowercase member names for O(N) set queries.
# local
def xae_t12s_str_set(xs, m):
    if (not pairp(xs)):
        return m
    else:
        return xae_t12s_str_set(tail(xs), map_put(m, head(xs), True))

# Map-backed O(N) helper for `xae-t12s-uniq`.
# local
def xae_t12s_uniq_seen(ms, seen, acc):
    if (not pairp(ms)):
        return reverse(acc)
    elif (head(ms) in seen):
        return xae_t12s_uniq_seen(tail(ms), seen, acc)
    else:
        return xae_t12s_uniq_seen(tail(ms), map_put(seen, head(ms), True), cons(head(ms), acc))

# Drops repeated member names from a singleton member list, keeping first occurrences in order.
def xae_t12s_uniq(ms, acc):
    return xae_t12s_uniq_seen(ms, xae_t12s_str_set(acc, {}), acc)

# Map-backed O(N) subset loop for `xae-t12s-subset-p`.
# local
def xae_t12s_subset_map_p(a, bset) -> bool:
    if (not pairp(a)):
        return True
    elif (head(a) in bset):
        return xae_t12s_subset_map_p(tail(a), bset)
    else:
        return None

# True when every member of `a` is also a member of `b`.
def xae_t12s_subset_p(a, b) -> bool:
    if (not pairp(a)):
        return True
    else:
        return xae_t12s_subset_map_p(a, xae_t12s_str_set(b, {}))

# Length slot of a declared length-indexed type: an integer literal stays a count, a header parameter becomes its
# lowercase name (a rigid length inside its own definition, a flexible one at a call site), anything else nil.
def xae_t12s_len_slot(x, tpset):
    if (numberp(x) and (not f64p(x)) and (x >= 0) and (x <= 1048576)):
        return x
    elif (al_truthy(xae_t12_len_sym_p(x)) and (string_downcase(str(x)) in tpset)):
        return string_downcase(str(x))
    else:
        return None

# Length-indexed vector record #(vn kind elem-display len elem-type) for a declared `(vec T L)` / `(f64-vec L)`,
# or nil when the length is unusable.
def xae_t12s_vn_sty(kind: str, edisp, lx, tpset, esty):
    l = xae_t12s_len_slot(lx, tpset)
    if (l is None):
        return None
    else:
        return [sym("vn"), kind, edisp, l, esty]

# Static type of an annotation: `sym`, a closed singleton set, a length-indexed or unindexed vector, a typed
# actor handle or a typed list, after resolving its outer alias layers; every other annotation is unknown (nil).
def xae_t12s_ety_sty(te, smap, tpset):
    et = xae_t12s_resolve(te, smap, tpset, 32)
    nm = xae_t12s_nm(et)
    if (not (nm is None)):
        if (al_equal(nm, "sym") or al_equal(nm, "symbol")):
            return [sym("sym")]
        elif al_equal(nm, "vec"):
            return [sym("bare"), "vec", "vec"]
        elif al_truthy(xae_typed_vec_head_p(nm)):
            return [sym("bare"), nm, nm]
        else:
            return None
    elif al_truthy(xae_t12_quote_type_p(et)):
        s = xae_t12_singleton_name(et)
        if (s is None):
            return None
        else:
            return [sym("syms"), [s]]
    elif (not (pairp(et) and al_truthy(xae_case_proper_p(et)))):
        return None
    else:
        return xae_t12s_ety_app(et, xae_t12s_hd(et), smap, tpset)

# Static type of a type constructor application (the parameterized half of `xae-t12s-ety-sty`).
def xae_t12s_ety_app(et, hd, smap, tpset):
    args = tail(et)
    n = xae_proper_list_len_loop(tail(et), 0)
    if (hd is None):
        return None
    elif al_equal(hd, "or"):
        ms = xae_t12_singleton_members(xae_t12s_resolve_all(args, smap, tpset, None), None)
        if (ms is None):
            return None
        else:
            return [sym("syms"), xae_t12s_uniq(ms, None)]
    elif (al_equal(hd, "vec") and al_num_eq(n, 2)):
        return xae_t12s_vn_sty("vec", cons(sym("raw"), head(args)), head(tail(args)), tpset, xae_t12s_ety_sty(head(args), smap, tpset))
    elif (al_equal(hd, "vec") and al_num_eq(n, 1)):
        return [sym("bare"), cons(sym("vec"), head(args)), "vec", xae_t12s_ety_sty(head(args), smap, tpset)]
    elif (al_truthy(xae_typed_vec_head_p(hd)) and al_num_eq(n, 1)):
        return xae_t12s_vn_sty(hd, None, head(args), tpset, None)
    elif (al_equal(hd, "pid") and al_num_eq(n, 1)):
        return xae_t12s_wrap(sym("pid"), xae_t12s_ety_sty(head(args), smap, tpset))
    elif (al_equal(hd, "list") and al_num_eq(n, 1)):
        return xae_t12s_wrap(sym("lst"), xae_t12s_ety_sty(head(args), smap, tpset))
    else:
        return xae_t12e_app_sty(et, hd, smap, tpset)

# Substitutes alias type parameters (lowercase name -> argument) throughout an alias body, leaving quoted
# singletons untouched.
def xae_t12s_subst(e, sub):
    if symbolp(e):
        k = xae_t12s_nm(e)
        if ((not (k is None)) and (k in sub)):
            return sub.get(k)
        else:
            return e
    elif al_truthy(xae_t12_quote_type_p(e)):
        return e
    elif pairp(e):
        return cons(xae_t12s_subst(head(e), sub), xae_t12s_subst(tail(e), sub))
    else:
        return e

# Pairs alias type parameter names with the arguments of one alias application.
def xae_t12s_sub_map(tps, args, acc):
    if ((not pairp(tps)) or (not pairp(args))):
        return acc
    else:
        return xae_t12s_sub_map(tail(tps), tail(args), map_put(acc, head(tps), head(args)))

# Resolves the outer alias layers of an annotation WITHOUT ever raising: an alias applied to the wrong number of
# arguments, or a chain deeper than `depth` (a cycle), yields nil so the annotation stays unknown and the
# evaluator's own validation reports it in its usual order. Non-alias heads are returned unchanged.
def xae_t12s_resolve(te, smap, tpset, depth: int):
    if (depth <= 0):
        return None
    elif symbolp(te):
        s = xae_t12s_nm(te)
        if ((s is None) or (s in tpset) or al_truthy(xae_sym_bang_p(te))):
            return te
        else:
            arec = xae_lookup_alias(s, smap)
            if (arec is None):
                return te
            elif (not (al_at(arec, 0) is None)):
                return None
            else:
                return xae_t12s_resolve(al_at(arec, 1), smap, tpset, al_wrap((depth - 1)))
    elif (pairp(te) and
        al_truthy(xae_t12s_nm(head(te))) and
        al_truthy(xae_case_proper_p(te)) and
        (not al_truthy(xae_sym_bang_p(head(te))))):
        s = xae_t12s_nm(head(te))
        arec = (None if (s in tpset) else xae_lookup_alias(s, smap))
        if (arec is None):
            return te
        elif (not al_num_eq(xae_proper_list_len_loop(al_at(arec, 0), 0), xae_proper_list_len_loop(tail(te), 0))):
            return None
        else:
            return xae_t12s_resolve(xae_t12s_subst(al_at(arec, 1), xae_t12s_sub_map(al_at(arec, 0), tail(te), {})), smap, tpset, al_wrap((depth - 1)))
    else:
        return te

# Resolves every member of a type list (an unresolvable member stays nil, so the list is not all singletons).
def xae_t12s_resolve_all(xs, smap, tpset, acc):
    if (not pairp(xs)):
        return reverse(acc)
    else:
        return xae_t12s_resolve_all(tail(xs), smap, tpset, cons(xae_t12s_resolve(head(xs), smap, tpset, 32), acc))

# Static type of a surface annotation in a declaration scope (`tpset` holds the header's type parameters).
def xae_t12s_decl_sty(texpr, smap, tpset):
    return xae_t12s_ety_sty(texpr, smap, tpset)

# Tail-recursively push reversed elements of XS onto STK with space separators for O(N) O(1)-stack formatting.
# local
def xae_t12s_fmt_push_rev(rxs, stk):
    if (not pairp(rxs)):
        return stk
    else:
        s1 = cons(cons(1, head(rxs)), stk)
        s2 = (cons(cons(0, " "), s1) if pairp(tail(rxs)) else s1)
        return xae_t12s_fmt_push_rev(tail(rxs), s2)

# Iterative O(N) chunk builder for `xae-t12s-fmt`: work items are `(0 . literal-str)` or `(1 . type-expr)`.
# local
def xae_t12s_fmt_work(stk, acc) -> str:
    if (not pairp(stk)):
        return bytes_concat(reverse(acc))
    else:
        item = head(stk)
        rem = tail(stk)
        if al_num_eq(head(item), 0):
            return xae_t12s_fmt_work(rem, cons(tail(item), acc))
        else:
            t0 = tail(item)
            if al_truthy(xae_t12_quote_type_p(t0)):
                return xae_t12s_fmt_work(rem, cons(string_downcase(xae_format_sexp(head(tail(t0)))), cons("'", acc)))
            elif symbolp(t0):
                s = (
                    "nil"
                    if (t0 is None)
                    else (lambda d: ("()" if al_equal(d, "!pure") else d))(string_downcase(str(t0)))
                )
                return xae_t12s_fmt_work(rem, cons(s, acc))
            elif (not (pairp(t0) and al_truthy(xae_case_proper_p(t0)))):
                return xae_t12s_fmt_work(rem, cons(string_downcase(xae_format_sexp(t0)), acc))
            elif (al_equal(xae_t12s_hd(t0), "fn") and
                al_num_eq(xae_proper_list_len_loop(t0, 0), 4) and
                al_truthy(xae_t12s_pure_eff_p(nth(3, t0)))):
                return xae_t12s_fmt_work(xae_t12s_fmt_push_rev([nth(2, t0), head(tail(t0)), head(t0)], cons(cons(0, ")"), rem)), cons("(", acc))
            else:
                return xae_t12s_fmt_work(xae_t12s_fmt_push_rev(reverse(t0), cons(cons(0, ")"), rem)), cons("(", acc))

# Space-separated display of a list of type expressions.
def xae_t12s_fmt_list(xs, acc: str) -> str:
    joined = xae_t12s_fmt_work(xae_t12s_fmt_push_rev(reverse(xs), None), None)
    if al_equal(acc, ""):
        return joined
    elif al_equal(joined, ""):
        return acc
    else:
        return (acc + " " + joined)

# True for an effect clause that constrains nothing (`!pure` or `()`), which the compiler's display omits.
def xae_t12s_pure_eff_p(x) -> bool:
    return (al_bool((x is None)) or al_equal(xae_t12s_nm(x), "!pure"))

# Compiler-style display of a type expression: lowercase names, `'s` singletons, `()` for a `!pure` effect
# argument and no effect clause on a pure `fn` type, so diagnostics read like the compiler's.
def xae_t12s_fmt(t0) -> str:
    return xae_t12s_fmt_work([cons(1, t0)], None)

# Lazily format a `'bare` display slot (string or deferred `(vec . elem-ast)`).
# local
def xae_t12s_bare_disp(d) -> str:
    if stringp(d):
        return d
    else:
        return ("(vec " + xae_t12s_fmt(tail(d)) + ")")

# Lazily format a `'vn` element display slot (nil, string, or deferred `(raw . elem-ast)`).
# local
def xae_t12s_vn_edisp(d):
    if (d is None):
        return None
    elif stringp(d):
        return d
    else:
        return xae_t12s_fmt(tail(d))

# Display of one length slot: a count, a rigid parameter name, or `_` for an unbound flexible one.
def xae_t12s_len_disp(l) -> str:
    if (l is None):
        return "_"
    elif stringp(l):
        return l
    else:
        return str(l)

# Display of a length-indexed vector type with an explicit length slot.
def xae_t12s_vn_disp(s, l) -> str:
    ed = xae_t12s_vn_edisp(al_at(s, 2))
    if (ed is None):
        return ("(" + al_at(s, 1) + " " + xae_t12s_len_disp(l) + ")")
    else:
        return ("(" + al_at(s, 1) + " " + ed + " " + xae_t12s_len_disp(l) + ")")

# Display of a closed singleton member list: `'get` for one member, `(or 'get 'post)` for several.
def xae_t12s_syms_disp(ms) -> str:
    if (tail(ms) is None):
        return ("'" + head(ms))
    else:
        return ("(or" + xae_t12s_syms_join(ms, "") + ")")

# Collect ` 'member` chunks in O(N) time for `xae-t12s-syms-join`.
# local
def xae_t12s_syms_parts(ms, acc):
    if (not pairp(ms)):
        return reverse(acc)
    else:
        return xae_t12s_syms_parts(tail(ms), cons(head(ms), cons(" '", acc)))

# Appends ` 'member` for every singleton member.
def xae_t12s_syms_join(ms, acc: str) -> str:
    if (not pairp(ms)):
        return acc
    else:
        return (acc + bytes_concat(xae_t12s_syms_parts(ms, None)))

# Compiler-style display of a static type record.
def xae_t12s_disp(s) -> str:
    tg = xae_t12s_tag(s)
    if al_eq(tg, sym("sym")):
        return "sym"
    elif al_eq(tg, sym("syms")):
        return xae_t12s_syms_disp(al_at(s, 1))
    elif al_eq(tg, sym("vn")):
        return xae_t12s_vn_disp(s, al_at(s, 3))
    elif al_eq(tg, sym("bare")):
        return xae_t12s_bare_disp(al_at(s, 1))
    elif al_eq(tg, sym("pid")):
        return ("(pid " + xae_t12s_disp(al_at(s, 1)) + ")")
    elif al_eq(tg, sym("lst")):
        return ("(list " + xae_t12s_disp(al_at(s, 1)) + ")")
    else:
        return "any"

# Display of the source type when it cannot flow into closed singleton members `tms`, or nil when it flows (or
# is unknown): a plain `sym` never narrows to a singleton, and a set with an extra member is refused whole.
def xae_t12s_sym_bad(tms, s):
    tg = xae_t12s_tag(s)
    if al_eq(tg, sym("sym")):
        return "sym"
    elif (al_eq(tg, sym("syms")) and (not al_truthy(xae_t12s_subset_p(al_at(s, 1), tms)))):
        return xae_t12s_disp(s)
    else:
        return None

# Join of two branch types: equal types stay, two singleton sets form their union, a singleton set and `sym`
# widen to `sym`, and two nominal effect types of one struct (or two function references) union their effect lower
# bounds, as the compiler's covariant effect join does; every other pairing is unknown.
def xae_t12s_join(a, b):
    ta = xae_t12s_tag(a)
    tb = xae_t12s_tag(b)
    if ((ta is None) or (tb is None)):
        return None
    elif al_equal(a, b):
        return a
    elif (al_eq(ta, sym("bare")) and
        al_eq(tb, sym("bare")) and
        al_equal(al_at(a, 2), al_at(b, 2)) and
        al_equal(xae_t12s_bare_disp(al_at(a, 1)), xae_t12s_bare_disp(al_at(b, 1)))):
        return a
    elif (al_eq(ta, sym("syms")) and al_eq(tb, sym("syms"))):
        return [sym("syms"), xae_t12s_uniq(append(al_at(a, 1), al_at(b, 1)), None)]
    elif (al_eq(ta, sym("syms")) and al_eq(tb, sym("sym"))):
        return b
    elif (al_eq(ta, sym("sym")) and al_eq(tb, sym("syms"))):
        return a
    elif (al_eq(ta, sym("nom")) and al_eq(tb, sym("nom")) and al_equal(al_at(a, 1), al_at(b, 1))):
        return [sym("nom"), al_at(a, 1), xae_t12e_union(al_at(a, 2), al_at(b, 2))]
    elif (al_eq(ta, sym("fnref")) and al_eq(tb, sym("fnref"))):
        return [sym("fnref"), xae_t12e_union(al_at(a, 1), al_at(b, 1))]
    else:
        return None

# True when a type mentions a header length parameter by name (as opposed to a literal count) anywhere.
def xae_t12s_has_var_p(s) -> bool:
    tg = xae_t12s_tag(s)
    if al_eq(tg, sym("vn")):
        return stringp(al_at(s, 3))
    elif (al_eq(tg, sym("pid")) or al_eq(tg, sym("lst"))):
        return xae_t12s_has_var_p(al_at(s, 1))
    else:
        return None

# Length-mismatch clause the compiler appends to an argument error (`length mismatch: n vs 2` when a rigid
# parameter is involved, `vector length mismatch: expected 2, got 3` for two counts).
def xae_t12s_len_msg(want, got) -> str:
    if (stringp(want) or stringp(got)):
        return ("length mismatch: " + xae_t12s_len_disp(want) + " vs " + xae_t12s_len_disp(got))
    else:
        return ("vector length mismatch: expected " + xae_t12s_len_disp(want) + ", got " + xae_t12s_len_disp(got))

# Flow of one argument type `s` into length-indexed parameter `p` under the call's flexible length bindings.
# Returns (values error-text-or-nil bindings): an unindexed vector of the same kind is refused, and a length
# that disagrees with the parameter's literal or already-bound flexible length is a mismatch.
def xae_t12s_vn_arg(p, s, binds):
    tg = xae_t12s_tag(s)
    pl = al_at(p, 3)
    if (al_eq(tg, sym("bare")) and al_equal(al_at(s, 2), al_at(p, 1))):
        return (("expected " + xae_t12s_vn_disp(p, (binds.get(pl) if stringp(pl) else pl)) + ", got " + xae_t12s_bare_disp(al_at(s, 1))), binds)
    elif (al_eq(tg, sym("vn")) and al_equal(al_at(s, 1), al_at(p, 1))):
        cur = (binds.get(pl) if stringp(pl) else pl)
        sl = al_at(s, 3)
        if (cur is None):
            return (None, map_put(binds, pl, sl))
        elif al_equal(cur, sl):
            return (None, binds)
        else:
            return (("expected " + xae_t12s_vn_disp(p, cur) + ", got " + xae_t12s_disp(s) + "; " + xae_t12s_len_msg(cur, sl)), binds)
    else:
        return (None, binds)

# Error text when a returned type `s` cannot flow into declared return type `r`, else nil. Inside its own
# definition a length parameter is rigid, so only the identical length (or count) is accepted.
def xae_t12s_ret_bad(r, s):
    tr = xae_t12s_tag(r)
    ts = xae_t12s_tag(s)
    if al_eq(tr, sym("syms")):
        bad = xae_t12s_sym_bad(al_at(r, 1), s)
        if (bad is None):
            return None
        else:
            return ("expected " + xae_t12s_disp(r) + ", got " + bad)
    elif (not al_eq(tr, sym("vn"))):
        return None
    elif (al_eq(ts, sym("bare")) and al_equal(al_at(s, 2), al_at(r, 1))):
        return ("expected " + xae_t12s_disp(r) + ", got " + xae_t12s_bare_disp(al_at(s, 1)))
    elif (al_eq(ts, sym("vn")) and
        al_equal(al_at(s, 1), al_at(r, 1)) and
        (not al_equal(al_at(s, 3), al_at(r, 3)))):
        return ("expected " + xae_t12s_disp(r) + ", got " + xae_t12s_disp(s))
    else:
        return None

# True when a parameter list is not a fixed positional list (an `&rest`-style marker or a dotted tail), so
# positional argument checks are skipped for it.
def xae_t12s_variadic_p(ps) -> bool:
    if (ps is None):
        return None
    elif (not pairp(ps)):
        return True
    elif (symbolp(head(ps)) and
        (not (head(ps) is None)) and
        (al_len(str(head(ps))) > 0) and
        al_num_eq(al_at(str(head(ps)), 0), 38)):
        return True
    else:
        return xae_t12s_variadic_p(tail(ps))

# Static types of a parameter list's annotations in positional order (nil for an untyped parameter).
def xae_t12s_param_stys(ps, smap, tpset, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        p = head(ps)
        return xae_t12s_param_stys(tail(ps), smap, tpset, cons(
            (xae_t12s_decl_sty(head(tail(p)), smap, tpset) if (pairp(p) and pairp(tail(p))) else None),
            acc
        ))

# Declared return annotation following `->` at the head of a definition tail, or nil.
def xae_t12s_ret_texpr(rest):
    if (pairp(rest) and al_equal(xae_t12s_nm(head(rest)), "->") and pairp(tail(rest))):
        return head(tail(rest))
    else:
        return None

# Static type of a declared return annotation. The evaluator reads a 2-element `(T pred)` whose second element
# is a predicate (it mentions `result` or has a predicate head) as a return contract, not a type application,
# so such an annotation is left unknown here; nil when absent.
def xae_t12s_ret_sty(rt, smap, tpset):
    if ((rt is None) or al_truthy(xae_t12s_ret_contract_p(rt))):
        return None
    else:
        return xae_t12s_decl_sty(rt, smap, tpset)

# True for a 2-element return annotation the evaluator reads as a `(T pred)` return contract.
def xae_t12s_ret_contract_p(rt) -> bool:
    return (
        (
            (
                True
                if al_equal(xae_t12s_nm(head(tail(rt))), "result")
                else (
                    al_or(xae_ret_mentions_result_p(head(tail(rt))), lambda: xae_ret_pred_head_p(head(tail(rt))))
                    if pairp(head(tail(rt)))
                    else None
                )
            )
            if al_num_eq(xae_proper_list_len_loop(rt, 0), 2)
            else None
        )
        if pairp(rt)
        else None
    )

# Signature record #(tpset param-types return-type arity raw-param-annotations) of one top-level definition, or
# `dup` for a definition whose parameter list is not positional.
def xae_t12s_sig(f, smap):
    hinfo = xae_parse_fn_hdr(head(tail(f)))
    tpset = al_at(hinfo, 2)
    ps = nth(2, f)
    rt = xae_t12s_ret_texpr(tail(tail(tail(f))))
    if al_truthy(xae_t12s_variadic_p(ps)):
        return sym("dup")
    else:
        return [
            tpset,
            xae_t12s_param_stys(ps, smap, tpset, None),
            xae_t12s_ret_sty(rt, smap, tpset),
            xae_proper_list_len_loop(ps, 0),
            xae_t12_raw_param_tys(ps, None)
        ]

# True for the four function definition heads.
def xae_t12s_def_head_p(hn) -> bool:
    return (
        al_equal(hn, "def") or
        (al_equal(hn, "def-") or (al_equal(hn, "defun") or al_equal(hn, "defun-local")))
    )

# Name a definition form binds, or nil when its header is malformed.
def xae_t12s_def_name(f):
    if (pairp(tail(f)) and pairp(tail(tail(f)))):
        h = head(tail(f))
        if al_truthy(xae_t12s_nm(h)):
            return xae_t12s_nm(h)
        elif pairp(h):
            return xae_t12s_nm(head(h))
        else:
            return None
    else:
        return None

# Counts every definition name anywhere in the program (nested bodies, `impl` blocks and data included), so a
# name bound more than once is never checked against one of its signatures.
def xae_t12s_count_defs(stk, acc):
    if (not pairp(stk)):
        return acc
    else:
        x = head(stk)
        rem = tail(stk)
        if (not pairp(x)):
            return xae_t12s_count_defs(rem, acc)
        elif (al_truthy(xae_t12s_def_head_p(xae_t12s_hd(x))) and (not (xae_t12s_def_name(x) is None))):
            nm = xae_t12s_def_name(x)
            return xae_t12s_count_defs(cons(tail(x), rem), map_put(acc, nm, al_wrap((1 + al_map_get_or(acc, nm, 0)))))
        elif (al_equal(xae_t12s_hd(x), "data") and pairp(tail(x))):
            return xae_t12s_count_defs(rem, xae_t12s_count_variants(tail(tail(x)), acc))
        else:
            return xae_t12s_count_defs(cons(head(x), cons(tail(x), rem)), acc)

# Counts the constructor name of every variant of a `data` form like a definition, so a struct constructor
# signature never stands in for a same-named ADT constructor.
def xae_t12s_count_variants(vs, acc):
    if (not pairp(vs)):
        return acc
    else:
        nm = (xae_t12s_nm(head(head(vs))) if pairp(head(vs)) else xae_t12s_nm(head(vs)))
        return xae_t12s_count_variants(tail(vs), (acc if (nm is None) else map_put(acc, nm, al_wrap((1 + al_map_get_or(acc, nm, 0))))))

# Collects the signature of every top-level definition (inside `progn`, `module` and `__xa_mod_top` wrappers).
def xae_t12s_collect(forms, smap, counts, acc):
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        hn = xae_t12s_hd(f)
        if ((al_equal(hn, "progn") or al_equal(hn, "module")) and al_truthy(xae_case_proper_p(f))):
            return xae_t12s_collect(tail(forms), smap, counts, xae_t12s_collect(tail(f), smap, counts, acc))
        elif (al_equal(hn, "__xa_mod_top") and (xae_proper_list_len_loop(f, 0) >= 3)):
            return xae_t12s_collect(tail(forms), smap, counts, xae_t12s_collect([nth(2, f)], smap, counts, acc))
        elif (al_truthy(xae_t12s_def_head_p(hn)) and (not (xae_t12s_def_name(f) is None))):
            nm = xae_t12s_def_name(f)
            return xae_t12s_collect(tail(forms), smap, counts, map_put(acc, nm, (sym("dup") if (al_map_get_or(counts, nm, 0) > 1) else xae_t12s_sig(f, smap))))
        else:
            return xae_t12s_collect(tail(forms), smap, counts, acc)

# Context record: #(enclosing-function-name-or-nil tpset fsigs smap def-counts effmap). A nil name (top-level code) disables checks.
def xae_t12s_cx_fn(cx):
    return al_at(cx, 0)

# Header type parameters in scope.
def xae_t12s_cx_tps(cx):
    return al_at(cx, 1)

# Collected top-level signatures.
def xae_t12s_cx_sigs(cx):
    return al_at(cx, 2)

# Declaration map for alias expansion.
def xae_t12s_cx_smap(cx):
    return al_at(cx, 3)

# Definition name -> number of definitions of that name anywhere in the program.
def xae_t12s_cx_counts(cx):
    return al_at(cx, 4)

# Top-level function name -> lower bound on the effects its body performs (`xa_eval_t12e.aln`).
def xae_t12s_cx_effmap(cx):
    return al_at(cx, 5)

# Usable signature of an unshadowed call head with `argc` arguments, or nil.
def xae_t12s_call_sig(hn, args, env, cx):
    if (hn in env):
        return None
    else:
        sig = xae_t12s_cx_sigs(cx).get(hn)
        if (vecp(sig) and al_num_eq(al_at(sig, 3), xae_proper_list_len_loop(args, 0))):
            return sig
        else:
            return None

# True when an unshadowed builtin head is in effect: no local binding and no user definition of that name.
def xae_t12s_bi_p(hn, env, cx) -> bool:
    return (al_bool((not (hn in env))) and al_bool((not (hn in xae_t12s_cx_sigs(cx)))))

# Element count of a literal list argument (`nil`, `'(...)`, an unshadowed `(list ...)`), mirroring the
# compiler's `xa-gtyp-lit-list-len`, or nil.
def xae_t12s_lit_list_len(x, env, cx):
    if (x is None):
        return 0
    elif (not pairp(x)):
        return None
    elif al_truthy(xae_t12_quote_type_p(x)):
        q = head(tail(x))
        if (q is None):
            return 0
        elif (pairp(q) and al_truthy(xae_case_proper_p(q))):
            return xae_proper_list_len_loop(q, 0)
        else:
            return None
    elif (al_equal(xae_t12s_hd(x), "list") and
        al_truthy(xae_case_proper_p(x)) and
        al_truthy(xae_t12s_bi_p("list", env, cx))):
        return xae_proper_list_len_loop(tail(x), 0)
    else:
        return None

# Packed kind constructed by a 1-argument `<kind>-from-list`, or nil.
def xae_t12s_fromlist_kind(hn: str):
    n = al_len(hn)
    if ((n > 10) and
        al_equal(al_sub(hn, al_wrap((n - 10)), n), "-from-list") and
        al_truthy(xae_typed_vec_head_p(al_sub(hn, 0, al_wrap((n - 10)))))):
        return al_sub(hn, 0, al_wrap((n - 10)))
    else:
        return None

# Packed kind constructed by a 2-argument `<kind>-make`, or nil.
def xae_t12s_make_kind(hn: str):
    n = al_len(hn)
    if ((n > 5) and
        al_equal(al_sub(hn, al_wrap((n - 5)), n), "-make") and
        al_truthy(xae_typed_vec_head_p(al_sub(hn, 0, al_wrap((n - 5)))))):
        return al_sub(hn, 0, al_wrap((n - 5)))
    else:
        return None

# Packed kind of a length-preserving elementwise builtin, whose result has its first argument's length.
def xae_t12s_keeplen_kind(hn: str):
    if (al_equal(hn, "f64-vec-add") or al_equal(hn, "f64-vec-mul") or al_equal(hn, "f64-vec-scale")):
        return "f64-vec"
    elif (al_equal(hn, "f32-vec-add") or al_equal(hn, "f32-vec-scale")):
        return "f32-vec"
    elif al_equal(hn, "i32-vec-add"):
        return "i32-vec"
    else:
        return None

# Type of a packed-vector builtin result: a literal length infers `(kind N)`, a non-literal one the unindexed
# kind, and an elementwise op keeps its first argument's length; nil for every other call.
def xae_t12s_packed_sty(hn, args, env, cx):
    n = xae_proper_list_len_loop(args, 0)
    fk = xae_t12s_fromlist_kind(hn)
    mk = xae_t12s_make_kind(hn)
    kk = xae_t12s_keeplen_kind(hn)
    if ((not (fk is None)) and al_num_eq(n, 1)):
        l = xae_t12s_lit_list_len(head(args), env, cx)
        if ((not (l is None)) and (l <= 1048576)):
            return [sym("vn"), fk, None, l]
        else:
            return [sym("bare"), fk, fk]
    elif ((not (mk is None)) and al_num_eq(n, 2)):
        l = head(args)
        if (numberp(l) and (not f64p(l)) and (l >= 0) and (l <= 1048576)):
            return [sym("vn"), mk, None, l]
        elif al_truthy(xae_t21_maybe_len_expr_p(l)):
            return None
        else:
            return [sym("bare"), mk, mk]
    elif ((not (kk is None)) and al_num_eq(n, 2)):
        s0 = xae_t12s_sty(head(args), env, cx)
        if (al_eq(xae_t12s_tag(s0), sym("vn")) and al_equal(al_at(s0, 1), kk)):
            return [sym("vn"), kk, None, al_at(s0, 3)]
        else:
            return None
    else:
        return None

# Flexible length bindings a call establishes, ignoring mismatches (the walker reports those).
def xae_t12s_call_binds(pstys, args, env, cx, binds):
    if ((not pairp(pstys)) or (not pairp(args))):
        return binds
    else:
        p = head(pstys)
        if al_eq(xae_t12s_tag(p), sym("vn")):
            _err, b2 = xae_t12s_vn_arg(p, xae_t12s_sty(head(args), env, cx), binds)
            return xae_t12s_call_binds(tail(pstys), tail(args), env, cx, b2)
        else:
            return xae_t12s_call_binds(tail(pstys), tail(args), env, cx, binds)

# Result type of a call to a user definition: its declared return type, with a returned length parameter
# resolved through the call's bindings; a type that still mentions a parameter is unknown, and so is a declared
# `any` result (the compiler types such a call from the definition's body, not as gradual `any`).
def xae_t12s_call_ret(sig, args, env, cx):
    r = al_at(sig, 2)
    if al_eq(xae_t12s_tag(r), sym("any")):
        return None
    elif (not al_truthy(xae_t12s_has_var_p(r))):
        return r
    elif (al_eq(xae_t12s_tag(r), sym("vn")) and stringp(al_at(r, 3))):
        l = (xae_t12s_call_binds(al_at(sig, 1), args, env, cx, {})).get(al_at(r, 3))
        if (l is None):
            return None
        else:
            return [sym("vn"), al_at(r, 1), al_at(r, 2), l]
    else:
        return None

# Common element type of a homogeneous `(list ...)` literal, or nil when any element differs or is unknown: the
# compiler keeps a heterogeneous literal's element types positionally, so `car` of one is its FIRST element's
# type, never a join of all of them.
def xae_t12s_join_all(xs, env, cx, acc):
    if (not pairp(xs)):
        return acc
    elif al_equal(acc, xae_t12s_sty(head(xs), env, cx)):
        return xae_t12s_join_all(tail(xs), env, cx, acc)
    else:
        return None

# Last element of a non-empty proper list.
def xae_t12s_last(xs):
    if pairp(tail(xs)):
        return xae_t12s_last(tail(xs))
    else:
        return head(xs)

# Static type of a compound expression with an unshadowed symbol head.
def xae_t12s_sty_form(hn: str, args, env, cx):
    sig = xae_t12s_call_sig(hn, args, env, cx)
    if (not (sig is None)):
        return xae_t12s_call_ret(sig, args, env, cx)
    elif (hn in xae_t12s_cx_sigs(cx)):
        return None
    elif al_equal(hn, "if"):
        if (pairp(args) and pairp(tail(args)) and pairp(tail(tail(args)))):
            return xae_t12s_join(xae_t12s_sty(head(tail(args)), xae_t12s_narrow(head(args), True, env, cx), cx), xae_t12s_sty(nth(2, args), xae_t12s_narrow(head(args), None, env, cx), cx))
        else:
            return None
    elif al_equal(hn, "progn"):
        if pairp(args):
            return xae_t12s_sty(xae_t12s_last(args), env, cx)
        else:
            return None
    elif al_equal(hn, "cond"):
        return xae_t12s_cond_sty(args, env, cx, None)
    elif (al_equal(hn, "let") or al_equal(hn, "let*")):
        if (pairp(args) and pairp(tail(args))):
            return xae_t12s_sty(xae_t12s_last(tail(args)), xae_t12s_let_env(hn, head(args), env, cx), cx)
        else:
            return None
    elif (al_equal(hn, "list") and pairp(args)):
        l = xae_t12s_wrap(sym("lst"), xae_t12s_join_all(tail(args), env, cx, xae_t12s_sty(head(args), env, cx)))
        if (l is None):
            return xae_t12e_lit_sty(hn, args, env, cx)
        else:
            return l
    elif (al_equal(hn, "car") and pairp(args) and (tail(args) is None)):
        s = xae_t12s_sty(head(args), env, cx)
        if al_eq(xae_t12s_tag(s), sym("lst")):
            return al_at(s, 1)
        else:
            return None
    elif al_equal(hn, "lambda"):
        return xae_t12e_lambda_sty(args, env, cx)
    elif al_equal(hn, "vec"):
        return xae_t12e_lit_sty(hn, args, env, cx)
    else:
        c = xae_t12e_ctor_sty(hn, args, env, cx)
        if (c is None):
            return xae_t12s_packed_sty(hn, args, env, cx)
        else:
            return c

# True for a `cond` test that always holds: an unshadowed `t` or `else`, or a number or string literal.
def xae_t12s_uncond_p(c, env) -> bool:
    return (
        numberp(c) or
        (
            stringp(c) or
            (
                (al_eq(c, True) or (al_equal(xae_t12s_nm(c), "t") or al_equal(xae_t12s_nm(c), "else"))) and
                al_bool((not (xae_t12s_nm(c) in env)))
            )
        )
    )

# Join of the returned arms of a `cond` up to its first unconditional clause, narrowing each arm by its test and
# later arms by the negation of earlier ones; unknown when no unconditional clause ends it (the value may be nil).
def xae_t12s_cond_sty(cls, env, cx, acc):
    if (not pairp(cls)):
        return None
    elif (not (pairp(head(cls)) and pairp(tail(head(cls))))):
        return None
    else:
        cl = head(cls)
        s = xae_t12s_sty(xae_t12s_last(tail(cl)), xae_t12s_narrow(head(cl), True, env, cx), cx)
        j = (s if (acc is None) else xae_t12s_join(acc, s))
        if (j is None):
            return None
        elif al_truthy(xae_t12s_uncond_p(head(cl), env)):
            return j
        else:
            return xae_t12s_cond_sty(tail(cls), xae_t12s_narrow(head(cl), None, env, cx), cx, j)

# Static type of an expression under scope `env` (lowercase name -> type or nil), or nil when unknown.
def xae_t12s_sty(e, env, cx):
    if symbolp(e):
        if (e is None):
            return None
        elif (string_downcase(str(e)) in env):
            return env.get(string_downcase(str(e)))
        else:
            return xae_t12e_sym_sty(string_downcase(str(e)), cx)
    elif (not pairp(e)):
        return None
    elif (al_truthy(xae_t12_quote_type_p(e)) and (not ("quote" in env))):
        s = xae_t12_singleton_name(e)
        if (s is None):
            return None
        else:
            return [sym("syms"), [s]]
    else:
        hn = xae_t12s_hd(e)
        if ((hn is None) or (hn in env)):
            return None
        else:
            return xae_t12s_sty_form(hn, tail(e), env, cx)

# Forgets the static type of every scoped name an expression mentions (names it never binds are left alone),
# the conservative fallback for a test this audit does not model: the compiler may narrow those names there.
def xae_t12s_drop_mentioned(stk, env):
    if ((not pairp(stk)) or al_num_eq(al_len(env), 0)):
        return env
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            k = xae_t12s_nm(x)
            return xae_t12s_drop_mentioned(rem, (map_put(env, k, None) if ((not (k is None)) and (not (env.get(k) is None))) else env))
        elif pairp(x):
            return xae_t12s_drop_mentioned(cons(head(x), cons(tail(x), rem)), env)
        elif vecp(x):
            return xae_t12s_drop_mentioned(append(xae_vec_to_list(x, 0, al_len(x), None), rem), env)
        else:
            return xae_t12s_drop_mentioned(rem, env)

# Marks a scope as possibly unreachable: the compiler may prove a branch dead (its narrowed local becomes the
# bottom type) and then accepts anything there, so every check under a marked scope is skipped. The key is a
# string no source symbol can spell.
def xae_t12s_dead(env):
    return map_put(env, " dead", True)

# True when a scope is marked possibly unreachable.
def xae_t12s_dead_p(env) -> bool:
    return al_bool((" dead" in env))

# True when an expression mentions any name bound in the local scope (a parameter or binder of any type).
def xae_t12s_mentions_local_p(stk, env) -> bool:
    if ((not pairp(stk)) or al_num_eq(al_len(env), 0)):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            if ((not (x is None)) and (string_downcase(str(x)) in env)):
                return True
            else:
                return xae_t12s_mentions_local_p(rem, env)
        elif pairp(x):
            return xae_t12s_mentions_local_p(cons(head(x), cons(tail(x), rem)), env)
        elif vecp(x):
            return xae_t12s_mentions_local_p(append(xae_vec_to_list(x, 0, al_len(x), None), rem), env)
        else:
            return xae_t12s_mentions_local_p(rem, env)

# Narrowing of a local through `(eq x 's)` / `(equal x 's)`, mirroring the compiler's `xa-sym-narrow-eq`: the
# true branch keeps only `'s`, the false branch drops it from a closed set, and a plain `sym` becomes `'s` on the
# true branch only. A branch the test proves unreachable is marked dead, as is either branch of a test on a local
# whose type this audit does not track (a nullable or otherwise unmodeled closed set may make it dead).
def xae_t12s_narrow_eq(c, pol: bool, env):
    pr = xae_t12_eq_pair(tail(c))
    if (pr is None):
        if al_truthy(xae_t12s_mentions_local_p([c], env)):
            return xae_t12s_dead(env)
        else:
            return env
    elif (not (head(pr) in env)):
        return env
    else:
        k = head(pr)
        nm = tail(pr)
        ty = env.get(k)
        tg = xae_t12s_tag(ty)
        if (ty is None):
            return xae_t12s_dead(env)
        elif al_eq(tg, sym("sym")):
            if al_truthy(pol):
                return map_put(env, k, [sym("syms"), [nm]])
            else:
                return env
        elif (al_eq(tg, sym("syms")) and al_truthy(pol)):
            if al_truthy(xae_t12_mem_p(nm, al_at(ty, 1))):
                return map_put(env, k, [sym("syms"), [nm]])
            else:
                return xae_t12s_dead(env)
        elif al_eq(tg, sym("syms")):
            rest = xae_t12_drop_mem(nm, al_at(ty, 1), None)
            if (rest is None):
                return xae_t12s_dead(env)
            else:
                return map_put(env, k, [sym("syms"), rest])
        else:
            return map_put(env, k, None)

# Comparison builtins: their result says nothing about any argument's type, so the compiler never narrows on them.
def xae_t12s_cmp_head_p(hn: str) -> bool:
    return (
        al_equal(hn, "<") or
        (
            al_equal(hn, ">") or
            (
                al_equal(hn, "<=") or
                (
                    al_equal(hn, ">=") or
                    (
                        al_equal(hn, "=") or
                        (
                            al_equal(hn, "fx<") or
                            (
                                al_equal(hn, "fx>") or
                                (
                                    al_equal(hn, "fx<=") or
                                    (
                                        al_equal(hn, "fx>=") or
                                        (
                                            al_equal(hn, "fx=") or
                                            (
                                                al_equal(hn, "f64<") or
                                                (
                                                    al_equal(hn, "f64>") or
                                                    (al_equal(hn, "f64<=") or (al_equal(hn, "f64>=") or al_equal(hn, "f64=")))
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

# True for a test the compiler cannot narrow on: a comparison, or a call to a local or user-defined function
# (only builtin type predicates, `null`, equality and generated struct/ADT predicates narrow).
def xae_t12s_inert_test_p(hn: str, env, cx) -> bool:
    return (True if (hn in env) else (True if (hn in xae_t12s_cx_sigs(cx)) else xae_t12s_cmp_head_p(hn)))

# Collect the proper prefix of `cs` in reverse order into `acc` without crashing on improper lists.
# local
def xae_t12s_rev_prefix(cs, acc):
    if (not pairp(cs)):
        return acc
    else:
        return xae_t12s_rev_prefix(tail(cs), cons(head(cs), acc))

# Push reversed operand list `rcs` onto `stk` tagged with polarity `pol`.
# local
def xae_t12s_push_pol(rcs, pol: bool, stk):
    if (rcs is None):
        return stk
    else:
        return xae_t12s_push_pol(tail(rcs), pol, cons(cons(head(rcs), pol), stk))

# Explicit-stack worker narrowing a branch scope across `eq`/`equal`, `not`, `and`, `or`, and inert/constant tests.
# local
def xae_t12s_narrow_work(stk, env, cx):
    if ((stk is None) or al_truthy(xae_t12s_dead_p(env))):
        return env
    else:
        c = head(head(stk))
        pol = tail(head(stk))
        rest = tail(stk)
        hn = xae_t12s_hd(c)
        if (c is None):
            return xae_t12s_narrow_work(rest, (xae_t12s_dead(env) if al_truthy(pol) else env), cx)
        elif symbolp(c):
            return xae_t12s_narrow_work(rest, (xae_t12s_drop_mentioned([c], env) if (string_downcase(str(c)) in env) else (env if al_truthy(pol) else xae_t12s_dead(env))), cx)
        elif (not pairp(c)):
            return xae_t12s_narrow_work(rest, (env if al_truthy(pol) else xae_t12s_dead(env)), cx)
        elif (hn is None):
            return xae_t12s_narrow_work(rest, xae_t12s_dead(env), cx)
        elif al_truthy(xae_t12s_inert_test_p(hn, env, cx)):
            return xae_t12s_narrow_work(rest, xae_t12s_drop_mentioned([c], env), cx)
        elif (al_equal(hn, "eq") or al_equal(hn, "equal")):
            return xae_t12s_narrow_work(rest, xae_t12s_narrow_eq(c, pol, env), cx)
        elif (al_equal(hn, "not") and pairp(tail(c)) and (tail(tail(c)) is None)):
            return xae_t12s_narrow_work(cons(cons(head(tail(c)), al_bool((not al_truthy(pol)))), rest), env, cx)
        elif (al_equal(hn, "and") and al_truthy(pol)):
            return xae_t12s_narrow_work(xae_t12s_push_pol(xae_t12s_rev_prefix(tail(c), None), True, rest), env, cx)
        elif (al_equal(hn, "or") and (not al_truthy(pol))):
            return xae_t12s_narrow_work(xae_t12s_push_pol(xae_t12s_rev_prefix(tail(c), None), None, rest), env, cx)
        elif al_truthy(xae_t12s_mentions_local_p([c], env)):
            return xae_t12s_narrow_work(rest, xae_t12s_dead(env), cx)
        else:
            return xae_t12s_narrow_work(rest, env, cx)

# Scope of one branch of a test. `eq`/`equal` against a quoted symbol, `not`, a conjunction on its true branch
# and a disjunction on its false branch are modeled; an inert test forgets the names it mentions; any other test
# (a type predicate, `null`, a struct predicate, ...) that mentions a local may prove the branch dead, so the
# branch is marked dead. A constant test marks its never-taken branch dead.
def xae_t12s_narrow(c, pol: bool, env, cx):
    if al_truthy(xae_t12s_dead_p(env)):
        return env
    else:
        return xae_t12s_narrow_work([cons(c, pol)], env, cx)

# Binds one parameter or typed binder: a bare name is unknown, `(x T ...)` takes its declared type.
def xae_t12s_bind_param(p, env, cx):
    if al_truthy(xae_t12s_nm(p)):
        return map_put(env, xae_t12s_nm(p), None)
    elif (pairp(p) and al_truthy(xae_t12s_nm(head(p))) and pairp(tail(p))):
        return map_put(env, xae_t12s_nm(head(p)), xae_t12s_decl_sty(head(tail(p)), xae_t12s_cx_smap(cx), xae_t12s_cx_tps(cx)))
    else:
        return env

# Scope of a definition's parameters: as `xae-t12s-bind-params`, except that a parameter of a positional parameter
# list that is untyped or declared `any` is gradual `any` (the compiler types it so; a `let` binder or a return
# annotated `any` keeps its initializer's type instead), which the effect-claim checks rely on.
def xae_t12s_bind_def_params(ps, env, cx):
    if al_truthy(xae_t12s_variadic_p(ps)):
        return xae_t12s_bind_params(ps, env, cx)
    else:
        return xae_t12s_bind_def_loop(ps, env, cx)

# Worker of `xae-t12s-bind-def-params`.
def xae_t12s_bind_def_loop(ps, env, cx):
    if (not pairp(ps)):
        return env
    elif al_truthy(xae_t12s_nm(head(ps))):
        return xae_t12s_bind_def_loop(tail(ps), map_put(env, xae_t12s_nm(head(ps)), [sym("any")]), cx)
    elif (pairp(head(ps)) and
        al_truthy(xae_t12s_nm(head(head(ps)))) and
        pairp(tail(head(ps))) and
        al_equal(xae_t12s_nm(xae_t12s_resolve(head(tail(head(ps))), xae_t12s_cx_smap(cx), xae_t12s_cx_tps(cx), 32)), "any")):
        return xae_t12s_bind_def_loop(tail(ps), map_put(env, xae_t12s_nm(head(head(ps))), [sym("any")]), cx)
    else:
        return xae_t12s_bind_def_loop(tail(ps), xae_t12s_bind_param(head(ps), env, cx), cx)

# Extends a scope with every entry of a parameter or binder list.
def xae_t12s_bind_params(ps, env, cx):
    if (not pairp(ps)):
        return env
    else:
        return xae_t12s_bind_params(tail(ps), xae_t12s_bind_param(head(ps), env, cx), cx)

# Type one `let` / `let*` binding gives its name: the declared type when annotated, else the initializer's
# inferred type (the compiler infers an unannotated `let` binder from its initializer).
def xae_t12s_bnd_ty(b, ienv, cx):
    lhs = head(b)
    if pairp(lhs):
        if pairp(tail(lhs)):
            return xae_t12s_decl_sty(head(tail(lhs)), xae_t12s_cx_smap(cx), xae_t12s_cx_tps(cx))
        else:
            return None
    elif pairp(tail(b)):
        return xae_t12s_sty(head(tail(b)), ienv, cx)
    else:
        return None

# Name a `let` binding introduces, or nil.
def xae_t12s_bnd_name(b):
    if (not pairp(b)):
        return xae_t12s_nm(b)
    elif pairp(head(b)):
        return xae_t12s_nm(head(head(b)))
    else:
        return xae_t12s_nm(head(b))

# Scope after a `let` (parallel: initializers see `env0`) or `let*` (sequential) binding list.
def xae_t12s_let_env(hn, bnds, env, cx):
    return xae_t12s_let_env_loop(al_equal(hn, "let*"), bnds, env, env, cx)

# Accumulates `let` / `let*` bindings into `env`, typing each initializer in `env0` or the growing scope.
def xae_t12s_let_env_loop(seq: bool, bnds, env0, env, cx):
    if (not pairp(bnds)):
        return env
    else:
        b = head(bnds)
        nm = xae_t12s_bnd_name(b)
        return xae_t12s_let_env_loop(seq, tail(bnds), env0, (
            env
            if (nm is None)
            else map_put(env, nm, (xae_t12s_bnd_ty(b, (env if al_truthy(seq) else env0), cx) if pairp(b) else None))
        ), cx)

# Binds every symbol of a `match` pattern as an unknown local, so a pattern variable never resolves to an outer
# binding or a top-level definition of the same name.
def xae_t12s_bind_all_syms(stk, env):
    if (not pairp(stk)):
        return env
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            return xae_t12s_bind_all_syms(rem, (env if (x is None) else map_put(env, string_downcase(str(x)), None)))
        elif pairp(x):
            return xae_t12s_bind_all_syms(cons(head(x), cons(tail(x), rem)), env)
        elif vecp(x):
            return xae_t12s_bind_all_syms(append(xae_vec_to_list(x, 0, al_len(x), None), rem), env)
        else:
            return xae_t12s_bind_all_syms(rem, env)

# Raises the compiler's `Type error in <fn>: <what>` diagnostic.
def xae_t12s_fail(cx, what: str):
    return xae_raise(("Type error in " + xae_t12s_cx_fn(cx) + ": " + what))

# Checks each argument of a call to a user definition against its parameter's singleton or length-indexed
# type, threading the call's flexible length bindings left to right, and against its effect claims.
def xae_t12s_chk_args(callee, pstys, ptes, tps, args, env, cx, binds):
    if ((not pairp(pstys)) or (not pairp(args))):
        return True
    else:
        p = head(pstys)
        tg = xae_t12s_tag(p)
        s = xae_t12s_sty(head(args), env, cx)
        if al_eq(tg, sym("syms")):
            bad = xae_t12s_sym_bad(al_at(p, 1), s)
            if (bad is None):
                xae_t12e_chk_arg(callee, (head(ptes) if pairp(ptes) else None), tps, s, cx)
                return xae_t12s_chk_args(callee, tail(pstys), (tail(ptes) if pairp(ptes) else None), tps, tail(args), env, cx, binds)
            else:
                return xae_t12s_fail(cx, ("argument to " + callee + " expected " + xae_t12s_disp(p) + ", got " + bad))
        elif al_eq(tg, sym("vn")):
            err, b2 = xae_t12s_vn_arg(p, s, binds)
            if (err is None):
                xae_t12e_chk_arg(callee, (head(ptes) if pairp(ptes) else None), tps, s, cx)
                return xae_t12s_chk_args(callee, tail(pstys), (tail(ptes) if pairp(ptes) else None), tps, tail(args), env, cx, b2)
            else:
                return xae_t12s_fail(cx, ("argument to " + callee + " " + err))
        else:
            xae_t12e_chk_arg(callee, (head(ptes) if pairp(ptes) else None), tps, s, cx)
            return xae_t12s_chk_args(callee, tail(pstys), (tail(ptes) if pairp(ptes) else None), tps, tail(args), env, cx, binds)

# Checks `(send p msg)` on a typed actor handle: the protocol of `(pid T)` is invariant, so a message outside
# a singleton protocol is refused wherever the handle came from.
def xae_t12s_chk_send(args, env, cx):
    ps = xae_t12s_sty(head(args), env, cx)
    if (al_eq(xae_t12s_tag(ps), sym("pid")) and al_eq(xae_t12s_tag(al_at(ps, 1)), sym("syms"))):
        bad = xae_t12s_sym_bad(al_at(al_at(ps, 1), 1), xae_t12s_sty(head(tail(args)), env, cx))
        if (bad is None):
            return True
        else:
            return xae_t12s_fail(cx, ("argument to send expected " + xae_t12s_disp(al_at(ps, 1)) + ", got " + bad))
    else:
        return True

# Checks one call inside a definition body (top-level code is left to evaluation).
def xae_t12s_chk_call(hn: str, args, env, cx):
    if ((xae_t12s_cx_fn(cx) is None) or al_truthy(xae_t12s_dead_p(env))):
        return True
    else:
        sig = xae_t12s_call_sig(hn, args, env, cx)
        if (not (sig is None)):
            return xae_t12s_chk_args(hn, al_at(sig, 1), al_at(sig, 4), al_at(sig, 0), args, env, cx, {})
        elif (al_equal(hn, "send") and
            al_truthy(xae_t12s_bi_p(hn, env, cx)) and
            al_num_eq(xae_proper_list_len_loop(args, 0), 2)):
            return xae_t12s_chk_send(args, env, cx)
        elif (al_equal(hn, "funcall") and al_truthy(xae_t12s_bi_p(hn, env, cx)) and pairp(args)):
            return xae_t12e_chk_funcall("funcall", head(args), tail(args), env, cx)
        elif (al_equal(hn, "apply") and
            al_truthy(xae_t12s_bi_p(hn, env, cx)) and
            pairp(args) and
            pairp(tail(args))):
            return xae_t12e_chk_apply(head(args), tail(args), env, cx)
        else:
            return True

# Checks a typed `let` / `let*` binder against its initializer: a closed singleton set, and the effect claims.
def xae_t12s_chk_bnd(b, ienv, cx):
    if ((not (xae_t12s_cx_fn(cx) is None)) and
        (not al_truthy(xae_t12s_dead_p(ienv))) and
        pairp(b) and
        pairp(head(b)) and
        pairp(tail(head(b))) and
        pairp(tail(b))):
        d = xae_t12s_decl_sty(head(tail(head(b))), xae_t12s_cx_smap(cx), xae_t12s_cx_tps(cx))
        s = xae_t12s_sty(head(tail(b)), ienv, cx)
        bad = (xae_t12s_sym_bad(al_at(d, 1), s) if al_eq(xae_t12s_tag(d), sym("syms")) else None)
        ebad = (
            xae_t12e_flow_bad(head(tail(head(b))), xae_t12s_cx_tps(cx), s, cx, None)
            if (bad is None)
            else None
        )
        if (not (bad is None)):
            return xae_t12s_fail(cx, ("let binding expected " + xae_t12s_disp(d) + ", got " + bad))
        elif (not (ebad is None)):
            return xae_t12s_fail(cx, ("let binding " + ebad))
        else:
            return True
    else:
        return True

# Checks every returned arm of a definition body against its declared return type, descending through `if`,
# `cond`, `progn`, `let` and `let*` tails with the same narrowing the walker applies.
def xae_t12s_chk_tail(e, env, cx, r):
    hn = xae_t12s_hd(e)
    if ((hn is None) or (hn in env)):
        return xae_t12s_chk_ret_one(e, env, cx, r)
    elif al_equal(hn, "if"):
        if (pairp(tail(e)) and pairp(tail(tail(e)))):
            xae_t12s_chk_tail(nth(2, e), xae_t12s_narrow(head(tail(e)), True, env, cx), cx, r)
            if pairp(tail(tail(tail(e)))):
                return xae_t12s_chk_tail(nth(3, e), xae_t12s_narrow(head(tail(e)), None, env, cx), cx, r)
            else:
                return True
        else:
            return True
    elif al_equal(hn, "progn"):
        if pairp(tail(e)):
            return xae_t12s_chk_tail(xae_t12s_last(tail(e)), env, cx, r)
        else:
            return True
    elif (al_equal(hn, "let") or al_equal(hn, "let*")):
        if (pairp(tail(e)) and pairp(tail(tail(e)))):
            return xae_t12s_chk_tail(xae_t12s_last(tail(tail(e))), xae_t12s_let_env(hn, head(tail(e)), env, cx), cx, r)
        else:
            return True
    elif al_equal(hn, "cond"):
        return xae_t12s_chk_cond_tails(tail(e), env, cx, r)
    else:
        return xae_t12s_chk_ret_one(e, env, cx, r)

# Checks the returned arm of each `cond` clause, narrowing later clauses by the negation of earlier tests.
def xae_t12s_chk_cond_tails(cls, env, cx, r):
    if (not pairp(cls)):
        return True
    else:
        cl = head(cls)
        if (pairp(cl) and pairp(tail(cl))):
            xae_t12s_chk_tail(xae_t12s_last(tail(cl)), xae_t12s_narrow(head(cl), True, env, cx), cx, r)
            return xae_t12s_chk_cond_tails(tail(cls), xae_t12s_narrow(head(cl), None, env, cx), cx, r)
        else:
            return xae_t12s_chk_cond_tails(tail(cls), (xae_t12s_narrow(head(cl), None, env, cx) if pairp(cl) else env), cx, r)

# Checks one returned expression against the declared return record #(type annotation).
def xae_t12s_chk_ret_one(e, env, cx, r):
    if al_truthy(xae_t12s_dead_p(env)):
        return True
    else:
        s = xae_t12s_sty(e, env, cx)
        bad = (None if (al_at(r, 0) is None) else xae_t12s_ret_bad(al_at(r, 0), s))
        ebad = (xae_t12e_flow_bad(al_at(r, 1), xae_t12s_cx_tps(cx), s, cx, None) if (bad is None) else None)
        if (not (bad is None)):
            return xae_t12s_fail(cx, ("return " + bad))
        elif (not (ebad is None)):
            return xae_t12s_fail(cx, ("return " + ebad))
        else:
            return True

# Parses a length-indexed vector type `(vec T L)` / `(!vec T L)` / `(f64-vec L)` into #(kind elem len), mirroring
# the compiler's `xa-vecn-parse` (the length still unvalidated), or nil.
def xae_t12s_vecn_parse(typ):
    if (not (pairp(typ) and al_truthy(xae_t12s_nm(head(typ))) and al_truthy(xae_case_proper_p(typ)))):
        return None
    else:
        raw = xae_t12s_nm(head(typ))
        kind = (al_sub(raw, 1, al_len(raw)) if ((al_len(raw) > 1) and al_num_eq(al_at(raw, 0), 33)) else raw)
        args = tail(typ)
        n = xae_proper_list_len_loop(args, 0)
        if (al_equal(kind, "vec") and al_num_eq(n, 2) and al_truthy(xae_t12s_len_arg_p(head(tail(args))))):
            return [kind, head(args), head(tail(args))]
        elif (al_truthy(xae_typed_vec_head_p(kind)) and
            al_num_eq(n, 1) and
            al_truthy(xae_t12s_len_arg_p(head(args)))):
            return [kind, None, head(args)]
        else:
            return None

# True for an integer literal, a plausible length parameter name, or a compound length form.
def xae_t12s_len_arg_p(x) -> bool:
    return (True if pairp(x) else (True if (numberp(x) and (not f64p(x))) else xae_t12_len_sym_p(x)))

# Pushes a list of type arguments onto the role-scan worklist, all in value-type position.
def xae_t12s_roles_push_args(xs, rem):
    if (not pairp(xs)):
        return rem
    else:
        return xae_t12s_roles_push_args(tail(xs), cons(cons(head(xs), None), rem))

# Pushes the value type of each `(key T)` field of a record type (an `&open` row variable plays neither role).
def xae_t12s_rec_roles_push(items, rem):
    if (not pairp(items)):
        return rem
    elif al_equal(xae_t12s_nm(head(items)), "&open"):
        return rem
    elif (pairp(head(items)) and al_truthy(xae_case_proper_p(head(items))) and pairp(tail(head(items)))):
        return xae_t12s_rec_roles_push(tail(items), cons(cons(xae_t12s_last(head(items)), None), rem))
    else:
        return xae_t12s_rec_roles_push(tail(items), rem)

# Pushes the type arguments of one type expression, tagging a vector length slot, mirroring the compiler's
# `xa-vecn-roles-push`: a `(fn ...)` parameter list is a list of types, not a constructor application.
def xae_t12s_roles_push(typ, rem):
    pr = xae_t12s_vecn_parse(typ)
    hn = xae_t12s_hd(typ)
    if (not (pr is None)):
        l = al_at(pr, 2)
        rem1 = (xae_t21_roles_push_len(l, rem) if pairp(l) else cons(cons(l, True), rem))
        if (al_at(pr, 1) is None):
            return rem1
        else:
            return cons(cons(al_at(pr, 1), None), rem1)
    elif (not (pairp(typ) and al_truthy(xae_case_proper_p(typ)))):
        return rem
    elif (al_equal(hn, "record") or al_equal(hn, "!record")):
        return xae_t12s_rec_roles_push(tail(typ), rem)
    elif (al_equal(hn, "fn") and pairp(tail(typ))):
        return xae_t12s_roles_push_args(head(tail(typ)), xae_t12s_roles_push_args(tail(tail(typ)), rem))
    elif symbolp(head(typ)):
        return xae_t12s_roles_push_args(tail(typ), rem)
    else:
        return xae_t12s_roles_push_args(typ, rem)

# Worklist walk collecting the header parameters used as vector lengths (in discovery order) and as value
# types; returns (values lens vals).
def xae_t12s_roles_loop(stk, tpset, lens, vals):
    if (not pairp(stk)):
        return (reverse(lens), vals)
    else:
        it = head(stk)
        typ = head(it)
        rem = tail(stk)
        if (al_truthy(tail(it)) and symbolp(typ)):
            if (al_truthy(xae_t12_len_sym_p(typ)) and (string_downcase(str(typ)) in tpset)):
                return xae_t12s_roles_loop(rem, tpset, cons(string_downcase(str(typ)), lens), vals)
            else:
                return xae_t12s_roles_loop(rem, tpset, lens, vals)
        elif symbolp(typ):
            s = xae_t12s_nm(typ)
            if ((not (s is None)) and (s in tpset)):
                return xae_t12s_roles_loop(rem, tpset, lens, map_put(vals, s, True))
            else:
                return xae_t12s_roles_loop(rem, tpset, lens, vals)
        elif (pairp(typ) and al_truthy(xae_case_proper_p(typ))):
            return xae_t12s_roles_loop(xae_t12s_roles_push(typ, rem), tpset, lens, vals)
        else:
            return xae_t12s_roles_loop(rem, tpset, lens, vals)

# Signature type annotations in role-scan form: every typed parameter, then every `-> T` in the definition tail.
def xae_t12s_sig_types(ps, rest, acc):
    if pairp(ps):
        return xae_t12s_sig_types(tail(ps), rest, (
            cons(cons(head(tail(head(ps))), None), acc)
            if (pairp(head(ps)) and al_truthy(xae_case_proper_p(head(ps))) and pairp(tail(head(ps))))
            else acc
        ))
    elif (not pairp(rest)):
        return acc
    elif (al_equal(xae_t12s_nm(head(rest)), "->") and pairp(tail(rest))):
        return xae_t12s_sig_types(None, tail(tail(rest)), cons(cons(head(tail(rest)), None), acc))
    else:
        return xae_t12s_sig_types(None, tail(rest), acc)

# Rejects a generic header that uses one parameter as BOTH a vector length and a value type, mirroring the
# compiler's `xa-vecn-chk-sig-roles`: no instantiation could satisfy both roles.
def xae_t12s_chk_roles(fname: str, tpset, ps, rest):
    if al_num_eq(al_len(tpset), 0):
        return True
    else:
        lens, vals = xae_t12s_roles_loop(xae_t12s_sig_types(ps, rest, None), tpset, None, {})
        bad = xae_t12_hy_first_hit(lens, vals)
        if (bad is None):
            return True
        else:
            return xae_raise(("Type error in " + fname + ": parameter " + bad + " is used both as a vector length and as a value type; use two separate parameters"))

# Walks a list of expressions.
def xae_t12s_walk_list(xs, env, cx):
    if (not pairp(xs)):
        return True
    else:
        xae_t12s_walk(head(xs), env, cx)
        return xae_t12s_walk_list(tail(xs), env, cx)

# Body of a definition or `lambda` tail without its leading `-> RetType` annotation.
def xae_t12s_body(rest):
    if (pairp(rest) and al_equal(xae_t12s_nm(head(rest)), "->") and pairp(tail(rest))):
        return tail(tail(rest))
    else:
        return rest

# Audits one definition: the header role check, every body form under the typed-parameter scope, and the
# returned arms against the declared return type. A name defined more than once is audited under a dead scope,
# since only one of its bodies is the program's (the compiler checks the definition that survives).
def xae_t12s_walk_def(args, env, cx):
    if (not (pairp(args) and pairp(tail(args)))):
        return True
    else:
        hinfo = xae_parse_fn_hdr(head(args))
        fname = str(al_at(hinfo, 0))
        tpset = al_at(hinfo, 2)
        _rc = (
            xae_t12s_chk_roles(fname, tpset, head(tail(args)), tail(tail(args)))
            if (pairp(head(args)) and pairp(tail(tail(args))))
            else True
        )
        _dc = xae_t12c_chk_def(
            fname,
            head(tail(args)),
            tail(tail(args)),
            al_at(hinfo, 4),
            (
                True
                if (not (xae_t12s_ret_texpr(tail(tail(args))) is None))
                else xae_caps_typed_params_p(head(tail(args)))
            ),
            cx
        )
        cx2 = [
            fname,
            tpset,
            xae_t12s_cx_sigs(cx),
            xae_t12s_cx_smap(cx),
            xae_t12s_cx_counts(cx),
            xae_t12s_cx_effmap(cx)
        ]
        env1 = xae_t12s_bind_def_params(head(tail(args)), env, cx2)
        env2 = (
            xae_t12s_dead(env1)
            if (al_map_get_or(xae_t12s_cx_counts(cx), string_downcase(fname), 0) > 1)
            else env1
        )
        rt = xae_t12s_ret_texpr(tail(tail(args)))
        body = xae_t12s_body(tail(tail(args)))
        xae_t12s_walk_list(body, env2, cx2)
        if ((not (rt is None)) and pairp(body) and (not al_truthy(xae_t12s_ret_contract_p(rt)))):
            return xae_t12s_chk_tail(xae_t12s_last(body), env2, cx2, [xae_t12s_ret_sty(rt, xae_t12s_cx_smap(cx2), tpset), rt])
        else:
            return True

# Audits a `lambda` body under its binders (the enclosing definition's type parameters stay in scope).
def xae_t12s_walk_lambda(args, env, cx):
    if (not pairp(args)):
        return True
    else:
        return xae_t12s_walk_list(xae_t12s_body(tail(args)), xae_t12s_bind_params(head(args), env, cx), cx)

# Walks each binding's initializer, checking typed singleton binders, in parallel or sequential scope.
def xae_t12s_walk_bnds(bnds, seq: bool, env0, env, cx):
    if (not pairp(bnds)):
        return True
    else:
        b = head(bnds)
        ienv = (env if al_truthy(seq) else env0)
        if pairp(b):
            xae_t12s_walk_list(tail(b), ienv, cx)
        else:
            True
        xae_t12s_chk_bnd(b, ienv, cx)
        return xae_t12s_walk_bnds(tail(bnds), seq, env0, (xae_t12s_let_env_loop(True, [b], env0, env, cx) if al_truthy(seq) else env), cx)

# Audits `let` / `let*`: initializers, then the body under the binders' declared or inferred types.
def xae_t12s_walk_let(hn: str, args, env, cx):
    if (not pairp(args)):
        return True
    else:
        xae_t12s_walk_bnds(head(args), al_equal(hn, "let*"), env, env, cx)
        return xae_t12s_walk_list(tail(args), xae_t12s_let_env(hn, head(args), env, cx), cx)

# Audits `par-let`: initializers in the outer scope, the body with only the binders' declared types.
def xae_t12s_walk_par_let(args, env, cx):
    if (not pairp(args)):
        return True
    else:
        xae_t12s_walk_bnds(head(args), None, env, env, cx)
        return xae_t12s_walk_list(tail(args), xae_t12s_par_env(head(args), env, cx), cx)

# Scope after a `par-let` binding list: annotated binders keep their declared type, the rest are unknown.
def xae_t12s_par_env(bnds, env, cx):
    if (not pairp(bnds)):
        return env
    else:
        return xae_t12s_par_env(tail(bnds), (xae_t12s_bind_param(head(head(bnds)), env, cx) if pairp(head(bnds)) else env), cx)

# Audits `bind` / `mv-let`: the producer in the outer scope, the body under the binders.
def xae_t12s_walk_bind(args, env, cx):
    if (not (pairp(args) and pairp(tail(args)))):
        return True
    else:
        xae_t12s_walk(head(tail(args)), env, cx)
        return xae_t12s_walk_list(tail(tail(args)), xae_t12s_bind_params(head(args), env, cx), cx)

# True when `e` is an unshadowed, non-inert `and` (for `pol = t`) or `or` (for `pol = nil`) short-circuit form.
# local
def xae_t12s_sc_match_p(e, pol: bool, env, cx) -> bool:
    hn = xae_t12s_hd(e)
    return (
        al_bool((not (hn is None))) and
        (
            al_equal(hn, ("and" if al_truthy(pol) else "or")) and
            al_bool((not al_truthy(xae_t12s_inert_test_p(hn, env, cx))))
        )
    )

# Audits `e` and returns its `pol`-narrowed scope in one O(N) pass without re-traversing nested `and`/`or`.
# local
def xae_t12s_walk_narrow(e, pol: bool, env, cx):
    if al_truthy(xae_t12s_sc_match_p(e, pol, env, cx)):
        return xae_t12s_walk_sc_env(tail(e), pol, env, cx, True)
    else:
        xae_t12s_walk(e, env, cx)
        return xae_t12s_narrow(e, pol, env, cx)

# Walks short-circuit `and`/`or` operands once, computing the final narrowed scope only when `need-env` is true.
# local
def xae_t12s_walk_sc_env(args, pol: bool, env, cx, need_env: bool):
    if (not pairp(args)):
        return env
    elif (not pairp(tail(args))):
        if al_truthy(need_env):
            return xae_t12s_walk_narrow(head(args), pol, env, cx)
        else:
            xae_t12s_walk(head(args), env, cx)
            return env
    else:
        return xae_t12s_walk_sc_env(tail(args), pol, xae_t12s_walk_narrow(head(args), pol, env, cx), cx, need_env)

# Audits `if` with narrowing on both branches without re-traversing nested `and`/`or` tests.
def xae_t12s_walk_if(args, env, cx):
    if (not pairp(args)):
        return True
    else:
        c = head(args)
        has_t = pairp(tail(args))
        has_f = pairp(tail(tail(args)))
        m_t = (xae_t12s_sc_match_p(c, True, env, cx) if al_truthy(has_t) else None)
        m_f = (
            (xae_t12s_sc_match_p(c, None, env, cx) if al_truthy(has_f) else None)
            if (not al_truthy(m_t))
            else None
        )
        if al_truthy(m_t):
            et = xae_t12s_walk_narrow(c, True, env, cx)
            xae_t12s_walk(head(tail(args)), et, cx)
            if al_truthy(has_f):
                return xae_t12s_walk_list(tail(tail(args)), xae_t12s_narrow(c, None, env, cx), cx)
            else:
                return True
        elif al_truthy(m_f):
            ef = xae_t12s_walk_narrow(c, None, env, cx)
            if al_truthy(has_t):
                xae_t12s_walk(head(tail(args)), xae_t12s_narrow(c, True, env, cx), cx)
            else:
                True
            return xae_t12s_walk_list(tail(tail(args)), ef, cx)
        else:
            xae_t12s_walk(c, env, cx)
            if al_truthy(has_t):
                xae_t12s_walk(head(tail(args)), xae_t12s_narrow(c, True, env, cx), cx)
            else:
                True
            if al_truthy(has_f):
                return xae_t12s_walk_list(tail(tail(args)), xae_t12s_narrow(c, None, env, cx), cx)
            else:
                return True

# Audits `cond` clauses, narrowing each body by its test and later clauses by earlier tests' negation in O(N).
def xae_t12s_walk_cond(cls, env, cx):
    if (not pairp(cls)):
        return True
    else:
        cl = head(cls)
        more = pairp(tail(cls))
        if (not pairp(cl)):
            return xae_t12s_walk_cond(tail(cls), env, cx)
        else:
            test = head(cl)
            has_b = pairp(tail(cl))
            m_t = (xae_t12s_sc_match_p(test, True, env, cx) if al_truthy(has_b) else None)
            m_f = (
                (xae_t12s_sc_match_p(test, None, env, cx) if al_truthy(more) else None)
                if (not al_truthy(m_t))
                else None
            )
            if al_truthy(m_t):
                et = xae_t12s_walk_narrow(test, True, env, cx)
                xae_t12s_walk_list(tail(cl), et, cx)
                if al_truthy(more):
                    return xae_t12s_walk_cond(tail(cls), xae_t12s_narrow(test, None, env, cx), cx)
                else:
                    return True
            elif al_truthy(m_f):
                ef = xae_t12s_walk_narrow(test, None, env, cx)
                if al_truthy(has_b):
                    xae_t12s_walk_list(tail(cl), xae_t12s_narrow(test, True, env, cx), cx)
                else:
                    True
                return xae_t12s_walk_cond(tail(cls), ef, cx)
            else:
                xae_t12s_walk(test, env, cx)
                if al_truthy(has_b):
                    xae_t12s_walk_list(tail(cl), xae_t12s_narrow(test, True, env, cx), cx)
                else:
                    True
                if al_truthy(more):
                    return xae_t12s_walk_cond(tail(cls), xae_t12s_narrow(test, None, env, cx), cx)
                else:
                    return True

# Audits short-circuit `and` / `or` operands, narrowing each by the operands before it.
def xae_t12s_walk_sc(args, pol: bool, env, cx):
    xae_t12s_walk_sc_env(args, pol, env, cx, None)
    return True

# Audits `case`: arm bodies forget the scrutinee's names (the compiler may narrow them per arm).
def xae_t12s_walk_case(args, env, cx):
    if (not pairp(args)):
        return True
    else:
        xae_t12s_walk(head(args), env, cx)
        return xae_t12s_walk_arms(tail(args), xae_t12s_drop_mentioned([head(args)], env), cx, None)

# Walks the bodies of `case` / `match` clauses; with `pats`, each clause's pattern symbols are bound unknown.
def xae_t12s_walk_arms(cls, env, cx, pats: bool):
    if (not pairp(cls)):
        return True
    else:
        if pairp(head(cls)):
            xae_t12s_walk_list(tail(head(cls)), (xae_t12s_bind_all_syms([head(head(cls))], env) if al_truthy(pats) else env), cx)
        else:
            True
        return xae_t12s_walk_arms(tail(cls), env, cx, pats)

# Audits `match` / `recv-match`: the scrutinee, then each arm under its pattern binders. Patterns, ADT tags and
# `:when` guards narrow (and may prove an arm dead, or narrow a later arm by a failed guard) in ways this audit
# does not model, so the arms are walked under a scope marked dead: nested definitions keep their role check.
def xae_t12s_walk_match(hn: str, args, env, cx):
    if al_equal(hn, "recv-match"):
        return xae_t12s_walk_arms(args, xae_t12s_dead(env), cx, True)
    elif (not pairp(args)):
        return True
    else:
        xae_t12s_walk(head(args), env, cx)
        return xae_t12s_walk_arms(tail(args), xae_t12s_dead(env), cx, True)

# Forms whose operands are data, declarations or constructs this audit does not model; they are not walked.
def xae_t12s_opaque_p(hn: str) -> bool:
    return (
        al_equal(hn, "quote") or
        (
            al_equal(hn, "quasiquote") or
            (
                al_equal(hn, "__xa_vec_lit") or
                (
                    al_equal(hn, "->>") or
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
                                                    al_equal(hn, "import") or
                                                    (al_equal(hn, "defmacro") or (al_equal(hn, "extern-c") or al_equal(hn, "export-c")))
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

# Dispatches one compound form with a symbol head.
def xae_t12s_walk_form(hn: str, args, env, cx):
    if al_equal(hn, "impl"):
        return xae_t12c_chk_impl(args, cx)
    elif al_truthy(xae_t12s_opaque_p(hn)):
        return True
    elif al_truthy(xae_t12s_def_head_p(hn)):
        return xae_t12s_walk_def(args, env, cx)
    elif al_equal(hn, "lambda"):
        return xae_t12s_walk_lambda(args, env, cx)
    elif (al_equal(hn, "let") or al_equal(hn, "let*")):
        return xae_t12s_walk_let(hn, args, env, cx)
    elif al_equal(hn, "par-let"):
        return xae_t12s_walk_par_let(args, env, cx)
    elif (al_equal(hn, "bind") or al_equal(hn, "mv-let")):
        return xae_t12s_walk_bind(args, env, cx)
    elif al_equal(hn, "if"):
        return xae_t12s_walk_if(args, env, cx)
    elif al_equal(hn, "cond"):
        return xae_t12s_walk_cond(args, env, cx)
    elif (al_equal(hn, "and") and (not ("and" in env))):
        return xae_t12s_walk_sc(args, True, env, cx)
    elif (al_equal(hn, "or") and (not ("or" in env))):
        return xae_t12s_walk_sc(args, None, env, cx)
    elif al_equal(hn, "case"):
        return xae_t12s_walk_case(args, env, cx)
    elif (al_equal(hn, "match") or al_equal(hn, "recv-match")):
        return xae_t12s_walk_match(hn, args, env, cx)
    else:
        xae_t12s_walk_list(args, env, cx)
        return xae_t12s_chk_call(hn, args, env, cx)

# Walks one expression for the static singleton and length checks.
def xae_t12s_walk(e, env, cx):
    if (not pairp(e)):
        return True
    elif (xae_t12s_hd(e) is None):
        return xae_t12s_walk_list(e, env, cx)
    else:
        return xae_t12s_walk_form(xae_t12s_hd(e), tail(e), env, cx)

# Runs the static singleton-symbol and length-variable checks over a whole expanded program.
def xae_t12s_program(forms, smap0):
    counts = xae_t12s_count_defs([forms], {})
    structs = xae_t12e_collect_structs(forms, {})
    smap = map_put(smap0, xae_t12e_skey(), structs)
    sigs0 = xae_t12s_collect(forms, smap, counts, {})
    sigs = xae_t12e_ctor_sigs(map_keys(structs), smap, counts, sigs0)
    cx0 = [None, {}, sigs, smap, counts, {}]
    effmap = xae_t12e_effmap(xae_t12e_top_defs(forms, None), cx0, {}, 16)
    return xae_t12s_walk_list(forms, {}, [None, {}, sigs, smap, counts, effmap])

