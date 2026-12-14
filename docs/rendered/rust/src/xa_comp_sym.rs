// [Alien pure view (rust) | 74 fns, 0 structs | 0 effectful]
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

/// Tests whether a normalized type code is the canonical singleton symbol descriptor `"sym:<name>"`, the one
/// representation both the mono pass and the generic unifier carry for a quoted symbol literal type.
pub fn xa_sym_lit_p(tp: Val) -> Val {
    (
        stringp(tp) &&
        (
            (tp.len() > 4) &&
            ((&tp[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "sym:")
        )
    )
}

/// Exact symbol name a singleton descriptor carries (the `(symbol->string s)` bytes of the literal).
pub fn xa_sym_lit_name(tp: Val) -> Val {
    (&tp[4..tp.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// Builds the canonical singleton descriptor for the symbol named `nm`.
pub fn xa_sym_mk(nm: Val) -> Val {
    concat("sym:", nm)
}

/// Surface spelling of a singleton symbol type for diagnostics (`"sym:get"` reads back as `'get`).
pub fn xa_sym_disp(tp: Val) -> Val {
    concat("'", xa_sym_lit_name(tp))
}

/// One-way widening of the feature: every singleton symbol type flows into plain `sym` (so no existing `sym`
/// code breaks), and `sym` never flows back into a singleton without a flow-sensitive narrowing.
pub fn xa_sym_widen_ok_p(t1: Val, t2: Val) -> Val {
    (if al_truthy(&(xa_sym_lit_p(t1))) { (t2 == "sym") } else { None })
}

/// Tests whether a generic-pass target type accepts every plain `sym`: `sym` itself, a nullable `(? T)` whose
/// inner type does, or a closed union listing `sym` (`(or sym str)`), so a singleton union widens into each.
pub fn xa_sym_target_accepts_sym_p(db: Val) -> Val {
    if (db == "sym") {
        true
    } else if (pairp(db) && (head(db) == "?") && pairp(tail(db))) {
        xa_sym_target_accepts_sym_p(nth(1, db))
    } else if (pairp(db) && (head(db) == "or") && pairp(tail(db)) && pairp(nth(1, db))) {
        xa_sym_str_member_p("sym", nth(1, db))
    } else {
        None
    }
}

/// One-way widening of a closed singleton symbol union (`(or 'ok 'err)`) to a `sym`-accepting target (`sym`,
/// `(? sym)`, `(or sym str)`) inside immutable and covariant containers (`pair`, `tuple`, `list`, `vec`, `pvec`,
/// `future`, `map`); a nullable `(? (or 'ok 'err))` widens only into a nullable target, so it never reaches a
/// non-nullable `sym`. Strict invariant positions (`pid`, user invariant/contravariant generics) use
/// `xa-gtyp-inv-eq-loop` and never widen through this helper.
pub fn xa_sym_union_widen_ok_p(da: Val, db: Val) -> Val {
    if (pairp(da) && (head(da) == "?") && pairp(tail(da))) {
        if (pairp(db) && (head(db) == "?") && pairp(tail(db))) {
            xa_sym_union_widen_ok_p(nth(1, da), nth(1, db))
        } else {
            None
        }
    } else if xa_sym_members_gen(da).is_none() {
        None
    } else {
        xa_sym_target_accepts_sym_p(db)
    }
}

/// Container element, key and value types, and every type a fresh unification variable absorbs, infer the
/// widened `sym`: a literal's exact symbol type survives only where an annotation asks for it, so
/// `(list 'a 'b)` stays a `(list sym)` and `(map 'a 1 'b 2)` a `(map sym i64)` exactly as before Wave-T12.
pub fn xa_sym_widen_elem(tp: Val) -> Val {
    if al_truthy(&(xa_sym_lit_p(tp))) {
        "sym"
    } else {
        tp
    }
}

/// Node budget of the deep widening walk, bounding the work one container element type can cost; a term past
/// the budget is handed back unchanged from that node down, which only ever keeps the shallow widening.
pub fn xa_sym_wd_lim() -> Val {
    512
}

/// Container constructors whose ARGUMENT positions a literal's inferred element type may widen through: the
/// builtin covariant product and collection shapes only. `fn`, `pid`, `or`, a rigid `("tp" ...)` parameter, a
/// `("uv" ...)` variable, a length-indexed `("vn" ...)` term and every user nominal stay opaque, because
/// widening a contravariant or invariant position would let a value reach a callee that never agreed to take
/// it (a `(fn ('get) i64)` element of a list must not become a `(fn (sym) i64)`).
pub fn xa_sym_wd_ctor_p(c: Val) -> Val {
    xa_str_in(c, "pair", "tuple", "list", "vec", "pvec", "map", "future")
}

/// Tests whether a type term is a parameterized builtin container node (`("g"|"m" ctor (args ...) ...)`) the
/// widening may descend into. Only the argument list is rewritten; the tag, the constructor name and any
/// trailing per-slot literal metadata are copied verbatim, so no name slot can be mistaken for a type.
pub fn xa_sym_wd_cont_node_p(tp: Val) -> Val {
    if pairp(tp) {
        if ((head(tp) == "g") || (head(tp) == "m")) {
            if pairp(tail(tp)) {
                if pairp(tail(tail(tp))) {
                    if al_truthy(&(xa_proper_list_p(tp))) {
                        if stringp(nth(1, tp)) {
                            (if al_truthy(&(xa_sym_wd_ctor_p(nth(1, tp)))) { pairp(nth(2, tp)) } else { None })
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

/// Tests whether a type term is a nullable `("?" T ...)` node, whose inner type is a covariant position.
pub fn xa_sym_wd_opt_node_p(tp: Val) -> Val {
    if pairp(tp) {
        if (head(tp) == "?") {
            (if pairp(tail(tp)) { xa_proper_list_p(tp) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Tests whether a type term is a multi-value `("values" (T ...) ...)` node, whose slots are covariant.
pub fn xa_sym_wd_values_node_p(tp: Val) -> Val {
    if pairp(tp) {
        if (head(tp) == "values") {
            if pairp(tail(tp)) {
                (if al_truthy(&(xa_proper_list_p(tp))) { pairp(nth(1, tp)) } else { None })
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

/// Explicit-stack pre-scan over exactly the nodes the rewriter descends into, so a term that would not change
/// is returned as is instead of being rebuilt.
pub fn xa_sym_wd_has_p(stk: Val, n: Val) -> Val {
    if stk.is_none() {
        None
    } else if (n > xa_sym_wd_lim()) {
        None
    } else {
        let t0 = head(stk);
        let rem = tail(stk);
        if al_truthy(&(xa_sym_lit_p(t0))) {
            true
        } else if al_truthy(&(xa_sym_wd_cont_node_p(t0))) {
            xa_sym_wd_has_p(xa_rev_prepend(nth(2, t0), rem), (n + 1))
        } else if al_truthy(&(xa_sym_wd_opt_node_p(t0))) {
            xa_sym_wd_has_p(cons(nth(1, t0), rem), (n + 1))
        } else if al_truthy(&(xa_sym_wd_values_node_p(t0))) {
            xa_sym_wd_has_p(xa_rev_prepend(nth(1, t0), rem), (n + 1))
        } else {
            xa_sym_wd_has_p(rem, (n + 1))
        }
    }
}

/// Grammar-aware explicit-stack rewriter replacing every singleton symbol descriptor in a covariant container
/// argument with plain `sym`. Frame kind 0 rebuilds a container's argument list, 1 a `("?" ...)` node and 2 a
/// `("values" ...)` node; every other term, including a closed symbol union, is handed back untouched.
pub fn xa_sym_wd_ev(tp: Val, kstk: Val, n: Val) -> Val {
    if (n > xa_sym_wd_lim()) {
        xa_sym_wd_cont(tp, kstk, n)
    } else if al_truthy(&(xa_sym_lit_p(tp))) {
        xa_sym_wd_cont("sym", kstk, (n + 1))
    } else if al_truthy(&(xa_sym_wd_cont_node_p(tp))) {
        let as_ = nth(2, tp);
        xa_sym_wd_ev(head(as_), cons(vec![0, head(tp), nth(1, tp), None, tail(as_), tail(tail(tail(tp)))], kstk), (n + 1))
    } else if al_truthy(&(xa_sym_wd_opt_node_p(tp))) {
        xa_sym_wd_ev(nth(1, tp), cons(vec![1, tail(tail(tp))], kstk), (n + 1))
    } else if al_truthy(&(xa_sym_wd_values_node_p(tp))) {
        let ts = nth(1, tp);
        xa_sym_wd_ev(head(ts), cons(vec![2, None, tail(ts), tail(tail(tp))], kstk), (n + 1))
    } else {
        xa_sym_wd_cont(tp, kstk, (n + 1))
    }
}

/// Continuation step of the deep widening rewriter, filling one slot of the node on top of the frame stack and
/// rebuilding that node once its last slot is done.
pub fn xa_sym_wd_cont(val: Val, kstk: Val, n: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 0) {
            let ndone = cons(val, nth(3, fr));
            let todo = nth(4, fr);
            if pairp(todo) {
                xa_sym_wd_ev(head(todo), cons(vec![0, nth(1, fr), nth(2, fr), ndone, tail(todo), nth(5, fr)], rem), n)
            } else {
                xa_sym_wd_cont(cons(nth(1, fr), cons(nth(2, fr), cons(reverse(ndone), nth(5, fr)))), rem, n)
            }
        } else if (kind == 1) {
            xa_sym_wd_cont(cons("?", cons(val, nth(1, fr))), rem, n)
        } else {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if pairp(todo) {
                xa_sym_wd_ev(head(todo), cons(vec![2, ndone, tail(todo), nth(3, fr)], rem), n)
            } else {
                xa_sym_wd_cont(cons("values", cons(reverse(ndone), nth(3, fr))), rem, n)
            }
        }
    }
}

/// Deep form of `xa-sym-widen-elem` for container element, key and value types: a literal pair, tuple or
/// nested covariant container of quoted symbols infers the same widened `sym` slots it did before Wave-T12, so
/// `(list (cons 'x 'fix) (cons 'y 'total))` stays one `(list (pair sym sym))` instead of splitting into a
/// heterogeneous list. A closed symbol union is an annotation's type, never a literal's, so it is left exact,
/// and so is every contravariant, invariant or opaque position (`xa-sym-wd-ctor-p`).
pub fn xa_sym_widen_deep(tp: Val) -> Val {
    if al_truthy(&(xa_sym_lit_p(tp))) {
        "sym"
    } else if pairp(tp).is_none() {
        tp
    } else if (xa_sym_wd_has_p(vec![tp], 0)).is_none() {
        tp
    } else {
        xa_sym_wd_ev(tp, None, 0)
    }
}

/// Coarse mono-pass symbol compatibility: plain `sym` and a singleton interoperate in BOTH directions, because
/// the legacy pass has no flow-sensitive narrowing; `xa-gtyp-check-mod-lim` applies the one-way rule precisely.
pub fn xa_sym_mono_compat_p(t1: Val, t2: Val) -> Val {
    al_or(
        (if al_truthy(&(xa_sym_lit_p(t1))) { (t2 == "sym") } else { None }),
        || (if (t1 == "sym") { xa_sym_lit_p(t2) } else { None })
    )
}

/// Runtime kind a singleton descriptor behaves as, so predicate narrowing and union partitioning keep
/// treating `'get` as a `sym` (`nil` for every other type code).
pub fn xa_sym_kind(m: Val) -> Val {
    if al_truthy(&(xa_sym_lit_p(m))) {
        "sym"
    } else {
        None
    }
}

/// Tests whether a string already occurs in a plain list of strings.
pub fn xa_sym_str_member_p(s: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(xs) == s) {
        true
    } else {
        xa_sym_str_member_p(s, tail(xs))
    }
}

/// Tests whether every member of a union member list is a singleton symbol type, which is what makes the
/// union closed enough for exhaustive `case` checking.
pub fn xa_sym_all_lit_p(ms: Val) -> Val {
    if ms.is_none() {
        None
    } else if xa_sym_lit_p(head(ms)).is_none() {
        None
    } else if tail(ms).is_none() {
        true
    } else {
        xa_sym_all_lit_p(tail(ms))
    }
}

/// Tests whether a union member list holds the singleton named `nm`.
pub fn xa_sym_name_member_p(nm: Val, ms: Val) -> Val {
    if ms.is_none() {
        None
    } else if (al_truthy(&(xa_sym_lit_p(head(ms)))) && (xa_sym_lit_name(head(ms)) == nm)) {
        true
    } else {
        xa_sym_name_member_p(nm, tail(ms))
    }
}

/// Member list with the singleton named `nm` removed, used by false-branch `(eq x 'nm)` narrowing.
pub fn xa_sym_drop_name(ms: Val, nm: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else if (al_truthy(&(xa_sym_lit_p(head(ms)))) && (xa_sym_lit_name(head(ms)) == nm)) {
        xa_sym_drop_name(tail(ms), nm, acc)
    } else {
        xa_sym_drop_name(tail(ms), nm, cons(head(ms), acc))
    }
}

/// Closed singleton symbol members of a GENERIC-pass type (`"sym:x"` or `("or" (...))`), else `nil`.
pub fn xa_sym_members_gen(tp: Val) -> Val {
    if al_truthy(&(xa_sym_lit_p(tp))) {
        vec![tp]
    } else if (pairp(tp) && (head(tp) == "or") && al_truthy(&(xa_sym_all_lit_p(nth(1, tp))))) {
        nth(1, tp)
    } else {
        None
    }
}

/// Closed singleton symbol members of a MONO-pass type (`"sym:x"`, `(or m ...)`, or narrowed `(or-inf m ...)`), else `nil`.
pub fn xa_sym_members_mono(tp: Val) -> Val {
    if al_truthy(&(xa_sym_lit_p(tp))) {
        vec![tp]
    } else if (pairp(tp) &&
        (al_eq(head(tp), sym("or")) || al_eq(head(tp), sym("or-inf"))) &&
        al_truthy(&(xa_sym_all_lit_p(tail(tp))))) {
        tail(tp)
    } else {
        None
    }
}

/// Tests whether a generic closed-union descriptor carries the `'inf` provenance marker added by branch joins
/// and flow-sensitive narrowing, distinguishing inferred unions from declared annotations.
pub fn xa_sym_or_inf_p(tp: Val) -> Val {
    (pairp(tp) && ((head(tp) == "or") && (!((xa_nth_safe(2, tp)).is_none()))))
}

/// Maximum number of members a joined closed symbol union keeps before widening to plain `sym`, bounding the
/// descriptors a long chain of symbol-returning branches can build.
pub fn xa_sym_join_lim() -> Val {
    24
}

/// Folds one member list into a reversed deduplicated accumulator.
pub fn xa_sym_union_add(ms: Val, acc: Val) -> Val {
    if ms.is_none() {
        acc
    } else if al_truthy(&(xa_sym_str_member_p(head(ms), acc))) {
        xa_sym_union_add(tail(ms), acc)
    } else {
        xa_sym_union_add(tail(ms), cons(head(ms), acc))
    }
}

/// Deduplicated union of two singleton member lists in first-seen order.
pub fn xa_sym_union2(a: Val, b: Val) -> Val {
    reverse(xa_sym_union_add(b, xa_sym_union_add(a, None)))
}

/// Tests whether a generic-pass type is plain `sym` or a closed singleton symbol type or union, the family a
/// symbol branch join stays inside.
pub fn xa_sym_symish_p(tp: Val) -> Val {
    ((tp == "sym") || (!xa_sym_members_gen(tp).is_none()))
}

/// Branch join of two generic-pass singleton symbol types or closed symbol unions: `(if c 'get 'post)` joins
/// to `("or" ("sym:get" "sym:post") 'inf)`, mixing with non-singleton `sym` (or overflowing the union budget)
/// widens cleanly to `sym`, and joining two identical DECLARED closed unions preserves declared provenance.
pub fn xa_sym_join_gen(d1: Val, d2: Val) -> Val {
    if ((d1 == "sym") && al_truthy(&(xa_sym_symish_p(d2)))) {
        "sym"
    } else if ((d2 == "sym") && al_truthy(&(xa_sym_symish_p(d1)))) {
        "sym"
    } else if (al_truthy(&(xa_gtyp_or_p(d1))) &&
        al_truthy(&(xa_gtyp_or_p(d2))) &&
        xa_sym_or_inf_p(d1).is_none() &&
        xa_sym_or_inf_p(d2).is_none() &&
        al_truthy(&(xa_sym_all_lit_p(nth(1, d1)))) &&
        al_truthy(&(xa_sym_all_lit_p(nth(1, d2)))) &&
        al_truthy(&(xa_gtyp_or_set_eq_p(nth(1, d1), nth(1, d2))))) {
        d1
    } else {
        let a = xa_sym_members_gen(d1);
        let b = xa_sym_members_gen(d2);
        if (a.is_none() || b.is_none()) {
            None
        } else {
            let ms = xa_sym_union2(a, b);
            if (xa_list_len(ms) > xa_sym_join_lim()) {
                "sym"
            } else if tail(ms).is_none() {
                head(ms)
            } else {
                vec!["or", ms, sym("inf")]
            }
        }
    }
}

/// Branch-join result for the generic join's union arm: the exact closed symbol union when both sides are
/// symbol types, else the ordinary `(or d1 d2)` descriptor (preserving `subst` for budget diagnostics).
pub fn xa_sym_join_or(d1: Val, d2: Val, subst: Val) -> Val {
    let sj = xa_sym_join_gen(d1, d2);
    if sj.is_none() {
        xa_gtyp_mk_or_in(vec![d1, d2], subst)
    } else {
        sj
    }
}

/// Recognizes `(quote <x>)` written in a type position; the reader parses `'ok` into exactly this shape.
pub fn xa_sym_type_quote_p(typ: Val) -> Val {
    (
        pairp(typ) &&
        (
            symbolp(head(typ)) &&
            (
                (string_downcase(head(typ).to_string()) == "quote") &&
                (pairp(tail(typ)) && tail(tail(typ)).is_none())
            )
        )
    )
}

/// Exact symbol name of a quoted type literal, rejecting every non-symbol quote (`'123`, `'"s"`, `'(a b)`,
/// `'nil`, `'t`) and the EMPTY pipe-quoted symbol `'||` with a `Type error`, because only a non-empty symbol
/// names a singleton symbol type (`alien-verify` and `alien-lean` reject `'||` the same way).
pub fn xa_sym_type_quote_name(typ: Val) -> Val {
    let qv = nth(1, typ);
    if qv.is_none() {
        panic!("{}", "Type error: invalid quoted type 'nil, expected a symbol literal");
    } else if al_eq(qv, true) {
        panic!("{}", "Type error: invalid quoted type 't, expected a symbol literal");
    } else if (symbolp(qv) && (qv.to_string().len() > 0)) {
        qv.to_string()
    } else {
        panic!("{}", concat("Type error: invalid quoted type '", concat(format_sexp(qv), ", expected a symbol literal")));
    }
}

/// Normalizes a quoted symbol type annotation to its canonical `"sym:<name>"` runtime descriptor.
pub fn xa_sym_type_quote_norm(typ: Val) -> Val {
    xa_sym_mk(xa_sym_type_quote_name(typ))
}

/// Singleton symbol names of a union's member list, in source order; every other member is skipped, so a
/// repeat is caught whether or not the union is closed, exactly as `alien-lean` catches it.
pub fn xa_sym_union_lit_names(ms: Val, acc: Val) -> Val {
    if pairp(ms).is_none() {
        reverse(acc)
    } else {
        xa_sym_union_lit_names(tail(ms), if al_truthy(&(xa_sym_type_quote_p(head(ms)))) {
            cons(xa_sym_type_quote_name(head(ms)), acc)
        } else {
            acc
        })
    }
}

/// First name of `names` that already appeared, or nil when they are pairwise distinct.
pub fn xa_sym_first_dup(names: Val, seen: Val) -> Val {
    if names.is_none() {
        None
    } else if (!((xa_sb_has_p(head(names), seen)).is_none())) {
        head(names)
    } else {
        xa_sym_first_dup(tail(names), xa_avl_put(head(names), true, seen))
    }
}

/// Rejects a union that repeats a singleton symbol member. The reader folds symbol case, so `'ok` and `'OK`
/// are one and the same member and `(or 'ok 'OK)` is the same mistake as `(or 'ok 'ok)`: the second arm is
/// unreachable, and `case` exhaustiveness over the union would otherwise count one member twice. The
/// wording matches `alien-verify` and `alien-lean`, so all three tools reject the same source.
pub fn xa_sym_chk_union_dups(ms: Val) -> Val {
    let dup = xa_sym_first_dup(xa_sym_union_lit_names(ms, None), None);
    if dup.is_none() {
        true
    } else {
        panic!("{}", concat("Type error: duplicate member '", concat(dup, concat(" in singleton symbol union ", format_sexp(cons(sym("or"), ms))))));
    }
}

/// Runtime guard predicate of a singleton descriptor: the value must be a symbol AND `eq` to that exact
/// symbol, so a wrong symbol and every non-symbol both trap with `Runtime type error`.
pub fn xa_sym_guard_ast(vsym: Val, nm: Val) -> Val {
    vec![
        sym("and"),
        vec![sym("__xa_b_symbolp"), vsym],
        vec![sym("__xa_b_eq"), vsym, vec![sym("quote"), string_to_symbol(nm)]]
    ]
}

/// Guard predicate for a normalized type code when (and only when) it is a singleton symbol descriptor.
pub fn xa_sym_guard_for(vsym: Val, pt: Val) -> Val {
    if al_truthy(&(xa_sym_lit_p(pt))) {
        xa_sym_guard_ast(vsym, xa_sym_lit_name(pt))
    } else {
        None
    }
}

/// Symbol name of a `(quote <sym>)` VALUE expression, or `nil` for every other expression, so an equality
/// test against a quoted symbol literal can narrow the other operand.
pub fn xa_sym_quote_expr_name(e: Val) -> Val {
    if xa_sym_type_quote_p(e).is_none() {
        None
    } else {
        let qv = nth(1, e);
        if (symbolp(qv) && (!qv.is_none()) && (!(al_eq(qv, true)))) {
            qv.to_string()
        } else {
            None
        }
    }
}

/// Positive `(eq x 'name)` narrowing of a plain `sym` (or still-unknown) local to the singleton it must hold,
/// matching the mono pass (`xa-typ-pred-refine-one`), which narrows an `any` local the same way.
pub fn xa_sym_narrow_wide(cur: Val, nm: Val, truth: Val) -> Val {
    if (al_truthy(&(truth)) && (cur.is_none() || (cur == "sym") || (cur == "__err__"))) {
        cons(true, xa_sym_mk(nm))
    } else {
        None
    }
}

/// Narrowing of a non-nullable type through `(eq x 'nm)`: the true branch keeps the single member and the
/// false branch drops it (`"__err__"` when nothing survives, which marks the branch unreachable). A multi-member
/// narrowed remainder carries the `'inf` provenance marker so a catch-all `case` in that branch stays open.
pub fn xa_sym_narrow_in(cur: Val, nm: Val, truth: Val) -> Val {
    let ms = xa_sym_members_gen(cur);
    if ms.is_none() {
        xa_sym_narrow_wide(cur, nm, truth)
    } else if al_truthy(&(truth)) {
        if al_truthy(&(xa_sym_name_member_p(nm, ms))) {
            cons(true, xa_sym_mk(nm))
        } else {
            cons(true, "__err__")
        }
    } else {
        let rest = xa_sym_drop_name(ms, nm, None);
        if (xa_list_len(rest) == xa_list_len(ms)) {
            None
        } else if rest.is_none() {
            cons(true, "__err__")
        } else if tail(rest).is_none() {
            cons(true, head(rest))
        } else {
            cons(true, vec!["or", rest, sym("inf")])
        }
    }
}

/// Flow-sensitive narrowing of a local's generic type through a symbol equality test, carrying a nullable
/// `(? T)` wrapper into the false branch (the test says nothing about `nil` there).
pub fn xa_sym_narrow_eq(cur: Val, nm: Val, truth: Val) -> Val {
    let isopt = (pairp(cur) && (head(cur) == "?"));
    let inner = (if al_truthy(&(isopt)) { nth(1, cur) } else { cur });
    let r = xa_sym_narrow_in(inner, nm, truth);
    if r.is_none() {
        None
    } else if (al_truthy(&(isopt)) && truth.is_none()) {
        cons(true, xa_gtyp_mk_opt(tail(r)))
    } else {
        r
    }
}

/// Splits an unshadowed 2-argument `eq`/`equal` test into `(local-name . symbol-name)` when exactly one side
/// is a quoted symbol literal and the other an unmutated local variable, else `nil`.
pub fn xa_sym_eq_test_pair(args: Val, mset: Val) -> Val {
    let a = head(args);
    let b = nth(1, args);
    let an = xa_sym_quote_expr_name(a);
    let bn = xa_sym_quote_expr_name(b);
    let v = (if (an.is_none() && (!bn.is_none())) { a } else { (if (bn.is_none() && (!an.is_none())) { b } else { None }) });
    let nm = (if an.is_none() { bn } else { an });
    if (nm.is_none() ||
        v.is_none() ||
        symbolp(v).is_none() ||
        (!((xa_sb_has_p(v.to_string(), mset)).is_none()))) {
        None
    } else {
        cons(v.to_string(), nm)
    }
}

/// Mono-pass fact an unshadowed 2-argument `eq`/`equal` test against a quoted symbol literal proves about an
/// unmutated local: `(local . "sym:<name>")` on its TRUE branch and `(local . (sym-not . <name>))` on its FALSE
/// branch, or `nil` when the test proves nothing.
pub fn xa_sym_mono_eq_fact(hn: Val, args: Val, env: Val, funs: Val, mset: Val, truth: Val) -> Val {
    if (xa_str_in(xa_bi_name(hn), "eq", "equal")).is_none() {
        None
    } else if (xa_bi_alias_p(hn).is_none() &&
        (al_truthy(&(xa_sb_has_p(hn, env))) || al_truthy(&(xa_sb_has_p(hn, funs))))) {
        None
    } else if (pairp(args) && (pairp(tail(args)) && tail(tail(args)).is_none())).is_none() {
        None
    } else {
        let pr = xa_sym_eq_test_pair(args, mset);
        if (pr.is_none() || (xa_sb_has_p(head(pr), env)).is_none()) {
            None
        } else {
            cons(
                head(pr),
                (if al_truthy(&(truth)) { xa_sym_mk(tail(pr)) } else { cons(sym("sym-not"), tail(pr)) })
            )
        }
    }
}

/// Narrowing of a mono-pass local descriptor through a positive singleton equality (`"sym:<name>"`) or negative
/// subtraction (`(sym-not . <name>)`), preserving an outer `(opt ...)` wrapper on the false branch.
pub fn xa_sym_mono_refine(tp: Val, tgt: Val) -> Val {
    let isopt = (pairp(tp) && al_eq(head(tp), sym("opt")));
    let isopt_s = (if stringp(tp) { xa_typ_is_opt_p(tp) } else { None });
    let inner = (if al_truthy(&(isopt)) { tail(tp) } else { (if al_truthy(&(isopt_s)) { xa_typ_opt_inner(tp) } else { tp }) });
    let ms = xa_sym_members_mono(inner);
    if (pairp(tgt) && al_eq(head(tgt), sym("sym-not"))) {
        if ms.is_none() {
            tp
        } else {
            let rest = xa_sym_drop_name(ms, tail(tgt), None);
            if (xa_list_len(rest) == xa_list_len(ms)) {
                tp
            } else if rest.is_none() {
                if (al_truthy(&(isopt)) || al_truthy(&(isopt_s))) {
                    "nil"
                } else {
                    sym("dead")
                }
            } else if tail(rest).is_none() {
                if (al_truthy(&(isopt)) || al_truthy(&(isopt_s))) {
                    concat("opt:", head(rest))
                } else {
                    head(rest)
                }
            } else {
                let u = cons(sym("or-inf"), rest);
                if (al_truthy(&(isopt)) || al_truthy(&(isopt_s))) {
                    cons(sym("opt"), u)
                } else {
                    u
                }
            }
        }
    } else {
        let nm = xa_sym_lit_name(tgt);
        if (!ms.is_none()) {
            if al_truthy(&(xa_sym_name_member_p(nm, ms))) {
                tgt
            } else {
                sym("dead")
            }
        } else if (inner.is_none() || (inner == 0) || (inner == "sym") || (inner == "__err__")) {
            tgt
        } else {
            tp
        }
    }
}

/// Refines the flow environment of one branch of an `(eq x 'name)` / `(equal x 'name)` test, leaving it
/// untouched when the test names no unmutated local or the local's type learns nothing.
pub fn xa_sym_narrow_eq_env(args: Val, env: Val, state: Val, dyn_: Val, truth: Val) -> Val {
    let pr = xa_sym_eq_test_pair(args, state[4]);
    if pr.is_none() {
        env
    } else {
        let hit = xa_avl_get(head(pr), head(env));
        if hit.is_none() {
            env
        } else {
            let r = xa_sym_narrow_eq(xa_gtyp_deref(tail(hit), head(dyn_)), tail(pr), truth);
            if r.is_none() {
                env
            } else {
                xa_gtyp_env_put(head(pr), tail(r), env)
            }
        }
    }
}

/// Surface spelling of a closed singleton symbol scrutinee type for the Wave-T12 `case` diagnostics.
pub fn xa_sym_desc_disp(ms: Val) -> Val {
    if (pairp(ms) && tail(ms).is_none()) {
        xa_sym_disp(head(ms))
    } else {
        concat("(or", concat(xa_sym_disp_join(ms, ""), ")"))
    }
}

/// Appends space-separated surface spellings of every singleton member onto `acc`.
pub fn xa_sym_disp_join(ms: Val, acc: Val) -> Val {
    if ms.is_none() {
        acc
    } else {
        xa_sym_disp_join(tail(ms), concat(acc, concat(" ", xa_sym_disp(head(ms)))))
    }
}

/// Keys a `case` clause head names: a bare atom head is one key, a list head is its key list.
pub fn xa_sym_case_keys(hd: Val) -> Val {
    if pairp(hd) {
        hd
    } else {
        vec![hd]
    }
}

/// Displays one `case` key for the unreachable-arm diagnostic (`'geet` for a symbol, the raw datum else).
pub fn xa_sym_key_disp(k: Val) -> Val {
    if symbolp(k) {
        concat("'", k.to_string())
    } else {
        format_sexp(k)
    }
}

/// Tests whether a `case` clause is the `else`/`t` catch-all arm.
pub fn xa_sym_case_def_p(cl: Val) -> Val {
    if pairp(cl) {
        (if pairp(tail(cl)) { xa_case_is_def_head_p(head(cl)) } else { None })
    } else {
        None
    }
}

/// A `case` key is an UNEVALUATED datum, so a quoted symbol key `'get` compares against the two-element list
/// `(quote get)` and can never match a symbol scrutinee; it is rejected with the spelling the author meant.
pub fn xa_sym_quoted_key_err(k: Val) -> Val {
    let qn = xa_sym_quote_expr_name(k);
    panic!("{}", concat("Type error: quoted case key '", concat(qn, concat(" cannot match symbol scrutinee; write bare key (", concat(qn, ")")))));
}

/// Validates one clause's keys against the scrutinee's closed members, raising `quoted case key`,
/// `duplicate case arm` and `unreachable case arm` with the exact Wave-T12 wording, and returns the
/// extended covered-name list.
pub fn xa_sym_case_keys_scan(ks: Val, ms: Val, covered: Val) -> Val {
    if pairp(ks).is_none() {
        covered
    } else {
        let k = head(ks);
        let nm = (if (symbolp(k) && (!k.is_none()) && (!(al_eq(k, true)))) { k.to_string() } else { None });
        if (nm.is_none() && (!xa_sym_quote_expr_name(k).is_none())) {
            xa_sym_quoted_key_err(k)
        } else if (nm.is_none() || (xa_sym_name_member_p(nm, ms)).is_none()) {
            panic!("{}", concat("Type error: unreachable case arm ", concat(xa_sym_key_disp(k), concat(" not in ", xa_sym_desc_disp(ms)))));
        } else if al_truthy(&(xa_sym_str_member_p(nm, covered))) {
            panic!("{}", concat("Type error: duplicate case arm '", nm));
        } else {
            xa_sym_case_keys_scan(tail(ks), ms, cons(nm, covered))
        }
    }
}

/// Collects one clause's keys WITHOUT raising, used by the inference probe that only needs coverage.
pub fn xa_sym_case_keys_safe(ks: Val, ms: Val, covered: Val) -> Val {
    if pairp(ks).is_none() {
        covered
    } else {
        let k = head(ks);
        let nm = (if (symbolp(k) && (!k.is_none()) && (!(al_eq(k, true)))) { k.to_string() } else { None });
        xa_sym_case_keys_safe(tail(ks), ms, if ((!nm.is_none()) && al_truthy(&(xa_sym_name_member_p(nm, ms)))) {
            cons(nm, covered)
        } else {
            covered
        })
    }
}

/// Open-dispatch key scan of a `case` that HAS a catch-all over an inferred closed type: a key outside the
/// type is dead but legal (a macro-generated dispatch table, or a scrutinee narrowed by `(eq x 'get)`), so only
/// an always-wrong quoted key (`'get`, and the never-symbol `'nil`, `'t`, `'3`) and a repeated symbol key are
/// rejected. Returns the extended seen-name list.
pub fn xa_sym_case_keys_open(ks: Val, ms: Val, covered: Val) -> Val {
    if pairp(ks).is_none() {
        covered
    } else {
        let k = head(ks);
        let nm = (if (symbolp(k) && (!k.is_none()) && (!(al_eq(k, true)))) { k.to_string() } else { None });
        if (nm.is_none() && (!xa_sym_quote_expr_name(k).is_none())) {
            xa_sym_quoted_key_err(k)
        } else if (nm.is_none() && al_truthy(&(xa_sym_type_quote_p(k)))) {
            panic!("{}", concat("Type error: unreachable case arm ", concat(xa_sym_key_disp(k), concat(" not in ", xa_sym_desc_disp(ms)))));
        } else if nm.is_none() {
            xa_sym_case_keys_open(tail(ks), ms, covered)
        } else if al_truthy(&(xa_sym_str_member_p(nm, covered))) {
            panic!("{}", concat("Type error: duplicate case arm '", nm));
        } else {
            xa_sym_case_keys_open(tail(ks), ms, cons(nm, covered))
        }
    }
}

/// Scans every clause of a `case` over a closed singleton symbol scrutinee, returning
/// `(covered-names . has-catch-all)`. `mode` 0 raises every diagnostic, 1 is the non-raising inference probe
/// and 2 the open-dispatch scan (`xa-sym-case-keys-open`, whose seen names are not a coverage set).
pub fn xa_sym_case_scan(cls: Val, ms: Val, covered: Val, hasdef: Val, mode: Val) -> Val {
    if cls.is_none() {
        cons(covered, hasdef)
    } else if pairp(head(cls)).is_none() {
        cons(covered, hasdef)
    } else if al_truthy(&(xa_sym_case_def_p(head(cls)))) {
        xa_sym_case_scan(tail(cls), ms, covered, true, mode)
    } else if pairp(tail(head(cls))).is_none() {
        cons(covered, hasdef)
    } else {
        let ks = xa_sym_case_keys(head(head(cls)));
        xa_sym_case_scan(tail(cls), ms, (if (mode == 1) { xa_sym_case_keys_safe(ks, ms, covered) } else { (if (mode == 2) { xa_sym_case_keys_open(ks, ms, covered) } else { xa_sym_case_keys_scan(ks, ms, covered) }) }), hasdef, mode)
    }
}

/// Tests whether a `case` reaches a `t`/`else` catch-all arm, stopping at the first malformed clause exactly as
/// `xa-sym-case-scan` (and `xa-gtyp-case-has-def-p`) do.
pub fn xa_sym_case_any_def_p(cls: Val) -> Val {
    if pairp(cls).is_none() {
        None
    } else if pairp(head(cls)).is_none() {
        None
    } else if al_truthy(&(xa_sym_case_def_p(head(cls)))) {
        true
    } else if pairp(tail(head(cls))).is_none() {
        None
    } else {
        xa_sym_case_any_def_p(tail(cls))
    }
}

/// First member of the scrutinee's closed union no arm covers, or `nil` when every member is matched.
pub fn xa_sym_case_missing(ms: Val, covered: Val) -> Val {
    if ms.is_none() {
        None
    } else if al_truthy(&(xa_sym_str_member_p(xa_sym_lit_name(head(ms)), covered))) {
        xa_sym_case_missing(tail(ms), covered)
    } else {
        head(ms)
    }
}

/// A literal `(quote ...)` scrutinee keeps the legacy `case` behaviour: its singleton type IS the literal, so
/// every other arm would read as unreachable, which is noise rather than a bug in the program.
pub fn xa_sym_case_scrut_ok_p(scrut: Val) -> Val {
    xa_sym_type_quote_p(scrut).is_none()
}

/// Full Wave-T12 `case` check: raises `duplicate case arm`, `unreachable case arm` and `non-exhaustive case`,
/// and returns `t` when the form leaves no implicit `nil` fallthrough (statically total, or a catch-all). A
/// `case` with a catch-all is an open dispatch: unless `strictdef` says the closed type was declared, its keys
/// get only the open scan, so an inferred type never turns a legal legacy arm into a compile error.
pub fn xa_sym_case_verify(ms: Val, cls: Val, strictdef: Val) -> Val {
    let isopen = (if strictdef.is_none() { xa_sym_case_any_def_p(cls) } else { None });
    let sc = xa_sym_case_scan(cls, ms, None, None, (if al_truthy(&(isopen)) { 2 } else { 0 }));
    let miss = (if al_truthy(&(isopen)) { None } else { xa_sym_case_missing(ms, head(sc)) });
    if miss.is_none() {
        true
    } else if (!tail(sc).is_none()) {
        true
    } else {
        panic!("{}", concat("Type error: non-exhaustive case on ", concat(xa_sym_desc_disp(ms), concat(": missing ", xa_sym_disp(miss)))));
    }
}

/// Non-raising exhaustiveness probe so type INFERENCE keeps the exact join of a statically total `case`
/// (returning `t`) without turning a speculative inference round into a compile error.
pub fn xa_sym_case_exh_p(ms: Val, cls: Val) -> Val {
    let sc = xa_sym_case_scan(cls, ms, None, None, 1);
    ((!tail(sc).is_none()) || (xa_sym_case_missing(ms, head(sc))).is_none())
}

/// Generic-pass entry: verifies a `case` whose scrutinee has a closed singleton symbol type and reports
/// whether the form is total; every other scrutinee keeps the caller's `hasdef`. Declared closed unions of
/// two or more members (`("or" ms)` without `'inf`) keep the unreachable-arm typo check even under a catch-all,
/// while inferred branch joins and narrowed unions (`("or" ms 'inf)`) and lone singletons keep the open scan.
pub fn xa_sym_case_chk_gen(scrut: Val, vt: Val, cls: Val, hasdef: Val) -> Val {
    if xa_sym_case_scrut_ok_p(scrut).is_none() {
        hasdef
    } else {
        let ms = xa_sym_members_gen(vt);
        if ms.is_none() {
            hasdef
        } else {
            al_or(
                xa_sym_case_verify(ms, cls, (pairp(tail(ms)) && xa_sym_or_inf_p(vt).is_none())),
                || hasdef
            )
        }
    }
}

/// Generic-pass inference entry: the non-raising exhaustiveness probe behind the exact `case` join.
pub fn xa_sym_case_exh_gen(scrut: Val, vt: Val, cls: Val, hasdef: Val) -> Val {
    if ((!hasdef.is_none()) || xa_sym_case_scrut_ok_p(scrut).is_none()) {
        hasdef
    } else {
        let ms = xa_sym_members_gen(vt);
        if ms.is_none() {
            hasdef
        } else {
            xa_sym_case_exh_p(ms, cls)
        }
    }
}

/// Expression-position entry of the generic pass. A `case` in value position is reached through
/// `xa-gtyp-eval`, which must raise the same missing / unreachable / quoted-key diagnostics the statement
/// position raises; only a SPECULATIVE inference round (`isinf`, the return-type fixpoint and the bottom
/// probe, which re-run a body and throw the result away) keeps the non-raising probe, so a round that is
/// discarded can never fail a build.
pub fn xa_sym_case_chk_eval(scrut: Val, vt: Val, cls: Val, hasdef: Val, isinf: Val) -> Val {
    if isinf.is_none() {
        xa_sym_case_chk_gen(scrut, vt, cls, hasdef)
    } else {
        xa_sym_case_exh_gen(scrut, vt, cls, hasdef)
    }
}

/// Mono-pass entry: raises the Wave-T12 `case` diagnostics (the legacy pass runs first, so it owns the
/// message) and reports that a statically total `case` leaves no implicit `nil` fallthrough to check. Declared
/// multi-member unions `(or ...)` keep the unreachable-arm check under a catch-all, while false-branch narrowed
/// `(or-inf ...)` unions and lone singletons get the open scan.
pub fn xa_sym_case_exh_mono(scrut: Val, cls: Val, env: Val, state: Val) -> Val {
    if xa_sym_case_scrut_ok_p(scrut).is_none() {
        None
    } else {
        let vt = xa_typ_infer_val(scrut, env, state);
        let ms = xa_sym_members_mono(vt);
        let isinf = (pairp(vt) && al_eq(head(vt), sym("or-inf")));
        if ms.is_none() {
            None
        } else {
            xa_sym_case_verify(ms, cls, (pairp(tail(ms)) && isinf.is_none()))
        }
    }
}

/// Coarse mono-pass compatibility between a length-indexed vector descriptor and another type code: a
/// length-indexed vector interoperates with its own unindexed kind (and `vec` with tuples/structs), while
/// precise length agreement is enforced by the generic checker.
pub fn xa_typ_vecn_compat_p(t1: Val, t2: Val) -> Val {
    let k1 = xa_typ_vecn_kind(t1);
    let k2 = xa_typ_vecn_kind(t2);
    if ((!k1.is_none()) && (!k2.is_none())) {
        (k1 == k2)
    } else if (!k1.is_none()) {
        if (t2 == k1) {
            true
        } else {
            (if (k1 == "vec") { al_or(xa_typ_is_tup_p(t2), || xa_typ_is_struct_p(t2)) } else { None })
        }
    } else {
        if (t1 == k2) {
            true
        } else {
            (if (k2 == "vec") { al_or(xa_typ_is_tup_p(t1), || xa_typ_is_struct_p(t1)) } else { None })
        }
    }
}

/// Tests whether `nil` inhabits some member of a mono union descriptor (`nil`, `bool`, `list`, or a
/// nullable `opt:` member), so `nil` may flow into `(or (list i64) str)` and `(or bool i64)`.
pub fn xa_typ_nil_ok_some_p(ms: Val) -> Val {
    if ms.is_none() {
        None
    } else if ((head(ms) == "nil") ||
        (head(ms) == "bool") ||
        (head(ms) == "list") ||
        al_truthy(&(xa_typ_is_opt_p(head(ms)))) ||
        (pairp(head(ms)) && al_eq(head(head(ms)), sym("opt")))) {
        true
    } else {
        xa_typ_nil_ok_some_p(tail(ms))
    }
}

/// Tests whether actual type `ta` is mono-compatible with some member of an expected union descriptor,
/// keeping the widening direction (`i64` flows into `(or int str)`, `int` does not flow into `(or i64 str)`).
pub fn xa_typ_compat_into_some_p(ms: Val, ta: Val) -> Val {
    if ms.is_none() {
        None
    } else if al_truthy(&(xa_typ_compat_p(ta, head(ms)))) {
        true
    } else {
        xa_typ_compat_into_some_p(tail(ms), ta)
    }
}

/// Tests whether any member of a union descriptor is mono-compatible with `tk`.
pub fn xa_typ_compat_some_p(ms: Val, tk: Val) -> Val {
    if ms.is_none() {
        None
    } else if al_truthy(&(xa_typ_compat_p(head(ms), tk))) {
        true
    } else {
        xa_typ_compat_some_p(tail(ms), tk)
    }
}

/// Exact-integer and numeric widening lattice shared by unification, container element positions and branch
/// joins: `i64 <: int <: num` and `f64 <: num` hold one way only, while signed 62..64-bit integer literals
/// (`"i64b"`) widen to `i64`, `int`, and `num` without matching non-numeric types or nominal newtypes.
pub fn xa_gtyp_num_widen_ok_p(t1: Val, t2: Val) -> Val {
    if (t2 == "num") {
        xa_str_in(t1, "i64", "i64b", "int", "f64", "num")
    } else if (t2 == "int") {
        xa_str_in(t1, "i64", "i64b", "int")
    } else if (t2 == "i64") {
        (t1 == "i64b")
    } else {
        None
    }
}

/// Tests whether a normalized base name is one of the numeric scalars (including signed 64-bit literals `"i64b"`).
pub fn xa_gtyp_num_base_p(s: Val) -> Val {
    xa_str_in(s, "i64", "i64b", "int", "f64", "num")
}

/// Least upper bound of two numeric scalar bases, or `nil` when the pair has no exact-integer/num join (keeping
/// the legacy `i64` vs `f64` join, while joining `"i64"` and `"i64b"` to `"i64"`).
pub fn xa_gtyp_num_join_base(s1: Val, s2: Val) -> Val {
    if (if al_truthy(&(xa_gtyp_num_base_p(s1))) { xa_gtyp_num_base_p(s2) } else { None }).is_none() {
        None
    } else if (al_truthy(&(xa_str_in(s1, "i64", "i64b"))) && al_truthy(&(xa_str_in(s2, "i64", "i64b")))) {
        "i64"
    } else if ((xa_str_in(s1, "int", "num")).is_none() && (xa_str_in(s2, "int", "num")).is_none()) {
        None
    } else if (al_truthy(&(xa_str_in(s1, "i64", "i64b", "int"))) &&
        al_truthy(&(xa_str_in(s2, "i64", "i64b", "int")))) {
        "int"
    } else {
        "num"
    }
}

