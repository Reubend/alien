# [Alien pure view (python) | 227 fns, 0 structs | 2 effectful]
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

# True when `texpr` is a `(dyn ...)` proper list form.
def xae_t18b_dyn_form_p(texpr) -> bool:
    return (
        (
            (
                symbolp(head(texpr)) and
                (al_bool((not (head(texpr) is None))) and al_equal(string_downcase(str(head(texpr))), "dyn"))
            )
            if al_truthy(xae_case_proper_p(texpr))
            else None
        )
        if pairp(texpr)
        else None
    )

# True when `x` is a `!`-prefixed effect symbol (excluding FBIP uniqueness bases like `!vec`).
def xae_t18b_eff_atom_p(x) -> bool:
    return xae_eff_sym_shape_p(x)

# True when every element of a non-empty proper list `xs` is a `!`-prefixed effect atom (or nested effect list).
# local
def xae_t18b_eff_list_elems_p(xs) -> bool:
    if (xs is None):
        return True
    elif pairp(xs):
        return (
            xae_t18b_eff_list_elems_p(tail(xs))
            if al_truthy(al_or(
                xae_t18b_eff_atom_p(head(xs)),
                lambda: (xae_t18b_eff_list_elems_p(head(xs)) if pairp(head(xs)) else None)
            ))
            else None
        )
    else:
        return None

# True when `x` has the syntactic shape of an effect argument: `!cap`, `!pure`, `!e`, or `(!cap ...)`.
def xae_t18b_eff_arg_p(x) -> bool:
    return al_or(xae_t18b_eff_atom_p(x), lambda: (xae_t18b_eff_list_elems_p(x) if pairp(x) else None))

# Counts the non-effect type parameters in a raw trait header parameter list.
def xae_t18b_hdr_tp_count(ps) -> int:
    return xae_t18b_hdr_tp_count_loop(ps, 0)

# Tail-recursive counter skipping `!`-prefixed effect parameters in a trait header.
# local
def xae_t18b_hdr_tp_count_loop(ps, acc: int) -> int:
    if (not pairp(ps)):
        return acc
    else:
        p = head(ps)
        return xae_t18b_hdr_tp_count_loop(tail(ps), (
            acc
            if (al_truthy(xae_sym_bang_p(p)) or (pairp(p) and al_truthy(xae_sym_bang_p(head(p)))))
            else al_wrap((acc + 1))
        ))

# Extracts lowercased non-effect type parameter names from a trait header parameter list.
def xae_t18b_strip_eff_syms(ps):
    return xae_t18b_strip_eff_syms_loop(ps, None)

# Accumulates lowercased non-effect symbols from `ps`.
# local
def xae_t18b_strip_eff_syms_loop(ps, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        p = head(ps)
        if (symbolp(p) and (not (p is None)) and (not al_truthy(xae_sym_bang_p(p)))):
            return xae_t18b_strip_eff_syms_loop(tail(ps), cons(string_downcase(str(p)), acc))
        else:
            return xae_t18b_strip_eff_syms_loop(tail(ps), acc)

# Splits an impl target or `:where` argument list into `(values type-args eff-args bad-order-p)`.
def xae_t18b_split_eff_args(xs):
    return xae_t18b_split_eff_loop(xs, None, None, None)

# Walks `xs`, collecting leading type arguments and trailing effect arguments; flags any type after an effect.
# local
def xae_t18b_split_eff_loop(xs, tacc, eacc, in_eff: bool):
    if (not pairp(xs)):
        return (reverse(tacc), reverse(eacc), None)
    else:
        x = head(xs)
        if al_truthy(xae_t18b_eff_arg_p(x)):
            return xae_t18b_split_eff_loop(tail(xs), tacc, cons(x, eacc), True)
        elif al_truthy(in_eff):
            return (reverse(tacc), reverse(eacc), True)
        else:
            return xae_t18b_split_eff_loop(tail(xs), cons(x, tacc), eacc, None)

# Strips trailing effect arguments from an impl target list or `:where` constraint argument list.
def xae_t18b_strip_eff_args(xs):
    targs, _eargs, _bad = xae_t18b_split_eff_args(xs)
    return targs

# Returns the lowercase type-parameter name when `:where` trait constraint `w` has one bare type arg in `tpset`.
def xae_t18b_unary_wcon_tp(w, tpset):
    if (not al_eq(al_at(w, 0), sym("trait"))):
        return None
    else:
        targs = xae_t18b_strip_eff_args(al_at(w, 2))
        if (pairp(targs) and
            (tail(targs) is None) and
            symbolp(head(targs)) and
            (not (head(targs) is None)) and
            (string_downcase(str(head(targs))) in tpset)):
            return string_downcase(str(head(targs)))
        else:
            return None

# Lexicographic byte comparison `a < b` on strings for canonical effect sorting.
# local
def xae_t18b_str_lt_loop(a: str, b: str, i: int, na: int, nb: int) -> bool:
    if ((i >= na) and (i >= nb)):
        return None
    elif (i >= na):
        return True
    elif (i >= nb):
        return None
    elif (al_at(a, i) < al_at(b, i)):
        return True
    elif (al_at(a, i) > al_at(b, i)):
        return None
    else:
        return xae_t18b_str_lt_loop(a, b, al_wrap((i + 1)), na, nb)

# True when string `a` sorts strictly before string `b`.
# local
def xae_t18b_str_lt_p(a: str, b: str) -> bool:
    return xae_t18b_str_lt_loop(a, b, 0, al_len(a), al_len(b))

# Inserts string `s` into a sorted, deduplicated list of strings.
# local
def xae_t18b_insert_sorted(s: str, xs):
    if (xs is None):
        return [s]
    elif al_equal(s, head(xs)):
        return xs
    elif al_truthy(xae_t18b_str_lt_p(s, head(xs))):
        return cons(s, xs)
    else:
        return cons(head(xs), xae_t18b_insert_sorted(s, tail(xs)))

# Inserts every string from `items` into sorted deduplicated list `acc`.
# local
def xae_t18b_insert_all(items, acc):
    if (not pairp(items)):
        return acc
    else:
        return xae_t18b_insert_all(tail(items), xae_t18b_insert_sorted(head(items), acc))

# Flattens an effect expression with substitution map `sub` (`"!e"` -> list of cap/var strings) into raw strings.
# local
def xae_t18b_flatten_eff(e, sub, acc):
    if (e is None):
        return acc
    elif symbolp(e):
        low = string_downcase(str(e))
        if al_equal(low, "!pure"):
            return acc
        elif (low in sub):
            return xae_t18b_insert_all(sub.get(low), acc)
        else:
            return xae_t18b_insert_sorted(low, acc)
    elif pairp(e):
        return xae_t18b_flatten_eff(tail(e), sub, xae_t18b_flatten_eff(head(e), sub, acc))
    else:
        return acc

# Normalizes an effect specification under substitution `sub`: substituted, flattened, `!pure` dropped, deduped, sorted.
def xae_t18b_norm_eff(e, sub):
    return xae_t18b_flatten_eff(e, sub, None)

# Formats a normalized effect list (`nil` -> `"!pure"`, singleton -> `"!fs"`, multi -> `"(!fs !io)"`).
def xae_t18b_fmt_eff(nf) -> str:
    if (nf is None):
        return "!pure"
    elif (tail(nf) is None):
        return head(nf)
    else:
        return ("(" + string_join(nf, " ") + ")")

# Converts a normalized effect list back to surface syntax (`!pure`, `!cap`, or `(!cap1 !cap2)`).
# local
def xae_t18b_nf_to_sexp(nf):
    if (nf is None):
        return sym("!pure")
    elif (tail(nf) is None):
        return string_to_symbol(head(nf))
    else:
        return xae_syms_of(nf, None)

# Checks whether normalized impl effects `eff-nf` satisfy required `req-nf` under variance `v` (`'co`, `'contra`, `'inv`).
def xae_t18b_eff_var_ok_p(eff_nf, req_nf, v: str) -> bool:
    if al_eq(v, sym("co")):
        return xae_eff_subset_p(eff_nf, req_nf)
    elif al_eq(v, sym("contra")):
        return xae_eff_subset_p(req_nf, eff_nf)
    else:
        return al_equal(eff_nf, req_nf)

# Renders variance symbol `'co` / `'contra` / `'inv` as diagnostic prose (`covariant` / `contravariant` / `invariant`).
# local
def xae_t18b_var_name(v: str) -> str:
    if al_eq(v, sym("co")):
        return "covariant"
    elif al_eq(v, sym("contra")):
        return "contravariant"
    else:
        return "invariant"

# Reads the Wave-T18B trait effect metadata `#(eps vars super-effs)` from `smap`, or nil if none.
def xae_t18b_trait_eff_rec(tname: str, smap):
    return smap.get(string_to_symbol(("__trait_eff:" + tname)))

# Returns the declared effect parameter list of trait `tname` (or nil).
def xae_t18b_trait_eps(tname: str, smap):
    r = xae_t18b_trait_eff_rec(tname, smap)
    if (r is None):
        return None
    else:
        return al_at(r, 0)

# Returns the per-effect-parameter variance list of trait `tname` (or nil).
def xae_t18b_trait_vars(tname: str, smap):
    r = xae_t18b_trait_eff_rec(tname, smap)
    if (r is None):
        return None
    else:
        return al_at(r, 1)

# True when any element in normalized effect list `nf` is an effect variable (not a builtin capability).
# local
def xae_t18b_nf_has_var_p(nf) -> bool:
    if (not pairp(nf)):
        return None
    elif al_truthy((
        lambda s:
            (
                lambda b:
                    al_bool((not al_truthy(xae_cap_name_valid_p(b))))
            )((al_sub(s, 1, al_len(s)) if (al_len(s) > 1) else ""))
    )(head(nf))):
        return True
    else:
        return xae_t18b_nf_has_var_p(tail(nf))

# Returns the first effect variable in a raw effect expression (not `!pure` and not a valid capability), or nil.
# local
def xae_t18b_first_eff_var(e):
    if (e is None):
        return None
    elif symbolp(e):
        low = string_downcase(str(e))
        base = (al_sub(low, 1, al_len(low)) if ((al_len(low) > 1) and al_num_eq(al_at(low, 0), 33)) else "")
        if (al_equal(base, "pure") or al_truthy(xae_cap_name_valid_p(base))):
            return None
        else:
            return low
    elif pairp(e):
        h = xae_t18b_first_eff_var(head(e))
        if (not (h is None)):
            return h
        else:
            return xae_t18b_first_eff_var(tail(e))
    else:
        return None

# Pads trailing missing effect arguments up to `want` with `'!pure`.
# local
def xae_t18b_pad_effs(es, want: int):
    got = xae_proper_list_len_loop(es, 0)
    if (got >= want):
        return es
    else:
        return append(es, xae_t18b_repeat_pure(al_wrap((want - got)), None))

# Builds a list of `n` `'!pure` symbols.
# local
def xae_t18b_repeat_pure(n: int, acc):
    if (n <= 0):
        return acc
    else:
        return xae_t18b_repeat_pure(al_wrap((n - 1)), cons(sym("!pure"), acc))

# True when a raw `(trait (Name ...) ...)` header includes any `!`-prefixed effect parameter or `(!e ...)` form.
def xae_t18b_trait_has_eff_p(args) -> bool:
    return (
        (
            (
                xae_t18b_list_has_eff_param_p(tail(head(args)))
                if al_truthy(xae_case_proper_p(head(args)))
                else None
            )
            if pairp(head(args))
            else None
        )
        if pairp(args)
        else None
    )

# Scans header parameter list `ps` for any `!`-prefixed symbol or pair headed by one.
# local
def xae_t18b_list_has_eff_param_p(ps) -> bool:
    if (not pairp(ps)):
        return None
    elif (al_truthy(xae_sym_bang_p(head(ps))) or
        (pairp(head(ps)) and al_truthy(xae_sym_bang_p(head(head(ps)))))):
        return True
    else:
        return xae_t18b_list_has_eff_param_p(tail(ps))

# Validates a single effect token in a trait method's effect clause against capabilities, `!pure`, and `effset`.
# local
def xae_t18b_chk_method_eff_atom(x, effset, mlow: str, tname: str) -> bool:
    if (not (symbolp(x) and (not (x is None)) and al_truthy(xae_sym_bang_p(x)))):
        return xae_raise(("Trait error: method " + mlow + " of trait " + tname + " has a malformed effect clause"))
    else:
        low = string_downcase(str(x))
        base = (al_sub(low, 1, al_len(low)) if (al_len(low) > 1) else "")
        if (al_equal(base, "pure") or al_truthy(xae_cap_name_valid_p(base)) or (low in effset)):
            return True
        else:
            return xae_raise(("Trait error: undeclared effect variable " + low + " in method " + mlow + " of trait " + tname))

# Validates every element of a parenthesized method effect list.
# local
def xae_t18b_chk_method_eff_list(xs, effset, mlow: str, tname: str) -> bool:
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return xae_raise(("Trait error: method " + mlow + " of trait " + tname + " has a malformed effect clause"))
    else:
        if pairp(head(xs)):
            xae_t18b_chk_method_eff_list(head(xs), effset, mlow, tname)
        else:
            xae_t18b_chk_method_eff_atom(head(xs), effset, mlow, tname)
        return xae_t18b_chk_method_eff_list(tail(xs), effset, mlow, tname)

# Validates a trait method's effect clause for any trait (with or without effect parameters), rejecting undeclared `!e`.
def xae_t18b_chk_method_eff(eff, effset, mlow: str, tname: str) -> bool:
    if (eff is None):
        return True
    elif symbolp(eff):
        return xae_t18b_chk_method_eff_atom(eff, effset, mlow, tname)
    elif (pairp(eff) and al_truthy(xae_case_proper_p(eff))):
        return xae_t18b_chk_method_eff_list(eff, effset, mlow, tname)
    else:
        return xae_raise(("Trait error: method " + mlow + " of trait " + tname + " has a malformed effect clause"))

# Partitions trait header parameters into `(values tps eps)` with Wave-T18B rule 1 diagnostics.
# local
def xae_t18b_parse_trait_params(ps, tname: str, seen, tpacc, epacc):
    if (not pairp(ps)):
        if (tpacc is None):
            return xae_raise(("Trait error: trait " + tname + " expects at least 1 type parameter"))
        else:
            return (reverse(tpacc), reverse(epacc))
    else:
        p = head(ps)
        if (pairp(p) and
            symbolp(head(p)) and
            (not (head(p) is None)) and
            al_truthy(xae_sym_bang_p(head(p)))):
            return xae_raise(("Trait error: effect parameter " + string_downcase(str(head(p))) + " of trait " + tname + " cannot carry trait constraints"))
        elif (not (symbolp(p) and (not (p is None)))):
            return xae_raise(("Trait error: invalid type parameter in trait " + tname))
        else:
            raw = str(p)
            low = string_downcase(raw)
            if al_truthy(xae_sym_bang_p(p)):
                base = (al_sub(low, 1, al_len(low)) if (al_len(low) > 1) else "")
                if (al_num_eq(al_len(base), 0) or
                    al_equal(base, "pure") or
                    al_equal(base, "unique") or
                    al_truthy(xae_cap_name_valid_p(base)) or
                    al_truthy(xae_type_fbip_base_p(base)) or
                    (string_find(raw, "/", 0) >= 0)):
                    return xae_raise(("Trait error: invalid effect parameter " + low + " in the header of trait " + tname))
                elif (low in seen):
                    return xae_raise(("Trait error: trait " + tname + " declares effect parameter " + low + " twice"))
                else:
                    return xae_t18b_parse_trait_params(tail(ps), tname, map_put(seen, low, True), tpacc, cons(low, epacc))
            elif al_truthy(xae_t15_kw_sym_p(low)):
                return xae_raise(("Type error: keyword " + low + " is not a type parameter"))
            elif (al_truthy(xae_known_type_sym_p(p)) or (string_find(raw, "/", 0) >= 0)):
                return xae_raise(("Trait error: invalid type parameter " + low + " in trait " + tname))
            elif (low in seen):
                return xae_raise(("Trait error: trait " + tname + " declares type parameter " + low + " twice"))
            else:
                return xae_t18b_parse_trait_params(tail(ps), tname, map_put(seen, low, True), cons(low, tpacc), epacc)

# Parses a Wave-T18B trait header `(Name tp ... ep ...)` into `(values tname tps eps)`.
# local
def xae_t18b_parse_trait_hdr(hdr, smap):
    if ((not pairp(hdr)) or
        (not al_truthy(xae_case_proper_p(hdr))) or
        (not symbolp(head(hdr))) or
        (head(hdr) is None) or
        (not pairp(tail(hdr)))):
        return xae_raise("Trait error: expected (trait (Name a ...) ...)")
    else:
        raw = str(head(hdr))
        _sp = xae_t15_chk_no_lead_space(raw)
        low = string_downcase(raw)
        if (al_truthy(xae_sym_bang_p(head(hdr))) or
            al_truthy(xae_user_type_name_clash_p(string_to_symbol(xae_base_name(low)))) or
            al_truthy(xae_t15_kw_sym_p(xae_base_name(low))) or
            (not al_truthy(xae_qual_name_ok_p(low)))):
            return xae_raise(("Trait error: invalid trait name " + low))
        elif (not (xae_lookup_trait(low, smap) is None)):
            return xae_raise(("Trait error: duplicate trait " + low))
        elif ((not (smap.get(string_to_symbol(("__stype:" + low))) is None)) or
            (not (smap.get(string_to_symbol(("__dtype:" + low))) is None)) or
            (not (xae_lookup_alias(low, smap) is None))):
            return xae_raise(("Trait error: trait " + low + " conflicts with an existing type"))
        else:
            tps, eps = xae_t18b_parse_trait_params(tail(hdr), low, {}, None, None)
            return (low, tps, eps)

# Validates an effect argument expression against capabilities, `!pure`, and declared `effset`.
# local
def xae_t18b_chk_eff_arg(e, effset, ctx: str) -> bool:
    if (e is None):
        return True
    elif symbolp(e):
        if (not al_truthy(xae_t18b_eff_atom_p(e))):
            return xae_raise(("Type error: invalid effect argument " + xae_format_sexp(e) + " in " + ctx))
        else:
            low = string_downcase(str(e))
            base = al_sub(low, 1, al_len(low))
            if (al_equal(base, "pure") or al_truthy(xae_cap_name_valid_p(base)) or (low in effset)):
                return True
            else:
                return xae_raise(("Type error: unknown effect " + low))
    elif (pairp(e) and al_truthy(xae_case_proper_p(e))):
        return xae_t18b_chk_eff_arg_list(e, effset, ctx)
    else:
        return xae_raise(("Type error: invalid effect argument " + xae_format_sexp(e) + " in " + ctx))

# Validates each effect argument in a list against `effset`.
# local
def xae_t18b_chk_eff_arg_list(es, effset, ctx: str) -> bool:
    if (not pairp(es)):
        return True
    else:
        xae_t18b_chk_eff_arg(head(es), effset, ctx)
        return xae_t18b_chk_eff_arg_list(tail(es), effset, ctx)

# Parses `:super` entries that may carry trailing effect arguments into `(values sups smaps seffs)`.
# local
def xae_t18b_parse_supers(es, tname: str, tps, effset, smap, seen, nacc, macc, eacc):
    if (not pairp(es)):
        return (reverse(nacc), reverse(macc), reverse(eacc))
    else:
        e = head(es)
        if (not (pairp(e) and
            al_truthy(xae_case_proper_p(e)) and
            symbolp(head(e)) and
            (not (head(e) is None)) and
            pairp(tail(e)))):
            return xae_raise(("Trait error: malformed supertrait " + xae_format_sexp(e) + " in trait " + tname))
        else:
            sn = string_downcase(str(head(e)))
            strec = xae_lookup_trait(sn, smap)
            if al_equal(sn, tname):
                return xae_raise(("Trait error: supertrait cycle: " + tname + " -> " + tname))
            elif (strec is None):
                return xae_raise(("Trait error: unknown supertrait " + sn + " of trait " + tname))
            else:
                targs, eargs, bad = xae_t18b_split_eff_args(tail(e))
                want_t = xae_proper_list_len_loop(xae_t15_trec_tps(strec), 0)
                got_t = xae_proper_list_len_loop(targs, 0)
                want_e = xae_proper_list_len_loop(xae_t18b_trait_eps(sn, smap), 0)
                got_e = xae_proper_list_len_loop(eargs, 0)
                if al_truthy(bad):
                    return xae_raise(("Trait error: malformed supertrait " + xae_format_sexp(e) + " in trait " + tname))
                elif (not al_num_eq(want_t, got_t)):
                    return xae_raise(("Type error: trait " + sn + " expects " + str(want_t) + " type arguments, got " + str(got_t)))
                elif (got_e > want_e):
                    return xae_raise(("Trait error: supertrait " + sn + " of trait " + tname + " expects at most " + str(want_e) + " effect arguments, got " + str(got_e)))
                else:
                    _ec = xae_t18b_chk_eff_arg_list(eargs, effset, ("supertrait " + sn))
                    idxs = xae_t15_super_arg_idxs(targs, tps, sn, tname, None)
                    skey = (sn + ":" + xae_format_sexp(idxs))
                    padded = xae_t18b_pad_effs(eargs, want_e)
                    if (skey in seen):
                        return xae_raise(("Trait error: duplicate supertrait " + sn + " in trait " + tname))
                    else:
                        return xae_t18b_parse_supers(tail(es), tname, tps, effset, smap, map_put(seen, skey, True), (nacc if al_truthy(xae_eff_member_p(sn, nacc)) else cons(sn, nacc)), cons(cons(sn, idxs), macc), cons(cons(sn, padded), eacc))

# Validates every `(name type)` entry of a trait method signature under both `tpset` and `effset`.
# local
def xae_t18b_chk_method_params(ps, mlow: str, tname: str, smap, tpset, effset) -> bool:
    if (ps is None):
        return True
    elif (not pairp(ps)):
        return xae_raise(("Trait error: malformed parameter list of method " + mlow + " in trait " + tname))
    else:
        p = head(ps)
        if ((not pairp(p)) or
            (not al_num_eq(xae_proper_list_len_loop(p, 0), 2)) or
            (not symbolp(head(p))) or
            (head(p) is None)):
            return xae_raise(("Trait error: method " + mlow + " of trait " + tname + " requires typed parameters ((x a) ...)"))
        else:
            xae_validate_and_expand_ret_type(head(tail(p)), smap, tpset, effset)
            return xae_t18b_chk_method_params(tail(ps), mlow, tname, smap, tpset, effset)

# Parses one method signature or default method of an effect-parameterized trait.
# local
def xae_t18b_parse_trait_method(item, tname: str, tps, tpset, effset, amap, seen, smap):
    is_def = (xae_impl_def_head_p(head(item)) if pairp(item) else None)
    msig = (tail(item) if al_truthy(is_def) else item)
    n = (xae_proper_list_len_loop(msig, 0) if pairp(msig) else -1)
    if ((not pairp(msig)) or (not symbolp(head(msig))) or (head(msig) is None)):
        return xae_raise(("Trait error: malformed method signature in trait " + tname))
    else:
        mraw = str(head(msig))
        mlow = string_downcase(mraw)
        params0 = (head(tail(msig)) if (n >= 2) else None)
        arrow = (nth(2, msig) if (n >= 3) else None)
        ret0 = (nth(3, msig) if (n >= 4) else None)
        tail_2 = (tail(tail(tail(tail(msig)))) if (n >= 4) else None)
        has_eff = (xae_trait_cap_form_p(head(tail_2)) if pairp(tail_2) else None)
        eff = (head(tail_2) if al_truthy(has_eff) else None)
        rest = (tail(tail_2) if al_truthy(has_eff) else tail_2)
        owner = xae_trait_of_method(mlow, smap)
        if (al_num_eq(al_len(mraw), 0) or
            (not al_truthy(xae_qual_name_ok_p(mlow))) or
            al_truthy(xae_sym_bang_p(head(msig)))):
            return xae_raise(("Trait error: invalid method name " + mlow + " in trait " + tname))
        elif ((mlow in seen) or
            (not (owner is None)) or
            (not (smap.get(string_to_symbol(("__trait_at:" + mlow))) is None))):
            return xae_raise(("Trait error: method " + mlow + " of trait " + tname + " collides with an existing trait member"))
        elif ((n < 4) or (not symbolp(arrow)) or (not al_equal(string_downcase(str(arrow)), "->"))):
            return xae_raise(("Trait error: method " + mlow + " of trait " + tname + " must declare a return type"))
        elif (xae_proper_list_len_loop(params0, 0) < 1):
            return xae_raise(("Trait error: method " + mlow + " of trait " + tname + " requires at least 1 parameter"))
        elif al_truthy(xae_params_bind_result_p(params0)):
            return xae_raise(("Trait error: method " + mlow + " of trait " + tname + " may not name a parameter result"))
        else:
            _rn = xae_chk_reserved_name(string_to_symbol(mlow))
            _ef = xae_t18b_chk_method_eff(eff, effset, mlow, tname)
            params = xae_t15_expand_params_assoc(params0, amap, tps, None)
            ret = xae_t15_expand_bare_assoc(ret0, amap, tps)
            _uq = xae_trait_chk_unique(params, ret, mlow, tname)
            _pc = xae_t18b_chk_method_params(params, mlow, tname, smap, tpset, effset)
            _rc = xae_validate_and_expand_ret_type(
                head(xae_split_ret_refinement(ret, smap, tpset)),
                smap,
                tpset,
                effset
            )
            _mn = xae_t15_chk_method_mentions_all(tps, params, ret, mlow, tname, smap)
            self = (lambda si: (0 if (si < 0) else si))(xae_trait_self_idx(params, head(tps), 0))
            ar = xae_proper_list_len_loop(params, 0)
            if al_truthy(is_def):
                ctrs, body = xae_trait_split_ctrs(rest, None)
                if (not pairp(body)):
                    return xae_raise(("Trait error: default method " + mlow + " of trait " + tname + " has no body"))
                else:
                    _bv = xae_validate_exprs_types(body, smap, tpset, effset)
                    return [mlow, params, ret, eff, self, ar, ctrs, [([eff] if al_truthy(has_eff) else None), body]]
            else:
                xae_trait_chk_contracts(rest, mlow, tname)
                return [mlow, params, ret, eff, self, ar, rest]

# Parses all methods of an effect-parameterized trait in declaration order.
# local
def xae_t18b_parse_trait_methods(ms, tname: str, tps, tpset, effset, amap, seen, smap, acc):
    if (not pairp(ms)):
        return reverse(acc)
    else:
        rec = xae_t18b_parse_trait_method(head(ms), tname, tps, tpset, effset, amap, seen, smap)
        return xae_t18b_parse_trait_methods(tail(ms), tname, tps, tpset, effset, amap, map_put(seen, al_at(rec, 0), True), smap, cons(rec, acc))

# True when any method in `ms` mentions effect parameter `ep` in its params, return type, or effect clause.
# local
def xae_t18b_ms_use_ep_p(ms, ep: str) -> bool:
    if (not pairp(ms)):
        return None
    elif al_truthy((
        lambda m:
            al_or(
                xae_t12_mentions_p(al_at(m, 3), ep),
                lambda: al_or(xae_t12_mentions_p(al_at(m, 2), ep), lambda: xae_t12_mentions_p(al_at(m, 1), ep))
            )
    )(head(ms))):
        return True
    else:
        return xae_t18b_ms_use_ep_p(tail(ms), ep)

# True when any supertrait effect argument list in `seffs` mentions effect parameter `ep`.
# local
def xae_t18b_seffs_use_ep_p(seffs, ep: str) -> bool:
    if (not pairp(seffs)):
        return None
    elif al_truthy(xae_t12_mentions_p(tail(head(seffs)), ep)):
        return True
    else:
        return xae_t18b_seffs_use_ep_p(tail(seffs), ep)

# Rejects any declared trait effect parameter not mentioned by any method or supertrait effect argument.
# local
def xae_t18b_chk_eparams_used(eps, ms, seffs, tname: str) -> bool:
    if (not pairp(eps)):
        return True
    elif (al_truthy(xae_t18b_ms_use_ep_p(ms, head(eps))) or
        al_truthy(xae_t18b_seffs_use_ep_p(seffs, head(eps)))):
        return xae_t18b_chk_eparams_used(tail(eps), ms, seffs, tname)
    else:
        return xae_raise(("Trait error: effect parameter " + head(eps) + " of trait " + tname + " is not used by any method"))

# Polarity walk for trait effect-parameter variance, supporting `fn`, `dyn`, `record`, containers, and user types.
# local
def xae_t18b_evar_walk(ty, pol: int, effps, smap, acc):
    if al_truthy(xae_sym_bang_p(ty)):
        return xae_evar_mark(ty, pol, effps, acc)
    elif (not pairp(ty)):
        return acc
    elif (not al_truthy(xae_case_proper_p(ty))):
        return acc
    elif al_truthy(xae_t18b_eff_arg_p(ty)):
        return xae_t18b_evar_walk_list(ty, pol, effps, smap, acc)
    elif (not (symbolp(head(ty)) and (not (head(ty) is None)))):
        return xae_t18b_evar_walk_list(ty, 3, effps, smap, acc)
    else:
        h = xae_unbang_type_str(head(ty))
        as_ = tail(ty)
        if (al_equal(h, "fn") or al_equal(h, "function")):
            a1 = xae_t18b_evar_walk_list((head(as_) if (pairp(as_) and pairp(head(as_))) else None), xae_evar_flip(pol), effps, smap, acc)
            a2 = (
                xae_t18b_evar_walk(head(tail(as_)), pol, effps, smap, a1)
                if (pairp(as_) and pairp(tail(as_)))
                else a1
            )
            if (pairp(as_) and pairp(tail(as_)) and pairp(tail(tail(as_)))):
                return xae_t18b_evar_walk(nth(2, as_), pol, effps, smap, a2)
            else:
                return a2
        elif al_equal(h, "dyn"):
            return xae_t18b_evar_walk_dyn(as_, pol, effps, smap, acc)
        elif al_equal(h, "record"):
            return xae_t18b_evar_walk_rec(as_, pol, effps, smap, acc)
        elif (al_equal(h, "vec") or al_equal(h, "map")):
            return xae_t18b_evar_walk_list(as_, 3, effps, smap, acc)
        elif al_truthy(xae_builtin_type_ctor_p(h)):
            return xae_t18b_evar_walk_list(as_, pol, effps, smap, acc)
        else:
            return xae_t18b_evar_walk_uargs(as_, smap.get(xae_evar_key(h)), pol, effps, smap, acc)

# Walks a list of type expressions at one polarity.
# local
def xae_t18b_evar_walk_list(ts, pol: int, effps, smap, acc):
    if (not pairp(ts)):
        return acc
    else:
        return xae_t18b_evar_walk_list(tail(ts), pol, effps, smap, xae_t18b_evar_walk(head(ts), pol, effps, smap, acc))

# Walks user-type arguments using recorded variance list `vl`.
# local
def xae_t18b_evar_walk_uargs(as_, vl, pol: int, effps, smap, acc):
    if (not pairp(as_)):
        return acc
    else:
        p = (
            pol
            if (al_truthy(xae_t18b_eff_arg_p(head(as_))) and pairp(vl) and al_eq(head(vl), sym("co")))
            else 3
        )
        return xae_t18b_evar_walk_uargs(tail(as_), (tail(vl) if pairp(vl) else None), pol, effps, smap, xae_t18b_evar_walk(head(as_), p, effps, smap, acc))

# Walks `(record (:k T) ...)` field types at polarity `pol`.
# local
def xae_t18b_evar_walk_rec(as_, pol: int, effps, smap, acc):
    if (not pairp(as_)):
        return acc
    else:
        f = head(as_)
        ft = (head(tail(f)) if (pairp(f) and al_num_eq(xae_proper_list_len_loop(f, 0), 2)) else (nth(2, f) if (pairp(f) and al_num_eq(xae_proper_list_len_loop(f, 0), 3)) else None))
        return xae_t18b_evar_walk_rec(tail(as_), pol, effps, smap, (acc if (ft is None) else xae_t18b_evar_walk(ft, pol, effps, smap, acc)))

# Walks `(dyn (Tr E ... (= (A) T) ...))` using `Tr`'s own effect variances and invariant associated types.
# local
def xae_t18b_evar_walk_dyn(as_, pol: int, effps, smap, acc):
    if (not pairp(as_)):
        return acc
    else:
        sp = xae_t18b_try_parse_dyn_spec(head(as_))
        if (sp is None):
            return acc
        else:
            vars = xae_t18b_trait_vars(al_at(sp, 0), smap)
            a1 = xae_t18b_evar_walk_seff_args(al_at(sp, 1), vars, pol, effps, smap, acc)
            return xae_t18b_evar_walk_assoc_binds(al_at(sp, 2), effps, smap, a1)

# Walks effect arguments against a trait's variance list (`'co`, `'contra`, `'inv`).
# local
def xae_t18b_evar_walk_seff_args(es, vars, pol: int, effps, smap, acc):
    if (not pairp(es)):
        return acc
    else:
        v = (head(vars) if pairp(vars) else sym("inv"))
        p = (pol if al_eq(v, sym("co")) else (xae_evar_flip(pol) if al_eq(v, sym("contra")) else 3))
        return xae_t18b_evar_walk_seff_args(tail(es), (tail(vars) if pairp(vars) else None), pol, effps, smap, xae_t18b_evar_walk(head(es), p, effps, smap, acc))

# Walks bound associated types in a `dyn` spec at invariant polarity `3`.
# local
def xae_t18b_evar_walk_assoc_binds(abinds, effps, smap, acc):
    if (not pairp(abinds)):
        return acc
    else:
        return xae_t18b_evar_walk_assoc_binds(tail(abinds), effps, smap, xae_t18b_evar_walk(tail(head(abinds)), 3, effps, smap, acc))

# Walks all methods of a trait to accumulate per-effect-parameter polarities.
# local
def xae_t18b_evar_walk_methods(ms, effps, tpset, smap, acc):
    if (not pairp(ms)):
        return acc
    else:
        m = head(ms)
        ptys = xae_evar_expand(xae_t15_param_tys(al_at(m, 1), None), smap, tpset, None)
        rty = xae_expand_type(al_at(m, 2), smap, tpset, {}, {})
        __th_1 = acc
        __th_2 = xae_t18b_evar_walk_list(ptys, 2, effps, smap, __th_1)
        __th_3 = xae_t18b_evar_walk(rty, 1, effps, smap, __th_2)
        __th_4 = xae_t18b_evar_walk(al_at(m, 3), 1, effps, smap, __th_3)
        return xae_t18b_evar_walk_methods(tail(ms), effps, tpset, smap, __th_4)

# Propagates supertrait effect variances onto a subtrait's effect parameters.
# local
def xae_t18b_evar_walk_supers(seffs, effps, smap, acc):
    if (not pairp(seffs)):
        return acc
    else:
        se = head(seffs)
        svars = xae_t18b_trait_vars(head(se), smap)
        return xae_t18b_evar_walk_supers(tail(seffs), effps, smap, xae_t18b_evar_walk_seff_args(tail(se), svars, 1, effps, smap, acc))

# Converts recorded polarities (1 -> `'co`, 2 -> `'contra`, 3 -> `'inv`) into a variance list matching `eps`.
# local
def xae_t18b_pols_to_vars(eps, pols, acc):
    if (not pairp(eps)):
        return reverse(acc)
    else:
        p = al_map_get_or(pols, head(eps), 0)
        return xae_t18b_pols_to_vars(tail(eps), pols, cons((sym("contra") if al_num_eq(p, 2) else (sym("inv") if al_num_eq(p, 3) else sym("co"))), acc))

# Computes the variance list (`'co`, `'contra`, `'inv`) for each effect parameter of a trait.
# local
def xae_t18b_compute_trait_vars(eps, ms, seffs, tpset, smap):
    effps = xae_tparam_set(eps, {})
    p1 = xae_t18b_evar_walk_methods(ms, effps, tpset, smap, {})
    p2 = xae_t18b_evar_walk_supers(seffs, effps, smap, p1)
    return xae_t18b_pols_to_vars(eps, p2, None)

# Evaluates an effect-parameterized `(trait (Name tp ... !e ...) [:super ...] ...)` declaration.
def xae_t18b_eval_trait(args, genv):
    smap = xae_genv_structs(genv)
    tname, tps, eps = xae_t18b_parse_trait_hdr(head(args), smap)
    tpset = xae_tparam_set(tps, {})
    effset = xae_tparam_set(eps, {})
    body = tail(args)
    has_sup = (xae_super_kw_p(head(body)) if pairp(body) else None)
    sup_es = (
        (
            xae_raise(("Trait error: :super of trait " + tname + " names no supertrait"))
            if (not pairp(tail(body)))
            else (
                lambda es:
                    (xae_raise(("Trait error: malformed :super clause in trait " + tname)) if (es is None) else es)
            )(xae_super_spec_entries(head(tail(body))))
        )
        if al_truthy(has_sup)
        else None
    )
    raw_items = (tail(tail(body)) if al_truthy(has_sup) else body)
    sups, smaps, seffs = xae_t18b_parse_supers(sup_es, tname, tps, effset, smap, {}, None, None, None)
    aes, mitems = xae_t15_split_trait_items(raw_items, None, None)
    if ((mitems is None) and (sups is None) and (aes is None)):
        return xae_raise(("Trait error: trait " + tname + " declares no methods"))
    else:
        assocs = xae_t15_parse_assocs(aes, tname, tps, tpset, smap, {}, None)
        smap1 = xae_t15_reg_assocs(assocs, tname, xae_proper_list_len_loop(tps, 0), smap)
        amap = xae_t15_assoc_map(assocs, {})
        ms = xae_t18b_parse_trait_methods(mitems, tname, tps, tpset, effset, amap, {}, smap1, None)
        _eu = xae_t18b_chk_eparams_used(eps, ms, seffs, tname)
        _mm = xae_trait_chk_method_mods(ms, tname)
        _fr = xae_trait_chk_free(ms, tname, genv)
        vars = xae_t18b_compute_trait_vars(eps, ms, seffs, tpset, smap1)
        trec = [tname, head(tps), ms, sups, tps, assocs, smaps]
        smap2 = map_put(map_put(map_put(smap1, sym("__xat_any_trait"), True), xae_trait_key(tname), trec), string_to_symbol(("__trait_eff:" + tname)), [eps, vars, seffs])
        g1 = xae_genv_with_structs(genv, smap2)
        g2 = xae_trait_register_methods(ms, tname, g1)
        _dc = (
            xae_trait_chk_defaults(ms, tname, head(tps), sups, xae_genv_structs(g2))
            if (tail(tps) is None)
            else True
        )
        return (string_to_symbol(tname), g2)

# Rejects shorthand `(a Tr ...)` constraints on an effect-parameterized trait in a `def` or `impl` header.
def xae_t18b_chk_hdr_shorthand(hdr, ctx: str, smap) -> bool:
    if (not pairp(hdr)):
        return True
    else:
        ps = (tail(hdr) if (symbolp(head(hdr)) and (not (head(hdr) is None))) else hdr)
        return xae_t18b_chk_shorthand_list(ps, ctx, smap)

# Walks raw header items before `:where`, rejecting `(a Tr)` when `Tr` declares effect parameters.
# local
def xae_t18b_chk_shorthand_list(ps, ctx: str, smap) -> bool:
    if (not pairp(ps)):
        return True
    else:
        p = head(ps)
        if (symbolp(p) and (not (p is None)) and al_equal(string_downcase(str(p)), ":where")):
            return True
        elif (pairp(p) and symbolp(head(p)) and (not (head(p) is None)) and pairp(tail(p))):
            xae_t18b_chk_shorthand_traits(tail(p), string_downcase(str(head(p))), ctx, smap)
            return xae_t18b_chk_shorthand_list(tail(ps), ctx, smap)
        else:
            return xae_t18b_chk_shorthand_list(tail(ps), ctx, smap)

# Rejects any trait in `trs` that declares effect parameters with the Section 3.2 rule 10 diagnostic.
# local
def xae_t18b_chk_shorthand_traits(trs, tp: str, ctx: str, smap) -> bool:
    if (not pairp(trs)):
        return True
    else:
        tr = head(trs)
        if (symbolp(tr) and
            (not (tr is None)) and
            pairp(xae_t18b_trait_eps(string_downcase(str(tr)), smap))):
            tn = string_downcase(str(tr))
            return xae_raise(("Type error: constraint (" + tp + " " + tn + ") in " + ctx + " must give the effect arguments of trait " + tn + "; write :where (" + tn + " " + tp + " !e)"))
        else:
            return xae_t18b_chk_shorthand_traits(tail(trs), tp, ctx, smap)

# Validates `:where` constraints of a `def` or parameterized `impl` header, accepting trailing effect arguments.
def xae_t18b_validate_where_cons(wcons, ctx: str, tpset, effset, smap) -> bool:
    if (not pairp(wcons)):
        return True
    else:
        c = head(wcons)
        if al_eq(al_at(c, 0), sym("trait")):
            tr = al_at(c, 1)
            trec = xae_lookup_trait(tr, smap)
            if (trec is None):
                return xae_raise(("Type error: unknown trait " + tr + " in :where of " + ctx))
            else:
                targs, eargs, bad = xae_t18b_split_eff_args(al_at(c, 2))
                want_t = xae_proper_list_len_loop(xae_t15_trec_tps(trec), 0)
                got_t = xae_proper_list_len_loop(targs, 0)
                want_e = xae_proper_list_len_loop(xae_t18b_trait_eps(tr, smap), 0)
                got_e = xae_proper_list_len_loop(eargs, 0)
                if al_truthy(bad):
                    return xae_raise(("Type error: malformed :where constraint for trait " + tr + " in " + ctx))
                elif (not al_num_eq(got_t, want_t)):
                    return xae_raise(("Type error: trait " + tr + " expects " + str(want_t) + " type arguments, got " + str(got_t)))
                elif (got_e > want_e):
                    return xae_raise(("Type error: trait " + tr + " expects at most " + str(want_e) + " effect arguments, got " + str(got_e)))
                else:
                    xae_t18b_chk_eff_arg_list(eargs, effset, ctx)
                    return xae_t18b_validate_where_cons(tail(wcons), ctx, tpset, effset, smap)
        else:
            anm = al_at(c, 1)
            arec = xae_t15_lookup_assoc(anm, smap)
            if (arec is None):
                return xae_raise(("Type error: unknown associated type " + anm + " in :where of " + ctx))
            else:
                return xae_t18b_validate_where_cons(tail(wcons), ctx, tpset, effset, smap)

# True when an `(impl ...)` form involves Wave-T18B effect traits, impl effect args, impl effect params, or `:where`.
def xae_t18b_impl_needs_p(args, smap) -> bool:
    if (not (pairp(args) and al_truthy(xae_case_proper_p(args)))):
        return None
    else:
        isp = (
            al_bool((not al_truthy(xae_impl_plain_hdr_p(head(args), smap))))
            if al_truthy(xae_t15_impl_par_form_p(args))
            else None
        )
        hdr = (head(tail(args)) if al_truthy(isp) else head(args))
        tname = (
            string_downcase(str(head(hdr)))
            if (pairp(hdr) and symbolp(head(hdr)) and (not (head(hdr) is None)))
            else ""
        )
        return (
            True
            if ((not al_equal(tname, "")) and (not (xae_t18b_trait_eff_rec(tname, smap) is None)))
            else al_or(
                (xae_t18b_list_has_eff_arg_p(tail(hdr)) if pairp(hdr) else None),
                lambda: (
                    (xae_t18b_par_hdr_has_t18b_p(head(args)) if pairp(head(args)) else None)
                    if al_truthy(isp)
                    else None
                )
            )
        )

# True when `xs` contains any effect argument shape.
# local
def xae_t18b_list_has_eff_arg_p(xs) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xae_t18b_eff_arg_p(head(xs))):
        return True
    else:
        return xae_t18b_list_has_eff_arg_p(tail(xs))

# True when a parameterized impl parameter list declares an `!e` effect parameter or a `:where` tail.
# local
def xae_t18b_par_hdr_has_t18b_p(ps) -> bool:
    if (not pairp(ps)):
        return None
    elif al_truthy(xae_sym_bang_p(head(ps))):
        return True
    elif (symbolp(head(ps)) and
        (not (head(ps) is None)) and
        al_equal(string_downcase(str(head(ps))), ":where")):
        return True
    else:
        return xae_t18b_par_hdr_has_t18b_p(tail(ps))

# Builds an effect substitution map `ep_i -> norm(earg_i)`.
# local
def xae_t18b_build_esub(eps, eargs, acc):
    if ((not pairp(eps)) or (not pairp(eargs))):
        return acc
    else:
        return xae_t18b_build_esub(tail(eps), tail(eargs), map_put(acc, head(eps), xae_t18b_norm_eff(head(eargs), {})))

# Normalizes every effect argument in `eargs` into a list of sorted capability-name lists.
# local
def xae_t18b_norm_eff_list(eargs, acc):
    if (not pairp(eargs)):
        return reverse(acc)
    else:
        return xae_t18b_norm_eff_list(tail(eargs), cons(xae_t18b_norm_eff(head(eargs), {}), acc))

# Substitutes effect variables in `esub` inside `fn`, `dyn`, and user-type effect slots of surface type `texpr`.
# local
def xae_t18b_subst_eff_type(texpr, esub):
    if al_num_eq(al_len(esub), 0):
        return texpr
    elif al_truthy(xae_sym_bang_p(texpr)):
        low = string_downcase(str(texpr))
        if (low in esub):
            return xae_t18b_nf_to_sexp(esub.get(low))
        else:
            return texpr
    elif (not pairp(texpr)):
        return texpr
    elif (not al_truthy(xae_case_proper_p(texpr))):
        return texpr
    elif al_truthy(xae_t18b_eff_arg_p(texpr)):
        return xae_t18b_nf_to_sexp(xae_t18b_norm_eff(texpr, esub))
    elif (symbolp(head(texpr)) and (not (head(texpr) is None))):
        hs = string_downcase(str(head(texpr)))
        as_ = tail(texpr)
        if ((al_equal(hs, "fn") or al_equal(hs, "function")) and pairp(as_) and pairp(tail(as_))):
            nps = xae_t18b_subst_eff_type_list(head(as_), esub, None)
            nr = xae_t18b_subst_eff_type(head(tail(as_)), esub)
            if pairp(tail(tail(as_))):
                nf = xae_t18b_norm_eff(nth(2, as_), esub)
                if (nf is None):
                    return [head(texpr), nps, nr]
                else:
                    return [head(texpr), nps, nr, xae_t18b_nf_to_sexp(nf)]
            else:
                return [head(texpr), nps, nr]
        elif al_equal(hs, "dyn"):
            return cons(head(texpr), xae_t18b_subst_eff_type_list(as_, esub, None))
        else:
            return cons(head(texpr), xae_t18b_subst_eff_type_list(as_, esub, None))
    else:
        return xae_t18b_subst_eff_type_list(texpr, esub, None)

# Maps `xae-t18b-subst-eff-type` across a list.
# local
def xae_t18b_subst_eff_type_list(xs, esub, acc):
    if (not pairp(xs)):
        return reverse(acc)
    else:
        return xae_t18b_subst_eff_type_list(tail(xs), esub, cons(xae_t18b_subst_eff_type(head(xs), esub), acc))

# Checks that every effect variable in `eps` appears in the effect position of at least one `:where` trait constraint.
# local
def xae_t18b_chk_impl_det(eps, wcons, tname: str) -> bool:
    if (not pairp(eps)):
        return True
    elif al_truthy(xae_t18b_wcons_det_ep_p(wcons, head(eps))):
        return xae_t18b_chk_impl_det(tail(eps), wcons, tname)
    else:
        return xae_raise(("Impl error: effect parameter " + head(eps) + " of impl of trait " + tname + " is not determined by a :where constraint"))

# True when `ep` occurs in the trailing effect arguments of some `:where` trait constraint in `wcons`.
# local
def xae_t18b_wcons_det_ep_p(wcons, ep: str) -> bool:
    if (not pairp(wcons)):
        return None
    else:
        c = head(wcons)
        if al_eq(al_at(c, 0), sym("trait")):
            _ta, ea, _b = xae_t18b_split_eff_args(al_at(c, 2))
            if al_truthy(xae_t12_mentions_p(ea, ep)):
                return True
            else:
                return xae_t18b_wcons_det_ep_p(tail(wcons), ep)
        else:
            return xae_t18b_wcons_det_ep_p(tail(wcons), ep)

# Compiles and installs each `(def m ...)` of a Wave-T18B impl, enforcing normalized effect agreement under `esub`.
# local
def xae_t18b_install_impl_defs(dfs, trec, tname: str, key: str, tpset, effset, esub, abinds, genv, tbl):
    if (not pairp(dfs)):
        return (tbl, genv)
    else:
        d = head(dfs)
        if (not (pairp(d) and
            al_truthy(xae_case_proper_p(d)) and
            al_truthy(xae_impl_def_head_p(head(d))) and
            pairp(tail(d)) and
            symbolp(head(tail(d))) and
            (not (head(tail(d)) is None)))):
            return xae_raise(("Impl error: malformed method definition in impl of trait " + tname))
        else:
            mlow = string_downcase(str(head(tail(d))))
            rec = xae_trait_method_rec(al_at(trec, 2), mlow)
            if (rec is None):
                return xae_raise(("Impl error: trait " + tname + " has no method " + mlow))
            elif (string_to_symbol(al_at(rec, 0)) in tbl):
                return xae_raise(("Impl error: duplicate method " + al_at(rec, 0) + " in impl of trait " + tname + " for " + key))
            else:
                mnm = al_at(rec, 0)
                params_raw = nth(2, d)
                _ar = xae_impl_chk_arity(params_raw, rec, mnm, tname, key)
                after = tail(tail(tail(d)))
                has_ret = xae_return_arrow_p(after)
                rawret = (xae_return_type_with_body(after, "impl") if al_truthy(has_ret) else None)
                after1 = (tail(tail(after)) if al_truthy(has_ret) else after)
                impl_eff = xae_defun_cap_spec(after1)
                rem = xae_split_defun_cap(after1, effset)
                exp_nf = xae_t18b_norm_eff(al_at(rec, 3), esub)
                got_nf = xae_t18b_norm_eff(impl_eff, {})
                _ec = (
                    True
                    if al_equal(exp_nf, got_nf)
                    else xae_raise(("Impl error: method " + mnm + " of trait " + tname + " for " + key + " declares effects that differ from the trait"))
                )
                cinfo = xae_split_contracts_loop(rem, None, None, None)
                body = al_at(cinfo, 3)
                smap = xae_genv_structs(genv)
                pinfo = xae_parse_params_with_reqs(params_raw, "impl", smap, tpset, effset)
                _rv = (
                    xae_raise(("Impl error: method " + mnm + " of trait " + tname + " cannot take &rest parameters"))
                    if (al_at(pinfo, 2) >= 0)
                    else True
                )
                _rtv = (
                    xae_validate_and_expand_ret_type(
                        head(xae_split_ret_refinement(rawret, smap, tpset)),
                        smap,
                        tpset,
                        effset
                    )
                    if al_truthy(has_ret)
                    else True
                )
                _bv = xae_validate_exprs_types(body, smap, tpset, effset)
                binds = xae_trait_ctr_binds(al_at(rec, 1), params_raw, None)
                tctrs = (al_at(rec, 6) if (al_len(rec) >= 7) else None)
                treqs = xae_trait_ctr_preds(tctrs, "requires", binds, None)
                tens = xae_trait_ctr_preds(tctrs, "ensures", binds, None)
                preqs = append(al_at(pinfo, 1), append(treqs, al_at(cinfo, 0)))
                pens = append(tens, al_at(cinfo, 1))
                clenv = (
                    [cons(sym("__xa_tscope"), cons(tpset, effset))]
                    if ((al_len(tpset) > 0) or (al_len(effset) > 0))
                    else None
                )
                clo = xae_make_clo_tr(
                    al_at(pinfo, 0),
                    body,
                    clenv,
                    genv,
                    (tname + ":" + key + ":" + mnm),
                    preqs,
                    pens,
                    al_at(cinfo, 2),
                    xae_opt_pts(xae_params_ptypes(params_raw, tpset, smap)),
                    (
                        xae_ret_marker(head(xae_split_ret_refinement(rawret, smap, tpset)), tpset, smap)
                        if al_truthy(has_ret)
                        else None
                    ),
                    -1
                )
                ng = xae_env_define_global(
                    string_to_symbol(xae_xat_impl_name(tname, key, mnm)),
                    clo,
                    xae_env_define_global(xae_impl_fn_sym(tname, key, mnm), clo, genv)
                )
                return xae_t18b_install_impl_defs(tail(dfs), trec, tname, key, tpset, effset, esub, abinds, ng, map_put(tbl, string_to_symbol(mnm), True))

# Installs omitted default methods on a Wave-T18B impl after substituting type targets, assocs, and effects.
# local
def xae_t18b_fill_defaults(ms, tname: str, key: str, submap, esub, tpset, effset, genv, tbl):
    if (not pairp(ms)):
        return (tbl, genv)
    else:
        rec = head(ms)
        mnm = al_at(rec, 0)
        if ((not (tbl.get(string_to_symbol(mnm)) is None)) or
            (al_len(rec) < 8) or
            (not vecp(al_at(rec, 7)))):
            return xae_t18b_fill_defaults(tail(ms), tname, key, submap, esub, tpset, effset, genv, tbl)
        else:
            dvec = al_at(rec, 7)
            params_raw = xae_t18b_subst_eff_type(xae_t15_subst_many(al_at(rec, 1), submap), esub)
            ret_raw = xae_t18b_subst_eff_type(xae_t15_subst_many(al_at(rec, 2), submap), esub)
            smap = xae_genv_structs(genv)
            pinfo = xae_parse_params_with_reqs(params_raw, "impl", smap, tpset, effset)
            clo = xae_make_clo_tr(
                al_at(pinfo, 0),
                al_at(dvec, 1),
                None,
                genv,
                (tname + ":" + key + ":" + mnm),
                al_at(pinfo, 1),
                None,
                None,
                xae_opt_pts(xae_params_ptypes(params_raw, tpset, smap)),
                xae_ret_marker(ret_raw, tpset, smap),
                -1
            )
            ng = xae_env_define_global(
                string_to_symbol(xae_xat_impl_name(tname, key, mnm)),
                clo,
                xae_env_define_global(xae_impl_fn_sym(tname, key, mnm), clo, genv)
            )
            return xae_t18b_fill_defaults(tail(ms), tname, key, submap, esub, tpset, effset, ng, map_put(tbl, string_to_symbol(mnm), True))

# Evaluates a Wave-T18B concrete or parameterized `(impl ...)` with effect arguments and/or `:where`.
def xae_t18b_eval_impl(args, genv):
    smap = xae_genv_structs(genv)
    isp = (
        al_bool((not al_truthy(xae_impl_plain_hdr_p(head(args), smap))))
        if al_truthy(xae_t15_impl_par_form_p(args))
        else None
    )
    hdr = (head(tail(args)) if al_truthy(isp) else head(args))
    items = (tail(tail(args)) if al_truthy(isp) else tail(args))
    if (not (pairp(hdr) and
        al_truthy(xae_case_proper_p(hdr)) and
        symbolp(head(hdr)) and
        (not (head(hdr) is None)))):
        return xae_raise("Impl error: expected (impl (Trait Type ...) ...)")
    else:
        tname = string_downcase(str(head(hdr)))
        trec = xae_lookup_trait(tname, smap)
        if (trec is None):
            return xae_raise(("Impl error: unknown trait " + tname))
        else:
            targets, eargs, bad = xae_t18b_split_eff_args(tail(hdr))
            tps = xae_t15_trec_tps(trec)
            eps = xae_t18b_trait_eps(tname, smap)
            want_t = xae_proper_list_len_loop(tps, 0)
            got_t = xae_proper_list_len_loop(targets, 0)
            want_e = xae_proper_list_len_loop(eps, 0)
            got_e = xae_proper_list_len_loop(eargs, 0)
            if al_truthy(bad):
                return xae_raise(("Impl error: malformed impl header for trait " + tname))
            elif (not al_num_eq(want_t, got_t)):
                return xae_raise(("Type error: trait " + tname + " expects " + str(want_t) + " type arguments, got " + str(got_t)))
            elif (got_e > want_e):
                return xae_raise(("Impl error: trait " + tname + " expects at most " + str(want_e) + " effect arguments, got " + str(got_e)))
            elif al_truthy(isp):
                return xae_t18b_eval_impl_par(head(args), targets, xae_t18b_pad_effs(eargs, want_e), items, trec, tname, eps, smap, genv)
            else:
                return xae_t18b_eval_impl_conc(targets, xae_t18b_pad_effs(eargs, want_e), items, trec, tname, eps, smap, genv)

# Checks concrete impl effect arguments for forbidden effect variables before normalizing.
# local
def xae_t18b_chk_conc_effs(eargs, tname: str, key: str) -> bool:
    if (not pairp(eargs)):
        return True
    else:
        fv = xae_t18b_first_eff_var(head(eargs))
        if (not (fv is None)):
            return xae_raise(("Impl error: concrete impl of trait " + tname + " for " + key + " cannot use effect variable " + fv))
        else:
            return xae_t18b_chk_conc_effs(tail(eargs), tname, key)

# Evaluates a concrete Wave-T18B impl `(impl (Trait T1 ... [E1 ...]) ...)`.
# local
def xae_t18b_eval_impl_conc(targets, eargs, items, trec, tname: str, eps, smap, genv):
    tys = xae_t15_chk_conc_targets(targets, tname, smap, None)
    key = xae_t15_tuple_key(tys)
    _ce = xae_t18b_chk_conc_effs(eargs, tname, key)
    pats = xae_t15_conc_pats(tys, None)
    _ov = xae_t15_chk_overlap(pats, key, tname, smap)
    _dp = (
        True
        if (xae_lookup_impl(tname, key, smap) is None)
        else xae_raise(("Impl error: duplicate impl of trait " + tname + " for " + key))
    )
    esub = xae_t18b_build_esub(eps, eargs, {})
    neffs = xae_t18b_norm_eff_list(eargs, None)
    abs_2, dfs = xae_t15_split_trait_items(items, None, None)
    abinds = xae_t15_parse_impl_assocs(abs_2, trec, tname, key, {}, smap, {})
    submap = xae_t15_build_submap(xae_t15_trec_tps(trec), targets, abinds, {})
    tbl1, g1 = xae_t18b_install_impl_defs(dfs, trec, tname, key, {}, {}, esub, abinds, genv, {})
    tbl2, g2 = xae_t18b_fill_defaults(al_at(trec, 2), tname, key, submap, esub, {}, {}, g1, tbl1)
    _cm = xae_impl_chk_complete(al_at(trec, 2), tbl2, tname, key)
    sm0 = xae_genv_structs(g2)
    old_ps = al_map_get_or(sm0, string_to_symbol(("__impl_pats:" + tname)), None)
    ent = [key, pats, None, abinds, targets]
    pend = [tname, key, targets, {}, None, abinds, trec]
    sm1 = map_put(map_put(map_put(map_put(map_put(sm0, xae_impl_key(tname, key), tbl2), string_to_symbol(("__impl_pats:" + tname)), cons(ent, old_ps)), string_to_symbol(("__impl_at:" + tname + ":" + key)), abinds), string_to_symbol(("__impl_eff:" + tname + ":" + key)), [sym("conc"), neffs]), sym("__xat_t15_pending"), cons(pend, al_map_get_or(sm0, sym("__xat_t15_pending"), None)))
    return (string_to_symbol((tname + ":" + key)), xae_genv_with_structs(g2, sm1))

# Evaluates a parameterized Wave-T18B impl `(impl (iparam ... [:where ...]) (Trait P ... [E ...]) ...)`.
# local
def xae_t18b_eval_impl_par(tpdecls, targets, eargs, items, trec, tname: str, trait_eps, smap, genv):
    _sh = xae_t18b_chk_shorthand_list(tpdecls, ("impl " + tname), smap)
    tps, eps, cns, wcons = xae_parse_fn_tparams_loop(tpdecls, ("impl " + tname), {}, None, None, None)
    if (tps is None):
        return xae_raise(("Impl error: parameterized impl of trait " + tname + " declares no type parameters"))
    else:
        tpset = xae_tparam_set(tps, {})
        effset = xae_tparam_set(eps, {})
        cns2 = xae_t15_merge_unary_wcons(wcons, tpset, cns)
        _wc = xae_t18b_validate_where_cons(wcons, ("impl " + tname), tpset, effset, smap)
        _dt = xae_t18b_chk_impl_det(eps, wcons, tname)
        _ea = xae_t18b_chk_eff_arg_list(eargs, effset, ("impl " + tname))
        pats, _seen = xae_t15_parse_pat_tuple(targets, tpset, tname, smap, {}, None, None)
        key = xae_t15_pat_key(pats, None)
        _ov = xae_t15_chk_overlap(pats, key, tname, smap)
        _dp = (
            True
            if (xae_lookup_impl(tname, key, smap) is None)
            else xae_raise(("Impl error: duplicate impl of trait " + tname + " for " + key))
        )
        _cv = xae_impl_par_chk_cons(cns2, tname, key, smap)
        esub = xae_t18b_build_esub(trait_eps, eargs, {})
        abs_2, dfs = xae_t15_split_trait_items(items, None, None)
        abinds = xae_t15_parse_impl_assocs(abs_2, trec, tname, key, tpset, smap, {})
        submap = xae_t15_build_submap(xae_t15_trec_tps(trec), targets, abinds, {})
        tbl1, g1 = xae_t18b_install_impl_defs(dfs, trec, tname, key, tpset, effset, esub, abinds, genv, {})
        tbl2, g2 = xae_t18b_fill_defaults(al_at(trec, 2), tname, key, submap, esub, tpset, effset, g1, tbl1)
        _cm = xae_impl_chk_complete(al_at(trec, 2), tbl2, tname, key)
        sm0 = xae_genv_structs(g2)
        old_ps = al_map_get_or(sm0, string_to_symbol(("__impl_pats:" + tname)), None)
        ent = [key, pats, cns2, abinds, targets]
        pend = [tname, key, targets, tpset, cns2, abinds, trec]
        sm1 = map_put(map_put(map_put(map_put(map_put(sm0, xae_impl_key(tname, key), tbl2), string_to_symbol(("__impl_pats:" + tname)), cons(ent, old_ps)), string_to_symbol(("__impl_at:" + tname + ":" + key)), abinds), string_to_symbol(("__impl_eff:" + tname + ":" + key)), [sym("par"), tps, eps, wcons, eargs, pats]), sym("__xat_t15_pending"), cons(pend, al_map_get_or(sm0, sym("__xat_t15_pending"), None)))
        return (string_to_symbol((tname + ":" + key)), xae_genv_with_structs(g2, sm1))

# Rejects `!dyn` anywhere inside a `dyn` effect argument with the Section 4.2 diagnostic.
# local
def xae_t18b_chk_no_dyn_eff(e, tname: str) -> bool:
    if (e is None):
        return True
    elif symbolp(e):
        if al_equal(string_downcase(str(e)), "!dyn"):
            return xae_raise(("Type error: !dyn is not an effect argument of (dyn " + tname + ")"))
        else:
            return True
    elif pairp(e):
        xae_t18b_chk_no_dyn_eff(head(e), tname)
        return xae_t18b_chk_no_dyn_eff(tail(e), tname)
    else:
        return True

# Parses `(= (Assoc) T)` inside a `dyn` spec into `(anm . T)`, or raises a malformed dyn diagnostic.
# local
def xae_t18b_parse_dyn_assoc(x, tname: str):
    if (pairp(x) and
        al_truthy(xae_case_proper_p(x)) and
        al_num_eq(xae_proper_list_len_loop(x, 0), 3) and
        symbolp(head(x)) and
        (not (head(x) is None)) and
        al_equal(string_downcase(str(head(x))), "=") and
        pairp(head(tail(x))) and
        al_truthy(xae_case_proper_p(head(tail(x)))) and
        al_num_eq(xae_proper_list_len_loop(head(tail(x)), 0), 1) and
        symbolp(head(head(tail(x)))) and
        (not (head(head(tail(x))) is None))):
        return cons(string_downcase(str(head(head(tail(x))))), nth(2, x))
    else:
        return xae_raise(("Type error: malformed dyn binding " + xae_format_sexp(x) + " in (dyn " + tname + ")"))

# Walks `(cdr spec)` of `(Trait E ... (= (Assoc) T) ...)` into `(values eff-args assoc-binds)`.
# local
def xae_t18b_parse_dyn_items(xs, tname: str, eacc, aacc, seen, in_assoc: bool):
    if (not pairp(xs)):
        return (reverse(eacc), reverse(aacc))
    else:
        x = head(xs)
        if ((not al_truthy(in_assoc)) and al_truthy(xae_t18b_eff_arg_p(x))):
            xae_t18b_chk_no_dyn_eff(x, tname)
            return xae_t18b_parse_dyn_items(tail(xs), tname, cons(x, eacc), aacc, seen, None)
        elif (pairp(x) and
            symbolp(head(x)) and
            (not (head(x) is None)) and
            al_equal(string_downcase(str(head(x))), "=")):
            ab = xae_t18b_parse_dyn_assoc(x, tname)
            if (head(ab) in seen):
                return xae_raise(("Type error: duplicate associated type binding " + head(ab) + " in (dyn " + tname + ")"))
            else:
                return xae_t18b_parse_dyn_items(tail(xs), tname, eacc, cons(ab, aacc), map_put(seen, head(ab), True), True)
        else:
            return xae_raise(("Type error: malformed dyn type (dyn (" + tname + " ...))"))

# Parses a `dyn-spec` (`Trait` or `(Trait E ... (= (Assoc) T) ...)`) into `#(tname eff-args assoc-binds)`.
def xae_t18b_parse_dyn_spec(spec):
    if (symbolp(spec) and (not (spec is None))):
        return [string_downcase(str(spec)), None, None]
    elif (pairp(spec) and
        al_truthy(xae_case_proper_p(spec)) and
        symbolp(head(spec)) and
        (not (head(spec) is None))):
        tname = string_downcase(str(head(spec)))
        eargs, abinds = xae_t18b_parse_dyn_items(tail(spec), tname, None, None, {}, None)
        return [tname, eargs, abinds]
    else:
        return xae_raise(("Type error: malformed dyn type (dyn " + xae_format_sexp(spec) + ")"))

# Non-throwing version of `xae-t18b-parse-dyn-spec` for predicate and variance walkers; returns nil if malformed.
def xae_t18b_try_parse_dyn_spec(spec):
    if (symbolp(spec) and (not (spec is None))):
        return [string_downcase(str(spec)), None, None]
    elif (pairp(spec) and
        al_truthy(xae_case_proper_p(spec)) and
        symbolp(head(spec)) and
        (not (head(spec) is None))):
        return xae_t18b_try_dyn_items(tail(spec), string_downcase(str(head(spec))), None, None, None)
    else:
        return None

# Non-throwing parser for `dyn-spec` trailing items.
# local
def xae_t18b_try_dyn_items(xs, tname: str, eacc, aacc, in_assoc: bool):
    if (not pairp(xs)):
        return [tname, reverse(eacc), reverse(aacc)]
    else:
        x = head(xs)
        if ((not al_truthy(in_assoc)) and al_truthy(xae_t18b_eff_arg_p(x))):
            return xae_t18b_try_dyn_items(tail(xs), tname, cons(x, eacc), aacc, None)
        elif (pairp(x) and
            al_truthy(xae_case_proper_p(x)) and
            al_num_eq(xae_proper_list_len_loop(x, 0), 3) and
            symbolp(head(x)) and
            (not (head(x) is None)) and
            al_equal(string_downcase(str(head(x))), "=") and
            pairp(head(tail(x))) and
            al_truthy(xae_case_proper_p(head(tail(x)))) and
            al_num_eq(xae_proper_list_len_loop(head(tail(x)), 0), 1) and
            symbolp(head(head(tail(x)))) and
            (not (head(head(tail(x))) is None))):
            return xae_t18b_try_dyn_items(tail(xs), tname, eacc, cons(cons(string_downcase(str(head(head(tail(x))))), nth(2, x)), aacc), True)
        else:
            return None

# Validates bangs inside `(dyn ...)` for `xae-validate-type-expr-bangs-in`.
def xae_t18b_validate_dyn_bangs(texpr, args) -> bool:
    if (not (pairp(args) and (tail(args) is None))):
        return xae_raise("Type error: dyn expects 1 type argument")
    else:
        sp = xae_t18b_parse_dyn_spec(head(args))
        return xae_t18b_validate_dyn_abinds_bangs(al_at(sp, 2))

# Validates bangs on every bound associated type `T` of a `dyn` spec (disallowing `!` inside).
# local
def xae_t18b_validate_dyn_abinds_bangs(abinds) -> bool:
    if (not pairp(abinds)):
        return True
    else:
        xae_validate_type_expr_bangs_in(tail(head(abinds)), None, None)
        return xae_t18b_validate_dyn_abinds_bangs(tail(abinds))

# True when any bound associated type in `(dyn ...)` carries a `!` uniqueness annotation.
def xae_t18b_dyn_has_unique_p(texpr) -> bool:
    if (not (pairp(tail(texpr)) and (tail(tail(texpr)) is None))):
        return None
    else:
        sp = xae_t18b_try_parse_dyn_spec(head(tail(texpr)))
        if (sp is None):
            return None
        else:
            return xae_t18b_abinds_have_unique_p(al_at(sp, 2))

# Walks bound associated types checking `xae-type-has-unique-p`.
# local
def xae_t18b_abinds_have_unique_p(abinds) -> bool:
    if (not pairp(abinds)):
        return None
    elif al_truthy(xae_type_has_unique_p(tail(head(abinds)))):
        return True
    else:
        return xae_t18b_abinds_have_unique_p(tail(abinds))

# Shape check for `(dyn ...)` inside `xae-type-expr-p`.
def xae_t18b_dyn_type_expr_p(args, smap, tpset) -> bool:
    return (
        (
            (
                lambda sp:
                    (xae_t18b_abinds_type_expr_p(al_at(sp, 2), smap, tpset) if (not (sp is None)) else None)
            )(xae_t18b_try_parse_dyn_spec(head(args)))
            if (tail(args) is None)
            else None
        )
        if pairp(args)
        else None
    )

# Checks every bound associated type in `abinds` satisfies `xae-type-expr-p`.
# local
def xae_t18b_abinds_type_expr_p(abinds, smap, tpset) -> bool:
    if (not pairp(abinds)):
        return True
    elif al_truthy(xae_type_expr_p(tail(head(abinds)), smap, tpset)):
        return xae_t18b_abinds_type_expr_p(tail(abinds), smap, tpset)
    else:
        return None

# Collects alias references inside bound associated types of `(dyn ...)`.
def xae_t18b_alias_refs_dyn(texpr, tpset, smap, acc):
    if (not (pairp(tail(texpr)) and (tail(tail(texpr)) is None))):
        return acc
    else:
        sp = xae_t18b_try_parse_dyn_spec(head(tail(texpr)))
        if (sp is None):
            return acc
        else:
            return xae_t18b_alias_refs_abinds(al_at(sp, 2), tpset, smap, acc)

# Accumulates alias references across `abinds`.
# local
def xae_t18b_alias_refs_abinds(abinds, tpset, smap, acc):
    if (not pairp(abinds)):
        return acc
    else:
        return xae_t18b_alias_refs_abinds(tail(abinds), tpset, smap, xae_alias_refs_loop(tail(head(abinds)), tpset, smap, acc))

# Expands type aliases and effect-parameter substitutions inside `(dyn ...)` for `xae-expand-type-in`.
def xae_t18b_expand_dyn_in(texpr, smap, tpset, submap, visiting, budget: int):
    args = tail(texpr)
    if (not (pairp(args) and (tail(args) is None))):
        return (texpr, 1, budget)
    else:
        spec = head(args)
        if symbolp(spec):
            return (texpr, 1, budget)
        elif (not (pairp(spec) and al_truthy(xae_case_proper_p(spec)) and symbolp(head(spec)))):
            return (texpr, 1, budget)
        else:
            nitems, sz, b1 = xae_t18b_expand_dyn_items(tail(spec), smap, tpset, submap, visiting, budget, None, 1)
            return ([head(texpr), cons(head(spec), nitems)], al_wrap((1 + sz)), b1)

# Expands effect arguments and `(= (A) T)` entries inside a `dyn` spec.
# local
def xae_t18b_expand_dyn_items(xs, smap, tpset, submap, visiting, budget: int, acc, sz: int):
    if (not pairp(xs)):
        return (reverse(acc), sz, budget)
    else:
        x = head(xs)
        if al_truthy(xae_t18b_eff_arg_p(x)):
            se0 = (xae_subst_eff(x, submap) if symbolp(x) else xae_subst_eff_elems(x, submap, None))
            se = (sym("!pure") if (se0 is None) else se0)
            return xae_t18b_expand_dyn_items(tail(xs), smap, tpset, submap, visiting, budget, cons(se, acc), al_wrap((sz + 1)))
        elif (pairp(x) and
            al_num_eq(xae_proper_list_len_loop(x, 0), 3) and
            symbolp(head(x)) and
            al_equal(string_downcase(str(head(x))), "=")):
            et, esz, b1 = xae_expand_type_in(nth(2, x), smap, tpset, submap, visiting, budget)
            return xae_t18b_expand_dyn_items(tail(xs), smap, tpset, submap, visiting, b1, cons([head(x), head(tail(x)), et], acc), al_wrap((sz + esz)))
        else:
            return xae_t18b_expand_dyn_items(tail(xs), smap, tpset, submap, visiting, budget, cons(x, acc), al_wrap((sz + 1)))

# Module-flattens a `dyn-spec` (`Trait` or `(Trait E ... (= (Assoc) T) ...)`).
def xae_t18b_mod_rw_dyn_spec(spec, tpset, env):
    if (symbolp(spec) and (not (spec is None))):
        return xae_mod_rw_sym(spec, {}, None, env)
    elif (pairp(spec) and
        al_truthy(xae_case_proper_p(spec)) and
        symbolp(head(spec)) and
        (not (head(spec) is None))):
        return cons(
            xae_mod_rw_sym(head(spec), {}, None, env),
            xae_t18b_mod_rw_dyn_items(tail(spec), tpset, env, None)
        )
    else:
        return spec

# Module-flattens the effect and associated-type binding items of a `dyn-spec`.
# local
def xae_t18b_mod_rw_dyn_items(xs, tpset, env, acc):
    if (not pairp(xs)):
        return reverse(acc)
    else:
        x = head(xs)
        return xae_t18b_mod_rw_dyn_items(tail(xs), tpset, env, cons(
            (
                [
                    head(x),
                    [xae_mod_rw_sym(head(head(tail(x))), {}, None, env)],
                    xae_mod_rw_type(nth(2, x), tpset, env)
                ]
                if (pairp(x) and
                    al_num_eq(xae_proper_list_len_loop(x, 0), 3) and
                    symbolp(head(x)) and
                    al_equal(string_downcase(str(head(x))), "=") and
                    pairp(head(tail(x))) and
                    symbolp(head(head(tail(x)))))
                else x
            ),
            acc
        ))

# Module-flattens a `(dyn ...)` type expression.
def xae_t18b_mod_rw_dyn_type(texpr, tpset, env):
    if (pairp(tail(texpr)) and (tail(tail(texpr)) is None)):
        return [head(texpr), xae_t18b_mod_rw_dyn_spec(head(tail(texpr)), tpset, env)]
    else:
        return texpr

# Module-flattens a `(pack-dyn spec expr)` expression.
def xae_t18b_mod_rw_pack_dyn(hd, args, lex, env):
    if (pairp(args) and pairp(tail(args)) and (tail(tail(args)) is None)):
        return [
            hd,
            xae_t18b_mod_rw_dyn_spec(head(args), xae_mod_env_tpset(env), env),
            xae_mod_rw_expr(head(tail(args)), lex, env)
        ]
    else:
        return cons(hd, xae_mod_rw_exprs(args, lex, env))

# True when `texpr` mentions type parameter `tp` outside direct `(Assoc tp)` associated-type projections.
# local
def xae_t18b_mentions_self_p(texpr, tp: str, smap) -> bool:
    if (symbolp(texpr) and (not (texpr is None))):
        return al_equal(string_downcase(str(texpr)), tp)
    elif (al_truthy(xae_t12_quote_type_p(texpr)) or al_truthy(xae_sym_bang_p(texpr))):
        return None
    elif (pairp(texpr) and symbolp(head(texpr)) and (not (head(texpr) is None))):
        hs = string_downcase(str(head(texpr)))
        if ((not (xae_t15_lookup_assoc(hs, smap) is None)) and
            pairp(tail(texpr)) and
            (tail(tail(texpr)) is None) and
            symbolp(head(tail(texpr))) and
            (not (head(tail(texpr)) is None)) and
            al_equal(string_downcase(str(head(tail(texpr)))), tp)):
            return None
        elif al_truthy(xae_t15_record_head_p(hs)):
            return xae_t18b_rec_mentions_self_p(tail(texpr), tp, smap)
        elif (al_equal(hs, "fn") or al_equal(hs, "function")):
            return al_or(
                (xae_t18b_list_mentions_self_p(head(tail(texpr)), tp, smap) if pairp(tail(texpr)) else None),
                lambda: (
                    (xae_t18b_mentions_self_p(nth(2, texpr), tp, smap) if pairp(tail(tail(texpr))) else None)
                    if pairp(tail(texpr))
                    else None
                )
            )
        else:
            return xae_t18b_list_mentions_self_p(tail(texpr), tp, smap)
    elif pairp(texpr):
        return al_or(
            xae_t18b_mentions_self_p(head(texpr), tp, smap),
            lambda: xae_t18b_mentions_self_p(tail(texpr), tp, smap)
        )
    else:
        return None

# Checks whether any field type in a raw `(record ...)` body mentions `tp`.
# local
def xae_t18b_rec_mentions_self_p(xs, tp: str, smap) -> bool:
    if (not pairp(xs)):
        return None
    else:
        f = head(xs)
        ft = (head(tail(f)) if (pairp(f) and al_num_eq(xae_proper_list_len_loop(f, 0), 2)) else (nth(2, f) if (pairp(f) and al_num_eq(xae_proper_list_len_loop(f, 0), 3)) else None))
        if ((not (ft is None)) and al_truthy(xae_t18b_mentions_self_p(ft, tp, smap))):
            return True
        else:
            return xae_t18b_rec_mentions_self_p(tail(xs), tp, smap)

# Checks whether any element in `xs` mentions `tp` outside direct associated-type projections.
# local
def xae_t18b_list_mentions_self_p(xs, tp: str, smap) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xae_t18b_mentions_self_p(head(xs), tp, smap)):
        return True
    else:
        return xae_t18b_list_mentions_self_p(tail(xs), tp, smap)

# Returns nil when trait `tname` is object safe, or the exact Section 4.2 reason string when it is not.
# local
def xae_t18b_obj_safe_reason(tname: str, smap, seen):
    trec = xae_lookup_trait(tname, smap)
    if (trec is None):
        return None
    elif (tname in seen):
        return None
    else:
        own = xae_t18b_own_safe_reason(trec, smap)
        if (not (own is None)):
            return own
        else:
            return xae_t18b_supers_obj_safe_reason(al_at(trec, 3), smap, map_put(seen, tname, True))

# Rules O1 to O3 for one trait record alone (one type parameter, every method dispatching on Self and mentioning it
# nowhere else), or nil when it passes them.
# local
def xae_t18b_own_safe_reason(trec, smap):
    tps = xae_t15_trec_tps(trec)
    ntps = xae_proper_list_len_loop(tps, 0)
    if (not al_num_eq(ntps, 1)):
        return ("it has " + str(ntps) + " type parameters (dyn needs exactly one)")
    else:
        return xae_t18b_methods_obj_safe_reason(al_at(trec, 2), head(tps), smap)

# Checks rules O2 and O3 across every method of a 1-parameter trait, returning the first failure reason or nil.
# local
def xae_t18b_methods_obj_safe_reason(ms, tp: str, smap):
    if (not pairp(ms)):
        return None
    else:
        m = head(ms)
        mnm = al_at(m, 0)
        ps = al_at(m, 1)
        ret = al_at(m, 2)
        p0ok = (
            pairp(ps) and
            (
                pairp(head(ps)) and
                (
                    pairp(tail(head(ps))) and
                    (
                        symbolp(head(tail(head(ps)))) and
                        (
                            al_bool((not (head(tail(head(ps))) is None))) and
                            al_equal(string_downcase(str(head(tail(head(ps))))), tp)
                        )
                    )
                )
            )
        )
        rest_ptys = (xae_t15_param_tys(tail(ps), None) if pairp(ps) else None)
        if (not al_truthy(p0ok)):
            return ("method " + mnm + " does not take Self as its first parameter")
        elif (al_truthy(xae_t18b_list_mentions_self_p(rest_ptys, tp, smap)) or
            al_truthy(xae_t18b_mentions_self_p(ret, tp, smap))):
            return ("method " + mnm + " mentions Self outside its receiver")
        else:
            return xae_t18b_methods_obj_safe_reason(tail(ms), tp, smap)

# Checks rule O4 as the compiler does (`xa-trdyn-chk-supers`): every transitive supertrait, breadth-first with first-visit
# de-duplication, must take no effect parameters and pass O1 to O3 itself; the reason names the first one that fails.
# local
def xae_t18b_supers_obj_safe_reason(sups, smap, seen):
    if (not pairp(sups)):
        return None
    else:
        s = head(sups)
        trec = xae_lookup_trait(s, smap)
        if (s in seen):
            return xae_t18b_supers_obj_safe_reason(tail(sups), smap, seen)
        elif (pairp(xae_t18b_trait_eps(s, smap)) or
            (al_truthy(trec) and (not (xae_t18b_own_safe_reason(trec, smap) is None)))):
            return ("supertrait " + s + " is not object safe")
        else:
            return xae_t18b_supers_obj_safe_reason(append(tail(sups), (None if (trec is None) else al_at(trec, 3))), smap, map_put(seen, s, True))

# Enforces Section 4.2 object safety (O1-O4) on trait `tname`, raising the exact Trait error on failure.
def xae_t18b_chk_object_safe(tname: str, smap) -> bool:
    trec = xae_lookup_trait(tname, smap)
    if (trec is None):
        return xae_raise(("Type error: unknown trait " + tname + " in a dyn type"))
    else:
        reason = xae_t18b_obj_safe_reason(tname, smap, {})
        if (reason is None):
            return True
        else:
            return xae_raise(("Trait error: trait " + tname + " is not object safe: " + reason))

# Returns canonical DFS pre-order trait list with first-visit deduplication starting from `tname`.
# local
def xae_t18b_dfs_traits(tname: str, smap):
    ord, _vis = xae_t18b_dfs_visit(tname, smap, {}, None)
    return reverse(ord)

# Recursive DFS pre-order visitor collecting trait names in `acc` (reversed) with visited set `vis`.
# local
def xae_t18b_dfs_visit(tname: str, smap, vis, acc):
    if (tname in vis):
        return (acc, vis)
    else:
        trec = xae_lookup_trait(tname, smap)
        if (trec is None):
            return (acc, vis)
        else:
            return xae_t18b_dfs_visit_list(al_at(trec, 3), smap, map_put(vis, tname, True), cons(tname, acc))

# Visits each supertrait in `:super` declaration order, threading `vis` and `acc`.
# local
def xae_t18b_dfs_visit_list(sups, smap, vis, acc):
    if (not pairp(sups)):
        return (acc, vis)
    else:
        a1, v1 = xae_t18b_dfs_visit(head(sups), smap, vis, acc)
        return xae_t18b_dfs_visit_list(tail(sups), smap, v1, a1)

# Returns canonical DFS pre-order vtable method slots `#(owner-tr mname arity)` for `(dyn tname)`.
def xae_t18b_dyn_slots(tname: str, smap):
    return xae_t18b_collect_slots(xae_t18b_dfs_traits(tname, smap), smap, None)

# Appends each trait's methods in declaration order across canonical trait list `trs`.
# local
def xae_t18b_collect_slots(trs, smap, acc):
    if (not pairp(trs)):
        return reverse(acc)
    else:
        trec = xae_lookup_trait(head(trs), smap)
        return xae_t18b_collect_slots(tail(trs), smap, (acc if (trec is None) else xae_t18b_append_mslots(head(trs), al_at(trec, 2), acc)))

# Prepends `#(owner-tr mname arity)` for each method record in `ms` onto `acc`.
# local
def xae_t18b_append_mslots(tr: str, ms, acc):
    if (not pairp(ms)):
        return acc
    else:
        m = head(ms)
        return xae_t18b_append_mslots(tr, tail(ms), cons([tr, al_at(m, 0), al_at(m, 5)], acc))

# Finds the 0-based vtable slot index of method `(want-tr, mname)` in `(dyn dyn-tr)`, or -1 if absent.
def xae_t18b_dyn_method_slot(dyn_tr: str, want_tr: str, mname: str, smap) -> int:
    return xae_t18b_find_slot(xae_t18b_dyn_slots(dyn_tr, smap), want_tr, mname, 0)

# Linear search over canonical vtable slots for `(want-tr, mname)`.
# local
def xae_t18b_find_slot(slots, want_tr: str, mname: str, idx: int) -> int:
    if (not pairp(slots)):
        return -1
    else:
        s = head(slots)
        if (al_equal(al_at(s, 0), want_tr) and al_equal(al_at(s, 1), mname)):
            return idx
        else:
            return xae_t18b_find_slot(tail(slots), want_tr, mname, al_wrap((idx + 1)))

# Collects map `anm -> owner-tr` of all associated types declared by `tname` and its transitive supertraits.
# local
def xae_t18b_all_dyn_assocs(tname: str, smap):
    return xae_t18b_all_assocs_loop(xae_t18b_dfs_traits(tname, smap), smap, {})

# Inserts each trait's associated types into `acc`.
# local
def xae_t18b_all_assocs_loop(trs, smap, acc):
    if (not pairp(trs)):
        return acc
    else:
        trec = xae_lookup_trait(head(trs), smap)
        return xae_t18b_all_assocs_loop(tail(trs), smap, (acc if (trec is None) else xae_t18b_put_assocs(xae_t15_trec_assocs(trec), head(trs), acc)))

# Records each associated type vector `#(anm bounds)` under `anm -> owner-tr`.
# local
def xae_t18b_put_assocs(as_, tr: str, acc):
    if (not pairp(as_)):
        return acc
    else:
        return xae_t18b_put_assocs(tail(as_), tr, map_put(acc, al_at(head(as_), 0), tr))

# Builds lowercase lookup map from `((anm . T) ...)` assoc bindings.
# local
def xae_t18b_abind_map(abinds, acc):
    if (not pairp(abinds)):
        return acc
    else:
        return xae_t18b_abind_map(tail(abinds), map_put(acc, head(head(abinds)), tail(head(abinds))))

# Checks that every associated type in `abinds` belongs to `amap` and every used associated type is bound.
def xae_t18b_chk_dyn_assocs(tname: str, abinds, smap) -> bool:
    amap = xae_t18b_all_dyn_assocs(tname, smap)
    bmap = xae_t18b_abind_map(abinds, {})
    xae_t18b_chk_abinds_known(abinds, amap, tname)
    return xae_t18b_chk_dyn_assocs_trs(xae_t18b_dfs_traits(tname, smap), tname, amap, bmap, smap)

# Rejects any `(= (Assoc) T)` binding in `(dyn tname)` whose `Assoc` is not declared by `tname` or a supertrait.
# local
def xae_t18b_chk_abinds_known(abinds, amap, tname: str) -> bool:
    if (not pairp(abinds)):
        return True
    elif (not (head(head(abinds)) in amap)):
        return xae_raise(("Type error: trait " + tname + " has no associated type " + head(head(abinds))))
    else:
        return xae_t18b_chk_abinds_known(tail(abinds), amap, tname)

# Checks every method across `trs` binds every associated type it mentions in `bmap`.
# local
def xae_t18b_chk_dyn_assocs_trs(trs, root: str, amap, bmap, smap) -> bool:
    if (not pairp(trs)):
        return True
    else:
        trec = xae_lookup_trait(head(trs), smap)
        if (trec is None):
            True
        else:
            xae_t18b_chk_dyn_assocs_ms(al_at(trec, 2), root, amap, bmap)
        return xae_t18b_chk_dyn_assocs_trs(tail(trs), root, amap, bmap, smap)

# Checks every method record in `ms` for unbound associated types referenced in params or return type.
# local
def xae_t18b_chk_dyn_assocs_ms(ms, root: str, amap, bmap) -> bool:
    if (not pairp(ms)):
        return True
    else:
        m = head(ms)
        mnm = al_at(m, 0)
        u1 = xae_t18b_first_unbound_assoc(xae_t15_param_tys(al_at(m, 1), None), amap, bmap)
        u2 = (xae_t18b_first_unbound_assoc(al_at(m, 2), amap, bmap) if (u1 is None) else u1)
        if (not (u2 is None)):
            return xae_raise(("Type error: (dyn " + root + ") must bind associated type " + u2 + " used by method " + mnm + "; write (dyn (" + root + " (= (" + u2 + ") T)))"))
        else:
            return xae_t18b_chk_dyn_assocs_ms(tail(ms), root, amap, bmap)

# Finds the first associated type in `amap` referenced in `x` that is absent from `bmap`.
# local
def xae_t18b_first_unbound_assoc(x, amap, bmap):
    if (symbolp(x) and (not (x is None))):
        low = string_downcase(str(x))
        if ((low in amap) and (not (low in bmap))):
            return low
        else:
            return None
    elif pairp(x):
        h = xae_t18b_first_unbound_assoc(head(x), amap, bmap)
        if (not (h is None)):
            return h
        else:
            return xae_t18b_first_unbound_assoc(tail(x), amap, bmap)
    else:
        return None

# Validates a `(dyn ...)` type expression (syntax, `!dyn` ban, effect vars, bound types, and when traits are loaded,
# object safety, effect arg count, and associated type bindings).
def xae_t18b_validate_dyn_type(args, smap, tpset, effset) -> bool:
    if (not (pairp(args) and (tail(args) is None))):
        return xae_raise("Type error: dyn expects 1 type argument")
    else:
        sp = xae_t18b_parse_dyn_spec(head(args))
        tname = al_at(sp, 0)
        eargs = al_at(sp, 1)
        abinds = al_at(sp, 2)
        _ea = xae_t18b_chk_eff_arg_list(eargs, effset, ("(dyn " + tname + ")"))
        _ab = xae_t18b_validate_abind_tys(abinds, smap, tpset, effset)
        trec = xae_lookup_trait(tname, smap)
        if (trec is None):
            return True
        else:
            want_e = xae_proper_list_len_loop(xae_t18b_trait_eps(tname, smap), 0)
            got_e = xae_proper_list_len_loop(eargs, 0)
            if (got_e > want_e):
                return xae_raise(("Type error: (dyn " + tname + ") expects at most " + str(want_e) + " effect arguments, got " + str(got_e)))
            else:
                xae_t18b_chk_object_safe(tname, smap)
                return xae_t18b_chk_dyn_assocs(tname, abinds, smap)

# Validates each bound type `T` in `abinds` with `xae-validate-type-expr`.
# local
def xae_t18b_validate_abind_tys(abinds, smap, tpset, effset) -> bool:
    if (not pairp(abinds)):
        return True
    else:
        xae_validate_type_expr(tail(head(abinds)), smap, tpset, effset, True, None)
        return xae_t18b_validate_abind_tys(tail(abinds), smap, tpset, effset)

# Validates a `(pack-dyn spec expr)` expression during `xae-validate-expr-types` (a T21A.6 impl-key marker may follow).
def xae_t18b_validate_pack_dyn_expr(args, smap, tpset, effset) -> bool:
    if (not (pairp(args) and
        pairp(tail(args)) and
        ((tail(tail(args)) is None) or (not al_equal(xae_t21n_pack_okey(args), ""))))):
        return xae_raise("Type error: pack-dyn expects (pack-dyn dyn-spec expr)")
    else:
        xae_t18b_validate_dyn_type([head(args)], smap, tpset, effset)
        return xae_validate_expr_types(head(tail(args)), smap, tpset, effset)

# Normalizes `(dyn spec)` into runtime guard descriptor `"dyn:<tname>"`.
def xae_t18b_norm_dyn(typ, smap) -> str:
    if (pairp(tail(typ)) and (tail(tail(typ)) is None)):
        sp = xae_t18b_try_parse_dyn_spec(head(tail(typ)))
        if (sp is None):
            return "vec"
        else:
            return ("dyn:" + al_at(sp, 0))
    else:
        return "vec"

# Tag text after `__struct_ dyn:` of a dyn over trait `tname`, the compiler's nominal (`xa-trdyn-nom-name`): a plain
# name (non-empty, not `|`-led, no `|(`) as is, any other length-prefixed as `|<len>:<tname>`, so a printed dyn value
# is identical in both engines.
def xae_t18b_dyn_nom(tname: str) -> str:
    if ((al_len(tname) > 0) and
        (not al_num_eq(al_at(tname, 0), 124)) and
        (string_find(tname, "|(", 0) < 0)):
        return tname
    else:
        return ("|" + str(al_len(tname)) + ":" + tname)

# Trait name of the tag text after `__struct_ dyn:` (`xae-t18b-dyn-nom` inverted).
def xae_t18b_dyn_unnom(s: str) -> str:
    c = (string_find(s, ":", 1) if ((al_len(s) > 2) and al_num_eq(al_at(s, 0), 124)) else -1)
    n = (xae_parse_uint_loop(s, 1, c, 0) if (c > 1) else -1)
    if ((n >= 0) and (n <= al_wrap((al_len(s) - al_wrap((c + 1)))))):
        return al_sub(s, al_wrap((c + 1)), al_wrap((c + al_wrap((1 + n)))))
    else:
        return s

# Runtime guard for `"dyn:<tname>"`: plain vector of length `N + 2` with exact slot-0 tag
# `|__struct_ dyn:<nom>|`, `<nom>` the `xae-t18b-dyn-nom` spelling of `tname`.
def xae_t18b_dyn_ok_p(pt: str, v, smap) -> bool:
    tname = al_sub(pt, 4, al_len(pt))
    slots = xae_t18b_dyn_slots(tname, smap)
    tag = string_to_symbol(("__struct_ dyn:" + xae_t18b_dyn_nom(tname)))
    return (
        (
            al_bool(al_num_eq(al_len(v), al_wrap((xae_proper_list_len_loop(slots, 0) + 2)))) and
            al_eq(al_at(v, 0), tag)
        )
        if al_truthy(xae_plain_vec_p(v))
        else None
    )

# True when runtime value `v` is a plain vector carrying a `|__struct_ dyn:<trait>|` tag in slot 0.
def xae_t18b_dyn_val_p(v) -> bool:
    return (
        (
            (
                xae_str_pfx_p(string_downcase(str(al_at(v, 0))), "__struct_ dyn:")
                if symbolp(al_at(v, 0))
                else None
            )
            if (al_len(v) >= 2)
            else None
        )
        if al_truthy(xae_plain_vec_p(v))
        else None
    )

# Runtime dispatch for calling trait method `(tr, m)` on a `dyn` value `dval`.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_t18b_disp_dyn(dval, tr: str, m: str, arg_vals, smap, genv, d: int):
    tags = string_downcase(str(al_at(dval, 0)))
    dyn_tr = xae_t18b_dyn_unnom(al_sub(tags, 14, al_len(tags)))
    sidx = xae_t18b_dyn_method_slot(dyn_tr, tr, m, smap)
    if (sidx < 0):
        return xae_raise(("Type error: type (dyn " + dyn_tr + ") does not implement trait " + tr + " (calling trait method " + m + ")"))
    elif (al_wrap((2 + sidx)) >= al_len(dval)):
        return xae_raise("Runtime type error")
    else:
        return xae_apply_tail_d(al_at(dval, al_wrap((2 + sidx))), arg_vals, genv, d)

# Generates thunk parameter symbols `(_a1 _a2 ...)` for the `k` non-receiver parameters of a method.
# local
def xae_t18b_thunk_arg_syms(k: int, i: int, acc):
    if (i > k):
        return reverse(acc)
    else:
        return xae_t18b_thunk_arg_syms(k, al_wrap((i + 1)), cons(string_to_symbol(("_a" + str(i))), acc))

# Generates a list of `k` zeros (unconstrained parameter guard slots for thunk extra args).
# local
def xae_t18b_zero_list(k: int, acc):
    if (k <= 0):
        return acc
    else:
        return xae_t18b_zero_list(al_wrap((k - 1)), cons(0, acc))

# Builds the interpreter closure thunks for every canonical DFS vtable slot of `(dyn tname)` on receiver `self-val`;
# a non-empty `okey` (the static impl key of a newtype operand, T21A.6) replaces run-time impl resolution, and a slot
# whose parameterized-impl method has a specialization in `ospecs` (xae-t21n-pack-slot-fn) calls it instead of the
# generic impl method. Such a slot runs only the run-time element check of its check marker (xae-t21n-pack-slot-chk,
# the positions bound to bare template variables): the static pass emits the specialization list only after checking
# every constraint of the instantiation at the operand's static type (xae-t21n-chk-pack) at a closed binding or over
# an erased element (xae-t21n-pack-tr-specs), while the erased value would show a run-time check only the newtype's
# base type (wrongly rejecting `(pack-dyn W (list u))` for a `UserId` u when only `UserId`, not `i64`, implements W).
# local
def xae_t18b_build_thunks(slots, tname: str, self_val, smap, genv, okey: str, ospecs, acc):
    if (not pairp(slots)):
        return reverse(acc)
    else:
        sl = head(slots)
        otr = al_at(sl, 0)
        mnm = al_at(sl, 1)
        ar = al_at(sl, 2)
        rkey = (xae_trait_resolve_val(otr, self_val, smap) if al_equal(okey, "") else okey)
        sfn = (
            None
            if ((rkey is None) or (not pairp(ospecs)))
            else xae_t21n_pack_slot_fn(ospecs, otr, rkey, mnm)
        )
        if (rkey is None):
            return xae_raise(("Type error: type " + xae_trait_val_tyname(self_val, smap) + " does not implement trait " + otr))
        else:
            _pc = (
                xae_trait_par_chk(otr, rkey, self_val, smap)
                if (sfn is None)
                else xae_t21n_pack_slot_chk(ospecs, otr, rkey, self_val, smap)
            )
            callee = (xae_impl_fn_sym(otr, rkey, mnm) if (sfn is None) else sfn)
            fn = xae_genv_bindings(genv).get(callee)
            if (not al_truthy(functionp(fn))):
                return xae_raise(("Type error: impl of trait " + otr + " for type " + rkey + " defines no method " + mnm))
            else:
                extras = xae_t18b_thunk_arg_syms(al_wrap((ar - 1)), 1, None)
                params = cons(sym("_d"), extras)
                body = [cons(callee, cons([sym("__xae_b_vec-ref"), sym("_d"), 1], extras))]
                ptypes = cons(("dyn:" + tname), xae_t18b_zero_list(al_wrap((ar - 1)), None))
                clo = xae_make_clo_t(
                    params,
                    body,
                    None,
                    genv,
                    ("__xat_dyn_" + tname + "_" + rkey + "_" + mnm),
                    None,
                    None,
                    None,
                    ptypes,
                    None
                )
                return xae_t18b_build_thunks(tail(slots), tname, self_val, smap, genv, okey, ospecs, cons(clo, acc))

# Runtime check on concrete impl effects and associated types at `pack-dyn` (catches top-level mismatches pre-call).
# local
def xae_t18b_rt_chk_pack(tname: str, spec, eargs, abinds, self_val, smap, okey: str) -> bool:
    rkey = (xae_trait_resolve_val(tname, self_val, smap) if al_equal(okey, "") else okey)
    eps = xae_t18b_trait_eps(tname, smap)
    vars = xae_t18b_trait_vars(tname, smap)
    padded = xae_t18b_pad_effs(eargs, xae_proper_list_len_loop(eps, 0))
    ierec = (None if (rkey is None) else smap.get(string_to_symbol(("__impl_eff:" + tname + ":" + rkey))))
    spec_str = string_downcase(xae_format_sexp([sym("dyn"), spec]))
    if ((not (ierec is None)) and al_eq(al_at(ierec, 0), sym("conc"))):
        xae_t18b_chk_pack_effs_loop(eps, vars, al_at(ierec, 1), padded, tname, rkey, spec_str)
    else:
        True
    if ((not (rkey is None)) and pairp(abinds)):
        amap = xae_t18b_all_dyn_assocs(tname, smap)
        return xae_t18b_rt_chk_pack_assocs(abinds, amap, tname, rkey, spec_str, smap)
    else:
        return True

# Checks concrete impl associated-type bindings against `abinds` at runtime `pack-dyn`.
# local
def xae_t18b_rt_chk_pack_assocs(abinds, amap, tname: str, rkey: str, spec_str: str, smap) -> bool:
    if (not pairp(abinds)):
        return True
    else:
        anm = head(head(abinds))
        req_ty = xae_expand_type(tail(head(abinds)), smap, {}, {}, {})
        otr = al_map_get_or(amap, anm, tname)
        ikey = xae_trait_resolve_name(otr, rkey, smap)
        im = (None if (ikey is None) else smap.get(string_to_symbol(("__impl_at:" + otr + ":" + ikey))))
        got_raw = (None if (im is None) else im.get(anm))
        if ((not (got_raw is None)) and (not al_truthy(xae_t15_has_open_ty_p(got_raw, {}, smap)))):
            got_ty = xae_expand_type(got_raw, smap, {}, {}, {})
            if (not al_equal(string_downcase(xae_format_sexp(got_ty)), string_downcase(xae_format_sexp(req_ty)))):
                return xae_raise(("Type error: pack-dyn: impl " + tname + " for " + rkey + " binds " + anm + " to " + string_downcase(xae_format_sexp(got_ty)) + ", but " + spec_str + " requires " + string_downcase(xae_format_sexp(req_ty))))
            else:
                return xae_t18b_rt_chk_pack_assocs(tail(abinds), amap, tname, rkey, spec_str, smap)
        else:
            return xae_t18b_rt_chk_pack_assocs(tail(abinds), amap, tname, rkey, spec_str, smap)

# Evaluates `(pack-dyn dyn-spec expr)` into `#(|__struct_ dyn:<trait>| self th1 ... thN)`; the T21A.6 pass may
# append an unforgeable impl-key marker for a newtype operand (`xae-t21n-pack-okey`).
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_t18b_eval_pack_dyn_d(args, lenv, genv, d: int):
    if (not (pairp(args) and
        pairp(tail(args)) and
        ((tail(tail(args)) is None) or (not al_equal(xae_t21n_pack_okey(args), ""))))):
        return xae_raise("Type error: pack-dyn expects (pack-dyn dyn-spec expr)")
    else:
        smap = xae_genv_structs(genv)
        spec = head(args)
        sp = xae_t18b_parse_dyn_spec(spec)
        tname = al_at(sp, 0)
        eargs = al_at(sp, 1)
        abinds = al_at(sp, 2)
        _os = xae_t18b_chk_object_safe(tname, smap)
        _ab = xae_t18b_chk_dyn_assocs(tname, abinds, smap)
        want_e = xae_proper_list_len_loop(xae_t18b_trait_eps(tname, smap), 0)
        if (xae_proper_list_len_loop(eargs, 0) > want_e):
            return xae_raise(("Type error: (dyn " + tname + ") expects at most " + str(want_e) + " effect arguments"))
        else:
            self_val, ng1 = xae_eval_nt_d(head(tail(args)), lenv, genv, d)
            smap1 = xae_genv_structs(ng1)
            slots = xae_t18b_dyn_slots(tname, smap1)
            okey = xae_t21n_pack_okey(args)
            thunks = xae_t18b_build_thunks(slots, tname, self_val, smap1, ng1, okey, xae_t21n_pack_ospecs(args), None)
            _rc = xae_t18b_rt_chk_pack(tname, spec, eargs, abinds, self_val, smap1, okey)
            tag = string_to_symbol(("__struct_ dyn:" + xae_t18b_dyn_nom(tname)))
            return (vec(*(cons(tag, cons(self_val, thunks)))), ng1)

# Checks impl effect list `got-nfs` against required `req-es` per effect parameter and variance for `pack-dyn`.
# local
def xae_t18b_chk_pack_effs_loop(eps, vars, got_nfs, req_es, tname: str, cstr: str, spec_str: str) -> bool:
    if ((not pairp(eps)) or (not pairp(req_es))):
        return True
    else:
        ep = head(eps)
        v = (head(vars) if pairp(vars) else sym("inv"))
        gnf = (head(got_nfs) if pairp(got_nfs) else None)
        rnf = xae_t18b_norm_eff(head(req_es), {})
        if (al_truthy(xae_t18b_nf_has_var_p(gnf)) or
            al_truthy(xae_t18b_nf_has_var_p(rnf)) or
            al_truthy(xae_t18b_eff_var_ok_p(gnf, rnf, v))):
            return xae_t18b_chk_pack_effs_loop(tail(eps), (tail(vars) if pairp(vars) else None), (tail(got_nfs) if pairp(got_nfs) else None), tail(req_es), tname, cstr, spec_str)
        else:
            return xae_raise(("Type error: pack-dyn: impl " + tname + " for " + cstr + " has effects " + xae_t18b_fmt_eff(gnf) + " incompatible with " + spec_str + " (" + xae_t18b_var_name(v) + " effect parameter " + ep + ")"))

# Checks impl effect list `got-nfs` against required `req-es` for a `:where` call constraint (Section 3.2 rule 12).
# local
def xae_t18b_chk_where_effs_loop(eps, vars, got_nfs, req_es, tname: str, cstr: str, fnm: str) -> bool:
    if ((not pairp(eps)) or (not pairp(req_es))):
        return True
    else:
        ep = head(eps)
        v = (head(vars) if pairp(vars) else sym("inv"))
        gnf = (head(got_nfs) if pairp(got_nfs) else None)
        rnf = xae_t18b_norm_eff(head(req_es), {})
        if (al_truthy(xae_t18b_nf_has_var_p(gnf)) or
            al_truthy(xae_t18b_nf_has_var_p(rnf)) or
            al_truthy(xae_t18b_eff_var_ok_p(gnf, rnf, v))):
            return xae_t18b_chk_where_effs_loop(tail(eps), (tail(vars) if pairp(vars) else None), (tail(got_nfs) if pairp(got_nfs) else None), tail(req_es), tname, cstr, fnm)
        else:
            return xae_raise(("Type error: impl " + tname + " for " + cstr + " has effects " + xae_t18b_fmt_eff(gnf) + " incompatible with " + xae_t18b_fmt_eff(rnf) + " required by " + fnm + " (" + xae_t18b_var_name(v) + " effect parameter " + ep + ")"))

# Matches concrete raw type `cty` against a single impl pattern `pat`, returning `(values ok binds)`.
# local
def xae_t18b_match_pat(pat, cty, binds):
    k = al_at(pat, 0)
    if al_eq(k, sym("var")):
        return (True, map_put(binds, al_at(pat, 1), cty))
    elif al_eq(k, sym("conc")):
        if (symbolp(cty) and (not (cty is None)) and al_equal(string_downcase(str(cty)), al_at(pat, 1))):
            return (True, binds)
        else:
            return (None, binds)
    elif al_eq(k, sym("ctor")):
        if (pairp(cty) and
            symbolp(head(cty)) and
            (not (head(cty) is None)) and
            al_equal(string_downcase(str(head(cty))), al_at(pat, 1)) and
            al_num_eq(xae_proper_list_len_loop(tail(cty), 0), xae_proper_list_len_loop(al_at(pat, 2), 0))):
            return (True, xae_t18b_zip_binds(al_at(pat, 2), tail(cty), binds))
        else:
            return (None, binds)
    else:
        return (None, binds)

# Binds each pattern variable name in `vars` to the corresponding concrete type argument in `args`.
def xae_t18b_zip_binds(vars, args, binds):
    if ((not pairp(vars)) or (not pairp(args))):
        return binds
    else:
        return xae_t18b_zip_binds(tail(vars), tail(args), map_put(binds, head(vars), head(args)))

# Matches a tuple of concrete types `ctys` against pattern tuple `pats`.
# local
def xae_t18b_match_pats(pats, ctys, binds):
    if ((pats is None) and (ctys is None)):
        return (True, binds)
    elif ((pats is None) or (ctys is None)):
        return (None, binds)
    else:
        ok, b1 = xae_t18b_match_pat(head(pats), head(ctys), binds)
        if al_truthy(ok):
            return xae_t18b_match_pats(tail(pats), tail(ctys), b1)
        else:
            return (None, binds)

# Finds the matching registered impl entry `(values key binds abinds)` for `(tname, ctys)` in `smap`.
# local
def xae_t18b_find_impl_entry(tname: str, ctys, smap):
    hit = xae_t18b_find_in_pats(al_map_get_or(smap, string_to_symbol(("__impl_pats:" + tname)), None), ctys)
    if (not (hit is None)):
        return hit
    elif (pairp(ctys) and (tail(ctys) is None) and symbolp(head(ctys)) and (not (head(ctys) is None))):
        rk = xae_trait_resolve_name(tname, string_downcase(str(head(ctys))), smap)
        if (rk is None):
            return None
        else:
            return [rk, {}, al_map_get_or(smap, string_to_symbol(("__impl_at:" + tname + ":" + rk)), {})]
    elif (pairp(ctys) and (tail(ctys) is None) and pairp(head(ctys)) and symbolp(head(head(ctys)))):
        hd = string_downcase(str(head(head(ctys))))
        rk = xae_trait_resolve_name(tname, hd, smap)
        if (rk is None):
            return None
        else:
            return [rk, {}, al_map_get_or(smap, string_to_symbol(("__impl_at:" + tname + ":" + rk)), {})]
    else:
        return None

# Scans `__impl_pats` entries for one matching `ctys`, returning `#(key binds abinds)` or nil.
# local
def xae_t18b_find_in_pats(entries, ctys):
    if (not pairp(entries)):
        return None
    else:
        e = head(entries)
        ok, b = xae_t18b_match_pats(al_at(e, 1), ctys, {})
        if al_truthy(ok):
            return [al_at(e, 0), b, al_at(e, 3)]
        else:
            return xae_t18b_find_in_pats(tail(entries), ctys)

# Resolves `Eff(tname, ctys)` as `(t . norm-eff-list)` when an impl matches, or `nil` when no impl exists.
def xae_t18b_eff_of(tname: str, ctys, smap, depth: int):
    if (depth > 16):
        return None
    else:
        hit = xae_t18b_find_impl_entry(tname, ctys, smap)
        if (hit is None):
            return None
        else:
            key = al_at(hit, 0)
            tbinds = al_at(hit, 1)
            ierec = smap.get(string_to_symbol(("__impl_eff:" + tname + ":" + key)))
            want = xae_proper_list_len_loop(xae_t18b_trait_eps(tname, smap), 0)
            if (ierec is None):
                return cons(True, xae_t18b_empty_eff_lists(want, None))
            elif al_eq(al_at(ierec, 0), sym("conc")):
                return cons(True, al_at(ierec, 1))
            else:
                wcons = al_at(ierec, 3)
                raw_ea = al_at(ierec, 4)
                esub = xae_t18b_solve_par_esub(wcons, tbinds, smap, al_wrap((depth + 1)), {})
                return cons(True, xae_t18b_eval_eff_list(raw_ea, esub, None))

# Builds a list of `n` empty (`!pure`) normalized effect lists.
# local
def xae_t18b_empty_eff_lists(n: int, acc):
    if (n <= 0):
        return acc
    else:
        return xae_t18b_empty_eff_lists(al_wrap((n - 1)), cons(None, acc))

# Evaluates each effect argument in `eargs` under `esub` into normalized cap lists.
# local
def xae_t18b_eval_eff_list(eargs, esub, acc):
    if (not pairp(eargs)):
        return reverse(acc)
    else:
        return xae_t18b_eval_eff_list(tail(eargs), esub, cons(xae_t18b_norm_eff(head(eargs), esub), acc))

# Solves determined effect parameters of a parameterized impl from its `:where` constraints via `xae-t18b-eff-of`.
# local
def xae_t18b_solve_par_esub(wcons, tbinds, smap, depth: int, acc):
    if (not pairp(wcons)):
        return acc
    else:
        c = head(wcons)
        if (not al_eq(al_at(c, 0), sym("trait"))):
            return xae_t18b_solve_par_esub(tail(wcons), tbinds, smap, depth, acc)
        else:
            targs, eargs, _b = xae_t18b_split_eff_args(al_at(c, 2))
            tr = al_at(c, 1)
            sub_targs = xae_t15_subst_many_list(targs, tbinds, None)
            effs = xae_t18b_eff_of(tr, sub_targs, smap, depth)
            return xae_t18b_solve_par_esub(tail(wcons), tbinds, smap, depth, (acc if (effs is None) else xae_t18b_bind_eff_vars(eargs, tail(effs), acc)))

# Unions resolved effect lists into `acc` for each bare effect variable in `eargs`.
# local
def xae_t18b_bind_eff_vars(eargs, effs, acc):
    if ((not pairp(eargs)) or (not pairp(effs))):
        return acc
    else:
        ea = head(eargs)
        return xae_t18b_bind_eff_vars(tail(eargs), tail(effs), (
            (
                lambda low:
                    (
                        lambda base:
                            (
                                acc
                                if (al_equal(base, "pure") or al_truthy(xae_cap_name_valid_p(base)))
                                else map_put(acc, low, xae_t18b_insert_all(head(effs), al_map_get_or(acc, low, None)))
                            )
                    )(al_sub(low, 1, al_len(low)))
            )(string_downcase(str(ea)))
            if al_truthy(xae_t18b_eff_atom_p(ea))
            else acc
        ))

# Audits a parameterized or plain `impl` during `xae-xat-audit-top-form`, passing the impl's `effset` to its methods.
def xae_t18b_audit_top_impl(args, smap) -> bool:
    if (not pairp(args)):
        return True
    else:
        isp = (
            al_bool((not al_truthy(xae_impl_plain_hdr_p(head(args), smap))))
            if al_truthy(xae_t15_impl_par_form_p(args))
            else None
        )
        items = (tail(tail(args)) if al_truthy(isp) else tail(args))
        if al_truthy(isp):
            _tps, eps, _cns, _wc = xae_parse_fn_tparams_loop(head(args), "impl", {}, None, None, None)
            return xae_t18b_audit_impl_defs(items, xae_tparam_set(eps, {}), smap)
        else:
            return xae_t18b_audit_impl_defs(items, {}, smap)

# Audits each `(def ...)` inside an impl using the enclosing impl's `effset`.
# local
def xae_t18b_audit_impl_defs(dfs, effset, smap) -> bool:
    if (not pairp(dfs)):
        return True
    else:
        d = head(dfs)
        if (pairp(d) and
            al_truthy(xae_impl_def_head_p(head(d))) and
            pairp(tail(d)) and
            pairp(tail(tail(d))) and
            pairp(tail(tail(tail(d))))):
            dargs = tail(d)
            params = head(tail(dargs))
            tpset = xae_implicit_tpset(smap)
            after = tail(tail(dargs))
            has_ret = xae_return_arrow_p(after)
            rpair = (
                xae_split_ret_refinement(head(tail(after)), smap, tpset)
                if al_truthy(has_ret)
                else cons(None, None)
            )
            rty = (xae_xat_decl_tyname(head(rpair), tpset, smap) if al_truthy(has_ret) else "")
            after1 = (tail(tail(after)) if al_truthy(has_ret) else after)
            rem = xae_split_defun_cap(after1, effset)
            cinfo = xae_split_contracts_loop(rem, None, None, None)
            reqs = append(xae_xat_param_preds(params, None), al_at(cinfo, 0))
            ens = (al_at(cinfo, 1) if (tail(rpair) is None) else cons(tail(rpair), al_at(cinfo, 1)))
            sh0 = xae_xat_shadow_params(params, {}, tpset, smap)
            xae_xat_audit_def_parts(al_at(cinfo, 3), reqs, ens, al_at(cinfo, 2), sh0, rty, smap, True)
        else:
            True
        return xae_t18b_audit_impl_defs(tail(dfs), effset, smap)

# Fast-path gate: true only when the program mentions `dyn`, `pack-dyn`, or any effect-parameterized trait.
# local
def xae_t18b_prog_needs_audit_p(forms, smap) -> bool:
    return al_or(
        xae_t18b_smap_has_eff_trait_p(map_keys(smap)),
        lambda: xae_t18b_forms_mention_dyn_p(forms)
    )

# Checks whether `smap` holds any `__trait_eff:*` key.
# local
def xae_t18b_smap_has_eff_trait_p(ks) -> bool:
    if (not pairp(ks)):
        return None
    elif al_truthy(xae_str_pfx_p(str(head(ks)), "__trait_eff:")):
        return True
    else:
        return xae_t18b_smap_has_eff_trait_p(tail(ks))

# Scans forms for any `dyn`, `pack-dyn`, or `|__struct_ dyn:...|` symbol (inside pairs or vectors).
# local
def xae_t18b_forms_mention_dyn_p(x) -> bool:
    if (symbolp(x) and (not (x is None))):
        low = string_downcase(str(x))
        return (
            True
            if al_equal(low, "dyn")
            else (True if al_equal(low, "pack-dyn") else xae_str_pfx_p(low, "__struct_ dyn:"))
        )
    elif vecp(x):
        return xae_t18b_vec_mention_dyn_p(x, 0, al_len(x))
    elif pairp(x):
        if (symbolp(head(x)) and
            (not (head(x) is None)) and
            al_truthy((lambda h: (al_equal(h, "quote") or al_equal(h, "quasiquote")))(string_downcase(str(head(x)))))):
            return xae_t18b_has_forged_dyn_p(tail(x))
        else:
            return al_or(xae_t18b_forms_mention_dyn_p(head(x)), lambda: xae_t18b_forms_mention_dyn_p(tail(x)))
    else:
        return None

# Scans vector elements for `dyn`, `pack-dyn`, or `|__struct_ dyn:...|`.
# local
def xae_t18b_vec_mention_dyn_p(v, i: int, n: int) -> bool:
    if (i >= n):
        return None
    elif al_truthy(xae_t18b_forms_mention_dyn_p(al_at(v, i))):
        return True
    else:
        return xae_t18b_vec_mention_dyn_p(v, al_wrap((i + 1)), n)

# True when `x` (symbol, vector, or pair tree) contains a forged `|__struct_ dyn:...|` tag symbol.
def xae_t18b_has_forged_dyn_p(x) -> bool:
    if (symbolp(x) and (not (x is None))):
        return xae_str_pfx_p(string_downcase(str(x)), "__struct_ dyn:")
    elif vecp(x):
        return xae_t18b_vec_forged_dyn_p(x, 0, al_len(x))
    elif pairp(x):
        return al_or(xae_t18b_has_forged_dyn_p(head(x)), lambda: xae_t18b_has_forged_dyn_p(tail(x)))
    else:
        return None

# Scans vector elements for a forged `|__struct_ dyn:...|` tag symbol.
# local
def xae_t18b_vec_forged_dyn_p(v, i: int, n: int) -> bool:
    if (i >= n):
        return None
    elif al_truthy(xae_t18b_has_forged_dyn_p(al_at(v, i))):
        return True
    else:
        return xae_t18b_vec_forged_dyn_p(v, al_wrap((i + 1)), n)

# Collects function signatures, struct constructors/accessors, and ADT constructors into `#(smap fsigs sctors saccs)`.
# local
def xae_t18b_collect_ctx(forms, smap):
    return xae_t18b_collect_ctx_loop(forms, smap, {}, {}, {})

# Spine loop populating static audit context maps from top-level forms.
# local
def xae_t18b_collect_ctx_loop(forms, smap, fsigs, sctors, saccs):
    if (not pairp(forms)):
        return [smap, fsigs, sctors, saccs, None]
    else:
        f = head(forms)
        h = (
            string_downcase(str(head(f)))
            if (pairp(f) and symbolp(head(f)) and (not (head(f) is None)))
            else ""
        )
        if al_equal(h, "progn"):
            return xae_t18b_collect_ctx_loop(append(tail(f), tail(forms)), smap, fsigs, sctors, saccs)
        elif ((al_equal(h, "struct") or al_equal(h, "defstruct")) and pairp(tail(f))):
            hi = xae_parse_type_hdr(head(tail(f)), "Struct error")
            sn = al_at(hi, 0)
            tps = al_at(hi, 2)
            mp = xae_split_mod_prefix(sn)
            mk = (head(mp) + "make-" + tail(mp))
            rfs = xae_defstruct_raw_fields(tail(tail(f)), xae_tparam_set(tps, {}), smap)
            ftys = xae_t18b_struct_ftys(rfs, None)
            sa2 = xae_t18b_add_struct_accs(sn, tps, rfs, saccs)
            return xae_t18b_collect_ctx_loop(tail(forms), smap, fsigs, map_put(sctors, mk, [sn, tps, ftys]), sa2)
        elif (al_equal(h, "data") and pairp(tail(f))):
            hi = xae_parse_type_hdr(head(tail(f)), "Data error")
            dn = al_at(hi, 0)
            tps = al_at(hi, 2)
            sc2 = xae_t18b_add_data_ctors(tail(tail(f)), dn, tps, sctors)
            return xae_t18b_collect_ctx_loop(tail(forms), smap, fsigs, sc2, saccs)
        elif (al_truthy(xae_impl_def_head_p((head(f) if pairp(f) else None))) and
            pairp(tail(f)) and
            pairp(tail(tail(f)))):
            hi = xae_parse_fn_hdr(head(tail(f)))
            fnm = string_downcase(str(al_at(hi, 0)))
            ptys = xae_t15_param_tys(nth(2, f), None)
            after = tail(tail(tail(f)))
            rty = (head(tail(after)) if al_truthy(xae_return_arrow_p(after)) else None)
            return xae_t18b_collect_ctx_loop(tail(forms), smap, map_put(fsigs, fnm, [fnm, al_at(hi, 1), al_at(hi, 3), ptys, rty, al_at(hi, 5), al_vec_get_or(hi, 6, None)]), sctors, saccs)
        else:
            return xae_t18b_collect_ctx_loop(tail(forms), smap, fsigs, sctors, saccs)

# Extracts raw field types (defaulting untyped fields to `nil`) from normalized struct raw fields.
# local
def xae_t18b_struct_ftys(rfs, acc):
    if (not pairp(rfs)):
        return reverse(acc)
    else:
        f = head(rfs)
        return xae_t18b_struct_ftys(tail(rfs), cons((head(tail(f)) if (pairp(f) and pairp(tail(f))) else None), acc))

# Registers struct field accessors `<sn>-<field>` -> `#(sn tps fty)` in `saccs`.
# local
def xae_t18b_add_struct_accs(sn: str, tps, rfs, acc):
    if (not pairp(rfs)):
        return acc
    else:
        f = head(rfs)
        fnm = (string_downcase(str(head(f))) if pairp(f) else string_downcase(str(f)))
        fty = (head(tail(f)) if (pairp(f) and pairp(tail(f))) else None)
        return xae_t18b_add_struct_accs(sn, tps, tail(rfs), (acc if (fty is None) else map_put(acc, (sn + "-" + fnm), [sn, tps, fty])))

# Registers ADT variant constructors into `sctors`.
# local
def xae_t18b_add_data_ctors(vs, dn: str, tps, acc):
    if (not pairp(vs)):
        return acc
    else:
        v = head(vs)
        if (symbolp(v) and (not (v is None))):
            return xae_t18b_add_data_ctors(tail(vs), dn, tps, map_put(acc, string_downcase(str(v)), [dn, tps, None]))
        elif (pairp(v) and symbolp(head(v)) and (not (head(v) is None))):
            ftys = xae_t18b_struct_ftys(tail(v), None)
            return xae_t18b_add_data_ctors(tail(vs), dn, tps, map_put(acc, string_downcase(str(head(v))), [dn, tps, ftys]))
        else:
            return xae_t18b_add_data_ctors(tail(vs), dn, tps, acc)

# Walks any surface type expression and validates every nested `(dyn ...)` against loaded traits in `smap`.
# local
def xae_t18b_audit_ty_expr(texpr, smap, tpset, effset) -> bool:
    if (not pairp(texpr)):
        return True
    elif al_truthy(xae_t18b_dyn_form_p(texpr)):
        xae_t18b_validate_dyn_type(tail(texpr), smap, tpset, effset)
        sp = xae_t18b_try_parse_dyn_spec(head(tail(texpr)))
        if (sp is None):
            return True
        else:
            return xae_t18b_audit_abind_tys(al_at(sp, 2), smap, tpset, effset)
    elif al_truthy(xae_t12_quote_type_p(texpr)):
        return True
    else:
        return xae_t18b_audit_ty_list(texpr, smap, tpset, effset)

# Walks a list of type subexpressions checking nested `(dyn ...)` forms.
# local
def xae_t18b_audit_ty_list(xs, smap, tpset, effset) -> bool:
    if (not pairp(xs)):
        return True
    else:
        xae_t18b_audit_ty_expr(head(xs), smap, tpset, effset)
        return xae_t18b_audit_ty_list(tail(xs), smap, tpset, effset)

# Walks bound types in `abinds` for nested `(dyn ...)` checks.
# local
def xae_t18b_audit_abind_tys(abinds, smap, tpset, effset) -> bool:
    if (not pairp(abinds)):
        return True
    else:
        xae_t18b_audit_ty_expr(tail(head(abinds)), smap, tpset, effset)
        return xae_t18b_audit_abind_tys(tail(abinds), smap, tpset, effset)

# Infers a conservative raw surface type for expression `e` under `env`, `tpset`, and audit `ctx`.
def xae_t18b_infer_ty(e, env, tpset, ctx):
    if (e is None):
        return None
    elif al_eq(e, True):
        return sym("bool")
    elif stringp(e):
        return sym("str")
    elif f64p(e):
        return sym("f64")
    elif numberp(e):
        if al_truthy(xae_fix61p(e)):
            return sym("i64")
        else:
            return sym("int")
    elif symbolp(e):
        return al_map_get_or(env, string_downcase(str(e)), None)
    elif (pairp(e) and al_truthy(xae_case_proper_p(e)) and symbolp(head(e)) and (not (head(e) is None))):
        return xae_t18b_infer_call(string_downcase(str(head(e))), tail(e), env, tpset, ctx)
    else:
        return None

# Joins two branch types, preserving an `(or ...)` union whenever either branch carries a `(dyn Trait)` type so
# opacity checks still see dyn values flowing through mixed-type conditionals.
# local
def xae_t18b_join_dyn(t1, t2, smap, tpset):
    if ((not (t1 is None)) and
        (not (t2 is None)) and
        al_equal(string_downcase(xae_format_sexp(t1)), string_downcase(xae_format_sexp(t2)))):
        return t1
    elif ((not (xae_t18b_dyn_trait_in(t1, smap, tpset, 0) is None)) or
        (not (xae_t18b_dyn_trait_in(t2, smap, tpset, 0) is None))):
        return [sym("or"), (sym("any") if (t1 is None) else t1), (sym("any") if (t2 is None) else t2)]
    else:
        return None

# Infers the shared raw surface type of an exhaustive `cond` under `xae-t18b-infer-ty`, keeping dyn unions.
# local
def xae_t18b_infer_cond(cls, env, tpset, ctx, first):
    if (not pairp(cls)):
        return None
    else:
        cl = head(cls)
        rem = tail(cls)
        if (not (pairp(cl) and al_truthy(xae_case_proper_p(cl)) and pairp(tail(cl)))):
            return None
        else:
            ty = xae_t18b_infer_seq(tail(cl), env, tpset, ctx)
            acc = (ty if (first is None) else xae_t18b_join_dyn(first, ty, al_at(ctx, 0), tpset))
            if (acc is None):
                return None
            elif (rem is None):
                if (symbolp(head(cl)) and
                    (not (head(cl) is None)) and
                    al_truthy((
                        lambda s:
                            ((al_equal(s, "t") or al_equal(s, "else")) and al_bool((not (s in env))))
                    )(string_downcase(str(head(cl)))))):
                    return acc
                elif (not (xae_t18b_dyn_trait_in(acc, al_at(ctx, 0), tpset, 0) is None)):
                    return [sym("?"), acc]
                else:
                    return None
            else:
                return xae_t18b_infer_cond(rem, env, tpset, ctx, acc)

# Infers the shared raw surface type of a `match` under `xae-t18b-infer-ty`, keeping dyn unions.
# local
def xae_t18b_infer_match(cls, env, tpset, ctx, first):
    if (not pairp(cls)):
        return first
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xae_case_proper_p(cl)) and pairp(tail(cl)))):
            return None
        else:
            env2 = xae_t18b_shadow_pat(head(cl), env)
            rest = tail(cl)
            body = (
                tail(tail(rest))
                if (pairp(rest) and
                    symbolp(head(rest)) and
                    (not (head(rest) is None)) and
                    al_equal(string_downcase(str(head(rest))), ":when") and
                    pairp(tail(rest)))
                else rest
            )
            ty = xae_t18b_infer_seq(body, env2, tpset, ctx)
            acc = (ty if (first is None) else xae_t18b_join_dyn(first, ty, al_at(ctx, 0), tpset))
            if (acc is None):
                return None
            else:
                return xae_t18b_infer_match(tail(cls), env, tpset, ctx, acc)

# Infers the joined raw surface type of a `case` form under `xae-t18b-infer-ty`, keeping dyn unions.
# local
def xae_t18b_infer_case(cls, env, tpset, ctx, first):
    if (not pairp(cls)):
        return first
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xae_case_proper_p(cl)) and pairp(tail(cl)))):
            return None
        else:
            ty = xae_t18b_infer_seq(tail(cl), env, tpset, ctx)
            acc = (ty if (first is None) else xae_t18b_join_dyn(first, ty, al_at(ctx, 0), tpset))
            if (acc is None):
                return None
            else:
                return xae_t18b_infer_case(tail(cls), env, tpset, ctx, acc)

# Infers the raw surface type of a call or special form for `pack-dyn` and `:where` auditing.
# local
def xae_t18b_infer_call(h: str, args, env, tpset, ctx):
    smap = al_at(ctx, 0)
    if al_equal(h, "quote"):
        if (not pairp(args)):
            return None
        elif al_eq(head(args), True):
            return sym("bool")
        elif (symbolp(head(args)) and (not (head(args) is None))):
            return sym("sym")
        elif f64p(head(args)):
            return sym("f64")
        elif stringp(head(args)):
            return sym("str")
        elif (numberp(head(args)) and al_truthy(xae_fix61p(head(args)))):
            return sym("i64")
        else:
            return None
    elif (al_equal(h, "pack-dyn") and pairp(args)):
        return [sym("dyn"), head(args)]
    elif (al_equal(h, "let") or al_equal(h, "let*") or al_equal(h, "par-let")):
        if pairp(args):
            return xae_t18b_infer_seq(tail(args), xae_t18b_bind_let_env(head(args), env, env, al_equal(h, "let*"), tpset, ctx), tpset, ctx)
        else:
            return None
    elif (al_equal(h, "progn") or al_equal(h, "with-arena") or al_equal(h, "catch-return")):
        return xae_t18b_infer_seq(args, env, tpset, ctx)
    elif (al_equal(h, "if") and al_num_eq(xae_proper_list_len_loop(args, 0), 3)):
        t1 = xae_t18b_infer_ty(head(tail(args)), env, tpset, ctx)
        t2 = xae_t18b_infer_ty(nth(2, args), env, tpset, ctx)
        if ((not (t1 is None)) and (nth(2, args) is None)):
            return [sym("?"), t1]
        elif ((head(tail(args)) is None) and (not (t2 is None))):
            return [sym("?"), t2]
        else:
            return xae_t18b_join_dyn(t1, t2, smap, tpset)
    elif (al_equal(h, "if") and al_num_eq(xae_proper_list_len_loop(args, 0), 2)):
        t1 = xae_t18b_infer_ty(head(tail(args)), env, tpset, ctx)
        if (not (xae_t18b_dyn_trait_in(t1, smap, tpset, 0) is None)):
            return [sym("?"), t1]
        else:
            return None
    elif al_equal(h, "cond"):
        return xae_t18b_infer_cond(args, env, tpset, ctx, None)
    elif (al_equal(h, "case") and pairp(args) and pairp(tail(args))):
        return xae_t18b_infer_case(tail(args), env, tpset, ctx, None)
    elif (al_equal(h, "match") and pairp(args) and pairp(tail(args))):
        return xae_t18b_infer_match(tail(args), env, tpset, ctx, None)
    elif (al_equal(h, "car") or
        al_equal(h, "first") or
        al_equal(h, "list-head-or") or
        al_equal(h, "cadr") or
        al_equal(h, "cdr") or
        al_equal(h, "rest") or
        al_equal(h, "cddr") or
        al_equal(h, "at") or
        al_equal(h, "vec-ref") or
        al_equal(h, "vec-get-or") or
        al_equal(h, "elt") or
        al_equal(h, "nth") or
        al_equal(h, "pvec-ref") or
        al_equal(h, "pvec-get") or
        al_equal(h, "pvec-get-or") or
        al_equal(h, "get") or
        al_equal(h, "map-get") or
        al_equal(h, "get-or") or
        al_equal(h, "map-get-or") or
        al_equal(h, "vec-set") or
        al_equal(h, "pvec-set") or
        al_equal(h, "pvec-push") or
        al_equal(h, "put") or
        al_equal(h, "map-put")):
        if (h in env):
            return None
        else:
            return xae_t18b_infer_coll(h, args, env, tpset, ctx)
    elif (h in env):
        return None
    elif (h in al_at(ctx, 2)):
        return xae_t18b_infer_ctor((al_at(ctx, 2)).get(h), args, env, tpset, ctx)
    elif (h in al_at(ctx, 3)):
        return xae_t18b_infer_acc((al_at(ctx, 3)).get(h), args, env, tpset, ctx)
    elif (h in al_at(ctx, 1)):
        return xae_t18b_infer_fn_call((al_at(ctx, 1)).get(h), args, env, tpset, ctx)
    else:
        return xae_t18b_infer_bi(h, args, env, tpset, ctx)

# Result type of an unshadowed builtin call, the table of the compiler's `xa-tr-builtin-ty` (trait Pass B), so a
# `pack-dyn` operand such as `(+ n 1)` or `(< a b)` (one a macro template often splices in) resolves the same
# receiver in both engines; nil for any other builtin.
# local
def xae_t18b_infer_bi(h: str, args, env, tpset, ctx):
    if (xae_str_index(h, ["len", "fx+", "fx-", "fx*", "fx/", "string-find", "int", "byte"], 0) >= 0):
        return sym("i64")
    elif (xae_str_index(h, ["cat", "str", "sub", "string-downcase", "string-upcase", "format-sexp"], 0) >= 0):
        return sym("str")
    elif al_equal(h, "sym"):
        return sym("sym")
    elif (xae_str_index(
        h,
        [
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
        ],
        0
    ) >= 0):
        return sym("bool")
    elif (xae_str_index(h, ["f64+", "f64-", "f64*", "f64/", "float"], 0) >= 0):
        return sym("f64")
    elif al_equal(h, "list"):
        return xae_t18b_uniform_list_ty(xae_t18b_infer_list(args, env, tpset, ctx, None), None)
    elif (xae_str_index(h, ["+", "-", "*"], 0) >= 0):
        tys = xae_t18b_infer_list(args, env, tpset, ctx, None)
        if al_truthy(xae_t18b_all_named_p(tys, "i64")):
            return sym("i64")
        elif al_truthy(xae_t18b_all_named_p(tys, "f64")):
            return sym("f64")
        else:
            return None
    else:
        return None

# True when every inferred type of `tys` is the named type `want` (case-insensitive), as `xa-tr-all-ty-p`.
# local
def xae_t18b_all_named_p(tys, want: str) -> bool:
    if (tys is None):
        return True
    elif (symbolp(head(tys)) and
        (not (head(tys) is None)) and
        al_equal(string_downcase(str(head(tys))), want)):
        return xae_t18b_all_named_p(tail(tys), want)
    else:
        return None

# `(list T)` when every element type of `tys` is known and they all agree, else nil, as `xa-tr-uniform-ty`.
# local
def xae_t18b_uniform_list_ty(tys, first):
    if (tys is None):
        if (first is None):
            return None
        else:
            return [sym("list"), first]
    elif (head(tys) is None):
        return None
    elif (first is None):
        return xae_t18b_uniform_list_ty(tail(tys), head(tys))
    elif al_equal(string_downcase(xae_format_sexp(head(tys))), string_downcase(xae_format_sexp(first))):
        return xae_t18b_uniform_list_ty(tail(tys), first)
    else:
        return None

# Looks up the field type of keyword `klow` in a parsed `(record ...)` field list, wrapping optional fields when `wrap-opt`.
def xae_t18b_rec_fty(fields, klow: str, wrap_opt: bool):
    if (not pairp(fields)):
        return None
    elif al_equal(al_at(head(fields), 0), klow):
        if (al_truthy(wrap_opt) and al_truthy(al_at(head(fields), 1))):
            return [sym("?"), al_at(head(fields), 2)]
        else:
            return al_at(head(fields), 2)
    else:
        return xae_t18b_rec_fty(tail(fields), klow, wrap_opt)

# Extracts a lowercase keyword string from a literal `':k` or `:k` expression, or "".
# local
def xae_t18b_lit_kw(e) -> str:
    k = (
        head(tail(e))
        if (pairp(e) and
            symbolp(head(e)) and
            al_equal(string_downcase(str(head(e))), "quote") and
            pairp(tail(e)) and
            (tail(tail(e)) is None))
        else e
    )
    if (symbolp(k) and (not (k is None)) and al_truthy(xae_t15_kw_sym_p(string_downcase(str(k))))):
        return string_downcase(str(k))
    else:
        return ""

# Infers element/container result type for standard collection read/update builtins after expanding aliases.
# local
def xae_t18b_infer_coll(h: str, args, env, tpset, ctx):
    if (not pairp(args)):
        return None
    else:
        ct0 = xae_t18b_infer_ty(head(args), env, tpset, ctx)
        ct = (None if (ct0 is None) else xae_expand_type(ct0, al_at(ctx, 0), tpset, {}, {}))
        ch = (
            xae_unbang_type_str(head(ct))
            if (pairp(ct) and symbolp(head(ct)) and (not (head(ct) is None)))
            else ""
        )
        if (ct is None):
            return None
        elif (al_equal(h, "car") or
            al_equal(h, "first") or
            al_equal(h, "list-head-or") or
            al_equal(h, "cadr")):
            if ((al_equal(ch, "list") or al_equal(ch, "pair")) and pairp(tail(ct))):
                return head(tail(ct))
            else:
                return None
        elif (al_equal(h, "cdr") or al_equal(h, "rest") or al_equal(h, "cddr")):
            if al_equal(ch, "list"):
                return ct
            elif (al_equal(ch, "pair") and pairp(tail(tail(ct)))):
                return nth(2, ct)
            else:
                return None
        elif (al_equal(h, "at") or
            al_equal(h, "vec-ref") or
            al_equal(h, "vec-get-or") or
            al_equal(h, "elt") or
            al_equal(h, "nth") or
            al_equal(h, "pvec-ref") or
            al_equal(h, "pvec-get") or
            al_equal(h, "pvec-get-or")):
            if ((al_equal(ch, "vec") or al_equal(ch, "vector") or al_equal(ch, "pvec") or al_equal(ch, "list")) and
                pairp(tail(ct))):
                return head(tail(ct))
            elif ((al_equal(ch, "tuple") or al_equal(ch, "pair")) and
                pairp(tail(args)) and
                al_truthy(integerp(head(tail(args)))) and
                (head(tail(args)) >= 0)):
                slots = tail(ct)
                if (head(tail(args)) < xae_proper_list_len_loop(slots, 0)):
                    return nth(head(tail(args)), slots)
                else:
                    return None
            else:
                return None
        elif (al_equal(h, "get") or
            al_equal(h, "map-get") or
            al_equal(h, "get-or") or
            al_equal(h, "map-get-or")):
            is_or = (al_equal(h, "get-or") or al_equal(h, "map-get-or"))
            if (al_equal(ch, "map") and pairp(tail(tail(ct)))):
                if al_truthy(is_or):
                    return nth(2, ct)
                else:
                    return [sym("?"), nth(2, ct)]
            elif (al_truthy(xae_t15_record_head_p(ch)) and pairp(tail(args))):
                kw = xae_t18b_lit_kw(head(tail(args)))
                if al_equal(kw, ""):
                    return None
                else:
                    return xae_t18b_rec_fty(al_at(xae_t15_parse_record(ct), 1), kw, al_bool((not al_truthy(is_or))))
            else:
                return None
        elif (al_equal(h, "vec-set") or
            al_equal(h, "pvec-set") or
            al_equal(h, "pvec-push") or
            al_equal(h, "put") or
            al_equal(h, "map-put")):
            return ct0
        else:
            return None

# local
def xae_t18b_infer_ctor(crec, args, env, tpset, ctx):
    sn = al_at(crec, 0)
    tps = al_at(crec, 1)
    ftys = al_at(crec, 2)
    if (tps is None):
        return string_to_symbol(sn)
    else:
        ctpset = xae_tparam_set(tps, {})
        atys = xae_t18b_infer_list(args, env, tpset, ctx, None)
        ok, b = xae_t15_match_ty_list(ftys, atys, ctpset, al_at(ctx, 0), {})
        if (al_truthy(ok) and al_truthy(xae_t12s_subset_map_p(tps, b))):
            return cons(string_to_symbol(sn), xae_t18b_lookup_tps(tps, b, None))
        else:
            return None

# Infers the field type of a struct accessor call `(Box-v b)`.
# local
def xae_t18b_infer_acc(arec, args, env, tpset, ctx):
    if (not (pairp(args) and (tail(args) is None))):
        return None
    else:
        sn = al_at(arec, 0)
        tps = al_at(arec, 1)
        fty = al_at(arec, 2)
        if (tps is None):
            return fty
        else:
            vt = xae_t18b_infer_ty(head(args), env, tpset, ctx)
            if (pairp(vt) and
                symbolp(head(vt)) and
                al_equal(string_downcase(str(head(vt))), sn) and
                al_num_eq(xae_proper_list_len_loop(tail(vt), 0), xae_proper_list_len_loop(tps, 0))):
                return xae_t15_subst_many(fty, xae_t18b_zip_binds(tps, tail(vt), {}))
            else:
                return None

# Infers the return type of a call to a top-level typed `def`.
# local
def xae_t18b_infer_fn_call(sig, args, env, tpset, ctx):
    tps = al_at(sig, 1)
    rty = al_at(sig, 4)
    if (rty is None):
        return None
    elif (tps is None):
        return rty
    else:
        ftpset = xae_tparam_set(tps, {})
        atys = xae_t18b_infer_list(args, env, tpset, ctx, None)
        ok, b = xae_t15_match_ty_list(al_at(sig, 3), atys, ftpset, al_at(ctx, 0), {})
        if (al_truthy(ok) and al_truthy(xae_t12s_subset_map_p(tps, b))):
            return xae_t15_subst_many(rty, b)
        else:
            return None

# Looks up each type parameter in `b`, preserving order.
# local
def xae_t18b_lookup_tps(tps, b, acc):
    if (not pairp(tps)):
        return reverse(acc)
    else:
        return xae_t18b_lookup_tps(tail(tps), b, cons(b.get(head(tps)), acc))

# Infers raw types across an argument list.
# local
def xae_t18b_infer_list(es, env, tpset, ctx, acc):
    if (not pairp(es)):
        return reverse(acc)
    else:
        return xae_t18b_infer_list(tail(es), env, tpset, ctx, cons(xae_t18b_infer_ty(head(es), env, tpset, ctx), acc))

# Infers the type of the last expression in a sequence.
# local
def xae_t18b_infer_seq(es, env, tpset, ctx):
    if (not pairp(es)):
        return None
    elif (tail(es) is None):
        return xae_t18b_infer_ty(head(es), env, tpset, ctx)
    else:
        return xae_t18b_infer_seq(tail(es), env, tpset, ctx)

# Extends `env` with raw types from `let`/`let*`/`par-let` bindings.
# local
def xae_t18b_bind_let_env(bnds, outer, cur, is_star: bool, tpset, ctx):
    if (not pairp(bnds)):
        return cur
    else:
        b = head(bnds)
        renv = (cur if al_truthy(is_star) else outer)
        if (not (pairp(b) and pairp(tail(b)))):
            return xae_t18b_bind_let_env(tail(bnds), outer, cur, is_star, tpset, ctx)
        else:
            lhs = head(b)
            if (pairp(lhs) and symbolp(head(lhs)) and (not (head(lhs) is None)) and pairp(tail(lhs))):
                return xae_t18b_bind_let_env(tail(bnds), outer, map_put(cur, string_downcase(str(head(lhs))), head(tail(lhs))), is_star, tpset, ctx)
            elif (symbolp(lhs) and (not (lhs is None))):
                return xae_t18b_bind_let_env(tail(bnds), outer, map_put(cur, string_downcase(str(lhs)), xae_t18b_infer_ty(head(tail(b)), renv, tpset, ctx)), is_star, tpset, ctx)
            else:
                return xae_t18b_bind_let_env(tail(bnds), outer, cur, is_star, tpset, ctx)

# Extends `env` with parameter types from a `((x T) ...)` parameter list (untyped params shadow with `nil`).
# local
def xae_t18b_bind_params_env(ps, env):
    if (not pairp(ps)):
        return env
    else:
        p = head(ps)
        if (pairp(p) and symbolp(head(p)) and (not (head(p) is None)) and pairp(tail(p))):
            return xae_t18b_bind_params_env(tail(ps), map_put(env, string_downcase(str(head(p))), head(tail(p))))
        elif (symbolp(p) and (not (p is None))):
            return xae_t18b_bind_params_env(tail(ps), map_put(env, string_downcase(str(p)), None))
        else:
            return xae_t18b_bind_params_env(tail(ps), env)

# Checks whether generic type variable `tp` is constrained by trait `want-tr` (directly or via supertrait).
# local
def xae_t18b_tp_has_trait_p(tp: str, want_tr: str, cns, wcons, smap) -> bool:
    return al_or(
        xae_t18b_traits_cover_p(xae_tcon_traits_of(cns, tp), want_tr, smap, 0),
        lambda: xae_t18b_wcons_cover_p(wcons, tp, want_tr, smap)
    )

# True when any trait in `trs` equals `want` or inherits `want` as a supertrait.
# local
def xae_t18b_traits_cover_p(trs, want: str, smap, depth: int) -> bool:
    if ((not pairp(trs)) or (depth > 16)):
        return None
    elif al_equal(head(trs), want):
        return True
    else:
        trec = xae_lookup_trait(head(trs), smap)
        sups = (None if (trec is None) else al_at(trec, 3))
        if al_truthy(xae_t18b_traits_cover_p(sups, want, smap, al_wrap((depth + 1)))):
            return True
        else:
            return xae_t18b_traits_cover_p(tail(trs), want, smap, depth)

# True when any `:where` trait constraint on bare `tp` covers `want-tr`.
# local
def xae_t18b_wcons_cover_p(wcons, tp: str, want_tr: str, smap) -> bool:
    if (not pairp(wcons)):
        return None
    else:
        c = head(wcons)
        if (al_eq(al_at(c, 0), sym("trait")) and
            al_truthy((
                lambda ta:
                    (
                        pairp(ta) and
                        (
                            al_bool((tail(ta) is None)) and
                            (symbolp(head(ta)) and al_equal(string_downcase(str(head(ta))), tp))
                        )
                    )
            )(xae_t18b_strip_eff_args(al_at(c, 2)))) and
            al_truthy(xae_t18b_traits_cover_p([al_at(c, 1)], want_tr, smap, 0))):
            return True
        else:
            return xae_t18b_wcons_cover_p(tail(wcons), tp, want_tr, smap)

# Finds concrete `:where (tname tp E ...)` effect args for generic type variable `tp`, or nil if none.
# local
def xae_t18b_wcon_effs_of(wcons, tp: str, tname: str):
    if (not pairp(wcons)):
        return None
    else:
        c = head(wcons)
        if (al_eq(al_at(c, 0), sym("trait")) and al_equal(al_at(c, 1), tname)):
            ta, ea, _b = xae_t18b_split_eff_args(al_at(c, 2))
            if (pairp(ta) and
                (tail(ta) is None) and
                symbolp(head(ta)) and
                al_equal(string_downcase(str(head(ta))), tp)):
                return cons(True, ea)
            else:
                return xae_t18b_wcon_effs_of(tail(wcons), tp, tname)
        else:
            return xae_t18b_wcon_effs_of(tail(wcons), tp, tname)

# Checks static `pack-dyn` rules (known receiver type, impl existence, effect variance, assoc type equality).
# local
def xae_t18b_audit_pack_dyn(args, env, tpset, effset, cns, wcons, ctx) -> bool:
    if (not (pairp(args) and pairp(tail(args)) and (tail(tail(args)) is None))):
        return xae_raise("Type error: pack-dyn expects (pack-dyn dyn-spec expr)")
    else:
        smap = al_at(ctx, 0)
        spec = head(args)
        sp = xae_t18b_parse_dyn_spec(spec)
        tname = al_at(sp, 0)
        eargs = al_at(sp, 1)
        abinds = al_at(sp, 2)
        _kt = (
            xae_raise(("Type error: unknown trait " + tname + " in a dyn type"))
            if (xae_lookup_trait(tname, smap) is None)
            else True
        )
        _vd = xae_t18b_validate_dyn_type([spec], smap, tpset, effset)
        _ea = xae_t18b_audit_expr(head(tail(args)), env, tpset, effset, cns, wcons, ctx)
        cty0 = xae_t18b_infer_ty(head(tail(args)), env, tpset, ctx)
        if ((cty0 is None) or (symbolp(cty0) and al_equal(string_downcase(str(cty0)), "any"))):
            return xae_raise(("Type error: pack-dyn needs a statically known receiver type for trait " + tname + "; annotate the operand"))
        else:
            cty = xae_expand_type(cty0, smap, tpset, {}, {})
            if (symbolp(cty) and (string_downcase(str(cty)) in tpset)):
                tp = string_downcase(str(cty))
                if (not al_truthy(xae_t18b_tp_has_trait_p(tp, tname, cns, wcons, smap))):
                    return xae_raise(("Type error: type " + tp + " does not implement trait " + tname))
                else:
                    wres = xae_t18b_wcon_effs_of(wcons, tp, tname)
                    if (wres is None):
                        return True
                    else:
                        eps = xae_t18b_trait_eps(tname, smap)
                        vars = xae_t18b_trait_vars(tname, smap)
                        want = xae_proper_list_len_loop(eps, 0)
                        gnfs = xae_t18b_norm_eff_list(xae_t18b_pad_effs(tail(wres), want), None)
                        req = xae_t18b_pad_effs(eargs, want)
                        spec_str = string_downcase(xae_format_sexp([sym("dyn"), spec]))
                        return xae_t18b_chk_pack_effs_loop(eps, vars, gnfs, req, tname, tp, spec_str)
            else:
                return xae_t18b_chk_pack_conc(tname, spec, eargs, abinds, cty, smap)

# Checks concrete receiver type `cty` against `(dyn spec)`: impls (incl. supers), effect variance, and assoc types.
# local
def xae_t18b_chk_pack_conc(tname: str, spec, eargs, abinds, cty, smap) -> bool:
    cstr = string_downcase(xae_format_sexp(cty))
    spec_str = string_downcase(xae_format_sexp([sym("dyn"), spec]))
    eps = xae_t18b_trait_eps(tname, smap)
    vars = xae_t18b_trait_vars(tname, smap)
    padded = xae_t18b_pad_effs(eargs, xae_proper_list_len_loop(eps, 0))
    effs = xae_t18b_eff_of(tname, [cty], smap, 0)
    if (effs is None):
        return xae_raise(("Type error: type " + cstr + " does not implement trait " + tname))
    else:
        xae_t18b_chk_pack_effs_loop(eps, vars, tail(effs), padded, tname, cstr, spec_str)
        xae_t18b_chk_pack_supers(xae_t18b_dfs_traits(tname, smap), cty, cstr, smap)
        return xae_t18b_chk_pack_assocs(abinds, xae_t18b_all_dyn_assocs(tname, smap), tname, cty, cstr, spec_str, smap)

# Checks that concrete type `cty` implements every supertrait in `trs`.
# local
def xae_t18b_chk_pack_supers(trs, cty, cstr: str, smap) -> bool:
    if (not pairp(trs)):
        return True
    elif (xae_t18b_find_impl_entry(head(trs), [cty], smap) is None):
        return xae_raise(("Type error: type " + cstr + " does not implement trait " + head(trs)))
    else:
        return xae_t18b_chk_pack_supers(tail(trs), cty, cstr, smap)

# Checks every `(= (A) T)` binding in `abinds` matches `cty`'s impl binding for `A`.
# local
def xae_t18b_chk_pack_assocs(abinds, amap, tname: str, cty, cstr: str, spec_str: str, smap) -> bool:
    if (not pairp(abinds)):
        return True
    else:
        anm = head(head(abinds))
        req_ty = xae_expand_type(tail(head(abinds)), smap, {}, {}, {})
        otr = al_map_get_or(amap, anm, tname)
        hit = xae_t18b_find_impl_entry(otr, [cty], smap)
        raw_got = (None if (hit is None) else (al_at(hit, 2)).get(anm))
        if (raw_got is None):
            return xae_t18b_chk_pack_assocs(tail(abinds), amap, tname, cty, cstr, spec_str, smap)
        else:
            sub_got = xae_t15_subst_many(raw_got, al_at(hit, 1))
            got_ty = xae_expand_type(sub_got, smap, {}, {}, {})
            gs = string_downcase(xae_format_sexp(got_ty))
            rs = string_downcase(xae_format_sexp(req_ty))
            if (not al_equal(gs, rs)):
                return xae_raise(("Type error: pack-dyn: impl " + tname + " for " + cstr + " binds " + anm + " to " + gs + ", but " + spec_str + " requires " + rs))
            else:
                return xae_t18b_chk_pack_assocs(tail(abinds), amap, tname, cty, cstr, spec_str, smap)

# Checks concrete `:where (Tr ... E ...)` effect bounds on a call to a constrained generic `fnm`.
# local
def xae_t18b_audit_where_call(fnm: str, sig, args, env, tpset, ctx) -> bool:
    wcons = al_at(sig, 6)
    if (wcons is None):
        return True
    else:
        smap = al_at(ctx, 0)
        ftps = al_at(sig, 1)
        ftpset = xae_tparam_set(ftps, {})
        atys = xae_t18b_infer_list(args, env, tpset, ctx, None)
        ok, b = xae_t15_match_ty_list(al_at(sig, 3), atys, ftpset, smap, {})
        if (not al_truthy(ok)):
            return True
        else:
            return xae_t18b_chk_where_list(wcons, b, fnm, tpset, smap)

# Walks `:where` constraints checking each trait constraint whose target types are concrete against concrete `E`.
# local
def xae_t18b_chk_where_list(wcons, binds, fnm: str, outer_tpset, smap) -> bool:
    if (not pairp(wcons)):
        return True
    else:
        c = head(wcons)
        if al_eq(al_at(c, 0), sym("trait")):
            targs, eargs, _b = xae_t18b_split_eff_args(al_at(c, 2))
            tr = al_at(c, 1)
            eps = xae_t18b_trait_eps(tr, smap)
            vars = xae_t18b_trait_vars(tr, smap)
            if pairp(eps):
                stargs = xae_t15_subst_many_list(targs, binds, None)
                ctys = xae_t18b_expand_ty_list(stargs, smap, outer_tpset, None)
                if al_truthy(xae_t18b_all_conc_tys_p(ctys, outer_tpset)):
                    padded = xae_t18b_pad_effs(eargs, xae_proper_list_len_loop(eps, 0))
                    effs = xae_t18b_eff_of(tr, ctys, smap, 0)
                    cstr = (
                        string_downcase(xae_format_sexp(head(ctys)))
                        if (pairp(ctys) and (tail(ctys) is None))
                        else string_downcase(xae_format_sexp(ctys))
                    )
                    if (effs is None):
                        True
                    else:
                        xae_t18b_chk_where_effs_loop(eps, vars, tail(effs), padded, tr, cstr, fnm)
                else:
                    True
            else:
                True
        else:
            True
        return xae_t18b_chk_where_list(tail(wcons), binds, fnm, outer_tpset, smap)

# Expands aliases across a list of types for concrete `:where` checking.
# local
def xae_t18b_expand_ty_list(xs, smap, tpset, acc):
    if (not pairp(xs)):
        return reverse(acc)
    else:
        return xae_t18b_expand_ty_list(tail(xs), smap, tpset, cons(xae_expand_type(head(xs), smap, tpset, {}, {}), acc))

# True when every type in `xs` is non-nil and not an open type parameter in `tpset`.
# local
def xae_t18b_all_conc_tys_p(xs, tpset) -> bool:
    if (not pairp(xs)):
        return True
    elif ((head(xs) is None) or (symbolp(head(xs)) and (string_downcase(str(head(xs))) in tpset))):
        return None
    else:
        return xae_t18b_all_conc_tys_p(tail(xs), tpset)

# Conservatively shadows pattern-bound variable symbols in `env` so a match arm body never inherits a shadowed outer type.
# local
def xae_t18b_shadow_pat(pat, env):
    if (symbolp(pat) and (not (pat is None))):
        s = string_downcase(str(pat))
        if (al_equal(s, "_") or al_equal(s, "t") or al_equal(s, "nil") or al_truthy(xae_t15_kw_sym_p(s))):
            return env
        else:
            return map_put(env, s, None)
    elif (not (pairp(pat) and symbolp(head(pat)) and (not (head(pat) is None)))):
        return env
    else:
        hn = string_downcase(str(head(pat)))
        if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
            return env
        elif (al_equal(hn, ":") and pairp(tail(pat))):
            return xae_t18b_shadow_pat(head(tail(pat)), env)
        elif al_equal(hn, "record"):
            it = xae_t18_rec_extract_items(tail(pat), None, None)
            return xae_t18b_shadow_pat_list(tail(it), xae_t18b_shadow_pat_list(head(it), env))
        else:
            return xae_t18b_shadow_pat_list(tail(pat), env)

# Applies `xae-t18b-shadow-pat` across a list of sub-patterns or binder symbols.
# local
def xae_t18b_shadow_pat_list(ps, env):
    if (not pairp(ps)):
        return env
    else:
        return xae_t18b_shadow_pat_list(tail(ps), xae_t18b_shadow_pat(head(ps), env))

# Audits `if-some`/`when-some` bindings and branches in `xae-t18b-audit-expr`, peeling `(? T)` on bound values.
# local
def xae_t18b_audit_some(h: str, args, env, tpset, effset, cns, wcons, ctx) -> bool:
    if (not (pairp(args) and pairp(tail(args)))):
        return True
    else:
        sp = xae_t18_parse_some(h, args)
        env2 = xae_t18b_audit_some_bnds(al_at(sp, 0), env, tpset, effset, cns, wcons, ctx)
        if al_equal(h, "if-some"):
            xae_t18b_audit_expr(al_at(sp, 1), env2, tpset, effset, cns, wcons, ctx)
            if al_truthy(al_at(sp, 2)):
                return xae_t18b_audit_expr(al_at(sp, 3), env, tpset, effset, cns, wcons, ctx)
            else:
                return True
        else:
            return xae_t18b_audit_exprs(al_at(sp, 1), env2, tpset, effset, cns, wcons, ctx)

# Audits sequential `if-some`/`when-some` bindings and extends `env` with non-nil inferred or declared types.
# local
def xae_t18b_audit_some_bnds(bnds, env, tpset, effset, cns, wcons, ctx):
    if (not pairp(bnds)):
        return env
    else:
        b = head(bnds)
        var = string_downcase(str(al_at(b, 0)))
        dty = al_at(b, 1)
        init = al_at(b, 2)
        _a = (True if (dty is None) else xae_t18b_audit_ty_expr(dty, al_at(ctx, 0), tpset, effset))
        _e = xae_t18b_audit_expr(init, env, tpset, effset, cns, wcons, ctx)
        ity = (dty if (not (dty is None)) else xae_t18b_infer_ty(init, env, tpset, ctx))
        nt = (
            head(tail(ity))
            if (pairp(ity) and
                symbolp(head(ity)) and
                (not (head(ity) is None)) and
                al_equal(string_downcase(str(head(ity))), "?") and
                pairp(tail(ity)))
            else ity
        )
        return xae_t18b_audit_some_bnds(tail(bnds), map_put(env, var, nt), tpset, effset, cns, wcons, ctx)

# Audits `if-match`/`when-match` scrutinee, pattern opacity, record defaults, and branches.
# local
def xae_t18b_audit_ifmatch(h: str, args, env, tpset, effset, cns, wcons, ctx) -> bool:
    if (not (pairp(args) and pairp(tail(args)) and pairp(tail(tail(args))))):
        return True
    else:
        sp = xae_t18_parse_ifmatch(h, args)
        pat = al_at(sp, 0)
        scrut = al_at(sp, 1)
        _s = xae_t18b_audit_expr(scrut, env, tpset, effset, cns, wcons, ctx)
        sty = xae_t18b_infer_ty(scrut, env, tpset, ctx)
        _op = xae_t18b_chk_pat_opaque(pat, sty, 1, al_at(ctx, 0), tpset, ctx)
        _df = xae_t18_walk_pat_dflts(
            pat,
            (lambda de: xae_t18b_audit_expr(de, env, tpset, effset, cns, wcons, ctx))
        )
        env2 = xae_t18b_shadow_pat(pat, env)
        if al_equal(h, "if-match"):
            xae_t18b_audit_expr(al_at(sp, 2), env2, tpset, effset, cns, wcons, ctx)
            if al_truthy(al_at(sp, 3)):
                return xae_t18b_audit_expr(al_at(sp, 4), env, tpset, effset, cns, wcons, ctx)
            else:
                return True
        else:
            return xae_t18b_audit_exprs(al_at(sp, 2), env2, tpset, effset, cns, wcons, ctx)

# Walks one expression checking `(pack-dyn ...)`, forged `|__struct_ dyn:...|` tags (quoted or quasiquoted data
# included, as the compiler's `xa-trdyn-chk-forge`), opacity, `:where` calls, nested `(dyn ...)` and quasiquote holes.
# local
def xae_t18b_audit_expr(e, env, tpset, effset, cns, wcons, ctx) -> bool:
    if vecp(e):
        if al_truthy(xae_t18b_has_forged_dyn_p(e)):
            return xae_raise("Type error: dyn values are built only by pack-dyn")
        else:
            return True
    elif (not (pairp(e) and al_truthy(xae_case_proper_p(e)))):
        return True
    else:
        hd = head(e)
        args = tail(e)
        if (not (symbolp(hd) and (not (hd is None)))):
            return xae_t18b_audit_exprs(e, env, tpset, effset, cns, wcons, ctx)
        else:
            h = string_downcase(str(hd))
            if (al_equal(h, "quote") or al_equal(h, "quasiquote")):
                if al_truthy(xae_t18b_has_forged_dyn_p(args)):
                    return xae_raise("Type error: dyn values are built only by pack-dyn")
                elif al_equal(h, "quasiquote"):
                    return xae_t18b_audit_exprs(xae_t12_qq_code(e), env, tpset, effset, cns, wcons, ctx)
                else:
                    return True
            elif al_equal(h, "__xa_vec_lit"):
                if al_truthy(xae_t18b_has_forged_dyn_p(args)):
                    return xae_raise("Type error: dyn values are built only by pack-dyn")
                else:
                    return True
            elif al_equal(h, "pack-dyn"):
                return xae_t18b_audit_pack_dyn(args, env, tpset, effset, cns, wcons, ctx)
            elif (al_equal(h, "vec") and
                pairp(args) and
                pairp(head(args)) and
                symbolp(head(head(args))) and
                al_equal(string_downcase(str(head(head(args)))), "quote") and
                pairp(tail(head(args))) and
                symbolp(head(tail(head(args)))) and
                al_truthy(xae_str_pfx_p(string_downcase(str(head(tail(head(args))))), "__struct_ dyn:"))):
                return xae_raise("Type error: dyn values are built only by pack-dyn")
            elif (al_equal(h, "let") or al_equal(h, "let*") or al_equal(h, "par-let")):
                if pairp(args):
                    env2 = xae_t18b_audit_let_bnds(head(args), env, env, al_equal(h, "let*"), tpset, effset, cns, wcons, ctx)
                    return xae_t18b_audit_exprs(tail(args), env2, tpset, effset, cns, wcons, ctx)
                else:
                    return True
            elif al_equal(h, "lambda"):
                return xae_t18b_audit_lambda(args, env, tpset, effset, cns, wcons, ctx)
            elif (al_equal(h, "bind") or al_equal(h, "mv-let")):
                if (pairp(args) and pairp(tail(args))):
                    xae_t18b_audit_param_tys(head(args), al_at(ctx, 0), tpset, effset)
                    xae_t18b_audit_expr(head(tail(args)), env, tpset, effset, cns, wcons, ctx)
                    return xae_t18b_audit_exprs(tail(tail(args)), xae_t18b_bind_params_env(head(args), env), tpset, effset, cns, wcons, ctx)
                else:
                    return True
            elif al_equal(h, "cond"):
                return xae_t18b_audit_cond(args, env, tpset, effset, cns, wcons, ctx)
            elif al_equal(h, "case"):
                if pairp(args):
                    xae_t18b_audit_expr(head(args), env, tpset, effset, cns, wcons, ctx)
                    return xae_t18b_audit_case_cls(tail(args), env, tpset, effset, cns, wcons, ctx)
                else:
                    return True
            elif al_equal(h, "match"):
                if pairp(args):
                    _s = xae_t18b_audit_expr(head(args), env, tpset, effset, cns, wcons, ctx)
                    sty = xae_t18b_infer_ty(head(args), env, tpset, ctx)
                    return xae_t18b_audit_match_cls(tail(args), sty, 1, env, tpset, effset, cns, wcons, ctx)
                else:
                    return True
            elif al_equal(h, "recv-match"):
                return xae_t18b_audit_match_cls(args, None, 1, env, tpset, effset, cns, wcons, ctx)
            elif (al_equal(h, "if-some") or al_equal(h, "when-some")):
                return xae_t18b_audit_some(h, args, env, tpset, effset, cns, wcons, ctx)
            elif (al_equal(h, "if-match") or al_equal(h, "when-match")):
                return xae_t18b_audit_ifmatch(h, args, env, tpset, effset, cns, wcons, ctx)
            else:
                xae_t18b_audit_exprs(args, env, tpset, effset, cns, wcons, ctx)
                xae_t18b_chk_bi_opaque(h, args, env, tpset, ctx)
                if ((not (h in env)) and (h in al_at(ctx, 1))):
                    return xae_t18b_audit_where_call(h, (al_at(ctx, 1)).get(h), args, env, tpset, ctx)
                else:
                    return True

# Audits a sequence of expressions.
# local
def xae_t18b_audit_exprs(es, env, tpset, effset, cns, wcons, ctx) -> bool:
    if (not pairp(es)):
        return True
    else:
        xae_t18b_audit_expr(head(es), env, tpset, effset, cns, wcons, ctx)
        return xae_t18b_audit_exprs(tail(es), env, tpset, effset, cns, wcons, ctx)

# Audits `let`/`let*`/`par-let` binding annotations and initializers, returning the extended type env.
# local
def xae_t18b_audit_let_bnds(bnds, outer, cur, is_star: bool, tpset, effset, cns, wcons, ctx):
    if (not pairp(bnds)):
        return cur
    else:
        b = head(bnds)
        renv = (cur if al_truthy(is_star) else outer)
        if (not (pairp(b) and pairp(tail(b)))):
            return xae_t18b_audit_let_bnds(tail(bnds), outer, cur, is_star, tpset, effset, cns, wcons, ctx)
        else:
            lhs = head(b)
            if (pairp(lhs) and pairp(tail(lhs))):
                xae_t18b_audit_ty_expr(head(tail(lhs)), al_at(ctx, 0), tpset, effset)
            else:
                True
            xae_t18b_audit_exprs(tail(b), renv, tpset, effset, cns, wcons, ctx)
            next = (map_put(cur, string_downcase(str(head(lhs))), head(tail(lhs))) if (pairp(lhs) and symbolp(head(lhs)) and (not (head(lhs) is None)) and pairp(tail(lhs))) else (map_put(cur, string_downcase(str(lhs)), xae_t18b_infer_ty(head(tail(b)), renv, tpset, ctx)) if (symbolp(lhs) and (not (lhs is None))) else cur))
            return xae_t18b_audit_let_bnds(tail(bnds), outer, next, is_star, tpset, effset, cns, wcons, ctx)

# Audits a `lambda` form's parameter/return type annotations and body expressions.
# local
def xae_t18b_audit_lambda(args, env, tpset, effset, cns, wcons, ctx) -> bool:
    if (not pairp(args)):
        return True
    else:
        ps = head(args)
        after = tail(args)
        has_ret = xae_return_arrow_p(after)
        body = (tail(tail(after)) if al_truthy(has_ret) else after)
        xae_t18b_audit_param_tys(ps, al_at(ctx, 0), tpset, effset)
        if al_truthy(has_ret):
            xae_t18b_audit_ty_expr(head(tail(after)), al_at(ctx, 0), tpset, effset)
        else:
            True
        return xae_t18b_audit_exprs(body, xae_t18b_bind_params_env(ps, env), tpset, effset, cns, wcons, ctx)

# Audits `cond` clause lists.
# local
def xae_t18b_audit_cond(cls, env, tpset, effset, cns, wcons, ctx) -> bool:
    if (not pairp(cls)):
        return True
    else:
        if pairp(head(cls)):
            xae_t18b_audit_exprs(head(cls), env, tpset, effset, cns, wcons, ctx)
        else:
            True
        return xae_t18b_audit_cond(tail(cls), env, tpset, effset, cns, wcons, ctx)

# Audits `case` clause bodies.
# local
def xae_t18b_audit_case_cls(cls, env, tpset, effset, cns, wcons, ctx) -> bool:
    if (not pairp(cls)):
        return True
    else:
        if pairp(head(cls)):
            xae_t18b_audit_exprs(tail(head(cls)), env, tpset, effset, cns, wcons, ctx)
        else:
            True
        return xae_t18b_audit_case_cls(tail(cls), env, tpset, effset, cns, wcons, ctx)

# Audits `match` / `recv-match` clause patterns (for dyn opacity), record defaults, guards, and bodies.
# local
def xae_t18b_audit_match_cls(cls, sty, arm_idx: int, env, tpset, effset, cns, wcons, ctx) -> bool:
    if (not pairp(cls)):
        return True
    else:
        cl = head(cls)
        if pairp(cl):
            pat = head(cl)
            _op = xae_t18b_chk_pat_opaque(pat, sty, arm_idx, al_at(ctx, 0), tpset, ctx)
            _df = xae_t18_walk_pat_dflts(
                pat,
                (lambda de: xae_t18b_audit_expr(de, env, tpset, effset, cns, wcons, ctx))
            )
            aenv = xae_t18b_shadow_pat(pat, env)
            rest = tail(cl)
            if (pairp(rest) and
                symbolp(head(rest)) and
                al_equal(string_downcase(str(head(rest))), ":when") and
                pairp(tail(rest))):
                xae_t18b_audit_expr(head(tail(rest)), aenv, tpset, effset, cns, wcons, ctx)
                xae_t18b_audit_exprs(tail(tail(rest)), aenv, tpset, effset, cns, wcons, ctx)
            else:
                xae_t18b_audit_exprs(rest, aenv, tpset, effset, cns, wcons, ctx)
        else:
            True
        return xae_t18b_audit_match_cls(tail(cls), sty, al_wrap((arm_idx + 1)), env, tpset, effset, cns, wcons, ctx)

# Audits parameter type annotations in `((x T) ...)` for nested `(dyn ...)` types.
# local
def xae_t18b_audit_param_tys(ps, smap, tpset, effset) -> bool:
    if (not pairp(ps)):
        return True
    else:
        p = head(ps)
        if (pairp(p) and pairp(tail(p))):
            xae_t18b_audit_ty_expr(head(tail(p)), smap, tpset, effset)
        else:
            True
        return xae_t18b_audit_param_tys(tail(ps), smap, tpset, effset)

# Audits one top-level `def` or impl method form under extra `tpset`/`effset`/`cns`/`wcons`.
# local
def xae_t18b_audit_def(f, extra_tpset, extra_effset, extra_cns, extra_wcons, ctx) -> bool:
    if ((not pairp(tail(f))) or (not pairp(tail(tail(f)))) or (not pairp(tail(tail(tail(f)))))):
        return True
    else:
        smap = al_at(ctx, 0)
        hinfo = xae_parse_fn_hdr(head(tail(f)))
        tpset = map_merge(extra_tpset, al_at(hinfo, 2))
        effset = map_merge(extra_effset, al_at(hinfo, 4))
        cns = append(extra_cns, al_at(hinfo, 5))
        wcons = append(extra_wcons, al_vec_get_or(hinfo, 6, None))
        ps = nth(2, f)
        after = tail(tail(tail(f)))
        has_ret = xae_return_arrow_p(after)
        after1 = (tail(tail(after)) if al_truthy(has_ret) else after)
        has_cap = (
            (xae_trait_cap_form_p(head(after1)) if pairp(tail(after1)) else None)
            if pairp(after1)
            else None
        )
        rem = (tail(after1) if al_truthy(has_cap) else after1)
        cinfo = xae_split_contracts_loop(rem, None, None, None)
        env0 = xae_t18b_bind_params_env(ps, {})
        fnm = string_downcase(str(al_at(hinfo, 0)))
        ctx1 = map_put(ctx, 4, fnm)
        xae_t18b_audit_param_tys(ps, smap, tpset, effset)
        if al_truthy(has_ret):
            xae_t18b_audit_ty_expr(head(tail(after)), smap, tpset, effset)
        else:
            True
        return xae_t18b_audit_exprs(al_at(cinfo, 3), env0, tpset, effset, cns, wcons, ctx1)

# Audits one top-level form for Wave-T18B static rules (`dyn` object safety in decls, `pack-dyn`, `:where` effects).
# local
def xae_t18b_audit_top(f, ctx) -> bool:
    if (not (pairp(f) and symbolp(head(f)) and (not (head(f) is None)))):
        return xae_t18b_audit_expr(f, {}, {}, {}, None, None, ctx)
    else:
        h = string_downcase(str(head(f)))
        smap = al_at(ctx, 0)
        if al_equal(h, "progn"):
            return xae_t18b_audit_forms(tail(f), ctx)
        elif (al_equal(h, "struct") or al_equal(h, "defstruct")):
            hi = xae_parse_type_hdr(head(tail(f)), "Struct error")
            tpset = xae_tparam_set(al_at(hi, 2), {})
            effset = xae_evar_effps(al_at(hi, 2), {})
            return xae_t18b_audit_ty_list(tail(tail(f)), smap, tpset, effset)
        elif al_equal(h, "data"):
            hi = xae_parse_type_hdr(head(tail(f)), "Data error")
            tpset = xae_tparam_set(al_at(hi, 2), {})
            effset = xae_evar_effps(al_at(hi, 2), {})
            return xae_t18b_audit_ty_list(tail(tail(f)), smap, tpset, effset)
        elif al_equal(h, "type"):
            if (pairp(tail(f)) and pairp(tail(tail(f)))):
                hi = xae_parse_type_alias_hdr(head(tail(f)))
                tps = al_at(hi, 2)
                tpset = xae_tparam_set(tps, {})
                effset = xae_evar_effps(tps, {})
                return xae_t18b_audit_ty_expr(nth(2, f), smap, tpset, effset)
            else:
                return True
        elif al_equal(h, "trait"):
            return True
        elif al_equal(h, "impl"):
            return xae_t18b_audit_impl(tail(f), ctx)
        elif al_truthy(xae_impl_def_head_p(head(f))):
            return xae_t18b_audit_def(f, {}, {}, None, None, ctx)
        elif (al_equal(h, "export") or
            al_equal(h, "extern-c") or
            al_equal(h, "export-c") or
            al_equal(h, "defmacro") or
            al_equal(h, "__xa_mod_priv_meta") or
            al_equal(h, "__xa_type_meta")):
            return True
        else:
            return xae_t18b_audit_expr(f, {}, {}, {}, None, None, ctx)

# Audits all method definitions inside an `impl` form under its impl-level type/effect parameters and constraints.
# local
def xae_t18b_audit_impl(args, ctx) -> bool:
    if (not pairp(args)):
        return True
    else:
        smap = al_at(ctx, 0)
        isp = (
            al_bool((not al_truthy(xae_impl_plain_hdr_p(head(args), smap))))
            if al_truthy(xae_t15_impl_par_form_p(args))
            else None
        )
        items = (tail(tail(args)) if al_truthy(isp) else tail(args))
        if al_truthy(isp):
            tps, eps, cns, wcons = xae_parse_fn_tparams_loop(head(args), "impl", {}, None, None, None)
            tpset = xae_tparam_set(tps, {})
            effset = xae_tparam_set(eps, {})
            cns2 = xae_t15_merge_unary_wcons(wcons, tpset, cns)
            return xae_t18b_audit_impl_items(items, tpset, effset, cns2, wcons, ctx)
        else:
            return xae_t18b_audit_impl_items(items, {}, {}, None, None, ctx)

# Audits each `(def ...)` and `(:type ...)` entry inside an `impl` block.
# local
def xae_t18b_audit_impl_items(items, tpset, effset, cns, wcons, ctx) -> bool:
    if (not pairp(items)):
        return True
    else:
        it = head(items)
        if (pairp(it) and al_truthy(xae_impl_def_head_p(head(it)))):
            xae_t18b_audit_def(it, tpset, effset, cns, wcons, ctx)
        elif (al_truthy(xae_t15_assoc_form_p(it)) and al_num_eq(xae_proper_list_len_loop(it, 0), 3)):
            xae_t18b_audit_ty_expr(nth(2, it), al_at(ctx, 0), tpset, effset)
        else:
            True
        return xae_t18b_audit_impl_items(tail(items), tpset, effset, cns, wcons, ctx)

# Audits every top-level form in `forms`.
# local
def xae_t18b_audit_forms(forms, ctx) -> bool:
    if (not pairp(forms)):
        return True
    else:
        xae_t18b_audit_top(head(forms), ctx)
        return xae_t18b_audit_forms(tail(forms), ctx)

# Registers both plain and generic struct constructors into `smap` for Wave-T15 raw type inference.
def xae_t18b_reg_struct_ctor(f, smap):
    hdr = head(tail(f))
    if (symbolp(hdr) and (not (hdr is None))):
        sn = string_downcase(str(hdr))
        mp = xae_split_mod_prefix(sn)
        mk = (head(mp) + "make-" + tail(mp))
        return map_put(smap, string_to_symbol(("__t15_ctor:" + mk)), string_to_symbol(sn))
    elif (pairp(hdr) and symbolp(head(hdr)) and (not (head(hdr) is None))):
        hi = xae_parse_type_hdr(hdr, "Struct error")
        sn = al_at(hi, 0)
        tps = al_at(hi, 2)
        mp = xae_split_mod_prefix(sn)
        mk = (head(mp) + "make-" + tail(mp))
        rfs = xae_defstruct_raw_fields(tail(tail(f)), xae_tparam_set(tps, {}), smap)
        ftys = xae_t18b_struct_ftys(rfs, None)
        return map_put(smap, string_to_symbol(("__t15_gctor:" + mk)), [sn, tps, ftys])
    else:
        return smap

# Infers an instantiated generic struct type for `(make-S arg ...)` during Wave-T15 raw type inference.
def xae_t18b_infer_t15_gctor(grec, args, env, ctx):
    sn = al_at(grec, 0)
    tps = al_at(grec, 1)
    ftys = al_at(grec, 2)
    ctpset = xae_tparam_set(tps, {})
    atys = xae_t15_infer_arg_tys(args, env, ctx, None)
    ok, b = xae_t15_match_ty_list(ftys, atys, ctpset, al_at(ctx, 0), {})
    if (al_truthy(ok) and al_truthy(xae_t12s_subset_map_p(tps, b))):
        return cons(string_to_symbol(sn), xae_t18b_lookup_tps(tps, b, None))
    else:
        return None

# Post-load Wave-T18B static audit over `forms` once all traits and impls are registered in `smap`.
def xae_t18b_audit_program(forms, smap) -> bool:
    if (not al_truthy(xae_t18b_prog_needs_audit_p(forms, smap))):
        return True
    else:
        return xae_t18b_audit_forms(forms, xae_t18b_collect_ctx(forms, smap))

# Constraint entries `#(trait param-index)` of a definition's `:where` clause that determine an effect variable
# of its capability clause: the constraint's first type argument must be the declared type of a parameter
# (index -1 when none is, so the call is charged the trait's upper bound).
def xae_t18b_caps_wspec(wcons, params, effset, acc):
    if (not pairp(wcons)):
        return reverse(acc)
    else:
        c = head(wcons)
        if (vecp(c) and
            al_eq(al_at(c, 0), sym("trait")) and
            pairp(al_at(c, 2)) and
            al_truthy(xae_caps_mentions_p(tail(al_at(c, 2)), effset))):
            return xae_t18b_caps_wspec(tail(wcons), params, effset, cons([string_downcase(str(al_at(c, 1))), xae_t18b_param_of_type(params, head(al_at(c, 2)), 0)], acc))
        else:
            return xae_t18b_caps_wspec(tail(wcons), params, effset, acc)

# Index of the first parameter annotated exactly with type `ty`, or -1.
def xae_t18b_param_of_type(ps, ty, i: int) -> int:
    if (not pairp(ps)):
        return -1
    elif (pairp(head(ps)) and
        pairp(tail(head(ps))) and
        al_equal(xae_format_sexp(head(tail(head(ps)))), xae_format_sexp(ty))):
        return i
    else:
        return xae_t18b_param_of_type(tail(ps), ty, al_wrap((i + 1)))

# Capabilities the instances selected by constraint entries may use: the exact effects of the impl a concrete
# argument selects, else the trait's upper bound (every capability any of its impls names), which bounds every
# instance, parameterized impls included.
def xae_t18b_caps_wspec_ub(ws, arg_vals, genv) -> int:
    if (not pairp(ws)):
        return 0
    else:
        w = head(ws)
        tr = al_at(w, 0)
        i = al_at(w, 1)
        smap = xae_genv_structs(genv)
        v = (nth(i, arg_vals) if ((i >= 0) and (i < xae_proper_list_len_loop(arg_vals, 0))) else None)
        ty = (xae_trait_val_tyname(v, smap) if (i >= 0) else None)
        r = (None if (ty is None) else xae_t18b_eff_of(tr, [string_to_symbol(ty)], smap, 0))
        m = (
            xae_t18b_caps_lists_mask(tail(r), 0)
            if (al_truthy(r) and al_truthy(xae_t18b_caps_lists_concrete_p(tail(r))))
            else xae_t18b_trait_caps_ub(tr, smap)
        )
        return (m | xae_t18b_caps_wspec_ub(tail(ws), arg_vals, genv))

# True when normalized effect lists name only capabilities (no effect variable left open).
def xae_t18b_caps_lists_concrete_p(ls) -> bool:
    if (not pairp(ls)):
        return True
    elif al_truthy(xae_t18b_caps_names_p(head(ls))):
        return xae_t18b_caps_lists_concrete_p(tail(ls))
    else:
        return None

# True when every `"!cap"` of a normalized effect list is a capability name.
def xae_t18b_caps_names_p(xs) -> bool:
    if (not pairp(xs)):
        return True
    elif (stringp(head(xs)) and
        (al_len(head(xs)) > 1) and
        al_truthy(xae_cap_name_valid_p(al_sub(head(xs), 1, al_len(head(xs)))))):
        return xae_t18b_caps_names_p(tail(xs))
    else:
        return None

# OR of the capability masks of normalized effect lists.
def xae_t18b_caps_lists_mask(ls, acc: int) -> int:
    if (not pairp(ls)):
        return acc
    else:
        return xae_t18b_caps_lists_mask(tail(ls), (acc | xae_t18b_caps_names_mask(head(ls), 0)))

# OR of the capability masks of one normalized effect list.
def xae_t18b_caps_names_mask(xs, acc: int) -> int:
    if (not pairp(xs)):
        return acc
    elif (stringp(head(xs)) and (al_len(head(xs)) > 1)):
        m = xae_cap_name_mask(al_sub(head(xs), 1, al_len(head(xs))))
        return xae_t18b_caps_names_mask(tail(xs), ((acc | m) if (m > 0) else acc))
    else:
        return xae_t18b_caps_names_mask(tail(xs), acc)

# Upper bound on any instance's effects for trait `tr`: every capability named in an effect argument of any impl.
def xae_t18b_trait_caps_ub(tr: str, smap) -> int:
    return xae_t18b_impl_effs_ub(map_keys(smap), ("__impl_eff:" + (tr + ":")), smap, 0)

# Worker of `xae-t18b-trait-caps-ub` over the type registry keys.
def xae_t18b_impl_effs_ub(ks, pfx: str, smap, acc: int) -> int:
    if (not pairp(ks)):
        return acc
    else:
        k = head(ks)
        ks2 = (str(k) if symbolp(k) else "")
        hit = (al_bool((al_len(ks2) >= al_len(pfx))) and al_equal(al_sub(ks2, 0, al_len(pfx)), pfx))
        rec = (smap.get(k) if al_truthy(hit) else None)
        m = (0 if (not vecp(rec)) else (xae_t18b_caps_lists_mask(al_at(rec, 1), 0) if al_eq(al_at(rec, 0), sym("conc")) else xae_t18b_caps_raw_mask(al_at(rec, 4), 0)))
        return xae_t18b_impl_effs_ub(tail(ks), pfx, smap, (acc | m))

# Capability mask of the concrete capabilities in raw impl effect arguments (variables skipped).
def xae_t18b_caps_raw_mask(xs, acc: int) -> int:
    if (not pairp(xs)):
        return acc
    elif (symbolp(head(xs)) and (not (head(xs) is None))):
        s = string_downcase(str(head(xs)))
        m = (xae_cap_name_mask(al_sub(s, 1, al_len(s))) if (al_len(s) > 1) else 0)
        return xae_t18b_caps_raw_mask(tail(xs), ((acc | m) if (m > 0) else acc))
    elif pairp(head(xs)):
        return xae_t18b_caps_raw_mask(tail(xs), xae_t18b_caps_raw_mask(head(xs), acc))
    else:
        return xae_t18b_caps_raw_mask(tail(xs), acc)

