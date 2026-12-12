// [Alien pure view (rust) | 173 fns, 0 structs | 0 effectful]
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

/// Recognize any one-argument (quote X) form in type position so a non-symbol datum such as '3 or '(a b) is
/// diagnosed as a bad singleton symbol type instead of falling through to the generic invalid-type message.
/// Wave-T12 resource bounds. A closed symbol union is sorted by insertion and a refinement's predicates each
/// become a contract clause, so both are quadratic in the pipeline downstream: cap them so a pathological
/// annotation fails closed with a clear message instead of running the verifier out of time.
pub fn xan_t12_max_union_arms() -> Val {
    512
}

/// Longest chain of refinement aliases that may be closed over, matching the depth cap alien-lean and
/// alien-opt already apply to alias chains.
pub fn xan_t12_max_ref_depth() -> Val {
    32
}

/// Most predicates one refinement may declare, each of which becomes its own implicit contract clause.
pub fn xan_t12_max_ref_preds() -> Val {
    64
}

pub fn xan_t12_quoted_p(x: Val) -> Val {
    if pairp(x) {
        if al_truthy(&(xan_proper_list_p(x))) {
            (al_eq(head(x), sym("quote")) && (xan_proper_list_len(tail(x)) == 1))
        } else {
            None
        }
    } else {
        None
    }
}

/// A singleton symbol literal type 'ok: a quoted real symbol with a non-empty name, never nil, t, a list, a
/// string or a number, matching the Wave-T12 grammar lock.
pub fn xan_t12_symlit_p(x: Val) -> Val {
    if al_truthy(&(xan_t12_quoted_p(x))) {
        if al_truthy(&(xan_name_sym_p(head(tail(x))))) {
            (head(tail(x)).to_string().len() > 0)
        } else {
            None
        }
    } else {
        None
    }
}

/// Member name of a singleton symbol literal type, case-folded exactly as the reader interns symbols.
pub fn xan_t12_symlit_name(x: Val) -> Val {
    string_downcase(head(tail(x)).to_string())
}

/// True when at least one arm of a union is a quoted form, which switches the union onto the singleton-symbol path.
pub fn xan_t12_any_quoted_p(xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xan_t12_quoted_p(head(xs)))) {
        true
    } else {
        xan_t12_any_quoted_p(tail(xs))
    }
}

/// True when every quoted arm of a union is a well-formed singleton symbol literal; non-quoted arms pass through.
pub fn xan_t12_quoted_arms_ok_p(xs: Val) -> Val {
    if (!pairp(xs)) {
        true
    } else if (al_truthy(&(xan_t12_quoted_p(head(xs)))) && (!al_truthy(&(xan_t12_symlit_p(head(xs)))))) {
        None
    } else {
        xan_t12_quoted_arms_ok_p(tail(xs))
    }
}

/// Collect the sorted de-duplicated member names of a type's singleton symbol arms, failing closed on a repeat so
/// a union can never silently drop an arm.
pub fn xan_t12_symlit_names(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        cons(true, acc)
    } else if (xan_proper_list_len(acc) > xan_t12_max_union_arms()) {
        cons(
            None,
            concat("Singleton symbol union exceeds the ", xan_t12_max_union_arms().to_string(), " arm cap")
        )
    } else if (!al_truthy(&(xan_t12_symlit_p(head(xs))))) {
        xan_t12_symlit_names(tail(xs), acc)
    } else {
        let nm = xan_t12_symlit_name(head(xs));
        if al_truthy(&(member(nm, acc))) {
            cons(None, concat("Duplicate singleton symbol union arm '", nm, "'"))
        } else {
            xan_t12_symlit_names(tail(xs), xan_insert_str_sorted(nm, acc))
        }
    }
}

/// Drop the singleton symbol arms of a union so the pre-existing ordinary member validator sees only ordinary types.
pub fn xan_t12_drop_quoted(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        xan_t12_drop_quoted(tail(xs), (if al_truthy(&(xan_t12_quoted_p(head(xs)))) { acc } else { cons(head(xs), acc) }))
    }
}

/// Gate the singleton symbol arms of a (or ...) type: every quoted arm must be a real symbol literal, the arms
/// must be pairwise distinct, and they are only admitted where the caller discharges the membership fact
/// (parameter, return, field and alias positions, never nested inside a container).
pub fn xan_t12_or_symlits_ok_p(xs: Val, allow_symlit: Val) -> Val {
    if (!al_truthy(&(xan_t12_any_quoted_p(xs)))) {
        true
    } else {
        if (!allow_symlit.is_none()) {
            if al_truthy(&(xan_t12_quoted_arms_ok_p(xs))) {
                (!((head(xan_t12_symlit_names(xs, None))).is_none()))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True for a type expression that is exactly a CLOSED singleton symbol union: 'ok, or an (or ...) whose arms are
/// all singleton symbol literals. Only a closed union carries a membership fact and drives case exhaustiveness.
pub fn xan_t12_closed_symset_type_p(ty: Val) -> Val {
    if al_truthy(&(xan_t12_symlit_p(ty))) {
        true
    } else if (pairp(ty) &&
        al_truthy(&(xan_proper_list_p(ty))) &&
        symbolp(head(ty)) &&
        (string_downcase(head(ty).to_string()) == "or") &&
        (xan_proper_list_len(tail(ty)) >= 2)) {
        if al_truthy(&(xan_t12_quoted_arms_ok_p(tail(ty)))) {
            (
                (xan_t12_drop_quoted(tail(ty), None)).is_none() &&
                (!((head(xan_t12_symlit_names(tail(ty), None))).is_none()))
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Sorted de-duplicated member names of a closed singleton symbol type, or nil when the type is not one.
pub fn xan_t12_closed_symset_names(ty: Val) -> Val {
    if al_truthy(&(xan_t12_symlit_p(ty))) {
        vec![xan_t12_symlit_name(ty)]
    } else if al_truthy(&(xan_t12_closed_symset_type_p(ty))) {
        let r = xan_t12_symlit_names(tail(ty), None);
        if head(r).is_none() {
            None
        } else {
            tail(r)
        }
    } else {
        None
    }
}

/// Build the internal singleton-symbol-union kind from an already sorted de-duplicated member-name list.
pub fn xan_t12_symset_kind(names: Val) -> Val {
    if names.is_none() {
        None
    } else {
        cons(sym("symset"), names)
    }
}

/// True for a singleton-symbol-union semantic kind: declared `(symset "a" ...)` or inferred/narrowed `(symset-inf "a" ...)`.
pub fn xan_t12_symset_k_p(k: Val) -> Val {
    (
        pairp(k) &&
        (
            (al_eq(head(k), sym("symset")) || al_eq(head(k), sym("symset-inf"))) &&
            (pairp(tail(k)) && stringp(head(tail(k))))
        )
    )
}

/// True when a singleton-symbol-union kind comes from inference or flow narrowing rather than a declared annotation.
pub fn xan_t12_symset_inf_p(k: Val) -> Val {
    (pairp(k) && (al_eq(head(k), sym("symset-inf")) && (pairp(tail(k)) && stringp(head(tail(k))))))
}

/// A singleton-symbol-union value is exactly a symbol at runtime, so every runtime value-shape query views one as
/// a plain sym; the closed membership refinement rides on the implicit requires fact, never on the runtime shape.
pub fn xan_t12_sym_view(k: Val) -> Val {
    if al_truthy(&(xan_t12_symset_k_p(k))) {
        sym("sym")
    } else {
        k
    }
}

/// Semantic kind of a quoted symbol literal VALUE: an inferred singleton set holding that symbol, so a literal
/// flows into a declared singleton or closed-union type while staying open under a catch-all `case`.
pub fn xan_t12_sym_lit_kind(qv: Val) -> Val {
    if al_truthy(&(xan_name_sym_p(qv))) {
        cons(sym("symset-inf"), vec![string_downcase(qv.to_string())])
    } else {
        sym("sym")
    }
}

/// True when every member of one sorted name list also appears in the other, the only direction along which a
/// singleton symbol union flows into another.
pub fn xan_t12_names_subset_p(as_: Val, bs: Val) -> Val {
    if as_.is_none() {
        true
    } else if al_truthy(&(member(head(as_), bs))) {
        xan_t12_names_subset_p(tail(as_), bs)
    } else {
        None
    }
}

/// Collect the member names of every symset kind in a flattened union member list, merged and sorted.
pub fn xan_t12_collect_symset_names(ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else if al_truthy(&(xan_t12_symset_k_p(head(ks)))) {
        xan_t12_collect_symset_names(tail(ks), xan_t12_merge_names(tail(head(ks)), acc))
    } else {
        xan_t12_collect_symset_names(tail(ks), acc)
    }
}

/// Fold one sorted name list into another, keeping the result sorted and de-duplicated.
pub fn xan_t12_merge_names(ns: Val, acc: Val) -> Val {
    if ns.is_none() {
        acc
    } else {
        xan_t12_merge_names(tail(ns), xan_insert_str_sorted(head(ns), acc))
    }
}

/// Drop every symset member from a flattened union member list, preserving the order of the ordinary members.
pub fn xan_t12_drop_symsets(ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        xan_t12_drop_symsets(tail(ks), (if al_truthy(&(xan_t12_symset_k_p(head(ks)))) { acc } else { cons(head(ks), acc) }))
    }
}

/// Merge every singleton-symbol member of a flattened union into ONE symset kind, so a closed union collapses to a
/// single symset and a mixed union such as (or 'ok str) keeps exactly one symset member beside its ordinary ones.
pub fn xan_t12_merge_symsets(ks: Val) -> Val {
    let names = xan_t12_collect_symset_names(ks, None);
    if names.is_none() {
        ks
    } else {
        cons(cons(sym("symset"), names), xan_t12_drop_symsets(ks, None))
    }
}

/// Build the eq test one union arm contributes to a subject's membership fact.
pub fn xan_t12_sym_eq(subj: Val, nm: Val) -> Val {
    vec![sym("eq"), subj, vec![sym("quote"), string_to_symbol(nm)]]
}

/// Build the per-arm eq tests of a closed union's membership fact, in sorted member order.
pub fn xan_t12_sym_eqs(subj: Val, names: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        xan_t12_sym_eqs(subj, tail(names), cons(xan_t12_sym_eq(subj, head(names)), acc))
    }
}

/// Build the membership fact a closed singleton symbol type asserts about a subject term: a single eq test, or the
/// disjunction of the eq tests of the union's arms. This is the whole proof content of feature #4.
pub fn xan_t12_symset_fact(subj: Val, names: Val) -> Val {
    if names.is_none() {
        None
    } else if tail(names).is_none() {
        xan_t12_sym_eq(subj, head(names))
    } else {
        cons(sym("or"), xan_t12_sym_eqs(subj, names, None))
    }
}

/// Membership fact contributed by one declared type when it is a closed singleton symbol type, else nil.
pub fn xan_t12_symset_type_fact(ty: Val, subj: Val) -> Val {
    let ns = xan_t12_closed_symset_names(ty);
    if ns.is_none() {
        None
    } else {
        xan_t12_symset_fact(subj, ns)
    }
}

/// Collect, in parameter order, the membership facts a pure function's singleton symbol parameter types assume,
/// mirroring the literal length index: the entry guard establishes them, so assuming them is sound.
pub fn xan_t12_symset_param_facts(names: Val, types: Val, acc: Val) -> Val {
    if (names.is_none() || types.is_none()) {
        reverse(acc)
    } else {
        let f = xan_t12_symset_type_fact(head(types), head(names));
        xan_t12_symset_param_facts(tail(names), tail(types), (if f.is_none() { acc } else { cons(f, acc) }))
    }
}

/// Build the membership obligation a singleton symbol return type adds, so the result is PROVEN to be a member of
/// the declared union rather than assumed.
pub fn xan_t12_symset_ret_ens(ty: Val) -> Val {
    let f = xan_t12_symset_type_fact(ty, sym("result"));
    if f.is_none() {
        None
    } else {
        vec![f]
    }
}

/// True for a case clause head that is the catch-all marker t or else, which always satisfies coverage.
pub fn xan_t12_case_default_p(keys: Val) -> Val {
    (al_eq(keys, sym("else")) || al_eq(keys, true))
}

/// Normalize one case clause head into its list of literal key datums, matching the reader's key-list form.
pub fn xan_t12_case_key_list(keys: Val) -> Val {
    if pairp(keys) {
        keys
    } else if keys.is_none() {
        None
    } else {
        vec![keys]
    }
}

/// True when any clause of a case is the t/else catch-all.
pub fn xan_t12_case_has_default_p(cls: Val) -> Val {
    if (!pairp(cls)) {
        None
    } else if (pairp(head(cls)) && al_truthy(&(xan_t12_case_default_p(head(head(cls)))))) {
        true
    } else {
        xan_t12_case_has_default_p(tail(cls))
    }
}

/// Reject every case key that can never match a symbol-kinded scrutinee. A quoted key is the two-element LIST
/// (quote s) at runtime (case keys are unevaluated datums), so it never equals a symbol: it is named explicitly so
/// the author writes the bare key instead of getting a vacuously unreachable arm.
pub fn xan_t12_case_check_keys(ks: Val, names: Val) -> Val {
    if (!pairp(ks)) {
        cons(true, None)
    } else if al_truthy(&(xan_t12_quoted_p(head(ks)))) {
        cons(
            None,
            concat("Quoted-symbol case key ", head(ks).to_string(), " can never match a symbol scrutinee (case keys are literal datums, so it is the list (quote ", head(tail(head(ks))).to_string(), ")); write the bare key (", head(tail(head(ks))).to_string(), " ...)")
        )
    } else if (!symbolp(head(ks))) {
        cons(None, concat("Case key ", head(ks).to_string(), " can never match a symbol scrutinee"))
    } else if ((!names.is_none()) && (!(al_truthy(&(member(string_downcase(head(ks).to_string()), names)))))) {
        cons(
            None,
            concat("Unreachable case arm: key '", head(ks).to_string(), "' is not a member of the closed symbol union of the scrutinee")
        )
    } else {
        xan_t12_case_check_keys(tail(ks), names)
    }
}

/// Validate every non-default clause of a case over a symbol-kinded scrutinee and accumulate the covered members.
pub fn xan_t12_case_scan_clauses(cls: Val, names: Val, cov: Val) -> Val {
    if (!pairp(cls)) {
        cons(true, cov)
    } else {
        let cl = head(cls);
        if ((!pairp(cl)) || al_truthy(&(xan_t12_case_default_p(head(cl))))) {
            xan_t12_case_scan_clauses(tail(cls), names, cov)
        } else {
            xan_let_ok(
                (_k(xan_t12_case_check_keys(xan_t12_case_key_list(head(cl)), names)))(),
                xan_t12_case_scan_clauses(tail(cls), names, xan_t12_case_add_cov(xan_t12_case_key_list(head(cl)), cov))
            )
        }
    }
}

/// Record the union members one clause's key list covers.
pub fn xan_t12_case_add_cov(ks: Val, cov: Val) -> Val {
    if (!pairp(ks)) {
        cov
    } else {
        xan_t12_case_add_cov(tail(ks), (if symbolp(head(ks)) { cons(string_downcase(head(ks).to_string()), cov) } else { cov }))
    }
}

/// Name the first member of a closed union no arm covers, or nil when the case is exhaustive.
pub fn xan_t12_case_missing(names: Val, cov: Val) -> Val {
    if names.is_none() {
        None
    } else if al_truthy(&(member(head(names), cov))) {
        xan_t12_case_missing(tail(names), cov)
    } else {
        head(names)
    }
}

/// Enforce feature #4's case rules on a scrutinee of symbol kind: declared 2+ member unions keep the
/// unreachable-arm check even under a `t`/`else` catch-all, while inferred/narrowed unions (`symset-inf`) and
/// lone singletons stay open under a catch-all (still rejecting quoted keys and enforcing coverage without one).
pub fn xan_t12_case_symset_check(cls: Val, sk: Val) -> Val {
    let k = xan_strip_utd(sk);
    if al_truthy(&(xan_t12_symset_k_p(k))) {
        let hasdef = xan_t12_case_has_default_p(cls);
        let isopen = if al_truthy(&(hasdef)) {
            al_or(xan_t12_symset_inf_p(k), || (!pairp(tail(tail(k)))))
        } else {
            None
        };
        let chk_names = (if al_truthy(&(isopen)) { None } else { tail(k) });
        xan_let_ok(
            (cv(xan_t12_case_scan_clauses(cls, chk_names, None)))(),
            {
                let miss = (if al_truthy(&(hasdef)) { None } else { xan_t12_case_missing(tail(k), cv) });
                if miss.is_none() {
                    cons(true, None)
                } else {
                    cons(
                        None,
                        concat("Non-exhaustive case over closed symbol union: no arm covers '", miss, "' and there is no t/else arm")
                    )
                }
            }
        )
    } else if al_eq(k, sym("sym")) {
        xan_t12_case_scan_clauses(cls, None, None)
    } else {
        cons(true, None)
    }
}

/// Drop one symbol name from a sorted symset member list, used by false-branch `(eq x 'nm)` narrowing.
pub fn xan_t12_drop_sym_name(ms: Val, nm: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else if (head(ms) == nm) {
        xan_t12_drop_sym_name(tail(ms), nm, acc)
    } else {
        xan_t12_drop_sym_name(tail(ms), nm, cons(head(ms), acc))
    }
}

/// Narrow one symbol-kinded variable binding under `(eq v 'nm)` / `(equal v 'nm)` and branch polarity.
pub fn xan_t12_narrow_sym_kind(k: Val, nm: Val, polarity: Val) -> Val {
    let utd = xan_utd_p(k);
    let bk = xan_strip_utd(k);
    let isopt = (pairp(bk) && al_eq(head(bk), sym("opt")));
    let in_ = (if al_truthy(&(isopt)) { tail(bk) } else { bk });
    if al_truthy(&(xan_t12_symset_k_p(in_))) {
        let ms = tail(in_);
        if al_truthy(&(polarity)) {
            if al_truthy(&(member(nm, ms))) {
                let nk = vec![sym("symset-inf"), nm];
                if al_truthy(&(utd)) {
                    cons(sym("utd"), nk)
                } else {
                    nk
                }
            } else {
                k
            }
        } else {
            let rest = xan_t12_drop_sym_name(ms, nm, None);
            if rest.is_none() {
                k
            } else {
                let nk0 = cons(sym("symset-inf"), rest);
                let nk1 = (if al_truthy(&(isopt)) { cons(sym("opt"), nk0) } else { nk0 });
                if al_truthy(&(utd)) {
                    cons(sym("utd"), nk1)
                } else {
                    nk1
                }
            }
        }
    } else if (al_truthy(&(polarity)) && al_eq(in_, sym("sym"))) {
        let nk = vec![sym("symset-inf"), nm];
        if al_truthy(&(utd)) {
            cons(sym("utd"), nk)
        } else {
            nk
        }
    } else {
        k
    }
}

/// Narrow a local variable in `(env . state)` pairs through an `(eq v 's)` / `(equal 's v)` test.
pub fn xan_t12_narrow_sym_eq_ests(a: Val, b: Val, polarity: Val, ests: Val, acc: Val) -> Val {
    let v = (if (symbolp(a) && al_truthy(&(xan_t12_symlit_p(b)))) { a } else { (if (symbolp(b) && al_truthy(&(xan_t12_symlit_p(a)))) { b } else { None }) });
    let nm = (if (symbolp(a) && al_truthy(&(xan_t12_symlit_p(b)))) { xan_t12_symlit_name(b) } else { (if (symbolp(b) && al_truthy(&(xan_t12_symlit_p(a)))) { xan_t12_symlit_name(a) } else { None }) });
    if (v.is_none() || nm.is_none()) {
        ests
    } else {
        xan_t12_narrow_sym_eq_loop(v, nm, polarity, ests, acc)
    }
}

/// Worker rewriting `v`'s kind in each `(env . state)` pair.
pub fn xan_t12_narrow_sym_eq_loop(v: Val, nm: Val, polarity: Val, ests: Val, acc: Val) -> Val {
    if ests.is_none() {
        reverse(acc)
    } else {
        let es = head(ests);
        let env = head(es);
        let st = tail(es);
        if (!env.contains_key(v)) {
            xan_t12_narrow_sym_eq_loop(v, nm, polarity, tail(ests), cons(es, acc))
        } else {
            let bk = env.get(v);
            let nk = xan_t12_narrow_sym_kind(tail(bk), nm, polarity);
            xan_t12_narrow_sym_eq_loop(v, nm, polarity, tail(ests), cons(cons(map_put(env, v, cons(head(bk), nk)), st), acc))
        }
    }
}

/// Every implicit entry assumption a pure function's parameter types contribute, in declaration order: the
/// Wave-T9B literal length indexes first, then the Wave-T12 singleton symbol memberships.
pub fn xan_t12_implicit_param_facts(names: Val, types: Val) -> Val {
    xan_append_fast(
        xan_tylen_param_facts(names, types, None),
        xan_t12_symset_param_facts(names, types, None)
    )
}

/// Every implicit return obligation a function's return type contributes, so each is PROVEN, never assumed.
pub fn xan_t12_implicit_ret_ens(ty: Val) -> Val {
    xan_append_fast(xan_tylen_ret_ens(ty), xan_t12_symset_ret_ens(ty))
}

/// Term kinds the kernel compares structurally must never distinguish a closed singleton symbol union or refined
/// ADT type argument from the runtime kind it refines: the refinement lives in path hypotheses, never in a term's
/// runtime kind, so refined and unrefined values stay congruent in the SMT term table.
pub fn xan_t12_term_kind_view(k: Val) -> Val {
    if al_truthy(&(xan_t12_symset_k_p(k))) {
        sym("sym")
    } else if al_truthy(&(xan_t12_ref_k_p(k))) {
        xan_t12_term_kind_view(head(tail(k)))
    } else if (!pairp(k)) {
        k
    } else {
        cons(xan_t12_term_kind_view(head(k)), xan_t12_term_kind_view(tail(k)))
    }
}

/// A length slot the verifier admits in a validated type: today's literal index, or a Wave-T12 length VARIABLE
/// bound by the enclosing generic def/def- header. A free symbol is rejected, so no length is ever unanchored.
pub fn xan_t12_tylen_slot_p(x: Val, tp_set: Val) -> Val {
    al_or(
        xan_tylen_lit_p(x),
        || al_or(
            if al_truthy(&(xan_name_sym_p(x))) {
                ((!tp_set.is_none()) && tp_set.contains_key(x))
            } else {
                None
            },
            || xan_t21c_lin_slot_p(x, tp_set)
        )
    )
}

/// Length slot as seen when canonicalizing an ALREADY VALIDATED type into a kind, where the binding scope is no
/// longer available: the length never enters the kind, so admitting any bound name here loses nothing.
pub fn xan_t12_tylen_slot_k_p(x: Val) -> Val {
    al_or(xan_tylen_lit_p(x), || al_or(xan_name_sym_p(x), || xan_t21c_lin_shape_p(x)))
}

/// The top-level length index expression of a length-indexed vector type, or nil when the type carries none.
pub fn xan_t12_tylen_index(ty: Val) -> Val {
    if (!(pairp(ty) && al_truthy(&(xan_proper_list_p(ty))) && symbolp(head(ty)))) {
        None
    } else {
        let bs = xan_unbang_type_str(head(ty));
        let n = xan_proper_list_len(tail(ty));
        if ((bs == "vec") && (n == 2)) {
            nth(2, ty)
        } else if (al_truthy(&(xan_packed_vec_base_p(bs))) && (n == 1)) {
            head(tail(ty))
        } else {
            None
        }
    }
}

/// True when a type's top-level length index is a literal, which keeps today's exact Wave-T9B behaviour and
/// today's exact error messages (including the hard float-lane rejection).
pub fn xan_t12_tylen_literal_index_p(ty: Val) -> Val {
    xan_tylen_lit_p(xan_t12_tylen_index(ty))
}

/// The length VARIABLE a type's top-level index names, or nil when the index is literal, absent or unbound.
pub fn xan_t12_tylen_var(ty: Val, tp_set: Val) -> Val {
    let ix = xan_t12_tylen_index(ty);
    if (al_truthy(&(xan_name_sym_p(ix))) && (!tp_set.is_none()) && tp_set.contains_key(ix)) {
        ix
    } else {
        None
    }
}

/// The length builtin modelling a length-indexed type's base, or nil for the unmodelled float lanes.
pub fn xan_t12_tylen_op(ty: Val) -> Val {
    if (pairp(ty) && symbolp(head(ty))) {
        xan_tylen_len_op(xan_unbang_type_str(head(ty)))
    } else {
        None
    }
}

/// Drop the top-level length index from a type so the remaining positions can be scanned for ordinary type
/// parameter uses; this is how a header symbol used as BOTH a length and an element type is caught.
pub fn xan_t12_strip_len_index(ty: Val) -> Val {
    if (!(pairp(ty) && al_truthy(&(xan_proper_list_p(ty))) && symbolp(head(ty)))) {
        ty
    } else {
        let bs = xan_unbang_type_str(head(ty));
        let n = xan_proper_list_len(tail(ty));
        if ((bs == "vec") && (n == 2)) {
            vec![head(ty), head(tail(ty))]
        } else if (al_truthy(&(xan_packed_vec_base_p(bs))) && (n == 1)) {
            vec![head(ty)]
        } else {
            ty
        }
    }
}

/// Collect every bound type parameter a type expression mentions, with an explicit stack so deep types are safe.
pub fn xan_t12_tvars_loop(stk: Val, tps: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if (symbolp(e) && (!((member(e, tps)).is_none()))) {
            xan_t12_tvars_loop(rem, tps, cons(e, acc))
        } else if pairp(e) {
            xan_t12_tvars_loop(cons(head(e), cons(tail(e), rem)), tps, acc)
        } else {
            xan_t12_tvars_loop(rem, tps, acc)
        }
    }
}

/// Collect the type parameters a signature uses in ordinary (non length-slot) positions.
pub fn xan_t12_elem_tvars(tys: Val, tps: Val, acc: Val) -> Val {
    if tys.is_none() {
        acc
    } else {
        xan_t12_elem_tvars(tail(tys), tps, xan_t12_tvars_loop(vec![xan_t12_strip_len_index(head(tys))], tps, acc))
    }
}

/// Name the first header parameter used BOTH as a vector length index and as an ordinary type parameter, which
/// the Wave-T12 grammar forbids outright, or nil when the signature is clean.
pub fn xan_t12_vlen_tvar_conflict(tys: Val, tps: Val, tp_set: Val) -> Val {
    xan_t12_first_member(xan_t12_len_tvars(tys, tp_set, None), xan_t12_elem_tvars(tys, tps, None))
}

/// Collect the type parameters a signature uses as top-level vector length indexes.
pub fn xan_t12_len_tvars(tys: Val, tp_set: Val, acc: Val) -> Val {
    if tys.is_none() {
        acc
    } else {
        xan_t12_len_tvars(tail(tys), tp_set, xan_t21c_type_len_vars(head(tys), tp_set, acc))
    }
}

/// First element of one list that also occurs in the other, or nil when the two are disjoint.
pub fn xan_t12_first_member(xs: Val, ys: Val) -> Val {
    if xs.is_none() {
        None
    } else if (!((member(head(xs), ys)).is_none())) {
        head(xs)
    } else {
        xan_t12_first_member(tail(xs), ys)
    }
}

/// Collect, in declaration order, the (name . len-op) pairs of the parameters a length variable indexes on a base
/// whose length the verifier models; float lanes are skipped because no fact about them could ever be discharged.
pub fn xan_t12_vlen_anchors(names: Val, types: Val, nv: Val, tp_set: Val, acc: Val) -> Val {
    if (names.is_none() || types.is_none()) {
        reverse(acc)
    } else {
        let v = xan_t12_tylen_var(head(types), tp_set);
        let op = xan_t12_tylen_op(head(types));
        xan_t12_vlen_anchors(tail(names), tail(types), nv, tp_set, if ((!v.is_none()) && al_eq(v, nv) && (!op.is_none())) {
            cons(cons(head(names), op), acc)
        } else {
            acc
        })
    }
}

/// Build the entry length-equality preconditions one length variable contributes: every later indexed parameter
/// must have the same modelled length as the anchor. Only the RELATION is assumed, never an absolute length,
/// which is exactly what the compiler's runtime entry guard establishes.
pub fn xan_t12_vlen_eqs(anchor: Val, rest: Val, acc: Val) -> Val {
    if rest.is_none() {
        reverse(acc)
    } else {
        xan_t12_vlen_eqs(anchor, tail(rest), cons(
            vec![sym("="), vec![tail(head(rest)), head(head(rest))], vec![tail(anchor), head(anchor)]],
            acc
        ))
    }
}

/// Build the implicit requires and ensures one length variable of a signature contributes, failing closed when the
/// variable reaches the return type with no modelled anchor parameter to discharge it against.
pub fn xan_t12_vlen_one(names: Val, types: Val, ret_ty: Val, nv: Val, tp_set: Val, ctx: Val) -> Val {
    let anchors = xan_t12_vlen_anchors(names, types, nv, tp_set, None);
    let ret_v = xan_t12_tylen_var(ret_ty, tp_set);
    let ret_op = xan_t12_tylen_op(ret_ty);
    let ret_has = ((!ret_v.is_none()) && al_eq(ret_v, nv));
    if (al_truthy(&(ret_has)) && anchors.is_none()) {
        cons(
            None,
            concat("Length variable '", nv.to_string(), "' appears in the return type of ", ctx, " with no modelled anchor parameter to discharge it")
        )
    } else if (al_truthy(&(ret_has)) && ret_op.is_none()) {
        cons(
            None,
            concat("Length variable '", nv.to_string(), "' appears in the return type of ", ctx, " on an unmodelled float lane, where no length obligation can be discharged")
        )
    } else {
        cons(
            true,
            cons(
                xan_t12_vlen_eqs(head(anchors), tail(anchors), None),
                if (al_truthy(&(ret_has)) && (!ret_op.is_none())) {
                    vec![vec![sym("="), vec![ret_op, sym("result")], vec![tail(head(anchors)), head(head(anchors))]]]
                } else {
                    None
                }
            )
        )
    }
}

/// Fold the implicit length contracts of every length variable of a signature into one (requires . ensures) pair.
pub fn xan_t12_vlen_fold(names: Val, types: Val, ret_ty: Val, tps: Val, tp_set: Val, ctx: Val, reqs: Val, ens: Val) -> Val {
    if tps.is_none() {
        cons(true, cons(reverse(reqs), reverse(ens)))
    } else {
        xan_let_ok(
            (r(xan_t12_vlen_one(names, types, ret_ty, head(tps), tp_set, ctx)))(),
            xan_t12_vlen_fold(names, types, ret_ty, tail(tps), tp_set, ctx, xan_rev_append(head(r), reqs), xan_rev_append(tail(r), ens))
        )
    }
}

/// Whole-signature entry point for feature #5: reject a header symbol used as both a length index and an element
/// type, then return the implicit length preconditions and the implicit length return obligation.
pub fn xan_t12_vlen_sig_facts(names: Val, types: Val, ret_ty: Val, tps: Val, ctx: Val) -> Val {
    if al_truthy(&(xan_t21c_sig_has_compound_p(types, ret_ty))) {
        xan_t21c_vlen_sig_facts(names, types, ret_ty, tps, xan_mod_bind_syms(tps, HashMap::new()), ctx)
    } else if tps.is_none() {
        cons(true, cons(None, None))
    } else {
        let tp_set = xan_mod_bind_syms(tps, HashMap::new());
        let all_tys = (if ret_ty.is_none() { types } else { append(types, vec![ret_ty]) });
        let bad = xan_t12_vlen_tvar_conflict(all_tys, tps, tp_set);
        if (!bad.is_none()) {
            cons(
                None,
                concat("Type parameter '", bad.to_string(), "' of ", ctx, " is used as both a vector length index and an element type")
            )
        } else {
            xan_t12_vlen_fold(names, types, ret_ty, tps, tp_set, ctx, None, None)
        }
    }
}

/// Bind every length-only type parameter of a callee to a placeholder kind so signature instantiation resolves
/// each formal: a length carries no value kind, and its agreement is enforced by the implicit entry precondition
/// plus the static call-site length check, never by kind inference.
pub fn xan_t12_bind_length_tps(ptypes: Val, ret_ty: Val, tps: Val, bind: Val) -> Val {
    let tp_set = xan_mod_bind_syms(tps, HashMap::new());
    xan_t12_bind_len_loop(xan_t12_len_tvars((if ret_ty.is_none() { ptypes } else { append(ptypes, vec![ret_ty]) }), tp_set, None), bind)
}

/// Seed one placeholder binding per length variable that unification left unconstrained.
pub fn xan_t12_bind_len_loop(lvs: Val, bind: Val) -> Val {
    if lvs.is_none() {
        bind
    } else {
        xan_t12_bind_len_loop(tail(lvs), (if bind.contains_key(head(lvs)) { bind } else { map_put(bind, head(lvs), sym("int")) }))
    }
}

/// Static length descriptor of one caller parameter: a literal length taken from its declared type, or a rigid
/// length variable the caller's own header binds. Anything else stays UNKNOWN and is simply left to the ordinary
/// proof obligation, so an unknown never makes a call pass vacuously.
pub fn xan_t12_caller_descrs(names: Val, types: Val, tp_set: Val, acc: Val) -> Val {
    if (names.is_none() || types.is_none()) {
        acc
    } else {
        let ix = xan_t12_tylen_index(head(types));
        let d = (if al_truthy(&(xan_tylen_lit_p(ix))) { cons(sym("lit"), ix) } else { (if (al_truthy(&(xan_name_sym_p(ix))) && (!tp_set.is_none()) && tp_set.contains_key(ix)) { cons(sym("rigid"), ix) } else { None }) });
        xan_t12_caller_descrs(tail(names), tail(types), tp_set, (if d.is_none() { acc } else { map_put(acc, head(names), d) }))
    }
}

/// Render a static length descriptor for a call-site mismatch message.
pub fn xan_t12_descr_str(d: Val) -> Val {
    if al_eq(head(d), sym("lit")) {
        tail(d).to_string()
    } else {
        concat("rigid ", tail(d).to_string())
    }
}

/// Collect the known static descriptors a call site binds to one callee length variable, in argument order.
pub fn xan_t12_call_descrs(ptypes: Val, args: Val, nv: Val, tp_set: Val, denv: Val, acc: Val) -> Val {
    if (ptypes.is_none() || args.is_none()) {
        reverse(acc)
    } else {
        let v = xan_t12_tylen_var(head(ptypes), tp_set);
        let d = if (symbolp(head(args)) && (!denv.is_none()) && denv.contains_key(head(args))) {
            denv.get(head(args))
        } else {
            None
        };
        xan_t12_call_descrs(tail(ptypes), tail(args), nv, tp_set, denv, (if ((!v.is_none()) && al_eq(v, nv) && (!d.is_none())) { cons(d, acc) } else { acc }))
    }
}

/// Reject a call that would instantiate one length variable two different ways; equality is transitive, so
/// comparing consecutive descriptors is enough to force the whole list to agree.
pub fn xan_t12_descrs_agree(ds: Val, nv: Val, fname: Val) -> Val {
    if (ds.is_none() || tail(ds).is_none()) {
        cons(true, None)
    } else if (head(ds) == head(tail(ds))) {
        xan_t12_descrs_agree(tail(ds), nv, fname)
    } else {
        cons(
            None,
            concat("Call to ", fname.to_string(), " instantiates length variable '", nv.to_string(), "' two different ways: ", xan_t12_descr_str(head(ds)), " and ", xan_t12_descr_str(head(tail(ds))))
        )
    }
}

/// Check every length variable one call instantiates.
pub fn xan_t12_call_check_tps(tps: Val, ptypes: Val, args: Val, tp_set: Val, denv: Val, fname: Val) -> Val {
    if tps.is_none() {
        cons(true, None)
    } else {
        xan_let_ok(
            (_u(xan_t12_call_float_check(head(tps), ptypes, args, tp_set, denv, fname)))(_r(xan_t12_descrs_agree(xan_t12_call_descrs(ptypes, args, head(tps), tp_set, denv, None), head(tps), fname))),
            xan_t12_call_check_tps(tail(tps), ptypes, args, tp_set, denv, fname)
        )
    }
}

/// Count, for one callee length variable, how many argument positions it binds, how many of those sit on a base
/// whose length the verifier models, and how many arguments have no statically known length descriptor.
pub fn xan_t12_call_lane_stats(ptypes: Val, args: Val, nv: Val, tp_set: Val, denv: Val, total: Val, modelled: Val, unknown: Val) -> Val {
    if (ptypes.is_none() || args.is_none()) {
        vec![total, modelled, unknown]
    } else {
        let v = xan_t12_tylen_var(head(ptypes), tp_set);
        if (v.is_none() || (!(al_eq(v, nv)))) {
            xan_t12_call_lane_stats(tail(ptypes), tail(args), nv, tp_set, denv, total, modelled, unknown)
        } else {
            xan_t12_call_lane_stats(tail(ptypes), tail(args), nv, tp_set, denv, al_wrap((total + 1)), (if xan_t12_tylen_op(head(ptypes)).is_none() { modelled } else { al_wrap((modelled + 1)) }), if (symbolp(head(args)) && (!denv.is_none()) && denv.contains_key(head(args))) {
                unknown
            } else {
                al_wrap((unknown + 1))
            })
        }
    }
}

/// A length variable carried ONLY by unmodelled float lanes contributes no implicit precondition, so no proof
/// obligation would catch a disagreement the static descriptors cannot see. Such a call therefore fails closed
/// unless every argument bound to that variable has a statically known length.
pub fn xan_t12_call_float_check(nv: Val, ptypes: Val, args: Val, tp_set: Val, denv: Val, fname: Val) -> Val {
    let st = xan_t12_call_lane_stats(ptypes, args, nv, tp_set, denv, 0, 0, 0);
    if ((al_at(st, 0) >= 2) && (al_at(st, 1) == 0) && (al_at(st, 2) > 0)) {
        cons(
            None,
            concat("Call to ", fname.to_string(), " binds length variable '", nv.to_string(), "' only to unmodelled float lanes, where no length obligation exists, and cannot tell the", " argument lengths apart statically")
        )
    } else {
        cons(true, None)
    }
}

/// Last element of a non-empty proper list, which is a let binding's right-hand side under every spelling.
pub fn xan_t12_last_of(xs: Val) -> Val {
    if tail(xs).is_none() {
        head(xs)
    } else {
        xan_t12_last_of(tail(xs))
    }
}

/// Right-hand sides of a let binding list, which are still scanned for calls under the OUTER environment.
pub fn xan_t12_let_rhss(bnds: Val, acc: Val) -> Val {
    if (!pairp(bnds)) {
        reverse(acc)
    } else {
        let b = head(bnds);
        xan_t12_let_rhss(tail(bnds), if (pairp(b) && al_truthy(&(xan_proper_list_p(b))) && (xan_proper_list_len(b) >= 2)) {
            cons(xan_t12_last_of(b), acc)
        } else {
            acc
        })
    }
}

/// Extend the call-site descriptor environment with let-bound aliases of a parameter, so renaming a vector
/// cannot hide a length disagreement from the static check. Every binding resolves against the OUTER
/// environment, which is exact for `let` and conservative (more UNKNOWN, never less) for `let*`.
pub fn xan_t12_let_denv(bnds: Val, denv: Val, acc: Val) -> Val {
    if (!pairp(bnds)) {
        acc
    } else {
        let b = head(bnds);
        xan_t12_let_denv(tail(bnds), denv, if (pairp(b) &&
                al_truthy(&(xan_proper_list_p(b))) &&
                (xan_proper_list_len(b) >= 2) &&
                al_truthy(&(xan_name_sym_p(head(b)))) &&
                symbolp(xan_t12_last_of(b)) &&
                (!denv.is_none()) &&
                denv.contains_key(xan_t12_last_of(b))) {
            map_put(acc, head(b), denv.get(xan_t12_last_of(b)))
        } else {
            acc
        })
    }
}

/// Check one call form against the callee's length variables.
pub fn xan_t12_check_one_call(hd: Val, args: Val, fnmap: Val, denv: Val) -> Val {
    let d = fnmap.get(hd);
    let tps = al_at(d, 10);
    if tps.is_none() {
        cons(true, None)
    } else {
        xan_t12_call_check_tps(tps, al_at(d, 2), args, xan_mod_bind_syms(tps, HashMap::new()), denv, hd)
    }
}

/// Walk a caller's expressions for calls whose length variables the call site would instantiate two different
/// ways. Quoted data is skipped so a datum never looks like a call.
pub fn xan_t12_walk_calls(stk: Val, fnmap: Val, denv: Val) -> Val {
    if stk.is_none() {
        cons(true, None)
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if ((!pairp(e)) || (!al_truthy(&(xan_proper_list_p(e))))) {
            xan_t12_walk_calls(rem, fnmap, denv)
        } else if al_eq(head(e), sym("quote")) {
            xan_t12_walk_calls(rem, fnmap, denv)
        } else if (symbolp(head(e)) &&
            (al_eq(head(e), sym("let")) || al_eq(head(e), sym("let*")) || al_eq(head(e), sym("par-let"))) &&
            (xan_proper_list_len(e) >= 2) &&
            al_truthy(&(xan_proper_list_p(head(tail(e)))))) {
            xan_let_ok(
                (_r(xan_t12_walk_calls(xan_t12_let_rhss(head(tail(e)), None), fnmap, denv)))(_b(xan_t12_walk_calls(tail(tail(e)), fnmap, xan_t12_let_denv(head(tail(e)), denv, denv)))),
                xan_t12_walk_calls(rem, fnmap, denv)
            )
        } else if (symbolp(head(e)) && (!fnmap.is_none()) && fnmap.contains_key(head(e))) {
            xan_let_ok(
                (_c(xan_t12_check_one_call(head(e), tail(e), fnmap, denv)))(),
                xan_t12_walk_calls(xan_append_fast(tail(e), rem), fnmap, denv)
            )
        } else {
            xan_t12_walk_calls(xan_append_fast(e, rem), fnmap, denv)
        }
    }
}

/// Program-wide entry point for the static call-site length-agreement rule of feature #5.
pub fn xan_t12_check_call_vlens(defuns: Val, fnmap: Val) -> Val {
    if defuns.is_none() {
        cons(true, None)
    } else {
        let d = head(defuns);
        let denv = xan_t12_caller_descrs(al_at(d, 1), al_at(d, 2), xan_mod_bind_syms(al_at(d, 10), HashMap::new()), HashMap::new());
        xan_let_ok(
            (_b(xan_t12_walk_calls(al_at(d, 9), fnmap, denv)))(),
            xan_t12_check_call_vlens(tail(defuns), fnmap)
        )
    }
}

/// Type heads that build a container, function or union type: a refinement's Base is never one of them, so this
/// list is what keeps `(pair i64 (vec i64))` from being mistaken for `(Base binder pred)`.
pub fn xan_t12_ctor_head_p(s: Val) -> Val {
    if (s == "vec") {
        true
    } else {
        if (s == "vector") {
            true
        } else {
            if (s == "list") {
                true
            } else {
                if (s == "pvec") {
                    true
                } else {
                    if (s == "map") {
                        true
                    } else {
                        if (s == "pair") {
                            true
                        } else {
                            if (s == "fn") {
                                true
                            } else {
                                if (s == "function") {
                                    true
                                } else {
                                    if (s == "?") {
                                        true
                                    } else {
                                        if (s == "or") {
                                            true
                                        } else {
                                            if (s == "tuple") {
                                                true
                                            } else {
                                                if (s == "values") {
                                                    true
                                                } else {
                                                    if (s == "future") {
                                                        true
                                                    } else {
                                                        if (s == "pid") {
                                                            true
                                                        } else {
                                                            if (s == "struct") {
                                                                true
                                                            } else {
                                                                if (s == "quote") {
                                                                    true
                                                                } else {
                                                                    (if (s == "__xan_nom") { true } else { xan_packed_vec_base_p(s) })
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
                        }
                    }
                }
            }
        }
    }
}

/// True when every element of a list is a pair, which is what a refinement's predicate tail must be.
pub fn xan_t12_all_pairs_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else if (!pairp(head(xs))) {
        None
    } else {
        xan_t12_all_pairs_p(tail(xs))
    }
}

/// Recognize the Wave-T12 refinement shape `(Base binder pred1 pred2 ...)`: a proper list of length >= 3 whose
/// head names an atomic or 0-arity type (never a container head and never a parameterized declared type), whose
/// second element is a fresh binder symbol, and whose tail is one or more predicate pairs.
pub fn xan_t12_refine_shape_p(ty: Val, tmap: Val) -> Val {
    if pairp(ty) {
        if al_truthy(&(xan_proper_list_p(ty))) {
            if (xan_proper_list_len(ty) >= 3) {
                if symbolp(head(ty)) {
                    if (!head(ty).is_none()) {
                        if (!(al_eq(head(ty), true))) {
                            if (!al_truthy(&(xan_sym_bang_p(head(ty))))) {
                                if (!al_truthy(&(xan_t12_ctor_head_p(xan_unbang_type_str(head(ty)))))) {
                                    if (!((!tmap.is_none()) && tmap.contains_key(head(ty)) && (xan_tmap_arity(tmap, head(ty)) > 0))) {
                                        if al_truthy(&(xan_name_sym_p(head(tail(ty))))) {
                                            if (!al_truthy(&(xan_builtin_type_name_p(string_downcase(head(tail(ty)).to_string()))))) {
                                                xan_t12_all_pairs_p(tail(tail(ty)))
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
        } else {
            None
        }
    } else {
        None
    }
}

/// Validate and split one refined alias target into its base type, binder and predicate list, rejecting the
/// parameterized and zero-predicate forms the grammar lock excludes.
pub fn xan_t12_split_refine(an: Val, tps: Val, ty: Val, tmap: Val, amap: Val) -> Val {
    let bad = xan_t12_pred_free_bad(tail(tail(ty)), head(tail(ty)));
    if (!tps.is_none()) {
        cons(None, concat("Refinement type alias '", an.to_string(), "' cannot take type parameters"))
    } else if tail(tail(ty)).is_none() {
        cons(None, concat("Refinement type alias '", an.to_string(), "' declares no predicate"))
    } else if (xan_proper_list_len(tail(tail(ty))) > xan_t12_max_ref_preds()) {
        cons(
            None,
            concat("Refinement type alias '", an.to_string(), "' declares more than ", xan_t12_max_ref_preds().to_string(), " predicates")
        )
    } else if al_truthy(&(xan_t12_bad_binder_p(head(tail(ty)), tmap, amap, an))) {
        cons(
            None,
            concat("Refinement binder '", head(tail(ty)).to_string(), "' of type alias '", an.to_string(), "' shadows a declared type or a builtin operation")
        )
    } else if (!bad.is_none()) {
        cons(
            None,
            concat("Refinement type alias '", an.to_string(), "' uses the free name '", bad.to_string(), "' in its predicate; a refinement may only constrain its own binder '", head(tail(ty)).to_string(), "'")
        )
    } else {
        cons(true, vec![head(tail(ty)), tail(tail(ty)), head(ty)])
    }
}

/// Name the first symbol a predicate list uses as a VALUE (an argument position, never a call head, never inside
/// quoted data) other than its own binder or a name a predicate `let` binds (Wave-T21 Section 5.5, scope-aware via
/// the shared core). Such a name would mean different things at different use sites, so it is refused.
pub fn xan_t12_pred_free_bad(stk: Val, binder: Val) -> Val {
    xan_t21_pred_free(stk, binder)
}

/// Walk every alias target, splitting the refined ones out into a raw refinement map and rewriting their alias
/// entry to its plain base type, so the pre-existing alias normalizer, cycle detector and size cap still run.
pub fn xan_t12_collect_refines(anames: Val, tmap: Val, amap: Val, rawmap: Val) -> Val {
    if anames.is_none() {
        cons(true, cons(rawmap, amap))
    } else {
        let an = head(anames);
        let arec = amap.get(an);
        let tps = al_at(arec, 0);
        let tgt = al_at(arec, 1);
        if (!(al_truthy(&(xan_t12_refine_shape_p(tgt, tmap))))) {
            xan_t12_collect_refines(tail(anames), tmap, amap, rawmap)
        } else {
            xan_let_ok(
                (sp(xan_t12_split_refine(an, tps, tgt, tmap, amap)))(),
                xan_t12_collect_refines(tail(anames), tmap, map_put(amap, an, vec![tps, al_at(sp, 2)]), map_put(rawmap, an, sp))
            )
        }
    }
}

/// A plain alias whose target is a bare refined alias must INHERIT that refinement, or the predicate would be
/// silently dropped: `(type A Port)` makes `A` an unprotected base type and `(type B (A q ...))` would then
/// conjoin only its own predicate. The synthetic record carries no predicate of its own and chains through its
/// base, so the closure in xan-t12-ref-close supplies the inherited ones.
pub fn xan_t12_inherit_one(anames: Val, amap: Val, rawmap: Val, changed: Val) -> Val {
    if anames.is_none() {
        cons(changed, rawmap)
    } else {
        let an = head(anames);
        let arec = amap.get(an);
        let tgt = (if arec.is_none() { None } else { al_at(arec, 1) });
        if (rawmap.contains_key(an) ||
            arec.is_none() ||
            (!((al_at(arec, 0)).is_none())) ||
            (!symbolp(tgt)) ||
            (!rawmap.contains_key(tgt))) {
            xan_t12_inherit_one(tail(anames), amap, rawmap, changed)
        } else {
            xan_t12_inherit_one(tail(anames), amap, map_put(rawmap, an, vec![sym("__xan_refv"), None, tgt]), true)
        }
    }
}

/// Repeat the inheritance pass until it reaches a fixpoint, so a chain of plain aliases over a refined one keeps
/// its predicate at every link. One sweep adds at least one record, so the alias count bounds the iteration.
pub fn xan_t12_inherit_refines(anames: Val, fuel: Val, amap: Val, rawmap: Val) -> Val {
    let r = xan_t12_inherit_one(anames, amap, rawmap, None);
    if head(r).is_none() {
        cons(true, tail(r))
    } else if (fuel <= 0) {
        cons(
            None,
            concat("Plain alias chain over a refinement type alias is deeper than ", xan_t12_max_ref_depth().to_string(), " links")
        )
    } else {
        xan_t12_inherit_refines(anames, al_wrap((fuel - 1)), amap, tail(r))
    }
}

/// Does a predicate mention a symbol anywhere outside a quoted datum? Used both to find the binder and to refuse
/// a substitution that would capture a name the predicate already uses.
pub fn xan_t12_pred_mentions_loop(stk: Val, s: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if al_eq(e, s) {
            true
        } else if (pairp(e) && al_truthy(&(xan_proper_list_p(e))) && al_eq(head(e), sym("quote"))) {
            xan_t12_pred_mentions_loop(rem, s)
        } else if pairp(e) {
            xan_t12_pred_mentions_loop(cons(head(e), cons(tail(e), rem)), s)
        } else {
            xan_t12_pred_mentions_loop(rem, s)
        }
    }
}

/// Rewrite a refinement predicate's binder to the concrete subject, leaving quoted data and shadowed `let`/`let*` scopes untouched.
pub fn xan_t12_subst_pred(p: Val, binder: Val, subj: Val) -> Val {
    if al_eq(p, binder) {
        subj
    } else if (pairp(p) && al_truthy(&(xan_proper_list_p(p))) && al_eq(head(p), sym("quote"))) {
        p
    } else if (pairp(p) &&
        al_truthy(&(xan_proper_list_p(p))) &&
        (al_eq(head(p), sym("let")) || al_eq(head(p), sym("let*"))) &&
        (xan_proper_list_len(p) >= 3) &&
        al_truthy(&(xan_proper_list_p(head(tail(p)))))) {
        let is_star = al_eq(head(p), sym("let*"));
        let br = xan_t12_subst_let_binds(head(tail(p)), binder, subj, is_star, None, None);
        cons(
            head(p),
            cons(
                head(br),
                if al_truthy(&(tail(br))) {
                    tail(tail(p))
                } else {
                    xan_t12_subst_pred_list(tail(tail(p)), binder, subj, None)
                }
            )
        )
    } else if pairp(p) {
        cons(xan_t12_subst_pred(head(p), binder, subj), xan_t12_subst_pred(tail(p), binder, subj))
    } else {
        p
    }
}

/// Substitute `binder -> subj` across `let` / `let*` initializers while preserving binder names and stopping on `let*` shadowing.
// local
fn xan_t12_subst_let_binds(bs: Val, binder: Val, subj: Val, is_star: Val, shad: Val, acc: Val) -> Val {
    if bs.is_none() {
        cons(reverse(acc), shad)
    } else {
        let b = head(bs);
        let nb = if (pairp(b) && pairp(tail(b)) && (!(al_truthy(&(is_star)) && al_truthy(&(shad))))) {
            cons(head(b), cons(xan_t12_subst_pred(nth(1, b), binder, subj), tail(tail(b))))
        } else {
            b
        };
        let bn = (if (pairp(b) && symbolp(head(b))) { head(b) } else { (if (pairp(b) && pairp(head(b)) && symbolp(head(head(b)))) { head(head(b)) } else { None }) });
        xan_t12_subst_let_binds(tail(bs), binder, subj, is_star, (if al_truthy(&(shad)) { shad } else { al_eq(bn, binder) }), cons(nb, acc))
    }
}

/// Instantiate every predicate of a refinement on a concrete subject. Substitution is capture-AVOIDING by
/// refusing to capture: when the subject name already occurs in the predicate the contract would silently change
/// meaning, so the whole annotation fails closed instead.
pub fn xan_t12_refine_facts(ref_: Val, subj: Val, ctx: Val, acc: Val) -> Val {
    let binder = al_at(ref_, 0);
    let preds = al_at(ref_, 1);
    if ((!(al_eq(subj, binder))) && al_truthy(&(xan_t12_pred_mentions_loop(preds, subj)))) {
        cons(
            None,
            concat("Refinement predicate of ", ctx, " already mentions '", subj.to_string(), "', so binding it would capture that name (rename the parameter or the predicate)")
        )
    } else {
        cons(true, xan_t12_subst_pred_list(preds, binder, subj, acc))
    }
}

/// Substitute a refinement's binder across its whole predicate list.
pub fn xan_t12_subst_pred_list(preds: Val, binder: Val, subj: Val, acc: Val) -> Val {
    if preds.is_none() {
        reverse(acc)
    } else {
        xan_t12_subst_pred_list(tail(preds), binder, subj, cons(xan_t12_subst_pred(head(preds), binder, subj), acc))
    }
}

/// Close one refined alias over its base chain: a chained alias such as (type PrivPort (Port p (<= p 1023)))
/// carries the CONJUNCTION of the base alias's predicates and its own, both expressed over its own binder. The
/// visiting set rejects a refinement cycle exactly as the alias cycle detector does for ordinary aliases.
pub fn xan_t12_ref_close(an: Val, rawmap: Val, visiting: Val, memo: Val, depth: Val) -> Val {
    if (depth > xan_t12_max_ref_depth()) {
        cons(
            None,
            concat("Refinement type alias chain deeper than ", xan_t12_max_ref_depth().to_string(), " at '", an.to_string(), "'")
        )
    } else if visiting.contains_key(an) {
        cons(None, concat("Cyclic refinement type alias involving '", an.to_string(), "'"))
    } else if memo.contains_key(an) {
        cons(true, memo)
    } else if (!rawmap.contains_key(an)) {
        cons(true, memo)
    } else {
        let rec = rawmap.get(an);
        let binder = al_at(rec, 0);
        let preds = al_at(rec, 1);
        let base = al_at(rec, 2);
        if (!rawmap.contains_key(base)) {
            cons(true, map_put(memo, an, vec![binder, preds]))
        } else {
            xan_let_ok(
                (m1(xan_t12_ref_close(base, rawmap, map_put(visiting, an, true), memo, al_wrap((depth + 1)))))(),
                {
                    let brec = m1.get(base);
                    if brec.is_none() {
                        cons(true, map_put(m1, an, vec![binder, preds]))
                    } else {
                        xan_let_ok(
                            (bf(xan_t12_refine_facts(brec, binder, concat("type alias '", an.to_string(), "'"), None)))(),
                            cons(true, map_put(m1, an, vec![binder, xan_append_fast(bf, preds)]))
                        )
                    }
                }
            )
        }
    }
}

/// Close every refined alias over its base chain and attach the result to the normalized alias record, so the
/// type resolver can find a refinement by alias name without changing any existing signature.
pub fn xan_t12_attach_refines(anames: Val, rawmap: Val, norm_amap: Val, memo: Val) -> Val {
    if anames.is_none() {
        cons(true, norm_amap)
    } else {
        let an = head(anames);
        if (!rawmap.contains_key(an)) {
            xan_t12_attach_refines(tail(anames), rawmap, norm_amap, memo)
        } else {
            xan_let_ok(
                (m1(xan_t12_ref_close(an, rawmap, HashMap::new(), memo, 0)))(),
                {
                    let rec = m1.get(an);
                    let narec = norm_amap.get(an);
                    if (rec.is_none() || narec.is_none()) {
                        xan_t12_attach_refines(tail(anames), rawmap, norm_amap, m1)
                    } else {
                        xan_t12_attach_refines(tail(anames), rawmap, map_put(norm_amap, an, vec![al_at(narec, 0), al_at(narec, 1), rec]), m1)
                    }
                }
            )
        }
    }
}

/// The refinement a raw type expression carries, or nil: today exactly a bare reference to a refined alias.
pub fn xan_t12_type_refine(ty: Val, norm_amap: Val) -> Val {
    if (symbolp(ty) && (!norm_amap.is_none()) && norm_amap.contains_key(ty)) {
        let rec = norm_amap.get(ty);
        if (rec.len() >= 3) {
            al_at(rec, 2)
        } else {
            None
        }
    } else {
        None
    }
}

/// Same as `xan-t12-type-refine`, respecting bound type parameters in `tp-set` so a type parameter shadows an alias.
pub fn xan_t12_type_refine_in(ty: Val, norm_amap: Val, tp_set: Val) -> Val {
    if (symbolp(ty) && (!tp_set.is_none()) && tp_set.contains_key(ty)) {
        None
    } else {
        xan_t12_type_refine(ty, norm_amap)
    }
}

/// Does a raw type expression mention a refined alias anywhere at all (skipping bound type parameters in `tp-set`)?
pub fn xan_t12_mentions_refine_loop(stk: Val, norm_amap: Val, tp_set: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if (symbolp(e) && (!((xan_t12_type_refine_in(e, norm_amap, tp_set)).is_none()))) {
            true
        } else if pairp(e) {
            xan_t12_mentions_refine_loop(cons(head(e), cons(tail(e), rem)), norm_amap, tp_set)
        } else {
            xan_t12_mentions_refine_loop(rem, norm_amap, tp_set)
        }
    }
}

/// True when every argument of a parameterized ADT type expression is either a bare refined alias or completely free
/// of refined aliases, so only direct generic-ADT arguments that the verifier discharges are admitted.
pub fn xan_t12_data_ref_args_ok_p(args: Val, norm_amap: Val, tp_set: Val) -> Val {
    if args.is_none() {
        true
    } else if (!pairp(args)) {
        None
    } else if ((!((xan_t12_type_refine_in(head(args), norm_amap, tp_set)).is_none())) ||
        (!(al_truthy(&(xan_t12_mentions_refine_loop(vec![head(args)], norm_amap, tp_set)))))) {
        xan_t12_data_ref_args_ok_p(tail(args), norm_amap, tp_set)
    } else {
        None
    }
}

/// True when `ty` is a top-level application of a declared parameterized `data` type whose arguments are each either
/// a bare refined alias or refinement-free, so constructors prove and match binders assume those predicates.
pub fn xan_t12_data_ref_app_p(ty: Val, tmap: Val, norm_amap: Val, tp_set: Val) -> Val {
    if pairp(ty) {
        if al_truthy(&(xan_proper_list_p(ty))) {
            if symbolp(head(ty)) {
                if al_truthy(&(xan_tmap_data_p(tmap, head(ty)))) {
                    if (xan_tmap_arity(tmap, head(ty)) > 0) {
                        xan_t12_data_ref_args_ok_p(tail(ty), norm_amap, tp_set)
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

/// The refinement a nullable `(? Alias)` type expression carries, skipping bound type parameters in `tp-set`.
pub fn xan_t12_opt_type_refine_in(ty: Val, norm_amap: Val, tp_set: Val) -> Val {
    if (pairp(ty) &&
        al_truthy(&(xan_proper_list_p(ty))) &&
        (xan_proper_list_len(ty) == 2) &&
        symbolp(head(ty)) &&
        (string_downcase(head(ty).to_string()) == "?")) {
        xan_t12_type_refine_in(head(tail(ty)), norm_amap, tp_set)
    } else {
        None
    }
}

/// Wrapper preserving the 2-argument signature for callers without `tp-set`.
pub fn xan_t12_opt_type_refine(ty: Val, norm_amap: Val) -> Val {
    xan_t12_opt_type_refine_in(ty, norm_amap, None)
}

/// Wrap instantiated refinement predicates in a null guard `(or (null subj) ...)` for nullable `(? Alias)`.
pub fn xan_t12_opt_wrap_facts(fs: Val, subj: Val) -> Val {
    if fs.is_none() {
        None
    } else if tail(fs).is_none() {
        vec![vec![sym("or"), vec![sym("null"), subj], head(fs)]]
    } else {
        vec![vec![sym("or"), vec![sym("null"), subj], cons(sym("and"), fs)]]
    }
}

/// A refined alias is admitted only where the caller discharges its predicate: the whole type (or nullable
/// `(? Alias)`) of a parameter or def return type, or a direct type argument of a top-level parameterized `data`
/// type there. Anywhere else the predicate would be erased, so it fails closed.
pub fn xan_t12_check_refine_pos_in(ty: Val, tmap: Val, norm_amap: Val, tp_set: Val, ctx: Val, allow_top: Val) -> Val {
    let top = if al_truthy(&(allow_top)) {
        if (!((xan_t12_type_refine_in(ty, norm_amap, tp_set)).is_none())) {
            true
        } else {
            if (!((xan_t12_opt_type_refine_in(ty, norm_amap, tp_set)).is_none())) {
                true
            } else {
                al_or(
                    xan_t12_data_ref_app_p(ty, tmap, norm_amap, tp_set),
                    || xan_t18_ref_container_app_p(ty, norm_amap, tp_set)
                )
            }
        }
    } else {
        None
    };
    if (al_truthy(&(top)) ||
        (!(al_truthy(&(xan_t12_mentions_refine_loop(vec![ty], norm_amap, tp_set)))))) {
        cons(true, ty)
    } else {
        cons(
            None,
            concat("Refinement type alias in ", ctx, " where nothing discharges its predicate: ", ty.to_string())
        )
    }
}

/// Wrapper preserving the 4-argument signature for callers without `tmap` or `tp-set`.
pub fn xan_t12_check_refine_pos(ty: Val, norm_amap: Val, ctx: Val, allow_top: Val) -> Val {
    xan_t12_check_refine_pos_in(ty, None, norm_amap, None, ctx, allow_top)
}

/// Expand one direct argument of a top-level generic `data` type, preserving a bare refined alias as an internal
/// `(__xan_ref base binder pred ...)` node so its invariant survives alias expansion into the ADT kind.
pub fn xan_t12_expand_data_arg(arg: Val, norm_amap: Val, tp_set: Val) -> Val {
    let ref_ = xan_t12_type_refine_in(arg, norm_amap, tp_set);
    if ref_.is_none() {
        xan_expand_type(arg, norm_amap, tp_set)
    } else {
        let base = al_at(norm_amap.get(arg), 1);
        cons(true, cons(sym("__xan_ref"), cons(base, cons(al_at(ref_, 0), al_at(ref_, 1)))))
    }
}

/// Expand all direct arguments of a top-level generic `data` type while preserving bare refined aliases.
pub fn xan_t12_expand_data_args(args: Val, norm_amap: Val, tp_set: Val, acc: Val) -> Val {
    if args.is_none() {
        cons(true, reverse(acc))
    } else {
        xan_let_ok(
            (ea(xan_t12_expand_data_arg(head(args), norm_amap, tp_set)))(),
            xan_t12_expand_data_args(tail(args), norm_amap, tp_set, cons(ea, acc))
        )
    }
}

/// Expand aliases in a type expression, preserving bare refined aliases placed directly in top-level generic `data`
/// arguments when `allow-top` is true so constructors and match binders can track and discharge their invariants.
pub fn xan_t12_expand_type(ty: Val, tmap: Val, norm_amap: Val, tp_set: Val, allow_top: Val) -> Val {
    if (al_truthy(&(allow_top)) && al_truthy(&(xan_t12_data_ref_app_p(ty, tmap, norm_amap, tp_set)))) {
        xan_let_ok(
            (eargs(xan_t12_expand_data_args(tail(ty), norm_amap, tp_set, None)))(),
            cons(true, cons(head(ty), eargs))
        )
    } else if (al_truthy(&(allow_top)) && al_truthy(&(xan_t18_ref_container_app_p(ty, norm_amap, tp_set)))) {
        xan_t18_expand_container_type(ty, norm_amap, tp_set)
    } else {
        xan_expand_type(ty, norm_amap, tp_set)
    }
}

/// Collect the implicit requires a function's refined parameter types contribute (including nullable `(? Alias)`),
/// reading the RAW parameter specs so the alias name, and therefore its predicate, is still visible before alias
/// expansion while respecting bound type parameters in `tp-set`.
pub fn xan_t12_refine_param_facts_in(ps: Val, norm_amap: Val, tp_set: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        cons(true, reverse(acc))
    } else {
        let p = head(ps);
        if (symbolp(p) && (string_downcase(p.to_string()) == "&rest")) {
            cons(true, reverse(acc))
        } else if (pairp(p) &&
            al_truthy(&(xan_proper_list_p(p))) &&
            (xan_proper_list_len(p) >= 2) &&
            al_truthy(&(xan_name_sym_p(head(p))))) {
            let ref_ = xan_t12_type_refine_in(head(tail(p)), norm_amap, tp_set);
            let oref = xan_t12_opt_type_refine_in(head(tail(p)), norm_amap, tp_set);
            if (!ref_.is_none()) {
                xan_let_ok(
                    (fs(xan_t12_refine_facts(ref_, head(p), ctx, None)))(),
                    xan_t12_refine_param_facts_in(tail(ps), norm_amap, tp_set, ctx, xan_rev_append(fs, acc))
                )
            } else if (!oref.is_none()) {
                xan_let_ok(
                    (fs(xan_t12_refine_facts(oref, head(p), ctx, None)))(),
                    xan_t12_refine_param_facts_in(tail(ps), norm_amap, tp_set, ctx, xan_rev_append(xan_t12_opt_wrap_facts(fs, head(p)), acc))
                )
            } else {
                xan_t12_refine_param_facts_in(tail(ps), norm_amap, tp_set, ctx, acc)
            }
        } else {
            xan_t12_refine_param_facts_in(tail(ps), norm_amap, tp_set, ctx, acc)
        }
    }
}

/// Wrapper preserving the 4-argument signature for callers without `tp-set`.
pub fn xan_t12_refine_param_facts(ps: Val, norm_amap: Val, ctx: Val, acc: Val) -> Val {
    xan_t12_refine_param_facts_in(ps, norm_amap, None, ctx, acc)
}

/// The implicit ensures a refined def return type (or nullable `(? Alias)`) contributes, skipping bound type
/// parameters in `tp-set`, so the result is PROVEN to satisfy the predicate instead of being assumed to.
pub fn xan_t12_refine_ret_ens_in(ty: Val, norm_amap: Val, tp_set: Val, ctx: Val) -> Val {
    let ref_ = xan_t12_type_refine_in(ty, norm_amap, tp_set);
    let oref = xan_t12_opt_type_refine_in(ty, norm_amap, tp_set);
    if (!ref_.is_none()) {
        xan_t12_refine_facts(ref_, sym("result"), ctx, None)
    } else if (!oref.is_none()) {
        xan_let_ok(
            (fs(xan_t12_refine_facts(oref, sym("result"), ctx, None)))(),
            cons(true, xan_t12_opt_wrap_facts(fs, sym("result")))
        )
    } else {
        cons(true, None)
    }
}

/// Wrapper preserving the 3-argument signature for callers without `tp-set`.
pub fn xan_t12_refine_ret_ens(ty: Val, norm_amap: Val, ctx: Val) -> Val {
    xan_t12_refine_ret_ens_in(ty, norm_amap, None, ctx)
}

/// A raw positional write to a declared struct or ADT value could install a field violating a refinement
/// invariant, so it is named explicitly rather than falling through to the generic unmodelled-op message.
pub fn xan_t12_struct_valued_p(a: Val, env: Val, smap: Val, dmap: Val) -> Val {
    if symbolp(a) {
        if (!env.is_none()) {
            (if env.contains_key(a) { xan_t12_kind_has_inv_p(tail(env.get(a)), smap, dmap) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Validate a refined field's base type and build its canonical internal form `(__xan_ref base binder pred ...)`.
/// The distinguished head keeps a refined field unambiguous everywhere a field type is inspected.
pub fn xan_t12_mk_refined_field(base: Val, binder: Val, preds: Val, tmap: Val, amap: Val, tp_set: Val, ctx: Val) -> Val {
    if preds.is_none() {
        cons(None, concat("Refined field in ", ctx, " declares no predicate"))
    } else if (xan_proper_list_len(preds) > xan_t12_max_ref_preds()) {
        cons(
            None,
            concat("Refined field in ", ctx, " declares more than ", xan_t12_max_ref_preds().to_string(), " predicates")
        )
    } else if al_truthy(&(xan_t12_bad_binder_p(binder, tmap, amap, None))) {
        cons(
            None,
            concat("Refinement binder '", binder.to_string(), "' in ", ctx, " shadows a declared type or a builtin operation")
        )
    } else if (!((xan_t12_pred_free_bad(preds, binder)).is_none())) {
        cons(
            None,
            concat("Refined field in ", ctx, " uses the free name '", (xan_t12_pred_free_bad(preds, binder)).to_string(), "' in its predicate; a refinement may only constrain its own binder '", binder.to_string(), "'")
        )
    } else if (!(al_truthy(&(xan_type_expr_expanded_p(base, tmap, tp_set, tp_set, None))))) {
        cons(None, concat("Invalid base type of refined field in ", ctx, ": ", base.to_string()))
    } else if (!(al_truthy(&(xan_tylen_free_loop(vec![base], tp_set))))) {
        cons(
            None,
            concat("Refined field in ", ctx, " may not carry a vector length index: ", base.to_string())
        )
    } else {
        cons(true, cons(sym("__xan_ref"), cons(base, cons(binder, preds))))
    }
}

/// Resolve a struct or ADT field type, keeping any refinement attached so the constructor can PROVE it and the
/// accessor or match binder may ASSUME it. Refined aliases, nullable `(? Alias)`, and inline `(Base binder pred ...)`
/// are admitted; bound type parameters in `tp-set` always shadow same-named aliases.
pub fn xan_t12_resolve_field_type(fty: Val, tmap: Val, norm_amap: Val, tp_set: Val, ctx: Val) -> Val {
    if (symbolp(fty) && (!tp_set.is_none()) && tp_set.contains_key(fty)) {
        cons(true, fty)
    } else {
        let ref_ = xan_t12_type_refine_in(fty, norm_amap, tp_set);
        let oref = xan_t12_opt_type_refine_in(fty, norm_amap, tp_set);
        if (!ref_.is_none()) {
            xan_t12_mk_refined_field(al_at(norm_amap.get(fty), 1), al_at(ref_, 0), al_at(ref_, 1), tmap, norm_amap, tp_set, ctx)
        } else if (!oref.is_none()) {
            xan_t12_mk_refined_field(vec![sym("?"), al_at(norm_amap.get(head(tail(fty))), 1)], al_at(oref, 0), xan_t12_opt_wrap_facts(al_at(oref, 1), al_at(oref, 0)), tmap, norm_amap, tp_set, ctx)
        } else if al_truthy(&(xan_t12_refine_shape_p(fty, tmap))) {
            if (!((xan_t12_type_refine_in(head(fty), norm_amap, tp_set)).is_none())) {
                cons(
                    None,
                    concat("Inline refined field in ", ctx, " may not refine another refinement alias; name the chained refinement with (type ...)")
                )
            } else {
                xan_let_ok(
                    (base(xan_resolve_type_expr(head(fty), tmap, norm_amap, tp_set, tp_set, ctx)))(),
                    xan_t12_mk_refined_field(base, head(tail(fty)), tail(tail(fty)), tmap, norm_amap, tp_set, ctx)
                )
            }
        } else {
            xan_let_ok(
                (ef(xan_resolve_type_expr(fty, tmap, norm_amap, tp_set, tp_set, ctx)))(),
                cons(true, xan_t12_wrap_symset_field(ef))
            )
        }
    }
}

/// A struct or ADT field whose type is a CLOSED singleton symbol union carries its membership exactly like a
/// feature #6 refinement: the constructor proves it and the accessor hands it downstream (SPEC feature #4).
pub fn xan_t12_wrap_symset_field(ef: Val) -> Val {
    let ns = xan_t12_closed_symset_names(ef);
    if ns.is_none() {
        ef
    } else {
        cons(
            sym("__xan_ref"),
            cons(ef, cons(sym("__xan_symv"), vec![xan_t12_symset_fact(sym("__xan_symv"), ns)]))
        )
    }
}

/// The (binder preds) refinement a canonical field type carries, or nil for an ordinary field.
pub fn xan_t12_fty_ref(fty: Val) -> Val {
    if (pairp(fty) &&
        al_truthy(&(xan_proper_list_p(fty))) &&
        al_eq(head(fty), sym("__xan_ref")) &&
        (xan_proper_list_len(tail(fty)) >= 3)) {
        vec![nth(2, fty), tail(tail(tail(fty)))]
    } else {
        None
    }
}

/// Strip the refinement wrapper from a field type, leaving the plain base every ordinary type query wants.
pub fn xan_t12_fty_base(fty: Val) -> Val {
    if xan_t12_fty_ref(fty).is_none() {
        fty
    } else {
        head(tail(fty))
    }
}

/// True for the internal refined type-argument kind `(ref base-k binder pred1 ...)` carried inside generic ADT kinds.
pub fn xan_t12_ref_k_p(k: Val) -> Val {
    (pairp(k) && (al_eq(head(k), sym("ref")) && (pairp(tail(k)) && pairp(tail(tail(k))))))
}

/// Base semantic kind underlying a refined type-argument kind `(ref base-k binder pred1 ...)`.
pub fn xan_t12_ref_k_base(k: Val) -> Val {
    head(tail(k))
}

/// Refinement `(vec binder preds)` carried by a refined type-argument kind.
pub fn xan_t12_ref_k_ref(k: Val) -> Val {
    vec![head(tail(tail(k))), tail(tail(tail(k)))]
}

/// Build a canonical refined type-argument kind, alpha-normalizing the binder to `__xan_refv` when capture-free so
/// plain aliases over the same refinement share one structural kind.
pub fn xan_t12_ref_k_make(base_k: Val, binder: Val, preds: Val) -> Val {
    if ((!(al_eq(binder, sym("__xan_refv")))) &&
        al_truthy(&(xan_t12_pred_mentions_loop(preds, sym("__xan_refv"))))) {
        cons(sym("ref"), cons(base_k, cons(binder, preds)))
    } else {
        cons(
            sym("ref"),
            cons(
                base_k,
                cons(sym("__xan_refv"), xan_t12_subst_pred_list(preds, binder, sym("__xan_refv"), None))
            )
        )
    }
}

/// True when a semantic kind is or contains any refined type-argument kind `(ref ...)`.
pub fn xan_t12_kind_has_ref_p(k: Val) -> Val {
    if al_truthy(&(xan_t12_ref_k_p(k))) {
        true
    } else if (!pairp(k)) {
        None
    } else {
        al_or(xan_t12_kind_has_ref_p(head(k)), || xan_t12_kind_has_ref_p(tail(k)))
    }
}

/// True when any kind in a list is or contains a refined type-argument kind `(ref ...)`.
pub fn xan_t12_kinds_have_ref_p(ks: Val) -> Val {
    if ks.is_none() {
        None
    } else if al_truthy(&(xan_t12_kind_has_ref_p(head(ks)))) {
        true
    } else {
        xan_t12_kinds_have_ref_p(tail(ks))
    }
}

/// True when any ADT type-argument kind carries a refinement or closed singleton symbol union invariant.
pub fn xan_t12_args_have_inv_p(ks: Val) -> Val {
    if ks.is_none() {
        None
    } else if (al_truthy(&(xan_t12_ref_k_p(head(ks)))) || al_truthy(&(xan_t12_symset_k_p(head(ks))))) {
        true
    } else {
        xan_t12_args_have_inv_p(tail(ks))
    }
}

/// Extract the `(vec binder preds)` invariant a field carries, from its own `(__xan_ref ...)` wrapper or from a bare
/// generic type parameter bound in `tp-bind` to a refined `(ref ...)` or closed `(symset ...)` kind.
pub fn xan_t12_field_ref(fty: Val, tp_bind: Val) -> Val {
    let own = xan_t12_fty_ref(fty);
    if (!own.is_none()) {
        own
    } else if (symbolp(fty) && (!tp_bind.is_none()) && tp_bind.contains_key(fty)) {
        let k = tp_bind.get(fty);
        if al_truthy(&(xan_t12_ref_k_p(k))) {
            xan_t12_ref_k_ref(k)
        } else if al_truthy(&(xan_t12_symset_k_p(k))) {
            vec![sym("__xan_symv"), vec![xan_t12_symset_fact(sym("__xan_symv"), tail(k))]]
        } else {
            None
        }
    } else {
        None
    }
}

/// Collect per-field refinements for every `(name . type)` spec under `tp-bind` (used by constructor retyping).
pub fn xan_t12_field_refs(fspecs: Val, tp_bind: Val, acc: Val) -> Val {
    if fspecs.is_none() {
        reverse(acc)
    } else {
        xan_t12_field_refs(tail(fspecs), tp_bind, cons(xan_t12_field_ref(tail(head(fspecs)), tp_bind), acc))
    }
}

/// Prove the field invariants a constructor's or updater's arguments must satisfy, including invariants coming from
/// refined or closed-symbol-union type arguments bound in `tp-bind`.
pub fn xan_t12_prove_field_invs_in(fspecs: Val, tp_bind: Val, aids: Val, aks: Val, st: Val, genv: Val, ctx: Val) -> Val {
    if (fspecs.is_none() || aids.is_none() || aks.is_none()) {
        cons(true, st)
    } else {
        let ref_ = xan_t12_field_ref(tail(head(fspecs)), tp_bind);
        if ref_.is_none() {
            xan_t12_prove_field_invs_in(tail(fspecs), tp_bind, tail(aids), tail(aks), st, genv, ctx)
        } else {
            xan_let_ok(
                (s1(
                    xan_vc_prove_preds_on_st(
                        al_at(ref_, 1),
                        map_put(HashMap::new(), al_at(ref_, 0), cons(head(aids), head(aks))),
                        xan_st_ev_off(st),
                        genv,
                        concat("field invariant of ", ctx)
                    )
                ))(),
                xan_t12_prove_field_invs_in(tail(fspecs), tp_bind, tail(aids), tail(aks), xan_st_ev_restore(s1, st), genv, ctx)
            )
        }
    }
}

/// Prove declared field invariants on monomorphic struct/updater arguments (no generic `tp-bind`).
pub fn xan_t12_prove_field_invs(fspecs: Val, aids: Val, aks: Val, st: Val, genv: Val, ctx: Val) -> Val {
    xan_t12_prove_field_invs_in(fspecs, None, aids, aks, st, genv, ctx)
}

/// Prove closed-symbol-union membership at a polymorphic call site whose instantiated parameter kind is a `symset`,
/// so an unvalidated value cannot enter a recursive generic callee without establishing membership.
pub fn xan_t12_prove_symset_args(aids: Val, aks: Val, pkinds: Val, st: Val, genv: Val, fname: Val) -> Val {
    if (aids.is_none() || aks.is_none() || pkinds.is_none()) {
        cons(true, st)
    } else {
        let pk = head(pkinds);
        if (!al_truthy(&(xan_t12_symset_k_p(pk)))) {
            xan_t12_prove_symset_args(tail(aids), tail(aks), tail(pkinds), st, genv, fname)
        } else {
            let f = xan_t12_symset_fact(sym("__xan_symv"), tail(pk));
            xan_let_ok(
                (s1(
                    xan_vc_prove_preds_on_st(
                        vec![f],
                        map_put(HashMap::new(), sym("__xan_symv"), cons(head(aids), head(aks))),
                        xan_st_ev_off(st),
                        genv,
                        concat("requires of ", fname.to_string())
                    )
                ))(),
                xan_t12_prove_symset_args(tail(aids), tail(aks), tail(pkinds), xan_st_ev_restore(s1, st), genv, fname)
            )
        }
    }
}

/// Assume a refined field's invariant on an accessor result, so downstream code may USE it. This is sound only
/// because every constructor of the type proved the same predicate for that field.
pub fn xan_t12_accessor_sts(fty: Val, gid: Val, rk: Val, st: Val, genv: Val) -> Val {
    let ref_ = xan_t12_fty_ref(fty);
    if ref_.is_none() {
        cons(true, vec![st])
    } else {
        xan_let_ok(
            (sts(
                xan_vc_assume_preds(
                    al_at(ref_, 1),
                    map_put(HashMap::new(), al_at(ref_, 0), cons(gid, xan_strip_utd(rk))),
                    vec![xan_st_ev_off(st)],
                    genv
                )
            ))(),
            cons(true, xan_st_ev_restore_list(sts, st, None))
        )
    }
}

/// Assume one field refinement `(vec binder preds)` on term `fid` across every state in `sts`, enforcing the branch cap.
pub fn xan_t12_assume_ref_on_sts(ref_: Val, fid: Val, fk: Val, sts: Val, genv: Val, acc: Val) -> Val {
    if sts.is_none() {
        cons(true, reverse(acc))
    } else {
        let s = head(sts);
        xan_let_ok(
            (ns(
                xan_vc_assume_preds(
                    al_at(ref_, 1),
                    map_put(HashMap::new(), al_at(ref_, 0), cons(fid, xan_strip_utd(fk))),
                    vec![xan_st_ev_off(s)],
                    genv
                )
            ))(),
            {
                let nacc = xan_rev_append(xan_st_ev_restore_list(ns, s, None), acc);
                if (xan_proper_list_len(nacc) > 128) {
                    cons(None, "Verification failed: branch explosion limit (128) exceeded")
                } else {
                    xan_t12_assume_ref_on_sts(ref_, fid, fk, tail(sts), genv, nacc)
                }
            }
        )
    }
}

/// Assume every non-wildcard matched ADT variant field's declared invariant (and closed symbol-union membership) on the
/// unpacked field term IDs `fids`, mirroring `xan-t12-accessor-sts` for `match` binders on validated ADT values.
pub fn xan_t12_match_field_invs(pats: Val, fspecs: Val, tp_bind: Val, fids: Val, fks: Val, sts: Val, genv: Val) -> Val {
    if sts.is_none() {
        cons(true, None)
    } else if (pats.is_none() || fspecs.is_none() || fids.is_none() || fks.is_none()) {
        cons(true, sts)
    } else if al_eq(head(pats), sym("_")) {
        xan_t12_match_field_invs(tail(pats), tail(fspecs), tp_bind, tail(fids), tail(fks), sts, genv)
    } else {
        let ref_ = xan_t12_field_ref(tail(head(fspecs)), tp_bind);
        if ref_.is_none() {
            xan_t12_match_field_invs(tail(pats), tail(fspecs), tp_bind, tail(fids), tail(fks), sts, genv)
        } else {
            xan_let_ok(
                (sts1(xan_t12_assume_ref_on_sts(ref_, head(fids), head(fks), sts, genv, None)))(),
                xan_t12_match_field_invs(tail(pats), tail(fspecs), tp_bind, tail(fids), tail(fks), sts1, genv)
            )
        }
    }
}

/// Record an `utd-arg` path fact for every unvalidated constructor argument so nested `match` patterns on a freshly
/// constructed wrapper never launder an unvalidated inner ADT value into a trusted field invariant.
pub fn xan_t12_add_utd_facts(st: Val, aids: Val, aks: Val) -> Val {
    if (aids.is_none() || aks.is_none()) {
        st
    } else if al_truthy(&(xan_utd_p(head(aks)))) {
        xan_t12_add_utd_facts(xan_st_add_ev_fact(st, sym("utd-arg"), vec![head(aids)]), tail(aids), tail(aks))
    } else {
        xan_t12_add_utd_facts(st, tail(aids), tail(aks))
    }
}

/// Scan an event log for an `utd-arg` fact tagging term ID `tid`.
pub fn xan_t12_ev_utd_arg_loop(tid: Val, evs: Val) -> Val {
    if evs.is_none() {
        None
    } else if (al_eq(al_at(head(evs), 0), sym("utd-arg")) && (head(al_at(head(evs), 1)) == tid)) {
        true
    } else {
        xan_t12_ev_utd_arg_loop(tid, tail(evs))
    }
}

/// True when term `tid` was passed as an unvalidated constructor argument on this path.
pub fn xan_t12_ev_utd_arg_p(tid: Val, st: Val) -> Val {
    xan_t12_ev_utd_arg_loop(tid, xan_st_evs(st))
}

/// True when any field spec of a struct or ADT variant carries a refinement invariant.
pub fn xan_t12_fspecs_refined_p(fspecs: Val) -> Val {
    if fspecs.is_none() {
        None
    } else if (!xan_t12_fty_ref(tail(head(fspecs))).is_none()) {
        true
    } else {
        xan_t12_fspecs_refined_p(tail(fspecs))
    }
}

/// True when any variant of an ADT carries a refined field.
pub fn xan_t12_variants_refined_p(vs: Val) -> Val {
    if vs.is_none() {
        None
    } else if al_truthy(&(xan_t12_fspecs_refined_p(tail(head(vs))))) {
        true
    } else {
        xan_t12_variants_refined_p(tail(vs))
    }
}

/// True when a semantic kind names a declared struct or ADT that carries at least one field invariant, which is
/// exactly when a raw positional write could forge a value no constructor would have been allowed to build.
pub fn xan_t12_kind_has_inv_p(k: Val, smap: Val, dmap: Val) -> Val {
    let kk = xan_strip_utd(k);
    if (!pairp(kk)) {
        None
    } else if (al_eq(head(kk), sym("struct")) && (!smap.is_none()) && smap.contains_key(head(tail(kk)))) {
        xan_t12_fspecs_refined_p(al_at(smap.get(head(tail(kk))), 1))
    } else if (al_eq(head(kk), sym("data")) && (!dmap.is_none()) && dmap.contains_key(head(tail(kk)))) {
        al_or(
            xan_t12_variants_refined_p(al_at(dmap.get(head(tail(kk))), 1)),
            || xan_t12_args_have_inv_p(tail(tail(kk)))
        )
    } else {
        None
    }
}

/// True when any argument type expression in `args` is a refined wrapper or closed singleton symbol union.
pub fn xan_t12_ty_args_have_inv_p(args: Val) -> Val {
    if (!pairp(args)) {
        None
    } else if ((!xan_t12_fty_ref(head(args)).is_none()) ||
        al_truthy(&(xan_t12_closed_symset_type_p(head(args))))) {
        true
    } else {
        xan_t12_ty_args_have_inv_p(tail(args))
    }
}

/// Record every generic ADT name in `ty` that is instantiated with a refined or closed-symbol-union type argument.
pub fn xan_t12_ty_collect_inv_adts(ty: Val, dmap: Val, acc: Val) -> Val {
    if (pairp(ty) &&
        al_truthy(&(xan_proper_list_p(ty))) &&
        symbolp(head(ty)) &&
        (!dmap.is_none()) &&
        dmap.contains_key(head(ty)) &&
        al_truthy(&(xan_t12_ty_args_have_inv_p(tail(ty))))) {
        map_put(acc, head(ty), true)
    } else {
        acc
    }
}

/// Scan a list of signature types for generic ADTs instantiated with refined or closed-symbol-union type arguments.
pub fn xan_t12_tys_collect_inv_adts(tys: Val, dmap: Val, acc: Val) -> Val {
    if tys.is_none() {
        acc
    } else {
        xan_t12_tys_collect_inv_adts(tail(tys), dmap, xan_t12_ty_collect_inv_adts(head(tys), dmap, acc))
    }
}

/// Scan a list of `(name . type)` field specs for generic ADTs instantiated with refined or closed-symbol-union args.
pub fn xan_t12_fspecs_collect_inv_adts(fspecs: Val, dmap: Val, acc: Val) -> Val {
    if fspecs.is_none() {
        acc
    } else {
        xan_t12_fspecs_collect_inv_adts(tail(fspecs), dmap, xan_t12_ty_collect_inv_adts(xan_t12_fty_base(tail(head(fspecs))), dmap, acc))
    }
}

/// Scan all struct declarations in `smap` for fields instantiating a generic ADT with invariants.
pub fn xan_t12_smap_collect_inv_adts(snames: Val, smap: Val, dmap: Val, acc: Val) -> Val {
    if snames.is_none() {
        acc
    } else {
        let srec = smap.get(head(snames));
        xan_t12_smap_collect_inv_adts(tail(snames), smap, dmap, (if srec.is_none() { acc } else { xan_t12_fspecs_collect_inv_adts(al_at(srec, 1), dmap, acc) }))
    }
}

/// Scan all variant field lists of one ADT for fields instantiating a generic ADT with invariants.
pub fn xan_t12_vars_collect_inv_adts(vs: Val, dmap: Val, acc: Val) -> Val {
    if vs.is_none() {
        acc
    } else {
        xan_t12_vars_collect_inv_adts(tail(vs), dmap, xan_t12_fspecs_collect_inv_adts(tail(head(vs)), dmap, acc))
    }
}

/// Scan all `data` declarations in `dmap` for variant fields instantiating a generic ADT with invariants.
pub fn xan_t12_dmap_collect_inv_adts(dnames: Val, dmap: Val, acc: Val) -> Val {
    if dnames.is_none() {
        acc
    } else {
        let drec = dmap.get(head(dnames));
        xan_t12_dmap_collect_inv_adts(tail(dnames), dmap, (if drec.is_none() { acc } else { xan_t12_vars_collect_inv_adts(al_at(drec, 1), dmap, acc) }))
    }
}

/// Collect every generic ADT name whose signature or struct/ADT field uses a refined or closed-symbol-union type
/// argument anywhere in the program, so effectful bodies cannot construct unchecked instances of those generic ADTs.
pub fn xan_t12_collect_inv_adts(defuns: Val, smap: Val, dmap: Val, acc: Val) -> Val {
    let a0 = if smap.is_none() {
        acc
    } else {
        xan_t12_smap_collect_inv_adts(map_keys(smap), smap, dmap, acc)
    };
    let a1 = (if dmap.is_none() { a0 } else { xan_t12_dmap_collect_inv_adts(map_keys(dmap), dmap, a0) });
    xan_t12_defuns_collect_inv_adts(defuns, dmap, a1)
}

/// Collect generic ADTs instantiated with invariants across every defun's parameter and return types.
pub fn xan_t12_defuns_collect_inv_adts(defuns: Val, dmap: Val, acc: Val) -> Val {
    if defuns.is_none() {
        acc
    } else {
        let d = head(defuns);
        let __th_1 = acc;
        let __th_2 = xan_t12_tys_collect_inv_adts(al_at(d, 2), dmap, __th_1);
        let __th_3 = xan_t12_ty_collect_inv_adts(al_at(d, 3), dmap, __th_2);
        xan_t12_defuns_collect_inv_adts(tail(defuns), dmap, __th_3)
    }
}

/// Does a call head construct or functionally update a value whose type carries a declared or instantiated invariant?
pub fn xan_t12_inv_ctor_p(hd: Val, sopmap: Val, vmap: Val, inv_adts: Val) -> Val {
    if ((!sopmap.is_none()) && sopmap.contains_key(hd)) {
        let d = sopmap.get(hd);
        if (al_eq(al_at(d, 0), sym("make")) || al_eq(al_at(d, 0), sym("with"))) {
            al_or(
                xan_t12_fspecs_refined_p(al_at(al_at(d, 2), 1)),
                || ((!inv_adts.is_none()) && inv_adts.contains_key(al_at(d, 1)))
            )
        } else {
            None
        }
    } else if ((!vmap.is_none()) && vmap.contains_key(hd)) {
        let vrec = vmap.get(hd);
        al_or(
            xan_t12_fspecs_refined_p(al_at(vrec, 2)),
            || ((!inv_adts.is_none()) && inv_adts.contains_key(al_at(vrec, 0)))
        )
    } else {
        None
    }
}

/// True when any parameter kind in `ks` carries an invariant: a closed symbol union, a refined kind, or a struct or
/// ADT kind that carries one through its declaration or type arguments (`inv-set` from `xan-t14-inv-types`).
pub fn xan_t12_params_have_inv_p(ks: Val, inv_set: Val) -> Val {
    xan_t14_kind_inv_in_p(ks, inv_set)
}

/// Collect every typed pure function in `tsigs` whose entry assumes a precondition or invariant-bearing generic ADT
/// parameter, since a non-pure or effect-polymorphic body raises no proof obligations to discharge it.
pub fn xan_t12_collect_inv_fns_loop(names: Val, tsigs: Val, inv_set: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let nm = head(names);
        let sig = tsigs.get(nm);
        let has_inv = if (!sig.is_none()) {
            if (!((al_at(sig, 3)).is_none())) {
                true
            } else {
                xan_t12_params_have_inv_p(al_at(sig, 1), inv_set)
            }
        } else {
            None
        };
        xan_t12_collect_inv_fns_loop(tail(names), tsigs, inv_set, (if al_truthy(&(has_inv)) { map_put(acc, nm, true) } else { acc }))
    }
}

/// Map every pure function requiring caller-discharged preconditions or invariant-carrying args to `t`; when any
/// declared type carries an invariant, the raw positional writes `vec-set` and `put` join the set, since an
/// effectful body could forge a payload with them.
pub fn xan_t12_collect_inv_fns(tsigs: Val, inv_set: Val) -> Val {
    let fns = if tsigs.is_none() {
        HashMap::new()
    } else {
        xan_t12_collect_inv_fns_loop(map_keys(tsigs), tsigs, inv_set, HashMap::new())
    };
    if (inv_set.len() == 0) {
        fns
    } else {
        map_put(map_put(fns, sym("vec-set"), true), sym("put"), true)
    }
}

/// Extract parameter variable names from a lambda parameter list (bare, typed, refined, or `&rest`).
pub fn xan_t12_eff_lam_pnames(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        acc
    } else if (symbolp(head(ps)) && al_truthy(&(xan_rest_kw_p(head(ps))))) {
        xan_t12_eff_lam_pnames(tail(ps), acc)
    } else if al_truthy(&(xan_name_sym_p(head(ps)))) {
        xan_t12_eff_lam_pnames(tail(ps), map_put(acc, head(ps), true))
    } else if (pairp(head(ps)) && al_truthy(&(xan_name_sym_p(head(head(ps)))))) {
        xan_t12_eff_lam_pnames(tail(ps), map_put(acc, head(head(ps)), true))
    } else {
        xan_t12_eff_lam_pnames(tail(ps), acc)
    }
}

/// Skip optional `-> RetType` and `(!eff)` annotations at the head of a lambda body list.
pub fn xan_t12_eff_lam_body(rest: Val) -> Val {
    let r1 = if (pairp(rest) && al_truthy(&(xan_arrow_sym_p(head(rest)))) && pairp(tail(rest))) {
        tail(tail(rest))
    } else {
        rest
    };
    let r2 = if (pairp(r1) && al_truthy(&(xan_cap_form_p(head(r1)))) && pairp(tail(r1))) {
        tail(r1)
    } else {
        r1
    };
    r2
}

/// Walk a list of expressions inside a non-pure body under lexical binder set `bnd`.
pub fn xan_t12_walk_eff_list(xs: Val, bnd: Val, sopmap: Val, vmap: Val, inv_adts: Val, inv_fns: Val, fname: Val) -> Val {
    if (!pairp(xs)) {
        cons(true, None)
    } else {
        xan_let_ok(
            (_r(xan_t12_walk_eff_expr(head(xs), bnd, sopmap, vmap, inv_adts, inv_fns, fname)))(),
            xan_t12_walk_eff_list(tail(xs), bnd, sopmap, vmap, inv_adts, inv_fns, fname)
        )
    }
}

/// Walk `let`/`let*`/`par-let` binding RHSes (skipping type annotations) and return the extended binder map.
pub fn xan_t12_walk_eff_binds(bs: Val, bnd: Val, cur_bnd: Val, seq_p: Val, sopmap: Val, vmap: Val, inv_adts: Val, inv_fns: Val, fname: Val) -> Val {
    if (!pairp(bs)) {
        cons(true, cur_bnd)
    } else {
        let b = head(bs);
        if (!(pairp(b) && al_truthy(&(xan_proper_list_p(b))) && (xan_proper_list_len(b) >= 2))) {
            xan_t12_walk_eff_binds(tail(bs), bnd, cur_bnd, seq_p, sopmap, vmap, inv_adts, inv_fns, fname)
        } else {
            let lp = (if (xan_proper_list_len(b) == 2) { xan_let_lhs_parts(head(b)) } else { None });
            let vnm = (if (!lp.is_none()) { head(lp) } else { (if al_truthy(&(xan_name_sym_p(head(b)))) { head(b) } else { None }) });
            let rhs = xan_t12_last_of(b);
            let eval_bnd = (if al_truthy(&(seq_p)) { cur_bnd } else { bnd });
            xan_let_ok(
                (_r(xan_t12_walk_eff_expr(rhs, eval_bnd, sopmap, vmap, inv_adts, inv_fns, fname)))(),
                xan_t12_walk_eff_binds(tail(bs), bnd, (if vnm.is_none() { cur_bnd } else { map_put(cur_bnd, vnm, true) }), seq_p, sopmap, vmap, inv_adts, inv_fns, fname)
            )
        }
    }
}

/// Walk `match` clauses in a non-pure body, skipping constructor heads in patterns while checking guards and bodies.
pub fn xan_t12_walk_eff_match(cls: Val, bnd: Val, sopmap: Val, vmap: Val, inv_adts: Val, inv_fns: Val, fname: Val) -> Val {
    if (!pairp(cls)) {
        cons(true, None)
    } else {
        let sr = xan_split_match_clause(head(cls));
        if (al_at(sr, 0)).is_none() {
            xan_t12_walk_eff_match(tail(cls), bnd, sopmap, vmap, inv_adts, inv_fns, fname)
        } else {
            let pvars = xan_pat_var_list(al_at(sr, 1), vmap, None);
            let bnd1 = xan_mod_bind_syms(pvars, bnd);
            xan_let_ok(
                (_g(
                    if al_truthy(&(al_at(sr, 2))) {
                        xan_t12_walk_eff_expr(al_at(sr, 3), bnd1, sopmap, vmap, inv_adts, inv_fns, fname)
                    } else {
                        cons(true, None)
                    }
                ))(_b(xan_t12_walk_eff_list(al_at(sr, 4), bnd1, sopmap, vmap, inv_adts, inv_fns, fname))),
                xan_t12_walk_eff_match(tail(cls), bnd, sopmap, vmap, inv_adts, inv_fns, fname)
            )
        }
    }
}

/// Walk `case` clauses in a non-pure body, skipping literal datum key lists and checking clause bodies.
pub fn xan_t12_walk_eff_case(cls: Val, bnd: Val, sopmap: Val, vmap: Val, inv_adts: Val, inv_fns: Val, fname: Val) -> Val {
    if (!pairp(cls)) {
        cons(true, None)
    } else {
        let cl = head(cls);
        xan_let_ok(
            (_b(
                if pairp(cl) {
                    xan_t12_walk_eff_list(tail(cl), bnd, sopmap, vmap, inv_adts, inv_fns, fname)
                } else {
                    cons(true, None)
                }
            ))(),
            xan_t12_walk_eff_case(tail(cls), bnd, sopmap, vmap, inv_adts, inv_fns, fname)
        )
    }
}

/// Walk one expression in a non-pure or effect-polymorphic body, rejecting any unshadowed reference (direct call,
/// `funcall`, `apply`, `#'`, `pmap-vec`, or value use) to an invariant constructor/maker/updater or to a pure
/// function whose preconditions or refined generic-ADT parameters cannot be discharged in a non-pure body.
pub fn xan_t12_walk_eff_expr(e: Val, bnd: Val, sopmap: Val, vmap: Val, inv_adts: Val, inv_fns: Val, fname: Val) -> Val {
    if symbolp(e) {
        if ((!bnd.is_none()) && bnd.contains_key(e)) {
            cons(true, None)
        } else if al_truthy(&(xan_t12_inv_ctor_p(e, sopmap, vmap, inv_adts))) {
            cons(
                None,
                concat("Effectful function '", fname.to_string(), "' builds or references '", e.to_string(), "', whose type declares a field invariant: an effectful body raises no proof", " obligations, so nothing could establish it (construct the value in a pure function)")
            )
        } else if ((al_eq(e, sym("vec-set")) || al_eq(e, sym("put"))) &&
            (!inv_fns.is_none()) &&
            inv_fns.contains_key(e)) {
            cons(
                None,
                concat("Effectful function '", fname.to_string(), "' uses '", e.to_string(), "' in a program whose declared types", " carry field invariants: a raw positional write could forge such a payload (fail closed)")
            )
        } else if ((!inv_fns.is_none()) && inv_fns.contains_key(e)) {
            cons(
                None,
                concat("Effectful function '", fname.to_string(), "' calls or references '", e.to_string(), "', whose precondition or refined parameter invariant cannot be discharged in a", " non-pure body (call it from a pure function)")
            )
        } else {
            cons(true, None)
        }
    } else if ((!pairp(e)) || (!al_truthy(&(xan_proper_list_p(e))))) {
        cons(true, None)
    } else if al_eq(head(e), sym("quote")) {
        cons(true, None)
    } else if (symbolp(head(e)) &&
        (al_eq(head(e), sym("let")) || al_eq(head(e), sym("let*")) || al_eq(head(e), sym("par-let"))) &&
        (xan_proper_list_len(e) >= 2) &&
        al_truthy(&(xan_proper_list_p(head(tail(e)))))) {
        xan_let_ok(
            (bnd1(xan_t12_walk_eff_binds(head(tail(e)), bnd, bnd, al_eq(head(e), sym("let*")), sopmap, vmap, inv_adts, inv_fns, fname)))(),
            xan_t12_walk_eff_list(tail(tail(e)), bnd1, sopmap, vmap, inv_adts, inv_fns, fname)
        )
    } else if (symbolp(head(e)) &&
        (al_eq(head(e), sym("bind")) || al_eq(head(e), sym("mv-let"))) &&
        (xan_proper_list_len(e) >= 4) &&
        al_truthy(&(xan_proper_list_p(head(tail(e)))))) {
        xan_let_ok(
            (_p_2(xan_t12_walk_eff_expr(nth(2, e), bnd, sopmap, vmap, inv_adts, inv_fns, fname)))(),
            xan_t12_walk_eff_list(tail(tail(tail(e))), xan_t12_eff_lam_pnames(head(tail(e)), bnd), sopmap, vmap, inv_adts, inv_fns, fname)
        )
    } else if (symbolp(head(e)) &&
        al_eq(head(e), sym("lambda")) &&
        (xan_proper_list_len(e) >= 3) &&
        al_truthy(&(xan_proper_list_p(head(tail(e)))))) {
        xan_t12_walk_eff_list(xan_t12_eff_lam_body(tail(tail(e))), xan_t12_eff_lam_pnames(head(tail(e)), bnd), sopmap, vmap, inv_adts, inv_fns, fname)
    } else if (symbolp(head(e)) && al_eq(head(e), sym("match")) && (xan_proper_list_len(e) >= 2)) {
        xan_let_ok(
            (_s(xan_t12_walk_eff_expr(head(tail(e)), bnd, sopmap, vmap, inv_adts, inv_fns, fname)))(),
            xan_t12_walk_eff_match(tail(tail(e)), bnd, sopmap, vmap, inv_adts, inv_fns, fname)
        )
    } else if (symbolp(head(e)) && al_eq(head(e), sym("case")) && (xan_proper_list_len(e) >= 2)) {
        xan_let_ok(
            (_s(xan_t12_walk_eff_expr(head(tail(e)), bnd, sopmap, vmap, inv_adts, inv_fns, fname)))(),
            xan_t12_walk_eff_case(tail(tail(e)), bnd, sopmap, vmap, inv_adts, inv_fns, fname)
        )
    } else if (symbolp(head(e)) && al_eq(head(e), sym("the")) && (xan_proper_list_len(e) == 3)) {
        xan_t12_walk_eff_expr(nth(2, e), bnd, sopmap, vmap, inv_adts, inv_fns, fname)
    } else {
        xan_t12_walk_eff_list(e, bnd, sopmap, vmap, inv_adts, inv_fns, fname)
    }
}

/// Walk all non-pure defuns rejecting unchecked invariant constructions and calls into invariant-assuming pure defs.
pub fn xan_t12_check_eff_ctors_loop(defuns: Val, sopmap: Val, vmap: Val, inv_adts: Val, inv_fns: Val) -> Val {
    if defuns.is_none() {
        cons(true, None)
    } else {
        let d = head(defuns);
        if al_eq(al_at(d, 4), sym("pure")) {
            xan_t12_check_eff_ctors_loop(tail(defuns), sopmap, vmap, inv_adts, inv_fns)
        } else {
            xan_let_ok(
                (_r(xan_t12_walk_eff_list(al_at(d, 9), xan_mod_bind_syms(al_at(d, 1), HashMap::new()), sopmap, vmap, inv_adts, inv_fns, al_at(d, 0))))(),
                xan_t12_check_eff_ctors_loop(tail(defuns), sopmap, vmap, inv_adts, inv_fns)
            )
        }
    }
}

/// Program-wide guard: a declared or instantiated invariant may only be established or consumed where the kernel checks it.
pub fn xan_t12_check_eff_ctors_in(defuns: Val, sopmap: Val, vmap: Val, smap: Val, dmap: Val, tsigs: Val) -> Val {
    let inv_set = xan_t14_inv_types(smap, dmap);
    xan_t12_check_eff_ctors_loop(defuns, sopmap, vmap, xan_t12_collect_inv_adts(defuns, smap, dmap, inv_set), xan_t12_collect_inv_fns(tsigs, inv_set))
}

/// Wrapper preserving the 3-argument signature for callers without `smap`, `dmap`, or `tsigs`.
pub fn xan_t12_check_eff_ctors(defuns: Val, sopmap: Val, vmap: Val) -> Val {
    xan_t12_check_eff_ctors_loop(defuns, sopmap, vmap, HashMap::new(), HashMap::new())
}

/// Does a raw alias target mention any refinement alias name anywhere inside it?
pub fn xan_t12_raw_ref_loop(stk: Val, rawmap: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if (symbolp(e) && (!rawmap.is_none()) && rawmap.contains_key(e)) {
            true
        } else if pairp(e) {
            xan_t12_raw_ref_loop(cons(head(e), cons(tail(e), rem)), rawmap)
        } else {
            xan_t12_raw_ref_loop(rem, rawmap)
        }
    }
}

/// An alias target that MENTIONS a refinement without being one would expand to the bare base and erase the
/// predicate at every use of the alias, so it fails closed here beside the existing alias cycle and size checks.
/// A bare alias to a refined alias is not caught: the inheritance pass already gave it its own refinement.
pub fn xan_t12_check_alias_refines(anames: Val, amap: Val, rawmap: Val) -> Val {
    if anames.is_none() {
        cons(true, None)
    } else {
        let an = head(anames);
        let arec = amap.get(an);
        let tgt = (if arec.is_none() { None } else { al_at(arec, 1) });
        if (rawmap.contains_key(an) ||
            arec.is_none() ||
            (!(al_truthy(&(xan_t12_raw_ref_loop(vec![tgt], rawmap)))))) {
            xan_t12_check_alias_refines(tail(anames), amap, rawmap)
        } else {
            cons(
                None,
                concat("Type alias '", an.to_string(), "' mentions a refinement type alias where its predicate would be erased: ", tgt.to_string())
            )
        }
    }
}

/// Reject a refinement binder that shadows a declared nominal struct/ADT name or a builtin operation: the
/// predicate would then read as if it constrained that declaration rather than the refined value. Type aliases
/// (`amap`) are scoped per declaration and do not block binders in other aliases.
pub fn xan_t12_bad_binder_p(b: Val, tmap: Val, amap: Val, own: Val) -> Val {
    if (!(al_eq(b, own))) {
        if ((!tmap.is_none()) && tmap.contains_key(b) && (amap.is_none() || (!amap.contains_key(b)))) {
            true
        } else {
            xan_reserved_op_p(b)
        }
    } else {
        None
    }
}

/// True when a field type expression stores an invariant: a refinement or closed symbol union at any depth, or a
/// mention of a struct or ADT name already known to carry one.
pub fn xan_t14_ty_inv_p(stk: Val, inv_set: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let ty = head(stk);
        if (!xan_t12_fty_ref(ty).is_none()) {
            true
        } else if al_truthy(&(xan_t12_closed_symset_type_p(ty))) {
            true
        } else if symbolp(ty) {
            if ((!ty.is_none()) && inv_set.contains_key(ty)) {
                true
            } else {
                xan_t14_ty_inv_p(tail(stk), inv_set)
            }
        } else if (pairp(ty) && al_truthy(&(xan_proper_list_p(ty))) && (!(al_eq(head(ty), sym("quote"))))) {
            xan_t14_ty_inv_p(xan_rev_append(ty, tail(stk)), inv_set)
        } else {
            xan_t14_ty_inv_p(tail(stk), inv_set)
        }
    }
}

/// Field type expressions of every variant of one ADT record.
pub fn xan_t14_variant_ftys(vs: Val, acc: Val) -> Val {
    if (!pairp(vs)) {
        acc
    } else {
        xan_t14_variant_ftys(tail(vs), xan_t14_fspec_ftys(tail(head(vs)), acc))
    }
}

/// Field type expressions of a `(name . type)` field-spec list.
pub fn xan_t14_fspec_ftys(fs: Val, acc: Val) -> Val {
    if (!pairp(fs)) {
        acc
    } else {
        xan_t14_fspec_ftys(tail(fs), cons(tail(head(fs)), acc))
    }
}

/// One fixpoint round: adds every struct or ADT name whose fields carry an invariant; returns (changed . set).
pub fn xan_t14_inv_round(names: Val, smap: Val, dmap: Val, set_2: Val, changed: Val) -> Val {
    if names.is_none() {
        cons(changed, set_2)
    } else {
        let nm = head(names);
        let ftys = (if ((!smap.is_none()) && smap.contains_key(nm)) { xan_t14_fspec_ftys(al_at(smap.get(nm), 1), None) } else { (if ((!dmap.is_none()) && dmap.contains_key(nm)) { xan_t14_variant_ftys(al_at(dmap.get(nm), 1), None) } else { None }) });
        if (set_2.contains_key(nm) || (!(al_truthy(&(xan_t14_ty_inv_p(ftys, set_2)))))) {
            xan_t14_inv_round(tail(names), smap, dmap, set_2, changed)
        } else {
            xan_t14_inv_round(tail(names), smap, dmap, map_put(set_2, nm, true), true)
        }
    }
}

/// Iterates the round until no name is added; bounded by the number of declarations.
pub fn xan_t14_inv_fix(names: Val, smap: Val, dmap: Val, set_2: Val, fuel: Val) -> Val {
    let r = xan_t14_inv_round(names, smap, dmap, set_2, None);
    if (head(r).is_none() || (fuel <= 0)) {
        tail(r)
    } else {
        xan_t14_inv_fix(names, smap, dmap, tail(r), al_wrap((fuel - 1)))
    }
}

/// Every declared struct or ADT whose values carry a field invariant directly or through a nested field, so an
/// unchecked value of that type could break an invariant some `match` binder or accessor assumes.
pub fn xan_t14_inv_types(smap: Val, dmap: Val) -> Val {
    let names = xan_rev_append(
        (if smap.is_none() { None } else { map_keys(smap) }),
        (if dmap.is_none() { None } else { map_keys(dmap) })
    );
    xan_t14_inv_fix(names, smap, dmap, HashMap::new(), al_wrap((1 + xan_proper_list_len(names))))
}

/// True when a semantic kind carries an invariant anywhere: a refined or closed-union kind, or a struct or ADT kind
/// whose declaration (or any type argument) carries one.
pub fn xan_t14_kind_inv_in_p(stk: Val, inv_set: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let k = xan_strip_utd(head(stk));
        if (al_truthy(&(xan_t12_ref_k_p(k))) ||
            al_truthy(&(xan_t12_symset_k_p(k))) ||
            al_truthy(&(xan_t18_ref_container_kind_p(k)))) {
            true
        } else if (!(pairp(k) && al_truthy(&(xan_proper_list_p(k))))) {
            xan_t14_kind_inv_in_p(tail(stk), inv_set)
        } else if ((al_eq(head(k), sym("struct")) || al_eq(head(k), sym("data"))) &&
            pairp(tail(k)) &&
            inv_set.contains_key(head(tail(k)))) {
            true
        } else {
            xan_t14_kind_inv_in_p(xan_rev_append(tail(k), tail(stk)), inv_set)
        }
    }
}

/// True when a parameter or field slot stores a struct or ADT whose invariant the receiver assumes; a bare refined or
/// closed-union slot is excluded, since its `requires` is proved at every call site, and container elements stay
/// unvalidated in the receiver anyway.
pub fn xan_t14_slot_inv_p(k: Val, inv_set: Val) -> Val {
    let kk = xan_strip_utd(k);
    if (!pairp(kk)) {
        None
    } else if al_truthy(&(xan_t18_ref_container_kind_p(kk))) {
        true
    } else if ((al_eq(head(kk), sym("struct")) || al_eq(head(kk), sym("data"))) && pairp(tail(kk))) {
        if inv_set.contains_key(head(tail(kk))) {
            true
        } else {
            xan_t14_kind_inv_in_p(tail(tail(kk)), inv_set)
        }
    } else if al_eq(head(kk), sym("opt")) {
        xan_t14_slot_inv_p(tail(kk), inv_set)
    } else if (al_eq(head(kk), sym("union")) || al_eq(head(kk), sym("tuple"))) {
        xan_t14_slots_inv_p(tail(kk), inv_set)
    } else {
        None
    }
}

/// True when any kind in a member list is an invariant-carrying slot.
pub fn xan_t14_slots_inv_p(ks: Val, inv_set: Val) -> Val {
    if (!pairp(ks)) {
        None
    } else if al_truthy(&(xan_t14_slot_inv_p(head(ks), inv_set))) {
        true
    } else {
        xan_t14_slots_inv_p(tail(ks), inv_set)
    }
}

/// True when term `tid` is a `match` binder whose field invariant was assumed from a validated scrutinee.
pub fn xan_t14_ev_inv_ok_p(tid: Val, evs: Val) -> Val {
    if evs.is_none() {
        None
    } else if (al_eq(al_at(head(evs), 0), sym("inv-ok")) && (head(al_at(head(evs), 1)) == tid)) {
        true
    } else {
        xan_t14_ev_inv_ok_p(tid, tail(evs))
    }
}

/// Rejects an unvalidated argument for a slot that stores an invariant-carrying struct or ADT, unless the argument is
/// a `match` binder of a validated scrutinee: the receiver would otherwise assume the invariant of a value nothing
/// checked, laundering a forged payload into a trusted one.
pub fn xan_t14_utd_inv_args(aks: Val, aids: Val, st: Val, pkinds: Val, smap: Val, dmap: Val, what: Val) -> Val {
    if (!al_truthy(&(xan_any_utd_p(aks)))) {
        cons(true, None)
    } else {
        xan_t14_utd_inv_loop(aks, aids, xan_st_evs(st), pkinds, xan_t14_inv_types(smap, dmap), what)
    }
}

/// Walks argument kinds against slot kinds for `xan-t14-utd-inv-args`.
pub fn xan_t14_utd_inv_loop(aks: Val, aids: Val, evs: Val, pkinds: Val, inv_set: Val, what: Val) -> Val {
    if (aks.is_none() || pkinds.is_none() || aids.is_none()) {
        cons(true, None)
    } else if (al_truthy(&(xan_utd_p(head(aks)))) &&
        al_truthy(&(xan_t14_slot_inv_p(head(pkinds), inv_set))) &&
        (!(al_truthy(&(xan_t14_ev_inv_ok_p(head(aids), evs)))))) {
        cons(
            None,
            concat("Verification error: unvalidated argument passed to ", what, " where the slot type carries a field invariant nothing checked (fail closed)")
        )
    } else {
        xan_t14_utd_inv_loop(tail(aks), tail(aids), evs, tail(pkinds), inv_set, what)
    }
}

