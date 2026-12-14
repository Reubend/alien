# [Alien pure view (python) | 102 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Byte-wise `<` on two strings, used to canonicalize symbol-union member lists so
# two spellings of one closed union produce the identical internal kind.
# local
def xal_t12_str_lt_loop(a: str, b: str, i: int, na: int, nb: int) -> bool:
    if (i >= na):
        return al_bool((nb > na))
    elif (i >= nb):
        return None
    else:
        ca = al_at(a, i)
        cb = al_at(b, i)
        if (ca < cb):
            return True
        elif (ca > cb):
            return None
        else:
            return xal_t12_str_lt_loop(a, b, al_wrap((i + 1)), na, nb)

# Total order on member names; `xal-t12-sort-strs` relies on it for a canonical kind.
# local
def xal_t12_str_lt_p(a: str, b: str) -> bool:
    return xal_t12_str_lt_loop(a, b, 0, al_len(a), al_len(b))

# Inserts one name into an already sorted list, keeping the ascending order.
# local
def xal_t12_insert_str(x: str, xs: list[str], acc: list[str]) -> list[str]:
    if (xs is None):
        return xal_rev_append(acc, [x])
    elif al_truthy(xal_t12_str_lt_p(x, head(xs))):
        return xal_rev_append(acc, cons(x, xs))
    else:
        return xal_t12_insert_str(x, tail(xs), cons(head(xs), acc))

# Insertion-sorts member names; unions are tiny, so the quadratic cost is irrelevant.
# local
def xal_t12_sort_strs(xs: list[str], acc: list[str]) -> list[str]:
    if (xs is None):
        return acc
    else:
        return xal_t12_sort_strs(tail(xs), xal_t12_insert_str(head(xs), acc, None))

# Reports the first name repeated in a sorted list, so a duplicate union arm is rejected
# instead of being silently de-duplicated.
# local
def xal_t12_sorted_dup(xs: list[str]) -> str | None:
    if (xs is None):
        return None
    elif (tail(xs) is None):
        return None
    elif al_equal(head(xs), head(tail(xs))):
        return head(xs)
    else:
        return xal_t12_sorted_dup(tail(xs))

# A singleton symbol literal names a REAL symbol: `'nil`, `'t` and an empty name are not types.
# local
def xal_t12_sym_ok_p(s: Any) -> bool:
    return (
        symbolp(s) and
        (
            al_bool((not (s is None))) and
            (al_bool((not al_eq(s, True))) and al_bool((al_len(str(s)) > 0)))
        )
    )

# Recognizes the reader form of `'x`, whatever the quoted datum turns out to be.
# local
def xal_t12_quote_form_p(ty: Any) -> bool:
    return (
        (
            (al_bool(al_num_eq(xal_proper_list_len(ty), 2)) and al_eq(head(ty), sym("quote")))
            if al_truthy(xal_proper_list_p(ty))
            else None
        )
        if pairp(ty)
        else None
    )

# Interned name of a valid singleton symbol literal type, or nil when the quoted datum is
# not a real symbol (`'nil`, `'t`, `'(a b)`, `'"s"`, `'3` all yield nil).
def xal_t12_symlit_name(ty: Any) -> str | None:
    if (al_truthy(xal_t12_quote_form_p(ty)) and al_truthy(xal_t12_sym_ok_p(head(tail(ty))))):
        return str(head(tail(ty)))
    else:
        return None

# Collects member names of a union whose arms are ALL singleton symbol literals;
# nil as soon as one arm is an ordinary type, which marks the union as mixed, not closed.
# local
def xal_t12_union_names(xs: Any, acc: list[str]) -> list[str] | None:
    if (xs is None):
        return reverse(acc)
    elif (not pairp(xs)):
        return None
    else:
        nm = xal_t12_symlit_name(head(xs))
        if (nm is None):
            return None
        else:
            return xal_t12_union_names(tail(xs), cons(nm, acc))

# Is this type expression an `(or ...)` head, under any accepted spelling?
# local
def xal_t12_or_head_p(ty: Any) -> bool:
    return (
        (
            (
                symbolp(head(ty)) and
                (
                    al_bool((not (head(ty) is None))) and
                    (al_bool((not al_eq(head(ty), True))) and al_equal(string_downcase(str(head(ty))), "or"))
                )
            )
            if al_truthy(xal_proper_list_p(ty))
            else None
        )
        if pairp(ty)
        else None
    )

# Raw (unsorted, possibly duplicated) member names of a closed singleton symbol union,
# covering both the one-member spelling `'ok` and `(or 'get 'post)`.
# local
def xal_t12_raw_symset(ty: Any) -> list[str] | None:
    one = xal_t12_symlit_name(ty)
    if (not (one is None)):
        return [one]
    elif al_truthy(xal_t12_or_head_p(ty)):
        return xal_t12_union_names(tail(ty), None)
    else:
        return None

# Drops repeated names from an already sorted list, so the canonical kind really is duplicate
# free (the duplicate-preserving sort is what `xal-t12-symtype-error` needs to REPORT them).
# local
def xal_t12_dedup_sorted(xs: list[str], acc: list[str]) -> list[str]:
    if (xs is None):
        return reverse(acc)
    elif (pairp(acc) and al_equal(head(xs), head(acc))):
        return xal_t12_dedup_sorted(tail(xs), acc)
    else:
        return xal_t12_dedup_sorted(tail(xs), cons(head(xs), acc))

# Cross-tool parity caps from the shared SPEC: at most 512 arms in a closed symbol union and at
# most 64 predicates in a refinement, so no tool can be driven past another's limit.
def xal_t12_max_union_arms() -> int:
    return 512

# Predicate-count cap of one refinement, shared with `alien-verify` and `alien-opt`.
def xal_t12_max_preds() -> int:
    return 64

# Canonical internal kind `(symset "a" "b" ...)` of a closed singleton symbol union, with
# members sorted and de-duplicated; nil for every other type expression (a mixed union
# included, since only a closed union drives `case` exhaustiveness).
def xal_t12_symset_kind(ty: Any) -> Any:
    raw = xal_t12_raw_symset(ty)
    if (raw is None):
        return None
    else:
        return cons(sym("symset"), xal_t12_dedup_sorted(xal_t12_sort_strs(raw, None), None))

# Does this internal kind descriptor carry a closed singleton symbol union?
def xal_t12_symset_kind_p(k: Any) -> bool:
    return (
        (
            (al_eq(head(k), sym("symset")) and pairp(tail(k)))
            if al_truthy(xal_proper_list_p(k))
            else None
        )
        if pairp(k)
        else None
    )

# Member name list of a `(symset ...)` kind.
def xal_t12_symset_members(k: Any) -> list[str]:
    if al_truthy(xal_t12_symset_kind_p(k)):
        return tail(k)
    else:
        return None

# Is `x` one of the member names? Membership drives both `case` reachability and subkinding.
def xal_t12_member_p(x: str, xs: list[str]) -> bool:
    if (xs is None):
        return None
    elif al_equal(x, head(xs)):
        return True
    else:
        return xal_t12_member_p(x, tail(xs))

# Keeps a typed call site that passes a symbol literal (or a branch over several) to a
# closed-symbol-union position on the typed lane instead of dropping the caller to the AVal
# model. Every receiving position of a closed union carries its membership as a kernel-checked
# obligation (a parameter as `_h_reqN`, a return or a constructor field as a `_spec` conjunct),
# so a member argument is discharged and a non-member such as `'delete` is REFUTED by the Lean
# kernel rather than silently skipped. Membership is deliberately not pre-filtered here: the
# kernel, not this classifier, is what decides it.
def xal_t12_symset_flow_ok_p(actual: Any, expected: Any) -> bool:
    return (xal_t12_symset_kind_p(expected) if al_truthy(xal_t12_symset_kind_p(actual)) else None)

# Least upper bound of two closed-symbol-union kinds at a control-flow merge, so
# `(if c 'get 'post)` is kinded `(symset "get" "post")` rather than failing to join two
# one-member kinds; members stay sorted and de-duplicated to keep kinds comparable with `equal`.
def xal_t12_symset_join(a: Any, b: Any) -> Any:
    if (not (al_truthy(xal_t12_symset_kind_p(a)) and al_truthy(xal_t12_symset_kind_p(b)))):
        return None
    else:
        return cons(
            sym("symset"),
            xal_t12_dedup_sorted(xal_t12_sort_strs(xal_append_fast(xal_t12_symset_members(a), xal_t12_symset_members(b)), None), None)
        )

# Rejects the malformed singleton-symbol spellings with a precise message; nil when the type
# expression is either a well-formed closed union or simply not a symbol-literal type at all.
def xal_t12_symtype_error(ty: Any) -> str | None:
    if (al_truthy(xal_t12_quote_form_p(ty)) and (xal_t12_symlit_name(ty) is None)):
        return ("Type error: singleton symbol literal type must quote a real symbol, not " + format_sexp(head(tail(ty))))
    elif (al_truthy(xal_t12_or_head_p(ty)) and
        (xal_proper_list_len(tail(ty)) > xal_t12_max_union_arms())):
        return ("Type error: singleton symbol union exceeds the " + str(xal_t12_max_union_arms()) + " arm cap")
    elif (not al_truthy(xal_t12_or_head_p(ty))):
        return None
    elif (al_truthy(xal_t12_union_has_nested_or_p(tail(ty))) and
        al_truthy(xal_t12_mentions_symlit_p(ty))):
        return ("Type error: nested union " + format_sexp(ty) + " may not carry singleton symbol literals; write one flat (or ...)")
    elif (not (xal_t12_union_dup_error(ty) is None)):
        return xal_t12_union_dup_error(ty)
    else:
        raw = xal_t12_raw_symset(ty)
        if (raw is None):
            return None
        elif al_num_eq(xal_proper_list_len(raw), 1):
            return ("Type error: one-arm singleton symbol union " + format_sexp(ty) + " is not a union; write " + format_sexp(head(tail(ty))))
        else:
            dup = xal_t12_sorted_dup(xal_t12_sort_strs(raw, None))
            if (dup is None):
                return None
            else:
                return ("Type error: duplicate member '" + dup + " in singleton symbol union " + format_sexp(ty))

# Message naming a symbol-literal arm repeated in a union, whether or not the union is closed.
# local
def xal_t12_union_dup_error(ty: Any) -> str | None:
    dup = xal_t12_sorted_dup(xal_t12_sort_strs(xal_t12_union_symlits(tail(ty), None), None))
    if (dup is None):
        return None
    else:
        return ("Type error: duplicate member '" + dup + " in singleton symbol union " + format_sexp(ty))

# Member names of the singleton symbol arms of a union, ordinary type arms skipped.  A duplicate
# among them is rejected whether or not the union is closed.
# local
def xal_t12_union_symlits(xs: Any, acc: list[str]) -> list[str]:
    if (not pairp(xs)):
        return reverse(acc)
    else:
        nm = xal_t12_symlit_name(head(xs))
        return xal_t12_union_symlits(tail(xs), (acc if (nm is None) else cons(nm, acc)))

# Is one of this union's arms itself an `(or ...)`?  A nested union carrying symbol literals is
# rejected rather than flattened, so both tools read one flat member list.
# local
def xal_t12_union_has_nested_or_p(xs: Any) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xal_t12_or_head_p(head(xs))):
        return True
    else:
        return xal_t12_union_has_nested_or_p(tail(xs))

# Does a type expression mention a singleton symbol literal anywhere?
# local
def xal_t12_mentions_symlit_p(ty: Any) -> bool:
    if (not (xal_t12_symlit_name(ty) is None)):
        return True
    elif (not pairp(ty)):
        return None
    elif (not al_truthy(xal_proper_list_p(ty))):
        return None
    else:
        return xal_t12_mentions_symlit_list(tail(ty))

# Scans a type-argument list for a singleton symbol literal.
# local
def xal_t12_mentions_symlit_list(xs: Any) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xal_t12_mentions_symlit_p(head(xs))):
        return True
    else:
        return xal_t12_mentions_symlit_list(tail(xs))

# Does any nested position of a type expression hold a quoted symbol? A singleton symbol type
# is only valid in parameter, return, field and alias-target position, so a nested one is rejected.
def xal_t12_nested_symlit_p(ty: Any, top_p: bool) -> bool:
    if al_truthy(xal_t12_quote_form_p(ty)):
        return al_bool((not al_truthy(top_p)))
    elif (not pairp(ty)):
        return None
    elif (not al_truthy(xal_proper_list_p(ty))):
        return None
    elif (al_truthy(top_p) and al_truthy(xal_t12_or_head_p(ty))):
        return xal_t12_nested_symlit_top_list(tail(ty))
    else:
        return xal_t12_nested_symlit_list(tail(ty))

# Applies the nested-position test to union arms, which inherit the union's own position.
def xal_t12_nested_symlit_top_list(xs: Any) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xal_t12_nested_symlit_p(head(xs), True)):
        return True
    else:
        return xal_t12_nested_symlit_top_list(tail(xs))

# Scans a type-argument list for a quoted symbol in a position nothing can discharge.
def xal_t12_nested_symlit_list(xs: Any) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xal_t12_nested_symlit_p(head(xs), None)):
        return True
    else:
        return xal_t12_nested_symlit_list(tail(xs))

# A binder must be a real symbol that is not a builtin type name.  It deliberately does NOT have
# to differ from a declared type name: Alien folds symbol case, so `(type P (i64 p ...))` reads as
# `(type p (i64 p ...))`, and there the binder SHADOWS the alias inside the predicate.  The base is
# constrained separately by `xal-t12-atomic-base-p`, so nothing is confused by allowing this.
# local
def xal_t12_binder_ok_p(b: Any, tmap: Any) -> bool:
    return (
        symbolp(b) and
        (
            al_bool((not (b is None))) and
            (
                al_bool((not al_eq(b, True))) and
                (
                    al_bool((not al_eq(b, sym("_")))) and
                    (
                        al_bool((al_len(str(b)) > 0)) and
                        (al_bool((not al_truthy(xal_known_type_sym_p(b)))) and (True or al_bool((tmap is None))))
                    )
                )
            )
        )
    )

# Binder hygiene: a refinement binder may not shadow a declared type, struct, ADT or variant name,
# nor a builtin operation.  The alias's OWN name is the one exemption, because Alien folds symbol
# case and module flattening qualifies a binder and its alias to the same symbol, so
# `(type P (i64 p (>= p 1)))` is a legitimate shadow of the alias inside its own predicate.
def xal_t12_binder_hygiene_error(b: Any, blocked: dict[Any, bool], self: Any) -> str | None:
    if ((not (self is None)) and al_eq(b, self)):
        return None
    elif (b in blocked):
        return ("Type error: refinement binder " + str(b) + " shadows a declared type, struct, ADT or variant name")
    elif (al_truthy(xal_pure_builtin_p(b)) or al_truthy(xal_impure_op_p(b))):
        return ("Type error: refinement binder " + str(b) + " shadows the builtin operation " + str(b))
    else:
        return None

# Reports a refinement that declares more predicates than the shared cross-tool cap allows.
def xal_t12_pred_cap_error(ty: Any) -> str | None:
    if (xal_proper_list_len(tail(tail(ty))) <= xal_t12_max_preds()):
        return None
    else:
        return ("Type error: refinement " + format_sexp(head(ty)) + " exceeds the " + str(xal_t12_max_preds()) + " predicate cap")

# A refinement base must name an ATOMIC type: a builtin scalar, or a declared 0-arity user type or
# refinement alias.  Container and length-indexed heads are excluded, so `(i64-vec N)` and
# `(map a (> a 1))` keep their ordinary readings instead of being parsed as refinements.
# local
def xal_t12_atomic_base_p(b: Any, tmap: Any) -> bool:
    if (not (symbolp(b) and (not (b is None)) and (not al_eq(b, True)))):
        return None
    else:
        s = string_downcase(str(b))
        return (
            True
            if al_equal(s, "i64")
            else (
                True
                if al_equal(s, "int")
                else (
                    True
                    if al_equal(s, "integer")
                    else (
                        True
                        if al_equal(s, "fixnum")
                        else (
                            True
                            if al_equal(s, "f64")
                            else (
                                True
                                if al_equal(s, "float")
                                else (
                                    True
                                    if al_equal(s, "bool")
                                    else (
                                        True
                                        if al_equal(s, "boolean")
                                        else (
                                            True
                                            if al_equal(s, "str")
                                            else (
                                                True
                                                if al_equal(s, "string")
                                                else (
                                                    True
                                                    if al_equal(s, "sym")
                                                    else (
                                                        True
                                                        if al_equal(s, "symbol")
                                                        else (
                                                            True
                                                            if al_equal(s, "num")
                                                            else (
                                                                True
                                                                if al_equal(s, "number")
                                                                else (
                                                                    (
                                                                        (xal_tmap_entry_is_zero_p(tmap.get(b)) if (b in tmap) else None)
                                                                        if (not (tmap is None))
                                                                        else None
                                                                    )
                                                                    if (not al_truthy(xal_known_type_sym_p(b)))
                                                                    else None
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

# Recognizes the GRAMMAR-LOCKed refinement shape: a proper list of length >= 3 whose head is a
# symbol naming a base type, whose second element is a fresh binder and whose remaining
# elements are all pairs (pure boolean contract expressions over the binder).
def xal_t12_refine_form_p(ty: Any, tmap: Any) -> bool:
    return (
        (
            (
                (
                    (
                        xal_t12_all_pairs_p(tail(tail(ty)))
                        if al_truthy(xal_t12_binder_ok_p(head(tail(ty)), tmap))
                        else None
                    )
                    if al_truthy(xal_t12_atomic_base_p(head(ty), tmap))
                    else None
                )
                if (xal_proper_list_len(ty) >= 3)
                else None
            )
            if al_truthy(xal_proper_list_p(ty))
            else None
        )
        if pairp(ty)
        else None
    )

# Every predicate of a refinement must be a compound form; a bare symbol or literal is not one.
def xal_t12_all_pairs_p(xs: Any) -> bool:
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    elif (not pairp(head(xs))):
        return None
    else:
        return xal_t12_all_pairs_p(tail(xs))

# Flags the length-2 spelling `(i64 p)`, which carries no predicate and is therefore rejected
# rather than silently treated as an ordinary alias with a stray binder.
def xal_t12_refine_zero_pred_p(ty: Any, tmap: Any) -> bool:
    return (
        (
            (
                (
                    xal_t12_binder_ok_p(head(tail(ty)), tmap)
                    if al_truthy(xal_t12_atomic_base_p(head(ty), tmap))
                    else None
                )
                if al_num_eq(xal_proper_list_len(ty), 2)
                else None
            )
            if al_truthy(xal_proper_list_p(ty))
            else None
        )
        if pairp(ty)
        else None
    )

# Collects every symbol occurring anywhere in a form, used to build the parameter and
# lexically-bound name sets the pass compares against.
def xal_t12_syms_loop(work: list[Any], acc: dict[Any, bool]) -> dict[Any, bool]:
    if (work is None):
        return acc
    else:
        e = head(work)
        rem = tail(work)
        if (symbolp(e) and (not (e is None)) and (not al_eq(e, True))):
            return xal_t12_syms_loop(rem, map_put(acc, e, True))
        elif pairp(e):
            return xal_t12_syms_loop(cons(head(e), cons(tail(e), rem)), acc)
        else:
            return xal_t12_syms_loop(rem, acc)

# Is every value position of a refinement predicate the binder, a literal or a name a predicate `let` binds
# (Wave-T21 Section 5.5; such names are renamed fresh before substitution)? Any other name is REJECTED:
# substituting the subject for the binder would capture it and yield a vacuous hypothesis such as `x < x`.
def xal_t12_pred_closed_p(e: Any, binder: Any) -> bool:
    return xal_t21_pred_closed_p(e, binder)

# Applies the closed-predicate test across an argument or predicate list.
def xal_t12_pred_closed_list(xs: Any, binder: Any) -> bool:
    if (not pairp(xs)):
        return True
    elif al_truthy(xal_t12_pred_closed_p(head(xs), binder)):
        return xal_t12_pred_closed_list(tail(xs), binder)
    else:
        return None

# Reports the refinement whose predicates are not closed over their own binder, naming the
# offending type so the author can see which predicate leaks a free name.
def xal_t12_refine_open_error(ty: Any) -> str | None:
    if al_truthy(xal_t12_pred_closed_list(tail(tail(ty)), head(tail(ty)))):
        return None
    else:
        return ("Type error: refinement predicate in " + format_sexp(ty) + " mentions a name other than its " + "binder " + str(head(tail(ty))) + "; a refinement predicate must be closed over its binder")

# Rewrites every occurrence of the refinement binder to the concrete subject expression.
# Quoted data is rewritten too only when it is not a `quote` form, so `'p` keeps its meaning.
def xal_t12_subst(e: Any, from_: Any, to: Any) -> Any:
    if al_eq(e, from_):
        return to
    elif al_truthy(xal_t12_quote_form_p(e)):
        return e
    elif pairp(e):
        return cons(xal_t12_subst(head(e), from_, to), xal_t12_subst(tail(e), from_, to))
    else:
        return e

# Substitutes the binder across a whole predicate list.
def xal_t12_subst_list(xs: Any, from_: Any, to: Any, acc: list[Any]) -> list[Any]:
    if (not pairp(xs)):
        return reverse(acc)
    else:
        return xal_t12_subst_list(tail(xs), from_, to, cons(xal_t12_subst(head(xs), from_, to), acc))

# Folds a predicate list into one contract expression: a single predicate stays as written and
# several become the implicit conjunction the grammar lock prescribes.
def xal_t12_conj(preds: Any) -> Any:
    if (not pairp(preds)):
        return None
    elif (tail(preds) is None):
        return head(preds)
    else:
        return cons(sym("and"), preds)

# The six Wave-T9B length-indexed families and nothing else: `(vec T N)` plus the five packed
# lanes.  Returns the canonical family name for a type head, or nil.
def xal_t12_vec_family(hd: Any) -> str | None:
    if (not symbolp(hd)):
        return None
    else:
        s = xal_unbang_type_str(hd)
        if (al_equal(s, "vec") or al_equal(s, "vector")):
            return "vec"
        elif al_equal(s, "i64-vec"):
            return "i64-vec"
        elif al_equal(s, "i32-vec"):
            return "i32-vec"
        elif al_equal(s, "u8-vec"):
            return "u8-vec"
        elif al_equal(s, "f32-vec"):
            return "f32-vec"
        elif al_equal(s, "f64-vec"):
            return "f64-vec"
        else:
            return None

# Length operator the verifier MODELS for a family; nil for the two float lanes, whose length
# is unmodelled and therefore contributes neither an assumption nor an obligation.
def xal_t12_family_lenop(fam: str) -> str | None:
    if al_equal(fam, "vec"):
        return sym("vec-len")
    elif al_equal(fam, "i64-vec"):
        return sym("i64-vec-len")
    elif al_equal(fam, "i32-vec"):
        return sym("i32-vec-len")
    elif al_equal(fam, "u8-vec"):
        return sym("u8-vec-len")
    else:
        return None

# Index position of the length slot for a family: `(vec T N)` carries it second, the packed
# lanes first.  Returns -1 when the arity does not match a length-indexed spelling.
# local
def xal_t12_len_slot(fam: str, nargs: int) -> int:
    if (al_equal(fam, "vec") and al_num_eq(nargs, 2)):
        return 1
    elif ((not al_equal(fam, "vec")) and al_num_eq(nargs, 1)):
        return 0
    else:
        return -1

# Splits a top-level length-indexed vector type into `(family . length-expression)`, or nil when
# the type is not one of the six families applied with a length slot.
def xal_t12_vec_type_parts(ty: Any) -> Any:
    if (not (pairp(ty) and al_truthy(xal_proper_list_p(ty)) and symbolp(head(ty)))):
        return None
    else:
        fam = xal_t12_vec_family(head(ty))
        args = tail(ty)
        n = xal_proper_list_len(args)
        if (fam is None):
            return None
        else:
            slot = xal_t12_len_slot(fam, n)
            if (slot < 0):
                return None
            else:
                return cons(fam, nth(slot, args))

# Length variable carried at the top level of a type, when that symbol is bound by the enclosing
# generic header.  A literal length, an unbound symbol and a non-vector type all yield nil.
def xal_t12_type_lenvar(ty: Any, tparams: Any) -> str | None:
    parts = xal_t12_vec_type_parts(ty)
    if (parts is None):
        return None
    else:
        lv = tail(parts)
        if (symbolp(lv) and
            (not (lv is None)) and
            (not al_eq(lv, True)) and
            (not (member(lv, tparams) is None))):
            return lv
        else:
            return None

# A length slot holding a symbol the enclosing header does NOT bind is a free length variable and
# must be rejected fail closed rather than read as an element type or ignored.
def xal_t12_free_lenvar(ty: Any, tparams: Any) -> str | None:
    parts = xal_t12_vec_type_parts(ty)
    if (parts is None):
        return None
    else:
        lv = tail(parts)
        if (symbolp(lv) and
            (not (lv is None)) and
            (not al_eq(lv, True)) and
            (not al_eq(lv, sym("_"))) and
            (member(lv, tparams) is None) and
            (xal_vec_len_lit_p(lv) is None)):
            return lv
        else:
            return None

# Type arguments of a length-indexed type with its LENGTH slot removed, so a length variable can
# be looked for in every other position of the same type.
# local
def xal_t12_vec_nonlen_args(ty: Any, idx: int, slot: int, acc: list[Any]) -> list[Any]:
    if (not pairp(ty)):
        return reverse(acc)
    else:
        return xal_t12_vec_nonlen_args(tail(ty), al_wrap((idx + 1)), slot, (acc if al_num_eq(idx, slot) else cons(head(ty), acc)))

# Does a type mention `lv` anywhere OTHER than in its own top-level length slot?  A header
# parameter is either a length variable or an element type variable, never both, so any such
# mention is a clash and is rejected fail closed.
def xal_t12_ty_nonlen_mentions_p(ty: Any, lv: Any) -> bool:
    if al_eq(ty, lv):
        return True
    elif (not pairp(ty)):
        return None
    elif (not al_truthy(xal_proper_list_p(ty))):
        return None
    else:
        parts = xal_t12_vec_type_parts(ty)
        if (parts is None):
            return xal_t12_ty_nonlen_list(tail(ty), lv)
        else:
            return xal_t12_ty_nonlen_list(xal_t12_vec_nonlen_args(tail(ty), 0, xal_t12_len_slot_of(ty), None), lv)

# Scans a type-argument list for a non-length mention of a length variable.
def xal_t12_ty_nonlen_list(xs: Any, lv: Any) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xal_t12_ty_nonlen_mentions_p(head(xs), lv)):
        return True
    else:
        return xal_t12_ty_nonlen_list(tail(xs), lv)

# Argument index of the length slot of a length-indexed type (`-1` when it has none).
def xal_t12_len_slot_of(ty: Any) -> int:
    if (not (pairp(ty) and al_truthy(xal_proper_list_p(ty)) and symbolp(head(ty)))):
        return -1
    else:
        fam = xal_t12_vec_family(head(ty))
        if (fam is None):
            return -1
        else:
            return xal_t12_len_slot(fam, xal_proper_list_len(tail(ty)))

# Builds the modelled length term `(<lenop> subject)` for a length-indexed type, or nil on an
# unmodelled float lane.
def xal_t12_len_term(ty: Any, subject: Any) -> Any:
    parts = xal_t12_vec_type_parts(ty)
    if (parts is None):
        return None
    else:
        op = xal_t12_family_lenop(head(parts))
        if (op is None):
            return None
        else:
            return [op, subject]

# Could this length slot hold a symbolic length variable? Used where the enclosing header is not
# available; the signature audit still rejects a symbol the header does not bind.
def xal_t12_len_sym_p(n: Any) -> bool:
    return (
        symbolp(n) and
        (
            al_bool((not (n is None))) and
            (
                al_bool((not al_eq(n, True))) and
                (al_bool((not al_eq(n, sym("_")))) and al_bool((not al_truthy(xal_known_type_sym_p(n)))))
            )
        )
    )

# Accepts a length slot that is either a literal within the existing cap or a symbol the type
# environment binds as a 0-arity parameter, so a genuinely free symbol stays rejected.
def xal_t12_vlen_slot_ok_p(n: Any, tmap: Any) -> bool:
    return (
        True
        if (not (xal_vec_len_lit_p(n) is None))
        else al_or(
            (
                (
                    (xal_tmap_entry_is_zero_p(tmap.get(n)) if (n in tmap) else None)
                    if (not (tmap is None))
                    else None
                )
                if al_truthy(xal_t12_len_sym_p(n))
                else None
            ),
            lambda: xal_t21c_lin_slot_ok_p(n, tmap)
        )
    )

# Is this internal kind a symbol-valued one? Both plain `sym` and a closed `(symset ...)` are
# `AVal` in Lean, so equality between them is ordinary AVal equality.
def xal_t12_symish_p(k: Any) -> bool:
    return (True if al_eq(k, sym("sym")) else xal_t12_symset_kind_p(k))

# Are two operand kinds admissible for `eq` / `equal` as symbol values? `AVal` has decidable
# equality in the prelude and the runtime compares interned symbols by value, so the model agrees.
def xal_t12_sym_cmp_ok_p(a: Any, b: Any) -> bool:
    return (xal_t12_symish_p(b) if al_truthy(xal_t12_symish_p(a)) else None)

# Every bare-symbol key of one `case` arm, or nil when the arm carries a key the closed-union
# translation cannot turn into an `AVal.sym` test.
# local
def xal_t12_arm_key_names(ks: Any, acc: list[str]) -> list[str] | None:
    if (not pairp(ks)):
        return reverse(acc)
    elif al_truthy(xal_t12_sym_ok_p(head(ks))):
        return xal_t12_arm_key_names(tail(ks), cons(str(head(ks)), acc))
    else:
        return None

# Accumulates the member names an arm list covers; nil as soon as an arm is a catch-all or carries
# a key that is not a bare symbol, since neither case needs the last-arm rewrite.
# local
def xal_t12_cover_loop(cls: Any, acc: dict[str, bool]) -> dict[str, bool] | None:
    if (not pairp(cls)):
        return acc
    else:
        cl = head(cls)
        if (not (pairp(cl) and pairp(tail(cl)))):
            return None
        elif (al_eq(head(cl), True) or al_eq(head(cl), sym("else"))):
            return None
        else:
            keys = head(cl)
            nms = xal_t12_arm_key_names((keys if (pairp(keys) and al_truthy(xal_proper_list_p(keys))) else [keys]), None)
            if (nms is None):
                return None
            else:
                return xal_t12_cover_loop(tail(cls), xal_t12_put_names(nms, acc))

# Adds a list of covered member names to the coverage set.
# local
def xal_t12_put_names(nms: list[str], acc: dict[str, bool]) -> dict[str, bool]:
    if (nms is None):
        return acc
    else:
        return xal_t12_put_names(tail(nms), map_put(acc, head(nms), True))

# Is every member of the closed union covered by the accumulated arm keys?
# local
def xal_t12_covers_all_p(members: list[str], seen: dict[str, bool]) -> bool:
    if (members is None):
        return True
    elif (head(members) in seen):
        return xal_t12_covers_all_p(tail(members), seen)
    else:
        return None

# Replaces the key list of the final clause with `else`.
# local
def xal_t12_last_as_else(cls: Any, acc: list[Any]) -> Any:
    if (not pairp(cls)):
        return reverse(acc)
    elif (tail(cls) is None):
        return xal_rev_append(acc, [cons(sym("else"), tail(head(cls)))])
    else:
        return xal_t12_last_as_else(tail(cls), cons(head(cls), acc))

# Drops one member name from a sorted singleton-symbol member list, used by false-branch `(eq x 's)` narrowing.
def xal_t12_drop_member(nm: str, xs: list[str], acc: list[str]) -> list[str]:
    if (xs is None):
        return reverse(acc)
    elif al_equal(head(xs), nm):
        return xal_t12_drop_member(nm, tail(xs), acc)
    else:
        return xal_t12_drop_member(nm, tail(xs), cons(head(xs), acc))

# Narrows a `(symset ...)` or `sym` variable in `vt` under an `(eq x 's)` / `(equal 's x)` test and polarity.
def xal_t12_vt_narrow_sym_eq(a: Any, b: Any, truth: bool, vt: dict[Any, Any]) -> dict[Any, Any]:
    an = xal_t12_symlit_name(a)
    bn = xal_t12_symlit_name(b)
    v = (a if (symbolp(a) and (not (bn is None))) else (b if (symbolp(b) and (not (an is None))) else None))
    nm = (bn if (an is None) else an)
    if ((v is None) or (nm is None) or (not (v in vt))):
        return vt
    else:
        k = vt.get(v)
        if al_truthy(xal_t12_symset_kind_p(k)):
            ms = xal_t12_symset_members(k)
            if al_truthy(truth):
                if al_truthy(xal_t12_member_p(nm, ms)):
                    return map_put(vt, v, [sym("symset"), nm])
                else:
                    return vt
            else:
                rest = xal_t12_drop_member(nm, ms, None)
                if (rest is None):
                    return vt
                else:
                    return map_put(vt, v, cons(sym("symset"), rest))
        elif (al_truthy(truth) and al_eq(k, sym("sym"))):
            return map_put(vt, v, [sym("symset"), nm])
        else:
            return vt

# Turns the LAST arm of a `case` that is exhaustive over a closed singleton symbol union into the
# final `else` branch.  Sound only because the audit pass statically enforces exhaustiveness and
# the entry membership disjunction is a hypothesis on every theorem about the definition; the
# clause list is returned unchanged whenever either condition is not met, which fails closed.
def xal_t12_case_exhaustive_else(clauses: Any, sk: Any) -> Any:
    if (not al_truthy(xal_t12_symset_kind_p(sk))):
        return clauses
    else:
        seen = xal_t12_cover_loop(clauses, {})
        if ((not (seen is None)) and al_truthy(xal_t12_covers_all_p(xal_t12_symset_members(sk), seen))):
            return xal_t12_last_as_else(clauses, None)
        else:
            return clauses

# Private type node; the raw-source reserved-name check excludes it before desugaring.
def xal_t14_ref_type(base: Any, binder: str, preds: list[Any]) -> Any:
    return cons(sym("__xat_match_field"), cons(base, cons(binder, preds)))

# Recognizes proof-carrying type nodes produced by field and ADT argument lowering.
def xal_t14_ref_type_p(ty: Any) -> bool:
    return (pairp(ty) and al_eq(head(ty), sym("__xat_match_field")))

# Turns a closed union in a stored ADT position into a representation with a membership proof.
def xal_t14_store_symset(ty: Any) -> Any:
    k = xal_t12_symset_kind(ty)
    b = sym("__xal_t12_fv")
    if (k is None):
        return ty
    else:
        return xal_t14_ref_type(ty, b, [xal_t14_member_prop(xal_t12_symset_members(k), b, None)])

# Builds the membership predicate in the existing contract expression language.
# local
def xal_t14_member_prop(members: list[str], binder: str, acc: list[Any]) -> Any:
    if (members is None):
        if (tail(acc) is None):
            return head(acc)
        else:
            return cons(sym("or"), reverse(acc))
    else:
        return xal_t14_member_prop(tail(members), binder, cons([sym("eq"), binder, [sym("quote"), xal_sym_perm(head(members))]], acc))

# Identifies a Lean subtype kind, distinct from the kind of its underlying Alien value.
def xal_t14_ref_kind_p(k: Any) -> bool:
    return (pairp(k) and al_eq(head(k), sym("t14-ref")))

# Builds a subtype using the same kernel-level predicate as the ordinary requires emitter.
def xal_t14_ref_kind(ty: Any, tp_env: Any, smap: Any, dmap: Any) -> Any:
    base = xal_type_kind_in(head(tail(ty)), tp_env, smap, dmap, None)
    binder = head(tail(tail(ty)))
    vt = (
        map_put({}, binder, base)
        if (al_eq(base, sym("int")) or
            al_eq(base, sym("str")) or
            al_truthy(xal_t12_symish_p(base)) or
            al_truthy(xal_t21a_nt_kind_p(base, smap)))
        else None
    )
    pred = (
        None
        if (vt is None)
        else xal_contract_prop(xal_t12_conj(tail(tail(tail(ty)))), vt, {}, xal_t21a_ref_tenv(base, smap, dmap))
    )
    if (pred is None):
        return None
    else:
        return [sym("t14-ref"), base, ("(fun " + xal_lean_var(binder) + " => " + pred + ")")]

# Packages a constructor argument only after Lean proves the stored predicate at that value.
def xal_t14_pack(rk: Any, term: str) -> str:
    if al_truthy(xal_t14_ref_kind_p(rk)):
        return ("(⟨" + term + ", by first | rfl | decide | omega | (simp_all; done) | (simp_all; omega)⟩ : " + xal_kind_lean_type(rk) + ")")
    else:
        return term

# Unwraps stored values at source value positions, leaving compound type arguments intact.
def xal_t14_value_kind(k: Any) -> Any:
    if al_truthy(xal_t14_ref_kind_p(k)):
        return head(tail(k))
    else:
        return k

# Resolves a refined pattern into its value and an actual proof bound by the Lean subtype constructor.
def xal_t14_subpat(p: Any, fk: Any, vt: Any, tenv: Any) -> tuple[bool, Any]:
    if (not al_truthy(xal_t14_ref_kind_p(fk))):
        return xal_typed_match_pat(p, xal_utd_kind(fk), vt, tenv, None, None)
    elif al_eq(p, sym("_")):
        return cons(True, ["_", vt])
    elif (symbolp(p) and
        (not (p is None)) and
        (not al_eq(p, True)) and
        (not al_truthy(xal_t14_nullary_ctor_p(p, tenv)))):
        pstr = xal_lean_var(p)
        return cons(
            True,
            [("⟨" + pstr + ", _h_t14" + pstr + "⟩"), xal_vt_put_var(vt, p, xal_t14_value_kind(fk))]
        )
    else:
        return cons(None, None)

# A nullary constructor name is a literal pattern, not a refined scalar binder.
# local
def xal_t14_nullary_ctor_p(p: str, tenv: Any) -> bool:
    vmap = xal_tenv_vmap(tenv)
    v = (None if (vmap is None) else vmap.get(p))
    return (al_bool((not (v is None))) and al_bool((al_at(v, 2) is None)))

# Indexes already flattened ADT names to distinguish stored type args from ordinary containers.
def xal_t14_data_names(forms: Any, acc: dict[Any, bool]) -> dict[Any, bool]:
    if (forms is None):
        return acc
    else:
        f = head(forms)
        h = (
            xal_parse_type_header(head(tail(f)))
            if (pairp(f) and al_eq(head(f), sym("data")) and pairp(tail(f)))
            else None
        )
        return xal_t14_data_names(tail(forms), (acc if (h is None) else map_put(acc, al_at(h, 0), True)))

# Only a resolved application of a declared ADT may turn a union type argument into stored evidence.
def xal_t14_store_adt_args(head_2: str, args: list[Any], amap: Any) -> list[Any]:
    names = (None if (amap is None) else amap.get(0))
    if ((not (names is None)) and (head_2 in names)):
        return xal_list_map((lambda ty: xal_t14_store_symset(ty)), args)
    else:
        return args

# Collects variant field types for the typed-only signature check.
# local
def xal_t14_field_types(vs: list[Any], work: list[Any]) -> list[Any]:
    if (vs is None):
        return work
    else:
        return xal_t14_field_types(tail(vs), xal_rev_append(al_at(head(vs), 2), work))

# Finds a stored proof in a type or any of its declared fields, following recursive types once.
# local
def xal_t14_type_proof_p(work: list[Any], seen: dict[Any, bool], tenv: Any) -> bool:
    if (work is None):
        return None
    else:
        ty = head(work)
        rem = tail(work)
        name = (head(ty) if pairp(ty) else ty)
        args = (tail(ty) if (pairp(ty) and al_truthy(xal_proper_list_p(ty))) else None)
        if al_truthy(xal_t14_ref_type_p(ty)):
            return True
        elif ((not symbolp(name)) or (name is None) or al_eq(name, True) or (name in seen)):
            return xal_t14_type_proof_p(xal_rev_append(args, rem), seen, tenv)
        else:
            s = xal_tenv_smap(tenv).get(name)
            d = xal_tenv_dmap(tenv).get(name)
            fs = (xal_t14_field_types(al_at(d, 1), rem) if (not (d is None)) else (xal_rev_append(al_at(s, 2), rem) if (not (s is None)) else rem))
            visited = (map_put(seen, name, True) if ((not (d is None)) or (not (s is None))) else seen)
            return xal_t14_type_proof_p(xal_rev_append(args, fs), visited, tenv)

# Proof-backed types cannot be consumed or produced through the untyped AVal companion.
def xal_t14_signature_proof_p(d: Any, tenv: Any) -> bool:
    return xal_t14_type_proof_p(cons(al_at(d, 4), al_at(d, 3)), {}, tenv)

# True when a declared field type stores a proof anywhere, including inside generic type arguments.
# local
def xal_t14_ftypes_proof_p(ftypes: Any) -> bool:
    return xal_has_sym_loop([ftypes], sym("__xat_match_field"))

# Adds each constructor, struct maker or struct updater whose stored fields carry a proof.
# local
def xal_t14_ctor_loop(ks: list[Any], m: Any, acc: dict[Any, bool]) -> dict[Any, bool]:
    if (ks is None):
        return acc
    else:
        e = m.get(head(ks))
        hit = (None if (not vecp(e)) else ((xal_t14_ftypes_proof_p(al_at(e, 3)) if al_eq(al_at(e, 0), sym("make")) else (xal_t14_ftypes_proof_p(al_at(e, 3)) if al_eq(al_at(e, 0), sym("set")) else (None if al_eq(al_at(e, 0), sym("get")) else xal_t14_ftypes_proof_p(al_at(e, 3))))) if ((al_len(e) >= 4) and symbolp(al_at(e, 0)) and (not (al_at(e, 0) is None))) else None))
        return xal_t14_ctor_loop(tail(ks), m, (map_put(acc, head(ks), True) if al_truthy(hit) else acc))

# Names whose untyped use could build a value with a stored field invariant that no proof checked: constructors,
# makers and updaters with proof-carrying fields, and every constructor of a generic ADT that some signature or
# field instantiates with a proof-carrying type argument (`(Good (- 0 5))` for a `(Result Port str)` consumer).
def xal_t14_proof_ctor_names(tenv: Any, defuns: list[Any]) -> dict[Any, bool]:
    vmap = xal_tenv_vmap(tenv)
    sop = xal_tenv_sop(tenv)
    a1 = ({} if (vmap is None) else xal_t14_ctor_loop(map_keys(vmap), vmap, {}))
    a2 = (a1 if (sop is None) else xal_t14_ctor_loop(map_keys(sop), sop, a1))
    gen = xal_t14_proof_generic_adts(xal_t14_sig_and_field_types(defuns, vmap, sop), tenv, {})
    if ((vmap is None) or al_num_eq(al_len(gen), 0)):
        return a2
    else:
        return xal_t14_generic_ctors(map_keys(vmap), vmap, gen, a2)

# Every declared parameter and return type, constructor field type and struct-op field type of the program.
# local
def xal_t14_sig_and_field_types(defuns: list[Any], vmap: Any, sop: Any) -> list[Any]:
    a0 = xal_t14_defun_types(defuns, None)
    return xal_t14_entry_types((None if (sop is None) else map_keys(sop)), sop, xal_t14_entry_types((None if (vmap is None) else map_keys(vmap)), vmap, a0))

# Signature types of each function record.
# local
def xal_t14_defun_types(defuns: list[Any], acc: list[Any]) -> list[Any]:
    if (defuns is None):
        return acc
    else:
        return xal_t14_defun_types(tail(defuns), cons(al_at(head(defuns), 4), cons(al_at(head(defuns), 3), acc)))

# Field types of each constructor or struct-op table entry.
# local
def xal_t14_entry_types(ks: list[Any], m: Any, acc: list[Any]) -> list[Any]:
    if (ks is None):
        return acc
    else:
        e = m.get(head(ks))
        return xal_t14_entry_types(tail(ks), m, (cons(al_at(e, 3), acc) if (vecp(e) and (al_len(e) >= 4)) else acc))

# Generic ADT names applied anywhere in the type worklist to an argument that stores a proof.
# local
def xal_t14_proof_generic_adts(stk: list[Any], tenv: Any, acc: dict[Any, bool]) -> dict[Any, bool]:
    if (stk is None):
        return acc
    else:
        ty = head(stk)
        if (not pairp(ty)):
            return xal_t14_proof_generic_adts(tail(stk), tenv, acc)
        elif (symbolp(head(ty)) and
            (not (head(ty) is None)) and
            (not (xal_tenv_dmap(tenv).get(head(ty)) is None)) and
            al_truthy(xal_proper_list_p(ty)) and
            al_truthy(xal_has_sym_loop([tail(ty)], sym("__xat_match_field")))):
            return xal_t14_proof_generic_adts(xal_rev_append(ty, tail(stk)), tenv, map_put(acc, head(ty), True))
        else:
            return xal_t14_proof_generic_adts(cons(head(ty), cons(tail(ty), tail(stk))), tenv, acc)

# Adds every constructor of a flagged generic ADT.
# local
def xal_t14_generic_ctors(ks: list[Any], vmap: Any, gen: dict[Any, bool], acc: dict[Any, bool]) -> dict[Any, bool]:
    if (ks is None):
        return acc
    else:
        e = vmap.get(head(ks))
        return xal_t14_generic_ctors(tail(ks), vmap, gen, (map_put(acc, head(ks), True) if (vecp(e) and (al_at(e, 0) in gen)) else acc))

# Functions whose signature carries a stored proof, so every caller must supply checked values.
# local
def xal_t14_proof_fn_names(defuns: list[Any], tenv: Any, acc: dict[Any, bool]) -> dict[Any, bool]:
    if (defuns is None):
        return acc
    else:
        return xal_t14_proof_fn_names(tail(defuns), tenv, (
            map_put(acc, al_at(head(defuns), 0), True)
            if al_truthy(xal_t14_signature_proof_p(head(defuns), tenv))
            else acc
        ))

# Merges the second name set into the first.
def xal_t14_union_names(a: dict[Any, bool], b: dict[Any, bool]) -> dict[Any, bool]:
    return xal_t14_union_loop(map_keys(b), a)

# Folds a key list into a name set.
# local
def xal_t14_union_loop(ks: list[Any], acc: dict[Any, bool]) -> dict[Any, bool]:
    if (ks is None):
        return acc
    else:
        return xal_t14_union_loop(tail(ks), map_put(acc, head(ks), True))

# Bodies the Lean model never extracts: top-level expressions and effectful functions.
# local
def xal_t14_unextracted(parsed: list[Any], top_other: list[Any], acc: list[Any]) -> list[Any]:
    if (parsed is None):
        return xal_t14_drop_types(top_other, acc)
    else:
        it = head(parsed)
        return xal_t14_unextracted(tail(parsed), top_other, (
            cons(al_at(al_at(it, 2), 2), acc)
            if (al_eq(al_at(it, 0), sym("defun")) and al_eq(al_at(al_at(it, 2), 9), sym("effect")))
            else acc
        ))

# Appends the top-level expressions to the worklist, skipping alias declarations, which name no values.
# local
def xal_t14_drop_types(fs: list[Any], acc: list[Any]) -> list[Any]:
    if (fs is None):
        return acc
    elif (pairp(head(fs)) and al_truthy(xaln_tag_p(head(fs), sym("type")))):
        return xal_t14_drop_types(tail(fs), acc)
    else:
        return xal_t14_drop_types(tail(fs), cons(head(fs), acc))

# First name from the set used as a value or call, skipping `match` patterns, which only inspect values.
def xal_t14_find_mention(stk: list[Any], names: dict[Any, bool]) -> Any:
    if (stk is None):
        return None
    else:
        e = head(stk)
        if symbolp(e):
            if ((not (e is None)) and (e in names)):
                return e
            else:
                return xal_t14_find_mention(tail(stk), names)
        elif (pairp(e) and
            (al_eq(head(e), sym("match")) or al_eq(head(e), sym("recv-match"))) and
            pairp(tail(e))):
            return xal_t14_find_mention(cons(head(tail(e)), xal_t14_clause_bodies(tail(tail(e)), tail(stk))), names)
        elif pairp(e):
            return xal_t14_find_mention(cons(head(e), cons(tail(e), tail(stk))), names)
        else:
            return xal_t14_find_mention(tail(stk), names)

# Pushes each match clause's guard and body, dropping its pattern; a malformed clause is scanned whole.
# local
def xal_t14_clause_bodies(cls: Any, stk: list[Any]) -> list[Any]:
    if (not pairp(cls)):
        return cons(cls, stk)
    elif (pairp(head(cls)) and al_truthy(xal_t14_after_pat_p(caar(cls)))):
        return xal_t14_clause_bodies(tail(cls), cons(caar(cls), cons(cdar(cls), stk)))
    elif pairp(head(cls)):
        return xal_t14_clause_bodies(tail(cls), cons(cdar(cls), stk))
    else:
        return xal_t14_clause_bodies(tail(cls), cons(head(cls), stk))

# A `recv-match` timeout head `(:after expr)` is code, not a pattern: its expression runs when the clause fires.
# local
def xal_t14_after_pat_p(p: Any) -> bool:
    return (
        pairp(p) and
        (
            symbolp(head(p)) and
            (al_bool((not (head(p) is None))) and al_equal(string_downcase(str(head(p))), ":after"))
        )
    )

# Rejects a top-level expression or an effectful function that names a proof-carrying constructor or
# function: the Lean model never sees that code, so a value it builds could break a stored invariant.
def xal_t14_check_unextracted(parsed: list[Any], top_other: list[Any], defuns: list[Any], tenv: Any, crefs: dict[Any, bool]) -> tuple[bool, Any]:
    ctors = xal_t14_union_names(xal_t14_proof_ctor_names(tenv, defuns), crefs)
    fns = xal_collect_req_names(defuns, tenv, xal_t14_proof_fn_names(defuns, tenv, {}))
    u0 = xal_t14_union_names(ctors, fns)
    names0 = xal_t14_with_writes(u0, ctors)
    names = (
        map_put(map_put(map_put(names0, sym("vec-set"), True), sym("put"), True), sym("map-put"), True)
        if al_truthy(xal_t18_has_refined_types_p(defuns, xal_tenv_rmap(tenv)))
        else names0
    )
    if al_num_eq(al_len(names), 0):
        return cons(True, None)
    else:
        hit = xal_t14_find_mention(xal_t14_unextracted(parsed, top_other, None), names)
        if (hit is None):
            return cons(True, None)
        else:
            return cons(
                None,
                ("Lean verify error: a top-level expression or effectful function uses '" + str(hit) + "', which builds, rewrites or assumes a refined ADT, record, container or struct field, or has a precondition" + " the Lean model assumes; move the code into a typed pure function so it is proved")
            )

# Adds the raw positional writes `vec-set` and `put` once any constructor stores a proof: applied to such a value
# outside the typed model, either would forge a payload no constructor proof checked.
def xal_t14_with_writes(names: dict[Any, bool], ctors: dict[Any, bool]) -> dict[Any, bool]:
    if al_num_eq(al_len(ctors), 0):
        return names
    else:
        return map_put(map_put(names, sym("vec-set"), True), sym("put"), True)

# Rejects an untyped function that builds a value with proof-carrying fields: its AVal model checks no
# constructor argument, so the value could break the invariant that typed `match` binders assume.
def xal_t14_check_untyped_ctors(defuns: list[Any], tsigs: Any, tenv: Any) -> tuple[bool, Any]:
    ctors = xal_t14_proof_ctor_names(tenv, defuns)
    names0 = xal_t14_with_writes(ctors, ctors)
    names = (
        map_put(map_put(map_put(names0, sym("vec-set"), True), sym("put"), True), sym("map-put"), True)
        if al_truthy(xal_t18_has_refined_types_p(defuns, xal_tenv_rmap(tenv)))
        else names0
    )
    if al_num_eq(al_len(names), 0):
        return xal_t14_check_typed_proof_sigs(defuns, tsigs, tenv)
    else:
        return xal_let_ok(
            (_u(xal_t14_untyped_ctor_loop(defuns, tsigs, names)))(),
            xal_t14_check_typed_proof_sigs(defuns, tsigs, tenv)
        )

# Rejects a function whose return type carries a stored proof but whose typed model could not be extracted: its AVal
# companion would build such a value unchecked while callers' theorems still assume the proof.
# local
def xal_t14_check_typed_proof_sigs(defuns: list[Any], tsigs: Any, tenv: Any) -> tuple[bool, Any]:
    if (defuns is None):
        return cons(True, None)
    elif ((al_at(head(defuns), 0) in tsigs) or
        (not al_truthy(xal_t14_type_proof_p([al_at(head(defuns), 4)], {}, tenv)))):
        return xal_t14_check_typed_proof_sigs(tail(defuns), tsigs, tenv)
    else:
        return cons(
            None,
            ("Lean verify error: function '" + str(al_at(head(defuns), 0)) + "' returns a type carrying a refined" + " ADT payload but no typed Lean model could be extracted for its body; it fails closed" + " instead of building that payload unchecked")
        )

# Scans each untyped function body for a proof-carrying constructor used as a value.
# local
def xal_t14_untyped_ctor_loop(defuns: list[Any], tsigs: Any, names: dict[Any, bool]) -> tuple[bool, Any]:
    if (defuns is None):
        return cons(True, None)
    elif (al_at(head(defuns), 0) in tsigs):
        return xal_t14_untyped_ctor_loop(tail(defuns), tsigs, names)
    else:
        hit = xal_t14_find_mention(al_at(head(defuns), 2), names)
        if (hit is None):
            return xal_t14_untyped_ctor_loop(tail(defuns), tsigs, names)
        else:
            return cons(
                None,
                ("Lean verify error: untyped function '" + str(al_at(head(defuns), 0)) + "' uses '" + str(hit) + "', which builds or rewrites a value whose fields carry a refinement the Lean model" + " assumes; add type annotations so its constructor arguments are proved")
            )

