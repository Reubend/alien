# [Alien pure view (python) | 143 fns, 0 structs | 0 effectful]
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

# Report a representational gap instead of printing a call or pattern that cannot work.
def xar_t18_unsupported(construct: str, lang: str) -> Any:
    raise RuntimeError(("render: " + construct + " is not supported in " + lang))

# Recognize the new binding special forms in syntax and thread-step validation.
def xar_t18_binding_p(h) -> bool:
    return (
        al_eq(h, sym("if-some")) or
        (al_eq(h, sym("when-some")) or (al_eq(h, sym("if-match")) or al_eq(h, sym("when-match"))))
    )

# Distinguish new pattern heads from ordinary calls and literals.
# local
def xar_t18_head_p(p) -> bool:
    return (pairp(p) and (al_eq(head(p), sym("record")) or al_eq(head(p), sym(":"))))

# Detect a new pattern even under an existing pattern constructor, excluding quoted data.
# local
def xar_t18_pattern_p(p) -> bool:
    return (
        (
            al_or(xar_t18_head_p(p), lambda: xar_t18_pattern_list_p(tail(p)))
            if (not al_eq(head(p), sym("quote")))
            else None
        )
        if pairp(p)
        else None
    )

# Scan the children of a legacy compound pattern, never scanning quoted literals.
# local
def xar_t18_pattern_list_p(ps) -> bool:
    return (
        al_or(xar_t18_pattern_p(head(ps)), lambda: xar_t18_pattern_list_p(tail(ps)))
        if pairp(ps)
        else None
    )

# Select the new lowering only for matches that use the new syntax.
# local
def xar_t18_clauses_p(cs) -> bool:
    return (
        al_or(
            (xar_t18_pattern_p(caar(cs)) if pairp(head(cs)) else None),
            lambda: xar_t18_clauses_p(tail(cs))
        )
        if pairp(cs)
        else None
    )

# Check pattern heads, not arbitrary expression subtrees inside a clause.
# local
def xar_t18_top_p(cs) -> bool:
    return (
        al_or((xar_t18_head_p(caar(cs)) if pairp(head(cs)) else None), lambda: xar_t18_top_p(tail(cs)))
        if pairp(cs)
        else None
    )

# Index variant owners as well as nominal members so typed matches can mix declarations.
# local
def xar_t18_variants(vs, owner, index: dict[Any, Any], acc) -> dict[Any, Any]:
    if (not pairp(vs)):
        return map_put(index, ("data:" + str(owner)), reverse(acc))
    else:
        name = (caar(vs) if pairp(head(vs)) else head(vs))
        return xar_t18_variants(tail(vs), owner, map_put(index, ("variant:" + str(name)), owner), cons(name, acc))

# Drop prior declaration keys for a type name when an inner module or generic header shadows it.
# local
def xar_t18_clear_type_keys(acc: dict[Any, Any], name: str) -> dict[Any, Any]:
    ns = str(name)
    return map_del(map_del(map_del(map_del(acc, name), ("newtype:" + ns)), ("struct:" + ns)), ("data:" + ns))

# Keep raw aliases, newtypes, and nominal declarations available before target erasure; parameterized `data`
# and `struct` headers index under their constructor name, while parameterized `type` and `newtype` clear keys.
# local
def xar_t18_aliases(forms, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        h = (head(f) if pairp(f) else None)
        raw = (head(tail(f)) if (pairp(f) and pairp(tail(f))) else None)
        name = (
            head(raw)
            if (pairp(raw) and
                (not al_eq(h, sym("type"))) and
                (not al_eq(h, sym("newtype"))) and
                symbolp(head(raw)))
            else raw
        )
        return xar_t18_aliases(tail(forms), (map_put(xar_t18_clear_type_keys(acc, name), name, nth(2, f)) if (al_eq(h, sym("type")) and symbolp(name) and pairp(tail(tail(f)))) else (xar_t18_clear_type_keys(acc, head(raw)) if (al_eq(h, sym("type")) and pairp(raw) and symbolp(head(raw))) else (map_put(xar_t18_clear_type_keys(acc, name), ("newtype:" + str(name)), nth(2, f)) if (al_eq(h, sym("newtype")) and symbolp(name) and pairp(tail(tail(f)))) else (xar_t18_clear_type_keys(acc, head(raw)) if (al_eq(h, sym("newtype")) and pairp(raw) and symbolp(head(raw))) else (xar_t18_variants(tail(tail(f)), name, xar_t18_clear_type_keys(acc, name), None) if ((al_eq(h, sym("data")) or al_eq(h, sym("deftype"))) and symbolp(name)) else (map_put(xar_t18_clear_type_keys(acc, name), ("struct:" + str(name)), True) if ((al_eq(h, sym("struct")) or al_eq(h, sym("defstruct"))) and symbolp(name)) else acc)))))))

# Detect typed fallthrough even when there is no new explicit pattern head.
# local
def xar_t18_mixed_p(cs, index: dict[Any, Any], owner, has_nil) -> bool:
    if (not pairp(cs)):
        return (has_nil if al_truthy(owner) else None)
    else:
        pat = (caar(cs) if pairp(head(cs)) else sym("_"))
        name = (head(pat) if pairp(pat) else pat)
        hit = (index.get(("variant:" + str(name))) if symbolp(name) else None)
        return al_or(
            ((al_bool((not al_eq(owner, hit))) if al_truthy(hit) else None) if al_truthy(owner) else None),
            lambda: xar_t18_mixed_p(tail(cs), index, (owner if al_truthy(owner) else hit), (has_nil if al_truthy(has_nil) else al_bool((pat is None))))
        )

# Decide the fallthrough independently of whether nested syntax needs a new emitter.
# local
def xar_t18_typed_p(cs, index: dict[Any, Any]) -> bool:
    return al_or(xar_t18_top_p(cs), lambda: xar_t18_mixed_p(cs, index, None, None))

# Trigger lowering for new nested patterns and mixed ADT dispatch.
# local
def xar_t18_match_p(e, index: dict[Any, Any]) -> bool:
    return (
        al_or(
            xar_t18_clauses_p(tail(tail(e))),
            lambda: xar_t18_mixed_p(tail(tail(e)), index, None, None)
        )
        if al_eq(head(e), sym("match"))
        else None
    )

# Reserve source spellings when allocating generated bindings.
# local
def xar_t18_fresh(used: dict[Any, Any]) -> str:
    return string_to_symbol(xar_t15_sk_fresh_num("__xar_t18_tmp", al_len(used), used))

# Assemble an Alien conditional, eliding only compile-time-constant tests.
# local
def xar_t18_if(test, yes, no):
    if al_eq(test, True):
        return yes
    elif (test is None):
        return no
    else:
        return [sym("if"), test, yes, no]

# Preserve lexical scope with the existing let emitters, without empty host blocks.
# local
def xar_t18_let(bs, body):
    if (bs is None):
        return body
    else:
        return [sym("let"), bs, body]

# Preserve multi-expression bodies and their final value.
# local
def xar_t18_body(xs):
    if (xs is None):
        return None
    elif (tail(xs) is None):
        return head(xs)
    else:
        return cons(sym("progn"), xs)

# Seal internal forms with a raw map, which the source reader never inserts as an AST argument.
# local
def xar_t18_seal(head_2, operands):
    return cons(head_2, xar_append_fast(operands, [{}]))

# Keep marker operands in the same positions as the target dispatcher expects.
# local
def xar_t18_op(head_2, *operands):
    return xar_t18_seal(head_2, operands)

# A source spelling alone is never sufficient to identify an internal renderer operation.
# local
def xar_t18_sealed_p(args) -> bool:
    return (
        (mapp(head(args)) if (tail(args) is None) else xar_t18_sealed_p(tail(args)))
        if pairp(args)
        else None
    )

# Keep kind checks separate from ordinary user calls and host truthiness.
# local
def xar_t18_kind(ty, v):
    return xar_t18_op(sym("__xar_t18_kind"), ty, v)

# Build an ordered nominal union from the target-visible declared variant headers.
# local
def xar_t18_nominal_any(names, v, acc):
    if (names is None):
        if (acc is None):
            return None
        elif (tail(acc) is None):
            return head(acc)
        else:
            return cons(sym("or"), reverse(acc))
    else:
        return xar_t18_nominal_any(tail(names), v, cons(xar_t18_op(sym("__xar_t18_nominal"), head(names), v), acc))

# Drop a constant true from a structural conjunction without reordering its real tests.
# local
def xar_t18_real_tests(tests, acc):
    if (tests is None):
        return reverse(acc)
    elif al_eq(head(tests), True):
        return xar_t18_real_tests(tail(tests), acc)
    else:
        return xar_t18_real_tests(tail(tests), cons(head(tests), acc))

# Combine short-circuit structural tests without emitting unary or redundant logical operators.
# local
def xar_t18_all(tests):
    xs = xar_t18_real_tests(tests, None)
    if (xs is None):
        return True
    elif (tail(xs) is None):
        return head(xs)
    else:
        return cons(sym("and"), xs)

# Match a sequence of alternative type predicates, preserving their short-circuit order.
# local
def xar_t18_type_any(ts, v, aliases, seen, lang: str, acc):
    if (ts is None):
        if (acc is None):
            return None
        elif (tail(acc) is None):
            return head(acc)
        else:
            return cons(sym("or"), reverse(acc))
    else:
        return xar_t18_type_any(tail(ts), v, aliases, seen, lang, cons(xar_t18_type_test(head(ts), v, aliases, seen, lang), acc))

# Emit a closed-record size check using presence rather than the truth value of fields.
# local
def xar_t18_size_test(v, ps):
    return xar_t18_seal(sym("__xar_t18_exact"), cons(v, ps))

# Structural equality must not call a user definition named equal.
# local
def xar_t18_equal(a, b):
    return xar_t18_op(sym("__xar_t18_equal"), a, b)

# Validate/translate a record type's fields, only testing present optional fields.
# local
def xar_t18_record_type(fs, v, aliases, seen, lang: str, checks, counts):
    if (not pairp(fs)):
        return xar_t18_all(reverse(cons(xar_t18_size_test(v, counts), checks)))
    elif al_eq(head(fs), sym("&open")):
        return xar_t18_all(reverse(checks))
    elif (not (pairp(head(fs)) and pairp(tail(head(fs))))):
        return xar_t18_record_type(tail(fs), v, aliases, seen, lang, checks, counts)
    else:
        f = head(fs)
        key = [sym("quote"), head(f)]
        opt = (al_eq(head(tail(f)), sym(":opt")) and pairp(tail(tail(f))))
        has = xar_t18_op(sym("__xar_t18_map_has"), v, key)
        ty = (nth(2, f) if al_truthy(opt) else head(tail(f)))
        test = xar_t18_type_test(ty, xar_t18_op(sym("__xar_t18_map_get"), v, key), aliases, seen, lang)
        return xar_t18_record_type(tail(fs), v, aliases, seen, lang, cons(([sym("or"), [sym("not"), has], test] if al_truthy(opt) else [sym("and"), has, test]), checks), cons(([sym("if"), has, 1, 0] if al_truthy(opt) else 1), counts))

# True when a normalized primitive type name is provably disjoint from `str`/`string`/`slice` and `bool`/`boolean`.
# local
def xar_t18_str_disjoint_prim_p(nm: str) -> bool:
    return (
        al_equal(nm, "nil") or
        (
            al_equal(nm, "i64") or
            (
                al_equal(nm, "fixnum") or
                (
                    al_equal(nm, "int") or
                    (
                        al_equal(nm, "f64") or
                        (
                            al_equal(nm, "float") or
                            (
                                al_equal(nm, "f32") or
                                (
                                    al_equal(nm, "num") or
                                    (
                                        al_equal(nm, "number") or
                                        (
                                            al_equal(nm, "sym") or
                                            (
                                                al_equal(nm, "symbol") or
                                                (
                                                    al_equal(nm, "i64-vec") or
                                                    (
                                                        al_equal(nm, "f64-vec") or
                                                        (
                                                            al_equal(nm, "f32-vec") or
                                                            (
                                                                al_equal(nm, "i32-vec") or
                                                                (
                                                                    al_equal(nm, "u8-vec") or
                                                                    (
                                                                        al_equal(nm, "map") or
                                                                        (
                                                                            al_equal(nm, "vec") or
                                                                            (
                                                                                al_equal(nm, "vector") or
                                                                                (
                                                                                    al_equal(nm, "pvec") or
                                                                                    (
                                                                                        al_equal(nm, "list") or
                                                                                        (
                                                                                            al_equal(nm, "pair") or
                                                                                            (
                                                                                                al_equal(nm, "tuple") or
                                                                                                (al_equal(nm, "fn") or (al_equal(nm, "pid") or al_equal(nm, "future")))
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

# True when a compound type head always builds a non-string runtime representation.
# local
def xar_t18_str_disjoint_head_p(hn: str) -> bool:
    return (
        al_equal(hn, "record") or
        (
            al_equal(hn, "map") or
            (
                al_equal(hn, "vec") or
                (
                    al_equal(hn, "vector") or
                    (
                        al_equal(hn, "pvec") or
                        (
                            al_equal(hn, "list") or
                            (
                                al_equal(hn, "pair") or
                                (
                                    al_equal(hn, "tuple") or
                                    (al_equal(hn, "fn") or (al_equal(hn, "pid") or al_equal(hn, "future")))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Verify every alternative in a union type is provably disjoint from `str`.
# local
def xar_t18_str_disjoint_all_p(ts, aliases: dict[Any, Any], fuel: int) -> bool:
    if (ts is None):
        return True
    elif (not pairp(ts)):
        return None
    elif al_truthy(xar_t18_str_disjoint_p(head(ts), aliases, fuel)):
        return xar_t18_str_disjoint_all_p(tail(ts), aliases, fuel)
    else:
        return None

# Return `t` only when every runtime value in `raw-ty` provably cannot be a `str`/`string`/`slice`;
# fails closed (`nil`) on `str`, `any`, unknown type variables, fuel exhaustion, or unrecognized forms.
# local
def xar_t18_str_disjoint_p(raw_ty, aliases: dict[Any, Any], fuel: int) -> bool:
    if (fuel <= 0):
        return None
    elif (raw_ty is None):
        return True
    elif symbolp(raw_ty):
        ns = str(raw_ty)
        if (raw_ty in aliases):
            return xar_t18_str_disjoint_p(aliases.get(raw_ty), aliases, al_wrap((fuel - 1)))
        elif (("newtype:" + ns) in aliases):
            return xar_t18_str_disjoint_p(aliases.get(("newtype:" + ns)), aliases, al_wrap((fuel - 1)))
        elif ((("struct:" + ns) in aliases) or (("data:" + ns) in aliases)):
            return True
        else:
            return xar_t18_str_disjoint_prim_p(xar_t18_st_ty_name(raw_ty))
    elif pairp(raw_ty):
        hd = head(raw_ty)
        if al_eq(hd, sym("quote")):
            return (
                pairp(tail(raw_ty)) and
                (al_bool((tail(tail(raw_ty)) is None)) and al_bool((not stringp(head(tail(raw_ty))))))
            )
        elif al_eq(hd, sym("?")):
            return (
                (
                    xar_t18_str_disjoint_p(head(tail(raw_ty)), aliases, al_wrap((fuel - 1)))
                    if (tail(tail(raw_ty)) is None)
                    else None
                )
                if pairp(tail(raw_ty))
                else None
            )
        elif al_eq(hd, sym("or")):
            return (
                xar_t18_str_disjoint_all_p(tail(raw_ty), aliases, al_wrap((fuel - 1)))
                if pairp(tail(raw_ty))
                else None
            )
        elif (symbolp(hd) and ((("struct:" + str(hd)) in aliases) or (("data:" + str(hd)) in aliases))):
            return True
        elif (symbolp(hd) and al_truthy(xar_t18_str_disjoint_head_p(xar_t18_st_ty_name(hd)))):
            return True
        else:
            return None
    else:
        return None

# True when expression `v` has a known static type in `aliases` that is provably disjoint from `str`.
# local
def xar_t18_value_str_disjoint_p(v, aliases: dict[Any, Any]) -> bool:
    raw_ty = xar_t18_value_type(v, aliases)
    return (xar_t18_str_disjoint_p(raw_ty, aliases, 24) if (not (raw_ty is None)) else None)

# True when Swift or Kotlin tests `sym`/`symbol` on a value whose static type excludes `str`.
# local
def xar_t18_sk_sym_disjoint_p(ty, v, aliases: dict[Any, Any], lang: str) -> bool:
    return (
        (
            xar_t18_value_str_disjoint_p(v, aliases)
            if al_truthy(xar_str_eq2(xar_t18_st_ty_name(ty), "sym", "symbol"))
            else None
        )
        if (al_equal(lang, "swift") or al_equal(lang, "kotlin"))
        else None
    )

# Expand aliases and composite predicates before sending runtime kinds to target emitters.
# local
def xar_t18_type_test(ty, v, aliases: dict[Any, Any], seen: dict[Any, Any], lang: str):
    if al_eq(ty, sym("any")):
        return True
    elif (symbolp(ty) and (ty in aliases)):
        if (ty in seen):
            return xar_t18_unsupported("recursive record type pattern", lang)
        else:
            return xar_t18_type_test(aliases.get(ty), v, aliases, map_put(seen, ty, True), lang)
    elif (symbolp(ty) and (("data:" + str(ty)) in aliases)):
        return xar_t18_nominal_any(aliases.get(("data:" + str(ty))), v, None)
    elif (symbolp(ty) and (("struct:" + str(ty)) in aliases)):
        return xar_t18_op(sym("__xar_t18_nominal"), ty, v)
    elif (not pairp(ty)):
        if al_truthy(xar_t18_sk_sym_disjoint_p(ty, v, aliases, lang)):
            return xar_t18_op(sym("__xar_t18_sym_kind"), v)
        else:
            return xar_t18_kind(ty, v)
    elif al_eq(head(ty), sym("quote")):
        return xar_t18_equal(v, ty)
    elif (symbolp(head(ty)) and (("data:" + str(head(ty))) in aliases)):
        return xar_t18_nominal_any(aliases.get(("data:" + str(head(ty)))), v, None)
    elif (symbolp(head(ty)) and (("struct:" + str(head(ty))) in aliases)):
        return xar_t18_op(sym("__xar_t18_nominal"), head(ty), v)
    elif al_eq(head(ty), sym("?")):
        return [sym("or"), xar_t18_kind(None, v), xar_t18_type_test(head(tail(ty)), v, aliases, seen, lang)]
    elif al_eq(head(ty), sym("or")):
        return xar_t18_type_any(tail(ty), v, aliases, seen, lang, None)
    elif al_eq(head(ty), sym("record")):
        return xar_t18_record_type(tail(ty), v, aliases, seen, lang, [xar_t18_kind(sym("map"), v)], None)
    elif al_eq(head(ty), sym("tuple")):
        return xar_t18_kind(sym("vec"), v)
    elif (al_eq(head(ty), sym("map")) or
        al_eq(head(ty), sym("vec")) or
        al_eq(head(ty), sym("list")) or
        al_eq(head(ty), sym("fn")) or
        al_eq(head(ty), sym("pid")) or
        al_eq(head(ty), sym("future"))):
        return xar_t18_kind(head(ty), v)
    else:
        return xar_t18_unsupported(("type pattern " + format_sexp(ty)), lang)

# Narrow a plain binder to a host representation only after the successful predicate.
# local
def xar_t18_narrow(ty, v):
    if (al_eq(ty, sym("i64")) or
        al_eq(ty, sym("fixnum")) or
        al_eq(ty, sym("int")) or
        al_eq(ty, sym("f64")) or
        al_eq(ty, sym("str"))):
        return xar_t18_op(sym("__xar_t18_as"), ty, v)
    else:
        return v

# Narrow a typed-pattern binder, emitting the str-disjoint symbol narrow for Swift and Kotlin only on plain binders.
# local
def xar_t18_narrow_for(pat, ty, v, aliases: dict[Any, Any], lang: str):
    base = xar_t18_base_type(ty, aliases, 24)
    if (symbolp(pat) and
        (not (pat is None)) and
        (not al_eq(pat, True)) and
        (not al_eq(pat, sym("_"))) and
        al_truthy(xar_t18_sk_sym_disjoint_p(base, v, aliases, lang))):
        return xar_t18_op(sym("__xar_t18_sym_as"), v)
    else:
        return xar_t18_narrow(ty, v)

# Match records and types recursively; each plan carries a pure test and ordered bindings.
# local
def xar_t18_plan(p, v, aliases, lang: str):
    if al_eq(p, sym("_")):
        return [True, None]
    elif (p is None):
        return [xar_t18_kind(None, v), None]
    elif al_eq(p, True):
        return [xar_t18_equal(v, True), None]
    elif symbolp(p):
        return [True, [[p, v]]]
    elif (not pairp(p)):
        return [xar_t18_equal(v, p), None]
    elif al_eq(head(p), sym("quote")):
        return [xar_t18_equal(v, p), None]
    elif al_eq(head(p), sym(":")):
        if (not al_num_eq(xar_proper_list_len(p), 3)):
            raise RuntimeError(("Match error: type pattern expects (: pattern type), got " + format_sexp(p)))
        else:
            ty = nth(2, p)
            sub = xar_t18_plan(head(tail(p)), xar_t18_narrow_for(head(tail(p)), ty, v, aliases, lang), aliases, lang)
            return [xar_t18_all([xar_t18_type_test(ty, v, aliases, {}, lang), al_at(sub, 0)]), al_at(sub, 1)]
    elif al_eq(head(p), sym("record")):
        return xar_t18_record_plan(tail(p), v, aliases, lang, {}, [xar_t18_kind(sym("map"), v)], None, None)
    elif al_eq(head(p), sym("or")):
        return xar_t18_or_plan(tail(p), v, aliases, lang, None)
    else:
        return xar_t18_unsupported(("nested pattern " + format_sexp(p)), lang)

# A default belongs to the whole arm and has no defined order inside an alternative.
# local
def xar_t18_default_binds_p(bs) -> bool:
    return (al_or(nth(2, head(bs)), lambda: xar_t18_default_binds_p(tail(bs))) if pairp(bs) else None)

# Match refutable alternatives that bind nothing; binding alternatives need a selection slot.
# local
def xar_t18_or_plan(ps, v, aliases, lang: str, ts):
    if (ps is None):
        if (ts is None):
            raise RuntimeError("Match error: invalid or-pattern")
        else:
            return [cons(sym("or"), reverse(ts)), None]
    elif (not pairp(ps)):
        raise RuntimeError("Match error: invalid or-pattern")
    else:
        p = xar_t18_plan(head(ps), v, aliases, lang)
        bs = al_at(p, 1)
        if al_truthy(xar_t18_default_binds_p(bs)):
            raise RuntimeError("Match error: record pattern defaults are not allowed inside an or pattern")
        elif (not (bs is None)):
            return xar_t18_unsupported("binding or pattern within a typed arm", lang)
        else:
            return xar_t18_or_plan(tail(ps), v, aliases, lang, cons(al_at(p, 0), ts))

# Decode a field without treating keys, type expressions, or defaults as pattern binders.
# local
def xar_t18_field(f):
    n = xar_proper_list_len(f)
    k = (head(f) if pairp(f) else None)
    ks = (str(k) if symbolp(k) else "")
    opt = (pairp(f) and (pairp(tail(f)) and al_eq(head(tail(f)), sym(":opt"))))
    if ((not pairp(f)) or
        (n < 1) or
        (n > 4) or
        (al_truthy(opt) and (n < 3)) or
        ((not al_truthy(opt)) and (n > 2))):
        raise RuntimeError(("Match error: malformed record field pattern " + format_sexp(f) + ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"))
    elif (not ((al_len(ks) > 1) and al_truthy(string_eq_at(ks, 0, ":")))):
        raise RuntimeError(("Match error: record pattern key must be a keyword symbol, got " + format_sexp(k)))
    else:
        dflt = al_bool(al_num_eq(n, 4))
        pat = (string_to_symbol(al_sub(ks, 1, al_len(ks))) if al_num_eq(n, 1) else (nth(2, f) if al_truthy(opt) else head(tail(f))))
        if (al_truthy(dflt) and (not ((pat is None) or symbolp(pat)))):
            raise RuntimeError(("Match error: record pattern default for " + ks + " needs a binder or _ (a refutable pattern cannot follow a default)"))
        elif ((al_truthy(dflt) or al_num_eq(n, 1)) and
            (al_eq(pat, True) or (pat is None) or (symbolp(pat) and al_equal(str(pat), "nil")))):
            raise RuntimeError(("Match error: record pattern pun " + format_sexp(f) + " cannot bind " + ("nil" if (pat is None) else str(pat)) + "; write (" + ks + " name)"))
        else:
            return [k, pat, opt, dflt, (nth(3, f) if al_truthy(dflt) else None)]

# Retain local parameter annotations for native fields that would otherwise erase to host `any`.
# local
def xar_t18_parameters(ps, index: dict[Any, Any]) -> dict[Any, Any]:
    if (not pairp(ps)):
        return index
    else:
        p = head(ps)
        return xar_t18_parameters(tail(ps), (map_put(index, ("value:" + str(head(p))), head(tail(p))) if (pairp(p) and symbolp(head(p))) else (map_put(index, ("value:" + str(p)), None) if symbolp(p) else index)))

# Chase raw aliases independently of the types rendered into host signatures.
# local
def xar_t18_base_type(ty, index: dict[Any, Any], fuel: int):
    if ((fuel > 0) and symbolp(ty) and (ty in index)):
        return xar_t18_base_type(index.get(ty), index, al_wrap((fuel - 1)))
    else:
        return ty

# Find a declared field type; `any` means that the declaration cannot narrow this key.
# local
def xar_t18_field_type(raw, key, index: dict[Any, Any]):
    ty = xar_t18_base_type(raw, index, 24)
    if (pairp(ty) and al_eq(head(ty), sym("record"))):
        return xar_t18_field_type_loop(tail(ty), key)
    elif (pairp(ty) and al_eq(head(ty), sym("map"))):
        return nth(2, ty)
    elif (pairp(ty) and al_eq(head(ty), sym("?"))):
        return xar_t18_field_type(head(tail(ty)), key, index)
    elif (pairp(ty) and al_eq(head(ty), sym("or"))):
        return xar_t18_field_type_union(tail(ty), key, index, None)
    else:
        return sym("any")

# Search record fields, distinguishing impossible keys in closed records from unknown open rows.
# local
def xar_t18_field_type_loop(fs, key):
    if (not pairp(fs)):
        return None
    elif al_eq(head(fs), sym("&open")):
        return sym("any")
    elif (not (pairp(head(fs)) and pairp(tail(head(fs))))):
        return sym("any")
    elif al_eq(caar(fs), key):
        if (al_eq(head(tail(head(fs))), sym(":opt")) and pairp(tail(tail(head(fs))))):
            return nth(2, head(fs))
        else:
            return head(tail(head(fs)))
    else:
        return xar_t18_field_type_loop(tail(fs), key)

# Keep a native field type only when all possible union projections agree on it.
# local
def xar_t18_field_type_union(ts, key, index: dict[Any, Any], hit):
    if (not pairp(ts)):
        return hit
    else:
        ty = xar_t18_field_type(head(ts), key, index)
        if (ty is None):
            return xar_t18_field_type_union(tail(ts), key, index, hit)
        elif ((hit is None) or al_equal(ty, hit)):
            return xar_t18_field_type_union(tail(ts), key, index, ty)
        else:
            return sym("any")

# Recover the raw type of the scrutinee, a narrowed/nonnil wrapper, or a nested record projection.
# local
def xar_t18_value_type(v, index: dict[Any, Any]):
    if symbolp(v):
        return index.get(("value:" + str(v)))
    elif (pairp(v) and al_eq(head(v), sym("__xar_t18_map_get"))):
        return xar_t18_field_type(xar_t18_value_type(head(tail(v)), index), head(tail(nth(2, v))), index)
    elif (pairp(v) and al_eq(head(v), sym("__xar_t18_nonnil"))):
        inner = xar_t18_value_type(head(tail(v)), index)
        if (inner is None):
            return None
        else:
            return xar_t18_nonnil_type(inner, index)
    elif (pairp(v) and al_eq(head(v), sym("__xar_t18_as"))):
        return head(tail(v))
    elif (pairp(v) and al_eq(head(v), sym("__xar_t18_sym_as"))):
        return sym("sym")
    else:
        return None

# Use projected scalar types only in hosts that require an explicit narrowing conversion.
# local
def xar_t18_native_field(lang: str, key, v, rhs, index: dict[Any, Any]):
    if (al_equal(lang, "go") or
        al_equal(lang, "cpp") or
        al_equal(lang, "swift") or
        al_equal(lang, "kotlin")):
        return xar_t18_narrow(xar_t18_base_type(xar_t18_field_type(xar_t18_value_type(v, index), key, index), index, 24), rhs)
    else:
        return rhs

# Append a field's test and delayed binding, checking closed-map size after all field tests.
# local
def xar_t18_record_plan(fs, v, aliases, lang: str, seen, tests, counts, bs):
    if (fs is None):
        return [xar_t18_all(reverse(cons(xar_t18_size_test(v, counts), tests))), reverse(bs)]
    elif (not pairp(fs)):
        raise RuntimeError("Match error: malformed record pattern")
    elif al_eq(head(fs), sym("&open")):
        if (tail(fs) is None):
            return [xar_t18_all(reverse(tests)), reverse(bs)]
        else:
            raise RuntimeError("Match error: &open must end a record pattern")
    else:
        f = xar_t18_field(head(fs))
        k = al_at(f, 0)
        pat = al_at(f, 1)
        opt = al_at(f, 2)
        dflt = al_at(f, 3)
        key = [sym("quote"), k]
        has_key = xar_t18_op(sym("__xar_t18_map_has"), v, key)
        read = xar_t18_op((
            sym("__xar_t18_map_get_req")
            if (al_equal(lang, "rust") and (al_truthy(dflt) or (not al_truthy(opt))))
            else sym("__xar_t18_map_get")
        ), v, key)
        can_narrow = (
            dflt
            if al_truthy(dflt)
            else (
                al_bool((not al_truthy(opt))) and
                (
                    symbolp(pat) and
                    (
                        al_bool((not (pat is None))) and
                        (al_bool((not al_eq(pat, True))) and al_bool((not al_eq(pat, sym("_")))))
                    )
                )
            )
        )
        sub = ([
            True,
            [[pat, xar_t18_native_field(lang, k, v, [sym("if"), has_key, read, al_at(f, 4)], aliases), True]]
        ] if al_truthy(dflt) else (xar_t18_plan(pat, xar_t18_native_field(lang, k, v, read, aliases), aliases, lang) if al_truthy(can_narrow) else xar_t18_plan(pat, read, aliases, lang)))
        if (k in seen):
            raise RuntimeError(("Match error: duplicate record pattern key " + format_sexp(k)))
        else:
            return xar_t18_record_plan(tail(fs), v, aliases, lang, map_put(seen, k, True), cons((al_at(sub, 0) if al_truthy(opt) else xar_t18_all([has_key, al_at(sub, 0)])), tests), cons(([sym("if"), has_key, 1, 0] if al_truthy(opt) else 1), counts), xar_rev_append(al_at(sub, 1), bs))

# Allocate temporaries for defaults before introducing user binders in guard/body scope.
# local
def xar_t18_binds(bs, used: dict[Any, Any], gate, observe, outer, local):
    if (bs is None):
        return [reverse(outer), reverse(local), used]
    else:
        b = head(bs)
        name = head(b)
        rhs = head(tail(b))
        if al_truthy(nth(2, b)):
            live = (xar_t18_uses_p(name, observe) if (not al_eq(name, sym("_"))) else None)
            tmp = (xar_t18_fresh(used) if al_truthy(live) else sym("_"))
            return xar_t18_binds(tail(bs), (map_put(used, str(tmp), True) if al_truthy(live) else used), gate, observe, cons([tmp, xar_t18_if(gate, rhs, None)], outer), (cons([name, tmp], local) if al_truthy(live) else local))
        else:
            return xar_t18_binds(tail(bs), used, gate, observe, outer, cons(b, local))

# Find a generated source binder use when deciding whether its target needs a declaration.
# local
def xar_t18_uses_p(x, e) -> bool:
    if al_eq(x, e):
        return True
    elif (not pairp(e)):
        return None
    elif al_eq(head(e), sym("quote")):
        return None
    else:
        return al_or(xar_t18_uses_p(x, head(e)), lambda: xar_t18_uses_p(x, tail(e)))

# Preserve order and omit dead pattern locals (defaults still evaluate in their own phase).
# local
def xar_t18_live_binds(bs, e):
    if (bs is None):
        return None
    elif al_truthy(xar_t18_uses_p(caar(bs), e)):
        return cons(head(bs), xar_t18_live_binds(tail(bs), e))
    else:
        return xar_t18_live_binds(tail(bs), e)

# Emit one typed arm, with guards running after defaults and fallback outside every user binder.
# local
def xar_t18_arm(p, tst, body, guard, next, used: dict[Any, Any]):
    if (guard is None):
        bs = xar_t18_binds(p, used, True, body, None, None)
        return xar_t18_if(tst, xar_t18_let(al_at(bs, 0), xar_t18_let(xar_t18_live_binds(al_at(bs, 1), body), body)), next)
    else:
        ok = xar_t18_fresh(used)
        bs = xar_t18_binds(p, map_put(used, str(ok), True), ok, [head(guard), body], None, None)
        return xar_t18_let([[ok, tst]], xar_t18_let(al_at(bs, 0), xar_t18_if([sym("and"), ok, xar_t18_let(xar_t18_live_binds(al_at(bs, 1), head(guard)), head(guard))], xar_t18_let(xar_t18_live_binds(al_at(bs, 1), body), body), next)))

# Track the structural prefix, its private temporaries, and the delayed user bindings.
# local
def xar_t18_probe_state(gate, steps, bs, used: dict[Any, Any]) -> list[Any]:
    return [gate, steps, bs, used]

# Schedule a structural test behind the previous successful prefix, keeping later probes lazy.
# local
def xar_t18_probe_test(test, state: list[Any]) -> list[Any]:
    gate = al_at(state, 0)
    return xar_t18_probe_state((gate if al_eq(test, True) else (test if al_eq(gate, True) else [sym("and"), gate, test])), al_at(state, 1), al_at(state, 2), al_at(state, 3))

# Materialize one temporary in the phase that owns it without introducing a pattern binder.
# local
def xar_t18_probe_slot(rhs, state: list[Any]):
    used = al_at(state, 3)
    tmp = xar_t18_fresh(used)
    return (tmp, xar_t18_probe_state(al_at(state, 0), cons([tmp, rhs], al_at(state, 1)), al_at(state, 2), map_put(used, str(tmp), True)))

# Cache a gate before its expression is shared by several subsequent structural operations.
# local
def xar_t18_probe_gate(state: list[Any]) -> list[Any]:
    gate = al_at(state, 0)
    if (not pairp(gate)):
        return state
    else:
        g, s = xar_t18_probe_slot(gate, state)
        return xar_t18_probe_state(g, al_at(s, 1), al_at(s, 2), al_at(s, 3))

# Save the existing non-record plan's bindings after checking its predicate.
# local
def xar_t18_probe_plan(plan: list[Any], state: list[Any]) -> list[Any]:
    s = xar_t18_probe_test(al_at(plan, 0), state)
    return xar_t18_probe_state(al_at(s, 0), al_at(s, 1), xar_rev_append(al_at(plan, 1), al_at(s, 2)), al_at(s, 3))

# Descend through a type predicate before projecting any structural children of its pattern.
# local
def xar_t18_probe_pattern(p, v, aliases, lang: str, state: list[Any]) -> list[Any]:
    if (pairp(p) and al_eq(head(p), sym("record"))):
        return xar_t18_probe_fields(tail(p), v, aliases, lang, xar_t18_probe_test(xar_t18_kind(sym("map"), v), state), {}, None)
    elif (pairp(p) and al_eq(head(p), sym(":")) and al_num_eq(xar_proper_list_len(p), 3)):
        ty = nth(2, p)
        return xar_t18_probe_pattern(head(tail(p)), xar_t18_narrow(ty, v), aliases, lang, xar_t18_probe_test(xar_t18_type_test(ty, v, aliases, {}, lang), state))
    elif (pairp(p) and al_truthy(xar_t18_known_nominal_p(head(p), aliases))):
        return xar_t18_probe_nominal(tail(p), head(p), v, 0, aliases, lang, xar_t18_probe_test(xar_t18_op(sym("__xar_t18_nominal"), head(p), v), state))
    elif (symbolp(p) and al_truthy(xar_t18_owner(p, aliases))):
        return xar_t18_probe_test(xar_t18_op(sym("__xar_t18_nominal"), p, v), state)
    else:
        return xar_t18_probe_plan(xar_t18_plan(p, v, aliases, lang), state)

# Only declared structs and variants have a stable target projection.
# local
def xar_t18_known_nominal_p(h, index: dict[Any, Any]) -> bool:
    return ((True if (("struct:" + str(h)) in index) else xar_t18_owner(h, index)) if symbolp(h) else None)

# Descend through nominal fields in source order without executing an outer binder early.
# local
def xar_t18_probe_nominal(ps, name, v, i: int, aliases, lang: str, state: list[Any]) -> list[Any]:
    if (not pairp(ps)):
        return state
    else:
        return xar_t18_probe_nominal(tail(ps), name, v, al_wrap((i + 1)), aliases, lang, xar_t18_probe_pattern(head(ps), xar_t18_op(sym("__xar_t18_field"), name, v, i), aliases, lang, state))

# Read each field once. Presence is looked up separately only for a nil read.
# local
def xar_t18_probe_field(f, v, aliases, lang: str, state: list[Any]):
    s = xar_t18_probe_gate(state)
    gate = al_at(s, 0)
    key = [sym("quote"), al_at(f, 0)]
    pat = al_at(f, 1)
    read, rs = xar_t18_probe_slot(xar_t18_if(gate, xar_t18_op(sym("__xar_t18_map_get"), v, key), None), s)
    present, ps = xar_t18_probe_slot(xar_t18_if(gate, [sym("if"), xar_t18_kind(None, read), xar_t18_op(sym("__xar_t18_map_has"), v, key), True], None), rs)
    return (present, (
        xar_t18_probe_state(gate, al_at(ps, 1), cons([pat, [sym("if"), present, read, al_at(f, 4)], True], al_at(ps, 2)), al_at(ps, 3))
        if al_truthy(al_at(f, 3))
        else xar_t18_probe_pattern(pat, read, aliases, lang, (ps if al_truthy(al_at(f, 2)) else xar_t18_probe_test(present, ps)))
    ))

# Preserve written, depth-first structural order, with exactness checked last for closed records.
# local
def xar_t18_probe_fields(fs, v, aliases, lang: str, state: list[Any], seen: dict[Any, Any], counts) -> list[Any]:
    if (fs is None):
        return xar_t18_probe_test(xar_t18_size_test(v, counts), state)
    elif (not pairp(fs)):
        raise RuntimeError("Match error: malformed record pattern")
    elif al_eq(head(fs), sym("&open")):
        if (tail(fs) is None):
            return state
        else:
            raise RuntimeError("Match error: &open must end a record pattern")
    else:
        f = xar_t18_field(head(fs))
        k = al_at(f, 0)
        if (k in seen):
            raise RuntimeError(("Match error: duplicate record pattern key " + format_sexp(k)))
        else:
            present, next = xar_t18_probe_field(f, v, aliases, lang, state)
            return xar_t18_probe_fields(tail(fs), v, aliases, lang, next, map_put(seen, k, True), cons(([sym("if"), present, 1, 0] if al_truthy(al_at(f, 2)) else 1), counts))

# Scope each structural slot over the next one in its source evaluation order.
# local
def xar_t18_probe_wrap(steps, body):
    if (steps is None):
        return body
    else:
        return xar_t18_probe_wrap(tail(steps), xar_t18_let([head(steps)], body))

# The universal dynamic views can represent cached values and their nil sentinel directly.
# local
def xar_t18_cached_p(lang: str) -> bool:
    return (
        al_equal(lang, "py") or
        (al_equal(lang, "js") or (al_equal(lang, "ts") or al_equal(lang, "erl")))
    )

# Share the arm implementation across cached and native structural projections.
# local
def xar_t18_arm_plan(pat, v, body, guard, next, aliases, used: dict[Any, Any], lang: str):
    if al_truthy(xar_t18_cached_p(lang)):
        state = xar_t18_probe_pattern(pat, v, aliases, lang, xar_t18_probe_state(True, None, None, used))
        result = xar_t18_arm(reverse(al_at(state, 2)), al_at(state, 0), body, guard, next, al_at(state, 3))
        return xar_t18_probe_wrap(al_at(state, 1), result)
    else:
        plan = xar_t18_plan(pat, v, aliases, lang)
        return xar_t18_arm(al_at(plan, 1), al_at(plan, 0), body, guard, next, used)

# Look up the variant owner for either a nullary or an applied pattern.
# local
def xar_t18_owner(pat, index: dict[Any, Any]):
    name = (head(pat) if pairp(pat) else pat)
    if symbolp(name):
        return index.get(("variant:" + str(name)))
    else:
        return None

# Lower the ordered arms into one decision chain on the already bound scrutinee.
# local
def xar_t18_arms(cs, v, end, aliases, used: dict[Any, Any], lang: str):
    if (cs is None):
        return end
    else:
        pat, has_guard, guard, body = xar_split_match_clause(head(cs))
        next = xar_t18_arms(tail(cs), v, end, aliases, used, lang)
        if ((not al_truthy(xar_t18_pattern_p(pat))) and
            (al_truthy(xar_t18_owner(pat, aliases)) or
                (pairp(pat) and (not al_eq(head(pat), sym("quote")))))):
            if (al_truthy(xar_t18_owner(pat, aliases)) and al_equal(lang, "rust")):
                return xar_t18_unsupported("mixed nominal match", lang)
            else:
                return [sym("match"), v, head(cs), [sym("_"), next]]
        else:
            return xar_t18_arm_plan((sym("_") if al_eq(pat, sym("else")) else pat), v, xar_t18_body(body), ([guard] if al_truthy(has_guard) else None), next, aliases, used, lang)

# Bind the scrutinee once and distinguish typed fallthrough from an ordinary anonymous match.
# local
def xar_t18_match(e, aliases, used: dict[Any, Any], lang: str):
    v = xar_t18_fresh(used)
    cs = tail(tail(e))
    end = (
        (
            xar_t18_op(sym("__xar_t18_failure"))
            if (al_equal(lang, "py") or al_equal(lang, "erl"))
            else [sym("error"), "Match failure"]
        )
        if al_truthy(xar_t18_typed_p(cs, aliases))
        else None
    )
    scrut = head(tail(e))
    index = map_put(aliases, ("value:" + str(v)), xar_t18_value_type(scrut, aliases))
    return xar_t18_let([[v, scrut]], xar_t18_arms(cs, v, end, index, map_put(used, str(v), True), lang))

# Recover the symbol of an optional binder without imposing its static annotation at runtime.
# local
def xar_t18_some_name(b):
    x = head(b)
    if pairp(x):
        return head(x)
    else:
        return x

# Check binding-list shape before constructing conditional let scopes.
# local
def xar_t18_some_bindings_p(bs) -> bool:
    if (bs is None):
        return True
    else:
        return (
            (
                (
                    (
                        (
                            xar_t18_some_bindings_p(tail(bs))
                            if ((not pairp(caar(bs))) or al_num_eq(xar_proper_list_len(caar(bs)), 2))
                            else None
                        )
                        if al_truthy((
                            lambda x:
                                (symbolp(x) and (al_bool((not (x is None))) and al_bool((not al_eq(x, True)))))
                        )(xar_t18_some_name(head(bs))))
                        else None
                    )
                    if al_num_eq(xar_proper_list_len(head(bs)), 2)
                    else None
                )
                if pairp(head(bs))
                else None
            )
            if pairp(bs)
            else None
        )

# Keep the latest optional binding when a later entry shadows the same source name.
# local
def xar_t18_some_shadow(name, bs):
    if (bs is None):
        return None
    elif al_eq(caar(bs), name):
        return xar_t18_some_shadow(name, tail(bs))
    else:
        return cons(head(bs), xar_t18_some_shadow(name, tail(bs)))

# Optional binders expose the base type after the nil check, whether or not the binder spells it.
# local
def xar_t18_nonnil_type(ty, index: dict[Any, Any]):
    base = xar_t18_base_type(ty, index, 24)
    if (pairp(base) and al_eq(head(base), sym("?"))):
        return head(tail(base))
    else:
        return base

# Infer only the simple numeric initializer shapes that direct native arithmetic can represent.
# local
def xar_t18_init_type(e, index: dict[Any, Any]):
    if al_truthy(fixnump(e)):
        return sym("i64")
    elif f64p(e):
        return sym("f64")
    elif stringp(e):
        return sym("str")
    elif (pairp(e) and
        (al_eq(head(e), sym("+")) or al_eq(head(e), sym("-")) or al_eq(head(e), sym("*")))):
        return xar_t18_arith_type(tail(e), index, None)
    else:
        return xar_t18_value_type(e, index)

# Native arithmetic needs one concrete representation; do not guess across erased operands.
# local
def xar_t18_arith_type(es, index: dict[Any, Any], seen):
    if (es is None):
        return (seen if al_truthy(seen) else sym("i64"))
    else:
        ty = xar_t18_nonnil_type(xar_t18_init_type(head(es), index), index)
        if ((al_eq(ty, sym("i64")) or al_eq(ty, sym("f64"))) and ((seen is None) or al_eq(ty, seen))):
            return xar_t18_arith_type(tail(es), index, ty)
        else:
            return None

# Each initializer sees exactly the previously successful names; the one else has outer scope.
# local
def xar_t18_some_loop(bs, yes, no, last, names, used: dict[Any, Any], index: dict[Any, Any], lang: str):
    if (bs is None):
        return xar_t18_if(xar_t18_kind(None, last), no, xar_t18_let(xar_t18_live_binds(names, yes), yes))
    else:
        b = head(bs)
        g = xar_t18_fresh(used)
        init = head(tail(b))
        raw = xar_t18_init_type(init, index)
        rhs0 = xar_t18_let(xar_t18_live_binds(names, init), init)
        raw_base = xar_t18_base_type(raw, index, 24)
        rust_opt = ((al_equal(lang, "rust") and al_bool((not (raw_base is None)))) if al_truthy(last) else None)
        rhs = (
            xar_t18_op(sym("__xar_t18_rs_some"), rhs0)
            if (al_truthy(rust_opt) and (not al_truthy(xar_ty_opt_p(xar_canon_or_nil_ty(raw_base)))))
            else rhs0
        )
        val = (rhs if (last is None) else xar_t18_if(xar_t18_kind(None, last), None, rhs))
        name = xar_t18_some_name(b)
        ty = (head(tail(head(b))) if pairp(head(b)) else xar_t18_nonnil_type(raw, index))
        nn = xar_t18_op(sym("__xar_t18_nonnil"), g)
        bound = (
            xar_t18_narrow(ty, nn)
            if (pairp(head(b)) or (al_truthy(last) and al_equal(lang, "go")))
            else nn
        )
        if ((al_equal(lang, "go") or al_equal(lang, "swift") or al_equal(lang, "kotlin")) and
            pairp(init) and
            (al_eq(head(init), sym("+")) or al_eq(head(init), sym("-")) or al_eq(head(init), sym("*"))) and
            (raw is None)):
            return xar_t18_unsupported("optional binding with erased numeric operands", lang)
        else:
            lhs = ([g, (raw_base if al_truthy(xar_ty_opt_p(xar_canon_or_nil_ty(raw_base))) else [sym("?"), raw_base])] if al_truthy(rust_opt) else ([g, sym("any")] if ((val is None) and al_equal(lang, "go")) else g))
            return xar_t18_let([[lhs, val]], xar_t18_some_loop(tail(bs), yes, no, g, cons([name, bound], xar_t18_some_shadow(name, names)), map_put(used, str(g), True), map_put(index, ("value:" + str(name)), ty), lang))

# Translate optional binding and match binding before ordinary renderer analysis.
# local
def xar_t18_binding(e, aliases, used: dict[Any, Any], lang: str):
    h = head(e)
    n = xar_proper_list_len(e)
    if_p = (al_eq(h, sym("if-match")) or al_eq(h, sym("if-some")))
    if (al_eq(h, sym("if-match")) or al_eq(h, sym("when-match"))):
        if ((n < 4) or (al_truthy(if_p) and (n > 5))):
            raise RuntimeError((
    "if-match: expected (if-match pattern expr then [else])"
    if al_truthy(if_p)
    else "when-match: expected (when-match pattern expr body ...)"
))
        else:
            yes = (nth(3, e) if al_truthy(if_p) else xar_t18_body(tail(tail(tail(e)))))
            no = (nth(4, e) if (al_truthy(if_p) and al_num_eq(n, 5)) else None)
            m = [sym("match"), nth(2, e), [head(tail(e)), yes], [sym("_"), no]]
            if al_truthy(xar_t18_clauses_p(tail(tail(m)))):
                return xar_t18_match(m, aliases, used, lang)
            else:
                return m
    else:
        arg = head(tail(e))
        bs = (arg if (pairp(arg) and pairp(head(arg))) else [arg])
        if ((n < 3) or (not al_truthy(xar_t18_some_bindings_p(bs)))):
            raise RuntimeError((str(h) + ": expected (var expr) or ((var expr) ...) with valid variable symbols"))
        elif (al_truthy(if_p) and (n > 4)):
            raise RuntimeError("if-some: expected at most 1 else expression")
        else:
            return xar_t18_some_loop(bs, (nth(2, e) if al_truthy(if_p) else xar_t18_body(tail(tail(e)))), (nth(3, e) if (al_truthy(if_p) and al_num_eq(n, 4)) else None), None, None, used, aliases, lang)

# Detect a rewrite opportunity without allocating new list spines for existing programs.
# local
def xar_t18_present_p(e, index: dict[Any, Any]) -> bool:
    return (
        (
            al_or(
                xar_t18_binding_p(head(e)),
                lambda: al_or(
                    xar_t18_match_p(e, index),
                    lambda: al_or(
                        (xar_t18_clauses_p(tail(e)) if al_eq(head(e), sym("recv-match")) else None),
                        lambda: al_or(xar_t18_present_p(head(e), index), lambda: xar_t18_present_p(tail(e), index))
                    )
                )
            )
            if (not (al_eq(head(e), sym("quote")) or al_eq(head(e), sym("quasiquote"))))
            else None
        )
        if pairp(e)
        else None
    )

# Recognize source shadowing before a native record field is assigned a host type.
# local
def xar_t18_let_types(bs, outer: dict[Any, Any], index: dict[Any, Any], sequential) -> dict[Any, Any]:
    if (not pairp(bs)):
        return index
    else:
        b = head(bs)
        lhs = (head(b) if pairp(b) else b)
        name = (head(lhs) if pairp(lhs) else lhs)
        rhs = (head(tail(b)) if pairp(b) else None)
        ty = (head(tail(lhs)) if pairp(lhs) else xar_t18_value_type(rhs, outer))
        next = (map_put(index, ("value:" + str(name)), ty) if symbolp(name) else index)
        return xar_t18_let_types(tail(bs), (next if al_truthy(sequential) else outer), next, sequential)

# Walk an argument or form sequence without interpreting its spine as a call.
# local
def xar_t18_walk_list(xs, index: dict[Any, Any], used: dict[Any, Any], lang: str):
    if (not pairp(xs)):
        return xs
    else:
        hd = xar_t18_walk(head(xs), index, used, lang)
        tl = xar_t18_walk_list(tail(xs), index, used, lang)
        if (al_eq(hd, head(xs)) and al_eq(tl, tail(xs))):
            return xs
        else:
            return cons(hd, tl)

# Only the expression side of a let binder may contain a Wave-T18 call; thread sequential types for let*.
# local
def xar_t18_walk_bindings(bs, index: dict[Any, Any], used: dict[Any, Any], lang: str, sequential):
    if (not pairp(bs)):
        return bs
    else:
        b = head(bs)
        wb = (cons(head(b), xar_t18_walk_list(tail(b), index, used, lang)) if pairp(b) else b)
        next = (xar_t18_let_types([b], index, index, True) if al_truthy(sequential) else index)
        return cons(wb, xar_t18_walk_bindings(tail(bs), next, used, lang, sequential))

# Clear outer type declarations shadowed by a generic function, trait, or parameterized impl's type parameters.
# local
def xar_t18_clear_tparams(tps, index: dict[Any, Any]) -> dict[Any, Any]:
    if ((not pairp(tps)) or al_eq(head(tps), sym(":where"))):
        return index
    else:
        tp = head(tps)
        tn = (head(tp) if pairp(tp) else tp)
        return xar_t18_clear_tparams(tail(tps), (
            xar_t18_clear_type_keys(index, tn)
            if (symbolp(tn) and (not (tn is None)) and (not al_truthy(string_eq_at(str(tn), 0, "!"))))
            else index
        ))

# Clear outer value-type bindings shadowed by a list of match sub-patterns, including dotted tails.
# local
def xar_t18_clear_pat_list(ps, index: dict[Any, Any]) -> dict[Any, Any]:
    if (ps is None):
        return index
    elif pairp(ps):
        return xar_t18_clear_pat_list(tail(ps), xar_t18_clear_pat_binders(head(ps), index))
    else:
        return xar_t18_clear_pat_binders(ps, index)

# Clear outer value-type bindings shadowed by `(record ...)` pattern fields (puns, required, and optional).
# local
def xar_t18_clear_rec_binders(fs, index: dict[Any, Any]) -> dict[Any, Any]:
    if (not pairp(fs)):
        return index
    else:
        f = head(fs)
        return xar_t18_clear_rec_binders(tail(fs), (index if al_eq(f, sym("&open")) else (xar_t18_clear_pat_binders(string_to_symbol(al_sub(str(f), 1, al_len(str(f)))), index) if (symbolp(f) and (al_len(str(f)) > 1) and al_truthy(string_eq_at(str(f), 0, ":"))) else ((
            lambda n:
                (
                    lambda k:
                        (
                            lambda ks:
                                (
                                    lambda opt:
                                        (xar_t18_clear_pat_binders(string_to_symbol(al_sub(ks, 1, al_len(ks))), index) if (al_num_eq(n, 1) and (al_len(ks) > 1) and al_truthy(string_eq_at(ks, 0, ":"))) else (xar_t18_clear_pat_binders(nth(2, f), index) if (al_truthy(opt) and pairp(tail(tail(f)))) else (xar_t18_clear_pat_binders(head(tail(f)), index) if ((not al_truthy(opt)) and pairp(tail(f))) else index)))
                                )((pairp(tail(f)) and al_eq(head(tail(f)), sym(":opt"))))
                        )((str(k) if symbolp(k) else ""))
                )(head(f))
        )(xar_proper_list_len(f)) if pairp(f) else index))))

# Clear outer value-type bindings shadowed by any variable binder introduced in match pattern `pat`.
# local
def xar_t18_clear_pat_binders(pat, index: dict[Any, Any]) -> dict[Any, Any]:
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or f64p(pat) or stringp(pat)):
        return index
    elif symbolp(pat):
        s = str(pat)
        if (al_equal(s, "_") or
            al_equal(s, "else") or
            al_equal(s, "nil") or
            al_equal(s, "t") or
            al_equal(s, "&rest") or
            al_equal(s, "&open") or
            al_truthy(string_eq_at(s, 0, ":"))):
            return index
        else:
            return map_put(index, ("value:" + s), None)
    elif (not pairp(pat)):
        return index
    elif symbolp(head(pat)):
        h = head(pat)
        if (al_eq(h, sym("quote")) or al_eq(h, sym("quasiquote"))):
            return index
        elif al_eq(h, sym(":")):
            if pairp(tail(pat)):
                return xar_t18_clear_pat_binders(head(tail(pat)), index)
            else:
                return index
        elif al_eq(h, sym("record")):
            return xar_t18_clear_rec_binders(tail(pat), index)
        else:
            return xar_t18_clear_pat_list(tail(pat), index)
    else:
        return xar_t18_clear_pat_list(pat, index)

# Walk match/case/recv-match clauses; clear pattern binders before guard/body except for datum `case`.
# local
def xar_t18_walk_clauses(cs, index: dict[Any, Any], used: dict[Any, Any], lang: str, bind_p: bool):
    if (not pairp(cs)):
        return cs
    else:
        c = head(cs)
        return cons(
            (
                (
                    lambda inner:
                        cons(head(c), xar_t18_walk_list(tail(c), inner, used, lang))
                )((xar_t18_clear_pat_binders(head(c), index) if al_truthy(bind_p) else index))
                if pairp(c)
                else c
            ),
            xar_t18_walk_clauses(tail(cs), index, used, lang, bind_p)
        )

# Reattach two fixed syntax fields in front of an already-walked tail.
# local
def xar_t18_list2(a, b, tail_2):
    return cons(a, cons(b, tail_2))

# Reattach a function's head, name and parameter list without interpreting declarations as calls.
# local
def xar_t18_list3(a, b, c, tail_2):
    return cons(a, cons(b, cons(c, tail_2)))

# Validate original thread steps before lowering a reserved binding head to an ordinary let.
# local
def xar_t18_check_thread(steps):
    if (not pairp(steps)):
        return True
    else:
        s = head(steps)
        head_2 = (head(s) if pairp(s) else s)
        if al_truthy(xar_t18_binding_p(head_2)):
            raise RuntimeError(("Invalid ->> step: " + format_sexp(s)))
        else:
            return xar_t18_check_thread(tail(steps))

# Rewrite actual expression positions and preserve untouched quoting, signatures and patterns.
# local
def xar_t18_walk(e, index: dict[Any, Any], used: dict[Any, Any], lang: str):
    if (not al_truthy(xar_t18_present_p(e, index))):
        return e
    else:
        h = head(e)
        if al_truthy(xar_t18_binding_p(h)):
            return xar_t18_walk(xar_t18_binding(e, index, used, lang), index, used, lang)
        elif al_truthy(xar_t18_match_p(e, index)):
            return xar_t18_walk(xar_t18_match(e, index, used, lang), index, used, lang)
        elif (al_eq(h, sym("recv-match")) and al_truthy(xar_t18_clauses_p(tail(e)))):
            return xar_t18_unsupported("Wave-T18 recv-match pattern", lang)
        elif al_eq(h, sym("->>")):
            xar_t18_check_thread(tail(tail(e)))
            return xar_t18_walk_list(e, index, used, lang)
        elif al_eq(h, sym("recv-match")):
            return cons(h, xar_t18_walk_clauses(tail(e), index, used, lang, True))
        elif al_eq(h, sym("match")):
            return xar_t18_list2(h, xar_t18_walk(head(tail(e)), index, used, lang), xar_t18_walk_clauses(tail(tail(e)), index, used, lang, True))
        elif al_eq(h, sym("case")):
            return xar_t18_list2(h, xar_t18_walk(head(tail(e)), index, used, lang), xar_t18_walk_clauses(tail(tail(e)), index, used, lang, None))
        elif al_eq(h, sym("module")):
            inside = xar_t18_aliases(tail(tail(e)), index)
            return xar_t18_list2(h, head(tail(e)), xar_t18_walk_list(tail(tail(e)), inside, used, lang))
        elif al_eq(h, sym("impl")):
            if al_truthy(xar_t15_param_impl_p(e)):
                scoped = xar_t18_clear_tparams(xar_impl_cons(e), index)
                return xar_t18_list3(h, head(tail(e)), nth(2, e), xar_t18_walk_list(tail(tail(tail(e))), scoped, used, lang))
            else:
                return xar_t18_list2(h, head(tail(e)), xar_t18_walk_list(tail(tail(e)), index, used, lang))
        elif al_eq(h, sym("trait")):
            hdr = head(tail(e))
            scoped = (xar_t18_clear_tparams(tail(hdr), index) if pairp(hdr) else index)
            return xar_t18_list2(h, hdr, xar_t18_walk_list(tail(tail(e)), scoped, used, lang))
        elif (al_eq(h, sym("type")) or
            al_eq(h, sym("struct")) or
            al_eq(h, sym("defstruct")) or
            al_eq(h, sym("data")) or
            al_eq(h, sym("newtype")) or
            al_eq(h, sym("import")) or
            al_eq(h, sym("export"))):
            return e
        elif (al_eq(h, sym("def")) or
            al_eq(h, sym("def-")) or
            al_eq(h, sym("defun")) or
            al_eq(h, sym("defun-local")) or
            al_eq(h, sym("defmacro"))):
            hdr = head(tail(e))
            params = nth(2, e)
            scoped = (xar_t18_clear_tparams(tail(hdr), index) if pairp(hdr) else index)
            return xar_t18_list3(h, hdr, params, xar_t18_walk_list(tail(tail(tail(e))), xar_t18_parameters(params, scoped), used, lang))
        elif al_eq(h, sym("lambda")):
            return xar_t18_list2(h, head(tail(e)), xar_t18_walk_list(tail(tail(e)), xar_t18_parameters(head(tail(e)), index), used, lang))
        elif (al_eq(h, sym("let")) or al_eq(h, sym("let*")) or al_eq(h, sym("par-let"))):
            bs = head(tail(e))
            star = al_eq(h, sym("let*"))
            inner = xar_t18_let_types(bs, index, index, star)
            return xar_t18_list2(h, xar_t18_walk_bindings(bs, index, used, lang, star), xar_t18_walk_list(tail(tail(e)), inner, used, lang))
        elif (al_eq(h, sym("mv-let")) or al_eq(h, sym("bind"))):
            return xar_t18_list3(h, head(tail(e)), xar_t18_walk(nth(2, e), index, used, lang), xar_t18_walk_list(tail(tail(tail(e))), xar_t18_parameters(head(tail(e)), index), used, lang))
        else:
            return xar_t18_walk_list(e, index, used, lang)

# Lower Wave-T18 forms before the established match and target-specific analyses.
def xar_t18_forms(forms, lang: str):
    if al_equal(lang, "compact"):
        return forms
    else:
        index = xar_t18_aliases(forms, {})
        if (not al_truthy(xar_t18_present_p(forms, index))):
            return forms
        else:
            return xar_t18_walk_list(forms, index, xar_thread_used_loop([forms], {}), lang)

# Identify internal-only target operations emitted by match lowering.
def xar_t18_marker_p(e) -> bool:
    return (
        (
            lambda h:
                (
                    xar_t18_sealed_p(tail(e))
                    if (al_eq(h, sym("__xar_t18_kind")) or
                        al_eq(h, sym("__xar_t18_as")) or
                        al_eq(h, sym("__xar_t18_sym_kind")) or
                        al_eq(h, sym("__xar_t18_sym_as")) or
                        al_eq(h, sym("__xar_t18_map_has")) or
                        al_eq(h, sym("__xar_t18_map_get")) or
                        al_eq(h, sym("__xar_t18_map_get_req")) or
                        al_eq(h, sym("__xar_t18_map_size")) or
                        al_eq(h, sym("__xar_t18_failure")) or
                        al_eq(h, sym("__xar_t18_nominal")) or
                        al_eq(h, sym("__xar_t18_field")) or
                        al_eq(h, sym("__xar_t18_equal")) or
                        al_eq(h, sym("__xar_t18_exact")) or
                        al_eq(h, sym("__xar_t18_nonnil")) or
                        al_eq(h, sym("__xar_t18_rs_some")))
                    else None
                )
        )(head(e))
        if pairp(e)
        else None
    )

# Let host condition emitters consume raw predicates without Alien truth conversion.
def xar_t18_predicate_p(e) -> bool:
    return (
        (
            al_eq(head(e), sym("__xar_t18_kind")) or
            (
                al_eq(head(e), sym("__xar_t18_sym_kind")) or
                (
                    al_eq(head(e), sym("__xar_t18_map_has")) or
                    (
                        al_eq(head(e), sym("__xar_t18_nominal")) or
                        (al_eq(head(e), sym("__xar_t18_equal")) or al_eq(head(e), sym("__xar_t18_exact")))
                    )
                )
            )
        )
        if al_truthy(xar_t18_marker_p(e))
        else None
    )

# Dispatch subexpressions through the target's existing lexical and type environment.
def xar_t18_render_operand(expr, env, stbl, lang: str) -> str:
    if al_equal(lang, "go"):
        return xar_go_render_expr(expr, env, stbl)
    elif al_equal(lang, "cpp"):
        return xar_cpp_render_expr(expr, env, stbl)
    elif al_equal(lang, "swift"):
        return xar_sw_render_expr(expr, env, stbl)
    elif al_equal(lang, "kotlin"):
        return xar_kt_render_expr(expr, env, stbl)
    elif al_equal(lang, "erl"):
        s, _used = xar_erl_expr(expr, env, stbl, None, 0)
        return s
    else:
        return xar_render_expr(expr, env, stbl, lang)

# Emit Python kind tests, never confusing the host bool subclass with Alien integers.
# local
def xar_t18_py_kind(ty, v: str) -> str:
    if (ty is None):
        return ("(" + v + " is None)")
    elif (al_eq(ty, sym("i64")) or al_eq(ty, sym("fixnum"))):
        return ("(type(" + v + ") is int and -(1 << 60) <= " + v + " < (1 << 60))")
    elif al_eq(ty, sym("int")):
        return ("(type(" + v + ") is int)")
    elif al_eq(ty, sym("f64")):
        return ("(type(" + v + ") is float)")
    elif al_eq(ty, sym("num")):
        return ("(type(" + v + ") in (int, float))")
    elif al_eq(ty, sym("str")):
        return ("(isinstance(" + v + ", str))")
    elif al_eq(ty, sym("bool")):
        return ("(" + v + " is True or " + v + " is None)")
    elif al_eq(ty, sym("sym")):
        return ("(" + v + " is True or type(" + v + ") is type(sym(\"t\")))")
    elif al_eq(ty, sym("map")):
        return ("(isinstance(" + v + ", dict))")
    elif al_eq(ty, sym("fn")):
        return ("callable(" + v + ")")
    else:
        return xar_t18_unsupported(("type pattern " + format_sexp(ty)), "py")

# Emit JS and TS kind tests using their exact BigInt representation.
# local
def xar_t18_js_kind(ty, v: str, lang: str) -> str:
    if (ty is None):
        return ("(" + v + " === null)")
    elif (al_eq(ty, sym("i64")) or al_eq(ty, sym("fixnum"))):
        return ("(typeof " + v + " === \"bigint\" && " + v + " >= -(1n << 60n) && " + v + " < (1n << 60n))")
    elif al_eq(ty, sym("int")):
        return ("(typeof " + v + " === \"bigint\")")
    elif al_eq(ty, sym("f64")):
        return ("(typeof " + v + " === \"number\")")
    elif al_eq(ty, sym("num")):
        return ("(typeof " + v + " === \"bigint\" || typeof " + v + " === \"number\")")
    elif al_eq(ty, sym("str")):
        return ("(typeof " + v + " === \"string\")")
    elif al_eq(ty, sym("sym")):
        return ("(" + v + " === true || typeof " + v + " === \"symbol\")")
    elif al_eq(ty, sym("bool")):
        return ("(" + v + " === true || " + v + " === null)")
    elif al_eq(ty, sym("map")):
        return ("(" + v + " instanceof Map)")
    elif al_eq(ty, sym("fn")):
        return ("(typeof " + v + " === \"function\")")
    else:
        return xar_t18_unsupported(("type pattern " + format_sexp(ty)), lang)

# Keep ordinary Alien symbols named true/false disjoint from BEAM's boolean atoms.
def xar_t18_erl_symbol_spelling(raw: str) -> str:
    prefix = "$alien:sym:"
    if (al_equal(raw, "true") or al_equal(raw, "false") or al_truthy(string_eq_at(raw, 0, prefix))):
        return (prefix + raw)
    else:
        return raw

# Emit BEAM predicates, keeping nil separate from strict symbols and integers.
# local
def xar_t18_erl_kind(ty, v: str) -> str:
    if (ty is None):
        return ("(" + v + " =:= nil orelse " + v + " =:= false)")
    elif (al_eq(ty, sym("i64")) or al_eq(ty, sym("fixnum"))):
        return ("(is_integer(" + v + ") andalso " + v + " >= -(1 bsl 60) andalso " + v + " < (1 bsl 60))")
    elif al_eq(ty, sym("int")):
        return ("is_integer(" + v + ")")
    elif al_eq(ty, sym("f64")):
        return ("is_float(" + v + ")")
    elif al_eq(ty, sym("num")):
        return ("is_number(" + v + ")")
    elif al_eq(ty, sym("sym")):
        return ("(is_atom(" + v + ") andalso " + v + " =/= nil andalso " + v + " =/= false)")
    elif al_eq(ty, sym("bool")):
        return ("(" + v + " =:= nil orelse " + v + " =:= false orelse " + v + " =:= true)")
    elif al_eq(ty, sym("map")):
        return ("is_map(" + v + ")")
    elif al_eq(ty, sym("fn")):
        return ("is_function(" + v + ")")
    elif al_eq(ty, sym("pid")):
        return ("is_pid(" + v + ")")
    else:
        return xar_t18_unsupported(("type pattern " + format_sexp(ty)), "erl")

# Render primitive operations on a dynamic host value, using membership independently of nil.
# local
def xar_t18_dynamic_expr(e, env, stbl, lang: str) -> str:
    h = head(e)
    py = al_equal(lang, "py")
    erl = al_equal(lang, "erl")
    kind = (al_eq(h, sym("__xar_t18_kind")) or al_eq(h, sym("__xar_t18_as")))
    v = xar_t18_render_operand((nth(2, e) if al_truthy(kind) else head(tail(e))), env, stbl, lang)
    if al_eq(h, sym("__xar_t18_failure")):
        if al_truthy(py):
            return "raise_err(\"Match failure\")"
        elif al_truthy(erl):
            return "erlang:error(match_failure)"
        else:
            return "(() => { throw new Error(\"Match failure\"); })()"
    elif al_eq(h, sym("__xar_t18_as")):
        if al_equal(lang, "ts"):
            ty = head(tail(e))
            return ("(" + v + " as " + ("string" if al_eq(ty, sym("str")) else ("number" if al_eq(ty, sym("f64")) else "bigint")) + ")")
        else:
            return v
    elif al_eq(h, sym("__xar_t18_kind")):
        if al_truthy(py):
            return xar_t18_py_kind(head(tail(e)), v)
        elif al_truthy(erl):
            return xar_t18_erl_kind(head(tail(e)), v)
        else:
            return xar_t18_js_kind(head(tail(e)), v, lang)
    elif al_eq(h, sym("__xar_t18_map_size")):
        if al_truthy(py):
            return ("len(" + v + ")")
        elif al_truthy(erl):
            return ("map_size(" + v + ")")
        else:
            return ("BigInt((" + v + ").size)")
    else:
        k = xar_t18_render_operand(nth(2, e), env, stbl, lang)
        if al_eq(h, sym("__xar_t18_map_has")):
            if al_truthy(py):
                return ("(" + k + " in " + v + ")")
            elif al_truthy(erl):
                return ("is_map_key(" + k + ", " + v + ")")
            else:
                return ("(" + v + ").has(" + k + ")")
        elif al_truthy(py):
            return ("(" + v + ").get(" + k + ")")
        elif al_truthy(erl):
            return ("maps:get(" + k + ", " + v + ", nil)")
        else:
            return ("((" + v + ").get(" + k + ") ?? null)")

# Check a nominal constructor using the same tag/header representation as the existing match emitter.
# local
def xar_t18_nominal_expr(e, env, stbl, lang: str) -> str:
    name = str(head(tail(e)))
    v = xar_t18_render_operand(nth(2, e), env, stbl, lang)
    if al_equal(lang, "erl"):
        ak, _bk, member, _mod = xar_resolve_adt_var(name, env, stbl)
        if al_truthy(ak):
            return ("(is_tuple(" + v + ") andalso tuple_size(" + v + ") > 0 andalso element(1, " + v + ") =:= " + xar_erl_adt_tag(member, xar_erl_env_kw(env)) + ")")
        else:
            return ("is_record(" + v + ", " + xar_erl_struct_rec_name(name, env, stbl) + ", " + str(al_wrap((1 + xar_proper_list_len(xar_stbl_get_fields_in(name, env, stbl))))) + ")")
    elif (al_equal(lang, "py") or al_equal(lang, "js") or al_equal(lang, "ts")):
        return xar_pjtr_m_pat_struct_in(name, None, None, v, env, stbl, lang)
    else:
        return xar_t18_unsupported(("nominal type pattern " + name), lang)

# Select a known nominal field only after the enclosing header predicate has succeeded.
# local
def xar_t18_field_expr(e, env, stbl, lang: str) -> str:
    name = str(head(tail(e)))
    v = xar_t18_render_operand(nth(2, e), env, stbl, lang)
    i = nth(3, e)
    fs = xar_stbl_get_fields_in(name, env, stbl)
    if ((not al_truthy(fixnump(i))) or (i < 0) or (i >= xar_proper_list_len(fs))):
        return xar_t18_unsupported(("nominal pattern field of " + name), lang)
    elif al_equal(lang, "erl"):
        return ("element(" + str(al_wrap((i + 2))) + ", " + v + ")")
    elif (al_equal(lang, "py") or al_equal(lang, "js") or al_equal(lang, "ts")):
        f = xar_sanitize_ident(str(nth(i, fs)), lang, xar_stbl_kw(stbl, lang))
        return ("(" + (("(" + v + " as any)") if al_equal(lang, "ts") else v) + ")." + f)
    else:
        return xar_t18_unsupported(("nested nominal pattern " + name), lang)

# Render structural equality directly, avoiding lexical shadowing by source names.
# local
def xar_t18_equal_expr(e, env, stbl, lang: str) -> str:
    a = xar_t18_render_operand(head(tail(e)), env, stbl, lang)
    b = xar_t18_render_operand(nth(2, e), env, stbl, lang)
    if al_equal(lang, "py"):
        return ("(al_equal(" + a + ", " + b + ") is True)")
    elif (al_equal(lang, "js") or al_equal(lang, "ts")):
        return ("(al_equal(" + a + ", " + b + ") === true)")
    elif al_equal(lang, "erl"):
        return ("(" + a + " =:= " + b + ")")
    elif al_equal(lang, "go"):
        if al_truthy(fixnump(nth(2, e))):
            return ("func(v any) bool { switch n := v.(type) { case int64: return n == int64(" + b + "); " + "case int: return int64(n) == int64(" + b + "); case *int64: return n != nil && *n == int64(" + b + "); " + "default: return false } }(" + a + ")")
        else:
            return ("alEqual(" + a + ", " + b + ")")
    elif al_equal(lang, "cpp"):
        return ("al_equal(" + a + ", " + b + ")")
    elif al_equal(lang, "kotlin"):
        return ("((" + a + " as Any?) == (" + b + " as Any?))")
    elif al_equal(lang, "swift"):
        return ("({ (x: Any?, y: Any?) -> Bool in " + "guard let x = x, let y = y else { return x == nil && y == nil }; " + "func integer(_ v: Any) -> Int64? { if type(of: v) == Int64.self { return v as? Int64 }; " + "if type(of: v) == Int.self, let i = v as? Int { return Int64(i) }; return nil }; " + "if let a = integer(x), let b = integer(y) { return a == b }; " + "guard type(of: x) == type(of: y), let a = x as? AnyHashable, let b = y as? AnyHashable " + "else { return false }; return a == b })(" + a + ", " + b + ")")
    elif al_equal(lang, "rust"):
        cls = xar_t18_st_rs_classify(xar_t18_st_rs_infer_op(head(tail(e)), env, stbl), env, stbl)
        if al_eq(al_at(cls, 0), sym("opt")):
            return ("(" + a + ").as_ref().map_or(false, |v| *v == " + b + ")")
        else:
            return ("(" + a + " == " + b + ")")
    else:
        return ("(" + a + " == " + b + ")")

# Compute closedness using native size and host integer counts, not source operators.
# local
def xar_t18_exact_expr(e, env, stbl, lang: str) -> str:
    size = xar_t18_expr(xar_t18_op(sym("__xar_t18_map_size"), head(tail(e))), env, stbl, lang)
    parts = xar_t18_exact_parts(tail(tail(e)), env, stbl, lang, None)
    zero = ("0n" if (al_equal(lang, "js") or al_equal(lang, "ts")) else ("0L" if al_equal(lang, "kotlin") else "0"))
    return ("(" + size + (" =:= " if al_equal(lang, "erl") else (" === " if (al_equal(lang, "js") or al_equal(lang, "ts")) else " == ")) + (zero if (parts is None) else ("(" + string_join(parts, " + ") + ")")) + ")")

# Render one count contribution in the same host integer type as the map size.
# local
def xar_t18_exact_part(x, env, stbl, lang: str) -> str:
    if (al_equal(lang, "go") and pairp(x) and al_eq(head(x), sym("if"))):
        return ("func() int { if " + xar_go_render_cond(head(tail(x)), env, stbl) + " { return 1 }; return 0 }()")
    elif al_equal(lang, "erl"):
        return ("(" + xar_t18_render_operand(x, env, stbl, lang) + ")")
    else:
        return ("(" + xar_t18_render_operand(x, env, stbl, lang) + ")")

# Render the count contributions (each exactly zero or one) in the host numeral convention.
# local
def xar_t18_exact_parts(xs, env, stbl, lang: str, acc):
    if ((xs is None) or mapp(head(xs))):
        return reverse(acc)
    else:
        return xar_t18_exact_parts(tail(xs), env, stbl, lang, cons(xar_t18_exact_part(head(xs), env, stbl, lang), acc))

# Remember source types inherited by generated Go lets so pointer-backed optionals can be unwrapped.
def xar_t18_go_let_type(name, rhs, env, stbl):
    if (symbolp(name) and
        al_truthy(string_eq_at(str(name), 0, "__xar_t18_tmp")) and
        symbolp(rhs) and
        (not (stbl is None))):
        return stbl.get(("__go_ltype_" + xar_go_env_lookup(str(rhs), env, stbl)))
    else:
        return None

# Emit Swift's typed optional projection only for generated bodies that use it.
def xar_t18_swift_prelude(body: str) -> str:
    if al_truthy(xar_str_contains_p(body, "__alienT18Unwrap(")):
        return "private func __alienT18Unwrap<T>(_ value: T?) -> T { value! }\n\n"
    else:
        return ""

# Seed Rust host types for T18 projections, leaving unchanged functions on their existing path.
def xar_t18_rust_fn_types(lang: str, body, bounds, stbl, params):
    if al_equal(lang, "rust"):
        if al_truthy(xar_t18_marker_tree_p(body)):
            return xar_stbl_with_param_tys(map_put(stbl, "__xar_t18_rust_scope", True), params)
        elif al_truthy(bounds):
            return xar_stbl_with_param_tys(stbl, params)
        else:
            return stbl
    else:
        return stbl

# Scope type tracking only to functions containing the lowered syntax.
# local
def xar_t18_marker_tree_p(e) -> bool:
    return (
        (
            al_or(
                xar_t18_marker_p(e),
                lambda: al_or(xar_t18_marker_tree_p(head(e)), lambda: xar_t18_marker_tree_p(tail(e)))
            )
            if (not al_eq(head(e), sym("quote")))
            else None
        )
        if pairp(e)
        else None
    )

# Remove the host nullable wrapper, not the Alien value, once its nonnil test has succeeded.
# local
def xar_t18_nonnil_expr(e, env, stbl, lang: str) -> str:
    arg = head(tail(e))
    v = xar_t18_render_operand(arg, env, stbl, lang)
    if (al_equal(lang, "go") and symbolp(arg) and (not (stbl is None))):
        tgt = stbl.get(("__go_ltype_" + v))
        if (stringp(tgt) and al_truthy(string_eq_at(tgt, 0, "*"))):
            return ("(*" + v + ")")
        else:
            return v
    elif al_equal(lang, "cpp"):
        return ("([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(" + v + ")")
    elif al_equal(lang, "swift"):
        return ("__alienT18Unwrap(" + v + ")")
    elif al_equal(lang, "kotlin"):
        return ("(" + v + "!!)")
    elif al_equal(lang, "rust"):
        c = xar_t18_st_rs_classify(xar_t18_st_rs_infer_op(arg, env, stbl), env, stbl)
        if al_eq(al_at(c, 0), sym("opt")):
            return ("(" + v + ").as_ref().expect(\"non-nil binding\").clone()")
        else:
            return v
    else:
        return v

# Central marker dispatch keeps target expression emitters limited to a single thin arm.
def xar_t18_expr(e, env, stbl, lang: str) -> str:
    if al_eq(head(e), sym("__xar_t18_rs_some")):
        return ("Some(" + xar_t18_render_operand(head(tail(e)), env, stbl, lang) + ")")
    elif al_eq(head(e), sym("__xar_t18_nonnil")):
        return xar_t18_nonnil_expr(e, env, stbl, lang)
    elif al_eq(head(e), sym("__xar_t18_equal")):
        return xar_t18_equal_expr(e, env, stbl, lang)
    elif al_eq(head(e), sym("__xar_t18_exact")):
        return xar_t18_exact_expr(e, env, stbl, lang)
    elif al_eq(head(e), sym("__xar_t18_nominal")):
        return xar_t18_nominal_expr(e, env, stbl, lang)
    elif al_eq(head(e), sym("__xar_t18_field")):
        return xar_t18_field_expr(e, env, stbl, lang)
    elif (al_equal(lang, "py") or al_equal(lang, "js") or al_equal(lang, "ts") or al_equal(lang, "erl")):
        return xar_t18_dynamic_expr(e, env, stbl, lang)
    else:
        return xar_t18_static_expr(e, env, stbl, lang)

# Normalize a type symbol to lowercase with any leading uniqueness sigil stripped, or "nil"/"".
# local
def xar_t18_st_ty_name(ty) -> str:
    if (ty is None):
        return "nil"
    elif symbolp(ty):
        _b, nm = xar_strip_bang(string_downcase(str(ty)))
        return nm
    else:
        return ""

# Expand bare non-refinement type aliases before classifying a kind or narrow target.
# local
def xar_t18_st_resolve_ty(ty, env, stbl):
    if (symbolp(ty) and (not (ty is None)) and (not (stbl is None))):
        return xar_expand_ty_alias(ty, env, stbl, 8)
    else:
        return ty

# Return the canonical stbl key when `ty` names a monomorphic user struct or ADT, else nil.
# local
def xar_t18_st_mono_nominal_key(ty, env, stbl):
    if ((stbl is None) or (not symbolp(ty)) or (ty is None)):
        return None
    else:
        raw = str(ty)
        tmod, mem = xar_resolve_mod_sym(raw, True, env, stbl)
        key = ((tmod + "/" + string_downcase(mem)) if (not (tmod is None)) else string_downcase(raw))
        if (((("__is_struct_" + key) in stbl) or (("__adt_dtag_" + key) in stbl)) and
            (not (("__type_tparams_" + key) in stbl))):
            return key
        else:
            return None

# Map a packed vector Alien type name to its concrete target spelling, or nil if not packed.
# local
def xar_t18_st_packed_vec_type(nm: str, lang: str):
    if al_equal(lang, "go"):
        if al_equal(nm, "i64-vec"):
            return "[]int64"
        elif al_equal(nm, "f64-vec"):
            return "[]float64"
        elif al_equal(nm, "f32-vec"):
            return "[]float32"
        elif al_equal(nm, "i32-vec"):
            return "[]int32"
        elif al_equal(nm, "u8-vec"):
            return "[]uint8"
        else:
            return None
    elif al_equal(lang, "cpp"):
        if al_equal(nm, "i64-vec"):
            return "std::vector<int64_t>"
        elif al_equal(nm, "f64-vec"):
            return "std::vector<double>"
        elif al_equal(nm, "f32-vec"):
            return "std::vector<float>"
        elif al_equal(nm, "i32-vec"):
            return "std::vector<int32_t>"
        elif al_equal(nm, "u8-vec"):
            return "std::vector<uint8_t>"
        else:
            return None
    elif al_equal(lang, "swift"):
        if al_equal(nm, "i64-vec"):
            return "[Int64]"
        elif al_equal(nm, "f64-vec"):
            return "[Double]"
        elif al_equal(nm, "f32-vec"):
            return "[Float]"
        elif al_equal(nm, "i32-vec"):
            return "[Int32]"
        elif al_equal(nm, "u8-vec"):
            return "[UInt8]"
        else:
            return None
    elif al_equal(lang, "kotlin"):
        if al_equal(nm, "i64-vec"):
            return "LongArray"
        elif al_equal(nm, "f64-vec"):
            return "DoubleArray"
        elif al_equal(nm, "f32-vec"):
            return "FloatArray"
        elif al_equal(nm, "i32-vec"):
            return "IntArray"
        elif al_equal(nm, "u8-vec"):
            return "ByteArray"
        else:
            return None
    elif al_equal(lang, "rust"):
        if al_equal(nm, "i64-vec"):
            return "Vec<i64>"
        elif al_equal(nm, "f64-vec"):
            return "Vec<f64>"
        elif al_equal(nm, "f32-vec"):
            return "Vec<f32>"
        elif al_equal(nm, "i32-vec"):
            return "Vec<i32>"
        elif al_equal(nm, "u8-vec"):
            return "Vec<u8>"
        else:
            return None
    else:
        return None

# Look up the static Go local type recorded in `stbl` when `op-expr` is a tracked variable.
# local
def xar_t18_st_go_ltype(op_expr, env, stbl):
    if (symbolp(op_expr) and (not (stbl is None))):
        lt = stbl.get(("__go_ltype_" + xar_go_env_lookup(str(op_expr), env, stbl)))
        if stringp(lt):
            return xar_strip_blk_cmts(lt)
        else:
            return None
    else:
        return None

# Emit a Go `nil` test handling both untyped `any` values and typed pointer optionals `*T`.
# local
def xar_t18_st_go_nil_kind(op_expr, v: str, env, stbl) -> str:
    lt = xar_t18_st_go_ltype(op_expr, env, stbl)
    if (stringp(lt) and (al_len(lt) > 1) and al_num_eq(al_at(lt, 0), 42)):
        if al_equal(lt, "*bool"):
            return ("(" + v + " == nil || !*" + v + ")")
        else:
            return ("(" + v + " == nil)")
    else:
        return ("func(x any) bool { switch p := x.(type) { " + "case nil: return true; case bool: return !p; " + "case *int64: return p == nil; case *int: return p == nil; " + "case *float64: return p == nil; case *string: return p == nil; " + "case *bool: return p == nil || !*p; case *AlSym: return p == nil; " + "case *map[any]any: return p == nil; default: return false } }(" + v + ")")

# Emit a Go host-bool kind guard enforcing strict bool, fix61 range, and distinct `AlSym`.
# local
def xar_t18_st_go_kind(ty0, op_expr, v: str, env, stbl) -> str:
    ty = xar_t18_st_resolve_ty(ty0, env, stbl)
    nm = xar_t18_st_ty_name(ty)
    lt = xar_t18_st_go_ltype(op_expr, env, stbl)
    pv = xar_t18_st_packed_vec_type(nm, "go")
    nom = xar_t18_st_mono_nominal_key(ty, env, stbl)
    if al_equal(nm, "nil"):
        return xar_t18_st_go_nil_kind(op_expr, v, env, stbl)
    elif al_truthy(xar_str_eq2(nm, "i64", "fixnum")):
        return ("func(x any) bool { switch n := x.(type) { " + "case int64: return n >= -(int64(1)<<60) && n < (int64(1)<<60); " + "case int: m := int64(n); return m >= -(int64(1)<<60) && m < (int64(1)<<60); " + "case *int64: return n != nil && *n >= -(int64(1)<<60) && *n < (int64(1)<<60); " + "default: return false } }(" + v + ")")
    elif al_equal(nm, "int"):
        return ("func(x any) bool { switch n := x.(type) { " + "case int64, int: return true; case *int64: return n != nil; default: return false } }(" + v + ")")
    elif al_truthy(xar_str_eq2(nm, "f64", "float")):
        return ("func(x any) bool { switch n := x.(type) { " + "case float64: return true; case *float64: return n != nil; default: return false } }(" + v + ")")
    elif al_truthy(xar_str_eq2(nm, "num", "number")):
        return ("func(x any) bool { switch n := x.(type) { " + "case int64, int, float64: return true; case *int64: return n != nil; " + "case *float64: return n != nil; default: return false } }(" + v + ")")
    elif (al_equal(nm, "str") or al_equal(nm, "string")):
        return ("func(x any) bool { switch s := x.(type) { " + "case string: return true; case *string: return s != nil; default: return false } }(" + v + ")")
    elif al_truthy(xar_str_eq2(nm, "sym", "symbol")):
        return ("func(x any) bool { switch s := x.(type) { " + "case AlSym: return true; case *AlSym: return s != nil; " + "case bool: return s; case *bool: return s != nil && *s; default: return false } }(" + v + ")")
    elif al_truthy(xar_str_eq2(nm, "bool", "boolean")):
        return ("func(x any) bool { switch p := x.(type) { " + "case nil, bool, *bool: return true; " + "case *int64: return p == nil; case *int: return p == nil; " + "case *float64: return p == nil; case *string: return p == nil; " + "case *AlSym: return p == nil; case *map[any]any: return p == nil; " + "default: return false } }(" + v + ")")
    elif al_equal(nm, "map"):
        return xar_t18_st_go_map_kind(lt, v)
    elif al_equal(nm, "pair"):
        return ("func(x any) bool { switch p := x.(type) { " + "case AlPair: return true; case *AlPair: return p != nil; default: return false } }(" + v + ")")
    elif (not (pv is None)):
        return ("func(x any) bool { _, ok := x.(" + pv + "); return ok }(" + v + ")")
    elif (not (nom is None)):
        tn = xar_go_lookup_pascal(str(ty), env, stbl, xar_go_stbl_kw(stbl))
        return ("func(x any) bool { switch p := x.(type) { case " + tn + ": return true; case *" + tn + ": return p != nil; default: return false } }(" + v + ")")
    else:
        return xar_t18_unsupported(("type pattern " + format_sexp(ty0)), "go")

# Emit a Go narrowing conversion after a successful type guard, unwrapping pointer optionals.
# local
def xar_t18_st_go_as(ty0, v: str, env, stbl) -> str:
    ty = xar_t18_st_resolve_ty(ty0, env, stbl)
    nm = xar_t18_st_ty_name(ty)
    pv = xar_t18_st_packed_vec_type(nm, "go")
    nom = xar_t18_st_mono_nominal_key(ty, env, stbl)
    if (al_equal(nm, "i64") or al_equal(nm, "fixnum") or al_equal(nm, "int")):
        return ("alNarrow[int64](" + v + ")")
    elif al_truthy(xar_str_eq2(nm, "f64", "float")):
        return ("func(x any) float64 { if p, ok := x.(*float64); ok && p != nil { return *p }; return x.(float64) }(" + v + ")")
    elif (al_equal(nm, "str") or al_equal(nm, "string") or al_equal(nm, "slice")):
        return ("func(x any) string { if p, ok := x.(*string); ok && p != nil { return *p }; return x.(string) }(" + v + ")")
    elif al_truthy(xar_str_eq2(nm, "bool", "boolean")):
        return ("func(x any) bool { switch b := x.(type) { case bool: return b; case *bool: return b != nil && *b; default: return false } }(" + v + ")")
    elif al_truthy(xar_str_eq2(nm, "sym", "symbol")):
        return ("func(x any) AlSym { switch s := x.(type) { case AlSym: return s; case *AlSym: if s != nil { return *s }; case bool: if s { return alSym(\"t\") } }; return x.(AlSym) }(" + v + ")")
    elif (al_equal(nm, "map") or al_truthy(xar_t15_record_p(ty))):
        return ("func(x any) map[any]any { if p, ok := x.(*map[any]any); ok && p != nil { return *p }; return x.(map[any]any) }(" + v + ")")
    elif (al_equal(nm, "num") or al_equal(nm, "number") or al_equal(nm, "any") or al_equal(nm, "val")):
        return ("any(" + v + ")")
    elif al_equal(nm, "nil"):
        return "nil"
    elif al_equal(nm, "pair"):
        return ("func(x any) AlPair { if p, ok := x.(*AlPair); ok && p != nil { return *p }; return x.(AlPair) }(" + v + ")")
    elif (not (pv is None)):
        return ("func(x any) " + pv + " { return x.(" + pv + ") }(" + v + ")")
    elif (not (nom is None)):
        tn = xar_go_lookup_pascal(str(ty), env, stbl, xar_go_stbl_kw(stbl))
        return ("func(x any) " + tn + " { if p, ok := x.(*" + tn + "); ok && p != nil { return *p }; return x.(" + tn + ") }(" + v + ")")
    else:
        return xar_t18_unsupported(("type narrow " + format_sexp(ty0)), "go")

# Emit a Go map-kind guard handling `map[any]any`, `map[AlSym]any`, pointer optionals, and typed maps.
# local
def xar_t18_st_go_map_kind(lt: Any, v: str) -> str:
    if (stringp(lt) and al_truthy(string_eq_at(lt, 0, "map["))):
        return ("(" + v + " != nil)")
    else:
        return ("func(x any) bool { switch m := x.(type) { " + "case map[any]any: return m != nil; " + "case *map[any]any: return m != nil && *m != nil; " + "case map[AlSym]any: return m != nil; " + "case *map[AlSym]any: return m != nil && *m != nil; " + "default: return false } }(" + v + ")")

# True when a Go local type string is a typed map whose key type accepts `AlSym` (`map[AlSym]...`).
# local
def xar_t18_st_go_alsym_map_p(lt) -> bool:
    return (string_eq_at(lt, 0, "map[AlSym]") if stringp(lt) else None)

# True when a Go local type string is a typed map with a non-`any`, non-`AlSym` key type.
# local
def xar_t18_st_go_other_map_p(lt) -> bool:
    return (
        (
            (
                al_bool((not al_truthy(string_eq_at(lt, 0, "map[any]")))) and
                al_bool((not al_truthy(string_eq_at(lt, 0, "map[AlSym]"))))
            )
            if al_truthy(string_eq_at(lt, 0, "map["))
            else None
        )
        if stringp(lt)
        else None
    )

# Dispatch all Wave-T18 internal markers for Go.
# local
def xar_t18_st_go_expr(expr, env, stbl) -> str:
    h = head(expr)
    if al_eq(h, sym("__xar_t18_failure")):
        return "func() any { panic(\"Match failure\") }()"
    elif al_eq(h, sym("__xar_t18_kind")):
        return xar_t18_st_go_kind(head(tail(expr)), nth(2, expr), xar_t18_render_operand(nth(2, expr), env, stbl, "go"), env, stbl)
    elif al_eq(h, sym("__xar_t18_as")):
        return xar_t18_st_go_as(head(tail(expr)), xar_t18_render_operand(nth(2, expr), env, stbl, "go"), env, stbl)
    elif al_eq(h, sym("__xar_t18_map_has")):
        mop = head(tail(expr))
        lt = xar_t18_st_go_ltype(mop, env, stbl)
        m = xar_t18_render_operand(mop, env, stbl, "go")
        k = xar_t18_render_operand(nth(2, expr), env, stbl, "go")
        if al_truthy(xar_t18_st_go_alsym_map_p(lt)):
            return ("func() bool { if " + m + " == nil { return false }; _, ok := " + m + "[" + k + "]; return ok }()")
        elif al_truthy(xar_t18_st_go_other_map_p(lt)):
            return "false"
        else:
            return ("func(m any, k any) bool { switch mp := m.(type) { " + "case map[any]any: _, ok := mp[k]; return ok; " + "case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; " + "case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; " + "case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; " + "default: return false } }(" + m + ", " + k + ")")
    elif al_eq(h, sym("__xar_t18_map_get")):
        mop = head(tail(expr))
        lt = xar_t18_st_go_ltype(mop, env, stbl)
        m = xar_t18_render_operand(mop, env, stbl, "go")
        k = xar_t18_render_operand(nth(2, expr), env, stbl, "go")
        if al_truthy(xar_t18_st_go_alsym_map_p(lt)):
            return ("func() any { if " + m + " == nil { return nil }; v, ok := " + m + "[" + k + "]; if !ok { return nil }; return v }()")
        elif al_truthy(xar_t18_st_go_other_map_p(lt)):
            return "nil"
        else:
            return ("func(m any, k any) any { switch mp := m.(type) { " + "case map[any]any: return mp[k]; " + "case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; " + "case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; " + "case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; " + "default: return nil } }(" + m + ", " + k + ")")
    elif al_eq(h, sym("__xar_t18_map_size")):
        mop = head(tail(expr))
        lt = xar_t18_st_go_ltype(mop, env, stbl)
        m = xar_t18_render_operand(mop, env, stbl, "go")
        if (stringp(lt) and al_truthy(string_eq_at(lt, 0, "map["))):
            return ("func() int { if " + m + " == nil { return -1 }; return len(" + m + ") }()")
        else:
            return ("func(m any) int { switch mp := m.(type) { " + "case map[any]any: return len(mp); " + "case *map[any]any: if mp == nil || *mp == nil { return -1 }; return len(*mp); " + "case map[AlSym]any: return len(mp); " + "case *map[AlSym]any: if mp == nil || *mp == nil { return -1 }; return len(*mp); " + "default: return -1 } }(" + m + ")")
    else:
        return xar_t18_unsupported(("marker " + format_sexp(h)), "go")

# Emit a C++20 host-bool kind guard handling `AlVal`, `std::optional`, and concrete types cleanly.
# local
def xar_t18_st_cpp_kind(ty0, v: str, env, stbl) -> str:
    ty = xar_t18_st_resolve_ty(ty0, env, stbl)
    nm = xar_t18_st_ty_name(ty)
    pv = xar_t18_st_packed_vec_type(nm, "cpp")
    nom = xar_t18_st_mono_nominal_key(ty, env, stbl)
    if al_equal(nm, "nil"):
        return ("al_is_null(" + v + ")")
    elif al_truthy(xar_str_eq2(nm, "i64", "fixnum")):
        return ("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; " + "if constexpr (std::is_integral_v<_D> && !std::is_same_v<_D, bool>) { " + "const int64_t _n = static_cast<int64_t>(_x); return _n >= -(int64_t{1} << 60) && _n < (int64_t{1} << 60); } " + "else if constexpr (std::is_same_v<_D, AlVal>) { " + "return _x.is_int() && _x.iv >= -(int64_t{1} << 60) && _x.iv < (int64_t{1} << 60); } " + "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; " + "const AlVal _v(*_x); return _v.is_int() && _v.iv >= -(int64_t{1} << 60) && _v.iv < (int64_t{1} << 60); } " + "else { (void)_x; return false; } }(" + v + "))")
    elif al_equal(nm, "int"):
        return ("al_is_int(" + v + ")")
    elif al_truthy(xar_str_eq2(nm, "f64", "float")):
        return ("al_is_f64(" + v + ")")
    elif al_truthy(xar_str_eq2(nm, "num", "number")):
        return ("([&](const auto& _x) -> bool { return al_is_int(_x) || al_is_f64(_x); }(" + v + "))")
    elif (al_equal(nm, "str") or al_equal(nm, "string")):
        return ("al_is_str(" + v + ")")
    elif al_truthy(xar_str_eq2(nm, "sym", "symbol")):
        return ("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; " + "if constexpr (std::is_same_v<_D, bool>) return _x; " + "else if constexpr (std::is_same_v<_D, AlVal>) return _x.is_sym() || _x.kind == AlVal::Kind::Bool; " + "else if constexpr (requires { _x.name; requires std::is_same_v<std::decay_t<decltype(_x.name)>, std::string>; }) { (void)_x; return true; } " + "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; " + "const AlVal _v(*_x); return _v.is_sym() || _v.kind == AlVal::Kind::Bool; } " + "else { (void)_x; return false; } }(" + v + "))")
    elif al_truthy(xar_str_eq2(nm, "bool", "boolean")):
        return ("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; " + "if constexpr (std::is_same_v<_D, bool> || std::is_same_v<_D, std::nullptr_t>) { (void)_x; return true; } " + "else if constexpr (std::is_same_v<_D, AlVal>) return _x.kind == AlVal::Kind::Nil || _x.kind == AlVal::Kind::Bool; " + "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return true; " + "const AlVal _v(*_x); return _v.kind == AlVal::Kind::Nil || _v.kind == AlVal::Kind::Bool; } " + "else { (void)_x; return false; } }(" + v + "))")
    elif al_equal(nm, "map"):
        return ("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; " + "if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } " + "else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; " + "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; " + "using _E = std::decay_t<decltype(*_x)>; " + "if constexpr (requires { typename _E::mapped_type; }) return true; " + "else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; " + "else return false; } " + "else { (void)_x; return false; } }(" + v + "))")
    elif al_equal(nm, "pair"):
        return ("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; " + "if constexpr (std::is_same_v<_D, AlPair> || requires { _x.first; _x.second; }) { (void)_x; return true; } " + "else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlPair>() != nullptr; " + "else if constexpr (requires { _x.has_value(); *_x; }) return _x.has_value() && al_is_pair(*_x); " + "else { (void)_x; return false; } }(" + v + "))")
    elif (not (pv is None)):
        return ("([&](const auto& _x) -> bool { if constexpr (requires { _x.has_value(); *_x; }) return _x.has_value() && al_is<" + pv + ">(*_x); else return al_is<" + pv + ">(_x); }(" + v + "))")
    elif (not (nom is None)):
        tn = xar_cpp_lookup_pascal(str(ty), env, stbl, xar_cpp_stbl_kw(stbl))
        return ("([&](const auto& _x) -> bool { if constexpr (requires { _x.has_value(); *_x; }) return _x.has_value() && al_is<" + tn + ">(*_x); else return al_is<" + tn + ">(_x); }(" + v + "))")
    else:
        return xar_t18_unsupported(("type pattern " + format_sexp(ty0)), "cpp")

# Emit a C++20 narrowing conversion through `al_narrow<T>`, keeping `AlSym` handling for `true`.
# local
def xar_t18_st_cpp_as(ty0, v: str, env, stbl) -> str:
    ty = xar_t18_st_resolve_ty(ty0, env, stbl)
    nm = xar_t18_st_ty_name(ty)
    pv = xar_t18_st_packed_vec_type(nm, "cpp")
    nom = xar_t18_st_mono_nominal_key(ty, env, stbl)
    if (al_equal(nm, "i64") or al_equal(nm, "fixnum") or al_equal(nm, "int")):
        return ("al_narrow<int64_t>(" + v + ")")
    elif al_truthy(xar_str_eq2(nm, "f64", "float")):
        return ("al_narrow<double>(" + v + ")")
    elif (al_equal(nm, "str") or al_equal(nm, "string") or al_equal(nm, "slice")):
        return ("al_narrow<std::string>(" + v + ")")
    elif al_truthy(xar_str_eq2(nm, "bool", "boolean")):
        return ("al_narrow<bool>(" + v + ")")
    elif al_truthy(xar_str_eq2(nm, "sym", "symbol")):
        return ("([&](const auto& _x) -> AlSym { using _D = std::decay_t<decltype(_x)>; " + "if constexpr (std::is_same_v<_D, bool>) return al_sym(_x ? \"t\" : \"nil\"); " + "else if constexpr (std::is_same_v<_D, AlVal>) return _x.kind == AlVal::Kind::Bool ? al_sym(\"t\") : AlSym{_x.sv}; " + "else return al_narrow<AlSym>(_x); }(" + v + "))")
    elif (al_equal(nm, "map") or al_truthy(xar_t15_record_p(ty))):
        return ("al_narrow<AlMap>(" + v + ")")
    elif (al_equal(nm, "num") or al_equal(nm, "number") or al_equal(nm, "any") or al_equal(nm, "val")):
        return ("AlVal(" + v + ")")
    elif al_equal(nm, "nil"):
        return "nullptr"
    elif al_equal(nm, "pair"):
        return ("al_narrow<AlPair>(" + v + ")")
    elif (not (pv is None)):
        return ("al_narrow<" + pv + ">(" + v + ")")
    elif (not (nom is None)):
        return ("al_narrow<" + xar_cpp_lookup_pascal(str(ty), env, stbl, xar_cpp_stbl_kw(stbl)) + ">(" + v + ")")
    else:
        return xar_t18_unsupported(("type narrow " + format_sexp(ty0)), "cpp")

# Dispatch all Wave-T18 internal markers for C++20.
# local
def xar_t18_st_cpp_expr(expr, env, stbl) -> str:
    h = head(expr)
    if al_eq(h, sym("__xar_t18_failure")):
        return "al_error(\"Match failure\")"
    elif al_eq(h, sym("__xar_t18_kind")):
        return xar_t18_st_cpp_kind(head(tail(expr)), xar_t18_render_operand(nth(2, expr), env, stbl, "cpp"), env, stbl)
    elif al_eq(h, sym("__xar_t18_as")):
        return xar_t18_st_cpp_as(head(tail(expr)), xar_t18_render_operand(nth(2, expr), env, stbl, "cpp"), env, stbl)
    elif al_eq(h, sym("__xar_t18_map_has")):
        m = xar_t18_render_operand(head(tail(expr)), env, stbl, "cpp")
        k = xar_t18_render_operand(nth(2, expr), env, stbl, "cpp")
        return ("([&](const auto& _m, const auto& _k) -> bool { " + "if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); " + "else return al_has(_m, _k); }(" + m + ", " + k + "))")
    elif al_eq(h, sym("__xar_t18_map_get")):
        m = xar_t18_render_operand(head(tail(expr)), env, stbl, "cpp")
        k = xar_t18_render_operand(nth(2, expr), env, stbl, "cpp")
        return ("([&](const auto& _m, const auto& _k) -> AlVal { " + "if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; " + "else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(" + m + ", " + k + "))")
    elif al_eq(h, sym("__xar_t18_map_size")):
        m = xar_t18_render_operand(head(tail(expr)), env, stbl, "cpp")
        return ("([&](const auto& _m) -> int64_t { using _D = std::decay_t<decltype(_m)>; " + "if constexpr (requires { typename _D::mapped_type; _m.size(); }) return static_cast<int64_t>(_m.size()); " + "else if constexpr (std::is_same_v<_D, AlVal>) { if (const auto* _mp = _m.template try_as<AlMap>()) return static_cast<int64_t>(_mp->size()); return -1; } " + "else if constexpr (requires { _m.has_value(); *_m; }) { if (!_m.has_value()) return -1; " + "using _E = std::decay_t<decltype(*_m)>; " + "if constexpr (requires { typename _E::mapped_type; _m->size(); }) return static_cast<int64_t>(_m->size()); " + "else if constexpr (std::is_same_v<_E, AlVal>) { if (const auto* _mp = _m->template try_as<AlMap>()) return static_cast<int64_t>(_mp->size()); return -1; } " + "else return -1; } else { (void)_m; return -1; } }(" + m + "))")
    else:
        return xar_t18_unsupported(("marker " + format_sexp(h)), "cpp")

# Emit a Swift host-Bool kind guard; fails closed on `sym` since Swift erases symbols to `String`.
# local
def xar_t18_st_sw_kind(ty0, v: str, env, stbl) -> str:
    ty = xar_t18_st_resolve_ty(ty0, env, stbl)
    nm = xar_t18_st_ty_name(ty)
    pv = xar_t18_st_packed_vec_type(nm, "swift")
    nom = xar_t18_st_mono_nominal_key(ty, env, stbl)
    if al_equal(nm, "nil"):
        return ("({ (_ x: Any?) -> Bool in guard let v = x else { return true }; " + "if let b = v as? Bool { return !b }; " + "if case Optional<Any>.none = v { return true }; return false }(" + v + "))")
    elif al_truthy(xar_str_eq2(nm, "i64", "fixnum")):
        return ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; " + "if let n = v as? Int64 { return n >= -(Int64(1) << 60) && n < (Int64(1) << 60) }; " + "if let n = v as? Int { let m = Int64(n); return m >= -(Int64(1) << 60) && m < (Int64(1) << 60) }; " + "return false }(" + v + "))")
    elif al_equal(nm, "int"):
        return ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return (v is Int64) || (v is Int) }(" + v + "))")
    elif al_truthy(xar_str_eq2(nm, "f64", "float")):
        return ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is Double }(" + v + "))")
    elif al_truthy(xar_str_eq2(nm, "num", "number")):
        return ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return (v is Int64) || (v is Int) || (v is Double) }(" + v + "))")
    elif (al_equal(nm, "str") or al_equal(nm, "string") or al_equal(nm, "slice")):
        return ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is String }(" + v + "))")
    elif al_truthy(xar_str_eq2(nm, "bool", "boolean")):
        return ("({ (_ x: Any?) -> Bool in guard let v = x else { return true }; " + "if v is Bool { return true }; if case Optional<Any>.none = v { return true }; return false }(" + v + "))")
    elif al_equal(nm, "map"):
        return ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is [AnyHashable: Any] }(" + v + "))")
    elif (not (pv is None)):
        return ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is " + pv + " }(" + v + "))")
    elif (not (nom is None)):
        tn = xar_sw_lookup_pascal(str(ty), env, stbl, xar_sw_stbl_kw(stbl))
        return ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is " + tn + " }(" + v + "))")
    else:
        return xar_t18_unsupported(("type pattern " + format_sexp(ty0)), "swift")

# Emit a Swift narrowing conversion that accepts both `Any`/`T` and `Any?`/`T?` without cast warnings.
# local
def xar_t18_st_sw_as(ty0, v: str, env, stbl) -> str:
    ty = xar_t18_st_resolve_ty(ty0, env, stbl)
    nm = xar_t18_st_ty_name(ty)
    pv = xar_t18_st_packed_vec_type(nm, "swift")
    nom = xar_t18_st_mono_nominal_key(ty, env, stbl)
    if al_truthy(xar_str_eq2(nm, "i64", "fixnum")):
        return ("({ (_ x: Any?) -> Int64 in if let n = x as? Int64 { return n }; " + "if let n = x as? Int { return Int64(n) }; fatalError(\"Match narrow failed\") }(" + v + "))")
    elif al_equal(nm, "int"):
        return ("({ (_ x: Any?) -> Int in if let n = x as? Int { return n }; " + "if let n = x as? Int64 { return Int(n) }; fatalError(\"Match narrow failed\") }(" + v + "))")
    elif al_truthy(xar_str_eq2(nm, "f64", "float")):
        return ("({ (_ x: Any?) -> Double in x as! Double }(" + v + "))")
    elif (al_equal(nm, "str") or al_equal(nm, "string") or al_equal(nm, "slice")):
        return ("({ (_ x: Any?) -> String in x as! String }(" + v + "))")
    elif al_truthy(xar_str_eq2(nm, "bool", "boolean")):
        return ("({ (_ x: Any?) -> Bool in (x as? Bool) ?? false }(" + v + "))")
    elif (al_equal(nm, "map") or al_truthy(xar_t15_record_p(ty))):
        return ("({ (_ x: Any?) -> [AnyHashable: Any] in x as! [AnyHashable: Any] }(" + v + "))")
    elif (al_equal(nm, "num") or al_equal(nm, "number") or al_equal(nm, "any") or al_equal(nm, "val")):
        return ("(" + v + ")")
    elif al_equal(nm, "nil"):
        return "nil"
    elif (not (pv is None)):
        return ("({ (_ x: Any?) -> " + pv + " in x as! " + pv + " }(" + v + "))")
    elif (not (nom is None)):
        tn = xar_sw_lookup_pascal(str(ty), env, stbl, xar_sw_stbl_kw(stbl))
        return ("({ (_ x: Any?) -> " + tn + " in x as! " + tn + " }(" + v + "))")
    else:
        return xar_t18_unsupported(("type narrow " + format_sexp(ty0)), "swift")

# Dispatch all Wave-T18 internal markers for Swift, unwrapping boxed `Optional<Any>.none` on reads.
# local
def xar_t18_st_sw_expr(expr, env, stbl) -> str:
    h = head(expr)
    if al_eq(h, sym("__xar_t18_failure")):
        return "fatalError(\"Match failure\")"
    elif al_eq(h, sym("__xar_t18_kind")):
        return xar_t18_st_sw_kind(head(tail(expr)), xar_t18_render_operand(nth(2, expr), env, stbl, "swift"), env, stbl)
    elif al_eq(h, sym("__xar_t18_as")):
        return xar_t18_st_sw_as(head(tail(expr)), xar_t18_render_operand(nth(2, expr), env, stbl, "swift"), env, stbl)
    elif al_eq(h, sym("__xar_t18_sym_kind")):
        v = xar_t18_render_operand(head(tail(expr)), env, stbl, "swift")
        return ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; " + "if v is String { return true }; if let b = v as? Bool { return b }; return false }(" + v + "))")
    elif al_eq(h, sym("__xar_t18_sym_as")):
        v = xar_t18_render_operand(head(tail(expr)), env, stbl, "swift")
        return ("({ (_ x: Any?) -> String in if let s = x as? String { return s }; " + "if let b = x as? Bool, b { return \"t\" }; fatalError(\"Match narrow failed\") }(" + v + "))")
    elif al_eq(h, sym("__xar_t18_map_has")):
        m = xar_t18_render_operand(head(tail(expr)), env, stbl, "swift")
        k = xar_t18_render_operand(nth(2, expr), env, stbl, "swift")
        return ("({ (_ m: Any?, _ k: AnyHashable) -> Bool in " + "guard let d = m as? [AnyHashable: Any] else { return false }; " + "return d.index(forKey: k) != nil }(" + m + ", " + k + "))")
    elif al_eq(h, sym("__xar_t18_map_get")):
        m = xar_t18_render_operand(head(tail(expr)), env, stbl, "swift")
        k = xar_t18_render_operand(nth(2, expr), env, stbl, "swift")
        return ("({ (_ m: Any?, _ k: AnyHashable) -> Any? in " + "guard let d = m as? [AnyHashable: Any], let v = d[k] else { return nil }; " + "if case Optional<Any>.none = v { return nil }; return v }(" + m + ", " + k + "))")
    elif al_eq(h, sym("__xar_t18_map_size")):
        m = xar_t18_render_operand(head(tail(expr)), env, stbl, "swift")
        return ("({ (_ m: Any?) -> Int64 in " + "guard let d = m as? [AnyHashable: Any] else { return -1 }; " + "return Int64(d.count) }(" + m + "))")
    else:
        return xar_t18_unsupported(("marker " + format_sexp(h)), "swift")

# Emit a Kotlin host-Boolean kind guard; fails closed on `sym` since Kotlin erases symbols to `String`.
# local
def xar_t18_st_kt_kind(ty0, v: str, env, stbl) -> str:
    ty = xar_t18_st_resolve_ty(ty0, env, stbl)
    nm = xar_t18_st_ty_name(ty)
    pv = xar_t18_st_packed_vec_type(nm, "kotlin")
    nom = xar_t18_st_mono_nominal_key(ty, env, stbl)
    if al_equal(nm, "nil"):
        return ("((" + v + " as Any?).let { _x -> _x == null || _x == false })")
    elif al_truthy(xar_str_eq2(nm, "i64", "fixnum")):
        return ("((" + v + " as Any?).let { _x -> when (_x) { " + "is Long -> _x >= -(1L shl 60) && _x < (1L shl 60); " + "is Int -> true; else -> false } })")
    elif al_equal(nm, "int"):
        return ("((" + v + " as Any?).let { _x -> _x is Long || _x is Int || _x is java.math.BigInteger })")
    elif al_truthy(xar_str_eq2(nm, "f64", "float")):
        return ("((" + v + " as Any?) is Double)")
    elif al_truthy(xar_str_eq2(nm, "num", "number")):
        return ("((" + v + " as Any?).let { _x -> _x is Long || _x is Int || _x is java.math.BigInteger || _x is Double })")
    elif (al_equal(nm, "str") or al_equal(nm, "string") or al_equal(nm, "slice")):
        return ("((" + v + " as Any?) is String)")
    elif al_truthy(xar_str_eq2(nm, "bool", "boolean")):
        return ("((" + v + " as Any?).let { _x -> _x == null || _x is Boolean })")
    elif al_equal(nm, "map"):
        return ("((" + v + " as Any?) is Map<*, *>)")
    elif al_equal(nm, "pair"):
        return ("((" + v + " as Any?) is Pair<*, *>)")
    elif al_equal(nm, "fn"):
        return ("((" + v + " as Any?) is Function<*>)")
    elif (not (pv is None)):
        return ("((" + v + " as Any?) is " + pv + ")")
    elif (not (nom is None)):
        return ("((" + v + " as Any?) is " + xar_kt_lookup_pascal(str(ty), env, stbl, xar_kt_stbl_kw(stbl)) + ")")
    else:
        return xar_t18_unsupported(("type pattern " + format_sexp(ty0)), "kotlin")

# Emit a Kotlin narrowing cast after a successful type guard, widening `Int` to `Long` when needed.
# local
def xar_t18_st_kt_as(ty0, v: str, env, stbl) -> str:
    ty = xar_t18_st_resolve_ty(ty0, env, stbl)
    nm = xar_t18_st_ty_name(ty)
    pv = xar_t18_st_packed_vec_type(nm, "kotlin")
    nom = xar_t18_st_mono_nominal_key(ty, env, stbl)
    if (al_equal(nm, "i64") or al_equal(nm, "fixnum") or al_equal(nm, "int")):
        return ("((" + v + " as Any?).let { _x -> when (_x) { is Long -> _x; is Int -> _x.toLong(); else -> _x as Long } })")
    elif al_truthy(xar_str_eq2(nm, "f64", "float")):
        return ("((" + v + " as Any?) as Double)")
    elif (al_equal(nm, "str") or al_equal(nm, "string") or al_equal(nm, "slice")):
        return ("((" + v + " as Any?) as String)")
    elif al_truthy(xar_str_eq2(nm, "bool", "boolean")):
        return ("((" + v + " as Any?).let { _x -> (_x as? Boolean) ?: false })")
    elif (al_equal(nm, "map") or al_truthy(xar_t15_record_p(ty))):
        return ("((" + v + " as Any?) as Map<Any?, Any?>)")
    elif (al_equal(nm, "num") or al_equal(nm, "number") or al_equal(nm, "any") or al_equal(nm, "val")):
        return ("(" + v + " as Any?)")
    elif al_equal(nm, "nil"):
        return "null"
    elif al_equal(nm, "pair"):
        return ("((" + v + " as Any?) as Pair<Any?, Any?>)")
    elif (not (pv is None)):
        return ("((" + v + " as Any?) as " + pv + ")")
    elif (not (nom is None)):
        return ("((" + v + " as Any?) as " + xar_kt_lookup_pascal(str(ty), env, stbl, xar_kt_stbl_kw(stbl)) + ")")
    else:
        return xar_t18_unsupported(("type narrow " + format_sexp(ty0)), "kotlin")

# Dispatch all Wave-T18 internal markers for Kotlin.
# local
def xar_t18_st_kt_expr(expr, env, stbl) -> str:
    h = head(expr)
    if al_eq(h, sym("__xar_t18_failure")):
        return "error(\"Match failure\")"
    elif al_eq(h, sym("__xar_t18_kind")):
        return xar_t18_st_kt_kind(head(tail(expr)), xar_t18_render_operand(nth(2, expr), env, stbl, "kotlin"), env, stbl)
    elif al_eq(h, sym("__xar_t18_as")):
        return xar_t18_st_kt_as(head(tail(expr)), xar_t18_render_operand(nth(2, expr), env, stbl, "kotlin"), env, stbl)
    elif al_eq(h, sym("__xar_t18_sym_kind")):
        v = xar_t18_render_operand(head(tail(expr)), env, stbl, "kotlin")
        return ("((" + v + " as Any?).let { _x -> _x is String || _x == true })")
    elif al_eq(h, sym("__xar_t18_sym_as")):
        v = xar_t18_render_operand(head(tail(expr)), env, stbl, "kotlin")
        return ("((" + v + " as Any?).let { _x -> when (_x) { is String -> _x; true -> \"t\"; else -> _x as String } })")
    elif al_eq(h, sym("__xar_t18_map_has")):
        m = xar_t18_render_operand(head(tail(expr)), env, stbl, "kotlin")
        k = xar_t18_render_operand(nth(2, expr), env, stbl, "kotlin")
        return ("((" + m + " as Any?).let { _m -> _m is Map<*, *> && _m.containsKey(" + k + ") })")
    elif al_eq(h, sym("__xar_t18_map_get")):
        m = xar_t18_render_operand(head(tail(expr)), env, stbl, "kotlin")
        k = xar_t18_render_operand(nth(2, expr), env, stbl, "kotlin")
        return ("((" + m + " as Any?).let { _m -> if (_m is Map<*, *>) _m[" + k + "] else null })")
    elif al_eq(h, sym("__xar_t18_map_size")):
        m = xar_t18_render_operand(head(tail(expr)), env, stbl, "kotlin")
        return ("((" + m + " as Any?).let { _m -> if (_m is Map<*, *>) _m.size.toLong() else -1L })")
    else:
        return xar_t18_unsupported(("marker " + format_sexp(h)), "kotlin")

# True when every alternative of a flattened `(or ...)` union resolves to a structural record.
# local
def xar_t18_st_rs_all_records_p(ms, env, stbl) -> bool:
    if (ms is None):
        return True
    elif al_truthy(xar_t15_record_p(xar_t18_st_resolve_ty(head(ms), env, stbl))):
        return xar_t18_st_rs_all_records_p(tail(ms), env, stbl)
    else:
        return None

# Infer the raw Alien type of an operand expression in Rust, looking through T18 internal wrappers.
# local
def xar_t18_st_rs_infer_op(op_expr, env, stbl):
    if (pairp(op_expr) and al_eq(head(op_expr), sym("__xar_t18_nonnil"))):
        raw = xar_t18_st_rs_infer_op(head(tail(op_expr)), env, stbl)
        cls = xar_t18_st_rs_classify(raw, env, stbl)
        if al_eq(al_at(cls, 0), sym("opt")):
            return al_at(cls, 1)
        else:
            return raw
    elif (pairp(op_expr) and al_eq(head(op_expr), sym("__xar_t18_as"))):
        return head(tail(op_expr))
    elif (pairp(op_expr) and
        (al_eq(head(op_expr), sym("__xar_t18_map_get")) or
            al_eq(head(op_expr), sym("__xar_t18_map_get_req")))):
        mc0 = xar_t18_st_rs_classify(xar_t18_st_rs_infer_op(head(tail(op_expr)), env, stbl), env, stbl)
        mc = (xar_t18_st_rs_classify(al_at(mc0, 1), env, stbl) if al_eq(al_at(mc0, 0), sym("opt")) else mc0)
        vty = al_at(mc, 1)
        if (not al_eq(al_at(mc, 0), sym("hmap"))):
            return sym("any")
        elif (al_eq(head(op_expr), sym("__xar_t18_map_get_req")) or
            al_truthy(xar_ty_opt_p(xar_canon_or_nil_ty(vty)))):
            return vty
        else:
            return [sym("?"), vty]
    else:
        return xar_infer_arg_ty(op_expr, stbl)

# Classify a resolved Alien type into `(vec tag detail)` describing its concrete Rust representation.
# local
def xar_t18_st_rs_classify(raw_ty, env, stbl) -> list[Any]:
    ty = xar_canon_or_nil_ty(xar_t18_st_resolve_ty(raw_ty, env, stbl))
    if (ty is None):
        return [sym("dyn"), None]
    elif al_truthy(xar_t15_record_p(ty)):
        return [sym("umap"), None]
    elif symbolp(ty):
        nm = xar_t18_st_ty_name(ty)
        nom = xar_t18_st_mono_nominal_key(ty, env, stbl)
        if al_truthy(xar_str_eq2(nm, "i64", "fixnum")):
            return [sym("i64"), None]
        elif al_equal(nm, "int"):
            return [sym("int"), None]
        elif al_truthy(xar_str_eq2(nm, "f64", "float")):
            return [sym("f64"), None]
        elif al_truthy(xar_str_eq2(nm, "num", "number")):
            return [sym("num"), None]
        elif al_truthy(xar_str_eq2(nm, "bool", "boolean")):
            return [sym("bool"), None]
        elif (al_equal(nm, "str") or al_equal(nm, "string") or al_equal(nm, "slice")):
            return [sym("str"), None]
        elif al_truthy(xar_str_eq2(nm, "sym", "symbol")):
            return [sym("sym"), None]
        elif al_equal(nm, "map"):
            return [sym("umap"), None]
        elif (not (xar_t18_st_packed_vec_type(nm, "rust") is None)):
            return [sym("pvec"), nm]
        elif (not (nom is None)):
            return [sym("nom"), nom]
        else:
            return [sym("dyn"), None]
    elif (pairp(ty) and symbolp(head(ty))):
        _b, hn = xar_strip_bang(string_downcase(str(head(ty))))
        if (al_equal(hn, "?") and pairp(tail(ty))):
            return [sym("opt"), head(tail(ty))]
        elif al_equal(hn, "map"):
            vt = (nth(2, ty) if (pairp(tail(ty)) and pairp(tail(tail(ty)))) else sym("any"))
            vc = xar_t18_st_rs_classify(vt, env, stbl)
            if al_eq(al_at(vc, 0), sym("dyn")):
                return [sym("umap"), None]
            else:
                return [sym("hmap"), vt]
        elif (al_equal(hn, "or") and
            pairp(tail(ty)) and
            al_truthy(xar_t18_st_rs_all_records_p(xar_flatten_or_args(tail(ty)), env, stbl))):
            return [sym("umap"), None]
        else:
            return [sym("dyn"), None]
    else:
        return [sym("dyn"), None]

# True when `ty` names a concrete Rust-decidable kind (used to return `false` on disjoint concrete values).
# local
def xar_t18_st_rs_known_kind_p(nm: str, ty, env, stbl) -> bool:
    return (
        True
        if al_equal(nm, "nil")
        else al_or(
            xar_str_eq2(nm, "i64", "fixnum"),
            lambda: (
                True
                if al_equal(nm, "int")
                else al_or(
                    xar_str_eq2(nm, "f64", "float"),
                    lambda: al_or(
                        xar_str_eq2(nm, "num", "number"),
                        lambda: al_or(
                            xar_str_eq2(nm, "bool", "boolean"),
                            lambda: (
                                True
                                if al_equal(nm, "str")
                                else (
                                    True
                                    if al_equal(nm, "string")
                                    else (
                                        True
                                        if al_equal(nm, "slice")
                                        else al_or(
                                            xar_str_eq2(nm, "sym", "symbol"),
                                            lambda: (
                                                al_equal(nm, "map") or
                                                (
                                                    al_bool((not (xar_t18_st_packed_vec_type(nm, "rust") is None))) or
                                                    al_bool((not (xar_t18_st_mono_nominal_key(ty, env, stbl) is None)))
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

# Emit a Rust kind test on a known non-`Option` concrete type, failing closed on unknown kinds.
# local
def xar_t18_st_rs_kind_concrete(cls: list[Any], ty0, ty, nm: str, v: str, env, stbl) -> str:
    tag = al_at(cls, 0)
    det = al_at(cls, 1)
    nname = xar_t11_num_name(stbl)
    nom = xar_t18_st_mono_nominal_key(ty, env, stbl)
    if (not al_truthy(xar_t18_st_rs_known_kind_p(nm, ty, env, stbl))):
        return xar_t18_unsupported(("type pattern " + format_sexp(ty0)), "rust")
    elif al_eq(tag, sym("i64")):
        if al_truthy(xar_str_eq2(nm, "i64", "fixnum")):
            return ("((" + v + ") >= -(1_i64 << 60) && (" + v + ") < (1_i64 << 60))")
        elif (al_equal(nm, "int") or al_truthy(xar_str_eq2(nm, "num", "number"))):
            return "true"
        else:
            return "false"
    elif al_eq(tag, sym("int")):
        if al_truthy(xar_str_eq2(nm, "i64", "fixnum")):
            return ("((" + v + ") >= -(1_i128 << 60) && (" + v + ") < (1_i128 << 60))")
        elif (al_equal(nm, "int") or al_truthy(xar_str_eq2(nm, "num", "number"))):
            return "true"
        else:
            return "false"
    elif al_eq(tag, sym("num")):
        if al_truthy(xar_str_eq2(nm, "i64", "fixnum")):
            return ("matches!(" + v + ", " + nname + "::Int(__n) if __n >= -(1_i128 << 60) && __n < (1_i128 << 60))")
        elif al_equal(nm, "int"):
            return ("matches!(" + v + ", " + nname + "::Int(_))")
        elif al_truthy(xar_str_eq2(nm, "f64", "float")):
            return ("matches!(" + v + ", " + nname + "::F64(_))")
        elif al_truthy(xar_str_eq2(nm, "num", "number")):
            return "true"
        else:
            return "false"
    elif al_eq(tag, sym("f64")):
        if (al_truthy(xar_str_eq2(nm, "f64", "float")) or al_truthy(xar_str_eq2(nm, "num", "number"))):
            return "true"
        else:
            return "false"
    elif al_eq(tag, sym("bool")):
        if al_equal(nm, "nil"):
            return ("(!(" + v + "))")
        elif al_truthy(xar_str_eq2(nm, "bool", "boolean")):
            return "true"
        elif al_truthy(xar_str_eq2(nm, "sym", "symbol")):
            return ("(" + v + ")")
        else:
            return "false"
    elif al_eq(tag, sym("str")):
        if (al_equal(nm, "str") or al_equal(nm, "string") or al_equal(nm, "slice")):
            return "true"
        else:
            return "false"
    elif al_eq(tag, sym("sym")):
        if al_truthy(xar_str_eq2(nm, "sym", "symbol")):
            return "true"
        else:
            return "false"
    elif (al_eq(tag, sym("hmap")) or al_eq(tag, sym("umap"))):
        if al_equal(nm, "map"):
            return "true"
        else:
            return "false"
    elif al_eq(tag, sym("pvec")):
        if al_equal(det, nm):
            return "true"
        else:
            return "false"
    elif al_eq(tag, sym("nom")):
        if ((not (nom is None)) and al_equal(det, nom)):
            return "true"
        else:
            return "false"
    else:
        return xar_t18_unsupported(("type pattern " + format_sexp(ty0)), "rust")

# Emit a Rust view-mode kind predicate on a universal value (matching `xa_render_py_js_ts_rust_expr` predicates).
# local
def xar_t18_st_rs_kind_dyn(nm: str, v: str) -> str:
    if al_equal(nm, "nil"):
        return ("(" + v + ").is_none()")
    elif al_equal(nm, "map"):
        return ("mapp(" + v + ")")
    elif al_truthy(xar_str_eq2(nm, "i64", "fixnum")):
        return ("fixnump(" + v + ")")
    elif al_equal(nm, "int"):
        return ("intp(" + v + ")")
    elif al_truthy(xar_str_eq2(nm, "f64", "float")):
        return ("f64p(" + v + ")")
    elif al_truthy(xar_str_eq2(nm, "num", "number")):
        return ("numberp(" + v + ")")
    elif al_truthy(xar_str_eq2(nm, "bool", "boolean")):
        return ("boolp(" + v + ")")
    elif (al_equal(nm, "str") or al_equal(nm, "string") or al_equal(nm, "slice")):
        return ("stringp(" + v + ")")
    elif al_truthy(xar_str_eq2(nm, "sym", "symbol")):
        return ("symbolp(" + v + ")")
    elif al_equal(nm, "vec"):
        return ("vecp(" + v + ")")
    elif al_equal(nm, "list"):
        return ("listp(" + v + ")")
    else:
        return ("al_is_" + xar_sanitize_ident(nm, "rust", {}) + "(" + v + ")")

# Emit a Rust kind test on `Option<Inner>`, preserving fix61, strict bool, and `Some(false)` nil.
# local
def xar_t18_st_rs_kind_opt(inner_ty, ty0, ty, nm: str, v: str, env, stbl) -> str:
    ic = xar_t18_st_rs_classify(inner_ty, env, stbl)
    itag = al_at(ic, 0)
    idet = al_at(ic, 1)
    nname = xar_t11_num_name(stbl)
    nom = xar_t18_st_mono_nominal_key(ty, env, stbl)
    if al_eq(itag, sym("dyn")):
        if al_equal(nm, "nil"):
            return ("(" + v + ").is_none()")
        else:
            return ("(" + v + ").as_ref().map_or(false, |__v| " + xar_t18_st_rs_kind_dyn(nm, "__v") + ")")
    elif (not al_truthy(xar_t18_st_rs_known_kind_p(nm, ty, env, stbl))):
        return xar_t18_unsupported(("type pattern " + format_sexp(ty0)), "rust")
    elif al_equal(nm, "nil"):
        if al_eq(itag, sym("bool")):
            return ("(" + v + ").map_or(true, |__b| !__b)")
        else:
            return ("(" + v + ").is_none()")
    elif al_truthy(xar_str_eq2(nm, "bool", "boolean")):
        if al_eq(itag, sym("bool")):
            return "true"
        else:
            return ("(" + v + ").is_none()")
    elif al_eq(itag, sym("i64")):
        if al_truthy(xar_str_eq2(nm, "i64", "fixnum")):
            return ("(" + v + ").map_or(false, |__n| __n >= -(1_i64 << 60) && __n < (1_i64 << 60))")
        elif (al_equal(nm, "int") or al_truthy(xar_str_eq2(nm, "num", "number"))):
            return ("(" + v + ").is_some()")
        else:
            return "false"
    elif al_eq(itag, sym("int")):
        if al_truthy(xar_str_eq2(nm, "i64", "fixnum")):
            return ("(" + v + ").map_or(false, |__n| __n >= -(1_i128 << 60) && __n < (1_i128 << 60))")
        elif (al_equal(nm, "int") or al_truthy(xar_str_eq2(nm, "num", "number"))):
            return ("(" + v + ").is_some()")
        else:
            return "false"
    elif al_eq(itag, sym("num")):
        if al_truthy(xar_str_eq2(nm, "i64", "fixnum")):
            return ("(" + v + ").as_ref().map_or(false, |__v| matches!(__v, " + nname + "::Int(__n) if *__n >= -(1_i128 << 60) && *__n < (1_i128 << 60)))")
        elif al_equal(nm, "int"):
            return ("(" + v + ").as_ref().map_or(false, |__v| matches!(__v, " + nname + "::Int(_)))")
        elif al_truthy(xar_str_eq2(nm, "f64", "float")):
            return ("(" + v + ").as_ref().map_or(false, |__v| matches!(__v, " + nname + "::F64(_)))")
        elif al_truthy(xar_str_eq2(nm, "num", "number")):
            return ("(" + v + ").is_some()")
        else:
            return "false"
    elif al_eq(itag, sym("bool")):
        if al_truthy(xar_str_eq2(nm, "sym", "symbol")):
            return ("(" + v + ").unwrap_or(false)")
        else:
            return "false"
    elif al_eq(itag, sym("f64")):
        if (al_truthy(xar_str_eq2(nm, "f64", "float")) or al_truthy(xar_str_eq2(nm, "num", "number"))):
            return ("(" + v + ").is_some()")
        else:
            return "false"
    elif al_eq(itag, sym("str")):
        if (al_equal(nm, "str") or al_equal(nm, "string") or al_equal(nm, "slice")):
            return ("(" + v + ").is_some()")
        else:
            return "false"
    elif al_eq(itag, sym("sym")):
        if al_truthy(xar_str_eq2(nm, "sym", "symbol")):
            return ("(" + v + ").is_some()")
        else:
            return "false"
    elif (al_eq(itag, sym("hmap")) or al_eq(itag, sym("umap"))):
        if al_equal(nm, "map"):
            return ("(" + v + ").is_some()")
        else:
            return "false"
    elif al_eq(itag, sym("pvec")):
        if al_equal(idet, nm):
            return ("(" + v + ").is_some()")
        else:
            return "false"
    elif al_eq(itag, sym("nom")):
        if ((not (nom is None)) and al_equal(idet, nom)):
            return ("(" + v + ").is_some()")
        else:
            return "false"
    else:
        return xar_t18_unsupported(("type pattern " + format_sexp(ty0)), "rust")

# Emit a Rust narrowing expression for `Option<Inner>` without moving out of a reused scrutinee.
# local
def xar_t18_st_rs_as_opt(inner_ty, ty0, ty, nm: str, v: str, env, stbl) -> str:
    ic = xar_t18_st_rs_classify(inner_ty, env, stbl)
    itag = al_at(ic, 0)
    idet = al_at(ic, 1)
    nname = xar_t11_num_name(stbl)
    nom = xar_t18_st_mono_nominal_key(ty, env, stbl)
    if (al_eq(itag, sym("i64")) and al_truthy(xar_str_eq2(nm, "i64", "fixnum"))):
        return ("((" + v + ").as_ref().unwrap().clone())")
    elif (al_eq(itag, sym("i64")) and al_equal(nm, "int")):
        return ("(*((" + v + ").as_ref().unwrap()) as i128)")
    elif (al_eq(itag, sym("int")) and al_truthy(xar_str_eq2(nm, "i64", "fixnum"))):
        return ("(*((" + v + ").as_ref().unwrap()) as i64)")
    elif (al_eq(itag, sym("int")) and al_equal(nm, "int")):
        return ("((" + v + ").as_ref().unwrap().clone())")
    elif (al_eq(itag, sym("num")) and al_truthy(xar_str_eq2(nm, "i64", "fixnum"))):
        return ("(match (" + v + ").as_ref().unwrap() { " + nname + "::Int(__n) => *__n as i64, _ => panic!(\"Match narrow failed\") })")
    elif (al_eq(itag, sym("num")) and al_equal(nm, "int")):
        return ("(match (" + v + ").as_ref().unwrap() { " + nname + "::Int(__n) => *__n, _ => panic!(\"Match narrow failed\") })")
    elif (al_eq(itag, sym("num")) and al_truthy(xar_str_eq2(nm, "f64", "float"))):
        return ("(match (" + v + ").as_ref().unwrap() { " + nname + "::F64(__f) => *__f, _ => panic!(\"Match narrow failed\") })")
    elif (al_eq(itag, sym("bool")) and al_truthy(xar_str_eq2(nm, "bool", "boolean"))):
        return ("((" + v + ").unwrap_or(false))")
    elif ((al_eq(itag, sym("f64")) and al_truthy(xar_str_eq2(nm, "f64", "float"))) or
        (al_eq(itag, sym("str")) and
            (al_equal(nm, "str") or al_equal(nm, "string") or al_equal(nm, "slice"))) or
        (al_eq(itag, sym("sym")) and al_truthy(xar_str_eq2(nm, "sym", "symbol"))) or
        ((al_eq(itag, sym("hmap")) or al_eq(itag, sym("umap"))) and
            (al_equal(nm, "map") or al_truthy(xar_t15_record_p(ty)))) or
        (al_eq(itag, sym("pvec")) and al_equal(idet, nm)) or
        (al_eq(itag, sym("nom")) and (not (nom is None)) and al_equal(idet, nom))):
        return ("((" + v + ").as_ref().unwrap().clone())")
    else:
        return xar_t18_unsupported(("type narrow " + format_sexp(ty0) + " on optional"), "rust")

# Emit a Rust narrowing expression on a statically known concrete value, failing closed on `Val`.
# local
def xar_t18_st_rs_as(ty0, op_expr, v: str, env, stbl) -> str:
    ty = xar_t18_st_resolve_ty(ty0, env, stbl)
    nm = xar_t18_st_ty_name(ty)
    cls = xar_t18_st_rs_classify(xar_t18_st_rs_infer_op(op_expr, env, stbl), env, stbl)
    tag = al_at(cls, 0)
    det = al_at(cls, 1)
    nname = xar_t11_num_name(stbl)
    nom = xar_t18_st_mono_nominal_key(ty, env, stbl)
    if al_eq(tag, sym("opt")):
        return xar_t18_st_rs_as_opt(det, ty0, ty, nm, v, env, stbl)
    elif al_eq(tag, sym("dyn")):
        return ("((" + v + ").clone())")
    elif (al_eq(tag, sym("i64")) and al_truthy(xar_str_eq2(nm, "i64", "fixnum"))):
        return v
    elif (al_eq(tag, sym("i64")) and al_equal(nm, "int")):
        return ("((" + v + ") as i128)")
    elif (al_eq(tag, sym("int")) and al_truthy(xar_str_eq2(nm, "i64", "fixnum"))):
        return ("((" + v + ") as i64)")
    elif (al_eq(tag, sym("int")) and al_equal(nm, "int")):
        return v
    elif (al_eq(tag, sym("num")) and al_truthy(xar_str_eq2(nm, "i64", "fixnum"))):
        return ("(match (" + v + ") { " + nname + "::Int(__n) => __n as i64, _ => panic!(\"Match narrow failed\") })")
    elif (al_eq(tag, sym("num")) and al_equal(nm, "int")):
        return ("(match (" + v + ") { " + nname + "::Int(__n) => __n, _ => panic!(\"Match narrow failed\") })")
    elif (al_eq(tag, sym("num")) and al_truthy(xar_str_eq2(nm, "f64", "float"))):
        return ("(match (" + v + ") { " + nname + "::F64(__f) => __f, _ => panic!(\"Match narrow failed\") })")
    elif (al_eq(tag, sym("num")) and al_truthy(xar_str_eq2(nm, "num", "number"))):
        return v
    elif ((al_eq(tag, sym("f64")) and al_truthy(xar_str_eq2(nm, "f64", "float"))) or
        (al_eq(tag, sym("bool")) and al_truthy(xar_str_eq2(nm, "bool", "boolean")))):
        return v
    elif ((al_eq(tag, sym("str")) and
            (al_equal(nm, "str") or al_equal(nm, "string") or al_equal(nm, "slice"))) or
        (al_eq(tag, sym("sym")) and al_truthy(xar_str_eq2(nm, "sym", "symbol"))) or
        ((al_eq(tag, sym("hmap")) or al_eq(tag, sym("umap"))) and
            (al_equal(nm, "map") or al_truthy(xar_t15_record_p(ty)))) or
        (al_eq(tag, sym("pvec")) and al_equal(det, nm)) or
        (al_eq(tag, sym("nom")) and (not (nom is None)) and al_equal(det, nom))):
        return ("((" + v + ").clone())")
    else:
        return xar_t18_unsupported(("type narrow " + format_sexp(ty0)), "rust")

# Dispatch all Wave-T18 internal markers for Rust, failing closed on ambient `Val`/`AlienVal`.
# local
def xar_t18_st_rs_expr(expr, env, stbl) -> str:
    h = head(expr)
    if al_eq(h, sym("__xar_t18_failure")):
        return "panic!(\"Match failure\")"
    elif al_eq(h, sym("__xar_t18_kind")):
        ty0 = head(tail(expr))
        ty = xar_t18_st_resolve_ty(ty0, env, stbl)
        nm = xar_t18_st_ty_name(ty)
        op = nth(2, expr)
        v = xar_t18_render_operand(op, env, stbl, "rust")
        cls = xar_t18_st_rs_classify(xar_t18_st_rs_infer_op(op, env, stbl), env, stbl)
        if al_eq(al_at(cls, 0), sym("opt")):
            return xar_t18_st_rs_kind_opt(al_at(cls, 1), ty0, ty, nm, v, env, stbl)
        elif al_eq(al_at(cls, 0), sym("dyn")):
            return xar_t18_st_rs_kind_dyn(nm, v)
        else:
            return xar_t18_st_rs_kind_concrete(cls, ty0, ty, nm, v, env, stbl)
    elif al_eq(h, sym("__xar_t18_as")):
        return xar_t18_st_rs_as(head(tail(expr)), nth(2, expr), xar_t18_render_operand(nth(2, expr), env, stbl, "rust"), env, stbl)
    elif (al_eq(h, sym("__xar_t18_map_has")) or
        al_eq(h, sym("__xar_t18_map_get")) or
        al_eq(h, sym("__xar_t18_map_get_req")) or
        al_eq(h, sym("__xar_t18_map_size"))):
        m_op = head(tail(expr))
        ms = xar_t18_render_operand(m_op, env, stbl, "rust")
        mc = xar_t18_st_rs_classify(xar_t18_st_rs_infer_op(m_op, env, stbl), env, stbl)
        tag = al_at(mc, 0)
        inner = (xar_t18_st_rs_classify(al_at(mc, 1), env, stbl) if al_eq(tag, sym("opt")) else mc)
        opt_hmap = (
            al_eq(tag, sym("opt")) and
            (
                al_eq(al_at(inner, 0), sym("hmap")) or
                (al_eq(al_at(inner, 0), sym("umap")) or al_eq(al_at(inner, 0), sym("dyn")))
            )
        )
        val_opt = (
            xar_ty_opt_p(xar_canon_or_nil_ty(al_at(inner, 1)))
            if al_eq(al_at(inner, 0), sym("hmap"))
            else None
        )
        if (not (al_eq(tag, sym("hmap")) or
            al_eq(tag, sym("umap")) or
            al_eq(tag, sym("dyn")) or
            al_truthy(opt_hmap))):
            return xar_t18_unsupported("record pattern on universal map", "rust")
        elif al_eq(h, sym("__xar_t18_map_size")):
            if al_truthy(opt_hmap):
                return ("(" + ms + ").as_ref().map_or(-1_i64, |__m| __m.len() as i64)")
            else:
                return ("(((" + ms + ").len()) as i64)")
        else:
            ks = xar_t18_render_operand(nth(2, expr), env, stbl, "rust")
            if al_eq(h, sym("__xar_t18_map_has")):
                if al_truthy(opt_hmap):
                    return ("(" + ms + ").as_ref().map_or(false, |__m| __m.contains_key(&(" + ks + ")))")
                else:
                    return ("((" + ms + ").contains_key(&(" + ks + ")))")
            else:
                lookup = (
                    ("(" + ms + ").as_ref().and_then(|__m| __m.get(&(" + ks + ")).cloned())")
                    if al_truthy(opt_hmap)
                    else ("((" + ms + ").get(&(" + ks + ")).cloned())")
                )
                if al_eq(h, sym("__xar_t18_map_get_req")):
                    return (lookup + ".expect(\"record key present\")")
                elif al_truthy(val_opt):
                    return (lookup + ".flatten()")
                else:
                    return lookup
    else:
        return xar_t18_unsupported(("marker " + format_sexp(h)), "rust")

# Render a Wave-T18 internal marker expression for Rust, Go, C++20, Swift, or Kotlin.
def xar_t18_static_expr(expr, env, stbl, lang: str) -> str:
    if al_equal(lang, "go"):
        return xar_t18_st_go_expr(expr, env, stbl)
    elif al_equal(lang, "cpp"):
        return xar_t18_st_cpp_expr(expr, env, stbl)
    elif al_equal(lang, "swift"):
        return xar_t18_st_sw_expr(expr, env, stbl)
    elif al_equal(lang, "kotlin"):
        return xar_t18_st_kt_expr(expr, env, stbl)
    elif al_equal(lang, "rust"):
        return xar_t18_st_rs_expr(expr, env, stbl)
    else:
        return xar_t18_unsupported(("marker " + format_sexp(head(expr))), lang)

