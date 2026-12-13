# [Alien pure view (python) | 63 fns, 0 structs | 0 effectful]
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Lowercase type parameter names of a struct header `(Name a !e ...)`, or nil for a plain `Name` header.
# local
def xae_t15r_hdr_tps(hdr, acc):
    if (not pairp(hdr)):
        return reverse(acc)
    elif (symbolp(head(hdr)) and (not (head(hdr) is None))):
        return xae_t15r_hdr_tps(tail(hdr), cons(string_downcase(str(head(hdr))), acc))
    else:
        return xae_t15r_hdr_tps(tail(hdr), acc)

# Builds a lowercase name set from a list of strings.
# local
def xae_t15r_str_set(xs, acc):
    if (not pairp(xs)):
        return acc
    else:
        return xae_t15r_str_set(tail(xs), map_put(acc, head(xs), True))

# Registers `__t15_acc:<struct>-<field>` -> `#(struct tparams field-type)` in `smap` for every typed field of a raw
# `(struct ...)` / `(defstruct ...)` form, so the static record audit can type accessor results.
def xae_t15r_reg_struct(f, smap):
    hdr = head(tail(f))
    nsym = (head(hdr) if pairp(hdr) else hdr)
    if (not (symbolp(nsym) and (not (nsym is None)))):
        return smap
    else:
        nstr = string_downcase(str(nsym))
        tps = (xae_t15r_hdr_tps(tail(hdr), None) if pairp(hdr) else None)
        tpset = xae_t15r_str_set(tps, {})
        fields = xae_defstruct_raw_fields(tail(tail(f)), tpset, smap)
        return xae_t15r_reg_fields(fields, nstr, tps, smap)

# Walks raw struct field specs, recording each `(field T)` accessor's declared type.
# local
def xae_t15r_reg_fields(fields, nstr: str, tps, smap):
    if (not pairp(fields)):
        return smap
    else:
        fs = head(fields)
        return xae_t15r_reg_fields(tail(fields), nstr, tps, (
            map_put(smap, string_to_symbol(("__t15_acc:" + nstr + "-" + string_downcase(str(head(fs))))), [nstr, tps, head(tail(fs))])
            if (pairp(fs) and symbolp(head(fs)) and (not (head(fs) is None)) and pairp(tail(fs)))
            else smap
        ))

# True for builtin heads whose result type is a projection of a typed container argument.
def xae_t15r_proj_head_p(h: str) -> bool:
    return (
        al_equal(h, "car") or
        (
            al_equal(h, "cdr") or
            (
                al_equal(h, "cadr") or
                (
                    al_equal(h, "cddr") or
                    (
                        al_equal(h, "nth") or
                        (
                            al_equal(h, "at") or
                            (
                                al_equal(h, "elt") or
                                (
                                    al_equal(h, "vec-ref") or
                                    (
                                        al_equal(h, "pvec-ref") or
                                        (
                                            al_equal(h, "reverse") or
                                            (al_equal(h, "list-head-or") or (al_equal(h, "vec-get-or") or al_equal(h, "pvec-get-or")))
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

# Expands a named type alias and strips any refinement wrapper from `ty`.
# local
def xae_t15r_unalias(ty, smap):
    et = (xae_expand_type(ty, smap, {}, {}, {}) if (symbolp(ty) and
        (not (ty is None)) and
        (not (smap.get(string_to_symbol(("__typ_decl:" + string_downcase(str(ty))))) is None))) else ty)
    if (pairp(et) and al_truthy(xae_t12_refine_p(et, smap, {}))):
        return xae_t15r_unalias(head(et), smap)
    else:
        return et

# Normalizes a raw container type to `(kind . elem)` (`kind` one of "list", "vec", "pvec"), expanding a named alias
# and stripping a refinement wrapper; returns nil for anything else (unknown, optional, map, or scalar types).
# local
def xae_t15r_cont_of(ty, smap):
    et = xae_t15r_unalias(ty, smap)
    if (not (pairp(et) and symbolp(head(et)) and (not (head(et) is None)) and pairp(tail(et)))):
        return None
    else:
        hs = xae_unbang_type_str(head(et))
        if (al_equal(hs, "list") or al_equal(hs, "vec") or al_equal(hs, "pvec")):
            return cons(hs, head(tail(et)))
        else:
            return None

# Projection of a `(pair A B)` type for `car`/`cdr`/`cadr`/`cddr`, or nil when `cty` is not a pair.
# local
def xae_t15r_pair_proj(h: str, cty, smap):
    et = xae_t15r_unalias(cty, smap)
    if (pairp(et) and
        al_truthy(xae_proper_list_p(et)) and
        symbolp(head(et)) and
        (not (head(et) is None)) and
        al_equal(xae_unbang_type_str(head(et)), "pair") and
        al_num_eq(xae_proper_list_len_loop(tail(et), 0), 2)):
        if al_equal(h, "car"):
            return head(tail(et))
        elif al_equal(h, "cdr"):
            return nth(2, et)
        elif al_equal(h, "cadr"):
            return xae_t15r_proj_res("car", nth(2, et), smap, None)
        elif al_equal(h, "cddr"):
            return xae_t15r_proj_res("cdr", nth(2, et), smap, None)
        else:
            return None
    else:
        return None

# Element type of a `(tuple T0 T1 ...)` at literal integer index `idx` (negative indices count from end), or nil.
# local
def xae_t15r_tuple_proj(h: str, cty, idx, smap):
    if (not ((al_equal(h, "vec-ref") or al_equal(h, "at") or al_equal(h, "elt")) and
        numberp(idx) and
        (not f64p(idx)))):
        return None
    else:
        et = xae_t15r_unalias(cty, smap)
        if (pairp(et) and
            al_truthy(xae_proper_list_p(et)) and
            symbolp(head(et)) and
            (not (head(et) is None)) and
            al_equal(xae_unbang_type_str(head(et)), "tuple")):
            ts = tail(et)
            n = xae_proper_list_len_loop(ts, 0)
            i = (al_wrap((idx + n)) if (idx < 0) else idx)
            if ((i >= 0) and (i < n)):
                return nth(i, ts)
            else:
                return None
        else:
            return None

# Keyword string `":k"` of a literal quoted keyword expression `':k`, or nil.
# local
def xae_t15r_lit_kw(arg):
    if (pairp(arg) and
        symbolp(head(arg)) and
        (not (head(arg) is None)) and
        al_equal(string_downcase(str(head(arg))), "quote") and
        pairp(tail(arg)) and
        symbolp(head(tail(arg))) and
        (not (head(tail(arg)) is None))):
        s = string_downcase(str(head(tail(arg))))
        if ((al_len(s) > 1) and al_num_eq(al_at(s, 0), 58)):
            return s
        else:
            return None
    else:
        return None

# Finds field descriptor `#(key opt-p ty)` matching keyword `k` in parsed record fields, or nil.
# local
def xae_t15r_rec_find(flds, k: str):
    if (not pairp(flds)):
        return None
    elif al_equal(al_at(head(flds), 0), k):
        return head(flds)
    else:
        return xae_t15r_rec_find(tail(flds), k)

# Wraps `ty` in `(? ty)` unless it is already an option type.
# local
def xae_t15r_wrap_opt(ty, smap):
    if (not (xae_t15_unwrap_opt_ty(ty, smap, 0) is None)):
        return ty
    else:
        return [sym("?"), ty]

# Raw surface type for `(get|map-get|get-or|map-get-or m k [d])` on a `(record ...)` or typed `(map K V)`.
def xae_t15r_map_rec_read(h: str, args, env, ctx):
    is_or = (al_equal(h, "get-or") or al_equal(h, "map-get-or"))
    n = xae_proper_list_len_loop(args, 0)
    if (not al_num_eq(n, (3 if al_truthy(is_or) else 2))):
        return None
    else:
        smap = al_at(ctx, 0)
        cty = xae_t15r_unalias(xae_t15_infer_raw_ty(head(args), env, ctx), smap)
        if al_truthy(xae_t15_record_form_p(cty)):
            kw = xae_t15r_lit_kw(head(tail(args)))
            fld = (None if (kw is None) else xae_t15r_rec_find(al_at(xae_t15_parse_record(cty), 1), kw))
            if (fld is None):
                return None
            else:
                ft = al_at(fld, 2)
                opt_p = al_at(fld, 1)
                if (not al_truthy(opt_p)):
                    return ft
                elif ((not al_truthy(is_or)) or (nth(2, args) is None)):
                    return xae_t15r_wrap_opt(ft, smap)
                else:
                    dt = xae_t15_infer_raw_ty(nth(2, args), env, ctx)
                    if ((dt is None) or al_equal(xae_t15_ty_norm_str(dt), xae_t15_ty_norm_str(ft))):
                        return ft
                    else:
                        return None
        elif (pairp(cty) and
            al_truthy(xae_proper_list_p(cty)) and
            symbolp(head(cty)) and
            (not (head(cty) is None)) and
            al_equal(xae_unbang_type_str(head(cty)), "map") and
            al_num_eq(xae_proper_list_len_loop(tail(cty), 0), 2)):
            vt = nth(2, cty)
            if ((not al_truthy(is_or)) or (nth(2, args) is None)):
                return xae_t15r_wrap_opt(vt, smap)
            else:
                dt = xae_t15_infer_raw_ty(nth(2, args), env, ctx)
                if ((dt is None) or al_equal(xae_t15_ty_norm_str(dt), xae_t15_ty_norm_str(vt))):
                    return vt
                else:
                    return None
        else:
            return None

# Container kind each projection head accepts: "seq" (list or vec) or exactly one of "list", "vec", "pvec".
# local
def xae_t15r_proj_kind(h: str) -> str:
    if (al_equal(h, "car") or
        al_equal(h, "cadr") or
        al_equal(h, "nth") or
        al_equal(h, "cdr") or
        al_equal(h, "cddr") or
        al_equal(h, "reverse") or
        al_equal(h, "list-head-or")):
        return "list"
    elif (al_equal(h, "elt") or al_equal(h, "at")):
        return "seq"
    elif (al_equal(h, "vec-ref") or al_equal(h, "vec-get-or")):
        return "vec"
    else:
        return "pvec"

# True when projection `h` accepts a container of kind `k`.
# local
def xae_t15r_kind_ok_p(h: str, k: str) -> bool:
    pk = xae_t15r_proj_kind(h)
    return (al_equal(pk, k) or (al_equal(pk, "seq") and al_bool((not al_equal(k, "pvec")))))

# True for heads returning the container type itself rather than an element.
# local
def xae_t15r_keep_cont_p(h: str) -> bool:
    return (al_equal(h, "cdr") or (al_equal(h, "cddr") or al_equal(h, "reverse")))

# True for `*-get-or` heads whose literal `nil` default makes the result optional.
# local
def xae_t15r_getor_p(h: str) -> bool:
    return (al_equal(h, "list-head-or") or (al_equal(h, "vec-get-or") or al_equal(h, "pvec-get-or")))

# Result raw type of a container projection `h` given the container's raw type `cty`: the element type for element
# projections (`(? T)` for a `*-get-or` whose default `dflt-nil` is a literal nil), the list type itself for
# `cdr`/`cddr`/`reverse`, or pair component projections; nil when the container type is unknown or of the wrong kind.
# local
def xae_t15r_proj_res(h: str, cty, smap, dflt_nil):
    c = xae_t15r_cont_of(cty, smap)
    if (c is None):
        return xae_t15r_pair_proj(h, cty, smap)
    elif (not al_truthy(xae_t15r_kind_ok_p(h, head(c)))):
        return None
    elif al_truthy(xae_t15r_keep_cont_p(h)):
        return [sym("list"), tail(c)]
    elif (al_truthy(dflt_nil) and al_truthy(xae_t15r_getor_p(h))):
        return [sym("?"), tail(c)]
    else:
        return tail(c)

# Container argument of projection `h` (`nth` takes the index first), or nil when the arity does not fit.
# local
def xae_t15r_proj_arg(h, args):
    n = xae_proper_list_len_loop(args, 0)
    if (al_num_eq(n, 1) and
        (al_equal(h, "car") or
            al_equal(h, "cdr") or
            al_equal(h, "cadr") or
            al_equal(h, "cddr") or
            al_equal(h, "reverse"))):
        return head(args)
    elif (al_num_eq(n, 2) and al_equal(h, "nth")):
        return head(tail(args))
    elif (al_num_eq(n, 2) and
        (al_equal(h, "at") or
            al_equal(h, "elt") or
            al_equal(h, "vec-ref") or
            al_equal(h, "pvec-ref") or
            al_equal(h, "list-head-or"))):
        return head(args)
    elif (al_num_eq(n, 3) and (al_equal(h, "vec-get-or") or al_equal(h, "pvec-get-or"))):
        return head(args)
    else:
        return None

# True when the `*-get-or` default (the last argument) is a literal nil.
# local
def xae_t15r_dflt_nil_p(args) -> bool:
    if (not pairp(args)):
        return None
    elif (tail(args) is None):
        return al_bool((head(args) is None))
    else:
        return xae_t15r_dflt_nil_p(tail(args))

# Instantiates an accessor's declared field type for a generic struct from the argument's raw type `(S T ...)`;
# a monomorphic struct returns the field type unchanged and an uninstantiable generic one returns nil.
# local
def xae_t15r_acc_inst(ent, aty, ctx):
    tps = al_at(ent, 1)
    if (tps is None):
        return al_at(ent, 2)
    elif (pairp(aty) and
        symbolp(head(aty)) and
        (not (head(aty) is None)) and
        al_equal(string_downcase(str(head(aty))), al_at(ent, 0)) and
        al_num_eq(xae_proper_list_len_loop(tail(aty), 0), xae_proper_list_len_loop(tps, 0))):
        return xae_t15_subst_and_proj(al_at(ent, 2), xae_t15r_zip_map(tps, tail(aty), {}), ctx, 0)
    else:
        return None

# Zips parallel name and type lists into a substitution map.
# local
def xae_t15r_zip_map(ks, vs, acc):
    if ((not pairp(ks)) or (not pairp(vs))):
        return acc
    else:
        return xae_t15r_zip_map(tail(ks), tail(vs), map_put(acc, head(ks), head(vs)))

# True when raw inference has a projection rule for call head `h`: a container projection builtin or a registered
# struct accessor (callers have already ruled out local bindings and user definitions of `h`).
def xae_t15r_raw_hook_p(h: str, smap) -> bool:
    return al_or(
        xae_t15r_proj_head_p(h),
        lambda: al_bool((not (smap.get(string_to_symbol(("__t15_acc:" + h))) is None)))
    )

# Raw surface type of a container projection or struct accessor call, or nil when the argument type is unknown.
def xae_t15r_raw_hook(h: str, args, env, ctx):
    smap = al_at(ctx, 0)
    if al_truthy(xae_t15r_proj_head_p(h)):
        ca = xae_t15r_proj_arg(h, args)
        if (ca is None):
            return None
        else:
            cty = xae_t15_infer_raw_ty(ca, env, ctx)
            tt = (xae_t15r_tuple_proj(h, cty, head(tail(args)), smap) if pairp(tail(args)) else None)
            if (not (tt is None)):
                return tt
            else:
                return xae_t15r_getor_agree(h, xae_t15r_proj_res(h, cty, smap, xae_t15r_dflt_nil_p(args)), args, env, ctx)
    elif al_num_eq(xae_proper_list_len_loop(args, 0), 1):
        return xae_t15r_acc_inst(smap.get(string_to_symbol(("__t15_acc:" + h))), xae_t15_infer_raw_ty(head(args), env, ctx), ctx)
    else:
        return None

# Keeps a `*-get-or` result type only when its non-nil default agrees with it (or has no inferred type); a default
# of another type is the compiler's type error, so the result stays unknown rather than steering resolution.
# local
def xae_t15r_getor_agree(h: str, rt, args, env, ctx):
    if ((rt is None) or (not al_truthy(xae_t15r_getor_p(h))) or al_truthy(xae_t15r_dflt_nil_p(args))):
        return rt
    else:
        dt = xae_t15_infer_raw_ty(xae_t15r_last(args), env, ctx)
        if ((dt is None) or al_equal(xae_t15_ty_norm_str(dt), xae_t15_ty_norm_str(rt))):
            return rt
        else:
            return None

# True when the static audit types call head `h` by projection: it names the builtin or accessor itself.
def xae_t15r_static_hook_p(h: str, env, ctx) -> bool:
    return (
        (xae_t15r_raw_hook_p(h, al_at(ctx, 0)) if (not (h in al_at(ctx, 4))) else None)
        if (not (h in env))
        else None
    )

# Static audit type of a projection call: the element (or list) of a typed container argument's static type, or the
# static form of an accessor's declared field type; arguments are audited first and unknown results stay `'any`.
def xae_t15r_static_hook(h: str, args, env, ctx):
    ca = (xae_t15r_proj_arg(h, args) if al_truthy(xae_t15r_proj_head_p(h)) else None)
    if (al_truthy(xae_t15r_proj_head_p(h)) and (not (ca is None))):
        xae_t15r_walk_others(args, ca, env, ctx)
        return xae_t15r_static_proj(h, xae_t15_rec_expr_ty(ca, env, None, ctx), xae_t15r_dflt_nil_p(args))
    else:
        xae_t15r_walk_others(args, None, env, ctx)
        rt = xae_t15_infer_raw_ty(cons(string_to_symbol(h), args), al_map_get_or(env, sym("__raw_env"), {}), ctx)
        if (rt is None):
            return sym("any")
        else:
            return xae_t15_static_ty(rt, al_at(ctx, 0), {})

# Audits every argument except the container argument `skip` (already audited by the caller).
# local
def xae_t15r_walk_others(args, skip, env, ctx):
    if (not pairp(args)):
        return True
    elif ((not (skip is None)) and al_eq(head(args), skip)):
        return xae_t15r_walk_others(tail(args), None, env, ctx)
    else:
        xae_t15_rec_expr_ty(head(args), env, None, ctx)
        return xae_t15r_walk_others(tail(args), skip, env, ctx)

# Static projection of a container descriptor `#(cont kind elem)` mirroring `xae-t15r-proj-res`.
# local
def xae_t15r_static_proj(h: str, st, dflt_nil):
    if (not (vecp(st) and (al_len(st) >= 3) and al_eq(al_at(st, 0), sym("cont")))):
        return sym("any")
    elif (not al_truthy(xae_t15r_kind_ok_p(h, al_at(st, 1)))):
        return sym("any")
    elif al_truthy(xae_t15r_keep_cont_p(h)):
        if al_equal(al_at(st, 1), "list"):
            return st
        else:
            return sym("any")
    elif (al_truthy(dflt_nil) and al_truthy(xae_t15r_getor_p(h))):
        return [sym("opt"), al_at(st, 2)]
    else:
        return al_at(st, 2)

# Lowercase names of a parameterized impl's variables from `(a (b Trait ...) ...)`, as a set; malformed entries are
# skipped here and reported by the impl's own validation.
# local
def xae_t15r_ivars(xs, acc):
    if (not pairp(xs)):
        return acc
    elif (symbolp(head(xs)) and (not (head(xs) is None))):
        return xae_t15r_ivars(tail(xs), map_put(acc, string_downcase(str(head(xs))), True))
    elif (pairp(head(xs)) and symbolp(head(head(xs))) and (not (head(head(xs)) is None))):
        return xae_t15r_ivars(tail(xs), map_put(acc, string_downcase(str(head(head(xs)))), True))
    else:
        return xae_t15r_ivars(tail(xs), acc)

# Expands type aliases at the head of `ty` without validating it (unknown names stay as written), letting the impl
# variables in `ivs` shadow aliases of the same name; depth-bounded so a cyclic alias cannot loop.
# local
def xae_t15r_alias_head(ty, ivs, smap, d: int):
    hd = (ty if (symbolp(ty) and (not (ty is None))) else (head(ty) if (pairp(ty) and
        al_truthy(xae_proper_list_p(ty)) and
        symbolp(head(ty)) and
        (not (head(ty) is None))) else None))
    low = ("" if (hd is None) else string_downcase(str(hd)))
    al = (
        None
        if ((hd is None) or (low in ivs) or (d > 32))
        else smap.get(string_to_symbol(("__typ_alias:" + low)))
    )
    args = (tail(ty) if pairp(ty) else None)
    if (al is None):
        return ty
    elif (not al_num_eq(xae_proper_list_len_loop(al_at(al, 0), 0), xae_proper_list_len_loop(args, 0))):
        return ty
    else:
        return xae_t15r_alias_head(xae_t15_subst_many(al_at(al, 1), xae_t15r_zip_map(al_at(al, 0), args, {})), ivs, smap, al_wrap((d + 1)))

# Rejects an impl whose target position is a structural record type, written directly or through an alias, with the
# native compiler's exact diagnostic (`xa-trmp-chk-rec-targets`) before any other impl validation; returns `args`.
def xae_t15r_chk_rec_targets(args, smap):
    isp = (
        al_bool((not al_truthy(xae_impl_plain_hdr_p(head(args), smap))))
        if al_truthy(xae_t15_impl_par_form_p(args))
        else None
    )
    hdr = (head(tail(args)) if al_truthy(isp) else (head(args) if pairp(args) else None))
    ivs = (xae_t15r_ivars(head(args), {}) if al_truthy(isp) else {})
    if (pairp(hdr) and al_truthy(xae_proper_list_p(hdr))):
        xae_t15r_chk_rec_loop(tail(hdr), ivs, smap)
        return args
    else:
        return args

# Walks the target positions for `xae-t15r-chk-rec-targets`.
# local
def xae_t15r_chk_rec_loop(tys, ivs, smap) -> bool:
    if (not pairp(tys)):
        return True
    elif al_truthy(xae_t15_record_form_p(xae_t15r_alias_head(head(tys), ivs, smap, 0))):
        return xae_raise("Impl error: a structural record type cannot be an impl target; wrap it in a struct")
    else:
        return xae_t15r_chk_rec_loop(tail(tys), ivs, smap)

# Returns the audit context extended with slot 5, the variable set of the parameterized impl whose `(a (b Trait) ...)`
# list is `tpdecls`, so its method signatures read those variables as type variables, shadowing same-named aliases.
def xae_t15r_ctx_ivs(ctx, tpdecls):
    if (tpdecls is None):
        return ctx
    else:
        return [
            al_at(ctx, 0),
            al_at(ctx, 1),
            al_at(ctx, 2),
            al_at(ctx, 3),
            al_at(ctx, 4),
            xae_t15r_ivars(tpdecls, {})
        ]

# A method's own type-parameter set merged with the enclosing impl's variables (audit context slot 5).
def xae_t15r_def_tpset(tpset, ctx):
    ivs = al_vec_get_or(ctx, 5, {})
    return xae_t15r_add_keys(map_keys(ivs), tpset)

# Adds every key of `ks` to set `m`.
# local
def xae_t15r_add_keys(ks, m):
    if (not pairp(ks)):
        return m
    else:
        return xae_t15r_add_keys(tail(ks), map_put(m, head(ks), True))

# Rejects a definition whose declared scalar return type `want` receives a value whose type is one of its own rigid
# type variables (as the compiler's generic body check does): some tail of the body infers to a variable of `tpset`.
def xae_t15r_chk_rigid_ret(want, body, env, tpset, ctx) -> bool:
    if (not (stringp(want) and pairp(body))):
        return True
    else:
        tv = xae_t15r_rigid_tail(cons(sym("progn"), body), al_map_get_or(env, sym("__raw_env"), {}), tpset, ctx, 0, al_bool(("else" in env)))
        if (tv is None):
            return True
        else:
            return xae_raise(("Type error: return expected " + want + ", got " + tv))

# Lowercase name of the first rigid type variable of `tpset` that a tail position of `e` (through `progn`, `let`,
# `let*`, both `if` branches and every `cond` clause) has as its raw inferred type, or nil. `eb` is true while a
# local binding named `else` is in scope, which makes an `(else ...)` clause an ordinary test.
# local
def xae_t15r_rigid_tail(e, renv, tpset, ctx, d: int, eb):
    h = (
        string_downcase(str(head(e)))
        if (pairp(e) and al_truthy(xae_proper_list_p(e)) and symbolp(head(e)) and (not (head(e) is None)))
        else ""
    )
    if (d > 64):
        return None
    elif (al_equal(h, "progn") and pairp(tail(e))):
        return xae_t15r_rigid_tail(xae_t15r_last(tail(e)), renv, tpset, ctx, al_wrap((d + 1)), eb)
    elif ((al_equal(h, "let") or al_equal(h, "let*")) and pairp(tail(e)) and pairp(tail(tail(e)))):
        return xae_t15r_rigid_tail(xae_t15r_last(tail(tail(e))), xae_t15_infer_let_env(head(tail(e)), renv, renv, al_equal(h, "let*"), ctx), tpset, ctx, al_wrap((d + 1)), (eb if al_truthy(eb) else xae_t15r_binds_else_p(head(tail(e)))))
    elif (al_equal(h, "if") and al_num_eq(xae_proper_list_len_loop(tail(e), 0), 3)):
        a = xae_t15r_rigid_tail(nth(2, e), renv, tpset, ctx, al_wrap((d + 1)), eb)
        if (a is None):
            return xae_t15r_rigid_tail(nth(3, e), renv, tpset, ctx, al_wrap((d + 1)), eb)
        else:
            return a
    elif al_equal(h, "cond"):
        return xae_t15r_rigid_cls(tail(e), renv, tpset, ctx, al_wrap((d + 1)), eb)
    elif (not al_equal(h, "")):
        return xae_t15r_tv_of(xae_t15_infer_raw_ty(e, renv, ctx), tpset)
    elif symbolp(e):
        return xae_t15r_tv_of(xae_t15_infer_raw_ty(e, renv, ctx), tpset)
    else:
        return None

# Checks the tail expression of each `cond` clause for `xae-t15r-rigid-tail`, stopping after an unconditional
# `(t ...)` / `(else ...)` clause: the clauses after it are dead and the compiler does not type them. An `else`
# test is unconditional only while no local binding named `else` is in scope (`eb`).
# local
def xae_t15r_rigid_cls(cls, renv, tpset, ctx, d: int, eb):
    if (not pairp(cls)):
        return None
    else:
        a = (
            xae_t15r_rigid_tail(xae_t15r_last(tail(head(cls))), renv, tpset, ctx, d, eb)
            if (pairp(head(cls)) and pairp(tail(head(cls))))
            else None
        )
        if (not (a is None)):
            return a
        elif (pairp(head(cls)) and al_truthy(xae_t15r_uncond_test_p(head(head(cls)), eb))):
            return None
        else:
            return xae_t15r_rigid_cls(tail(cls), renv, tpset, ctx, d, eb)

# True for a `cond` test that always holds: `t`, or `else` when no local binding named `else` shadows it.
# local
def xae_t15r_uncond_test_p(c, eb) -> bool:
    return (
        al_eq(c, True) or
        (
            al_bool((not al_truthy(eb))) and
            (symbolp(c) and (al_bool((not (c is None))) and al_equal(string_downcase(str(c)), "else")))
        )
    )

# True when a `let` / `let*` binding list (or a named `let`'s name) binds the name `else`.
# local
def xae_t15r_binds_else_p(bnds) -> bool:
    if (symbolp(bnds) and (not (bnds is None))):
        return al_equal(string_downcase(str(bnds)), "else")
    elif (not pairp(bnds)):
        return None
    elif al_truthy(xae_t15r_else_binder_p(head(bnds))):
        return True
    else:
        return xae_t15r_binds_else_p(tail(bnds))

# True when one binding `(else v)`, `((else T) v)` or a bare `else` names `else`.
# local
def xae_t15r_else_binder_p(b) -> bool:
    lhs = (head(b) if pairp(b) else b)
    if (pairp(lhs) and symbolp(head(lhs)) and (not (head(lhs) is None))):
        return al_equal(string_downcase(str(head(lhs))), "else")
    elif (symbolp(lhs) and (not (lhs is None))):
        return al_equal(string_downcase(str(lhs)), "else")
    else:
        return None

# Lowercase name of raw type `rt` when it is a variable of `tpset`, else nil.
# local
def xae_t15r_tv_of(rt, tpset):
    if (symbolp(rt) and (not (rt is None)) and (string_downcase(str(rt)) in tpset)):
        return string_downcase(str(rt))
    else:
        return None

# Last element of a proper list.
# local
def xae_t15r_last(xs):
    if pairp(tail(xs)):
        return xae_t15r_last(tail(xs))
    else:
        return head(xs)

# Checks a new associated type name against the Section 3.2 namespace in the compiler's order and wording
# (`xa-trat-chk-name`): builtin type, trait type parameter, declared type or alias, another trait's method or
# associated type, then a duplicate in the same trait. Returns t when the name is free and raises otherwise.
def xae_t15r_assoc_clash(anm: str, tname: str, tpset, smap, seen) -> bool:
    base = xae_base_name(anm)
    mt = xae_trait_of_method(anm, smap)
    oat = smap.get(string_to_symbol(("__trait_at:" + anm)))
    what = (("builtin type " + base) if (al_truthy(xae_known_type_sym_p(string_to_symbol(base))) or al_equal(base, "record")) else (("type parameter " + anm) if (anm in tpset) else (("type " + anm) if ((not (smap.get(string_to_symbol(("__stype:" + anm))) is None)) or
        (not (smap.get(string_to_symbol(("__dtype:" + anm))) is None)) or
        (not (xae_lookup_alias(anm, smap) is None))) else (("trait " + string_downcase(str(mt))) if (not (mt is None)) else (("trait " + string_downcase(str(al_at(oat, 0)))) if (not (oat is None)) else (xae_raise(("Trait error: duplicate associated type " + anm + " in trait " + tname)) if (anm in seen) else ""))))))
    if al_equal(what, ""):
        return True
    else:
        return xae_raise(("Trait error: associated type " + anm + " of trait " + tname + " collides with " + what))

# Binder wording of the compiler's unguarded record cast diagnostic (`xa-gtrec-chk-binder-cast`) for an audit flow
# context: `let binder`, `bind binder`, or `setq`.
def xae_t15r_binder_word(k: str) -> str:
    if al_eq(k, sym("bind")):
        return "bind binder"
    elif al_eq(k, sym("setq")):
        return "setq"
    else:
        return "let binder"

# Compiler-style display of an impl's target tuple for diagnostics: the lone target as written, or the whole tuple.
def xae_t15r_tgt_disp(targets) -> str:
    return string_downcase(xae_format_sexp((head(targets) if (pairp(targets) and (tail(targets) is None)) else targets)))

# Rejects the first expected required key that the actual record only has as optional.
def xae_t15r_chk_optreq(ks, a_fm, e_fm) -> bool:
    if (not pairp(ks)):
        return True
    elif ((head(ks) in a_fm) and
        (not al_truthy(al_at(e_fm.get(head(ks)), 0))) and
        al_truthy(al_at(a_fm.get(head(ks)), 0))):
        return xae_raise(("Type error: optional record key " + head(ks) + " cannot satisfy required key " + head(ks)))
    else:
        return xae_t15r_chk_optreq(tail(ks), a_fm, e_fm)

# Rejects the first expected key absent from the actual record: a required one always, an optional one when the
# open actual might hold it at another type.
def xae_t15r_chk_missing(ks, a_cl, a_fm, e_fm) -> bool:
    if (not pairp(ks)):
        return True
    elif (head(ks) in a_fm):
        return xae_t15r_chk_missing(tail(ks), a_cl, a_fm, e_fm)
    elif (not al_truthy(al_at(e_fm.get(head(ks)), 0))):
        return xae_raise(("Type error: record is missing required key " + head(ks)))
    elif (not al_truthy(a_cl)):
        return xae_raise(("Type error: open record may hold key " + head(ks) + " at another type"))
    else:
        return xae_t15r_chk_missing(tail(ks), a_cl, a_fm, e_fm)

# Rejects an associated type binding that names a variable the impl cannot declare, with the compiler's wording and
# walk order (`xa-trat-chk-bind-loop`): an effect variable such as `!e`, a row variable after `&open`, a symbolic
# `vec` length, or a constructor head that is neither builtin nor declared (`(i64 str)`, `(Foo i64)`). A `fn`
# parameter list is a list of types. Uniqueness annotations and plain symbols are left to the regular validation.
def xae_t15r_chk_binding(x, whole, smap) -> bool:
    h = (
        string_downcase(str(head(x)))
        if (pairp(x) and al_truthy(xae_proper_list_p(x)) and symbolp(head(x)) and (not (head(x) is None)))
        else ""
    )
    if (symbolp(x) and al_truthy(xae_eff_sym_shape_p(x))):
        base = xae_unbang_type_str(x)
        if (al_equal(base, "pure") or al_truthy(xae_cap_name_valid_p(base))):
            return True
        else:
            return xae_t15r_undeclared(whole, x)
    elif (al_equal(h, "") or al_equal(h, "quote") or al_equal(al_at(h, 0), 33)):
        return True
    elif (al_equal(h, "fn") or al_equal(h, "function")):
        if pairp(head(tail(x))):
            xae_t15r_chk_binding_list(head(tail(x)), whole, smap)
        else:
            xae_t15r_chk_binding(head(tail(x)), whole, smap)
        return xae_t15r_chk_binding_list(tail(tail(x)), whole, smap)
    elif al_truthy(xae_t15_record_head_p(h)):
        return xae_t15r_chk_binding_rec(tail(x), whole, smap)
    elif (al_equal(h, "dyn") and al_num_eq(xae_proper_list_len_loop(x, 0), 2)):
        return xae_t15r_chk_binding_dyn(head(tail(x)), whole, smap)
    elif (not (xae_t15r_vecn_len(x, h) is None)):
        n = head(xae_t15r_vecn_len(x, h))
        if (not (numberp(n) and (not f64p(n)) and (n >= 0) and (n <= 1048576))):
            return xae_t15r_undeclared(whole, n)
        elif al_equal(h, "vec"):
            return xae_t15r_chk_binding(head(tail(x)), whole, smap)
        else:
            return True
    elif al_truthy(xae_t15r_bind_head_ok_p(h, smap)):
        return xae_t15r_chk_binding_list(tail(x), whole, smap)
    else:
        return xae_t15r_undeclared(whole, head(x))

# Length slot of a length-indexed vector type, as the compiler's `xa-vecn-parse` reads one: `(list N)` for
# `(vec T N)` or a packed `(f64-vec N)` / `(i64-vec N)` / `(f32-vec N)` / `(i32-vec N)` / `(u8-vec N)` whose `N` is an
# integer literal or a plausible length name, else nil.
# local
def xae_t15r_vecn_len(x, h: str):
    n = xae_proper_list_len_loop(x, 0)
    if (al_equal(h, "vec") and al_num_eq(n, 3) and al_truthy(xae_t15r_len_arg_p(nth(2, x)))):
        return [nth(2, x)]
    elif ((al_equal(h, "f64-vec") or
            al_equal(h, "i64-vec") or
            al_equal(h, "f32-vec") or
            al_equal(h, "i32-vec") or
            al_equal(h, "u8-vec")) and
        al_num_eq(n, 2) and
        al_truthy(xae_t15r_len_arg_p(head(tail(x))))):
        return [head(tail(x))]
    else:
        return None

# True for a value that may sit in a vector length slot (`xa-vecn-len-arg-p`): an integer literal, or a symbol that
# is not an effect token, a reserved builtin type name or a numeric type name.
# local
def xae_t15r_len_arg_p(x) -> bool:
    if numberp(x):
        return al_bool((not f64p(x)))
    elif (not (symbolp(x) and (not (x is None)))):
        return None
    else:
        s = string_downcase(str(x))
        return al_bool((not (al_num_eq(al_len(s), 0) or
            al_num_eq(al_at(s, 0), 33) or
            al_truthy(xae_t15r_reserved_type_name_p(s)))))

# The compiler's reserved builtin type names (`xa-builtin-type-name-p`) plus the numeric names `num` / `number`.
# local
def xae_t15r_reserved_type_name_p(s: str) -> bool:
    return al_bool((s in xae_t15r_str_set([
        "any",
        "t",
        "nil",
        "_",
        "i64",
        "int",
        "fixnum",
        "f64",
        "float",
        "bool",
        "boolean",
        "str",
        "string",
        "sym",
        "symbol",
        "slice",
        "strbuf",
        "f64-vec",
        "i64-vec",
        "f32-vec",
        "i32-vec",
        "u8-vec",
        "vec",
        "vector",
        "pvec",
        "map",
        "pid",
        "pair",
        "list",
        "fn",
        "function",
        "values",
        "struct",
        "data",
        "type",
        "module",
        "import",
        "?",
        "tuple",
        "future",
        "or",
        "record",
        "num",
        "number"
    ], {})))

# Raises the compiler's undeclared-variable diagnostic for associated type binding `whole`.
# local
def xae_t15r_undeclared(whole, x):
    return xae_raise(("Type error: associated type binding " + xae_format_sexp(whole) + " names undeclared variable " + string_downcase((x if stringp(x) else xae_format_sexp(x)))))

# Walks the elements of a compound binding type for `xae-t15r-chk-binding`.
# local
def xae_t15r_chk_binding_list(xs, whole, smap) -> bool:
    if (not pairp(xs)):
        return True
    else:
        xae_t15r_chk_binding(head(xs), whole, smap)
        return xae_t15r_chk_binding_list(tail(xs), whole, smap)

# Walks a `(dyn spec)` associated type binding: verifies the trait exists and checks effect and `(= (A) Ty)` args.
# local
def xae_t15r_chk_binding_dyn(spec, whole, smap) -> bool:
    if (symbolp(spec) and (not (spec is None))):
        tn = string_downcase(str(spec))
        if (smap.get(string_to_symbol(("__trait:" + tn))) is None):
            return xae_raise(("Type error: unknown trait " + tn + " in a dyn type"))
        else:
            return True
    elif (pairp(spec) and
        al_truthy(xae_proper_list_p(spec)) and
        symbolp(head(spec)) and
        (not (head(spec) is None))):
        tn = string_downcase(str(head(spec)))
        if (smap.get(string_to_symbol(("__trait:" + tn))) is None):
            return xae_raise(("Type error: unknown trait " + tn + " in a dyn type"))
        else:
            return xae_t15r_chk_binding_dyn_args(tail(spec), whole, smap)
    else:
        return xae_raise(("Type error: malformed dyn type " + xae_format_sexp(spec)))

# Checks effect arguments and `(= (A) Ty)` bindings inside a `(dyn (Trait ...))` associated type binding.
# local
def xae_t15r_chk_binding_dyn_args(xs, whole, smap) -> bool:
    if (not pairp(xs)):
        return True
    else:
        a = head(xs)
        if (pairp(a) and
            al_truthy(xae_proper_list_p(a)) and
            al_num_eq(xae_proper_list_len_loop(a, 0), 3) and
            symbolp(head(a)) and
            (not (head(a) is None)) and
            al_equal(str(head(a)), "=")):
            xae_t15r_chk_binding(nth(2, a), whole, smap)
        elif pairp(a):
            xae_t15r_chk_binding_list(a, whole, smap)
        else:
            xae_t15r_chk_binding(a, whole, smap)
        return xae_t15r_chk_binding_dyn_args(tail(xs), whole, smap)

# Walks the arguments of a `record` binding type: a row variable after `&open` is undeclared, field types are walked.
# local
def xae_t15r_chk_binding_rec(xs, whole, smap) -> bool:
    if (not pairp(xs)):
        return True
    elif (symbolp(head(xs)) and al_equal(string_downcase(str(head(xs))), "&open")):
        if (pairp(tail(xs)) and symbolp(head(tail(xs))) and (not (head(tail(xs)) is None))):
            return xae_t15r_undeclared(whole, head(tail(xs)))
        else:
            return True
    elif pairp(head(xs)):
        xae_t15r_chk_binding_list(tail(head(xs)), whole, smap)
        return xae_t15r_chk_binding_rec(tail(xs), whole, smap)
    else:
        return xae_t15r_chk_binding_rec(tail(xs), whole, smap)

# True for a constructor head a binding may apply: a builtin constructor (the compiler's `xa-builtin-type-ctor-p`)
# or a declared struct, data type, alias or associated type.
# local
def xae_t15r_bind_head_ok_p(h: str, smap) -> bool:
    return (
        al_equal(h, "vec") or
        (
            al_equal(h, "list") or
            (
                al_equal(h, "pvec") or
                (
                    al_equal(h, "map") or
                    (
                        al_equal(h, "pair") or
                        (
                            al_equal(h, "values") or
                            (
                                al_equal(h, "struct") or
                                (
                                    al_equal(h, "?") or
                                    (
                                        al_equal(h, "tuple") or
                                        (
                                            al_equal(h, "future") or
                                            (
                                                al_equal(h, "pid") or
                                                (
                                                    al_equal(h, "or") or
                                                    (
                                                        al_bool((not (smap.get(string_to_symbol(("__typ_decl:" + h))) is None))) or
                                                        (
                                                            al_bool((not (smap.get(string_to_symbol(("__trait_at:" + h))) is None))) or
                                                            al_bool((not (xae_lookup_alias(h, smap) is None)))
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

# Checks each method of a Wave-T15 impl against the trait signature instantiated at the impl's targets, as the
# compiler's `xa-tr-chk-params` and return check do: the trait type is alias-expanded with the trait parameters
# shadowing aliases, then instantiated through `submap`, and the impl type is expanded with the impl variables `btp`
# shadowing aliases. Positions whose trait type mentions an associated projection are left to resolution.
def xae_t15r_chk_mp_sigs(dfs, trec, tname: str, disp: str, submap, btp, smap) -> bool:
    if (not pairp(dfs)):
        return True
    else:
        d = head(dfs)
        rec = (
            xae_trait_method_rec(al_at(trec, 2), string_downcase(str(head(tail(d)))))
            if (pairp(d) and
                al_truthy(xae_proper_list_p(d)) and
                pairp(tail(d)) and
                symbolp(head(tail(d))) and
                (not (head(tail(d)) is None)))
            else None
        )
        if ((rec is None) or (not pairp(tail(tail(d))))):
            return xae_t15r_chk_mp_sigs(tail(dfs), trec, tname, disp, submap, btp, smap)
        else:
            mlow = al_at(rec, 0)
            ttps = xae_t15r_str_set(xae_t15_trec_tps(trec), {})
            after = tail(tail(tail(d)))
            xae_t15r_chk_mp_params(nth(2, d), al_at(rec, 1), mlow, tname, disp, ttps, submap, btp, smap)
            if (al_truthy(xae_return_arrow_p(after)) and pairp(tail(after))):
                xae_t15r_chk_mp_one(head(xae_split_ret_refinement(head(tail(after)), smap, btp)), head(xae_split_ret_refinement(al_at(rec, 2), smap, ttps)), ("method " + mlow), "must return", tname, disp, ttps, submap, btp, smap, True)
            else:
                True
            return xae_t15r_chk_mp_sigs(tail(dfs), trec, tname, disp, submap, btp, smap)

# Checks impl parameters `ps` against trait parameter signatures `sigs` position by position.
# local
def xae_t15r_chk_mp_params(ps, sigs, mlow: str, tname: str, disp: str, ttps, submap, btp, smap) -> bool:
    if ((not pairp(ps)) or (not pairp(sigs))):
        return True
    elif (not (pairp(head(ps)) and
        symbolp(head(head(ps))) and
        pairp(tail(head(ps))) and
        pairp(head(sigs)) and
        pairp(tail(head(sigs))))):
        return xae_t15r_chk_mp_params(tail(ps), tail(sigs), mlow, tname, disp, ttps, submap, btp, smap)
    else:
        xae_t15r_chk_mp_one(head(tail(head(ps))), head(tail(head(sigs))), ("parameter " + string_downcase(str(head(head(ps)))) + " of method " + mlow), "must have type", tname, disp, ttps, submap, btp, smap, None)
        return xae_t15r_chk_mp_params(tail(ps), tail(sigs), mlow, tname, disp, ttps, submap, btp, smap)

# Compares one impl signature type with the instantiated trait type (effect arguments covariant, as for N = 1).
# local
def xae_t15r_chk_mp_one(actual, expected, pre: str, verb: str, tname: str, disp: str, ttps, submap, btp, smap, is_ret: bool) -> bool:
    if (al_truthy(xae_t15_has_open_ty_p(expected, {}, smap)) or
        (not al_truthy(xae_type_tree_proper_p([actual]))) or
        (not al_truthy(xae_type_tree_proper_p([expected])))):
        return True
    else:
        want = xae_impl_sig_type(
            xae_t15_subst_many(
                xae_expand_type(xae_t15r_strip_refine(expected, smap, ttps), smap, ttps, {}, {}),
                submap
            ),
            smap,
            btp
        )
        got = xae_impl_sig_type(xae_t15r_strip_refine(actual, smap, btp), smap, btp)
        if al_truthy((xae_ty_flows_p(got, want, smap) if al_truthy(is_ret) else xae_ty_flows_p(want, got, smap))):
            return True
        else:
            return xae_raise(("Impl error: " + pre + " of trait " + tname + " for " + disp + " " + verb + " " + xae_format_sexp(want)))

# Base type of an inline refinement type `(T v pred)` (the refinement is a contract, not part of the signature the
# impl checks compare, as the compiler's refinement desugaring leaves it); any other type is returned unchanged.
def xae_t15r_strip_refine(ty, smap, tpset):
    if al_truthy(xae_t12_refine_p(ty, smap, tpset)):
        return head(ty)
    else:
        return ty

