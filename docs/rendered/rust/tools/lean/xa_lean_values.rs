// [Alien pure view (rust) | 193 fns, 0 structs | 0 effectful]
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

/// Validates `case` clauses, rejecting improper key lists and multiple `else`/`t` defaults.
pub fn xal_valid_case_clauses_p(cls: Val, seen_def: Val) -> Val {
    if cls.is_none() {
        true
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xal_proper_list_p(cl))) && (xal_proper_list_len(cl) >= 2))) {
            None
        } else {
            let k = head(cl);
            if (al_eq(k, sym("else")) || al_eq(k, true)) {
                if al_truthy(&(seen_def)) {
                    None
                } else {
                    xal_valid_case_clauses_p(tail(cls), true)
                }
            } else if (pairp(k) && (!al_truthy(&(xal_proper_list_p(k))))) {
                None
            } else {
                xal_valid_case_clauses_p(tail(cls), seen_def)
            }
        }
    }
}

/// Scans `case` clauses for one keyed by a bare vector literal `#(a ...)`, stopping at the first non-clause.
pub fn xal_case_bare_vec_key_loop(cls: Val) -> Val {
    if (!pairp(cls)) {
        None
    } else if (pairp(head(cls)) && vecp(head(head(cls)))) {
        true
    } else {
        xal_case_bare_vec_key_loop(tail(cls))
    }
}

/// Detects a `case` form (given its arguments, scrutinee first) with a bare vector clause key: the compiler reads it as
/// the key list `(__xa_vec_lit a ...)`, which the vector-alternative model would misstate, so extraction fails closed.
pub fn xal_case_bare_vec_key_p(args: Val) -> Val {
    (if pairp(args) { xal_case_bare_vec_key_loop(tail(args)) } else { None })
}

/// Runtime `case` key semantics (observed): an atom key is one alternative, a list key is a set of
/// alternatives (each compared with `equal`), nil / () is the empty set (never matches).
/// Collects the alternative datums from a parenthesized `case` key list.
pub fn xal_case_key_list(xs: Val, acc: Val) -> Val {
    if pairp(xs) {
        xal_case_key_list(tail(xs), cons(head(xs), acc))
    } else {
        reverse(acc)
    }
}

/// Normalizes a `case` clause key into its list of `equal`-matched alternatives (empty for `nil`).
pub fn xal_case_key_alts(key: Val, acc: Val) -> Val {
    if key.is_none() {
        None
    } else if pairp(key) {
        xal_case_key_list(key, acc)
    } else {
        vec![key]
    }
}

/// Emits nested `aCaseHit __xal_sc [...]` checks for `case` arms, short-circuiting on `else`/`t`.
pub fn xal_emit_case_clauses(clauses: Val, nf: Val, int_vars: Val, tenv: Val, bvars: Val) -> Val {
    if clauses.is_none() {
        "AVal.nil"
    } else {
        let cl = head(clauses);
        let key = head(cl);
        let body = xal_emit_progn(tail(cl), nf, int_vars, tenv, bvars);
        if (al_eq(key, sym("else")) || al_eq(key, true)) {
            body
        } else {
            concat("(if aTruth (aCaseHit __xal_sc [", xal_join(xal_emit_datum_list(xal_case_key_alts(key, None), None), ", "), "])", " then ", body, " else ", xal_emit_case_clauses(tail(clauses), nf, int_vars, tenv, bvars), ")")
        }
    }
}

/// Rebuilds a reversed `(list p1 p2 ...)` pattern into nested `(cons p1 (cons p2 nil))` patterns.
pub fn xal_desugar_list_pat_rev(rpats: Val, acc: Val) -> Val {
    if rpats.is_none() {
        acc
    } else {
        xal_desugar_list_pat_rev(tail(rpats), vec![sym("cons"), head(rpats), acc])
    }
}

/// Desugars a `match` `(list ...)` pattern into nested `cons` patterns ending in `nil`.
pub fn xal_desugar_list_pat(pats: Val) -> Val {
    xal_desugar_list_pat_rev(reverse(pats), None)
}

/// Accumulates element-wise `aVecRef` pattern-match conditions across vector/struct/variant fields.
pub fn xal_aval_pat_vec_conds(pats: Val, sv: Val, idx: Val, vmap: Val, smap: Val, acc: Val) -> Val {
    if pats.is_none() {
        acc
    } else {
        let acc1 = xal_aval_pat_conds(head(pats), concat("(aVecRef ", sv, " (AVal.int ", idx.to_string(), "))"), vmap, smap, acc);
        xal_aval_pat_vec_conds(tail(pats), sv, al_wrap((idx + 1)), vmap, smap, acc1)
    }
}

/// Combines a non-empty list of Lean `Option Bool` pattern-condition expressions using `aPatAnd`.
pub fn xal_aval_join_pat_conds(conds: Val) -> Val {
    xal_fold_left("aPatAnd", tail(conds), head(conds))
}

/// Disjunctively combines per-alternative Lean `Option Bool` predicates for an `(or ...)` match pattern.
pub fn xal_aval_or_conds(alts: Val, sv: Val, vmap: Val, smap: Val, acc: Val) -> Val {
    if alts.is_none() {
        reverse(acc)
    } else {
        let cs = reverse(xal_aval_pat_conds(head(alts), sv, vmap, smap, None));
        let cstr = (if cs.is_none() { "(some true)" } else { xal_aval_join_pat_conds(cs) });
        xal_aval_or_conds(tail(alts), sv, vmap, smap, cons(cstr, acc))
    }
}

/// Compiles an Alien `match` pattern into Lean `Option Bool` predicates over the scrutinee (`none` means opaque/unmodelled).
pub fn xal_aval_pat_conds(pat: Val, sv: Val, vmap: Val, smap: Val, acc: Val) -> Val {
    if al_truthy(&(xal_t18a_pat_p(pat))) {
        xal_t18a_pat_conds(pat, sv, vmap, smap, acc)
    } else if pat.is_none() {
        cons(concat("(some (decide (", sv, " = AVal.nil)))"), acc)
    } else if al_eq(pat, true) {
        cons(concat("(some (decide (", sv, " = aTrue)))"), acc)
    } else if (numberp(pat) || stringp(pat)) {
        cons(concat("(some (decide (", sv, " = ", xal_emit_datum(pat), ")))"), acc)
    } else if vecp(pat) {
        cons(concat("(aPatEq ", sv, " ", xal_emit_datum(pat), ")"), acc)
    } else if symbolp(pat) {
        if al_eq(pat, sym("_")) {
            acc
        } else if ((!vmap.is_none()) && vmap.contains_key(pat) && (al_at(vmap.get(pat), 2)).is_none()) {
            let vi = vmap.get(pat);
            let tag = xal_data_tag(al_at(vi, 0), al_at(vi, 1));
            let c0 = concat("(some (aTruth (aVecP ", sv, ")))");
            let c1 = concat("(some (decide (aVecLen ", sv, " = AVal.int 1)))");
            let c2 = concat("(aPatDataTag ", sv, " ", xal_lean_str(tag), ")");
            cons(c2, cons(c1, cons(c0, acc)))
        } else {
            acc
        }
    } else if (pairp(pat) && al_truthy(&(xal_proper_list_p(pat))) && symbolp(head(pat))) {
        let hd = head(pat);
        let args = tail(pat);
        if (al_eq(hd, sym("quote")) && (xal_proper_list_len(args) == 1)) {
            cons(concat("(aPatEq ", sv, " ", xal_emit_datum(head(args)), ")"), acc)
        } else if al_eq(hd, sym("__xa_vec_lit")) {
            cons(concat("(aPatEq ", sv, " ", xal_emit_datum(pat), ")"), acc)
        } else if al_eq(hd, sym("or")) {
            if args.is_none() {
                cons("(some false)", acc)
            } else {
                let aconds = xal_aval_or_conds(args, sv, vmap, smap, None);
                cons(xal_fold_left("aPatOr", tail(aconds), head(aconds)), acc)
            }
        } else if al_eq(hd, sym("list")) {
            xal_aval_pat_conds(xal_desugar_list_pat(args), sv, vmap, smap, acc)
        } else if (al_eq(hd, sym("cons")) && (xal_proper_list_len(args) == 2)) {
            let __th_1 = acc;
            let __th_2 = cons(concat("(some (aTruth (aPairp ", sv, ")))"), __th_1);
            let __th_3 = xal_aval_pat_conds(nth(0, args), concat("(aCar ", sv, ")"), vmap, smap, __th_2);
            xal_aval_pat_conds(nth(1, args), concat("(aCdr ", sv, ")"), vmap, smap, __th_3)
        } else if al_eq(hd, sym("vec")) {
            let k = xal_proper_list_len(args);
            let acc1 = cons(
                concat("(some (decide (aVecLen ", sv, " = AVal.int ", k.to_string(), ")))"),
                cons(concat("(some (aTruth (aVecP ", sv, ")))"), acc)
            );
            xal_aval_pat_vec_conds(args, sv, 0, vmap, smap, acc1)
        } else if ((!vmap.is_none()) && vmap.contains_key(hd)) {
            let vi = vmap.get(hd);
            let k = xal_proper_list_len(al_at(vi, 2));
            if (!(xal_proper_list_len(args) == k)) {
                cons("(some false)", acc)
            } else {
                let tag = xal_data_tag(al_at(vi, 0), al_at(vi, 1));
                let c0 = concat("(some (aTruth (aVecP ", sv, ")))");
                let c1 = concat("(some (decide (aVecLen ", sv, " = AVal.int ", (al_wrap((k + 1))).to_string(), ")))");
                let c2 = concat("(aPatDataTag ", sv, " ", xal_lean_str(tag), ")");
                xal_aval_pat_vec_conds(args, sv, 1, vmap, smap, cons(c2, cons(c1, cons(c0, acc))))
            }
        } else if ((!smap.is_none()) && smap.contains_key(hd)) {
            let sr = smap.get(hd);
            let k = xal_proper_list_len(al_at(sr, 1));
            if (!(xal_proper_list_len(args) == k)) {
                cons("(some false)", acc)
            } else {
                let gpred = xal_struct_guard_pred(hd, sr);
                let c0 = concat("(some (", gpred, " ", sv, "))");
                xal_aval_pat_vec_conds(args, sv, 1, vmap, smap, cons(c0, acc))
            }
        } else {
            cons("(some false)", acc)
        }
    } else {
        cons("(some false)", acc)
    }
}

/// Accumulates `aVecRef` field bindings for sub-patterns of a vector, struct, or data-variant pattern.
pub fn xal_aval_pat_vec_binds(pats: Val, sv: Val, idx: Val, vmap: Val, smap: Val, bnds: Val, bvs: Val) -> Val {
    if pats.is_none() {
        cons(bnds, bvs)
    } else {
        let res = xal_aval_pat_binds(head(pats), concat("(aVecRef ", sv, " (AVal.int ", idx.to_string(), "))"), vmap, smap, bnds, bvs);
        xal_aval_pat_vec_binds(tail(pats), sv, al_wrap((idx + 1)), vmap, smap, head(res), tail(res))
    }
}

/// Extracts Lean `(var . scrutinee-projection)` bindings introduced by a `match` pattern (an `else` left after
/// `xal-mnorm-pat` binds like any variable).
pub fn xal_aval_pat_binds(pat: Val, sv: Val, vmap: Val, smap: Val, bnds: Val, bvs: Val) -> Val {
    if al_truthy(&(xal_t18a_pat_p(pat))) {
        xal_t18a_pat_binds(pat, sv, vmap, smap, bnds, bvs)
    } else if (pat.is_none() || al_eq(pat, true) || numberp(pat) || stringp(pat)) {
        cons(bnds, bvs)
    } else if symbolp(pat) {
        if (al_eq(pat, sym("_")) ||
            ((!vmap.is_none()) && vmap.contains_key(pat) && (al_at(vmap.get(pat), 2)).is_none())) {
            cons(bnds, bvs)
        } else {
            cons(cons(cons(xal_lean_var(pat), sv), bnds), cons(pat, bvs))
        }
    } else if (pairp(pat) && al_truthy(&(xal_proper_list_p(pat))) && symbolp(head(pat))) {
        let hd = head(pat);
        let args = tail(pat);
        if al_eq(hd, sym("quote")) {
            cons(bnds, bvs)
        } else if al_eq(hd, sym("list")) {
            xal_aval_pat_binds(xal_desugar_list_pat(args), sv, vmap, smap, bnds, bvs)
        } else if (al_eq(hd, sym("cons")) && (xal_proper_list_len(args) == 2)) {
            let r1 = xal_aval_pat_binds(nth(0, args), concat("(aCar ", sv, ")"), vmap, smap, bnds, bvs);
            xal_aval_pat_binds(nth(1, args), concat("(aCdr ", sv, ")"), vmap, smap, head(r1), tail(r1))
        } else if al_eq(hd, sym("vec")) {
            xal_aval_pat_vec_binds(args, sv, 0, vmap, smap, bnds, bvs)
        } else if (((!vmap.is_none()) && vmap.contains_key(hd)) || ((!smap.is_none()) && smap.contains_key(hd))) {
            xal_aval_pat_vec_binds(args, sv, 1, vmap, smap, bnds, bvs)
        } else {
            cons(bnds, bvs)
        }
    } else {
        cons(bnds, bvs)
    }
}

/// Wraps an emitted match arm body in nested Lean `let` bindings for all pattern variables.
pub fn xal_aval_wrap_binds_rev(rbnds: Val, bstr: Val) -> Val {
    if rbnds.is_none() {
        bstr
    } else {
        let b = head(rbnds);
        xal_aval_wrap_binds_rev(tail(rbnds), concat("(let ", head(b), " := ", tail(b), "; ", bstr, ")"))
    }
}

/// Reports whether any sub-pattern in an `(or ...)` list matches a declared `data` ADT constructor.
pub fn xal_pat_list_has_adt_p(pats: Val, vmap: Val) -> Val {
    if pats.is_none() {
        None
    } else if al_truthy(&(xal_pat_has_adt_p(head(pats), vmap))) {
        true
    } else {
        xal_pat_list_has_adt_p(tail(pats), vmap)
    }
}

/// Checks whether a single pattern references a `data` variant constructor (including inside `or`).
pub fn xal_pat_has_adt_p(pat: Val, vmap: Val) -> Val {
    if (symbolp(pat) &&
        (!(al_eq(pat, true))) &&
        (!(al_eq(pat, sym("else")))) &&
        (!(al_eq(pat, sym("_")))) &&
        vmap.contains_key(pat)) {
        true
    } else if (pairp(pat) &&
        symbolp(head(pat)) &&
        al_truthy(&(xaln_tag_p(pat, sym("or")))) &&
        al_truthy(&(xal_proper_list_p(pat)))) {
        xal_pat_list_has_adt_p(tail(pat), vmap)
    } else if (pairp(pat) && symbolp(head(pat)) && vmap.contains_key(head(pat))) {
        true
    } else {
        None
    }
}

/// Detects ADT matches so a bare `t` arm acts as a wildcard fallback matching compiler semantics.
pub fn xal_match_has_adt_p(clauses: Val, vmap: Val) -> Val {
    if (clauses.is_none() || vmap.is_none()) {
        None
    } else {
        let cl = head(clauses);
        if (!pairp(cl)) {
            xal_match_has_adt_p(tail(clauses), vmap)
        } else if al_truthy(&(xal_pat_has_adt_p(head(cl), vmap))) {
            true
        } else {
            xal_match_has_adt_p(tail(clauses), vmap)
        }
    }
}

/// Recognizes a bare `t` alternative of an `(or ...)` pattern: a literal `t`, never an ADT wildcard (an `else`
/// alternative is an ordinary binder).
pub fn xal_pat_or_lit_t_p(pat: Val) -> Val {
    al_eq(pat, true)
}

/// Tags each match clause with whether it originated from an expanded `(or ...)` pattern.
pub fn xal_tag_match_clauses(clauses: Val, from_or: Val, acc: Val) -> Val {
    if clauses.is_none() {
        reverse(acc)
    } else {
        xal_tag_match_clauses(tail(clauses), from_or, cons(vec![head(clauses), from_or], acc))
    }
}

/// Expands an `(or p1 p2 ...)` arm into individual tagged clauses so `t`/`else` inside `or` stays literal.
pub fn xal_match_expand_or_tagged_rev(ralts: Val, rest_cl: Val, rest: Val) -> Val {
    if ralts.is_none() {
        rest
    } else {
        xal_match_expand_or_tagged_rev(tail(ralts), rest_cl, cons(vec![cons(head(ralts), rest_cl), true], rest))
    }
}

/// Expands reversed `(or ...)` pattern alternatives into separate clauses sharing the same guard and body.
pub fn xal_match_expand_or_clauses_rev(ralts: Val, rest_cl: Val, rest: Val) -> Val {
    if ralts.is_none() {
        rest
    } else {
        xal_match_expand_or_clauses_rev(tail(ralts), rest_cl, cons(cons(head(ralts), rest_cl), rest))
    }
}

/// Flattens nested top-level `(or ...)` alternatives in order, as the runtime does: `(or (or a b) c)` = `(or a b c)`.
pub fn xal_or_pat_flat_alts(pats: Val, acc: Val) -> Val {
    if pats.is_none() {
        reverse(acc)
    } else if (pairp(head(pats)) &&
        al_truthy(&(xal_proper_list_p(head(pats)))) &&
        al_truthy(&(xaln_tag_p(head(pats), sym("or"))))) {
        xal_or_pat_flat_alts(tail(pats), xal_rev_append(xal_or_pat_flat_alts(cdar(pats), None), acc))
    } else {
        xal_or_pat_flat_alts(tail(pats), cons(head(pats), acc))
    }
}

/// One masked 32-bit FNV-1a mixing step; the mask keeps every intermediate inside the 61-bit fixnum range.
pub fn xal_digest_step(h: Val, b: Val, p: Val) -> Val {
    (al_wrap(((h ^ b) * p)) & 4294967295)
}

/// Folds every byte of `s` into four independent 32-bit lanes (distinct primes) so unrelated emitted text
/// practically never shares a digest.
pub fn xal_digest_bytes(s: Val, i: Val, n: Val, h0: Val, h1: Val, h2: Val, h3: Val) -> Val {
    if (i >= n) {
        vec![h0, h1, h2, h3]
    } else {
        let b = al_at(s, i);
        xal_digest_bytes(s, al_wrap((i + 1)), n, xal_digest_step(h0, b, 16777619), xal_digest_step(h1, b, 16777639), xal_digest_step(h2, b, 16777213), xal_digest_step(h3, b, 16777259))
    }
}

/// Digests one match arm's condition, body and fallthrough text into a short decimal tag; the three byte lengths
/// are carried in the tag so no other fragment triple can re-associate into the same digest input.
pub fn xal_arm_digest(cstr: Val, bstr: Val, rstr: Val) -> Val {
    let h0 = xal_digest_bytes(cstr, 0, cstr.len(), 2166136261, 2166136287, 2166136243, 2166136301);
    let h1 = xal_digest_bytes(bstr, 0, bstr.len(), al_at(h0, 0), al_at(h0, 1), al_at(h0, 2), al_at(h0, 3));
    let h2 = xal_digest_bytes(rstr, 0, rstr.len(), al_at(h1, 0), al_at(h1, 1), al_at(h1, 2), al_at(h1, 3));
    concat(cstr.len().to_string(), "-", bstr.len().to_string(), "-", rstr.len().to_string(), "-", (al_at(h2, 0)).to_string(), "-", (al_at(h2, 1)).to_string(), "-", (al_at(h2, 2)).to_string(), "-", (al_at(h2, 3)).to_string())
}

/// Builds one Lean `match` arm test: a decided pattern result picks the arm body or the fallthrough outright, while an
/// undecidable (`none`) result keeps BOTH branches live behind the model-dependent `aUnmodelled` marker. Collapsing the
/// `none` case to the marker alone would discard every free variable of the arm body, guard and fallthrough, letting
/// the kernel prove unrelated calls equal. `dstr` is the fallthrough text folded into the digest (the emitted `rstr`
/// may be a thunk call), so arms differing only in body or fallthrough never share one opaque condition.
pub fn xal_match_pat_test_as(cstr: Val, bstr: Val, dstr: Val, rstr: Val) -> Val {
    concat("(if aTruth (aPatTake ", cstr, " (aUnmodelled \"match:", xal_arm_digest(cstr, bstr, dstr), "\" __xal_m)) then ", bstr, " else ", rstr, ")")
}

/// Emits an arm test whose fallthrough text is also the digested fallthrough.
pub fn xal_match_pat_test(cstr: Val, bstr: Val, rstr: Val) -> Val {
    xal_match_pat_test_as(cstr, bstr, rstr, rstr)
}

/// Lowers the alternatives of a guarded `(or ...)` clause (F2): a failed pattern tries the next alternative, but the
/// guard runs once, for the first matching alternative, and on failure calls `__xal_ofall` (the clauses after the
/// whole `or` clause) exactly like the runtime, instead of retrying the guard on later alternatives.
pub fn xal_emit_or_guard_alts(alts: Val, guard: Val, body: Val, nf: Val, int_vars: Val, tenv: Val, bvars: Val) -> Val {
    if alts.is_none() {
        "__xal_ofall ()"
    } else {
        let pat = head(alts);
        let vmap = xal_tenv_vmap(tenv);
        let smap = xal_tenv_smap(tenv);
        let is_wild = al_eq(pat, sym("_"));
        let conds = if al_truthy(&(is_wild)) {
            None
        } else {
            reverse(xal_aval_pat_conds(pat, "__xal_m", vmap, smap, None))
        };
        let bres = if al_truthy(&(is_wild)) {
            cons(None, None)
        } else {
            xal_aval_pat_binds(pat, "__xal_m", vmap, smap, None, None)
        };
        let new_bvs = xal_append_fast(tail(bres), bvars);
        let iv2 = xal_remove_syms(tail(bres), int_vars);
        let arm = xal_aval_wrap_binds_rev(head(bres), concat("(if aTruth ", xal_emit_expr(guard, nf, iv2, tenv, new_bvs), " then ", xal_emit_progn(body, nf, iv2, tenv, new_bvs), " else __xal_ofall ())"));
        if conds.is_none() {
            arm
        } else {
            let cstr = xal_aval_join_pat_conds(conds);
            let rstr = xal_emit_or_guard_alts(tail(alts), guard, body, nf, int_vars, tenv, bvars);
            xal_match_pat_test(cstr, arm, rstr)
        }
    }
}

/// Distributes nested `(or ...)` patterns inside constructor arguments into flat alternatives (bounded by `cap`).
pub fn xal_dist_pat_or(pat: Val, cap: Val) -> Val {
    if (cap <= 0) {
        vec![pat]
    } else if (pairp(pat) && al_truthy(&(xal_proper_list_p(pat))) && al_eq(head(pat), sym("or"))) {
        xal_dist_pat_or_alts(tail(pat), cap, None)
    } else if (pairp(pat) &&
        al_truthy(&(xal_proper_list_p(pat))) &&
        symbolp(head(pat)) &&
        (!(al_eq(head(pat), sym("quote")))) &&
        (!(al_eq(head(pat), sym("__xa_vec_lit"))))) {
        let arg_lists = xal_dist_pat_args(tail(pat), cap);
        xal_wrap_ctor_arg_lists(head(pat), arg_lists, None)
    } else {
        vec![pat]
    }
}

/// Flattens alternatives of an `(or ...)` pattern during nested-`or` distribution.
pub fn xal_dist_pat_or_alts(alts: Val, cap: Val, acc: Val) -> Val {
    if (alts.is_none() || (cap <= 0)) {
        reverse(acc)
    } else {
        let xs = xal_dist_pat_or(head(alts), cap);
        let n = xal_proper_list_len(xs);
        xal_dist_pat_or_alts(tail(alts), al_wrap((cap - n)), xal_rev_append(xs, acc))
    }
}

/// Cartesian-expands constructor argument lists containing nested `(or ...)` patterns up to `cap`.
pub fn xal_dist_pat_args(args: Val, cap: Val) -> Val {
    if args.is_none() {
        vec![None]
    } else {
        let heads = xal_dist_pat_or(head(args), cap);
        let tails = xal_dist_pat_args(tail(args), cap);
        xal_cart_cons_pats(heads, tails, cap, None)
    }
}

/// Prepends each head pattern onto every tail pattern list up to `cap` total rows.
pub fn xal_cart_cons_pats(heads: Val, tails: Val, cap: Val, acc: Val) -> Val {
    if (heads.is_none() || (cap <= 0)) {
        reverse(acc)
    } else {
        let row = xal_cons_each_tail(head(heads), tails, cap, None);
        let n = xal_proper_list_len(row);
        xal_cart_cons_pats(tail(heads), tails, al_wrap((cap - n)), xal_rev_append(row, acc))
    }
}

/// Prepends one head pattern onto each tail list up to `cap` entries.
pub fn xal_cons_each_tail(h: Val, tails: Val, cap: Val, acc: Val) -> Val {
    if (tails.is_none() || (cap <= 0)) {
        reverse(acc)
    } else {
        xal_cons_each_tail(h, tail(tails), al_wrap((cap - 1)), cons(cons(h, head(tails)), acc))
    }
}

/// Wraps each distributed constructor argument list back with its constructor head symbol.
pub fn xal_wrap_ctor_arg_lists(hd: Val, arg_lists: Val, acc: Val) -> Val {
    if arg_lists.is_none() {
        reverse(acc)
    } else {
        xal_wrap_ctor_arg_lists(hd, tail(arg_lists), cons(cons(hd, head(arg_lists)), acc))
    }
}

/// Computes an O(arm)-time Merkle-chained arm digest committing to `cstr`, `bstr`, `rem-len`, and the
/// 128-bit running digest `rh` of the entire remaining fallthrough chain.
// local
fn xal_arm_digest_merkle(cstr: String, bstr: String, rem_len: i64, rh: Val) -> String {
    let rsig = concat(rem_len.to_string(), "-", (al_at(rh, 0)).to_string(), "-", (al_at(rh, 1)).to_string(), "-", (al_at(rh, 2)).to_string(), "-", (al_at(rh, 3)).to_string());
    let h0 = xal_digest_bytes(cstr, 0, cstr.len(), 2166136261, 2166136287, 2166136243, 2166136301);
    let h1 = xal_digest_bytes(bstr, 0, bstr.len(), al_at(h0, 0), al_at(h0, 1), al_at(h0, 2), al_at(h0, 3));
    let h2 = xal_digest_bytes(rsig, 0, rsig.len(), al_at(h1, 0), al_at(h1, 1), al_at(h1, 2), al_at(h1, 3));
    concat(cstr.len().to_string(), "-", bstr.len().to_string(), "-", rem_len.to_string(), "-", (al_at(h2, 0)).to_string(), "-", (al_at(h2, 1)).to_string(), "-", (al_at(h2, 2)).to_string(), "-", (al_at(h2, 3)).to_string())
}

/// Tail-recursively folds <= 64 collected match frames with exact full-fallthrough FNV-1a arm digests.
// local
fn xal_emit_match_fold_exact(frames: Val, acc: String) -> String {
    if frames.is_none() {
        acc
    } else {
        let fr = head(frames);
        let kind = al_at(fr, 0);
        let a = al_at(fr, 1);
        let b = al_at(fr, 2);
        let nxt = (if al_eq(kind, sym("plain")) { xal_match_pat_test(a, b, acc) } else { (if al_eq(kind, sym("or-guard")) { concat("(let __xal_ofall := fun (_ : Unit) => ", acc, "; ", a, ")") } else { (if a.is_none() { concat("(let __xal_fall := fun (_ : Unit) => ", acc, "; ", b, ")") } else { concat("(let __xal_fall := fun (_ : Unit) => ", acc, "; ", xal_match_pat_test_as(a, b, acc, "__xal_fall ()"), ")") }) }) });
        xal_emit_match_fold_exact(tail(frames), nxt)
    }
}

/// Tail-recursively folds > 64 collected match frames in O(N) time using Merkle-chained digests and one `bytes-concat`.
// local
fn xal_emit_match_fold_fast(frames: Val, base: String, rem_len: i64, rh: Val, pfxs: Val, rev_sfxs: Val) -> String {
    if frames.is_none() {
        bytes_concat(xal_rev_append(reverse(pfxs), cons(base, reverse(rev_sfxs))))
    } else {
        let fr = head(frames);
        let kind = al_at(fr, 0);
        let a = al_at(fr, 1);
        let b = al_at(fr, 2);
        let ps = (if al_eq(kind, sym("plain")) { {
            let tag = xal_arm_digest_merkle(a, b, rem_len, rh);
            cons(
                concat("(if aTruth (aPatTake ", a, " (aUnmodelled \"match:", tag, "\" __xal_m)) then ", b, " else "),
                ")"
            )
        } } else { (if al_eq(kind, sym("or-guard")) { cons("(let __xal_ofall := fun (_ : Unit) => ", concat("; ", a, ")")) } else { (if a.is_none() { cons("(let __xal_fall := fun (_ : Unit) => ", concat("; ", b, ")")) } else { {
            let tag = xal_arm_digest_merkle(a, b, rem_len, rh);
            cons(
                "(let __xal_fall := fun (_ : Unit) => ",
                concat("; (if aTruth (aPatTake ", a, " (aUnmodelled \"match:", tag, "\" __xal_m)) then ", b, " else __xal_fall ()))")
            )
        } }) }) });
        let pfx = head(ps);
        let sfx = tail(ps);
        let nlen = al_wrap((rem_len + al_wrap((pfx.len() + sfx.len()))));
        let h1 = xal_digest_bytes(pfx, 0, pfx.len(), al_at(rh, 0), al_at(rh, 1), al_at(rh, 2), al_at(rh, 3));
        let h2 = xal_digest_bytes(sfx, 0, sfx.len(), al_at(h1, 0), al_at(h1, 1), al_at(h1, 2), al_at(h1, 3));
        xal_emit_match_fold_fast(tail(frames), base, nlen, h2, cons(pfx, pfxs), cons(sfx, rev_sfxs))
    }
}

/// Selects exact FNV-1a folding for <= 64 arms and O(N) Merkle-chained folding for wide matches.
// local
fn xal_emit_match_finish(frames: Val, n_fr: i64, base: String) -> String {
    if (n_fr <= 64) {
        xal_emit_match_fold_exact(frames, base)
    } else {
        let bh = xal_digest_bytes(base, 0, base.len(), 2166136261, 2166136287, 2166136243, 2166136301);
        xal_emit_match_fold_fast(frames, base, base.len(), bh, None, None)
    }
}

/// Tail-recursively collects compiled match arm frames in O(1) stack before folding onto the fallthrough base.
// local
fn xal_emit_match_collect(clauses: Val, nf: Val, int_vars: Val, tenv: Val, bvars: Val, is_adt: Val, n_fr: i64, frames: Val) -> String {
    if clauses.is_none() {
        xal_emit_match_finish(frames, n_fr, "AVal.nil")
    } else {
        let item = head(clauses);
        let cl = (if vecp(item) { al_at(item, 0) } else { item });
        let from_or = (if vecp(item) { al_at(item, 1) } else { None });
        let sr = xal_split_match_clause(cl);
        if (al_at(sr, 0)).is_none() {
            xal_emit_match_collect(tail(clauses), nf, int_vars, tenv, bvars, is_adt, n_fr, frames)
        } else if al_truthy(&(xal_t18a_clause_p(sr))) {
            if al_eq(al_at(sr, 1), sym("__xt18a_end")) {
                xal_emit_match_finish(frames, n_fr, "(AVal.err \"Match failure\")")
            } else {
                let pr = xal_t18a_prep_clause(sr, nf, int_vars, tenv, bvars);
                xal_emit_match_collect(tail(clauses), nf, int_vars, tenv, bvars, is_adt, al_wrap((n_fr + 1)), cons(vec![sym("guard"), head(pr), tail(pr)], frames))
            }
        } else {
            let pat = al_at(sr, 1);
            let hasg = al_at(sr, 2);
            let guard = al_at(sr, 3);
            let body0 = al_at(sr, 4);
            let body = (if body0.is_none() { vec![None] } else { body0 });
            let top_or = if pairp(pat) {
                (if al_truthy(&(xal_proper_list_p(pat))) { xaln_tag_p(pat, sym("or")) } else { None })
            } else {
                None
            };
            let nested_or = (if (!al_truthy(&(top_or))) { xal_pat_has_or_p(pat) } else { None });
            if (al_truthy(&(top_or)) || al_truthy(&(nested_or))) {
                let alts = (if al_truthy(&(top_or)) { tail(pat) } else { xal_dist_pat_or(pat, 64) });
                if alts.is_none() {
                    xal_emit_match_collect(tail(clauses), nf, int_vars, tenv, bvars, is_adt, n_fr, frames)
                } else if al_truthy(&(hasg)) {
                    let ob = xal_emit_or_guard_alts(xal_or_pat_flat_alts(alts, None), guard, body, nf, int_vars, tenv, bvars);
                    xal_emit_match_collect(tail(clauses), nf, int_vars, tenv, bvars, is_adt, al_wrap((n_fr + 1)), cons(vec![sym("or-guard"), ob, ""], frames))
                } else {
                    xal_emit_match_collect(xal_match_expand_or_tagged_rev(reverse(alts), tail(cl), tail(clauses)), nf, int_vars, tenv, bvars, is_adt, n_fr, frames)
                }
            } else {
                let vmap = xal_tenv_vmap(tenv);
                let smap = xal_tenv_smap(tenv);
                let is_wild = if al_eq(pat, sym("_")) {
                    true
                } else {
                    (if (!al_truthy(&(from_or))) { (if al_eq(pat, true) { is_adt } else { None }) } else { None })
                };
                let conds = if al_truthy(&(is_wild)) {
                    None
                } else {
                    reverse(xal_aval_pat_conds(pat, "__xal_m", vmap, smap, None))
                };
                let bres = if al_truthy(&(is_wild)) {
                    cons(None, None)
                } else {
                    xal_aval_pat_binds(pat, "__xal_m", vmap, smap, None, None)
                };
                let rbnds = head(bres);
                let new_bvs = xal_append_fast(tail(bres), bvars);
                let iv2 = xal_remove_syms(tail(bres), int_vars);
                let raw_bstr = xal_emit_progn(body, nf, iv2, tenv, new_bvs);
                if al_truthy(&(hasg)) {
                    let gstr = xal_emit_expr(guard, nf, iv2, tenv, new_bvs);
                    let gbody = xal_aval_wrap_binds_rev(rbnds, concat("(if aTruth ", gstr, " then ", raw_bstr, " else __xal_fall ())"));
                    let cstr = (if conds.is_none() { None } else { xal_aval_join_pat_conds(conds) });
                    xal_emit_match_collect(tail(clauses), nf, int_vars, tenv, bvars, is_adt, al_wrap((n_fr + 1)), cons(vec![sym("guard"), cstr, gbody], frames))
                } else {
                    let bstr = xal_aval_wrap_binds_rev(rbnds, raw_bstr);
                    if conds.is_none() {
                        xal_emit_match_finish(frames, n_fr, bstr)
                    } else {
                        xal_emit_match_collect(tail(clauses), nf, int_vars, tenv, bvars, is_adt, al_wrap((n_fr + 1)), cons(vec![sym("plain"), xal_aval_join_pat_conds(conds), bstr], frames))
                    }
                }
            }
        }
    }
}

/// Compiles `match` clauses (including `:when` guards and `or` patterns) into Lean conditionals with fallthrough thunks.
pub fn xal_emit_match_clauses(clauses: Val, nf: Val, int_vars: Val, tenv: Val, bvars: Val, is_adt: Val) -> Val {
    xal_emit_match_collect(clauses, nf, int_vars, tenv, bvars, is_adt, 0, None)
}

/// Translates a `match` form into Lean, propagating `AVal.err` scrutinees before testing pattern arms.
pub fn xal_emit_match(scrut: Val, clauses: Val, nf: Val, int_vars: Val, tenv: Val, bvars: Val) -> Val {
    let is_adt = xal_match_has_adt_p(clauses, xal_tenv_vmap(tenv));
    concat("(let __xal_m := ", xal_emit_expr(scrut, nf, int_vars, tenv, bvars), "; if aIsErr __xal_m then __xal_m else ", xal_emit_match_clauses(xal_tag_match_clauses(clauses, None, None), nf, int_vars, tenv, bvars, is_adt), ")")
}

/// Removes every occurrence of a shadowed symbol from a variable list (such as `int-vars`).
pub fn xal_remove_sym(sym_2: Val, xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xal_remove_sym(sym_2, tail(xs), (if al_truthy(&(xaln_tag_p(xs, sym_2))) { acc } else { cons(head(xs), acc) }))
    }
}

/// Removes a list of newly bound symbols from an outer variable list to preserve lexical shadowing.
pub fn xal_remove_syms(syms: Val, xs: Val) -> Val {
    if (syms.is_none() || xs.is_none()) {
        xs
    } else {
        xal_remove_syms(tail(syms), xal_remove_sym(head(syms), xs, None))
    }
}

/// Emits sequential `let*` bindings as nested Lean `let` expressions while tracking shadowed vars.
pub fn xal_emit_let_star(binds: Val, body: Val, nf: Val, int_vars: Val, tenv: Val, bvars: Val) -> Val {
    if binds.is_none() {
        xal_emit_progn(body, nf, int_vars, tenv, bvars)
    } else {
        let b = head(binds);
        let vsym = xal_let_lhs_sym(head(b));
        let vname = xal_lean_var(vsym);
        let vexpr = xal_emit_expr(head(tail(b)), nf, int_vars, tenv, bvars);
        let iv2 = xal_remove_sym(vsym, int_vars, None);
        concat("(let ", vname, " := ", vexpr, "; ", xal_emit_let_star(tail(binds), body, nf, iv2, tenv, cons(vsym, bvars)), ")")
    }
}

/// Collects encoded Lean local parameter names for a parallel `let` binding header.
pub fn xal_let_param_names(binds: Val, acc: Val) -> Val {
    if binds.is_none() {
        reverse(acc)
    } else {
        xal_let_param_names(tail(binds), cons(xal_lean_var(xal_let_lhs_sym(head(head(binds)))), acc))
    }
}

/// Emits all parallel `let` initializer expressions under the outer lexical environment.
pub fn xal_let_val_exprs(binds: Val, nf: Val, int_vars: Val, tenv: Val, bvars: Val, acc: Val) -> Val {
    if binds.is_none() {
        reverse(acc)
    } else {
        xal_let_val_exprs(tail(binds), nf, int_vars, tenv, bvars, cons(xal_emit_expr(head(tail(head(binds))), nf, int_vars, tenv, bvars), acc))
    }
}

/// Translates parallel `let`/`par-let` as an immediately applied Lean lambda so bindings do not see each other.
pub fn xal_emit_let(binds: Val, body: Val, nf: Val, int_vars: Val, tenv: Val, bvars: Val) -> Val {
    if binds.is_none() {
        xal_emit_progn(body, nf, int_vars, tenv, bvars)
    } else if tail(binds).is_none() {
        xal_emit_let_star(binds, body, nf, int_vars, tenv, bvars)
    } else {
        let pnames = xal_let_param_names(binds, None);
        let vexprs = xal_let_val_exprs(binds, nf, int_vars, tenv, bvars, None);
        let bns = xal_bind_names(binds, None);
        let bvars2 = xal_append_fast(bns, bvars);
        let iv2 = xal_remove_syms(bns, int_vars);
        let bstr = xal_emit_progn(body, nf, iv2, tenv, bvars2);
        concat("((fun ", xal_join(pnames, " "), " => ", bstr, ") ", xal_join(vexprs, " "), ")")
    }
}

/// Emits `__xal_mvN` temporary `let` bindings for each produced value of a `mv-let`/`bind` form.
pub fn xal_emit_mv_tmp_binds(es: Val, idx: Val, acc: Val) -> Val {
    if es.is_none() {
        reverse(acc)
    } else {
        xal_emit_mv_tmp_binds(tail(es), al_wrap((idx + 1)), cons(concat("let __xal_mv", idx.to_string(), " := ", head(es), "; "), acc))
    }
}

/// Runtime semantics (observed): the first variable gets the producer's first value, the remaining
/// variables get the remaining values of a literal (values ...) producer or nil; a producer that is not a
/// (values ...) form yields exactly one value.  Extra values are ignored, missing ones are nil.
pub fn xal_emit_mv_vars(vars: Val, idx: Val, nvals: Val, bstr: Val) -> Val {
    if vars.is_none() {
        bstr
    } else {
        let v = xal_lean_var(head(vars));
        concat("(let ", v, " := ", (if (idx < nvals) { concat("__xal_mv", idx.to_string()) } else { "AVal.nil" }), "; ", xal_emit_mv_vars(tail(vars), al_wrap((idx + 1)), nvals, bstr), ")")
    }
}

/// Collects Lean `aIsDataTag` disjunct strings for every variant of an ADT declaration.
pub fn xal_aval_data_tag_preds(tname: Val, vs: Val, acc: Val) -> Val {
    if vs.is_none() {
        reverse(acc)
    } else {
        let v = head(vs);
        let tag = xal_data_tag(tname, al_at(v, 0));
        xal_aval_data_tag_preds(tname, tail(vs), cons(concat("aIsDataTag ", xal_lean_str(tag), " __xal_v"), acc))
    }
}

/// Maps one union member type to a total `AVal -> Bool` Lean guard predicate, using model-dependent predicates for unmodeled tags.
pub fn xal_aval_union_member_pred(m: Val, tenv: Val) -> Val {
    let smap = xal_tenv_smap(tenv);
    let dmap = xal_tenv_dmap(tenv);
    let tps = (if ((!tenv.is_none()) && (tenv.len() >= 5)) { al_at(tenv, 4) } else { None });
    if m.is_none() {
        "(fun __xal_v => match __xal_v with | AVal.nil => true | _ => false)"
    } else if symbolp(m) {
        if ((!tps.is_none()) && (!((member(m, tps)).is_none()))) {
            "(fun _ => true)"
        } else {
            let s = xal_unbang_type_str(m);
            if ((s == "any") || (s == "val")) {
                "(fun _ => true)"
            } else if ((s == "bool") || (s == "boolean")) {
                "aIsBoolMember"
            } else if (s == "pid") {
                "aIsPid"
            } else if ((s == "fn") || (s == "function") || (s == "slice") || (s == "future")) {
                concat("(aIsUnmodelledTag ", xal_lean_str(s), ")")
            } else {
                let p = xal_aval_type_pred_fn(m, tenv);
                if p.is_none() {
                    "(aIsUnmodelledTag \"unknown\")"
                } else {
                    p
                }
            }
        }
    } else if (pairp(m) && al_truthy(&(xal_proper_list_p(m))) && symbolp(head(m))) {
        let args = tail(m);
        let s = xal_unbang_type_str(head(m));
        if (s == "pid") {
            "aIsPid"
        } else if (s == "?") {
            concat("(aIsOpt ", xal_aval_union_member_pred(head(args), tenv), ")")
        } else if (s == "or") {
            concat("(aIsUnion [", xal_join(xal_aval_union_preds(args, tenv, None), ", "), "])")
        } else if ((s == "fn") || (s == "function") || (s == "future") || (s == "values")) {
            concat("(aIsUnmodelledTag ", xal_lean_str(s), ")")
        } else if (s == "struct") {
            let nm = (if pairp(args) { head(args) } else { None });
            if (symbolp(nm) &&
                (((!smap.is_none()) && smap.contains_key(nm)) || ((!dmap.is_none()) && dmap.contains_key(nm)))) {
                xal_aval_union_member_pred(nm, tenv)
            } else {
                "(aIsUnmodelledTag \"unknown\")"
            }
        } else {
            let p = xal_aval_type_pred_fn(m, tenv);
            if p.is_none() {
                "(aIsUnmodelledTag \"unknown\")"
            } else {
                p
            }
        }
    } else {
        "(aIsUnmodelledTag \"unknown\")"
    }
}

/// Maps a list of union member types to Lean `AVal -> Bool` predicate expressions for `aIsUnion`.
pub fn xal_aval_union_preds(ms: Val, tenv: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else {
        xal_aval_union_preds(tail(ms), tenv, cons(xal_aval_union_member_pred(head(ms), tenv), acc))
    }
}

/// Maps an Alien type expression to its Lean `AVal -> Bool` runtime guard predicate (nil when no runtime check exists).
pub fn xal_aval_type_pred_fn(ty: Val, tenv: Val) -> Val {
    let smap = xal_tenv_smap(tenv);
    let dmap = xal_tenv_dmap(tenv);
    let tps = (if ((!tenv.is_none()) && (tenv.len() >= 5)) { al_at(tenv, 4) } else { None });
    if ty.is_none() {
        None
    } else if (!xal_t12_symlit_name(ty).is_none()) {
        concat("(fun __xal_v => decide (__xal_v = AVal.sym ", xal_lean_str(xal_t12_symlit_name(ty)), "))")
    } else if symbolp(ty) {
        if ((!tps.is_none()) && (!((member(ty, tps)).is_none()))) {
            None
        } else {
            let s = xal_unbang_type_str(ty);
            if (((s == "num") || (s == "number")) && (!smap.is_none()) && smap.contains_key(ty)) {
                xal_struct_guard_pred(ty, smap.get(ty))
            } else if (((s == "num") || (s == "number")) && (!dmap.is_none()) && dmap.contains_key(ty)) {
                let disjs = xal_aval_data_tag_preds(ty, al_at(dmap.get(ty), 1), None);
                if disjs.is_none() {
                    "(fun _ => false)"
                } else {
                    concat("(fun __xal_v => ", xal_join(disjs, " || "), ")")
                }
            } else if ((s == "i64") || (s == "fixnum")) {
                "aIn61"
            } else if al_truthy(&(xal_t15_rec_sym_ok_p(s))) {
                concat("aIsRec_", (&s[10..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
            } else if ((s == "int") || (s == "integer")) {
                "aIsInt"
            } else if ((s == "num") || (s == "number")) {
                "aIsNum"
            } else if ((s == "f64") || (s == "float")) {
                "aIsFloat"
            } else if ((s == "str") || (s == "string")) {
                "aIsStr"
            } else if ((s == "sym") || (s == "symbol")) {
                "aIsSym"
            } else if ((s == "bool") || (s == "boolean") || (s == "any") || (s == "val")) {
                None
            } else if (s == "pid") {
                "aIsPid"
            } else if (s == "pair") {
                "aIsPair"
            } else if (s == "list") {
                "aIsList"
            } else if ((s == "vec") || (s == "vector")) {
                "aIsVec"
            } else if (s == "pvec") {
                "aIsPvec"
            } else if (s == "map") {
                "aIsMap"
            } else if (s == "i64-vec") {
                "aIsI64Vec"
            } else if (s == "f64-vec") {
                "aIsF64Vec"
            } else if (s == "f32-vec") {
                "aIsF32Vec"
            } else if (s == "i32-vec") {
                "aIsI32Vec"
            } else if (s == "u8-vec") {
                "aIsU8Vec"
            } else if (s == "strbuf") {
                "aIsStrbuf"
            } else if ((!smap.is_none()) && smap.contains_key(ty)) {
                xal_struct_guard_pred(ty, smap.get(ty))
            } else if ((!dmap.is_none()) && dmap.contains_key(ty)) {
                let disjs = xal_aval_data_tag_preds(ty, al_at(dmap.get(ty), 1), None);
                if disjs.is_none() {
                    "(fun _ => false)"
                } else {
                    concat("(fun __xal_v => ", xal_join(disjs, " || "), ")")
                }
            } else {
                None
            }
        }
    } else if (pairp(ty) && al_truthy(&(xal_proper_list_p(ty))) && symbolp(head(ty))) {
        let hd = head(ty);
        let args = tail(ty);
        let s = xal_unbang_type_str(head(ty));
        if al_truthy(&(xal_t18_ctr_type_p(ty))) {
            xal_t18_ctr_aval_pred(ty)
        } else if (s == "?") {
            let ip = xal_aval_type_pred_fn(head(args), tenv);
            if ip.is_none() {
                None
            } else {
                concat("(aIsOpt ", ip, ")")
            }
        } else if (s == "pid") {
            "aIsPid"
        } else if (s == "or") {
            concat("(aIsUnion [", xal_join(xal_aval_union_preds(args, tenv, None), ", "), "])")
        } else if (s == "tuple") {
            concat("(aIsTuple ", xal_proper_list_len(args).to_string(), ")")
        } else if (s == "list") {
            "aIsList"
        } else if (s == "pair") {
            "aIsPair"
        } else if (s == "vec") {
            if ((xal_proper_list_len(args) == 2) && al_truthy(&(xal_vec_len_lit_p(head(tail(args)))))) {
                concat("(aIsVecLen ", head(tail(args)).to_string(), ")")
            } else {
                "aIsVec"
            }
        } else if (s == "vector") {
            "aIsVec"
        } else if (s == "i64-vec") {
            if ((xal_proper_list_len(args) == 1) && al_truthy(&(xal_vec_len_lit_p(head(args))))) {
                concat("(aIsI64VecLen ", head(args).to_string(), ")")
            } else {
                "aIsI64Vec"
            }
        } else if (s == "i32-vec") {
            if ((xal_proper_list_len(args) == 1) && al_truthy(&(xal_vec_len_lit_p(head(args))))) {
                concat("(aIsI32VecLen ", head(args).to_string(), ")")
            } else {
                "aIsI32Vec"
            }
        } else if (s == "u8-vec") {
            if ((xal_proper_list_len(args) == 1) && al_truthy(&(xal_vec_len_lit_p(head(args))))) {
                concat("(aIsU8VecLen ", head(args).to_string(), ")")
            } else {
                "aIsU8Vec"
            }
        } else if (s == "f64-vec") {
            if ((xal_proper_list_len(args) == 1) && al_truthy(&(xal_vec_len_lit_p(head(args))))) {
                concat("(aIsF64VecLen ", head(args).to_string(), ")")
            } else {
                "aIsF64Vec"
            }
        } else if (s == "f32-vec") {
            if ((xal_proper_list_len(args) == 1) && al_truthy(&(xal_vec_len_lit_p(head(args))))) {
                concat("(aIsF32VecLen ", head(args).to_string(), ")")
            } else {
                "aIsF32Vec"
            }
        } else if (s == "pvec") {
            "aIsPvec"
        } else if (s == "map") {
            "aIsMap"
        } else if (s == "struct") {
            let nm = (if pairp(args) { head(args) } else { None });
            if (symbolp(nm) &&
                (((!smap.is_none()) && smap.contains_key(nm)) || ((!dmap.is_none()) && dmap.contains_key(nm)))) {
                xal_aval_type_pred_fn(nm, tenv)
            } else {
                None
            }
        } else if ((!smap.is_none()) && smap.contains_key(hd)) {
            xal_struct_guard_pred(hd, smap.get(hd))
        } else if ((!dmap.is_none()) && dmap.contains_key(hd)) {
            let disjs = xal_aval_data_tag_preds(hd, al_at(dmap.get(hd), 1), None);
            if disjs.is_none() {
                "(fun _ => false)"
            } else {
                concat("(fun __xal_v => ", xal_join(disjs, " || "), ")")
            }
        } else {
            "(fun _ => false)"
        }
    } else {
        "(fun _ => false)"
    }
}

/// Wraps `body-expr` with an AOT-faithful runtime type guard on `val-expr` for type `ty`, using `aGuard` for
/// bare `i64` (preserving `"i64-range"`), `aGuardUnion` for unions, `aGuardTy` for boolean/pid/struct/ADT/tuple checks,
/// and model-dependent `aGuardUnmodelled` for unmodeled runtime tags.
pub fn xal_aval_wrap_val_guard(ty: Val, val_expr: Val, body_expr: Val, tenv: Val, allow_big: Val) -> Val {
    let smap = xal_tenv_smap(tenv);
    let dmap = xal_tenv_dmap(tenv);
    let tps = (if ((!tenv.is_none()) && (tenv.len() >= 5)) { al_at(tenv, 4) } else { None });
    let u = xal_unwrap_opt_type(ty, None);
    let is_opt = head(u);
    let raw = tail(u);
    let inner = xal_unwrap_struct_type(
        (if al_truthy(&(xal_t14_ref_type_p(raw))) { head(tail(raw)) } else { raw }),
        tenv
    );
    let unm_fn = (if al_truthy(&(is_opt)) { "aGuardOptUnmodelled" } else { "aGuardUnmodelled" });
    if inner.is_none() {
        body_expr
    } else if symbolp(inner) {
        if ((!tps.is_none()) && (!((member(inner, tps)).is_none()))) {
            body_expr
        } else {
            let s = xal_unbang_type_str(inner);
            if ((s == "i64") || (s == "fixnum")) {
                if al_truthy(&(is_opt)) {
                    concat("(aGuardTy (aIsOpt aIn61 ", val_expr, ") ", val_expr, " ", body_expr, ")")
                } else {
                    concat("(aGuard (", (if al_truthy(&(allow_big)) { "aIn64" } else { "aIn61" }), " ", val_expr, ") ", body_expr, ")")
                }
            } else if ((s == "bool") || (s == "boolean") || (s == "any") || (s == "val")) {
                body_expr
            } else if ((s == "fn") || (s == "function") || (s == "slice") || (s == "future")) {
                concat("(", unm_fn, " ", xal_lean_str(concat("guard-", s)), " ", val_expr, " ", body_expr, ")")
            } else {
                let p = xal_aval_type_pred_fn(inner, tenv);
                if p.is_none() {
                    concat("(", unm_fn, " \"guard-unknown\" ", val_expr, " ", body_expr, ")")
                } else if al_truthy(&(is_opt)) {
                    concat("(aGuardTy (aIsOpt ", p, " ", val_expr, ") ", val_expr, " ", body_expr, ")")
                } else {
                    concat("(aGuardTy (", p, " ", val_expr, ") ", val_expr, " ", body_expr, ")")
                }
            }
        }
    } else if (pairp(inner) && al_truthy(&(xal_proper_list_p(inner))) && symbolp(head(inner))) {
        let hd = head(inner);
        let args = tail(inner);
        let s = xal_unbang_type_str(head(inner));
        if al_truthy(&(xal_t18_ctr_type_p(inner))) {
            let p = xal_t18_ctr_aval_pred(inner);
            if al_truthy(&(is_opt)) {
                concat("(aGuardTy (aIsOpt ", p, " ", val_expr, ") ", val_expr, " ", body_expr, ")")
            } else {
                concat("(aGuardTy (", p, " ", val_expr, ") ", val_expr, " ", body_expr, ")")
            }
        } else if (!xal_t12_symlit_name(inner).is_none()) {
            let p = xal_aval_type_pred_fn(inner, tenv);
            if al_truthy(&(is_opt)) {
                concat("(aGuardTy (aIsOpt ", p, " ", val_expr, ") ", val_expr, " ", body_expr, ")")
            } else {
                concat("(aGuardTy (", p, " ", val_expr, ") ", val_expr, " ", body_expr, ")")
            }
        } else if ((s == "values") || (s == "struct")) {
            body_expr
        } else if (s == "pid") {
            if al_truthy(&(is_opt)) {
                concat("(aGuardTy (aIsOpt aIsPid ", val_expr, ") ", val_expr, " ", body_expr, ")")
            } else {
                concat("(aGuardTy (aIsPid ", val_expr, ") ", val_expr, " ", body_expr, ")")
            }
        } else if (s == "or") {
            let p = xal_aval_type_pred_fn(inner, tenv);
            if al_truthy(&(is_opt)) {
                concat("(aGuardUnion (aIsOpt ", p, " ", val_expr, ") ", val_expr, " ", body_expr, ")")
            } else {
                concat("(aGuardUnion (", p, " ", val_expr, ") ", val_expr, " ", body_expr, ")")
            }
        } else if (s == "tuple") {
            let n = xal_proper_list_len(args);
            if al_truthy(&(is_opt)) {
                concat("(aGuardTy (aIsOpt (aIsTuple ", n.to_string(), ") ", val_expr, ") ", val_expr, " ", body_expr, ")")
            } else {
                concat("(aGuardTy (aIsTuple ", n.to_string(), " ", val_expr, ") ", val_expr, " ", body_expr, ")")
            }
        } else if ((s == "fn") || (s == "function") || (s == "future")) {
            concat("(", unm_fn, " ", xal_lean_str(concat("guard-", s)), " ", val_expr, " ", body_expr, ")")
        } else if ((s == "list") ||
            (s == "pair") ||
            (s == "vec") ||
            (s == "vector") ||
            (s == "pvec") ||
            (s == "map") ||
            al_truthy(&(xal_packed_vec_base_p(s))) ||
            ((!smap.is_none()) && smap.contains_key(hd)) ||
            ((!dmap.is_none()) && dmap.contains_key(hd))) {
            let p = xal_aval_type_pred_fn(inner, tenv);
            if p.is_none() {
                concat("(", unm_fn, " \"guard-unknown\" ", val_expr, " ", body_expr, ")")
            } else if al_truthy(&(is_opt)) {
                concat("(aGuardTy (aIsOpt ", p, " ", val_expr, ") ", val_expr, " ", body_expr, ")")
            } else {
                concat("(aGuardTy (", p, " ", val_expr, ") ", val_expr, " ", body_expr, ")")
            }
        } else {
            concat("(", unm_fn, " \"guard-unknown\" ", val_expr, " ", body_expr, ")")
        }
    } else {
        concat("(", unm_fn, " \"guard-unknown\" ", val_expr, " ", body_expr, ")")
    }
}

/// Wraps `body-expr` with parameter or field runtime guards in order for parallel `(names, types)` lists.
pub fn xal_aval_wrap_params_guards(names: Val, types: Val, body_expr: Val, tenv: Val, allow_big: Val) -> Val {
    if (names.is_none() || (!pairp(types))) {
        body_expr
    } else {
        let inner = xal_aval_wrap_params_guards(tail(names), tail(types), body_expr, tenv, allow_big);
        xal_aval_wrap_val_guard(head(types), head(names), inner, tenv, allow_big)
    }
}

/// Wraps a `def`, `lambda`, or struct getter return expression with an AOT-faithful single-evaluation runtime type guard (using `aRet61` for bare `i64`).
pub fn xal_aval_wrap_ret_guard_def(ret_ty: Val, bstr: Val, tenv: Val) -> Val {
    if ret_ty.is_none() {
        bstr
    } else if al_truthy(&(xal_i64_type_p(ret_ty))) {
        concat("(aRet61 ", bstr, ")")
    } else {
        let g = xal_aval_wrap_val_guard(ret_ty, "__xal_ret", "__xal_ret", tenv, None);
        if (g == "__xal_ret") {
            bstr
        } else {
            concat("(let __xal_ret := ", bstr, "; ", g, ")")
        }
    }
}

/// Translates `mv-let`/`bind`, binding multiple values from a direct `(values ...)` producer with zero runtime guards (matching AOT).
pub fn xal_emit_mv_let(vars: Val, prod: Val, body: Val, nf: Val, int_vars: Val, tenv: Val, bvars: Val) -> Val {
    let vs = xal_mv_binder_syms(vars, None);
    let lit_vals = if pairp(prod) {
        (if al_truthy(&(xaln_tag_p(prod, sym("values")))) { xal_proper_list_p(prod) } else { None })
    } else {
        None
    };
    let pes = if al_truthy(&(lit_vals)) {
        xal_emit_expr_list(tail(prod), nf, int_vars, tenv, bvars, None)
    } else {
        vec![xal_emit_expr(prod, nf, int_vars, tenv, bvars)]
    };
    let bvars2 = xal_append_fast(vs, bvars);
    let iv2 = xal_remove_syms(vs, int_vars);
    let bstr = xal_emit_progn(body, nf, iv2, tenv, bvars2);
    let nvals = xal_proper_list_len(pes);
    concat("(", xal_join(xal_emit_mv_tmp_binds(pes, 0, None), ""), xal_emit_mv_vars(vs, 0, nvals, bstr), ")")
}

/// Folds key-value pairs from a `(map k1 v1 ...)` literal into nested `aMapPut` calls over `aMapEmpty`.
pub fn xal_emit_map_lit(es: Val, acc: Val) -> Val {
    if es.is_none() {
        acc
    } else if tail(es).is_none() {
        acc
    } else {
        xal_emit_map_lit(tail(tail(es)), concat("(aMapPut ", acc, " ", head(es), " ", head(tail(es)), ")"))
    }
}

/// Maps 1-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names.
pub fn xal_builtin_unary(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("car") {
        "aCar"
    } else if __xar_case_k == sym("cdr") {
        "aCdr"
    } else if __xar_case_k == sym("cadr") {
        "aCadr"
    } else if __xar_case_k == sym("cddr") {
        "aCddr"
    } else if __xar_case_k == sym("caar") {
        "aCaar"
    } else if __xar_case_k == sym("cdar") {
        "aCdar"
    } else if __xar_case_k == sym("null") {
        "aNull"
    } else if __xar_case_k == sym("not") {
        "aNot"
    } else if __xar_case_k == sym("pairp") {
        "aPairp"
    } else if __xar_case_k == sym("numberp") {
        "aNumP"
    } else if __xar_case_k == sym("fixnump") {
        "aIsFix61"
    } else if __xar_case_k == sym("symbolp") {
        "aSymP"
    } else if __xar_case_k == sym("stringp") {
        "aStrP"
    } else if __xar_case_k == sym("vecp") {
        "aVecP"
    } else if __xar_case_k == sym("mapp") {
        "aMapP"
    } else if __xar_case_k == sym("reverse") {
        "aReverse"
    } else if __xar_case_k == sym("length") {
        "aLength"
    } else if __xar_case_k == sym("vec-len") {
        "aVecLen"
    } else if __xar_case_k == sym("vec-tail") {
        "aVecTail"
    } else if __xar_case_k == sym("map-len") {
        "aMapLen"
    } else if __xar_case_k == sym("len") {
        "aLen"
    } else if __xar_case_k == sym("string-length") {
        "aStrLen"
    } else if __xar_case_k == sym("symbol-to-string") {
        "aSymToStr"
    } else if __xar_case_k == sym("string-to-symbol") {
        "aStrToSym"
    } else if __xar_case_k == sym("sym") {
        "aSym"
    } else if __xar_case_k == sym("number-to-string") {
        "aNumToStr"
    } else if __xar_case_k == sym("str") {
        "aStr"
    } else if __xar_case_k == sym("string-to-number") {
        "aInt"
    } else if __xar_case_k == sym("int") {
        "aInt"
    } else if __xar_case_k == sym("i64-vec-from-list") {
        "aI64VecFromList"
    } else if __xar_case_k == sym("i64-vec-len") {
        "aI64VecLen"
    } else if __xar_case_k == sym("i64-vec-sum") {
        "aI64VecSum"
    } else if __xar_case_k == sym("i64-vecp") {
        "aI64VecP"
    } else if __xar_case_k == sym("f64-vecp") {
        "aF64VecP"
    } else if __xar_case_k == sym("f32-vec-from-list") {
        "aF32VecFromList"
    } else if __xar_case_k == sym("f32-vec-len") {
        "aF32VecLen"
    } else if __xar_case_k == sym("f32-vec-sum") {
        "aF32VecSum"
    } else if __xar_case_k == sym("f32-vecp") {
        "aF32VecP"
    } else if __xar_case_k == sym("i32-vec-from-list") {
        "aI32VecFromList"
    } else if __xar_case_k == sym("i32-vec-len") {
        "aI32VecLen"
    } else if __xar_case_k == sym("i32-vec-sum") {
        "aI32VecSum"
    } else if __xar_case_k == sym("i32-vecp") {
        "aI32VecP"
    } else if __xar_case_k == sym("u8-vec-from-list") {
        "aU8VecFromList"
    } else if __xar_case_k == sym("u8-vec-len") {
        "aU8VecLen"
    } else if __xar_case_k == sym("u8-vec-sum") {
        "aU8VecSum"
    } else if __xar_case_k == sym("u8-vecp") {
        "aU8VecP"
    } else {
        xal_bytes_builtin_unary(op)
    }
}

/// Maps 2-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names.
pub fn xal_builtin_binary(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("cons") {
        "aCons"
    } else if __xar_case_k == sym("/") {
        "aDiv"
    } else if __xar_case_k == sym("mod") {
        "aMod"
    } else if __xar_case_k == sym("fx/") {
        "aFxDiv"
    } else if __xar_case_k == sym("fxmod") {
        "aFxMod"
    } else if __xar_case_k == sym("fxand") {
        "aFxAnd"
    } else if __xar_case_k == sym("fxor") {
        "aFxOr"
    } else if __xar_case_k == sym("fxxor") {
        "aFxXor"
    } else if __xar_case_k == sym("fxshl") {
        "aFxShl"
    } else if __xar_case_k == sym("fxshr") {
        "aFxShr"
    } else if __xar_case_k == sym("fxmulhi") {
        "aFxMulHi"
    } else if __xar_case_k == sym("<") {
        "aLt"
    } else if __xar_case_k == sym(">") {
        "aGt"
    } else if __xar_case_k == sym("<=") {
        "aLe"
    } else if __xar_case_k == sym(">=") {
        "aGe"
    } else if __xar_case_k == sym("=") {
        "aNumEq"
    } else if __xar_case_k == sym("fx<") {
        "aFxLt"
    } else if __xar_case_k == sym("fx>") {
        "aFxGt"
    } else if __xar_case_k == sym("fx<=") {
        "aFxLe"
    } else if __xar_case_k == sym("fx>=") {
        "aFxGe"
    } else if __xar_case_k == sym("fx=") {
        "aFxEq"
    } else if __xar_case_k == sym("eq") {
        "aEq"
    } else if __xar_case_k == sym("equal") {
        "aEqual"
    } else if __xar_case_k == sym("map-get") {
        "aMapGet"
    } else if __xar_case_k == sym("get") {
        "aMapGet"
    } else if __xar_case_k == sym("map-has") {
        "aMapHas"
    } else if __xar_case_k == sym("has") {
        "aMapHas"
    } else if __xar_case_k == sym("map-del") {
        "aMapDel"
    } else if __xar_case_k == sym("del") {
        "aMapDel"
    } else if __xar_case_k == sym("char-code-at") {
        "aCharCodeAt"
    } else if __xar_case_k == sym("byte") {
        "aCharCodeAt"
    } else if __xar_case_k == sym("vec-ref") {
        "aVecRef"
    } else if __xar_case_k == sym("vec-append") {
        "aVecAppend"
    } else if __xar_case_k == sym("vec-push") {
        "aVecPush"
    } else if __xar_case_k == sym("vec-take") {
        "aVecTake"
    } else if __xar_case_k == sym("vec-drop") {
        "aVecDrop"
    } else if __xar_case_k == sym("at") {
        "aAt"
    } else if __xar_case_k == sym("nth") {
        "aNth"
    } else if __xar_case_k == sym("assoc") {
        "aAssoc"
    } else if __xar_case_k == sym("member") {
        "aMember"
    } else if __xar_case_k == sym("list-head-or") {
        "aListHeadOr"
    } else if __xar_case_k == sym("i64-vec-make") {
        "aI64VecMake"
    } else if __xar_case_k == sym("i64-vec-ref") {
        "aI64VecRef"
    } else if __xar_case_k == sym("f32-vec-make") {
        "aF32VecMake"
    } else if __xar_case_k == sym("f32-vec-ref") {
        "aF32VecRef"
    } else if __xar_case_k == sym("f32-vec-dot") {
        "aF32VecDot"
    } else if __xar_case_k == sym("f32-vec-add") {
        "aF32VecAdd"
    } else if __xar_case_k == sym("f32-vec-scale") {
        "aF32VecScale"
    } else if __xar_case_k == sym("i32-vec-make") {
        "aI32VecMake"
    } else if __xar_case_k == sym("i32-vec-ref") {
        "aI32VecRef"
    } else if __xar_case_k == sym("i32-vec-add") {
        "aI32VecAdd"
    } else if __xar_case_k == sym("i32-vec-dot") {
        "aI32VecDot"
    } else if __xar_case_k == sym("u8-vec-make") {
        "aU8VecMake"
    } else if __xar_case_k == sym("u8-vec-ref") {
        "aU8VecRef"
    } else {
        xal_bytes_builtin_binary(op)
    }
}

/// Maps 3-argument typed-vector Alien builtins to their Lean `AVal` prelude function names.
pub fn xal_builtin_ternary(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("map-get-or") {
        "aMapGetOr"
    } else if __xar_case_k == sym("get-or") {
        "aMapGetOr"
    } else if __xar_case_k == sym("vec-get-or") {
        "aVecGetOr"
    } else if __xar_case_k == sym("vec-sub") {
        "aVecSub"
    } else if __xar_case_k == sym("f32-vec-set") {
        "aF32VecSet"
    } else if __xar_case_k == sym("i32-vec-set") {
        "aI32VecSet"
    } else if __xar_case_k == sym("u8-vec-set") {
        "aU8VecSet"
    } else if __xar_case_k == sym("u8-vec-find") {
        "aU8VecFind"
    } else {
        xal_bytes_builtin_ternary(op)
    }
}

/// Maps 4-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names.
pub fn xal_builtin_quaternary(op: Val) -> Val {
    xal_bytes_builtin_quaternary(op)
}

/// Maps 5-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names.
pub fn xal_builtin_quinary(op: Val) -> Val {
    xal_bytes_builtin_quinary(op)
}

/// Emits deduplicated in-scope bound variable values so distinct closures carry distinct captured environments.
pub fn xal_emit_lambda_capture_vals(bvars: Val, seen: Val, int_vars: Val, acc: Val) -> Val {
    if bvars.is_none() {
        reverse(acc)
    } else {
        let v = head(bvars);
        if seen.contains_key(v) {
            xal_emit_lambda_capture_vals(tail(bvars), seen, int_vars, acc)
        } else {
            let vstr = if ((!int_vars.is_none()) && al_truthy(&(member(v, int_vars)))) {
                concat("(AVal.int ", xal_lean_var(v), ")")
            } else {
                xal_lean_var(v)
            };
            xal_emit_lambda_capture_vals(tail(bvars), map_put(seen, v, true), int_vars, cons(vstr, acc))
        }
    }
}

/// Translates a parsed lambda body into an `AVal` term wrapped with runtime type guards for all typed params and return.
pub fn xal_emit_lambda_guarded(li: Val, nf: Val, int_vars: Val, tenv: Val, bvars: Val) -> Val {
    let params = al_at(li, 0);
    let ptypes = al_at(li, 1);
    let has_ret = al_at(li, 2);
    let ret_ty = al_at(li, 3);
    let body = al_at(li, 4);
    let pnames = xal_list_map(
        (|p| {
            xal_lean_var(p)
        }),
        params
    );
    let bvars2 = xal_append_fast(params, bvars);
    let iv2 = xal_remove_syms(params, int_vars);
    let raw = xal_emit_progn(body, nf, iv2, tenv, bvars2);
    let rbody = (if al_truthy(&(has_ret)) { xal_aval_wrap_ret_guard_def(ret_ty, raw, tenv) } else { raw });
    xal_aval_wrap_params_guards(pnames, ptypes, rbody, tenv, None)
}

/// Lower the scoped and control-flow forms before considering ordinary value calls.
// local
fn xal_emit_expr_special(hd: Val, expr: Val, args: Val, nf: Val, int_vars: Val, tenv: Val, bvars: Val) -> Val {
    if (pairp(hd) && al_eq(head(hd), sym("lambda"))) {
        let li = xal_parse_lambda_form(hd);
        if li.is_none() {
            "(aUnmodelled \"lambda\" AVal.nil)"
        } else {
            let params = al_at(li, 0);
            let gbody = xal_emit_lambda_guarded(li, nf, int_vars, tenv, bvars);
            if params.is_none() {
                gbody
            } else {
                let es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None);
                concat("((fun ", xal_fmt_params_loop(params, "AVal", None), " => ", gbody, ") ", xal_join(es, " "), ")")
            }
        }
    } else if al_eq(hd, sym("quote")) {
        xal_emit_datum(head(args))
    } else if (al_eq(hd, sym("__xa_vec_lit")) && al_truthy(&(xal_proper_list_p(args)))) {
        concat("(AVal.vec [", xal_join(xal_emit_datum_list(args, None), ", "), "])")
    } else if al_eq(hd, sym("lambda")) {
        let li = xal_parse_lambda_form(expr);
        if li.is_none() {
            concat("(aUnmodelled ", xal_lean_str(concat("lambda:", format_sexp(expr))), " AVal.nil)")
        } else {
            let params = al_at(li, 0);
            let gbody = xal_emit_lambda_guarded(li, nf, int_vars, tenv, bvars);
            let tag = xal_lean_str(concat("lambda:", format_sexp(expr)));
            let caps = xal_emit_lambda_capture_vals(bvars, HashMap::new(), int_vars, None);
            let cval = (if caps.is_none() { "AVal.nil" } else { concat("(AVal.vec [", xal_join(caps, ", "), "])") });
            if params.is_none() {
                concat("(let _ : Unit -> AVal := fun () => ", gbody, "; aUnmodelled ", tag, " ", cval, ")")
            } else {
                concat("(let _ := fun ", xal_fmt_params_loop(params, "AVal", None), " => ", gbody, "; aUnmodelled ", tag, " ", cval, ")")
            }
        }
    } else if al_eq(hd, sym("if")) {
        let c = xal_emit_expr(nth(0, args), nf, int_vars, tenv, bvars);
        let tbr = xal_emit_expr(nth(1, args), nf, int_vars, tenv, bvars);
        let fbr = if (xal_proper_list_len(args) >= 3) {
            xal_emit_expr(nth(2, args), nf, int_vars, tenv, bvars)
        } else {
            "AVal.nil"
        };
        concat("(if aTruth ", c, " then ", tbr, " else ", fbr, ")")
    } else if (al_eq(hd, sym("let")) || al_eq(hd, sym("par-let"))) {
        xal_emit_let(head(args), tail(args), nf, int_vars, tenv, bvars)
    } else if al_eq(hd, sym("let*")) {
        xal_emit_let_star(head(args), tail(args), nf, int_vars, tenv, bvars)
    } else if (al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) {
        xal_emit_mv_let(head(args), head(tail(args)), tail(tail(args)), nf, int_vars, tenv, bvars)
    } else if al_eq(hd, sym("values")) {
        let es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None);
        if es.is_none() {
            "AVal.nil"
        } else if tail(es).is_none() {
            head(es)
        } else {
            concat("(aList [", xal_join(es, ", "), "])")
        }
    } else if (al_eq(hd, sym("progn")) || al_eq(hd, sym("with-arena"))) {
        xal_emit_progn(args, nf, int_vars, tenv, bvars)
    } else if al_eq(hd, sym("and")) {
        xal_emit_and(args, nf, int_vars, tenv, bvars)
    } else if al_eq(hd, sym("or")) {
        xal_emit_or(args, nf, int_vars, tenv, bvars)
    } else if al_eq(hd, sym("cond")) {
        xal_emit_cond(args, nf, int_vars, tenv, bvars)
    } else if al_eq(hd, sym("case")) {
        concat("(let __xal_sc := ", xal_emit_expr(head(args), nf, int_vars, tenv, bvars), "; ", xal_emit_case_clauses(tail(args), nf, int_vars, tenv, bvars), ")")
    } else if al_eq(hd, sym("match")) {
        xal_emit_match(head(args), tail(args), nf, int_vars, tenv, bvars)
    } else {
        xal_emit_expr_primitives(hd, args, nf, int_vars, tenv, bvars)
    }
}

/// Emit variadic arithmetic, list and map forms, and specialized updates.
// local
fn xal_emit_expr_primitives(hd: Val, args: Val, nf: Val, int_vars: Val, tenv: Val, bvars: Val) -> Val {
    if al_eq(hd, sym("+")) {
        let es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None);
        if es.is_none() {
            "(AVal.int 0)"
        } else if tail(es).is_none() {
            head(es)
        } else {
            xal_fold_left("aAdd", tail(es), head(es))
        }
    } else if al_eq(hd, sym("fx+")) {
        let es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None);
        if es.is_none() {
            "(AVal.int 0)"
        } else if tail(es).is_none() {
            concat("(aFxAdd (AVal.int 0) ", head(es), ")")
        } else {
            xal_fold_left("aFxAdd", tail(es), head(es))
        }
    } else if al_eq(hd, sym("*")) {
        let es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None);
        if es.is_none() {
            "(AVal.int 1)"
        } else if tail(es).is_none() {
            head(es)
        } else {
            xal_fold_left("aMul", tail(es), head(es))
        }
    } else if al_eq(hd, sym("fx*")) {
        let es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None);
        if es.is_none() {
            "(AVal.int 1)"
        } else if tail(es).is_none() {
            concat("(aFxMul (AVal.int 1) ", head(es), ")")
        } else {
            xal_fold_left("aFxMul", tail(es), head(es))
        }
    } else if al_eq(hd, sym("-")) {
        let es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None);
        if es.is_none() {
            "(AVal.int 0)"
        } else if tail(es).is_none() {
            concat("(aSub (AVal.int 0) ", head(es), ")")
        } else {
            xal_fold_left("aSub", tail(es), head(es))
        }
    } else if al_eq(hd, sym("fx-")) {
        let es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None);
        if es.is_none() {
            "(AVal.int 0)"
        } else if tail(es).is_none() {
            concat("(aFxSub (AVal.int 0) ", head(es), ")")
        } else {
            xal_fold_left("aFxSub", tail(es), head(es))
        }
    } else if al_eq(hd, sym("list")) {
        concat("(aList [", xal_join(xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None), ", "), "])")
    } else if al_eq(hd, sym("vec")) {
        concat("(AVal.vec [", xal_join(xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None), ", "), "])")
    } else if al_eq(hd, sym("append")) {
        let es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None);
        if es.is_none() {
            "AVal.nil"
        } else if tail(es).is_none() {
            head(es)
        } else {
            let rev = reverse(es);
            xal_fold_right_rev("aAppend", tail(rev), head(rev))
        }
    } else if (al_eq(hd, sym("string-append")) || al_eq(hd, sym("cat"))) {
        let es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None);
        if es.is_none() {
            "(AVal.str [])"
        } else if tail(es).is_none() {
            head(es)
        } else {
            xal_fold_left("aStrAppend", tail(es), head(es))
        }
    } else if (al_eq(hd, sym("substring")) || al_eq(hd, sym("sub"))) {
        let es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None);
        concat("(aSubstring ", xal_join(es, " "), ")")
    } else if al_eq(hd, sym("make-map")) {
        "aMapEmpty"
    } else if al_eq(hd, sym("map")) {
        let es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None);
        xal_emit_map_lit(es, "aMapEmpty")
    } else if al_eq(hd, sym("map-put")) {
        let es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None);
        concat("(aMapPut ", xal_join(es, " "), ")")
    } else if al_eq(hd, sym("put")) {
        let es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None);
        concat("(aPut ", xal_join(es, " "), ")")
    } else if al_eq(hd, sym("vec-set")) {
        let es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None);
        concat("(aVecSet ", xal_join(es, " "), ")")
    } else if al_eq(hd, sym("i64-vec-set")) {
        let es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None);
        concat("(aI64VecSet ", xal_join(es, " "), ")")
    } else {
        xal_emit_expr_call(hd, args, nf, int_vars, tenv, bvars)
    }
}

/// Resolve builtin arities, data constructors, and user function calls with optional fuel.
// local
fn xal_emit_expr_call(hd: Val, args: Val, nf: Val, int_vars: Val, tenv: Val, bvars: Val) -> Val {
    if (al_eq(hd, sym("pidp")) && (xal_proper_list_len(args) == 1)) {
        concat("(if aIsPid ", xal_emit_expr(head(args), nf, int_vars, tenv, bvars), " then aTrue else AVal.nil)")
    } else if ((!xal_builtin_unary(hd).is_none()) && (xal_proper_list_len(args) == 1)) {
        concat("(", xal_builtin_unary(hd), " ", xal_emit_expr(head(args), nf, int_vars, tenv, bvars), ")")
    } else if ((al_eq(hd, sym("fxshl")) || al_eq(hd, sym("fxshr"))) &&
        (xal_proper_list_len(args) == 2) &&
        numberp(nth(1, args)) &&
        (!(al_truthy(&(xal_safe_const_for_cmp(nth(1, args), true)))))) {
        concat("(", (if al_eq(hd, sym("fxshl")) { "aFxShlLit" } else { "aFxShrLit" }), " ", xal_emit_expr(nth(0, args), nf, int_vars, tenv, bvars), " ", xal_lean_int(nth(1, args)), ")")
    } else if ((!xal_builtin_binary(hd).is_none()) && (xal_proper_list_len(args) == 2)) {
        concat("(", xal_builtin_binary(hd), " ", xal_emit_expr(nth(0, args), nf, int_vars, tenv, bvars), " ", xal_emit_expr(nth(1, args), nf, int_vars, tenv, bvars), ")")
    } else if ((!xal_builtin_ternary(hd).is_none()) && (xal_proper_list_len(args) == 3)) {
        concat("(", xal_builtin_ternary(hd), " ", xal_emit_expr(nth(0, args), nf, int_vars, tenv, bvars), " ", xal_emit_expr(nth(1, args), nf, int_vars, tenv, bvars), " ", xal_emit_expr(nth(2, args), nf, int_vars, tenv, bvars), ")")
    } else if ((!xal_builtin_quaternary(hd).is_none()) && (xal_proper_list_len(args) == 4)) {
        concat("(", xal_builtin_quaternary(hd), " ", xal_emit_expr(nth(0, args), nf, int_vars, tenv, bvars), " ", xal_emit_expr(nth(1, args), nf, int_vars, tenv, bvars), " ", xal_emit_expr(nth(2, args), nf, int_vars, tenv, bvars), " ", xal_emit_expr(nth(3, args), nf, int_vars, tenv, bvars), ")")
    } else if ((!xal_builtin_quinary(hd).is_none()) && (xal_proper_list_len(args) == 5)) {
        concat("(", xal_builtin_quinary(hd), " ", xal_emit_expr(nth(0, args), nf, int_vars, tenv, bvars), " ", xal_emit_expr(nth(1, args), nf, int_vars, tenv, bvars), " ", xal_emit_expr(nth(2, args), nf, int_vars, tenv, bvars), " ", xal_emit_expr(nth(3, args), nf, int_vars, tenv, bvars), " ", xal_emit_expr(nth(4, args), nf, int_vars, tenv, bvars), ")")
    } else if al_truthy(&({
        let vmap = xal_tenv_vmap(tenv);
        (
            (!vmap.is_none()) &&
            (
                vmap.contains_key(hd) &&
                (xal_proper_list_len(args) == xal_proper_list_len(al_at(vmap.get(hd), 2)))
            )
        )
    })) {
        let vi = xal_tenv_vmap(tenv).get(hd);
        let tag = xal_data_tag(al_at(vi, 0), al_at(vi, 1));
        let es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None);
        let tenv_v = xal_tenv_with_tparams(tenv, al_at(vi, 4));
        xal_data_ctor_wrap(tag, al_at(vi, 3), es, tenv_v)
    } else {
        let lname = xal_lean_ident(hd);
        let es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, None);
        let need_f = nf.contains_key(hd);
        let all_args = (if al_truthy(&(need_f)) { cons("fuel", es) } else { es });
        if all_args.is_none() {
            lname
        } else {
            concat("(", lname, " ", xal_join(all_args, " "), ")")
        }
    }
}

/// Core AST-to-Lean `AVal` expression translator handling special forms, builtins, ADT ctors, and fuel-passing calls.
pub fn xal_emit_expr(expr: Val, nf: Val, int_vars: Val, tenv: Val, bvars: Val) -> Val {
    if expr.is_none() {
        "AVal.nil"
    } else if al_eq(expr, true) {
        "aTrue"
    } else if numberp(expr) {
        concat("(AVal.int ", xal_lean_int(expr), ")")
    } else if stringp(expr) {
        concat("(AVal.str ", xal_lean_bytes(expr), ")")
    } else if symbolp(expr) {
        if ((!int_vars.is_none()) && al_truthy(&(member(expr, int_vars)))) {
            concat("(AVal.int ", xal_lean_var(expr), ")")
        } else if al_truthy(&(member(expr, bvars))) {
            xal_lean_var(expr)
        } else {
            let vmap = xal_tenv_vmap(tenv);
            if ((!vmap.is_none()) && vmap.contains_key(expr) && (al_at(vmap.get(expr), 2)).is_none()) {
                concat("(aUnmodelled \"nullary-ctor-fn\" AVal.nil)")
            } else {
                xal_lean_ident(expr)
            }
        }
    } else if vecp(expr) {
        xal_emit_datum(expr)
    } else if (!pairp(expr)) {
        "AVal.nil"
    } else {
        let hd = head(expr);
        let args = tail(expr);
        xal_emit_expr_special(hd, expr, args, nf, int_vars, tenv, bvars)
    }
}

/// Direct unboxed Int expression emitter (for auto-detected pure integer functions)
/// Maps fixnum binary operators to their unboxed Lean `Int -> Int -> Int` wrapping helpers.
pub fn xal_fx_bin_int_fn(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("fx+") {
        "aFxAddInt"
    } else if __xar_case_k == sym("fx-") {
        "aFxSubInt"
    } else if __xar_case_k == sym("fx*") {
        "aFxMulInt"
    } else if __xar_case_k == sym("fx/") {
        "aFxDivInt"
    } else if __xar_case_k == sym("fxmod") {
        "aFxModInt"
    } else if __xar_case_k == sym("fxand") {
        "aFxAndInt"
    } else if __xar_case_k == sym("fxor") {
        "aFxOrInt"
    } else if __xar_case_k == sym("fxxor") {
        "aFxXorInt"
    } else if __xar_case_k == sym("fxshl") {
        "aFxShlInt"
    } else if __xar_case_k == sym("fxshr") {
        "aFxShrInt"
    } else if __xar_case_k == sym("fxmulhi") {
        "aFxMulHiInt"
    } else {
        None
    }
}

/// Identifies fixnum comparison operators whose unboxed `Int` operands must be wrapped with `aFxWrap`.
pub fn xal_fx_cmp_op_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("fx<") {
        true
    } else if __xar_case_k == sym("fx>") {
        true
    } else if __xar_case_k == sym("fx<=") {
        true
    } else if __xar_case_k == sym("fx>=") {
        true
    } else if __xar_case_k == sym("fx=") {
        true
    } else {
        None
    }
}

/// Maps unbounded arithmetic and comparison operators to Lean infix operator tokens.
pub fn xal_int_op_str(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("+") {
        "+"
    } else if __xar_case_k == sym("-") {
        "-"
    } else if __xar_case_k == sym("*") {
        "*"
    } else if __xar_case_k == sym("<") {
        "<"
    } else if __xar_case_k == sym("fx<") {
        "<"
    } else if __xar_case_k == sym(">") {
        ">"
    } else if __xar_case_k == sym("fx>") {
        ">"
    } else if __xar_case_k == sym("<=") {
        "<="
    } else if __xar_case_k == sym("fx<=") {
        "<="
    } else if __xar_case_k == sym(">=") {
        ">="
    } else if __xar_case_k == sym("fx>=") {
        ">="
    } else if __xar_case_k == sym("=") {
        "="
    } else if __xar_case_k == sym("fx=") {
        "="
    } else {
        "+"
    }
}

/// Translates a list of pure-Int argument expressions into unboxed Lean `Int` terms.
pub fn xal_emit_int_args(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xal_emit_int_args(tail(xs), cons(xal_emit_int_expr(head(xs)), acc))
    }
}

/// Left-folds an infix Lean operator string across emitted `Int` operand strings.
pub fn xal_fold_infix(op: Val, items: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        xal_fold_infix(op, tail(items), concat("(", acc, " ", op, " ", head(items), ")"))
    }
}

/// Emits sequential `let*` bindings inside unboxed `Int` companion functions.
pub fn xal_emit_int_let_star(binds: Val, body: Val) -> Val {
    if binds.is_none() {
        xal_emit_int_expr(body)
    } else {
        let b = head(binds);
        concat("(let ", xal_lean_var(xal_let_lhs_sym(head(b))), " := ", xal_emit_int_expr(head(tail(b))), "; ", xal_emit_int_let_star(tail(binds), body), ")")
    }
}

/// Emits all initializer expressions of a parallel `let` inside an unboxed `Int` companion.
pub fn xal_int_let_val_exprs(binds: Val, acc: Val) -> Val {
    if binds.is_none() {
        reverse(acc)
    } else {
        xal_int_let_val_exprs(tail(binds), cons(xal_emit_int_expr(head(tail(head(binds)))), acc))
    }
}

/// Emits parallel `let`/`par-let` as an immediately applied lambda in unboxed `Int` companions.
pub fn xal_emit_int_let(binds: Val, body: Val) -> Val {
    if binds.is_none() {
        xal_emit_int_expr(body)
    } else if tail(binds).is_none() {
        xal_emit_int_let_star(binds, body)
    } else {
        let pnames = xal_let_param_names(binds, None);
        let vexprs = xal_int_let_val_exprs(binds, None);
        let bstr = xal_emit_int_expr(body);
        concat("((fun ", xal_join(pnames, " "), " => ", bstr, ") ", xal_join(vexprs, " "), ")")
    }
}

/// Translates a verified pure-Int expression directly into unboxed Lean `Int` arithmetic.
pub fn xal_emit_int_expr(expr: Val) -> Val {
    if numberp(expr) {
        xal_lean_int(expr)
    } else if symbolp(expr) {
        xal_lean_var(expr)
    } else if pairp(expr) {
        let hd = head(expr);
        let args = tail(expr);
        if al_eq(hd, sym("if")) {
            let c = nth(0, args);
            let cop = xal_int_op_str(head(c));
            let cl0 = xal_emit_int_expr(nth(1, c));
            let cr0 = xal_emit_int_expr(nth(2, c));
            let is_fx = xal_fx_cmp_op_p(head(c));
            let cl = (if al_truthy(&(is_fx)) { concat("(aFxWrap ", cl0, ")") } else { cl0 });
            let cr = (if al_truthy(&(is_fx)) { concat("(aFxWrap ", cr0, ")") } else { cr0 });
            concat("(if ", cl, " ", cop, " ", cr, " then ", xal_emit_int_expr(nth(1, args)), " else ", xal_emit_int_expr(nth(2, args)), ")")
        } else if (al_eq(hd, sym("let")) || al_eq(hd, sym("par-let"))) {
            xal_emit_int_let(head(args), head(tail(args)))
        } else if al_eq(hd, sym("let*")) {
            xal_emit_int_let_star(head(args), head(tail(args)))
        } else if (al_eq(hd, sym("-")) && (xal_proper_list_len(args) == 1)) {
            concat("(0 - ", xal_emit_int_expr(head(args)), ")")
        } else if (al_eq(hd, sym("fx-")) && (xal_proper_list_len(args) == 1)) {
            concat("(aFxSubInt 0 ", xal_emit_int_expr(head(args)), ")")
        } else if al_eq(hd, sym("/")) {
            let es = xal_emit_int_args(args, None);
            concat("(Int.fdiv ", nth(0, es), " ", nth(1, es), ")")
        } else if al_eq(hd, sym("mod")) {
            let es = xal_emit_int_args(args, None);
            concat("(Int.fmod ", nth(0, es), " ", nth(1, es), ")")
        } else if (!xal_fx_bin_int_fn(hd).is_none()) {
            let es = xal_emit_int_args(args, None);
            let fxop = xal_fx_bin_int_fn(hd);
            if tail(es).is_none() {
                concat("(aFxWrap ", head(es), ")")
            } else {
                xal_fold_left(fxop, tail(es), head(es))
            }
        } else {
            let es = xal_emit_int_args(args, None);
            if tail(es).is_none() {
                head(es)
            } else {
                xal_fold_infix(xal_int_op_str(hd), tail(es), head(es))
            }
        }
    } else {
        "0"
    }
}

/// Formats a parameter list as Lean typed binders `(__xal_var_x : Ty)` separated by spaces.
pub fn xal_fmt_params_loop(params: Val, ty: Val, acc: Val) -> Val {
    if params.is_none() {
        xal_join(reverse(acc), " ")
    } else {
        xal_fmt_params_loop(tail(params), ty, cons(concat("(", xal_lean_var(head(params)), " : ", ty, ")"), acc))
    }
}

/// Converts hyphen/underscore/slash-separated symbol bytes into a PascalCase Lean type identifier.
pub fn xal_lean_pascal_loop(s: Val, i: Val, n: Val, cap: Val, acc: Val) -> Val {
    if (i >= n) {
        let res = bytes_concat(reverse(acc));
        if (res.len() == 0) {
            "StructVal"
        } else {
            res
        }
    } else {
        let c = al_at(s, i);
        if ((c == 45) || (c == 95) || (c == 46) || (c == 47)) {
            xal_lean_pascal_loop(s, al_wrap((i + 1)), n, true, acc)
        } else if (al_truthy(&(cap)) && (c >= 97) && (c <= 122)) {
            xal_lean_pascal_loop(s, al_wrap((i + 1)), n, None, cons(bytes_byte(al_wrap((c - 32))), acc))
        } else if al_truthy(&(xal_is_ident_char(c))) {
            xal_lean_pascal_loop(s, al_wrap((i + 1)), n, None, cons(string_ref(s, i), acc))
        } else {
            xal_lean_pascal_loop(s, al_wrap((i + 1)), n, None, cons(xal_san_char(c), acc))
        }
    }
}

/// Builds a PascalCase Lean identifier for structs/ADTs, prefixing `S` if it would start with a digit.
pub fn xal_lean_pascal_ident(sym_2: Val) -> Val {
    let raw = (if symbolp(sym_2) { sym_2.to_string() } else { sym_2 });
    let p = xal_lean_pascal_loop(raw, 0, raw.len(), true, None);
    let c0 = al_at(p, 0);
    if ((c0 >= 48) && (c0 <= 57)) {
        concat("S", p)
    } else {
        p
    }
}

/// Maps an Alien struct or data type name to a PascalCase Lean type name, avoiding Lean builtin type collisions.
pub fn xal_lean_type_ident(sym_2: Val) -> Val {
    let p = xal_lean_pascal_ident(sym_2);
    if ((p == "Type") ||
        (p == "Prop") ||
        (p == "Sort") ||
        (p == "Int") ||
        (p == "Bool") ||
        (p == "String") ||
        (p == "Float") ||
        (p == "Nat") ||
        (p == "List") ||
        (p == "Option") ||
        (p == "AVal") ||
        (p == "Unit") ||
        (p == "Char")) {
        concat(p, "Val")
    } else {
        p
    }
}

/// Sanitizes an ADT variant constructor name into a valid Lean inductive constructor identifier.
pub fn xal_lean_variant_ident(sym_2: Val) -> Val {
    xal_lean_ident(sym_2)
}

/// Maps scalar Alien type symbols (`i64`/`int`/`fixnum`, `f64`/`float`, `bool`, `str`/`string`) to internal kind tags.
pub fn xal_scalar_kind(ty: Val) -> Val {
    if (!symbolp(ty)) {
        None
    } else {
        let s = string_downcase(ty.to_string());
        if ((s == "i64") || (s == "int") || (s == "integer") || (s == "fixnum")) {
            sym("int")
        } else if ((s == "f64") || (s == "float")) {
            sym("float")
        } else if (s == "bool") {
            sym("bool")
        } else if ((s == "str") || (s == "string")) {
            sym("str")
        } else if ((s == "sym") || (s == "symbol")) {
            sym("sym")
        } else {
            None
        }
    }
}

/// Tests whether an internal type-kind descriptor represents a homogeneous typed `(list T)`.
pub fn xal_list_kind_p(k: Val) -> Val {
    (if pairp(k) { xaln_tag_p(k, sym("list")) } else { None })
}

/// Tests whether an internal type-kind descriptor represents a typed nullable `(? T)` (`Option <LeanType>`).
pub fn xal_opt_kind_p(k: Val) -> Val {
    if pairp(k) {
        if al_truthy(&(xaln_tag_p(k, sym("opt")))) {
            (pairp(tail(k)) && tail(tail(k)).is_none())
        } else {
            None
        }
    } else {
        None
    }
}

/// Extracts instantiated type-argument kinds from a parameterized `(data ...)` or `(struct ...)` kind.
pub fn xal_kind_targs(k: Val) -> Val {
    if (pairp(k) &&
        (al_truthy(&(xaln_tag_p(k, sym("data")))) || al_truthy(&(xaln_tag_p(k, sym("struct"))))) &&
        pairp(tail(k)) &&
        pairp(tail(tail(k)))) {
        nth(2, k)
    } else {
        None
    }
}

/// Resolves a list of Alien type arguments into internal type-kind descriptors, failing on any unsupported arg.
pub fn xal_type_kind_list(tys: Val, tp_env: Val, smap: Val, dmap: Val, allow_aval: Val, acc: Val) -> Val {
    if tys.is_none() {
        cons(true, reverse(acc))
    } else {
        let k = xal_type_kind_in(head(tys), tp_env, smap, dmap, allow_aval);
        if k.is_none() {
            cons(None, None)
        } else {
            xal_type_kind_list(tail(tys), tp_env, smap, dmap, allow_aval, cons(k, acc))
        }
    }
}

/// Returns the ordered header parameter list (type + effect params) of a parsed struct record.
// local
fn xal_srec_all_params(srec: Val) -> Val {
    if (srec.len() >= 7) {
        al_at(srec, 6)
    } else {
        al_at(srec, 4)
    }
}

/// Returns the ordered header parameter list (type + effect params) of a parsed data record.
// local
fn xal_darec_all_params(darec: Val) -> Val {
    if (darec.len() >= 5) {
        al_at(darec, 4)
    } else {
        al_at(darec, 2)
    }
}

/// Resolves an Alien type expression under generic type-parameter bindings into an internal kind descriptor.
pub fn xal_type_kind_in(ty: Val, tp_env: Val, smap: Val, dmap: Val, allow_aval: Val) -> Val {
    if al_truthy(&(xal_t18_ctr_type_p(ty))) {
        xal_t18_ctr_kind(ty)
    } else if al_truthy(&(xal_t14_ref_type_p(ty))) {
        al_or(
            xal_t14_ref_kind(ty, tp_env, smap, dmap),
            || xal_type_kind_in(head(tail(ty)), tp_env, smap, dmap, allow_aval)
        )
    } else if ty.is_none() {
        if al_truthy(&(allow_aval)) {
            sym("aval")
        } else {
            None
        }
    } else if symbolp(ty) {
        if ((!tp_env.is_none()) && tp_env.contains_key(ty)) {
            tp_env.get(ty)
        } else {
            let sk = xal_scalar_kind(ty);
            if (!sk.is_none()) {
                sk
            } else {
                let s = xal_unbang_type_str(ty);
                if al_truthy(&(xal_t15_rec_sym_ok_p(s))) {
                    vec![sym("rec"), s]
                } else if (s == "i64-vec") {
                    sym("i64vec")
                } else if (s == "f64-vec") {
                    sym("f64vec")
                } else if (s == "f32-vec") {
                    sym("f32vec")
                } else if (s == "i32-vec") {
                    sym("i32vec")
                } else if (s == "u8-vec") {
                    sym("u8vec")
                } else if (s == "list") {
                    vec![sym("list"), sym("aval")]
                } else if ((!dmap.is_none()) && dmap.contains_key(ty) && xal_darec_all_params(dmap.get(ty)).is_none()) {
                    vec![sym("data"), ty, None]
                } else if ((!smap.is_none()) &&
                    smap.contains_key(ty) &&
                    al_truthy(&(al_at(smap.get(ty), 3))) &&
                    xal_srec_all_params(smap.get(ty)).is_none()) {
                    vec![sym("struct"), ty, None]
                } else {
                    if al_truthy(&(allow_aval)) {
                        sym("aval")
                    } else {
                        None
                    }
                }
            }
        }
    } else if (pairp(ty) && al_truthy(&(xal_proper_list_p(ty))) && symbolp(head(ty))) {
        let hd = head(ty);
        let targs = tail(ty);
        let tlen = xal_proper_list_len(tail(ty));
        let hs = xal_unbang_type_str(head(ty));
        if (!xal_t12_symset_kind(ty).is_none()) {
            xal_t12_symset_kind(ty)
        } else if ((string_downcase(hd.to_string()) == "list") && (tlen == 1)) {
            let ik = xal_type_kind_in(head(targs), tp_env, smap, dmap, true);
            vec![sym("list"), (if ik.is_none() { sym("aval") } else { ik })]
        } else if ((hs == "i64-vec") && (tlen == 1) && al_truthy(&(xal_t21c_len_slot_k_p(head(targs))))) {
            sym("i64vec")
        } else if ((hs == "f64-vec") && (tlen == 1) && al_truthy(&(xal_t21c_len_slot_k_p(head(targs))))) {
            sym("f64vec")
        } else if ((hs == "f32-vec") && (tlen == 1) && al_truthy(&(xal_t21c_len_slot_k_p(head(targs))))) {
            sym("f32vec")
        } else if ((hs == "i32-vec") && (tlen == 1) && al_truthy(&(xal_t21c_len_slot_k_p(head(targs))))) {
            sym("i32vec")
        } else if ((hs == "u8-vec") && (tlen == 1) && al_truthy(&(xal_t21c_len_slot_k_p(head(targs))))) {
            sym("u8vec")
        } else if (allow_aval.is_none() &&
            (hs == "vec") &&
            (tlen == 2) &&
            (al_truthy(&(xal_t12_len_sym_p(head(tail(targs))))) ||
                al_truthy(&(xal_t21c_lin_shape_p(head(tail(targs))))))) {
            sym("bvec")
        } else if (allow_aval.is_none() && (hs == "?") && (tlen == 1)) {
            let ik = xal_type_kind_in(head(targs), tp_env, smap, dmap, None);
            if ((!ik.is_none()) &&
                (al_eq(ik, sym("int")) ||
                    al_eq(ik, sym("str")) ||
                    al_eq(ik, sym("float")) ||
                    al_eq(ik, sym("sym")) ||
                    al_truthy(&(xal_t12_symset_kind_p(ik))) ||
                    al_truthy(&(xal_t21a_nt_opt_inner_p(ik, smap))))) {
                vec![sym("opt"), ik]
            } else {
                None
            }
        } else if (((hs == "vec") && ((tlen == 1) || (tlen == 2))) ||
            (((hs == "pvec") || (hs == "?") || (hs == "pid")) && (tlen == 1)) ||
            (((hs == "map") || (hs == "pair")) && (tlen == 2)) ||
            (((hs == "tuple") || (hs == "values")) && (tlen >= 1)) ||
            ((hs == "or") && (tlen >= 2))) {
            if al_truthy(&(allow_aval)) {
                sym("aval")
            } else {
                None
            }
        } else if ((!dmap.is_none()) && dmap.contains_key(hd)) {
            let all_ps = xal_darec_all_params(dmap.get(hd));
            if ((!all_ps.is_none()) &&
                (tlen == xal_proper_list_len(all_ps)) &&
                al_truthy(&(xal_eff_args_pure_p(targs, all_ps)))) {
                let vtargs = xal_filter_type_args(targs, all_ps, None);
                xal_let_ok_nil(
                    (ksr(xal_type_kind_list(vtargs, tp_env, smap, dmap, allow_aval, None)))(),
                    vec![sym("data"), hd, ksr]
                )
            } else {
                None
            }
        } else if ((!smap.is_none()) && smap.contains_key(hd) && al_truthy(&(al_at(smap.get(hd), 3)))) {
            let all_ps = xal_srec_all_params(smap.get(hd));
            if ((!all_ps.is_none()) &&
                (tlen == xal_proper_list_len(all_ps)) &&
                al_truthy(&(xal_eff_args_pure_p(targs, all_ps)))) {
                let vtargs = xal_filter_type_args(targs, all_ps, None);
                xal_let_ok_nil(
                    (ksr(xal_type_kind_list(vtargs, tp_env, smap, dmap, allow_aval, None)))(),
                    vec![sym("struct"), hd, ksr]
                )
            } else {
                None
            }
        } else {
            if al_truthy(&(allow_aval)) {
                sym("aval")
            } else {
                None
            }
        }
    } else {
        if al_truthy(&(allow_aval)) {
            sym("aval")
        } else {
            None
        }
    }
}

/// Resolves a monomorphic Alien type expression into an internal kind descriptor (failing on unmodeled types).
pub fn xal_type_kind(ty: Val, smap: Val, dmap: Val) -> Val {
    xal_type_kind_in(ty, None, smap, dmap, None)
}

/// Resolves a struct or ADT field type into an internal kind, defaulting untyped or opaque fields to `'aval`.
pub fn xal_field_type_kind_in(ty: Val, tp_env: Val, smap: Val, dmap: Val) -> Val {
    if ty.is_none() {
        sym("aval")
    } else {
        let k = xal_type_kind_in(ty, tp_env, smap, dmap, true);
        if k.is_none() {
            sym("aval")
        } else {
            k
        }
    }
}

/// Detects whether a struct/variant field type is erased to `AVal` or drops a length guard in `_typed` despite enforcing a runtime field guard.
pub fn xal_aval_field_guarded_p(ty: Val, tps: Val, tp_env: Val, smap: Val, dmap: Val) -> Val {
    if al_truthy(&(xal_t14_ref_type_p(ty))) {
        if (xal_t14_ref_kind(ty, tp_env, smap, dmap)).is_none() {
            xal_aval_field_guarded_p(head(tail(ty)), tps, tp_env, smap, dmap)
        } else {
            None
        }
    } else if ty.is_none() {
        None
    } else if (!xal_vec_type_len(ty).is_none()) {
        true
    } else if symbolp(ty) {
        if ((!tps.is_none()) && (!((member(ty, tps)).is_none()))) {
            None
        } else {
            let s = xal_unbang_type_str(ty);
            if ((s == "any") || (s == "val") || (s == "bool") || (s == "boolean")) {
                None
            } else {
                (xal_type_kind_in(ty, tp_env, smap, dmap, None)).is_none()
            }
        }
    } else {
        (xal_type_kind_in(ty, tp_env, smap, dmap, None)).is_none()
    }
}

/// Checks whether any field in a struct or data variant has an `AVal`-erased runtime-guarded type.
pub fn xal_any_aval_field_guarded_p(ftypes: Val, tps: Val, tp_env: Val, smap: Val, dmap: Val) -> Val {
    if ftypes.is_none() {
        None
    } else if al_truthy(&(xal_aval_field_guarded_p(head(ftypes), tps, tp_env, smap, dmap))) {
        true
    } else {
        xal_any_aval_field_guarded_p(tail(ftypes), tps, tp_env, smap, dmap)
    }
}

/// Resolves a monomorphic struct/variant field type into an internal kind with `'aval` fallback.
pub fn xal_field_type_kind(ty: Val, smap: Val, dmap: Val) -> Val {
    xal_field_type_kind_in(ty, None, smap, dmap)
}

/// Renders a list of type-argument kinds as parenthesized Lean type argument strings.
pub fn xal_kind_lean_args(ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        xal_kind_lean_args(tail(ks), cons(xal_kind_lean_type_inner(head(ks), None), acc))
    }
}

/// Renders an internal type-kind descriptor to Lean 4 type syntax, parenthesizing compound types in arg position.
pub fn xal_kind_lean_type_inner(k: Val, top_p: Val) -> Val {
    if (pairp(k) && al_truthy(&(xaln_tag_p(k, sym("utd"))))) {
        xal_kind_lean_type_inner(tail(k), top_p)
    } else if al_truthy(&(xal_t14_ref_kind_p(k))) {
        concat("(Subtype (α := ", xal_kind_lean_type(head(tail(k))), ") ", head(tail(tail(k))), ")")
    } else if al_eq(k, sym("int")) {
        "Int"
    } else if al_eq(k, sym("float")) {
        "Float"
    } else if (al_eq(k, sym("bool")) || al_eq(k, sym("tbool"))) {
        "Bool"
    } else if al_eq(k, sym("str")) {
        if al_truthy(&(top_p)) {
            "List UInt8"
        } else {
            "(List UInt8)"
        }
    } else if al_eq(k, sym("aval")) {
        "AVal"
    } else if (al_eq(k, sym("i64vec")) || al_eq(k, sym("i32vec")) || al_eq(k, sym("u8vec"))) {
        if al_truthy(&(top_p)) {
            "List Int"
        } else {
            "(List Int)"
        }
    } else if al_eq(k, sym("bvec")) {
        if al_truthy(&(top_p)) {
            "List AVal"
        } else {
            "(List AVal)"
        }
    } else if (al_eq(k, sym("f32vec")) || al_eq(k, sym("f64vec"))) {
        if al_truthy(&(top_p)) {
            "List Float"
        } else {
            "(List Float)"
        }
    } else if al_truthy(&(xal_opt_kind_p(k))) {
        let inner = concat("Option ", xal_kind_lean_type_inner(head(tail(k)), None));
        if al_truthy(&(top_p)) {
            inner
        } else {
            concat("(", inner, ")")
        }
    } else if al_truthy(&(xal_list_kind_p(k))) {
        let inner = concat("List ", xal_kind_lean_type_inner(head(tail(k)), None));
        if al_truthy(&(top_p)) {
            inner
        } else {
            concat("(", inner, ")")
        }
    } else if (pairp(k) &&
        (al_truthy(&(xaln_tag_p(k, sym("data")))) || al_truthy(&(xaln_tag_p(k, sym("struct")))))) {
        let base = xal_lean_type_ident(head(tail(k)));
        let targs = xal_kind_targs(k);
        if targs.is_none() {
            base
        } else {
            let inner = concat(base, " ", xal_join(xal_kind_lean_args(targs, None), " "));
            if al_truthy(&(top_p)) {
                inner
            } else {
                concat("(", inner, ")")
            }
        }
    } else {
        "AVal"
    }
}

/// Renders a top-level internal type-kind descriptor as a Lean 4 type string.
pub fn xal_kind_lean_type(k: Val) -> Val {
    xal_kind_lean_type_inner(k, true)
}

/// Translates a list of Alien type expressions into non-top-level Lean type argument strings.
pub fn xal_type_to_lean_args(tys: Val, tpset: Val, smap: Val, dmap: Val, acc: Val) -> Val {
    if tys.is_none() {
        reverse(acc)
    } else {
        xal_type_to_lean_args(tail(tys), tpset, smap, dmap, cons(xal_type_to_lean_inner(head(tys), tpset, smap, dmap, None), acc))
    }
}

/// Translates an Alien type expression (with generic type variables in scope) into Lean 4 type syntax.
pub fn xal_type_to_lean_inner(ty: Val, tpset: Val, smap: Val, dmap: Val, top_p: Val) -> Val {
    if al_truthy(&(xal_t14_ref_type_p(ty))) {
        let k = xal_t14_ref_kind(ty, None, smap, dmap);
        if k.is_none() {
            xal_type_to_lean_inner(head(tail(ty)), tpset, smap, dmap, top_p)
        } else {
            xal_kind_lean_type(k)
        }
    } else if ty.is_none() {
        "AVal"
    } else if symbolp(ty) {
        if ((!tpset.is_none()) && (!((member(ty, tpset)).is_none()))) {
            xal_lean_ident(ty)
        } else {
            let s = xal_unbang_type_str(ty);
            if ((s == "i64") || (s == "int") || (s == "integer") || (s == "fixnum")) {
                "Int"
            } else if (s == "bool") {
                "Bool"
            } else if ((s == "str") || (s == "string")) {
                if al_truthy(&(top_p)) {
                    "List UInt8"
                } else {
                    "(List UInt8)"
                }
            } else if ((s == "f64") || (s == "float")) {
                "Float"
            } else if ((s == "i64-vec") || (s == "i32-vec") || (s == "u8-vec")) {
                if al_truthy(&(top_p)) {
                    "List Int"
                } else {
                    "(List Int)"
                }
            } else if ((s == "f32-vec") || (s == "f64-vec")) {
                if al_truthy(&(top_p)) {
                    "List Float"
                } else {
                    "(List Float)"
                }
            } else if (s == "list") {
                if al_truthy(&(top_p)) {
                    "List AVal"
                } else {
                    "(List AVal)"
                }
            } else if ((!smap.is_none()) && smap.contains_key(ty) && xal_srec_all_params(smap.get(ty)).is_none()) {
                xal_lean_type_ident(ty)
            } else if ((!dmap.is_none()) && dmap.contains_key(ty) && xal_darec_all_params(dmap.get(ty)).is_none()) {
                xal_lean_type_ident(ty)
            } else {
                "AVal"
            }
        }
    } else if (pairp(ty) && al_truthy(&(xal_proper_list_p(ty))) && symbolp(head(ty))) {
        let hd = head(ty);
        let targs = tail(ty);
        let tlen = xal_proper_list_len(tail(ty));
        let hs = xal_unbang_type_str(head(ty));
        if ((string_downcase(hd.to_string()) == "list") && (tlen == 1)) {
            let inner = concat("List ", xal_type_to_lean_inner(head(targs), tpset, smap, dmap, None));
            if al_truthy(&(top_p)) {
                inner
            } else {
                concat("(", inner, ")")
            }
        } else if (((hs == "i64-vec") || (hs == "i32-vec") || (hs == "u8-vec")) &&
            (tlen == 1) &&
            al_truthy(&(xal_t21c_len_slot_k_p(head(targs))))) {
            if al_truthy(&(top_p)) {
                "List Int"
            } else {
                "(List Int)"
            }
        } else if (((hs == "f32-vec") || (hs == "f64-vec")) &&
            (tlen == 1) &&
            al_truthy(&(xal_t21c_len_slot_k_p(head(targs))))) {
            if al_truthy(&(top_p)) {
                "List Float"
            } else {
                "(List Float)"
            }
        } else if (((hs == "vec") && ((tlen == 1) || (tlen == 2))) ||
            (((hs == "pvec") || (hs == "?") || (hs == "pid")) && (tlen == 1)) ||
            (((hs == "map") || (hs == "pair")) && (tlen == 2)) ||
            (((hs == "tuple") || (hs == "values")) && (tlen >= 1)) ||
            ((hs == "or") && (tlen >= 2))) {
            "AVal"
        } else if ((!dmap.is_none()) &&
            dmap.contains_key(hd) &&
            (tlen == xal_proper_list_len(xal_darec_all_params(dmap.get(hd))))) {
            let base = xal_lean_type_ident(hd);
            let vtargs = xal_filter_type_args(targs, xal_darec_all_params(dmap.get(hd)), None);
            let astrs = xal_type_to_lean_args(vtargs, tpset, smap, dmap, None);
            if astrs.is_none() {
                base
            } else {
                let inner = concat(base, " ", xal_join(astrs, " "));
                if al_truthy(&(top_p)) {
                    inner
                } else {
                    concat("(", inner, ")")
                }
            }
        } else if ((!smap.is_none()) &&
            smap.contains_key(hd) &&
            al_truthy(&(al_at(smap.get(hd), 3))) &&
            (tlen == xal_proper_list_len(xal_srec_all_params(smap.get(hd))))) {
            let base = xal_lean_type_ident(hd);
            let vtargs = xal_filter_type_args(targs, xal_srec_all_params(smap.get(hd)), None);
            let astrs = xal_type_to_lean_args(vtargs, tpset, smap, dmap, None);
            if astrs.is_none() {
                base
            } else {
                let inner = concat(base, " ", xal_join(astrs, " "));
                if al_truthy(&(top_p)) {
                    inner
                } else {
                    concat("(", inner, ")")
                }
            }
        } else {
            "AVal"
        }
    } else {
        "AVal"
    }
}

/// Translates a monomorphic Alien type expression into a parenthesized Lean 4 argument-position type.
pub fn xal_type_to_lean(ty: Val, smap: Val, dmap: Val) -> Val {
    xal_type_to_lean_inner(ty, None, smap, dmap, None)
}

/// Translates a monomorphic Alien type expression into an unparenthesized top-level Lean 4 type.
pub fn xal_type_to_lean_top(ty: Val, smap: Val, dmap: Val) -> Val {
    xal_type_to_lean_inner(ty, None, smap, dmap, true)
}

/// Check Lean `DecidableEq` eligibility, threading the memo through recursive declarations.
pub fn xal_type_decidable_eq_memo(ty: Val, tpset: Val, smap: Val, dmap: Val, depth: Val, memo: Val) -> Val {
    if (depth <= 0) {
        (true, memo)
    } else if ty.is_none() {
        (true, memo)
    } else if symbolp(ty) {
        if ((!tpset.is_none()) && (!((member(ty, tpset)).is_none()))) {
            (true, memo)
        } else {
            let s = xal_unbang_type_str(ty);
            if ((s == "f64") || (s == "float") || (s == "f32-vec") || (s == "f64-vec")) {
                (None, memo)
            } else if ((!smap.is_none()) &&
                smap.contains_key(ty) &&
                al_truthy(&(al_at(smap.get(ty), 3))) &&
                xal_srec_all_params(smap.get(ty)).is_none()) {
                xal_decl_decidable_eq_memo(sym("struct"), smap.get(ty), smap, dmap, al_wrap((depth - 1)), memo)
            } else if ((!dmap.is_none()) && dmap.contains_key(ty) && xal_darec_all_params(dmap.get(ty)).is_none()) {
                xal_decl_decidable_eq_memo(sym("data"), dmap.get(ty), smap, dmap, al_wrap((depth - 1)), memo)
            } else {
                (true, memo)
            }
        }
    } else if (pairp(ty) && al_truthy(&(xal_proper_list_p(ty))) && symbolp(head(ty))) {
        let hd = head(ty);
        let targs = tail(ty);
        let tlen = xal_proper_list_len(tail(ty));
        let hs = xal_unbang_type_str(head(ty));
        if ((string_downcase(hd.to_string()) == "list") && (tlen == 1)) {
            xal_type_decidable_eq_memo(head(targs), tpset, smap, dmap, al_wrap((depth - 1)), memo)
        } else if (((hs == "f32-vec") || (hs == "f64-vec")) &&
            (tlen == 1) &&
            al_truthy(&(xal_t21c_len_slot_k_p(head(targs))))) {
            (None, memo)
        } else if (((hs == "i64-vec") || (hs == "i32-vec") || (hs == "u8-vec")) &&
            (tlen == 1) &&
            al_truthy(&(xal_t21c_len_slot_k_p(head(targs))))) {
            (true, memo)
        } else if (((hs == "vec") && ((tlen == 1) || (tlen == 2))) ||
            (((hs == "pvec") || (hs == "?") || (hs == "pid")) && (tlen == 1)) ||
            (((hs == "map") || (hs == "pair")) && (tlen == 2)) ||
            (((hs == "tuple") || (hs == "values")) && (tlen >= 1)) ||
            ((hs == "or") && (tlen >= 2))) {
            (true, memo)
        } else if ((!smap.is_none()) &&
            smap.contains_key(hd) &&
            al_truthy(&(al_at(smap.get(hd), 3))) &&
            (tlen == xal_proper_list_len(xal_srec_all_params(smap.get(hd))))) {
            let vtargs = xal_filter_type_args(targs, xal_srec_all_params(smap.get(hd)), None);
            let (ok, next) = xal_decl_decidable_eq_memo(sym("struct"), smap.get(hd), smap, dmap, al_wrap((depth - 1)), memo);
            if al_truthy(&(ok)) {
                xal_all_decidable_eq_memo(vtargs, tpset, smap, dmap, al_wrap((depth - 1)), next)
            } else {
                (None, next)
            }
        } else if ((!dmap.is_none()) &&
            dmap.contains_key(hd) &&
            (tlen == xal_proper_list_len(xal_darec_all_params(dmap.get(hd))))) {
            let vtargs = xal_filter_type_args(targs, xal_darec_all_params(dmap.get(hd)), None);
            let (ok, next) = xal_decl_decidable_eq_memo(sym("data"), dmap.get(hd), smap, dmap, al_wrap((depth - 1)), memo);
            if al_truthy(&(ok)) {
                xal_all_decidable_eq_memo(vtargs, tpset, smap, dmap, al_wrap((depth - 1)), next)
            } else {
                (None, next)
            }
        } else {
            (true, memo)
        }
    } else {
        (true, memo)
    }
}

/// Cache completed declaration checks only. Remaining depth preserves the original cycle cutoff.
/// Fields use the declaration's own type parameters; caller type arguments are checked separately.
pub fn xal_decl_decidable_eq_memo(tag: Val, rec: Val, smap: Val, dmap: Val, depth: Val, memo: Val) -> Val {
    let key = vec![tag, al_at(rec, 0), depth];
    let hit = memo.get(key);
    if hit.is_none() {
        let (ok, next) = if al_eq(tag, sym("struct")) {
    xal_all_decidable_eq_memo(al_at(rec, 2), al_at(rec, 4), smap, dmap, depth, memo)
} else {
    xal_data_decidable_eq_memo(al_at(rec, 1), al_at(rec, 2), smap, dmap, depth, memo)
};
        (ok, map_put(next, key, (if al_truthy(&(ok)) { sym("yes") } else { sym("no") })))
    } else {
        (al_eq(hit, sym("yes")), memo)
    }
}

/// Check every field in order, keeping memo entries from earlier siblings.
pub fn xal_all_decidable_eq_memo(ftypes: Val, tpset: Val, smap: Val, dmap: Val, depth: Val, memo: Val) -> Val {
    if ftypes.is_none() {
        (true, memo)
    } else {
        let (ok, next) = xal_type_decidable_eq_memo(head(ftypes), tpset, smap, dmap, depth, memo);
        if al_truthy(&(ok)) {
            xal_all_decidable_eq_memo(tail(ftypes), tpset, smap, dmap, depth, next)
        } else {
            (None, next)
        }
    }
}

/// Check equality eligibility for the fields of a struct using a fresh memo.
pub fn xal_all_decidable_eq_p_with(ftypes: Val, tpset: Val, smap: Val, dmap: Val, depth: Val) -> Val {
    let (ok, _memo) = xal_all_decidable_eq_memo(ftypes, tpset, smap, dmap, depth, HashMap::new());
    ok
}

/// Checks whether all instantiated type-argument kinds support faithful structural `DecidableEq` (excluding bool/float).
pub fn xal_kind_list_decidable_eq_p(ks: Val, smap: Val, dmap: Val) -> Val {
    if ks.is_none() {
        true
    } else if (al_eq(head(ks), sym("bool")) || al_eq(head(ks), sym("tbool"))) {
        None
    } else if al_truthy(&(xal_kind_decidable_eq_p(head(ks), smap, dmap))) {
        xal_kind_list_decidable_eq_p(tail(ks), smap, dmap)
    } else {
        None
    }
}

/// Does a (struct/data) type expression mention `bool` anywhere (transitively)?  Stored bools may hold
/// any truthy value at runtime, so structural equality over them is not modelled by Lean Bool equality.
pub fn xal_tyexpr_has_bool_p(ty: Val, smap: Val, dmap: Val, depth: Val) -> Val {
    if (depth <= 0) {
        true
    } else if ty.is_none() {
        None
    } else if symbolp(ty) {
        let s = xal_unbang_type_str(ty);
        if (s == "bool") {
            true
        } else if ((!smap.is_none()) && smap.contains_key(ty) && al_truthy(&(al_at(smap.get(ty), 3)))) {
            xal_tyexpr_list_has_bool_p(al_at(smap.get(ty), 2), smap, dmap, al_wrap((depth - 1)))
        } else if ((!dmap.is_none()) && dmap.contains_key(ty)) {
            xal_variants_have_bool_p(al_at(dmap.get(ty), 1), smap, dmap, al_wrap((depth - 1)))
        } else {
            None
        }
    } else if pairp(ty) {
        al_or(
            xal_tyexpr_has_bool_p(head(ty), smap, dmap, depth),
            || xal_tyexpr_has_bool_p(tail(ty), smap, dmap, depth)
        )
    } else {
        None
    }
}

/// Checks whether any type expression in a list transitively contains a `bool` field.
pub fn xal_tyexpr_list_has_bool_p(tys: Val, smap: Val, dmap: Val, depth: Val) -> Val {
    if tys.is_none() {
        None
    } else if al_truthy(&(xal_tyexpr_has_bool_p(head(tys), smap, dmap, depth))) {
        true
    } else {
        xal_tyexpr_list_has_bool_p(tail(tys), smap, dmap, depth)
    }
}

/// Checks whether any variant of a `data` declaration transitively stores a `bool` field.
pub fn xal_variants_have_bool_p(vs: Val, smap: Val, dmap: Val, depth: Val) -> Val {
    if vs.is_none() {
        None
    } else if al_truthy(&(xal_tyexpr_list_has_bool_p(al_at(head(vs), 2), smap, dmap, depth))) {
        true
    } else {
        xal_variants_have_bool_p(tail(vs), smap, dmap, depth)
    }
}

/// Determines whether an internal type kind has sound Lean structural equality matching runtime `equal`.
pub fn xal_kind_decidable_eq_p(k: Val, smap: Val, dmap: Val) -> Val {
    if (al_eq(k, sym("float")) ||
        al_eq(k, sym("f32vec")) ||
        al_eq(k, sym("f64vec")) ||
        al_eq(k, sym("tbool"))) {
        None
    } else if al_truthy(&(xal_list_kind_p(k))) {
        if (!(al_eq(head(tail(k)), sym("bool")))) {
            if (!(al_eq(head(tail(k)), sym("tbool")))) {
                xal_kind_decidable_eq_p(head(tail(k)), smap, dmap)
            } else {
                None
            }
        } else {
            None
        }
    } else if (pairp(k) && al_truthy(&(xaln_tag_p(k, sym("struct"))))) {
        let sn = head(tail(k));
        let targs = xal_kind_targs(k);
        if ((!smap.is_none()) && smap.contains_key(sn)) {
            if (!(al_truthy(&(xal_tyexpr_list_has_bool_p(al_at(smap.get(sn), 2), smap, dmap, 16))))) {
                if al_truthy(&(xal_all_decidable_eq_p_with(al_at(smap.get(sn), 2), al_at(smap.get(sn), 4), smap, dmap, 16))) {
                    xal_kind_list_decidable_eq_p(targs, smap, dmap)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else if (pairp(k) && al_truthy(&(xaln_tag_p(k, sym("data"))))) {
        let tn = head(tail(k));
        let targs = xal_kind_targs(k);
        if ((!dmap.is_none()) && dmap.contains_key(tn)) {
            if (!(al_truthy(&(xal_variants_have_bool_p(al_at(dmap.get(tn), 1), smap, dmap, 16))))) {
                if al_truthy(&(xal_data_decidable_eq_p_with(al_at(dmap.get(tn), 1), al_at(dmap.get(tn), 2), smap, dmap, 16))) {
                    xal_kind_list_decidable_eq_p(targs, smap, dmap)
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
        true
    }
}

/// Formats parameter types into arrow-separated segments for Lean `/-- Alien type: ... -/` doc comments.
pub fn xal_fmt_doc_params_loop(params: XalSymlist, ptypes: Vec<Val>, tpset: Val, smap: Val, dmap: Val, acc: XalStrlist) -> XalStrlist {
    if params.is_none() {
        reverse(acc)
    } else {
        let pn = xal_lean_ident(head(params));
        let pt = al_list_head_or(ptypes, None);
        let pt_str = xal_type_to_lean_inner(pt, tpset, smap, dmap, true);
        let seg = concat("(", pn, " : ", pt_str, ") -> ");
        xal_fmt_doc_params_loop(tail(params), (if pairp(ptypes) { tail(ptypes) } else { None }), tpset, smap, dmap, cons(seg, acc))
    }
}

/// Emits a Lean doc comment recording the original Alien type signature above typed `AVal` definitions.
pub fn xal_emit_defun_doc(d: Val, smap: Val, dmap: Val) -> Val {
    if (al_at(d, 5)).is_none() {
        ""
    } else {
        let params = al_at(d, 1);
        let ptypes = al_at(d, 3);
        let ret_ty = al_at(d, 4);
        let tpset = al_at(d, 12);
        let psegs = xal_fmt_doc_params_loop(params, ptypes, tpset, smap, dmap, None);
        let rstr = xal_type_to_lean_inner(ret_ty, tpset, smap, dmap, true);
        concat("/-- Alien type: ", bytes_concat(psegs), rstr, " -/\n")
    }
}

/// Typed / Untyped Defstruct & Inductive Data ADT Emission
/// Formats generic type parameters as Lean `(T : Type)` declaration binders.
pub fn xal_fmt_tparam_binders_loop(tps: Val, acc: Val) -> Val {
    if tps.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xal_fmt_tparam_binders_loop(tail(tps), cons(concat(" (", xal_lean_ident(head(tps)), " : Type)"), acc))
    }
}

/// Formats generic type parameters as space-prefixed type arguments for inductive return signatures.
pub fn xal_fmt_tparam_app_loop(tps: Val, acc: Val) -> Val {
    if tps.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xal_fmt_tparam_app_loop(tail(tps), cons(concat(" ", xal_lean_ident(head(tps))), acc))
    }
}

/// Emits Lean `structure` field declarations (`field : LeanType`) for a typed `defstruct`.
pub fn xal_struct_field_lines(fields: XalSymlist, ftypes: Vec<Val>, tpset: Val, smap: Val, dmap: Val, acc: XalStrlist) -> String {
    if fields.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let fn_ = xal_lean_ident(head(fields));
        let ft = al_list_head_or(ftypes, None);
        let lt = xal_type_to_lean_inner(ft, tpset, smap, dmap, true);
        let ln = concat("  ", fn_, " : ", lt, "\n");
        xal_struct_field_lines(tail(fields), (if pairp(ftypes) { tail(ftypes) } else { None }), tpset, smap, dmap, cons(ln, acc))
    }
}

/// Encodes struct field names as Lean parameter variables for the `AVal` vector constructor.
pub fn xal_struct_mk_elems(fields: XalSymlist, acc: XalStrlist) -> XalStrlist {
    xal_rev_append(
        acc,
        xal_list_map(
            (|f| {
                xal_lean_var(f)
            }),
            fields
        )
    )
}

/// Emits `AVal` struct getter (`aVecRef`) and type-guarded functional updater (`aVecSet`) definitions using AOT's layout guard.
pub fn xal_struct_acc_fns(sn: Val, gpred: Val, fields: Val, ftypes: Val, allow_big: Val, tenv_s: Val, idx: Val, acc: Val) -> Val {
    if fields.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let aname = xal_lean_ident(xal_struct_op_sym_get(sn, head(fields)));
        let uname = xal_lean_ident(xal_struct_op_sym_set(sn, head(fields)));
        let istr = idx.to_string();
        let ft = al_list_head_or(ftypes, None);
        let rref = concat("(aVecRef v (AVal.int ", istr, "))");
        let rbody = (if al_truthy(&(allow_big)) { rref } else { xal_aval_wrap_ret_guard_def(ft, rref, tenv_s) });
        let adef = concat("@[simp] def ", aname, " (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int ", istr, ") | _ => aGuardTy (", gpred, " v) v ", rbody, "\n");
        let setv = concat("(aVecSet v (AVal.int ", istr, ") nv)");
        let uinner = xal_aval_wrap_val_guard(ft, "nv", setv, tenv_s, allow_big);
        let udef = concat("@[simp] def ", uname, " (v : AVal) (nv : AVal) : AVal := aGuardTy (", gpred, " v) v ", uinner, "\n");
        xal_struct_acc_fns(sn, gpred, tail(fields), (if pairp(ftypes) { tail(ftypes) } else { None }), allow_big, tenv_s, al_wrap((idx + 1)), cons(udef, cons(adef, acc)))
    }
}

/// Builds a list of `_` wildcard patterns matching the field arity of a struct type predicate.
pub fn xal_struct_wilds(n: i64, acc: XalStrlist) -> XalStrlist {
    if (n <= 0) {
        acc
    } else {
        xal_struct_wilds(al_wrap((n - 1)), cons("_", acc))
    }
}

/// Emits a Lean `structure` (when typed) plus `AVal` constructor, predicate, getters, and `-with-` updaters.
pub fn xal_emit_struct(srec: Val, smap: Val, dmap: Val) -> Val {
    let sn = al_at(srec, 0);
    let pname = xal_lean_type_ident(sn);
    let fields = al_at(srec, 1);
    let ftypes = al_at(srec, 2);
    let has_t = al_at(srec, 3);
    let tparams = al_at(srec, 4);
    let tp_bind = xal_fmt_tparam_binders_loop(tparams, None);
    let tag = concat("__struct_", sn.to_string());
    let nf = xal_proper_list_len(fields);
    let sdef = if al_truthy(&(has_t)) {
        {
            let der = if al_truthy(&(xal_all_decidable_eq_p_with(ftypes, tparams, smap, dmap, 16))) {
                "deriving Repr, DecidableEq\n\n"
            } else {
                "deriving Repr\n\n"
            };
            concat("structure ", pname, tp_bind, " where\n", xal_struct_field_lines(fields, ftypes, tparams, smap, dmap, None), "  ", der)
        }
    } else {
        ""
    };
    let mk_lname = xal_lean_ident(xal_struct_op_sym_make(sn));
    let p_lname = xal_lean_ident(xal_struct_op_sym_pred(sn));
    let mk_pstr = xal_fmt_params_loop(fields, "AVal", None);
    let field_vars = xal_struct_mk_elems(fields, None);
    let tenv_s = vec![smap, dmap, None, None, tparams];
    let is_raw_i64 = xal_struct_raw_i64_p(srec);
    let is_raw_f64 = xal_struct_raw_f64_p(srec);
    let allow_big = is_raw_i64;
    let mk_val = (if al_truthy(&(is_raw_i64)) { concat("(AVal.rawStruct 0 ", xal_lean_str(tag), " [", xal_join(field_vars, ", "), "])") } else { (if al_truthy(&(is_raw_f64)) { concat("(AVal.rawStruct 1 ", xal_lean_str(tag), " [", xal_join(field_vars, ", "), "])") } else { concat("(AVal.vec [", xal_join(cons(concat("AVal.sym ", xal_lean_str(tag)), field_vars), ", "), "])") }) });
    let mk_body = xal_field_conds(ftypes, field_vars, mk_val, tenv_s, allow_big);
    let mk_def = if (mk_pstr.len() == 0) {
        concat("@[simp] def ", mk_lname, " : AVal := ", mk_body, "\n")
    } else {
        concat("@[simp] def ", mk_lname, " ", mk_pstr, " : AVal := ", mk_body, "\n")
    };
    let wilds = xal_struct_wilds(nf, None);
    let pat_elems = cons(concat("AVal.sym ", xal_lean_str(tag)), wilds);
    let p_def = (if al_truthy(&(is_raw_i64)) { concat("@[simp] def ", p_lname, " : AVal -> AVal\n", "  | AVal.rawStruct 0 ", xal_lean_str(tag), " [", xal_join(wilds, ", "), "] => aTrue\n", "  | _ => AVal.nil\n") } else { (if al_truthy(&(is_raw_f64)) { concat("@[simp] def ", p_lname, " : AVal -> AVal\n", "  | AVal.rawStruct 1 ", xal_lean_str(tag), " [", xal_join(wilds, ", "), "] => aTrue\n", "  | _ => AVal.nil\n") } else { concat("@[simp] def ", p_lname, " : AVal -> AVal\n", "  | AVal.vec [", xal_join(pat_elems, ", "), "] => aTrue\n", "  | _ => AVal.nil\n") }) });
    let gpred = xal_struct_guard_pred(sn, srec);
    let fdefs = xal_struct_acc_fns(sn, gpred, fields, ftypes, allow_big, tenv_s, 1, None);
    if al_truthy(&(xal_t21a_nt_srec_p(srec))) {
        concat(sdef, xal_t21a_emit_nt_aval(srec, smap, dmap))
    } else {
        concat(sdef, mk_def, p_def, fdefs, "\n")
    }
}

/// Formats an ADT variant's fields as Lean `(field : Type)` ctor params, renaming a binder that spells a type
/// parameter (it would capture it in the result type, e.g. `(Err (err err))`; fields are positional).
pub fn xal_data_ctor_params(fields: XalSymlist, ftypes: Vec<Val>, tpset: Val, smap: Val, dmap: Val, acc: XalStrlist) -> XalStrlist {
    if fields.is_none() {
        reverse(acc)
    } else {
        let fn0 = xal_lean_ident(head(fields));
        let fn_ = (if al_truthy(&(xal_tparam_ident_clash_p(fn0, tpset))) { concat("__xal_f_", fn0) } else { fn0 });
        let ft = al_list_head_or(ftypes, None);
        let lt = xal_type_to_lean_inner(ft, tpset, smap, dmap, true);
        let seg = concat("(", fn_, " : ", lt, ")");
        xal_data_ctor_params(tail(fields), (if pairp(ftypes) { tail(ftypes) } else { None }), tpset, smap, dmap, cons(seg, acc))
    }
}

/// Does a Lean identifier coincide with the Lean name of one of a declaration's type parameters?
pub fn xal_tparam_ident_clash_p(ident: Val, tps: Val) -> Val {
    if (!pairp(tps)) {
        None
    } else if (ident == xal_lean_ident(head(tps))) {
        true
    } else {
        xal_tparam_ident_clash_p(ident, tail(tps))
    }
}

/// Emits all `| Ctor ... : TypeName` constructor lines of a Lean `inductive` ADT declaration.
pub fn xal_data_variant_lines(tret_str: Val, vs: Val, tpset: Val, smap: Val, dmap: Val, acc: Val) -> Val {
    if vs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let v = head(vs);
        let vn = xal_lean_variant_ident(al_at(v, 0));
        let fields = al_at(v, 1);
        let ftypes = al_at(v, 2);
        let pstrs = xal_data_ctor_params(fields, ftypes, tpset, smap, dmap, None);
        let line = if pstrs.is_none() {
            concat("  | ", vn, " : ", tret_str, "\n")
        } else {
            concat("  | ", vn, " ", xal_join(pstrs, " "), " : ", tret_str, "\n")
        };
        xal_data_variant_lines(tret_str, tail(vs), tpset, smap, dmap, cons(line, acc))
    }
}

/// Check all variants, sharing completed type checks across their fields.
pub fn xal_data_decidable_eq_memo(vs: Val, tpset: Val, smap: Val, dmap: Val, depth: Val, memo: Val) -> Val {
    if vs.is_none() {
        (true, memo)
    } else {
        let (ok, next) = xal_all_decidable_eq_memo(al_at(head(vs), 2), tpset, smap, dmap, depth, memo);
        if al_truthy(&(ok)) {
            xal_data_decidable_eq_memo(tail(vs), tpset, smap, dmap, depth, next)
        } else {
            (None, next)
        }
    }
}

/// Check equality eligibility for an inductive type using a fresh memo.
pub fn xal_data_decidable_eq_p_with(vs: Val, tpset: Val, smap: Val, dmap: Val, depth: Val) -> Val {
    let (ok, _memo) = xal_data_decidable_eq_memo(vs, tpset, smap, dmap, depth, HashMap::new());
    ok
}

/// Emits a Lean `inductive` declaration (with `Repr` and optional `DecidableEq`) for an Alien `data` type.
pub fn xal_emit_data(darec: Val, smap: Val, dmap: Val) -> Val {
    let tn = al_at(darec, 0);
    let tname_str = xal_lean_type_ident(tn);
    let vs = al_at(darec, 1);
    let tparams = al_at(darec, 2);
    let tp_bind = xal_fmt_tparam_binders_loop(tparams, None);
    let tret_str = concat(tname_str, xal_fmt_tparam_app_loop(tparams, None));
    let der = if al_truthy(&(xal_data_decidable_eq_p_with(vs, tparams, smap, dmap, 16))) {
        "  deriving Repr, DecidableEq\n\n"
    } else {
        "  deriving Repr\n\n"
    };
    concat("inductive ", tname_str, tp_bind, " where\n", xal_data_variant_lines(tret_str, vs, tparams, smap, dmap, None), der)
}

/// Emits all topologically sorted struct and data declarations in dependency order.
pub fn xal_emit_type_decls_loop(tdecls: Val, smap: Val, dmap: Val, acc: Val) -> Val {
    if tdecls.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let td = head(tdecls);
        let s = if al_truthy(&(xaln_tag_p(td, sym("data")))) {
            xal_emit_data(tail(td), smap, dmap)
        } else {
            xal_emit_struct(tail(td), smap, dmap)
        };
        xal_emit_type_decls_loop(tail(tdecls), smap, dmap, cons(s, acc))
    }
}

/// Non-zero divisor tracking inside vt (integer keys 0=nz-int, 1=nz-fx, disjoint from symbol keys)
/// Retrieves the map of symbols proven nonzero (either unbounded int or mod-2^61 fixnum) from the value-typing env.
pub fn xal_vt_get_nz_map(vt: HashMap<Val, Val>, is_fx: bool) -> HashMap<Val, Val> {
    al_map_get_or(vt, (if al_truthy(&(is_fx)) { 1 } else { 0 }), HashMap::new())
}

/// Tests whether a variable symbol is statically known to be nonzero in the current branch.
pub fn xal_vt_is_nz_p(vt: HashMap<Val, Val>, sym_2: Val, is_fx: bool) -> bool {
    (symbolp(sym_2) && (xal_vt_get_nz_map(vt, is_fx)).contains_key(sym_2))
}

/// Records that a variable symbol is proven nonzero under the current branch condition.
pub fn xal_vt_mark_nz(vt: HashMap<Val, Val>, sym_2: Val, is_fx: bool) -> HashMap<Val, Val> {
    let k = (if al_truthy(&(is_fx)) { 1 } else { 0 });
    map_put(vt, k, map_put(xal_vt_get_nz_map(vt, is_fx), sym_2, true))
}

/// Retrieves the map of variables proven to lie inside the 61-bit signed fixnum range from `vt`.
pub fn xal_vt_get_fix_map(vt: HashMap<Val, Val>) -> HashMap<Val, Val> {
    al_map_get_or(vt, 2, HashMap::new())
}

/// Tests whether a variable is statically known to be a valid 61-bit fixnum.
pub fn xal_vt_is_fix_p(vt: HashMap<Val, Val>, sym_2: Val) -> bool {
    (symbolp(sym_2) && xal_vt_get_fix_map(vt).contains_key(sym_2))
}

/// Records that a variable is proven to be within the 61-bit signed fixnum range.
pub fn xal_vt_mark_fix(vt: HashMap<Val, Val>, sym_2: Val) -> HashMap<Val, Val> {
    map_put(vt, 2, map_put(xal_vt_get_fix_map(vt), sym_2, true))
}

/// Records that a variable's declared type is the exact arbitrary-precision `int`, which carries NO fix61
/// range: such a variable may hold a bigint at runtime, so no wrap/trap assumption is available for it.
pub fn xal_vt_mark_exact_int(vt: HashMap<Val, Val>, sym_2: Val) -> HashMap<Val, Val> {
    map_put(vt, 16, map_put(al_map_get_or(vt, 16, HashMap::new()), sym_2, true))
}

/// Tests whether a variable was declared with the exact arbitrary-precision `int` type.
pub fn xal_vt_is_exact_int_p(vt: HashMap<Val, Val>, sym_2: Val) -> bool {
    (symbolp(sym_2) && (al_map_get_or(vt, 16, HashMap::new())).contains_key(sym_2))
}

/// Vector bounds & integer interval tracking inside vt (integer keys:
/// 3=nonneg, 4=cap-ok(i64vec), 5=lt-vlen/lt-sym alist, 6=vlen-min map,
/// 7=vlen-alias alist, 9=int-bounds map, 10=le-vlen/le-sym alist,
/// 11=vlen-exact map, 12=eq-vlen-pairs alist, 13=vlen-sym map, 14=fn ret-vlens map,
/// 15=i64-returning typed fns map)
/// Maximum safe element count (2^25) accepted for `i64-vec-make` without risking runtime allocation traps.
pub fn xal_i64vec_max_len() -> Val {
    33554432
}

/// Maximum safe element count accepted for `i32-vec-make` in typed vector bounds tracking.
pub fn xal_i32vec_max_len() -> Val {
    134217724
}

/// Maximum safe element count accepted for `f32-vec-make` in typed vector bounds tracking.
pub fn xal_f32vec_max_len() -> Val {
    134217724
}

/// Maximum safe element count (2^28) accepted for `u8-vec-make` in typed vector bounds tracking.
pub fn xal_u8vec_max_len() -> Val {
    268435456
}

/// Lowest packed i64 lane, used to bound writes and reads in the extractor.
pub fn xal_i64_min_val() -> Val {
    -9223372036854775808
}

/// Highest packed i64 lane, used to bound writes and reads in the extractor.
pub fn xal_i64_max_val() -> Val {
    9223372036854775807
}

/// Minimum signed 32-bit integer value (-2^31) used by i32 interval and wrapping checks.
pub fn xal_i32_min_val() -> Val {
    (0 - 2147483648)
}

/// Maximum signed 32-bit integer value (2^31 - 1) used by i32 interval and wrapping checks.
pub fn xal_i32_max_val() -> Val {
    2147483647
}

/// Fetches a keyed sub-map from the `vt` refinement environment, defaulting to an empty map.
pub fn xal_vt_get_map_k(vt: HashMap<Val, Val>, k: i64) -> HashMap<Val, Val> {
    al_map_get_or(vt, k, HashMap::new())
}

/// Fetches a keyed association list (e.g. `<`/`<=` length relations) from the `vt` refinement environment.
pub fn xal_vt_get_list_k(vt: Val, k: Val) -> Val {
    vt.get(k)
}

/// Tests whether a variable is statically known to be non-negative in `vt`.
pub fn xal_vt_is_nonneg_p(vt: Val, sym_2: Val) -> Val {
    (symbolp(sym_2) && (xal_vt_get_map_k(vt, 3)).contains_key(sym_2))
}

/// Records a non-negativity fact for a variable in `vt`.
pub fn xal_vt_mark_nonneg(vt: Val, sym_2: Val) -> Val {
    map_put(vt, 3, map_put(xal_vt_get_map_k(vt, 3), sym_2, true))
}

/// Tests whether a variable is known to be within the safe `i64-vec` capacity cap.
pub fn xal_vt_is_cap_ok_p(vt: Val, sym_2: Val) -> Val {
    (symbolp(sym_2) && (xal_vt_get_map_k(vt, 4)).contains_key(sym_2))
}

/// Marks a variable as bounded below the `i64-vec` allocation limit.
pub fn xal_vt_mark_cap_ok(vt: Val, sym_2: Val) -> Val {
    map_put(vt, 4, map_put(xal_vt_get_map_k(vt, 4), sym_2, true))
}

/// Checks whether an `(a . b)` symbol pair appears in a relational fact list.
pub fn xal_alist_has_pair_p(xs: Val, a: Val, b: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let p = head(xs);
        if (al_truthy(&(xaln_tag_p(p, a))) && al_eq(tail(p), b)) {
            true
        } else {
            xal_alist_has_pair_p(tail(xs), a, b)
        }
    }
}

/// Drops every relational pair mentioning a shadowed symbol from a `vt` association list.
pub fn xal_alist_drop_sym(xs: Val, sym_2: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let p = head(xs);
        if (al_truthy(&(xaln_tag_p(p, sym_2))) || al_eq(tail(p), sym_2)) {
            xal_alist_drop_sym(tail(xs), sym_2, acc)
        } else {
            xal_alist_drop_sym(tail(xs), sym_2, cons(p, acc))
        }
    }
}

/// Looks up the target symbol associated with a key in a `vt` association list (e.g. vector length aliases).
pub fn xal_alist_get_sym(xs: Val, sym_2: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&(xaln_tag_p(head(xs), sym_2))) {
        tail(head(xs))
    } else {
        xal_alist_get_sym(tail(xs), sym_2)
    }
}

/// Records the strict inequality `isym < len(vsym)` (or `isym < sym`) in `vt` for vector bounds proofs.
pub fn xal_vt_mark_lt_vlen(vt: Val, isym: Val, vsym: Val) -> Val {
    let xs = xal_vt_get_list_k(vt, 5);
    if al_truthy(&(xal_alist_has_pair_p(xs, isym, vsym))) {
        vt
    } else {
        map_put(vt, 5, cons(cons(isym, vsym), xs))
    }
}

/// Queries whether `isym` is statically known to be strictly less than `vsym`'s length.
pub fn xal_vt_is_lt_vlen_p(vt: Val, isym: Val, vsym: Val) -> Val {
    if symbolp(isym) {
        (if symbolp(vsym) { xal_alist_has_pair_p(xal_vt_get_list_k(vt, 5), isym, vsym) } else { None })
    } else {
        None
    }
}

/// Records the non-strict inequality `isym <= len(vsym)` (or `isym <= sym`) in `vt`.
pub fn xal_vt_mark_le_vlen(vt: Val, isym: Val, vsym: Val) -> Val {
    let xs = xal_vt_get_list_k(vt, 10);
    if al_truthy(&(xal_alist_has_pair_p(xs, isym, vsym))) {
        vt
    } else {
        map_put(vt, 10, cons(cons(isym, vsym), xs))
    }
}

/// Queries whether `isym` is known to be `<=` (or `<`) `vsym`'s length.
pub fn xal_vt_is_le_vlen_p(vt: Val, isym: Val, vsym: Val) -> Val {
    if symbolp(isym) {
        if symbolp(vsym) {
            al_or(
                xal_alist_has_pair_p(xal_vt_get_list_k(vt, 10), isym, vsym),
                || xal_alist_has_pair_p(xal_vt_get_list_k(vt, 5), isym, vsym)
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Returns the statically known minimum length of a vector symbol, defaulting to 0.
pub fn xal_vt_get_vlen_min(vt: Val, vsym: Val) -> Val {
    if (!symbolp(vsym)) {
        0
    } else {
        let v = (xal_vt_get_map_k(vt, 6)).get(vsym);
        if v.is_none() {
            0
        } else {
            v
        }
    }
}

/// Tightens the known minimum length of a vector symbol monotonically in `vt`.
pub fn xal_vt_mark_vlen_min(vt: Val, vsym: Val, k: Val) -> Val {
    let m = xal_vt_get_map_k(vt, 6);
    let cur = m.get(vsym);
    let best = (if ((!cur.is_none()) && (cur >= k)) { cur } else { k });
    map_put(vt, 6, map_put(m, vsym, best))
}

/// Returns the statically known exact length of a vector symbol, or nil if unknown.
pub fn xal_vt_get_vlen_exact(vt: Val, vsym: Val) -> Val {
    if (!symbolp(vsym)) {
        None
    } else {
        (xal_vt_get_map_k(vt, 11)).get(vsym)
    }
}

/// Records an exact known length for a vector symbol and updates its minimum-length bound.
pub fn xal_vt_mark_vlen_exact(vt: Val, vsym: Val, k: Val) -> Val {
    let vt1 = xal_vt_mark_vlen_min(vt, vsym, k);
    map_put(vt1, 11, map_put(xal_vt_get_map_k(vt1, 11), vsym, k))
}

/// Records that a bound vector symbol shares the same length as an existing base vector symbol.
pub fn xal_vt_mark_vlen_alias(vt: Val, asym: Val, tsym: Val) -> Val {
    let xs = xal_vt_get_list_k(vt, 7);
    map_put(vt, 7, cons(cons(asym, tsym), xs))
}

/// Records that two vector symbols have equal length and propagates any known exact length between them.
pub fn xal_vt_mark_eq_vlen(vt: Val, a: Val, b: Val) -> Val {
    if ((!symbolp(a)) || (!symbolp(b)) || al_eq(a, b)) {
        vt
    } else {
        let xs = xal_vt_get_list_k(vt, 12);
        let vt1 = if (al_truthy(&(xal_alist_has_pair_p(xs, a, b))) || al_truthy(&(xal_alist_has_pair_p(xs, b, a)))) {
            vt
        } else {
            map_put(vt, 12, cons(cons(a, b), xs))
        };
        let ea = xal_vt_get_vlen_exact(vt1, a);
        let eb = xal_vt_get_vlen_exact(vt1, b);
        if (!ea.is_none()) {
            xal_vt_mark_vlen_exact(vt1, b, ea)
        } else if (!eb.is_none()) {
            xal_vt_mark_vlen_exact(vt1, a, eb)
        } else {
            vt1
        }
    }
}

/// Returns the integer variable symbol known to equal a vector's length, if any.
pub fn xal_vt_get_vlen_sym(vt: Val, vsym: Val) -> Val {
    if (!symbolp(vsym)) {
        None
    } else {
        (xal_vt_get_map_k(vt, 13)).get(vsym)
    }
}

/// Links a vector with every other vector bound to the same symbolic length variable via `eq-vlen`.
pub fn xal_vt_link_vlen_sym_loop(keys: Val, m: Val, vsym: Val, lsym: Val, vt: Val) -> Val {
    if keys.is_none() {
        vt
    } else {
        let k = head(keys);
        let vt1 = if ((!(al_eq(k, vsym))) && al_eq(m.get(k), lsym)) {
            xal_vt_mark_eq_vlen(vt, vsym, k)
        } else {
            vt
        };
        xal_vt_link_vlen_sym_loop(tail(keys), m, vsym, lsym, vt1)
    }
}

/// Associates a vector with its symbolic length variable and equates it with peer vectors sharing that variable.
pub fn xal_vt_mark_vlen_sym(vt: Val, vsym: Val, lsym: Val) -> Val {
    if ((!symbolp(vsym)) || (!symbolp(lsym))) {
        vt
    } else {
        let m = xal_vt_get_map_k(vt, 13);
        let m1 = map_put(m, vsym, lsym);
        let vt1 = map_put(vt, 13, m1);
        xal_vt_link_vlen_sym_loop(map_keys(m1), m1, vsym, lsym, vt1)
    }
}

/// Returns the `(lo . hi)` integer interval for a symbol, incorporating nonneg and capacity flags.
pub fn xal_vt_get_ibound(vt: Val, sym_2: Val) -> Val {
    if (!symbolp(sym_2)) {
        cons(None, None)
    } else {
        let b = (xal_vt_get_map_k(vt, 9)).get(sym_2);
        let lo0 = (if b.is_none() { None } else { head(b) });
        let hi0 = (if b.is_none() { None } else { tail(b) });
        let lo1 = (if (lo0.is_none() && al_truthy(&(xal_vt_is_nonneg_p(vt, sym_2)))) { 0 } else { lo0 });
        let hi1 = if (hi0.is_none() && al_truthy(&(xal_vt_is_cap_ok_p(vt, sym_2)))) {
            xal_i64vec_max_len()
        } else {
            hi0
        };
        cons(lo1, hi1)
    }
}

/// Intersects a symbol's integer interval with `[nlo, nhi]` and updates derived nonneg and capacity flags.
pub fn xal_vt_refine_ibound(vt: Val, sym_2: Val, nlo: Val, nhi: Val) -> Val {
    if (!symbolp(sym_2)) {
        vt
    } else {
        let cur = xal_vt_get_ibound(vt, sym_2);
        let clo = head(cur);
        let chi = tail(cur);
        let lo = (if nlo.is_none() { clo } else { (if clo.is_none() { nlo } else { (if (clo >= nlo) { clo } else { nlo }) }) });
        let hi = (if nhi.is_none() { chi } else { (if chi.is_none() { nhi } else { (if (chi <= nhi) { chi } else { nhi }) }) });
        let vt1 = map_put(vt, 9, map_put(xal_vt_get_map_k(vt, 9), sym_2, cons(lo, hi)));
        let vt2 = (if ((!lo.is_none()) && (lo >= 0)) { xal_vt_mark_nonneg(vt1, sym_2) } else { vt1 });
        if ((!hi.is_none()) && (hi <= xal_i64vec_max_len())) {
            xal_vt_mark_cap_ok(vt2, sym_2)
        } else {
            vt2
        }
    }
}

/// Removes any `vlen-sym` entry whose vector key or length-variable value is shadowed by a new binding.
pub fn xal_map_drop_vlen_sym_val(keys: Val, m: Val, sym_2: Val, acc: Val) -> Val {
    if keys.is_none() {
        acc
    } else {
        let k = head(keys);
        let v = m.get(k);
        if (al_eq(k, sym_2) || al_eq(v, sym_2)) {
            xal_map_drop_vlen_sym_val(tail(keys), m, sym_2, acc)
        } else {
            xal_map_drop_vlen_sym_val(tail(keys), m, sym_2, map_put(acc, k, v))
        }
    }
}

/// Invalidates all refinement facts (nonzero, fixnum, bounds, length aliases) mentioning a newly shadowed variable.
pub fn xal_vt_clear_nz(vt: Val, sym_2: Val) -> Val {
    let m0 = xal_vt_get_nz_map(vt, None);
    let m1 = xal_vt_get_nz_map(vt, true);
    let m2 = xal_vt_get_fix_map(vt);
    let m3 = xal_vt_get_map_k(vt, 3);
    let m4 = xal_vt_get_map_k(vt, 4);
    let l5 = xal_vt_get_list_k(vt, 5);
    let m6 = xal_vt_get_map_k(vt, 6);
    let l7 = xal_vt_get_list_k(vt, 7);
    let m9 = xal_vt_get_map_k(vt, 9);
    let l10 = xal_vt_get_list_k(vt, 10);
    let m11 = xal_vt_get_map_k(vt, 11);
    let l12 = xal_vt_get_list_k(vt, 12);
    let m13 = xal_vt_get_map_k(vt, 13);
    let vt1 = (if m0.contains_key(sym_2) { map_put(vt, 0, map_del(m0, sym_2)) } else { vt });
    let vt2 = (if m1.contains_key(sym_2) { map_put(vt1, 1, map_del(m1, sym_2)) } else { vt1 });
    let vt3 = (if m2.contains_key(sym_2) { map_put(vt2, 2, map_del(m2, sym_2)) } else { vt2 });
    let vt4 = (if m3.contains_key(sym_2) { map_put(vt3, 3, map_del(m3, sym_2)) } else { vt3 });
    let vt5 = (if m4.contains_key(sym_2) { map_put(vt4, 4, map_del(m4, sym_2)) } else { vt4 });
    let vt6 = (if l5.is_none() { vt5 } else { map_put(vt5, 5, xal_alist_drop_sym(l5, sym_2, None)) });
    let vt7 = (if m6.contains_key(sym_2) { map_put(vt6, 6, map_del(m6, sym_2)) } else { vt6 });
    let vt8 = (if l7.is_none() { vt7 } else { map_put(vt7, 7, xal_alist_drop_sym(l7, sym_2, None)) });
    let vt9 = (if m9.contains_key(sym_2) { map_put(vt8, 9, map_del(m9, sym_2)) } else { vt8 });
    let vt10 = (if l10.is_none() { vt9 } else { map_put(vt9, 10, xal_alist_drop_sym(l10, sym_2, None)) });
    let vt11 = (if m11.contains_key(sym_2) { map_put(vt10, 11, map_del(m11, sym_2)) } else { vt10 });
    let vt12 = (if l12.is_none() { vt11 } else { map_put(vt11, 12, xal_alist_drop_sym(l12, sym_2, None)) });
    let vt13 = if map_keys(m13).is_none() {
        vt12
    } else {
        map_put(vt12, 13, xal_map_drop_vlen_sym_val(map_keys(m13), m13, sym_2, HashMap::new()))
    };
    let vt14 = xal_t18_vt_clear(vt13, sym_2);
    if vt14.contains_key(sym_2) {
        map_del(vt14, sym_2)
    } else {
        vt14
    }
}

/// Clears refinement facts for a list of newly bound symbols to keep lexical shadowing sound.
pub fn xal_vt_clear_syms(vt: Val, syms: Val) -> Val {
    if syms.is_none() {
        vt
    } else {
        xal_vt_clear_syms(xal_vt_clear_nz(vt, head(syms)), tail(syms))
    }
}

/// Binds a variable to a type kind in `vt` after clearing stale refinement facts for that symbol.
pub fn xal_vt_put_var(vt: Val, sym_2: Val, kind: Val) -> Val {
    map_put(xal_vt_clear_nz(vt, sym_2), sym_2, kind)
}

/// Returns the maximum runtime element capacity associated with a typed vector length primitive.
pub fn xal_vec_len_op_max(hd: Val) -> Val {
    if al_eq(hd, sym("i64-vec-len")) {
        xal_i64vec_max_len()
    } else if (al_eq(hd, sym("i32-vec-len")) || al_eq(hd, sym("f32-vec-len"))) {
        xal_i32vec_max_len()
    } else if al_eq(hd, sym("u8-vec-len")) {
        xal_u8vec_max_len()
    } else {
        None
    }
}

/// Traces length-preserving vector updates (`*-vec-set`, `*-vec-add`, `f32-vec-scale`) back to their base vector symbol.
pub fn xal_vec_base_sym(vexpr: Val, vt: Val) -> Val {
    if symbolp(vexpr) {
        let al = xal_alist_get_sym(xal_vt_get_list_k(vt, 7), vexpr);
        if al.is_none() {
            vexpr
        } else {
            al
        }
    } else if (pairp(vexpr) && al_truthy(&(xal_proper_list_p(vexpr)))) {
        let hd = head(vexpr);
        let alen = xal_proper_list_len(vexpr);
        if (((al_eq(hd, sym("i64-vec-set")) ||
                    al_eq(hd, sym("i32-vec-set")) ||
                    al_eq(hd, sym("u8-vec-set")) ||
                    al_eq(hd, sym("f32-vec-set"))) &&
                (alen == 4)) ||
            (al_eq(hd, sym("vec-set")) &&
                (alen == 4) &&
                al_truthy(&({
                    let b = xal_vec_base_sym(nth(1, vexpr), vt);
                    (
                        (!b.is_none()) &&
                        (pairp(al_map_get_or(vt, b, None)) && al_eq(head(al_map_get_or(vt, b, None)), sym("rvec")))
                    )
                }))) ||
            ((al_eq(hd, sym("i32-vec-add")) ||
                    al_eq(hd, sym("f32-vec-add")) ||
                    al_eq(hd, sym("f32-vec-scale"))) &&
                (alen == 3))) {
            xal_vec_base_sym(nth(1, vexpr), vt)
        } else {
            None
        }
    } else {
        None
    }
}

/// Alias delegating base-vector symbol resolution to `xal-vec-base-sym`.
pub fn xal_i64vec_base_sym(vexpr: Val, vt: Val) -> Val {
    xal_vec_base_sym(vexpr, vt)
}

/// Extracts the underlying vector symbol from a `(len v)` or `(*-vec-len v)` expression.
pub fn xal_vec_len_expr_sym(expr: Val, vt: Val) -> Val {
    if (pairp(expr) &&
        al_truthy(&(xal_proper_list_p(expr))) &&
        (xal_proper_list_len(expr) == 2) &&
        (al_truthy(&(xaln_tag_p(expr, sym("i64-vec-len")))) ||
            al_truthy(&(xaln_tag_p(expr, sym("i32-vec-len")))) ||
            al_truthy(&(xaln_tag_p(expr, sym("u8-vec-len")))) ||
            al_truthy(&(xaln_tag_p(expr, sym("f32-vec-len")))) ||
            al_truthy(&(xaln_tag_p(expr, sym("vec-len")))) ||
            al_truthy(&(xaln_tag_p(expr, sym("len")))))) {
        xal_vec_base_sym(nth(1, expr), vt)
    } else {
        None
    }
}

/// Alias delegating length-expression vector symbol extraction to `xal-vec-len-expr-sym`.
pub fn xal_i64vec_len_expr_sym(expr: Val, vt: Val) -> Val {
    xal_vec_len_expr_sym(expr, vt)
}

/// Extracts an integer constant value from a numeric literal or unary `(- n)` literal.
pub fn xal_const_int_val(e: Val) -> Val {
    if numberp(e) {
        e
    } else if (pairp(e) &&
        al_truthy(&(xaln_tag_p(e, sym("-")))) &&
        pairp(tail(e)) &&
        tail(tail(e)).is_none() &&
        numberp(head(tail(e)))) {
        (0 - head(tail(e)))
    } else {
        None
    }
}

/// Ensures a constant used in fixnum comparison refinement lies within the 61-bit signed fixnum range.
pub fn xal_safe_const_for_cmp(c: Val, is_fx: Val) -> Val {
    if numberp(c) {
        if al_truthy(&(is_fx)) {
            {
                let half = xal_fx_half_const();
                ((c >= (0 - half)) && (c < half))
            }
        } else {
            true
        }
    } else {
        None
    }
}

/// Checks whether a non-nil interval endpoint can soundly refine a fixnum or unbounded integer comparison.
pub fn xal_safe_bound_for_cmp(c: Val, is_fx: Val) -> Val {
    if c.is_none() {
        None
    } else if al_truthy(&(is_fx)) {
        xal_safe_const_for_cmp(c, true)
    } else {
        true
    }
}

/// Performs lightweight interval analysis over integer arithmetic, typed vector reads, lengths, and `if` branches.
pub fn xal_expr_ibound(expr: Val, vt: Val) -> Val {
    if numberp(expr) {
        cons(expr, expr)
    } else if symbolp(expr) {
        xal_vt_get_ibound(vt, expr)
    } else if (pairp(expr) && al_truthy(&(xal_proper_list_p(expr))) && symbolp(head(expr))) {
        let hd = head(expr);
        let alen = xal_proper_list_len(expr);
        if (al_eq(hd, sym("-")) && (alen == 2)) {
            let b = xal_expr_ibound(nth(1, expr), vt);
            cons(
                (if tail(b).is_none() { None } else { (0 - tail(b)) }),
                (if head(b).is_none() { None } else { (0 - head(b)) })
            )
        } else if (al_eq(hd, sym("+")) && (alen == 3)) {
            let ba = xal_expr_ibound(nth(1, expr), vt);
            let bb = xal_expr_ibound(nth(2, expr), vt);
            cons(
                (if (head(ba).is_none() || head(bb).is_none()) { None } else { (head(ba) + head(bb)) }),
                (if (tail(ba).is_none() || tail(bb).is_none()) { None } else { (tail(ba) + tail(bb)) })
            )
        } else if (al_eq(hd, sym("-")) && (alen == 3)) {
            let ba = xal_expr_ibound(nth(1, expr), vt);
            let bb = xal_expr_ibound(nth(2, expr), vt);
            cons(
                (if (head(ba).is_none() || tail(bb).is_none()) { None } else { (head(ba) - tail(bb)) }),
                (if (tail(ba).is_none() || head(bb).is_none()) { None } else { (tail(ba) - head(bb)) })
            )
        } else if (al_eq(hd, sym("u8-vec-ref")) && (alen == 3)) {
            cons(0, 255)
        } else if (al_eq(hd, sym("i64-vec-ref")) && (alen == 3)) {
            cons(xal_i64_min_val(), xal_i64_max_val())
        } else if (al_eq(hd, sym("i32-vec-ref")) && (alen == 3)) {
            cons(xal_i32_min_val(), xal_i32_max_val())
        } else {
            let lmax = (if (alen == 2) { xal_vec_len_op_max(hd) } else { None });
            if (!lmax.is_none()) {
                let r = xal_vec_known_len_range(nth(1, expr), vt);
                if (!tail(r).is_none()) {
                    cons(tail(r), tail(r))
                } else {
                    cons(head(r), lmax)
                }
            } else if ((al_eq(hd, sym("len")) || al_eq(hd, sym("length")) || al_eq(hd, sym("string-length"))) &&
                (alen == 2)) {
                cons(0, None)
            } else if (al_eq(hd, sym("if")) && (alen == 4)) {
                let bt = xal_expr_ibound(nth(2, expr), xal_vt_add_nz_from_pred(nth(1, expr), vt));
                let bf = xal_expr_ibound(nth(3, expr), xal_vt_add_nz_from_pred(vec![sym("not"), nth(1, expr)], vt));
                let lo = (if (head(bt).is_none() || head(bf).is_none()) { None } else { (if (head(bt) <= head(bf)) { head(bt) } else { head(bf) }) });
                let hi = (if (tail(bt).is_none() || tail(bf).is_none()) { None } else { (if (tail(bt) >= tail(bf)) { tail(bt) } else { tail(bf) }) });
                cons(lo, hi)
            } else {
                cons(None, None)
            }
        }
    } else {
        cons(None, None)
    }
}

/// Returns the maximum safe allocation length for a typed `*-vec-make` constructor.
pub fn xal_vec_make_max(hd: Val) -> Val {
    if al_eq(hd, sym("i64-vec-make")) {
        xal_i64vec_max_len()
    } else if (al_eq(hd, sym("i32-vec-make")) || al_eq(hd, sym("f32-vec-make"))) {
        xal_i32vec_max_len()
    } else if al_eq(hd, sym("u8-vec-make")) {
        xal_u8vec_max_len()
    } else {
        None
    }
}

/// Extracts compile-time element expressions from a quoted list or `(list ...)` literal for `*-vec-from-list` checks.
pub fn xal_literal_list_elems(expr: Val) -> Val {
    if expr.is_none() {
        cons(true, None)
    } else if (pairp(expr) && al_truthy(&(xal_proper_list_p(expr)))) {
        let hd = head(expr);
        if (al_eq(hd, sym("quote")) && pairp(tail(expr)) && tail(tail(expr)).is_none()) {
            let q = head(tail(expr));
            if (q.is_none() || (pairp(q) && al_truthy(&(xal_proper_list_p(q))))) {
                cons(true, q)
            } else {
                cons(None, None)
            }
        } else if al_eq(hd, sym("list")) {
            cons(true, tail(expr))
        } else {
            cons(None, None)
        }
    } else {
        cons(None, None)
    }
}

/// Returns the maximum safe length accepted for a typed `*-vec-from-list` constructor.
pub fn xal_vec_from_list_max(hd: Val) -> Val {
    if al_eq(hd, sym("i64-vec-from-list")) {
        xal_i64vec_max_len()
    } else if (al_eq(hd, sym("i32-vec-from-list")) || al_eq(hd, sym("f32-vec-from-list"))) {
        xal_i32vec_max_len()
    } else if al_eq(hd, sym("u8-vec-from-list")) {
        xal_u8vec_max_len()
    } else {
        None
    }
}

/// Computes `(min-len . exact-len)` for a typed vector expression across constructors, aliases, and length-preserving ops.
pub fn xal_vec_known_len_range(vexpr: Val, vt: Val) -> Val {
    if symbolp(vexpr) {
        let al0 = xal_alist_get_sym(xal_vt_get_list_k(vt, 7), vexpr);
        let al = (if al0.is_none() { vexpr } else { al0 });
        let d = xal_vt_get_vlen_min(vt, vexpr);
        let a = xal_vt_get_vlen_min(vt, al);
        let ml = (if (d >= a) { d } else { a });
        let ed = xal_vt_get_vlen_exact(vt, vexpr);
        let ea = xal_vt_get_vlen_exact(vt, al);
        let ex = (if (!ed.is_none()) { ed } else { ea });
        let ml2 = (if ((!ex.is_none()) && (ex > ml)) { ex } else { ml });
        cons(ml2, ex)
    } else if (pairp(vexpr) && al_truthy(&(xal_proper_list_p(vexpr)))) {
        let hd = head(vexpr);
        let alen = xal_proper_list_len(vexpr);
        let mmax = (if (alen == 3) { xal_vec_make_max(hd) } else { None });
        if (!mmax.is_none()) {
            let nb = xal_expr_ibound(nth(1, vexpr), vt);
            let lo = head(nb);
            let hi = tail(nb);
            if ((!lo.is_none()) && (lo >= 0) && (!hi.is_none()) && (hi <= mmax)) {
                cons(lo, (if (lo == hi) { lo } else { None }))
            } else {
                cons(0, None)
            }
        } else {
            let flmax = (if (alen == 2) { xal_vec_from_list_max(hd) } else { None });
            if (!flmax.is_none()) {
                let lr = xal_literal_list_elems(nth(1, vexpr));
                if al_truthy(&(head(lr))) {
                    let k = xal_proper_list_len(tail(lr));
                    if ((k >= 0) && (k <= flmax)) {
                        cons(k, k)
                    } else {
                        cons(0, None)
                    }
                } else {
                    cons(0, None)
                }
            } else if (((al_eq(hd, sym("i64-vec-set")) ||
                        al_eq(hd, sym("i32-vec-set")) ||
                        al_eq(hd, sym("u8-vec-set")) ||
                        al_eq(hd, sym("f32-vec-set"))) &&
                    (alen == 4)) ||
                (al_eq(hd, sym("f32-vec-scale")) && (alen == 3))) {
                xal_vec_known_len_range(nth(1, vexpr), vt)
            } else if ((al_eq(hd, sym("i32-vec-add")) || al_eq(hd, sym("f32-vec-add"))) && (alen == 3)) {
                let ra = xal_vec_known_len_range(nth(1, vexpr), vt);
                let rb = xal_vec_known_len_range(nth(2, vexpr), vt);
                let ml = (if (head(ra) >= head(rb)) { head(ra) } else { head(rb) });
                let ex = (if (!tail(ra).is_none()) { tail(ra) } else { tail(rb) });
                cons(ml, ex)
            } else if al_truthy(&(xal_t21c_vecx_op_p(hd))) {
                xal_t21c_vec_known_len_range(hd, tail(vexpr), vt)
            } else if (symbolp(hd) && (xal_vt_get_map_k(vt, 14)).contains_key(hd)) {
                let ent = (xal_vt_get_map_k(vt, 14)).get(hd);
                let fn_len = head(ent);
                let pvlens = tail(ent);
                if ((!fn_len.is_none()) && al_truthy(&(xal_call_vlens_ok_p(tail(vexpr), pvlens, vt, None)))) {
                    cons(fn_len, fn_len)
                } else {
                    cons(0, None)
                }
            } else {
                cons(0, None)
            }
        }
    } else {
        cons(0, None)
    }
}

/// Returns the statically guaranteed minimum length of a vector expression.
pub fn xal_i64vec_known_min_len(vexpr: Val, vt: Val) -> Val {
    head(xal_vec_known_len_range(vexpr, vt))
}

/// Recovers a symbolic integer variable known to equal a vector expression's length.
pub fn xal_vec_expr_len_sym(vexpr: Val, vt: Val) -> Val {
    let bs = xal_vec_base_sym(vexpr, vt);
    let s1 = (if symbolp(vexpr) { xal_vt_get_vlen_sym(vt, vexpr) } else { None });
    if (!s1.is_none()) {
        s1
    } else {
        let s2 = (if (!bs.is_none()) { xal_vt_get_vlen_sym(vt, bs) } else { None });
        if (!s2.is_none()) {
            s2
        } else if (pairp(vexpr) && al_truthy(&(xal_proper_list_p(vexpr)))) {
            let hd = head(vexpr);
            let alen = xal_proper_list_len(vexpr);
            if ((alen == 3) && (!xal_vec_make_max(hd).is_none()) && symbolp(nth(1, vexpr))) {
                nth(1, vexpr)
            } else if (((al_eq(hd, sym("i64-vec-set")) ||
                        al_eq(hd, sym("i32-vec-set")) ||
                        al_eq(hd, sym("u8-vec-set")) ||
                        al_eq(hd, sym("f32-vec-set"))) &&
                    (alen == 4)) ||
                ((al_eq(hd, sym("i32-vec-add")) ||
                        al_eq(hd, sym("f32-vec-add")) ||
                        al_eq(hd, sym("f32-vec-scale"))) &&
                    (alen == 3))) {
                xal_vec_expr_len_sym(nth(1, vexpr), vt)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Runs BFS over equal-length vector pairs in `vt` to decide whether two vectors share equal length transitively.
pub fn xal_eq_vlen_reach_loop(work: Val, visited: Val, target: Val, pairs: Val) -> Val {
    if work.is_none() {
        None
    } else {
        let cur = head(work);
        let rem = tail(work);
        if al_eq(cur, target) {
            true
        } else if visited.contains_key(cur) {
            xal_eq_vlen_reach_loop(rem, visited, target, pairs)
        } else {
            let next = xal_eq_vlen_neighbors(pairs, cur, rem);
            xal_eq_vlen_reach_loop(next, map_put(visited, cur, true), target, pairs)
        }
    }
}

/// Collects direct undirected neighbors of a vector symbol in the `eq-vlen` pair graph.
pub fn xal_eq_vlen_neighbors(pairs: Val, cur: Val, acc: Val) -> Val {
    if pairs.is_none() {
        acc
    } else {
        let p = head(pairs);
        let a = head(p);
        let b = tail(p);
        let acc1 = (if al_eq(a, cur) { cons(b, acc) } else { (if al_eq(b, cur) { cons(a, acc) } else { acc }) });
        xal_eq_vlen_neighbors(tail(pairs), cur, acc1)
    }
}

/// Proves that two typed vectors have identical length (by exact size, base alias, `eq-vlen` graph, or shared len var).
pub fn xal_vec_same_len_p(va: Val, vb: Val, vt: Val) -> Val {
    let ra = xal_vec_known_len_range(va, vt);
    let rb = xal_vec_known_len_range(vb, vt);
    if ((!tail(ra).is_none()) && (!tail(rb).is_none()) && (tail(ra) == tail(rb))) {
        true
    } else {
        let ba = xal_vec_base_sym(va, vt);
        let bb = xal_vec_base_sym(vb, vt);
        if ((!ba.is_none()) &&
            (!bb.is_none()) &&
            (al_eq(ba, bb) ||
                al_truthy(&(xal_eq_vlen_reach_loop(vec![ba], HashMap::new(), bb, xal_vt_get_list_k(vt, 12)))))) {
            true
        } else {
            let sa = xal_vec_expr_len_sym(va, vt);
            let sb = xal_vec_expr_len_sym(vb, vt);
            ((!sa.is_none()) && ((!sb.is_none()) && al_eq(sa, sb)))
        }
    }
}

/// Transfers vector length ranges, aliases, length symbols, and integer intervals onto a newly bound `let`/`let*` variable.
pub fn xal_vt_bind_i64vec_info_in(vt: Val, sym_2: Val, val_expr: Val, ev_vt: Val, bound_set: Val) -> Val {
    let rg = xal_vec_known_len_range(val_expr, ev_vt);
    let ml = head(rg);
    let ex = tail(rg);
    let bs = xal_vec_base_sym(val_expr, ev_vt);
    let lsym = xal_vec_expr_len_sym(val_expr, ev_vt);
    let vt1 = (if (ml > 0) { xal_vt_mark_vlen_min(vt, sym_2, ml) } else { vt });
    let vt2 = (if (!ex.is_none()) { xal_vt_mark_vlen_exact(vt1, sym_2, ex) } else { vt1 });
    let vt3 = if ((!bs.is_none()) &&
            (!(al_eq(bs, sym_2))) &&
            (bound_set.is_none() || (!bound_set.contains_key(bs)))) {
        xal_vt_mark_vlen_alias(vt2, sym_2, bs)
    } else {
        vt2
    };
    let vt4 = if ((!lsym.is_none()) &&
            (!(al_eq(lsym, sym_2))) &&
            (bound_set.is_none() || (!bound_set.contains_key(lsym)))) {
        xal_vt_mark_vlen_sym(vt3, sym_2, lsym)
    } else {
        vt3
    };
    let vt5 = if (pairp(val_expr) &&
            al_truthy(&(xal_proper_list_p(val_expr))) &&
            (xal_proper_list_len(val_expr) == 2) &&
            (!xal_vec_len_op_max(head(val_expr)).is_none())) {
        {
            let arg1 = nth(1, val_expr);
            let varg = xal_vec_base_sym(arg1, ev_vt);
            if ((!varg.is_none()) &&
                (!(al_eq(varg, sym_2))) &&
                (bound_set.is_none() ||
                    ((!bound_set.contains_key(varg)) && (!(symbolp(arg1) && bound_set.contains_key(arg1)))))) {
                xal_vt_mark_vlen_sym(vt4, varg, sym_2)
            } else {
                vt4
            }
        }
    } else {
        vt4
    };
    let ib = xal_expr_ibound(val_expr, ev_vt);
    if (bs.is_none() && ((!head(ib).is_none()) || (!tail(ib).is_none()))) {
        xal_vt_refine_ibound(vt5, sym_2, head(ib), tail(ib))
    } else {
        vt5
    }
}

/// Convenience wrapper propagating vector/interval facts for a single sequential binding.
pub fn xal_vt_bind_i64vec_info(vt: Val, sym_2: Val, val_expr: Val, ev_vt: Val) -> Val {
    xal_vt_bind_i64vec_info_in(vt, sym_2, val_expr, ev_vt, None)
}

