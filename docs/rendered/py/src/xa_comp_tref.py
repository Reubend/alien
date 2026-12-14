# [Alien pure view (python) | 149 fns, 0 structs | 0 effectful]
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

# Tests whether a lowercase effect token is the explicit empty effect set, which the effect normal form drops.
def xa_tref_pure_tok_p(e):
    return al_equal(e, "!pure")

# Lowercase name (without `!`) of a symbol that is a valid effect variable, the def-header classifier's rule:
# not `!pure`, `!unique`, a capability or an FBIP base; nil for anything else.
def xa_tref_evar_name(x):
    if (symbolp(x) and (not (x is None))):
        raw = str(x)
        if ((al_len(raw) < 2) or (al_equal(al_at(raw, 0), 33) is None) or (string_find(raw, "/", 0) >= 0)):
            return None
        else:
            low = string_downcase(al_sub(raw, 1, al_len(raw)))
            if (al_equal(low, "pure") or
                al_equal(low, "unique") or
                al_truthy(xa_cap_name_valid_p(low)) or
                al_truthy(xa_type_fbip_base_p(low))):
                return None
            else:
                return low
    else:
        return None

# Tests whether a datum is an effect token symbol: a capability, `!pure` or an effect variable (never an FBIP base).
def xa_tref_efftok_p(x):
    return (
        symbolp(x) and
        (
            al_bool((not (x is None))) and
            (
                al_bool((not (xa_eff_token_name(x) is None))) and
                al_bool((al_equal(string_downcase(str(x)), "!unique") is None))
            )
        )
    )

# Tests whether every element of a proper list is an effect token or a nested effect list.
def xa_tref_efflist_p(xs):
    if (xs is None):
        return True
    elif (pairp(xs) is None):
        return None
    elif al_truthy(xa_tref_efftok_p(head(xs))):
        return xa_tref_efflist_p(tail(xs))
    elif (pairp(head(xs)) and al_truthy(xa_tref_efflist_p1(head(xs)))):
        return xa_tref_efflist_p(tail(xs))
    else:
        return None

# Indirection keeping `xa-tref-efflist-p` free of non-tail direct self-recursion.
def xa_tref_efflist_p1(xs):
    return xa_tref_efflist_p(xs)

# Tests whether a datum is an effect argument of an impl head or a constraint: an effect token, or a non-empty
# list of them (`(!io !fs)`). A type target never qualifies (uniqueness-annotated types are not effect tokens).
def xa_tref_effarg_p(x):
    if symbolp(x):
        return xa_tref_efftok_p(x)
    elif pairp(x):
        return (xa_tref_efflist_p(x) if al_truthy(xa_asm_proper_list_p(x)) else None)
    else:
        return None

# Splits trailing effect arguments off an application's argument list, returning `(types . effect-args)`.
def xa_tref_split_args(xs):
    return xa_tref_split_args_loop(reverse(xs), None)

# Walk of `xa-tref-split-args` over the reversed list, collecting effect arguments from the end.
def xa_tref_split_args_loop(rxs, effs):
    if (pairp(rxs) and al_truthy(xa_tref_effarg_p(head(rxs)))):
        return xa_tref_split_args_loop(tail(rxs), cons(head(rxs), effs))
    else:
        return cons(reverse(rxs), effs)

# Tests whether string `a` sorts strictly before string `b` by byte value.
def xa_tref_str_lt(a, b):
    return xa_tref_str_lt_loop(a, b, 0, al_len(a), al_len(b))

# Byte walk of `xa-tref-str-lt`.
def xa_tref_str_lt_loop(a, b, i, na, nb):
    if (i >= nb):
        return None
    elif (i >= na):
        return True
    elif (al_at(a, i) < al_at(b, i)):
        return True
    elif (al_at(a, i) > al_at(b, i)):
        return None
    else:
        return xa_tref_str_lt_loop(a, b, (i + 1), na, nb)

# Inserts one string into a sorted, duplicate-free list.
def xa_tref_ins(s, xs, acc):
    if (xs is None):
        return xa_obj_wasm_bs(acc, [s])
    elif al_equal(s, head(xs)):
        return xa_obj_wasm_bs(acc, xs)
    elif al_truthy(xa_tref_str_lt(s, head(xs))):
        return xa_obj_wasm_bs(acc, cons(s, xs))
    else:
        return xa_tref_ins(s, tail(xs), cons(head(xs), acc))

# Normal form of a raw effect clause under the substitution `sigma` (an AVL from `"!e"` to a normal-form set):
# symbols, strings and nested lists are flattened, each variable in `sigma` replaced by its (already normal) set,
# which is never substituted again, `!pure` dropped, duplicates removed and the result sorted. A variable `sigma`
# does not bind stays as its own `"!e"` atom.
def xa_tref_norm(raw, sigma):
    return xa_tref_norm_loop([raw], sigma, None)

# Explicit-stack walk of `xa-tref-norm`.
def xa_tref_norm_loop(stk, sigma, acc):
    if (stk is None):
        return acc
    else:
        x = head(stk)
        rem = tail(stk)
        if (x is None):
            return xa_tref_norm_loop(rem, sigma, acc)
        elif pairp(x):
            return xa_tref_norm_loop(cons(head(x), cons(tail(x), rem)), sigma, acc)
        elif (symbolp(x) or stringp(x)):
            s = string_downcase(str(x))
            h = (None if (sigma is None) else xa_avl_get(s, sigma))
            if al_truthy(xa_tref_pure_tok_p(s)):
                return xa_tref_norm_loop(rem, sigma, acc)
            elif (not (h is None)):
                return xa_tref_norm_loop(rem, sigma, xa_tref_union(tail(h), acc))
            else:
                return xa_tref_norm_loop(rem, sigma, xa_tref_ins(s, acc, None))
        else:
            return xa_tref_norm_loop(rem, sigma, acc)

# Union of two normal-form sets.
def xa_tref_union(as_, bs):
    if (as_ is None):
        return bs
    else:
        return xa_tref_union(tail(as_), xa_tref_ins(head(as_), bs, None))

# Tests whether two normal-form sets are equal.
def xa_tref_set_eq_p(as_, bs):
    return al_equal(format_sexp(as_), format_sexp(bs))

# Display text of a normal-form set for diagnostics: `!pure`, `!fs` or `(!fs !io)`.
def xa_tref_show(set_2):
    if (set_2 is None):
        return "!pure"
    elif (tail(set_2) is None):
        return head(set_2)
    else:
        return ("(" + (xa_trmp_join(set_2, " ", "") + ")"))

# Tests whether a normal-form set satisfies a required set under a variance: subset (covariant), superset
# (contravariant) or equality (invariant).
def xa_tref_var_ok_p(var, eff, req):
    if al_equal(var, "co"):
        return xa_tr_eff_subset_p(eff, req)
    elif al_equal(var, "contra"):
        return xa_tr_eff_subset_p(req, eff)
    else:
        return xa_tref_set_eq_p(eff, req)

# Diagnostic word of a variance string.
def xa_tref_var_word(var):
    if al_equal(var, "co"):
        return "covariant"
    elif al_equal(var, "contra"):
        return "contravariant"
    else:
        return "invariant"

# Effect parameters of a trait header `(T a ... !e ...)` as lowercase `"!e"` strings, validated: an effect
# parameter carries no constraints, is a valid effect variable name and is declared once.
def xa_tref_hdr_eps(xs, disp, seen, acc):
    if (pairp(xs) is None):
        return reverse(acc)
    elif (pairp(head(xs)) and al_truthy(xa_sym_bang_p(head(head(xs))))):
        raise RuntimeError(("Trait error: effect parameter " + (str(head(head(xs))) + (" of trait " + (disp + " cannot carry trait constraints")))))
    elif (xa_sym_bang_p(head(xs)) is None):
        return xa_tref_hdr_eps(tail(xs), disp, seen, acc)
    else:
        nm = xa_tref_evar_name(head(xs))
        s = string_downcase(str(head(xs)))
        if (nm is None):
            raise RuntimeError(("Trait error: invalid effect parameter " + (str(head(xs)) + (" in the header of trait " + disp))))
        elif al_truthy(xa_sb_has_p(s, seen)):
            raise RuntimeError(("Trait error: trait " + (disp + (" declares effect parameter " + (str(head(xs)) + " twice")))))
        else:
            return xa_tref_hdr_eps(tail(xs), disp, xa_avl_put(s, True, seen), cons(s, acc))

# The header of a trait with its effect parameters removed (the type parameter part `xa-trmp-chk-tparams` reads).
def xa_tref_hdr_types(xs, acc):
    if (pairp(xs) is None):
        return reverse(acc)
    elif al_truthy(xa_sym_bang_p(head(xs))):
        return xa_tref_hdr_types(tail(xs), acc)
    elif (pairp(head(xs)) and al_truthy(xa_sym_bang_p(head(head(xs))))):
        return xa_tref_hdr_types(tail(xs), acc)
    else:
        return xa_tref_hdr_types(tail(xs), cons(head(xs), acc))

# Effect parameters `("!e" ...)` of a trait header read from the form alone (declaration-only: Pass A validates
# them with `xa-tref-hdr-eps`), so a unit's interface instantiates them without the trait record.
def xa_tref_hdr_evars(xs, acc):
    if (pairp(xs) is None):
        return reverse(acc)
    elif al_truthy(xa_tref_evar_name(head(xs))):
        return xa_tref_hdr_evars(tail(xs), cons(string_downcase(str(head(xs))), acc))
    else:
        return xa_tref_hdr_evars(tail(xs), acc)

# Tests whether a normalized effect name is acceptable in a method clause: a capability, `!pure` or a declared
# effect parameter of the trait.
def xa_tref_eff_ok_p(e, eps):
    return al_or(
        xa_tref_pure_tok_p(e),
        lambda: al_or(
            xa_str_in_list_p(e, eps),
            lambda: (
                (xa_cap_name_valid_p(al_sub(e, 1, al_len(e))) if al_equal(al_at(e, 0), 33) else None)
                if (al_len(e) > 1)
                else None
            )
        )
    )

# Rule 2: every entry of a method effect clause is a capability, `!pure` or a declared effect parameter.
def xa_tref_chk_clause(effs, eps, mdisp, tdisp):
    if (pairp(effs) is None):
        return True
    elif al_truthy(xa_tref_eff_ok_p(head(effs), eps)):
        return xa_tref_chk_clause(tail(effs), eps, mdisp, tdisp)
    else:
        raise RuntimeError(("Trait error: undeclared effect variable " + (head(effs) + (" in method " + (mdisp + (" of trait " + tdisp))))))

# Rule 3 companion: every effect variable written inside a method signature type (a `fn` effect slot) is a
# declared effect parameter of the trait.
def xa_tref_chk_sig_vars(stk, eps, mdisp, tdisp):
    if (stk is None):
        return True
    elif pairp(head(stk)):
        return xa_tref_chk_sig_vars(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), eps, mdisp, tdisp)
    elif (al_truthy(xa_tref_evar_name(head(stk))) and
        (xa_str_in_list_p(string_downcase(str(head(stk))), eps) is None)):
        raise RuntimeError(("Trait error: undeclared effect variable " + (string_downcase(str(head(stk))) + (" in method " + (mdisp + (" of trait " + tdisp))))))
    else:
        return xa_tref_chk_sig_vars(tail(stk), eps, mdisp, tdisp)

# Polarity walk of rule 5 over `((type . polarity) ...)`: an effect parameter in a `fn` effect slot or a method
# clause is recorded at the current polarity, a `fn` parameter flips it. Returns the AVL `"!e|+"` / `"!e|-"`.
def xa_tref_occ_loop(stk, eps, acc):
    if (stk is None):
        return acc
    else:
        ty = head(head(stk))
        pol = tail(head(stk))
        rem = tail(stk)
        if (ty is None):
            return xa_tref_occ_loop(rem, eps, acc)
        elif (symbolp(ty) or stringp(ty)):
            s = string_downcase(str(ty))
            return xa_tref_occ_loop(rem, eps, (
                xa_avl_put((s + ("|+" if al_truthy(pol) else "|-")), True, acc)
                if al_truthy(xa_str_in_list_p(s, eps))
                else acc
            ))
        elif (pairp(ty) and
            symbolp(head(ty)) and
            al_equal(string_downcase(str(head(ty))), "fn") and
            pairp(tail(ty))):
            return xa_tref_occ_loop(xa_tref_occ_fn(ty, pol, rem), eps, acc)
        elif (pairp(ty) and
            (al_truthy(xa_tref_cov_head_p(head(ty))) or
                al_truthy(xa_tref_strs_p(ty)) or
                al_truthy(xa_tref_efflist_p(ty)))):
            return xa_tref_occ_loop(xa_ffi_push_env_exprs(ty, pol, rem), eps, acc)
        elif pairp(ty):
            return xa_tref_occ_loop(xa_ffi_push_env_exprs(
                tail(ty),
                pol,
                xa_ffi_push_env_exprs(tail(ty), al_bool((not al_truthy(pol))), rem)
            ), eps, acc)
        else:
            return xa_tref_occ_loop(rem, eps, acc)

# Tests whether a list holds only strings (a parsed method effect clause).
def xa_tref_strs_p(xs):
    if (xs is None):
        return True
    elif (pairp(xs) and stringp(head(xs))):
        return xa_tref_strs_p(tail(xs))
    else:
        return None

# Tests whether a type constructor head is a builtin container whose element types are read only (covariant
# positions). Every other applied type, a user struct or data type or a dyn nominal whose own effect parameters
# may be contravariant, counts its arguments at both polarities, so an effect parameter there is invariant.
def xa_tref_cov_head_p(h):
    return (
        (
            xa_str_in(
                string_downcase(str(h)),
                "list",
                "vec",
                "pvec",
                "?",
                "or",
                "tuple",
                "values",
                "map",
                "record",
                "future"
            )
            if (not (h is None))
            else None
        )
        if symbolp(h)
        else None
    )

# Pushes the parts of a `(fn (A ...) R [E])` type: arguments at the flipped polarity, result and effect slot at
# the current one.
def xa_tref_occ_fn(ty, pol, rem):
    args = nth(1, ty)
    tail_2 = tail(tail(ty))
    return xa_ffi_push_env_exprs(
        (args if al_truthy(xa_asm_proper_list_p(args)) else [args]),
        al_bool((not al_truthy(pol))),
        xa_ffi_push_env_exprs(tail_2, pol, rem)
    )

# Seeds the polarity walk with each method: its clause and result positive, its parameters negative.
def xa_tref_occ_seed(recs, acc):
    if (recs is None):
        return acc
    else:
        r = head(recs)
        return xa_tref_occ_seed(tail(recs), cons(
            cons(nth(4, r), True),
            cons(cons(nth(3, r), True), xa_ffi_push_env_exprs(xa_trmp_pair_tys(nth(2, r), None), None, acc))
        ))

# Variance strings of each effect parameter from the polarity table, failing on a parameter no method uses.
def xa_tref_variances(eps, occ, tdisp, acc):
    if (eps is None):
        return reverse(acc)
    else:
        e = head(eps)
        p = xa_sb_has_p((e + "|+"), occ)
        n = xa_sb_has_p((e + "|-"), occ)
        if ((p is None) and (n is None)):
            raise RuntimeError(("Trait error: effect parameter " + (e + (" of trait " + (tdisp + " is not used by any method")))))
        else:
            return xa_tref_variances(tail(eps), occ, tdisp, cons(("inv" if (al_truthy(p) and al_truthy(n)) else ("co" if al_truthy(p) else "contra")), acc))

# Rules 2 to 5 over the parsed method records of one trait: validates every clause and signature effect variable
# and returns the record slot `(eps variances)`, or nil for a trait without effect parameters.
def xa_tref_chk_trait(recs, eps, tdisp):
    _c = xa_tref_chk_recs(recs, eps, tdisp)
    if (eps is None):
        return None
    else:
        return [
            eps,
            xa_tref_variances(eps, xa_tref_occ_loop(xa_tref_occ_seed(recs, None), eps, None), tdisp, None)
        ]

# Clause and signature checks of every method record.
def xa_tref_chk_recs(recs, eps, tdisp):
    if (recs is None):
        return True
    else:
        r = head(recs)
        _c = xa_tref_chk_clause(nth(4, r), eps, nth(1, r), tdisp)
        _s = xa_tref_chk_sig_vars([xa_trmp_pair_tys(nth(2, r), None), nth(3, r)], eps, nth(1, r), tdisp)
        return xa_tref_chk_recs(tail(recs), eps, tdisp)

# Effect slot `(eps variances)` of a trait record, or nil.
def xa_tref_trec_eff(trec):
    return xa_nth_safe(8, trec)

# Effect parameters `("!e" ...)` of a trait record.
def xa_tref_trec_eps(trec):
    s = xa_tref_trec_eff(trec)
    if pairp(s):
        return head(s)
    else:
        return None

# Variances of a trait record's effect parameters, in header order.
def xa_tref_trec_vars(trec):
    s = xa_tref_trec_eff(trec)
    if pairp(s):
        return nth(1, s)
    else:
        return None

# A Wave-T15 trait record extended with its effect slot (slot 7 keeps the seeded defaulted list or nil).
def xa_tref_trec_with_eff(rec, eff):
    if (eff is None):
        return rec
    else:
        return xa_append_fast(rec, ([None, eff] if al_equal(xa_list_len(rec), 7) else [eff]))

# Substitutes the effect variables of `sigma` (an AVL `"!e"` -> normal-form set) inside a type or body: a bare
# variable becomes its rendered set, an effect list mentioning one is re-normalized; quoted data is left alone.
def xa_tref_subst(x, sigma):
    if (sigma is None):
        return x
    elif (x is None):
        return x
    elif symbolp(x):
        h = xa_avl_get(string_downcase(str(x)), sigma)
        if (al_truthy(h) and al_truthy(xa_sym_bang_p(x))):
            return xa_tr_stub_caps(tail(h))
        else:
            return x
    elif pairp(x):
        if (symbolp(head(x)) and
            (not (head(x) is None)) and
            al_equal(string_downcase(str(head(x))), "quote")):
            return x
        elif (al_truthy(xa_asm_proper_list_p(x)) and
            al_truthy(xa_tref_efflist_p(x)) and
            al_truthy(xa_tref_mentions_p(x, sigma))):
            return xa_tr_stub_caps(xa_tref_norm(x, sigma))
        elif (symbolp(head(x)) and
            (not (head(x) is None)) and
            al_equal(string_downcase(str(head(x))), "lambda")):
            return xa_tref_drop_pure_clause(xa_tref_subst_elems(x, sigma, None), None)
        else:
            return xa_tref_subst_elems(x, sigma, None)
    else:
        return x

# Substitutes inside each element of a list (an improper tail is kept as written), so only a whole list in an
# element position is ever read as an effect list, never the tail of an enclosing one.
def xa_tref_subst_elems(xs, sigma, acc):
    if pairp(xs):
        return xa_tref_subst_elems(tail(xs), sigma, cons(xa_tref_subst1(head(xs), sigma), acc))
    else:
        return xa_obj_wasm_bs(acc, xs)

# Tests whether a datum is the `!pure` symbol, which a definition or lambda clause may not spell out.
def xa_tref_pure_sym_p(x):
    return (symbolp(x) and (al_bool((not (x is None))) and al_equal(string_downcase(str(x)), "!pure")))

# Removes a `!pure` clause written right after `-> R` in a lambda form (left there by substituting a pure set).
def xa_tref_drop_pure_clause(xs, acc):
    if (pairp(xs) is None):
        return xa_obj_wasm_bs(acc, xs)
    elif (symbolp(head(xs)) and
        al_equal(str(head(xs)), "->") and
        pairp(tail(xs)) and
        pairp(tail(tail(xs))) and
        al_truthy(xa_tref_pure_sym_p(nth(2, xs)))):
        return xa_obj_wasm_bs(acc, cons(head(xs), cons(nth(1, xs), tail(tail(tail(xs))))))
    else:
        return xa_tref_drop_pure_clause(tail(xs), cons(head(xs), acc))

# Indirection keeping `xa-tref-subst` free of non-tail direct self-recursion.
def xa_tref_subst1(x, sigma):
    return xa_tref_subst(x, sigma)

# Tests whether a flat or nested effect list names a variable bound by `sigma`.
def xa_tref_mentions_p(x, sigma):
    if (x is None):
        return None
    elif pairp(x):
        return al_or(xa_tref_mentions_p1(head(x), sigma), lambda: xa_tref_mentions_p1(tail(x), sigma))
    elif symbolp(x):
        return al_bool((not (xa_avl_get(string_downcase(str(x)), sigma) is None)))
    else:
        return None

# Indirection keeping `xa-tref-mentions-p` free of non-tail direct self-recursion.
def xa_tref_mentions_p1(x, sigma):
    return xa_tref_mentions_p(x, sigma)

# Substitutes `sigma` in the declared types of a parsed parameter list `((name . type) ...)`.
def xa_tref_subst_ps(ps, sigma, acc):
    if (pairp(ps) is None):
        return reverse(acc)
    else:
        return xa_tref_subst_ps(tail(ps), sigma, cons(cons(head(head(ps)), xa_tref_subst(tail(head(ps)), sigma)), acc))

# Replaces element `i` of a list.
def xa_tref_put_nth(xs, i, v, acc):
    if (pairp(xs) is None):
        return reverse(acc)
    elif al_equal(i, 0):
        return xa_obj_wasm_bs(acc, cons(v, tail(xs)))
    else:
        return xa_tref_put_nth(tail(xs), (i - 1), v, cons(head(xs), acc))

# Trait method records instantiated at one impl's effect substitution (rules 8 and 15): parameter and result
# types, the effect clause (in normal form) and a default body all see `sigma`.
def xa_tref_sigma_recs(recs, sigma, acc):
    if (recs is None):
        return reverse(acc)
    else:
        r = head(recs)
        r2 = xa_tref_put_nth(r, 2, xa_tref_subst_ps(nth(2, r), sigma, None), None)
        r3 = xa_tref_put_nth(r2, 3, xa_tref_subst(nth(3, r), sigma), None)
        r4 = xa_tref_put_nth(r3, 4, xa_tref_norm(nth(4, r), sigma), None)
        r7 = (
            r4
            if (xa_nth_safe(7, r) is None)
            else xa_tref_put_nth(r4, 7, xa_tref_subst(nth(7, r), sigma), None)
        )
        return xa_tref_sigma_recs(tail(recs), sigma, cons(r7, acc))

# A `def` tail `(params [-> R] [clause] body ...)` instantiated at `sigma` as `xa-tref-sigma-recs` instantiates a
# method record: parameter and result types substituted, the clause in normal form (a pure one dropped, as a `def`
# may not spell `!pure`) and the body kept as written. A nil `sigma` keeps the tail unchanged.
def xa_tref_sig_tail(tl, sigma):
    if ((sigma is None) or (pairp(tl) is None)):
        return tl
    else:
        sig = xa_split_defun_sig(tail(tl))
        set_2 = (xa_tref_norm(nth(3, sig), sigma) if al_truthy(nth(2, sig)) else None)
        rest = (nth(4, sig) if (set_2 is None) else cons(xa_tr_stub_caps(set_2), nth(4, sig)))
        return cons(
            xa_tref_subst(head(tl), sigma),
            (
                cons(sym("->"), cons(xa_tref_subst(nth(1, sig), sigma), rest))
                if al_truthy(head(sig))
                else rest
            )
        )

# Builds the substitution AVL from parallel lists of effect parameter names and normal-form sets.
def xa_tref_mk_sigma(eps, sets, acc):
    if (eps is None):
        return acc
    else:
        return xa_tref_mk_sigma(tail(eps), (tail(sets) if pairp(sets) else None), xa_avl_put(head(eps), (head(sets) if pairp(sets) else None), acc))

# The trait application of an impl form exactly as written (effect arguments included).
def xa_tref_impl_raw_hdr(f):
    if al_truthy(xa_trmp_pimpl_form_p(f)):
        return nth(2, f)
    elif pairp(tail(f)):
        return nth(1, f)
    else:
        return None

# Strips trailing effect arguments from a trait application `(Trait T ... E ...)`.
def xa_tref_strip_app(h):
    if (pairp(h) and pairp(tail(h))):
        return cons(head(h), head(xa_tref_split_args(tail(h))))
    else:
        return h

# Trailing effect arguments of an impl form's trait application.
def xa_tref_impl_effargs(f):
    h = xa_tref_impl_raw_hdr(f)
    if (pairp(h) and pairp(tail(h))):
        return tail(xa_tref_split_args(tail(h)))
    else:
        return None

# Tests whether a datum is the `:where` keyword.
def xa_tref_where_kw_p(x):
    return (symbolp(x) and (al_bool((not (x is None))) and al_equal(string_downcase(str(x)), ":where")))

# Splits a parameterized impl's parameter list into `(type-params effect-params where-constraints)`, the effect
# parameters as validated lowercase `"!e"` strings.
def xa_tref_pimpl_split(xs, tdisp, tps, eps, seen):
    if (pairp(xs) is None):
        return [reverse(tps), reverse(eps), None]
    elif al_truthy(xa_tref_where_kw_p(head(xs))):
        return [reverse(tps), reverse(eps), tail(xs)]
    elif al_truthy(xa_sym_bang_p(head(xs))):
        nm = xa_tref_evar_name(head(xs))
        s = string_downcase(str(head(xs)))
        if ((nm is None) or al_truthy(xa_sb_has_p(s, seen))):
            raise RuntimeError(("Impl error: invalid effect parameter " + (str(head(xs)) + (" of impl of trait " + tdisp))))
        else:
            return xa_tref_pimpl_split(tail(xs), tdisp, tps, cons(s, eps), xa_avl_put(s, True, seen))
    else:
        return xa_tref_pimpl_split(tail(xs), tdisp, cons(head(xs), tps), eps, seen)

# Normal form of one effect argument, every variable it names checked against the declared effect parameters
# `ieps` (a concrete impl declares none, so any variable fails with the rule 7 message).
def xa_tref_effarg_set(a, ieps, tdisp, tydisp, pimpl):
    set_2 = xa_tref_norm(a, None)
    return xa_tref_chk_set_vars(set_2, set_2, ieps, tdisp, tydisp, pimpl)

# Variable check of `xa-tref-effarg-set`, returning the set.
def xa_tref_chk_set_vars(xs, set_2, ieps, tdisp, tydisp, pimpl):
    if (xs is None):
        return set_2
    elif (al_truthy(xa_tref_eff_ok_p(head(xs), None)) or al_truthy(xa_str_in_list_p(head(xs), ieps))):
        return xa_tref_chk_set_vars(tail(xs), set_2, ieps, tdisp, tydisp, pimpl)
    elif (pimpl is None):
        raise RuntimeError(("Impl error: concrete impl of trait " + (tdisp + (" for " + (tydisp + (" cannot use effect variable " + head(xs)))))))
    else:
        raise RuntimeError(("Impl error: impl of trait " + (tdisp + (" for " + (tydisp + (" uses undeclared effect variable " + head(xs)))))))

# Normal-form sets of a list of effect arguments.
def xa_tref_effarg_sets(as_, ieps, tdisp, tydisp, pimpl, acc):
    if (pairp(as_) is None):
        return reverse(acc)
    else:
        return xa_tref_effarg_sets(tail(as_), ieps, tdisp, tydisp, pimpl, cons(xa_tref_effarg_set(head(as_), ieps, tdisp, tydisp, pimpl), acc))

# Pads a list of sets with pure sets up to length n.
def xa_tref_pad(sets, n, acc):
    if (n <= 0):
        return reverse(acc)
    elif pairp(sets):
        return xa_tref_pad(tail(sets), (n - 1), cons(head(sets), acc))
    else:
        return xa_tref_pad(None, (n - 1), cons(None, acc))

# Parses the `:where` effect constraints of a parameterized impl or a generic header into
# `((trait-low (type ...) (set ...)) ...)`; equality constraints are skipped and every variable a set names
# must be one of `ieps`.
def xa_tref_wcons(cs, ieps, ctxname, ctx, acc):
    if (pairp(cs) is None):
        return reverse(acc)
    elif ((pairp(head(cs)) is None) or
        al_truthy(xa_trmp_eq_con_p(head(cs))) or
        (symbolp(head(head(cs))) is None)):
        return xa_tref_wcons(tail(cs), ieps, ctxname, ctx, acc)
    else:
        c = head(cs)
        tlow = string_downcase(str(head(c)))
        sp = xa_tref_split_args(tail(c))
        trec = xa_trmp_trec(tlow, ctx)
        n = xa_list_len(xa_tref_trec_eps(trec))
        _n = (
            raise_err(("Type error: constraint " + (format_sexp(c) + (" in " + (ctxname + (" gives more effect arguments than trait " + (str(head(c)) + " declares")))))))
            if (xa_list_len(tail(sp)) > n)
            else True
        )
        sets = xa_tref_pad(xa_tref_wc_sets(tail(sp), ieps, c, ctxname, None), n, None)
        return xa_tref_wcons(tail(cs), ieps, ctxname, ctx, cons([tlow, head(sp), sets], acc))

# Normal-form effect arguments of one constraint, variables checked against `ieps`.
def xa_tref_wc_sets(as_, ieps, c, ctxname, acc):
    if (pairp(as_) is None):
        return reverse(acc)
    else:
        set_2 = xa_tref_norm(head(as_), None)
        bad = xa_tref_first_undeclared(set_2, ieps)
        if al_truthy(bad):
            raise RuntimeError(("Type error: undeclared effect variable " + (bad + (" in constraint " + (format_sexp(c) + (" of " + ctxname))))))
        else:
            return xa_tref_wc_sets(tail(as_), ieps, c, ctxname, cons(set_2, acc))

# First entry of a set that is neither a capability nor one of `ieps`, or nil.
def xa_tref_first_undeclared(set_2, ieps):
    if (set_2 is None):
        return None
    elif (al_truthy(xa_tref_eff_ok_p(head(set_2), None)) or
        al_truthy(xa_str_in_list_p(head(set_2), ieps))):
        return xa_tref_first_undeclared(tail(set_2), ieps)
    else:
        return head(set_2)

# Tests whether an effect parameter occurs in the effect position of a parsed constraint list.
def xa_tref_determined_p(e, wcons):
    if (wcons is None):
        return None
    elif al_truthy(xa_tref_in_sets_p(e, nth(2, head(wcons)))):
        return True
    else:
        return xa_tref_determined_p(e, tail(wcons))

# Tests whether a name occurs in any set of a list.
def xa_tref_in_sets_p(e, sets):
    if (sets is None):
        return None
    elif al_truthy(xa_str_in_list_p(e, head(sets))):
        return True
    else:
        return xa_tref_in_sets_p(e, tail(sets))

# Rule 9: every effect parameter of a parameterized impl is determined by one of its `:where` constraints.
def xa_tref_chk_determined(ieps, wcons, tdisp):
    if (ieps is None):
        return True
    elif al_truthy(xa_tref_determined_p(head(ieps), wcons)):
        return xa_tref_chk_determined(tail(ieps), wcons, tdisp)
    else:
        raise RuntimeError(("Impl error: effect parameter " + (head(ieps) + (" of impl of trait " + (tdisp + " is not determined by a :where constraint")))))

# Rule 10: a constraint shorthand `(a Trait)` naming an effect-parameterized trait is rejected.
def xa_tref_chk_shorthand(cps, ctxname, ctx):
    if (cps is None):
        return True
    else:
        _c = xa_tref_chk_short_1(head(head(cps)), tail(head(cps)), ctxname, ctx)
        return xa_tref_chk_shorthand(tail(cps), ctxname, ctx)

# Checks the traits of one shorthand-constrained parameter.
def xa_tref_chk_short_1(v, ts, ctxname, ctx):
    if (ts is None):
        return True
    elif pairp(xa_tref_trec_eps(xa_trmp_trec(string_downcase(str(head(ts))), ctx))):
        tn = str(head(ts))
        raise RuntimeError(("Type error: constraint (" + (v + (" " + (tn + (") in " + (ctxname + (" must give the effect arguments of trait " + (tn + ("; write :where (" + (tn + (" " + (v + " !e)")))))))))))))
    else:
        return xa_tref_chk_short_1(v, tail(ts), ctxname, ctx)

# Adds the traits of every unary `:where` constraint `(Trait v)` to the matching impl variable's bound list, so
# instance selection checks them like shorthand bounds.
def xa_tref_merge_ivars(ivars, wcons, acc):
    if (ivars is None):
        return reverse(acc)
    else:
        v = head(ivars)
        return xa_tref_merge_ivars(tail(ivars), wcons, cons(cons(head(v), xa_append_fast(tail(v), xa_tref_unary_traits(head(v), wcons, None))), acc))

# Trait names of the unary constraints naming one variable.
def xa_tref_unary_traits(v, wcons, acc):
    if (wcons is None):
        return reverse(acc)
    elif ((tail(nth(1, head(wcons))) is None) and
        symbolp(head(nth(1, head(wcons)))) and
        al_equal(string_downcase(str(head(nth(1, head(wcons))))), v)):
        return xa_tref_unary_traits(v, tail(wcons), cons(head(head(wcons)), acc))
    else:
        return xa_tref_unary_traits(v, tail(wcons), acc)

# Effect analysis of one impl: validates its effect arguments, effect parameters and `:where` constraints and
# returns `(sigma sets ieps wcons)`, `sigma` binding the trait's effect parameters to the impl's arguments.
def xa_tref_impl_eff(f, trec, tdisp, tydisp, pimpl, ieps, wcs, ctx):
    teps = xa_tref_trec_eps(trec)
    eargs = xa_tref_impl_effargs(f)
    _k = (
        raise_err(("Impl error: impl of trait " + (tdisp + (" for " + (tydisp + (" gives " + (str(xa_list_len(eargs)) + (" effect arguments, but the trait declares " + (str(xa_list_len(teps)) + " effect parameters")))))))))
        if (xa_list_len(eargs) > xa_list_len(teps))
        else True
    )
    sets = xa_tref_pad(xa_tref_effarg_sets(eargs, ieps, tdisp, tydisp, pimpl, None), xa_list_len(teps), None)
    wcons = xa_tref_wcons(wcs, ieps, ("impl of trait " + tdisp), ctx, None)
    _d = xa_tref_chk_determined(ieps, wcons, tdisp)
    return [xa_tref_mk_sigma(teps, sets, None), sets, ieps, wcons]

# Header symbols a parameterized impl's templates take: its type parameters (shorthand bounds kept), its effect
# parameters and its `:where` tail, so Pass B checks the constraints like any constrained generic.
def xa_tref_pimpl_hps(hps, ieps, wcs):
    return xa_append_fast(
        hps,
        xa_append_fast(xa_mac_strs_to_syms(ieps, None), (cons(sym(":where"), wcs) if pairp(wcs) else None))
    )

# Registers one impl's effect record: `ie:<trait>|<ident>` -> sets for a concrete impl, `pe:<trait>|<comp>` ->
# `(ieps sets wcons)` for a parameterized one; an impl of a trait without effect parameters records nothing.
def xa_tref_reg(tlow, trec, pimpl, ident, comp, ie, ctx):
    if (xa_tref_trec_eps(trec) is None):
        return ctx
    elif al_truthy(pimpl):
        return xa_avl_put(("pe:" + xa_tr_k2(tlow, comp)), [nth(2, ie), nth(1, ie), nth(3, ie)], ctx)
    else:
        return xa_avl_put(("ie:" + xa_tr_k2(tlow, ident)), nth(1, ie), ctx)

# Normal-form effect sets of the instance of a trait at a concrete tuple, one per effect parameter: a concrete
# impl's recorded arguments, a parameterized impl's arguments with its determined parameters bound to the union
# of their constraints' instance effects, and pure sets for an impl with no record (Wave-T11 seeding).
def xa_tref_inst_effs(tlow, tys, ctx, d):
    trec = xa_trmp_trec(tlow, ctx)
    n = xa_list_len(xa_tref_trec_eps(trec))
    ident = xa_trmp_tuple_ident(tys)
    ie = (xa_avl_get(("ie:" + xa_tr_k2(tlow, ident)), ctx) if (al_truthy(ident) and (n > 0)) else None)
    if al_equal(n, 0):
        return None
    elif (not (ie is None)):
        return tail(ie)
    elif ((d > xa_tr_depth_cap()) or
        (al_truthy(ident) and al_truthy(xa_sb_has_p(("i:" + xa_tr_k2(tlow, ident)), ctx)))):
        return xa_tref_pad(None, n, None)
    else:
        return xa_tref_pimpl_effs(tlow, tys, n, ctx, d)

# The parameterized-impl case of `xa-tref-inst-effs`.
def xa_tref_pimpl_effs(tlow, tys, n, ctx, d):
    pm = xa_trmp_match_pimpl(tys, xa_trmp_pp_of(tlow, ctx))
    pe = (
        None
        if (pm is None)
        else xa_avl_get(("pe:" + xa_tr_k2(tlow, xa_trmp_patterns_comp(head(head(pm)), None))), ctx)
    )
    if (pe is None):
        return xa_tref_pad(None, n, None)
    else:
        info = tail(pe)
        sigma = xa_tref_det_sigma(nth(0, info), nth(2, info), tail(pm), ctx, d, None)
        return xa_tref_pad(xa_tref_norm_sets(nth(1, info), sigma, None), n, None)

# Normal forms of a list of sets under a substitution.
def xa_tref_norm_sets(sets, sigma, acc):
    if (sets is None):
        return reverse(acc)
    else:
        return xa_tref_norm_sets(tail(sets), sigma, cons(xa_tref_norm(head(sets), sigma), acc))

# Binds each determined effect parameter to the union, over the constraints naming it, of the constraint
# instance's effects at that position; `env` instantiates the constraints' type arguments.
def xa_tref_det_sigma(eps, wcons, env, ctx, d, acc):
    if (eps is None):
        return acc
    else:
        return xa_tref_det_sigma(tail(eps), wcons, env, ctx, d, xa_avl_put(head(eps), xa_tref_det_union(head(eps), wcons, env, ctx, d, None), acc))

# Union of the instance effects at every constraint position naming one parameter.
def xa_tref_det_union(e, wcons, env, ctx, d, acc):
    if (wcons is None):
        return acc
    else:
        w = head(wcons)
        sets = nth(2, w)
        hit = xa_tref_in_sets_p(e, sets)
        inst = (
            xa_tref_inst_effs1(head(w), xa_tref_subst_tys(nth(1, w), env, None), ctx, (d + 1))
            if al_truthy(hit)
            else None
        )
        return xa_tref_det_union(e, tail(wcons), env, ctx, d, (xa_tref_union_at(e, sets, inst, acc) if al_truthy(hit) else acc))

# Indirection keeping `xa-tref-inst-effs` free of direct self-recursion through the determination walk.
def xa_tref_inst_effs1(tlow, tys, ctx, d):
    return xa_tref_inst_effs(tlow, tys, ctx, d)

# Adds to `acc` the instance set of each position whose constraint set names `e`.
def xa_tref_union_at(e, sets, inst, acc):
    if (sets is None):
        return acc
    elif al_truthy(xa_str_in_list_p(e, head(sets))):
        return xa_tref_union_at(e, tail(sets), (tail(inst) if pairp(inst) else None), xa_tref_union((head(inst) if pairp(inst) else None), acc))
    else:
        return xa_tref_union_at(e, tail(sets), (tail(inst) if pairp(inst) else None), acc)

# Instantiates a list of types at a substitution.
def xa_tref_subst_tys(tys, env, acc):
    if (pairp(tys) is None):
        return reverse(acc)
    else:
        return xa_tref_subst_tys(tail(tys), env, cons(xa_tr_subst_env(head(tys), env), acc))

# `"!e"` strings of a list of bare effect parameter names (`xa-parse-fn-hdr` reports them without the `!`).
def xa_tref_bang_names(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_tref_bang_names(tail(xs), cons(("!" + head(xs)), acc))

# Bare names of the header effect parameters `effenv` does not determine (they stay in a specialized header).
def xa_tref_undet(names, effenv, acc):
    if (names is None):
        return reverse(acc)
    elif al_truthy(xa_sb_has_p(("!" + head(names)), effenv)):
        return xa_tref_undet(tail(names), effenv, acc)
    else:
        return xa_tref_undet(tail(names), effenv, cons(head(names), acc))

# The determined effect parameters of one specialization (rule 13) as an AVL `"!e"` -> set, after checking every
# effect constraint by variance (rule 12) at the specialization's types.
def xa_tref_spec_effenv(econs, eps, tyenv, fname, ctx):
    if (econs is None):
        return None
    else:
        det = xa_tref_det_sigma(xa_tref_det_only(eps, econs, None), econs, tyenv, ctx, 0, None)
        _c = xa_tref_chk_econs(econs, tyenv, det, fname, ctx)
        return det

# The effect parameters of a list that some constraint determines.
def xa_tref_det_only(eps, econs, acc):
    if (eps is None):
        return reverse(acc)
    elif al_truthy(xa_tref_determined_p(head(eps), econs)):
        return xa_tref_det_only(tail(eps), econs, cons(head(eps), acc))
    else:
        return xa_tref_det_only(tail(eps), econs, acc)

# Rule 12 over every effect constraint of a specialization.
def xa_tref_chk_econs(econs, tyenv, det, fname, ctx):
    if (econs is None):
        return True
    else:
        w = head(econs)
        tys = xa_tref_subst_tys(nth(1, w), tyenv, None)
        trec = xa_trmp_trec(head(w), ctx)
        inst = xa_tref_inst_effs(head(w), tys, ctx, 0)
        _c = xa_tref_chk_positions(xa_tref_trec_eps(trec), xa_tref_trec_vars(trec), inst, nth(2, w), det, xa_tr_trait_disp(head(w), ctx), tys, fname)
        return xa_tref_chk_econs(tail(econs), tyenv, det, fname, ctx)

# Variance check of each effect position of one constraint at its instance effects.
def xa_tref_chk_positions(teps, vars, inst, sets, det, tdisp, tys, fname):
    if ((teps is None) or (pairp(sets) is None)):
        return True
    else:
        eff = (head(inst) if pairp(inst) else None)
        req = xa_tref_norm(head(sets), det)
        var = (head(vars) if pairp(vars) else "inv")
        if al_truthy(xa_tref_var_ok_p(var, eff, req)):
            return xa_tref_chk_positions(tail(teps), (tail(vars) if pairp(vars) else None), (tail(inst) if pairp(inst) else None), tail(sets), det, tdisp, tys, fname)
        else:
            raise RuntimeError(xa_ffi_join_strs(
    [
        "Type error: impl ",
        tdisp,
        " for ",
        (xa_tr_ty_show(head(tys)) if (tail(tys) is None) else xa_trmp_tuple_show(tys)),
        " has effects ",
        xa_tref_show(eff),
        " incompatible with ",
        xa_tref_show(req),
        " required by ",
        fname,
        " (",
        xa_tref_var_word(var),
        " effect parameter ",
        head(teps),
        ")"
    ],
    ""
))

# Effect constraints `((trait (type ...) (set ...)) ...)` of a definition header's `:where` tail, the variables
# checked against the header's own effect parameters.
def xa_tref_hdr_econs(hdr, eps, fname, ctx):
    where = (xa_trmp_split_where(tail(hdr)) if pairp(hdr) else None)
    if (where is None):
        return None
    else:
        return xa_tref_wcons(where, xa_tref_bang_names(eps, None), fname, ctx, None)

# One specialization's pieces with the determined effects substituted: `(params ret-spec clause body)`.
def xa_tref_spec_parts(g, effenv):
    return [
        xa_tref_subst(nth(2, g), effenv),
        xa_tref_subst(nth(4, g), effenv),
        xa_tref_subst(nth(6, g), effenv),
        xa_tref_subst_body(nth(7, g), effenv)
    ]

# Substitutes determined effects inside a body's type positions only: lambda headers (parameter types, result
# type and effect clause), `pack-dyn` specs, and typed `let`/`let*`/`par-let`/`bind`/`mv-let` binders.
# Expressions are walked but never rewritten, so a variable that happens to be spelled `!e` keeps its name.
def xa_tref_subst_body(x, sigma):
    if ((sigma is None) or (pairp(x) is None)):
        return x
    elif al_truthy(xa_trdyn_head_p(x, "quote")):
        return x
    elif (al_truthy(xa_trdyn_head_p(x, "pack-dyn")) and
        pairp(tail(x)) and
        al_truthy(xa_asm_proper_list_p(x))):
        return cons(
            head(x),
            cons(xa_tref_subst(nth(1, x), sigma), xa_tref_subst_body_elems(tail(tail(x)), sigma, None))
        )
    elif (al_truthy(xa_trdyn_head_p(x, "lambda")) and
        pairp(tail(x)) and
        al_truthy(xa_asm_proper_list_p(x))):
        body = nth(4, xa_parse_lambda_hdr(tail(x)))
        nh = (xa_list_len(x) - xa_list_len(body))
        return xa_tref_drop_pure_clause(xa_append_fast(
            xa_tref_subst(xa_list_head_n_acc(x, nh, None), sigma),
            xa_tref_subst_body_elems(body, sigma, None)
        ), None)
    elif ((al_truthy(xa_trdyn_head_p(x, "let")) or
            al_truthy(xa_trdyn_head_p(x, "let*")) or
            al_truthy(xa_trdyn_head_p(x, "par-let"))) and
        pairp(tail(x)) and
        al_truthy(xa_asm_proper_list_p(nth(1, x)))):
        return cons(
            head(x),
            cons(
                xa_tref_subst_bnds(nth(1, x), sigma, None),
                xa_tref_subst_body_elems(tail(tail(x)), sigma, None)
            )
        )
    elif ((al_truthy(xa_trdyn_head_p(x, "bind")) or al_truthy(xa_trdyn_head_p(x, "mv-let"))) and
        pairp(tail(x)) and
        al_truthy(xa_asm_proper_list_p(nth(1, x)))):
        return cons(
            head(x),
            cons(
                xa_tref_subst_params(nth(1, x), sigma, None),
                xa_tref_subst_body_elems(tail(tail(x)), sigma, None)
            )
        )
    else:
        return xa_tref_subst_body_elems(x, sigma, None)

# Typed `bind` / `mv-let` parameter entries `(name T ...)` with `T` substituted and refinement predicates walked.
def xa_tref_subst_params(ps, sigma, acc):
    if (pairp(ps) is None):
        return xa_rev_prepend(acc, ps)
    else:
        p = head(ps)
        return xa_tref_subst_params(tail(ps), sigma, cons(
            (
                cons(
                    head(p),
                    cons(xa_tref_subst(nth(1, p), sigma), xa_tref_subst_body_elems(tail(tail(p)), sigma, None))
                )
                if (pairp(p) and pairp(tail(p)))
                else p
            ),
            acc
        ))

# `xa-tref-subst-body` over each element of a list (a dotted tail kept as written).
def xa_tref_subst_body_elems(xs, sigma, acc):
    if pairp(xs):
        return xa_tref_subst_body_elems(tail(xs), sigma, cons(xa_tref_subst_body1(head(xs), sigma), acc))
    else:
        return xa_rev_prepend(acc, xs)

# Indirection keeping `xa-tref-subst-body` free of non-tail direct self-recursion.
def xa_tref_subst_body1(x, sigma):
    return xa_tref_subst_body(x, sigma)

# Typed `let` binders `((name T) init)` with `T` substituted; every init walked as a body.
def xa_tref_subst_bnds(bs, sigma, acc):
    if (pairp(bs) is None):
        return xa_rev_prepend(acc, bs)
    else:
        b = head(bs)
        return xa_tref_subst_bnds(tail(bs), sigma, cons(
            (
                [
                    (
                        [head(head(b)), xa_tref_subst(nth(1, head(b)), sigma)]
                        if (pairp(head(b)) and pairp(tail(head(b))))
                        else head(b)
                    ),
                    xa_tref_subst_body1(nth(1, b), sigma)
                ]
                if (pairp(b) and pairp(tail(b)))
                else b
            ),
            acc
        ))

# Effect sets the in-scope constraint of the current template gives an effect-parameterized trait at a tuple
# (rule 14), or `'none` when no constraint of the template matches it.
def xa_tref_scope_sets(tlow, tuple_2, tps, ctx):
    g = xa_avl_get(("g:" + xa_trmp_cur_fn(tps)), ctx)
    if (g is None):
        return sym("none")
    else:
        keys = xa_trmp_keys(tuple_2, None)
        econs = xa_nth_safe(14, tail(g))
        r = xa_tref_find_econ(tlow, keys, econs)
        if al_eq(r, sym("none")):
            return xa_tref_super_scope(tlow, keys, econs, econs, ctx)
        else:
            return r

# Sets of the first constraint of a list naming `tlow` at the type keys `keys`, or `'none`.
def xa_tref_find_econ(tlow, keys, econs):
    if (econs is None):
        return sym("none")
    elif (al_equal(head(head(econs)), tlow) and al_equal(keys, xa_trmp_keys(nth(1, head(econs)), None))):
        return nth(2, head(econs))
    else:
        return xa_tref_find_econ(tlow, keys, tail(econs))

# Stub of a trait call on an open tuple inside a check copy (rule 14), with the method's effects and signature
# instantiated at the in-scope constraint's effect arguments, as `(form type state)`. The call goes to a generated
# private polymorphic stub function (`xa-tref-stub-fn`), so a callback carrying the template's effect variable is
# an effect-checked argument of a direct call. When no constraint matches, the trait's own variables stay and the
# capability checker rejects them (fail closed).
def xa_tref_stub(tlow, trec, mrec, ptys, rty, args, tuple_2, tps, ctx, st):
    teps = xa_tref_trec_eps(trec)
    sets = (sym("none") if (teps is None) else xa_tref_scope_sets(tlow, tuple_2, tps, ctx))
    if al_eq(sets, sym("none")):
        return [xa_trmp_stub_call(mrec, ptys, rty, args), rty, st]
    else:
        sigma = xa_tref_mk_sigma(teps, sets, None)
        effs = xa_tref_norm(nth(4, mrec), sigma)
        r = xa_tref_stub_fn(tlow, nth(1, mrec), xa_tref_subst(ptys, sigma), xa_tref_subst(rty, sigma), effs, tps, st)
        return [
            xa_tref_wrap_charge(effs, cons(string_to_symbol(head(r)), args)),
            xa_tref_subst(rty, sigma),
            tail(r)
        ]

# Wraps a check-copy call so the copy is charged `effs` (rule 14): a zero-argument typed stub of type
# `(fn () i64 effs)` is called first, so a template that does not declare the instantiated effect variables
# fails the capability check however the wrapped call binds its own effect parameters.
def xa_tref_wrap_charge(effs, form):
    if (effs is None):
        return form
    else:
        fty = [sym("fn"), None, sym("i64"), xa_tr_stub_caps(effs)]
        lam = [sym("lambda"), None, sym("->"), sym("i64"), [sym("error"), "unreachable effect charge"]]
        return [
            sym("progn"),
            [
                sym("let"),
                [[sym("__xat_stub"), [sym("__xa_uniq"), None, lam, [sym("quote"), fty]]]],
                [sym("funcall"), sym("__xat_stub")]
            ],
            form
        ]

# Effects a constrained generic call inside a check copy is charged (rule 14): the callee's declared clause with
# each of its determined effect parameters mapped to the caller's in-scope constraint sets at the call's types;
# parameters no in-scope constraint determines are left to the callee's own call-site binding.
def xa_tref_gen_charge(g, benv, tps, ctx):
    econs = xa_nth_safe(14, g)
    sigma = (None if (econs is None) else xa_tref_gen_sigma(econs, benv, tps, ctx, None))
    if (sigma is None):
        return None
    else:
        return xa_tref_norm(xa_tref_keep_mapped(xa_tref_norm(nth(6, g), None), xa_tref_bang_names(nth(11, g), None), sigma, None), sigma)

# Maps each callee effect parameter a constraint position names alone to the caller's set at that position.
def xa_tref_gen_sigma(econs, benv, tps, ctx, acc):
    if (econs is None):
        return acc
    else:
        w = head(econs)
        tys = xa_tref_subst_tys(nth(1, w), benv, None)
        sets = xa_tref_scope_sets(head(w), tys, tps, ctx)
        return xa_tref_gen_sigma(tail(econs), benv, tps, ctx, (acc if al_eq(sets, sym("none")) else xa_tref_pos_map(nth(2, w), sets, acc)))

# Binds `"!e"` -> caller set for each position whose callee set is exactly one variable.
def xa_tref_pos_map(csets, sets, acc):
    if ((csets is None) or (pairp(sets) is None)):
        return acc
    elif (pairp(head(csets)) and
        (tail(head(csets)) is None) and
        al_truthy(xa_tref_evar_name(string_to_symbol(head(head(csets)))))):
        return xa_tref_pos_map(tail(csets), tail(sets), xa_avl_put(
            head(head(csets)),
            xa_tref_union(head(sets), (lambda h: (tail(h) if al_truthy(h) else None))(xa_avl_get(head(head(csets)), acc))),
            acc
        ))
    else:
        return xa_tref_pos_map(tail(csets), tail(sets), acc)

# Drops the callee's own effect parameters that `sigma` does not map from a set (before substitution, so a
# caller variable spelled like a callee one is never dropped).
def xa_tref_keep_mapped(set_2, ceps, sigma, acc):
    if (set_2 is None):
        return reverse(acc)
    elif (al_truthy(xa_str_in_list_p(head(set_2), ceps)) and (xa_sb_has_p(head(set_2), sigma) is None)):
        return xa_tref_keep_mapped(tail(set_2), ceps, sigma, acc)
    else:
        return xa_tref_keep_mapped(tail(set_2), ceps, sigma, cons(head(set_2), acc))

# The private stub function for one instantiated method signature, built once per signature: header type
# parameters are the template variables the signature mentions, header effect parameters its effect variables,
# and its body never runs (check copies are dead code). Returns `(name . state)`.
def xa_tref_stub_fn(tlow, m, ptys, rty, effs, tps, st):
    key = ("stb:" + format_sexp([tlow, m, ptys, rty, effs]))
    hit = xa_avl_get(key, nth(0, st))
    if al_truthy(hit):
        return cons(tail(hit), st)
    else:
        old = xa_avl_get(" ?dynths", nth(0, st))
        name = ("__xat_stub_" + (xa_tr_zenc(tlow) + ("_" + (xa_tr_zenc(xa_tr_base_name(m)) + ("_" + str(xa_list_len((None if (old is None) else tail(old)))))))))
        tvs = xa_tref_open_syms([ptys, rty], tps, None)
        evs = xa_tref_evar_syms([ptys, rty, effs], None)
        hdr = (
            string_to_symbol(name)
            if ((tvs is None) and (evs is None))
            else cons(string_to_symbol(name), xa_append_fast(tvs, evs))
        )
        body = [[sym("error"), ("unreachable trait method stub " + m)]]
        tail_2 = (body if (effs is None) else cons(xa_tr_stub_caps(effs), body))
        f = cons(
            sym("defun-local"),
            cons(hdr, cons(xa_tr_stub_params(ptys, 0, None), cons(sym("->"), cons(rty, tail_2))))
        )
        s0 = xa_avl_put(key, name, nth(0, st))
        return cons(
            name,
            [
                xa_avl_put(" ?dynths", cons(f, (None if (old is None) else tail(old))), s0),
                nth(1, st),
                nth(2, st)
            ]
        )

# Template type-variable symbols (keys of the abstract mode map) a type list mentions, in first-seen order.
def xa_tref_open_syms(stk, tps, acc):
    if (stk is None):
        return reverse(acc)
    elif pairp(head(stk)):
        return xa_tref_open_syms(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), tps, acc)
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        (xa_sym_bang_p(head(stk)) is None) and
        al_truthy(xa_sb_has_p(string_downcase(str(head(stk))), tps)) and
        (xa_str_in_list_p(string_downcase(str(head(stk))), xa_tref_sym_names(acc, None)) is None)):
        return xa_tref_open_syms(tail(stk), tps, cons(string_to_symbol(string_downcase(str(head(stk)))), acc))
    else:
        return xa_tref_open_syms(tail(stk), tps, acc)

# Lowercase names of a symbol list.
def xa_tref_sym_names(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_tref_sym_names(tail(xs), cons(string_downcase(str(head(xs))), acc))

# Effect-variable symbols (`!e`, as symbols or strings) a list of types and sets mentions, without repeats.
def xa_tref_evar_syms(stk, acc):
    if (stk is None):
        return reverse(acc)
    elif pairp(head(stk)):
        return xa_tref_evar_syms(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), acc)
    elif ((symbolp(head(stk)) or stringp(head(stk))) and
        (not (head(stk) is None)) and
        al_truthy(xa_tref_evar_name(string_to_symbol(str(head(stk))))) and
        (xa_str_in_list_p(string_downcase(str(head(stk))), xa_tref_sym_names(acc, None)) is None)):
        return xa_tref_evar_syms(tail(stk), cons(string_to_symbol(string_downcase(str(head(stk)))), acc))
    else:
        return xa_tref_evar_syms(tail(stk), acc)

# Optional 9th element of a trait's `__xa_trait_meta2` record: `(:eff ("!e" ...) ("co" ...))`, nil without effects.
def xa_tref_meta2_trait_slot(trec):
    s = xa_tref_trec_eff(trec)
    if pairp(s):
        return [[sym(":eff"), head(s), nth(1, s)]]
    else:
        return None

# Constraint entries `("<trait>" "<tyarg>" ... (set ...) ...)` of a `:where` tail for an impl's meta2 record.
def xa_tref_meta_wcons(cs, acc):
    if (pairp(cs) is None):
        return reverse(acc)
    elif ((pairp(head(cs)) is None) or
        al_truthy(xa_trmp_eq_con_p(head(cs))) or
        (symbolp(head(head(cs))) is None)):
        return xa_tref_meta_wcons(tail(cs), acc)
    else:
        sp = xa_tref_split_args(tail(head(cs)))
        return xa_tref_meta_wcons(tail(cs), cons(
            cons(
                string_downcase(str(head(head(cs)))),
                xa_append_fast(xa_tref_meta_tyargs(head(sp), None), xa_tref_meta_sets(tail(sp), None))
            ),
            acc
        ))

# Lowercase strings of constraint type arguments.
def xa_tref_meta_tyargs(tys, acc):
    if (pairp(tys) is None):
        return reverse(acc)
    else:
        return xa_tref_meta_tyargs(tail(tys), cons(
            (
                string_downcase(str(head(tys)))
                if symbolp(head(tys))
                else string_downcase(format_sexp(head(tys)))
            ),
            acc
        ))

# Normal-form sets of raw effect arguments (declaration-only: no validation, that is Pass A's job).
def xa_tref_meta_sets(as_, acc):
    if (pairp(as_) is None):
        return reverse(acc)
    else:
        return xa_tref_meta_sets(tail(as_), cons(xa_tref_norm(head(as_), None), acc))

# Optional 7th element of an impl's `__xa_impl_meta2` record, read from the impl form alone:
# `(:eff ("!e" ...) (set ...) (constraint ...))` when the impl declares an effect parameter or writes an effect
# argument, else nil.
def xa_tref_meta2_impl_slot(f):
    pimpl = xa_trmp_pimpl_form_p(f)
    ps = (xa_tref_pimpl_split_raw(nth(1, f), None, None) if al_truthy(pimpl) else [None, None, None])
    eargs = xa_tref_impl_effargs(f)
    if ((nth(1, ps) is None) and (eargs is None)):
        return None
    else:
        return [[sym(":eff"), nth(1, ps), xa_tref_meta_sets(eargs, None), xa_tref_meta_wcons(nth(2, ps), None)]]

# Declaration-only split of a parameterized impl's parameter list into `(type-params effect-params where-tail)`.
def xa_tref_pimpl_split_raw(xs, tps, eps):
    if (pairp(xs) is None):
        return [reverse(tps), reverse(eps), None]
    elif al_truthy(xa_tref_where_kw_p(head(xs))):
        return [reverse(tps), reverse(eps), tail(xs)]
    elif al_truthy(xa_sym_bang_p(head(xs))):
        return xa_tref_pimpl_split_raw(tail(xs), tps, cons(string_downcase(str(head(xs))), eps))
    else:
        return xa_tref_pimpl_split_raw(tail(xs), cons(head(xs), tps), eps)

# Type-parameter part of a parameterized impl's parameter list (for slot 4 of its meta2 record).
def xa_tref_pimpl_tparams(xs):
    return head(xa_tref_pimpl_split_raw(xs, None, None))

# Tests whether interface records need the `(__xa_xif_feat "t18")` marker: a meta2 record carrying an effect slot.
def xa_tref_xif_t18_p(ms):
    if (pairp(ms) is None):
        return None
    elif al_truthy(xa_tref_meta_eff_p(head(ms))):
        return True
    else:
        return xa_tref_xif_t18_p(tail(ms))

# Tests whether one interface record is a meta2 record with its Wave-T18 effect slot.
def xa_tref_meta_eff_p(m):
    return (
        pairp(m) and
        (
            symbolp(head(m)) and
            (
                al_bool((not (head(m) is None))) and
                (
                    (al_equal(string_downcase(str(head(m))), "__xa_trait_meta2") and al_equal(xa_list_len(m), 9)) or
                    (al_equal(string_downcase(str(head(m))), "__xa_impl_meta2") and al_equal(xa_list_len(m), 7))
                )
            )
        )
    )

# Tests whether a datum is the `:eff` keyword heading an effect slot.
def xa_tref_eff_kw_p(x):
    return (symbolp(x) and (al_bool((not (x is None))) and al_equal(string_downcase(str(x)), ":eff")))

# Tests whether a string is a published effect parameter `"!name"` with a valid effect variable name.
def xa_tref_meta_ep_p(s):
    return (stringp(s) and al_bool((not (xa_tref_evar_name(string_to_symbol(s)) is None))))

# Tests whether every element of a list satisfies `xa-tref-meta-ep-p`, without repeats.
def xa_tref_meta_eps_p(xs, seen):
    if (xs is None):
        return True
    elif (pairp(xs) is None):
        return None
    elif (al_truthy(xa_tref_meta_ep_p(head(xs))) and (xa_sb_has_p(head(xs), seen) is None)):
        return xa_tref_meta_eps_p(tail(xs), xa_avl_put(head(xs), True, seen))
    else:
        return None

# Tests whether a list of variance strings is well formed and as long as the parameter list.
def xa_tref_meta_vars_p(vs, eps):
    if ((vs is None) and (eps is None)):
        return True
    elif ((pairp(vs) is None) or (pairp(eps) is None)):
        return None
    elif al_truthy(xa_str_in(head(vs), "co", "contra", "inv")):
        return xa_tref_meta_vars_p(tail(vs), tail(eps))
    else:
        return None

# Validates the 9th element of a `__xa_trait_meta2` record and every method effect entry against it.
def xa_tref_valid_trait_slot_p(m):
    if al_equal(xa_list_len(m), 8):
        return xa_tref_valid_meth_effs_p(nth(4, m), None)
    else:
        s = nth(8, m)
        return (
            (
                (
                    (
                        (
                            (
                                (
                                    xa_tref_valid_meth_effs_p(nth(4, m), nth(1, s))
                                    if al_truthy(xa_tref_meta_vars_p(nth(2, s), nth(1, s)))
                                    else None
                                )
                                if al_truthy(xa_tref_meta_eps_p(nth(1, s), None))
                                else None
                            )
                            if pairp(nth(1, s))
                            else None
                        )
                        if al_truthy(xa_tref_eff_kw_p(head(s)))
                        else None
                    )
                    if al_equal(xa_list_len(s), 3)
                    else None
                )
                if al_truthy(xa_asm_proper_list_p(s))
                else None
            )
            if pairp(s)
            else None
        )

# Tests whether every method tuple's effect list holds only capabilities, `"!pure"` and declared parameters.
def xa_tref_valid_meth_effs_p(ms, eps):
    if (pairp(ms) is None):
        return True
    elif (pairp(head(ms)) and al_truthy(xa_tref_set_ok_p(xa_nth_safe(3, head(ms)), eps))):
        return xa_tref_valid_meth_effs_p(tail(ms), eps)
    else:
        return None

# Tests whether a list of strings holds only capabilities, `"!pure"` and listed parameters.
def xa_tref_set_ok_p(xs, eps):
    if (xs is None):
        return True
    elif (pairp(xs) is None):
        return None
    elif (stringp(head(xs)) and
        al_equal(head(xs), string_downcase(head(xs))) and
        al_truthy(xa_tref_eff_ok_p(head(xs), eps))):
        return xa_tref_set_ok_p(tail(xs), eps)
    else:
        return None

# Tests whether one published effect argument is a capability list (listed parameters allowed) or a listed
# parameter string.
def xa_tref_meta_earg_p(e, eps):
    if stringp(e):
        return xa_str_in_list_p(e, eps)
    else:
        return (
            (
                (xa_tref_set_eq_p(e, xa_tref_norm(e, None)) if (xa_str_in_list_p("!pure", e) is None) else None)
                if al_truthy(xa_tref_set_ok_p(e, eps))
                else None
            )
            if al_truthy(xa_asm_proper_list_p(e))
            else None
        )

# Tests whether every published effect argument of a list is well formed.
def xa_tref_meta_eargs_p(es, eps):
    if (es is None):
        return True
    elif (pairp(es) is None):
        return None
    elif al_truthy(xa_tref_meta_earg_p(head(es), eps)):
        return xa_tref_meta_eargs_p(tail(es), eps)
    else:
        return None

# Tests whether one published constraint names a trait, then type-variable strings of slot 4, then effect args.
def xa_tref_meta_wcon_p(c, eps, ivs):
    return (
        (
            (
                (
                    (
                        xa_tref_meta_wcon_args_p(tail(c), eps, ivs, None)
                        if al_truthy(xa_tref_meta_tyarg_p(nth(1, c), ivs))
                        else None
                    )
                    if pairp(tail(c))
                    else None
                )
                if al_truthy(xa_trmp_meta_name_p(head(c)))
                else None
            )
            if al_truthy(xa_asm_proper_list_p(c))
            else None
        )
        if pairp(c)
        else None
    )

# Tests whether a published constraint type argument is a slot-4 type variable name or a printed compound type
# over them (a `"(ctor ...)"` string).
def xa_tref_meta_tyarg_p(x, ivs):
    return (
        (
            (
                al_or(xa_str_in_list_p(x, ivs), lambda: al_equal(al_at(x, 0), 40))
                if al_equal(x, string_downcase(x))
                else None
            )
            if (al_len(x) > 0)
            else None
        )
        if stringp(x)
        else None
    )

# Argument walk of `xa-tref-meta-wcon-p`: type arguments (slot-4 variables) then, once one effect argument is
# seen, only effect arguments.
def xa_tref_meta_wcon_args_p(xs, eps, ivs, in_effs):
    if (xs is None):
        return True
    elif ((in_effs is None) and al_truthy(xa_tref_meta_tyarg_p(head(xs), ivs))):
        return xa_tref_meta_wcon_args_p(tail(xs), eps, ivs, None)
    elif al_truthy(xa_tref_meta_earg_p(head(xs), eps)):
        return xa_tref_meta_wcon_args_p(tail(xs), eps, ivs, True)
    else:
        return None

# Tests whether every listed effect parameter occurs in the effect position of at least one constraint.
def xa_tref_meta_det_p(eps, cs):
    if (eps is None):
        return True
    elif al_truthy(xa_tref_meta_named_p(head(eps), cs)):
        return xa_tref_meta_det_p(tail(eps), cs)
    else:
        return None

# Tests whether some constraint's effect argument names a parameter.
def xa_tref_meta_named_p(e, cs):
    if (cs is None):
        return None
    elif al_truthy(xa_tref_meta_arg_names_p(e, tail(head(cs)))):
        return True
    else:
        return xa_tref_meta_named_p(e, tail(cs))

# Tests whether one constraint's argument list names a parameter in an effect argument.
def xa_tref_meta_arg_names_p(e, xs):
    if (xs is None):
        return None
    elif (stringp(head(xs)) and al_equal(head(xs), e)):
        return True
    elif (pairp(head(xs)) and al_truthy(xa_str_in_list_p(e, head(xs)))):
        return True
    else:
        return xa_tref_meta_arg_names_p(e, tail(xs))

# Validates the optional 7th element of a `__xa_impl_meta2` record (slot 4 type variables `ivs`).
def xa_tref_valid_impl_slot_p(m, ivs):
    if al_equal(xa_list_len(m), 6):
        return True
    else:
        s = nth(6, m)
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
                                                (
                                                    (
                                                        xa_tref_meta_det_p(nth(1, s), nth(3, s))
                                                        if al_truthy(xa_tref_meta_wcons_p(nth(3, s), nth(1, s), ivs))
                                                        else None
                                                    )
                                                    if al_truthy(xa_asm_proper_list_p(nth(3, s)))
                                                    else None
                                                )
                                                if al_truthy(xa_tref_meta_eargs_p(nth(2, s), nth(1, s)))
                                                else None
                                            )
                                            if al_truthy(xa_asm_proper_list_p(nth(2, s)))
                                            else None
                                        )
                                        if (pairp(nth(1, s)) or pairp(nth(2, s)))
                                        else None
                                    )
                                    if (xa_tref_any_in_p(nth(1, s), ivs) is None)
                                    else None
                                )
                                if al_truthy(xa_tref_meta_eps_p(nth(1, s), None))
                                else None
                            )
                            if al_truthy(xa_asm_proper_list_p(nth(1, s)))
                            else None
                        )
                        if al_truthy(xa_tref_eff_kw_p(head(s)))
                        else None
                    )
                    if al_equal(xa_list_len(s), 4)
                    else None
                )
                if al_truthy(xa_asm_proper_list_p(s))
                else None
            )
            if pairp(s)
            else None
        )

# Tests whether every published constraint of a list is well formed.
def xa_tref_meta_wcons_p(cs, eps, ivs):
    if (cs is None):
        return True
    elif (pairp(cs) is None):
        return None
    elif al_truthy(xa_tref_meta_wcon_p(head(cs), eps, ivs)):
        return xa_tref_meta_wcons_p(tail(cs), eps, ivs)
    else:
        return None

# Tests whether any string of a list is in another.
def xa_tref_any_in_p(xs, ys):
    if (xs is None):
        return None
    elif al_truthy(xa_str_in_list_p(head(xs), ys)):
        return True
    else:
        return xa_tref_any_in_p(tail(xs), ys)

# Tests whether slot 4 of an impl record names no effect parameter and no keyword.
def xa_tref_ivars_clean_p(es):
    if (pairp(es) is None):
        return True
    elif (pairp(head(es)) and
        stringp(head(head(es))) and
        (al_len(head(head(es))) > 0) and
        (al_equal(al_at(head(head(es)), 0), 33) is None) and
        (al_equal(al_at(head(head(es)), 0), 58) is None)):
        return xa_tref_ivars_clean_p(tail(es))
    else:
        return None

# Normal-form set of one published effect argument.
def xa_tref_unpub_set(e):
    if stringp(e):
        return [e]
    else:
        return xa_tref_norm(e, None)

# Normal-form sets of published effect arguments.
def xa_tref_unpub_sets(es, acc):
    if (pairp(es) is None):
        return reverse(acc)
    else:
        return xa_tref_unpub_sets(tail(es), cons(xa_tref_unpub_set(head(es)), acc))

# Internal constraint `(trait (type-sym ...) (set ...))` of a published one.
def xa_tref_unpub_wcon(c):
    return xa_tref_unpub_wcon_loop(tail(c), head(c), None, None)

# Argument walk of `xa-tref-unpub-wcon`.
def xa_tref_unpub_wcon_loop(xs, tlow, tys, sets):
    if (xs is None):
        return [tlow, reverse(tys), reverse(sets)]
    elif (stringp(head(xs)) and al_equal(al_at(head(xs), 0), 40)):
        return xa_tref_unpub_wcon_loop(tail(xs), tlow, cons(xa_tref_read_type(head(xs)), tys), sets)
    elif (stringp(head(xs)) and (al_equal(al_at(head(xs), 0), 33) is None)):
        return xa_tref_unpub_wcon_loop(tail(xs), tlow, cons(string_to_symbol(head(xs)), tys), sets)
    else:
        return xa_tref_unpub_wcon_loop(tail(xs), tlow, tys, cons(xa_tref_unpub_set(head(xs)), sets))

# Internal constraints of a published constraint list.
def xa_tref_unpub_wcons(cs, acc):
    if (pairp(cs) is None):
        return reverse(acc)
    else:
        return xa_tref_unpub_wcons(tail(cs), cons(xa_tref_unpub_wcon(head(cs)), acc))

# Seeds a sibling impl's effect record from its meta2 slot 6 (absent: every effect parameter pure).
def xa_tref_seed_impl(f, tlow, trec, pats, tys, ctx):
    s = xa_nth_safe(6, f)
    n = xa_list_len(xa_tref_trec_eps(trec))
    if ((pairp(s) is None) or al_equal(n, 0)):
        return ctx
    elif pairp(nth(4, f)):
        return xa_avl_put(
            ("pe:" + xa_tr_k2(tlow, xa_trmp_patterns_comp(pats, None))),
            [
                nth(1, s),
                xa_tref_pad(xa_tref_unpub_sets(nth(2, s), None), n, None),
                xa_tref_unpub_wcons(nth(3, s), None)
            ],
            ctx
        )
    else:
        return xa_avl_put(
            ("ie:" + xa_tr_k2(tlow, xa_trmp_tuple_ident(tys))),
            xa_tref_pad(xa_tref_unpub_sets(nth(2, s), None), n, None),
            ctx
        )

# Reads a published compound constraint type argument back into a type datum (nil when it does not parse).
def xa_tref_read_type(s):
    fs = xa_std_parse_lisp(s)
    if pairp(fs):
        return head(fs)
    else:
        return None

# Interface-wide Wave-T18 marker rule: interface items carrying a 9-element `__xa_trait_meta2` or 7-element
# `__xa_impl_meta2` record must also carry `(__xa_xif_feat "t18")` (a pre-Wave-T18 producer never writes one).
def xa_tref_chk_items_t18(items, need, have):
    if (pairp(items) is None):
        if (al_truthy(need) and (have is None)):
            raise RuntimeError("Malformed XAO interface meta item")
        else:
            return True
    else:
        it = head(items)
        m = (nth(1, it) if (al_truthy(xa_xif_item_kind_p(it, "xif-meta")) and pairp(tail(it))) else None)
        return xa_tref_chk_items_t18(tail(items), (need if al_truthy(need) else xa_tref_meta_eff_p(m)), (
            have
            if al_truthy(have)
            else (al_equal(tail(m), ["t18"]) if al_truthy(xa_trdyn_head_p(m, "__xa_xif_feat")) else None)
        ))

# Effect arguments a trait's `:super` entries pass, `((super-low E ...) ...)` (entries without any omitted): each
# argument is a capability set or one of the declaring trait's effect parameters, at most the supertrait's own
# effect parameter count. A missing trailing argument is `!pure`.
def xa_tref_super_effs(es, eps, disp, ctx, acc):
    if (pairp(es) is None):
        return reverse(acc)
    else:
        e = head(es)
        effs = (tail(xa_tref_split_args(tail(e))) if (pairp(e) and pairp(tail(e))) else None)
        if (effs is None):
            return xa_tref_super_effs(tail(es), eps, disp, ctx, acc)
        else:
            slow = string_downcase(str(head(e)))
            srec = xa_trmp_trec(slow, ctx)
            _n = (
                raise_err(xa_ffi_join_strs(
                    [
                        "Trait error: supertrait ",
                        slow,
                        " of trait ",
                        string_downcase(disp),
                        " gives more effect arguments than trait ",
                        slow,
                        " declares"
                    ],
                    ""
                ))
                if (xa_list_len(effs) > xa_list_len(xa_tref_trec_eps(srec)))
                else True
            )
            _v = xa_tref_chk_super_args(effs, eps, disp)
            return xa_tref_super_effs(tail(es), eps, disp, ctx, cons(cons(slow, effs), acc))

# Fails unless every supertrait effect argument names only capabilities and the declaring trait's parameters.
def xa_tref_chk_super_args(effs, eps, disp):
    if (effs is None):
        return True
    elif (xa_tref_effarg_p(head(effs)) is None):
        raise RuntimeError(("Trait error: malformed supertrait effect argument in trait " + string_downcase(disp)))
    elif (xa_tref_eff_ok_all_p((head(effs) if pairp(head(effs)) else [head(effs)]), eps) is None):
        raise RuntimeError(("Trait error: supertrait effect argument names an undeclared effect variable in trait " + string_downcase(disp)))
    else:
        return xa_tref_chk_super_args(tail(effs), eps, disp)

# Tests whether every token of an effect list is a capability, `!pure` or one of `eps`.
def xa_tref_eff_ok_all_p(xs, eps):
    if (xs is None):
        return True
    elif al_truthy(xa_tref_eff_ok_p(string_downcase(str(head(xs))), eps)):
        return xa_tref_eff_ok_all_p(tail(xs), eps)
    else:
        return None

# The trait effect slot `(eps variances)` extended with its supertrait effect arguments: a parameter passed to
# a supertrait becomes invariant (its variance there is the supertrait's, composed conservatively).
def xa_tref_with_super_effs(eff, seffs):
    if ((eff is None) or (seffs is None)):
        return eff
    else:
        return [head(eff), xa_tref_inv_mapped(head(eff), nth(1, eff), seffs, None), seffs]

# Variances with every parameter a supertrait entry mentions set to `inv`.
def xa_tref_inv_mapped(eps, vars, seffs, acc):
    if ((eps is None) or (vars is None)):
        return reverse(acc)
    else:
        return xa_tref_inv_mapped(tail(eps), tail(vars), seffs, cons(
            (
                "inv"
                if al_truthy(xa_tref_seffs_mention_p(seffs, string_downcase(str(head(eps)))))
                else head(vars)
            ),
            acc
        ))

# Tests whether any supertrait effect argument mentions one parameter name.
def xa_tref_seffs_mention_p(seffs, nm):
    if (seffs is None):
        return None
    elif al_truthy(xa_tref_mentions_name_p(tail(head(seffs)), nm)):
        return True
    else:
        return xa_tref_seffs_mention_p(tail(seffs), nm)

# Tests whether a datum mentions a bang symbol or string spelled `nm`.
def xa_tref_mentions_name_p(x, nm):
    return xa_str_in_list_p(nm, xa_tref_evar_syms([x], None))

# Supertrait effect arguments a trait record carries, `((super-low E ...) ...)`.
def xa_tref_trec_seffs(trec):
    s = xa_tref_trec_eff(trec)
    if (pairp(s) and pairp(tail(s))):
        return xa_nth_safe(2, s)
    else:
        return None

# Sets of a supertrait `tlow` at `keys` derived from an in-scope constraint on one of its subtraits (rule 15): the
# subtrait's constraint sets substituted into the effect arguments its `:super` entry passes; `'none` when no
# in-scope constraint reaches it.
def xa_tref_super_scope(tlow, keys, econs, all, ctx):
    if (econs is None):
        return sym("none")
    else:
        w = head(econs)
        trec = xa_trmp_trec(head(w), ctx)
        hit = (None if (trec is None) else xa_air_h2l_trap_find(tlow, xa_tref_trec_seffs(trec)))
        srec = (xa_trmp_trec(tlow, ctx) if al_truthy(hit) else None)
        ok = (
            (al_equal(keys, xa_trmp_keys(nth(1, w), None)) if al_truthy(srec) else None)
            if al_truthy(hit)
            else None
        )
        if al_truthy(ok):
            sigma = xa_tref_mk_sigma(xa_tref_trec_eps(trec), nth(2, w), None)
            return xa_tref_pad(xa_tref_effarg_sets_s(tail(hit), sigma, None), xa_list_len(xa_tref_trec_eps(srec)), None)
        else:
            return xa_tref_super_scope(tlow, keys, tail(econs), all, ctx)

# Normal-form sets of raw effect arguments under `sigma`.
def xa_tref_effarg_sets_s(es, sigma, acc):
    if (es is None):
        return reverse(acc)
    else:
        return xa_tref_effarg_sets_s(tail(es), sigma, cons(xa_tref_norm((head(es) if pairp(head(es)) else [head(es)]), sigma), acc))

