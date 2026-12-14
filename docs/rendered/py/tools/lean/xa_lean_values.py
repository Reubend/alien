# [Alien pure view (python) | 193 fns, 0 structs | 0 effectful]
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
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Validates `case` clauses, rejecting improper key lists and multiple `else`/`t` defaults.
def xal_valid_case_clauses_p(cls, seen_def):
    if (cls is None):
        return True
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xal_proper_list_p(cl)) and (xal_proper_list_len(cl) >= 2))):
            return None
        else:
            k = head(cl)
            if (al_eq(k, sym("else")) or al_eq(k, True)):
                if al_truthy(seen_def):
                    return None
                else:
                    return xal_valid_case_clauses_p(tail(cls), True)
            elif (pairp(k) and (not al_truthy(xal_proper_list_p(k)))):
                return None
            else:
                return xal_valid_case_clauses_p(tail(cls), seen_def)

# Scans `case` clauses for one keyed by a bare vector literal `#(a ...)`, stopping at the first non-clause.
def xal_case_bare_vec_key_loop(cls):
    if (not pairp(cls)):
        return None
    elif (pairp(head(cls)) and vecp(head(head(cls)))):
        return True
    else:
        return xal_case_bare_vec_key_loop(tail(cls))

# Detects a `case` form (given its arguments, scrutinee first) with a bare vector clause key: the compiler reads it as
# the key list `(__xa_vec_lit a ...)`, which the vector-alternative model would misstate, so extraction fails closed.
def xal_case_bare_vec_key_p(args):
    return (xal_case_bare_vec_key_loop(tail(args)) if pairp(args) else None)

# Runtime `case` key semantics (observed): an atom key is one alternative, a list key is a set of
# alternatives (each compared with `equal`), nil / () is the empty set (never matches).
# Collects the alternative datums from a parenthesized `case` key list.
def xal_case_key_list(xs, acc):
    if pairp(xs):
        return xal_case_key_list(tail(xs), cons(head(xs), acc))
    else:
        return reverse(acc)

# Normalizes a `case` clause key into its list of `equal`-matched alternatives (empty for `nil`).
def xal_case_key_alts(key, acc):
    if (key is None):
        return None
    elif pairp(key):
        return xal_case_key_list(key, acc)
    else:
        return [key]

# Emits nested `aCaseHit __xal_sc [...]` checks for `case` arms, short-circuiting on `else`/`t`.
def xal_emit_case_clauses(clauses, nf, int_vars, tenv, bvars):
    if (clauses is None):
        return "AVal.nil"
    else:
        cl = head(clauses)
        key = head(cl)
        body = xal_emit_progn(tail(cl), nf, int_vars, tenv, bvars)
        if (al_eq(key, sym("else")) or al_eq(key, True)):
            return body
        else:
            return ("(if aTruth (aCaseHit __xal_sc [" + xal_join(xal_emit_datum_list(xal_case_key_alts(key, None), None), ", ") + "])" + " then " + body + " else " + xal_emit_case_clauses(tail(clauses), nf, int_vars, tenv, bvars) + ")")

# Rebuilds a reversed `(list p1 p2 ...)` pattern into nested `(cons p1 (cons p2 nil))` patterns.
def xal_desugar_list_pat_rev(rpats, acc):
    if (rpats is None):
        return acc
    else:
        return xal_desugar_list_pat_rev(tail(rpats), [sym("cons"), head(rpats), acc])

# Desugars a `match` `(list ...)` pattern into nested `cons` patterns ending in `nil`.
def xal_desugar_list_pat(pats):
    return xal_desugar_list_pat_rev(reverse(pats), None)

# Accumulates element-wise `aVecRef` pattern-match conditions across vector/struct/variant fields.
def xal_aval_pat_vec_conds(pats, sv, idx, vmap, smap, acc):
    if (pats is None):
        return acc
    else:
        acc1 = xal_aval_pat_conds(head(pats), ("(aVecRef " + sv + " (AVal.int " + str(idx) + "))"), vmap, smap, acc)
        return xal_aval_pat_vec_conds(tail(pats), sv, al_wrap((idx + 1)), vmap, smap, acc1)

# Combines a non-empty list of Lean `Option Bool` pattern-condition expressions using `aPatAnd`.
def xal_aval_join_pat_conds(conds):
    return xal_fold_left("aPatAnd", tail(conds), head(conds))

# Disjunctively combines per-alternative Lean `Option Bool` predicates for an `(or ...)` match pattern.
def xal_aval_or_conds(alts, sv, vmap, smap, acc):
    if (alts is None):
        return reverse(acc)
    else:
        cs = reverse(xal_aval_pat_conds(head(alts), sv, vmap, smap, None))
        cstr = ("(some true)" if (cs is None) else xal_aval_join_pat_conds(cs))
        return xal_aval_or_conds(tail(alts), sv, vmap, smap, cons(cstr, acc))

# Compiles an Alien `match` pattern into Lean `Option Bool` predicates over the scrutinee (`none` means opaque/unmodelled).
def xal_aval_pat_conds(pat, sv, vmap, smap, acc):
    if al_truthy(xal_t18a_pat_p(pat)):
        return xal_t18a_pat_conds(pat, sv, vmap, smap, acc)
    elif (pat is None):
        return cons(("(some (decide (" + sv + " = AVal.nil)))"), acc)
    elif al_eq(pat, True):
        return cons(("(some (decide (" + sv + " = aTrue)))"), acc)
    elif (numberp(pat) or stringp(pat)):
        return cons(("(some (decide (" + sv + " = " + xal_emit_datum(pat) + ")))"), acc)
    elif vecp(pat):
        return cons(("(aPatEq " + sv + " " + xal_emit_datum(pat) + ")"), acc)
    elif symbolp(pat):
        if al_eq(pat, sym("_")):
            return acc
        elif ((not (vmap is None)) and (pat in vmap) and (al_at(vmap.get(pat), 2) is None)):
            vi = vmap.get(pat)
            tag = xal_data_tag(al_at(vi, 0), al_at(vi, 1))
            c0 = ("(some (aTruth (aVecP " + sv + ")))")
            c1 = ("(some (decide (aVecLen " + sv + " = AVal.int 1)))")
            c2 = ("(aPatDataTag " + sv + " " + xal_lean_str(tag) + ")")
            return cons(c2, cons(c1, cons(c0, acc)))
        else:
            return acc
    elif (pairp(pat) and al_truthy(xal_proper_list_p(pat)) and symbolp(head(pat))):
        hd = head(pat)
        args = tail(pat)
        if (al_eq(hd, sym("quote")) and al_num_eq(xal_proper_list_len(args), 1)):
            return cons(("(aPatEq " + sv + " " + xal_emit_datum(head(args)) + ")"), acc)
        elif al_eq(hd, sym("__xa_vec_lit")):
            return cons(("(aPatEq " + sv + " " + xal_emit_datum(pat) + ")"), acc)
        elif al_eq(hd, sym("or")):
            if (args is None):
                return cons("(some false)", acc)
            else:
                aconds = xal_aval_or_conds(args, sv, vmap, smap, None)
                return cons(xal_fold_left("aPatOr", tail(aconds), head(aconds)), acc)
        elif al_eq(hd, sym("list")):
            return xal_aval_pat_conds(xal_desugar_list_pat(args), sv, vmap, smap, acc)
        elif (al_eq(hd, sym("cons")) and al_num_eq(xal_proper_list_len(args), 2)):
            __th_1 = acc
            __th_2 = cons(("(some (aTruth (aPairp " + sv + ")))"), __th_1)
            __th_3 = xal_aval_pat_conds(nth(0, args), ("(aCar " + sv + ")"), vmap, smap, __th_2)
            return xal_aval_pat_conds(nth(1, args), ("(aCdr " + sv + ")"), vmap, smap, __th_3)
        elif al_eq(hd, sym("vec")):
            k = xal_proper_list_len(args)
            acc1 = cons(
                ("(some (decide (aVecLen " + sv + " = AVal.int " + str(k) + ")))"),
                cons(("(some (aTruth (aVecP " + sv + ")))"), acc)
            )
            return xal_aval_pat_vec_conds(args, sv, 0, vmap, smap, acc1)
        elif ((not (vmap is None)) and (hd in vmap)):
            vi = vmap.get(hd)
            k = xal_proper_list_len(al_at(vi, 2))
            if (not al_num_eq(xal_proper_list_len(args), k)):
                return cons("(some false)", acc)
            else:
                tag = xal_data_tag(al_at(vi, 0), al_at(vi, 1))
                c0 = ("(some (aTruth (aVecP " + sv + ")))")
                c1 = ("(some (decide (aVecLen " + sv + " = AVal.int " + str(al_wrap((k + 1))) + ")))")
                c2 = ("(aPatDataTag " + sv + " " + xal_lean_str(tag) + ")")
                return xal_aval_pat_vec_conds(args, sv, 1, vmap, smap, cons(c2, cons(c1, cons(c0, acc))))
        elif ((not (smap is None)) and (hd in smap)):
            sr = smap.get(hd)
            k = xal_proper_list_len(al_at(sr, 1))
            if (not al_num_eq(xal_proper_list_len(args), k)):
                return cons("(some false)", acc)
            else:
                gpred = xal_struct_guard_pred(hd, sr)
                c0 = ("(some (" + gpred + " " + sv + "))")
                return xal_aval_pat_vec_conds(args, sv, 1, vmap, smap, cons(c0, acc))
        else:
            return cons("(some false)", acc)
    else:
        return cons("(some false)", acc)

# Accumulates `aVecRef` field bindings for sub-patterns of a vector, struct, or data-variant pattern.
def xal_aval_pat_vec_binds(pats, sv, idx, vmap, smap, bnds, bvs):
    if (pats is None):
        return cons(bnds, bvs)
    else:
        res = xal_aval_pat_binds(head(pats), ("(aVecRef " + sv + " (AVal.int " + str(idx) + "))"), vmap, smap, bnds, bvs)
        return xal_aval_pat_vec_binds(tail(pats), sv, al_wrap((idx + 1)), vmap, smap, head(res), tail(res))

# Extracts Lean `(var . scrutinee-projection)` bindings introduced by a `match` pattern (an `else` left after
# `xal-mnorm-pat` binds like any variable).
def xal_aval_pat_binds(pat, sv, vmap, smap, bnds, bvs):
    if al_truthy(xal_t18a_pat_p(pat)):
        return xal_t18a_pat_binds(pat, sv, vmap, smap, bnds, bvs)
    elif ((pat is None) or al_eq(pat, True) or numberp(pat) or stringp(pat)):
        return cons(bnds, bvs)
    elif symbolp(pat):
        if (al_eq(pat, sym("_")) or
            ((not (vmap is None)) and (pat in vmap) and (al_at(vmap.get(pat), 2) is None))):
            return cons(bnds, bvs)
        else:
            return cons(cons(cons(xal_lean_var(pat), sv), bnds), cons(pat, bvs))
    elif (pairp(pat) and al_truthy(xal_proper_list_p(pat)) and symbolp(head(pat))):
        hd = head(pat)
        args = tail(pat)
        if al_eq(hd, sym("quote")):
            return cons(bnds, bvs)
        elif al_eq(hd, sym("list")):
            return xal_aval_pat_binds(xal_desugar_list_pat(args), sv, vmap, smap, bnds, bvs)
        elif (al_eq(hd, sym("cons")) and al_num_eq(xal_proper_list_len(args), 2)):
            r1 = xal_aval_pat_binds(nth(0, args), ("(aCar " + sv + ")"), vmap, smap, bnds, bvs)
            return xal_aval_pat_binds(nth(1, args), ("(aCdr " + sv + ")"), vmap, smap, head(r1), tail(r1))
        elif al_eq(hd, sym("vec")):
            return xal_aval_pat_vec_binds(args, sv, 0, vmap, smap, bnds, bvs)
        elif (((not (vmap is None)) and (hd in vmap)) or ((not (smap is None)) and (hd in smap))):
            return xal_aval_pat_vec_binds(args, sv, 1, vmap, smap, bnds, bvs)
        else:
            return cons(bnds, bvs)
    else:
        return cons(bnds, bvs)

# Wraps an emitted match arm body in nested Lean `let` bindings for all pattern variables.
def xal_aval_wrap_binds_rev(rbnds, bstr):
    if (rbnds is None):
        return bstr
    else:
        b = head(rbnds)
        return xal_aval_wrap_binds_rev(tail(rbnds), ("(let " + head(b) + " := " + tail(b) + "; " + bstr + ")"))

# Reports whether any sub-pattern in an `(or ...)` list matches a declared `data` ADT constructor.
def xal_pat_list_has_adt_p(pats, vmap):
    if (pats is None):
        return None
    elif al_truthy(xal_pat_has_adt_p(head(pats), vmap)):
        return True
    else:
        return xal_pat_list_has_adt_p(tail(pats), vmap)

# Checks whether a single pattern references a `data` variant constructor (including inside `or`).
def xal_pat_has_adt_p(pat, vmap):
    if (symbolp(pat) and
        (not al_eq(pat, True)) and
        (not al_eq(pat, sym("else"))) and
        (not al_eq(pat, sym("_"))) and
        (pat in vmap)):
        return True
    elif (pairp(pat) and
        symbolp(head(pat)) and
        al_truthy(xaln_tag_p(pat, sym("or"))) and
        al_truthy(xal_proper_list_p(pat))):
        return xal_pat_list_has_adt_p(tail(pat), vmap)
    elif (pairp(pat) and symbolp(head(pat)) and (head(pat) in vmap)):
        return True
    else:
        return None

# Detects ADT matches so a bare `t` arm acts as a wildcard fallback matching compiler semantics.
def xal_match_has_adt_p(clauses, vmap):
    if ((clauses is None) or (vmap is None)):
        return None
    else:
        cl = head(clauses)
        if (not pairp(cl)):
            return xal_match_has_adt_p(tail(clauses), vmap)
        elif al_truthy(xal_pat_has_adt_p(head(cl), vmap)):
            return True
        else:
            return xal_match_has_adt_p(tail(clauses), vmap)

# Recognizes a bare `t` alternative of an `(or ...)` pattern: a literal `t`, never an ADT wildcard (an `else`
# alternative is an ordinary binder).
def xal_pat_or_lit_t_p(pat):
    return al_eq(pat, True)

# Tags each match clause with whether it originated from an expanded `(or ...)` pattern.
def xal_tag_match_clauses(clauses, from_or, acc):
    if (clauses is None):
        return reverse(acc)
    else:
        return xal_tag_match_clauses(tail(clauses), from_or, cons([head(clauses), from_or], acc))

# Expands an `(or p1 p2 ...)` arm into individual tagged clauses so `t`/`else` inside `or` stays literal.
def xal_match_expand_or_tagged_rev(ralts, rest_cl, rest):
    if (ralts is None):
        return rest
    else:
        return xal_match_expand_or_tagged_rev(tail(ralts), rest_cl, cons([cons(head(ralts), rest_cl), True], rest))

# Expands reversed `(or ...)` pattern alternatives into separate clauses sharing the same guard and body.
def xal_match_expand_or_clauses_rev(ralts, rest_cl, rest):
    if (ralts is None):
        return rest
    else:
        return xal_match_expand_or_clauses_rev(tail(ralts), rest_cl, cons(cons(head(ralts), rest_cl), rest))

# Flattens nested top-level `(or ...)` alternatives in order, as the runtime does: `(or (or a b) c)` = `(or a b c)`.
def xal_or_pat_flat_alts(pats, acc):
    if (pats is None):
        return reverse(acc)
    elif (pairp(head(pats)) and
        al_truthy(xal_proper_list_p(head(pats))) and
        al_truthy(xaln_tag_p(head(pats), sym("or")))):
        return xal_or_pat_flat_alts(tail(pats), xal_rev_append(xal_or_pat_flat_alts(cdar(pats), None), acc))
    else:
        return xal_or_pat_flat_alts(tail(pats), cons(head(pats), acc))

# One masked 32-bit FNV-1a mixing step; the mask keeps every intermediate inside the 61-bit fixnum range.
def xal_digest_step(h, b, p):
    return (al_wrap(((h ^ b) * p)) & 4294967295)

# Folds every byte of `s` into four independent 32-bit lanes (distinct primes) so unrelated emitted text
# practically never shares a digest.
def xal_digest_bytes(s, i, n, h0, h1, h2, h3):
    if (i >= n):
        return [h0, h1, h2, h3]
    else:
        b = al_at(s, i)
        return xal_digest_bytes(s, al_wrap((i + 1)), n, xal_digest_step(h0, b, 16777619), xal_digest_step(h1, b, 16777639), xal_digest_step(h2, b, 16777213), xal_digest_step(h3, b, 16777259))

# Digests one match arm's condition, body and fallthrough text into a short decimal tag; the three byte lengths
# are carried in the tag so no other fragment triple can re-associate into the same digest input.
def xal_arm_digest(cstr, bstr, rstr):
    h0 = xal_digest_bytes(cstr, 0, al_len(cstr), 2166136261, 2166136287, 2166136243, 2166136301)
    h1 = xal_digest_bytes(bstr, 0, al_len(bstr), al_at(h0, 0), al_at(h0, 1), al_at(h0, 2), al_at(h0, 3))
    h2 = xal_digest_bytes(rstr, 0, al_len(rstr), al_at(h1, 0), al_at(h1, 1), al_at(h1, 2), al_at(h1, 3))
    return (str(al_len(cstr)) + "-" + str(al_len(bstr)) + "-" + str(al_len(rstr)) + "-" + str(al_at(h2, 0)) + "-" + str(al_at(h2, 1)) + "-" + str(al_at(h2, 2)) + "-" + str(al_at(h2, 3)))

# Builds one Lean `match` arm test: a decided pattern result picks the arm body or the fallthrough outright, while an
# undecidable (`none`) result keeps BOTH branches live behind the model-dependent `aUnmodelled` marker. Collapsing the
# `none` case to the marker alone would discard every free variable of the arm body, guard and fallthrough, letting
# the kernel prove unrelated calls equal. `dstr` is the fallthrough text folded into the digest (the emitted `rstr`
# may be a thunk call), so arms differing only in body or fallthrough never share one opaque condition.
def xal_match_pat_test_as(cstr, bstr, dstr, rstr):
    return ("(if aTruth (aPatTake " + cstr + " (aUnmodelled \"match:" + xal_arm_digest(cstr, bstr, dstr) + "\" __xal_m)) then " + bstr + " else " + rstr + ")")

# Emits an arm test whose fallthrough text is also the digested fallthrough.
def xal_match_pat_test(cstr, bstr, rstr):
    return xal_match_pat_test_as(cstr, bstr, rstr, rstr)

# Lowers the alternatives of a guarded `(or ...)` clause (F2): a failed pattern tries the next alternative, but the
# guard runs once, for the first matching alternative, and on failure calls `__xal_ofall` (the clauses after the
# whole `or` clause) exactly like the runtime, instead of retrying the guard on later alternatives.
def xal_emit_or_guard_alts(alts, guard, body, nf, int_vars, tenv, bvars):
    if (alts is None):
        return "__xal_ofall ()"
    else:
        pat = head(alts)
        vmap = xal_tenv_vmap(tenv)
        smap = xal_tenv_smap(tenv)
        is_wild = al_eq(pat, sym("_"))
        conds = (None if al_truthy(is_wild) else reverse(xal_aval_pat_conds(pat, "__xal_m", vmap, smap, None)))
        bres = (
            cons(None, None)
            if al_truthy(is_wild)
            else xal_aval_pat_binds(pat, "__xal_m", vmap, smap, None, None)
        )
        new_bvs = xal_append_fast(tail(bres), bvars)
        iv2 = xal_remove_syms(tail(bres), int_vars)
        arm = xal_aval_wrap_binds_rev(head(bres), ("(if aTruth " + xal_emit_expr(guard, nf, iv2, tenv, new_bvs) + " then " + xal_emit_progn(body, nf, iv2, tenv, new_bvs) + " else __xal_ofall ())"))
        if (conds is None):
            return arm
        else:
            cstr = xal_aval_join_pat_conds(conds)
            rstr = xal_emit_or_guard_alts(tail(alts), guard, body, nf, int_vars, tenv, bvars)
            return xal_match_pat_test(cstr, arm, rstr)

# Distributes nested `(or ...)` patterns inside constructor arguments into flat alternatives (bounded by `cap`).
def xal_dist_pat_or(pat, cap):
    if (cap <= 0):
        return [pat]
    elif (pairp(pat) and al_truthy(xal_proper_list_p(pat)) and al_eq(head(pat), sym("or"))):
        return xal_dist_pat_or_alts(tail(pat), cap, None)
    elif (pairp(pat) and
        al_truthy(xal_proper_list_p(pat)) and
        symbolp(head(pat)) and
        (not al_eq(head(pat), sym("quote"))) and
        (not al_eq(head(pat), sym("__xa_vec_lit")))):
        arg_lists = xal_dist_pat_args(tail(pat), cap)
        return xal_wrap_ctor_arg_lists(head(pat), arg_lists, None)
    else:
        return [pat]

# Flattens alternatives of an `(or ...)` pattern during nested-`or` distribution.
def xal_dist_pat_or_alts(alts, cap, acc):
    if ((alts is None) or (cap <= 0)):
        return reverse(acc)
    else:
        xs = xal_dist_pat_or(head(alts), cap)
        n = xal_proper_list_len(xs)
        return xal_dist_pat_or_alts(tail(alts), al_wrap((cap - n)), xal_rev_append(xs, acc))

# Cartesian-expands constructor argument lists containing nested `(or ...)` patterns up to `cap`.
def xal_dist_pat_args(args, cap):
    if (args is None):
        return [None]
    else:
        heads = xal_dist_pat_or(head(args), cap)
        tails = xal_dist_pat_args(tail(args), cap)
        return xal_cart_cons_pats(heads, tails, cap, None)

# Prepends each head pattern onto every tail pattern list up to `cap` total rows.
def xal_cart_cons_pats(heads, tails, cap, acc):
    if ((heads is None) or (cap <= 0)):
        return reverse(acc)
    else:
        row = xal_cons_each_tail(head(heads), tails, cap, None)
        n = xal_proper_list_len(row)
        return xal_cart_cons_pats(tail(heads), tails, al_wrap((cap - n)), xal_rev_append(row, acc))

# Prepends one head pattern onto each tail list up to `cap` entries.
def xal_cons_each_tail(h, tails, cap, acc):
    if ((tails is None) or (cap <= 0)):
        return reverse(acc)
    else:
        return xal_cons_each_tail(h, tail(tails), al_wrap((cap - 1)), cons(cons(h, head(tails)), acc))

# Wraps each distributed constructor argument list back with its constructor head symbol.
def xal_wrap_ctor_arg_lists(hd, arg_lists, acc):
    if (arg_lists is None):
        return reverse(acc)
    else:
        return xal_wrap_ctor_arg_lists(hd, tail(arg_lists), cons(cons(hd, head(arg_lists)), acc))

# Computes an O(arm)-time Merkle-chained arm digest committing to `cstr`, `bstr`, `rem-len`, and the
# 128-bit running digest `rh` of the entire remaining fallthrough chain.
# local
def xal_arm_digest_merkle(cstr: str, bstr: str, rem_len: int, rh) -> str:
    rsig = (str(rem_len) + "-" + str(al_at(rh, 0)) + "-" + str(al_at(rh, 1)) + "-" + str(al_at(rh, 2)) + "-" + str(al_at(rh, 3)))
    h0 = xal_digest_bytes(cstr, 0, al_len(cstr), 2166136261, 2166136287, 2166136243, 2166136301)
    h1 = xal_digest_bytes(bstr, 0, al_len(bstr), al_at(h0, 0), al_at(h0, 1), al_at(h0, 2), al_at(h0, 3))
    h2 = xal_digest_bytes(rsig, 0, al_len(rsig), al_at(h1, 0), al_at(h1, 1), al_at(h1, 2), al_at(h1, 3))
    return (str(al_len(cstr)) + "-" + str(al_len(bstr)) + "-" + str(rem_len) + "-" + str(al_at(h2, 0)) + "-" + str(al_at(h2, 1)) + "-" + str(al_at(h2, 2)) + "-" + str(al_at(h2, 3)))

# Tail-recursively folds <= 64 collected match frames with exact full-fallthrough FNV-1a arm digests.
# local
def xal_emit_match_fold_exact(frames, acc: str) -> str:
    if (frames is None):
        return acc
    else:
        fr = head(frames)
        kind = al_at(fr, 0)
        a = al_at(fr, 1)
        b = al_at(fr, 2)
        nxt = (xal_match_pat_test(a, b, acc) if al_eq(kind, sym("plain")) else (("(let __xal_ofall := fun (_ : Unit) => " + acc + "; " + a + ")") if al_eq(kind, sym("or-guard")) else (("(let __xal_fall := fun (_ : Unit) => " + acc + "; " + b + ")") if (a is None) else ("(let __xal_fall := fun (_ : Unit) => " + acc + "; " + xal_match_pat_test_as(a, b, acc, "__xal_fall ()") + ")"))))
        return xal_emit_match_fold_exact(tail(frames), nxt)

# Tail-recursively folds > 64 collected match frames in O(N) time using Merkle-chained digests and one `bytes-concat`.
# local
def xal_emit_match_fold_fast(frames, base: str, rem_len: int, rh, pfxs, rev_sfxs) -> str:
    if (frames is None):
        return bytes_concat(xal_rev_append(reverse(pfxs), cons(base, reverse(rev_sfxs))))
    else:
        fr = head(frames)
        kind = al_at(fr, 0)
        a = al_at(fr, 1)
        b = al_at(fr, 2)
        ps = ((
            lambda tag:
                cons(
                    ("(if aTruth (aPatTake " + a + " (aUnmodelled \"match:" + tag + "\" __xal_m)) then " + b + " else "),
                    ")"
                )
        )(xal_arm_digest_merkle(a, b, rem_len, rh)) if al_eq(kind, sym("plain")) else (cons("(let __xal_ofall := fun (_ : Unit) => ", ("; " + a + ")")) if al_eq(kind, sym("or-guard")) else (cons("(let __xal_fall := fun (_ : Unit) => ", ("; " + b + ")")) if (a is None) else (
            lambda tag:
                cons(
                    "(let __xal_fall := fun (_ : Unit) => ",
                    ("; (if aTruth (aPatTake " + a + " (aUnmodelled \"match:" + tag + "\" __xal_m)) then " + b + " else __xal_fall ()))")
                )
        )(xal_arm_digest_merkle(a, b, rem_len, rh)))))
        pfx = head(ps)
        sfx = tail(ps)
        nlen = al_wrap((rem_len + al_wrap((al_len(pfx) + al_len(sfx)))))
        h1 = xal_digest_bytes(pfx, 0, al_len(pfx), al_at(rh, 0), al_at(rh, 1), al_at(rh, 2), al_at(rh, 3))
        h2 = xal_digest_bytes(sfx, 0, al_len(sfx), al_at(h1, 0), al_at(h1, 1), al_at(h1, 2), al_at(h1, 3))
        return xal_emit_match_fold_fast(tail(frames), base, nlen, h2, cons(pfx, pfxs), cons(sfx, rev_sfxs))

# Selects exact FNV-1a folding for <= 64 arms and O(N) Merkle-chained folding for wide matches.
# local
def xal_emit_match_finish(frames, n_fr: int, base: str) -> str:
    if (n_fr <= 64):
        return xal_emit_match_fold_exact(frames, base)
    else:
        bh = xal_digest_bytes(base, 0, al_len(base), 2166136261, 2166136287, 2166136243, 2166136301)
        return xal_emit_match_fold_fast(frames, base, al_len(base), bh, None, None)

# Tail-recursively collects compiled match arm frames in O(1) stack before folding onto the fallthrough base.
# local
def xal_emit_match_collect(clauses, nf, int_vars, tenv, bvars, is_adt, n_fr: int, frames) -> str:
    if (clauses is None):
        return xal_emit_match_finish(frames, n_fr, "AVal.nil")
    else:
        item = head(clauses)
        cl = (al_at(item, 0) if vecp(item) else item)
        from_or = (al_at(item, 1) if vecp(item) else None)
        sr = xal_split_match_clause(cl)
        if (al_at(sr, 0) is None):
            return xal_emit_match_collect(tail(clauses), nf, int_vars, tenv, bvars, is_adt, n_fr, frames)
        elif al_truthy(xal_t18a_clause_p(sr)):
            if al_eq(al_at(sr, 1), sym("__xt18a_end")):
                return xal_emit_match_finish(frames, n_fr, "(AVal.err \"Match failure\")")
            else:
                pr = xal_t18a_prep_clause(sr, nf, int_vars, tenv, bvars)
                return xal_emit_match_collect(tail(clauses), nf, int_vars, tenv, bvars, is_adt, al_wrap((n_fr + 1)), cons([sym("guard"), head(pr), tail(pr)], frames))
        else:
            pat = al_at(sr, 1)
            hasg = al_at(sr, 2)
            guard = al_at(sr, 3)
            body0 = al_at(sr, 4)
            body = ([None] if (body0 is None) else body0)
            top_or = (
                (xaln_tag_p(pat, sym("or")) if al_truthy(xal_proper_list_p(pat)) else None)
                if pairp(pat)
                else None
            )
            nested_or = (xal_pat_has_or_p(pat) if (not al_truthy(top_or)) else None)
            if (al_truthy(top_or) or al_truthy(nested_or)):
                alts = (tail(pat) if al_truthy(top_or) else xal_dist_pat_or(pat, 64))
                if (alts is None):
                    return xal_emit_match_collect(tail(clauses), nf, int_vars, tenv, bvars, is_adt, n_fr, frames)
                elif al_truthy(hasg):
                    ob = xal_emit_or_guard_alts(xal_or_pat_flat_alts(alts, None), guard, body, nf, int_vars, tenv, bvars)
                    return xal_emit_match_collect(tail(clauses), nf, int_vars, tenv, bvars, is_adt, al_wrap((n_fr + 1)), cons([sym("or-guard"), ob, ""], frames))
                else:
                    return xal_emit_match_collect(xal_match_expand_or_tagged_rev(reverse(alts), tail(cl), tail(clauses)), nf, int_vars, tenv, bvars, is_adt, n_fr, frames)
            else:
                vmap = xal_tenv_vmap(tenv)
                smap = xal_tenv_smap(tenv)
                is_wild = (
                    True
                    if al_eq(pat, sym("_"))
                    else ((is_adt if al_eq(pat, True) else None) if (not al_truthy(from_or)) else None)
                )
                conds = (None if al_truthy(is_wild) else reverse(xal_aval_pat_conds(pat, "__xal_m", vmap, smap, None)))
                bres = (
                    cons(None, None)
                    if al_truthy(is_wild)
                    else xal_aval_pat_binds(pat, "__xal_m", vmap, smap, None, None)
                )
                rbnds = head(bres)
                new_bvs = xal_append_fast(tail(bres), bvars)
                iv2 = xal_remove_syms(tail(bres), int_vars)
                raw_bstr = xal_emit_progn(body, nf, iv2, tenv, new_bvs)
                if al_truthy(hasg):
                    gstr = xal_emit_expr(guard, nf, iv2, tenv, new_bvs)
                    gbody = xal_aval_wrap_binds_rev(rbnds, ("(if aTruth " + gstr + " then " + raw_bstr + " else __xal_fall ())"))
                    cstr = (None if (conds is None) else xal_aval_join_pat_conds(conds))
                    return xal_emit_match_collect(tail(clauses), nf, int_vars, tenv, bvars, is_adt, al_wrap((n_fr + 1)), cons([sym("guard"), cstr, gbody], frames))
                else:
                    bstr = xal_aval_wrap_binds_rev(rbnds, raw_bstr)
                    if (conds is None):
                        return xal_emit_match_finish(frames, n_fr, bstr)
                    else:
                        return xal_emit_match_collect(tail(clauses), nf, int_vars, tenv, bvars, is_adt, al_wrap((n_fr + 1)), cons([sym("plain"), xal_aval_join_pat_conds(conds), bstr], frames))

# Compiles `match` clauses (including `:when` guards and `or` patterns) into Lean conditionals with fallthrough thunks.
def xal_emit_match_clauses(clauses, nf, int_vars, tenv, bvars, is_adt):
    return xal_emit_match_collect(clauses, nf, int_vars, tenv, bvars, is_adt, 0, None)

# Translates a `match` form into Lean, propagating `AVal.err` scrutinees before testing pattern arms.
def xal_emit_match(scrut, clauses, nf, int_vars, tenv, bvars):
    is_adt = xal_match_has_adt_p(clauses, xal_tenv_vmap(tenv))
    return ("(let __xal_m := " + xal_emit_expr(scrut, nf, int_vars, tenv, bvars) + "; if aIsErr __xal_m then __xal_m else " + xal_emit_match_clauses(xal_tag_match_clauses(clauses, None, None), nf, int_vars, tenv, bvars, is_adt) + ")")

# Removes every occurrence of a shadowed symbol from a variable list (such as `int-vars`).
def xal_remove_sym(sym_2, xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xal_remove_sym(sym_2, tail(xs), (acc if al_truthy(xaln_tag_p(xs, sym_2)) else cons(head(xs), acc)))

# Removes a list of newly bound symbols from an outer variable list to preserve lexical shadowing.
def xal_remove_syms(syms, xs):
    if ((syms is None) or (xs is None)):
        return xs
    else:
        return xal_remove_syms(tail(syms), xal_remove_sym(head(syms), xs, None))

# Emits sequential `let*` bindings as nested Lean `let` expressions while tracking shadowed vars.
def xal_emit_let_star(binds, body, nf, int_vars, tenv, bvars):
    if (binds is None):
        return xal_emit_progn(body, nf, int_vars, tenv, bvars)
    else:
        b = head(binds)
        vsym = xal_let_lhs_sym(head(b))
        vname = xal_lean_var(vsym)
        vexpr = xal_emit_expr(head(tail(b)), nf, int_vars, tenv, bvars)
        iv2 = xal_remove_sym(vsym, int_vars, None)
        return ("(let " + vname + " := " + vexpr + "; " + xal_emit_let_star(tail(binds), body, nf, iv2, tenv, cons(vsym, bvars)) + ")")

# Collects encoded Lean local parameter names for a parallel `let` binding header.
def xal_let_param_names(binds, acc):
    if (binds is None):
        return reverse(acc)
    else:
        return xal_let_param_names(tail(binds), cons(xal_lean_var(xal_let_lhs_sym(head(head(binds)))), acc))

# Emits all parallel `let` initializer expressions under the outer lexical environment.
def xal_let_val_exprs(binds, nf, int_vars, tenv, bvars, acc):
    if (binds is None):
        return reverse(acc)
    else:
        return xal_let_val_exprs(tail(binds), nf, int_vars, tenv, bvars, cons(xal_emit_expr(head(tail(head(binds))), nf, int_vars, tenv, bvars), acc))

# Translates parallel `let`/`par-let` as an immediately applied Lean lambda so bindings do not see each other.
def xal_emit_let(binds, body, nf, int_vars, tenv, bvars):
    if (binds is None):
        return xal_emit_progn(body, nf, int_vars, tenv, bvars)
    elif (tail(binds) is None):
        return xal_emit_let_star(binds, body, nf, int_vars, tenv, bvars)
    else:
        pnames = xal_let_param_names(binds, None)
        vexprs = xal_let_val_exprs(binds, nf, int_vars, tenv, bvars, None)
        bns = xal_bind_names(binds, None)
        bvars2 = xal_append_fast(bns, bvars)
        iv2 = xal_remove_syms(bns, int_vars)
        bstr = xal_emit_progn(body, nf, iv2, tenv, bvars2)
        return ("((fun " + xal_join(pnames, " ") + " => " + bstr + ") " + xal_join(vexprs, " ") + ")")

# Emits `__xal_mvN` temporary `let` bindings for each produced value of a `mv-let`/`bind` form.
def xal_emit_mv_tmp_binds(es, idx, acc):
    if (es is None):
        return reverse(acc)
    else:
        return xal_emit_mv_tmp_binds(tail(es), al_wrap((idx + 1)), cons(("let __xal_mv" + str(idx) + " := " + head(es) + "; "), acc))

# Runtime semantics (observed): the first variable gets the producer's first value, the remaining
# variables get the remaining values of a literal (values ...) producer or nil; a producer that is not a
# (values ...) form yields exactly one value.  Extra values are ignored, missing ones are nil.
def xal_emit_mv_vars(vars, idx, nvals, bstr):
    if (vars is None):
        return bstr
    else:
        v = xal_lean_var(head(vars))
        return ("(let " + v + " := " + (("__xal_mv" + str(idx)) if (idx < nvals) else "AVal.nil") + "; " + xal_emit_mv_vars(tail(vars), al_wrap((idx + 1)), nvals, bstr) + ")")

# Collects Lean `aIsDataTag` disjunct strings for every variant of an ADT declaration.
def xal_aval_data_tag_preds(tname, vs, acc):
    if (vs is None):
        return reverse(acc)
    else:
        v = head(vs)
        tag = xal_data_tag(tname, al_at(v, 0))
        return xal_aval_data_tag_preds(tname, tail(vs), cons(("aIsDataTag " + xal_lean_str(tag) + " __xal_v"), acc))

# Maps one union member type to a total `AVal -> Bool` Lean guard predicate, using model-dependent predicates for unmodeled tags.
def xal_aval_union_member_pred(m, tenv):
    smap = xal_tenv_smap(tenv)
    dmap = xal_tenv_dmap(tenv)
    tps = (al_at(tenv, 4) if ((not (tenv is None)) and (al_len(tenv) >= 5)) else None)
    if (m is None):
        return "(fun __xal_v => match __xal_v with | AVal.nil => true | _ => false)"
    elif symbolp(m):
        if ((not (tps is None)) and (not (member(m, tps) is None))):
            return "(fun _ => true)"
        else:
            s = xal_unbang_type_str(m)
            if (al_equal(s, "any") or al_equal(s, "val")):
                return "(fun _ => true)"
            elif (al_equal(s, "bool") or al_equal(s, "boolean")):
                return "aIsBoolMember"
            elif al_equal(s, "pid"):
                return "aIsPid"
            elif (al_equal(s, "fn") or al_equal(s, "function") or al_equal(s, "slice") or al_equal(s, "future")):
                return ("(aIsUnmodelledTag " + xal_lean_str(s) + ")")
            else:
                p = xal_aval_type_pred_fn(m, tenv)
                if (p is None):
                    return "(aIsUnmodelledTag \"unknown\")"
                else:
                    return p
    elif (pairp(m) and al_truthy(xal_proper_list_p(m)) and symbolp(head(m))):
        args = tail(m)
        s = xal_unbang_type_str(head(m))
        if al_equal(s, "pid"):
            return "aIsPid"
        elif al_equal(s, "?"):
            return ("(aIsOpt " + xal_aval_union_member_pred(head(args), tenv) + ")")
        elif al_equal(s, "or"):
            return ("(aIsUnion [" + xal_join(xal_aval_union_preds(args, tenv, None), ", ") + "])")
        elif (al_equal(s, "fn") or al_equal(s, "function") or al_equal(s, "future") or al_equal(s, "values")):
            return ("(aIsUnmodelledTag " + xal_lean_str(s) + ")")
        elif al_equal(s, "struct"):
            nm = (head(args) if pairp(args) else None)
            if (symbolp(nm) and
                (((not (smap is None)) and (nm in smap)) or ((not (dmap is None)) and (nm in dmap)))):
                return xal_aval_union_member_pred(nm, tenv)
            else:
                return "(aIsUnmodelledTag \"unknown\")"
        else:
            p = xal_aval_type_pred_fn(m, tenv)
            if (p is None):
                return "(aIsUnmodelledTag \"unknown\")"
            else:
                return p
    else:
        return "(aIsUnmodelledTag \"unknown\")"

# Maps a list of union member types to Lean `AVal -> Bool` predicate expressions for `aIsUnion`.
def xal_aval_union_preds(ms, tenv, acc):
    if (ms is None):
        return reverse(acc)
    else:
        return xal_aval_union_preds(tail(ms), tenv, cons(xal_aval_union_member_pred(head(ms), tenv), acc))

# Maps an Alien type expression to its Lean `AVal -> Bool` runtime guard predicate (nil when no runtime check exists).
def xal_aval_type_pred_fn(ty, tenv):
    smap = xal_tenv_smap(tenv)
    dmap = xal_tenv_dmap(tenv)
    tps = (al_at(tenv, 4) if ((not (tenv is None)) and (al_len(tenv) >= 5)) else None)
    if (ty is None):
        return None
    elif (not (xal_t12_symlit_name(ty) is None)):
        return ("(fun __xal_v => decide (__xal_v = AVal.sym " + xal_lean_str(xal_t12_symlit_name(ty)) + "))")
    elif symbolp(ty):
        if ((not (tps is None)) and (not (member(ty, tps) is None))):
            return None
        else:
            s = xal_unbang_type_str(ty)
            if ((al_equal(s, "num") or al_equal(s, "number")) and (not (smap is None)) and (ty in smap)):
                return xal_struct_guard_pred(ty, smap.get(ty))
            elif ((al_equal(s, "num") or al_equal(s, "number")) and (not (dmap is None)) and (ty in dmap)):
                disjs = xal_aval_data_tag_preds(ty, al_at(dmap.get(ty), 1), None)
                if (disjs is None):
                    return "(fun _ => false)"
                else:
                    return ("(fun __xal_v => " + xal_join(disjs, " || ") + ")")
            elif (al_equal(s, "i64") or al_equal(s, "fixnum")):
                return "aIn61"
            elif al_truthy(xal_t15_rec_sym_ok_p(s)):
                return ("aIsRec_" + al_sub(s, 10, al_len(s)))
            elif (al_equal(s, "int") or al_equal(s, "integer")):
                return "aIsInt"
            elif (al_equal(s, "num") or al_equal(s, "number")):
                return "aIsNum"
            elif (al_equal(s, "f64") or al_equal(s, "float")):
                return "aIsFloat"
            elif (al_equal(s, "str") or al_equal(s, "string")):
                return "aIsStr"
            elif (al_equal(s, "sym") or al_equal(s, "symbol")):
                return "aIsSym"
            elif (al_equal(s, "bool") or al_equal(s, "boolean") or al_equal(s, "any") or al_equal(s, "val")):
                return None
            elif al_equal(s, "pid"):
                return "aIsPid"
            elif al_equal(s, "pair"):
                return "aIsPair"
            elif al_equal(s, "list"):
                return "aIsList"
            elif (al_equal(s, "vec") or al_equal(s, "vector")):
                return "aIsVec"
            elif al_equal(s, "pvec"):
                return "aIsPvec"
            elif al_equal(s, "map"):
                return "aIsMap"
            elif al_equal(s, "i64-vec"):
                return "aIsI64Vec"
            elif al_equal(s, "f64-vec"):
                return "aIsF64Vec"
            elif al_equal(s, "f32-vec"):
                return "aIsF32Vec"
            elif al_equal(s, "i32-vec"):
                return "aIsI32Vec"
            elif al_equal(s, "u8-vec"):
                return "aIsU8Vec"
            elif al_equal(s, "strbuf"):
                return "aIsStrbuf"
            elif ((not (smap is None)) and (ty in smap)):
                return xal_struct_guard_pred(ty, smap.get(ty))
            elif ((not (dmap is None)) and (ty in dmap)):
                disjs = xal_aval_data_tag_preds(ty, al_at(dmap.get(ty), 1), None)
                if (disjs is None):
                    return "(fun _ => false)"
                else:
                    return ("(fun __xal_v => " + xal_join(disjs, " || ") + ")")
            else:
                return None
    elif (pairp(ty) and al_truthy(xal_proper_list_p(ty)) and symbolp(head(ty))):
        hd = head(ty)
        args = tail(ty)
        s = xal_unbang_type_str(head(ty))
        if al_truthy(xal_t18_ctr_type_p(ty)):
            return xal_t18_ctr_aval_pred(ty)
        elif al_equal(s, "?"):
            ip = xal_aval_type_pred_fn(head(args), tenv)
            if (ip is None):
                return None
            else:
                return ("(aIsOpt " + ip + ")")
        elif al_equal(s, "pid"):
            return "aIsPid"
        elif al_equal(s, "or"):
            return ("(aIsUnion [" + xal_join(xal_aval_union_preds(args, tenv, None), ", ") + "])")
        elif al_equal(s, "tuple"):
            return ("(aIsTuple " + str(xal_proper_list_len(args)) + ")")
        elif al_equal(s, "list"):
            return "aIsList"
        elif al_equal(s, "pair"):
            return "aIsPair"
        elif al_equal(s, "vec"):
            if (al_num_eq(xal_proper_list_len(args), 2) and al_truthy(xal_vec_len_lit_p(head(tail(args))))):
                return ("(aIsVecLen " + str(head(tail(args))) + ")")
            else:
                return "aIsVec"
        elif al_equal(s, "vector"):
            return "aIsVec"
        elif al_equal(s, "i64-vec"):
            if (al_num_eq(xal_proper_list_len(args), 1) and al_truthy(xal_vec_len_lit_p(head(args)))):
                return ("(aIsI64VecLen " + str(head(args)) + ")")
            else:
                return "aIsI64Vec"
        elif al_equal(s, "i32-vec"):
            if (al_num_eq(xal_proper_list_len(args), 1) and al_truthy(xal_vec_len_lit_p(head(args)))):
                return ("(aIsI32VecLen " + str(head(args)) + ")")
            else:
                return "aIsI32Vec"
        elif al_equal(s, "u8-vec"):
            if (al_num_eq(xal_proper_list_len(args), 1) and al_truthy(xal_vec_len_lit_p(head(args)))):
                return ("(aIsU8VecLen " + str(head(args)) + ")")
            else:
                return "aIsU8Vec"
        elif al_equal(s, "f64-vec"):
            if (al_num_eq(xal_proper_list_len(args), 1) and al_truthy(xal_vec_len_lit_p(head(args)))):
                return ("(aIsF64VecLen " + str(head(args)) + ")")
            else:
                return "aIsF64Vec"
        elif al_equal(s, "f32-vec"):
            if (al_num_eq(xal_proper_list_len(args), 1) and al_truthy(xal_vec_len_lit_p(head(args)))):
                return ("(aIsF32VecLen " + str(head(args)) + ")")
            else:
                return "aIsF32Vec"
        elif al_equal(s, "pvec"):
            return "aIsPvec"
        elif al_equal(s, "map"):
            return "aIsMap"
        elif al_equal(s, "struct"):
            nm = (head(args) if pairp(args) else None)
            if (symbolp(nm) and
                (((not (smap is None)) and (nm in smap)) or ((not (dmap is None)) and (nm in dmap)))):
                return xal_aval_type_pred_fn(nm, tenv)
            else:
                return None
        elif ((not (smap is None)) and (hd in smap)):
            return xal_struct_guard_pred(hd, smap.get(hd))
        elif ((not (dmap is None)) and (hd in dmap)):
            disjs = xal_aval_data_tag_preds(hd, al_at(dmap.get(hd), 1), None)
            if (disjs is None):
                return "(fun _ => false)"
            else:
                return ("(fun __xal_v => " + xal_join(disjs, " || ") + ")")
        else:
            return "(fun _ => false)"
    else:
        return "(fun _ => false)"

# Wraps `body-expr` with an AOT-faithful runtime type guard on `val-expr` for type `ty`, using `aGuard` for
# bare `i64` (preserving `"i64-range"`), `aGuardUnion` for unions, `aGuardTy` for boolean/pid/struct/ADT/tuple checks,
# and model-dependent `aGuardUnmodelled` for unmodeled runtime tags.
def xal_aval_wrap_val_guard(ty, val_expr, body_expr, tenv, allow_big):
    smap = xal_tenv_smap(tenv)
    dmap = xal_tenv_dmap(tenv)
    tps = (al_at(tenv, 4) if ((not (tenv is None)) and (al_len(tenv) >= 5)) else None)
    u = xal_unwrap_opt_type(ty, None)
    is_opt = head(u)
    raw = tail(u)
    inner = xal_unwrap_struct_type((head(tail(raw)) if al_truthy(xal_t14_ref_type_p(raw)) else raw), tenv)
    unm_fn = ("aGuardOptUnmodelled" if al_truthy(is_opt) else "aGuardUnmodelled")
    if (inner is None):
        return body_expr
    elif symbolp(inner):
        if ((not (tps is None)) and (not (member(inner, tps) is None))):
            return body_expr
        else:
            s = xal_unbang_type_str(inner)
            if (al_equal(s, "i64") or al_equal(s, "fixnum")):
                if al_truthy(is_opt):
                    return ("(aGuardTy (aIsOpt aIn61 " + val_expr + ") " + val_expr + " " + body_expr + ")")
                else:
                    return ("(aGuard (" + ("aIn64" if al_truthy(allow_big) else "aIn61") + " " + val_expr + ") " + body_expr + ")")
            elif (al_equal(s, "bool") or al_equal(s, "boolean") or al_equal(s, "any") or al_equal(s, "val")):
                return body_expr
            elif (al_equal(s, "fn") or al_equal(s, "function") or al_equal(s, "slice") or al_equal(s, "future")):
                return ("(" + unm_fn + " " + xal_lean_str(("guard-" + s)) + " " + val_expr + " " + body_expr + ")")
            else:
                p = xal_aval_type_pred_fn(inner, tenv)
                if (p is None):
                    return ("(" + unm_fn + " \"guard-unknown\" " + val_expr + " " + body_expr + ")")
                elif al_truthy(is_opt):
                    return ("(aGuardTy (aIsOpt " + p + " " + val_expr + ") " + val_expr + " " + body_expr + ")")
                else:
                    return ("(aGuardTy (" + p + " " + val_expr + ") " + val_expr + " " + body_expr + ")")
    elif (pairp(inner) and al_truthy(xal_proper_list_p(inner)) and symbolp(head(inner))):
        hd = head(inner)
        args = tail(inner)
        s = xal_unbang_type_str(head(inner))
        if al_truthy(xal_t18_ctr_type_p(inner)):
            p = xal_t18_ctr_aval_pred(inner)
            if al_truthy(is_opt):
                return ("(aGuardTy (aIsOpt " + p + " " + val_expr + ") " + val_expr + " " + body_expr + ")")
            else:
                return ("(aGuardTy (" + p + " " + val_expr + ") " + val_expr + " " + body_expr + ")")
        elif (not (xal_t12_symlit_name(inner) is None)):
            p = xal_aval_type_pred_fn(inner, tenv)
            if al_truthy(is_opt):
                return ("(aGuardTy (aIsOpt " + p + " " + val_expr + ") " + val_expr + " " + body_expr + ")")
            else:
                return ("(aGuardTy (" + p + " " + val_expr + ") " + val_expr + " " + body_expr + ")")
        elif (al_equal(s, "values") or al_equal(s, "struct")):
            return body_expr
        elif al_equal(s, "pid"):
            if al_truthy(is_opt):
                return ("(aGuardTy (aIsOpt aIsPid " + val_expr + ") " + val_expr + " " + body_expr + ")")
            else:
                return ("(aGuardTy (aIsPid " + val_expr + ") " + val_expr + " " + body_expr + ")")
        elif al_equal(s, "or"):
            p = xal_aval_type_pred_fn(inner, tenv)
            if al_truthy(is_opt):
                return ("(aGuardUnion (aIsOpt " + p + " " + val_expr + ") " + val_expr + " " + body_expr + ")")
            else:
                return ("(aGuardUnion (" + p + " " + val_expr + ") " + val_expr + " " + body_expr + ")")
        elif al_equal(s, "tuple"):
            n = xal_proper_list_len(args)
            if al_truthy(is_opt):
                return ("(aGuardTy (aIsOpt (aIsTuple " + str(n) + ") " + val_expr + ") " + val_expr + " " + body_expr + ")")
            else:
                return ("(aGuardTy (aIsTuple " + str(n) + " " + val_expr + ") " + val_expr + " " + body_expr + ")")
        elif (al_equal(s, "fn") or al_equal(s, "function") or al_equal(s, "future")):
            return ("(" + unm_fn + " " + xal_lean_str(("guard-" + s)) + " " + val_expr + " " + body_expr + ")")
        elif (al_equal(s, "list") or
            al_equal(s, "pair") or
            al_equal(s, "vec") or
            al_equal(s, "vector") or
            al_equal(s, "pvec") or
            al_equal(s, "map") or
            al_truthy(xal_packed_vec_base_p(s)) or
            ((not (smap is None)) and (hd in smap)) or
            ((not (dmap is None)) and (hd in dmap))):
            p = xal_aval_type_pred_fn(inner, tenv)
            if (p is None):
                return ("(" + unm_fn + " \"guard-unknown\" " + val_expr + " " + body_expr + ")")
            elif al_truthy(is_opt):
                return ("(aGuardTy (aIsOpt " + p + " " + val_expr + ") " + val_expr + " " + body_expr + ")")
            else:
                return ("(aGuardTy (" + p + " " + val_expr + ") " + val_expr + " " + body_expr + ")")
        else:
            return ("(" + unm_fn + " \"guard-unknown\" " + val_expr + " " + body_expr + ")")
    else:
        return ("(" + unm_fn + " \"guard-unknown\" " + val_expr + " " + body_expr + ")")

# Wraps `body-expr` with parameter or field runtime guards in order for parallel `(names, types)` lists.
def xal_aval_wrap_params_guards(names, types, body_expr, tenv, allow_big):
    if ((names is None) or (not pairp(types))):
        return body_expr
    else:
        inner = xal_aval_wrap_params_guards(tail(names), tail(types), body_expr, tenv, allow_big)
        return xal_aval_wrap_val_guard(head(types), head(names), inner, tenv, allow_big)

# Wraps a `def`, `lambda`, or struct getter return expression with an AOT-faithful single-evaluation runtime type guard (using `aRet61` for bare `i64`).
def xal_aval_wrap_ret_guard_def(ret_ty, bstr, tenv):
    if (ret_ty is None):
        return bstr
    elif al_truthy(xal_i64_type_p(ret_ty)):
        return ("(aRet61 " + bstr + ")")
    else:
        g = xal_aval_wrap_val_guard(ret_ty, "__xal_ret", "__xal_ret", tenv, None)
        if al_equal(g, "__xal_ret"):
            return bstr
        else:
            return ("(let __xal_ret := " + bstr + "; " + g + ")")

# Translates `mv-let`/`bind`, binding multiple values from a direct `(values ...)` producer with zero runtime guards (matching AOT).
def xal_emit_mv_let(vars, prod, body, nf, int_vars, tenv, bvars):
    vs = xal_mv_binder_syms(vars, None)
    lit_vals = (
        (xal_proper_list_p(prod) if al_truthy(xaln_tag_p(prod, sym("values"))) else None)
        if pairp(prod)
        else None
    )
    pes = (
        xal_emit_expr_list(tail(prod), nf, int_vars, tenv, bvars, None)
        if al_truthy(lit_vals)
        else [xal_emit_expr(prod, nf, int_vars, tenv, bvars)]
    )
    bvars2 = xal_append_fast(vs, bvars)
    iv2 = xal_remove_syms(vs, int_vars)
    bstr = xal_emit_progn(body, nf, iv2, tenv, bvars2)
    nvals = xal_proper_list_len(pes)
    return ("(" + xal_join(xal_emit_mv_tmp_binds(pes, 0, None), "") + xal_emit_mv_vars(vs, 0, nvals, bstr) + ")")

# Folds key-value pairs from a `(map k1 v1 ...)` literal into nested `aMapPut` calls over `aMapEmpty`.
def xal_emit_map_lit(es, acc):
    if (es is None):
        return acc
    elif (tail(es) is None):
        return acc
    else:
        return xal_emit_map_lit(tail(tail(es)), ("(aMapPut " + acc + " " + head(es) + " " + head(tail(es)) + ")"))

# Maps 1-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names.
def xal_builtin_unary(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("car")):
        return "aCar"
    elif al_equal(__xar_case_k, sym("cdr")):
        return "aCdr"
    elif al_equal(__xar_case_k, sym("cadr")):
        return "aCadr"
    elif al_equal(__xar_case_k, sym("cddr")):
        return "aCddr"
    elif al_equal(__xar_case_k, sym("caar")):
        return "aCaar"
    elif al_equal(__xar_case_k, sym("cdar")):
        return "aCdar"
    elif al_equal(__xar_case_k, sym("null")):
        return "aNull"
    elif al_equal(__xar_case_k, sym("not")):
        return "aNot"
    elif al_equal(__xar_case_k, sym("pairp")):
        return "aPairp"
    elif al_equal(__xar_case_k, sym("numberp")):
        return "aNumP"
    elif al_equal(__xar_case_k, sym("fixnump")):
        return "aIsFix61"
    elif al_equal(__xar_case_k, sym("symbolp")):
        return "aSymP"
    elif al_equal(__xar_case_k, sym("stringp")):
        return "aStrP"
    elif al_equal(__xar_case_k, sym("vecp")):
        return "aVecP"
    elif al_equal(__xar_case_k, sym("mapp")):
        return "aMapP"
    elif al_equal(__xar_case_k, sym("reverse")):
        return "aReverse"
    elif al_equal(__xar_case_k, sym("length")):
        return "aLength"
    elif al_equal(__xar_case_k, sym("vec-len")):
        return "aVecLen"
    elif al_equal(__xar_case_k, sym("vec-tail")):
        return "aVecTail"
    elif al_equal(__xar_case_k, sym("map-len")):
        return "aMapLen"
    elif al_equal(__xar_case_k, sym("len")):
        return "aLen"
    elif al_equal(__xar_case_k, sym("string-length")):
        return "aStrLen"
    elif al_equal(__xar_case_k, sym("symbol-to-string")):
        return "aSymToStr"
    elif al_equal(__xar_case_k, sym("string-to-symbol")):
        return "aStrToSym"
    elif al_equal(__xar_case_k, sym("sym")):
        return "aSym"
    elif al_equal(__xar_case_k, sym("number-to-string")):
        return "aNumToStr"
    elif al_equal(__xar_case_k, sym("str")):
        return "aStr"
    elif al_equal(__xar_case_k, sym("string-to-number")):
        return "aInt"
    elif al_equal(__xar_case_k, sym("int")):
        return "aInt"
    elif al_equal(__xar_case_k, sym("i64-vec-from-list")):
        return "aI64VecFromList"
    elif al_equal(__xar_case_k, sym("i64-vec-len")):
        return "aI64VecLen"
    elif al_equal(__xar_case_k, sym("i64-vec-sum")):
        return "aI64VecSum"
    elif al_equal(__xar_case_k, sym("i64-vecp")):
        return "aI64VecP"
    elif al_equal(__xar_case_k, sym("f64-vecp")):
        return "aF64VecP"
    elif al_equal(__xar_case_k, sym("f32-vec-from-list")):
        return "aF32VecFromList"
    elif al_equal(__xar_case_k, sym("f32-vec-len")):
        return "aF32VecLen"
    elif al_equal(__xar_case_k, sym("f32-vec-sum")):
        return "aF32VecSum"
    elif al_equal(__xar_case_k, sym("f32-vecp")):
        return "aF32VecP"
    elif al_equal(__xar_case_k, sym("i32-vec-from-list")):
        return "aI32VecFromList"
    elif al_equal(__xar_case_k, sym("i32-vec-len")):
        return "aI32VecLen"
    elif al_equal(__xar_case_k, sym("i32-vec-sum")):
        return "aI32VecSum"
    elif al_equal(__xar_case_k, sym("i32-vecp")):
        return "aI32VecP"
    elif al_equal(__xar_case_k, sym("u8-vec-from-list")):
        return "aU8VecFromList"
    elif al_equal(__xar_case_k, sym("u8-vec-len")):
        return "aU8VecLen"
    elif al_equal(__xar_case_k, sym("u8-vec-sum")):
        return "aU8VecSum"
    elif al_equal(__xar_case_k, sym("u8-vecp")):
        return "aU8VecP"
    else:
        return xal_bytes_builtin_unary(op)

# Maps 2-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names.
def xal_builtin_binary(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("cons")):
        return "aCons"
    elif al_equal(__xar_case_k, sym("/")):
        return "aDiv"
    elif al_equal(__xar_case_k, sym("mod")):
        return "aMod"
    elif al_equal(__xar_case_k, sym("fx/")):
        return "aFxDiv"
    elif al_equal(__xar_case_k, sym("fxmod")):
        return "aFxMod"
    elif al_equal(__xar_case_k, sym("fxand")):
        return "aFxAnd"
    elif al_equal(__xar_case_k, sym("fxor")):
        return "aFxOr"
    elif al_equal(__xar_case_k, sym("fxxor")):
        return "aFxXor"
    elif al_equal(__xar_case_k, sym("fxshl")):
        return "aFxShl"
    elif al_equal(__xar_case_k, sym("fxshr")):
        return "aFxShr"
    elif al_equal(__xar_case_k, sym("fxmulhi")):
        return "aFxMulHi"
    elif al_equal(__xar_case_k, sym("<")):
        return "aLt"
    elif al_equal(__xar_case_k, sym(">")):
        return "aGt"
    elif al_equal(__xar_case_k, sym("<=")):
        return "aLe"
    elif al_equal(__xar_case_k, sym(">=")):
        return "aGe"
    elif al_equal(__xar_case_k, sym("=")):
        return "aNumEq"
    elif al_equal(__xar_case_k, sym("fx<")):
        return "aFxLt"
    elif al_equal(__xar_case_k, sym("fx>")):
        return "aFxGt"
    elif al_equal(__xar_case_k, sym("fx<=")):
        return "aFxLe"
    elif al_equal(__xar_case_k, sym("fx>=")):
        return "aFxGe"
    elif al_equal(__xar_case_k, sym("fx=")):
        return "aFxEq"
    elif al_equal(__xar_case_k, sym("eq")):
        return "aEq"
    elif al_equal(__xar_case_k, sym("equal")):
        return "aEqual"
    elif al_equal(__xar_case_k, sym("map-get")):
        return "aMapGet"
    elif al_equal(__xar_case_k, sym("get")):
        return "aMapGet"
    elif al_equal(__xar_case_k, sym("map-has")):
        return "aMapHas"
    elif al_equal(__xar_case_k, sym("has")):
        return "aMapHas"
    elif al_equal(__xar_case_k, sym("map-del")):
        return "aMapDel"
    elif al_equal(__xar_case_k, sym("del")):
        return "aMapDel"
    elif al_equal(__xar_case_k, sym("char-code-at")):
        return "aCharCodeAt"
    elif al_equal(__xar_case_k, sym("byte")):
        return "aCharCodeAt"
    elif al_equal(__xar_case_k, sym("vec-ref")):
        return "aVecRef"
    elif al_equal(__xar_case_k, sym("vec-append")):
        return "aVecAppend"
    elif al_equal(__xar_case_k, sym("vec-push")):
        return "aVecPush"
    elif al_equal(__xar_case_k, sym("vec-take")):
        return "aVecTake"
    elif al_equal(__xar_case_k, sym("vec-drop")):
        return "aVecDrop"
    elif al_equal(__xar_case_k, sym("at")):
        return "aAt"
    elif al_equal(__xar_case_k, sym("nth")):
        return "aNth"
    elif al_equal(__xar_case_k, sym("assoc")):
        return "aAssoc"
    elif al_equal(__xar_case_k, sym("member")):
        return "aMember"
    elif al_equal(__xar_case_k, sym("list-head-or")):
        return "aListHeadOr"
    elif al_equal(__xar_case_k, sym("i64-vec-make")):
        return "aI64VecMake"
    elif al_equal(__xar_case_k, sym("i64-vec-ref")):
        return "aI64VecRef"
    elif al_equal(__xar_case_k, sym("f32-vec-make")):
        return "aF32VecMake"
    elif al_equal(__xar_case_k, sym("f32-vec-ref")):
        return "aF32VecRef"
    elif al_equal(__xar_case_k, sym("f32-vec-dot")):
        return "aF32VecDot"
    elif al_equal(__xar_case_k, sym("f32-vec-add")):
        return "aF32VecAdd"
    elif al_equal(__xar_case_k, sym("f32-vec-scale")):
        return "aF32VecScale"
    elif al_equal(__xar_case_k, sym("i32-vec-make")):
        return "aI32VecMake"
    elif al_equal(__xar_case_k, sym("i32-vec-ref")):
        return "aI32VecRef"
    elif al_equal(__xar_case_k, sym("i32-vec-add")):
        return "aI32VecAdd"
    elif al_equal(__xar_case_k, sym("i32-vec-dot")):
        return "aI32VecDot"
    elif al_equal(__xar_case_k, sym("u8-vec-make")):
        return "aU8VecMake"
    elif al_equal(__xar_case_k, sym("u8-vec-ref")):
        return "aU8VecRef"
    else:
        return xal_bytes_builtin_binary(op)

# Maps 3-argument typed-vector Alien builtins to their Lean `AVal` prelude function names.
def xal_builtin_ternary(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("map-get-or")):
        return "aMapGetOr"
    elif al_equal(__xar_case_k, sym("get-or")):
        return "aMapGetOr"
    elif al_equal(__xar_case_k, sym("vec-get-or")):
        return "aVecGetOr"
    elif al_equal(__xar_case_k, sym("vec-sub")):
        return "aVecSub"
    elif al_equal(__xar_case_k, sym("f32-vec-set")):
        return "aF32VecSet"
    elif al_equal(__xar_case_k, sym("i32-vec-set")):
        return "aI32VecSet"
    elif al_equal(__xar_case_k, sym("u8-vec-set")):
        return "aU8VecSet"
    elif al_equal(__xar_case_k, sym("u8-vec-find")):
        return "aU8VecFind"
    else:
        return xal_bytes_builtin_ternary(op)

# Maps 4-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names.
def xal_builtin_quaternary(op):
    return xal_bytes_builtin_quaternary(op)

# Maps 5-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names.
def xal_builtin_quinary(op):
    return xal_bytes_builtin_quinary(op)

# Emits deduplicated in-scope bound variable values so distinct closures carry distinct captured environments.
def xal_emit_lambda_capture_vals(bvars, seen, int_vars, acc):
    if (bvars is None):
        return reverse(acc)
    else:
        v = head(bvars)
        if (v in seen):
            return xal_emit_lambda_capture_vals(tail(bvars), seen, int_vars, acc)
        else:
            vstr = (
                ("(AVal.int " + xal_lean_var(v) + ")")
                if ((not (int_vars is None)) and al_truthy(member(v, int_vars)))
                else xal_lean_var(v)
            )
            return xal_emit_lambda_capture_vals(tail(bvars), map_put(seen, v, True), int_vars, cons(vstr, acc))

# Translates a parsed lambda body into an `AVal` term wrapped with runtime type guards for all typed params and return.
def xal_emit_lambda_guarded(li, nf, int_vars, tenv, bvars):
    params = al_at(li, 0)
    ptypes = al_at(li, 1)
    has_ret = al_at(li, 2)
    ret_ty = al_at(li, 3)
    body = al_at(li, 4)
    pnames = xal_list_map((lambda p: xal_lean_var(p)), params)
    bvars2 = xal_append_fast(params, bvars)
    iv2 = xal_remove_syms(params, int_vars)
    raw = xal_emit_progn(body, nf, iv2, tenv, bvars2)
    rbody = (xal_aval_wrap_ret_guard_def(ret_ty, raw, tenv) if al_truthy(has_ret) else raw)
    return xal_aval_wrap_params_guards(pnames, ptypes, rbody, tenv, None)

# Lower the scoped and control-flow forms before considering ordinary value calls.
# local
def xal_emit_expr_special(hd, expr, args, nf, int_vars, tenv, bvars):
    if (pairp(hd) and al_eq(head(hd), sym("lambda"))):
        li = xal_parse_lambda_form(hd)
        if (li is None):
            return "(aUnmodelled \"lambda\" AVal.nil)"
        else:
            params = al_at(li, 0)
            gbody = xal_emit_lambda_guarded(li, nf, int_vars, tenv, bvars)
            if (params is None):
                return gbody
            else:
                es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None)
                return ("((fun " + xal_fmt_params_loop(params, "AVal", None) + " => " + gbody + ") " + xal_join(es, " ") + ")")
    elif al_eq(hd, sym("quote")):
        return xal_emit_datum(head(args))
    elif (al_eq(hd, sym("__xa_vec_lit")) and al_truthy(xal_proper_list_p(args))):
        return ("(AVal.vec [" + xal_join(xal_emit_datum_list(args, None), ", ") + "])")
    elif al_eq(hd, sym("lambda")):
        li = xal_parse_lambda_form(expr)
        if (li is None):
            return ("(aUnmodelled " + xal_lean_str(("lambda:" + format_sexp(expr))) + " AVal.nil)")
        else:
            params = al_at(li, 0)
            gbody = xal_emit_lambda_guarded(li, nf, int_vars, tenv, bvars)
            tag = xal_lean_str(("lambda:" + format_sexp(expr)))
            caps = xal_emit_lambda_capture_vals(bvars, {}, int_vars, None)
            cval = ("AVal.nil" if (caps is None) else ("(AVal.vec [" + xal_join(caps, ", ") + "])"))
            if (params is None):
                return ("(let _ : Unit -> AVal := fun () => " + gbody + "; aUnmodelled " + tag + " " + cval + ")")
            else:
                return ("(let _ := fun " + xal_fmt_params_loop(params, "AVal", None) + " => " + gbody + "; aUnmodelled " + tag + " " + cval + ")")
    elif al_eq(hd, sym("if")):
        c = xal_emit_expr(nth(0, args), nf, int_vars, tenv, bvars)
        tbr = xal_emit_expr(nth(1, args), nf, int_vars, tenv, bvars)
        fbr = (
            xal_emit_expr(nth(2, args), nf, int_vars, tenv, bvars)
            if (xal_proper_list_len(args) >= 3)
            else "AVal.nil"
        )
        return ("(if aTruth " + c + " then " + tbr + " else " + fbr + ")")
    elif (al_eq(hd, sym("let")) or al_eq(hd, sym("par-let"))):
        return xal_emit_let(head(args), tail(args), nf, int_vars, tenv, bvars)
    elif al_eq(hd, sym("let*")):
        return xal_emit_let_star(head(args), tail(args), nf, int_vars, tenv, bvars)
    elif (al_eq(hd, sym("mv-let")) or al_eq(hd, sym("bind"))):
        return xal_emit_mv_let(head(args), head(tail(args)), tail(tail(args)), nf, int_vars, tenv, bvars)
    elif al_eq(hd, sym("values")):
        es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None)
        if (es is None):
            return "AVal.nil"
        elif (tail(es) is None):
            return head(es)
        else:
            return ("(aList [" + xal_join(es, ", ") + "])")
    elif (al_eq(hd, sym("progn")) or al_eq(hd, sym("with-arena"))):
        return xal_emit_progn(args, nf, int_vars, tenv, bvars)
    elif al_eq(hd, sym("and")):
        return xal_emit_and(args, nf, int_vars, tenv, bvars)
    elif al_eq(hd, sym("or")):
        return xal_emit_or(args, nf, int_vars, tenv, bvars)
    elif al_eq(hd, sym("cond")):
        return xal_emit_cond(args, nf, int_vars, tenv, bvars)
    elif al_eq(hd, sym("case")):
        return ("(let __xal_sc := " + xal_emit_expr(head(args), nf, int_vars, tenv, bvars) + "; " + xal_emit_case_clauses(tail(args), nf, int_vars, tenv, bvars) + ")")
    elif al_eq(hd, sym("match")):
        return xal_emit_match(head(args), tail(args), nf, int_vars, tenv, bvars)
    else:
        return xal_emit_expr_primitives(hd, args, nf, int_vars, tenv, bvars)

# Emit variadic arithmetic, list and map forms, and specialized updates.
# local
def xal_emit_expr_primitives(hd, args, nf, int_vars, tenv, bvars):
    if al_eq(hd, sym("+")):
        es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None)
        if (es is None):
            return "(AVal.int 0)"
        elif (tail(es) is None):
            return head(es)
        else:
            return xal_fold_left("aAdd", tail(es), head(es))
    elif al_eq(hd, sym("fx+")):
        es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None)
        if (es is None):
            return "(AVal.int 0)"
        elif (tail(es) is None):
            return ("(aFxAdd (AVal.int 0) " + head(es) + ")")
        else:
            return xal_fold_left("aFxAdd", tail(es), head(es))
    elif al_eq(hd, sym("*")):
        es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None)
        if (es is None):
            return "(AVal.int 1)"
        elif (tail(es) is None):
            return head(es)
        else:
            return xal_fold_left("aMul", tail(es), head(es))
    elif al_eq(hd, sym("fx*")):
        es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None)
        if (es is None):
            return "(AVal.int 1)"
        elif (tail(es) is None):
            return ("(aFxMul (AVal.int 1) " + head(es) + ")")
        else:
            return xal_fold_left("aFxMul", tail(es), head(es))
    elif al_eq(hd, sym("-")):
        es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None)
        if (es is None):
            return "(AVal.int 0)"
        elif (tail(es) is None):
            return ("(aSub (AVal.int 0) " + head(es) + ")")
        else:
            return xal_fold_left("aSub", tail(es), head(es))
    elif al_eq(hd, sym("fx-")):
        es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None)
        if (es is None):
            return "(AVal.int 0)"
        elif (tail(es) is None):
            return ("(aFxSub (AVal.int 0) " + head(es) + ")")
        else:
            return xal_fold_left("aFxSub", tail(es), head(es))
    elif al_eq(hd, sym("list")):
        return ("(aList [" + xal_join(xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None), ", ") + "])")
    elif al_eq(hd, sym("vec")):
        return ("(AVal.vec [" + xal_join(xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None), ", ") + "])")
    elif al_eq(hd, sym("append")):
        es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None)
        if (es is None):
            return "AVal.nil"
        elif (tail(es) is None):
            return head(es)
        else:
            rev = reverse(es)
            return xal_fold_right_rev("aAppend", tail(rev), head(rev))
    elif (al_eq(hd, sym("string-append")) or al_eq(hd, sym("cat"))):
        es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None)
        if (es is None):
            return "(AVal.str [])"
        elif (tail(es) is None):
            return head(es)
        else:
            return xal_fold_left("aStrAppend", tail(es), head(es))
    elif (al_eq(hd, sym("substring")) or al_eq(hd, sym("sub"))):
        es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None)
        return ("(aSubstring " + xal_join(es, " ") + ")")
    elif al_eq(hd, sym("make-map")):
        return "aMapEmpty"
    elif al_eq(hd, sym("map")):
        es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None)
        return xal_emit_map_lit(es, "aMapEmpty")
    elif al_eq(hd, sym("map-put")):
        es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None)
        return ("(aMapPut " + xal_join(es, " ") + ")")
    elif al_eq(hd, sym("put")):
        es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None)
        return ("(aPut " + xal_join(es, " ") + ")")
    elif al_eq(hd, sym("vec-set")):
        es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None)
        return ("(aVecSet " + xal_join(es, " ") + ")")
    elif al_eq(hd, sym("i64-vec-set")):
        es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None)
        return ("(aI64VecSet " + xal_join(es, " ") + ")")
    else:
        return xal_emit_expr_call(hd, args, nf, int_vars, tenv, bvars)

# Resolve builtin arities, data constructors, and user function calls with optional fuel.
# local
def xal_emit_expr_call(hd, args, nf, int_vars, tenv, bvars):
    if (al_eq(hd, sym("pidp")) and al_num_eq(xal_proper_list_len(args), 1)):
        return ("(if aIsPid " + xal_emit_expr(head(args), nf, int_vars, tenv, bvars) + " then aTrue else AVal.nil)")
    elif ((not (xal_builtin_unary(hd) is None)) and al_num_eq(xal_proper_list_len(args), 1)):
        return ("(" + xal_builtin_unary(hd) + " " + xal_emit_expr(head(args), nf, int_vars, tenv, bvars) + ")")
    elif ((al_eq(hd, sym("fxshl")) or al_eq(hd, sym("fxshr"))) and
        al_num_eq(xal_proper_list_len(args), 2) and
        numberp(nth(1, args)) and
        (not al_truthy(xal_safe_const_for_cmp(nth(1, args), True)))):
        return ("(" + ("aFxShlLit" if al_eq(hd, sym("fxshl")) else "aFxShrLit") + " " + xal_emit_expr(nth(0, args), nf, int_vars, tenv, bvars) + " " + xal_lean_int(nth(1, args)) + ")")
    elif ((not (xal_builtin_binary(hd) is None)) and al_num_eq(xal_proper_list_len(args), 2)):
        return ("(" + xal_builtin_binary(hd) + " " + xal_emit_expr(nth(0, args), nf, int_vars, tenv, bvars) + " " + xal_emit_expr(nth(1, args), nf, int_vars, tenv, bvars) + ")")
    elif ((not (xal_builtin_ternary(hd) is None)) and al_num_eq(xal_proper_list_len(args), 3)):
        return ("(" + xal_builtin_ternary(hd) + " " + xal_emit_expr(nth(0, args), nf, int_vars, tenv, bvars) + " " + xal_emit_expr(nth(1, args), nf, int_vars, tenv, bvars) + " " + xal_emit_expr(nth(2, args), nf, int_vars, tenv, bvars) + ")")
    elif ((not (xal_builtin_quaternary(hd) is None)) and al_num_eq(xal_proper_list_len(args), 4)):
        return ("(" + xal_builtin_quaternary(hd) + " " + xal_emit_expr(nth(0, args), nf, int_vars, tenv, bvars) + " " + xal_emit_expr(nth(1, args), nf, int_vars, tenv, bvars) + " " + xal_emit_expr(nth(2, args), nf, int_vars, tenv, bvars) + " " + xal_emit_expr(nth(3, args), nf, int_vars, tenv, bvars) + ")")
    elif ((not (xal_builtin_quinary(hd) is None)) and al_num_eq(xal_proper_list_len(args), 5)):
        return ("(" + xal_builtin_quinary(hd) + " " + xal_emit_expr(nth(0, args), nf, int_vars, tenv, bvars) + " " + xal_emit_expr(nth(1, args), nf, int_vars, tenv, bvars) + " " + xal_emit_expr(nth(2, args), nf, int_vars, tenv, bvars) + " " + xal_emit_expr(nth(3, args), nf, int_vars, tenv, bvars) + " " + xal_emit_expr(nth(4, args), nf, int_vars, tenv, bvars) + ")")
    elif al_truthy((
        lambda vmap:
            (
                al_bool((not (vmap is None))) and
                (
                    al_bool((hd in vmap)) and
                    al_bool(al_num_eq(xal_proper_list_len(args), xal_proper_list_len(al_at(vmap.get(hd), 2))))
                )
            )
    )(xal_tenv_vmap(tenv))):
        vi = xal_tenv_vmap(tenv).get(hd)
        tag = xal_data_tag(al_at(vi, 0), al_at(vi, 1))
        es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None)
        tenv_v = xal_tenv_with_tparams(tenv, al_at(vi, 4))
        return xal_data_ctor_wrap(tag, al_at(vi, 3), es, tenv_v)
    else:
        lname = xal_lean_ident(hd)
        es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None)
        need_f = al_bool((hd in nf))
        all_args = (cons("fuel", es) if al_truthy(need_f) else es)
        if (all_args is None):
            return lname
        else:
            return ("(" + lname + " " + xal_join(all_args, " ") + ")")

# Core AST-to-Lean `AVal` expression translator handling special forms, builtins, ADT ctors, and fuel-passing calls.
def xal_emit_expr(expr, nf, int_vars, tenv, bvars):
    if (expr is None):
        return "AVal.nil"
    elif al_eq(expr, True):
        return "aTrue"
    elif numberp(expr):
        return ("(AVal.int " + xal_lean_int(expr) + ")")
    elif stringp(expr):
        return ("(AVal.str " + xal_lean_bytes(expr) + ")")
    elif symbolp(expr):
        if ((not (int_vars is None)) and al_truthy(member(expr, int_vars))):
            return ("(AVal.int " + xal_lean_var(expr) + ")")
        elif al_truthy(member(expr, bvars)):
            return xal_lean_var(expr)
        else:
            vmap = xal_tenv_vmap(tenv)
            if ((not (vmap is None)) and (expr in vmap) and (al_at(vmap.get(expr), 2) is None)):
                return "(aUnmodelled \"nullary-ctor-fn\" AVal.nil)"
            else:
                return xal_lean_ident(expr)
    elif vecp(expr):
        return xal_emit_datum(expr)
    elif (not pairp(expr)):
        return "AVal.nil"
    else:
        hd = head(expr)
        args = tail(expr)
        return xal_emit_expr_special(hd, expr, args, nf, int_vars, tenv, bvars)

# Direct unboxed Int expression emitter (for auto-detected pure integer functions)
# Maps fixnum binary operators to their unboxed Lean `Int -> Int -> Int` wrapping helpers.
def xal_fx_bin_int_fn(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("fx+")):
        return "aFxAddInt"
    elif al_equal(__xar_case_k, sym("fx-")):
        return "aFxSubInt"
    elif al_equal(__xar_case_k, sym("fx*")):
        return "aFxMulInt"
    elif al_equal(__xar_case_k, sym("fx/")):
        return "aFxDivInt"
    elif al_equal(__xar_case_k, sym("fxmod")):
        return "aFxModInt"
    elif al_equal(__xar_case_k, sym("fxand")):
        return "aFxAndInt"
    elif al_equal(__xar_case_k, sym("fxor")):
        return "aFxOrInt"
    elif al_equal(__xar_case_k, sym("fxxor")):
        return "aFxXorInt"
    elif al_equal(__xar_case_k, sym("fxshl")):
        return "aFxShlInt"
    elif al_equal(__xar_case_k, sym("fxshr")):
        return "aFxShrInt"
    elif al_equal(__xar_case_k, sym("fxmulhi")):
        return "aFxMulHiInt"
    else:
        return None

# Identifies fixnum comparison operators whose unboxed `Int` operands must be wrapped with `aFxWrap`.
def xal_fx_cmp_op_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("fx<")):
        return True
    elif al_equal(__xar_case_k, sym("fx>")):
        return True
    elif al_equal(__xar_case_k, sym("fx<=")):
        return True
    elif al_equal(__xar_case_k, sym("fx>=")):
        return True
    elif al_equal(__xar_case_k, sym("fx=")):
        return True
    else:
        return None

# Maps unbounded arithmetic and comparison operators to Lean infix operator tokens.
def xal_int_op_str(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("+")):
        return "+"
    elif al_equal(__xar_case_k, sym("-")):
        return "-"
    elif al_equal(__xar_case_k, sym("*")):
        return "*"
    elif al_equal(__xar_case_k, sym("<")):
        return "<"
    elif al_equal(__xar_case_k, sym("fx<")):
        return "<"
    elif al_equal(__xar_case_k, sym(">")):
        return ">"
    elif al_equal(__xar_case_k, sym("fx>")):
        return ">"
    elif al_equal(__xar_case_k, sym("<=")):
        return "<="
    elif al_equal(__xar_case_k, sym("fx<=")):
        return "<="
    elif al_equal(__xar_case_k, sym(">=")):
        return ">="
    elif al_equal(__xar_case_k, sym("fx>=")):
        return ">="
    elif al_equal(__xar_case_k, sym("=")):
        return "="
    elif al_equal(__xar_case_k, sym("fx=")):
        return "="
    else:
        return "+"

# Translates a list of pure-Int argument expressions into unboxed Lean `Int` terms.
def xal_emit_int_args(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xal_emit_int_args(tail(xs), cons(xal_emit_int_expr(head(xs)), acc))

# Left-folds an infix Lean operator string across emitted `Int` operand strings.
def xal_fold_infix(op, items, acc):
    if (items is None):
        return acc
    else:
        return xal_fold_infix(op, tail(items), ("(" + acc + " " + op + " " + head(items) + ")"))

# Emits sequential `let*` bindings inside unboxed `Int` companion functions.
def xal_emit_int_let_star(binds, body):
    if (binds is None):
        return xal_emit_int_expr(body)
    else:
        b = head(binds)
        return ("(let " + xal_lean_var(xal_let_lhs_sym(head(b))) + " := " + xal_emit_int_expr(head(tail(b))) + "; " + xal_emit_int_let_star(tail(binds), body) + ")")

# Emits all initializer expressions of a parallel `let` inside an unboxed `Int` companion.
def xal_int_let_val_exprs(binds, acc):
    if (binds is None):
        return reverse(acc)
    else:
        return xal_int_let_val_exprs(tail(binds), cons(xal_emit_int_expr(head(tail(head(binds)))), acc))

# Emits parallel `let`/`par-let` as an immediately applied lambda in unboxed `Int` companions.
def xal_emit_int_let(binds, body):
    if (binds is None):
        return xal_emit_int_expr(body)
    elif (tail(binds) is None):
        return xal_emit_int_let_star(binds, body)
    else:
        pnames = xal_let_param_names(binds, None)
        vexprs = xal_int_let_val_exprs(binds, None)
        bstr = xal_emit_int_expr(body)
        return ("((fun " + xal_join(pnames, " ") + " => " + bstr + ") " + xal_join(vexprs, " ") + ")")

# Translates a verified pure-Int expression directly into unboxed Lean `Int` arithmetic.
def xal_emit_int_expr(expr):
    if numberp(expr):
        return xal_lean_int(expr)
    elif symbolp(expr):
        return xal_lean_var(expr)
    elif pairp(expr):
        hd = head(expr)
        args = tail(expr)
        if al_eq(hd, sym("if")):
            c = nth(0, args)
            cop = xal_int_op_str(head(c))
            cl0 = xal_emit_int_expr(nth(1, c))
            cr0 = xal_emit_int_expr(nth(2, c))
            is_fx = xal_fx_cmp_op_p(head(c))
            cl = (("(aFxWrap " + cl0 + ")") if al_truthy(is_fx) else cl0)
            cr = (("(aFxWrap " + cr0 + ")") if al_truthy(is_fx) else cr0)
            return ("(if " + cl + " " + cop + " " + cr + " then " + xal_emit_int_expr(nth(1, args)) + " else " + xal_emit_int_expr(nth(2, args)) + ")")
        elif (al_eq(hd, sym("let")) or al_eq(hd, sym("par-let"))):
            return xal_emit_int_let(head(args), head(tail(args)))
        elif al_eq(hd, sym("let*")):
            return xal_emit_int_let_star(head(args), head(tail(args)))
        elif (al_eq(hd, sym("-")) and al_num_eq(xal_proper_list_len(args), 1)):
            return ("(0 - " + xal_emit_int_expr(head(args)) + ")")
        elif (al_eq(hd, sym("fx-")) and al_num_eq(xal_proper_list_len(args), 1)):
            return ("(aFxSubInt 0 " + xal_emit_int_expr(head(args)) + ")")
        elif al_eq(hd, sym("/")):
            es = xal_emit_int_args(args, None)
            return ("(Int.fdiv " + nth(0, es) + " " + nth(1, es) + ")")
        elif al_eq(hd, sym("mod")):
            es = xal_emit_int_args(args, None)
            return ("(Int.fmod " + nth(0, es) + " " + nth(1, es) + ")")
        elif (not (xal_fx_bin_int_fn(hd) is None)):
            es = xal_emit_int_args(args, None)
            fxop = xal_fx_bin_int_fn(hd)
            if (tail(es) is None):
                return ("(aFxWrap " + head(es) + ")")
            else:
                return xal_fold_left(fxop, tail(es), head(es))
        else:
            es = xal_emit_int_args(args, None)
            if (tail(es) is None):
                return head(es)
            else:
                return xal_fold_infix(xal_int_op_str(hd), tail(es), head(es))
    else:
        return "0"

# Formats a parameter list as Lean typed binders `(__xal_var_x : Ty)` separated by spaces.
def xal_fmt_params_loop(params, ty, acc):
    if (params is None):
        return xal_join(reverse(acc), " ")
    else:
        return xal_fmt_params_loop(tail(params), ty, cons(("(" + xal_lean_var(head(params)) + " : " + ty + ")"), acc))

# Converts hyphen/underscore/slash-separated symbol bytes into a PascalCase Lean type identifier.
def xal_lean_pascal_loop(s, i, n, cap, acc):
    if (i >= n):
        res = bytes_concat(reverse(acc))
        if al_num_eq(al_len(res), 0):
            return "StructVal"
        else:
            return res
    else:
        c = al_at(s, i)
        if (al_num_eq(c, 45) or al_num_eq(c, 95) or al_num_eq(c, 46) or al_num_eq(c, 47)):
            return xal_lean_pascal_loop(s, al_wrap((i + 1)), n, True, acc)
        elif (al_truthy(cap) and (c >= 97) and (c <= 122)):
            return xal_lean_pascal_loop(s, al_wrap((i + 1)), n, None, cons(bytes_byte(al_wrap((c - 32))), acc))
        elif al_truthy(xal_is_ident_char(c)):
            return xal_lean_pascal_loop(s, al_wrap((i + 1)), n, None, cons(string_ref(s, i), acc))
        else:
            return xal_lean_pascal_loop(s, al_wrap((i + 1)), n, None, cons(xal_san_char(c), acc))

# Builds a PascalCase Lean identifier for structs/ADTs, prefixing `S` if it would start with a digit.
def xal_lean_pascal_ident(sym_2):
    raw = (str(sym_2) if symbolp(sym_2) else sym_2)
    p = xal_lean_pascal_loop(raw, 0, al_len(raw), True, None)
    c0 = al_at(p, 0)
    if ((c0 >= 48) and (c0 <= 57)):
        return ("S" + p)
    else:
        return p

# Maps an Alien struct or data type name to a PascalCase Lean type name, avoiding Lean builtin type collisions.
def xal_lean_type_ident(sym_2):
    p = xal_lean_pascal_ident(sym_2)
    if (al_equal(p, "Type") or
        al_equal(p, "Prop") or
        al_equal(p, "Sort") or
        al_equal(p, "Int") or
        al_equal(p, "Bool") or
        al_equal(p, "String") or
        al_equal(p, "Float") or
        al_equal(p, "Nat") or
        al_equal(p, "List") or
        al_equal(p, "Option") or
        al_equal(p, "AVal") or
        al_equal(p, "Unit") or
        al_equal(p, "Char")):
        return (p + "Val")
    else:
        return p

# Sanitizes an ADT variant constructor name into a valid Lean inductive constructor identifier.
def xal_lean_variant_ident(sym_2):
    return xal_lean_ident(sym_2)

# Maps scalar Alien type symbols (`i64`/`int`/`fixnum`, `f64`/`float`, `bool`, `str`/`string`) to internal kind tags.
def xal_scalar_kind(ty):
    if (not symbolp(ty)):
        return None
    else:
        s = string_downcase(str(ty))
        if (al_equal(s, "i64") or al_equal(s, "int") or al_equal(s, "integer") or al_equal(s, "fixnum")):
            return sym("int")
        elif (al_equal(s, "f64") or al_equal(s, "float")):
            return sym("float")
        elif al_equal(s, "bool"):
            return sym("bool")
        elif (al_equal(s, "str") or al_equal(s, "string")):
            return sym("str")
        elif (al_equal(s, "sym") or al_equal(s, "symbol")):
            return sym("sym")
        else:
            return None

# Tests whether an internal type-kind descriptor represents a homogeneous typed `(list T)`.
def xal_list_kind_p(k):
    return (xaln_tag_p(k, sym("list")) if pairp(k) else None)

# Tests whether an internal type-kind descriptor represents a typed nullable `(? T)` (`Option <LeanType>`).
def xal_opt_kind_p(k):
    return (
        (
            (pairp(tail(k)) and al_bool((tail(tail(k)) is None)))
            if al_truthy(xaln_tag_p(k, sym("opt")))
            else None
        )
        if pairp(k)
        else None
    )

# Extracts instantiated type-argument kinds from a parameterized `(data ...)` or `(struct ...)` kind.
def xal_kind_targs(k):
    if (pairp(k) and
        (al_truthy(xaln_tag_p(k, sym("data"))) or al_truthy(xaln_tag_p(k, sym("struct")))) and
        pairp(tail(k)) and
        pairp(tail(tail(k)))):
        return nth(2, k)
    else:
        return None

# Resolves a list of Alien type arguments into internal type-kind descriptors, failing on any unsupported arg.
def xal_type_kind_list(tys, tp_env, smap, dmap, allow_aval, acc):
    if (tys is None):
        return cons(True, reverse(acc))
    else:
        k = xal_type_kind_in(head(tys), tp_env, smap, dmap, allow_aval)
        if (k is None):
            return cons(None, None)
        else:
            return xal_type_kind_list(tail(tys), tp_env, smap, dmap, allow_aval, cons(k, acc))

# Returns the ordered header parameter list (type + effect params) of a parsed struct record.
# local
def xal_srec_all_params(srec):
    if (al_len(srec) >= 7):
        return al_at(srec, 6)
    else:
        return al_at(srec, 4)

# Returns the ordered header parameter list (type + effect params) of a parsed data record.
# local
def xal_darec_all_params(darec):
    if (al_len(darec) >= 5):
        return al_at(darec, 4)
    else:
        return al_at(darec, 2)

# Resolves an Alien type expression under generic type-parameter bindings into an internal kind descriptor.
def xal_type_kind_in(ty, tp_env, smap, dmap, allow_aval):
    if al_truthy(xal_t18_ctr_type_p(ty)):
        return xal_t18_ctr_kind(ty)
    elif al_truthy(xal_t14_ref_type_p(ty)):
        return al_or(
            xal_t14_ref_kind(ty, tp_env, smap, dmap),
            lambda: xal_type_kind_in(head(tail(ty)), tp_env, smap, dmap, allow_aval)
        )
    elif (ty is None):
        if al_truthy(allow_aval):
            return sym("aval")
        else:
            return None
    elif symbolp(ty):
        if ((not (tp_env is None)) and (ty in tp_env)):
            return tp_env.get(ty)
        else:
            sk = xal_scalar_kind(ty)
            if (not (sk is None)):
                return sk
            else:
                s = xal_unbang_type_str(ty)
                if al_truthy(xal_t15_rec_sym_ok_p(s)):
                    return [sym("rec"), s]
                elif al_equal(s, "i64-vec"):
                    return sym("i64vec")
                elif al_equal(s, "f64-vec"):
                    return sym("f64vec")
                elif al_equal(s, "f32-vec"):
                    return sym("f32vec")
                elif al_equal(s, "i32-vec"):
                    return sym("i32vec")
                elif al_equal(s, "u8-vec"):
                    return sym("u8vec")
                elif al_equal(s, "list"):
                    return [sym("list"), sym("aval")]
                elif ((not (dmap is None)) and (ty in dmap) and (xal_darec_all_params(dmap.get(ty)) is None)):
                    return [sym("data"), ty, None]
                elif ((not (smap is None)) and
                    (ty in smap) and
                    al_truthy(al_at(smap.get(ty), 3)) and
                    (xal_srec_all_params(smap.get(ty)) is None)):
                    return [sym("struct"), ty, None]
                else:
                    if al_truthy(allow_aval):
                        return sym("aval")
                    else:
                        return None
    elif (pairp(ty) and al_truthy(xal_proper_list_p(ty)) and symbolp(head(ty))):
        hd = head(ty)
        targs = tail(ty)
        tlen = xal_proper_list_len(tail(ty))
        hs = xal_unbang_type_str(head(ty))
        if (not (xal_t12_symset_kind(ty) is None)):
            return xal_t12_symset_kind(ty)
        elif (al_equal(string_downcase(str(hd)), "list") and al_num_eq(tlen, 1)):
            ik = xal_type_kind_in(head(targs), tp_env, smap, dmap, True)
            return [sym("list"), (sym("aval") if (ik is None) else ik)]
        elif (al_equal(hs, "i64-vec") and
            al_num_eq(tlen, 1) and
            al_truthy(xal_t21c_len_slot_k_p(head(targs)))):
            return sym("i64vec")
        elif (al_equal(hs, "f64-vec") and
            al_num_eq(tlen, 1) and
            al_truthy(xal_t21c_len_slot_k_p(head(targs)))):
            return sym("f64vec")
        elif (al_equal(hs, "f32-vec") and
            al_num_eq(tlen, 1) and
            al_truthy(xal_t21c_len_slot_k_p(head(targs)))):
            return sym("f32vec")
        elif (al_equal(hs, "i32-vec") and
            al_num_eq(tlen, 1) and
            al_truthy(xal_t21c_len_slot_k_p(head(targs)))):
            return sym("i32vec")
        elif (al_equal(hs, "u8-vec") and
            al_num_eq(tlen, 1) and
            al_truthy(xal_t21c_len_slot_k_p(head(targs)))):
            return sym("u8vec")
        elif ((allow_aval is None) and
            al_equal(hs, "vec") and
            al_num_eq(tlen, 2) and
            (al_truthy(xal_t12_len_sym_p(head(tail(targs)))) or
                al_truthy(xal_t21c_lin_shape_p(head(tail(targs)))))):
            return sym("bvec")
        elif ((allow_aval is None) and al_equal(hs, "?") and al_num_eq(tlen, 1)):
            ik = xal_type_kind_in(head(targs), tp_env, smap, dmap, None)
            if ((not (ik is None)) and
                (al_eq(ik, sym("int")) or
                    al_eq(ik, sym("str")) or
                    al_eq(ik, sym("float")) or
                    al_eq(ik, sym("sym")) or
                    al_truthy(xal_t12_symset_kind_p(ik)) or
                    al_truthy(xal_t21a_nt_opt_inner_p(ik, smap)))):
                return [sym("opt"), ik]
            else:
                return None
        elif ((al_equal(hs, "vec") and (al_num_eq(tlen, 1) or al_num_eq(tlen, 2))) or
            ((al_equal(hs, "pvec") or al_equal(hs, "?") or al_equal(hs, "pid")) and al_num_eq(tlen, 1)) or
            ((al_equal(hs, "map") or al_equal(hs, "pair")) and al_num_eq(tlen, 2)) or
            ((al_equal(hs, "tuple") or al_equal(hs, "values")) and (tlen >= 1)) or
            (al_equal(hs, "or") and (tlen >= 2))):
            if al_truthy(allow_aval):
                return sym("aval")
            else:
                return None
        elif ((not (dmap is None)) and (hd in dmap)):
            all_ps = xal_darec_all_params(dmap.get(hd))
            if ((not (all_ps is None)) and
                al_num_eq(tlen, xal_proper_list_len(all_ps)) and
                al_truthy(xal_eff_args_pure_p(targs, all_ps))):
                vtargs = xal_filter_type_args(targs, all_ps, None)
                return xal_let_ok_nil(
                    (ksr(xal_type_kind_list(vtargs, tp_env, smap, dmap, allow_aval, None)))(),
                    [sym("data"), hd, ksr]
                )
            else:
                return None
        elif ((not (smap is None)) and (hd in smap) and al_truthy(al_at(smap.get(hd), 3))):
            all_ps = xal_srec_all_params(smap.get(hd))
            if ((not (all_ps is None)) and
                al_num_eq(tlen, xal_proper_list_len(all_ps)) and
                al_truthy(xal_eff_args_pure_p(targs, all_ps))):
                vtargs = xal_filter_type_args(targs, all_ps, None)
                return xal_let_ok_nil(
                    (ksr(xal_type_kind_list(vtargs, tp_env, smap, dmap, allow_aval, None)))(),
                    [sym("struct"), hd, ksr]
                )
            else:
                return None
        else:
            if al_truthy(allow_aval):
                return sym("aval")
            else:
                return None
    else:
        if al_truthy(allow_aval):
            return sym("aval")
        else:
            return None

# Resolves a monomorphic Alien type expression into an internal kind descriptor (failing on unmodeled types).
def xal_type_kind(ty, smap, dmap):
    return xal_type_kind_in(ty, None, smap, dmap, None)

# Resolves a struct or ADT field type into an internal kind, defaulting untyped or opaque fields to `'aval`.
def xal_field_type_kind_in(ty, tp_env, smap, dmap):
    if (ty is None):
        return sym("aval")
    else:
        k = xal_type_kind_in(ty, tp_env, smap, dmap, True)
        if (k is None):
            return sym("aval")
        else:
            return k

# Detects whether a struct/variant field type is erased to `AVal` or drops a length guard in `_typed` despite enforcing a runtime field guard.
def xal_aval_field_guarded_p(ty, tps, tp_env, smap, dmap):
    if al_truthy(xal_t14_ref_type_p(ty)):
        return (
            xal_aval_field_guarded_p(head(tail(ty)), tps, tp_env, smap, dmap)
            if (xal_t14_ref_kind(ty, tp_env, smap, dmap) is None)
            else None
        )
    elif (ty is None):
        return None
    elif (not (xal_vec_type_len(ty) is None)):
        return True
    elif symbolp(ty):
        if ((not (tps is None)) and (not (member(ty, tps) is None))):
            return None
        else:
            s = xal_unbang_type_str(ty)
            if (al_equal(s, "any") or al_equal(s, "val") or al_equal(s, "bool") or al_equal(s, "boolean")):
                return None
            else:
                return al_bool((xal_type_kind_in(ty, tp_env, smap, dmap, None) is None))
    else:
        return al_bool((xal_type_kind_in(ty, tp_env, smap, dmap, None) is None))

# Checks whether any field in a struct or data variant has an `AVal`-erased runtime-guarded type.
def xal_any_aval_field_guarded_p(ftypes, tps, tp_env, smap, dmap):
    if (ftypes is None):
        return None
    elif al_truthy(xal_aval_field_guarded_p(head(ftypes), tps, tp_env, smap, dmap)):
        return True
    else:
        return xal_any_aval_field_guarded_p(tail(ftypes), tps, tp_env, smap, dmap)

# Resolves a monomorphic struct/variant field type into an internal kind with `'aval` fallback.
def xal_field_type_kind(ty, smap, dmap):
    return xal_field_type_kind_in(ty, None, smap, dmap)

# Renders a list of type-argument kinds as parenthesized Lean type argument strings.
def xal_kind_lean_args(ks, acc):
    if (ks is None):
        return reverse(acc)
    else:
        return xal_kind_lean_args(tail(ks), cons(xal_kind_lean_type_inner(head(ks), None), acc))

# Renders an internal type-kind descriptor to Lean 4 type syntax, parenthesizing compound types in arg position.
def xal_kind_lean_type_inner(k, top_p):
    if (pairp(k) and al_truthy(xaln_tag_p(k, sym("utd")))):
        return xal_kind_lean_type_inner(tail(k), top_p)
    elif al_truthy(xal_t14_ref_kind_p(k)):
        return ("(Subtype (α := " + xal_kind_lean_type(head(tail(k))) + ") " + head(tail(tail(k))) + ")")
    elif al_eq(k, sym("int")):
        return "Int"
    elif al_eq(k, sym("float")):
        return "Float"
    elif (al_eq(k, sym("bool")) or al_eq(k, sym("tbool"))):
        return "Bool"
    elif al_eq(k, sym("str")):
        if al_truthy(top_p):
            return "List UInt8"
        else:
            return "(List UInt8)"
    elif al_eq(k, sym("aval")):
        return "AVal"
    elif (al_eq(k, sym("i64vec")) or al_eq(k, sym("i32vec")) or al_eq(k, sym("u8vec"))):
        if al_truthy(top_p):
            return "List Int"
        else:
            return "(List Int)"
    elif al_eq(k, sym("bvec")):
        if al_truthy(top_p):
            return "List AVal"
        else:
            return "(List AVal)"
    elif (al_eq(k, sym("f32vec")) or al_eq(k, sym("f64vec"))):
        if al_truthy(top_p):
            return "List Float"
        else:
            return "(List Float)"
    elif al_truthy(xal_opt_kind_p(k)):
        inner = ("Option " + xal_kind_lean_type_inner(head(tail(k)), None))
        if al_truthy(top_p):
            return inner
        else:
            return ("(" + inner + ")")
    elif al_truthy(xal_list_kind_p(k)):
        inner = ("List " + xal_kind_lean_type_inner(head(tail(k)), None))
        if al_truthy(top_p):
            return inner
        else:
            return ("(" + inner + ")")
    elif (pairp(k) and
        (al_truthy(xaln_tag_p(k, sym("data"))) or al_truthy(xaln_tag_p(k, sym("struct"))))):
        base = xal_lean_type_ident(head(tail(k)))
        targs = xal_kind_targs(k)
        if (targs is None):
            return base
        else:
            inner = (base + " " + xal_join(xal_kind_lean_args(targs, None), " "))
            if al_truthy(top_p):
                return inner
            else:
                return ("(" + inner + ")")
    else:
        return "AVal"

# Renders a top-level internal type-kind descriptor as a Lean 4 type string.
def xal_kind_lean_type(k):
    return xal_kind_lean_type_inner(k, True)

# Translates a list of Alien type expressions into non-top-level Lean type argument strings.
def xal_type_to_lean_args(tys, tpset, smap, dmap, acc):
    if (tys is None):
        return reverse(acc)
    else:
        return xal_type_to_lean_args(tail(tys), tpset, smap, dmap, cons(xal_type_to_lean_inner(head(tys), tpset, smap, dmap, None), acc))

# Translates an Alien type expression (with generic type variables in scope) into Lean 4 type syntax.
def xal_type_to_lean_inner(ty, tpset, smap, dmap, top_p):
    if al_truthy(xal_t14_ref_type_p(ty)):
        k = xal_t14_ref_kind(ty, None, smap, dmap)
        if (k is None):
            return xal_type_to_lean_inner(head(tail(ty)), tpset, smap, dmap, top_p)
        else:
            return xal_kind_lean_type(k)
    elif (ty is None):
        return "AVal"
    elif symbolp(ty):
        if ((not (tpset is None)) and (not (member(ty, tpset) is None))):
            return xal_lean_ident(ty)
        else:
            s = xal_unbang_type_str(ty)
            if (al_equal(s, "i64") or al_equal(s, "int") or al_equal(s, "integer") or al_equal(s, "fixnum")):
                return "Int"
            elif al_equal(s, "bool"):
                return "Bool"
            elif (al_equal(s, "str") or al_equal(s, "string")):
                if al_truthy(top_p):
                    return "List UInt8"
                else:
                    return "(List UInt8)"
            elif (al_equal(s, "f64") or al_equal(s, "float")):
                return "Float"
            elif (al_equal(s, "i64-vec") or al_equal(s, "i32-vec") or al_equal(s, "u8-vec")):
                if al_truthy(top_p):
                    return "List Int"
                else:
                    return "(List Int)"
            elif (al_equal(s, "f32-vec") or al_equal(s, "f64-vec")):
                if al_truthy(top_p):
                    return "List Float"
                else:
                    return "(List Float)"
            elif al_equal(s, "list"):
                if al_truthy(top_p):
                    return "List AVal"
                else:
                    return "(List AVal)"
            elif ((not (smap is None)) and (ty in smap) and (xal_srec_all_params(smap.get(ty)) is None)):
                return xal_lean_type_ident(ty)
            elif ((not (dmap is None)) and (ty in dmap) and (xal_darec_all_params(dmap.get(ty)) is None)):
                return xal_lean_type_ident(ty)
            else:
                return "AVal"
    elif (pairp(ty) and al_truthy(xal_proper_list_p(ty)) and symbolp(head(ty))):
        hd = head(ty)
        targs = tail(ty)
        tlen = xal_proper_list_len(tail(ty))
        hs = xal_unbang_type_str(head(ty))
        if (al_equal(string_downcase(str(hd)), "list") and al_num_eq(tlen, 1)):
            inner = ("List " + xal_type_to_lean_inner(head(targs), tpset, smap, dmap, None))
            if al_truthy(top_p):
                return inner
            else:
                return ("(" + inner + ")")
        elif ((al_equal(hs, "i64-vec") or al_equal(hs, "i32-vec") or al_equal(hs, "u8-vec")) and
            al_num_eq(tlen, 1) and
            al_truthy(xal_t21c_len_slot_k_p(head(targs)))):
            if al_truthy(top_p):
                return "List Int"
            else:
                return "(List Int)"
        elif ((al_equal(hs, "f32-vec") or al_equal(hs, "f64-vec")) and
            al_num_eq(tlen, 1) and
            al_truthy(xal_t21c_len_slot_k_p(head(targs)))):
            if al_truthy(top_p):
                return "List Float"
            else:
                return "(List Float)"
        elif ((al_equal(hs, "vec") and (al_num_eq(tlen, 1) or al_num_eq(tlen, 2))) or
            ((al_equal(hs, "pvec") or al_equal(hs, "?") or al_equal(hs, "pid")) and al_num_eq(tlen, 1)) or
            ((al_equal(hs, "map") or al_equal(hs, "pair")) and al_num_eq(tlen, 2)) or
            ((al_equal(hs, "tuple") or al_equal(hs, "values")) and (tlen >= 1)) or
            (al_equal(hs, "or") and (tlen >= 2))):
            return "AVal"
        elif ((not (dmap is None)) and
            (hd in dmap) and
            al_num_eq(tlen, xal_proper_list_len(xal_darec_all_params(dmap.get(hd))))):
            base = xal_lean_type_ident(hd)
            vtargs = xal_filter_type_args(targs, xal_darec_all_params(dmap.get(hd)), None)
            astrs = xal_type_to_lean_args(vtargs, tpset, smap, dmap, None)
            if (astrs is None):
                return base
            else:
                inner = (base + " " + xal_join(astrs, " "))
                if al_truthy(top_p):
                    return inner
                else:
                    return ("(" + inner + ")")
        elif ((not (smap is None)) and
            (hd in smap) and
            al_truthy(al_at(smap.get(hd), 3)) and
            al_num_eq(tlen, xal_proper_list_len(xal_srec_all_params(smap.get(hd))))):
            base = xal_lean_type_ident(hd)
            vtargs = xal_filter_type_args(targs, xal_srec_all_params(smap.get(hd)), None)
            astrs = xal_type_to_lean_args(vtargs, tpset, smap, dmap, None)
            if (astrs is None):
                return base
            else:
                inner = (base + " " + xal_join(astrs, " "))
                if al_truthy(top_p):
                    return inner
                else:
                    return ("(" + inner + ")")
        else:
            return "AVal"
    else:
        return "AVal"

# Translates a monomorphic Alien type expression into a parenthesized Lean 4 argument-position type.
def xal_type_to_lean(ty, smap, dmap):
    return xal_type_to_lean_inner(ty, None, smap, dmap, None)

# Translates a monomorphic Alien type expression into an unparenthesized top-level Lean 4 type.
def xal_type_to_lean_top(ty, smap, dmap):
    return xal_type_to_lean_inner(ty, None, smap, dmap, True)

# Check Lean `DecidableEq` eligibility, threading the memo through recursive declarations.
def xal_type_decidable_eq_memo(ty, tpset, smap, dmap, depth, memo):
    if (depth <= 0):
        return (True, memo)
    elif (ty is None):
        return (True, memo)
    elif symbolp(ty):
        if ((not (tpset is None)) and (not (member(ty, tpset) is None))):
            return (True, memo)
        else:
            s = xal_unbang_type_str(ty)
            if (al_equal(s, "f64") or al_equal(s, "float") or al_equal(s, "f32-vec") or al_equal(s, "f64-vec")):
                return (None, memo)
            elif ((not (smap is None)) and
                (ty in smap) and
                al_truthy(al_at(smap.get(ty), 3)) and
                (xal_srec_all_params(smap.get(ty)) is None)):
                return xal_decl_decidable_eq_memo(sym("struct"), smap.get(ty), smap, dmap, al_wrap((depth - 1)), memo)
            elif ((not (dmap is None)) and (ty in dmap) and (xal_darec_all_params(dmap.get(ty)) is None)):
                return xal_decl_decidable_eq_memo(sym("data"), dmap.get(ty), smap, dmap, al_wrap((depth - 1)), memo)
            else:
                return (True, memo)
    elif (pairp(ty) and al_truthy(xal_proper_list_p(ty)) and symbolp(head(ty))):
        hd = head(ty)
        targs = tail(ty)
        tlen = xal_proper_list_len(tail(ty))
        hs = xal_unbang_type_str(head(ty))
        if (al_equal(string_downcase(str(hd)), "list") and al_num_eq(tlen, 1)):
            return xal_type_decidable_eq_memo(head(targs), tpset, smap, dmap, al_wrap((depth - 1)), memo)
        elif ((al_equal(hs, "f32-vec") or al_equal(hs, "f64-vec")) and
            al_num_eq(tlen, 1) and
            al_truthy(xal_t21c_len_slot_k_p(head(targs)))):
            return (None, memo)
        elif ((al_equal(hs, "i64-vec") or al_equal(hs, "i32-vec") or al_equal(hs, "u8-vec")) and
            al_num_eq(tlen, 1) and
            al_truthy(xal_t21c_len_slot_k_p(head(targs)))):
            return (True, memo)
        elif ((al_equal(hs, "vec") and (al_num_eq(tlen, 1) or al_num_eq(tlen, 2))) or
            ((al_equal(hs, "pvec") or al_equal(hs, "?") or al_equal(hs, "pid")) and al_num_eq(tlen, 1)) or
            ((al_equal(hs, "map") or al_equal(hs, "pair")) and al_num_eq(tlen, 2)) or
            ((al_equal(hs, "tuple") or al_equal(hs, "values")) and (tlen >= 1)) or
            (al_equal(hs, "or") and (tlen >= 2))):
            return (True, memo)
        elif ((not (smap is None)) and
            (hd in smap) and
            al_truthy(al_at(smap.get(hd), 3)) and
            al_num_eq(tlen, xal_proper_list_len(xal_srec_all_params(smap.get(hd))))):
            vtargs = xal_filter_type_args(targs, xal_srec_all_params(smap.get(hd)), None)
            ok, next = xal_decl_decidable_eq_memo(sym("struct"), smap.get(hd), smap, dmap, al_wrap((depth - 1)), memo)
            if al_truthy(ok):
                return xal_all_decidable_eq_memo(vtargs, tpset, smap, dmap, al_wrap((depth - 1)), next)
            else:
                return (None, next)
        elif ((not (dmap is None)) and
            (hd in dmap) and
            al_num_eq(tlen, xal_proper_list_len(xal_darec_all_params(dmap.get(hd))))):
            vtargs = xal_filter_type_args(targs, xal_darec_all_params(dmap.get(hd)), None)
            ok, next = xal_decl_decidable_eq_memo(sym("data"), dmap.get(hd), smap, dmap, al_wrap((depth - 1)), memo)
            if al_truthy(ok):
                return xal_all_decidable_eq_memo(vtargs, tpset, smap, dmap, al_wrap((depth - 1)), next)
            else:
                return (None, next)
        else:
            return (True, memo)
    else:
        return (True, memo)

# Cache completed declaration checks only. Remaining depth preserves the original cycle cutoff.
# Fields use the declaration's own type parameters; caller type arguments are checked separately.
def xal_decl_decidable_eq_memo(tag, rec, smap, dmap, depth, memo):
    key = [tag, al_at(rec, 0), depth]
    hit = memo.get(key)
    if (hit is None):
        ok, next = (
    xal_all_decidable_eq_memo(al_at(rec, 2), al_at(rec, 4), smap, dmap, depth, memo)
    if al_eq(tag, sym("struct"))
    else xal_data_decidable_eq_memo(al_at(rec, 1), al_at(rec, 2), smap, dmap, depth, memo)
)
        return (ok, map_put(next, key, (sym("yes") if al_truthy(ok) else sym("no"))))
    else:
        return (al_eq(hit, sym("yes")), memo)

# Check every field in order, keeping memo entries from earlier siblings.
def xal_all_decidable_eq_memo(ftypes, tpset, smap, dmap, depth, memo):
    if (ftypes is None):
        return (True, memo)
    else:
        ok, next = xal_type_decidable_eq_memo(head(ftypes), tpset, smap, dmap, depth, memo)
        if al_truthy(ok):
            return xal_all_decidable_eq_memo(tail(ftypes), tpset, smap, dmap, depth, next)
        else:
            return (None, next)

# Check equality eligibility for the fields of a struct using a fresh memo.
def xal_all_decidable_eq_p_with(ftypes, tpset, smap, dmap, depth):
    ok, _memo = xal_all_decidable_eq_memo(ftypes, tpset, smap, dmap, depth, {})
    return ok

# Checks whether all instantiated type-argument kinds support faithful structural `DecidableEq` (excluding bool/float).
def xal_kind_list_decidable_eq_p(ks, smap, dmap):
    if (ks is None):
        return True
    elif (al_eq(head(ks), sym("bool")) or al_eq(head(ks), sym("tbool"))):
        return None
    elif al_truthy(xal_kind_decidable_eq_p(head(ks), smap, dmap)):
        return xal_kind_list_decidable_eq_p(tail(ks), smap, dmap)
    else:
        return None

# Does a (struct/data) type expression mention `bool` anywhere (transitively)?  Stored bools may hold
# any truthy value at runtime, so structural equality over them is not modelled by Lean Bool equality.
def xal_tyexpr_has_bool_p(ty, smap, dmap, depth):
    if (depth <= 0):
        return True
    elif (ty is None):
        return None
    elif symbolp(ty):
        s = xal_unbang_type_str(ty)
        if al_equal(s, "bool"):
            return True
        elif ((not (smap is None)) and (ty in smap) and al_truthy(al_at(smap.get(ty), 3))):
            return xal_tyexpr_list_has_bool_p(al_at(smap.get(ty), 2), smap, dmap, al_wrap((depth - 1)))
        elif ((not (dmap is None)) and (ty in dmap)):
            return xal_variants_have_bool_p(al_at(dmap.get(ty), 1), smap, dmap, al_wrap((depth - 1)))
        else:
            return None
    elif pairp(ty):
        return al_or(
            xal_tyexpr_has_bool_p(head(ty), smap, dmap, depth),
            lambda: xal_tyexpr_has_bool_p(tail(ty), smap, dmap, depth)
        )
    else:
        return None

# Checks whether any type expression in a list transitively contains a `bool` field.
def xal_tyexpr_list_has_bool_p(tys, smap, dmap, depth):
    if (tys is None):
        return None
    elif al_truthy(xal_tyexpr_has_bool_p(head(tys), smap, dmap, depth)):
        return True
    else:
        return xal_tyexpr_list_has_bool_p(tail(tys), smap, dmap, depth)

# Checks whether any variant of a `data` declaration transitively stores a `bool` field.
def xal_variants_have_bool_p(vs, smap, dmap, depth):
    if (vs is None):
        return None
    elif al_truthy(xal_tyexpr_list_has_bool_p(al_at(head(vs), 2), smap, dmap, depth)):
        return True
    else:
        return xal_variants_have_bool_p(tail(vs), smap, dmap, depth)

# Determines whether an internal type kind has sound Lean structural equality matching runtime `equal`.
def xal_kind_decidable_eq_p(k, smap, dmap):
    if (al_eq(k, sym("float")) or
        al_eq(k, sym("f32vec")) or
        al_eq(k, sym("f64vec")) or
        al_eq(k, sym("tbool"))):
        return None
    elif al_truthy(xal_list_kind_p(k)):
        return (
            (
                xal_kind_decidable_eq_p(head(tail(k)), smap, dmap)
                if (not al_eq(head(tail(k)), sym("tbool")))
                else None
            )
            if (not al_eq(head(tail(k)), sym("bool")))
            else None
        )
    elif (pairp(k) and al_truthy(xaln_tag_p(k, sym("struct")))):
        sn = head(tail(k))
        targs = xal_kind_targs(k)
        if ((not (smap is None)) and (sn in smap)):
            return (
                (
                    xal_kind_list_decidable_eq_p(targs, smap, dmap)
                    if al_truthy(xal_all_decidable_eq_p_with(al_at(smap.get(sn), 2), al_at(smap.get(sn), 4), smap, dmap, 16))
                    else None
                )
                if (not al_truthy(xal_tyexpr_list_has_bool_p(al_at(smap.get(sn), 2), smap, dmap, 16)))
                else None
            )
        else:
            return None
    elif (pairp(k) and al_truthy(xaln_tag_p(k, sym("data")))):
        tn = head(tail(k))
        targs = xal_kind_targs(k)
        if ((not (dmap is None)) and (tn in dmap)):
            return (
                (
                    xal_kind_list_decidable_eq_p(targs, smap, dmap)
                    if al_truthy(xal_data_decidable_eq_p_with(al_at(dmap.get(tn), 1), al_at(dmap.get(tn), 2), smap, dmap, 16))
                    else None
                )
                if (not al_truthy(xal_variants_have_bool_p(al_at(dmap.get(tn), 1), smap, dmap, 16)))
                else None
            )
        else:
            return None
    else:
        return True

# Formats parameter types into arrow-separated segments for Lean `/-- Alien type: ... -/` doc comments.
def xal_fmt_doc_params_loop(params: XalSymlist, ptypes: list[Any], tpset, smap, dmap, acc: XalStrlist) -> XalStrlist:
    if (params is None):
        return reverse(acc)
    else:
        pn = xal_lean_ident(head(params))
        pt = al_list_head_or(ptypes, None)
        pt_str = xal_type_to_lean_inner(pt, tpset, smap, dmap, True)
        seg = ("(" + pn + " : " + pt_str + ") -> ")
        return xal_fmt_doc_params_loop(tail(params), (tail(ptypes) if pairp(ptypes) else None), tpset, smap, dmap, cons(seg, acc))

# Emits a Lean doc comment recording the original Alien type signature above typed `AVal` definitions.
def xal_emit_defun_doc(d, smap, dmap):
    if (al_at(d, 5) is None):
        return ""
    else:
        params = al_at(d, 1)
        ptypes = al_at(d, 3)
        ret_ty = al_at(d, 4)
        tpset = al_at(d, 12)
        psegs = xal_fmt_doc_params_loop(params, ptypes, tpset, smap, dmap, None)
        rstr = xal_type_to_lean_inner(ret_ty, tpset, smap, dmap, True)
        return ("/-- Alien type: " + bytes_concat(psegs) + rstr + " -/\n")

# Typed / Untyped Defstruct & Inductive Data ADT Emission
# Formats generic type parameters as Lean `(T : Type)` declaration binders.
def xal_fmt_tparam_binders_loop(tps, acc):
    if (tps is None):
        return bytes_concat(reverse(acc))
    else:
        return xal_fmt_tparam_binders_loop(tail(tps), cons((" (" + xal_lean_ident(head(tps)) + " : Type)"), acc))

# Formats generic type parameters as space-prefixed type arguments for inductive return signatures.
def xal_fmt_tparam_app_loop(tps, acc):
    if (tps is None):
        return bytes_concat(reverse(acc))
    else:
        return xal_fmt_tparam_app_loop(tail(tps), cons((" " + xal_lean_ident(head(tps))), acc))

# Emits Lean `structure` field declarations (`field : LeanType`) for a typed `defstruct`.
def xal_struct_field_lines(fields: XalSymlist, ftypes: list[Any], tpset, smap, dmap, acc: XalStrlist) -> str:
    if (fields is None):
        return bytes_concat(reverse(acc))
    else:
        fn = xal_lean_ident(head(fields))
        ft = al_list_head_or(ftypes, None)
        lt = xal_type_to_lean_inner(ft, tpset, smap, dmap, True)
        ln = ("  " + fn + " : " + lt + "\n")
        return xal_struct_field_lines(tail(fields), (tail(ftypes) if pairp(ftypes) else None), tpset, smap, dmap, cons(ln, acc))

# Encodes struct field names as Lean parameter variables for the `AVal` vector constructor.
def xal_struct_mk_elems(fields: XalSymlist, acc: XalStrlist) -> XalStrlist:
    return xal_rev_append(acc, xal_list_map((lambda f: xal_lean_var(f)), fields))

# Emits `AVal` struct getter (`aVecRef`) and type-guarded functional updater (`aVecSet`) definitions using AOT's layout guard.
def xal_struct_acc_fns(sn, gpred, fields, ftypes, allow_big, tenv_s, idx, acc):
    if (fields is None):
        return bytes_concat(reverse(acc))
    else:
        aname = xal_lean_ident(xal_struct_op_sym_get(sn, head(fields)))
        uname = xal_lean_ident(xal_struct_op_sym_set(sn, head(fields)))
        istr = str(idx)
        ft = al_list_head_or(ftypes, None)
        rref = ("(aVecRef v (AVal.int " + istr + "))")
        rbody = (rref if al_truthy(allow_big) else xal_aval_wrap_ret_guard_def(ft, rref, tenv_s))
        adef = ("@[simp] def " + aname + " (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int " + istr + ") | _ => aGuardTy (" + gpred + " v) v " + rbody + "\n")
        setv = ("(aVecSet v (AVal.int " + istr + ") nv)")
        uinner = xal_aval_wrap_val_guard(ft, "nv", setv, tenv_s, allow_big)
        udef = ("@[simp] def " + uname + " (v : AVal) (nv : AVal) : AVal := aGuardTy (" + gpred + " v) v " + uinner + "\n")
        return xal_struct_acc_fns(sn, gpred, tail(fields), (tail(ftypes) if pairp(ftypes) else None), allow_big, tenv_s, al_wrap((idx + 1)), cons(udef, cons(adef, acc)))

# Builds a list of `_` wildcard patterns matching the field arity of a struct type predicate.
def xal_struct_wilds(n: int, acc: XalStrlist) -> XalStrlist:
    if (n <= 0):
        return acc
    else:
        return xal_struct_wilds(al_wrap((n - 1)), cons("_", acc))

# Emits a Lean `structure` (when typed) plus `AVal` constructor, predicate, getters, and `-with-` updaters.
def xal_emit_struct(srec, smap, dmap):
    sn = al_at(srec, 0)
    pname = xal_lean_type_ident(sn)
    fields = al_at(srec, 1)
    ftypes = al_at(srec, 2)
    has_t = al_at(srec, 3)
    tparams = al_at(srec, 4)
    tp_bind = xal_fmt_tparam_binders_loop(tparams, None)
    tag = ("__struct_" + str(sn))
    nf = xal_proper_list_len(fields)
    sdef = (
        (
            lambda der:
                ("structure " + pname + tp_bind + " where\n" + xal_struct_field_lines(fields, ftypes, tparams, smap, dmap, None) + "  " + der)
        )((
                "deriving Repr, DecidableEq\n\n"
                if al_truthy(xal_all_decidable_eq_p_with(ftypes, tparams, smap, dmap, 16))
                else "deriving Repr\n\n"
            ))
        if al_truthy(has_t)
        else ""
    )
    mk_lname = xal_lean_ident(xal_struct_op_sym_make(sn))
    p_lname = xal_lean_ident(xal_struct_op_sym_pred(sn))
    mk_pstr = xal_fmt_params_loop(fields, "AVal", None)
    field_vars = xal_struct_mk_elems(fields, None)
    tenv_s = [smap, dmap, None, None, tparams]
    is_raw_i64 = xal_struct_raw_i64_p(srec)
    is_raw_f64 = xal_struct_raw_f64_p(srec)
    allow_big = is_raw_i64
    mk_val = (("(AVal.rawStruct 0 " + xal_lean_str(tag) + " [" + xal_join(field_vars, ", ") + "])") if al_truthy(is_raw_i64) else (("(AVal.rawStruct 1 " + xal_lean_str(tag) + " [" + xal_join(field_vars, ", ") + "])") if al_truthy(is_raw_f64) else ("(AVal.vec [" + xal_join(cons(("AVal.sym " + xal_lean_str(tag)), field_vars), ", ") + "])")))
    mk_body = xal_field_conds(ftypes, field_vars, mk_val, tenv_s, allow_big)
    mk_def = (
        ("@[simp] def " + mk_lname + " : AVal := " + mk_body + "\n")
        if al_num_eq(al_len(mk_pstr), 0)
        else ("@[simp] def " + mk_lname + " " + mk_pstr + " : AVal := " + mk_body + "\n")
    )
    wilds = xal_struct_wilds(nf, None)
    pat_elems = cons(("AVal.sym " + xal_lean_str(tag)), wilds)
    p_def = (("@[simp] def " + p_lname + " : AVal -> AVal\n" + "  | AVal.rawStruct 0 " + xal_lean_str(tag) + " [" + xal_join(wilds, ", ") + "] => aTrue\n" + "  | _ => AVal.nil\n") if al_truthy(is_raw_i64) else (("@[simp] def " + p_lname + " : AVal -> AVal\n" + "  | AVal.rawStruct 1 " + xal_lean_str(tag) + " [" + xal_join(wilds, ", ") + "] => aTrue\n" + "  | _ => AVal.nil\n") if al_truthy(is_raw_f64) else ("@[simp] def " + p_lname + " : AVal -> AVal\n" + "  | AVal.vec [" + xal_join(pat_elems, ", ") + "] => aTrue\n" + "  | _ => AVal.nil\n")))
    gpred = xal_struct_guard_pred(sn, srec)
    fdefs = xal_struct_acc_fns(sn, gpred, fields, ftypes, allow_big, tenv_s, 1, None)
    if al_truthy(xal_t21a_nt_srec_p(srec)):
        return (sdef + xal_t21a_emit_nt_aval(srec, smap, dmap))
    else:
        return (sdef + mk_def + p_def + fdefs + "\n")

# Formats an ADT variant's fields as Lean `(field : Type)` ctor params, renaming a binder that spells a type
# parameter (it would capture it in the result type, e.g. `(Err (err err))`; fields are positional).
def xal_data_ctor_params(fields: XalSymlist, ftypes: list[Any], tpset, smap, dmap, acc: XalStrlist) -> XalStrlist:
    if (fields is None):
        return reverse(acc)
    else:
        fn0 = xal_lean_ident(head(fields))
        fn = (("__xal_f_" + fn0) if al_truthy(xal_tparam_ident_clash_p(fn0, tpset)) else fn0)
        ft = al_list_head_or(ftypes, None)
        lt = xal_type_to_lean_inner(ft, tpset, smap, dmap, True)
        seg = ("(" + fn + " : " + lt + ")")
        return xal_data_ctor_params(tail(fields), (tail(ftypes) if pairp(ftypes) else None), tpset, smap, dmap, cons(seg, acc))

# Does a Lean identifier coincide with the Lean name of one of a declaration's type parameters?
def xal_tparam_ident_clash_p(ident, tps):
    if (not pairp(tps)):
        return None
    elif al_equal(ident, xal_lean_ident(head(tps))):
        return True
    else:
        return xal_tparam_ident_clash_p(ident, tail(tps))

# Emits all `| Ctor ... : TypeName` constructor lines of a Lean `inductive` ADT declaration.
def xal_data_variant_lines(tret_str, vs, tpset, smap, dmap, acc):
    if (vs is None):
        return bytes_concat(reverse(acc))
    else:
        v = head(vs)
        vn = xal_lean_variant_ident(al_at(v, 0))
        fields = al_at(v, 1)
        ftypes = al_at(v, 2)
        pstrs = xal_data_ctor_params(fields, ftypes, tpset, smap, dmap, None)
        line = (
            ("  | " + vn + " : " + tret_str + "\n")
            if (pstrs is None)
            else ("  | " + vn + " " + xal_join(pstrs, " ") + " : " + tret_str + "\n")
        )
        return xal_data_variant_lines(tret_str, tail(vs), tpset, smap, dmap, cons(line, acc))

# Check all variants, sharing completed type checks across their fields.
def xal_data_decidable_eq_memo(vs, tpset, smap, dmap, depth, memo):
    if (vs is None):
        return (True, memo)
    else:
        ok, next = xal_all_decidable_eq_memo(al_at(head(vs), 2), tpset, smap, dmap, depth, memo)
        if al_truthy(ok):
            return xal_data_decidable_eq_memo(tail(vs), tpset, smap, dmap, depth, next)
        else:
            return (None, next)

# Check equality eligibility for an inductive type using a fresh memo.
def xal_data_decidable_eq_p_with(vs, tpset, smap, dmap, depth):
    ok, _memo = xal_data_decidable_eq_memo(vs, tpset, smap, dmap, depth, {})
    return ok

# Emits a Lean `inductive` declaration (with `Repr` and optional `DecidableEq`) for an Alien `data` type.
def xal_emit_data(darec, smap, dmap):
    tn = al_at(darec, 0)
    tname_str = xal_lean_type_ident(tn)
    vs = al_at(darec, 1)
    tparams = al_at(darec, 2)
    tp_bind = xal_fmt_tparam_binders_loop(tparams, None)
    tret_str = (tname_str + xal_fmt_tparam_app_loop(tparams, None))
    der = (
        "  deriving Repr, DecidableEq\n\n"
        if al_truthy(xal_data_decidable_eq_p_with(vs, tparams, smap, dmap, 16))
        else "  deriving Repr\n\n"
    )
    return ("inductive " + tname_str + tp_bind + " where\n" + xal_data_variant_lines(tret_str, vs, tparams, smap, dmap, None) + der)

# Emits all topologically sorted struct and data declarations in dependency order.
def xal_emit_type_decls_loop(tdecls, smap, dmap, acc):
    if (tdecls is None):
        return bytes_concat(reverse(acc))
    else:
        td = head(tdecls)
        s = (
            xal_emit_data(tail(td), smap, dmap)
            if al_truthy(xaln_tag_p(td, sym("data")))
            else xal_emit_struct(tail(td), smap, dmap)
        )
        return xal_emit_type_decls_loop(tail(tdecls), smap, dmap, cons(s, acc))

# Non-zero divisor tracking inside vt (integer keys 0=nz-int, 1=nz-fx, disjoint from symbol keys)
# Retrieves the map of symbols proven nonzero (either unbounded int or mod-2^61 fixnum) from the value-typing env.
def xal_vt_get_nz_map(vt: dict[Any, Any], is_fx: bool) -> dict[Any, Any]:
    return al_map_get_or(vt, (1 if al_truthy(is_fx) else 0), {})

# Tests whether a variable symbol is statically known to be nonzero in the current branch.
def xal_vt_is_nz_p(vt: dict[Any, Any], sym_2: Any, is_fx: bool) -> bool:
    return (symbolp(sym_2) and al_bool((sym_2 in xal_vt_get_nz_map(vt, is_fx))))

# Records that a variable symbol is proven nonzero under the current branch condition.
def xal_vt_mark_nz(vt: dict[Any, Any], sym_2: Any, is_fx: bool) -> dict[Any, Any]:
    k = (1 if al_truthy(is_fx) else 0)
    return map_put(vt, k, map_put(xal_vt_get_nz_map(vt, is_fx), sym_2, True))

# Retrieves the map of variables proven to lie inside the 61-bit signed fixnum range from `vt`.
def xal_vt_get_fix_map(vt: dict[Any, Any]) -> dict[Any, Any]:
    return al_map_get_or(vt, 2, {})

# Tests whether a variable is statically known to be a valid 61-bit fixnum.
def xal_vt_is_fix_p(vt: dict[Any, Any], sym_2: Any) -> bool:
    return (symbolp(sym_2) and al_bool((sym_2 in xal_vt_get_fix_map(vt))))

# Records that a variable is proven to be within the 61-bit signed fixnum range.
def xal_vt_mark_fix(vt: dict[Any, Any], sym_2: Any) -> dict[Any, Any]:
    return map_put(vt, 2, map_put(xal_vt_get_fix_map(vt), sym_2, True))

# Records that a variable's declared type is the exact arbitrary-precision `int`, which carries NO fix61
# range: such a variable may hold a bigint at runtime, so no wrap/trap assumption is available for it.
def xal_vt_mark_exact_int(vt: dict[Any, Any], sym_2: Any) -> dict[Any, Any]:
    return map_put(vt, 16, map_put(al_map_get_or(vt, 16, {}), sym_2, True))

# Tests whether a variable was declared with the exact arbitrary-precision `int` type.
def xal_vt_is_exact_int_p(vt: dict[Any, Any], sym_2: Any) -> bool:
    return (symbolp(sym_2) and al_bool((sym_2 in al_map_get_or(vt, 16, {}))))

# Vector bounds & integer interval tracking inside vt (integer keys:
# 3=nonneg, 4=cap-ok(i64vec), 5=lt-vlen/lt-sym alist, 6=vlen-min map,
# 7=vlen-alias alist, 9=int-bounds map, 10=le-vlen/le-sym alist,
# 11=vlen-exact map, 12=eq-vlen-pairs alist, 13=vlen-sym map, 14=fn ret-vlens map,
# 15=i64-returning typed fns map)
# Maximum safe element count (2^25) accepted for `i64-vec-make` without risking runtime allocation traps.
def xal_i64vec_max_len():
    return 33554432

# Maximum safe element count accepted for `i32-vec-make` in typed vector bounds tracking.
def xal_i32vec_max_len():
    return 134217724

# Maximum safe element count accepted for `f32-vec-make` in typed vector bounds tracking.
def xal_f32vec_max_len():
    return 134217724

# Maximum safe element count (2^28) accepted for `u8-vec-make` in typed vector bounds tracking.
def xal_u8vec_max_len():
    return 268435456

# Lowest packed i64 lane, used to bound writes and reads in the extractor.
def xal_i64_min_val():
    return -9223372036854775808

# Highest packed i64 lane, used to bound writes and reads in the extractor.
def xal_i64_max_val():
    return 9223372036854775807

# Minimum signed 32-bit integer value (-2^31) used by i32 interval and wrapping checks.
def xal_i32_min_val():
    return (0 - 2147483648)

# Maximum signed 32-bit integer value (2^31 - 1) used by i32 interval and wrapping checks.
def xal_i32_max_val():
    return 2147483647

# Fetches a keyed sub-map from the `vt` refinement environment, defaulting to an empty map.
def xal_vt_get_map_k(vt: dict[Any, Any], k: int) -> dict[Any, Any]:
    return al_map_get_or(vt, k, {})

# Fetches a keyed association list (e.g. `<`/`<=` length relations) from the `vt` refinement environment.
def xal_vt_get_list_k(vt, k):
    return vt.get(k)

# Tests whether a variable is statically known to be non-negative in `vt`.
def xal_vt_is_nonneg_p(vt, sym_2):
    return (symbolp(sym_2) and al_bool((sym_2 in xal_vt_get_map_k(vt, 3))))

# Records a non-negativity fact for a variable in `vt`.
def xal_vt_mark_nonneg(vt, sym_2):
    return map_put(vt, 3, map_put(xal_vt_get_map_k(vt, 3), sym_2, True))

# Tests whether a variable is known to be within the safe `i64-vec` capacity cap.
def xal_vt_is_cap_ok_p(vt, sym_2):
    return (symbolp(sym_2) and al_bool((sym_2 in xal_vt_get_map_k(vt, 4))))

# Marks a variable as bounded below the `i64-vec` allocation limit.
def xal_vt_mark_cap_ok(vt, sym_2):
    return map_put(vt, 4, map_put(xal_vt_get_map_k(vt, 4), sym_2, True))

# Checks whether an `(a . b)` symbol pair appears in a relational fact list.
def xal_alist_has_pair_p(xs, a, b):
    if (xs is None):
        return None
    else:
        p = head(xs)
        if (al_truthy(xaln_tag_p(p, a)) and al_eq(tail(p), b)):
            return True
        else:
            return xal_alist_has_pair_p(tail(xs), a, b)

# Drops every relational pair mentioning a shadowed symbol from a `vt` association list.
def xal_alist_drop_sym(xs, sym_2, acc):
    if (xs is None):
        return reverse(acc)
    else:
        p = head(xs)
        if (al_truthy(xaln_tag_p(p, sym_2)) or al_eq(tail(p), sym_2)):
            return xal_alist_drop_sym(tail(xs), sym_2, acc)
        else:
            return xal_alist_drop_sym(tail(xs), sym_2, cons(p, acc))

# Looks up the target symbol associated with a key in a `vt` association list (e.g. vector length aliases).
def xal_alist_get_sym(xs, sym_2):
    if (xs is None):
        return None
    elif al_truthy(xaln_tag_p(head(xs), sym_2)):
        return tail(head(xs))
    else:
        return xal_alist_get_sym(tail(xs), sym_2)

# Records the strict inequality `isym < len(vsym)` (or `isym < sym`) in `vt` for vector bounds proofs.
def xal_vt_mark_lt_vlen(vt, isym, vsym):
    xs = xal_vt_get_list_k(vt, 5)
    if al_truthy(xal_alist_has_pair_p(xs, isym, vsym)):
        return vt
    else:
        return map_put(vt, 5, cons(cons(isym, vsym), xs))

# Queries whether `isym` is statically known to be strictly less than `vsym`'s length.
def xal_vt_is_lt_vlen_p(vt, isym, vsym):
    return (
        (xal_alist_has_pair_p(xal_vt_get_list_k(vt, 5), isym, vsym) if symbolp(vsym) else None)
        if symbolp(isym)
        else None
    )

# Records the non-strict inequality `isym <= len(vsym)` (or `isym <= sym`) in `vt`.
def xal_vt_mark_le_vlen(vt, isym, vsym):
    xs = xal_vt_get_list_k(vt, 10)
    if al_truthy(xal_alist_has_pair_p(xs, isym, vsym)):
        return vt
    else:
        return map_put(vt, 10, cons(cons(isym, vsym), xs))

# Queries whether `isym` is known to be `<=` (or `<`) `vsym`'s length.
def xal_vt_is_le_vlen_p(vt, isym, vsym):
    return (
        (
            al_or(
                xal_alist_has_pair_p(xal_vt_get_list_k(vt, 10), isym, vsym),
                lambda: xal_alist_has_pair_p(xal_vt_get_list_k(vt, 5), isym, vsym)
            )
            if symbolp(vsym)
            else None
        )
        if symbolp(isym)
        else None
    )

# Returns the statically known minimum length of a vector symbol, defaulting to 0.
def xal_vt_get_vlen_min(vt, vsym):
    if (not symbolp(vsym)):
        return 0
    else:
        v = (xal_vt_get_map_k(vt, 6)).get(vsym)
        if (v is None):
            return 0
        else:
            return v

# Tightens the known minimum length of a vector symbol monotonically in `vt`.
def xal_vt_mark_vlen_min(vt, vsym, k):
    m = xal_vt_get_map_k(vt, 6)
    cur = m.get(vsym)
    best = (cur if ((not (cur is None)) and (cur >= k)) else k)
    return map_put(vt, 6, map_put(m, vsym, best))

# Returns the statically known exact length of a vector symbol, or nil if unknown.
def xal_vt_get_vlen_exact(vt, vsym):
    if (not symbolp(vsym)):
        return None
    else:
        return (xal_vt_get_map_k(vt, 11)).get(vsym)

# Records an exact known length for a vector symbol and updates its minimum-length bound.
def xal_vt_mark_vlen_exact(vt, vsym, k):
    vt1 = xal_vt_mark_vlen_min(vt, vsym, k)
    return map_put(vt1, 11, map_put(xal_vt_get_map_k(vt1, 11), vsym, k))

# Records that a bound vector symbol shares the same length as an existing base vector symbol.
def xal_vt_mark_vlen_alias(vt, asym, tsym):
    xs = xal_vt_get_list_k(vt, 7)
    return map_put(vt, 7, cons(cons(asym, tsym), xs))

# Records that two vector symbols have equal length and propagates any known exact length between them.
def xal_vt_mark_eq_vlen(vt, a, b):
    if ((not symbolp(a)) or (not symbolp(b)) or al_eq(a, b)):
        return vt
    else:
        xs = xal_vt_get_list_k(vt, 12)
        vt1 = (
            vt
            if (al_truthy(xal_alist_has_pair_p(xs, a, b)) or al_truthy(xal_alist_has_pair_p(xs, b, a)))
            else map_put(vt, 12, cons(cons(a, b), xs))
        )
        ea = xal_vt_get_vlen_exact(vt1, a)
        eb = xal_vt_get_vlen_exact(vt1, b)
        if (not (ea is None)):
            return xal_vt_mark_vlen_exact(vt1, b, ea)
        elif (not (eb is None)):
            return xal_vt_mark_vlen_exact(vt1, a, eb)
        else:
            return vt1

# Returns the integer variable symbol known to equal a vector's length, if any.
def xal_vt_get_vlen_sym(vt, vsym):
    if (not symbolp(vsym)):
        return None
    else:
        return (xal_vt_get_map_k(vt, 13)).get(vsym)

# Links a vector with every other vector bound to the same symbolic length variable via `eq-vlen`.
def xal_vt_link_vlen_sym_loop(keys, m, vsym, lsym, vt):
    if (keys is None):
        return vt
    else:
        k = head(keys)
        vt1 = (xal_vt_mark_eq_vlen(vt, vsym, k) if ((not al_eq(k, vsym)) and al_eq(m.get(k), lsym)) else vt)
        return xal_vt_link_vlen_sym_loop(tail(keys), m, vsym, lsym, vt1)

# Associates a vector with its symbolic length variable and equates it with peer vectors sharing that variable.
def xal_vt_mark_vlen_sym(vt, vsym, lsym):
    if ((not symbolp(vsym)) or (not symbolp(lsym))):
        return vt
    else:
        m = xal_vt_get_map_k(vt, 13)
        m1 = map_put(m, vsym, lsym)
        vt1 = map_put(vt, 13, m1)
        return xal_vt_link_vlen_sym_loop(map_keys(m1), m1, vsym, lsym, vt1)

# Returns the `(lo . hi)` integer interval for a symbol, incorporating nonneg and capacity flags.
def xal_vt_get_ibound(vt, sym_2):
    if (not symbolp(sym_2)):
        return cons(None, None)
    else:
        b = (xal_vt_get_map_k(vt, 9)).get(sym_2)
        lo0 = (None if (b is None) else head(b))
        hi0 = (None if (b is None) else tail(b))
        lo1 = (0 if ((lo0 is None) and al_truthy(xal_vt_is_nonneg_p(vt, sym_2))) else lo0)
        hi1 = (xal_i64vec_max_len() if ((hi0 is None) and al_truthy(xal_vt_is_cap_ok_p(vt, sym_2))) else hi0)
        return cons(lo1, hi1)

# Intersects a symbol's integer interval with `[nlo, nhi]` and updates derived nonneg and capacity flags.
def xal_vt_refine_ibound(vt, sym_2, nlo, nhi):
    if (not symbolp(sym_2)):
        return vt
    else:
        cur = xal_vt_get_ibound(vt, sym_2)
        clo = head(cur)
        chi = tail(cur)
        lo = (clo if (nlo is None) else (nlo if (clo is None) else (clo if (clo >= nlo) else nlo)))
        hi = (chi if (nhi is None) else (nhi if (chi is None) else (chi if (chi <= nhi) else nhi)))
        vt1 = map_put(vt, 9, map_put(xal_vt_get_map_k(vt, 9), sym_2, cons(lo, hi)))
        vt2 = (xal_vt_mark_nonneg(vt1, sym_2) if ((not (lo is None)) and (lo >= 0)) else vt1)
        if ((not (hi is None)) and (hi <= xal_i64vec_max_len())):
            return xal_vt_mark_cap_ok(vt2, sym_2)
        else:
            return vt2

# Removes any `vlen-sym` entry whose vector key or length-variable value is shadowed by a new binding.
def xal_map_drop_vlen_sym_val(keys, m, sym_2, acc):
    if (keys is None):
        return acc
    else:
        k = head(keys)
        v = m.get(k)
        if (al_eq(k, sym_2) or al_eq(v, sym_2)):
            return xal_map_drop_vlen_sym_val(tail(keys), m, sym_2, acc)
        else:
            return xal_map_drop_vlen_sym_val(tail(keys), m, sym_2, map_put(acc, k, v))

# Invalidates all refinement facts (nonzero, fixnum, bounds, length aliases) mentioning a newly shadowed variable.
def xal_vt_clear_nz(vt, sym_2):
    m0 = xal_vt_get_nz_map(vt, None)
    m1 = xal_vt_get_nz_map(vt, True)
    m2 = xal_vt_get_fix_map(vt)
    m3 = xal_vt_get_map_k(vt, 3)
    m4 = xal_vt_get_map_k(vt, 4)
    l5 = xal_vt_get_list_k(vt, 5)
    m6 = xal_vt_get_map_k(vt, 6)
    l7 = xal_vt_get_list_k(vt, 7)
    m9 = xal_vt_get_map_k(vt, 9)
    l10 = xal_vt_get_list_k(vt, 10)
    m11 = xal_vt_get_map_k(vt, 11)
    l12 = xal_vt_get_list_k(vt, 12)
    m13 = xal_vt_get_map_k(vt, 13)
    vt1 = (map_put(vt, 0, map_del(m0, sym_2)) if (sym_2 in m0) else vt)
    vt2 = (map_put(vt1, 1, map_del(m1, sym_2)) if (sym_2 in m1) else vt1)
    vt3 = (map_put(vt2, 2, map_del(m2, sym_2)) if (sym_2 in m2) else vt2)
    vt4 = (map_put(vt3, 3, map_del(m3, sym_2)) if (sym_2 in m3) else vt3)
    vt5 = (map_put(vt4, 4, map_del(m4, sym_2)) if (sym_2 in m4) else vt4)
    vt6 = (vt5 if (l5 is None) else map_put(vt5, 5, xal_alist_drop_sym(l5, sym_2, None)))
    vt7 = (map_put(vt6, 6, map_del(m6, sym_2)) if (sym_2 in m6) else vt6)
    vt8 = (vt7 if (l7 is None) else map_put(vt7, 7, xal_alist_drop_sym(l7, sym_2, None)))
    vt9 = (map_put(vt8, 9, map_del(m9, sym_2)) if (sym_2 in m9) else vt8)
    vt10 = (vt9 if (l10 is None) else map_put(vt9, 10, xal_alist_drop_sym(l10, sym_2, None)))
    vt11 = (map_put(vt10, 11, map_del(m11, sym_2)) if (sym_2 in m11) else vt10)
    vt12 = (vt11 if (l12 is None) else map_put(vt11, 12, xal_alist_drop_sym(l12, sym_2, None)))
    vt13 = (
        vt12
        if (map_keys(m13) is None)
        else map_put(vt12, 13, xal_map_drop_vlen_sym_val(map_keys(m13), m13, sym_2, {}))
    )
    vt14 = xal_t18_vt_clear(vt13, sym_2)
    if (sym_2 in vt14):
        return map_del(vt14, sym_2)
    else:
        return vt14

# Clears refinement facts for a list of newly bound symbols to keep lexical shadowing sound.
def xal_vt_clear_syms(vt, syms):
    if (syms is None):
        return vt
    else:
        return xal_vt_clear_syms(xal_vt_clear_nz(vt, head(syms)), tail(syms))

# Binds a variable to a type kind in `vt` after clearing stale refinement facts for that symbol.
def xal_vt_put_var(vt, sym_2, kind):
    return map_put(xal_vt_clear_nz(vt, sym_2), sym_2, kind)

# Returns the maximum runtime element capacity associated with a typed vector length primitive.
def xal_vec_len_op_max(hd):
    if al_eq(hd, sym("i64-vec-len")):
        return xal_i64vec_max_len()
    elif (al_eq(hd, sym("i32-vec-len")) or al_eq(hd, sym("f32-vec-len"))):
        return xal_i32vec_max_len()
    elif al_eq(hd, sym("u8-vec-len")):
        return xal_u8vec_max_len()
    else:
        return None

# Traces length-preserving vector updates (`*-vec-set`, `*-vec-add`, `f32-vec-scale`) back to their base vector symbol.
def xal_vec_base_sym(vexpr, vt):
    if symbolp(vexpr):
        al = xal_alist_get_sym(xal_vt_get_list_k(vt, 7), vexpr)
        if (al is None):
            return vexpr
        else:
            return al
    elif (pairp(vexpr) and al_truthy(xal_proper_list_p(vexpr))):
        hd = head(vexpr)
        alen = xal_proper_list_len(vexpr)
        if (((al_eq(hd, sym("i64-vec-set")) or
                    al_eq(hd, sym("i32-vec-set")) or
                    al_eq(hd, sym("u8-vec-set")) or
                    al_eq(hd, sym("f32-vec-set"))) and
                al_num_eq(alen, 4)) or
            (al_eq(hd, sym("vec-set")) and
                al_num_eq(alen, 4) and
                al_truthy((
                    lambda b:
                        (
                            al_bool((not (b is None))) and
                            (pairp(al_map_get_or(vt, b, None)) and al_eq(head(al_map_get_or(vt, b, None)), sym("rvec")))
                        )
                )(xal_vec_base_sym(nth(1, vexpr), vt)))) or
            ((al_eq(hd, sym("i32-vec-add")) or
                    al_eq(hd, sym("f32-vec-add")) or
                    al_eq(hd, sym("f32-vec-scale"))) and
                al_num_eq(alen, 3))):
            return xal_vec_base_sym(nth(1, vexpr), vt)
        else:
            return None
    else:
        return None

# Alias delegating base-vector symbol resolution to `xal-vec-base-sym`.
def xal_i64vec_base_sym(vexpr, vt):
    return xal_vec_base_sym(vexpr, vt)

# Extracts the underlying vector symbol from a `(len v)` or `(*-vec-len v)` expression.
def xal_vec_len_expr_sym(expr, vt):
    if (pairp(expr) and
        al_truthy(xal_proper_list_p(expr)) and
        al_num_eq(xal_proper_list_len(expr), 2) and
        (al_truthy(xaln_tag_p(expr, sym("i64-vec-len"))) or
            al_truthy(xaln_tag_p(expr, sym("i32-vec-len"))) or
            al_truthy(xaln_tag_p(expr, sym("u8-vec-len"))) or
            al_truthy(xaln_tag_p(expr, sym("f32-vec-len"))) or
            al_truthy(xaln_tag_p(expr, sym("vec-len"))) or
            al_truthy(xaln_tag_p(expr, sym("len"))))):
        return xal_vec_base_sym(nth(1, expr), vt)
    else:
        return None

# Alias delegating length-expression vector symbol extraction to `xal-vec-len-expr-sym`.
def xal_i64vec_len_expr_sym(expr, vt):
    return xal_vec_len_expr_sym(expr, vt)

# Extracts an integer constant value from a numeric literal or unary `(- n)` literal.
def xal_const_int_val(e):
    if numberp(e):
        return e
    elif (pairp(e) and
        al_truthy(xaln_tag_p(e, sym("-"))) and
        pairp(tail(e)) and
        (tail(tail(e)) is None) and
        numberp(head(tail(e)))):
        return (0 - head(tail(e)))
    else:
        return None

# Ensures a constant used in fixnum comparison refinement lies within the 61-bit signed fixnum range.
def xal_safe_const_for_cmp(c, is_fx):
    return (
        (
            (lambda half: (al_bool((c >= (0 - half))) and al_bool((c < half))))(xal_fx_half_const())
            if al_truthy(is_fx)
            else True
        )
        if numberp(c)
        else None
    )

# Checks whether a non-nil interval endpoint can soundly refine a fixnum or unbounded integer comparison.
def xal_safe_bound_for_cmp(c, is_fx):
    if (c is None):
        return None
    elif al_truthy(is_fx):
        return xal_safe_const_for_cmp(c, True)
    else:
        return True

# Performs lightweight interval analysis over integer arithmetic, typed vector reads, lengths, and `if` branches.
def xal_expr_ibound(expr, vt):
    if numberp(expr):
        return cons(expr, expr)
    elif symbolp(expr):
        return xal_vt_get_ibound(vt, expr)
    elif (pairp(expr) and al_truthy(xal_proper_list_p(expr)) and symbolp(head(expr))):
        hd = head(expr)
        alen = xal_proper_list_len(expr)
        if (al_eq(hd, sym("-")) and al_num_eq(alen, 2)):
            b = xal_expr_ibound(nth(1, expr), vt)
            return cons((None if (tail(b) is None) else (0 - tail(b))), (None if (head(b) is None) else (0 - head(b))))
        elif (al_eq(hd, sym("+")) and al_num_eq(alen, 3)):
            ba = xal_expr_ibound(nth(1, expr), vt)
            bb = xal_expr_ibound(nth(2, expr), vt)
            return cons(
                (None if ((head(ba) is None) or (head(bb) is None)) else (head(ba) + head(bb))),
                (None if ((tail(ba) is None) or (tail(bb) is None)) else (tail(ba) + tail(bb)))
            )
        elif (al_eq(hd, sym("-")) and al_num_eq(alen, 3)):
            ba = xal_expr_ibound(nth(1, expr), vt)
            bb = xal_expr_ibound(nth(2, expr), vt)
            return cons(
                (None if ((head(ba) is None) or (tail(bb) is None)) else (head(ba) - tail(bb))),
                (None if ((tail(ba) is None) or (head(bb) is None)) else (tail(ba) - head(bb)))
            )
        elif (al_eq(hd, sym("u8-vec-ref")) and al_num_eq(alen, 3)):
            return cons(0, 255)
        elif (al_eq(hd, sym("i64-vec-ref")) and al_num_eq(alen, 3)):
            return cons(xal_i64_min_val(), xal_i64_max_val())
        elif (al_eq(hd, sym("i32-vec-ref")) and al_num_eq(alen, 3)):
            return cons(xal_i32_min_val(), xal_i32_max_val())
        else:
            lmax = (xal_vec_len_op_max(hd) if al_num_eq(alen, 2) else None)
            if (not (lmax is None)):
                r = xal_vec_known_len_range(nth(1, expr), vt)
                if (not (tail(r) is None)):
                    return cons(tail(r), tail(r))
                else:
                    return cons(head(r), lmax)
            elif ((al_eq(hd, sym("len")) or al_eq(hd, sym("length")) or al_eq(hd, sym("string-length"))) and
                al_num_eq(alen, 2)):
                return cons(0, None)
            elif (al_eq(hd, sym("if")) and al_num_eq(alen, 4)):
                bt = xal_expr_ibound(nth(2, expr), xal_vt_add_nz_from_pred(nth(1, expr), vt))
                bf = xal_expr_ibound(nth(3, expr), xal_vt_add_nz_from_pred([sym("not"), nth(1, expr)], vt))
                lo = (None if ((head(bt) is None) or (head(bf) is None)) else (head(bt) if (head(bt) <= head(bf)) else head(bf)))
                hi = (None if ((tail(bt) is None) or (tail(bf) is None)) else (tail(bt) if (tail(bt) >= tail(bf)) else tail(bf)))
                return cons(lo, hi)
            else:
                return cons(None, None)
    else:
        return cons(None, None)

# Returns the maximum safe allocation length for a typed `*-vec-make` constructor.
def xal_vec_make_max(hd):
    if al_eq(hd, sym("i64-vec-make")):
        return xal_i64vec_max_len()
    elif (al_eq(hd, sym("i32-vec-make")) or al_eq(hd, sym("f32-vec-make"))):
        return xal_i32vec_max_len()
    elif al_eq(hd, sym("u8-vec-make")):
        return xal_u8vec_max_len()
    else:
        return None

# Extracts compile-time element expressions from a quoted list or `(list ...)` literal for `*-vec-from-list` checks.
def xal_literal_list_elems(expr):
    if (expr is None):
        return cons(True, None)
    elif (pairp(expr) and al_truthy(xal_proper_list_p(expr))):
        hd = head(expr)
        if (al_eq(hd, sym("quote")) and pairp(tail(expr)) and (tail(tail(expr)) is None)):
            q = head(tail(expr))
            if ((q is None) or (pairp(q) and al_truthy(xal_proper_list_p(q)))):
                return cons(True, q)
            else:
                return cons(None, None)
        elif al_eq(hd, sym("list")):
            return cons(True, tail(expr))
        else:
            return cons(None, None)
    else:
        return cons(None, None)

# Returns the maximum safe length accepted for a typed `*-vec-from-list` constructor.
def xal_vec_from_list_max(hd):
    if al_eq(hd, sym("i64-vec-from-list")):
        return xal_i64vec_max_len()
    elif (al_eq(hd, sym("i32-vec-from-list")) or al_eq(hd, sym("f32-vec-from-list"))):
        return xal_i32vec_max_len()
    elif al_eq(hd, sym("u8-vec-from-list")):
        return xal_u8vec_max_len()
    else:
        return None

# Computes `(min-len . exact-len)` for a typed vector expression across constructors, aliases, and length-preserving ops.
def xal_vec_known_len_range(vexpr, vt):
    if symbolp(vexpr):
        al0 = xal_alist_get_sym(xal_vt_get_list_k(vt, 7), vexpr)
        al = (vexpr if (al0 is None) else al0)
        d = xal_vt_get_vlen_min(vt, vexpr)
        a = xal_vt_get_vlen_min(vt, al)
        ml = (d if (d >= a) else a)
        ed = xal_vt_get_vlen_exact(vt, vexpr)
        ea = xal_vt_get_vlen_exact(vt, al)
        ex = (ed if (not (ed is None)) else ea)
        ml2 = (ex if ((not (ex is None)) and (ex > ml)) else ml)
        return cons(ml2, ex)
    elif (pairp(vexpr) and al_truthy(xal_proper_list_p(vexpr))):
        hd = head(vexpr)
        alen = xal_proper_list_len(vexpr)
        mmax = (xal_vec_make_max(hd) if al_num_eq(alen, 3) else None)
        if (not (mmax is None)):
            nb = xal_expr_ibound(nth(1, vexpr), vt)
            lo = head(nb)
            hi = tail(nb)
            if ((not (lo is None)) and (lo >= 0) and (not (hi is None)) and (hi <= mmax)):
                return cons(lo, (lo if al_num_eq(lo, hi) else None))
            else:
                return cons(0, None)
        else:
            flmax = (xal_vec_from_list_max(hd) if al_num_eq(alen, 2) else None)
            if (not (flmax is None)):
                lr = xal_literal_list_elems(nth(1, vexpr))
                if al_truthy(head(lr)):
                    k = xal_proper_list_len(tail(lr))
                    if ((k >= 0) and (k <= flmax)):
                        return cons(k, k)
                    else:
                        return cons(0, None)
                else:
                    return cons(0, None)
            elif (((al_eq(hd, sym("i64-vec-set")) or
                        al_eq(hd, sym("i32-vec-set")) or
                        al_eq(hd, sym("u8-vec-set")) or
                        al_eq(hd, sym("f32-vec-set"))) and
                    al_num_eq(alen, 4)) or
                (al_eq(hd, sym("f32-vec-scale")) and al_num_eq(alen, 3))):
                return xal_vec_known_len_range(nth(1, vexpr), vt)
            elif ((al_eq(hd, sym("i32-vec-add")) or al_eq(hd, sym("f32-vec-add"))) and al_num_eq(alen, 3)):
                ra = xal_vec_known_len_range(nth(1, vexpr), vt)
                rb = xal_vec_known_len_range(nth(2, vexpr), vt)
                ml = (head(ra) if (head(ra) >= head(rb)) else head(rb))
                ex = (tail(ra) if (not (tail(ra) is None)) else tail(rb))
                return cons(ml, ex)
            elif al_truthy(xal_t21c_vecx_op_p(hd)):
                return xal_t21c_vec_known_len_range(hd, tail(vexpr), vt)
            elif (symbolp(hd) and (hd in xal_vt_get_map_k(vt, 14))):
                ent = (xal_vt_get_map_k(vt, 14)).get(hd)
                fn_len = head(ent)
                pvlens = tail(ent)
                if ((not (fn_len is None)) and al_truthy(xal_call_vlens_ok_p(tail(vexpr), pvlens, vt, None))):
                    return cons(fn_len, fn_len)
                else:
                    return cons(0, None)
            else:
                return cons(0, None)
    else:
        return cons(0, None)

# Returns the statically guaranteed minimum length of a vector expression.
def xal_i64vec_known_min_len(vexpr, vt):
    return head(xal_vec_known_len_range(vexpr, vt))

# Recovers a symbolic integer variable known to equal a vector expression's length.
def xal_vec_expr_len_sym(vexpr, vt):
    bs = xal_vec_base_sym(vexpr, vt)
    s1 = (xal_vt_get_vlen_sym(vt, vexpr) if symbolp(vexpr) else None)
    if (not (s1 is None)):
        return s1
    else:
        s2 = (xal_vt_get_vlen_sym(vt, bs) if (not (bs is None)) else None)
        if (not (s2 is None)):
            return s2
        elif (pairp(vexpr) and al_truthy(xal_proper_list_p(vexpr))):
            hd = head(vexpr)
            alen = xal_proper_list_len(vexpr)
            if (al_num_eq(alen, 3) and (not (xal_vec_make_max(hd) is None)) and symbolp(nth(1, vexpr))):
                return nth(1, vexpr)
            elif (((al_eq(hd, sym("i64-vec-set")) or
                        al_eq(hd, sym("i32-vec-set")) or
                        al_eq(hd, sym("u8-vec-set")) or
                        al_eq(hd, sym("f32-vec-set"))) and
                    al_num_eq(alen, 4)) or
                ((al_eq(hd, sym("i32-vec-add")) or
                        al_eq(hd, sym("f32-vec-add")) or
                        al_eq(hd, sym("f32-vec-scale"))) and
                    al_num_eq(alen, 3))):
                return xal_vec_expr_len_sym(nth(1, vexpr), vt)
            else:
                return None
        else:
            return None

# Runs BFS over equal-length vector pairs in `vt` to decide whether two vectors share equal length transitively.
def xal_eq_vlen_reach_loop(work, visited, target, pairs):
    if (work is None):
        return None
    else:
        cur = head(work)
        rem = tail(work)
        if al_eq(cur, target):
            return True
        elif (cur in visited):
            return xal_eq_vlen_reach_loop(rem, visited, target, pairs)
        else:
            next = xal_eq_vlen_neighbors(pairs, cur, rem)
            return xal_eq_vlen_reach_loop(next, map_put(visited, cur, True), target, pairs)

# Collects direct undirected neighbors of a vector symbol in the `eq-vlen` pair graph.
def xal_eq_vlen_neighbors(pairs, cur, acc):
    if (pairs is None):
        return acc
    else:
        p = head(pairs)
        a = head(p)
        b = tail(p)
        acc1 = (cons(b, acc) if al_eq(a, cur) else (cons(a, acc) if al_eq(b, cur) else acc))
        return xal_eq_vlen_neighbors(tail(pairs), cur, acc1)

# Proves that two typed vectors have identical length (by exact size, base alias, `eq-vlen` graph, or shared len var).
def xal_vec_same_len_p(va, vb, vt):
    ra = xal_vec_known_len_range(va, vt)
    rb = xal_vec_known_len_range(vb, vt)
    if ((not (tail(ra) is None)) and (not (tail(rb) is None)) and al_num_eq(tail(ra), tail(rb))):
        return True
    else:
        ba = xal_vec_base_sym(va, vt)
        bb = xal_vec_base_sym(vb, vt)
        if ((not (ba is None)) and
            (not (bb is None)) and
            (al_eq(ba, bb) or al_truthy(xal_eq_vlen_reach_loop([ba], {}, bb, xal_vt_get_list_k(vt, 12))))):
            return True
        else:
            sa = xal_vec_expr_len_sym(va, vt)
            sb = xal_vec_expr_len_sym(vb, vt)
            return (al_bool((not (sa is None))) and (al_bool((not (sb is None))) and al_eq(sa, sb)))

# Transfers vector length ranges, aliases, length symbols, and integer intervals onto a newly bound `let`/`let*` variable.
def xal_vt_bind_i64vec_info_in(vt, sym_2, val_expr, ev_vt, bound_set):
    rg = xal_vec_known_len_range(val_expr, ev_vt)
    ml = head(rg)
    ex = tail(rg)
    bs = xal_vec_base_sym(val_expr, ev_vt)
    lsym = xal_vec_expr_len_sym(val_expr, ev_vt)
    vt1 = (xal_vt_mark_vlen_min(vt, sym_2, ml) if (ml > 0) else vt)
    vt2 = (xal_vt_mark_vlen_exact(vt1, sym_2, ex) if (not (ex is None)) else vt1)
    vt3 = (
        xal_vt_mark_vlen_alias(vt2, sym_2, bs)
        if ((not (bs is None)) and
            (not al_eq(bs, sym_2)) and
            ((bound_set is None) or (not (bs in bound_set))))
        else vt2
    )
    vt4 = (
        xal_vt_mark_vlen_sym(vt3, sym_2, lsym)
        if ((not (lsym is None)) and
            (not al_eq(lsym, sym_2)) and
            ((bound_set is None) or (not (lsym in bound_set))))
        else vt3
    )
    vt5 = (
        (
            lambda arg1:
                (
                    lambda varg:
                        (
                            xal_vt_mark_vlen_sym(vt4, varg, sym_2)
                            if ((not (varg is None)) and
                                (not al_eq(varg, sym_2)) and
                                ((bound_set is None) or
                                    ((not (varg in bound_set)) and (not (symbolp(arg1) and (arg1 in bound_set))))))
                            else vt4
                        )
                )(xal_vec_base_sym(arg1, ev_vt))
        )(nth(1, val_expr))
        if (pairp(val_expr) and
            al_truthy(xal_proper_list_p(val_expr)) and
            al_num_eq(xal_proper_list_len(val_expr), 2) and
            (not (xal_vec_len_op_max(head(val_expr)) is None)))
        else vt4
    )
    ib = xal_expr_ibound(val_expr, ev_vt)
    if ((bs is None) and ((not (head(ib) is None)) or (not (tail(ib) is None)))):
        return xal_vt_refine_ibound(vt5, sym_2, head(ib), tail(ib))
    else:
        return vt5

# Convenience wrapper propagating vector/interval facts for a single sequential binding.
def xal_vt_bind_i64vec_info(vt, sym_2, val_expr, ev_vt):
    return xal_vt_bind_i64vec_info_in(vt, sym_2, val_expr, ev_vt, None)

