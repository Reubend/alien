# [Alien pure view (python) | 173 fns, 0 structs | 0 effectful]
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

# Recognize any one-argument (quote X) form in type position so a non-symbol datum such as '3 or '(a b) is
# diagnosed as a bad singleton symbol type instead of falling through to the generic invalid-type message.
# Wave-T12 resource bounds. A closed symbol union is sorted by insertion and a refinement's predicates each
# become a contract clause, so both are quadratic in the pipeline downstream: cap them so a pathological
# annotation fails closed with a clear message instead of running the verifier out of time.
def xan_t12_max_union_arms():
    return 512

# Longest chain of refinement aliases that may be closed over, matching the depth cap alien-lean and
# alien-opt already apply to alias chains.
def xan_t12_max_ref_depth():
    return 32

# Most predicates one refinement may declare, each of which becomes its own implicit contract clause.
def xan_t12_max_ref_preds():
    return 64

def xan_t12_quoted_p(x):
    return (
        (
            (al_eq(head(x), sym("quote")) and al_bool(al_num_eq(xan_proper_list_len(tail(x)), 1)))
            if al_truthy(xan_proper_list_p(x))
            else None
        )
        if pairp(x)
        else None
    )

# A singleton symbol literal type 'ok: a quoted real symbol with a non-empty name, never nil, t, a list, a
# string or a number, matching the Wave-T12 grammar lock.
def xan_t12_symlit_p(x):
    return (
        (
            al_bool((al_len(str(head(tail(x)))) > 0))
            if al_truthy(xan_name_sym_p(head(tail(x))))
            else None
        )
        if al_truthy(xan_t12_quoted_p(x))
        else None
    )

# Member name of a singleton symbol literal type, case-folded exactly as the reader interns symbols.
def xan_t12_symlit_name(x):
    return string_downcase(str(head(tail(x))))

# True when at least one arm of a union is a quoted form, which switches the union onto the singleton-symbol path.
def xan_t12_any_quoted_p(xs):
    if (not pairp(xs)):
        return None
    elif al_truthy(xan_t12_quoted_p(head(xs))):
        return True
    else:
        return xan_t12_any_quoted_p(tail(xs))

# True when every quoted arm of a union is a well-formed singleton symbol literal; non-quoted arms pass through.
def xan_t12_quoted_arms_ok_p(xs):
    if (not pairp(xs)):
        return True
    elif (al_truthy(xan_t12_quoted_p(head(xs))) and (not al_truthy(xan_t12_symlit_p(head(xs))))):
        return None
    else:
        return xan_t12_quoted_arms_ok_p(tail(xs))

# Collect the sorted de-duplicated member names of a type's singleton symbol arms, failing closed on a repeat so
# a union can never silently drop an arm.
def xan_t12_symlit_names(xs, acc):
    if (not pairp(xs)):
        return cons(True, acc)
    elif (xan_proper_list_len(acc) > xan_t12_max_union_arms()):
        return cons(None, ("Singleton symbol union exceeds the " + str(xan_t12_max_union_arms()) + " arm cap"))
    elif (not al_truthy(xan_t12_symlit_p(head(xs)))):
        return xan_t12_symlit_names(tail(xs), acc)
    else:
        nm = xan_t12_symlit_name(head(xs))
        if al_truthy(member(nm, acc)):
            return cons(None, ("Duplicate singleton symbol union arm '" + nm + "'"))
        else:
            return xan_t12_symlit_names(tail(xs), xan_insert_str_sorted(nm, acc))

# Drop the singleton symbol arms of a union so the pre-existing ordinary member validator sees only ordinary types.
def xan_t12_drop_quoted(xs, acc):
    if (not pairp(xs)):
        return reverse(acc)
    else:
        return xan_t12_drop_quoted(tail(xs), (acc if al_truthy(xan_t12_quoted_p(head(xs))) else cons(head(xs), acc)))

# Gate the singleton symbol arms of a (or ...) type: every quoted arm must be a real symbol literal, the arms
# must be pairwise distinct, and they are only admitted where the caller discharges the membership fact
# (parameter, return, field and alias positions, never nested inside a container).
def xan_t12_or_symlits_ok_p(xs, allow_symlit):
    if (not al_truthy(xan_t12_any_quoted_p(xs))):
        return True
    else:
        return (
            (
                al_bool((not (head(xan_t12_symlit_names(xs, None)) is None)))
                if al_truthy(xan_t12_quoted_arms_ok_p(xs))
                else None
            )
            if (not (allow_symlit is None))
            else None
        )

# True for a type expression that is exactly a CLOSED singleton symbol union: 'ok, or an (or ...) whose arms are
# all singleton symbol literals. Only a closed union carries a membership fact and drives case exhaustiveness.
def xan_t12_closed_symset_type_p(ty):
    if al_truthy(xan_t12_symlit_p(ty)):
        return True
    elif (pairp(ty) and
        al_truthy(xan_proper_list_p(ty)) and
        symbolp(head(ty)) and
        al_equal(string_downcase(str(head(ty))), "or") and
        (xan_proper_list_len(tail(ty)) >= 2)):
        return (
            (
                al_bool((xan_t12_drop_quoted(tail(ty), None) is None)) and
                al_bool((not (head(xan_t12_symlit_names(tail(ty), None)) is None)))
            )
            if al_truthy(xan_t12_quoted_arms_ok_p(tail(ty)))
            else None
        )
    else:
        return None

# Sorted de-duplicated member names of a closed singleton symbol type, or nil when the type is not one.
def xan_t12_closed_symset_names(ty):
    if al_truthy(xan_t12_symlit_p(ty)):
        return [xan_t12_symlit_name(ty)]
    elif al_truthy(xan_t12_closed_symset_type_p(ty)):
        r = xan_t12_symlit_names(tail(ty), None)
        if (head(r) is None):
            return None
        else:
            return tail(r)
    else:
        return None

# Build the internal singleton-symbol-union kind from an already sorted de-duplicated member-name list.
def xan_t12_symset_kind(names):
    if (names is None):
        return None
    else:
        return cons(sym("symset"), names)

# True for a singleton-symbol-union semantic kind: declared `(symset "a" ...)` or inferred/narrowed `(symset-inf "a" ...)`.
def xan_t12_symset_k_p(k):
    return (
        pairp(k) and
        (
            (al_eq(head(k), sym("symset")) or al_eq(head(k), sym("symset-inf"))) and
            (pairp(tail(k)) and stringp(head(tail(k))))
        )
    )

# True when a singleton-symbol-union kind comes from inference or flow narrowing rather than a declared annotation.
def xan_t12_symset_inf_p(k):
    return (
        pairp(k) and
        (al_eq(head(k), sym("symset-inf")) and (pairp(tail(k)) and stringp(head(tail(k)))))
    )

# A singleton-symbol-union value is exactly a symbol at runtime, so every runtime value-shape query views one as
# a plain sym; the closed membership refinement rides on the implicit requires fact, never on the runtime shape.
def xan_t12_sym_view(k):
    if al_truthy(xan_t12_symset_k_p(k)):
        return sym("sym")
    else:
        return k

# Semantic kind of a quoted symbol literal VALUE: an inferred singleton set holding that symbol, so a literal
# flows into a declared singleton or closed-union type while staying open under a catch-all `case`.
def xan_t12_sym_lit_kind(qv):
    if al_truthy(xan_name_sym_p(qv)):
        return cons(sym("symset-inf"), [string_downcase(str(qv))])
    else:
        return sym("sym")

# True when every member of one sorted name list also appears in the other, the only direction along which a
# singleton symbol union flows into another.
def xan_t12_names_subset_p(as_, bs):
    if (as_ is None):
        return True
    elif al_truthy(member(head(as_), bs)):
        return xan_t12_names_subset_p(tail(as_), bs)
    else:
        return None

# Collect the member names of every symset kind in a flattened union member list, merged and sorted.
def xan_t12_collect_symset_names(ks, acc):
    if (ks is None):
        return acc
    elif al_truthy(xan_t12_symset_k_p(head(ks))):
        return xan_t12_collect_symset_names(tail(ks), xan_t12_merge_names(tail(head(ks)), acc))
    else:
        return xan_t12_collect_symset_names(tail(ks), acc)

# Fold one sorted name list into another, keeping the result sorted and de-duplicated.
def xan_t12_merge_names(ns, acc):
    if (ns is None):
        return acc
    else:
        return xan_t12_merge_names(tail(ns), xan_insert_str_sorted(head(ns), acc))

# Drop every symset member from a flattened union member list, preserving the order of the ordinary members.
def xan_t12_drop_symsets(ks, acc):
    if (ks is None):
        return reverse(acc)
    else:
        return xan_t12_drop_symsets(tail(ks), (acc if al_truthy(xan_t12_symset_k_p(head(ks))) else cons(head(ks), acc)))

# Merge every singleton-symbol member of a flattened union into ONE symset kind, so a closed union collapses to a
# single symset and a mixed union such as (or 'ok str) keeps exactly one symset member beside its ordinary ones.
def xan_t12_merge_symsets(ks):
    names = xan_t12_collect_symset_names(ks, None)
    if (names is None):
        return ks
    else:
        return cons(cons(sym("symset"), names), xan_t12_drop_symsets(ks, None))

# Build the eq test one union arm contributes to a subject's membership fact.
def xan_t12_sym_eq(subj, nm):
    return [sym("eq"), subj, [sym("quote"), string_to_symbol(nm)]]

# Build the per-arm eq tests of a closed union's membership fact, in sorted member order.
def xan_t12_sym_eqs(subj, names, acc):
    if (names is None):
        return reverse(acc)
    else:
        return xan_t12_sym_eqs(subj, tail(names), cons(xan_t12_sym_eq(subj, head(names)), acc))

# Build the membership fact a closed singleton symbol type asserts about a subject term: a single eq test, or the
# disjunction of the eq tests of the union's arms. This is the whole proof content of feature #4.
def xan_t12_symset_fact(subj, names):
    if (names is None):
        return None
    elif (tail(names) is None):
        return xan_t12_sym_eq(subj, head(names))
    else:
        return cons(sym("or"), xan_t12_sym_eqs(subj, names, None))

# Membership fact contributed by one declared type when it is a closed singleton symbol type, else nil.
def xan_t12_symset_type_fact(ty, subj):
    ns = xan_t12_closed_symset_names(ty)
    if (ns is None):
        return None
    else:
        return xan_t12_symset_fact(subj, ns)

# Collect, in parameter order, the membership facts a pure function's singleton symbol parameter types assume,
# mirroring the literal length index: the entry guard establishes them, so assuming them is sound.
def xan_t12_symset_param_facts(names, types, acc):
    if ((names is None) or (types is None)):
        return reverse(acc)
    else:
        f = xan_t12_symset_type_fact(head(types), head(names))
        return xan_t12_symset_param_facts(tail(names), tail(types), (acc if (f is None) else cons(f, acc)))

# Build the membership obligation a singleton symbol return type adds, so the result is PROVEN to be a member of
# the declared union rather than assumed.
def xan_t12_symset_ret_ens(ty):
    f = xan_t12_symset_type_fact(ty, sym("result"))
    if (f is None):
        return None
    else:
        return [f]

# True for a case clause head that is the catch-all marker t or else, which always satisfies coverage.
def xan_t12_case_default_p(keys):
    return (al_eq(keys, sym("else")) or al_eq(keys, True))

# Normalize one case clause head into its list of literal key datums, matching the reader's key-list form.
def xan_t12_case_key_list(keys):
    if pairp(keys):
        return keys
    elif (keys is None):
        return None
    else:
        return [keys]

# True when any clause of a case is the t/else catch-all.
def xan_t12_case_has_default_p(cls):
    if (not pairp(cls)):
        return None
    elif (pairp(head(cls)) and al_truthy(xan_t12_case_default_p(head(head(cls))))):
        return True
    else:
        return xan_t12_case_has_default_p(tail(cls))

# Reject every case key that can never match a symbol-kinded scrutinee. A quoted key is the two-element LIST
# (quote s) at runtime (case keys are unevaluated datums), so it never equals a symbol: it is named explicitly so
# the author writes the bare key instead of getting a vacuously unreachable arm.
def xan_t12_case_check_keys(ks, names):
    if (not pairp(ks)):
        return cons(True, None)
    elif al_truthy(xan_t12_quoted_p(head(ks))):
        return cons(
            None,
            ("Quoted-symbol case key " + str(head(ks)) + " can never match a symbol scrutinee (case keys are literal datums, so it is the list (quote " + str(head(tail(head(ks)))) + ")); write the bare key (" + str(head(tail(head(ks)))) + " ...)")
        )
    elif (not symbolp(head(ks))):
        return cons(None, ("Case key " + str(head(ks)) + " can never match a symbol scrutinee"))
    elif ((not (names is None)) and (not al_truthy(member(string_downcase(str(head(ks))), names)))):
        return cons(
            None,
            ("Unreachable case arm: key '" + str(head(ks)) + "' is not a member of the closed symbol union of the scrutinee")
        )
    else:
        return xan_t12_case_check_keys(tail(ks), names)

# Validate every non-default clause of a case over a symbol-kinded scrutinee and accumulate the covered members.
def xan_t12_case_scan_clauses(cls, names, cov):
    if (not pairp(cls)):
        return cons(True, cov)
    else:
        cl = head(cls)
        if ((not pairp(cl)) or al_truthy(xan_t12_case_default_p(head(cl)))):
            return xan_t12_case_scan_clauses(tail(cls), names, cov)
        else:
            return xan_let_ok(
                (_k(xan_t12_case_check_keys(xan_t12_case_key_list(head(cl)), names)))(),
                xan_t12_case_scan_clauses(tail(cls), names, xan_t12_case_add_cov(xan_t12_case_key_list(head(cl)), cov))
            )

# Record the union members one clause's key list covers.
def xan_t12_case_add_cov(ks, cov):
    if (not pairp(ks)):
        return cov
    else:
        return xan_t12_case_add_cov(tail(ks), (cons(string_downcase(str(head(ks))), cov) if symbolp(head(ks)) else cov))

# Name the first member of a closed union no arm covers, or nil when the case is exhaustive.
def xan_t12_case_missing(names, cov):
    if (names is None):
        return None
    elif al_truthy(member(head(names), cov)):
        return xan_t12_case_missing(tail(names), cov)
    else:
        return head(names)

# Enforce feature #4's case rules on a scrutinee of symbol kind: declared 2+ member unions keep the
# unreachable-arm check even under a `t`/`else` catch-all, while inferred/narrowed unions (`symset-inf`) and
# lone singletons stay open under a catch-all (still rejecting quoted keys and enforcing coverage without one).
def xan_t12_case_symset_check(cls, sk):
    k = xan_strip_utd(sk)
    if al_truthy(xan_t12_symset_k_p(k)):
        hasdef = xan_t12_case_has_default_p(cls)
        isopen = (
            al_or(xan_t12_symset_inf_p(k), lambda: al_bool((not pairp(tail(tail(k))))))
            if al_truthy(hasdef)
            else None
        )
        chk_names = (None if al_truthy(isopen) else tail(k))
        return xan_let_ok(
            (cv(xan_t12_case_scan_clauses(cls, chk_names, None)))(),
            (
                lambda miss:
                    (
                        cons(True, None)
                        if (miss is None)
                        else cons(
                            None,
                            ("Non-exhaustive case over closed symbol union: no arm covers '" + miss + "' and there is no t/else arm")
                        )
                    )
            )((None if al_truthy(hasdef) else xan_t12_case_missing(tail(k), cv)))
        )
    elif al_eq(k, sym("sym")):
        return xan_t12_case_scan_clauses(cls, None, None)
    else:
        return cons(True, None)

# Drop one symbol name from a sorted symset member list, used by false-branch `(eq x 'nm)` narrowing.
def xan_t12_drop_sym_name(ms, nm, acc):
    if (ms is None):
        return reverse(acc)
    elif al_equal(head(ms), nm):
        return xan_t12_drop_sym_name(tail(ms), nm, acc)
    else:
        return xan_t12_drop_sym_name(tail(ms), nm, cons(head(ms), acc))

# Narrow one symbol-kinded variable binding under `(eq v 'nm)` / `(equal v 'nm)` and branch polarity.
def xan_t12_narrow_sym_kind(k, nm, polarity):
    utd = xan_utd_p(k)
    bk = xan_strip_utd(k)
    isopt = (pairp(bk) and al_eq(head(bk), sym("opt")))
    in_ = (tail(bk) if al_truthy(isopt) else bk)
    if al_truthy(xan_t12_symset_k_p(in_)):
        ms = tail(in_)
        if al_truthy(polarity):
            if al_truthy(member(nm, ms)):
                nk = [sym("symset-inf"), nm]
                if al_truthy(utd):
                    return cons(sym("utd"), nk)
                else:
                    return nk
            else:
                return k
        else:
            rest = xan_t12_drop_sym_name(ms, nm, None)
            if (rest is None):
                return k
            else:
                nk0 = cons(sym("symset-inf"), rest)
                nk1 = (cons(sym("opt"), nk0) if al_truthy(isopt) else nk0)
                if al_truthy(utd):
                    return cons(sym("utd"), nk1)
                else:
                    return nk1
    elif (al_truthy(polarity) and al_eq(in_, sym("sym"))):
        nk = [sym("symset-inf"), nm]
        if al_truthy(utd):
            return cons(sym("utd"), nk)
        else:
            return nk
    else:
        return k

# Narrow a local variable in `(env . state)` pairs through an `(eq v 's)` / `(equal 's v)` test.
def xan_t12_narrow_sym_eq_ests(a, b, polarity, ests, acc):
    v = (a if (symbolp(a) and al_truthy(xan_t12_symlit_p(b))) else (b if (symbolp(b) and al_truthy(xan_t12_symlit_p(a))) else None))
    nm = (xan_t12_symlit_name(b) if (symbolp(a) and al_truthy(xan_t12_symlit_p(b))) else (xan_t12_symlit_name(a) if (symbolp(b) and al_truthy(xan_t12_symlit_p(a))) else None))
    if ((v is None) or (nm is None)):
        return ests
    else:
        return xan_t12_narrow_sym_eq_loop(v, nm, polarity, ests, acc)

# Worker rewriting `v`'s kind in each `(env . state)` pair.
def xan_t12_narrow_sym_eq_loop(v, nm, polarity, ests, acc):
    if (ests is None):
        return reverse(acc)
    else:
        es = head(ests)
        env = head(es)
        st = tail(es)
        if (not (v in env)):
            return xan_t12_narrow_sym_eq_loop(v, nm, polarity, tail(ests), cons(es, acc))
        else:
            bk = env.get(v)
            nk = xan_t12_narrow_sym_kind(tail(bk), nm, polarity)
            return xan_t12_narrow_sym_eq_loop(v, nm, polarity, tail(ests), cons(cons(map_put(env, v, cons(head(bk), nk)), st), acc))

# Every implicit entry assumption a pure function's parameter types contribute, in declaration order: the
# Wave-T9B literal length indexes first, then the Wave-T12 singleton symbol memberships.
def xan_t12_implicit_param_facts(names, types):
    return xan_append_fast(
        xan_tylen_param_facts(names, types, None),
        xan_t12_symset_param_facts(names, types, None)
    )

# Every implicit return obligation a function's return type contributes, so each is PROVEN, never assumed.
def xan_t12_implicit_ret_ens(ty):
    return xan_append_fast(xan_tylen_ret_ens(ty), xan_t12_symset_ret_ens(ty))

# Term kinds the kernel compares structurally must never distinguish a closed singleton symbol union or refined
# ADT type argument from the runtime kind it refines: the refinement lives in path hypotheses, never in a term's
# runtime kind, so refined and unrefined values stay congruent in the SMT term table.
def xan_t12_term_kind_view(k):
    if al_truthy(xan_t12_symset_k_p(k)):
        return sym("sym")
    elif al_truthy(xan_t12_ref_k_p(k)):
        return xan_t12_term_kind_view(head(tail(k)))
    elif (not pairp(k)):
        return k
    else:
        return cons(xan_t12_term_kind_view(head(k)), xan_t12_term_kind_view(tail(k)))

# A length slot the verifier admits in a validated type: today's literal index, or a Wave-T12 length VARIABLE
# bound by the enclosing generic def/def- header. A free symbol is rejected, so no length is ever unanchored.
def xan_t12_tylen_slot_p(x, tp_set):
    return al_or(
        xan_tylen_lit_p(x),
        lambda: al_or(
            (
                (al_bool((not (tp_set is None))) and al_bool((x in tp_set)))
                if al_truthy(xan_name_sym_p(x))
                else None
            ),
            lambda: xan_t21c_lin_slot_p(x, tp_set)
        )
    )

# Length slot as seen when canonicalizing an ALREADY VALIDATED type into a kind, where the binding scope is no
# longer available: the length never enters the kind, so admitting any bound name here loses nothing.
def xan_t12_tylen_slot_k_p(x):
    return al_or(xan_tylen_lit_p(x), lambda: al_or(xan_name_sym_p(x), lambda: xan_t21c_lin_shape_p(x)))

# The top-level length index expression of a length-indexed vector type, or nil when the type carries none.
def xan_t12_tylen_index(ty):
    if (not (pairp(ty) and al_truthy(xan_proper_list_p(ty)) and symbolp(head(ty)))):
        return None
    else:
        bs = xan_unbang_type_str(head(ty))
        n = xan_proper_list_len(tail(ty))
        if (al_equal(bs, "vec") and al_num_eq(n, 2)):
            return nth(2, ty)
        elif (al_truthy(xan_packed_vec_base_p(bs)) and al_num_eq(n, 1)):
            return head(tail(ty))
        else:
            return None

# True when a type's top-level length index is a literal, which keeps today's exact Wave-T9B behaviour and
# today's exact error messages (including the hard float-lane rejection).
def xan_t12_tylen_literal_index_p(ty):
    return xan_tylen_lit_p(xan_t12_tylen_index(ty))

# The length VARIABLE a type's top-level index names, or nil when the index is literal, absent or unbound.
def xan_t12_tylen_var(ty, tp_set):
    ix = xan_t12_tylen_index(ty)
    if (al_truthy(xan_name_sym_p(ix)) and (not (tp_set is None)) and (ix in tp_set)):
        return ix
    else:
        return None

# The length builtin modelling a length-indexed type's base, or nil for the unmodelled float lanes.
def xan_t12_tylen_op(ty):
    if (pairp(ty) and symbolp(head(ty))):
        return xan_tylen_len_op(xan_unbang_type_str(head(ty)))
    else:
        return None

# Drop the top-level length index from a type so the remaining positions can be scanned for ordinary type
# parameter uses; this is how a header symbol used as BOTH a length and an element type is caught.
def xan_t12_strip_len_index(ty):
    if (not (pairp(ty) and al_truthy(xan_proper_list_p(ty)) and symbolp(head(ty)))):
        return ty
    else:
        bs = xan_unbang_type_str(head(ty))
        n = xan_proper_list_len(tail(ty))
        if (al_equal(bs, "vec") and al_num_eq(n, 2)):
            return [head(ty), head(tail(ty))]
        elif (al_truthy(xan_packed_vec_base_p(bs)) and al_num_eq(n, 1)):
            return [head(ty)]
        else:
            return ty

# Collect every bound type parameter a type expression mentions, with an explicit stack so deep types are safe.
def xan_t12_tvars_loop(stk, tps, acc):
    if (stk is None):
        return acc
    else:
        e = head(stk)
        rem = tail(stk)
        if (symbolp(e) and (not (member(e, tps) is None))):
            return xan_t12_tvars_loop(rem, tps, cons(e, acc))
        elif pairp(e):
            return xan_t12_tvars_loop(cons(head(e), cons(tail(e), rem)), tps, acc)
        else:
            return xan_t12_tvars_loop(rem, tps, acc)

# Collect the type parameters a signature uses in ordinary (non length-slot) positions.
def xan_t12_elem_tvars(tys, tps, acc):
    if (tys is None):
        return acc
    else:
        return xan_t12_elem_tvars(tail(tys), tps, xan_t12_tvars_loop([xan_t12_strip_len_index(head(tys))], tps, acc))

# Name the first header parameter used BOTH as a vector length index and as an ordinary type parameter, which
# the Wave-T12 grammar forbids outright, or nil when the signature is clean.
def xan_t12_vlen_tvar_conflict(tys, tps, tp_set):
    return xan_t12_first_member(xan_t12_len_tvars(tys, tp_set, None), xan_t12_elem_tvars(tys, tps, None))

# Collect the type parameters a signature uses as top-level vector length indexes.
def xan_t12_len_tvars(tys, tp_set, acc):
    if (tys is None):
        return acc
    else:
        return xan_t12_len_tvars(tail(tys), tp_set, xan_t21c_type_len_vars(head(tys), tp_set, acc))

# First element of one list that also occurs in the other, or nil when the two are disjoint.
def xan_t12_first_member(xs, ys):
    if (xs is None):
        return None
    elif (not (member(head(xs), ys) is None)):
        return head(xs)
    else:
        return xan_t12_first_member(tail(xs), ys)

# Collect, in declaration order, the (name . len-op) pairs of the parameters a length variable indexes on a base
# whose length the verifier models; float lanes are skipped because no fact about them could ever be discharged.
def xan_t12_vlen_anchors(names, types, nv, tp_set, acc):
    if ((names is None) or (types is None)):
        return reverse(acc)
    else:
        v = xan_t12_tylen_var(head(types), tp_set)
        op = xan_t12_tylen_op(head(types))
        return xan_t12_vlen_anchors(tail(names), tail(types), nv, tp_set, (
            cons(cons(head(names), op), acc)
            if ((not (v is None)) and al_eq(v, nv) and (not (op is None)))
            else acc
        ))

# Build the entry length-equality preconditions one length variable contributes: every later indexed parameter
# must have the same modelled length as the anchor. Only the RELATION is assumed, never an absolute length,
# which is exactly what the compiler's runtime entry guard establishes.
def xan_t12_vlen_eqs(anchor, rest, acc):
    if (rest is None):
        return reverse(acc)
    else:
        return xan_t12_vlen_eqs(anchor, tail(rest), cons([sym("="), [tail(head(rest)), head(head(rest))], [tail(anchor), head(anchor)]], acc))

# Build the implicit requires and ensures one length variable of a signature contributes, failing closed when the
# variable reaches the return type with no modelled anchor parameter to discharge it against.
def xan_t12_vlen_one(names, types, ret_ty, nv, tp_set, ctx):
    anchors = xan_t12_vlen_anchors(names, types, nv, tp_set, None)
    ret_v = xan_t12_tylen_var(ret_ty, tp_set)
    ret_op = xan_t12_tylen_op(ret_ty)
    ret_has = (al_bool((not (ret_v is None))) and al_eq(ret_v, nv))
    if (al_truthy(ret_has) and (anchors is None)):
        return cons(
            None,
            ("Length variable '" + str(nv) + "' appears in the return type of " + ctx + " with no modelled anchor parameter to discharge it")
        )
    elif (al_truthy(ret_has) and (ret_op is None)):
        return cons(
            None,
            ("Length variable '" + str(nv) + "' appears in the return type of " + ctx + " on an unmodelled float lane, where no length obligation can be discharged")
        )
    else:
        return cons(
            True,
            cons(
                xan_t12_vlen_eqs(head(anchors), tail(anchors), None),
                (
                    [[sym("="), [ret_op, sym("result")], [tail(head(anchors)), head(head(anchors))]]]
                    if (al_truthy(ret_has) and (not (ret_op is None)))
                    else None
                )
            )
        )

# Fold the implicit length contracts of every length variable of a signature into one (requires . ensures) pair.
def xan_t12_vlen_fold(names, types, ret_ty, tps, tp_set, ctx, reqs, ens):
    if (tps is None):
        return cons(True, cons(reverse(reqs), reverse(ens)))
    else:
        return xan_let_ok(
            (r(xan_t12_vlen_one(names, types, ret_ty, head(tps), tp_set, ctx)))(),
            xan_t12_vlen_fold(names, types, ret_ty, tail(tps), tp_set, ctx, xan_rev_append(head(r), reqs), xan_rev_append(tail(r), ens))
        )

# Whole-signature entry point for feature #5: reject a header symbol used as both a length index and an element
# type, then return the implicit length preconditions and the implicit length return obligation.
def xan_t12_vlen_sig_facts(names, types, ret_ty, tps, ctx):
    if al_truthy(xan_t21c_sig_has_compound_p(types, ret_ty)):
        return xan_t21c_vlen_sig_facts(names, types, ret_ty, tps, xan_mod_bind_syms(tps, {}), ctx)
    elif (tps is None):
        return cons(True, cons(None, None))
    else:
        tp_set = xan_mod_bind_syms(tps, {})
        all_tys = (types if (ret_ty is None) else append(types, [ret_ty]))
        bad = xan_t12_vlen_tvar_conflict(all_tys, tps, tp_set)
        if (not (bad is None)):
            return cons(
                None,
                ("Type parameter '" + str(bad) + "' of " + ctx + " is used as both a vector length index and an element type")
            )
        else:
            return xan_t12_vlen_fold(names, types, ret_ty, tps, tp_set, ctx, None, None)

# Bind every length-only type parameter of a callee to a placeholder kind so signature instantiation resolves
# each formal: a length carries no value kind, and its agreement is enforced by the implicit entry precondition
# plus the static call-site length check, never by kind inference.
def xan_t12_bind_length_tps(ptypes, ret_ty, tps, bind):
    tp_set = xan_mod_bind_syms(tps, {})
    return xan_t12_bind_len_loop(xan_t12_len_tvars((ptypes if (ret_ty is None) else append(ptypes, [ret_ty])), tp_set, None), bind)

# Seed one placeholder binding per length variable that unification left unconstrained.
def xan_t12_bind_len_loop(lvs, bind):
    if (lvs is None):
        return bind
    else:
        return xan_t12_bind_len_loop(tail(lvs), (bind if (head(lvs) in bind) else map_put(bind, head(lvs), sym("int"))))

# Static length descriptor of one caller parameter: a literal length taken from its declared type, or a rigid
# length variable the caller's own header binds. Anything else stays UNKNOWN and is simply left to the ordinary
# proof obligation, so an unknown never makes a call pass vacuously.
def xan_t12_caller_descrs(names, types, tp_set, acc):
    if ((names is None) or (types is None)):
        return acc
    else:
        ix = xan_t12_tylen_index(head(types))
        d = (cons(sym("lit"), ix) if al_truthy(xan_tylen_lit_p(ix)) else (cons(sym("rigid"), ix) if (al_truthy(xan_name_sym_p(ix)) and (not (tp_set is None)) and (ix in tp_set)) else None))
        return xan_t12_caller_descrs(tail(names), tail(types), tp_set, (acc if (d is None) else map_put(acc, head(names), d)))

# Render a static length descriptor for a call-site mismatch message.
def xan_t12_descr_str(d):
    if al_eq(head(d), sym("lit")):
        return str(tail(d))
    else:
        return ("rigid " + str(tail(d)))

# Collect the known static descriptors a call site binds to one callee length variable, in argument order.
def xan_t12_call_descrs(ptypes, args, nv, tp_set, denv, acc):
    if ((ptypes is None) or (args is None)):
        return reverse(acc)
    else:
        v = xan_t12_tylen_var(head(ptypes), tp_set)
        d = (
            denv.get(head(args))
            if (symbolp(head(args)) and (not (denv is None)) and (head(args) in denv))
            else None
        )
        return xan_t12_call_descrs(tail(ptypes), tail(args), nv, tp_set, denv, (cons(d, acc) if ((not (v is None)) and al_eq(v, nv) and (not (d is None))) else acc))

# Reject a call that would instantiate one length variable two different ways; equality is transitive, so
# comparing consecutive descriptors is enough to force the whole list to agree.
def xan_t12_descrs_agree(ds, nv, fname):
    if ((ds is None) or (tail(ds) is None)):
        return cons(True, None)
    elif al_equal(head(ds), head(tail(ds))):
        return xan_t12_descrs_agree(tail(ds), nv, fname)
    else:
        return cons(
            None,
            ("Call to " + str(fname) + " instantiates length variable '" + str(nv) + "' two different ways: " + xan_t12_descr_str(head(ds)) + " and " + xan_t12_descr_str(head(tail(ds))))
        )

# Check every length variable one call instantiates.
def xan_t12_call_check_tps(tps, ptypes, args, tp_set, denv, fname):
    if (tps is None):
        return cons(True, None)
    else:
        return xan_let_ok(
            (_u(xan_t12_call_float_check(head(tps), ptypes, args, tp_set, denv, fname)))(_r(xan_t12_descrs_agree(xan_t12_call_descrs(ptypes, args, head(tps), tp_set, denv, None), head(tps), fname))),
            xan_t12_call_check_tps(tail(tps), ptypes, args, tp_set, denv, fname)
        )

# Count, for one callee length variable, how many argument positions it binds, how many of those sit on a base
# whose length the verifier models, and how many arguments have no statically known length descriptor.
def xan_t12_call_lane_stats(ptypes, args, nv, tp_set, denv, total, modelled, unknown):
    if ((ptypes is None) or (args is None)):
        return [total, modelled, unknown]
    else:
        v = xan_t12_tylen_var(head(ptypes), tp_set)
        if ((v is None) or (not al_eq(v, nv))):
            return xan_t12_call_lane_stats(tail(ptypes), tail(args), nv, tp_set, denv, total, modelled, unknown)
        else:
            return xan_t12_call_lane_stats(tail(ptypes), tail(args), nv, tp_set, denv, al_wrap((total + 1)), (modelled if (xan_t12_tylen_op(head(ptypes)) is None) else al_wrap((modelled + 1))), (
                unknown
                if (symbolp(head(args)) and (not (denv is None)) and (head(args) in denv))
                else al_wrap((unknown + 1))
            ))

# A length variable carried ONLY by unmodelled float lanes contributes no implicit precondition, so no proof
# obligation would catch a disagreement the static descriptors cannot see. Such a call therefore fails closed
# unless every argument bound to that variable has a statically known length.
def xan_t12_call_float_check(nv, ptypes, args, tp_set, denv, fname):
    st = xan_t12_call_lane_stats(ptypes, args, nv, tp_set, denv, 0, 0, 0)
    if ((al_at(st, 0) >= 2) and al_num_eq(al_at(st, 1), 0) and (al_at(st, 2) > 0)):
        return cons(
            None,
            ("Call to " + str(fname) + " binds length variable '" + str(nv) + "' only to unmodelled float lanes, where no length obligation exists, and cannot tell the" + " argument lengths apart statically")
        )
    else:
        return cons(True, None)

# Last element of a non-empty proper list, which is a let binding's right-hand side under every spelling.
def xan_t12_last_of(xs):
    if (tail(xs) is None):
        return head(xs)
    else:
        return xan_t12_last_of(tail(xs))

# Right-hand sides of a let binding list, which are still scanned for calls under the OUTER environment.
def xan_t12_let_rhss(bnds, acc):
    if (not pairp(bnds)):
        return reverse(acc)
    else:
        b = head(bnds)
        return xan_t12_let_rhss(tail(bnds), (
            cons(xan_t12_last_of(b), acc)
            if (pairp(b) and al_truthy(xan_proper_list_p(b)) and (xan_proper_list_len(b) >= 2))
            else acc
        ))

# Extend the call-site descriptor environment with let-bound aliases of a parameter, so renaming a vector
# cannot hide a length disagreement from the static check. Every binding resolves against the OUTER
# environment, which is exact for `let` and conservative (more UNKNOWN, never less) for `let*`.
def xan_t12_let_denv(bnds, denv, acc):
    if (not pairp(bnds)):
        return acc
    else:
        b = head(bnds)
        return xan_t12_let_denv(tail(bnds), denv, (
            map_put(acc, head(b), denv.get(xan_t12_last_of(b)))
            if (pairp(b) and
                al_truthy(xan_proper_list_p(b)) and
                (xan_proper_list_len(b) >= 2) and
                al_truthy(xan_name_sym_p(head(b))) and
                symbolp(xan_t12_last_of(b)) and
                (not (denv is None)) and
                (xan_t12_last_of(b) in denv))
            else acc
        ))

# Check one call form against the callee's length variables.
def xan_t12_check_one_call(hd, args, fnmap, denv):
    d = fnmap.get(hd)
    tps = al_at(d, 10)
    if (tps is None):
        return cons(True, None)
    else:
        return xan_t12_call_check_tps(tps, al_at(d, 2), args, xan_mod_bind_syms(tps, {}), denv, hd)

# Walk a caller's expressions for calls whose length variables the call site would instantiate two different
# ways. Quoted data is skipped so a datum never looks like a call.
def xan_t12_walk_calls(stk, fnmap, denv):
    if (stk is None):
        return cons(True, None)
    else:
        e = head(stk)
        rem = tail(stk)
        if ((not pairp(e)) or (not al_truthy(xan_proper_list_p(e)))):
            return xan_t12_walk_calls(rem, fnmap, denv)
        elif al_eq(head(e), sym("quote")):
            return xan_t12_walk_calls(rem, fnmap, denv)
        elif (symbolp(head(e)) and
            (al_eq(head(e), sym("let")) or al_eq(head(e), sym("let*")) or al_eq(head(e), sym("par-let"))) and
            (xan_proper_list_len(e) >= 2) and
            al_truthy(xan_proper_list_p(head(tail(e))))):
            return xan_let_ok(
                (_r(xan_t12_walk_calls(xan_t12_let_rhss(head(tail(e)), None), fnmap, denv)))(_b(xan_t12_walk_calls(tail(tail(e)), fnmap, xan_t12_let_denv(head(tail(e)), denv, denv)))),
                xan_t12_walk_calls(rem, fnmap, denv)
            )
        elif (symbolp(head(e)) and (not (fnmap is None)) and (head(e) in fnmap)):
            return xan_let_ok(
                (_c(xan_t12_check_one_call(head(e), tail(e), fnmap, denv)))(),
                xan_t12_walk_calls(xan_append_fast(tail(e), rem), fnmap, denv)
            )
        else:
            return xan_t12_walk_calls(xan_append_fast(e, rem), fnmap, denv)

# Program-wide entry point for the static call-site length-agreement rule of feature #5.
def xan_t12_check_call_vlens(defuns, fnmap):
    if (defuns is None):
        return cons(True, None)
    else:
        d = head(defuns)
        denv = xan_t12_caller_descrs(al_at(d, 1), al_at(d, 2), xan_mod_bind_syms(al_at(d, 10), {}), {})
        return xan_let_ok(
            (_b(xan_t12_walk_calls(al_at(d, 9), fnmap, denv)))(),
            xan_t12_check_call_vlens(tail(defuns), fnmap)
        )

# Type heads that build a container, function or union type: a refinement's Base is never one of them, so this
# list is what keeps `(pair i64 (vec i64))` from being mistaken for `(Base binder pred)`.
def xan_t12_ctor_head_p(s):
    return (
        True
        if al_equal(s, "vec")
        else (
            True
            if al_equal(s, "vector")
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
                            if al_equal(s, "pair")
                            else (
                                True
                                if al_equal(s, "fn")
                                else (
                                    True
                                    if al_equal(s, "function")
                                    else (
                                        True
                                        if al_equal(s, "?")
                                        else (
                                            True
                                            if al_equal(s, "or")
                                            else (
                                                True
                                                if al_equal(s, "tuple")
                                                else (
                                                    True
                                                    if al_equal(s, "values")
                                                    else (
                                                        True
                                                        if al_equal(s, "future")
                                                        else (
                                                            True
                                                            if al_equal(s, "pid")
                                                            else (
                                                                True
                                                                if al_equal(s, "struct")
                                                                else (
                                                                    True
                                                                    if al_equal(s, "quote")
                                                                    else (True if al_equal(s, "__xan_nom") else xan_packed_vec_base_p(s))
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

# True when every element of a list is a pair, which is what a refinement's predicate tail must be.
def xan_t12_all_pairs_p(xs):
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    elif (not pairp(head(xs))):
        return None
    else:
        return xan_t12_all_pairs_p(tail(xs))

# Recognize the Wave-T12 refinement shape `(Base binder pred1 pred2 ...)`: a proper list of length >= 3 whose
# head names an atomic or 0-arity type (never a container head and never a parameterized declared type), whose
# second element is a fresh binder symbol, and whose tail is one or more predicate pairs.
def xan_t12_refine_shape_p(ty, tmap):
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
                                                xan_t12_all_pairs_p(tail(tail(ty)))
                                                if (not al_truthy(xan_builtin_type_name_p(string_downcase(str(head(tail(ty)))))))
                                                else None
                                            )
                                            if al_truthy(xan_name_sym_p(head(tail(ty))))
                                            else None
                                        )
                                        if (not ((not (tmap is None)) and (head(ty) in tmap) and (xan_tmap_arity(tmap, head(ty)) > 0)))
                                        else None
                                    )
                                    if (not al_truthy(xan_t12_ctor_head_p(xan_unbang_type_str(head(ty)))))
                                    else None
                                )
                                if (not al_truthy(xan_sym_bang_p(head(ty))))
                                else None
                            )
                            if (not al_eq(head(ty), True))
                            else None
                        )
                        if (not (head(ty) is None))
                        else None
                    )
                    if symbolp(head(ty))
                    else None
                )
                if (xan_proper_list_len(ty) >= 3)
                else None
            )
            if al_truthy(xan_proper_list_p(ty))
            else None
        )
        if pairp(ty)
        else None
    )

# Validate and split one refined alias target into its base type, binder and predicate list, rejecting the
# parameterized and zero-predicate forms the grammar lock excludes.
def xan_t12_split_refine(an, tps, ty, tmap, amap):
    bad = xan_t12_pred_free_bad(tail(tail(ty)), head(tail(ty)))
    if (not (tps is None)):
        return cons(None, ("Refinement type alias '" + str(an) + "' cannot take type parameters"))
    elif (tail(tail(ty)) is None):
        return cons(None, ("Refinement type alias '" + str(an) + "' declares no predicate"))
    elif (xan_proper_list_len(tail(tail(ty))) > xan_t12_max_ref_preds()):
        return cons(
            None,
            ("Refinement type alias '" + str(an) + "' declares more than " + str(xan_t12_max_ref_preds()) + " predicates")
        )
    elif al_truthy(xan_t12_bad_binder_p(head(tail(ty)), tmap, amap, an)):
        return cons(
            None,
            ("Refinement binder '" + str(head(tail(ty))) + "' of type alias '" + str(an) + "' shadows a declared type or a builtin operation")
        )
    elif (not (bad is None)):
        return cons(
            None,
            ("Refinement type alias '" + str(an) + "' uses the free name '" + str(bad) + "' in its predicate; a refinement may only constrain its own binder '" + str(head(tail(ty))) + "'")
        )
    else:
        return cons(True, [head(tail(ty)), tail(tail(ty)), head(ty)])

# Name the first symbol a predicate list uses as a VALUE (an argument position, never a call head, never inside
# quoted data) other than its own binder or a name a predicate `let` binds (Wave-T21 Section 5.5, scope-aware via
# the shared core). Such a name would mean different things at different use sites, so it is refused.
def xan_t12_pred_free_bad(stk, binder):
    return xan_t21_pred_free(stk, binder)

# Walk every alias target, splitting the refined ones out into a raw refinement map and rewriting their alias
# entry to its plain base type, so the pre-existing alias normalizer, cycle detector and size cap still run.
def xan_t12_collect_refines(anames, tmap, amap, rawmap):
    if (anames is None):
        return cons(True, cons(rawmap, amap))
    else:
        an = head(anames)
        arec = amap.get(an)
        tps = al_at(arec, 0)
        tgt = al_at(arec, 1)
        if (not al_truthy(xan_t12_refine_shape_p(tgt, tmap))):
            return xan_t12_collect_refines(tail(anames), tmap, amap, rawmap)
        else:
            return xan_let_ok(
                (sp(xan_t12_split_refine(an, tps, tgt, tmap, amap)))(),
                xan_t12_collect_refines(tail(anames), tmap, map_put(amap, an, [tps, al_at(sp, 2)]), map_put(rawmap, an, sp))
            )

# A plain alias whose target is a bare refined alias must INHERIT that refinement, or the predicate would be
# silently dropped: `(type A Port)` makes `A` an unprotected base type and `(type B (A q ...))` would then
# conjoin only its own predicate. The synthetic record carries no predicate of its own and chains through its
# base, so the closure in xan-t12-ref-close supplies the inherited ones.
def xan_t12_inherit_one(anames, amap, rawmap, changed):
    if (anames is None):
        return cons(changed, rawmap)
    else:
        an = head(anames)
        arec = amap.get(an)
        tgt = (None if (arec is None) else al_at(arec, 1))
        if ((an in rawmap) or
            (arec is None) or
            (not (al_at(arec, 0) is None)) or
            (not symbolp(tgt)) or
            (not (tgt in rawmap))):
            return xan_t12_inherit_one(tail(anames), amap, rawmap, changed)
        else:
            return xan_t12_inherit_one(tail(anames), amap, map_put(rawmap, an, [sym("__xan_refv"), None, tgt]), True)

# Repeat the inheritance pass until it reaches a fixpoint, so a chain of plain aliases over a refined one keeps
# its predicate at every link. One sweep adds at least one record, so the alias count bounds the iteration.
def xan_t12_inherit_refines(anames, fuel, amap, rawmap):
    r = xan_t12_inherit_one(anames, amap, rawmap, None)
    if (head(r) is None):
        return cons(True, tail(r))
    elif (fuel <= 0):
        return cons(
            None,
            ("Plain alias chain over a refinement type alias is deeper than " + str(xan_t12_max_ref_depth()) + " links")
        )
    else:
        return xan_t12_inherit_refines(anames, al_wrap((fuel - 1)), amap, tail(r))

# Does a predicate mention a symbol anywhere outside a quoted datum? Used both to find the binder and to refuse
# a substitution that would capture a name the predicate already uses.
def xan_t12_pred_mentions_loop(stk, s):
    if (stk is None):
        return None
    else:
        e = head(stk)
        rem = tail(stk)
        if al_eq(e, s):
            return True
        elif (pairp(e) and al_truthy(xan_proper_list_p(e)) and al_eq(head(e), sym("quote"))):
            return xan_t12_pred_mentions_loop(rem, s)
        elif pairp(e):
            return xan_t12_pred_mentions_loop(cons(head(e), cons(tail(e), rem)), s)
        else:
            return xan_t12_pred_mentions_loop(rem, s)

# Rewrite a refinement predicate's binder to the concrete subject, leaving quoted data and shadowed `let`/`let*` scopes untouched.
def xan_t12_subst_pred(p, binder, subj):
    if al_eq(p, binder):
        return subj
    elif (pairp(p) and al_truthy(xan_proper_list_p(p)) and al_eq(head(p), sym("quote"))):
        return p
    elif (pairp(p) and
        al_truthy(xan_proper_list_p(p)) and
        (al_eq(head(p), sym("let")) or al_eq(head(p), sym("let*"))) and
        (xan_proper_list_len(p) >= 3) and
        al_truthy(xan_proper_list_p(head(tail(p))))):
        is_star = al_eq(head(p), sym("let*"))
        br = xan_t12_subst_let_binds(head(tail(p)), binder, subj, is_star, None, None)
        return cons(
            head(p),
            cons(
                head(br),
                (
                    tail(tail(p))
                    if al_truthy(tail(br))
                    else xan_t12_subst_pred_list(tail(tail(p)), binder, subj, None)
                )
            )
        )
    elif pairp(p):
        return cons(xan_t12_subst_pred(head(p), binder, subj), xan_t12_subst_pred(tail(p), binder, subj))
    else:
        return p

# Substitute `binder -> subj` across `let` / `let*` initializers while preserving binder names and stopping on `let*` shadowing.
# local
def xan_t12_subst_let_binds(bs, binder, subj, is_star, shad, acc):
    if (bs is None):
        return cons(reverse(acc), shad)
    else:
        b = head(bs)
        nb = (
            cons(head(b), cons(xan_t12_subst_pred(nth(1, b), binder, subj), tail(tail(b))))
            if (pairp(b) and pairp(tail(b)) and (not (al_truthy(is_star) and al_truthy(shad))))
            else b
        )
        bn = (head(b) if (pairp(b) and symbolp(head(b))) else (head(head(b)) if (pairp(b) and pairp(head(b)) and symbolp(head(head(b)))) else None))
        return xan_t12_subst_let_binds(tail(bs), binder, subj, is_star, (shad if al_truthy(shad) else al_eq(bn, binder)), cons(nb, acc))

# Instantiate every predicate of a refinement on a concrete subject. Substitution is capture-AVOIDING by
# refusing to capture: when the subject name already occurs in the predicate the contract would silently change
# meaning, so the whole annotation fails closed instead.
def xan_t12_refine_facts(ref, subj, ctx, acc):
    binder = al_at(ref, 0)
    preds = al_at(ref, 1)
    if ((not al_eq(subj, binder)) and al_truthy(xan_t12_pred_mentions_loop(preds, subj))):
        return cons(
            None,
            ("Refinement predicate of " + ctx + " already mentions '" + str(subj) + "', so binding it would capture that name (rename the parameter or the predicate)")
        )
    else:
        return cons(True, xan_t12_subst_pred_list(preds, binder, subj, acc))

# Substitute a refinement's binder across its whole predicate list.
def xan_t12_subst_pred_list(preds, binder, subj, acc):
    if (preds is None):
        return reverse(acc)
    else:
        return xan_t12_subst_pred_list(tail(preds), binder, subj, cons(xan_t12_subst_pred(head(preds), binder, subj), acc))

# Close one refined alias over its base chain: a chained alias such as (type PrivPort (Port p (<= p 1023)))
# carries the CONJUNCTION of the base alias's predicates and its own, both expressed over its own binder. The
# visiting set rejects a refinement cycle exactly as the alias cycle detector does for ordinary aliases.
def xan_t12_ref_close(an, rawmap, visiting, memo, depth):
    if (depth > xan_t12_max_ref_depth()):
        return cons(
            None,
            ("Refinement type alias chain deeper than " + str(xan_t12_max_ref_depth()) + " at '" + str(an) + "'")
        )
    elif (an in visiting):
        return cons(None, ("Cyclic refinement type alias involving '" + str(an) + "'"))
    elif (an in memo):
        return cons(True, memo)
    elif (not (an in rawmap)):
        return cons(True, memo)
    else:
        rec = rawmap.get(an)
        binder = al_at(rec, 0)
        preds = al_at(rec, 1)
        base = al_at(rec, 2)
        if (not (base in rawmap)):
            return cons(True, map_put(memo, an, [binder, preds]))
        else:
            return xan_let_ok(
                (m1(xan_t12_ref_close(base, rawmap, map_put(visiting, an, True), memo, al_wrap((depth + 1)))))(),
                (
                    lambda brec:
                        (
                            cons(True, map_put(m1, an, [binder, preds]))
                            if (brec is None)
                            else xan_let_ok(
                                (bf(xan_t12_refine_facts(brec, binder, ("type alias '" + str(an) + "'"), None)))(),
                                cons(True, map_put(m1, an, [binder, xan_append_fast(bf, preds)]))
                            )
                        )
                )(m1.get(base))
            )

# Close every refined alias over its base chain and attach the result to the normalized alias record, so the
# type resolver can find a refinement by alias name without changing any existing signature.
def xan_t12_attach_refines(anames, rawmap, norm_amap, memo):
    if (anames is None):
        return cons(True, norm_amap)
    else:
        an = head(anames)
        if (not (an in rawmap)):
            return xan_t12_attach_refines(tail(anames), rawmap, norm_amap, memo)
        else:
            return xan_let_ok(
                (m1(xan_t12_ref_close(an, rawmap, {}, memo, 0)))(),
                (
                    lambda rec, narec:
                        (
                            xan_t12_attach_refines(tail(anames), rawmap, norm_amap, m1)
                            if ((rec is None) or (narec is None))
                            else xan_t12_attach_refines(tail(anames), rawmap, map_put(norm_amap, an, [al_at(narec, 0), al_at(narec, 1), rec]), m1)
                        )
                )(m1.get(an), norm_amap.get(an))
            )

# The refinement a raw type expression carries, or nil: today exactly a bare reference to a refined alias.
def xan_t12_type_refine(ty, norm_amap):
    if (symbolp(ty) and (not (norm_amap is None)) and (ty in norm_amap)):
        rec = norm_amap.get(ty)
        if (al_len(rec) >= 3):
            return al_at(rec, 2)
        else:
            return None
    else:
        return None

# Same as `xan-t12-type-refine`, respecting bound type parameters in `tp-set` so a type parameter shadows an alias.
def xan_t12_type_refine_in(ty, norm_amap, tp_set):
    if (symbolp(ty) and (not (tp_set is None)) and (ty in tp_set)):
        return None
    else:
        return xan_t12_type_refine(ty, norm_amap)

# Does a raw type expression mention a refined alias anywhere at all (skipping bound type parameters in `tp-set`)?
def xan_t12_mentions_refine_loop(stk, norm_amap, tp_set):
    if (stk is None):
        return None
    else:
        e = head(stk)
        rem = tail(stk)
        if (symbolp(e) and (not (xan_t12_type_refine_in(e, norm_amap, tp_set) is None))):
            return True
        elif pairp(e):
            return xan_t12_mentions_refine_loop(cons(head(e), cons(tail(e), rem)), norm_amap, tp_set)
        else:
            return xan_t12_mentions_refine_loop(rem, norm_amap, tp_set)

# True when every argument of a parameterized ADT type expression is either a bare refined alias or completely free
# of refined aliases, so only direct generic-ADT arguments that the verifier discharges are admitted.
def xan_t12_data_ref_args_ok_p(args, norm_amap, tp_set):
    if (args is None):
        return True
    elif (not pairp(args)):
        return None
    elif ((not (xan_t12_type_refine_in(head(args), norm_amap, tp_set) is None)) or
        (not al_truthy(xan_t12_mentions_refine_loop([head(args)], norm_amap, tp_set)))):
        return xan_t12_data_ref_args_ok_p(tail(args), norm_amap, tp_set)
    else:
        return None

# True when `ty` is a top-level application of a declared parameterized `data` type whose arguments are each either
# a bare refined alias or refinement-free, so constructors prove and match binders assume those predicates.
def xan_t12_data_ref_app_p(ty, tmap, norm_amap, tp_set):
    return (
        (
            (
                (
                    (
                        xan_t12_data_ref_args_ok_p(tail(ty), norm_amap, tp_set)
                        if (xan_tmap_arity(tmap, head(ty)) > 0)
                        else None
                    )
                    if al_truthy(xan_tmap_data_p(tmap, head(ty)))
                    else None
                )
                if symbolp(head(ty))
                else None
            )
            if al_truthy(xan_proper_list_p(ty))
            else None
        )
        if pairp(ty)
        else None
    )

# The refinement a nullable `(? Alias)` type expression carries, skipping bound type parameters in `tp-set`.
def xan_t12_opt_type_refine_in(ty, norm_amap, tp_set):
    if (pairp(ty) and
        al_truthy(xan_proper_list_p(ty)) and
        al_num_eq(xan_proper_list_len(ty), 2) and
        symbolp(head(ty)) and
        al_equal(string_downcase(str(head(ty))), "?")):
        return xan_t12_type_refine_in(head(tail(ty)), norm_amap, tp_set)
    else:
        return None

# Wrapper preserving the 2-argument signature for callers without `tp-set`.
def xan_t12_opt_type_refine(ty, norm_amap):
    return xan_t12_opt_type_refine_in(ty, norm_amap, None)

# Wrap instantiated refinement predicates in a null guard `(or (null subj) ...)` for nullable `(? Alias)`.
def xan_t12_opt_wrap_facts(fs, subj):
    if (fs is None):
        return None
    elif (tail(fs) is None):
        return [[sym("or"), [sym("null"), subj], head(fs)]]
    else:
        return [[sym("or"), [sym("null"), subj], cons(sym("and"), fs)]]

# A refined alias is admitted only where the caller discharges its predicate: the whole type (or nullable
# `(? Alias)`) of a parameter or def return type, or a direct type argument of a top-level parameterized `data`
# type there. Anywhere else the predicate would be erased, so it fails closed.
def xan_t12_check_refine_pos_in(ty, tmap, norm_amap, tp_set, ctx, allow_top):
    top = (
        (
            True
            if (not (xan_t12_type_refine_in(ty, norm_amap, tp_set) is None))
            else (
                True
                if (not (xan_t12_opt_type_refine_in(ty, norm_amap, tp_set) is None))
                else al_or(
                    xan_t12_data_ref_app_p(ty, tmap, norm_amap, tp_set),
                    lambda: xan_t18_ref_container_app_p(ty, norm_amap, tp_set)
                )
            )
        )
        if al_truthy(allow_top)
        else None
    )
    if (al_truthy(top) or (not al_truthy(xan_t12_mentions_refine_loop([ty], norm_amap, tp_set)))):
        return cons(True, ty)
    else:
        return cons(
            None,
            ("Refinement type alias in " + ctx + " where nothing discharges its predicate: " + str(ty))
        )

# Wrapper preserving the 4-argument signature for callers without `tmap` or `tp-set`.
def xan_t12_check_refine_pos(ty, norm_amap, ctx, allow_top):
    return xan_t12_check_refine_pos_in(ty, None, norm_amap, None, ctx, allow_top)

# Expand one direct argument of a top-level generic `data` type, preserving a bare refined alias as an internal
# `(__xan_ref base binder pred ...)` node so its invariant survives alias expansion into the ADT kind.
def xan_t12_expand_data_arg(arg, norm_amap, tp_set):
    ref = xan_t12_type_refine_in(arg, norm_amap, tp_set)
    if (ref is None):
        return xan_expand_type(arg, norm_amap, tp_set)
    else:
        base = al_at(norm_amap.get(arg), 1)
        return cons(True, cons(sym("__xan_ref"), cons(base, cons(al_at(ref, 0), al_at(ref, 1)))))

# Expand all direct arguments of a top-level generic `data` type while preserving bare refined aliases.
def xan_t12_expand_data_args(args, norm_amap, tp_set, acc):
    if (args is None):
        return cons(True, reverse(acc))
    else:
        return xan_let_ok(
            (ea(xan_t12_expand_data_arg(head(args), norm_amap, tp_set)))(),
            xan_t12_expand_data_args(tail(args), norm_amap, tp_set, cons(ea, acc))
        )

# Expand aliases in a type expression, preserving bare refined aliases placed directly in top-level generic `data`
# arguments when `allow-top` is true so constructors and match binders can track and discharge their invariants.
def xan_t12_expand_type(ty, tmap, norm_amap, tp_set, allow_top):
    if (al_truthy(allow_top) and al_truthy(xan_t12_data_ref_app_p(ty, tmap, norm_amap, tp_set))):
        return xan_let_ok(
            (eargs(xan_t12_expand_data_args(tail(ty), norm_amap, tp_set, None)))(),
            cons(True, cons(head(ty), eargs))
        )
    elif (al_truthy(allow_top) and al_truthy(xan_t18_ref_container_app_p(ty, norm_amap, tp_set))):
        return xan_t18_expand_container_type(ty, norm_amap, tp_set)
    else:
        return xan_expand_type(ty, norm_amap, tp_set)

# Collect the implicit requires a function's refined parameter types contribute (including nullable `(? Alias)`),
# reading the RAW parameter specs so the alias name, and therefore its predicate, is still visible before alias
# expansion while respecting bound type parameters in `tp-set`.
def xan_t12_refine_param_facts_in(ps, norm_amap, tp_set, ctx, acc):
    if (not pairp(ps)):
        return cons(True, reverse(acc))
    else:
        p = head(ps)
        if (symbolp(p) and al_equal(string_downcase(str(p)), "&rest")):
            return cons(True, reverse(acc))
        elif (pairp(p) and
            al_truthy(xan_proper_list_p(p)) and
            (xan_proper_list_len(p) >= 2) and
            al_truthy(xan_name_sym_p(head(p)))):
            ref = xan_t12_type_refine_in(head(tail(p)), norm_amap, tp_set)
            oref = xan_t12_opt_type_refine_in(head(tail(p)), norm_amap, tp_set)
            if (not (ref is None)):
                return xan_let_ok(
                    (fs(xan_t12_refine_facts(ref, head(p), ctx, None)))(),
                    xan_t12_refine_param_facts_in(tail(ps), norm_amap, tp_set, ctx, xan_rev_append(fs, acc))
                )
            elif (not (oref is None)):
                return xan_let_ok(
                    (fs(xan_t12_refine_facts(oref, head(p), ctx, None)))(),
                    xan_t12_refine_param_facts_in(tail(ps), norm_amap, tp_set, ctx, xan_rev_append(xan_t12_opt_wrap_facts(fs, head(p)), acc))
                )
            else:
                return xan_t12_refine_param_facts_in(tail(ps), norm_amap, tp_set, ctx, acc)
        else:
            return xan_t12_refine_param_facts_in(tail(ps), norm_amap, tp_set, ctx, acc)

# Wrapper preserving the 4-argument signature for callers without `tp-set`.
def xan_t12_refine_param_facts(ps, norm_amap, ctx, acc):
    return xan_t12_refine_param_facts_in(ps, norm_amap, None, ctx, acc)

# The implicit ensures a refined def return type (or nullable `(? Alias)`) contributes, skipping bound type
# parameters in `tp-set`, so the result is PROVEN to satisfy the predicate instead of being assumed to.
def xan_t12_refine_ret_ens_in(ty, norm_amap, tp_set, ctx):
    ref = xan_t12_type_refine_in(ty, norm_amap, tp_set)
    oref = xan_t12_opt_type_refine_in(ty, norm_amap, tp_set)
    if (not (ref is None)):
        return xan_t12_refine_facts(ref, sym("result"), ctx, None)
    elif (not (oref is None)):
        return xan_let_ok(
            (fs(xan_t12_refine_facts(oref, sym("result"), ctx, None)))(),
            cons(True, xan_t12_opt_wrap_facts(fs, sym("result")))
        )
    else:
        return cons(True, None)

# Wrapper preserving the 3-argument signature for callers without `tp-set`.
def xan_t12_refine_ret_ens(ty, norm_amap, ctx):
    return xan_t12_refine_ret_ens_in(ty, norm_amap, None, ctx)

# A raw positional write to a declared struct or ADT value could install a field violating a refinement
# invariant, so it is named explicitly rather than falling through to the generic unmodelled-op message.
def xan_t12_struct_valued_p(a, env, smap, dmap):
    return (
        (
            (xan_t12_kind_has_inv_p(tail(env.get(a)), smap, dmap) if (a in env) else None)
            if (not (env is None))
            else None
        )
        if symbolp(a)
        else None
    )

# Validate a refined field's base type and build its canonical internal form `(__xan_ref base binder pred ...)`.
# The distinguished head keeps a refined field unambiguous everywhere a field type is inspected.
def xan_t12_mk_refined_field(base, binder, preds, tmap, amap, tp_set, ctx):
    if (preds is None):
        return cons(None, ("Refined field in " + ctx + " declares no predicate"))
    elif (xan_proper_list_len(preds) > xan_t12_max_ref_preds()):
        return cons(
            None,
            ("Refined field in " + ctx + " declares more than " + str(xan_t12_max_ref_preds()) + " predicates")
        )
    elif al_truthy(xan_t12_bad_binder_p(binder, tmap, amap, None)):
        return cons(
            None,
            ("Refinement binder '" + str(binder) + "' in " + ctx + " shadows a declared type or a builtin operation")
        )
    elif (not (xan_t12_pred_free_bad(preds, binder) is None)):
        return cons(
            None,
            ("Refined field in " + ctx + " uses the free name '" + str(xan_t12_pred_free_bad(preds, binder)) + "' in its predicate; a refinement may only constrain its own binder '" + str(binder) + "'")
        )
    elif (not al_truthy(xan_type_expr_expanded_p(base, tmap, tp_set, tp_set, None))):
        return cons(None, ("Invalid base type of refined field in " + ctx + ": " + str(base)))
    elif (not al_truthy(xan_tylen_free_loop([base], tp_set))):
        return cons(None, ("Refined field in " + ctx + " may not carry a vector length index: " + str(base)))
    else:
        return cons(True, cons(sym("__xan_ref"), cons(base, cons(binder, preds))))

# Resolve a struct or ADT field type, keeping any refinement attached so the constructor can PROVE it and the
# accessor or match binder may ASSUME it. Refined aliases, nullable `(? Alias)`, and inline `(Base binder pred ...)`
# are admitted; bound type parameters in `tp-set` always shadow same-named aliases.
def xan_t12_resolve_field_type(fty, tmap, norm_amap, tp_set, ctx):
    if (symbolp(fty) and (not (tp_set is None)) and (fty in tp_set)):
        return cons(True, fty)
    else:
        ref = xan_t12_type_refine_in(fty, norm_amap, tp_set)
        oref = xan_t12_opt_type_refine_in(fty, norm_amap, tp_set)
        if (not (ref is None)):
            return xan_t12_mk_refined_field(al_at(norm_amap.get(fty), 1), al_at(ref, 0), al_at(ref, 1), tmap, norm_amap, tp_set, ctx)
        elif (not (oref is None)):
            return xan_t12_mk_refined_field([sym("?"), al_at(norm_amap.get(head(tail(fty))), 1)], al_at(oref, 0), xan_t12_opt_wrap_facts(al_at(oref, 1), al_at(oref, 0)), tmap, norm_amap, tp_set, ctx)
        elif al_truthy(xan_t12_refine_shape_p(fty, tmap)):
            if (not (xan_t12_type_refine_in(head(fty), norm_amap, tp_set) is None)):
                return cons(
                    None,
                    ("Inline refined field in " + ctx + " may not refine another refinement alias; name the chained refinement with (type ...)")
                )
            else:
                return xan_let_ok(
                    (base(xan_resolve_type_expr(head(fty), tmap, norm_amap, tp_set, tp_set, ctx)))(),
                    xan_t12_mk_refined_field(base, head(tail(fty)), tail(tail(fty)), tmap, norm_amap, tp_set, ctx)
                )
        else:
            return xan_let_ok(
                (ef(xan_resolve_type_expr(fty, tmap, norm_amap, tp_set, tp_set, ctx)))(),
                cons(True, xan_t12_wrap_symset_field(ef))
            )

# A struct or ADT field whose type is a CLOSED singleton symbol union carries its membership exactly like a
# feature #6 refinement: the constructor proves it and the accessor hands it downstream (SPEC feature #4).
def xan_t12_wrap_symset_field(ef):
    ns = xan_t12_closed_symset_names(ef)
    if (ns is None):
        return ef
    else:
        return cons(
            sym("__xan_ref"),
            cons(ef, cons(sym("__xan_symv"), [xan_t12_symset_fact(sym("__xan_symv"), ns)]))
        )

# The (binder preds) refinement a canonical field type carries, or nil for an ordinary field.
def xan_t12_fty_ref(fty):
    if (pairp(fty) and
        al_truthy(xan_proper_list_p(fty)) and
        al_eq(head(fty), sym("__xan_ref")) and
        (xan_proper_list_len(tail(fty)) >= 3)):
        return [nth(2, fty), tail(tail(tail(fty)))]
    else:
        return None

# Strip the refinement wrapper from a field type, leaving the plain base every ordinary type query wants.
def xan_t12_fty_base(fty):
    if (xan_t12_fty_ref(fty) is None):
        return fty
    else:
        return head(tail(fty))

# True for the internal refined type-argument kind `(ref base-k binder pred1 ...)` carried inside generic ADT kinds.
def xan_t12_ref_k_p(k):
    return (pairp(k) and (al_eq(head(k), sym("ref")) and (pairp(tail(k)) and pairp(tail(tail(k))))))

# Base semantic kind underlying a refined type-argument kind `(ref base-k binder pred1 ...)`.
def xan_t12_ref_k_base(k):
    return head(tail(k))

# Refinement `(vec binder preds)` carried by a refined type-argument kind.
def xan_t12_ref_k_ref(k):
    return [head(tail(tail(k))), tail(tail(tail(k)))]

# Build a canonical refined type-argument kind, alpha-normalizing the binder to `__xan_refv` when capture-free so
# plain aliases over the same refinement share one structural kind.
def xan_t12_ref_k_make(base_k, binder, preds):
    if ((not al_eq(binder, sym("__xan_refv"))) and
        al_truthy(xan_t12_pred_mentions_loop(preds, sym("__xan_refv")))):
        return cons(sym("ref"), cons(base_k, cons(binder, preds)))
    else:
        return cons(
            sym("ref"),
            cons(
                base_k,
                cons(sym("__xan_refv"), xan_t12_subst_pred_list(preds, binder, sym("__xan_refv"), None))
            )
        )

# True when a semantic kind is or contains any refined type-argument kind `(ref ...)`.
def xan_t12_kind_has_ref_p(k):
    if al_truthy(xan_t12_ref_k_p(k)):
        return True
    elif (not pairp(k)):
        return None
    else:
        return al_or(xan_t12_kind_has_ref_p(head(k)), lambda: xan_t12_kind_has_ref_p(tail(k)))

# True when any kind in a list is or contains a refined type-argument kind `(ref ...)`.
def xan_t12_kinds_have_ref_p(ks):
    if (ks is None):
        return None
    elif al_truthy(xan_t12_kind_has_ref_p(head(ks))):
        return True
    else:
        return xan_t12_kinds_have_ref_p(tail(ks))

# True when any ADT type-argument kind carries a refinement or closed singleton symbol union invariant.
def xan_t12_args_have_inv_p(ks):
    if (ks is None):
        return None
    elif (al_truthy(xan_t12_ref_k_p(head(ks))) or al_truthy(xan_t12_symset_k_p(head(ks)))):
        return True
    else:
        return xan_t12_args_have_inv_p(tail(ks))

# Extract the `(vec binder preds)` invariant a field carries, from its own `(__xan_ref ...)` wrapper or from a bare
# generic type parameter bound in `tp-bind` to a refined `(ref ...)` or closed `(symset ...)` kind.
def xan_t12_field_ref(fty, tp_bind):
    own = xan_t12_fty_ref(fty)
    if (not (own is None)):
        return own
    elif (symbolp(fty) and (not (tp_bind is None)) and (fty in tp_bind)):
        k = tp_bind.get(fty)
        if al_truthy(xan_t12_ref_k_p(k)):
            return xan_t12_ref_k_ref(k)
        elif al_truthy(xan_t12_symset_k_p(k)):
            return [sym("__xan_symv"), [xan_t12_symset_fact(sym("__xan_symv"), tail(k))]]
        else:
            return None
    else:
        return None

# Collect per-field refinements for every `(name . type)` spec under `tp-bind` (used by constructor retyping).
def xan_t12_field_refs(fspecs, tp_bind, acc):
    if (fspecs is None):
        return reverse(acc)
    else:
        return xan_t12_field_refs(tail(fspecs), tp_bind, cons(xan_t12_field_ref(tail(head(fspecs)), tp_bind), acc))

# Prove the field invariants a constructor's or updater's arguments must satisfy, including invariants coming from
# refined or closed-symbol-union type arguments bound in `tp-bind`.
def xan_t12_prove_field_invs_in(fspecs, tp_bind, aids, aks, st, genv, ctx):
    if ((fspecs is None) or (aids is None) or (aks is None)):
        return cons(True, st)
    else:
        ref = xan_t12_field_ref(tail(head(fspecs)), tp_bind)
        if (ref is None):
            return xan_t12_prove_field_invs_in(tail(fspecs), tp_bind, tail(aids), tail(aks), st, genv, ctx)
        else:
            return xan_let_ok(
                (s1(
                    xan_vc_prove_preds_on_st(
                        al_at(ref, 1),
                        map_put({}, al_at(ref, 0), cons(head(aids), head(aks))),
                        xan_st_ev_off(st),
                        genv,
                        ("field invariant of " + ctx)
                    )
                ))(),
                xan_t12_prove_field_invs_in(tail(fspecs), tp_bind, tail(aids), tail(aks), xan_st_ev_restore(s1, st), genv, ctx)
            )

# Prove declared field invariants on monomorphic struct/updater arguments (no generic `tp-bind`).
def xan_t12_prove_field_invs(fspecs, aids, aks, st, genv, ctx):
    return xan_t12_prove_field_invs_in(fspecs, None, aids, aks, st, genv, ctx)

# Prove closed-symbol-union membership at a polymorphic call site whose instantiated parameter kind is a `symset`,
# so an unvalidated value cannot enter a recursive generic callee without establishing membership.
def xan_t12_prove_symset_args(aids, aks, pkinds, st, genv, fname):
    if ((aids is None) or (aks is None) or (pkinds is None)):
        return cons(True, st)
    else:
        pk = head(pkinds)
        if (not al_truthy(xan_t12_symset_k_p(pk))):
            return xan_t12_prove_symset_args(tail(aids), tail(aks), tail(pkinds), st, genv, fname)
        else:
            f = xan_t12_symset_fact(sym("__xan_symv"), tail(pk))
            return xan_let_ok(
                (s1(
                    xan_vc_prove_preds_on_st(
                        [f],
                        map_put({}, sym("__xan_symv"), cons(head(aids), head(aks))),
                        xan_st_ev_off(st),
                        genv,
                        ("requires of " + str(fname))
                    )
                ))(),
                xan_t12_prove_symset_args(tail(aids), tail(aks), tail(pkinds), xan_st_ev_restore(s1, st), genv, fname)
            )

# Assume a refined field's invariant on an accessor result, so downstream code may USE it. This is sound only
# because every constructor of the type proved the same predicate for that field.
def xan_t12_accessor_sts(fty, gid, rk, st, genv):
    ref = xan_t12_fty_ref(fty)
    if (ref is None):
        return cons(True, [st])
    else:
        return xan_let_ok(
            (sts(
                xan_vc_assume_preds(
                    al_at(ref, 1),
                    map_put({}, al_at(ref, 0), cons(gid, xan_strip_utd(rk))),
                    [xan_st_ev_off(st)],
                    genv
                )
            ))(),
            cons(True, xan_st_ev_restore_list(sts, st, None))
        )

# Assume one field refinement `(vec binder preds)` on term `fid` across every state in `sts`, enforcing the branch cap.
def xan_t12_assume_ref_on_sts(ref, fid, fk, sts, genv, acc):
    if (sts is None):
        return cons(True, reverse(acc))
    else:
        s = head(sts)
        return xan_let_ok(
            (ns(
                xan_vc_assume_preds(
                    al_at(ref, 1),
                    map_put({}, al_at(ref, 0), cons(fid, xan_strip_utd(fk))),
                    [xan_st_ev_off(s)],
                    genv
                )
            ))(),
            (
                lambda nacc:
                    (
                        cons(None, "Verification failed: branch explosion limit (128) exceeded")
                        if (xan_proper_list_len(nacc) > 128)
                        else xan_t12_assume_ref_on_sts(ref, fid, fk, tail(sts), genv, nacc)
                    )
            )(xan_rev_append(xan_st_ev_restore_list(ns, s, None), acc))
        )

# Assume every non-wildcard matched ADT variant field's declared invariant (and closed symbol-union membership) on the
# unpacked field term IDs `fids`, mirroring `xan-t12-accessor-sts` for `match` binders on validated ADT values.
def xan_t12_match_field_invs(pats, fspecs, tp_bind, fids, fks, sts, genv):
    if (sts is None):
        return cons(True, None)
    elif ((pats is None) or (fspecs is None) or (fids is None) or (fks is None)):
        return cons(True, sts)
    elif al_eq(head(pats), sym("_")):
        return xan_t12_match_field_invs(tail(pats), tail(fspecs), tp_bind, tail(fids), tail(fks), sts, genv)
    else:
        ref = xan_t12_field_ref(tail(head(fspecs)), tp_bind)
        if (ref is None):
            return xan_t12_match_field_invs(tail(pats), tail(fspecs), tp_bind, tail(fids), tail(fks), sts, genv)
        else:
            return xan_let_ok(
                (sts1(xan_t12_assume_ref_on_sts(ref, head(fids), head(fks), sts, genv, None)))(),
                xan_t12_match_field_invs(tail(pats), tail(fspecs), tp_bind, tail(fids), tail(fks), sts1, genv)
            )

# Record an `utd-arg` path fact for every unvalidated constructor argument so nested `match` patterns on a freshly
# constructed wrapper never launder an unvalidated inner ADT value into a trusted field invariant.
def xan_t12_add_utd_facts(st, aids, aks):
    if ((aids is None) or (aks is None)):
        return st
    elif al_truthy(xan_utd_p(head(aks))):
        return xan_t12_add_utd_facts(xan_st_add_ev_fact(st, sym("utd-arg"), [head(aids)]), tail(aids), tail(aks))
    else:
        return xan_t12_add_utd_facts(st, tail(aids), tail(aks))

# Scan an event log for an `utd-arg` fact tagging term ID `tid`.
def xan_t12_ev_utd_arg_loop(tid, evs):
    if (evs is None):
        return None
    elif (al_eq(al_at(head(evs), 0), sym("utd-arg")) and al_num_eq(head(al_at(head(evs), 1)), tid)):
        return True
    else:
        return xan_t12_ev_utd_arg_loop(tid, tail(evs))

# True when term `tid` was passed as an unvalidated constructor argument on this path.
def xan_t12_ev_utd_arg_p(tid, st):
    return xan_t12_ev_utd_arg_loop(tid, xan_st_evs(st))

# True when any field spec of a struct or ADT variant carries a refinement invariant.
def xan_t12_fspecs_refined_p(fspecs):
    if (fspecs is None):
        return None
    elif (not (xan_t12_fty_ref(tail(head(fspecs))) is None)):
        return True
    else:
        return xan_t12_fspecs_refined_p(tail(fspecs))

# True when any variant of an ADT carries a refined field.
def xan_t12_variants_refined_p(vs):
    if (vs is None):
        return None
    elif al_truthy(xan_t12_fspecs_refined_p(tail(head(vs)))):
        return True
    else:
        return xan_t12_variants_refined_p(tail(vs))

# True when a semantic kind names a declared struct or ADT that carries at least one field invariant, which is
# exactly when a raw positional write could forge a value no constructor would have been allowed to build.
def xan_t12_kind_has_inv_p(k, smap, dmap):
    kk = xan_strip_utd(k)
    if (not pairp(kk)):
        return None
    elif (al_eq(head(kk), sym("struct")) and (not (smap is None)) and (head(tail(kk)) in smap)):
        return xan_t12_fspecs_refined_p(al_at(smap.get(head(tail(kk))), 1))
    elif (al_eq(head(kk), sym("data")) and (not (dmap is None)) and (head(tail(kk)) in dmap)):
        return al_or(
            xan_t12_variants_refined_p(al_at(dmap.get(head(tail(kk))), 1)),
            lambda: xan_t12_args_have_inv_p(tail(tail(kk)))
        )
    else:
        return None

# True when any argument type expression in `args` is a refined wrapper or closed singleton symbol union.
def xan_t12_ty_args_have_inv_p(args):
    if (not pairp(args)):
        return None
    elif ((not (xan_t12_fty_ref(head(args)) is None)) or
        al_truthy(xan_t12_closed_symset_type_p(head(args)))):
        return True
    else:
        return xan_t12_ty_args_have_inv_p(tail(args))

# Record every generic ADT name in `ty` that is instantiated with a refined or closed-symbol-union type argument.
def xan_t12_ty_collect_inv_adts(ty, dmap, acc):
    if (pairp(ty) and
        al_truthy(xan_proper_list_p(ty)) and
        symbolp(head(ty)) and
        (not (dmap is None)) and
        (head(ty) in dmap) and
        al_truthy(xan_t12_ty_args_have_inv_p(tail(ty)))):
        return map_put(acc, head(ty), True)
    else:
        return acc

# Scan a list of signature types for generic ADTs instantiated with refined or closed-symbol-union type arguments.
def xan_t12_tys_collect_inv_adts(tys, dmap, acc):
    if (tys is None):
        return acc
    else:
        return xan_t12_tys_collect_inv_adts(tail(tys), dmap, xan_t12_ty_collect_inv_adts(head(tys), dmap, acc))

# Scan a list of `(name . type)` field specs for generic ADTs instantiated with refined or closed-symbol-union args.
def xan_t12_fspecs_collect_inv_adts(fspecs, dmap, acc):
    if (fspecs is None):
        return acc
    else:
        return xan_t12_fspecs_collect_inv_adts(tail(fspecs), dmap, xan_t12_ty_collect_inv_adts(xan_t12_fty_base(tail(head(fspecs))), dmap, acc))

# Scan all struct declarations in `smap` for fields instantiating a generic ADT with invariants.
def xan_t12_smap_collect_inv_adts(snames, smap, dmap, acc):
    if (snames is None):
        return acc
    else:
        srec = smap.get(head(snames))
        return xan_t12_smap_collect_inv_adts(tail(snames), smap, dmap, (acc if (srec is None) else xan_t12_fspecs_collect_inv_adts(al_at(srec, 1), dmap, acc)))

# Scan all variant field lists of one ADT for fields instantiating a generic ADT with invariants.
def xan_t12_vars_collect_inv_adts(vs, dmap, acc):
    if (vs is None):
        return acc
    else:
        return xan_t12_vars_collect_inv_adts(tail(vs), dmap, xan_t12_fspecs_collect_inv_adts(tail(head(vs)), dmap, acc))

# Scan all `data` declarations in `dmap` for variant fields instantiating a generic ADT with invariants.
def xan_t12_dmap_collect_inv_adts(dnames, dmap, acc):
    if (dnames is None):
        return acc
    else:
        drec = dmap.get(head(dnames))
        return xan_t12_dmap_collect_inv_adts(tail(dnames), dmap, (acc if (drec is None) else xan_t12_vars_collect_inv_adts(al_at(drec, 1), dmap, acc)))

# Collect every generic ADT name whose signature or struct/ADT field uses a refined or closed-symbol-union type
# argument anywhere in the program, so effectful bodies cannot construct unchecked instances of those generic ADTs.
def xan_t12_collect_inv_adts(defuns, smap, dmap, acc):
    a0 = (acc if (smap is None) else xan_t12_smap_collect_inv_adts(map_keys(smap), smap, dmap, acc))
    a1 = (a0 if (dmap is None) else xan_t12_dmap_collect_inv_adts(map_keys(dmap), dmap, a0))
    return xan_t12_defuns_collect_inv_adts(defuns, dmap, a1)

# Collect generic ADTs instantiated with invariants across every defun's parameter and return types.
def xan_t12_defuns_collect_inv_adts(defuns, dmap, acc):
    if (defuns is None):
        return acc
    else:
        d = head(defuns)
        __th_1 = acc
        __th_2 = xan_t12_tys_collect_inv_adts(al_at(d, 2), dmap, __th_1)
        __th_3 = xan_t12_ty_collect_inv_adts(al_at(d, 3), dmap, __th_2)
        return xan_t12_defuns_collect_inv_adts(tail(defuns), dmap, __th_3)

# Does a call head construct or functionally update a value whose type carries a declared or instantiated invariant?
def xan_t12_inv_ctor_p(hd, sopmap, vmap, inv_adts):
    if ((not (sopmap is None)) and (hd in sopmap)):
        d = sopmap.get(hd)
        return (
            al_or(
                xan_t12_fspecs_refined_p(al_at(al_at(d, 2), 1)),
                lambda: (al_bool((not (inv_adts is None))) and al_bool((al_at(d, 1) in inv_adts)))
            )
            if (al_eq(al_at(d, 0), sym("make")) or al_eq(al_at(d, 0), sym("with")))
            else None
        )
    elif ((not (vmap is None)) and (hd in vmap)):
        vrec = vmap.get(hd)
        return al_or(
            xan_t12_fspecs_refined_p(al_at(vrec, 2)),
            lambda: (al_bool((not (inv_adts is None))) and al_bool((al_at(vrec, 0) in inv_adts)))
        )
    else:
        return None

# True when any parameter kind in `ks` carries an invariant: a closed symbol union, a refined kind, or a struct or
# ADT kind that carries one through its declaration or type arguments (`inv-set` from `xan-t14-inv-types`).
def xan_t12_params_have_inv_p(ks, inv_set):
    return xan_t14_kind_inv_in_p(ks, inv_set)

# Collect every typed pure function in `tsigs` whose entry assumes a precondition or invariant-bearing generic ADT
# parameter, since a non-pure or effect-polymorphic body raises no proof obligations to discharge it.
def xan_t12_collect_inv_fns_loop(names, tsigs, inv_set, acc):
    if (names is None):
        return acc
    else:
        nm = head(names)
        sig = tsigs.get(nm)
        has_inv = (
            (True if (not (al_at(sig, 3) is None)) else xan_t12_params_have_inv_p(al_at(sig, 1), inv_set))
            if (not (sig is None))
            else None
        )
        return xan_t12_collect_inv_fns_loop(tail(names), tsigs, inv_set, (map_put(acc, nm, True) if al_truthy(has_inv) else acc))

# Map every pure function requiring caller-discharged preconditions or invariant-carrying args to `t`; when any
# declared type carries an invariant, the raw positional writes `vec-set` and `put` join the set, since an
# effectful body could forge a payload with them.
def xan_t12_collect_inv_fns(tsigs, inv_set):
    fns = ({} if (tsigs is None) else xan_t12_collect_inv_fns_loop(map_keys(tsigs), tsigs, inv_set, {}))
    if al_num_eq(al_len(inv_set), 0):
        return fns
    else:
        return map_put(map_put(fns, sym("vec-set"), True), sym("put"), True)

# Extract parameter variable names from a lambda parameter list (bare, typed, refined, or `&rest`).
def xan_t12_eff_lam_pnames(ps, acc):
    if (not pairp(ps)):
        return acc
    elif (symbolp(head(ps)) and al_truthy(xan_rest_kw_p(head(ps)))):
        return xan_t12_eff_lam_pnames(tail(ps), acc)
    elif al_truthy(xan_name_sym_p(head(ps))):
        return xan_t12_eff_lam_pnames(tail(ps), map_put(acc, head(ps), True))
    elif (pairp(head(ps)) and al_truthy(xan_name_sym_p(head(head(ps))))):
        return xan_t12_eff_lam_pnames(tail(ps), map_put(acc, head(head(ps)), True))
    else:
        return xan_t12_eff_lam_pnames(tail(ps), acc)

# Skip optional `-> RetType` and `(!eff)` annotations at the head of a lambda body list.
def xan_t12_eff_lam_body(rest):
    r1 = (
        tail(tail(rest))
        if (pairp(rest) and al_truthy(xan_arrow_sym_p(head(rest))) and pairp(tail(rest)))
        else rest
    )
    r2 = (tail(r1) if (pairp(r1) and al_truthy(xan_cap_form_p(head(r1))) and pairp(tail(r1))) else r1)
    return r2

# Walk a list of expressions inside a non-pure body under lexical binder set `bnd`.
def xan_t12_walk_eff_list(xs, bnd, sopmap, vmap, inv_adts, inv_fns, fname):
    if (not pairp(xs)):
        return cons(True, None)
    else:
        return xan_let_ok(
            (_r(xan_t12_walk_eff_expr(head(xs), bnd, sopmap, vmap, inv_adts, inv_fns, fname)))(),
            xan_t12_walk_eff_list(tail(xs), bnd, sopmap, vmap, inv_adts, inv_fns, fname)
        )

# Walk `let`/`let*`/`par-let` binding RHSes (skipping type annotations) and return the extended binder map.
def xan_t12_walk_eff_binds(bs, bnd, cur_bnd, seq_p, sopmap, vmap, inv_adts, inv_fns, fname):
    if (not pairp(bs)):
        return cons(True, cur_bnd)
    else:
        b = head(bs)
        if (not (pairp(b) and al_truthy(xan_proper_list_p(b)) and (xan_proper_list_len(b) >= 2))):
            return xan_t12_walk_eff_binds(tail(bs), bnd, cur_bnd, seq_p, sopmap, vmap, inv_adts, inv_fns, fname)
        else:
            lp = (xan_let_lhs_parts(head(b)) if al_num_eq(xan_proper_list_len(b), 2) else None)
            vnm = (head(lp) if (not (lp is None)) else (head(b) if al_truthy(xan_name_sym_p(head(b))) else None))
            rhs = xan_t12_last_of(b)
            eval_bnd = (cur_bnd if al_truthy(seq_p) else bnd)
            return xan_let_ok(
                (_r(xan_t12_walk_eff_expr(rhs, eval_bnd, sopmap, vmap, inv_adts, inv_fns, fname)))(),
                xan_t12_walk_eff_binds(tail(bs), bnd, (cur_bnd if (vnm is None) else map_put(cur_bnd, vnm, True)), seq_p, sopmap, vmap, inv_adts, inv_fns, fname)
            )

# Walk `match` clauses in a non-pure body, skipping constructor heads in patterns while checking guards and bodies.
def xan_t12_walk_eff_match(cls, bnd, sopmap, vmap, inv_adts, inv_fns, fname):
    if (not pairp(cls)):
        return cons(True, None)
    else:
        sr = xan_split_match_clause(head(cls))
        if (al_at(sr, 0) is None):
            return xan_t12_walk_eff_match(tail(cls), bnd, sopmap, vmap, inv_adts, inv_fns, fname)
        else:
            pvars = xan_pat_var_list(al_at(sr, 1), vmap, None)
            bnd1 = xan_mod_bind_syms(pvars, bnd)
            return xan_let_ok(
                (_g(
                    (
                        xan_t12_walk_eff_expr(al_at(sr, 3), bnd1, sopmap, vmap, inv_adts, inv_fns, fname)
                        if al_truthy(al_at(sr, 2))
                        else cons(True, None)
                    )
                ))(_b(xan_t12_walk_eff_list(al_at(sr, 4), bnd1, sopmap, vmap, inv_adts, inv_fns, fname))),
                xan_t12_walk_eff_match(tail(cls), bnd, sopmap, vmap, inv_adts, inv_fns, fname)
            )

# Walk `case` clauses in a non-pure body, skipping literal datum key lists and checking clause bodies.
def xan_t12_walk_eff_case(cls, bnd, sopmap, vmap, inv_adts, inv_fns, fname):
    if (not pairp(cls)):
        return cons(True, None)
    else:
        cl = head(cls)
        return xan_let_ok(
            (_b(
                (
                    xan_t12_walk_eff_list(tail(cl), bnd, sopmap, vmap, inv_adts, inv_fns, fname)
                    if pairp(cl)
                    else cons(True, None)
                )
            ))(),
            xan_t12_walk_eff_case(tail(cls), bnd, sopmap, vmap, inv_adts, inv_fns, fname)
        )

# Walk one expression in a non-pure or effect-polymorphic body, rejecting any unshadowed reference (direct call,
# `funcall`, `apply`, `#'`, `pmap-vec`, or value use) to an invariant constructor/maker/updater or to a pure
# function whose preconditions or refined generic-ADT parameters cannot be discharged in a non-pure body.
def xan_t12_walk_eff_expr(e, bnd, sopmap, vmap, inv_adts, inv_fns, fname):
    if symbolp(e):
        if ((not (bnd is None)) and (e in bnd)):
            return cons(True, None)
        elif al_truthy(xan_t12_inv_ctor_p(e, sopmap, vmap, inv_adts)):
            return cons(
                None,
                ("Effectful function '" + str(fname) + "' builds or references '" + str(e) + "', whose type declares a field invariant: an effectful body raises no proof" + " obligations, so nothing could establish it (construct the value in a pure function)")
            )
        elif ((al_eq(e, sym("vec-set")) or al_eq(e, sym("put"))) and
            (not (inv_fns is None)) and
            (e in inv_fns)):
            return cons(
                None,
                ("Effectful function '" + str(fname) + "' uses '" + str(e) + "' in a program whose declared types" + " carry field invariants: a raw positional write could forge such a payload (fail closed)")
            )
        elif ((not (inv_fns is None)) and (e in inv_fns)):
            return cons(
                None,
                ("Effectful function '" + str(fname) + "' calls or references '" + str(e) + "', whose precondition or refined parameter invariant cannot be discharged in a" + " non-pure body (call it from a pure function)")
            )
        else:
            return cons(True, None)
    elif ((not pairp(e)) or (not al_truthy(xan_proper_list_p(e)))):
        return cons(True, None)
    elif al_eq(head(e), sym("quote")):
        return cons(True, None)
    elif (symbolp(head(e)) and
        (al_eq(head(e), sym("let")) or al_eq(head(e), sym("let*")) or al_eq(head(e), sym("par-let"))) and
        (xan_proper_list_len(e) >= 2) and
        al_truthy(xan_proper_list_p(head(tail(e))))):
        return xan_let_ok(
            (bnd1(xan_t12_walk_eff_binds(head(tail(e)), bnd, bnd, al_eq(head(e), sym("let*")), sopmap, vmap, inv_adts, inv_fns, fname)))(),
            xan_t12_walk_eff_list(tail(tail(e)), bnd1, sopmap, vmap, inv_adts, inv_fns, fname)
        )
    elif (symbolp(head(e)) and
        (al_eq(head(e), sym("bind")) or al_eq(head(e), sym("mv-let"))) and
        (xan_proper_list_len(e) >= 4) and
        al_truthy(xan_proper_list_p(head(tail(e))))):
        return xan_let_ok(
            (_p_2(xan_t12_walk_eff_expr(nth(2, e), bnd, sopmap, vmap, inv_adts, inv_fns, fname)))(),
            xan_t12_walk_eff_list(tail(tail(tail(e))), xan_t12_eff_lam_pnames(head(tail(e)), bnd), sopmap, vmap, inv_adts, inv_fns, fname)
        )
    elif (symbolp(head(e)) and
        al_eq(head(e), sym("lambda")) and
        (xan_proper_list_len(e) >= 3) and
        al_truthy(xan_proper_list_p(head(tail(e))))):
        return xan_t12_walk_eff_list(xan_t12_eff_lam_body(tail(tail(e))), xan_t12_eff_lam_pnames(head(tail(e)), bnd), sopmap, vmap, inv_adts, inv_fns, fname)
    elif (symbolp(head(e)) and al_eq(head(e), sym("match")) and (xan_proper_list_len(e) >= 2)):
        return xan_let_ok(
            (_s(xan_t12_walk_eff_expr(head(tail(e)), bnd, sopmap, vmap, inv_adts, inv_fns, fname)))(),
            xan_t12_walk_eff_match(tail(tail(e)), bnd, sopmap, vmap, inv_adts, inv_fns, fname)
        )
    elif (symbolp(head(e)) and al_eq(head(e), sym("case")) and (xan_proper_list_len(e) >= 2)):
        return xan_let_ok(
            (_s(xan_t12_walk_eff_expr(head(tail(e)), bnd, sopmap, vmap, inv_adts, inv_fns, fname)))(),
            xan_t12_walk_eff_case(tail(tail(e)), bnd, sopmap, vmap, inv_adts, inv_fns, fname)
        )
    elif (symbolp(head(e)) and al_eq(head(e), sym("the")) and al_num_eq(xan_proper_list_len(e), 3)):
        return xan_t12_walk_eff_expr(nth(2, e), bnd, sopmap, vmap, inv_adts, inv_fns, fname)
    else:
        return xan_t12_walk_eff_list(e, bnd, sopmap, vmap, inv_adts, inv_fns, fname)

# Walk all non-pure defuns rejecting unchecked invariant constructions and calls into invariant-assuming pure defs.
def xan_t12_check_eff_ctors_loop(defuns, sopmap, vmap, inv_adts, inv_fns):
    if (defuns is None):
        return cons(True, None)
    else:
        d = head(defuns)
        if al_eq(al_at(d, 4), sym("pure")):
            return xan_t12_check_eff_ctors_loop(tail(defuns), sopmap, vmap, inv_adts, inv_fns)
        else:
            return xan_let_ok(
                (_r(xan_t12_walk_eff_list(al_at(d, 9), xan_mod_bind_syms(al_at(d, 1), {}), sopmap, vmap, inv_adts, inv_fns, al_at(d, 0))))(),
                xan_t12_check_eff_ctors_loop(tail(defuns), sopmap, vmap, inv_adts, inv_fns)
            )

# Program-wide guard: a declared or instantiated invariant may only be established or consumed where the kernel checks it.
def xan_t12_check_eff_ctors_in(defuns, sopmap, vmap, smap, dmap, tsigs):
    inv_set = xan_t14_inv_types(smap, dmap)
    return xan_t12_check_eff_ctors_loop(defuns, sopmap, vmap, xan_t12_collect_inv_adts(defuns, smap, dmap, inv_set), xan_t12_collect_inv_fns(tsigs, inv_set))

# Wrapper preserving the 3-argument signature for callers without `smap`, `dmap`, or `tsigs`.
def xan_t12_check_eff_ctors(defuns, sopmap, vmap):
    return xan_t12_check_eff_ctors_loop(defuns, sopmap, vmap, {}, {})

# Does a raw alias target mention any refinement alias name anywhere inside it?
def xan_t12_raw_ref_loop(stk, rawmap):
    if (stk is None):
        return None
    else:
        e = head(stk)
        rem = tail(stk)
        if (symbolp(e) and (not (rawmap is None)) and (e in rawmap)):
            return True
        elif pairp(e):
            return xan_t12_raw_ref_loop(cons(head(e), cons(tail(e), rem)), rawmap)
        else:
            return xan_t12_raw_ref_loop(rem, rawmap)

# An alias target that MENTIONS a refinement without being one would expand to the bare base and erase the
# predicate at every use of the alias, so it fails closed here beside the existing alias cycle and size checks.
# A bare alias to a refined alias is not caught: the inheritance pass already gave it its own refinement.
def xan_t12_check_alias_refines(anames, amap, rawmap):
    if (anames is None):
        return cons(True, None)
    else:
        an = head(anames)
        arec = amap.get(an)
        tgt = (None if (arec is None) else al_at(arec, 1))
        if ((an in rawmap) or (arec is None) or (not al_truthy(xan_t12_raw_ref_loop([tgt], rawmap)))):
            return xan_t12_check_alias_refines(tail(anames), amap, rawmap)
        else:
            return cons(
                None,
                ("Type alias '" + str(an) + "' mentions a refinement type alias where its predicate would be erased: " + str(tgt))
            )

# Reject a refinement binder that shadows a declared nominal struct/ADT name or a builtin operation: the
# predicate would then read as if it constrained that declaration rather than the refined value. Type aliases
# (`amap`) are scoped per declaration and do not block binders in other aliases.
def xan_t12_bad_binder_p(b, tmap, amap, own):
    return (
        (
            True
            if ((not (tmap is None)) and (b in tmap) and ((amap is None) or (not (b in amap))))
            else xan_reserved_op_p(b)
        )
        if (not al_eq(b, own))
        else None
    )

# True when a field type expression stores an invariant: a refinement or closed symbol union at any depth, or a
# mention of a struct or ADT name already known to carry one.
def xan_t14_ty_inv_p(stk, inv_set):
    if (stk is None):
        return None
    else:
        ty = head(stk)
        if (not (xan_t12_fty_ref(ty) is None)):
            return True
        elif al_truthy(xan_t12_closed_symset_type_p(ty)):
            return True
        elif symbolp(ty):
            if ((not (ty is None)) and (ty in inv_set)):
                return True
            else:
                return xan_t14_ty_inv_p(tail(stk), inv_set)
        elif (pairp(ty) and al_truthy(xan_proper_list_p(ty)) and (not al_eq(head(ty), sym("quote")))):
            return xan_t14_ty_inv_p(xan_rev_append(ty, tail(stk)), inv_set)
        else:
            return xan_t14_ty_inv_p(tail(stk), inv_set)

# Field type expressions of every variant of one ADT record.
def xan_t14_variant_ftys(vs, acc):
    if (not pairp(vs)):
        return acc
    else:
        return xan_t14_variant_ftys(tail(vs), xan_t14_fspec_ftys(tail(head(vs)), acc))

# Field type expressions of a `(name . type)` field-spec list.
def xan_t14_fspec_ftys(fs, acc):
    if (not pairp(fs)):
        return acc
    else:
        return xan_t14_fspec_ftys(tail(fs), cons(tail(head(fs)), acc))

# One fixpoint round: adds every struct or ADT name whose fields carry an invariant; returns (changed . set).
def xan_t14_inv_round(names, smap, dmap, set_2, changed):
    if (names is None):
        return cons(changed, set_2)
    else:
        nm = head(names)
        ftys = (xan_t14_fspec_ftys(al_at(smap.get(nm), 1), None) if ((not (smap is None)) and (nm in smap)) else (xan_t14_variant_ftys(al_at(dmap.get(nm), 1), None) if ((not (dmap is None)) and (nm in dmap)) else None))
        if ((nm in set_2) or (not al_truthy(xan_t14_ty_inv_p(ftys, set_2)))):
            return xan_t14_inv_round(tail(names), smap, dmap, set_2, changed)
        else:
            return xan_t14_inv_round(tail(names), smap, dmap, map_put(set_2, nm, True), True)

# Iterates the round until no name is added; bounded by the number of declarations.
def xan_t14_inv_fix(names, smap, dmap, set_2, fuel):
    r = xan_t14_inv_round(names, smap, dmap, set_2, None)
    if ((head(r) is None) or (fuel <= 0)):
        return tail(r)
    else:
        return xan_t14_inv_fix(names, smap, dmap, tail(r), al_wrap((fuel - 1)))

# Every declared struct or ADT whose values carry a field invariant directly or through a nested field, so an
# unchecked value of that type could break an invariant some `match` binder or accessor assumes.
def xan_t14_inv_types(smap, dmap):
    names = xan_rev_append(
        (None if (smap is None) else map_keys(smap)),
        (None if (dmap is None) else map_keys(dmap))
    )
    return xan_t14_inv_fix(names, smap, dmap, {}, al_wrap((1 + xan_proper_list_len(names))))

# True when a semantic kind carries an invariant anywhere: a refined or closed-union kind, or a struct or ADT kind
# whose declaration (or any type argument) carries one.
def xan_t14_kind_inv_in_p(stk, inv_set):
    if (stk is None):
        return None
    else:
        k = xan_strip_utd(head(stk))
        if (al_truthy(xan_t12_ref_k_p(k)) or
            al_truthy(xan_t12_symset_k_p(k)) or
            al_truthy(xan_t18_ref_container_kind_p(k))):
            return True
        elif (not (pairp(k) and al_truthy(xan_proper_list_p(k)))):
            return xan_t14_kind_inv_in_p(tail(stk), inv_set)
        elif ((al_eq(head(k), sym("struct")) or al_eq(head(k), sym("data"))) and
            pairp(tail(k)) and
            (head(tail(k)) in inv_set)):
            return True
        else:
            return xan_t14_kind_inv_in_p(xan_rev_append(tail(k), tail(stk)), inv_set)

# True when a parameter or field slot stores a struct or ADT whose invariant the receiver assumes; a bare refined or
# closed-union slot is excluded, since its `requires` is proved at every call site, and container elements stay
# unvalidated in the receiver anyway.
def xan_t14_slot_inv_p(k, inv_set):
    kk = xan_strip_utd(k)
    if (not pairp(kk)):
        return None
    elif al_truthy(xan_t18_ref_container_kind_p(kk)):
        return True
    elif ((al_eq(head(kk), sym("struct")) or al_eq(head(kk), sym("data"))) and pairp(tail(kk))):
        return (True if (head(tail(kk)) in inv_set) else xan_t14_kind_inv_in_p(tail(tail(kk)), inv_set))
    elif al_eq(head(kk), sym("opt")):
        return xan_t14_slot_inv_p(tail(kk), inv_set)
    elif (al_eq(head(kk), sym("union")) or al_eq(head(kk), sym("tuple"))):
        return xan_t14_slots_inv_p(tail(kk), inv_set)
    else:
        return None

# True when any kind in a member list is an invariant-carrying slot.
def xan_t14_slots_inv_p(ks, inv_set):
    if (not pairp(ks)):
        return None
    elif al_truthy(xan_t14_slot_inv_p(head(ks), inv_set)):
        return True
    else:
        return xan_t14_slots_inv_p(tail(ks), inv_set)

# True when term `tid` is a `match` binder whose field invariant was assumed from a validated scrutinee.
def xan_t14_ev_inv_ok_p(tid, evs):
    if (evs is None):
        return None
    elif (al_eq(al_at(head(evs), 0), sym("inv-ok")) and al_num_eq(head(al_at(head(evs), 1)), tid)):
        return True
    else:
        return xan_t14_ev_inv_ok_p(tid, tail(evs))

# Rejects an unvalidated argument for a slot that stores an invariant-carrying struct or ADT, unless the argument is
# a `match` binder of a validated scrutinee: the receiver would otherwise assume the invariant of a value nothing
# checked, laundering a forged payload into a trusted one.
def xan_t14_utd_inv_args(aks, aids, st, pkinds, smap, dmap, what):
    if (not al_truthy(xan_any_utd_p(aks))):
        return cons(True, None)
    else:
        return xan_t14_utd_inv_loop(aks, aids, xan_st_evs(st), pkinds, xan_t14_inv_types(smap, dmap), what)

# Walks argument kinds against slot kinds for `xan-t14-utd-inv-args`.
def xan_t14_utd_inv_loop(aks, aids, evs, pkinds, inv_set, what):
    if ((aks is None) or (pkinds is None) or (aids is None)):
        return cons(True, None)
    elif (al_truthy(xan_utd_p(head(aks))) and
        al_truthy(xan_t14_slot_inv_p(head(pkinds), inv_set)) and
        (not al_truthy(xan_t14_ev_inv_ok_p(head(aids), evs)))):
        return cons(
            None,
            ("Verification error: unvalidated argument passed to " + what + " where the slot type carries a field invariant nothing checked (fail closed)")
        )
    else:
        return xan_t14_utd_inv_loop(tail(aks), tail(aids), evs, tail(pkinds), inv_set, what)

