# [Alien pure view (python) | 158 fns, 0 structs | 0 effectful]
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

# Return true when a lowercased name (without leading `!`) is an FBIP unique container base type.
def xar_t18b_fbip_base_p(nm: str) -> bool:
    return al_or(
        xar_str_eq2(nm, "vec", "map"),
        lambda: al_or(
            xar_str_eq2(nm, "record", "strbuf"),
            lambda: al_or(
                xar_str_eq2(nm, "i64-vec", "f64-vec"),
                lambda: al_or(xar_str_eq2(nm, "f32-vec", "i32-vec"), lambda: xar_str_eq2(nm, "u8-vec", "pvec"))
            )
        )
    )

# Return true when `x` is an effect symbol (`!pure`, `!cap`, or `!e`), excluding `!`-prefixed FBIP types.
def xar_t18b_eff_sym_p(x) -> bool:
    return (
        (
            (
                lambda s:
                    (
                        al_bool((al_len(s) > 1)) and
                        (
                            al_bool(al_num_eq(al_at(s, 0), 33)) and
                            al_bool((not al_truthy(xar_t18b_fbip_base_p(al_sub(s, 1, al_len(s))))))
                        )
                    )
            )(string_downcase(str(x)))
            if (not (x is None))
            else None
        )
        if symbolp(x)
        else None
    )

# Return true when `x` is a trait/impl/constraint effect argument: `!e`, `!pure`, `!cap`, or `(!cap ...)`.
def xar_t18b_eff_arg_p(x) -> bool:
    return al_or(
        xar_t18b_eff_sym_p(x),
        lambda: (
            (xar_all_p(x, xar_t18b_eff_sym_p) if al_truthy(xar_proper_list_p(x)) else None)
            if pairp(x)
            else None
        )
    )

# Remove all effect arguments from a trait target, supertrait, or constraint argument list.
def xar_t18b_strip_eff_args(xs):
    return xar_filter(xs, (lambda x: al_bool((not al_truthy(xar_t18b_eff_arg_p(x))))))

# Recognize a parameterized impl parameter list, including T18B `!e` effect vars and `:where` tails.
def xar_t18b_impl_cons_shape_p(x) -> bool:
    return (
        (xar_t18b_impl_cons_tail_p(x) if al_truthy(xar_proper_list_p(x)) else None)
        if pairp(x)
        else None
    )

# Walk a parameterized impl header list, validating bare params, shorthand groups, and an optional `:where` tail.
# local
def xar_t18b_impl_cons_tail_p(xs) -> bool:
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    elif al_eq(head(xs), sym(":where")):
        return (
            xar_all_p(
                tail(xs),
                (lambda c: (
                    ((symbolp(head(c)) and pairp(tail(c))) if al_truthy(xar_proper_list_p(c)) else None)
                    if pairp(c)
                    else None
                ))
            )
            if pairp(tail(xs))
            else None
        )
    elif (symbolp(head(xs)) and (not al_truthy(xar_t15_keyword_p(head(xs))))):
        return xar_t18b_impl_cons_tail_p(tail(xs))
    elif (pairp(head(xs)) and
        al_truthy(xar_proper_list_p(head(xs))) and
        symbolp(head(head(xs))) and
        al_truthy(xar_all_syms_p(tail(head(xs))))):
        return xar_t18b_impl_cons_tail_p(tail(xs))
    else:
        return None

# Extract normalized non-effect type parameters from a parameterized impl header, stopping at `:where`.
def xar_t18b_impl_params(f):
    if (not al_truthy(xar_t15_param_impl_p(f))):
        return None
    else:
        return xar_t18b_impl_params_loop(head(tail(f)), None)

# Collect normalized `(var Trait...)` impl type-parameter entries while skipping `!e` and stopping at `:where`.
# local
def xar_t18b_impl_params_loop(xs, acc):
    if (not pairp(xs)):
        return reverse(acc)
    elif al_eq(head(xs), sym(":where")):
        return reverse(acc)
    elif al_truthy(xar_t18b_eff_sym_p(head(xs))):
        return xar_t18b_impl_params_loop(tail(xs), acc)
    else:
        return xar_t18b_impl_params_loop(tail(xs), cons((head(xs) if pairp(head(xs)) else [head(xs)]), acc))

# Recognize a `(dyn <spec>)` existential type expression.
def xar_t18b_dyn_type_p(ty) -> bool:
    return (
        (
            (
                symbolp(head(ty)) and
                (
                    al_equal(string_downcase(str(head(ty))), "dyn") and
                    (pairp(tail(ty)) and al_bool((tail(tail(ty)) is None)))
                )
            )
            if al_truthy(xar_proper_list_p(ty))
            else None
        )
        if pairp(ty)
        else None
    )

# Recognize a `(pack-dyn <spec> <expr>)` existential coercion form.
def xar_t18b_pack_dyn_p(e) -> bool:
    return (
        (
            (
                symbolp(head(e)) and
                (
                    al_equal(string_downcase(str(head(e))), "pack-dyn") and
                    (pairp(tail(e)) and (pairp(tail(tail(e))) and al_bool((tail(tail(tail(e))) is None))))
                )
            )
            if al_truthy(xar_proper_list_p(e))
            else None
        )
        if pairp(e)
        else None
    )

# Recognize renderer-internal T18B `dyn` pack and call markers.
def xar_t18b_dyn_form_p(h: str) -> bool:
    return xar_str_eq2(h, "__xar_t18b_dyn_pack", "__xar_t18b_dyn_call")

# Return the inferred Alien type carried by a `__xar_t18b_dyn_pack` or `__xar_t18b_dyn_call` marker.
def xar_t18b_marker_ty(e):
    if (pairp(e) and symbolp(head(e)) and pairp(tail(e)) and pairp(head(tail(e)))):
        hn = str(head(e))
        meta = head(tail(e))
        if al_equal(hn, "__xar_t18b_dyn_pack"):
            return nth(3, meta)
        elif al_equal(hn, "__xar_t18b_dyn_call"):
            return nth(4, meta)
        else:
            return None
    else:
        return None

# Walk child expressions of a `__xar_t18b_dyn_pack` or `__xar_t18b_dyn_call` inside `xar-t15-expr`.
def xar_t18b_walk_t15_dyn(x, walk_fn):
    return (cons(head(x), cons(head(tail(x)), xar_map_list(tail(tail(x)), walk_fn))), xar_t18b_marker_ty(x))

# Recognize an associated-type binding `(= (Assoc) T)` inside a `dyn` spec.
# local
def xar_t18b_dyn_assoc_p(x) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (symbolp(caar(tail(x))) and al_bool((tail(head(tail(x))) is None)))
                            if al_truthy(xar_proper_list_p(head(tail(x))))
                            else None
                        )
                        if pairp(head(tail(x)))
                        else None
                    )
                    if al_num_eq(xar_proper_list_len(x), 3)
                    else None
                )
                if al_eq(head(x), sym("="))
                else None
            )
            if al_truthy(xar_proper_list_p(x))
            else None
        )
        if pairp(x)
        else None
    )

# Check whether an effect argument list contains the forbidden `!dyn` capability.
# local
def xar_t18b_has_bang_dyn_p(e) -> bool:
    if symbolp(e):
        return al_equal(string_downcase(str(e)), "!dyn")
    elif pairp(e):
        return al_or(xar_t18b_has_bang_dyn_p(head(e)), lambda: xar_t18b_has_bang_dyn_p(tail(e)))
    else:
        return None

# Partition trailing items of `(Trait E ... (= (Assoc) T) ...)` into effect args and assoc bindings.
# local
def xar_t18b_parse_dyn_items(xs, effs, assocs):
    if (xs is None):
        return (True, reverse(effs), reverse(assocs), "")
    elif al_truthy(xar_t18b_dyn_assoc_p(head(xs))):
        a = head(xs)
        return xar_t18b_parse_dyn_items(tail(xs), effs, cons(cons(caar(tail(a)), nth(2, a)), assocs))
    elif al_truthy(xar_t18b_eff_arg_p(head(xs))):
        if al_truthy(xar_t18b_has_bang_dyn_p(head(xs))):
            return (None, None, None, "!dyn is not a valid effect argument")
        else:
            return xar_t18b_parse_dyn_items(tail(xs), cons(head(xs), effs), assocs)
    else:
        return (None, None, None, ("invalid dyn argument " + format_sexp(head(xs))))

# Parse a `dyn-spec` (`Trait` or `(Trait E ... (= (Assoc) T) ...)`) into `(values ok trait-sym effs assocs err)`.
def xar_t18b_parse_dyn_spec(spec):
    if (symbolp(spec) and (not (spec is None)) and (not al_eq(spec, True))):
        return (True, spec, None, None, "")
    elif (pairp(spec) and
        al_truthy(xar_proper_list_p(spec)) and
        symbolp(head(spec)) and
        (not (head(spec) is None))):
        ok, effs, assocs, err = xar_t18b_parse_dyn_items(tail(spec), None, None)
        return (ok, head(spec), effs, assocs, err)
    else:
        return (None, None, None, None, ("malformed dyn spec " + format_sexp(spec)))

# Build a lowercased `assoc-name -> type` lookup map from parsed `dyn` associated-type bindings.
def xar_t18b_assoc_bind_map(assocs, acc):
    if (not pairp(assocs)):
        return acc
    else:
        return xar_t18b_assoc_bind_map(tail(assocs), map_put(acc, string_downcase(str(head(head(assocs)))), tail(head(assocs))))

# Return the list of erased effect-parameter symbols recorded on a trait form, or `nil`.
def xar_t18b_trait_effs(f):
    if (not (pairp(f) and pairp(tail(tail(f))))):
        return None
    else:
        hit = head(xar_filter(
            tail(tail(f)),
            (lambda x: (pairp(x) and (symbolp(head(x)) and al_equal(str(head(x)), ":alien-eff-params"))))
        ))
        if (hit is None):
            return None
        else:
            return tail(hit)

# Format a sanitized single-line effect-parameter comment for a trait declaration, or `""` when none were erased.
def xar_t18b_trait_eff_comment(f, pfx: str) -> str:
    es = xar_t18b_trait_effs(f)
    if (es is None):
        return ""
    else:
        raw = string_join(xar_map_list(es, (lambda e: str(e))), " ")
        is_blk = al_equal(pfx, " * ")
        return (pfx + "Effects: " + xar_cpp_sanitize_comment(raw, is_blk) + "\n")

# Return true when a trait form was marked `(:alien-t18b-dyn)` by the T18B pre-pass.
def xar_t18b_trait_is_dyn_p(f) -> bool:
    return (
        pairp(f) and
        (
            pairp(tail(tail(f))) and
            al_bool((not (head(xar_filter(
                tail(tail(f)),
                (lambda x: (pairp(x) and (symbolp(head(x)) and al_equal(str(head(x)), ":alien-t18b-dyn"))))
            )) is None)))
        )
    )

# Return true when a trait form resolved via `tkey` in `stbl` is marked `(:alien-t18b-dyn)`.
def xar_t18b_tkey_is_dyn_p(tkey: str, stbl) -> bool:
    tf = xar_trait_form_of(tkey, stbl)
    return (xar_t18b_trait_is_dyn_p(tf) if (not (tf is None)) else None)

# Return true when a raw method name in `env`/`stbl` belongs to a dyn-used trait.
def xar_t18b_method_is_dyn_p(raw: str, env, stbl) -> bool:
    if (stbl is None):
        return None
    else:
        tl, _mlow = xar_method_trait_in(raw, env, stbl)
        return (xar_t18b_tkey_is_dyn_p(tl, stbl) if (not (tl is None)) else None)

# Collect all methods of trait `tkey` and its transitive supertraits in canonical DFS pre-order
# (first-visit deduplication per Design Section 4.3), returning `((owner-tkey . method-decl) ...)`.
def xar_t18b_dyn_all_methods(tkey: str, stbl):
    ms, _seen = xar_t18b_dyn_methods_dfs(tkey, stbl, {}, None)
    return reverse(ms)

# Recursive DFS pre-order collector over a trait and its `:super` headers using `stbl`.
# local
def xar_t18b_dyn_methods_dfs(tkey: str, stbl, seen, acc):
    if ((tkey is None) or (tkey in seen)):
        return (acc, seen)
    else:
        tf = xar_trait_form_of(tkey, stbl)
        if (tf is None):
            return (acc, map_put(seen, tkey, True))
        else:
            seen1 = map_put(seen, tkey, True)
            acc1 = xar_t18b_add_owner_methods(tkey, xar_trait_methods(tf), acc)
            skeys = xar_map_list(
                xar_trait_super_raws(tf),
                (lambda r: xar_t18b_resolve_key_in_mod(r, xar_key_mod(tkey), stbl))
            )
            return xar_t18b_dyn_methods_supers(skeys, stbl, seen1, acc1)

# Prepend `(owner-tkey . method-decl)` pairs onto `acc` in declaration order.
# local
def xar_t18b_add_owner_methods(tkey: str, ms, acc):
    if (ms is None):
        return acc
    else:
        return xar_t18b_add_owner_methods(tkey, tail(ms), cons(cons(tkey, head(ms)), acc))

# Visit supertrait keys left-to-right for `xar-t18b-dyn-methods-dfs`.
# local
def xar_t18b_dyn_methods_supers(skeys, stbl, seen, acc):
    if (skeys is None):
        return (acc, seen)
    else:
        acc1, seen1 = xar_t18b_dyn_methods_dfs(head(skeys), stbl, seen, acc)
        return xar_t18b_dyn_methods_supers(tail(skeys), stbl, seen1, acc1)

# Resolve a supertrait name relative to `tmod` in `stbl`.
# local
def xar_t18b_resolve_key_in_mod(raw: str, tmod, stbl) -> str:
    low = string_downcase(raw)
    if (bytes_find_byte(low, 0, 47) >= 0):
        return low
    elif ((not (tmod is None)) and (not (xar_trait_form_of((tmod + "/" + low), stbl) is None))):
        return (tmod + "/" + low)
    else:
        return low

# Fast AST scan returning true when `forms` contains any T18B trait effect, impl effect, `:where` effect,
# `(dyn ...)`, or `(pack-dyn ...)` construct.
def xar_t18b_active_p(todo) -> bool:
    if (not pairp(todo)):
        return None
    else:
        x = head(todo)
        rest = tail(todo)
        if (not pairp(x)):
            return xar_t18b_active_p(rest)
        elif (symbolp(head(x)) and al_truthy(xar_str_eq2(str(head(x)), "quote", "quasiquote"))):
            return xar_t18b_active_p(rest)
        elif (al_truthy(xar_t18b_dyn_type_p(x)) or al_truthy(xar_t18b_pack_dyn_p(x))):
            return True
        elif (al_truthy(xar_trait_form_p(x)) and al_truthy(xar_t18b_trait_has_eff_p(x))):
            return True
        elif (al_truthy(xar_impl_form_p(x)) and al_truthy(xar_t18b_impl_has_eff_p(x))):
            return True
        elif (symbolp(head(x)) and
            al_truthy(xar_t15_def_head_p(head(x))) and
            pairp(tail(x)) and
            al_truthy(xar_t18b_hdr_has_where_eff_p(head(tail(x))))):
            return True
        else:
            return xar_t18b_active_p(xar_push_list_rev(x, rest))

# Check whether a trait header or `:super` spec carries any effect parameter or effect argument.
# local
def xar_t18b_trait_has_eff_p(f) -> bool:
    return al_or(
        (xar_t18b_any_p(tail(head(tail(f))), xar_t18b_eff_sym_p) if pairp(head(tail(f))) else None),
        lambda: xar_t18b_any_p(xar_trait_supers(f), (lambda s: (xar_t18b_any_p(tail(s), xar_t18b_eff_arg_p) if pairp(s) else None)))
    )

# Check whether any list element satisfies predicate `pred`.
# local
def xar_t18b_any_p(xs, pred) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(pred(head(xs))):
        return True
    else:
        return xar_t18b_any_p(tail(xs), pred)

# Check whether an impl form carries effect parameters, `:where`, or target effect arguments.
# local
def xar_t18b_impl_has_eff_p(f) -> bool:
    return al_or(
        xar_t18b_any_p(xar_t15_impl_types(f), xar_t18b_eff_arg_p),
        lambda: (
            xar_t18b_any_p(head(tail(f)), (lambda p: (True if al_eq(p, sym(":where")) else xar_t18b_eff_sym_p(p))))
            if al_truthy(xar_t15_param_impl_p(f))
            else None
        )
    )

# Check whether a `def` header's `:where` tail carries any effect argument.
# local
def xar_t18b_hdr_has_where_eff_p(hdr) -> bool:
    cs = xar_t15_where(hdr)
    return (
        xar_t18b_any_p(cs, (lambda c: (
            (xar_t18b_any_p(tail(c), xar_t18b_eff_arg_p) if (not al_eq(head(c), sym("="))) else None)
            if pairp(c)
            else None
        )))
        if (not (cs is None))
        else None
    )

# Attach lexical module scope to a raw declaration name unless already slash-qualified.
# local
def xar_t18b_scope_key(scope: str, raw: str) -> str:
    low = string_downcase(raw)
    if (al_equal(scope, "") or (bytes_find_byte(low, 0, 47) >= 0)):
        return low
    else:
        return (scope + "/" + low)

# Resolve a trait name within `scope` against an indexed trait map `tmap`.
# local
def xar_t18b_resolve_tkey(raw: str, scope: str, tmap) -> str:
    low = string_downcase(raw)
    loc = (low if al_equal(scope, "") else (scope + "/" + low))
    if (bytes_find_byte(low, 0, 47) >= 0):
        return low
    elif (loc in tmap):
        return loc
    else:
        return low

# Index every `trait` form in `forms` (including inside inline modules) by canonical scope key.
# local
def xar_t18b_index_traits(forms, scope: str, acc):
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            al_equal(str(head(f)), "module") and
            pairp(tail(f)) and
            symbolp(head(tail(f)))):
            return xar_t18b_index_traits(tail(forms), scope, xar_t18b_index_traits(tail(tail(f)), xar_t18b_scope_key(scope, str(head(tail(f)))), acc))
        elif al_truthy(xar_trait_form_p(f)):
            traw, _tv = xar_trait_hdr(f)
            return xar_t18b_index_traits(tail(forms), scope, map_put(acc, xar_t18b_scope_key(scope, traw), f))
        else:
            return xar_t18b_index_traits(tail(forms), scope, acc)

# Value type parameters of a trait header (with effect parameters removed).
# local
def xar_t18b_trait_vparams(tf):
    if pairp(head(tail(tf))):
        return xar_filter(tail(head(tail(tf))), (lambda p: al_bool((not al_truthy(xar_t18b_eff_sym_p(p))))))
    else:
        return None

# Effect parameter symbols of a trait header.
# local
def xar_t18b_trait_eparams(tf):
    if pairp(head(tail(tf))):
        return xar_filter(tail(head(tail(tf))), xar_t18b_eff_sym_p)
    else:
        return None

# True when trait `tf` stays a Wave-T15 trait after effect erasure (>= 2 value params or >= 1 associated type).
# local
def xar_t18b_trait_is_t15_p(tf) -> bool:
    return (
        al_bool((not (tf is None))) and
        (pairp(tail(xar_t18b_trait_vparams(tf))) or pairp(xar_t15_assocs(tf)))
    )

# Check whether raw type expression `ty` mentions lowercased symbol `tv` outside associated-type projections in `aset`.
# local
def xar_t18b_ty_mentions_p(ty, tv: str, aset) -> bool:
    if symbolp(ty):
        _b, nm = xar_strip_bang(string_downcase(str(ty)))
        return al_equal(nm, tv)
    elif (pairp(ty) and
        symbolp(head(ty)) and
        (not (aset is None)) and
        (string_downcase(str(head(ty))) in aset)):
        return None
    elif pairp(ty):
        return al_or(
            xar_t18b_ty_mentions_p(head(ty), tv, aset),
            lambda: xar_t18b_ty_mentions_p(tail(ty), tv, aset)
        )
    else:
        return None

# Check object safety rules O2 and O3 on each method of trait `tf` with Self variable `tv` and assoc set `aset`.
# local
def xar_t18b_chk_methods_safe(ms, tv: str, aset) -> str:
    if (not pairp(ms)):
        return ""
    else:
        d = head(ms)
        mraw, params, has_ret, ret = xar_trait_method_parts(d)
        if (not pairp(params)):
            return ("method " + mraw + " does not take Self as its first parameter")
        else:
            _p0, ht0, ty0 = xar_split_typed_item(head(params))
            if (not (al_truthy(ht0) and symbolp(ty0) and al_equal(string_downcase(str(ty0)), tv))):
                return ("method " + mraw + " does not take Self as its first parameter")
            elif al_truthy(xar_t18b_any_p(tail(params), (lambda p: (
                lambda _pn, htp, typ:
                    (xar_t18b_ty_mentions_p(typ, tv, aset) if al_truthy(htp) else None)
            )(*(xar_split_typed_item(p)))))):
                return ("method " + mraw + " mentions Self outside its receiver")
            elif (al_truthy(has_ret) and al_truthy(xar_t18b_ty_mentions_p(ret, tv, aset))):
                return ("method " + mraw + " mentions Self outside its receiver")
            else:
                return xar_t18b_chk_methods_safe(tail(ms), tv, aset)

# Validate object safety (O1-O4) for trait `tkey` and its transitive supertraits; returns `""` on ok or error reason.
# local
def xar_t18b_chk_obj_safe(tkey: str, tmap, seen) -> str:
    if (tkey in seen):
        return ""
    else:
        tf = tmap.get(tkey)
        if (tf is None):
            return ""
        else:
            vps = xar_t18b_trait_vparams(tf)
            if (not (pairp(vps) and (tail(vps) is None))):
                return ("it has " + str(xar_proper_list_len(vps)) + " type parameters (dyn needs exactly one)")
            else:
                tv = string_downcase(str(head(vps)))
                as_ = xar_t18b_trait_all_assocs(tkey, tmap, {}, None)
                aset = xar_tparam_strs_to_set(xar_map_list(as_, (lambda a: string_downcase(str(a)))), {})
                merr = xar_t18b_chk_methods_safe(xar_trait_methods(tf), tv, aset)
                if (al_len(merr) > 0):
                    return merr
                else:
                    return xar_t18b_chk_supers_safe(xar_trait_super_raws(tf), al_or(xar_key_mod(tkey), lambda: ""), tmap, map_put(seen, tkey, True))

# Validate object safety on every supertrait in `raws`.
# local
def xar_t18b_chk_supers_safe(raws, scope: str, tmap, seen) -> str:
    if (not pairp(raws)):
        return ""
    else:
        sk = xar_t18b_resolve_tkey(head(raws), scope, tmap)
        err = xar_t18b_chk_obj_safe(sk, tmap, seen)
        if (al_len(err) > 0):
            return ("supertrait " + head(raws) + " is not object safe (" + err + ")")
        else:
            return xar_t18b_chk_supers_safe(tail(raws), scope, tmap, seen)

# Collect all associated-type names declared on `tkey` and its transitive supertraits.
# local
def xar_t18b_trait_all_assocs(tkey: str, tmap, seen, acc):
    if (tkey in seen):
        return acc
    else:
        tf = tmap.get(tkey)
        if (tf is None):
            return acc
        else:
            seen1 = map_put(seen, tkey, True)
            acc1 = xar_rev_append(xar_map_list(xar_t15_assocs(tf), (lambda a: head(tail(a)))), acc)
            scope = al_or(xar_key_mod(tkey), lambda: "")
            return xar_t18b_trait_all_assocs_supers(xar_trait_super_raws(tf), scope, tmap, seen1, acc1)

# Accumulate associated types across supertrait names.
# local
def xar_t18b_trait_all_assocs_supers(raws, scope: str, tmap, seen, acc):
    if (not pairp(raws)):
        return acc
    else:
        sk = xar_t18b_resolve_tkey(head(raws), scope, tmap)
        return xar_t18b_trait_all_assocs_supers(tail(raws), scope, tmap, seen, xar_t18b_trait_all_assocs(sk, tmap, seen, acc))

# Mark `tkey` and all its transitive supertraits in `dset` as dyn-used.
# local
def xar_t18b_mark_dyn_closure(tkey: str, tmap, dset):
    if (tkey in dset):
        return dset
    else:
        tf = tmap.get(tkey)
        dset1 = map_put(dset, tkey, True)
        if (tf is None):
            return dset1
        else:
            return xar_t18b_mark_dyn_supers(xar_trait_super_raws(tf), al_or(xar_key_mod(tkey), lambda: ""), tmap, dset1)

# Mark every supertrait in `raws` as dyn-used.
# local
def xar_t18b_mark_dyn_supers(raws, scope: str, tmap, dset):
    if (not pairp(raws)):
        return dset
    else:
        return xar_t18b_mark_dyn_supers(tail(raws), scope, tmap, xar_t18b_mark_dyn_closure(xar_t18b_resolve_tkey(head(raws), scope, tmap), tmap, dset))

# Validate one `dyn-spec` and register its trait (and supertraits) in `dset`. As in the compiler, a `(dyn X)` list
# whose `X` names no declared trait (a binding of a variable named `dyn`) is not a dyn type and is skipped.
# local
def xar_t18b_validate_dyn_spec(spec, scope: str, lang: str, tmap, dset):
    ok, tsym, _effs, assocs, err = xar_t18b_parse_dyn_spec(spec)
    if ((not al_truthy(ok)) or (not (xar_t18b_resolve_tkey(str(tsym), scope, tmap) in tmap))):
        return dset
    else:
        tkey = xar_t18b_resolve_tkey(str(tsym), scope, tmap)
        oerr = xar_t18b_chk_obj_safe(tkey, tmap, {})
        if (al_len(oerr) > 0):
            raise RuntimeError(("render: (dyn " + str(tsym) + ") is not supported in " + lang + ": trait " + str(tsym) + " is not object safe (" + oerr + ")"))
        else:
            all_as = xar_t18b_trait_all_assocs(tkey, tmap, {}, None)
            bmap = xar_t18b_assoc_bind_map(assocs, {})
            miss = xar_filter(all_as, (lambda a: al_bool((not (string_downcase(str(a)) in bmap)))))
            if pairp(miss):
                raise RuntimeError(("render: (dyn " + str(tsym) + ") is not supported in " + lang + ": must bind associated type " + str(head(miss))))
            else:
                return xar_t18b_mark_dyn_closure(tkey, tmap, dset)

# Scan `forms` for all `(dyn ...)` and `(pack-dyn ...)` sites, validating object safety and building `dset`.
# local
def xar_t18b_collect_dyn_traits(forms, scope: str, lang: str, tmap, dset):
    if (not pairp(forms)):
        return dset
    else:
        x = head(forms)
        rest = tail(forms)
        if (not pairp(x)):
            return xar_t18b_collect_dyn_traits(rest, scope, lang, tmap, dset)
        elif (symbolp(head(x)) and al_truthy(xar_str_eq2(str(head(x)), "quote", "quasiquote"))):
            return xar_t18b_collect_dyn_traits(rest, scope, lang, tmap, dset)
        elif (symbolp(head(x)) and
            al_equal(str(head(x)), "module") and
            pairp(tail(x)) and
            symbolp(head(tail(x)))):
            return xar_t18b_collect_dyn_traits(rest, scope, lang, tmap, xar_t18b_collect_dyn_traits(tail(tail(x)), xar_t18b_scope_key(scope, str(head(tail(x)))), lang, tmap, dset))
        elif al_truthy(xar_t18b_dyn_type_p(x)):
            return xar_t18b_collect_dyn_traits(rest, scope, lang, tmap, xar_t18b_validate_dyn_spec(head(tail(x)), scope, lang, tmap, dset))
        elif al_truthy(xar_t18b_pack_dyn_p(x)):
            d1 = xar_t18b_validate_dyn_spec(head(tail(x)), scope, lang, tmap, dset)
            return xar_t18b_collect_dyn_traits(cons(nth(2, x), rest), scope, lang, tmap, d1)
        else:
            return xar_t18b_collect_dyn_traits(xar_push_list_rev(x, rest), scope, lang, tmap, dset)

# Remove erased effect variables in `evset` from a function's capability/effect clause, keeping concrete caps.
# local
def xar_t18b_strip_evset_from_cap(c0, evset):
    if symbolp(c0):
        if (string_downcase(str(c0)) in evset):
            return (None, None)
        else:
            return (True, c0)
    elif (pairp(c0) and al_truthy(xar_proper_list_p(c0))):
        kept = xar_filter(c0, (lambda x: al_bool((not (symbolp(x) and (string_downcase(str(x)) in evset))))))
        if (kept is None):
            return (None, None)
        elif (tail(kept) is None):
            return (True, head(kept))
        else:
            return (True, kept)
    else:
        return (True, c0)

# Strip erased trait/impl effect variables `evset` from a `def` form's header capability clause.
# local
def xar_t18b_erase_def_effvars(d, evset):
    if ((evset is None) or
        (not (pairp(d) and al_truthy(xar_t15_def_head_p(head(d))) and pairp(tail(tail(d)))))):
        return d
    else:
        rest = tail(tail(tail(d)))
        has_ret = (
            (
                (pairp(tail(rest)) if al_truthy(xar_str_eq2(str(head(rest)), "->", "|->|")) else None)
                if symbolp(head(rest))
                else None
            )
            if pairp(rest)
            else None
        )
        after = (tail(tail(rest)) if al_truthy(has_ret) else rest)
        if (pairp(after) and al_truthy(xar_cap_spec_valid_ev_p(head(after), evset))):
            keep, nc = xar_t18b_strip_evset_from_cap(head(after), evset)
            tail_2 = (cons(nc, tail(after)) if al_truthy(keep) else tail(after))
            nrest = (cons(head(rest), cons(head(tail(rest)), tail_2)) if al_truthy(has_ret) else tail_2)
            return cons(head(d), cons(head(tail(d)), cons(nth(2, d), nrest)))
        else:
            return d

# Erase effect arguments from one `:super` specification (single header or list of headers).
# local
def xar_t18b_erase_super_spec(sp):
    if (pairp(sp) and symbolp(head(sp))):
        return cons(head(sp), xar_t18b_strip_eff_args(tail(sp)))
    elif (pairp(sp) and al_truthy(xar_proper_list_p(sp))):
        return xar_map_list(
            sp,
            (lambda h: (cons(head(h), xar_t18b_strip_eff_args(tail(h))) if (pairp(h) and symbolp(head(h))) else h))
        )
    else:
        return sp

# Rewrite trait body entries: strip effect args from `:super` and strip trait effect vars from method clauses.
# local
def xar_t18b_erase_trait_body(xs, evset, acc):
    if (not pairp(xs)):
        return reverse(acc)
    elif (symbolp(head(xs)) and al_equal(string_downcase(str(head(xs))), ":super") and pairp(tail(xs))):
        return xar_t18b_erase_trait_body(tail(tail(xs)), evset, cons(xar_t18b_erase_super_spec(head(tail(xs))), cons(head(xs), acc)))
    elif (pairp(head(xs)) and
        al_truthy(xar_t15_def_head_p(head(head(xs)))) and
        pairp(tail(tail(head(xs))))):
        return xar_t18b_erase_trait_body(tail(xs), evset, cons(xar_t18b_erase_def_effvars(head(xs), evset), acc))
    else:
        return xar_t18b_erase_trait_body(tail(xs), evset, cons(head(xs), acc))

# Rewrite a trait declaration: erase header effect params, record `(:alien-eff-params ...)` and `(:alien-t18b-dyn)`.
# local
def xar_t18b_erase_trait(f, scope: str, dset):
    traw, _tv = xar_trait_hdr(f)
    tkey = xar_t18b_scope_key(scope, traw)
    vps = xar_t18b_trait_vparams(f)
    eps = xar_t18b_trait_eparams(f)
    evset = (
        None
        if (eps is None)
        else xar_tparam_strs_to_set(xar_map_list(eps, (lambda e: string_downcase(str(e)))), {})
    )
    nhdr = (cons(head(head(tail(f))), vps) if pairp(head(tail(f))) else head(tail(f)))
    nbody0 = xar_t18b_erase_trait_body(tail(tail(f)), evset, None)
    nbody1 = (
        nbody0
        if (eps is None)
        else xar_append_fast(nbody0, [cons(string_to_symbol(":alien-eff-params"), eps)])
    )
    nbody = (xar_append_fast(nbody1, [[string_to_symbol(":alien-t18b-dyn")]]) if (tkey in dset) else nbody1)
    return cons(head(f), cons(nhdr, nbody))

# Split a list at `:where` into `(values before after-where)`.
# local
def xar_t18b_split_where(xs, acc):
    if (not pairp(xs)):
        return (reverse(acc), None)
    elif al_eq(head(xs), sym(":where")):
        return (reverse(acc), tail(xs))
    else:
        return xar_t18b_split_where(tail(xs), cons(head(xs), acc))

# Erase effect arguments from every non-equality constraint in a `:where` list.
# local
def xar_t18b_erase_where(cs):
    return xar_map_list(
        cs,
        (lambda c: (
            cons(head(c), xar_t18b_strip_eff_args(tail(c)))
            if (pairp(c) and symbolp(head(c)) and (not al_eq(head(c), sym("="))))
            else c
        ))
    )

# Check whether a single erased `:where` constraint `(Trait v)` can fold into shorthand on a declared param `v`.
# local
def xar_t18b_foldable_unary_c_p(c, pset, scope: str, tmap, allow_t15) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    allow_t15
                                    if al_truthy(allow_t15)
                                    else (
                                        lambda tf:
                                            al_bool((not al_truthy(xar_t18b_trait_is_t15_p(tf))))
                                    )(tmap.get(xar_t18b_resolve_tkey(str(head(c)), scope, tmap)))
                                )
                                if (string_downcase(str(head(tail(c)))) in pset)
                                else None
                            )
                            if symbolp(head(tail(c)))
                            else None
                        )
                        if (tail(tail(c)) is None)
                        else None
                    )
                    if pairp(tail(c))
                    else None
                )
                if (not al_eq(head(c), sym("=")))
                else None
            )
            if symbolp(head(c))
            else None
        )
        if pairp(c)
        else None
    )

# Add trait `tr` to parameter `v`'s shorthand constraint list in `ps`.
# local
def xar_t18b_add_shorthand_c(ps, vlow: str, tr):
    return xar_map_list(
        ps,
        (lambda p: (
            lambda pn:
                (
                    lambda cur:
                        (xar_append_fast(cur, [tr]) if al_equal(pn, vlow) else p)
                )((p if pairp(p) else [p]))
        )(xar_tparam_elt_name(p)))
    )

# Fold every unary `:where` constraint in `cs` onto the matching parameter in `ps`.
# local
def xar_t18b_fold_where_into_params(ps, cs):
    if (not pairp(cs)):
        return ps
    else:
        c = head(cs)
        return xar_t18b_fold_where_into_params(xar_t18b_add_shorthand_c(ps, string_downcase(str(head(tail(c)))), head(c)), tail(cs))

# Rewrite a generic `def` header: erase effect arguments from `:where`, folding pure-unary non-T15 constraints into shorthand.
# local
def xar_t18b_erase_def_hdr(hdr, scope: str, tmap):
    if (not pairp(hdr)):
        return hdr
    else:
        ps0, cs0 = xar_t18b_split_where(tail(hdr), None)
        if (cs0 is None):
            return hdr
        else:
            cs = xar_t18b_erase_where(cs0)
            vsyms = xar_filter(ps0, (lambda p: al_bool((not al_truthy(xar_t18b_eff_sym_p(p))))))
            pset = xar_tparam_strs_to_set(xar_map_list(vsyms, xar_tparam_elt_name), {})
            can_fold = xar_all_p(cs, (lambda c: xar_t18b_foldable_unary_c_p(c, pset, scope, tmap, None)))
            if al_truthy(can_fold):
                return cons(head(hdr), xar_t18b_fold_where_into_params(ps0, cs))
            else:
                return cons(head(hdr), xar_append_fast(ps0, cons(sym(":where"), cs)))

# Rewrite an `impl` declaration: strip target effect args, fold parameterized impl `:where`, strip impl effect vars from members.
# local
def xar_t18b_erase_impl(f, scope: str, lang: str, tmap):
    is_param = xar_t15_param_impl_p(f)
    hdr0 = (nth(2, f) if al_truthy(is_param) else head(tail(f)))
    nhdr = cons(head(hdr0), xar_t18b_strip_eff_args(tail(hdr0)))
    body0 = (tail(tail(tail(f))) if al_truthy(is_param) else tail(tail(f)))
    if (not al_truthy(is_param)):
        return cons(head(f), cons(nhdr, body0))
    else:
        ps0, cs0 = xar_t18b_split_where(head(tail(f)), None)
        vps = xar_filter(ps0, (lambda p: al_bool((not al_truthy(xar_t18b_eff_sym_p(p))))))
        eps = xar_filter(ps0, xar_t18b_eff_sym_p)
        evset = (
            None
            if (eps is None)
            else xar_tparam_strs_to_set(xar_map_list(eps, (lambda e: string_downcase(str(e)))), {})
        )
        cs = xar_t18b_erase_where(cs0)
        pset = xar_tparam_strs_to_set(xar_map_list(vps, xar_tparam_elt_name), {})
        bad = xar_filter(
            cs,
            (lambda c: al_bool((not al_truthy(xar_t18b_foldable_unary_c_p(c, pset, scope, tmap, True)))))
        )
        if pairp(bad):
            raise RuntimeError(("render: non-unary :where constraint " + format_sexp(head(bad)) + " in parameterized impl is not supported in " + lang))
        else:
            folded = xar_t18b_fold_where_into_params(vps, cs)
            nbody = xar_map_list(body0, (lambda d: xar_t18b_erase_def_effvars(d, evset)))
            if (folded is None):
                return cons(head(f), cons(nhdr, nbody))
            else:
                return cons(head(f), cons(folded, cons(nhdr, nbody)))

# Rewrite top-level and inline-module forms in `xar-t18b-prepare-pre`.
# local
def xar_t18b_erase_forms(forms, scope: str, lang: str, tmap, dset, acc):
    if (not pairp(forms)):
        return reverse(acc)
    else:
        f = head(forms)
        nf = (f if (not (pairp(f) and symbolp(head(f)))) else (cons(
            head(f),
            cons(
                head(tail(f)),
                xar_t18b_erase_forms(tail(tail(f)), xar_t18b_scope_key(scope, str(head(tail(f)))), lang, tmap, dset, None)
            )
        ) if (al_equal(str(head(f)), "module") and pairp(tail(f)) and symbolp(head(tail(f)))) else (xar_t18b_erase_trait(f, scope, dset) if al_truthy(xar_trait_form_p(f)) else (xar_t18b_erase_impl(f, scope, lang, tmap) if al_truthy(xar_impl_form_p(f)) else (cons(head(f), cons(xar_t18b_erase_def_hdr(head(tail(f)), scope, tmap), tail(tail(f)))) if (al_truthy(xar_t15_def_head_p(head(f))) and pairp(tail(f)) and pairp(tail(tail(f)))) else f)))))
        return xar_t18b_erase_forms(tail(forms), scope, lang, tmap, dset, cons(nf, acc))

# Wave-T18B Phase 1 pre-pass (runs before `xar-t11-desugar`): erase effects from traits, impls, and `:where`
# constraints, validate object safety for all `dyn` traits, and mark dyn-used traits.
def xar_t18b_prepare_pre(forms, lang: str):
    if (al_equal(lang, "compact") or (not al_truthy(xar_t18b_active_p(forms)))):
        return forms
    else:
        tmap = xar_t18b_index_traits(forms, "", {})
        dset = xar_t18b_collect_dyn_traits(forms, "", lang, tmap, {})
        return xar_t18b_erase_forms(forms, "", lang, tmap, dset, None)

# Fast scan returning true when `forms` contains any `(dyn ...)` type or `(pack-dyn ...)` expression.
# local
def xar_t18b_has_dyn_p(todo) -> bool:
    if (not pairp(todo)):
        return None
    else:
        x = head(todo)
        rest = tail(todo)
        if (not pairp(x)):
            return xar_t18b_has_dyn_p(rest)
        elif (symbolp(head(x)) and al_truthy(xar_str_eq2(str(head(x)), "quote", "quasiquote"))):
            return xar_t18b_has_dyn_p(rest)
        elif (al_truthy(xar_t18b_dyn_type_p(x)) or al_truthy(xar_t18b_pack_dyn_p(x))):
            return True
        else:
            return xar_t18b_has_dyn_p(xar_push_list_rev(x, rest))

# Index traits, struct constructors/accessors, ADT constructors, aliases, and function return types for dyn lowering.
# local
def xar_t18b_dyn_index(forms, scope: str, idx):
    if (not pairp(forms)):
        return idx
    else:
        f = head(forms)
        hn = (string_downcase(str(head(f))) if (pairp(f) and symbolp(head(f))) else "")
        idx1 = (xar_t18b_dyn_index(tail(tail(f)), xar_t18b_scope_key(scope, str(head(tail(f)))), idx) if (al_equal(hn, "module") and pairp(tail(f)) and symbolp(head(tail(f)))) else (xar_t18b_dyn_idx_trait(f, scope, idx) if al_truthy(xar_trait_form_p(f)) else (xar_t18b_dyn_idx_struct(head(tail(f)), tail(tail(f)), scope, idx) if (al_truthy(xar_str_eq2(hn, "struct", "defstruct")) and pairp(tail(f))) else (xar_t18b_dyn_idx_data(head(tail(f)), tail(tail(f)), scope, idx) if (al_truthy(xar_str_eq2(hn, "data", "deftype")) and pairp(tail(f))) else (map_put(idx, ("alias/" + xar_t18b_scope_key(scope, str(head(tail(f))))), nth(2, f)) if (al_equal(hn, "type") and pairp(tail(f)) and symbolp(head(tail(f))) and pairp(tail(tail(f)))) else ((
            lambda hdr:
                (
                    lambda nm:
                        (
                            lambda rt:
                                (idx if (rt is None) else map_put(idx, ("ret/" + xar_t18b_scope_key(scope, nm)), rt))
                        )(xar_t15_return(tail(tail(tail(f)))))
                )(str((head(hdr) if pairp(hdr) else hdr)))
        )(head(tail(f))) if (pairp(f) and
            al_truthy(xar_t15_def_head_p(head(f))) and
            pairp(tail(tail(f))) and
            al_truthy(xar_fn_hdr_p(head(tail(f))))) else idx))))))
        return xar_t18b_dyn_index(tail(forms), scope, idx1)

# Index a trait form and its method declarations into `idx`.
# local
def xar_t18b_dyn_idx_trait(f, scope: str, idx):
    traw, _tv = xar_trait_hdr(f)
    tkey = xar_t18b_scope_key(scope, traw)
    return map_put(idx, ("trait/" + tkey), f)

# Index struct constructors (`S`, `make-S`) and field accessors (`S-field`) into `idx`.
# local
def xar_t18b_dyn_idx_struct(hdr, fields, scope: str, idx):
    nm = str((head(hdr) if pairp(hdr) else hdr))
    k1 = xar_t18b_scope_key(scope, nm)
    k2 = xar_t18b_scope_key(scope, ("make-" + nm))
    i1 = map_put(map_put(idx, ("ret/" + k1), hdr), ("ret/" + k2), hdr)
    return xar_t18b_dyn_idx_sfields(nm, fields, scope, i1)

# Index each field accessor `S-field -> field-type` into `idx`.
# local
def xar_t18b_dyn_idx_sfields(snm: str, fields, scope: str, idx):
    if (not pairp(fields)):
        return idx
    else:
        fsym, ht, fty = xar_split_typed_item(head(fields))
        idx1 = (
            map_put(idx, ("ret/" + xar_t18b_scope_key(scope, (snm + "-" + str(fsym)))), fty)
            if al_truthy(ht)
            else idx
        )
        return xar_t18b_dyn_idx_sfields(snm, tail(fields), scope, idx1)

# Index ADT variant constructors into `idx`.
# local
def xar_t18b_dyn_idx_data(hdr, vs, scope: str, idx):
    if (not pairp(vs)):
        return idx
    else:
        v = head(vs)
        nm = str((head(v) if pairp(v) else v))
        k = xar_t18b_scope_key(scope, nm)
        return xar_t18b_dyn_idx_data(hdr, tail(vs), scope, map_put(idx, ("ret/" + k), hdr))

# Look up an entry under `ns` in `idx`, checking lexical `scope` first then top level.
# local
def xar_t18b_idx_get(idx, ns: str, raw: str, scope: str):
    low = string_downcase(raw)
    loc = (low if al_equal(scope, "") else (scope + "/" + low))
    if (bytes_find_byte(low, 0, 47) >= 0):
        return idx.get((ns + low))
    elif ((ns + loc) in idx):
        return idx.get((ns + loc))
    else:
        return idx.get((ns + low))

# Expand top-level or scoped type aliases up to `lim` hops so `(type MyDyn (dyn Source))` resolves cleanly.
# local
def xar_t18b_expand_alias(ty, idx, scope: str, lim: int):
    if ((lim <= 0) or (not symbolp(ty))):
        return ty
    else:
        hit = xar_t18b_idx_get(idx, "alias/", str(ty), scope)
        if (hit is None):
            return ty
        else:
            return xar_t18b_expand_alias(hit, idx, scope, al_wrap((lim - 1)))

# Unwrap aliases and optional `(? T)` around a `(dyn ...)` type when resolving a method receiver.
# local
def xar_t18b_as_dyn_type(ty, idx, scope: str):
    t1 = xar_t18b_expand_alias(ty, idx, scope, 8)
    if al_truthy(xar_t18b_dyn_type_p(t1)):
        return t1
    elif (pairp(t1) and symbolp(head(t1)) and al_equal(str(head(t1)), "?") and pairp(tail(t1))):
        t2 = xar_t18b_expand_alias(head(tail(t1)), idx, scope, 8)
        if al_truthy(xar_t18b_dyn_type_p(t2)):
            return t2
        else:
            return None
    else:
        return None

# Find method `mlow` on trait `tkey` or any transitive supertrait in `idx`, returning `(values owner-tkey method-decl)`.
# local
def xar_t18b_find_dyn_method(tkey: str, mlow: str, idx, seen):
    if (tkey in seen):
        return (None, None)
    else:
        tf = idx.get(("trait/" + tkey))
        if (tf is None):
            return (None, None)
        else:
            hit = head(xar_filter(xar_trait_methods(tf), (lambda d: al_equal(string_downcase(str(head(d))), mlow))))
            if (not (hit is None)):
                return (tkey, hit)
            else:
                return xar_t18b_find_dyn_method_supers(xar_trait_super_raws(tf), al_or(xar_key_mod(tkey), lambda: ""), mlow, idx, map_put(seen, tkey, True))

# Search supertraits for method `mlow` in `xar-t18b-find-dyn-method`.
# local
def xar_t18b_find_dyn_method_supers(raws, scope: str, mlow: str, idx, seen):
    if (not pairp(raws)):
        return (None, None)
    else:
        low = string_downcase(head(raws))
        sk = (low if (al_equal(scope, "") or (bytes_find_byte(low, 0, 47) >= 0)) else ((scope + "/" + low) if (("trait/" + scope + "/" + low) in idx) else low))
        ok, d = xar_t18b_find_dyn_method(sk, mlow, idx, seen)
        if (not (ok is None)):
            return (ok, d)
        else:
            return xar_t18b_find_dyn_method_supers(tail(raws), scope, mlow, idx, seen)

# Substitute associated-type projections `(Elem s)` or bare `Elem` in `ty` using `dyn` spec bindings `bmap`.
def xar_t18b_subst_assocs(ty, bmap):
    if ((ty is None) or (bmap is None)):
        return ty
    elif symbolp(ty):
        return al_map_get_or(bmap, string_downcase(str(ty)), ty)
    elif (pairp(ty) and symbolp(head(ty))):
        hit = bmap.get(string_downcase(str(head(ty))))
        if (not (hit is None)):
            return hit
        else:
            return cons(head(ty), xar_map_list(tail(ty), (lambda x: xar_t18b_subst_assocs(x, bmap))))
    elif pairp(ty):
        return cons(xar_t18b_subst_assocs(head(ty), bmap), xar_t18b_subst_assocs(tail(ty), bmap))
    else:
        return ty

# Bind parameter types into `vmap` (`var-low -> raw-type-or-nil`) for `xar-t18b-dyn-walk-expr`.
# local
def xar_t18b_bind_params(ps, vmap):
    if (not pairp(ps)):
        return vmap
    elif (symbolp(head(ps)) and al_equal(string_downcase(str(head(ps))), "&rest")):
        return xar_t18b_bind_params(tail(ps), vmap)
    else:
        psym, ht, ty = xar_split_typed_item(head(ps))
        return xar_t18b_bind_params(tail(ps), map_put(vmap, string_downcase(str(psym)), (ty if al_truthy(ht) else None)))

# Infer element type of a container type expression for `car`, `at`, `vec-ref`, `get`, etc.
# local
def xar_t18b_elem_type(hn: str, cty0, idx, scope: str):
    cty = xar_t18b_expand_alias(cty0, idx, scope, 8)
    if (pairp(cty) and symbolp(head(cty)) and pairp(tail(cty))):
        _b, chn = xar_strip_bang(string_downcase(str(head(cty))))
        if ((al_equal(hn, "car") or al_equal(hn, "list-head-or")) and
            (al_equal(chn, "list") or al_equal(chn, "pair"))):
            return head(tail(cty))
        elif ((al_equal(hn, "at") or
                al_equal(hn, "vec-ref") or
                al_equal(hn, "pvec-ref") or
                al_equal(hn, "vec-get-or") or
                al_equal(hn, "pvec-get-or") or
                al_equal(hn, "nth") or
                al_equal(hn, "elt")) and
            (al_equal(chn, "vec") or al_equal(chn, "pvec") or al_equal(chn, "list"))):
            return head(tail(cty))
        elif ((al_equal(hn, "get") or
                al_equal(hn, "map-get") or
                al_equal(hn, "get-or") or
                al_equal(hn, "map-get-or")) and
            al_equal(chn, "map") and
            pairp(tail(tail(cty)))):
            return nth(2, cty)
        else:
            return None
    else:
        return None

# Walk a list of expressions under `vmap`, returning `(values new-exprs inferred-types)`.
# local
def xar_t18b_walk_exprs(xs, vmap, idx, scope: str, lang: str, acc_e, acc_t):
    if (not pairp(xs)):
        return (reverse(acc_e), reverse(acc_t))
    else:
        e, ty = xar_t18b_dyn_walk_expr(head(xs), vmap, idx, scope, lang)
        return xar_t18b_walk_exprs(tail(xs), vmap, idx, scope, lang, cons(e, acc_e), cons(ty, acc_t))

# Walk `let` / `let*` / `par-let` bindings, threading inferred local types into `inner`.
# local
def xar_t18b_walk_let(bs, outer, inner, star: bool, idx, scope: str, lang: str, acc):
    if (not pairp(bs)):
        return (reverse(acc), inner)
    else:
        b = head(bs)
        if (not (pairp(b) and pairp(tail(b)))):
            return xar_t18b_walk_let(tail(bs), outer, inner, star, idx, scope, lang, cons(b, acc))
        else:
            sym_2, ht, dty = xar_split_let_lhs(head(b))
            e, ity = xar_t18b_dyn_walk_expr(head(tail(b)), (inner if al_truthy(star) else outer), idx, scope, lang)
            ty = (dty if al_truthy(ht) else ity)
            return xar_t18b_walk_let(tail(bs), outer, map_put(inner, string_downcase(str(sym_2)), ty), star, idx, scope, lang, cons(cons(head(b), cons(e, tail(tail(b)))), acc))

# Walk `match` / `cond` / `case` clauses while clearing shadowed match binders.
# local
def xar_t18b_walk_clauses(cls, mode: str, vmap, idx, scope: str, lang: str, acc):
    if (not pairp(cls)):
        return reverse(acc)
    else:
        c = head(cls)
        if (not pairp(c)):
            return xar_t18b_walk_clauses(tail(cls), mode, vmap, idx, scope, lang, cons(c, acc))
        else:
            hd, _ht = (
    xar_t18b_dyn_walk_expr(head(c), vmap, idx, scope, lang)
    if al_equal(mode, "cond")
    else (head(c), None)
)
            bs, _ts = xar_t18b_walk_exprs(tail(c), vmap, idx, scope, lang, None, None)
            return xar_t18b_walk_clauses(tail(cls), mode, vmap, idx, scope, lang, cons(cons(hd, bs), acc))

# Lower a `(pack-dyn spec expr)` expression into `(__xar_t18b_dyn_pack meta expr2)`.
# local
def xar_t18b_lower_pack(x, vmap, idx, scope: str, lang: str):
    spec = head(tail(x))
    _ok, tsym, _effs, _assocs, _err = xar_t18b_parse_dyn_spec(spec)
    e2, cty0 = xar_t18b_dyn_walk_expr(nth(2, x), vmap, idx, scope, lang)
    low = string_downcase(str(tsym))
    tkey = (low if (al_equal(scope, "") or (bytes_find_byte(low, 0, 47) >= 0)) else ((scope + "/" + low) if (("trait/" + scope + "/" + low) in idx) else low))
    cty = (None if (cty0 is None) else xar_t18b_expand_alias(cty0, idx, scope, 8))
    ret_ty = [sym("dyn"), spec]
    return ([sym("__xar_t18b_dyn_pack"), [tkey, cty, spec, ret_ty], e2], ret_ty)

# Lower a call expression, emitting `__xar_t18b_dyn_call` when arg 0 has a `(dyn ...)` type and callee is its method.
# local
def xar_t18b_lower_call(x, vmap, idx, scope: str, lang: str):
    hd = head(x)
    hn = string_downcase(str(hd))
    es, ts = xar_t18b_walk_exprs(tail(x), vmap, idx, scope, lang, None, None)
    shadowed = al_bool((hn in vmap))
    dty = (
        xar_t18b_as_dyn_type(head(ts), idx, scope)
        if ((not al_truthy(shadowed)) and pairp(ts) and (not (head(ts) is None)))
        else None
    )
    if (not (dty is None)):
        _ok, tsym, _effs, assocs, _err = xar_t18b_parse_dyn_spec(head(tail(dty)))
        low = string_downcase(str(tsym))
        tkey = (low if (al_equal(scope, "") or (bytes_find_byte(low, 0, 47) >= 0)) else ((scope + "/" + low) if (("trait/" + scope + "/" + low) in idx) else low))
        mlow = xar_key_base(hn)
        owner, mdecl = xar_t18b_find_dyn_method(tkey, mlow, idx, {})
        if (not (owner is None)):
            mraw, _ps, has_ret, rty0 = xar_trait_method_parts(mdecl)
            rty = (
                xar_t18b_subst_assocs(rty0, xar_t18b_assoc_bind_map(assocs, {}))
                if al_truthy(has_ret)
                else None
            )
            return (cons(
                sym("__xar_t18b_dyn_call"),
                cons([tkey, owner, string_to_symbol(mraw), head(tail(dty)), rty], es)
            ), rty)
        else:
            return (cons(hd, es), xar_t18b_infer_call_ty(hn, ts, idx, scope))
    else:
        return (cons(hd, es), xar_t18b_infer_call_ty(hn, ts, idx, scope))

# Infer the result type of a non-dyn call expression from builtins, container accessors, and indexed signatures.
# local
def xar_t18b_infer_call_ty(hn: str, ts, idx, scope: str):
    if ((al_equal(hn, "car") or
            al_equal(hn, "list-head-or") or
            al_equal(hn, "at") or
            al_equal(hn, "vec-ref") or
            al_equal(hn, "pvec-ref") or
            al_equal(hn, "vec-get-or") or
            al_equal(hn, "pvec-get-or") or
            al_equal(hn, "get") or
            al_equal(hn, "map-get") or
            al_equal(hn, "get-or") or
            al_equal(hn, "map-get-or")) and
        pairp(ts) and
        (not (head(ts) is None))):
        return xar_t18b_elem_type(hn, head(ts), idx, scope)
    elif ((al_equal(hn, "nth") or al_equal(hn, "elt")) and
        pairp(ts) and
        pairp(tail(ts)) and
        (not (head(tail(ts)) is None))):
        return xar_t18b_elem_type(hn, head(tail(ts)), idx, scope)
    elif (al_equal(hn, "cdr") and pairp(ts)):
        return head(ts)
    elif ((al_equal(hn, "vec-append") or
            al_equal(hn, "vec-push") or
            al_equal(hn, "vec-sub") or
            al_equal(hn, "vec-take") or
            al_equal(hn, "vec-drop") or
            al_equal(hn, "vec-tail")) and
        pairp(ts)):
        return head(ts)
    elif (al_equal(hn, "list") and pairp(ts) and (not (head(ts) is None))):
        return [sym("list"), head(ts)]
    elif (al_equal(hn, "vec") and pairp(ts) and (not (head(ts) is None))):
        return [sym("vec"), head(ts)]
    elif (al_equal(hn, "+") or
        al_equal(hn, "-") or
        al_equal(hn, "*") or
        al_equal(hn, "fx+") or
        al_equal(hn, "fx-") or
        al_equal(hn, "len")):
        return sym("i64")
    elif (al_equal(hn, "cat") or al_equal(hn, "str") or al_equal(hn, "sub")):
        return sym("str")
    elif (al_equal(hn, "f64+") or al_equal(hn, "f64-")):
        return sym("f64")
    elif (al_equal(hn, "=") or al_equal(hn, "not") or al_equal(hn, "null")):
        return sym("bool")
    else:
        return xar_t18b_idx_get(idx, "ret/", hn, scope)

# Walk one expression in `xar-t18b-prepare-dyn`, lowering `pack-dyn` and `dyn` method calls.
# local
def xar_t18b_dyn_walk_expr(x, vmap, idx, scope: str, lang: str):
    if f64p(x):
        return (x, sym("f64"))
    elif numberp(x):
        return (x, sym("i64"))
    elif stringp(x):
        return (x, sym("str"))
    elif al_eq(x, True):
        return (x, sym("bool"))
    elif (symbolp(x) and (not (x is None))):
        return (x, al_or(vmap.get(string_downcase(str(x))), lambda: xar_t18b_idx_get(idx, "ret/", str(x), scope)))
    elif (not (pairp(x) and al_truthy(xar_proper_list_p(x)))):
        return (x, None)
    elif (not symbolp(head(x))):
        es, _ts = xar_t18b_walk_exprs(x, vmap, idx, scope, lang, None, None)
        return (es, None)
    else:
        h = string_downcase(str(head(x)))
        if al_truthy(xar_str_eq2(h, "quote", "quasiquote")):
            return (x, None)
        elif al_truthy(xar_t18b_pack_dyn_p(x)):
            return xar_t18b_lower_pack(x, vmap, idx, scope, lang)
        elif ((al_equal(h, "let") or al_equal(h, "let*") or al_equal(h, "par-let")) and
            pairp(tail(x)) and
            al_truthy(xar_proper_list_p(head(tail(x))))):
            bs, inner = xar_t18b_walk_let(head(tail(x)), vmap, vmap, al_equal(h, "let*"), idx, scope, lang, None)
            es, ts = xar_t18b_walk_exprs(tail(tail(x)), inner, idx, scope, lang, None, None)
            return (cons(head(x), cons(bs, es)), (None if (ts is None) else xar_list_last(ts)))
        elif (al_truthy(xar_str_eq2(h, "bind", "mv-let")) and pairp(tail(x)) and pairp(tail(tail(x)))):
            prod, _pt = xar_t18b_dyn_walk_expr(nth(2, x), vmap, idx, scope, lang)
            inner = xar_t18b_bind_params(head(tail(x)), vmap)
            es, ts = xar_t18b_walk_exprs(tail(tail(tail(x))), inner, idx, scope, lang, None, None)
            return (cons(head(x), cons(head(tail(x)), cons(prod, es))), (None if (ts is None) else xar_list_last(ts)))
        elif (al_equal(h, "lambda") and pairp(tail(x))):
            inner = xar_t18b_bind_params(head(tail(x)), vmap)
            es, _ts = xar_t18b_walk_exprs(tail(tail(x)), inner, idx, scope, lang, None, None)
            return (cons(head(x), cons(head(tail(x)), es)), None)
        elif (al_equal(h, "if") and pairp(tail(x))):
            es, ts = xar_t18b_walk_exprs(tail(x), vmap, idx, scope, lang, None, None)
            ty = (head(tail(ts)) if (pairp(tail(ts)) and (not (head(tail(ts)) is None))) else (head(tail(tail(ts))) if pairp(tail(tail(ts))) else None))
            return (cons(head(x), es), ty)
        elif al_equal(h, "progn"):
            es, ts = xar_t18b_walk_exprs(tail(x), vmap, idx, scope, lang, None, None)
            return (cons(head(x), es), (None if (ts is None) else xar_list_last(ts)))
        elif al_equal(h, "cond"):
            return (cons(head(x), xar_t18b_walk_clauses(tail(x), "cond", vmap, idx, scope, lang, None)), None)
        elif (al_truthy(xar_str_eq2(h, "case", "match")) and pairp(tail(x))):
            sc, _st = xar_t18b_dyn_walk_expr(head(tail(x)), vmap, idx, scope, lang)
            return (cons(head(x), cons(sc, xar_t18b_walk_clauses(tail(tail(x)), h, vmap, idx, scope, lang, None))), None)
        else:
            return xar_t18b_lower_call(x, vmap, idx, scope, lang)

# Walk a `def` / `def-` / `defun` / `defun-local` form in `xar-t18b-prepare-dyn`.
# local
def xar_t18b_dyn_walk_def(f, idx, scope: str, lang: str):
    ps = nth(2, f)
    rest = tail(tail(tail(f)))
    has_ret = (
        (
            (pairp(tail(rest)) if al_truthy(xar_str_eq2(str(head(rest)), "->", "|->|")) else None)
            if symbolp(head(rest))
            else None
        )
        if pairp(rest)
        else None
    )
    after_ret = (tail(tail(rest)) if al_truthy(has_ret) else rest)
    vmap = xar_t18b_bind_params(ps, {})
    tps0 = (
        (lambda _fs, _fr, ts: ts)(*(xar_split_fn_hdr(head(tail(f)))))
        if al_truthy(xar_fn_hdr_p(head(tail(f))))
        else None
    )
    evars = (lambda _vt, evs: evs)(*(xar_partition_tparams(tps0)))
    evset = (None if (evars is None) else xar_tparam_strs_to_set(evars, {}))
    has_cap, cap_spec, body0 = xar_split_defun_cap_ev(after_ret, evset)
    body, _ts = xar_t18b_walk_exprs(body0, vmap, idx, scope, lang, None, None)
    t1 = (cons(cap_spec, body) if al_truthy(has_cap) else body)
    t2 = (cons(head(rest), cons(head(tail(rest)), t1)) if al_truthy(has_ret) else t1)
    return cons(head(f), cons(head(tail(f)), cons(ps, t2)))

# Walk top-level and module forms in `xar-t18b-prepare-dyn`.
# local
def xar_t18b_dyn_walk_forms(forms, idx, scope: str, lang: str, acc):
    if (not pairp(forms)):
        return reverse(acc)
    else:
        f = head(forms)
        nf = (f if (not (pairp(f) and symbolp(head(f)))) else (cons(
            head(f),
            cons(
                head(tail(f)),
                xar_t18b_dyn_walk_forms(tail(tail(f)), idx, xar_t18b_scope_key(scope, str(head(tail(f)))), lang, None)
            )
        ) if (al_equal(str(head(f)), "module") and pairp(tail(f)) and symbolp(head(tail(f)))) else (xar_t18b_dyn_walk_def(f, idx, scope, lang) if (al_truthy(xar_t15_def_head_p(head(f))) and
            pairp(tail(tail(f))) and
            al_truthy(xar_fn_hdr_p(head(tail(f))))) else ((
            lambda isp:
                (
                    lambda body:
                        (
                            lambda nb:
                                (
                                    cons(head(f), cons(head(tail(f)), cons(nth(2, f), nb)))
                                    if al_truthy(isp)
                                    else cons(head(f), cons(head(tail(f)), nb))
                                )
                        )(xar_map_list(
                                body,
                                (lambda d: (
                                    xar_t18b_dyn_walk_def(d, idx, scope, lang)
                                    if (pairp(d) and al_truthy(xar_t15_def_head_p(head(d))) and pairp(tail(tail(d))))
                                    else d
                                ))
                            ))
                )((tail(tail(tail(f))) if al_truthy(isp) else tail(tail(f))))
        )(xar_t15_param_impl_p(f)) if al_truthy(xar_impl_form_p(f)) else (f if (al_truthy(xar_trait_form_p(f)) or
            al_truthy(xar_str_eq2(str(head(f)), "struct", "defstruct")) or
            al_truthy(xar_str_eq2(str(head(f)), "data", "type")) or
            al_truthy(xar_str_eq2(str(head(f)), "export", "import")) or
            al_equal(str(head(f)), "defmacro")) else (lambda e, _ty: e)(*(xar_t18b_dyn_walk_expr(f, {}, idx, scope, lang))))))))
        return xar_t18b_dyn_walk_forms(tail(forms), idx, scope, lang, cons(nf, acc))

# Wave-T18B Phase 2 pass (runs after `xar-t11-desugar` and `xar-t11-num-pass`, before `xar-t15-prepare`):
# lower `(pack-dyn ...)` and trait method calls on `(dyn ...)` receivers into target-consumed markers.
def xar_t18b_prepare_dyn(forms, lang: str):
    if (al_equal(lang, "compact") or (not al_truthy(xar_t18b_has_dyn_p(forms)))):
        return forms
    else:
        idx = xar_t18b_dyn_index(forms, "", {})
        return xar_t18b_dyn_walk_forms(forms, idx, "", lang, None)

# Render a `(dyn <spec>)` existential type in `lang` per Design Section 10.2.
def xar_t18b_render_dyn_type(ty, lang: str, kw, env, stbl, tpset) -> str:
    ok, tsym, _effs, assocs, err = xar_t18b_parse_dyn_spec(head(tail(ty)))
    if (not al_truthy(ok)):
        raise RuntimeError(("render: dyn type is not supported in " + lang + ": " + err))
    else:
        traw = str(tsym)
        tkey = (string_downcase(traw) if (stbl is None) else xar_resolve_trait_key_env(traw, env, stbl))
        tf = xar_trait_form_of(tkey, stbl)
        anames = (xar_map_list(assocs, car) if (tf is None) else xar_t15_nat_trait_assoc_names(tf))
        bmap = xar_t18b_assoc_bind_map(assocs, {})
        if al_equal(lang, "py"):
            return xar_trait_pascal_in(traw, env, stbl, kw, "py")
        elif al_equal(lang, "js"):
            return xar_trait_pascal_in(traw, env, stbl, kw, "js")
        elif al_equal(lang, "ts"):
            base = (xar_trait_pascal_in(traw, env, stbl, kw, "ts") + "Dyn")
            aargs = xar_t18b_render_assoc_vals(anames, bmap, "ts", kw, env, stbl, tpset)
            if (aargs is None):
                return base
            else:
                return (base + "<" + string_join(aargs, ", ") + ">")
        elif al_equal(lang, "rust"):
            tname = xar_trait_pascal_in(traw, env, stbl, kw, "rust")
            eqs = xar_t18b_render_rust_assoc_eqs(anames, bmap, kw, env, stbl, tpset)
            return ("Box<dyn " + tname + ("" if (eqs is None) else ("<" + string_join(eqs, ", ") + ">")) + ">")
        elif al_equal(lang, "go"):
            tname = xar_go_trait_name_in(traw, env, stbl, kw)
            aargs = xar_t18b_render_assoc_vals(anames, bmap, "go", kw, env, stbl, tpset)
            if (anames is None):
                return tname
            else:
                return (tname + "Dyn[" + string_join(aargs, ", ") + "]")
        elif al_equal(lang, "erl"):
            return "{dyn, atom(), any()}"
        elif al_equal(lang, "cpp"):
            base = (xar_cpp_trait_name_in(traw, env, stbl, kw) + "Dyn")
            aargs = xar_t18b_render_assoc_vals(anames, bmap, "cpp", kw, env, stbl, tpset)
            return ("std::shared_ptr<" + base + ("" if (aargs is None) else ("<" + string_join(aargs, ", ") + ">")) + ">")
        elif al_equal(lang, "swift"):
            tname = xar_sw_lookup_pascal(traw, env, stbl, kw)
            aargs = xar_t18b_render_assoc_vals(anames, bmap, "swift", kw, env, stbl, tpset)
            return ("any " + tname + ("" if (aargs is None) else ("<" + string_join(aargs, ", ") + ">")))
        elif al_equal(lang, "kotlin"):
            tname = xar_kt_lookup_pascal(traw, env, stbl, kw)
            aargs = xar_t18b_render_assoc_vals(anames, bmap, "kotlin", kw, env, stbl, tpset)
            return (tname + ("" if (aargs is None) else ("<" + string_join(aargs, ", ") + ">")))
        else:
            return format_sexp(ty)

# Render bound associated-type values in declaration order for generic `dyn` interfaces.
# local
def xar_t18b_render_assoc_vals(anames, bmap, lang: str, kw, env, stbl, tpset):
    return xar_map_list(
        anames,
        (lambda a: (
            lambda at:
                (
                    xar_t15_type_in(sym("any"), lang, kw, env, stbl, tpset)
                    if (at is None)
                    else xar_t15_type_in(at, lang, kw, env, stbl, tpset)
                )
        )(bmap.get(string_downcase(str(a)))))
    )

# Render Rust `Assoc = Type` bindings inside `Box<dyn Trait<Assoc = Type>>`.
# local
def xar_t18b_render_rust_assoc_eqs(anames, bmap, kw, env, stbl, tpset):
    return xar_map_list(
        anames,
        (lambda a: (
            lambda at:
                (
                    lambda rt:
                        (xar_pascal_ident(str(a), kw) + " = " + rt)
                )(xar_render_type_in(
                        (sym("any") if (at is None) else at),
                        "rust",
                        kw,
                        env,
                        xar_stbl_with_tpset(stbl, tpset)
                    ))
        )(bmap.get(string_downcase(str(a)))))
    )

# Render a TypeScript receiver-bound `export interface <Trait>Dyn` companion for a dyn-used trait.
def xar_t18b_ts_dyn_iface(f, env, stbl) -> str:
    if (not al_truthy(xar_t18b_trait_is_dyn_p(f))):
        return ""
    else:
        traw, tyvar = xar_trait_hdr(f)
        kw = xar_env_kw(env)
        tkey = xar_resolve_trait_key_env(traw, env, stbl)
        tname = xar_trait_pascal_in(traw, env, stbl, kw, "ts")
        anames = xar_t15_nat_trait_assoc_names(f)
        avars = xar_map_list(anames, (lambda a: xar_pascal_ident(str(a), kw)))
        tpset = xar_t18b_assoc_tpset(anames, avars, {})
        stbl_tp = xar_stbl_with_tpset(stbl, tpset)
        all_ms = xar_t18b_dyn_all_methods(tkey, stbl)
        lines = xar_t18b_ts_dyn_methods(all_ms, env, stbl_tp, kw, None)
        return ("export interface " + tname + "Dyn" + (
            ""
            if (avars is None)
            else ("<" + string_join(xar_map_list(avars, (lambda v: (v + " = unknown"))), ", ") + ">")
        ) + " {\n" + lines + "}\n\n")

# Build `assoc-low -> RenderedVar` map for dyn interface rendering.
# local
def xar_t18b_assoc_tpset(anames, avars, acc):
    if ((anames is None) or (avars is None)):
        return acc
    else:
        return xar_t18b_assoc_tpset(tail(anames), tail(avars), map_put(acc, string_downcase(str(head(anames))), head(avars)))

# Render receiver-less TypeScript method signatures for `<Trait>Dyn`.
# local
def xar_t18b_ts_dyn_methods(oms, env, stbl_tp, kw, acc) -> str:
    if (oms is None):
        return bytes_concat(reverse(acc))
    else:
        mraw, params, has_ret, ret = xar_trait_method_parts(tail(head(oms)))
        pn, pt = xar_prep_struct_fields_in(
    (tail(params) if pairp(params) else None),
    env,
    stbl_tp,
    "ts",
    kw,
    None,
    None
)
        pstr = xar_t18b_fmt_typed_params(pn, pt, "unknown", ": ", ", ", None)
        rstr = (xar_render_type_in(ret, "ts", kw, env, stbl_tp) if al_truthy(has_ret) else "unknown")
        return xar_t18b_ts_dyn_methods(tail(oms), env, stbl_tp, kw, cons(("  " + xar_sanitize_ident(mraw, "ts", kw) + "(" + pstr + "): " + rstr + ";\n"), acc))

# Format `name<sep>type` parameter lists joined by `jsep`.
# local
def xar_t18b_fmt_typed_params(fs, ts, dflt: str, sep: str, jsep: str, acc) -> str:
    if (fs is None):
        return string_join(reverse(acc), jsep)
    else:
        ty = (dflt if ((ts is None) or (head(ts) is None)) else head(ts))
        return xar_t18b_fmt_typed_params(tail(fs), (tail(ts) if pairp(ts) else None), dflt, sep, jsep, cons((head(fs) + sep + ty), acc))

# Render a dyn-used Rust trait with `&self` receiver methods so `Box<dyn Trait>` is object safe.
def xar_t18b_rust_dyn_trait(f, env, stbl) -> str:
    traw, tyvar = xar_trait_hdr(f)
    kw = xar_env_kw(env)
    cm = xar_env_curmod(env)
    tkey = xar_resolve_trait_key_env(traw, env, stbl)
    tname = xar_trait_pascal_in(traw, env, stbl, kw, "rust")
    sups = xar_map_list(xar_trait_super_raws(f), (lambda r: xar_trait_pascal_in(r, env, stbl, kw, "rust")))
    anames = xar_t15_nat_trait_assoc_names(f)
    adcls = bytes_concat(xar_map_list(anames, (lambda a: ("    type " + xar_pascal_ident(str(a), kw) + ";\n"))))
    stbl_tp = xar_t18b_rust_assoc_stbl(map_put(({} if (stbl is None) else stbl), "__cur_trait_form", f), tyvar, anames, kw)
    body = xar_t18b_rust_dyn_trait_methods(xar_trait_methods(f), f, env, stbl_tp, kw, None)
    recs = xar_trait_impl_recs(tkey, stbl)
    fwd = (
        xar_rust_trait_forwarders(tkey, env, stbl)
        if ((not al_truthy(xar_t15_trait_p(f))) and
            (not (recs is None)) and
            (not al_truthy(xar_trait_has_impl_in_mod_p(cm, recs))))
        else ""
    )
    return ("// " + xar_sanitize_comment(xar_trait_note(tname), True) + "\n" + xar_t18b_trait_eff_comment(f, "// ") + "pub trait " + tname + ("" if (sups is None) else (": " + string_join(sups, " + "))) + " {\n" + adcls + body + "}\n\n" + fwd)

# Bind `Self` and `Self::Assoc` into `stbl` for Rust dyn-trait method rendering.
# local
def xar_t18b_rust_assoc_stbl(stbl, tyvar: str, anames, kw):
    __th_1 = ({} if al_equal(tyvar, "") else map_put({}, tyvar, "Self"))
    __th_2 = xar_t18b_add_self_assocs(anames, kw, __th_1)
    return xar_stbl_with_tpset(stbl, __th_2)

# Map each associated type name to `Self::<Assoc>` in a Rust trait type-parameter set.
# local
def xar_t18b_add_self_assocs(anames, kw, m):
    if (anames is None):
        return m
    else:
        a = head(anames)
        return xar_t18b_add_self_assocs(tail(anames), kw, map_put(m, string_downcase(str(a)), ("Self::" + xar_pascal_ident(str(a), kw))))

# Emit `&self` method items (required and default) inside a dyn-used Rust trait.
# local
def xar_t18b_rust_dyn_trait_methods(ms, tf, env, stbl_tp, kw, acc) -> str:
    if (ms is None):
        return bytes_concat(reverse(acc))
    else:
        d = head(ms)
        dd = xar_trait_dflt_of(d, stbl_tp)
        mraw, params, has_ret, ret = xar_trait_method_parts(d)
        nm = xar_sanitize_ident(mraw, "rust", kw)
        p0 = (
            (
                lambda ps, _ht, _t:
                    xar_sanitize_ident(str(ps), "rust", kw)
            )(*(xar_split_typed_item(head(params))))
            if pairp(params)
            else "self"
        )
        rest_ps = (tail(params) if pairp(params) else None)
        pn, pt = xar_prep_struct_fields_in(rest_ps, env, stbl_tp, "rust", kw, None, None)
        pstr = xar_t18b_fmt_typed_params(pn, pt, "Val", ": ", ", ", None)
        sig_ps = ("&self" if al_num_eq(al_len(pstr), 0) else ("&self, " + pstr))
        rstr = (xar_render_type_in(ret, "rust", kw, env, stbl_tp) if al_truthy(has_ret) else "Val")
        line = (
            ("    fn " + nm + "(" + sig_ps + ") -> " + rstr + ";\n")
            if (dd is None)
            else (
                lambda bstr:
                    ("    fn " + nm + "(" + sig_ps + ") -> " + rstr + " {\n" + bstr + "    }\n")
            )(xar_t18b_rust_dyn_method_body(tf, dd, p0, None, env, stbl_tp))
        )
        return xar_t18b_rust_dyn_trait_methods(tail(ms), tf, env, stbl_tp, kw, cons(line, acc))

# Render a Rust `&self` trait default or impl method body, binding the original receiver param `p0` to `self` or `self.clone()`.
# local
def xar_t18b_rust_dyn_method_body(tf, dd, p0: str, do_clone: bool, env, stbl) -> str:
    st0 = map_del(map_del(stbl, "__cur_trait_form"), "__cur_tpset")
    st1 = (
        map_put(st0, "__in_trait_impl", True)
        if (al_truthy(do_clone) or (tf is None))
        else (
            lambda _tr, tyvar:
                (
                    map_put(st0, "__in_trait_impl", True)
                    if al_equal(tyvar, "")
                    else (
                        lambda lookup:
                            map_put(map_put(map_put(st0, "__outer_tparams", [xar_trait_self_bound(tf, head(tail(head(tail(tf)))), lookup)]), "__outer_tp_names", map_put({}, tyvar, "Self")), "__in_trait_impl", True)
                    )((lambda tl: xar_trait_form_of(tl, stbl)))
                )
        )(*(xar_trait_hdr(tf)))
    )
    code = xar_render_defun_env(cons(sym("def"), tail(dd)), None, env, st1, "rust")
    open = string_find(code, " {\n", 0)
    inner = ("" if (open < 0) else xar_trim_trailing_blank(al_sub(code, al_wrap((open + 3)), al_len(code))))
    n = al_len(inner)
    inner2 = (
        al_sub(inner, 0, al_wrap((n - 2)))
        if ((n >= 2) and al_equal(al_sub(inner, al_wrap((n - 2)), n), "}\n"))
        else inner
    )
    bind_line = ("        let " + p0 + " = " + ("self.clone()" if al_truthy(do_clone) else "self") + ";\n")
    return (bind_line + xar_indent_block(inner2, "    "))

# Render a Rust `impl Trait for Type` block for a dyn-used trait, emitting `&self` methods and associated type bindings.
def xar_t18b_rust_dyn_impl(f, env, stbl) -> str:
    traw, ty = xar_impl_hdr(f)
    kw = xar_env_kw(env)
    cm = xar_env_curmod(env)
    tkey = xar_resolve_trait_key_env(traw, env, stbl)
    tmod = xar_key_mod(tkey)
    tf = xar_trait_form_of(tkey, stbl)
    tname = xar_trait_pascal_in(traw, env, stbl, kw, "rust")
    note = xar_sanitize_comment(("Alien impl (" + tname + " " + xar_ty_expr_label(ty) + ")"), True)
    recs = xar_trait_impl_recs(tkey, stbl)
    rs_emit_fwd = (
        (xar_impl_is_last_in_mod_p(f, cm, tmod, recs) if al_equal(cm, tmod) else None)
        if (not al_truthy(xar_t15_trait_p(tf)))
        else None
    )
    fwd = (xar_rust_trait_forwarders(tkey, env, stbl) if al_truthy(rs_emit_fwd) else "")
    tvars, bounds, stbl_ip = xar_impl_tparams(f, stbl, "rust", kw)
    tystr = xar_render_type_in(ty, "rust", kw, env, xar_stbl_rust_dyn(stbl_ip, "rust"))
    as_lines = bytes_concat(
        xar_map_list(
            xar_t15_assocs(f),
            (lambda a: ("    type " + xar_pascal_ident(str(head(tail(a))), kw) + " = " + xar_render_type_in(nth(2, a), "rust", kw, env, stbl_ip) + ";\n"))
        )
    )
    ds = xar_filter(xar_impl_members(f), (lambda d: al_bool((not al_truthy(xar_impl_member_stub_p(f, d))))))
    st_m = (
        stbl
        if (xar_impl_cons(f) is None)
        else map_put(({} if (stbl is None) else stbl), "__outer_tparams", xar_impl_cons(f))
    )
    items = xar_t18b_rust_dyn_impl_items(ds, tf, env, st_m, kw, None)
    return ("// " + note + "\nimpl" + xar_br_tgen(tvars, bounds, env, stbl, kw, "rust", None) + " " + tname + " for " + tystr + " {\n" + as_lines + items + "}\n\n" + fwd)

# Render each `&self` method item inside a dyn-used Rust `impl` block.
# local
def xar_t18b_rust_dyn_impl_items(ds, tf, env, stbl, kw, acc) -> str:
    if (ds is None):
        return bytes_concat(reverse(acc))
    else:
        d = head(ds)
        mraw = xar_impl_member_name(d)
        nm = xar_sanitize_ident(mraw, "rust", kw)
        params, has_ret, ret = xar_def_sig_parts(d)
        p0 = (
            (
                lambda ps, _ht, _t:
                    xar_sanitize_ident(str(ps), "rust", kw)
            )(*(xar_split_typed_item(head(params))))
            if pairp(params)
            else "_self"
        )
        rest_ps = (tail(params) if pairp(params) else None)
        pn, pt = xar_prep_struct_fields_in(rest_ps, env, stbl, "rust", kw, None, None)
        pstr = xar_t18b_fmt_typed_params(pn, pt, "Val", ": ", ", ", None)
        sig_ps = ("&self" if al_num_eq(al_len(pstr), 0) else ("&self, " + pstr))
        rstr = (xar_render_type_in(ret, "rust", kw, env, stbl) if al_truthy(has_ret) else "Val")
        bstr = xar_t18b_rust_dyn_method_body(tf, d, p0, True, env, stbl)
        return xar_t18b_rust_dyn_impl_items(tail(ds), tf, env, stbl, kw, cons(("    fn " + nm + "(" + sig_ps + ") -> " + rstr + " {\n" + bstr + "    }\n"), acc))

# Emit `#[derive(Clone)]\n` on a Rust struct when it has no `dyn` fields and a dyn trait exists in the program.
def xar_t18b_rust_struct_derive(f, env, stbl) -> str:
    if ((not (stbl is None)) and
        al_truthy(xar_t18b_stbl_has_dyn_p(stbl)) and
        (not al_truthy(xar_t18b_has_dyn_p(tail(tail(f)))))):
        return "#[derive(Clone)]\n"
    else:
        return ""

# Return true when `stbl` records at least one dyn-used trait declaration.
# local
def xar_t18b_stbl_has_dyn_p(stbl) -> bool:
    return xar_t18b_any_p(map_keys(stbl), (lambda k: (
        (
            (
                (
                    xar_t18b_trait_is_dyn_p(stbl.get(k))
                    if (not al_truthy(string_eq_at(k, 0, "__trait_methods_")))
                    else None
                )
                if (not al_truthy(string_eq_at(k, 0, "__trait_pascal_")))
                else None
            )
            if (not al_truthy(string_eq_at(k, 0, "__trait_of_")))
            else None
        )
        if al_truthy(string_eq_at(k, 0, "__trait_"))
        else None
    )))

# Adjust Rust bound-call arguments when calling a `&self` method on a dyn-used trait bound (`&recv` for arg 0).
def xar_t18b_rust_bound_args(raw_hd: str, vals, env, stbl):
    if (pairp(vals) and al_truthy(xar_t18b_method_is_dyn_p(raw_hd, env, stbl))):
        a0 = head(vals)
        n = al_len(a0)
        base = (
            al_sub(a0, 0, al_wrap((n - 8)))
            if ((n > 8) and al_equal(al_sub(a0, al_wrap((n - 8)), n), ".clone()"))
            else a0
        )
        return cons(("&" + base), tail(vals))
    else:
        return vals

# Adjust Rust monomorphic forwarder call expression when `tf` is a dyn-used trait (`x.m(args...)`).
def xar_t18b_rust_fwd_call(tf, tv: str, nm: str, pn) -> str:
    if (al_truthy(xar_t18b_trait_is_dyn_p(tf)) and pairp(pn)):
        return (head(pn) + "." + nm + "(" + string_join(tail(pn), ", ") + ")")
    else:
        return (tv + "::" + nm + "(" + string_join(pn, ", ") + ")")

# Resolve the JS/TS impl dictionary expression for `(owner-tkey, concrete-ty)`, or `nil` when none matches.
# local
def xar_t18b_jsts_impl_obj(owner_tkey: str, cty, env, stbl, kw, lang: str):
    if (cty is None):
        return None
    else:
        tf = xar_trait_form_of(owner_tkey, stbl)
        recs = xar_trait_impl_recs(owner_tkey, stbl)
        want = xar_ty_expr_label(cty)
        want_head = xar_t15_nat_pattern_label(cty)
        hit = xar_t18b_find_impl_for_ty(recs, want, want_head)
        if (hit is None):
            return None
        else:
            imp = xar_impl_rec_form(hit)
            is_t15 = xar_t15_trait_p(tf)
            tname = xar_trait_pascal_in(owner_tkey, env, stbl, kw, lang)
            if al_truthy(is_t15):
                wn = xar_t15_pjtr_witness_name(
                    str(xar_t15_impl_trait(imp)),
                    xar_t15_impl_types(imp),
                    env,
                    stbl,
                    kw,
                    lang
                )
                cs = xar_impl_cons(imp)
                if (al_equal(lang, "ts") and (not (cs is None))):
                    return (wn + "()")
                else:
                    return wn
            else:
                _tr, ity = xar_impl_hdr(imp)
                lbl = xar_impl_label_in(owner_tkey, tname, ity, env, stbl, kw, lang)
                cs = xar_impl_cons(imp)
                if (al_equal(lang, "ts") and (not (cs is None))):
                    targs = (
                        xar_map_list(tail(cty), (lambda t0: xar_render_type_in(t0, "ts", kw, env, stbl)))
                        if (pairp(cty) and pairp(tail(cty)))
                        else xar_map_list(cs, (lambda _c: "any"))
                    )
                    return (lbl + "<" + string_join(targs, ", ") + ">()")
                else:
                    return lbl

# Locate the impl record in `recs` matching exact type label `want`, or parameterized head `want-head`.
# local
def xar_t18b_find_impl_for_ty(recs, want: str, want_head: str):
    exact = head(xar_filter(
        recs,
        (lambda r: (lambda _t, ity: al_equal(xar_ty_expr_label(ity), want))(*(xar_impl_hdr(xar_impl_rec_form(r)))))
    ))
    if (not (exact is None)):
        return exact
    else:
        return head(xar_filter(
            recs,
            (lambda r: (
                lambda _t, ity:
                    al_equal(xar_t15_nat_pattern_label(ity), want_head)
            )(*(xar_impl_hdr(xar_impl_rec_form(r)))))
        ))

# Render JS/TS method closure entries `{ m1: (a, b) => Impl.m1(__d, a, b), ... }` for `pack-dyn`.
# local
def xar_t18b_jsts_pack_entries(oms, cty, env, stbl, kw, lang: str, traw: str, acc) -> str:
    if (oms is None):
        return string_join(reverse(acc), ", ")
    else:
        owner = head(head(oms))
        mdecl = tail(head(oms))
        tf = xar_trait_form_of(owner, stbl)
        obj = xar_t18b_jsts_impl_obj(owner, cty, env, stbl, kw, lang)
        mraw, params, _hr, _rt = xar_trait_method_parts(mdecl)
        mnm = xar_sanitize_ident(mraw, lang, kw)
        rest_ps = (tail(params) if pairp(params) else None)
        pnames = xar_map_list(
            rest_ps,
            (lambda p: (lambda ps, _ht, _t: xar_sanitize_ident(str(ps), lang, kw))(*(xar_split_typed_item(p))))
        )
        pstr = (
            (
                lambda pn, pt:
                    xar_t18b_fmt_typed_params(pn, pt, "unknown", ": ", ", ", None)
            )(*(xar_prep_struct_fields_in(rest_ps, env, stbl, "ts", kw, None, None)))
            if al_equal(lang, "ts")
            else string_join(pnames, ", ")
        )
        call_args = ("__d" if (pnames is None) else ("__d, " + string_join(pnames, ", ")))
        if (not (obj is None)):
            return xar_t18b_jsts_pack_entries(tail(oms), cty, env, stbl, kw, lang, traw, cons((mnm + ": (" + pstr + ") => " + obj + "." + mnm + "(" + call_args + ")"), acc))
        elif ((not (tf is None)) and
            (not al_truthy(xar_t15_trait_p(tf))) and
            (not (xar_trait_impl_recs(owner, stbl) is None))):
            return xar_t18b_jsts_pack_entries(tail(oms), cty, env, stbl, kw, lang, traw, cons((mnm + ": (" + pstr + ") => " + mnm + "(" + call_args + ")"), acc))
        else:
            raise RuntimeError(("render: (pack-dyn " + traw + ") requires a statically known receiver type in " + lang))

# Render `(__xar_t18b_dyn_pack meta expr)` in Python, JavaScript, TypeScript, or Rust.
def xar_t18b_pjtr_dyn_pack(args, env, stbl, lang: str) -> str:
    meta = head(args)
    tkey = head(meta)
    cty = head(tail(meta))
    spec = nth(2, meta)
    ret_ty = nth(3, meta)
    e_str = xar_render_expr(head(tail(args)), env, stbl, lang)
    kw = xar_env_kw(env)
    tf = xar_trait_form_of(tkey, stbl)
    if al_equal(lang, "rust"):
        return ("(Box::new(" + e_str + ") as " + xar_t18b_render_dyn_type(ret_ty, "rust", kw, env, stbl, None) + ")")
    elif al_equal(lang, "py"):
        if ((not (tf is None)) and al_truthy(xar_t15_trait_p(tf))):
            hit = (
                None
                if (cty is None)
                else xar_t18b_find_impl_for_ty(xar_trait_impl_recs(tkey, stbl), xar_ty_expr_label(cty), xar_t15_nat_pattern_label(cty))
            )
            if (hit is None):
                raise RuntimeError(("render: (pack-dyn " + format_sexp(spec) + ") requires a statically known receiver type in py"))
            else:
                wn = xar_t15_pjtr_witness_name(
                    str(xar_t15_impl_trait(xar_impl_rec_form(hit))),
                    xar_t15_impl_types(xar_impl_rec_form(hit)),
                    env,
                    stbl,
                    kw,
                    "py"
                )
                return ("(" + wn + ", " + e_str + ")")
        else:
            return e_str
    else:
        if (tf is None):
            raise RuntimeError(("render: (pack-dyn " + format_sexp(spec) + ") for undeclared trait is not supported in " + lang))
        else:
            oms = xar_t18b_dyn_all_methods(tkey, stbl)
            ents = xar_t18b_jsts_pack_entries(oms, cty, env, stbl, kw, lang, format_sexp(spec), None)
            dty = (
                (": " + xar_render_type_in(cty, "ts", kw, env, stbl))
                if (al_equal(lang, "ts") and (not (cty is None)))
                else ""
            )
            tann = (
                (": " + xar_t18b_render_dyn_type(ret_ty, "ts", kw, env, stbl, None))
                if al_equal(lang, "ts")
                else ""
            )
            return ("((__d" + dty + ")" + tann + " => ({ " + ents + " }))(" + e_str + ")")

# Coerce string literals to `String` on Rust `dyn` method call arguments whose trait method param is `str`.
# local
def xar_t18b_rust_dyn_call_args(raw_args, vals, params, stbl, acc):
    if (vals is None):
        return reverse(acc)
    else:
        v = head(vals)
        r = (head(raw_args) if pairp(raw_args) else None)
        p = (head(params) if pairp(params) else None)
        is_str = (
            (
                lambda _ps, ht, ty:
                    (
                        (xar_str_eq2(string_downcase(str(ty)), "str", "string") if symbolp(ty) else None)
                        if al_truthy(ht)
                        else None
                    )
            )(*(xar_split_typed_item(p)))
            if (not (p is None))
            else None
        )
        out = (
            (v if al_truthy(xar_str_contains_p(v, ".to_string()")) else (xar_wrap_recv(v) + ".to_string()"))
            if (al_truthy(is_str) and (stringp(r) or al_eq(xar_infer_arg_ty(r, stbl), sym("str"))))
            else v
        )
        return xar_t18b_rust_dyn_call_args((tail(raw_args) if pairp(raw_args) else None), tail(vals), (tail(params) if pairp(params) else None), stbl, cons(out, acc))

# Render `(__xar_t18b_dyn_call meta recv args...)` in Python, JavaScript, TypeScript, or Rust.
def xar_t18b_pjtr_dyn_call(args, env, stbl, lang: str) -> str:
    meta = head(args)
    tkey = head(meta)
    owner = head(tail(meta))
    mraw = str(nth(2, meta))
    recv_ast = head(tail(args))
    call_asts = tail(tail(args))
    kw = xar_env_kw(env)
    tf = xar_trait_form_of(tkey, stbl)
    otf = xar_trait_form_of(owner, stbl)
    recv = xar_render_expr(recv_ast, env, stbl, lang)
    vals0 = xar_render_expr_list(call_asts, env, stbl, lang, None)
    mnm = xar_sanitize_ident(mraw, lang, kw)
    if al_equal(lang, "py"):
        if ((not (tf is None)) and al_truthy(xar_t15_trait_p(tf))):
            a = (
                (xar_wrap_recv(recv) + "[1]")
                if (vals0 is None)
                else (xar_wrap_recv(recv) + "[1], " + string_join(vals0, ", "))
            )
            return (xar_wrap_recv(recv) + "[0]." + mnm + "(" + a + ")")
        elif (not (xar_trait_impl_recs(owner, stbl) is None)):
            fn = xar_env_lookup_in_opt(mraw, env, stbl, "py", None)
            return (fn + "(" + string_join(cons(recv, vals0), ", ") + ")")
        else:
            return (xar_wrap_recv(recv) + "." + mnm + "(" + string_join(vals0, ", ") + ")")
    elif al_equal(lang, "rust"):
        mdecl = (
            None
            if (otf is None)
            else head(xar_filter(
                xar_trait_methods(otf),
                (lambda d: al_equal(string_downcase(str(head(d))), string_downcase(mraw)))
            ))
        )
        ps = (
            None
            if (mdecl is None)
            else (lambda _m, p0, _h, _r: (tail(p0) if pairp(p0) else None))(*(xar_trait_method_parts(mdecl)))
        )
        vals = xar_t18b_rust_dyn_call_args(call_asts, vals0, ps, stbl, None)
        return (xar_wrap_recv(recv) + "." + mnm + "(" + string_join(vals, ", ") + ")")
    else:
        return (xar_wrap_recv(recv) + "." + mnm + "(" + string_join(vals0, ", ") + ")")

# Return true when `ty` is a non-generic local struct defined in this Go package (can hold Go receiver methods directly).
# local
def xar_t18b_go_local_struct_p(ty, env, stbl) -> bool:
    if ((stbl is None) or (not symbolp(ty))):
        return None
    else:
        low = string_downcase(str(ty))
        cm = (None if (env is None) else xar_env_curmod(env))
        key = (
            (cm + "/" + low)
            if ((not (cm is None)) and (("__is_struct_" + cm + "/" + low) in stbl))
            else low
        )
        return (
            al_bool((("__is_struct_" + key) in stbl)) and
            al_bool((stbl.get(("__type_tparams_" + key)) is None))
        )

# Go wrapper struct name for a non-local or T15 impl packed into `dyn` (`sourceDynI64`).
# local
def xar_t18b_go_wrap_name(tname: str, ty, env, stbl, kw) -> str:
    return xar_go_sanitize_ident((tname + "-dyn-" + xar_go_impl_ty_label(ty, env, stbl)), kw)

# Render a Go non-generic `type Source interface { readKey(k string) *string }` for a unary dyn-used trait.
def xar_t18b_go_dyn_trait(f, env, stbl) -> str:
    traw, _tyvar = xar_trait_hdr(f)
    kw = xar_env_kw(env)
    tname = xar_go_trait_name_in(traw, env, stbl, kw)
    sups = xar_map_list(
        xar_trait_super_raws(f),
        (lambda r: ("\t" + xar_go_trait_name_in(r, env, stbl, kw) + "\n"))
    )
    body = xar_t18b_go_dyn_iface_methods(xar_trait_methods(f), env, stbl, kw, None, None)
    return ("// " + xar_sanitize_comment(xar_trait_note(tname), None) + "\n" + xar_t18b_trait_eff_comment(f, "// ") + "type " + tname + " interface {\n" + bytes_concat(sups) + body + "}\n\n")

# Render a companion `type SeqDyn[Elem any] interface { seqHead() Elem }` after a T15 dyn-used Go trait.
def xar_t18b_go_t15_dyn_iface(f, env, stbl) -> str:
    if (not al_truthy(xar_t18b_trait_is_dyn_p(f))):
        return ""
    else:
        traw, _tyvar = xar_trait_hdr(f)
        kw = xar_env_kw(env)
        tkey = xar_resolve_trait_key_env(traw, env, stbl)
        tname = xar_go_trait_name_in(traw, env, stbl, kw)
        anames = xar_t15_nat_trait_assoc_names(f)
        avars = xar_map_list(anames, (lambda a: xar_go_pascal_ident(str(a), kw)))
        tpset = xar_t18b_assoc_tpset(anames, avars, {})
        stbl_tp = xar_stbl_with_tpset(stbl, tpset)
        all_ms = xar_map_list(xar_t18b_dyn_all_methods(tkey, stbl), cdr)
        body = xar_t18b_go_dyn_iface_methods(all_ms, env, stbl_tp, kw, tpset, None)
        return ("type " + tname + "Dyn" + (
            ""
            if (avars is None)
            else ("[" + string_join(xar_map_list(avars, (lambda v: (v + " any"))), ", ") + "]")
        ) + " interface {\n" + body + "}\n\n")

# Emit receiver-less Go interface method signatures for a `dyn` interface.
# local
def xar_t18b_go_dyn_iface_methods(ms, env, stbl, kw, tpset, acc) -> str:
    if (ms is None):
        return bytes_concat(reverse(acc))
    else:
        mraw, params, has_ret, ret = xar_trait_method_parts(head(ms))
        rest_ps = (tail(params) if pairp(params) else None)
        return xar_t18b_go_dyn_iface_methods(tail(ms), env, stbl, kw, tpset, cons(
            ("\t" + xar_go_sanitize_ident(mraw, kw) + "(" + xar_go_sig_params(rest_ps, env, stbl, kw, tpset, None) + ") " + (xar_go_render_ret_type_tp(ret, kw, env, stbl, tpset) if al_truthy(has_ret) else "any") + "\n"),
            acc
        ))

# Render Go receiver methods (on local structs) or a wrapper struct (for builtins/non-local/T15 types) for a dyn impl.
def xar_t18b_go_dyn_impl_extra(f, env, stbl) -> str:
    traw, ty = xar_impl_hdr(f)
    kw = xar_env_kw(env)
    cm = xar_env_curmod(env)
    tkey = xar_resolve_trait_key_env(traw, env, stbl)
    tf = xar_trait_form_of(tkey, stbl)
    if ((tf is None) or
        (not al_truthy(xar_t18b_trait_is_dyn_p(tf))) or
        (not (xar_impl_cons(f) is None))):
        return ""
    else:
        tname = xar_go_trait_name_in(traw, env, stbl, kw)
        is_t15 = xar_t15_trait_p(tf)
        tystr = xar_go_render_type(ty, kw, env, stbl)
        direct = (xar_t18b_go_local_struct_p(ty, env, stbl) if (not al_truthy(is_t15)) else None)
        base = xar_impl_base_raw_in(tkey, cm, ty)
        if al_truthy(direct):
            return (xar_t18b_go_direct_methods(xar_impl_members(f), tystr, base, env, stbl, kw, None) + "var _ " + tname + " = " + tystr + "{}\n\n")
        else:
            wn = xar_t18b_go_wrap_name(tname, ty, env, stbl, kw)
            oms = xar_t18b_dyn_all_methods(tkey, stbl)
            anames = xar_t15_nat_trait_assoc_names(tf)
            bmap = xar_t18b_assoc_bind_map(xar_map_list(xar_t15_assocs(f), (lambda a: cons(head(tail(a)), nth(2, a)))), {})
            aargs = xar_t18b_render_assoc_vals(anames, bmap, "go", kw, env, stbl, None)
            iface = (tname if (not al_truthy(is_t15)) else (tname + "Dyn[" + string_join(aargs, ", ") + "]"))
            ms_code = xar_t18b_go_wrap_methods(oms, wn, ty, bmap, env, stbl, kw, None)
            return ("type " + wn + " struct{ recv " + tystr + " }\n\n" + ms_code + "var _ " + iface + " = " + wn + "{}\n\n")

# Emit direct Go value-receiver methods on local struct `tystr` forwarding to per-impl functions.
# local
def xar_t18b_go_direct_methods(ds, tystr: str, base: str, env, stbl, kw, acc) -> str:
    if (ds is None):
        return bytes_concat(reverse(acc))
    else:
        d = head(ds)
        mlow = string_downcase(xar_impl_member_name(d))
        fn = xar_go_mod_fn_name((base + "-" + mlow), env, stbl, kw)
        params, has_ret, ret = xar_def_sig_parts(d)
        rest_ps = (tail(params) if pairp(params) else None)
        rargs = xar_go_sig_args(rest_ps, kw, None)
        all_args = ("x" if al_num_eq(al_len(rargs), 0) else ("x, " + rargs))
        return xar_t18b_go_direct_methods(tail(ds), tystr, base, env, stbl, kw, cons(
            ("func (x " + tystr + ") " + xar_go_sanitize_ident(mlow, kw) + "(" + xar_go_sig_params(rest_ps, env, stbl, kw, None, None) + ") " + (xar_go_render_ret_type(ret, kw, env, stbl) if al_truthy(has_ret) else "any") + " {\n" + "\treturn " + fn + "(" + all_args + ")\n}\n\n"),
            acc
        ))

# Emit wrapper methods on Go struct `wn` for all trait + supertrait methods.
# local
def xar_t18b_go_wrap_methods(oms, wn: str, ty, bmap, env, stbl, kw, acc) -> str:
    if (oms is None):
        return bytes_concat(reverse(acc))
    else:
        owner = head(head(oms))
        mdecl = tail(head(oms))
        otf = xar_trait_form_of(owner, stbl)
        is_t15 = xar_t15_trait_p(otf)
        cm = xar_env_curmod(env)
        mraw, params, has_ret, ret0 = xar_trait_method_parts(mdecl)
        rest_ps = (tail(params) if pairp(params) else None)
        rargs = xar_go_sig_args(rest_ps, kw, None)
        all_args = ("w.recv" if al_num_eq(al_len(rargs), 0) else ("w.recv, " + rargs))
        ret = xar_t18b_subst_assocs(ret0, bmap)
        call = (
            (xar_t15_go_witness_name(string_to_symbol(xar_key_base(owner)), [ty], kw, stbl) + "{}." + xar_t15_go_method_name(mraw, kw) + "(" + all_args + ")")
            if al_truthy(is_t15)
            else (xar_go_mod_fn_name(
                (xar_impl_base_raw_in(owner, cm, ty) + "-" + string_downcase(mraw)),
                env,
                stbl,
                kw
            ) + "(" + all_args + ")")
        )
        return xar_t18b_go_wrap_methods(tail(oms), wn, ty, bmap, env, stbl, kw, cons(
            ("func (w " + wn + ") " + xar_go_sanitize_ident(mraw, kw) + "(" + xar_go_sig_params(rest_ps, env, stbl, kw, None, None) + ") " + (xar_go_render_ret_type(ret, kw, env, stbl) if al_truthy(has_ret) else "any") + " {\n" + "\treturn " + call + "\n}\n\n"),
            acc
        ))

# Render `(__xar_t18b_dyn_pack meta expr)` in Go as `Source(e)` (or `Source(sourceDynI64{recv: e})`).
def xar_t18b_go_dyn_pack(args, env, stbl) -> str:
    meta = head(args)
    tkey = head(meta)
    cty = head(tail(meta))
    spec = nth(2, meta)
    ret_ty = nth(3, meta)
    kw = xar_env_kw(env)
    tf = xar_trait_form_of(tkey, stbl)
    e_str = xar_go_render_expr(head(tail(args)), env, stbl)
    iface = xar_t18b_render_dyn_type(ret_ty, "go", kw, env, stbl, None)
    if (tf is None):
        raise RuntimeError(("render: (pack-dyn " + format_sexp(spec) + ") for undeclared trait is not supported in go"))
    elif (cty is None):
        raise RuntimeError(("render: (pack-dyn " + format_sexp(spec) + ") requires a statically known receiver type in go"))
    elif ((not al_truthy(xar_t15_trait_p(tf))) and al_truthy(xar_t18b_go_local_struct_p(cty, env, stbl))):
        return (iface + "(" + e_str + ")")
    else:
        wn = xar_t18b_go_wrap_name(xar_go_trait_name_in(tkey, env, stbl, kw), cty, env, stbl, kw)
        return (iface + "(" + wn + "{recv: " + e_str + "})")

# Render `(__xar_t18b_dyn_call meta recv args...)` in Go as `d.readKey(k)` (direct slice index for `vec-ref`/`at`, narrowing `any` expressions when needed).
def xar_t18b_go_dyn_call(args, env, stbl) -> str:
    meta = head(args)
    mraw = str(nth(2, meta))
    spec = nth(3, meta)
    kw = xar_env_kw(env)
    recv_ast = head(tail(args))
    is_idx = (
        (
            (
                (pairp(tail(recv_ast)) and pairp(tail(tail(recv_ast))))
                if al_truthy(xar_str_eq2(string_downcase(str(head(recv_ast))), "vec-ref", "at"))
                else None
            )
            if symbolp(head(recv_ast))
            else None
        )
        if pairp(recv_ast)
        else None
    )
    iface = xar_t18b_render_dyn_type([sym("dyn"), spec], "go", kw, env, stbl, None)
    recv = ((xar_go_wrap_recv(xar_go_render_expr(head(tail(recv_ast)), env, stbl)) + "[" + xar_go_render_expr(nth(2, recv_ast), env, stbl) + "]") if al_truthy(is_idx) else (xar_go_wrap_recv(xar_go_render_expr(recv_ast, env, stbl)) if (symbolp(recv_ast) or (pairp(recv_ast) and al_eq(head(recv_ast), sym("__xar_t18b_dyn_pack")))) else ("alNarrow[" + iface + "](" + xar_go_render_expr(recv_ast, env, stbl) + ")")))
    vals = xar_go_render_expr_list(tail(tail(args)), env, stbl, None)
    return (recv + "." + xar_go_sanitize_ident(mraw, kw) + "(" + string_join(vals, ", ") + ")")

# Return the Go element type string when every element of a `list`/`vec` literal is a `__xar_t18b_dyn_pack` of the same dyn type.
def xar_t18b_go_dyn_list_elem(args, env, stbl):
    if (not pairp(args)):
        return None
    else:
        t0 = xar_t18b_pack_ret_ty(head(args))
        if ((not (t0 is None)) and
            al_truthy(xar_all_p(tail(args), (lambda a: al_equal(xar_t18b_pack_ret_ty(a), t0))))):
            return xar_t18b_render_dyn_type(t0, "go", xar_env_kw(env), env, stbl, None)
        else:
            return None

# Return true when `f` is a parameterized impl targeting a local generic struct `(StructName t1 ...)`.
def xar_t18b_go_pstruct_impl_p(f, env, stbl) -> bool:
    cs = xar_impl_cons(f)
    if ((cs is None) or (stbl is None)):
        return None
    else:
        _tr, ty = xar_impl_hdr(f)
        if (pairp(ty) and symbolp(head(ty)) and pairp(tail(ty))):
            low = string_downcase(str(head(ty)))
            cm = (None if (env is None) else xar_env_curmod(env))
            key = (
                (cm + "/" + low)
                if ((not (cm is None)) and (("__is_struct_" + cm + "/" + low) in stbl))
                else low
            )
            return (
                al_bool((("__is_struct_" + key) in stbl)) and
                al_bool((not (stbl.get(("__type_tparams_" + key)) is None)))
            )
        else:
            return None

# Return true when `ty` mentions any type parameter declared in `cs`.
# local
def xar_t18b_ty_mentions_any_p(ty, cs) -> bool:
    return xar_t18b_any_p(cs, (lambda c: xar_t18b_ty_mentions_p(ty, string_downcase(str((head(c) if pairp(c) else c))), None)))

# Return true when impl method `d` can dispatch via a monomorphic Go interface method on receiver param 0.
# local
def xar_t18b_go_pstruct_method_ok_p(d, ty, cs) -> bool:
    params, has_ret, ret = xar_def_sig_parts(d)
    return (
        (
            (
                al_bool((not al_truthy(xar_t18b_any_p(tail(params), (lambda p: (
                    lambda _pn, ht, pt:
                        (xar_t18b_ty_mentions_any_p(pt, cs) if al_truthy(ht) else None)
                )(*(xar_split_typed_item(p)))))))) and
                (
                    al_bool((not al_truthy(has_ret))) or
                    al_bool((not al_truthy(xar_t18b_ty_mentions_any_p(ret, cs))))
                )
            )
            if al_truthy((
                lambda _p0, ht0, ty0:
                    (al_equal(ty0, ty) if al_truthy(ht0) else None)
            )(*(xar_split_typed_item(head(params)))))
            else None
        )
        if pairp(params)
        else None
    )

# Go interface-method name for a parameterized generic struct impl (`alDispStoreStoreGet`).
# local
def xar_t18b_go_pstruct_mname(tkey: str, mlow: str, kw) -> str:
    return xar_go_sanitize_ident(("al-disp-" + xar_slash_to_dash(tkey) + "-" + mlow), kw)

# Format bare Go parameter types (`int64, string`) for an inline interface assertion signature.
# local
def xar_t18b_go_param_types(ps, env, stbl, kw, acc) -> str:
    if (not pairp(ps)):
        return string_join(reverse(acc), ", ")
    else:
        _ps, ht, ty = xar_split_typed_item(head(ps))
        return xar_t18b_go_param_types(tail(ps), env, stbl, kw, cons((xar_go_render_type(ty, kw, env, stbl) if al_truthy(ht) else "any"), acc))

# Go receiver declarations can name positional type variables, not partial or repeated type patterns.
# local
def xar_t18b_go_pstruct_bare_args_p(args, cs, seen) -> bool:
    if (args is None):
        return True
    else:
        arg = head(args)
        nm = (string_downcase(str(arg)) if symbolp(arg) else "")
        return (
            (
                (
                    xar_t18b_go_pstruct_bare_args_p(tail(args), cs, map_put(seen, nm, True))
                    if al_truthy(xar_t18b_any_p(cs, (lambda c: al_equal(nm, string_downcase(str((head(c) if pairp(c) else c)))))))
                    else None
                )
                if (not (nm in seen))
                else None
            )
            if (not al_equal(nm, ""))
            else None
        )

# Emit Go receiver methods on a local generic struct for a parameterized impl so multi-impl forwarders
# dispatch any instantiation (`Wrap[Adder]`, `Wrap[Fixed]`) safely, or fail closed if Go cannot express the pattern.
def xar_t18b_go_pstruct_methods(f, tkey: str, base: str, tvars, stbl_ip, env, stbl, kw) -> str:
    if (not al_truthy(xar_t18b_go_pstruct_impl_p(f, env, stbl))):
        return ""
    else:
        traw, ty = xar_impl_hdr(f)
        cs = xar_impl_cons(f)
        ds = xar_impl_members(f)
        bad = xar_filter(ds, (lambda d: al_bool((not al_truthy(xar_t18b_go_pstruct_method_ok_p(d, ty, cs))))))
        if (pairp(bad) or (not al_truthy(xar_t18b_go_pstruct_bare_args_p(tail(ty), cs, {})))):
            raise RuntimeError(("render: parameterized generic struct impl " + traw + " " + format_sexp(ty) + " is not supported in go"))
        else:
            recv_ty = xar_go_render_type(ty, kw, env, stbl_ip)
            targs = ("[" + string_join(tvars, ", ") + "]")
            return xar_t18b_go_pstruct_methods_loop(ds, tkey, base, recv_ty, targs, env, stbl, kw, None)

# Emit one Go receiver method per member of a parameterized generic struct impl.
# local
def xar_t18b_go_pstruct_methods_loop(ds, tkey: str, base: str, recv_ty: str, targs: str, env, stbl, kw, acc) -> str:
    if (ds is None):
        return bytes_concat(reverse(acc))
    else:
        d = head(ds)
        mlow = string_downcase(xar_impl_member_name(d))
        dm = xar_t18b_go_pstruct_mname(tkey, mlow, kw)
        fn = (xar_go_mod_fn_name((base + "-" + mlow), env, stbl, kw) + targs)
        params, has_ret, ret = xar_def_sig_parts(d)
        rest_ps = (tail(params) if pairp(params) else None)
        rargs = xar_go_sig_args(rest_ps, kw, None)
        all_args = ("x" if al_num_eq(al_len(rargs), 0) else ("x, " + rargs))
        return xar_t18b_go_pstruct_methods_loop(tail(ds), tkey, base, recv_ty, targs, env, stbl, kw, cons(
            ("func (x " + recv_ty + ") " + dm + "(" + xar_go_sig_params(rest_ps, env, stbl, kw, None, None) + ") " + (xar_go_render_ret_type(ret, kw, env, stbl) if al_truthy(has_ret) else "any") + " {\n" + "\treturn " + fn + "(" + all_args + ")\n}\n\n"),
            acc
        ))

# Emit a Go forwarder clause dispatching a parameterized generic struct impl through its monomorphic interface method,
# or `nil` when `f` is not a local generic struct impl.
def xar_t18b_go_pstruct_fwd_clause(f, d, tkey: str, mlow: str, fnames, vn: str, last: bool, ienv, stbl, kw):
    if (not al_truthy(xar_t18b_go_pstruct_impl_p(f, ienv, stbl))):
        return None
    else:
        traw, ty = xar_impl_hdr(f)
        cs = xar_impl_cons(f)
        if ((not al_truthy(xar_t18b_go_pstruct_method_ok_p(d, ty, cs))) or
            (fnames is None) or
            (not al_equal(vn, head(fnames)))):
            raise RuntimeError(("render: parameterized generic struct impl " + traw + " " + format_sexp(ty) + " is not supported in go"))
        else:
            params, has_ret, ret = xar_def_sig_parts(d)
            dm = xar_t18b_go_pstruct_mname(tkey, mlow, kw)
            rest_ps = (tail(params) if pairp(params) else None)
            ptys = xar_t18b_go_param_types(rest_ps, ienv, stbl, kw, None)
            rty = (xar_go_render_ret_type(ret, kw, ienv, stbl) if al_truthy(has_ret) else "any")
            iface = ("interface{ " + dm + "(" + ptys + ") " + rty + " }")
            aargs = xar_go_assert_args(tail(fnames), rest_ps, ienv, stbl, kw, None)
            if al_truthy(last):
                return ("\treturn " + vn + ".(" + iface + ")." + dm + "(" + aargs + ")\n")
            else:
                return ("\tif __w, ok := " + vn + ".(" + iface + "); ok {\n\t\treturn __w." + dm + "(" + aargs + ")\n\t}\n")

# Return the `(dyn ...)` result type of `e` when `e` is a `__xar_t18b_dyn_pack`, else `nil`.
# local
def xar_t18b_pack_ret_ty(e):
    if (pairp(e) and al_eq(head(e), sym("__xar_t18b_dyn_pack")) and pairp(tail(e))):
        return nth(3, head(tail(e)))
    else:
        return None

# Canonical Erlang atom tag identifying `(tkey, concrete-ty)` inside `{dyn, Tag, Recv}` (e.g. `source_mem`).
# local
def xar_t18b_erl_dyn_tag(tkey: str, ty, env, stbl, kw) -> str:
    return xar_erl_flat_fn_name((xar_key_base(tkey) + "-" + xar_ty_expr_label(ty)), None, kw, stbl)

# Canonical Erlang dispatcher function name `al_dyn_<trait>_<method>` for a dyn-used trait method.
# local
def xar_t18b_erl_dyn_fn(tkey: str, mraw: str, kw, stbl) -> str:
    return xar_erl_flat_fn_name(("al-dyn-" + xar_key_base(tkey) + "-" + string_downcase(mraw)), None, kw, stbl)

# Emit `al_dyn_<trait>_<method>({dyn, Tag, Recv}, ...)` Erlang dispatchers for a dyn-used trait at its last impl.
def xar_t18b_erl_dyn_dispatchers(tkey: str, recs, env, stbl) -> str:
    tf = xar_trait_form_of(tkey, stbl)
    if ((tf is None) or (not al_truthy(xar_t18b_trait_is_dyn_p(tf)))):
        return ""
    else:
        oms = xar_t18b_dyn_all_methods(tkey, stbl)
        kw = xar_erl_env_kw(env)
        return xar_t18b_erl_dyn_disp_loop(oms, tkey, recs, env, stbl, kw, None)

# Emit one `al_dyn_<trait>_<method>` function per method in `oms`.
# local
def xar_t18b_erl_dyn_disp_loop(oms, tkey: str, recs, env, stbl, kw, acc) -> str:
    if (oms is None):
        return bytes_concat(reverse(acc))
    else:
        owner = head(head(oms))
        mdecl = tail(head(oms))
        otf = xar_trait_form_of(owner, stbl)
        is_t15 = xar_t15_trait_p(otf)
        mraw, params, _hr, _rt = xar_trait_method_parts(mdecl)
        dname = xar_t18b_erl_dyn_fn(tkey, mraw, kw, stbl)
        pvars = xar_erl_param_vars((tail(params) if pairp(params) else None), None)
        clauses = xar_t18b_erl_dyn_clauses(dname, tkey, owner, string_downcase(mraw), is_t15, recs, pvars, kw, stbl, None)
        return xar_t18b_erl_dyn_disp_loop(tail(oms), tkey, recs, env, stbl, kw, cons(clauses, acc))

# Build the clauses of one `al_dyn_<trait>_<method>` Erlang dispatcher over every impl record in `recs`.
# local
def xar_t18b_erl_dyn_clauses(dname: str, tkey: str, owner: str, mlow: str, is_t15: bool, recs, pvars, kw, stbl, acc) -> str:
    if (recs is None):
        return bytes_concat(reverse(acc))
    else:
        rec = head(recs)
        f = xar_impl_rec_form(rec)
        imod = xar_impl_rec_mod(rec)
        last = al_bool((tail(recs) is None))
        _tr, ty = xar_impl_hdr(f)
        tag = xar_t18b_erl_dyn_tag(tkey, ty, None, stbl, kw)
        call_fn = (
            xar_t15_erl_impl_fn_raw(mlow, xar_t15_impl_types(f), kw, stbl)
            if al_truthy(is_t15)
            else xar_erl_flat_fn_name((xar_impl_base_raw_in(owner, imod, ty) + "-" + mlow), imod, kw, stbl)
        )
        a_list = ("Recv" if (pvars is None) else ("Recv, " + string_join(pvars, ", ")))
        h_args = (
            ("{dyn, " + tag + ", Recv}")
            if (pvars is None)
            else ("{dyn, " + tag + ", Recv}, " + string_join(pvars, ", "))
        )
        cl = (dname + "(" + h_args + ") ->\n    " + call_fn + "(" + a_list + ")" + (".\n\n" if al_truthy(last) else ";\n"))
        return xar_t18b_erl_dyn_clauses(dname, tkey, owner, mlow, is_t15, tail(recs), pvars, kw, stbl, cons(cl, acc))

# Render `(__xar_t18b_dyn_pack meta expr)` in Erlang as `{dyn, <tag>, <E>}` per Design Section 10.2.
def xar_t18b_erl_dyn_pack(args, env, stbl):
    meta = head(args)
    tkey = head(meta)
    cty = head(tail(meta))
    spec = nth(2, meta)
    kw = xar_erl_env_kw(env)
    tf = xar_trait_form_of(tkey, stbl)
    if ((tf is None) or (cty is None)):
        raise RuntimeError(("render: (pack-dyn " + format_sexp(spec) + ") requires a statically known receiver type in erl"))
    else:
        hit = xar_t18b_find_impl_for_ty(xar_trait_impl_recs(tkey, stbl), xar_ty_expr_label(cty), xar_t15_nat_pattern_label(cty))
        if (hit is None):
            raise RuntimeError(("render: (pack-dyn " + format_sexp(spec) + ") has no matching impl for " + format_sexp(cty) + " in erl"))
        else:
            _t, ity = xar_impl_hdr(xar_impl_rec_form(hit))
            es, u1 = xar_erl_expr(head(tail(args)), env, stbl, None, 0)
            return (("{dyn, " + xar_t18b_erl_dyn_tag(tkey, ity, env, stbl, kw) + ", " + es + "}"), u1)

# Render `(__xar_t18b_dyn_call meta recv args...)` in Erlang as `al_dyn_<trait>_<method>(Recv, Args...)`.
def xar_t18b_erl_dyn_call(args, env, stbl):
    meta = head(args)
    tkey = head(meta)
    mraw = str(nth(2, meta))
    kw = xar_erl_env_kw(env)
    dname = xar_t18b_erl_dyn_fn(tkey, mraw, kw, stbl)
    avals, u1 = xar_erl_expr_list(tail(args), env, stbl, None)
    return ((dname + "(" + string_join(avals, ", ") + ")"), u1)

# Build the C++20 `make_<trait>_dyn` factory function name for trait `traw` in `env`/`stbl`.
# local
def xar_t18b_cpp_make_dyn_name(traw: str, env, stbl, kw) -> str:
    tkey = xar_resolve_trait_key_env(traw, env, stbl)
    tmod = xar_key_mod(tkey)
    cm = (None if (env is None) else xar_env_curmod(env))
    fn = xar_cpp_sanitize_ident(("make-" + xar_key_base(tkey) + "-dyn"), kw)
    if ((tmod is None) or al_equal(tmod, cm)):
        return fn
    else:
        return (xar_cpp_fmt_mod_path(tmod, kw) + "::" + fn)

# Emit C++20 `SourceDyn` base class, `SourceDynModel<T>` wrapper, and `make_source_dyn<T>` factory for a dyn-used trait.
def xar_t18b_cpp_dyn_companion(f, env, stbl) -> str:
    if (not al_truthy(xar_t18b_trait_is_dyn_p(f))):
        return ""
    else:
        traw, tyvar = xar_trait_hdr(f)
        kw = xar_env_kw(env)
        tkey = xar_resolve_trait_key_env(traw, env, stbl)
        cname = xar_cpp_trait_name_in(traw, env, stbl, kw)
        dname = (cname + "Dyn")
        mname = (cname + "DynModel")
        mk = xar_cpp_sanitize_ident(("make-" + xar_key_base(tkey) + "-dyn"), kw)
        is_t15 = xar_t15_trait_p(f)
        anames = xar_t15_nat_trait_assoc_names(f)
        avars = xar_map_list(anames, (lambda a: xar_pascal_ident(str(a), kw)))
        tpset = xar_t18b_assoc_tpset(anames, avars, {})
        abmap = xar_t18b_assoc_bind_map(xar_map_list(anames, (lambda a: cons(a, a))), {})
        stbl_tp = xar_stbl_with_tpset(stbl, tpset)
        oms = xar_t18b_dyn_all_methods(tkey, stbl)
        tpl_base = (
            ""
            if (avars is None)
            else ("template <" + string_join(xar_map_list(avars, (lambda v: ("typename " + v))), ", ") + ">\n")
        )
        base_targs = (
            ""
            if (anames is None)
            else ("<" + string_join(
                xar_map_list(anames, (lambda a: ("typename " + cname + "<T>::" + xar_pascal_ident(str(a), kw)))),
                ", "
            ) + ">")
        )
        base_inst = (dname + base_targs)
        vdecls = xar_t18b_cpp_dyn_vdecls(oms, abmap, env, stbl_tp, kw, tpset, None)
        overs = xar_t18b_cpp_dyn_overrides(oms, cname, tyvar, is_t15, anames, env, stbl_tp, kw, tpset, None)
        return (tpl_base + "struct " + dname + " {\n" + "  virtual ~" + dname + "() = default;\n" + vdecls + "};\n\n" + "template <typename T>\n" + "struct " + mname + " final : " + base_inst + " {\n" + "  T recv;\n" + "  explicit " + mname + "(T r) : recv(std::move(r)) {}\n" + overs + "};\n\n" + "template <typename T>\n" + "[[nodiscard]] inline std::shared_ptr<" + base_inst + "> " + mk + "(T x) {\n" + "  return std::make_shared<" + mname + "<std::decay_t<T>>>(std::move(x));\n" + "}\n\n")

# Render pure-virtual method declarations inside C++20 `struct <Trait>Dyn`.
# local
def xar_t18b_cpp_dyn_vdecls(oms, abmap, env, stbl, kw, tpset, acc) -> str:
    if (oms is None):
        return bytes_concat(reverse(acc))
    else:
        mraw, params, has_ret, ret0 = xar_trait_method_parts(tail(head(oms)))
        rest_ps = (tail(params) if pairp(params) else None)
        pstr = xar_t18b_cpp_dyn_params(rest_ps, abmap, env, stbl, kw, tpset, None)
        ret = (xar_t18b_subst_assocs(ret0, abmap) if al_truthy(has_ret) else None)
        rstr = (xar_cpp_render_type_tp(ret, kw, env, stbl, tpset) if al_truthy(has_ret) else "AlVal")
        return xar_t18b_cpp_dyn_vdecls(tail(oms), abmap, env, stbl, kw, tpset, cons(
            ("  virtual " + rstr + " " + xar_cpp_sanitize_ident(mraw, kw) + "(" + pstr + ") const = 0;\n"),
            acc
        ))

# Render override method definitions inside C++20 `struct <Trait>DynModel<T>`.
# local
def xar_t18b_cpp_dyn_overrides(oms, cname: str, tyvar: str, is_t15: bool, anames, env, stbl, kw, tpset, acc) -> str:
    if (oms is None):
        return bytes_concat(reverse(acc))
    else:
        owner = head(head(oms))
        mdecl = tail(head(oms))
        omod = xar_key_mod(owner)
        q_pfx = ("::" if (omod is None) else (xar_cpp_fmt_mod_path(omod, kw) + "::"))
        mraw, params, has_ret, ret = xar_trait_method_parts(mdecl)
        rest_ps = (tail(params) if pairp(params) else None)
        m_tpset = xar_t18b_cpp_model_tpset(anames, cname, ({} if al_equal(tyvar, "") else map_put({}, tyvar, "T")))
        m_stbl = xar_stbl_with_tpset(stbl, m_tpset)
        pstr = xar_t18b_cpp_dyn_params(rest_ps, None, env, m_stbl, kw, m_tpset, None)
        mnm = xar_cpp_sanitize_ident(mraw, kw)
        rstr = (xar_cpp_render_type_tp(ret, kw, env, m_stbl, m_tpset) if al_truthy(has_ret) else "AlVal")
        a_exprs = xar_map_list(
            rest_ps,
            (lambda p: (
                lambda ps, _h, _t:
                    ("std::move(" + xar_cpp_sanitize_ident(str(ps), kw) + ")")
            )(*(xar_split_typed_item(p))))
        )
        call_args = ("recv" if (a_exprs is None) else ("recv, " + string_join(a_exprs, ", ")))
        callee = ((cname + "<T>::" + mnm) if al_truthy(is_t15) else (q_pfx + mnm))
        return xar_t18b_cpp_dyn_overrides(tail(oms), cname, tyvar, is_t15, anames, env, stbl, kw, tpset, cons(
            ("  " + rstr + " " + mnm + "(" + pstr + ") const override {\n" + "    return " + callee + "(" + call_args + ");\n  }\n"),
            acc
        ))

# Build `assoc-low -> typename Trait<T>::Assoc` substitution map for C++20 `DynModel<T>` overrides.
# local
def xar_t18b_cpp_model_tpset(anames, cname: str, acc):
    if (anames is None):
        return acc
    else:
        a = head(anames)
        return xar_t18b_cpp_model_tpset(tail(anames), cname, map_put(acc, string_downcase(str(a)), ("typename " + cname + "<T>::" + xar_pascal_ident(str(a), {}))))

# Format parameter declarations for a C++20 virtual method signature.
# local
def xar_t18b_cpp_dyn_params(ps, abmap, env, stbl, kw, tpset, acc) -> str:
    if (not pairp(ps)):
        return string_join(reverse(acc), ", ")
    else:
        psym, ht, ty0 = xar_split_typed_item(head(ps))
        ty = (xar_t18b_subst_assocs(ty0, abmap) if (al_truthy(ht) and (not (abmap is None))) else ty0)
        tstr = (xar_cpp_render_type_tp(ty, kw, env, stbl, tpset) if al_truthy(ht) else "AlVal")
        return xar_t18b_cpp_dyn_params(tail(ps), abmap, env, stbl, kw, tpset, cons((tstr + " " + xar_cpp_sanitize_ident(str(psym), kw)), acc))

# Render `(__xar_t18b_dyn_pack meta expr)` in C++20 as `make_<trait>_dyn(expr)` per Design Section 10.2.
def xar_t18b_cpp_dyn_pack(args, env, stbl) -> str:
    meta = head(args)
    tkey = head(meta)
    kw = xar_env_kw(env)
    mk = xar_t18b_cpp_make_dyn_name(tkey, env, stbl, kw)
    return (mk + "(" + xar_cpp_render_expr(head(tail(args)), env, stbl) + ")")

# Render `(__xar_t18b_dyn_call meta recv args...)` in C++20 as `d->method(args...)`.
def xar_t18b_cpp_dyn_call(args, env, stbl) -> str:
    meta = head(args)
    mraw = str(nth(2, meta))
    kw = xar_env_kw(env)
    recv = xar_cpp_wrap_recv(xar_cpp_render_expr(head(tail(args)), env, stbl))
    vals = xar_cpp_render_expr_list(tail(tail(args)), env, stbl, None)
    return (recv + "->" + xar_cpp_sanitize_ident(mraw, kw) + "(" + string_join(vals, ", ") + ")")

# Return the C++20 element type when every element of a `list`/`vec` literal is a `__xar_t18b_dyn_pack` of the same dyn type.
def xar_t18b_cpp_dyn_list_elem(args, env, stbl):
    if (not pairp(args)):
        return None
    else:
        t0 = xar_t18b_pack_ret_ty(head(args))
        if ((not (t0 is None)) and
            al_truthy(xar_all_p(tail(args), (lambda a: al_equal(xar_t18b_pack_ret_ty(a), t0))))):
            return xar_t18b_render_dyn_type(t0, "cpp", xar_env_kw(env), env, stbl, None)
        else:
            return None

# Render a dyn-used Swift `protocol` with receiver-less methods (and primary associated types when present).
def xar_t18b_sw_dyn_trait(f, lvl: int, env, stbl) -> str:
    traw, _tyvar = xar_trait_hdr(f)
    kw = xar_env_kw(env)
    pad = xar_sw_indent(lvl)
    tname = xar_sw_lookup_pascal(traw, env, stbl, kw)
    sups = xar_map_list(xar_trait_super_raws(f), (lambda r: xar_sw_lookup_pascal(r, env, stbl, kw)))
    anames = xar_t15_nat_trait_assoc_names(f)
    avars = xar_map_list(anames, (lambda a: xar_pascal_ident(str(a), kw)))
    tpset = xar_t18b_assoc_tpset(anames, avars, {})
    stbl_tp = xar_stbl_with_tpset(stbl, tpset)
    at_lines = bytes_concat(xar_map_list(avars, (lambda v: (xar_sw_indent(al_wrap((lvl + 1))) + "associatedtype " + v + "\n"))))
    ms_code = xar_t18b_sw_dyn_methods(xar_trait_methods(f), al_wrap((lvl + 1)), env, stbl_tp, kw, tpset, None)
    return (xar_t18b_trait_eff_comment(f, (pad + "// ")) + pad + "protocol " + tname + ("" if (avars is None) else ("<" + string_join(avars, ", ") + ">")) + ("" if (sups is None) else (": " + string_join(sups, ", "))) + " {\n" + at_lines + ms_code + pad + "}\n\n")

# Render receiver-less Swift protocol method signatures for a dyn-used trait.
# local
def xar_t18b_sw_dyn_methods(ms, lvl: int, env, stbl, kw, tpset, acc) -> str:
    if (ms is None):
        return bytes_concat(reverse(acc))
    else:
        mraw, params, has_ret, ret = xar_trait_method_parts(head(ms))
        rest_ps = (tail(params) if pairp(params) else None)
        pn, pt, _hr, _pr, _uq, _e2 = xar_sw_bind_params(rest_ps, None, env, stbl)
        rty = (xar_sw_render_type_tp(ret, kw, env, stbl, tpset) if al_truthy(has_ret) else "Any")
        return xar_t18b_sw_dyn_methods(tail(ms), lvl, env, stbl, kw, tpset, cons(
            (xar_sw_indent(lvl) + "func " + xar_sw_sanitize_ident(mraw, kw) + "(" + xar_sw_fmt_fn_params(pn, pt, None, None) + ") -> " + rty + "\n"),
            acc
        ))

# Render `(__xar_t18b_dyn_pack meta expr)` in Swift as `(e as any Source)` per Design Section 10.2.
def xar_t18b_sw_dyn_pack(args, env, stbl) -> str:
    meta = head(args)
    ret_ty = nth(3, meta)
    e_str = xar_sw_render_expr(head(tail(args)), env, stbl)
    dty = xar_t18b_render_dyn_type(ret_ty, "swift", xar_env_kw(env), env, stbl, None)
    return ("(" + e_str + " as " + dty + ")")

# Render `(__xar_t18b_dyn_call meta recv args...)` in Swift as `d.method(args...)`.
def xar_t18b_sw_dyn_call(args, env, stbl) -> str:
    meta = head(args)
    mraw = str(nth(2, meta))
    kw = xar_env_kw(env)
    recv = xar_sw_render_expr(head(tail(args)), env, stbl)
    vals = xar_sw_render_expr_list(tail(tail(args)), env, stbl, None)
    return (recv + "." + xar_sw_sanitize_ident(mraw, kw) + "(" + string_join(vals, ", ") + ")")

# Render a dyn-used Kotlin `interface` with receiver-less methods (and associated type params when present).
def xar_t18b_kt_dyn_trait(f, lvl: int, env, stbl) -> str:
    traw, _tyvar = xar_trait_hdr(f)
    kw = xar_env_kw(env)
    pad = xar_kt_indent(lvl)
    tname = xar_kt_lookup_pascal(traw, env, stbl, kw)
    sups = xar_map_list(xar_trait_super_raws(f), (lambda r: xar_kt_lookup_pascal(r, env, stbl, kw)))
    anames = xar_t15_nat_trait_assoc_names(f)
    avars = xar_map_list(anames, (lambda a: xar_pascal_ident(str(a), kw)))
    tpset = xar_t18b_assoc_tpset(anames, avars, {})
    stbl_tp = xar_stbl_with_tpset(stbl, tpset)
    ms_code = xar_t18b_kt_dyn_methods(xar_trait_methods(f), al_wrap((lvl + 1)), env, stbl_tp, kw, tpset, None)
    return (xar_t18b_trait_eff_comment(f, (pad + "// ")) + pad + "interface " + tname + ("" if (avars is None) else ("<" + string_join(avars, ", ") + ">")) + ("" if (sups is None) else (" : " + string_join(sups, ", "))) + " {\n" + ms_code + pad + "}\n\n")

# Render receiver-less Kotlin interface method signatures for a dyn-used trait.
# local
def xar_t18b_kt_dyn_methods(ms, lvl: int, env, stbl, kw, tpset, acc) -> str:
    if (ms is None):
        return bytes_concat(reverse(acc))
    else:
        mraw, params, has_ret, ret = xar_trait_method_parts(head(ms))
        rest_ps = (tail(params) if pairp(params) else None)
        pn, pt, _hr, _pr, _uq, _e2 = xar_kt_bind_params(rest_ps, None, env, stbl)
        rty = (xar_kt_render_type_tp(ret, kw, env, stbl, tpset) if al_truthy(has_ret) else "Any?")
        return xar_t18b_kt_dyn_methods(tail(ms), lvl, env, stbl, kw, tpset, cons(
            (xar_kt_indent(lvl) + "fun " + xar_kt_sanitize_ident(mraw, kw) + "(" + xar_kt_fmt_fn_params(pn, pt, None, None) + "): " + rty + "\n"),
            acc
        ))

# Render `(__xar_t18b_dyn_pack meta expr)` in Kotlin as `(e as Source)` per Design Section 10.2.
def xar_t18b_kt_dyn_pack(args, env, stbl) -> str:
    meta = head(args)
    ret_ty = nth(3, meta)
    e_str = xar_kt_render_expr(head(tail(args)), env, stbl)
    dty = xar_t18b_render_dyn_type(ret_ty, "kotlin", xar_env_kw(env), env, stbl, None)
    return ("(" + e_str + " as " + dty + ")")

# Render `(__xar_t18b_dyn_call meta recv args...)` in Kotlin as `d.method(args...)`.
def xar_t18b_kt_dyn_call(args, env, stbl) -> str:
    meta = head(args)
    mraw = str(nth(2, meta))
    kw = xar_env_kw(env)
    recv = xar_kt_render_expr(head(tail(args)), env, stbl)
    vals = xar_kt_render_expr_list(tail(tail(args)), env, stbl, None)
    return (recv + "." + xar_kt_sanitize_ident(mraw, kw) + "(" + string_join(vals, ", ") + ")")

# Render each method of a Kotlin dyn-used T15 witness object/class without `override`.
# local
def xar_t18b_kt_dyn_impl_methods(ds, lvl: int, env, stbl, acc) -> str:
    if (not pairp(ds)):
        return xar_t15_sk_trim_trail_nl(bytes_concat(reverse(acc)))
    else:
        return xar_t18b_kt_dyn_impl_methods(tail(ds), lvl, env, stbl, cons(xar_kt_render_defun_env(head(ds), "pub", lvl, env, stbl), acc))

# Render a T15 `(impl ...)` for a dyn-used trait (such as `Seq` with `(:type Elem)`) as a plain Kotlin witness
# `object`/`class` so it does not clash with the receiver-less `interface Seq<Elem>` dyn surface.
def xar_t18b_kt_dyn_t15_impl(f, lvl: int, env, stbl) -> str:
    kw = xar_env_kw(env)
    pad = xar_kt_indent(lvl)
    trait_sym = xar_t15_impl_trait(f)
    impl_tys = xar_t15_impl_types(f)
    cons_list = xar_impl_cons(f)
    is_param = pairp(cons_list)
    wname = xar_t15_kt_witness_name(trait_sym, impl_tys, True, None, env, stbl)
    raw_tps = (
        xar_tparam_strs(xar_map_list(cons_list, xar_t15_sk_cons_sym), None)
        if al_truthy(is_param)
        else None
    )
    tvars, impl_tp = xar_disambig_tparams(raw_tps, kw, True)
    stbl_im = xar_stbl_with_tpset(stbl, impl_tp)
    tdecl = ("" if (tvars is None) else ("<" + string_join(tvars, ", ") + ">"))
    rcmt = (
        xar_t15_sk_requires_cmt(cons_list, ({} if (impl_tp is None) else impl_tp), pad)
        if al_truthy(is_param)
        else ""
    )
    kw_decl = ("class " if al_truthy(is_param) else "object ")
    return (rcmt + pad + kw_decl + wname + tdecl + " {\n" + xar_t18b_kt_dyn_impl_methods(xar_impl_members(f), al_wrap((lvl + 1)), env, stbl_im, None) + pad + "}\n\n")

