# [Alien pure view (python) | 229 fns, 0 structs | 0 effectful]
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error

# Returns the recorded gradual type of a local binding, or nil when it is unknown.
def xa_tr_env_ty(nm, env):
    hit = xa_avl_get(nm, env)
    if (hit is None):
        return None
    else:
        return tail(hit)

# Tests whether a name is bound by an enclosing parameter, `let` or `lambda` binder, which shadows
# both trait methods and constrained generics in head position.
def xa_tr_env_has_p(nm, env):
    return al_bool((not (xa_avl_get(nm, env) is None)))

# Rejects a local binder taking a reserved `__xat_` name: locals shadow globals in head position, so such a
# binder would capture the impl helper or specialization calls Pass B writes inside its scope.
def xa_tr_chk_local(nm):
    if al_truthy(xa_tr_reserved_name_p(nm)):
        raise RuntimeError(("Trait error: forbidden internal compiler name " + (nm + ": the __xat_ prefix is reserved for trait lowering")))
    else:
        return nm

# Binds every parameter of a definition or lambda to its declared type for call-site inference.
def xa_tr_params_env(ps, env):
    if (pairp(ps) is None):
        return env
    else:
        p = head(ps)
        nm = (xa_tr_chk_local(string_downcase(str(p))) if symbolp(p) else (xa_tr_chk_local(string_downcase(str(head(p)))) if (pairp(p) and symbolp(head(p))) else None))
        ty = (nth(1, p) if (pairp(p) and pairp(tail(p))) else None)
        return xa_tr_params_env(tail(ps), (env if (nm is None) else xa_avl_put(nm, ty, env)))

# Binds every symbol of a `match` pattern as an unknown local so pattern binders shadow trait methods.
def xa_tr_pat_env(stk, env):
    if (stk is None):
        return env
    else:
        x = head(stk)
        rem = tail(stk)
        if (x is None):
            return xa_tr_pat_env(rem, env)
        elif symbolp(x):
            return xa_tr_pat_env(rem, xa_avl_put(xa_tr_chk_local(string_downcase(str(x))), None, env))
        elif pairp(x):
            return xa_tr_pat_env(cons(head(x), cons(tail(x), rem)), env)
        else:
            return xa_tr_pat_env(rem, env)

# Type arguments a scrutinee type supplies to its own declared type parameters: `(Box i64)` at owner `box`
# yields `(i64)`, a bare `Box` or an unrelated type yields nil, leaving every parameter unbound.
def xa_tr_ty_args(ty, owner):
    if (pairp(ty) and
        al_truthy(xa_proper_list_p(ty)) and
        symbolp(head(ty)) and
        al_equal(string_downcase(str(head(ty))), owner)):
        return tail(ty)
    else:
        return None

# Binds a user type's declared parameters to the scrutinee's type arguments, stopping at the shorter list.
def xa_tr_bind_ty_args(tps, tys, acc):
    if ((pairp(tps) is None) or (pairp(tys) is None)):
        return acc
    else:
        return xa_tr_bind_ty_args(tail(tps), tail(tys), xa_avl_put(head(tps), head(tys), acc))

# Tests whether a call head reads a vector slot, the shape the ADT `match` expansion emits for a field.
def xa_tr_vecref_head_p(hn):
    return xa_str_in(hn, "vec-ref", "__xa_b_vec-ref")

# Lowercase name of the variable a constant-index vector read targets, or nil for any other expression.
def xa_tr_vecref_var(e):
    if (pairp(e) and
        symbolp(head(e)) and
        al_truthy(xa_proper_list_p(e)) and
        al_truthy(xa_tr_vecref_head_p(string_downcase(str(head(e))))) and
        pairp(tail(e)) and
        symbolp(nth(1, e)) and
        (not (nth(1, e) is None)) and
        pairp(tail(tail(e))) and
        numberp(nth(2, e)) and
        (f64p(nth(2, e)) is None)):
        return string_downcase(str(nth(1, e)))
    else:
        return None

# Scrutinee variable of the tag-extraction expression the ADT `match` expansion puts in `case` key position
# (`(if (and (vecp v) ...) (vec-ref v 0) -1)`), or nil for an ordinary `case`.
def xa_tr_case_tag_var(e):
    if (pairp(e) and
        symbolp(head(e)) and
        al_equal(string_downcase(str(head(e))), "if") and
        pairp(tail(e)) and
        pairp(tail(tail(e)))):
        v = xa_tr_vecref_var(nth(2, e))
        if (al_truthy(v) and al_equal(nth(2, nth(2, e)), 0)):
            return v
        else:
            return None
    else:
        return None

# Extends a `case` arm's environment with the single ADT tag it selects, under a key no source name can take.
def xa_tr_case_arm_env(sv, keys, env):
    if (al_truthy(sv) and
        pairp(keys) and
        al_truthy(xa_proper_list_p(keys)) and
        numberp(head(keys)) and
        (f64p(head(keys)) is None) and
        (tail(keys) is None)):
        return xa_avl_put((" ?tag:" + sv), head(keys), env)
    else:
        return env

# Lowercase name of a metadata entry's variant, which arrives as a string or a symbol.
def xa_tr_name_low(x):
    if (x is None):
        return None
    elif stringp(x):
        return string_downcase(x)
    elif symbolp(x):
        return string_downcase(str(x))
    else:
        return None

# Declared field types of one variant of an expanded `__xa_data_meta`, by variant name.
def xa_tr_rawvar_tys(vname, rvs):
    if (pairp(rvs) is None):
        return None
    elif (pairp(head(rvs)) and al_equal(xa_tr_name_low(head(head(rvs))), vname)):
        return tail(head(rvs))
    else:
        return xa_tr_rawvar_tys(vname, tail(rvs))

# Normalizes a metadata type-parameter list into lowercase names.
def xa_tr_meta_tps(xs, acc):
    if (pairp(xs) is None):
        return reverse(acc)
    else:
        return xa_tr_meta_tps(tail(xs), cons(xa_tr_name_low(head(xs)), acc))

# Records `(owner tparams field-types)` under each variant's runtime tag.
def xa_tr_add_vtags(vm, rvs, owner, tps, ctx):
    if (pairp(vm) is None):
        return ctx
    else:
        ve = head(vm)
        vname = (xa_tr_name_low(nth(0, ve)) if pairp(ve) else None)
        tag = (
            nth(1, ve)
            if (pairp(ve) and pairp(tail(ve)) and numberp(nth(1, ve)) and (f64p(nth(1, ve)) is None))
            else None
        )
        return xa_tr_add_vtags(tail(vm), rvs, owner, tps, (
            ctx
            if ((vname is None) or (tag is None))
            else xa_avl_put(("vtag:" + str(tag)), [owner, tps, xa_tr_rawvar_tys(vname, rvs)], ctx)
        ))

# Indexes one expanded `__xa_data_meta` by variant tag, the only handle Pass B has on a lowered ADT pattern,
# and by owning type so a field read the arm's tag does not cover can still resolve when every variant
# declares the same type there (always so for the single-variant ADTs a nested pattern leaves untagged).
def xa_tr_collect_dmeta(f, ctx):
    owner = xa_tr_name_low(nth(1, f))
    tps = xa_tr_meta_tps((nth(5, f) if pairp(tail(tail(tail(tail(tail(f)))))) else None), None)
    rvs = (nth(6, f) if pairp(tail(tail(tail(tail(tail(tail(f))))))) else None)
    if (owner is None):
        return ctx
    else:
        return xa_tr_add_vtags(nth(3, f), rvs, owner, tps, xa_avl_put(("dv:" + owner), [tps, xa_tr_rawvar_list(rvs, None)], ctx))

# Field-type lists of every variant of an expanded `__xa_data_meta`, in declaration order.
def xa_tr_rawvar_list(rvs, acc):
    if (pairp(rvs) is None):
        return reverse(acc)
    else:
        return xa_tr_rawvar_list(tail(rvs), cons((tail(head(rvs)) if pairp(head(rvs)) else None), acc))

# Collects every expanded ADT's variant tags before Pass B rewrites the program.
def xa_tr_collect_dmetas(forms, ctx):
    if (forms is None):
        return ctx
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            pairp(tail(f)) and
            stringp(nth(1, f)) and
            al_equal(string_downcase(str(head(f))), "__xa_data_meta") and
            pairp(tail(tail(tail(f))))):
            return xa_tr_collect_dmetas(tail(forms), xa_tr_collect_dmeta(f, ctx))
        else:
            return xa_tr_collect_dmetas(tail(forms), ctx)

# Lowercase head name of a type expression: `box` for both `Box` and `(Box i64)`.
def xa_tr_ty_head(ty):
    if (ty is None):
        return None
    elif symbolp(ty):
        return string_downcase(str(ty))
    elif (pairp(ty) and symbolp(head(ty)) and (not (head(ty) is None))):
        return string_downcase(str(head(ty)))
    else:
        return None

# Field type every variant declares at index `i`, or nil when one lacks that field or they disagree.
def xa_tr_common_field_ty(vs, i, cur, first):
    if (pairp(vs) is None):
        if al_truthy(first):
            return None
        else:
            return cur
    else:
        fty = xa_nth_safe(i, head(vs))
        if (fty is None):
            return None
        elif ((first is None) and (al_equal(xa_tr_ty_key(fty), xa_tr_ty_key(cur)) is None)):
            return None
        else:
            return xa_tr_common_field_ty(tail(vs), i, fty, None)

# `(owner tparams field-type)` of the field at index `i` of the variant the arm's tag selected.
def xa_tr_vtag_field(vt, i):
    fty = xa_nth_safe(i, nth(2, vt))
    if (fty is None):
        return None
    else:
        return [nth(0, vt), nth(1, vt), fty]

# The same, resolved from the scrutinee's own ADT type when every variant agrees at index `i`.
def xa_tr_dv_field(owner, i, ctx):
    h = (None if (owner is None) else xa_avl_get(("dv:" + owner), ctx))
    if (h is None):
        return None
    else:
        fty = xa_tr_common_field_ty(nth(1, tail(h)), i, None, True)
        if (fty is None):
            return None
        else:
            return [owner, nth(0, tail(h)), fty]

# Type of the ADT field a lowered `match` arm reads with `(vec-ref <scrutinee> <k>)`: the arm's tag names the
# variant and the scrutinee's own type supplies its type arguments. nil whenever the shape, the variant or
# the instantiation is unknown, which leaves the binding untyped exactly as before. A typed field-read marker
# (`xa-mac-adt-fld-proj`) is seen through to the read it wraps.
def xa_tr_adt_field_ty(e0, env, ctx):
    e = (
        nth(2, e0)
        if (pairp(e0) and al_equal(head(e0), sym("__xa_uniq")) and al_truthy(xa_gtyp_mfld_spec(tail(e0))))
        else e0
    )
    v = xa_tr_vecref_var(e)
    i = (-1 if (v is None) else (nth(2, e) - 1))
    if (i < 0):
        return None
    else:
        vty = xa_tr_env_ty(v, env)
        th = xa_avl_get((" ?tag:" + v), env)
        vt = (None if (th is None) else xa_avl_get(("vtag:" + str(tail(th))), ctx))
        fr = (xa_tr_dv_field(xa_tr_ty_head(vty), i, ctx) if (vt is None) else xa_tr_vtag_field(tail(vt), i))
        if (fr is None):
            return None
        else:
            tps = nth(1, fr)
            return xa_tr_inst_ty(nth(2, fr), xa_tr_bind_ty_args(tps, xa_tr_ty_args(vty, nth(0, fr)), None), xa_str_list_to_avl(tps, None))

# Keeps the type parameters of `tpset` that `tyenv` leaves unbound.
def xa_tr_unbound_loop(ks, tyenv, acc):
    if (ks is None):
        return acc
    elif (xa_avl_get(head(ks), tyenv) is None):
        return xa_tr_unbound_loop(tail(ks), tyenv, xa_avl_put(head(ks), True, acc))
    else:
        return xa_tr_unbound_loop(tail(ks), tyenv, acc)

# Instantiates a declared type over its own type parameters `tpset` bound by `tyenv`, or nil when it mentions a
# parameter that stays unbound. Openness is decided before substitution, so an argument type that is one of
# the caller's own type variables (a constrained generic's template check, where `a` may meet an ADT's `a`) is
# never mistaken for an unbound parameter of the callee.
def xa_tr_inst_ty(raw, tyenv, tpset):
    if al_truthy(xa_tr_ty_open_p(raw, xa_tr_unbound_loop(xa_avl_keys_stk([tpset], None), tyenv, None))):
        return None
    else:
        return xa_tr_subst_env(raw, tyenv)

# Joins the result types of two branches: identical types survive, anything else widens to unknown.
def xa_tr_join_ty(a, b):
    if (a is None):
        return None
    elif (b is None):
        return None
    elif al_equal(xa_tr_ty_key(a), xa_tr_ty_key(b)):
        return a
    else:
        return None

# Type of a quoted datum, so dispatch resolves on quoted literal arguments too. `'t` is the boolean `t` and types
# as `bool`, exactly as the typechecker (`xa-gtyp-quote-eval`) and the evaluator see it, never as `sym`.
def xa_tr_quote_ty(args):
    if (pairp(args) is None):
        return None
    else:
        q = head(args)
        if (q is None):
            return None
        elif al_eq(q, True):
            return sym("bool")
        elif stringp(q):
            return sym("str")
        elif f64p(q):
            return sym("f64")
        elif numberp(q):
            if al_truthy(xa_fixnum_fits(q)):
                return sym("i64")
            else:
                return None
        elif symbolp(q):
            return sym("sym")
        else:
            return None

# Element type of a `(list T)`, `(vec T)`, `(vec T N)` or `(pvec T)` container, used to see through `car` and
# every constant-index element read. A fixed-size `(vec T N)` carries the same element type as `(vec T)`.
def xa_tr_elem_ty(ty):
    if (pairp(ty) and
        al_truthy(xa_proper_list_p(ty)) and
        symbolp(head(ty)) and
        al_truthy(xa_str_in(string_downcase(str(head(ty))), "list", "vec", "pvec")) and
        (al_equal(xa_list_len(ty), 2) or
            (al_equal(xa_list_len(ty), 3) and al_equal(string_downcase(str(head(ty))), "vec")))):
        return nth(1, ty)
    else:
        return None

# Component types of a positionally typed container: the two sides of a `(pair A B)` or the slots of a
# `(tuple T0 T1 ...)`. nil for every other type expression, element containers included.
def xa_tr_slot_tys(ty):
    if (pairp(ty) and
        al_truthy(xa_proper_list_p(ty)) and
        symbolp(head(ty)) and
        (not (head(ty) is None)) and
        al_truthy(xa_str_in(string_downcase(str(head(ty))), "pair", "tuple")) and
        pairp(tail(ty))):
        return tail(ty)
    else:
        return None

# The two component types of a `(pair A B)`, nil for anything else: the shape `car` and `cdr` take apart.
def xa_tr_pair_tys(ty):
    if (pairp(ty) and
        al_truthy(xa_proper_list_p(ty)) and
        symbolp(head(ty)) and
        (not (head(ty) is None)) and
        al_equal(string_downcase(str(head(ty))), "pair") and
        al_equal(xa_list_len(ty), 3)):
        return tail(ty)
    else:
        return None

# Literal index of a constant-index element read `(at v 0)`, or -1 when the second argument is not a
# non-negative fixnum literal; only a literal index can name a slot of a `pair` or `tuple`.
def xa_tr_lit_idx(args):
    i = xa_nth_safe(1, args)
    if (numberp(i) and (f64p(i) is None) and (i >= 0)):
        return i
    else:
        return -1

# Call heads that read one element of a typed container: the slot readers `alien-verify` sees through, so a
# receiver inferred here matches the one the verifier infers for the same call. `pvec-ref` is the persistent
# vector's own reader, which `at` is statically rejected on.
def xa_tr_elem_read_head_p(hn):
    return xa_str_in(hn, "vec-ref", "at", "vec-get-or", "pvec-ref", "pvec-get", "pvec-get-or", "list-head-or")

# Type one element read yields: the element type of a `(list T)` / `(vec T)` / `(vec T N)` / `(pvec T)`, or the
# component a literal index selects inside a `(pair A B)` or `(tuple T0 ...)`. nil when the container type, or
# the index into a positional one, is unknown, which leaves the call untyped exactly as before.
def xa_tr_elem_read_ty(cty, args):
    e = xa_tr_elem_ty(cty)
    if (not (e is None)):
        return e
    else:
        slots = xa_tr_slot_tys(cty)
        i = xa_tr_lit_idx(args)
        if ((slots is None) or (i < 0)):
            return None
        else:
            return xa_nth_safe(i, slots)

# Type `car` reads: the element type of a container, or the left side of a `(pair A B)`.
def xa_tr_car_ty(cty):
    e = xa_tr_elem_ty(cty)
    if (not (e is None)):
        return e
    else:
        p = xa_tr_pair_tys(cty)
        if (p is None):
            return None
        else:
            return nth(0, p)

# Type `cdr` reads: a `(list T)` spine keeps its own type and a `(pair A B)` yields `B`. A vector or tuple tail
# has no type expression of its own, so it stays unknown.
def xa_tr_cdr_ty(cty):
    if al_truthy(xa_tr_list_ty_p(cty)):
        return cty
    else:
        p = xa_tr_pair_tys(cty)
        if (p is None):
            return None
        else:
            return nth(1, p)

# Tests whether a type expression is a `(list T)` spine that `cdr` preserves.
def xa_tr_list_ty_p(ty):
    return (pairp(ty) and (symbolp(head(ty)) and al_equal(string_downcase(str(head(ty))), "list")))

# Tests whether every type of a list equals `want`, used by the numeric builtin rules.
def xa_tr_all_ty_p(tys, want):
    if (tys is None):
        return True
    elif (al_truthy(head(tys)) and al_equal(xa_tr_ty_key(head(tys)), want)):
        return xa_tr_all_ty_p(tail(tys), want)
    else:
        return None

# The one type every element of an argument list shares, or nil when any is unknown or two disagree.
def xa_tr_uniform_ty(tys, first):
    if (tys is None):
        return first
    elif (head(tys) is None):
        return None
    elif (first is None):
        return xa_tr_uniform_ty(tail(tys), head(tys))
    elif al_equal(xa_tr_ty_key(head(tys)), xa_tr_ty_key(first)):
        return xa_tr_uniform_ty(tail(tys), first)
    else:
        return None

# Conservative result types of the builtins monomorphization must see through to resolve dispatch.
def xa_tr_builtin_ty(hn, tys):
    if al_truthy(xa_str_in(hn, "len", "fx+", "fx-", "fx*", "fx/", "string-find", "int", "byte")):
        return sym("i64")
    elif al_truthy(xa_str_in(hn, "cat", "str", "sub", "string-downcase", "string-upcase", "format-sexp")):
        return sym("str")
    elif al_equal(hn, "sym"):
        return sym("sym")
    elif al_truthy(xa_str_in(
        hn,
        "null",
        "pairp",
        "vecp",
        "mapp",
        "numberp",
        "stringp",
        "symbolp",
        "f64p",
        "not",
        "equal",
        "eq",
        "<",
        ">",
        "<=",
        ">=",
        "=",
        "fx<",
        "fx>",
        "fx<=",
        "fx>=",
        "fx=",
        "f64<",
        "f64>",
        "f64="
    )):
        return sym("bool")
    elif al_truthy(xa_str_in(hn, "f64+", "f64-", "f64*", "f64/", "float")):
        return sym("f64")
    elif al_equal(hn, "list"):
        u = xa_tr_uniform_ty(tys, None)
        if (u is None):
            return None
        else:
            return [sym("list"), u]
    elif al_equal(hn, "vec"):
        u = xa_tr_uniform_ty(tys, None)
        if (u is None):
            return None
        else:
            return [sym("vec"), u]
    elif al_truthy(xa_str_in(hn, "+", "-", "*")):
        if al_truthy(xa_tr_all_ty_p(tys, "i64")):
            return sym("i64")
        elif al_truthy(xa_tr_all_ty_p(tys, "f64")):
            return sym("f64")
        else:
            return None
    else:
        return None

# Resolves `ty` to a `(record ...)` / `(!record ...)` form, expanding top-level type aliases not shadowed by `tps`.
def xa_tr_rec_ty(ty, tps, ctx):
    if (ty is None):
        return None
    elif al_truthy(xa_rec_type_p(ty)):
        return ty
    elif (xa_avl_get(" ?ta", ctx) is None):
        return None
    else:
        tvs = (None if (tps is None) else xa_avl_keys_stk([tps], None))
        et = xa_tr_exp_ty(ty, tvs, ctx)
        if al_truthy(xa_rec_type_p(et)):
            return et
        else:
            return None

# Keyword name `":k"` pinned by a record lookup's literal key argument or its singleton type, else nil.
def xa_tr_rec_key(arg, kt):
    if (pairp(arg) and
        symbolp(head(arg)) and
        al_equal(string_downcase(str(head(arg))), "quote") and
        pairp(tail(arg))):
        return xa_rec_kw_name(nth(1, arg))
    elif (pairp(kt) and
        symbolp(head(kt)) and
        al_equal(string_downcase(str(head(kt))), "quote") and
        pairp(tail(kt))):
        return xa_rec_kw_name(nth(1, kt))
    else:
        return None

# Value type `V` of a typed `(map K V)` / `(!map K V)` / `(&map K V)` (expanding type aliases), or nil.
def xa_tr_map_val_ty(ty, tps, ctx):
    et = (None if (ty is None) else (ty if (pairp(ty) and
        al_truthy(xa_proper_list_p(ty)) and
        symbolp(head(ty)) and
        al_equal(xa_list_len(ty), 3) and
        al_truthy(xa_str_in(string_downcase(str(head(ty))), "map", "!map", "&map"))) else (None if (xa_avl_get(" ?ta", ctx) is None) else (
        lambda tvs:
            xa_tr_exp_ty(ty, tvs, ctx)
    )((None if (tps is None) else xa_avl_keys_stk([tps], None))))))
    if (pairp(et) and
        al_truthy(xa_proper_list_p(et)) and
        symbolp(head(et)) and
        al_equal(xa_list_len(et), 3) and
        al_truthy(xa_str_in(string_downcase(str(head(et))), "map", "!map", "&map"))):
        return xa_trat_fix_ty(nth(2, et), tps, ctx)
    else:
        return None

# Value type inferred for `(get|map-get|get-or|map-get-or m k [d])` when `m` is a typed `(map K V)`:
# `(? V)` for `get`/`map-get` or a literal-`nil` default, `V` for `get-or`/`map-get-or` when the default agrees.
def xa_tr_map_read_ty(is_or, tys, args, tps, ctx):
    vt = (xa_tr_map_val_ty(head(tys), tps, ctx) if pairp(tys) else None)
    if (vt is None):
        return None
    else:
        is_opt = (pairp(vt) and (symbolp(head(vt)) and al_equal(string_downcase(str(head(vt))), "?")))
        darg = xa_nth_safe(2, args)
        dty = xa_nth_safe(2, tys)
        if ((is_or is None) or (darg is None)):
            if al_truthy(is_opt):
                return vt
            else:
                return [sym("?"), vt]
        elif ((dty is None) or al_equal(xa_tr_ty_key(dty), xa_tr_ty_key(vt))):
            return vt
        else:
            return None

# Field or value type inferred for `(get r k)` / `(map-get r k)` (`is-or` nil) or `(get-or r k d)` /
# `(map-get-or r k d)` (`is-or` t) on a record type (including aliases) or a typed `(map K V)`.
def xa_tr_rec_read_ty(is_or, tys, args, tps, ctx):
    rty = (xa_tr_rec_ty(head(tys), tps, ctx) if pairp(tys) else None)
    k = (None if (rty is None) else xa_tr_rec_key(xa_nth_safe(1, args), xa_nth_safe(1, tys)))
    f = (None if (k is None) else xa_rec_field_of(xa_rec_p_fields(xa_rec_parse(rty)), k))
    if (f is None):
        if (rty is None):
            return xa_tr_map_read_ty(is_or, tys, args, tps, ctx)
        else:
            return None
    else:
        ft = xa_trat_fix_ty(nth(2, f), tps, ctx)
        req = nth(1, f)
        opt = (
            al_bool((req is None)) and
            (al_bool((is_or is None)) or al_bool((xa_nth_safe(2, args) is None)))
        )
        if (al_truthy(opt) and
            ((pairp(ft) and (symbolp(head(ft)) and al_equal(string_downcase(str(head(ft))), "?"))) is None)):
            return [sym("?"), ft]
        else:
            return ft

# Result type of an ordinary call: a declared return type, a constructor, an accessor, a container element read,
# a structural record field read or a builtin. A plain generic's open return type (an ADT accessor's `a`) is
# instantiated from the argument types at this call site, so reading a field of a `(Box i64)` yields `i64` and a
# trait method can dispatch on it. `args` carries the call's own arguments, the only place a literal slot index
# or record key can be read from.
def xa_tr_call_ty(hn0, tys, args, tps, ctx):
    hn = xa_bi_name(hn0)
    fh = xa_avl_get(("f:" + hn0), ctx)
    mk = xa_avl_get(("mk:" + hn0), ctx)
    vr = xa_avl_get(("var:" + hn0), ctx)
    ac = xa_avl_get(("acc:" + hn0), ctx)
    if (not (fh is None)):
        rec = tail(fh)
        if (nth(2, rec) is None):
            return nth(1, rec)
        else:
            return xa_tr_inst_ret(nth(3, rec), nth(0, rec), tys, nth(2, rec))
    elif (not (mk is None)):
        return string_to_symbol(tail(mk))
    elif (not (vr is None)):
        return string_to_symbol(tail(vr))
    elif (not (ac is None)):
        return tail(ac)
    elif (al_equal(hn, "car") and pairp(tys)):
        return xa_tr_car_ty(head(tys))
    elif (al_equal(hn, "cdr") and pairp(tys)):
        return xa_tr_cdr_ty(head(tys))
    elif (al_truthy(xa_tr_elem_read_head_p(hn)) and pairp(tys)):
        return xa_tr_elem_read_ty(head(tys), args)
    elif (al_truthy(xa_str_in(hn, "get", "map-get")) and al_equal(xa_list_len(args), 2)):
        return xa_tr_rec_read_ty(None, tys, args, tps, ctx)
    elif (al_truthy(xa_str_in(hn, "get-or", "map-get-or")) and al_equal(xa_list_len(args), 3)):
        return xa_tr_rec_read_ty(True, tys, args, tps, ctx)
    else:
        return xa_trxu_xf_ty(hn0, hn, tys, ctx)

# Instantiates a generic function's declared return type from one call site's argument types; nil when the
# result still mentions an unbound type parameter, exactly as an unannotated return does.
def xa_tr_inst_ret(rawret, ps, tys, tpset):
    if (rawret is None):
        return None
    else:
        return xa_tr_inst_ty(rawret, xa_tr_unify_params(ps, tys, tpset, None), tpset)

# Binds a type parameter to the first concrete argument type that reaches its declared position.
def xa_tr_unify(pat, ty, tpset, tyenv):
    if (pat is None):
        return tyenv
    elif (ty is None):
        return tyenv
    elif symbolp(pat):
        s = string_downcase(str(pat))
        if (al_truthy(xa_sb_has_p(s, tpset)) and (xa_avl_get(s, tyenv) is None)):
            return xa_avl_put(s, ty, tyenv)
        else:
            return tyenv
    elif (al_truthy(xa_rec_type_p(pat)) and al_truthy(xa_rec_type_p(ty))):
        return xa_tr_unify_pairs(xa_trmp_rec_pairs(pat, ty, None), tpset, tyenv)
    elif (pairp(pat) and pairp(ty)):
        return xa_tr_unify_l(tail(pat), tail(ty), tpset, xa_tr_unify1(head(pat), head(ty), tpset, tyenv))
    else:
        return tyenv

# Unifies label-aligned `(pattern . type)` field pairs of two record types (records are order-insensitive).
def xa_tr_unify_pairs(prs, tpset, tyenv):
    if (prs is None):
        return tyenv
    else:
        return xa_tr_unify_pairs(tail(prs), tpset, xa_tr_unify1(head(head(prs)), tail(head(prs)), tpset, tyenv))

# Indirection keeping `xa-tr-unify` free of non-tail direct self-recursion.
def xa_tr_unify1(pat, ty, tpset, tyenv):
    return xa_tr_unify(pat, ty, tpset, tyenv)

# Unifies the tails of two type expressions position by position.
def xa_tr_unify_l(ps, ts, tpset, tyenv):
    if (pairp(ps) and pairp(ts)):
        return xa_tr_unify_l(tail(ps), tail(ts), tpset, xa_tr_unify1(head(ps), head(ts), tpset, tyenv))
    else:
        return tyenv

# Unifies every declared parameter type of a constrained generic with its inferred argument type.
def xa_tr_unify_params(ps, tys, tpset, tyenv):
    if (pairp(ps) is None):
        return tyenv
    else:
        pty = (nth(1, head(ps)) if (pairp(head(ps)) and pairp(tail(head(ps)))) else None)
        aty = (head(tys) if pairp(tys) else None)
        return xa_tr_unify_params(tail(ps), (tail(tys) if pairp(tys) else None), tpset, xa_tr_unify(pty, aty, tpset, tyenv))

# Resolves each constrained type parameter to the concrete type the call site inferred.
def xa_tr_cp_types(cps, tyenv, fname, acc):
    if (cps is None):
        return reverse(acc)
    else:
        nm = head(head(cps))
        hit = xa_avl_get(nm, tyenv)
        if (hit is None):
            raise RuntimeError(("Type error: cannot infer type argument " + (nm + (" of constrained generic " + fname))))
        else:
            return xa_tr_cp_types(tail(cps), tyenv, fname, cons(tail(hit), acc))

# Rejects a type argument that cannot key one generated specialization, and returns the canonical identity of
# each: a named type's own name, or the structural key of a constructor application such as `(list i64)`.
def xa_tr_cp_idents(tys, cps, fname, acc):
    if (tys is None):
        return reverse(acc)
    else:
        nm = xa_tr_ty_ident(head(tys))
        if (nm is None):
            raise RuntimeError(("Type error: type " + (xa_tr_ty_show(head(tys)) + (" cannot instantiate type parameter " + (head(head(cps)) + (" of " + fname))))))
        else:
            return xa_tr_cp_idents(tail(tys), tail(cps), fname, cons(nm, acc))

# The mangled name component of each type argument of one instantiation, in declaration order.
def xa_tr_cp_comps(tys, cps, fname, acc):
    if (tys is None):
        return reverse(acc)
    else:
        c = xa_tr_ty_comp(head(tys))
        if (c is None):
            raise RuntimeError(("Type error: type " + (xa_tr_ty_show(head(tys)) + (" cannot instantiate type parameter " + (head(head(cps)) + (" of " + fname))))))
        else:
            return xa_tr_cp_comps(tail(tys), tail(cps), fname, cons(c, acc))

# Binds the type parameters of a parameterized impl to the type arguments of one concrete target.
def xa_tr_zip_env(ns, tys, acc):
    if ((ns is None) or (pairp(tys) is None)):
        return acc
    else:
        return xa_tr_zip_env(tail(ns), tail(tys), xa_avl_put(head(ns), head(tys), acc))

# The concrete type bound to each type parameter of a parameterized impl, in declaration order.
def xa_tr_env_tys(tps, tyenv, acc):
    if (tps is None):
        return reverse(acc)
    else:
        h = xa_avl_get(head(head(tps)), tyenv)
        return xa_tr_env_tys(tail(tps), tyenv, cons((None if (h is None) else tail(h)), acc))

# Tests whether `ty` implements trait `tlow`: directly, through a registered impl of its own shape, or through
# the parameterized impl of its constructor once every element constraint that impl declares holds in turn.
# The recursion is bounded by the monomorphization depth cap, so a constraint chain that never bottoms out
# fails closed here exactly as the instantiation it would have driven does.
def xa_tr_has_impl_p(tlow, ty, ctx, d):
    ident = xa_tr_ty_ident(ty)
    if (d > xa_tr_depth_cap()):
        return None
    elif (al_truthy(ident) and al_truthy(xa_sb_has_p(("i:" + xa_tr_k2(tlow, ident)), ctx))):
        return True
    else:
        return xa_tr_has_pimpl_p(tlow, ty, ctx, d)

# Resolution of one trait obligation through the parameterized impl of the type's own constructor.
def xa_tr_has_pimpl_p(tlow, ty, ctx, d):
    head_2 = (xa_tr_ty_head(ty) if (pairp(ty) and al_truthy(xa_proper_list_p(ty))) else None)
    pr = (None if (head_2 is None) else xa_avl_get(("p:" + xa_tr_k2(tlow, head_2)), ctx))
    if (pr is None):
        return None
    else:
        rec = tail(pr)
        args = tail(ty)
        if (al_equal(xa_list_len(nth(1, rec)), xa_list_len(args)) is None):
            return None
        else:
            return xa_tr_has_cps_p(nth(0, rec), xa_tr_env_tys(nth(0, rec), xa_tr_zip_env(nth(1, rec), args, None), None), ctx, (d + 1))

# Tests every element constraint of a parameterized impl against the types one target binds to it.
def xa_tr_has_cps_p(tps, tys, ctx, d):
    if (tps is None):
        return True
    elif al_truthy(xa_tr_has_traits_p(tail(head(tps)), head(tys), ctx, d)):
        return xa_tr_has_cps_p(tail(tps), tail(tys), ctx, d)
    else:
        return None

# Tests every trait of one bound against a concrete element type; an element whose type stayed unknown
# satisfies nothing.
def xa_tr_has_traits_p(traits, ty, ctx, d):
    if (traits is None):
        return True
    elif (ty is None):
        return None
    elif al_truthy(xa_tr_has_impl_p(string_downcase(head(traits)), ty, ctx, d)):
        return xa_tr_has_traits_p(tail(traits), ty, ctx, d)
    else:
        return None

# Display name of a type in a diagnostic: a declared type's own spelling, or the type expression itself.
def xa_tr_ty_disp_of(ty, ctx):
    nm = xa_tr_tyname(ty)
    if (nm is None):
        return xa_tr_ty_show(ty)
    else:
        return xa_tr_type_disp(nm, ctx)

# Enforces every trait constraint of one type parameter against the registered impls, resolving a structured
# type argument through the parameterized impl of its constructor.
def xa_tr_chk_one_impl(traits, ty, ctx):
    if (traits is None):
        return True
    elif al_truthy(xa_tr_has_impl_p(string_downcase(head(traits)), ty, ctx, 0)):
        return xa_tr_chk_one_impl(tail(traits), ty, ctx)
    else:
        raise RuntimeError(("Type error: type " + (xa_tr_ty_disp_of(ty, ctx) + (" does not implement trait " + head(traits)))))

# Enforces the trait constraints of every type parameter of one instantiation.
def xa_tr_chk_impls(cps, tys, ctx):
    if (cps is None):
        return True
    else:
        _c = xa_tr_chk_one_impl(tail(head(cps)), head(tys), ctx)
        return xa_tr_chk_impls(tail(cps), tail(tys), ctx)

# Binds the constrained type parameters of a specialization to their concrete type arguments.
def xa_tr_bind_cps(cps, tys, tyenv):
    if (cps is None):
        return tyenv
    else:
        return xa_tr_bind_cps(tail(cps), tail(tys), xa_avl_put(head(head(cps)), head(tys), tyenv))

# Tests whether one type parameter carries a trait constraint on this generic.
def xa_tr_cp_member_p(nm, cps):
    if (cps is None):
        return None
    elif al_equal(nm, head(head(cps))):
        return True
    else:
        return xa_tr_cp_member_p(nm, tail(cps))

# Keeps the unconstrained type parameters of a generic, which survive into the specialized header.
def xa_tr_free_tps(alltp, cps, acc):
    if (alltp is None):
        return reverse(acc)
    elif al_truthy(xa_tr_cp_member_p(head(alltp), cps)):
        return xa_tr_free_tps(tail(alltp), cps, acc)
    else:
        return xa_tr_free_tps(tail(alltp), cps, cons(head(alltp), acc))

# Converts a list of type-parameter names back into header symbols.
def xa_tr_syms(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_tr_syms(tail(xs), cons(string_to_symbol(head(xs)), acc))

# Converts effect-parameter names back into `!e` header symbols, so a specialization re-declares every effect
# parameter its inherited capability spec still mentions.
def xa_tr_eff_syms(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_tr_eff_syms(tail(xs), cons(string_to_symbol(("!" + head(xs))), acc))

# Substitutes the concrete type arguments into the declared parameter list of a specialization.
def xa_tr_subst_params(ps, tyenv, acc):
    if (pairp(ps) is None):
        return reverse(acc)
    else:
        p = head(ps)
        return xa_tr_subst_params(tail(ps), tyenv, cons(
            (
                cons(head(p), cons(xa_trat_subst_sub(nth(1, p), tyenv), tail(tail(p))))
                if (pairp(p) and pairp(tail(p)))
                else p
            ),
            acc
        ))

# Builds the canonical owner key `<fn>|<t1>|<t2>...` (each part `xa-tr-klen`, so injective) of a monomorphized instance
# so two distinct concrete type-argument tuples whose z-encoded `<fn>__xat_...` symbols ever collide are detected.
def xa_tr_spec_owner_loop(names, acc):
    if (names is None):
        return acc
    else:
        return xa_tr_spec_owner_loop(tail(names), (acc + ("|" + xa_tr_klen(head(names)))))

# Queues one monomorphized instance, rejecting z-encoded specialization name collisions and depth cap
# overflow. `benv` carries the complete type substitution of a parameterized impl's instance, which binds
# every type parameter of its template rather than only the constrained ones; `owner` names the module that
# wrote such an impl, so the generated helper keeps that module's privacy.
def xa_tr_enqueue(fnlow, spec, names, tyargs, benv, owner, st):
    okey = xa_tr_spec_owner_loop(names, xa_tr_klen(fnlow))
    prev = xa_avl_get(("s:" + spec), nth(0, st))
    if ((not (prev is None)) and al_equal(tail(prev), okey)):
        return st
    elif (not (prev is None)):
        raise RuntimeError(("Impl error: trait specializations " + (tail(prev) + (" and " + (okey + (" both generate " + (spec + "; rename one so the generated names stay distinct")))))))
    else:
        d = (nth(2, st) + 1)
        if (d > xa_tr_depth_cap()):
            raise RuntimeError(("Type error: trait specialization depth exceeded while instantiating " + fnlow))
        else:
            return [
                xa_avl_put(
                    ("s:" + spec),
                    okey,
                    (nth(0, st) if (owner is None) else xa_avl_put(("so:" + spec), owner, nth(0, st)))
                ),
                cons([fnlow, spec, tyargs, d, benv], nth(1, st)),
                nth(2, st)
            ]

# Concrete type-parameter substitution of the specialization being rewritten, or nil outside one.
def xa_tr_sub_of(tps):
    h = xa_avl_get(" ?sub", tps)
    if (h is None):
        return None
    else:
        return tail(h)

# Tests whether the rewriter is walking a template's abstract check copy.
def xa_tr_abs_p(tps):
    return xa_sb_has_p(" ?abs", tps)

# Tests whether a template type variable carries a given trait among its declared bounds (abstract mode only).
def xa_tr_tv_bound_p(nm, tlow, tps):
    h = xa_avl_get(nm, tps)
    return ((xa_tr_eff_member_p(tlow, tail(h)) if pairp(tail(h)) else None) if (not (h is None)) else None)

# Rewrites the declared type of one `(name T)` / `(name . T)` binder under a specialization's substitution.
def xa_tr_subst_binder(v, sub):
    if ((sub is None) or (pairp(v) is None)):
        return v
    elif pairp(tail(v)):
        return cons(head(v), cons(xa_trat_subst_sub(nth(1, v), sub), tail(tail(v))))
    elif (tail(v) is None):
        return v
    else:
        return cons(head(v), xa_trat_subst_sub(tail(v), sub))

# Rewrites the declared types of a proper binder list (lambda parameters, `bind` binders) under a substitution.
def xa_tr_subst_plist(ps, sub):
    if (al_truthy(sub) and pairp(ps) and al_truthy(xa_proper_list_p(ps))):
        return xa_tr_subst_params(ps, sub, None)
    else:
        return ps

# Rewrites a list of argument expressions, returning `(arguments types state)`.
def xa_tr_rw_args(xs, env, tps, ctx, st, acc, tacc):
    if (pairp(xs) is None):
        return [reverse(acc), reverse(tacc), st]
    else:
        r = xa_tr_rw_expr(head(xs), env, xa_trmp_want_clear(tps), ctx, st)
        return xa_tr_rw_args(tail(xs), env, tps, ctx, nth(2, r), cons(nth(0, r), acc), cons(nth(1, r), tacc))

# Rewrites a body form list, returning `(forms type-of-last state)`.
def xa_tr_rw_body(xs, env, tps, ctx, st, acc):
    if (pairp(xs) is None):
        return [reverse(acc), None, st]
    else:
        r = xa_tr_rw_expr(head(xs), env, (xa_trmp_want_clear(tps) if pairp(tail(xs)) else tps), ctx, st)
        if pairp(tail(xs)):
            return xa_tr_rw_body(tail(xs), env, tps, ctx, nth(2, r), cons(nth(0, r), acc))
        else:
            return [reverse(cons(nth(0, r), acc)), nth(1, r), nth(2, r)]

# Rewrites `let` / `let*` / `par-let` bindings, extending the inference environment as it goes. Inside a
# specialization each binder's declared type is instantiated, so `((tmp a) x)` binds `tmp` at the concrete type.
def xa_tr_rw_bnds(bnds, ienv, benv, seq, tps, ctx, st, acc):
    if (pairp(bnds) is None):
        return [reverse(acc), benv, st]
    else:
        b = head(bnds)
        v = xa_tr_subst_binder((head(b) if pairp(b) else b), xa_tr_sub_of(tps))
        init = (nth(1, b) if (pairp(b) and pairp(tail(b))) else None)
        nm = (xa_tr_chk_local(string_downcase(str(v))) if symbolp(v) else (xa_tr_chk_local(string_downcase(str(head(v)))) if (pairp(v) and symbolp(head(v))) else None))
        dty = (None if (pairp(v) is None) else (nth(1, v) if pairp(tail(v)) else (None if (tail(v) is None) else tail(v))))
        r = xa_tr_rw_expr(init, ienv, xa_trmp_want_put(tps, dty), ctx, st)
        ity = (xa_tr_adt_field_ty(init, ienv, ctx) if (nth(1, r) is None) else nth(1, r))
        ty = (ity if (dty is None) else dty)
        benv2 = (benv if (nm is None) else xa_avl_put(nm, ty, benv))
        nb = (cons(v, cons(nth(0, r), tail(tail(b)))) if pairp(b) else b)
        return xa_tr_rw_bnds(tail(bnds), (benv2 if al_truthy(seq) else ienv), benv2, seq, tps, ctx, nth(2, r), cons(nb, acc))

# Rewrites `cond` clauses, joining the result types of every arm.
def xa_tr_rw_cls(cls, env, tps, ctx, st, acc, ty, first):
    if (pairp(cls) is None):
        return [reverse(acc), ty, st]
    else:
        c = head(cls)
        r = xa_tr_rw_body((c if pairp(c) else None), env, tps, ctx, st, None)
        return xa_tr_rw_cls(tail(cls), env, tps, ctx, nth(2, r), cons((nth(0, r) if pairp(c) else c), acc), (nth(1, r) if al_truthy(first) else xa_tr_join_ty(ty, nth(1, r))), None)

# Rewrites `case` clause bodies while leaving the key datums of each clause intact; `sv` names the scrutinee
# variable when this `case` is a lowered ADT `match`, so each arm knows the variant its tag selects.
def xa_tr_rw_case_cls(cls, sv, env, tps, ctx, st, acc):
    if (pairp(cls) is None):
        return [reverse(acc), st]
    else:
        c = head(cls)
        benv = (xa_tr_case_arm_env(sv, head(c), env) if pairp(c) else env)
        r = xa_tr_rw_body((tail(c) if pairp(c) else None), benv, tps, ctx, st, None)
        return xa_tr_rw_case_cls(tail(cls), sv, env, tps, ctx, nth(2, r), cons((cons(head(c), nth(0, r)) if pairp(c) else c), acc))

# Rewrites `match` clause bodies with every pattern binder bound as an unknown local.
def xa_tr_rw_match_cls(cls, env, tps, ctx, st, acc):
    if (pairp(cls) is None):
        return [reverse(acc), st]
    else:
        c = head(cls)
        benv = (xa_tr_pat_env([head(c)], env) if pairp(c) else env)
        r = xa_tr_rw_body((tail(c) if pairp(c) else None), benv, tps, ctx, st, None)
        return xa_tr_rw_match_cls(tail(cls), env, tps, ctx, nth(2, r), cons((cons(head(c), nth(0, r)) if pairp(c) else c), acc))

# Checks every argument of a resolved trait method call against the instantiated signature.
def xa_tr_chk_args(ps, tys, tp, dty, mdisp, i):
    if (ps is None):
        return True
    else:
        want = xa_tr_subst_tp(tail(head(ps)), tp, dty)
        got = (head(tys) if pairp(tys) else None)
        if ((got is None) or
            al_equal(xa_tr_ty_key(want), "any") or
            al_equal(xa_tr_ty_key(got), xa_tr_ty_key(want))):
            return xa_tr_chk_args(tail(ps), (tail(tys) if pairp(tys) else None), tp, dty, mdisp, (i + 1))
        else:
            raise RuntimeError(("Type error: argument " + (str((i + 1)) + (" of trait method " + (mdisp + (" expects " + (xa_tr_ty_show(want) + (" but got " + xa_tr_ty_show(got)))))))))

# Declared parameter types of a trait method instantiated at the receiver type.
def xa_tr_stub_ptys(ps, tp, dty, acc):
    if (pairp(ps) is None):
        return reverse(acc)
    else:
        return xa_tr_stub_ptys(tail(ps), tp, dty, cons(xa_tr_subst_tp(tail(head(ps)), tp, dty), acc))

# Typed stub parameters `((p0 T0) (p1 T1) ...)` over a list of parameter types.
def xa_tr_stub_params(ptys, i, acc):
    if (pairp(ptys) is None):
        return reverse(acc)
    else:
        return xa_tr_stub_params(tail(ptys), (i + 1), cons([string_to_symbol(("p" + str(i))), head(ptys)], acc))

# Binds each argument of a stubbed call to a fresh `__xat_a<i>` temporary, returning the `let` binding list.
def xa_tr_stub_tmps(args, i, acc):
    if (pairp(args) is None):
        return reverse(acc)
    else:
        return xa_tr_stub_tmps(tail(args), (i + 1), cons([string_to_symbol(("__xat_a" + str(i))), head(args)], acc))

# Capability clause re-declaring a trait method's normalized effects (lowercase `!cap` names) on its stub type, or
# `!pure` when it is pure (omitting the 3rd `fn` slot would leave the stub unannotated and require `!dyn` in any
# module that also has escaping effectful closures).
def xa_tr_stub_caps(effs):
    if (effs is None):
        return sym("!pure")
    elif (tail(effs) is None):
        return string_to_symbol(head(effs))
    else:
        return xa_tr_syms(effs, None)

# Stands in for a trait method call on a template type variable inside the template's abstract check copy:
#   (let ((__xat_a0 arg0) ...)
#     (let ((__xat_stub (__xa_uniq nil (lambda ((p0 T0) ...) -> R (error ...)) '(fn (T0 ...) R !eff))))
#       (funcall __xat_stub __xat_a0 ...)))
# (the typed binder in the shape macro expansion gives every annotated `let`). The arguments are evaluated first,
# outside every generated binder, and the declared function type carries the method's exact signature and
# effects (`!pure` when pure) at that type variable, so the typechecker and capability checker see the call the
# trait declares while no impl is chosen. The copy is never called, so the stub body never runs.
def xa_tr_stub_call(mrec, tp, dty, args):
    ptys = xa_tr_stub_ptys(nth(2, mrec), tp, dty, None)
    rty = xa_tr_subst_tp(nth(3, mrec), tp, dty)
    fty = [sym("fn"), ptys, rty, xa_tr_stub_caps(nth(4, mrec))]
    lam = [
        sym("lambda"),
        xa_tr_stub_params(ptys, 0, None),
        sym("->"),
        rty,
        [sym("error"), ("unreachable trait method stub " + nth(1, mrec))]
    ]
    tmps = xa_tr_stub_tmps(args, 0, None)
    return [
        sym("let"),
        tmps,
        [
            sym("let"),
            [[sym("__xat_stub"), [sym("__xa_uniq"), None, lam, [sym("quote"), fty]]]],
            cons(sym("funcall"), cons(sym("__xat_stub"), xa_tr_binder_syms(tmps, None)))
        ]
    ]

# The binder symbols of a `let` binding list, in order.
def xa_tr_binder_syms(bnds, acc):
    if (pairp(bnds) is None):
        return reverse(acc)
    else:
        return xa_tr_binder_syms(tail(bnds), cons(head(head(bnds)), acc))

# Looks up the generated helper of one trait method at a concrete receiver type, named or structured.
def xa_tr_impl_hit(tlow, dty, hn, ctx):
    ident = xa_tr_ty_ident(dty)
    if (ident is None):
        return None
    else:
        return xa_avl_get(("im:" + xa_tr_k3(tlow, ident, hn)), ctx)

# Resolves a concrete trait-method call directly to its impl helper, with zero runtime dispatch. A receiver
# typed by a type parameter is only legal inside a template's abstract check copy, and only when the trait is
# among that variable's declared bounds; it becomes a typed stub there (`xa-tr-stub-call`). A structured
# receiver with no impl of its own shape goes to the parameterized impl of its constructor.
def xa_tr_rw_method(hn, args, tys, tps, ctx, st):
    if al_truthy(xa_trdyn_recv_p(tys)):
        return xa_trdyn_rw_call(hn, args, tys, ctx, st)
    elif al_truthy(xa_trmp_mp_trec_p(xa_trmp_trec(tail(xa_avl_get(("m:" + hn), ctx)), ctx))):
        return xa_trmp_rw_method(hn, args, tys, tps, ctx, st)
    else:
        return xa_tr_rw_method_1(hn, args, tys, tps, ctx, st)

# The Wave-T11 receiver-dispatch path of `xa-tr-rw-method`.
def xa_tr_rw_method_1(hn, args, tys, tps, ctx, st):
    tlow = tail(xa_avl_get(("m:" + hn), ctx))
    trec = tail(xa_avl_get(("t:" + tlow), ctx))
    tdisp = nth(0, trec)
    tp = nth(1, trec)
    mrec = xa_tr_find_method(nth(2, trec), hn)
    ps = nth(2, mrec)
    mdisp = nth(1, mrec)
    _ar = (
        True
        if al_equal(xa_list_len(args), xa_list_len(ps))
        else raise_err(("Type error: trait method " + (mdisp + (" expects " + (str(xa_list_len(ps)) + " arguments")))))
    )
    dty = nth(nth(5, mrec), tys)
    dname = xa_tr_tyname(dty)
    _u = (
        raise_err(("Type error: cannot infer the receiver type of trait method " + mdisp))
        if (dty is None)
        else True
    )
    tvar = (xa_sb_has_p(dname, tps) if al_truthy(dname) else None)
    _tv = (
        raise_err(("Type error: type parameter " + (dname + (" lacks required trait constraint " + tdisp))))
        if (al_truthy(tvar) and (xa_tr_tv_bound_p(dname, tlow, tps) is None))
        else True
    )
    rty = xa_tr_subst_tp(nth(3, mrec), tp, dty)
    _ck = xa_tr_chk_args(ps, tys, tp, dty, mdisp, 0)
    impl = (None if al_truthy(tvar) else xa_tr_impl_hit(tlow, dty, hn, ctx))
    if al_truthy(tvar):
        return [xa_tr_stub_call(mrec, tp, dty, args), rty, st]
    elif (not (impl is None)):
        return [cons(string_to_symbol(tail(impl)), args), rty, st]
    else:
        return xa_tr_rw_bmethod(hn, args, tps, ctx, st, tlow, tdisp, tp, mrec, xa_trdyn_disp_ty(dty, tlow, tps, ctx), rty)

# Resolves a trait-method call whose receiver is a structured type through the parameterized impl of its
# constructor: the impl's type parameters are bound from the receiver, every element constraint is enforced,
# and the method template is monomorphized once per receiver type under the impl helper name of the shared
# naming contract (`(Ord (list i64))` reaches `__xat_impl_ord_list_i64_cmp`). A recursive call on the same
# receiver type finds that instance already queued, so the specialized body keeps its own tail recursion.
# Inside a template's abstract check copy the call becomes a typed stub instead, once the bounds of the
# template's own type variables are shown to cover the impl's element constraints.
def xa_tr_rw_bmethod(hn, args, tps, ctx, st, tlow, tdisp, tp, mrec, dty, rty):
    head_2 = (xa_tr_ty_head(dty) if (pairp(dty) and al_truthy(xa_proper_list_p(dty))) else None)
    pr = (None if (head_2 is None) else xa_avl_get(("p:" + xa_tr_k2(tlow, head_2)), ctx))
    _im = (True if al_truthy(pr) else (xa_trxu_refused(tdisp, xa_tr_ty_show(dty), xa_trxu_pimpl_refusal(tlow, xa_tr_zenc(head_2), ctx)) if (al_truthy(head_2) and al_truthy(xa_trxu_pimpl_refusal(tlow, xa_tr_zenc(head_2), ctx))) else raise_err(("Type error: type " + (xa_tr_ty_disp_of(dty, ctx) + (" does not implement trait " + tdisp))))))
    rec = tail(pr)
    targs = nth(1, rec)
    tas = tail(dty)
    _ar = (
        True
        if al_equal(xa_list_len(targs), xa_list_len(tas))
        else raise_err(("Type error: type " + (xa_tr_ty_show(dty) + (" does not implement trait " + tdisp))))
    )
    tyenv = xa_tr_zip_env(targs, tas, None)
    itps = nth(0, rec)
    itys = xa_tr_env_tys(itps, tyenv, None)
    if al_truthy(xa_tr_abs_p(tps)):
        _en = xa_tr_chk_entail(itps, itys, tps, ctx, tdisp)
        return [xa_tr_stub_call(mrec, tp, dty, args), rty, st]
    else:
        _el = xa_tr_chk_impls(itps, itys, ctx)
        _sp = xa_tr_chk_conc_supers(xa_tr_all_supers(tlow, ctx), dty, tdisp, ctx)
        comp = xa_tr_ty_comp(dty)
        _c = (
            raise_err(("Type error: type " + (xa_tr_ty_show(dty) + (" cannot instantiate trait " + tdisp))))
            if (comp is None)
            else True
        )
        tmpl = xa_tr_bimpl_name(tlow, xa_tr_zenc(head_2), hn)
        own = xa_avl_get(("io:" + tmpl), ctx)
        spec = xa_tr_impl_name_c(tlow, comp, hn)
        st1 = xa_tr_enqueue(tmpl, spec, [xa_tr_ty_ident(dty)], itys, tyenv, (None if (own is None) else tail(own)), st)
        return [cons(string_to_symbol(spec), args), rty, st1]

# Re-checks every supertrait obligation at the concrete type one parameterized impl is instantiated for. Pass
# A proves the obligation structurally over the whole constructor; this proves it again for the exact element
# types the call supplies, so `(cmp (list (make-NoEq 1)) ...)` is rejected when `NoEq` has no `Eq` impl even
# though `(list a)` does have one for every `a` that is `Eq`.
def xa_tr_chk_conc_supers(ss, dty, tdisp, ctx):
    if (ss is None):
        return True
    elif al_truthy(xa_tr_has_impl_p(head(ss), dty, ctx, 0)):
        return xa_tr_chk_conc_supers(tail(ss), dty, tdisp, ctx)
    else:
        raise RuntimeError(("Type error: type " + (xa_tr_ty_show(dty) + (" must implement supertrait " + (xa_tr_trait_disp(head(ss), ctx) + (" required by " + tdisp))))))

# Requires every trait of a callee constraint among the bounds of the template type variable bound to it.
def xa_tr_chk_tv_traits(traits, nm, tps):
    if (traits is None):
        return True
    elif al_truthy(xa_tr_tv_bound_p(nm, string_downcase(head(traits)), tps)):
        return xa_tr_chk_tv_traits(tail(traits), nm, tps)
    else:
        raise RuntimeError(("Type error: type parameter " + (nm + (" lacks required trait constraint " + head(traits)))))

# Entailment of one constraint by an open type argument inside a template's abstract check copy: the type's
# constructor must carry a parameterized impl of the trait. The impl's own element constraints are enforced
# when an instance is built, at the concrete types the caller supplies there.
def xa_tr_chk_abs_traits(traits, ty, ctx):
    h = (xa_tr_ty_head(ty) if (pairp(ty) and al_truthy(xa_proper_list_p(ty))) else None)
    if (h is None):
        raise RuntimeError(("Type error: type " + (xa_tr_ty_show(ty) + " cannot instantiate a trait-constrained type parameter")))
    else:
        return xa_tr_chk_abs_loop(traits, ty, h, ctx)

# Checks one open type argument against each trait of a bound, by the parameterized impls of its constructor.
def xa_tr_chk_abs_loop(traits, ty, h, ctx):
    if (traits is None):
        return True
    elif al_truthy(xa_sb_has_p(("p:" + xa_tr_k2(string_downcase(head(traits)), h)), ctx)):
        return xa_tr_chk_abs_loop(tail(traits), ty, h, ctx)
    else:
        raise RuntimeError(("Type error: type " + (xa_tr_ty_show(ty) + (" does not implement trait " + head(traits)))))

# Checks the trait constraints of one constrained generic call made inside a template's abstract check copy: a
# type argument that is one of the template's own type variables must carry every trait the callee requires
# (bounded polymorphism), a concrete one must be a named type implementing each of them, and a structured one
# must have a parameterized impl of each.
def xa_tr_chk_entail(cps, tys, tps, ctx, fname):
    if (cps is None):
        return True
    else:
        ty = head(tys)
        nm = xa_tr_tyname(ty)
        _c = (xa_tr_chk_tv_traits(tail(head(cps)), nm, tps) if (al_truthy(nm) and al_truthy(xa_sb_has_p(nm, tps))) else (xa_tr_chk_one_impl(tail(head(cps)), ty, ctx) if (not (nm is None)) else (xa_tr_chk_abs_traits(tail(head(cps)), ty, ctx) if pairp(ty) else raise_err(("Type error: type " + (xa_tr_ty_show(ty) + (" cannot instantiate type parameter " + (head(head(cps)) + (" of " + fname)))))))))
        return xa_tr_chk_entail(tail(cps), tail(tys), tps, ctx, fname)

# Rewrites a call of a constrained generic to its monomorphized instance, queueing the instance. Inside a
# template's abstract check copy the call goes to the callee's own check copy instead, once the bounds of the
# template's type variables are shown to cover the callee's constraints; no instance is queued from there.
def xa_tr_rw_generic(hn, args, tys, tps, ctx, st):
    return xa_trmp_rw_generic(hn, args, tys, tps, ctx, st)

# Tests whether a substituted type still mentions an unbound type parameter, making it unusable.
def xa_tr_ty_open_p(ty, tpset):
    return xa_tr_ty_open_loop([ty], tpset)

# Explicit-stack scan for leftover type parameters inside a substituted type expression.
def xa_tr_ty_open_loop(stk, tpset):
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if (x is None):
            return xa_tr_ty_open_loop(rem, tpset)
        elif symbolp(x):
            if al_truthy(xa_sb_has_p(string_downcase(str(x)), tpset)):
                return True
            else:
                return xa_tr_ty_open_loop(rem, tpset)
        elif pairp(x):
            return xa_tr_ty_open_loop(cons(head(x), cons(tail(x), rem)), tpset)
        else:
            return xa_tr_ty_open_loop(rem, tpset)

# Rewrites one call form, resolving trait methods and constrained generics by their argument types.
def xa_tr_rw_call(hn, e, env, tps, ctx, st):
    r = xa_trmp_rw_call_args(hn, tail(e), env, tps, ctx, st)
    if al_truthy(xa_tr_env_has_p(hn, env)):
        return [cons(head(e), nth(0, r)), None, nth(2, r)]
    elif al_truthy(xa_sb_has_p(("f:" + hn), ctx)):
        return xa_trdyn_null_wrap(hn, r, e, env, tps, ctx)
    elif al_truthy(xa_sb_has_p(("m:" + hn), ctx)):
        return xa_tr_rw_method(hn, nth(0, r), nth(1, r), tps, ctx, nth(2, r))
    elif al_truthy(xa_sb_has_p(("g:" + hn), ctx)):
        return xa_tr_rw_generic(hn, nth(0, r), nth(1, r), tps, ctx, nth(2, r))
    elif (string_find(hn, "__xat__chk", 0) >= 0):
        raise RuntimeError(("Trait error: forbidden internal compiler name " + (hn + ": a template check copy is never callable")))
    else:
        return xa_trdyn_null_wrap(hn, r, e, env, tps, ctx)

# Rewrites a `lambda`, binding its parameters before walking the body. Inside a specialization the parameter and
# return annotations are instantiated at the concrete types.
def xa_tr_rw_lambda(hd, args, env, tps, ctx, st):
    lh = xa_parse_lambda_hdr(args)
    sub = xa_tr_sub_of(tps)
    lps = xa_tr_subst_plist(nth(0, lh), sub)
    lret = (nth(3, lh) if (sub is None) else xa_trat_subst_sub(nth(3, lh), sub))
    benv = xa_tr_params_env(lps, env)
    r = xa_tr_rw_body(nth(4, lh), benv, xa_trmp_want_put(tps, (lret if al_truthy(nth(2, lh)) else None)), ctx, st, None)
    pfx = ([hd, lps, sym("->"), lret] if al_truthy(nth(2, lh)) else [hd, lps])
    return [xa_append_fast(pfx, nth(0, r)), None, nth(2, r)]

# Positional value types produced by a `bind`/`mv-let` producer type (`(values T1 T2 ...)` -> `(T1 T2 ...)`,
# any other concrete type -> `(T)`, nil -> nil), expanding top-level aliases when needed.
def xa_tr_values_tys(pty, tps, ctx):
    if (pty is None):
        return None
    else:
        et = (pty if (pairp(pty) and symbolp(head(pty)) and al_equal(string_downcase(str(head(pty))), "values")) else (pty if (xa_avl_get(" ?ta", ctx) is None) else xa_tr_exp_ty(pty, (None if (tps is None) else xa_avl_keys_stk([tps], None)), ctx)))
        if (pairp(et) and
            al_truthy(xa_proper_list_p(et)) and
            symbolp(head(et)) and
            al_equal(string_downcase(str(head(et))), "values")):
            return tail(et)
        else:
            return [et]

# Binds `bind`/`mv-let` parameters into `env`, keeping explicit `(x T)` annotations and filling bare binders
# from the producer's positional `(values T1 T2 ...)` types `ptys`.
def xa_tr_bind_params_env(ps, ptys, env):
    if (pairp(ps) is None):
        return env
    else:
        p = head(ps)
        nm = (xa_tr_chk_local(string_downcase(str(p))) if symbolp(p) else (xa_tr_chk_local(string_downcase(str(head(p)))) if (pairp(p) and symbolp(head(p))) else None))
        pty = (head(ptys) if pairp(ptys) else None)
        ty = (nth(1, p) if (pairp(p) and pairp(tail(p))) else pty)
        return xa_tr_bind_params_env(tail(ps), (tail(ptys) if pairp(ptys) else None), (env if (nm is None) else xa_avl_put(nm, ty, env)))

# Rewrites `bind` / `mv-let`: the producer under the enclosing scope, the body with every bare or typed `(x T)`
# binder in scope (declared type or positional type from `(values ...)`), taking the body's type.
def xa_tr_rw_bind(hd, args, e, env, tps, ctx, st):
    if ((pairp(args) and pairp(tail(args))) is None):
        return [e, None, st]
    else:
        bnds = xa_tr_subst_plist(head(args), xa_tr_sub_of(tps))
        rp = xa_tr_rw_expr(nth(1, args), env, xa_trmp_want_put(tps, xa_trmp_values_want(bnds)), ctx, st)
        ptys = xa_tr_values_tys(nth(1, rp), tps, ctx)
        benv = (
            xa_tr_bind_params_env(bnds, ptys, env)
            if al_truthy(xa_proper_list_p(bnds))
            else xa_tr_pat_env([bnds], env)
        )
        r = xa_tr_rw_body(tail(tail(args)), benv, tps, ctx, nth(2, rp), None)
        return [cons(hd, cons(bnds, cons(nth(0, rp), nth(0, r)))), nth(1, r), nth(2, r)]

# Rewrites `__xa_uniq`, instantiating its quoted type annotation inside a specialization or normalizing any
# associated-type projection it carries, and failing closed if an unresolved projection remains.
def xa_tr_rw_uniq(hd, args, env, tps, ctx, st):
    if al_truthy(xa_mty_marker_spec(args)):
        return xa_tr_rw_mty_marker(hd, args, env, tps, ctx, st)
    else:
        return xa_tr_rw_uniq_ann(hd, args, env, tps, ctx, st)

# Rewrites a Wave-T18 pattern marker: the quoted spec gets the specialization's substitution (types inside type
# patterns), the wrapped code is rewritten, and the local inferencer learns the binder's type from the spec.
def xa_tr_rw_mty_marker(hd, args, env, tps, ctx, st):
    spec = xa_mty_marker_spec(args)
    sub = xa_tr_sub_of(tps)
    nspec = (xa_trat_subst_sub(spec, sub) if al_truthy(sub) else spec)
    r = xa_tr_rw_expr(nth(1, args), env, xa_trmp_want_clear(tps), ctx, st)
    return [[hd, None, nth(0, r), None, [sym("quote"), nspec]], xa_tr_mty_ty(nspec, nth(1, r), env), nth(2, r)]

# Raw type the local inferencer gives a marker: a type pattern's type (the wrapped type for `any`), the
# non-`nil` part for `__xa_nn`, a single static descriptor's type for `__xa_msrc`, else the wrapped type.
def xa_tr_mty_ty(spec, ity, env):
    hd = str(head(spec))
    if al_equal(hd, "__xa_mty"):
        return xa_tr_mty_clip(spec, ity)
    elif al_equal(hd, "__xa_nn"):
        if al_equal(xa_mpat_hn(ity), "?"):
            return nth(1, ity)
        else:
            return ity
    elif al_equal(hd, "__xa_msrc"):
        if (pairp(tail(spec)) and (tail(tail(spec)) is None)):
            return xa_tr_sdx_ty(nth(1, spec), env)
        else:
            return None
    elif al_equal(hd, "__xa_many"):
        return None
    else:
        return ity

# Raw type of a static descriptor (a variable, a type-pattern marker or a record field marker), else nil: the
# marker path down to the root variable is collected, then applied innermost first.
def xa_tr_sdx_ty(sdx, env):
    return xa_tr_sdx_path(sdx, None, env)

# Collects the marker path of a descriptor (innermost step first) and types its root.
def xa_tr_sdx_path(sdx, ops, env):
    spec = (
        xa_mty_marker_spec(tail(sdx))
        if (pairp(sdx) and al_equal(head(sdx), sym("__xa_uniq")))
        else None
    )
    if (symbolp(sdx) and (not (sdx is None))):
        return xa_tr_sdx_apply(ops, xa_tr_env_ty(str(sdx), env))
    elif (spec is None):
        return None
    elif al_equal(str(head(spec)), "__xa_mty"):
        return xa_tr_sdx_path(nth(2, sdx), cons(spec, ops), env)
    elif al_equal(str(head(spec)), "__xa_mfld"):
        return xa_tr_sdx_path(nth(1, spec), cons(spec, ops), env)
    else:
        return None

# Applies collected descriptor steps to a root type.
def xa_tr_sdx_apply(ops, ty):
    if (ops is None):
        return ty
    elif al_equal(str(head(head(ops))), "__xa_mty"):
        return xa_tr_sdx_apply(tail(ops), xa_tr_mty_clip(head(ops), ty))
    else:
        return xa_tr_sdx_apply(tail(ops), xa_tr_field_ty(ty, str(nth(2, head(ops))), str(nth(3, head(ops)))))

# Raw type of a type-pattern marker over a value of raw type `ity`: the pattern's type, or for `any` (a binder arm)
# `ity` without its `?` once an earlier unguarded arm matched `nil`.
def xa_tr_mty_clip(spec, ity):
    if ((symbolp(nth(1, spec)) and al_equal(string_downcase(str(nth(1, spec))), "any")) is None):
        return nth(1, spec)
    elif (al_equal(xa_mpat_hn(ity), "?") and al_truthy(xa_mpat_member_equal_p(["nil"], nth(2, spec)))):
        return nth(1, ity)
    else:
        return ity

# Raw type of field `k` (mode "req" / "opt" / "dflt") of a raw record or map type, else nil.
def xa_tr_field_ty(ty, k, mode):
    if al_truthy(xa_rec_type_p(ty)):
        f = assoc(k, xa_rec_p_fields(xa_rec_parse(ty)))
        if (f is None):
            return None
        elif (al_equal(mode, "opt") and (nth(1, f) is None)):
            return [sym("?"), nth(2, f)]
        else:
            return nth(2, f)
    elif (al_equal(xa_mpat_hn(ty), "map") and al_equal(xa_list_len(ty), 3)):
        if al_equal(mode, "opt"):
            return [sym("?"), nth(2, ty)]
        else:
            return nth(2, ty)
    else:
        return None

# Rewrites `__xa_uniq` with a quoted type annotation (see `xa-tr-rw-uniq`).
def xa_tr_rw_uniq_ann(hd, args, env, tps, ctx, st):
    q0 = xa_nth_safe(2, args)
    qq = (pairp(q0) and (symbolp(head(q0)) and (al_equal(str(head(q0)), "quote") and pairp(tail(q0)))))
    sub = xa_tr_sub_of(tps)
    qt = (
        (xa_trat_subst_sub(nth(1, q0), sub) if al_truthy(sub) else xa_trat_fix_ty(nth(1, q0), tps, ctx))
        if al_truthy(qq)
        else None
    )
    _up = (
        raise_err(("Type error: cannot resolve associated type projection " + format_sexp(qt)))
        if (al_truthy(qq) and al_truthy(xa_trat_has_proj_p(qt, ctx)))
        else True
    )
    r = xa_trmp_rw_args_w(
        args,
        [None, (xa_trat_fix_ty(qt, tps, ctx) if al_truthy(qq) else None)],
        None,
        None,
        env,
        xa_trmp_want_clear(tps),
        ctx,
        st,
        None,
        None
    )
    chg = ((sub if al_truthy(sub) else xa_trat_has_proj_p(nth(1, q0), ctx)) if al_truthy(qq) else None)
    q = ([sym("quote"), qt] if al_truthy(chg) else q0)
    ra = nth(0, r)
    na = (cons(head(ra), cons(nth(1, ra), cons(q, tail(tail(tail(ra)))))) if al_truthy(chg) else ra)
    return [cons(hd, na), (nth(1, q) if al_truthy(qq) else xa_nth_safe(1, nth(1, r))), nth(2, r)]

# Rewrites one compound form, dispatching the binding forms before ordinary calls.
def xa_tr_rw_form(hd, hn, args, e, env, tps, ctx, st):
    if al_truthy(xa_str_in(hn, "quote", "__xa_vec_lit")):
        return [e, (xa_tr_quote_ty(args) if al_equal(hn, "quote") else sym("vec")), st]
    elif al_truthy(xa_str_in(hn, "let", "let*", "par-let")):
        seq = al_equal(hn, "let*")
        rb = xa_tr_rw_bnds(head(args), env, env, seq, xa_trmp_want_clear(tps), ctx, st, None)
        r = xa_tr_rw_body(tail(args), nth(1, rb), tps, ctx, nth(2, rb), None)
        return [cons(hd, cons(nth(0, rb), nth(0, r))), nth(1, r), nth(2, r)]
    elif al_equal(hn, "lambda"):
        return xa_tr_rw_lambda(hd, args, env, tps, ctx, st)
    elif al_truthy(xa_str_in(hn, "mv-let", "bind")):
        return xa_tr_rw_bind(hd, args, e, env, tps, ctx, st)
    elif al_equal(hn, "if"):
        r = xa_trmp_rw_if_args(args, env, tps, ctx, st)
        return [
            cons(hd, nth(0, r)),
            (
                xa_tr_join_ty(nth(1, nth(1, r)), nth(2, nth(1, r)))
                if al_equal(xa_list_len(args), 3)
                else None
            ),
            nth(2, r)
        ]
    elif al_equal(hn, "cond"):
        r = xa_tr_rw_cls(args, env, tps, ctx, st, None, None, True)
        return [cons(hd, nth(0, r)), nth(1, r), nth(2, r)]
    elif al_equal(hn, "case"):
        rk = xa_tr_rw_expr(head(args), env, xa_trmp_want_clear(tps), ctx, st)
        r = xa_tr_rw_case_cls(tail(args), xa_tr_case_tag_var(head(args)), env, tps, ctx, nth(2, rk), None)
        return [cons(hd, cons(nth(0, rk), nth(0, r))), None, nth(1, r)]
    elif al_equal(hn, "match"):
        rk = xa_tr_rw_expr(head(args), env, xa_trmp_want_clear(tps), ctx, st)
        r = xa_tr_rw_match_cls(tail(args), env, tps, ctx, nth(2, rk), None)
        return [cons(hd, cons(nth(0, rk), nth(0, r))), None, nth(1, r)]
    elif al_equal(hn, "recv-match"):
        r = xa_tr_rw_match_cls(args, env, tps, ctx, st, None)
        return [cons(hd, nth(0, r)), None, nth(1, r)]
    elif al_truthy(xa_str_in(hn, "progn", "with-arena", "catch-return")):
        r = xa_tr_rw_body(args, env, tps, ctx, st, None)
        return [cons(hd, nth(0, r)), nth(1, r), nth(2, r)]
    elif (al_equal(hn, "__xa_uniq") and al_truthy(xa_trdyn_mspec(args))):
        return xa_trdyn_rw_marker(hd, args, st)
    elif al_equal(hn, "__xa_uniq"):
        return xa_tr_rw_uniq(hd, args, env, tps, ctx, st)
    elif (al_equal(hn, "pack-dyn") and al_truthy(xa_trdyn_pack_form_p(cons(hd, args)))):
        return xa_trdyn_rw_pack(args, env, tps, ctx, st)
    else:
        return xa_tr_rw_call(hn, e, env, tps, ctx, st)

# Receiver type of an integer literal during trait dispatch, matching `xa-typ-int-lit-type` exactly: a 61-bit
# fixnum is `i64`; a BigInt literal still inside the signed 64-bit window stays unknown, because the
# `allowbig` codegen path legitimately takes one where an `i64` is declared; anything wider is the exact
# `int`, so `(sq 1000000000000000000000000)` dispatches to `(impl (Dbl int) ...)` instead of failing to infer
# a receiver at all.
def xa_tr_lit_ty(e):
    if al_truthy(xa_fixnum_fits(e)):
        return sym("i64")
    elif ((e >= -9223372036854775808) and (e <= 9223372036854775807)):
        return None
    else:
        return sym("int")

# Rewrites one expression, returning `(rewritten-form inferred-type state)`.
def xa_tr_rw_expr(e, env, tps, ctx, st):
    if (e is None):
        return [e, None, st]
    elif stringp(e):
        return [e, sym("str"), st]
    elif f64p(e):
        return [e, sym("f64"), st]
    elif numberp(e):
        return [e, xa_tr_lit_ty(e), st]
    elif symbolp(e):
        s = string_downcase(str(e))
        if (al_truthy(xa_sb_has_p(("m:" + s), ctx)) and (xa_tr_env_has_p(s, env) is None)):
            raise RuntimeError(("Unbound variable: " + s))
        else:
            return [e, (sym("bool") if al_equal(s, "t") else xa_tr_env_ty(s, env)), st]
    elif (pairp(e) is None):
        return [e, None, st]
    elif (symbolp(head(e)) is None):
        r = xa_tr_rw_args(e, env, tps, ctx, st, None, None)
        return [nth(0, r), None, nth(2, r)]
    else:
        return xa_tr_rw_form(head(e), string_downcase(str(head(e))), tail(e), e, env, tps, ctx, st)

# Validates a `(a Trait ...)` constraint list and returns its trait names.
def xa_tr_cnames(xs, fname, nm, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(xs) and symbolp(head(xs)) and (al_bool((head(xs) is None)) is None)):
        return xa_tr_cnames(tail(xs), fname, nm, cons(str(head(xs)), acc))
    else:
        raise RuntimeError(("Type error: invalid trait constraint on type parameter " + (nm + (" of " + fname))))

# Collects the trait-constrained type parameters of one `def` header in declaration order.
def xa_tr_hdr_cparams(ps, fname, acc):
    if ((pairp(ps) is None) or al_truthy(xa_trmp_kw_p(head(ps)))):
        return reverse(acc)
    elif pairp(head(ps)):
        return xa_tr_hdr_cparams(tail(ps), fname, cons(
            cons(
                string_downcase(str(head(head(ps)))),
                xa_tr_cnames(tail(head(ps)), fname, str(head(head(ps))), None)
            ),
            acc
        ))
    else:
        return xa_tr_hdr_cparams(tail(ps), fname, acc)

# Fails closed when a constraint names a trait the program never declared.
def xa_tr_chk_traits(traits, nm, fname, ctx):
    if (traits is None):
        return True
    elif al_truthy(xa_sb_has_p(("t:" + string_downcase(head(traits))), ctx)):
        return xa_tr_chk_traits(tail(traits), nm, fname, ctx)
    else:
        raise RuntimeError(("Type error: unknown trait " + (head(traits) + (" in constraint on type parameter " + (nm + (" of " + fname))))))

# Validates every constraint of one constrained generic header.
def xa_tr_chk_cparams(cps, fname, ctx):
    if (cps is None):
        return True
    else:
        _c = xa_tr_chk_traits(tail(head(cps)), head(head(cps)), fname, ctx)
        return xa_tr_chk_cparams(tail(cps), fname, ctx)

# Bounds of one constrained type parameter with the transitive supertraits of each declared bound appended, so
# a `(a Ord)` parameter of a generic whose trait declares `:super (Eq a)` also carries `Eq`: its body may call
# a supertrait method on `a` directly and pass `a` on to a generic constrained by the supertrait alone.
def xa_tr_close_bounds(traits, ctx):
    return xa_tr_close_bounds_loop(traits, ctx, reverse(traits))

# Appends the supertrait closure of each declared bound onto the reversed bound list.
def xa_tr_close_bounds_loop(todo, ctx, acc):
    if (todo is None):
        return reverse(acc)
    else:
        return xa_tr_close_bounds_loop(tail(todo), ctx, xa_tr_push_supers(xa_tr_all_supers(string_downcase(head(todo)), ctx), ctx, acc))

# Pushes one supertrait closure onto a reversed bound list, skipping the traits it already names.
def xa_tr_push_supers(ss, ctx, acc):
    if (ss is None):
        return acc
    else:
        return xa_tr_push_supers(tail(ss), ctx, (
            acc
            if al_truthy(xa_tr_eff_member_p(head(ss), xa_tr_low_list(acc, None)))
            else cons(xa_tr_trait_disp(head(ss), ctx), acc)
        ))

# Closes the bounds of every constrained type parameter of one generic header under supertraits.
def xa_tr_cps_with_supers(cps, ctx, acc):
    if (cps is None):
        return reverse(acc)
    else:
        return xa_tr_cps_with_supers(tail(cps), ctx, cons(cons(head(head(cps)), xa_tr_close_bounds(tail(head(cps)), ctx)), acc))

# Records one definition as either a constrained generic template or a plain callable signature. Slot 11 keeps
# the header's effect parameters, which `xa-parse-fn-hdr` reports apart from the type parameters of slot 10 and
# which every specialization must re-declare for its own `!e` capability spec to parse. A method template of a
# parameterized impl is always recorded as a template, even when the impl constrains none of its type
# parameters, so one worklist monomorphizes constrained and unconstrained blanket impls alike.
def xa_tr_add_sig(f, ctx):
    hdr = nth(1, f)
    hi = xa_parse_fn_hdr(hdr, "Function error")
    fname = nth(0, hi)
    alltp = nth(2, hi)
    eps = nth(3, hi)
    tpset = xa_str_list_to_avl(alltp, None)
    cps0 = (xa_tr_hdr_cparams(tail(hdr), fname, None) if pairp(hdr) else None)
    sig = xa_split_defun_sig(tail(tail(tail(f))))
    ret = (nth(1, sig) if al_truthy(nth(0, sig)) else None)
    _c = xa_tr_chk_cparams(cps0, fname, ctx)
    _sh = xa_tref_chk_shorthand(cps0, fname, ctx)
    gc = (
        [cps0, None, None]
        if (al_truthy(xa_tr_bimpl_name_p(fname)) and
            ((xa_trmp_split_where(tail(hdr)) if pairp(hdr) else None) is None))
        else xa_trmp_generic_cons(hdr, fname, alltp, cps0, nth(2, f), ret, ctx)
    )
    cps1 = head(gc)
    if ((cps1 is None) and (xa_tr_bimpl_name_p(fname) is None)):
        return xa_avl_put(
            ("f:" + fname),
            [nth(2, f), (None if al_truthy(xa_tr_ty_open_p(ret, tpset)) else ret), tpset, ret],
            ctx
        )
    else:
        return xa_avl_put(
            ("g:" + fname),
            [
                head(f),
                hdr,
                nth(2, f),
                nth(0, sig),
                nth(1, sig),
                nth(2, sig),
                nth(3, sig),
                nth(4, sig),
                xa_tr_cps_with_supers(cps1, ctx, None),
                tpset,
                alltp,
                eps,
                nth(1, gc),
                nth(2, gc),
                xa_tref_hdr_econs(hdr, eps, fname, ctx)
            ],
            ctx
        )

# Collects every definition signature of the expanded program before monomorphization runs, reading a definition
# left wrapped by module flattening through its `__xa_mod_top` wrapper, and records macro and FFI import names
# (`x:`) so no trait method can take one.
def xa_tr_collect_sigs(forms, ctx):
    if (forms is None):
        return ctx
    else:
        f0 = head(forms)
        f = (
            nth(2, f0)
            if (pairp(f0) and
                al_equal(head(f0), sym("__xa_mod_top")) and
                pairp(tail(f0)) and
                pairp(tail(tail(f0))))
            else f0
        )
        hn = (string_downcase(str(head(f))) if (pairp(f) and symbolp(head(f))) else "")
        if (al_truthy(xa_str_in(hn, "defun", "defun-local", "def", "def-")) and
            pairp(tail(f)) and
            pairp(tail(tail(f)))):
            return xa_tr_collect_sigs(tail(forms), xa_tr_add_sig(f, ctx))
        elif (al_truthy(xa_str_in(hn, "defmacro", "extern-c")) and
            pairp(tail(f)) and
            symbolp(nth(1, f)) and
            (not (nth(1, f) is None))):
            return xa_tr_collect_sigs(tail(forms), xa_avl_put(("x:" + string_downcase(str(nth(1, f)))), True, ctx))
        else:
            return xa_tr_collect_sigs(tail(forms), ctx)

# Lowercase names of the top-level `defmacro` forms of a program.
def xa_tr_macro_names(forms, acc):
    if (forms is None):
        return acc
    elif (pairp(head(forms)) and
        symbolp(head(head(forms))) and
        pairp(tail(head(forms))) and
        al_equal(string_downcase(str(head(head(forms)))), "defmacro") and
        symbolp(nth(1, head(forms))) and
        (not (nth(1, head(forms)) is None))):
        return xa_tr_macro_names(tail(forms), xa_avl_put(string_downcase(str(nth(1, head(forms)))), True, acc))
    else:
        return xa_tr_macro_names(tail(forms), acc)

# First `(method . trait)` of the top-level `trait` forms (and of the `__xa_trait_meta` records seeded from sibling
# interfaces) whose method name is a user macro, or nil.
def xa_tr_macro_hit(forms, mset):
    if (forms is None):
        return None
    elif (pairp(head(forms)) and symbolp(head(head(forms))) and pairp(tail(head(forms)))):
        f = head(forms)
        hn = string_downcase(str(head(f)))
        hit = (xa_tr_macro_hit_ms(tail(tail(f)), string_downcase(str(head(nth(1, f)))), mset, None) if (al_equal(hn, "trait") and pairp(nth(1, f)) and symbolp(head(nth(1, f)))) else (xa_tr_macro_hit_ms(xa_append_fast(nth(4, f), xa_nth_safe(6, f)), nth(1, f), mset, True) if (al_truthy(xa_str_in(hn, "__xa_trait_meta", "__xa_trait_meta2")) and
            pairp(tail(tail(tail(tail(f))))) and
            stringp(nth(1, f))) else None))
        if (hit is None):
            return xa_tr_macro_hit(tail(forms), mset)
        else:
            return hit
    else:
        return xa_tr_macro_hit(tail(forms), mset)

# First method of one trait's method list (source signatures, or metadata tuples when `meta`) named like a macro.
def xa_tr_macro_hit_ms(ms, tlow, mset, meta):
    if (pairp(ms) is None):
        return None
    else:
        m = head(ms)
        nm = (string_downcase(head(m)) if (al_truthy(meta) and pairp(m) and stringp(head(m))) else (string_downcase(str(nth(1, m))) if ((meta is None) and
            al_truthy(xa_trmp_assoc_entry_p(m)) and
            pairp(tail(m)) and
            symbolp(nth(1, m))) else (string_downcase(str(head(m))) if ((meta is None) and pairp(m) and symbolp(head(m)) and (not (head(m) is None))) else None)))
        if (al_truthy(nm) and al_truthy(xa_sb_has_p(nm, mset))):
            return cons(nm, tlow)
        else:
            return xa_tr_macro_hit_ms(tail(ms), tlow, mset, meta)

# Rejects any top-level `trait` in `forms` or seeded `__xa_trait_meta` in `ifm` whose method name is in `mset`.
def xa_tr_chk_macro_set(forms, ifm, mset):
    if (mset is None):
        return True
    else:
        hit = xa_tr_macro_hit((forms if (ifm is None) else xa_append_fast(forms, ifm)), mset)
        if (hit is None):
            return True
        else:
            raise RuntimeError(("Trait error: method " + (head(hit) + (" of trait " + (tail(hit) + (" collides with the definition of " + (head(hit) + " in this unit")))))))

# Rejects a trait method named like a user macro before user macros are expanded and stripped: the macro would
# silently rewrite every call of the method (and, through a seeded trait, a sibling unit's method) into its
# expansion. Runs on the forms `xa-expand-user-macros-if` receives, with the sibling interface's metadata.
def xa_tr_chk_macro_collide(forms, ifm):
    return xa_tr_chk_macro_set(forms, ifm, xa_tr_macro_names(forms, None))

# Rejects any top-level `trait` in `forms` or seeded `__xa_trait_meta` in `ifm` whose method name is bound by an
# unqualified top-level `(import ...)` in `unqual` (`name -> (mod . "mod/name")`).
def xa_tr_chk_unqual_imports(forms, ifm, unqual):
    if (unqual is None):
        return True
    else:
        hit = xa_tr_macro_hit((forms if (ifm is None) else xa_append_fast(forms, ifm)), unqual)
        if (hit is None):
            return True
        else:
            uhit = xa_avl_get(head(hit), unqual)
            qn = (head(hit) if (uhit is None) else tail(tail(uhit)))
            raise RuntimeError(("Trait error: method " + (head(hit) + (" of trait " + (tail(hit) + (" collides with imported " + (qn + " in this unit")))))))

# Fails closed when a trait method takes the name of a definition, macro or FFI import of this unit (generated
# struct and ADT helpers included), or a builtin, module-qualified or reserved name. A trait seeded from a
# sibling unit's interface is checked as well: calls resolve by head name, so such a method would silently
# capture every call of the existing function in this unit, a private `def-` helper or a builtin alike.
def xa_tr_chk_collisions(ks, ctx):
    if (ks is None):
        return True
    elif ((al_len(head(ks)) > 2) and al_equal(al_sub(head(ks), 0, 2), "m:")):
        nm = al_sub(head(ks), 2, al_len(head(ks)))
        tlow = tail(xa_avl_get(head(ks), ctx))
        if ((xa_tr_qual_name_ok_p(nm) is None) or
            al_truthy(xa_tr_reserved_name_p(nm)) or
            al_truthy(xa_tr_builtin_name_p(xa_tr_base_name(nm)))):
            raise RuntimeError(("Trait error: invalid method name " + (nm + (" in trait " + tlow))))
        elif (al_truthy(xa_sb_has_p(("f:" + nm), ctx)) or
            al_truthy(xa_sb_has_p(("g:" + nm), ctx)) or
            al_truthy(xa_sb_has_p(("x:" + nm), ctx))):
            raise RuntimeError(("Trait error: method " + (nm + (" of trait " + (tlow + (" collides with the definition of " + (nm + " in this unit")))))))
        else:
            return xa_tr_chk_collisions(tail(ks), ctx)
    else:
        return xa_tr_chk_collisions(tail(ks), ctx)

# Splits a declared return spec into `(type . refinement-predicate)`: a two-element `(T pred)` whose predicate
# mentions `result` or starts with a comparison or type predicate (the shapes `xa-split-ret-refinement-tp` reads as
# refinements) yields its predicate; any other spec yields `(spec . nil)`.
def xa_tr_split_ret(rawret):
    if (pairp(rawret) and
        al_truthy(xa_proper_list_p(rawret)) and
        pairp(tail(rawret)) and
        (tail(tail(rawret)) is None) and
        pairp(nth(1, rawret)) and
        symbolp(head(rawret)) and
        (not (head(rawret) is None)) and
        (xa_str_in(string_downcase(str(head(rawret))), "values", "fn", "struct", "?", "tuple") is None) and
        (al_truthy(xa_ret_mentions_result_p(nth(1, rawret))) or
            al_truthy(xa_ret_pred_head_p(nth(1, rawret))))):
        return cons(head(rawret), nth(1, rawret))
    else:
        return cons(rawret, None)

# Rewrites the refinement predicate of every `(x T pred)` parameter under the parameter environment, so a trait
# call inside an inline refinement resolves like one in the body.
def xa_tr_rw_prefs(ps, env, tps, ctx, st, acc):
    if (pairp(ps) is None):
        return [reverse(acc), st]
    else:
        p = head(ps)
        if (pairp(p) and al_truthy(xa_proper_list_p(p)) and pairp(tail(p)) and pairp(tail(tail(p)))):
            r = xa_tr_rw_expr(nth(2, p), env, tps, ctx, st)
            return xa_tr_rw_prefs(tail(ps), env, tps, ctx, nth(2, r), cons(cons(head(p), cons(nth(1, p), cons(nth(0, r), tail(tail(tail(p)))))), acc))
        else:
            return xa_tr_rw_prefs(tail(ps), env, tps, ctx, st, cons(p, acc))

# Rewrites the leading `requires` / `ensures` / `decreases` clauses of a definition body, an `ensures` clause seeing
# `result` at the declared return type through `renv`; returns `(clauses remaining-body state)`.
def xa_tr_rw_ctrs(body, env, renv, tps, ctx, st, acc):
    if (pairp(body) and
        pairp(head(body)) and
        symbolp(head(head(body))) and
        (not (head(head(body)) is None)) and
        al_truthy(xa_str_in(string_downcase(str(head(head(body)))), "requires", "ensures", "decreases"))):
        c = head(body)
        r = xa_tr_rw_args(tail(c), (renv if al_equal(string_downcase(str(head(c))), "ensures") else env), tps, ctx, st, None, None)
        return xa_tr_rw_ctrs(tail(body), env, renv, tps, ctx, nth(2, r), cons(cons(head(c), nth(0, r)), acc))
    else:
        return [reverse(acc), body, st]

# Rewrites a definition's signature and body: parameter refinements, the return refinement `rpred` and the leading
# contract clauses (both seeing `result` at the declared return type `rty`), then the body. Returns
# `(params return-predicate body state)`.
def xa_tr_rw_sig_body(ps, body, env, rty, rpred, tps, ctx, st):
    pr = xa_tr_rw_prefs(ps, env, tps, ctx, st, None)
    renv = xa_avl_put("result", rty, env)
    rr = (
        [None, None, nth(1, pr)]
        if (rpred is None)
        else xa_tr_rw_expr(rpred, renv, tps, ctx, nth(1, pr))
    )
    cr = xa_tr_rw_ctrs(body, env, renv, tps, ctx, nth(2, rr), None)
    br = xa_tr_rw_body(nth(1, cr), env, xa_trmp_want_put(tps, xa_trat_fix_ty(rty, tps, ctx)), ctx, nth(2, cr), None)
    return [nth(0, pr), nth(0, rr), xa_append_fast(nth(0, cr), nth(0, br)), nth(2, br)]

# Rewrites one ordinary definition under its parameter environment: inline refinements, contracts and body.
def xa_tr_rw_def(f, hi, ctx, st):
    ps = nth(2, f)
    sig = xa_split_defun_sig(tail(tail(tail(f))))
    spl = (xa_tr_split_ret(nth(1, sig)) if al_truthy(nth(0, sig)) else cons(None, None))
    r = xa_tr_rw_sig_body(ps, nth(4, sig), xa_tr_params_env(ps, None), head(spl), tail(spl), xa_trmp_def_tps(nth(0, hi), xa_str_list_to_avl(nth(2, hi), None), ctx), ctx, st)
    ret = (nth(1, sig) if (tail(spl) is None) else [head(spl), nth(1, r)])
    tail_2 = (cons(nth(3, sig), nth(2, r)) if al_truthy(nth(2, sig)) else nth(2, r))
    full = (cons(sym("->"), cons(ret, tail_2)) if al_truthy(nth(0, sig)) else tail_2)
    return [cons(head(f), cons(nth(1, f), cons(nth(0, r), full))), nth(3, r)]

# Builds one monomorphized instance of a constrained generic, rewriting its body at the bound types. The
# specialized header keeps the unconstrained type parameters and every effect parameter of the template, so a
# `!e` capability spec carried over from the template still names a declared effect variable. The body is
# walked with the concrete substitution in `tps`, so its local `let`, `lambda`, `bind` and `__xa_uniq`
# annotations are instantiated as well as its header. An instance of a parameterized impl's method template
# carries its own complete substitution, which binds every type parameter of the template and leaves none
# abstract in the generated helper.
def xa_tr_make_spec(it, ctx, st):
    fnlow = nth(0, it)
    g = tail(xa_avl_get(("g:" + fnlow), ctx))
    cps = nth(8, g)
    benv = xa_nth_safe(4, it)
    tyenv = xa_trmp_spec_env(
        (
            xa_tr_bind_cps(cps, nth(2, it), None)
            if (benv is None)
            else xa_trdyn_unmark_env(nth(10, g), benv)
        ),
        ctx
    )
    rest = (
        xa_tr_free_tps(nth(10, g), cps, None)
        if (benv is None)
        else xa_trdyn_marked_vars(nth(10, g), benv, None)
    )
    effenv = xa_tref_spec_effenv(xa_nth_safe(14, g), xa_tref_bang_names(nth(11, g), None), tyenv, fnlow, ctx)
    gp = xa_tref_spec_parts(g, effenv)
    hps = xa_append_fast(
        xa_tr_syms(rest, None),
        xa_tr_eff_syms(xa_tref_undet(nth(11, g), effenv, None), None)
    )
    nps = xa_tr_subst_params(nth(0, gp), tyenv, None)
    nhdr = (string_to_symbol(nth(1, it)) if (hps is None) else cons(string_to_symbol(nth(1, it)), hps))
    spl = (xa_tr_split_ret(nth(1, gp)) if al_truthy(nth(3, g)) else cons(None, None))
    rty = xa_trat_subst_sub(head(spl), tyenv)
    r = xa_tr_rw_sig_body(nps, nth(3, gp), xa_tr_params_env(nps, None), rty, tail(spl), xa_trmp_spec_tps(fnlow, g, tyenv, xa_str_list_to_avl(rest, None), ctx), ctx, [nth(0, st), nth(1, st), nth(3, it)])
    ret = (rty if (tail(spl) is None) else [rty, nth(1, r)])
    tail_2 = (
        cons(nth(2, gp), nth(2, r))
        if (al_truthy(nth(5, g)) and (xa_tref_pure_sym_p(nth(2, gp)) is None))
        else nth(2, r)
    )
    full = (cons(sym("->"), cons(ret, tail_2)) if al_truthy(nth(3, g)) else tail_2)
    st2 = nth(3, r)
    return cons(cons(nth(0, g), cons(nhdr, cons(nth(0, r), full))), [nth(0, st2), nth(1, st2), nth(2, st)])

# Lowercase trait bounds of one type parameter of a template, or `t` when the template leaves it unconstrained.
def xa_tr_bounds_of(nm, cps):
    if (cps is None):
        return True
    elif al_equal(nm, head(head(cps))):
        return xa_tr_low_list(tail(head(cps)), None)
    else:
        return xa_tr_bounds_of(nm, tail(cps))

# Lowercases every name of a list.
def xa_tr_low_list(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_tr_low_list(tail(xs), cons(string_downcase(head(xs)), acc))

# Maps every type parameter of a template to its bounds for the abstract-mode rewriter.
def xa_tr_abs_tps(alltp, cps, acc):
    if (alltp is None):
        return acc
    else:
        return xa_tr_abs_tps(tail(alltp), cps, xa_avl_put(head(alltp), xa_tr_bounds_of(head(alltp), cps), acc))

# Builds the abstract check copy `<fn>__xat__chk` of a constrained generic template: the template with its type
# variables kept abstract (constraints dropped) and its body rewritten in abstract mode, where a trait call on a
# type variable must be covered by that variable's bounds and becomes a typed stub, and a constrained generic
# call checks its constraints and calls the callee's own check copy. Emitted as a private definition, the copy
# is typechecked and capability-checked like any dead code, so a template is checked even when nothing calls
# it, while the tree shaker drops the copy from the binary; nothing ever calls it.
def xa_tr_make_chk(fnlow, ctx, st):
    g = tail(xa_avl_get(("g:" + fnlow), ctx))
    alltp = nth(10, g)
    ab = xa_trmp_chk_tps(fnlow, g, xa_avl_put(" ?abs", True, xa_tr_abs_tps(alltp, nth(8, g), None)), ctx)
    tps = head(ab)
    hps = xa_append_fast(xa_tr_syms(alltp, None), xa_append_fast(tail(ab), xa_tr_eff_syms(nth(11, g), None)))
    nhdr = cons(string_to_symbol(xa_tr_chk_name(fnlow)), hps)
    ps = xa_trmp_fix_params(nth(2, g), tps, ctx, None)
    ret0 = xa_trat_fix_ty(nth(4, g), tps, ctx)
    spl = (xa_tr_split_ret(ret0) if al_truthy(nth(3, g)) else cons(None, None))
    r = xa_tr_rw_sig_body(ps, nth(7, g), xa_tr_params_env(ps, None), head(spl), tail(spl), tps, ctx, st)
    ret = (ret0 if (tail(spl) is None) else [head(spl), nth(1, r)])
    tail_2 = (cons(nth(6, g), nth(2, r)) if al_truthy(nth(5, g)) else nth(2, r))
    full = (cons(sym("->"), cons(ret, tail_2)) if al_truthy(nth(3, g)) else tail_2)
    return [cons(sym("defun-local"), cons(nhdr, cons(nth(0, r), full))), nth(3, r)]

# Drains the specialization worklist, emitting each instance and queueing the ones it reaches.
def xa_tr_drain(st, ctx, acc):
    if (nth(1, st) is None):
        return cons(reverse(acc), st)
    else:
        it = head(nth(1, st))
        r = xa_tr_make_spec(it, ctx, [nth(0, st), tail(nth(1, st)), nth(2, st)])
        return xa_tr_drain(tail(r), ctx, cons(head(r), acc))

# Walks the top level, replacing each constrained generic template by its abstract check copy and rewriting
# every other definition and expression; a form left wrapped by module flattening is rewritten inside its
# `__xa_mod_top` wrapper the same way.
def xa_tr_rw_top(forms, ctx, st, acc):
    if (forms is None):
        return [reverse(acc), st]
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f)) and pairp(tail(f))):
            hn = string_downcase(str(head(f)))
            if (al_truthy(xa_str_in(hn, "defun", "defun-local", "def", "def-")) and pairp(tail(tail(f)))):
                hi = xa_parse_fn_hdr(nth(1, f), "Function error")
                r = (
                    xa_tr_make_chk(nth(0, hi), ctx, st)
                    if al_truthy(xa_sb_has_p(("g:" + nth(0, hi)), ctx))
                    else xa_tr_rw_def(f, hi, ctx, st)
                )
                return xa_tr_rw_top(tail(forms), ctx, nth(1, r), cons(nth(0, r), acc))
            elif al_truthy(xa_str_in(
                hn,
                "export",
                "extern-c",
                "export-c",
                "defmacro",
                "__xa_mod_priv_meta",
                "__xa_type_meta",
                "__xa_struct_meta",
                "__xa_data_meta"
            )):
                return xa_tr_rw_top(tail(forms), ctx, st, cons(f, acc))
            elif (al_equal(hn, "__xa_mod_top") and pairp(tail(tail(f)))):
                r = xa_tr_rw_top1([nth(2, f)], ctx, st)
                return xa_tr_rw_top(tail(forms), ctx, nth(1, r), cons([sym("__xa_mod_top"), nth(1, f), head(nth(0, r))], acc))
            else:
                r = xa_tr_rw_expr(f, None, None, ctx, st)
                return xa_tr_rw_top(tail(forms), ctx, nth(2, r), cons(nth(0, r), acc))
        else:
            return xa_tr_rw_top(tail(forms), ctx, st, cons(f, acc))

# Indirection keeping `xa-tr-rw-top` free of non-tail direct self-recursion.
def xa_tr_rw_top1(forms, ctx, st):
    return xa_tr_rw_top(forms, ctx, st, None)

# Start index of the last `__xat_` marker of a generated name: the split point between `<fn>` and its suffix.
def xa_tr_last_xat(s, i, best):
    j = string_find(s, "__xat_", i)
    if (j < 0):
        return best
    else:
        return xa_tr_last_xat(s, (j + 1), j)

# Lowercase names of the module-qualified definitions the trait passes generated (the specializations and check
# copy of a module's constrained generic): exactly the `__xat_` names containing `/`, since user code can bind
# no `__xat_` name and an impl helper name never contains `/`.
def xa_tr_gen_qual_names(forms, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        nm = (
            xa_tr_def_name(f)
            if (pairp(f) and
                symbolp(head(f)) and
                pairp(tail(f)) and
                al_truthy(xa_str_in(string_downcase(str(head(f))), "defun", "defun-local", "def", "def-")))
            else None
        )
        return xa_tr_gen_qual_names(tail(forms), (
            cons(nm, acc)
            if (al_truthy(nm) and al_truthy(xa_tr_reserved_name_p(nm)) and (string_find(nm, "/", 0) >= 0))
            else acc
        ))

# Grants one module authorization slot per generated module-qualified name.
def xa_tr_auth_counts(names, ac):
    if (names is None):
        return ac
    else:
        return xa_tr_auth_counts(tail(names), xa_mod_ac_inc(("fn:" + head(names)), ac))

# Gives each generated module-qualified name the privacy of its template: a specialization or check copy of a
# module-private generic stays private to that module.
def xa_tr_auth_priv(names, pm):
    if (names is None):
        return pm
    else:
        nm = head(names)
        tm = xa_avl_get(al_sub(nm, 0, xa_tr_last_xat(nm, 0, 0)), pm)
        return xa_tr_auth_priv(tail(names), (pm if (tm is None) else xa_avl_put(nm, tail(tm), pm)))

# Carries the owning module of every impl helper Pass A lowered into the module privacy map, under the
# `__xat_own:<helper>` keys the enforcement pass reads. A key of that shape names no symbol a program can
# reference, so it extends the map without changing what it says about any name.
def xa_tr_own_privs(owners, pm):
    if (owners is None):
        return pm
    else:
        return xa_tr_own_privs(tail(owners), xa_avl_put(("__xat_own:" + head(head(owners))), tail(head(owners)), pm))

# Rewrites the first module privacy record with the generated names authorized and every module impl helper's
# owning module recorded.
def xa_tr_auth_mod_loop(forms, names, owners, done, acc):
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        if ((done is None) and
            pairp(f) and
            al_equal(head(f), sym("__xa_mod_priv_meta")) and
            pairp(tail(f))):
            return xa_tr_auth_mod_loop(tail(forms), names, owners, True, cons(
                [
                    sym("__xa_mod_priv_meta"),
                    xa_tr_auth_priv(names, xa_tr_own_privs(owners, nth(1, f))),
                    xa_tr_auth_counts(names, xa_nth_safe(2, f))
                ],
                acc
            ))
        else:
            return xa_tr_auth_mod_loop(tail(forms), names, owners, done, cons(f, acc))

# Module flattening authorizes every `mod/name` definition it emits, and the enforcement pass rejects any other
# one as forged. A constrained generic declared inside a `(module ...)` is specialized under its qualified
# name, so the generated names are authorized here, keeping each owned by its module for privacy; the impl
# helpers of a module's `(impl ...)` keep that module's privacy through their recorded owner, and `extra`
# carries the same record for the helpers a module's parameterized impl was monomorphized into.
def xa_tr_auth_mod(forms, ctx, extra):
    names = xa_tr_gen_qual_names(forms, None)
    owners = xa_append_fast(xa_tr_own_ks(xa_avl_keys_stk([ctx], None), ctx, None), extra)
    if ((names is None) and (owners is None)):
        return forms
    else:
        return xa_tr_auth_mod_loop(forms, names, owners, None, None)

# The owning module of every specialization Pass B built from a module's parameterized impl, read back from
# the `so:` keys of the worklist state. Such a helper is named only when its instance is queued, so its owner
# is carried through the worklist rather than through the trait table.
def xa_tr_spec_owner_ks(ks, seen, acc):
    if (ks is None):
        return reverse(acc)
    else:
        k = head(ks)
        return xa_tr_spec_owner_ks(tail(ks), seen, (
            cons(cons(al_sub(k, 3, al_len(k)), tail(xa_avl_get(k, seen))), acc)
            if ((al_len(k) > 3) and al_equal(al_sub(k, 0, 3), "so:"))
            else acc
        ))

# Prepends `(nm . own)` to the impl-owner list, plus `((xa-tr-chk-name nm) . own)` for parameterized-impl
# templates (`__xat_bimpl_*`) so their Pass B abstract check copies keep the impl or trait module's privacy.
def xa_tr_own_ks_cons(nm, own, acc):
    acc1 = cons(cons(nm, own), acc)
    if al_truthy(xa_tr_bimpl_name_p(nm)):
        return cons(cons(xa_tr_chk_name(nm), own), acc1)
    else:
        return acc1

# The impl helpers a module's impl lowered to, each paired with the module that wrote it, read back from the
# `io:` keys of the trait table.
def xa_tr_own_ks(ks, ctx, acc):
    if (ks is None):
        return reverse(acc)
    else:
        k = head(ks)
        return xa_tr_own_ks(tail(ks), ctx, (
            xa_tr_own_ks_cons(al_sub(k, 3, al_len(k)), tail(xa_avl_get(k, ctx)), acc)
            if ((al_len(k) > 3) and al_equal(al_sub(k, 0, 3), "io:"))
            else acc
        ))

# Pass B entry point: rejects trait methods that would capture an existing name, then direct dispatch, one
# abstract check copy per template, and every reachable monomorphized instance, appended in order.
def xa_tr_pass_b(forms, ctx0):
    return xa_tr_pass_b_x(forms, None, ctx0)

# Pass B over `forms` with Wave-T14 templates imported from sibling units (`extra`): their signatures join the
# table, so calls in `forms` instantiate them, but they are neither rewritten nor given a check copy here (the
# defining unit checked them), and only the instances reached from this unit's code are emitted.
def xa_tr_pass_b_x(forms00, extra, ctx0):
    forms = xa_trxu_strip_tdefs(forms00)
    ctx = xa_tr_collect_sigs((forms if (extra is None) else xa_append_fast(forms, extra)), xa_tr_collect_dmetas(forms, ctx0))
    _col = xa_tr_chk_collisions(xa_avl_keys_stk([ctx], None), ctx)
    _atc = xa_trat_chk_def_collisions(xa_avl_keys_stk([ctx], None), ctx)
    r = xa_tr_rw_top(forms, ctx, [None, None, 0], None)
    d = xa_tr_drain(nth(1, r), ctx, None)
    seen = nth(0, tail(d))
    out = xa_append_fast(nth(0, r), xa_append_fast(head(d), xa_trdyn_thunk_forms(seen)))
    return xa_tr_auth_mod((out if (extra is None) else xa_append_fast(out, xa_tgx_chk_stubs(out, extra, ctx))), ctx, xa_tr_spec_owner_ks(xa_avl_keys_stk([seen], None), seen, None))

# Seeds the macro table with a sibling module's `__xa_struct_meta` declaration for separate `.xao` compilation.
def xa_mac_seed_struct_meta(f, stbl):
    nstr = nth(1, f)
    nf = nth(2, f)
    ftypes = (nth(3, f) if pairp(tail(tail(tail(f)))) else None)
    ntparams = (nth(4, f) if (pairp(tail(tail(tail(tail(f))))) and numberp(nth(4, f))) else 0)
    tparams = (nth(6, f) if pairp(tail(tail(tail(tail(tail(tail(f))))))) else None)
    isf64raw = (xa_typ_all_f64_fields_p(ftypes) if al_equal(ntparams, 0) else None)
    isi64raw = (
        None
        if al_truthy(isf64raw)
        else (xa_typ_all_i64_fields_p(ftypes) if al_equal(ntparams, 0) else None)
    )
    rk = (sym("f64") if al_truthy(isf64raw) else (sym("i64") if al_truthy(isi64raw) else None))
    st1 = xa_avl_put(("__typ_decl:" + nstr), [None, ntparams, tparams], stbl)
    st2 = (st1 if (rk is None) else xa_avl_put(("__struct_raw:" + nstr), rk, st1))
    return xa_avl_put(nstr, cons(string_to_symbol(("__struct_" + nstr)), nf), st2)

# Seeds the macro table with a sibling module's `__xa_data_meta` ADT tags and variants for separate `.xao` compilation,
# failing closed when a different type already owns the same tag base (two units must never share a discriminant range).
def xa_mac_seed_data_meta(f, stbl):
    tname = nth(1, f)
    base = nth(2, f)
    owner = xa_avl_get(("__data_base:" + str(base)), stbl)
    _bchk = (
        True
        if ((owner is None) or al_equal(tail(owner), tname))
        else raise_err(("Data error: ADT tag base " + (str(base) + (" is shared by " + (tail(owner) + (" and " + tname))))))
    )
    vmeta = nth(3, f)
    ntparams = (nth(4, f) if (pairp(tail(tail(tail(tail(f))))) and numberp(nth(4, f))) else 0)
    tparams = (nth(5, f) if pairp(tail(tail(tail(tail(tail(f)))))) else None)
    rawvars = (nth(6, f) if pairp(tail(tail(tail(tail(tail(tail(f))))))) else None)
    __th_1 = stbl
    __th_2 = xa_avl_put(("__data_base:" + str(base)), tname, __th_1)
    __th_3 = xa_avl_put(("__data_type:" + tname), [tname, base, vmeta, ntparams, tparams, rawvars], __th_2)
    __th_4 = xa_avl_put(("__typ_decl:" + tname), [True, ntparams, tparams], __th_3)
    return xa_mac_data_put_vars(vmeta, tname, base, vmeta, __th_4)

# Extracts the generic type-parameter list from either `__xa_struct_meta` or `__xa_data_meta`.
def xa_mac_meta_tparams(f):
    if al_equal(head(f), sym("__xa_struct_meta")):
        if pairp(tail(tail(tail(tail(tail(tail(f))))))):
            return nth(6, f)
        else:
            return None
    elif pairp(tail(tail(tail(tail(tail(f)))))):
        return nth(5, f)
    else:
        return None

# Checks whether a qualified name `mod/base` belongs to a sibling module in `seed-mods` that does NOT export `base`.
def xa_mac_seed_is_priv_p(nm, seed_mods):
    if (seed_mods is None):
        return None
    else:
        sl = xa_mod_last_slash(nm, 0, -1)
        if (sl <= 0):
            return None
        else:
            mhit = xa_avl_get(al_sub(nm, 0, sl), seed_mods)
            if (mhit is None):
                return None
            else:
                return al_bool((xa_sb_has_p(al_sub(nm, (sl + 1), al_len(nm)), nth(0, tail(mhit))) is None))

# Filters a sibling `__xa_data_meta` variant list to exclude module-private variants before registering `__data_var:` pattern heads.
def xa_mac_seed_pub_vmeta(vmeta, seed_mods, acc):
    if (vmeta is None):
        return reverse(acc)
    else:
        ent = head(vmeta)
        vname = string_downcase(head(ent))
        return xa_mac_seed_pub_vmeta(tail(vmeta), seed_mods, (acc if al_truthy(xa_mac_seed_is_priv_p(vname, seed_mods)) else cons(ent, acc)))

# Registers a sibling `__xa_data_meta` into `stbl` while omitting module-private variants from pattern matching,
# failing closed when a different type already owns the same tag base.
def xa_mac_seed_data_meta_vis(f, seed_mods, stbl):
    tname = string_downcase(nth(1, f))
    base = nth(2, f)
    owner = xa_avl_get(("__data_base:" + str(base)), stbl)
    _bchk = (
        True
        if ((owner is None) or al_equal(tail(owner), tname))
        else raise_err(("Data error: ADT tag base " + (str(base) + (" is shared by " + (tail(owner) + (" and " + tname))))))
    )
    vmeta = nth(3, f)
    ntparams = (nth(4, f) if (pairp(tail(tail(tail(tail(f))))) and numberp(nth(4, f))) else 0)
    tparams = (nth(5, f) if pairp(tail(tail(tail(tail(tail(f)))))) else None)
    rawvars = (nth(6, f) if pairp(tail(tail(tail(tail(tail(tail(f))))))) else None)
    pub_vmeta = (vmeta if (seed_mods is None) else xa_mac_seed_pub_vmeta(vmeta, seed_mods, None))
    s0 = xa_avl_put(
        ("__data_base:" + str(base)),
        tname,
        xa_avl_put(
            ("__data_type:" + tname),
            [tname, base, vmeta, ntparams, tparams, rawvars],
            xa_avl_put(("__typ_decl:" + tname), [True, ntparams, tparams], stbl)
        )
    )
    return xa_mac_data_put_vars(pub_vmeta, tname, base, vmeta, s0)

# Tail-recursive worker for `xa-mac-seed-metas` respecting sibling module export privacy from `seed-mods`.
def xa_mac_seed_metas_loop(ms, seed_mods, stbl, alltp):
    if (ms is None):
        return xa_avl_put("__all_tparams", alltp, stbl)
    else:
        f = head(ms)
        if (pairp(f) and al_equal(head(f), sym("__xa_struct_meta"))):
            nm = string_downcase(nth(1, f))
            s1 = (
                xa_avl_put(
                    ("__typ_decl:" + nm),
                    [
                        True,
                        (nth(4, f) if (pairp(tail(tail(tail(tail(f))))) and numberp(nth(4, f))) else 0),
                        xa_mac_meta_tparams(f)
                    ],
                    stbl
                )
                if al_truthy(xa_mac_seed_is_priv_p(nm, seed_mods))
                else xa_mac_seed_struct_meta(f, stbl)
            )
            return xa_mac_seed_metas_loop(tail(ms), seed_mods, s1, xa_str_list_to_avl(xa_mac_meta_tparams(f), alltp))
        elif (pairp(f) and al_equal(head(f), sym("__xa_data_meta"))):
            return xa_mac_seed_metas_loop(tail(ms), seed_mods, xa_mac_seed_data_meta_vis(f, seed_mods, stbl), xa_str_list_to_avl(xa_mac_meta_tparams(f), alltp))
        elif (pairp(f) and al_equal(head(f), sym("__xa_data_base"))):
            return xa_mac_seed_metas_loop(tail(ms), seed_mods, xa_avl_put(("__data_base_pin:" + string_downcase(nth(1, f))), nth(2, f), stbl), alltp)
        elif al_truthy(xa_nt_meta_form_p(f)):
            return xa_mac_seed_metas_loop(tail(ms), seed_mods, xa_avl_put(("__typ_decl:" + nth(1, f)), [None, nth(2, f), nth(3, f)], stbl), xa_str_list_to_avl(xa_nt_plain_tps(nth(3, f), None), alltp))
        else:
            return xa_mac_seed_metas_loop(tail(ms), seed_mods, stbl, alltp)

# Populates an initial macro table and `__all_tparams` set from cross-module interface metadata forms. A linker
# `(__xa_data_base "name" base)` pin records the whole-program tag base the unit's own `data name` must take.
def xa_mac_seed_metas(ms, stbl, alltp):
    return xa_nt_collect_bases(ms, xa_mac_seed_metas_loop(ms, xa_mod_ifm_mods(ms, None), stbl, alltp))

# Runs macro expansion seeded with sibling-module `__xa_struct_meta`/`__xa_data_meta`/`__xa_type_meta` interfaces for
# incremental `.xao` builds.
def xa_expand_macros_seeded(forms0, ifm):
    return head(xa_expand_macros_seeded_x(forms0, ifm, None, None, None, None))

# Seeded expansion returning `(forms . linked)`. With `plan-p` it also plans the unit's Wave-T14 templates
# (`xa-tgx-plan`) and returns the private functions they call, which the unit must compile as linkable symbols;
# the sibling templates `tgen` (`__xa_tgen_meta` records, never part of `ifm`) join Pass B (`xa-tgx-inject`), and the
# `xif-sig` items of `sigs` give Pass B the result types of sibling functions (`xa-trxu-seed-sigs`).
def xa_expand_macros_seeded_x(forms0, ifm, tgen, privmap, plan_p, sigs):
    if ((ifm is None) and (tgen is None)):
        return xa_tgx_expand_plain(forms0, privmap, plan_p)
    elif ((xa_mac_top_needs_p(forms0) is None) and
        (xa_ta_has_alias_p(forms0, ifm) is None) and
        (xa_tr_needs_p(forms0) is None) and
        (xa_tr_ifm_needs_p(ifm) is None) and
        (tgen is None)):
        return cons(xa_nt_rw_forms(forms0, xa_mac_seed_metas(ifm, None, None)), None)
    else:
        pre = xa_expand_seeded_pre_b(forms0, ifm, al_bool((not (tgen is None))))
        res0 = head(pre)
        pa = tail(pre)
        lk = (tail(xa_tgx_plan(res0, privmap, tail(pa))) if (al_truthy(plan_p) and al_truthy(pa)) else None)
        imp = (None if (pa is None) else xa_tgx_inject(res0, ifm, tgen))
        return cons(
            xa_mod_enforce_privs_opts(
                (
                    res0
                    if (pa is None)
                    else xa_tr_pass_b_x(res0, imp, xa_trxu_seed_sigs(sigs, ifm, xa_trxu_seed_b(tgen, tail(pa))))
                ),
                None
            ),
            lk
        )

# Seeded expansion up to (not including) trait Pass B: `(res0 . pa)`, with `pa` the Pass A result or nil;
# `force` runs the trait passes even for a unit whose own forms and interface metas need none.
def xa_expand_seeded_pre_b(forms0, ifm, force_2):
    _pre = xa_mod_chk_privs_pre(forms0)
    need = (
        force_2
        if al_truthy(force_2)
        else al_or(xa_tr_needs_p(forms0), lambda: xa_tr_ifm_needs_p(ifm))
    )
    pa = (
        xa_tr_pass_a(forms0, xa_trat_refined_seed_into(forms0, xa_tr_seed_ctx(ifm, None)))
        if al_truthy(need)
        else None
    )
    forms = xa_trdyn_post_alias(
        xa_expand_type_aliases_if((head(pa) if al_truthy(need) else forms0), ifm),
        (tail(pa) if al_truthy(need) else None)
    )
    seed = xa_mac_seed_metas(ifm, None, None)
    alltp = (lambda h: (None if (h is None) else tail(h)))(xa_avl_get("__all_tparams", seed))
    st1 = xa_mac_collect_hdrs(forms, seed, alltp)
    stbl = xa_trat_mac_assoc_map(pa, xa_nt_collect_bodies(forms, xa_nt_collect_bases(forms, st1)))
    return cons(
        xa_mac_expand_top_loop(
            xa_nt_rw_forms(forms, stbl),
            stbl,
            cons(1, xa_mac_used_names(forms, None)),
            None
        ),
        pa
    )

# Reserved stdlib names: a program may define xa-std-* only when it carries the
# complete genuine stdlib itself (the compiler compiling its own sources).
# Predicate testing whether a symbol name starts with the reserved `xa-std-` embedded-stdlib prefix.
def xa_prep_std_name_p(s):
    low = string_downcase(s)
    return (al_bool((al_len(low) >= 7)) and al_equal(al_sub(low, 0, 7), "xa-std-"))

# Private embedded-stdlib entry points that library code (`lib/result.aln`) calls directly so a user override of the
# public name (`pvec-len`, `pvec-ref`, `try-parse-lisp`) cannot hijack it; any reference embeds the stdlib.
def xa_std_twin_name_p(nm):
    return (
        al_equal(nm, "xa-pvec-ok-p") or
        (
            al_equal(nm, "xa-pvec-len") or
            (al_equal(nm, "xa-pvec-ref") or al_equal(nm, "xa-std-parse-lisp-try"))
        )
    )

# Collects (as an AVL set) the lowercase names the embedded stdlib defines that are neither public API (users may
# override `pvec-len`, `get-or`, ...) nor `xa-std-*` (guarded by the complete-stdlib rule): every private `xa-pvec-*`.
def xa_prep_std_private_names(std, acc):
    if (std is None):
        return acc
    else:
        f = head(std)
        if (pairp(f) and
            symbolp(head(f)) and
            pairp(tail(f)) and
            symbolp(nth(1, f)) and
            al_truthy(xa_prep_def_head_p(string_downcase(str(head(f)))))):
            nm = string_downcase(str(nth(1, f)))
            return xa_prep_std_private_names(tail(std), (
                acc
                if (al_truthy(xa_pub_std_name_p(nm)) or al_truthy(xa_prep_std_name_p(nm)))
                else xa_avl_put(nm, True, acc)
            ))
        else:
            return xa_prep_std_private_names(tail(std), acc)

# Returns the first user top-level definition whose name is a private embedded-stdlib helper (which would replace
# it for every stdlib caller, e.g. `xa-pvec-empty-node` hijacking `pvec-empty`), or nil.
def xa_prep_first_private_def(forms, priv):
    if (forms is None):
        return None
    else:
        f0 = head(forms)
        f = (
            nth(2, f0)
            if (pairp(f0) and al_equal(head(f0), sym("__xa_mod_top")) and pairp(tail(tail(f0))))
            else f0
        )
        nm = (xa_def_hdr_name(nth(1, f)) if (pairp(f) and symbolp(head(f)) and pairp(tail(f))) else None)
        if ((not (nm is None)) and
            al_truthy(xa_prep_def_head_p(string_downcase(str(head(f))))) and
            (not (xa_sb_has_p(string_downcase(str(nm)), priv) is None))):
            return str(nm)
        else:
            return xa_prep_first_private_def(tail(forms), priv)

# Recognizes top-level value/function definition heads (`defun`, `defun-local`, `def`, `def-`, `defvar`).
def xa_prep_def_head_p(hn):
    return (
        al_equal(hn, "defun") or
        (
            al_equal(hn, "defun-local") or
            (al_equal(hn, "def") or (al_equal(hn, "def-") or al_equal(hn, "defvar")))
        )
    )

# Collects all `xa-std-*` definitions written by user code into an AVL set for complete-stdlib verification.
def xa_prep_user_std_defs(forms, acc):
    if (forms is None):
        return acc
    else:
        f0 = head(forms)
        f = (
            nth(2, f0)
            if (pairp(f0) and al_equal(head(f0), sym("__xa_mod_top")) and pairp(tail(tail(f0))))
            else f0
        )
        if (pairp(f) and symbolp(head(f))):
            if (al_truthy(xa_prep_def_head_p(string_downcase(str(head(f))))) and
                pairp(tail(f)) and
                (not (xa_def_hdr_name(nth(1, f)) is None)) and
                al_truthy(xa_prep_std_name_p(str(xa_def_hdr_name(nth(1, f)))))):
                return xa_prep_user_std_defs(tail(forms), xa_avl_put(string_downcase(str(xa_def_hdr_name(nth(1, f)))), True, acc))
            else:
                return xa_prep_user_std_defs(tail(forms), acc)
        else:
            return xa_prep_user_std_defs(tail(forms), acc)

# Returns the first embedded-stdlib `xa-std-*` function missing from user code, or nil if the full stdlib is present.
def xa_prep_std_missing(std, defs):
    if (std is None):
        return None
    else:
        f = head(std)
        if (pairp(f) and symbolp(nth(1, f)) and al_truthy(xa_prep_std_name_p(str(nth(1, f))))):
            if (xa_sb_has_p(string_downcase(str(nth(1, f))), defs) is None):
                return str(nth(1, f))
            else:
                return xa_prep_std_missing(tail(std), defs)
        else:
            return xa_prep_std_missing(tail(std), defs)

# Finds the first user-defined `xa-std-*` symbol name to report in reserved-name diagnostics.
def xa_prep_first_std_def(forms):
    if (forms is None):
        return "xa-std-"
    else:
        f0 = head(forms)
        f = (
            nth(2, f0)
            if (pairp(f0) and al_equal(head(f0), sym("__xa_mod_top")) and pairp(tail(tail(f0))))
            else f0
        )
        nm = (xa_def_hdr_name(nth(1, f)) if (pairp(f) and symbolp(head(f)) and pairp(tail(f))) else None)
        if ((not (nm is None)) and
            al_truthy(xa_prep_def_head_p(string_downcase(str(head(f))))) and
            al_truthy(xa_prep_std_name_p(str(nm)))):
            return str(nm)
        else:
            return xa_prep_first_std_def(tail(forms))

# User programs may redefine builtin names (reverse, get, str, ...), including via generic headers
# `(def (name tv...) ...)`. The embedded stdlib is compiled in the same namespace, so its calls to such
# builtins are respelled __xa_b_<name> (always the real builtin) before it is parsed.
# Collects builtin names redefined by user code so embedded-stdlib calls to them can be respelled `__xa_b_<name>`.
def xa_prep_shadow_names(forms, acc):
    if (forms is None):
        return acc
    else:
        f0 = head(forms)
        f = (
            nth(2, f0)
            if (pairp(f0) and al_equal(head(f0), sym("__xa_mod_top")) and pairp(tail(tail(f0))))
            else f0
        )
        nm = (xa_def_hdr_name(nth(1, f)) if (pairp(f) and symbolp(head(f)) and pairp(tail(f))) else None)
        if ((not (nm is None)) and
            al_truthy(xa_prep_def_head_p(string_downcase(str(head(f))))) and
            (al_bool((xa_builtin_info(string_downcase(str(nm))) is None)) is None)):
            return xa_prep_shadow_names(tail(forms), cons(string_downcase(str(nm)), acc))
        else:
            return xa_prep_shadow_names(tail(forms), acc)

# Tests whether the byte following a candidate builtin name in stdlib source text is a Lisp token delimiter.
def xa_prep_delim_p(txt, e):
    if (e >= al_len(txt)):
        return True
    else:
        c = al_at(txt, e)
        return (al_equal(c, 32) or (al_equal(c, 10) or (al_equal(c, 41) or al_equal(c, 9))))

# Rewrites all call-position occurrences of `(<builtin>` in embedded-stdlib source text to `(__xa_b_<builtin>`.
def xa_prep_rename_loop(txt, pat, pos, acc):
    p = string_find(txt, pat, pos)
    if (p < 0):
        return xa_join_rev(cons(al_sub(txt, pos, al_len(txt)), acc))
    else:
        e = (p + al_len(pat))
        if al_truthy(xa_prep_delim_p(txt, e)):
            return xa_prep_rename_loop(txt, pat, e, cons(("(__xa_b_" + al_sub(pat, 1, al_len(pat))), cons(al_sub(txt, pos, p), acc)))
        else:
            return xa_prep_rename_loop(txt, pat, e, cons(al_sub(txt, pos, e), acc))

# Applies `__xa_b_` call-site renaming across embedded-stdlib source text for every user-shadowed builtin.
def xa_prep_rename_all(txt, names):
    if (names is None):
        return txt
    else:
        return xa_prep_rename_all(xa_prep_rename_loop(txt, ("(" + head(names)), 0, None), tail(names))

# Embedded-stdlib call sites (and value refs like (apply vec ...)) that a user definition would otherwise
# hijack are spelled __xa_b_<builtin>; they always resolve to the real builtin, never a user def.
def xa_bi_alias_p(hname):
    return (
        al_bool((al_len(hname) > 7)) and
        (
            al_bool(al_num_eq(al_at(hname, 0), 95)) and
            (al_bool(al_num_eq(al_at(hname, 1), 95)) and al_equal(al_sub(hname, 0, 7), "__xa_b_"))
        )
    )

# Strips the internal `__xa_b_` builtin-alias prefix when present to recover the canonical builtin name.
def xa_bi_name(hname):
    if al_truthy(xa_bi_alias_p(hname)):
        return al_sub(hname, 7, al_len(hname))
    else:
        return hname

# True when `nm` is bound by a top-level `(extern-c ...)` of this module (` ?extern_c:<name>` in the struct table
# `st`). Lowering resolves such a name before any builtin of the same name (xa-air-l-plan-call-opts), as a call and
# as a value, so every effect, capability and purity check must read it as a foreign function (`!ffi`), never as the
# builtin it shadows. A `__xa_b_` alias is never an `extern-c` name, so it keeps the builtin, exactly as in lowering.
def xa_extern_c_p(nm, st):
    return (
        (
            xa_sb_has_p((" ?extern_c:" + nm), st)
            if al_truthy(xa_sb_has_p(" ?has_extern_c", st))
            else None
        )
        if (not (st is None))
        else None
    )

# Literal substring replacement loop used to rewrite `(apply vec ` to `(apply __xa_b_vec ` in embedded stdlib text.
def xa_prep_rename_sub_loop(txt, pat, rep, pos, acc):
    p = string_find(txt, pat, pos)
    if (p < 0):
        return xa_join_rev(cons(al_sub(txt, pos, al_len(txt)), acc))
    else:
        e = (p + al_len(pat))
        return xa_prep_rename_sub_loop(txt, pat, rep, e, cons(rep, cons(al_sub(txt, pos, p), acc)))

# Returns parsed embedded-stdlib forms, reparsing with `__xa_b_` aliases only when user code shadows a builtin.
def xa_prep_std_forms(expanded):
    return xa_prep_std_forms_sn(xa_prep_shadow_names(expanded, None))

# Embedded-stdlib forms (xa-prep-std-forms) for the builtin names `names` user code shadows (xa-prep-shadow-names).
def xa_prep_std_forms_sn(names):
    std0 = (
        xa_std_embedded_forms()
        if (names is None)
        else (
            lambda txt0:
                (
                    lambda txt1:
                        xa_std_parse_lisp(xa_prep_rename_all(txt1, names))
                )((
                        xa_prep_rename_sub_loop(txt0, "(apply vec ", "(apply __xa_b_vec ", 0, None)
                        if al_truthy(xa_str_in_list_p("vec", names))
                        else txt0
                    ))
        )(xa_std_embedded_text())
    )
    return cons([sym("__xa_std_begin")], xa_append_fast(std0, [[sym("__xa_std_end")]]))

# Cheap pre-filter for `xa-prep-check-reserved-std`: does any expanded top-level def name start with `xa-`?
def xa_prep_has_xa_def_p(forms):
    if (forms is None):
        return None
    else:
        f0 = head(forms)
        f = (
            nth(2, f0)
            if (pairp(f0) and al_equal(head(f0), sym("__xa_mod_top")) and pairp(tail(tail(f0))))
            else f0
        )
        nm = (
            xa_def_hdr_name(nth(1, f))
            if (pairp(f) and
                symbolp(head(f)) and
                pairp(tail(f)) and
                al_truthy(xa_prep_def_head_p(string_downcase(str(head(f))))))
            else None
        )
        ns = ("" if (nm is None) else string_downcase(str(nm)))
        if ((al_len(ns) >= 3) and al_equal(al_sub(ns, 0, 3), "xa-") and (not al_equal(ns, "xa-cli-main"))):
            return True
        else:
            return xa_prep_has_xa_def_p(tail(forms))

# Enforces the same private-stdlib and partial-`xa-std-*` reservation as `xa-prep-embed-std` even when
# `embed` is nil (e.g. `air-m4b` / JIT fast paths that skip stdlib prepending).
def xa_prep_check_reserved_std(expanded):
    if (xa_prep_has_xa_def_p(expanded) is None):
        return expanded
    else:
        defs = xa_prep_user_std_defs(expanded, None)
        std = xa_std_embedded_forms()
        if (defs is None):
            pdef = xa_prep_first_private_def(expanded, xa_prep_std_private_names(std, None))
            if (pdef is None):
                return expanded
            else:
                raise RuntimeError(("Reserved internal name: " + (pdef + " (private embedded stdlib helpers such as xa-pvec-* cannot be redefined)")))
        else:
            miss = xa_prep_std_missing(std, defs)
            if (miss is None):
                return expanded
            else:
                raise RuntimeError(("Reserved internal name: " + (xa_prep_first_std_def(expanded) + (" (xa-std-* names belong to the embedded stdlib; a program may only define them when it defines the complete stdlib, missing " + (miss + ")")))))

# Prepends the embedded stdlib to expanded user forms (rejecting user redefinitions of its private helpers), or
# validates a complete self-hosted stdlib when user defines `xa-std-*`.
def xa_prep_embed_std(expanded):
    defs = xa_prep_user_std_defs(expanded, None)
    std = xa_prep_std_forms(expanded)
    if (defs is None):
        pdef = xa_prep_first_private_def(expanded, xa_prep_std_private_names(std, None))
        if (pdef is None):
            return xa_append_fast(std, expanded)
        else:
            raise RuntimeError(("Reserved internal name: " + (pdef + " (private embedded stdlib helpers such as xa-pvec-* cannot be redefined)")))
    else:
        miss = xa_prep_std_missing(std, defs)
        if (miss is None):
            return expanded
        else:
            raise RuntimeError(("Reserved internal name: " + (xa_prep_first_std_def(expanded) + (" (xa-std-* names belong to the embedded stdlib; a program may only define them when it defines the complete stdlib, missing " + (miss + ")")))))

# Code handed to the compiler as DATA (xa-jit-sandbox / --eval-fast / daemon compile / --jit-aln forms parsed with the
# stdlib parse-lisp) carries `#(...)` literals as real vector objects, whereas the file reader produces
# (__xa_vec_lit ...) forms. Normalise them so a vector literal means the same thing on every path (quoted or not).
# The same pass gives f64 literals (the readers return boxed f64 atoms for 1.5, -0.0, 1e5, ...) their meaning:
# an f64 atom in code position becomes (quote <f64>) -- a boxed constant built once at init and typed "f64" -- an
# f64 atom inside quoted data stays as is, and an f64 case key is a compile error (case keys compare with eq/equal
# semantics that do not exist for floats; use if with f64= instead).
# Visit kinds: 1 = code, 4 = quoted data, 5 = case clause, 6 = case key; frame kinds 2 / 3 rebuild a list / vec literal.
def xa_nvl_has_vec_list(xs, rem):
    if pairp(xs):
        hd = head(xs)
        tl = tail(xs)
        if (vecp(hd) or f64p(hd)):
            return True
        elif pairp(hd):
            return xa_nvl_has_vec_list(tl, cons(hd, rem))
        else:
            return xa_nvl_has_vec_list(tl, rem)
    elif (vecp(xs) or f64p(xs)):
        return True
    else:
        return xa_nvl_has_vec(rem)

# Fast-path scan detecting whether an AST contains any raw vector or f64 literal atoms needing normalization.
def xa_nvl_has_vec(stk):
    if (stk is None):
        return None
    elif (not pairp(stk)):
        return (vecp(stk) or f64p(stk))
    else:
        x = head(stk)
        rem = tail(stk)
        if pairp(x):
            return xa_nvl_has_vec_list(x, rem)
        elif (vecp(x) or f64p(x)):
            return True
        else:
            return xa_nvl_has_vec(rem)

# Pushes raw vector literal elements onto the normalization worklist in index order.
def xa_nvl_push_vec_elems(v, i, mode, acc):
    if (i < 0):
        return acc
    else:
        return xa_nvl_push_vec_elems(v, (i - 1), mode, cons(cons(mode, al_vec_ref(v, i)), acc))

# Collects proper list spine elements in reverse order for `xa-nvl-pk3` worklist pushing.
def xa_nvl_rev_kids(x, acc):
    if pairp(x):
        return xa_nvl_rev_kids(tail(x), cons(head(x), acc))
    else:
        return acc

# push the kids of list x (first kid ends on top); kid 0 gets visit kind ma, kid 1 mb, the rest mc
def xa_nvl_pk3(rev, i, ma, mb, mc, stk):
    if (rev is None):
        return stk
    else:
        m = (ma if al_equal(i, 0) else (mb if al_equal(i, 1) else mc))
        return xa_nvl_pk3(tail(rev), (i - 1), ma, mb, mc, cons(cons(m, head(rev)), stk))

# Counts the proper prefix length of a possibly dotted list during literal normalization.
def xa_nvl_list_len(x, n):
    if pairp(x):
        return xa_nvl_list_len(tail(x), (n + 1))
    else:
        return n

# Returns the terminal cdr (nil or dotted atom) of a list during literal normalization.
def xa_nvl_list_tail(x):
    if pairp(x):
        return xa_nvl_list_tail(tail(x))
    else:
        return x

# Pops `n` normalized values off the value stack and conses them onto `acc` to rebuild a list or vector literal.
def xa_nvl_pop_n(n, vals, acc):
    if al_equal(n, 0):
        return cons(acc, vals)
    else:
        return xa_nvl_pop_n((n - 1), tail(vals), cons(head(vals), acc))

# True when rebuilt spine `a` has every element and its terminal tail `eq` to `b` (for O(n) copy-on-write).
def xa_nvl_same_p(a, b):
    if al_eq(a, b):
        return True
    elif (pairp(a) and pairp(b) and al_eq(head(a), head(b))):
        return xa_nvl_same_p(tail(a), tail(b))
    else:
        return None

# Normalizes an f64 atom: stays bare inside quotes and quasiquote templates, errors as a `case` key,
# and wraps in `(quote <f64>)` in code.
def xa_nvl_f64_atom(kind, x):
    if (al_equal(kind, 4) or (kind >= 10)):
        return x
    elif al_equal(kind, 6):
        raise RuntimeError("Float literal not allowed as a case key (case keys are symbols, integers and strings; compare floats with f64= in an if)")
    else:
        return [sym("quote"), x]

# Chooses element visit mode for a raw vector literal (`6` inside `case` keys, same depth inside quasiquote, `4` otherwise).
def xa_nvl_vec_mode(kind):
    if al_equal(kind, 6):
        return kind
    elif (kind >= 10):
        return kind
    else:
        return 4

# visit modes of (kid0 kid1 kid2+) for a list visited with `kind` whose head symbol is hn
def xa_nvl_modes(kind, hn):
    if al_equal(kind, 4):
        return [4, 4, 4]
    elif al_equal(kind, 6):
        return [6, 6, 6]
    elif al_equal(kind, 5):
        return [6, 1, 1]
    elif al_equal(hn, "quote"):
        return [1, 4, 4]
    elif al_equal(hn, "quasiquote"):
        return [1, 10, 10]
    elif al_equal(hn, "case"):
        return [1, 1, 5]
    elif al_equal(hn, "__xa_vec_lit"):
        return [4, 4, 4]
    else:
        return [1, 1, 1]

# Schedules child normalization for a cons pair inside a quasiquote template (kind >= 10), keeping
# `__xa_vec_lit` elements at `kind`, stepping depth on 1-arg `unquote`/`unquote-splicing`/`quasiquote`,
# and walking ordinary pairs cons-by-cons so dotted tails and tail unquotes normalize accurately.
def xa_nvl_visit_qq_pair(kind, x, stk, vals):
    hd = head(x)
    tl = tail(x)
    hn = (string_downcase(str(hd)) if symbolp(hd) else "")
    if al_equal(hn, "__xa_vec_lit"):
        n = xa_nvl_list_len(x, 0)
        dtl = xa_nvl_list_tail(x)
        stk1 = (
            cons(cons(kind, dtl), cons(cons(7, cons(n, x)), stk))
            if (not (dtl is None))
            else cons(cons(2, [n, None, x]), stk)
        )
        return xa_nvl_loop(xa_nvl_pk3(xa_nvl_rev_kids(x, None), (n - 1), kind, kind, kind, stk1), vals)
    elif ((al_equal(hn, "unquote") or al_equal(hn, "unquote-splicing")) and
        pairp(tl) and
        (tail(tl) is None)):
        nk = (1 if al_equal(kind, 10) else (kind - 1))
        return xa_nvl_loop(cons(cons(1, hd), cons(cons(nk, head(tl)), cons(cons(2, [2, None, x]), stk))), vals)
    elif (al_equal(hn, "quasiquote") and pairp(tl) and (tail(tl) is None)):
        return xa_nvl_loop(cons(cons(1, hd), cons(cons((kind + 1), head(tl)), cons(cons(2, [2, None, x]), stk))), vals)
    else:
        return xa_nvl_loop(cons(cons(kind, hd), cons(cons(kind, tl), cons(cons(8, x), stk))), vals)

# Schedules child normalization for a cons list according to `xa-nvl-modes` and handles improper dotted tails.
def xa_nvl_visit_pair(kind, x, stk, vals):
    if (kind >= 10):
        return xa_nvl_visit_qq_pair(kind, x, stk, vals)
    else:
        n = xa_nvl_list_len(x, 0)
        tl = xa_nvl_list_tail(x)
        hn = (string_downcase(str(head(x))) if symbolp(head(x)) else "")
        md = xa_nvl_modes(kind, hn)
        stk1 = (
            cons(cons(nth(2, md), tl), cons(cons(7, cons(n, x)), stk))
            if ((not (tl is None)) and (al_equal(kind, 4) or (al_equal(kind, 6) and f64p(tl))))
            else cons(cons(2, [n, tl, x]), stk)
        )
        return xa_nvl_loop(xa_nvl_pk3(xa_nvl_rev_kids(x, None), (n - 1), head(md), nth(1, md), nth(2, md), stk1), vals)

# Dispatches literal normalization on pairs, raw vectors (to `__xa_vec_lit`), f64 atoms, and pass-through atoms.
def xa_nvl_visit(kind, x, stk, vals):
    if pairp(x):
        return xa_nvl_visit_pair(kind, x, stk, vals)
    elif vecp(x):
        n = al_len(x)
        return xa_nvl_loop(xa_nvl_push_vec_elems(x, (n - 1), xa_nvl_vec_mode(kind), cons(cons(3, n), stk)), vals)
    elif f64p(x):
        return xa_nvl_loop(stk, cons(xa_nvl_f64_atom(kind, x), vals))
    else:
        return xa_nvl_loop(stk, cons(x, vals))

# Explicit-stack driver normalizing raw `#(...)` vectors and f64 literals identically across file and
# data-reader paths, reusing unchanged pairs by identity (`eq`) so shared datums never split.
def xa_nvl_loop(stk, vals):
    if (stk is None):
        return head(vals)
    else:
        fr = head(stk)
        kind = head(fr)
        x = tail(fr)
        if al_equal(kind, 2):
            pr = xa_nvl_pop_n(head(x), vals, nth(1, x))
            return xa_nvl_loop(tail(stk), cons((nth(2, x) if al_truthy(xa_nvl_same_p(head(pr), nth(2, x))) else head(pr)), tail(pr)))
        elif al_equal(kind, 3):
            pr = xa_nvl_pop_n(x, vals, None)
            return xa_nvl_loop(tail(stk), cons(cons(sym("__xa_vec_lit"), head(pr)), tail(pr)))
        elif al_equal(kind, 7):
            pr = xa_nvl_pop_n(head(x), tail(vals), head(vals))
            return xa_nvl_loop(tail(stk), cons((tail(x) if al_truthy(xa_nvl_same_p(head(pr), tail(x))) else head(pr)), tail(pr)))
        elif al_equal(kind, 8):
            a = head(tail(vals))
            d = head(vals)
            return xa_nvl_loop(tail(stk), cons((x if (al_eq(a, head(x)) and al_eq(d, tail(x))) else cons(a, d)), tail(tail(vals))))
        else:
            return xa_nvl_visit(kind, x, tail(stk), vals)

# Entry point normalizing raw vector and f64 literals per top-level form only when `xa-nvl-has-vec` detects them.
def xa_norm_vec_lits(forms):
    if al_truthy(xa_nvl_has_vec([forms])):
        return xa_nvl_forms(forms)
    else:
        return forms

# Public embedded-stdlib functions (the only stdlib names user code may call; everything else in the stdlib is
# xa-std-* internals). --jit-aln / xa-jit-call compile only embeds the stdlib when the program mentions one of them,
# so an in-process JIT call stays a sub-millisecond operation.
def xa_pub_std_name_p(nm):
    return (
        al_equal(nm, "pvec-empty") or
        (
            al_equal(nm, "pvecp") or
            (
                al_equal(nm, "pvec-len") or
                (
                    al_equal(nm, "pvec-ref") or
                    (
                        al_equal(nm, "pvec-set") or
                        (
                            al_equal(nm, "pvec-push") or
                            (
                                al_equal(nm, "map-get-or") or
                                (
                                    al_equal(nm, "get-or") or
                                    (
                                        al_equal(nm, "vec-get-or") or
                                        (
                                            al_equal(nm, "pvec-get-or") or
                                            (al_equal(nm, "list-head-or") or al_equal(nm, "try-parse-lisp"))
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

# Fast scan testing whether JIT user forms reference public stdlib (`pvec-*`), its private library entry points
# (`xa-std-twin-name-p`), or `unquote-splicing`, avoiding unneeded stdlib embedding. Raw `#(...)` vectors in
# data-built forms (`xa-jit-call` input, not yet normalized) are searched too, since a quasiquoted vector
# template evaluates its `,`/`,@` elements.
def xa_forms_use_std_p(stk):
    if (stk is None):
        return None
    else:
        x = head(stk)
        if pairp(x):
            return xa_forms_use_std_p(cons(head(x), cons(tail(x), tail(stk))))
        elif vecp(x):
            return xa_forms_use_std_p(cons(xa_qq_vec_to_list(x, (al_len(x) - 1), None), tail(stk)))
        elif (symbolp(x) and al_truthy(xa_pub_std_name_p(string_downcase(str(x))))):
            return True
        elif (symbolp(x) and al_truthy(xa_std_twin_name_p(string_downcase(str(x))))):
            return True
        elif (symbolp(x) and al_equal(string_downcase(str(x)), "unquote-splicing")):
            return True
        else:
            return xa_forms_use_std_p(tail(stk))

# Fused single-pass frontend scan flags: 1=has_vec/f64, 2=has_mod, 4=needs_mac, 8=has_uniq.
# Sets a feature bit in the fused frontend scan bitmask when `condp` holds.
def xa_fe_flag_set(flags, bit, condp):
    if (al_truthy(condp) and al_equal((flags & bit), 0)):
        return (flags | bit)
    else:
        return flags

# Checks `case` datum key lists for raw vector/f64 literals to set frontend bit 1.
def xa_fe_case_keys_has_vec(cls, flags):
    if (not al_equal((flags & 1), 0)):
        return flags
    elif (pairp(cls) is None):
        return flags
    else:
        cl = head(cls)
        if (pairp(cl) and al_truthy(xa_nvl_has_vec([head(cl)]))):
            return (flags | 1)
        else:
            return xa_fe_case_keys_has_vec(tail(cls), flags)

# Checks `match`/`recv-match` patterns for raw vector/f64 literals to set frontend bit 1.
def xa_fe_match_pats_has_vec(cls, flags):
    if (not al_equal((flags & 1), 0)):
        return flags
    elif (pairp(cls) is None):
        return flags
    else:
        cl = head(cls)
        if (pairp(cl) and al_truthy(xa_nvl_has_vec([head(cl)]))):
            return (flags | 1)
        else:
            return xa_fe_match_pats_has_vec(tail(cls), flags)

# Validates `let`/`let*` binding names and type annotations against forbidden internal ops while pushing
# binding RHS expressions onto the frontend scan stack.
def xa_chk_let_bnds_raw(bnds, acc):
    if (bnds is None):
        return acc
    elif (pairp(bnds) is None):
        return cons(bnds, acc)
    else:
        b = head(bnds)
        if pairp(b):
            v = head(b)
            _ok = ((
                raise_err(("Forbidden internal compiler op in user code: " + str(v)))
                if al_truthy(xa_chk_bad_bind_p(str(v), True))
                else True
            ) if symbolp(v) else ((
                lambda vn:
                    (
                        (
                            lambda _vok:
                                xa_chk_decl_loop(xa_chk_push_list(tail(v), None))
                        )((
                                raise_err(("Forbidden internal compiler op in user code: " + str(vn)))
                                if al_truthy(xa_chk_bad_bind_p(str(vn), True))
                                else True
                            ))
                        if symbolp(vn)
                        else xa_chk_decl_loop([v])
                    )
            )(head(v)) if pairp(v) else True))
            return xa_chk_let_bnds_raw(tail(bnds), xa_chk_push_list(tail(b), acc))
        else:
            _ok = (
                raise_err(("Forbidden internal compiler op in user code: " + str(b)))
                if (symbolp(b) and al_truthy(xa_chk_bad_bind_p(str(b), True)))
                else True
            )
            return xa_chk_let_bnds_raw(tail(bnds), acc)

# Flattens `cond` clause test and body expressions onto the frontend scan stack so `xa-fe-scan-expr` validates every subform.
def xa_chk_cond_cls_raw(cls, acc):
    if (cls is None):
        return acc
    elif (pairp(cls) is None):
        return cons(cls, acc)
    else:
        cl = head(cls)
        if pairp(cl):
            return xa_chk_cond_cls_raw(tail(cls), xa_chk_push_list(cl, acc))
        else:
            return xa_chk_cond_cls_raw(tail(cls), cons(cl, acc))

# Pushes `case` clause body expressions (skipping literal key datums) onto the frontend scan stack for `xa-fe-scan-expr`.
def xa_chk_case_cls_raw(cls, acc):
    if (cls is None):
        return acc
    elif (pairp(cls) is None):
        return cons(cls, acc)
    else:
        cl = head(cls)
        if pairp(cl):
            return xa_chk_case_cls_raw(tail(cls), xa_chk_push_list(tail(cl), acc))
        else:
            return xa_chk_case_cls_raw(tail(cls), cons(cl, acc))

# Explicit-stack expression validator and feature-flag scanner for non-top-level forms; checks special-form
# shapes/forbidden symbols and tracks literal-normalization (bit 1) and macro-expansion (bit 4) flags.
def xa_fe_scan_expr(stk, flags):
    if (stk is None):
        return flags
    else:
        expr = head(stk)
        rem = tail(stk)
        if symbolp(expr):
            sn = str(expr)
            if al_truthy(xa_chk_bad_val_sym_p(sn)):
                raise RuntimeError(("Forbidden internal compiler op in user code: " + sn))
            else:
                return xa_fe_scan_expr(rem, flags)
        elif (pairp(expr) is None):
            return xa_fe_scan_expr(rem, xa_fe_flag_set(flags, 1, (vecp(expr) or f64p(expr))))
        else:
            hd = head(expr)
            args = tail(expr)
            if symbolp(hd):
                __xar_case_k = hd
                if al_equal(__xar_case_k, sym("if")):
                    n = xa_chk_plen(args, 0)
                    if ((n < 2) or (n > 3)):
                        if (n < 0):
                            raise RuntimeError("Malformed if: improper argument list")
                        else:
                            raise RuntimeError("Malformed if")
                    else:
                        return xa_fe_scan_expr(xa_chk_push_list(args, rem), flags)
                elif al_equal(__xar_case_k, sym("let")):
                    n = xa_chk_plen(args, 0)
                    if (n < 0):
                        raise RuntimeError("Malformed let: improper argument list")
                    elif (n < 2):
                        raise RuntimeError("Malformed let")
                    else:
                        bnds = head(args)
                        _sh = xa_chk_shape_let_bnds(bnds, "let")
                        _dp = xa_chk_dup_let_bnds(bnds, None, "let")
                        f1 = xa_fe_flag_set(flags, 4, xa_mac_bnds_typed_p(bnds))
                        f2 = xa_fe_flag_set(f1, 1, (xa_nvl_has_vec(bnds) if al_num_eq((f1 & 1), 0) else None))
                        return xa_fe_scan_expr(xa_chk_push_list(tail(args), xa_chk_let_bnds_raw(bnds, rem)), f2)
                elif al_equal(__xar_case_k, sym("let*")):
                    n = xa_chk_plen(args, 0)
                    if (n < 0):
                        raise RuntimeError("Malformed let*: improper argument list")
                    elif (n < 2):
                        raise RuntimeError("Malformed let*")
                    else:
                        bnds = head(args)
                        _sh = xa_chk_shape_let_bnds(bnds, "let*")
                        f1 = xa_fe_flag_set(flags, 4, xa_mac_bnds_typed_p(bnds))
                        f2 = xa_fe_flag_set(f1, 1, (xa_nvl_has_vec(bnds) if al_num_eq((f1 & 1), 0) else None))
                        return xa_fe_scan_expr(xa_chk_push_list(tail(args), xa_chk_let_bnds_raw(bnds, rem)), f2)
                elif al_equal(__xar_case_k, sym("cond")):
                    if (xa_chk_plen(args, 0) < 0):
                        raise RuntimeError("Malformed cond: improper argument list")
                    else:
                        _sh = xa_chk_shape_cond_cls(args)
                        return xa_fe_scan_expr(xa_chk_cond_cls_raw(args, rem), flags)
                elif al_equal(__xar_case_k, sym("case")):
                    n = xa_chk_plen(args, 0)
                    if (n < 0):
                        raise RuntimeError("Malformed case: improper argument list")
                    elif (n < 1):
                        raise RuntimeError("case requires a key expression")
                    else:
                        _sh = xa_chk_shape_case_cls(tail(args), None)
                        _dp = xa_chk_case_dups(tail(args), None)
                        f1 = xa_fe_case_keys_has_vec(tail(args), flags)
                        return xa_fe_scan_expr(cons(head(args), xa_chk_case_cls_raw(tail(args), rem)), f1)
                elif al_equal(__xar_case_k, sym("quote")):
                    n = xa_chk_plen(args, 0)
                    if (n < 0):
                        raise RuntimeError("Malformed quote: improper argument list")
                    elif (not al_num_eq(n, 1)):
                        raise RuntimeError("quote expects 1 arg")
                    else:
                        f1 = xa_fe_flag_set(flags, 1, (xa_nvl_has_vec(args) if al_num_eq((flags & 1), 0) else None))
                        return xa_fe_scan_expr(rem, f1)
                elif al_equal(__xar_case_k, sym("and")) or al_equal(__xar_case_k, sym("or")) or al_equal(__xar_case_k, sym("progn")) or al_equal(__xar_case_k, sym("values")) or al_equal(__xar_case_k, sym("catch-return")):
                    if (xa_chk_plen(args, 0) < 0):
                        raise RuntimeError(("Malformed " + (str(hd) + ": improper argument list")))
                    else:
                        return xa_fe_scan_expr(xa_chk_push_list(args, rem), flags)
                elif al_equal(__xar_case_k, sym("->>")):
                    n = xa_chk_plen(args, 0)
                    if (n < 0):
                        raise RuntimeError("Malformed ->>: improper argument list")
                    elif (n < 1):
                        raise RuntimeError("Syntax error: ->> requires at least 1 argument")
                    else:
                        _sh = xa_chk_shape_thread_steps(tail(args))
                        return xa_fe_scan_expr(xa_chk_push_list(args, rem), xa_fe_flag_set(flags, 4, True))
                elif al_equal(__xar_case_k, sym("quasiquote")) or al_equal(__xar_case_k, sym("defmacro")) or al_equal(__xar_case_k, sym("defvar")) or al_equal(__xar_case_k, sym("setq")) or al_equal(__xar_case_k, sym("while")) or al_equal(__xar_case_k, sym("module")) or al_equal(__xar_case_k, sym("import")) or al_equal(__xar_case_k, sym("defstruct")) or al_equal(__xar_case_k, sym("struct")) or al_equal(__xar_case_k, sym("data")) or al_equal(__xar_case_k, sym("type")) or al_equal(__xar_case_k, sym("export")) or al_equal(__xar_case_k, sym("defun")) or al_equal(__xar_case_k, sym("defun-local")) or al_equal(__xar_case_k, sym("def")) or al_equal(__xar_case_k, sym("def-")) or al_equal(__xar_case_k, sym("par-let")) or al_equal(__xar_case_k, sym("match")) or al_equal(__xar_case_k, sym("recv-match")) or al_equal(__xar_case_k, sym("lambda")) or al_equal(__xar_case_k, sym("mv-let")) or al_equal(__xar_case_k, sym("bind")) or al_equal(__xar_case_k, sym("future")) or al_equal(__xar_case_k, sym("unquote")) or al_equal(__xar_case_k, sym("unquote-splicing")) or al_equal(__xar_case_k, sym("map")) or al_equal(__xar_case_k, sym("with-arena")) or al_equal(__xar_case_k, sym("return-val")):
                    return xa_fe_scan_expr(rem, xa_fe_scan_form(hd, str(hd), args, None, None, flags))
                else:
                    raw = str(hd)
                    n = al_len(raw)
                    if al_num_eq(n, 0):
                        return xa_fe_scan_expr(xa_chk_push_proper_list(args, rem), flags)
                    elif al_num_eq(al_at(raw, 0), 95):
                        return xa_fe_scan_expr(rem, xa_fe_scan_form(hd, string_downcase(raw), args, None, None, flags))
                    elif ((n < 2) or (n > 16)):
                        return xa_fe_scan_expr(xa_chk_push_proper_list(args, rem), flags)
                    else:
                        __xar_case_k_2 = al_at(raw, 0)
                        if al_equal(__xar_case_k_2, 65) or al_equal(__xar_case_k_2, 66) or al_equal(__xar_case_k_2, 67) or al_equal(__xar_case_k_2, 68) or al_equal(__xar_case_k_2, 69) or al_equal(__xar_case_k_2, 70) or al_equal(__xar_case_k_2, 73) or al_equal(__xar_case_k_2, 76) or al_equal(__xar_case_k_2, 77) or al_equal(__xar_case_k_2, 79) or al_equal(__xar_case_k_2, 80) or al_equal(__xar_case_k_2, 81) or al_equal(__xar_case_k_2, 82) or al_equal(__xar_case_k_2, 83) or al_equal(__xar_case_k_2, 85) or al_equal(__xar_case_k_2, 86) or al_equal(__xar_case_k_2, 87):
                            return xa_fe_scan_expr(rem, xa_fe_scan_form(hd, string_downcase(raw), args, None, None, flags))
                        elif al_equal(__xar_case_k_2, 97) or al_equal(__xar_case_k_2, 98) or al_equal(__xar_case_k_2, 99) or al_equal(__xar_case_k_2, 100) or al_equal(__xar_case_k_2, 101) or al_equal(__xar_case_k_2, 102) or al_equal(__xar_case_k_2, 105) or al_equal(__xar_case_k_2, 108) or al_equal(__xar_case_k_2, 109) or al_equal(__xar_case_k_2, 111) or al_equal(__xar_case_k_2, 112) or al_equal(__xar_case_k_2, 113) or al_equal(__xar_case_k_2, 114) or al_equal(__xar_case_k_2, 115) or al_equal(__xar_case_k_2, 117) or al_equal(__xar_case_k_2, 118) or al_equal(__xar_case_k_2, 119):
                            if al_truthy(xa_str_has_upper_p(raw, 1, n)):
                                return xa_fe_scan_expr(rem, xa_fe_scan_form(hd, string_downcase(raw), args, None, None, flags))
                            else:
                                return xa_fe_scan_expr(xa_chk_push_proper_list(args, rem), xa_fe_flag_set(flags, 4, xa_mpat_bform_name_p(raw)))
                        else:
                            return xa_fe_scan_expr(xa_chk_push_proper_list(args, rem), flags)
            else:
                return xa_fe_scan_expr(xa_chk_push_proper_list(expr, rem), flags)

# Fused frontend validator/scanner for top-level `def`/`defun` forms checking internal ops, types, and pass-need flags.
def xa_fe_scan_defun(hn, args, rem, flags):
    isgen = (pairp(args) and pairp(head(args)))
    fn = (xa_def_hdr_name(head(args)) if pairp(args) else None)
    f0 = xa_fe_flag_set(flags, 4, (isgen if al_truthy(isgen) else (al_equal(hn, "def") or al_equal(hn, "def-"))))
    if ((not (fn is None)) and pairp(tail(args)) and al_truthy(xa_chk_param_list_p(nth(1, args)))):
        _fnok = (
            raise_err(("Forbidden internal compiler op in user code: " + str(fn)))
            if al_truthy(xa_chk_bad_bind_p(str(fn), None))
            else True
        )
        _hdok = (xa_chk_decl_loop([head(args)]) if al_truthy(isgen) else True)
        _pok = xa_chk_typed_params(nth(1, args))
        rest = tail(tail(args))
        _rok = (xa_chk_decl_loop([nth(1, rest)]) if al_truthy(xa_defun_has_ret_p(rest)) else True)
        sig = xa_split_defun_sig(rest)
        _cok = (True if (nth(3, sig) is None) else xa_chk_decl_loop([nth(3, sig)]))
        f1 = xa_fe_flag_set(f0, 4, al_or(
            nth(2, sig),
            lambda: al_or(
                xa_mac_ret_needs_p(head(sig), nth(1, sig)),
                lambda: xa_ref_needs_top_p([cons(sym("defun"), args)])
            )
        ))
        f2 = xa_fe_flag_set(f1, 1, (xa_nvl_has_vec([nth(1, args), nth(1, sig)]) if al_equal((f1 & 1), 0) else None))
        fntps = (
            xa_str_list_to_avl(nth(2, xa_parse_fn_hdr(head(args), "Function error")), None)
            if al_truthy(isgen)
            else None
        )
        sp = (
            xa_split_ret_refinement_tp(nth(1, sig), None, None, fntps)
            if (al_truthy(head(sig)) and pairp(nth(1, sig)))
            else cons(None, None)
        )
        s1 = xa_chk_push_list(nth(4, sig), None)
        s2 = (s1 if (tail(sp) is None) else cons(tail(sp), s1))
        return xa_fe_scan_loop(rem, xa_fe_scan_expr(s2, f2))
    else:
        f1 = (
            (
                lambda sig:
                    xa_fe_flag_set(f0, 4, al_or(
                        nth(2, sig),
                        lambda: al_or(xa_mac_params_need_p(nth(1, args)), lambda: xa_mac_ret_needs_p(head(sig), nth(1, sig)))
                    ))
            )(xa_split_defun_sig(tail(tail(args))))
            if ((not (fn is None)) and pairp(tail(args)) and pairp(tail(tail(args))))
            else f0
        )
        return xa_fe_scan_loop(rem, xa_fe_scan_expr(xa_chk_push_list(args, None), f1))

# Fused single-pass dispatcher combining internal-op checks, `--pure` bans, module nesting checks, and pass-need flags.
def xa_fe_scan_form_b(hd, hn, args, istop, rem, flags):
    if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
        f1 = xa_fe_flag_set(flags, 1, (xa_nvl_has_vec(args) if al_equal((flags & 1), 0) else None))
        return xa_fe_scan_loop(rem, f1)
    elif al_equal(hn, "quasiquote"):
        f1 = xa_fe_flag_set(flags, 4, True)
        f2 = xa_fe_flag_set(f1, 1, (xa_nvl_has_vec(args) if al_equal((f1 & 1), 0) else None))
        if (pairp(args) and (tail(args) is None)):
            return xa_fe_scan_loop(xa_chk_push_qq_unq([cons(head(args), 0)], rem), f2)
        else:
            return xa_fe_scan_loop(rem, f2)
    elif (al_truthy(istop) and al_equal(hn, "defmacro")):
        if (pairp(args) and pairp(tail(args)) and pairp(tail(tail(args)))):
            _mok = (
                raise_err(("Forbidden internal compiler op in user code: " + str(head(args))))
                if (symbolp(head(args)) and al_truthy(xa_chk_bad_bind_p(str(head(args)), None)))
                else True
            )
            _pok = xa_chk_defmacro_params_bad(nth(1, args))
            f1 = xa_fe_flag_set(flags, 1, (xa_nvl_has_vec([head(args), nth(1, args)]) if al_equal((flags & 1), 0) else None))
            return xa_fe_scan_loop(xa_chk_push_exprs(tail(tail(args)), None, rem), f1)
        else:
            return xa_fe_scan_loop(rem, flags)
    elif al_truthy(xa_chk_bad_op_head_opts(hn, al_bool((not al_equal((flags & 16), 0))))):
        raise RuntimeError(("Forbidden internal compiler op in user code: " + str(hd)))
    elif al_equal(hn, "defvar"):
        _ok = (
            raise_err(("Forbidden internal compiler op in user code: " + str(head(args))))
            if (pairp(args) and symbolp(head(args)) and al_truthy(xa_chk_bad_bind_p(str(head(args)), None)))
            else True
        )
        raise RuntimeError("Pure error: Alien is strictly pure; defvar is not supported")
    elif al_equal(hn, "setq"):
        _ok = (
            raise_err(("Forbidden internal compiler op in user code: " + str(head(args))))
            if (pairp(args) and symbolp(head(args)) and al_truthy(xa_chk_bad_bind_p(str(head(args)), True)))
            else True
        )
        raise RuntimeError("Pure error: Alien is strictly pure; setq is not supported")
    elif al_equal(hn, "while"):
        raise RuntimeError("Pure error: Alien is strictly pure; while is not supported")
    elif al_equal(hn, "module"):
        if (istop is None):
            raise RuntimeError("Module error: module must be at top level")
        else:
            f1 = xa_fe_flag_set(flags, 2, True)
            if pairp(args):
                return xa_fe_scan_loop(cons(cons(head(args), None), xa_chk_push_exprs(tail(args), True, rem)), f1)
            else:
                return xa_fe_scan_loop(rem, f1)
    elif al_equal(hn, "import"):
        if (istop is None):
            raise RuntimeError("Module error: (import ...) is only allowed at top level or inside (module ...)")
        else:
            _ok = xa_chk_decl_loop(xa_chk_push_list(args, None))
            f1 = xa_fe_flag_set(flags, 2, True)
            f2 = xa_fe_flag_set(f1, 1, (xa_nvl_has_vec(args) if al_equal((f1 & 1), 0) else None))
            return xa_fe_scan_loop(rem, f2)
    elif (al_truthy(istop) and
        (al_equal(hn, "defstruct") or
            al_equal(hn, "struct") or
            al_equal(hn, "data") or
            al_equal(hn, "type"))):
        _dok = xa_chk_decl_loop(xa_chk_push_list(xa_nt_decl_args(hn, args), None))
        f1 = xa_fe_flag_set(flags, 4, True)
        f2 = xa_fe_flag_set(f1, 1, (xa_nvl_has_vec(args) if al_equal((f1 & 1), 0) else None))
        return xa_fe_scan_loop(rem, f2)
    elif (al_truthy(istop) and al_equal(hn, "trait")):
        f1 = xa_fe_flag_set(flags, 4, True)
        f2 = xa_fe_flag_set(f1, 1, (xa_nvl_has_vec(args) if al_equal((f1 & 1), 0) else None))
        return xa_fe_scan_loop(xa_chk_trait_args(args, rem), f2)
    elif (al_truthy(istop) and al_equal(hn, "impl")):
        if pairp(args):
            _dok = xa_chk_decl_loop([head(args)])
            f1 = xa_fe_flag_set(flags, 4, True)
            f2 = xa_fe_flag_set(f1, 1, (xa_nvl_has_vec(args) if al_equal((f1 & 1), 0) else None))
            return xa_fe_scan_loop(xa_chk_push_exprs(tail(args), True, rem), f2)
        else:
            raise RuntimeError("Impl error: expected (impl (Trait Type) (def method ((x T) ...) -> R body) ...)")
    elif (al_truthy(istop) and al_equal(hn, "export")):
        f1 = xa_fe_flag_set(flags, 1, (xa_nvl_has_vec(args) if al_equal((flags & 1), 0) else None))
        return xa_fe_scan_loop(xa_chk_syms_or_exprs(args, None, rem), f1)
    elif (al_truthy(istop) and (al_equal(hn, "extern-c") or al_equal(hn, "export-c"))):
        _dok = xa_chk_decl_loop(xa_chk_push_list(args, None))
        return xa_fe_scan_loop(rem, flags)
    elif (al_truthy(istop) and
        (al_equal(hn, "defun") or
            al_equal(hn, "defun-local") or
            al_equal(hn, "def") or
            al_equal(hn, "def-"))):
        return xa_fe_scan_defun(hn, args, rem, flags)
    elif (al_equal(hn, "let") or al_equal(hn, "par-let") or al_equal(hn, "let*")):
        if pairp(args):
            f1 = xa_fe_flag_set(flags, 4, (True if al_equal(hn, "par-let") else xa_mac_bnds_typed_p(head(args))))
            f2 = xa_fe_flag_set(f1, 1, (xa_nvl_has_vec(head(args)) if al_equal((f1 & 1), 0) else None))
            return xa_fe_scan_loop(xa_chk_push_exprs(tail(args), None, xa_chk_let_bnds(head(args), rem)), f2)
        else:
            return xa_fe_scan_loop(xa_chk_push_exprs(args, None, rem), xa_fe_flag_set(flags, 4, al_equal(hn, "par-let")))
    elif al_equal(hn, "cond"):
        return xa_fe_scan_loop(xa_chk_cond_cls(args, rem), flags)
    elif al_equal(hn, "case"):
        if pairp(args):
            f1 = xa_fe_case_keys_has_vec(tail(args), flags)
            return xa_fe_scan_loop(cons(cons(head(args), None), xa_chk_case_cls(tail(args), rem)), f1)
        else:
            return xa_fe_scan_loop(xa_chk_push_exprs(args, None, rem), flags)
    elif al_equal(hn, "match"):
        f1 = xa_fe_flag_set(flags, 4, True)
        if pairp(args):
            f2 = xa_fe_match_pats_has_vec(tail(args), f1)
            return xa_fe_scan_loop(cons(cons(head(args), None), xa_chk_match_cls(tail(args), rem)), f2)
        else:
            return xa_fe_scan_loop(xa_chk_push_exprs(args, None, rem), f1)
    elif al_equal(hn, "recv-match"):
        __th_1 = True
        __th_2 = xa_fe_flag_set(flags, 4, __th_1)
        __th_3 = xa_fe_match_pats_has_vec(args, __th_2)
        return xa_fe_scan_loop(xa_chk_recv_cls(args, rem), __th_3)
    elif al_equal(hn, "lambda"):
        if pairp(args):
            _idok = xa_pure_id_chk(xa_ref_lam_strip_preds(head(args)))
            _pok = xa_chk_typed_params(head(args))
            lh = xa_parse_lambda_hdr(args)
            _rok = (xa_chk_decl_loop([nth(3, lh)]) if al_truthy(nth(2, lh)) else True)
            f0 = xa_fe_flag_set(flags, 4, xa_ref_lam_binders_need_p(head(args)))
            f1 = xa_fe_flag_set(f0, 1, (xa_nvl_has_vec([nth(0, lh), nth(3, lh)]) if al_equal((f0 & 1), 0) else None))
            return xa_fe_scan_loop(xa_chk_push_exprs(nth(4, lh), None, rem), f1)
        else:
            return xa_fe_scan_loop(xa_chk_push_exprs(args, None, rem), flags)
    elif (al_equal(hn, "mv-let") or al_equal(hn, "bind")):
        f1 = xa_fe_flag_set(flags, 4, al_equal(hn, "bind"))
        if pairp(args):
            _idok = xa_pure_id_chk(head(args))
            _pok = xa_chk_typed_params(head(args))
            f2 = xa_fe_flag_set(f1, 1, (xa_nvl_has_vec([head(args)]) if al_equal((f1 & 1), 0) else None))
            return xa_fe_scan_loop(xa_chk_push_exprs(tail(args), None, rem), f2)
        else:
            return xa_fe_scan_loop(xa_chk_push_exprs(args, None, rem), f1)
    elif (al_equal(hn, "future") or
        al_equal(hn, "->>") or
        al_equal(hn, "unquote") or
        al_equal(hn, "unquote-splicing") or
        (al_equal(hn, "map") and al_truthy(xa_mac_even_len_p(args)))):
        return xa_fe_scan_loop(xa_chk_push_proper_exprs(args, None, rem), xa_fe_flag_set(flags, 4, True))
    elif al_equal(hn, "with-arena"):
        return xa_fe_scan_loop(xa_chk_push_proper_exprs(args, None, rem), xa_fe_flag_set(flags, 8, True))
    else:
        return xa_fe_scan_loop(xa_chk_push_proper_exprs(args, None, rem), flags)

# Runs shape, duplicate-binder, and fused frontend checks on one compound form.
def xa_fe_scan_form(hd, hn, args, istop, rem, flags):
    _shape = xa_chk_shape_form(hn, args)
    if al_equal(hn, "quote"):
        f1 = xa_fe_flag_set(flags, 1, (xa_nvl_has_vec(args) if al_equal((flags & 1), 0) else None))
        return xa_fe_scan_loop(rem, f1)
    elif al_equal(hn, "__xa_vec_lit"):
        if (xa_chk_plen(args, 0) < 0):
            raise RuntimeError("Malformed vector literal: improper argument list")
        else:
            f1 = xa_fe_flag_set(flags, 1, (xa_nvl_has_vec(args) if al_equal((flags & 1), 0) else None))
            return xa_fe_scan_loop(rem, f1)
    else:
        _dup = xa_chk_dup_form(hn, args)
        return xa_fe_scan_form_b(hd, hn, args, istop, rem, flags)

# Selectively normalizes vector/f64 literals per top-level form via `xa-nvl-loop`, skipping forms that
# contain none and falling back on improper lists.
def xa_nvl_forms_loop(xs, orig, acc):
    if (xs is None):
        return reverse(acc)
    elif pairp(xs):
        f = head(xs)
        nf = (xa_nvl_loop([cons(1, f)], None) if al_truthy(xa_nvl_has_vec([f])) else f)
        return xa_nvl_forms_loop(tail(xs), orig, cons(nf, acc))
    else:
        return xa_nvl_loop([cons(1, orig)], None)

# Entry point for vector/f64 literal normalization, dispatching single symbol-headed forms directly to
# `xa-nvl-loop` and form lists through `xa-nvl-forms-loop`.
def xa_nvl_forms(forms0):
    if (pairp(forms0) and symbolp(head(forms0))):
        return xa_nvl_loop([cons(1, forms0)], None)
    else:
        return xa_nvl_forms_loop(forms0, forms0, None)

# Explicit-stack single-pass frontend scan validating user forms and computing `(vec|mod|mac|uniq)` feature flags.
def xa_fe_scan_loop(stk, flags):
    if (stk is None):
        return flags
    else:
        top = head(stk)
        rem = tail(stk)
        expr = head(top)
        istop = tail(top)
        if symbolp(expr):
            sn = str(expr)
            if al_truthy(xa_chk_bad_val_sym_p(sn)):
                raise RuntimeError(("Forbidden internal compiler op in user code: " + sn))
            else:
                return xa_fe_scan_loop(rem, flags)
        elif (pairp(expr) is None):
            f1 = xa_fe_flag_set(flags, 1, (vecp(expr) or f64p(expr)))
            return xa_fe_scan_loop(rem, f1)
        else:
            hd = head(expr)
            args = tail(expr)
            if symbolp(hd):
                __xar_case_k = hd
                if al_equal(__xar_case_k, sym("if")):
                    n = xa_chk_plen(args, 0)
                    if ((n < 2) or (n > 3)):
                        if (n < 0):
                            raise RuntimeError("Malformed if: improper argument list")
                        else:
                            raise RuntimeError("Malformed if")
                    else:
                        return xa_fe_scan_loop(xa_chk_push_exprs(args, None, rem), flags)
                elif al_equal(__xar_case_k, sym("and")) or al_equal(__xar_case_k, sym("or")) or al_equal(__xar_case_k, sym("progn")) or al_equal(__xar_case_k, sym("values")) or al_equal(__xar_case_k, sym("catch-return")):
                    if (xa_chk_plen(args, 0) < 0):
                        raise RuntimeError(("Malformed " + (str(hd) + ": improper argument list")))
                    else:
                        return xa_fe_scan_loop(xa_chk_push_exprs(args, None, rem), flags)
                elif al_equal(__xar_case_k, sym("quote")) or al_equal(__xar_case_k, sym("quasiquote")) or al_equal(__xar_case_k, sym("defmacro")) or al_equal(__xar_case_k, sym("defvar")) or al_equal(__xar_case_k, sym("setq")) or al_equal(__xar_case_k, sym("while")) or al_equal(__xar_case_k, sym("module")) or al_equal(__xar_case_k, sym("import")) or al_equal(__xar_case_k, sym("defstruct")) or al_equal(__xar_case_k, sym("struct")) or al_equal(__xar_case_k, sym("data")) or al_equal(__xar_case_k, sym("type")) or al_equal(__xar_case_k, sym("export")) or al_equal(__xar_case_k, sym("defun")) or al_equal(__xar_case_k, sym("defun-local")) or al_equal(__xar_case_k, sym("def")) or al_equal(__xar_case_k, sym("def-")) or al_equal(__xar_case_k, sym("trait")) or al_equal(__xar_case_k, sym("impl")) or al_equal(__xar_case_k, sym("let")) or al_equal(__xar_case_k, sym("par-let")) or al_equal(__xar_case_k, sym("let*")) or al_equal(__xar_case_k, sym("cond")) or al_equal(__xar_case_k, sym("case")) or al_equal(__xar_case_k, sym("match")) or al_equal(__xar_case_k, sym("recv-match")) or al_equal(__xar_case_k, sym("lambda")) or al_equal(__xar_case_k, sym("mv-let")) or al_equal(__xar_case_k, sym("bind")) or al_equal(__xar_case_k, sym("future")) or al_equal(__xar_case_k, sym("->>")) or al_equal(__xar_case_k, sym("unquote")) or al_equal(__xar_case_k, sym("unquote-splicing")) or al_equal(__xar_case_k, sym("map")) or al_equal(__xar_case_k, sym("with-arena")) or al_equal(__xar_case_k, sym("return-val")):
                    return xa_fe_scan_form(hd, str(hd), args, istop, rem, flags)
                else:
                    raw = str(hd)
                    n = al_len(raw)
                    if ((n > 0) and (not al_num_eq(al_at(raw, 0), 95)) and (xa_str_has_upper_p(raw, 0, n) is None)):
                        return xa_fe_scan_loop(xa_chk_push_proper_exprs(args, None, rem), xa_fe_flag_set(flags, 4, xa_mpat_bform_name_p(raw)))
                    else:
                        return xa_fe_scan_form(hd, string_downcase(raw), args, istop, rem, flags)
            else:
                return xa_fe_scan_loop(xa_chk_push_proper_exprs(expr, None, rem), flags)

# Entry point executing the fused frontend validation and feature-flag scan (flag bit 16 allows host stash ops).
def xa_fe_scan_forms_opts(forms, allow_stash):
    return xa_fe_scan_loop(xa_chk_push_exprs(forms, True, None), (16 if al_truthy(allow_stash) else 0))

# Scans reversed top-level forms one by one in the exact order `xa-chk-push-exprs` pops them, recording which
# individual forms set flag bit 1 (vector/f64 literal) so `xa-nvl-loop` skips all remaining forms.
def xa_fe_scan_rev_forms(rforms, base_flags, all_flags, tagged):
    if (rforms is None):
        return cons(all_flags, tagged)
    else:
        f = head(rforms)
        ff = xa_fe_scan_loop([cons(f, True)], base_flags)
        return xa_fe_scan_rev_forms(tail(rforms), base_flags, (all_flags | ff), cons(cons(f, al_bool((not al_num_eq((ff & 1), 0)))), tagged))

# Rebuilds top-level forms from `(form . has-vec)` tags, normalizing only forms that flagged bit 1.
def xa_nvl_apply_tagged(tagged, acc):
    if (tagged is None):
        return reverse(acc)
    else:
        it = head(tagged)
        f = head(it)
        return xa_nvl_apply_tagged(tail(tagged), cons((xa_nvl_loop([cons(1, f)], None) if al_truthy(tail(it)) else f), acc))

# Frontend pipeline running only the passes flagged by `xa-fe-scan-forms-opts`, optionally embedding stdlib
# and allowing host stash ops in trusted evaluator builds. A program the scan finds nothing to expand in still
# runs the expansion when `xa-tr-needs-p` sees trait syntax or a binder taking the reserved `__xat_` namespace, so
# Pass A's reserved-name check covers a program of plain `defun` / `defun-local` / `extern-c` forms too, and when
# `xa-ref-needs-p` sees refinement syntax: a `defun`-only unit, or one whose modules a user-macro expansion already
# flattened into `defun`s, skipped `xa-ref-desugar` and failed "Type i64 expects 0 type arguments" on valid specs.
def xa_prep_forms_opts(forms0, embed, allow_stash):
    proper_top = (
        (
            (xa_proper_list_p(forms0) if (not symbolp(head(forms0))) else None)
            if pairp(tail(forms0))
            else None
        )
        if pairp(forms0)
        else None
    )
    sr = (
        xa_fe_scan_rev_forms(reverse(forms0), (16 if al_truthy(allow_stash) else 0), (16 if al_truthy(allow_stash) else 0), None)
        if al_truthy(proper_top)
        else None
    )
    flags = (head(sr) if al_truthy(proper_top) else xa_fe_scan_forms_opts(forms0, allow_stash))
    forms = (forms0 if al_num_eq((flags & 1), 0) else (xa_nvl_apply_tagged(tail(sr), None) if al_truthy(proper_top) else xa_nvl_forms(forms0)))
    hasmod = al_bool((not al_equal((flags & 2), 0)))
    modded = (xa_expand_modules(forms) if al_truthy(hasmod) else forms)
    expanded = (xa_expand_macros(modded) if al_truthy(hasmod) else (xa_expand_macros_body(modded, 0) if (not al_equal((flags & 4), 0)) else (xa_expand_macros_body(modded, 0) if al_truthy(xa_tr_needs_p(modded)) else (xa_expand_macros_body(modded, 0) if al_truthy(xa_ref_needs_p(modded)) else modded))))
    if al_truthy(embed):
        return xa_prep_embed_std(expanded)
    else:
        return xa_prep_check_reserved_std(expanded)

# Standard frontend pipeline running only the passes flagged by `xa-fe-scan-forms-opts`, optionally embedding the stdlib.
def xa_prep_forms_with(forms0, embed):
    return xa_prep_forms_opts(forms0, embed, None)

