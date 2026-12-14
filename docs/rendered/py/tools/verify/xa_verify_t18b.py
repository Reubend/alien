# [Alien pure view (python) | 204 fns, 0 structs | 0 effectful]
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

# True when symbol `x` is a concrete builtin capability token (`!io`, `!fs`, ..., `!ffi`).
# local
def xan_t18b_cap_tok_p(x) -> bool:
    return (
        (
            (
                lambda s:
                    (
                        (
                            xan_cap_name_valid_p(string_downcase(al_sub(s, 1, al_len(s))))
                            if al_num_eq(al_at(s, 0), 33)
                            else None
                        )
                        if (al_len(s) > 1)
                        else None
                    )
            )(str(x))
            if (not (x is None))
            else None
        )
        if symbolp(x)
        else None
    )

# True when symbol `x` is the explicit empty effect token `!pure`.
# local
def xan_t18b_pure_tok_p(x) -> bool:
    return (symbolp(x) and (al_bool((not (x is None))) and al_equal(string_downcase(str(x)), "!pure")))

# True when `x` is a syntactically valid effect argument: `()`, `!pure`, `!cap`, `!e`, or a list of effect args.
def xan_t18b_eff_arg_p(x) -> bool:
    if (x is None):
        return True
    elif symbolp(x):
        return al_or(xan_t18b_pure_tok_p(x), lambda: al_or(xan_t18b_cap_tok_p(x), lambda: xan_eff_var_p(x)))
    elif (pairp(x) and al_truthy(xan_proper_list_p(x))):
        return xan_t18b_eff_arg_list_p(x)
    else:
        return None

# True when every element of list `xs` is an effect argument.
# local
def xan_t18b_eff_arg_list_p(xs) -> bool:
    if (xs is None):
        return True
    elif al_truthy(xan_t18b_eff_arg_p(head(xs))):
        return xan_t18b_eff_arg_list_p(tail(xs))
    else:
        return None

# Insert string `s` into sorted deduplicated list `xs` in ascending lexicographic order.
# local
def xan_t18b_ins_str(s: str, xs):
    if (xs is None):
        return [s]
    elif al_equal(s, head(xs)):
        return xs
    elif al_truthy(xan_t15_str_lt(s, head(xs), 0)):
        return cons(s, xs)
    else:
        return cons(head(xs), xan_t18b_ins_str(s, tail(xs)))

# Sort and deduplicate a list of lowercase effect strings.
# local
def xan_t18b_sort_strs(xs, acc):
    if (xs is None):
        return acc
    else:
        return xan_t18b_sort_strs(tail(xs), xan_t18b_ins_str(head(xs), acc))

# Flatten an effect spec under substitution map `em` (`"!e" -> list-of-strs`), allowing symbolic vars in `eps`.
# local
def xan_t18b_eff_flat(e, em, eps, acc):
    if (e is None):
        return cons(True, acc)
    elif symbolp(e):
        low = string_downcase(str(e))
        if al_equal(low, "!pure"):
            return cons(True, acc)
        elif al_truthy(xan_t18b_cap_tok_p(e)):
            return cons(True, cons(low, acc))
        elif (al_truthy(xan_eff_var_p(e)) and (low in em)):
            return cons(True, xan_append_fast(em.get(low), acc))
        elif (al_truthy(xan_eff_var_p(e)) and (not (member(low, eps) is None))):
            return cons(True, cons(low, acc))
        elif al_truthy(xan_eff_var_p(e)):
            return cons(None, low)
        else:
            return cons(None, low)
    elif (pairp(e) and al_truthy(xan_proper_list_p(e))):
        return xan_t18b_eff_flat_list(e, em, eps, acc)
    else:
        return cons(None, format_sexp(e))

# Flatten every element of a list effect spec.
# local
def xan_t18b_eff_flat_list(xs, em, eps, acc):
    if (xs is None):
        return cons(True, acc)
    else:
        r = xan_t18b_eff_flat(head(xs), em, eps, acc)
        if (head(r) is None):
            return r
        else:
            return xan_t18b_eff_flat_list(tail(xs), em, eps, tail(r))

# Normalize an effect spec to a sorted deduplicated list of lowercase effect strings (`nil` means `!pure`).
def xan_t18b_eff_norm(e, em, eps):
    r = xan_t18b_eff_flat(e, em, eps, None)
    if (head(r) is None):
        return r
    else:
        return cons(True, xan_t18b_sort_strs(tail(r), None))

# Format a normalized effect list (`nil` -> `"!pure"`, single -> `"!fs"`, multiple -> `"(!fs !io)"`).
def xan_t18b_eff_fmt(eff) -> str:
    if (eff is None):
        return "!pure"
    elif (tail(eff) is None):
        return head(eff)
    else:
        return ("(" + xan_t18b_join_sp(eff, "") + ")")

# Join a list of strings with single spaces.
# local
def xan_t18b_join_sp(xs, acc: str) -> str:
    if (xs is None):
        return acc
    elif al_num_eq(al_len(acc), 0):
        return xan_t18b_join_sp(tail(xs), head(xs))
    else:
        return xan_t18b_join_sp(tail(xs), (acc + " " + head(xs)))

# Convert a normalized effect list back into an AST capability clause (nil for pure, symbol, or list).
# local
def xan_t18b_eff_to_ast(eff):
    if (eff is None):
        return None
    elif (tail(eff) is None):
        return string_to_symbol(head(eff))
    else:
        return xan_t18b_syms(eff)

# Convert a list of strings into symbols.
# local
def xan_t18b_syms(xs):
    if (not pairp(xs)):
        return None
    else:
        return cons(string_to_symbol(head(xs)), xan_t18b_syms(tail(xs)))

# True when single capability string `c` is covered by normalized effect list `b` (`!fs` subsumes `!fs-ro`/`!fs-rw`).
# local
def xan_t18b_cap_in_p(c: str, b) -> bool:
    return (
        al_bool((not (member(c, b) is None))) or
        ((al_equal(c, "!fs-ro") or al_equal(c, "!fs-rw")) and al_bool((not (member("!fs", b) is None))))
    )

# True when normalized effect list `a` is a subset of normalized effect list `b`.
def xan_t18b_eff_subset_p(a, b) -> bool:
    if (a is None):
        return True
    elif al_truthy(xan_t18b_cap_in_p(head(a), b)):
        return xan_t18b_eff_subset_p(tail(a), b)
    else:
        return None

# Union two normalized effect lists into a sorted deduplicated list.
def xan_t18b_eff_union(a, b):
    return xan_t18b_sort_strs(xan_append_fast(a, b), None)

# Check variance-directed effect satisfaction: covariant (`actual <= req`), contravariant (`req <= actual`), invariant (`=`).
def xan_t18b_eff_compat_p(var, actual, req) -> bool:
    if al_eq(var, sym("co")):
        return xan_t18b_eff_subset_p(actual, req)
    elif al_eq(var, sym("contra")):
        return xan_t18b_eff_subset_p(req, actual)
    else:
        return al_equal(actual, req)

# Human-readable variance name for Section 3.2 rule 12 diagnostics.
# local
def xan_t18b_var_name(v) -> str:
    if al_eq(v, sym("co")):
        return "covariant"
    elif al_eq(v, sym("contra")):
        return "contravariant"
    else:
        return "invariant"

# First effect variable occurring anywhere inside an effect arg `e`, or nil if concrete.
# local
def xan_t18b_first_evar(e):
    if (e is None):
        return None
    elif al_truthy(xan_eff_var_p(e)):
        return string_downcase(str(e))
    elif pairp(e):
        h = xan_t18b_first_evar(head(e))
        if (h is None):
            return xan_t18b_first_evar(tail(e))
        else:
            return h
    else:
        return None

# True when symbol `x` spells `name` case-insensitively.
# local
def xan_t18b_is(x, name: str) -> bool:
    return (symbolp(x) and (al_bool((not (x is None))) and al_equal(string_downcase(str(x)), name)))

# True when any symbol in `xs` starts with `!` or is a `(!e ...)` list.
# local
def xan_t18b_hdr_has_bang_p(xs) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xan_sym_bang_p(head(xs))):
        return True
    elif (pairp(head(xs)) and al_truthy(xan_sym_bang_p(head(head(xs))))):
        return True
    else:
        return xan_t18b_hdr_has_bang_p(tail(xs))

# True when any list headed by `dyn` or `pack-dyn` occurs outside quoted data.
# local
def xan_t18b_has_dyn_p(stk) -> bool:
    if (stk is None):
        return None
    elif (not pairp(head(stk))):
        return xan_t18b_has_dyn_p(tail(stk))
    elif al_eq(head(head(stk)), sym("quote")):
        return xan_t18b_has_dyn_p(tail(stk))
    elif (al_truthy(xan_t18b_is(head(head(stk)), "dyn")) or
        al_truthy(xan_t18b_is(head(head(stk)), "pack-dyn"))):
        return True
    else:
        return xan_t18b_has_dyn_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))

# True when any trait method (in any trait) carries an effect variable `!e` in its signature.
# local
def xan_t18b_trait_has_evar_p(ms) -> bool:
    if (not pairp(ms)):
        return None
    elif (not pairp(head(ms))):
        return xan_t18b_trait_has_evar_p(tail(ms))
    elif (not (xan_t18b_first_evar_unquoted([head(ms)]) is None)):
        return True
    else:
        return xan_t18b_trait_has_evar_p(tail(ms))

# First effect variable occurring anywhere in a form worklist outside `quote`.
# local
def xan_t18b_first_evar_unquoted(stk):
    if (stk is None):
        return None
    elif al_truthy(xan_eff_var_p(head(stk))):
        return string_downcase(str(head(stk)))
    elif (not pairp(head(stk))):
        return xan_t18b_first_evar_unquoted(tail(stk))
    elif al_eq(head(head(stk)), sym("quote")):
        return xan_t18b_first_evar_unquoted(tail(stk))
    else:
        return xan_t18b_first_evar_unquoted(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))

# Fast presence check: true when a program uses Wave-T18B effect traits, `dyn`/`pack-dyn`, or pimpl `:where`.
def xan_t18b_present_p(forms) -> bool:
    if (forms is None):
        return None
    elif al_truthy(xan_t18b_has_dyn_p([head(forms)])):
        return True
    elif (pairp(head(forms)) and
        al_eq(head(head(forms)), sym("trait")) and
        pairp(tail(head(forms))) and
        pairp(head(tail(head(forms)))) and
        (al_truthy(xan_t18b_hdr_has_bang_p(tail(head(tail(head(forms)))))) or
            al_truthy(xan_t18b_trait_has_evar_p(tail(tail(head(forms))))))):
        return True
    elif (al_truthy(xan_t15_pimpl_p(head(forms))) and
        pairp(head(tail(head(forms)))) and
        (not (member(sym(":where"), head(tail(head(forms)))) is None))):
        return True
    else:
        return xan_t18b_present_p(tail(forms))

# First symbol in `stk` containing substring `needle`, or nil.
# local
def xan_t18b_find_sym(stk, needle: str):
    if (stk is None):
        return None
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        (string_find(string_downcase(str(head(stk))), needle, 0) >= 0)):
        return head(stk)
    elif pairp(head(stk)):
        return xan_t18b_find_sym(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), needle)
    else:
        return xan_t18b_find_sym(tail(stk), needle)

# Extract the lowercased trait name from a `(dyn spec)` or `(pack-dyn spec expr)` specification.
def xan_t18b_dyn_trait_of(spec) -> str:
    if (symbolp(spec) and (not (spec is None))):
        return string_downcase(str(spec))
    elif (pairp(spec) and symbolp(head(spec)) and (not (head(spec) is None))):
        return string_downcase(str(head(spec)))
    else:
        return "unknown"

# Scan a type expression for `(dyn spec)` or a type name recorded in `dyn-types`, returning the trait name or nil.
# local
def xan_t18b_dyn_in_type(ty, dyn_types):
    if (ty is None):
        return None
    elif symbolp(ty):
        return al_map_get_or(dyn_types, string_downcase(str(ty)), None)
    elif (not pairp(ty)):
        return None
    elif al_eq(head(ty), sym("quote")):
        return None
    elif (al_truthy(xan_t18b_is(head(ty), "dyn")) and pairp(tail(ty))):
        return xan_t18b_dyn_trait_of(head(tail(ty)))
    elif (symbolp(head(ty)) and (string_downcase(str(head(ty))) in dyn_types)):
        return dyn_types.get(string_downcase(str(head(ty))))
    else:
        a = xan_t18b_dyn_in_type(head(ty), dyn_types)
        if (a is None):
            return xan_t18b_dyn_in_type(tail(ty), dyn_types)
        else:
            return a

# One pass collecting type aliases, structs, and data types that mention `(dyn ...)` or an already-marked dyn type.
# local
def xan_t18b_dyn_types_pass(forms, dts):
    if (forms is None):
        return dts
    else:
        f = head(forms)
        return xan_t18b_dyn_types_pass(tail(forms), (dts if (not (pairp(f) and al_truthy(xan_proper_list_p(f)) and pairp(tail(f)))) else ((
            lambda nm:
                (
                    lambda hit:
                        (map_put(dts, nm, hit) if ((not (hit is None)) and (not (nm in dts))) else dts)
                )(xan_t18b_dyn_in_type(nth(2, f), dts))
        )(string_downcase(str((head(head(tail(f))) if pairp(head(tail(f))) else head(tail(f)))))) if (al_eq(head(f), sym("type")) and al_num_eq(xan_proper_list_len(f), 3)) else ((
            lambda nm:
                (
                    lambda hit:
                        (
                            map_put(map_put(dts, nm, hit), ("make-" + nm), hit)
                            if ((not (hit is None)) and (not (nm in dts)))
                            else dts
                        )
                )(xan_t18b_dyn_in_type(tail(tail(f)), dts))
        )(string_downcase(str((head(head(tail(f))) if pairp(head(tail(f))) else head(tail(f)))))) if (al_eq(head(f), sym("struct")) or
            al_eq(head(f), sym("defstruct")) or
            al_eq(head(f), sym("data"))) else dts))))

# Fixpoint map of every type alias, struct, or data name that carries a `(dyn ...)` value (bounded).
# local
def xan_t18b_collect_dyn_types(forms, dts, fuel: int):
    if (fuel <= 0):
        return dts
    else:
        dts2 = xan_t18b_dyn_types_pass(forms, dts)
        if al_num_eq(al_len(dts2), al_len(dts)):
            return dts2
        else:
            return xan_t18b_collect_dyn_types(forms, dts2, al_wrap((fuel - 1)))

# First `(dyn <t>)` or `(pack-dyn <t> ...)` or dyn-carrying type reference in a worklist (skipping `quote`).
# local
def xan_t18b_find_dyn_work(stk, dts):
    if (stk is None):
        return None
    elif (symbolp(head(stk)) and (not (head(stk) is None)) and (string_downcase(str(head(stk))) in dts)):
        return dts.get(string_downcase(str(head(stk))))
    elif (not pairp(head(stk))):
        return xan_t18b_find_dyn_work(tail(stk), dts)
    elif al_eq(head(head(stk)), sym("quote")):
        return xan_t18b_find_dyn_work(tail(stk), dts)
    elif ((al_truthy(xan_t18b_is(head(head(stk)), "dyn")) or
            al_truthy(xan_t18b_is(head(head(stk)), "pack-dyn"))) and
        pairp(tail(head(stk)))):
        return xan_t18b_dyn_trait_of(head(tail(head(stk))))
    else:
        return xan_t18b_find_dyn_work(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), dts)

# Partition a trait header parameter list into `(cons type-param-syms eff-param-strs)` per Section 3.2 rule 1.
# local
def xan_t18b_split_trait_hdr(ps, tn: str, tps, eps, seen: dict[str, bool]):
    if (ps is None):
        return cons(True, cons(reverse(tps), reverse(eps)))
    elif (pairp(head(ps)) and al_truthy(xan_sym_bang_p(head(head(ps))))):
        return cons(
            None,
            ("Trait error: effect parameter " + string_downcase(str(head(head(ps)))) + " of trait " + tn + " cannot carry trait constraints")
        )
    elif al_truthy(xan_sym_bang_p(head(ps))):
        low = string_downcase(str(head(ps)))
        if (not al_truthy(xan_eff_var_p(head(ps)))):
            return cons(None, ("Trait error: invalid effect parameter " + low + " in the header of trait " + tn))
        elif (low in seen):
            return cons(None, ("Trait error: trait " + tn + " declares effect parameter " + low + " twice"))
        else:
            return xan_t18b_split_trait_hdr(tail(ps), tn, tps, cons(low, eps), map_put(seen, low, True))
    else:
        return xan_t18b_split_trait_hdr(tail(ps), tn, cons(head(ps), tps), eps, seen)

# Extract the optional effect clause directly after `-> R` in a method tail, returning `(cons eff-raw rest)`.
# local
def xan_t18b_method_eff_tail(rest):
    after = (
        tail(tail(rest))
        if (pairp(rest) and al_truthy(xan_arrow_sym_p(head(rest))) and pairp(tail(rest)))
        else rest
    )
    if (pairp(after) and al_truthy(xan_t18b_method_cap_p(head(after)))):
        return cons(head(after), tail(after))
    else:
        return cons(None, after)

# True when `x` is a method effect clause (`!pure`, `!cap`, `!e`, or non-empty list of effect tokens, never a contract).
# local
def xan_t18b_method_cap_p(x) -> bool:
    if symbolp(x):
        return (
            al_or(xan_t18b_pure_tok_p(x), lambda: al_or(xan_t18b_cap_tok_p(x), lambda: xan_eff_var_p(x)))
            if (not (x is None))
            else None
        )
    elif (pairp(x) and al_truthy(xan_proper_list_p(x)) and al_truthy(xan_sym_bang_p(head(x)))):
        return xan_t18b_eff_arg_list_p(x)
    else:
        return None

# First undeclared effect variable inside a `(fn (...) R eff)` type or nested type expression, or nil.
# local
def xan_t18b_undecl_in_type(ty, eps):
    if (not pairp(ty)):
        return None
    elif al_eq(head(ty), sym("quote")):
        return None
    elif ((al_truthy(xan_t18b_is(head(ty), "fn")) or al_truthy(xan_t18b_is(head(ty), "function"))) and
        al_truthy(xan_proper_list_p(ty)) and
        al_num_eq(xan_proper_list_len(ty), 4)):
        ev = xan_t18b_first_undecl_eff(nth(3, ty), eps)
        if (not (ev is None)):
            return ev
        else:
            p = xan_t18b_undecl_in_list(head(tail(ty)), eps)
            if (not (p is None)):
                return p
            else:
                return xan_t18b_undecl_in_type(nth(2, ty), eps)
    else:
        return xan_t18b_undecl_in_list(tail(ty), eps)

# Scan a list of types for an undeclared effect variable.
# local
def xan_t18b_undecl_in_list(xs, eps):
    if (not pairp(xs)):
        return None
    else:
        r = xan_t18b_undecl_in_type(head(xs), eps)
        if (not (r is None)):
            return r
        else:
            return xan_t18b_undecl_in_list(tail(xs), eps)

# First effect variable in effect spec `e` that is not in `eps`, or nil.
# local
def xan_t18b_first_undecl_eff(e, eps):
    if (e is None):
        return None
    elif al_truthy(xan_eff_var_p(e)):
        low = string_downcase(str(e))
        if (member(low, eps) is None):
            return low
        else:
            return None
    elif pairp(e):
        a = xan_t18b_first_undecl_eff(head(e), eps)
        if (not (a is None)):
            return a
        else:
            return xan_t18b_first_undecl_eff(tail(e), eps)
    else:
        return None

# Parse a trait method spec or default def into `#(name params ret eff-raw rest default-form)`.
# local
def xan_t18b_parse_method(m):
    is_def = xan_def_head_p(head(m))
    nm = (head(tail(m)) if al_truthy(is_def) else head(m))
    ps = (nth(2, m) if al_truthy(is_def) else head(tail(m)))
    rest = (tail(tail(tail(m))) if al_truthy(is_def) else tail(tail(m)))
    rt = (
        head(tail(rest))
        if (pairp(rest) and al_truthy(xan_arrow_sym_p(head(rest))) and pairp(tail(rest)))
        else None
    )
    et = xan_t18b_method_eff_tail(rest)
    return [string_downcase(str(nm)), ps, rt, head(et), tail(et), (m if al_truthy(is_def) else None)]

# Check every method of a trait for undeclared effect variables (Section 3.2 rule 2, all traits).
# local
def xan_t18b_chk_method_effs(ms, eps, tn: str):
    if (ms is None):
        return cons(True, None)
    else:
        m = head(ms)
        mn = al_at(m, 0)
        ptys = xan_t18b_param_tys(al_at(m, 1), None)
        bad = al_or(
            xan_t18b_first_undecl_eff(al_at(m, 3), eps),
            lambda: al_or(xan_t18b_undecl_in_list(ptys, eps), lambda: xan_t18b_undecl_in_type(al_at(m, 2), eps))
        )
        if (not (bad is None)):
            return cons(
                None,
                ("Trait error: undeclared effect variable " + bad + " in method " + mn + " of trait " + tn)
            )
        else:
            return xan_t18b_chk_method_effs(tail(ms), eps, tn)

# Extract declared parameter types from a parameter list (nil for untyped parameters).
# local
def xan_t18b_param_tys(ps, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        p = head(ps)
        return xan_t18b_param_tys(tail(ps), cons((head(tail(p)) if (pairp(p) and pairp(tail(p))) else None), acc))

# Record polarity occurrences (`pos` = t for positive, nil for negative) of effect vars in an effect spec.
# local
def xan_t18b_pol_eff(e, pos: bool, eps, pmap):
    if (e is None):
        return pmap
    elif al_truthy(xan_eff_var_p(e)):
        low = string_downcase(str(e))
        if (member(low, eps) is None):
            return pmap
        else:
            cur = al_map_get_or(pmap, low, 0)
            bit = (1 if al_truthy(pos) else 2)
            return map_put(pmap, low, (bit if al_num_eq(cur, 0) else (cur if al_num_eq(cur, bit) else 3)))
    elif pairp(e):
        return xan_t18b_pol_eff(tail(e), pos, eps, xan_t18b_pol_eff(head(e), pos, eps, pmap))
    else:
        return pmap

# Record polarity occurrences of effect vars inside a type expression (`fn` flips polarity for params).
# local
def xan_t18b_pol_type(ty, pos: bool, eps, pmap):
    if (not pairp(ty)):
        return pmap
    elif al_eq(head(ty), sym("quote")):
        return pmap
    elif ((al_truthy(xan_t18b_is(head(ty), "fn")) or al_truthy(xan_t18b_is(head(ty), "function"))) and
        al_truthy(xan_proper_list_p(ty)) and
        (xan_proper_list_len(ty) >= 3)):
        m1 = xan_t18b_pol_list(head(tail(ty)), al_bool((not al_truthy(pos))), eps, pmap)
        m2 = xan_t18b_pol_type(nth(2, ty), pos, eps, m1)
        if (xan_proper_list_len(ty) >= 4):
            return xan_t18b_pol_eff(nth(3, ty), pos, eps, m2)
        else:
            return m2
    else:
        return xan_t18b_pol_list(tail(ty), pos, eps, pmap)

# Apply `xan-t18b-pol-type` across a list of types.
# local
def xan_t18b_pol_list(xs, pos: bool, eps, pmap):
    if (not pairp(xs)):
        return pmap
    else:
        return xan_t18b_pol_list(tail(xs), pos, eps, xan_t18b_pol_type(head(xs), pos, eps, pmap))

# Accumulate polarity occurrences across all trait methods (params negative, return and method effect positive).
# local
def xan_t18b_pol_methods(ms, eps, pmap):
    if (ms is None):
        return pmap
    else:
        m = head(ms)
        ptys = xan_t18b_param_tys(al_at(m, 1), None)
        __th_1 = pmap
        __th_2 = xan_t18b_pol_list(ptys, None, eps, __th_1)
        __th_3 = xan_t18b_pol_type(al_at(m, 2), True, eps, __th_2)
        __th_4 = xan_t18b_pol_eff(al_at(m, 3), True, eps, __th_3)
        return xan_t18b_pol_methods(tail(ms), eps, __th_4)

# Validate that every effect parameter is used (Rule 4) and convert polarity masks into `'co`/`'contra`/`'inv` (Rule 5).
# local
def xan_t18b_build_varmap(eps, pmap, tn: str, acc):
    if (eps is None):
        return cons(True, acc)
    else:
        ep = head(eps)
        bits = al_map_get_or(pmap, ep, 0)
        if al_num_eq(bits, 0):
            return cons(
                None,
                ("Trait error: effect parameter " + ep + " of trait " + tn + " is not used by any method")
            )
        elif al_num_eq(bits, 1):
            return xan_t18b_build_varmap(tail(eps), pmap, tn, map_put(acc, ep, sym("co")))
        elif al_num_eq(bits, 2):
            return xan_t18b_build_varmap(tail(eps), pmap, tn, map_put(acc, ep, sym("contra")))
        else:
            return xan_t18b_build_varmap(tail(eps), pmap, tn, map_put(acc, ep, sym("inv")))

# Parse a trait body into `#(assocs methods supers)`.
# local
def xan_t18b_trait_body(ms, assocs, methods, supers):
    if (not pairp(ms)):
        return cons(True, [assocs, reverse(methods), supers])
    elif al_truthy(xan_t18b_is(head(ms), ":super")):
        if (not pairp(tail(ms))):
            return cons(None, "Trait error: :super needs a supertrait")
        else:
            sv = head(tail(ms))
            return xan_t18b_trait_body(tail(tail(ms)), assocs, methods, (sv if (pairp(sv) and pairp(head(sv))) else ([sv] if pairp(sv) else [[sv]])))
    elif (pairp(head(ms)) and al_truthy(xan_t18b_is(head(head(ms)), ":type"))):
        d = head(ms)
        if (not (pairp(tail(d)) and symbolp(head(tail(d))) and (not (head(tail(d)) is None)))):
            return cons(None, "Trait error: malformed associated type")
        elif al_truthy(xan_t15_space_sym_p(head(tail(d)))):
            return cons(
                None,
                ("Type error: type name |" + str(head(tail(d))) + "| is reserved: names may not start with a space")
            )
        elif (str(head(tail(d))) in assocs):
            return cons(None, ("Trait error: associated type " + str(head(tail(d))) + " declared twice"))
        else:
            return xan_t18b_trait_body(tail(ms), map_put(assocs, str(head(tail(d))), xan_t18b_strs(tail(tail(d)))), methods, supers)
    elif (pairp(head(ms)) and symbolp(head(head(ms))) and al_truthy(xan_proper_list_p(head(ms)))):
        return xan_t18b_trait_body(tail(ms), assocs, cons(xan_t18b_parse_method(head(ms)), methods), supers)
    else:
        return cons(None, "Trait error: malformed trait entry")

# Convert a list of symbols into strings.
# local
def xan_t18b_strs(xs):
    if (not pairp(xs)):
        return None
    else:
        return cons(str(head(xs)), xan_t18b_strs(tail(xs)))

# True when symbol string `v` occurs in type `ty` outside associated-type projections.
# local
def xan_t18b_mentions_p(ty, v: str, assocs) -> bool:
    if (symbolp(ty) and (not (ty is None))):
        return al_equal(str(ty), v)
    elif (not pairp(ty)):
        return None
    elif (symbolp(head(ty)) and (str(head(ty)) in assocs)):
        return None
    else:
        return xan_t18b_mentions_list_p(tail(ty), v, assocs)

# Apply `xan-t18b-mentions-p` across a list of types.
# local
def xan_t18b_mentions_list_p(xs, v: str, assocs) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xan_t18b_mentions_p(head(xs), v, assocs)):
        return True
    else:
        return xan_t18b_mentions_list_p(tail(xs), v, assocs)

# Validate that every method has a non-reserved name and mentions every trait type parameter.
# local
def xan_t18b_chk_methods(ms, tps, assocs, tn: str):
    if (ms is None):
        return cons(True, None)
    elif al_truthy(xan_t9c_reserved_name_p(string_to_symbol(al_at(head(ms), 0)))):
        return cons(None, ("Trait error: method name " + al_at(head(ms), 0) + " is reserved"))
    else:
        miss = xan_t18b_first_unmentioned(tps, head(ms), assocs)
        if (miss is None):
            return xan_t18b_chk_methods(tail(ms), tps, assocs, tn)
        else:
            return cons(
                None,
                ("Trait error: method " + al_at(head(ms), 0) + " of trait " + tn + " does not mention type parameter " + miss)
            )

# First trait type parameter never mentioned by method `m`.
# local
def xan_t18b_first_unmentioned(tps, m, assocs):
    if (tps is None):
        return None
    elif (al_truthy(xan_t18b_mentions_list_p(xan_t18b_param_tys(al_at(m, 1), None), head(tps), assocs)) or
        al_truthy(xan_t18b_mentions_p(al_at(m, 2), head(tps), assocs))):
        return xan_t18b_first_unmentioned(tail(tps), m, assocs)
    else:
        return head(tps)

# Register all method names of trait `tn` into `mmap`, rejecting cross-trait clashes.
# local
def xan_t18b_reg_methods(ms, tn: str, mmap):
    if (ms is None):
        return cons(True, mmap)
    else:
        mn = al_at(head(ms), 0)
        if (mn in mmap):
            return cons(None, ("Trait error: method " + mn + " is declared by traits " + mmap.get(mn) + " and " + tn))
        else:
            return xan_t18b_reg_methods(tail(ms), tn, map_put(mmap, mn, tn))

# Register all associated type names of trait `tn` into `amap`, rejecting cross-trait clashes.
# local
def xan_t18b_reg_assocs(ks, tn: str, amap):
    if (ks is None):
        return cons(True, amap)
    else:
        an = head(ks)
        if (an in amap):
            return cons(
                None,
                ("Trait error: associated type " + an + " is declared by traits " + amap.get(an) + " and " + tn)
            )
        else:
            return xan_t18b_reg_assocs(tail(ks), tn, map_put(amap, an, tn))

# Validate one `(trait ...)` form: checks Rule 2 on every trait and registers effect-parameterized traits in `st`.
# Context `st` = `#(etraits mmap insts pimpls gens other-impls assocs sigs)`.
# local
def xan_t18b_add_trait(f, st):
    hdr = head(tail(f))
    tn = string_downcase(str(head(hdr)))
    return xan_let_ok(
        (sp(xan_t18b_split_trait_hdr(tail(hdr), tn, None, None, {})))(body(xan_t18b_trait_body(tail(tail(f)), {}, None, None))),
        (
            lambda tps, eps, assocs, methods, supers:
                xan_let_ok(
                    (_me(xan_t18b_chk_method_effs(methods, eps, tn)))(),
                    (cons(True, st) if (eps is None) else (cons(None, ("Trait error: trait " + tn + " needs at least one type parameter")) if (tps is None) else (
                        lambda tp_strs:
                            xan_let_ok(
                                (_dup(
                                    (
                                        cons(None, ("Trait error: duplicate trait " + tn))
                                        if (tn in al_at(st, 0))
                                        else cons(True, None)
                                    )
                                ))(
                                    _ms(xan_t18b_chk_methods(methods, tp_strs, assocs, tn)),
                                    vm(xan_t18b_build_varmap(eps, xan_t18b_pol_methods(methods, eps, {}), tn, {})),
                                    mm2(xan_t18b_reg_methods(methods, tn, al_at(st, 1))),
                                    am2(xan_t18b_reg_assocs(map_keys(assocs), tn, al_at(st, 6)))
                                ),
                                (
                                    lambda trec:
                                        cons(
                                            True,
                                            [
                                                map_put(al_at(st, 0), tn, trec),
                                                mm2,
                                                al_at(st, 2),
                                                al_at(st, 3),
                                                al_at(st, 4),
                                                al_at(st, 5),
                                                am2,
                                                al_at(st, 7)
                                            ]
                                        )
                                )([tn, tp_strs, eps, vm, assocs, methods, supers])
                            )
                    )(xan_t18b_strs(tps))))
                )
        )(head(sp), tail(sp), al_at(body, 0), al_at(body, 1), al_at(body, 2))
    )

# Collect all traits in `forms`, validating Rule 2 on every trait and indexing effect-parameterized traits.
# local
def xan_t18b_collect_traits(forms, st):
    if (forms is None):
        return cons(True, st)
    elif (pairp(head(forms)) and
        al_eq(head(head(forms)), sym("trait")) and
        al_truthy(xan_proper_list_p(head(forms))) and
        pairp(tail(head(forms))) and
        pairp(head(tail(head(forms)))) and
        symbolp(head(head(tail(head(forms)))))):
        return xan_let_ok((st2(xan_t18b_add_trait(head(forms), st)))(), xan_t18b_collect_traits(tail(forms), st2))
    else:
        return xan_t18b_collect_traits(tail(forms), st)

# Reject shorthand `(a Trait)` constraints when `Trait` is an effect-parameterized trait (Section 3.2 rule 10).
# local
def xan_t18b_chk_shorthand_list(ps, etraits, ctx: str):
    if (not pairp(ps)):
        return cons(True, None)
    elif al_eq(head(ps), sym(":where")):
        return cons(True, None)
    elif (pairp(head(ps)) and
        al_truthy(xan_proper_list_p(head(ps))) and
        (xan_proper_list_len(head(ps)) >= 2) and
        symbolp(head(head(ps)))):
        bad = xan_t18b_first_etrait(tail(head(ps)), etraits)
        if (not (bad is None)):
            return cons(
                None,
                ("Type error: constraint (" + str(head(head(ps))) + " " + bad + ") in " + ctx + " must give the effect arguments of trait " + bad + "; write :where (" + bad + " " + str(head(head(ps))) + " !e)")
            )
        else:
            return xan_t18b_chk_shorthand_list(tail(ps), etraits, ctx)
    else:
        return xan_t18b_chk_shorthand_list(tail(ps), etraits, ctx)

# First symbol in `ts` naming an effect-parameterized trait in `etraits`, or nil.
# local
def xan_t18b_first_etrait(ts, etraits):
    if (not pairp(ts)):
        return None
    elif (symbolp(head(ts)) and (string_downcase(str(head(ts))) in etraits)):
        return string_downcase(str(head(ts)))
    else:
        return xan_t18b_first_etrait(tail(ts), etraits)

# Check every constrained generic and parameterized impl header in `forms` against Rule 10 shorthand.
# local
def xan_t18b_chk_all_shorthand(forms, etraits):
    if (forms is None):
        return cons(True, None)
    else:
        f = head(forms)
        if (pairp(f) and
            al_truthy(xan_def_head_p(head(f))) and
            pairp(tail(f)) and
            pairp(head(tail(f))) and
            al_truthy(xan_proper_list_p(head(tail(f))))):
            return xan_let_ok(
                (_r(xan_t18b_chk_shorthand_list(tail(head(tail(f))), etraits, string_downcase(str(head(head(tail(f))))))))(),
                xan_t18b_chk_all_shorthand(tail(forms), etraits)
            )
        elif (al_truthy(xan_t15_pimpl_p(f)) and pairp(head(tail(f)))):
            return xan_let_ok(
                (_r(xan_t18b_chk_shorthand_list(head(tail(f)), etraits, ("impl of " + string_downcase(str(head(nth(2, f))))))))(),
                xan_t18b_chk_all_shorthand(tail(forms), etraits)
            )
        else:
            return xan_t18b_chk_all_shorthand(tail(forms), etraits)

# Split impl head args `(T1 ... Tn [E1 ... Ek])` into `(cons types effs)` given `n` type params and `m` effect params.
# local
def xan_t18b_split_impl_args(raw, n: int, m: int, tn: str):
    len_r = xan_proper_list_len(raw)
    if (len_r < n):
        return cons(
            None,
            ("Type error: trait " + tn + " expects " + str(n) + " type arguments, got " + str(len_r))
        )
    elif (len_r > al_wrap((n + m))):
        return cons(
            None,
            ("Impl error: too many effect arguments for trait " + tn + " (expected at most " + str(m) + ")")
        )
    else:
        tys = xan_t15_taken(raw, n)
        effs = xan_t15_dropn(raw, n)
        if (not al_truthy(xan_t18b_eff_arg_list_p(effs))):
            return cons(None, ("Impl error: invalid effect argument in impl of trait " + tn))
        else:
            return cons(True, cons(tys, xan_t18b_pad_effs(effs, m)))

# Pad an effect argument list to length `m` with `nil` (`!pure`).
# local
def xan_t18b_pad_effs(es, m: int):
    if (m <= 0):
        return None
    elif pairp(es):
        return cons(head(es), xan_t18b_pad_effs(tail(es), al_wrap((m - 1))))
    else:
        return cons(None, xan_t18b_pad_effs(None, al_wrap((m - 1))))

# Normalize a list of effect args under `em` and allowed `eps`, failing if any effect var is disallowed.
# local
def xan_t18b_norm_eff_list(es, em, eps, acc):
    if (es is None):
        return cons(True, reverse(acc))
    else:
        r = xan_t18b_eff_norm(head(es), em, eps)
        if (head(r) is None):
            return r
        else:
            return xan_t18b_norm_eff_list(tail(es), em, eps, cons(tail(r), acc))

# Extract the declared effect clause from an impl member `def` form, returning `(cons ok norm-eff)`.
# local
def xan_t18b_def_eff(d, em, eps):
    rest0 = tail(tail(tail(d)))
    rest1 = (
        tail(tail(rest0))
        if (pairp(rest0) and al_truthy(xan_arrow_sym_p(head(rest0))) and pairp(tail(rest0)))
        else rest0
    )
    raw_eff = (
        head(rest1)
        if (pairp(rest1) and al_truthy(xan_t18b_method_cap_p(head(rest1))) and pairp(tail(rest1)))
        else None
    )
    return xan_t18b_eff_norm(raw_eff, em, eps)

# Check that every impl method's declared effect clause matches `norm(sigma(trait_method_eff))` (Rule 8).
# local
def xan_t18b_chk_impl_effs(ms, defs, em, eps, tn: str, ty: str):
    if (ms is None):
        return cons(True, None)
    else:
        m = head(ms)
        mn = al_at(m, 0)
        d = al_map_get_or(defs, mn, None)
        if (d is None):
            return xan_t18b_chk_impl_effs(tail(ms), defs, em, eps, tn, ty)
        else:
            exp = xan_t18b_eff_norm(al_at(m, 3), em, eps)
            got = xan_t18b_def_eff(d, em, eps)
            if ((head(exp) is None) or (head(got) is None) or (not al_equal(tail(exp), tail(got)))):
                return cons(
                    None,
                    ("Impl error: method " + mn + " of trait " + tn + " for " + ty + " declares effects that differ from the trait")
                )
            else:
                return xan_t18b_chk_impl_effs(tail(ms), defs, em, eps, tn, ty)

# Find the first impure `(ep . eff)` binding of a concrete instance (or method with concrete cap), or nil if all pure.
# local
def xan_t18b_impure_info(tr, ty: str, norm_effs):
    hit = xan_t18b_first_impure_ep(al_at(tr, 2), norm_effs)
    if (not (hit is None)):
        return [al_at(tr, 0), ty, head(hit), xan_t18b_eff_fmt(tail(hit))]
    else:
        mhit = xan_t18b_first_impure_method(al_at(tr, 5), xan_t15_zip_map(al_at(tr, 2), norm_effs, {}))
        if (mhit is None):
            return None
        else:
            return [al_at(tr, 0), ty, head(al_at(tr, 2)), xan_t18b_eff_fmt(mhit)]

# First `(ep . eff)` pair where `eff` is non-empty, or nil.
# local
def xan_t18b_first_impure_ep(eps, effs):
    if ((eps is None) or (effs is None)):
        return None
    elif (not (head(effs) is None)):
        return cons(head(eps), head(effs))
    else:
        return xan_t18b_first_impure_ep(tail(eps), tail(effs))

# First method whose normalized substituted effect is non-empty, or nil.
# local
def xan_t18b_first_impure_method(ms, em):
    if (ms is None):
        return None
    else:
        r = xan_t18b_eff_norm(al_at(head(ms), 3), em, None)
        if (al_truthy(head(r)) and (not (tail(r) is None))):
            return tail(r)
        else:
            return xan_t18b_first_impure_method(tail(ms), em)

# Format a concrete type tuple as space-separated canonical keys.
# local
def xan_t18b_tuple_text(tup) -> str:
    if (tup is None):
        return ""
    elif (tail(tup) is None):
        return format_sexp(head(tup))
    else:
        return (format_sexp(head(tup)) + " " + xan_t18b_tuple_text(tail(tup)))

# Substitute effect map `em` (`"!e" -> norm-cap-list`) inside `(fn (...) R eff)` annotations of type `ty`.
# local
def xan_t18b_subst_eff_ty(ty, em):
    if (not pairp(ty)):
        return ty
    elif al_eq(head(ty), sym("quote")):
        return ty
    elif ((al_truthy(xan_t18b_is(head(ty), "fn")) or al_truthy(xan_t18b_is(head(ty), "function"))) and
        al_truthy(xan_proper_list_p(ty)) and
        al_num_eq(xan_proper_list_len(ty), 4)):
        ps = xan_t18b_subst_eff_ty_list(head(tail(ty)), em)
        rt = xan_t18b_subst_eff_ty(nth(2, ty), em)
        nr = xan_t18b_eff_norm(nth(3, ty), em, None)
        ne = (
            (sym("!pure") if (tail(nr) is None) else xan_t18b_eff_to_ast(tail(nr)))
            if al_truthy(head(nr))
            else nth(3, ty)
        )
        return [head(ty), ps, rt, ne]
    else:
        return cons(xan_t18b_subst_eff_ty(head(ty), em), xan_t18b_subst_eff_ty_list(tail(ty), em))

# Apply `xan-t18b-subst-eff-ty` across a list of types.
# local
def xan_t18b_subst_eff_ty_list(xs, em):
    if (not pairp(xs)):
        return xs
    else:
        return cons(xan_t18b_subst_eff_ty(head(xs), em), xan_t18b_subst_eff_ty_list(tail(xs), em))

# Substitute type bindings `bm` and effect bindings `em` in def `d`, updating its capability clause cleanly.
# local
def xan_t18b_subst_def(d, bm, em):
    d1 = xan_t15_map_annots(d, (lambda ty: xan_t18b_subst_eff_ty(xan_t15_tsubst(ty, bm), em)))
    rest0 = tail(tail(tail(d1)))
    has_ret = (
        (pairp(tail(rest0)) if al_truthy(xan_arrow_sym_p(head(rest0))) else None)
        if pairp(rest0)
        else None
    )
    rest1 = (tail(tail(rest0)) if al_truthy(has_ret) else rest0)
    has_cap = (
        (pairp(tail(rest1)) if al_truthy(xan_t18b_method_cap_p(head(rest1))) else None)
        if pairp(rest1)
        else None
    )
    body = (tail(rest1) if al_truthy(has_cap) else rest1)
    nr = (xan_t18b_eff_norm(head(rest1), em, None) if al_truthy(has_cap) else cons(True, None))
    ncap = (
        xan_t18b_eff_to_ast(tail(nr))
        if (al_truthy(has_cap) and al_truthy(head(nr)) and (not (tail(nr) is None)))
        else None
    )
    tail1 = (body if (ncap is None) else cons(ncap, body))
    tail2 = (cons(head(rest0), cons(head(tail(rest0)), tail1)) if al_truthy(has_ret) else tail1)
    return cons(head(d1), cons(head(tail(d1)), cons(nth(2, d1), tail2)))

# Split impl member forms into `#(defs binds)`.
# local
def xan_t18b_impl_members(ms, defs, binds, tn: str):
    if (not pairp(ms)):
        return cons(True, [defs, binds])
    elif (pairp(head(ms)) and
        al_truthy(xan_def_head_p(head(head(ms)))) and
        pairp(tail(head(ms))) and
        symbolp(head(tail(head(ms))))):
        mn = string_downcase(str(head(tail(head(ms)))))
        if (mn in defs):
            return cons(None, ("Impl error: method " + mn + " defined twice in an impl of " + tn))
        else:
            return xan_t18b_impl_members(tail(ms), map_put(defs, mn, head(ms)), binds, tn)
    elif (pairp(head(ms)) and
        al_truthy(xan_t18b_is(head(head(ms)), ":type")) and
        al_num_eq(xan_proper_list_len(head(ms)), 3) and
        symbolp(head(tail(head(ms))))):
        an = str(head(tail(head(ms))))
        if (an in binds):
            return cons(None, ("Impl error: associated type " + an + " bound twice in an impl of " + tn))
        else:
            return xan_t18b_impl_members(tail(ms), defs, map_put(binds, an, nth(2, head(ms))), tn)
    else:
        return cons(None, ("Impl error: malformed impl member in an impl of " + tn))

# Check impl completeness: all methods defined or defaulted, no unknown methods, all associated types bound.
# local
def xan_t18b_chk_impl_complete(tr, defs, binds, what: str):
    miss = xan_t18b_missing_method(al_at(tr, 5), defs)
    unk = xan_t18b_unknown_key(map_keys(defs), xan_t18b_mset(al_at(tr, 5), {}))
    unb = xan_t18b_unknown_key(map_keys(al_at(tr, 4)), binds)
    stray = xan_t18b_unknown_key(map_keys(binds), al_at(tr, 4))
    if (not (miss is None)):
        return cons(
            None,
            ("Impl error: impl of trait " + al_at(tr, 0) + " for " + what + " does not define method " + miss)
        )
    elif (not (unk is None)):
        return cons(None, ("Impl error: " + unk + " is not a method of trait " + al_at(tr, 0)))
    elif (not (unb is None)):
        return cons(
            None,
            ("Impl error: impl of trait " + al_at(tr, 0) + " for " + what + " does not bind associated type " + unb)
        )
    elif (not (stray is None)):
        return cons(None, ("Impl error: " + stray + " is not an associated type of trait " + al_at(tr, 0)))
    else:
        return cons(True, None)

# First method with neither an impl def nor a default body.
# local
def xan_t18b_missing_method(ms, defs):
    if (ms is None):
        return None
    elif ((al_at(head(ms), 0) in defs) or (not (al_at(head(ms), 5) is None))):
        return xan_t18b_missing_method(tail(ms), defs)
    else:
        return al_at(head(ms), 0)

# Method names as a lookup map.
# local
def xan_t18b_mset(ms, acc):
    if (ms is None):
        return acc
    else:
        return xan_t18b_mset(tail(ms), map_put(acc, al_at(head(ms), 0), True))

# First key in `ks` absent from map `m`.
# local
def xan_t18b_unknown_key(ks, m):
    if (ks is None):
        return None
    elif (head(ks) in m):
        return xan_t18b_unknown_key(tail(ks), m)
    else:
        return head(ks)

# Parse and register one concrete impl of an effect-parameterized trait.
# local
def xan_t18b_add_cimpl(f, st):
    head_2 = head(tail(f))
    tn = string_downcase(str(head(head_2)))
    tr = (al_at(st, 0)).get(tn)
    return xan_let_ok(
        (sp(xan_t18b_split_impl_args(tail(head_2), xan_proper_list_len(al_at(tr, 1)), xan_proper_list_len(al_at(tr, 2)), tn)))(),
        (
            lambda tup:
                (
                    lambda eff_raw:
                        (
                            lambda ty:
                                (
                                    lambda ev:
                                        (
                                            cons(
                                                None,
                                                ("Impl error: concrete impl of trait " + tn + " for " + ty + " cannot use effect variable " + ev)
                                            )
                                            if (not (ev is None))
                                            else xan_let_ok(
                                                (ne(xan_t18b_norm_eff_list(eff_raw, {}, None, None)))(
                                                    mb(xan_t18b_impl_members(tail(tail(f)), {}, {}, tn)),
                                                    _c(xan_t18b_chk_impl_complete(tr, al_at(mb, 0), al_at(mb, 1), ty)),
                                                    _e(xan_t18b_chk_impl_effs(al_at(tr, 5), al_at(mb, 0), xan_t15_zip_map(al_at(tr, 2), ne, {}), None, tn, ty))
                                                ),
                                                (
                                                    lambda imp:
                                                        (
                                                            lambda inst:
                                                                cons(
                                                                    True,
                                                                    [
                                                                        al_at(st, 0),
                                                                        al_at(st, 1),
                                                                        map_put(al_at(st, 2), tn, xan_append_fast(al_map_get_or(al_at(st, 2), tn, None), [inst])),
                                                                        al_at(st, 3),
                                                                        al_at(st, 4),
                                                                        al_at(st, 5),
                                                                        al_at(st, 6),
                                                                        al_at(st, 7)
                                                                    ]
                                                                )
                                                        )([tn, tup, ne, al_at(mb, 0), al_at(mb, 1), sym("concrete"), al_bool((imp is None)), imp])
                                                )(xan_t18b_impure_info(tr, ty, ne))
                                            )
                                        )
                                )(xan_t18b_first_evar(eff_raw))
                        )(xan_t18b_tuple_text(tup))
                )(tail(sp))
        )(head(sp))
    )

# Split a parameterized impl parameter list `(iparam ... [:where c ...])` into `#(tdecls ieps wcs)`.
# local
def xan_t18b_parse_pimpl_hdr(ps, tdecls, ieps):
    if (not pairp(ps)):
        return cons(True, [reverse(tdecls), reverse(ieps), None])
    elif al_eq(head(ps), sym(":where")):
        if (tail(ps) is None):
            return cons(None, "Type error: :where needs at least one constraint")
        else:
            return cons(True, [reverse(tdecls), reverse(ieps), tail(ps)])
    elif al_truthy(xan_sym_bang_p(head(ps))):
        if al_truthy(xan_eff_var_p(head(ps))):
            return xan_t18b_parse_pimpl_hdr(tail(ps), tdecls, cons(string_downcase(str(head(ps))), ieps))
        else:
            return cons(None, ("Impl error: invalid effect parameter " + string_downcase(str(head(ps)))))
    elif pairp(head(ps)):
        return xan_t18b_parse_pimpl_hdr(tail(ps), cons(xan_t18b_strs(head(ps)), tdecls), ieps)
    else:
        return xan_t18b_parse_pimpl_hdr(tail(ps), cons([str(head(ps))], tdecls), ieps)

# First impl effect parameter in `ieps` not occurring in effect position of any `:where` constraint in `wcs`.
# local
def xan_t18b_undetermined_iep(ieps, wcs, etraits):
    if (ieps is None):
        return None
    elif al_truthy(xan_t18b_iep_in_where_p(head(ieps), wcs, etraits)):
        return xan_t18b_undetermined_iep(tail(ieps), wcs, etraits)
    else:
        return head(ieps)

# True when effect var `ep` appears in the effect argument position of at least one trait constraint in `wcs`.
# local
def xan_t18b_iep_in_where_p(ep: str, wcs, etraits) -> bool:
    if (not pairp(wcs)):
        return None
    else:
        c = head(wcs)
        if (pairp(c) and symbolp(head(c)) and (string_downcase(str(head(c))) in etraits)):
            tr = etraits.get(string_downcase(str(head(c))))
            ea = xan_t15_dropn(tail(c), xan_proper_list_len(al_at(tr, 1)))
            if al_truthy(xan_t18b_eff_mentions_p(ea, ep)):
                return True
            else:
                return xan_t18b_iep_in_where_p(ep, tail(wcs), etraits)
        else:
            return xan_t18b_iep_in_where_p(ep, tail(wcs), etraits)

# True when effect var string `ep` occurs inside effect list/atom `e`.
# local
def xan_t18b_eff_mentions_p(e, ep: str) -> bool:
    if (e is None):
        return None
    elif symbolp(e):
        return al_equal(string_downcase(str(e)), ep)
    elif pairp(e):
        return al_or(xan_t18b_eff_mentions_p(head(e), ep), lambda: xan_t18b_eff_mentions_p(tail(e), ep))
    else:
        return None

# Parse and register one parameterized impl of an effect-parameterized trait.
# local
def xan_t18b_add_pimpl(f, st):
    head_2 = nth(2, f)
    tn = string_downcase(str(head(head_2)))
    tr = (al_at(st, 0)).get(tn)
    return xan_let_ok(
        (ph(xan_t18b_parse_pimpl_hdr(head(tail(f)), None, None)))(
            sp(xan_t18b_split_impl_args(tail(head_2), xan_proper_list_len(al_at(tr, 1)), xan_proper_list_len(al_at(tr, 2)), tn)),
            mb(xan_t18b_impl_members(xan_t15_dropn(f, 3), {}, {}, tn))
        ),
        (
            lambda tdecls:
                (
                    lambda ieps:
                        (
                            lambda wcs:
                                (
                                    lambda pats:
                                        (
                                            lambda peffs:
                                                (
                                                    lambda undet:
                                                        (
                                                            cons(
                                                                None,
                                                                ("Impl error: effect parameter " + undet + " of impl of trait " + tn + " is not determined by a :where constraint")
                                                            )
                                                            if (not (undet is None))
                                                            else xan_let_ok(
                                                                (ne(xan_t18b_norm_eff_list(peffs, {}, ieps, None)))(
                                                                    _c(xan_t18b_chk_impl_complete(tr, al_at(mb, 0), al_at(mb, 1), xan_t18b_tuple_text(pats))),
                                                                    _e(xan_t18b_chk_impl_effs(al_at(tr, 5), al_at(mb, 0), xan_t15_zip_map(al_at(tr, 2), ne, {}), ieps, tn, xan_t18b_tuple_text(pats)))
                                                                ),
                                                                (
                                                                    lambda pi:
                                                                        cons(
                                                                            True,
                                                                            [
                                                                                al_at(st, 0),
                                                                                al_at(st, 1),
                                                                                al_at(st, 2),
                                                                                map_put(al_at(st, 3), tn, cons(pi, al_map_get_or(al_at(st, 3), tn, None))),
                                                                                al_at(st, 4),
                                                                                al_at(st, 5),
                                                                                al_at(st, 6),
                                                                                al_at(st, 7)
                                                                            ]
                                                                        )
                                                                )([tn, tdecls, ieps, wcs, pats, peffs, al_at(mb, 0), al_at(mb, 1)])
                                                            )
                                                        )
                                                )(xan_t18b_undetermined_iep(ieps, wcs, al_at(st, 0)))
                                        )(tail(sp))
                                )(head(sp))
                        )(al_at(ph, 2))
                )(al_at(ph, 1))
        )(al_at(ph, 0))
    )

# True when `f` is an `(impl ...)` targeting a trait in `etraits`.
# local
def xan_t18b_impl_of_etrait_p(f, etraits) -> bool:
    return (
        (
            (
                (
                    (
                        lambda h:
                            (pairp(h) and (symbolp(head(h)) and al_bool((string_downcase(str(head(h))) in etraits))))
                    )((nth(2, f) if al_truthy(xan_t15_pimpl_p(f)) else head(tail(f))))
                    if (xan_proper_list_len(f) >= 2)
                    else None
                )
                if al_truthy(xan_proper_list_p(f))
                else None
            )
            if al_eq(head(f), sym("impl"))
            else None
        )
        if pairp(f)
        else None
    )

# Collect all impls of effect-parameterized traits and index non-effect concrete impls for mixed constraints.
# local
def xan_t18b_collect_impls(forms, st):
    if (forms is None):
        return cons(True, st)
    elif al_truthy(xan_t18b_impl_of_etrait_p(head(forms), al_at(st, 0))):
        return xan_let_ok(
            (st2(
                (
                    xan_t18b_add_pimpl(head(forms), st)
                    if al_truthy(xan_t15_pimpl_p(head(forms)))
                    else xan_t18b_add_cimpl(head(forms), st)
                )
            ))(),
            xan_t18b_collect_impls(tail(forms), st2)
        )
    elif (pairp(head(forms)) and
        al_eq(head(head(forms)), sym("impl")) and
        al_truthy(xan_proper_list_p(head(forms))) and
        (not al_truthy(xan_t15_pimpl_p(head(forms)))) and
        pairp(head(tail(head(forms)))) and
        symbolp(head(head(tail(head(forms))))) and
        pairp(tail(head(tail(head(forms)))))):
        h = head(tail(head(forms)))
        tn = string_downcase(str(head(h)))
        k = format_sexp(tail(h))
        return xan_t18b_collect_impls(tail(forms), [
            al_at(st, 0),
            al_at(st, 1),
            al_at(st, 2),
            al_at(st, 3),
            al_at(st, 4),
            map_put(al_at(st, 5), tn, cons(k, al_map_get_or(al_at(st, 5), tn, None))),
            al_at(st, 6),
            al_at(st, 7)
        ])
    else:
        return xan_t18b_collect_impls(tail(forms), st)

# First elements of a list of lists.
# local
def xan_t18b_map_car(xs):
    if (not pairp(xs)):
        return None
    else:
        return cons(head(head(xs)), xan_t18b_map_car(tail(xs)))

# Two impl target patterns unify (ignoring effect arguments, per Rule 11).
# local
def xan_t18b_unify_pos(p, q, vp, vq) -> bool:
    if (symbolp(p) and (not (p is None)) and (not (member(str(p), vp) is None))):
        return True
    elif (symbolp(q) and (not (q is None)) and (not (member(str(q), vq) is None))):
        return True
    elif (pairp(p) and
        pairp(q) and
        al_eq(head(p), head(q)) and
        al_num_eq(xan_proper_list_len(p), xan_proper_list_len(q))):
        return xan_t18b_unify_list(tail(p), tail(q), vp, vq)
    else:
        return al_equal(format_sexp(p), format_sexp(q))

# Apply `xan-t18b-unify-pos` across equal-length pattern lists.
# local
def xan_t18b_unify_list(ps, qs, vp, vq) -> bool:
    if (not pairp(ps)):
        return True
    elif al_truthy(xan_t18b_unify_pos(head(ps), head(qs), vp, vq)):
        return xan_t18b_unify_list(tail(ps), tail(qs), vp, vq)
    else:
        return None

# Coherence check (Rule 11): no two impls of one effect trait may have unifying target tuples (effects excluded).
# local
def xan_t18b_chk_overlap(tns, st):
    if (tns is None):
        return cons(True, None)
    else:
        tn = head(tns)
        c_pats = xan_t18b_inst_pats(al_map_get_or(al_at(st, 2), tn, None), None)
        p_pats = xan_t18b_pimpl_pats(al_map_get_or(al_at(st, 3), tn, None), None)
        bad = xan_t18b_first_overlap(xan_append_fast(c_pats, p_pats))
        if (bad is None):
            return xan_t18b_chk_overlap(tail(tns), st)
        else:
            return cons(None, ("Impl error: overlapping impls of trait " + tn + " for " + bad))

# Extract `(tuple . nil)` pairs for concrete instances.
# local
def xan_t18b_inst_pats(is_, acc):
    if (is_ is None):
        return acc
    elif al_eq(al_at(head(is_), 5), sym("concrete")):
        return xan_t18b_inst_pats(tail(is_), cons(cons(al_at(head(is_), 1), None), acc))
    else:
        return xan_t18b_inst_pats(tail(is_), acc)

# Extract `(pats . vars)` pairs for parameterized impls.
# local
def xan_t18b_pimpl_pats(pis, acc):
    if (pis is None):
        return acc
    else:
        return xan_t18b_pimpl_pats(tail(pis), cons(cons(al_at(head(pis), 4), xan_t18b_map_car(al_at(head(pis), 1))), acc))

# First overlapping pair of `(pats . vars)` entries, formatted as `(<t1>) and (<t2>)`.
# local
def xan_t18b_first_overlap(pats):
    if (pats is None):
        return None
    else:
        hit = xan_t18b_overlap_with(head(pats), tail(pats))
        if (hit is None):
            return xan_t18b_first_overlap(tail(pats))
        else:
            return hit

# Check one pattern against all later patterns.
# local
def xan_t18b_overlap_with(p, qs):
    if (qs is None):
        return None
    elif al_truthy(xan_t18b_unify_list(head(p), head(head(qs)), tail(p), tail(head(qs)))):
        return ("(" + xan_t18b_tuple_text(head(p)) + ") and (" + xan_t18b_tuple_text(head(head(qs))) + ")")
    else:
        return xan_t18b_overlap_with(p, tail(qs))

# Look up an instance of effect trait `tn` at exact concrete type tuple `tup`, or nil.
def xan_t18b_find_inst(tn: str, tup, st):
    return xan_t18b_find_inst_loop(al_map_get_or(al_at(st, 2), tn, None), format_sexp(tup))

# Loop helper of `xan-t18b-find-inst`.
# local
def xan_t18b_find_inst_loop(is_, k: str):
    if (is_ is None):
        return None
    elif al_equal(format_sexp(al_at(head(is_), 1)), k):
        return head(is_)
    else:
        return xan_t18b_find_inst_loop(tail(is_), k)

# Check whether a concrete tuple `tup` satisfies plain trait `tn` in `other-impls`.
# local
def xan_t18b_other_impl_p(tn: str, tup, st) -> bool:
    return al_bool((not (member(format_sexp(tup), al_map_get_or(al_at(st, 5), tn, None)) is None)))

# True when every variable in `vars` is bound in `bm`.
# local
def xan_t18b_all_bound(vars, bm) -> bool:
    if (vars is None):
        return True
    elif (head(vars) in bm):
        return xan_t18b_all_bound(tail(vars), bm)
    else:
        return None

# Substitute `bm` across a list of types.
# local
def xan_t18b_tsubst_list(xs, bm):
    if (not pairp(xs)):
        return xs
    else:
        return cons(xan_t15_tsubst(head(xs), bm), xan_t18b_tsubst_list(tail(xs), bm))

# Bind or variance-check effect arguments `eas` against concrete instance effects `ieffs` of trait `tr`.
# Returns `(cons ok updated-em)` or `(cons nil (vec tn ty-text ep actual-str req-str var-name))`.
# local
def xan_t18b_match_eff_args(eas, ieffs, eps, varmap, em, iep_set, tn: str, ty: str):
    if ((eas is None) or (ieffs is None) or (eps is None)):
        return cons(True, em)
    else:
        ea = head(eas)
        actual = head(ieffs)
        ep = head(eps)
        if (al_truthy(xan_eff_var_p(ea)) and (not (member(string_downcase(str(ea)), iep_set) is None))):
            ev = string_downcase(str(ea))
            u = xan_t18b_eff_union(al_map_get_or(em, ev, None), actual)
            return xan_t18b_match_eff_args(tail(eas), tail(ieffs), tail(eps), varmap, map_put(em, ev, u), iep_set, tn, ty)
        else:
            nr = xan_t18b_eff_norm(ea, {}, None)
            if (al_truthy(head(nr)) and al_truthy(xan_t18b_eff_compat_p(varmap.get(ep), actual, tail(nr)))):
                return xan_t18b_match_eff_args(tail(eas), tail(ieffs), tail(eps), varmap, em, iep_set, tn, ty)
            else:
                return cons(
                    None,
                    [
                        tn,
                        ty,
                        ep,
                        xan_t18b_eff_fmt(actual),
                        xan_t18b_eff_fmt((tail(nr) if al_truthy(head(nr)) else None)),
                        xan_t18b_var_name(varmap.get(ep))
                    ]
                )

# Check shorthand bounds `tdecls` and `:where` constraints `wcs` of a parameterized impl under `bm`, returning `(cons ok em)`.
# local
def xan_t18b_pimpl_check_cs(wcs, bm, em, ieps, st):
    if (wcs is None):
        return cons(True, em)
    else:
        c = head(wcs)
        if (not (pairp(c) and symbolp(head(c)))):
            return cons(None, None)
        elif (string_downcase(str(head(c))) in al_at(st, 0)):
            tn2 = string_downcase(str(head(c)))
            tr2 = (al_at(st, 0)).get(tn2)
            n2 = xan_proper_list_len(al_at(tr2, 1))
            m2 = xan_proper_list_len(al_at(tr2, 2))
            tup2 = xan_t18b_tsubst_list(xan_t15_taken(tail(c), n2), bm)
            ea2 = xan_t18b_pad_effs(xan_t15_dropn(tail(c), n2), m2)
            inst2 = xan_t18b_find_inst(tn2, tup2, st)
            if (inst2 is None):
                return cons(None, None)
            else:
                mr = xan_t18b_match_eff_args(ea2, al_at(inst2, 2), al_at(tr2, 2), al_at(tr2, 3), em, ieps, tn2, xan_t18b_tuple_text(tup2))
                if (head(mr) is None):
                    return cons(None, None)
                else:
                    return xan_t18b_pimpl_check_cs(tail(wcs), bm, tail(mr), ieps, st)
        else:
            tn2 = string_downcase(str(head(c)))
            tup2 = xan_t18b_tsubst_list(tail(c), bm)
            if al_truthy(xan_t18b_other_impl_p(tn2, tup2, st)):
                return xan_t18b_pimpl_check_cs(tail(wcs), bm, em, ieps, st)
            else:
                return cons(None, None)

# Check legacy single-parameter shorthand bounds in `tdecls`.
# local
def xan_t18b_pimpl_shorthand_ok(tdecls, bm, st) -> bool:
    if (tdecls is None):
        return True
    elif al_truthy(xan_t18b_has_all_other(tail(head(tdecls)), bm.get(head(head(tdecls))), st)):
        return xan_t18b_pimpl_shorthand_ok(tail(tdecls), bm, st)
    else:
        return None

# True when type `ty` implements every plain trait in `trs`.
# local
def xan_t18b_has_all_other(trs, ty, st) -> bool:
    if (trs is None):
        return True
    elif al_truthy(xan_t18b_other_impl_p(string_downcase(head(trs)), [ty], st)):
        return xan_t18b_has_all_other(tail(trs), ty, st)
    else:
        return None

# Try instantiating parameterized impl `pi` at concrete tuple `tup`; returns concrete instance vec or nil.
# local
def xan_t18b_pimpl_try(pi, tup, st):
    vars = xan_t18b_map_car(al_at(pi, 1))
    m = xan_t15_match_list(al_at(pi, 4), tup, vars, {}, {})
    if ((head(m) is None) or
        (not al_truthy(xan_t18b_all_bound(vars, tail(m)))) or
        (not al_truthy(xan_t18b_pimpl_shorthand_ok(al_at(pi, 1), tail(m), st)))):
        return None
    else:
        cr = xan_t18b_pimpl_check_cs(al_at(pi, 3), tail(m), {}, al_at(pi, 2), st)
        if (head(cr) is None):
            return None
        else:
            em = tail(cr)
            nr = xan_t18b_norm_eff_list(al_at(pi, 5), em, None, None)
            if (head(nr) is None):
                return None
            else:
                tr = (al_at(st, 0)).get(al_at(pi, 0))
                ty = xan_t18b_tuple_text(tup)
                sdefs = xan_t18b_subst_defs(map_keys(al_at(pi, 6)), al_at(pi, 6), tail(m), em, {})
                sbinds = xan_t18b_subst_binds(map_keys(al_at(pi, 7)), al_at(pi, 7), tail(m), {})
                imp = xan_t18b_impure_info(tr, ty, tail(nr))
                return [al_at(pi, 0), tup, tail(nr), sdefs, sbinds, sym("param"), al_bool((imp is None)), imp]

# Substitute type bindings `bm` and effect bindings `em` into every member def map entry.
# local
def xan_t18b_subst_defs(ks, defs, bm, em, acc):
    if (ks is None):
        return acc
    else:
        return xan_t18b_subst_defs(tail(ks), defs, bm, em, map_put(acc, head(ks), xan_t18b_subst_def(defs.get(head(ks)), bm, em)))

# Substitute type bindings `bm` into associated-type binding map entries.
# local
def xan_t18b_subst_binds(ks, binds, bm, acc):
    if (ks is None):
        return acc
    else:
        return xan_t18b_subst_binds(tail(ks), binds, bm, map_put(acc, head(ks), xan_t15_tsubst(binds.get(head(ks)), bm)))

# Add instance `inst` to `st` if not already present.
# local
def xan_t18b_add_inst(inst, st):
    if ((inst is None) or (not (xan_t18b_find_inst(al_at(inst, 0), al_at(inst, 1), st) is None))):
        return st
    else:
        return [
            al_at(st, 0),
            al_at(st, 1),
            map_put(al_at(st, 2), al_at(inst, 0), xan_append_fast(al_map_get_or(al_at(st, 2), al_at(inst, 0), None), [inst])),
            al_at(st, 3),
            al_at(st, 4),
            al_at(st, 5),
            al_at(st, 6),
            al_at(st, 7)
        ]

# Collect closed type annotations from defs and impl targets as demand for parameterized impls.
# local
def xan_t18b_demand(forms, st, acc):
    if (forms is None):
        return xan_t18b_demand_insts(map_keys(al_at(st, 2)), st, acc)
    elif (pairp(head(forms)) and
        al_truthy(xan_def_head_p(head(head(forms)))) and
        al_truthy(xan_proper_list_p(head(forms))) and
        (xan_proper_list_len(head(forms)) >= 4) and
        symbolp(head(tail(head(forms))))):
        d = head(forms)
        rest0 = tail(tail(tail(d)))
        rt = (
            [head(tail(rest0))]
            if (pairp(rest0) and al_truthy(xan_arrow_sym_p(head(rest0))) and pairp(tail(rest0)))
            else None
        )
        return xan_t18b_demand(tail(forms), st, xan_t18b_subterms(xan_append_fast(xan_t18b_param_tys(nth(2, d), None), rt), acc))
    else:
        return xan_t18b_demand(tail(forms), st, acc)

# Add concrete instance tuple types to the demand list.
# local
def xan_t18b_demand_insts(tns, st, acc):
    if (tns is None):
        return acc
    else:
        return xan_t18b_demand_insts(tail(tns), st, xan_t18b_demand_inst_list((al_at(st, 2)).get(head(tns)), acc))

# Add each instance's tuple types to demand.
# local
def xan_t18b_demand_inst_list(is_, acc):
    if (is_ is None):
        return acc
    else:
        return xan_t18b_demand_inst_list(tail(is_), xan_t18b_subterms(al_at(head(is_), 1), acc))

# Extract key-deduplicated type subterms from a type stack.
# local
def xan_t18b_subterms(stk, acc):
    if (stk is None):
        return acc
    elif (pairp(head(stk)) and al_truthy(xan_proper_list_p(head(stk))) and symbolp(head(head(stk)))):
        return xan_t18b_subterms(xan_append_fast(tail(head(stk)), tail(stk)), xan_t18b_add_ty(head(stk), acc))
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        (not al_truthy(xan_t15_kw_p(head(stk)))) and
        (not al_truthy(xan_sym_bang_p(head(stk))))):
        return xan_t18b_subterms(tail(stk), xan_t18b_add_ty(head(stk), acc))
    else:
        return xan_t18b_subterms(tail(stk), acc)

# Add `ty` to `acc` if its key is absent.
# local
def xan_t18b_add_ty(ty, acc):
    if al_truthy(xan_t18b_ty_mem(format_sexp(ty), acc)):
        return acc
    else:
        return cons(ty, acc)

# True when key `k` matches some type in `tys`.
# local
def xan_t18b_ty_mem(k: str, tys) -> bool:
    if (tys is None):
        return None
    elif al_equal(format_sexp(head(tys)), k):
        return True
    else:
        return xan_t18b_ty_mem(k, tail(tys))

# Run bounded fixpoint instantiation of parameterized impls against demanded types.
# local
def xan_t18b_inst_fix(dem, st, fuel: int):
    if (fuel <= 0):
        return st
    else:
        st2 = xan_t18b_inst_round(map_keys(al_at(st, 3)), dem, st)
        if al_num_eq(xan_t18b_inst_count(map_keys(al_at(st2, 2)), st2, 0), xan_t18b_inst_count(map_keys(al_at(st, 2)), st, 0)):
            return st2
        else:
            return xan_t18b_inst_fix(dem, st2, al_wrap((fuel - 1)))

# Count total concrete instances in `st`.
# local
def xan_t18b_inst_count(tns, st, n: int) -> int:
    if (tns is None):
        return n
    else:
        return xan_t18b_inst_count(tail(tns), st, al_wrap((n + xan_proper_list_len((al_at(st, 2)).get(head(tns))))))

# One round trying every parameterized impl over matching demanded tuples.
# local
def xan_t18b_inst_round(tns, dem, st):
    if (tns is None):
        return st
    else:
        return xan_t18b_inst_round(tail(tns), dem, xan_t18b_inst_pimpls((al_at(st, 3)).get(head(tns)), dem, st))

# Try each parameterized impl in `pis`.
# local
def xan_t18b_inst_pimpls(pis, dem, st):
    if (pis is None):
        return st
    else:
        return xan_t18b_inst_pimpls(tail(pis), dem, xan_t18b_inst_tuples(head(pis), xan_t18b_pimpl_cands(al_at(head(pis), 4), xan_t18b_map_car(al_at(head(pis), 1)), dem), st))

# Candidate tuples for parameterized impl patterns from demanded types.
# local
def xan_t18b_pimpl_cands(pats, vars, dem):
    if (pats is None):
        return [None]
    else:
        return xan_t18b_cross(xan_t18b_pos_cands(head(pats), vars, dem, None), xan_t18b_pimpl_cands(tail(pats), vars, dem), None)

# Demanded types matching one pattern position.
# local
def xan_t18b_pos_cands(p, vars, dem, acc):
    if (dem is None):
        return acc
    elif al_truthy(head(xan_t15_match(p, head(dem), vars, {}, {}))):
        return xan_t18b_pos_cands(p, vars, tail(dem), cons(head(dem), acc))
    else:
        return xan_t18b_pos_cands(p, vars, tail(dem), acc)

# Bounded Cartesian product.
# local
def xan_t18b_cross(xs, rest, acc):
    if ((xs is None) or (xan_proper_list_len(acc) > 256)):
        return acc
    else:
        return xan_t18b_cross(tail(xs), rest, xan_append_fast(xan_t18b_cons_each(head(xs), rest, None), acc))

# Prefix `x` onto each tuple in `ts`.
# local
def xan_t18b_cons_each(x, ts, acc):
    if (ts is None):
        return acc
    else:
        return xan_t18b_cons_each(x, tail(ts), cons(cons(x, head(ts)), acc))

# Try `pi` on every candidate tuple in `tuples`.
# local
def xan_t18b_inst_tuples(pi, tuples, st):
    if (tuples is None):
        return st
    else:
        return xan_t18b_inst_tuples(pi, tail(tuples), xan_t18b_add_inst(xan_t18b_pimpl_try(pi, head(tuples), st), st))

# Try serving an on-demand missing instance `(tn . tup)` from parameterized impls.
# local
def xan_t18b_serve_need(need, st):
    return xan_t18b_serve_loop(al_map_get_or(al_at(st, 3), head(need), None), tail(need), st)

# Loop helper of `xan-t18b-serve-need`.
# local
def xan_t18b_serve_loop(pis, tup, st):
    if (pis is None):
        return None
    else:
        i = xan_t18b_pimpl_try(head(pis), tup, st)
        if (i is None):
            return xan_t18b_serve_loop(tail(pis), tup, st)
        else:
            return i

# Split generic header `(g ... [:where c ...])` into `#(name tvars geps cs)`.
# local
def xan_t18b_parse_gen_hdr(hdr):
    g = string_downcase(str(head(hdr)))
    sw = xan_t15_split_where(tail(hdr), None)
    return xan_t18b_split_gen_pre(head(sw), g, None, None, (None if al_eq(tail(sw), sym("none")) else tail(sw)))

# Partition generic pre-`:where` params into type vars, shorthand constraints, and effect vars.
# local
def xan_t18b_split_gen_pre(ps, g: str, tvs, eps, cs):
    if (not pairp(ps)):
        return [g, reverse(tvs), reverse(eps), cs]
    elif al_truthy(xan_sym_bang_p(head(ps))):
        return xan_t18b_split_gen_pre(tail(ps), g, tvs, cons(string_downcase(str(head(ps))), eps), cs)
    elif (pairp(head(ps)) and symbolp(head(head(ps)))):
        return xan_t18b_split_gen_pre(tail(ps), g, cons(str(head(head(ps))), tvs), eps, xan_t18b_shorthand_cs(tail(head(ps)), head(head(ps)), cs))
    elif (symbolp(head(ps)) and (not (head(ps) is None))):
        return xan_t18b_split_gen_pre(tail(ps), g, cons(str(head(ps)), tvs), eps, cs)
    else:
        return xan_t18b_split_gen_pre(tail(ps), g, tvs, eps, cs)

# Expand `(a T1 T2)` into `(T1 a)` and `(T2 a)` constraints.
# local
def xan_t18b_shorthand_cs(trs, v, cs):
    if (not pairp(trs)):
        return cs
    else:
        return xan_t18b_shorthand_cs(tail(trs), v, cons([head(trs), v], cs))

# True when constraint list `cs` mentions at least one trait in `etraits`.
# local
def xan_t18b_cs_uses_etrait_p(cs, etraits) -> bool:
    if (not pairp(cs)):
        return None
    elif (pairp(head(cs)) and
        symbolp(head(head(cs))) and
        (string_downcase(str(head(head(cs)))) in etraits)):
        return True
    else:
        return xan_t18b_cs_uses_etrait_p(tail(cs), etraits)

# Validate every constraint of an effect-trait constrained generic `g`.
# local
def xan_t18b_chk_gen_cs(cs, geps, st, g: str):
    if (cs is None):
        return cons(True, None)
    elif (not (pairp(head(cs)) and al_truthy(xan_proper_list_p(head(cs))) and symbolp(head(head(cs))))):
        return cons(None, ("Type error: malformed constraint in " + g))
    elif al_eq(head(head(cs)), sym("=")):
        if (al_num_eq(xan_proper_list_len(head(cs)), 3) and
            pairp(head(tail(head(cs)))) and
            symbolp(head(head(tail(head(cs))))) and
            (str(head(head(tail(head(cs))))) in al_at(st, 6))):
            return xan_t18b_chk_gen_cs(tail(cs), geps, st, g)
        else:
            return cons(None, ("Type error: malformed equality constraint in " + g))
    elif (string_downcase(str(head(head(cs)))) in al_at(st, 0)):
        tn = string_downcase(str(head(head(cs))))
        tr = (al_at(st, 0)).get(tn)
        n = xan_proper_list_len(al_at(tr, 1))
        m = xan_proper_list_len(al_at(tr, 2))
        argc = xan_proper_list_len(tail(head(cs)))
        if ((argc < n) or (argc > al_wrap((n + m)))):
            return cons(None, ("Type error: trait " + tn + " expects " + str(n) + " type arguments, got " + str(argc)))
        else:
            ea = xan_t15_dropn(tail(head(cs)), n)
            bad = xan_t18b_first_undecl_eff(ea, geps)
            if (not (bad is None)):
                return cons(None, ("Type error: undeclared effect variable " + bad + " in :where of " + g))
            else:
                return xan_t18b_chk_gen_cs(tail(cs), geps, st, g)
    else:
        return xan_t18b_chk_gen_cs(tail(cs), geps, st, g)

# Solve a constraint list over all instances (pure and impure), returning a list of `#(tm em imp)` solutions.
# local
def xan_t18b_solve_cs(cs, tvars, geps, sols, st):
    if ((sols is None) or (cs is None)):
        return sols
    elif (xan_proper_list_len(sols) > 64):
        return sols
    else:
        return xan_t18b_solve_cs(tail(cs), tvars, geps, xan_t18b_solve_one(head(cs), tvars, geps, sols, st, None), st)

# Extend every partial solution by one constraint `c`.
# local
def xan_t18b_solve_one(c, tvars, geps, sols, st, acc):
    if (sols is None):
        return acc
    else:
        return xan_t18b_solve_one(c, tvars, geps, tail(sols), st, xan_append_fast(xan_t18b_ext_sol(c, tvars, geps, head(sols), st), acc))

# All extensions of one partial solution `#(tm em imp)` by constraint `c`.
# local
def xan_t18b_ext_sol(c, tvars, geps, sol, st):
    tn = string_downcase(str(head(c)))
    tm = al_at(sol, 0)
    em = al_at(sol, 1)
    imp = al_at(sol, 2)
    if al_eq(head(c), sym("=")):
        a = xan_t18b_norm_proj(xan_t15_tsubst(head(tail(c)), tm), st)
        b = xan_t18b_norm_proj(xan_t15_tsubst(nth(2, c), tm), st)
        if (al_truthy(head(a)) and
            al_truthy(head(b)) and
            al_equal(format_sexp(tail(a)), format_sexp(tail(b)))):
            return [sol]
        else:
            return None
    elif (tn in al_at(st, 0)):
        tr = (al_at(st, 0)).get(tn)
        n = xan_proper_list_len(al_at(tr, 1))
        m = xan_proper_list_len(al_at(tr, 2))
        targs = xan_t15_taken(tail(c), n)
        eargs = xan_t18b_pad_effs(xan_t15_dropn(tail(c), n), m)
        return xan_t18b_ext_etrait(tr, targs, eargs, tvars, geps, tm, em, imp, al_map_get_or(al_at(st, 2), tn, None), None)
    else:
        tup = xan_t18b_tsubst_list(tail(c), tm)
        if al_truthy(xan_t18b_other_impl_p(tn, tup, st)):
            return [sol]
        else:
            return None

# Extend a solution over every instance of effect trait `tr` matching `targs` and `eargs`.
# local
def xan_t18b_ext_etrait(tr, targs, eargs, tvars, geps, tm, em, imp, is_, acc):
    if (is_ is None):
        return acc
    else:
        inst = head(is_)
        m = xan_t15_match_list(targs, al_at(inst, 1), tvars, tm, {})
        if (head(m) is None):
            return xan_t18b_ext_etrait(tr, targs, eargs, tvars, geps, tm, em, imp, tail(is_), acc)
        else:
            er = xan_t18b_match_eff_args(eargs, al_at(inst, 2), al_at(tr, 2), al_at(tr, 3), em, geps, al_at(tr, 0), xan_t18b_tuple_text(al_at(inst, 1)))
            if (head(er) is None):
                return xan_t18b_ext_etrait(tr, targs, eargs, tvars, geps, tm, em, imp, tail(is_), acc)
            else:
                imp2 = (imp if (not (imp is None)) else al_at(inst, 7))
                return xan_t18b_ext_etrait(tr, targs, eargs, tvars, geps, tm, em, imp, tail(is_), cons([tail(m), tail(er), imp2], acc))

# Normalize an associated-type projection `(Assoc T ...)` through the effect-trait instance table.
# local
def xan_t18b_norm_proj(ty, st):
    if (not pairp(ty)):
        return cons(True, ty)
    elif al_eq(head(ty), sym("quote")):
        return cons(True, ty)
    elif (symbolp(head(ty)) and (str(head(ty)) in al_at(st, 6))):
        an = str(head(ty))
        tn = (al_at(st, 6)).get(an)
        inst = xan_t18b_find_inst(tn, tail(ty), st)
        if (inst is None):
            return cons(
                None,
                ("Type error: projection (" + an + " " + xan_t18b_tuple_text(tail(ty)) + ") has no impl")
            )
        else:
            return cons(True, al_map_get_or(al_at(inst, 4), an, None))
    else:
        return cons(True, ty)

# Collect constrained type variables appearing in `cs`.
# local
def xan_t18b_cs_vars(cs, tvars, acc):
    if (cs is None):
        return acc
    else:
        return xan_t18b_cs_vars(tail(cs), tvars, xan_t18b_vars_in([head(cs)], tvars, acc))

# Collect variables from `tvars` occurring in `stk`.
# local
def xan_t18b_vars_in(stk, tvars, acc):
    if (stk is None):
        return acc
    elif pairp(head(stk)):
        return xan_t18b_vars_in(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), tvars, acc)
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        (not (member(str(head(stk)), tvars) is None)) and
        (member(str(head(stk)), acc) is None)):
        return xan_t18b_vars_in(tail(stk), tvars, cons(str(head(stk)), acc))
    else:
        return xan_t18b_vars_in(tail(stk), tvars, acc)

# Deduplicate full solutions and mark each with `pure-p` (checking the generic's own substituted effect clause too).
# local
def xan_t18b_finish_sols(sols, cvars, f, geps, acc, seen):
    if (sols is None):
        return reverse(acc)
    else:
        s = head(sols)
        tm = al_at(s, 0)
        em = al_at(s, 1)
        imp = al_at(s, 2)
        if (not al_truthy(xan_t18b_all_bound(cvars, tm))):
            return xan_t18b_finish_sols(tail(sols), cvars, f, geps, acc, seen)
        else:
            k = format_sexp(xan_t18b_sol_tuple(tm, cvars))
            if (k in seen):
                return xan_t18b_finish_sols(tail(sols), cvars, f, geps, acc, seen)
            else:
                de = xan_t18b_def_eff(f, em, None)
                pure_p = ((al_bool((tail(de) is None)) if al_truthy(head(de)) else None) if (imp is None) else None)
                return xan_t18b_finish_sols(tail(sols), cvars, f, geps, cons([tm, em, pure_p, imp], acc), map_put(seen, k, True))

# Tuple of bound types for `cvars` in order.
# local
def xan_t18b_sol_tuple(tm, cvars):
    if (cvars is None):
        return None
    else:
        return cons(tm.get(head(cvars)), xan_t18b_sol_tuple(tm, tail(cvars)))

# Collect and solve every constrained generic in `forms` whose constraints mention an effect trait.
# local
def xan_t18b_collect_gens(forms, st, gens):
    if (forms is None):
        return cons(True, gens)
    else:
        f = head(forms)
        if (pairp(f) and
            al_truthy(xan_def_head_p(head(f))) and
            pairp(tail(f)) and
            pairp(head(tail(f))) and
            al_truthy(xan_proper_list_p(head(tail(f))))):
            gh = xan_t18b_parse_gen_hdr(head(tail(f)))
            g = al_at(gh, 0)
            tvars = al_at(gh, 1)
            geps = al_at(gh, 2)
            cs = al_at(gh, 3)
            if (not al_truthy(xan_t18b_cs_uses_etrait_p(cs, al_at(st, 0)))):
                return xan_t18b_collect_gens(tail(forms), st, gens)
            else:
                return xan_let_ok(
                    (_c(xan_t18b_chk_gen_cs(cs, geps, st, g)))(),
                    (
                        lambda cvars:
                            (
                                lambda raw:
                                    (
                                        lambda sols:
                                            xan_t18b_collect_gens(tail(forms), st, map_put(gens, g, [g, tvars, geps, cvars, cs, f, sols]))
                                    )(xan_t18b_finish_sols(raw, cvars, f, geps, None, {}))
                            )(xan_t18b_solve_cs(cs, tvars, geps, [[{}, {}, None]], st))
                    )(xan_t18b_cs_vars(cs, tvars, None))
                )
        else:
            return xan_t18b_collect_gens(tail(forms), st, gens)

# Register struct constructor (`make-S` and module-flattened `m__make-S`) and field-accessor signatures into `sigs`.
# local
def xan_t18b_struct_sigs(f, sigs):
    hdr = head(tail(f))
    is_p = (xan_proper_list_p(hdr) if pairp(hdr) else None)
    sn = (head(hdr) if al_truthy(is_p) else hdr)
    raw_tps = (tail(hdr) if al_truthy(is_p) else None)
    tvs = xan_t18b_struct_tvs(raw_tps, None)
    self_ty = (hdr if al_truthy(is_p) else sn)
    fs = (
        head(tail(tail(f)))
        if (pairp(tail(tail(f))) and pairp(head(tail(tail(f)))) and pairp(head(head(tail(tail(f))))))
        else tail(tail(f))
    )
    ftys = xan_t18b_param_tys(fs, None)
    sstr = string_downcase(str(sn))
    cut = xan_t9c_last_uu(sstr, 0, 0)
    ctor_sig = [tvs, ftys, self_ty]
    s1 = map_put(sigs, ("make-" + sstr), ctor_sig)
    s2 = (
        map_put(s1, (al_sub(sstr, 0, cut) + "make-" + al_sub(sstr, cut, al_len(sstr))), ctor_sig)
        if (cut > 0)
        else s1
    )
    return xan_t18b_struct_acc_sigs(sstr, tvs, self_ty, fs, s2)

# Extract type-variable names (excluding effect variables) from a struct header tail.
# local
def xan_t18b_struct_tvs(ps, acc):
    if (not pairp(ps)):
        return reverse(acc)
    elif (symbolp(head(ps)) and (not (head(ps) is None)) and (not al_truthy(xan_sym_bang_p(head(ps))))):
        return xan_t18b_struct_tvs(tail(ps), cons(str(head(ps)), acc))
    else:
        return xan_t18b_struct_tvs(tail(ps), acc)

# Register `struct-field` accessor and `struct-with-field` updater signatures for each field.
# local
def xan_t18b_struct_acc_sigs(sstr: str, tvs, self_ty, fs, sigs):
    if (not pairp(fs)):
        return sigs
    else:
        fl = head(fs)
        if (pairp(fl) and symbolp(head(fl)) and pairp(tail(fl))):
            fn = string_downcase(str(head(fl)))
            ft = head(tail(fl))
            s1 = map_put(sigs, (sstr + "-" + fn), [tvs, [self_ty], ft])
            s2 = map_put(s1, (sstr + "-with-" + fn), [tvs, [self_ty, ft], self_ty])
            return xan_t18b_struct_acc_sigs(sstr, tvs, self_ty, tail(fs), s2)
        else:
            return xan_t18b_struct_acc_sigs(sstr, tvs, self_ty, tail(fs), sigs)

# Collect plain def and struct constructor/accessor signatures `(tvars ptys ret)` for local type inference.
# local
def xan_t18b_collect_psigs(forms, gens, sigs):
    if (forms is None):
        return sigs
    else:
        f = head(forms)
        if (pairp(f) and
            (al_eq(head(f), sym("struct")) or al_eq(head(f), sym("defstruct"))) and
            al_truthy(xan_proper_list_p(f)) and
            pairp(tail(f))):
            return xan_t18b_collect_psigs(tail(forms), gens, xan_t18b_struct_sigs(f, sigs))
        elif (pairp(f) and
            al_truthy(xan_def_head_p(head(f))) and
            al_truthy(xan_proper_list_p(f)) and
            (xan_proper_list_len(f) >= 4) and
            al_truthy(xan_proper_list_p(nth(2, f)))):
            hdr = head(tail(f))
            nm = (head(hdr) if pairp(hdr) else hdr)
            low = (string_downcase(str(nm)) if symbolp(nm) else "")
            rest0 = tail(tail(tail(f)))
            rt = (
                head(tail(rest0))
                if (pairp(rest0) and al_truthy(xan_arrow_sym_p(head(rest0))) and pairp(tail(rest0)))
                else None
            )
            return xan_t18b_collect_psigs(tail(forms), gens, (
                map_put(sigs, low, [
                    (al_at(xan_t18b_parse_gen_hdr(hdr), 1) if pairp(hdr) else None),
                    xan_t18b_param_tys(nth(2, f), None),
                    rt
                ])
                if (symbolp(nm) and (not (low in gens)))
                else sigs
            ))
        else:
            return xan_t18b_collect_psigs(tail(forms), gens, sigs)

# True when def form `f` declares a concrete capability clause (and no contracts).
# local
def xan_t18b_uncontracted_eff_def_p(f) -> bool:
    if (not (pairp(f) and
        al_truthy(xan_def_head_p(head(f))) and
        al_truthy(xan_proper_list_p(f)) and
        (xan_proper_list_len(f) >= 4))):
        return None
    else:
        rest0 = tail(tail(tail(f)))
        rest1 = (
            tail(tail(rest0))
            if (pairp(rest0) and al_truthy(xan_arrow_sym_p(head(rest0))) and pairp(tail(rest0)))
            else rest0
        )
        return (
            (
                (pairp(tail(rest1)) and al_bool((not al_truthy(xan_t18b_has_contract_p(tail(rest1))))))
                if al_truthy(xan_cap_form_p(head(rest1)))
                else None
            )
            if pairp(rest1)
            else None
        )

# True when any leading clause of a def body is `requires`, `ensures`, or `decreases`.
# local
def xan_t18b_has_contract_p(xs) -> bool:
    if (not pairp(xs)):
        return None
    elif (pairp(head(xs)) and
        symbolp(head(head(xs))) and
        al_truthy((
            lambda h:
                (al_equal(h, "requires") or (al_equal(h, "ensures") or al_equal(h, "decreases")))
        )(string_downcase(str(head(head(xs))))))):
        return True
    else:
        return None

# Map lowercased top-level def names to their forms and seed requested targets (pure defs, contracted defs, laws, exprs).
# local
def xan_t18b_reach_seeds(forms, defs, seeds):
    if (forms is None):
        return cons(defs, seeds)
    else:
        f = head(forms)
        if (pairp(f) and al_truthy(xan_def_head_p(head(f))) and pairp(tail(f))):
            hdr = head(tail(f))
            nm = (head(hdr) if pairp(hdr) else hdr)
            low = (string_downcase(str(nm)) if symbolp(nm) else "")
            defs2 = (map_put(defs, low, f) if (al_len(low) > 0) else defs)
            eff_only = xan_t18b_uncontracted_eff_def_p(f)
            return xan_t18b_reach_seeds(tail(forms), defs2, (seeds if al_truthy(eff_only) else cons(f, seeds)))
        elif (pairp(f) and al_truthy(member(head(f), [sym("law"), sym("bidi-law"), sym("verify-theorem")]))):
            return xan_t18b_reach_seeds(tail(forms), defs, cons(f, seeds))
        elif (pairp(f) and
            (not al_truthy(member(
                head(f),
                [
                    sym("trait"),
                    sym("impl"),
                    sym("struct"),
                    sym("defstruct"),
                    sym("data"),
                    sym("type"),
                    sym("export"),
                    sym("export-c"),
                    sym("extern-c")
                ]
            )))):
            return xan_t18b_reach_seeds(tail(forms), defs, cons(f, seeds))
        else:
            return xan_t18b_reach_seeds(tail(forms), defs, seeds)

# Compute conservative transitive call-graph closure of reachable top-level def names from `seeds`.
# local
def xan_t18b_reach_close(stk, defs, reach):
    if (stk is None):
        return reach
    else:
        x = head(stk)
        rem = tail(stk)
        if pairp(x):
            if al_eq(head(x), sym("quote")):
                return xan_t18b_reach_close(rem, defs, reach)
            else:
                return xan_t18b_reach_close(cons(head(x), cons(tail(x), rem)), defs, reach)
        elif (symbolp(x) and (not (x is None))):
            low = string_downcase(str(x))
            if ((low in defs) and (not (low in reach))):
                return xan_t18b_reach_close(cons(defs.get(low), rem), defs, map_put(reach, low, True))
            else:
                return xan_t18b_reach_close(rem, defs, reach)
        else:
            return xan_t18b_reach_close(rem, defs, reach)

# Mark initial seed def names in `reach` and close over symbol references.
# local
def xan_t18b_compute_reach(forms):
    ds = xan_t18b_reach_seeds(forms, {}, None)
    defs = head(ds)
    seeds = tail(ds)
    r0 = xan_t18b_mark_seed_defs(seeds, {})
    return xan_t18b_reach_close(seeds, defs, r0)

# Mark every seed def's lowercased name in `reach`.
# local
def xan_t18b_mark_seed_defs(seeds, reach):
    if (seeds is None):
        return reach
    else:
        f = head(seeds)
        return xan_t18b_mark_seed_defs(tail(seeds), (
            (
                lambda nm:
                    (map_put(reach, string_downcase(str(nm)), True) if symbolp(nm) else reach)
            )((head(head(tail(f))) if pairp(head(tail(f))) else head(tail(f))))
            if (pairp(f) and al_truthy(xan_def_head_p(head(f))) and pairp(tail(f)))
            else reach
        ))

# Fail closed on any `(dyn <t>)` or `(pack-dyn <t> ...)` in any requested/reachable form (Section 10.1 verify text).
# local
def xan_t18b_chk_reach_dyn(forms, reach, dts):
    if (forms is None):
        return cons(True, None)
    else:
        f = head(forms)
        if (pairp(f) and al_truthy(xan_def_head_p(head(f))) and pairp(tail(f))):
            nm = (head(head(tail(f))) if pairp(head(tail(f))) else head(tail(f)))
            low = (string_downcase(str(nm)) if symbolp(nm) else "")
            if (not (low in reach)):
                return xan_t18b_chk_reach_dyn(tail(forms), reach, dts)
            else:
                hit = xan_t18b_find_dyn_work([tail(tail(f))], dts)
                if (not (hit is None)):
                    return cons(None, ("Unmodelled dyn value: (dyn " + hit + ") in defun " + low))
                else:
                    return xan_t18b_chk_reach_dyn(tail(forms), reach, dts)
        elif (pairp(f) and
            al_truthy(member(head(f), [sym("law"), sym("bidi-law"), sym("verify-theorem")])) and
            pairp(tail(f))):
            hit = xan_t18b_find_dyn_work([tail(tail(f))], dts)
            if (not (hit is None)):
                return cons(
                    None,
                    ("Unmodelled dyn value: (dyn " + hit + ") in law " + string_downcase(str(head(tail(f)))))
                )
            else:
                return xan_t18b_chk_reach_dyn(tail(forms), reach, dts)
        elif (pairp(f) and
            (not al_truthy(member(
                head(f),
                [
                    sym("trait"),
                    sym("impl"),
                    sym("struct"),
                    sym("defstruct"),
                    sym("data"),
                    sym("type"),
                    sym("export"),
                    sym("export-c"),
                    sym("extern-c")
                ]
            )))):
            hit = xan_t18b_find_dyn_work([f], dts)
            if (not (hit is None)):
                return cons(None, ("Unmodelled dyn value: (dyn " + hit + ") in top-level"))
            else:
                return xan_t18b_chk_reach_dyn(tail(forms), reach, dts)
        else:
            return xan_t18b_chk_reach_dyn(tail(forms), reach, dts)

# Lowered name of an effect-trait method at concrete tuple `tup`.
def xan_t18b_impl_name(tn: str, tup, m: str):
    return string_to_symbol(("__xt18_impl_" + xan_t9c_zenc(tn) + "_" + xan_t18b_comps(tup) + "_" + xan_t9c_zenc(m)))

# Lowered name of an effect-trait constrained generic at solution tuple `tup`.
def xan_t18b_gen_inst_name(g: str, tup):
    return string_to_symbol((g + "__xt18_" + ("unit" if (tup is None) else xan_t18b_comps(tup))))

# Join z-encoded type keys of `tup` with `__`.
# local
def xan_t18b_comps(tup) -> str:
    if (tail(tup) is None):
        return xan_t9c_zenc(format_sexp(head(tup)))
    else:
        return (xan_t9c_zenc(format_sexp(head(tup))) + "__" + xan_t18b_comps(tail(tup)))

# Format the exact Section 3.3 alien-verify diagnostic for an impure trait instance.
# local
def xan_t18b_impure_err(info) -> str:
    return ("Impure trait instance: " + al_at(info, 0) + " for " + al_at(info, 1) + " binds " + al_at(info, 2) + " to " + al_at(info, 3) + "; only pure instances are verified")

# Walker success/failure records: `#(ok expr ty need)`.
# local
def xan_t18b_wok(e, ty):
    return [True, e, ty, None]

# local
def xan_t18b_wbad(msg: str, need):
    return [None, msg, None, need]

# Resolve a trait method call to a pure monomorphic impl, failing closed with Section 3.3 text on impure instances.
# local
def xan_t18b_res_method(tr, mrec, atys, want, st):
    tps = al_at(tr, 1)
    ptys = xan_t18b_param_tys(al_at(mrec, 1), None)
    m1 = xan_t15_match_list(ptys, atys, tps, {}, al_at(st, 6))
    m2 = (
        xan_t15_match(al_at(mrec, 2), want, tps, tail(m1), al_at(st, 6))
        if (al_truthy(head(m1)) and (not (want is None)) and (not (al_at(mrec, 2) is None)))
        else m1
    )
    if (head(m1) is None):
        return xan_t18b_wbad(("Type error: arguments of trait method " + al_at(mrec, 0) + " do not match its declared types"), None)
    elif (head(m2) is None):
        return xan_t18b_wbad(("Type error: result of trait method " + al_at(mrec, 0) + " does not match the expected type"), None)
    elif (not al_truthy(xan_t18b_all_bound(tps, tail(m2)))):
        return xan_t18b_wbad(("Type error: cannot determine type parameter of trait " + al_at(tr, 0) + " at call to " + al_at(mrec, 0)), None)
    else:
        tup = xan_t18b_sol_tuple(tail(m2), tps)
        inst = xan_t18b_find_inst(al_at(tr, 0), tup, st)
        if (inst is None):
            return xan_t18b_wbad(("Type error: types (" + xan_t18b_tuple_text(tup) + ") do not implement trait " + al_at(tr, 0)), cons(al_at(tr, 0), tup))
        elif (not al_truthy(al_at(inst, 6))):
            return xan_t18b_wbad(xan_t18b_impure_err(al_at(inst, 7)), None)
        else:
            bm = xan_t15_zip_map(tps, tup, {})
            rt0 = xan_t15_tsubst(al_at(mrec, 2), bm)
            nr = xan_t18b_norm_proj(rt0, st)
            return xan_t18b_wok(xan_t18b_impl_name(al_at(tr, 0), tup, al_at(mrec, 0)), (tail(nr) if al_truthy(head(nr)) else None))

# Diagnose why concrete binding `bm` failed a constrained generic `gr`: check Rule 12 effect variance first.
# local
def xan_t18b_gen_miss_msg(gr, bm, st) -> str:
    emiss = xan_t18b_first_eff_miss(al_at(gr, 4), al_at(gr, 2), bm, st, al_at(gr, 0))
    if (not (emiss is None)):
        return emiss
    else:
        return ("Type error: types (" + xan_t18b_tuple_text(xan_t18b_sol_tuple(bm, al_at(gr, 3))) + ") do not satisfy the constraints of " + al_at(gr, 0))

# First `:where` constraint failing due to effect variance mismatch, formatted per Section 3.2 rule 12.
# local
def xan_t18b_first_eff_miss(cs, geps, bm, st, g: str):
    if (cs is None):
        return None
    else:
        c = head(cs)
        if (pairp(c) and symbolp(head(c)) and (string_downcase(str(head(c))) in al_at(st, 0))):
            tn = string_downcase(str(head(c)))
            tr = (al_at(st, 0)).get(tn)
            n = xan_proper_list_len(al_at(tr, 1))
            m = xan_proper_list_len(al_at(tr, 2))
            tup = xan_t18b_tsubst_list(xan_t15_taken(tail(c), n), bm)
            ea = xan_t18b_pad_effs(xan_t15_dropn(tail(c), n), m)
            inst = xan_t18b_find_inst(tn, tup, st)
            if (inst is None):
                return xan_t18b_first_eff_miss(tail(cs), geps, bm, st, g)
            else:
                mr = xan_t18b_match_eff_args(ea, al_at(inst, 2), al_at(tr, 2), al_at(tr, 3), {}, geps, tn, xan_t18b_tuple_text(tup))
                if (head(mr) is None):
                    v = tail(mr)
                    return ("Type error: impl " + al_at(v, 0) + " for " + al_at(v, 1) + " has effects " + al_at(v, 3) + " incompatible with " + al_at(v, 4) + " required by " + g + " (" + al_at(v, 5) + " effect parameter " + al_at(v, 2) + ")")
                else:
                    return xan_t18b_first_eff_miss(tail(cs), geps, bm, st, g)
        else:
            return xan_t18b_first_eff_miss(tail(cs), geps, bm, st, g)

# Find a solution matching tuple key `k` in `sols`.
# local
def xan_t18b_find_sol(sols, k: str, cvars):
    if (sols is None):
        return None
    elif al_equal(format_sexp(xan_t18b_sol_tuple(al_at(head(sols), 0), cvars)), k):
        return head(sols)
    else:
        return xan_t18b_find_sol(tail(sols), k, cvars)

# Resolve a call to an effect-trait constrained generic `gr`, failing closed on impure specializations or variance mismatch.
# local
def xan_t18b_res_gen(gr, atys, want, st):
    f = al_at(gr, 5)
    ptys = xan_t18b_param_tys(nth(2, f), None)
    rest0 = tail(tail(tail(f)))
    rt = (
        head(tail(rest0))
        if (pairp(rest0) and al_truthy(xan_arrow_sym_p(head(rest0))) and pairp(tail(rest0)))
        else None
    )
    m1 = xan_t15_match_list(ptys, atys, al_at(gr, 1), {}, al_at(st, 6))
    m2 = (
        xan_t15_match(rt, want, al_at(gr, 1), tail(m1), al_at(st, 6))
        if (al_truthy(head(m1)) and (not (want is None)) and (not (rt is None)))
        else m1
    )
    if (not (al_truthy(head(m1)) and al_truthy(head(m2)))):
        return xan_t18b_wbad(("Type error: arguments of " + al_at(gr, 0) + " do not match its declared types"), None)
    elif (not al_truthy(xan_t18b_all_bound(al_at(gr, 3), tail(m2)))):
        return xan_t18b_wbad(("Type error: cannot determine type parameter of " + al_at(gr, 0) + " at this call"), None)
    else:
        tup = xan_t18b_sol_tuple(tail(m2), al_at(gr, 3))
        sol = xan_t18b_find_sol(al_at(gr, 6), format_sexp(tup), al_at(gr, 3))
        if (sol is None):
            return xan_t18b_wbad(xan_t18b_gen_miss_msg(gr, tail(m2), st), None)
        elif (not al_truthy(al_at(sol, 2))):
            return xan_t18b_wbad((
                ("Impure trait instance: " + al_at(gr, 0) + " for " + xan_t18b_tuple_text(tup) + " is effectful; only pure instances are verified")
                if (al_at(sol, 3) is None)
                else xan_t18b_impure_err(al_at(sol, 3))
            ), None)
        else:
            nr = xan_t18b_norm_proj(xan_t15_tsubst(rt, tail(m2)), st)
            return xan_t18b_wok(xan_t18b_gen_inst_name(al_at(gr, 0), tup), (tail(nr) if al_truthy(head(nr)) else None))

# Rewrite an expression, resolving effect-trait method and generic calls while threading local types.
# local
def xan_t18b_tw(e, env, want, st):
    if numberp(e):
        return xan_t18b_wok(e, (sym("int") if al_truthy(xan_bigint_lit_p(e)) else sym("i64")))
    elif stringp(e):
        return xan_t18b_wok(e, sym("str"))
    elif al_eq(e, True):
        return xan_t18b_wok(e, sym("bool"))
    elif symbolp(e):
        return xan_t18b_wok(e, (
            env.get(e)
            if ((not (e is None)) and (e in env) and (not al_eq(env.get(e), sym("none"))))
            else None
        ))
    elif (not (pairp(e) and al_truthy(xan_proper_list_p(e)))):
        return xan_t18b_wok(e, None)
    elif al_eq(head(e), sym("quote")):
        return xan_t18b_wok(e, (sym("sym") if (pairp(tail(e)) and symbolp(head(tail(e)))) else None))
    elif (not symbolp(head(e))):
        r = xan_t18b_tw_args(e, env, st, None, None)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t18b_wok(al_at(r, 1), None)
    elif (head(e) in env):
        return xan_t18b_tw_plain(e, env, st)
    elif al_truthy(member(head(e), [sym("let"), sym("let*"), sym("par-let")])):
        return xan_t18b_tw_let(e, env, want, st)
    elif al_truthy(member(head(e), [sym("bind"), sym("mv-let"), sym("match"), sym("case")])):
        return xan_t18b_tw_scoped(e, env, st)
    elif al_eq(head(e), sym("lambda")):
        return xan_t18b_tw_lambda(e, env, st)
    elif al_truthy(member(head(e), [sym("if"), sym("progn"), sym("when"), sym("unless")])):
        return xan_t18b_tw_ctl(e, env, want, st)
    elif al_eq(head(e), sym("cond")):
        return xan_t18b_tw_cond(e, env, want, st)
    else:
        return xan_t18b_tw_call(e, env, want, st)

# Rewrite an argument list, returning `#(ok exprs types need)`.
# local
def xan_t18b_tw_args(xs, env, st, acc, tacc):
    if (not pairp(xs)):
        return [True, reverse(acc), reverse(tacc), None]
    else:
        r = xan_t18b_tw(head(xs), env, None, st)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t18b_tw_args(tail(xs), env, st, cons(al_at(r, 1), acc), cons(al_at(r, 2), tacc))

# Rewrite a non-trait call and infer builtin return types where known.
# local
def xan_t18b_tw_plain(e, env, st):
    r = xan_t18b_tw_args(tail(e), env, st, None, None)
    if (al_at(r, 0) is None):
        return r
    else:
        return xan_t18b_wok(cons(head(e), al_at(r, 1)), (None if (head(e) in env) else xan_t18b_plain_ret(head(e), al_at(r, 2), st)))

# Return type of a builtin or known plain def / struct constructor or field accessor (instantiating type vars).
# local
def xan_t18b_plain_ret(hd, atys, st):
    s = string_downcase(str(hd))
    if al_truthy(xan_t9c_bool_op_p(s)):
        return sym("bool")
    elif al_truthy(xan_t9c_int_op_p(s)):
        return sym("i64")
    elif al_truthy(xan_t9c_str_op_p(s)):
        return sym("str")
    elif (al_equal(s, "car") and pairp(atys)):
        return xan_t9c_car_ty(head(atys))
    elif (al_equal(s, "cdr") and pairp(atys)):
        return xan_t9c_cdr_ty(head(atys))
    elif (s in al_at(st, 7)):
        sig = (al_at(st, 7)).get(s)
        tvs = head(sig)
        ptys = head(tail(sig))
        rt = nth(2, sig)
        if (rt is None):
            return None
        elif (tvs is None):
            return rt
        else:
            m = xan_t15_match_list(ptys, atys, tvs, {}, {})
            if al_truthy(head(m)):
                return xan_t15_tsubst(rt, tail(m))
            else:
                return None
    else:
        return None

# Rewrite a call form: dispatch effect-trait methods, effect-trait generics, or plain calls.
# local
def xan_t18b_tw_call(e, env, want, st):
    h = string_downcase(str(head(e)))
    if (h in al_at(st, 1)):
        tr = (al_at(st, 0)).get((al_at(st, 1)).get(h))
        mrec = xan_t18b_find_mrec(al_at(tr, 5), h)
        r = xan_t18b_tw_args(tail(e), env, st, None, None)
        if (al_at(r, 0) is None):
            return r
        else:
            rr = xan_t18b_res_method(tr, mrec, al_at(r, 2), want, st)
            if (al_at(rr, 0) is None):
                return rr
            else:
                return xan_t18b_wok(cons(al_at(rr, 1), al_at(r, 1)), al_at(rr, 2))
    elif (h in al_at(st, 4)):
        gr = (al_at(st, 4)).get(h)
        r = xan_t18b_tw_args(tail(e), env, st, None, None)
        if (al_at(r, 0) is None):
            return r
        else:
            rr = xan_t18b_res_gen(gr, al_at(r, 2), want, st)
            if (al_at(rr, 0) is None):
                return rr
            else:
                return xan_t18b_wok(cons(al_at(rr, 1), al_at(r, 1)), al_at(rr, 2))
    else:
        return xan_t18b_tw_plain(e, env, st)

# Look up method record `h` in trait method list `ms`.
# local
def xan_t18b_find_mrec(ms, h: str):
    if (ms is None):
        return None
    elif al_equal(al_at(head(ms), 0), h):
        return head(ms)
    else:
        return xan_t18b_find_mrec(tail(ms), h)

# Rewrite `let`/`let*`/`par-let`, extending `env` with annotated or inferred binder types.
# local
def xan_t18b_tw_let(e, env, want, st):
    if (not (pairp(tail(e)) and al_truthy(xan_proper_list_p(head(tail(e)))))):
        return xan_t18b_tw_plain(e, env, st)
    else:
        br = xan_t18b_tw_binds(head(tail(e)), env, al_eq(head(e), sym("let*")), env, st, None)
        if (al_at(br, 0) is None):
            return br
        else:
            r = xan_t18b_tw_tails(tail(tail(e)), al_at(br, 2), want, st, None, None)
            if (al_at(r, 0) is None):
                return r
            else:
                return xan_t18b_wok(cons(head(e), cons(al_at(br, 1), al_at(r, 1))), al_at(r, 2))

# Rewrite let bindings sequentially or in parallel.
# local
def xan_t18b_tw_binds(bs, env, seq: bool, outer, st, acc):
    if (not pairp(bs)):
        return [True, reverse(acc), env, None]
    else:
        b = head(bs)
        if (not (pairp(b) and pairp(tail(b)) and (tail(tail(b)) is None))):
            return xan_t18b_tw_binds(tail(bs), env, seq, outer, st, cons(b, acc))
        else:
            typed = pairp(head(b))
            nm = (head(head(b)) if al_truthy(typed) else head(b))
            ty = (head(tail(head(b))) if al_truthy(typed) else None)
            r = xan_t18b_tw(head(tail(b)), (env if al_truthy(seq) else outer), ty, st)
            if (al_at(r, 0) is None):
                return r
            else:
                return xan_t18b_tw_binds(tail(bs), (
                    map_put(env, nm, (ty if al_truthy(typed) else (sym("none") if (al_at(r, 2) is None) else al_at(r, 2))))
                    if symbolp(nm)
                    else env
                ), seq, outer, st, cons([head(b), al_at(r, 1)], acc))

# Rewrite body forms, passing `want` to the tail expression.
# local
def xan_t18b_tw_tails(xs, env, want, st, acc, ty):
    if (not pairp(xs)):
        return [True, reverse(acc), ty, None]
    else:
        r = xan_t18b_tw(head(xs), env, (want if (tail(xs) is None) else None), st)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t18b_tw_tails(tail(xs), env, want, st, cons(al_at(r, 1), acc), al_at(r, 2))

# Rewrite `bind`/`mv-let`/`match`/`case`, shadowing pattern variables.
# local
def xan_t18b_tw_scoped(e, env, st):
    if (not (pairp(tail(e)) and pairp(tail(tail(e))))):
        return xan_t18b_tw_plain(e, env, st)
    else:
        bind_p = member(head(e), [sym("bind"), sym("mv-let")])
        pr = xan_t18b_tw((nth(2, e) if al_truthy(bind_p) else head(tail(e))), env, None, st)
        if (al_at(pr, 0) is None):
            return pr
        elif al_truthy(bind_p):
            r = xan_t18b_tw_tails(tail(tail(tail(e))), xan_t15_env_none(xan_t15_pat_syms(head(tail(e)), None), env), None, st, None, None)
            if (al_at(r, 0) is None):
                return r
            else:
                return xan_t18b_wok(cons(head(e), cons(head(tail(e)), cons(al_at(pr, 1), al_at(r, 1)))), None)
        else:
            r = xan_t18b_tw_arms(tail(tail(e)), env, al_eq(head(e), sym("match")), st, None)
            if (al_at(r, 0) is None):
                return r
            else:
                return xan_t18b_wok(cons(head(e), cons(al_at(pr, 1), al_at(r, 1))), None)

# Rewrite `match`/`case` arms.
# local
def xan_t18b_tw_arms(cls, env, pat: bool, st, acc):
    if (not pairp(cls)):
        return [True, reverse(acc), None, None]
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xan_proper_list_p(cl)))):
            return xan_t18b_wbad("Trait error: malformed match or case clause", None)
        else:
            r = xan_t18b_tw_tails(tail(cl), (xan_t15_env_none(xan_t15_pat_syms(head(cl), None), env) if al_truthy(pat) else env), None, st, None, None)
            if (al_at(r, 0) is None):
                return r
            else:
                return xan_t18b_tw_arms(tail(cls), env, pat, st, cons(cons(head(cl), al_at(r, 1)), acc))

# Rewrite `lambda` bodies under parameter types.
# local
def xan_t18b_tw_lambda(e, env, st):
    if (not (pairp(tail(e)) and al_truthy(xan_proper_list_p(head(tail(e)))))):
        return xan_t18b_tw_plain(e, env, st)
    else:
        has_ret = (
            (pairp(tail(tail(tail(e)))) if al_truthy(xan_arrow_sym_p(nth(2, e))) else None)
            if pairp(tail(tail(e)))
            else None
        )
        head_2 = (
            [sym("lambda"), head(tail(e)), nth(2, e), nth(3, e)]
            if al_truthy(has_ret)
            else [sym("lambda"), head(tail(e))]
        )
        body = (tail(tail(tail(tail(e)))) if al_truthy(has_ret) else tail(tail(e)))
        r = xan_t18b_tw_tails(body, xan_t15_param_env(head(tail(e)), env), (nth(3, e) if al_truthy(has_ret) else None), st, None, None)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t18b_wok(xan_append_fast(head_2, al_at(r, 1)), None)

# Rewrite `if`/`progn`/`when`/`unless`.
# local
def xan_t18b_tw_ctl(e, env, want, st):
    if al_eq(head(e), sym("progn")):
        r = xan_t18b_tw_tails(tail(e), env, want, st, None, None)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t18b_wok(cons(sym("progn"), al_at(r, 1)), al_at(r, 2))
    elif (not pairp(tail(e))):
        return xan_t18b_wok(e, None)
    else:
        c = xan_t18b_tw(head(tail(e)), env, None, st)
        if (al_at(c, 0) is None):
            return c
        else:
            r = xan_t18b_tw_branches(tail(tail(e)), env, want, st, None, None, al_eq(head(e), sym("if")))
            if (al_at(r, 0) is None):
                return r
            else:
                return xan_t18b_wok(cons(head(e), cons(al_at(c, 1), al_at(r, 1))), al_at(r, 2))

# Rewrite `if`/`when`/`unless` branches.
# local
def xan_t18b_tw_branches(xs, env, want, st, acc, tys, all: bool):
    if (not pairp(xs)):
        return [
            True,
            reverse(acc),
            (head(tys) if (al_truthy(all) and pairp(tys) and (not (head(tys) is None))) else None),
            None
        ]
    else:
        r = xan_t18b_tw(head(xs), env, (want if (al_truthy(all) or (tail(xs) is None)) else None), st)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t18b_tw_branches(tail(xs), env, want, st, cons(al_at(r, 1), acc), cons(al_at(r, 2), tys), all)

# Rewrite `cond` clauses.
# local
def xan_t18b_tw_cond(e, env, want, st):
    r = xan_t18b_tw_cls(tail(e), env, want, st, None)
    if (al_at(r, 0) is None):
        return r
    else:
        return xan_t18b_wok(cons(sym("cond"), al_at(r, 1)), None)

# Loop helper for `cond` clauses.
# local
def xan_t18b_tw_cls(cls, env, want, st, acc):
    if (not pairp(cls)):
        return [True, reverse(acc), None, None]
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xan_proper_list_p(cl)))):
            return xan_t18b_tw_cls(tail(cls), env, want, st, cons(cl, acc))
        else:
            r = xan_t18b_tw_tails(cl, env, want, st, None, None)
            if (al_at(r, 0) is None):
                return r
            else:
                return xan_t18b_tw_cls(tail(cls), env, want, st, cons(al_at(r, 1), acc))

# Expected tail type of a declared return: an inline refined scalar return `(T pred)` over a builtin scalar
# contributes its base `T`, since the predicate is a contract and never part of the type a trait method's
# declared result must match (a scalar name takes no type arguments, so no applied type is unwrapped here).
# local
def xan_t18b_want_ret(rt):
    if (pairp(rt) and
        al_truthy(xan_proper_list_p(rt)) and
        al_num_eq(xan_proper_list_len(rt), 2) and
        symbolp(head(rt)) and
        (not (head(rt) is None)) and
        pairp(head(tail(rt))) and
        al_truthy(xan_t18b_scalar_ty_p(string_downcase(str(head(rt)))))):
        return head(rt)
    else:
        return rt

# Builtin scalar type names, the only ones an inline refined return may wrap.
# local
def xan_t18b_scalar_ty_p(s: str) -> bool:
    return (
        al_equal(s, "i64") or
        (
            al_equal(s, "int") or
            (
                al_equal(s, "integer") or
                (
                    al_equal(s, "fixnum") or
                    (
                        al_equal(s, "num") or
                        (
                            al_equal(s, "number") or
                            (
                                al_equal(s, "f64") or
                                (
                                    al_equal(s, "float") or
                                    (
                                        al_equal(s, "bool") or
                                        (
                                            al_equal(s, "boolean") or
                                            (al_equal(s, "str") or (al_equal(s, "string") or (al_equal(s, "sym") or al_equal(s, "symbol"))))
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

# Rewrite one `def` form under its parameter types.
# local
def xan_t18b_tw_def(d, st):
    if (not (al_truthy(xan_proper_list_p(d)) and
        (xan_proper_list_len(d) >= 4) and
        al_truthy(xan_proper_list_p(nth(2, d))))):
        return xan_t18b_wok(d, None)
    else:
        rest0 = tail(tail(tail(d)))
        has_ret = (
            (pairp(tail(rest0)) if al_truthy(xan_arrow_sym_p(head(rest0))) else None)
            if pairp(rest0)
            else None
        )
        rt = (head(tail(rest0)) if al_truthy(has_ret) else None)
        rest1 = (tail(tail(rest0)) if al_truthy(has_ret) else rest0)
        has_cap = (
            (pairp(tail(rest1)) if al_truthy(xan_cap_form_p(head(rest1))) else None)
            if pairp(rest1)
            else None
        )
        body = (tail(rest1) if al_truthy(has_cap) else rest1)
        r = xan_t18b_tw_tails(body, xan_t15_param_env(nth(2, d), {}), xan_t18b_want_ret(rt), st, None, None)
        if (al_at(r, 0) is None):
            return r
        else:
            t1 = (cons(head(rest1), al_at(r, 1)) if al_truthy(has_cap) else al_at(r, 1))
            t2 = (cons(head(rest0), cons(rt, t1)) if al_truthy(has_ret) else t1)
            return xan_t18b_wok(cons(head(d), cons(head(tail(d)), cons(nth(2, d), t2))), None)

# Scrub `(dyn ...)` annotations to `any` and `(pack-dyn ...)` / effect-trait calls in an unreached effectful def.
# local
def xan_t18b_scrub_ty(ty, dts):
    if (ty is None):
        return None
    elif symbolp(ty):
        if (string_downcase(str(ty)) in dts):
            return sym("any")
        else:
            return ty
    elif (not pairp(ty)):
        return ty
    elif al_eq(head(ty), sym("quote")):
        return ty
    elif al_truthy(xan_t18b_is(head(ty), "dyn")):
        return sym("any")
    elif (symbolp(head(ty)) and (string_downcase(str(head(ty))) in dts)):
        return sym("any")
    else:
        return cons(xan_t18b_scrub_ty(head(ty), dts), xan_t18b_scrub_ty_list(tail(ty), dts))

# Scrub a list of type expressions.
# local
def xan_t18b_scrub_ty_list(xs, dts):
    if (not pairp(xs)):
        return xs
    else:
        return cons(xan_t18b_scrub_ty(head(xs), dts), xan_t18b_scrub_ty_list(tail(xs), dts))

# Scrub an expression inside an unreached effectful def while preserving all non-dyn/non-etrait subexpressions.
# local
def xan_t18b_scrub_expr(e, st, dts):
    if (not (pairp(e) and al_truthy(xan_proper_list_p(e)))):
        return e
    elif al_eq(head(e), sym("quote")):
        return e
    elif (al_truthy(xan_t18b_is(head(e), "pack-dyn")) and al_num_eq(xan_proper_list_len(e), 3)):
        return [sym("progn"), xan_t18b_scrub_expr(nth(2, e), st, dts), 0]
    elif (symbolp(head(e)) and
        ((string_downcase(str(head(e))) in al_at(st, 1)) or
            (string_downcase(str(head(e))) in al_at(st, 4)))):
        return cons(sym("progn"), xan_append_fast(xan_t18b_scrub_expr_list(tail(e), st, dts), [0]))
    else:
        return cons(head(e), xan_t18b_scrub_expr_list(tail(e), st, dts))

# Scrub a list of expressions in an unreached effectful def.
# local
def xan_t18b_scrub_expr_list(xs, st, dts):
    if (not pairp(xs)):
        return xs
    else:
        return cons(xan_t18b_scrub_expr(head(xs), st, dts), xan_t18b_scrub_expr_list(tail(xs), st, dts))

# Scrub an unreached effectful def so downstream parsing skips it cleanly without dropping other subexpressions.
# local
def xan_t18b_scrub_eff_def(d, st, dts):
    d1 = xan_t15_map_annots(d, (lambda ty: xan_t18b_scrub_ty(ty, dts)))
    rest0 = tail(tail(tail(d1)))
    has_ret = (
        (pairp(tail(rest0)) if al_truthy(xan_arrow_sym_p(head(rest0))) else None)
        if pairp(rest0)
        else None
    )
    rest1 = (tail(tail(rest0)) if al_truthy(has_ret) else rest0)
    has_cap = (
        (pairp(tail(rest1)) if al_truthy(xan_cap_form_p(head(rest1))) else None)
        if pairp(rest1)
        else None
    )
    body = (tail(rest1) if al_truthy(has_cap) else rest1)
    sb = xan_t18b_scrub_expr_list(body, st, dts)
    t1 = (cons(head(rest1), sb) if al_truthy(has_cap) else sb)
    t2 = (cons(head(rest0), cons(head(tail(rest0)), t1)) if al_truthy(has_ret) else t1)
    return cons(head(d1), cons(head(tail(d1)), cons(nth(2, d1), t2)))

# Emit monomorphic pure methods for every pure instance of every effect trait.
# local
def xan_t18b_emit_pure_insts(tns, st, acc):
    if (tns is None):
        return [True, acc, None, None]
    else:
        r = xan_t18b_emit_inst_list((al_at(st, 2)).get(head(tns)), st, acc)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t18b_emit_pure_insts(tail(tns), st, al_at(r, 1))

# Emit pure instances of one trait (skipping impure instances: reachable calls to them already fail closed).
# local
def xan_t18b_emit_inst_list(is_, st, acc):
    if (is_ is None):
        return [True, acc, None, None]
    elif (not al_truthy(al_at(head(is_), 6))):
        return xan_t18b_emit_inst_list(tail(is_), st, acc)
    else:
        inst = head(is_)
        tr = (al_at(st, 0)).get(al_at(inst, 0))
        r = xan_t18b_emit_inst_methods(al_at(tr, 5), tr, inst, st, acc)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t18b_emit_inst_list(tail(is_), st, al_at(r, 1))

# Emit every method of one pure instance, substituting types, associated types, and pure effects.
# local
def xan_t18b_emit_inst_methods(ms, tr, inst, st, acc):
    if (ms is None):
        return [True, acc, None, None]
    else:
        m = head(ms)
        own = al_map_get_or(al_at(inst, 3), al_at(m, 0), None)
        bm0 = (xan_t15_zip_map(al_at(tr, 1), al_at(inst, 1), {}) if (own is None) else {})
        bm = xan_t18b_bind_assocs(map_keys(al_at(tr, 4)), inst, bm0)
        em = xan_t15_zip_map(al_at(tr, 2), al_at(inst, 2), {})
        d0 = xan_t18b_subst_def((al_at(m, 5) if (own is None) else own), bm, em)
        d1 = xan_t15_map_annots(
            d0,
            (lambda ty: (lambda nr: (tail(nr) if al_truthy(head(nr)) else ty))(xan_t18b_norm_proj(ty, st)))
        )
        d2 = cons(head(d1), cons(xan_t18b_impl_name(al_at(tr, 0), al_at(inst, 1), al_at(m, 0)), tail(tail(d1))))
        r = xan_t18b_tw_def(d2, st)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t18b_emit_inst_methods(tail(ms), tr, inst, st, cons(al_at(r, 1), acc))

# Bind bare associated type names to an instance's bound types.
# local
def xan_t18b_bind_assocs(as_, inst, bm):
    if (as_ is None):
        return bm
    else:
        return xan_t18b_bind_assocs(tail(as_), inst, map_put(bm, head(as_), al_map_get_or(al_at(inst, 4), head(as_), None)))

# Emit pure specializations of every effect-trait constrained generic.
# local
def xan_t18b_emit_pure_gens(gns, st, acc):
    if (gns is None):
        return [True, acc, None, None]
    else:
        gr = (al_at(st, 4)).get(head(gns))
        r = xan_t18b_emit_gen_sols(gr, al_at(gr, 6), st, acc)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t18b_emit_pure_gens(tail(gns), st, al_at(r, 1))

# Emit pure specializations of one generic `gr`.
# local
def xan_t18b_emit_gen_sols(gr, sols, st, acc):
    if (sols is None):
        return [True, acc, None, None]
    elif (not al_truthy(al_at(head(sols), 2))):
        return xan_t18b_emit_gen_sols(gr, tail(sols), st, acc)
    else:
        s = head(sols)
        tup = xan_t18b_sol_tuple(al_at(s, 0), al_at(gr, 3))
        nm = xan_t18b_gen_inst_name(al_at(gr, 0), tup)
        d0 = xan_t18b_subst_def(al_at(gr, 5), al_at(s, 0), al_at(s, 1))
        d1 = xan_t15_map_annots(
            d0,
            (lambda ty: (lambda nr: (tail(nr) if al_truthy(head(nr)) else ty))(xan_t18b_norm_proj(ty, st)))
        )
        d2 = cons(head(d1), cons(nm, tail(tail(d1))))
        r = xan_t18b_tw_def(d2, st)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t18b_emit_gen_sols(gr, tail(sols), st, cons(al_at(r, 1), acc))

# Rewrite all top-level forms: drop consumed effect traits/impls/generics, rewrite reachable defs, scrub unreached eff defs.
# local
def xan_t18b_emit_forms(forms, st, reach, dts, acc):
    if (forms is None):
        return [True, reverse(acc), None, None]
    else:
        f = head(forms)
        if (not pairp(f)):
            return xan_t18b_emit_forms(tail(forms), st, reach, dts, cons(f, acc))
        elif (al_eq(head(f), sym("trait")) and
            pairp(tail(f)) and
            pairp(head(tail(f))) and
            symbolp(head(head(tail(f)))) and
            (string_downcase(str(head(head(tail(f))))) in al_at(st, 0))):
            return xan_t18b_emit_forms(tail(forms), st, reach, dts, acc)
        elif al_truthy(xan_t18b_impl_of_etrait_p(f, al_at(st, 0))):
            return xan_t18b_emit_forms(tail(forms), st, reach, dts, acc)
        elif (al_truthy(xan_def_head_p(head(f))) and
            pairp(tail(f)) and
            pairp(head(tail(f))) and
            symbolp(head(head(tail(f)))) and
            (string_downcase(str(head(head(tail(f))))) in al_at(st, 4))):
            return xan_t18b_emit_forms(tail(forms), st, reach, dts, acc)
        elif (al_truthy(xan_def_head_p(head(f))) and pairp(tail(f))):
            nm = (head(head(tail(f))) if pairp(head(tail(f))) else head(tail(f)))
            low = (string_downcase(str(nm)) if symbolp(nm) else "")
            if (not (low in reach)):
                return xan_t18b_emit_forms(tail(forms), st, reach, dts, cons(xan_t18b_scrub_eff_def(f, st, dts), acc))
            else:
                r = xan_t18b_tw_def(f, st)
                if (al_at(r, 0) is None):
                    return r
                else:
                    return xan_t18b_emit_forms(tail(forms), st, reach, dts, cons(al_at(r, 1), acc))
        elif (al_truthy(member(head(f), [sym("law"), sym("bidi-law"), sym("verify-theorem")])) and
            al_num_eq(xan_proper_list_len(f), 5)):
            rl = xan_t18b_tw(nth(3, f), xan_t15_param_env(nth(2, f), {}), None, st)
            if (al_at(rl, 0) is None):
                return rl
            else:
                rr = xan_t18b_tw(nth(4, f), xan_t15_param_env(nth(2, f), {}), None, st)
                if (al_at(rr, 0) is None):
                    return rr
                else:
                    return xan_t18b_emit_forms(tail(forms), st, reach, dts, cons([head(f), head(tail(f)), nth(2, f), al_at(rl, 1), al_at(rr, 1)], acc))
        elif (al_eq(head(f), sym("type")) and
            pairp(tail(f)) and
            (not (xan_t18b_dyn_in_type(nth(2, f), dts) is None))):
            return xan_t18b_emit_forms(tail(forms), st, reach, dts, acc)
        elif (al_truthy(member(head(f), [sym("struct"), sym("defstruct"), sym("data")])) and
            pairp(tail(f)) and
            (not (xan_t18b_dyn_in_type(tail(tail(f)), dts) is None))):
            return xan_t18b_emit_forms(tail(forms), st, reach, dts, acc)
        else:
            return xan_t18b_emit_forms(tail(forms), st, reach, dts, cons(f, acc))

# Zero-instance check (Wave-T15 rule -> ok:false): every effect-trait constrained generic must have >= 1 pure instance.
# local
def xan_t18b_chk_zero_gens(gns, gens):
    if (gns is None):
        return cons(True, None)
    else:
        gr = gens.get(head(gns))
        ps = xan_t18b_count_pure_sols(al_at(gr, 6), 0)
        if al_num_eq(ps, 0):
            return cons(
                None,
                ("Verification target " + al_at(gr, 0) + " has zero checked instances: no pure impl satisfies its constraints")
            )
        else:
            return xan_t18b_chk_zero_gens(tail(gns), gens)

# Count pure solutions in `sols`.
# local
def xan_t18b_count_pure_sols(sols, n: int) -> int:
    if (sols is None):
        return n
    else:
        return xan_t18b_count_pure_sols(tail(sols), (al_wrap((n + 1)) if al_truthy(al_at(head(sols), 2)) else n))

# Zero-instance check: every effect-trait default method must be inherited by >= 1 pure instance.
# local
def xan_t18b_chk_zero_defaults(tns, st):
    if (tns is None):
        return cons(True, None)
    else:
        tr = (al_at(st, 0)).get(head(tns))
        is_ = xan_t18b_pure_insts(al_map_get_or(al_at(st, 2), head(tns), None), None)
        bad = xan_t18b_unused_default(al_at(tr, 5), is_)
        if (not (bad is None)):
            return cons(
                None,
                ("Verification target default method " + bad + " of trait " + head(tns) + " has zero checked instances (no pure instance inherits it)")
            )
        else:
            return xan_t18b_chk_zero_defaults(tail(tns), st)

# Filter pure instances of a trait.
# local
def xan_t18b_pure_insts(is_, acc):
    if (is_ is None):
        return reverse(acc)
    elif al_truthy(al_at(head(is_), 6)):
        return xan_t18b_pure_insts(tail(is_), cons(head(is_), acc))
    else:
        return xan_t18b_pure_insts(tail(is_), acc)

# First default method not inherited by any pure instance.
# local
def xan_t18b_unused_default(ms, is_):
    if (ms is None):
        return None
    elif ((not (al_at(head(ms), 5) is None)) and
        (not al_truthy(xan_t18b_inherits_p(al_at(head(ms), 0), is_)))):
        return al_at(head(ms), 0)
    else:
        return xan_t18b_unused_default(tail(ms), is_)

# True when some instance in `is` does not override method `m`.
# local
def xan_t18b_inherits_p(m: str, is_) -> bool:
    if (is_ is None):
        return None
    elif (not (m in al_at(head(is_), 3))):
        return True
    else:
        return xan_t18b_inherits_p(m, tail(is_))

# Check supertrait obligations on every concrete instance (including effect variance compatibility).
# local
def xan_t18b_chk_all_supers(tns, st):
    if (tns is None):
        return cons(True, None)
    else:
        return xan_let_ok(
            (_r(xan_t18b_chk_inst_list_supers(al_map_get_or(al_at(st, 2), head(tns), None), st)))(),
            xan_t18b_chk_all_supers(tail(tns), st)
        )

# Check supertrait obligations for one trait's instance list.
# local
def xan_t18b_chk_inst_list_supers(is_, st):
    if (is_ is None):
        return cons(True, None)
    else:
        inst = head(is_)
        tr = (al_at(st, 0)).get(al_at(inst, 0))
        return xan_let_ok(
            (_s(xan_t18b_chk_inst_supers(al_at(tr, 6), tr, inst, st)))(),
            xan_t18b_chk_inst_list_supers(tail(is_), st)
        )

# Check every supertrait of instance `inst`.
# local
def xan_t18b_chk_inst_supers(ss, tr, inst, st):
    if (ss is None):
        return cons(True, None)
    else:
        sup = string_downcase(str(head(head(ss))))
        bm = xan_t15_zip_map(al_at(tr, 1), al_at(inst, 1), {})
        em = xan_t15_zip_map(al_at(tr, 2), al_at(inst, 2), {})
        if (sup in al_at(st, 0)):
            str0 = (al_at(st, 0)).get(sup)
            n = xan_proper_list_len(al_at(str0, 1))
            m = xan_proper_list_len(al_at(str0, 2))
            tup = xan_t18b_tsubst_list(xan_t15_taken(tail(head(ss)), n), bm)
            ea = xan_t18b_pad_effs(xan_t15_dropn(tail(head(ss)), n), m)
            sinst = xan_t18b_find_inst(sup, tup, st)
            if (sinst is None):
                return cons(
                    None,
                    ("Type error: types (" + xan_t18b_tuple_text(tup) + ") do not implement trait " + sup + " required by the impl of " + al_at(tr, 0) + " for (" + xan_t18b_tuple_text(al_at(inst, 1)) + ")")
                )
            else:
                req = xan_t18b_norm_eff_list(ea, em, None, None)
                ok = (
                    xan_t18b_super_effs_ok(al_at(sinst, 2), tail(req), al_at(str0, 2), al_at(str0, 3))
                    if al_truthy(head(req))
                    else None
                )
                if al_truthy(ok):
                    return xan_t18b_chk_inst_supers(tail(ss), tr, inst, st)
                else:
                    return cons(
                        None,
                        ("Type error: supertrait " + sup + " for (" + xan_t18b_tuple_text(tup) + ") has incompatible effects for impl of " + al_at(tr, 0))
                    )
        else:
            tup = xan_t18b_tsubst_list(tail(head(ss)), bm)
            if al_truthy(xan_t18b_other_impl_p(sup, tup, st)):
                return xan_t18b_chk_inst_supers(tail(ss), tr, inst, st)
            else:
                return cons(
                    None,
                    ("Type error: types (" + xan_t18b_tuple_text(tup) + ") do not implement trait " + sup + " required by the impl of " + al_at(tr, 0) + " for (" + xan_t18b_tuple_text(al_at(inst, 1)) + ")")
                )

# True when every supertrait effect argument satisfies its variance against `req`.
# local
def xan_t18b_super_effs_ok(actuals, reqs, eps, varmap) -> bool:
    if ((actuals is None) or (reqs is None) or (eps is None)):
        return True
    elif al_truthy(xan_t18b_eff_compat_p(varmap.get(head(eps)), head(actuals), head(reqs))):
        return xan_t18b_super_effs_ok(tail(actuals), tail(reqs), tail(eps), varmap)
    else:
        return None

# Zero-instance check: every effect-trait parameterized impl must yield >= 1 pure checked instance.
# local
def xan_t18b_chk_zero_pimpls(tns, st):
    if (tns is None):
        return cons(True, None)
    else:
        tn = head(tns)
        pis = (al_at(st, 3)).get(tn)
        pure_is = xan_t18b_pure_insts(al_map_get_or(al_at(st, 2), tn, None), None)
        bad = xan_t18b_unused_pimpl(pis, pure_is)
        if (not (bad is None)):
            return cons(
                None,
                ("Verification target impl of " + tn + " for (" + xan_t18b_tuple_text(al_at(bad, 4)) + ") has zero checked instances")
            )
        else:
            return xan_t18b_chk_zero_pimpls(tail(tns), st)

# First parameterized impl with no pure generated instance matching its patterns.
# local
def xan_t18b_unused_pimpl(pis, is_):
    if (pis is None):
        return None
    elif al_truthy(xan_t18b_pimpl_has_inst_p(head(pis), is_)):
        return xan_t18b_unused_pimpl(tail(pis), is_)
    else:
        return head(pis)

# True when some parameterized-origin pure instance in `is` matches `pi`'s patterns.
# local
def xan_t18b_pimpl_has_inst_p(pi, is_) -> bool:
    if (is_ is None):
        return None
    elif (al_eq(al_at(head(is_), 5), sym("param")) and
        al_truthy(head(xan_t15_match_list(al_at(pi, 4), al_at(head(is_), 1), xan_t18b_map_car(al_at(pi, 1)), {}, {})))):
        return True
    else:
        return xan_t18b_pimpl_has_inst_p(pi, tail(is_))

# Emission round with bounded on-demand parameterized impl instantiation.
# local
def xan_t18b_rounds(forms, st, reach, dts, n: int):
    return xan_let_ok(
        (_o(xan_t18b_chk_overlap(map_keys(al_at(st, 0)), st)))(
            _s(xan_t18b_chk_all_supers(map_keys(al_at(st, 0)), st)),
            gens(xan_t18b_collect_gens(forms, st, {}))
        ),
        (
            lambda sigs:
                (
                    lambda st2:
                        (
                            lambda r:
                                (
                                    lambda gi:
                                        (
                                            lambda gg:
                                                (xan_let_ok(
                                                    (_zg(xan_t18b_chk_zero_gens(map_keys(gens), gens)))(
                                                        _zp(xan_t18b_chk_zero_pimpls(map_keys(al_at(st2, 3)), st2)),
                                                        _zd(xan_t18b_chk_zero_defaults(map_keys(al_at(st2, 0)), st2))
                                                    ),
                                                    cons(True, xan_append_fast(al_at(r, 1), reverse(al_at(gg, 1))))
                                                ) if (al_truthy(al_at(r, 0)) and al_truthy(al_at(gi, 0)) and al_truthy(al_at(gg, 0))) else (xan_t18b_rounds(forms, xan_t18b_add_inst(xan_t18b_serve_need(al_at(gg, 3), st), st), reach, dts, al_wrap((n + 1))) if ((not (al_at(gg, 3) is None)) and
                                                    (n < 8) and
                                                    (not (xan_t18b_serve_need(al_at(gg, 3), st) is None))) else cons(None, al_at(gg, 1))))
                                        )((
                                                xan_t18b_emit_pure_gens(map_keys(gens), st2, al_at(gi, 1))
                                                if (al_truthy(al_at(r, 0)) and al_truthy(al_at(gi, 0)))
                                                else gi
                                            ))
                                )((xan_t18b_emit_pure_insts(map_keys(al_at(st2, 2)), st2, None) if al_truthy(al_at(r, 0)) else r))
                        )(xan_t18b_emit_forms(forms, st2, reach, dts, None))
                )([al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), gens, al_at(st, 5), al_at(st, 6), sigs])
        )(xan_t18b_collect_psigs(forms, gens, {}))
    )

# Entry point for Wave-T18B proof-tool parity in alien-verify (runs right before xan-t15-desugar).
def xan_t18b_desugar(forms):
    if (not al_truthy(xan_t18b_present_p(forms))):
        return cons(True, forms)
    else:
        rs = xan_t18b_find_sym([forms], "__xt18_")
        re = xan_t15_rec_impl_err(forms)
        if (not (rs is None)):
            return cons(None, ("Trait error: symbol " + str(rs) + " uses the reserved __xt18_ namespace"))
        elif (not (re is None)):
            return cons(None, re)
        else:
            dts = xan_t18b_collect_dyn_types(forms, {}, 16)
            reach = xan_t18b_compute_reach(forms)
            return xan_let_ok(
                (_dn(xan_t18b_chk_reach_dyn(forms, reach, dts)))(
                    _al(xan_t15_alias_targets(forms, xan_t15_alias_names(forms, {}), xan_t15_trait_names(forms, {}))),
                    st1(xan_t18b_collect_traits(forms, [{}, {}, {}, {}, {}, {}, {}, {}])),
                    _sh(xan_t18b_chk_all_shorthand(forms, al_at(st1, 0))),
                    st2(xan_t18b_collect_impls(forms, st1))
                ),
                (
                    (
                        lambda r:
                            (cons(True, al_at(r, 1)) if al_truthy(al_at(r, 0)) else cons(None, al_at(r, 1)))
                    )(xan_t18b_emit_forms(forms, st2, reach, dts, None))
                    if al_num_eq(al_len(al_at(st2, 0)), 0)
                    else (
                        lambda st3:
                            xan_t18b_rounds(forms, st3, reach, dts, 0)
                    )(xan_t18b_inst_fix(xan_t18b_demand(forms, st2, None), st2, 16))
                )
            )

