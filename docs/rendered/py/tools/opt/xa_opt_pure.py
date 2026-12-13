# [Alien pure view (python) | 232 fns, 0 structs | 0 effectful]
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

# Conservative pure (non-effectful) allowlist: ops with no side effects,
# I/O, actor, JIT, or mutation. Totality / trap-freedom is tracked separately
# by xao-total-expr-p so partial pure ops (car, f32-vec-ref, *-get-or,
# list-head-or, try-parse-lisp, etc.) are never dropped or reordered across traps.
def xao_pure_op_p(sym_2):
    __xar_case_k = sym_2
    if al_equal(__xar_case_k, sym("+")):
        return True
    elif al_equal(__xar_case_k, sym("-")):
        return True
    elif al_equal(__xar_case_k, sym("*")):
        return True
    elif al_equal(__xar_case_k, sym("fx+")):
        return True
    elif al_equal(__xar_case_k, sym("fx-")):
        return True
    elif al_equal(__xar_case_k, sym("fx*")):
        return True
    elif al_equal(__xar_case_k, sym("fxand")):
        return True
    elif al_equal(__xar_case_k, sym("fxor")):
        return True
    elif al_equal(__xar_case_k, sym("fxxor")):
        return True
    elif al_equal(__xar_case_k, sym("fxshl")):
        return True
    elif al_equal(__xar_case_k, sym("fxshr")):
        return True
    elif al_equal(__xar_case_k, sym("fx<")):
        return True
    elif al_equal(__xar_case_k, sym("fx>")):
        return True
    elif al_equal(__xar_case_k, sym("fx<=")):
        return True
    elif al_equal(__xar_case_k, sym("fx>=")):
        return True
    elif al_equal(__xar_case_k, sym("fx=")):
        return True
    elif al_equal(__xar_case_k, sym("<")):
        return True
    elif al_equal(__xar_case_k, sym(">")):
        return True
    elif al_equal(__xar_case_k, sym("<=")):
        return True
    elif al_equal(__xar_case_k, sym(">=")):
        return True
    elif al_equal(__xar_case_k, sym("=")):
        return True
    elif al_equal(__xar_case_k, sym("eq")):
        return True
    elif al_equal(__xar_case_k, sym("equal")):
        return True
    elif al_equal(__xar_case_k, sym("not")):
        return True
    elif al_equal(__xar_case_k, sym("null")):
        return True
    elif al_equal(__xar_case_k, sym("pairp")):
        return True
    elif al_equal(__xar_case_k, sym("numberp")):
        return True
    elif al_equal(__xar_case_k, sym("stringp")):
        return True
    elif al_equal(__xar_case_k, sym("symbolp")):
        return True
    elif al_equal(__xar_case_k, sym("vecp")):
        return True
    elif al_equal(__xar_case_k, sym("mapp")):
        return True
    elif al_equal(__xar_case_k, sym("pidp")):
        return True
    elif al_equal(__xar_case_k, sym("cons")):
        return True
    elif al_equal(__xar_case_k, sym("list")):
        return True
    elif al_equal(__xar_case_k, sym("vec")):
        return True
    elif al_equal(__xar_case_k, sym("vec-make")):
        return True
    elif al_equal(__xar_case_k, sym("car")):
        return True
    elif al_equal(__xar_case_k, sym("cdr")):
        return True
    elif al_equal(__xar_case_k, sym("len")):
        return True
    elif al_equal(__xar_case_k, sym("length")):
        return True
    elif al_equal(__xar_case_k, sym("string-length")):
        return True
    elif al_equal(__xar_case_k, sym("vec-len")):
        return True
    elif al_equal(__xar_case_k, sym("vec-append")):
        return True
    elif al_equal(__xar_case_k, sym("vec-push")):
        return True
    elif al_equal(__xar_case_k, sym("vec-sub")):
        return True
    elif al_equal(__xar_case_k, sym("vec-take")):
        return True
    elif al_equal(__xar_case_k, sym("vec-drop")):
        return True
    elif al_equal(__xar_case_k, sym("vec-tail")):
        return True
    elif al_equal(__xar_case_k, sym("map-len")):
        return True
    elif al_equal(__xar_case_k, sym("map-get-or")):
        return True
    elif al_equal(__xar_case_k, sym("get-or")):
        return True
    elif al_equal(__xar_case_k, sym("vec-get-or")):
        return True
    elif al_equal(__xar_case_k, sym("pvec-get-or")):
        return True
    elif al_equal(__xar_case_k, sym("list-head-or")):
        return True
    elif al_equal(__xar_case_k, sym("try-parse-lisp")):
        return True
    elif al_equal(__xar_case_k, sym("f64")):
        return True
    elif al_equal(__xar_case_k, sym("%f64")):
        return True
    elif al_equal(__xar_case_k, sym("f64+")):
        return True
    elif al_equal(__xar_case_k, sym("f64-")):
        return True
    elif al_equal(__xar_case_k, sym("f64*")):
        return True
    elif al_equal(__xar_case_k, sym("f64<")):
        return True
    elif al_equal(__xar_case_k, sym("f64>")):
        return True
    elif al_equal(__xar_case_k, sym("f64=")):
        return True
    elif al_equal(__xar_case_k, sym("f64-floor")):
        return True
    elif al_equal(__xar_case_k, sym("f64-ceil")):
        return True
    elif al_equal(__xar_case_k, sym("f64-trunc")):
        return True
    elif al_equal(__xar_case_k, sym("f64-vec-make")):
        return True
    elif al_equal(__xar_case_k, sym("f32-vec-make")):
        return True
    elif al_equal(__xar_case_k, sym("f32-vec-from-list")):
        return True
    elif al_equal(__xar_case_k, sym("f32-vecp")):
        return True
    elif al_equal(__xar_case_k, sym("f64-vecp")):
        return True
    elif al_equal(__xar_case_k, sym("f32-vec-len")):
        return True
    elif al_equal(__xar_case_k, sym("f32-vec-ref")):
        return True
    elif al_equal(__xar_case_k, sym("f32-vec-set")):
        return True
    elif al_equal(__xar_case_k, sym("f32-vec-dot")):
        return True
    elif al_equal(__xar_case_k, sym("f32-vec-add")):
        return True
    elif al_equal(__xar_case_k, sym("f32-vec-scale")):
        return True
    elif al_equal(__xar_case_k, sym("f32-vec-sum")):
        return True
    elif al_equal(__xar_case_k, sym("i32-vec-make")):
        return True
    elif al_equal(__xar_case_k, sym("i32-vec-from-list")):
        return True
    elif al_equal(__xar_case_k, sym("i32-vecp")):
        return True
    elif al_equal(__xar_case_k, sym("i32-vec-len")):
        return True
    elif al_equal(__xar_case_k, sym("i32-vec-ref")):
        return True
    elif al_equal(__xar_case_k, sym("i32-vec-set")):
        return True
    elif al_equal(__xar_case_k, sym("i32-vec-add")):
        return True
    elif al_equal(__xar_case_k, sym("i32-vec-dot")):
        return True
    elif al_equal(__xar_case_k, sym("i32-vec-sum")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-make")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-from-list")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vecp")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-len")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-ref")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-set")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-u16-at")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-u32-at")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-u56-at")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-set-u16")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-set-u32")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-set-u56")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-copy")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-fill")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-eq-range")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-find")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-sum")):
        return True
    elif al_equal(__xar_case_k, sym("crc32-ieee-str")):
        return True
    elif al_equal(__xar_case_k, sym("crc32-ieee-u8-vec")):
        return True
    elif al_equal(__xar_case_k, sym("adler32-update")):
        return True
    elif al_equal(__xar_case_k, sym("adler32-combine")):
        return True
    else:
        return None

# Return true if a symbol starts with '!' (capability tag or linear type sigil).
def xao_sym_bang_p(x):
    return (
        (lambda s: (al_bool((al_len(s) > 0)) and al_bool(al_num_eq(al_at(s, 0), 33))))(str(x))
        if symbolp(x)
        else None
    )

# Check whether a type annotation names the fixnum-backed machine integer (i64 or fixnum): the only integer type
# whose values are known to carry the 61-bit fix61 range the fixnum-only rewrite families assume.
def xao_i64_type_p(ty):
    return (
        (lambda s: (al_equal(s, "i64") or al_equal(s, "fixnum")))(string_downcase(str(ty)))
        if symbolp(ty)
        else None
    )

# Check whether a type annotation names the exact arbitrary-precision integer `int` (alias `integer`). It carries no
# fix61 range, so wrap-or-trap fixnum reasoning is unavailable on it even though its values are exact integers.
def xao_exact_int_type_p(ty):
    return (
        (lambda s: (al_equal(s, "int") or al_equal(s, "integer")))(string_downcase(str(ty)))
        if symbolp(ty)
        else None
    )

# Check whether a type annotation names the numeric union `num` (alias `number`), which widens from i64, int and
# f64; a `num` value may be a float, so arithmetic over it is unmodelled here and every such rewrite fails closed.
def xao_num_type_p(ty):
    return (
        (lambda s: (al_equal(s, "num") or al_equal(s, "number")))(string_downcase(str(ty)))
        if symbolp(ty)
        else None
    )

# Check whether a type annotation names an exact integer type: the fixnum-backed i64/fixnum or the
# arbitrary-precision int/integer. Exactness alone never licenses a fixnum-only rewrite (see xao-i64-type-p).
def xao_int_type_p(ty):
    return al_or(xao_i64_type_p(ty), lambda: xao_exact_int_type_p(ty))

# Unwrap a Wave-T12 refinement type `(Base binder pred ...)` to its base, bounded so a malformed or cyclic
# annotation cannot loop; any other annotation is returned unchanged.
# local
def xao_decl_type_base(ty, depth: int):
    if ((depth < 32) and al_truthy(xao_refine_type_form_p(ty, None, None))):
        return xao_decl_type_base(head(ty), al_wrap((depth + 1)))
    else:
        return ty

# Map a declared binder or parameter annotation to the type-environment kind it forces, or nil when the annotation
# decides nothing: `int` binds the exact-integer kind (no fix61 facts) and `num` the fail-closed numeric kind, so
# neither can ever be refined into a fixnum fact by the surrounding RHS or call-site inference. A Wave-T12
# refinement is classified by its base, so `(int p (>= p 0))` keeps the exact-integer kind of `int`.
def xao_declared_type_kind(ty):
    base = xao_decl_type_base(ty, 0)
    if al_truthy(xao_exact_int_type_p(base)):
        return sym("exact-int")
    elif al_truthy(xao_num_type_p(base)):
        return sym("num")
    else:
        return xao_t15_decl_kind(base, None, None)

# Resolve a declared annotation to the fail-closed kind it forces, following `(type ...)` aliases (0-parameter and
# generic, substituting the arguments at the use site) and unwrapping Wave-T12 refinements, with the usual cycle
# and depth guards, so `(type PosInt (int p (>= p 0)))`, a plain `(type MyInt int)` and `(type (Id a) a)` applied
# as `(Id num)` all keep the fail-closed kind of their base instead of looking like an unknown type.
# local
def xao_decl_kind_resolve(ty, subst, aliases, visiting, depth: int):
    base = xao_decl_type_base(ty, 0)
    if al_truthy(xao_exact_int_type_p(base)):
        return sym("exact-int")
    elif al_truthy(xao_num_type_p(base)):
        return sym("num")
    elif (not (xao_t15_decl_kind(base, subst, aliases) is None)):
        return sym("num")
    elif (depth >= 24):
        return None
    elif al_truthy(xao_non_nil_sym_p(base)):
        s = string_downcase(str(base))
        if ((not (subst is None)) and (s in subst)):
            return xao_decl_kind_resolve(subst.get(s), None, aliases, visiting, al_wrap((depth + 1)))
        elif ((aliases is None) or (s in visiting) or (not (s in aliases))):
            return None
        else:
            entry = aliases.get(s)
            if (al_eq(al_at(entry, 0), sym("alias")) and (al_at(entry, 1) is None)):
                eal = (al_at(entry, 3) if ((al_len(entry) > 3) and (not (al_at(entry, 3) is None))) else aliases)
                return xao_decl_kind_resolve(al_at(entry, 2), None, eal, map_put(visiting, s, True), al_wrap((depth + 1)))
            else:
                return None
    elif (pairp(base) and
        al_truthy(xao_proper_list_p(base)) and
        al_truthy(xao_non_nil_sym_p(head(base))) and
        (not (aliases is None))):
        s = string_downcase(str(head(base)))
        args = tail(base)
        if ((s in visiting) or (not (s in aliases))):
            return None
        else:
            entry = aliases.get(s)
            if (al_eq(al_at(entry, 0), sym("alias")) and
                (not (al_at(entry, 1) is None)) and
                al_num_eq(xao_proper_list_len(args), xao_proper_list_len(al_at(entry, 1)))):
                eal = (al_at(entry, 3) if ((al_len(entry) > 3) and (not (al_at(entry, 3) is None))) else aliases)
                return xao_decl_kind_resolve(al_at(entry, 2), xao_tyuse_bind(al_at(entry, 1), args, subst, {}), eal, map_put(visiting, s, True), al_wrap((depth + 1)))
            else:
                return None
    else:
        return None

# Alias-aware declared kind: same contract as xao-declared-type-kind, but an annotation naming a declared alias is
# followed to its target first, so an `int` or `num` reached through an alias still fails closed.
def xao_declared_type_kind_al(ty, aliases):
    if (aliases is None):
        return xao_declared_type_kind(ty)
    else:
        return xao_decl_kind_resolve(ty, None, aliases, {}, 0)

# Check whether a type annotation names a list type (bare list or parameterized (list T)).
def xao_list_type_p(ty):
    return (
        (symbolp(ty) and al_equal(string_downcase(str(ty)), "list")) or
        (pairp(ty) and (symbolp(head(ty)) and al_equal(string_downcase(str(head(ty))), "list")))
    )

# Extract the bound variable symbol from an untyped or typed let/let* binding pair (rejecting `&rest` and malformed shapes).
def xao_bind_var_sym(b):
    if (not pairp(b)):
        return None
    elif (head(b) is None):
        return sym("__xa_nil_sym")
    elif (symbolp(head(b)) and (not al_truthy(xao_rest_kw_p(head(b))))):
        return head(b)
    elif (pairp(head(b)) and al_truthy(xao_list_len_eq(head(b), 2)) and (head(head(b)) is None)):
        return sym("__xa_nil_sym")
    elif (pairp(head(b)) and
        al_truthy(xao_list_len_eq(head(b), 2)) and
        symbolp(head(head(b))) and
        (not al_truthy(xao_rest_kw_p(head(head(b)))))):
        return head(head(b))
    else:
        return None

# Extract the optional type annotation from a typed let/let* binding pair.
def xao_bind_var_type(b):
    if (pairp(b) and pairp(head(b)) and pairp(tail(head(b))) and (tail(tail(head(b))) is None)):
        return head(tail(head(b)))
    else:
        return None

# Return true if a form is the `&rest` variadic parameter keyword symbol.
def xao_rest_kw_p(x) -> bool:
    return (al_equal(string_downcase(str(x)), "&rest") if al_truthy(xao_non_nil_sym_p(x)) else None)

# Return true if a declared type annotation is non-empty and names no exact integer type (so neither i64/fixnum nor
# int/integer); such a binder gets no integer facts at all.
def xao_non_int_type_p(ty) -> bool:
    return (al_bool((not (ty is None))) and al_bool((not al_truthy(xao_int_type_p(ty)))))

# Extract the parameter symbol from a bare, typed, or refined function parameter spec, skipping `&rest`.
def xao_param_sym(p):
    if (p is None):
        return sym("__xa_nil_sym")
    elif al_truthy(xao_rest_kw_p(p)):
        return None
    elif symbolp(p):
        return p
    elif (pairp(p) and
        ((head(p) is None) or symbolp(head(p))) and
        (not al_truthy(xao_rest_kw_p(head(p)))) and
        pairp(tail(p)) and
        ((tail(tail(p)) is None) or (pairp(tail(tail(p))) and (tail(tail(tail(p))) is None)))):
        if (head(p) is None):
            return sym("__xa_nil_sym")
        else:
            return head(p)
    else:
        return None

# Extract the optional type annotation from a typed or refined function parameter spec.
def xao_param_type(p):
    if (pairp(p) and
        ((head(p) is None) or symbolp(head(p))) and
        (not al_truthy(xao_rest_kw_p(head(p)))) and
        pairp(tail(p)) and
        ((tail(tail(p)) is None) or (pairp(tail(tail(p))) and (tail(tail(tail(p))) is None)))):
        return head(tail(p))
    else:
        return None

# Record all parameter names from a parameter list into the lexical shadow map.
def xao_shadow_add_params(params: list[Any], shadow: XaoShadowSet) -> XaoShadowSet:
    if (params is None):
        return shadow
    else:
        ps = xao_param_sym(head(params))
        if (ps is None):
            return xao_shadow_add_params(tail(params), shadow)
        else:
            return xao_shadow_add_params(tail(params), map_put(shadow, ps, True))

# Record a list of bound variable symbols (including nil sentinel) into the lexical shadow map.
def xao_shadow_add_syms(syms: list[Any], shadow: XaoShadowSet) -> XaoShadowSet:
    if (syms is None):
        return shadow
    else:
        s = head(syms)
        if (s is None):
            return xao_shadow_add_syms(tail(syms), map_put(shadow, sym("__xa_nil_sym"), True))
        elif symbolp(s):
            return xao_shadow_add_syms(tail(syms), map_put(shadow, s, True))
        else:
            return xao_shadow_add_syms(tail(syms), shadow)

# Remove shadowed symbols from the known integer/list/non-int type environment.
def xao_intvars_del_syms(syms: list[Any], iv: XaoSymAnyMap) -> XaoSymAnyMap:
    if (syms is None):
        return iv
    else:
        s = head(syms)
        if symbolp(s):
            return xao_intvars_del_syms(tail(syms), map_del(iv, s))
        else:
            return xao_intvars_del_syms(tail(syms), iv)

# Mark setq-mutated symbols as `'non-int` so mutation invalidates integer/list facts and blocks i64 laws on reassigned variables.
# A variable whose kind came from an `int` or `num` type keeps a fail-closed numeric kind instead: its value is no
# longer a known exact integer, but it may still be one, so no fixnum-only or custom rewrite may observe it.
def xao_intvars_del_mut_syms(syms: list[Any], iv: XaoSymAnyMap) -> XaoSymAnyMap:
    if (syms is None):
        return iv
    else:
        s = head(syms)
        if symbolp(s):
            return xao_intvars_del_mut_syms(tail(syms), map_put(iv, s, (sym("num") if al_truthy(xao_var_is_nonfix_typed_p(s, iv)) else sym("non-int"))))
        else:
            return xao_intvars_del_mut_syms(tail(syms), iv)

# Mark a list of newly bound pattern or binder symbols as `'non-int` in the type environment.
def xao_intvars_mark_non_int_syms(syms: list[Any], iv: XaoSymAnyMap) -> XaoSymAnyMap:
    if (syms is None):
        return iv
    else:
        s = head(syms)
        if symbolp(s):
            return xao_intvars_mark_non_int_syms(tail(syms), map_put(iv, s, sym("non-int")))
        else:
            return xao_intvars_mark_non_int_syms(tail(syms), iv)

# Remove parameter names from the known integer/list type environment on inner binder entry.
def xao_intvars_del_params(params: list[Any], iv: XaoSymAnyMap) -> XaoSymAnyMap:
    if (params is None):
        return iv
    else:
        ps = xao_param_sym(head(params))
        if (ps is None):
            return xao_intvars_del_params(tail(params), iv)
        else:
            return xao_intvars_del_params(tail(params), map_del(iv, ps))

# Build a typed `'non-int` type-env entry carrying the declared type and its defining alias map for match-binder resolution.
def xao_mk_non_int_iv(ty, aliases):
    if (ty is None):
        return sym("non-int")
    else:
        return cons(sym("non-int"), cons(ty, aliases))

# Build a typed `'list` type-env entry carrying the declared list type and its defining alias map.
def xao_mk_list_iv(ty, aliases):
    if (ty is None):
        return sym("list")
    else:
        return cons(sym("list"), cons(ty, aliases))

# Return true if a type-environment entry represents a non-integer value (bare `'non-int` or typed `('non-int . (ty . al))`).
def xao_ivk_non_int_p(k) -> bool:
    return (al_eq(k, sym("non-int")) or (pairp(k) and al_eq(head(k), sym("non-int"))))

# Return true if a type-environment entry represents a list value (bare `'list` or typed `('list . (ty . al))`).
def xao_ivk_list_p(k) -> bool:
    return (al_eq(k, sym("list")) or (pairp(k) and al_eq(head(k), sym("list"))))

# Extract the `(ty . aliases)` pair from a typed `'non-int` or `'list` type-environment entry, or nil if untyped.
def xao_ivk_type_env(k):
    if (pairp(k) and
        (al_eq(head(k), sym("non-int")) or al_eq(head(k), sym("list"))) and
        pairp(tail(k))):
        return tail(k)
    else:
        return None

# Tail-recursive binder parameter environment updater tracking `&rest` so both typed and bare rest params are marked `'non-int`;
# a declared `int` or `num` binder takes its fail-closed kind instead of inheriting any outer fixnum fact.
def xao_intvars_update_binder_params_loop(params: list[Any], iv: XaoSymAnyMap, after_rest: bool, aliases) -> XaoSymAnyMap:
    if (params is None):
        return iv
    else:
        p = head(params)
        if al_truthy(xao_rest_kw_p(p)):
            return xao_intvars_update_binder_params_loop(tail(params), iv, True, aliases)
        else:
            ps = xao_param_sym(p)
            pt = xao_param_type(p)
            dk = xao_declared_type_kind_al(pt, aliases)
            if (ps is None):
                return xao_intvars_update_binder_params_loop(tail(params), iv, after_rest, aliases)
            else:
                return xao_intvars_update_binder_params_loop(tail(params), (map_put(iv, ps, sym("non-int")) if al_truthy(after_rest) else (map_put(iv, ps, dk) if (not (dk is None)) else (map_put(iv, ps, xao_mk_non_int_iv(pt, aliases)) if al_truthy(xao_non_int_type_p(pt)) else map_del(iv, ps)))), after_rest, aliases)

# Update the type environment on lambda or bind/mv-let entry: drop outer facts and mark rest or non-int binders as `'non-int`.
def xao_intvars_update_binder_params(params: list[Any], iv: XaoSymAnyMap) -> XaoSymAnyMap:
    return xao_intvars_update_binder_params_loop(params, iv, None, None)

# Alias-aware lambda binder environment update: a binder annotated with a declared alias of `int` or `num` keeps
# that fail-closed kind instead of reading as an unknown, non-integer type.
def xao_intvars_update_binder_params_al(params: list[Any], iv: XaoSymAnyMap, aliases) -> XaoSymAnyMap:
    return xao_intvars_update_binder_params_loop(params, iv, None, aliases)

# Collect variable symbols bound by a match/recv-match pattern, skipping wildcards and literals. A bare
# top-level `else` clause head is the catch-all and binds nothing; an `else` nested in a pattern is a variable.
def xao_collect_match_pat_vars(pat, acc):
    if al_eq(pat, sym("else")):
        return acc
    else:
        return xao_collect_match_subpat_vars(pat, acc)

# Collect variable symbols bound by a (sub-)pattern, where every symbol except `_`, `nil` and `t` binds.
def xao_collect_match_subpat_vars(pat, acc):
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or stringp(pat)):
        return acc
    elif symbolp(pat):
        if al_eq(pat, sym("_")):
            return acc
        else:
            return cons(pat, acc)
    elif pairp(pat):
        if (symbolp(head(pat)) and
            (al_eq(head(pat), sym("quote")) or al_eq(head(pat), sym("__xa_vec_lit")))):
            return acc
        elif al_truthy(xao_t18_ty_pat_p(pat)):
            if (pairp(tail(pat)) and pairp(tail(tail(pat)))):
                return xao_collect_match_subpat_vars(head(tail(pat)), acc)
            else:
                return acc
        elif al_truthy(xao_t18_rec_pat_p(pat)):
            return xao_t18_collect_rec_pat_vars(tail(pat), acc)
        else:
            return xao_collect_match_pat_vars_list(tail(pat), acc)
    else:
        return acc

# Collect bound pattern variables across a proper or dotted list of sub-patterns.
def xao_collect_match_pat_vars_list(pats, acc):
    if (pats is None):
        return acc
    elif pairp(pats):
        return xao_collect_match_pat_vars_list(tail(pats), xao_collect_match_subpat_vars(head(pats), acc))
    else:
        return xao_collect_match_subpat_vars(pats, acc)

# Iteratively scan expressions (skipping quote) for variables mutated by setq so type facts are invalidated.
def xao_collect_setq_vars_loop(stk, acc):
    if (stk is None):
        return acc
    else:
        e = head(stk)
        rem = tail(stk)
        if (not pairp(e)):
            return xao_collect_setq_vars_loop(rem, acc)
        else:
            hd = head(e)
            if (not symbolp(hd)):
                return xao_collect_setq_vars_loop(xao_push_vec_or_pair(e, rem), acc)
            elif (al_eq(hd, sym("pack-dyn")) and pairp(tail(e))):
                return xao_collect_setq_vars_loop(xao_push_vec_or_pair(tail(tail(e)), rem), acc)
            elif (al_eq(hd, sym("setq")) and pairp(tail(e)) and symbolp(head(tail(e)))):
                return xao_collect_setq_vars_loop(xao_push_vec_or_pair(tail(tail(e)), rem), cons(head(tail(e)), acc))
            else:
                return xao_collect_setq_vars_loop(xao_push_vec_or_pair(tail(e), rem), acc)

# Push elements of a list or dotted pair onto an iterative traversal stack.
def xao_push_vec_or_pair(xs, stk):
    if (xs is None):
        return stk
    elif pairp(xs):
        return xao_push_vec_or_pair(tail(xs), cons(head(xs), stk))
    else:
        return cons(xs, stk)

# Collect all variable symbols targeted by setq anywhere within a single expression.
def xao_collect_setq_vars(expr, acc):
    return xao_collect_setq_vars_loop([expr], acc)

# Collect all variable symbols targeted by setq across a sequence of expressions.
def xao_collect_setq_vars_list(exprs, acc):
    return xao_collect_setq_vars_loop(xao_push_vec_or_pair(exprs, None), acc)

# Recognize built-in Alien type names to distinguish them from user-defined structs.
def xao_builtin_type_name_p(s):
    return (
        al_equal(s, "any") or
        (
            al_equal(s, "val") or
            (
                al_equal(s, "t") or
                (
                    al_equal(s, "nil") or
                    (
                        al_equal(s, "i64") or
                        (
                            al_equal(s, "int") or
                            (
                                al_equal(s, "fixnum") or
                                (
                                    al_equal(s, "f64") or
                                    (
                                        al_equal(s, "float") or
                                        (
                                            al_equal(s, "bool") or
                                            (
                                                al_equal(s, "boolean") or
                                                (
                                                    al_equal(s, "str") or
                                                    (
                                                        al_equal(s, "string") or
                                                        (
                                                            al_equal(s, "sym") or
                                                            (
                                                                al_equal(s, "symbol") or
                                                                (
                                                                    al_equal(s, "slice") or
                                                                    (
                                                                        al_equal(s, "f64-vec") or
                                                                        (
                                                                            al_equal(s, "i64-vec") or
                                                                            (
                                                                                al_equal(s, "f32-vec") or
                                                                                (
                                                                                    al_equal(s, "i32-vec") or
                                                                                    (
                                                                                        al_equal(s, "u8-vec") or
                                                                                        (
                                                                                            al_equal(s, "vec") or
                                                                                            (
                                                                                                al_equal(s, "vector") or
                                                                                                (
                                                                                                    al_equal(s, "pvec") or
                                                                                                    (
                                                                                                        al_equal(s, "map") or
                                                                                                        (
                                                                                                            al_equal(s, "pid") or
                                                                                                            (
                                                                                                                al_equal(s, "pair") or
                                                                                                                (
                                                                                                                    al_equal(s, "list") or
                                                                                                                    (
                                                                                                                        al_equal(s, "fn") or
                                                                                                                        (
                                                                                                                            al_equal(s, "function") or
                                                                                                                            (
                                                                                                                                al_equal(s, "values") or
                                                                                                                                (
                                                                                                                                    al_equal(s, "struct") or
                                                                                                                                    (al_equal(s, "future") or (al_equal(s, "tuple") or (al_equal(s, "?") or al_equal(s, "or"))))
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

# Recognize container base types eligible for the ! uniqueness prefix.
def xao_type_fbip_base_p(s):
    return (
        al_equal(s, "vec") or
        (
            al_equal(s, "map") or
            (
                al_equal(s, "i64-vec") or
                (
                    al_equal(s, "f64-vec") or
                    (al_equal(s, "f32-vec") or (al_equal(s, "i32-vec") or al_equal(s, "u8-vec")))
                )
            )
        )
    )

# Recognize specialized typed-vector constructors eligible for a length literal argument N.
# local
def xao_typed_vec_ctor_p(s: str) -> bool:
    return (
        al_equal(s, "i64-vec") or
        (
            al_equal(s, "f64-vec") or
            (al_equal(s, "f32-vec") or (al_equal(s, "i32-vec") or al_equal(s, "u8-vec")))
        )
    )

# Recognize unique (!-prefixed) specialized typed-vector constructors eligible for a length literal argument N.
# local
def xao_uniq_typed_vec_ctor_p(s: str) -> bool:
    return (
        al_equal(s, "!i64-vec") or
        (
            al_equal(s, "!f64-vec") or
            (al_equal(s, "!f32-vec") or (al_equal(s, "!i32-vec") or al_equal(s, "!u8-vec")))
        )
    )

# Return true if a form is an exact non-negative integer literal within the length-indexed vector bound (0..1048576).
# local
def xao_valid_vec_len_p(x) -> bool:
    return (numberp(x) and (al_bool((not f64p(x))) and (al_bool((x >= 0)) and al_bool((x <= 1048576)))))

# Wave-T12 #5 / Wave-T21 Pillar C: a vector length slot is a literal, header length variable, or bounded linear length expression.
# local
def xao_vec_len_ctx_p(x, tpset, subst, depth: int) -> bool:
    return xao_t21_vec_len_ctx_p(x, tpset, subst, depth)

# Position legality for a vector length slot (compound lengths allowed at top-level, `(? ...)`, and `fn`; atomic in record fields).
# local
def xao_vec_len_pos_ok_p(x, intarg) -> bool:
    return xao_t21_len_pos_ok_p(x, intarg)

# One header binder is either the element type or a length variable of a vector type, never both.
# local
def xao_vec_elem_len_clash_p(elem, lenx) -> bool:
    return xao_t21_len_mentions_p(elem, lenx)

# Record a header binder occurrence; only names bound by the enclosing generic header matter, since a free symbol
# is rejected elsewhere.
# local
def xao_tyuse_note(s: str, tpset, acc):
    if ((not (tpset is None)) and (s in tpset)):
        return map_put(acc, s, True)
    else:
        return acc

# Follow a symbol through the alias-argument substitution so a binder passed into a generic alias is scored in the
# position the alias actually uses it in, not the position it was written in.
# local
def xao_tyuse_resolve(ty, subst, depth: int):
    if ((depth < 16) and
        al_truthy(xao_non_nil_sym_p(ty)) and
        (not (subst is None)) and
        (string_downcase(str(ty)) in subst)):
        return xao_tyuse_resolve(subst.get(string_downcase(str(ty))), subst, al_wrap((depth + 1)))
    else:
        return ty

# Score a vector length slot (atomic or compound linear expression), resolving through alias substitutions.
# local
def xao_tyuse_len_note(x, subst, tpset, lset):
    return xao_t21_tyuse_len_note(x, subst, tpset, lset)

# Queue every argument of an applied type for scanning in the enclosing substitution scope.
# local
def xao_tyuse_push(args, subst, depth: int, stk):
    if (not pairp(args)):
        return stk
    else:
        return xao_tyuse_push(tail(args), subst, depth, cons([head(args), subst, depth], stk))

# Bind a generic alias's parameters to the concrete arguments at this use site, resolving each argument in the
# caller's own substitution so nested alias applications stay accurate.
# local
def xao_tyuse_bind(aparams, args, subst, acc):
    if ((not pairp(aparams)) or (not pairp(args))):
        return acc
    else:
        return xao_tyuse_bind(tail(aparams), tail(args), subst, map_put(acc, head(aparams), xao_tyuse_resolve(head(args), subst, 0)))

# Explicit-stack scan of a signature's surface types collecting, per header binder, whether it is used as a vector
# LENGTH index and whether it is used as an element or ordinary type, expanding declared generic aliases on the
# way. Returns `(lset . eset)`, or nil when the fuel runs out so the caller can fail safe.
# local
def xao_tyuse_loop(stk, tpset, aliases, fuel: int, lset, eset):
    if (fuel <= 0):
        return None
    elif (stk is None):
        return cons(lset, eset)
    else:
        it = head(stk)
        ty = al_at(it, 0)
        subst = al_at(it, 1)
        depth = al_at(it, 2)
        rem = tail(stk)
        if al_truthy(xao_non_nil_sym_p(ty)):
            s = string_downcase(str(ty))
            if ((not (subst is None)) and (s in subst) and (depth < 24)):
                return xao_tyuse_loop(cons([subst.get(s), None, al_wrap((depth + 1))], rem), tpset, aliases, al_wrap((fuel - 1)), lset, eset)
            else:
                return xao_tyuse_loop(rem, tpset, aliases, al_wrap((fuel - 1)), lset, xao_tyuse_note(s, tpset, eset))
        elif (pairp(ty) and al_truthy(xao_proper_list_p(ty)) and al_truthy(xao_non_nil_sym_p(head(ty)))):
            s = string_downcase(str(head(ty)))
            args = tail(ty)
            argc = xao_proper_list_len(args)
            entry = (aliases.get(s) if ((not (aliases is None)) and (s in aliases)) else None)
            if al_equal(s, "quote"):
                return xao_tyuse_loop(rem, tpset, aliases, al_wrap((fuel - 1)), lset, eset)
            elif ((al_equal(s, "vec") or al_equal(s, "!vec") or al_equal(s, "&vec")) and al_num_eq(argc, 2)):
                return xao_tyuse_loop(cons([head(args), subst, depth], rem), tpset, aliases, al_wrap((fuel - 1)), xao_tyuse_len_note(head(tail(args)), subst, tpset, lset), eset)
            elif (al_truthy(xao_t21_any_packed_vec_ctor_p(s)) and al_num_eq(argc, 1)):
                return xao_tyuse_loop(rem, tpset, aliases, al_wrap((fuel - 1)), xao_tyuse_len_note(head(args), subst, tpset, lset), eset)
            elif ((not (entry is None)) and
                al_eq(al_at(entry, 0), sym("alias")) and
                (depth < 24) and
                al_num_eq(argc, xao_proper_list_len(al_at(entry, 1)))):
                return xao_tyuse_loop(cons([al_at(entry, 2), xao_tyuse_bind(al_at(entry, 1), args, subst, {}), al_wrap((depth + 1))], rem), tpset, aliases, al_wrap((fuel - 1)), lset, eset)
            else:
                return xao_tyuse_loop(xao_tyuse_push(args, subst, depth, rem), tpset, aliases, al_wrap((fuel - 1)), lset, xao_tyuse_note(s, tpset, eset))
        else:
            return xao_tyuse_loop(rem, tpset, aliases, al_wrap((fuel - 1)), lset, eset)

# Return true when any scanned binder is used both ways.
# local
def xao_tyuse_clash_loop(ks: list[str], eset) -> bool:
    if (ks is None):
        return None
    elif (head(ks) in eset):
        return True
    else:
        return xao_tyuse_clash_loop(tail(ks), eset)

# Collect the declared type of every parameter spec (bare, typed or refined) for the signature scan.
# local
def xao_tyuse_param_types(params, acc):
    if (not pairp(params)):
        return acc
    else:
        pt = xao_param_type(head(params))
        return xao_tyuse_param_types(tail(params), (acc if (pt is None) else cons(pt, acc)))

# A header binder that is both a vector length index and an element or ordinary type makes the whole signature
# unclassifiable (`alien-verify` rejects it), so alien-opt must keep such a def verbatim rather than optimize
# around an annotation it cannot read. Fails safe: an exhausted scan budget also reports a clash.
def xao_def_length_clash_p(params, rawret, tpset, aliases) -> bool:
    if ((tpset is None) or (map_keys(tpset) is None)):
        return None
    else:
        tys = xao_tyuse_param_types(params, (None if (rawret is None) else [rawret]))
        r = xao_tyuse_loop(xao_tyuse_push(tys, None, 0, None), tpset, aliases, 4096, {}, {})
        if (r is None):
            return True
        else:
            return xao_tyuse_clash_loop(map_keys(head(r)), tail(r))

# Wave-T12 #4: a singleton symbol literal type `'ok` reads as `(quote ok)`; only a real symbol qualifies, so
# `'nil`, `'t`, `'3`, `'"s"` and `'(a b)` are not singleton symbol types.
# local
def xao_sym_lit_type_p(x) -> bool:
    return (
        (
            (
                (
                    (al_bool((not al_eq(head(tail(x)), True))) and al_bool((al_len(str(head(tail(x)))) > 0)))
                    if al_truthy(xao_non_nil_sym_p(head(tail(x))))
                    else None
                )
                if al_eq(head(x), sym("quote"))
                else None
            )
            if al_truthy(xao_list_len_eq(x, 2))
            else None
        )
        if pairp(x)
        else None
    )

# A singleton symbol type declares one exact symbol value, so it is legal only in parameter, return, union member
# and struct or ADT field positions, never nested inside a container type argument.
# local
def xao_sym_lit_type_pos_p(intarg) -> bool:
    return (al_bool((intarg is None)) or (al_eq(intarg, sym("or")) or al_eq(intarg, sym("field"))))

# Membership test for one quoted symbol among the remaining members of a union type.
# local
def xao_sym_lit_member_p(s, rest) -> bool:
    if (not pairp(rest)):
        return None
    elif (al_truthy(xao_sym_lit_type_p(head(rest))) and al_eq(head(tail(head(rest))), s)):
        return True
    else:
        return xao_sym_lit_member_p(s, tail(rest))

# Does this union member tree contain a singleton symbol literal? A nested union carrying one cannot be checked
# for coverage or duplicates by a flat scan, so a union mixing nesting with singletons is treated as malformed.
# local
def xao_union_has_sym_lit_p(args, depth: int) -> bool:
    if ((not pairp(args)) or (depth >= 16)):
        return None
    elif al_truthy(xao_sym_lit_type_p(head(args))):
        return True
    elif (pairp(head(args)) and
        al_truthy(xao_proper_list_p(head(args))) and
        al_truthy(xao_non_nil_sym_p(head(head(args)))) and
        al_equal(string_downcase(str(head(head(args)))), "or") and
        al_truthy(xao_union_has_sym_lit_p(tail(head(args)), al_wrap((depth + 1))))):
        return True
    else:
        return xao_union_has_sym_lit_p(tail(args), depth)

# A nested union inside a union whose members include singleton symbol literals is rejected, matching the
# verifier, which only reads a FLAT closed union of singleton symbols.
# local
def xao_union_nested_sym_p(args) -> bool:
    if (not pairp(args)):
        return None
    elif (pairp(head(args)) and
        al_truthy(xao_proper_list_p(head(args))) and
        al_truthy(xao_non_nil_sym_p(head(head(args)))) and
        al_equal(string_downcase(str(head(head(args)))), "or") and
        al_truthy(xao_union_has_sym_lit_p(tail(head(args)), 0))):
        return True
    else:
        return xao_union_nested_sym_p(tail(args))

# A union repeating one singleton symbol literal is rejected by the Wave-T12 grammar, so alien-opt treats it as
# malformed and keeps the declaration verbatim rather than optimizing around it.
# local
def xao_or_dup_sym_lit_p(args) -> bool:
    if (not pairp(args)):
        return None
    elif (al_truthy(xao_sym_lit_type_p(head(args))) and
        al_truthy(xao_sym_lit_member_p(head(tail(head(args))), tail(args)))):
        return True
    else:
        return xao_or_dup_sym_lit_p(tail(args))

# Wave-T12 #6: every predicate of a refinement type is a contract form, so a non-pair in the predicate tail means
# the form is an ordinary applied type rather than a refinement.
# local
def xao_refine_preds_p(ps) -> bool:
    if (ps is None):
        return True
    elif (not pairp(ps)):
        return None
    elif (pairp(head(ps)) and (not al_truthy(xao_fl_form_p(head(ps))))):
        return xao_refine_preds_p(tail(ps))
    else:
        return None

# A refinement binder names the refined value itself, so it must be a fresh plain symbol: `t`, an effect sigil, a
# qualified name, a builtin type name or a declared nominal `struct`/`data` name would make the form an ordinary
# applied type instead. Type aliases are per-declaration and do not block binders in other aliases, so
# `(type P (i64 p (>= p 1)))` and `(type Q (i64 p (<= p 10)))` coexist cleanly.
# local
def xao_refine_binder_p(b, cur_al, visiting) -> bool:
    return (
        (
            (
                (
                    lambda s:
                        (
                            al_bool((al_len(s) > 0)) and
                            (
                                al_bool((not al_truthy(xao_str_has_slash(s)))) and
                                (
                                    al_bool((not al_equal(s, "_"))) and
                                    (
                                        al_bool((not al_truthy(xao_builtin_type_name_p(s)))) and
                                        (
                                            al_bool((not al_truthy(xao_builtin_type_ctor_p(s)))) and
                                            (
                                                al_bool((cur_al is None)) or
                                                (
                                                    al_bool((not (s in cur_al))) or
                                                    (
                                                        al_bool((not al_eq(al_at(cur_al.get(s), 0), sym("nominal")))) or
                                                        (al_bool((not (visiting is None))) and al_bool((s in visiting)))
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                )(string_downcase(str(b)))
                if (not al_truthy(xao_sym_bang_p(b)))
                else None
            )
            if (not al_eq(b, True))
            else None
        )
        if al_truthy(xao_non_nil_sym_p(b))
        else None
    )

# A refinement type expression is `(Base binder pred ...)` of length >= 3; alien-opt recognizes the shape only to
# accept it, keeps every predicate verbatim and never reasons about any of them.
# local
def xao_refine_type_form_p(expr, cur_al, visiting) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            xao_refine_preds_p(tail(tail(expr)))
                            if al_truthy(xao_refine_binder_p(head(tail(expr)), cur_al, visiting))
                            else None
                        )
                        if al_truthy(xao_non_nil_sym_p(head(expr)))
                        else None
                    )
                    if (xao_proper_list_len(tail(tail(expr))) <= 64)
                    else None
                )
                if (xao_proper_list_len(expr) >= 3)
                else None
            )
            if al_truthy(xao_proper_list_p(expr))
            else None
        )
        if pairp(expr)
        else None
    )

# A refinement TYPE is confined to an alias target and to struct or ADT fields. Written directly as a parameter
# or return type it is shape-identical to a parameterized type application, so alien-verify and alien-lean reject
# it and alien-opt must treat the def carrying one as unclassifiable and keep it verbatim. No declaration target
# is being read at a parameter or return position, so no binder is exempt from the shadowing rule here.
def xao_inline_refine_type_p(ty, tpset, tctx) -> bool:
    al = xao_tctx_aliases(tctx)
    return (
        (
            (
                (
                    (
                        lambda s:
                            (
                                al_or(xao_refine_base_known_p(s, tpset, al), lambda: xao_builtin_type_ctor_p(s))
                                if (not al_truthy(xao_decl_generic_head_p(s, al)))
                                else None
                            )
                    )(string_downcase(str(head(ty))))
                    if al_truthy(xao_refine_type_form_p(ty, al, None))
                    else None
                )
                if al_truthy(xao_non_nil_sym_p(head(ty)))
                else None
            )
            if al_truthy(xao_proper_list_p(ty))
            else None
        )
        if pairp(ty)
        else None
    )

# A refinement rides on a parameter, return or field declaration; a nested container position cannot discharge the
# predicate, so refinements stay rejected there exactly as a length index is.
# local
def xao_refine_type_pos_p(intarg) -> bool:
    return (al_bool((intarg is None)) or al_eq(intarg, sym("field")))

# A head naming a declared generic alias or nominal type is an ordinary type application with arguments, never a
# refinement over a 0-arity base.
# local
def xao_decl_generic_head_p(s: str, cur_al) -> bool:
    return (
        al_bool((not (cur_al is None))) and
        (al_bool((s in cur_al)) and al_bool((not (al_at(cur_al.get(s), 1) is None))))
    )

# A refinement base is 0-arity: a builtin type name, an in-scope type parameter, or a declared 0-arity alias or
# nominal type. Anything else is only a base when the file may name user types at all.
# local
def xao_refine_base_known_p(s: str, tpset, cur_al) -> bool:
    return al_or(
        xao_builtin_type_name_p(s),
        lambda: (
            (al_bool((not (tpset is None))) and al_bool((s in tpset))) or
            (
                al_bool((not (cur_al is None))) and
                (al_bool((s in cur_al)) and al_bool((al_at(cur_al.get(s), 1) is None)))
            )
        )
    )

# Every predicate heads with a comparison, boolean or type-test operator. Required only of a refinement over an
# UNDECLARED user base, where the shape is otherwise indistinguishable from a malformed applied type, so a
# previously rejected form such as `(MyType a (!vec i64))` keeps failing closed.
# local
def xao_refine_preds_strict_p(ps) -> bool:
    if (ps is None):
        return True
    elif (not pairp(ps)):
        return None
    elif al_truthy(xao_ret_pred_head_p(head(ps))):
        return xao_refine_preds_strict_p(tail(ps))
    else:
        return None

# Guard the refinement reading of an applied form: a known 0-arity base accepts any contract predicate, while an
# undeclared user base must neither be an expression, effect or definition head nor carry non-predicate arguments.
# local
def xao_refine_head_ok_p(s: str, tpset, cur_al) -> bool:
    return xao_refine_base_known_p(s, tpset, cur_al)

# Recognize built-in parameterized type constructors including length-indexed typed vectors.
def xao_builtin_type_ctor_p(s):
    return (
        True
        if al_equal(s, "vec")
        else (
            True
            if al_equal(s, "!vec")
            else (
                True
                if al_equal(s, "&vec")
                else (
                    True
                    if al_equal(s, "list")
                    else (
                        True
                        if al_equal(s, "pvec")
                        else (
                            True
                            if al_equal(s, "map")
                            else (
                                True
                                if al_equal(s, "!map")
                                else (
                                    True
                                    if al_equal(s, "pair")
                                    else (
                                        True
                                        if al_equal(s, "values")
                                        else (
                                            True
                                            if al_equal(s, "fn")
                                            else (
                                                True
                                                if al_equal(s, "struct")
                                                else (
                                                    True
                                                    if al_equal(s, "?")
                                                    else (
                                                        True
                                                        if al_equal(s, "tuple")
                                                        else (
                                                            True
                                                            if al_equal(s, "future")
                                                            else (
                                                                True
                                                                if al_equal(s, "pid")
                                                                else (True if al_equal(s, "or") else xao_t21_any_packed_vec_ctor_p(s))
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

# Extract the effect-parameter set from a bare `epset` map, a `(epset . aliases)` pair, or a `#(tctx epset aliases tpset [ctors])` vector.
def xao_tctx_epset(tctx):
    if (vecp(tctx) and (al_len(tctx) >= 4) and al_eq(al_at(tctx, 0), sym("tctx"))):
        return al_at(tctx, 1)
    elif pairp(tctx):
        return head(tctx)
    else:
        return tctx

# Extract the type-declaration map from a type context pair or vector, or nil for a bare `epset` map.
def xao_tctx_aliases(tctx):
    if (vecp(tctx) and (al_len(tctx) >= 4) and al_eq(al_at(tctx, 0), sym("tctx"))):
        return al_at(tctx, 2)
    elif pairp(tctx):
        return tail(tctx)
    else:
        return None

# Extract the enclosing value type-parameter set from a `#(tctx epset aliases tpset [ctors])` vector, or nil otherwise.
# local
def xao_tctx_tpset(tctx):
    if (vecp(tctx) and (al_len(tctx) >= 4) and al_eq(al_at(tctx, 0), sym("tctx"))):
        return al_at(tctx, 3)
    else:
        return None

# Remove every key in `ks` from an alias map so generic function type parameters shadow same-named top-level aliases.
# local
def xao_del_str_keys_loop(ks: list[Any], al):
    if (ks is None):
        return al
    else:
        return xao_del_str_keys_loop(tail(ks), map_del(al, head(ks)))

# Return `aliases` with any names bound by `tpset` removed (O(1) no-op when `tpset` is empty).
def xao_aliases_without_tpset(aliases, tpset):
    if ((aliases is None) or (tpset is None) or al_num_eq(al_len(tpset), 0)):
        return aliases
    else:
        return xao_del_str_keys_loop(map_keys(tpset), aliases)

# Extract the caller-scoped alias map from `tctx` with any enclosing generic type parameters shadowed out.
def xao_tctx_caller_aliases(tctx):
    return xao_aliases_without_tpset(xao_tctx_aliases(tctx), xao_tctx_tpset(tctx))

# Extract the cached ADT/struct constructor index from `tctx`, building it from `aliases` on demand when absent.
def xao_tctx_ctors(tctx):
    if (vecp(tctx) and
        (al_len(tctx) >= 5) and
        al_eq(al_at(tctx, 0), sym("tctx")) and
        (not (al_at(tctx, 4) is None))):
        return al_at(tctx, 4)
    else:
        al = xao_tctx_aliases(tctx)
        if (al is None):
            return {}
        else:
            return xao_build_ctors_from_aliases(al)

# Build a compact `(epset . aliases)` type context pair (nil when both components are absent).
def xao_make_tctx(epset, aliases):
    if ((epset is None) and (aliases is None)):
        return None
    else:
        return cons(epset, aliases)

# Build a full type context carrying effect params, top-level type declarations, and enclosing value type params.
# local
def xao_make_tctx_full(epset, aliases, tpset):
    if ((epset is None) and (aliases is None) and (tpset is None)):
        return None
    elif (tpset is None):
        return cons(epset, aliases)
    else:
        return [sym("tctx"), epset, aliases, tpset]

# Build a full type context also carrying the precomputed ADT/struct constructor index for match-binder typing.
# local
def xao_make_tctx_full_ctors(epset, aliases, tpset, ctors):
    if (ctors is None):
        return xao_make_tctx_full(epset, aliases, tpset)
    else:
        return [sym("tctx"), epset, aliases, tpset, ctors]

# Iterative worklist checking that an `(or ...)` union contains at least one non-nil member after flattening nested `(or ...)`.
def xao_or_has_non_nil_loop(stk) -> bool:
    if (stk is None):
        return None
    else:
        e = head(stk)
        rem = tail(stk)
        if (e is None):
            return xao_or_has_non_nil_loop(rem)
        elif (pairp(e) and
            al_truthy(xao_proper_list_p(e)) and
            symbolp(head(e)) and
            (not (head(e) is None)) and
            al_equal(string_downcase(str(head(e))), "or")):
            return xao_or_has_non_nil_loop(xao_append_fast(tail(e), rem))
        else:
            return True

# Return true if a union member list contains at least one non-nil type member (rejecting all-nil `(or nil nil)`).
def xao_or_has_non_nil_p(args) -> bool:
    return xao_or_has_non_nil_loop(args)

# Lowercase a list of type-parameter symbols into a string list for generic alias instantiation.
def xao_lower_syms_loop(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xao_lower_syms_loop(tail(xs), cons(string_downcase(str(head(xs))), acc))

# Push type arguments onto an explicit validation worklist tagged with inner-argument context.
def xao_push_targs_tag[A, B](xs: list[A], tag: B, stk: list[tuple[A, B]]) -> list[tuple[A, B]]:
    if (xs is None):
        return stk
    else:
        return xao_push_targs_tag(tail(xs), tag, cons(cons(head(xs), tag), stk))

# Push type arguments onto the alias-aware validation worklist, preserving each item's subst, visiting set, depth, and active decl table.
def xao_push_targs_ctx(xs, tag, subst, visiting, depth: int, stk):
    if (xs is None):
        return stk
    else:
        return xao_push_targs_ctx(tail(xs), tag, subst, visiting, depth, cons([head(xs), tag, subst, visiting, depth, None], stk))

# Push type arguments onto the alias-aware worklist with an explicit active declaration table `cur-al`.
# local
def xao_push_targs_ctx_al(xs, tag, subst, visiting, depth: int, cur_al, stk):
    if (xs is None):
        return stk
    else:
        return xao_push_targs_ctx_al(tail(xs), tag, subst, visiting, depth, cur_al, cons([head(xs), tag, subst, visiting, depth, cur_al], stk))

# Convert a legacy `(expr . intarg)` stack list into alias-aware worklist entries.
def xao_lift_targs_stk(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        it = head(xs)
        return xao_lift_targs_stk(tail(xs), cons([head(it), tail(it), None, {}, 0, None], acc))

# Validate a single effect symbol (concrete cap or in-scope/substituted effect variable) under `epset` and alias `subst`.
# local
def xao_valid_eff_sym_ctx_p(sym_2, epset, subst, depth: int) -> bool:
    if al_truthy(xao_valid_cap_sym_p(sym_2)):
        return True
    elif (not al_truthy(xao_eparam_sym_p(sym_2))):
        return None
    else:
        low = string_downcase(str(sym_2))
        if ((not (subst is None)) and (low in subst)):
            if (depth >= 32):
                return None
            else:
                bnd = subst.get(low)
                if al_eq(al_at(bnd, 3), sym("eff")):
                    return xao_valid_fn_eff_spec_ctx_p(al_at(bnd, 0), epset, al_at(bnd, 1), al_wrap((depth + 1)))
                else:
                    return None
        elif ((not (epset is None)) and (low in epset)):
            return True
        else:
            return None

# Validate every entry of a parenthesized effect list `(!io !e ...)` under `epset` and alias `subst`.
# local
def xao_valid_eff_list_ctx_p(xs, epset, subst, depth: int) -> bool:
    if (xs is None):
        return True
    elif (pairp(xs) and al_truthy(xao_valid_eff_sym_ctx_p(head(xs), epset, subst, depth))):
        return xao_valid_eff_list_ctx_p(tail(xs), epset, subst, depth)
    else:
        return None

# Validate an effect spec (`()`, `!pure`, `!cap`, in-scope/substituted `!e`, or `(!c1 !e ...)`) under `epset` and alias `subst`.
# local
def xao_valid_fn_eff_spec_ctx_p(eff, epset, subst, depth: int) -> bool:
    if (eff is None):
        return True
    elif (symbolp(eff) and al_equal(string_downcase(str(eff)), "!pure")):
        return True
    elif al_truthy(xao_valid_eff_sym_ctx_p(eff, epset, subst, depth)):
        return True
    elif (pairp(eff) and al_truthy(xao_valid_eff_list_ctx_p(eff, epset, subst, depth))):
        return True
    else:
        return None

# Push union arguments onto the substitution-aware non-nil union checker worklist.
# local
def xao_push_or_ctx_args(xs, subst, visiting, depth: int, aliases, stk):
    if (xs is None):
        return stk
    else:
        return xao_push_or_ctx_args(tail(xs), subst, visiting, depth, aliases, cons([head(xs), subst, visiting, depth, aliases], stk))

# Bind alias parameters for substitution-aware union non-nil checking without mutating caller state.
# local
def xao_bind_or_subst(aparams, args, caller_subst, caller_vis, caller_al, acc):
    if ((aparams is None) or (args is None)):
        return acc
    else:
        ap = head(aparams)
        kind = (sym("eff") if ((al_len(ap) > 0) and al_num_eq(al_at(ap, 0), 33)) else sym("val"))
        return xao_bind_or_subst(tail(aparams), tail(args), caller_subst, caller_vis, caller_al, map_put(acc, ap, [head(args), caller_subst, caller_vis, kind, caller_al]))

# Iterative worklist checking that an `(or ...)` union contains at least one non-nil member after alias and subst expansion.
# local
def xao_or_has_non_nil_ctx_loop(stk) -> bool:
    if (stk is None):
        return None
    else:
        it = head(stk)
        e = al_at(it, 0)
        subst = al_at(it, 1)
        visiting = al_at(it, 2)
        depth = al_at(it, 3)
        aliases = al_at(it, 4)
        rem = tail(stk)
        if (e is None):
            return xao_or_has_non_nil_ctx_loop(rem)
        elif (symbolp(e) and (not (e is None))):
            s = string_downcase(str(e))
            if ((not (subst is None)) and (s in subst)):
                if (depth >= 32):
                    return None
                else:
                    bnd = subst.get(s)
                    return xao_or_has_non_nil_ctx_loop(cons([al_at(bnd, 0), al_at(bnd, 1), al_at(bnd, 2), al_wrap((depth + 1)), al_at(bnd, 4)], rem))
            elif ((not (aliases is None)) and (s in aliases)):
                entry = aliases.get(s)
                if (al_eq(al_at(entry, 0), sym("alias")) and (al_at(entry, 1) is None)):
                    if ((depth >= 32) or (s in visiting)):
                        return None
                    else:
                        eal = (al_at(entry, 3) if ((al_len(entry) > 3) and (not (al_at(entry, 3) is None))) else aliases)
                        return xao_or_has_non_nil_ctx_loop(cons([al_at(entry, 2), None, map_put(visiting, s, True), al_wrap((depth + 1)), eal], rem))
                else:
                    return True
            else:
                return True
        elif (pairp(e) and al_truthy(xao_proper_list_p(e)) and symbolp(head(e)) and (not (head(e) is None))):
            s = string_downcase(str(head(e)))
            args = tail(e)
            if al_equal(s, "or"):
                return xao_or_has_non_nil_ctx_loop(xao_push_or_ctx_args(reverse(args), subst, visiting, depth, aliases, rem))
            elif ((not (aliases is None)) and (s in aliases)):
                entry = aliases.get(s)
                if (al_eq(al_at(entry, 0), sym("alias")) and
                    (not (al_at(entry, 1) is None)) and
                    al_num_eq(xao_proper_list_len(args), xao_proper_list_len(al_at(entry, 1)))):
                    if ((depth >= 32) or (s in visiting)):
                        return None
                    else:
                        bs = xao_bind_or_subst(al_at(entry, 1), args, subst, visiting, aliases, {})
                        eal = (al_at(entry, 3) if ((al_len(entry) > 3) and (not (al_at(entry, 3) is None))) else aliases)
                        return xao_or_has_non_nil_ctx_loop(cons([al_at(entry, 2), bs, map_put(visiting, s, True), al_wrap((depth + 1)), eal], rem))
                else:
                    return True
            else:
                return True
        else:
            return True

# Return true if a union member list contains at least one non-nil member after expanding aliases and generic substitutions.
# local
def xao_or_has_non_nil_ctx_p(args, subst, visiting, depth: int, aliases) -> bool:
    return xao_or_has_non_nil_ctx_loop(xao_push_or_ctx_args(reverse(args), subst, visiting, depth, aliases, None))

# Bind generic alias parameters to concrete arguments, validating `!e` slots as effect specs and queueing value slots for eager validation in the caller's scope.
# local
def xao_bind_alias_subst_eff(aparams, args, epset, caller_subst, caller_vis, caller_al, depth: int, acc, stk):
    if ((aparams is None) and (args is None)):
        return [True, acc, stk]
    elif ((aparams is None) or (args is None)):
        return [None, acc, stk]
    else:
        ap = head(aparams)
        arg = head(args)
        if ((al_len(ap) > 0) and al_num_eq(al_at(ap, 0), 33)):
            if al_truthy(xao_valid_fn_eff_spec_ctx_p(arg, epset, caller_subst, depth)):
                return xao_bind_alias_subst_eff(tail(aparams), tail(args), epset, caller_subst, caller_vis, caller_al, depth, map_put(acc, ap, [arg, caller_subst, caller_vis, sym("eff"), caller_al]), stk)
            else:
                return [None, acc, stk]
        else:
            return xao_bind_alias_subst_eff(tail(aparams), tail(args), epset, caller_subst, caller_vis, caller_al, depth, map_put(acc, ap, [arg, caller_subst, caller_vis, sym("val"), caller_al]), cons([arg, True, caller_subst, caller_vis, al_wrap((depth + 1)), caller_al], stk))

# Validate concrete arguments against a declared struct/data parameter list, checking `!e` slots as effect specs and queueing value slots.
# local
def xao_push_nominal_args(aparams, args, epset, subst, visiting, cur_al, depth: int, stk):
    if ((aparams is None) and (args is None)):
        return cons(True, stk)
    elif ((aparams is None) or (args is None)):
        return cons(None, stk)
    else:
        ap = head(aparams)
        arg = head(args)
        if ((al_len(ap) > 0) and al_num_eq(al_at(ap, 0), 33)):
            if al_truthy(xao_valid_fn_eff_spec_ctx_p(arg, epset, subst, depth)):
                return xao_push_nominal_args(tail(aparams), tail(args), epset, subst, visiting, cur_al, depth, stk)
            else:
                return cons(None, stk)
        else:
            return xao_push_nominal_args(tail(aparams), tail(args), epset, subst, visiting, cur_al, depth, cons([arg, True, subst, visiting, depth, cur_al], stk))

# Bind generic alias parameters to their concrete argument expressions, capturing the caller's substitution map per arg.
def xao_bind_alias_subst(aparams, args, caller_subst, acc):
    r = xao_bind_alias_subst_eff(aparams, args, None, caller_subst, {}, None, 0, acc, None)
    return cons(al_at(r, 0), al_at(r, 1))

# Follow top-level `(type ...)` aliases (with cycle and depth guard) to test whether a type resolves to `list` or `(list T)`.
def xao_expand_alias_for_list_loop(ty, aliases, visiting, depth: int) -> bool:
    if al_truthy(xao_list_type_p(ty)):
        return True
    elif ((aliases is None) or (depth >= 32)):
        return None
    elif (symbolp(ty) and (not (ty is None))):
        s = string_downcase(str(ty))
        if ((s in visiting) or (not (s in aliases))):
            return None
        else:
            entry = aliases.get(s)
            if (al_eq(al_at(entry, 0), sym("alias")) and (al_at(entry, 1) is None)):
                eal = (al_at(entry, 3) if ((al_len(entry) > 3) and (not (al_at(entry, 3) is None))) else aliases)
                return xao_expand_alias_for_list_loop(al_at(entry, 2), eal, map_put(visiting, s, True), al_wrap((depth + 1)))
            else:
                return None
    elif (pairp(ty) and
        al_truthy(xao_proper_list_p(ty)) and
        symbolp(head(ty)) and
        (not (head(ty) is None))):
        s = string_downcase(str(head(ty)))
        argc = xao_proper_list_len(tail(ty))
        if ((s in visiting) or (not (s in aliases))):
            return None
        else:
            entry = aliases.get(s)
            if (al_eq(al_at(entry, 0), sym("alias")) and al_num_eq(argc, xao_proper_list_len(al_at(entry, 1)))):
                eal = (al_at(entry, 3) if ((al_len(entry) > 3) and (not (al_at(entry, 3) is None))) else aliases)
                return xao_expand_alias_for_list_loop(al_at(entry, 2), eal, map_put(visiting, s, True), al_wrap((depth + 1)))
            else:
                return None
    else:
        return None

# Return true when `ty` is directly a list type or expands via `aliases` to `list` or `(list T)`.
def xao_expand_alias_for_list_p(ty, aliases) -> bool:
    return xao_expand_alias_for_list_loop(ty, aliases, {}, 0)

# Return true if a lowercased name is reserved and cannot be redefined by `(type ...)`, `(struct ...)`, or `(data ...)`.
def xao_reserved_type_alias_name_p(s: str) -> bool:
    return al_or(
        xao_builtin_type_name_p(s),
        lambda: al_or(
            xao_builtin_type_ctor_p(s),
            lambda: (
                True
                if al_equal(s, "_")
                else (
                    True
                    if al_equal(s, "data")
                    else (
                        True
                        if al_equal(s, "module")
                        else (
                            True
                            if al_equal(s, "import")
                            else (
                                True
                                if al_equal(s, "type")
                                else (
                                    True
                                    if al_equal(s, "record")
                                    else (True if al_equal(s, "dyn") else (True if al_equal(s, "pack-dyn") else xao_t15_space_name_p(s)))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Explicit-stack validator checking well-formedness, arity, effect specs, length-indexed vectors, and declaration-aware expansion.
def xao_type_expr_loop_eff_ctx(stk, tpset, epset, allow_user, aliases):
    if (stk is None):
        return True
    else:
        item = head(stk)
        expr = al_at(item, 0)
        intarg = al_at(item, 1)
        subst = al_at(item, 2)
        visiting = al_at(item, 3)
        depth = al_at(item, 4)
        cur_al = (al_at(item, 5) if ((al_len(item) > 5) and (not (al_at(item, 5) is None))) else aliases)
        rem = tail(stk)
        if al_truthy(xao_fl_form_p(expr)):
            return None
        elif (expr is None):
            if (al_eq(intarg, sym("or")) or
                al_eq(intarg, sym("or-nested")) or
                al_eq(intarg, sym("uarg")) or
                al_eq(intarg, sym("field"))):
                return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
            else:
                return None
        elif (symbolp(expr) and (not (expr is None))):
            return xao_type_expr_sym_step(expr, intarg, subst, visiting, depth, cur_al, rem, tpset, epset, allow_user, aliases)
        elif (pairp(expr) and
            al_truthy(xao_proper_list_p(expr)) and
            symbolp(head(expr)) and
            (not (head(expr) is None))):
            return xao_type_expr_app_step(expr, intarg, subst, visiting, depth, cur_al, rem, tpset, epset, allow_user, aliases)
        else:
            return None

# Validates one symbol type atom popped by xao-type-expr-loop-eff-ctx (substitution, effect var, builtin,
# type param, alias or user type) and continues with the remaining stack, or returns nil.
def xao_type_expr_sym_step(expr, intarg, subst, visiting, depth, cur_al, rem, tpset, epset, allow_user, aliases):
    s = string_downcase(str(expr))
    if ((not (subst is None)) and (s in subst)):
        if (depth >= 32):
            return None
        else:
            bnd = subst.get(s)
            bkind = al_at(bnd, 3)
            eff_intarg = (True if (al_eq(bkind, sym("val")) and al_eq(intarg, sym("uarg"))) else (sym("bad") if (al_eq(bkind, sym("eff")) and (not al_eq(intarg, sym("uarg")))) else intarg))
            if al_eq(eff_intarg, sym("bad")):
                return None
            else:
                return xao_type_expr_loop_eff_ctx(cons(
                    [al_at(bnd, 0), eff_intarg, al_at(bnd, 1), al_at(bnd, 2), al_wrap((depth + 1)), al_at(bnd, 4)],
                    rem
                ), tpset, epset, allow_user, aliases)
    elif ((al_len(s) >= 1) and al_num_eq(al_at(s, 0), 33)):
        if ((intarg is None) and
            (((al_len(s) > 1) and al_truthy(xao_type_fbip_base_p(al_sub(s, 1, al_len(s))))) or
                al_truthy(xao_t21a_bang_newtype_p(s, cur_al)))):
            return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
        elif (al_eq(intarg, sym("uarg")) and
            al_truthy(xao_valid_fn_eff_spec_ctx_p(expr, epset, subst, depth))):
            return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
        else:
            return None
    elif ((intarg is None) and (al_equal(s, "&vec") or al_truthy(xao_t21_bor_typed_vec_ctor_p(s)))):
        return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
    elif al_truthy(xao_builtin_type_name_p(s)):
        if (al_equal(s, "values") or
            al_equal(s, "struct") or
            al_equal(s, "t") or
            al_equal(s, "nil") or
            al_equal(s, "?") or
            al_equal(s, "tuple") or
            al_equal(s, "or")):
            return None
        else:
            return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
    elif ((not (tpset is None)) and (s in tpset)):
        return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
    elif ((not (cur_al is None)) and (s in cur_al)):
        entry = cur_al.get(s)
        if (not (al_at(entry, 1) is None)):
            return None
        elif al_eq(al_at(entry, 0), sym("alias")):
            if ((depth >= 32) or (s in visiting)):
                return None
            else:
                eal = (al_at(entry, 3) if ((al_len(entry) > 3) and (not (al_at(entry, 3) is None))) else cur_al)
                return xao_type_expr_loop_eff_ctx(cons([al_at(entry, 2), intarg, None, map_put(visiting, s, True), al_wrap((depth + 1)), eal], rem), tpset, epset, allow_user, aliases)
        else:
            return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
    elif (al_truthy(allow_user) and
        (al_len(s) > 0) and
        (not al_truthy(xao_str_has_slash(s))) and
        (not al_equal(s, "_")) and
        (not al_equal(s, "record")) and
        (not al_truthy(xao_t15_space_name_p(s))) and
        (not al_equal(s, "data")) and
        (not al_equal(s, "module")) and
        (not al_equal(s, "import")) and
        (not al_equal(s, "type"))):
        return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
    else:
        return None

# Validates one applied type form popped by xao-type-expr-loop-eff-ctx (effect spec, container ctor, fn,
# or alias/nominal/user application) and continues with its args pushed, or returns nil.
def xao_type_expr_app_step(expr, intarg, subst, visiting, depth, cur_al, rem, tpset, epset, allow_user, aliases):
    hd = head(expr)
    s = string_downcase(str(hd))
    args = tail(expr)
    argc = xao_proper_list_len(args)
    if (al_eq(intarg, sym("uarg")) and
        al_truthy(xao_sym_bang_p(hd)) and
        (not al_equal(s, "!vec")) and
        (not al_equal(s, "!map")) and
        (not al_truthy(xao_uniq_typed_vec_ctor_p(s)))):
        if al_truthy(xao_valid_fn_eff_spec_ctx_p(expr, epset, subst, depth)):
            return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
        else:
            return None
    elif al_equal(s, "quote"):
        if (al_truthy(xao_sym_lit_type_pos_p(intarg)) and al_truthy(xao_sym_lit_type_p(expr))):
            return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
        else:
            return None
    elif al_equal(s, "dyn"):
        payload = xao_t18b_dyn_types(args)
        return (
            xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(payload, sym("field"), subst, visiting, depth, cur_al, rem), tpset, epset, allow_user, aliases)
            if (not al_eq(payload, sym("bad")))
            else None
        )
    elif al_truthy(xao_t15_rec_head_p(hd)):
        fts = xao_t15_rec_app_fields(expr, intarg, tpset)
        if al_eq(fts, sym("bad")):
            return None
        else:
            return xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(fts), sym("field"), subst, visiting, depth, cur_al, rem), tpset, epset, allow_user, aliases)
    elif (al_truthy(xao_refine_type_pos_p(intarg)) and
        al_truthy(xao_builtin_type_ctor_p(s)) and
        al_truthy(xao_refine_type_form_p(expr, cur_al, visiting)) and
        al_truthy(xao_refine_preds_strict_p(tail(tail(expr))))):
        return xao_type_expr_loop_eff_ctx(cons([hd, intarg, subst, visiting, depth, cur_al], rem), tpset, epset, allow_user, aliases)
    elif (al_equal(s, "!vec") or al_equal(s, "&vec")):
        if ((intarg is None) and al_num_eq(argc, 1)):
            return xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(args), True, subst, visiting, depth, cur_al, rem), tpset, epset, allow_user, aliases)
        elif ((intarg is None) and
            al_num_eq(argc, 2) and
            al_truthy(xao_vec_len_ctx_p(head(tail(args)), tpset, subst, 0)) and
            (not al_truthy(xao_vec_elem_len_clash_p(head(args), head(tail(args)))))):
            return xao_type_expr_loop_eff_ctx(cons([head(args), True, subst, visiting, depth, cur_al], rem), tpset, epset, allow_user, aliases)
        else:
            return None
    elif al_equal(s, "!map"):
        if ((intarg is None) and al_num_eq(argc, 2)):
            return xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(args), True, subst, visiting, depth, cur_al, rem), tpset, epset, allow_user, aliases)
        else:
            return None
    elif (al_truthy(xao_uniq_typed_vec_ctor_p(s)) or al_truthy(xao_t21_bor_typed_vec_ctor_p(s))):
        if ((intarg is None) and
            al_num_eq(argc, 1) and
            al_truthy(xao_vec_len_ctx_p(head(args), tpset, subst, 0))):
            return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
        else:
            return None
    elif al_equal(s, "vec"):
        if al_num_eq(argc, 1):
            return xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(args), True, subst, visiting, depth, cur_al, rem), tpset, epset, allow_user, aliases)
        elif (al_num_eq(argc, 2) and
            al_truthy(xao_vec_len_ctx_p(head(tail(args)), tpset, subst, 0)) and
            al_truthy(xao_vec_len_pos_ok_p(head(tail(args)), intarg)) and
            (not al_truthy(xao_vec_elem_len_clash_p(head(args), head(tail(args)))))):
            return xao_type_expr_loop_eff_ctx(cons([head(args), True, subst, visiting, depth, cur_al], rem), tpset, epset, allow_user, aliases)
        else:
            return None
    elif al_truthy(xao_typed_vec_ctor_p(s)):
        if (al_num_eq(argc, 1) and
            al_truthy(xao_vec_len_ctx_p(head(args), tpset, subst, 0)) and
            al_truthy(xao_vec_len_pos_ok_p(head(args), intarg))):
            return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
        else:
            return None
    elif (al_equal(s, "list") or
        al_equal(s, "pvec") or
        al_equal(s, "?") or
        al_equal(s, "future") or
        al_equal(s, "pid")):
        if al_num_eq(argc, 1):
            return xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(args), (sym("opt") if (al_equal(s, "?") and (intarg is None)) else True), subst, visiting, depth, cur_al, rem), tpset, epset, allow_user, aliases)
        else:
            return None
    elif al_equal(s, "or"):
        if ((argc >= 2) and
            ((argc <= 512) or (not al_truthy(xao_union_has_sym_lit_p(args, 0)))) and
            (not al_truthy(xao_or_dup_sym_lit_p(args))) and
            (not al_truthy(xao_union_nested_sym_p(args))) and
            al_truthy(xao_or_has_non_nil_ctx_p(args, subst, visiting, depth, cur_al))):
            return xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(args), (sym("or") if al_truthy(xao_sym_lit_type_pos_p(intarg)) else sym("or-nested")), subst, visiting, depth, cur_al, rem), tpset, epset, allow_user, aliases)
        else:
            return None
    elif (al_equal(s, "map") or al_equal(s, "pair")):
        if al_num_eq(argc, 2):
            return xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(args), True, subst, visiting, depth, cur_al, rem), tpset, epset, allow_user, aliases)
        else:
            return None
    elif al_equal(s, "values"):
        if ((intarg is None) and (argc >= 1)):
            return xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(args), True, subst, visiting, depth, cur_al, rem), tpset, epset, allow_user, aliases)
        else:
            return None
    elif al_equal(s, "tuple"):
        if (argc >= 1):
            return xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(args), True, subst, visiting, depth, cur_al, rem), tpset, epset, allow_user, aliases)
        else:
            return None
    elif al_equal(s, "struct"):
        if (al_num_eq(argc, 1) and
            symbolp(head(args)) and
            (not (head(args) is None)) and
            (al_len(str(head(args))) > 0) and
            (not al_truthy(xao_sym_bang_p(head(args))))):
            return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases)
        else:
            return None
    elif al_equal(s, "fn"):
        if (al_num_eq(argc, 2) and al_truthy(xao_proper_list_p(head(args)))):
            return xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(head(args)), (sym("fn") if (intarg is None) else True), subst, visiting, depth, cur_al, cons(
                [head(tail(args)), (sym("fn") if (intarg is None) else True), subst, visiting, depth, cur_al],
                rem
            )), tpset, epset, allow_user, aliases)
        elif (al_num_eq(argc, 3) and
            al_truthy(xao_proper_list_p(head(args))) and
            al_truthy(xao_valid_fn_eff_spec_ctx_p(nth(2, args), epset, subst, depth))):
            return xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(head(args)), (sym("fn") if (intarg is None) else True), subst, visiting, depth, cur_al, cons(
                [head(tail(args)), (sym("fn") if (intarg is None) else True), subst, visiting, depth, cur_al],
                rem
            )), tpset, epset, allow_user, aliases)
        else:
            return None
    elif (al_truthy(xao_refine_type_pos_p(intarg)) and
        al_truthy(xao_refine_type_form_p(expr, cur_al, visiting)) and
        (not al_truthy(xao_decl_generic_head_p(s, cur_al))) and
        al_truthy(xao_refine_head_ok_p(s, tpset, cur_al))):
        return xao_type_expr_loop_eff_ctx(cons([hd, intarg, subst, visiting, depth, cur_al], rem), tpset, epset, allow_user, aliases)
    elif ((not (cur_al is None)) and (s in cur_al)):
        entry = cur_al.get(s)
        aparams = al_at(entry, 1)
        if (aparams is None):
            return None
        elif al_eq(al_at(entry, 0), sym("alias")):
            if ((depth >= 32) or (s in visiting)):
                return None
            else:
                bs = xao_bind_alias_subst_eff(aparams, args, epset, subst, visiting, cur_al, depth, {}, rem)
                if (al_at(bs, 0) is None):
                    return None
                else:
                    eal = (al_at(entry, 3) if ((al_len(entry) > 3) and (not (al_at(entry, 3) is None))) else cur_al)
                    return xao_type_expr_loop_eff_ctx(cons(
                        [al_at(entry, 2), intarg, al_at(bs, 1), map_put(visiting, s, True), al_wrap((depth + 1)), eal],
                        al_at(bs, 2)
                    ), tpset, epset, allow_user, aliases)
        else:
            nr = xao_push_nominal_args(aparams, args, epset, subst, visiting, cur_al, depth, rem)
            if (head(nr) is None):
                return None
            else:
                return xao_type_expr_loop_eff_ctx(tail(nr), tpset, epset, allow_user, aliases)
    elif (al_truthy(allow_user) and
        (argc >= 1) and
        (al_len(s) > 0) and
        (not al_truthy(xao_str_has_slash(s))) and
        (not al_num_eq(al_at(s, 0), 33)) and
        (not al_truthy(xao_t15_space_name_p(s))) and
        (not al_truthy(xao_builtin_type_name_p(s))) and
        (not al_equal(s, "_")) and
        (not al_equal(s, "data")) and
        (not al_equal(s, "module")) and
        (not al_equal(s, "import")) and
        (not al_equal(s, "type")) and
        (not al_truthy(xao_ret_pred_head_p(expr))) and
        (not al_truthy(xao_pure_op_p(hd))) and
        (not al_truthy(xao_special_opaque_head_p(hd))) and
        (not al_truthy(xao_defun_head_p(hd))) and
        (not al_eq(hd, sym("if")))):
        return xao_type_expr_loop_eff_ctx(xao_push_targs_ctx_al(reverse(args), sym("uarg"), subst, visiting, depth, cur_al, rem), tpset, epset, allow_user, aliases)
    else:
        return None

# Explicit-stack validator checking syntactic well-formedness, arity, and effect specs of surface type expressions (accepting bare `epset`, `(epset . aliases)`, or full `tctx`).
def xao_type_expr_loop_eff(stk, tpset, tctx, allow_user):
    eff_tpset = (xao_tctx_tpset(tctx) if (tpset is None) else tpset)
    return xao_type_expr_loop_eff_ctx(xao_lift_targs_stk(stk, None), eff_tpset, xao_tctx_epset(tctx), allow_user, xao_tctx_aliases(tctx))

# Explicit-stack validator checking syntactic well-formedness and arity of surface type expressions without effect vars.
def xao_type_expr_loop(stk, tpset, allow_user):
    return xao_type_expr_loop_eff(stk, tpset, None, allow_user)

# Check whether an expression is a well-formed surface type within type-parameter scope `tpset` and effect/alias context `tctx`.
def xao_type_expr_p_with_eff(expr, tpset, tctx, allow_user):
    return xao_type_expr_loop_eff([cons(expr, None)], tpset, tctx, allow_user)

# Check whether an expression is a well-formed built-in/parameterized type within type-parameter scope `tpset`.
def xao_type_expr_p_with(expr, tpset, allow_user):
    return xao_type_expr_loop_eff([cons(expr, None)], tpset, None, allow_user)

# Split a list of lowercased header parameter strings into `(tpset . epset)` string sets.
# local
def xao_split_param_sets_loop(ps, tpset, epset):
    if (ps is None):
        return cons(tpset, epset)
    else:
        p = head(ps)
        if ((al_len(p) > 0) and al_num_eq(al_at(p, 0), 33)):
            return xao_split_param_sets_loop(tail(ps), tpset, map_put(epset, p, True))
        else:
            return xao_split_param_sets_loop(tail(ps), map_put(tpset, p, True), epset)

# Extract struct field specs while recognizing declared type aliases and nominal types in single-field forms.
# local
def xao_extract_struct_fields_with_aliases(r2, tpset: XaoStrSet, aliases):
    if (r2 is None):
        return None
    elif ((tail(r2) is None) and (head(r2) is None)):
        return None
    elif ((tail(r2) is None) and pairp(head(r2))):
        f0 = head(r2)
        if pairp(head(f0)):
            return f0
        elif (al_truthy(xao_list_len_eq(f0, 2)) and
            (al_truthy(xao_known_field_type_p(head(tail(f0)))) or
                (symbolp(head(tail(f0))) and
                    al_truthy((
                        lambda low:
                            (al_bool((low in tpset)) or (al_bool((not (aliases is None))) and al_bool((low in aliases))))
                    )(string_downcase(str(head(tail(f0))))))))):
            return r2
        else:
            return f0
    else:
        return r2

# Validate every field spec in a struct or ADT variant under `(tpset, epset)` and `aliases`, rejecting duplicates and unique fields.
# local
def xao_validate_field_specs_loop(fields, tpset, epset, aliases, seen) -> bool:
    if (fields is None):
        return True
    elif (not pairp(fields)):
        return None
    else:
        sp = head(fields)
        if al_truthy(xao_non_nil_sym_p(sp)):
            fnm = string_downcase(str(sp))
            if (al_num_eq(al_len(fnm), 0) or (fnm in seen)):
                return None
            else:
                return xao_validate_field_specs_loop(tail(fields), tpset, epset, aliases, map_put(seen, fnm, True))
        elif (pairp(sp) and al_truthy(xao_list_len_eq(sp, 2)) and al_truthy(xao_non_nil_sym_p(head(sp)))):
            fnm = string_downcase(str(head(sp)))
            if (al_num_eq(al_len(fnm), 0) or (fnm in seen)):
                return None
            elif al_truthy(xao_type_expr_loop_eff_ctx([[head(tail(sp)), sym("field"), None, {}, 0, None]], tpset, epset, True, aliases)):
                return xao_validate_field_specs_loop(tail(fields), tpset, epset, aliases, map_put(seen, fnm, True))
            else:
                return None
        else:
            return None

# Validate every variant and its field type annotations in a `(data ...)` declaration, rejecting reserved, duplicate, or >64 variants.
# local
def xao_validate_data_variants_loop(vs, tpset, epset, aliases, seen_vars, idx: int):
    if (vs is None):
        return cons(True, seen_vars)
    elif ((not pairp(vs)) or (idx >= 64)):
        return cons(None, seen_vars)
    else:
        v = head(vs)
        if al_truthy(xao_non_nil_sym_p(v)):
            vname = string_downcase(str(v))
            if (al_num_eq(al_len(vname), 0) or
                al_equal(vname, "nil") or
                al_equal(vname, "t") or
                al_equal(vname, "_") or
                (vname in seen_vars)):
                return cons(None, seen_vars)
            else:
                return xao_validate_data_variants_loop(tail(vs), tpset, epset, aliases, map_put(seen_vars, vname, True), al_wrap((idx + 1)))
        elif (pairp(v) and al_truthy(xao_proper_list_p(v)) and al_truthy(xao_non_nil_sym_p(head(v)))):
            vname = string_downcase(str(head(v)))
            if (al_num_eq(al_len(vname), 0) or
                al_equal(vname, "nil") or
                al_equal(vname, "t") or
                al_equal(vname, "_") or
                (vname in seen_vars)):
                return cons(None, seen_vars)
            elif al_truthy(xao_validate_field_specs_loop(tail(v), tpset, epset, aliases, {})):
                return xao_validate_data_variants_loop(tail(vs), tpset, epset, aliases, map_put(seen_vars, vname, True), al_wrap((idx + 1)))
            else:
                return cons(None, seen_vars)
        else:
            return cons(None, seen_vars)

# Collect local `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` declarations in one scope, rejecting duplicate names per scope.
# local
def xao_collect_type_decls_loop(forms, aliases, decls, seen):
    if (forms is None):
        return [True, aliases, reverse(decls), seen]
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f))):
            hd = head(f)
            if al_eq(hd, sym("type")):
                if (not (al_truthy(xao_proper_list_p(f)) and
                    al_truthy(xao_list_len_eq(f, 3)) and
                    al_truthy(xao_type_hdr_valid_p(head(tail(f)))))):
                    return [None, aliases, None, seen]
                else:
                    hdr = head(tail(f))
                    name = string_downcase(str(xao_type_hdr_name(hdr)))
                    aps = xao_lower_syms_loop(xao_type_hdr_params(hdr), None)
                    ent = [sym("alias"), aps, nth(2, f)]
                    if (al_truthy(xao_reserved_type_alias_name_p(name)) or
                        al_truthy(xao_str_has_slash(name)) or
                        (name in seen)):
                        return [None, aliases, None, seen]
                    else:
                        return xao_collect_type_decls_loop(tail(forms), map_put(aliases, name, ent), cons(cons(name, ent), decls), map_put(seen, name, True))
            elif (al_eq(hd, sym("struct")) or al_eq(hd, sym("defstruct"))):
                if (not (al_truthy(xao_proper_list_p(f)) and
                    (xao_proper_list_len(f) >= 2) and
                    al_truthy(xao_type_hdr_valid_p(head(tail(f)))))):
                    return [None, aliases, None, seen]
                else:
                    hdr = head(tail(f))
                    name = string_downcase(str(xao_type_hdr_name(hdr)))
                    aps = xao_lower_syms_loop(xao_type_hdr_params(hdr), None)
                    ent = [sym("nominal"), aps, tail(tail(f)), sym("struct")]
                    if (al_truthy(xao_reserved_type_alias_name_p(name)) or
                        al_truthy(xao_str_has_slash(name)) or
                        (name in seen)):
                        return [None, aliases, None, seen]
                    else:
                        return xao_collect_type_decls_loop(tail(forms), map_put(aliases, name, ent), cons(cons(name, ent), decls), map_put(seen, name, True))
            elif al_eq(hd, sym("newtype")):
                nr = xao_t21a_collect_entry(f, seen)
                if (al_at(nr, 0) is None):
                    return [None, aliases, None, seen]
                else:
                    nm = al_at(nr, 1)
                    ent = al_at(nr, 2)
                    return xao_collect_type_decls_loop(tail(forms), map_put(aliases, nm, ent), cons(cons(nm, ent), decls), map_put(seen, nm, True))
            elif al_eq(hd, sym("data")):
                if (not (al_truthy(xao_proper_list_p(f)) and
                    (xao_proper_list_len(f) >= 2) and
                    al_truthy(xao_type_hdr_valid_p(head(tail(f)))))):
                    return [None, aliases, None, seen]
                else:
                    hdr = head(tail(f))
                    name = string_downcase(str(xao_type_hdr_name(hdr)))
                    aps = xao_lower_syms_loop(xao_type_hdr_params(hdr), None)
                    ent = [sym("nominal"), aps, tail(tail(f)), sym("data")]
                    if (al_truthy(xao_reserved_type_alias_name_p(name)) or
                        al_truthy(xao_str_has_slash(name)) or
                        (name in seen)):
                        return [None, aliases, None, seen]
                    else:
                        return xao_collect_type_decls_loop(tail(forms), map_put(aliases, name, ent), cons(cons(name, ent), decls), map_put(seen, name, True))
            else:
                return xao_collect_type_decls_loop(tail(forms), aliases, decls, seen)
        else:
            return xao_collect_type_decls_loop(tail(forms), aliases, decls, seen)

# Collect top-level `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` declarations into a declaration map.
def xao_collect_type_aliases_loop(forms, aliases):
    r = xao_collect_type_decls_loop(forms, aliases, None, {})
    return cons(al_at(r, 0), al_at(r, 1))

# Build a lowercased string set from a list of lowercased type-parameter names.
def xao_str_list_to_set(xs, acc):
    if (xs is None):
        return acc
    else:
        return xao_str_list_to_set(tail(xs), map_put(acc, head(xs), True))

# Validate every collected `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` body under its own `(tpset, epset)` and per-scope variant tracking.
# local
def xao_validate_type_decls_loop(decls, aliases, seen_vars) -> bool:
    if (decls is None):
        return True
    else:
        d = head(decls)
        k = head(d)
        entry = tail(d)
        psets = xao_split_param_sets_loop(al_at(entry, 1), {}, {})
        tpset = head(psets)
        epset = tail(psets)
        if al_eq(al_at(entry, 0), sym("alias")):
            if al_truthy(xao_type_expr_loop_eff_ctx([[al_at(entry, 2), None, None, map_put({}, k, True), 0, None]], tpset, epset, True, aliases)):
                return xao_validate_type_decls_loop(tail(decls), aliases, seen_vars)
            else:
                return None
        elif al_eq(al_at(entry, 3), sym("newtype")):
            if al_truthy(xao_t21a_validate_base(al_at(entry, 2), tpset, epset, aliases)):
                return xao_validate_type_decls_loop(tail(decls), aliases, seen_vars)
            else:
                return None
        elif al_eq(al_at(entry, 3), sym("struct")):
            fields = xao_extract_struct_fields_with_aliases(al_at(entry, 2), tpset, aliases)
            if al_truthy(xao_validate_field_specs_loop(fields, tpset, epset, aliases, {})):
                return xao_validate_type_decls_loop(tail(decls), aliases, seen_vars)
            else:
                return None
        else:
            vr = xao_validate_data_variants_loop(al_at(entry, 2), tpset, epset, aliases, seen_vars, 0)
            if al_truthy(head(vr)):
                return xao_validate_type_decls_loop(tail(decls), aliases, tail(vr))
            else:
                return None

# Validate every collected declaration entry in `aliases` by key list.
def xao_validate_type_aliases_loop(ks, aliases) -> bool:
    if (ks is None):
        return True
    else:
        k = head(ks)
        entry = aliases.get(k)
        if al_truthy(xao_validate_type_decls_loop([cons(k, entry)], aliases, {})):
            return xao_validate_type_aliases_loop(tail(ks), aliases)
        else:
            return None

# Project one module's validated local type declarations onto its export set, capturing local alias scope on exported aliases.
# local
def xao_project_exported_tdecls_loop(ks, al, has_exp, exp_map, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        ok = (al_bool((has_exp is None)) or al_bool((string_to_symbol(k) in exp_map)))
        if (not al_truthy(ok)):
            return xao_project_exported_tdecls_loop(tail(ks), al, has_exp, exp_map, acc)
        else:
            ent = al.get(k)
            e2 = ([sym("alias"), al_at(ent, 1), al_at(ent, 2), al] if al_eq(al_at(ent, 0), sym("alias")) else ([sym("nominal"), al_at(ent, 1), al_at(ent, 2), al_at(ent, 3), al] if al_eq(al_at(ent, 0), sym("nominal")) else ent))
            return xao_project_exported_tdecls_loop(tail(ks), al, has_exp, exp_map, map_put(acc, k, e2))

# Insert qualified `pfx/tname` entries for every exported type declaration in `tmap` into `aliases`.
# local
def xao_put_prefixed_tdecls_loop(ks, tmap, pfx: str, aliases):
    if (ks is None):
        return aliases
    else:
        k = head(ks)
        return xao_put_prefixed_tdecls_loop(tail(ks), tmap, pfx, map_put(aliases, (pfx + "/" + k), tmap.get(k)))

# Insert unqualified entries for every exported type declaration in `tmap` into `aliases`.
# local
def xao_put_unqual_tdecls_loop(ks, tmap, aliases):
    if (ks is None):
        return aliases
    else:
        k = head(ks)
        return xao_put_unqual_tdecls_loop(tail(ks), tmap, map_put(aliases, k, tmap.get(k)))

# Insert unqualified entries only for names listed in an `(import M :only (...))` list.
# local
def xao_put_only_tdecls_loop(xs, tmap, aliases):
    if (xs is None):
        return aliases
    elif symbolp(head(xs)):
        k = string_downcase(str(head(xs)))
        if (k in tmap):
            return xao_put_only_tdecls_loop(tail(xs), tmap, map_put(aliases, k, tmap.get(k)))
        else:
            return xao_put_only_tdecls_loop(tail(xs), tmap, aliases)
    else:
        return xao_put_only_tdecls_loop(tail(xs), tmap, aliases)

# Register qualified `mname/tname` entries for all modules present in `mod-tdecls`.
# local
def xao_seed_mod_qualified_tdecls_loop(mks, mod_tdecls, aliases):
    if (mks is None):
        return aliases
    else:
        mn = head(mks)
        tm = mod_tdecls.get(mn)
        return xao_seed_mod_qualified_tdecls_loop(tail(mks), mod_tdecls, xao_put_prefixed_tdecls_loop(map_keys(tm), tm, mn, aliases))

# Apply all `(import ...)` forms in `forms` against `mod-tdecls` to bring imported type declarations into `aliases`.
# local
def xao_apply_imports_tdecls_loop(forms, mod_tdecls, aliases):
    if (forms is None):
        return aliases
    else:
        f = head(forms)
        if (pairp(f) and al_eq(head(f), sym("import")) and pairp(tail(f)) and symbolp(head(tail(f)))):
            mname = string_downcase(str(head(tail(f))))
            opts = (
                xao_parse_import_opts_strict(tail(tail(f)), None, None, None)
                if al_truthy(xao_proper_list_p(tail(tail(f))))
                else [None, None, None, None]
            )
            opts_ok = al_at(opts, 0)
            alias = al_at(opts, 1)
            has_only = al_at(opts, 2)
            only_list = al_at(opts, 3)
            if ((opts_ok is None) or (mod_tdecls is None) or (not (mname in mod_tdecls))):
                return xao_apply_imports_tdecls_loop(tail(forms), mod_tdecls, aliases)
            else:
                tm = mod_tdecls.get(mname)
                ks = map_keys(tm)
                al1 = (xao_put_prefixed_tdecls_loop(ks, tm, alias, aliases) if (not (alias is None)) else (xao_put_only_tdecls_loop(only_list, tm, aliases) if al_truthy(has_only) else xao_put_unqual_tdecls_loop(ks, tm, aliases)))
                return xao_apply_imports_tdecls_loop(tail(forms), mod_tdecls, al1)
        else:
            return xao_apply_imports_tdecls_loop(tail(forms), mod_tdecls, aliases)

# Collect and validate exported type declarations for every in-file `(module M ...)` form into `mod-tdecls`.
# local
def xao_collect_in_file_mod_tdecls_loop(forms, base_aliases, mod_tdecls):
    if (forms is None):
        return cons(True, mod_tdecls)
    else:
        f = head(forms)
        if (pairp(f) and
            al_eq(head(f), sym("module")) and
            (xao_proper_list_len(f) >= 2) and
            symbolp(head(tail(f)))):
            mname = string_downcase(str(head(tail(f))))
            mbody = tail(tail(f))
            mr = xao_collect_and_validate_aliases_with(mbody, base_aliases, mod_tdecls)
            if (al_at(mr, 0) is None):
                return cons(None, mod_tdecls)
            else:
                mal = al_at(mr, 1)
                mseen = al_at(mr, 3)
                er = xao_collect_mod_body_exps(mbody, {}, None)
                exptm = xao_project_exported_tdecls_loop(map_keys(mseen), mal, head(er), tail(er), {})
                return xao_collect_in_file_mod_tdecls_loop(tail(forms), base_aliases, map_put(mod_tdecls, mname, exptm))
        else:
            return xao_collect_in_file_mod_tdecls_loop(tail(forms), base_aliases, mod_tdecls)

# Collect and validate all `(type ...)`, `(struct ...)`, `(defstruct ...)`, `(data ...)`, and module-exported declarations over `base-aliases` and `mod-tdecls`,
# with every Wave-T15 associated type name registered first so projections taint.
# local
def xao_collect_and_validate_aliases_with(forms, base_aliases, mod_tdecls):
    base_al = xao_t15_reg_assoc(forms, "", ({} if (base_aliases is None) else base_aliases))
    mt0 = ({} if (mod_tdecls is None) else mod_tdecls)
    mr = xao_collect_in_file_mod_tdecls_loop(forms, base_al, mt0)
    if (head(mr) is None):
        return [None, base_al, mt0, {}]
    else:
        mt1 = tail(mr)
        al0 = xao_seed_mod_qualified_tdecls_loop(map_keys(mt1), mt1, base_al)
        al1 = xao_apply_imports_tdecls_loop(forms, mt1, al0)
        r = xao_collect_type_decls_loop(forms, al1, None, {})
        if (al_at(r, 0) is None):
            return [None, al_at(r, 1), mt1, al_at(r, 3)]
        else:
            al2 = al_at(r, 1)
            decls = al_at(r, 2)
            seen = al_at(r, 3)
            if al_truthy(xao_validate_type_decls_loop(decls, al2, {})):
                return [True, al2, mt1, seen]
            else:
                return [None, al2, mt1, seen]

# Collect and validate all `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` declarations in `forms` over `base-aliases`, returning `(ok-p . aliases)`.
def xao_collect_and_validate_aliases(forms, base_aliases):
    r = xao_collect_and_validate_aliases_with(forms, base_aliases, {})
    return cons(al_at(r, 0), al_at(r, 1))

# Explicit-stack walk checking whether an expression contains an unquoted reference to `result` (excluding `(Result T ...)` ADT type heads under `tpset`/`epset`).
# local
def xao_ret_mentions_result_loop_with(stk, tpset, epset):
    if (stk is None):
        return None
    else:
        expr = head(stk)
        rem = tail(stk)
        if (symbolp(expr) and (not (expr is None))):
            if al_equal(string_downcase(str(expr)), "result"):
                return True
            else:
                return xao_ret_mentions_result_loop_with(rem, tpset, epset)
        elif pairp(expr):
            hd = head(expr)
            if (symbolp(hd) and
                (not (hd is None)) and
                al_truthy((
                    lambda hs:
                        (al_equal(hs, "quote") or (al_equal(hs, "__xa_vec_lit") or al_equal(hs, "%f64")))
                )(string_downcase(str(hd))))):
                return xao_ret_mentions_result_loop_with(rem, tpset, epset)
            elif (symbolp(hd) and
                (not (hd is None)) and
                al_equal(string_downcase(str(hd)), "result") and
                pairp(tail(expr)) and
                al_truthy(xao_proper_list_p(tail(expr))) and
                al_truthy(xao_type_expr_loop_eff(xao_push_targs_tag(reverse(tail(expr)), True, None), tpset, epset, True))):
                return xao_ret_mentions_result_loop_with(cons(tail(expr), rem), tpset, epset)
            else:
                return xao_ret_mentions_result_loop_with(cons(head(expr), cons(tail(expr), rem)), tpset, epset)
        else:
            return xao_ret_mentions_result_loop_with(rem, tpset, epset)

# Explicit-stack walk checking whether an expression contains an unquoted reference to `result` (excluding `(Result T ...)` ADT type heads).
def xao_ret_mentions_result_loop(stk):
    return xao_ret_mentions_result_loop_with(stk, None, None)

# Return true when a return-annotation subform mentions `result` unquoted under `tpset`/`epset` (indicating a refinement predicate).
# local
def xao_ret_mentions_result_with_p(expr, tpset, epset):
    return xao_ret_mentions_result_loop_with([expr], tpset, epset)

# Return true when a return-annotation subform mentions `result` unquoted (indicating a refinement predicate).
def xao_ret_mentions_result_p(expr):
    return xao_ret_mentions_result_loop_with([expr], None, None)

# Recognize known refinement predicate heads to distinguish refinements from nested parameterized types.
def xao_ret_pred_head_p(p0):
    return (
        (
            (
                (
                    lambda s:
                        (
                            al_equal(s, "=") or
                            (
                                al_equal(s, "<") or
                                (
                                    al_equal(s, ">") or
                                    (
                                        al_equal(s, "<=") or
                                        (
                                            al_equal(s, ">=") or
                                            (
                                                al_equal(s, "fx=") or
                                                (
                                                    al_equal(s, "fx<") or
                                                    (
                                                        al_equal(s, "fx>") or
                                                        (
                                                            al_equal(s, "fx<=") or
                                                            (
                                                                al_equal(s, "fx>=") or
                                                                (
                                                                    al_equal(s, "f64=") or
                                                                    (
                                                                        al_equal(s, "f64<") or
                                                                        (
                                                                            al_equal(s, "f64>") or
                                                                            (
                                                                                al_equal(s, "and") or
                                                                                (
                                                                                    al_equal(s, "or") or
                                                                                    (
                                                                                        al_equal(s, "not") or
                                                                                        (
                                                                                            al_equal(s, "eq") or
                                                                                            (
                                                                                                al_equal(s, "equal") or
                                                                                                (
                                                                                                    al_equal(s, "null") or
                                                                                                    (
                                                                                                        al_equal(s, "pairp") or
                                                                                                        (
                                                                                                            al_equal(s, "vecp") or
                                                                                                            (
                                                                                                                al_equal(s, "pvecp") or
                                                                                                                (
                                                                                                                    al_equal(s, "mapp") or
                                                                                                                    (
                                                                                                                        al_equal(s, "pidp") or
                                                                                                                        (
                                                                                                                            al_equal(s, "futurep") or
                                                                                                                            (
                                                                                                                                al_equal(s, "numberp") or
                                                                                                                                (al_equal(s, "stringp") or (al_equal(s, "symbolp") or al_equal(s, "->>")))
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
                )(string_downcase(str(head(p0))))
                if (not (head(p0) is None))
                else None
            )
            if symbolp(head(p0))
            else None
        )
        if pairp(p0)
        else None
    )

# Tail-recursive check whether an `(or ...)` form contains an expression/predicate branch (including nested call arguments or defined functions in `val-env`) rather than type arguments.
def xao_or_looks_like_pred_loop(stk, val_env) -> bool:
    if (stk is None):
        return None
    else:
        e = head(stk)
        rem = tail(stk)
        if (numberp(e) or stringp(e) or al_eq(e, True) or al_truthy(xao_fl_form_p(e))):
            return True
        elif (e is None):
            return xao_or_looks_like_pred_loop(rem, val_env)
        elif symbolp(e):
            if al_equal(string_downcase(str(e)), "result"):
                return True
            else:
                return xao_or_looks_like_pred_loop(rem, val_env)
        elif (pairp(e) and al_truthy(xao_proper_list_p(e)) and symbolp(head(e)) and (not (head(e) is None))):
            hd = head(e)
            hs = string_downcase(str(hd))
            if al_equal(hs, "or"):
                return xao_or_looks_like_pred_loop(xao_append_fast(tail(e), rem), val_env)
            elif (al_truthy(xao_t21_any_packed_vec_ctor_p(hs)) and
                (not ((not (val_env is None)) and al_eq(al_map_get_or(val_env, hd, None), True)))):
                return xao_or_looks_like_pred_loop(rem, val_env)
            elif ((al_equal(hs, "vec") or al_equal(hs, "!vec") or al_equal(hs, "&vec")) and
                al_truthy(xao_list_len_eq(tail(e), 2)) and
                al_truthy(xao_t21_len_shape_p(nth(2, e)))):
                return xao_or_looks_like_pred_loop(cons(head(tail(e)), rem), val_env)
            elif al_truthy(xao_sym_lit_type_p(e)):
                return xao_or_looks_like_pred_loop(rem, val_env)
            elif (al_truthy(xao_ret_pred_head_p(e)) or
                al_truthy(xao_pure_op_p(hd)) or
                al_truthy(xao_special_opaque_head_p(hd)) or
                al_truthy(xao_defun_head_p(hd)) or
                al_eq(hd, sym("if"))):
                return True
            elif al_equal(hs, "fn"):
                return xao_or_looks_like_pred_loop(rem, val_env)
            elif ((not (val_env is None)) and
                ((not al_truthy(xao_builtin_type_ctor_p(hs))) or al_truthy(xao_typed_vec_ctor_p(hs))) and
                al_eq(al_map_get_or(val_env, hd, None), True)):
                return True
            else:
                return xao_or_looks_like_pred_loop(xao_append_fast(tail(e), rem), val_env)
        else:
            return True

# Return true when an `(or ...)` return subform looks like a boolean refinement predicate rather than a union type.
def xao_or_looks_like_pred_with_p(p0, val_env) -> bool:
    return xao_or_looks_like_pred_loop(tail(p0), val_env)

# Return true when an `(or ...)` return subform looks like a boolean refinement predicate without value-scope lookup.
def xao_or_looks_like_pred_p(p0) -> bool:
    return xao_or_looks_like_pred_loop(tail(p0), None)

# Distinguish a refinement predicate from a nested type argument using optional `val-env` for defined predicate functions.
def xao_ret_is_pred_with_p(p0, tpset, epset, val_env) -> bool:
    if al_truthy(xao_ret_mentions_result_with_p(p0, tpset, epset)):
        return True
    elif (pairp(p0) and
        al_truthy(xao_proper_list_p(p0)) and
        symbolp(head(p0)) and
        (not (head(p0) is None)) and
        al_equal(string_downcase(str(head(p0))), "or")):
        return xao_or_looks_like_pred_with_p(p0, val_env)
    else:
        return xao_ret_pred_head_p(p0)

# Distinguish a refinement predicate from a nested type argument, treating type-like `(or ...)` forms as union types so invalid unions stay in the base type.
def xao_ret_is_pred_p(p0, tpset, epset) -> bool:
    return xao_ret_is_pred_with_p(p0, tpset, epset, None)

# Validate generic type and effect parameters in a struct, data, or type header, rejecting empty, slash-containing, reserved, duplicate, and invalid `!` names.
def xao_type_hdr_params_valid_loop(xs, seen) -> bool:
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    else:
        p = head(xs)
        if (not al_truthy(xao_non_nil_sym_p(p))):
            return None
        else:
            low = string_downcase(str(p))
            if al_num_eq(al_len(low), 0):
                return None
            elif al_truthy(xao_str_has_slash(low)):
                return None
            elif (low in seen):
                return None
            elif al_num_eq(al_at(low, 0), 33):
                if al_truthy(xao_eparam_sym_p(p)):
                    return xao_type_hdr_params_valid_loop(tail(xs), map_put(seen, low, True))
                else:
                    return None
            elif al_truthy(xao_reserved_type_alias_name_p(low)):
                return None
            else:
                return xao_type_hdr_params_valid_loop(tail(xs), map_put(seen, low, True))

# Validate a struct, data, or type declaration header (accepting type vars and valid `!e` effect binders, rejecting invalid binders and duplicates).
def xao_type_hdr_valid_p(hdr) -> bool:
    if (al_truthy(xao_non_nil_sym_p(hdr)) and
        (al_len(str(hdr)) > 0) and
        (not al_truthy(xao_sym_bang_p(hdr)))):
        return True
    elif (pairp(hdr) and
        al_truthy(xao_proper_list_p(hdr)) and
        al_truthy(xao_non_nil_sym_p(head(hdr))) and
        (al_len(str(head(hdr))) > 0) and
        (not al_truthy(xao_sym_bang_p(head(hdr)))) and
        pairp(tail(hdr)) and
        al_truthy(xao_type_hdr_params_valid_loop(tail(hdr), {}))):
        return True
    else:
        return None

# Extract the type name symbol from a valid plain or generic struct/data/type header, or nil if invalid.
def xao_type_hdr_name(hdr):
    if al_truthy(xao_type_hdr_valid_p(hdr)):
        if pairp(hdr):
            return head(hdr)
        else:
            return hdr
    else:
        return None

# Extract all header parameters (value type params and `!e` effect params in positional order) from a valid parameterized struct/data/type header.
def xao_type_hdr_params(hdr):
    if (pairp(hdr) and al_truthy(xao_type_hdr_valid_p(hdr))):
        return tail(hdr)
    else:
        return None

# Extract value type parameters (excluding `!e` effect params) from a valid parameterized struct/data/type header, or nil.
def xao_type_hdr_tparams(hdr):
    if (pairp(hdr) and al_truthy(xao_type_hdr_valid_p(hdr))):
        return xao_fn_hdr_filter_params_loop(tail(hdr), None, None)
    else:
        return None

# Extract `!e` effect parameters from a valid parameterized struct/data/type header, or nil.
def xao_type_hdr_eparams(hdr):
    if (pairp(hdr) and al_truthy(xao_type_hdr_valid_p(hdr))):
        return xao_fn_hdr_filter_params_loop(tail(hdr), True, None)
    else:
        return None

# Split a return spec into (base-type . pred-or-nil), decoding reader float atoms and respecting parameterized containers, length-indexed vectors, effect-parameterized types, unions, pids, type/effect scopes, aliases, and defined predicate functions in `val-env`.
def xao_split_ret_refinement_with_ctx(rawret, tpset, epset, val_env):
    if (pairp(rawret) and
        al_truthy(xao_list_len_eq(rawret, 2)) and
        pairp(head(tail(rawret))) and
        (not al_truthy(xao_fl_form_p(head(tail(rawret)))))):
        t0 = head(rawret)
        p0 = head(tail(rawret))
        if al_truthy(xao_sym_lit_type_p(p0)):
            return cons(rawret, None)
        elif (symbolp(t0) and (not (t0 is None))):
            ts = string_downcase(str(t0))
            if (al_equal(ts, "values") or
                al_equal(ts, "fn") or
                al_equal(ts, "struct") or
                al_equal(ts, "?") or
                al_equal(ts, "tuple") or
                al_equal(ts, "or") or
                al_truthy(xao_t15_rec_head_p(t0))):
                return cons(rawret, None)
            elif (al_equal(ts, "list") or
                al_equal(ts, "vec") or
                al_equal(ts, "pvec") or
                al_equal(ts, "!vec") or
                al_equal(ts, "&vec") or
                al_equal(ts, "future") or
                al_equal(ts, "pid")):
                if al_truthy(xao_ret_is_pred_with_p(p0, tpset, epset, val_env)):
                    return cons(t0, p0)
                else:
                    return cons(rawret, None)
            elif (al_truthy(xao_t21_any_packed_vec_ctor_p(ts)) and
                al_truthy(xao_t21_len_head_p(p0, tpset, epset))):
                return cons(rawret, None)
            elif (al_truthy(xao_sym_bang_p(t0)) or
                al_truthy(xao_builtin_type_name_p(ts)) or
                ((not (tpset is None)) and (ts in tpset))):
                return cons(t0, p0)
            elif al_truthy(xao_ret_is_pred_with_p(p0, tpset, epset, val_env)):
                return cons(t0, p0)
            elif (pairp(p0) and
                symbolp(head(p0)) and
                (not (head(p0) is None)) and
                (al_equal(string_downcase(str(head(p0))), "or") or
                    al_truthy(xao_valid_cap_sym_p(head(p0))) or
                    al_truthy(xao_eparam_sym_p(head(p0))))):
                return cons(rawret, None)
            elif al_truthy(xao_type_expr_loop_eff([cons(p0, True)], tpset, epset, True)):
                return cons(rawret, None)
            else:
                return cons(t0, p0)
        else:
            return cons(t0, p0)
    else:
        return cons(rawret, None)

# Split a return spec into (base-type . pred-or-nil), respecting parameterized containers, unions, pids, type params, and effect params.
def xao_split_ret_refinement_with_eff(rawret, tpset, epset):
    return xao_split_ret_refinement_with_ctx(rawret, tpset, epset, None)

# Split a return spec into (base-type . pred-or-nil), respecting parameterized containers and in-scope type params.
def xao_split_ret_refinement_with(rawret, tpset):
    return xao_split_ret_refinement_with_eff(rawret, tpset, None)

# Strip a refinement predicate from a return-type spec within type- and effect-parameter scopes.
def xao_split_ret_base_type_with_eff(rawret, tpset, epset):
    return head(xao_split_ret_refinement_with_eff(rawret, tpset, epset))

# Strip a refinement predicate from a return-type spec within type-parameter scope `tpset`.
def xao_split_ret_base_type_with(rawret, tpset):
    return head(xao_split_ret_refinement_with_eff(rawret, tpset, None))

# Strip a refinement predicate from a return-type spec to obtain its underlying base type.
def xao_split_ret_base_type(rawret):
    return head(xao_split_ret_refinement_with_eff(rawret, None, None))

# Detect user-defined struct (or unresolved type-param) return types within type- and effect-parameter scopes.
def xao_user_struct_ret_p_with_eff(ret_ty, tpset, epset):
    base = xao_split_ret_base_type_with_eff(ret_ty, tpset, epset)
    if ((base is None) or al_truthy(xao_fl_form_p(base))):
        return None
    elif al_truthy(xao_sym_bang_p(base)):
        return None
    elif symbolp(base):
        return al_bool((not al_truthy(xao_builtin_type_name_p(string_downcase(str(base))))))
    elif (pairp(base) and symbolp(head(base))):
        hs = string_downcase(str(head(base)))
        return (al_equal(hs, "struct") or al_bool((not al_truthy(xao_builtin_type_ctor_p(hs)))))
    else:
        return None

# Detect user-defined struct (or unresolved type-param) return types whose i64 params may carry BigInts.
def xao_user_struct_ret_p_with(ret_ty, tpset):
    return xao_user_struct_ret_p_with_eff(ret_ty, tpset, None)

# Detect user-defined struct return types without enclosing function type parameters.
def xao_user_struct_ret_p(ret_ty):
    return xao_user_struct_ret_p_with_eff(ret_ty, None, None)

# True when a def header prefix carries an (ensures ...) contract.
def xao_prefix_has_ensures_p(prefix) -> bool:
    if (not pairp(prefix)):
        return None
    elif (pairp(head(prefix)) and
        symbolp(head(head(prefix))) and
        al_equal(string_downcase(str(head(head(prefix)))), "ensures")):
        return True
    else:
        return xao_prefix_has_ensures_p(tail(prefix))

# Declared return class enabling the root exception: a plain i64/fixnum, str/string, f64/float or sym/symbol
# return type on a non-generic def with a single body form and no ensures clause; nil otherwise. An exact `int`
# or a `num` return yields nil, so the i64-only root folds and narrowing rewrites fail closed there.
def xao_def_root_class(fhdr, prefix, body):
    rt = xao_prefix_ret_type(prefix)
    if ((rt is None) or
        (not symbolp(rt)) or
        pairp(fhdr) or
        (not al_truthy(xao_list_len_eq(body, 1))) or
        al_truthy(xao_prefix_has_ensures_p(prefix))):
        return None
    else:
        s = string_downcase(str(rt))
        if (al_equal(s, "i64") or al_equal(s, "fixnum")):
            return sym("i64")
        elif (al_equal(s, "str") or al_equal(s, "string")):
            return sym("str")
        elif (al_equal(s, "f64") or al_equal(s, "float")):
            return sym("f64")
        elif (al_equal(s, "sym") or al_equal(s, "symbol")):
            return sym("sym")
        else:
            return None

# Optimize a single-form def body as the return-position root with declared class root-k; same result shape as
# xao-opt-expr-list.
def xao_opt_root_body(e, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, root_k):
    oe, _steps, ok, chg, pcert = xao_optimize_expr_rec_k(
    e,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    shadow,
    int_vars,
    has_setq,
    epset,
    root_k
)
    return ([oe], ok, chg, [pcert])

# Extract the declared return type after '->' from a parsed def/defun header prefix.
def xao_prefix_ret_type(prefix):
    if (pairp(prefix) and
        symbolp(head(prefix)) and
        al_equal(string_downcase(str(head(prefix))), "->") and
        pairp(tail(prefix))):
        return head(tail(prefix))
    else:
        return None

# Tail-recursive parameter info collector tracking `&rest` so both typed and bare rest params are marked `'non-int`;
# `int` parameters bind the exact-integer kind and `num` parameters the fail-closed numeric kind, never a fixnum fact.
def xao_split_param_info_loop(params, shadow, iv, allow_big, after_rest: bool, aliases):
    if (params is None):
        return (shadow, iv)
    else:
        p = head(params)
        if al_truthy(xao_rest_kw_p(p)):
            return xao_split_param_info_loop(tail(params), shadow, iv, allow_big, True, aliases)
        else:
            ps = xao_param_sym(p)
            pt = xao_param_type(p)
            dk = xao_declared_type_kind_al(pt, aliases)
            if (ps is None):
                return xao_split_param_info_loop(tail(params), shadow, iv, allow_big, after_rest, aliases)
            else:
                sh1 = map_put(shadow, ps, True)
                iv1 = (map_put(iv, ps, sym("non-int")) if al_truthy(after_rest) else (map_put(iv, ps, dk) if (not (dk is None)) else (map_put(iv, ps, (sym("int") if al_truthy(allow_big) else sym("fix"))) if al_truthy(xao_i64_type_p(pt)) else (map_put(iv, ps, xao_mk_non_int_iv(pt, aliases)) if al_truthy(xao_non_int_type_p(pt)) else map_del(iv, ps)))))
                return xao_split_param_info_loop(tail(params), sh1, iv1, allow_big, after_rest, aliases)

# Extend lexical shadow and known integer/non-int type maps from a defun's parameter list, following declared
# `(type ...)` aliases so an `int` or `num` parameter spelled through an alias keeps its fail-closed kind.
def xao_split_param_info_al(params, shadow, iv, allow_big, aliases):
    return xao_split_param_info_loop(params, shadow, iv, allow_big, None, aliases)

# Extend lexical shadow and known integer/non-int type maps from a defun's parameter list (skipping `&rest`).
def xao_split_param_info(params, shadow, iv, allow_big):
    return xao_split_param_info_loop(params, shadow, iv, allow_big, None, None)

# Return true if a form head introduces a top-level function definition (defun, defun-local, def, def-).
def xao_defun_head_p(sym_2):
    return (
        al_eq(sym_2, sym("defun")) or
        (al_eq(sym_2, sym("defun-local")) or (al_eq(sym_2, sym("def")) or al_eq(sym_2, sym("def-"))))
    )

# Separate leading (requires ...), (ensures ...), and (decreases ...) clauses from a function body.
def xao_split_contracts_loop(rem, prefix):
    if (pairp(rem) and pairp(tail(rem)) and pairp(head(rem)) and symbolp(head(head(rem)))):
        hn = string_downcase(str(head(head(rem))))
        if (al_equal(hn, "requires") or al_equal(hn, "ensures") or al_equal(hn, "decreases")):
            return xao_split_contracts_loop(tail(rem), cons(head(rem), prefix))
        else:
            return (reverse(prefix), rem)
    else:
        return (reverse(prefix), rem)

# Check whether a lowercased capability name after '!' is a valid Alien effect capability.
def xao_cap_name_valid_p(low):
    return (
        al_equal(low, "io") or
        (
            al_equal(low, "fs-ro") or
            (
                al_equal(low, "fs-rw") or
                (
                    al_equal(low, "fs") or
                    (
                        al_equal(low, "net") or
                        (
                            al_equal(low, "exec") or
                            (
                                al_equal(low, "actors") or
                                (al_equal(low, "jit") or (al_equal(low, "try") or al_equal(low, "dyn")))
                            )
                        )
                    )
                )
            )
        )
    )

# Validate a single capability symbol such as !io, !fs-ro, or !dyn.
def xao_valid_cap_sym_p(sym_2) -> bool:
    return (
        (
            lambda raw:
                (lambda low: xao_cap_name_valid_p(low))(string_downcase(al_sub(raw, 1, al_len(raw))))
        )(str(sym_2))
        if al_truthy(xao_sym_bang_p(sym_2))
        else None
    )

# Validate a capability symbol or an in-scope effect variable !e declared in `epset`.
def xao_valid_cap_sym_with_p(sym_2, epset) -> bool:
    return al_or(
        xao_valid_cap_sym_p(sym_2),
        lambda: (
            (al_bool((not (epset is None))) and al_bool((string_downcase(str(sym_2)) in epset)))
            if al_truthy(xao_eparam_sym_p(sym_2))
            else None
        )
    )

# Validate that every element in a parenthesized capability list is a valid builtin cap or in-scope effect variable.
def xao_valid_cap_list_with_p(xs, epset) -> bool:
    if (xs is None):
        return True
    elif (pairp(xs) and al_truthy(xao_valid_cap_sym_with_p(head(xs), epset))):
        return xao_valid_cap_list_with_p(tail(xs), epset)
    else:
        return None

# Validate that every element in a parenthesized capability list is a valid builtin capability symbol.
def xao_valid_cap_list_p(xs) -> bool:
    return xao_proper_list_all_p(xs, xao_valid_cap_sym_p)

# Recognize a valid def-header capability spec (single cap/!e or non-empty list of caps/!e) under effect scope `epset`.
def xao_valid_cap_spec_with_p(c0, epset) -> bool:
    return al_or(
        xao_valid_cap_sym_with_p(c0, epset),
        lambda: (xao_valid_cap_list_with_p(c0, epset) if pairp(c0) else None)
    )

# Recognize a valid single capability symbol or list of capability symbols in a def header.
def xao_valid_cap_spec_p(c0):
    return xao_valid_cap_spec_with_p(c0, None)

# Validate the 3rd-argument effect spec of (fn (A ...) R eff): (), !pure, !cap/!e, or (!c1 !e).
def xao_valid_fn_eff_spec_p(eff, epset) -> bool:
    if (eff is None):
        return True
    elif (symbolp(eff) and al_equal(string_downcase(str(eff)), "!pure")):
        return True
    elif al_truthy(xao_valid_cap_sym_with_p(eff, epset)):
        return True
    elif (pairp(eff) and al_truthy(xao_valid_cap_list_with_p(eff, epset))):
        return True
    else:
        return None

# Capability slot exactly as the compiler's xa-defun-split-cap reads it: any `!` symbol or a list headed by one
# (invalid names are its error to report, never body expressions to optimize).
def xao_cap_slot_p(c0) -> bool:
    return al_or(xao_sym_bang_p(c0), lambda: (xao_sym_bang_p(head(c0)) if pairp(c0) else None))

# Return true if a parsed def header prefix includes a capability or effect-variable clause.
def xao_prefix_has_cap_p(prefix, epset) -> bool:
    rem = (
        tail(tail(prefix))
        if (pairp(prefix) and
            symbolp(head(prefix)) and
            al_equal(string_downcase(str(head(prefix))), "->") and
            pairp(tail(prefix)))
        else prefix
    )
    return (
        al_or(xao_valid_cap_spec_with_p(head(rem), epset), lambda: xao_cap_slot_p(head(rem)))
        if pairp(rem)
        else None
    )

# Split optional return type, capability spec, and contract clauses from a defun's executable body, mirroring the
# compiler's xa-split-defun-sig + xa-split-defun-contracts.
def xao_split_def_parts(rest):
    has_ret = (
        pairp(rest) and
        (
            symbolp(head(rest)) and
            (
                al_equal(string_downcase(str(head(rest))), "->") and
                (pairp(tail(rest)) and pairp(tail(tail(rest))))
            )
        )
    )
    pre0 = ([head(tail(rest)), head(rest)] if al_truthy(has_ret) else None)
    rem0 = (tail(tail(rest)) if al_truthy(has_ret) else rest)
    has_cap = ((xao_cap_slot_p(head(rem0)) if pairp(tail(rem0)) else None) if pairp(rem0) else None)
    pre1 = (cons(head(rem0), pre0) if al_truthy(has_cap) else pre0)
    rem1 = (tail(rem0) if al_truthy(has_cap) else rem0)
    return xao_split_contracts_loop(rem1, pre1)

# Split optional return type, capability/effect spec, and contract clauses from a defun's body under `epset`.
def xao_split_def_parts_with(rest, _epset):
    return xao_split_def_parts(rest)

# Def-tail item some compiler pass may read as header syntax: `->`, a capability slot, or a contract form. The module
# rewriter (xa-mod-rw-contracts-body) peels a leading contract even when no body form follows it.
def xao_hdr_like_p(x) -> bool:
    return (
        True
        if (symbolp(x) and al_equal(str(x), "->"))
        else al_or(
            xao_cap_slot_p(x),
            lambda: (
                (
                    (
                        lambda hn:
                            (al_equal(hn, "requires") or (al_equal(hn, "ensures") or al_equal(hn, "decreases")))
                    )(string_downcase(str(head(x))))
                    if symbolp(head(x))
                    else None
                )
                if pairp(x)
                else None
            )
        )
    )

# Keep a rewritten def tail parsing as before: a first body form newly turned into header-like syntax gets the original
# first form back, and if the compiler's header split still differs the whole original body is kept.
def xao_def_body_keep_header(prefix, body, obody):
    n0 = xao_proper_list_len(prefix)
    ob1 = (
        cons(head(body), tail(obody))
        if (pairp(obody) and
            al_truthy(xao_hdr_like_p(head(obody))) and
            (not al_truthy(xao_hdr_like_p(head(body)))))
        else obody
    )
    p1, _b1 = xao_split_def_parts(xao_append_fast(prefix, ob1))
    if al_num_eq(xao_proper_list_len(p1), n0):
        return ob1
    else:
        ob2 = cons(head(body), tail(obody))
        p2, _b2 = xao_split_def_parts(xao_append_fast(prefix, ob2))
        if al_num_eq(xao_proper_list_len(p2), n0):
            return ob2
        else:
            return body

# Validate a type annotation appearing in a lambda param or bind/mv-let binder under effect scope `epset`, rejecting ! unique types.
def xao_binder_type_ok_with_p(ty, epset) -> bool:
    return xao_type_expr_loop_eff([cons(ty, True)], None, epset, True)

# Validate a type annotation appearing in a lambda param or bind/mv-let binder without effect params, rejecting ! unique types.
def xao_binder_type_ok_p(ty) -> bool:
    return xao_binder_type_ok_with_p(ty, None)

# Validate one bare or typed (sym T) binder for lambda or bind/mv-let under effect scope `epset` (rejecting ! unique types and `&rest`).
def xao_valid_typed_binder_with_p(b, epset) -> bool:
    if ((b is None) or (symbolp(b) and (not al_truthy(xao_rest_kw_p(b))))):
        return True
    elif (pairp(b) and
        al_truthy(xao_list_len_eq(b, 2)) and
        ((head(b) is None) or (symbolp(head(b)) and (not al_truthy(xao_rest_kw_p(head(b))))))):
        return xao_binder_type_ok_with_p(head(tail(b)), epset)
    else:
        return None

# Validate one bare or typed (sym T) binder for lambda or bind/mv-let without effect params (rejecting ! unique types).
def xao_valid_typed_binder_p(b) -> bool:
    return xao_valid_typed_binder_with_p(b, None)

# Validate a proper list of mixed bare and typed (sym T) binders under effect scope `epset`.
def xao_valid_typed_binders_with_p(bs, epset) -> bool:
    if (bs is None):
        return True
    elif (pairp(bs) and al_truthy(xao_valid_typed_binder_with_p(head(bs), epset))):
        return xao_valid_typed_binders_with_p(tail(bs), epset)
    else:
        return None

# Validate a proper list of mixed bare and typed (sym T) binders for lambda or bind/mv-let without effect params.
def xao_valid_typed_binders_p(bs) -> bool:
    return xao_valid_typed_binders_with_p(bs, None)

# Validate a trailing `&rest` parameter spec (`xs`, `(xs (list T))`, `(xs list)`, aliased list types, or refined in def), rejecting `t`, `&rest`, non-list, or `!unique` types.
def xao_valid_rest_param_with_p(p, allow_ref: bool, tpset, epset) -> bool:
    if (al_truthy(xao_non_nil_sym_p(p)) and (not al_eq(p, True)) and (not al_truthy(xao_rest_kw_p(p)))):
        return True
    elif (pairp(p) and
        al_truthy(xao_proper_list_p(p)) and
        al_truthy(xao_non_nil_sym_p(head(p))) and
        (not al_eq(head(p), True)) and
        (not al_truthy(xao_rest_kw_p(head(p))))):
        n = xao_proper_list_len(p)
        return (
            (
                xao_type_expr_loop_eff([cons(head(tail(p)), True)], tpset, epset, True)
                if al_truthy(xao_expand_alias_for_list_p(head(tail(p)), xao_tctx_aliases(epset)))
                else None
            )
            if al_truthy((True if al_num_eq(n, 2) else (al_bool(al_num_eq(n, 3)) if al_truthy(allow_ref) else None)))
            else None
        )
    else:
        return None

# Validate one fixed def/defun parameter spec (bare, typed `(sym T)`, or refined `(sym T pred)`) under type/effect scopes.
def xao_valid_def_param_with_p(p, tpset, epset) -> bool:
    if ((p is None) or (symbolp(p) and (not al_truthy(xao_rest_kw_p(p))))):
        return True
    elif (pairp(p) and
        al_truthy(xao_proper_list_p(p)) and
        ((head(p) is None) or (symbolp(head(p)) and (not al_truthy(xao_rest_kw_p(head(p))))))):
        n = xao_proper_list_len(p)
        return (
            (
                xao_type_expr_p_with_eff(head(tail(p)), tpset, epset, True)
                if (not al_truthy(xao_inline_refine_type_p(head(tail(p)), tpset, epset)))
                else None
            )
            if (al_num_eq(n, 2) or al_num_eq(n, 3))
            else None
        )
    else:
        return None

# Check whether a parameter name duplicates a prior non-`_` parameter (case-insensitively) and extend `seen`.
def xao_param_seen_add(p, seen: XaoStrSet) -> tuple[bool, XaoStrSet]:
    ps = xao_param_sym(p)
    if (ps is None):
        return cons(None, seen)
    else:
        low = string_downcase(str(ps))
        if al_equal(low, "_"):
            return cons(True, seen)
        elif (low in seen):
            return cons(None, seen)
        else:
            return cons(True, map_put(seen, low, True))

# Tail-recursive parser for fixed parameters plus an optional trailing `&rest <param>` entry, rejecting duplicate parameter names.
def xao_parse_params_loop(rem, allow_ref: bool, allow_uniq: bool, tpset, epset, seen: XaoStrSet, acc):
    if (rem is None):
        return (True, reverse(acc), None)
    elif (not pairp(rem)):
        return (None, None, None)
    else:
        p = head(rem)
        if al_truthy(xao_rest_kw_p(p)):
            if (pairp(tail(rem)) and
                (tail(tail(rem)) is None) and
                al_truthy(xao_valid_rest_param_with_p(head(tail(rem)), allow_ref, tpset, epset)) and
                al_truthy(head(xao_param_seen_add(head(tail(rem)), seen)))):
                return (True, reverse(acc), head(tail(rem)))
            else:
                return (None, None, None)
        else:
            ok = (
                xao_valid_def_param_with_p(p, tpset, epset)
                if al_truthy(allow_uniq)
                else xao_valid_typed_binder_with_p(p, epset)
            )
            if (ok is None):
                return (None, None, None)
            else:
                sr = xao_param_seen_add(p, seen)
                if (head(sr) is None):
                    return (None, None, None)
                else:
                    return xao_parse_params_loop(tail(rem), allow_ref, allow_uniq, tpset, epset, tail(sr), cons(p, acc))

# Parse and validate a function or lambda parameter list into `(values ok-p fixed-params rest-param)`, accepting trailing `&rest (xs (list T))`.
def xao_parse_params_with(params, allow_ref: bool, allow_uniq: bool, tpset, epset):
    if (not al_truthy(xao_proper_list_p(params))):
        return (None, None, None)
    else:
        return xao_parse_params_loop(params, allow_ref, allow_uniq, tpset, epset, {}, None)

# Parse and validate a parameter list with def-style options (refinements and top-level `!unique` allowed, trailing `&rest (xs (list T))` supported).
def xao_parse_params(params):
    return xao_parse_params_with(params, True, True, None, None)

# Validate a lambda parameter list under effect scope `epset`, accepting typed binders and optional trailing `&rest (xs (list T))`.
def xao_valid_lambda_params_with_p(params, epset) -> bool:
    ok, _fps, _rp = xao_parse_params_with(params, None, None, None, epset)
    return ok

# Split a lambda form into (values valid-p params ret-prefix body) under effect scope `epset`, validating typed/rest params and optional -> RetType.
def xao_split_lambda_parts_with(expr, epset):
    if (not (pairp(expr) and
        al_truthy(xao_proper_list_p(expr)) and
        (xao_proper_list_len(expr) >= 3) and
        al_truthy(xao_proper_list_p(head(tail(expr)))) and
        al_truthy(xao_valid_lambda_params_with_p(head(tail(expr)), epset)))):
        return (None, None, None, None)
    else:
        params = head(tail(expr))
        rest = tail(tail(expr))
        if (pairp(rest) and symbolp(head(rest)) and al_equal(string_downcase(str(head(rest))), "->")):
            if (pairp(tail(rest)) and
                pairp(tail(tail(rest))) and
                al_truthy(xao_binder_type_ok_with_p(head(tail(rest)), epset))):
                return (True, params, [head(rest), head(tail(rest))], tail(tail(rest)))
            else:
                return (None, None, None, None)
        else:
            return (True, params, None, rest)

# Split a lambda form into (values valid-p params ret-prefix body) without enclosing effect params.
def xao_split_lambda_parts(expr):
    return xao_split_lambda_parts_with(expr, None)

# Return true if a lambda form has valid (non-unique) typed/bare params and optional -> RetType under `epset`.
def xao_valid_lambda_form_with_p(expr, epset) -> bool:
    ok, _ps, _rp, _body = xao_split_lambda_parts_with(expr, epset)
    return ok

# Return true if a lambda form has valid (non-unique) typed/bare params and a valid optional -> RetType before a non-empty body.
def xao_valid_lambda_form_p(expr) -> bool:
    return xao_valid_lambda_form_with_p(expr, None)

# Push let/par-let binding RHS expressions with their enclosing shadow map onto the purity worklist.
def xao_push_bind_vals_sh(binds, sh, stk):
    if (binds is None):
        return stk
    else:
        b = head(binds)
        if (pairp(b) and pairp(tail(b))):
            return xao_push_bind_vals_sh(tail(binds), sh, cons(cons(head(tail(b)), sh), stk))
        else:
            return xao_push_bind_vals_sh(tail(binds), sh, stk)

# Add all variable names bound by a let/par-let binding list to the shadow map.
def xao_extend_bind_shadow(binds, sh):
    if (binds is None):
        return sh
    else:
        vs = xao_bind_var_sym(head(binds))
        if (vs is None):
            return xao_extend_bind_shadow(tail(binds), sh)
        else:
            return xao_extend_bind_shadow(tail(binds), map_put(sh, vs, True))

# Push let* binding RHSes and body onto the purity worklist while incrementally updating shadowing.
def xao_push_letstar_sh(binds, sh, body, stk):
    if (binds is None):
        return xao_push_exprs_sh(body, sh, stk)
    else:
        b = head(binds)
        vs = xao_bind_var_sym(b)
        stk1 = (cons(cons(head(tail(b)), sh), stk) if (pairp(b) and pairp(tail(b))) else stk)
        sh1 = (sh if (vs is None) else map_put(sh, vs, True))
        return xao_push_letstar_sh(tail(binds), sh1, body, stk1)

# Push a list of expressions paired with a shared shadow map onto the purity worklist.
def xao_push_exprs_sh[A, B](exprs: list[A], sh: B, stk: list[tuple[A, B]]) -> list[tuple[A, B]]:
    if (exprs is None):
        return stk
    else:
        return xao_push_exprs_sh(tail(exprs), sh, cons(cons(head(exprs), sh), stk))

# Push all subexpressions of cond clauses onto the purity worklist.
def xao_push_cond_clauses_sh(clauses, sh, stk):
    if (clauses is None):
        return stk
    else:
        cl = head(clauses)
        if (pairp(cl) and al_truthy(xao_proper_list_p(cl))):
            return xao_push_cond_clauses_sh(tail(clauses), sh, xao_push_exprs_sh(cl, sh, stk))
        else:
            return xao_push_cond_clauses_sh(tail(clauses), sh, stk)

# Push case branch body expressions (skipping literal match keys) onto the purity worklist.
def xao_push_case_clauses_sh(clauses, sh, stk):
    if (clauses is None):
        return stk
    else:
        cl = head(clauses)
        if (pairp(cl) and al_truthy(xao_proper_list_p(cl)) and pairp(tail(cl))):
            return xao_push_case_clauses_sh(tail(clauses), sh, xao_push_exprs_sh(tail(cl), sh, stk))
        else:
            return xao_push_case_clauses_sh(tail(clauses), sh, stk)

# Return true if an expression is a non-zero integer literal (making / and mod safe from division by zero).
def xao_nonzero_int_lit_p(x):
    return (numberp(x) and (al_bool((not f64p(x))) and al_bool((not al_num_eq(x, 0)))))

# Validate one let/let*/par-let binding pair `(var rhs)` or `((var T) rhs)` under type/effect scopes (allowing top-level `!unique`, rejecting `&rest` and invalid types).
def xao_valid_let_bind_with_p(b, tpset, epset) -> bool:
    if (not (pairp(b) and al_truthy(xao_list_len_eq(b, 2)))):
        return None
    else:
        lhs = head(b)
        if ((lhs is None) or (symbolp(lhs) and (not al_truthy(xao_rest_kw_p(lhs))))):
            return True
        elif (pairp(lhs) and
            al_truthy(xao_list_len_eq(lhs, 2)) and
            ((head(lhs) is None) or (symbolp(head(lhs)) and (not al_truthy(xao_rest_kw_p(head(lhs))))))):
            return xao_type_expr_p_with_eff(head(tail(lhs)), tpset, epset, True)
        else:
            return None

# Verify that a let/let*/par-let binding list has valid binder shapes and valid type annotations under `tpset`/`epset`.
def xao_valid_let_binds_with_p(binds, tpset, epset) -> bool:
    if (binds is None):
        return True
    elif (not pairp(binds)):
        return None
    elif al_truthy(xao_valid_let_bind_with_p(head(binds), tpset, epset)):
        return xao_valid_let_binds_with_p(tail(binds), tpset, epset)
    else:
        return None

# Verify that a let/let* binding list consists solely of well-formed 2-element (var rhs) or ((var T) rhs) entries.
def xao_valid_let_binds_p(binds) -> bool:
    return xao_valid_let_binds_with_p(binds, None, None)

# Verify that every cond clause is a non-empty proper list.
def xao_valid_cond_clauses_p(clauses):
    if (clauses is None):
        return True
    elif (not pairp(clauses)):
        return None
    else:
        cl = head(clauses)
        if (pairp(cl) and al_truthy(xao_proper_list_p(cl))):
            return xao_valid_cond_clauses_p(tail(clauses))
        else:
            return None

# Verify that every case clause is a proper list with at least a key and body expression.
def xao_valid_case_clauses_p(clauses):
    if (clauses is None):
        return True
    elif (not pairp(clauses)):
        return None
    else:
        cl = head(clauses)
        if (pairp(cl) and al_truthy(xao_proper_list_p(cl)) and pairp(tail(cl))):
            return xao_valid_case_clauses_p(tail(clauses))
        else:
            return None

# Split a match/recv-match clause into pattern, optional :when guard, and body expressions.
def xao_split_match_clause(cl):
    pat = head(cl)
    crest = tail(cl)
    if (pairp(crest) and
        symbolp(head(crest)) and
        al_equal(string_downcase(str(head(crest))), ":when") and
        pairp(tail(crest)) and
        pairp(tail(tail(crest)))):
        return (pat, True, head(tail(crest)), tail(tail(crest)), head(crest))
    else:
        return (pat, None, None, crest, None)

# Verify that every match clause is well-formed, including any :when guard and body.
def xao_valid_match_clauses_p(clauses):
    if (clauses is None):
        return True
    elif (not pairp(clauses)):
        return None
    else:
        cl = head(clauses)
        if (pairp(cl) and al_truthy(xao_proper_list_p(cl)) and pairp(tail(cl))):
            crest = tail(cl)
            if (pairp(crest) and symbolp(head(crest)) and al_equal(string_downcase(str(head(crest))), ":when")):
                if (pairp(tail(crest)) and pairp(tail(tail(crest)))):
                    return xao_valid_match_clauses_p(tail(clauses))
                else:
                    return None
            else:
                return xao_valid_match_clauses_p(tail(clauses))
        else:
            return None

# Push match defaults (in outer scope), guards, and bodies onto the purity worklist with pattern-bound variables shadowed.
def xao_push_match_clauses_sh(clauses, sh, stk):
    if (clauses is None):
        return stk
    else:
        cl = head(clauses)
        pat, has_g, guard, body, _wkw = xao_split_match_clause(cl)
        pvars = xao_collect_match_pat_vars(pat, None)
        csh = xao_shadow_add_syms(pvars, sh)
        stk0 = xao_t18_push_pat_dflts_sh(pat, sh, stk)
        stk1 = xao_push_exprs_sh(body, csh, stk0)
        stk2 = (cons(cons(guard, csh), stk1) if al_truthy(has_g) else stk1)
        return xao_push_match_clauses_sh(tail(clauses), sh, stk2)

# Iterative shadow-, impurity-, and type-context-aware classifier certifying expressions are non-effectful (totality is checked separately by xao-total-expr-ctx-p).
def xao_pure_expr_loop_ctx(stk, impure_fns, tctx):
    if (stk is None):
        return True
    else:
        item = head(stk)
        expr = head(item)
        sh = tail(item)
        rem = tail(stk)
        if (not pairp(expr)):
            return xao_pure_expr_loop_ctx(rem, impure_fns, tctx)
        else:
            hd = head(expr)
            if (not symbolp(hd)):
                return None
            elif al_eq(hd, sym("quote")):
                return xao_pure_expr_loop_ctx(rem, impure_fns, tctx)
            elif al_eq(hd, sym("lambda")):
                if al_truthy(xao_valid_lambda_form_with_p(expr, tctx)):
                    return xao_pure_expr_loop_ctx(rem, impure_fns, tctx)
                else:
                    return None
            elif (al_eq(hd, sym("recv-match")) or
                al_eq(hd, sym("module")) or
                al_eq(hd, sym("import")) or
                al_eq(hd, sym("future")) or
                al_eq(hd, sym("->>"))):
                return None
            elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("par-let"))) and pairp(tail(expr))):
                binds = head(tail(expr))
                body = tail(tail(expr))
                if (al_truthy(xao_proper_list_p(binds)) and
                    al_truthy(xao_proper_list_p(body)) and
                    al_truthy(xao_valid_let_binds_with_p(binds, None, tctx))):
                    bsh = xao_extend_bind_shadow(binds, sh)
                    stk1 = xao_push_exprs_sh(body, bsh, rem)
                    stk2 = xao_push_bind_vals_sh(binds, sh, stk1)
                    return xao_pure_expr_loop_ctx(stk2, impure_fns, tctx)
                else:
                    return None
            elif (al_eq(hd, sym("let*")) and pairp(tail(expr))):
                binds = head(tail(expr))
                body = tail(tail(expr))
                if (al_truthy(xao_proper_list_p(binds)) and
                    al_truthy(xao_proper_list_p(body)) and
                    al_truthy(xao_valid_let_binds_with_p(binds, None, tctx))):
                    return xao_pure_expr_loop_ctx(xao_push_letstar_sh(binds, sh, body, rem), impure_fns, tctx)
                else:
                    return None
            elif ((al_eq(hd, sym("mv-let")) or al_eq(hd, sym("bind"))) and
                pairp(tail(expr)) and
                pairp(tail(tail(expr)))):
                vars = head(tail(expr))
                rhs = nth(2, expr)
                body = tail(tail(tail(expr)))
                if (al_truthy(xao_proper_list_p(vars)) and
                    al_truthy(xao_proper_list_p(body)) and
                    pairp(body) and
                    al_truthy(xao_valid_typed_binders_with_p(vars, tctx))):
                    bsh = xao_shadow_add_params(vars, sh)
                    stk1 = xao_push_exprs_sh(body, bsh, rem)
                    return xao_pure_expr_loop_ctx(cons(cons(rhs, sh), stk1), impure_fns, tctx)
                else:
                    return None
            elif al_eq(hd, sym("cond")):
                if (al_truthy(xao_proper_list_p(tail(expr))) and al_truthy(xao_valid_cond_clauses_p(tail(expr)))):
                    return xao_pure_expr_loop_ctx(xao_push_cond_clauses_sh(tail(expr), sh, rem), impure_fns, tctx)
                else:
                    return None
            elif (al_eq(hd, sym("case")) and pairp(tail(expr))):
                if (al_truthy(xao_proper_list_p(tail(tail(expr)))) and
                    al_truthy(xao_valid_case_clauses_p(tail(tail(expr))))):
                    scrut = head(tail(expr))
                    stk1 = xao_push_case_clauses_sh(tail(tail(expr)), sh, rem)
                    return xao_pure_expr_loop_ctx(cons(cons(scrut, sh), stk1), impure_fns, tctx)
                else:
                    return None
            elif (al_eq(hd, sym("match")) and pairp(tail(expr))):
                if (al_truthy(xao_proper_list_p(tail(tail(expr)))) and
                    al_truthy(xao_valid_match_clauses_p(tail(tail(expr))))):
                    scrut = head(tail(expr))
                    stk1 = xao_push_match_clauses_sh(tail(tail(expr)), sh, rem)
                    return xao_pure_expr_loop_ctx(cons(cons(scrut, sh), stk1), impure_fns, tctx)
                else:
                    return None
            elif (al_eq(hd, sym("if-some")) or al_eq(hd, sym("when-some"))):
                r = xao_t18_push_some_sh(expr, sh, rem, tctx)
                if (r is None):
                    return None
                else:
                    return xao_pure_expr_loop_ctx(tail(r), impure_fns, tctx)
            elif (al_eq(hd, sym("if-match")) or al_eq(hd, sym("when-match"))):
                r = xao_t18_push_ifmatch_sh(expr, sh, rem)
                if (r is None):
                    return None
                else:
                    return xao_pure_expr_loop_ctx(tail(r), impure_fns, tctx)
            elif (al_eq(hd, sym("if")) or
                al_eq(hd, sym("and")) or
                al_eq(hd, sym("or")) or
                al_eq(hd, sym("progn")) or
                al_eq(hd, sym("with-arena"))):
                if al_truthy(xao_proper_list_p(tail(expr))):
                    return xao_pure_expr_loop_ctx(xao_push_exprs_sh(tail(expr), sh, rem), impure_fns, tctx)
                else:
                    return None
            elif ((hd in sh) or ((not (impure_fns is None)) and (hd in impure_fns))):
                return None
            elif ((al_eq(hd, sym("/")) or al_eq(hd, sym("mod"))) and
                al_truthy(xao_list_len_eq(tail(expr), 2)) and
                al_truthy(xao_nonzero_int_lit_p(nth(2, expr)))):
                return xao_pure_expr_loop_ctx(xao_push_exprs_sh(tail(expr), sh, rem), impure_fns, tctx)
            elif al_truthy(xao_pure_op_p(hd)):
                if al_truthy(xao_proper_list_p(tail(expr))):
                    return xao_pure_expr_loop_ctx(xao_push_exprs_sh(tail(expr), sh, rem), impure_fns, tctx)
                else:
                    return None
            else:
                return None

# Iterative shadow- and impurity-aware classifier certifying expressions are non-effectful without extra effect/alias context.
def xao_pure_expr_loop(stk, impure_fns):
    return xao_pure_expr_loop_ctx(stk, impure_fns, None)

# Check expression purity under a given lexical shadow map, impure-function set, and effect/alias context `tctx`.
def xao_pure_expr_sh_ctx_p(expr, sh, impure_fns, tctx):
    return xao_pure_expr_loop_ctx([cons(expr, sh)], impure_fns, tctx)

# Check expression purity under a given lexical shadow map and interprocedural impure-function set.
def xao_pure_expr_sh_p(expr, sh, impure_fns):
    return xao_pure_expr_loop_ctx([cons(expr, sh)], impure_fns, None)

# Check expression purity with an empty shadow map and a given interprocedural impure-function set.
def xao_pure_expr_with_p(expr, impure_fns):
    return xao_pure_expr_loop_ctx([cons(expr, {})], impure_fns, None)

# Check expression purity using only built-in pure operators and empty shadowing.
def xao_pure_expr_p(expr):
    return xao_pure_expr_loop_ctx([cons(expr, {})], None, None)

# Return the module qualifier prefix up to and including the last `'/'` of a type key, or `""` when unqualified.
# local
def xao_key_mod_prefix(k: str) -> str:
    idx = xao_last_slash(k, al_wrap((al_len(k) - 1)))
    if (idx < 0):
        return ""
    else:
        return al_sub(k, 0, al_wrap((idx + 1)))

# Map struct or ADT variant field specs to their declared type expressions, using `'any` for untyped fields.
# local
def xao_extract_field_types(fields: list[Any], acc) -> list[Any]:
    if (fields is None):
        return reverse(acc)
    else:
        sp = head(fields)
        return xao_extract_field_types(tail(fields), cons(
            (
                head(tail(sp))
                if (pairp(sp) and al_truthy(xao_list_len_eq(sp, 2)) and symbolp(head(sp)))
                else sym("any")
            ),
            acc
        ))

# Insert one constructor record into the constructor index, marking conflicting duplicate keys `'ambiguous` so callers fail closed.
# local
def xao_ctors_put(ctors, key: str, info):
    if (not (key in ctors)):
        return map_put(ctors, key, info)
    else:
        prev = ctors.get(key)
        if ((not al_eq(prev, sym("ambiguous"))) and al_equal(prev, info)):
            return ctors
        else:
            return map_put(ctors, key, sym("ambiguous"))

# Index every variant of a `(data ...)` declaration under `pfx` as `#(tname tparams field-types def-al nil)`.
# local
def xao_ctors_add_variants(vs: list[Any], pfx: str, tname: str, tparams, def_al, ctors):
    if (vs is None):
        return ctors
    else:
        v = head(vs)
        if al_truthy(xao_non_nil_sym_p(v)):
            k = (pfx + string_downcase(str(v)))
            return xao_ctors_add_variants(tail(vs), pfx, tname, tparams, def_al, xao_ctors_put(ctors, k, [tname, tparams, None, def_al, None]))
        elif (pairp(v) and al_truthy(xao_proper_list_p(v)) and al_truthy(xao_non_nil_sym_p(head(v)))):
            k = (pfx + string_downcase(str(head(v))))
            ftys = xao_extract_field_types(tail(v), None)
            return xao_ctors_add_variants(tail(vs), pfx, tname, tparams, def_al, xao_ctors_put(ctors, k, [tname, tparams, ftys, def_al, None]))
        else:
            return xao_ctors_add_variants(tail(vs), pfx, tname, tparams, def_al, ctors)

# Index one `'nominal` struct or ADT entry from `aliases` into the match constructor table.
# local
def xao_ctors_add_entry(k: str, ent, aliases, ctors):
    if (not (vecp(ent) and (al_len(ent) >= 4) and al_eq(al_at(ent, 0), sym("nominal")))):
        return ctors
    else:
        tparams = al_at(ent, 1)
        raw = al_at(ent, 2)
        kind = al_at(ent, 3)
        def_al = (al_at(ent, 4) if ((al_len(ent) > 4) and (not (al_at(ent, 4) is None))) else aliases)
        if al_eq(kind, sym("newtype")):
            return ctors
        elif al_eq(kind, sym("struct")):
            psets = xao_split_param_sets_loop(tparams, {}, {})
            fields = xao_extract_struct_fields_with_aliases(raw, head(psets), def_al)
            ftys = xao_extract_field_types(fields, None)
            return xao_ctors_put(ctors, k, [k, tparams, ftys, def_al, True])
        else:
            return xao_ctors_add_variants(raw, xao_key_mod_prefix(k), k, tparams, def_al, ctors)

# Fold over `aliases` keys to populate the ADT variant and struct constructor index for match-binder typing.
# local
def xao_build_ctors_loop(ks: list[Any], aliases, ctors):
    if (ks is None):
        return ctors
    else:
        k = head(ks)
        return xao_build_ctors_loop(tail(ks), aliases, (xao_ctors_add_entry(k, aliases.get(k), aliases, ctors) if stringp(k) else ctors))

# Build the constructor index mapping lowercased variant/struct names (plain and module-qualified) to field-type records.
def xao_build_ctors_from_aliases(aliases):
    if (aliases is None):
        return {}
    else:
        return xao_build_ctors_loop(map_keys(aliases), aliases, {})

# Recognize the `#(tdecls aliases mod-tdecls taints [ctors])` type-declaration bundle.
# local
def xao_tdecls_bundle_p(env) -> bool:
    return (vecp(env) and (al_bool((al_len(env) >= 4)) and al_eq(al_at(env, 0), sym("tdecls"))))

# Unwrap the active type-declaration map from either a bare map or a type-declaration bundle.
# local
def xao_env_al(env):
    if al_truthy(xao_tdecls_bundle_p(env)):
        return al_at(env, 1)
    else:
        return env

# Unwrap the module type-declaration table from a type-declaration bundle, or nil.
# local
def xao_env_mt(env):
    if al_truthy(xao_tdecls_bundle_p(env)):
        return al_at(env, 2)
    else:
        return None

# Unwrap the declared `int`/`num` taint map (callee return types and struct/ADT field types) from a
# type-declaration bundle, or an empty map when the environment carries none.
# local
def xao_env_taints(env):
    if al_truthy(xao_tdecls_bundle_p(env)):
        return al_at(env, 3)
    else:
        return {}

# Unwrap the precomputed ADT/struct constructor index from a type-declaration bundle, or nil if absent.
# local
def xao_env_ctors(env):
    if (al_truthy(xao_tdecls_bundle_p(env)) and (al_len(env) >= 5)):
        return al_at(env, 4)
    else:
        return None

# Pack a type-declaration map, module type-declaration table, declared-taint map and constructor index into one opaque bundle.
# local
def xao_pack_tdecls(al, mt, taints):
    return [sym("tdecls"), al, mt, taints, xao_build_ctors_from_aliases(al)]

# Inter-procedural impurity fixpoint across top-level def/defun forms with `(type ...)` alias scope `aliases`.
def xao_scan_defuns_impure_pass_mod_a(forms: list[Any], mod_pfx, imp: XaoSymSet, chg: bool, aliases) -> tuple[bool, XaoSymSet]:
    if (forms is None):
        return cons(chg, imp)
    else:
        f = head(forms)
        if (pairp(f) and
            al_eq(head(f), sym("module")) and
            (xao_proper_list_len(f) >= 2) and
            symbolp(head(tail(f)))):
            mpfx = string_downcase(str(head(tail(f))))
            mar = xao_collect_and_validate_aliases_with(tail(tail(f)), xao_env_al(aliases), xao_env_mt(aliases))
            mal = (
                xao_pack_tdecls(al_at(mar, 1), al_at(mar, 2), xao_env_taints(aliases))
                if al_truthy(al_at(mar, 0))
                else aliases
            )
            sub = xao_scan_defuns_impure_pass_mod_a(tail(tail(f)), mpfx, imp, chg, mal)
            return xao_scan_defuns_impure_pass_mod_a(tail(forms), mod_pfx, tail(sub), (chg if al_truthy(chg) else head(sub)), aliases)
        elif (pairp(f) and
            al_truthy(xao_defun_head_p(head(f))) and
            (xao_proper_list_len(f) >= 4) and
            al_truthy(xao_fn_hdr_valid_p(head(tail(f))))):
            fhdr = head(tail(f))
            fname = xao_fn_hdr_name(fhdr)
            eparams = xao_fn_hdr_eparams(fhdr)
            epset = xao_eparams_set(eparams, {})
            tpset = xao_tparams_set(xao_fn_hdr_tparams(fhdr), {})
            tctx = xao_make_tctx_full(epset, xao_env_al(aliases), tpset)
            qsym = (
                fname
                if (mod_pfx is None)
                else string_to_symbol((mod_pfx + "/" + string_downcase(str(fname))))
            )
            params = nth(2, f)
            if ((fname in imp) and (qsym in imp)):
                return xao_scan_defuns_impure_pass_mod_a(tail(forms), mod_pfx, imp, chg, aliases)
            else:
                pre, body = xao_split_def_parts_with(tail(tail(tail(f))), epset)
                pok = (lambda ok, _fps, _rp: ok)(*(xao_parse_params_with(params, True, True, tpset, tctx)))
                sh = (xao_shadow_add_params(params, {}) if al_truthy(pok) else {})
                has_eff = (True if (not (eparams is None)) else xao_prefix_has_cap_p(pre, epset))
                if (al_truthy(pok) and
                    (has_eff is None) and
                    al_truthy(xao_pure_expr_loop_ctx(xao_push_exprs_sh(body, sh, None), imp, tctx))):
                    return xao_scan_defuns_impure_pass_mod_a(tail(forms), mod_pfx, imp, chg, aliases)
                else:
                    return xao_scan_defuns_impure_pass_mod_a(tail(forms), mod_pfx, map_put(map_put(imp, fname, True), qsym, True), True, aliases)
        else:
            return xao_scan_defuns_impure_pass_mod_a(tail(forms), mod_pfx, imp, chg, aliases)

# Inter-procedural impurity fixpoint across top-level def/defun forms without pre-collected aliases.
def xao_scan_defuns_impure_pass_mod(forms: list[Any], mod_pfx, imp: XaoSymSet, chg: bool) -> tuple[bool, XaoSymSet]:
    return xao_scan_defuns_impure_pass_mod_a(forms, mod_pfx, imp, chg, None)

# Run one top-level pass marking functions with impure bodies in the interprocedural impurity map.
def xao_scan_defuns_impure_pass_a(forms: list[Any], imp: XaoSymSet, chg: bool, aliases) -> tuple[bool, XaoSymSet]:
    return xao_scan_defuns_impure_pass_mod_a(forms, None, imp, chg, aliases)

# Run one top-level pass marking functions with impure bodies without alias context.
def xao_scan_defuns_impure_pass(forms: list[Any], imp: XaoSymSet, chg: bool) -> tuple[bool, XaoSymSet]:
    return xao_scan_defuns_impure_pass_mod_a(forms, None, imp, chg, None)

# Iterate the interprocedural impurity scan until fixed point or pass cap with alias context `aliases`.
def xao_find_impure_defuns_loop_a(forms: list[Any], imp: XaoSymSet, lim: int, aliases) -> XaoSymSet:
    if (lim <= 0):
        return imp
    else:
        res = xao_scan_defuns_impure_pass_a(forms, imp, None, aliases)
        if (head(res) is None):
            return tail(res)
        else:
            return xao_find_impure_defuns_loop_a(forms, tail(res), al_wrap((lim - 1)), aliases)

# Compute the set of top-level and module-qualified functions that may have side effects under `aliases`.
def xao_find_impure_defuns_with(forms: list[Any], aliases) -> XaoSymSet:
    return xao_find_impure_defuns_loop_a(forms, {}, 16, aliases)

# Compute the set of top-level and module-qualified functions that may have side effects (auto-collecting top-level aliases).
def xao_find_impure_defuns(forms: list[Any]) -> XaoSymSet:
    ar = xao_collect_and_validate_aliases(forms, {})
    return xao_find_impure_defuns_loop_a(forms, {}, 16, (tail(ar) if al_truthy(head(ar)) else None))

