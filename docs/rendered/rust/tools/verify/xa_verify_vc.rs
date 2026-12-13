// [Alien pure view (rust) | 204 fns, 0 structs | 0 effectful]
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Create the initial symbolic state with canonical boolean literal terms t (id 0), nil (id 1), and t != nil.
pub fn xan_st_init() -> Val {
    let t0 = map_put(map_put(HashMap::new(), 0, vec![sym("app"), cons(sym("bool-lit"), true), None, sym("bool")]), 1, vec![sym("app"), cons(sym("bool-lit"), None), None, sym("bool")]);
    let c0 = map_put(map_put(HashMap::new(), "bool:t", 0), "bool:nil", 1);
    vec![2, t0, c0, None, None, vec![cons(0, 1)], 0, 0, None, None]
}

/// Return the reserved symbolic term ID (0) representing boolean true.
pub fn xan_st_true_id() -> Val {
    0
}

/// Return the reserved symbolic term ID (1) representing boolean false/nil.
pub fn xan_st_false_id() -> Val {
    1
}

/// Return the path's trap-event log: (vec kind term-ids) entries for runtime checks that definitely executed.
pub fn xan_st_evs(st: Val) -> Val {
    al_vec_get_or(st, 8, None)
}

/// Return the equivalence check-mode flag (non-nil: event sites must be justified by the log, never extend it).
pub fn xan_st_mode(st: Val) -> Val {
    al_vec_get_or(st, 9, None)
}

/// Allocate a new uncached symbolic term ID with the given descriptor in the state.
pub fn xan_st_alloc_fresh(st: Val, desc: Val) -> Val {
    let id = al_at(st, 0);
    cons(
        id,
        vec![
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
}

/// Hash-cons a deterministic symbolic term by string key so identical expressions share one term ID.
pub fn xan_st_alloc_cached(st: Val, key: Val, desc: Val) -> Val {
    let tc = al_at(st, 2);
    if tc.contains_key(key) {
        cons(tc.get(key), st)
    } else {
        let id = al_at(st, 0);
        cons(
            id,
            vec![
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
    }
}

/// Conjoin a canonical linear inequality hypothesis (lin <= 0) onto a symbolic path state.
pub fn xan_st_add_le(st: Val, lin: Val) -> Val {
    vec![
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
}

/// Conjoin an exact integer equality (lin = 0) as both lin <= 0 and -lin <= 0.
pub fn xan_st_add_eq_int(st: Val, lin: Val) -> Val {
    xan_st_add_le(xan_st_add_le(st, lin), xan_lin_neg(lin))
}

/// Record a term equality hypothesis (t1 = t2), also adding linear equalities when both terms are integers.
pub fn xan_st_add_teq(st: Val, t1: Val, t2: Val) -> Val {
    if (t1 == t2) {
        st
    } else {
        let s1 = vec![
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
        ];
        let terms = al_at(s1, 1);
        if (al_truthy(&(xan_term_is_int_p(t1, terms))) && al_truthy(&(xan_term_is_int_p(t2, terms)))) {
            xan_st_add_eq_int(s1, xan_lin_diff(t1, t2))
        } else {
            s1
        }
    }
}

/// Record a term disequality hypothesis (t1 != t2) onto a symbolic path state.
pub fn xan_st_add_tne(st: Val, t1: Val, t2: Val) -> Val {
    vec![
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
}

/// Increment the state's verified VC and kernel-checked certificate counters.
pub fn xan_st_bump_vc(st: Val, n_vc: Val, n_cert: Val) -> Val {
    vec![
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
}

/// Return the state with a replaced trap-event log and check-mode flag (all path facts and counters kept).
pub fn xan_st_with_evs(st: Val, evs: Val, mode: Val) -> Val {
    vec![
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
}

/// Intern a cached symbolic term constrained to equal a specific exact BigInt constant.
pub fn xan_st_int_const(st: Val, n: Val) -> Val {
    let key = concat("int:", n.to_string());
    let tc = al_at(st, 2);
    if tc.contains_key(key) {
        cons(tc.get(key), st)
    } else {
        let ar = xan_st_alloc_cached(st, key, vec![sym("var"), concat("__c_", n.to_string()), sym("int")]);
        let id = head(ar);
        let s1 = tail(ar);
        let s2 = xan_st_add_eq_int(s1, xan_lin_add(xan_lin_var(id), xan_lin_const((0 - n))));
        cons(id, s2)
    }
}

/// Intern a cached symbolic literal term (string, symbol, or empty list) with its semantic kind.
pub fn xan_st_lit(st: Val, val: Val, kind: Val) -> Val {
    let key = concat("lit:", kind.to_string(), ":", val.to_string());
    xan_st_alloc_cached(st, key, vec![sym("app"), cons(sym("lit"), val), None, kind])
}

/// Conjoin lower and upper integer range hypotheses (lo <= vid <= hi) onto a symbolic state.
pub fn xan_st_assume_range(st: Val, vid: Val, lo: Val, hi: Val) -> Val {
    let s1 = xan_st_add_le(st, xan_lin_add(xan_lin_var_c(vid, -1), xan_lin_const(lo)));
    let s2 = xan_st_add_le(s1, xan_lin_add(xan_lin_var(vid), xan_lin_const((0 - hi))));
    s2
}

/// Intern the cached non-negative container length term vlen(vid) bounded by [0, xan-vlen-max].
pub fn xan_st_vlen(st: Val, vid: Val) -> Val {
    let key = concat("vlen:", vid.to_string());
    let tc = al_at(st, 2);
    if tc.contains_key(key) {
        cons(tc.get(key), st)
    } else {
        let ar = xan_st_alloc_cached(st, key, vec![sym("app"), sym("vlen"), vec![vid], sym("int")]);
        let lid = head(ar);
        let s1 = xan_st_assume_range(tail(ar), lid, 0, xan_vlen_max());
        cons(lid, s1)
    }
}

/// Intern the cached positive ADT structural size term sizeof(tid) >= 1 for termination proofs.
pub fn xan_st_sizeof(st: Val, tid: Val) -> Val {
    let key = concat("sizeof:", tid.to_string());
    let tc = al_at(st, 2);
    if tc.contains_key(key) {
        cons(tc.get(key), st)
    } else {
        let ar = xan_st_alloc_cached(st, key, vec![sym("app"), sym("sizeof"), vec![tid], sym("int")]);
        let sid = head(ar);
        let s1 = xan_st_add_le(tail(ar), xan_lin_add(xan_lin_var_c(sid, -1), xan_lin_const(1)));
        cons(sid, s1)
    }
}

/// Format a list of argument term IDs into a comma-separated hash-cons key fragment.
pub fn xan_ids_key(ids: Val, acc: Val) -> Val {
    if ids.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xan_ids_key(tail(ids), cons(concat(",", head(ids).to_string()), acc))
    }
}

/// Intern a cached uninterpreted/interpreted application term (app op arg-ids kind) in the state, keyed by kind.
pub fn xan_st_app(st: Val, op_key: Val, op: Val, arg_ids: Val, kind0: Val) -> Val {
    let kind = xan_t12_term_kind_view(kind0);
    let key = concat(op_key, ":", format_sexp(kind), "(", xan_ids_key(arg_ids, None), ")");
    xan_st_alloc_cached(st, key, vec![sym("app"), op, arg_ids, kind])
}

/// Check if a state is dead (contradictory under current path hypotheses)
/// Returns (cons 'dead st-bumped) | (cons 'alive st) | (cons 'kernel-err msg)
pub fn xan_st_check_dead(st: Val) -> Val {
    let r = xan_prove_refutation(al_at(st, 3), al_at(st, 4), al_at(st, 5), al_at(st, 0), al_at(st, 1));
    if al_eq(head(r), sym("ok")) {
        cons(sym("dead"), xan_st_bump_vc(st, 0, 1))
    } else if al_eq(head(r), sym("kernel-err")) {
        r
    } else {
        cons(sym("alive"), st)
    }
}

/// Discharge one VC by refuting the state's facts plus the negated-goal hypotheses `hyps`, counting one certified VC.
// local
fn xan_vc_prove_by_refuting(st: Val, hyps: Val, desc: Val) -> Val {
    let r = xan_prove_refutation(hyps, al_at(st, 4), al_at(st, 5), al_at(st, 0), al_at(st, 1));
    if al_eq(head(r), sym("ok")) {
        cons(true, xan_st_bump_vc(st, 1, 1))
    } else if al_eq(head(r), sym("kernel-err")) {
        cons(None, tail(r))
    } else {
        xan_err_cat("Verification failed: could not prove ", desc)
    }
}

/// Prove a single linear inequality lin <= 0 on state st (by refuting -lin + 1 <= 0, i.e., lin >= 1)
pub fn xan_vc_prove_le(st: Val, lin: Val, desc: Val) -> Val {
    xan_vc_prove_by_refuting(st, cons(xan_lin_add(xan_lin_neg(lin), xan_lin_const(1)), al_at(st, 3)), desc)
}

/// Prove integer non-zero (v != 0) by refuting v = 0
pub fn xan_vc_prove_nz(st: Val, vid: Val, desc: Val) -> Val {
    xan_vc_prove_by_refuting(st, cons(xan_lin_var(vid), cons(xan_lin_var_c(vid, -1), al_at(st, 3))), desc)
}

/// Prove 0 <= idx < len for a vector/tuple access, labelling both VCs with the access description prefix.
// local
fn xan_vc_prove_index(st: Val, idx: Val, len_id: Val, what: Val) -> Val {
    xan_let_ok(
        (r1(xan_vc_prove_le(st, xan_lin_var_c(idx, -1), concat(what, " index >= 0"))))(),
        xan_vc_prove_le(r1, xan_lin_lt(idx, len_id), concat(what, " index < len"))
    )
}

/// Prove integer equality v1 = v2
pub fn xan_vc_prove_int_eq(st: Val, v1: Val, v2: Val, desc: Val) -> Val {
    xan_let_ok(
        (r1(xan_vc_prove_le(st, xan_lin_diff(v1, v2), desc)))(),
        xan_vc_prove_le(r1, xan_lin_diff(v2, v1), desc)
    )
}

/// Prove range lo <= vid <= hi
pub fn xan_vc_prove_range(st: Val, vid: Val, lo: Val, hi: Val, desc: Val) -> Val {
    xan_let_ok(
        (r1(xan_vc_prove_le(st, xan_lin_add(xan_lin_var_c(vid, -1), xan_lin_const(lo)), concat(desc, " >= ", lo.to_string()))))(),
        xan_vc_prove_le(r1, xan_lin_add(xan_lin_var(vid), xan_lin_const((0 - hi))), concat(desc, " <= ", hi.to_string()))
    )
}

/// Prove all states in a list are dead (used for proving any boolean condition!)
pub fn xan_vc_refute_all_states(sts: Val, desc: Val, vc_acc: Val, cert_acc: Val) -> Val {
    if sts.is_none() {
        cons(true, cons(vc_acc, cert_acc))
    } else {
        let st = head(sts);
        let r = xan_prove_refutation(al_at(st, 3), al_at(st, 4), al_at(st, 5), al_at(st, 0), al_at(st, 1));
        if al_eq(head(r), sym("ok")) {
            xan_vc_refute_all_states(tail(sts), desc, al_wrap((vc_acc + 1)), al_wrap((cert_acc + 1)))
        } else if al_eq(head(r), sym("kernel-err")) {
            cons(None, tail(r))
        } else {
            xan_err_cat("Verification failed: could not prove ", desc)
        }
    }
}

/// Filter out provably dead states from a list (with branch limit!)
pub fn xan_vc_prune_states(sts: Val, acc: Val) -> Val {
    if sts.is_none() {
        cons(true, reverse(acc))
    } else {
        let dr = xan_st_check_dead(head(sts));
        if al_eq(head(dr), sym("kernel-err")) {
            cons(None, tail(dr))
        } else if al_eq(head(dr), sym("dead")) {
            xan_vc_prune_states(tail(sts), acc)
        } else {
            xan_vc_prune_states(tail(sts), cons(tail(dr), acc))
        }
    }
}

/// Filter out provably dead (value, kind, state) evaluation branches using the kernel-gated refuter.
pub fn xan_vc_prune_branches(brs: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let br = head(brs);
        let dr = xan_st_check_dead(al_at(br, 2));
        if al_eq(head(dr), sym("kernel-err")) {
            cons(None, tail(dr))
        } else if al_eq(head(dr), sym("dead")) {
            xan_vc_prune_branches(tail(brs), acc)
        } else {
            xan_vc_prune_branches(tail(brs), cons(vec![al_at(br, 0), al_at(br, 1), tail(dr)], acc))
        }
    }
}

/// Does kind k occur in the kind list ks (exact `equal`, kinds may carry pattern or type text)?
pub fn xan_ev_kind_in_p(k: Val, ks: Val) -> Val {
    if ks.is_none() {
        None
    } else if (k == head(ks)) {
        true
    } else {
        xan_ev_kind_in_p(k, tail(ks))
    }
}

/// Are terms a and b provably equal on this path (identical ids, or a kernel-certified refutation of a != b)?
pub fn xan_ev_term_eq_p(st: Val, a: Val, b: Val) -> Val {
    if (a == b) {
        true
    } else if (!(xan_term_kind(a, al_at(st, 1)) == xan_term_kind(b, al_at(st, 1)))) {
        None
    } else {
        al_eq(head(xan_st_check_dead(xan_st_add_tne(st, a, b))), sym("dead"))
    }
}

/// Are two term-id lists of equal length pairwise provably equal on this path?
pub fn xan_ev_terms_eq_p(st: Val, as_: Val, bs: Val) -> Val {
    if (as_.is_none() && bs.is_none()) {
        true
    } else if (as_.is_none() || bs.is_none()) {
        None
    } else if al_truthy(&(xan_ev_term_eq_p(st, head(as_), head(bs)))) {
        xan_ev_terms_eq_p(st, tail(as_), tail(bs))
    } else {
        None
    }
}

/// Does the event log hold an event whose kind is in ks and whose terms are provably equal to tids?
pub fn xan_ev_logged_p(st: Val, ks: Val, tids: Val, evs: Val) -> Val {
    if evs.is_none() {
        None
    } else if (al_truthy(&(xan_ev_kind_in_p(al_at(head(evs), 0), ks))) &&
        al_truthy(&(xan_ev_terms_eq_p(st, al_at(head(evs), 1), tids)))) {
        true
    } else {
        xan_ev_logged_p(st, ks, tids, tail(evs))
    }
}

/// Append a path fact (never a runtime check) to the trap-event log in every mode, e.g. a `deriv` (r a b) entry.
pub fn xan_st_add_ev_fact(st: Val, kind: Val, tids: Val) -> Val {
    xan_st_with_evs(st, cons(vec![kind, tids], xan_st_evs(st)), xan_st_mode(st))
}

/// Record an `int-ok` fact for every validated i64 constructor argument: a payload or generic field read back from the
/// freshly built value is bound unvalidated, yet is that same integer term. The fact only ever justifies such an exact
/// read-back (xan-ev-int-ok-rb-p), never a term that is merely provably equal to the argument.
pub fn xan_st_add_int_facts(st: Val, aids: Val, aks: Val) -> Val {
    if (aids.is_none() || aks.is_none()) {
        st
    } else if al_truthy(&(xan_int_k_p(head(aks)))) {
        xan_st_add_int_facts(xan_st_add_ev_fact(st, sym("int-ok"), vec![head(aids)]), tail(aids), tail(aks))
    } else {
        xan_st_add_int_facts(st, tail(aids), tail(aks))
    }
}

/// Is term id x in the id list xs?
pub fn xan_ev_id_in_p(x: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (x == head(xs)) {
        true
    } else {
        xan_ev_id_in_p(x, tail(xs))
    }
}

/// Seed the integer-known id set with the terms of logged int/fix61/raw64 checks (runtime checks that executed).
pub fn xan_ev_int_seed(evs: Val, acc: Val) -> Val {
    if evs.is_none() {
        acc
    } else if al_truthy(&(xan_ev_kind_in_p(al_at(head(evs), 0), vec![sym("int"), sym("fix"), sym("raw")]))) {
        xan_ev_int_seed(tail(evs), cons(head(al_at(head(evs), 1)), acc))
    } else {
        xan_ev_int_seed(tail(evs), acc)
    }
}

/// Collect the argument term ids of the `int-ok` facts on this path (validated i64 constructor arguments).
pub fn xan_ev_int_ok_ids(evs: Val, acc: Val) -> Val {
    if evs.is_none() {
        acc
    } else if al_eq(al_at(head(evs), 0), sym("int-ok")) {
        xan_ev_int_ok_ids(tail(evs), cons(head(al_at(head(evs), 1)), acc))
    } else {
        xan_ev_int_ok_ids(tail(evs), acc)
    }
}

/// Is term tid an exact read-back of a validated i64 constructor argument (an `int-ok` id in oks)? Either that argument's
/// own term (a match binder on a constructor term binds the payload term itself) or a struct accessor applied directly to
/// an `smake` term whose accessed argument is one. Structural only: a term that is merely provably equal to such an
/// argument (through a requires equality that never ran, say) is not a read-back, so an unrelated constructor call on a
/// validated x can never stand in for an integer check on an unvalidated element (rev-1 R34 HIGH-2).
pub fn xan_ev_int_ok_rb_p(st: Val, tid: Val, oks: Val) -> Val {
    al_or(
        xan_ev_id_in_p(tid, oks),
        || {
            let d = (al_at(st, 1)).get(tid);
            if (!d.is_none()) {
                if al_eq(al_at(d, 0), sym("app")) {
                    if pairp(al_at(d, 1)) {
                        if al_eq(head(al_at(d, 1)), sym("sget")) {
                            if pairp(al_at(d, 2)) {
                                {
                                    let sd = (al_at(st, 1)).get(head(al_at(d, 2)));
                                    if (!sd.is_none()) {
                                        if al_eq(al_at(sd, 0), sym("app")) {
                                            if pairp(al_at(sd, 1)) {
                                                if al_eq(head(al_at(sd, 1)), sym("smake")) {
                                                    if al_eq(tail(al_at(sd, 1)), head(tail(al_at(d, 1)))) {
                                                        {
                                                            let aid = nth(tail(tail(al_at(d, 1))), al_at(sd, 2));
                                                            (if (!aid.is_none()) { xan_ev_id_in_p(aid, oks) } else { None })
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        }
    )
}

/// Add every derivation operand that is an exact int-ok read-back to an integer-known id set.
pub fn xan_ev_int_rb_seed(st: Val, evs: Val, oks: Val, acc: Val) -> Val {
    if evs.is_none() {
        acc
    } else if al_eq(al_at(head(evs), 0), sym("deriv")) {
        let ids = al_at(head(evs), 1);
        let a1 = if ((!(al_truthy(&(xan_ev_id_in_p(nth(1, ids), acc))))) &&
                al_truthy(&(xan_ev_int_ok_rb_p(st, nth(1, ids), oks)))) {
            cons(nth(1, ids), acc)
        } else {
            acc
        };
        let a2 = if ((!(al_truthy(&(xan_ev_id_in_p(nth(2, ids), a1))))) &&
                al_truthy(&(xan_ev_int_ok_rb_p(st, nth(2, ids), oks)))) {
            cons(nth(2, ids), a1)
        } else {
            a1
        };
        xan_ev_int_rb_seed(st, tail(evs), oks, a2)
    } else {
        xan_ev_int_rb_seed(st, tail(evs), oks, acc)
    }
}

/// One closure step over `deriv` (r a b) facts: r known gives a and b; a and b known give r.
pub fn xan_ev_int_step(k: Val, evs: Val) -> Val {
    if evs.is_none() {
        k
    } else {
        let e = head(evs);
        if (!(al_eq(al_at(e, 0), sym("deriv")))) {
            xan_ev_int_step(k, tail(evs))
        } else {
            let ids = al_at(e, 1);
            let r = nth(0, ids);
            let a = nth(1, ids);
            let b = nth(2, ids);
            let k1 = (if al_truthy(&(xan_ev_id_in_p(r, k))) { {
                let ka = (if al_truthy(&(xan_ev_id_in_p(a, k))) { k } else { cons(a, k) });
                if al_truthy(&(xan_ev_id_in_p(b, ka))) {
                    ka
                } else {
                    cons(b, ka)
                }
            } } else { (if (al_truthy(&(xan_ev_id_in_p(a, k))) && al_truthy(&(xan_ev_id_in_p(b, k)))) { cons(r, k) } else { k }) });
            xan_ev_int_step(k1, tail(evs))
        }
    }
}

/// Saturate the integer-known id set (each step only grows it; the ids are finite).
pub fn xan_ev_int_close(k: Val, evs: Val) -> Val {
    let k2 = xan_ev_int_step(k, evs);
    if (xan_proper_list_len(k2) == xan_proper_list_len(k)) {
        k
    } else {
        xan_ev_int_close(k2, evs)
    }
}

/// Does some id of k provably equal term tid on this path?
pub fn xan_ev_any_eq_p(st: Val, tid: Val, k: Val) -> Val {
    if k.is_none() {
        None
    } else if al_truthy(&(xan_ev_term_eq_p(st, tid, head(k)))) {
        true
    } else {
        xan_ev_any_eq_p(st, tid, tail(k))
    }
}

/// Is "term tid is an exact integer" established on this path? Either by a logged int, fix61 or raw64 check (on tid or a
/// provably equal term), closed under derivations, or by an exact read-back of a validated constructor argument (the
/// read-back term itself, or a derivation closed over such read-backs and checks). int-ok facts never close through
/// provable equality: an argument x that some constructor received is not an integer check on any term equal to x.
pub fn xan_ev_int_known_p(st: Val, tid: Val) -> Val {
    let evs = xan_st_evs(st);
    let kc = xan_ev_int_close(xan_ev_int_seed(evs, None), evs);
    if al_truthy(&(xan_ev_id_in_p(tid, kc))) {
        true
    } else {
        let oks = xan_ev_int_ok_ids(evs, None);
        if ((!oks.is_none()) && al_truthy(&(xan_ev_int_ok_rb_p(st, tid, oks)))) {
            true
        } else if ((!oks.is_none()) &&
            al_truthy(&(xan_ev_id_in_p(tid, xan_ev_int_close(xan_ev_int_rb_seed(st, evs, oks, kc), evs))))) {
            true
        } else {
            xan_ev_any_eq_p(st, tid, kc)
        }
    }
}

/// Is term tid integer-known from exact read-backs alone (an int-ok read-back, or a derivation closed over such
/// read-backs only), with no logged check and no provable equality involved?
pub fn xan_ev_int_rb_known_p(st: Val, tid: Val, oks: Val) -> Val {
    al_or(
        xan_ev_int_ok_rb_p(st, tid, oks),
        || xan_ev_id_in_p(tid, xan_ev_int_close(xan_ev_int_rb_seed(st, xan_st_evs(st), oks, None), xan_st_evs(st)))
    )
}

/// Can this runtime check never trap? An integer check on an exact read-back of a validated constructor argument (or on a
/// derivation over such read-backs), a two-operand numeric check on two of them, or a fix61/raw64 check on one whose range
/// is provable. Such a vacuous check is no trap event, so normal mode never logs it: re-reading x out of a constructor of x
/// tests nothing, and must never stand in for a real check on another term that a requires equality equates with x
/// (rev-1 R34 HIGH-2). In check mode the same check is still justified through xan-ev-int-known-p.
pub fn xan_ev_vacuous_p(st: Val, kind: Val, tids: Val) -> Val {
    let oks = xan_ev_int_ok_ids(xan_st_evs(st), None);
    if oks.is_none() {
        None
    } else if al_eq(kind, sym("int")) {
        xan_ev_int_rb_known_p(st, head(tids), oks)
    } else if (al_eq(kind, sym("num2")) || al_eq(kind, sym("num2d")) || al_eq(kind, sym("num2i"))) {
        if al_truthy(&(xan_ev_int_rb_known_p(st, head(tids), oks))) {
            xan_ev_int_rb_known_p(st, head(tail(tids)), oks)
        } else {
            None
        }
    } else if (al_eq(kind, sym("fix")) || al_eq(kind, sym("raw"))) {
        if al_truthy(&(xan_ev_int_rb_known_p(st, head(tids), oks))) {
            head(if al_eq(kind, sym("fix")) {
                xan_vc_prove_range(st, head(tids), xan_fx_min(), xan_fx_max(), "vacuous fix61 check")
            } else {
                xan_vc_prove_range(st, head(tids), xan_i64_raw_min(), xan_i64_raw_max(), "vacuous raw64 check")
            })
        } else {
            None
        }
    } else {
        None
    }
}

/// Error for a runtime check that the other body never performed (so one body may trap where the other returns); the
/// equivalence driver prefixes the function name.
pub fn xan_ev_fail(kind: Val) -> Val {
    cons(
        None,
        concat("runtime check (", format_sexp(kind), ") performed by one body is missing from the other, so one may trap where the other returns")
    )
}

/// Justify one check-mode event: an identical-kind logged event on provably equal terms, an integer check implied
/// by a logged integer/range check (two known-integer operands never trap: a divisor was proved nonzero on this path),
/// or a fix61/raw64 range provable from the path once integrality is known.
pub fn xan_ev_justify(st: Val, kind: Val, tids: Val) -> Val {
    if al_truthy(&(xan_ev_logged_p(st, (if al_eq(kind, sym("raw")) { vec![sym("raw"), sym("fix")] } else { vec![kind] }), tids, xan_st_evs(st)))) {
        cons(true, st)
    } else if (al_eq(kind, sym("int")) && al_truthy(&(xan_ev_int_known_p(st, head(tids))))) {
        cons(true, st)
    } else if ((al_eq(kind, sym("num2")) || al_eq(kind, sym("num2d")) || al_eq(kind, sym("num2i"))) &&
        al_truthy(&(xan_ev_int_known_p(st, head(tids)))) &&
        al_truthy(&(xan_ev_int_known_p(st, head(tail(tids)))))) {
        cons(true, st)
    } else if ((al_eq(kind, sym("fix")) || al_eq(kind, sym("raw"))) &&
        al_truthy(&(xan_ev_int_known_p(st, head(tids))))) {
        let r = if al_eq(kind, sym("fix")) {
            xan_vc_prove_range(st, head(tids), xan_fx_min(), xan_fx_max(), "equivalence fix61 check")
        } else {
            xan_vc_prove_range(st, head(tids), xan_i64_raw_min(), xan_i64_raw_max(), "equivalence raw64 check")
        };
        if al_truthy(&(head(r))) {
            r
        } else {
            xan_ev_fail(kind)
        }
    } else {
        xan_ev_fail(kind)
    }
}

/// Record (normal mode), justify (check mode) or ignore (mode 'off) one runtime-check event on a path state; a check that
/// can never trap (xan-ev-vacuous-p) is not recorded.
pub fn xan_st_event(st: Val, kind: Val, tids: Val) -> Val {
    let m = xan_st_mode(st);
    if m.is_none() {
        if al_truthy(&(xan_ev_vacuous_p(st, kind, tids))) {
            cons(true, st)
        } else {
            cons(true, xan_st_with_evs(st, cons(vec![kind, tids], xan_st_evs(st)), None))
        }
    } else if al_eq(m, sym("off")) {
        cons(true, st)
    } else {
        xan_ev_justify(st, kind, tids)
    }
}

/// Silence event logging/checking on a state (contract evaluation is never executed by compiled code).
pub fn xan_st_ev_off(st: Val) -> Val {
    xan_st_with_evs(st, xan_st_evs(st), sym("off"))
}

/// Restore the trap-event log and mode of `from` onto `st` after a silenced contract evaluation.
pub fn xan_st_ev_restore(st: Val, from: Val) -> Val {
    xan_st_with_evs(st, xan_st_evs(from), xan_st_mode(from))
}

/// Restore the trap-event log and mode of `from` onto every state in a list.
pub fn xan_st_ev_restore_list(sts: Val, from: Val, acc: Val) -> Val {
    if sts.is_none() {
        reverse(acc)
    } else {
        xan_st_ev_restore_list(tail(sts), from, cons(xan_st_ev_restore(head(sts), from), acc))
    }
}

/// Reset each (env . state) pair to an empty trap-event log in normal mode (the entry state after a silenced requires).
pub fn xan_st_ev_reset_ests(ests: Val, acc: Val) -> Val {
    if ests.is_none() {
        reverse(acc)
    } else {
        xan_st_ev_reset_ests(tail(ests), cons(cons(head(head(ests)), xan_st_with_evs(tail(head(ests)), None, None)), acc))
    }
}

/// Global VC Environment accessors
/// genv = (vec smap dmap vmap fnmap tsigs cg cur-fn cur-p-ids cur-decs cur-adt-ps inline-depth sopmap tctx)
/// Return the struct declarations map from the global VC environment.
pub fn xan_ge_smap(g: Val) -> Val {
    al_at(g, 0)
}

/// Return the ADT data declarations map from the global VC environment.
pub fn xan_ge_dmap(g: Val) -> Val {
    al_at(g, 1)
}

/// Return the ADT variant-to-declaration map from the global VC environment.
pub fn xan_ge_vmap(g: Val) -> Val {
    al_at(g, 2)
}

/// Return the parsed defun declarations map from the global VC environment.
pub fn xan_ge_fnmap(g: Val) -> Val {
    al_at(g, 3)
}

/// Return the verified typed function signatures map from the global VC environment.
pub fn xan_ge_tsigs(g: Val) -> Val {
    al_at(g, 4)
}

/// Return the pure function call graph from the global VC environment.
pub fn xan_ge_cg(g: Val) -> Val {
    al_at(g, 5)
}

/// Return the currently verified function name (or nil in contract/equiv contexts to disable self-IH).
pub fn xan_ge_cur_fn(g: Val) -> Val {
    al_at(g, 6)
}

/// Return the symbolic parameter term IDs of the currently verified function.
pub fn xan_ge_cur_pids(g: Val) -> Val {
    al_at(g, 7)
}

/// Return the evaluated entry decreases-measure term IDs for the currently verified recursive function.
pub fn xan_ge_cur_decs(g: Val) -> Val {
    al_at(g, 8)
}

/// Return the (param-index . term-id) list of ADT parameters used for structural termination.
pub fn xan_ge_cur_adts(g: Val) -> Val {
    al_at(g, 9)
}

/// Return the current non-recursive callee inlining depth (capped at 4).
pub fn xan_ge_idepth(g: Val) -> Val {
    al_at(g, 10)
}

/// Return the struct operator lookup table (make-S, S-f, S-with-f) from the global VC environment.
pub fn xan_ge_sopmap(g: Val) -> Val {
    al_at(g, 11)
}

/// Return the type resolution context (vec tmap norm-amap tp-bind tp-set ep-set) from the global VC environment.
pub fn xan_ge_tctx(g: Val) -> Val {
    al_at(g, 12)
}

/// Return type parameter kinds for annotations in the current function's expressions.
pub fn xan_ge_tparams(g: Val) -> Val {
    let tc = al_vec_get_or(g, 12, None);
    if tc.is_none() {
        None
    } else {
        al_at(tc, 2)
    }
}

/// Change lexical type scope when entering a callee while preserving the verification context.
pub fn xan_ge_with_scope(g: Val, depth: Val, tp_bind: Val) -> Val {
    let otctx = al_vec_get_or(g, 12, None);
    let ntctx = if otctx.is_none() {
        None
    } else {
        vec![al_at(otctx, 0), al_at(otctx, 1), tp_bind, al_at(otctx, 3), al_at(otctx, 4)]
    };
    vec![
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
}

/// Clone the global VC environment for inlining a callee with updated depth and callee type context.
pub fn xan_ge_with_inline(g: Val, d: Val, new_tctx: Val) -> Val {
    vec![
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
}

/// Clone the global VC environment for verifying a lambda body with self-recursion IH disabled.
pub fn xan_ge_for_lambda(g: Val) -> Val {
    vec![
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
}

/// Constrain vlen(vid) = n exactly (a literal or fixed-arity vector/tuple term).
pub fn xan_st_assume_vlen(st: Val, vid: Val, n: Val) -> Val {
    let lr = xan_st_vlen(st, vid);
    xan_st_add_eq_int(tail(lr), xan_lin_add(xan_lin_var(head(lr)), xan_lin_const((0 - n))))
}

/// Constrain vlen(vid) = N for a fixed-arity (tuple T1 ... TN) symbolic term.
pub fn xan_st_assume_tuple_len(st: Val, vid: Val, tk: Val) -> Val {
    xan_st_assume_vlen(st, vid, xan_proper_list_len(tail(tk)))
}

/// Resolve a raw type expression inside a function body (bind/mv-let/lambda) into (expanded-type . kind).
pub fn xan_vc_resolve_local_kind(raw_ty: Val, genv: Val, allow_val: Val, ctx: Val) -> Val {
    let tctx = xan_ge_tctx(genv);
    let tmap = al_at(tctx, 0);
    let norm_amap = al_at(tctx, 1);
    let tp_bind = al_at(tctx, 2);
    let tp_set = al_at(tctx, 3);
    let ep_set = al_at(tctx, 4);
    xan_let_ok(
        (exp(
            if al_truthy(&(allow_val)) {
                xan_resolve_ret_type_expr(raw_ty, tmap, norm_amap, tp_set, ep_set, ctx)
            } else {
                xan_resolve_type_expr(raw_ty, tmap, norm_amap, tp_set, ep_set, ctx)
            }
        ))(),
        (if al_truthy(&(xan_type_mentions_future_p(exp, xan_ge_smap(genv), xan_ge_dmap(genv), HashMap::new()))) { cons(
            None,
            concat("Verification error in ", ctx, ": future / (future T) is impure concurrency and fails closed")
        ) } else { {
            let k = xan_type_kind(exp, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind);
            if k.is_none() {
                cons(None, concat("Unmodeled type in ", ctx, ": ", exp.to_string()))
            } else {
                cons(true, cons(exp, k))
            }
        } })
    )
}

/// Build type-param binding map from formal tparams and actual type-arg kinds
pub fn xan_bind_tparams(tps: Val, ks: Val, m: Val) -> Val {
    if (tps.is_none() || ks.is_none()) {
        m
    } else {
        xan_bind_tparams(tail(tps), tail(ks), map_put(m, head(tps), head(ks)))
    }
}

/// Unify formal type expression against actual kind to infer polymorphic type parameters (an unvalidated actual
/// binds through its validated shape; trust is tracked on values, never inside type arguments).
pub fn xan_unify_one(fty0: Val, ak0: Val, tp_set: Val, bind: Val) -> Val {
    let ak = xan_strip_utd(ak0);
    let fty = xan_t12_fty_base(fty0);
    if (symbolp(fty) && tp_set.contains_key(fty)) {
        if bind.contains_key(fty) {
            let prev = bind.get(fty);
            if al_truthy(&(xan_kind_compat_p(ak, prev))) {
                cons(true, bind)
            } else if (al_truthy(&(xan_t12_ref_k_p(prev))) &&
                al_truthy(&(xan_kind_compat_p(ak, xan_t12_ref_k_base(prev))))) {
                cons(true, bind)
            } else if (al_eq(prev, sym("empty-list")) && al_truthy(&(xan_list_kind_p(ak)))) {
                cons(true, map_put(bind, fty, ak))
            } else if (al_eq(prev, sym("null")) &&
                (al_truthy(&(xan_list_kind_p(ak))) ||
                    al_truthy(&(xan_opt_kind_p(ak))) ||
                    al_eq(ak, sym("bool")))) {
                cons(true, map_put(bind, fty, ak))
            } else {
                cons(None, None)
            }
        } else {
            cons(true, map_put(bind, fty, ak))
        }
    } else if (pairp(fty) && al_truthy(&(xan_proper_list_p(fty))) && symbolp(head(fty))) {
        let hs = string_downcase(head(fty).to_string());
        let n = xan_proper_list_len(fty);
        if ((hs == "?") && (n == 2)) {
            if al_truthy(&(xan_opt_kind_p(ak))) {
                xan_unify_one(head(tail(fty)), tail(ak), tp_set, bind)
            } else if al_eq(ak, sym("null")) {
                cons(true, bind)
            } else {
                xan_unify_one(head(tail(fty)), ak, tp_set, bind)
            }
        } else if ((hs == "tuple") && (n >= 2) && al_truthy(&(xan_tuple_kind_p(ak)))) {
            xan_unify_list(tail(fty), tail(ak), tp_set, bind)
        } else if ((hs == "values") && (n >= 2) && al_truthy(&(xan_values_kind_p(ak)))) {
            xan_unify_list(tail(fty), tail(ak), tp_set, bind)
        } else if ((hs == "list") && (n == 2) && pairp(ak) && al_eq(head(ak), sym("list"))) {
            xan_unify_one(head(tail(fty)), tail(ak), tp_set, bind)
        } else if ((hs == "pid") && (n == 2) && pairp(ak) && al_eq(head(ak), sym("pid"))) {
            xan_unify_one(head(tail(fty)), tail(ak), tp_set, bind)
        } else if ((hs == "or") &&
            (n >= 3) &&
            al_truthy(&(xan_union_kind_p(ak))) &&
            (xan_proper_list_len(tail(fty)) == xan_proper_list_len(tail(ak)))) {
            xan_unify_list(tail(fty), tail(ak), tp_set, bind)
        } else if (((hs == "vec") || (hs == "!vec")) && (n == 2) && pairp(ak) && al_eq(head(ak), sym("vec"))) {
            xan_unify_one(head(tail(fty)), tail(ak), tp_set, bind)
        } else if ((hs == "pvec") && (n == 2) && pairp(ak) && al_eq(head(ak), sym("pvec"))) {
            xan_unify_one(head(tail(fty)), tail(ak), tp_set, bind)
        } else if (((hs == "map") || (hs == "!map")) &&
            (n == 3) &&
            pairp(ak) &&
            al_eq(head(ak), sym("map")) &&
            pairp(tail(ak))) {
            xan_let_ok(
                (b1(xan_unify_one(nth(1, fty), head(tail(ak)), tp_set, bind)))(),
                xan_unify_one(nth(2, fty), tail(tail(ak)), tp_set, b1)
            )
        } else if ((hs == "pair") && (n == 3) && pairp(ak) && al_eq(head(ak), sym("pair")) && pairp(tail(ak))) {
            xan_let_ok(
                (b1(xan_unify_one(nth(1, fty), head(tail(ak)), tp_set, bind)))(),
                xan_unify_one(nth(2, fty), tail(tail(ak)), tp_set, b1)
            )
        } else if ((hs == "fn") &&
            ((n == 3) || (n == 4)) &&
            al_truthy(&(xan_proper_list_p(nth(1, fty)))) &&
            pairp(ak) &&
            (al_eq(head(ak), sym("fn")) || al_eq(head(ak), sym("fn-eff")))) {
            let ak_body = (if al_eq(head(ak), sym("fn-eff")) { tail(tail(ak)) } else { tail(ak) });
            if pairp(ak_body) {
                xan_let_ok(
                    (b1(xan_unify_list(nth(1, fty), head(ak_body), tp_set, bind)))(),
                    xan_unify_one(nth(2, fty), tail(ak_body), tp_set, b1)
                )
            } else {
                cons(true, bind)
            }
        } else if (pairp(ak) &&
            (al_eq(head(ak), sym("struct")) || al_eq(head(ak), sym("data"))) &&
            al_eq(head(fty), head(tail(ak)))) {
            xan_unify_list(tail(fty), tail(tail(ak)), tp_set, bind)
        } else {
            cons(true, bind)
        }
    } else {
        cons(true, bind)
    }
}

/// Pointwise-unify formal field types against actual argument kinds to infer generic type parameters.
pub fn xan_unify_list(ftys: Val, aks: Val, tp_set: Val, bind: Val) -> Val {
    if (ftys.is_none() && aks.is_none()) {
        cons(true, bind)
    } else if (ftys.is_none() || aks.is_none()) {
        cons(None, None)
    } else {
        xan_let_ok(
            (r(xan_unify_one(head(ftys), head(aks), tp_set, bind)))(),
            xan_unify_list(tail(ftys), tail(aks), tp_set, r)
        )
    }
}

/// Extract the list of raw field type expressions from (field-name . field-type) specs.
pub fn xan_extract_field_types(fspecs: Val, acc: Val) -> Val {
    if fspecs.is_none() {
        reverse(acc)
    } else {
        xan_extract_field_types(tail(fspecs), cons(tail(head(fspecs)), acc))
    }
}

/// Resolve every formal type parameter against a unification map, failing if any remains unconstrained.
pub fn xan_resolve_tp_args(tps: Val, bind: Val, acc: Val) -> Val {
    if tps.is_none() {
        cons(true, reverse(acc))
    } else if bind.contains_key(head(tps)) {
        xan_resolve_tp_args(tail(tps), bind, cons(bind.get(head(tps)), acc))
    } else {
        cons(None, None)
    }
}

/// Lookup struct op kind: returns nil or (vec 'make sname) | (vec 'get sname fidx fty) | (vec 'with sname fidx fty)
pub fn xan_lookup_struct_op(sym_2: Val, smap: Val, snames: Val) -> Val {
    if snames.is_none() {
        None
    } else {
        let sn = head(snames);
        let sstr = string_downcase(sn.to_string());
        let srec = smap.get(sn);
        let fields = al_at(srec, 1);
        if al_eq(sym_2, sym_2(concat("make-", sstr))) {
            vec![sym("make"), sn, srec]
        } else {
            let fr = xan_lookup_struct_field_op(sym_2, sstr, sn, srec, fields, 0);
            if (!fr.is_none()) {
                fr
            } else {
                xan_lookup_struct_op(sym_2, smap, tail(snames))
            }
        }
    }
}

/// Match a symbol against a struct's generated field accessor (S-f) or updater (S-with-f) names.
pub fn xan_lookup_struct_field_op(sym_2: Val, sstr: Val, sn: Val, srec: Val, fields: Val, idx: Val) -> Val {
    if fields.is_none() {
        None
    } else {
        let f = head(fields);
        let fstr = string_downcase(head(f).to_string());
        if al_eq(sym_2, sym_2(concat(sstr, "-", fstr))) {
            vec![sym("get"), sn, srec, idx, tail(f)]
        } else if al_eq(sym_2, sym_2(concat(sstr, "-with-", fstr))) {
            vec![sym("with"), sn, srec, idx, tail(f)]
        } else {
            xan_lookup_struct_field_op(sym_2, sstr, sn, srec, tail(fields), al_wrap((idx + 1)))
        }
    }
}

/// Evaluate a list of argument expressions sequentially across branches
/// Returns (cons t (list (vec arg-ids arg-kinds st))) | (cons nil err)
/// Evaluate argument expressions with optional per-argument expected kinds (bidirectional inference)
pub fn xan_vc_eval_args_typed(args: Val, exp_ks: Val, env: Val, st: Val, genv: Val) -> Val {
    xan_vc_eval_args_typed_loop(args, exp_ks, env, vec![vec![None, None, st]], genv)
}

/// Sequentially symbolically evaluate argument expressions across live branches with a 128-branch explosion cap.
pub fn xan_vc_eval_args_typed_loop(args: Vec<Val>, exp_ks: Vec<Val>, env: Val, acc_brs: Val, genv: Val) -> Val {
    if args.is_none() {
        cons(true, xan_vc_rev_arg_brs(acc_brs, None))
    } else {
        let ek = al_list_head_or(exp_ks, None);
        let next_eks = (if pairp(exp_ks) { tail(exp_ks) } else { None });
        xan_let_ok(
            (r(xan_vc_eval_args_step_k(head(args), ek, env, acc_brs, genv, None)))(),
            if (xan_proper_list_len(r) > 128) {
                cons(None, "Verification failed: branch explosion limit (128) exceeded")
            } else {
                xan_vc_eval_args_typed_loop(tail(args), next_eks, env, r, genv)
            }
        )
    }
}

/// Evaluate one argument expression with its expected kind across all currently accumulated branches.
pub fn xan_vc_eval_args_step_k(arg: Val, ek: Val, env: Val, brs: Val, genv: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        xan_let_ok(
            (er(xan_vc_eval(arg, env, al_at(b, 2), genv, ek)))(nacc(xan_vc_append_arg_results(er, al_at(b, 0), al_at(b, 1), acc))),
            xan_vc_eval_args_step_k(arg, ek, env, tail(brs), genv, nacc)
        )
    }
}

/// Derive bidirectional expected field kinds for an ADT constructor call from an outer expected data kind.
pub fn xan_vc_expected_adt_arg_ks(cname: Val, genv: Val, exp_k: Val) -> Val {
    let vrec = xan_ge_vmap(genv).get(cname);
    let dname = al_at(vrec, 0);
    let fspecs = al_at(vrec, 2);
    if (pairp(exp_k) && al_eq(head(exp_k), sym("data")) && al_eq(head(tail(exp_k)), dname)) {
        let drec = xan_ge_dmap(genv).get(dname);
        let tp_bind = xan_bind_tparams(al_at(drec, 0), tail(tail(exp_k)), HashMap::new());
        let fkr = xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind, None);
        if al_truthy(&(head(fkr))) {
            tail(fkr)
        } else {
            None
        }
    } else {
        None
    }
}

/// Derive bidirectional expected field kinds for a make-S call from an outer expected struct kind.
pub fn xan_vc_expected_struct_arg_ks(sinfo: Val, genv: Val, exp_k: Val) -> Val {
    if al_eq(al_at(sinfo, 0), sym("make")) {
        let sn = al_at(sinfo, 1);
        let srec = al_at(sinfo, 2);
        let fspecs = al_at(srec, 1);
        if (pairp(exp_k) && al_eq(head(exp_k), sym("struct")) && al_eq(head(tail(exp_k)), sn)) {
            let tp_bind = xan_bind_tparams(al_at(srec, 0), tail(tail(exp_k)), HashMap::new());
            let fkr = xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind, None);
            if al_truthy(&(head(fkr))) {
                tail(fkr)
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Symbolically evaluate a call's argument list without bidirectional expected kinds.
pub fn xan_vc_eval_args(args: Val, env: Val, st: Val, genv: Val) -> Val {
    xan_vc_eval_args_typed(args, None, env, st, genv)
}

/// Untyped-expectation sequential argument evaluator enforcing the 128-branch cap.
pub fn xan_vc_eval_args_loop(args: Val, env: Val, acc_brs: Val, genv: Val) -> Val {
    if args.is_none() {
        cons(true, xan_vc_rev_arg_brs(acc_brs, None))
    } else {
        xan_let_ok(
            (r(xan_vc_eval_args_step(head(args), env, acc_brs, genv, None)))(),
            if (xan_proper_list_len(r) > 128) {
                cons(None, "Verification failed: branch explosion limit (128) exceeded")
            } else {
                xan_vc_eval_args_loop(tail(args), env, r, genv)
            }
        )
    }
}

/// Reverse accumulated per-branch argument ID and kind lists back into left-to-right argument order.
pub fn xan_vc_rev_arg_brs(brs: Val, acc: Val) -> Val {
    if brs.is_none() {
        reverse(acc)
    } else {
        let b = head(brs);
        xan_vc_rev_arg_brs(tail(brs), cons(vec![reverse(al_at(b, 0)), reverse(al_at(b, 1)), al_at(b, 2)], acc))
    }
}

/// Evaluate one argument expression without an expected kind across all current branches.
pub fn xan_vc_eval_args_step(arg: Val, env: Val, brs: Val, genv: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        xan_let_ok(
            (er(xan_vc_eval(arg, env, al_at(b, 2), genv, None)))(nacc(xan_vc_append_arg_results(er, al_at(b, 0), al_at(b, 1), acc))),
            xan_vc_eval_args_step(arg, env, tail(brs), genv, nacc)
        )
    }
}

/// Extend accumulated argument ID/kind prefixes with each branch, rejecting multi-value (values ...) args.
pub fn xan_vc_append_arg_results(res_brs: Val, prev_ids: Val, prev_ks: Val, acc: Val) -> Val {
    if res_brs.is_none() {
        cons(true, acc)
    } else {
        let rb = head(res_brs);
        if al_truthy(&(xan_values_kind_p(al_at(rb, 1)))) {
            cons(None, "Multi-value (values ...) cannot be used in a single-value argument position")
        } else {
            xan_vc_append_arg_results(tail(res_brs), prev_ids, prev_ks, cons(vec![cons(al_at(rb, 0), prev_ids), cons(al_at(rb, 1), prev_ks), al_at(rb, 2)], acc))
        }
    }
}

/// Prove predicate pred holds on state st -> (cons t st-bumped) | (cons nil err)
pub fn xan_vc_prove_pred(pred: Val, env: Val, st: Val, genv: Val, desc: Val) -> Val {
    xan_let_ok(
        (cr(xan_vc_eval_cond(pred, env, st, genv)))(),
        {
            let fsts = tail(cr);
            xan_let_ok(
                (counts(xan_vc_refute_all_states(fsts, desc, 0, 0)))(),
                cons(true, xan_st_bump_vc(st, (if (head(counts) == 0) { 1 } else { head(counts) }), tail(counts)))
            )
        }
    )
}

/// Assume predicate pred holds on a list of states -> (cons t true-states) | (cons nil err)
pub fn xan_vc_assume_pred_list(pred: Val, env: Val, sts: Val, genv: Val, acc: Val) -> Val {
    if sts.is_none() {
        xan_vc_prune_states(reverse(acc), None)
    } else {
        xan_let_ok(
            (cr(xan_vc_eval_cond(pred, env, head(sts), genv)))(),
            xan_vc_assume_pred_list(pred, env, tail(sts), genv, xan_rev_append(head(cr), acc))
        )
    }
}

/// Progressively assume a sequence of contract precondition predicates, pruning dead states after each.
pub fn xan_vc_assume_preds(preds: Val, env: Val, sts: Val, genv: Val) -> Val {
    if preds.is_none() {
        cons(true, sts)
    } else {
        xan_let_ok(
            (r(xan_vc_assume_pred_list(head(preds), env, sts, genv, None)))(),
            xan_vc_assume_preds(tail(preds), env, r, genv)
        )
    }
}

/// Prove every predicate in a contract clause list (requires or ensures) holds on a symbolic state.
pub fn xan_vc_prove_preds_on_st(preds: Val, env: Val, st: Val, genv: Val, ctx: Val) -> Val {
    if preds.is_none() {
        cons(true, st)
    } else {
        xan_let_ok(
            (r(xan_vc_prove_pred(head(preds), env, st, genv, ctx)))(),
            xan_vc_prove_preds_on_st(tail(preds), env, r, genv, ctx)
        )
    }
}

/// Evaluate a condition expression into (cons t (cons true-states false-states)) | (cons nil err)
pub fn xan_vc_eval_cond(expr: Val, env: Val, st: Val, genv: Val) -> Val {
    if al_eq(expr, true) {
        cons(true, cons(vec![st], None))
    } else if expr.is_none() {
        cons(true, cons(None, vec![st]))
    } else if symbolp(expr) {
        if (!env.contains_key(expr)) {
            xan_err_cat("Unbound variable in condition: ", expr.to_string())
        } else {
            let bk = env.get(expr);
            let vid = head(bk);
            let k = tail(bk);
            if al_eq(k, sym("null")) {
                cons(true, cons(None, vec![st]))
            } else if (!al_truthy(&(xan_boolish_kind_p(k)))) {
                xan_err_cat("Non-bool variable used as condition: ", expr.to_string())
            } else {
                xan_let_ok(
                    (t_pr(xan_vc_prune_states(vec![xan_st_add_tne(st, vid, xan_st_false_id())], None)))(f_pr(xan_vc_prune_states(vec![xan_st_add_teq(st, vid, xan_st_false_id())], None))),
                    cons(true, cons(t_pr, f_pr))
                )
            }
        }
    } else if (pairp(expr) && al_truthy(&(xan_proper_list_p(expr))) && symbolp(head(expr))) {
        let hd = head(expr);
        let args = tail(expr);
        let alen = xan_proper_list_len(args);
        if env.contains_key(hd) {
            cons(
                None,
                concat("Hygiene violation: cannot call local variable '", hd.to_string(), "' in condition")
            )
        } else if al_eq(hd, sym("not")) {
            if (!(alen == 1)) {
                xan_err_cat("Arity error: 'not' expects 1 argument, got ", alen.to_string())
            } else {
                xan_let_ok((r(xan_vc_eval_cond(head(args), env, st, genv)))(), cons(true, cons(tail(r), head(r))))
            }
        } else if al_eq(hd, sym("and")) {
            xan_vc_cond_and(args, env, vec![st], None, genv)
        } else if al_eq(hd, sym("or")) {
            xan_vc_cond_or(args, env, None, vec![st], genv)
        } else if (al_eq(hd, sym("<")) ||
            al_eq(hd, sym("<=")) ||
            al_eq(hd, sym(">")) ||
            al_eq(hd, sym(">=")) ||
            al_eq(hd, sym("=")) ||
            al_eq(hd, sym("fx<")) ||
            al_eq(hd, sym("fx<=")) ||
            al_eq(hd, sym("fx>")) ||
            al_eq(hd, sym("fx>=")) ||
            al_eq(hd, sym("fx="))) {
            if (!(alen == 2)) {
                cons(
                    None,
                    concat("Arity error: '", hd.to_string(), "' expects 2 arguments, got ", alen.to_string())
                )
            } else {
                let is_fx = (
                    al_eq(hd, sym("fx<")) ||
                    (
                        al_eq(hd, sym("fx<=")) ||
                        (al_eq(hd, sym("fx>")) || (al_eq(hd, sym("fx>=")) || al_eq(hd, sym("fx="))))
                    )
                );
                xan_let_ok(
                    (ar(xan_vc_eval_args(args, env, st, genv)))(),
                    xan_vc_cond_cmp_brs(hd, is_fx, ar, None, None)
                )
            }
        } else if al_eq(hd, sym("equal")) {
            if (!(alen == 2)) {
                xan_err_cat("Arity error: 'equal' expects 2 arguments, got ", alen.to_string())
            } else {
                xan_let_ok(
                    (ar(xan_vc_eval_args(args, env, st, genv)))(),
                    xan_vc_cond_equal_brs(ar, genv, None, None)
                )
            }
        } else if al_eq(hd, sym("eq")) {
            if (!(alen == 2)) {
                xan_err_cat("Arity error: 'eq' expects 2 arguments, got ", alen.to_string())
            } else {
                xan_let_ok((ar(xan_vc_eval_args(args, env, st, genv)))(), xan_vc_cond_eq_brs(ar, None, None))
            }
        } else if (al_eq(hd, sym("null")) || al_eq(hd, sym("pairp"))) {
            if (!(alen == 1)) {
                cons(None, concat("Arity error: '", hd.to_string(), "' expects 1 argument, got ", alen.to_string()))
            } else {
                xan_let_ok(
                    (ar(xan_vc_eval(head(args), env, st, genv, None)))(),
                    xan_vc_cond_list_pred(hd, ar, None, None)
                )
            }
        } else if al_eq(hd, sym("fixnump")) {
            if (!(alen == 1)) {
                cons(None, concat("Arity error: 'fixnump' expects 1 argument, got ", alen.to_string()))
            } else {
                xan_let_ok(
                    (ar(xan_vc_eval(head(args), env, st, genv, None)))(),
                    xan_vc_cond_fixnump(ar, None, None)
                )
            }
        } else if al_truthy(&(xan_type_pred_op_p(hd))) {
            if (!(alen == 1)) {
                cons(None, concat("Arity error: '", hd.to_string(), "' expects 1 argument, got ", alen.to_string()))
            } else {
                xan_let_ok(
                    (ar(xan_vc_eval(head(args), env, st, genv, None)))(),
                    xan_vc_cond_type_pred(hd, ar, None, None)
                )
            }
        } else if (al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) {
            if (alen < 2) {
                cons(None, concat("Malformed ", hd.to_string(), " in condition"))
            } else {
                xan_let_ok(
                    (br(xan_vc_eval_let_binds(head(args), env, vec![cons(env, st)], al_eq(hd, sym("let*")), genv)))(),
                    xan_vc_cond_over_env_sts(tail(args), br, genv, None, None)
                )
            }
        } else {
            xan_let_ok(
                (er(xan_vc_eval(expr, env, st, genv, sym("bool"))))(),
                xan_vc_cond_from_bool_brs(er, None, None)
            )
        }
    } else {
        cons(None, "Unsupported expression in boolean condition")
    }
}

/// Extract bare states from a list of (env . state) pairs.
pub fn xan_vc_ests_states(ests: Val, acc: Val) -> Val {
    if ests.is_none() {
        reverse(acc)
    } else {
        xan_vc_ests_states(tail(ests), cons(tail(head(ests)), acc))
    }
}

/// Symbolically split states across short-circuiting (and ...), narrowing non-null vars across conjuncts.
pub fn xan_vc_cond_and_ests(args: Val, tests: Val, fsts: Val, genv: Val) -> Val {
    if (args.is_none() || tests.is_none()) {
        cons(true, cons(xan_vc_ests_states(tests, None), fsts))
    } else {
        xan_let_ok(
            (r(xan_vc_cond_map_ests(head(args), tests, genv, None, None)))(),
            xan_vc_cond_and_ests(tail(args), head(r), xan_append_fast(fsts, xan_vc_ests_states(tail(r), None)), genv)
        )
    }
}

/// Symbolically split states across short-circuiting (and ...), collecting surviving true and false path sets.
pub fn xan_vc_cond_and(args: Val, env: Val, tsts: Val, fsts: Val, genv: Val) -> Val {
    xan_vc_cond_and_ests(args, xan_vc_tag_env(env, tsts, None), fsts, genv)
}

/// Symbolically split states across short-circuiting (or ...), narrowing non-null vars across falsy disjuncts.
pub fn xan_vc_cond_or_ests(args: Val, tsts: Val, fests: Val, genv: Val) -> Val {
    if (args.is_none() || fests.is_none()) {
        cons(true, cons(tsts, xan_vc_ests_states(fests, None)))
    } else {
        xan_let_ok(
            (r(xan_vc_cond_map_ests(head(args), fests, genv, None, None)))(),
            xan_vc_cond_or_ests(tail(args), xan_append_fast(tsts, xan_vc_ests_states(head(r), None)), tail(r), genv)
        )
    }
}

/// Symbolically split states across short-circuiting (or ...), collecting surviving true and false path sets.
pub fn xan_vc_cond_or(args: Val, env: Val, tsts: Val, fsts: Val, genv: Val) -> Val {
    xan_vc_cond_or_ests(args, tsts, xan_vc_tag_env(env, fsts, None), genv)
}

/// Evaluate a boolean predicate across a list of states and partition into true- and false-state lists.
pub fn xan_vc_cond_map_list(pred: Val, env: Val, sts: Val, genv: Val, tacc: Val, facc: Val) -> Val {
    if sts.is_none() {
        cons(true, cons(reverse(tacc), reverse(facc)))
    } else {
        xan_let_ok(
            (r(xan_vc_eval_cond(pred, env, head(sts), genv)))(),
            xan_vc_cond_map_list(pred, env, tail(sts), genv, xan_rev_append(head(r), tacc), xan_rev_append(tail(r), facc))
        )
    }
}

/// Evaluate a let/let* body as a boolean condition across each bound (env . state) branch.
pub fn xan_vc_cond_over_env_sts(body: Val, ests: Val, genv: Val, tacc: Val, facc: Val) -> Val {
    if ests.is_none() {
        cons(true, cons(reverse(tacc), reverse(facc)))
    } else {
        let es = head(ests);
        let env1 = head(es);
        let st1 = tail(es);
        if tail(body).is_none() {
            xan_let_ok(
                (r(xan_vc_eval_cond(head(body), env1, st1, genv)))(),
                xan_vc_cond_over_env_sts(body, tail(ests), genv, xan_rev_append(head(r), tacc), xan_rev_append(tail(r), facc))
            )
        } else {
            xan_let_ok(
                (er(xan_vc_eval_progn(body, env1, st1, genv, sym("bool"))))(fr(xan_vc_cond_from_bool_brs(er, None, None))),
                xan_vc_cond_over_env_sts(body, tail(ests), genv, xan_rev_append(head(fr), tacc), xan_rev_append(tail(fr), facc))
            )
        }
    }
}

/// Finish a condition split: prune the reversed true/false state accumulators and return (cons t (true . false)).
// local
fn xan_vc_prune_split(tacc: Val, facc: Val) -> Val {
    xan_let_ok(
        (tp(xan_vc_prune_states(reverse(tacc), None)))(fp(xan_vc_prune_states(reverse(facc), None))),
        cons(true, cons(tp, fp))
    )
}

/// Prepend the two strict-inequality states a < b and b < a (the integer disequality a != b) onto acc.
// local
fn xan_st_int_ne_states(st: Val, a: Val, b: Val, acc: Val) -> Val {
    cons(xan_st_add_le(st, xan_lin_lt(b, a)), cons(xan_st_add_le(st, xan_lin_lt(a, b)), acc))
}

/// Split bool-valued expression branches into truthy (val != nil) and falsy (val = nil) path states.
pub fn xan_vc_cond_from_bool_brs(brs: Val, tacc: Val, facc: Val) -> Val {
    if brs.is_none() {
        xan_vc_prune_split(tacc, facc)
    } else {
        let b = head(brs);
        let vid = al_at(b, 0);
        let k = al_at(b, 1);
        let st = al_at(b, 2);
        if (!al_truthy(&(xan_boolish_kind_p(k)))) {
            xan_err_cat("Expected bool expression in condition, got ", k.to_string())
        } else {
            xan_vc_cond_from_bool_brs(tail(brs), cons(xan_st_add_tne(st, vid, xan_st_false_id()), tacc), cons(xan_st_add_teq(st, vid, xan_st_false_id()), facc))
        }
    }
}

/// Admissible int operand kinds for a comparison (or a validated-result arithmetic op): both validated, or exactly
/// one unvalidated and non-fx (the runtime traps on any non-integer operand there, so exact integer semantics hold).
pub fn xan_int_operands_ok_p(ka: Val, kb: Val, is_fx: Val) -> Val {
    if al_truthy(&(is_fx)) {
        (al_eq(ka, sym("int")) && al_eq(kb, sym("int")))
    } else {
        al_or(
            (if al_truthy(&(xan_int_k_p(ka))) { xan_int_k_p(kb) } else { None }),
            || al_or(
                (if al_truthy(&(xan_int_k_p(ka))) { xan_utd_int_p(kb) } else { None }),
                || (if al_truthy(&(xan_utd_int_p(ka))) { xan_int_k_p(kb) } else { None })
            )
        )
    }
}

/// True for the exact unbounded integer kind, validated or read back unvalidated. Arithmetic over one may never
/// report the fix61-bounded `i64` kind: a downstream `i64` boundary assumes a range from that kind, and nothing
/// ever proved one for an exact `int`.
pub fn xan_exint_ish_p(k: Val) -> Val {
    if al_eq(k, sym("exint")) {
        true
    } else {
        (if al_truthy(&(xan_utd_p(k))) { al_eq(tail(k), sym("exint")) } else { None })
    }
}

/// Result kind of a non-fx int arithmetic op, or nil when inadmissible: two unvalidated operands give an unvalidated
/// result (float + float does not trap), any validated operand gives a validated int (mixed operands trap). An
/// exact `int` operand carries its exactness into the result, so the result never crosses an `i64` boundary free.
pub fn xan_arith_result_kind(ka: Val, kb: Val, is_fx: Val) -> Val {
    let ex = al_or(xan_exint_ish_p(ka), || xan_exint_ish_p(kb));
    if al_truthy(&(xan_int_operands_ok_p(ka, kb, is_fx))) {
        if al_truthy(&(ex)) {
            sym("exint")
        } else {
            sym("int")
        }
    } else if ((!al_truthy(&(is_fx))) && al_truthy(&(xan_utd_int_p(ka))) && al_truthy(&(xan_utd_int_p(kb)))) {
        if al_truthy(&(ex)) {
            cons(sym("utd"), sym("exint"))
        } else {
            cons(sym("utd"), sym("int"))
        }
    } else {
        None
    }
}

/// Split numeric comparison branches (<, <=, >, >=, =, fx*) into true/false linear constraints, proving fixnum bounds on fx*.
pub fn xan_vc_cond_cmp_brs(op: Val, is_fx: Val, brs: Val, tacc: Val, facc: Val) -> Val {
    if brs.is_none() {
        xan_vc_prune_split(tacc, facc)
    } else {
        let b = head(brs);
        let a = nth(0, al_at(b, 0));
        let v2 = nth(1, al_at(b, 0));
        let ka = nth(0, al_at(b, 1));
        let kb = nth(1, al_at(b, 1));
        let st0 = al_at(b, 2);
        if (!(al_truthy(&(xan_int_operands_ok_p(ka, kb, is_fx))))) {
            cons(
                None,
                concat("Numeric comparison '", op.to_string(), "' requires int operands, got ", ka.to_string(), " and ", kb.to_string())
            )
        } else {
            xan_let_ok(
                (sr(
                    (if al_truthy(&(is_fx)) { xan_let_ok(
                        (r1(xan_vc_prove_range(st0, a, xan_fx_min(), xan_fx_max(), concat(op.to_string(), " lhs fixnum"))))(),
                        xan_vc_prove_range(r1, v2, xan_fx_min(), xan_fx_max(), concat(op.to_string(), " rhs fixnum"))
                    ) } else { (if al_truthy(&(xan_utd_p(ka))) { xan_st_event(st0, sym("int"), vec![a]) } else { (if al_truthy(&(xan_utd_p(kb))) { xan_st_event(st0, sym("int"), vec![v2]) } else { cons(true, st0) }) }) })
                ))(),
                {
                    let st = sr;
                    let is_lt = (
                        al_eq(op, sym("<")) ||
                        (al_eq(op, sym("fx<")) || (al_eq(op, sym("<=")) || al_eq(op, sym("fx<="))))
                    );
                    let is_gt = (
                        al_eq(op, sym(">")) ||
                        (al_eq(op, sym("fx>")) || (al_eq(op, sym(">=")) || al_eq(op, sym("fx>="))))
                    );
                    let strict = (
                        al_eq(op, sym("<")) ||
                        (al_eq(op, sym("fx<")) || (al_eq(op, sym(">")) || al_eq(op, sym("fx>"))))
                    );
                    let x = (if al_truthy(&(is_gt)) { v2 } else { a });
                    let y = (if al_truthy(&(is_gt)) { a } else { v2 });
                    if (al_truthy(&(is_lt)) || al_truthy(&(is_gt))) {
                        xan_vc_cond_cmp_brs(op, is_fx, tail(brs), cons(
                            xan_st_add_le(st, (if al_truthy(&(strict)) { xan_lin_lt(x, y) } else { xan_lin_diff(x, y) })),
                            tacc
                        ), cons(
                            xan_st_add_le(st, (if al_truthy(&(strict)) { xan_lin_diff(y, x) } else { xan_lin_lt(y, x) })),
                            facc
                        ))
                    } else {
                        xan_vc_cond_cmp_brs(op, is_fx, tail(brs), cons(xan_st_add_teq(st, a, v2), tacc), xan_st_int_ne_states(st, a, v2, facc))
                    }
                }
            )
        }
    }
}

/// Coinductive check: does kind k have exact mathematical equality (no IEEE-754 floats or untyped containers)?
pub fn xan_kind_list_decidable_eq_p(ks: Val, smap: Val, dmap: Val, seen: Val) -> Val {
    if ks.is_none() {
        true
    } else if al_truthy(&(xan_kind_decidable_eq_p(head(ks), smap, dmap, seen))) {
        xan_kind_list_decidable_eq_p(tail(ks), smap, dmap, seen)
    } else {
        None
    }
}

/// Coinductively check that every field of every variant of an ADT supports exact mathematical equality.
pub fn xan_data_variants_decidable_eq_p(vs: Val, tp_bind: Val, smap: Val, dmap: Val, seen: Val) -> Val {
    if vs.is_none() {
        true
    } else {
        let fkr = xan_vc_field_kinds(tail(head(vs)), smap, dmap, tp_bind, None);
        if (al_truthy(&(head(fkr))) &&
            al_truthy(&(xan_kind_list_decidable_eq_p(tail(fkr), smap, dmap, seen)))) {
            xan_data_variants_decidable_eq_p(tail(vs), tp_bind, smap, dmap, seen)
        } else {
            None
        }
    }
}

/// Coinductively decide whether a semantic kind has exact equality (forbidding IEEE-754 floats and untyped containers).
pub fn xan_kind_decidable_eq_p(k: Val, smap: Val, dmap: Val, seen: Val) -> Val {
    if (al_truthy(&(xan_int_k_p(k))) ||
        al_eq(k, sym("bool")) ||
        al_eq(k, sym("null")) ||
        al_eq(k, sym("str")) ||
        al_eq(k, sym("sym")) ||
        al_eq(k, sym("empty-list")) ||
        al_eq(k, sym("i64vec")) ||
        al_eq(k, sym("i32vec")) ||
        al_eq(k, sym("u8vec"))) {
        true
    } else if al_truthy(&(xan_t12_symset_k_p(k))) {
        true
    } else if (al_eq(k, sym("float")) ||
        al_eq(k, sym("num")) ||
        al_eq(k, sym("f32vec")) ||
        al_eq(k, sym("f64vec")) ||
        al_eq(k, sym("vec")) ||
        al_eq(k, sym("map")) ||
        al_eq(k, sym("list"))) {
        None
    } else if (pairp(k) && al_eq(head(k), sym("list"))) {
        xan_kind_decidable_eq_p(tail(k), smap, dmap, seen)
    } else if (pairp(k) && al_eq(head(k), sym("opt"))) {
        xan_kind_decidable_eq_p(tail(k), smap, dmap, seen)
    } else if (pairp(k) && al_eq(head(k), sym("union"))) {
        xan_kind_list_decidable_eq_p(tail(k), smap, dmap, seen)
    } else if (pairp(k) && al_eq(head(k), sym("pair"))) {
        if al_truthy(&(xan_kind_decidable_eq_p(head(tail(k)), smap, dmap, seen))) {
            xan_kind_decidable_eq_p(tail(tail(k)), smap, dmap, seen)
        } else {
            None
        }
    } else if (pairp(k) && (al_eq(head(k), sym("tuple")) || al_eq(head(k), sym("values")))) {
        xan_kind_list_decidable_eq_p(tail(k), smap, dmap, seen)
    } else if (pairp(k) && al_eq(head(k), sym("struct"))) {
        let key = k.to_string();
        if seen.contains_key(key) {
            true
        } else if (!smap.contains_key(head(tail(k)))) {
            None
        } else {
            let srec = smap.get(head(tail(k)));
            let tp_bind = xan_bind_tparams(al_at(srec, 0), tail(tail(k)), HashMap::new());
            let fkr = xan_vc_field_kinds(al_at(srec, 1), smap, dmap, tp_bind, None);
            if al_truthy(&(head(fkr))) {
                xan_kind_list_decidable_eq_p(tail(fkr), smap, dmap, map_put(seen, key, true))
            } else {
                None
            }
        }
    } else if (pairp(k) && al_eq(head(k), sym("data"))) {
        let key = k.to_string();
        if seen.contains_key(key) {
            true
        } else if (!dmap.contains_key(head(tail(k)))) {
            None
        } else {
            let drec = dmap.get(head(tail(k)));
            let tp_bind = xan_bind_tparams(al_at(drec, 0), tail(tail(k)), HashMap::new());
            xan_data_variants_decidable_eq_p(al_at(drec, 1), tp_bind, smap, dmap, map_put(seen, key, true))
        }
    } else {
        None
    }
}

/// May runtime `equal` on validated values of kind k be modelled as term equality? Only for scalars: elements,
/// fields and payloads are never checked (NaN, floats, forged slots), so structural equal can be non-reflexive.
pub fn xan_kind_runtime_equal_p(k: Val) -> Val {
    al_or(
        xan_int_k_p(k),
        || if al_eq(k, sym("bool")) {
            true
        } else {
            if al_eq(k, sym("str")) {
                true
            } else {
                if al_eq(k, sym("sym")) {
                    true
                } else {
                    if al_eq(k, sym("empty-list")) {
                        true
                    } else {
                        al_or(
                            xan_t12_symset_k_p(k),
                            || (al_eq(k, sym("i64vec")) || (al_eq(k, sym("i32vec")) || al_eq(k, sym("u8vec"))))
                        )
                    }
                }
            }
        }
    )
}

/// Split (equal a b) branches into equality and disequality states, failing closed on floats or mismatched types.
pub fn xan_vc_cond_equal_brs(brs: Val, genv: Val, tacc: Val, facc: Val) -> Val {
    if brs.is_none() {
        xan_vc_prune_split(tacc, facc)
    } else {
        let b = head(brs);
        let a = nth(0, al_at(b, 0));
        let v2 = nth(1, al_at(b, 0));
        let ka = nth(0, al_at(b, 1));
        let kb = nth(1, al_at(b, 1));
        let st = al_at(b, 2);
        if (al_truthy(&(xan_utd_p(ka))) || al_truthy(&(xan_utd_p(kb)))) {
            cons(
                None,
                concat("equal is unmodeled on an unvalidated value (container element, ADT payload, generic field or bool): ", ka.to_string(), " / ", kb.to_string())
            )
        } else if ((al_eq(ka, sym("bool")) || al_eq(ka, sym("null"))) &&
            (al_eq(kb, sym("bool")) || al_eq(kb, sym("null")))) {
            xan_vc_cond_equal_brs(tail(brs), genv, cons(xan_st_add_teq(st, a, v2), tacc), cons(xan_st_add_tne(st, a, v2), facc))
        } else if (!(al_truthy(&(xan_kind_compat_p(ka, kb))) || al_truthy(&(xan_kind_compat_p(kb, ka))))) {
            cons(None, concat("equal requires matching types, got ", ka.to_string(), " and ", kb.to_string()))
        } else if (!((al_eq(ka, sym("empty-list")) && al_truthy(&(xan_list_kind_p(kb)))) ||
            (al_eq(kb, sym("empty-list")) && al_truthy(&(xan_list_kind_p(ka)))) ||
            (al_truthy(&(xan_kind_runtime_equal_p(ka))) && al_truthy(&(xan_kind_runtime_equal_p(kb)))))) {
            cons(
                None,
                concat("equal is unmodeled on float/container/struct/ADT type: ", ka.to_string(), " / ", kb.to_string())
            )
        } else if al_truthy(&(xan_int_k_p(ka))) {
            xan_vc_cond_equal_brs(tail(brs), genv, cons(xan_st_add_teq(st, a, v2), tacc), xan_st_int_ne_states(st, a, v2, facc))
        } else {
            xan_vc_cond_equal_brs(tail(brs), genv, cons(xan_st_add_teq(st, a, v2), tacc), cons(xan_st_add_tne(st, a, v2), facc))
        }
    }
}

/// Split (eq a b) branches safely on proven 61-bit fixnums, booleans, and symbols, rejecting heap/BigInt eq.
pub fn xan_vc_cond_eq_brs(brs: Val, tacc: Val, facc: Val) -> Val {
    if brs.is_none() {
        xan_vc_prune_split(tacc, facc)
    } else {
        let b = head(brs);
        let a = nth(0, al_at(b, 0));
        let v2 = nth(1, al_at(b, 0));
        let ka = nth(0, al_at(b, 1));
        let kb = nth(1, al_at(b, 1));
        let st0 = al_at(b, 2);
        if (al_truthy(&(xan_int_k_p(ka))) && al_truthy(&(xan_int_k_p(kb)))) {
            xan_let_ok(
                (r1(xan_vc_prove_range(st0, a, xan_fx_min(), xan_fx_max(), "eq lhs fixnum")))(r2(xan_vc_prove_range(r1, v2, xan_fx_min(), xan_fx_max(), "eq rhs fixnum"))),
                xan_vc_cond_eq_brs(tail(brs), cons(xan_st_add_teq(r2, a, v2), tacc), xan_st_int_ne_states(r2, a, v2, facc))
            )
        } else if (((al_eq(ka, sym("bool")) || al_eq(ka, sym("null"))) &&
                (al_eq(kb, sym("bool")) || al_eq(kb, sym("null")))) ||
            (al_eq(xan_t12_sym_view(ka), sym("sym")) && al_eq(xan_t12_sym_view(kb), sym("sym"))) ||
            (al_eq(xan_t12_sym_view(xan_strip_utd(ka)), sym("sym")) &&
                al_eq(xan_t12_sym_view(kb), sym("sym"))) ||
            (al_eq(xan_t12_sym_view(ka), sym("sym")) &&
                al_eq(xan_t12_sym_view(xan_strip_utd(kb)), sym("sym"))) ||
            (pairp(ka) &&
                al_eq(head(ka), sym("tparam")) &&
                (al_eq(kb, sym("bool")) || al_eq(kb, sym("null")) || al_eq(xan_t12_sym_view(kb), sym("sym")))) ||
            (pairp(kb) &&
                al_eq(head(kb), sym("tparam")) &&
                (al_eq(ka, sym("bool")) || al_eq(ka, sym("null")) || al_eq(xan_t12_sym_view(ka), sym("sym"))))) {
            xan_vc_cond_eq_brs(tail(brs), cons(xan_st_add_teq(st0, a, v2), tacc), cons(xan_st_add_tne(st0, a, v2), facc))
        } else {
            cons(
                None,
                concat("eq is unmodeled/unsafe on heap or mismatched types: ", ka.to_string(), ", ", kb.to_string())
            )
        }
    }
}

/// Return true if every member kind in a list is a validated non-null kind.
pub fn xan_all_nonnull_validated_p(ks: Val) -> Val {
    if ks.is_none() {
        true
    } else if al_truthy(&(xan_nonnull_validated_kind_p(head(ks)))) {
        xan_all_nonnull_validated_p(tail(ks))
    } else {
        None
    }
}

/// Return true if a validated kind can never hold runtime nil (so (null x) is always false).
pub fn xan_nonnull_validated_kind_p(k: Val) -> Val {
    if al_truthy(&(xan_t12_symset_k_p(k))) {
        true
    } else if (al_truthy(&(xan_int_k_p(k))) ||
        al_eq(k, sym("num")) ||
        al_eq(k, sym("float")) ||
        al_eq(k, sym("str")) ||
        al_eq(k, sym("sym")) ||
        al_eq(k, sym("slice")) ||
        al_eq(k, sym("strbuf")) ||
        al_eq(k, sym("ext-bytes")) ||
        al_eq(k, sym("mut-bytes")) ||
        al_eq(k, sym("pid")) ||
        al_eq(k, sym("i64vec")) ||
        al_eq(k, sym("i32vec")) ||
        al_eq(k, sym("u8vec")) ||
        al_eq(k, sym("f32vec")) ||
        al_eq(k, sym("f64vec")) ||
        al_eq(k, sym("vec")) ||
        al_eq(k, sym("pvec")) ||
        al_eq(k, sym("map")) ||
        al_eq(k, sym("pair")) ||
        al_eq(k, sym("fn"))) {
        true
    } else if pairp(k) {
        let tag = head(k);
        if al_eq(tag, sym("vec")) {
            true
        } else {
            if al_eq(tag, sym("pvec")) {
                true
            } else {
                if al_eq(tag, sym("map")) {
                    true
                } else {
                    if al_eq(tag, sym("pair")) {
                        true
                    } else {
                        if al_eq(tag, sym("pid")) {
                            true
                        } else {
                            if al_eq(tag, sym("fn")) {
                                true
                            } else {
                                if al_eq(tag, sym("fn-eff")) {
                                    true
                                } else {
                                    if al_eq(tag, sym("tuple")) {
                                        true
                                    } else {
                                        if al_eq(tag, sym("struct")) {
                                            true
                                        } else {
                                            if al_eq(tag, sym("data")) {
                                                true
                                            } else {
                                                (if al_eq(tag, sym("union")) { xan_all_nonnull_validated_p(tail(k)) } else { None })
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        None
    }
}

/// Recognize the 1-argument runtime type-discriminating predicates modeled for union and optional narrowing.
pub fn xan_type_pred_op_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("stringp") {
        true
    } else if __xar_case_k == sym("numberp") {
        true
    } else if __xar_case_k == sym("f64p") {
        true
    } else if __xar_case_k == sym("symbolp") {
        true
    } else if __xar_case_k == sym("pidp") {
        true
    } else if __xar_case_k == sym("slicep") {
        true
    } else if __xar_case_k == sym("strbufp") {
        true
    } else if __xar_case_k == sym("ext-bytes-p") {
        true
    } else if __xar_case_k == sym("mut-bytes-p") {
        true
    } else if __xar_case_k == sym("mapp") {
        true
    } else if __xar_case_k == sym("functionp") {
        true
    } else if __xar_case_k == sym("vecp") {
        true
    } else if __xar_case_k == sym("pvecp") {
        true
    } else if __xar_case_k == sym("i64-vecp") {
        true
    } else if __xar_case_k == sym("i32-vecp") {
        true
    } else if __xar_case_k == sym("u8-vecp") {
        true
    } else if __xar_case_k == sym("f32-vecp") {
        true
    } else if __xar_case_k == sym("f64-vecp") {
        true
    } else {
        None
    }
}

/// Recognize any 1-argument narrowing predicate (null, pairp, fixnump, or a runtime type predicate).
pub fn xan_narrow_pred_op_p(op: Val) -> Val {
    if al_eq(op, sym("null")) {
        true
    } else {
        if al_eq(op, sym("pairp")) {
            true
        } else {
            (if al_eq(op, sym("fixnump")) { true } else { xan_type_pred_op_p(op) })
        }
    }
}

/// Kind a `fixnump` receiver takes in the TRUE branch, or `nil` when nothing is learned. `fixnump`
/// holds exactly for an exact integer inside the 61-bit tagged-fixnum range `[-2^60, 2^60 - 1]`, so
/// an `int` (`exint`), `num` or untyped receiver narrows to the bounded `i64` kind there. It is a
/// refinement, not a disjoint runtime tag, so no branch is ever pruned and the false branch and any
/// unvalidated (`utd`) operand keep the kind they already had.
pub fn xan_fixnump_true_kind(k: Val) -> Val {
    if al_truthy(&(xan_utd_p(k))) {
        None
    } else if al_eq(k, sym("int")) {
        sym("int")
    } else if al_eq(k, sym("exint")) {
        sym("int")
    } else if al_eq(k, sym("num")) {
        sym("int")
    } else if al_eq(k, sym("any")) {
        sym("int")
    } else {
        None
    }
}

/// True when a `fixnump` receiver's kind is an exact-integer kind, so the narrowed term may be
/// equated with the original one in LIA instead of standing free.
pub fn xan_fixnump_int_src_p(k: Val) -> bool {
    (al_eq(k, sym("int")) || al_eq(k, sym("exint")))
}

/// Classify whether runtime predicate op holds on an atomic (non-opt, non-union) kind k: 'yes (always), 'no (never), or 'maybe.
pub fn xan_pred_kind_match(op: Val, k: Val) -> Val {
    if (al_eq(k, sym("any")) || (pairp(k) && al_eq(head(k), sym("tparam")))) {
        sym("maybe")
    } else if al_eq(op, sym("null")) {
        if (al_eq(k, sym("null")) || al_eq(k, sym("empty-list"))) {
            sym("yes")
        } else if (al_eq(k, sym("bool")) || al_truthy(&(xan_list_kind_p(k)))) {
            sym("maybe")
        } else {
            sym("no")
        }
    } else if al_eq(op, sym("pairp")) {
        if (al_eq(k, sym("pair")) || (pairp(k) && al_eq(head(k), sym("pair")))) {
            sym("yes")
        } else if (al_eq(k, sym("list")) || (pairp(k) && al_eq(head(k), sym("list")))) {
            sym("maybe")
        } else {
            sym("no")
        }
    } else if al_eq(op, sym("stringp")) {
        if al_eq(k, sym("str")) {
            sym("yes")
        } else {
            sym("no")
        }
    } else if al_eq(op, sym("numberp")) {
        if al_truthy(&(xan_int_k_p(k))) {
            sym("yes")
        } else if al_eq(k, sym("num")) {
            sym("maybe")
        } else {
            sym("no")
        }
    } else if al_eq(op, sym("f64p")) {
        if al_eq(k, sym("float")) {
            sym("yes")
        } else if al_eq(k, sym("num")) {
            sym("maybe")
        } else {
            sym("no")
        }
    } else if al_eq(op, sym("symbolp")) {
        if al_eq(k, sym("sym")) {
            sym("yes")
        } else if al_truthy(&(xan_t12_symset_k_p(k))) {
            sym("yes")
        } else if al_eq(k, sym("bool")) {
            sym("maybe")
        } else {
            sym("no")
        }
    } else if al_eq(op, sym("pidp")) {
        if al_truthy(&(xan_pid_kind_p(k))) {
            sym("yes")
        } else {
            sym("no")
        }
    } else if al_eq(op, sym("slicep")) {
        if al_eq(k, sym("slice")) {
            sym("yes")
        } else {
            sym("no")
        }
    } else if al_eq(op, sym("strbufp")) {
        if al_eq(k, sym("strbuf")) {
            sym("yes")
        } else {
            sym("no")
        }
    } else if al_eq(op, sym("ext-bytes-p")) {
        if al_eq(k, sym("ext-bytes")) {
            sym("yes")
        } else {
            sym("no")
        }
    } else if al_eq(op, sym("mut-bytes-p")) {
        if al_eq(k, sym("mut-bytes")) {
            sym("yes")
        } else {
            sym("no")
        }
    } else if al_eq(op, sym("mapp")) {
        if (al_eq(k, sym("map")) ||
            (pairp(k) && al_eq(head(k), sym("map"))) ||
            al_truthy(&(xan_t15_rec_kind_p(k)))) {
            sym("yes")
        } else {
            sym("no")
        }
    } else if al_eq(op, sym("functionp")) {
        if (al_eq(k, sym("fn")) ||
            (pairp(k) && (al_eq(head(k), sym("fn")) || al_eq(head(k), sym("fn-eff"))))) {
            sym("yes")
        } else {
            sym("no")
        }
    } else if al_eq(op, sym("i64-vecp")) {
        if al_eq(k, sym("i64vec")) {
            sym("yes")
        } else {
            sym("no")
        }
    } else if al_eq(op, sym("i32-vecp")) {
        if al_eq(k, sym("i32vec")) {
            sym("yes")
        } else {
            sym("no")
        }
    } else if al_eq(op, sym("u8-vecp")) {
        if al_eq(k, sym("u8vec")) {
            sym("yes")
        } else {
            sym("no")
        }
    } else if al_eq(op, sym("f32-vecp")) {
        if al_eq(k, sym("f32vec")) {
            sym("yes")
        } else {
            sym("no")
        }
    } else if al_eq(op, sym("f64-vecp")) {
        if al_eq(k, sym("f64vec")) {
            sym("yes")
        } else {
            sym("no")
        }
    } else if al_eq(op, sym("pvecp")) {
        if (al_eq(k, sym("pvec")) || (pairp(k) && al_eq(head(k), sym("pvec")))) {
            sym("yes")
        } else if (al_truthy(&(xan_vec_kind_p(k))) || al_truthy(&(xan_tuple_kind_p(k)))) {
            sym("maybe")
        } else {
            sym("no")
        }
    } else if al_eq(op, sym("vecp")) {
        if ((!al_truthy(&(xan_t15_rec_kind_p(k)))) &&
            (al_truthy(&(xan_vec_kind_p(k))) ||
                al_truthy(&(xan_tuple_kind_p(k))) ||
                al_eq(k, sym("pvec")) ||
                (pairp(k) && al_eq(head(k), sym("pvec"))) ||
                (pairp(k) && (al_eq(head(k), sym("struct")) || al_eq(head(k), sym("data")))))) {
            sym("yes")
        } else {
            sym("no")
        }
    } else {
        sym("maybe")
    }
}

/// Expand a validated kind (including opt and union) into its flat list of atomic member kinds (with 'null for opt).
pub fn xan_kind_atomic_members(k: Val) -> Val {
    if al_truthy(&(xan_opt_kind_p(k))) {
        cons(sym("null"), xan_kind_atomic_members(tail(k)))
    } else if al_truthy(&(xan_union_kind_p(k))) {
        tail(k)
    } else {
        vec![k]
    }
}

/// Filter atomic member kinds according to predicate op and branch polarity (t keeps 'yes/'maybe; nil keeps 'no/'maybe).
pub fn xan_filter_pred_members(op: Val, polarity: Val, ms: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else {
        let m = head(ms);
        let r = xan_pred_kind_match(op, m);
        let keep = (if al_truthy(&(polarity)) { (!(al_eq(r, sym("no")))) } else { (!(al_eq(r, sym("yes")))) });
        xan_filter_pred_members(op, polarity, tail(ms), (if al_truthy(&(keep)) { cons(m, acc) } else { acc }))
    }
}

/// Compute the narrowed semantic kind for a stripped kind k under (op x) = polarity, or nil if that branch is empty.
pub fn xan_narrow_kind_by_pred(op: Val, polarity: Val, k: Val) -> Val {
    let kept = xan_filter_pred_members(op, polarity, xan_kind_atomic_members(k), None);
    if kept.is_none() {
        None
    } else {
        xan_make_union_kind(kept)
    }
}

/// Return the unique disjoint runtime type-tag ID (1..19) for a pairwise-exclusive predicate, or nil for pvecp.
pub fn xan_pred_disjoint_tag(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("numberp") {
        1
    } else if __xar_case_k == sym("stringp") {
        2
    } else if __xar_case_k == sym("symbolp") {
        3
    } else if __xar_case_k == sym("f64p") {
        4
    } else if __xar_case_k == sym("pidp") {
        5
    } else if __xar_case_k == sym("slicep") {
        6
    } else if __xar_case_k == sym("mapp") {
        7
    } else if __xar_case_k == sym("functionp") {
        8
    } else if __xar_case_k == sym("i64-vecp") {
        9
    } else if __xar_case_k == sym("i32-vecp") {
        10
    } else if __xar_case_k == sym("u8-vecp") {
        11
    } else if __xar_case_k == sym("f32-vecp") {
        12
    } else if __xar_case_k == sym("f64-vecp") {
        13
    } else if __xar_case_k == sym("null") {
        14
    } else if __xar_case_k == sym("pairp") {
        15
    } else if __xar_case_k == sym("vecp") {
        16
    } else if __xar_case_k == sym("strbufp") {
        17
    } else if __xar_case_k == sym("ext-bytes-p") {
        18
    } else if __xar_case_k == sym("mut-bytes-p") {
        19
    } else {
        None
    }
}

/// Return the unique disjoint runtime type-tag ID (1..19) guaranteed for every value of validated kind k, or nil.
pub fn xan_kind_disjoint_tag(k: Val) -> Val {
    if al_truthy(&(xan_int_k_p(k))) {
        1
    } else if al_eq(k, sym("str")) {
        2
    } else if al_eq(k, sym("sym")) {
        3
    } else if al_truthy(&(xan_t12_symset_k_p(k))) {
        3
    } else if al_eq(k, sym("float")) {
        4
    } else if al_truthy(&(xan_pid_kind_p(k))) {
        5
    } else if al_eq(k, sym("slice")) {
        6
    } else if (al_eq(k, sym("map")) ||
        (pairp(k) && al_eq(head(k), sym("map"))) ||
        al_truthy(&(xan_t15_rec_kind_p(k)))) {
        7
    } else if (al_eq(k, sym("fn")) ||
        (pairp(k) && (al_eq(head(k), sym("fn")) || al_eq(head(k), sym("fn-eff"))))) {
        8
    } else if al_eq(k, sym("i64vec")) {
        9
    } else if al_eq(k, sym("i32vec")) {
        10
    } else if al_eq(k, sym("u8vec")) {
        11
    } else if al_eq(k, sym("f32vec")) {
        12
    } else if al_eq(k, sym("f64vec")) {
        13
    } else if (al_eq(k, sym("null")) || al_eq(k, sym("empty-list"))) {
        14
    } else if (al_eq(k, sym("pair")) || (pairp(k) && al_eq(head(k), sym("pair")))) {
        15
    } else if ((!al_truthy(&(xan_t15_rec_kind_p(k)))) &&
        (al_truthy(&(xan_vec_kind_p(k))) ||
            al_truthy(&(xan_tuple_kind_p(k))) ||
            al_eq(k, sym("pvec")) ||
            (pairp(k) && al_eq(head(k), sym("pvec"))) ||
            (pairp(k) && (al_eq(head(k), sym("struct")) || al_eq(head(k), sym("data")))))) {
        16
    } else if al_eq(k, sym("strbuf")) {
        17
    } else if al_eq(k, sym("ext-bytes")) {
        18
    } else if al_eq(k, sym("mut-bytes")) {
        19
    } else {
        None
    }
}

/// Record val-tag(root-vid) = tag-num in both LIA and CC tables for kernel-certified predicate disjointness.
pub fn xan_st_assert_val_tag_eq(st: Val, root_vid: Val, tag_num: Val) -> Val {
    let tr = xan_st_app(st, "val-tag", sym("val-tag"), vec![root_vid], sym("int"));
    let tid = head(tr);
    let cr = xan_st_int_const(tail(tr), tag_num);
    let cid = head(cr);
    let s1 = xan_st_add_teq(tail(cr), tid, cid);
    xan_st_add_eq_int(s1, xan_lin_add(xan_lin_var(tid), xan_lin_const((0 - tag_num))))
}

/// Record val-tag(root-vid) != tag-num in CC without introducing extra linear branch splits.
pub fn xan_st_assert_val_tag_ne(st: Val, root_vid: Val, tag_num: Val) -> Val {
    let tr = xan_st_app(st, "val-tag", sym("val-tag"), vec![root_vid], sym("int"));
    let tid = head(tr);
    let cr = xan_st_int_const(tail(tr), tag_num);
    xan_st_add_tne(tail(cr), tid, head(cr))
}

/// Build one true-state and false-state pair for a 1-arg predicate on (vid, k, st), respecting utd non-pruning.
pub fn xan_vc_split_type_pred_one(op: Val, vid: Val, k: Val, st: Val) -> Val {
    let root_vid = xan_vc_narrow_root_vid(vid, al_at(st, 1));
    let ar = xan_st_app(st, concat("pred:", op.to_string()), cons(sym("pred"), op), vec![root_vid], sym("bool"));
    let pid = head(ar);
    let s1 = tail(ar);
    let dtag = xan_pred_disjoint_tag(op);
    let t_base = {
        let st_t = xan_st_add_tne(s1, pid, xan_st_false_id());
        if dtag.is_none() {
            st_t
        } else {
            xan_st_assert_val_tag_eq(st_t, root_vid, dtag)
        }
    };
    let f_base = {
        let st_f = xan_st_add_teq(s1, pid, xan_st_false_id());
        if dtag.is_none() {
            st_f
        } else {
            xan_st_assert_val_tag_ne(st_f, root_vid, dtag)
        }
    };
    if al_truthy(&(xan_utd_p(k))) {
        cons(vec![t_base], vec![f_base])
    } else {
        let pos_k = xan_narrow_kind_by_pred(op, true, k);
        let neg_k = xan_narrow_kind_by_pred(op, None, k);
        let ptag = (if pos_k.is_none() { None } else { xan_kind_disjoint_tag(pos_k) });
        let ntag = (if neg_k.is_none() { None } else { xan_kind_disjoint_tag(neg_k) });
        let t_st = if (pos_k.is_none() || ptag.is_none()) {
            t_base
        } else {
            xan_st_assert_val_tag_eq(t_base, root_vid, ptag)
        };
        let f_st = if (neg_k.is_none() || ntag.is_none()) {
            f_base
        } else {
            xan_st_assert_val_tag_eq(f_base, root_vid, ntag)
        };
        if pos_k.is_none() {
            cons(None, vec![f_st])
        } else if neg_k.is_none() {
            cons(vec![t_st], None)
        } else {
            cons(vec![t_st], vec![f_st])
        }
    }
}

/// True when semantic kind `k` is the Wave-T15 struct encoding of a structural record (a map at runtime).
pub fn xan_t15_rec_kind_p(k: Val) -> bool {
    if pairp(k) {
        if al_eq(head(k), sym("struct")) {
            if symbolp(head(tail(k))) {
                xan_str_contains_p(string_downcase(head(tail(k)).to_string()), xan_t15_rec_pfx())
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Split `(fixnump x)` into true/false states. For a validated exact-integer operand (`'int` / `'exint`),
/// `fixnump` is equivalent to `fx-min <= x <= fx-max`, so the true state asserts that range and the false
/// state splits into `x < fx-min` and `x > fx-max`. For other kinds (`num`, `any`, `utd`, non-ints), the
/// true state asserts `val-tag(root) = 1` (pruning provably non-integer kinds) and the false state keeps `pid = false`.
pub fn xan_vc_cond_fixnump(brs: Val, tacc: Val, facc: Val) -> Val {
    if brs.is_none() {
        xan_vc_prune_split(tacc, facc)
    } else {
        let b = head(brs);
        let vid = al_at(b, 0);
        let k = al_at(b, 1);
        let st = al_at(b, 2);
        if al_truthy(&(xan_values_kind_p(xan_strip_utd(k)))) {
            cons(None, "fixnump cannot take multi-value (values ...) operand")
        } else {
            let root_vid = xan_vc_narrow_root_vid(vid, al_at(st, 1));
            let ar = xan_st_app(st, "pred:fixnump", cons(sym("pred"), sym("fixnump")), vec![root_vid], sym("bool"));
            let pid = head(ar);
            let s1 = tail(ar);
            let t_base = xan_st_assert_val_tag_eq(xan_st_add_tne(s1, pid, xan_st_false_id()), root_vid, 1);
            let f_base = xan_st_add_teq(s1, pid, xan_st_false_id());
            if al_truthy(&(xan_int_k_p(k))) {
                let t_st = xan_st_assume_range(t_base, vid, xan_fx_min(), xan_fx_max());
                let f_lo = xan_st_add_le(f_base, xan_lin_add(xan_lin_var(vid), xan_lin_const((1 - xan_fx_min()))));
                let f_hi = xan_st_add_le(f_base, xan_lin_add(xan_lin_var_c(vid, -1), xan_lin_const((xan_fx_max() + 1))));
                xan_vc_cond_fixnump(tail(brs), cons(t_st, tacc), cons(f_lo, cons(f_hi, facc)))
            } else {
                let dtag = (if al_truthy(&(xan_utd_p(k))) { None } else { xan_kind_disjoint_tag(k) });
                if ((!dtag.is_none()) && (!(dtag == 1))) {
                    xan_vc_cond_fixnump(tail(brs), tacc, cons(f_base, facc))
                } else {
                    xan_vc_cond_fixnump(tail(brs), cons(t_base, tacc), cons(f_base, facc))
                }
            }
        }
    }
}

/// Split 1-arg type-predicate branches (stringp, numberp, symbolp, pidp, vecp, etc.) into true/false states;
/// unvalidated (utd) operands never prune branches as dead so unverified container elements cannot prove false VCs.
pub fn xan_vc_cond_type_pred(op: Val, brs: Val, tacc: Val, facc: Val) -> Val {
    if brs.is_none() {
        xan_vc_prune_split(tacc, facc)
    } else {
        let b = head(brs);
        let vid = al_at(b, 0);
        let k = al_at(b, 1);
        let st = al_at(b, 2);
        if al_truthy(&(xan_values_kind_p(xan_strip_utd(k)))) {
            cons(None, concat(op.to_string(), " cannot take multi-value (values ...) operand"))
        } else {
            let sp = xan_vc_split_type_pred_one(op, vid, k, st);
            xan_vc_cond_type_pred(op, tail(brs), xan_rev_append(head(sp), tacc), xan_rev_append(tail(sp), facc))
        }
    }
}

/// Split (null x) and (pairp x) branches using exact list-length, nullable (? T), union (or ...), or bool nil constraints.
pub fn xan_vc_cond_list_pred(op: Val, brs: Val, tacc: Val, facc: Val) -> Val {
    if brs.is_none() {
        xan_vc_prune_split(tacc, facc)
    } else {
        let b = head(brs);
        let vid = al_at(b, 0);
        let k = al_at(b, 1);
        let st = al_at(b, 2);
        if (al_eq(op, sym("null")) && al_eq(k, sym("null"))) {
            xan_vc_cond_list_pred(op, tail(brs), cons(st, tacc), facc)
        } else if (al_eq(op, sym("pairp")) && al_eq(k, sym("null"))) {
            xan_vc_cond_list_pred(op, tail(brs), tacc, cons(st, facc))
        } else if (al_eq(op, sym("null")) && al_truthy(&(xan_boolish_kind_p(k)))) {
            xan_vc_cond_list_pred(op, tail(brs), cons(xan_st_add_teq(st, vid, xan_st_false_id()), tacc), cons(xan_st_add_tne(st, vid, xan_st_false_id()), facc))
        } else if (al_eq(op, sym("null")) &&
            (al_truthy(&(xan_opt_kind_p(k))) ||
                (al_truthy(&(xan_utd_p(k))) && al_truthy(&(xan_opt_kind_p(tail(k))))))) {
            let bk = xan_strip_utd(k);
            let nlr = xan_st_lit(st, None, bk);
            let nid = head(nlr);
            let s1 = tail(nlr);
            xan_vc_cond_list_pred(op, tail(brs), cons(xan_st_add_teq(s1, vid, nid), tacc), cons(xan_st_add_tne(s1, vid, nid), facc))
        } else if (al_eq(op, sym("null")) && al_truthy(&(xan_nonnull_validated_kind_p(k)))) {
            xan_vc_cond_list_pred(op, tail(brs), tacc, cons(st, facc))
        } else if al_truthy(&(xan_list_kind_p(k))) {
            let lr = xan_st_vlen(st, vid);
            let lid = head(lr);
            let s1 = tail(lr);
            let eq0 = xan_st_add_eq_int(s1, xan_lin_var(lid));
            let ge1 = xan_st_add_le(s1, xan_lin_add(xan_lin_var_c(lid, -1), xan_lin_const(1)));
            if al_eq(op, sym("null")) {
                xan_vc_cond_list_pred(op, tail(brs), cons(eq0, tacc), cons(ge1, facc))
            } else {
                xan_vc_cond_list_pred(op, tail(brs), cons(ge1, tacc), cons(eq0, facc))
            }
        } else if (al_truthy(&(xan_union_kind_p(xan_strip_utd(k)))) ||
            (pairp(xan_strip_utd(k)) && al_eq(head(xan_strip_utd(k)), sym("tparam"))) ||
            (al_eq(op, sym("pairp")) &&
                (al_truthy(&(xan_opt_kind_p(xan_strip_utd(k)))) ||
                    al_truthy(&(xan_nonnull_validated_kind_p(xan_strip_utd(k))))))) {
            let sp = xan_vc_split_type_pred_one(op, vid, k, st);
            xan_vc_cond_list_pred(op, tail(brs), xan_rev_append(head(sp), tacc), xan_rev_append(tail(sp), facc))
        } else {
            cons(
                None,
                concat(op.to_string(), " requires list, union, or nullable operand in verified contract, got ", k.to_string())
            )
        }
    }
}

/// Evaluate let / par-let / let* bindings -> (cons t (list (cons new-env st))) | (cons nil err)
pub fn xan_vc_eval_let_binds(binds: Val, outer_env: Val, ests: Val, seq_p: Val, genv: Val) -> Val {
    if binds.is_none() {
        cons(true, ests)
    } else {
        let b = head(binds);
        let lp = xan_let_lhs_parts(head(b));
        let nm = head(lp);
        let ty = tail(lp);
        let want = if al_truthy(&(ty)) {
            xan_type_kind(ty, xan_ge_smap(genv), xan_ge_dmap(genv), xan_ge_tparams(genv))
        } else {
            None
        };
        let rhs = head(tail(b));
        xan_let_ok(
            (_ty(
                (if (al_truthy(&(ty)) &&
                    al_truthy(&(xan_type_mentions_future_p(ty, xan_ge_smap(genv), xan_ge_dmap(genv), HashMap::new())))) { cons(
                    None,
                    concat("Verification error in let binding ", nm.to_string(), ": future / (future T) is impure concurrency and fails closed")
                ) } else { (if (al_truthy(&(ty)) && want.is_none()) { xan_err_cat("Unsupported typed let binding: ", nm.to_string()) } else { cons(true, None) }) })
            ))(r(xan_vc_eval_one_bind(nm, rhs, want, outer_env, ests, seq_p, genv, None))),
            if (xan_proper_list_len(r) > 128) {
                cons(None, "Verification failed: branch explosion limit (128) exceeded in let")
            } else {
                xan_vc_eval_let_binds(tail(binds), outer_env, r, seq_p, genv)
            }
        )
    }
}

/// Symbolically evaluate one let/let*/par-let binding RHS across active (env . state) pairs and bind its result.
pub fn xan_vc_eval_one_bind(nm: Val, rhs: Val, want: Val, outer_env: Val, ests: Val, seq_p: Val, genv: Val, acc: Val) -> Val {
    if ests.is_none() {
        cons(true, reverse(acc))
    } else {
        let es = head(ests);
        let cur_env = head(es);
        let st = tail(es);
        let eval_env = (if al_truthy(&(seq_p)) { cur_env } else { outer_env });
        xan_let_ok(
            (er(xan_vc_eval(rhs, eval_env, st, genv, (if al_eq(want, sym("any")) { None } else { want }))))(
                _ty(xan_vc_check_let_kinds(nm, want, er)),
                nacc(xan_vc_bind_results(nm, want, cur_env, er, acc))
            ),
            xan_vc_eval_one_bind(nm, rhs, want, outer_env, tail(ests), seq_p, genv, nacc)
        )
    }
}

/// Check all RHS exit kinds without granting runtime validation that a let annotation does not perform.
pub fn xan_vc_check_let_kinds(nm: Val, want: Val, brs: Val) -> Val {
    if (want.is_none() || al_eq(want, sym("any")) || brs.is_none()) {
        cons(true, None)
    } else {
        let got = xan_strip_utd(al_at(head(brs), 1));
        if (al_truthy(&(xan_kind_compat_p(got, want))) || (pairp(got) && al_eq(head(got), want))) {
            xan_vc_check_let_kinds(nm, want, tail(brs))
        } else {
            cons(
                None,
                concat("Type mismatch in let binding ", nm.to_string(), ": expected ", want.to_string(), ", got ", got.to_string())
            )
        }
    }
}

/// Kind a binder carrying an explicit `int` or `num` annotation takes. Those two annotations are the binder's
/// whole type: `int` grants no fix61 range and `num` is not modelled numerically, so a narrower initializer
/// kind is widened back to the declaration instead of leaking a fixnum fact the declared type does not carry.
pub fn xan_vc_declared_bind_kind(want: Val, rk: Val) -> Val {
    if ((al_eq(want, sym("exint")) || al_eq(want, sym("num"))) &&
        (!al_truthy(&(xan_values_kind_p(rk))))) {
        if al_truthy(&(xan_utd_p(rk))) {
            cons(sym("utd"), want)
        } else {
            want
        }
    } else {
        rk
    }
}

/// Extend a lexical symbolic environment with a newly bound variable across all result branches, rejecting multi-value (values ...).
pub fn xan_vc_bind_results(nm: Val, want: Val, base_env: Val, brs: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, acc)
    } else {
        let b = head(brs);
        if al_truthy(&(xan_values_kind_p(al_at(b, 1)))) {
            cons(
                None,
                concat("Multi-value (values ...) cannot be bound in let/let*/par-let for '", nm.to_string(), "' (use bind/mv-let)")
            )
        } else {
            xan_vc_bind_results(nm, want, base_env, tail(brs), cons(
                cons(
                    map_put(base_env, nm, cons(al_at(b, 0), xan_vc_declared_bind_kind(want, al_at(b, 1)))),
                    al_at(b, 2)
                ),
                acc
            ))
        }
    }
}

/// Evaluate progn over a list of expressions (checking safety on all non-final exprs!)
pub fn xan_vc_eval_progn(exprs: Val, env: Val, st: Val, genv: Val, exp_k: Val) -> Val {
    if exprs.is_none() {
        cons(None, "Empty progn")
    } else if tail(exprs).is_none() {
        xan_vc_eval(head(exprs), env, st, genv, exp_k)
    } else {
        xan_let_ok(
            (er(xan_vc_eval(head(exprs), env, st, genv, None)))(),
            xan_vc_eval_progn_rest(tail(exprs), env, er, genv, exp_k, None)
        )
    }
}

/// Continue evaluating remaining progn expressions across each branch produced by an earlier side expression.
pub fn xan_vc_eval_progn_rest(exprs: Val, env: Val, brs: Val, genv: Val, exp_k: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        xan_let_ok(
            (er(xan_vc_eval_progn(exprs, env, al_at(head(brs), 2), genv, exp_k)))(),
            xan_vc_eval_progn_rest(exprs, env, tail(brs), genv, exp_k, xan_rev_append(er, acc))
        )
    }
}

/// Symbolically evaluate a body expression sequence across every bound (env . state) pair.
pub fn xan_vc_eval_over_ests(body: Val, ests: Val, genv: Val, exp_k: Val, acc: Val) -> Val {
    if ests.is_none() {
        cons(true, reverse(acc))
    } else {
        let es = head(ests);
        xan_let_ok(
            (er(xan_vc_eval_progn(body, head(es), tail(es), genv, exp_k)))(),
            xan_vc_eval_over_ests(body, tail(ests), genv, exp_k, xan_rev_append(er, acc))
        )
    }
}

/// Check constant value of an integer var-id from its term/hyps (for constant divisor/mul detection)
pub fn xan_vc_known_const(vid: Val, hyps_le: Val) -> Val {
    xan_vc_known_const_loop(vid, hyps_le, None, None)
}

/// Scan unit bounds in linear hypotheses to detect when an integer variable is pinned to an exact constant.
pub fn xan_vc_known_const_loop(vid: Val, hyps: Val, lo: Val, hi: Val) -> Val {
    if hyps.is_none() {
        if ((!lo.is_none()) && (!hi.is_none()) && (lo == hi)) {
            lo
        } else {
            None
        }
    } else {
        let l = head(hyps);
        let cs = tail(l);
        if (pairp(cs) && tail(cs).is_none() && (head(head(cs)) == vid)) {
            let s = tail(head(cs));
            let k = head(l);
            if (s == -1) {
                xan_vc_known_const_loop(vid, tail(hyps), (if (lo.is_none() || (k > lo)) { k } else { lo }), hi)
            } else if (s == 1) {
                let u = (0 - k);
                xan_vc_known_const_loop(vid, tail(hyps), lo, (if (hi.is_none() || (u < hi)) { u } else { hi }))
            } else {
                xan_vc_known_const_loop(vid, tail(hyps), lo, hi)
            }
        } else {
            xan_vc_known_const_loop(vid, tail(hyps), lo, hi)
        }
    }
}

/// Evaluate binary arithmetic op on arg branches
/// Compute exact BigInt 2^k for constant fxshl shift multiplication.
pub fn xan_pow2_loop(k: Val, acc: Val) -> Val {
    if (k <= 0) {
        acc
    } else {
        xan_pow2_loop(al_wrap((k - 1)), (acc * 2))
    }
}

/// Prove every integer-typed argument in a call or constructor fits within its required runtime domain [lo, hi].
pub fn xan_vc_prove_int_args_range(aids: Val, ks: Val, lo: Val, hi: Val, st: Val, desc: Val) -> Val {
    if aids.is_none() {
        cons(true, st)
    } else {
        let aid = head(aids);
        let k = head(ks);
        if al_eq(k, sym("int")) {
            xan_let_ok(
                (r(xan_vc_prove_range(st, aid, lo, hi, desc)))(),
                xan_vc_prove_int_args_range(tail(aids), tail(ks), lo, hi, r, desc)
            )
        } else {
            xan_vc_prove_int_args_range(tail(aids), tail(ks), lo, hi, st, desc)
        }
    }
}

/// Discharge the i64 range of int and (? i64) boundary args: prove it for validated actuals; assume it for unvalidated
/// int args where the boundary has a runtime guard (gs flag); reject unvalidated values at (? i64) boundaries.
pub fn xan_vc_guard_int_args(aids: Val, aks: Val, ks: Val, gs: Val, lo: Val, hi: Val, st: Val, desc: Val) -> Val {
    if aids.is_none() {
        cons(true, st)
    } else {
        let aid = head(aids);
        let ak = head(aks);
        let k = head(ks);
        let g = head(gs);
        if al_truthy(&(xan_kind_opt_or_union_has_int_p(k))) {
            if al_eq(ak, sym("int")) {
                xan_let_ok(
                    (r(xan_vc_prove_range(st, aid, lo, hi, desc)))(),
                    xan_vc_guard_int_args(tail(aids), tail(aks), tail(ks), tail(gs), lo, hi, r, desc)
                )
            } else if al_truthy(&(xan_utd_p(ak))) {
                cons(None, concat("Unvalidated value cannot cross ", k.to_string(), " boundary in ", desc))
            } else {
                xan_vc_guard_int_args(tail(aids), tail(aks), tail(ks), tail(gs), lo, hi, st, desc)
            }
        } else if (!(al_eq(k, sym("int")))) {
            xan_vc_guard_int_args(tail(aids), tail(aks), tail(ks), tail(gs), lo, hi, st, desc)
        } else if al_truthy(&(xan_utd_int_p(ak))) {
            xan_vc_guard_int_args(tail(aids), tail(aks), tail(ks), tail(gs), lo, hi, if (al_truthy(&(g)) && xan_st_mode(st).is_none()) {
                xan_st_assume_range(st, aid, lo, hi)
            } else {
                st
            }, desc)
        } else {
            xan_let_ok(
                (r(xan_vc_prove_range(st, aid, lo, hi, desc)))(),
                xan_vc_guard_int_args(tail(aids), tail(aks), tail(ks), tail(gs), lo, hi, r, desc)
            )
        }
    }
}

/// Allocate a fresh int term named nm constrained equal to linear form x, returning (term-id . state).
// local
fn xan_st_fresh_int_eq(st: Val, nm: Val, x: Val) -> Val {
    let ar = xan_st_alloc_fresh(st, vec![sym("var"), nm, sym("int")]);
    let rid = head(ar);
    cons(rid, xan_st_add_eq_int(tail(ar), xan_lin_sub(xan_lin_var(rid), x)))
}

/// Result term of an exact-integer arithmetic op on validated operands a, v2: Ok (term-id . state) after proving any
/// nonzero divisor, or an error for a non-constant fxshl count or an unsupported op. Fixnum range checks are the caller's.
// local
fn xan_vc_arith_int_term(op: Val, a: Val, v2: Val, st: Val) -> Val {
    if (al_eq(op, sym("+")) || al_eq(op, sym("fx+"))) {
        cons(true, xan_st_fresh_int_eq(st, "__add", xan_lin_add(xan_lin_var(a), xan_lin_var(v2))))
    } else if (al_eq(op, sym("-")) || al_eq(op, sym("fx-"))) {
        cons(true, xan_st_fresh_int_eq(st, "__sub", xan_lin_diff(a, v2)))
    } else if (al_eq(op, sym("*")) || al_eq(op, sym("fx*"))) {
        let ca = xan_vc_known_const(a, al_at(st, 3));
        let cb = xan_vc_known_const(v2, al_at(st, 3));
        cons(
            true,
            (if (!ca.is_none()) { xan_st_fresh_int_eq(st, "__mulc", xan_lin_var_c(v2, ca)) } else { (if (!cb.is_none()) { xan_st_fresh_int_eq(st, "__mulc", xan_lin_var_c(a, cb)) } else { xan_st_alloc_cached(st, concat("mul:", a.to_string(), ":", v2.to_string()), vec![sym("mul"), a, v2]) }) })
        )
    } else if (al_eq(op, sym("/")) ||
        al_eq(op, sym("mod")) ||
        al_eq(op, sym("fx/")) ||
        al_eq(op, sym("fxmod"))) {
        xan_let_ok(
            (s1(xan_vc_prove_nz(st, v2, concat(op.to_string(), " divisor != 0"))))(),
            {
                let cd = xan_vc_known_const(v2, al_at(s1, 3));
                let is_div = (al_eq(op, sym("/")) || al_eq(op, sym("fx/")));
                cons(
                    true,
                    if ((!cd.is_none()) && (!(cd == 0))) {
                        {
                            let qr = xan_st_alloc_cached(s1, concat("fdivc:", a.to_string(), ":", cd.to_string()), vec![sym("fdiv-c"), a, cd]);
                            if al_truthy(&(is_div)) {
                                qr
                            } else {
                                xan_st_alloc_cached(tail(qr), concat("fmodc:", a.to_string(), ":", cd.to_string()), vec![sym("fmod-c"), a, cd])
                            }
                        }
                    } else {
                        {
                            let qr = xan_st_alloc_cached(s1, concat("fdiv:", a.to_string(), ":", v2.to_string()), vec![sym("fdiv"), a, v2]);
                            let qid = head(qr);
                            let rr = xan_st_alloc_cached(tail(qr), concat("fmod:", a.to_string(), ":", v2.to_string()), vec![sym("fmod"), a, v2]);
                            let pr = xan_st_alloc_cached(tail(rr), concat("mul:", qid.to_string(), ":", v2.to_string()), vec![sym("mul"), qid, v2]);
                            cons((if al_truthy(&(is_div)) { qid } else { head(rr) }), tail(pr))
                        }
                    }
                )
            }
        )
    } else if al_eq(op, sym("fxshl")) {
        let ck = xan_vc_known_const(v2, al_at(st, 3));
        if (ck.is_none() || (ck < 0) || (ck > 60)) {
            cons(None, "fxshl requires provably constant shift count in 0..60")
        } else {
            cons(true, xan_st_fresh_int_eq(st, "__fxshl", xan_lin_var_c(a, xan_pow2_loop(ck, 1))))
        }
    } else {
        cons(None, concat("Unsupported arithmetic op: ", op.to_string()))
    }
}

/// Symbolically evaluate exact and fixnum arithmetic (+, -, *, /, mod, fx*, fxshl), generating overflow and div!=0 VCs.
pub fn xan_vc_eval_arith_op(op: Val, is_fx: Val, brs: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        let ids = al_at(b, 0);
        let ks = al_at(b, 1);
        let st0 = al_at(b, 2);
        let a = nth(0, ids);
        let v2 = nth(1, ids);
        let ka = nth(0, ks);
        let kb = nth(1, ks);
        let rk = xan_arith_result_kind(ka, kb, is_fx);
        if rk.is_none() {
            cons(
                None,
                concat("Arithmetic op '", op.to_string(), "' requires int operands, got ", ka.to_string(), " and ", kb.to_string())
            )
        } else {
            xan_let_ok(
                (st(
                    (if al_truthy(&(is_fx)) { xan_let_ok(
                        (r1(xan_vc_prove_range(st0, a, xan_fx_min(), xan_fx_max(), concat(op.to_string(), " lhs fixnum"))))(),
                        xan_vc_prove_range(r1, v2, xan_fx_min(), xan_fx_max(), concat(op.to_string(), " rhs fixnum"))
                    ) } else { (if al_truthy(&(xan_utd_p(rk))) { xan_st_event(st0, (if al_eq(op, sym("mod")) { sym("num2i") } else { (if al_eq(op, sym("/")) { sym("num2d") } else { sym("num2") }) }), vec![a, v2]) } else { (if al_truthy(&(xan_utd_p(ka))) { xan_st_event(st0, sym("int"), vec![a]) } else { (if al_truthy(&(xan_utd_p(kb))) { xan_st_event(st0, sym("int"), vec![v2]) } else { cons(true, st0) }) }) }) })
                ))(),
                (if al_truthy(&(xan_utd_p(rk))) { xan_let_ok(
                    (s1(
                        if (al_eq(op, sym("/")) || al_eq(op, sym("mod"))) {
                            xan_vc_prove_nz(st, v2, concat(op.to_string(), " divisor != 0"))
                        } else {
                            cons(true, st)
                        }
                    ))(),
                    {
                        let ar = xan_st_alloc_cached(s1, concat("utdarith:", op.to_string(), ":", a.to_string(), ":", v2.to_string()), vec![sym("var"), "__utd_arith", sym("int")]);
                        let s2 = xan_st_add_ev_fact(tail(ar), sym("deriv"), vec![head(ar), a, v2]);
                        xan_vc_eval_arith_op(op, is_fx, tail(brs), cons(vec![head(ar), rk, s2], acc))
                    }
                ) } else { xan_let_ok(
                    (rp(xan_vc_arith_int_term(op, a, v2, st)))(),
                    {
                        let rid = head(rp);
                        let s1 = tail(rp);
                        xan_let_ok(
                            (sr1(
                                if (al_truthy(&(is_fx)) || al_eq(op, sym("fxshl"))) {
                                    xan_vc_prove_range(s1, rid, xan_fx_min(), xan_fx_max(), concat(op.to_string(), " result fixnum"))
                                } else {
                                    cons(true, s1)
                                }
                            ))(),
                            xan_vc_eval_arith_op(op, is_fx, tail(brs), cons(vec![rid, rk, sr1], acc))
                        )
                    }
                ) })
            )
        }
    }
}

/// Evaluate typed vector operations with FULL runtime bounds, cap & domain safety VCs
/// Return the runtime maximum allocation length cap for a typed vector kind.
pub fn xan_vc_vec_cap_for(vt: Val) -> Val {
    let __xar_case_k = vt;
    if __xar_case_k == sym("i64vec") {
        xan_i64vec_cap()
    } else if __xar_case_k == sym("i32vec") {
        xan_i32vec_cap()
    } else if __xar_case_k == sym("u8vec") {
        xan_u8vec_cap()
    } else if __xar_case_k == sym("f32vec") {
        xan_f32vec_cap()
    } else if __xar_case_k == sym("f64vec") {
        xan_i64vec_cap()
    } else {
        0
    }
}

/// Prove a vector element value fits within the domain of i64-vec, i32-vec, u8-vec, or f32-vec.
pub fn xan_vc_prove_vec_elem_range(st: Val, vt: Val, val_id: Val, val_k: Val) -> Val {
    if al_eq(vt, sym("i64vec")) {
        if (!(al_eq(val_k, sym("int")))) {
            cons(None, "i64-vec element must be int")
        } else {
            xan_vc_prove_range(st, val_id, xan_i64_raw_min(), xan_i64_raw_max(), "i64-vec element i64")
        }
    } else if al_eq(vt, sym("i32vec")) {
        if (!(al_eq(val_k, sym("int")))) {
            cons(None, "i32-vec element must be int")
        } else {
            xan_vc_prove_range(st, val_id, xan_i32_min(), xan_i32_max(), "i32-vec element i32")
        }
    } else if al_eq(vt, sym("u8vec")) {
        if (!(al_eq(val_k, sym("int")))) {
            cons(None, "u8-vec element must be int")
        } else {
            xan_vc_prove_range(st, val_id, 0, 255, "u8-vec element u8")
        }
    } else if al_eq(vt, sym("f32vec")) {
        if (al_eq(val_k, sym("float")) || al_eq(val_k, sym("int"))) {
            cons(true, st)
        } else {
            cons(None, "f32-vec element must be float or int")
        }
    } else {
        cons(None, "unknown vector type")
    }
}

/// Return the symbolic element kind ('float for f32-vec, 'int for integer vectors).
pub fn xan_vc_vec_elem_kind(vt: Val) -> Val {
    if al_eq(vt, sym("f32vec")) {
        sym("float")
    } else {
        sym("int")
    }
}

/// Return true if every kind in a non-empty list is equal to the first element's kind.
pub fn xan_all_kinds_equal_loop(k0: Val, ks: Val) -> Val {
    if ks.is_none() {
        true
    } else if (k0 == head(ks)) {
        xan_all_kinds_equal_loop(k0, tail(ks))
    } else {
        None
    }
}

/// Return true if a non-empty tuple element-kind list is homogeneous.
pub fn xan_all_kinds_equal_p(ks: Val) -> Val {
    (if pairp(ks) { xan_all_kinds_equal_loop(head(ks), tail(ks)) } else { None })
}

/// Length branch (vec len-id 'int st) of a vector/str/list operand, first pinning a tuple operand's fixed length.
// local
fn xan_vc_len_br(st: Val, vid: Val, k: Val) -> Val {
    let lr = xan_st_vlen((if al_truthy(&(xan_tuple_kind_p(k))) { xan_st_assume_tuple_len(st, vid, k) } else { st }), vid);
    vec![head(lr), sym("int"), tail(lr)]
}

/// Length-style vector ops (*-vec-len, vec-len, len, length): type-check the operand and return its length branch.
pub fn xan_vc_vec_op_len_br(op: Val, ids: Val, ks: Val, st: Val, nargs: Val) -> Val {
    if (al_eq(op, sym("i64-vec-len")) ||
        al_eq(op, sym("i32-vec-len")) ||
        al_eq(op, sym("u8-vec-len")) ||
        al_eq(op, sym("f32-vec-len"))) {
        let want = {
            let __xar_case_k = op;
            if __xar_case_k == sym("i64-vec-len") {
                sym("i64vec")
            } else if __xar_case_k == sym("i32-vec-len") {
                sym("i32vec")
            } else if __xar_case_k == sym("u8-vec-len") {
                sym("u8vec")
            } else {
                sym("f32vec")
            }
        };
        if (!((nargs == 1) && al_eq(nth(0, ks), want))) {
            cons(None, concat(op.to_string(), " requires 1 arg of type ", want.to_string()))
        } else {
            cons(true, xan_vc_len_br(st, nth(0, ids), want))
        }
    } else if al_eq(op, sym("vec-len")) {
        if (!(nargs == 1)) {
            cons(None, "vec-len requires 1 arg")
        } else {
            let k0 = nth(0, ks);
            let v0 = nth(0, ids);
            if (al_truthy(&(xan_tuple_kind_p(k0))) || al_truthy(&(xan_vec_kind_p(k0)))) {
                cons(true, xan_vc_len_br(st, v0, k0))
            } else {
                xan_err_cat("vec-len unsupported on type ", k0.to_string())
            }
        }
    } else if al_eq(op, sym("len")) {
        if (!(nargs == 1)) {
            cons(None, "len requires 1 arg")
        } else {
            let k0 = nth(0, ks);
            let v0 = nth(0, ids);
            if (al_truthy(&(xan_tuple_kind_p(k0))) ||
                al_eq(k0, sym("i64vec")) ||
                al_eq(k0, sym("i32vec")) ||
                al_eq(k0, sym("u8vec")) ||
                al_eq(k0, sym("f32vec")) ||
                al_eq(k0, sym("f64vec")) ||
                al_eq(k0, sym("str")) ||
                al_truthy(&(xan_vec_kind_p(k0))) ||
                al_truthy(&(xan_list_kind_p(k0)))) {
                cons(true, xan_vc_len_br(st, v0, k0))
            } else {
                xan_err_cat("len unsupported on type ", k0.to_string())
            }
        }
    } else if al_eq(op, sym("length")) {
        if (!(nargs == 1)) {
            cons(None, "length requires 1 arg")
        } else {
            let k0 = nth(0, ks);
            let v0 = nth(0, ids);
            if (al_truthy(&(xan_tuple_kind_p(k0))) ||
                al_eq(k0, sym("str")) ||
                al_truthy(&(xan_vec_kind_p(k0))) ||
                al_truthy(&(xan_list_kind_p(k0)))) {
                cons(true, xan_vc_len_br(st, v0, k0))
            } else {
                cons(None, concat("length unsupported on typed vector/type ", k0.to_string(), " (use len)"))
            }
        }
    } else {
        xan_err_cat("Unsupported vector op: ", op.to_string())
    }
}

/// vec-ref branch: constant-index or homogeneous tuple indexing and bounds-checked (vec T) indexing.
pub fn xan_vc_vec_op_ref_br(op: Val, ids: Val, ks: Val, st: Val, nargs: Val) -> Val {
    if al_eq(op, sym("vec-ref")) {
        if (!(nargs == 2)) {
            cons(None, "vec-ref requires 2 args")
        } else {
            let k0 = nth(0, ks);
            let k1 = nth(1, ks);
            let v_id = nth(0, ids);
            let i_id = nth(1, ids);
            if (!(al_eq(k1, sym("int")))) {
                cons(None, concat("vec-ref requires int index, got ", k1.to_string()))
            } else if al_truthy(&(xan_tuple_kind_p(k0))) {
                let elem_ks = tail(k0);
                let tn = xan_proper_list_len(elem_ks);
                let s1 = xan_st_assume_tuple_len(st, v_id, k0);
                let lr = xan_st_vlen(s1, v_id);
                let lid = head(lr);
                let s1b = tail(lr);
                let c = xan_vc_known_const(i_id, al_at(s1b, 3));
                if (!c.is_none()) {
                    if ((c < 0) || (c >= tn)) {
                        cons(
                            None,
                            concat("vec-ref tuple index ", c.to_string(), " out of bounds for tuple of length ", tn.to_string())
                        )
                    } else {
                        xan_let_ok(
                            (r2(xan_vc_prove_index(s1b, i_id, lid, "vec-ref tuple")))(),
                            {
                                let ek = nth(c, elem_ks);
                                let vd = (al_at(r2, 1)).get(v_id);
                                if (al_eq(al_at(vd, 0), sym("app")) &&
                                    al_eq(al_at(vd, 1), sym("tuple")) &&
                                    (c < xan_proper_list_len(al_at(vd, 2)))) {
                                    cons(true, vec![nth(c, al_at(vd, 2)), ek, r2])
                                } else {
                                    let ar = xan_st_app(r2, concat("tup-ref:", c.to_string()), cons(sym("tup-ref"), c), vec![v_id], ek);
                                    cons(true, vec![head(ar), xan_utd_kind(ek), tail(ar)])
                                }
                            }
                        )
                    }
                } else if (!al_truthy(&(xan_all_kinds_equal_p(elem_ks)))) {
                    cons(None, "vec-ref on heterogeneous tuple requires a provably constant index")
                } else {
                    xan_let_ok(
                        (r2(xan_vc_prove_index(s1b, i_id, lid, "vec-ref tuple")))(),
                        {
                            let ek = head(elem_ks);
                            let ar = xan_st_app(r2, "vref:tuple", cons(sym("vref"), sym("tuple")), vec![v_id, i_id], ek);
                            cons(true, vec![head(ar), xan_utd_kind(ek), tail(ar)])
                        }
                    )
                }
            } else if (pairp(k0) && al_eq(head(k0), sym("vec"))) {
                let ek = tail(k0);
                let lr = xan_st_vlen(st, v_id);
                let lid = head(lr);
                let s1 = tail(lr);
                xan_let_ok(
                    (r2(xan_vc_prove_index(s1, i_id, lid, "vec-ref")))(),
                    {
                        let ar = xan_st_app(r2, "vref:vec", cons(sym("vref"), sym("vec")), vec![v_id, i_id], ek);
                        cons(true, vec![head(ar), xan_utd_kind(ek), tail(ar)])
                    }
                )
            } else {
                cons(None, concat("vec-ref requires tuple or parameterized (vec T), got ", k0.to_string()))
            }
        }
    } else {
        xan_err_cat("Unsupported vector op: ", op.to_string())
    }
}

/// Typed vector constructors and accessors (*-vec-make, *-vec-ref, *-vec-set) with cap, bounds and domain VCs.
pub fn xan_vc_vec_op_typed_br(op: Val, ids: Val, ks: Val, st: Val, nargs: Val) -> Val {
    if (al_eq(op, sym("i64-vec-make")) ||
        al_eq(op, sym("i32-vec-make")) ||
        al_eq(op, sym("u8-vec-make")) ||
        al_eq(op, sym("f32-vec-make"))) {
        if (!(nargs == 2)) {
            xan_err_cat(op.to_string(), " requires 2 args")
        } else {
            let vt = {
                let __xar_case_k = op;
                if __xar_case_k == sym("i64-vec-make") {
                    sym("i64vec")
                } else if __xar_case_k == sym("i32-vec-make") {
                    sym("i32vec")
                } else if __xar_case_k == sym("u8-vec-make") {
                    sym("u8vec")
                } else {
                    sym("f32vec")
                }
            };
            let n_id = nth(0, ids);
            let v_id = nth(1, ids);
            if (!(al_eq(nth(0, ks), sym("int")))) {
                xan_err_cat(op.to_string(), " size must be int")
            } else {
                xan_let_ok(
                    (r1(xan_vc_prove_range(st, n_id, 0, xan_vc_vec_cap_for(vt), concat(op.to_string(), " length cap"))))(r2(xan_vc_prove_vec_elem_range(r1, vt, v_id, nth(1, ks)))),
                    {
                        let ar = xan_st_app(r2, concat("vmake:", vt.to_string()), cons(sym("vmake"), vt), vec![n_id, v_id], vt);
                        let vid = head(ar);
                        let lr = xan_st_vlen(tail(ar), vid);
                        let s3 = xan_st_add_eq_int(tail(lr), xan_lin_sub(xan_lin_var(head(lr)), xan_lin_var(n_id)));
                        cons(true, vec![vid, vt, s3])
                    }
                )
            }
        }
    } else if (al_eq(op, sym("i64-vec-ref")) ||
        al_eq(op, sym("i32-vec-ref")) ||
        al_eq(op, sym("u8-vec-ref")) ||
        al_eq(op, sym("f32-vec-ref"))) {
        if (!(nargs == 2)) {
            xan_err_cat(op.to_string(), " requires 2 args")
        } else {
            let vt = {
                let __xar_case_k = op;
                if __xar_case_k == sym("i64-vec-ref") {
                    sym("i64vec")
                } else if __xar_case_k == sym("i32-vec-ref") {
                    sym("i32vec")
                } else if __xar_case_k == sym("u8-vec-ref") {
                    sym("u8vec")
                } else {
                    sym("f32vec")
                }
            };
            let v_id = nth(0, ids);
            let i_id = nth(1, ids);
            if (!(al_eq(nth(0, ks), vt) && al_eq(nth(1, ks), sym("int")))) {
                xan_err_cat(op.to_string(), " type mismatch")
            } else {
                let lr = xan_st_vlen(st, v_id);
                let lid = head(lr);
                let s1 = tail(lr);
                xan_let_ok(
                    (r2(xan_vc_prove_index(s1, i_id, lid, op.to_string())))(),
                    {
                        let ek = xan_vc_vec_elem_kind(vt);
                        let ar = xan_st_app(r2, concat("vref:", vt.to_string()), cons(sym("vref"), vt), vec![v_id, i_id], ek);
                        let rid = head(ar);
                        let s2 = tail(ar);
                        let s3 = (if al_eq(vt, sym("u8vec")) { xan_st_add_le(xan_st_add_le(s2, xan_lin_var_c(rid, -1)), xan_lin_add(xan_lin_var(rid), xan_lin_const(-255))) } else { (if al_eq(vt, sym("i32vec")) { xan_st_add_le(xan_st_add_le(s2, xan_lin_add(xan_lin_var_c(rid, -1), xan_lin_const(xan_i32_min()))), xan_lin_add(xan_lin_var(rid), xan_lin_const((0 - xan_i32_max())))) } else { (if al_eq(vt, sym("i64vec")) { xan_st_assume_range(s2, rid, xan_i64_raw_min(), xan_i64_raw_max()) } else { s2 }) }) });
                        cons(true, vec![rid, ek, s3])
                    }
                )
            }
        }
    } else if (al_eq(op, sym("i64-vec-set")) ||
        al_eq(op, sym("i32-vec-set")) ||
        al_eq(op, sym("u8-vec-set")) ||
        al_eq(op, sym("f32-vec-set"))) {
        if (!(nargs == 3)) {
            xan_err_cat(op.to_string(), " requires 3 args")
        } else {
            let vt = {
                let __xar_case_k = op;
                if __xar_case_k == sym("i64-vec-set") {
                    sym("i64vec")
                } else if __xar_case_k == sym("i32-vec-set") {
                    sym("i32vec")
                } else if __xar_case_k == sym("u8-vec-set") {
                    sym("u8vec")
                } else {
                    sym("f32vec")
                }
            };
            let v_id = nth(0, ids);
            let i_id = nth(1, ids);
            let x_id = nth(2, ids);
            if (!(al_eq(nth(0, ks), vt) && al_eq(nth(1, ks), sym("int")))) {
                xan_err_cat(op.to_string(), " type mismatch")
            } else {
                let lr = xan_st_vlen(st, v_id);
                let lid = head(lr);
                let s1 = tail(lr);
                xan_let_ok(
                    (r2(xan_vc_prove_index(s1, i_id, lid, op.to_string())))(r3(xan_vc_prove_vec_elem_range(r2, vt, x_id, nth(2, ks)))),
                    {
                        let ar = xan_st_app(r3, concat("vset:", vt.to_string()), cons(sym("vset"), vt), vec![v_id, i_id, x_id], vt);
                        let nid = head(ar);
                        let nlr = xan_st_vlen(tail(ar), nid);
                        let s4 = xan_st_add_eq_int(tail(nlr), xan_lin_sub(xan_lin_var(head(nlr)), xan_lin_var(lid)));
                        cons(true, vec![nid, vt, s4])
                    }
                )
            }
        }
    } else {
        xan_err_cat("Unsupported vector op: ", op.to_string())
    }
}

/// Typed vector arithmetic and scans (add/dot, f32 scale, u8 find, *-vec-sum) with length and range facts.
pub fn xan_vc_vec_op_arith_br(op: Val, ids: Val, ks: Val, st: Val, nargs: Val) -> Val {
    if (al_eq(op, sym("i32-vec-add")) ||
        al_eq(op, sym("f32-vec-add")) ||
        al_eq(op, sym("i32-vec-dot"))) {
        if (!(nargs == 2)) {
            xan_err_cat(op.to_string(), " requires 2 args")
        } else {
            let vt = (if al_eq(op, sym("f32-vec-add")) { sym("f32vec") } else { sym("i32vec") });
            let a_id = nth(0, ids);
            let b_id = nth(1, ids);
            if (!(al_eq(nth(0, ks), vt) && al_eq(nth(1, ks), vt))) {
                xan_err_cat(op.to_string(), " type mismatch")
            } else {
                let la = xan_st_vlen(st, a_id);
                let lb = xan_st_vlen(tail(la), b_id);
                xan_let_ok(
                    (er(xan_vc_prove_int_eq(tail(lb), head(la), head(lb), concat(op.to_string(), " equal lengths"))))(),
                    if al_eq(op, sym("i32-vec-dot")) {
                        {
                            let ar = xan_st_app(er, "i32dot", sym("i32dot"), vec![a_id, b_id], sym("int"));
                            cons(true, vec![head(ar), sym("int"), tail(ar)])
                        }
                    } else {
                        {
                            let ar = xan_st_app(er, concat("vadd:", vt.to_string()), cons(sym("vadd"), vt), vec![a_id, b_id], vt);
                            let nid = head(ar);
                            let nlr = xan_st_vlen(tail(ar), nid);
                            let s3 = xan_st_add_eq_int(tail(nlr), xan_lin_sub(xan_lin_var(head(nlr)), xan_lin_var(head(la))));
                            cons(true, vec![nid, vt, s3])
                        }
                    }
                )
            }
        }
    } else if al_eq(op, sym("f32-vec-scale")) {
        if (!(nargs == 2)) {
            cons(None, "f32-vec-scale requires 2 args")
        } else {
            let a_id = nth(0, ids);
            let k_id = nth(1, ids);
            if (!(al_eq(nth(0, ks), sym("f32vec")) && al_eq(nth(1, ks), sym("float")))) {
                cons(None, "f32-vec-scale type mismatch (expected f32-vec and f64)")
            } else {
                let la = xan_st_vlen(st, a_id);
                let ar = xan_st_app(tail(la), "f32scale", sym("f32scale"), vec![a_id, k_id], sym("f32vec"));
                let nid = head(ar);
                let nlr = xan_st_vlen(tail(ar), nid);
                let s3 = xan_st_add_eq_int(tail(nlr), xan_lin_sub(xan_lin_var(head(nlr)), xan_lin_var(head(la))));
                cons(true, vec![nid, sym("f32vec"), s3])
            }
        }
    } else if al_eq(op, sym("u8-vec-find")) {
        if (!(nargs == 3)) {
            cons(None, "u8-vec-find requires 3 args")
        } else {
            let v_id = nth(0, ids);
            let b_id = nth(1, ids);
            let s_id = nth(2, ids);
            if (!(al_eq(nth(0, ks), sym("u8vec")) &&
                al_eq(nth(1, ks), sym("int")) &&
                al_eq(nth(2, ks), sym("int")))) {
                cons(None, "u8-vec-find type mismatch")
            } else {
                let lr = xan_st_vlen(st, v_id);
                let lid = head(lr);
                let s1 = tail(lr);
                xan_let_ok(
                    (r1(xan_vc_prove_range(s1, b_id, 0, 255, "u8-vec-find byte")))(
                        r2(xan_vc_prove_le(r1, xan_lin_var_c(s_id, -1), "u8-vec-find start >= 0")),
                        r3(xan_vc_prove_le(r2, xan_lin_diff(s_id, lid), "u8-vec-find start <= len"))
                    ),
                    {
                        let ar = xan_st_app(r3, "u8find", sym("u8find"), vec![v_id, b_id, s_id], sym("int"));
                        let rid = head(ar);
                        let s4 = xan_st_add_le(tail(ar), xan_lin_add(xan_lin_var_c(rid, -1), xan_lin_const(-1)));
                        let s5 = xan_st_add_le(s4, xan_lin_lt(rid, lid));
                        cons(true, vec![rid, sym("int"), s5])
                    }
                )
            }
        }
    } else if (al_eq(op, sym("i64-vec-sum")) || al_eq(op, sym("i32-vec-sum")) || al_eq(op, sym("u8-vec-sum"))) {
        let want = {
            let __xar_case_k = op;
            if __xar_case_k == sym("i64-vec-sum") {
                sym("i64vec")
            } else if __xar_case_k == sym("i32-vec-sum") {
                sym("i32vec")
            } else {
                sym("u8vec")
            }
        };
        if (!((nargs == 1) && al_eq(nth(0, ks), want))) {
            cons(None, concat(op.to_string(), " requires 1 arg of type ", want.to_string()))
        } else {
            let vid = nth(0, ids);
            let lr = xan_st_vlen(st, vid);
            let lid = head(lr);
            let ar = xan_st_app(tail(lr), concat("vsum:", want.to_string()), cons(sym("vsum"), want), vec![vid], sym("int"));
            let rid = head(ar);
            let s0 = tail(ar);
            let s1 = (if al_eq(op, sym("u8-vec-sum")) { xan_st_add_le(xan_st_add_le(s0, xan_lin_var_c(rid, -1)), xan_lin_sub(xan_lin_var(rid), xan_lin_var_c(lid, 255))) } else { (if al_eq(op, sym("i32-vec-sum")) { xan_st_add_le(xan_st_add_le(s0, xan_lin_add(xan_lin_var_c(lid, xan_i32_min()), xan_lin_var_c(rid, -1))), xan_lin_sub(xan_lin_var(rid), xan_lin_var_c(lid, xan_i32_max()))) } else { xan_st_add_le(xan_st_add_le(s0, xan_lin_add(xan_lin_var_c(lid, xan_i64_raw_min()), xan_lin_var_c(rid, -1))), xan_lin_sub(xan_lin_var(rid), xan_lin_var_c(lid, xan_i64_raw_max()))) }) });
            cons(true, vec![rid, sym("int"), s1])
        }
    } else {
        xan_err_cat("Unsupported vector op: ", op.to_string())
    }
}

/// Route one vector-op branch to its group evaluator, returning (cons t branch) or a (cons nil msg) rejection.
pub fn xan_vc_vec_op_br(op: Val, ids: Val, ks: Val, st: Val, nargs: Val) -> Val {
    if (al_eq(op, sym("i64-vec-len")) ||
        al_eq(op, sym("i32-vec-len")) ||
        al_eq(op, sym("u8-vec-len")) ||
        al_eq(op, sym("f32-vec-len")) ||
        al_eq(op, sym("vec-len")) ||
        al_eq(op, sym("len")) ||
        al_eq(op, sym("length"))) {
        xan_vc_vec_op_len_br(op, ids, ks, st, nargs)
    } else if al_eq(op, sym("vec-ref")) {
        xan_vc_vec_op_ref_br(op, ids, ks, st, nargs)
    } else if (al_eq(op, sym("i64-vec-make")) ||
        al_eq(op, sym("i32-vec-make")) ||
        al_eq(op, sym("u8-vec-make")) ||
        al_eq(op, sym("f32-vec-make")) ||
        al_eq(op, sym("i64-vec-ref")) ||
        al_eq(op, sym("i32-vec-ref")) ||
        al_eq(op, sym("u8-vec-ref")) ||
        al_eq(op, sym("f32-vec-ref")) ||
        al_eq(op, sym("i64-vec-set")) ||
        al_eq(op, sym("i32-vec-set")) ||
        al_eq(op, sym("u8-vec-set")) ||
        al_eq(op, sym("f32-vec-set"))) {
        xan_vc_vec_op_typed_br(op, ids, ks, st, nargs)
    } else {
        xan_vc_vec_op_arith_br(op, ids, ks, st, nargs)
    }
}

/// Symbolically evaluate typed vector ops, tuple vec-len/vec-ref, and len/length, discharging bounds, cap, and domain VCs.
pub fn xan_vc_eval_vec_op(op: Val, brs: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        let ids = al_at(b, 0);
        xan_let_ok(
            (br(xan_vc_vec_op_br(op, ids, al_at(b, 1), al_at(b, 2), xan_proper_list_len(ids))))(),
            xan_vc_eval_vec_op(op, tail(brs), cons(br, acc))
        )
    }
}

/// Shared result of the *-get-or / list-head-or lookups: prove an int default fix61 where the element kind ek may
/// hold an int, then return the lookup branch, whose value is unvalidated (stored values are never checked against T).
// local
fn xan_vc_get_or_br(op: Val, app_op: Val, ids: Val, dflt_id: Val, dk: Val, ek: Val, st: Val) -> Val {
    xan_let_ok(
        (s1(
            if (al_eq(dk, sym("int")) &&
                    (al_eq(ek, sym("int")) || al_truthy(&(xan_kind_opt_or_union_has_int_p(ek))))) {
                xan_vc_prove_range(st, dflt_id, xan_fx_min(), xan_fx_max(), concat(op.to_string(), " default fix61"))
            } else {
                cons(true, st)
            }
        ))(),
        {
            let ar = xan_st_app(s1, app_op.to_string(), app_op, ids, ek);
            cons(true, vec![head(ar), xan_utd_kind(ek), tail(ar)])
        }
    )
}

/// Symbolically evaluate safe stdlib helpers (map-get-or, get-or, vec-get-or, pvec-get-or, list-head-or, try-parse-lisp),
/// checking argument types and fix61 defaults; element results are opaque terms of unvalidated (utd) kind.
pub fn xan_vc_eval_safe_stdlib(op: Val, brs: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        let ids = al_at(b, 0);
        let ks = al_at(b, 1);
        let st = al_at(b, 2);
        let nargs = xan_proper_list_len(ids);
        if (al_eq(op, sym("map-get-or")) || al_eq(op, sym("get-or"))) {
            if (!(nargs == 3)) {
                xan_err_cat(op.to_string(), " requires 3 args")
            } else {
                let mk = nth(0, ks);
                let kk = nth(1, ks);
                let dk = nth(2, ks);
                if (!(pairp(mk) && al_eq(head(mk), sym("map")) && pairp(tail(mk)))) {
                    xan_err_cat(op.to_string(), " requires parameterized (map K V) container")
                } else if (!(al_truthy(&(xan_kind_compat_p(kk, head(tail(mk))))) &&
                    al_truthy(&(xan_kind_compat_p(dk, tail(tail(mk))))))) {
                    xan_err_cat(op.to_string(), " key/default type mismatch")
                } else {
                    xan_let_ok(
                        (br(xan_vc_get_or_br(op, sym("map-get-or"), ids, nth(2, ids), dk, tail(tail(mk)), st)))(),
                        xan_vc_eval_safe_stdlib(op, tail(brs), cons(br, acc))
                    )
                }
            }
        } else if (al_eq(op, sym("vec-get-or")) || al_eq(op, sym("pvec-get-or"))) {
            if (!(nargs == 3)) {
                xan_err_cat(op.to_string(), " requires 3 args")
            } else {
                let tag = (if al_eq(op, sym("vec-get-or")) { sym("vec") } else { sym("pvec") });
                let vk = nth(0, ks);
                let ik = nth(1, ks);
                let dk = nth(2, ks);
                if (!(pairp(vk) && al_eq(head(vk), tag) && al_eq(ik, sym("int")))) {
                    cons(
                        None,
                        concat(op.to_string(), " requires parameterized (", tag.to_string(), " T) and i64 index")
                    )
                } else if (!(al_truthy(&(xan_kind_compat_p(dk, tail(vk)))))) {
                    xan_err_cat(op.to_string(), " default type mismatch")
                } else {
                    xan_let_ok(
                        (br(xan_vc_get_or_br(op, op, ids, nth(2, ids), dk, tail(vk), st)))(),
                        xan_vc_eval_safe_stdlib(op, tail(brs), cons(br, acc))
                    )
                }
            }
        } else if al_eq(op, sym("list-head-or")) {
            if (!(nargs == 2)) {
                cons(None, "list-head-or requires 2 args")
            } else {
                let lk = nth(0, ks);
                let dk = nth(1, ks);
                if al_eq(lk, sym("empty-list")) {
                    xan_vc_eval_safe_stdlib(op, tail(brs), cons(vec![nth(1, ids), dk, st], acc))
                } else if (pairp(lk) && al_eq(head(lk), sym("list"))) {
                    let ek = tail(lk);
                    if (!(al_truthy(&(xan_kind_compat_p(dk, ek))))) {
                        cons(None, "list-head-or default type mismatch")
                    } else {
                        xan_let_ok(
                            (br(xan_vc_get_or_br(op, op, ids, nth(1, ids), dk, ek, st)))(),
                            xan_vc_eval_safe_stdlib(op, tail(brs), cons(br, acc))
                        )
                    }
                } else {
                    cons(None, "list-head-or requires parameterized (list T) container")
                }
            }
        } else if al_eq(op, sym("try-parse-lisp")) {
            if (!((nargs == 1) && al_eq(nth(0, ks), sym("str")))) {
                cons(None, "try-parse-lisp requires 1 str argument")
            } else {
                let ar = xan_st_app(st, "try-parse-lisp", sym("try-parse-lisp"), ids, sym("vec"));
                let rid = head(ar);
                xan_vc_eval_safe_stdlib(op, tail(brs), cons(vec![rid, sym("vec"), tail(ar)], acc))
            }
        } else {
            xan_err_cat("Unsupported safe stdlib op: ", op.to_string())
        }
    }
}

/// Extract (ctor-name . field-ids) if a term ID directly denotes an ADT constructor application.
pub fn xan_vc_ctor_info_of(tid: Val, terms: Val) -> Val {
    if (!terms.contains_key(tid)) {
        None
    } else {
        let d = terms.get(tid);
        if (al_eq(al_at(d, 0), sym("app")) && pairp(al_at(d, 1)) && al_eq(head(al_at(d, 1)), sym("ctor"))) {
            cons(tail(al_at(d, 1)), al_at(d, 2))
        } else {
            None
        }
    }
}

/// Search path term-equality hypotheses to find a known ADT constructor bound to a scrutinee term.
pub fn xan_vc_find_bound_ctor_loop(sv: Val, teqs: Val, terms: Val) -> Val {
    if teqs.is_none() {
        None
    } else {
        let p = head(teqs);
        let other = (if (head(p) == sv) { tail(p) } else { (if (tail(p) == sv) { head(p) } else { None }) });
        if other.is_none() {
            xan_vc_find_bound_ctor_loop(sv, tail(teqs), terms)
        } else {
            let ci = xan_vc_ctor_info_of(other, terms);
            if (!ci.is_none()) {
                ci
            } else {
                xan_vc_find_bound_ctor_loop(sv, tail(teqs), terms)
            }
        }
    }
}

/// Return the known ADT constructor and field IDs for a scrutinee term from its descriptor or path equalities.
pub fn xan_vc_find_bound_ctor(sv: Val, st: Val) -> Val {
    let c0 = xan_vc_ctor_info_of(sv, al_at(st, 1));
    if (!c0.is_none()) {
        c0
    } else {
        xan_vc_find_bound_ctor_loop(sv, al_at(st, 4), al_at(st, 1))
    }
}

/// Is a match pattern catch-all-like (_, else, t, a binding variable, or an (or ...) with such an alternative)?
pub fn xan_pat_wild_like_p(pat: Val, vmap: Val) -> Val {
    if (al_eq(pat, sym("_")) || al_eq(pat, sym("else")) || al_eq(pat, true)) {
        true
    } else if al_eq(pat, sym("__xt18a_end")) {
        None
    } else if (symbolp(pat) && (!pat.is_none())) {
        (!(vmap.contains_key(pat) && (al_at(vmap.get(pat), 2)).is_none()))
    } else if (pairp(pat) && al_eq(head(pat), sym("or"))) {
        xan_pats_any_wild_like_p(tail(pat), vmap)
    } else {
        None
    }
}

/// Does any pattern in a list look like a catch-all (see xan-pat-wild-like-p)?
pub fn xan_pats_any_wild_like_p(ps: Val, vmap: Val) -> Val {
    if (!pairp(ps)) {
        None
    } else if al_truthy(&(xan_pat_wild_like_p(head(ps), vmap))) {
        true
    } else {
        xan_pats_any_wild_like_p(tail(ps), vmap)
    }
}

/// Match an arm against scrutinee (sv, sk0) -> (cons t (vec matched-env-sts fallthrough-sts)) | (cons nil err); a utd
/// scrutinee matches on its stripped kind, binders stay utd, and catch-all or t/nil arms on it fail closed.
/// `trust-inv` tracks whether the scrutinee comes from a validated ADT value so variant field invariants may be assumed.
pub fn xan_vc_match_pat(pat: Val, sv: Val, sk0: Val, env: Val, st: Val, genv: Val, from_or: Val, is_top: Val, trust_inv: Val) -> Val {
    let u = xan_utd_p(sk0);
    let sk = xan_strip_utd(sk0);
    if al_truthy(&(xan_t18a_pat_p(pat))) {
        xan_t18a_vc_match_pat(pat, sv, sk0, env, st, genv, trust_inv)
    } else if (al_truthy(&(u)) &&
        al_truthy(&(is_top)) &&
        pairp(sk) &&
        (al_eq(head(sk), sym("data")) || al_eq(head(sk), sym("struct"))) &&
        al_truthy(&(xan_pat_wild_like_p(pat, xan_ge_vmap(genv))))) {
        cons(
            None,
            concat("Catch-all match arm on an unvalidated ADT/struct value (payload, element or generic field) is unmodeled; match every constructor explicitly: ", sk.to_string())
        )
    } else if (al_truthy(&(u)) && (al_eq(pat, true) || pat.is_none())) {
        cons(None, concat("Pattern t/nil on an unvalidated value is unmodeled: ", sk.to_string()))
    } else if (al_truthy(&(u)) && (numberp(pat) || stringp(pat))) {
        cons(
            None,
            concat("Literal pattern on an unvalidated value (payload, element or generic field) is unmodeled: ", sk.to_string())
        )
    } else if al_eq(pat, sym("_")) {
        cons(true, vec![vec![cons(env, st)], None])
    } else if al_truthy(&(xan_name_sym_p(pat))) {
        let vmap = xan_ge_vmap(genv);
        if (vmap.contains_key(pat) && (al_at(vmap.get(pat), 2)).is_none()) {
            if (!(pairp(sk) && al_eq(head(sk), sym("data")) && al_eq(head(tail(sk)), al_at(vmap.get(pat), 0)))) {
                cons(
                    None,
                    concat("ADT pattern '", pat.to_string(), "' does not match scrutinee type ", sk.to_string())
                )
            } else {
                let bc = xan_vc_find_bound_ctor(sv, st);
                if (!bc.is_none()) {
                    if al_eq(head(bc), pat) {
                        cons(true, vec![vec![cons(env, st)], None])
                    } else {
                        cons(true, vec![None, vec![st]])
                    }
                } else {
                    let cr = xan_st_app(st, concat("ctor:", pat.to_string()), cons(sym("ctor"), pat), None, sk);
                    let cid = head(cr);
                    let s1 = tail(cr);
                    let m_st = xan_st_add_teq(s1, sv, cid);
                    let f_st = xan_st_add_tne(s1, sv, cid);
                    xan_let_ok(
                        (mp(xan_vc_prune_states(vec![m_st], None)))(fp(xan_vc_prune_states(vec![f_st], None))),
                        cons(true, vec![xan_vc_tag_env(env, mp, None), fp])
                    )
                }
            }
        } else {
            cons(true, vec![vec![cons(map_put(env, pat, cons(sv, sk0)), st)], None])
        }
    } else if al_eq(pat, true) {
        if al_eq(sk, sym("bool")) {
            xan_let_ok(
                (mp(xan_vc_prune_states(vec![xan_st_add_teq(st, sv, xan_st_true_id())], None)))(fp(xan_vc_prune_states(vec![xan_st_add_tne(st, sv, xan_st_true_id())], None))),
                cons(true, vec![xan_vc_tag_env(env, mp, None), fp])
            )
        } else if (al_truthy(&(is_top)) && (!al_truthy(&(from_or))) && pairp(sk) && al_eq(head(sk), sym("data"))) {
            cons(true, vec![vec![cons(env, st)], None])
        } else {
            xan_err_cat("Pattern 't' is not a valid wildcard for type ", sk.to_string())
        }
    } else if pat.is_none() {
        if al_eq(sk, sym("bool")) {
            xan_let_ok(
                (mp(xan_vc_prune_states(vec![xan_st_add_teq(st, sv, xan_st_false_id())], None)))(fp(xan_vc_prune_states(vec![xan_st_add_tne(st, sv, xan_st_false_id())], None))),
                cons(true, vec![xan_vc_tag_env(env, mp, None), fp])
            )
        } else if al_truthy(&(xan_list_kind_p(sk))) {
            let lr = xan_st_vlen(st, sv);
            let lid = head(lr);
            let s1 = tail(lr);
            xan_let_ok(
                (mp(xan_vc_prune_states(vec![xan_st_add_eq_int(s1, xan_lin_var(lid))], None)))(fp(xan_vc_prune_states(vec![xan_st_add_le(s1, xan_lin_add(xan_lin_var_c(lid, -1), xan_lin_const(1)))], None))),
                cons(true, vec![xan_vc_tag_env(env, mp, None), fp])
            )
        } else {
            xan_err_cat("Pattern 'nil' does not match type ", sk.to_string())
        }
    } else if numberp(pat) {
        if (!al_truthy(&(xan_int_k_p(sk)))) {
            cons(None, concat("Integer pattern ", pat.to_string(), " does not match type ", sk.to_string()))
        } else {
            let m_st = xan_st_add_eq_int(st, xan_lin_add(xan_lin_var(sv), xan_lin_const((0 - pat))));
            let f1 = xan_st_add_le(st, xan_lin_add(xan_lin_var(sv), xan_lin_const((1 + (0 - pat)))));
            let f2 = xan_st_add_le(st, xan_lin_add(xan_lin_var_c(sv, -1), xan_lin_const((pat + 1))));
            xan_let_ok(
                (mp(xan_vc_prune_states(vec![m_st], None)))(fp(xan_vc_prune_states(vec![f1, f2], None))),
                cons(true, vec![xan_vc_tag_env(env, mp, None), fp])
            )
        }
    } else if stringp(pat) {
        if (!(al_eq(sk, sym("str")))) {
            xan_err_cat("String pattern does not match type ", sk.to_string())
        } else {
            let lr = xan_st_lit(st, pat, sym("str"));
            let lid = head(lr);
            let s1 = tail(lr);
            xan_let_ok(
                (mp(xan_vc_prune_states(vec![xan_st_add_teq(s1, sv, lid)], None)))(fp(xan_vc_prune_states(vec![xan_st_add_tne(s1, sv, lid)], None))),
                cons(true, vec![xan_vc_tag_env(env, mp, None), fp])
            )
        }
    } else if (pairp(pat) && al_truthy(&(xan_proper_list_p(pat))) && symbolp(head(pat))) {
        let hd = head(pat);
        if al_eq(hd, sym("or")) {
            xan_vc_match_or_alts(tail(pat), sv, sk0, env, vec![st], genv, trust_inv, None)
        } else if xan_ge_vmap(genv).contains_key(hd) {
            xan_vc_match_adt_ctor(hd, tail(pat), sv, sk, env, st, genv, trust_inv)
        } else {
            xan_err_cat("Unsupported match pattern: ", hd.to_string())
        }
    } else {
        cons(None, "Unsupported match pattern")
    }
}

/// Match an ADT constructor pattern `(hd pats...)` against scrutinee `(sv, sk)`, assuming declared and instantiated
/// field invariants on non-wildcard binders whenever `trust-inv` holds and `sv` was not passed unvalidated.
pub fn xan_vc_match_adt_ctor(hd: Val, pats: Val, sv: Val, sk: Val, env: Val, st: Val, genv: Val, trust_inv: Val) -> Val {
    let vrec = xan_ge_vmap(genv).get(hd);
    let dname = al_at(vrec, 0);
    let fspecs = al_at(vrec, 2);
    if (!(pairp(sk) && al_eq(head(sk), sym("data")) && al_eq(head(tail(sk)), dname))) {
        cons(
            None,
            concat("ADT pattern '", hd.to_string(), "' does not match scrutinee type ", sk.to_string())
        )
    } else {
        let drec = xan_ge_dmap(genv).get(dname);
        let tp_bind = xan_bind_tparams(al_at(drec, 0), tail(tail(sk)), HashMap::new());
        let fks_r = xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind, None);
        if head(fks_r).is_none() {
            xan_err_cat("Could not resolve ADT field types for ", hd.to_string())
        } else {
            let fks = tail(fks_r);
            let bc = xan_vc_find_bound_ctor(sv, st);
            let eff_trust = (if al_truthy(&(trust_inv)) { (!(al_truthy(&(xan_t12_ev_utd_arg_p(sv, st))))) } else { None });
            if (!bc.is_none()) {
                if al_eq(head(bc), hd) {
                    xan_let_ok(
                        (msts(
                            if al_truthy(&(eff_trust)) {
                                xan_t12_match_field_invs(pats, fspecs, tp_bind, tail(bc), fks, vec![st], genv)
                            } else {
                                cons(true, vec![st])
                            }
                        ))(),
                        xan_vc_match_subpats(pats, tail(bc), fks, xan_vc_tag_env(env, msts, None), None, genv, eff_trust)
                    )
                } else {
                    cons(true, vec![None, vec![st]])
                }
            } else {
                let ar = xan_vc_alloc_adt_fields(pats, fks, st, None);
                let fids = head(ar);
                let s1 = tail(ar);
                let cr = xan_st_app(s1, concat("ctor:", hd.to_string()), cons(sym("ctor"), hd), fids, sk);
                let cid = head(cr);
                let s2 = tail(cr);
                let sr_sv = xan_st_sizeof(s2, sv);
                let s3 = xan_vc_add_adt_sizeof_eq(head(sr_sv), fids, fks, tail(sr_sv));
                let m_st = xan_st_add_teq(s3, sv, cid);
                let f_st = xan_st_add_tne(s2, sv, cid);
                xan_let_ok(
                    (mp(xan_vc_prune_states(vec![m_st], None)))(
                        fp(xan_vc_prune_states(vec![f_st], None)),
                        msts(
                            if al_truthy(&(eff_trust)) {
                                xan_t12_match_field_invs(pats, fspecs, tp_bind, fids, fks, mp, genv)
                            } else {
                                cons(true, mp)
                            }
                        )
                    ),
                    xan_vc_match_subpats(pats, fids, fks, xan_vc_tag_env(env, msts, None), fp, genv, eff_trust)
                )
            }
        }
    }
}

/// Pair a symbolic environment with every state in a list.
pub fn xan_vc_tag_env(env: Val, sts: Val, acc: Val) -> Val {
    if sts.is_none() {
        reverse(acc)
    } else {
        xan_vc_tag_env(env, tail(sts), cons(cons(env, head(sts)), acc))
    }
}

/// Resolve formal struct/ADT field type specs into concrete semantic kinds under a type-parameter binding map.
pub fn xan_vc_field_kinds(fspecs: Val, smap: Val, dmap: Val, tp_bind: Val, acc: Val) -> Val {
    if fspecs.is_none() {
        cons(true, reverse(acc))
    } else {
        let k = xan_type_kind(tail(head(fspecs)), smap, dmap, tp_bind);
        if k.is_none() {
            cons(None, None)
        } else {
            xan_vc_field_kinds(tail(fspecs), smap, dmap, tp_bind, cons(k, acc))
        }
    }
}

/// Allocate fresh symbolic variables for unpacked ADT constructor fields. No range is assumed: payloads are never
/// checked by `match` (a forged or generic payload may be a BigInt, float or any other value).
pub fn xan_vc_alloc_adt_fields(pats: Val, fks: Val, st: Val, acc: Val) -> Val {
    if fks.is_none() {
        cons(reverse(acc), st)
    } else {
        let fk = head(fks);
        let ar = xan_st_alloc_fresh(st, vec![sym("var"), "__adt_f", xan_t12_term_kind_view(fk)]);
        xan_vc_alloc_adt_fields(tail(pats), tail(fks), tail(ar), cons(head(ar), acc))
    }
}

/// Constrain sizeof(ctor) = 1 + sum(sizeof(adt_field_i)) to enable structural termination proofs.
pub fn xan_vc_add_adt_sizeof_eq(sv_sz: Val, fids: Val, fks: Val, st: Val) -> Val {
    let r = xan_vc_sum_adt_sizes(fids, fks, st, xan_lin_const(1));
    xan_st_add_eq_int(tail(r), xan_lin_sub(xan_lin_var(sv_sz), head(r)))
}

/// Sum the structural sizeof terms of all ADT-typed fields of a constructor.
pub fn xan_vc_sum_adt_sizes(fids: Val, fks: Val, st: Val, lin_acc: Val) -> Val {
    if fids.is_none() {
        cons(lin_acc, st)
    } else {
        let k = head(fks);
        if (pairp(k) && al_eq(head(k), sym("data"))) {
            let sr = xan_st_sizeof(st, head(fids));
            xan_vc_sum_adt_sizes(tail(fids), tail(fks), tail(sr), xan_lin_add(lin_acc, xan_lin_var(head(sr))))
        } else {
            xan_vc_sum_adt_sizes(tail(fids), tail(fks), st, lin_acc)
        }
    }
}

/// Match constructor sub-patterns left-to-right against unpacked field IDs, collecting matched and fallthrough states.
pub fn xan_vc_match_subpats(pats: Val, fids: Val, fks: Val, ests: Val, fsts: Val, genv: Val, trust_inv: Val) -> Val {
    if (pats.is_none() || ests.is_none()) {
        cons(true, vec![ests, fsts])
    } else {
        xan_let_ok(
            (r(xan_vc_match_subpat_one(head(pats), head(fids), head(fks), ests, genv, trust_inv, None, fsts)))(),
            xan_vc_match_subpats(tail(pats), tail(fids), tail(fks), al_at(r, 0), al_at(r, 1), genv, trust_inv)
        )
    }
}

/// Match one constructor field pattern, expanding nested ADT fields into disjoint variants when refutable.
/// The field value is bound as unvalidated (utd): `match` never checks payload types.
pub fn xan_vc_match_subpat_one(pat: Val, fid: Val, fk: Val, ests: Val, genv: Val, trust_inv: Val, macc: Val, facc: Val) -> Val {
    if ests.is_none() {
        cons(true, vec![reverse(macc), facc])
    } else {
        let es = head(ests);
        let env1 = head(es);
        let st1 = tail(es);
        let child_trust = (if al_truthy(&(trust_inv)) { (!(al_truthy(&(xan_t12_ev_utd_arg_p(fid, st1))))) } else { None });
        let st1_2 = if al_truthy(&(child_trust)) {
            xan_st_add_ev_fact(st1, sym("inv-ok"), vec![fid])
        } else {
            st1
        };
        let need_exp = (
            pairp(fk) &&
            (
                al_eq(head(fk), sym("data")) &&
                (!(al_truthy(&(xan_pat_irrefutable_p(pat, xan_ge_vmap(genv))))))
            )
        );
        xan_let_ok(
            (er(
                if al_truthy(&(need_exp)) {
                    xan_vc_expand_adt_sts(fid, fk, vec![st1_2], genv, None)
                } else {
                    cons(true, vec![st1_2])
                }
            ))(sr(xan_vc_match_arm_sts(pat, fid, xan_utd_kind(fk), env1, er, genv, None, child_trust, None, None))),
            xan_vc_match_subpat_one(pat, fid, fk, tail(ests), genv, trust_inv, xan_rev_append(al_at(sr, 0), macc), xan_rev_append(al_at(sr, 1), facc))
        )
    }
}

/// Evaluate (or ...) pattern alternatives sequentially, threading unmatched states to subsequent alternatives.
pub fn xan_vc_match_or_alts(alts: Val, sv: Val, sk: Val, env: Val, rem_sts: Val, genv: Val, trust_inv: Val, macc: Val) -> Val {
    if (alts.is_none() || rem_sts.is_none()) {
        cons(true, vec![reverse(macc), rem_sts])
    } else {
        xan_let_ok(
            (r(xan_vc_match_or_step(head(alts), sv, sk, env, rem_sts, genv, trust_inv, None, None)))(),
            xan_vc_match_or_alts(tail(alts), sv, sk, env, al_at(r, 1), genv, trust_inv, xan_rev_append(al_at(r, 0), macc))
        )
    }
}

/// Match one (or ...) alternative pattern across all remaining unmatched states.
pub fn xan_vc_match_or_step(pat: Val, sv: Val, sk: Val, env: Val, sts: Val, genv: Val, trust_inv: Val, macc: Val, facc: Val) -> Val {
    if sts.is_none() {
        cons(true, vec![reverse(macc), reverse(facc)])
    } else {
        xan_let_ok(
            (r(xan_vc_match_pat(pat, sv, sk, env, head(sts), genv, true, None, trust_inv)))(),
            xan_vc_match_or_step(pat, sv, sk, env, tail(sts), genv, trust_inv, xan_rev_append(al_at(r, 0), macc), xan_rev_append(al_at(r, 1), facc))
        )
    }
}

/// Expand a data-typed value sv into disjoint variant states so nested ADT matches close cleanly!
pub fn xan_vc_expand_adt_variants(vlist: Val, sv: Val, sk: Val, tp_bind: Val, st: Val, genv: Val, acc: Val) -> Val {
    if vlist.is_none() {
        xan_vc_prune_states(reverse(acc), None)
    } else {
        let v = head(vlist);
        let vn = head(v);
        let fspecs = tail(v);
        let fkr = xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind, None);
        if head(fkr).is_none() {
            xan_err_cat("Could not resolve ADT variant field types for ", vn.to_string())
        } else {
            let fks = tail(fkr);
            let ar = xan_vc_alloc_adt_fields(fspecs, fks, st, None);
            let fids = head(ar);
            let s1 = tail(ar);
            let cr = xan_st_app(s1, concat("ctor:", vn.to_string()), cons(sym("ctor"), vn), fids, sk);
            let cid = head(cr);
            let s2 = tail(cr);
            let sr_sv = xan_st_sizeof(s2, sv);
            let s3 = xan_vc_add_adt_sizeof_eq(head(sr_sv), fids, fks, tail(sr_sv));
            let s4 = xan_st_add_teq(s3, sv, cid);
            xan_vc_expand_adt_variants(tail(vlist), sv, sk, tp_bind, st, genv, cons(s4, acc))
        }
    }
}

/// Expand every unexpanded ADT scrutinee state into disjoint variant cases before matching.
pub fn xan_vc_expand_adt_sts(sv: Val, sk: Val, sts: Val, genv: Val, acc: Val) -> Val {
    if sts.is_none() {
        cons(true, reverse(acc))
    } else {
        let st = head(sts);
        if (pairp(sk) &&
            al_eq(head(sk), sym("data")) &&
            xan_ge_dmap(genv).contains_key(head(tail(sk))) &&
            (xan_vc_find_bound_ctor(sv, st)).is_none()) {
            let drec = xan_ge_dmap(genv).get(head(tail(sk)));
            let tp_bind = xan_bind_tparams(al_at(drec, 0), tail(tail(sk)), HashMap::new());
            xan_let_ok(
                (er(xan_vc_expand_adt_variants(al_at(drec, 1), sv, sk, tp_bind, st, genv, None)))(),
                xan_vc_expand_adt_sts(sv, sk, tail(sts), genv, xan_rev_append(er, acc))
            )
        } else {
            xan_vc_expand_adt_sts(sv, sk, tail(sts), genv, cons(st, acc))
        }
    }
}

/// Check if pattern `p` is a refutable ADT/struct constructor pattern (directly or inside `(or ...)`).
pub fn xan_pat_is_ctor_refut_p(p: Val, vmap: Val, smap: Val) -> Val {
    if (symbolp(p) && (!p.is_none()) && vmap.contains_key(p) && (al_at(vmap.get(p), 2)).is_none()) {
        true
    } else if (pairp(p) && al_eq(head(p), sym("or"))) {
        xan_pats_any_ctor_refut_p(tail(p), vmap, smap)
    } else if (pairp(p) && symbolp(head(p)) && (vmap.contains_key(head(p)) || smap.contains_key(head(p)))) {
        true
    } else {
        None
    }
}

/// True iff any pattern in `ps` is a refutable ADT/struct constructor pattern.
pub fn xan_pats_any_ctor_refut_p(ps: Val, vmap: Val, smap: Val) -> Val {
    if (!pairp(ps)) {
        None
    } else if al_truthy(&(xan_pat_is_ctor_refut_p(head(ps), vmap, smap))) {
        true
    } else {
        xan_pats_any_ctor_refut_p(tail(ps), vmap, smap)
    }
}

/// Pre-scan nested constructor sub-patterns inside `pat`, threading `marks` left-to-right across `(or ...)` alternatives.
pub fn xan_prescan_nested_pat(pat: Val, vmap: Val, smap: Val, marks: Val) -> Val {
    if (pairp(pat) &&
        symbolp(head(pat)) &&
        (vmap.contains_key(head(pat)) || smap.contains_key(head(pat)))) {
        xan_prescan_ctor_args(head(pat).to_string(), tail(pat), 0, vmap, smap, marks)
    } else {
        cons(true, marks)
    }
}

/// Pre-scan one constructor argument at key `k = "ctor:idx"`, walking nested `(or ...)` alternatives sequentially.
pub fn xan_prescan_ctor_arg(k: Val, a: Val, vmap: Val, smap: Val, marks: Val) -> Val {
    if (pairp(a) && al_eq(head(a), sym("or"))) {
        xan_prescan_arg_or(k, tail(a), vmap, smap, marks)
    } else if (marks.contains_key(k) && al_truthy(&(xan_pat_wild_like_p(a, vmap)))) {
        cons(
            None,
            "Nested catch-all sub-pattern on an unvalidated ADT/struct payload is unmodeled; match every constructor explicitly"
        )
    } else {
        xan_let_ok(
            (m1(xan_prescan_nested_pat(a, vmap, smap, marks)))(),
            cons(
                true,
                (if al_truthy(&(xan_pat_is_ctor_refut_p(a, vmap, smap))) { map_put(m1, k, true) } else { m1 })
            )
        )
    }
}

/// Walk alternatives of a nested `(or ...)` inside a constructor argument, updating `marks` after each alternative.
pub fn xan_prescan_arg_or(k: Val, alts: Val, vmap: Val, smap: Val, marks: Val) -> Val {
    if (!pairp(alts)) {
        cons(true, marks)
    } else {
        xan_let_ok(
            (m1(xan_prescan_ctor_arg(k, head(alts), vmap, smap, marks)))(),
            xan_prescan_arg_or(k, tail(alts), vmap, smap, m1)
        )
    }
}

/// Walk constructor sub-patterns `args` from left to right, rejecting marked catch-alls and updating `marks`.
pub fn xan_prescan_ctor_args(cname: Val, args: Val, idx: Val, vmap: Val, smap: Val, marks: Val) -> Val {
    if (!pairp(args)) {
        cons(true, marks)
    } else {
        let k = concat(cname, concat(":", idx.to_string()));
        xan_let_ok(
            (m1(xan_prescan_ctor_arg(k, head(args), vmap, smap, marks)))(),
            xan_prescan_ctor_args(cname, tail(args), al_wrap((idx + 1)), vmap, smap, m1)
        )
    }
}

/// Pre-scan one top-level clause pattern, threading `marks` sequentially across top-level `(or ...)` alternatives.
pub fn xan_prescan_top_pat(pat: Val, sk: Val, utd_adt_p: Val, vmap: Val, smap: Val, marks: Val) -> Val {
    if (pairp(pat) && al_eq(head(pat), sym("or"))) {
        xan_prescan_top_or(tail(pat), sk, utd_adt_p, vmap, smap, marks)
    } else if (al_truthy(&(utd_adt_p)) && al_truthy(&(xan_pat_wild_like_p(pat, vmap)))) {
        cons(
            None,
            concat("Catch-all match arm on an unvalidated ADT/struct value (payload, element or generic field) is unmodeled; match every constructor explicitly: ", sk.to_string())
        )
    } else if ((marks.len() > 0) && al_truthy(&(xan_pat_wild_like_p(pat, vmap)))) {
        cons(
            None,
            "Catch-all match arm after a nested ADT/struct payload pattern is unmodeled (forged payload fallthrough); match every constructor explicitly"
        )
    } else {
        xan_prescan_nested_pat(pat, vmap, smap, marks)
    }
}

/// Walk top-level `(or ...)` alternatives sequentially so later catch-alls after refutable patterns fail closed.
pub fn xan_prescan_top_or(alts: Val, sk: Val, utd_adt_p: Val, vmap: Val, smap: Val, marks: Val) -> Val {
    if (!pairp(alts)) {
        cons(true, marks)
    } else {
        xan_let_ok(
            (m1(xan_prescan_top_pat(head(alts), sk, utd_adt_p, vmap, smap, marks)))(),
            xan_prescan_top_or(tail(alts), sk, utd_adt_p, vmap, smap, m1)
        )
    }
}

/// Pre-scan ALL clauses of a match before state-reduction short-circuiting so V-05 rejects:
/// (1) any catch-all arm on an unvalidated ADT/struct scrutinee (even trailing after exhaustive constructors), and
/// (2) any catch-all arm (outer, nested, or later inside an `(or ...)`) following a refutable nested ADT/struct pattern.
pub fn xan_vc_prescan_match_utd(cls: Val, sk: Val, utd_adt_p: Val, vmap: Val, smap: Val, marks: Val) -> Val {
    if cls.is_none() {
        cons(true, None)
    } else {
        let sr = xan_split_match_clause(head(cls));
        if (al_at(sr, 0)).is_none() {
            cons(None, "Malformed match clause")
        } else {
            xan_let_ok(
                (marks2(xan_prescan_top_pat(al_at(sr, 1), sk, utd_adt_p, vmap, smap, marks)))(),
                xan_vc_prescan_match_utd(tail(cls), sk, utd_adt_p, vmap, smap, marks2)
            )
        }
    }
}

/// Match arm dispatcher across all clauses (pre-scans all arms for V-05 soundness, then expands ADT scrutinee!)
pub fn xan_vc_eval_match_clauses(cls: Val, sv: Val, sk: Val, env: Val, sts: Val, cov_adts: Val, genv: Val, exp_k: Val, acc_brs: Val) -> Val {
    let bk = xan_strip_utd(sk);
    let utd_adt_p = if al_truthy(&(xan_utd_p(sk))) {
        (pairp(bk) && (al_eq(head(bk), sym("data")) || al_eq(head(bk), sym("struct"))))
    } else {
        None
    };
    let is_adt = (pairp(bk) && al_eq(head(bk), sym("data")));
    xan_let_ok(
        (_chk(xan_vc_prescan_match_utd(cls, bk, utd_adt_p, xan_ge_vmap(genv), xan_ge_smap(genv), HashMap::new())))(
            ests(
                if (al_truthy(&(is_adt)) &&
                        (!(al_truthy(&(xan_ev_ctor_term_p(sv, head(sts)))) &&
                            al_truthy(&(xan_ev_pats_flat_p(cls, xan_ge_vmap(genv))))))) {
                    xan_st_event_list(sts, xan_ev_match_kind(cls, xan_ge_vmap(genv), head(sts)), vec![sv], None)
                } else {
                    cons(true, sts)
                }
            )
        ),
        xan_let_ok(
            (er(
                if al_truthy(&(is_adt)) {
                    xan_vc_expand_adt_sts(sv, bk, ests, genv, None)
                } else {
                    cons(true, ests)
                }
            ))(),
            xan_vc_eval_match_clauses_loop(cls, sv, sk, env, er, cov_adts, genv, exp_k, acc_brs)
        )
    )
}

/// Record or justify one trap event on every state of a list.
pub fn xan_st_event_list(sts: Val, kind: Val, tids: Val, acc: Val) -> Val {
    if sts.is_none() {
        cons(true, reverse(acc))
    } else {
        xan_let_ok(
            (s1(xan_st_event(head(sts), kind, tids)))(),
            xan_st_event_list(tail(sts), kind, tids, cons(s1, acc))
        )
    }
}

/// Canonical arity-check shape of a match pattern: binders become `_` (they never trap), constructor heads and
/// literals stay, so matches differing only in binder names share one trap-event kind.
pub fn xan_ev_pat_shape(pat: Val, vmap: Val) -> Val {
    if al_truthy(&(xan_name_sym_p(pat))) {
        if (vmap.contains_key(pat) && (al_at(vmap.get(pat), 2)).is_none()) {
            pat
        } else {
            sym("_")
        }
    } else if (pairp(pat) && al_truthy(&(xan_proper_list_p(pat))) && (!(al_eq(head(pat), sym("quote"))))) {
        cons(
            head(pat),
            xan_list_map(
                (|p| {
                    xan_ev_pat_shape(p, vmap)
                }),
                tail(pat)
            )
        )
    } else {
        pat
    }
}

/// Is term sv an ADT constructor application built on this path (a freshly constructed, well-formed value)?
pub fn xan_ev_ctor_term_p(sv: Val, st: Val) -> Val {
    let d = (al_at(st, 1)).get(sv);
    (
        (!d.is_none()) &&
        (
            al_eq(al_at(d, 0), sym("app")) &&
            (pairp(al_at(d, 1)) && al_eq(head(al_at(d, 1)), sym("ctor")))
        )
    )
}

/// Is a canonical pattern shape flat: a top-level constructor (or `_`) whose arguments are only `_` or literals, so
/// matching it checks just the scrutinee's own tag/arity and never inspects a payload?
pub fn xan_ev_pat_flat_p(sh: Val, top: Val) -> Val {
    if al_eq(sh, sym("_")) {
        true
    } else if (sh.is_none() || al_eq(sh, true) || numberp(sh) || stringp(sh)) {
        true
    } else if symbolp(sh) {
        top
    } else if (al_truthy(&(top)) && pairp(sh) && al_eq(head(sh), sym("or"))) {
        xan_list_all_p(
            (|x| {
                xan_ev_pat_flat_p(x, true)
            }),
            tail(sh)
        )
    } else if (al_truthy(&(top)) && pairp(sh) && symbolp(head(sh)) && (!(al_eq(head(sh), sym("quote"))))) {
        xan_list_all_p(
            (|x| {
                xan_ev_pat_flat_p(x, None)
            }),
            tail(sh)
        )
    } else {
        None
    }
}

/// Are all clause patterns flat (see xan-ev-pat-flat-p)?
pub fn xan_ev_pats_flat_p(cls: Val, vmap: Val) -> Val {
    xan_list_all_p(
        (|cl| {
            xan_ev_pat_flat_p(xan_ev_pat_shape(al_at(xan_split_match_clause(cl), 1), vmap), true)
        }),
        cls
    )
}

/// Trap-event kind of an ADT match: the clause pattern shapes; a `:when` guard decides which later arm runs its checks,
/// so a guarded match gets a site-unique kind that no other evaluation can justify (fail closed).
pub fn xan_ev_match_kind(cls: Val, vmap: Val, st: Val) -> Val {
    if al_truthy(&(xan_list_any_p(
        (|cl| {
            al_at(xan_split_match_clause(cl), 2)
        }),
        cls
    ))) {
        cons(sym("match-guarded"), al_at(st, 0))
    } else {
        cons(
            sym("match"),
            format_sexp(
                xan_list_map(
                    (|cl| {
                        xan_ev_pat_shape(al_at(xan_split_match_clause(cl), 1), vmap)
                    }),
                    cls
                )
            )
        )
    }
}

/// Retype a matched-ADT branch returning a known constructor `vn` from `(data D s1..sn)` to `exp-k = (data D t1..tn)`
/// when `vn`'s instantiated field kinds are identical under both parameter lists (e.g. `(Err e)` / `(None)` short-circuit).
pub fn xan_vc_retype_ctor_brs(brs: Val, exp_k: Val, genv: Val, acc: Val) -> Val {
    if brs.is_none() {
        reverse(acc)
    } else {
        let b = head(brs);
        let rid = al_at(b, 0);
        let rk = al_at(b, 1);
        let st = al_at(b, 2);
        let bk = xan_strip_utd(rk);
        let ek = xan_strip_utd(exp_k);
        let b2 = if (pairp(bk) &&
                al_eq(head(bk), sym("data")) &&
                pairp(ek) &&
                al_eq(head(ek), sym("data")) &&
                al_eq(head(tail(bk)), head(tail(ek))) &&
                (!(bk == ek))) {
            {
                let ci = xan_vc_find_bound_ctor(rid, st);
                if ci.is_none() {
                    b
                } else {
                    let vn = head(ci);
                    let drec = xan_ge_dmap(genv).get(head(tail(bk)));
                    let vrec = (if drec.is_none() { None } else { assoc(vn, al_at(drec, 1)) });
                    if vrec.is_none() {
                        b
                    } else {
                        let fspecs = tail(vrec);
                        let tp_b = xan_bind_tparams(al_at(drec, 0), tail(tail(bk)), HashMap::new());
                        let tp_e = xan_bind_tparams(al_at(drec, 0), tail(tail(ek)), HashMap::new());
                        let fkb = xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_b, None);
                        let fke = xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_e, None);
                        if (al_truthy(&(head(fkb))) &&
                            al_truthy(&(head(fke))) &&
                            (tail(fkb) == tail(fke)) &&
                            (xan_t12_field_refs(fspecs, tp_b, None) == xan_t12_field_refs(fspecs, tp_e, None))) {
                            vec![rid, (if al_truthy(&(xan_utd_p(rk))) { xan_utd_kind(ek) } else { ek }), st]
                        } else {
                            b
                        }
                    }
                }
            }
        } else {
            b
        };
        xan_vc_retype_ctor_brs(tail(brs), exp_k, genv, cons(b2, acc))
    }
}

/// Walk match clauses, evaluating :when guards and bodies on matched states and failing on reachable fallthrough.
pub fn xan_vc_eval_match_clauses_loop(cls: Val, sv: Val, sk: Val, env: Val, sts: Val, cov_adts: Val, genv: Val, exp_k: Val, acc_brs: Val) -> Val {
    if sts.is_none() {
        cons(true, reverse(acc_brs))
    } else if cls.is_none() {
        cons(None, "Match error: reachable non-exhaustive fallthrough in verified function")
    } else {
        let sr = xan_split_match_clause(head(cls));
        if (al_at(sr, 0)).is_none() {
            cons(None, "Malformed match clause")
        } else {
            let pat = al_at(sr, 1);
            let hasg = al_at(sr, 2);
            let guard = al_at(sr, 3);
            let body = al_at(sr, 4);
            xan_let_ok(
                (mr(xan_vc_match_arm_sts(pat, sv, sk, env, sts, genv, true, (!al_truthy(&(xan_utd_p(sk)))), None, None)))(),
                {
                    let m_ests = al_at(mr, 0);
                    let f_sts = al_at(mr, 1);
                    xan_let_ok(
                        (gr(xan_t18a_guard_ests(hasg, guard, m_ests, env, genv)))(),
                        {
                            let run_ests = head(gr);
                            let gfail_sts = tail(gr);
                            xan_let_ok(
                                (br0(xan_vc_eval_over_ests(body, run_ests, genv, exp_k, None)))(),
                                {
                                    let br = (if exp_k.is_none() { br0 } else { xan_vc_retype_ctor_brs(br0, exp_k, genv, None) });
                                    let next_sts = xan_append_fast(f_sts, gfail_sts);
                                    let cv = (if al_truthy(&(hasg)) { None } else { xan_pat_top_ctor_covered(pat, xan_ge_vmap(genv)) });
                                    let ncov = (if cv.is_none() { cov_adts } else { map_put(cov_adts, cv, true) });
                                    xan_vc_eval_match_clauses_loop(tail(cls), sv, sk, env, next_sts, ncov, genv, exp_k, xan_rev_append(br, acc_brs))
                                }
                            )
                        }
                    )
                }
            )
        }
    }
}

/// Match a single clause's top-level pattern against every currently surviving fallthrough state.
pub fn xan_vc_match_arm_sts(pat: Val, sv: Val, sk: Val, env: Val, sts: Val, genv: Val, is_top: Val, trust_inv: Val, macc: Val, facc: Val) -> Val {
    if sts.is_none() {
        cons(true, vec![reverse(macc), reverse(facc)])
    } else {
        xan_let_ok(
            (r(xan_vc_match_pat(pat, sv, sk, env, head(sts), genv, None, is_top, trust_inv)))(),
            xan_vc_match_arm_sts(pat, sv, sk, env, tail(sts), genv, is_top, trust_inv, xan_rev_append(al_at(r, 0), macc), xan_rev_append(al_at(r, 1), facc))
        )
    }
}

/// Split pattern-matched (env . state) pairs across a :when guard into guard-true and guard-false paths.
pub fn xan_vc_eval_guard_ests(guard: Val, ests: Val, genv: Val, tacc: Val, facc: Val) -> Val {
    if ests.is_none() {
        cons(true, cons(reverse(tacc), reverse(facc)))
    } else {
        let es = head(ests);
        let env1 = head(es);
        let st1 = tail(es);
        xan_let_ok(
            (r(xan_vc_eval_cond(guard, env1, st1, genv)))(),
            xan_vc_eval_guard_ests(guard, tail(ests), genv, xan_rev_append(xan_vc_tag_env(env1, head(r), None), tacc), xan_rev_append(tail(r), facc))
        )
    }
}

/// Termination & Decreases Measure Verification on Self-Recursive Calls
pub fn xan_vc_eval_measure_expr(mexpr: Val, env: Val, st: Val, genv: Val) -> Val {
    xan_let_ok(
        (er(xan_vc_eval(mexpr, env, st, genv, None)))(),
        if (!(xan_proper_list_len(er) == 1)) {
            cons(None, "decreases measure must be deterministic (single branch)")
        } else {
            {
                let b = head(er);
                let id = al_at(b, 0);
                let k = al_at(b, 1);
                let s1 = al_at(b, 2);
                if al_truthy(&(xan_int_k_p(k))) {
                    cons(true, cons(id, s1))
                } else if (al_eq(k, sym("i64vec")) ||
                    al_eq(k, sym("i32vec")) ||
                    al_eq(k, sym("u8vec")) ||
                    al_eq(k, sym("f32vec")) ||
                    al_truthy(&(xan_list_kind_p(k)))) {
                    let lr = xan_st_vlen(s1, id);
                    cons(true, cons(head(lr), tail(lr)))
                } else if (pairp(k) && al_eq(head(k), sym("data"))) {
                    let sr = xan_st_sizeof(s1, id);
                    cons(true, cons(head(sr), tail(sr)))
                } else {
                    cons(None, concat("Unsupported decreases measure type: ", k.to_string()))
                }
            }
        }
    )
}

