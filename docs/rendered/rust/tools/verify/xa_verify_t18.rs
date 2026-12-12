// [Alien pure view (rust) | 60 fns, 0 structs | 0 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// True when `ty` is a top-level refined-element container: (list P), (pvec P), (vec P [N]), (!vec P [N]),
/// (map K P), or (!map K P) where P is a bare refined alias and K mentions no refined alias.
pub fn xan_t18_ref_container_app_p(ty: Val, norm_amap: Val, tp_set: Val) -> Val {
    if (!(pairp(ty) && al_truthy(&(xan_proper_list_p(ty))) && symbolp(head(ty)))) {
        None
    } else {
        let bs = xan_unbang_type_str(head(ty));
        let n = xan_proper_list_len(tail(ty));
        if (((bs == "list") || (bs == "pvec")) && (n == 1)) {
            (!((xan_t12_type_refine_in(head(tail(ty)), norm_amap, tp_set)).is_none()))
        } else if ((bs == "vec") && ((n == 1) || (n == 2))) {
            (
                (!((xan_t12_type_refine_in(head(tail(ty)), norm_amap, tp_set)).is_none())) &&
                (
                    (n == 1) ||
                    (!(al_truthy(&(xan_t12_mentions_refine_loop(vec![nth(2, ty)], norm_amap, tp_set)))))
                )
            )
        } else if ((bs == "map") && (n == 2)) {
            (
                (!(al_truthy(&(xan_t12_mentions_refine_loop(vec![head(tail(ty))], norm_amap, tp_set))))) &&
                (!((xan_t12_type_refine_in(nth(2, ty), norm_amap, tp_set)).is_none()))
            )
        } else {
            None
        }
    }
}

/// Expand a validated top-level refined-element container type, keeping its refined element as `(__xan_ref ...)`.
pub fn xan_t18_expand_container_type(ty: Val, norm_amap: Val, tp_set: Val) -> Val {
    let bs = xan_unbang_type_str(head(ty));
    let n = xan_proper_list_len(tail(ty));
    if ((bs == "map") && (n == 2)) {
        xan_let_ok(
            (ek(xan_expand_type(head(tail(ty)), norm_amap, tp_set)))(ev(xan_t12_expand_data_arg(nth(2, ty), norm_amap, tp_set))),
            cons(true, vec![head(ty), ek, ev])
        )
    } else if ((bs == "vec") && (n == 2)) {
        xan_let_ok(
            (ee(xan_t12_expand_data_arg(head(tail(ty)), norm_amap, tp_set)))(),
            cons(true, vec![head(ty), ee, nth(2, ty)])
        )
    } else {
        xan_let_ok(
            (ee(xan_t12_expand_data_arg(head(tail(ty)), norm_amap, tp_set)))(),
            cons(true, vec![head(ty), ee])
        )
    }
}

/// Convert a container element type to its semantic kind, preserving `(ref ...)` only on top-level containers.
pub fn xan_t18_type_kind_container_elem(elem: Val, smap: Val, dmap: Val, tp_bind: Val, intarg: Val) -> Val {
    let ref_ = (if al_truthy(&(intarg)) { None } else { xan_t12_fty_ref(elem) });
    if ref_.is_none() {
        xan_type_kind_in(elem, smap, dmap, tp_bind, true)
    } else {
        let bk = xan_type_kind_in(head(tail(elem)), smap, dmap, tp_bind, None);
        if (bk.is_none() || al_truthy(&(xan_kind_has_any_p(bk)))) {
            None
        } else {
            xan_t12_ref_k_make(bk, al_at(ref_, 0), al_at(ref_, 1))
        }
    }
}

/// Return the `(ref base-k binder preds...)` element refinement of a non-utd refined-element container kind, or nil.
pub fn xan_t18_ref_container_elem_ref(k: Val) -> Val {
    if (!pairp(k)) {
        None
    } else if (al_eq(head(k), sym("list")) || al_eq(head(k), sym("vec")) || al_eq(head(k), sym("pvec"))) {
        if al_truthy(&(xan_t12_ref_k_p(tail(k)))) {
            tail(k)
        } else {
            None
        }
    } else if (al_eq(head(k), sym("map")) && pairp(tail(k))) {
        if al_truthy(&(xan_t12_ref_k_p(tail(tail(k))))) {
            tail(tail(k))
        } else {
            None
        }
    } else {
        None
    }
}

/// True when `k` is a non-utd container kind carrying a refined element predicate.
pub fn xan_t18_ref_container_kind_p(k: Val) -> Val {
    (!xan_t18_ref_container_elem_ref(k).is_none())
}

/// Sound widening from refined containers to their unrefined base containers, plus empty-pvec and empty-map literals.
pub fn xan_t18_container_widen_compat_p(actual: Val, expected: Val) -> Val {
    if (al_eq(actual, sym("empty-pvec")) &&
        (al_eq(expected, sym("pvec")) || (pairp(expected) && al_eq(head(expected), sym("pvec"))))) {
        true
    } else if (al_eq(actual, sym("empty-map")) &&
        (al_eq(expected, sym("map")) || (pairp(expected) && al_eq(head(expected), sym("map"))))) {
        true
    } else if (!(pairp(actual) && pairp(expected) && al_eq(head(actual), head(expected)))) {
        None
    } else if (al_eq(head(actual), sym("list")) ||
        al_eq(head(actual), sym("vec")) ||
        al_eq(head(actual), sym("pvec"))) {
        if al_truthy(&(xan_t12_ref_k_p(tail(actual)))) {
            if (!al_truthy(&(xan_t12_ref_k_p(tail(expected))))) {
                xan_kind_compat_p(xan_t12_ref_k_base(tail(actual)), tail(expected))
            } else {
                None
            }
        } else {
            None
        }
    } else if (al_eq(head(actual), sym("map")) && pairp(tail(actual)) && pairp(tail(expected))) {
        if al_truthy(&(xan_t12_ref_k_p(tail(tail(actual))))) {
            if (!al_truthy(&(xan_t12_ref_k_p(tail(tail(expected)))))) {
                if al_truthy(&(xan_kind_compat_p(head(tail(actual)), head(tail(expected))))) {
                    if al_truthy(&(xan_kind_compat_p(head(tail(expected)), head(tail(actual))))) {
                        xan_kind_compat_p(xan_t12_ref_k_base(tail(tail(actual))), tail(tail(expected)))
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

/// True when a validated value kind `vk` can satisfy refinement base kind `base-k` (including exint -> int with fix61).
// local
fn xan_t18_elem_base_ok_p(vk: Val, base_k: Val) -> Val {
    if (!al_truthy(&(xan_utd_p(vk)))) {
        al_or(xan_kind_compat_p(vk, base_k), || (al_eq(base_k, sym("int")) && al_eq(vk, sym("exint"))))
    } else {
        None
    }
}

/// Prove that validated term `(vid, vk)` satisfies element refinement `ref-k` (base kind, fix61 if i64, and predicates).
pub fn xan_t18_prove_elem_ref(ref_k: Val, vid: Val, vk: Val, st: Val, genv: Val, desc: Val) -> Val {
    let base_k = xan_t12_ref_k_base(ref_k);
    let ref_ = xan_t12_ref_k_ref(ref_k);
    if al_truthy(&(xan_utd_p(vk))) {
        cons(
            None,
            concat("Unvalidated value cannot satisfy element refinement in ", desc, ": got ", vk.to_string())
        )
    } else if (!(al_truthy(&(xan_t18_elem_base_ok_p(vk, base_k))))) {
        cons(
            None,
            concat("Element type mismatch in ", desc, ": expected ", base_k.to_string(), ", got ", vk.to_string())
        )
    } else {
        xan_let_ok(
            (s1(
                if al_eq(base_k, sym("int")) {
                    xan_vc_prove_range(st, vid, xan_fx_min(), xan_fx_max(), concat(desc, " i64 fix61"))
                } else {
                    cons(true, st)
                }
            ))(
                s2(
                    xan_vc_prove_preds_on_st(
                        al_at(ref_, 1),
                        map_put(HashMap::new(), al_at(ref_, 0), cons(vid, base_k)),
                        xan_st_ev_off(s1),
                        genv,
                        desc
                    )
                )
            ),
            cons(true, xan_st_ev_restore(s2, s1))
        )
    }
}

/// Assume element refinement `ref-k` on term `vid` (fix61 range if i64, plus all predicates); returns `(cons t sts)`.
pub fn xan_t18_assume_elem_ref(ref_k: Val, vid: Val, st: Val, genv: Val) -> Val {
    let base_k = xan_t12_ref_k_base(ref_k);
    let ref_ = xan_t12_ref_k_ref(ref_k);
    let s1 = if al_eq(base_k, sym("int")) {
        xan_st_assume_range(st, vid, xan_fx_min(), xan_fx_max())
    } else {
        st
    };
    xan_let_ok(
        (sts(
            xan_vc_assume_preds(
                al_at(ref_, 1),
                map_put(HashMap::new(), al_at(ref_, 0), cons(vid, base_k)),
                vec![xan_st_ev_off(s1)],
                genv
            )
        ))(),
        cons(true, xan_st_ev_restore_list(sts, s1, None))
    )
}

/// Prove `exp-ref` on term `eid` across every state in `sts`, returning total `(vc-delta . cert-delta)`.
// local
fn xan_t18_prove_ref_on_sts(exp_ref: Val, eid: Val, ek: Val, sts: Val, genv: Val, desc: Val, vc_acc: Val, cert_acc: Val) -> Val {
    if sts.is_none() {
        cons(true, cons(vc_acc, cert_acc))
    } else {
        let s = head(sts);
        xan_let_ok(
            (s1(xan_t18_prove_elem_ref(exp_ref, eid, ek, s, genv, desc)))(),
            xan_t18_prove_ref_on_sts(exp_ref, eid, ek, tail(sts), genv, desc, al_wrap((vc_acc + al_wrap((al_at(s1, 6) - al_at(s, 6))))), al_wrap((cert_acc + al_wrap((al_at(s1, 7) - al_at(s, 7))))))
        )
    }
}

/// Universally prove `forall e. actual-ref(e) => exp-ref(e)` without polluting `st` with the quantified witness.
pub fn xan_t18_prove_ref_implies(actual_ref: Val, exp_ref: Val, st: Val, genv: Val, desc: Val) -> Val {
    if (actual_ref == exp_ref) {
        cons(true, st)
    } else {
        let ab = xan_t12_ref_k_base(actual_ref);
        let eb = xan_t12_ref_k_base(exp_ref);
        if (!(al_truthy(&(xan_t18_elem_base_ok_p(ab, eb))))) {
            cons(
                None,
                concat("Container element refinement base mismatch in ", desc, ": expected ", eb.to_string(), ", got ", ab.to_string())
            )
        } else {
            let ar = xan_st_alloc_fresh(st, vec![sym("var"), "__xan_elem", xan_t12_term_kind_view(ab)]);
            let eid = head(ar);
            xan_let_ok(
                (sts(xan_t18_assume_elem_ref(actual_ref, eid, tail(ar), genv)))(dc(xan_t18_prove_ref_on_sts(exp_ref, eid, ab, sts, genv, desc, 0, 0))),
                cons(true, xan_st_bump_vc(st, head(dc), tail(dc)))
            )
        }
    }
}

/// Infer the validated kind of an element term ID inside a known finite container, failing on any `utd-arg` tag.
// local
fn xan_t18_known_elem_kind(eid: Val, fallback_k: Val, st: Val) -> Val {
    if al_truthy(&(xan_t12_ev_utd_arg_p(eid, st))) {
        xan_utd_kind(fallback_k)
    } else {
        let tk = xan_term_kind(eid, al_at(st, 1));
        if tk.is_none() {
            fallback_k
        } else {
            tk
        }
    }
}

/// Prove `ref-k` on every term ID in a finite element list from a known container construction.
// local
fn xan_t18_prove_known_elems(eids: Val, fallback_k: Val, ref_k: Val, st: Val, genv: Val, desc: Val) -> Val {
    if eids.is_none() {
        cons(true, st)
    } else {
        let eid = head(eids);
        let ek = xan_t18_known_elem_kind(eid, fallback_k, st);
        xan_let_ok(
            (s1(xan_t18_prove_elem_ref(ref_k, eid, ek, st, genv, desc)))(),
            xan_t18_prove_known_elems(tail(eids), fallback_k, ref_k, s1, genv, desc)
        )
    }
}

/// Walk a finite container term DAG in `st` and prove `ref-k` on every element; fails closed on opaque terms.
// local
fn xan_t18_walk_known_container(vid: Val, ak: Val, exp_k: Val, ref_k: Val, st: Val, genv: Val, desc: Val, fuel: Val) -> Val {
    if ((fuel <= 0) || (!((al_at(st, 1)).contains_key(vid)))) {
        cons(
            None,
            concat("Cannot discharge element refinement in ", desc, ": container has unrefined type ", ak.to_string())
        )
    } else {
        let d = (al_at(st, 1)).get(vid);
        let tag = al_at(d, 0);
        let op = (if al_eq(tag, sym("app")) { al_at(d, 1) } else { None });
        let cargs = (if al_eq(tag, sym("app")) { al_at(d, 2) } else { None });
        let base_k = xan_t12_ref_k_base(ref_k);
        let nf = al_wrap((fuel - 1));
        if (!(al_eq(tag, sym("app")))) {
            cons(
                None,
                concat("Cannot discharge element refinement in ", desc, ": unknown container of unrefined type ", ak.to_string())
            )
        } else if (al_eq(head(exp_k), sym("list")) &&
            pairp(op) &&
            al_eq(head(op), sym("lit")) &&
            al_eq(tail(op), None)) {
            cons(true, st)
        } else if (al_eq(head(exp_k), sym("list")) && al_eq(op, sym("cons")) && (xan_proper_list_len(cargs) == 2)) {
            let hid = nth(0, cargs);
            let tid = nth(1, cargs);
            let hk = xan_t18_known_elem_kind(hid, base_k, st);
            xan_let_ok(
                (s1(xan_t18_prove_elem_ref(ref_k, hid, hk, st, genv, desc)))(),
                xan_t18_walk_known_container(tid, ak, exp_k, ref_k, s1, genv, desc, nf)
            )
        } else if (al_eq(head(exp_k), sym("list")) && al_eq(op, sym("cdr")) && (xan_proper_list_len(cargs) == 1)) {
            xan_t18_walk_known_container(head(cargs), ak, exp_k, ref_k, st, genv, desc, nf)
        } else if (al_eq(head(exp_k), sym("vec")) && (al_eq(op, sym("vec")) || al_eq(op, sym("tuple")))) {
            xan_t18_prove_known_elems(cargs, base_k, ref_k, st, genv, desc)
        } else if (al_eq(head(exp_k), sym("vec")) &&
            al_eq(op, sym("vec-make")) &&
            (xan_proper_list_len(cargs) == 2)) {
            xan_t18_prove_known_elems(vec![nth(1, cargs)], base_k, ref_k, st, genv, desc)
        } else if (al_eq(head(exp_k), sym("vec")) &&
            al_eq(op, sym("vec-set")) &&
            (xan_proper_list_len(cargs) == 3)) {
            xan_let_ok(
                (s1(xan_t18_walk_known_container(nth(0, cargs), ak, exp_k, ref_k, st, genv, desc, nf)))(),
                xan_t18_prove_known_elems(vec![nth(2, cargs)], base_k, ref_k, s1, genv, desc)
            )
        } else if (al_eq(head(exp_k), sym("pvec")) && al_eq(op, sym("pvec-empty"))) {
            cons(true, st)
        } else if (al_eq(head(exp_k), sym("pvec")) &&
            al_eq(op, sym("pvec-push")) &&
            (xan_proper_list_len(cargs) == 2)) {
            xan_let_ok(
                (s1(xan_t18_walk_known_container(nth(0, cargs), ak, exp_k, ref_k, st, genv, desc, nf)))(),
                xan_t18_prove_known_elems(vec![nth(1, cargs)], base_k, ref_k, s1, genv, desc)
            )
        } else if (al_eq(head(exp_k), sym("pvec")) &&
            al_eq(op, sym("pvec-set")) &&
            (xan_proper_list_len(cargs) == 3)) {
            xan_let_ok(
                (s1(xan_t18_walk_known_container(nth(0, cargs), ak, exp_k, ref_k, st, genv, desc, nf)))(),
                xan_t18_prove_known_elems(vec![nth(2, cargs)], base_k, ref_k, s1, genv, desc)
            )
        } else if (al_eq(head(exp_k), sym("map")) && al_eq(op, sym("map-empty"))) {
            cons(true, st)
        } else if (al_eq(head(exp_k), sym("map")) &&
            al_eq(op, sym("map-put")) &&
            (xan_proper_list_len(cargs) == 3)) {
            let kk = head(tail(exp_k));
            let ak_k = xan_t18_known_elem_kind(nth(1, cargs), head(tail(exp_k)), st);
            if (!(al_truthy(&(xan_kind_compat_p(ak_k, kk))))) {
                cons(
                    None,
                    concat("Map key type mismatch in ", desc, ": expected ", kk.to_string(), ", got ", ak_k.to_string())
                )
            } else {
                xan_let_ok(
                    (s1(xan_t18_walk_known_container(nth(0, cargs), ak, exp_k, ref_k, st, genv, desc, nf)))(),
                    xan_t18_prove_known_elems(vec![nth(2, cargs)], base_k, ref_k, s1, genv, desc)
                )
            }
        } else if (al_eq(head(exp_k), sym("map")) &&
            al_eq(op, sym("map-del")) &&
            (xan_proper_list_len(cargs) == 2)) {
            xan_t18_walk_known_container(nth(0, cargs), ak, exp_k, ref_k, st, genv, desc, nf)
        } else {
            cons(
                None,
                concat("Cannot discharge element refinement in ", desc, ": container has unrefined type ", ak.to_string())
            )
        }
    }
}

/// True when non-utd `ak` has the same outer container shape (and map key kind) as refined container `exp-k`.
// local
fn xan_t18_same_outer_container_p(ak: Val, exp_k: Val) -> Val {
    if al_eq(head(exp_k), sym("list")) {
        xan_list_kind_p(ak)
    } else if al_eq(head(exp_k), sym("vec")) {
        al_or(xan_vec_kind_p(ak), || xan_tuple_kind_p(ak))
    } else if al_eq(head(exp_k), sym("pvec")) {
        (
            al_eq(ak, sym("pvec")) ||
            (al_eq(ak, sym("empty-pvec")) || (pairp(ak) && al_eq(head(ak), sym("pvec"))))
        )
    } else if al_eq(head(exp_k), sym("map")) {
        if al_eq(ak, sym("empty-map")) {
            true
        } else {
            if pairp(ak) {
                if al_eq(head(ak), sym("map")) {
                    if pairp(tail(ak)) {
                        if al_truthy(&(xan_kind_compat_p(head(tail(ak)), head(tail(exp_k))))) {
                            xan_kind_compat_p(head(tail(exp_k)), head(tail(ak)))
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
}

/// Discharge a refined-element container obligation at a call site or return; returns `(cons t (cons st1 kind))`.
pub fn xan_t18_check_container_arg(aid: Val, ak: Val, pk: Val, st: Val, genv: Val, desc: Val) -> Val {
    let exp_ref = xan_t18_ref_container_elem_ref(pk);
    if exp_ref.is_none() {
        cons(true, cons(st, ak))
    } else if al_truthy(&(xan_utd_p(ak))) {
        cons(
            None,
            concat("Unvalidated container cannot satisfy refined container ", pk.to_string(), " in ", desc)
        )
    } else if (ak == pk) {
        cons(true, cons(st, pk))
    } else if (al_eq(head(pk), sym("list")) && (al_eq(ak, sym("empty-list")) || al_eq(ak, sym("null")))) {
        cons(true, cons(st, pk))
    } else if (al_eq(head(pk), sym("pvec")) && al_eq(ak, sym("empty-pvec"))) {
        cons(true, cons(st, pk))
    } else if (al_eq(head(pk), sym("map")) && al_eq(ak, sym("empty-map"))) {
        cons(true, cons(st, pk))
    } else if (!(al_truthy(&(xan_t18_same_outer_container_p(ak, pk))))) {
        cons(
            None,
            concat("Type mismatch in ", desc, ": expected ", pk.to_string(), ", got ", ak.to_string())
        )
    } else if al_truthy(&(xan_t18_ref_container_kind_p(ak))) {
        xan_let_ok(
            (s1(xan_t18_prove_ref_implies(xan_t18_ref_container_elem_ref(ak), exp_ref, st, genv, desc)))(),
            cons(true, cons(s1, pk))
        )
    } else {
        xan_let_ok(
            (s1(xan_t18_walk_known_container(aid, ak, pk, exp_ref, st, genv, desc, 64)))(),
            cons(true, cons(s1, pk))
        )
    }
}

/// Discharge refined-element container arguments across a call site, returning `(cons t (cons st1 upgraded-aks))`.
pub fn xan_t18_check_container_args(aids: Val, aks: Val, pkinds: Val, st: Val, genv: Val, fname: Val, acc: Val) -> Val {
    if (aids.is_none() || aks.is_none() || pkinds.is_none()) {
        cons(true, cons(st, xan_append_fast(reverse(acc), aks)))
    } else {
        xan_let_ok(
            (r(xan_t18_check_container_arg(head(aids), head(aks), head(pkinds), st, genv, concat("call to ", fname.to_string()))))(),
            xan_t18_check_container_args(tail(aids), tail(aks), tail(pkinds), head(r), genv, fname, cons(tail(r), acc))
        )
    }
}

/// Discharge a refined-element container return value before `xan-vc-check-ret-value`; returns `(cons t (cons st1 rk1))`.
pub fn xan_t18_check_container_ret(rid: Val, rk: Val, ret_k: Val, st: Val, genv: Val, nm: Val) -> Val {
    let eff_ret = xan_unwrap_single_val(ret_k);
    let eff_rk = xan_unwrap_single_val(rk);
    if (!al_truthy(&(xan_t18_ref_container_kind_p(eff_ret)))) {
        cons(true, cons(st, rk))
    } else {
        xan_t18_check_container_arg(rid, eff_rk, eff_ret, st, genv, concat("return of ", nm))
    }
}

/// Record an `utd-arg` fact when an unvalidated element is stored into a container so DAG walking never launders it.
// local
fn xan_t18_mark_utd_elem(st: Val, eid: Val, ek: Val) -> Val {
    if al_truthy(&(xan_utd_p(ek))) {
        xan_st_add_ev_fact(st, sym("utd-arg"), vec![eid])
    } else {
        st
    }
}

/// Helper building a cons term with exact `vlen(cons) = vlen(tl) + 1`.
// local
fn xan_t18_mk_cons_br(hid: Val, tid: Val, lk: Val, st: Val) -> Val {
    let ar = xan_st_app(st, "cons", sym("cons"), vec![hid, tid], lk);
    let cid = head(ar);
    let l1 = xan_st_vlen(tail(ar), tid);
    let l2 = xan_st_vlen(tail(l1), cid);
    let s3 = xan_st_add_eq_int(
        tail(l2),
        xan_lin_sub(xan_lin_var(head(l2)), xan_lin_add(xan_lin_var(head(l1)), xan_lin_const(1)))
    );
    vec![cid, lk, s3]
}

/// Evaluate `cons` branches when either `exp-k` or a tail has a refined list kind.
pub fn xan_t18_eval_cons_brs(brs: Val, exp_k: Val, genv: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        let hid = nth(0, al_at(b, 0));
        let tid = nth(1, al_at(b, 0));
        let hk = nth(0, al_at(b, 1));
        let tk = nth(1, al_at(b, 1));
        let st = al_at(b, 2);
        let exp_ref = if (pairp(exp_k) && al_eq(head(exp_k), sym("list"))) {
            xan_t18_ref_container_elem_ref(exp_k)
        } else {
            None
        };
        let tl_ref = if (pairp(tk) && al_eq(head(tk), sym("list"))) {
            xan_t18_ref_container_elem_ref(tk)
        } else {
            None
        };
        if (!exp_ref.is_none()) {
            xan_let_ok(
                (tr(xan_t18_check_container_arg(tid, tk, exp_k, st, genv, "cons tail")))(s2(xan_t18_prove_elem_ref(exp_ref, hid, hk, head(tr), genv, "cons element"))),
                xan_t18_eval_cons_brs(tail(brs), exp_k, genv, cons(xan_t18_mk_cons_br(hid, tid, exp_k, s2), acc))
            )
        } else if (!tl_ref.is_none()) {
            let base_k = xan_t12_ref_k_base(tl_ref);
            let widen_exp = (pairp(exp_k) && (al_eq(head(exp_k), sym("list")) && exp_ref.is_none()));
            if al_truthy(&(widen_exp)) {
                if (!(al_truthy(&(xan_kind_compat_p(xan_strip_utd(hk), tail(exp_k)))))) {
                    cons(
                        None,
                        concat("cons element type mismatch: expected ", tail(exp_k).to_string(), ", got ", hk.to_string())
                    )
                } else {
                    let s0 = xan_t18_mark_utd_elem(st, hid, hk);
                    xan_t18_eval_cons_brs(tail(brs), exp_k, genv, cons(xan_t18_mk_cons_br(hid, tid, exp_k, s0), acc))
                }
            } else {
                let pr = xan_t18_prove_elem_ref(tl_ref, hid, hk, st, genv, "cons element");
                if al_truthy(&(head(pr))) {
                    xan_t18_eval_cons_brs(tail(brs), exp_k, genv, cons(xan_t18_mk_cons_br(hid, tid, tk, tail(pr)), acc))
                } else if (!(al_truthy(&(xan_kind_compat_p(xan_strip_utd(hk), base_k))))) {
                    cons(
                        None,
                        concat("cons element type mismatch: expected ", base_k.to_string(), ", got ", hk.to_string())
                    )
                } else {
                    let s0 = xan_t18_mark_utd_elem(st, hid, hk);
                    xan_t18_eval_cons_brs(tail(brs), exp_k, genv, cons(xan_t18_mk_cons_br(hid, tid, cons(sym("list"), base_k), s0), acc))
                }
            }
        } else {
            xan_let_ok(
                (one(xan_vc_eval_cons_brs(vec![b], exp_k, None)))(),
                {
                    let ob = head(one);
                    xan_t18_eval_cons_brs(tail(brs), exp_k, genv, cons(vec![al_at(ob, 0), al_at(ob, 1), xan_t18_mark_utd_elem(al_at(ob, 2), hid, hk)], acc))
                }
            )
        }
    }
}

/// Prove `ref-k` on every element of a `(vec e1 ... eN)` call into expected refined `(vec . ref-k)`.
// local
fn xan_t18_prove_vec_elems(aids: Val, aks: Val, ref_k: Val, st: Val, genv: Val) -> Val {
    if aids.is_none() {
        cons(true, st)
    } else {
        xan_let_ok(
            (s1(xan_t18_prove_elem_ref(ref_k, head(aids), head(aks), st, genv, "vec element")))(),
            xan_t18_prove_vec_elems(tail(aids), tail(aks), ref_k, s1, genv)
        )
    }
}

/// Build `(vec e1 ... eN)` branches when `target-k` is a refined `(vec . ref-k)`.
// local
fn xan_t18_eval_vec_ctor_ref_brs(brs: Val, target_k: Val, ref_k: Val, genv: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        let aids = al_at(b, 0);
        let aks = al_at(b, 1);
        let st = al_at(b, 2);
        let n = xan_proper_list_len(aids);
        xan_let_ok(
            (s1(xan_t18_prove_vec_elems(aids, aks, ref_k, st, genv)))(),
            {
                let ar = xan_st_app(s1, "vec", sym("vec"), aids, target_k);
                xan_t18_eval_vec_ctor_ref_brs(tail(brs), target_k, ref_k, genv, cons(vec![head(ar), target_k, xan_st_assume_vlen(tail(ar), head(ar), n)], acc))
            }
        )
    }
}

/// Evaluate `(vec e1 ... eN)` against expected refined `(vec . ref-k)`.
pub fn xan_t18_eval_vec_ctor_ref(args: Val, env: Val, st: Val, genv: Val, target_k: Val) -> Val {
    let ref_k = tail(target_k);
    let base_k = xan_t12_ref_k_base(ref_k);
    let alen = xan_proper_list_len(args);
    xan_let_ok(
        (ar(xan_vc_eval_args_typed(args, xan_repeat_kind(alen, base_k, None), env, st, genv)))(),
        xan_t18_eval_vec_ctor_ref_brs(ar, target_k, ref_k, genv, None)
    )
}

/// Evaluate quoted elements of `#(e1 ...)` against expected refined `(vec . ref-k)`.
// local
fn xan_t18_eval_vec_lit_ref_loop(els: Val, base_k: Val, ref_k: Val, st: Val, genv: Val, acc: Val) -> Val {
    if els.is_none() {
        cons(true, cons(reverse(acc), st))
    } else {
        xan_let_ok(
            (r(xan_vc_eval_vec_lit_datum(head(els), base_k, st)))(s2(xan_t18_prove_elem_ref(ref_k, head(r), base_k, tail(r), genv, "vector literal element"))),
            xan_t18_eval_vec_lit_ref_loop(tail(els), base_k, ref_k, s2, genv, cons(head(r), acc))
        )
    }
}

/// Evaluate `#(e1 ...)` literal when expected kind is refined `(vec . ref-k)`.
pub fn xan_t18_eval_vec_lit_ref(st: Val, els: Val, target_k: Val, genv: Val) -> Val {
    let ref_k = tail(target_k);
    let base_k = xan_t12_ref_k_base(ref_k);
    let n = xan_proper_list_len(els);
    xan_let_ok(
        (er(xan_t18_eval_vec_lit_ref_loop(els, base_k, ref_k, st, genv, None)))(),
        {
            let ar = xan_st_app(tail(er), "vec", sym("vec"), head(er), target_k);
            cons(true, vec![vec![head(ar), target_k, xan_st_assume_vlen(tail(ar), head(ar), n)]])
        }
    )
}

/// Evaluate `(vec-make n init)` with cap `[0, 33554432]` and element refinement proof when expected.
// local
fn xan_t18_eval_vec_make_brs(brs: Val, exp_k: Val, genv: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        let nid = nth(0, al_at(b, 0));
        let vid = nth(1, al_at(b, 0));
        let nk = nth(0, al_at(b, 1));
        let vk = nth(1, al_at(b, 1));
        let st = al_at(b, 2);
        let exp_ref = if (pairp(exp_k) && al_eq(head(exp_k), sym("vec"))) {
            xan_t18_ref_container_elem_ref(exp_k)
        } else {
            None
        };
        if (!(al_eq(nk, sym("int")))) {
            cons(None, concat("vec-make size must be i64, got ", nk.to_string()))
        } else {
            xan_let_ok(
                (s1(xan_vc_prove_range(st, nid, 0, 33554432, "vec-make length cap")))(),
                if (!exp_ref.is_none()) {
                    xan_let_ok(
                        (s2(xan_t18_prove_elem_ref(exp_ref, vid, vk, s1, genv, "vec-make element")))(),
                        {
                            let ar = xan_st_app(s2, "vec-make", sym("vec-make"), vec![nid, vid], exp_k);
                            let lr = xan_st_vlen(tail(ar), head(ar));
                            let s3 = xan_st_add_eq_int(tail(lr), xan_lin_sub(xan_lin_var(head(lr)), xan_lin_var(nid)));
                            xan_t18_eval_vec_make_brs(tail(brs), exp_k, genv, cons(vec![head(ar), exp_k, s3], acc))
                        }
                    )
                } else {
                    {
                        let ek = (if (pairp(exp_k) && al_eq(head(exp_k), sym("vec"))) { tail(exp_k) } else { xan_strip_utd(vk) });
                        let rk = cons(sym("vec"), ek);
                        let s2 = xan_t18_mark_utd_elem(s1, vid, vk);
                        let ar = xan_st_app(s2, "vec-make", sym("vec-make"), vec![nid, vid], rk);
                        let lr = xan_st_vlen(tail(ar), head(ar));
                        let s3 = xan_st_add_eq_int(tail(lr), xan_lin_sub(xan_lin_var(head(lr)), xan_lin_var(nid)));
                        xan_t18_eval_vec_make_brs(tail(brs), exp_k, genv, cons(vec![head(ar), rk, s3], acc))
                    }
                }
            )
        }
    }
}

/// Evaluate `(vec-ref v i)` / `(at v i)` on refined `(vec . ref-k)`, yielding validated `base-k` with `ref-k` assumed.
pub fn xan_t18_eval_vec_ref_br(v_id: Val, i_id: Val, ref_k: Val, st: Val, genv: Val) -> Val {
    let base_k = xan_t12_ref_k_base(ref_k);
    let lr = xan_st_vlen(st, v_id);
    let lid = head(lr);
    let s1 = tail(lr);
    xan_let_ok(
        (r2(xan_vc_prove_le(s1, xan_lin_var_c(i_id, -1), "vec-ref index >= 0")))(r3(xan_vc_prove_le(r2, xan_lin_lt(i_id, lid), "vec-ref index < len"))),
        {
            let ar = xan_st_app(r3, "vref:vec", cons(sym("vref"), sym("vec")), vec![v_id, i_id], base_k);
            xan_let_ok(
                (sts(xan_t18_assume_elem_ref(ref_k, head(ar), tail(ar), genv)))(),
                cons(true, xan_vc_sts_to_brs(sts, head(ar), base_k, None))
            )
        }
    )
}

/// Evaluate `(vec-ref v i)` / `(at v i)` over argument branches, supporting refined `(vec . ref-k)` and plain vec/tuple.
// local
fn xan_t18_eval_vec_ref_brs(op: Val, brs: Val, genv: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        let ids = al_at(b, 0);
        let ks = al_at(b, 1);
        let st = al_at(b, 2);
        if (!(xan_proper_list_len(ids) == 2)) {
            cons(None, concat(op.to_string(), " requires 2 args"))
        } else {
            let k0 = nth(0, ks);
            let k1 = nth(1, ks);
            let ref_k = if (pairp(k0) && al_eq(head(k0), sym("vec"))) {
                xan_t18_ref_container_elem_ref(k0)
            } else {
                None
            };
            if (!ref_k.is_none()) {
                if (!(al_eq(k1, sym("int")))) {
                    cons(None, concat(op.to_string(), " requires int index, got ", k1.to_string()))
                } else {
                    xan_let_ok(
                        (rbs(xan_t18_eval_vec_ref_br(nth(0, ids), nth(1, ids), ref_k, st, genv)))(),
                        xan_t18_eval_vec_ref_brs(op, tail(brs), genv, xan_rev_append(rbs, acc))
                    )
                }
            } else {
                xan_let_ok(
                    (br(xan_vc_vec_op_ref_br(sym("vec-ref"), ids, ks, st, 2)))(),
                    xan_t18_eval_vec_ref_brs(op, tail(brs), genv, cons(br, acc))
                )
            }
        }
    }
}

/// Evaluate `(vec-set v i val)` / `(put v i val)` on a vector, proving index bounds and element refinement.
// local
fn xan_t18_eval_vec_set_one(v_id: Val, i_id: Val, x_id: Val, vk: Val, ik: Val, xk: Val, st: Val, genv: Val, op: Val) -> Val {
    if (!(pairp(vk) && al_eq(head(vk), sym("vec")))) {
        cons(None, concat(op.to_string(), " requires parameterized (vec T), got ", vk.to_string()))
    } else if (!(al_eq(ik, sym("int")))) {
        cons(None, concat(op.to_string(), " requires i64 index, got ", ik.to_string()))
    } else {
        let ek = tail(vk);
        let ref_k = xan_t18_ref_container_elem_ref(vk);
        let lr = xan_st_vlen(st, v_id);
        let lid = head(lr);
        let s1 = tail(lr);
        xan_let_ok(
            (r1(xan_vc_prove_le(s1, xan_lin_var_c(i_id, -1), concat(op.to_string(), " index >= 0"))))(r2(xan_vc_prove_le(r1, xan_lin_lt(i_id, lid), concat(op.to_string(), " index < len")))),
            (if (!ref_k.is_none()) { xan_let_ok(
                (r3(xan_t18_prove_elem_ref(ref_k, x_id, xk, r2, genv, concat(op.to_string(), " element"))))(),
                {
                    let ar = xan_st_app(r3, "vec-set", sym("vec-set"), vec![v_id, i_id, x_id], vk);
                    let nid = head(ar);
                    let nlr = xan_st_vlen(tail(ar), nid);
                    let s4 = xan_st_add_eq_int(tail(nlr), xan_lin_sub(xan_lin_var(head(nlr)), xan_lin_var(lid)));
                    let vr = xan_st_app(
                        s4,
                        "vref:vec",
                        cons(sym("vref"), sym("vec")),
                        vec![nid, i_id],
                        xan_t12_ref_k_base(ref_k)
                    );
                    let s5 = xan_st_add_teq(tail(vr), head(vr), x_id);
                    cons(true, vec![nid, vk, s5])
                }
            ) } else { (if (!(al_truthy(&(xan_kind_guard_compat_p(xk, ek, true))))) { cons(
                None,
                concat(op.to_string(), " element type mismatch: expected ", ek.to_string(), ", got ", xk.to_string())
            ) } else { xan_let_ok(
                (r3(
                    if (al_eq(xk, sym("int")) &&
                            (al_eq(ek, sym("int")) || al_truthy(&(xan_kind_opt_or_union_has_int_p(ek))))) {
                        xan_vc_prove_range(r2, x_id, xan_fx_min(), xan_fx_max(), concat(op.to_string(), " i64 fix61"))
                    } else {
                        cons(true, r2)
                    }
                ))(),
                {
                    let r3b = xan_t18_mark_utd_elem(r3, x_id, xk);
                    let ar = xan_st_app(r3b, "vec-set", sym("vec-set"), vec![v_id, i_id, x_id], vk);
                    let nid = head(ar);
                    let nlr = xan_st_vlen(tail(ar), nid);
                    let s4 = xan_st_add_eq_int(tail(nlr), xan_lin_sub(xan_lin_var(head(nlr)), xan_lin_var(lid)));
                    cons(true, vec![nid, vk, s4])
                }
            ) }) })
        )
    }
}

/// Evaluate `vec-set` across all argument branches.
// local
fn xan_t18_eval_vec_set_brs(brs: Val, genv: Val, op: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        let ids = al_at(b, 0);
        let ks = al_at(b, 1);
        let st = al_at(b, 2);
        if (!(xan_proper_list_len(ids) == 3)) {
            cons(None, concat(op.to_string(), " requires 3 args"))
        } else {
            xan_let_ok(
                (br(xan_t18_eval_vec_set_one(nth(0, ids), nth(1, ids), nth(2, ids), nth(0, ks), nth(1, ks), nth(2, ks), st, genv, op)))(),
                xan_t18_eval_vec_set_brs(tail(brs), genv, op, cons(br, acc))
            )
        }
    }
}

/// Evaluate `car`, `cdr`, or `nth` on refined-element lists (failing closed on unrefined lists or unproven bounds).
// local
fn xan_t18_eval_list_op_brs(op: Val, brs: Val, genv: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        let ids = al_at(b, 0);
        let ks = al_at(b, 1);
        let st = al_at(b, 2);
        if (al_eq(op, sym("car")) || al_eq(op, sym("cdr"))) {
            let xs_id = nth(0, ids);
            let lk = nth(0, ks);
            let ref_k = if (pairp(lk) && al_eq(head(lk), sym("list"))) {
                xan_t18_ref_container_elem_ref(lk)
            } else {
                None
            };
            if ref_k.is_none() {
                cons(
                    None,
                    concat("Unsupported or unmodeled op in verified contract/body: (", op.to_string(), " ...)")
                )
            } else {
                let lr = xan_st_vlen(st, xs_id);
                let lid = head(lr);
                let s1 = tail(lr);
                xan_let_ok(
                    (s2(
                        xan_vc_prove_le(
                            s1,
                            xan_lin_add(xan_lin_var_c(lid, -1), xan_lin_const(1)),
                            concat(op.to_string(), " requires non-empty list")
                        )
                    ))(),
                    {
                        let d = (if (al_at(s2, 1)).contains_key(xs_id) { (al_at(s2, 1)).get(xs_id) } else { None });
                        if al_eq(op, sym("car")) {
                            let base_k = xan_t12_ref_k_base(ref_k);
                            let hr = if ((!d.is_none()) && al_eq(al_at(d, 0), sym("app")) && al_eq(al_at(d, 1), sym("cons"))) {
                                cons(nth(0, al_at(d, 2)), s2)
                            } else {
                                xan_st_app(s2, "car", sym("car"), vec![xs_id], base_k)
                            };
                            xan_let_ok(
                                (sts(xan_t18_assume_elem_ref(ref_k, head(hr), tail(hr), genv)))(),
                                xan_t18_eval_list_op_brs(op, tail(brs), genv, xan_rev_append(xan_vc_sts_to_brs(sts, head(hr), base_k, None), acc))
                            )
                        } else {
                            let tr = if ((!d.is_none()) && al_eq(al_at(d, 0), sym("app")) && al_eq(al_at(d, 1), sym("cons"))) {
                                cons(nth(1, al_at(d, 2)), s2)
                            } else {
                                xan_st_app(s2, "cdr", sym("cdr"), vec![xs_id], lk)
                            };
                            let tid = head(tr);
                            let nlr = xan_st_vlen(tail(tr), tid);
                            let s3 = xan_st_add_eq_int(
                                tail(nlr),
                                xan_lin_sub(xan_lin_var(head(nlr)), xan_lin_add(xan_lin_var(lid), xan_lin_const(-1)))
                            );
                            xan_t18_eval_list_op_brs(op, tail(brs), genv, cons(vec![tid, lk, s3], acc))
                        }
                    }
                )
            }
        } else {
            let i_id = nth(0, ids);
            let xs_id = nth(1, ids);
            let ik = nth(0, ks);
            let lk = nth(1, ks);
            let ref_k = if (pairp(lk) && al_eq(head(lk), sym("list"))) {
                xan_t18_ref_container_elem_ref(lk)
            } else {
                None
            };
            if ref_k.is_none() {
                cons(None, "Unsupported or unmodeled op in verified contract/body: (nth ...)")
            } else if (!(al_eq(ik, sym("int")))) {
                cons(None, concat("nth requires i64 index, got ", ik.to_string()))
            } else {
                let base_k = xan_t12_ref_k_base(ref_k);
                let lr = xan_st_vlen(st, xs_id);
                let lid = head(lr);
                let s1 = tail(lr);
                xan_let_ok(
                    (r1(xan_vc_prove_le(s1, xan_lin_var_c(i_id, -1), "nth index >= 0")))(r2(xan_vc_prove_le(r1, xan_lin_lt(i_id, lid), "nth index < len"))),
                    {
                        let ar = xan_st_app(r2, "nth", sym("nth"), vec![i_id, xs_id], base_k);
                        xan_let_ok(
                            (sts(xan_t18_assume_elem_ref(ref_k, head(ar), tail(ar), genv)))(),
                            xan_t18_eval_list_op_brs(op, tail(brs), genv, xan_rev_append(xan_vc_sts_to_brs(sts, head(ar), base_k, None), acc))
                        )
                    }
                )
            }
        }
    }
}

/// Evaluate `pvec-len`, `pvec-ref`, `pvec-set`, `pvec-push` over argument branches.
// local
fn xan_t18_eval_pvec_op_brs(op: Val, brs: Val, exp_k: Val, genv: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        let ids = al_at(b, 0);
        let ks = al_at(b, 1);
        let st = al_at(b, 2);
        if al_eq(op, sym("pvec-len")) {
            let pk = nth(0, ks);
            if (!(al_eq(pk, sym("pvec")) ||
                al_eq(pk, sym("empty-pvec")) ||
                (pairp(pk) && al_eq(head(pk), sym("pvec"))))) {
                cons(None, concat("pvec-len requires pvec, got ", pk.to_string()))
            } else {
                let lr = xan_st_vlen(st, nth(0, ids));
                xan_t18_eval_pvec_op_brs(op, tail(brs), exp_k, genv, cons(vec![head(lr), sym("int"), tail(lr)], acc))
            }
        } else if al_eq(op, sym("pvec-ref")) {
            let pv_id = nth(0, ids);
            let i_id = nth(1, ids);
            let pk = nth(0, ks);
            let ik = nth(1, ks);
            let ref_k = if (pairp(pk) && al_eq(head(pk), sym("pvec"))) {
                xan_t18_ref_container_elem_ref(pk)
            } else {
                None
            };
            if (!(pairp(pk) && al_eq(head(pk), sym("pvec")) && al_eq(ik, sym("int")))) {
                cons(
                    None,
                    concat("pvec-ref requires (pvec T) and i64 index, got ", pk.to_string(), " and ", ik.to_string())
                )
            } else {
                let lr = xan_st_vlen(st, pv_id);
                let lid = head(lr);
                let s1 = tail(lr);
                xan_let_ok(
                    (r1(xan_vc_prove_le(s1, xan_lin_var_c(i_id, -1), "pvec-ref index >= 0")))(r2(xan_vc_prove_le(r1, xan_lin_lt(i_id, lid), "pvec-ref index < len"))),
                    if (!ref_k.is_none()) {
                        {
                            let base_k = xan_t12_ref_k_base(ref_k);
                            let ar = xan_st_app(r2, "vref:pvec", cons(sym("vref"), sym("pvec")), vec![pv_id, i_id], base_k);
                            xan_let_ok(
                                (sts(xan_t18_assume_elem_ref(ref_k, head(ar), tail(ar), genv)))(),
                                xan_t18_eval_pvec_op_brs(op, tail(brs), exp_k, genv, xan_rev_append(xan_vc_sts_to_brs(sts, head(ar), base_k, None), acc))
                            )
                        }
                    } else {
                        {
                            let ar = xan_st_app(r2, "vref:pvec", cons(sym("vref"), sym("pvec")), vec![pv_id, i_id], tail(pk));
                            xan_t18_eval_pvec_op_brs(op, tail(brs), exp_k, genv, cons(vec![head(ar), xan_utd_kind(tail(pk)), tail(ar)], acc))
                        }
                    }
                )
            }
        } else if al_eq(op, sym("pvec-set")) {
            let pv_id = nth(0, ids);
            let i_id = nth(1, ids);
            let x_id = nth(2, ids);
            let pk = nth(0, ks);
            let ik = nth(1, ks);
            let xk = nth(2, ks);
            let ref_k = if (pairp(pk) && al_eq(head(pk), sym("pvec"))) {
                xan_t18_ref_container_elem_ref(pk)
            } else {
                None
            };
            if (!(pairp(pk) && al_eq(head(pk), sym("pvec")) && al_eq(ik, sym("int")))) {
                cons(None, concat("pvec-set requires (pvec T) and i64 index, got ", pk.to_string()))
            } else {
                let lr = xan_st_vlen(st, pv_id);
                let lid = head(lr);
                let s1 = tail(lr);
                xan_let_ok(
                    (r1(xan_vc_prove_le(s1, xan_lin_var_c(i_id, -1), "pvec-set index >= 0")))(r2(xan_vc_prove_le(r1, xan_lin_lt(i_id, lid), "pvec-set index < len"))),
                    (if (!ref_k.is_none()) { xan_let_ok(
                        (r3(xan_t18_prove_elem_ref(ref_k, x_id, xk, r2, genv, "pvec-set element")))(),
                        {
                            let ar = xan_st_app(r3, "pvec-set", sym("pvec-set"), vec![pv_id, i_id, x_id], pk);
                            let nid = head(ar);
                            let nlr = xan_st_vlen(tail(ar), nid);
                            let s4 = xan_st_add_eq_int(tail(nlr), xan_lin_sub(xan_lin_var(head(nlr)), xan_lin_var(lid)));
                            let vr = xan_st_app(
                                s4,
                                "vref:pvec",
                                cons(sym("vref"), sym("pvec")),
                                vec![nid, i_id],
                                xan_t12_ref_k_base(ref_k)
                            );
                            let s5 = xan_st_add_teq(tail(vr), head(vr), x_id);
                            xan_t18_eval_pvec_op_brs(op, tail(brs), exp_k, genv, cons(vec![nid, pk, s5], acc))
                        }
                    ) } else { (if (!(al_truthy(&(xan_kind_guard_compat_p(xk, tail(pk), true))))) { cons(
                        None,
                        concat("pvec-set element type mismatch: expected ", tail(pk).to_string(), ", got ", xk.to_string())
                    ) } else { {
                        let r3 = xan_t18_mark_utd_elem(r2, x_id, xk);
                        let ar = xan_st_app(r3, "pvec-set", sym("pvec-set"), vec![pv_id, i_id, x_id], pk);
                        let nid = head(ar);
                        let nlr = xan_st_vlen(tail(ar), nid);
                        let s4 = xan_st_add_eq_int(tail(nlr), xan_lin_sub(xan_lin_var(head(nlr)), xan_lin_var(lid)));
                        xan_t18_eval_pvec_op_brs(op, tail(brs), exp_k, genv, cons(vec![nid, pk, s4], acc))
                    } }) })
                )
            }
        } else {
            xan_let_ok(
                (br(xan_t18_eval_pvec_push_one(nth(0, ids), nth(1, ids), nth(0, ks), nth(1, ks), st, exp_k, genv)))(),
                xan_t18_eval_pvec_op_brs(op, tail(brs), exp_k, genv, cons(br, acc))
            )
        }
    }
}

/// Evaluate one branch of `(pvec-push pv val)`, promoting `'empty-pvec` and proving element refinements.
// local
fn xan_t18_eval_pvec_push_one(pv_id: Val, x_id: Val, pk0: Val, xk: Val, st: Val, exp_k: Val, genv: Val) -> Val {
    let pk = (if (al_eq(pk0, sym("empty-pvec")) && pairp(exp_k) && al_eq(head(exp_k), sym("pvec"))) { exp_k } else { (if al_eq(pk0, sym("empty-pvec")) { cons(sym("pvec"), xan_t12_sym_view(xan_strip_utd(xk))) } else { pk0 }) });
    let ref_k = if (pairp(pk) && al_eq(head(pk), sym("pvec"))) {
        xan_t18_ref_container_elem_ref(pk)
    } else {
        None
    };
    if (!(pairp(pk) && al_eq(head(pk), sym("pvec")))) {
        cons(None, concat("pvec-push requires pvec, got ", pk0.to_string()))
    } else {
        let lr = xan_st_vlen(st, pv_id);
        let lid = head(lr);
        let s1 = tail(lr);
        if (!ref_k.is_none()) {
            xan_let_ok(
                (s2(xan_t18_prove_elem_ref(ref_k, x_id, xk, s1, genv, "pvec-push element")))(),
                {
                    let ar = xan_st_app(s2, "pvec-push", sym("pvec-push"), vec![pv_id, x_id], pk);
                    let nid = head(ar);
                    let nlr = xan_st_vlen(tail(ar), nid);
                    let s3 = xan_st_add_eq_int(
                        tail(nlr),
                        xan_lin_sub(xan_lin_var(head(nlr)), xan_lin_add(xan_lin_var(lid), xan_lin_const(1)))
                    );
                    let vr = xan_st_app(
                        s3,
                        "vref:pvec",
                        cons(sym("vref"), sym("pvec")),
                        vec![nid, lid],
                        xan_t12_ref_k_base(ref_k)
                    );
                    let s4 = xan_st_add_teq(tail(vr), head(vr), x_id);
                    cons(true, vec![nid, pk, s4])
                }
            )
        } else if (!(al_truthy(&(xan_kind_guard_compat_p(xk, tail(pk), true))))) {
            cons(
                None,
                concat("pvec-push element type mismatch: expected ", tail(pk).to_string(), ", got ", xk.to_string())
            )
        } else {
            let s2 = xan_t18_mark_utd_elem(s1, x_id, xk);
            let ar = xan_st_app(s2, "pvec-push", sym("pvec-push"), vec![pv_id, x_id], pk);
            let nid = head(ar);
            let nlr = xan_st_vlen(tail(ar), nid);
            let s3 = xan_st_add_eq_int(
                tail(nlr),
                xan_lin_sub(xan_lin_var(head(nlr)), xan_lin_add(xan_lin_var(lid), xan_lin_const(1)))
            );
            cons(true, vec![nid, pk, s3])
        }
    }
}

/// Check map key compatibility and fix61 bounds when the declared map key type is `i64`.
// local
fn xan_t18_check_map_key(k_id: Val, kk0: Val, want_kk: Val, st: Val, op: Val) -> Val {
    if (!(al_truthy(&(xan_kind_compat_p(kk0, want_kk))))) {
        cons(
            None,
            concat(op.to_string(), " key type mismatch: expected ", want_kk.to_string(), ", got ", kk0.to_string())
        )
    } else if al_eq(want_kk, sym("int")) {
        xan_vc_prove_range(st, k_id, xan_fx_min(), xan_fx_max(), concat(op.to_string(), " key fix61"))
    } else {
        cons(true, st)
    }
}

/// Evaluate `(has m k)` / `(map-has m k)` over map branches.
// local
fn xan_t18_eval_map_has_brs(op: Val, brs: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        let m_id = nth(0, al_at(b, 0));
        let k_id = nth(1, al_at(b, 0));
        let mk = nth(0, al_at(b, 1));
        let kk = nth(1, al_at(b, 1));
        let st = al_at(b, 2);
        if al_eq(mk, sym("empty-map")) {
            xan_t18_eval_map_has_brs(op, tail(brs), cons(vec![xan_st_false_id(), sym("bool"), st], acc))
        } else if (!(pairp(mk) && al_eq(head(mk), sym("map")) && pairp(tail(mk)))) {
            cons(None, concat(op.to_string(), " requires parameterized (map K V), got ", mk.to_string()))
        } else {
            xan_let_ok(
                (s1(xan_t18_check_map_key(k_id, kk, head(tail(mk)), st, op)))(),
                {
                    let ar = xan_st_app(s1, "map-has", sym("map-has"), vec![m_id, k_id], sym("bool"));
                    xan_t18_eval_map_has_brs(op, tail(brs), cons(vec![head(ar), sym("bool"), tail(ar)], acc))
                }
            )
        }
    }
}

/// Evaluate `(get m k)` / `(map-get m k)` on refined `(map K P)`: present yields validated P, absent yields nil.
// local
fn xan_t18_eval_map_get_brs(op: Val, brs: Val, genv: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        let m_id = nth(0, al_at(b, 0));
        let k_id = nth(1, al_at(b, 0));
        let mk = nth(0, al_at(b, 1));
        let kk = nth(1, al_at(b, 1));
        let st = al_at(b, 2);
        let ref_k = if (pairp(mk) && al_eq(head(mk), sym("map"))) {
            xan_t18_ref_container_elem_ref(mk)
        } else {
            None
        };
        if al_eq(mk, sym("empty-map")) {
            xan_t18_eval_map_get_brs(op, tail(brs), genv, cons(vec![xan_st_false_id(), sym("null"), st], acc))
        } else if ref_k.is_none() {
            cons(
                None,
                concat("Unsupported or unmodeled op in verified contract/body: (", op.to_string(), " ...)")
            )
        } else {
            xan_let_ok(
                (s1(xan_t18_check_map_key(k_id, kk, head(tail(mk)), st, op)))(),
                {
                    let hr = xan_st_app(s1, "map-has", sym("map-has"), vec![m_id, k_id], sym("bool"));
                    let hid = head(hr);
                    let s2 = tail(hr);
                    let st_p = xan_st_add_tne(xan_st_add_teq(s2, hid, xan_st_true_id()), hid, xan_st_false_id());
                    let st_a = xan_st_add_teq(s2, hid, xan_st_false_id());
                    xan_let_ok(
                        (ps(xan_vc_prune_states(vec![st_p], None)))(
                            as_(xan_vc_prune_states(vec![st_a], None)),
                            pbrs(xan_t18_map_present_brs(ps, m_id, k_id, ref_k, genv, None))
                        ),
                        {
                            let abrs = xan_vc_sts_to_brs(as_, xan_st_false_id(), sym("null"), None);
                            xan_t18_eval_map_get_brs(op, tail(brs), genv, xan_rev_append(xan_append_fast(pbrs, abrs), acc))
                        }
                    )
                }
            )
        }
    }
}

/// On surviving present states of a refined map lookup, intern `map-get(m, k)` and assume `ref-k`.
// local
fn xan_t18_map_present_brs(sts: Val, m_id: Val, k_id: Val, ref_k: Val, genv: Val, acc: Val) -> Val {
    if sts.is_none() {
        cons(true, reverse(acc))
    } else {
        let base_k = xan_t12_ref_k_base(ref_k);
        let vr = xan_st_app(head(sts), "map-get", sym("map-get"), vec![m_id, k_id], base_k);
        xan_let_ok(
            (asts(xan_t18_assume_elem_ref(ref_k, head(vr), tail(vr), genv)))(),
            xan_t18_map_present_brs(tail(sts), m_id, k_id, ref_k, genv, xan_rev_append(xan_vc_sts_to_brs(asts, head(vr), base_k, None), acc))
        )
    }
}

/// Evaluate `(put m k v)` / `(map-put m k v)` on a map or vector (`put` dispatches to `vec-set` on vectors).
// local
fn xan_t18_eval_put_brs(op: Val, brs: Val, exp_k: Val, genv: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        let m_id = nth(0, al_at(b, 0));
        let k_id = nth(1, al_at(b, 0));
        let v_id = nth(2, al_at(b, 0));
        let mk0 = nth(0, al_at(b, 1));
        let kk = nth(1, al_at(b, 1));
        let vk = nth(2, al_at(b, 1));
        let st = al_at(b, 2);
        if (al_eq(op, sym("put")) && pairp(mk0) && al_eq(head(mk0), sym("vec"))) {
            xan_let_ok(
                (br(xan_t18_eval_vec_set_one(m_id, k_id, v_id, mk0, kk, vk, st, genv, op)))(),
                xan_t18_eval_put_brs(op, tail(brs), exp_k, genv, cons(br, acc))
            )
        } else {
            let mk = (if (al_eq(mk0, sym("empty-map")) && pairp(exp_k) && al_eq(head(exp_k), sym("map"))) { exp_k } else { (if al_eq(mk0, sym("empty-map")) { cons(sym("map"), cons(xan_t12_sym_view(xan_strip_utd(kk)), xan_t12_sym_view(xan_strip_utd(vk)))) } else { mk0 }) });
            let ref_k = if (pairp(mk) && al_eq(head(mk), sym("map"))) {
                xan_t18_ref_container_elem_ref(mk)
            } else {
                None
            };
            if (!(pairp(mk) && al_eq(head(mk), sym("map")) && pairp(tail(mk)))) {
                cons(
                    None,
                    concat(op.to_string(), " requires parameterized (map K V) or (vec T), got ", mk0.to_string())
                )
            } else {
                xan_let_ok(
                    (s1(xan_t18_check_map_key(k_id, kk, head(tail(mk)), st, op)))(),
                    (if (!ref_k.is_none()) { xan_let_ok(
                        (s2(xan_t18_prove_elem_ref(ref_k, v_id, vk, s1, genv, concat(op.to_string(), " map value"))))(),
                        {
                            let ar = xan_st_app(s2, "map-put", sym("map-put"), vec![m_id, k_id, v_id], mk);
                            let nid = head(ar);
                            let hr = xan_st_app(tail(ar), "map-has", sym("map-has"), vec![nid, k_id], sym("bool"));
                            let s3 = xan_st_add_tne(xan_st_add_teq(tail(hr), head(hr), xan_st_true_id()), head(hr), xan_st_false_id());
                            let vr = xan_st_app(s3, "map-get", sym("map-get"), vec![nid, k_id], xan_t12_ref_k_base(ref_k));
                            let s4 = xan_st_add_teq(tail(vr), head(vr), v_id);
                            xan_t18_eval_put_brs(op, tail(brs), exp_k, genv, cons(vec![nid, mk, s4], acc))
                        }
                    ) } else { (if (!(al_truthy(&(xan_kind_guard_compat_p(vk, tail(tail(mk)), true))))) { cons(
                        None,
                        concat(op.to_string(), " map value type mismatch: expected ", tail(tail(mk)).to_string(), ", got ", vk.to_string())
                    ) } else { {
                        let s2 = xan_t18_mark_utd_elem(s1, v_id, vk);
                        let ar = xan_st_app(s2, "map-put", sym("map-put"), vec![m_id, k_id, v_id], mk);
                        xan_t18_eval_put_brs(op, tail(brs), exp_k, genv, cons(vec![head(ar), mk, tail(ar)], acc))
                    } }) })
                )
            }
        }
    }
}

/// Evaluate `(del m k)` / `(map-del m k)` on a refined map, preserving the universal element invariant.
// local
fn xan_t18_eval_del_brs(op: Val, brs: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        let m_id = nth(0, al_at(b, 0));
        let k_id = nth(1, al_at(b, 0));
        let mk = nth(0, al_at(b, 1));
        let kk = nth(1, al_at(b, 1));
        let st = al_at(b, 2);
        if (!(pairp(mk) &&
            al_eq(head(mk), sym("map")) &&
            pairp(tail(mk)) &&
            al_truthy(&(xan_t18_ref_container_kind_p(mk))))) {
            cons(
                None,
                concat("Unsupported or unmodeled op in verified contract/body: (", op.to_string(), " ...)")
            )
        } else {
            xan_let_ok(
                (s1(xan_t18_check_map_key(k_id, kk, head(tail(mk)), st, op)))(),
                {
                    let ar = xan_st_app(s1, "map-del", sym("map-del"), vec![m_id, k_id], mk);
                    let nid = head(ar);
                    let hr = xan_st_app(tail(ar), "map-has", sym("map-has"), vec![nid, k_id], sym("bool"));
                    let s2 = xan_st_add_teq(tail(hr), head(hr), xan_st_false_id());
                    xan_t18_eval_del_brs(op, tail(brs), cons(vec![nid, mk, s2], acc))
                }
            )
        }
    }
}

/// Desugar `(map k1 v1 ... kN vN)` into nested `(map-put ... (make-map) k1 v1)` so duplicate keys never contradict.
// local
fn xan_t18_desugar_map_lit(args: Val, acc: Val) -> Val {
    if args.is_none() {
        acc
    } else {
        xan_t18_desugar_map_lit(tail(tail(args)), vec![sym("map-put"), acc, head(args), head(tail(args))])
    }
}

/// Exact 2-branch evaluator for `get-or`/`map-get-or`/`vec-get-or`/`pvec-get-or`/`list-head-or` on refined containers.
pub fn xan_t18_eval_get_or_ref(op: Val, brs: Val, genv: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        let ids = al_at(b, 0);
        let ks = al_at(b, 1);
        let st = al_at(b, 2);
        if (al_eq(op, sym("map-get-or")) || al_eq(op, sym("get-or"))) {
            xan_let_ok(
                (rbs(xan_t18_get_or_map_one(op, ids, ks, st, genv)))(),
                xan_t18_eval_get_or_ref(op, tail(brs), genv, xan_rev_append(rbs, acc))
            )
        } else if (al_eq(op, sym("vec-get-or")) || al_eq(op, sym("pvec-get-or"))) {
            xan_let_ok(
                (rbs(xan_t18_get_or_vec_one(op, ids, ks, st, genv)))(),
                xan_t18_eval_get_or_ref(op, tail(brs), genv, xan_rev_append(rbs, acc))
            )
        } else {
            xan_let_ok(
                (rbs(xan_t18_get_or_list_one(ids, ks, st, genv)))(),
                xan_t18_eval_get_or_ref(op, tail(brs), genv, xan_rev_append(rbs, acc))
            )
        }
    }
}

/// Exact hit/miss branch split for `(get-or m k d)` on refined `(map K P)`.
// local
fn xan_t18_get_or_map_one(op: Val, ids: Val, ks: Val, st: Val, genv: Val) -> Val {
    if (!(xan_proper_list_len(ids) == 3)) {
        cons(None, concat(op.to_string(), " requires 3 args"))
    } else {
        let m_id = nth(0, ids);
        let k_id = nth(1, ids);
        let d_id = nth(2, ids);
        let mk = nth(0, ks);
        let kk = nth(1, ks);
        let dk = nth(2, ks);
        let ref_k = xan_t18_ref_container_elem_ref(mk);
        if ref_k.is_none() {
            xan_vc_eval_safe_stdlib(op, vec![vec![ids, ks, st]], None)
        } else if (!(al_truthy(&(xan_kind_compat_p(xan_strip_utd(dk), xan_t12_ref_k_base(ref_k)))))) {
            cons(None, concat(op.to_string(), " default type mismatch"))
        } else {
            xan_let_ok(
                (s1(xan_t18_check_map_key(k_id, kk, head(tail(mk)), st, op)))(),
                {
                    let hr = xan_st_app(s1, "map-has", sym("map-has"), vec![m_id, k_id], sym("bool"));
                    let hid = head(hr);
                    let s2 = tail(hr);
                    let st_p = xan_st_add_tne(xan_st_add_teq(s2, hid, xan_st_true_id()), hid, xan_st_false_id());
                    let st_a = xan_st_add_teq(s2, hid, xan_st_false_id());
                    xan_let_ok(
                        (ps(xan_vc_prune_states(vec![st_p], None)))(
                            as_(xan_vc_prune_states(vec![st_a], None)),
                            pbrs(xan_t18_map_present_brs(ps, m_id, k_id, ref_k, genv, None))
                        ),
                        cons(true, xan_append_fast(pbrs, xan_vc_sts_to_brs(as_, d_id, dk, None)))
                    )
                }
            )
        }
    }
}

/// Exact in-bounds, wrapped-negative, and out-of-bounds branch split for `vec-get-or` / `pvec-get-or` on refined
/// `(vec P)` / `(pvec P)`, matching runtime negative-index wrap (`idx = if i < 0 then i + len else i`).
// local
fn xan_t18_get_or_vec_one(op: Val, ids: Val, ks: Val, st: Val, genv: Val) -> Val {
    if (!(xan_proper_list_len(ids) == 3)) {
        cons(None, concat(op.to_string(), " requires 3 args"))
    } else {
        let v_id = nth(0, ids);
        let i_id = nth(1, ids);
        let d_id = nth(2, ids);
        let vk = nth(0, ks);
        let ik = nth(1, ks);
        let dk = nth(2, ks);
        let tag = (if al_eq(op, sym("vec-get-or")) { sym("vec") } else { sym("pvec") });
        let ref_k = (if (pairp(vk) && al_eq(head(vk), tag)) { xan_t18_ref_container_elem_ref(vk) } else { None });
        if ref_k.is_none() {
            xan_vc_eval_safe_stdlib(op, vec![vec![ids, ks, st]], None)
        } else if (!(al_eq(ik, sym("int")))) {
            cons(None, concat(op.to_string(), " requires i64 index"))
        } else if (!(al_truthy(&(xan_kind_compat_p(xan_strip_utd(dk), xan_t12_ref_k_base(ref_k)))))) {
            cons(None, concat(op.to_string(), " default type mismatch"))
        } else {
            let lr = xan_st_vlen(st, v_id);
            let lid = head(lr);
            let s1 = tail(lr);
            let st_in = xan_st_add_le(xan_st_add_le(s1, xan_lin_var_c(i_id, -1)), xan_lin_lt(i_id, lid));
            let st_wr = xan_st_add_le(
                xan_st_add_le(s1, xan_lin_add(xan_lin_var(i_id), xan_lin_const(1))),
                xan_lin_add(xan_lin_var_c(i_id, -1), xan_lin_var_c(lid, -1))
            );
            let st_lo = xan_st_add_le(s1, xan_lin_add(xan_lin_add(xan_lin_var(i_id), xan_lin_var(lid)), xan_lin_const(1)));
            let st_hi = xan_st_add_le(s1, xan_lin_diff(lid, i_id));
            xan_let_ok(
                (ins(xan_vc_prune_states(vec![st_in], None)))(
                    wrs(xan_vc_prune_states(vec![st_wr], None)),
                    outs(xan_vc_prune_states(vec![st_lo, st_hi], None)),
                    ibrs(xan_t18_vref_inbounds_brs(ins, v_id, i_id, tag, ref_k, genv, None)),
                    wbrs(xan_t18_vref_wrapped_brs(wrs, v_id, i_id, lid, tag, ref_k, genv, None))
                ),
                cons(true, xan_append_fast(ibrs, xan_append_fast(wbrs, xan_vc_sts_to_brs(outs, d_id, dk, None))))
            )
        }
    }
}

/// On surviving wrapped-negative states (`-len <= i < 0`), compute `w = i + len`, intern `vref(v, w)`, and assume `ref-k`.
// local
fn xan_t18_vref_wrapped_brs(sts: Val, v_id: Val, i_id: Val, lid: Val, tag: Val, ref_k: Val, genv: Val, acc: Val) -> Val {
    if sts.is_none() {
        cons(true, reverse(acc))
    } else {
        let base_k = xan_t12_ref_k_base(ref_k);
        let arw = xan_st_alloc_fresh(head(sts), vec![sym("var"), "__xan_widx", sym("int")]);
        let wid = head(arw);
        let s1 = xan_st_add_eq_int(
            tail(arw),
            xan_lin_sub(xan_lin_var(wid), xan_lin_add(xan_lin_var(i_id), xan_lin_var(lid)))
        );
        let wc = xan_vc_known_const(wid, al_at(s1, 3));
        let ir = (if wc.is_none() { cons(wid, s1) } else { xan_st_int_const(s1, wc) });
        let vr = xan_st_app(
            tail(ir),
            concat("vref:", tag.to_string()),
            cons(sym("vref"), tag),
            vec![v_id, head(ir)],
            base_k
        );
        xan_let_ok(
            (asts(xan_t18_assume_elem_ref(ref_k, head(vr), tail(vr), genv)))(),
            xan_t18_vref_wrapped_brs(tail(sts), v_id, i_id, lid, tag, ref_k, genv, xan_rev_append(xan_vc_sts_to_brs(asts, head(vr), base_k, None), acc))
        )
    }
}

/// On surviving in-bounds states of refined `vec-get-or` / `pvec-get-or`, intern `vref` and assume `ref-k`.
// local
fn xan_t18_vref_inbounds_brs(sts: Val, v_id: Val, i_id: Val, tag: Val, ref_k: Val, genv: Val, acc: Val) -> Val {
    if sts.is_none() {
        cons(true, reverse(acc))
    } else {
        let base_k = xan_t12_ref_k_base(ref_k);
        let vr = xan_st_app(
            head(sts),
            concat("vref:", tag.to_string()),
            cons(sym("vref"), tag),
            vec![v_id, i_id],
            base_k
        );
        xan_let_ok(
            (asts(xan_t18_assume_elem_ref(ref_k, head(vr), tail(vr), genv)))(),
            xan_t18_vref_inbounds_brs(tail(sts), v_id, i_id, tag, ref_k, genv, xan_rev_append(xan_vc_sts_to_brs(asts, head(vr), base_k, None), acc))
        )
    }
}

/// Exact non-empty/empty branch split for `(list-head-or xs d)` on refined `(list P)`.
// local
fn xan_t18_get_or_list_one(ids: Val, ks: Val, st: Val, genv: Val) -> Val {
    if (!(xan_proper_list_len(ids) == 2)) {
        cons(None, "list-head-or requires 2 args")
    } else {
        let xs_id = nth(0, ids);
        let d_id = nth(1, ids);
        let lk = nth(0, ks);
        let dk = nth(1, ks);
        let ref_k = if (pairp(lk) && al_eq(head(lk), sym("list"))) {
            xan_t18_ref_container_elem_ref(lk)
        } else {
            None
        };
        if ref_k.is_none() {
            xan_vc_eval_safe_stdlib(sym("list-head-or"), vec![vec![ids, ks, st]], None)
        } else if (!(al_truthy(&(xan_kind_compat_p(xan_strip_utd(dk), xan_t12_ref_k_base(ref_k)))))) {
            cons(None, "list-head-or default type mismatch")
        } else {
            let lr = xan_st_vlen(st, xs_id);
            let lid = head(lr);
            let s1 = tail(lr);
            let st_ne = xan_st_add_le(s1, xan_lin_add(xan_lin_var_c(lid, -1), xan_lin_const(1)));
            let st_em = xan_st_add_eq_int(s1, xan_lin_var(lid));
            xan_let_ok(
                (nes(xan_vc_prune_states(vec![st_ne], None)))(
                    ems(xan_vc_prune_states(vec![st_em], None)),
                    nbrs(xan_t18_car_nonempty_brs(nes, xs_id, ref_k, genv, None))
                ),
                cons(true, xan_append_fast(nbrs, xan_vc_sts_to_brs(ems, d_id, dk, None)))
            )
        }
    }
}

/// On surviving non-empty states of refined `list-head-or`, intern `car` and assume `ref-k`.
// local
fn xan_t18_car_nonempty_brs(sts: Val, xs_id: Val, ref_k: Val, genv: Val, acc: Val) -> Val {
    if sts.is_none() {
        cons(true, reverse(acc))
    } else {
        let base_k = xan_t12_ref_k_base(ref_k);
        let cr = xan_st_app(head(sts), "car", sym("car"), vec![xs_id], base_k);
        xan_let_ok(
            (asts(xan_t18_assume_elem_ref(ref_k, head(cr), tail(cr), genv)))(),
            xan_t18_car_nonempty_brs(tail(sts), xs_id, ref_k, genv, xan_rev_append(xan_vc_sts_to_brs(asts, head(cr), base_k, None), acc))
        )
    }
}

/// Unified dispatch for Wave-T18 container operations invoked from `xan-vc-eval-app-b`.
pub fn xan_t18_eval_op(hd: Val, args: Val, alen: Val, env: Val, st: Val, genv: Val, exp_k: Val) -> Val {
    if (al_eq(hd, sym("vec-ref")) || al_eq(hd, sym("at"))) {
        xan_let_ok(
            (ar(xan_vc_eval_args(args, env, st, genv)))(),
            xan_t18_eval_vec_ref_brs(hd, ar, genv, None)
        )
    } else if al_eq(hd, sym("vec-make")) {
        if (!(alen == 2)) {
            cons(None, "vec-make requires 2 args")
        } else {
            let ref_k = if (pairp(exp_k) && al_eq(head(exp_k), sym("vec"))) {
                xan_t18_ref_container_elem_ref(exp_k)
            } else {
                None
            };
            let ek = (if ref_k.is_none() { None } else { xan_t12_ref_k_base(ref_k) });
            xan_let_ok(
                (ar(xan_vc_eval_args_typed(args, vec![sym("int"), ek], env, st, genv)))(),
                xan_t18_eval_vec_make_brs(ar, exp_k, genv, None)
            )
        }
    } else if al_eq(hd, sym("vec-set")) {
        xan_let_ok(
            (ar(xan_vc_eval_args(args, env, st, genv)))(),
            xan_t18_eval_vec_set_brs(ar, genv, hd, None)
        )
    } else if (al_eq(hd, sym("car")) || al_eq(hd, sym("cdr"))) {
        if (!(alen == 1)) {
            cons(None, concat(hd.to_string(), " requires 1 arg"))
        } else {
            xan_let_ok(
                (ar(xan_vc_eval_args(args, env, st, genv)))(),
                xan_t18_eval_list_op_brs(hd, ar, genv, None)
            )
        }
    } else if al_eq(hd, sym("nth")) {
        if (!(alen == 2)) {
            cons(None, "nth requires 2 args")
        } else {
            xan_let_ok(
                (ar(xan_vc_eval_args(args, env, st, genv)))(),
                xan_t18_eval_list_op_brs(hd, ar, genv, None)
            )
        }
    } else if al_eq(hd, sym("pvec-empty")) {
        if (!(alen == 0)) {
            cons(None, "pvec-empty takes 0 args")
        } else {
            let pk = (if (pairp(exp_k) && al_eq(head(exp_k), sym("pvec"))) { exp_k } else { sym("empty-pvec") });
            let ar = xan_st_app(st, "pvec-empty", sym("pvec-empty"), None, pk);
            cons(true, vec![vec![head(ar), pk, xan_st_assume_vlen(tail(ar), head(ar), 0)]])
        }
    } else if (al_eq(hd, sym("pvec-len")) ||
        al_eq(hd, sym("pvec-ref")) ||
        al_eq(hd, sym("pvec-set")) ||
        al_eq(hd, sym("pvec-push"))) {
        xan_let_ok(
            (ar(xan_vc_eval_args(args, env, st, genv)))(),
            xan_t18_eval_pvec_op_brs(hd, ar, exp_k, genv, None)
        )
    } else if al_eq(hd, sym("make-map")) {
        if (!(alen == 0)) {
            cons(None, "make-map takes 0 args")
        } else {
            let mk = (if (pairp(exp_k) && al_eq(head(exp_k), sym("map"))) { exp_k } else { sym("empty-map") });
            let ar = xan_st_app(st, "map-empty", sym("map-empty"), None, mk);
            cons(true, vec![vec![head(ar), mk, tail(ar)]])
        }
    } else if al_eq(hd, sym("map")) {
        if (!(al_mod(alen, 2) == 0)) {
            cons(None, "map requires an even number of key/value arguments")
        } else {
            xan_vc_eval(xan_t18_desugar_map_lit(args, vec![sym("make-map")]), env, st, genv, exp_k)
        }
    } else if (al_eq(hd, sym("has")) || al_eq(hd, sym("map-has"))) {
        if (!(alen == 2)) {
            cons(None, concat(hd.to_string(), " requires 2 args"))
        } else {
            xan_let_ok((ar(xan_vc_eval_args(args, env, st, genv)))(), xan_t18_eval_map_has_brs(hd, ar, None))
        }
    } else if (al_eq(hd, sym("get")) || al_eq(hd, sym("map-get"))) {
        if (!(alen == 2)) {
            cons(None, concat(hd.to_string(), " requires 2 args"))
        } else {
            xan_let_ok(
                (ar(xan_vc_eval_args(args, env, st, genv)))(),
                xan_t18_eval_map_get_brs(hd, ar, genv, None)
            )
        }
    } else if (al_eq(hd, sym("put")) || al_eq(hd, sym("map-put"))) {
        if (!(alen == 3)) {
            cons(None, concat(hd.to_string(), " requires 3 args"))
        } else {
            xan_let_ok(
                (ar(xan_vc_eval_args(args, env, st, genv)))(),
                xan_t18_eval_put_brs(hd, ar, exp_k, genv, None)
            )
        }
    } else if (al_eq(hd, sym("del")) || al_eq(hd, sym("map-del"))) {
        if (!(alen == 2)) {
            cons(None, concat(hd.to_string(), " requires 2 args"))
        } else {
            xan_let_ok((ar(xan_vc_eval_args(args, env, st, genv)))(), xan_t18_eval_del_brs(hd, ar, None))
        }
    } else {
        cons(
            None,
            concat("Unsupported or unmodeled op in verified contract/body: (", hd.to_string(), " ...)")
        )
    }
}

/// Follow a chain of plain type aliases to see whether a symbol resolves to a refinement shape `(Base b pred...)`.
pub fn xan_t18_rec_follow_refine(ty: Val, aliases: Val, depth: i64) -> Val {
    if (depth > 32) {
        None
    } else if (!(symbolp(ty) && (!ty.is_none()) && aliases.contains_key(string_downcase(ty.to_string())))) {
        None
    } else {
        let body = aliases.get(string_downcase(ty.to_string()));
        if (pairp(body) &&
            al_truthy(&(xan_proper_list_p(body))) &&
            (xan_proper_list_len(body) >= 3) &&
            symbolp(head(body)) &&
            al_truthy(&(xan_name_sym_p(head(tail(body))))) &&
            (!al_truthy(&(xan_t15_kw_p(head(tail(body)))))) &&
            pairp(nth(2, body))) {
            vec![head(body), head(tail(body)), tail(tail(body))]
        } else if (symbolp(body) && (!body.is_none())) {
            xan_t18_rec_follow_refine(body, aliases, al_wrap((depth + 1)))
        } else {
            None
        }
    }
}

/// Append an opaque `__xan_rest` field to open-record structs so extra keys are preserved and empty `&open` is valid.
pub fn xan_t18_rec_open_struct_fields(ri: Val, fs: Val) -> Val {
    if al_truthy(&(al_at(ri, 1))) {
        fs
    } else {
        xan_append_fast(fs, vec![vec![sym("__xan_rest"), sym("int")]])
    }
}

/// Append a trailing `0` argument for `__xan_rest` when constructing an open-record struct from a map literal.
pub fn xan_t18_rec_open_lit_args(ri: Val, args: Val) -> Val {
    if al_truthy(&(al_at(ri, 1))) {
        args
    } else {
        xan_append_fast(args, vec![0])
    }
}

/// Field types that can never hold nil (copied predicate to keep xa_verify_t18 self-contained).
// local
fn xan_t18_rec_nonnil_p(ty: Val) -> bool {
    (
        symbolp(ty) &&
        (
            (!ty.is_none()) &&
            (!((member(
                string_downcase(ty.to_string()),
                vec!["i64", "fixnum", "int", "integer", "num", "number", "f64", "str", "string", "sym", "symbol"]
            )).is_none()))
        )
    )
}

/// Emit contract clauses for refined record fields, narrowing non-nil optional keys via `(null __xan_v)` and linking
/// their presence flag on `requires` so both `get-or` and `has` discharge optional refined fields soundly.
pub fn xan_t18_rec_ref_clauses(head_2: Val, ri: Val, subj: Val, acc: Val) -> Val {
    xan_t18_rec_ref_fields(al_at(ri, 2), head_2, ri, subj, acc)
}

/// Per-field loop of `xan-t18-rec-ref-clauses`.
// local
fn xan_t18_rec_ref_fields(fs: Val, head_2: Val, ri: Val, subj: Val, acc: Val) -> Val {
    if fs.is_none() {
        acc
    } else {
        let f = head(fs);
        let kacc = xan_t15_rec_op(al_at(ri, 0), concat("k", (al_at(f, 3)).to_string()));
        let hacc = xan_t15_rec_op(al_at(ri, 0), concat("h", (al_at(f, 3)).to_string()));
        let nonnil_opt = (if (!(al_truthy(&(al_at(f, 1))))) { xan_t18_rec_nonnil_p(al_at(f, 2)) } else { None });
        let acc2 = xan_t18_rec_ref_preds(al_at(f, 5), head_2, kacc, hacc, al_at(f, 1), nonnil_opt, subj, acc);
        xan_t18_rec_ref_fields(tail(fs), head_2, ri, subj, acc2)
    }
}

/// Emit one contract clause per refinement predicate of a record field.
// local
fn xan_t18_rec_ref_preds(ps: Val, head_2: Val, kacc: Val, hacc: Val, req: bool, nonnil_opt: bool, subj: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        let g = (if al_truthy(&(req)) { xan_t15_subst_sym(head(ps), sym("__xan_fld"), vec![kacc, subj]) } else { (if al_truthy(&(nonnil_opt)) { vec![
            sym("let"),
            vec![vec![sym("__xan_v"), vec![kacc, subj]]],
            vec![
                sym("or"),
                vec![sym("null"), sym("__xan_v")],
                xan_t15_subst_sym(head(ps), sym("__xan_fld"), sym("__xan_v"))
            ]
        ] } else { vec![
            sym("or"),
            vec![sym("not"), vec![hacc, subj]],
            xan_t15_subst_sym(head(ps), sym("__xan_fld"), vec![kacc, subj])
        ] }) });
        xan_t18_rec_ref_preds(tail(ps), head_2, kacc, hacc, req, nonnil_opt, subj, cons(vec![head_2, g], acc))
    }
}

/// Look up a field record by key name in a field list.
// local
fn xan_t18_rec_find_field(fs: Val, k: String) -> Val {
    if fs.is_none() {
        None
    } else if (al_at(head(fs), 0) == k) {
        head(fs)
    } else {
        xan_t18_rec_find_field(tail(fs), k)
    }
}

/// Build projected constructor arguments from source record `__xan_src` into open destination `dst-ri`, or error string.
// local
fn xan_t18_rec_proj_args(dfs: Val, src_ri: Val, acc: Val) -> Val {
    if dfs.is_none() {
        let rest_arg = if al_truthy(&(al_at(src_ri, 1))) {
            0
        } else {
            vec![xan_t15_rec_op(al_at(src_ri, 0), "__xan_rest"), sym("__xan_src")]
        };
        xan_append_fast(reverse(acc), vec![rest_arg])
    } else {
        let df = head(dfs);
        let k = al_at(df, 0);
        let sf = xan_t18_rec_find_field(al_at(src_ri, 2), k);
        if sf.is_none() {
            if al_truthy(&(al_at(df, 1))) {
                concat("Type error: record is missing required key ", k)
            } else if (!(al_truthy(&(al_at(src_ri, 1))))) {
                concat("Type error: open record may hold key ", k, " at another type")
            } else {
                xan_t18_rec_proj_args(tail(dfs), src_ri, cons(None, cons(None, acc)))
            }
        } else if (al_truthy(&(al_at(df, 1))) && (!(al_truthy(&(al_at(sf, 1)))))) {
            concat("Type error: optional record key ", k, " cannot satisfy required key ", k)
        } else if (!(al_at(sf, 2) == al_at(df, 2))) {
            concat("Type error: record key ", k, " expects ", format_sexp(al_at(df, 2)), ", got ", format_sexp(al_at(sf, 2)))
        } else {
            let sk = vec![xan_t15_rec_op(al_at(src_ri, 0), concat("k", (al_at(sf, 3)).to_string())), sym("__xan_src")];
            let sh = if al_truthy(&(al_at(sf, 1))) {
                true
            } else {
                vec![xan_t15_rec_op(al_at(src_ri, 0), concat("h", (al_at(sf, 3)).to_string())), sym("__xan_src")]
            };
            xan_t18_rec_proj_args(tail(dfs), src_ri, (if al_truthy(&(al_at(df, 1))) { cons(sk, acc) } else { cons(sh, cons(sk, acc)) }))
        }
    }
}

/// Link a direct `smake` field read `gid` to its constructor argument `farg`, and when an optional field `(? T)`
/// holds a non-nil `T` value, link its `union-narrow` term to `farg` and mark `gid != nil`.
pub fn xan_t18_link_opt_smake(st: Val, gid: Val, farg: Val, fk: Val) -> Val {
    let s1 = xan_st_add_teq(st, gid, farg);
    if (al_truthy(&(xan_opt_kind_p(fk))) && (xan_term_kind(farg, al_at(s1, 1)) == tail(fk))) {
        let inner = tail(fk);
        let un = xan_st_app(
            s1,
            concat("union-narrow:", inner.to_string()),
            cons(sym("union-narrow"), inner),
            vec![gid],
            inner
        );
        let s2 = xan_st_add_teq(tail(un), head(un), farg);
        if al_truthy(&(xan_nonnull_validated_kind_p(inner))) {
            let nlr = xan_st_lit(s2, None, fk);
            xan_st_add_tne(tail(nlr), gid, head(nlr))
        } else {
            s2
        }
    } else {
        s1
    }
}

/// Sound width-subtyping projection of a closed or wider open record into an open record shape `dst-k`.
/// Returns `(vec t projected-expr dst-k)` on success, `(vec nil msg nil)` on type error, or `nil` when `dst-k` is closed.
pub fn xan_t18_rec_coerce_open(expr: Val, src_k: String, dst_k: String, rc: Val) -> Val {
    let src_ri = al_map_get_or(al_at(rc, 1), src_k, None);
    let dst_ri = al_map_get_or(al_at(rc, 1), dst_k, None);
    if (src_ri.is_none() || dst_ri.is_none() || al_truthy(&(al_at(dst_ri, 1)))) {
        None
    } else {
        let pargs = xan_t18_rec_proj_args(al_at(dst_ri, 2), src_ri, None);
        if stringp(pargs) {
            vec![None, pargs, None]
        } else {
            vec![
                true,
                vec![
                    sym("let"),
                    vec![vec![sym("__xan_src"), expr]],
                    cons(string_to_symbol(concat("make-", string_downcase(dst_k))), pargs)
                ],
                dst_k
            ]
        }
    }
}

