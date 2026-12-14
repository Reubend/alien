// [Alien pure view (rust) | 38 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Exact head symbol of one metadata text `(<head> ...)`, lowercased, so `__xa_impl_meta` and `__xa_impl_meta2`
/// are never confused by a prefix test.
pub fn xal_t15_meta_head(m: String) -> String {
    if ((m.len() < 2) || (!(al_at(m, 0) == 40))) {
        ""
    } else {
        string_downcase((&m[1..xal_t15_head_end(m, 1, m.len())] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    }
}

/// Index of the first space, newline or closing parenthesis at or after `i`.
pub fn xal_t15_head_end(m: String, i: i64, n: i64) -> i64 {
    if (i >= n) {
        n
    } else if al_truthy(&({
        let c = al_at(m, i);
        ((c == 32) || ((c == 10) || ((c == 9) || (c == 41))))
    })) {
        i
    } else {
        xal_t15_head_end(m, al_wrap((i + 1)), n)
    }
}

/// Tests whether a datum is a non-empty string.
pub fn xal_t15_str_p(x: Val) -> bool {
    (stringp(x) && (x.len() > 0))
}

/// Tests whether a datum is a proper list of non-empty strings.
pub fn xal_t15_strs_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else if al_truthy(&(xal_t15_str_p(head(xs)))) {
        xal_t15_strs_p(tail(xs))
    } else {
        None
    }
}

/// Tests whether every element of a list is a fixnum index below `n`.
pub fn xal_t15_idxs_p(xs: Val, n: i64) -> bool {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else if (numberp(head(xs)) && (!f64p(head(xs))) && (head(xs) >= 0) && (head(xs) < n)) {
        xal_t15_idxs_p(tail(xs), n)
    } else {
        None
    }
}

/// Validates the method tuples of a meta2 trait record: name, parameter pairs, return type, effects, contracts.
pub fn xal_t15_methods_p(ms: Val, eparams: XalStrlist) -> bool {
    if ms.is_none() {
        true
    } else if (!pairp(ms)) {
        None
    } else {
        let m = head(ms);
        if pairp(m) {
            if al_truthy(&(xal_xif_proper_list_p(m))) {
                if (xal_list_len(m) == 5) {
                    if al_truthy(&(xal_t15_str_p(nth(0, m)))) {
                        if al_truthy(&(xal_xif_trait_params_p(nth(1, m)))) {
                            if (!((nth(2, m)).is_none())) {
                                if al_truthy(&(xal_t18_method_effs_p(nth(3, m), eparams))) {
                                    if al_truthy(&((if (nth(4, m)).is_none() { true } else { xal_xif_trait_ctrs_p(nth(4, m)) }))) {
                                        xal_t15_methods_p(tail(ms), eparams)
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
}

/// Validates the supertrait slot: `("<super>" idx ...)` entries indexing the trait's own parameters.
pub fn xal_t15_supers_p(ss: Val, n: i64) -> bool {
    if ss.is_none() {
        true
    } else if (!pairp(ss)) {
        None
    } else {
        let e = head(ss);
        if pairp(e) {
            if al_truthy(&(xal_xif_proper_list_p(e))) {
                if al_truthy(&(xal_t15_str_p(head(e)))) {
                    if pairp(tail(e)) {
                        (if al_truthy(&(xal_t15_idxs_p(tail(e), n))) { xal_t15_supers_p(tail(ss), n) } else { None })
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
}

/// Validates the associated type slot `(("<assoc>" ("<bound>" ...)) ...)`.
pub fn xal_t15_assocs_p(as_: Val) -> bool {
    if as_.is_none() {
        true
    } else if (!pairp(as_)) {
        None
    } else {
        let a = head(as_);
        if pairp(a) {
            if al_truthy(&(xal_xif_proper_list_p(a))) {
                if (xal_list_len(a) == 2) {
                    if al_truthy(&(xal_t15_str_p(head(a)))) {
                        (if al_truthy(&(xal_t15_strs_p(nth(1, a)))) { xal_t15_assocs_p(tail(as_)) } else { None })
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
}

/// Validates a parsed `__xa_trait_meta2` record (mirrors `xa-trmp-valid-trait2-p` in the compiler; length 8 or 9).
pub fn xal_t15_trait2_p(f: Val) -> bool {
    let n = xal_list_len(f);
    if ((n == 8) || (n == 9)) {
        if al_truthy(&((if (n == 8) { true } else { xal_t18_trait_eff_p(nth(8, f)) }))) {
            {
                let eps = (if (n == 9) { nth(1, nth(8, f)) } else { None });
                if al_truthy(&(xal_t15_name_p(nth(1, f)))) {
                    if al_truthy(&(xal_t15_str_p(nth(2, f)))) {
                        if pairp(nth(3, f)) {
                            if al_truthy(&(xal_t15_strs_p(nth(3, f)))) {
                                if al_truthy(&(xal_t15_distinct_p(nth(3, f), HashMap::new()))) {
                                    if pairp(nth(4, f)) {
                                        if al_truthy(&(xal_t15_methods_p(nth(4, f), eps))) {
                                            if al_truthy(&(xal_t15_supers_p(nth(5, f), al_wrap((xal_list_len(nth(3, f)) + xal_list_len(eps)))))) {
                                                if (!(al_truthy(&(xal_t15_self_super_p(nth(5, f), nth(1, f)))))) {
                                                    (if al_truthy(&(xal_t15_assocs_p(nth(6, f)))) { xal_t15_strs_p(nth(7, f)) } else { None })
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
}

/// A published trait name: a non-empty string that is neither space-led (reserved) nor a keyword.
pub fn xal_t15_name_p(s: Val) -> bool {
    if al_truthy(&(xal_t15_str_p(s))) {
        ((!(al_at(s, 0) == 32)) && (!(al_at(s, 0) == 58)))
    } else {
        None
    }
}

/// Tests that no string of a list repeats (case-insensitively).
pub fn xal_t15_distinct_p(xs: Val, seen: XalStrset) -> bool {
    if xs.is_none() {
        true
    } else if seen.contains_key(string_downcase(head(xs))) {
        None
    } else {
        xal_t15_distinct_p(tail(xs), map_put(seen, string_downcase(head(xs)), true))
    }
}

/// Tests whether a supertrait slot names the trait itself.
pub fn xal_t15_self_super_p(sm: Val, tlow: String) -> bool {
    if sm.is_none() {
        None
    } else if (string_downcase(head(head(sm))) == string_downcase(tlow)) {
        true
    } else {
        xal_t15_self_super_p(tail(sm), tlow)
    }
}

/// Tests whether every declared impl variable occurs in the published patterns.
pub fn xal_t15_ivars_used_p(ivs: XalStrlist, pats: Val) -> bool {
    if ivs.is_none() {
        true
    } else if al_truthy(&(xal_t15_mentions_p(vec![pats], head(ivs)))) {
        xal_t15_ivars_used_p(tail(ivs), pats)
    } else {
        None
    }
}

/// Explicit-stack test of whether a symbol named `nm` (lowercase) occurs in a list of patterns.
pub fn xal_t15_mentions_p(stk: Val, nm: String) -> bool {
    if stk.is_none() {
        None
    } else if (symbolp(head(stk)) && (!head(stk).is_none())) {
        if (string_downcase(head(stk).to_string()) == nm) {
            true
        } else {
            xal_t15_mentions_p(tail(stk), nm)
        }
    } else if pairp(head(stk)) {
        xal_t15_mentions_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), nm)
    } else {
        xal_t15_mentions_p(tail(stk), nm)
    }
}

/// Lowercase variable names of a validated `(("<var>" "<trait>" ...) ...)` slot.
pub fn xal_t15_ivar_names(es: Val, acc: XalStrlist) -> XalStrlist {
    if es.is_none() {
        reverse(acc)
    } else {
        xal_t15_ivar_names(tail(es), cons(string_downcase(head(head(es))), acc))
    }
}

/// Validates the variable slot: each entry a non-empty proper list of non-effect, non-keyword strings.
pub fn xal_t15_ivars_p(es: Val) -> bool {
    if es.is_none() {
        true
    } else if (!pairp(es)) {
        None
    } else if (pairp(head(es)) && al_truthy(&(xal_t18_ivar_entry_p(head(es))))) {
        xal_t15_ivars_p(tail(es))
    } else {
        None
    }
}

/// Validates the patterns of an impl record: linear (each variable once), every variable declared, anchored (some
/// concrete or constructor position whenever the impl declares variables).
pub fn xal_t15_pats_p(ps: Val, ivs: XalStrlist, seen: XalStrset, anchored: Val) -> bool {
    if ps.is_none() {
        (if al_truthy(&(anchored)) { anchored } else { ivs.is_none() })
    } else if (!pairp(ps)) {
        None
    } else if al_truthy(&(xal_t15_str_p(head(ps)))) {
        xal_t15_pats_p(tail(ps), ivs, seen, true)
    } else if (symbolp(head(ps)) && (!head(ps).is_none())) {
        let v = string_downcase(head(ps).to_string());
        if al_truthy(&(xal_t15_member_p(v, ivs))) {
            if (!seen.contains_key(v)) {
                xal_t15_pats_p(tail(ps), ivs, map_put(seen, v, true), anchored)
            } else {
                None
            }
        } else {
            None
        }
    } else if (pairp(head(ps)) &&
        al_truthy(&(xal_xif_proper_list_p(head(ps)))) &&
        symbolp(head(head(ps))) &&
        pairp(tail(head(ps)))) {
        let r = xal_t15_ctor_vars(tail(head(ps)), ivs, seen);
        (if (!r.is_none()) { xal_t15_pats_p(tail(ps), ivs, tail(r), true) } else { None })
    } else {
        None
    }
}

/// Adds the distinct declared variables of one constructor pattern to `seen`, or nil when one is not a fresh
/// declared variable.
pub fn xal_t15_ctor_vars(vs: Val, ivs: XalStrlist, seen: XalStrset) -> Val {
    if vs.is_none() {
        cons(true, seen)
    } else if (!(symbolp(head(vs)) && (!head(vs).is_none()))) {
        None
    } else {
        let v = string_downcase(head(vs).to_string());
        if (seen.contains_key(v) || (!(al_truthy(&(xal_t15_member_p(v, ivs)))))) {
            None
        } else {
            xal_t15_ctor_vars(tail(vs), ivs, map_put(seen, v, true))
        }
    }
}

/// Tests whether a string is in a list.
pub fn xal_t15_member_p(s: String, xs: XalStrlist) -> bool {
    if xs.is_none() {
        None
    } else if (s == head(xs)) {
        true
    } else {
        xal_t15_member_p(s, tail(xs))
    }
}

/// Validates the binding slot `(("<assoc>" <type>) ...)`.
pub fn xal_t15_binds_p(bs: Val) -> bool {
    if bs.is_none() {
        true
    } else if (!pairp(bs)) {
        None
    } else {
        let b = head(bs);
        if pairp(b) {
            if al_truthy(&(xal_xif_proper_list_p(b))) {
                if (xal_list_len(b) == 2) {
                    if al_truthy(&(xal_t15_str_p(head(b)))) {
                        (if (!((nth(1, b)).is_none())) { xal_t15_binds_p(tail(bs)) } else { None })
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
}

/// Validates a parsed `__xa_impl_meta2` record (mirrors `xa-trmp-valid-impl2-p` in the compiler; length 6 or 7).
pub fn xal_t15_impl2_p(f: Val) -> bool {
    let n = xal_list_len(f);
    if ((n == 6) || (n == 7)) {
        if al_truthy(&(xal_t15_name_p(nth(1, f)))) {
            if pairp(nth(2, f)) {
                if al_truthy(&(xal_xif_proper_list_p(nth(2, f)))) {
                    if al_truthy(&(xal_xif_proper_list_p(nth(4, f)))) {
                        if al_truthy(&(xal_t15_ivars_p(nth(4, f)))) {
                            {
                                let ivs = xal_t15_ivar_names(nth(4, f), None);
                                if al_truthy(&(xal_t15_pats_p(nth(2, f), ivs, HashMap::new(), None))) {
                                    if al_truthy(&(xal_t15_ivars_used_p(ivs, nth(2, f)))) {
                                        if al_truthy(&(xal_xif_proper_list_p(nth(3, f)))) {
                                            if al_truthy(&(xal_xif_impl_methods_p(nth(3, f)))) {
                                                if al_truthy(&(xal_xif_proper_list_p(nth(5, f)))) {
                                                    if al_truthy(&(xal_t15_binds_p(nth(5, f)))) {
                                                        (if (n == 6) { true } else { xal_t18_impl_eff_p(nth(6, f), ivs) })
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
    } else {
        None
    }
}

/// `xal-xif-valid-meta-p` arm for Wave-T15/T18/T21 heads: meta2 records, newtype metadata, and the feature marker.
pub fn xal_xif_valid_meta2_p(h: String, m: String, f: Val) -> bool {
    if (h == "__xa_trait_meta2") {
        if al_truthy(&(string_eq_at(m, 0, "(__xa_trait_meta2 "))) {
            xal_t15_trait2_p(f)
        } else {
            None
        }
    } else if (h == "__xa_impl_meta2") {
        (if al_truthy(&(string_eq_at(m, 0, "(__xa_impl_meta2 "))) { xal_t15_impl2_p(f) } else { None })
    } else if (h == "__xa_newtype_meta") {
        xal_t21a_meta_p(m, f)
    } else if (h == "__xa_xif_feat") {
        xal_t18_feat_marker_p(m)
    } else {
        None
    }
}

/// Member names (`(name . trait)`) one meta2 trait record declares: its methods and its associated types, which
/// share one program-wide namespace, so a collision across units is caught like a method collision.
pub fn xal_t15_trait2_members(f: Val, acc: Vec<Val>) -> Vec<Val> {
    let n = (if pairp(f) { xal_list_len(f) } else { 0 });
    if (((n == 8) || (n == 9)) && stringp(nth(1, f))) {
        xal_t15_assoc_names(nth(6, f), nth(1, f), xal_t15_assoc_names(nth(4, f), nth(1, f), acc))
    } else {
        acc
    }
}

/// Pairs each associated type name of a record with its trait.
pub fn xal_t15_assoc_names(as_: Val, tname: String, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(as_)) {
        acc
    } else {
        xal_t15_assoc_names(tail(as_), tname, if (pairp(head(as_)) && stringp(head(head(as_)))) {
            cons(cons(head(head(as_)), tname), acc)
        } else {
            acc
        })
    }
}

/// One impl target of a unit: `(vec trait patterns display unit-index)`, or nil for a record that names none.
/// A Wave-T11 record contributes its single type (concrete) or constructor (a constructor pattern).
pub fn xal_t15_impl_target(m: String, idx: i64) -> Val {
    let h = xal_t15_meta_head(m);
    let r = (if ((h == "__xa_impl_meta") || (h == "__xa_impl_meta2")) { try_parse_lisp(m) } else { None });
    let f = if (al_truthy(&(r)) && al_eq(al_at(r, 0), sym("ok")) && pairp(al_at(r, 1))) {
        head(al_at(r, 1))
    } else {
        None
    };
    if (!(pairp(f) && (xal_list_len(f) >= 3) && stringp(nth(1, f)))) {
        None
    } else if (h == "__xa_impl_meta2") {
        vec![nth(1, f), nth(2, f), xal_t15_pats_show(nth(2, f), None), idx]
    } else if (!(stringp(nth(2, f)))) {
        None
    } else if (xal_list_len(f) == 5) {
        vec![
            nth(1, f),
            vec![vec![string_to_symbol(nth(2, f)), sym("__xal_any")]],
            concat("(", nth(2, f), " ...)"),
            idx
        ]
    } else {
        vec![nth(1, f), vec![nth(2, f)], nth(2, f), idx]
    }
}

/// Display of a published pattern tuple in diagnostics, `(i64 str)` / `((pair a b) str)`.
pub fn xal_t15_pats_show(ps: Val, acc: XalStrlist) -> String {
    if (!pairp(ps)) {
        concat("(", string_join(reverse(acc), " "), ")")
    } else {
        xal_t15_pats_show(tail(ps), cons((if stringp(head(ps)) { head(ps) } else { format_sexp(head(ps)) }), acc))
    }
}

/// Tests whether two published patterns unify: a variable symbol with anything, two key strings iff equal, two
/// constructor patterns iff their heads (and, when known, arities) agree; a key string never unifies with a
/// constructor pattern (a concrete impl target is a named type).
pub fn xal_t15_pat_unify_p(p: Val, q: Val) -> bool {
    if (symbolp(p) || symbolp(q)) {
        true
    } else if (stringp(p) && stringp(q)) {
        (p == q)
    } else if (pairp(p) && pairp(q)) {
        (
            (string_downcase(head(p).to_string()) == string_downcase(head(q).to_string())) &&
            (
                al_eq(xal_t15_nth1(p), sym("__xal_any")) ||
                (al_eq(xal_t15_nth1(q), sym("__xal_any")) || (xal_list_len(p) == xal_list_len(q)))
            )
        )
    } else {
        None
    }
}

/// Second element of a list, or nil.
pub fn xal_t15_nth1(x: Val) -> Val {
    if (pairp(x) && pairp(tail(x))) {
        head(tail(x))
    } else {
        None
    }
}

/// Tests whether two pattern tuples overlap position-wise.
pub fn xal_t15_overlap_p(ps: Val, qs: Val) -> bool {
    if (ps.is_none() && qs.is_none()) {
        true
    } else if ((!pairp(ps)) || (!pairp(qs))) {
        None
    } else if al_truthy(&(xal_t15_pat_unify_p(head(ps), head(qs)))) {
        xal_t15_overlap_p(tail(ps), tail(qs))
    } else {
        None
    }
}

/// Compares one target against every earlier target of the same trait from a different unit.
pub fn xal_t15_overlap_one(tg: Val, prev: Vec<Val>, paths: XalStrlist) -> Val {
    if prev.is_none() {
        None
    } else if ((al_at(tg, 0) == al_at(head(prev), 0)) &&
        (!(al_at(tg, 3) == al_at(head(prev), 3))) &&
        al_truthy(&(xal_t15_overlap_p(al_at(tg, 1), al_at(head(prev), 1))))) {
        concat("Link error: overlapping impls of trait ", al_at(tg, 0), ": ", al_at(head(prev), 2), " in ", nth(al_at(head(prev), 3), paths), " and ", al_at(tg, 2), " in ", nth(al_at(tg, 3), paths))
    } else {
        xal_t15_overlap_one(tg, tail(prev), paths)
    }
}

/// Walks every impl record of one unit against the targets collected so far; returns `(error . targets)`.
pub fn xal_t15_overlap_unit(ms: XalStrlist, idx: i64, prev: Vec<Val>, paths: XalStrlist) -> Val {
    if ms.is_none() {
        cons(None, prev)
    } else {
        let tg = xal_t15_impl_target(head(ms), idx);
        if tg.is_none() {
            xal_t15_overlap_unit(tail(ms), idx, prev, paths)
        } else {
            let e = xal_t15_overlap_one(tg, prev, paths);
            if al_truthy(&(e)) {
                cons(e, prev)
            } else {
                xal_t15_overlap_unit(tail(ms), idx, cons(tg, prev), paths)
            }
        }
    }
}

/// Manifest-wide coherence: applies the overlap test to every pair of impl records of one trait published by
/// different units (concrete vs concrete, concrete vs pattern, pattern vs pattern). Returns an error string or nil.
pub fn xal_t15_overlap_check(i: i64, n: i64, imap: XalIdxvecmap, paths: XalStrlist, prev: Vec<Val>) -> Val {
    if (i >= n) {
        None
    } else {
        let r = xal_t15_overlap_unit(al_at(imap.get(i), 1), i, prev, paths);
        if al_truthy(&(head(r))) {
            head(r)
        } else {
            xal_t15_overlap_check(al_wrap((i + 1)), n, imap, paths, tail(r))
        }
    }
}

/// Wave-T15 linker checks: well-formed meta2 records and the feature marker accepted, malformed ones (wrong slot
/// counts, a non-linear or unanchored pattern, an out-of-range supertrait index, an undeclared variable, a bad
/// binding, a capitalized head) rejected; exact head matching; associated types counted as trait members; and the
/// manifest-wide overlap pass rejecting concrete vs pattern and pattern vs pattern overlaps across units only.
pub fn xal_run_self_test_t15() -> Option<String> {
    let tr2 = "(__xa_trait_meta2 \"convert\" \"Convert\" (\"a\" \"b\") ((\"convert\" ((\"x\" a)) b nil nil)) () () ())";
    let seq2 = "(__xa_trait_meta2 \"seq\" \"Seq\" (\"c\") ((\"seq-len\" ((\"xs\" c)) i64 nil nil)) () ((\"elem\" (\"show\"))) (\"seq-len\"))";
    let im2 = "(__xa_impl_meta2 \"convert\" (\"i64\" \"str\") ((\"convert\" \"__xat_impl_convert_i64__str_convert\")) () ())";
    let pm2 = "(__xa_impl_meta2 \"convert\" ((pair a b) \"str\") ((\"convert\" \"__xat_bimpl_convert_pair__str_convert\")) ((\"a\" \"show\") (\"b\")) ())";
    let bl2 = "(__xa_impl_meta2 \"convert\" (a \"str\") () ((\"a\")) ())";
    let sb2 = "(__xa_impl_meta2 \"seq\" ((list a)) () ((\"a\")) ((\"elem\" a)))";
    let bad = vec![
        "(__xa_trait_meta2 \"convert\" \"Convert\" (\"a\" \"b\") ((\"convert\" ((\"x\" a)) b nil nil)) ((\"s\" 2)) () ())",
        "(__xa_trait_meta2 \"convert\" \"Convert\" () ((\"convert\" ((\"x\" a)) b nil nil)) () () ())",
        "(__xa_trait_meta2 \"convert\" \"Convert\" (\"a\") ((\"convert\" ((\"x\" a)) b nil)) () () ())",
        "(__xa_impl_meta2 \"convert\" ((pair a a) \"str\") () ((\"a\")) ())",
        "(__xa_impl_meta2 \"convert\" (a b) () ((\"a\") (\"b\")) ())",
        "(__xa_impl_meta2 \"convert\" (z \"str\") () ((\"a\")) ())",
        "(__xa_impl_meta2 \"seq\" ((list a)) () ((\"a\")) ((\"elem\")))",
        "(__XA_IMPL_META2 \"convert\" (\"i64\" \"str\") () () ())",
        "(__xa_xif_feat \"t16\")"
    ];
    let paths = vec!["a.xao", "b.xao", "c.xao"];
    let imap = map_put(map_put(map_put(HashMap::new(), 0, vec![None, vec![tr2, pm2]]), 1, vec![None, vec![im2]]), 2, vec![None, vec![bl2]]);
    if (!(al_truthy(&(xal_xif_valid_meta_p(tr2))) &&
        al_truthy(&(xal_xif_valid_meta_p(seq2))) &&
        al_truthy(&(xal_xif_valid_meta_p(im2))) &&
        al_truthy(&(xal_xif_valid_meta_p(pm2))) &&
        al_truthy(&(xal_xif_valid_meta_p(bl2))) &&
        al_truthy(&(xal_xif_valid_meta_p(sb2))) &&
        al_truthy(&(xal_xif_valid_meta_p("(__xa_xif_feat \"t15\")"))))) {
        "Self-test failed: XIF1 rejected a well-formed Wave-T15 meta2 record or the feature marker"
    } else if al_truthy(&(xal_st_any_valid_meta_p(bad))) {
        "Self-test failed: XIF1 accepted a malformed Wave-T15 meta2 record"
    } else if (!((xal_t15_meta_head(im2) == "__xa_impl_meta2") &&
        (xal_t15_meta_head("(__xa_impl_meta \"ord\" \"i64\" ())") == "__xa_impl_meta") &&
        xal_xif_meta_dup_key(im2).is_none())) {
        "Self-test failed: Wave-T15 exact head matching"
    } else if (!(xal_xif_trait_methods_of(vec![seq2], None) == vec![cons("elem", "seq"), cons("seq-len", "seq")])) {
        "Self-test failed: associated types are not counted as trait members"
    } else if (!(al_truthy(&(xal_st_has_p(
        xal_t15_overlap_check(0, 3, imap, paths, None),
        "overlapping impls of trait convert: (i64 str) in b.xao"
    ))))) {
        "Self-test failed: a concrete impl overlapping a parameterized impl of another unit was accepted"
    } else if (!(al_truthy(&(xal_st_has_p(
        xal_t15_overlap_check(0, 3, map_put(imap, 1, vec![None, None]), paths, None),
        "in c.xao"
    ))))) {
        "Self-test failed: two parameterized impls overlapping across units were accepted"
    } else if (!((xal_t15_overlap_check(0, 1, imap, paths, None)).is_none())) {
        "Self-test failed: impls of one unit were reported by the manifest-wide overlap pass"
    } else if (!(al_truthy(&(xal_t15_where_p(vec![
        vec![sym("seq"), sym("c")],
        vec![sym("="), vec![sym("elem"), sym("c")], vec![sym("f64-vec"), 4]]
    ]))))) {
        "Self-test failed: XIF1 rejected a length-indexed vector type in a :where constraint"
    } else if (al_truthy(&(xal_t15_where_p(vec![vec![sym("="), vec![sym("elem"), sym("c")], vec![sym("f64-vec"), -1]]]))) ||
        al_truthy(&(xal_t15_where_p(vec![vec![sym("="), vec![sym("elem"), sym("c")], vec![sym("f64-vec"), 1.5]]])))) {
        "Self-test failed: XIF1 accepted a negative or floating-point literal in a :where constraint"
    } else {
        None
    }
}

/// A `:where` constraint tail of a published template header (Wave-T15): at least one constraint, each a proper
/// list `(Trait T ...)` or `(= (Assoc T ...) T)` of type expressions (mirrors `xa-trmp-tgx-where-p`).
pub fn xal_t15_where_p(cs: Val) -> bool {
    (if pairp(cs) { xal_t15_cons_p(cs) } else { None })
}

/// Each constraint of a `:where` tail.
pub fn xal_t15_cons_p(cs: Val) -> bool {
    if cs.is_none() {
        true
    } else if (pairp(cs) &&
        pairp(head(cs)) &&
        al_truthy(&(xal_xif_proper_list_p(head(cs)))) &&
        symbolp(head(head(cs))) &&
        (!head(head(cs)).is_none()) &&
        pairp(tail(head(cs))) &&
        al_truthy(&(xal_t15_tyx_p(vec![tail(head(cs))])))) {
        xal_t15_cons_p(tail(cs))
    } else {
        None
    }
}

/// Explicit-stack test that a list of type expressions holds only symbols, non-negative integers and proper lists
/// (accepting length-indexed vector counts such as `(f64-vec 4)` in `:where` constraints).
pub fn xal_t15_tyx_p(stk: Val) -> bool {
    if stk.is_none() {
        true
    } else if head(stk).is_none() {
        xal_t15_tyx_p(tail(stk))
    } else if symbolp(head(stk)) {
        xal_t15_tyx_p(tail(stk))
    } else if (numberp(head(stk)) && (!f64p(head(stk))) && (head(stk) >= 0)) {
        xal_t15_tyx_p(tail(stk))
    } else if (pairp(head(stk)) && al_truthy(&(xal_xif_proper_list_p(head(stk))))) {
        xal_t15_tyx_p(xal_t15_app(head(stk), tail(stk)))
    } else {
        None
    }
}

/// `xs` followed by `ys`.
pub fn xal_t15_app(xs: Val, ys: Val) -> Val {
    if xs.is_none() {
        ys
    } else {
        xal_t15_app_rev(reverse(xs), ys)
    }
}

/// Prepends the reversed list `rx` onto `ys`.
pub fn xal_t15_app_rev(rx: Val, ys: Val) -> Val {
    if rx.is_none() {
        ys
    } else {
        xal_t15_app_rev(tail(rx), cons(head(rx), ys))
    }
}

