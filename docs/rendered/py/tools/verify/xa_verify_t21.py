# [Alien pure view (python) | 282 fns, 0 structs | 0 effectful]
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

# Short-circuiting Result binder `(cons ok val)` local to this shard, so it depends on no tool's macro.
# macro
def xat21_let_ok(bnds, *body):
    if (bnds is None):
        if (tail(body) is None):
            return head(body)
        else:
            return [sym("progn"), *body]
    else:
        b = head(bnds)
        return [sym("let"), [[sym("res#"), nth(1, b)]], [sym("if"), [sym("null"), [sym("car"), sym("res#")]], sym("res#"), [sym("let"), [[head(b), [sym("cdr"), sym("res#")]]], [sym("xat21-let-ok"), tail(bnds), *body]]]]

# Canonical lowercase spelling of a symbol or type, the key of every table in this shard.
def xat21_lc(x):
    return string_downcase((str(x) if symbolp(x) else format_sexp(x)))

# Length of a proper list, or -1 for an improper one.
def xat21_plen_loop(xs, n: int) -> int:
    if (xs is None):
        return n
    elif pairp(xs):
        return xat21_plen_loop(tail(xs), al_wrap((n + 1)))
    else:
        return -1

# Length of a proper list, or -1.
def xat21_plen(xs) -> int:
    return xat21_plen_loop(xs, 0)

# True for a proper list (nil included).
def xat21_plist_p(xs) -> bool:
    return al_bool((xat21_plen(xs) >= 0))

# True for a non-nil symbol other than `t`.
def xat21_name_p(x) -> bool:
    return (symbolp(x) and (al_bool((not (x is None))) and al_bool((not al_eq(x, True)))))

# True when `x` is the symbol spelled `name` (case-insensitively).
def xat21_is(x, name: str) -> bool:
    return (al_equal(xat21_lc(x), name) if al_truthy(xat21_name_p(x)) else None)

# True when a form is a proper list headed by the symbol spelled `name`.
def xat21_form_p(f, name: str) -> bool:
    return ((xat21_is(head(f), name) if al_truthy(xat21_plist_p(f)) else None) if pairp(f) else None)

# True for a `def`-family head.
def xat21_def_head_p(h) -> bool:
    return al_or(
        xat21_is(h, "def"),
        lambda: al_or(
            xat21_is(h, "defun"),
            lambda: al_or(xat21_is(h, "def-"), lambda: xat21_is(h, "defun-local"))
        )
    )

# True for an effect symbol `!e` / `!io` (never the unique sigil `!T` of a type: those are lists or longer names
# the caller never passes here).
def xat21_eff_sym_p(x) -> bool:
    return (string_eq_at(xat21_lc(x), 0, "!") if al_truthy(xat21_name_p(x)) else None)

# True for an effect clause: an effect symbol or a non-empty proper list of them.
def xat21_eff_clause_p(x) -> bool:
    if al_truthy(xat21_eff_sym_p(x)):
        return True
    elif (pairp(x) and al_truthy(xat21_plist_p(x))):
        return xat21_all_eff_p(x)
    else:
        return None

# True when every element of a proper list is an effect symbol.
def xat21_all_eff_p(xs) -> bool:
    if (xs is None):
        return True
    elif al_truthy(xat21_eff_sym_p(head(xs))):
        return xat21_all_eff_p(tail(xs))
    else:
        return None

# True when an effect clause names only `!pure`.
def xat21_pure_clause_p(x) -> bool:
    if (x is None):
        return True
    elif al_truthy(xat21_eff_sym_p(x)):
        return al_equal(xat21_lc(x), "!pure")
    elif pairp(x):
        return (xat21_pure_clause_p(tail(x)) if al_truthy(xat21_pure_clause_p(head(x))) else None)
    else:
        return None

# Append two proper lists.
def xat21_app(a, b):
    if (a is None):
        return b
    else:
        return append(a, b)

# Membership of a string in a list of strings.
def xat21_smem_p(s: str, xs) -> bool:
    if (xs is None):
        return None
    elif al_equal(s, head(xs)):
        return True
    else:
        return xat21_smem_p(s, tail(xs))

# Add a string to a list unless present, keeping first-seen order (the list is built reversed).
def xat21_sadd(s: str, xs):
    if al_truthy(xat21_smem_p(s, xs)):
        return xs
    else:
        return cons(s, xs)

# Hex digit of a nibble.
def xat21_hex(v: int) -> str:
    return al_sub("0123456789abcdef", v, al_wrap((v + 1)))

# Injective z-encoding loop: `[a-y0-9]` kept, every other byte (`z` included) written `z` plus two hex digits.
def xat21_zenc_loop(s: str, i: int, n: int, acc: str) -> str:
    if (i >= n):
        return acc
    else:
        c = al_at(s, i)
        return xat21_zenc_loop(s, al_wrap((i + 1)), n, (acc + (
            al_sub(s, i, al_wrap((i + 1)))
            if (((c >= 97) and (c <= 121)) or ((c >= 48) and (c <= 57)))
            else ("z" + xat21_hex(al_wrap((c // 16))) + xat21_hex((c % 16)))
        )))

# Module-qualified z-encoding of a lowercased name or type key (`a/Point` and `b/Point` never collide).
def xat21_zenc(s: str) -> str:
    return xat21_zenc_loop(s, 0, al_len(s), "")

# Leading clauses `(requires ...)` / `(ensures ...)` / `(decreases ...)` of a body, as a list.
def xat21_contracts(body, acc):
    if (pairp(body) and
        pairp(head(body)) and
        (al_truthy(xat21_is(head(head(body)), "requires")) or
            al_truthy(xat21_is(head(head(body)), "ensures")) or
            al_truthy(xat21_is(head(head(body)), "decreases")))):
        return xat21_contracts(tail(body), cons(head(body), acc))
    else:
        return reverse(acc)

# Requires/ensures clauses only (a wrapper re-states them; termination stays with the impl).
def xat21_req_ens(cs, acc):
    if (cs is None):
        return reverse(acc)
    elif al_truthy(xat21_is(head(head(cs)), "decreases")):
        return xat21_req_ens(tail(cs), acc)
    else:
        return xat21_req_ens(tail(cs), cons(head(cs), acc))

# True when a contract list carries a `decreases` clause.
def xat21_has_decreases_p(cs) -> bool:
    if (cs is None):
        return None
    elif al_truthy(xat21_is(head(head(cs)), "decreases")):
        return True
    else:
        return xat21_has_decreases_p(tail(cs))

# Split a `def` form `(def name params [-> R] [effects] body...)` into `(vec name params ret effects body)`.
def xat21_split_def(f):
    nm = (head(nth(1, f)) if pairp(nth(1, f)) else nth(1, f))
    r0 = tail(tail(tail(f)))
    has_ret = ((pairp(tail(r0)) if al_truthy(xat21_is(head(r0), "->")) else None) if pairp(r0) else None)
    ret = (head(tail(r0)) if al_truthy(has_ret) else None)
    r1 = (tail(tail(r0)) if al_truthy(has_ret) else r0)
    has_eff = ((xat21_eff_clause_p(head(r1)) if pairp(tail(r1)) else None) if pairp(r1) else None)
    eff = (head(r1) if al_truthy(has_eff) else None)
    body = (tail(r1) if al_truthy(has_eff) else r1)
    return [nm, nth(2, f), ret, eff, body]

# Header type variables of a generic def `(def (name a b :where ...) ...)`: the symbols before any keyword,
# effect variables excluded.
def xat21_hdr_tvs(hdr, acc):
    if (not pairp(hdr)):
        return reverse(acc)
    elif (al_truthy(xat21_name_p(head(hdr))) and al_truthy(string_eq_at(xat21_lc(head(hdr)), 0, ":"))):
        return reverse(acc)
    elif al_truthy(xat21_eff_sym_p(head(hdr))):
        return xat21_hdr_tvs(tail(hdr), acc)
    elif al_truthy(xat21_name_p(head(hdr))):
        return xat21_hdr_tvs(tail(hdr), cons(xat21_lc(head(hdr)), acc))
    elif (pairp(head(hdr)) and al_truthy(xat21_name_p(head(head(hdr))))):
        return xat21_hdr_tvs(tail(hdr), cons(xat21_lc(head(head(hdr))), acc))
    else:
        return xat21_hdr_tvs(tail(hdr), acc)

# Name and type of one parameter spec: `x`, `(x T)` or `(x T pred)`; `(cons name type-or-nil)`.
def xat21_param(p):
    if al_truthy(xat21_name_p(p)):
        return cons(p, None)
    elif (pairp(p) and al_truthy(xat21_name_p(head(p))) and pairp(tail(p))):
        return cons(head(p), head(tail(p)))
    elif (pairp(p) and al_truthy(xat21_name_p(head(p)))):
        return cons(head(p), None)
    else:
        return cons(None, None)

# Symbols mentioned anywhere in a tree (quoted data included: freshness must avoid every spelling).
def xat21_syms_loop(stk, acc):
    if (stk is None):
        return acc
    elif pairp(head(stk)):
        return xat21_syms_loop(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), acc)
    elif al_truthy(xat21_name_p(head(stk))):
        return xat21_syms_loop(tail(stk), map_put(acc, xat21_lc(head(stk)), True))
    else:
        return xat21_syms_loop(tail(stk), acc)

# Set (map) of every lowercased symbol spelling in a tree.
def xat21_syms(tree):
    return xat21_syms_loop([tree], {})

# Fresh name `<base><k>` absent from a symbol set.
def xat21_fresh(base: str, used, k: int) -> str:
    s = (base + str(k))
    if (s in used):
        return xat21_fresh(base, used, al_wrap((k + 1)))
    else:
        return s

# Method record of a trait signature item `(m params -> R [effects] contracts...)`:
# `(vec name params ret effects contracts default-p)`.
def xat21_parse_sig(it):
    r0 = tail(tail(it))
    has_ret = ((pairp(tail(r0)) if al_truthy(xat21_is(head(r0), "->")) else None) if pairp(r0) else None)
    ret = (head(tail(r0)) if al_truthy(has_ret) else None)
    r1 = (tail(tail(r0)) if al_truthy(has_ret) else r0)
    has_eff = (xat21_eff_clause_p(head(r1)) if pairp(r1) else None)
    eff = (head(r1) if al_truthy(has_eff) else None)
    cs = (tail(r1) if al_truthy(has_eff) else r1)
    return [head(it), nth(1, it), ret, eff, xat21_contracts(cs, None), None]

# Method record of a trait default method `(def m params ...)`.
def xat21_parse_default(it):
    sd = xat21_split_def(it)
    return [al_at(sd, 0), al_at(sd, 1), al_at(sd, 2), al_at(sd, 3), xat21_contracts(al_at(sd, 4), None), True]

# Walk trait items, accumulating `(vec supers methods assocs)`; `in-super` consumes super specs after `:super`.
def xat21_trait_items(its, in_super, sups, ms, asc):
    if (not pairp(its)):
        return [reverse(sups), reverse(ms), reverse(asc)]
    else:
        it = head(its)
        if al_truthy(xat21_is(it, ":super")):
            return xat21_trait_items(tail(its), True, sups, ms, asc)
        elif (pairp(it) and al_truthy(xat21_is(head(it), ":type")) and pairp(tail(it))):
            return xat21_trait_items(tail(its), None, sups, ms, cons(xat21_lc(head(tail(it))), asc))
        elif (pairp(it) and al_truthy(xat21_def_head_p(head(it)))):
            return xat21_trait_items(tail(its), None, sups, cons(xat21_parse_default(it), ms), asc)
        elif (al_truthy(in_super) and
            pairp(it) and
            al_truthy(xat21_name_p(head(it))) and
            pairp(tail(it)) and
            al_truthy(xat21_name_p(head(tail(it))))):
            return xat21_trait_items(tail(its), True, cons(xat21_lc(head(it)), sups), ms, asc)
        elif (pairp(it) and
            al_truthy(xat21_name_p(head(it))) and
            pairp(tail(it)) and
            al_truthy(xat21_plist_p(head(tail(it))))):
            return xat21_trait_items(tail(its), None, sups, cons(xat21_parse_sig(it), ms), asc)
        else:
            return xat21_trait_items(tail(its), None, sups, ms, asc)

# Trait record `(vec name tvar-lc effect-params supers methods assocs form)` of `(trait (Name a !e ...) ...)`.
def xat21_parse_trait(f):
    hdr = nth(1, f)
    r = xat21_trait_items(tail(tail(f)), None, None, None, None)
    return [
        head(hdr),
        xat21_lc(head(tail(hdr))),
        xat21_effs_of(tail(tail(hdr)), None),
        al_at(r, 0),
        al_at(r, 1),
        al_at(r, 2),
        f
    ]

# Lowercased effect symbols of a header tail.
def xat21_effs_of(xs, acc):
    if (not pairp(xs)):
        return reverse(acc)
    elif al_truthy(xat21_eff_sym_p(head(xs))):
        return xat21_effs_of(tail(xs), cons(xat21_lc(head(xs)), acc))
    else:
        return xat21_effs_of(tail(xs), acc)

# Impl items: `(cons assoc-map method-defs)`.
def xat21_impl_items(its, am, ds):
    if (not pairp(its)):
        return cons(am, reverse(ds))
    elif (pairp(head(its)) and
        al_truthy(xat21_is(head(head(its)), ":type")) and
        (xat21_plen(head(its)) >= 3)):
        return xat21_impl_items(tail(its), map_put(am, xat21_lc(nth(1, head(its))), nth(2, head(its))), ds)
    elif (pairp(head(its)) and al_truthy(xat21_def_head_p(head(head(its))))):
        return xat21_impl_items(tail(its), am, cons(head(its), ds))
    else:
        return xat21_impl_items(tail(its), am, ds)

# True when an impl method definition declares a non-pure effect clause.
def xat21_defs_impure_p(ds) -> bool:
    if (ds is None):
        return None
    elif (not al_truthy(xat21_pure_clause_p(al_at(xat21_split_def(head(ds)), 3)))):
        return True
    else:
        return xat21_defs_impure_p(tail(ds))

# Impl record `(vec trait-lc type type-key effect-args assoc-map defs pimpl-p form impure-p)`, or nil when the
# form names no known trait. A parameterized impl `(impl (a :where ...) (T (Bx a)) ...)` is flagged pimpl.
def xat21_parse_impl(f, traits):
    h1 = nth(1, f)
    conc = (
        (al_bool((xat21_lc(head(h1)) in traits)) if al_truthy(xat21_name_p(head(h1))) else None)
        if pairp(h1)
        else None
    )
    hdr = (h1 if al_truthy(conc) else nth(2, f))
    its = (tail(tail(f)) if al_truthy(conc) else tail(tail(tail(f))))
    if (not (pairp(hdr) and
        al_truthy(xat21_name_p(head(hdr))) and
        (xat21_lc(head(hdr)) in traits) and
        pairp(tail(hdr)))):
        return None
    else:
        ia = xat21_impl_items(its, {}, None)
        effs = tail(tail(hdr))
        return [
            xat21_lc(head(hdr)),
            head(tail(hdr)),
            xat21_lc(head(tail(hdr))),
            effs,
            head(ia),
            tail(ia),
            al_bool((not al_truthy(conc))),
            f,
            (True if (not al_truthy(xat21_pure_clause_p(effs))) else xat21_defs_impure_p(tail(ia)))
        ]

# Name and type parameters of a declaration header `Name` or `(Name a ...)`.
def xat21_decl_hdr(h):
    if pairp(h):
        return cons(head(h), xat21_hdr_tvs(tail(h), None))
    else:
        return cons(h, None)

# Field types of struct fields (`(f T)` or a bare `f`, typed `any`).
def xat21_field_tys(fs, acc):
    if (not pairp(fs)):
        return reverse(acc)
    elif (pairp(head(fs)) and pairp(tail(head(fs)))):
        return xat21_field_tys(tail(fs), cons(head(tail(head(fs))), acc))
    elif al_truthy(xat21_name_p(head(fs))):
        return xat21_field_tys(tail(fs), cons(sym("any"), acc))
    else:
        return xat21_field_tys(tail(fs), acc)

# Variant table of a `data` declaration: ctor-lc -> field types.
def xat21_variants(vs, acc):
    if (not pairp(vs)):
        return acc
    elif al_truthy(xat21_name_p(head(vs))):
        return xat21_variants(tail(vs), map_put(acc, xat21_lc(head(vs)), None))
    elif (pairp(head(vs)) and al_truthy(xat21_name_p(head(head(vs))))):
        return xat21_variants(tail(vs), map_put(acc, xat21_lc(head(head(vs))), xat21_field_tys(tail(head(vs)), None)))
    else:
        return xat21_variants(tail(vs), acc)

# Candidate maker names of a struct: `make-S`, plus `<q>/make-<s>` and `<q>__make-<s>` at every qualifier split,
# covering both module flatteners (`m/S` in alien-lean, `m__S` in alien-verify). A user def of the same name wins in
# `xat21-tyof-call`, so a candidate never overrides a declared return type.
def xat21_maker_names(nlc: str, i: int, acc):
    if (i >= al_len(nlc)):
        return acc
    elif al_num_eq(al_at(nlc, i), 47):
        return xat21_maker_names(nlc, al_wrap((i + 1)), cons((al_sub(nlc, 0, al_wrap((i + 1))) + "make-" + al_sub(nlc, al_wrap((i + 1)), al_len(nlc))), acc))
    elif (al_truthy(string_eq_at(nlc, i, "__")) and (i > 0) and (al_wrap((i + 2)) < al_len(nlc))):
        return xat21_maker_names(nlc, al_wrap((i + 1)), cons((al_sub(nlc, 0, al_wrap((i + 2))) + "make-" + al_sub(nlc, al_wrap((i + 2)), al_len(nlc))), acc))
    else:
        return xat21_maker_names(nlc, al_wrap((i + 1)), acc)

# Register maker candidates.
def xat21_add_makers(ns, nlc, acc):
    if (ns is None):
        return acc
    else:
        return xat21_add_makers(tail(ns), nlc, map_put(acc, head(ns), nlc))

# Index of the last `/` in a string, or -1.
def xat21_last_slash(s: str, i: int, last: int) -> int:
    if (i >= al_len(s)):
        return last
    elif al_num_eq(al_at(s, i), 47):
        return xat21_last_slash(s, al_wrap((i + 1)), i)
    else:
        return xat21_last_slash(s, al_wrap((i + 1)), last)

# Fresh empty declaration table:
# 0 traits, 1 impls (list), 2 structs, 3 datas, 4 aliases, 5 defs, 6 makers, 7 ctors, 8 method->trait,
# 9 nominal aliases (Wave-T21 newtypes over a scalar, kept as their own type keys).
def xat21_empty_st():
    return [{}, None, {}, {}, {}, {}, {}, {}, {}, {}]

# Register one trait and its method names.
def xat21_add_trait(st, f):
    tr = xat21_parse_trait(f)
    tlc = xat21_lc(al_at(tr, 0))
    return map_put(map_put(st, 0, map_put(al_at(st, 0), tlc, tr)), 8, xat21_add_mnames(al_at(tr, 4), tlc, al_at(st, 8)))

# Map each method name of a trait to the trait.
def xat21_add_mnames(ms, tlc, acc):
    if (ms is None):
        return acc
    else:
        return xat21_add_mnames(tail(ms), tlc, map_put(acc, xat21_lc(al_at(head(ms), 0)), tlc))

# Register one struct, data or alias declaration.
def xat21_add_type(st, f):
    hd = xat21_decl_hdr(nth(1, f))
    nlc = xat21_lc(head(hd))
    if (al_truthy(xat21_is(head(f), "struct")) or al_truthy(xat21_is(head(f), "defstruct"))):
        return map_put(map_put(st, 2, map_put(al_at(st, 2), nlc, [head(hd), tail(hd), xat21_field_tys(tail(tail(f)), None)])), 6, xat21_add_makers(xat21_maker_names(nlc, 0, [("make-" + nlc)]), nlc, al_at(st, 6)))
    elif al_truthy(xat21_is(head(f), "data")):
        vm = xat21_variants(tail(tail(f)), {})
        return map_put(map_put(st, 3, map_put(al_at(st, 3), nlc, [head(hd), tail(hd), vm])), 7, xat21_add_ctors(map_keys(vm), nlc, al_at(st, 7)))
    else:
        return map_put(st, 4, map_put(al_at(st, 4), nlc, [head(hd), tail(hd), nth(2, f)]))

# Map every constructor of a data type to the type.
def xat21_add_ctors(ks, nlc, acc):
    if (ks is None):
        return acc
    else:
        return xat21_add_ctors(tail(ks), nlc, map_put(acc, head(ks), nlc))

# Register one top-level def: `(vec name tvars params ret)`.
def xat21_add_def(st, f):
    sd = xat21_split_def(f)
    tvs = (xat21_hdr_tvs(tail(nth(1, f)), None) if pairp(nth(1, f)) else None)
    if al_truthy(xat21_name_p(al_at(sd, 0))):
        return map_put(st, 5, map_put(al_at(st, 5), xat21_lc(al_at(sd, 0)), [al_at(sd, 0), tvs, al_at(sd, 1), al_at(sd, 2)]))
    else:
        return st

# First pass: traits and types (impls need the trait table).
def xat21_collect_a(forms, st):
    if (forms is None):
        return st
    else:
        f = head(forms)
        return xat21_collect_a(tail(forms), (st if (not (pairp(f) and al_truthy(xat21_plist_p(f)) and pairp(tail(f)))) else (xat21_add_trait(st, f) if (al_truthy(xat21_is(head(f), "trait")) and
            pairp(nth(1, f)) and
            al_truthy(xat21_name_p(head(nth(1, f))))) else (xat21_add_type(st, f) if (al_truthy(xat21_is(head(f), "struct")) or
            al_truthy(xat21_is(head(f), "defstruct")) or
            al_truthy(xat21_is(head(f), "data")) or
            (al_truthy(xat21_is(head(f), "type")) and al_num_eq(xat21_plen(f), 3))) else (xat21_add_def(st, f) if al_truthy(xat21_def_head_p(head(f))) else st)))))

# Second pass: impls.
def xat21_collect_b(forms, st):
    if (forms is None):
        return map_put(st, 1, reverse(al_at(st, 1)))
    else:
        f = head(forms)
        ir = (xat21_parse_impl(f, al_at(st, 0)) if al_truthy(xat21_form_p(f, "impl")) else None)
        return xat21_collect_b(tail(forms), (st if (ir is None) else map_put(st, 1, cons(ir, al_at(st, 1)))))

# Declaration table of a flattened program.
def xat21_collect(forms):
    return xat21_collect_nt(forms, {})

# Declaration table of a flattened program whose 0-arity aliases named in `nts` are nominal newtypes: they keep
# their own type key (never expanded to the base) and count as ground, so dispatch matches the compiler's.
def xat21_collect_nt(forms, nts):
    return xat21_collect_b(forms, xat21_collect_a(forms, map_put(xat21_empty_st(), 9, nts)))

# Base of an inline-refined spelling: `(T pred)` and `(T b pred ...)` read as `T`; anything else unchanged.
def xat21_unrefine(ty):
    if (not (pairp(ty) and
        al_truthy(xat21_plist_p(ty)) and
        al_truthy(xat21_name_p(head(ty))) and
        pairp(tail(ty)))):
        return ty
    elif (al_num_eq(xat21_plen(ty), 2) and
        pairp(head(tail(ty))) and
        al_truthy(xat21_name_p(head(head(tail(ty))))) and
        (not al_truthy(xat21_type_head_p(head(head(tail(ty))))))):
        return head(ty)
    elif ((xat21_plen(ty) >= 3) and al_truthy(xat21_name_p(head(tail(ty)))) and pairp(nth(2, ty))):
        return head(ty)
    else:
        return ty

# Container and type-constructor heads, which never start a refinement.
def xat21_type_head_p(h) -> bool:
    s = xat21_lc(h)
    return (
        al_equal(s, "list") or
        (
            al_equal(s, "vec") or
            (
                al_equal(s, "map") or
                (
                    al_equal(s, "pvec") or
                    (
                        al_equal(s, "set") or
                        (
                            al_equal(s, "?") or
                            (
                                al_equal(s, "or") or
                                (
                                    al_equal(s, "fn") or
                                    (
                                        al_equal(s, "dyn") or
                                        (
                                            al_equal(s, "record") or
                                            (
                                                al_equal(s, "tuple") or
                                                (
                                                    al_equal(s, "values") or
                                                    (
                                                        al_equal(s, "pair") or
                                                        (
                                                            al_equal(s, "i64-vec") or
                                                            (al_equal(s, "f64-vec") or (al_equal(s, "u8-vec") or al_equal(s, "and")))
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

# Normalize a type: expand 0-arity aliases (refined aliases to their base), recursively, with bounded fuel.
def xat21_norm_ty(ty, st, fuel: int):
    if (fuel <= 0):
        return ty
    elif al_truthy(xat21_name_p(ty)):
        a = al_map_get_or(al_at(st, 4), xat21_lc(ty), None)
        if ((not (a is None)) and (al_at(a, 1) is None) and (not (xat21_lc(ty) in al_at(st, 9)))):
            return xat21_norm_ty(xat21_unrefine(al_at(a, 2)), st, al_wrap((fuel - 1)))
        else:
            return ty
    elif (pairp(ty) and
        al_truthy(xat21_plist_p(ty)) and
        al_truthy(xat21_name_p(head(ty))) and
        (xat21_lc(head(ty)) in al_at(st, 4)) and
        (not (al_at((al_at(st, 4)).get(xat21_lc(head(ty))), 1) is None))):
        a = (al_at(st, 4)).get(xat21_lc(head(ty)))
        return xat21_norm_ty(xat21_subst_ty(xat21_unrefine(al_at(a, 2)), xat21_zip_sm(al_at(a, 1), tail(ty), {})), st, al_wrap((fuel - 1)))
    elif (pairp(ty) and al_truthy(xat21_plist_p(ty)) and (not al_truthy(xat21_is(head(ty), "dyn")))):
        return xat21_norm_list(ty, st, al_wrap((fuel - 1)), None)
    else:
        return ty

# Normalize every element of a type list.
def xat21_norm_list(xs, st, fuel: int, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xat21_norm_list(tail(xs), st, fuel, cons(xat21_norm_ty(head(xs), st, fuel), acc))

# Canonical key of a type after alias normalization.
def xat21_ty_key(ty, st) -> str:
    return xat21_lc(xat21_norm_ty(ty, st, 16))

# First symbol of a type that is a type variable in `tvs` (a map of lowercased names), or nil.
def xat21_ty_tvar(ty, tvs):
    if al_truthy(xat21_name_p(ty)):
        if (xat21_lc(ty) in tvs):
            return xat21_lc(ty)
        else:
            return None
    elif pairp(ty):
        a = xat21_ty_tvar(head(ty), tvs)
        if (a is None):
            return xat21_ty_tvar(tail(ty), tvs)
        else:
            return a
    else:
        return None

# Map of a list of lowercased names.
def xat21_set_of(xs, acc):
    if (xs is None):
        return acc
    else:
        return xat21_set_of(tail(xs), map_put(acc, head(xs), True))

# Substitute type variables (lowercased keys of `sm`) in a type.
def xat21_subst_ty(ty, sm):
    if al_truthy(xat21_name_p(ty)):
        return al_map_get_or(sm, xat21_lc(ty), ty)
    elif pairp(ty):
        return cons(xat21_subst_ty(head(ty), sm), xat21_subst_ty(tail(ty), sm))
    else:
        return ty

# Zip type parameters with arguments into a substitution map.
def xat21_zip_sm(ps, as_, acc):
    if ((ps is None) or (not pairp(as_))):
        return acc
    else:
        return xat21_zip_sm(tail(ps), tail(as_), map_put(acc, head(ps), head(as_)))

# D5 scan: the first of "dyn", "fn" or "any" a packed type mentions through its fields, elements, aliases and
# nested declarations (bounded), or nil.
def xat21_ty_bad(ty, st, seen, fuel: int):
    if (fuel <= 0):
        return "any"
    elif (ty is None):
        return None
    elif al_truthy(xat21_name_p(ty)):
        return xat21_name_bad(xat21_lc(ty), None, st, seen, fuel)
    elif (not pairp(ty)):
        return None
    elif al_truthy(xat21_is(head(ty), "dyn")):
        return "dyn"
    elif al_truthy(xat21_is(head(ty), "fn")):
        return "fn"
    elif (al_truthy(xat21_name_p(head(ty))) and
        ((xat21_lc(head(ty)) in al_at(st, 2)) or
            (xat21_lc(head(ty)) in al_at(st, 3)) or
            (xat21_lc(head(ty)) in al_at(st, 4)))):
        a = xat21_list_bad(tail(ty), st, seen, fuel)
        if (a is None):
            return xat21_name_bad(xat21_lc(head(ty)), tail(ty), st, seen, fuel)
        else:
            return a
    else:
        return xat21_list_bad(ty, st, seen, fuel)

# D5 scan of a list of types.
def xat21_list_bad(xs, st, seen, fuel: int):
    if (not pairp(xs)):
        return None
    else:
        a = xat21_ty_bad(head(xs), st, seen, al_wrap((fuel - 1)))
        if (a is None):
            return xat21_list_bad(tail(xs), st, seen, fuel)
        else:
            return a

# D5 scan of a declared name applied to `args`: struct fields, data variant fields and alias targets.
def xat21_name_bad(nlc: str, args, st, seen, fuel: int):
    if al_equal(nlc, "any"):
        return "any"
    elif al_equal(nlc, "fn"):
        return "fn"
    elif (nlc in seen):
        return None
    elif (nlc in al_at(st, 2)):
        s = (al_at(st, 2)).get(nlc)
        return xat21_list_bad(xat21_subst_ty(al_at(s, 2), xat21_zip_sm(al_at(s, 1), args, {})), st, map_put(seen, nlc, True), al_wrap((fuel - 1)))
    elif (nlc in al_at(st, 3)):
        d = (al_at(st, 3)).get(nlc)
        return xat21_vars_bad(map_keys(al_at(d, 2)), al_at(d, 2), xat21_zip_sm(al_at(d, 1), args, {}), st, map_put(seen, nlc, True), al_wrap((fuel - 1)))
    elif (nlc in al_at(st, 4)):
        a = (al_at(st, 4)).get(nlc)
        return xat21_ty_bad(xat21_subst_ty(xat21_unrefine(al_at(a, 2)), xat21_zip_sm(al_at(a, 1), args, {})), st, map_put(seen, nlc, True), al_wrap((fuel - 1)))
    else:
        return None

# D5 scan of data variants.
def xat21_vars_bad(ks, vm, sm, st, seen, fuel: int):
    if (ks is None):
        return None
    else:
        a = xat21_list_bad(xat21_subst_ty(vm.get(head(ks)), sm), st, seen, fuel)
        if (a is None):
            return xat21_vars_bad(tail(ks), vm, sm, st, seen, fuel)
        else:
            return a

# Supertrait closure of a trait in depth-first pre-order with first-visit de-duplication (Wave-T18 B8).
def xat21_closure(stk, st, acc):
    if (stk is None):
        return reverse(acc)
    elif al_truthy(xat21_smem_p(head(stk), acc)):
        return xat21_closure(tail(stk), st, acc)
    else:
        tr = al_map_get_or(al_at(st, 0), head(stk), None)
        return xat21_closure(xat21_app((None if (tr is None) else al_at(tr, 3)), tail(stk)), st, cons(head(stk), acc))

# Associated-type names of a trait closure, in walk order.
def xat21_closure_assocs(tls, st, acc):
    if (tls is None):
        return reverse(acc)
    else:
        tr = al_map_get_or(al_at(st, 0), head(tls), None)
        return xat21_closure_assocs(tail(tls), st, (acc if (tr is None) else xat21_app(reverse(al_at(tr, 5)), acc)))

# Parse a dyn spec `T` or `(T E ... (= (A) Ty) ...)` into `(vec trait-lc effects assoc-map)`.
def xat21_spec(spec):
    if pairp(spec):
        return [xat21_lc(head(spec)), xat21_spec_effs(tail(spec), None), xat21_spec_assocs(tail(spec), {})]
    else:
        return [xat21_lc(spec), None, {}]

# Effect arguments of a dyn spec tail, one per effect parameter and kept raw: every tail element that is not an
# associated-type binding `(= (A) T)`, so a nested effect list such as `((!fs))` is never dropped.
def xat21_spec_effs(xs, acc):
    if (not pairp(xs)):
        return reverse(acc)
    elif (pairp(head(xs)) and al_truthy(xat21_is(head(head(xs)), "="))):
        return xat21_spec_effs(tail(xs), acc)
    else:
        return xat21_spec_effs(tail(xs), cons(head(xs), acc))

# Concrete effect names the variance filter understands (`!pure` included).
def xat21_known_effect_p(s: str) -> bool:
    return (
        al_equal(s, "!pure") or
        (
            al_equal(s, "!io") or
            (
                al_equal(s, "!fs") or
                (
                    al_equal(s, "!fs-ro") or
                    (
                        al_equal(s, "!fs-rw") or
                        (
                            al_equal(s, "!net") or
                            (
                                al_equal(s, "!exec") or
                                (
                                    al_equal(s, "!actors") or
                                    (al_equal(s, "!jit") or (al_equal(s, "!try") or (al_equal(s, "!dyn") or al_equal(s, "!ffi"))))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# True when an effect argument is provably `!pure`: absent, or (nested lists of) `!pure` only. An effect variable,
# an unknown name or any other shape is not provably pure, so the variance filter then excludes nothing.
def xat21_provably_pure_p(x) -> bool:
    if (x is None):
        return True
    elif al_truthy(xat21_name_p(x)):
        return al_equal(xat21_lc(x), "!pure")
    elif stringp(x):
        return al_equal(x, "!pure")
    elif pairp(x):
        return (xat21_provably_pure_p(tail(x)) if al_truthy(xat21_provably_pure_p(head(x))) else None)
    else:
        return None

# True when an impl effect argument names a concrete non-pure effect (anywhere in a nested list).
def xat21_concrete_effect_p(x) -> bool:
    if (x is None):
        return None
    elif al_truthy(xat21_name_p(x)):
        return (
            al_bool((not al_equal(xat21_lc(x), "!pure")))
            if al_truthy(xat21_known_effect_p(xat21_lc(x)))
            else None
        )
    elif pairp(x):
        return al_or(xat21_concrete_effect_p(head(x)), lambda: xat21_concrete_effect_p(tail(x)))
    else:
        return None

# Associated-type bindings `(= (A) Ty)` of a dyn spec tail.
def xat21_spec_assocs(xs, acc):
    if (not pairp(xs)):
        return acc
    elif (pairp(head(xs)) and
        al_truthy(xat21_is(head(head(xs)), "=")) and
        al_num_eq(xat21_plen(head(xs)), 3)):
        a = nth(1, head(xs))
        return xat21_spec_assocs(tail(xs), map_put(acc, xat21_lc((head(a) if pairp(a) else a)), nth(2, head(xs))))
    else:
        return xat21_spec_assocs(tail(xs), acc)

# Canonical associated-type key of a binding map over a trait's closure assocs (declaration order).
def xat21_akey(names, am, st, acc: str) -> str:
    if (names is None):
        return acc
    else:
        return xat21_akey(tail(names), am, st, (
            (acc + ";" + head(names) + "=" + xat21_ty_key(am.get(head(names)), st))
            if (head(names) in am)
            else acc
        ))

# Group key `trait|assocs` of a parsed spec.
def xat21_gkey(sp, st) -> str:
    return (al_at(sp, 0) + "|" + xat21_akey(xat21_closure_assocs(xat21_closure([al_at(sp, 0)], st, None), st, None), al_at(sp, 2), st, ""))

# Bind one name to a type (nil = unknown) in a scope map.
def xat21_env_bind(env, nm, ty):
    if al_truthy(xat21_name_p(nm)):
        return map_put(env, xat21_lc(nm), [ty])
    else:
        return env

# Type stored for a declared parameter or binder type: a `(vec 'tp a)` marker for a type variable in scope.
def xat21_decl_ty(ty, tvs):
    if (ty is None):
        return None
    elif (al_truthy(xat21_name_p(ty)) and (xat21_lc(ty) in tvs)):
        return [sym("tp"), xat21_lc(ty)]
    else:
        return xat21_unrefine(ty)

# Scope of a parameter list.
def xat21_param_env(ps, env, tvs):
    if (not pairp(ps)):
        return env
    else:
        p = xat21_param(head(ps))
        return xat21_param_env(tail(ps), xat21_env_bind(env, head(p), xat21_decl_ty(tail(p), tvs)), tvs)

# Forget every variable a `match` pattern binds, typing `(: v T)` binders with `T` and skipping constructor heads.
def xat21_pat_env(pat, env, tvs, st):
    if (pairp(pat) and
        al_truthy(xat21_is(head(pat), ":")) and
        al_num_eq(xat21_plen(pat), 3) and
        al_truthy(xat21_name_p(nth(1, pat)))):
        return xat21_env_bind(env, nth(1, pat), xat21_decl_ty(nth(2, pat), tvs))
    elif (pairp(pat) and al_truthy(xat21_is(head(pat), "quote"))):
        return env
    elif (pairp(pat) and al_truthy(xat21_name_p(head(pat)))):
        return xat21_pat_list_env(tail(pat), env, tvs, st)
    elif pairp(pat):
        return xat21_pat_env(tail(pat), xat21_pat_env(head(pat), env, tvs, st), tvs, st)
    elif (al_truthy(xat21_name_p(pat)) and
        (not al_equal(xat21_lc(pat), "_")) and
        (not (xat21_lc(pat) in al_at(st, 7)))):
        return xat21_env_bind(env, pat, None)
    else:
        return env

# Bind variables across sub-patterns of a compound `match` pattern.
def xat21_pat_list_env(ps, env, tvs, st):
    if (not pairp(ps)):
        return env
    else:
        return xat21_pat_list_env(tail(ps), xat21_pat_env(head(ps), env, tvs, st), tvs, st)

# Bind every name of an `mv-let` / `bind` binder list (with optional `(: v T)` or `(v T)` annotations).
def xat21_vars_env(vs, env, tvs):
    if (not pairp(vs)):
        return env
    elif (pairp(head(vs)) and
        al_truthy(xat21_is(head(head(vs)), ":")) and
        al_num_eq(xat21_plen(head(vs)), 3) and
        al_truthy(xat21_name_p(nth(1, head(vs))))):
        return xat21_vars_env(tail(vs), xat21_env_bind(env, nth(1, head(vs)), xat21_decl_ty(nth(2, head(vs)), tvs)), tvs)
    elif (pairp(head(vs)) and al_truthy(xat21_name_p(head(head(vs)))) and pairp(tail(head(vs)))):
        return xat21_vars_env(tail(vs), xat21_env_bind(env, head(head(vs)), xat21_decl_ty(head(tail(head(vs))), tvs)), tvs)
    elif al_truthy(xat21_name_p(head(vs))):
        return xat21_vars_env(tail(vs), xat21_env_bind(env, head(vs), None), tvs)
    else:
        return xat21_vars_env(tail(vs), env, tvs)

# Element type of a `(list T)`, `(vec T)` or `(pvec T)` type, or nil.
def xat21_elem_ty(ty):
    if (pairp(ty) and
        al_num_eq(xat21_plen(ty), 2) and
        (al_truthy(xat21_is(head(ty), "list")) or
            al_truthy(xat21_is(head(ty), "vec")) or
            al_truthy(xat21_is(head(ty), "pvec")))):
        return head(tail(ty))
    else:
        return None

# Infer type parameters of a generic constructor from argument types: `(S T1 ...)`, or a `(vec 'tp a)` marker
# naming the first parameter left unresolved.
def xat21_gen_app(nm, tps, ftys, args, env, cx):
    sm = xat21_infer_tps(ftys, args, env, cx, {})
    return xat21_gen_app_loop(nm, tps, sm, None)

# Build the instance type or the unresolved marker.
def xat21_gen_app_loop(nm, tps, sm, acc):
    if (tps is None):
        return cons(nm, reverse(acc))
    elif (head(tps) in sm):
        return xat21_gen_app_loop(nm, tail(tps), sm, cons(sm.get(head(tps)), acc))
    else:
        return [sym("tp-unres"), head(tps)]

# Bind a field type that is exactly a type parameter to the argument's concrete type.
def xat21_infer_tps(ftys, args, env, cx, sm):
    if ((not pairp(ftys)) or (not pairp(args))):
        return sm
    else:
        at1 = xat21_tyof(head(args), env, cx)
        return xat21_infer_tps(tail(ftys), tail(args), env, cx, (
            map_put(sm, xat21_lc(head(ftys)), at1)
            if (al_truthy(xat21_name_p(head(ftys))) and
                (not (at1 is None)) and
                (not vecp(at1)) and
                (not (xat21_lc(head(ftys)) in sm)))
            else sm
        ))

# Static type of an expression, nil when unknown, or a `(vec 'tp a)` marker for a type variable.
def xat21_tyof(e, env, cx):
    st = al_at(cx, 0)
    if al_truthy(integerp(e)):
        return sym("i64")
    elif stringp(e):
        return sym("str")
    elif al_eq(e, True):
        return sym("bool")
    elif al_truthy(xat21_name_p(e)):
        b = al_map_get_or(env, xat21_lc(e), None)
        if (not (b is None)):
            return head(b)
        elif (xat21_lc(e) in al_at(st, 7)):
            return xat21_ctor_ty(xat21_lc(e), None, env, cx)
        else:
            return None
    elif (not (pairp(e) and al_truthy(xat21_plist_p(e)) and al_truthy(xat21_name_p(head(e))))):
        return None
    else:
        return xat21_tyof_call(e, env, cx)

# Static type of a call form (see `xat21-tyof`).
def xat21_tyof_call(e, env, cx):
    st = al_at(cx, 0)
    h = xat21_lc(head(e))
    lhs = (None if al_truthy(xat21_special_head_p(head(e))) else al_map_get_or(env, h, None))
    if (not (lhs is None)):
        return None
    elif (al_equal(h, "pack-dyn") and pairp(tail(e))):
        return [sym("dyn"), head(tail(e))]
    elif (h in al_at(st, 5)):
        d = (al_at(st, 5)).get(h)
        if ((al_at(d, 3) is None) or
            (not (xat21_ty_tvar(al_at(d, 3), xat21_set_of(al_at(d, 1), {})) is None))):
            return None
        else:
            return xat21_unrefine(al_at(d, 3))
    elif (h in al_at(st, 6)):
        s = (al_at(st, 2)).get((al_at(st, 6)).get(h))
        if (al_at(s, 1) is None):
            return al_at(s, 0)
        else:
            return xat21_gen_app(al_at(s, 0), al_at(s, 1), al_at(s, 2), tail(e), env, cx)
    elif (h in al_at(st, 7)):
        return xat21_ctor_ty(h, tail(e), env, cx)
    elif (al_equal(h, "car") or al_equal(h, "first")):
        return xat21_elem_ty(xat21_tyof(nth(1, e), env, cx))
    elif al_equal(h, "nth"):
        return xat21_elem_ty(xat21_tyof(nth(2, e), env, cx))
    elif al_equal(h, "cdr"):
        t1 = xat21_tyof(nth(1, e), env, cx)
        if (xat21_elem_ty(t1) is None):
            return None
        else:
            return t1
    elif al_equal(h, "progn"):
        return xat21_tyof(xat21_last(tail(e)), env, cx)
    elif ((al_equal(h, "let") or al_equal(h, "let*")) and pairp(tail(e))):
        return xat21_tyof(xat21_last(tail(tail(e))), head(xat21_binds_env(head(tail(e)), env, cx, al_equal(h, "let*"), None)), cx)
    elif (al_equal(h, "if") and al_num_eq(xat21_plen(e), 4)):
        a = xat21_tyof(nth(2, e), env, cx)
        b = xat21_tyof(nth(3, e), env, cx)
        if ((not (a is None)) and
            (not vecp(a)) and
            (not (b is None)) and
            al_equal(xat21_ty_key(a, st), xat21_ty_key(b, st))):
            return a
        else:
            return None
    else:
        return None

# Last element of a proper list.
def xat21_last(xs):
    if (not pairp(xs)):
        return None
    elif (tail(xs) is None):
        return head(xs)
    else:
        return xat21_last(tail(xs))

# Type of a data constructor application (generic data types infer their parameters).
def xat21_ctor_ty(clc: str, args, env, cx):
    st = al_at(cx, 0)
    d = (al_at(st, 3)).get((al_at(st, 7)).get(clc))
    if (al_at(d, 1) is None):
        return al_at(d, 0)
    else:
        return xat21_gen_app(al_at(d, 0), al_at(d, 1), (al_at(d, 2)).get(clc), args, env, cx)

# Extend a scope with `let` bindings; `seq` threads earlier binders into later initializers (`let*`).
# Returns `(cons env' inner-env-for-inits)` where the second is unused by callers that walk separately.
def xat21_binds_env(bs, env, cx, seq, acc):
    if (not pairp(bs)):
        return cons(xat21_bind_all(reverse(acc), env), None)
    else:
        b = head(bs)
        nm = (head(head(b)) if (pairp(b) and pairp(head(b))) else (head(b) if pairp(b) else b))
        dty = (head(tail(head(b))) if (pairp(b) and pairp(head(b)) and pairp(tail(head(b)))) else None)
        src_env = (xat21_bind_all(reverse(acc), env) if al_truthy(seq) else env)
        ty = (
            (xat21_tyof(nth(1, b), src_env, cx) if (pairp(b) and pairp(tail(b))) else None)
            if (dty is None)
            else xat21_decl_ty(dty, al_at(cx, 2))
        )
        return xat21_binds_env(tail(bs), env, cx, seq, cons(cons(nm, ty), acc))

# Apply `(name . type)` pairs to a scope in order.
def xat21_bind_all(ps, env):
    if (ps is None):
        return env
    else:
        return xat21_bind_all(tail(ps), xat21_env_bind(env, head(head(ps)), tail(head(ps))))

# Walk a list of expressions under one scope.
def xat21_walk_list(es, env, cx, acc, out):
    if (es is None):
        return cons(reverse(out), acc)
    elif (not pairp(es)):
        return cons(xat21_app(reverse(out), es), acc)
    else:
        r = xat21_walk(head(es), env, cx, acc)
        return xat21_walk_list(tail(es), env, cx, tail(r), cons(head(r), out))

# Walk `let` / `let*` / `par-let`: initializers in the outer (or threaded) scope, bodies in the extended one.
def xat21_walk_let(e, env, cx, acc):
    seq = xat21_is(head(e), "let*")
    be = xat21_binds_env(head(tail(e)), env, cx, seq, None)
    ri = xat21_walk_binds(head(tail(e)), env, cx, acc, seq, None)
    rb = xat21_walk_list(tail(tail(e)), head(be), cx, tail(ri), None)
    return cons(cons(head(e), cons(head(ri), head(rb))), tail(rb))

# Walk binding initializers, threading the scope for `let*`.
def xat21_walk_binds(bs, env, cx, acc, seq, out):
    if (not pairp(bs)):
        return cons(reverse(out), acc)
    else:
        b = head(bs)
        if (pairp(b) and pairp(tail(b))):
            r = xat21_walk(nth(1, b), env, cx, acc)
            env2 = (head(xat21_binds_env([b], env, cx, None, None)) if al_truthy(seq) else env)
            return xat21_walk_binds(tail(bs), env2, cx, tail(r), seq, cons(cons(head(b), cons(head(r), tail(tail(b)))), out))
        else:
            return xat21_walk_binds(tail(bs), env, cx, acc, seq, cons(b, out))

# Walk `mv-let` / `bind`: `(head (vars) init body...)`, vars unknown-typed in the body.
def xat21_walk_mv(e, env, cx, acc):
    ri = xat21_walk(nth(2, e), env, cx, acc)
    env2 = xat21_vars_env(nth(1, e), env, al_at(cx, 2))
    rb = xat21_walk_list(tail(tail(tail(e))), env2, cx, tail(ri), None)
    return cons(cons(head(e), cons(nth(1, e), cons(head(ri), head(rb)))), tail(rb))

# Walk `lambda`: typed or untyped parameters shadow the enclosing scope.
def xat21_walk_lambda(e, env, cx, acc):
    penv = xat21_param_env(head(tail(e)), env, al_at(cx, 2))
    rp = xat21_walk_params(head(tail(e)), penv, cx, acc, None)
    rb = xat21_walk_list(tail(tail(e)), penv, cx, tail(rp), None)
    return cons(cons(head(e), cons(head(rp), head(rb))), tail(rb))

# Walk the predicates of `(x T pred ...)` parameter specs (code under the parameter scope: a pack site may hide in
# a parameter refinement), keeping names and types as written.
def xat21_walk_params(ps, env, cx, acc, out):
    if (not pairp(ps)):
        return cons(xat21_app(reverse(out), ps), acc)
    elif (pairp(head(ps)) and al_truthy(xat21_plist_p(head(ps))) and (xat21_plen(head(ps)) >= 3)):
        r = xat21_walk_list(tail(tail(head(ps))), env, cx, acc, None)
        return xat21_walk_params(tail(ps), env, cx, tail(r), cons(cons(head(head(ps)), cons(head(tail(head(ps))), head(r))), out))
    else:
        return xat21_walk_params(tail(ps), env, cx, acc, cons(head(ps), out))

# Walk `match`-family clauses: pattern variables shadow; `(: v T)` binders carry `T`.
def xat21_walk_clauses(cs, env, cx, acc, out):
    if (not pairp(cs)):
        return cons(reverse(out), acc)
    elif (not (pairp(head(cs)) and al_truthy(xat21_plist_p(head(cs))))):
        return xat21_walk_clauses(tail(cs), env, cx, acc, cons(head(cs), out))
    else:
        rb = xat21_walk_list(tail(head(cs)), xat21_pat_env(head(head(cs)), env, al_at(cx, 2), al_at(cx, 0)), cx, acc, None)
        return xat21_walk_clauses(tail(cs), env, cx, tail(rb), cons(cons(head(head(cs)), head(rb)), out))

# Walk `case` clauses: keys are data, bodies are code.
def xat21_walk_case(cs, env, cx, acc, out):
    if (not pairp(cs)):
        return cons(reverse(out), acc)
    elif (not pairp(head(cs))):
        return xat21_walk_case(tail(cs), env, cx, acc, cons(head(cs), out))
    else:
        rb = xat21_walk_list(tail(head(cs)), env, cx, acc, None)
        return xat21_walk_case(tail(cs), env, cx, tail(rb), cons(cons(head(head(cs)), head(rb)), out))

# Add a site or factor record to the accumulator.
def xat21_acc_site(acc, s):
    return [cons(s, al_at(acc, 0)), al_at(acc, 1)]

def xat21_acc_factor(acc, f):
    return [al_at(acc, 0), cons(f, al_at(acc, 1))]

# Walk one expression.
def xat21_walk(e, env, cx, acc):
    if (not (pairp(e) and al_truthy(xat21_plist_p(e)))):
        return cons(e, acc)
    elif (not al_truthy(xat21_name_p(head(e)))):
        return xat21_walk_list(e, env, cx, acc, None)
    elif al_truthy(xat21_special_head_p(head(e))):
        return xat21_walk_form(e, env, cx, acc)
    elif (xat21_lc(head(e)) in env):
        return xat21_walk_list(e, env, cx, acc, None)
    else:
        return xat21_walk_form(e, env, cx, acc)

# Special forms the compiler keeps special even when a local binder takes their name (a parameter named `let` or
# `pack-dyn` does not turn `(let ...)` or `(pack-dyn ...)` into a call), so the walk never lets a binder shadow them.
def xat21_special_head_p(h) -> bool:
    s = xat21_lc(h)
    return (
        al_equal(s, "quote") or
        (
            al_equal(s, "pack-dyn") or
            (
                al_equal(s, "let") or
                (
                    al_equal(s, "let*") or
                    (
                        al_equal(s, "par-let") or
                        (
                            al_equal(s, "mv-let") or
                            (
                                al_equal(s, "bind") or
                                (
                                    al_equal(s, "lambda") or
                                    (
                                        al_equal(s, "match") or
                                        (
                                            al_equal(s, "recv-match") or
                                            (
                                                al_equal(s, "case") or
                                                (
                                                    al_equal(s, "progn") or
                                                    (al_equal(s, "if") or (al_equal(s, "cond") or (al_equal(s, "and") or al_equal(s, "or"))))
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

# Walk a form headed by a symbol that is not a local binder.
def xat21_walk_form(e, env, cx, acc):
    h = xat21_lc(head(e))
    if al_equal(h, "quote"):
        return cons(e, acc)
    elif (al_equal(h, "pack-dyn") and al_num_eq(xat21_plen(e), 3)):
        return xat21_walk_pack(e, env, cx, acc)
    elif ((al_equal(h, "let") or al_equal(h, "let*") or al_equal(h, "par-let")) and
        (xat21_plen(e) >= 2) and
        al_truthy(xat21_plist_p(head(tail(e))))):
        return xat21_walk_let(e, env, cx, acc)
    elif ((al_equal(h, "mv-let") or al_equal(h, "bind")) and (xat21_plen(e) >= 3)):
        return xat21_walk_mv(e, env, cx, acc)
    elif (al_equal(h, "lambda") and (xat21_plen(e) >= 2)):
        return xat21_walk_lambda(e, env, cx, acc)
    elif ((al_equal(h, "match") or al_equal(h, "recv-match")) and (xat21_plen(e) >= 2)):
        rs = xat21_walk(head(tail(e)), env, cx, acc)
        rc = xat21_walk_clauses(tail(tail(e)), env, cx, tail(rs), None)
        return cons(cons(head(e), cons(head(rs), head(rc))), tail(rc))
    elif (al_equal(h, "case") and (xat21_plen(e) >= 2)):
        rs = xat21_walk(head(tail(e)), env, cx, acc)
        rc = xat21_walk_case(tail(tail(e)), env, cx, tail(rs), None)
        return cons(cons(head(e), cons(head(rs), head(rc))), tail(rc))
    elif ((h in al_at(al_at(cx, 0), 8)) and pairp(tail(e))):
        r = xat21_walk_list(tail(e), env, cx, xat21_acc_factor(acc, [al_at(cx, 1), (al_at(al_at(cx, 0), 8)).get(h), xat21_tyof(head(tail(e)), env, cx)]), None)
        return cons(cons(head(e), head(r)), tail(r))
    else:
        r = xat21_walk_list(tail(e), env, cx, acc, None)
        return cons(cons(head(e), head(r)), tail(r))

# Resolve one pack site: its group, kind (`conc` or `tparam`), concrete type key or type variable, or a
# D1/D2/D5 diagnostic, and rewrite it through the table when the group is generated.
def xat21_walk_pack(e, env, cx, acc):
    st = al_at(cx, 0)
    rx = xat21_walk(nth(2, e), env, cx, acc)
    sp = xat21_spec(nth(1, e))
    gk = xat21_gkey(sp, st)
    ty = xat21_tyof(nth(2, e), env, cx)
    site = xat21_site_of(e, sp, gk, ty, cx)
    g = al_map_get_or(al_at(cx, 3), gk, None)
    out = ([head(e), nth(1, e), head(rx)] if ((g is None) or (not (al_at(site, 5) is None))) else ([al_at(g, 2), head(rx)] if al_eq(al_at(site, 2), sym("tparam")) else (
        lambda c:
            ([head(e), nth(1, e), head(rx)] if (c is None) else [c, head(rx)])
    )(al_map_get_or(al_at(g, 1), al_at(site, 3), None))))
    return cons(out, xat21_acc_site(tail(rx), site))

# Site record `(vec group trait kind value ctx error type)`.
def xat21_site_of(e, sp, gk, ty, cx):
    st = al_at(cx, 0)
    txt = ("(pack-dyn " + format_sexp(nth(1, e)) + " ...)")
    ctx = al_at(cx, 1)
    nty = (ty if ((ty is None) or vecp(ty)) else xat21_norm_ty(ty, st, 16))
    tv = (None if ((nty is None) or vecp(nty)) else xat21_ty_tvar(nty, al_at(cx, 2)))
    if (nty is None):
        return [gk, al_at(sp, 0), sym("err"), None, ctx, xat21_msg_d1(txt, ctx), None, txt]
    elif (vecp(nty) and al_eq(al_at(nty, 0), sym("tp")) and (al_at(nty, 1) in al_at(cx, 2))):
        return [gk, al_at(sp, 0), sym("tparam"), al_at(nty, 1), ctx, None, None, txt]
    elif vecp(nty):
        return [gk, al_at(sp, 0), sym("err"), None, ctx, xat21_msg_d2(txt, ctx, al_at(nty, 1)), None, txt]
    elif (not (tv is None)):
        return [gk, al_at(sp, 0), sym("err"), None, ctx, xat21_msg_d2(txt, ctx, tv), None, txt]
    elif (not (xat21_ty_bad_dyn(nty) is None)):
        return [
            gk,
            al_at(sp, 0),
            sym("err"),
            None,
            ctx,
            xat21_msg_d5(al_at(sp, 0), xat21_lc(nty), "dyn"),
            None,
            txt
        ]
    else:
        return [gk, al_at(sp, 0), sym("conc"), xat21_lc(nty), ctx, None, nty, txt]

# True when a type mentions `(dyn ...)` syntactically (packing a dyn value).
def xat21_ty_bad_dyn(ty):
    if (not pairp(ty)):
        return None
    elif al_truthy(xat21_is(head(ty), "dyn")):
        return True
    else:
        return al_or(xat21_ty_bad_dyn(head(ty)), lambda: xat21_ty_bad_dyn(tail(ty)))

# D1: the packed operand's concrete type is not statically determined.
def xat21_msg_d1(txt: str, ctx: str) -> str:
    return ("Unmodelled dyn pack site: cannot determine the concrete type packed at " + txt + " in " + ctx)

# D2: a type parameter is left unresolved (or the instance set has no match).
def xat21_msg_d2(txt: str, ctx: str, a: str) -> str:
    return ("Unmodelled dyn pack site: " + txt + " in " + ctx + " leaves type parameter " + a + " unresolved within the instance budget")

# D3: a reached `(dyn T)` has an empty closed set.
def xat21_msg_d3(tn: str, ctx: str) -> str:
    return ("Unmodelled dyn value: (dyn " + tn + ") has no pack site in the verified program (needed by " + ctx + ")")

# D4: a packed type's method is impure.
def xat21_msg_d4(tn: str, ty: str, m: str) -> str:
    return ("Unmodelled dyn value: (dyn " + tn + ") packs " + ty + ", whose method " + m + " is impure")

# D5: a packed type contains a dyn, fn or any value.
def xat21_msg_d5(tn: str, ty: str, what: str) -> str:
    return ("Unmodelled dyn value: (dyn " + tn + ") packs " + ty + ", which contains a " + what + " value")

# D6: an exported trait in a partial program.
def xat21_msg_d6(tn: str) -> str:
    return ("Unmodelled dyn value: (dyn " + tn + ") is exported and the verified input is not a whole program, so its pack sites are not closed")

# D7: a precompiled unit may pack the trait.
def xat21_msg_d7(tn: str, u: str) -> str:
    return ("Unmodelled dyn value: (dyn " + tn + ") may be packed by precompiled unit " + u)

# D8: recursion through a dispatcher without a measure on every member.
def xat21_msg_d8(f: str, tn: str) -> str:
    return ("Unmodelled dyn recursion: " + f + " reaches itself through (dyn " + tn + ") with no termination measure")

# D9: case-split budget or instance cap exceeded.
def xat21_msg_d9(tn: str, ctx: str, n: int) -> str:
    return ("Unmodelled dyn value: (dyn " + tn + ") in " + ctx + " exceeds the closed-world budget (" + str(n) + " cases)")

# Closed-world budgets: case splits per context (D9) and packed types per trait (instance fixpoint cap).
def xat21_split_cap() -> int:
    return 256

def xat21_inst_cap() -> int:
    return 64

# Module information of the pre-flattening program: `(vec exported-traits module-names imports meta-forms)`,
# exported traits as qualified lowercase `m/t` names.
def xat21_mod_info(forms, ex, mods, imps, metas):
    if (not pairp(forms)):
        return [ex, mods, imps, metas]
    else:
        f = head(forms)
        if (al_truthy(xat21_form_p(f, "module")) and
            pairp(tail(f)) and
            al_truthy(xat21_name_p(head(tail(f))))):
            r = xat21_mod_info(tail(tail(f)), None, None, imps, metas)
            return xat21_mod_info(tail(forms), xat21_app(xat21_mod_exports(xat21_lc(head(tail(f))), tail(tail(f)), xat21_mod_traits(tail(tail(f)), None)), ex), cons(xat21_lc(head(tail(f))), mods), al_at(r, 2), al_at(r, 3))
        elif (al_truthy(xat21_form_p(f, "import")) and
            pairp(tail(f)) and
            al_truthy(xat21_name_p(head(tail(f))))):
            return xat21_mod_info(tail(forms), ex, mods, cons(xat21_lc(head(tail(f))), imps), metas)
        elif (al_truthy(xat21_form_p(f, "__xa_impl_meta")) or al_truthy(xat21_form_p(f, "__xa_impl_meta2"))):
            return xat21_mod_info(tail(forms), ex, mods, imps, cons(f, metas))
        else:
            return xat21_mod_info(tail(forms), ex, mods, imps, metas)

# Lowercased base names of the traits a module body declares.
def xat21_mod_traits(body, acc):
    if (not pairp(body)):
        return acc
    elif (al_truthy(xat21_form_p(head(body), "trait")) and pairp(nth(1, head(body)))):
        return xat21_mod_traits(tail(body), cons(xat21_lc(head(nth(1, head(body)))), acc))
    else:
        return xat21_mod_traits(tail(body), acc)

# Qualified names of the module's traits listed in its `(export ...)` clauses.
def xat21_mod_exports(m: str, body, trs):
    if (not pairp(body)):
        return None
    elif al_truthy(xat21_form_p(head(body), "export")):
        return xat21_app(xat21_exp_hits(m, tail(head(body)), trs, None), xat21_mod_exports(m, tail(body), trs))
    else:
        return xat21_mod_exports(m, tail(body), trs)

# Exported names that are traits of the module.
def xat21_exp_hits(m: str, xs, trs, acc):
    if (not pairp(xs)):
        return acc
    elif (al_truthy(xat21_name_p(head(xs))) and al_truthy(xat21_smem_p(xat21_lc(head(xs)), trs))):
        return xat21_exp_hits(m, tail(xs), trs, cons((m + "/" + xat21_lc(head(xs))), cons((m + "__" + xat21_lc(head(xs))), acc)))
    else:
        return xat21_exp_hits(m, tail(xs), trs, acc)

# True when the flattened program defines `main` or `xa-cli-main` (a whole program).
def xat21_whole_p(forms) -> bool:
    if (forms is None):
        return None
    elif (pairp(head(forms)) and
        al_truthy(xat21_def_head_p(head(head(forms)))) and
        pairp(tail(head(forms))) and
        (al_truthy(xat21_is(nth(1, head(forms)), "main")) or
            al_truthy(xat21_is(nth(1, head(forms)), "xa-cli-main")))):
        return True
    else:
        return xat21_whole_p(tail(forms))

# Base name of a qualified trait name (`m/t` -> `t`).
def xat21_base(s: str) -> str:
    i = xat21_last_slash(s, 0, -1)
    if (i < 0):
        return s
    else:
        return al_sub(s, al_wrap((i + 1)), al_len(s))

# Unit label of an impl metadata record: its first symbol or string, or `unknown`.
def xat21_meta_unit(f) -> str:
    if (pairp(tail(f)) and stringp(head(tail(f)))):
        return head(tail(f))
    elif (pairp(tail(f)) and al_truthy(xat21_name_p(head(tail(f))))):
        return xat21_lc(head(tail(f)))
    else:
        return "unknown"

# D7 (impl records): the first metadata record mentioning the trait's name.
def xat21_meta_hit(tn: str, metas):
    if (metas is None):
        return None
    elif al_truthy((
        lambda ss:
            (
                True
                if (tn in ss)
                else (True if (xat21_base(tn) in ss) else xat21_str_mention_p([head(metas)], xat21_base(tn)))
            )
    )(xat21_syms(head(metas)))):
        return xat21_meta_unit(head(metas))
    else:
        return xat21_meta_hit(tn, tail(metas))

# True when a string literal in a tree mentions a name (impl records may carry names as strings).
def xat21_str_mention_p(stk, nm: str) -> bool:
    if (stk is None):
        return None
    elif pairp(head(stk)):
        return xat21_str_mention_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), nm)
    elif (stringp(head(stk)) and (string_find(string_downcase(head(stk)), nm, 0) >= 0)):
        return True
    else:
        return xat21_str_mention_p(tail(stk), nm)

# First import of a module the input does not define (a precompiled unit), or nil.
def xat21_ext_import(imps, mods):
    if (imps is None):
        return None
    elif al_truthy(xat21_smem_p(head(imps), mods)):
        return xat21_ext_import(tail(imps), mods)
    else:
        return head(imps)

# D6 / D7 for one trait: nil when closed, else the diagnostic.
def xat21_closed_err(tn: str, mi, whole):
    exported = xat21_smem_p(tn, al_at(mi, 0))
    mh = xat21_meta_hit(tn, al_at(mi, 3))
    if (not (mh is None)):
        return xat21_msg_d7(tn, mh)
    elif (al_truthy(exported) and (not al_truthy(whole))):
        return xat21_msg_d6(tn)
    elif (al_truthy(exported) and (not (xat21_ext_import(al_at(mi, 2), al_at(mi, 1)) is None))):
        return xat21_msg_d7(tn, xat21_ext_import(al_at(mi, 2), al_at(mi, 1)))
    else:
        return None

# Occurrences `(vec group trait ctx effects assoc-map)` of every `(dyn spec)` and `(pack-dyn spec ...)` in a tree.
def xat21_occ(stk, ctx: str, st, acc):
    if (stk is None):
        return acc
    elif (not (pairp(head(stk)) and al_truthy(xat21_plist_p(head(stk))))):
        return xat21_occ(tail(stk), ctx, st, acc)
    elif al_truthy(xat21_is(head(head(stk)), "quote")):
        return xat21_occ(tail(stk), ctx, st, acc)
    elif ((al_truthy(xat21_is(head(head(stk)), "dyn")) and al_num_eq(xat21_plen(head(stk)), 2)) or
        (al_truthy(xat21_is(head(head(stk)), "pack-dyn")) and al_num_eq(xat21_plen(head(stk)), 3))):
        sp = xat21_spec(nth(1, head(stk)))
        return xat21_occ(xat21_app(tail(tail(head(stk))), tail(stk)), ctx, st, cons([xat21_gkey(sp, st), al_at(sp, 0), ctx, al_at(sp, 1), al_at(sp, 2)], acc))
    else:
        return xat21_occ(xat21_app(head(stk), tail(stk)), ctx, st, acc)

# True when a parameter list mentions a `dyn` type (a law quantifying over dyn keeps the Wave-T18 message).
def xat21_params_dyn_p(ps) -> bool:
    return al_bool((not (xat21_occ([ps], "", xat21_empty_st(), None) is None)))

# Walk a def-like form `(head name params tail...)`: the tail is walked under the parameter scope.
def xat21_walk_def(f, st, ctx: str, tvs, table, acc):
    cx = [st, ctx, tvs, table]
    penv = xat21_param_env(nth(2, f), {}, tvs)
    rp = xat21_walk_params(nth(2, f), penv, cx, acc, None)
    r = xat21_walk_list(tail(tail(tail(f))), penv, cx, tail(rp), None)
    return cons(cons(head(f), cons(nth(1, f), cons(head(rp), head(r)))), tail(r))

# Walk the defs of an impl body (type variables of a parameterized impl header in scope).
def xat21_walk_impl_items(its, st, ctx: str, tvs, table, acc, out):
    if (not pairp(its)):
        return cons(reverse(out), acc)
    elif (pairp(head(its)) and
        al_truthy(xat21_def_head_p(head(head(its)))) and
        (xat21_plen(head(its)) >= 3)):
        r = xat21_walk_def(head(its), st, ctx, tvs, table, acc)
        return xat21_walk_impl_items(tail(its), st, ctx, tvs, table, tail(r), cons(head(r), out))
    elif (pairp(head(its)) and
        al_truthy(xat21_name_p(head(head(its)))) and
        pairp(tail(head(its))) and
        al_truthy(xat21_plist_p(head(tail(head(its)))))):
        penv = xat21_param_env(head(tail(head(its))), {}, tvs)
        rp = xat21_walk_params(head(tail(head(its))), penv, [st, ctx, tvs, table], acc, None)
        r = xat21_walk_list(tail(tail(head(its))), penv, [st, ctx, tvs, table], tail(rp), None)
        return xat21_walk_impl_items(tail(its), st, ctx, tvs, table, tail(r), cons(cons(head(head(its)), cons(head(rp), head(r))), out))
    else:
        return xat21_walk_impl_items(tail(its), st, ctx, tvs, table, acc, cons(head(its), out))

# Walk one impl form.
def xat21_walk_impl(f, st, table, acc):
    ir = xat21_parse_impl(f, al_at(st, 0))
    conc = (al_bool((not (ir is None))) and al_bool((not al_truthy(al_at(ir, 6)))))
    nhead = (2 if al_truthy(conc) else 3)
    tvs = ({} if ((ir is None) or al_truthy(conc)) else xat21_set_of(xat21_hdr_tvs(nth(1, f), None), {}))
    ctx = ("impl" if (ir is None) else ("impl " + al_at(ir, 0) + " for " + al_at(ir, 2)))
    r = xat21_walk_impl_items(xat21_drop(f, nhead), st, ctx, tvs, table, acc, None)
    return cons(xat21_app(xat21_take(f, nhead, None), head(r)), tail(r))

# First `n` elements of a list.
def xat21_take(xs, n: int, acc):
    if ((n <= 0) or (not pairp(xs))):
        return reverse(acc)
    else:
        return xat21_take(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))

# List without its first `n` elements.
def xat21_drop(xs, n: int):
    if ((n <= 0) or (not pairp(xs))):
        return xs
    else:
        return xat21_drop(tail(xs), al_wrap((n - 1)))

# Walk the default methods of a trait (its type variable in scope).
def xat21_walk_trait(f, st, table, acc):
    hdr = nth(1, f)
    tvs = xat21_set_of([xat21_lc(head(tail(hdr)))], {})
    r = xat21_walk_impl_items(tail(tail(f)), st, ("trait " + xat21_lc(head(hdr))), tvs, table, acc, None)
    return cons(cons(head(f), cons(hdr, head(r))), tail(r))

# Walk one top-level form: `(vec new-form acc skipped-p occurrences)`. Unreached effect-only defs are kept as
# written (Wave-T18 scrubs them later) but their pack sites still join the closed set; a law over a dyn
# parameter is kept so the Wave-T18 message reports it.
def xat21_walk_top(f, st, reach, table, acc):
    if (not (pairp(f) and al_truthy(xat21_plist_p(f)) and al_truthy(xat21_name_p(head(f))))):
        return [f, acc, None, None]
    elif (al_truthy(xat21_def_head_p(head(f))) and (xat21_plen(f) >= 3)):
        nm = (head(nth(1, f)) if pairp(nth(1, f)) else nth(1, f))
        lc = xat21_lc(nm)
        tvs = (xat21_set_of(xat21_hdr_tvs(tail(nth(1, f)), None), {}) if pairp(nth(1, f)) else {})
        r = xat21_walk_def(f, st, ("defun " + lc), tvs, table, acc)
        reached = (al_bool((reach is None)) or al_bool((lc in reach)))
        if al_truthy(reached):
            return [head(r), tail(r), None, xat21_occ([f], ("defun " + lc), st, None)]
        else:
            return [f, [al_at(tail(r), 0), al_at(acc, 1)], True, None]
    elif al_truthy(xat21_is(head(f), "impl")):
        r = xat21_walk_impl(f, st, table, acc)
        ir = xat21_parse_impl(f, al_at(st, 0))
        ctx = ("impl" if (ir is None) else ("impl " + al_at(ir, 0) + " for " + al_at(ir, 2)))
        return [head(r), tail(r), None, xat21_occ([f], ctx, st, None)]
    elif (al_truthy(xat21_is(head(f), "trait")) and pairp(nth(1, f)) and pairp(tail(nth(1, f)))):
        r = xat21_walk_trait(f, st, table, acc)
        return [head(r), tail(r), None, xat21_occ([f], ("trait " + xat21_lc(head(nth(1, f)))), st, None)]
    elif ((al_truthy(xat21_is(head(f), "law")) or
            al_truthy(xat21_is(head(f), "bidi-law")) or
            al_truthy(xat21_is(head(f), "verify-theorem"))) and
        (xat21_plen(f) >= 3)):
        if al_truthy(xat21_params_dyn_p(nth(2, f))):
            return [f, acc, True, None]
        else:
            r = xat21_walk_def(f, st, ("law " + xat21_lc(nth(1, f))), {}, table, acc)
            return [head(r), tail(r), None, xat21_occ([f], ("law " + xat21_lc(nth(1, f))), st, None)]
    elif (al_truthy(xat21_is(head(f), "struct")) or
        al_truthy(xat21_is(head(f), "defstruct")) or
        al_truthy(xat21_is(head(f), "data")) or
        al_truthy(xat21_is(head(f), "type"))):
        ctx = ("type " + xat21_lc((head(nth(1, f)) if pairp(nth(1, f)) else nth(1, f))))
        r = xat21_walk_list(tail(f), {}, [st, ctx, {}, table], acc, None)
        return [cons(head(f), head(r)), tail(r), None, xat21_occ([f], ctx, st, None)]
    else:
        r = xat21_walk(f, {}, [st, "top-level", {}, table], acc)
        return [head(r), tail(r), None, xat21_occ([f], "top-level", st, None)]

# Walk every form: `(vec new-forms acc skipped-flags occurrences)` in source order.
def xat21_walk_all(forms, st, reach, table, acc, out, skips, occs):
    if (forms is None):
        return [reverse(out), acc, reverse(skips), occs]
    else:
        r = xat21_walk_top(head(forms), st, reach, table, acc)
        return xat21_walk_all(tail(forms), st, reach, table, al_at(r, 1), cons(al_at(r, 0), out), cons(al_at(r, 2), skips), xat21_app(reverse(al_at(r, 3)), occs))

# Replace every `(dyn spec)` outside quoted data by its generated ADT name (groups absent from the table stay).
def xat21_rw_dyn(e, st, table):
    if (not pairp(e)):
        return e
    elif (not al_truthy(xat21_plist_p(e))):
        return e
    elif al_truthy(xat21_is(head(e), "quote")):
        return e
    elif (al_truthy(xat21_is(head(e), "dyn")) and al_num_eq(xat21_plen(e), 2)):
        g = al_map_get_or(table, xat21_gkey(xat21_spec(nth(1, e)), st), None)
        if (g is None):
            return e
        else:
            return al_at(g, 0)
    else:
        return xat21_rw_dyn_list(e, st, table, None)

# `xat21-rw-dyn` over a list.
def xat21_rw_dyn_list(xs, st, table, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xat21_rw_dyn_list(tail(xs), st, table, cons(xat21_rw_dyn(head(xs), st, table), acc))

# Groups of reached occurrences: group key -> `(vec trait first-ctx effect-lists assoc-map)`.
def xat21_groups(occs, acc):
    if (occs is None):
        return acc
    else:
        o = head(occs)
        g = al_map_get_or(acc, al_at(o, 0), None)
        return xat21_groups(tail(occs), map_put(acc, al_at(o, 0), (
            [al_at(o, 1), al_at(o, 2), [al_at(o, 3)], al_at(o, 4)]
            if (g is None)
            else [al_at(g, 0), al_at(g, 1), cons(al_at(o, 3), al_at(g, 2)), al_at(g, 3)]
        )))

# Concrete impls of a trait (`pimpl` false), in source order.
def xat21_impls_of(tn: str, irs, acc):
    if (irs is None):
        return reverse(acc)
    elif (al_equal(al_at(head(irs), 0), tn) and (not al_truthy(al_at(head(irs), 6)))):
        return xat21_impls_of(tn, tail(irs), cons(head(irs), acc))
    else:
        return xat21_impls_of(tn, tail(irs), acc)

# True when a trait has a parameterized impl.
def xat21_has_pimpl_p(tn: str, irs) -> bool:
    if (irs is None):
        return None
    elif (al_equal(al_at(head(irs), 0), tn) and al_truthy(al_at(head(irs), 6))):
        return True
    else:
        return xat21_has_pimpl_p(tn, tail(irs))

# One-way match of a parameterized impl type pattern against a concrete type: a substitution map or nil.
def xat21_pat_match(pat, ty, tvs, sm):
    if (sm is None):
        return None
    elif (al_truthy(xat21_name_p(pat)) and (xat21_lc(pat) in tvs)):
        b = al_map_get_or(sm, xat21_lc(pat), None)
        if (b is None):
            return map_put(sm, xat21_lc(pat), ty)
        elif al_equal(xat21_lc(b), xat21_lc(ty)):
            return sm
        else:
            return None
    elif (pairp(pat) and pairp(ty)):
        return xat21_pat_match(tail(pat), tail(ty), tvs, xat21_pat_match(head(pat), head(ty), tvs, sm))
    elif ((pat is None) and (ty is None)):
        return sm
    elif (al_truthy(xat21_name_p(pat)) and
        al_truthy(xat21_name_p(ty)) and
        al_equal(xat21_lc(pat), xat21_lc(ty))):
        return sm
    else:
        return None

# Impl serving trait `tn` at concrete type `ty` (key `ck`): an exact concrete impl, else a matching
# parameterized impl (its instance), else nil.
def xat21_find_impl(tn: str, ck: str, ty, st, irs):
    if (irs is None):
        return None
    elif (not al_equal(al_at(head(irs), 0), tn)):
        return xat21_find_impl(tn, ck, ty, st, tail(irs))
    elif ((not al_truthy(al_at(head(irs), 6))) and al_equal(xat21_ty_key(al_at(head(irs), 1), st), ck)):
        return head(irs)
    elif (al_truthy(al_at(head(irs), 6)) and
        (not (xat21_pat_match(al_at(head(irs), 1), ty, xat21_set_of(xat21_hdr_tvs(nth(1, al_at(head(irs), 7)), None), {}), map_put({}, "", True)) is None))):
        return head(irs)
    else:
        return xat21_find_impl(tn, ck, ty, st, tail(irs))

# Associated-type filter (O-M2): drop an impl only when one of its bindings provably differs from the group's.
def xat21_assoc_ok_p(ks, am, ir, st) -> bool:
    if (ks is None):
        return True
    elif al_truthy(al_at(ir, 6)):
        return True
    elif (not (head(ks) in al_at(ir, 4))):
        return xat21_assoc_ok_p(tail(ks), am, ir, st)
    elif ((not al_equal(xat21_ty_key((al_at(ir, 4)).get(head(ks)), st), xat21_ty_key(am.get(head(ks)), st))) and
        al_truthy(xat21_ground_p(xat21_norm_ty((al_at(ir, 4)).get(head(ks)), st, 16), st)) and
        al_truthy(xat21_ground_p(xat21_norm_ty(am.get(head(ks)), st, 16), st))):
        return None
    else:
        return xat21_assoc_ok_p(tail(ks), am, ir, st)

# True when a normalized type mentions only builtin scalar names, container heads and declared struct / data names,
# so two such types with different keys are provably different (no alias, type variable or unknown name left).
def xat21_ground_p(ty, st) -> bool:
    if (ty is None):
        return True
    elif al_truthy(integerp(ty)):
        return True
    elif al_truthy(xat21_name_p(ty)):
        s = xat21_lc(ty)
        return (
            True
            if al_equal(s, "i64")
            else (
                True
                if al_equal(s, "int")
                else (
                    True
                    if al_equal(s, "str")
                    else (
                        True
                        if al_equal(s, "bool")
                        else (
                            True
                            if al_equal(s, "sym")
                            else (
                                True
                                if al_equal(s, "f64")
                                else (
                                    True
                                    if al_equal(s, "num")
                                    else (
                                        True
                                        if al_equal(s, "any")
                                        else al_or(
                                            xat21_type_head_p(ty),
                                            lambda: (al_bool((s in al_at(st, 2))) or (al_bool((s in al_at(st, 3))) or al_bool((s in al_at(st, 9)))))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    elif pairp(ty):
        return (xat21_ground_p(tail(ty), st) if al_truthy(xat21_ground_p(head(ty), st)) else None)
    else:
        return None

# True when effect parameter `e` of a trait is covariant: it occurs in no method parameter or return type.
def xat21_covariant_p(e: str, tr) -> bool:
    return xat21_cov_loop(e, al_at(tr, 4))

# Covariance scan over method records.
def xat21_cov_loop(e: str, ms) -> bool:
    if (ms is None):
        return True
    elif al_truthy((lambda ss: al_bool((e in ss)))(xat21_syms([al_at(head(ms), 1), al_at(head(ms), 2)]))):
        return None
    else:
        return xat21_cov_loop(e, tail(ms))

# Effect-variance filter (Wave-T18 rule B10), applied only where it is provable: an impl with a concrete non-pure
# effect argument at a covariant parameter can never be packed into a `dyn` type whose argument there is `!pure`.
# Every other combination (effect variables, the `!fs` lattice, nested lists) keeps the impl (a larger closed set).
def xat21_variance_ok_p(ps, ia, oa, tr, ir) -> bool:
    if (ps is None):
        return True
    elif (al_truthy(xat21_covariant_p(head(ps), tr)) and
        (not al_truthy(al_at(ir, 6))) and
        al_truthy(xat21_provably_pure_p((head(oa) if pairp(oa) else None))) and
        al_truthy(xat21_concrete_effect_p((head(ia) if pairp(ia) else None)))):
        return None
    else:
        return xat21_variance_ok_p(tail(ps), (tail(ia) if pairp(ia) else None), (tail(oa) if pairp(oa) else None), tr, ir)

# True when some occurrence of the group admits the impl by variance.
def xat21_any_occ_ok_p(effls, tr, ir) -> bool:
    if (effls is None):
        return None
    elif al_truthy(xat21_variance_ok_p(al_at(tr, 2), al_at(ir, 3), head(effls), tr, ir)):
        return True
    else:
        return xat21_any_occ_ok_p(tail(effls), tr, ir)

# Add a variant `(vec type-key type impl)` unless already present.
def xat21_add_variant(vs, ck, ty, ir):
    if al_truthy(xat21_has_variant_p(vs, ck)):
        return vs
    else:
        return cons([ck, ty, ir], vs)

# True when a variant list holds a type key.
def xat21_has_variant_p(vs, ck: str) -> bool:
    if (vs is None):
        return None
    elif al_equal(al_at(head(vs), 0), ck):
        return True
    else:
        return xat21_has_variant_p(tail(vs), ck)

# Variants of a group from the concrete and type-parameter sites of its trait:
# `(cons t (cons variants tparam-p))` or `(cons nil err)` (site diagnostics D1/D2/D5 first).
def xat21_variants_of(sites, tn, g, st, vs, tp):
    if (sites is None):
        return cons(True, cons(reverse(vs), tp))
    else:
        s = head(sites)
        tr = (al_at(st, 0)).get(tn)
        if (not al_equal(al_at(s, 1), tn)):
            return xat21_variants_of(tail(sites), tn, g, st, vs, tp)
        elif (not (al_at(s, 5) is None)):
            return cons(None, al_at(s, 5))
        elif al_eq(al_at(s, 2), sym("tparam")):
            if al_truthy(xat21_has_pimpl_p(tn, al_at(st, 1))):
                return cons(None, xat21_msg_d2(al_at(s, 7), al_at(s, 4), al_at(s, 3)))
            else:
                return xat21_variants_of(tail(sites), tn, g, st, xat21_add_impls(xat21_impls_of(tn, al_at(st, 1), None), g, tr, st, vs), True)
        else:
            ir = xat21_find_impl(tn, al_at(s, 3), al_at(s, 6), st, al_at(st, 1))
            if (ir is None):
                return cons(None, xat21_msg_d2(al_at(s, 7), al_at(s, 4), al_at(s, 3)))
            elif (al_truthy(xat21_assoc_ok_p(map_keys(al_at(g, 3)), al_at(g, 3), ir, st)) and
                al_truthy(xat21_any_occ_ok_p(al_at(g, 2), tr, ir))):
                return xat21_variants_of(tail(sites), tn, g, st, xat21_add_variant(vs, al_at(s, 3), al_at(s, 6), ir), tp)
            else:
                return xat21_variants_of(tail(sites), tn, g, st, vs, tp)

# Add every concrete impl of the trait that passes the filters (a pack at a type parameter, O-H2).
def xat21_add_impls(irs, g, tr, st, vs):
    if (irs is None):
        return vs
    elif (al_truthy(xat21_assoc_ok_p(map_keys(al_at(g, 3)), al_at(g, 3), head(irs), st)) and
        al_truthy(xat21_any_occ_ok_p(al_at(g, 2), tr, head(irs)))):
        return xat21_add_impls(tail(irs), g, tr, st, xat21_add_variant(vs, xat21_ty_key(al_at(head(irs), 1), st), al_at(head(irs), 1), head(irs)))
    else:
        return xat21_add_impls(tail(irs), g, tr, st, vs)

# Name of the first impure method of an impl (for D4), falling back to the trait's first method.
def xat21_impure_method(ir, tr) -> str:
    d = xat21_first_eff_def(al_at(ir, 5))
    if (not (d is None)):
        return xat21_lc(d)
    elif pairp(al_at(tr, 4)):
        return xat21_lc(al_at(head(al_at(tr, 4)), 0))
    else:
        return "?"

# Name of the first impl def declaring a non-pure effect clause, or nil.
def xat21_first_eff_def(ds):
    if (ds is None):
        return None
    elif (not al_truthy(xat21_pure_clause_p(al_at(xat21_split_def(head(ds)), 3)))):
        return al_at(xat21_split_def(head(ds)), 0)
    else:
        return xat21_first_eff_def(tail(ds))

# D4 / D5 over the variants of one group: nil when every variant is pure and dyn/fn/any-free.
def xat21_variant_err(tn: str, vs, st):
    if (vs is None):
        return None
    elif al_truthy(al_at(al_at(head(vs), 2), 8)):
        return xat21_msg_d4(tn, al_at(head(vs), 0), xat21_impure_method(al_at(head(vs), 2), (al_at(st, 0)).get(tn)))
    elif (not (xat21_ty_bad(al_at(head(vs), 1), st, {}, 24) is None)):
        return xat21_msg_d5(tn, al_at(head(vs), 0), xat21_ty_bad(al_at(head(vs), 1), st, {}, 24))
    else:
        return xat21_variant_err(tn, tail(vs), st)

# Check one group: `(cons t (cons variants tparam-p))` or `(cons nil diagnostic)`, in rule order
# site diagnostics, D6/D7, D3, D9 (instance cap), D4, D5.
def xat21_check_group(g, sites, st, mi, whole):
    tn = al_at(g, 0)
    if (not (tn in al_at(st, 0))):
        return cons(None, xat21_msg_d3(tn, al_at(g, 1)))
    else:
        return xat21_let_ok((vr(xat21_variants_of(reverse(sites), tn, g, st, None, None)))(), (
            lambda vs, ce:
                (cons(None, ce) if (not (ce is None)) else (cons(None, xat21_msg_d3(tn, al_at(g, 1))) if (vs is None) else (cons(None, xat21_msg_d9(tn, al_at(g, 1), xat21_plen(vs))) if (xat21_plen(vs) > xat21_inst_cap()) else (cons(None, xat21_variant_err(tn, vs, st)) if (not (xat21_variant_err(tn, vs, st) is None)) else cons(True, vr)))))
        )(head(vr), xat21_closed_err(tn, mi, whole)))

# Data type name of a group: `__xa_dyn_<trait>` plus `_<assoc-key>` when associated types are bound, each part
# module-qualified and z-encoded (z-encoding never emits `_`, so the separator keeps the name injective).
def xat21_dname(gk: str) -> str:
    return ("__xa_dyn_" + xat21_gpart(gk))

# Encoded group part `<trait>` or `<trait>_<assoc-key>`.
def xat21_gpart(gk: str) -> str:
    i = string_find(gk, "|", 0)
    tn = (gk if (i < 0) else al_sub(gk, 0, i))
    ak = ("" if (i < 0) else al_sub(gk, al_wrap((i + 1)), al_len(gk)))
    if al_num_eq(al_len(ak), 0):
        return xat21_zenc(tn)
    else:
        return (xat21_zenc(tn) + "_" + xat21_zenc(ak))

# Variant constructor of one packed type in a group.
def xat21_cname(gk: str, ck: str) -> str:
    return string_to_symbol(("__xa_dync_" + xat21_gpart(gk) + "__" + xat21_zenc(ck)))

# Receiver wrapper name for one (group, packed type, trait, method).
def xat21_wname(gk: str, ck: str, tn: str, m: str) -> str:
    return string_to_symbol(("__xa_dynw_" + xat21_gpart(gk) + "__" + xat21_zenc(ck) + "__" + xat21_zenc(tn) + "__" + xat21_zenc(m)))

# Constructor table `type-key -> ctor` of a variant list.
def xat21_ctor_map(gk: str, vs, acc):
    if (vs is None):
        return acc
    else:
        return xat21_ctor_map(gk, tail(vs), map_put(acc, al_at(head(vs), 0), xat21_cname(gk, al_at(head(vs), 0))))

# `(data D (ctor (__xa_self C)) ...)`.
def xat21_gen_data(gk: str, vs):
    return cons(sym("data"), cons(string_to_symbol(xat21_dname(gk)), xat21_gen_vars(gk, vs, None)))

# Variant specs of the generated data type.
def xat21_gen_vars(gk: str, vs, acc):
    if (vs is None):
        return reverse(acc)
    else:
        return xat21_gen_vars(gk, tail(vs), cons([xat21_cname(gk, al_at(head(vs), 0)), [sym("__xa_self"), al_at(head(vs), 1)]], acc))

# Substitute associated types in a method type: a bare `A` or `(A tv)` becomes its binding.
def xat21_assoc_subst(ty, am):
    if (al_truthy(xat21_name_p(ty)) and (xat21_lc(ty) in am)):
        return am.get(xat21_lc(ty))
    elif (pairp(ty) and
        al_num_eq(xat21_plen(ty), 2) and
        al_truthy(xat21_name_p(head(ty))) and
        (xat21_lc(head(ty)) in am) and
        al_truthy(xat21_name_p(head(tail(ty))))):
        return am.get(xat21_lc(head(ty)))
    elif pairp(ty):
        return cons(xat21_assoc_subst(head(ty), am), xat21_assoc_subst(tail(ty), am))
    else:
        return ty

# Parameter list with the receiver retyped to `rty` and the rest assoc-substituted.
def xat21_sub_params(ps, rty, am, first, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        p = head(ps)
        pr = xat21_param(p)
        return xat21_sub_params(tail(ps), rty, am, None, cons(
            ([head(pr), rty] if al_truthy(first) else (cons(head(p), xat21_assoc_subst(tail(p), am)) if pairp(p) else p)),
            acc
        ))

# Argument names of a parameter list.
def xat21_arg_names(ps, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        return xat21_arg_names(tail(ps), cons(head(xat21_param(head(ps))), acc))

# Merge two assoc maps, the first winning.
def xat21_am_merge(a, b):
    return xat21_am_merge_loop(map_keys(a), a, b)

def xat21_am_merge_loop(ks, a, acc):
    if (ks is None):
        return acc
    else:
        return xat21_am_merge_loop(tail(ks), a, map_put(acc, head(ks), a.get(head(ks))))

# Assoc bindings a packed type supplies for trait `u`, merged over the group's.
def xat21_var_am(v, u: str, gam, st):
    ir = xat21_find_impl(u, al_at(v, 0), al_at(v, 1), st, al_at(st, 1))
    return xat21_am_merge(({} if (ir is None) else al_at(ir, 4)), gam)

# `(def name params [-> R] [contracts] body)`.
def xat21_mk_def(nm, ps, ret, cs, body):
    return cons(
        sym("def"),
        cons(nm, cons(ps, xat21_app((None if (ret is None) else [sym("->"), ret]), xat21_app(cs, [body]))))
    )

# Receiver wrappers of one method across a group's variants.
def xat21_gen_wrappers(gk: str, vs, u: str, mr, gam, st, acc):
    if (vs is None):
        return acc
    else:
        v = head(vs)
        am = xat21_var_am(v, u, gam, st)
        ps = xat21_sub_params(al_at(mr, 1), al_at(v, 1), am, True, None)
        w = xat21_mk_def(xat21_wname(gk, al_at(v, 0), u, xat21_lc(al_at(mr, 0))), ps, xat21_assoc_subst(al_at(mr, 2), am), xat21_req_ens(al_at(mr, 4), None), cons(al_at(mr, 0), xat21_arg_names(ps, None)))
        return xat21_gen_wrappers(gk, tail(vs), u, mr, gam, st, cons(w, acc))

# Match clauses of a dispatcher: one arm per variant calling its wrapper on the receiver.
def xat21_gen_arms(gk: str, vs, u: str, mr, rest, acc):
    if (vs is None):
        return reverse(acc)
    else:
        v = head(vs)
        return xat21_gen_arms(gk, tail(vs), u, mr, rest, cons(
            [
                [xat21_cname(gk, al_at(v, 0)), sym("__xa_r")],
                cons(xat21_wname(gk, al_at(v, 0), u, xat21_lc(al_at(mr, 0))), cons(sym("__xa_r"), rest))
            ],
            acc
        ))

# Dispatcher def of one method: a total `match` over the closed set.
def xat21_gen_dispatch(gk: str, vs, u: str, mr, gam, dsym):
    ps = xat21_sub_params(al_at(mr, 1), dsym, gam, True, None)
    names = xat21_arg_names(ps, None)
    return xat21_mk_def(al_at(mr, 0), ps, xat21_assoc_subst(al_at(mr, 2), gam), None, cons(sym("match"), cons(head(names), xat21_gen_arms(gk, vs, u, mr, tail(names), None))))

# `(:type A T)` items an impl of trait `u` for the data type carries.
def xat21_gen_assoc_items(as_, gam, vs, u, st, acc):
    if (as_ is None):
        return reverse(acc)
    else:
        b = (gam.get(head(as_)) if (head(as_) in gam) else (None if (vs is None) else al_map_get_or(xat21_var_am(head(vs), u, {}, st), head(as_), None)))
        return xat21_gen_assoc_items(tail(as_), gam, vs, u, st, (acc if (b is None) else cons([sym(":type"), string_to_symbol(head(as_)), b], acc)))

# Dispatchers and wrappers for every method of one trait of the closure: `(cons impl-form wrappers)`.
def xat21_gen_trait_impl(gk: str, vs, u: str, gam, dsym, pk, st):
    tr = (al_at(st, 0)).get(u)
    ms = al_at(tr, 4)
    ws = xat21_gen_all_wrappers(gk, vs, u, ms, gam, st, None)
    ds = xat21_gen_all_dispatch(gk, vs, u, ms, gam, dsym, None)
    pkd = (
        None
        if (pk is None)
        else [xat21_mk_def(pk, [[sym("__xa_v"), dsym]], dsym, None, sym("__xa_v"))]
    )
    its = xat21_app(xat21_gen_assoc_items(al_at(tr, 5), gam, vs, u, st, None), xat21_app(ds, pkd))
    return cons(cons(sym("impl"), cons([al_at(tr, 0), dsym], its)), ws)

# Wrappers of every method.
def xat21_gen_all_wrappers(gk: str, vs, u: str, ms, gam, st, acc):
    if (ms is None):
        return acc
    else:
        return xat21_gen_all_wrappers(gk, vs, u, tail(ms), gam, st, xat21_gen_wrappers(gk, vs, u, head(ms), gam, st, acc))

# Dispatchers of every method.
def xat21_gen_all_dispatch(gk: str, vs, u: str, ms, gam, dsym, acc):
    if (ms is None):
        return reverse(acc)
    else:
        return xat21_gen_all_dispatch(gk, vs, u, tail(ms), gam, dsym, cons(xat21_gen_dispatch(gk, vs, u, head(ms), gam, dsym), acc))

# Generated forms of one group: `(vec data-form impls wrappers)`; the packer goes on the group trait's impl.
def xat21_gen_group(gk: str, g, vs, pk, st):
    dsym = string_to_symbol(xat21_dname(gk))
    return xat21_gen_closure(gk, vs, xat21_closure([al_at(g, 0)], st, None), al_at(g, 3), dsym, pk, al_at(g, 0), st, [xat21_gen_data(gk, vs), None, None])

# Walk the supertrait closure generating one impl per trait.
def xat21_gen_closure(gk: str, vs, tls, gam, dsym, pk, tn: str, st, acc):
    if (tls is None):
        return acc
    else:
        r = xat21_gen_trait_impl(gk, vs, head(tls), gam, dsym, (pk if al_equal(head(tls), tn) else None), st)
        return xat21_gen_closure(gk, vs, tail(tls), gam, dsym, pk, tn, st, [al_at(acc, 0), cons(head(r), al_at(acc, 1)), xat21_app(tail(r), al_at(acc, 2))])

# True when a trait has a type-parameter pack site.
def xat21_tparam_site_p(tn: str, sites):
    if (sites is None):
        return None
    elif (al_equal(al_at(head(sites), 1), tn) and al_eq(al_at(head(sites), 2), sym("tparam"))):
        return head(sites)
    else:
        return xat21_tparam_site_p(tn, tail(sites))

# Concrete impl of the trait missing from the variants (a type-parameter pack must cover every impl), or nil.
def xat21_uncovered_impl(irs, vs, st):
    if (irs is None):
        return None
    elif al_truthy(xat21_has_variant_p(vs, xat21_ty_key(al_at(head(irs), 1), st))):
        return xat21_uncovered_impl(tail(irs), vs, st)
    else:
        return head(irs)

# Build the rewrite table over all groups: `(cons t (vec table gens pk-map))` or the first diagnostic.
# table: group key -> `(vec data-sym ctor-map packer size closure)`; pk-map: trait -> `(vec packer data-sym ctor-map)`.
def xat21_build_table(gks, groups, sites, st, mi, whole, used, table, gens, pkm):
    if (gks is None):
        return cons(True, [table, reverse(gens), pkm])
    else:
        gk = head(gks)
        g = groups.get(gk)
        tn = al_at(g, 0)
        return xat21_let_ok((vr(xat21_check_group(g, sites, st, mi, whole)))(), (
            lambda vs:
                (
                    lambda tps:
                        (
                            lambda unc:
                                (
                                    lambda pk:
                                        (
                                            lambda cm:
                                                (
                                                    lambda dsym:
                                                        (cons(None, xat21_msg_d2(al_at(tps, 7), al_at(tps, 4), al_at(tps, 3))) if (not (unc is None)) else (cons(None, xat21_msg_d2(al_at(tps, 7), al_at(tps, 4), al_at(tps, 3))) if ((not (tps is None)) and (tn in pkm)) else xat21_build_table(tail(gks), groups, sites, st, mi, whole, (used if (pk is None) else map_put(used, str(pk), True)), map_put(table, gk, [dsym, cm, pk, xat21_plen(vs), xat21_closure([tn], st, None)]), cons(xat21_gen_group(gk, g, vs, pk, st), gens), (pkm if (pk is None) else map_put(pkm, tn, [pk, dsym, cm])))))
                                                )(string_to_symbol(xat21_dname(gk)))
                                        )(xat21_ctor_map(gk, vs, {}))
                                )((
                                        None
                                        if (tps is None)
                                        else string_to_symbol(xat21_fresh(("xadynpack-" + xat21_zenc(tn) + "-"), used, 0))
                                    ))
                        )((
                                None
                                if (tps is None)
                                else xat21_uncovered_impl(xat21_impls_of(tn, al_at(st, 1), None), vs, st)
                            ))
                )(xat21_tparam_site_p(tn, sites))
        )(head(vr)))

# Add the packer signature to a trait form and packer defs to its concrete impls.
def xat21_wire_pk(f, st, pkm):
    if (al_truthy(xat21_form_p(f, "trait")) and
        pairp(nth(1, f)) and
        (xat21_lc(head(nth(1, f))) in pkm)):
        p = pkm.get(xat21_lc(head(nth(1, f))))
        return xat21_app(f, [[al_at(p, 0), [[sym("__xa_v"), head(tail(nth(1, f)))]], sym("->"), al_at(p, 1)]])
    elif al_truthy(xat21_form_p(f, "impl")):
        ir = xat21_parse_impl(f, al_at(st, 0))
        if ((ir is None) or al_truthy(al_at(ir, 6)) or (not (al_at(ir, 0) in pkm))):
            return f
        else:
            p = pkm.get(al_at(ir, 0))
            c = al_map_get_or(al_at(p, 2), xat21_ty_key(al_at(ir, 1), st), None)
            return xat21_app(f, [xat21_mk_def(al_at(p, 0), [[sym("__xa_v"), al_at(ir, 1)]], al_at(p, 1), None, [c, sym("__xa_v")])])
    else:
        return f

# Rewrite pass output: dyn types replaced and packers wired, skipped forms untouched.
def xat21_finish_forms(fs, skips, st, table, pkm, acc):
    if (fs is None):
        return reverse(acc)
    else:
        return xat21_finish_forms(tail(fs), tail(skips), st, table, pkm, cons(
            (
                head(fs)
                if al_truthy(head(skips))
                else xat21_wire_pk(xat21_rw_dyn(head(fs), st, table), st, pkm)
            ),
            acc
        ))

# Call-graph node index of a program: `(cons nodes targets)`. nodes: label -> `(vec body user-p decreases-p)`;
# targets: symbol -> labels it may call (a trait method name reaches every impl and default of that method).
def xat21_cg_index(forms, st, nodes, tg):
    if (forms is None):
        return cons(nodes, tg)
    else:
        f = head(forms)
        if (pairp(f) and
            al_truthy(xat21_def_head_p(head(f))) and
            (xat21_plen(f) >= 3) and
            al_truthy(xat21_name_p((head(nth(1, f)) if pairp(nth(1, f)) else nth(1, f))))):
            sd = xat21_split_def(f)
            lc = xat21_lc(al_at(sd, 0))
            lb = ("def:" + lc)
            return xat21_cg_index(tail(forms), st, map_put(nodes, lb, [
                al_at(sd, 4),
                al_bool((not al_truthy(string_eq_at(lc, 0, "__xa_dyn")))),
                xat21_has_decreases_p(xat21_contracts(al_at(sd, 4), None))
            ]), map_put(tg, lc, [lb]))
        elif al_truthy(xat21_form_p(f, "impl")):
            ir = xat21_parse_impl(f, al_at(st, 0))
            if (ir is None):
                return xat21_cg_index(tail(forms), st, nodes, tg)
            else:
                r = xat21_cg_methods(al_at(ir, 5), ("m:" + al_at(ir, 0) + "|" + al_at(ir, 2) + "|"), al_bool((not al_truthy(string_eq_at(al_at(ir, 2), 0, "__xa_dyn")))), (al_at(st, 0)).get(al_at(ir, 0)), nodes, tg)
                return xat21_cg_index(tail(forms), st, head(r), tail(r))
        elif (al_truthy(xat21_form_p(f, "trait")) and pairp(nth(1, f))):
            r = xat21_cg_methods(xat21_trait_defaults(tail(tail(f)), None), ("dm:" + xat21_lc(head(nth(1, f))) + "|"), True, al_map_get_or(al_at(st, 0), xat21_lc(head(nth(1, f))), None), nodes, tg)
            return xat21_cg_index(tail(forms), st, head(r), tail(r))
        else:
            return xat21_cg_index(tail(forms), st, nodes, tg)

# Default method defs of trait items.
def xat21_trait_defaults(its, acc):
    if (not pairp(its)):
        return reverse(acc)
    elif (pairp(head(its)) and al_truthy(xat21_def_head_p(head(head(its))))):
        return xat21_trait_defaults(tail(its), cons(head(its), acc))
    else:
        return xat21_trait_defaults(tail(its), acc)

# Register method nodes; a method counts as measured when its def or the trait signature has `decreases`.
def xat21_cg_methods(ds, pfx: str, user, tr, nodes, tg):
    if (ds is None):
        return cons(nodes, tg)
    else:
        sd = xat21_split_def(head(ds))
        mlc = xat21_lc(al_at(sd, 0))
        lb = (pfx + mlc)
        dec = al_or(
            xat21_has_decreases_p(xat21_contracts(al_at(sd, 4), None)),
            lambda: xat21_sig_dec_p(tr, mlc)
        )
        return xat21_cg_methods(tail(ds), pfx, user, tr, map_put(nodes, lb, [al_at(sd, 4), user, dec]), map_put(tg, mlc, cons(lb, al_map_get_or(tg, mlc, None))))

# True when the trait signature of a method carries `decreases`.
def xat21_sig_dec_p(tr, mlc: str) -> bool:
    if (tr is None):
        return None
    else:
        return xat21_sig_dec_loop(al_at(tr, 4), mlc)

def xat21_sig_dec_loop(ms, mlc: str) -> bool:
    if (ms is None):
        return None
    elif al_equal(xat21_lc(al_at(head(ms), 0)), mlc):
        return xat21_has_decreases_p(al_at(head(ms), 4))
    else:
        return xat21_sig_dec_loop(tail(ms), mlc)

# Successor labels of a node.
def xat21_succ(lb: str, idx):
    n = al_map_get_or(head(idx), lb, None)
    if (n is None):
        return None
    else:
        return xat21_succ_loop(map_keys(xat21_syms(al_at(n, 0))), tail(idx), None)

def xat21_succ_loop(ks, tg, acc):
    if (ks is None):
        return acc
    else:
        return xat21_succ_loop(tail(ks), tg, xat21_app(al_map_get_or(tg, head(ks), None), acc))

# Reachable labels from a stack (excluding nothing; `seen` is the visited set).
def xat21_bfs(stk, idx, seen):
    if (stk is None):
        return seen
    elif (head(stk) in seen):
        return xat21_bfs(tail(stk), idx, seen)
    else:
        return xat21_bfs(xat21_app(xat21_succ(head(stk), idx), tail(stk)), idx, map_put(seen, head(stk), True))

# D8: for every dispatcher on a cycle, every user member of its cycle needs a `decreases` clause.
def xat21_chk_d8(lbs, idx):
    if (lbs is None):
        return cons(True, None)
    elif (not (al_truthy(string_eq_at(head(lbs), 0, "m:")) and (string_find(head(lbs), "|__xa_dyn", 0) >= 0))):
        return xat21_chk_d8(tail(lbs), idx)
    else:
        fwd = xat21_bfs(xat21_succ(head(lbs), idx), idx, {})
        if (not (head(lbs) in fwd)):
            return xat21_chk_d8(tail(lbs), idx)
        else:
            bad = xat21_d8_member(map_keys(fwd), head(lbs), idx)
            if (bad is None):
                return xat21_chk_d8(tail(lbs), idx)
            else:
                return cons(None, xat21_msg_d8(bad, xat21_label_trait(head(lbs))))

# First unmeasured user member of the cycle through `disp`, by display name, or nil.
def xat21_d8_member(ls, disp: str, idx):
    if (ls is None):
        return None
    elif al_truthy((
        lambda n:
            (
                (
                    (
                        al_bool((not al_truthy(al_at(n, 2)))) and
                        al_bool((disp in xat21_bfs(xat21_succ(head(ls), idx), idx, {})))
                    )
                    if al_truthy(al_at(n, 1))
                    else None
                )
                if (not (n is None))
                else None
            )
    )(al_map_get_or(head(idx), head(ls), None))):
        return xat21_label_name(head(ls))
    else:
        return xat21_d8_member(tail(ls), disp, idx)

# Display name of a node label (`def:f` -> `f`, `m:t|c|m` -> `m`).
def xat21_label_name(lb: str) -> str:
    i = xat21_last_bar(lb, 0, -1)
    if (i >= 0):
        return al_sub(lb, al_wrap((i + 1)), al_len(lb))
    else:
        return al_sub(lb, al_wrap((string_find(lb, ":", 0) + 1)), al_len(lb))

# Index of the last `|`.
def xat21_last_bar(s: str, i: int, last: int) -> int:
    if (i >= al_len(s)):
        return last
    elif al_num_eq(al_at(s, i), 124):
        return xat21_last_bar(s, al_wrap((i + 1)), i)
    else:
        return xat21_last_bar(s, al_wrap((i + 1)), last)

# Trait of a method label `m:t|c|m`.
def xat21_label_trait(lb: str) -> str:
    return al_sub(lb, 2, string_find(lb, "|", 0))

# Closed-set size a dispatch factor may split on: its own group, or the largest group whose closure holds the
# method's trait when the receiver type is unknown; 0 for a statically known non-dyn receiver.
def xat21_factor_size(f, table, st):
    raw = (
        al_at(f, 2)
        if ((al_at(f, 2) is None) or vecp(al_at(f, 2)))
        else xat21_norm_ty(al_at(f, 2), st, 16)
    )
    ty = (lambda uq: (raw if (uq is None) else uq))(xat21_unq(raw))
    if (pairp(ty) and al_truthy(xat21_is(head(ty), "dyn"))):
        g = al_map_get_or(table, xat21_gkey(xat21_spec(head(tail(ty))), st), None)
        if (g is None):
            return 0
        else:
            return al_at(g, 3)
    elif (ty is None):
        return xat21_max_size(map_keys(table), table, al_at(f, 1), 0)
    else:
        return 0

# Largest group size whose supertrait closure contains a trait.
def xat21_max_size(ks, table, tn: str, m: int) -> int:
    if (ks is None):
        return m
    else:
        g = table.get(head(ks))
        return xat21_max_size(tail(ks), table, tn, (al_at(g, 3) if (al_truthy(xat21_smem_p(tn, al_at(g, 4))) and (al_at(g, 3) > m)) else m))

# D9: the product of dispatch splits within one context stays within the case-split budget.
def xat21_chk_d9(fs, table, st, prods):
    if (fs is None):
        return cons(True, None)
    else:
        f = head(fs)
        n = xat21_factor_size(f, table, st)
        if (n <= 1):
            return xat21_chk_d9(tail(fs), table, st, prods)
        else:
            p = al_wrap((al_map_get_or(prods, al_at(f, 0), 1) * n))
            if (p > xat21_split_cap()):
                return cons(None, xat21_msg_d9(al_at(f, 1), al_at(f, 0), p))
            else:
                return xat21_chk_d9(tail(fs), table, st, map_put(prods, al_at(f, 0), p))

# True when any `dyn` or `pack-dyn` form occurs outside quoted data.
def xat21_has_dyn_p(stk) -> bool:
    if (stk is None):
        return None
    elif (not pairp(head(stk))):
        return xat21_has_dyn_p(tail(stk))
    elif al_truthy(xat21_is(head(head(stk)), "quote")):
        return xat21_has_dyn_p(tail(stk))
    elif (al_truthy(xat21_is(head(head(stk)), "dyn")) or
        al_truthy(xat21_is(head(head(stk)), "pack-dyn"))):
        return True
    else:
        return xat21_has_dyn_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))

# Generated forms flattened: data types first, then the rewritten program, then wrappers and impls.
def xat21_gen_forms(gens, datas, rest):
    if (gens is None):
        return cons(reverse(datas), rest)
    else:
        return xat21_gen_forms(tail(gens), cons(al_at(head(gens), 0), datas), xat21_app(al_at(head(gens), 2), xat21_app(reverse(al_at(head(gens), 1)), rest)))

# Closed-world `dyn` elimination over a module-flattened, thread-expanded program. `pre` is the program before
# module flattening (exports, imports and impl records for D6/D7); `reach` maps the lowercased names of reached
# defs (nil: every def is reached). Returns `(cons t forms)` or `(cons nil diagnostic)`; a program with no reached
# `dyn` is returned unchanged so the Wave-T18 checks keep their messages for unmodelled shapes.
def xat21_dyn_desugar(forms, pre, reach):
    return xat21_dyn_desugar_nt(forms, pre, reach, {})

# `xat21-dyn-desugar` with the nominal newtype aliases `nts` (lowercased names) kept as distinct packed types.
def xat21_dyn_desugar_nt(forms, pre, reach, nts):
    if (not al_truthy(xat21_has_dyn_p([forms]))):
        return cons(True, forms)
    else:
        st = xat21_collect_nt(forms, nts)
        w1 = xat21_walk_all(forms, st, reach, {}, [None, None], None, None, None)
        if (al_at(w1, 3) is None):
            return cons(True, forms)
        else:
            return xat21_let_ok((tab(xat21_build_table(map_keys(xat21_groups(al_at(w1, 3), {})), xat21_groups(al_at(w1, 3), {}), al_at(al_at(w1, 1), 0), st, xat21_mod_info(pre, None, None, None, None), xat21_whole_p(forms), xat21_syms(forms), {}, None, {})))(_d9(xat21_chk_d9(al_at(al_at(w1, 1), 1), al_at(tab, 0), st, {}))), (
                lambda w2:
                    (
                        lambda body:
                            (
                                lambda gf:
                                    (
                                        lambda out:
                                            (
                                                lambda idx:
                                                    xat21_let_ok((_d8(xat21_chk_d8(map_keys(head(idx)), idx)))(), cons(True, out))
                                            )(xat21_cg_index(out, xat21_collect_nt(out, nts), {}, {}))
                                    )(xat21_app(head(gf), xat21_app(body, xat21_rw_dyn_list(tail(gf), st, al_at(tab, 0), None))))
                            )(xat21_gen_forms(al_at(tab, 1), None, None))
                    )(xat21_finish_forms(al_at(w2, 0), al_at(w2, 2), st, al_at(tab, 0), al_at(tab, 2), None))
            )(xat21_walk_all(forms, st, reach, al_at(tab, 0), [None, None], None, None, None)))

# `alien-verify` entry (Section 5.1): closed-world dyn elimination before the Wave-T18 pass; `nts` names the Wave-T21
# newtypes over a scalar, which `alien-verify` models as 0-arity aliases but packs as their own nominal types.
def xan_t21_dyn_desugar(forms, pre, reach, nts):
    return xat21_dyn_desugar_nt(forms, pre, reach, nts)

# R1: an inline refinement type in a position that is not modelled.
def xat21_msg_r1(ty, ctx: str) -> str:
    return ("Unmodelled refinement: inline refinement type " + format_sexp(ty) + " nested inside " + ctx + " is not supported; declare a (type ...) alias")

# R2: a lambda outside `(funcall (lambda ...) args)`.
def xat21_msg_r2(ctx: str) -> str:
    return ("Unmodelled refinement predicate in " + ctx + ": a lambda is supported only as (funcall (lambda ...) args)")

# R3: an impure or unmodelled operation in a predicate.
def xat21_msg_r3(ctx: str, op) -> str:
    return ("Unmodelled refinement predicate in " + ctx + ": " + xat21_lc(op) + " is not a pure modelled operation")

# Free name in an inline refinement predicate (the binder-only rule's message, widened to the inline scope).
def xat21_msg_free(ctx: str, n) -> str:
    return ("Refinement predicate in " + ctx + " uses the free name '" + xat21_lc(n) + "'; an inline refinement may mention only its binder, the parameters, result and its own let-bound names")

# Reserved binder spelling.
def xat21_msg_reserved(b) -> str:
    return ("Invalid binder " + xat21_lc(b) + ": the __xa_ prefix is reserved")

# Duplicate binder in a predicate `let` or `lambda`.
def xat21_msg_dup(what: str, nm, form: str, ctx: str) -> str:
    return ("Duplicate " + what + " " + xat21_lc(nm) + " in " + form + " in " + ctx)

# True for a user binder spelled with the reserved `__xa_` prefix.
def xat21_reserved_p(b) -> bool:
    return (string_eq_at(xat21_lc(b), 0, "__xa_") if al_truthy(xat21_name_p(b)) else None)

# True for a binder name the compiler refuses with "Forbidden internal compiler op" (a refinement binder, a `let`,
# `let*` or `par-let` name, a lambda, `mv-let` or `bind` binder, a pattern variable): a reserved name, or `quote`,
# which it cannot bind, so both tools would otherwise verify a program that never builds.
def xat21_pred_binder_bad_p(b) -> bool:
    return al_or(
        xat21_reserved_p(b),
        lambda: (al_equal(xat21_lc(b), "quote") if al_truthy(xat21_name_p(b)) else None)
    )

# Refusal text for xat21-pred-binder-bad-p.
def xat21_msg_pred_binder(b) -> str:
    if al_truthy(xat21_reserved_p(b)):
        return xat21_msg_reserved(b)
    else:
        return "Invalid binder quote: the compiler cannot bind the name of the quote form"

# True for a two-element `(quote x)` form, which the compiler's declaration check reads as a quoted type.
def xat21_quote_form_p(x) -> bool:
    return (
        (
            (pairp(tail(x)) and al_bool((tail(tail(x)) is None)))
            if al_truthy(xat21_is(head(x), "quote"))
            else None
        )
        if pairp(x)
        else None
    )

# True when the symbol `quote` occurs in a declaration (a parameter spec or a return type) outside a two-element
# `(quote x)` form: the compiler refuses it there, while a plain `(quote T)` parameter passes as a quoted type.
def xat21_decl_quote_p(d) -> bool:
    if al_truthy(xat21_name_p(d)):
        return xat21_is(d, "quote")
    elif ((not pairp(d)) or al_truthy(xat21_quote_form_p(d))):
        return None
    else:
        return xat21_decl_quote_list_p(d)

# `xat21-decl-quote-p` over each element of a list (a dotted tail included); a tail such as the `(quote 0)` of
# `(> quote 0)` is never read as a quoted form.
def xat21_decl_quote_list_p(xs) -> bool:
    if pairp(xs):
        return al_or(xat21_decl_quote_p(head(xs)), lambda: xat21_decl_quote_list_p(tail(xs)))
    else:
        return xat21_decl_quote_p(xs)

# Refusal text for a signature that uses `quote` where the compiler's declaration check refuses it.
def xat21_msg_decl_quote(ctx: str) -> str:
    return ("Invalid quote in the signature of " + ctx + ": the compiler refuses the quote symbol in a parameter or return type")

# Declared parameterized type names (lowercased) of a program, modules included.
def xat21_param_types(forms, acc):
    if (not pairp(forms)):
        return acc
    elif (pairp(head(forms)) and al_truthy(xat21_is(head(head(forms)), "module"))):
        return xat21_param_types(tail(forms), xat21_param_types(tail(tail(head(forms))), acc))
    elif (pairp(head(forms)) and
        pairp(tail(head(forms))) and
        pairp(nth(1, head(forms))) and
        (al_truthy(xat21_is(head(head(forms)), "struct")) or
            al_truthy(xat21_is(head(head(forms)), "defstruct")) or
            al_truthy(xat21_is(head(head(forms)), "data")) or
            al_truthy(xat21_is(head(head(forms)), "type"))) and
        al_truthy(xat21_name_p(head(nth(1, head(forms)))))):
        return xat21_param_types(tail(forms), map_put(acc, xat21_lc(head(nth(1, head(forms)))), True))
    else:
        return xat21_param_types(tail(forms), acc)

# Builtin and syntax type names a refinement binder may not take.
def xat21_builtin_ty_p(x) -> bool:
    s = xat21_lc(x)
    return al_or(
        xat21_type_head_p(x),
        lambda: (
            al_equal(s, "i64") or
            (
                al_equal(s, "int") or
                (
                    al_equal(s, "num") or
                    (
                        al_equal(s, "number") or
                        (
                            al_equal(s, "f64") or
                            (
                                al_equal(s, "str") or
                                (
                                    al_equal(s, "bool") or
                                    (
                                        al_equal(s, "sym") or
                                        (al_equal(s, "any") or (al_equal(s, "fixnum") or (al_equal(s, "nil") or al_equal(s, "t"))))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# True for the inline refinement shape `(T b p1 ... pk)`: an atomic base (never a container head or a declared
# parameterized type), a binder symbol that is not a type name, and one or more predicate lists.
def xat21_refine_shape_p(ty, ptys) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            xat21_all_lists_p(tail(tail(ty)))
                                            if (not al_truthy(xat21_builtin_ty_p(head(tail(ty)))))
                                            else None
                                        )
                                        if al_truthy(xat21_name_p(head(tail(ty))))
                                        else None
                                    )
                                    if (not al_truthy(string_eq_at(xat21_lc(head(ty)), 0, "!")))
                                    else None
                                )
                                if (not (xat21_base(xat21_lc(head(ty))) in ptys))
                                else None
                            )
                            if (not (xat21_lc(head(ty)) in ptys))
                            else None
                        )
                        if (not al_truthy(xat21_type_head_p(head(ty))))
                        else None
                    )
                    if al_truthy(xat21_name_p(head(ty)))
                    else None
                )
                if (xat21_plen(ty) >= 3)
                else None
            )
            if al_truthy(xat21_plist_p(ty))
            else None
        )
        if pairp(ty)
        else None
    )

# True when every element is a non-empty proper list.
def xat21_all_lists_p(xs) -> bool:
    if (xs is None):
        return True
    elif (pairp(head(xs)) and al_truthy(xat21_plist_p(head(xs)))):
        return xat21_all_lists_p(tail(xs))
    else:
        return None

# First inline refinement nested anywhere inside a type (below its top), or nil.
def xat21_nested_refine(ty, ptys):
    if (not pairp(ty)):
        return None
    elif (not al_truthy(xat21_plist_p(ty))):
        return None
    else:
        return xat21_nested_list(tail(ty), ptys)

def xat21_nested_list(xs, ptys):
    if (not pairp(xs)):
        return None
    elif al_truthy(xat21_refine_shape_p(head(xs), ptys)):
        return head(xs)
    else:
        a = xat21_nested_refine(head(xs), ptys)
        if (a is None):
            return xat21_nested_list(tail(xs), ptys)
        else:
            return a

# Heads a refinement predicate may never use (effects, mutation, dynamic calls): R3.
def xat21_impure_head_p(h) -> bool:
    s = xat21_lc(h)
    return (
        al_equal(s, "setq") or
        (
            al_equal(s, "set!") or
            (
                al_equal(s, "while") or
                (
                    al_equal(s, "funcall") or
                    (
                        al_equal(s, "apply") or
                        (
                            al_equal(s, "print") or
                            (
                                al_equal(s, "println") or
                                (
                                    al_equal(s, "prin1") or
                                    (
                                        al_equal(s, "write-file") or
                                        (
                                            al_equal(s, "read-file") or
                                            (
                                                al_equal(s, "sys-exec") or
                                                (
                                                    al_equal(s, "spawn") or
                                                    (
                                                        al_equal(s, "send") or
                                                        (
                                                            al_equal(s, "recv") or
                                                            (
                                                                al_equal(s, "future") or
                                                                (
                                                                    al_equal(s, "await") or
                                                                    (
                                                                        al_equal(s, "defvar") or
                                                                        (
                                                                            al_equal(s, "error") or
                                                                            (
                                                                                al_equal(s, "xa-try") or
                                                                                (al_equal(s, "vec-set!") or (al_equal(s, "put!") or al_equal(s, "push!")))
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

# Binding builtins outside the Section 5.5 predicate grammar: the renamer never freshens their binders, so a
# substituted subject or a renamed `let` name could land inside one and read the wrong binding (R3).
def xat21_binder_head_p(h) -> bool:
    s = xat21_lc(h)
    return (
        al_equal(s, "if-some") or
        (
            al_equal(s, "when-some") or
            (al_equal(s, "if-match") or (al_equal(s, "when-match") or al_equal(s, "recv-match")))
        )
    )

# Kind test of a typed lambda parameter (the compiler's parameter guard), or nil for an unsupported type (R2).
def xat21_kind_test(ty, v):
    s = (xat21_lc(ty) if al_truthy(xat21_name_p(ty)) else "")
    if (al_equal(s, "i64") or al_equal(s, "fixnum")):
        return [sym("fixnump"), v]
    elif al_equal(s, "int"):
        return [sym("integerp"), v]
    elif (al_equal(s, "num") or al_equal(s, "number")):
        return [sym("numberp"), v]
    elif al_equal(s, "str"):
        return [sym("stringp"), v]
    elif al_equal(s, "sym"):
        return [sym("symbolp"), v]
    elif al_equal(s, "any"):
        return True
    else:
        return None

# Rename/reduce state: `(vec used counter param-types)` (param-types: lowercased parameter -> type key, used to
# drop a kind test the parameter guard already established); results are `(cons t (cons expr state))` or `(cons nil msg)`.
def xat21_fresh_sym(rs):
    s = xat21_fresh("__xa_rf", al_at(rs, 0), al_at(rs, 1))
    return cons(
        string_to_symbol(s),
        [map_put(al_at(rs, 0), s, True), al_wrap((al_at(rs, 1) + 1)), al_at(rs, 2)]
    )

# Beta-reduce, rename and purity-check a predicate under renaming map `ren` (lowercased old -> new symbol).
def xat21_rp(e, ren, rs, ctx: str):
    if al_truthy(xat21_name_p(e)):
        return cons(True, cons(al_map_get_or(ren, xat21_lc(e), e), rs))
    elif (not (pairp(e) and al_truthy(xat21_plist_p(e)))):
        return cons(True, cons(e, rs))
    elif al_truthy(xat21_is(head(e), "quote")):
        return cons(True, cons(e, rs))
    elif pairp(head(e)):
        if al_truthy(xat21_form_p(head(e), "lambda")):
            return cons(None, xat21_msg_r2(ctx))
        else:
            return xat21_rp_list(e, ren, rs, ctx, None)
    elif al_truthy(xat21_is(head(e), "lambda")):
        return cons(None, xat21_msg_r2(ctx))
    elif (al_truthy(xat21_is(head(e), "funcall")) and
        pairp(tail(e)) and
        al_truthy(xat21_form_p(head(tail(e)), "lambda"))):
        return xat21_rp_beta(e, ren, rs, ctx)
    elif al_truthy(xat21_impure_head_p(head(e))):
        return cons(None, xat21_msg_r3(ctx, head(e)))
    elif ((al_truthy(xat21_is(head(e), "let")) or al_truthy(xat21_is(head(e), "let*"))) and
        (xat21_plen(e) >= 3) and
        al_truthy(xat21_plist_p(head(tail(e))))):
        return xat21_rp_let(e, ren, rs, ctx)
    elif (al_truthy(xat21_is(head(e), "par-let")) or
        al_truthy(xat21_is(head(e), "mv-let")) or
        al_truthy(xat21_is(head(e), "bind")) or
        al_truthy(xat21_is(head(e), "match")) or
        al_truthy(xat21_is(head(e), "case")) or
        al_truthy(xat21_binder_head_p(head(e)))):
        return cons(None, xat21_msg_r3(ctx, head(e)))
    elif al_truthy(xat21_is(head(e), "cond")):
        return xat21_rp_cond(tail(e), ren, rs, ctx, None)
    else:
        return xat21_let_ok((r(xat21_rp_list(tail(e), ren, rs, ctx, None)))(), (
            lambda hd:
                cons(True, cons(cons(hd, head(r)), tail(r)))
        )((
                al_map_get_or(ren, xat21_lc(head(e)), head(e))
                if (al_truthy(xat21_name_p(head(e))) and (not al_truthy(xat21_special_head_p(head(e)))))
                else head(e)
            )))

# `xat21-rp` over a list.
def xat21_rp_list(es, ren, rs, ctx: str, acc):
    if (es is None):
        return cons(True, cons(reverse(acc), rs))
    else:
        return xat21_let_ok((r(xat21_rp(head(es), ren, rs, ctx)))(), xat21_rp_list(tail(es), ren, tail(r), ctx, cons(head(r), acc)))

# `cond` clauses: every clause element, its test included, is a value position (renamed like any other).
def xat21_rp_cond(cs, ren, rs, ctx: str, acc):
    if (cs is None):
        return cons(True, cons(cons(sym("cond"), reverse(acc)), rs))
    elif (pairp(head(cs)) and al_truthy(xat21_plist_p(head(cs)))):
        return xat21_let_ok((r(xat21_rp_list(head(cs), ren, rs, ctx, None)))(), xat21_rp_cond(tail(cs), ren, tail(r), ctx, cons(head(r), acc)))
    else:
        return cons(None, xat21_msg_r3(ctx, sym("cond")))

# Rename `let` / `let*` binders: initializers under the outer (let) or growing (let*) map, bodies under the new one.
def xat21_rp_let(e, ren, rs, ctx: str):
    return xat21_let_ok((bs(xat21_rp_binds(head(tail(e)), ren, ren, rs, ctx, xat21_is(head(e), "let*"), {}, None)))(), (
        lambda ren2, rs2:
            xat21_let_ok((body(xat21_rp_list(tail(tail(e)), ren2, rs2, ctx, None)))(), cons(True, cons(cons(head(e), cons(al_at(bs, 0), head(body))), tail(body))))
    )(al_at(bs, 1), al_at(bs, 2)))

# Binding list renaming: `(cons t (vec binds new-map state))`.
def xat21_rp_binds(bs, ren0, ren, rs, ctx: str, seq, seen, acc):
    if (bs is None):
        return cons(True, [reverse(acc), ren, rs])
    else:
        b = head(bs)
        nm = (head(head(b)) if (pairp(b) and pairp(head(b))) else (head(b) if pairp(b) else b))
        if (not (pairp(b) and al_truthy(xat21_name_p(nm)) and pairp(tail(b)))):
            return cons(None, xat21_msg_r3(ctx, sym("let")))
        elif al_truthy(xat21_pred_binder_bad_p(nm)):
            return cons(None, xat21_msg_pred_binder(nm))
        elif ((not al_truthy(seq)) and (xat21_lc(nm) in seen)):
            return cons(None, xat21_msg_dup("binding", nm, "let", ctx))
        elif (pairp(head(b)) and
            pairp(tail(head(b))) and
            al_truthy(xat21_refine_shape_p(head(tail(head(b))), {}))):
            return cons(None, xat21_msg_r1(head(tail(head(b))), ctx))
        else:
            return xat21_let_ok((iv(xat21_rp(nth(1, b), (ren if al_truthy(seq) else ren0), rs, ctx)))(), (
                lambda fr:
                    (
                        lambda nb:
                            xat21_rp_binds(tail(bs), ren0, map_put(ren, xat21_lc(nm), head(fr)), tail(fr), ctx, seq, map_put(seen, xat21_lc(nm), True), cons(nb, acc))
                    )(([cons(head(fr), tail(head(b))), head(iv)] if pairp(head(b)) else [head(fr), head(iv)]))
            )(xat21_fresh_sym(tail(iv))))

# Reduce `(funcall (lambda (p ...) body...) a ...)` to `let`, typed parameters keeping their kind test (R2 for
# arity mismatch, `&rest`, a return annotation, a refined or unsupported parameter type).
def xat21_rp_beta(e, ren, rs, ctx: str):
    lam = head(tail(e))
    ps = nth(1, lam)
    args = tail(tail(e))
    body = tail(tail(lam))
    if ((not al_truthy(xat21_plist_p(ps))) or
        (not al_num_eq(xat21_plen(ps), xat21_plen(args))) or
        (body is None) or
        (pairp(body) and al_truthy(xat21_is(head(body), "->")))):
        return cons(None, xat21_msg_r2(ctx))
    else:
        return xat21_let_ok((ra(xat21_rp_list(args, ren, rs, ctx, None)))(bs(xat21_beta_binds(ps, head(ra), None, None, ctx, al_at(tail(ra), 2), {}))), xat21_rp_beta_bind(head(bs), xat21_and_tests(tail(bs), (head(body) if (tail(body) is None) else cons(sym("progn"), body))), ren, tail(ra), ctx, None))

# Bind the already-renamed arguments of a reduced lambda to fresh names (the arguments are never walked twice) and
# rename, reduce and check the body under the extended map: `(cons t (cons (let ...) rs))`.
def xat21_rp_beta_bind(binds, body, ren, rs, ctx: str, acc):
    if (binds is None):
        return xat21_let_ok((rb(xat21_rp(body, ren, rs, ctx)))(), cons(True, cons([sym("let"), reverse(acc), head(rb)], tail(rb))))
    else:
        fr = xat21_fresh_sym(rs)
        return xat21_rp_beta_bind(tail(binds), body, map_put(ren, xat21_lc(head(head(binds))), head(fr)), tail(fr), ctx, cons([head(fr), head(tail(head(binds)))], acc))

# Let bindings and kind tests of a reduced lambda: `(cons t (cons binds tests))`.
def xat21_beta_binds(ps, args, bs, ts, ctx: str, pts, seen):
    if (ps is None):
        return cons(True, cons(reverse(bs), reverse(ts)))
    else:
        p = head(ps)
        nm = (head(p) if (pairp(p) and al_num_eq(xat21_plen(p), 2)) else p)
        ty = (head(tail(p)) if (pairp(p) and al_num_eq(xat21_plen(p), 2)) else None)
        if ((not al_truthy(xat21_name_p(nm))) or al_truthy(xat21_is(nm, "&rest"))):
            return cons(None, xat21_msg_r2(ctx))
        elif al_truthy(xat21_pred_binder_bad_p(nm)):
            return cons(None, xat21_msg_pred_binder(nm))
        elif (xat21_lc(nm) in seen):
            return cons(None, xat21_msg_dup("parameter", nm, "lambda", ctx))
        elif (not pairp(p)):
            return xat21_beta_binds(tail(ps), tail(args), cons([nm, head(args)], bs), ts, ctx, pts, map_put(seen, xat21_lc(nm), True))
        elif (not (xat21_kind_test(ty, nm) is None)):
            return xat21_beta_binds(tail(ps), tail(args), cons([nm, head(args)], bs), (
                lambda k:
                    (ts if (al_eq(k, True) or al_truthy(xat21_guarded_p(head(args), ty, pts))) else cons(k, ts))
            )(xat21_kind_test(ty, nm)), ctx, pts, map_put(seen, xat21_lc(nm), True))
        else:
            return cons(None, xat21_msg_r2(ctx))

# `(and tests... body)` or `body` alone.
def xat21_and_tests(ts, body):
    if (ts is None):
        return body
    else:
        return cons(sym("and"), xat21_app(ts, [body]))

# Scope-aware free-name scan (Section 5.5 rule 1): the first symbol in a value position (never a call head,
# never quoted data, never a keyword) that is neither in `bound` nor bound by an enclosing predicate `let` /
# `let*` (whose initializers are checked outside their own binding), or nil.
def xat21_pred_free(e, bound):
    if al_truthy(xat21_name_p(e)):
        if ((xat21_lc(e) in bound) or al_truthy(string_eq_at(xat21_lc(e), 0, ":"))):
            return None
        else:
            return e
    elif (not (pairp(e) and al_truthy(xat21_plist_p(e)))):
        return None
    elif al_truthy(xat21_is(head(e), "quote")):
        return None
    elif ((al_truthy(xat21_is(head(e), "let")) or al_truthy(xat21_is(head(e), "let*"))) and
        (xat21_plen(e) >= 3) and
        al_truthy(xat21_plist_p(head(tail(e))))):
        return xat21_pred_free_let(head(tail(e)), tail(tail(e)), bound, bound, xat21_is(head(e), "let*"))
    elif al_truthy(xat21_is(head(e), "cond")):
        return xat21_pred_free_cond(tail(e), bound)
    elif pairp(head(e)):
        return xat21_pred_free_list(e, bound)
    else:
        return xat21_pred_free_list(tail(e), bound)

# Free-name scan over a list.
def xat21_pred_free_list(xs, bound):
    if (not pairp(xs)):
        return None
    else:
        a = xat21_pred_free(head(xs), bound)
        if (a is None):
            return xat21_pred_free_list(tail(xs), bound)
        else:
            return a

# Free-name scan over `cond` clauses: clause tests and bodies are all value positions.
def xat21_pred_free_cond(cs, bound):
    if (not pairp(cs)):
        return None
    elif (pairp(head(cs)) and al_truthy(xat21_plist_p(head(cs)))):
        a = xat21_pred_free_list(head(cs), bound)
        if (a is None):
            return xat21_pred_free_cond(tail(cs), bound)
        else:
            return a
    else:
        a = xat21_pred_free(head(cs), bound)
        if (a is None):
            return xat21_pred_free_cond(tail(cs), bound)
        else:
            return a

# Free-name scan of a `let` / `let*`.
def xat21_pred_free_let(bs, body, outer, bound, seq):
    if (bs is None):
        return xat21_pred_free_list(body, bound)
    else:
        b = head(bs)
        nm = (head(head(b)) if (pairp(b) and pairp(head(b))) else (head(b) if pairp(b) else b))
        a = (
            xat21_pred_free(nth(1, b), (bound if al_truthy(seq) else outer))
            if (pairp(b) and pairp(tail(b)))
            else None
        )
        if (not (a is None)):
            return a
        else:
            return xat21_pred_free_let(tail(bs), body, outer, xat21_env_bind_set(bound, nm), seq)

# Add a name to a bound set.
def xat21_env_bind_set(bound, nm):
    if al_truthy(xat21_name_p(nm)):
        return map_put(bound, xat21_lc(nm), True)
    else:
        return bound

# Delegation target of the binder-only alias / field checks: the first free name of a predicate list closed over
# `binders` (a list of symbols), with predicate-local `let` names bound in their bodies.
def xat21_pred_free_bad(preds, binders):
    return xat21_pred_free_list(preds, xat21_names_set(binders, {}))

def xat21_names_set(xs, acc):
    if (xs is None):
        return acc
    else:
        return xat21_names_set(tail(xs), xat21_env_bind_set(acc, head(xs)))

# Substitute a symbol in value positions of an expression, preserving special-form heads, quotes, and let/let* shadowing.
def xat21_subst_sym(e, from_, to):
    if (al_truthy(xat21_name_p(e)) and al_equal(xat21_lc(e), xat21_lc(from_))):
        return to
    elif (not (pairp(e) and al_truthy(xat21_plist_p(e)))):
        return e
    elif al_truthy(xat21_is(head(e), "quote")):
        return e
    elif ((al_truthy(xat21_is(head(e), "let")) or al_truthy(xat21_is(head(e), "let*"))) and
        (xat21_plen(e) >= 3) and
        al_truthy(xat21_plist_p(head(tail(e))))):
        is_star = xat21_is(head(e), "let*")
        br = xat21_subst_binds(head(tail(e)), from_, to, is_star, None, None)
        nbs = head(br)
        shad = tail(br)
        nbody = (tail(tail(e)) if al_truthy(shad) else xat21_subst_list(tail(tail(e)), from_, to, None))
        return cons(head(e), cons(nbs, nbody))
    elif al_truthy(xat21_is(head(e), "cond")):
        return cons(head(e), xat21_subst_cond(tail(e), from_, to, None))
    elif (al_truthy(xat21_name_p(head(e))) and al_truthy(xat21_special_head_p(head(e)))):
        return cons(head(e), xat21_subst_list(tail(e), from_, to, None))
    else:
        return xat21_subst_list(e, from_, to, None)

# Value-position substitution over `cond` clauses: every clause element (test included) is a value expression.
def xat21_subst_cond(cs, from_, to, acc):
    if (cs is None):
        return reverse(acc)
    elif (pairp(head(cs)) and al_truthy(xat21_plist_p(head(cs)))):
        return xat21_subst_cond(tail(cs), from_, to, cons(xat21_subst_list(head(cs), from_, to, None), acc))
    else:
        return xat21_subst_cond(tail(cs), from_, to, cons(xat21_subst_sym(head(cs), from_, to), acc))

# Value-position substitution over a list of expressions.
def xat21_subst_list(xs, from_, to, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xat21_subst_list(tail(xs), from_, to, cons(xat21_subst_sym(head(xs), from_, to), acc))

# Binder symbol name of a `let` / `let*` entry (`x` or `(x T)`), or nil.
def xat21_bind_lhs_name(lhs):
    if al_truthy(xat21_name_p(lhs)):
        return lhs
    elif (pairp(lhs) and al_truthy(xat21_name_p(head(lhs)))):
        return head(lhs)
    else:
        return None

# Value-position substitution over `let` / `let*` binding initializers, stopping when `let*` shadows `from`.
# Returns `(cons rewritten-binds shadowed-p)`.
def xat21_subst_binds(bs, from_, to, is_star, shad, acc):
    if (bs is None):
        return cons(reverse(acc), shad)
    else:
        b = head(bs)
        nb = (
            cons(head(b), cons(xat21_subst_sym(nth(1, b), from_, to), tail(tail(b))))
            if (pairp(b) and pairp(tail(b)) and (not (al_truthy(is_star) and al_truthy(shad))))
            else b
        )
        bn = (xat21_bind_lhs_name(head(b)) if pairp(b) else None)
        nshad = (
            shad
            if al_truthy(shad)
            else (al_bool((not (bn is None))) and al_equal(xat21_lc(bn), xat21_lc(from_)))
        )
        return xat21_subst_binds(tail(bs), from_, to, is_star, nshad, cons(nb, acc))

# Rename, reduce and substitute an inline refinement's predicates into one conjunction: `(cons t (cons q rs))`.
def xat21_rf_conj(preds, binder, subj, base, rs, ctx: str):
    return xat21_let_ok((r(xat21_rp_list(preds, {}, xat21_rs_with(rs, xat21_lc(binder), base), ctx, None)))(), (
        lambda ps:
            cons(
                True,
                cons(
                    (head(ps) if (tail(ps) is None) else cons(sym("and"), ps)),
                    [al_at(tail(r), 0), al_at(tail(r), 1), al_at(rs, 2)]
                )
            )
    )(xat21_subst_list(head(r), binder, subj, None)))

# State with one name's static type (lowercased) set in the parameter-type map, or removed when the type is not a
# plain name, so a stale outer type never vouches for a kind test.
def xat21_rs_with(rs, nm: str, ty):
    m = ({} if (al_at(rs, 2) is None) else al_at(rs, 2))
    return [
        al_at(rs, 0),
        al_at(rs, 1),
        (map_put(m, nm, xat21_lc(ty)) if al_truthy(xat21_name_p(ty)) else map_del(m, nm))
    ]

# Rewrite one parameter spec: inline / nullable inline refinements to the binder form, binder-form predicates
# renamed and reduced (a refused binder-form name rejected); R1 for a refinement nested below a container.
# `(cons t (cons spec rs))`.
def xat21_rf_param(p, ptys, bound, rs, ctx: str):
    nm = head(xat21_param(p))
    if al_truthy(xat21_reserved_p(nm)):
        return cons(None, xat21_msg_reserved(nm))
    elif (not (pairp(p) and pairp(tail(p)))):
        return cons(True, cons(p, rs))
    elif ((tail(tail(p)) is None) and al_truthy(xat21_refine_shape_p(head(tail(p)), ptys))):
        return xat21_rf_checked(nm, head(head(tail(p))), tail(tail(head(tail(p)))), head(tail(head(tail(p)))), None, ptys, bound, rs, ctx)
    elif ((tail(tail(p)) is None) and
        pairp(head(tail(p))) and
        al_truthy(xat21_is(head(head(tail(p))), "?")) and
        al_num_eq(xat21_plen(head(tail(p))), 2) and
        al_truthy(xat21_refine_shape_p(nth(1, head(tail(p))), ptys))):
        ty = nth(1, head(tail(p)))
        return xat21_rf_checked(nm, [sym("?"), head(ty)], tail(tail(ty)), head(tail(ty)), True, ptys, bound, rs, ctx)
    elif (not (xat21_nested_refine(head(tail(p)), ptys) is None)):
        return cons(None, xat21_msg_r1(xat21_nested_refine(head(tail(p)), ptys), ctx))
    elif (pairp(tail(tail(p))) and al_truthy(xat21_pred_binder_bad_p(nm))):
        return cons(None, xat21_msg_pred_binder(nm))
    elif pairp(tail(tail(p))):
        return xat21_let_ok((r(xat21_rp_list(tail(tail(p)), {}, rs, ctx, None)))(), cons(True, cons(cons(head(p), cons(head(tail(p)), head(r))), tail(r))))
    else:
        return cons(True, cons(p, rs))

# Build `(x T q)` (or the nullable form), checking reserved binders and predicate scope.
def xat21_rf_checked(nm, base, preds, binder, nullable, ptys, bound, rs, ctx: str):
    if al_truthy(xat21_pred_binder_bad_p(binder)):
        return cons(None, xat21_msg_pred_binder(binder))
    else:
        return xat21_let_ok((c(xat21_rf_conj(preds, binder, nm, (None if pairp(base) else base), rs, ctx)))(), (
            lambda free:
                (
                    cons(None, xat21_msg_free(ctx, free))
                    if (not (free is None))
                    else cons(
                        True,
                        cons(
                            [nm, base, ([sym("or"), [sym("null"), nm], head(c)] if al_truthy(nullable) else head(c))],
                            tail(c)
                        )
                    )
                )
        )(xat21_pred_free(head(c), bound)))

# Rewrite a parameter list.
def xat21_rf_params(ps, ptys, bound, rs, ctx: str, acc):
    if (not pairp(ps)):
        return cons(True, cons(xat21_app(reverse(acc), ps), rs))
    else:
        return xat21_let_ok((r(xat21_rf_param(head(ps), ptys, bound, rs, ctx)))(), xat21_rf_params(tail(ps), ptys, bound, tail(r), ctx, cons(head(r), acc)))

# Rewrite a return type: `(T r p ...)` to `(T q)` with `r := result`; `(T pred)` predicates renamed; R1 nested.
def xat21_rf_ret(rt, ptys, bound, rs, ctx: str):
    if al_truthy(xat21_refine_shape_p(rt, ptys)):
        if al_truthy(xat21_pred_binder_bad_p(head(tail(rt)))):
            return cons(None, xat21_msg_pred_binder(head(tail(rt))))
        else:
            return xat21_let_ok((c(xat21_rf_conj(tail(tail(rt)), head(tail(rt)), sym("result"), head(rt), rs, ctx)))(), (
                lambda free:
                    (
                        cons(None, xat21_msg_free(ctx, free))
                        if (not (free is None))
                        else cons(True, cons([head(rt), head(c)], tail(c)))
                    )
            )(xat21_pred_free(head(c), map_put(bound, "result", True))))
    elif (pairp(rt) and
        al_num_eq(xat21_plen(rt), 2) and
        al_truthy(xat21_name_p(head(rt))) and
        (not al_truthy(xat21_type_head_p(head(rt)))) and
        (not (xat21_lc(head(rt)) in ptys)) and
        pairp(head(tail(rt))) and
        al_truthy(xat21_name_p(head(head(tail(rt))))) and
        (not al_truthy(xat21_type_head_p(head(head(tail(rt))))))):
        return xat21_let_ok((r(xat21_rp(head(tail(rt)), {}, rs, ctx)))(), cons(True, cons([head(rt), head(r)], tail(r))))
    elif (not (xat21_nested_refine(rt, ptys) is None)):
        return cons(None, xat21_msg_r1(xat21_nested_refine(rt, ptys), ctx))
    elif al_truthy(xat21_refine_shape_p(xat21_unq(rt), ptys)):
        return cons(None, xat21_msg_r1(rt, ctx))
    else:
        return cons(True, cons(rt, rs))

# Inner type of a nullable `(? T)`, else nil.
def xat21_unq(ty):
    if (pairp(ty) and al_truthy(xat21_is(head(ty), "?")) and al_num_eq(xat21_plen(ty), 2)):
        return head(tail(ty))
    else:
        return None

# Body scan: reserved binders, refined `let` / `lambda` / `match` annotations (R1).
def xat21_rf_scan(stk, ptys, ctx: str):
    if (stk is None):
        return None
    elif (not (pairp(head(stk)) and al_truthy(xat21_plist_p(head(stk))))):
        return xat21_rf_scan(tail(stk), ptys, ctx)
    elif al_truthy(xat21_is(head(head(stk)), "quote")):
        return xat21_rf_scan(tail(stk), ptys, ctx)
    else:
        e = head(stk)
        bad = (xat21_binds_bad(head(tail(e)), ptys, ctx) if ((al_truthy(xat21_is(head(e), "let")) or
                al_truthy(xat21_is(head(e), "let*")) or
                al_truthy(xat21_is(head(e), "par-let"))) and
            pairp(tail(e)) and
            al_truthy(xat21_plist_p(head(tail(e))))) else (xat21_params_bad(head(tail(e)), ptys, ctx) if (al_truthy(xat21_is(head(e), "lambda")) and
            pairp(tail(e)) and
            al_truthy(xat21_plist_p(head(tail(e))))) else (xat21_params_bad(head(tail(e)), ptys, ctx) if ((al_truthy(xat21_is(head(e), "mv-let")) or al_truthy(xat21_is(head(e), "bind"))) and
            pairp(tail(e)) and
            al_truthy(xat21_plist_p(head(tail(e))))) else (xat21_clauses_bad(tail(tail(e)), ptys, ctx) if ((al_truthy(xat21_is(head(e), "match")) or al_truthy(xat21_is(head(e), "recv-match"))) and
            (xat21_plen(e) >= 2)) else None))))
        if (not (bad is None)):
            return bad
        else:
            return xat21_rf_scan(xat21_app(e, tail(stk)), ptys, ctx)

# Reserved or refined binders in `match` / `recv-match` clause patterns.
def xat21_clauses_bad(cs, ptys, ctx: str):
    if (not pairp(cs)):
        return None
    elif (pairp(head(cs)) and al_truthy(xat21_plist_p(head(cs)))):
        b = xat21_pat_bad(head(head(cs)), ptys, ctx)
        if (not (b is None)):
            return b
        else:
            return xat21_clauses_bad(tail(cs), ptys, ctx)
    else:
        return xat21_clauses_bad(tail(cs), ptys, ctx)

# Refused (reserved or `quote`) or refined binders in one `match` pattern.
def xat21_pat_bad(pat, ptys, ctx: str):
    if (pairp(pat) and
        al_truthy(xat21_is(head(pat), ":")) and
        al_num_eq(xat21_plen(pat), 3) and
        al_truthy(xat21_name_p(nth(1, pat)))):
        ty = nth(2, pat)
        if al_truthy(xat21_pred_binder_bad_p(nth(1, pat))):
            return xat21_msg_pred_binder(nth(1, pat))
        elif (al_truthy(xat21_refine_shape_p(ty, ptys)) or (not (xat21_nested_refine(ty, ptys) is None))):
            return xat21_msg_r1(ty, ctx)
        else:
            return None
    elif (pairp(pat) and al_truthy(xat21_is(head(pat), "quote"))):
        return None
    elif (pairp(pat) and al_truthy(xat21_name_p(head(pat)))):
        return xat21_pat_list_bad(tail(pat), ptys, ctx)
    elif pairp(pat):
        a = xat21_pat_bad(head(pat), ptys, ctx)
        if (not (a is None)):
            return a
        else:
            return xat21_pat_bad(tail(pat), ptys, ctx)
    elif al_truthy(xat21_pred_binder_bad_p(pat)):
        return xat21_msg_pred_binder(pat)
    else:
        return None

# Scan sub-patterns of a compound `match` pattern.
def xat21_pat_list_bad(ps, ptys, ctx: str):
    if (not pairp(ps)):
        return None
    else:
        a = xat21_pat_bad(head(ps), ptys, ctx)
        if (not (a is None)):
            return a
        else:
            return xat21_pat_list_bad(tail(ps), ptys, ctx)

# Refused (reserved or `quote`) or refined `let` / `let*` / `par-let` binders: the compiler refuses such a name
# plain or typed.
def xat21_binds_bad(bs, ptys, ctx: str):
    if (not pairp(bs)):
        return None
    else:
        b = head(bs)
        nm = (head(head(b)) if (pairp(b) and pairp(head(b))) else (head(b) if pairp(b) else b))
        ty = (head(tail(head(b))) if (pairp(b) and pairp(head(b)) and pairp(tail(head(b)))) else None)
        if al_truthy(xat21_pred_binder_bad_p(nm)):
            return xat21_msg_pred_binder(nm)
        elif ((not (ty is None)) and
            (al_truthy(xat21_refine_shape_p(ty, ptys)) or (not (xat21_nested_refine(ty, ptys) is None)))):
            return xat21_msg_r1(ty, ctx)
        else:
            return xat21_binds_bad(tail(bs), ptys, ctx)

# Refused or refined lambda / `mv-let` / `bind` binders; a two-element `(quote T)` binder passes, as the compiler
# reads it as a quoted type.
def xat21_params_bad(ps, ptys, ctx: str):
    if (not pairp(ps)):
        return None
    else:
        p = xat21_param(head(ps))
        if (al_truthy(xat21_pred_binder_bad_p(head(p))) and (not al_truthy(xat21_quote_form_p(head(ps))))):
            return xat21_msg_pred_binder(head(p))
        elif ((not (tail(p) is None)) and
            (al_truthy(xat21_refine_shape_p(tail(p), ptys)) or
                (not (xat21_nested_refine(tail(p), ptys) is None)))):
            return xat21_msg_r1(tail(p), ctx)
        else:
            return xat21_params_bad(tail(ps), ptys, ctx)

# Names of a parameter list as a bound set.
def xat21_param_set(ps, acc):
    if (not pairp(ps)):
        return acc
    else:
        return xat21_param_set(tail(ps), xat21_env_bind_set(acc, head(xat21_param(head(ps)))))

# Rewrite a def-like form `(head name params [-> R] tail...)` (also trait signatures `(m params -> R ...)`, where
# `off` is 1 instead of 2): parameters, return type, the compiler's `quote` declaration check and a body scan.
def xat21_rf_def(f, off: int, ptys, rs0):
    nm = nth(al_wrap((off - 1)), f)
    ctx = xat21_lc((head(nm) if pairp(nm) else nm))
    ps = nth(off, f)
    rest = xat21_drop(f, al_wrap((off + 1)))
    rt = (
        head(tail(rest))
        if (pairp(rest) and al_truthy(xat21_is(head(rest), "->")) and pairp(tail(rest)))
        else None
    )
    rs = [
        al_at(rs0, 0),
        al_at(rs0, 1),
        (xat21_param_types_map(ps, {}) if al_truthy(xat21_plist_p(ps)) else None)
    ]
    bound = xat21_param_set(ps, {})
    if (not al_truthy(xat21_plist_p(ps))):
        return cons(True, cons(f, rs))
    else:
        return xat21_let_ok((pr(xat21_rf_params(ps, ptys, bound, rs, ctx, None)))(
            rr(
                (
                    xat21_rf_ret(head(tail(rest)), ptys, bound, xat21_rs_with(tail(pr), "result", xat21_unrefine(rt)), ctx)
                    if (pairp(rest) and al_truthy(xat21_is(head(rest), "->")) and pairp(tail(rest)))
                    else cons(True, cons(None, tail(pr)))
                )
            )
        ), (
            lambda bad, rest2:
                (
                    cons(None, bad)
                    if (not (bad is None))
                    else cons(True, cons(xat21_app(xat21_take(f, off, None), cons(head(pr), rest2)), tail(rr)))
                )
        )((
                xat21_msg_decl_quote(ctx)
                if (al_truthy(xat21_decl_quote_list_p(ps)) or al_truthy(xat21_decl_quote_p(rt)))
                else xat21_rf_scan([rest], ptys, ctx)
            ), (
                cons(sym("->"), cons(head(rr), tail(tail(rest))))
                if (pairp(rest) and al_truthy(xat21_is(head(rest), "->")) and pairp(tail(rest)))
                else rest
            )))

# Rename the predicates of a refinement-shaped type in a declaration (aliases, fields), keeping its binder.
def xat21_rf_decl_ty(ty, ptys, rs, ctx: str):
    if (not al_truthy(xat21_refine_shape_p(ty, ptys))):
        return cons(True, cons(ty, rs))
    elif al_truthy(xat21_pred_binder_bad_p(head(tail(ty)))):
        return cons(None, xat21_msg_pred_binder(head(tail(ty))))
    else:
        return xat21_let_ok((r(xat21_rp_list(tail(tail(ty)), {}, rs, ctx, None)))(), cons(True, cons(cons(head(ty), cons(head(tail(ty)), head(r))), tail(r))))

# Rename field refinements of a struct field list or a data variant's fields.
def xat21_rf_fields(fs, ptys, rs, ctx: str, acc):
    if (not pairp(fs)):
        return cons(True, cons(xat21_app(reverse(acc), fs), rs))
    elif (pairp(head(fs)) and al_num_eq(xat21_plen(head(fs)), 2)):
        return xat21_let_ok((r(xat21_rf_decl_ty(head(tail(head(fs))), ptys, rs, ctx)))(), xat21_rf_fields(tail(fs), ptys, tail(r), ctx, cons([head(head(fs)), head(r)], acc)))
    else:
        return xat21_rf_fields(tail(fs), ptys, rs, ctx, cons(head(fs), acc))

# Rename field refinements of every data variant.
def xat21_rf_variants(vs, ptys, rs, ctx: str, acc):
    if (not pairp(vs)):
        return cons(True, cons(xat21_app(reverse(acc), vs), rs))
    elif (pairp(head(vs)) and al_truthy(xat21_name_p(head(head(vs))))):
        return xat21_let_ok((r(xat21_rf_fields(tail(head(vs)), ptys, rs, ctx, None)))(), xat21_rf_variants(tail(vs), ptys, tail(r), ctx, cons(cons(head(head(vs)), head(r)), acc)))
    else:
        return xat21_rf_variants(tail(vs), ptys, rs, ctx, cons(head(vs), acc))

# Rewrite trait or impl items: defs, and (traits) method signatures.
def xat21_rf_items(its, ptys, rs, sig_ok, acc):
    if (not pairp(its)):
        return cons(True, cons(xat21_app(reverse(acc), its), rs))
    elif (pairp(head(its)) and
        al_truthy(xat21_def_head_p(head(head(its)))) and
        (xat21_plen(head(its)) >= 3)):
        return xat21_let_ok((r(xat21_rf_def(head(its), 2, ptys, rs)))(), xat21_rf_items(tail(its), ptys, tail(r), sig_ok, cons(head(r), acc)))
    elif (al_truthy(sig_ok) and
        pairp(head(its)) and
        al_truthy(xat21_name_p(head(head(its)))) and
        pairp(tail(head(its))) and
        al_truthy(xat21_plist_p(head(tail(head(its))))) and
        (not al_truthy(string_eq_at(xat21_lc(head(head(its))), 0, ":")))):
        return xat21_let_ok((r(xat21_rf_def(head(its), 1, ptys, rs)))(), xat21_rf_items(tail(its), ptys, tail(r), sig_ok, cons(head(r), acc)))
    else:
        return xat21_rf_items(tail(its), ptys, rs, sig_ok, cons(head(its), acc))

# Rewrite one top-level or module form.
def xat21_rf_form(f, ptys, rs):
    if (not (pairp(f) and
        al_truthy(xat21_plist_p(f)) and
        al_truthy(xat21_name_p(head(f))) and
        pairp(tail(f)))):
        return cons(True, cons(f, rs))
    elif al_truthy(xat21_is(head(f), "module")):
        return xat21_let_ok((r(xat21_rf_forms(tail(tail(f)), ptys, rs, None)))(), cons(True, cons(cons(head(f), cons(head(tail(f)), head(r))), tail(r))))
    elif (al_truthy(xat21_def_head_p(head(f))) and (xat21_plen(f) >= 3)):
        return xat21_rf_def(f, 2, ptys, rs)
    elif al_truthy(xat21_is(head(f), "trait")):
        return xat21_let_ok((r(xat21_rf_items(tail(tail(f)), ptys, rs, True, None)))(), cons(True, cons(cons(head(f), cons(head(tail(f)), head(r))), tail(r))))
    elif al_truthy(xat21_is(head(f), "impl")):
        return xat21_let_ok((r(xat21_rf_items(tail(f), ptys, rs, None, None)))(), cons(True, cons(cons(head(f), head(r)), tail(r))))
    elif (al_truthy(xat21_is(head(f), "type")) and al_num_eq(xat21_plen(f), 3)):
        return xat21_let_ok((r(xat21_rf_decl_ty(nth(2, f), ptys, rs, ("type " + xat21_lc((head(nth(1, f)) if pairp(nth(1, f)) else nth(1, f)))))))(), cons(True, cons([head(f), nth(1, f), head(r)], tail(r))))
    elif (al_truthy(xat21_is(head(f), "struct")) or al_truthy(xat21_is(head(f), "defstruct"))):
        return xat21_let_ok((r(xat21_rf_fields(tail(tail(f)), ptys, rs, "struct", None)))(), cons(True, cons(cons(head(f), cons(head(tail(f)), head(r))), tail(r))))
    elif al_truthy(xat21_is(head(f), "data")):
        return xat21_let_ok((r(xat21_rf_variants(tail(tail(f)), ptys, rs, "data", None)))(), cons(True, cons(cons(head(f), cons(head(tail(f)), head(r))), tail(r))))
    else:
        bad = xat21_rf_scan([f], ptys, "top-level")
        if (bad is None):
            return cons(True, cons(f, rs))
        else:
            return cons(None, bad)

# Rewrite a form list.
def xat21_rf_forms(fs, ptys, rs, acc):
    if (not pairp(fs)):
        return cons(True, cons(reverse(acc), rs))
    else:
        return xat21_let_ok((r(xat21_rf_form(head(fs), ptys, rs)))(), xat21_rf_forms(tail(fs), ptys, tail(r), cons(head(r), acc)))

# Refinement front end over a raw program (modules included): `(cons t forms)` or `(cons nil diagnostic)`.
def xat21_refine_desugar(forms):
    return xat21_let_ok((r(xat21_rf_forms(forms, xat21_param_types(forms, {}), [xat21_syms(forms), 0, None], None)))(), cons(True, head(r)))

# `alien-verify` entry for Sections 5.4 and 5.5.
def xan_t21_refine_desugar(forms):
    return xat21_refine_desugar(forms)

# `alien-verify` delegation target of the binder-only free-name checks (Section 5.5 rule 1).
def xan_t21_pred_free(preds, binder):
    return xat21_pred_free_bad(preds, [binder])

# True when a lambda argument is a parameter whose own declared type is exactly the lambda parameter's type, so
# the parameter guard already established the kind test.
def xat21_guarded_p(a, ty, pts) -> bool:
    return (
        (
            (
                (al_equal(pts.get(xat21_lc(a)), xat21_lc(ty)) if al_truthy(xat21_name_p(ty)) else None)
                if (xat21_lc(a) in pts)
                else None
            )
            if (not (pts is None))
            else None
        )
        if al_truthy(xat21_name_p(a))
        else None
    )

# Parameter type map of a parameter list, for `xat21-guarded-p` (a return predicate adds `result` separately).
def xat21_param_types_map(ps, acc):
    if (not pairp(ps)):
        return acc
    else:
        p = xat21_param(head(ps))
        return xat21_param_types_map(tail(ps), (
            map_put(acc, xat21_lc(head(p)), xat21_lc(tail(p)))
            if (al_truthy(xat21_name_p(head(p))) and al_truthy(xat21_name_p(tail(p))))
            else acc
        ))

# Closed-world dyn and refinement programs that must verify: `(vec name source)`.
def xat21_st_good():
    return [
        [
            "t21_d4_variance_ok",
            "(trait (Source s !e) (read-key ((x s) (k str)) -> i64 !e)) (struct Mem (v i64)) (struct Disk (v i64)) (impl (Source Mem) (def read-key ((x Mem) (k str)) -> i64 1)) (impl (Source Disk !fs) (def read-key ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0))) (def run ((d (dyn Source))) -> i64 (ensures (>= result 1)) (read-key d \"k\")) (def io-shell ((d Disk)) -> i64 !fs (progn (read-key (pack-dyn (Source !fs) d) \"k\") 0)) (def main () -> i64 (run (pack-dyn Source (make-Mem 1))))"
        ],
        [
            "t21_eff_refined_ret",
            "(trait (Source s !e) (read-key ((x s)) -> i64 !e)) (struct Mem (v i64)) (impl (Source Mem) (def read-key ((x Mem)) -> i64 2)) (def run ((d (dyn Source))) -> (i64 (>= result 1)) (read-key d)) (def main () -> i64 (run (pack-dyn Source (make-Mem 1))))"
        ],
        [
            "t21_pos_assoc",
            "(trait (Seq c) (:type Elem) (first ((x c)) -> (Elem c))) (struct Nums (n i64)) (struct Ones (n i64)) (impl (Seq Nums) (:type Elem i64) (def first ((x Nums)) -> i64 5)) (impl (Seq Ones) (:type Elem i64) (def first ((x Ones)) -> i64 1)) (def head2 ((d (dyn (Seq (= (Elem) i64))))) -> (i64 (>= result 1)) (first d)) (def main () -> i64 (+ (head2 (pack-dyn (Seq (= (Elem) i64)) (make-Nums 4))) (head2 (pack-dyn (Seq (= (Elem) i64)) (make-Ones 4)))))"
        ],
        [
            "t21_dyn_closed_ok",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))"
        ],
        [
            "t21_pos_dead_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))"
        ],
        [
            "t21_pos_default",
            "(trait (Greet s) (who ((x s)) -> i64) (def hello ((x s)) -> i64 (if (> (who x) 1) 12 11))) (struct P (n i64)) (struct Q (n i64)) (impl (Greet P) (def who ((x P)) -> i64 1)) (impl (Greet Q) (def who ((x Q)) -> i64 2) (def hello ((x Q)) -> i64 30)) (def hi ((g (dyn Greet))) -> (i64 (>= result 11)) (hello g)) (def main () -> i64 (hi (pack-dyn Greet (make-Q 1)))) (def dead () -> i64 (hi (pack-dyn Greet (make-P 1))))"
        ],
        [
            "t21_pos_generic_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def (wrap a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (wrap (make-One 3))))"
        ],
        [
            "t21_pos_module",
            "(module a (export Get get-val Pt make-Pt) (trait (Get s) (get-val ((x s)) -> i64)) (struct Pt (v i64)) (impl (Get Pt) (def get-val ((x Pt)) -> i64 1))) (module b (export Pt make-Pt) (import a :as aa) (struct Pt (v i64)) (impl (aa/Get Pt) (def get-val ((x Pt)) -> i64 2))) (import a) (import b :as bb) (def run ((d (dyn a/Get))) -> (i64 (>= result 1)) (a/get-val d)) (def main () -> i64 (+ (run (pack-dyn a/Get (a/make-Pt 1))) (run (pack-dyn a/Get (bb/make-Pt 1)))))"
        ],
        [
            "t21_pos_offset",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 (if (> (One-v x) 0) 1 0))) (impl (Get Two) (def get-val ((x Two)) -> i64 (if (> (Two-v x) 0) 1 0))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d)) (def main () -> (list i64) (list (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))"
        ],
        [
            "t21_pos_super",
            "(trait (Named s) (nm ((x s)) -> i64)) (trait (Shape s) :super (Named s) (area ((x s)) -> i64)) (struct Sq (w i64)) (struct Ci (r i64)) (impl (Named Sq) (def nm ((x Sq)) -> i64 1)) (impl (Named Ci) (def nm ((x Ci)) -> i64 2)) (impl (Shape Sq) (def area ((x Sq)) -> i64 4)) (impl (Shape Ci) (def area ((x Ci)) -> i64 3)) (def show ((d (dyn Shape))) -> (i64 (>= result 4)) (+ (nm d) (area d))) (def main () -> i64 (+ (show (pack-dyn Shape (make-Sq 4))) (show (pack-dyn Shape (make-Ci 1)))))"
        ],
        [
            "t21_rf_pos_beta_let_arg",
            "(def f ((x i64 (funcall (lambda (q) (> q 0)) (let ((y x)) (+ y 1))))) -> (i64 (>= result 0)) x)"
        ],
        [
            "t21_rf_pos_capture",
            "(type Small (i64 x (let ((y 5)) (< x y)))) (def f ((y Small)) -> (i64 (< result 5)) y)"
        ],
        [
            "t21_rf_pos_inline",
            "(def half ((x (i64 p (and (> p 0) (< p 1000))))) -> (i64 r (>= r 0)) (/ x 2))"
        ],
        ["t21_rf_pos_lambda", "(def g ((x i64 (funcall (lambda (q) (> q 0)) x))) -> (i64 (> result 0)) x)"],
        [
            "t21_rf_pos_lambda_typed",
            "(def g ((x i64 (funcall (lambda ((q i64)) (> q 0)) x))) -> (i64 (> result 0)) x)"
        ],
        [
            "t21_rf_pos_let_alias",
            "(type Pos (i64 x (let ((y (- x 1))) (>= y 0)))) (def f ((a Pos)) -> (i64 (> result 0)) a)"
        ],
        [
            "t21_rf_pos_mod_param_type",
            "(module m (export MyPair make-MyPair MyPair-a) (struct (MyPair a b) (a a) (b b))) (import m) (struct Foo (v i64)) (def f ((p (m/MyPair Foo (list i64)))) -> (i64 (>= result 0)) 1)"
        ],
        [
            "t21_rf_pos_params",
            "(def sub2 ((a (i64 q (and (> q 0) (< q 1000)))) (b (i64 p (and (< p a) (> p 0))))) -> (i64 r (> r 0)) (- a b))"
        ],
        [
            "t21_pos_cross_dyn",
            "(trait (Get a) (get-val ((x a)) -> i64 (ensures (>= result 1)))) (trait (Use a) (use-it ((x a) (g (dyn Get))) -> i64 (ensures (>= result 1)))) (struct One (v i64)) (struct U1 (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Use U1) (def use-it ((x U1) (g (dyn Get))) -> i64 (get-val g))) (def run ((u (dyn Use)) (g (dyn Get))) -> (i64 (>= result 1)) (use-it u g)) (def main () -> i64 (run (pack-dyn Use (make-U1 0)) (pack-dyn Get (make-One 1))))"
        ],
        [
            "t21_pos_match_ctor_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (data Opt (Non) (Som (v i64))) (impl (Get Opt) (def get-val ((x Opt)) -> i64 (match x ((Som v) 1) (Non 0)))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d)) (def f ((o Opt)) -> i64 (match o ((Som v) (run (pack-dyn Get (Som 1)))) (Non 0))) (def main () -> i64 (f (Som 1)))"
        ],
        [
            "t21_rf_pos_callhead_let",
            "(def f ((x (i64 let (let ((y let)) (> y 0))))) -> (i64 (> result 0)) x)"
        ],
        ["t21_rf_pos_callhead_if", "(def f ((x (i64 if (if (> if 0) t nil)))) -> (i64 (> result 0)) x)"],
        [
            "t21_rf_pos_quote_param",
            "(def f ((quote i64)) -> (i64 (> result 0)) (requires (> quote 0)) quote)"
        ],
        ["t21_rf_pos_quote_param_inline", "(def f ((quote (i64 v (> v 0)))) -> (i64 (> result 0)) quote)"]
    ]

# Kernel negatives `(vec name source spec witness)`: the false contract must be refuted at theorem `spec`; a
# non-nil `witness` is a Lean proposition (the claim's negation on a concrete packed value) proved by `decide`.
def xat21_st_refuted():
    return [
        [
            "t21_neg_alias_pred_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (type Sneaky (i64 x (> (run (pack-dyn Get (make-Two 0))) x))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ],
        [
            "t21_neg_assoc_palias",
            "(type (Id a) a) (trait (Seq c) (:type Elem) (first ((x c)) -> (Elem c))) (struct One (v i64)) (struct Two (v i64)) (impl (Seq One) (:type Elem i64) (def first ((x One)) -> i64 1)) (impl (Seq Two) (:type Elem (Id i64)) (def first ((x Two)) -> (Id i64) 2)) (def run ((d (dyn (Seq (= (Elem) i64))))) -> (i64 (= result 1)) (first d)) (def main () -> i64 (+ (run (pack-dyn (Seq (= (Elem) i64)) (make-One 0))) (run (pack-dyn (Seq (= (Elem) i64)) (make-Two 0)))))",
            "run_spec",
            None
        ],
        [
            "t21_neg_dyn_const",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ],
        [
            "t21_neg_eff_refined_ret",
            "(trait (Source s !e) (read-key ((x s)) -> i64 !e)) (struct Mem (v i64)) (impl (Source Mem) (def read-key ((x Mem)) -> i64 2)) (def run ((d (dyn Source))) -> (i64 (>= result 3)) (read-key d)) (def main () -> i64 (run (pack-dyn Source (make-Mem 1))))",
            "run_spec",
            "¬ (run_typed (XaDynSource.__xa_dync_source__mem (Mem.mk 1)) ≥ 3)"
        ],
        [
            "t21_neg_dyn_dead_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def dead () -> i64 (run (pack-dyn Get (make-Two 0)))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ],
        [
            "t21_neg_default",
            "(trait (Greet s) (who ((x s)) -> i64) (def hello ((x s)) -> i64 (if (> (who x) 1) 12 11))) (struct P (n i64)) (struct Q (n i64)) (impl (Greet P) (def who ((x P)) -> i64 1)) (impl (Greet Q) (def who ((x Q)) -> i64 2) (def hello ((x Q)) -> i64 30)) (def hi ((g (dyn Greet))) -> (i64 (<= result 20)) (hello g)) (def main () -> i64 (hi (pack-dyn Greet (make-Q 1)))) (def dead () -> i64 (hi (pack-dyn Greet (make-P 1))))",
            "hi_spec",
            "¬ (hi_typed (XaDynGreet.__xa_dync_greet__q (Q.mk 1)) ≤ 20)"
        ],
        [
            "t21_neg_dyn_default_method_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (trait (Mk a) (mk ((x a)) -> i64) (def mk2 ((x a)) -> i64 (get-val (pack-dyn Get (make-Two 0))))) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (Mk One) (def mk ((x One)) -> i64 0)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ],
        [
            "t21_neg_dyn_generic_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def (wrap a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (wrap (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ],
        [
            "t21_neg_dyn_impl_body_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (trait (Mk a) (mk ((x a)) -> i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (Mk One) (def mk ((x One)) -> i64 (get-val (pack-dyn Get (make-Two 0))))) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ],
        [
            "t21_neg_module",
            "(module a (export Get get-val Pt make-Pt) (trait (Get s) (get-val ((x s)) -> i64)) (struct Pt (v i64)) (impl (Get Pt) (def get-val ((x Pt)) -> i64 1))) (module b (export Pt make-Pt) (import a :as aa) (struct Pt (v i64)) (impl (aa/Get Pt) (def get-val ((x Pt)) -> i64 2))) (import a) (import b :as bb) (def run ((d (dyn a/Get))) -> (i64 (= result 1)) (a/get-val d)) (def main () -> i64 (+ (run (pack-dyn a/Get (a/make-Pt 1))) (run (pack-dyn a/Get (bb/make-Pt 1)))))",
            "run_spec",
            None
        ],
        [
            "t21_neg_dyn_offset",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 (if (> (One-v x) 0) 1 0))) (impl (Get Two) (def get-val ((x Two)) -> i64 (if (> (Two-v x) 0) 1 -1))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d)) (def main () -> (list i64) (list (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) ≥ 0)"
        ],
        [
            "t21_neg_shadow_lambda",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def hide ((x One)) -> i64 !io (funcall (lambda ((x Two)) -> i64 (run (pack-dyn Get x))) (make-Two 0))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ],
        [
            "t21_neg_dyn_shadow_let",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def hide ((x One)) -> i64 (let ((x (make-Two 0))) (run (pack-dyn Get x)))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ],
        [
            "t21_neg_shadow_letstar",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def hide ((y i64)) -> i64 (let* ((x (make-One 1)) (x (make-Two 1))) (run (pack-dyn Get x)))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ],
        [
            "t21_neg_super",
            "(trait (Named s) (nm ((x s)) -> i64)) (trait (Shape s) :super (Named s) (area ((x s)) -> i64)) (struct Sq (w i64)) (struct Ci (r i64)) (impl (Named Sq) (def nm ((x Sq)) -> i64 1)) (impl (Named Ci) (def nm ((x Ci)) -> i64 2)) (impl (Shape Sq) (def area ((x Sq)) -> i64 4)) (impl (Shape Ci) (def area ((x Ci)) -> i64 3)) (def show ((d (dyn Shape))) -> (i64 (= result 6)) (+ (nm d) (area d))) (def main () -> i64 (+ (show (pack-dyn Shape (make-Sq 4))) (show (pack-dyn Shape (make-Ci 1)))))",
            "show_v_spec",
            "¬ (show_v_typed (XaDynShape.__xa_dync_shape__sq (Sq.mk 4)) = 6)"
        ],
        [
            "t21_neg_dyn_two_values",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d1 (dyn Get)) (d2 (dyn Get))) -> (i64 (= result 0)) (- (get-val d1) (get-val d2))) (def main () -> i64 (run (pack-dyn Get (make-One 3)) (pack-dyn Get (make-Two 0))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__one (One.mk 0)) (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 0)"
        ],
        [
            "t21_neg_refine_capture",
            "(type Small (i64 x (let ((y 5)) (< x y)))) (def f ((y Small)) -> (i64 (> result 100)) y)",
            "f_spec",
            "¬ (f_typed 0 (by decide) > 100)"
        ],
        [
            "t21_rf_neg_inline",
            "(def half ((x (i64 p (and (> p 0) (< p 1000))))) -> (i64 r (>= r 10)) (/ x 2))",
            "half_spec",
            "¬ (half_typed 1 (by decide) ≥ 10)"
        ],
        [
            "t21_rf_neg_lambda",
            "(def g ((x i64 (funcall (lambda (q) (> q 0)) x))) -> (i64 (> result 1)) x)",
            "g_spec",
            "¬ (g_typed 1 (by decide) > 1)"
        ],
        [
            "t21_rf_neg_lambda_typed",
            "(def g ((x i64 (funcall (lambda ((q i64)) (> q 0)) x))) -> (i64 (> result 1)) x)",
            "g_spec",
            "¬ (g_typed 1 (by decide) > 1)"
        ],
        [
            "t21_rf_neg_let_alias",
            "(type Pos (i64 x (let ((y (- x 1))) (>= y 0)))) (def f ((a Pos)) -> (i64 (> result 1)) a)",
            "f_spec",
            "¬ (f_typed 1 (by decide) > 1)"
        ],
        [
            "t21_neg_default_self_dyn",
            "(trait (Get a) (get-val ((x a)) -> i64) (def as-dyn ((x a)) -> (dyn Get) (pack-dyn Get x))) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (as-dyn (make-One 1))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ],
        [
            "t21_neg_bind_typed_shadow",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def f ((a One)) -> i64 (bind ((a Two) (n i64)) (values (make-Two 0) 0) (run (pack-dyn Get a)))) (def main () -> i64 (+ (run (pack-dyn Get (make-One 1))) (f (make-One 1))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ]
    ]

# Fail-closed programs `(vec name source expected-substring)` (D1 to D9, R1 to R3, reserved binders, free names).
def xat21_st_bad():
    return [
        [
            "t21_d1_match_shadow",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (data Opt (Non) (Som (v Two))) (def hide ((o Opt) (x One)) -> i64 (match o ((Som x) (run (pack-dyn Get x))) (_ 0))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "cannot determine the concrete type"
        ],
        [
            "t21_d1_untyped",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def mk (x) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "Unmodelled dyn pack site: cannot determine the concrete type packed at (pack-dyn get ...) in defun mk"
        ],
        [
            "t21_d2_generic_struct",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct (Bx a) (v a)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (a :where (Get a)) (Get (Bx a)) (def get-val ((x (Bx a))) -> i64 (get-val (Bx-v x)))) (def (mk a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get (make-Bx x))) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "leaves type parameter a unresolved within the instance budget"
        ],
        [
            "t21_d2_pimpl_tparam",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct (Bx a) (v a)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (a :where (Get a)) (Get (Bx a)) (def get-val ((x (Bx a))) -> i64 (get-val (Bx-v x)))) (def (wrap a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (wrap (make-One 3))))",
            "leaves type parameter a unresolved within the instance budget"
        ],
        [
            "t21_d3_nopack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d))",
            "Unmodelled dyn value: (dyn get) has no pack site in the verified program (needed by defun run)"
        ],
        [
            "t21_d4_impure",
            "(trait (Source s !e) (read-key ((x s) (k str)) -> i64 !e)) (struct Mem (v i64)) (struct Disk (v i64)) (impl (Source Mem) (def read-key ((x Mem) (k str)) -> i64 1)) (impl (Source Disk !fs) (def read-key ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0))) (def run ((d (dyn (Source !fs)))) -> i64 !fs (read-key d \"k\")) (def pure-run ((d (dyn (Source !fs)))) -> (i64 (>= result 0)) 0) (def main () -> i64 !fs (+ (run (pack-dyn (Source !fs) (make-Disk 1))) (run (pack-dyn (Source !fs) (make-Mem 1)))))",
            "Unmodelled dyn value: (dyn source) packs disk, whose method read-key is impure"
        ],
        [
            "t21_d4_nested_effect_list",
            "(trait (Tag s) (tag ((x s)) -> i64)) (trait (Source s !e) :super (Tag s) (read-key ((x s) (k str)) -> i64 !e)) (struct Mem (v i64)) (struct Disk (v i64)) (impl (Tag Mem) (def tag ((x Mem)) -> i64 1)) (impl (Tag Disk) (def tag ((x Disk)) -> i64 2)) (impl (Source Mem) (def read-key ((x Mem) (k str)) -> i64 1)) (impl (Source Disk !fs) (def read-key ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 2))) (def run ((d (dyn (Source ((!fs)))))) -> (i64 (= result 1)) (tag d)) (def main () -> i64 !io (+ (run (pack-dyn (Source ((!fs))) (make-Mem 1))) (run (pack-dyn (Source ((!fs))) (make-Disk 1)))))",
            "Unmodelled dyn value: (dyn source) packs disk, whose method read-key is impure"
        ],
        [
            "t21_d5_any_field",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct ABox (f any)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get ABox) (def get-val ((x ABox)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-ABox 1)))))",
            "which contains a any value"
        ],
        [
            "t21_d5_fn_field",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct FBox (f (fn (i64) i64))) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get FBox) (def get-val ((x FBox)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-FBox (lambda ((v i64)) -> i64 v))))))",
            "Unmodelled dyn value: (dyn get) packs fbox, which contains a fn value"
        ],
        [
            "t21_d6_exported",
            "(module a (export Get get-val Pt make-Pt) (trait (Get s) (get-val ((x s)) -> i64)) (struct Pt (v i64)) (impl (Get Pt) (def get-val ((x Pt)) -> i64 1))) (import a) (def run ((d (dyn a/Get))) -> (i64 (>= result 1)) (a/get-val d)) (def lib-use () -> i64 (run (pack-dyn a/Get (a/make-Pt 1))))",
            "is exported and the verified input is not a whole program, so its pack sites are not closed"
        ],
        [
            "t21_d7_meta",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (__xa_impl_meta \"other_unit\" get three) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "Unmodelled dyn value: (dyn get) may be packed by precompiled unit"
        ],
        [
            "t21_d8_rec",
            "(trait (Get a) (get-val ((x a) (n i64)) -> i64)) (struct One (v i64)) (def walk ((n i64)) -> i64 (if (<= n 0) 0 (get-val (pack-dyn Get (make-One 1)) (- n 1)))) (impl (Get One) (def get-val ((x One) (n i64)) -> i64 (walk n))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d 3)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "Unmodelled dyn recursion: walk reaches itself through (dyn get) with no termination measure"
        ],
        [
            "t21_d9_budget",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (+ (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d))) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 3)))))",
            "exceeds the closed-world budget (512 cases)"
        ],
        [
            "t21_thread_bad_pack_dyn",
            "(def f ((x i64)) -> i64 (ensures (= result x)) (->> x (pack-dyn Foo)))",
            "Invalid ->> step:"
        ],
        [
            "t21_thread_bad_if_some",
            "(def f ((x (? i64))) -> i64 (->> x (if-some (v 1) v)))",
            "Invalid ->> step:"
        ],
        [
            "t21_law_dyn",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (law lget ((d (dyn Get))) (get-val d) (get-val d)) (def bad ((d (dyn Get))) -> i64 0) (def main () -> i64 (bad (pack-dyn Get (make-One 3))))",
            "(dyn get) in law lget"
        ],
        ["t21_rf_free", "(def f ((x (i64 p (> p z)))) -> i64 x)", "uses the free name 'z'"],
        [
            "t21_rf_r1_container",
            "(def f ((xs (list (i64 p (> p 0))))) -> i64 0)",
            "Unmodelled refinement: inline refinement type"
        ],
        [
            "t21_rf_r1_let",
            "(def f ((x i64)) -> i64 (let (((y (i64 p (> p 0))) x)) y))",
            "Unmodelled refinement: inline refinement type"
        ],
        [
            "t21_rf_r2",
            "(def f ((x i64 (let ((g (lambda (q) q))) (> x 0)))) -> i64 x)",
            "a lambda is supported only as (funcall (lambda ...) args)"
        ],
        [
            "t21_rf_r3",
            "(def f ((x i64 (let ((y 1)) (setq y 2) (> x y)))) -> i64 x)",
            "setq is not a pure modelled operation"
        ],
        [
            "t21_rf_r3_if_some",
            "(def f ((o (? i64)) (x (i64 b (if-some (x o) (< b x) t)))) -> (i64 (= result 0)) (if (null o) 0 1))",
            "if-some is not a pure modelled operation"
        ],
        [
            "t21_rf_r3_when_some_let",
            "(def g ((o (? i64)) (x i64 (let ((y 100)) (or (null o) (when-some (y o) (< x y)))))) -> (i64 (< result 100)) (if (null o) 0 x))",
            "when-some is not a pure modelled operation"
        ],
        [
            "t21_rf_r3_if_match",
            "(data Opt (Som (v i64)) (Non)) (def f ((o Opt) (x (i64 b (if-match (Som x) o (< b x) t)))) -> (i64 (= result 0)) (match o ((Som v) 1) (_ 0)))",
            "if-match is not a pure modelled operation"
        ],
        [
            "t21_rf_reserved",
            "(def f ((x i64)) -> i64 (let ((__xa_q x)) __xa_q))",
            "Invalid binder __xa_q: the __xa_ prefix is reserved"
        ],
        [
            "t21_rf_reserved_inline",
            "(def f ((x (i64 __xa_p (> __xa_p 0)))) -> i64 x)",
            "Invalid binder __xa_p: the __xa_ prefix is reserved"
        ],
        [
            "t21_rf_reserved_type",
            "(type Bad (i64 __xa_v (> __xa_v 0))) (def f ((x Bad)) -> i64 x)",
            "Invalid binder __xa_v: the __xa_ prefix is reserved"
        ],
        [
            "t21_rf_reserved_match",
            "(data Opt (Non) (Som (v i64))) (def f ((o Opt)) -> i64 (match o ((Som __xa_v) __xa_v) (_ 0)))",
            "Invalid binder __xa_v: the __xa_ prefix is reserved"
        ],
        [
            "t21_rf_dup_let",
            "(def f ((x i64 (let ((y x) (y 5)) (> y 0)))) -> i64 x)",
            "Duplicate binding y in let"
        ],
        [
            "t21_rf_dup_lambda",
            "(def f ((x i64 (funcall (lambda (q q) (> q 0)) x 5))) -> i64 x)",
            "Duplicate parameter q in lambda"
        ],
        [
            "t21_rf_free_cond",
            "(def f ((x (i64 p (cond (z (> p 0)) (t (> p 1)))))) -> i64 x)",
            "uses the free name 'z'"
        ],
        [
            "t21_rf_quote_binder",
            "(def f ((x (i64 quote (> quote 0)))) -> (i64 (> result 0)) x)",
            "Invalid binder quote: the compiler cannot bind the name of the quote form"
        ],
        [
            "t21_rf_quote_let",
            "(def f ((x (i64 p (let ((QUOTE (> p 0))) quote)))) -> (i64 (> result 0)) x)",
            "Invalid binder quote: the compiler cannot bind the name of the quote form"
        ],
        [
            "t21_rf_quote_ret",
            "(def f ((x i64)) -> (i64 quote (> quote 0)) (if (> x 0) x 1))",
            "Invalid binder quote: the compiler cannot bind the name of the quote form"
        ],
        [
            "t21_rf_quote_lambda",
            "(def f ((x (i64 p (funcall (lambda (quote) (> quote 0)) p)))) -> (i64 (> result 0)) x)",
            "Invalid binder quote: the compiler cannot bind the name of the quote form"
        ],
        xat21_st_qbind("t21_rf_quote_requires_let", "(def f ((x i64)) -> (i64 (> result 0)) (requires (let ((quote (> x 0))) quote)) x)"),
        xat21_st_qbind("t21_rf_quote_requires_let_uc", "(def f ((x i64)) -> (i64 (> result 0)) (requires (let ((QUOTE (> x 0))) quote)) x)"),
        xat21_st_qbind("t21_rf_quote_ensures_let", "(def f ((x i64)) -> i64 (ensures (let ((quote (> result 0))) quote)) (if (> x 0) x 1))"),
        xat21_st_qbind("t21_rf_quote_ensures_letstar", "(def f ((x i64)) -> i64 (ensures (let* ((a (> result 0)) (quote a)) quote)) (if (> x 0) x 1))"),
        xat21_st_qbind("t21_rf_quote_decreases_let", "(def f ((n i64)) -> i64 (requires (>= n 0)) (decreases (let ((quote n)) quote)) (if (= n 0) 0 (f (- n 1))))"),
        xat21_st_qbind("t21_rf_quote_body_let", "(def f ((x i64)) -> (i64 (> result 0)) (let ((quote 1)) (if (> x 0) x quote)))"),
        xat21_st_qbind("t21_rf_quote_body_letstar", "(def f ((x i64)) -> (i64 (> result 0)) (let* ((quote 1)) (if (> x 0) x quote)))"),
        xat21_st_qbind("t21_rf_quote_body_parlet", "(def f ((x i64)) -> (i64 (> result 0)) (par-let ((quote 1)) (if (> x 0) x quote)))"),
        xat21_st_qbind("t21_rf_quote_body_typed_let", "(def f ((x i64)) -> (i64 (> result 0)) (let (((quote i64) 1)) (if (> x 0) x quote)))"),
        xat21_st_qbind("t21_rf_quote_param_binder", "(def f ((quote i64 (> quote 0))) -> (i64 (> result 0)) quote)"),
        xat21_st_qbind("t21_rf_quote_param_binder_uc", "(def f ((QUOTE i64 (> quote 0))) -> (i64 (> result 0)) quote)"),
        xat21_st_qbind("t21_rf_quote_mv_let", "(def f ((x i64)) -> (i64 (> result 0)) (mv-let (quote b) (values 1 2) (if (> x 0) x quote)))"),
        xat21_st_qbind("t21_rf_quote_bind", "(def f ((x i64)) -> (i64 (> result 0)) (bind (quote b) (values 1 2) (if (> x 0) x quote)))"),
        xat21_st_qbind("t21_rf_quote_match", "(data Opt (Non) (Som (v i64))) (def f ((o Opt)) -> (i64 (>= result 0)) (match o ((Som quote) (if (> quote 0) quote 0)) (_ 0)))"),
        [
            "t21_rf_quote_sig_param_pred",
            "(def f ((quote i64) (y i64 (> y quote))) -> (i64 (> result 0)) (requires (> quote 0)) y)",
            "Invalid quote in the signature of f: the compiler refuses the quote symbol in a parameter or return type"
        ],
        [
            "t21_rf_quote_sig_inline_pred",
            "(def f ((quote i64) (y (i64 v (> v quote)))) -> (i64 (> result 0)) (requires (> quote 0)) y)",
            "Invalid quote in the signature of f: the compiler refuses the quote symbol in a parameter or return type"
        ],
        [
            "t21_rf_quote_sig_ret_pred",
            "(def f ((quote i64)) -> (i64 (>= result quote)) quote)",
            "Invalid quote in the signature of f: the compiler refuses the quote symbol in a parameter or return type"
        ]
    ]

# Fail-closed case `(vec name source text)` expecting the exact refused `quote` binder diagnostic.
def xat21_st_qbind(name: str, src: str):
    return [name, src, "Invalid binder quote: the compiler cannot bind the name of the quote form"]

