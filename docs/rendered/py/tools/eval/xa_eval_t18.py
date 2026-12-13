# [Alien pure view (python) | 114 fns, 0 structs | 10 effectful]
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
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Unique sentinel marking pending Phase 2 record defaults inside a Phase 1 lenv prefix.
def xae_t18_dflt_tag():
    return None

# True when `pat` is a `(record ...)` pattern form.
def xae_t18_rec_pat_p(pat) -> bool:
    return (
        pairp(pat) and
        (
            symbolp(head(pat)) and
            (al_bool((not (head(pat) is None))) and al_equal(string_downcase(str(head(pat))), "record"))
        )
    )

# True when `pat` is a `(: ...)` type pattern form.
def xae_t18_ty_pat_p(pat) -> bool:
    return (
        pairp(pat) and
        (
            symbolp(head(pat)) and
            (al_bool((not (head(pat) is None))) and al_equal(string_downcase(str(head(pat))), ":"))
        )
    )

# True when `x` is a valid non-nil, non-t, non-`_`, non-keyword variable symbol for binding forms.
def xae_t18_valid_var_sym_p(x) -> bool:
    if ((x is None) or al_eq(x, True) or (not symbolp(x))):
        return None
    else:
        s = string_downcase(str(x))
        return (
            al_bool((not al_equal(s, "nil"))) and
            (
                al_bool((not al_equal(s, "t"))) and
                (al_bool((not al_equal(s, "_"))) and al_bool((not al_truthy(xae_t15_kw_sym_p(s)))))
            )
        )

# True when `x` is the symbol `t` or `nil` (returns "t", "nil", or nil).
# local
def xae_t18_bool_lit_name(x):
    if (x is None):
        return "nil"
    elif al_eq(x, True):
        return "t"
    elif symbolp(x):
        s = string_downcase(str(x))
        if al_equal(s, "nil"):
            return "nil"
        elif al_equal(s, "t"):
            return "t"
        else:
            return None
    else:
        return None

# Validates the binder slot of `(:k :opt x dflt)`, rejecting t/nil (pun diagnostic) and refutable patterns.
# local
def xae_t18_chk_dflt_binder(fp, k, x, allow_adt, dvar_p) -> bool:
    bl = xae_t18_bool_lit_name(x)
    if (not (bl is None)):
        return xae_raise(("Match error: record pattern pun " + xae_format_sexp(fp) + " cannot bind " + bl + "; write (" + xae_format_sexp(k) + " name)"))
    elif (not symbolp(x)):
        return xae_raise(("Match error: record pattern default for " + xae_format_sexp(k) + " needs a binder or _ (a refutable pattern cannot follow a default)"))
    elif al_truthy((lambda low: (dvar_p(low) if (not al_equal(low, "_")) else None))(string_downcase(str(x)))):
        return xae_raise(("Match error: record pattern default for " + string_downcase(str(k)) + " needs a binder or _ (a variant is not a binder)"))
    else:
        return True

# Raises the canonical malformed record field pattern diagnostic for `fp`.
# local
def xae_t18_bad_fpat(fp):
    return xae_raise(("Match error: malformed record field pattern " + xae_format_sexp(fp) + ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"))

# True when `x` is the keyword symbol `:opt` (case-insensitive).
# local
def xae_t18_opt_kw_p(x) -> bool:
    return (symbolp(x) and (al_bool((not (x is None))) and al_equal(string_downcase(str(x)), ":opt")))

# Parses one record field pattern into `#(klow ksym mode subpat dflt fp)` with exact Section 6 diagnostics.
# local
def xae_t18_parse_fpat(fp, seen, in_or: bool, allow_adt: bool, dvar_p):
    n = (xae_proper_list_len_loop(fp, 0) if pairp(fp) else -1)
    if ((n < 1) or (n > 4)):
        return xae_t18_bad_fpat(fp)
    else:
        k = head(fp)
        klow = (string_downcase(str(k)) if (symbolp(k) and (not (k is None))) else "")
        if (not al_truthy(xae_t15_kw_sym_p(klow))):
            return xae_raise(("Match error: record pattern key must be a keyword symbol, got " + xae_format_sexp(k)))
        elif (klow in seen):
            return xae_raise(("Match error: duplicate record pattern key " + xae_format_sexp(k)))
        elif al_num_eq(n, 1):
            ks = str(k)
            bstr = al_sub(ks, 1, al_len(ks))
            blow = string_downcase(bstr)
            if (al_equal(blow, "t") or al_equal(blow, "nil")):
                return xae_raise(("Match error: record pattern pun " + xae_format_sexp(fp) + " cannot bind " + blow + "; write (" + xae_format_sexp(k) + " name)"))
            elif ((not al_equal(blow, "_")) and al_truthy(dvar_p(blow))):
                return xae_raise(("Match error: record pattern pun (" + klow + ") names a variant; write (" + klow + " name)"))
            else:
                return [klow, string_to_symbol(klow), sym("pun"), string_to_symbol(bstr), None, fp]
        elif al_num_eq(n, 2):
            if al_truthy(xae_t18_opt_kw_p(head(tail(fp)))):
                return xae_t18_bad_fpat(fp)
            else:
                return [klow, string_to_symbol(klow), sym("req"), head(tail(fp)), None, fp]
        elif al_num_eq(n, 3):
            if (not al_truthy(xae_t18_opt_kw_p(head(tail(fp))))):
                return xae_t18_bad_fpat(fp)
            else:
                return [klow, string_to_symbol(klow), sym("opt"), nth(2, fp), None, fp]
        else:
            if (not al_truthy(xae_t18_opt_kw_p(head(tail(fp))))):
                return xae_t18_bad_fpat(fp)
            elif al_truthy(in_or):
                return xae_raise("Match error: record pattern defaults are not allowed inside an or pattern")
            else:
                xae_t18_chk_dflt_binder(fp, k, nth(2, fp), allow_adt, dvar_p)
                return [klow, string_to_symbol(klow), sym("dflt"), nth(2, fp), nth(3, fp), fp]

# Walks `(cdr pat)` of a `(record ...)` pattern into `#(closed fields)` in written order.
# local
def xae_t18_parse_rec_loop(xs, seen, acc, in_or: bool, allow_adt: bool, dvar_p):
    if (xs is None):
        return [True, reverse(acc)]
    else:
        el = head(xs)
        rest = tail(xs)
        if (symbolp(el) and (not (el is None)) and al_equal(string_downcase(str(el)), "&open")):
            if (rest is None):
                return [None, reverse(acc)]
            else:
                return xae_raise("Match error: &open must end a record pattern")
        else:
            fld = xae_t18_parse_fpat(el, seen, in_or, allow_adt, dvar_p)
            return xae_t18_parse_rec_loop(rest, map_put(seen, al_at(fld, 0), True), cons(fld, acc), in_or, allow_adt, dvar_p)

# Validates and parses `(record fpat ... [&open])` into `#(closed fields)`.
def xae_t18_parse_rec_pat(pat, in_or: bool, allow_adt: bool, dvar_p):
    if (not al_truthy(xae_proper_list_p(tail(pat)))):
        return xae_raise("match: invalid pattern list")
    else:
        return xae_t18_parse_rec_loop(tail(pat), {}, None, in_or, allow_adt, dvar_p)

# Validates and parses `(: p T)` into `(p . T)`, raising the exact Section 6 diagnostic if malformed.
def xae_t18_parse_ty_pat(pat):
    if (pairp(pat) and
        al_truthy(xae_proper_list_p(tail(pat))) and
        al_num_eq(xae_proper_list_len_loop(tail(pat), 0), 2)):
        return cons(head(tail(pat)), nth(2, pat))
    else:
        return xae_raise(("Match error: type pattern expects (: pattern type), got " + xae_format_sexp(pat)))

# Extracts the active generic type-parameter map from an evaluator lexical environment, or an empty map.
def xae_t18_lenv_tpset(lenv):
    hit = xae_lenv_find(sym("__xa_tscope"), lenv)
    if (pairp(hit) and pairp(tail(hit))):
        return head(tail(hit))
    else:
        return {}

# Evaluates a builtin leaf type name against `val`, returning `(ok . bool)` or `'unknown` if not a builtin leaf.
# local
def xae_t18_leaf_test(s: str, val):
    if (al_equal(s, "i64") or al_equal(s, "fixnum")):
        return cons(sym("ok"), ((xae_fix61p(val) if (not f64p(val)) else None) if numberp(val) else None))
    elif (al_equal(s, "int") or al_equal(s, "integer")):
        return cons(sym("ok"), (numberp(val) and al_bool((not f64p(val)))))
    elif (al_equal(s, "num") or al_equal(s, "number")):
        return cons(sym("ok"), (numberp(val) or f64p(val)))
    elif (al_equal(s, "f64") or al_equal(s, "float")):
        return cons(sym("ok"), f64p(val))
    elif (al_equal(s, "str") or al_equal(s, "string")):
        return cons(sym("ok"), stringp(val))
    elif (al_equal(s, "sym") or al_equal(s, "symbol")):
        return cons(sym("ok"), (symbolp(val) and al_bool((not (val is None)))))
    elif (al_equal(s, "bool") or al_equal(s, "boolean")):
        return cons(sym("ok"), (al_eq(val, True) or al_bool((val is None))))
    elif al_equal(s, "nil"):
        return cons(sym("ok"), al_bool((val is None)))
    elif al_equal(s, "any"):
        return cons(sym("ok"), True)
    elif al_equal(s, "list"):
        return cons(sym("ok"), (al_bool((val is None)) or pairp(val)))
    elif al_equal(s, "pair"):
        return cons(sym("ok"), pairp(val))
    elif (al_equal(s, "vec") or al_equal(s, "vector") or al_equal(s, "tuple")):
        return cons(sym("ok"), xae_vecp(val))
    elif al_equal(s, "pvec"):
        return cons(sym("ok"), (pvecp(val) if al_truthy(xae_plain_vec_p(val)) else None))
    elif al_equal(s, "map"):
        return cons(sym("ok"), xae_mapp(val))
    elif al_equal(s, "strbuf"):
        return cons(sym("ok"), strbufp(val))
    elif al_equal(s, "slice"):
        return cons(sym("ok"), slicep(val))
    elif (al_equal(s, "fn") or al_equal(s, "function")):
        return cons(sym("ok"), (al_bool((not al_truthy(xae_futurep(val)))) if al_truthy(functionp(val)) else None))
    elif al_equal(s, "pid"):
        return cons(sym("ok"), pidp(val))
    elif al_equal(s, "future"):
        return cons(sym("ok"), xae_futurep(val))
    elif al_equal(s, "i64-vec"):
        return cons(sym("ok"), al_bool(isinstance(val, list)))
    elif al_equal(s, "f64-vec"):
        return cons(sym("ok"), al_bool(isinstance(val, list)))
    elif al_equal(s, "f32-vec"):
        return cons(sym("ok"), al_bool(isinstance(val, list)))
    elif al_equal(s, "i32-vec"):
        return cons(sym("ok"), al_bool(isinstance(val, list)))
    elif al_equal(s, "u8-vec"):
        return cons(sym("ok"), al_bool(isinstance(val, list)))
    else:
        return sym("unknown")

# True when `s` is a testable builtin leaf type name.
# local
def xae_t18_builtin_leaf_p(s: str) -> bool:
    return pairp(xae_t18_leaf_test(s, None))

# Tests `val` against a nominal struct, newtype, or ADT name in `smap`, returning `(ok . bool)` or `'unknown`.
# local
def xae_t18_nominal_test(nm, val, smap):
    st = xae_struct_lookup(nm, smap)
    if (not (st is None)):
        return cons(
            sym("ok"),
            al_bool((not (xae_pattern_payload(val, head(st), al_wrap((tail(st) + 1)), smap) is None)))
        )
    else:
        low = string_downcase(str(nm))
        dt = smap.get(string_to_symbol(("__dtype:" + low)))
        if al_truthy(xae_t21a_is_newtype_p(low, smap)):
            return cons(sym("ok"), xae_t21a_type_pat_test(low, val, smap))
        elif (dt is None):
            return sym("unknown")
        else:
            return cons(
                sym("ok"),
                (
                    (
                        (
                            lambda tg:
                                (
                                    (
                                        (
                                            (al_bool((tg >= head(dt))) and al_bool((tg < al_wrap((head(dt) + tail(dt))))))
                                            if al_truthy(xae_fix61p(tg))
                                            else None
                                        )
                                        if (not f64p(tg))
                                        else None
                                    )
                                    if numberp(tg)
                                    else None
                                )
                        )(al_at(val, 0))
                        if (al_len(val) >= 1)
                        else None
                    )
                    if al_truthy(xae_plain_vec_p(val))
                    else None
                )
            )

# Tests every field of a parsed record type against map value `val` using strict T18 field tests.
# local
def xae_t18_rectype_fields_test(fields, val, smap, tpset, present_cnt: int):
    if (fields is None):
        return (True, present_cnt)
    else:
        f = head(fields)
        ksym = string_to_symbol(al_at(f, 0))
        optp = al_at(f, 1)
        ft = al_at(f, 2)
        fv = val.get(ksym)
        pres = (True if al_truthy(fv) else al_bool((ksym in val)))
        if ((not al_truthy(optp)) and (not al_truthy(pres))):
            return (None, 0)
        elif (not al_truthy(pres)):
            return xae_t18_rectype_fields_test(tail(fields), val, smap, tpset, present_cnt)
        elif (not al_truthy(xae_t18_type_test_p(ft, fv, smap, tpset))):
            return (None, 0)
        else:
            return xae_t18_rectype_fields_test(tail(fields), val, smap, tpset, al_wrap((present_cnt + 1)))

# Tests an `(or T1 ...)` type pattern member list against `val`.
# local
def xae_t18_or_type_test(ts, val, smap, tpset) -> bool:
    if (ts is None):
        return None
    elif al_truthy(xae_t18_type_test_p(head(ts), val, smap, tpset)):
        return True
    else:
        return xae_t18_or_type_test(tail(ts), val, smap, tpset)

# Tests a compound expanded type `(hs ...)` against `val` per Contract Section 3.
# local
def xae_t18_compound_type_test(ty, raw_ty, val, smap, tpset) -> bool:
    hd = head(ty)
    args = tail(ty)
    hs = string_downcase(str(hd))
    n = xae_proper_list_len_loop(args, 0)
    if (n < 0):
        return xae_raise(("Match error: type pattern cannot test " + xae_format_sexp(raw_ty)))
    elif (al_equal(hs, "quote") and al_num_eq(n, 1)):
        qv = head(args)
        if (symbolp(qv) and (not (qv is None)) and (not al_eq(qv, True)) and (al_len(str(qv)) > 0)):
            return al_eq(val, qv)
        else:
            return xae_raise(("Type error: invalid quoted type '" + xae_format_sexp(qv) + ", expected a symbol literal"))
    elif (al_equal(hs, "?") and al_num_eq(n, 1)):
        return (True if (val is None) else xae_t18_type_test_p(head(args), val, smap, tpset))
    elif (al_equal(hs, "or") and (n >= 1)):
        return xae_t18_or_type_test(args, val, smap, tpset)
    elif al_truthy(xae_t15_record_head_p(hs)):
        if (not al_truthy(xae_mapp(val))):
            return None
        else:
            rec = xae_t15_parse_record(ty)
            bv = (xae_nan_map_base(val) if al_truthy(xae_nan_map_p(val)) else val)
            ok, pcnt = xae_t18_rectype_fields_test(al_at(rec, 1), bv, smap, tpset, 0)
            return (
                (al_bool((not al_truthy(al_at(rec, 0)))) or al_bool(al_num_eq(xae_map_len_val(val), pcnt)))
                if al_truthy(ok)
                else None
            )
    elif (al_equal(hs, "struct") and al_num_eq(n, 1) and symbolp(head(args))):
        return xae_t18_type_test_p(head(args), val, smap, tpset)
    elif (al_equal(hs, "list") and al_num_eq(n, 1)):
        return (al_bool((val is None)) or pairp(val))
    elif (al_equal(hs, "pair") and al_num_eq(n, 2)):
        return pairp(val)
    elif ((al_equal(hs, "vec") or al_equal(hs, "vector")) and (al_num_eq(n, 1) or al_num_eq(n, 2))):
        return xae_vecp(val)
    elif (al_equal(hs, "tuple") and (n >= 1)):
        return xae_vecp(val)
    elif (al_equal(hs, "pvec") and al_num_eq(n, 1)):
        return (pvecp(val) if al_truthy(xae_plain_vec_p(val)) else None)
    elif (al_equal(hs, "map") and al_num_eq(n, 2)):
        return xae_mapp(val)
    elif ((al_equal(hs, "fn") or al_equal(hs, "function")) and (al_num_eq(n, 2) or al_num_eq(n, 3))):
        return (al_bool((not al_truthy(xae_futurep(val)))) if al_truthy(functionp(val)) else None)
    elif (al_equal(hs, "pid") and al_num_eq(n, 1)):
        return pidp(val)
    elif (al_equal(hs, "future") and al_num_eq(n, 1)):
        return xae_futurep(val)
    elif (al_equal(hs, "i64-vec") and al_num_eq(n, 1)):
        return al_bool(isinstance(val, list))
    elif (al_equal(hs, "f64-vec") and al_num_eq(n, 1)):
        return al_bool(isinstance(val, list))
    elif (al_equal(hs, "f32-vec") and al_num_eq(n, 1)):
        return al_bool(isinstance(val, list))
    elif (al_equal(hs, "i32-vec") and al_num_eq(n, 1)):
        return al_bool(isinstance(val, list))
    elif (al_equal(hs, "u8-vec") and al_num_eq(n, 1)):
        return al_bool(isinstance(val, list))
    elif (al_equal(hs, "dyn") and al_num_eq(n, 1)):
        sp = xae_t18b_try_parse_dyn_spec(head(args))
        return xae_raise(("Match error: type pattern cannot test (dyn " + (xae_format_sexp(head(args)) if (sp is None) else al_at(sp, 0)) + "); call a trait method instead"))
    elif al_truthy(xae_t12_refine_p(ty, smap, tpset)):
        return xae_t18_type_test_p(head(ty), val, smap, tpset)
    else:
        nr = xae_t18_nominal_test(hd, val, smap)
        if pairp(nr):
            return tail(nr)
        else:
            return xae_raise(("Match error: type pattern cannot test " + xae_format_sexp(raw_ty)))

# Evaluates runtime type test `test(T, val)` for `(: p T)` after expanding type aliases.
def xae_t18_type_test_p(raw_ty, val, smap, tpset) -> bool:
    ty = xae_expand_type(raw_ty, smap, tpset, {}, {})
    if (ty is None):
        return al_bool((val is None))
    elif symbolp(ty):
        low = string_downcase(str(ty))
        if (low in tpset):
            return xae_raise(("Match error: type pattern cannot test " + xae_format_sexp(raw_ty)))
        else:
            lr = xae_t18_leaf_test(low, val)
            if pairp(lr):
                return tail(lr)
            else:
                nr = xae_t18_nominal_test(ty, val, smap)
                if pairp(nr):
                    return tail(nr)
                else:
                    return xae_raise(("Match error: type pattern cannot test " + xae_format_sexp(raw_ty)))
    elif (pairp(ty) and symbolp(head(ty)) and (not (head(ty) is None))):
        return xae_t18_compound_type_test(ty, raw_ty, val, smap, tpset)
    else:
        return xae_raise(("Match error: type pattern cannot test " + xae_format_sexp(raw_ty)))

# Validates every field type of a parsed record type using `chk-fn`.
# local
def xae_t18_chk_rec_ftypes(fields, chk_fn) -> bool:
    if (fields is None):
        return True
    else:
        chk_fn(al_at(head(fields), 2))
        return xae_t18_chk_rec_ftypes(tail(fields), chk_fn)

# Validates every member of a type list using `chk-fn`.
# local
def xae_t18_chk_ty_list(ts, chk_fn) -> bool:
    if (ts is None):
        return True
    else:
        chk_fn(head(ts))
        return xae_t18_chk_ty_list(tail(ts), chk_fn)

# Validates a compound expanded type is testable, parameterized by nominal-exists predicate and recursive checker.
# local
def xae_t18_chk_compound_ty(ty, raw_ty, nom_p, refine_p, rec_chk) -> bool:
    hd = head(ty)
    args = tail(ty)
    hs = string_downcase(str(hd))
    n = xae_proper_list_len_loop(args, 0)
    if (n < 0):
        return xae_raise(("Match error: type pattern cannot test " + xae_format_sexp(raw_ty)))
    elif (al_equal(hs, "quote") and al_num_eq(n, 1)):
        qv = head(args)
        if (symbolp(qv) and (not (qv is None)) and (not al_eq(qv, True)) and (al_len(str(qv)) > 0)):
            return True
        else:
            return xae_raise(("Type error: invalid quoted type '" + xae_format_sexp(qv) + ", expected a symbol literal"))
    elif (al_equal(hs, "?") and al_num_eq(n, 1)):
        return rec_chk(head(args))
    elif (al_equal(hs, "or") and (n >= 1)):
        return xae_t18_chk_ty_list(args, rec_chk)
    elif al_truthy(xae_t15_record_head_p(hs)):
        return xae_t18_chk_rec_ftypes(al_at(xae_t15_parse_record(ty), 1), rec_chk)
    elif (al_equal(hs, "struct") and al_num_eq(n, 1) and symbolp(head(args))):
        return rec_chk(head(args))
    elif ((al_equal(hs, "list") and al_num_eq(n, 1)) or
        (al_equal(hs, "pair") and al_num_eq(n, 2)) or
        ((al_equal(hs, "vec") or al_equal(hs, "vector")) and (al_num_eq(n, 1) or al_num_eq(n, 2))) or
        (al_equal(hs, "tuple") and (n >= 1)) or
        (al_equal(hs, "pvec") and al_num_eq(n, 1)) or
        (al_equal(hs, "map") and al_num_eq(n, 2)) or
        ((al_equal(hs, "fn") or al_equal(hs, "function")) and (al_num_eq(n, 2) or al_num_eq(n, 3))) or
        (al_equal(hs, "pid") and al_num_eq(n, 1)) or
        (al_equal(hs, "future") and al_num_eq(n, 1)) or
        ((al_equal(hs, "i64-vec") or
                al_equal(hs, "f64-vec") or
                al_equal(hs, "f32-vec") or
                al_equal(hs, "i32-vec") or
                al_equal(hs, "u8-vec")) and
            al_num_eq(n, 1))):
        return True
    elif (al_equal(hs, "dyn") and al_num_eq(n, 1)):
        sp = xae_t18b_try_parse_dyn_spec(head(args))
        return xae_raise(("Match error: type pattern cannot test (dyn " + (xae_format_sexp(head(args)) if (sp is None) else al_at(sp, 0)) + "); call a trait method instead"))
    elif al_truthy(refine_p(ty)):
        return rec_chk(head(ty))
    elif al_truthy(nom_p(hs)):
        return True
    else:
        return xae_raise(("Match error: type pattern cannot test " + xae_format_sexp(raw_ty)))

# Validates at runtime that `raw-ty` in `(: p T)` is a testable type (even when an arm is not reached).
def xae_t18_rt_type_valid_p(raw_ty, smap, tpset) -> bool:
    ty = xae_expand_type(raw_ty, smap, tpset, {}, {})
    if (ty is None):
        return True
    elif symbolp(ty):
        low = string_downcase(str(ty))
        if (low in tpset):
            return xae_raise(("Match error: type pattern cannot test " + xae_format_sexp(raw_ty)))
        elif al_truthy(xae_t18_builtin_leaf_p(low)):
            return True
        elif ((not (xae_struct_lookup(ty, smap) is None)) or
            al_truthy(xae_t21a_is_newtype_p(low, smap)) or
            (not (smap.get(string_to_symbol(("__dtype:" + low))) is None))):
            return True
        else:
            return xae_raise(("Match error: type pattern cannot test " + xae_format_sexp(raw_ty)))
    elif (pairp(ty) and symbolp(head(ty)) and (not (head(ty) is None))):
        return xae_t18_chk_compound_ty(ty, raw_ty, (lambda hs: (
            True
            if (not (xae_struct_lookup(string_to_symbol(hs), smap) is None))
            else al_or(
                xae_t21a_is_newtype_p(hs, smap),
                lambda: al_bool((not (smap.get(string_to_symbol(("__dtype:" + hs))) is None)))
            )
        )), (lambda x: xae_t12_refine_p(x, smap, tpset)), (lambda sub: xae_t18_rt_type_valid_p(sub, smap, tpset)))
    else:
        return xae_raise(("Match error: type pattern cannot test " + xae_format_sexp(raw_ty)))

# Static-audit counterpart checking that `raw-ty` in `(: p T)` is testable using `tbl` and enclosing `fntps`.
def xae_t18_smv_type_valid_p(raw_ty, tbl, fntps) -> bool:
    smap = al_map_get_or(tbl, " smap", {})
    sub = xae_smv_id_sub(map_keys(fntps), {})
    ty0 = xae_smv_expand_type(raw_ty, sub, tbl)
    ty = (
        xae_expand_type(raw_ty, smap, fntps, {}, {})
        if (al_equal(ty0, raw_ty) and (al_len(smap) > 0))
        else ty0
    )
    if (ty is None):
        return True
    elif symbolp(ty):
        low = string_downcase(str(ty))
        if (low in fntps):
            return xae_raise(("Match error: type pattern cannot test " + xae_format_sexp(raw_ty)))
        elif al_truthy(xae_t18_builtin_leaf_p(low)):
            return True
        elif ((not (tbl.get(("s:" + low)) is None)) or
            (not (tbl.get(("d:" + low)) is None)) or
            (not (xae_struct_lookup(ty, smap) is None)) or
            al_truthy(xae_t21a_is_newtype_p(low, smap)) or
            (not (smap.get(string_to_symbol(("__dtype:" + low))) is None))):
            return True
        else:
            return xae_raise(("Match error: type pattern cannot test " + xae_format_sexp(raw_ty)))
    elif (pairp(ty) and symbolp(head(ty)) and (not (head(ty) is None))):
        return xae_t18_chk_compound_ty(ty, raw_ty, (lambda hs: (
            True
            if (not (tbl.get(("s:" + hs)) is None))
            else (
                True
                if (not (tbl.get(("d:" + hs)) is None))
                else (
                    True
                    if (not (xae_struct_lookup(string_to_symbol(hs), smap) is None))
                    else al_or(
                        xae_t21a_is_newtype_p(hs, smap),
                        lambda: al_bool((not (smap.get(string_to_symbol(("__dtype:" + hs))) is None)))
                    )
                )
            )
        )), (lambda x: (xae_t12_refine_p(x, smap, fntps) if (al_len(smap) > 0) else None)), (lambda subt: xae_t18_smv_type_valid_p(subt, tbl, fntps)))
    else:
        return xae_raise(("Match error: type pattern cannot test " + xae_format_sexp(raw_ty)))

# Matches parsed record fields left-to-right in Phase 1 against host map `bv` (total key count `mlen`), deferring absent defaults into `lenv`.
# local
def xae_t18_match_rec_fields(fields, bv, mlen: int, lenv, genv, pcnt: int, closed: bool):
    if (fields is None):
        if (al_truthy(closed) and (not al_num_eq(mlen, pcnt))):
            return None
        else:
            return cons(True, lenv)
    else:
        f = head(fields)
        ksym = al_at(f, 1)
        mode = al_at(f, 2)
        sub = al_at(f, 3)
        dflt = al_at(f, 4)
        rv = bv.get(ksym)
        pres = (True if al_truthy(rv) else al_bool((ksym in bv)))
        np = (al_wrap((pcnt + 1)) if al_truthy(pres) else pcnt)
        if al_eq(mode, sym("pun")):
            if (not al_truthy(pres)):
                return None
            else:
                nl = (lenv if al_eq(sub, sym("_")) else cons(cons(sub, rv), lenv))
                return xae_t18_match_rec_fields(tail(fields), bv, mlen, nl, genv, np, closed)
        elif al_eq(mode, sym("req")):
            if (not al_truthy(pres)):
                return None
            else:
                r1 = xae_match_pat(sub, rv, lenv, genv)
                if (r1 is None):
                    return None
                else:
                    return xae_t18_match_rec_fields(tail(fields), bv, mlen, tail(r1), genv, np, closed)
        elif al_eq(mode, sym("opt")):
            r1 = xae_match_pat(sub, (rv if al_truthy(pres) else None), lenv, genv)
            if (r1 is None):
                return None
            else:
                return xae_t18_match_rec_fields(tail(fields), bv, mlen, tail(r1), genv, np, closed)
        else:
            if al_truthy(pres):
                nl = (lenv if al_eq(sub, sym("_")) else cons(cons(sub, rv), lenv))
                return xae_t18_match_rec_fields(tail(fields), bv, mlen, nl, genv, np, closed)
            else:
                nl = cons(cons(xae_t18_dflt_tag, cons(sub, dflt)), lenv)
                return xae_t18_match_rec_fields(tail(fields), bv, mlen, nl, genv, np, closed)

# Phase 1 match handler for `(record fpat ... [&open])`.
def xae_t18_match_record(pat, val, lenv, genv):
    smap = xae_genv_structs(genv)
    rec = xae_t18_parse_rec_pat(pat, None, True, (lambda low: al_bool((not (xae_dvar_lookup(string_to_symbol(low), smap) is None)))))
    if (not al_truthy(xae_mapp(val))):
        return None
    else:
        bv = (xae_nan_map_base(val) if al_truthy(xae_nan_map_p(val)) else val)
        return xae_t18_match_rec_fields(al_at(rec, 1), bv, xae_map_len_val(val), lenv, genv, 0, al_at(rec, 0))

# Phase 1 match handler for `(: p T)`.
def xae_t18_match_type(pat, val, lenv, genv):
    pr = xae_t18_parse_ty_pat(pat)
    sub = head(pr)
    raw_ty = tail(pr)
    smap = xae_genv_structs(genv)
    tpset = xae_t18_lenv_tpset(lenv)
    if al_truthy(xae_t18_type_test_p(raw_ty, val, smap, tpset)):
        return xae_match_pat(sub, val, lenv, genv)
    else:
        return None

# Returns true iff any entry between `cur` and `base` (by pointer identity) is a deferred Phase 2 default.
# local
def xae_t18_has_dflt_p(cur, base) -> bool:
    if ((cur is None) or al_eq(cur, base)):
        return None
    elif (pairp(head(cur)) and al_eq(head(head(cur)), xae_t18_dflt_tag)):
        return True
    else:
        return xae_t18_has_dflt_p(tail(cur), base)

# Splits the Phase 1 prefix `cur..base` into `(regular-bindings . written-order-defaults)`.
# local
def xae_t18_split_arm_env(cur, base, reg, dflts):
    if ((cur is None) or al_eq(cur, base)):
        return cons(reg, dflts)
    elif (pairp(head(cur)) and al_eq(head(head(cur)), xae_t18_dflt_tag)):
        return xae_t18_split_arm_env(tail(cur), base, reg, cons(tail(head(cur)), dflts))
    else:
        return xae_t18_split_arm_env(tail(cur), base, cons(head(cur), reg), dflts)

# Prepends reversed regular bindings onto `base` while preserving original binding order.
# local
def xae_t18_prepend_reg(reg, base):
    if (reg is None):
        return base
    else:
        return xae_t18_prepend_reg(tail(reg), cons(head(reg), base))

# Evaluates pending absent defaults in written order in the enclosing `base-lenv`, adding non-_ binders.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_t18_eval_dflts_d(dflts, base_lenv, out_lenv, genv, d: int):
    if (dflts is None):
        return (out_lenv, genv)
    else:
        entry = head(dflts)
        bsym = head(entry)
        dexpr = tail(entry)
        dv, ng = xae_eval_nt_d(dexpr, base_lenv, genv, d)
        nl = (out_lenv if al_eq(bsym, sym("_")) else cons(cons(bsym, dv), out_lenv))
        return xae_t18_eval_dflts_d(tail(dflts), base_lenv, nl, ng, d)

# Runs Phase 2 for a matched arm: evaluates any deferred record defaults in enclosing `base-lenv`.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_t18_finish_arm_d(arm_lenv, base_lenv, genv, d: int):
    if (not al_truthy(xae_t18_has_dflt_p(arm_lenv, base_lenv))):
        return (arm_lenv, genv)
    else:
        sp = xae_t18_split_arm_env(arm_lenv, base_lenv, None, None)
        reg_lenv = xae_t18_prepend_reg(head(sp), base_lenv)
        return xae_t18_eval_dflts_d(tail(sp), base_lenv, reg_lenv, genv, d)

# Scans top-level pattern alternatives (flattening top-level `or`), tracking record/type arms, nil arms, and ADT owners.
# local
def xae_t18_scan_top_pats(stk, dt_fn, has_nil, first_dt) -> bool:
    if (stk is None):
        return None
    else:
        p = head(stk)
        rem = tail(stk)
        if ((p is None) or (symbolp(p) and al_equal(string_downcase(str(p)), "nil"))):
            if (not (first_dt is None)):
                return True
            else:
                return xae_t18_scan_top_pats(rem, dt_fn, True, first_dt)
        elif (pairp(p) and symbolp(head(p)) and (not (head(p) is None))):
            hn = string_downcase(str(head(p)))
            if (al_equal(hn, "record") or al_equal(hn, ":")):
                return True
            elif al_equal(hn, "or"):
                return xae_t18_scan_top_pats(append((tail(p) if al_truthy(xae_proper_list_p(tail(p))) else None), rem), dt_fn, has_nil, first_dt)
            else:
                dt = dt_fn(hn)
                if (dt is None):
                    return xae_t18_scan_top_pats(rem, dt_fn, has_nil, first_dt)
                elif al_truthy(has_nil):
                    return True
                elif (first_dt is None):
                    return xae_t18_scan_top_pats(rem, dt_fn, has_nil, dt)
                elif (not al_equal(dt, first_dt)):
                    return True
                else:
                    return xae_t18_scan_top_pats(rem, dt_fn, has_nil, first_dt)
        elif symbolp(p):
            sn = string_downcase(str(p))
            if (al_equal(sn, "_") or al_equal(sn, "else") or al_equal(sn, "t")):
                return xae_t18_scan_top_pats(rem, dt_fn, has_nil, first_dt)
            else:
                dt = dt_fn(sn)
                if (dt is None):
                    return xae_t18_scan_top_pats(rem, dt_fn, has_nil, first_dt)
                elif al_truthy(has_nil):
                    return True
                elif (first_dt is None):
                    return xae_t18_scan_top_pats(rem, dt_fn, has_nil, dt)
                elif (not al_equal(dt, first_dt)):
                    return True
                else:
                    return xae_t18_scan_top_pats(rem, dt_fn, has_nil, first_dt)
        else:
            return xae_t18_scan_top_pats(rem, dt_fn, has_nil, first_dt)

# Collects raw top-level arm patterns from raw match clauses.
# local
def xae_t18_cls_pats(cls, acc):
    if (not pairp(cls)):
        return reverse(acc)
    elif pairp(head(cls)):
        return xae_t18_cls_pats(tail(cls), cons(head(head(cls)), acc))
    else:
        return xae_t18_cls_pats(tail(cls), acc)

# Collects top-level arm patterns from split SMV clauses `#(pat hasg guard body)`.
# local
def xae_t18_scls_pats(scls, acc):
    if (scls is None):
        return reverse(acc)
    else:
        return xae_t18_scls_pats(tail(scls), cons(al_at(head(scls), 0), acc))

# Runtime typed-match detector per Contract Section 4 (record/: arm, nil beside variant, or >=2 data types).
def xae_t18_typed_match_p(cls, smap) -> bool:
    return xae_t18_scan_top_pats(xae_t18_cls_pats(cls, None), (lambda hn: smap.get(string_to_symbol(("__dvar_dt:" + hn)))), None, None)

# Static-audit typed-match detector using `tbl`'s `"v:<name>"` variant-to-ADT map.
def xae_t18_smv_typed_match_p(scls, tbl) -> bool:
    return xae_t18_scan_top_pats(xae_t18_scls_pats(scls, None), (lambda hn: (lambda v: (None if (v is None) else al_at(v, 0)))(xae_smv_var(tbl, hn))), None, None)

# Adds a binder symbol (skipping `_`) to a runtime duplicate-check `seen` map.
# local
def xae_t18_rt_add_binder(sym0, seen):
    if ((sym0 is None) or al_eq(sym0, sym("_"))):
        return seen
    elif (sym0 in seen):
        return xae_raise(("Match error: duplicate pattern variable " + str(sym0)))
    else:
        return map_put(seen, sym0, True)

# Runtime duplicate-variable checker for `(record ...)` patterns.
def xae_t18_pat_dups_rec(pat, genv, seen):
    smap = xae_genv_structs(genv)
    rec = xae_t18_parse_rec_pat(pat, None, True, (lambda low: al_bool((not (xae_dvar_lookup(string_to_symbol(low), smap) is None)))))
    return xae_t18_pat_dups_rec_loop(al_at(rec, 1), genv, seen)

# Helper folding runtime duplicate checks across parsed record fields.
# local
def xae_t18_pat_dups_rec_loop(fields, genv, seen):
    if (fields is None):
        return seen
    else:
        f = head(fields)
        mode = al_at(f, 2)
        sub = al_at(f, 3)
        ns = (
            xae_t18_rt_add_binder(sub, seen)
            if (al_eq(mode, sym("pun")) or al_eq(mode, sym("dflt")))
            else xae_pat_check_dups(sub, genv, seen)
        )
        return xae_t18_pat_dups_rec_loop(tail(fields), genv, ns)

# Runtime `or`-variable collector for `(record ...)` patterns.
def xae_t18_pat_or_vars_rec(pat, genv, acc):
    smap = xae_genv_structs(genv)
    rec = xae_t18_parse_rec_pat(pat, None, True, (lambda low: al_bool((not (xae_dvar_lookup(string_to_symbol(low), smap) is None)))))
    return xae_t18_pat_or_vars_rec_loop(al_at(rec, 1), genv, acc)

# Helper collecting bound variables across parsed record fields.
# local
def xae_t18_pat_or_vars_rec_loop(fields, genv, acc):
    if (fields is None):
        return acc
    else:
        f = head(fields)
        mode = al_at(f, 2)
        sub = al_at(f, 3)
        na = ((acc if ((sub is None) or al_eq(sub, sym("_"))) else map_put(acc, sub, True)) if (al_eq(mode, sym("pun")) or al_eq(mode, sym("dflt"))) else xae_pat_or_vars(sub, genv, acc))
        return xae_t18_pat_or_vars_rec_loop(tail(fields), genv, na)

# Runtime validator for record patterns, type patterns, and defaults-inside-or across any pattern tree.
def xae_t18_validate_pat_rt(pat, smap, tpset, in_or: bool) -> bool:
    if ((not pairp(pat)) or (not symbolp(head(pat)))):
        return True
    elif (al_eq(head(pat), sym("quote")) or al_eq(head(pat), sym("__xa_vec_lit"))):
        return True
    elif al_truthy(xae_t18_ty_pat_p(pat)):
        pr = xae_t18_parse_ty_pat(pat)
        xae_t18_rt_type_valid_p(tail(pr), smap, tpset)
        return xae_t18_validate_pat_rt(head(pr), smap, tpset, in_or)
    elif al_truthy(xae_t18_rec_pat_p(pat)):
        rec = xae_t18_parse_rec_pat(pat, in_or, True, (lambda low: al_bool((not (xae_dvar_lookup(string_to_symbol(low), smap) is None)))))
        return xae_t18_validate_rec_subs_rt(al_at(rec, 1), smap, tpset, in_or)
    elif al_eq(head(pat), sym("or")):
        return xae_t18_validate_pats_rt(tail(pat), smap, tpset, True)
    else:
        return xae_t18_validate_pats_rt(tail(pat), smap, tpset, in_or)

# Applies `xae-t18-validate-pat-rt` to each sub-pattern of a list.
# local
def xae_t18_validate_pats_rt(pats, smap, tpset, in_or: bool) -> bool:
    if pairp(pats):
        xae_t18_validate_pat_rt(head(pats), smap, tpset, in_or)
        return xae_t18_validate_pats_rt(tail(pats), smap, tpset, in_or)
    else:
        return True

# Applies `xae-t18-validate-pat-rt` to each `req`/`opt` field sub-pattern of a parsed record pattern.
# local
def xae_t18_validate_rec_subs_rt(fields, smap, tpset, in_or: bool) -> bool:
    if (fields is None):
        return True
    else:
        f = head(fields)
        if (al_eq(al_at(f, 2), sym("req")) or al_eq(al_at(f, 2), sym("opt"))):
            xae_t18_validate_pat_rt(al_at(f, 3), smap, tpset, in_or)
        else:
            True
        return xae_t18_validate_rec_subs_rt(tail(fields), smap, tpset, in_or)

# Rejects any record pattern default nested inside an `or` pattern (checked before `or`-distribution strips `or`).
def xae_t18_chk_no_dflt_in_or(pat, in_or: bool) -> bool:
    if ((not pairp(pat)) or (not symbolp(head(pat)))):
        return True
    elif (al_eq(head(pat), sym("quote")) or al_eq(head(pat), sym("__xa_vec_lit"))):
        return True
    elif al_truthy(xae_t18_ty_pat_p(pat)):
        if (pairp(tail(pat)) and pairp(tail(tail(pat)))):
            return xae_t18_chk_no_dflt_in_or(head(tail(pat)), in_or)
        else:
            return True
    elif al_truthy(xae_t18_rec_pat_p(pat)):
        return xae_t18_chk_rec_no_dflt_in_or(tail(pat), in_or)
    elif al_equal(string_downcase(str(head(pat))), "or"):
        return xae_t18_chk_list_no_dflt_in_or(tail(pat), True)
    else:
        return xae_t18_chk_list_no_dflt_in_or(tail(pat), in_or)

# Helper rejecting defaults inside record fields when `in-or` is true and recursing on sub-patterns.
# local
def xae_t18_chk_rec_no_dflt_in_or(args, in_or: bool) -> bool:
    if (not pairp(args)):
        return True
    else:
        el = head(args)
        if (pairp(el) and al_truthy(xae_proper_list_p(el))):
            n = xae_proper_list_len_loop(el, 0)
            if (al_num_eq(n, 2) and (not al_truthy(xae_t18_opt_kw_p(head(tail(el)))))):
                xae_t18_chk_no_dflt_in_or(head(tail(el)), in_or)
            elif (al_num_eq(n, 3) and al_truthy(xae_t18_opt_kw_p(head(tail(el))))):
                xae_t18_chk_no_dflt_in_or(nth(2, el), in_or)
            elif (al_num_eq(n, 4) and al_truthy(xae_t18_opt_kw_p(head(tail(el)))) and al_truthy(in_or)):
                xae_raise("Match error: record pattern defaults are not allowed inside an or pattern")
            else:
                True
        else:
            True
        return xae_t18_chk_rec_no_dflt_in_or(tail(args), in_or)

# Helper mapping `xae-t18-chk-no-dflt-in-or` over a sub-pattern list.
# local
def xae_t18_chk_list_no_dflt_in_or(ps, in_or: bool) -> bool:
    if pairp(ps):
        xae_t18_chk_no_dflt_in_or(head(ps), in_or)
        return xae_t18_chk_list_no_dflt_in_or(tail(ps), in_or)
    else:
        return True

# Static-audit `xae-smv-pt-chk` handler for `(record ...)` and `(: ...)` patterns (with `in-or` tracking).
def xae_t18_smv_pt_chk_rec(pat, allow_adt, tbl, in_or: bool) -> bool:
    rec = xae_t18_parse_rec_pat(pat, in_or, allow_adt, (lambda low: al_bool((not (xae_smv_var(tbl, low) is None)))))
    return xae_t18_smv_pt_chk_rec_subs(al_at(rec, 1), allow_adt, tbl, in_or)

# Recursively checks `req`/`opt` sub-patterns of a parsed record pattern in static audit.
# local
def xae_t18_smv_pt_chk_rec_subs(fields, allow_adt, tbl, in_or: bool) -> bool:
    if (fields is None):
        return True
    else:
        f = head(fields)
        if (al_eq(al_at(f, 2), sym("req")) or al_eq(al_at(f, 2), sym("opt"))):
            xae_t18_smv_pt_chk_or(al_at(f, 3), allow_adt, tbl, in_or)
        else:
            True
        return xae_t18_smv_pt_chk_rec_subs(tail(fields), allow_adt, tbl, in_or)

# Static-audit `xae-smv-pt-chk` handler for `(: p T)` patterns.
def xae_t18_smv_pt_chk_ty(pat, allow_adt, tbl, in_or: bool) -> bool:
    pr = xae_t18_parse_ty_pat(pat)
    fntps = al_map_get_or(tbl, " fntps", {})
    xae_t18_smv_type_valid_p(tail(pr), tbl, fntps)
    return xae_t18_smv_pt_chk_or(head(pr), allow_adt, tbl, in_or)

# In-or-aware static pattern checker delegating back to `xae-smv-pt-chk` outside `or` contexts.
def xae_t18_smv_pt_chk_or(pat, allow_adt, tbl, in_or: bool) -> bool:
    if (not al_truthy(in_or)):
        return xae_smv_pt_chk(pat, allow_adt, tbl)
    elif (not pairp(pat)):
        return xae_smv_pt_chk(pat, allow_adt, tbl)
    elif (not symbolp(head(pat))):
        return xae_raise("match: invalid pattern")
    else:
        hn = string_downcase(str(head(pat)))
        if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
            return True
        elif al_equal(hn, "record"):
            return xae_t18_smv_pt_chk_rec(pat, allow_adt, tbl, True)
        elif al_equal(hn, ":"):
            return xae_t18_smv_pt_chk_ty(pat, allow_adt, tbl, True)
        elif (al_equal(hn, "list") or al_equal(hn, "vec") or al_equal(hn, "or")):
            return xae_t18_smv_pt_chk_or_list(tail(pat), allow_adt, tbl, True)
        elif al_equal(hn, "cons"):
            if al_num_eq(xae_proper_list_len_loop(tail(pat), 0), 2):
                return xae_t18_smv_pt_chk_or_list(tail(pat), allow_adt, tbl, True)
            else:
                return xae_raise("match: cons pattern expects 2 args")
        elif (not (tbl.get(("s:" + hn)) is None)):
            if al_num_eq(xae_proper_list_len_loop(tail(pat), 0), tbl.get(("s:" + hn))):
                return xae_t18_smv_pt_chk_or_list(tail(pat), allow_adt, tbl, True)
            else:
                return xae_raise(("match: wrong arity for struct " + hn))
        else:
            v = xae_smv_var(tbl, hn)
            if (v is None):
                return xae_raise(("match: unknown pattern head: " + hn))
            else:
                xae_smv_chk_arity(hn, v, xae_proper_list_len_loop(tail(pat), 0))
                return xae_t18_smv_pt_chk_or_list(tail(pat), allow_adt, tbl, True)

# Maps `xae-t18-smv-pt-chk-or` across a sub-pattern list.
def xae_t18_smv_pt_chk_or_list(xs, allow_adt, tbl, in_or: bool) -> bool:
    if pairp(xs):
        xae_t18_smv_pt_chk_or(head(xs), allow_adt, tbl, in_or)
        return xae_t18_smv_pt_chk_or_list(tail(xs), allow_adt, tbl, in_or)
    else:
        return True

# Extracts binders and sub-patterns from raw record pattern args leniently (syntax errors checked by pt-chk).
def xae_t18_rec_extract_items(args, binders_acc, subpats_acc):
    if (not pairp(args)):
        return cons(reverse(binders_acc), reverse(subpats_acc))
    else:
        el = head(args)
        if (pairp(el) and al_truthy(xae_proper_list_p(el))):
            n = xae_proper_list_len_loop(el, 0)
            k = head(el)
            if (al_num_eq(n, 1) and
                symbolp(k) and
                (not (k is None)) and
                al_truthy(xae_t15_kw_sym_p(string_downcase(str(k))))):
                ks = str(k)
                bstr = al_sub(ks, 1, al_len(ks))
                blow = string_downcase(bstr)
                if (al_equal(blow, "_") or al_equal(blow, "t") or al_equal(blow, "nil")):
                    return xae_t18_rec_extract_items(tail(args), binders_acc, subpats_acc)
                else:
                    return xae_t18_rec_extract_items(tail(args), cons(string_to_symbol(bstr), binders_acc), subpats_acc)
            elif (al_num_eq(n, 2) and (not al_truthy(xae_t18_opt_kw_p(head(tail(el)))))):
                return xae_t18_rec_extract_items(tail(args), binders_acc, cons(head(tail(el)), subpats_acc))
            elif (al_num_eq(n, 3) and al_truthy(xae_t18_opt_kw_p(head(tail(el))))):
                return xae_t18_rec_extract_items(tail(args), binders_acc, cons(nth(2, el), subpats_acc))
            elif (al_num_eq(n, 4) and
                al_truthy(xae_t18_opt_kw_p(head(tail(el)))) and
                symbolp(nth(2, el)) and
                (not (nth(2, el) is None))):
                bx = nth(2, el)
                blow = string_downcase(str(bx))
                if (al_equal(blow, "_") or al_equal(blow, "t") or al_equal(blow, "nil")):
                    return xae_t18_rec_extract_items(tail(args), binders_acc, subpats_acc)
                else:
                    return xae_t18_rec_extract_items(tail(args), cons(bx, binders_acc), subpats_acc)
            else:
                return xae_t18_rec_extract_items(tail(args), binders_acc, subpats_acc)
        else:
            return xae_t18_rec_extract_items(tail(args), binders_acc, subpats_acc)

# Adds extracted record-pattern binders (puns and default binders) into a duplicate-check `seen` set.
def xae_t18_smv_add_binders_dup(bs, seen):
    if (bs is None):
        return seen
    else:
        low = string_downcase(str(head(bs)))
        if (low in seen):
            return xae_raise(("Match error: duplicate pattern variable " + str(head(bs))))
        else:
            return xae_t18_smv_add_binders_dup(tail(bs), map_put(seen, low, True))

# Adds extracted record-pattern binders into a lowercase string set without duplicate errors.
def xae_t18_add_binders_set(bs, acc):
    if (bs is None):
        return acc
    else:
        return xae_t18_add_binders_set(tail(bs), map_put(acc, string_downcase(str(head(bs))), True))

# Walks default expressions inside any record pattern nested in `pat`, invoking `walk-fn` on each default.
def xae_t18_walk_pat_dflts(pat, walk_fn) -> bool:
    if ((not pairp(pat)) or (not symbolp(head(pat)))):
        return True
    elif (al_eq(head(pat), sym("quote")) or al_eq(head(pat), sym("__xa_vec_lit"))):
        return True
    elif al_truthy(xae_t18_ty_pat_p(pat)):
        if (pairp(tail(pat)) and pairp(tail(tail(pat)))):
            return xae_t18_walk_pat_dflts(head(tail(pat)), walk_fn)
        else:
            return True
    elif al_truthy(xae_t18_rec_pat_p(pat)):
        return xae_t18_walk_rec_dflts_loop(tail(pat), walk_fn)
    else:
        return xae_t18_walk_pats_dflts_loop(tail(pat), walk_fn)

# Helper walking record field patterns for default expressions and nested sub-pattern defaults.
# local
def xae_t18_walk_rec_dflts_loop(args, walk_fn) -> bool:
    if (not pairp(args)):
        return True
    else:
        el = head(args)
        if (pairp(el) and al_truthy(xae_proper_list_p(el))):
            n = xae_proper_list_len_loop(el, 0)
            if al_num_eq(n, 2):
                xae_t18_walk_pat_dflts(head(tail(el)), walk_fn)
            elif (al_num_eq(n, 3) and al_truthy(xae_t18_opt_kw_p(head(tail(el))))):
                xae_t18_walk_pat_dflts(nth(2, el), walk_fn)
            elif (al_num_eq(n, 4) and al_truthy(xae_t18_opt_kw_p(head(tail(el))))):
                walk_fn(nth(3, el))
            else:
                True
        else:
            True
        return xae_t18_walk_rec_dflts_loop(tail(args), walk_fn)

# Helper walking a list of sub-patterns for nested record defaults.
# local
def xae_t18_walk_pats_dflts_loop(ps, walk_fn) -> bool:
    if pairp(ps):
        xae_t18_walk_pat_dflts(head(ps), walk_fn)
        return xae_t18_walk_pats_dflts_loop(tail(ps), walk_fn)
    else:
        return True

# Walks default expressions across all match clauses (called from SMV, prevalidation, and type validation).
def xae_t18_walk_cls_dflts(cls, walk_fn) -> bool:
    if (not pairp(cls)):
        return True
    else:
        if pairp(head(cls)):
            xae_t18_walk_pat_dflts(head(head(cls)), walk_fn)
        else:
            True
        return xae_t18_walk_cls_dflts(tail(cls), walk_fn)

# Validates and parses one multi-binding entry `(x e)` or `((x T) e)` into `#(x raw-ty init)`.
# local
def xae_t18_parse_one_some_bnd(b, hn: str):
    n = (xae_proper_list_len_loop(b, 0) if pairp(b) else -1)
    if (not al_num_eq(n, 2)):
        return xae_raise((hn + ": expected (var expr) or ((var expr) ...) with valid variable symbols"))
    else:
        lhs = head(b)
        init = head(tail(b))
        if al_truthy(xae_t18_valid_var_sym_p(lhs)):
            return [lhs, None, init]
        elif (pairp(lhs) and
            al_num_eq(xae_proper_list_len_loop(lhs, 0), 2) and
            al_truthy(xae_t18_valid_var_sym_p(head(lhs)))):
            return [head(lhs), head(tail(lhs)), init]
        else:
            return xae_raise((hn + ": expected (var expr) or ((var expr) ...) with valid variable symbols"))

# Parses a multi-binding list `((x e) ...)` of `if-some`/`when-some`.
# local
def xae_t18_parse_some_bnds_list(bnds, hn: str, acc):
    if (bnds is None):
        return reverse(acc)
    else:
        return xae_t18_parse_some_bnds_list(tail(bnds), hn, cons(xae_t18_parse_one_some_bnd(head(bnds), hn), acc))

# Parses `(if-some bnds then [else])` or `(when-some bnds body ...)` into `#(bnds then/body has-else else)`.
def xae_t18_parse_some(hn: str, args):
    n = xae_proper_list_len_loop(args, 0)
    is_if = al_equal(hn, "if-some")
    if (n < 2):
        return xae_raise((hn + ": expected (var expr) or ((var expr) ...) with valid variable symbols"))
    elif (al_truthy(is_if) and (n > 3)):
        return xae_raise("if-some: expected at most 1 else expression")
    else:
        bnds = head(args)
        if ((not pairp(bnds)) or (not al_truthy(xae_proper_list_p(bnds)))):
            return xae_raise((hn + ": expected (var expr) or ((var expr) ...) with valid variable symbols"))
        else:
            pb = ((
                [[head(bnds), None, head(tail(bnds))]]
                if (al_num_eq(xae_proper_list_len_loop(bnds, 0), 2) and
                    al_truthy(xae_t18_valid_var_sym_p(head(bnds))))
                else xae_raise((hn + ": expected (var expr) or ((var expr) ...) with valid variable symbols"))
            ) if symbolp(head(bnds)) else (xae_t18_parse_some_bnds_list(bnds, hn, None) if pairp(head(bnds)) else xae_raise((hn + ": expected (var expr) or ((var expr) ...) with valid variable symbols"))))
            if al_truthy(is_if):
                return [pb, head(tail(args)), al_bool(al_num_eq(n, 3)), (nth(2, args) if al_num_eq(n, 3) else None)]
            else:
                return [pb, tail(args), None, None]

# Parses `(if-match pat e then [else])` or `(when-match pat e body ...)` into `#(pat e then/body has-else else)`.
def xae_t18_parse_ifmatch(hn: str, args):
    n = xae_proper_list_len_loop(args, 0)
    is_if = al_equal(hn, "if-match")
    if (al_truthy(is_if) and ((n < 3) or (n > 4))):
        return xae_raise("if-match: expected (if-match pattern expr then [else])")
    elif ((not al_truthy(is_if)) and (n < 3)):
        return xae_raise("when-match: expected (when-match pattern expr body ...)")
    elif al_truthy(is_if):
        return [
            head(args),
            head(tail(args)),
            nth(2, args),
            al_bool(al_num_eq(n, 4)),
            (nth(3, args) if al_num_eq(n, 4) else None)
        ]
    else:
        return [head(args), head(tail(args)), tail(tail(args)), None, None]

# Evaluates sequential `if-some`/`when-some` bindings, short-circuiting to `else` (or nil) on the first nil.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_t18_eval_some_loop(bnds, cur_lenv, base_lenv, genv, is_if: bool, body, has_else: bool, else_e, d: int):
    if (bnds is None):
        mg = (
            map_put(genv, 16, 1)
            if (al_num_eq(xae_genv_hot_redef(genv), 0) and
                al_truthy(xae_lenv_has_hot_bi_p(cur_lenv, base_lenv)))
            else genv
        )
        if al_truthy(is_if):
            return xae_eval_raw_d(body, cur_lenv, mg, d)
        else:
            return xae_eval_seq_d(body, cur_lenv, mg, d)
    else:
        b = head(bnds)
        var = al_at(b, 0)
        rawt = al_at(b, 1)
        init = al_at(b, 2)
        v, ng = xae_eval_nt_d(init, cur_lenv, genv, d)
        if (v is None):
            if (al_truthy(is_if) and al_truthy(has_else)):
                return xae_eval_raw_d(else_e, base_lenv, ng, d)
            else:
                return (None, ng)
        else:
            nl = cons(cons(var, v), cur_lenv)
            ng2 = (
                map_put(ng, 16, 1)
                if (al_num_eq(xae_genv_hot_redef(ng), 0) and al_truthy(xae_hot_bi_p(var)))
                else ng
            )
            if (rawt is None):
                return xae_t18_eval_some_loop(tail(bnds), nl, base_lenv, ng2, is_if, body, has_else, else_e, d)
            else:
                _ok, ng3 = xae_t12_check_typed_binder([var, rawt], nl, ng2, ("if-some" if al_truthy(is_if) else "when-some"))
                return xae_t18_eval_some_loop(tail(bnds), nl, base_lenv, ng3, is_if, body, has_else, else_e, d)

# Evaluates `(if-some ...)` or `(when-some ...)` in tail position.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_t18_eval_some_d(hn: str, args, lenv, genv, d: int):
    sp = xae_t18_parse_some(hn, args)
    return xae_t18_eval_some_loop(al_at(sp, 0), lenv, lenv, genv, al_equal(hn, "if-some"), al_at(sp, 1), al_at(sp, 2), al_at(sp, 3), d)

# Evaluates `(if-match ...)` or `(when-match ...)` in tail position with two-phase record defaults.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_t18_eval_ifmatch_d(hn: str, args, lenv, genv, d: int):
    sp = xae_t18_parse_ifmatch(hn, args)
    npat = xae_norm_top_pat(al_at(sp, 0), None)
    is_if = al_equal(hn, "if-match")
    smap = xae_genv_structs(genv)
    tpset = xae_t18_lenv_tpset(lenv)
    xae_pat_check_dups(npat, genv, {})
    xae_pat_check_ors(npat, genv)
    xae_t18_validate_pat_rt(npat, smap, tpset, None)
    scrut, ng1 = xae_eval_nt_d(al_at(sp, 1), lenv, genv, d)
    res = xae_match_pat(npat, scrut, lenv, ng1)
    if (res is None):
        if (al_truthy(is_if) and al_truthy(al_at(sp, 3))):
            return xae_eval_raw_d(al_at(sp, 4), lenv, ng1, d)
        else:
            return (None, ng1)
    else:
        alenv, ng2 = xae_t18_finish_arm_d(tail(res), lenv, ng1, d)
        mg = (
            map_put(ng2, 16, 1)
            if (al_num_eq(xae_genv_hot_redef(ng2), 0) and al_truthy(xae_lenv_has_hot_bi_p(alenv, lenv)))
            else ng2
        )
        if al_truthy(is_if):
            return xae_eval_raw_d(al_at(sp, 2), alenv, mg, d)
        else:
            return xae_eval_seq_d(al_at(sp, 2), alenv, mg, d)

# Validates `if-some`/`when-some` bindings and bodies in `xae-smv-walk`.
def xae_t18_smv_walk_some(hn: str, args, ctx) -> bool:
    sp = xae_t18_parse_some(hn, args)
    xae_t18_smv_walk_some_bnds(al_at(sp, 0), ctx)
    if al_equal(hn, "if-some"):
        xae_smv_walk(al_at(sp, 1), ctx)
        if al_truthy(al_at(sp, 2)):
            return xae_smv_walk(al_at(sp, 3), ctx)
        else:
            return True
    else:
        return xae_smv_walk_list(al_at(sp, 1), ctx)

# Walks initializers of parsed `if-some`/`when-some` bindings in `xae-smv-walk`.
# local
def xae_t18_smv_walk_some_bnds(bnds, ctx) -> bool:
    if (bnds is None):
        return True
    else:
        xae_smv_walk(al_at(head(bnds), 2), ctx)
        return xae_t18_smv_walk_some_bnds(tail(bnds), ctx)

# Validates `if-match`/`when-match` expressions and patterns in `xae-smv-walk`.
def xae_t18_smv_walk_ifmatch(hn: str, args, ctx) -> bool:
    sp = xae_t18_parse_ifmatch(hn, args)
    npat = xae_norm_top_pat(al_at(sp, 0), None)
    tbl = map_put(al_at(ctx, 0), " fntps", al_at(ctx, 1))
    allow_adt = xae_smv_any_adt_pat([npat], tbl)
    xae_smv_walk(al_at(sp, 1), ctx)
    xae_t18_walk_pat_dflts(npat, (lambda e: xae_smv_walk(e, ctx)))
    if al_equal(hn, "if-match"):
        xae_smv_walk(al_at(sp, 2), ctx)
        if al_truthy(al_at(sp, 3)):
            xae_smv_walk(al_at(sp, 4), ctx)
        else:
            True
    else:
        xae_smv_walk_list(al_at(sp, 2), ctx)
    xae_smv_dup_loop([npat], {}, None, allow_adt, tbl, 1, 0, 0)
    xae_smv_check_or_vars(npat, allow_adt, tbl)
    return xae_smv_arm_chk(npat, allow_adt, tbl)

# Collects binder names from `if-some`/`when-some` for `xae-smv-binders`.
def xae_t18_smv_some_binders(args, acc):
    if (pairp(args) and pairp(head(args))):
        bnds = head(args)
        if symbolp(head(bnds)):
            return map_put(acc, string_downcase(str(head(bnds))), True)
        else:
            return xae_smv_bnd_names(bnds, acc)
    else:
        return acc

# Prevalidates `if-some`/`when-some` bindings and bodies for forbidden symbols.
def xae_t18_pv_some(hn: str, args) -> bool:
    sp = xae_t18_parse_some(hn, args)
    xae_t18_pv_some_bnds(al_at(sp, 0))
    if al_equal(hn, "if-some"):
        xae_pv_expr(al_at(sp, 1), None)
        if al_truthy(al_at(sp, 2)):
            return xae_pv_expr(al_at(sp, 3), None)
        else:
            return True
    else:
        return xae_pv_exprs(al_at(sp, 1), None)

# Checks forbidden binder names and initializer expressions in `if-some`/`when-some`.
# local
def xae_t18_pv_some_bnds(bnds) -> bool:
    if (bnds is None):
        return True
    else:
        b = head(bnds)
        v = al_at(b, 0)
        if al_truthy(xae_pv_bad_bind_p(str(v), True)):
            xae_pv_forbid(str(v))
        else:
            True
        if (not (al_at(b, 1) is None)):
            xae_pv_decl(al_at(b, 1))
        else:
            True
        xae_pv_expr(al_at(b, 2), None)
        return xae_t18_pv_some_bnds(tail(bnds))

# Prevalidates `if-match`/`when-match` expressions and record defaults (leaving patterns unwalked as calls).
def xae_t18_pv_ifmatch(hn: str, args) -> bool:
    sp = xae_t18_parse_ifmatch(hn, args)
    xae_pv_expr(al_at(sp, 1), None)
    xae_t18_walk_pat_dflts(al_at(sp, 0), (lambda e: xae_pv_expr(e, None)))
    if al_equal(hn, "if-match"):
        xae_pv_expr(al_at(sp, 2), None)
        if al_truthy(al_at(sp, 3)):
            return xae_pv_expr(al_at(sp, 4), None)
        else:
            return True
    else:
        return xae_pv_exprs(al_at(sp, 2), None)

# Validates type annotations in `if-some`/`when-some` (typed binders and sub-expressions).
def xae_t18_validate_some_types(hn: str, args, smap, tpset, effset) -> bool:
    sp = xae_t18_parse_some(hn, args)
    xae_t18_validate_some_bnds_types(al_at(sp, 0), smap, tpset, effset)
    if al_equal(hn, "if-some"):
        xae_validate_expr_types(al_at(sp, 1), smap, tpset, effset)
        if al_truthy(al_at(sp, 2)):
            return xae_validate_expr_types(al_at(sp, 3), smap, tpset, effset)
        else:
            return True
    else:
        return xae_validate_exprs_types(al_at(sp, 1), smap, tpset, effset)

# Validates optional type annotations and initializers of `if-some`/`when-some` bindings.
# local
def xae_t18_validate_some_bnds_types(bnds, smap, tpset, effset) -> bool:
    if (bnds is None):
        return True
    else:
        b = head(bnds)
        if (not (al_at(b, 1) is None)):
            xae_chk_not_values_type(xae_validate_and_expand_type(al_at(b, 1), smap, tpset, effset))
        else:
            True
        xae_validate_expr_types(al_at(b, 2), smap, tpset, effset)
        return xae_t18_validate_some_bnds_types(tail(bnds), smap, tpset, effset)

# Validates type annotations in `if-match`/`when-match` expressions and pattern defaults.
def xae_t18_validate_ifmatch_types(hn: str, args, smap, tpset, effset) -> bool:
    sp = xae_t18_parse_ifmatch(hn, args)
    xae_validate_expr_types(al_at(sp, 1), smap, tpset, effset)
    xae_t18_walk_pat_dflts(al_at(sp, 0), (lambda e: xae_validate_expr_types(e, smap, tpset, effset)))
    if al_equal(hn, "if-match"):
        xae_validate_expr_types(al_at(sp, 2), smap, tpset, effset)
        if al_truthy(al_at(sp, 3)):
            return xae_validate_expr_types(al_at(sp, 4), smap, tpset, effset)
        else:
            return True
    else:
        return xae_validate_exprs_types(al_at(sp, 2), smap, tpset, effset)

# Module-rewrites a `(record ...)` pattern: qualifies defaults in enclosing `base-lex`, leaves keys literal, binds puns/vars.
def xae_t18_mod_rw_rec_pat(args, base_lex, env, pvars, acc):
    if (not pairp(args)):
        return cons(reverse(acc), pvars)
    else:
        el = head(args)
        if (pairp(el) and al_truthy(xae_proper_list_p(el))):
            n = xae_proper_list_len_loop(el, 0)
            k = head(el)
            if (al_num_eq(n, 1) and
                symbolp(k) and
                (not (k is None)) and
                al_truthy(xae_t15_kw_sym_p(string_downcase(str(k))))):
                ks = str(k)
                blow = string_downcase(al_sub(ks, 1, al_len(ks)))
                return xae_t18_mod_rw_rec_pat(tail(args), base_lex, env, (
                    pvars
                    if (al_equal(blow, "_") or al_equal(blow, "t") or al_equal(blow, "nil"))
                    else map_put(pvars, blow, True)
                ), cons(el, acc))
            elif (al_num_eq(n, 2) and (not al_truthy(xae_t18_opt_kw_p(head(tail(el)))))):
                r1 = xae_mod_subpat_eval(head(tail(el)), None, env, pvars, base_lex)
                return xae_t18_mod_rw_rec_pat(tail(args), base_lex, env, tail(r1), cons([k, head(r1)], acc))
            elif (al_num_eq(n, 3) and al_truthy(xae_t18_opt_kw_p(head(tail(el))))):
                r1 = xae_mod_subpat_eval(nth(2, el), None, env, pvars, base_lex)
                return xae_t18_mod_rw_rec_pat(tail(args), base_lex, env, tail(r1), cons([k, head(tail(el)), head(r1)], acc))
            elif (al_num_eq(n, 4) and al_truthy(xae_t18_opt_kw_p(head(tail(el))))):
                bx = nth(2, el)
                ndflt = xae_mod_rw_expr(nth(3, el), base_lex, env)
                np = (
                    (
                        lambda blow:
                            (
                                pvars
                                if (al_equal(blow, "_") or al_equal(blow, "t") or al_equal(blow, "nil"))
                                else map_put(pvars, blow, True)
                            )
                    )(string_downcase(str(bx)))
                    if (symbolp(bx) and (not (bx is None)))
                    else pvars
                )
                return xae_t18_mod_rw_rec_pat(tail(args), base_lex, env, np, cons([k, head(tail(el)), bx, ndflt], acc))
            else:
                return xae_t18_mod_rw_rec_pat(tail(args), base_lex, env, pvars, cons(el, acc))
        else:
            return xae_t18_mod_rw_rec_pat(tail(args), base_lex, env, pvars, cons(el, acc))

# Module-rewrites `if-some`/`when-some` bindings sequentially and scopes binders over then/body only (not else).
def xae_t18_mod_rw_some(hd, hn: str, args, lex, env):
    bnds = head(args)
    is_if = al_equal(hn, "if-some")
    if (not (pairp(bnds) and al_truthy(xae_proper_list_p(bnds)))):
        return cons(hd, xae_mod_rw_exprs(args, lex, env))
    elif symbolp(head(bnds)):
        if al_num_eq(xae_proper_list_len_loop(bnds, 0), 2):
            ne = xae_mod_rw_expr(head(tail(bnds)), lex, env)
            nlex = map_put(lex, string_downcase(str(head(bnds))), True)
            nb = [head(bnds), ne]
            if al_truthy(is_if):
                nt = xae_mod_rw_expr(head(tail(args)), nlex, env)
                if pairp(tail(tail(args))):
                    return [hd, nb, nt, xae_mod_rw_expr(nth(2, args), lex, env)]
                else:
                    return [hd, nb, nt]
            else:
                return cons(hd, cons(nb, xae_mod_rw_exprs(tail(args), nlex, env)))
        else:
            return cons(hd, xae_mod_rw_exprs(args, lex, env))
    else:
        br = xae_mod_rw_let_bnds(bnds, lex, lex, True, env, None)
        rbnds = head(br)
        blex = tail(br)
        if al_truthy(is_if):
            nt = xae_mod_rw_expr(head(tail(args)), blex, env)
            if pairp(tail(tail(args))):
                return [hd, rbnds, nt, xae_mod_rw_expr(nth(2, args), lex, env)]
            else:
                return [hd, rbnds, nt]
        else:
            return cons(hd, cons(rbnds, xae_mod_rw_exprs(tail(args), blex, env)))

# Module-rewrites `if-match`/`when-match` (pat binders scope over then/body only, never else).
def xae_t18_mod_rw_ifmatch(hd, hn: str, args, lex, env):
    is_if = al_equal(hn, "if-match")
    pr = xae_mod_pat_eval(head(args), None, env, lex)
    npat = head(pr)
    clex = tail(pr)
    ne = xae_mod_rw_expr(head(tail(args)), lex, env)
    if al_truthy(is_if):
        nt = xae_mod_rw_expr(nth(2, args), clex, env)
        if pairp(tail(tail(tail(args)))):
            return [hd, npat, ne, nt, xae_mod_rw_expr(nth(3, args), lex, env)]
        else:
            return [hd, npat, ne, nt]
    else:
        return cons(hd, cons(npat, cons(ne, xae_mod_rw_exprs(tail(tail(args)), clex, env))))

# Macro-expands record pattern defaults in `pat` under enclosing `lex` without touching keys or types.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_t18_mac_exp_pat(pat, mmap, lex, mid, tot, menv):
    if ((not pairp(pat)) or (not symbolp(head(pat)))):
        return (pat, mid, tot)
    elif (al_eq(head(pat), sym("quote")) or al_eq(head(pat), sym("__xa_vec_lit"))):
        return (pat, mid, tot)
    elif al_truthy(xae_t18_ty_pat_p(pat)):
        if (pairp(tail(pat)) and pairp(tail(tail(pat)))):
            np, m1, t1 = xae_t18_mac_exp_pat(head(tail(pat)), mmap, lex, mid, tot, menv)
            return (cons(head(pat), cons(np, tail(tail(pat)))), m1, t1)
        else:
            return (pat, mid, tot)
    elif al_truthy(xae_t18_rec_pat_p(pat)):
        nf, m1, t1 = xae_t18_mac_exp_rec_args(tail(pat), mmap, lex, mid, tot, menv, None)
        return (cons(head(pat), nf), m1, t1)
    else:
        ns, m1, t1 = xae_t18_mac_exp_pat_list(tail(pat), mmap, lex, mid, tot, menv, None)
        return (cons(head(pat), ns), m1, t1)

# Helper macro-expanding record field sub-patterns and default expressions.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_t18_mac_exp_rec_args(args, mmap, lex, mid, tot, menv, acc):
    if (not pairp(args)):
        return (reverse(acc), mid, tot)
    else:
        el = head(args)
        if (pairp(el) and al_truthy(xae_proper_list_p(el))):
            n = xae_proper_list_len_loop(el, 0)
            if (al_num_eq(n, 2) and (not al_truthy(xae_t18_opt_kw_p(head(tail(el)))))):
                np, m1, t1 = xae_t18_mac_exp_pat(head(tail(el)), mmap, lex, mid, tot, menv)
                return xae_t18_mac_exp_rec_args(tail(args), mmap, lex, m1, t1, menv, cons([head(el), np], acc))
            elif (al_num_eq(n, 3) and al_truthy(xae_t18_opt_kw_p(head(tail(el))))):
                np, m1, t1 = xae_t18_mac_exp_pat(nth(2, el), mmap, lex, mid, tot, menv)
                return xae_t18_mac_exp_rec_args(tail(args), mmap, lex, m1, t1, menv, cons([head(el), head(tail(el)), np], acc))
            elif (al_num_eq(n, 4) and al_truthy(xae_t18_opt_kw_p(head(tail(el))))):
                nd, m1, t1 = xae_mac_exp_expr(nth(3, el), mmap, lex, 0, mid, tot, menv)
                return xae_t18_mac_exp_rec_args(tail(args), mmap, lex, m1, t1, menv, cons([head(el), head(tail(el)), nth(2, el), nd], acc))
            else:
                return xae_t18_mac_exp_rec_args(tail(args), mmap, lex, mid, tot, menv, cons(el, acc))
        else:
            return xae_t18_mac_exp_rec_args(tail(args), mmap, lex, mid, tot, menv, cons(el, acc))

# Helper macro-expanding a list of sub-patterns.
# local
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_t18_mac_exp_pat_list(ps, mmap, lex, mid, tot, menv, acc):
    if (not pairp(ps)):
        return (reverse(acc), mid, tot)
    else:
        np, m1, t1 = xae_t18_mac_exp_pat(head(ps), mmap, lex, mid, tot, menv)
        return xae_t18_mac_exp_pat_list(tail(ps), mmap, lex, m1, t1, menv, cons(np, acc))

# Macro-expands `if-some`/`when-some` bindings and branches with proper sequential lexical shadowing.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_t18_mac_exp_some(hd, hn: str, args, mmap, lex, mid, tot, menv):
    bnds = head(args)
    is_if = al_equal(hn, "if-some")
    if (not (pairp(bnds) and al_truthy(xae_proper_list_p(bnds)))):
        na, m1, t1 = xae_mac_exp_list(args, mmap, lex, mid, tot, menv, None)
        return (cons(hd, na), m1, t1)
    elif (symbolp(head(bnds)) and al_num_eq(xae_proper_list_len_loop(bnds, 0), 2)):
        ne, m1, t1 = xae_mac_exp_expr(head(tail(bnds)), mmap, lex, 0, mid, tot, menv)
        nlex = map_put(lex, string_downcase(str(head(bnds))), True)
        nb = [head(bnds), ne]
        if al_truthy(is_if):
            nt, m2, t2 = xae_mac_exp_expr(head(tail(args)), mmap, nlex, 0, m1, t1, menv)
            if pairp(tail(tail(args))):
                nel, m3, t3 = xae_mac_exp_expr(nth(2, args), mmap, lex, 0, m2, t2, menv)
                return ([hd, nb, nt, nel], m3, t3)
            else:
                return ([hd, nb, nt], m2, t2)
        else:
            nbody, m2, t2 = xae_mac_exp_list(tail(args), mmap, nlex, m1, t1, menv, None)
            return (cons(hd, cons(nb, nbody)), m2, t2)
    else:
        nb, blex, m1, t1 = xae_mac_exp_let_bnds(bnds, mmap, lex, lex, True, mid, tot, menv, None)
        if al_truthy(is_if):
            nt, m2, t2 = xae_mac_exp_expr(head(tail(args)), mmap, blex, 0, m1, t1, menv)
            if pairp(tail(tail(args))):
                nel, m3, t3 = xae_mac_exp_expr(nth(2, args), mmap, lex, 0, m2, t2, menv)
                return ([hd, nb, nt, nel], m3, t3)
            else:
                return ([hd, nb, nt], m2, t2)
        else:
            nbody, m2, t2 = xae_mac_exp_list(tail(args), mmap, blex, m1, t1, menv, None)
            return (cons(hd, cons(nb, nbody)), m2, t2)

# Macro-expands `if-match`/`when-match` scrutinee, pattern defaults, and branches under pattern shadowing.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_t18_mac_exp_ifmatch(hd, hn: str, args, mmap, lex, mid, tot, menv):
    is_if = al_equal(hn, "if-match")
    npat, m0, t0 = xae_t18_mac_exp_pat(head(args), mmap, lex, mid, tot, menv)
    ne, m1, t1 = xae_mac_exp_expr(head(tail(args)), mmap, lex, 0, m0, t0, menv)
    nlex = xae_mac_clause_pat_lex(npat, lex)
    if al_truthy(is_if):
        nt, m2, t2 = xae_mac_exp_expr(nth(2, args), mmap, nlex, 0, m1, t1, menv)
        if pairp(tail(tail(tail(args)))):
            nel, m3, t3 = xae_mac_exp_expr(nth(3, args), mmap, lex, 0, m2, t2, menv)
            return ([hd, npat, ne, nt, nel], m3, t3)
        else:
            return ([hd, npat, ne, nt], m2, t2)
    else:
        nbody, m2, t2 = xae_mac_exp_list(tail(tail(args)), mmap, nlex, m1, t1, menv, None)
        return (cons(hd, cons(npat, cons(ne, nbody))), m2, t2)

# Pushes macro-use work items for record defaults nested in `pat` onto `stk` under enclosing `lex`.
def xae_t18_mac_uses_pat_dflts(pat, lex, stk):
    if ((not pairp(pat)) or (not symbolp(head(pat)))):
        return stk
    elif (al_eq(head(pat), sym("quote")) or al_eq(head(pat), sym("__xa_vec_lit"))):
        return stk
    elif al_truthy(xae_t18_ty_pat_p(pat)):
        if (pairp(tail(pat)) and pairp(tail(tail(pat)))):
            return xae_t18_mac_uses_pat_dflts(head(tail(pat)), lex, stk)
        else:
            return stk
    elif al_truthy(xae_t18_rec_pat_p(pat)):
        return xae_t18_mac_uses_rec_dflts(tail(pat), lex, stk)
    else:
        return xae_t18_mac_uses_pats_dflts(tail(pat), lex, stk)

# Helper pushing default expressions from record field patterns onto the macro-use stack.
# local
def xae_t18_mac_uses_rec_dflts(args, lex, stk):
    if (not pairp(args)):
        return stk
    else:
        el = head(args)
        s1 = (
            (
                lambda n:
                    (xae_t18_mac_uses_pat_dflts(head(tail(el)), lex, stk) if (al_num_eq(n, 2) and (not al_truthy(xae_t18_opt_kw_p(head(tail(el)))))) else (xae_t18_mac_uses_pat_dflts(nth(2, el), lex, stk) if (al_num_eq(n, 3) and al_truthy(xae_t18_opt_kw_p(head(tail(el))))) else (cons(cons(nth(3, el), lex), stk) if (al_num_eq(n, 4) and al_truthy(xae_t18_opt_kw_p(head(tail(el))))) else stk)))
            )(xae_proper_list_len_loop(el, 0))
            if (pairp(el) and al_truthy(xae_proper_list_p(el)))
            else stk
        )
        return xae_t18_mac_uses_rec_dflts(tail(args), lex, s1)

# Helper pushing default expressions from a list of sub-patterns onto the macro-use stack.
# local
def xae_t18_mac_uses_pats_dflts(ps, lex, stk):
    if (not pairp(ps)):
        return stk
    else:
        return xae_t18_mac_uses_pats_dflts(tail(ps), lex, xae_t18_mac_uses_pat_dflts(head(ps), lex, stk))

# Pushes macro-use work items for `if-some`/`when-some` onto `rem`.
def xae_t18_mac_uses_some(hn: str, tl, lex, rem):
    bnds = head(tl)
    is_if = al_equal(hn, "if-some")
    if (not (pairp(bnds) and al_truthy(xae_proper_list_p(bnds)))):
        return xae_mac_push_lex(tl, lex, rem)
    elif (symbolp(head(bnds)) and al_num_eq(xae_proper_list_len_loop(bnds, 0), 2)):
        nlex = map_put(lex, string_downcase(str(head(bnds))), True)
        r1 = cons(cons(head(tail(bnds)), lex), rem)
        if al_truthy(is_if):
            r2 = cons(cons(head(tail(tl)), nlex), r1)
            if pairp(tail(tail(tl))):
                return cons(cons(nth(2, tl), lex), r2)
            else:
                return r2
        else:
            return xae_mac_push_lex(tail(tl), nlex, r1)
    else:
        pr = xae_mac_uses_let_bnds(bnds, lex, lex, True, rem)
        if al_truthy(is_if):
            r1 = cons(cons(head(tail(tl)), tail(pr)), head(pr))
            if pairp(tail(tail(tl))):
                return cons(cons(nth(2, tl), lex), r1)
            else:
                return r1
        else:
            return xae_mac_push_lex(tail(tl), tail(pr), head(pr))

# Pushes macro-use work items for `if-match`/`when-match` (including record defaults) onto `rem`.
def xae_t18_mac_uses_ifmatch(hn: str, tl, lex, rem):
    pat = head(tl)
    is_if = al_equal(hn, "if-match")
    nlex = xae_mac_clause_pat_lex(pat, lex)
    r0 = xae_t18_mac_uses_pat_dflts(pat, lex, cons(cons(head(tail(tl)), lex), rem))
    if al_truthy(is_if):
        r1 = cons(cons(nth(2, tl), nlex), r0)
        if pairp(tail(tail(tail(tl)))):
            return cons(cons(nth(3, tl), lex), r1)
        else:
            return r1
    else:
        return xae_mac_push_lex(tail(tail(tl)), nlex, r0)

# Maps `xae-smv-plug` over expanded `or` alternatives of a `(: p T)` sub-pattern without touching `T`.
# local
def xae_t18_plug_ty_alts(hd, alts, tail_2, ctx, acc):
    if (alts is None):
        return reverse(acc)
    else:
        return xae_t18_plug_ty_alts(hd, tail(alts), tail_2, ctx, cons(xae_smv_plug(cons(hd, cons(head(alts), tail_2)), ctx), acc))

# Finds the leftmost `or` inside `(: p T)`'s `p` only (ignoring `T`), else continues `xae-smv-find-or-cont`.
def xae_t18_smv_find_or_ty(cur, ctx):
    if (pairp(tail(cur)) and pairp(tail(tail(cur)))):
        alts = xae_smv_find_or(head(tail(cur)), None)
        if (alts is None):
            return xae_smv_find_or_cont(cur, ctx)
        else:
            return xae_t18_plug_ty_alts(head(cur), alts, tail(tail(cur)), ctx, None)
    else:
        return xae_smv_find_or_cont(cur, ctx)

# Rebuilds a record pattern for each expanded `or` alternative in one field slot and plugs into `ctx`.
# local
def xae_t18_plug_rec_alts(hd, prev_rev, field_fn, alts, rest, ctx, acc):
    if (alts is None):
        return reverse(acc)
    else:
        nrec = cons(hd, xae_rev_onto(prev_rev, cons(field_fn(head(alts)), rest)))
        return xae_t18_plug_rec_alts(hd, prev_rev, field_fn, tail(alts), rest, ctx, cons(xae_smv_plug(nrec, ctx), acc))

# Searches `req`/`opt` sub-patterns of a `(record ...)` pattern for a leftmost `or`, skipping keys and defaults.
# local
def xae_t18_smv_find_or_rec_loop(hd, xs, prev_rev, cur, ctx):
    if (not pairp(xs)):
        return xae_smv_find_or_cont(cur, ctx)
    else:
        el = head(xs)
        rest = tail(xs)
        if (pairp(el) and al_truthy(xae_proper_list_p(el))):
            n = xae_proper_list_len_loop(el, 0)
            if (al_num_eq(n, 2) and (not al_truthy(xae_t18_opt_kw_p(head(tail(el)))))):
                alts = xae_smv_find_or(head(tail(el)), None)
                if (alts is None):
                    return xae_t18_smv_find_or_rec_loop(hd, rest, cons(el, prev_rev), cur, ctx)
                else:
                    return xae_t18_plug_rec_alts(hd, prev_rev, (lambda a: [head(el), a]), alts, rest, ctx, None)
            elif (al_num_eq(n, 3) and al_truthy(xae_t18_opt_kw_p(head(tail(el))))):
                alts = xae_smv_find_or(nth(2, el), None)
                if (alts is None):
                    return xae_t18_smv_find_or_rec_loop(hd, rest, cons(el, prev_rev), cur, ctx)
                else:
                    return xae_t18_plug_rec_alts(hd, prev_rev, (lambda a: [head(el), head(tail(el)), a]), alts, rest, ctx, None)
            else:
                return xae_t18_smv_find_or_rec_loop(hd, rest, cons(el, prev_rev), cur, ctx)
        else:
            return xae_t18_smv_find_or_rec_loop(hd, rest, cons(el, prev_rev), cur, ctx)

# Entry point for `xae-smv-find-or` on `(record ...)` patterns.
def xae_t18_smv_find_or_rec(cur, ctx):
    return xae_t18_smv_find_or_rec_loop(head(cur), tail(cur), None, cur, ctx)

# Finds the first dyn trait name inside `raw-ty`, looking through type aliases, `?`, `or`, and `u` (never into containers).
def xae_t18b_dyn_trait_in(raw_ty, smap, tpset, depth: int):
    if ((raw_ty is None) or (depth > 32)):
        return None
    else:
        ty = xae_expand_type(raw_ty, smap, tpset, {}, {})
        if al_truthy(xae_t18b_dyn_form_p(ty)):
            sp = (xae_t18b_try_parse_dyn_spec(head(tail(ty))) if pairp(tail(ty)) else None)
            if (sp is None):
                return None
            else:
                return al_at(sp, 0)
        elif (pairp(ty) and symbolp(head(ty)) and (not (head(ty) is None))):
            hs = string_downcase(str(head(ty)))
            if (al_equal(hs, "?") and pairp(tail(ty))):
                return xae_t18b_dyn_trait_in(head(tail(ty)), smap, tpset, al_wrap((depth + 1)))
            elif (al_equal(hs, "or") or al_equal(hs, "u")):
                return xae_t18b_dyn_trait_in_list(tail(ty), smap, tpset, al_wrap((depth + 1)))
            else:
                return None
        else:
            return None

# Scans union member types for the first dyn trait name.
# local
def xae_t18b_dyn_trait_in_list(ts, smap, tpset, depth: int):
    if (not pairp(ts)):
        return None
    else:
        hit = xae_t18b_dyn_trait_in(head(ts), smap, tpset, depth)
        if (not (hit is None)):
            return hit
        else:
            return xae_t18b_dyn_trait_in_list(tail(ts), smap, tpset, depth)

# Returns the trait name when `raw-ty` is purely `(dyn T)` (or nullable `(? (dyn T))`), never a multi-member union.
# local
def xae_t18b_pure_dyn_trait(raw_ty, smap, tpset, depth: int):
    if ((raw_ty is None) or (depth > 32)):
        return None
    else:
        ty = xae_expand_type(raw_ty, smap, tpset, {}, {})
        if al_truthy(xae_t18b_dyn_form_p(ty)):
            sp = (xae_t18b_try_parse_dyn_spec(head(tail(ty))) if pairp(tail(ty)) else None)
            if (sp is None):
                return None
            else:
                return al_at(sp, 0)
        elif (pairp(ty) and
            symbolp(head(ty)) and
            (not (head(ty) is None)) and
            al_equal(string_downcase(str(head(ty))), "?") and
            pairp(tail(ty))):
            return xae_t18b_pure_dyn_trait(head(tail(ty)), smap, tpset, al_wrap((depth + 1)))
        else:
            return None

# Raises the compiler-parity static opacity diagnostic naming the current function (when inside one) and trait `tn`.
# local
def xae_t18b_opaque_err(tn: str, ctx):
    fnm = al_vec_get_or(ctx, 4, None)
    return xae_raise(("Type error" + ("" if (fnm is None) else (" in " + fnm)) + ": dyn values are opaque; call a trait method of " + tn))

# Checks that no argument at index `i < lim` has a statically dyn type.
# local
def xae_t18b_chk_opaque_args(args, i: int, lim: int, env, tpset, ctx) -> bool:
    if ((not pairp(args)) or (i >= lim)):
        return True
    else:
        ty = xae_t18b_infer_ty(head(args), env, tpset, ctx)
        tn = xae_t18b_dyn_trait_in(ty, al_at(ctx, 0), tpset, 0)
        if (not (tn is None)):
            return xae_t18b_opaque_err(tn, ctx)
        else:
            return xae_t18b_chk_opaque_args(tail(args), al_wrap((i + 1)), lim, env, tpset, ctx)

# Checks that no key argument (even positions) of a `(map k v ...)` literal has a statically dyn type.
# local
def xae_t18b_chk_opaque_keys(args, env, tpset, ctx) -> bool:
    if (not pairp(args)):
        return True
    else:
        ty = xae_t18b_infer_ty(head(args), env, tpset, ctx)
        tn = xae_t18b_dyn_trait_in(ty, al_at(ctx, 0), tpset, 0)
        if (not (tn is None)):
            return xae_t18b_opaque_err(tn, ctx)
        else:
            return xae_t18b_chk_opaque_keys((tail(tail(args)) if pairp(tail(args)) else None), env, tpset, ctx)

# Enforces `(dyn Trait)` opacity on builtin calls, mirroring the compiler's `xa-trdyn-bi-opaque`.
def xae_t18b_chk_bi_opaque(h: str, args, env, tpset, ctx) -> bool:
    if ((h in env) or
        (h in al_at(ctx, 1)) or
        (h in al_at(ctx, 2)) or
        (h in al_at(ctx, 3)) or
        (not (xae_trait_of_method(h, al_at(ctx, 0)) is None))):
        return True
    elif (al_equal(h, "funcall") and pairp(args) and symbolp(head(args)) and (not (head(args) is None))):
        return xae_t18b_chk_bi_opaque(string_downcase(str(head(args))), tail(args), env, tpset, ctx)
    elif (al_equal(h, "at") or
        al_equal(h, "vec-ref") or
        al_equal(h, "elt") or
        al_equal(h, "nth") or
        al_equal(h, "len") or
        al_equal(h, "vec-len") or
        al_equal(h, "length") or
        al_equal(h, "equal") or
        al_equal(h, "eq") or
        al_equal(h, "=") or
        al_equal(h, "hash") or
        al_equal(h, "vec->list") or
        al_equal(h, "vec-slice") or
        al_equal(h, "vec-sub") or
        al_equal(h, "vec-append") or
        al_equal(h, "vec-take") or
        al_equal(h, "vec-drop") or
        al_equal(h, "vec-tail") or
        al_equal(h, "vec-copy") or
        al_equal(h, "vec-concat") or
        al_equal(h, "pvec-ref") or
        al_equal(h, "pvec-get") or
        al_equal(h, "pvec-get-or") or
        al_equal(h, "pvec-len") or
        al_equal(h, "slice") or
        al_equal(h, "sub") or
        al_equal(h, "car") or
        al_equal(h, "cdr") or
        al_equal(h, "first") or
        al_equal(h, "rest") or
        al_equal(h, "reverse") or
        al_equal(h, "string-length") or
        al_equal(h, "aref")):
        return xae_t18b_chk_opaque_args(args, 0, 1000, env, tpset, ctx)
    elif (al_equal(h, "put") or
        al_equal(h, "get") or
        al_equal(h, "get-or") or
        al_equal(h, "map-get") or
        al_equal(h, "map-get-or") or
        al_equal(h, "map-put") or
        al_equal(h, "has") or
        al_equal(h, "map-has") or
        al_equal(h, "del") or
        al_equal(h, "map-del") or
        al_equal(h, "vec-set") or
        al_equal(h, "vec-get-or")):
        return xae_t18b_chk_opaque_args(args, 0, 2, env, tpset, ctx)
    elif (al_equal(h, "vec-push") or al_equal(h, "pvec-push") or al_equal(h, "pvec-set")):
        return xae_t18b_chk_opaque_args(args, 0, 1, env, tpset, ctx)
    elif al_equal(h, "pmap-vec"):
        if (pairp(args) and pairp(tail(args))):
            return xae_t18b_chk_opaque_args(tail(args), 0, 1, env, tpset, ctx)
        else:
            return True
    elif al_equal(h, "pfold"):
        if (pairp(args) and
            pairp(tail(args)) and
            pairp(tail(tail(args))) and
            pairp(tail(tail(tail(args))))):
            return xae_t18b_chk_opaque_args(tail(tail(tail(args))), 0, 1, env, tpset, ctx)
        else:
            return True
    elif al_equal(h, "map"):
        return xae_t18b_chk_opaque_keys(args, env, tpset, ctx)
    else:
        return True

# True when `raw-ty` (expanded, peeling `?` and `or`) contains a `vec`, `vector`, or `tuple` type pattern member.
# local
def xae_t18b_ty_vec_like_p(raw_ty, smap, tpset, depth: int) -> bool:
    if ((raw_ty is None) or (depth > 32)):
        return None
    else:
        ty = xae_expand_type(raw_ty, smap, tpset, {}, {})
        if (symbolp(ty) and (not (ty is None))):
            s = string_downcase(str(ty))
            return (al_equal(s, "vec") or (al_equal(s, "vector") or al_equal(s, "tuple")))
        elif (pairp(ty) and symbolp(head(ty)) and (not (head(ty) is None))):
            hs = string_downcase(str(head(ty)))
            if (al_equal(hs, "vec") or al_equal(hs, "vector") or al_equal(hs, "tuple")):
                return True
            elif (al_equal(hs, "?") and pairp(tail(ty))):
                return xae_t18b_ty_vec_like_p(head(tail(ty)), smap, tpset, al_wrap((depth + 1)))
            elif al_equal(hs, "or"):
                return xae_t18b_ty_vec_like_list_p(tail(ty), smap, tpset, al_wrap((depth + 1)))
            else:
                return None
        else:
            return None

# Scans a union member list for any vec/vector/tuple member.
# local
def xae_t18b_ty_vec_like_list_p(ts, smap, tpset, depth: int) -> bool:
    if (not pairp(ts)):
        return None
    elif al_truthy(xae_t18b_ty_vec_like_p(head(ts), smap, tpset, depth)):
        return True
    else:
        return xae_t18b_ty_vec_like_list_p(tail(ts), smap, tpset, depth)

# True when `raw-ty` expands to a structural `(record ...)` or `map` type that can never match a pure `(dyn T)`.
# local
def xae_t18b_ty_rec_or_map_p(raw_ty, smap, tpset) -> bool:
    ty = xae_expand_type(raw_ty, smap, tpset, {}, {})
    if (symbolp(ty) and (not (ty is None))):
        return al_equal(string_downcase(str(ty)), "map")
    elif (pairp(ty) and symbolp(head(ty)) and (not (head(ty) is None))):
        hs = string_downcase(str(head(ty)))
        return al_or(xae_t15_record_head_p(hs), lambda: al_equal(hs, "map"))
    else:
        return None

# Recursively checks `pat` against scrutinee type `sty` for forged dyn tags, opaque vector/literal patterns,
# impossible record patterns, and nested sub-pattern opacity (`cons`, `list`, `vec`, `record`, struct/ADT, `:`, `or`).
def xae_t18b_chk_pat_opaque(pat, sty, arm_idx: int, smap, tpset, ctx) -> bool:
    dyn_tn = xae_t18b_dyn_trait_in(sty, smap, tpset, 0)
    pure_tn = xae_t18b_pure_dyn_trait(sty, smap, tpset, 0)
    if vecp(pat):
        if al_truthy(xae_t18b_has_forged_dyn_p(pat)):
            return xae_raise("Type error: dyn values are built only by pack-dyn")
        elif (not (dyn_tn is None)):
            return xae_t18b_opaque_err(dyn_tn, ctx)
        else:
            return True
    elif (not (pairp(pat) and symbolp(head(pat)) and (not (head(pat) is None)))):
        return True
    else:
        hn = string_downcase(str(head(pat)))
        fnm = al_vec_get_or(ctx, 4, None)
        if al_equal(hn, "quote"):
            if al_truthy(xae_t18b_has_forged_dyn_p(tail(pat))):
                return xae_raise("Type error: dyn values are built only by pack-dyn")
            else:
                return True
        elif al_equal(hn, "__xa_vec_lit"):
            if al_truthy(xae_t18b_has_forged_dyn_p(tail(pat))):
                return xae_raise("Type error: dyn values are built only by pack-dyn")
            elif (not (dyn_tn is None)):
                return xae_t18b_opaque_err(dyn_tn, ctx)
            else:
                return True
        elif al_equal(hn, "or"):
            return xae_t18b_chk_pats_opaque(tail(pat), sty, arm_idx, smap, tpset, ctx)
        elif al_equal(hn, "vec"):
            if (not (dyn_tn is None)):
                return xae_t18b_opaque_err(dyn_tn, ctx)
            else:
                return xae_t18b_chk_vec_subpats(tail(pat), sty, arm_idx, smap, tpset, ctx)
        elif (al_equal(hn, ":") and pairp(tail(pat)) and pairp(tail(tail(pat)))):
            sub = head(tail(pat))
            rty = nth(2, pat)
            if ((not (dyn_tn is None)) and al_truthy(xae_t18b_ty_vec_like_p(rty, smap, tpset, 0))):
                return xae_t18b_opaque_err(dyn_tn, ctx)
            elif ((not (pure_tn is None)) and al_truthy(xae_t18b_ty_rec_or_map_p(rty, smap, tpset))):
                return xae_raise(("Type error" + ("" if (fnm is None) else (" in " + fnm)) + ": match arm " + str(arm_idx) + " (" + xae_format_sexp(pat) + ") can never match struct: dyn:" + xae_t18b_dyn_nom(pure_tn)))
            else:
                return xae_t18b_chk_pat_opaque(sub, sty, arm_idx, smap, tpset, ctx)
        elif al_equal(hn, "record"):
            if (not (pure_tn is None)):
                return xae_raise(("Type error" + ("" if (fnm is None) else (" in " + fnm)) + ": match arm " + str(arm_idx) + " (" + xae_format_sexp(pat) + ") can never match struct: dyn:" + xae_t18b_dyn_nom(pure_tn)))
            else:
                return xae_t18b_chk_rec_subpats(tail(pat), sty, arm_idx, smap, tpset, ctx)
        else:
            return xae_t18b_chk_nested_pat(hn, tail(pat), sty, arm_idx, smap, tpset, ctx)

# Applies `xae-t18b-chk-pat-opaque` across every alternative of an `or` pattern.
# local
def xae_t18b_chk_pats_opaque(ps, sty, arm_idx: int, smap, tpset, ctx) -> bool:
    if (not pairp(ps)):
        return True
    else:
        xae_t18b_chk_pat_opaque(head(ps), sty, arm_idx, smap, tpset, ctx)
        return xae_t18b_chk_pats_opaque(tail(ps), sty, arm_idx, smap, tpset, ctx)

# Checks paired sub-patterns against corresponding element types (or nil when the type list ends).
# local
def xae_t18b_chk_zip_pats(ps, ts, arm_idx: int, smap, tpset, ctx) -> bool:
    if (not pairp(ps)):
        return True
    else:
        xae_t18b_chk_pat_opaque(head(ps), (head(ts) if pairp(ts) else None), arm_idx, smap, tpset, ctx)
        return xae_t18b_chk_zip_pats(tail(ps), (tail(ts) if pairp(ts) else None), arm_idx, smap, tpset, ctx)

# Checks every sub-pattern in `ps` against one uniform element type `ety`.
# local
def xae_t18b_chk_all_pats(ps, ety, arm_idx: int, smap, tpset, ctx) -> bool:
    if (not pairp(ps)):
        return True
    else:
        xae_t18b_chk_pat_opaque(head(ps), ety, arm_idx, smap, tpset, ctx)
        return xae_t18b_chk_all_pats(tail(ps), ety, arm_idx, smap, tpset, ctx)

# Descends into `(vec p ...)` sub-patterns using element/tuple types from expanded `sty`.
# local
def xae_t18b_chk_vec_subpats(ps, sty, arm_idx: int, smap, tpset, ctx) -> bool:
    u = (None if (sty is None) else xae_expand_type(xae_t12_unwrap_opt(sty), smap, tpset, {}, {}))
    ch = (
        xae_unbang_type_str(head(u))
        if (pairp(u) and symbolp(head(u)) and (not (head(u) is None)))
        else ""
    )
    if ((al_equal(ch, "vec") or al_equal(ch, "vector")) and pairp(tail(u))):
        return xae_t18b_chk_all_pats(ps, head(tail(u)), arm_idx, smap, tpset, ctx)
    elif al_equal(ch, "tuple"):
        return xae_t18b_chk_zip_pats(ps, tail(u), arm_idx, smap, tpset, ctx)
    else:
        return xae_t18b_chk_all_pats(ps, None, arm_idx, smap, tpset, ctx)

# Descends into `(record f ...)` field sub-patterns using field types from an expanded record or map `sty`.
# local
def xae_t18b_chk_rec_subpats(fargs, sty, arm_idx: int, smap, tpset, ctx) -> bool:
    if (not pairp(fargs)):
        return True
    else:
        u = (None if (sty is None) else xae_expand_type(xae_t12_unwrap_opt(sty), smap, tpset, {}, {}))
        ch = (
            xae_unbang_type_str(head(u))
            if (pairp(u) and symbolp(head(u)) and (not (head(u) is None)))
            else ""
        )
        rfs = (al_at(xae_t15_parse_record(u), 1) if al_truthy(xae_t15_record_head_p(ch)) else None)
        mvt = ([sym("?"), nth(2, u)] if (al_equal(ch, "map") and pairp(tail(tail(u)))) else None)
        return xae_t18b_chk_rec_fargs(fargs, rfs, mvt, arm_idx, smap, tpset, ctx)

# Walks raw record pattern entries checking `(:k sub)` and `(:k :opt sub)` sub-patterns against their field types.
# local
def xae_t18b_chk_rec_fargs(fargs, rfs, mvt, arm_idx: int, smap, tpset, ctx) -> bool:
    if (not pairp(fargs)):
        return True
    else:
        el = head(fargs)
        if (pairp(el) and
            al_truthy(xae_proper_list_p(el)) and
            symbolp(head(el)) and
            (not (head(el) is None))):
            n = xae_proper_list_len_loop(el, 0)
            kw = string_downcase(str(head(el)))
            ft0 = (mvt if (rfs is None) else xae_t18b_rec_fty(rfs, kw, None))
            if (al_num_eq(n, 2) and (not al_truthy(xae_t18_opt_kw_p(head(tail(el)))))):
                xae_t18b_chk_pat_opaque(head(tail(el)), ft0, arm_idx, smap, tpset, ctx)
            elif (al_num_eq(n, 3) and al_truthy(xae_t18_opt_kw_p(head(tail(el))))):
                xae_t18b_chk_pat_opaque(nth(2, el), (None if (ft0 is None) else [sym("?"), ft0]), arm_idx, smap, tpset, ctx)
            else:
                True
        else:
            True
        return xae_t18b_chk_rec_fargs(tail(fargs), rfs, mvt, arm_idx, smap, tpset, ctx)

# Descends into `cons`, `list`, and struct/ADT constructor sub-patterns using component types from expanded `sty`.
# local
def xae_t18b_chk_nested_pat(hn: str, args, sty, arm_idx: int, smap, tpset, ctx) -> bool:
    u = (None if (sty is None) else xae_expand_type(xae_t12_unwrap_opt(sty), smap, tpset, {}, {}))
    ch = (
        xae_unbang_type_str(head(u))
        if (pairp(u) and symbolp(head(u)) and (not (head(u) is None)))
        else ""
    )
    if (al_equal(hn, "cons") and pairp(args) and pairp(tail(args))):
        if (al_equal(ch, "list") and pairp(tail(u))):
            xae_t18b_chk_pat_opaque(head(args), head(tail(u)), arm_idx, smap, tpset, ctx)
            return xae_t18b_chk_pat_opaque(head(tail(args)), u, arm_idx, smap, tpset, ctx)
        elif (al_equal(ch, "pair") and pairp(tail(tail(u)))):
            xae_t18b_chk_pat_opaque(head(args), head(tail(u)), arm_idx, smap, tpset, ctx)
            return xae_t18b_chk_pat_opaque(head(tail(args)), nth(2, u), arm_idx, smap, tpset, ctx)
        else:
            return xae_t18b_chk_all_pats(args, None, arm_idx, smap, tpset, ctx)
    elif al_equal(hn, "list"):
        return xae_t18b_chk_all_pats(args, (head(tail(u)) if (al_equal(ch, "list") and pairp(tail(u))) else None), arm_idx, smap, tpset, ctx)
    else:
        sctors = al_at(ctx, 2)
        mp = xae_split_mod_prefix(hn)
        crec = al_or(sctors.get((head(mp) + "make-" + tail(mp))), lambda: sctors.get(hn))
        ftys = (None if (crec is None) else (xae_t15_subst_many_list(al_at(crec, 2), xae_t18b_zip_binds(al_at(crec, 1), tail(u), {}), None) if (pairp(al_at(crec, 1)) and
            pairp(u) and
            al_equal(ch, al_at(crec, 0)) and
            al_num_eq(xae_proper_list_len_loop(al_at(crec, 1), 0), xae_proper_list_len_loop(tail(u), 0))) else al_at(crec, 2)))
        return xae_t18b_chk_zip_pats(args, ftys, arm_idx, smap, tpset, ctx)

