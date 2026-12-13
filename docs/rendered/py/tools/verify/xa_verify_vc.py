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
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Create the initial symbolic state with canonical boolean literal terms t (id 0), nil (id 1), and t != nil.
def xan_st_init():
    t0 = map_put(map_put({}, 0, [sym("app"), cons(sym("bool-lit"), True), None, sym("bool")]), 1, [sym("app"), cons(sym("bool-lit"), None), None, sym("bool")])
    c0 = map_put(map_put({}, "bool:t", 0), "bool:nil", 1)
    return [2, t0, c0, None, None, [cons(0, 1)], 0, 0, None, None]

# Return the reserved symbolic term ID (0) representing boolean true.
def xan_st_true_id():
    return 0

# Return the reserved symbolic term ID (1) representing boolean false/nil.
def xan_st_false_id():
    return 1

# Return the path's trap-event log: (vec kind term-ids) entries for runtime checks that definitely executed.
def xan_st_evs(st):
    return al_vec_get_or(st, 8, None)

# Return the equivalence check-mode flag (non-nil: event sites must be justified by the log, never extend it).
def xan_st_mode(st):
    return al_vec_get_or(st, 9, None)

# Allocate a new uncached symbolic term ID with the given descriptor in the state.
def xan_st_alloc_fresh(st, desc):
    id = al_at(st, 0)
    return cons(
        id,
        [
            al_wrap((id + 1)),
            map_put(al_at(st, 1), id, desc),
            al_at(st, 2),
            al_at(st, 3),
            al_at(st, 4),
            al_at(st, 5),
            al_at(st, 6),
            al_at(st, 7),
            xan_st_evs(st),
            xan_st_mode(st)
        ]
    )

# Hash-cons a deterministic symbolic term by string key so identical expressions share one term ID.
def xan_st_alloc_cached(st, key, desc):
    tc = al_at(st, 2)
    if (key in tc):
        return cons(tc.get(key), st)
    else:
        id = al_at(st, 0)
        return cons(
            id,
            [
                al_wrap((id + 1)),
                map_put(al_at(st, 1), id, desc),
                map_put(tc, key, id),
                al_at(st, 3),
                al_at(st, 4),
                al_at(st, 5),
                al_at(st, 6),
                al_at(st, 7),
                xan_st_evs(st),
                xan_st_mode(st)
            ]
        )

# Conjoin a canonical linear inequality hypothesis (lin <= 0) onto a symbolic path state.
def xan_st_add_le(st, lin):
    return [
        al_at(st, 0),
        al_at(st, 1),
        al_at(st, 2),
        cons(lin, al_at(st, 3)),
        al_at(st, 4),
        al_at(st, 5),
        al_at(st, 6),
        al_at(st, 7),
        xan_st_evs(st),
        xan_st_mode(st)
    ]

# Conjoin an exact integer equality (lin = 0) as both lin <= 0 and -lin <= 0.
def xan_st_add_eq_int(st, lin):
    return xan_st_add_le(xan_st_add_le(st, lin), xan_lin_neg(lin))

# Record a term equality hypothesis (t1 = t2), also adding linear equalities when both terms are integers.
def xan_st_add_teq(st, t1, t2):
    if al_num_eq(t1, t2):
        return st
    else:
        s1 = [
            al_at(st, 0),
            al_at(st, 1),
            al_at(st, 2),
            al_at(st, 3),
            cons(cons(t1, t2), al_at(st, 4)),
            al_at(st, 5),
            al_at(st, 6),
            al_at(st, 7),
            xan_st_evs(st),
            xan_st_mode(st)
        ]
        terms = al_at(s1, 1)
        if (al_truthy(xan_term_is_int_p(t1, terms)) and al_truthy(xan_term_is_int_p(t2, terms))):
            return xan_st_add_eq_int(s1, xan_lin_diff(t1, t2))
        else:
            return s1

# Record a term disequality hypothesis (t1 != t2) onto a symbolic path state.
def xan_st_add_tne(st, t1, t2):
    return [
        al_at(st, 0),
        al_at(st, 1),
        al_at(st, 2),
        al_at(st, 3),
        al_at(st, 4),
        cons(cons(t1, t2), al_at(st, 5)),
        al_at(st, 6),
        al_at(st, 7),
        xan_st_evs(st),
        xan_st_mode(st)
    ]

# Increment the state's verified VC and kernel-checked certificate counters.
def xan_st_bump_vc(st, n_vc, n_cert):
    return [
        al_at(st, 0),
        al_at(st, 1),
        al_at(st, 2),
        al_at(st, 3),
        al_at(st, 4),
        al_at(st, 5),
        al_wrap((al_at(st, 6) + n_vc)),
        al_wrap((al_at(st, 7) + n_cert)),
        xan_st_evs(st),
        xan_st_mode(st)
    ]

# Return the state with a replaced trap-event log and check-mode flag (all path facts and counters kept).
def xan_st_with_evs(st, evs, mode):
    return [
        al_at(st, 0),
        al_at(st, 1),
        al_at(st, 2),
        al_at(st, 3),
        al_at(st, 4),
        al_at(st, 5),
        al_at(st, 6),
        al_at(st, 7),
        evs,
        mode
    ]

# Intern a cached symbolic term constrained to equal a specific exact BigInt constant.
def xan_st_int_const(st, n):
    key = ("int:" + str(n))
    tc = al_at(st, 2)
    if (key in tc):
        return cons(tc.get(key), st)
    else:
        ar = xan_st_alloc_cached(st, key, [sym("var"), ("__c_" + str(n)), sym("int")])
        id = head(ar)
        s1 = tail(ar)
        s2 = xan_st_add_eq_int(s1, xan_lin_add(xan_lin_var(id), xan_lin_const((0 - n))))
        return cons(id, s2)

# Intern a cached symbolic literal term (string, symbol, or empty list) with its semantic kind.
def xan_st_lit(st, val, kind):
    key = ("lit:" + str(kind) + ":" + str(val))
    return xan_st_alloc_cached(st, key, [sym("app"), cons(sym("lit"), val), None, kind])

# Conjoin lower and upper integer range hypotheses (lo <= vid <= hi) onto a symbolic state.
def xan_st_assume_range(st, vid, lo, hi):
    s1 = xan_st_add_le(st, xan_lin_add(xan_lin_var_c(vid, -1), xan_lin_const(lo)))
    s2 = xan_st_add_le(s1, xan_lin_add(xan_lin_var(vid), xan_lin_const((0 - hi))))
    return s2

# Intern the cached non-negative container length term vlen(vid) bounded by [0, xan-vlen-max].
def xan_st_vlen(st, vid):
    key = ("vlen:" + str(vid))
    tc = al_at(st, 2)
    if (key in tc):
        return cons(tc.get(key), st)
    else:
        ar = xan_st_alloc_cached(st, key, [sym("app"), sym("vlen"), [vid], sym("int")])
        lid = head(ar)
        s1 = xan_st_assume_range(tail(ar), lid, 0, xan_vlen_max())
        return cons(lid, s1)

# Intern the cached positive ADT structural size term sizeof(tid) >= 1 for termination proofs.
def xan_st_sizeof(st, tid):
    key = ("sizeof:" + str(tid))
    tc = al_at(st, 2)
    if (key in tc):
        return cons(tc.get(key), st)
    else:
        ar = xan_st_alloc_cached(st, key, [sym("app"), sym("sizeof"), [tid], sym("int")])
        sid = head(ar)
        s1 = xan_st_add_le(tail(ar), xan_lin_add(xan_lin_var_c(sid, -1), xan_lin_const(1)))
        return cons(sid, s1)

# Format a list of argument term IDs into a comma-separated hash-cons key fragment.
def xan_ids_key(ids, acc):
    if (ids is None):
        return bytes_concat(reverse(acc))
    else:
        return xan_ids_key(tail(ids), cons(("," + str(head(ids))), acc))

# Intern a cached uninterpreted/interpreted application term (app op arg-ids kind) in the state, keyed by kind.
def xan_st_app(st, op_key, op, arg_ids, kind0):
    kind = xan_t12_term_kind_view(kind0)
    key = (op_key + ":" + format_sexp(kind) + "(" + xan_ids_key(arg_ids, None) + ")")
    return xan_st_alloc_cached(st, key, [sym("app"), op, arg_ids, kind])

# Check if a state is dead (contradictory under current path hypotheses)
# Returns (cons 'dead st-bumped) | (cons 'alive st) | (cons 'kernel-err msg)
def xan_st_check_dead(st):
    r = xan_prove_refutation(al_at(st, 3), al_at(st, 4), al_at(st, 5), al_at(st, 0), al_at(st, 1))
    if al_eq(head(r), sym("ok")):
        return cons(sym("dead"), xan_st_bump_vc(st, 0, 1))
    elif al_eq(head(r), sym("kernel-err")):
        return r
    else:
        return cons(sym("alive"), st)

# Discharge one VC by refuting the state's facts plus the negated-goal hypotheses `hyps`, counting one certified VC.
# local
def xan_vc_prove_by_refuting(st, hyps, desc):
    r = xan_prove_refutation(hyps, al_at(st, 4), al_at(st, 5), al_at(st, 0), al_at(st, 1))
    if al_eq(head(r), sym("ok")):
        return cons(True, xan_st_bump_vc(st, 1, 1))
    elif al_eq(head(r), sym("kernel-err")):
        return cons(None, tail(r))
    else:
        return xan_err_cat("Verification failed: could not prove ", desc)

# Prove a single linear inequality lin <= 0 on state st (by refuting -lin + 1 <= 0, i.e., lin >= 1)
def xan_vc_prove_le(st, lin, desc):
    return xan_vc_prove_by_refuting(st, cons(xan_lin_add(xan_lin_neg(lin), xan_lin_const(1)), al_at(st, 3)), desc)

# Prove integer non-zero (v != 0) by refuting v = 0
def xan_vc_prove_nz(st, vid, desc):
    return xan_vc_prove_by_refuting(st, cons(xan_lin_var(vid), cons(xan_lin_var_c(vid, -1), al_at(st, 3))), desc)

# Prove 0 <= idx < len for a vector/tuple access, labelling both VCs with the access description prefix.
# local
def xan_vc_prove_index(st, idx, len_id, what):
    return xan_let_ok(
        (r1(xan_vc_prove_le(st, xan_lin_var_c(idx, -1), (what + " index >= 0"))))(),
        xan_vc_prove_le(r1, xan_lin_lt(idx, len_id), (what + " index < len"))
    )

# Prove integer equality v1 = v2
def xan_vc_prove_int_eq(st, v1, v2, desc):
    return xan_let_ok(
        (r1(xan_vc_prove_le(st, xan_lin_diff(v1, v2), desc)))(),
        xan_vc_prove_le(r1, xan_lin_diff(v2, v1), desc)
    )

# Prove range lo <= vid <= hi
def xan_vc_prove_range(st, vid, lo, hi, desc):
    return xan_let_ok(
        (r1(xan_vc_prove_le(st, xan_lin_add(xan_lin_var_c(vid, -1), xan_lin_const(lo)), (desc + " >= " + str(lo)))))(),
        xan_vc_prove_le(r1, xan_lin_add(xan_lin_var(vid), xan_lin_const((0 - hi))), (desc + " <= " + str(hi)))
    )

# Prove all states in a list are dead (used for proving any boolean condition!)
def xan_vc_refute_all_states(sts, desc, vc_acc, cert_acc):
    if (sts is None):
        return cons(True, cons(vc_acc, cert_acc))
    else:
        st = head(sts)
        r = xan_prove_refutation(al_at(st, 3), al_at(st, 4), al_at(st, 5), al_at(st, 0), al_at(st, 1))
        if al_eq(head(r), sym("ok")):
            return xan_vc_refute_all_states(tail(sts), desc, al_wrap((vc_acc + 1)), al_wrap((cert_acc + 1)))
        elif al_eq(head(r), sym("kernel-err")):
            return cons(None, tail(r))
        else:
            return xan_err_cat("Verification failed: could not prove ", desc)

# Filter out provably dead states from a list (with branch limit!)
def xan_vc_prune_states(sts, acc):
    if (sts is None):
        return cons(True, reverse(acc))
    else:
        dr = xan_st_check_dead(head(sts))
        if al_eq(head(dr), sym("kernel-err")):
            return cons(None, tail(dr))
        elif al_eq(head(dr), sym("dead")):
            return xan_vc_prune_states(tail(sts), acc)
        else:
            return xan_vc_prune_states(tail(sts), cons(tail(dr), acc))

# Filter out provably dead (value, kind, state) evaluation branches using the kernel-gated refuter.
def xan_vc_prune_branches(brs, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        br = head(brs)
        dr = xan_st_check_dead(al_at(br, 2))
        if al_eq(head(dr), sym("kernel-err")):
            return cons(None, tail(dr))
        elif al_eq(head(dr), sym("dead")):
            return xan_vc_prune_branches(tail(brs), acc)
        else:
            return xan_vc_prune_branches(tail(brs), cons([al_at(br, 0), al_at(br, 1), tail(dr)], acc))

# Does kind k occur in the kind list ks (exact `equal`, kinds may carry pattern or type text)?
def xan_ev_kind_in_p(k, ks):
    if (ks is None):
        return None
    elif al_equal(k, head(ks)):
        return True
    else:
        return xan_ev_kind_in_p(k, tail(ks))

# Are terms a and b provably equal on this path (identical ids, or a kernel-certified refutation of a != b)?
def xan_ev_term_eq_p(st, a, b):
    if al_num_eq(a, b):
        return True
    elif (not al_equal(xan_term_kind(a, al_at(st, 1)), xan_term_kind(b, al_at(st, 1)))):
        return None
    else:
        return al_eq(head(xan_st_check_dead(xan_st_add_tne(st, a, b))), sym("dead"))

# Are two term-id lists of equal length pairwise provably equal on this path?
def xan_ev_terms_eq_p(st, as_, bs):
    if ((as_ is None) and (bs is None)):
        return True
    elif ((as_ is None) or (bs is None)):
        return None
    elif al_truthy(xan_ev_term_eq_p(st, head(as_), head(bs))):
        return xan_ev_terms_eq_p(st, tail(as_), tail(bs))
    else:
        return None

# Does the event log hold an event whose kind is in ks and whose terms are provably equal to tids?
def xan_ev_logged_p(st, ks, tids, evs):
    if (evs is None):
        return None
    elif (al_truthy(xan_ev_kind_in_p(al_at(head(evs), 0), ks)) and
        al_truthy(xan_ev_terms_eq_p(st, al_at(head(evs), 1), tids))):
        return True
    else:
        return xan_ev_logged_p(st, ks, tids, tail(evs))

# Append a path fact (never a runtime check) to the trap-event log in every mode, e.g. a `deriv` (r a b) entry.
def xan_st_add_ev_fact(st, kind, tids):
    return xan_st_with_evs(st, cons([kind, tids], xan_st_evs(st)), xan_st_mode(st))

# Record an `int-ok` fact for every validated i64 constructor argument: a payload or generic field read back from the
# freshly built value is bound unvalidated, yet is that same integer term. The fact only ever justifies such an exact
# read-back (xan-ev-int-ok-rb-p), never a term that is merely provably equal to the argument.
def xan_st_add_int_facts(st, aids, aks):
    if ((aids is None) or (aks is None)):
        return st
    elif al_truthy(xan_int_k_p(head(aks))):
        return xan_st_add_int_facts(xan_st_add_ev_fact(st, sym("int-ok"), [head(aids)]), tail(aids), tail(aks))
    else:
        return xan_st_add_int_facts(st, tail(aids), tail(aks))

# Is term id x in the id list xs?
def xan_ev_id_in_p(x, xs):
    if (xs is None):
        return None
    elif al_num_eq(x, head(xs)):
        return True
    else:
        return xan_ev_id_in_p(x, tail(xs))

# Seed the integer-known id set with the terms of logged int/fix61/raw64 checks (runtime checks that executed).
def xan_ev_int_seed(evs, acc):
    if (evs is None):
        return acc
    elif al_truthy(xan_ev_kind_in_p(al_at(head(evs), 0), [sym("int"), sym("fix"), sym("raw")])):
        return xan_ev_int_seed(tail(evs), cons(head(al_at(head(evs), 1)), acc))
    else:
        return xan_ev_int_seed(tail(evs), acc)

# Collect the argument term ids of the `int-ok` facts on this path (validated i64 constructor arguments).
def xan_ev_int_ok_ids(evs, acc):
    if (evs is None):
        return acc
    elif al_eq(al_at(head(evs), 0), sym("int-ok")):
        return xan_ev_int_ok_ids(tail(evs), cons(head(al_at(head(evs), 1)), acc))
    else:
        return xan_ev_int_ok_ids(tail(evs), acc)

# Is term tid an exact read-back of a validated i64 constructor argument (an `int-ok` id in oks)? Either that argument's
# own term (a match binder on a constructor term binds the payload term itself) or a struct accessor applied directly to
# an `smake` term whose accessed argument is one. Structural only: a term that is merely provably equal to such an
# argument (through a requires equality that never ran, say) is not a read-back, so an unrelated constructor call on a
# validated x can never stand in for an integer check on an unvalidated element (rev-1 R34 HIGH-2).
def xan_ev_int_ok_rb_p(st, tid, oks):
    return al_or(
        xan_ev_id_in_p(tid, oks),
        lambda: (
            lambda d:
                (
                    (
                        (
                            (
                                (
                                    (
                                        lambda sd:
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    lambda aid:
                                                                        (xan_ev_id_in_p(aid, oks) if (not (aid is None)) else None)
                                                                )(nth(tail(tail(al_at(d, 1))), al_at(sd, 2)))
                                                                if al_eq(tail(al_at(sd, 1)), head(tail(al_at(d, 1))))
                                                                else None
                                                            )
                                                            if al_eq(head(al_at(sd, 1)), sym("smake"))
                                                            else None
                                                        )
                                                        if pairp(al_at(sd, 1))
                                                        else None
                                                    )
                                                    if al_eq(al_at(sd, 0), sym("app"))
                                                    else None
                                                )
                                                if (not (sd is None))
                                                else None
                                            )
                                    )((al_at(st, 1)).get(head(al_at(d, 2))))
                                    if pairp(al_at(d, 2))
                                    else None
                                )
                                if al_eq(head(al_at(d, 1)), sym("sget"))
                                else None
                            )
                            if pairp(al_at(d, 1))
                            else None
                        )
                        if al_eq(al_at(d, 0), sym("app"))
                        else None
                    )
                    if (not (d is None))
                    else None
                )
        )((al_at(st, 1)).get(tid))
    )

# Add every derivation operand that is an exact int-ok read-back to an integer-known id set.
def xan_ev_int_rb_seed(st, evs, oks, acc):
    if (evs is None):
        return acc
    elif al_eq(al_at(head(evs), 0), sym("deriv")):
        ids = al_at(head(evs), 1)
        a1 = (
            cons(nth(1, ids), acc)
            if ((not al_truthy(xan_ev_id_in_p(nth(1, ids), acc))) and
                al_truthy(xan_ev_int_ok_rb_p(st, nth(1, ids), oks)))
            else acc
        )
        a2 = (
            cons(nth(2, ids), a1)
            if ((not al_truthy(xan_ev_id_in_p(nth(2, ids), a1))) and
                al_truthy(xan_ev_int_ok_rb_p(st, nth(2, ids), oks)))
            else a1
        )
        return xan_ev_int_rb_seed(st, tail(evs), oks, a2)
    else:
        return xan_ev_int_rb_seed(st, tail(evs), oks, acc)

# One closure step over `deriv` (r a b) facts: r known gives a and b; a and b known give r.
def xan_ev_int_step(k, evs):
    if (evs is None):
        return k
    else:
        e = head(evs)
        if (not al_eq(al_at(e, 0), sym("deriv"))):
            return xan_ev_int_step(k, tail(evs))
        else:
            ids = al_at(e, 1)
            r = nth(0, ids)
            a = nth(1, ids)
            b = nth(2, ids)
            k1 = ((
                lambda ka:
                    (ka if al_truthy(xan_ev_id_in_p(b, ka)) else cons(b, ka))
            )((k if al_truthy(xan_ev_id_in_p(a, k)) else cons(a, k))) if al_truthy(xan_ev_id_in_p(r, k)) else (cons(r, k) if (al_truthy(xan_ev_id_in_p(a, k)) and al_truthy(xan_ev_id_in_p(b, k))) else k))
            return xan_ev_int_step(k1, tail(evs))

# Saturate the integer-known id set (each step only grows it; the ids are finite).
def xan_ev_int_close(k, evs):
    k2 = xan_ev_int_step(k, evs)
    if al_num_eq(xan_proper_list_len(k2), xan_proper_list_len(k)):
        return k
    else:
        return xan_ev_int_close(k2, evs)

# Does some id of k provably equal term tid on this path?
def xan_ev_any_eq_p(st, tid, k):
    if (k is None):
        return None
    elif al_truthy(xan_ev_term_eq_p(st, tid, head(k))):
        return True
    else:
        return xan_ev_any_eq_p(st, tid, tail(k))

# Is "term tid is an exact integer" established on this path? Either by a logged int, fix61 or raw64 check (on tid or a
# provably equal term), closed under derivations, or by an exact read-back of a validated constructor argument (the
# read-back term itself, or a derivation closed over such read-backs and checks). int-ok facts never close through
# provable equality: an argument x that some constructor received is not an integer check on any term equal to x.
def xan_ev_int_known_p(st, tid):
    evs = xan_st_evs(st)
    kc = xan_ev_int_close(xan_ev_int_seed(evs, None), evs)
    if al_truthy(xan_ev_id_in_p(tid, kc)):
        return True
    else:
        oks = xan_ev_int_ok_ids(evs, None)
        if ((not (oks is None)) and al_truthy(xan_ev_int_ok_rb_p(st, tid, oks))):
            return True
        elif ((not (oks is None)) and
            al_truthy(xan_ev_id_in_p(tid, xan_ev_int_close(xan_ev_int_rb_seed(st, evs, oks, kc), evs)))):
            return True
        else:
            return xan_ev_any_eq_p(st, tid, kc)

# Is term tid integer-known from exact read-backs alone (an int-ok read-back, or a derivation closed over such
# read-backs only), with no logged check and no provable equality involved?
def xan_ev_int_rb_known_p(st, tid, oks):
    return al_or(
        xan_ev_int_ok_rb_p(st, tid, oks),
        lambda: xan_ev_id_in_p(tid, xan_ev_int_close(xan_ev_int_rb_seed(st, xan_st_evs(st), oks, None), xan_st_evs(st)))
    )

# Can this runtime check never trap? An integer check on an exact read-back of a validated constructor argument (or on a
# derivation over such read-backs), a two-operand numeric check on two of them, or a fix61/raw64 check on one whose range
# is provable. Such a vacuous check is no trap event, so normal mode never logs it: re-reading x out of a constructor of x
# tests nothing, and must never stand in for a real check on another term that a requires equality equates with x
# (rev-1 R34 HIGH-2). In check mode the same check is still justified through xan-ev-int-known-p.
def xan_ev_vacuous_p(st, kind, tids):
    oks = xan_ev_int_ok_ids(xan_st_evs(st), None)
    if (oks is None):
        return None
    elif al_eq(kind, sym("int")):
        return xan_ev_int_rb_known_p(st, head(tids), oks)
    elif (al_eq(kind, sym("num2")) or al_eq(kind, sym("num2d")) or al_eq(kind, sym("num2i"))):
        return (
            xan_ev_int_rb_known_p(st, head(tail(tids)), oks)
            if al_truthy(xan_ev_int_rb_known_p(st, head(tids), oks))
            else None
        )
    elif (al_eq(kind, sym("fix")) or al_eq(kind, sym("raw"))):
        return (
            head((
                xan_vc_prove_range(st, head(tids), xan_fx_min(), xan_fx_max(), "vacuous fix61 check")
                if al_eq(kind, sym("fix"))
                else xan_vc_prove_range(st, head(tids), xan_i64_raw_min(), xan_i64_raw_max(), "vacuous raw64 check")
            ))
            if al_truthy(xan_ev_int_rb_known_p(st, head(tids), oks))
            else None
        )
    else:
        return None

# Error for a runtime check that the other body never performed (so one body may trap where the other returns); the
# equivalence driver prefixes the function name.
def xan_ev_fail(kind):
    return cons(
        None,
        ("runtime check (" + format_sexp(kind) + ") performed by one body is missing from the other, so one may trap where the other returns")
    )

# Justify one check-mode event: an identical-kind logged event on provably equal terms, an integer check implied
# by a logged integer/range check (two known-integer operands never trap: a divisor was proved nonzero on this path),
# or a fix61/raw64 range provable from the path once integrality is known.
def xan_ev_justify(st, kind, tids):
    if al_truthy(xan_ev_logged_p(st, ([sym("raw"), sym("fix")] if al_eq(kind, sym("raw")) else [kind]), tids, xan_st_evs(st))):
        return cons(True, st)
    elif (al_eq(kind, sym("int")) and al_truthy(xan_ev_int_known_p(st, head(tids)))):
        return cons(True, st)
    elif ((al_eq(kind, sym("num2")) or al_eq(kind, sym("num2d")) or al_eq(kind, sym("num2i"))) and
        al_truthy(xan_ev_int_known_p(st, head(tids))) and
        al_truthy(xan_ev_int_known_p(st, head(tail(tids))))):
        return cons(True, st)
    elif ((al_eq(kind, sym("fix")) or al_eq(kind, sym("raw"))) and
        al_truthy(xan_ev_int_known_p(st, head(tids)))):
        r = (
            xan_vc_prove_range(st, head(tids), xan_fx_min(), xan_fx_max(), "equivalence fix61 check")
            if al_eq(kind, sym("fix"))
            else xan_vc_prove_range(st, head(tids), xan_i64_raw_min(), xan_i64_raw_max(), "equivalence raw64 check")
        )
        if al_truthy(head(r)):
            return r
        else:
            return xan_ev_fail(kind)
    else:
        return xan_ev_fail(kind)

# Record (normal mode), justify (check mode) or ignore (mode 'off) one runtime-check event on a path state; a check that
# can never trap (xan-ev-vacuous-p) is not recorded.
def xan_st_event(st, kind, tids):
    m = xan_st_mode(st)
    if (m is None):
        if al_truthy(xan_ev_vacuous_p(st, kind, tids)):
            return cons(True, st)
        else:
            return cons(True, xan_st_with_evs(st, cons([kind, tids], xan_st_evs(st)), None))
    elif al_eq(m, sym("off")):
        return cons(True, st)
    else:
        return xan_ev_justify(st, kind, tids)

# Silence event logging/checking on a state (contract evaluation is never executed by compiled code).
def xan_st_ev_off(st):
    return xan_st_with_evs(st, xan_st_evs(st), sym("off"))

# Restore the trap-event log and mode of `from` onto `st` after a silenced contract evaluation.
def xan_st_ev_restore(st, from_):
    return xan_st_with_evs(st, xan_st_evs(from_), xan_st_mode(from_))

# Restore the trap-event log and mode of `from` onto every state in a list.
def xan_st_ev_restore_list(sts, from_, acc):
    if (sts is None):
        return reverse(acc)
    else:
        return xan_st_ev_restore_list(tail(sts), from_, cons(xan_st_ev_restore(head(sts), from_), acc))

# Reset each (env . state) pair to an empty trap-event log in normal mode (the entry state after a silenced requires).
def xan_st_ev_reset_ests(ests, acc):
    if (ests is None):
        return reverse(acc)
    else:
        return xan_st_ev_reset_ests(tail(ests), cons(cons(head(head(ests)), xan_st_with_evs(tail(head(ests)), None, None)), acc))

# Global VC Environment accessors
# genv = (vec smap dmap vmap fnmap tsigs cg cur-fn cur-p-ids cur-decs cur-adt-ps inline-depth sopmap tctx)
# Return the struct declarations map from the global VC environment.
def xan_ge_smap(g):
    return al_at(g, 0)

# Return the ADT data declarations map from the global VC environment.
def xan_ge_dmap(g):
    return al_at(g, 1)

# Return the ADT variant-to-declaration map from the global VC environment.
def xan_ge_vmap(g):
    return al_at(g, 2)

# Return the parsed defun declarations map from the global VC environment.
def xan_ge_fnmap(g):
    return al_at(g, 3)

# Return the verified typed function signatures map from the global VC environment.
def xan_ge_tsigs(g):
    return al_at(g, 4)

# Return the pure function call graph from the global VC environment.
def xan_ge_cg(g):
    return al_at(g, 5)

# Return the currently verified function name (or nil in contract/equiv contexts to disable self-IH).
def xan_ge_cur_fn(g):
    return al_at(g, 6)

# Return the symbolic parameter term IDs of the currently verified function.
def xan_ge_cur_pids(g):
    return al_at(g, 7)

# Return the evaluated entry decreases-measure term IDs for the currently verified recursive function.
def xan_ge_cur_decs(g):
    return al_at(g, 8)

# Return the (param-index . term-id) list of ADT parameters used for structural termination.
def xan_ge_cur_adts(g):
    return al_at(g, 9)

# Return the current non-recursive callee inlining depth (capped at 4).
def xan_ge_idepth(g):
    return al_at(g, 10)

# Return the struct operator lookup table (make-S, S-f, S-with-f) from the global VC environment.
def xan_ge_sopmap(g):
    return al_at(g, 11)

# Return the type resolution context (vec tmap norm-amap tp-bind tp-set ep-set) from the global VC environment.
def xan_ge_tctx(g):
    return al_at(g, 12)

# Return type parameter kinds for annotations in the current function's expressions.
def xan_ge_tparams(g):
    tc = al_vec_get_or(g, 12, None)
    if (tc is None):
        return None
    else:
        return al_at(tc, 2)

# Change lexical type scope when entering a callee while preserving the verification context.
def xan_ge_with_scope(g, depth, tp_bind):
    otctx = al_vec_get_or(g, 12, None)
    ntctx = (
        None
        if (otctx is None)
        else [al_at(otctx, 0), al_at(otctx, 1), tp_bind, al_at(otctx, 3), al_at(otctx, 4)]
    )
    return [
        al_at(g, 0),
        al_at(g, 1),
        al_at(g, 2),
        al_at(g, 3),
        al_at(g, 4),
        al_at(g, 5),
        al_at(g, 6),
        al_at(g, 7),
        al_at(g, 8),
        al_at(g, 9),
        depth,
        al_at(g, 11),
        ntctx
    ]

# Clone the global VC environment for inlining a callee with updated depth and callee type context.
def xan_ge_with_inline(g, d, new_tctx):
    return [
        al_at(g, 0),
        al_at(g, 1),
        al_at(g, 2),
        al_at(g, 3),
        al_at(g, 4),
        al_at(g, 5),
        al_at(g, 6),
        al_at(g, 7),
        al_at(g, 8),
        al_at(g, 9),
        d,
        al_at(g, 11),
        new_tctx
    ]

# Clone the global VC environment for verifying a lambda body with self-recursion IH disabled.
def xan_ge_for_lambda(g):
    return [
        al_at(g, 0),
        al_at(g, 1),
        al_at(g, 2),
        al_at(g, 3),
        al_at(g, 4),
        al_at(g, 5),
        None,
        al_at(g, 7),
        None,
        al_at(g, 9),
        al_at(g, 10),
        al_at(g, 11),
        al_at(g, 12)
    ]

# Constrain vlen(vid) = n exactly (a literal or fixed-arity vector/tuple term).
def xan_st_assume_vlen(st, vid, n):
    lr = xan_st_vlen(st, vid)
    return xan_st_add_eq_int(tail(lr), xan_lin_add(xan_lin_var(head(lr)), xan_lin_const((0 - n))))

# Constrain vlen(vid) = N for a fixed-arity (tuple T1 ... TN) symbolic term.
def xan_st_assume_tuple_len(st, vid, tk):
    return xan_st_assume_vlen(st, vid, xan_proper_list_len(tail(tk)))

# Resolve a raw type expression inside a function body (bind/mv-let/lambda) into (expanded-type . kind).
def xan_vc_resolve_local_kind(raw_ty, genv, allow_val, ctx):
    tctx = xan_ge_tctx(genv)
    tmap = al_at(tctx, 0)
    norm_amap = al_at(tctx, 1)
    tp_bind = al_at(tctx, 2)
    tp_set = al_at(tctx, 3)
    ep_set = al_at(tctx, 4)
    return xan_let_ok(
        (exp(
            (
                xan_resolve_ret_type_expr(raw_ty, tmap, norm_amap, tp_set, ep_set, ctx)
                if al_truthy(allow_val)
                else xan_resolve_type_expr(raw_ty, tmap, norm_amap, tp_set, ep_set, ctx)
            )
        ))(),
        (cons(
            None,
            ("Verification error in " + ctx + ": future / (future T) is impure concurrency and fails closed")
        ) if al_truthy(xan_type_mentions_future_p(exp, xan_ge_smap(genv), xan_ge_dmap(genv), {})) else (
            lambda k:
                (
                    cons(None, ("Unmodeled type in " + ctx + ": " + str(exp)))
                    if (k is None)
                    else cons(True, cons(exp, k))
                )
        )(xan_type_kind(exp, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind)))
    )

# Build type-param binding map from formal tparams and actual type-arg kinds
def xan_bind_tparams(tps, ks, m):
    if ((tps is None) or (ks is None)):
        return m
    else:
        return xan_bind_tparams(tail(tps), tail(ks), map_put(m, head(tps), head(ks)))

# Unify formal type expression against actual kind to infer polymorphic type parameters (an unvalidated actual
# binds through its validated shape; trust is tracked on values, never inside type arguments).
def xan_unify_one(fty0, ak0, tp_set, bind):
    ak = xan_strip_utd(ak0)
    fty = xan_t12_fty_base(fty0)
    if (symbolp(fty) and (fty in tp_set)):
        if (fty in bind):
            prev = bind.get(fty)
            if al_truthy(xan_kind_compat_p(ak, prev)):
                return cons(True, bind)
            elif (al_truthy(xan_t12_ref_k_p(prev)) and
                al_truthy(xan_kind_compat_p(ak, xan_t12_ref_k_base(prev)))):
                return cons(True, bind)
            elif (al_eq(prev, sym("empty-list")) and al_truthy(xan_list_kind_p(ak))):
                return cons(True, map_put(bind, fty, ak))
            elif (al_eq(prev, sym("null")) and
                (al_truthy(xan_list_kind_p(ak)) or al_truthy(xan_opt_kind_p(ak)) or al_eq(ak, sym("bool")))):
                return cons(True, map_put(bind, fty, ak))
            else:
                return cons(None, None)
        else:
            return cons(True, map_put(bind, fty, ak))
    elif (pairp(fty) and al_truthy(xan_proper_list_p(fty)) and symbolp(head(fty))):
        hs = string_downcase(str(head(fty)))
        n = xan_proper_list_len(fty)
        if (al_equal(hs, "?") and al_num_eq(n, 2)):
            if al_truthy(xan_opt_kind_p(ak)):
                return xan_unify_one(head(tail(fty)), tail(ak), tp_set, bind)
            elif al_eq(ak, sym("null")):
                return cons(True, bind)
            else:
                return xan_unify_one(head(tail(fty)), ak, tp_set, bind)
        elif (al_equal(hs, "tuple") and (n >= 2) and al_truthy(xan_tuple_kind_p(ak))):
            return xan_unify_list(tail(fty), tail(ak), tp_set, bind)
        elif (al_equal(hs, "values") and (n >= 2) and al_truthy(xan_values_kind_p(ak))):
            return xan_unify_list(tail(fty), tail(ak), tp_set, bind)
        elif (al_equal(hs, "list") and al_num_eq(n, 2) and pairp(ak) and al_eq(head(ak), sym("list"))):
            return xan_unify_one(head(tail(fty)), tail(ak), tp_set, bind)
        elif (al_equal(hs, "pid") and al_num_eq(n, 2) and pairp(ak) and al_eq(head(ak), sym("pid"))):
            return xan_unify_one(head(tail(fty)), tail(ak), tp_set, bind)
        elif (al_equal(hs, "or") and
            (n >= 3) and
            al_truthy(xan_union_kind_p(ak)) and
            al_num_eq(xan_proper_list_len(tail(fty)), xan_proper_list_len(tail(ak)))):
            return xan_unify_list(tail(fty), tail(ak), tp_set, bind)
        elif ((al_equal(hs, "vec") or al_equal(hs, "!vec")) and
            al_num_eq(n, 2) and
            pairp(ak) and
            al_eq(head(ak), sym("vec"))):
            return xan_unify_one(head(tail(fty)), tail(ak), tp_set, bind)
        elif (al_equal(hs, "pvec") and al_num_eq(n, 2) and pairp(ak) and al_eq(head(ak), sym("pvec"))):
            return xan_unify_one(head(tail(fty)), tail(ak), tp_set, bind)
        elif ((al_equal(hs, "map") or al_equal(hs, "!map")) and
            al_num_eq(n, 3) and
            pairp(ak) and
            al_eq(head(ak), sym("map")) and
            pairp(tail(ak))):
            return xan_let_ok(
                (b1(xan_unify_one(nth(1, fty), head(tail(ak)), tp_set, bind)))(),
                xan_unify_one(nth(2, fty), tail(tail(ak)), tp_set, b1)
            )
        elif (al_equal(hs, "pair") and
            al_num_eq(n, 3) and
            pairp(ak) and
            al_eq(head(ak), sym("pair")) and
            pairp(tail(ak))):
            return xan_let_ok(
                (b1(xan_unify_one(nth(1, fty), head(tail(ak)), tp_set, bind)))(),
                xan_unify_one(nth(2, fty), tail(tail(ak)), tp_set, b1)
            )
        elif (al_equal(hs, "fn") and
            (al_num_eq(n, 3) or al_num_eq(n, 4)) and
            al_truthy(xan_proper_list_p(nth(1, fty))) and
            pairp(ak) and
            (al_eq(head(ak), sym("fn")) or al_eq(head(ak), sym("fn-eff")))):
            ak_body = (tail(tail(ak)) if al_eq(head(ak), sym("fn-eff")) else tail(ak))
            if pairp(ak_body):
                return xan_let_ok(
                    (b1(xan_unify_list(nth(1, fty), head(ak_body), tp_set, bind)))(),
                    xan_unify_one(nth(2, fty), tail(ak_body), tp_set, b1)
                )
            else:
                return cons(True, bind)
        elif (pairp(ak) and
            (al_eq(head(ak), sym("struct")) or al_eq(head(ak), sym("data"))) and
            al_eq(head(fty), head(tail(ak)))):
            return xan_unify_list(tail(fty), tail(tail(ak)), tp_set, bind)
        else:
            return cons(True, bind)
    else:
        return cons(True, bind)

# Pointwise-unify formal field types against actual argument kinds to infer generic type parameters.
def xan_unify_list(ftys, aks, tp_set, bind):
    if ((ftys is None) and (aks is None)):
        return cons(True, bind)
    elif ((ftys is None) or (aks is None)):
        return cons(None, None)
    else:
        return xan_let_ok(
            (r(xan_unify_one(head(ftys), head(aks), tp_set, bind)))(),
            xan_unify_list(tail(ftys), tail(aks), tp_set, r)
        )

# Extract the list of raw field type expressions from (field-name . field-type) specs.
def xan_extract_field_types(fspecs, acc):
    if (fspecs is None):
        return reverse(acc)
    else:
        return xan_extract_field_types(tail(fspecs), cons(tail(head(fspecs)), acc))

# Resolve every formal type parameter against a unification map, failing if any remains unconstrained.
def xan_resolve_tp_args(tps, bind, acc):
    if (tps is None):
        return cons(True, reverse(acc))
    elif (head(tps) in bind):
        return xan_resolve_tp_args(tail(tps), bind, cons(bind.get(head(tps)), acc))
    else:
        return cons(None, None)

# Lookup struct op kind: returns nil or (vec 'make sname) | (vec 'get sname fidx fty) | (vec 'with sname fidx fty)
def xan_lookup_struct_op(sym_2, smap, snames):
    if (snames is None):
        return None
    else:
        sn = head(snames)
        sstr = string_downcase(str(sn))
        srec = smap.get(sn)
        fields = al_at(srec, 1)
        if al_eq(sym_2, sym_2(("make-" + sstr))):
            return [sym("make"), sn, srec]
        else:
            fr = xan_lookup_struct_field_op(sym_2, sstr, sn, srec, fields, 0)
            if (not (fr is None)):
                return fr
            else:
                return xan_lookup_struct_op(sym_2, smap, tail(snames))

# Match a symbol against a struct's generated field accessor (S-f) or updater (S-with-f) names.
def xan_lookup_struct_field_op(sym_2, sstr, sn, srec, fields, idx):
    if (fields is None):
        return None
    else:
        f = head(fields)
        fstr = string_downcase(str(head(f)))
        if al_eq(sym_2, sym_2((sstr + "-" + fstr))):
            return [sym("get"), sn, srec, idx, tail(f)]
        elif al_eq(sym_2, sym_2((sstr + "-with-" + fstr))):
            return [sym("with"), sn, srec, idx, tail(f)]
        else:
            return xan_lookup_struct_field_op(sym_2, sstr, sn, srec, tail(fields), al_wrap((idx + 1)))

# Evaluate a list of argument expressions sequentially across branches
# Returns (cons t (list (vec arg-ids arg-kinds st))) | (cons nil err)
# Evaluate argument expressions with optional per-argument expected kinds (bidirectional inference)
def xan_vc_eval_args_typed(args, exp_ks, env, st, genv):
    return xan_vc_eval_args_typed_loop(args, exp_ks, env, [[None, None, st]], genv)

# Sequentially symbolically evaluate argument expressions across live branches with a 128-branch explosion cap.
def xan_vc_eval_args_typed_loop(args: list[Any], exp_ks: list[Any], env, acc_brs, genv):
    if (args is None):
        return cons(True, xan_vc_rev_arg_brs(acc_brs, None))
    else:
        ek = al_list_head_or(exp_ks, None)
        next_eks = (tail(exp_ks) if pairp(exp_ks) else None)
        return xan_let_ok(
            (r(xan_vc_eval_args_step_k(head(args), ek, env, acc_brs, genv, None)))(),
            (
                cons(None, "Verification failed: branch explosion limit (128) exceeded")
                if (xan_proper_list_len(r) > 128)
                else xan_vc_eval_args_typed_loop(tail(args), next_eks, env, r, genv)
            )
        )

# Evaluate one argument expression with its expected kind across all currently accumulated branches.
def xan_vc_eval_args_step_k(arg, ek, env, brs, genv, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        return xan_let_ok(
            (er(xan_vc_eval(arg, env, al_at(b, 2), genv, ek)))(nacc(xan_vc_append_arg_results(er, al_at(b, 0), al_at(b, 1), acc))),
            xan_vc_eval_args_step_k(arg, ek, env, tail(brs), genv, nacc)
        )

# Derive bidirectional expected field kinds for an ADT constructor call from an outer expected data kind.
def xan_vc_expected_adt_arg_ks(cname, genv, exp_k):
    vrec = xan_ge_vmap(genv).get(cname)
    dname = al_at(vrec, 0)
    fspecs = al_at(vrec, 2)
    if (pairp(exp_k) and al_eq(head(exp_k), sym("data")) and al_eq(head(tail(exp_k)), dname)):
        drec = xan_ge_dmap(genv).get(dname)
        tp_bind = xan_bind_tparams(al_at(drec, 0), tail(tail(exp_k)), {})
        fkr = xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind, None)
        if al_truthy(head(fkr)):
            return tail(fkr)
        else:
            return None
    else:
        return None

# Derive bidirectional expected field kinds for a make-S call from an outer expected struct kind.
def xan_vc_expected_struct_arg_ks(sinfo, genv, exp_k):
    if al_eq(al_at(sinfo, 0), sym("make")):
        sn = al_at(sinfo, 1)
        srec = al_at(sinfo, 2)
        fspecs = al_at(srec, 1)
        if (pairp(exp_k) and al_eq(head(exp_k), sym("struct")) and al_eq(head(tail(exp_k)), sn)):
            tp_bind = xan_bind_tparams(al_at(srec, 0), tail(tail(exp_k)), {})
            fkr = xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind, None)
            if al_truthy(head(fkr)):
                return tail(fkr)
            else:
                return None
        else:
            return None
    else:
        return None

# Symbolically evaluate a call's argument list without bidirectional expected kinds.
def xan_vc_eval_args(args, env, st, genv):
    return xan_vc_eval_args_typed(args, None, env, st, genv)

# Untyped-expectation sequential argument evaluator enforcing the 128-branch cap.
def xan_vc_eval_args_loop(args, env, acc_brs, genv):
    if (args is None):
        return cons(True, xan_vc_rev_arg_brs(acc_brs, None))
    else:
        return xan_let_ok(
            (r(xan_vc_eval_args_step(head(args), env, acc_brs, genv, None)))(),
            (
                cons(None, "Verification failed: branch explosion limit (128) exceeded")
                if (xan_proper_list_len(r) > 128)
                else xan_vc_eval_args_loop(tail(args), env, r, genv)
            )
        )

# Reverse accumulated per-branch argument ID and kind lists back into left-to-right argument order.
def xan_vc_rev_arg_brs(brs, acc):
    if (brs is None):
        return reverse(acc)
    else:
        b = head(brs)
        return xan_vc_rev_arg_brs(tail(brs), cons([reverse(al_at(b, 0)), reverse(al_at(b, 1)), al_at(b, 2)], acc))

# Evaluate one argument expression without an expected kind across all current branches.
def xan_vc_eval_args_step(arg, env, brs, genv, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        return xan_let_ok(
            (er(xan_vc_eval(arg, env, al_at(b, 2), genv, None)))(nacc(xan_vc_append_arg_results(er, al_at(b, 0), al_at(b, 1), acc))),
            xan_vc_eval_args_step(arg, env, tail(brs), genv, nacc)
        )

# Extend accumulated argument ID/kind prefixes with each branch, rejecting multi-value (values ...) args.
def xan_vc_append_arg_results(res_brs, prev_ids, prev_ks, acc):
    if (res_brs is None):
        return cons(True, acc)
    else:
        rb = head(res_brs)
        if al_truthy(xan_values_kind_p(al_at(rb, 1))):
            return cons(None, "Multi-value (values ...) cannot be used in a single-value argument position")
        else:
            return xan_vc_append_arg_results(tail(res_brs), prev_ids, prev_ks, cons([cons(al_at(rb, 0), prev_ids), cons(al_at(rb, 1), prev_ks), al_at(rb, 2)], acc))

# Prove predicate pred holds on state st -> (cons t st-bumped) | (cons nil err)
def xan_vc_prove_pred(pred, env, st, genv, desc):
    return xan_let_ok(
        (cr(xan_vc_eval_cond(pred, env, st, genv)))(),
        (
            lambda fsts:
                xan_let_ok(
                    (counts(xan_vc_refute_all_states(fsts, desc, 0, 0)))(),
                    cons(True, xan_st_bump_vc(st, (1 if al_num_eq(head(counts), 0) else head(counts)), tail(counts)))
                )
        )(tail(cr))
    )

# Assume predicate pred holds on a list of states -> (cons t true-states) | (cons nil err)
def xan_vc_assume_pred_list(pred, env, sts, genv, acc):
    if (sts is None):
        return xan_vc_prune_states(reverse(acc), None)
    else:
        return xan_let_ok(
            (cr(xan_vc_eval_cond(pred, env, head(sts), genv)))(),
            xan_vc_assume_pred_list(pred, env, tail(sts), genv, xan_rev_append(head(cr), acc))
        )

# Progressively assume a sequence of contract precondition predicates, pruning dead states after each.
def xan_vc_assume_preds(preds, env, sts, genv):
    if (preds is None):
        return cons(True, sts)
    else:
        return xan_let_ok(
            (r(xan_vc_assume_pred_list(head(preds), env, sts, genv, None)))(),
            xan_vc_assume_preds(tail(preds), env, r, genv)
        )

# Prove every predicate in a contract clause list (requires or ensures) holds on a symbolic state.
def xan_vc_prove_preds_on_st(preds, env, st, genv, ctx):
    if (preds is None):
        return cons(True, st)
    else:
        return xan_let_ok(
            (r(xan_vc_prove_pred(head(preds), env, st, genv, ctx)))(),
            xan_vc_prove_preds_on_st(tail(preds), env, r, genv, ctx)
        )

# Evaluate a condition expression into (cons t (cons true-states false-states)) | (cons nil err)
def xan_vc_eval_cond(expr, env, st, genv):
    if al_eq(expr, True):
        return cons(True, cons([st], None))
    elif (expr is None):
        return cons(True, cons(None, [st]))
    elif symbolp(expr):
        if (not (expr in env)):
            return xan_err_cat("Unbound variable in condition: ", str(expr))
        else:
            bk = env.get(expr)
            vid = head(bk)
            k = tail(bk)
            if al_eq(k, sym("null")):
                return cons(True, cons(None, [st]))
            elif (not al_truthy(xan_boolish_kind_p(k))):
                return xan_err_cat("Non-bool variable used as condition: ", str(expr))
            else:
                return xan_let_ok(
                    (t_pr(xan_vc_prune_states([xan_st_add_tne(st, vid, xan_st_false_id())], None)))(f_pr(xan_vc_prune_states([xan_st_add_teq(st, vid, xan_st_false_id())], None))),
                    cons(True, cons(t_pr, f_pr))
                )
    elif (pairp(expr) and al_truthy(xan_proper_list_p(expr)) and symbolp(head(expr))):
        hd = head(expr)
        args = tail(expr)
        alen = xan_proper_list_len(args)
        if (hd in env):
            return cons(None, ("Hygiene violation: cannot call local variable '" + str(hd) + "' in condition"))
        elif al_eq(hd, sym("not")):
            if (not al_num_eq(alen, 1)):
                return xan_err_cat("Arity error: 'not' expects 1 argument, got ", str(alen))
            else:
                return xan_let_ok((r(xan_vc_eval_cond(head(args), env, st, genv)))(), cons(True, cons(tail(r), head(r))))
        elif al_eq(hd, sym("and")):
            return xan_vc_cond_and(args, env, [st], None, genv)
        elif al_eq(hd, sym("or")):
            return xan_vc_cond_or(args, env, None, [st], genv)
        elif (al_eq(hd, sym("<")) or
            al_eq(hd, sym("<=")) or
            al_eq(hd, sym(">")) or
            al_eq(hd, sym(">=")) or
            al_eq(hd, sym("=")) or
            al_eq(hd, sym("fx<")) or
            al_eq(hd, sym("fx<=")) or
            al_eq(hd, sym("fx>")) or
            al_eq(hd, sym("fx>=")) or
            al_eq(hd, sym("fx="))):
            if (not al_num_eq(alen, 2)):
                return cons(None, ("Arity error: '" + str(hd) + "' expects 2 arguments, got " + str(alen)))
            else:
                is_fx = (
                    al_eq(hd, sym("fx<")) or
                    (
                        al_eq(hd, sym("fx<=")) or
                        (al_eq(hd, sym("fx>")) or (al_eq(hd, sym("fx>=")) or al_eq(hd, sym("fx="))))
                    )
                )
                return xan_let_ok(
                    (ar(xan_vc_eval_args(args, env, st, genv)))(),
                    xan_vc_cond_cmp_brs(hd, is_fx, ar, None, None)
                )
        elif al_eq(hd, sym("equal")):
            if (not al_num_eq(alen, 2)):
                return xan_err_cat("Arity error: 'equal' expects 2 arguments, got ", str(alen))
            else:
                return xan_let_ok(
                    (ar(xan_vc_eval_args(args, env, st, genv)))(),
                    xan_vc_cond_equal_brs(ar, genv, None, None)
                )
        elif al_eq(hd, sym("eq")):
            if (not al_num_eq(alen, 2)):
                return xan_err_cat("Arity error: 'eq' expects 2 arguments, got ", str(alen))
            else:
                return xan_let_ok((ar(xan_vc_eval_args(args, env, st, genv)))(), xan_vc_cond_eq_brs(ar, None, None))
        elif (al_eq(hd, sym("null")) or al_eq(hd, sym("pairp"))):
            if (not al_num_eq(alen, 1)):
                return cons(None, ("Arity error: '" + str(hd) + "' expects 1 argument, got " + str(alen)))
            else:
                return xan_let_ok(
                    (ar(xan_vc_eval(head(args), env, st, genv, None)))(),
                    xan_vc_cond_list_pred(hd, ar, None, None)
                )
        elif al_eq(hd, sym("fixnump")):
            if (not al_num_eq(alen, 1)):
                return cons(None, ("Arity error: 'fixnump' expects 1 argument, got " + str(alen)))
            else:
                return xan_let_ok(
                    (ar(xan_vc_eval(head(args), env, st, genv, None)))(),
                    xan_vc_cond_fixnump(ar, None, None)
                )
        elif al_truthy(xan_type_pred_op_p(hd)):
            if (not al_num_eq(alen, 1)):
                return cons(None, ("Arity error: '" + str(hd) + "' expects 1 argument, got " + str(alen)))
            else:
                return xan_let_ok(
                    (ar(xan_vc_eval(head(args), env, st, genv, None)))(),
                    xan_vc_cond_type_pred(hd, ar, None, None)
                )
        elif (al_eq(hd, sym("let")) or al_eq(hd, sym("par-let")) or al_eq(hd, sym("let*"))):
            if (alen < 2):
                return cons(None, ("Malformed " + str(hd) + " in condition"))
            else:
                return xan_let_ok(
                    (br(xan_vc_eval_let_binds(head(args), env, [cons(env, st)], al_eq(hd, sym("let*")), genv)))(),
                    xan_vc_cond_over_env_sts(tail(args), br, genv, None, None)
                )
        else:
            return xan_let_ok(
                (er(xan_vc_eval(expr, env, st, genv, sym("bool"))))(),
                xan_vc_cond_from_bool_brs(er, None, None)
            )
    else:
        return cons(None, "Unsupported expression in boolean condition")

# Extract bare states from a list of (env . state) pairs.
def xan_vc_ests_states(ests, acc):
    if (ests is None):
        return reverse(acc)
    else:
        return xan_vc_ests_states(tail(ests), cons(tail(head(ests)), acc))

# Symbolically split states across short-circuiting (and ...), narrowing non-null vars across conjuncts.
def xan_vc_cond_and_ests(args, tests, fsts, genv):
    if ((args is None) or (tests is None)):
        return cons(True, cons(xan_vc_ests_states(tests, None), fsts))
    else:
        return xan_let_ok(
            (r(xan_vc_cond_map_ests(head(args), tests, genv, None, None)))(),
            xan_vc_cond_and_ests(tail(args), head(r), xan_append_fast(fsts, xan_vc_ests_states(tail(r), None)), genv)
        )

# Symbolically split states across short-circuiting (and ...), collecting surviving true and false path sets.
def xan_vc_cond_and(args, env, tsts, fsts, genv):
    return xan_vc_cond_and_ests(args, xan_vc_tag_env(env, tsts, None), fsts, genv)

# Symbolically split states across short-circuiting (or ...), narrowing non-null vars across falsy disjuncts.
def xan_vc_cond_or_ests(args, tsts, fests, genv):
    if ((args is None) or (fests is None)):
        return cons(True, cons(tsts, xan_vc_ests_states(fests, None)))
    else:
        return xan_let_ok(
            (r(xan_vc_cond_map_ests(head(args), fests, genv, None, None)))(),
            xan_vc_cond_or_ests(tail(args), xan_append_fast(tsts, xan_vc_ests_states(head(r), None)), tail(r), genv)
        )

# Symbolically split states across short-circuiting (or ...), collecting surviving true and false path sets.
def xan_vc_cond_or(args, env, tsts, fsts, genv):
    return xan_vc_cond_or_ests(args, tsts, xan_vc_tag_env(env, fsts, None), genv)

# Evaluate a boolean predicate across a list of states and partition into true- and false-state lists.
def xan_vc_cond_map_list(pred, env, sts, genv, tacc, facc):
    if (sts is None):
        return cons(True, cons(reverse(tacc), reverse(facc)))
    else:
        return xan_let_ok(
            (r(xan_vc_eval_cond(pred, env, head(sts), genv)))(),
            xan_vc_cond_map_list(pred, env, tail(sts), genv, xan_rev_append(head(r), tacc), xan_rev_append(tail(r), facc))
        )

# Evaluate a let/let* body as a boolean condition across each bound (env . state) branch.
def xan_vc_cond_over_env_sts(body, ests, genv, tacc, facc):
    if (ests is None):
        return cons(True, cons(reverse(tacc), reverse(facc)))
    else:
        es = head(ests)
        env1 = head(es)
        st1 = tail(es)
        if (tail(body) is None):
            return xan_let_ok(
                (r(xan_vc_eval_cond(head(body), env1, st1, genv)))(),
                xan_vc_cond_over_env_sts(body, tail(ests), genv, xan_rev_append(head(r), tacc), xan_rev_append(tail(r), facc))
            )
        else:
            return xan_let_ok(
                (er(xan_vc_eval_progn(body, env1, st1, genv, sym("bool"))))(fr(xan_vc_cond_from_bool_brs(er, None, None))),
                xan_vc_cond_over_env_sts(body, tail(ests), genv, xan_rev_append(head(fr), tacc), xan_rev_append(tail(fr), facc))
            )

# Finish a condition split: prune the reversed true/false state accumulators and return (cons t (true . false)).
# local
def xan_vc_prune_split(tacc, facc):
    return xan_let_ok(
        (tp(xan_vc_prune_states(reverse(tacc), None)))(fp(xan_vc_prune_states(reverse(facc), None))),
        cons(True, cons(tp, fp))
    )

# Prepend the two strict-inequality states a < b and b < a (the integer disequality a != b) onto acc.
# local
def xan_st_int_ne_states(st, a, b, acc):
    return cons(xan_st_add_le(st, xan_lin_lt(b, a)), cons(xan_st_add_le(st, xan_lin_lt(a, b)), acc))

# Split bool-valued expression branches into truthy (val != nil) and falsy (val = nil) path states.
def xan_vc_cond_from_bool_brs(brs, tacc, facc):
    if (brs is None):
        return xan_vc_prune_split(tacc, facc)
    else:
        b = head(brs)
        vid = al_at(b, 0)
        k = al_at(b, 1)
        st = al_at(b, 2)
        if (not al_truthy(xan_boolish_kind_p(k))):
            return xan_err_cat("Expected bool expression in condition, got ", str(k))
        else:
            return xan_vc_cond_from_bool_brs(tail(brs), cons(xan_st_add_tne(st, vid, xan_st_false_id()), tacc), cons(xan_st_add_teq(st, vid, xan_st_false_id()), facc))

# Admissible int operand kinds for a comparison (or a validated-result arithmetic op): both validated, or exactly
# one unvalidated and non-fx (the runtime traps on any non-integer operand there, so exact integer semantics hold).
def xan_int_operands_ok_p(ka, kb, is_fx):
    if al_truthy(is_fx):
        return (al_eq(ka, sym("int")) and al_eq(kb, sym("int")))
    else:
        return al_or(
            (xan_int_k_p(kb) if al_truthy(xan_int_k_p(ka)) else None),
            lambda: al_or(
                (xan_utd_int_p(kb) if al_truthy(xan_int_k_p(ka)) else None),
                lambda: (xan_int_k_p(kb) if al_truthy(xan_utd_int_p(ka)) else None)
            )
        )

# True for the exact unbounded integer kind, validated or read back unvalidated. Arithmetic over one may never
# report the fix61-bounded `i64` kind: a downstream `i64` boundary assumes a range from that kind, and nothing
# ever proved one for an exact `int`.
def xan_exint_ish_p(k):
    return (
        True
        if al_eq(k, sym("exint"))
        else (al_eq(tail(k), sym("exint")) if al_truthy(xan_utd_p(k)) else None)
    )

# Result kind of a non-fx int arithmetic op, or nil when inadmissible: two unvalidated operands give an unvalidated
# result (float + float does not trap), any validated operand gives a validated int (mixed operands trap). An
# exact `int` operand carries its exactness into the result, so the result never crosses an `i64` boundary free.
def xan_arith_result_kind(ka, kb, is_fx):
    ex = al_or(xan_exint_ish_p(ka), lambda: xan_exint_ish_p(kb))
    if al_truthy(xan_int_operands_ok_p(ka, kb, is_fx)):
        if al_truthy(ex):
            return sym("exint")
        else:
            return sym("int")
    elif ((not al_truthy(is_fx)) and al_truthy(xan_utd_int_p(ka)) and al_truthy(xan_utd_int_p(kb))):
        if al_truthy(ex):
            return cons(sym("utd"), sym("exint"))
        else:
            return cons(sym("utd"), sym("int"))
    else:
        return None

# Split numeric comparison branches (<, <=, >, >=, =, fx*) into true/false linear constraints, proving fixnum bounds on fx*.
def xan_vc_cond_cmp_brs(op, is_fx, brs, tacc, facc):
    if (brs is None):
        return xan_vc_prune_split(tacc, facc)
    else:
        b = head(brs)
        a = nth(0, al_at(b, 0))
        v2 = nth(1, al_at(b, 0))
        ka = nth(0, al_at(b, 1))
        kb = nth(1, al_at(b, 1))
        st0 = al_at(b, 2)
        if (not al_truthy(xan_int_operands_ok_p(ka, kb, is_fx))):
            return cons(
                None,
                ("Numeric comparison '" + str(op) + "' requires int operands, got " + str(ka) + " and " + str(kb))
            )
        else:
            return xan_let_ok(
                (sr(
                    (xan_let_ok(
                        (r1(xan_vc_prove_range(st0, a, xan_fx_min(), xan_fx_max(), (str(op) + " lhs fixnum"))))(),
                        xan_vc_prove_range(r1, v2, xan_fx_min(), xan_fx_max(), (str(op) + " rhs fixnum"))
                    ) if al_truthy(is_fx) else (xan_st_event(st0, sym("int"), [a]) if al_truthy(xan_utd_p(ka)) else (xan_st_event(st0, sym("int"), [v2]) if al_truthy(xan_utd_p(kb)) else cons(True, st0))))
                ))(),
                (
                    lambda st:
                        (
                            lambda is_lt:
                                (
                                    lambda is_gt:
                                        (
                                            lambda strict:
                                                (
                                                    lambda x:
                                                        (
                                                            lambda y:
                                                                (
                                                                    xan_vc_cond_cmp_brs(op, is_fx, tail(brs), cons(xan_st_add_le(st, (xan_lin_lt(x, y) if al_truthy(strict) else xan_lin_diff(x, y))), tacc), cons(xan_st_add_le(st, (xan_lin_diff(y, x) if al_truthy(strict) else xan_lin_lt(y, x))), facc))
                                                                    if (al_truthy(is_lt) or al_truthy(is_gt))
                                                                    else xan_vc_cond_cmp_brs(op, is_fx, tail(brs), cons(xan_st_add_teq(st, a, v2), tacc), xan_st_int_ne_states(st, a, v2, facc))
                                                                )
                                                        )((a if al_truthy(is_gt) else v2))
                                                )((v2 if al_truthy(is_gt) else a))
                                        )((
                                                al_eq(op, sym("<")) or
                                                (al_eq(op, sym("fx<")) or (al_eq(op, sym(">")) or al_eq(op, sym("fx>"))))
                                            ))
                                )((
                                        al_eq(op, sym(">")) or
                                        (al_eq(op, sym("fx>")) or (al_eq(op, sym(">=")) or al_eq(op, sym("fx>="))))
                                    ))
                        )((
                                al_eq(op, sym("<")) or
                                (al_eq(op, sym("fx<")) or (al_eq(op, sym("<=")) or al_eq(op, sym("fx<="))))
                            ))
                )(sr)
            )

# Coinductive check: does kind k have exact mathematical equality (no IEEE-754 floats or untyped containers)?
def xan_kind_list_decidable_eq_p(ks, smap, dmap, seen):
    if (ks is None):
        return True
    elif al_truthy(xan_kind_decidable_eq_p(head(ks), smap, dmap, seen)):
        return xan_kind_list_decidable_eq_p(tail(ks), smap, dmap, seen)
    else:
        return None

# Coinductively check that every field of every variant of an ADT supports exact mathematical equality.
def xan_data_variants_decidable_eq_p(vs, tp_bind, smap, dmap, seen):
    if (vs is None):
        return True
    else:
        fkr = xan_vc_field_kinds(tail(head(vs)), smap, dmap, tp_bind, None)
        if (al_truthy(head(fkr)) and al_truthy(xan_kind_list_decidable_eq_p(tail(fkr), smap, dmap, seen))):
            return xan_data_variants_decidable_eq_p(tail(vs), tp_bind, smap, dmap, seen)
        else:
            return None

# Coinductively decide whether a semantic kind has exact equality (forbidding IEEE-754 floats and untyped containers).
def xan_kind_decidable_eq_p(k, smap, dmap, seen):
    if (al_truthy(xan_int_k_p(k)) or
        al_eq(k, sym("bool")) or
        al_eq(k, sym("null")) or
        al_eq(k, sym("str")) or
        al_eq(k, sym("sym")) or
        al_eq(k, sym("empty-list")) or
        al_eq(k, sym("i64vec")) or
        al_eq(k, sym("i32vec")) or
        al_eq(k, sym("u8vec"))):
        return True
    elif al_truthy(xan_t12_symset_k_p(k)):
        return True
    elif (al_eq(k, sym("float")) or
        al_eq(k, sym("num")) or
        al_eq(k, sym("f32vec")) or
        al_eq(k, sym("f64vec")) or
        al_eq(k, sym("vec")) or
        al_eq(k, sym("map")) or
        al_eq(k, sym("list"))):
        return None
    elif (pairp(k) and al_eq(head(k), sym("list"))):
        return xan_kind_decidable_eq_p(tail(k), smap, dmap, seen)
    elif (pairp(k) and al_eq(head(k), sym("opt"))):
        return xan_kind_decidable_eq_p(tail(k), smap, dmap, seen)
    elif (pairp(k) and al_eq(head(k), sym("union"))):
        return xan_kind_list_decidable_eq_p(tail(k), smap, dmap, seen)
    elif (pairp(k) and al_eq(head(k), sym("pair"))):
        return (
            xan_kind_decidable_eq_p(tail(tail(k)), smap, dmap, seen)
            if al_truthy(xan_kind_decidable_eq_p(head(tail(k)), smap, dmap, seen))
            else None
        )
    elif (pairp(k) and (al_eq(head(k), sym("tuple")) or al_eq(head(k), sym("values")))):
        return xan_kind_list_decidable_eq_p(tail(k), smap, dmap, seen)
    elif (pairp(k) and al_eq(head(k), sym("struct"))):
        key = str(k)
        if (key in seen):
            return True
        elif (not (head(tail(k)) in smap)):
            return None
        else:
            srec = smap.get(head(tail(k)))
            tp_bind = xan_bind_tparams(al_at(srec, 0), tail(tail(k)), {})
            fkr = xan_vc_field_kinds(al_at(srec, 1), smap, dmap, tp_bind, None)
            return (
                xan_kind_list_decidable_eq_p(tail(fkr), smap, dmap, map_put(seen, key, True))
                if al_truthy(head(fkr))
                else None
            )
    elif (pairp(k) and al_eq(head(k), sym("data"))):
        key = str(k)
        if (key in seen):
            return True
        elif (not (head(tail(k)) in dmap)):
            return None
        else:
            drec = dmap.get(head(tail(k)))
            tp_bind = xan_bind_tparams(al_at(drec, 0), tail(tail(k)), {})
            return xan_data_variants_decidable_eq_p(al_at(drec, 1), tp_bind, smap, dmap, map_put(seen, key, True))
    else:
        return None

# May runtime `equal` on validated values of kind k be modelled as term equality? Only for scalars: elements,
# fields and payloads are never checked (NaN, floats, forged slots), so structural equal can be non-reflexive.
def xan_kind_runtime_equal_p(k):
    return al_or(
        xan_int_k_p(k),
        lambda: (
            True
            if al_eq(k, sym("bool"))
            else (
                True
                if al_eq(k, sym("str"))
                else (
                    True
                    if al_eq(k, sym("sym"))
                    else (
                        True
                        if al_eq(k, sym("empty-list"))
                        else al_or(
                            xan_t12_symset_k_p(k),
                            lambda: (al_eq(k, sym("i64vec")) or (al_eq(k, sym("i32vec")) or al_eq(k, sym("u8vec"))))
                        )
                    )
                )
            )
        )
    )

# Split (equal a b) branches into equality and disequality states, failing closed on floats or mismatched types.
def xan_vc_cond_equal_brs(brs, genv, tacc, facc):
    if (brs is None):
        return xan_vc_prune_split(tacc, facc)
    else:
        b = head(brs)
        a = nth(0, al_at(b, 0))
        v2 = nth(1, al_at(b, 0))
        ka = nth(0, al_at(b, 1))
        kb = nth(1, al_at(b, 1))
        st = al_at(b, 2)
        if (al_truthy(xan_utd_p(ka)) or al_truthy(xan_utd_p(kb))):
            return cons(
                None,
                ("equal is unmodeled on an unvalidated value (container element, ADT payload, generic field or bool): " + str(ka) + " / " + str(kb))
            )
        elif ((al_eq(ka, sym("bool")) or al_eq(ka, sym("null"))) and
            (al_eq(kb, sym("bool")) or al_eq(kb, sym("null")))):
            return xan_vc_cond_equal_brs(tail(brs), genv, cons(xan_st_add_teq(st, a, v2), tacc), cons(xan_st_add_tne(st, a, v2), facc))
        elif (not (al_truthy(xan_kind_compat_p(ka, kb)) or al_truthy(xan_kind_compat_p(kb, ka)))):
            return cons(None, ("equal requires matching types, got " + str(ka) + " and " + str(kb)))
        elif (not ((al_eq(ka, sym("empty-list")) and al_truthy(xan_list_kind_p(kb))) or
            (al_eq(kb, sym("empty-list")) and al_truthy(xan_list_kind_p(ka))) or
            (al_truthy(xan_kind_runtime_equal_p(ka)) and al_truthy(xan_kind_runtime_equal_p(kb))))):
            return cons(None, ("equal is unmodeled on float/container/struct/ADT type: " + str(ka) + " / " + str(kb)))
        elif al_truthy(xan_int_k_p(ka)):
            return xan_vc_cond_equal_brs(tail(brs), genv, cons(xan_st_add_teq(st, a, v2), tacc), xan_st_int_ne_states(st, a, v2, facc))
        else:
            return xan_vc_cond_equal_brs(tail(brs), genv, cons(xan_st_add_teq(st, a, v2), tacc), cons(xan_st_add_tne(st, a, v2), facc))

# Split (eq a b) branches safely on proven 61-bit fixnums, booleans, and symbols, rejecting heap/BigInt eq.
def xan_vc_cond_eq_brs(brs, tacc, facc):
    if (brs is None):
        return xan_vc_prune_split(tacc, facc)
    else:
        b = head(brs)
        a = nth(0, al_at(b, 0))
        v2 = nth(1, al_at(b, 0))
        ka = nth(0, al_at(b, 1))
        kb = nth(1, al_at(b, 1))
        st0 = al_at(b, 2)
        if (al_truthy(xan_int_k_p(ka)) and al_truthy(xan_int_k_p(kb))):
            return xan_let_ok(
                (r1(xan_vc_prove_range(st0, a, xan_fx_min(), xan_fx_max(), "eq lhs fixnum")))(r2(xan_vc_prove_range(r1, v2, xan_fx_min(), xan_fx_max(), "eq rhs fixnum"))),
                xan_vc_cond_eq_brs(tail(brs), cons(xan_st_add_teq(r2, a, v2), tacc), xan_st_int_ne_states(r2, a, v2, facc))
            )
        elif (((al_eq(ka, sym("bool")) or al_eq(ka, sym("null"))) and
                (al_eq(kb, sym("bool")) or al_eq(kb, sym("null")))) or
            (al_eq(xan_t12_sym_view(ka), sym("sym")) and al_eq(xan_t12_sym_view(kb), sym("sym"))) or
            (al_eq(xan_t12_sym_view(xan_strip_utd(ka)), sym("sym")) and
                al_eq(xan_t12_sym_view(kb), sym("sym"))) or
            (al_eq(xan_t12_sym_view(ka), sym("sym")) and
                al_eq(xan_t12_sym_view(xan_strip_utd(kb)), sym("sym"))) or
            (pairp(ka) and
                al_eq(head(ka), sym("tparam")) and
                (al_eq(kb, sym("bool")) or al_eq(kb, sym("null")) or al_eq(xan_t12_sym_view(kb), sym("sym")))) or
            (pairp(kb) and
                al_eq(head(kb), sym("tparam")) and
                (al_eq(ka, sym("bool")) or al_eq(ka, sym("null")) or al_eq(xan_t12_sym_view(ka), sym("sym"))))):
            return xan_vc_cond_eq_brs(tail(brs), cons(xan_st_add_teq(st0, a, v2), tacc), cons(xan_st_add_tne(st0, a, v2), facc))
        else:
            return cons(None, ("eq is unmodeled/unsafe on heap or mismatched types: " + str(ka) + ", " + str(kb)))

# Return true if every member kind in a list is a validated non-null kind.
def xan_all_nonnull_validated_p(ks):
    if (ks is None):
        return True
    elif al_truthy(xan_nonnull_validated_kind_p(head(ks))):
        return xan_all_nonnull_validated_p(tail(ks))
    else:
        return None

# Return true if a validated kind can never hold runtime nil (so (null x) is always false).
def xan_nonnull_validated_kind_p(k):
    if al_truthy(xan_t12_symset_k_p(k)):
        return True
    elif (al_truthy(xan_int_k_p(k)) or
        al_eq(k, sym("num")) or
        al_eq(k, sym("float")) or
        al_eq(k, sym("str")) or
        al_eq(k, sym("sym")) or
        al_eq(k, sym("slice")) or
        al_eq(k, sym("strbuf")) or
        al_eq(k, sym("ext-bytes")) or
        al_eq(k, sym("mut-bytes")) or
        al_eq(k, sym("pid")) or
        al_eq(k, sym("i64vec")) or
        al_eq(k, sym("i32vec")) or
        al_eq(k, sym("u8vec")) or
        al_eq(k, sym("f32vec")) or
        al_eq(k, sym("f64vec")) or
        al_eq(k, sym("vec")) or
        al_eq(k, sym("pvec")) or
        al_eq(k, sym("map")) or
        al_eq(k, sym("pair")) or
        al_eq(k, sym("fn"))):
        return True
    elif pairp(k):
        tag = head(k)
        return (
            True
            if al_eq(tag, sym("vec"))
            else (
                True
                if al_eq(tag, sym("pvec"))
                else (
                    True
                    if al_eq(tag, sym("map"))
                    else (
                        True
                        if al_eq(tag, sym("pair"))
                        else (
                            True
                            if al_eq(tag, sym("pid"))
                            else (
                                True
                                if al_eq(tag, sym("fn"))
                                else (
                                    True
                                    if al_eq(tag, sym("fn-eff"))
                                    else (
                                        True
                                        if al_eq(tag, sym("tuple"))
                                        else (
                                            True
                                            if al_eq(tag, sym("struct"))
                                            else (
                                                True
                                                if al_eq(tag, sym("data"))
                                                else (xan_all_nonnull_validated_p(tail(k)) if al_eq(tag, sym("union")) else None)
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
    else:
        return None

# Recognize the 1-argument runtime type-discriminating predicates modeled for union and optional narrowing.
def xan_type_pred_op_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("stringp")):
        return True
    elif al_equal(__xar_case_k, sym("numberp")):
        return True
    elif al_equal(__xar_case_k, sym("f64p")):
        return True
    elif al_equal(__xar_case_k, sym("symbolp")):
        return True
    elif al_equal(__xar_case_k, sym("pidp")):
        return True
    elif al_equal(__xar_case_k, sym("slicep")):
        return True
    elif al_equal(__xar_case_k, sym("strbufp")):
        return True
    elif al_equal(__xar_case_k, sym("ext-bytes-p")):
        return True
    elif al_equal(__xar_case_k, sym("mut-bytes-p")):
        return True
    elif al_equal(__xar_case_k, sym("mapp")):
        return True
    elif al_equal(__xar_case_k, sym("functionp")):
        return True
    elif al_equal(__xar_case_k, sym("vecp")):
        return True
    elif al_equal(__xar_case_k, sym("pvecp")):
        return True
    elif al_equal(__xar_case_k, sym("i64-vecp")):
        return True
    elif al_equal(__xar_case_k, sym("i32-vecp")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vecp")):
        return True
    elif al_equal(__xar_case_k, sym("f32-vecp")):
        return True
    elif al_equal(__xar_case_k, sym("f64-vecp")):
        return True
    else:
        return None

# Recognize any 1-argument narrowing predicate (null, pairp, fixnump, or a runtime type predicate).
def xan_narrow_pred_op_p(op):
    return (
        True
        if al_eq(op, sym("null"))
        else (
            True
            if al_eq(op, sym("pairp"))
            else (True if al_eq(op, sym("fixnump")) else xan_type_pred_op_p(op))
        )
    )

# Kind a `fixnump` receiver takes in the TRUE branch, or `nil` when nothing is learned. `fixnump`
# holds exactly for an exact integer inside the 61-bit tagged-fixnum range `[-2^60, 2^60 - 1]`, so
# an `int` (`exint`), `num` or untyped receiver narrows to the bounded `i64` kind there. It is a
# refinement, not a disjoint runtime tag, so no branch is ever pruned and the false branch and any
# unvalidated (`utd`) operand keep the kind they already had.
def xan_fixnump_true_kind(k):
    if al_truthy(xan_utd_p(k)):
        return None
    elif al_eq(k, sym("int")):
        return sym("int")
    elif al_eq(k, sym("exint")):
        return sym("int")
    elif al_eq(k, sym("num")):
        return sym("int")
    elif al_eq(k, sym("any")):
        return sym("int")
    else:
        return None

# True when a `fixnump` receiver's kind is an exact-integer kind, so the narrowed term may be
# equated with the original one in LIA instead of standing free.
def xan_fixnump_int_src_p(k) -> bool:
    return (al_eq(k, sym("int")) or al_eq(k, sym("exint")))

# Classify whether runtime predicate op holds on an atomic (non-opt, non-union) kind k: 'yes (always), 'no (never), or 'maybe.
def xan_pred_kind_match(op, k):
    if (al_eq(k, sym("any")) or (pairp(k) and al_eq(head(k), sym("tparam")))):
        return sym("maybe")
    elif al_eq(op, sym("null")):
        if (al_eq(k, sym("null")) or al_eq(k, sym("empty-list"))):
            return sym("yes")
        elif (al_eq(k, sym("bool")) or al_truthy(xan_list_kind_p(k))):
            return sym("maybe")
        else:
            return sym("no")
    elif al_eq(op, sym("pairp")):
        if (al_eq(k, sym("pair")) or (pairp(k) and al_eq(head(k), sym("pair")))):
            return sym("yes")
        elif (al_eq(k, sym("list")) or (pairp(k) and al_eq(head(k), sym("list")))):
            return sym("maybe")
        else:
            return sym("no")
    elif al_eq(op, sym("stringp")):
        if al_eq(k, sym("str")):
            return sym("yes")
        else:
            return sym("no")
    elif al_eq(op, sym("numberp")):
        if al_truthy(xan_int_k_p(k)):
            return sym("yes")
        elif al_eq(k, sym("num")):
            return sym("maybe")
        else:
            return sym("no")
    elif al_eq(op, sym("f64p")):
        if al_eq(k, sym("float")):
            return sym("yes")
        elif al_eq(k, sym("num")):
            return sym("maybe")
        else:
            return sym("no")
    elif al_eq(op, sym("symbolp")):
        if al_eq(k, sym("sym")):
            return sym("yes")
        elif al_truthy(xan_t12_symset_k_p(k)):
            return sym("yes")
        elif al_eq(k, sym("bool")):
            return sym("maybe")
        else:
            return sym("no")
    elif al_eq(op, sym("pidp")):
        if al_truthy(xan_pid_kind_p(k)):
            return sym("yes")
        else:
            return sym("no")
    elif al_eq(op, sym("slicep")):
        if al_eq(k, sym("slice")):
            return sym("yes")
        else:
            return sym("no")
    elif al_eq(op, sym("strbufp")):
        if al_eq(k, sym("strbuf")):
            return sym("yes")
        else:
            return sym("no")
    elif al_eq(op, sym("ext-bytes-p")):
        if al_eq(k, sym("ext-bytes")):
            return sym("yes")
        else:
            return sym("no")
    elif al_eq(op, sym("mut-bytes-p")):
        if al_eq(k, sym("mut-bytes")):
            return sym("yes")
        else:
            return sym("no")
    elif al_eq(op, sym("mapp")):
        if (al_eq(k, sym("map")) or
            (pairp(k) and al_eq(head(k), sym("map"))) or
            al_truthy(xan_t15_rec_kind_p(k))):
            return sym("yes")
        else:
            return sym("no")
    elif al_eq(op, sym("functionp")):
        if (al_eq(k, sym("fn")) or
            (pairp(k) and (al_eq(head(k), sym("fn")) or al_eq(head(k), sym("fn-eff"))))):
            return sym("yes")
        else:
            return sym("no")
    elif al_eq(op, sym("i64-vecp")):
        if al_eq(k, sym("i64vec")):
            return sym("yes")
        else:
            return sym("no")
    elif al_eq(op, sym("i32-vecp")):
        if al_eq(k, sym("i32vec")):
            return sym("yes")
        else:
            return sym("no")
    elif al_eq(op, sym("u8-vecp")):
        if al_eq(k, sym("u8vec")):
            return sym("yes")
        else:
            return sym("no")
    elif al_eq(op, sym("f32-vecp")):
        if al_eq(k, sym("f32vec")):
            return sym("yes")
        else:
            return sym("no")
    elif al_eq(op, sym("f64-vecp")):
        if al_eq(k, sym("f64vec")):
            return sym("yes")
        else:
            return sym("no")
    elif al_eq(op, sym("pvecp")):
        if (al_eq(k, sym("pvec")) or (pairp(k) and al_eq(head(k), sym("pvec")))):
            return sym("yes")
        elif (al_truthy(xan_vec_kind_p(k)) or al_truthy(xan_tuple_kind_p(k))):
            return sym("maybe")
        else:
            return sym("no")
    elif al_eq(op, sym("vecp")):
        if ((not al_truthy(xan_t15_rec_kind_p(k))) and
            (al_truthy(xan_vec_kind_p(k)) or
                al_truthy(xan_tuple_kind_p(k)) or
                al_eq(k, sym("pvec")) or
                (pairp(k) and al_eq(head(k), sym("pvec"))) or
                (pairp(k) and (al_eq(head(k), sym("struct")) or al_eq(head(k), sym("data")))))):
            return sym("yes")
        else:
            return sym("no")
    else:
        return sym("maybe")

# Expand a validated kind (including opt and union) into its flat list of atomic member kinds (with 'null for opt).
def xan_kind_atomic_members(k):
    if al_truthy(xan_opt_kind_p(k)):
        return cons(sym("null"), xan_kind_atomic_members(tail(k)))
    elif al_truthy(xan_union_kind_p(k)):
        return tail(k)
    else:
        return [k]

# Filter atomic member kinds according to predicate op and branch polarity (t keeps 'yes/'maybe; nil keeps 'no/'maybe).
def xan_filter_pred_members(op, polarity, ms, acc):
    if (ms is None):
        return reverse(acc)
    else:
        m = head(ms)
        r = xan_pred_kind_match(op, m)
        keep = (
            al_bool((not al_eq(r, sym("no"))))
            if al_truthy(polarity)
            else al_bool((not al_eq(r, sym("yes"))))
        )
        return xan_filter_pred_members(op, polarity, tail(ms), (cons(m, acc) if al_truthy(keep) else acc))

# Compute the narrowed semantic kind for a stripped kind k under (op x) = polarity, or nil if that branch is empty.
def xan_narrow_kind_by_pred(op, polarity, k):
    kept = xan_filter_pred_members(op, polarity, xan_kind_atomic_members(k), None)
    if (kept is None):
        return None
    else:
        return xan_make_union_kind(kept)

# Return the unique disjoint runtime type-tag ID (1..19) for a pairwise-exclusive predicate, or nil for pvecp.
def xan_pred_disjoint_tag(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("numberp")):
        return 1
    elif al_equal(__xar_case_k, sym("stringp")):
        return 2
    elif al_equal(__xar_case_k, sym("symbolp")):
        return 3
    elif al_equal(__xar_case_k, sym("f64p")):
        return 4
    elif al_equal(__xar_case_k, sym("pidp")):
        return 5
    elif al_equal(__xar_case_k, sym("slicep")):
        return 6
    elif al_equal(__xar_case_k, sym("mapp")):
        return 7
    elif al_equal(__xar_case_k, sym("functionp")):
        return 8
    elif al_equal(__xar_case_k, sym("i64-vecp")):
        return 9
    elif al_equal(__xar_case_k, sym("i32-vecp")):
        return 10
    elif al_equal(__xar_case_k, sym("u8-vecp")):
        return 11
    elif al_equal(__xar_case_k, sym("f32-vecp")):
        return 12
    elif al_equal(__xar_case_k, sym("f64-vecp")):
        return 13
    elif al_equal(__xar_case_k, sym("null")):
        return 14
    elif al_equal(__xar_case_k, sym("pairp")):
        return 15
    elif al_equal(__xar_case_k, sym("vecp")):
        return 16
    elif al_equal(__xar_case_k, sym("strbufp")):
        return 17
    elif al_equal(__xar_case_k, sym("ext-bytes-p")):
        return 18
    elif al_equal(__xar_case_k, sym("mut-bytes-p")):
        return 19
    else:
        return None

# Return the unique disjoint runtime type-tag ID (1..19) guaranteed for every value of validated kind k, or nil.
def xan_kind_disjoint_tag(k):
    if al_truthy(xan_int_k_p(k)):
        return 1
    elif al_eq(k, sym("str")):
        return 2
    elif al_eq(k, sym("sym")):
        return 3
    elif al_truthy(xan_t12_symset_k_p(k)):
        return 3
    elif al_eq(k, sym("float")):
        return 4
    elif al_truthy(xan_pid_kind_p(k)):
        return 5
    elif al_eq(k, sym("slice")):
        return 6
    elif (al_eq(k, sym("map")) or
        (pairp(k) and al_eq(head(k), sym("map"))) or
        al_truthy(xan_t15_rec_kind_p(k))):
        return 7
    elif (al_eq(k, sym("fn")) or
        (pairp(k) and (al_eq(head(k), sym("fn")) or al_eq(head(k), sym("fn-eff"))))):
        return 8
    elif al_eq(k, sym("i64vec")):
        return 9
    elif al_eq(k, sym("i32vec")):
        return 10
    elif al_eq(k, sym("u8vec")):
        return 11
    elif al_eq(k, sym("f32vec")):
        return 12
    elif al_eq(k, sym("f64vec")):
        return 13
    elif (al_eq(k, sym("null")) or al_eq(k, sym("empty-list"))):
        return 14
    elif (al_eq(k, sym("pair")) or (pairp(k) and al_eq(head(k), sym("pair")))):
        return 15
    elif ((not al_truthy(xan_t15_rec_kind_p(k))) and
        (al_truthy(xan_vec_kind_p(k)) or
            al_truthy(xan_tuple_kind_p(k)) or
            al_eq(k, sym("pvec")) or
            (pairp(k) and al_eq(head(k), sym("pvec"))) or
            (pairp(k) and (al_eq(head(k), sym("struct")) or al_eq(head(k), sym("data")))))):
        return 16
    elif al_eq(k, sym("strbuf")):
        return 17
    elif al_eq(k, sym("ext-bytes")):
        return 18
    elif al_eq(k, sym("mut-bytes")):
        return 19
    else:
        return None

# Record val-tag(root-vid) = tag-num in both LIA and CC tables for kernel-certified predicate disjointness.
def xan_st_assert_val_tag_eq(st, root_vid, tag_num):
    tr = xan_st_app(st, "val-tag", sym("val-tag"), [root_vid], sym("int"))
    tid = head(tr)
    cr = xan_st_int_const(tail(tr), tag_num)
    cid = head(cr)
    s1 = xan_st_add_teq(tail(cr), tid, cid)
    return xan_st_add_eq_int(s1, xan_lin_add(xan_lin_var(tid), xan_lin_const((0 - tag_num))))

# Record val-tag(root-vid) != tag-num in CC without introducing extra linear branch splits.
def xan_st_assert_val_tag_ne(st, root_vid, tag_num):
    tr = xan_st_app(st, "val-tag", sym("val-tag"), [root_vid], sym("int"))
    tid = head(tr)
    cr = xan_st_int_const(tail(tr), tag_num)
    return xan_st_add_tne(tail(cr), tid, head(cr))

# Build one true-state and false-state pair for a 1-arg predicate on (vid, k, st), respecting utd non-pruning.
def xan_vc_split_type_pred_one(op, vid, k, st):
    root_vid = xan_vc_narrow_root_vid(vid, al_at(st, 1))
    ar = xan_st_app(st, ("pred:" + str(op)), cons(sym("pred"), op), [root_vid], sym("bool"))
    pid = head(ar)
    s1 = tail(ar)
    dtag = xan_pred_disjoint_tag(op)
    t_base = (
        lambda st_t:
            (st_t if (dtag is None) else xan_st_assert_val_tag_eq(st_t, root_vid, dtag))
    )(xan_st_add_tne(s1, pid, xan_st_false_id()))
    f_base = (
        lambda st_f:
            (st_f if (dtag is None) else xan_st_assert_val_tag_ne(st_f, root_vid, dtag))
    )(xan_st_add_teq(s1, pid, xan_st_false_id()))
    if al_truthy(xan_utd_p(k)):
        return cons([t_base], [f_base])
    else:
        pos_k = xan_narrow_kind_by_pred(op, True, k)
        neg_k = xan_narrow_kind_by_pred(op, None, k)
        ptag = (None if (pos_k is None) else xan_kind_disjoint_tag(pos_k))
        ntag = (None if (neg_k is None) else xan_kind_disjoint_tag(neg_k))
        t_st = (
            t_base
            if ((pos_k is None) or (ptag is None))
            else xan_st_assert_val_tag_eq(t_base, root_vid, ptag)
        )
        f_st = (
            f_base
            if ((neg_k is None) or (ntag is None))
            else xan_st_assert_val_tag_eq(f_base, root_vid, ntag)
        )
        if (pos_k is None):
            return cons(None, [f_st])
        elif (neg_k is None):
            return cons([t_st], None)
        else:
            return cons([t_st], [f_st])

# True when semantic kind `k` is the Wave-T15 struct encoding of a structural record (a map at runtime).
def xan_t15_rec_kind_p(k) -> bool:
    return (
        (
            (
                xan_str_contains_p(string_downcase(str(head(tail(k)))), xan_t15_rec_pfx())
                if symbolp(head(tail(k)))
                else None
            )
            if al_eq(head(k), sym("struct"))
            else None
        )
        if pairp(k)
        else None
    )

# Split `(fixnump x)` into true/false states. For a validated exact-integer operand (`'int` / `'exint`),
# `fixnump` is equivalent to `fx-min <= x <= fx-max`, so the true state asserts that range and the false
# state splits into `x < fx-min` and `x > fx-max`. For other kinds (`num`, `any`, `utd`, non-ints), the
# true state asserts `val-tag(root) = 1` (pruning provably non-integer kinds) and the false state keeps `pid = false`.
def xan_vc_cond_fixnump(brs, tacc, facc):
    if (brs is None):
        return xan_vc_prune_split(tacc, facc)
    else:
        b = head(brs)
        vid = al_at(b, 0)
        k = al_at(b, 1)
        st = al_at(b, 2)
        if al_truthy(xan_values_kind_p(xan_strip_utd(k))):
            return cons(None, "fixnump cannot take multi-value (values ...) operand")
        else:
            root_vid = xan_vc_narrow_root_vid(vid, al_at(st, 1))
            ar = xan_st_app(st, "pred:fixnump", cons(sym("pred"), sym("fixnump")), [root_vid], sym("bool"))
            pid = head(ar)
            s1 = tail(ar)
            t_base = xan_st_assert_val_tag_eq(xan_st_add_tne(s1, pid, xan_st_false_id()), root_vid, 1)
            f_base = xan_st_add_teq(s1, pid, xan_st_false_id())
            if al_truthy(xan_int_k_p(k)):
                t_st = xan_st_assume_range(t_base, vid, xan_fx_min(), xan_fx_max())
                f_lo = xan_st_add_le(f_base, xan_lin_add(xan_lin_var(vid), xan_lin_const((1 - xan_fx_min()))))
                f_hi = xan_st_add_le(f_base, xan_lin_add(xan_lin_var_c(vid, -1), xan_lin_const((xan_fx_max() + 1))))
                return xan_vc_cond_fixnump(tail(brs), cons(t_st, tacc), cons(f_lo, cons(f_hi, facc)))
            else:
                dtag = (None if al_truthy(xan_utd_p(k)) else xan_kind_disjoint_tag(k))
                if ((not (dtag is None)) and (not al_num_eq(dtag, 1))):
                    return xan_vc_cond_fixnump(tail(brs), tacc, cons(f_base, facc))
                else:
                    return xan_vc_cond_fixnump(tail(brs), cons(t_base, tacc), cons(f_base, facc))

# Split 1-arg type-predicate branches (stringp, numberp, symbolp, pidp, vecp, etc.) into true/false states;
# unvalidated (utd) operands never prune branches as dead so unverified container elements cannot prove false VCs.
def xan_vc_cond_type_pred(op, brs, tacc, facc):
    if (brs is None):
        return xan_vc_prune_split(tacc, facc)
    else:
        b = head(brs)
        vid = al_at(b, 0)
        k = al_at(b, 1)
        st = al_at(b, 2)
        if al_truthy(xan_values_kind_p(xan_strip_utd(k))):
            return cons(None, (str(op) + " cannot take multi-value (values ...) operand"))
        else:
            sp = xan_vc_split_type_pred_one(op, vid, k, st)
            return xan_vc_cond_type_pred(op, tail(brs), xan_rev_append(head(sp), tacc), xan_rev_append(tail(sp), facc))

# Split (null x) and (pairp x) branches using exact list-length, nullable (? T), union (or ...), or bool nil constraints.
def xan_vc_cond_list_pred(op, brs, tacc, facc):
    if (brs is None):
        return xan_vc_prune_split(tacc, facc)
    else:
        b = head(brs)
        vid = al_at(b, 0)
        k = al_at(b, 1)
        st = al_at(b, 2)
        if (al_eq(op, sym("null")) and al_eq(k, sym("null"))):
            return xan_vc_cond_list_pred(op, tail(brs), cons(st, tacc), facc)
        elif (al_eq(op, sym("pairp")) and al_eq(k, sym("null"))):
            return xan_vc_cond_list_pred(op, tail(brs), tacc, cons(st, facc))
        elif (al_eq(op, sym("null")) and al_truthy(xan_boolish_kind_p(k))):
            return xan_vc_cond_list_pred(op, tail(brs), cons(xan_st_add_teq(st, vid, xan_st_false_id()), tacc), cons(xan_st_add_tne(st, vid, xan_st_false_id()), facc))
        elif (al_eq(op, sym("null")) and
            (al_truthy(xan_opt_kind_p(k)) or
                (al_truthy(xan_utd_p(k)) and al_truthy(xan_opt_kind_p(tail(k)))))):
            bk = xan_strip_utd(k)
            nlr = xan_st_lit(st, None, bk)
            nid = head(nlr)
            s1 = tail(nlr)
            return xan_vc_cond_list_pred(op, tail(brs), cons(xan_st_add_teq(s1, vid, nid), tacc), cons(xan_st_add_tne(s1, vid, nid), facc))
        elif (al_eq(op, sym("null")) and al_truthy(xan_nonnull_validated_kind_p(k))):
            return xan_vc_cond_list_pred(op, tail(brs), tacc, cons(st, facc))
        elif al_truthy(xan_list_kind_p(k)):
            lr = xan_st_vlen(st, vid)
            lid = head(lr)
            s1 = tail(lr)
            eq0 = xan_st_add_eq_int(s1, xan_lin_var(lid))
            ge1 = xan_st_add_le(s1, xan_lin_add(xan_lin_var_c(lid, -1), xan_lin_const(1)))
            if al_eq(op, sym("null")):
                return xan_vc_cond_list_pred(op, tail(brs), cons(eq0, tacc), cons(ge1, facc))
            else:
                return xan_vc_cond_list_pred(op, tail(brs), cons(ge1, tacc), cons(eq0, facc))
        elif (al_truthy(xan_union_kind_p(xan_strip_utd(k))) or
            (pairp(xan_strip_utd(k)) and al_eq(head(xan_strip_utd(k)), sym("tparam"))) or
            (al_eq(op, sym("pairp")) and
                (al_truthy(xan_opt_kind_p(xan_strip_utd(k))) or
                    al_truthy(xan_nonnull_validated_kind_p(xan_strip_utd(k)))))):
            sp = xan_vc_split_type_pred_one(op, vid, k, st)
            return xan_vc_cond_list_pred(op, tail(brs), xan_rev_append(head(sp), tacc), xan_rev_append(tail(sp), facc))
        else:
            return cons(
                None,
                (str(op) + " requires list, union, or nullable operand in verified contract, got " + str(k))
            )

# Evaluate let / par-let / let* bindings -> (cons t (list (cons new-env st))) | (cons nil err)
def xan_vc_eval_let_binds(binds, outer_env, ests, seq_p, genv):
    if (binds is None):
        return cons(True, ests)
    else:
        b = head(binds)
        lp = xan_let_lhs_parts(head(b))
        nm = head(lp)
        ty = tail(lp)
        want = (
            xan_type_kind(ty, xan_ge_smap(genv), xan_ge_dmap(genv), xan_ge_tparams(genv))
            if al_truthy(ty)
            else None
        )
        rhs = head(tail(b))
        return xan_let_ok(
            (_ty(
                (cons(
                    None,
                    ("Verification error in let binding " + str(nm) + ": future / (future T) is impure concurrency and fails closed")
                ) if (al_truthy(ty) and
                    al_truthy(xan_type_mentions_future_p(ty, xan_ge_smap(genv), xan_ge_dmap(genv), {}))) else (xan_err_cat("Unsupported typed let binding: ", str(nm)) if (al_truthy(ty) and (want is None)) else cons(True, None)))
            ))(r(xan_vc_eval_one_bind(nm, rhs, want, outer_env, ests, seq_p, genv, None))),
            (
                cons(None, "Verification failed: branch explosion limit (128) exceeded in let")
                if (xan_proper_list_len(r) > 128)
                else xan_vc_eval_let_binds(tail(binds), outer_env, r, seq_p, genv)
            )
        )

# Symbolically evaluate one let/let*/par-let binding RHS across active (env . state) pairs and bind its result.
def xan_vc_eval_one_bind(nm, rhs, want, outer_env, ests, seq_p, genv, acc):
    if (ests is None):
        return cons(True, reverse(acc))
    else:
        es = head(ests)
        cur_env = head(es)
        st = tail(es)
        eval_env = (cur_env if al_truthy(seq_p) else outer_env)
        return xan_let_ok(
            (er(xan_vc_eval(rhs, eval_env, st, genv, (None if al_eq(want, sym("any")) else want))))(
                _ty(xan_vc_check_let_kinds(nm, want, er)),
                nacc(xan_vc_bind_results(nm, want, cur_env, er, acc))
            ),
            xan_vc_eval_one_bind(nm, rhs, want, outer_env, tail(ests), seq_p, genv, nacc)
        )

# Check all RHS exit kinds without granting runtime validation that a let annotation does not perform.
def xan_vc_check_let_kinds(nm, want, brs):
    if ((want is None) or al_eq(want, sym("any")) or (brs is None)):
        return cons(True, None)
    else:
        got = xan_strip_utd(al_at(head(brs), 1))
        if (al_truthy(xan_kind_compat_p(got, want)) or (pairp(got) and al_eq(head(got), want))):
            return xan_vc_check_let_kinds(nm, want, tail(brs))
        else:
            return cons(
                None,
                ("Type mismatch in let binding " + str(nm) + ": expected " + str(want) + ", got " + str(got))
            )

# Kind a binder carrying an explicit `int` or `num` annotation takes. Those two annotations are the binder's
# whole type: `int` grants no fix61 range and `num` is not modelled numerically, so a narrower initializer
# kind is widened back to the declaration instead of leaking a fixnum fact the declared type does not carry.
def xan_vc_declared_bind_kind(want, rk):
    if ((al_eq(want, sym("exint")) or al_eq(want, sym("num"))) and
        (not al_truthy(xan_values_kind_p(rk)))):
        if al_truthy(xan_utd_p(rk)):
            return cons(sym("utd"), want)
        else:
            return want
    else:
        return rk

# Extend a lexical symbolic environment with a newly bound variable across all result branches, rejecting multi-value (values ...).
def xan_vc_bind_results(nm, want, base_env, brs, acc):
    if (brs is None):
        return cons(True, acc)
    else:
        b = head(brs)
        if al_truthy(xan_values_kind_p(al_at(b, 1))):
            return cons(
                None,
                ("Multi-value (values ...) cannot be bound in let/let*/par-let for '" + str(nm) + "' (use bind/mv-let)")
            )
        else:
            return xan_vc_bind_results(nm, want, base_env, tail(brs), cons(
                cons(
                    map_put(base_env, nm, cons(al_at(b, 0), xan_vc_declared_bind_kind(want, al_at(b, 1)))),
                    al_at(b, 2)
                ),
                acc
            ))

# Evaluate progn over a list of expressions (checking safety on all non-final exprs!)
def xan_vc_eval_progn(exprs, env, st, genv, exp_k):
    if (exprs is None):
        return cons(None, "Empty progn")
    elif (tail(exprs) is None):
        return xan_vc_eval(head(exprs), env, st, genv, exp_k)
    else:
        return xan_let_ok(
            (er(xan_vc_eval(head(exprs), env, st, genv, None)))(),
            xan_vc_eval_progn_rest(tail(exprs), env, er, genv, exp_k, None)
        )

# Continue evaluating remaining progn expressions across each branch produced by an earlier side expression.
def xan_vc_eval_progn_rest(exprs, env, brs, genv, exp_k, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        return xan_let_ok(
            (er(xan_vc_eval_progn(exprs, env, al_at(head(brs), 2), genv, exp_k)))(),
            xan_vc_eval_progn_rest(exprs, env, tail(brs), genv, exp_k, xan_rev_append(er, acc))
        )

# Symbolically evaluate a body expression sequence across every bound (env . state) pair.
def xan_vc_eval_over_ests(body, ests, genv, exp_k, acc):
    if (ests is None):
        return cons(True, reverse(acc))
    else:
        es = head(ests)
        return xan_let_ok(
            (er(xan_vc_eval_progn(body, head(es), tail(es), genv, exp_k)))(),
            xan_vc_eval_over_ests(body, tail(ests), genv, exp_k, xan_rev_append(er, acc))
        )

# Check constant value of an integer var-id from its term/hyps (for constant divisor/mul detection)
def xan_vc_known_const(vid, hyps_le):
    return xan_vc_known_const_loop(vid, hyps_le, None, None)

# Scan unit bounds in linear hypotheses to detect when an integer variable is pinned to an exact constant.
def xan_vc_known_const_loop(vid, hyps, lo, hi):
    if (hyps is None):
        if ((not (lo is None)) and (not (hi is None)) and al_num_eq(lo, hi)):
            return lo
        else:
            return None
    else:
        l = head(hyps)
        cs = tail(l)
        if (pairp(cs) and (tail(cs) is None) and al_num_eq(head(head(cs)), vid)):
            s = tail(head(cs))
            k = head(l)
            if al_num_eq(s, -1):
                return xan_vc_known_const_loop(vid, tail(hyps), (k if ((lo is None) or (k > lo)) else lo), hi)
            elif al_num_eq(s, 1):
                u = (0 - k)
                return xan_vc_known_const_loop(vid, tail(hyps), lo, (u if ((hi is None) or (u < hi)) else hi))
            else:
                return xan_vc_known_const_loop(vid, tail(hyps), lo, hi)
        else:
            return xan_vc_known_const_loop(vid, tail(hyps), lo, hi)

# Evaluate binary arithmetic op on arg branches
# Compute exact BigInt 2^k for constant fxshl shift multiplication.
def xan_pow2_loop(k, acc):
    if (k <= 0):
        return acc
    else:
        return xan_pow2_loop(al_wrap((k - 1)), (acc * 2))

# Prove every integer-typed argument in a call or constructor fits within its required runtime domain [lo, hi].
def xan_vc_prove_int_args_range(aids, ks, lo, hi, st, desc):
    if (aids is None):
        return cons(True, st)
    else:
        aid = head(aids)
        k = head(ks)
        if al_eq(k, sym("int")):
            return xan_let_ok(
                (r(xan_vc_prove_range(st, aid, lo, hi, desc)))(),
                xan_vc_prove_int_args_range(tail(aids), tail(ks), lo, hi, r, desc)
            )
        else:
            return xan_vc_prove_int_args_range(tail(aids), tail(ks), lo, hi, st, desc)

# Discharge the i64 range of int and (? i64) boundary args: prove it for validated actuals; assume it for unvalidated
# int args where the boundary has a runtime guard (gs flag); reject unvalidated values at (? i64) boundaries.
def xan_vc_guard_int_args(aids, aks, ks, gs, lo, hi, st, desc):
    if (aids is None):
        return cons(True, st)
    else:
        aid = head(aids)
        ak = head(aks)
        k = head(ks)
        g = head(gs)
        if al_truthy(xan_kind_opt_or_union_has_int_p(k)):
            if al_eq(ak, sym("int")):
                return xan_let_ok(
                    (r(xan_vc_prove_range(st, aid, lo, hi, desc)))(),
                    xan_vc_guard_int_args(tail(aids), tail(aks), tail(ks), tail(gs), lo, hi, r, desc)
                )
            elif al_truthy(xan_utd_p(ak)):
                return cons(None, ("Unvalidated value cannot cross " + str(k) + " boundary in " + desc))
            else:
                return xan_vc_guard_int_args(tail(aids), tail(aks), tail(ks), tail(gs), lo, hi, st, desc)
        elif (not al_eq(k, sym("int"))):
            return xan_vc_guard_int_args(tail(aids), tail(aks), tail(ks), tail(gs), lo, hi, st, desc)
        elif al_truthy(xan_utd_int_p(ak)):
            return xan_vc_guard_int_args(tail(aids), tail(aks), tail(ks), tail(gs), lo, hi, (xan_st_assume_range(st, aid, lo, hi) if (al_truthy(g) and (xan_st_mode(st) is None)) else st), desc)
        else:
            return xan_let_ok(
                (r(xan_vc_prove_range(st, aid, lo, hi, desc)))(),
                xan_vc_guard_int_args(tail(aids), tail(aks), tail(ks), tail(gs), lo, hi, r, desc)
            )

# Allocate a fresh int term named nm constrained equal to linear form x, returning (term-id . state).
# local
def xan_st_fresh_int_eq(st, nm, x):
    ar = xan_st_alloc_fresh(st, [sym("var"), nm, sym("int")])
    rid = head(ar)
    return cons(rid, xan_st_add_eq_int(tail(ar), xan_lin_sub(xan_lin_var(rid), x)))

# Result term of an exact-integer arithmetic op on validated operands a, v2: Ok (term-id . state) after proving any
# nonzero divisor, or an error for a non-constant fxshl count or an unsupported op. Fixnum range checks are the caller's.
# local
def xan_vc_arith_int_term(op, a, v2, st):
    if (al_eq(op, sym("+")) or al_eq(op, sym("fx+"))):
        return cons(True, xan_st_fresh_int_eq(st, "__add", xan_lin_add(xan_lin_var(a), xan_lin_var(v2))))
    elif (al_eq(op, sym("-")) or al_eq(op, sym("fx-"))):
        return cons(True, xan_st_fresh_int_eq(st, "__sub", xan_lin_diff(a, v2)))
    elif (al_eq(op, sym("*")) or al_eq(op, sym("fx*"))):
        ca = xan_vc_known_const(a, al_at(st, 3))
        cb = xan_vc_known_const(v2, al_at(st, 3))
        return cons(
            True,
            (xan_st_fresh_int_eq(st, "__mulc", xan_lin_var_c(v2, ca)) if (not (ca is None)) else (xan_st_fresh_int_eq(st, "__mulc", xan_lin_var_c(a, cb)) if (not (cb is None)) else xan_st_alloc_cached(st, ("mul:" + str(a) + ":" + str(v2)), [sym("mul"), a, v2])))
        )
    elif (al_eq(op, sym("/")) or
        al_eq(op, sym("mod")) or
        al_eq(op, sym("fx/")) or
        al_eq(op, sym("fxmod"))):
        return xan_let_ok(
            (s1(xan_vc_prove_nz(st, v2, (str(op) + " divisor != 0"))))(),
            (
                lambda cd, is_div:
                    cons(
                        True,
                        (
                            (
                                lambda qr:
                                    (
                                        qr
                                        if al_truthy(is_div)
                                        else xan_st_alloc_cached(tail(qr), ("fmodc:" + str(a) + ":" + str(cd)), [sym("fmod-c"), a, cd])
                                    )
                            )(xan_st_alloc_cached(s1, ("fdivc:" + str(a) + ":" + str(cd)), [sym("fdiv-c"), a, cd]))
                            if ((not (cd is None)) and (not al_num_eq(cd, 0)))
                            else (
                                lambda qr:
                                    (
                                        lambda qid:
                                            (
                                                lambda rr:
                                                    (
                                                        lambda pr:
                                                            cons((qid if al_truthy(is_div) else head(rr)), tail(pr))
                                                    )(xan_st_alloc_cached(tail(rr), ("mul:" + str(qid) + ":" + str(v2)), [sym("mul"), qid, v2]))
                                            )(xan_st_alloc_cached(tail(qr), ("fmod:" + str(a) + ":" + str(v2)), [sym("fmod"), a, v2]))
                                    )(head(qr))
                            )(xan_st_alloc_cached(s1, ("fdiv:" + str(a) + ":" + str(v2)), [sym("fdiv"), a, v2]))
                        )
                    )
            )(xan_vc_known_const(v2, al_at(s1, 3)), (al_eq(op, sym("/")) or al_eq(op, sym("fx/"))))
        )
    elif al_eq(op, sym("fxshl")):
        ck = xan_vc_known_const(v2, al_at(st, 3))
        if ((ck is None) or (ck < 0) or (ck > 60)):
            return cons(None, "fxshl requires provably constant shift count in 0..60")
        else:
            return cons(True, xan_st_fresh_int_eq(st, "__fxshl", xan_lin_var_c(a, xan_pow2_loop(ck, 1))))
    else:
        return cons(None, ("Unsupported arithmetic op: " + str(op)))

# Symbolically evaluate exact and fixnum arithmetic (+, -, *, /, mod, fx*, fxshl), generating overflow and div!=0 VCs.
def xan_vc_eval_arith_op(op, is_fx, brs, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        ids = al_at(b, 0)
        ks = al_at(b, 1)
        st0 = al_at(b, 2)
        a = nth(0, ids)
        v2 = nth(1, ids)
        ka = nth(0, ks)
        kb = nth(1, ks)
        rk = xan_arith_result_kind(ka, kb, is_fx)
        if (rk is None):
            return cons(
                None,
                ("Arithmetic op '" + str(op) + "' requires int operands, got " + str(ka) + " and " + str(kb))
            )
        else:
            return xan_let_ok(
                (st(
                    (xan_let_ok(
                        (r1(xan_vc_prove_range(st0, a, xan_fx_min(), xan_fx_max(), (str(op) + " lhs fixnum"))))(),
                        xan_vc_prove_range(r1, v2, xan_fx_min(), xan_fx_max(), (str(op) + " rhs fixnum"))
                    ) if al_truthy(is_fx) else (xan_st_event(st0, (sym("num2i") if al_eq(op, sym("mod")) else (sym("num2d") if al_eq(op, sym("/")) else sym("num2"))), [a, v2]) if al_truthy(xan_utd_p(rk)) else (xan_st_event(st0, sym("int"), [a]) if al_truthy(xan_utd_p(ka)) else (xan_st_event(st0, sym("int"), [v2]) if al_truthy(xan_utd_p(kb)) else cons(True, st0)))))
                ))(),
                (xan_let_ok(
                    (s1(
                        (
                            xan_vc_prove_nz(st, v2, (str(op) + " divisor != 0"))
                            if (al_eq(op, sym("/")) or al_eq(op, sym("mod")))
                            else cons(True, st)
                        )
                    ))(),
                    (
                        lambda ar:
                            (
                                lambda s2:
                                    xan_vc_eval_arith_op(op, is_fx, tail(brs), cons([head(ar), rk, s2], acc))
                            )(xan_st_add_ev_fact(tail(ar), sym("deriv"), [head(ar), a, v2]))
                    )(xan_st_alloc_cached(s1, ("utdarith:" + str(op) + ":" + str(a) + ":" + str(v2)), [sym("var"), "__utd_arith", sym("int")]))
                ) if al_truthy(xan_utd_p(rk)) else xan_let_ok(
                    (rp(xan_vc_arith_int_term(op, a, v2, st)))(),
                    (
                        lambda rid, s1:
                            xan_let_ok(
                                (sr1(
                                    (
                                        xan_vc_prove_range(s1, rid, xan_fx_min(), xan_fx_max(), (str(op) + " result fixnum"))
                                        if (al_truthy(is_fx) or al_eq(op, sym("fxshl")))
                                        else cons(True, s1)
                                    )
                                ))(),
                                xan_vc_eval_arith_op(op, is_fx, tail(brs), cons([rid, rk, sr1], acc))
                            )
                    )(head(rp), tail(rp))
                ))
            )

# Evaluate typed vector operations with FULL runtime bounds, cap & domain safety VCs
# Return the runtime maximum allocation length cap for a typed vector kind.
def xan_vc_vec_cap_for(vt):
    __xar_case_k = vt
    if al_equal(__xar_case_k, sym("i64vec")):
        return xan_i64vec_cap()
    elif al_equal(__xar_case_k, sym("i32vec")):
        return xan_i32vec_cap()
    elif al_equal(__xar_case_k, sym("u8vec")):
        return xan_u8vec_cap()
    elif al_equal(__xar_case_k, sym("f32vec")):
        return xan_f32vec_cap()
    elif al_equal(__xar_case_k, sym("f64vec")):
        return xan_i64vec_cap()
    else:
        return 0

# Prove a vector element value fits within the domain of i64-vec, i32-vec, u8-vec, or f32-vec.
def xan_vc_prove_vec_elem_range(st, vt, val_id, val_k):
    if al_eq(vt, sym("i64vec")):
        if (not al_eq(val_k, sym("int"))):
            return cons(None, "i64-vec element must be int")
        else:
            return xan_vc_prove_range(st, val_id, xan_i64_raw_min(), xan_i64_raw_max(), "i64-vec element i64")
    elif al_eq(vt, sym("i32vec")):
        if (not al_eq(val_k, sym("int"))):
            return cons(None, "i32-vec element must be int")
        else:
            return xan_vc_prove_range(st, val_id, xan_i32_min(), xan_i32_max(), "i32-vec element i32")
    elif al_eq(vt, sym("u8vec")):
        if (not al_eq(val_k, sym("int"))):
            return cons(None, "u8-vec element must be int")
        else:
            return xan_vc_prove_range(st, val_id, 0, 255, "u8-vec element u8")
    elif al_eq(vt, sym("f32vec")):
        if (al_eq(val_k, sym("float")) or al_eq(val_k, sym("int"))):
            return cons(True, st)
        else:
            return cons(None, "f32-vec element must be float or int")
    else:
        return cons(None, "unknown vector type")

# Return the symbolic element kind ('float for f32-vec, 'int for integer vectors).
def xan_vc_vec_elem_kind(vt):
    if al_eq(vt, sym("f32vec")):
        return sym("float")
    else:
        return sym("int")

# Return true if every kind in a non-empty list is equal to the first element's kind.
def xan_all_kinds_equal_loop(k0, ks):
    if (ks is None):
        return True
    elif al_equal(k0, head(ks)):
        return xan_all_kinds_equal_loop(k0, tail(ks))
    else:
        return None

# Return true if a non-empty tuple element-kind list is homogeneous.
def xan_all_kinds_equal_p(ks):
    return (xan_all_kinds_equal_loop(head(ks), tail(ks)) if pairp(ks) else None)

# Length branch (vec len-id 'int st) of a vector/str/list operand, first pinning a tuple operand's fixed length.
# local
def xan_vc_len_br(st, vid, k):
    lr = xan_st_vlen((xan_st_assume_tuple_len(st, vid, k) if al_truthy(xan_tuple_kind_p(k)) else st), vid)
    return [head(lr), sym("int"), tail(lr)]

# Length-style vector ops (*-vec-len, vec-len, len, length): type-check the operand and return its length branch.
def xan_vc_vec_op_len_br(op, ids, ks, st, nargs):
    if (al_eq(op, sym("i64-vec-len")) or
        al_eq(op, sym("i32-vec-len")) or
        al_eq(op, sym("u8-vec-len")) or
        al_eq(op, sym("f32-vec-len"))):
        want = (lambda __xar_k: (sym("i64vec") if al_equal(__xar_k, sym("i64-vec-len")) else (sym("i32vec") if al_equal(__xar_k, sym("i32-vec-len")) else (sym("u8vec") if al_equal(__xar_k, sym("u8-vec-len")) else sym("f32vec")))))(op)
        if (not (al_num_eq(nargs, 1) and al_eq(nth(0, ks), want))):
            return cons(None, (str(op) + " requires 1 arg of type " + str(want)))
        else:
            return cons(True, xan_vc_len_br(st, nth(0, ids), want))
    elif al_eq(op, sym("vec-len")):
        if (not al_num_eq(nargs, 1)):
            return cons(None, "vec-len requires 1 arg")
        else:
            k0 = nth(0, ks)
            v0 = nth(0, ids)
            if (al_truthy(xan_tuple_kind_p(k0)) or al_truthy(xan_vec_kind_p(k0))):
                return cons(True, xan_vc_len_br(st, v0, k0))
            else:
                return xan_err_cat("vec-len unsupported on type ", str(k0))
    elif al_eq(op, sym("len")):
        if (not al_num_eq(nargs, 1)):
            return cons(None, "len requires 1 arg")
        else:
            k0 = nth(0, ks)
            v0 = nth(0, ids)
            if (al_truthy(xan_tuple_kind_p(k0)) or
                al_eq(k0, sym("i64vec")) or
                al_eq(k0, sym("i32vec")) or
                al_eq(k0, sym("u8vec")) or
                al_eq(k0, sym("f32vec")) or
                al_eq(k0, sym("f64vec")) or
                al_eq(k0, sym("str")) or
                al_truthy(xan_vec_kind_p(k0)) or
                al_truthy(xan_list_kind_p(k0))):
                return cons(True, xan_vc_len_br(st, v0, k0))
            else:
                return xan_err_cat("len unsupported on type ", str(k0))
    elif al_eq(op, sym("length")):
        if (not al_num_eq(nargs, 1)):
            return cons(None, "length requires 1 arg")
        else:
            k0 = nth(0, ks)
            v0 = nth(0, ids)
            if (al_truthy(xan_tuple_kind_p(k0)) or
                al_eq(k0, sym("str")) or
                al_truthy(xan_vec_kind_p(k0)) or
                al_truthy(xan_list_kind_p(k0))):
                return cons(True, xan_vc_len_br(st, v0, k0))
            else:
                return cons(None, ("length unsupported on typed vector/type " + str(k0) + " (use len)"))
    else:
        return xan_err_cat("Unsupported vector op: ", str(op))

# vec-ref branch: constant-index or homogeneous tuple indexing and bounds-checked (vec T) indexing.
def xan_vc_vec_op_ref_br(op, ids, ks, st, nargs):
    if al_eq(op, sym("vec-ref")):
        if (not al_num_eq(nargs, 2)):
            return cons(None, "vec-ref requires 2 args")
        else:
            k0 = nth(0, ks)
            k1 = nth(1, ks)
            v_id = nth(0, ids)
            i_id = nth(1, ids)
            if (not al_eq(k1, sym("int"))):
                return cons(None, ("vec-ref requires int index, got " + str(k1)))
            elif al_truthy(xan_tuple_kind_p(k0)):
                elem_ks = tail(k0)
                tn = xan_proper_list_len(elem_ks)
                s1 = xan_st_assume_tuple_len(st, v_id, k0)
                lr = xan_st_vlen(s1, v_id)
                lid = head(lr)
                s1b = tail(lr)
                c = xan_vc_known_const(i_id, al_at(s1b, 3))
                if (not (c is None)):
                    if ((c < 0) or (c >= tn)):
                        return cons(None, ("vec-ref tuple index " + str(c) + " out of bounds for tuple of length " + str(tn)))
                    else:
                        return xan_let_ok(
                            (r2(xan_vc_prove_index(s1b, i_id, lid, "vec-ref tuple")))(),
                            (
                                lambda ek:
                                    (
                                        lambda vd:
                                            (
                                                cons(True, [nth(c, al_at(vd, 2)), ek, r2])
                                                if (al_eq(al_at(vd, 0), sym("app")) and
                                                    al_eq(al_at(vd, 1), sym("tuple")) and
                                                    (c < xan_proper_list_len(al_at(vd, 2))))
                                                else (
                                                    lambda ar:
                                                        cons(True, [head(ar), xan_utd_kind(ek), tail(ar)])
                                                )(xan_st_app(r2, ("tup-ref:" + str(c)), cons(sym("tup-ref"), c), [v_id], ek))
                                            )
                                    )((al_at(r2, 1)).get(v_id))
                            )(nth(c, elem_ks))
                        )
                elif (not al_truthy(xan_all_kinds_equal_p(elem_ks))):
                    return cons(None, "vec-ref on heterogeneous tuple requires a provably constant index")
                else:
                    return xan_let_ok(
                        (r2(xan_vc_prove_index(s1b, i_id, lid, "vec-ref tuple")))(),
                        (
                            lambda ek:
                                (
                                    lambda ar:
                                        cons(True, [head(ar), xan_utd_kind(ek), tail(ar)])
                                )(xan_st_app(r2, "vref:tuple", cons(sym("vref"), sym("tuple")), [v_id, i_id], ek))
                        )(head(elem_ks))
                    )
            elif (pairp(k0) and al_eq(head(k0), sym("vec"))):
                ek = tail(k0)
                lr = xan_st_vlen(st, v_id)
                lid = head(lr)
                s1 = tail(lr)
                return xan_let_ok(
                    (r2(xan_vc_prove_index(s1, i_id, lid, "vec-ref")))(),
                    (
                        lambda ar:
                            cons(True, [head(ar), xan_utd_kind(ek), tail(ar)])
                    )(xan_st_app(r2, "vref:vec", cons(sym("vref"), sym("vec")), [v_id, i_id], ek))
                )
            else:
                return cons(None, ("vec-ref requires tuple or parameterized (vec T), got " + str(k0)))
    else:
        return xan_err_cat("Unsupported vector op: ", str(op))

# Typed vector constructors and accessors (*-vec-make, *-vec-ref, *-vec-set) with cap, bounds and domain VCs.
def xan_vc_vec_op_typed_br(op, ids, ks, st, nargs):
    if (al_eq(op, sym("i64-vec-make")) or
        al_eq(op, sym("i32-vec-make")) or
        al_eq(op, sym("u8-vec-make")) or
        al_eq(op, sym("f32-vec-make"))):
        if (not al_num_eq(nargs, 2)):
            return xan_err_cat(str(op), " requires 2 args")
        else:
            vt = (lambda __xar_k: (sym("i64vec") if al_equal(__xar_k, sym("i64-vec-make")) else (sym("i32vec") if al_equal(__xar_k, sym("i32-vec-make")) else (sym("u8vec") if al_equal(__xar_k, sym("u8-vec-make")) else sym("f32vec")))))(op)
            n_id = nth(0, ids)
            v_id = nth(1, ids)
            if (not al_eq(nth(0, ks), sym("int"))):
                return xan_err_cat(str(op), " size must be int")
            else:
                return xan_let_ok(
                    (r1(xan_vc_prove_range(st, n_id, 0, xan_vc_vec_cap_for(vt), (str(op) + " length cap"))))(r2(xan_vc_prove_vec_elem_range(r1, vt, v_id, nth(1, ks)))),
                    (
                        lambda ar:
                            (
                                lambda vid:
                                    (
                                        lambda lr:
                                            (
                                                lambda s3:
                                                    cons(True, [vid, vt, s3])
                                            )(xan_st_add_eq_int(tail(lr), xan_lin_sub(xan_lin_var(head(lr)), xan_lin_var(n_id))))
                                    )(xan_st_vlen(tail(ar), vid))
                            )(head(ar))
                    )(xan_st_app(r2, ("vmake:" + str(vt)), cons(sym("vmake"), vt), [n_id, v_id], vt))
                )
    elif (al_eq(op, sym("i64-vec-ref")) or
        al_eq(op, sym("i32-vec-ref")) or
        al_eq(op, sym("u8-vec-ref")) or
        al_eq(op, sym("f32-vec-ref"))):
        if (not al_num_eq(nargs, 2)):
            return xan_err_cat(str(op), " requires 2 args")
        else:
            vt = (lambda __xar_k: (sym("i64vec") if al_equal(__xar_k, sym("i64-vec-ref")) else (sym("i32vec") if al_equal(__xar_k, sym("i32-vec-ref")) else (sym("u8vec") if al_equal(__xar_k, sym("u8-vec-ref")) else sym("f32vec")))))(op)
            v_id = nth(0, ids)
            i_id = nth(1, ids)
            if (not (al_eq(nth(0, ks), vt) and al_eq(nth(1, ks), sym("int")))):
                return xan_err_cat(str(op), " type mismatch")
            else:
                lr = xan_st_vlen(st, v_id)
                lid = head(lr)
                s1 = tail(lr)
                return xan_let_ok(
                    (r2(xan_vc_prove_index(s1, i_id, lid, str(op))))(),
                    (
                        lambda ek:
                            (
                                lambda ar:
                                    (
                                        lambda rid:
                                            (
                                                lambda s2:
                                                    (
                                                        lambda s3:
                                                            cons(True, [rid, ek, s3])
                                                    )((xan_st_add_le(xan_st_add_le(s2, xan_lin_var_c(rid, -1)), xan_lin_add(xan_lin_var(rid), xan_lin_const(-255))) if al_eq(vt, sym("u8vec")) else (xan_st_add_le(xan_st_add_le(s2, xan_lin_add(xan_lin_var_c(rid, -1), xan_lin_const(xan_i32_min()))), xan_lin_add(xan_lin_var(rid), xan_lin_const((0 - xan_i32_max())))) if al_eq(vt, sym("i32vec")) else (xan_st_assume_range(s2, rid, xan_i64_raw_min(), xan_i64_raw_max()) if al_eq(vt, sym("i64vec")) else s2))))
                                            )(tail(ar))
                                    )(head(ar))
                            )(xan_st_app(r2, ("vref:" + str(vt)), cons(sym("vref"), vt), [v_id, i_id], ek))
                    )(xan_vc_vec_elem_kind(vt))
                )
    elif (al_eq(op, sym("i64-vec-set")) or
        al_eq(op, sym("i32-vec-set")) or
        al_eq(op, sym("u8-vec-set")) or
        al_eq(op, sym("f32-vec-set"))):
        if (not al_num_eq(nargs, 3)):
            return xan_err_cat(str(op), " requires 3 args")
        else:
            vt = (lambda __xar_k: (sym("i64vec") if al_equal(__xar_k, sym("i64-vec-set")) else (sym("i32vec") if al_equal(__xar_k, sym("i32-vec-set")) else (sym("u8vec") if al_equal(__xar_k, sym("u8-vec-set")) else sym("f32vec")))))(op)
            v_id = nth(0, ids)
            i_id = nth(1, ids)
            x_id = nth(2, ids)
            if (not (al_eq(nth(0, ks), vt) and al_eq(nth(1, ks), sym("int")))):
                return xan_err_cat(str(op), " type mismatch")
            else:
                lr = xan_st_vlen(st, v_id)
                lid = head(lr)
                s1 = tail(lr)
                return xan_let_ok(
                    (r2(xan_vc_prove_index(s1, i_id, lid, str(op))))(r3(xan_vc_prove_vec_elem_range(r2, vt, x_id, nth(2, ks)))),
                    (
                        lambda ar:
                            (
                                lambda nid:
                                    (
                                        lambda nlr:
                                            (
                                                lambda s4:
                                                    cons(True, [nid, vt, s4])
                                            )(xan_st_add_eq_int(tail(nlr), xan_lin_sub(xan_lin_var(head(nlr)), xan_lin_var(lid))))
                                    )(xan_st_vlen(tail(ar), nid))
                            )(head(ar))
                    )(xan_st_app(r3, ("vset:" + str(vt)), cons(sym("vset"), vt), [v_id, i_id, x_id], vt))
                )
    else:
        return xan_err_cat("Unsupported vector op: ", str(op))

# Typed vector arithmetic and scans (add/dot, f32 scale, u8 find, *-vec-sum) with length and range facts.
def xan_vc_vec_op_arith_br(op, ids, ks, st, nargs):
    if (al_eq(op, sym("i32-vec-add")) or
        al_eq(op, sym("f32-vec-add")) or
        al_eq(op, sym("i32-vec-dot"))):
        if (not al_num_eq(nargs, 2)):
            return xan_err_cat(str(op), " requires 2 args")
        else:
            vt = (sym("f32vec") if al_eq(op, sym("f32-vec-add")) else sym("i32vec"))
            a_id = nth(0, ids)
            b_id = nth(1, ids)
            if (not (al_eq(nth(0, ks), vt) and al_eq(nth(1, ks), vt))):
                return xan_err_cat(str(op), " type mismatch")
            else:
                la = xan_st_vlen(st, a_id)
                lb = xan_st_vlen(tail(la), b_id)
                return xan_let_ok(
                    (er(xan_vc_prove_int_eq(tail(lb), head(la), head(lb), (str(op) + " equal lengths"))))(),
                    (
                        (
                            lambda ar:
                                cons(True, [head(ar), sym("int"), tail(ar)])
                        )(xan_st_app(er, "i32dot", sym("i32dot"), [a_id, b_id], sym("int")))
                        if al_eq(op, sym("i32-vec-dot"))
                        else (
                            lambda ar:
                                (
                                    lambda nid:
                                        (
                                            lambda nlr:
                                                (
                                                    lambda s3:
                                                        cons(True, [nid, vt, s3])
                                                )(xan_st_add_eq_int(tail(nlr), xan_lin_sub(xan_lin_var(head(nlr)), xan_lin_var(head(la)))))
                                        )(xan_st_vlen(tail(ar), nid))
                                )(head(ar))
                        )(xan_st_app(er, ("vadd:" + str(vt)), cons(sym("vadd"), vt), [a_id, b_id], vt))
                    )
                )
    elif al_eq(op, sym("f32-vec-scale")):
        if (not al_num_eq(nargs, 2)):
            return cons(None, "f32-vec-scale requires 2 args")
        else:
            a_id = nth(0, ids)
            k_id = nth(1, ids)
            if (not (al_eq(nth(0, ks), sym("f32vec")) and al_eq(nth(1, ks), sym("float")))):
                return cons(None, "f32-vec-scale type mismatch (expected f32-vec and f64)")
            else:
                la = xan_st_vlen(st, a_id)
                ar = xan_st_app(tail(la), "f32scale", sym("f32scale"), [a_id, k_id], sym("f32vec"))
                nid = head(ar)
                nlr = xan_st_vlen(tail(ar), nid)
                s3 = xan_st_add_eq_int(tail(nlr), xan_lin_sub(xan_lin_var(head(nlr)), xan_lin_var(head(la))))
                return cons(True, [nid, sym("f32vec"), s3])
    elif al_eq(op, sym("u8-vec-find")):
        if (not al_num_eq(nargs, 3)):
            return cons(None, "u8-vec-find requires 3 args")
        else:
            v_id = nth(0, ids)
            b_id = nth(1, ids)
            s_id = nth(2, ids)
            if (not (al_eq(nth(0, ks), sym("u8vec")) and
                al_eq(nth(1, ks), sym("int")) and
                al_eq(nth(2, ks), sym("int")))):
                return cons(None, "u8-vec-find type mismatch")
            else:
                lr = xan_st_vlen(st, v_id)
                lid = head(lr)
                s1 = tail(lr)
                return xan_let_ok(
                    (r1(xan_vc_prove_range(s1, b_id, 0, 255, "u8-vec-find byte")))(
                        r2(xan_vc_prove_le(r1, xan_lin_var_c(s_id, -1), "u8-vec-find start >= 0")),
                        r3(xan_vc_prove_le(r2, xan_lin_diff(s_id, lid), "u8-vec-find start <= len"))
                    ),
                    (
                        lambda ar:
                            (
                                lambda rid:
                                    (
                                        lambda s4:
                                            (lambda s5: cons(True, [rid, sym("int"), s5]))(xan_st_add_le(s4, xan_lin_lt(rid, lid)))
                                    )(xan_st_add_le(tail(ar), xan_lin_add(xan_lin_var_c(rid, -1), xan_lin_const(-1))))
                            )(head(ar))
                    )(xan_st_app(r3, "u8find", sym("u8find"), [v_id, b_id, s_id], sym("int")))
                )
    elif (al_eq(op, sym("i64-vec-sum")) or al_eq(op, sym("i32-vec-sum")) or al_eq(op, sym("u8-vec-sum"))):
        want = (lambda __xar_k: (sym("i64vec") if al_equal(__xar_k, sym("i64-vec-sum")) else (sym("i32vec") if al_equal(__xar_k, sym("i32-vec-sum")) else sym("u8vec"))))(op)
        if (not (al_num_eq(nargs, 1) and al_eq(nth(0, ks), want))):
            return cons(None, (str(op) + " requires 1 arg of type " + str(want)))
        else:
            vid = nth(0, ids)
            lr = xan_st_vlen(st, vid)
            lid = head(lr)
            ar = xan_st_app(tail(lr), ("vsum:" + str(want)), cons(sym("vsum"), want), [vid], sym("int"))
            rid = head(ar)
            s0 = tail(ar)
            s1 = (xan_st_add_le(xan_st_add_le(s0, xan_lin_var_c(rid, -1)), xan_lin_sub(xan_lin_var(rid), xan_lin_var_c(lid, 255))) if al_eq(op, sym("u8-vec-sum")) else (xan_st_add_le(xan_st_add_le(s0, xan_lin_add(xan_lin_var_c(lid, xan_i32_min()), xan_lin_var_c(rid, -1))), xan_lin_sub(xan_lin_var(rid), xan_lin_var_c(lid, xan_i32_max()))) if al_eq(op, sym("i32-vec-sum")) else xan_st_add_le(xan_st_add_le(s0, xan_lin_add(xan_lin_var_c(lid, xan_i64_raw_min()), xan_lin_var_c(rid, -1))), xan_lin_sub(xan_lin_var(rid), xan_lin_var_c(lid, xan_i64_raw_max())))))
            return cons(True, [rid, sym("int"), s1])
    else:
        return xan_err_cat("Unsupported vector op: ", str(op))

# Route one vector-op branch to its group evaluator, returning (cons t branch) or a (cons nil msg) rejection.
def xan_vc_vec_op_br(op, ids, ks, st, nargs):
    if (al_eq(op, sym("i64-vec-len")) or
        al_eq(op, sym("i32-vec-len")) or
        al_eq(op, sym("u8-vec-len")) or
        al_eq(op, sym("f32-vec-len")) or
        al_eq(op, sym("vec-len")) or
        al_eq(op, sym("len")) or
        al_eq(op, sym("length"))):
        return xan_vc_vec_op_len_br(op, ids, ks, st, nargs)
    elif al_eq(op, sym("vec-ref")):
        return xan_vc_vec_op_ref_br(op, ids, ks, st, nargs)
    elif (al_eq(op, sym("i64-vec-make")) or
        al_eq(op, sym("i32-vec-make")) or
        al_eq(op, sym("u8-vec-make")) or
        al_eq(op, sym("f32-vec-make")) or
        al_eq(op, sym("i64-vec-ref")) or
        al_eq(op, sym("i32-vec-ref")) or
        al_eq(op, sym("u8-vec-ref")) or
        al_eq(op, sym("f32-vec-ref")) or
        al_eq(op, sym("i64-vec-set")) or
        al_eq(op, sym("i32-vec-set")) or
        al_eq(op, sym("u8-vec-set")) or
        al_eq(op, sym("f32-vec-set"))):
        return xan_vc_vec_op_typed_br(op, ids, ks, st, nargs)
    else:
        return xan_vc_vec_op_arith_br(op, ids, ks, st, nargs)

# Symbolically evaluate typed vector ops, tuple vec-len/vec-ref, and len/length, discharging bounds, cap, and domain VCs.
def xan_vc_eval_vec_op(op, brs, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        ids = al_at(b, 0)
        return xan_let_ok(
            (br(xan_vc_vec_op_br(op, ids, al_at(b, 1), al_at(b, 2), xan_proper_list_len(ids))))(),
            xan_vc_eval_vec_op(op, tail(brs), cons(br, acc))
        )

# Shared result of the *-get-or / list-head-or lookups: prove an int default fix61 where the element kind ek may
# hold an int, then return the lookup branch, whose value is unvalidated (stored values are never checked against T).
# local
def xan_vc_get_or_br(op, app_op, ids, dflt_id, dk, ek, st):
    return xan_let_ok(
        (s1(
            (
                xan_vc_prove_range(st, dflt_id, xan_fx_min(), xan_fx_max(), (str(op) + " default fix61"))
                if (al_eq(dk, sym("int")) and
                    (al_eq(ek, sym("int")) or al_truthy(xan_kind_opt_or_union_has_int_p(ek))))
                else cons(True, st)
            )
        ))(),
        (
            lambda ar:
                cons(True, [head(ar), xan_utd_kind(ek), tail(ar)])
        )(xan_st_app(s1, str(app_op), app_op, ids, ek))
    )

# Symbolically evaluate safe stdlib helpers (map-get-or, get-or, vec-get-or, pvec-get-or, list-head-or, try-parse-lisp),
# checking argument types and fix61 defaults; element results are opaque terms of unvalidated (utd) kind.
def xan_vc_eval_safe_stdlib(op, brs, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        ids = al_at(b, 0)
        ks = al_at(b, 1)
        st = al_at(b, 2)
        nargs = xan_proper_list_len(ids)
        if (al_eq(op, sym("map-get-or")) or al_eq(op, sym("get-or"))):
            if (not al_num_eq(nargs, 3)):
                return xan_err_cat(str(op), " requires 3 args")
            else:
                mk = nth(0, ks)
                kk = nth(1, ks)
                dk = nth(2, ks)
                if (not (pairp(mk) and al_eq(head(mk), sym("map")) and pairp(tail(mk)))):
                    return xan_err_cat(str(op), " requires parameterized (map K V) container")
                elif (not (al_truthy(xan_kind_compat_p(kk, head(tail(mk)))) and
                    al_truthy(xan_kind_compat_p(dk, tail(tail(mk)))))):
                    return xan_err_cat(str(op), " key/default type mismatch")
                else:
                    return xan_let_ok(
                        (br(xan_vc_get_or_br(op, sym("map-get-or"), ids, nth(2, ids), dk, tail(tail(mk)), st)))(),
                        xan_vc_eval_safe_stdlib(op, tail(brs), cons(br, acc))
                    )
        elif (al_eq(op, sym("vec-get-or")) or al_eq(op, sym("pvec-get-or"))):
            if (not al_num_eq(nargs, 3)):
                return xan_err_cat(str(op), " requires 3 args")
            else:
                tag = (sym("vec") if al_eq(op, sym("vec-get-or")) else sym("pvec"))
                vk = nth(0, ks)
                ik = nth(1, ks)
                dk = nth(2, ks)
                if (not (pairp(vk) and al_eq(head(vk), tag) and al_eq(ik, sym("int")))):
                    return cons(None, (str(op) + " requires parameterized (" + str(tag) + " T) and i64 index"))
                elif (not al_truthy(xan_kind_compat_p(dk, tail(vk)))):
                    return xan_err_cat(str(op), " default type mismatch")
                else:
                    return xan_let_ok(
                        (br(xan_vc_get_or_br(op, op, ids, nth(2, ids), dk, tail(vk), st)))(),
                        xan_vc_eval_safe_stdlib(op, tail(brs), cons(br, acc))
                    )
        elif al_eq(op, sym("list-head-or")):
            if (not al_num_eq(nargs, 2)):
                return cons(None, "list-head-or requires 2 args")
            else:
                lk = nth(0, ks)
                dk = nth(1, ks)
                if al_eq(lk, sym("empty-list")):
                    return xan_vc_eval_safe_stdlib(op, tail(brs), cons([nth(1, ids), dk, st], acc))
                elif (pairp(lk) and al_eq(head(lk), sym("list"))):
                    ek = tail(lk)
                    if (not al_truthy(xan_kind_compat_p(dk, ek))):
                        return cons(None, "list-head-or default type mismatch")
                    else:
                        return xan_let_ok(
                            (br(xan_vc_get_or_br(op, op, ids, nth(1, ids), dk, ek, st)))(),
                            xan_vc_eval_safe_stdlib(op, tail(brs), cons(br, acc))
                        )
                else:
                    return cons(None, "list-head-or requires parameterized (list T) container")
        elif al_eq(op, sym("try-parse-lisp")):
            if (not (al_num_eq(nargs, 1) and al_eq(nth(0, ks), sym("str")))):
                return cons(None, "try-parse-lisp requires 1 str argument")
            else:
                ar = xan_st_app(st, "try-parse-lisp", sym("try-parse-lisp"), ids, sym("vec"))
                rid = head(ar)
                return xan_vc_eval_safe_stdlib(op, tail(brs), cons([rid, sym("vec"), tail(ar)], acc))
        else:
            return xan_err_cat("Unsupported safe stdlib op: ", str(op))

# Extract (ctor-name . field-ids) if a term ID directly denotes an ADT constructor application.
def xan_vc_ctor_info_of(tid, terms):
    if (not (tid in terms)):
        return None
    else:
        d = terms.get(tid)
        if (al_eq(al_at(d, 0), sym("app")) and
            pairp(al_at(d, 1)) and
            al_eq(head(al_at(d, 1)), sym("ctor"))):
            return cons(tail(al_at(d, 1)), al_at(d, 2))
        else:
            return None

# Search path term-equality hypotheses to find a known ADT constructor bound to a scrutinee term.
def xan_vc_find_bound_ctor_loop(sv, teqs, terms):
    if (teqs is None):
        return None
    else:
        p = head(teqs)
        other = (tail(p) if al_num_eq(head(p), sv) else (head(p) if al_num_eq(tail(p), sv) else None))
        if (other is None):
            return xan_vc_find_bound_ctor_loop(sv, tail(teqs), terms)
        else:
            ci = xan_vc_ctor_info_of(other, terms)
            if (not (ci is None)):
                return ci
            else:
                return xan_vc_find_bound_ctor_loop(sv, tail(teqs), terms)

# Return the known ADT constructor and field IDs for a scrutinee term from its descriptor or path equalities.
def xan_vc_find_bound_ctor(sv, st):
    c0 = xan_vc_ctor_info_of(sv, al_at(st, 1))
    if (not (c0 is None)):
        return c0
    else:
        return xan_vc_find_bound_ctor_loop(sv, al_at(st, 4), al_at(st, 1))

# Is a match pattern catch-all-like (_, else, t, a binding variable, or an (or ...) with such an alternative)?
def xan_pat_wild_like_p(pat, vmap):
    if (al_eq(pat, sym("_")) or al_eq(pat, sym("else")) or al_eq(pat, True)):
        return True
    elif al_eq(pat, sym("__xt18a_end")):
        return None
    elif (symbolp(pat) and (not (pat is None))):
        return al_bool((not ((pat in vmap) and (al_at(vmap.get(pat), 2) is None))))
    elif (pairp(pat) and al_eq(head(pat), sym("or"))):
        return xan_pats_any_wild_like_p(tail(pat), vmap)
    else:
        return None

# Does any pattern in a list look like a catch-all (see xan-pat-wild-like-p)?
def xan_pats_any_wild_like_p(ps, vmap):
    if (not pairp(ps)):
        return None
    elif al_truthy(xan_pat_wild_like_p(head(ps), vmap)):
        return True
    else:
        return xan_pats_any_wild_like_p(tail(ps), vmap)

# Match an arm against scrutinee (sv, sk0) -> (cons t (vec matched-env-sts fallthrough-sts)) | (cons nil err); a utd
# scrutinee matches on its stripped kind, binders stay utd, and catch-all or t/nil arms on it fail closed.
# `trust-inv` tracks whether the scrutinee comes from a validated ADT value so variant field invariants may be assumed.
def xan_vc_match_pat(pat, sv, sk0, env, st, genv, from_or, is_top, trust_inv):
    u = xan_utd_p(sk0)
    sk = xan_strip_utd(sk0)
    if al_truthy(xan_t18a_pat_p(pat)):
        return xan_t18a_vc_match_pat(pat, sv, sk0, env, st, genv, trust_inv)
    elif (al_truthy(u) and
        al_truthy(is_top) and
        pairp(sk) and
        (al_eq(head(sk), sym("data")) or al_eq(head(sk), sym("struct"))) and
        al_truthy(xan_pat_wild_like_p(pat, xan_ge_vmap(genv)))):
        return cons(
            None,
            ("Catch-all match arm on an unvalidated ADT/struct value (payload, element or generic field) is unmodeled; match every constructor explicitly: " + str(sk))
        )
    elif (al_truthy(u) and (al_eq(pat, True) or (pat is None))):
        return cons(None, ("Pattern t/nil on an unvalidated value is unmodeled: " + str(sk)))
    elif (al_truthy(u) and (numberp(pat) or stringp(pat))):
        return cons(
            None,
            ("Literal pattern on an unvalidated value (payload, element or generic field) is unmodeled: " + str(sk))
        )
    elif al_eq(pat, sym("_")):
        return cons(True, [[cons(env, st)], None])
    elif al_truthy(xan_name_sym_p(pat)):
        vmap = xan_ge_vmap(genv)
        if ((pat in vmap) and (al_at(vmap.get(pat), 2) is None)):
            if (not (pairp(sk) and al_eq(head(sk), sym("data")) and al_eq(head(tail(sk)), al_at(vmap.get(pat), 0)))):
                return cons(None, ("ADT pattern '" + str(pat) + "' does not match scrutinee type " + str(sk)))
            else:
                bc = xan_vc_find_bound_ctor(sv, st)
                if (not (bc is None)):
                    if al_eq(head(bc), pat):
                        return cons(True, [[cons(env, st)], None])
                    else:
                        return cons(True, [None, [st]])
                else:
                    cr = xan_st_app(st, ("ctor:" + str(pat)), cons(sym("ctor"), pat), None, sk)
                    cid = head(cr)
                    s1 = tail(cr)
                    m_st = xan_st_add_teq(s1, sv, cid)
                    f_st = xan_st_add_tne(s1, sv, cid)
                    return xan_let_ok(
                        (mp(xan_vc_prune_states([m_st], None)))(fp(xan_vc_prune_states([f_st], None))),
                        cons(True, [xan_vc_tag_env(env, mp, None), fp])
                    )
        else:
            return cons(True, [[cons(map_put(env, pat, cons(sv, sk0)), st)], None])
    elif al_eq(pat, True):
        if al_eq(sk, sym("bool")):
            return xan_let_ok(
                (mp(xan_vc_prune_states([xan_st_add_teq(st, sv, xan_st_true_id())], None)))(fp(xan_vc_prune_states([xan_st_add_tne(st, sv, xan_st_true_id())], None))),
                cons(True, [xan_vc_tag_env(env, mp, None), fp])
            )
        elif (al_truthy(is_top) and (not al_truthy(from_or)) and pairp(sk) and al_eq(head(sk), sym("data"))):
            return cons(True, [[cons(env, st)], None])
        else:
            return xan_err_cat("Pattern 't' is not a valid wildcard for type ", str(sk))
    elif (pat is None):
        if al_eq(sk, sym("bool")):
            return xan_let_ok(
                (mp(xan_vc_prune_states([xan_st_add_teq(st, sv, xan_st_false_id())], None)))(fp(xan_vc_prune_states([xan_st_add_tne(st, sv, xan_st_false_id())], None))),
                cons(True, [xan_vc_tag_env(env, mp, None), fp])
            )
        elif al_truthy(xan_list_kind_p(sk)):
            lr = xan_st_vlen(st, sv)
            lid = head(lr)
            s1 = tail(lr)
            return xan_let_ok(
                (mp(xan_vc_prune_states([xan_st_add_eq_int(s1, xan_lin_var(lid))], None)))(fp(xan_vc_prune_states([xan_st_add_le(s1, xan_lin_add(xan_lin_var_c(lid, -1), xan_lin_const(1)))], None))),
                cons(True, [xan_vc_tag_env(env, mp, None), fp])
            )
        else:
            return xan_err_cat("Pattern 'nil' does not match type ", str(sk))
    elif numberp(pat):
        if (not al_truthy(xan_int_k_p(sk))):
            return cons(None, ("Integer pattern " + str(pat) + " does not match type " + str(sk)))
        else:
            m_st = xan_st_add_eq_int(st, xan_lin_add(xan_lin_var(sv), xan_lin_const((0 - pat))))
            f1 = xan_st_add_le(st, xan_lin_add(xan_lin_var(sv), xan_lin_const((1 + (0 - pat)))))
            f2 = xan_st_add_le(st, xan_lin_add(xan_lin_var_c(sv, -1), xan_lin_const((pat + 1))))
            return xan_let_ok(
                (mp(xan_vc_prune_states([m_st], None)))(fp(xan_vc_prune_states([f1, f2], None))),
                cons(True, [xan_vc_tag_env(env, mp, None), fp])
            )
    elif stringp(pat):
        if (not al_eq(sk, sym("str"))):
            return xan_err_cat("String pattern does not match type ", str(sk))
        else:
            lr = xan_st_lit(st, pat, sym("str"))
            lid = head(lr)
            s1 = tail(lr)
            return xan_let_ok(
                (mp(xan_vc_prune_states([xan_st_add_teq(s1, sv, lid)], None)))(fp(xan_vc_prune_states([xan_st_add_tne(s1, sv, lid)], None))),
                cons(True, [xan_vc_tag_env(env, mp, None), fp])
            )
    elif (pairp(pat) and al_truthy(xan_proper_list_p(pat)) and symbolp(head(pat))):
        hd = head(pat)
        if al_eq(hd, sym("or")):
            return xan_vc_match_or_alts(tail(pat), sv, sk0, env, [st], genv, trust_inv, None)
        elif (hd in xan_ge_vmap(genv)):
            return xan_vc_match_adt_ctor(hd, tail(pat), sv, sk, env, st, genv, trust_inv)
        else:
            return xan_err_cat("Unsupported match pattern: ", str(hd))
    else:
        return cons(None, "Unsupported match pattern")

# Match an ADT constructor pattern `(hd pats...)` against scrutinee `(sv, sk)`, assuming declared and instantiated
# field invariants on non-wildcard binders whenever `trust-inv` holds and `sv` was not passed unvalidated.
def xan_vc_match_adt_ctor(hd, pats, sv, sk, env, st, genv, trust_inv):
    vrec = xan_ge_vmap(genv).get(hd)
    dname = al_at(vrec, 0)
    fspecs = al_at(vrec, 2)
    if (not (pairp(sk) and al_eq(head(sk), sym("data")) and al_eq(head(tail(sk)), dname))):
        return cons(None, ("ADT pattern '" + str(hd) + "' does not match scrutinee type " + str(sk)))
    else:
        drec = xan_ge_dmap(genv).get(dname)
        tp_bind = xan_bind_tparams(al_at(drec, 0), tail(tail(sk)), {})
        fks_r = xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind, None)
        if (head(fks_r) is None):
            return xan_err_cat("Could not resolve ADT field types for ", str(hd))
        else:
            fks = tail(fks_r)
            bc = xan_vc_find_bound_ctor(sv, st)
            eff_trust = (al_bool((not al_truthy(xan_t12_ev_utd_arg_p(sv, st)))) if al_truthy(trust_inv) else None)
            if (not (bc is None)):
                if al_eq(head(bc), hd):
                    return xan_let_ok(
                        (msts(
                            (
                                xan_t12_match_field_invs(pats, fspecs, tp_bind, tail(bc), fks, [st], genv)
                                if al_truthy(eff_trust)
                                else cons(True, [st])
                            )
                        ))(),
                        xan_vc_match_subpats(pats, tail(bc), fks, xan_vc_tag_env(env, msts, None), None, genv, eff_trust)
                    )
                else:
                    return cons(True, [None, [st]])
            else:
                ar = xan_vc_alloc_adt_fields(pats, fks, st, None)
                fids = head(ar)
                s1 = tail(ar)
                cr = xan_st_app(s1, ("ctor:" + str(hd)), cons(sym("ctor"), hd), fids, sk)
                cid = head(cr)
                s2 = tail(cr)
                sr_sv = xan_st_sizeof(s2, sv)
                s3 = xan_vc_add_adt_sizeof_eq(head(sr_sv), fids, fks, tail(sr_sv))
                m_st = xan_st_add_teq(s3, sv, cid)
                f_st = xan_st_add_tne(s2, sv, cid)
                return xan_let_ok(
                    (mp(xan_vc_prune_states([m_st], None)))(
                        fp(xan_vc_prune_states([f_st], None)),
                        msts(
                            (
                                xan_t12_match_field_invs(pats, fspecs, tp_bind, fids, fks, mp, genv)
                                if al_truthy(eff_trust)
                                else cons(True, mp)
                            )
                        )
                    ),
                    xan_vc_match_subpats(pats, fids, fks, xan_vc_tag_env(env, msts, None), fp, genv, eff_trust)
                )

# Pair a symbolic environment with every state in a list.
def xan_vc_tag_env(env, sts, acc):
    if (sts is None):
        return reverse(acc)
    else:
        return xan_vc_tag_env(env, tail(sts), cons(cons(env, head(sts)), acc))

# Resolve formal struct/ADT field type specs into concrete semantic kinds under a type-parameter binding map.
def xan_vc_field_kinds(fspecs, smap, dmap, tp_bind, acc):
    if (fspecs is None):
        return cons(True, reverse(acc))
    else:
        k = xan_type_kind(tail(head(fspecs)), smap, dmap, tp_bind)
        if (k is None):
            return cons(None, None)
        else:
            return xan_vc_field_kinds(tail(fspecs), smap, dmap, tp_bind, cons(k, acc))

# Allocate fresh symbolic variables for unpacked ADT constructor fields. No range is assumed: payloads are never
# checked by `match` (a forged or generic payload may be a BigInt, float or any other value).
def xan_vc_alloc_adt_fields(pats, fks, st, acc):
    if (fks is None):
        return cons(reverse(acc), st)
    else:
        fk = head(fks)
        ar = xan_st_alloc_fresh(st, [sym("var"), "__adt_f", xan_t12_term_kind_view(fk)])
        return xan_vc_alloc_adt_fields(tail(pats), tail(fks), tail(ar), cons(head(ar), acc))

# Constrain sizeof(ctor) = 1 + sum(sizeof(adt_field_i)) to enable structural termination proofs.
def xan_vc_add_adt_sizeof_eq(sv_sz, fids, fks, st):
    r = xan_vc_sum_adt_sizes(fids, fks, st, xan_lin_const(1))
    return xan_st_add_eq_int(tail(r), xan_lin_sub(xan_lin_var(sv_sz), head(r)))

# Sum the structural sizeof terms of all ADT-typed fields of a constructor.
def xan_vc_sum_adt_sizes(fids, fks, st, lin_acc):
    if (fids is None):
        return cons(lin_acc, st)
    else:
        k = head(fks)
        if (pairp(k) and al_eq(head(k), sym("data"))):
            sr = xan_st_sizeof(st, head(fids))
            return xan_vc_sum_adt_sizes(tail(fids), tail(fks), tail(sr), xan_lin_add(lin_acc, xan_lin_var(head(sr))))
        else:
            return xan_vc_sum_adt_sizes(tail(fids), tail(fks), st, lin_acc)

# Match constructor sub-patterns left-to-right against unpacked field IDs, collecting matched and fallthrough states.
def xan_vc_match_subpats(pats, fids, fks, ests, fsts, genv, trust_inv):
    if ((pats is None) or (ests is None)):
        return cons(True, [ests, fsts])
    else:
        return xan_let_ok(
            (r(xan_vc_match_subpat_one(head(pats), head(fids), head(fks), ests, genv, trust_inv, None, fsts)))(),
            xan_vc_match_subpats(tail(pats), tail(fids), tail(fks), al_at(r, 0), al_at(r, 1), genv, trust_inv)
        )

# Match one constructor field pattern, expanding nested ADT fields into disjoint variants when refutable.
# The field value is bound as unvalidated (utd): `match` never checks payload types.
def xan_vc_match_subpat_one(pat, fid, fk, ests, genv, trust_inv, macc, facc):
    if (ests is None):
        return cons(True, [reverse(macc), facc])
    else:
        es = head(ests)
        env1 = head(es)
        st1 = tail(es)
        child_trust = (al_bool((not al_truthy(xan_t12_ev_utd_arg_p(fid, st1)))) if al_truthy(trust_inv) else None)
        st1_2 = (xan_st_add_ev_fact(st1, sym("inv-ok"), [fid]) if al_truthy(child_trust) else st1)
        need_exp = (
            pairp(fk) and
            (
                al_eq(head(fk), sym("data")) and
                al_bool((not al_truthy(xan_pat_irrefutable_p(pat, xan_ge_vmap(genv)))))
            )
        )
        return xan_let_ok(
            (er(
                (
                    xan_vc_expand_adt_sts(fid, fk, [st1_2], genv, None)
                    if al_truthy(need_exp)
                    else cons(True, [st1_2])
                )
            ))(sr(xan_vc_match_arm_sts(pat, fid, xan_utd_kind(fk), env1, er, genv, None, child_trust, None, None))),
            xan_vc_match_subpat_one(pat, fid, fk, tail(ests), genv, trust_inv, xan_rev_append(al_at(sr, 0), macc), xan_rev_append(al_at(sr, 1), facc))
        )

# Evaluate (or ...) pattern alternatives sequentially, threading unmatched states to subsequent alternatives.
def xan_vc_match_or_alts(alts, sv, sk, env, rem_sts, genv, trust_inv, macc):
    if ((alts is None) or (rem_sts is None)):
        return cons(True, [reverse(macc), rem_sts])
    else:
        return xan_let_ok(
            (r(xan_vc_match_or_step(head(alts), sv, sk, env, rem_sts, genv, trust_inv, None, None)))(),
            xan_vc_match_or_alts(tail(alts), sv, sk, env, al_at(r, 1), genv, trust_inv, xan_rev_append(al_at(r, 0), macc))
        )

# Match one (or ...) alternative pattern across all remaining unmatched states.
def xan_vc_match_or_step(pat, sv, sk, env, sts, genv, trust_inv, macc, facc):
    if (sts is None):
        return cons(True, [reverse(macc), reverse(facc)])
    else:
        return xan_let_ok(
            (r(xan_vc_match_pat(pat, sv, sk, env, head(sts), genv, True, None, trust_inv)))(),
            xan_vc_match_or_step(pat, sv, sk, env, tail(sts), genv, trust_inv, xan_rev_append(al_at(r, 0), macc), xan_rev_append(al_at(r, 1), facc))
        )

# Expand a data-typed value sv into disjoint variant states so nested ADT matches close cleanly!
def xan_vc_expand_adt_variants(vlist, sv, sk, tp_bind, st, genv, acc):
    if (vlist is None):
        return xan_vc_prune_states(reverse(acc), None)
    else:
        v = head(vlist)
        vn = head(v)
        fspecs = tail(v)
        fkr = xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind, None)
        if (head(fkr) is None):
            return xan_err_cat("Could not resolve ADT variant field types for ", str(vn))
        else:
            fks = tail(fkr)
            ar = xan_vc_alloc_adt_fields(fspecs, fks, st, None)
            fids = head(ar)
            s1 = tail(ar)
            cr = xan_st_app(s1, ("ctor:" + str(vn)), cons(sym("ctor"), vn), fids, sk)
            cid = head(cr)
            s2 = tail(cr)
            sr_sv = xan_st_sizeof(s2, sv)
            s3 = xan_vc_add_adt_sizeof_eq(head(sr_sv), fids, fks, tail(sr_sv))
            s4 = xan_st_add_teq(s3, sv, cid)
            return xan_vc_expand_adt_variants(tail(vlist), sv, sk, tp_bind, st, genv, cons(s4, acc))

# Expand every unexpanded ADT scrutinee state into disjoint variant cases before matching.
def xan_vc_expand_adt_sts(sv, sk, sts, genv, acc):
    if (sts is None):
        return cons(True, reverse(acc))
    else:
        st = head(sts)
        if (pairp(sk) and
            al_eq(head(sk), sym("data")) and
            (head(tail(sk)) in xan_ge_dmap(genv)) and
            (xan_vc_find_bound_ctor(sv, st) is None)):
            drec = xan_ge_dmap(genv).get(head(tail(sk)))
            tp_bind = xan_bind_tparams(al_at(drec, 0), tail(tail(sk)), {})
            return xan_let_ok(
                (er(xan_vc_expand_adt_variants(al_at(drec, 1), sv, sk, tp_bind, st, genv, None)))(),
                xan_vc_expand_adt_sts(sv, sk, tail(sts), genv, xan_rev_append(er, acc))
            )
        else:
            return xan_vc_expand_adt_sts(sv, sk, tail(sts), genv, cons(st, acc))

# Check if pattern `p` is a refutable ADT/struct constructor pattern (directly or inside `(or ...)`).
def xan_pat_is_ctor_refut_p(p, vmap, smap):
    if (symbolp(p) and (not (p is None)) and (p in vmap) and (al_at(vmap.get(p), 2) is None)):
        return True
    elif (pairp(p) and al_eq(head(p), sym("or"))):
        return xan_pats_any_ctor_refut_p(tail(p), vmap, smap)
    elif (pairp(p) and symbolp(head(p)) and ((head(p) in vmap) or (head(p) in smap))):
        return True
    else:
        return None

# True iff any pattern in `ps` is a refutable ADT/struct constructor pattern.
def xan_pats_any_ctor_refut_p(ps, vmap, smap):
    if (not pairp(ps)):
        return None
    elif al_truthy(xan_pat_is_ctor_refut_p(head(ps), vmap, smap)):
        return True
    else:
        return xan_pats_any_ctor_refut_p(tail(ps), vmap, smap)

# Pre-scan nested constructor sub-patterns inside `pat`, threading `marks` left-to-right across `(or ...)` alternatives.
def xan_prescan_nested_pat(pat, vmap, smap, marks):
    if (pairp(pat) and symbolp(head(pat)) and ((head(pat) in vmap) or (head(pat) in smap))):
        return xan_prescan_ctor_args(str(head(pat)), tail(pat), 0, vmap, smap, marks)
    else:
        return cons(True, marks)

# Pre-scan one constructor argument at key `k = "ctor:idx"`, walking nested `(or ...)` alternatives sequentially.
def xan_prescan_ctor_arg(k, a, vmap, smap, marks):
    if (pairp(a) and al_eq(head(a), sym("or"))):
        return xan_prescan_arg_or(k, tail(a), vmap, smap, marks)
    elif ((k in marks) and al_truthy(xan_pat_wild_like_p(a, vmap))):
        return cons(
            None,
            "Nested catch-all sub-pattern on an unvalidated ADT/struct payload is unmodeled; match every constructor explicitly"
        )
    else:
        return xan_let_ok(
            (m1(xan_prescan_nested_pat(a, vmap, smap, marks)))(),
            cons(True, (map_put(m1, k, True) if al_truthy(xan_pat_is_ctor_refut_p(a, vmap, smap)) else m1))
        )

# Walk alternatives of a nested `(or ...)` inside a constructor argument, updating `marks` after each alternative.
def xan_prescan_arg_or(k, alts, vmap, smap, marks):
    if (not pairp(alts)):
        return cons(True, marks)
    else:
        return xan_let_ok(
            (m1(xan_prescan_ctor_arg(k, head(alts), vmap, smap, marks)))(),
            xan_prescan_arg_or(k, tail(alts), vmap, smap, m1)
        )

# Walk constructor sub-patterns `args` from left to right, rejecting marked catch-alls and updating `marks`.
def xan_prescan_ctor_args(cname, args, idx, vmap, smap, marks):
    if (not pairp(args)):
        return cons(True, marks)
    else:
        k = (cname + (":" + str(idx)))
        return xan_let_ok(
            (m1(xan_prescan_ctor_arg(k, head(args), vmap, smap, marks)))(),
            xan_prescan_ctor_args(cname, tail(args), al_wrap((idx + 1)), vmap, smap, m1)
        )

# Pre-scan one top-level clause pattern, threading `marks` sequentially across top-level `(or ...)` alternatives.
def xan_prescan_top_pat(pat, sk, utd_adt_p, vmap, smap, marks):
    if (pairp(pat) and al_eq(head(pat), sym("or"))):
        return xan_prescan_top_or(tail(pat), sk, utd_adt_p, vmap, smap, marks)
    elif (al_truthy(utd_adt_p) and al_truthy(xan_pat_wild_like_p(pat, vmap))):
        return cons(
            None,
            ("Catch-all match arm on an unvalidated ADT/struct value (payload, element or generic field) is unmodeled; match every constructor explicitly: " + str(sk))
        )
    elif ((al_len(marks) > 0) and al_truthy(xan_pat_wild_like_p(pat, vmap))):
        return cons(
            None,
            "Catch-all match arm after a nested ADT/struct payload pattern is unmodeled (forged payload fallthrough); match every constructor explicitly"
        )
    else:
        return xan_prescan_nested_pat(pat, vmap, smap, marks)

# Walk top-level `(or ...)` alternatives sequentially so later catch-alls after refutable patterns fail closed.
def xan_prescan_top_or(alts, sk, utd_adt_p, vmap, smap, marks):
    if (not pairp(alts)):
        return cons(True, marks)
    else:
        return xan_let_ok(
            (m1(xan_prescan_top_pat(head(alts), sk, utd_adt_p, vmap, smap, marks)))(),
            xan_prescan_top_or(tail(alts), sk, utd_adt_p, vmap, smap, m1)
        )

# Pre-scan ALL clauses of a match before state-reduction short-circuiting so V-05 rejects:
# (1) any catch-all arm on an unvalidated ADT/struct scrutinee (even trailing after exhaustive constructors), and
# (2) any catch-all arm (outer, nested, or later inside an `(or ...)`) following a refutable nested ADT/struct pattern.
def xan_vc_prescan_match_utd(cls, sk, utd_adt_p, vmap, smap, marks):
    if (cls is None):
        return cons(True, None)
    else:
        sr = xan_split_match_clause(head(cls))
        if (al_at(sr, 0) is None):
            return cons(None, "Malformed match clause")
        else:
            return xan_let_ok(
                (marks2(xan_prescan_top_pat(al_at(sr, 1), sk, utd_adt_p, vmap, smap, marks)))(),
                xan_vc_prescan_match_utd(tail(cls), sk, utd_adt_p, vmap, smap, marks2)
            )

# Match arm dispatcher across all clauses (pre-scans all arms for V-05 soundness, then expands ADT scrutinee!)
def xan_vc_eval_match_clauses(cls, sv, sk, env, sts, cov_adts, genv, exp_k, acc_brs):
    bk = xan_strip_utd(sk)
    utd_adt_p = (
        (pairp(bk) and (al_eq(head(bk), sym("data")) or al_eq(head(bk), sym("struct"))))
        if al_truthy(xan_utd_p(sk))
        else None
    )
    is_adt = (pairp(bk) and al_eq(head(bk), sym("data")))
    return xan_let_ok(
        (_chk(xan_vc_prescan_match_utd(cls, bk, utd_adt_p, xan_ge_vmap(genv), xan_ge_smap(genv), {})))(
            ests(
                (
                    xan_st_event_list(sts, xan_ev_match_kind(cls, xan_ge_vmap(genv), head(sts)), [sv], None)
                    if (al_truthy(is_adt) and
                        (not (al_truthy(xan_ev_ctor_term_p(sv, head(sts))) and
                            al_truthy(xan_ev_pats_flat_p(cls, xan_ge_vmap(genv))))))
                    else cons(True, sts)
                )
            )
        ),
        xan_let_ok(
            (er((xan_vc_expand_adt_sts(sv, bk, ests, genv, None) if al_truthy(is_adt) else cons(True, ests))))(),
            xan_vc_eval_match_clauses_loop(cls, sv, sk, env, er, cov_adts, genv, exp_k, acc_brs)
        )
    )

# Record or justify one trap event on every state of a list.
def xan_st_event_list(sts, kind, tids, acc):
    if (sts is None):
        return cons(True, reverse(acc))
    else:
        return xan_let_ok(
            (s1(xan_st_event(head(sts), kind, tids)))(),
            xan_st_event_list(tail(sts), kind, tids, cons(s1, acc))
        )

# Canonical arity-check shape of a match pattern: binders become `_` (they never trap), constructor heads and
# literals stay, so matches differing only in binder names share one trap-event kind.
def xan_ev_pat_shape(pat, vmap):
    if al_truthy(xan_name_sym_p(pat)):
        if ((pat in vmap) and (al_at(vmap.get(pat), 2) is None)):
            return pat
        else:
            return sym("_")
    elif (pairp(pat) and al_truthy(xan_proper_list_p(pat)) and (not al_eq(head(pat), sym("quote")))):
        return cons(head(pat), xan_list_map((lambda p: xan_ev_pat_shape(p, vmap)), tail(pat)))
    else:
        return pat

# Is term sv an ADT constructor application built on this path (a freshly constructed, well-formed value)?
def xan_ev_ctor_term_p(sv, st):
    d = (al_at(st, 1)).get(sv)
    return (
        al_bool((not (d is None))) and
        (
            al_eq(al_at(d, 0), sym("app")) and
            (pairp(al_at(d, 1)) and al_eq(head(al_at(d, 1)), sym("ctor")))
        )
    )

# Is a canonical pattern shape flat: a top-level constructor (or `_`) whose arguments are only `_` or literals, so
# matching it checks just the scrutinee's own tag/arity and never inspects a payload?
def xan_ev_pat_flat_p(sh, top):
    if al_eq(sh, sym("_")):
        return True
    elif ((sh is None) or al_eq(sh, True) or numberp(sh) or stringp(sh)):
        return True
    elif symbolp(sh):
        return top
    elif (al_truthy(top) and pairp(sh) and al_eq(head(sh), sym("or"))):
        return xan_list_all_p((lambda x: xan_ev_pat_flat_p(x, True)), tail(sh))
    elif (al_truthy(top) and pairp(sh) and symbolp(head(sh)) and (not al_eq(head(sh), sym("quote")))):
        return xan_list_all_p((lambda x: xan_ev_pat_flat_p(x, None)), tail(sh))
    else:
        return None

# Are all clause patterns flat (see xan-ev-pat-flat-p)?
def xan_ev_pats_flat_p(cls, vmap):
    return xan_list_all_p(
        (lambda cl: xan_ev_pat_flat_p(xan_ev_pat_shape(al_at(xan_split_match_clause(cl), 1), vmap), True)),
        cls
    )

# Trap-event kind of an ADT match: the clause pattern shapes; a `:when` guard decides which later arm runs its checks,
# so a guarded match gets a site-unique kind that no other evaluation can justify (fail closed).
def xan_ev_match_kind(cls, vmap, st):
    if al_truthy(xan_list_any_p((lambda cl: al_at(xan_split_match_clause(cl), 2)), cls)):
        return cons(sym("match-guarded"), al_at(st, 0))
    else:
        return cons(
            sym("match"),
            format_sexp(xan_list_map((lambda cl: xan_ev_pat_shape(al_at(xan_split_match_clause(cl), 1), vmap)), cls))
        )

# Retype a matched-ADT branch returning a known constructor `vn` from `(data D s1..sn)` to `exp-k = (data D t1..tn)`
# when `vn`'s instantiated field kinds are identical under both parameter lists (e.g. `(Err e)` / `(None)` short-circuit).
def xan_vc_retype_ctor_brs(brs, exp_k, genv, acc):
    if (brs is None):
        return reverse(acc)
    else:
        b = head(brs)
        rid = al_at(b, 0)
        rk = al_at(b, 1)
        st = al_at(b, 2)
        bk = xan_strip_utd(rk)
        ek = xan_strip_utd(exp_k)
        b2 = (
            (
                lambda ci:
                    (
                        b
                        if (ci is None)
                        else (
                            lambda vn:
                                (
                                    lambda drec:
                                        (
                                            lambda vrec:
                                                (
                                                    b
                                                    if (vrec is None)
                                                    else (
                                                        lambda fspecs:
                                                            (
                                                                lambda tp_b:
                                                                    (
                                                                        lambda tp_e:
                                                                            (
                                                                                lambda fkb:
                                                                                    (
                                                                                        lambda fke:
                                                                                            (
                                                                                                [rid, (xan_utd_kind(ek) if al_truthy(xan_utd_p(rk)) else ek), st]
                                                                                                if (al_truthy(head(fkb)) and
                                                                                                    al_truthy(head(fke)) and
                                                                                                    al_equal(tail(fkb), tail(fke)) and
                                                                                                    al_equal(xan_t12_field_refs(fspecs, tp_b, None), xan_t12_field_refs(fspecs, tp_e, None)))
                                                                                                else b
                                                                                            )
                                                                                    )(xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_e, None))
                                                                            )(xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_b, None))
                                                                    )(xan_bind_tparams(al_at(drec, 0), tail(tail(ek)), {}))
                                                            )(xan_bind_tparams(al_at(drec, 0), tail(tail(bk)), {}))
                                                    )(tail(vrec))
                                                )
                                        )((None if (drec is None) else assoc(vn, al_at(drec, 1))))
                                )(xan_ge_dmap(genv).get(head(tail(bk))))
                        )(head(ci))
                    )
            )(xan_vc_find_bound_ctor(rid, st))
            if (pairp(bk) and
                al_eq(head(bk), sym("data")) and
                pairp(ek) and
                al_eq(head(ek), sym("data")) and
                al_eq(head(tail(bk)), head(tail(ek))) and
                (not al_equal(bk, ek)))
            else b
        )
        return xan_vc_retype_ctor_brs(tail(brs), exp_k, genv, cons(b2, acc))

# Walk match clauses, evaluating :when guards and bodies on matched states and failing on reachable fallthrough.
def xan_vc_eval_match_clauses_loop(cls, sv, sk, env, sts, cov_adts, genv, exp_k, acc_brs):
    if (sts is None):
        return cons(True, reverse(acc_brs))
    elif (cls is None):
        return cons(None, "Match error: reachable non-exhaustive fallthrough in verified function")
    else:
        sr = xan_split_match_clause(head(cls))
        if (al_at(sr, 0) is None):
            return cons(None, "Malformed match clause")
        else:
            pat = al_at(sr, 1)
            hasg = al_at(sr, 2)
            guard = al_at(sr, 3)
            body = al_at(sr, 4)
            return xan_let_ok(
                (mr(xan_vc_match_arm_sts(pat, sv, sk, env, sts, genv, True, al_bool((not al_truthy(xan_utd_p(sk)))), None, None)))(),
                (
                    lambda m_ests:
                        (
                            lambda f_sts:
                                xan_let_ok(
                                    (gr(xan_t18a_guard_ests(hasg, guard, m_ests, env, genv)))(),
                                    (
                                        lambda run_ests:
                                            (
                                                lambda gfail_sts:
                                                    xan_let_ok(
                                                        (br0(xan_vc_eval_over_ests(body, run_ests, genv, exp_k, None)))(),
                                                        (
                                                            lambda br:
                                                                (
                                                                    lambda next_sts:
                                                                        (
                                                                            lambda cv:
                                                                                (
                                                                                    lambda ncov:
                                                                                        xan_vc_eval_match_clauses_loop(tail(cls), sv, sk, env, next_sts, ncov, genv, exp_k, xan_rev_append(br, acc_brs))
                                                                                )((cov_adts if (cv is None) else map_put(cov_adts, cv, True)))
                                                                        )((None if al_truthy(hasg) else xan_pat_top_ctor_covered(pat, xan_ge_vmap(genv))))
                                                                )(xan_append_fast(f_sts, gfail_sts))
                                                        )((br0 if (exp_k is None) else xan_vc_retype_ctor_brs(br0, exp_k, genv, None)))
                                                    )
                                            )(tail(gr))
                                    )(head(gr))
                                )
                        )(al_at(mr, 1))
                )(al_at(mr, 0))
            )

# Match a single clause's top-level pattern against every currently surviving fallthrough state.
def xan_vc_match_arm_sts(pat, sv, sk, env, sts, genv, is_top, trust_inv, macc, facc):
    if (sts is None):
        return cons(True, [reverse(macc), reverse(facc)])
    else:
        return xan_let_ok(
            (r(xan_vc_match_pat(pat, sv, sk, env, head(sts), genv, None, is_top, trust_inv)))(),
            xan_vc_match_arm_sts(pat, sv, sk, env, tail(sts), genv, is_top, trust_inv, xan_rev_append(al_at(r, 0), macc), xan_rev_append(al_at(r, 1), facc))
        )

# Split pattern-matched (env . state) pairs across a :when guard into guard-true and guard-false paths.
def xan_vc_eval_guard_ests(guard, ests, genv, tacc, facc):
    if (ests is None):
        return cons(True, cons(reverse(tacc), reverse(facc)))
    else:
        es = head(ests)
        env1 = head(es)
        st1 = tail(es)
        return xan_let_ok(
            (r(xan_vc_eval_cond(guard, env1, st1, genv)))(),
            xan_vc_eval_guard_ests(guard, tail(ests), genv, xan_rev_append(xan_vc_tag_env(env1, head(r), None), tacc), xan_rev_append(tail(r), facc))
        )

# Termination & Decreases Measure Verification on Self-Recursive Calls
def xan_vc_eval_measure_expr(mexpr, env, st, genv):
    return xan_let_ok(
        (er(xan_vc_eval(mexpr, env, st, genv, None)))(),
        (
            cons(None, "decreases measure must be deterministic (single branch)")
            if (not al_num_eq(xan_proper_list_len(er), 1))
            else (
                lambda b:
                    (
                        lambda id:
                            (
                                lambda k:
                                    (
                                        lambda s1:
                                            (cons(True, cons(id, s1)) if al_truthy(xan_int_k_p(k)) else ((lambda lr: cons(True, cons(head(lr), tail(lr))))(xan_st_vlen(s1, id)) if (al_eq(k, sym("i64vec")) or
                                                al_eq(k, sym("i32vec")) or
                                                al_eq(k, sym("u8vec")) or
                                                al_eq(k, sym("f32vec")) or
                                                al_truthy(xan_list_kind_p(k))) else ((lambda sr: cons(True, cons(head(sr), tail(sr))))(xan_st_sizeof(s1, id)) if (pairp(k) and al_eq(head(k), sym("data"))) else cons(None, ("Unsupported decreases measure type: " + str(k))))))
                                    )(al_at(b, 2))
                            )(al_at(b, 1))
                    )(al_at(b, 0))
            )(head(er))
        )
    )

