# [Alien pure view (python) | 77 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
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

# Recognizes the five packed length-indexed vector constructors, whose element type is fixed by the kind
# itself so `(f64-vec N)` takes only the compile-time length.
def xa_vecn_packed_kind_p(s):
    return (
        al_equal(s, "f64-vec") or
        (
            al_equal(s, "i64-vec") or
            (al_equal(s, "f32-vec") or (al_equal(s, "i32-vec") or al_equal(s, "u8-vec")))
        )
    )

# Upper bound on a compile-time vector length index; it keeps `(vec T N)` lengths inside the fixnum range
# every static length computation (index bounds, descriptor strings) assumes.
def xa_vecn_max_len():
    return 1048576

# Tests whether `n` is a usable compile-time vector length literal (a non-negative fixnum within the budget).
def xa_vecn_len_ok_p(n):
    return (
        numberp(n) and
        (al_bool((f64p(n) is None)) and (al_bool((n >= 0)) and al_bool((n <= xa_vecn_max_len()))))
    )

# Element type term of a packed length-indexed vector kind (`f64`-valued vs `i64`-valued lanes).
def xa_vecn_packed_elem(kind):
    if (al_equal(kind, "f64-vec") or al_equal(kind, "f32-vec")):
        return "f64"
    else:
        return "i64"

# Runtime descriptor prefix of a length-indexed vector kind, the locked `xa-norm-type` contract shared with
# the AIR lowering and evaluator guards (`(f64-vec 16)` -> `"f64vn:16"`).
def xa_vecn_desc_pfx(kind):
    if al_equal(kind, "vec"):
        return "vecn:"
    elif al_equal(kind, "f64-vec"):
        return "f64vn:"
    elif al_equal(kind, "i64-vec"):
        return "i64vn:"
    elif al_equal(kind, "f32-vec"):
        return "f32vn:"
    elif al_equal(kind, "i32-vec"):
        return "i32vn:"
    else:
        return "u8vn:"

# Builds the runtime descriptor string of a length-indexed vector type. A literal length prints as its
# decimal count and a Wave-T12 symbolic length as the `"#name"` suffix `xa-vecn-sym-suffix` produced.
def xa_vecn_desc(kind, n):
    return (xa_vecn_desc_pfx(kind) + str(n))

# Recovers the vector kind of a length-indexed runtime descriptor string, or `nil` for any other type code.
def xa_typ_vecn_kind(tp):
    if ((stringp(tp) is None) or (al_len(tp) < 6)):
        return None
    elif al_equal(al_sub(tp, 0, 5), "vecn:"):
        return "vec"
    elif al_equal(al_sub(tp, 0, 6), "f64vn:"):
        return "f64-vec"
    elif al_equal(al_sub(tp, 0, 6), "i64vn:"):
        return "i64-vec"
    elif al_equal(al_sub(tp, 0, 6), "f32vn:"):
        return "f32-vec"
    elif al_equal(al_sub(tp, 0, 6), "i32vn:"):
        return "i32-vec"
    elif al_equal(al_sub(tp, 0, 5), "u8vn:"):
        return "u8-vec"
    else:
        return None

# Tests whether a runtime descriptor string is length-indexed.
def xa_typ_is_vecn_p(tp):
    return al_bool((not (xa_typ_vecn_kind(tp) is None)))

# Length suffix of a length-indexed runtime descriptor string (the text after the kind prefix), or `nil`.
def xa_vecn_desc_suffix(tp):
    k = xa_typ_vecn_kind(tp)
    if (k is None):
        return None
    else:
        return al_sub(tp, al_len(xa_vecn_desc_pfx(k)), al_len(tp))

# Parses the LITERAL declared length out of a length-indexed runtime descriptor string. A Wave-T12
# symbolic length has no statically known count, so it reads as `nil` rather than a bogus zero.
def xa_typ_vecn_len(tp):
    suf = xa_vecn_desc_suffix(tp)
    if (suf is None):
        return None
    elif al_truthy(xa_vecn_sym_suffix_p(suf)):
        return None
    else:
        return xa_parse_uint_str(suf, 0, 0)

# Byte code of the marker that opens a symbolic length suffix, chosen because `#` can never begin the
# decimal count a Wave-T9B literal descriptor carries.
def xa_vecn_sym_mark():
    return 35

# Encodes a declared length parameter name as the descriptor suffix `"#name"`.
def xa_vecn_sym_suffix(nm):
    return ("#" + nm)

# Tests whether a descriptor length suffix names a generic parameter rather than a literal count.
def xa_vecn_sym_suffix_p(suf):
    return (stringp(suf) and (al_bool((al_len(suf) > 1)) and al_equal(al_at(suf, 0), xa_vecn_sym_mark())))

# Name of the symbolic length carried by a runtime descriptor string, or `nil` when its length is literal
# or the string is not a length-indexed descriptor at all.
def xa_vecn_desc_sym_name(tp):
    suf = xa_vecn_desc_suffix(tp)
    if (al_truthy(xa_vecn_sym_suffix_p(suf)) and (not al_truthy(xa_vlin_desc_suffix_p(suf)))):
        return al_sub(suf, 1, al_len(suf))
    else:
        return None

# Lowercased name of a symbolic length type argument, or `nil` when the argument cannot name one: an
# effect token, a reserved built-in type name and a numeric type name all stay out of the length slot.
def xa_vecn_len_sym_name(x):
    if (symbolp(x) is None):
        return None
    else:
        s = string_downcase(str(x))
        if al_equal(al_len(s), 0):
            return None
        elif al_equal(al_at(s, 0), 33):
            return None
        elif al_truthy(xa_builtin_type_name_p(s)):
            return None
        elif al_truthy(xa_numeric_type_name_p(s)):
            return None
        else:
            return s

# Tests whether a parsed length argument is a symbolic parameter rather than an integer literal.
def xa_vecn_len_sym_p(x):
    return al_bool((not (xa_vecn_len_sym_name(x) is None)))

# Tests whether a type argument may sit in a vector length slot at all, the shape test `xa-vecn-parse`
# applies before any declaration lookup: an integer literal, or a plausible parameter name.
def xa_vecn_len_arg_p(x):
    return (True if pairp(x) else al_or(xa_vecn_int_lit_p(x), lambda: xa_vecn_len_sym_p(x)))

# Reports whether a symbolic length name is declared, by the enclosing header's own type parameters or
# (where the caller admits them) by any generic declaration in scope.
def xa_vecn_len_declared_p(nm, stbl, isstypes, tpset, allow_alltp):
    return (
        (al_bool((not (tpset is None))) and al_bool((not (xa_sb_has_p(nm, tpset) is None)))) or
        (
            al_bool((not (allow_alltp is None))) and
            al_bool((not (xa_all_tparams_has_p(nm, stbl, isstypes) is None)))
        )
    )

# Acceptance test for a length argument in the syntactic type-expression validator: a literal inside the
# budget, or a symbolic name the enclosing signature declared.
def xa_vecn_len_arg_ok_p(raw, stbl, isstypes, tpset, allow_alltp):
    nm = xa_vecn_len_sym_name(raw)
    if pairp(raw):
        return al_bool((not (xa_vlin_norm_len(raw, [sym("vec"), raw], stbl, isstypes, tpset, allow_alltp) is None)))
    elif (nm is None):
        return xa_vecn_len_ok_p(raw)
    else:
        return xa_vecn_len_declared_p(nm, stbl, isstypes, tpset, allow_alltp)

# Validated length of a parsed length-indexed vector type: a literal stays its own count and a declared
# parameter becomes its `"#name"` suffix. An undeclared name is the Wave-T12 compile-time rejection, named
# so the fix (adding it to the generic header) is obvious.
def xa_vecn_norm_len(pr, typ, stbl, isstypes, tpset, allow_alltp):
    nm = xa_vecn_len_sym_name(nth(2, pr))
    if pairp(nth(2, pr)):
        return xa_vlin_norm_len(nth(2, pr), typ, stbl, isstypes, tpset, allow_alltp)
    elif (nm is None):
        return xa_vecn_check_len(pr, typ)
    elif al_truthy(xa_vecn_len_declared_p(nm, stbl, isstypes, tpset, allow_alltp)):
        return xa_vecn_sym_suffix(nm)
    else:
        raise RuntimeError(("Type error: undeclared length parameter " + (str(nth(2, pr)) + (" in " + (format_sexp(typ) + "; declare it in the generic header, as (def (f N) ((v (f64-vec N))) ...)")))))

# Tests whether a type argument is an integer literal, the only shape that turns `(vec T x)` into a
# length-indexed vector instead of the historical wrong-arity diagnostic.
def xa_vecn_int_lit_p(n):
    return (numberp(n) and al_bool((f64p(n) is None)))

# Recognizes a length-indexed vector type expression (`(vec T N)`, `(!vec T N)`, `(f64-vec N)`, `(!u8-vec N)`),
# returning `(kind elem-raw raw-N)` with the length argument still unvalidated, else `nil`. `raw-N` is an
# integer literal or, since Wave-T12, a symbolic length parameter name.
def xa_vecn_parse(typ):
    if ((pairp(typ) is None) or (symbolp(head(typ)) is None) or (xa_asm_proper_list_p(typ) is None)):
        return None
    else:
        raw = string_downcase(str(head(typ)))
        kind = (
            al_sub(raw, 1, al_len(raw))
            if ((al_len(raw) > 1) and (al_equal(al_at(raw, 0), 33) or al_truthy(xa_bor_head_p(raw))))
            else raw
        )
        args = tail(typ)
        argc = xa_list_len(args)
        if (al_equal(kind, "vec") and al_equal(argc, 2) and al_truthy(xa_vecn_len_arg_p(nth(1, args)))):
            return [kind, nth(0, args), nth(1, args)]
        elif (al_truthy(xa_vecn_packed_kind_p(kind)) and
            al_equal(argc, 1) and
            al_truthy(xa_vecn_len_arg_p(nth(0, args)))):
            return [kind, None, nth(0, args)]
        else:
            return None

# Validates the length argument of a parsed length-indexed vector type, raising a compile-time error for a
# negative or over-budget `N`.
def xa_vecn_check_len(pr, typ):
    n = nth(2, pr)
    if al_truthy(xa_vecn_len_ok_p(n)):
        return n
    else:
        raise RuntimeError(("Type error: " + (nth(0, pr) + (" length must be a non-negative integer literal <= 1048576, got " + str(nth(2, pr))))))

# Pushes the type arguments of one type expression onto the role-scan worklist, tagging the length slot of
# a length-indexed vector so one walk separates length names from value-type names. A `(fn ...)` type's
# first argument is a LIST OF TYPES rather than a constructor application, so its elements are pushed one
# by one; any other headless list is pushed element-wise for the same reason.
def xa_vecn_roles_push(typ, rem):
    pr = xa_vecn_parse(typ)
    if (not (pr is None)):
        l = nth(2, pr)
        rem1 = (
            xa_vlin_role_items(nth(1, xa_vlin_parse_data(l, None)), rem)
            if pairp(l)
            else cons(cons(l, True), rem)
        )
        if (nth(1, pr) is None):
            return rem1
        else:
            return cons(cons(nth(1, pr), None), rem1)
    elif ((xa_asm_proper_list_p(typ) if pairp(typ) else None) is None):
        return rem
    elif al_truthy(xa_rec_type_p(typ)):
        return xa_rec_roles_push(tail(typ), rem)
    elif (symbolp(head(typ)) and al_equal(string_downcase(str(head(typ))), "fn") and pairp(tail(typ))):
        return xa_vecn_roles_push_args(xa_nth_safe(1, typ), xa_vecn_roles_push_args(tail(tail(typ)), rem))
    elif symbolp(head(typ)):
        return xa_vecn_roles_push_args(tail(typ), rem)
    else:
        return xa_vecn_roles_push_args(typ, rem)

# Pushes a list of type arguments onto the role-scan worklist, all in value-type position.
def xa_vecn_roles_push_args(xs, rem):
    if (pairp(xs) is None):
        return rem
    else:
        return xa_vecn_roles_push_args(tail(xs), cons(cons(head(xs), None), rem))

# Explicit-stack walk over a signature's type expressions collecting, into two sets, the declared parameter
# names used as vector lengths and those used as ordinary value types. Returns `(lens . vals)`.
def xa_vecn_roles_loop(stk, tpset, lens, vals):
    if (stk is None):
        return cons(lens, vals)
    else:
        it = head(stk)
        typ = head(it)
        islen = tail(it)
        rem = tail(stk)
        if (al_eq(islen, sym("row")) and symbolp(typ)):
            s = string_downcase(str(typ))
            return xa_vecn_roles_loop(rem, tpset, (xa_avl_put((" row:" + s), True, lens) if al_truthy(xa_sb_has_p(s, tpset)) else lens), vals)
        elif (al_truthy(islen) and symbolp(typ)):
            nm = xa_vecn_len_sym_name(typ)
            if ((not (nm is None)) and (not (xa_sb_has_p(nm, tpset) is None))):
                return xa_vecn_roles_loop(rem, tpset, xa_avl_put(nm, True, lens), vals)
            else:
                return xa_vecn_roles_loop(rem, tpset, lens, vals)
        elif symbolp(typ):
            s = string_downcase(str(typ))
            if (not (xa_sb_has_p(s, tpset) is None)):
                return xa_vecn_roles_loop(rem, tpset, lens, xa_avl_put(s, True, vals))
            else:
                return xa_vecn_roles_loop(rem, tpset, lens, vals)
        elif (pairp(typ) and al_truthy(xa_asm_proper_list_p(typ))):
            return xa_vecn_roles_loop(xa_vecn_roles_push(typ, rem), tpset, lens, vals)
        else:
            return xa_vecn_roles_loop(rem, tpset, lens, vals)

# Names the first parameter that plays both roles in one signature, or `nil` when none does.
def xa_vecn_roles_clash(names, vals):
    if (names is None):
        return None
    elif (not (xa_sb_has_p(head(names), vals) is None)):
        return head(names)
    else:
        return xa_vecn_roles_clash(tail(names), vals)

# Collects the declared type annotations of a `def` parameter list, skipping untyped parameters.
def xa_vecn_sig_param_types(ps, acc):
    if (ps is None):
        return acc
    elif (pairp(head(ps)) and al_truthy(xa_asm_proper_list_p(head(ps))) and (xa_list_len(head(ps)) >= 2)):
        return xa_vecn_sig_param_types(tail(ps), cons(cons(nth(1, head(ps)), None), acc))
    else:
        return xa_vecn_sig_param_types(tail(ps), acc)

# Collects the `-> RetType` annotations written in a `def` body so the return type joins the role scan.
def xa_vecn_sig_ret_types(xs, acc):
    if (xs is None):
        return acc
    elif (symbolp(head(xs)) and al_equal(str(head(xs)), "->") and pairp(tail(xs))):
        return xa_vecn_sig_ret_types(tail(tail(xs)), cons(cons(nth(1, xs), None), acc))
    else:
        return xa_vecn_sig_ret_types(tail(xs), acc)

# Rejects a generic signature that uses one declared parameter as BOTH a value type variable and a vector
# length variable: no instantiation could satisfy both roles, so the header is a mistake rather than a
# polymorphic signature. `hi` is the `xa-parse-fn-hdr` record and `args` the whole `def` tail.
def xa_vecn_chk_sig_roles(hi, args):
    tps = nth(2, hi)
    if (tps is None):
        return True
    else:
        tpset = xa_str_list_to_avl(tps, None)
        stk = xa_vecn_sig_ret_types(tail(tail(args)), xa_vecn_sig_param_types(nth(1, args), None))
        rr = xa_vecn_roles_loop(stk, tpset, None, None)
        bad = xa_vecn_roles_clash(xa_avl_keys_stk([head(rr)], None), tail(rr))
        _rw = xa_rec_chk_row_roles(xa_avl_keys_stk([head(rr)], None), head(rr), tail(rr), nth(0, hi))
        if (bad is None):
            return True
        else:
            raise RuntimeError(("Type error in " + (nth(0, hi) + (": parameter " + (bad + " is used both as a vector length and as a value type; use two separate parameters")))))

# Recognizes the generic-unifier term of a length-indexed vector, `("vn" kind elem N)`.
def xa_gtyp_vn_p(tp):
    return (pairp(tp) and al_equal(head(tp), "vn"))

# Constructs the generic-unifier term of a length-indexed vector type.
def xa_gtyp_mk_vn(kind, elem, n):
    return ["vn", kind, elem, n]

# Constructs a length-indexed vector term keeping the `'inf` marker of an INFERRED length (a `*-make`
# call), which constant-index bounds rejection must not treat as a programmer-declared length.
def xa_gtyp_mk_vn_k(kind, elem, n, inf):
    if (inf is None):
        return ["vn", kind, elem, n]
    else:
        return ["vn", kind, elem, n, inf]

# Tests whether a length-indexed vector term's length was inferred from a constructor rather than declared.
def xa_gtyp_vn_inferred_p(tp):
    return al_bool((not (xa_nth_safe(4, tp) is None)))

# Recognizes the FLEXIBLE length term a call site instantiates a generic length parameter to; it is an
# ordinary unification variable, so one substitution carries both value-type and length bindings.
def xa_vecn_len_var_p(l):
    return (pairp(l) and al_equal(head(l), "uv"))

# Recognizes the RIGID length term a generic body checks its own length slots against (a skolemized `N`).
def xa_vecn_len_rigid_p(l):
    return (pairp(l) and al_equal(head(l), "tp"))

# Follows flexible variables inside any length slot (atomic or compound `"lin"`), collapsing
# resolved sums to their canonical form or `nil` on budget overflow.
def xa_vecn_deref_len(l, subst):
    return xa_vlu_deref_len(l, subst)

# Human-readable spelling of a length slot for a diagnostic: counts print as themselves,
# parameters by name, and compound linear lengths in user-facing grammar form.
def xa_vecn_fmt_len(l, subst):
    return xa_vlu_fmt_len(l, subst)

# Resolves a length slot for a reported or stored type: bound variables collapse to their count,
# rigid parameter, or canonical linear slot; budget overflow or unknown `any` returns `nil` to widen.
def xa_vecn_resolve_len(l, subst):
    return xa_vecn_deref_len(l, subst)

# Binds a flexible length variable to `val` in the substitution, the one write length unification makes.
def xa_vecn_bind_len(l, val, subst):
    return xa_avl_put(xa_gtyp_uv_key(nth(1, l)), val, subst)

# Unifies two length slots: equal canonical slots pass, any compound `"lin"` slot records an equation
# in the active call length transaction instead of solving greedily, and atomic flexible variables
# bind as in Wave-T12. Returns `(ok . subst)`.
def xa_vecn_unify_len(l1, l2, subst):
    d1 = xa_vecn_deref_len(l1, subst)
    d2 = xa_vecn_deref_len(l2, subst)
    if ((d1 is None) or (d2 is None)):
        return cons(None, subst)
    elif al_equal(d1, d2):
        return cons(True, subst)
    elif (al_truthy(xa_vlin_p(l1)) or
        al_truthy(xa_vlin_p(l2)) or
        al_truthy(xa_vlin_p(d1)) or
        al_truthy(xa_vlin_p(d2)) or
        (al_truthy(subst) and
            (not (subst.get(" ?vlrec") is None)) and
            (al_truthy(xa_vecn_len_var_p(d1)) or al_truthy(xa_vecn_len_var_p(d2))))):
        if (al_truthy(subst) and (not (subst.get(" ?vltx") is None))):
            return cons(True, xa_vlu_tx_add(d1, d2, subst))
        else:
            return cons(None, subst)
    elif al_truthy(xa_vecn_len_var_p(d1)):
        return cons(True, xa_vecn_bind_len(d1, d2, subst))
    elif al_truthy(xa_vecn_len_var_p(d2)):
        return cons(True, xa_vecn_bind_len(d2, d1, subst))
    else:
        return cons(None, subst)

# Diagnostic for a rejected length pairing, naming the parameter or compound expression when one
# side is symbolic/linear and the two concrete counts otherwise.
def xa_vecn_len_mismatch_msg(l1, l2, subst):
    d1 = xa_vecn_deref_len(l1, subst)
    d2 = xa_vecn_deref_len(l2, subst)
    if (al_truthy(xa_vecn_len_rigid_p(d1)) or
        al_truthy(xa_vecn_len_rigid_p(d2)) or
        al_truthy(xa_vlin_p(d1)) or
        al_truthy(xa_vlin_p(d2))):
        return ("length mismatch: " + (xa_vecn_fmt_len(d2, subst) + (" vs " + xa_vecn_fmt_len(d1, subst))))
    else:
        return ("vector length mismatch: expected " + (xa_vecn_fmt_len(d2, subst) + (", got " + xa_vecn_fmt_len(d1, subst))))

# Extra clause appended to an argument type error when both sides are the same vector kind and only their
# lengths disagree, naming the two lengths (declared parameters by name) so the cause reads as the length
# rather than the element type. Empty for every other pairing.
def xa_vecn_arg_len_note(da, dk, subst):
    if (al_truthy(xa_gtyp_vn_p(da)) and
        al_truthy(xa_gtyp_vn_p(dk)) and
        al_equal(nth(1, da), nth(1, dk)) and
        (head(xa_vecn_unify_len(nth(3, da), nth(3, dk), subst)) is None)):
        return ("; " + xa_vecn_len_mismatch_msg(nth(3, da), nth(3, dk), subst))
    else:
        return ""

# Unifies a length-indexed vector term against its partner, enforcing the one-way widening of the feature:
# `(vec T N)` flows into `(vec T)` / `vec` / an N-element tuple (and a packed `(f64-vec N)` into `f64-vec`),
# an exactly N-element vector literal flows into `(vec T N)`, and every other pairing (reverse widening or a
# mismatched length) is rejected so a length index is never invented or silently dropped. Wave-T12 routes
# the length slots through `xa-vecn-unify-len`, so a symbolic `N` unifies instead of comparing literally.
def xa_gtyp_unify_vn(t1, t2, rem, subst, n):
    if (al_truthy(xa_gtyp_vn_p(t1)) and al_truthy(xa_gtyp_vn_p(t2))):
        if (al_equal(nth(1, t1), nth(1, t2)) is None):
            return cons(None, subst)
        else:
            lr = xa_vecn_unify_len(nth(3, t1), nth(3, t2), subst)
            if (head(lr) is None):
                return cons(None, subst)
            elif al_truthy(xa_gtyp_cov_arg_ok_p(nth(2, t1), nth(2, t2), tail(lr))):
                return xa_gtyp_unify_loop_n(cons(cons(nth(2, t1), nth(2, t2)), rem), tail(lr), n)
            else:
                return cons(None, tail(lr))
    elif al_truthy(xa_gtyp_vn_p(t1)):
        if al_equal(t2, nth(1, t1)):
            if (xa_gtyp_eff_claim_neg_p(nth(2, t1), subst) is None):
                return xa_gtyp_unify_loop_n(rem, subst, n)
            else:
                return cons(None, subst)
        elif (al_equal(nth(1, t1), "vec") and
            pairp(t2) and
            al_equal(head(t2), "g") and
            al_equal(nth(1, t2), "vec") and
            al_equal(xa_list_len(nth(2, t2)), 1)):
            if al_truthy(xa_gtyp_cov_arg_ok_p(nth(2, t1), head(nth(2, t2)), subst)):
                return xa_gtyp_unify_loop_n(cons(cons(nth(2, t1), head(nth(2, t2))), rem), subst, n)
            else:
                return cons(None, subst)
        elif (al_equal(nth(1, t1), "vec") and
            pairp(t2) and
            al_equal(head(t2), "g") and
            al_equal(nth(1, t2), "tuple") and
            al_equal(xa_list_len(nth(2, t2)), xa_vecn_deref_len(nth(3, t1), subst))):
            return xa_gtyp_unify_loop_n(xa_trdyn_push_ms(nth(2, t1), nth(2, t2), rem), subst, n)
        else:
            return cons(None, subst)
    elif (al_equal(nth(1, t2), "vec") is None):
        return cons(None, subst)
    elif (pairp(t1) and
        al_equal(head(t1), "h") and
        al_equal(nth(1, t1), "vec") and
        pairp(xa_nth_safe(2, t1))):
        lr = xa_vecn_unify_len(xa_list_len(xa_nth_safe(2, t1)), nth(3, t2), subst)
        if al_truthy(head(lr)):
            return xa_gtyp_unify_loop_n(
                xa_air_opt_kd_add_ref_aliases(xa_nth_safe(2, t1), nth(2, t2), rem),
                tail(lr),
                n
            )
        else:
            return cons(None, subst)
    elif (pairp(t1) and al_equal(head(t1), "g") and al_equal(nth(1, t1), "tuple")):
        lr = xa_vecn_unify_len(xa_list_len(nth(2, t1)), nth(3, t2), subst)
        if al_truthy(head(lr)):
            return xa_gtyp_unify_loop_n(xa_air_opt_kd_add_ref_aliases(nth(2, t1), nth(2, t2), rem), tail(lr), n)
        else:
            return cons(None, subst)
    elif (pairp(t1) and
        al_equal(head(t1), "g") and
        al_equal(nth(1, t1), "vec") and
        al_equal(xa_list_len(nth(2, t1)), 1) and
        (not (xa_gtyp_vec_lit_len(t1) is None))):
        lr = xa_vecn_unify_len(xa_gtyp_vec_lit_len(t1), nth(3, t2), subst)
        if (head(lr) is None):
            return cons(None, subst)
        elif al_truthy(xa_gtyp_cov_arg_ok_p(head(nth(2, t1)), nth(2, t2), tail(lr))):
            return xa_gtyp_unify_loop_n(cons(cons(head(nth(2, t1)), nth(2, t2)), rem), tail(lr), n)
        else:
            return cons(None, tail(lr))
    else:
        return cons(None, subst)

# Statically known element count of an inferred `(vec ...)` literal term (`'empty` marks the zero-element
# literal), or `nil` when the term carries no literal element list.
def xa_gtyp_vec_lit_len(t0):
    lits = xa_nth_safe(3, t0)
    if pairp(lits):
        return xa_list_len(lits)
    elif al_eq(lits, sym("empty")):
        return 0
    else:
        return None

# Constant index of an indexing call on a DECLARED length-indexed vector; a length merely inferred from a
# `*-make` call yields `nil` so such a call keeps the runtime trap its `xa-try` callers expect.
def xa_gtyp_vecn_decl_idx(t0, args_orig):
    if al_truthy(xa_gtyp_vn_inferred_p(t0)):
        return None
    else:
        return nth(1, args_orig)

# Rejects a compile-time constant index that provably traps on a length-indexed vector, accepting the
# negative-from-the-end form `-N .. -1` exactly as the runtime does. A Wave-T12 symbolic length proves
# nothing statically, so an indexing call on one is left to the runtime bounds check.
def xa_gtyp_chk_vecn_idx(hn, idx, n, state):
    if (numberp(n) and
        (f64p(n) is None) and
        numberp(idx) and
        (f64p(idx) is None) and
        ((idx < (0 - n)) or (idx >= n))):
        raise RuntimeError(("Type error in " + (state[0] + (": index " + (str(idx) + (" out of bounds for " + (hn + (" on a length-" + str(n) + " vector"))))))))
    else:
        return True

# Names the length-indexed vector kind a packed builtin operates on (`"f64-vec-ref"` -> `"f64-vec"`), or
# `nil` when `hn` is not one of the packed `*-ref` / `*-set` / `*-make` operations at that arity.
def xa_gtyp_packed_bi_kind(hn, argc):
    n = al_len(hn)
    if (al_equal(argc, 2) and (n > 4) and al_equal(al_sub(hn, (n - 4), n), "-ref")):
        return xa_gtyp_packed_kind_or_nil(al_sub(hn, 0, (n - 4)))
    elif (al_equal(argc, 3) and (n > 4) and al_equal(al_sub(hn, (n - 4), n), "-set")):
        return xa_gtyp_packed_kind_or_nil(al_sub(hn, 0, (n - 4)))
    elif (al_equal(argc, 2) and (n > 5) and al_equal(al_sub(hn, (n - 5), n), "-make")):
        return xa_gtyp_packed_kind_or_nil(al_sub(hn, 0, (n - 5)))
    else:
        return None

# Returns `k` when it names a packed flat vector kind, else `nil`.
def xa_gtyp_packed_kind_or_nil(k):
    if al_truthy(xa_vecn_packed_kind_p(k)):
        return k
    else:
        return None

# Names the packed vector kind CONSTRUCTED by a 1-argument `*-from-list` builtin, which is the only way
# `f64-vec` values are built, so `(f64-vec N)` stays an inhabitable type rather than a dead annotation.
def xa_gtyp_packed_fromlist_kind(hn, argc):
    n = al_len(hn)
    if (al_equal(argc, 1) and (n > 10) and al_equal(al_sub(hn, (n - 10), n), "-from-list")):
        return xa_gtyp_packed_kind_or_nil(al_sub(hn, 0, (n - 10)))
    else:
        return None

# Names the packed vector kind of a LENGTH-PRESERVING elementwise builtin (`f64-vec-add`, `f64-vec-mul`,
# `f64-vec-scale`, `f32-vec-add`, `f32-vec-scale`, `i32-vec-add`), whose result has exactly the length of
# its first argument; `*-set` keeps its length through `xa-gtyp-eval-packed-vecn`'s 3-argument path.
def xa_gtyp_packed_keeplen_kind(hn, argc):
    if (not al_equal(argc, 2)):
        return None
    elif al_truthy(xa_str_in(hn, "f64-vec-add", "f64-vec-mul", "f64-vec-scale")):
        return "f64-vec"
    elif al_truthy(xa_str_in(hn, "f32-vec-add", "f32-vec-scale")):
        return "f32-vec"
    elif al_equal(hn, "i32-vec-add"):
        return "i32-vec"
    else:
        return None

# Reports whether `hn` at arity `argc` is a packed vector operation whose length-indexed behavior
# `xa-gtyp-eval-packed-vecn` refines (`*-ref` / `*-set` / `*-make`, `*-from-list`, length-preserving ops).
def xa_gtyp_packed_bi_p(hn, argc):
    return (
        al_bool((not (xa_gtyp_packed_bi_kind(hn, argc) is None))) or
        (
            al_bool((not (xa_gtyp_packed_fromlist_kind(hn, argc) is None))) or
            al_bool((not (xa_gtyp_packed_keeplen_kind(hn, argc) is None)))
        )
    )

# Refines a packed vector builtin on a length-indexed receiver: `*-make` and `*-from-list` with a literal
# length infer `(f64-vec N)`, an elementwise op keeps its first argument's length, `*-ref` / `*-set` reject
# a provably out-of-range constant index, and `*-set` keeps the length in its result. Returns `nil` when no
# length index is involved so the generic path applies.
def xa_gtyp_eval_packed_vecn(hn, argc, args_orig, arg_vals, env, state, dyn):
    vk = xa_gtyp_packed_bi_kind(hn, argc)
    if (vk is None):
        return xa_gtyp_eval_packed_vecn_ext(hn, argc, args_orig, arg_vals, env, state, dyn)
    elif al_equal(argc, 2):
        if al_equal(al_sub(hn, (al_len(hn) - 5), al_len(hn)), "-make"):
            dyn1 = xa_gtyp_chk_bi_args(hn, argc, arg_vals, 0, state, dyn)
            nlen = xa_vlu_len_expr(head(args_orig), env, state, head(dyn1))
            if ((not (nlen is None)) and al_truthy(xa_vlin_nonneg_p(nlen, xa_vlu_facts(head(dyn1))))):
                return cons(xa_gtyp_mk_vn_k(vk, xa_vecn_packed_elem(vk), nlen, sym("inf")), dyn1)
            else:
                return cons(vk, dyn1)
        else:
            t0 = xa_gtyp_deref(head(arg_vals), head(dyn))
            if (xa_gtyp_vn_p(t0) is None):
                return None
            else:
                dyn1 = xa_gtyp_chk_bi_args(hn, argc, arg_vals, 0, state, dyn)
                _b = xa_gtyp_chk_vecn_idx(hn, xa_gtyp_vecn_decl_idx(t0, args_orig), nth(3, t0), state)
                return cons(xa_vecn_packed_elem(vk), dyn1)
    else:
        t0 = xa_gtyp_deref(head(arg_vals), head(dyn))
        if (xa_gtyp_vn_p(t0) is None):
            return None
        else:
            dyn1 = xa_gtyp_chk_bi_args(hn, argc, arg_vals, 0, state, dyn)
            _b = xa_gtyp_chk_vecn_idx(hn, xa_gtyp_vecn_decl_idx(t0, args_orig), nth(3, t0), state)
            return cons(t0, dyn1)

# Types `(vec-make n init)` like a vector literal of its fill: `(vec T)` for a fill of type `T`, or `(vec T L)`
# (length marked inferred, like the packed `*-make` builtins) when `n` is a length expression whose
# non-negativity is entailed. A `nil` fill or a zero length leaves the element type unknown.
def xa_gtyp_eval_vec_make(args_orig, arg_vals, env, state, dyn):
    dyn1 = xa_gtyp_chk_bi_args("vec-make", 2, arg_vals, 0, state, dyn)
    er = xa_gtyp_eval_vec_elems(tail(arg_vals), dyn1, state[10])
    vt = head(er)
    et0 = (head(nth(2, vt)) if (pairp(vt) and al_equal(head(vt), "g")) else None)
    nlen = xa_vlu_len_expr(head(args_orig), env, state, head(tail(er)))
    et = (None if (al_equal(et0, "nil") or al_equal(nlen, 0)) else et0)
    if ((not (nlen is None)) and al_truthy(xa_vlin_nonneg_p(nlen, xa_vlu_facts(head(tail(er)))))):
        return cons(xa_gtyp_mk_vn_k("vec", et, nlen, sym("inf")), tail(er))
    else:
        return cons(["g", "vec", [et]], tail(er))

# Length-index refinement of the packed builtins outside the `*-ref` / `*-set` / `*-make` trio: a
# `*-from-list` of a literal list of length `N` infers `(kind N)`, and an elementwise op inherits the
# length index of its first argument. Lengths inferred here stay marked `'inf`, so they type-check as
# `(f64-vec N)` without ever turning a runtime bounds trap into a compile-time rejection.
def xa_gtyp_eval_packed_vecn_ext(hn, argc, args_orig, arg_vals, env, state, dyn):
    fk = xa_gtyp_packed_fromlist_kind(hn, argc)
    if (not (fk is None)):
        nlit = xa_gtyp_lit_list_len(head(args_orig), env, state)
        dyn1 = xa_gtyp_chk_bi_args(hn, argc, arg_vals, 0, state, dyn)
        if ((not (nlit is None)) and al_truthy(xa_vecn_len_ok_p(nlit))):
            return cons(xa_gtyp_mk_vn_k(fk, xa_vecn_packed_elem(fk), nlit, sym("inf")), dyn1)
        else:
            return cons(fk, dyn1)
    else:
        kk = xa_gtyp_packed_keeplen_kind(hn, argc)
        t0 = xa_gtyp_deref(head(arg_vals), head(dyn))
        if ((kk is None) or (xa_gtyp_vn_p(t0) is None) or (al_equal(nth(1, t0), kk) is None)):
            return None
        else:
            dyn1 = xa_gtyp_chk_bi_args(hn, argc, arg_vals, 0, state, dyn)
            return cons(xa_gtyp_mk_vn_k(kk, xa_vecn_packed_elem(kk), nth(3, t0), sym("inf")), dyn1)

# Refreshes a length slot at a call site exactly as the element type is refreshed: a rigid parameter maps
# through the skolem map, a variable through the call's variable map (allocating a fresh variable when new),
# and a compound `"lin"` refreshes every term inside it. Returns `(len uvmap gid)`.
def xa_vecn_fresh_len(l, tmap, uvmap, gid):
    if al_truthy(xa_vlin_p(l)):
        return xa_vlu_fresh_len(l, tmap, uvmap, gid)
    elif (al_truthy(xa_vecn_len_rigid_p(l)) and (not (tmap is None))):
        th = xa_gtyp_lr_get(nth(1, l), tmap)
        return [(l if (th is None) else tail(th)), uvmap, gid]
    elif al_truthy(xa_vecn_len_var_p(l)):
        uk = str(nth(1, l))
        uh = xa_avl_get(uk, uvmap)
        if (not (uh is None)):
            return [tail(uh), uvmap, gid]
        else:
            nv = ["uv", gid]
            return [nv, xa_avl_put(uk, nv, uvmap), (gid + 1)]
    else:
        return [l, uvmap, gid]

# Length term of a RAW surface type for the generic checker: a literal stays its count and a declared
# parameter becomes the term its enclosing signature bound it to, rigid while checking a generic body and
# a fresh variable at each call site, so one substitution carries value-type and length bindings alike.
def xa_vecn_raw_len(pr, rawt, tmap, st0):
    nm = xa_vecn_len_sym_name(nth(2, pr))
    if pairp(nth(2, pr)):
        return xa_vlin_raw_len(nth(2, pr), rawt, tmap, st0)
    elif (nm is None):
        return xa_vecn_check_len(pr, rawt)
    else:
        return xa_vlin_raw_name(nm, rawt, tmap, st0)

# Runtime guard for a length-indexed vector value: its kind predicate, plus an exact-length check only
# when the length is a literal count. A symbolic length has no count until the call, so it is covered by
# the shared-length entry guard of Section 6 instead.
def xa_vecn_guard_and_len(kindg, lenexpr, n):
    if (n is None):
        return kindg
    else:
        return [sym("and"), kindg, [sym("__xa_b_fx="), lenexpr, n]]

# Symbolic length name of a normalized parameter type, or `nil` when the parameter is not a vector whose
# length is a generic parameter. This is the key the shared-length entry guard groups on. A nullable
# `(? (f64-vec N))` normalizes to an `"opt:"`-prefixed descriptor and shares the same length, so the
# prefix is looked through rather than hiding the parameter from the guard.
def xa_vecn_ptype_sym(pt):
    if (stringp(pt) is None):
        return None
    elif ((al_len(pt) > 4) and al_equal(al_sub(pt, 0, 4), "opt:")):
        return xa_vecn_desc_sym_name(al_sub(pt, 4, al_len(pt)))
    else:
        return xa_vecn_desc_sym_name(pt)

# Source-level entry guard asserting that two values sharing one symbolic length are equally long. It is
# emitted with the other parameter guards, so it holds across `-O1`, `-O2`, GC64K, `--no-typecheck` and
# every backend.
def xa_vecn_len_eq_guard(psym, anchor):
    return [sym("__xa_b_fx="), [sym("__xa_b_len"), psym], [sym("__xa_b_len"), anchor]]

# True when a normalized parameter or return type is the nullable `(? ...)` form, whose value may be `nil`
# at run time and therefore has no length to compare.
def xa_vecn_ptype_opt_p(pt):
    return (stringp(pt) and (al_bool((al_len(pt) > 4)) and al_equal(al_sub(pt, 0, 4), "opt:")))

# True when `popt` or any peer of the group is nullable, the case that needs the pairwise form.
def xa_vecn_peers_any_opt_p(popt, peers):
    if (not (popt is None)):
        return True
    elif (peers is None):
        return None
    elif (not (tail(head(peers)) is None)):
        return True
    else:
        return xa_vecn_peers_any_opt_p(None, tail(peers))

# One pairwise length check between two values sharing a symbolic length, skipped at run time for
# whichever side is a nullable `(? ...)` holding `nil`, so `(f v nil)` passes while two present vectors of
# different lengths still trap.
def xa_vecn_len_pair_guard(psym, popt, qsym, qopt):
    eqg = xa_vecn_len_eq_guard(psym, qsym)
    if ((popt is None) and (qopt is None)):
        return eqg
    elif (qopt is None):
        return [sym("or"), [sym("__xa_b_null"), psym], eqg]
    elif (popt is None):
        return [sym("or"), [sym("__xa_b_null"), qsym], eqg]
    else:
        return [sym("or"), [sym("__xa_b_null"), psym], [sym("__xa_b_null"), qsym], eqg]

# Folds a guard list into one expression, keeping a single-element list as the bare guard.
def xa_vecn_conj_list(gs):
    if (gs is None):
        return None
    elif (tail(gs) is None):
        return head(gs)
    else:
        return cons(sym("and"), gs)

# Conjunction of the pairwise checks of `psym` against every peer, which is exactly "all present values of
# the group have the same length" once every parameter of the group carries its own conjunction.
def xa_vecn_len_conj(psym, popt, peers, acc):
    if (peers is None):
        return xa_vecn_conj_list(reverse(acc))
    else:
        return xa_vecn_len_conj(psym, popt, tail(peers), cons(xa_vecn_len_pair_guard(psym, popt, head(head(peers)), tail(head(peers))), acc))

# Length guard of one value against the parameters sharing its symbolic length: the plain equality against
# the leftmost peer when no nullable parameter takes part (the shape every non-nullable signature already
# emitted), and the nil-tolerant pairwise conjunction otherwise.
def xa_vecn_len_guard_of(psym, pt, peers):
    return xa_vecn_len_guard_opt(psym, xa_vecn_ptype_opt_p(pt), peers)

# `xa-vecn-len-guard-of` for a value (a parameter symbol or a pure record field read) whose nullability `popt`
# the caller already knows.
def xa_vecn_len_guard_opt(psym, popt, peers):
    if (peers is None):
        return None
    elif al_truthy(xa_vecn_peers_any_opt_p(popt, peers)):
        return xa_vecn_len_conj(psym, popt, peers, None)
    else:
        return xa_vecn_len_eq_guard(psym, head(head(peers)))

# Symbolic-length occurrences `(expr name nullable)` of one parameter or result: the value itself when its type
# has a symbolic length, then every record field (Wave-T15) with one, read through `__xa_b_map-get`.
def xa_vecn_occs_of(psym, pt):
    nm = xa_vecn_ptype_sym(pt)
    rs = xa_rec_len_occs(psym, pt)
    lin = xa_vlin_ptype_lin(pt)
    if al_truthy(lin):
        return cons([psym, lin, xa_vecn_ptype_opt_p(pt)], rs)
    elif al_truthy(nm):
        return cons([psym, nm, xa_vecn_ptype_opt_p(pt)], rs)
    elif al_truthy(xa_vlin_ptype_union_p(pt)):
        return xa_vlin_union_occs(xa_vlin_ptype_slots(pt), psym, rs)
    else:
        return rs

# Every occurrence of the parameters of a reversed prefix, in source order.
def xa_vecn_prefix_occs(rparams, rptypes, acc):
    if ((rparams is None) or (rptypes is None)):
        return acc
    else:
        return xa_vecn_prefix_occs(tail(rparams), tail(rptypes), xa_append_fast(xa_vecn_occs_of(head(rparams), head(rptypes)), acc))

# Peer cells `(expr . nullable)` of the earlier occurrences sharing name `nm`, in source order, without `self`.
def xa_vecn_occ_peers(occs, nm, self, acc):
    if (occs is None):
        return reverse(acc)
    elif (al_equal(nth(1, head(occs)), nm) and (not al_equal(nth(0, head(occs)), self))):
        return xa_vecn_occ_peers(tail(occs), nm, self, cons(cons(nth(0, head(occs)), nth(2, head(occs))), acc))
    else:
        return xa_vecn_occ_peers(tail(occs), nm, self, acc)

# Conjoined length guards of the occurrences `own` against all earlier occurrences (`prior`, then the earlier
# ones of `own` itself).
def xa_vecn_occs_guards(own, prior, acc):
    if (own is None):
        return xa_vecn_conj_list(reverse(acc))
    else:
        o = head(own)
        g = (
            None
            if al_truthy(xa_vlin_p(nth(1, o)))
            else xa_vecn_len_guard_opt(nth(0, o), nth(2, o), xa_vecn_occ_peers(prior, nth(1, o), nth(0, o), None))
        )
        return xa_vecn_occs_guards(tail(own), xa_append_fast(prior, [o]), (acc if (g is None) else cons(g, acc)))

# Entry length-equality guard for one parameter of a `def`, given the reversed prefix of the parameters
# walked before it, or `nil` when no length of it is symbolic and shared. Record parameters contribute their
# fields' lengths (Wave-T15), nil-tolerant below an optional key.
def xa_vecn_param_len_guard(psym, pt, rparams, rptypes):
    own = xa_vecn_occs_of(psym, pt)
    if (own is None):
        return None
    else:
        return xa_vecn_occs_guards(own, xa_vecn_prefix_occs(rparams, rptypes, None), None)

# Conjoins a parameter's own type guard with its shared-length equality guard, keeping a single `and` so
# the emitted entry block stays one check chain whichever of the two is present.
def xa_vecn_join_guard(g, ge):
    if (ge is None):
        return g
    elif (g is None):
        return ge
    else:
        return [sym("and"), g, ge]

# Parameter types for a closed-world rewrap, with each dropped struct parameter's type replaced by untyped
# `0`. A type carrying a shared symbolic length is never zeroed, whatever the closed-world proof says: the
# proof covers a value's KIND and never its length (`(S tup nil)` and `(O . "f64-vec")` carry no count at
# all), so zeroing it would silently erase that parameter's entry length guard and the anchor every later
# parameter of the same length group compares itself against.
def xa_vecn_cw_drop_types(pts, drops, acc):
    if (pts is None):
        return reverse(acc)
    else:
        return xa_vecn_cw_drop_types(tail(pts), (tail(drops) if pairp(drops) else None), cons(
            (
                0
                if (pairp(drops) and al_truthy(head(drops)) and (xa_vecn_occs_of(sym("x"), head(pts)) is None))
                else head(pts)
            ),
            acc
        ))

# Runtime guard asserting that a symbolic-length return is exactly as long as the parameters anchoring the
# same length name. The declared length of a return such as `-> (f64-vec n)` is a promise every caller
# reads as `n`, and without this check a body may return a vector of any length, which later indexes and
# `-O2` bounds-check elimination then trust. Nil for a literal, unshared or unparameterized length.
def xa_vecn_ret_len_guard(rsym, rtype, params, ptypes):
    own = xa_vecn_occs_of(rsym, rtype)
    if (own is None):
        return None
    else:
        rp = xa_air_l_cmod_rev_param_types(params, ptypes, None, None)
        return xa_vecn_occs_guards(own, xa_vecn_prefix_occs(head(rp), tail(rp), None), None)

# Wraps a definition body in its symbolic-length return check, binding the result once so the body is
# evaluated exactly as before and a failure traps with the same `Runtime type error` every other
# synthesized guard raises.
def xa_vecn_wrap_ret_len(body, rtype, params, ptypes):
    expected = xa_vlin_ret_expected(rtype, params, ptypes)
    g = (
        None
        if al_truthy(expected)
        else xa_vecn_ret_len_guard(sym("__air_ret"), rtype, params, ptypes)
    )
    if al_truthy(expected):
        return xa_vlin_wrap_ret_expected(body, rtype, expected)
    elif (g is None):
        return body
    else:
        return [
            [
                sym("let"),
                [[sym("__air_ret"), xa_air_l_cmod_body_expr(body)]],
                [sym("if"), g, sym("__air_ret"), [sym("__xa_b_error"), "Runtime type error\n"]]
            ]
        ]

# Both return guards of a compiler-module definition in one call site: the struct/ADT/union kind guard the
# AIR lowering synthesizes (`symret`), then the symbolic-length check around it. Keeping them together lets
# the lowering store one wrapped body for the closed-world pass to rebuild from, so no guard is lost when
# closed-world elision rewraps a definition.
def xa_vecn_wrap_ret_guards(body, rtype, symret, params, ptypes, cmod):
    return xa_vlin_wrap_ret_union(
        xa_vecn_wrap_ret_len((body if (symret is None) else xa_air_l_cmod_wrap_ret_guard(body, rtype, cmod)), rtype, params, ptypes),
        rtype,
        params,
        ptypes,
        cmod
    )

