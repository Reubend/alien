# [Alien pure view (python) | 47 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# True when `f` is a raw `(newtype ...)` or `(macros/newtype ...)` declaration (or `<alias>/newtype`).
# local
def xan_t21a_raw_head_p(f, aliases) -> bool:
    return (
        (
            (
                (
                    (
                        lambda h:
                            (
                                al_equal(h, "newtype") or
                                (
                                    al_equal(h, "macros/newtype") or
                                    (al_bool((not (aliases is None))) and al_bool((h in aliases)))
                                )
                            )
                    )(string_downcase(str(head(f))))
                    if (not (head(f) is None))
                    else None
                )
                if symbolp(head(f))
                else None
            )
            if al_truthy(xan_proper_list_p(f))
            else None
        )
        if pairp(f)
        else None
    )

# True when `f` is a compiler `--macroexpand` carrier `(struct hdr (field (__xa_ntbase base)))`
# or post-refinement-desugar carrier `(struct hdr (field (__xa_ntbase base) pred ...))`.
# local
def xan_t21a_carrier_p(f) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            lambda fld:
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        lambda bt:
                                                            (
                                                                (
                                                                    (
                                                                        al_bool(al_num_eq(xan_proper_list_len(bt), 2)) and
                                                                        (symbolp(head(bt)) and al_equal(string_downcase(str(head(bt))), "__xa_ntbase"))
                                                                    )
                                                                    if al_truthy(xan_proper_list_p(bt))
                                                                    else None
                                                                )
                                                                if pairp(bt)
                                                                else None
                                                            )
                                                    )(head(tail(fld)))
                                                    if (not (head(fld) is None))
                                                    else None
                                                )
                                                if symbolp(head(fld))
                                                else None
                                            )
                                            if (xan_proper_list_len(fld) >= 2)
                                            else None
                                        )
                                        if al_truthy(xan_proper_list_p(fld))
                                        else None
                                    )
                                    if pairp(fld)
                                    else None
                                )
                        )(nth(2, f))
                        if (al_eq(head(f), sym("struct")) or al_eq(head(f), sym("defstruct")))
                        else None
                    )
                    if symbolp(head(f))
                    else None
                )
                if al_num_eq(xan_proper_list_len(f), 3)
                else None
            )
            if al_truthy(xan_proper_list_p(f))
            else None
        )
        if pairp(f)
        else None
    )

# Collects `"<alias>/newtype"` keys from `(import macros :as <alias>)` forms in the current scope.
# local
def xan_t21a_macro_aliases(forms, acc):
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        return xan_t21a_macro_aliases(tail(forms), (
            map_put(acc, (string_downcase(str(nth(3, f))) + "/newtype"), True)
            if (pairp(f) and
                al_truthy(xan_proper_list_p(f)) and
                (xan_proper_list_len(f) >= 4) and
                symbolp(head(f)) and
                al_equal(string_downcase(str(head(f))), "import") and
                symbolp(nth(1, f)) and
                al_equal(string_downcase(str(nth(1, f))), "macros") and
                symbolp(nth(2, f)) and
                al_equal(string_downcase(str(nth(2, f))), ":as") and
                symbolp(nth(3, f)) and
                (not (nth(3, f) is None)))
            else acc
        ))

# Fast-path check: true when `forms` (top-level or directly inside any `(module ...)`) contains a newtype or carrier.
def xan_t21a_present_p(forms, aliases) -> bool:
    if (not pairp(forms)):
        return None
    elif (al_truthy(xan_t21a_raw_head_p(head(forms), aliases)) or
        al_truthy(xan_t21a_carrier_p(head(forms)))):
        return True
    elif (pairp(head(forms)) and
        al_truthy(xan_proper_list_p(head(forms))) and
        al_eq(head(head(forms)), sym("module")) and
        pairp(tail(head(forms))) and
        al_truthy((
            lambda mb:
                xan_t21a_present_p(mb, xan_t21a_macro_aliases(mb, aliases))
        )(tail(tail(head(forms)))))):
        return True
    else:
        return xan_t21a_present_p(tail(forms), aliases)

# Reserved type names that a newtype declaration cannot shadow (matching Section 2.2 / lib/macros.aln).
# local
def xan_t21a_reserved_type_p(s: str) -> bool:
    return al_or(
        xan_builtin_type_name_p(s),
        lambda: (
            al_equal(s, "or") or
            (
                al_equal(s, "?") or
                (
                    al_equal(s, "tuple") or
                    (
                        al_equal(s, "fn") or
                        (
                            al_equal(s, "function") or
                            (
                                al_equal(s, "record") or
                                (
                                    al_equal(s, "!record") or
                                    (
                                        al_equal(s, "values") or
                                        (
                                            al_equal(s, "dyn") or
                                            (al_equal(s, "t") or (al_equal(s, "nil") or (al_equal(s, "_") or al_equal(s, "newtype"))))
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

# True for a valid newtype name symbol (plain identifier, not reserved, not keyword or `!`/`&`-prefixed).
# local
def xan_t21a_valid_type_name_p(s) -> bool:
    return (
        (
            (
                (
                    lambda low:
                        (
                            al_bool((al_len(low) > 0)) and
                            (
                                al_bool((not al_num_eq(al_at(low, 0), 58))) and
                                (
                                    al_bool((not al_num_eq(al_at(low, 0), 33))) and
                                    (
                                        al_bool((not al_num_eq(al_at(low, 0), 38))) and
                                        al_bool((not al_truthy(xan_t21a_reserved_type_p(low))))
                                    )
                                )
                            )
                        )
                )(string_downcase(str(s)))
                if (not al_eq(s, True))
                else None
            )
            if (not (s is None))
            else None
        )
        if symbolp(s)
        else None
    )

# True for a valid newtype parameter: plain type variable `a` or effect variable `!e` (not a capability or FBIP base).
# local
def xan_t21a_valid_tparam_p(p) -> bool:
    return (
        (
            (
                (
                    lambda low:
                        (None if al_num_eq(al_len(low), 0) else ((
                            lambda rest:
                                (
                                    al_bool((al_len(rest) > 0)) and
                                    (
                                        al_bool((not al_equal(rest, "pure"))) and
                                        (
                                            al_bool((not al_equal(rest, "unique"))) and
                                            (
                                                al_bool((not al_truthy(xan_bang_base_p(rest)))) and
                                                (
                                                    al_bool((not al_equal(rest, "strbuf"))) and
                                                    al_bool((not al_truthy(member(rest, ["io", "fs", "fs-ro", "fs-rw", "net", "exec", "actors", "jit", "try", "dyn", "ffi"]))))
                                                )
                                            )
                                        )
                                    )
                                )
                        )(al_sub(low, 1, al_len(low))) if al_num_eq(al_at(low, 0), 33) else (
                            al_bool((not al_num_eq(al_at(low, 0), 58))) and
                            (
                                al_bool((not al_num_eq(al_at(low, 0), 38))) and
                                al_bool((not al_truthy(xan_t21a_reserved_type_p(low))))
                            )
                        )))
                )(string_downcase(str(p)))
                if (not al_eq(p, True))
                else None
            )
            if (not (p is None))
            else None
        )
        if symbolp(p)
        else None
    )

# Validates a non-empty list of newtype type parameters with no duplicates.
# local
def xan_t21a_chk_tparams(tps, seen) -> XanRespair:
    if (tps is None):
        return cons(True, True)
    elif (not pairp(tps)):
        return cons(None, "newtype: invalid type header")
    elif (not al_truthy(xan_t21a_valid_tparam_p(head(tps)))):
        return cons(None, ("newtype: invalid type parameter " + str(head(tps))))
    elif (string_downcase(str(head(tps))) in seen):
        return cons(None, ("newtype: duplicate type parameter " + str(head(tps))))
    else:
        return xan_t21a_chk_tparams(tail(tps), map_put(seen, string_downcase(str(head(tps))), True))

# Validates a newtype header `Name` or `(Name tparam ...)`, returning `(cons t (cons name tparams))`.
# local
def xan_t21a_chk_hdr(hdr) -> XanRespair:
    if symbolp(hdr):
        if al_truthy(xan_t21a_valid_type_name_p(hdr)):
            return cons(True, cons(hdr, None))
        else:
            return cons(None, ("newtype: invalid type name " + str(hdr)))
    elif (pairp(hdr) and al_truthy(xan_proper_list_p(hdr))):
        if (not al_truthy(xan_t21a_valid_type_name_p(head(hdr)))):
            return cons(None, ("newtype: invalid type name " + str(head(hdr))))
        elif (tail(hdr) is None):
            return cons(None, ("newtype: generic type header expects at least 1 type parameter " + str(hdr)))
        else:
            return xan_let_ok((_ok(xan_t21a_chk_tparams(tail(hdr), {})))(), cons(True, cons(head(hdr), tail(hdr))))
    else:
        return cons(None, ("newtype: invalid type header " + str(hdr)))

# True for a valid `!`-prefixed atomic base type (e.g. `!vec`, `!map`, `!strbuf`, `!i64-vec`).
# local
def xan_t21a_valid_bang_sym_p(low: str) -> bool:
    return (
        (
            (
                lambda rest:
                    al_or(xan_bang_base_p(rest), lambda: (al_equal(rest, "strbuf") or al_equal(rest, "record")))
            )(al_sub(low, 1, al_len(low)))
            if al_num_eq(al_at(low, 0), 33)
            else None
        )
        if (al_len(low) > 1)
        else None
    )

# Validates the surface base type expression of a newtype declaration.
# local
def xan_t21a_chk_base(base) -> XanRespair:
    if (symbolp(base) and (not (base is None)) and (not al_eq(base, True))):
        low = string_downcase(str(base))
        if (al_num_eq(al_at(low, 0), 33) and (not al_truthy(xan_t21a_valid_bang_sym_p(low)))):
            return cons(None, ("newtype: invalid base type " + str(base)))
        else:
            return cons(True, base)
    elif (pairp(base) and al_truthy(xan_proper_list_p(base)) and (not (head(base) is None))):
        return cons(True, base)
    else:
        return cons(None, ("newtype: invalid base type " + str(base)))

# Validates the optional field name of a newtype declaration (rejecting `p`, `_`, keywords, booleans).
# local
def xan_t21a_chk_field(fld) -> XanRespair:
    if (symbolp(fld) and
        (not (fld is None)) and
        (not al_eq(fld, True)) and
        al_truthy((
            lambda low:
                (
                    al_bool((al_len(low) > 0)) and
                    (
                        al_bool((not al_equal(low, "p"))) and
                        (
                            al_bool((not al_equal(low, "_"))) and
                            (
                                al_bool((not al_num_eq(al_at(low, 0), 58))) and
                                (al_bool((not al_num_eq(al_at(low, 0), 33))) and al_bool((not al_num_eq(al_at(low, 0), 38))))
                            )
                        )
                    )
                )
        )(string_downcase(str(fld))))):
        return cons(True, fld)
    else:
        return cons(None, ("newtype: invalid field name " + str(fld)))

# Rejects any newtype header type parameter used as a vector length index in `base` (Section 2.1, message 17).
# local
def xan_t21a_chk_no_len_param(stk, tp_set) -> XanRespair:
    if (stk is None):
        return cons(True, True)
    elif pairp(head(stk)):
        e = head(stk)
        if (al_truthy(xan_proper_list_p(e)) and symbolp(head(e)) and (not (head(e) is None))):
            h = xan_unbang_type_str(head(e))
            ln = xan_proper_list_len(e)
            if ((al_equal(h, "vec") or al_equal(h, "vector")) and
                al_num_eq(ln, 3) and
                symbolp(nth(2, e)) and
                (string_downcase(str(nth(2, e))) in tp_set)):
                return cons(
                    None,
                    ("newtype: length parameter " + str(nth(2, e)) + " is not supported in a newtype header")
                )
            elif (al_truthy(xan_packed_vec_base_p(h)) and
                al_num_eq(ln, 2) and
                symbolp(nth(1, e)) and
                (string_downcase(str(nth(1, e))) in tp_set)):
                return cons(
                    None,
                    ("newtype: length parameter " + str(nth(1, e)) + " is not supported in a newtype header")
                )
            else:
                return xan_t21a_chk_no_len_param(xan_append_fast(tail(e), tail(stk)), tp_set)
        else:
            return xan_t21a_chk_no_len_param(cons(head(e), cons(tail(e), tail(stk))), tp_set)
    else:
        return xan_t21a_chk_no_len_param(tail(stk), tp_set)

# Builds a lowercase string set from a list of parameter symbols.
# local
def xan_t21a_sym_set(xs, acc):
    if (xs is None):
        return acc
    else:
        return xan_t21a_sym_set(tail(xs), map_put(acc, string_downcase(str(head(xs))), True))

# Parses either a raw `(newtype hdr base [field])` or carrier `(struct hdr (field (__xa_ntbase base)))`
# into `(cons t (vec name tparams hdr base field))`, or `(cons nil err)`.
# local
def xan_t21a_parse_decl(f) -> XanRespair:
    is_car = xan_t21a_carrier_p(f)
    ln = xan_proper_list_len(f)
    if ((not al_truthy(is_car)) and (not (al_num_eq(ln, 3) or al_num_eq(ln, 4)))):
        return cons(None, "newtype: expected (newtype Name BaseType [field-name])")
    else:
        hdr = nth(1, f)
        cfld = (nth(2, f) if al_truthy(is_car) else None)
        base = (
            (
                lambda inner:
                    (
                        inner
                        if al_num_eq(xan_proper_list_len(cfld), 2)
                        else (
                            lambda rr:
                                cons(
                                    inner,
                                    cons(
                                        sym("nt-b"),
                                        (
                                            tail(rr)
                                            if al_truthy(head(rr))
                                            else xan_t12_subst_pred_list(tail(tail(cfld)), head(cfld), sym("nt-b"), None)
                                        )
                                    )
                                )
                        )(xan_t12_refine_facts([head(cfld), tail(tail(cfld))], sym("nt-b"), ("newtype " + str(hdr)), None))
                    )
            )(head(tail(head(tail(cfld)))))
            if al_truthy(is_car)
            else nth(2, f)
        )
        fld = (head(cfld) if al_truthy(is_car) else (nth(3, f) if al_num_eq(ln, 4) else sym("val")))
        return xan_let_ok(
            hp(xan_t21a_chk_hdr(hdr))(
                _b(xan_t21a_chk_base(base)),
                _f(xan_t21a_chk_field(fld)),
                _l(xan_t21a_chk_no_len_param([base], xan_t21a_sym_set(tail(hp), {})))
            ),
            cons(True, [head(hp), tail(hp), hdr, base, fld])
        )

# Extracts the unrefined base type head from `base` (stripping `(Base binder pred ...)` if refined).
# local
def xan_t21a_unrefine(base):
    if al_truthy(xan_t12_refine_shape_p(base, None)):
        return head(base)
    else:
        return base

# True when `base` is an affine `!` container type (`!vec`, `(!vec T)`, `!map`, `!strbuf`, packed `!*-vec`).
# local
def xan_t21a_direct_affine_p(base) -> bool:
    u = xan_t21a_unrefine(base)
    if (symbolp(u) and (not (u is None))):
        s = string_downcase(str(u))
        return (al_bool((al_len(s) > 1)) and al_bool(al_num_eq(al_at(s, 0), 33)))
    elif (pairp(u) and symbolp(head(u)) and (not (head(u) is None))):
        s = string_downcase(str(head(u)))
        return (al_bool((al_len(s) > 1)) and al_bool(al_num_eq(al_at(s, 0), 33)))
    else:
        return None

# Follows a chain of local newtype declarations to find the underlying base type, failing on any cycle.
# local
def xan_t21a_resolve_base(nm: str, ntmap: dict[str, Any], vis: list[str]) -> XanRespair:
    if al_truthy(member(nm, vis)):
        return cons(None, ("newtype: cyclic newtype definition " + string_join(reverse(cons(nm, vis)), " -> ")))
    else:
        d = ntmap.get(nm)
        base = xan_t21a_unrefine(al_at(d, 3))
        bhead = (string_downcase(str(base)) if (symbolp(base) and (not (base is None))) else (string_downcase(str(head(base))) if (pairp(base) and symbolp(head(base)) and (not (head(base) is None))) else ""))
        if ((al_len(bhead) > 0) and (bhead in ntmap)):
            return xan_t21a_resolve_base(bhead, ntmap, cons(nm, vis))
        else:
            return cons(True, base)

# Validates that no declared newtype in `names` forms a cycle and builds `nm -> resolved-base`.
# local
def xan_t21a_check_cycles(names, ntmap, acc) -> XanRespair:
    if (names is None):
        return cons(True, acc)
    else:
        return xan_let_ok(
            (rb(xan_t21a_resolve_base(head(names), ntmap, None)))(),
            xan_t21a_check_cycles(tail(names), ntmap, map_put(acc, head(names), rb))
        )

# Builds the representation-test expression for `<n>-p` over parameter `vsym` from the erased base type `rb`.
# Returns `(cons t expr)` or fails closed with `(cons nil err)` for unmodelled bases (never falling back to `t`
# except when `rb` is literally `any`/`val` or a type parameter in `tp-set`).
# local
def xan_t21a_pred_expr(rb, vsym, tp_set, sdmap, amap, depth: int) -> XanRespair:
    if (depth <= 0):
        return cons(None, ("Unmodelled newtype predicate: base type alias chain too deep for " + str(rb)))
    elif al_truthy(xan_t12_symlit_p(rb)):
        return cons(True, [sym("and"), [sym("symbolp"), vsym], [sym("eq"), vsym, rb]])
    elif (symbolp(rb) and (not (rb is None))):
        s = string_downcase(str(rb))
        if ((s in tp_set) or al_equal(s, "any") or al_equal(s, "val")):
            return cons(True, True)
        elif (al_equal(s, "i64") or al_equal(s, "fixnum")):
            return cons(True, [sym("fixnump"), vsym])
        elif (al_equal(s, "int") or al_equal(s, "integer")):
            return cons(True, [sym("numberp"), vsym])
        elif (al_equal(s, "f64") or al_equal(s, "float")):
            return cons(True, [sym("f64p"), vsym])
        elif (al_equal(s, "num") or al_equal(s, "number")):
            return cons(True, [sym("or"), [sym("numberp"), vsym], [sym("f64p"), vsym]])
        elif (al_equal(s, "str") or al_equal(s, "string")):
            return cons(True, [sym("stringp"), vsym])
        elif (al_equal(s, "sym") or al_equal(s, "symbol")):
            return cons(True, [sym("symbolp"), vsym])
        elif (al_equal(s, "bool") or
            al_equal(s, "boolean") or
            al_equal(s, "null") or
            al_equal(s, "nil") or
            al_equal(s, "pvec")):
            return cons(True, True)
        elif al_equal(s, "pair"):
            return cons(True, [sym("pairp"), vsym])
        elif al_equal(s, "list"):
            return cons(True, [sym("or"), [sym("null"), vsym], [sym("pairp"), vsym]])
        elif (al_equal(s, "vec") or al_equal(s, "vector")):
            return cons(True, [sym("vecp"), vsym])
        elif al_equal(s, "map"):
            return cons(True, [sym("mapp"), vsym])
        elif (al_equal(s, "fn") or al_equal(s, "function")):
            return cons(True, [sym("functionp"), vsym])
        elif al_equal(s, "pid"):
            return cons(True, [sym("pidp"), vsym])
        elif al_equal(s, "slice"):
            return cons(True, [sym("slicep"), vsym])
        elif al_equal(s, "i64-vec"):
            return cons(True, [sym("i64-vecp"), vsym])
        elif al_equal(s, "i32-vec"):
            return cons(True, [sym("i32-vecp"), vsym])
        elif al_equal(s, "u8-vec"):
            return cons(True, [sym("u8-vecp"), vsym])
        elif al_equal(s, "f32-vec"):
            return cons(True, [sym("f32-vecp"), vsym])
        elif al_equal(s, "f64-vec"):
            return cons(True, [sym("f64-vecp"), vsym])
        elif (s in sdmap):
            return cons(True, [string_to_symbol((str(sdmap.get(s)) + "-p")), vsym])
        elif (s in amap):
            return xan_t21a_pred_expr(xan_t21a_unrefine(amap.get(s)), vsym, tp_set, sdmap, amap, al_wrap((depth - 1)))
        else:
            return cons(None, ("Unmodelled newtype predicate for base type " + str(rb)))
    elif (pairp(rb) and
        al_truthy(xan_proper_list_p(rb)) and
        symbolp(head(rb)) and
        (not (head(rb) is None))):
        h = string_downcase(str(head(rb)))
        n = xan_proper_list_len(rb)
        if (al_equal(h, "?") or
            al_equal(h, "or") or
            al_equal(h, "record") or
            al_equal(h, "tuple") or
            al_equal(h, "pvec")):
            return cons(True, True)
        elif (al_equal(h, "vec") or al_equal(h, "vector")):
            if al_num_eq(n, 3):
                return cons(True, True)
            else:
                return cons(True, [sym("vecp"), vsym])
        elif al_equal(h, "list"):
            return cons(True, [sym("or"), [sym("null"), vsym], [sym("pairp"), vsym]])
        elif al_equal(h, "pair"):
            return cons(True, [sym("pairp"), vsym])
        elif al_equal(h, "map"):
            return cons(True, [sym("mapp"), vsym])
        elif (al_equal(h, "fn") or al_equal(h, "function")):
            return cons(True, [sym("functionp"), vsym])
        elif al_equal(h, "pid"):
            return cons(True, [sym("pidp"), vsym])
        elif (al_equal(h, "i64-vec") or
            al_equal(h, "i32-vec") or
            al_equal(h, "u8-vec") or
            al_equal(h, "f32-vec") or
            al_equal(h, "f64-vec")):
            if al_num_eq(n, 2):
                return cons(True, True)
            else:
                return cons(True, [string_to_symbol((h + "p")), vsym])
        elif (h in sdmap):
            return cons(True, [string_to_symbol((str(sdmap.get(h)) + "-p")), vsym])
        elif (h in amap):
            return xan_t21a_pred_expr(xan_t21a_unrefine(amap.get(h)), vsym, tp_set, sdmap, amap, al_wrap((depth - 1)))
        else:
            return cons(None, ("Unmodelled newtype predicate for base type " + str(rb)))
    else:
        return cons(None, ("Unmodelled newtype predicate for base type " + str(rb)))

# Recognizes a declared struct predicate `<S>-p` or ADT predicate `<D>-p`, returning `(cons 'struct S)` / `(cons 'data D)` or nil.
def xan_t21a_nom_pred_target(hd, smap, dmap):
    if (not (symbolp(hd) and (not (hd is None)))):
        return None
    else:
        s = string_downcase(str(hd))
        n = al_len(s)
        if ((n > 2) and al_equal(al_sub(s, al_wrap((n - 2)), n), "-p")):
            base = string_to_symbol(al_sub(s, 0, al_wrap((n - 2))))
            if ((not (smap is None)) and (base in smap)):
                return cons(sym("struct"), base)
            elif ((not (dmap is None)) and (base in dmap)):
                return cons(sym("data"), base)
            else:
                return None
        else:
            return None

# Classifies whether one atomic kind `m` matches nominal predicate target `(cons kind-tag name)`: `'yes`, `'no`, or `'maybe`.
# local
def xan_t21a_nom_kind_match(target, m):
    tk = head(target)
    tn = tail(target)
    if (al_eq(m, sym("any")) or (pairp(m) and al_eq(head(m), sym("tparam")))):
        return sym("maybe")
    elif (pairp(m) and al_eq(head(m), tk) and al_eq(head(tail(m)), tn)):
        return sym("yes")
    elif (al_truthy(xan_vec_kind_p(m)) or
        al_truthy(xan_tuple_kind_p(m)) or
        al_eq(m, sym("pvec")) or
        (pairp(m) and al_eq(head(m), sym("pvec")))):
        return sym("maybe")
    else:
        return sym("no")

# Filters atomic member kinds `ms` under nominal predicate `target` with branch `polarity` (`t` keeps `'yes`/`'maybe`, `nil` keeps `'no`/`'maybe`).
# local
def xan_t21a_filter_nom_members(target, polarity, ms, acc):
    if (ms is None):
        return reverse(acc)
    else:
        m = head(ms)
        r = xan_t21a_nom_kind_match(target, m)
        keep = (
            al_bool((not al_eq(r, sym("no"))))
            if al_truthy(polarity)
            else al_bool((not al_eq(r, sym("yes"))))
        )
        return xan_t21a_filter_nom_members(target, polarity, tail(ms), (cons(m, acc) if al_truthy(keep) else acc))

# Evaluates a 1-arg nominal predicate `(<S>-p x)` / `(<D>-p x)` on one evaluated argument branch `(vec vid k st)`.
# local
def xan_t21a_eval_nom_one(target, hd, br, acc):
    vid = al_at(br, 0)
    k = al_at(br, 1)
    st = al_at(br, 2)
    root_vid = xan_vc_narrow_root_vid(vid, al_at(st, 1))
    ar = xan_st_app(st, ("pred:" + str(hd)), cons(sym("pred"), hd), [root_vid], sym("bool"))
    pid = head(ar)
    s1 = tail(ar)
    t_base = xan_st_add_tne(
        xan_st_assert_val_tag_eq(xan_st_add_tne(s1, pid, xan_st_false_id()), root_vid, 16),
        root_vid,
        xan_st_false_id()
    )
    f_base = xan_st_add_teq(s1, pid, xan_st_false_id())
    if al_truthy(xan_utd_p(k)):
        return cons([xan_st_false_id(), sym("bool"), f_base], cons([xan_st_true_id(), sym("bool"), t_base], acc))
    else:
        ms = xan_kind_atomic_members(k)
        pos_ms = xan_t21a_filter_nom_members(target, True, ms, None)
        neg_ms = xan_t21a_filter_nom_members(target, None, ms, None)
        neg_k = (None if (neg_ms is None) else xan_make_union_kind(neg_ms))
        ntag = (None if (neg_k is None) else xan_kind_disjoint_tag(neg_k))
        f_st0 = (
            f_base
            if ((neg_k is None) or (ntag is None))
            else xan_st_assert_val_tag_eq(f_base, root_vid, ntag)
        )
        f_st = (xan_st_add_teq(f_st0, root_vid, xan_st_false_id()) if al_eq(neg_k, sym("null")) else f_st0)
        a1 = (acc if (pos_ms is None) else cons([xan_st_true_id(), sym("bool"), t_base], acc))
        if (neg_ms is None):
            return a1
        else:
            return cons([xan_st_false_id(), sym("bool"), f_st], a1)

# Evaluates a 1-arg nominal struct/ADT predicate call across all argument evaluation branches.
# local
def xan_t21a_eval_nom_loop(target, hd, brs, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        return xan_t21a_eval_nom_loop(target, hd, tail(brs), xan_t21a_eval_nom_one(target, hd, head(brs), acc))

# Symbolic evaluator entry for `<Struct>-p` and `<Data>-p` calls reached from `xan-vc-eval-app-b`.
def xan_t21a_eval_nom_pred(target, hd, args, env, st, genv) -> XanRespair:
    return xan_let_ok(
        (brs(xan_vc_eval(head(args), env, st, genv, None)))(),
        xan_t21a_eval_nom_loop(target, hd, brs, None)
    )

# True when symbol `s` (case-insensitively) occurs anywhere in type expression `ty`.
# local
def xan_t21a_mentions_sym_p(stk, target: str) -> bool:
    if (stk is None):
        return None
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        al_equal(string_downcase(str(head(stk))), target)):
        return True
    elif pairp(head(stk)):
        return xan_t21a_mentions_sym_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), target)
    else:
        return xan_t21a_mentions_sym_p(tail(stk), target)

# Filters `tparams` to those actually mentioned in `base` (dropping phantom parameters for helper headers).
# local
def xan_t21a_used_tparams(tps, base, acc):
    if (tps is None):
        return reverse(acc)
    else:
        return xan_t21a_used_tparams(tail(tps), base, (
            cons(head(tps), acc)
            if al_truthy(xan_t21a_mentions_sym_p([base], string_downcase(str(head(tps)))))
            else acc
        ))

# Allocates a clean non-`__xa_` parameter name avoiding any symbol in `avoid`.
# local
def xan_t21a_fresh_sym(pfx: str, k: int, avoid):
    cand = (pfx if al_num_eq(k, 0) else (pfx + str(k)))
    if (cand in avoid):
        return xan_t21a_fresh_sym(pfx, al_wrap((k + 1)), avoid)
    else:
        return string_to_symbol(cand)

# Wraps each substituted refinement predicate in `(requires p)`.
# local
def xan_t21a_req_clauses(preds, acc):
    if (preds is None):
        return reverse(acc)
    else:
        return xan_t21a_req_clauses(tail(preds), cons([sym("requires"), head(preds)], acc))

# Builds a `def` header: bare `fn-sym` when `tps` is empty, or `(fn-sym ,@tps)` when generic.
# local
def xan_t21a_def_hdr(fn_sym, tps):
    if (tps is None):
        return fn_sym
    else:
        return cons(fn_sym, tps)

# Synthesizes `(type ...)`, `make-<n>`, `<n>-<field>`, `<n>-with-<field>`, and (unless affine) `<n>-p`
# for one validated newtype declaration `d = (vec name tparams hdr base field)` with resolved base `rb`.
# local
def xan_t21a_synth_one(d, rb, sdmap, amap) -> XanRespair:
    name = al_at(d, 0)
    tparams = al_at(d, 1)
    hdr = al_at(d, 2)
    base = al_at(d, 3)
    fld = al_at(d, 4)
    nlow = string_downcase(str(name))
    flow = string_downcase(str(fld))
    is_ref = xan_t12_refine_shape_p(base, None)
    base_unr = (head(base) if al_truthy(is_ref) else base)
    ref_b = (head(tail(base)) if al_truthy(is_ref) else None)
    ref_ps = (tail(tail(base)) if al_truthy(is_ref) else None)
    used_tps = xan_t21a_used_tparams(tparams, base_unr, None)
    all_used = al_bool(al_num_eq(xan_proper_list_len(used_tps), xan_proper_list_len(tparams)))
    nt_ty = (name if (tparams is None) else (hdr if al_truthy(all_used) else base_unr))
    avoid0 = xan_t21a_sym_set(tparams, map_put(map_put({}, nlow, True), flow, True))
    self_s = xan_t21a_fresh_sym("nt-self", 0, avoid0)
    new_s = xan_t21a_fresh_sym("nt-new", 0, map_put(avoid0, str(self_s), True))
    val_s = xan_t21a_fresh_sym("nt-v", 0, avoid0)
    tp_set = xan_t21a_sym_set(tparams, {})
    is_bool_b = xan_t21a_bool_base_p(rb)
    mk_body = ([sym("__xan_nt_bool_id"), fld] if al_truthy(is_bool_b) else fld)
    acc_body = ([sym("__xan_nt_bool_id"), self_s] if al_truthy(is_bool_b) else self_s)
    with_body = ([sym("__xan_nt_bool_id"), new_s] if al_truthy(is_bool_b) else new_s)
    type_form = [sym("type"), hdr, base]
    is_aff = xan_t21a_direct_affine_p(rb)
    p_tvar = xan_t21a_fresh_sym("nt-t", 0, map_put(avoid0, str(val_s), True))
    return xan_let_ok(
        (mk_ps(
            (
                xan_t12_refine_facts([ref_b, ref_ps], fld, ("newtype " + nlow), None)
                if al_truthy(is_ref)
                else cons(True, None)
            )
        ))(
            wi_ps(
                (
                    xan_t12_refine_facts([ref_b, ref_ps], new_s, ("newtype " + nlow), None)
                    if al_truthy(is_ref)
                    else cons(True, None)
                )
            )
        ),
        (
            lambda mk_reqs:
                (
                    lambda wi_reqs:
                        (
                            lambda mk_form:
                                (
                                    lambda acc_form:
                                        (
                                            lambda with_form:
                                                (
                                                    cons(True, [type_form, mk_form, acc_form, with_form])
                                                    if al_truthy(is_aff)
                                                    else xan_let_ok(
                                                        (pexpr(xan_t21a_pred_expr(rb, val_s, tp_set, sdmap, amap, 32)))(),
                                                        (
                                                            lambda pred_form:
                                                                cons(True, [type_form, mk_form, acc_form, with_form, pred_form])
                                                        )([
                                                                sym("def"),
                                                                [string_to_symbol((nlow + "-p")), p_tvar],
                                                                [[val_s, p_tvar]],
                                                                sym("->"),
                                                                sym("bool"),
                                                                pexpr
                                                            ])
                                                    )
                                                )
                                        )(cons(
                                                sym("def"),
                                                cons(
                                                    xan_t21a_def_hdr(string_to_symbol((nlow + "-with-" + flow)), used_tps),
                                                    cons(
                                                        [[self_s, nt_ty], [new_s, base_unr]],
                                                        cons(sym("->"), cons(nt_ty, xan_append_fast(wi_reqs, [with_body])))
                                                    )
                                                )
                                            ))
                                )([
                                        sym("def"),
                                        xan_t21a_def_hdr(string_to_symbol((nlow + "-" + flow)), used_tps),
                                        [[self_s, nt_ty]],
                                        sym("->"),
                                        base_unr,
                                        acc_body
                                    ])
                        )(cons(
                                sym("def"),
                                cons(
                                    xan_t21a_def_hdr(string_to_symbol(("make-" + nlow)), used_tps),
                                    cons([[fld, base_unr]], cons(sym("->"), cons(nt_ty, xan_append_fast(mk_reqs, [mk_body]))))
                                )
                            ))
                )((xan_t21a_req_clauses(wi_ps, None) if al_truthy(is_ref) else None))
        )((xan_t21a_req_clauses(mk_ps, None) if al_truthy(is_ref) else None))
    )

# Strips leading `&` or `!` from a symbol naming a declared newtype in `ntmap` (or application `(&N ...)` / `(!N ...)`).
# local
def xan_t21a_erase_nt_type(ty, ntmap):
    if (symbolp(ty) and (not (ty is None))):
        s = string_downcase(str(ty))
        if ((al_len(s) > 1) and
            (al_num_eq(al_at(s, 0), 38) or al_num_eq(al_at(s, 0), 33)) and
            (al_sub(s, 1, al_len(s)) in ntmap)):
            return string_to_symbol(al_sub(str(ty), 1, al_len(str(ty))))
        else:
            return ty
    elif (pairp(ty) and al_truthy(xan_proper_list_p(ty))):
        hd = head(ty)
        if (symbolp(hd) and (not (hd is None))):
            s = string_downcase(str(hd))
            if ((al_len(s) > 1) and
                (al_num_eq(al_at(s, 0), 38) or al_num_eq(al_at(s, 0), 33)) and
                (al_sub(s, 1, al_len(s)) in ntmap)):
                return cons(
                    string_to_symbol(al_sub(str(hd), 1, al_len(str(hd)))),
                    xan_t21a_erase_nt_types(tail(ty), ntmap, None)
                )
            else:
                return cons(hd, xan_t21a_erase_nt_types(tail(ty), ntmap, None))
        else:
            return ty
    else:
        return ty

# Maps `xan-t21a-erase-nt-type` over a list of type expressions.
# local
def xan_t21a_erase_nt_types(xs, ntmap, acc):
    if (not pairp(xs)):
        return reverse(acc)
    else:
        return xan_t21a_erase_nt_types(tail(xs), ntmap, cons(xan_t21a_erase_nt_type(head(xs), ntmap), acc))

# Erases `&N`/`!N` on parameter type annotations of a `def`/`def-` parameter list.
# local
def xan_t21a_erase_params(ps, ntmap, acc):
    if (not pairp(ps)):
        return xan_t18c_rev_tail(acc, ps)
    else:
        p = head(ps)
        return xan_t21a_erase_params(tail(ps), ntmap, cons(
            (
                cons(head(p), cons(xan_t21a_erase_nt_type(head(tail(p)), ntmap), tail(tail(p))))
                if (pairp(p) and pairp(tail(p)))
                else p
            ),
            acc
        ))

# Erases `&N`/`!N` in a `def`/`def-` return type annotation (if `-> RetType` is present).
# local
def xan_t21a_erase_ret(rest, ntmap):
    if (pairp(rest) and
        symbolp(head(rest)) and
        al_equal(string_downcase(str(head(rest))), "->") and
        pairp(tail(rest))):
        return cons(head(rest), cons(xan_t21a_erase_nt_type(head(tail(rest)), ntmap), tail(tail(rest))))
    else:
        return rest

# Applies `&N`/`!N` erasure to a single non-newtype form when declared newtypes exist in scope.
# local
def xan_t21a_erase_form(f, ntmap):
    if al_num_eq(al_len(ntmap), 0):
        return f
    elif (not (pairp(f) and
        al_truthy(xan_proper_list_p(f)) and
        symbolp(head(f)) and
        (not (head(f) is None)) and
        pairp(tail(f)))):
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
                cons(
                    head(tail(f)),
                    cons(xan_t21a_erase_params(nth(2, f), ntmap, None), xan_t21a_erase_ret(tail(tail(tail(f))), ntmap))
                )
            )
        else:
            return f

# Collects declared `struct`/`defstruct`/`data` names into `sdmap` (`low -> sym`) and 0-arity `type` aliases into `amap` (`low -> target`) for one scope.
# local
def xan_t21a_collect_type_env(forms, aliases, sdmap, amap):
    if (not pairp(forms)):
        return cons(sdmap, amap)
    else:
        f = head(forms)
        if (al_truthy(xan_t21a_raw_head_p(f, aliases)) or al_truthy(xan_t21a_carrier_p(f))):
            return xan_t21a_collect_type_env(tail(forms), aliases, sdmap, amap)
        elif (pairp(f) and al_truthy(xan_proper_list_p(f)) and symbolp(head(f)) and pairp(tail(f))):
            h = string_downcase(str(head(f)))
            hdr = head(tail(f))
            if (al_equal(h, "struct") or al_equal(h, "defstruct") or al_equal(h, "data")):
                nm = (head(hdr) if pairp(hdr) else hdr)
                return xan_t21a_collect_type_env(tail(forms), aliases, (
                    map_put(sdmap, string_downcase(str(nm)), nm)
                    if (symbolp(nm) and (not (nm is None)))
                    else sdmap
                ), amap)
            elif (al_equal(h, "type") and
                al_num_eq(xan_proper_list_len(f), 3) and
                symbolp(hdr) and
                (not (hdr is None))):
                return xan_t21a_collect_type_env(tail(forms), aliases, sdmap, map_put(amap, string_downcase(str(hdr)), nth(2, f)))
            else:
                return xan_t21a_collect_type_env(tail(forms), aliases, sdmap, amap)
        else:
            return xan_t21a_collect_type_env(tail(forms), aliases, sdmap, amap)

# First pass over one scope (top-level or module body): parses and validates every newtype/carrier, returning
# `(cons t (vec ntmap order parsed-by-pos))` where `ntmap` maps lowercase name -> parsed decl vec.
# local
def xan_t21a_collect_scope(forms, aliases, ntmap, order) -> XanRespair:
    if (not pairp(forms)):
        return cons(True, [ntmap, reverse(order)])
    else:
        f = head(forms)
        if (al_truthy(xan_t21a_raw_head_p(f, aliases)) or al_truthy(xan_t21a_carrier_p(f))):
            return xan_let_ok(
                d(xan_t21a_parse_decl(f))(),
                (
                    lambda nlow:
                        xan_t21a_collect_scope(tail(forms), aliases, map_put(ntmap, nlow, d), cons(nlow, order))
                )(string_downcase(str(al_at(d, 0))))
            )
        else:
            return xan_t21a_collect_scope(tail(forms), aliases, ntmap, order)

# Second pass over one scope: replaces each newtype/carrier with its synthesized `(type ...)` + helper forms,
# erases `&N`/`!N` on sibling defs, and recursively desugars `(module ...)` bodies.
# local
def xan_t21a_rewrite_scope(forms, aliases, ntmap, rbmap, sdmap, amap, acc) -> XanRespair:
    if (not pairp(forms)):
        return cons(True, reverse(acc))
    else:
        f = head(forms)
        if (al_truthy(xan_t21a_raw_head_p(f, aliases)) or al_truthy(xan_t21a_carrier_p(f))):
            return xan_let_ok(
                d(xan_t21a_parse_decl(f))(),
                (
                    lambda nlow:
                        (
                            lambda rb:
                                xan_let_ok(
                                    (emitted(xan_t21a_synth_one(d, rb, sdmap, amap)))(),
                                    xan_t21a_rewrite_scope(tail(forms), aliases, ntmap, rbmap, sdmap, amap, xan_rev_append(emitted, acc))
                                )
                        )(rbmap.get(nlow))
                )(string_downcase(str(al_at(d, 0))))
            )
        elif (pairp(f) and
            al_truthy(xan_proper_list_p(f)) and
            al_eq(head(f), sym("module")) and
            pairp(tail(f))):
            return xan_let_ok(
                (mb2(xan_t21a_desugar_scope(tail(tail(f)), xan_t21a_macro_aliases(tail(tail(f)), aliases))))(),
                xan_t21a_rewrite_scope(tail(forms), aliases, ntmap, rbmap, sdmap, amap, cons(cons(sym("module"), cons(head(tail(f)), mb2)), acc))
            )
        elif (pairp(f) and
            al_truthy(xan_proper_list_p(f)) and
            symbolp(head(f)) and
            al_equal(string_downcase(str(head(f))), "__xa_newtype_meta")):
            return xan_t21a_rewrite_scope(tail(forms), aliases, ntmap, rbmap, sdmap, amap, acc)
        else:
            return xan_t21a_rewrite_scope(tail(forms), aliases, ntmap, rbmap, sdmap, amap, cons(xan_t21a_erase_form(f, ntmap), acc))

# Desugars all newtype declarations and carriers in one scope (top-level or module body).
# local
def xan_t21a_desugar_scope(forms, aliases) -> XanRespair:
    tenv = xan_t21a_collect_type_env(forms, aliases, {}, {})
    return xan_let_ok(
        (col(xan_t21a_collect_scope(forms, aliases, {}, None)))(rbmap(xan_t21a_check_cycles(al_at(col, 1), al_at(col, 0), {}))),
        xan_t21a_rewrite_scope(forms, aliases, al_at(col, 0), rbmap, head(tenv), tail(tenv), None)
    )

# True when a resolved newtype base is `bool` or `(? bool)`, whose erased helpers perform no runtime validation.
# local
def xan_t21a_bool_base_p(rb) -> bool:
    if (symbolp(rb) and (not (rb is None))):
        s = string_downcase(str(rb))
        return (al_equal(s, "bool") or al_equal(s, "boolean"))
    elif (pairp(rb) and
        al_truthy(xan_proper_list_p(rb)) and
        al_num_eq(xan_proper_list_len(rb), 2) and
        symbolp(head(rb)) and
        al_equal(string_downcase(str(head(rb))), "?") and
        symbolp(head(tail(rb))) and
        (not (head(tail(rb)) is None))):
        s = string_downcase(str(head(tail(rb))))
        return (al_equal(s, "bool") or al_equal(s, "boolean"))
    else:
        return None

# True if any form in `stk` mentions the internal `__xan_nt_bool_id` marker (forbidden in user source).
# local
def xan_t21a_uses_bool_id_p(stk) -> bool:
    if (stk is None):
        return None
    elif al_eq(head(stk), sym("__xan_nt_bool_id")):
        return True
    elif pairp(head(stk)):
        return xan_t21a_uses_bool_id_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    else:
        return xan_t21a_uses_bool_id_p(tail(stk))

# Top-level Wave-T21 Pillar A desugar pass for alien-verify: fast-paths when no newtype or carrier is present.
def xan_t21a_desugar(forms) -> XanRespair:
    if al_truthy(xan_t21a_uses_bool_id_p(forms)):
        return cons(None, "Reserved internal form __xan_nt_bool_id is not allowed in user code")
    else:
        aliases = xan_t21a_macro_aliases(forms, {})
        if (not al_truthy(xan_t21a_present_p(forms, aliases))):
            return cons(True, forms)
        else:
            return xan_t21a_desugar_scope(forms, aliases)

# Lowercase names (module-qualified `mod/name` inside a module body) of the non-generic newtypes over a scalar the
# trait desugar models exactly (`i64`, `int`, `bool`, `str`, refined or not). Wave-T9C admits these as impl types:
# each keeps its own nominal receiver key, while every value stays the erased base in the verification conditions.
def xan_t21a_nominal_scalars(forms) -> dict[str, bool]:
    return xan_t21a_nominal_loop(forms, xan_t21a_macro_aliases(forms, {}), "", {})

# Scope walk of `xan-t21a-nominal-scalars`: `pfx` is `""` at top level and `"mod/"` inside a module body.
# local
def xan_t21a_nominal_loop(forms, aliases, pfx: str, acc) -> dict[str, bool]:
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        return xan_t21a_nominal_loop(tail(forms), aliases, pfx, ((
            lambda r:
                (
                    map_put(acc, (pfx + string_downcase(str(al_at(tail(r), 0)))), True)
                    if (al_truthy(head(r)) and
                        (al_at(tail(r), 1) is None) and
                        al_truthy(xan_t21a_scalar_base_p(xan_t21a_unrefine(al_at(tail(r), 3)))))
                    else acc
                )
        )(xan_t21a_parse_decl(f)) if (al_truthy(xan_t21a_raw_head_p(f, aliases)) or al_truthy(xan_t21a_carrier_p(f))) else (xan_t21a_nominal_loop(tail(tail(f)), xan_t21a_macro_aliases(tail(tail(f)), aliases), (string_downcase(str(head(tail(f)))) + "/"), acc) if (pairp(f) and
            al_truthy(xan_proper_list_p(f)) and
            al_eq(head(f), sym("module")) and
            pairp(tail(f)) and
            symbolp(head(tail(f))) and
            (not (head(tail(f)) is None))) else acc)))

# True for an unrefined base the trait desugar models exactly as a scalar.
# local
def xan_t21a_scalar_base_p(b) -> bool:
    return (
        (
            (
                lambda s:
                    (
                        al_equal(s, "i64") or
                        (
                            al_equal(s, "int") or
                            (
                                al_equal(s, "fixnum") or
                                (
                                    al_equal(s, "bool") or
                                    (al_equal(s, "boolean") or (al_equal(s, "str") or al_equal(s, "string")))
                                )
                            )
                        )
                    )
            )(string_downcase(str(b)))
            if (not (b is None))
            else None
        )
        if symbolp(b)
        else None
    )

