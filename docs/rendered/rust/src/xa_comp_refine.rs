// [Alien pure view (rust) | 246 fns, 0 structs | 0 effectful]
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

/// Lowercased print name of a symbol, the spelling every declaration table in the compiler is keyed by.
pub fn xa_ref_low(x: Val) -> Val {
    string_downcase(x.to_string())
}

/// `xa-ref-low` for a candidate binder of any shape: a non-symbol can never match a declaration name.
pub fn xa_ref_low2(x: Val) -> Val {
    if symbolp(x) {
        xa_ref_low(x)
    } else {
        ""
    }
}

/// True when `s` starts with `pfx`, used for the generated `<struct>-with-<field>` updater exemption.
pub fn xa_ref_prefix_p(s: Val, pfx: Val) -> Val {
    (if (s.len() >= pfx.len()) { string_eq_at(s, 0, pfx) } else { None })
}

/// True when `x` can bind a refinement predicate: a plain non-reserved symbol, never a keyword, number,
/// effect token, qualified name or list.
pub fn xa_ref_binder_sym_p(x: Val) -> Val {
    if symbolp(x) {
        if (!x.is_none()) {
            if (!(al_eq(x, true))) {
                {
                    let s = xa_ref_low(x);
                    (
                        (s.len() > 0) &&
                        ((!(al_at(s, 0) == 33)) && ((!(s == "_")) && ((!(s == "nil")) && (string_find(s, "/", 0) < 0))))
                    )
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

/// Binds a refinement predicate's binder to the value it constrains with a `let` instead of renaming the binder
/// inside the predicate. That is capture-avoiding in both directions: a binding inside the predicate that
/// shadows the binder keeps its own meaning, and a predicate that mentions the target name reads the target it
/// always meant, so no rename can turn a predicate into a tautology.
pub fn xa_ref_bind_pred(pred: Val, bsym: Val, to: Val) -> Val {
    if pred.is_none() {
        None
    } else {
        vec![sym("let"), vec![vec![bsym, to]], pred]
    }
}

/// Conjoins an alias predicate with an inline one, dropping either side when it is absent.
pub fn xa_ref_conj(a: Val, b: Val) -> Val {
    if a.is_none() {
        b
    } else if b.is_none() {
        a
    } else {
        vec![sym("and"), a, b]
    }
}

/// True when `hd` heads a type expression rather than a predicate call, so `(map k (vec k))` is never read as a
/// refinement of `map` and `(> p 0)` always is.
pub fn xa_ref_type_head_p(hd: Val, tnames: Val) -> Val {
    if symbolp(hd) {
        {
            let s = xa_ref_low(hd);
            al_or(
                xa_builtin_type_name_p(s),
                || al_or(xa_numeric_type_name_p(s), || (!((xa_sb_has_p(s, tnames)).is_none())))
            )
        }
    } else {
        None
    }
}

/// True when every element of `ps` is a call-shaped predicate form, the locked refinement grammar for the
/// predicates of a refinement spec (several predicates mean their conjunction).
pub fn xa_ref_preds_shape_p(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if pairp(ps).is_none() {
        None
    } else if (pairp(head(ps)) && al_truthy(&(xa_asm_proper_list_p(head(ps)))) && symbolp(head(head(ps)))) {
        xa_ref_preds_shape_p(tail(ps))
    } else {
        None
    }
}

/// Names a type head that takes type arguments or structure, so it can never be the base of a refinement spec;
/// `(map k (vec k))` and `(fn (a) bool)` stay type applications; Wave-T18 borrow heads (`&vec`, `&strbuf` ...) too.
pub fn xa_ref_param_head_p(s: Val) -> Val {
    al_or(
        xa_bor_head_p(s),
        || xa_str_in(
            s,
            "fn",
            "function",
            "values",
            "struct",
            "data",
            "type",
            "module",
            "import",
            "?",
            "tuple",
            "or",
            "opt",
            "map",
            "vec",
            "vector",
            "pvec",
            "list",
            "pair",
            "future",
            "pid",
            "t",
            "nil",
            "_",
            "any",
            "record",
            "!record"
        )
    )
}

/// True when `hd` can be the base of a refinement spec: a symbol naming an atomic type, a 0-arity declared type
/// or another refinement alias, per the locked Wave-T12 refinement grammar (never a compound type expression).
pub fn xa_ref_base_ok_p(hd: Val, tnames: Val) -> Val {
    if symbolp(hd) {
        if (!hd.is_none()) {
            {
                let s = xa_ref_low(hd);
                if (s.len() > 0) {
                    if (!(al_at(s, 0) == 33)) {
                        if xa_ref_param_head_p(s).is_none() {
                            {
                                let ar = xa_sb_get_val(s, tnames);
                                (ar.is_none() || (ar == 0))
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

/// True when the base of a refinement spec provably takes no type arguments: an atomic builtin or numeric
/// type, or a type this unit declares with arity 0. Such a base can never head a type application, so a
/// binder that merely shares a declared type's name (`(type Port (i64 p ...))`, whose own folded name is the
/// binder, or a binder named after a sibling struct) is still a binder, not a type argument.
pub fn xa_ref_base_atomic_p(hd: Val, tnames: Val) -> Val {
    if symbolp(hd) {
        {
            let s = xa_ref_low(hd);
            al_or(
                xa_builtin_type_name_p(s),
                || al_or(xa_numeric_type_name_p(s), || (xa_sb_get_val(s, tnames) == 0))
            )
        }
    } else {
        None
    }
}

/// Classifies a type expression: 2 for a well-formed refinement spec `(Base binder pred ...)`, 1 for an attempt
/// whose binder is unusable (rejected by the caller), 0 for a plain or parameterized type. A generic type parameter
/// of the scope (`tpset`) is no refinement base, exactly as in alien-eval: it names neither an atomic type nor an alias.
pub fn xa_ref_spec_kind(texpr: Val, tnames: Val, tpset: Val) -> Val {
    if (pairp(texpr).is_none() || xa_asm_proper_list_p(texpr).is_none() || (xa_list_len(texpr) < 3)) {
        0
    } else {
        let b = nth(1, texpr);
        let ps = tail(tail(texpr));
        let atomic = xa_ref_base_atomic_p(head(texpr), tnames);
        if (xa_ref_base_ok_p(head(texpr), tnames)).is_none() {
            0
        } else if (!((xa_sb_has_p(xa_ref_low2(head(texpr)), tpset)).is_none())) {
            0
        } else if xa_ref_preds_shape_p(ps).is_none() {
            0
        } else if (!((xa_sb_has_p(xa_ref_low2(b), tpset)).is_none())) {
            0
        } else if (atomic.is_none() && (!((xa_sb_has_p(xa_ref_low2(b), tnames)).is_none()))) {
            0
        } else if (atomic.is_none() && symbolp(b) && al_truthy(&(xa_ref_type_head_p(b, tnames)))) {
            0
        } else if xa_ref_binder_sym_p(b).is_none() {
            1
        } else {
            2
        }
    }
}

/// Rejects a refinement spec whose binder is not a plain variable symbol, keeping a malformed alias or field
/// from silently compiling as an unconstrained type.
pub fn xa_ref_chk_spec(kind: Val, texpr: Val, ctx: Val) -> Val {
    if (kind == 1) {
        panic!("{}", concat("Type error: refinement binder must be a variable symbol in ", concat(ctx, concat(": ", format_sexp(texpr)))));
    } else {
        true
    }
}

/// Collects every declared struct, ADT and type-alias name of the unit with its arity, the vocabulary that keeps
/// a refinement spec apart from a parameterized type application.
pub fn xa_ref_collect_tnames(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            pairp(tail(f)) &&
            al_truthy(&(xa_str_in(xa_ref_low(head(f)), "type", "struct", "defstruct", "data")))) {
            let h = xa_parse_type_hdr(nth(1, f), "Type error");
            xa_ref_collect_tnames(tail(forms), xa_avl_put(nth(0, h), nth(1, h), acc))
        } else {
            xa_ref_collect_tnames(tail(forms), acc)
        }
    }
}

/// Type parameters of a `(type (Name a) ...)` header as a lookup set, so a generic alias body never reads its own
/// parameter as a refinement binder.
pub fn xa_ref_hdr_tpset(hdr: Val) -> Val {
    xa_str_list_to_avl(nth(2, xa_parse_type_hdr(hdr, "Type error")), None)
}

/// Node budget of the free-variable scan of an alias predicate; a predicate past the budget is accepted, so
/// the check never turns a pathological but legal predicate into a compile error.
pub fn xa_ref_fv_lim() -> Val {
    2048
}

/// Binding and clause special forms the free-variable scan models exactly: their binders extend the scope and only
/// their expression positions are scanned (a `case` key and a `match` pattern are data, never references).
pub fn xa_ref_fv_binder_head_p(s: Val) -> Val {
    xa_str_in(
        s,
        "let",
        "let*",
        "lambda",
        "par-let",
        "bind",
        "mv-let",
        "if-some",
        "when-some",
        "if-match",
        "when-match",
        "case",
        "match",
        "recv-match",
        "cond"
    )
}

/// Heads whose sub-expression the free-variable scan skips: `quote` and a vector literal, whose data are not
/// expressions at all (a `quasiquote` template is data too, but its holes are code: `xa-ref-qq-code`). Every other form,
/// a binding form the scan does not model included, has all of its arguments scanned as expressions, so an unmodelled
/// binder fails closed as a free name instead of hiding a real free variable (a skipped `case` or `match` arm let
/// `(case p ((0) t) (t (= p y)))` read the use site's `y`).
pub fn xa_ref_fv_opaque_head_p(s: Val) -> Val {
    xa_str_in(s, "quote", "__xa_vec_lit")
}

/// True for a well-formed `(quasiquote T)` form, the one shape the expander lowers as a template.
pub fn xa_ref_qq_form_p(x: Val) -> Val {
    (
        pairp(x) &&
        ((xa_ref_low2(head(x)) == "quasiquote") && (pairp(tail(x)) && tail(tail(x)).is_none()))
    )
}

/// True for a well-formed `,` or `,@` hole, `(unquote E)` or `(unquote-splicing E)`, of a quasiquote template.
pub fn xa_ref_qq_hole_p(x: Val) -> Val {
    if pairp(x) {
        if al_truthy(&(xa_str_in(xa_ref_low2(head(x)), "unquote", "unquote-splicing"))) {
            (pairp(tail(x)) && tail(tail(x)).is_none())
        } else {
            None
        }
    } else {
        None
    }
}

/// The code of a `(quasiquote T)` form: the operands of its depth-0 `,` / `,@` holes, found with the nesting depth the
/// expander tracks (`xa-chk-push-qq-unq-raw`), or nil for a malformed form. Every other part of `T` is data, never a
/// reference, a call or a `lambda`: scanning `` `(a b) `` as code read the literal `b` as a free variable.
pub fn xa_ref_qq_code(x: Val) -> Val {
    if al_truthy(&(xa_ref_qq_form_p(x))) {
        xa_chk_push_qq_unq_raw(vec![cons(nth(1, x), 0)], None)
    } else {
        None
    }
}

/// Names that are values in their own right rather than references: `t`, `nil`, a keyword, an effect token.
pub fn xa_ref_fv_literal_sym_p(x: Val) -> Val {
    if x.is_none() {
        true
    } else {
        if al_eq(x, true) {
            true
        } else {
            {
                let s = xa_ref_low(x);
                (
                    (s == "t") ||
                    (
                        (s == "nil") ||
                        ((s == "_") || ((s.len() > 0) && ((al_at(s, 0) == 58) || (al_at(s, 0) == 33))))
                    )
                )
            }
        }
    }
}

/// Name bound by one `let` binding or `lambda` parameter entry (`x`, `(x e)`, `((x T) e)`, `(x T pred)`).
pub fn xa_ref_fv_bnd_name(b: Val) -> Val {
    if symbolp(b) {
        b
    } else if pairp(b).is_none() {
        None
    } else if symbolp(head(b)) {
        head(b)
    } else if (pairp(head(b)) && symbolp(head(head(b)))) {
        head(head(b))
    } else {
        None
    }
}

/// Adds every name a binding or parameter list introduces to the scope set.
pub fn xa_ref_fv_add_names(bs: Val, sc: Val) -> Val {
    if pairp(bs).is_none() {
        sc
    } else {
        let nm = xa_ref_fv_bnd_name(head(bs));
        xa_ref_fv_add_names(tail(bs), (if symbolp(nm) { xa_avl_put(xa_ref_low(nm), true, sc) } else { sc }))
    }
}

/// Pushes every initializer expression of a `let` binding list onto the scan worklist under scope `sc`.
pub fn xa_ref_fv_push_inits(bs: Val, sc: Val, stk: Val) -> Val {
    if pairp(bs).is_none() {
        stk
    } else {
        let b = head(bs);
        xa_ref_fv_push_inits(tail(bs), sc, (if (pairp(b) && pairp(tail(b))) { cons(cons(nth(1, b), sc), stk) } else { stk }))
    }
}

/// Pushes every initializer of a `let*` binding list under the scope in effect AT that binding: the names
/// earlier bindings introduce and no later one. Extending the scope with all of them upfront would let a
/// later binding back-shadow a free name in an earlier initializer, so `(let* ((a y) (y 1)) (= p a))` read
/// the use site's `y` while the scan called it bound.
pub fn xa_ref_fv_push_inits_seq(bs: Val, sc: Val, stk: Val) -> Val {
    if pairp(bs).is_none() {
        stk
    } else {
        let b = head(bs);
        let nm = xa_ref_fv_bnd_name(b);
        let nstk = (if (pairp(b) && pairp(tail(b))) { cons(cons(nth(1, b), sc), stk) } else { stk });
        xa_ref_fv_push_inits_seq(tail(bs), (if symbolp(nm) { xa_avl_put(xa_ref_low(nm), true, sc) } else { sc }), nstk)
    }
}

/// Body forms of a `lambda`, skipping the parameter list and an optional `-> RetType` annotation, whose two
/// tokens are types rather than expressions.
pub fn xa_ref_fv_lam_body(e: Val) -> Val {
    let rest = tail(tail(e));
    if (pairp(rest) && symbolp(head(rest)) && (xa_ref_low(head(rest)) == "->")) {
        tail(tail(rest))
    } else {
        rest
    }
}

/// Worklist scan of an alias predicate rejecting any free value name: only the alias binder, a name bound
/// inside the predicate and a call head (a function name) may appear. A refined alias is expanded at every
/// use site, so a free name would silently capture whatever the use site happens to bind under that name
/// (`(type EqY (i64 p (= p y)))` used on `(def f ((x EqY) (y i64)) ...)` would read the caller's `y`). Returns
/// the set `hs` extended with every free call head; a nil `ctx` only collects heads and rejects nothing, and a `t`
/// `ctx` collects every free value name too (`xa-ref-free-refs`). `tn` is the unit's declared type names plus its
/// ADT variants under `__data_var:`.
pub fn xa_ref_fv_scan(stk: Val, bsym: Val, ctx: Val, hs: Val, tn: Val, n: Val) -> Val {
    if stk.is_none() {
        hs
    } else if (n > xa_ref_fv_lim()) {
        hs
    } else {
        let it = head(stk);
        let e = head(it);
        let sc = tail(it);
        let rem = tail(stk);
        if al_truthy(&(xa_ref_fv_literal_sym_p(e))) {
            xa_ref_fv_scan(rem, bsym, ctx, hs, tn, (n + 1))
        } else if (symbolp(e) &&
            (ctx.is_none() ||
                (xa_ref_low(e) == xa_ref_low(bsym)) ||
                (!((xa_sb_has_p(xa_ref_low(e), sc)).is_none())))) {
            xa_ref_fv_scan(rem, bsym, ctx, hs, tn, (n + 1))
        } else if (symbolp(e) && al_eq(ctx, true)) {
            xa_ref_fv_scan(rem, bsym, ctx, xa_avl_put(xa_ref_low(e), true, hs), tn, (n + 1))
        } else if symbolp(e) {
            panic!("{}", concat("Type error: refinement predicate in ", concat(ctx, concat(" references free variable ", concat(e.to_string(), concat("; only the binder ", concat(bsym.to_string(), " and function names may appear")))))));
        } else if pairp(e).is_none() {
            xa_ref_fv_scan(rem, bsym, ctx, hs, tn, (n + 1))
        } else if xa_asm_proper_list_p(e).is_none() {
            xa_ref_fv_scan(rem, bsym, ctx, hs, tn, (n + 1))
        } else if symbolp(head(e)).is_none() {
            xa_ref_fv_scan(xa_nt_gref_push_pol(e, sc, rem), bsym, ctx, hs, tn, (n + 1))
        } else if al_truthy(&(xa_ref_fv_opaque_head_p(xa_ref_low(head(e))))) {
            xa_ref_fv_scan(rem, bsym, ctx, hs, tn, (n + 1))
        } else if (xa_ref_low(head(e)) == "quasiquote") {
            xa_ref_fv_scan(xa_nt_gref_push_pol(xa_ref_qq_code(e), sc, rem), bsym, ctx, hs, tn, (n + 1))
        } else if al_truthy(&(xa_ref_fv_binder_head_p(xa_ref_low(head(e))))) {
            xa_ref_fv_scan(xa_ref_fv_push_binder(e, sc, tn, rem), bsym, ctx, hs, tn, (n + 1))
        } else {
            xa_ref_fv_scan(xa_nt_gref_push_pol(tail(e), sc, rem), bsym, ctx, xa_ref_fv_add_head(head(e), bsym, sc, hs), tn, (n + 1))
        }
    }
}

/// Records call head `h` in the head set unless it names the binder, a name bound inside the predicate or a core
/// special form, which no local binding can shadow (`(let ((or f)) (or a b))` still means the special form).
pub fn xa_ref_fv_add_head(h: Val, bsym: Val, sc: Val, hs: Val) -> Val {
    let s = xa_ref_low(h);
    if ((s == xa_ref_low(bsym)) ||
        (!((xa_sb_has_p(s, sc)).is_none())) ||
        al_truthy(&(xa_chk_shape_special_p(s)))) {
        hs
    } else {
        xa_avl_put(s, true, hs)
    }
}

/// Pushes the expression positions of one modelled binding or clause form under the scopes its binders open, the
/// inline refinement spec of a typed `let` / `let*` / `par-let` binder or `bind` / `mv-let` variable included: the
/// lambda pass checks each where its binder is bound, so a free `y` in `(let (((a (i64 q (= q y))) p)) a)` read the use
/// site's `y` (`xa-ref-fv-push-bnd-specs`).
pub fn xa_ref_fv_push_binder(e: Val, sc: Val, tn: Val, rem: Val) -> Val {
    let hs = xa_ref_low(head(e));
    let bs = xa_nth_safe(1, e);
    let nsc = xa_ref_fv_add_names(bs, sc);
    if (hs == "lambda") {
        xa_ref_fv_push_lam_refs(e, nsc, tn, xa_nt_gref_push_pol(xa_ref_fv_lam_body(e), nsc, rem))
    } else if ((hs == "let") || (hs == "par-let")) {
        xa_ref_fv_push_bnd_specs(bs, sc, None, tn, xa_ref_fv_push_inits(bs, sc, xa_nt_gref_push_pol(tail(tail(e)), nsc, rem)))
    } else if (hs == "let*") {
        xa_ref_fv_push_bnd_specs(bs, sc, true, tn, xa_ref_fv_push_inits_seq(bs, sc, xa_nt_gref_push_pol(tail(tail(e)), nsc, rem)))
    } else if ((hs == "if-some") || (hs == "when-some")) {
        let sbs = (if (pairp(bs) && symbolp(head(bs))) { vec![bs] } else { bs });
        let snsc = xa_ref_fv_add_names(sbs, sc);
        let rest = tail(tail(e));
        let then_es = (if (hs == "if-some") { (if pairp(rest) { vec![head(rest)] } else { None }) } else { rest });
        let else_es = (if ((hs == "if-some") && pairp(rest)) { tail(rest) } else { None });
        xa_ref_fv_push_bnd_specs(sbs, sc, true, tn, xa_ref_fv_push_inits_seq(sbs, sc, xa_nt_gref_push_pol(then_es, snsc, xa_nt_gref_push_pol(else_es, sc, rem))))
    } else if ((hs == "if-match") || (hs == "when-match")) {
        let pat = xa_nth_safe(1, e);
        let scrut = xa_nth_safe(2, e);
        let rest = xa_ref_tail(3, e);
        let psc = xa_ref_clause_binds(pat, tn, sc);
        let then_es = (if (hs == "if-match") { (if pairp(rest) { vec![head(rest)] } else { None }) } else { rest });
        let else_es = (if ((hs == "if-match") && pairp(rest)) { tail(rest) } else { None });
        xa_ref_fv_push_pat_code(pat, sc, tn, cons(cons(scrut, sc), xa_nt_gref_push_pol(then_es, psc, xa_nt_gref_push_pol(else_es, sc, rem))))
    } else if ((hs == "bind") || (hs == "mv-let")) {
        xa_ref_fv_push_var_specs(bs, nsc, tn, cons(cons(xa_nth_safe(2, e), sc), xa_nt_gref_push_pol(tail(tail(tail(e))), nsc, rem)))
    } else if (hs == "cond") {
        xa_ref_fv_push_clauses(tail(e), sc, 0, tn, rem)
    } else if (hs == "case") {
        cons(cons(bs, sc), xa_ref_fv_push_clauses(tail(tail(e)), sc, 1, tn, rem))
    } else if (hs == "recv-match") {
        xa_ref_fv_push_clauses(tail(e), sc, 2, tn, rem)
    } else {
        cons(cons(bs, sc), xa_ref_fv_push_clauses(tail(tail(e)), sc, 2, tn, rem))
    }
}

/// Pushes the inline refinements of a `lambda` nested in an alias predicate: the `(x T pred)` slot of a parameter and
/// every predicate of an inline spec `(Base b pred ...)` on a parameter or on the `->` return, and the predicate of a
/// two-element `(Alias pred)` return (`xa-ref-fv-push-lam-ret`). The lambda pass lowers each into an always-on check run
/// inside the lambda, so each is scanned like its body, a spec binder in scope on top of the lambda's own parameters (a
/// free `y` in `(lambda ((a i64 (= a y))) ...)` read the use site's `y`).
pub fn xa_ref_fv_push_lam_refs(e: Val, nsc: Val, tn: Val, stk: Val) -> Val {
    let sig = xa_split_defun_sig(tail(tail(e)));
    xa_ref_fv_push_param_refs(xa_nth_safe(1, e), nsc, tn, if al_truthy(&(nth(0, sig))) {
        xa_ref_fv_push_lam_ret(nth(1, sig), nsc, tn, stk)
    } else {
        stk
    })
}

/// Pushes the code of a nested `lambda`'s `->` return: the predicate of a two-element `(T pred)` return over a 0-arity
/// declared type or a compound type (a refined container or an inline spec), which the always-on return guard checks
/// with `result` bound (`xa-ref-lam-ret-pred`), under `sc` plus `result`, with the head's own spec; any other return goes
/// through `xa-ref-fv-push-spec`. Read only as a spec, `-> (Port (= result y))` inside a record alias's field spec left
/// `y` unscanned, so every `--check-contracts` tier read the caller's `y`.
pub fn xa_ref_fv_push_lam_ret(rawret: Val, sc: Val, tn: Val, stk: Val) -> Val {
    if (pairp(rawret) &&
        al_truthy(&(xa_asm_proper_list_p(rawret))) &&
        (xa_list_len(rawret) == 2) &&
        (pairp(head(rawret)) ||
            (symbolp(head(rawret)) &&
                (!head(rawret).is_none()) &&
                (xa_sb_get_val(xa_ref_low(head(rawret)), tn) == 0))) &&
        al_truthy(&(xa_ref_ret_pred_form_p(nth(1, rawret), tn, None)))) {
        xa_ref_fv_push_spec(head(rawret), sc, tn, cons(cons(nth(1, rawret), xa_avl_put("result", true, sc)), stk))
    } else {
        xa_ref_fv_push_spec(rawret, sc, tn, stk)
    }
}

/// Pushes the predicates of a refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper as the
/// desugaring reads it (`xa-ref-type-pred`), under the scope extended with its binder, and those of every field spec
/// of an inline record (`xa-ref-rec-leaves`) or element and key spec of a container (`xa-ref-ctr-elems`), which the
/// record or element check runs under the same scope; any other annotation pushes nothing. Stopping at `(? ...)` hid a
/// lambda parameter `(a (? (i64 q (= q y))))` from the scan, and stopping at a record hid
/// `(let (((r (record (:k (i64 q (= q y))))) p)) t)`.
pub fn xa_ref_fv_push_spec(texpr: Val, sc: Val, tn: Val, stk: Val) -> Val {
    let u = head(xa_ref_unwrap_opt(texpr, 0));
    if (xa_ref_spec_kind(u, tn, None) == 2) {
        xa_nt_gref_push_pol(tail(tail(u)), xa_avl_put(xa_ref_low(nth(1, u)), true, sc), stk)
    } else if al_truthy(&(xa_rec_type_p(u))) {
        xa_ref_fv_push_leaves(xa_ref_rec_leaves(vec![u], None), sc, tn, stk)
    } else if (!((xa_ref_ctr_elems(u, tn)).is_none())) {
        xa_ref_fv_push_leaves(xa_ref_ctr_elems(u, tn), sc, tn, stk)
    } else {
        stk
    }
}

/// The key and element types of a container annotation `xa-ref-ctr-parts` splits, a nil key type left out, or nil for
/// any other type: the types whose specs an element check runs.
pub fn xa_ref_ctr_elems(u: Val, tn: Val) -> Val {
    let parts = xa_ref_ctr_parts(u, tn);
    if parts.is_none() {
        None
    } else if (nth(1, parts)).is_none() {
        vec![nth(2, parts)]
    } else {
        vec![nth(1, parts), nth(2, parts)]
    }
}

/// `xa-ref-fv-push-spec` over the field types of a record (`xa-ref-rec-leaves`), none of them a record.
pub fn xa_ref_fv_push_leaves(ts: Val, sc: Val, tn: Val, stk: Val) -> Val {
    if ts.is_none() {
        stk
    } else {
        xa_ref_fv_push_leaves(tail(ts), sc, tn, xa_ref_fv_push_spec(head(ts), sc, tn, stk))
    }
}

/// Field types of the inline records on a worklist, each read through its nullable `(? ...)` wrappers: every `(:k T)` /
/// `(:k :opt T)` field type that is no record itself, a nested record contributing its own fields instead. The record
/// desugaring checks each of them under the scope of the record's own check (`xa-rec-refine-fields`); an `&open` row
/// holds no type, and a record alias is named, not walked, as `xa-ref-alias-part` reads an alias name.
pub fn xa_ref_rec_leaves(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let u = head(xa_ref_unwrap_opt(head(stk), 0));
        if al_truthy(&(xa_rec_type_p(u))) {
            xa_ref_rec_leaves(xa_rec_ref_scan_items(tail(u), tail(stk)), acc)
        } else {
            xa_ref_rec_leaves(tail(stk), cons(u, acc))
        }
    }
}

/// Pushes the inline spec predicates of each typed binding `((name T) init)` of a `let` / `par-let` (`seq` nil) or
/// `let*` (`seq` t) binding list under the scope its check sees (`xa-ref-rw-let-bnds`, `xa-ref-fold-letstar`): the outer
/// scope and the binder itself, plus every earlier binder of a `let*`.
pub fn xa_ref_fv_push_bnd_specs(bs: Val, sc: Val, seq: Val, tn: Val, stk: Val) -> Val {
    if pairp(bs).is_none() {
        stk
    } else {
        let bsc = xa_ref_fv_add_names(vec![head(bs)], sc);
        xa_ref_fv_push_bnd_specs(tail(bs), (if al_truthy(&(seq)) { bsc } else { sc }), seq, tn, if al_truthy(&(xa_ref_typed_bnd_p(head(bs)))) {
            xa_ref_fv_push_spec(nth(1, head(head(bs))), bsc, tn, stk)
        } else {
            stk
        })
    }
}

/// Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `sc`, which binds
/// every variable, as the checks at the head of the body see them (`xa-ref-rw-bind-vars`).
pub fn xa_ref_fv_push_var_specs(vs: Val, sc: Val, tn: Val, stk: Val) -> Val {
    if pairp(vs).is_none() {
        stk
    } else if al_truthy(&(xa_ref_typed_var_p(head(vs)))) {
        xa_ref_fv_push_var_specs(tail(vs), sc, tn, xa_ref_fv_push_spec(nth(1, head(vs)), sc, tn, stk))
    } else {
        xa_ref_fv_push_var_specs(tail(vs), sc, tn, stk)
    }
}

/// Pushes the inline refinements of every `lambda` parameter: the third slot of `(x T pred)` and the predicates of an
/// inline spec in the type slot.
pub fn xa_ref_fv_push_param_refs(ps: Val, sc: Val, tn: Val, stk: Val) -> Val {
    if pairp(ps).is_none() {
        stk
    } else if (pairp(head(ps)) && pairp(tail(head(ps)))) {
        let p = head(ps);
        let s1 = xa_ref_fv_push_spec(nth(1, p), sc, tn, stk);
        xa_ref_fv_push_param_refs(tail(ps), sc, tn, (if pairp(tail(tail(p))) { cons(cons(nth(2, p), sc), s1) } else { s1 }))
    } else {
        xa_ref_fv_push_param_refs(tail(ps), sc, tn, stk)
    }
}

/// Pushes code inside pattern slots (`("D" expr)` defaults and `("T" texpr)` type specs) under outer scope `sc`.
pub fn xa_ref_fv_push_pat_slots(slots: Val, sc: Val, tn: Val, stk: Val) -> Val {
    if slots.is_none() {
        stk
    } else {
        let s = head(slots);
        xa_ref_fv_push_pat_slots(tail(slots), sc, tn, (if (head(s) == "D") { cons(cons(nth(1, s), sc), stk) } else { (if (head(s) == "T") { xa_ref_fv_push_spec(nth(1, s), sc, tn, stk) } else { stk }) }))
    }
}

/// Pushes record default expressions and inline type-pattern specs of `pat` under outer scope `sc`.
pub fn xa_ref_fv_push_pat_code(pat: Val, sc: Val, tn: Val, stk: Val) -> Val {
    if xa_mpat_pslots_p(pat).is_none() {
        stk
    } else {
        xa_ref_fv_push_pat_slots(xa_mpat_pslots(pat), sc, tn, stk)
    }
}

/// Pushes the binder sub-patterns (and punned key binders) of a `(record ...)` pattern onto `stk`, skipping
/// `&open`, keyword keys, `:opt` markers, and default expressions.
pub fn xa_ref_fv_push_rec_items(its: Val, stk: Val) -> Val {
    if pairp(its).is_none() {
        stk
    } else {
        let it = head(its);
        if (pairp(it).is_none() || xa_asm_proper_list_p(it).is_none()) {
            xa_ref_fv_push_rec_items(tail(its), stk)
        } else {
            let n = xa_list_len(it);
            if ((n == 1) && al_truthy(&(xa_rec_kw_name(head(it))))) {
                let kw = xa_rec_kw_name(head(it));
                xa_ref_fv_push_rec_items(tail(its), cons(
                    string_to_symbol((&kw[1..kw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
                    stk
                ))
            } else if (n == 2) {
                xa_ref_fv_push_rec_items(tail(its), cons(nth(1, it), stk))
            } else if ((n == 3) || (n == 4)) {
                xa_ref_fv_push_rec_items(tail(its), cons(nth(2, it), stk))
            } else {
                xa_ref_fv_push_rec_items(tail(its), stk)
            }
        }
    }
}

/// Pushes the expression positions of `cond` (mode 0: test and body), `case` (1: body only, the keys are datums) and
/// `match` / `recv-match` (2: pattern default/spec code under `sc`, plus guard and body under the scope extended with
/// the variables the clause pattern binds; an `(:after ms)` clause binds nothing) clauses.
pub fn xa_ref_fv_push_clauses(cls: Val, sc: Val, mode: Val, tn: Val, stk: Val) -> Val {
    if pairp(cls).is_none() {
        stk
    } else if pairp(head(cls)).is_none() {
        xa_ref_fv_push_clauses(tail(cls), sc, mode, tn, cons(cons(head(cls), sc), stk))
    } else if (mode == 0) {
        xa_ref_fv_push_clauses(tail(cls), sc, mode, tn, xa_nt_gref_push_pol(
            (if al_truthy(&(xa_case_is_def_head_p(head(head(cls))))) { tail(head(cls)) } else { head(cls) }),
            sc,
            stk
        ))
    } else if (mode == 1) {
        xa_ref_fv_push_clauses(tail(cls), sc, mode, tn, xa_nt_gref_push_pol(tail(head(cls)), sc, stk))
    } else if al_truthy(&(xa_ref_recv_after_p(head(head(cls))))) {
        xa_ref_fv_push_clauses(tail(cls), sc, mode, tn, xa_nt_gref_push_pol(tail(head(head(cls))), sc, xa_nt_gref_push_pol(tail(head(cls)), sc, stk)))
    } else {
        xa_ref_fv_push_clauses(tail(cls), sc, mode, tn, xa_ref_fv_push_pat_code(head(head(cls)), sc, tn, xa_nt_gref_push_pol(tail(head(cls)), xa_ref_clause_binds(head(head(cls)), tn, sc), stk)))
    }
}

/// True for the `(:after ms)` head of a `recv-match` timeout clause, which matches no message and binds nothing.
pub fn xa_ref_recv_after_p(c0: Val) -> Val {
    (pairp(c0) && (symbolp(head(c0)) && (xa_ref_low2(head(c0)) == ":after")))
}

/// Scope a `match` / `recv-match` clause guard and body see: `sc` plus the variables the clause pattern binds, and
/// nothing more for the bare catch-all `else` (`xa-mac-norm-top-else`).
pub fn xa_ref_clause_binds(pat: Val, tn: Val, sc: Val) -> Val {
    if (symbolp(pat) && (xa_ref_low2(pat) == "else")) {
        sc
    } else {
        xa_ref_fv_pat_names(vec![pat], tn, sc)
    }
}

/// Adds the variables a `match` pattern binds to the scope set, modelling `xa-mac-pat-flat-vars-loop`: a quoted or
/// vector-literal datum binds nothing, `record` binds only its field sub-patterns and puns (never keys or defaults),
/// `(: pat T)` binds only `pat` (never `T`), other list patterns bind in their arguments, and a bare symbol binds
/// unless it is `_`, `t`, `nil`, a keyword, a qualified name or an ADT variant.
pub fn xa_ref_fv_pat_names(stk: Val, tn: Val, sc: Val) -> Val {
    if stk.is_none() {
        sc
    } else if pairp(head(stk)) {
        let p = head(stk);
        let hn = (if symbolp(head(p)) { xa_ref_low(head(p)) } else { "" });
        if ((hn == "") || al_truthy(&(xa_str_in(hn, "quote", "__xa_vec_lit")))) {
            xa_ref_fv_pat_names(tail(stk), tn, sc)
        } else if (hn == "record") {
            xa_ref_fv_pat_names(xa_ref_fv_push_rec_items(tail(p), tail(stk)), tn, sc)
        } else if ((hn == ":") && al_truthy(&(xa_asm_proper_list_p(p))) && (xa_list_len(p) == 3)) {
            xa_ref_fv_pat_names(cons(nth(1, p), tail(stk)), tn, sc)
        } else {
            xa_ref_fv_pat_names(xa_tgx_push_elems(tail(p), tail(stk)), tn, sc)
        }
    } else if al_truthy(&(xa_ref_pat_var_p(head(stk), tn))) {
        xa_ref_fv_pat_names(tail(stk), tn, xa_avl_put(xa_ref_low(head(stk)), true, sc))
    } else {
        xa_ref_fv_pat_names(tail(stk), tn, sc)
    }
}

/// True when a bare pattern symbol binds a variable: not `_`, `t` or `nil`, not a keyword, no qualified constructor
/// name, and no variant of the unit's `data` declarations (`tn` carries those under `__data_var:`, as the macro table does).
pub fn xa_ref_pat_var_p(x: Val, tn: Val) -> Val {
    if symbolp(x) {
        if (!x.is_none()) {
            if (!(al_eq(x, true))) {
                {
                    let s = xa_ref_low(x);
                    (
                        (!(al_truthy(&(xa_str_in(s, "_", "t", "nil"))))) &&
                        (
                            ((s.len() == 0) || (!(al_at(s, 0) == 58))) &&
                            ((string_find(s, "/", 0) < 0) && (xa_sb_has_p(concat("__data_var:", s), tn)).is_none())
                        )
                    )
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

/// Runs the free-variable check over every predicate of one refined alias.
pub fn xa_ref_fv_chk_preds(ps: Val, bsym: Val, ctx: Val, tn: Val) -> Val {
    if pairp(ps).is_none() {
        true
    } else {
        let _r = xa_ref_fv_scan(vec![cons(head(ps), None)], bsym, ctx, None, tn, 0);
        xa_ref_fv_chk_preds(tail(ps), bsym, ctx, tn)
    }
}

/// Runs the free-variable check over every refinement spec among the field types `ts` of a record alias
/// (`xa-ref-rec-leaves`), each spec's predicates against its own binder, under the alias's type parameters `tps`.
pub fn xa_ref_fv_chk_rec(ts: Val, ctx: Val, tn: Val, tps: Val) -> Val {
    if ts.is_none() {
        true
    } else if (xa_ref_spec_kind(head(ts), tn, tps) == 2) {
        let _r = xa_ref_fv_chk_preds(tail(tail(head(ts))), nth(1, head(ts)), ctx, tn);
        xa_ref_fv_chk_rec(tail(ts), ctx, tn, tps)
    } else {
        xa_ref_fv_chk_rec(tail(ts), ctx, tn, tps)
    }
}

/// Adds the name of every ADT variant the unit's `data` declarations introduce under `__data_var:<name>`, the key
/// the macro table uses, so the free-variable scan tells a nullary constructor pattern from a pattern variable.
pub fn xa_ref_collect_vars(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        xa_ref_collect_vars(tail(forms), if (pairp(f) && symbolp(head(f)) && (xa_ref_low2(head(f)) == "data") && pairp(tail(f))) {
            xa_ref_put_vars(tail(tail(f)), acc)
        } else {
            acc
        })
    }
}

/// Records each variant name of one `data` declaration, bare (`Non`) or with fields (`(Som v)`).
pub fn xa_ref_put_vars(vs: Val, acc: Val) -> Val {
    if pairp(vs).is_none() {
        acc
    } else if (symbolp(head(vs)) && (!head(vs).is_none())) {
        xa_ref_put_vars(tail(vs), xa_avl_put(concat("__data_var:", xa_ref_low(head(vs))), true, acc))
    } else if (pairp(head(vs)) && symbolp(head(head(vs))) && (!head(head(vs)).is_none())) {
        xa_ref_put_vars(tail(vs), xa_avl_put(concat("__data_var:", xa_ref_low(head(head(vs)))), true, acc))
    } else {
        xa_ref_put_vars(tail(vs), acc)
    }
}

/// Collects the unit's refined `(type Name (Base b pred ...))` aliases into `(table plain-table order)`:
/// each refined alias records `(binder preds base)` and each plain `(type A B)` records its target, so a plain
/// alias of a refined one inherits the refinement. A generic `(type (W a) ...)` alias is left out: its applications
/// `(W i64)` never carry a refinement (alien-eval agrees), and its own target `(type (W E) E)` names its parameter,
/// so recording it read `-> (W i64)` as a two-element `(Alias pred)` return and `(W E)` as the alias `E`. A record
/// alias `(type E (record ...))`, generic or not, is expanded at every use site too, so its field specs take the same
/// free-variable check (`xa-ref-fv-chk-rec`): `(:k (i64 q (= q y)))` read the caller's `y`.
pub fn xa_ref_collect_refs(forms: Val, tnames: Val, tab: Val, plains: Val, order: Val) -> Val {
    if forms.is_none() {
        vec![tab, plains, reverse(order)]
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (xa_ref_low(head(f)) == "type") &&
            al_truthy(&(xa_asm_proper_list_p(f))) &&
            (xa_list_len(f) == 3)) {
            let hdr = nth(1, f);
            let nm = nth(0, xa_parse_type_hdr(hdr, "Type error"));
            let tgt = nth(2, f);
            let tps = xa_ref_hdr_tpset(hdr);
            let kind = xa_ref_spec_kind(tgt, tnames, tps);
            let _chk = xa_ref_chk_spec(kind, tgt, concat("type ", nm));
            let _rfv = if xa_rec_type_p(tgt).is_none() {
                true
            } else {
                xa_ref_fv_chk_rec(xa_ref_rec_leaves(vec![tgt], None), concat("type ", nm), tnames, tps)
            };
            if (!tps.is_none()) {
                xa_ref_collect_refs(tail(forms), tnames, tab, plains, order)
            } else if (kind == 2) {
                if (!((xa_sb_has_p(nm, tab)).is_none())) {
                    panic!("{}", concat("Type error: duplicate type alias ", nm));
                } else {
                    let _fv = xa_ref_fv_chk_preds(tail(tail(tgt)), nth(1, tgt), concat("type ", nm), tnames);
                    xa_ref_collect_refs(tail(forms), tnames, xa_avl_put(nm, vec![nth(1, tgt), tail(tail(tgt)), head(tgt)], tab), plains, cons(nm, order))
                }
            } else if (symbolp(tgt) && (!tgt.is_none())) {
                xa_ref_collect_refs(tail(forms), tnames, tab, xa_avl_put(nm, tgt, plains), cons(nm, order))
            } else {
                xa_ref_collect_refs(tail(forms), tnames, tab, plains, order)
            }
        } else {
            xa_ref_collect_refs(tail(forms), tnames, tab, plains, order)
        }
    }
}

/// Walks an alias chain from `nm`, collecting each level as `(binder . predicates)` from the innermost base
/// outward; a plain alias is followed through, a chain ending at a foreign refined alias (the `" ?foreign"` table of
/// `tab`) takes its serialized levels first, and a repeated name is a cycle and fails closed.
pub fn xa_ref_chain_loop(nm: Val, tab: Val, plains: Val, seen: Val, acc: Val) -> Val {
    if (!((xa_sb_has_p(nm, seen)).is_none())) {
        panic!("{}", concat("Type error: cyclic refined type alias ", nm));
    } else {
        let ent = xa_sb_get_val(nm, tab);
        let pl = xa_sb_get_val(nm, plains);
        if (!ent.is_none()) {
            xa_ref_chain_loop(xa_ref_low(nth(2, ent)), tab, plains, xa_avl_put(nm, true, seen), cons(cons(nth(0, ent), nth(1, ent)), acc))
        } else if (!pl.is_none()) {
            xa_ref_chain_loop(xa_ref_low(pl), tab, plains, xa_avl_put(nm, true, seen), acc)
        } else {
            xa_append_fast(xa_sb_get_val(nm, xa_sb_get_val(" ?foreign", tab)), acc)
        }
    }
}

/// Resolves one alias to its base-first list of `(binder . predicates)` levels, so a chained alias such as
/// `(type PrivPort (Port p (<= p 1023)))` carries `Port`'s range ahead of its own bound.
pub fn xa_ref_resolve_one(nm: Val, tab: Val, plains: Val) -> Val {
    xa_ref_chain_loop(nm, tab, plains, None, None)
}

/// Builds the resolved refinement table keyed by alias name; a plain alias of a refined one resolves to the
/// same levels, so `(type MyPort Port)` keeps `Port`'s predicate.
pub fn xa_ref_resolve_all(names: Val, tab: Val, plains: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        xa_ref_resolve_all(tail(names), tab, plains, xa_avl_put(head(names), xa_ref_resolve_one(head(names), tab, plains), acc))
    }
}

/// Conjoins the predicates of one chain level under a `let` binding its own binder to `to`.
pub fn xa_ref_level_pred(lv: Val, to: Val) -> Val {
    xa_ref_bind_pred(xa_vecn_conj_list(tail(lv)), head(lv), to)
}

/// Folds every chain level of a resolved alias into one predicate over `to`.
pub fn xa_ref_levels_pred(lvs: Val, to: Val, acc: Val) -> Val {
    if lvs.is_none() {
        acc
    } else {
        xa_ref_levels_pred(tail(lvs), to, xa_ref_conj(acc, xa_ref_level_pred(head(lvs), to)))
    }
}

/// Predicate of refined alias `nm` over the value `to`, or nil when `nm` carries no refinement.
pub fn xa_ref_alias_pred(nm: Val, to: Val, rtab: Val) -> Val {
    let lvs = xa_sb_get_val(nm, rtab);
    if lvs.is_none() {
        None
    } else {
        xa_ref_levels_pred(lvs, to, None)
    }
}

/// `xa-ref-alias-pred` for a type name read where the generic type parameters `tpset` are in scope: a parameter that
/// shares a refined alias's spelling (`(def (id E) ((x E)) -> E x)` beside `(type E (i64 p (even-p p)))`) names the
/// parameter, never the alias, so it contributes no predicate.
pub fn xa_ref_alias_pred_tp(nm: Val, to: Val, rtab: Val, tpset: Val) -> Val {
    if (!((xa_sb_has_p(nm, tpset)).is_none())) {
        None
    } else {
        xa_ref_alias_pred(nm, to, rtab)
    }
}

/// Free call heads of an expanded predicate: the function names its calls reach from the declaration site.
pub fn xa_ref_hy_heads(pred: Val, tn: Val) -> Val {
    xa_ref_fv_scan(vec![cons(pred, None)], None, None, None, tn, 0)
}

/// Free names of an expression: every function it calls and every value name it reads without binding it itself, a
/// function passed by value (`(funcall even-p y)`, `(apply1 even-p y)`) included. A binding at the site the expression
/// runs in captures any of them, not only a call head.
pub fn xa_ref_free_refs(e: Val, tn: Val) -> Val {
    xa_ref_fv_scan(vec![cons(e, None)], None, true, None, tn, 0)
}

/// Alias-contributed predicate of a binder or return type over `to`: exactly the part `xa-ref-type-pred`,
/// `xa-ref-rw-ret` and `xa-ref-lam-ret-pred` expand from a refined alias declared elsewhere, namely a refined alias
/// name, the refined alias base of an inline spec, the inner type of a nullable `(? T)`, that of every field type of an
/// inline record (`xa-ref-alias-parts`), that of every element and key type of a container annotation, every element
/// check of a container alias (`xa-ref-ctr-alias-part`), or (`ret`) the type heading a two-element `(T pred)` return
/// with a predicate-shaped `pred` (`xa-ref-ret-pred-form-p`). A type parameter of `tpset` and any other compound type
/// expand nothing; an inline predicate is written at its own use site and may mean that site's locals on purpose.
/// Skipping records let `(r (record (:port Even)))` beside a parameter `even-p` waive `Even` on an odd port, and skipping
/// containers let `(v (vec Even))` waive it on every element.
pub fn xa_ref_alias_part(rawt: Val, to: Val, rtab: Val, tn: Val, tpset: Val, ret: Val) -> Val {
    let uw = xa_ref_unwrap_opt(rawt, 0);
    let rt = xa_ref_recal_tgt(rawt, xa_ref_ratab(rtab, tn), tpset);
    if (tail(uw) > 0) {
        xa_ref_alias_part(head(uw), to, rtab, tn, tpset, None)
    } else if ((!rt.is_none()) && xa_rec_type_p(rawt).is_none()) {
        xa_ref_alias_parts_decl(xa_ref_rec_leaves(vec![rt], None), to, rtab, tn, None, 0)
    } else if (symbolp(rawt) && (!rawt.is_none())) {
        al_or(
            xa_ref_alias_pred_tp(xa_ref_low(rawt), to, rtab, tpset),
            || xa_ref_ctr_alias_part(rawt, to, rtab, tn, tpset)
        )
    } else if pairp(rawt).is_none() {
        None
    } else if al_truthy(&(xa_rec_type_p(rawt))) {
        xa_ref_alias_parts(xa_ref_rec_leaves(vec![rawt], None), to, rtab, tn, tpset, None)
    } else if (!((xa_ref_ctr_elems(rawt, tn)).is_none())) {
        xa_ref_alias_parts(xa_ref_ctr_elems(rawt, tn), xa_ref_el_var(), rtab, tn, tpset, None)
    } else if (symbolp(head(rawt)) && (!head(rawt).is_none()) && (xa_ref_spec_kind(rawt, tn, tpset) == 2)) {
        xa_ref_alias_pred_tp(xa_ref_low(head(rawt)), to, rtab, tpset)
    } else if (al_truthy(&(ret)) &&
        al_truthy(&(xa_asm_proper_list_p(rawt))) &&
        (xa_list_len(rawt) == 2) &&
        al_truthy(&(xa_ref_ret_pred_form_p(nth(1, rawt), tn, tpset)))) {
        xa_ref_alias_part(head(rawt), to, rtab, tn, tpset, None)
    } else {
        None
    }
}

/// Alias-contributed predicates of a record alias's field types, read in its declaration's scope: an inline spec the
/// declaration wrote contributes its own predicates too (the alias's use site did not write them), through nested
/// records and container key and element types (bounded worklist).
pub fn xa_ref_alias_parts_decl(ts: Val, to: Val, rtab: Val, tn: Val, acc: Val, n: Val) -> Val {
    if (ts.is_none() || (n > 512)) {
        acc
    } else {
        let u = head(xa_ref_unwrap_opt(head(ts), 0));
        let els = (if pairp(u) { xa_ref_ctr_elems(u, tn) } else { None });
        if (!els.is_none()) {
            xa_ref_alias_parts_decl(xa_append_fast(els, tail(ts)), to, rtab, tn, acc, (n + 1))
        } else if al_truthy(&(xa_rec_type_p(u))) {
            xa_ref_alias_parts_decl(xa_append_fast(xa_ref_rec_leaves(vec![u], None), tail(ts)), to, rtab, tn, acc, (n + 1))
        } else {
            let own = (if (xa_ref_spec_kind(u, tn, None) == 2) { cons(sym("and"), tail(tail(u))) } else { None });
            xa_ref_alias_parts_decl(tail(ts), to, rtab, tn, xa_ref_conj(xa_ref_conj(acc, own), xa_ref_alias_part(u, to, rtab, tn, None, None)), (n + 1))
        }
    }
}

/// Record a record alias `rawt` (plain `Cfg` or applied `(Cfg i64)`) names in `ratab` (`xa-rec-refine-target`), or nil
/// when its head is a generic type parameter of `tpset`, which shadows an alias of the same spelling.
pub fn xa_ref_recal_tgt(rawt: Val, ratab: Val, tpset: Val) -> Val {
    let h = (if (symbolp(rawt) && (!rawt.is_none())) { rawt } else { (if (pairp(rawt) && symbolp(head(rawt)) && (!head(rawt).is_none()) && xa_rec_type_p(rawt).is_none()) { head(rawt) } else { None }) });
    if ((!h.is_none()) && (!((xa_sb_has_p(xa_ref_low(h), tpset)).is_none()))) {
        None
    } else {
        xa_rec_refine_target(rawt, ratab)
    }
}

/// The record alias table the desugaring passes along in the refined-alias table or the type-name set.
pub fn xa_ref_ratab(rtab: Val, tn: Val) -> Val {
    let a = xa_sb_get_val(" ?recalias", rtab);
    if a.is_none() {
        xa_sb_get_val(" ?recalias", tn)
    } else {
        a
    }
}

/// Alias-contributed predicate of a container alias name, every element and key check of its declared target, inline
/// element specs included: the declaration is expanded at the use site (`xa-ref-ctr-alias-pred`). nil for a type
/// parameter of `tpset` or any other name.
pub fn xa_ref_ctr_alias_part(rawt: Val, to: Val, rtab: Val, tn: Val, tpset: Val) -> Val {
    if (!((xa_sb_has_p(xa_ref_low(rawt), tpset)).is_none())) {
        None
    } else {
        tail(xa_ref_ctr_alias_pred(rawt, to, rtab, tn, tpset, concat("type ", xa_ref_low(rawt))))
    }
}

/// Conjoined `xa-ref-alias-part` of the field types of an inline record (`xa-ref-rec-leaves`) or of a container's key and
/// element types (a nil key type contributes nothing).
pub fn xa_ref_alias_parts(ts: Val, to: Val, rtab: Val, tn: Val, tpset: Val, acc: Val) -> Val {
    if ts.is_none() {
        acc
    } else {
        xa_ref_alias_parts(tail(ts), to, rtab, tn, tpset, xa_ref_conj(acc, xa_ref_alias_part(head(ts), to, rtab, tn, tpset, None)))
    }
}

/// Rejects an expansion site where a local binding shares the name of a function the alias predicate calls: the
/// synthesized contract or always-on `lambda` guard would call that local instead (a `len` parameter or enclosing
/// `let` turned `(> (len s) 0)` into a call of an integer, and a local `even-p` lambda waived the check outright).
pub fn xa_ref_hy_chk(pred: Val, locals: Val, ctx: Val, tn: Val) -> Val {
    if (pred.is_none() || locals.is_none()) {
        true
    } else {
        let hit = xa_vecn_roles_clash(xa_avl_keys_stk(vec![xa_ref_hy_heads(pred, tn)], None), locals);
        if hit.is_none() {
            true
        } else {
            panic!("{}", concat("Type error: refinement predicate expanded in ", concat(ctx, concat(" calls ", concat(hit, ", which a local binding of the same name shadows there; rename that local")))));
        }
    }
}

/// Hygiene of every refined-alias binder of a parameter or field list against the local set.
pub fn xa_ref_hy_chk_binders(ps: Val, locals: Val, rtab: Val, tn: Val, tpset: Val, ctx: Val) -> Val {
    if pairp(ps).is_none() {
        true
    } else if (pairp(head(ps)) &&
        pairp(tail(head(ps))) &&
        symbolp(head(head(ps))) &&
        (!head(head(ps)).is_none())) {
        if al_truthy(&(xa_ref_hy_chk(xa_ref_alias_part(nth(1, head(ps)), head(head(ps)), rtab, tn, tpset, None), locals, ctx, tn))) {
            xa_ref_hy_chk_binders(tail(ps), locals, rtab, tn, tpset, ctx)
        } else {
            None
        }
    } else {
        xa_ref_hy_chk_binders(tail(ps), locals, rtab, tn, tpset, ctx)
    }
}

/// Hygiene of a definition's refinements: parameter predicates against the parameter names its synthesized
/// `requires` sees, the return predicate against those plus `result`, which its `ensures` binds (a helper named
/// `result` was captured by the return value, waiving the check or trapping "Not callable" on valid data).
pub fn xa_ref_hy_chk_def(ps: Val, sig: Val, rtab: Val, tn: Val, tpset: Val, ctx: Val) -> Val {
    let locals = xa_ref_fv_add_names(ps, None);
    if al_truthy(&(xa_ref_hy_chk_binders(ps, locals, rtab, tn, tpset, ctx))) {
        if (nth(0, sig)).is_none() {
            true
        } else {
            xa_ref_hy_chk_ret(nth(1, sig), xa_avl_put("result", true, locals), rtab, tn, tpset, ctx)
        }
    } else {
        None
    }
}

/// Hygiene of a `->` return refinement under `locals`, the names its `ensures` sees: one return type, or every slot of a
/// multi-value `(values T0 T1 ...)` return (`xa-ref-rw-values-slots` checks slot `k` over `result` / `__xa_cr<k>`).
pub fn xa_ref_hy_chk_ret(rawret: Val, locals: Val, rtab: Val, tn: Val, tpset: Val, ctx: Val) -> Val {
    if al_truthy(&(xa_ref_values_ret_p(rawret))) {
        xa_ref_hy_chk_binders(xa_ref_slot_specs(tail(rawret), 0, None), locals, rtab, tn, tpset, ctx)
    } else {
        xa_ref_hy_chk(xa_ref_alias_part(rawret, sym("result"), rtab, tn, tpset, true), locals, ctx, tn)
    }
}

/// The slots of a `(values T0 T1 ...)` return as `(name T)` specs over the names their `ensures` binds.
pub fn xa_ref_slot_specs(slots: Val, idx: Val, acc: Val) -> Val {
    if pairp(slots).is_none() {
        reverse(acc)
    } else {
        xa_ref_slot_specs(tail(slots), (idx + 1), cons(
            vec![
                (if (idx == 0) { sym("result") } else { string_to_symbol(concat("__xa_cr", idx.to_string())) }),
                head(slots)
            ],
            acc
        ))
    }
}

/// Hygiene of a `struct` or ADT variant's refined-alias fields: the generated constructor's `requires` sees every
/// field name, and the generated accessor's `ensures` binds `result`.
pub fn xa_ref_hy_chk_fields(fs: Val, rtab: Val, tn: Val, tpset: Val, ctx: Val) -> Val {
    xa_ref_hy_chk_binders(fs, xa_avl_put("result", true, xa_ref_fv_add_names(fs, None)), rtab, tn, tpset, ctx)
}

/// Hygiene of every refined `lambda` of one top-level form, each checked against the binders that actually enclose
/// it plus its own parameters: the locals its always-on guards run under. The form is in declaration position.
pub fn xa_ref_hy_chk_form(f: Val, rtab: Val, tn: Val) -> Val {
    xa_ref_hy_walk(xa_ref_hy_push_decl(f, cons(None, None), tn, None), rtab, tn)
}

/// Explicit-stack walk of the code of a top-level form over `(node . (locals . tps))` items: `locals` are the value
/// binders in scope at the node and `tps` the generic type parameters, so every `lambda` reached is checked under its
/// own sets. Every node is an expression: only `xa-ref-hy-push-decl` reads a declaration head. Quoted data and vector
/// literals are skipped and a `quasiquote` template contributes only its holes' code (`xa-ref-qq-code`): a `lambda`
/// written as data in `` `(lambda ((x Even)) ...) `` was checked as code and falsely rejected beside a local `even-p`. A
/// flat set of every binder anywhere in the form rejected a lambda for a `len` bound only in a sibling `let` or another
/// `impl` method.
pub fn xa_ref_hy_walk(stk: Val, rtab: Val, tn: Val) -> Val {
    if stk.is_none() {
        true
    } else if pairp(head(head(stk))).is_none() {
        xa_ref_hy_walk(tail(stk), rtab, tn)
    } else {
        let x = head(head(stk));
        let hs = xa_ref_low2(head(x));
        let env = tail(head(stk));
        if al_truthy(&(xa_str_in(hs, "quote", "__xa_vec_lit"))) {
            xa_ref_hy_walk(tail(stk), rtab, tn)
        } else if (hs == "quasiquote") {
            xa_ref_hy_walk(xa_air_l_cw_tself_seq_all(xa_ref_qq_code(x), env, tail(stk)), rtab, tn)
        } else {
            let _l = xa_ref_hy_chk_node(x, hs, env, rtab, tn);
            xa_ref_hy_walk(xa_ref_hy_push(x, hs, env, tn, tail(stk)), rtab, tn)
        }
    }
}

/// The hygiene checks one walked node owes under its scope `env`: a refined `lambda`'s guards under its binders, and the
/// contract assertion of each refined typed `let` / `let*` / `par-let` / `bind` / `mv-let` binder under the binders in
/// scope where `xa-ref-lam-fix` places it. A function parameter named `even-p` was called by an `Even` binder's check.
/// Under generic type parameters each such binder's and `lambda`'s types take `xa-ref-tp-chk-node` first.
pub fn xa_ref_hy_chk_node(x: Val, hs: Val, env: Val, rtab: Val, tn: Val) -> Val {
    let _tp = (if tail(env).is_none() { true } else { xa_ref_tp_chk_node(x, hs, tail(env), rtab, tn) });
    if ((hs == "lambda") && al_truthy(&(xa_ref_lam_form_p(x)))) {
        xa_ref_hy_chk_lam(x, xa_ref_fv_add_names(xa_nth_safe(1, x), head(env)), rtab, tn, tail(env))
    } else if al_truthy(&(xa_str_in(hs, "let", "par-let"))) {
        xa_ref_hy_chk_let_bnds(xa_nth_safe(1, x), hs, head(env), rtab, tn, tail(env))
    } else if (hs == "let*") {
        xa_ref_hy_chk_seq_bnds(xa_nth_safe(1, x), head(env), rtab, tn, tail(env))
    } else if al_truthy(&(xa_str_in(hs, "if-some", "when-some"))) {
        let bs = xa_nth_safe(1, x);
        if (pairp(bs) && pairp(head(bs))) {
            xa_ref_hy_chk_seq_bnds(bs, head(env), rtab, tn, tail(env))
        } else {
            true
        }
    } else if al_truthy(&(xa_str_in(hs, "bind", "mv-let"))) {
        xa_ref_hy_chk_vars(xa_nth_safe(1, x), hs, xa_ref_fv_add_names(xa_nth_safe(1, x), head(env)), rtab, tn, tail(env))
    } else {
        true
    }
}

/// Rejects a typed binder or `lambda` signature whose refinement spec binds a name of the generic type parameters `tps`,
/// with the arity diagnostic of the type application the compiler reads it as (`xa-ref-spec-kind`): a `lambda`'s
/// parameter and return types (the head of a two-element `(T pred)` return) and each typed `let` / `let*` / `par-let`
/// / `if-some` / `when-some` binder and `bind` / `mv-let` variable. alien-eval's declaration walk makes the same check
/// (`xae-t12-sc-chk-node`), and inside a generic record alias's field spec nothing else did until a use expanded it.
pub fn xa_ref_tp_chk_node(x: Val, hs: Val, tps: Val, rtab: Val, tn: Val) -> Val {
    if ((hs == "lambda") && al_truthy(&(xa_ref_lam_form_p(x)))) {
        let sig = xa_split_defun_sig(tail(tail(x)));
        if al_truthy(&(xa_ref_tp_chk_specs(xa_nth_safe(1, x), tps, rtab, tn))) {
            if (nth(0, sig)).is_none() {
                true
            } else {
                xa_ref_tp_chk_type(xa_ref_tp_ret_head(nth(1, sig), tn, tps), tps, rtab, tn)
            }
        } else {
            None
        }
    } else if al_truthy(&(xa_str_in(hs, "let", "let*", "par-let"))) {
        xa_ref_tp_chk_bnds(xa_nth_safe(1, x), tps, rtab, tn)
    } else if al_truthy(&(xa_str_in(hs, "if-some", "when-some"))) {
        let bs = xa_nth_safe(1, x);
        if (pairp(bs) && pairp(head(bs))) {
            xa_ref_tp_chk_bnds(bs, tps, rtab, tn)
        } else {
            true
        }
    } else if al_truthy(&(xa_str_in(hs, "bind", "mv-let"))) {
        xa_ref_tp_chk_specs(xa_nth_safe(1, x), tps, rtab, tn)
    } else {
        true
    }
}

/// The type a `lambda` return refines: the head of a two-element `(T pred)` return with a predicate-shaped `pred`, else
/// the return itself.
pub fn xa_ref_tp_ret_head(rawret: Val, tn: Val, tps: Val) -> Val {
    if (pairp(rawret) &&
        al_truthy(&(xa_asm_proper_list_p(rawret))) &&
        (xa_list_len(rawret) == 2) &&
        al_truthy(&(xa_ref_ret_pred_form_p(nth(1, rawret), tn, tps)))) {
        head(rawret)
    } else {
        rawret
    }
}

/// `xa-ref-tp-chk-type` over the type of every `(name T ...)` entry of a parameter or variable list.
pub fn xa_ref_tp_chk_specs(ps: Val, tps: Val, rtab: Val, tn: Val) -> Val {
    if pairp(ps).is_none() {
        true
    } else if (pairp(head(ps)) && pairp(tail(head(ps)))) {
        if al_truthy(&(xa_ref_tp_chk_type(nth(1, head(ps)), tps, rtab, tn))) {
            xa_ref_tp_chk_specs(tail(ps), tps, rtab, tn)
        } else {
            None
        }
    } else {
        xa_ref_tp_chk_specs(tail(ps), tps, rtab, tn)
    }
}

/// `xa-ref-tp-chk-type` over the type of every typed binding `((name T) init)` of a `let` binding list.
pub fn xa_ref_tp_chk_bnds(bs: Val, tps: Val, rtab: Val, tn: Val) -> Val {
    if pairp(bs).is_none() {
        true
    } else if al_truthy(&(xa_ref_typed_bnd_p(head(bs)))) {
        if al_truthy(&(xa_ref_tp_chk_type(nth(1, head(head(bs))), tps, rtab, tn))) {
            xa_ref_tp_chk_bnds(tail(bs), tps, rtab, tn)
        } else {
            None
        }
    } else {
        xa_ref_tp_chk_bnds(tail(bs), tps, rtab, tn)
    }
}

/// Rejects a type annotation, read through `(? ...)` and the field types of an inline record, that spells a refinement
/// spec `(Base b pred ...)` over a non-parameter base whose binder `b` is in `tps`: "Type error: Type [alias] <base>
/// expects 0 type arguments, got <n>", as the type checks reject it in a generic definition.
pub fn xa_ref_tp_chk_type(texpr: Val, tps: Val, rtab: Val, tn: Val) -> Val {
    let u = head(xa_ref_unwrap_opt(texpr, 0));
    if al_truthy(&(xa_rec_type_p(u))) {
        xa_ref_tp_chk_leaves(xa_ref_rec_leaves(vec![u], None), tps, rtab, tn)
    } else if (!((xa_ref_ctr_elems(u, tn)).is_none())) {
        xa_ref_tp_chk_leaves(xa_ref_ctr_elems(u, tn), tps, rtab, tn)
    } else if (pairp(u) &&
        al_truthy(&(xa_asm_proper_list_p(u))) &&
        (xa_list_len(u) >= 3) &&
        al_truthy(&(xa_ref_base_ok_p(head(u), tn))) &&
        al_truthy(&(xa_ref_base_atomic_p(head(u), tn))) &&
        (xa_sb_has_p(xa_ref_low2(head(u)), tps)).is_none() &&
        al_truthy(&(xa_ref_preds_shape_p(tail(tail(u))))) &&
        symbolp(nth(1, u)) &&
        (!((nth(1, u)).is_none())) &&
        (!((xa_sb_has_p(xa_ref_low(nth(1, u)), tps)).is_none()))) {
        let b = xa_ref_low(head(u));
        panic!("{}", concat("Type error: Type ", concat(if (al_truthy(&(xa_sb_has_p(b, rtab))) ||
        al_truthy(&(xa_sb_has_p(b, xa_sb_get_val(" ?recalias", rtab))))) {
    "alias "
} else {
    ""
}, concat(b, concat(" expects 0 type arguments, got ", (xa_list_len(u) - 1).to_string())))));
    } else {
        true
    }
}

/// `xa-ref-tp-chk-type` over the field types of a record (`xa-ref-rec-leaves`), none of them a record.
pub fn xa_ref_tp_chk_leaves(ts: Val, tps: Val, rtab: Val, tn: Val) -> Val {
    if ts.is_none() {
        true
    } else {
        if al_truthy(&(xa_ref_tp_chk_type(head(ts), tps, rtab, tn))) {
            xa_ref_tp_chk_leaves(tail(ts), tps, rtab, tn)
        } else {
            None
        }
    }
}

/// True for a typed binding `((name T) init)`, the shape whose refinement `xa-ref-rw-let-bnds` checks.
pub fn xa_ref_typed_bnd_p(b: Val) -> Val {
    if pairp(b) {
        if al_truthy(&(xa_asm_proper_list_p(b))) {
            (if (xa_list_len(b) == 2) { xa_ref_typed_var_p(head(b)) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// True for a typed binder `(name T)` of a `let` binding or a `bind` / `mv-let` variable list.
pub fn xa_ref_typed_var_p(v: Val) -> Val {
    if pairp(v) {
        if al_truthy(&(xa_asm_proper_list_p(v))) {
            ((xa_list_len(v) == 2) && (symbolp(head(v)) && (!head(v).is_none())))
        } else {
            None
        }
    } else {
        None
    }
}

/// Hygiene of one typed binder `(name T)` of form `hs`: its alias-contributed predicate against `locals`.
pub fn xa_ref_hy_chk_bnd(v: Val, hs: Val, locals: Val, rtab: Val, tn: Val, tps: Val) -> Val {
    xa_ref_hy_chk(xa_ref_alias_part(nth(1, v), head(v), rtab, tn, tps, None), locals, concat(hs, concat(" binder ", head(v).to_string())), tn)
}

/// Hygiene of a parallel `let` / `par-let`: each refined binding is checked inside its own initializer
/// (`xa-ref-rw-let-bnds`), where the outer scope `locals` and the binder itself are bound and no sibling is.
pub fn xa_ref_hy_chk_let_bnds(bs: Val, hs: Val, locals: Val, rtab: Val, tn: Val, tps: Val) -> Val {
    if pairp(bs).is_none() {
        true
    } else if al_truthy(&(xa_ref_typed_bnd_p(head(bs)))) {
        if al_truthy(&(xa_ref_hy_chk_bnd(head(head(bs)), hs, xa_avl_put(xa_ref_low(head(head(head(bs)))), true, locals), rtab, tn, tps))) {
            xa_ref_hy_chk_let_bnds(tail(bs), hs, locals, rtab, tn, tps)
        } else {
            None
        }
    } else {
        xa_ref_hy_chk_let_bnds(tail(bs), hs, locals, rtab, tn, tps)
    }
}

/// Hygiene of a `let*`: each refined binding is checked right after it binds (`xa-ref-fold-letstar`), under the outer
/// scope, every earlier binder and itself.
pub fn xa_ref_hy_chk_seq_bnds(bs: Val, locals: Val, rtab: Val, tn: Val, tps: Val) -> Val {
    if pairp(bs).is_none() {
        true
    } else {
        let nl = xa_ref_fv_add_names(vec![head(bs)], locals);
        if al_truthy(&(if xa_ref_typed_bnd_p(head(bs)).is_none() {
                true
            } else {
                xa_ref_hy_chk_bnd(head(head(bs)), "let*", nl, rtab, tn, tps)
            })) {
            xa_ref_hy_chk_seq_bnds(tail(bs), nl, rtab, tn, tps)
        } else {
            None
        }
    }
}

/// Hygiene of a `bind` / `mv-let` variable list: every refined variable is checked at the head of the body
/// (`xa-ref-rw-bind-vars`), where all of the variables are bound.
pub fn xa_ref_hy_chk_vars(vs: Val, hs: Val, locals: Val, rtab: Val, tn: Val, tps: Val) -> Val {
    if pairp(vs).is_none() {
        true
    } else if al_truthy(&(xa_ref_typed_var_p(head(vs)))) {
        if al_truthy(&(xa_ref_hy_chk_bnd(head(vs), hs, locals, rtab, tn, tps))) {
            xa_ref_hy_chk_vars(tail(vs), hs, locals, rtab, tn, tps)
        } else {
            None
        }
    } else {
        xa_ref_hy_chk_vars(tail(vs), hs, locals, rtab, tn, tps)
    }
}

/// Checks one `lambda`'s refined-alias parameters and return against the binder set its guards run under.
pub fn xa_ref_hy_chk_lam(x: Val, locs: Val, rtab: Val, tn: Val, tps: Val) -> Val {
    let sig = xa_split_defun_sig(tail(tail(x)));
    if al_truthy(&(xa_ref_hy_chk_binders(xa_nth_safe(1, x), locs, rtab, tn, tps, "lambda"))) {
        if (nth(0, sig)).is_none() {
            true
        } else {
            xa_ref_hy_chk(xa_ref_alias_part(nth(1, sig), sym("__xa_lrr"), rtab, tn, tps, true), locs, "lambda", tn)
        }
    } else {
        None
    }
}

/// Type-parameter names a definition, `trait`, parameterized `impl`, or generic `struct` / `defstruct` / `data` form
/// opens for everything inside it, added to the enclosing set `tps`: `(def (id E) ...)`, `(trait (C a) ...)`, `(impl ((a
/// Ord)) (Ord (list a)) ...)` and `(struct (Box E) ...)` bind their parameters as types, so a refined alias sharing
/// one's spelling is not what that name means there (a field invariant's `(lambda ((y E)) -> E y)` got the alias guard
/// `(even-p y)`, a type error under `--check-contracts`, and a hygiene rejection beside a field named `even-p`). Only a
/// form in declaration position is such a declaration (`xa-ref-lam-decl`, `xa-ref-hy-push-decl`): `(data (+ 0 Even)
/// ...)` in an expression calls a local `data`, and reading `(+ 0 Even)` as its header made `Even` a type parameter of
/// the call's arguments, erasing every `Even` guard there.
pub fn xa_ref_scope_tps(x: Val, tps: Val) -> Val {
    let hs = xa_ref_low2(head(x));
    if ((al_truthy(&(xa_ref_def_head_p(hs))) ||
            al_truthy(&(xa_str_in(hs, "trait", "struct", "defstruct", "data")))) &&
        pairp(tail(x)) &&
        pairp(nth(1, x))) {
        xa_ref_tp_names(tail(nth(1, x)), tps)
    } else if ((hs == "impl") && al_truthy(&(xa_tr_pimpl_form_p(x)))) {
        xa_ref_tp_names(nth(1, x), tps)
    } else {
        tps
    }
}

/// Adds the lowercased name of each bare `a` or constrained `(a Ord ...)` entry of a header parameter list to `tps`.
pub fn xa_ref_tp_names(ps: Val, tps: Val) -> Val {
    if pairp(ps).is_none() {
        tps
    } else if (symbolp(head(ps)) && (!head(ps).is_none())) {
        xa_ref_tp_names(tail(ps), xa_avl_put(xa_ref_low(head(ps)), true, tps))
    } else if (pairp(head(ps)) && symbolp(head(head(ps))) && (!head(head(ps)).is_none())) {
        xa_ref_tp_names(tail(ps), xa_avl_put(xa_ref_low(head(head(ps))), true, tps))
    } else {
        xa_ref_tp_names(tail(ps), tps)
    }
}

/// The walker scope `env` with the names a binder or parameter list introduces added to its value binders.
pub fn xa_ref_hy_env_add(bs: Val, env: Val) -> Val {
    cons(xa_ref_fv_add_names(bs, head(env)), tail(env))
}

/// The walker scope `env` with the one lowercase name `s` added to its value binders.
pub fn xa_ref_hy_env_put(s: Val, env: Val) -> Val {
    cons(xa_avl_put(s, true, head(env)), tail(env))
}

/// Pushes the sub-forms of one expression node with the scope each sees: `let` / `par-let` initializers outside and the
/// body inside the binders, `let*` initializers under the binders before them, each typed binder's inline spec under the
/// binders its check sees (`xa-ref-hy-push-bnd-specs`), `lambda` parts under the binders its lowering wraps them in
/// (`xa-ref-hy-push-lam`), `bind` and `mv-let` bodies and variable specs under their variables, `match` / `recv-match`
/// guards and bodies under their pattern variables, `case` bodies (never its datum keys) and every other sub-form under
/// the node's own scope. A definition, `trait`, `struct` or `data` head here is a call of a local of that name, whose
/// arguments are code: reading it as a declaration dropped `(data (funcall (lambda ((a Even)) -> i64 a) y))`'s argument.
pub fn xa_ref_hy_push(x: Val, hs: Val, env: Val, tn: Val, stk: Val) -> Val {
    if al_truthy(&(xa_str_in(hs, "let", "par-let"))) {
        xa_ref_hy_push_bnd_specs(xa_nth_safe(1, x), env, None, tn, xa_ref_hy_push_inits(xa_nth_safe(1, x), env, xa_air_l_cw_tself_seq_all(xa_ref_tail(2, x), xa_ref_hy_env_add(xa_nth_safe(1, x), env), stk)))
    } else if (hs == "let*") {
        xa_ref_hy_push_bnd_specs(xa_nth_safe(1, x), env, true, tn, xa_ref_hy_push_seq(xa_nth_safe(1, x), env, xa_ref_tail(2, x), stk))
    } else if al_truthy(&(xa_str_in(hs, "if-some", "when-some"))) {
        let bs0 = xa_nth_safe(1, x);
        let sbs = (if (pairp(bs0) && symbolp(head(bs0))) { vec![bs0] } else { bs0 });
        let rest = xa_ref_tail(2, x);
        let then_es = (if (hs == "if-some") { (if pairp(rest) { vec![head(rest)] } else { None }) } else { rest });
        let else_es = (if ((hs == "if-some") && pairp(rest)) { tail(rest) } else { None });
        xa_ref_hy_push_bnd_specs(sbs, env, true, tn, xa_ref_hy_push_seq(sbs, env, then_es, xa_air_l_cw_tself_seq_all(else_es, env, stk)))
    } else if (hs == "lambda") {
        xa_ref_hy_push_lam(x, env, tn, stk)
    } else if al_truthy(&(xa_str_in(hs, "bind", "mv-let"))) {
        let benv = xa_ref_hy_env_add(xa_nth_safe(1, x), env);
        xa_ref_hy_push_var_specs(xa_nth_safe(1, x), benv, tn, cons(cons(xa_nth_safe(2, x), env), xa_air_l_cw_tself_seq_all(xa_ref_tail(3, x), benv, stk)))
    } else if al_truthy(&(xa_str_in(hs, "if-match", "when-match"))) {
        let pat = xa_nth_safe(1, x);
        let scrut = xa_nth_safe(2, x);
        let rest = xa_ref_tail(3, x);
        let penv = cons(xa_ref_clause_binds(pat, tn, head(env)), tail(env));
        let then_es = (if (hs == "if-match") { (if pairp(rest) { vec![head(rest)] } else { None }) } else { rest });
        let else_es = (if ((hs == "if-match") && pairp(rest)) { tail(rest) } else { None });
        xa_ref_hy_push_pat_code(pat, env, tn, cons(
            cons(scrut, env),
            xa_air_l_cw_tself_seq_all(then_es, penv, xa_air_l_cw_tself_seq_all(else_es, env, stk))
        ))
    } else if (hs == "match") {
        cons(cons(xa_nth_safe(1, x), env), xa_ref_hy_push_cls(xa_ref_tail(2, x), env, tn, stk))
    } else if (hs == "recv-match") {
        xa_ref_hy_push_cls(tail(x), env, tn, stk)
    } else if (hs == "case") {
        cons(cons(xa_nth_safe(1, x), env), xa_ref_hy_push_inits(xa_ref_tail(2, x), env, stk))
    } else {
        xa_air_l_cw_tself_seq_all(x, env, stk)
    }
}

/// Pushes the code of one form in declaration position, a top-level form or a member of a top-level `impl` / `trait`
/// body, under the scopes its lowering gives it: a definition's parts (`xa-ref-hy-push-def`), a `trait`'s members under
/// the scopes their carried contracts see (`xa-ref-hy-push-trait`), an `impl`'s members as declarations in turn, a
/// macro's body under its parameters and `struct` / `data` field specs under every field name and `result`, each under
/// the type parameters its header opens (`xa-ref-scope-tps`). Any other form is an expression node.
pub fn xa_ref_hy_push_decl(f: Val, env: Val, tn: Val, stk: Val) -> Val {
    let hs = (if pairp(f) { xa_ref_low2(head(f)) } else { "" });
    if (al_or(
        xa_ref_def_head_p(hs),
        || xa_str_in(hs, "trait", "impl", "defmacro", "struct", "defstruct", "data")
    )).is_none() {
        cons(cons(f, env), stk)
    } else {
        let denv = cons(head(env), xa_ref_scope_tps(f, tail(env)));
        if al_truthy(&(xa_ref_def_head_p(hs))) {
            xa_ref_hy_push_def(f, denv, tn, stk)
        } else if (hs == "trait") {
            xa_ref_hy_push_trait(xa_ref_tail(2, f), denv, tn, stk)
        } else if (hs == "impl") {
            xa_ref_hy_push_decls(tail(f), denv, tn, stk)
        } else if (hs == "defmacro") {
            xa_air_l_cw_tself_seq_all(tail(f), xa_ref_hy_env_add(xa_nth_safe(2, f), denv), stk)
        } else if (hs == "data") {
            xa_ref_hy_push_vars(xa_ref_tail(2, f), denv, tn, stk)
        } else {
            xa_ref_hy_push_fields(xa_ref_tail(2, f), denv, tn, stk)
        }
    }
}

/// `xa-ref-hy-push-decl` over every element of an `impl` body after its head; an atom tail holds no form.
pub fn xa_ref_hy_push_decls(ms: Val, env: Val, tn: Val, stk: Val) -> Val {
    if pairp(ms) {
        xa_ref_hy_push_decls(tail(ms), env, tn, xa_ref_hy_push_decl(head(ms), env, tn, stk))
    } else {
        stk
    }
}

/// Pushes the inline spec predicates of each typed binding `((name T) init)` of a `let` / `par-let` (`seq` nil) or
/// `let*` (`seq` t) binding list under the scope its contract assertion sees (`xa-ref-rw-let-bnds`,
/// `xa-ref-fold-letstar`): the outer scope and the binder itself, plus every earlier binder of a `let*`. Left out, a
/// nested `(let (((w Even) q)) w)` in such a spec escaped the hygiene check, and its `even-p` call reached a local
/// `even-p`.
pub fn xa_ref_hy_push_bnd_specs(bs: Val, env: Val, seq: Val, tn: Val, stk: Val) -> Val {
    if pairp(bs).is_none() {
        stk
    } else {
        let benv = xa_ref_hy_env_add(vec![head(bs)], env);
        xa_ref_hy_push_bnd_specs(tail(bs), (if al_truthy(&(seq)) { benv } else { env }), seq, tn, if al_truthy(&(xa_ref_typed_bnd_p(head(bs)))) {
            xa_ref_hy_push_spec(nth(1, head(head(bs))), benv, tn, stk)
        } else {
            stk
        })
    }
}

/// Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `env`, which binds
/// every variable, as the checks at the head of the body see them (`xa-ref-rw-bind-vars`).
pub fn xa_ref_hy_push_var_specs(vs: Val, env: Val, tn: Val, stk: Val) -> Val {
    if pairp(vs).is_none() {
        stk
    } else if al_truthy(&(xa_ref_typed_var_p(head(vs)))) {
        xa_ref_hy_push_var_specs(tail(vs), env, tn, xa_ref_hy_push_spec(nth(1, head(vs)), env, tn, stk))
    } else {
        xa_ref_hy_push_var_specs(tail(vs), env, tn, stk)
    }
}

/// Pushes a `lambda`'s code under the scopes its lowering gives it: inline parameter refinements and the body under its
/// parameters, its return refinement under the parameters plus what the always-on return guard binds. Pushing the
/// whole lambda under its parameters alone let a spec binder `len` or a `result` the guard binds capture a nested
/// refined lambda's alias call in every build.
pub fn xa_ref_hy_push_lam(x: Val, env: Val, tn: Val, stk: Val) -> Val {
    let penv = xa_ref_hy_env_add(xa_nth_safe(1, x), env);
    let sig = xa_split_defun_sig(xa_ref_tail(2, x));
    let s1 = xa_ref_hy_push_specs(xa_nth_safe(1, x), penv, tn, stk);
    let s2 = if al_truthy(&(nth(0, sig))) {
        xa_ref_hy_push_ret(nth(1, sig), xa_ref_hy_env_put("__xa_lrr", penv), tn, true, s1)
    } else {
        s1
    };
    xa_air_l_cw_tself_seq_all(nth(4, sig), penv, s2)
}

/// Pushes a definition's code under the scopes its contract lowering gives it: inline parameter refinements, `requires`
/// and `decreases` clauses and the body under the parameters, its `->` return refinement and every leading `ensures`
/// clause under the parameters plus `result`, the return value both are checked against.
pub fn xa_ref_hy_push_def(x: Val, env: Val, tn: Val, stk: Val) -> Val {
    let penv = xa_ref_hy_env_add(xa_nth_safe(2, x), env);
    let sig = xa_split_defun_sig(xa_ref_tail(3, x));
    let s1 = xa_ref_hy_push_specs(xa_nth_safe(2, x), penv, tn, stk);
    let s2 = if al_truthy(&(nth(0, sig))) {
        xa_ref_hy_push_ret(nth(1, sig), penv, tn, None, s1)
    } else {
        s1
    };
    xa_ref_hy_push_body(nth(4, sig), penv, s2)
}

/// Pushes a definition body: each leading contract clause (never the last form, as `xa-split-defun-contracts` peels
/// them) under `env`, an `ensures` one under `env` plus `result`, then the remaining forms under `env`.
pub fn xa_ref_hy_push_body(body: Val, env: Val, stk: Val) -> Val {
    if (pairp(body) &&
        pairp(tail(body)) &&
        pairp(head(body)) &&
        symbolp(head(head(body))) &&
        al_truthy(&(xa_str_in(xa_ref_low2(head(head(body))), "requires", "ensures", "decreases")))) {
        xa_ref_hy_push_body(tail(body), env, xa_air_l_cw_tself_seq_all(
            tail(head(body)),
            if (xa_ref_low2(head(head(body))) == "ensures") {
                xa_ref_hy_env_put("result", env)
            } else {
                env
            },
            stk
        ))
    } else {
        xa_air_l_cw_tself_seq_all(body, env, stk)
    }
}

/// True for a required (bodyless) trait method `(m ((x T) ...) -> R ...)`: a symbol head that is no definition keyword,
/// a parameter list and the return arrow, the shape `xa-tr-parse-method` accepts.
pub fn xa_ref_req_method_p(m: Val) -> Val {
    (
        pairp(m) &&
        (
            symbolp(head(m)) &&
            (
                (!head(m).is_none()) &&
                (
                    xa_ref_def_head_p(xa_ref_low(head(m))).is_none() &&
                    (
                        pairp(tail(m)) &&
                        (
                            ((nth(1, m)).is_none() || pairp(nth(1, m))) &&
                            (pairp(tail(tail(m))) && ((xa_ref_low2(nth(2, m)) == "->") && pairp(tail(tail(tail(m))))))
                        )
                    )
                )
            )
        )
    )
}

/// Parts of a required trait method `(m ps -> R [!cap] contract ...)` as `(R has-cap cap contracts)`, split as
/// `xa-tr-parse-method` splits them: a bodyless method may end right after its return type or capability clause, which
/// `xa-split-defun-sig` would take for a missing return type or a body.
pub fn xa_ref_sig_parts(m: Val) -> Val {
    let tl = xa_ref_tail(4, m);
    if (pairp(tl) && al_truthy(&(xa_tr_cap_spec_p(head(tl))))) {
        vec![nth(3, m), true, head(tl), tail(tl)]
    } else {
        vec![nth(3, m), None, None, tl]
    }
}

/// Pushes the members of a `trait` body after its header and any `:super <spec>` clause: a default `(def m ...)` as a
/// declaration of its own (`xa-ref-hy-push-decl`), a required method's code under the scopes its carried contracts see
/// (`xa-ref-hy-push-sig`). Walking a required method as plain code left its parameters and `result` out of scope, so a
/// `(requires ...)` whose refined lambda's guard calls `len` passed a trait parameter `len` by, which the impl's carried
/// copy then called.
pub fn xa_ref_hy_push_trait(ms: Val, env: Val, tn: Val, stk: Val) -> Val {
    if pairp(ms).is_none() {
        stk
    } else if (xa_ref_low2(head(ms)) == ":super") {
        xa_ref_hy_push_trait(xa_ref_tail(2, ms), env, tn, stk)
    } else if al_truthy(&(xa_ref_req_method_p(head(ms)))) {
        xa_ref_hy_push_trait(tail(ms), env, tn, xa_ref_hy_push_sig(head(ms), env, tn, stk))
    } else {
        xa_ref_hy_push_trait(tail(ms), env, tn, xa_ref_hy_push_decl(head(ms), env, tn, stk))
    }
}

/// Pushes a required trait method's code under the scopes of the impls it is carried onto: inline parameter refinements,
/// `requires` and `decreases` clauses under its parameters, its `->` return refinement and every `ensures` clause under
/// the parameters plus `result`. A required method has no body: every form after its return type and capability clause
/// is a contract clause.
pub fn xa_ref_hy_push_sig(m: Val, env: Val, tn: Val, stk: Val) -> Val {
    let penv = xa_ref_hy_env_add(nth(1, m), env);
    let sp = xa_ref_sig_parts(m);
    let s1 = xa_ref_hy_push_specs(nth(1, m), penv, tn, stk);
    xa_ref_hy_push_ctrs(nth(3, sp), penv, xa_ref_hy_push_ret(nth(0, sp), penv, tn, None, s1))
}

/// Pushes the contract clauses of a required trait method: an `ensures` clause's predicates under `env` plus `result`, a
/// `requires` or `decreases` clause's under `env`, and any other form as one node under `env`.
pub fn xa_ref_hy_push_ctrs(cs: Val, env: Val, stk: Val) -> Val {
    if pairp(cs).is_none() {
        stk
    } else if (pairp(head(cs)) && (xa_ref_low2(head(head(cs))) == "ensures")) {
        xa_ref_hy_push_ctrs(tail(cs), env, xa_air_l_cw_tself_seq_all(tail(head(cs)), xa_ref_hy_env_put("result", env), stk))
    } else if (pairp(head(cs)) &&
        al_truthy(&(xa_str_in(xa_ref_low2(head(head(cs))), "requires", "decreases")))) {
        xa_ref_hy_push_ctrs(tail(cs), env, xa_air_l_cw_tself_seq_all(tail(head(cs)), env, stk))
    } else {
        xa_ref_hy_push_ctrs(tail(cs), env, cons(cons(head(cs), env), stk))
    }
}

/// Pushes the code of a `->` return annotation: each slot spec of a definition's multi-value `(values T0 T1 ...)` return
/// and an inline spec's predicates read through any nullable `(? ...)` wrapper, an inline record's, record alias's,
/// container's or container alias's element specs (`xa-ref-hy-push-spec`), under `env` plus `result`, which the
/// synthesized `ensures` binds (`lam` nil), or under `env` alone for a lambda, whose guard binds `__xa_lrr`; and both
/// halves of a two-element `(T pred)` return: `pred` under `env` plus `result` and the spec of `T`, which
/// `xa-ref-rw-ret` and `xa-ref-lam-ret-pred` conjoin. A lambda's `-> (? (i64 q pred))` return was read as a `(T pred)`
/// return, walking its spec as code without its binder, and a one-field `(record (:k T))` was too; a `(map K V)`,
/// `(? (vec E))` or `(vec E N)` return, a `values` slot and the `T` of `-> ((i64 q ...) (> result 0))` were never walked,
/// so a refined `let` nested there called a parameter `even-p` in every build.
pub fn xa_ref_hy_push_ret(rawret: Val, env: Val, tn: Val, lam: Val, stk: Val) -> Val {
    let uw = xa_ref_unwrap_opt(rawret, 0);
    let renv = (if al_truthy(&(lam)) { env } else { xa_ref_hy_env_put("result", env) });
    if (lam.is_none() && al_truthy(&(xa_ref_values_ret_p(rawret)))) {
        xa_ref_hy_push_leaves(tail(rawret), renv, tn, stk)
    } else if ((xa_ref_spec_kind(head(uw), tn, tail(env)) == 2) ||
        al_truthy(&(xa_rec_type_p(head(uw)))) ||
        (!((xa_ref_recal_name(head(uw), env, tn)).is_none())) ||
        (!((xa_ref_ctral_name(head(uw), env, tn)).is_none())) ||
        (!((xa_ref_ctr_elems(head(uw), tn)).is_none()))) {
        xa_ref_hy_push_spec(head(uw), renv, tn, stk)
    } else if ((tail(uw) == 0) &&
        pairp(rawret) &&
        al_truthy(&(xa_asm_proper_list_p(rawret))) &&
        (xa_list_len(rawret) == 2)) {
        cons(
            cons(nth(1, rawret), xa_ref_hy_env_put("result", env)),
            xa_ref_hy_push_spec(head(rawret), renv, tn, stk)
        )
    } else {
        stk
    }
}

/// Pushes the predicates of an inline refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper
/// as the desugaring reads it, under `env` plus its binder `b`, the `let` the desugaring wraps them in, and those of
/// every field spec of an inline record under `env` (`xa-ref-rec-leaves`), where its record check runs, of the record
/// a record alias names or the container a container alias names (`xa-ref-hy-push-recal`), or of every element and key
/// spec of a container (`xa-ref-ctr-elems`); any other type annotation holds no code and pushes nothing. Stopping at
/// `(? ...)` left a lambda parameter `(a (? (i64 q pred)))`'s predicate, and every refined lambda inside it, out of the
/// check; stopping at a record left a nested `(let (((a Even) p)) ...)` in a typed `let` binder's `(record (:port (i64 p
/// ...)))` free to call a local `even-p`, and stopping at a container alias did the same for its element specs.
pub fn xa_ref_hy_push_spec(texpr: Val, env: Val, tn: Val, stk: Val) -> Val {
    let u = head(xa_ref_unwrap_opt(texpr, 0));
    if (xa_ref_spec_kind(u, tn, tail(env)) == 2) {
        xa_air_l_cw_tself_seq_all(tail(tail(u)), xa_ref_hy_env_put(xa_ref_low(nth(1, u)), env), stk)
    } else if al_truthy(&(xa_rec_type_p(u))) {
        xa_ref_hy_push_leaves(xa_ref_rec_leaves(vec![u], None), env, tn, stk)
    } else if ((!((xa_ref_recal_name(u, env, tn)).is_none())) ||
        (!((xa_ref_ctral_name(u, env, tn)).is_none()))) {
        xa_ref_hy_push_recal(vec![u], None, env, tn, stk, 0)
    } else if (!((xa_ref_ctr_elems(u, tn)).is_none())) {
        xa_ref_hy_push_leaves(xa_ref_ctr_elems(u, tn), env, tn, stk)
    } else {
        stk
    }
}

/// Lowercased name of the record alias `u` names, plain `Cfg` or applied `(Cfg i64)`, in the record alias table the
/// desugaring passes along in `tn` (`xa-rec-refine-target`), or nil; a type parameter of the scope names no alias.
pub fn xa_ref_recal_name(u: Val, env: Val, tn: Val) -> Val {
    let ratab = xa_sb_get_val(" ?recalias", tn);
    let h = (if (symbolp(u) && (!u.is_none())) { u } else { (if (pairp(u) &&
        al_truthy(&(xa_asm_proper_list_p(u))) &&
        symbolp(head(u)) &&
        (!head(u).is_none()) &&
        xa_rec_type_p(u).is_none()) { head(u) } else { None }) });
    if (h.is_none() ||
        ratab.is_none() ||
        (!((xa_sb_has_p(xa_ref_low(h), tail(env))).is_none())) ||
        (xa_rec_refine_target(u, ratab)).is_none()) {
        None
    } else {
        xa_ref_low(h)
    }
}

/// Lowercased name of the container alias `u` names (`(type Vs (vec ...))`, chained or nullable, a key of the container
/// alias table the desugaring passes along in `tn`), or nil; a type parameter of the scope names no alias.
pub fn xa_ref_ctral_name(u: Val, env: Val, tn: Val) -> Val {
    let ctab = xa_sb_get_val(" ?ctralias", tn);
    if (ctab.is_none() ||
        symbolp(u).is_none() ||
        u.is_none() ||
        (!((xa_sb_has_p(xa_ref_low(u), tail(env))).is_none())) ||
        (xa_sb_get_val(xa_ref_low(u), ctab)).is_none()) {
        None
    } else {
        xa_ref_low(u)
    }
}

/// Pushes the spec code of the record a record alias names or the container a container alias names, as
/// `xa-ref-hy-push-spec` pushes an inline record's or container's: a binder typed with the alias has those specs checked
/// at its own site, so each refined `let`, `bind` or `lambda` in them takes the hygiene and type-parameter checks there
/// (`(let (((a Even) p)) ...)` in an alias's field spec called a parameter `even-p` of the definition whose binder the
/// alias typed, in alien-eval). Nested inline records and container key and element types are read in turn
/// (`xa-ref-type-kids`), so a spec inside `(:v (vec (i64 p ...)))` is walked too, and a record or container alias found
/// there is expanded, each once (`seen`, at most 512 steps).
pub fn xa_ref_hy_push_recal(todo: Val, seen: Val, env: Val, tn: Val, stk: Val, n: Val) -> Val {
    if (todo.is_none() || (n > 512)) {
        stk
    } else {
        let u = head(xa_ref_unwrap_opt(head(todo), 0));
        let nm = xa_ref_recal_name(u, env, tn);
        let cn = (if nm.is_none() { xa_ref_ctral_name(u, env, tn) } else { None });
        let al = (if nm.is_none() { cn } else { nm });
        if ((!nm.is_none()) && (xa_sb_has_p(nm, seen)).is_none()) {
            xa_ref_hy_push_recal(xa_append_fast(
                xa_ref_rec_leaves(vec![xa_rec_refine_target(u, xa_sb_get_val(" ?recalias", tn))], None),
                tail(todo)
            ), xa_avl_put(nm, true, seen), env, tn, stk, (n + 1))
        } else if ((!cn.is_none()) && (xa_sb_has_p(cn, seen)).is_none()) {
            xa_ref_hy_push_recal(cons(xa_sb_get_val(cn, xa_sb_get_val(" ?ctralias", tn)), tail(todo)), xa_avl_put(cn, true, seen), env, tn, stk, (n + 1))
        } else if (!al.is_none()) {
            xa_ref_hy_push_recal(tail(todo), seen, env, tn, stk, (n + 1))
        } else if (xa_ref_spec_kind(u, tn, tail(env)) == 2) {
            xa_ref_hy_push_recal(tail(todo), seen, env, tn, xa_air_l_cw_tself_seq_all(tail(tail(u)), xa_ref_hy_env_put(xa_ref_low(nth(1, u)), env), stk), (n + 1))
        } else {
            xa_ref_hy_push_recal(xa_append_fast(xa_ref_type_kids(u, tn), tail(todo)), seen, env, tn, stk, (n + 1))
        }
    }
}

/// `xa-ref-hy-push-spec` over the field types of a record (`xa-ref-rec-leaves`), none of them a record.
pub fn xa_ref_hy_push_leaves(ts: Val, env: Val, tn: Val, stk: Val) -> Val {
    if ts.is_none() {
        stk
    } else {
        xa_ref_hy_push_leaves(tail(ts), env, tn, xa_ref_hy_push_spec(head(ts), env, tn, stk))
    }
}

/// Pushes the inline refinements of a parameter or field spec list under `env`: each type annotation's spec
/// predicates (`xa-ref-hy-push-spec`) and each `(x T pred)` predicate slot.
pub fn xa_ref_hy_push_specs(ps: Val, env: Val, tn: Val, stk: Val) -> Val {
    if pairp(ps).is_none() {
        stk
    } else if (pairp(head(ps)) && pairp(tail(head(ps)))) {
        xa_ref_hy_push_specs(tail(ps), env, tn, xa_air_l_cw_tself_seq_all(
            tail(tail(head(ps))),
            env,
            xa_ref_hy_push_spec(nth(1, head(ps)), env, tn, stk)
        ))
    } else {
        xa_ref_hy_push_specs(tail(ps), env, tn, stk)
    }
}

/// Pushes a `struct` or ADT variant's field specs under the scope its generated helpers check them in: every field
/// name (the constructor's parameters) and `result` (the accessor's `ensures`), on top of `env`.
pub fn xa_ref_hy_push_fields(fs: Val, env: Val, tn: Val, stk: Val) -> Val {
    xa_ref_hy_push_specs(fs, xa_ref_hy_env_put("result", xa_ref_hy_env_add(fs, env)), tn, stk)
}

/// Pushes the field specs of every `data` variant, each variant under its own field names (`xa-ref-hy-push-fields`).
pub fn xa_ref_hy_push_vars(vs: Val, env: Val, tn: Val, stk: Val) -> Val {
    if pairp(vs).is_none() {
        stk
    } else if pairp(head(vs)) {
        xa_ref_hy_push_vars(tail(vs), env, tn, xa_ref_hy_push_fields(tail(head(vs)), env, tn, stk))
    } else {
        xa_ref_hy_push_vars(tail(vs), env, tn, stk)
    }
}

/// The list after the first `k` elements of `x`, or nil when `x` is shorter or dotted before that point.
pub fn xa_ref_tail(k: Val, x: Val) -> Val {
    if (k == 0) {
        x
    } else if pairp(x) {
        xa_ref_tail((k - 1), tail(x))
    } else {
        None
    }
}

/// Pushes the initializers of a `let` / `par-let` binding list under the outer scope.
pub fn xa_ref_hy_push_inits(bs: Val, env: Val, stk: Val) -> Val {
    if pairp(bs).is_none() {
        stk
    } else if pairp(head(bs)) {
        xa_ref_hy_push_inits(tail(bs), env, xa_air_l_cw_tself_seq_all(tail(head(bs)), env, stk))
    } else {
        xa_ref_hy_push_inits(tail(bs), env, stk)
    }
}

/// Pushes each `let*` initializer under the binders before it, then the body under all of them.
pub fn xa_ref_hy_push_seq(bs: Val, env: Val, body: Val, stk: Val) -> Val {
    if pairp(bs).is_none() {
        xa_air_l_cw_tself_seq_all(body, env, stk)
    } else {
        xa_ref_hy_push_seq(tail(bs), xa_ref_hy_env_add(vec![head(bs)], env), body, (if pairp(head(bs)) { xa_air_l_cw_tself_seq_all(tail(head(bs)), env, stk) } else { stk }))
    }
}

/// Pushes code inside pattern slots (`("D" expr)` defaults and `("T" texpr)` type specs) under outer hygiene scope `env`.
pub fn xa_ref_hy_push_pat_slots(slots: Val, env: Val, tn: Val, stk: Val) -> Val {
    if slots.is_none() {
        stk
    } else {
        let s = head(slots);
        xa_ref_hy_push_pat_slots(tail(slots), env, tn, (if (head(s) == "D") { cons(cons(nth(1, s), env), stk) } else { (if (head(s) == "T") { xa_ref_hy_push_spec(nth(1, s), env, tn, stk) } else { stk }) }))
    }
}

/// Pushes record default expressions and inline type-pattern specs of `pat` under outer hygiene scope `env`.
pub fn xa_ref_hy_push_pat_code(pat: Val, env: Val, tn: Val, stk: Val) -> Val {
    if xa_mpat_pslots_p(pat).is_none() {
        stk
    } else {
        xa_ref_hy_push_pat_slots(xa_mpat_pslots(pat), env, tn, stk)
    }
}

/// Pushes `match` / `recv-match` clauses: pattern default/spec code under `env`, guard and body under the variables
/// the pattern binds, and an `(:after ms)` timeout clause under the outer scope.
pub fn xa_ref_hy_push_cls(cls: Val, env: Val, tn: Val, stk: Val) -> Val {
    if pairp(cls).is_none() {
        stk
    } else if pairp(head(cls)).is_none() {
        xa_ref_hy_push_cls(tail(cls), env, tn, stk)
    } else if al_truthy(&(xa_ref_recv_after_p(head(head(cls))))) {
        xa_ref_hy_push_cls(tail(cls), env, tn, xa_air_l_cw_tself_seq_all(head(cls), env, stk))
    } else {
        xa_ref_hy_push_cls(tail(cls), env, tn, xa_ref_hy_push_pat_code(head(head(cls)), env, tn, xa_air_l_cw_tself_seq_all(
            tail(head(cls)),
            cons(xa_ref_clause_binds(head(head(cls)), tn, head(env)), tail(env)),
            stk
        )))
    }
}

/// Peels outer nullable `(? ...)` wrappers off `rawt`, returning `(inner . depth)` tail-recursively.
pub fn xa_ref_unwrap_opt(rawt: Val, depth: Val) -> Val {
    if (pairp(rawt) &&
        al_truthy(&(xa_asm_proper_list_p(rawt))) &&
        (xa_list_len(rawt) == 2) &&
        symbolp(head(rawt)) &&
        (xa_ref_low(head(rawt)) == "?")) {
        xa_ref_unwrap_opt(nth(1, rawt), (depth + 1))
    } else {
        cons(rawt, depth)
    }
}

/// Re-applies `depth` nullable `(? ...)` type wrappers around `base` tail-recursively.
pub fn xa_ref_rewrap_opt(base: Val, depth: Val) -> Val {
    if (depth <= 0) {
        base
    } else {
        xa_ref_rewrap_opt(vec![sym("?"), base], (depth - 1))
    }
}

/// Splits a non-nullable type annotation into `(base-type . predicate-for-target)`, handling a refined alias
/// name, an inline refinement spec, an inline spec stacked on a refined alias, and a container annotation or
/// container alias whose element types are refined (`xa-ref-ctr-type-pred`, `xa-ref-ctr-alias-pred`); nil when
/// unrefined. A name in the scope's generic type parameters `tpset` is that parameter, never a refined or container
/// alias of the same spelling.
pub fn xa_ref_type_pred_base(rawt: Val, to: Val, rtab: Val, tnames: Val, tpset: Val, ctx: Val) -> Val {
    if (!((xa_ref_recal_tgt(rawt, xa_sb_get_val(" ?recalias", rtab), tpset)).is_none())) {
        xa_rec_refine_pred(rawt, to, rtab, tnames, tpset, ctx, xa_sb_get_val(" ?recalias", rtab))
    } else if (symbolp(rawt) && (!rawt.is_none())) {
        let p = xa_ref_alias_pred_tp(xa_ref_low(rawt), to, rtab, tpset);
        if (!p.is_none()) {
            cons(rawt, p)
        } else if (!((xa_sb_has_p(xa_ref_low(rawt), tpset)).is_none())) {
            None
        } else {
            xa_ref_ctr_alias_pred(rawt, to, rtab, tnames, tpset, ctx)
        }
    } else if (!((xa_ref_ctr_parts(rawt, tnames)).is_none())) {
        xa_ref_ctr_type_pred(rawt, to, rtab, tnames, tpset, ctx)
    } else {
        let kind = xa_ref_spec_kind(rawt, tnames, tpset);
        let _chk = xa_ref_chk_spec(kind, rawt, ctx);
        if (!(kind == 2)) {
            None
        } else {
            let base = head(rawt);
            let inner = xa_ref_bind_pred(xa_vecn_conj_list(tail(tail(rawt))), nth(1, rawt), to);
            let outer = (if symbolp(base) { xa_ref_alias_pred_tp(xa_ref_low(base), to, rtab, tpset) } else { None });
            cons(base, xa_ref_conj(outer, inner))
        }
    }
}

/// Splits a type annotation into `(base-type . predicate-for-target)`, including nullable `(? T)` wrappers
/// whose predicate is guarded by `(if (null to) t <pred>)`; nil when unrefined.
pub fn xa_ref_type_pred(rawt: Val, to: Val, rtab: Val, tnames: Val, tpset: Val, ctx: Val) -> Val {
    let uw = xa_ref_unwrap_opt(rawt, 0);
    let r = xa_ref_type_pred_base(head(uw), to, rtab, tnames, tpset, ctx);
    if r.is_none() {
        None
    } else if (tail(uw) > 0) {
        cons(xa_ref_rewrap_opt(head(r), tail(uw)), vec![sym("if"), vec![sym("null"), to], true, tail(r)])
    } else {
        r
    }
}

/// Rewrites one `(x T)` / `(x T pred)` binder spec so a refined type contributes its predicate to the inline
/// refinement slot; every other shape is kept verbatim for the existing parameter validation.
pub fn xa_ref_rw_binder(p: Val, rtab: Val, tnames: Val, tpset: Val, ctx: Val) -> Val {
    if (pairp(p).is_none() ||
        xa_asm_proper_list_p(p).is_none() ||
        symbolp(head(p)).is_none() ||
        pairp(tail(p)).is_none() ||
        (xa_list_len(p) > 3) ||
        al_truthy(&(xa_nt_ntu_p(nth(1, p)))) ||
        al_truthy(&(xa_nt_ntb_p(nth(1, p))))) {
        p
    } else {
        let nm = head(p);
        let old = (if pairp(tail(tail(p))) { nth(2, p) } else { None });
        let ntb = xa_nt_marker_p(nth(1, p));
        let r = xa_ref_type_pred((if al_truthy(&(ntb)) { nth(1, nth(1, p)) } else { nth(1, p) }), nm, rtab, tnames, tpset, ctx);
        if r.is_none() {
            p
        } else if al_truthy(&(ntb)) {
            vec![nm, vec![sym("__xa_ntbase"), head(r)], xa_ref_conj(tail(r), old)]
        } else {
            vec![nm, head(r), xa_ref_conj(tail(r), old)]
        }
    }
}

/// Rewrites every parameter or field spec of a list, keeping an improper tail or `&rest` marker verbatim.
pub fn xa_ref_rw_binders(ps: Val, rtab: Val, tnames: Val, tpset: Val, ctx: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else if pairp(ps).is_none() {
        xa_rev_prepend(acc, ps)
    } else {
        xa_ref_rw_binders(tail(ps), rtab, tnames, tpset, ctx, cons(xa_ref_rw_binder(head(ps), rtab, tnames, tpset, ctx), acc))
    }
}

/// Rewrites a `->` return annotation so a refined return type (including nullable `(? Port)` and a container alias)
/// becomes the `(T pred)` refinement the contract lowering already turns into an `ensures` over `result`; a generic
/// type parameter of `tpset` stays as written. A two-element `(T p0)` over a refined `T` conjoins `T`'s predicate only
/// when `p0` can be a predicate (`xa-ref-ret-pred-form-p`).
pub fn xa_ref_rw_ret(rawret: Val, rtab: Val, tnames: Val, tpset: Val, ctx: Val) -> Val {
    if (al_truthy(&(xa_nt_ntu_p(rawret))) || al_truthy(&(xa_nt_ntb_p(rawret)))) {
        rawret
    } else if (symbolp(rawret) && (!rawret.is_none())) {
        let p = al_or(
            xa_ref_alias_pred_tp(xa_ref_low(rawret), sym("result"), rtab, tpset),
            || al_or(
                tail(xa_rec_refine_pred(
                    rawret,
                    sym("result"),
                    rtab,
                    tnames,
                    tpset,
                    ctx,
                    xa_sb_get_val(" ?recalias", rtab)
                )),
                || if (!((xa_sb_has_p(xa_ref_low(rawret), tpset)).is_none())) {
                    None
                } else {
                    tail(xa_ref_ctr_alias_pred(rawret, sym("result"), rtab, tnames, tpset, ctx))
                }
            )
        );
        if p.is_none() {
            rawret
        } else {
            vec![rawret, p]
        }
    } else if (pairp(rawret) &&
        al_truthy(&(xa_asm_proper_list_p(rawret))) &&
        (xa_list_len(rawret) == 2) &&
        al_truthy(&(xa_ref_ret_pred_form_p(nth(1, rawret), tnames, tpset)))) {
        let r = xa_ref_type_pred(head(rawret), sym("result"), rtab, tnames, tpset, ctx);
        if r.is_none() {
            xa_ref_rw_ret_spec(rawret, rtab, tnames, tpset, ctx)
        } else {
            vec![head(r), xa_ref_conj(tail(r), nth(1, rawret))]
        }
    } else {
        xa_ref_rw_ret_spec(rawret, rtab, tnames, tpset, ctx)
    }
}

/// True when the second element `p0` of a two-element `(T p0)` return can be its predicate: a call form, or the bare
/// symbol `result` unless a 0-arity type or a type parameter of that name hides it, exactly what alien-eval's
/// `xae-split-ret-refinement-tp` accepts (a parameterized `(Result a e)`, as `lib/result.aln` declares, stands as no
/// type argument, so it hides nothing). Any other atom, and a quoted datum `'foo` (a singleton type, never a
/// predicate), leaves `(Port i64)`, `(Port "hello")`, `(Port x)` or `(Port 'foo)` the type application it spells,
/// which the type checks reject; conjoined, `(and pred i64)` passed as a predicate, so the ill-formed type compiled
/// and ran at every tier while alien-eval, alien-verify and alien-lean refused it.
pub fn xa_ref_ret_pred_form_p(p0: Val, tnames: Val, tpset: Val) -> Val {
    (
        (pairp(p0) && xa_sym_type_quote_p(p0).is_none()) ||
        (
            symbolp(p0) &&
            (
                (!p0.is_none()) &&
                (
                    (xa_ref_low(p0) == "result") &&
                    ((xa_sb_has_p("result", tpset)).is_none() && (!(xa_sb_get_val("result", tnames) == 0)))
                )
            )
        )
    )
}

/// Return-position half of `xa-ref-type-pred`: rewrites an inline refinement spec in a `->` annotation.
pub fn xa_ref_rw_ret_spec(rawret: Val, rtab: Val, tnames: Val, tpset: Val, ctx: Val) -> Val {
    let r = xa_ref_type_pred(rawret, sym("result"), rtab, tnames, tpset, ctx);
    if r.is_none() {
        rawret
    } else {
        vec![head(r), tail(r)]
    }
}

/// Rewrites each slot of a `-> (values T0 T1 ...)` return type into `(base-values . ensures-forms)`, binding
/// slot `idx` to `result` / `__xa_cr<idx>` to match `xa-contract-result-names`.
pub fn xa_ref_rw_values_slots(slots: Val, idx: Val, rtab: Val, tnames: Val, tpset: Val, ctx: Val, bacc: Val, eacc: Val) -> Val {
    if pairp(slots).is_none() {
        cons(cons(sym("values"), reverse(bacc)), reverse(eacc))
    } else {
        let rsym = (if (idx == 0) { sym("result") } else { string_to_symbol(concat("__xa_cr", idx.to_string())) });
        let r = xa_ref_type_pred(head(slots), rsym, rtab, tnames, tpset, ctx);
        if r.is_none() {
            xa_ref_rw_values_slots(tail(slots), (idx + 1), rtab, tnames, tpset, ctx, cons(head(slots), bacc), eacc)
        } else {
            xa_ref_rw_values_slots(tail(slots), (idx + 1), rtab, tnames, tpset, ctx, cons(head(r), bacc), cons(vec![sym("ensures"), tail(r)], eacc))
        }
    }
}

/// True when `rawret` is a multi-value `(values T0 ...)` return annotation.
pub fn xa_ref_values_ret_p(rawret: Val) -> Val {
    if pairp(rawret) {
        if al_truthy(&(xa_asm_proper_list_p(rawret))) {
            (
                (xa_list_len(rawret) >= 2) &&
                (symbolp(head(rawret)) && (xa_ref_low(head(rawret)) == "values"))
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Rewrites one `def` / `def-` / `defun` / `defun-local`: parameter refinements and the return refinement
/// (including `(? Port)` and multi-value `(values Port ...)` slots), leaving capabilities intact, and wraps the body's
/// writes into refined containers with their element checks (`xa-ref-wr-body`). Its generic type parameters are never
/// aliases.
pub fn xa_ref_rw_def(f: Val, rtab: Val, tnames: Val) -> Val {
    let hdr = nth(1, f);
    let tps = (if pairp(hdr) { nth(2, xa_parse_fn_hdr(hdr, "Function error")) } else { None });
    let tpset = xa_str_list_to_avl(tps, None);
    let ctx = concat(xa_ref_low(head(f)), concat(" ", xa_def_hdr_name(hdr).to_string()));
    let sig = xa_split_defun_sig(tail(tail(tail(f))));
    let _hy = xa_ref_hy_chk_def(nth(2, f), sig, rtab, tnames, tpset, ctx);
    let nps = xa_ref_rw_binders(nth(2, f), rtab, tnames, tpset, ctx, None);
    let hasret = nth(0, sig);
    let rawret = (if al_truthy(&(hasret)) { nth(1, sig) } else { None });
    let isvals = (if al_truthy(&(hasret)) { xa_ref_values_ret_p(rawret) } else { None });
    let vr = if al_truthy(&(isvals)) {
        xa_ref_rw_values_slots(tail(rawret), 0, rtab, tnames, tpset, ctx, None, None)
    } else {
        None
    };
    let nret = (if al_truthy(&(isvals)) { head(vr) } else { (if al_truthy(&(hasret)) { xa_ref_rw_ret(rawret, rtab, tnames, tpset, ctx) } else { None }) });
    let wbody = xa_ref_wr_body(nth(4, sig), nth(2, f), rtab, tnames, tpset, ctx);
    let body = if (al_truthy(&(isvals)) && (!tail(vr).is_none())) {
        xa_append_fast(tail(vr), wbody)
    } else {
        wbody
    };
    let withcap = (if al_truthy(&(nth(2, sig))) { cons(nth(3, sig), body) } else { body });
    let nrest = (if al_truthy(&(hasret)) { cons(sym("->"), cons(nret, withcap)) } else { withcap });
    cons(head(f), cons(hdr, cons(nps, nrest)))
}

/// Auto-promotes bare-symbol field specs naming a 0-arity declared type, in-scope value type parameter, or
/// nullary builtin value type before refinement hygiene and binder rewriting, preserving improper tails verbatim.
pub fn xa_ref_promote_fields(fs: Val, tnames: Val, tpset: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else if (!pairp(fs)) {
        xa_rev_prepend(acc, fs)
    } else {
        let sp = head(fs);
        let bare = (symbolp(sp) && ((!sp.is_none()) && (!(al_eq(sp, true)))));
        if bare.is_none() {
            xa_ref_promote_fields(tail(fs), tnames, tpset, cons(sp, acc))
        } else {
            let fnm = xa_ref_low(sp);
            let ar = xa_sb_get_val(fnm, tnames);
            let prom = (if numberp(ar) { (ar == 0) } else { (if ((!((xa_sb_has_p(fnm, tpset)).is_none())) && (fnm.len() > 0) && (!(al_at(fnm, 0) == 33))) { true } else { xa_mac_promotable_builtin_p(fnm) }) });
            xa_ref_promote_fields(tail(fs), tnames, tpset, cons((if al_truthy(&(prom)) { vec![string_to_symbol(fnm), sp] } else { sp }), acc))
        }
    }
}

/// Rewrites a `struct` / `defstruct` declaration's field specs, giving every refined field the third-element
/// predicate the generated constructor, updater and accessor read. The old grouped field list
/// `(defstruct Rec ((len i64) (name Str)))` is spliced into one spec per field first, as module expansion does, so
/// its refined fields are neither skipped nor left unchecked for hygiene.
pub fn xa_ref_rw_struct(f: Val, rtab: Val, tnames: Val) -> Val {
    let hdr = nth(1, f);
    let tpset = xa_ref_hdr_tpset(hdr);
    let ctx = concat("struct ", nth(0, xa_parse_type_hdr(hdr, "Struct error")));
    let fs0 = if al_truthy(&(xa_ref_struct_grouped_p(f, tnames, tpset))) {
        nth(2, f)
    } else {
        tail(tail(f))
    };
    let fs = xa_ref_promote_fields(fs0, tnames, tpset, None);
    let _hy = xa_ref_hy_chk_fields(fs, rtab, tnames, tpset, ctx);
    cons(head(f), cons(hdr, xa_ref_rw_binders(fs, rtab, tnames, tpset, ctx, None)))
}

/// True for the grouped field-list syntax, decided exactly as `xa-mac-struct-fields-in-with` unwraps it, with the
/// unit's declared type names standing in for the struct table: one field element that is not itself a field spec.
pub fn xa_ref_struct_grouped_p(f: Val, tnames: Val, tpset: Val) -> Val {
    let r2 = tail(tail(f));
    if pairp(r2) {
        if tail(r2).is_none() {
            if pairp(head(r2)) {
                {
                    let f0 = head(r2);
                    (if symbolp(head(f0)) {
                        if pairp(tail(f0)) {
                            if al_truthy(&(xa_ref_field_tail_ok_p(tail(tail(f0))))) {
                                xa_ref_field_texpr_p(nth(1, f0), tnames, tpset)
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }).is_none()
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

/// `xa-mac-field-texpr-p-in` over the unit's declared type names: a type expression, a symbol-headed list, a
/// qualified name or a declared type name.
pub fn xa_ref_field_texpr_p(texpr: Val, tnames: Val, tpset: Val) -> Val {
    if al_truthy(&(xa_is_type_expr_loop(vec![cons(texpr, None)], None, None, tpset, None, true))) {
        true
    } else if (pairp(texpr) && al_truthy(&(xa_asm_proper_list_p(texpr))) && symbolp(head(texpr))) {
        true
    } else if symbolp(texpr) {
        let nm = xa_ref_low(texpr);
        ((string_find(nm, "/", 0) >= 0) || (!((xa_sb_has_p(nm, tnames)).is_none())))
    } else {
        None
    }
}

/// Rewrites one ADT variant's field specs; a bare variant symbol and an improper variant tail pass through.
pub fn xa_ref_rw_variant(v: Val, rtab: Val, tnames: Val, tpset: Val, ctx: Val) -> Val {
    if pairp(v).is_none() {
        v
    } else {
        let fs = xa_ref_promote_fields(tail(v), tnames, tpset, None);
        let _hy = xa_ref_hy_chk_fields(fs, rtab, tnames, tpset, ctx);
        cons(head(v), xa_ref_rw_binders(fs, rtab, tnames, tpset, ctx, None))
    }
}

/// Rewrites every variant of a `data` declaration.
pub fn xa_ref_rw_vars(vs: Val, rtab: Val, tnames: Val, tpset: Val, ctx: Val, acc: Val) -> Val {
    if vs.is_none() {
        reverse(acc)
    } else if pairp(vs).is_none() {
        xa_rev_prepend(acc, vs)
    } else {
        xa_ref_rw_vars(tail(vs), rtab, tnames, tpset, ctx, cons(xa_ref_rw_variant(head(vs), rtab, tnames, tpset, ctx), acc))
    }
}

/// Rewrites a `data` declaration's variant field specs so ADT constructors inherit their field invariants.
pub fn xa_ref_rw_data(f: Val, rtab: Val, tnames: Val) -> Val {
    let hdr = nth(1, f);
    let tpset = xa_ref_hdr_tpset(hdr);
    let ctx = concat("data ", nth(0, xa_parse_type_hdr(hdr, "Data error")));
    cons(head(f), cons(hdr, xa_ref_rw_vars(tail(tail(f)), rtab, tnames, tpset, ctx, None)))
}

/// Replaces a refined `(type Name (Base b pred ...))` declaration with the plain `(type Name Base)` alias the
/// existing expander validates and expands; the predicate lives on in the refinement table. A record-valued alias
/// keeps its record with inline field refinements stripped (`xa-rec-strip-ref`); the record alias table holds them.
pub fn xa_ref_rw_type_form(f: Val, tnames: Val) -> Val {
    if (xa_asm_proper_list_p(f).is_none() || (!(xa_list_len(f) == 3))) {
        f
    } else {
        let hdr = nth(1, f);
        let tgt = nth(2, f);
        let tpset = xa_ref_hdr_tpset(hdr);
        let kind = xa_ref_spec_kind(tgt, tnames, tpset);
        if (kind == 2) {
            vec![head(f), hdr, head(tgt)]
        } else if (al_truthy(&(xa_rec_type_p(tgt))) || (!((xa_ref_ctr_parts(tgt, tnames)).is_none()))) {
            vec![head(f), hdr, xa_rec_strip_ref(tgt, tnames, tpset)]
        } else {
            f
        }
    }
}

/// Builds the always-on parameter check a refined `lambda` binder lowers to. A lambda already validates its
/// declared parameter types at run time, so its refinement is checked the same way rather than being skipped.
pub fn xa_ref_lam_guard(nm: Val, pred: Val) -> Val {
    vec![
        sym("if"),
        pred,
        None,
        vec![
            sym("__xa_b_error"),
            concat("Type error: lambda parameter ", concat(nm.to_string(), " failed refinement check"))
        ]
    ]
}

/// Collects the guard statements of a refined lambda parameter list and the de-refined parameter list itself,
/// returning `(params . guards)`. `tps` are the generic type parameters enclosing the lambda. The reserved element
/// binder of a generated element-check lambda is kept as is: its predicate is the lambda's whole body already.
pub fn xa_ref_lam_params(ps: Val, rtab: Val, tnames: Val, tps: Val, pacc: Val, gacc: Val) -> Val {
    if ps.is_none() {
        cons(reverse(pacc), reverse(gacc))
    } else if pairp(ps).is_none() {
        cons(xa_rev_prepend(pacc, ps), reverse(gacc))
    } else if (pairp(head(ps)) && al_eq(head(head(ps)), xa_ref_el_var())) {
        xa_ref_lam_params(tail(ps), rtab, tnames, tps, cons(head(ps), pacc), gacc)
    } else {
        let p = head(ps);
        let np = xa_ref_rw_binder(p, rtab, tnames, tps, "lambda");
        if (pairp(np).is_none() || pairp(tail(np)).is_none() || pairp(tail(tail(np))).is_none()) {
            xa_ref_lam_params(tail(ps), rtab, tnames, tps, cons(p, pacc), gacc)
        } else {
            xa_ref_lam_params(tail(ps), rtab, tnames, tps, cons(vec![head(np), nth(1, np)], pacc), cons(xa_ref_lam_guard(head(np), nth(2, np)), gacc))
        }
    }
}

/// True for a plausible `lambda` parameter list: every entry is a bare symbol or a `(name T [pred])` spec. It
/// keeps a `case` clause keyed on the bare symbol `lambda` from being rewritten as a lambda form.
pub fn xa_ref_lam_plist_p(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if pairp(ps).is_none() {
        None
    } else if (symbolp(head(ps)) && (!head(ps).is_none())) {
        xa_ref_lam_plist_p(tail(ps))
    } else if (pairp(head(ps)) &&
        al_truthy(&(xa_asm_proper_list_p(head(ps)))) &&
        symbolp(head(head(ps))) &&
        (!head(head(ps)).is_none()) &&
        pairp(tail(head(ps))) &&
        (xa_list_len(head(ps)) <= 3)) {
        xa_ref_lam_plist_p(tail(ps))
    } else {
        None
    }
}

/// True when `x` is a `lambda` form whose parameter list may carry a refined binder. A null parameter list
/// counts: `(lambda () -> Port 0)` carries no refined binder but still declares a refined RETURN, and
/// rejecting the form here left that return unenforced.
pub fn xa_ref_lam_form_p(x: Val) -> Val {
    if pairp(x) {
        if symbolp(head(x)) {
            if (xa_ref_low(head(x)) == "lambda") {
                if pairp(tail(x)) {
                    if (nth(1, x)).is_none() {
                        true
                    } else {
                        (if pairp(nth(1, x)) { xa_ref_lam_plist_p(nth(1, x)) } else { None })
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

/// Wraps a refined `lambda` return in its always-on check, mirroring how a lambda already validates its
/// declared return type at run time.
pub fn xa_ref_lam_ret_guard(body: Val, pred: Val) -> Val {
    vec![
        sym("let"),
        vec![vec![sym("__xa_lrr"), xa_mac_mk_progn(body)]],
        vec![
            sym("if"),
            pred,
            sym("__xa_lrr"),
            vec![sym("__xa_b_error"), "Type error: lambda return failed refinement check"]
        ]
    ]
}

/// Base type and predicate of a `lambda` return annotation. Besides the inline spec `xa-ref-type-pred`
/// reads, it accepts the two-element `(T pred)` form a `def` return already accepts (`T` a refined alias, a
/// container alias or a refined container), so `-> (Port (>= result 80))` enforces the alias range and the inline
/// bound together instead of dropping both. The inline predicate names its value `result`, exactly as on a `def`, and
/// must be predicate-shaped (`xa-ref-ret-pred-form-p`): `-> (Port "hello")` stays the ill-formed type it spells.
pub fn xa_ref_lam_ret_pred(rawret: Val, rtab: Val, tnames: Val, tps: Val) -> Val {
    let r = xa_ref_type_pred(rawret, sym("__xa_lrr"), rtab, tnames, tps, "lambda");
    if (!r.is_none()) {
        r
    } else if (if pairp(rawret) {
        if al_truthy(&(xa_asm_proper_list_p(rawret))) {
            if (xa_list_len(rawret) == 2) {
                if (!head(rawret).is_none()) {
                    xa_ref_ret_pred_form_p(nth(1, rawret), tnames, tps)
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
    }).is_none() {
        None
    } else {
        let r2 = xa_ref_type_pred(head(rawret), sym("__xa_lrr"), rtab, tnames, tps, "lambda");
        if r2.is_none() {
            None
        } else {
            cons(
                head(r2),
                xa_ref_conj(tail(r2), xa_ref_bind_pred(nth(1, rawret), sym("result"), sym("__xa_lrr")))
            )
        }
    }
}

/// Rewrites one `lambda`: strips refinements off its parameters and its return type and attaches their run-time
/// checks, leaving the capability annotation in place.
pub fn xa_ref_rw_lam(x: Val, rtab: Val, tnames: Val, tps: Val) -> Val {
    let r = xa_ref_lam_params(nth(1, x), rtab, tnames, tps, None, None);
    let gs = tail(r);
    let sig = xa_split_defun_sig(tail(tail(x)));
    let rr = if al_truthy(&(nth(0, sig))) {
        xa_ref_lam_ret_pred(nth(1, sig), rtab, tnames, tps)
    } else {
        None
    };
    if (gs.is_none() && rr.is_none()) {
        x
    } else {
        let body0 = (if rr.is_none() { nth(4, sig) } else { vec![xa_ref_lam_ret_guard(nth(4, sig), tail(rr))] });
        let body = xa_append_fast(gs, body0);
        let withcap = (if al_truthy(&(nth(2, sig))) { cons(nth(3, sig), body) } else { body });
        let rett = (if rr.is_none() { nth(1, sig) } else { head(rr) });
        let tail_2 = (if al_truthy(&(nth(0, sig))) { cons(sym("->"), cons(rett, withcap)) } else { withcap });
        cons(head(x), cons(head(r), tail_2))
    }
}

/// Builds one contract-assertion marker for a refined `let`/`let*`/`bind` binder, lowered to an `if`/`__xa_contract_fail`
/// check under `--check-contracts` and erased to `nil` otherwise.
pub fn xa_ref_mk_assert(pred: Val, who: Val, nm: Val) -> Val {
    vec![
        sym("__xa_contract_assert"),
        pred,
        concat("Contract violation: ", concat(who, concat(" binder ", concat(nm.to_string(), " failed refinement check"))))
    ]
}

/// Rewrites one parallel `let`/`par-let` binding list, checking each refined binding inside its own initializer
/// expression `(let (((nm Base) init)) (__xa_contract_assert ...) nm)` so parallel sibling bindings cannot
/// capture top-level function calls in the refinement predicate. Returns `(rewritten-bnds . changed-p)`.
pub fn xa_ref_rw_let_bnds(bnds: Val, who: Val, rtab: Val, tnames: Val, tps: Val, bacc: Val, chg: Val) -> Val {
    if pairp(bnds).is_none() {
        cons(reverse(bacc), chg)
    } else {
        let b = head(bnds);
        if (pairp(b) &&
            al_truthy(&(xa_asm_proper_list_p(b))) &&
            (xa_list_len(b) == 2) &&
            pairp(head(b)) &&
            al_truthy(&(xa_asm_proper_list_p(head(b)))) &&
            (xa_list_len(head(b)) == 2) &&
            symbolp(head(head(b))) &&
            (!head(head(b)).is_none())) {
            let nm = head(head(b));
            let r = xa_ref_type_pred(nth(1, head(b)), nm, rtab, tnames, tps, who);
            if r.is_none() {
                xa_ref_rw_let_bnds(tail(bnds), who, rtab, tnames, tps, cons(b, bacc), chg)
            } else {
                let wrapped = vec![sym("let"), vec![vec![vec![nm, head(r)], nth(1, b)]], xa_ref_mk_assert(tail(r), who, nm), nm];
                xa_ref_rw_let_bnds(tail(bnds), who, rtab, tnames, tps, cons(vec![vec![nm, head(r)], wrapped], bacc), true)
            }
        } else {
            xa_ref_rw_let_bnds(tail(bnds), who, rtab, tnames, tps, cons(b, bacc), chg)
        }
    }
}

/// Wraps sequential `let*` bindings from right to left so each refined binder's assertion runs immediately after
/// its own binding, before any subsequent initializer can read it.
pub fn xa_ref_fold_letstar(rbnds: Val, body: Val, rtab: Val, tnames: Val, tps: Val) -> Val {
    if rbnds.is_none() {
        body
    } else {
        let b = head(rbnds);
        let g = if (pairp(b) &&
                al_truthy(&(xa_asm_proper_list_p(b))) &&
                (xa_list_len(b) == 2) &&
                pairp(head(b)) &&
                al_truthy(&(xa_asm_proper_list_p(head(b)))) &&
                (xa_list_len(head(b)) == 2) &&
                symbolp(head(head(b))) &&
                (!head(head(b)).is_none())) {
            {
                let nm = head(head(b));
                let r = xa_ref_type_pred(nth(1, head(b)), nm, rtab, tnames, tps, "let*");
                if r.is_none() {
                    None
                } else {
                    cons(vec![vec![nm, head(r)], nth(1, b)], xa_ref_mk_assert(tail(r), "let*", nm))
                }
            }
        } else {
            None
        };
        let nb = (if g.is_none() { b } else { head(g) });
        let nbody = if g.is_none() {
            vec![cons(sym("let"), cons(vec![nb], body))]
        } else {
            vec![cons(sym("let"), cons(vec![nb], cons(tail(g), body)))]
        };
        xa_ref_fold_letstar(tail(rbnds), nbody, rtab, tnames, tps)
    }
}

/// Rewrites a `let`, `let*`, or `par-let` form whose typed binders carry refinements, leaving unrefined forms verbatim.
pub fn xa_ref_rw_let_form(node: Val, hn: Val, rtab: Val, tnames: Val, tps: Val) -> Val {
    if (xa_asm_proper_list_p(node).is_none() ||
        (xa_list_len(node) < 3) ||
        (pairp(nth(1, node))).is_none() ||
        (xa_asm_proper_list_p(nth(1, node))).is_none()) {
        node
    } else {
        let r = xa_ref_rw_let_bnds(nth(1, node), hn, rtab, tnames, tps, None, None);
        if tail(r).is_none() {
            node
        } else if (hn == "let*") {
            head(xa_ref_fold_letstar(reverse(nth(1, node)), tail(tail(node)), rtab, tnames, tps))
        } else {
            cons(head(node), cons(head(r), tail(tail(node))))
        }
    }
}

/// Rewrites a `bind`/`mv-let` binder list, returning `(rewritten-vars . guards)`.
pub fn xa_ref_rw_bind_vars(vars: Val, who: Val, rtab: Val, tnames: Val, tps: Val, vacc: Val, gacc: Val) -> Val {
    if pairp(vars).is_none() {
        cons(reverse(vacc), reverse(gacc))
    } else {
        let v = head(vars);
        if (pairp(v) &&
            al_truthy(&(xa_asm_proper_list_p(v))) &&
            (xa_list_len(v) == 2) &&
            symbolp(head(v)) &&
            (!head(v).is_none())) {
            let nm = head(v);
            let r = xa_ref_type_pred(nth(1, v), nm, rtab, tnames, tps, who);
            if r.is_none() {
                xa_ref_rw_bind_vars(tail(vars), who, rtab, tnames, tps, cons(v, vacc), gacc)
            } else {
                xa_ref_rw_bind_vars(tail(vars), who, rtab, tnames, tps, cons(vec![nm, head(r)], vacc), cons(xa_ref_mk_assert(tail(r), who, nm), gacc))
            }
        } else {
            xa_ref_rw_bind_vars(tail(vars), who, rtab, tnames, tps, cons(v, vacc), gacc)
        }
    }
}

/// Rewrites a `bind` or `mv-let` form whose typed binders carry refinements, leaving unrefined forms verbatim.
pub fn xa_ref_rw_bind_form(node: Val, hn: Val, rtab: Val, tnames: Val, tps: Val) -> Val {
    if (xa_asm_proper_list_p(node).is_none() ||
        (xa_list_len(node) < 4) ||
        (pairp(nth(1, node))).is_none() ||
        (xa_asm_proper_list_p(nth(1, node))).is_none()) {
        node
    } else {
        let r = xa_ref_rw_bind_vars(nth(1, node), hn, rtab, tnames, tps, None, None);
        if tail(r).is_none() {
            node
        } else {
            cons(head(node), cons(head(r), cons(nth(2, node), xa_append_fast(tail(r), tail(tail(tail(node)))))))
        }
    }
}

/// Rewrites refined `if-some`/`when-some` bindings, guarding each non-nil value immediately before binding so `nil`
/// still short-circuits to `else` and later initializers never see an unvalidated value.
pub fn xa_ref_rw_some_bnds(bnds: Val, who: Val, rtab: Val, tnames: Val, tps: Val, bacc: Val, chg: Val) -> Val {
    if pairp(bnds).is_none() {
        cons(reverse(bacc), chg)
    } else {
        let b = head(bnds);
        if (pairp(b) &&
            al_truthy(&(xa_asm_proper_list_p(b))) &&
            (xa_list_len(b) == 2) &&
            pairp(head(b)) &&
            al_truthy(&(xa_asm_proper_list_p(head(b)))) &&
            (xa_list_len(head(b)) == 2) &&
            symbolp(head(head(b))) &&
            (!head(head(b)).is_none())) {
            let nm = head(head(b));
            let r = xa_ref_type_pred(nth(1, head(b)), nm, rtab, tnames, tps, who);
            if r.is_none() {
                xa_ref_rw_some_bnds(tail(bnds), who, rtab, tnames, tps, cons(b, bacc), chg)
            } else {
                let wrapped = vec![
                    sym("let"),
                    vec![vec![sym("__xa_sv"), nth(1, b)]],
                    vec![
                        sym("if"),
                        vec![sym("__xa_b_null"), sym("__xa_sv")],
                        None,
                        vec![
                            sym("let"),
                            vec![vec![vec![nm, head(r)], sym("__xa_sv")]],
                            xa_ref_mk_assert(tail(r), who, nm),
                            nm
                        ]
                    ]
                ];
                xa_ref_rw_some_bnds(tail(bnds), who, rtab, tnames, tps, cons(vec![vec![nm, head(r)], wrapped], bacc), true)
            }
        } else {
            xa_ref_rw_some_bnds(tail(bnds), who, rtab, tnames, tps, cons(b, bacc), chg)
        }
    }
}

/// Rewrites an `if-some` or `when-some` form whose multi-binding list carries refined typed binders, leaving others verbatim.
pub fn xa_ref_rw_some_form(node: Val, hn: Val, rtab: Val, tnames: Val, tps: Val) -> Val {
    if (xa_asm_proper_list_p(node).is_none() ||
        (xa_list_len(node) < 3) ||
        (pairp(nth(1, node))).is_none() ||
        (xa_asm_proper_list_p(nth(1, node))).is_none() ||
        (pairp(head(nth(1, node)))).is_none()) {
        node
    } else {
        let r = xa_ref_rw_some_bnds(nth(1, node), hn, rtab, tnames, tps, None, None);
        if tail(r).is_none() {
            node
        } else {
            cons(head(node), cons(head(r), tail(tail(node))))
        }
    }
}

/// Rewrites a rebuilt node when it is a `lambda` or a refined `let`/`let*`/`par-let`/`if-some`/`when-some`/`bind`/`mv-let`,
/// after its own children are done, so guards this pass synthesizes are never walked again. `tps` are the generic type
/// parameters in scope, which a binder's type names as the parameter, never as a refined alias.
pub fn xa_ref_lam_fix(node: Val, rtab: Val, tnames: Val, tps: Val) -> Val {
    if al_truthy(&(xa_ref_lam_form_p(node))) {
        xa_ref_rw_lam(node, rtab, tnames, tps)
    } else if (pairp(node) && symbolp(head(node))) {
        let hn = xa_ref_low(head(node));
        if al_truthy(&(xa_str_in(hn, "let", "let*", "par-let"))) {
            xa_ref_rw_let_form(node, hn, rtab, tnames, tps)
        } else if al_truthy(&(xa_str_in(hn, "if-some", "when-some"))) {
            xa_ref_rw_some_form(node, hn, rtab, tnames, tps)
        } else if al_truthy(&(xa_str_in(hn, "bind", "mv-let"))) {
            xa_ref_rw_bind_form(node, hn, rtab, tnames, tps)
        } else {
            node
        }
    } else {
        node
    }
}

/// Explicit-stack post-order walk rewriting every `lambda` and refined `let` / `bind` reachable in an expression tree.
/// Quoted data and vector literals are skipped, and a `quasiquote` form is rebuilt by `xa-ref-qq-eval`, which reaches
/// code only through its holes: walking a template as code grafted the always-on guard onto a constant
/// `` `(lambda ((s Str)) -> i64 7) `` or `#((lambda ...))` and rejected a data literal shaped like a malformed spec. Only
/// an element node (`elem`) is ever read as a form, never a list tail: `(f lambda ((x Port)) x)` with a local `lambda`
/// had its tail rewritten as a lambda. `tps` are the generic type parameters in scope, opened by the declarations around
/// the tree (`xa-ref-lam-decl`), so `(lambda ((y E)) ...)` in `(def (id E) ...)` reads `E` as the parameter: reading it
/// as a refined alias `E` guarded a type variable with `even-p` in every build. No node of the tree opens any.
pub fn xa_ref_lam_eval(x: Val, rtab: Val, tnames: Val, tps: Val, elem: Val, kstk: Val) -> Val {
    if pairp(x).is_none() {
        xa_ref_lam_cont(x, rtab, tnames, kstk)
    } else if (al_truthy(&(elem)) && (xa_ref_low2(head(x)) == "quote")) {
        xa_ref_lam_cont(x, rtab, tnames, kstk)
    } else if (al_truthy(&(elem)) && (xa_ref_low2(head(x)) == "__xa_vec_lit")) {
        xa_ref_lam_cont(x, rtab, tnames, kstk)
    } else if (al_truthy(&(elem)) && al_truthy(&(xa_ref_qq_form_p(x)))) {
        xa_ref_qq_eval(nth(1, x), 0, None, rtab, tnames, tps, cons(vec![4, head(x)], kstk))
    } else {
        xa_ref_lam_eval(head(x), rtab, tnames, tps, true, cons(vec![0, tail(x), tps, elem], kstk))
    }
}

/// Rewrites one form in declaration position, a top-level form or a member of a top-level `impl` / `trait` body: a
/// generic definition, `trait`, parameterized `impl` or generic `struct` / `data` opens its type parameters for
/// everything inside it (`xa-ref-scope-tps`), and the members of an `impl` / `trait` body are declarations in turn.
pub fn xa_ref_lam_decl(f: Val, rtab: Val, tnames: Val, tps: Val) -> Val {
    if pairp(f).is_none() {
        f
    } else {
        let ntps = xa_ref_scope_tps(f, tps);
        if al_truthy(&(xa_str_in(xa_ref_low2(head(f)), "impl", "trait"))) {
            cons(head(f), xa_ref_lam_decls(tail(f), rtab, tnames, ntps, None))
        } else {
            xa_ref_lam_eval(f, rtab, tnames, ntps, true, None)
        }
    }
}

/// `xa-ref-lam-decl` over every member of an `impl` / `trait` body, an improper tail kept verbatim.
pub fn xa_ref_lam_decls(ms: Val, rtab: Val, tnames: Val, tps: Val, acc: Val) -> Val {
    if pairp(ms) {
        xa_ref_lam_decls(tail(ms), rtab, tnames, tps, cons(xa_ref_lam_decl(head(ms), rtab, tnames, tps), acc))
    } else {
        xa_rev_prepend(acc, ms)
    }
}

/// Template half of `xa-ref-lam-eval`: rebuilds a quasiquote template at nesting depth `qd` (0 directly under the
/// outermost backquote) with every `lambda` it holds as data left exactly as written, re-entering code only at a depth-0
/// `,` / `,@` hole. The depth follows `xa-qq-eval`: a nested backquote deepens the template and a hole at a positive
/// depth only shallows it. `vl` marks the rest of a vector literal's element list, whose elements are each a template
/// but whose tail is never itself a hole or a nested form.
pub fn xa_ref_qq_eval(x: Val, qd: Val, vl: Val, rtab: Val, tnames: Val, tps: Val, kstk: Val) -> Val {
    if pairp(x).is_none() {
        xa_ref_lam_cont(x, rtab, tnames, kstk)
    } else if (vl.is_none() && al_truthy(&(xa_ref_qq_hole_p(x)))) {
        if (qd == 0) {
            xa_ref_lam_eval(nth(1, x), rtab, tnames, tps, true, cons(vec![4, head(x)], kstk))
        } else {
            xa_ref_qq_eval(nth(1, x), (qd - 1), None, rtab, tnames, tps, cons(vec![4, head(x)], kstk))
        }
    } else if (vl.is_none() && al_truthy(&(xa_ref_qq_form_p(x)))) {
        xa_ref_qq_eval(nth(1, x), (qd + 1), None, rtab, tnames, tps, cons(vec![4, head(x)], kstk))
    } else if (vl.is_none() && (xa_ref_low2(head(x)) == "__xa_vec_lit")) {
        xa_ref_qq_eval(tail(x), qd, true, rtab, tnames, tps, cons(vec![3, head(x)], kstk))
    } else {
        xa_ref_qq_eval(head(x), qd, None, rtab, tnames, tps, cons(vec![2, tail(x), qd, vl, tps], kstk))
    }
}

/// Continuation machine of `xa-ref-lam-eval` and `xa-ref-qq-eval` rebuilding each visited cons cell: frame 0 walks a code
/// cell's tail and frame 1 joins it and, for an element cell, rewrites a completed lambda or typed `let` / `bind`, each
/// carrying the type parameters in scope at its cell and whether it is an element; frame 2 walks a template cell's tail
/// and frame 3 joins a template cell untouched; frame 4 rewraps a hole or a nested backquote around its rebuilt operand.
pub fn xa_ref_lam_cont(val: Val, rtab: Val, tnames: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let k = head(fr);
        if (k == 0) {
            xa_ref_lam_eval(nth(1, fr), rtab, tnames, nth(2, fr), None, cons(vec![1, val, nth(2, fr), nth(3, fr)], rem))
        } else if (k == 1) {
            xa_ref_lam_cont(if al_truthy(&(nth(3, fr))) {
                xa_ref_lam_fix(cons(nth(1, fr), val), rtab, tnames, nth(2, fr))
            } else {
                cons(nth(1, fr), val)
            }, rtab, tnames, rem)
        } else if (k == 2) {
            xa_ref_qq_eval(nth(1, fr), nth(2, fr), nth(3, fr), rtab, tnames, nth(4, fr), cons(vec![3, val], rem))
        } else if (k == 3) {
            xa_ref_lam_cont(cons(nth(1, fr), val), rtab, tnames, rem)
        } else {
            xa_ref_lam_cont(vec![nth(1, fr), val], rtab, tnames, rem)
        }
    }
}

/// Rewrites refined `lambda` binders across every top-level form of the unit, each in declaration position.
pub fn xa_ref_rw_lams(forms: Val, rtab: Val, tnames: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let _hy = xa_ref_hy_chk_form(head(forms), rtab, tnames);
        xa_ref_rw_lams(tail(forms), rtab, tnames, cons(xa_ref_lam_decl(head(forms), rtab, tnames, None), acc))
    }
}

/// True for the definition heads whose signature carries refinable parameters and return types.
pub fn xa_ref_def_head_p(hn: Val) -> Val {
    xa_str_in(hn, "def", "def-", "defun", "defun-local")
}

/// True when `ty` could be a refinement spec `(Base b pred ...)` (never false-negative: matches every form for which
/// `xa-ref-spec-kind` returns 1 or 2, while rejecting plain compound types like `(map K V)`, `(pair A B)` and `(fn ...)`).
pub fn xa_ref_spec_maybe_p(ty: Val) -> Val {
    if pairp(ty) {
        if al_truthy(&(xa_asm_proper_list_p(ty))) {
            if (xa_list_len(ty) >= 3) {
                if symbolp(head(ty)) {
                    if (!head(ty).is_none()) {
                        if al_truthy(&({
                                let s = xa_ref_low(head(ty));
                                ((s.len() > 0) && ((!(al_at(s, 0) == 33)) && xa_ref_param_head_p(s).is_none()))
                            })) {
                            xa_ref_preds_shape_p(tail(tail(ty)))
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

/// Explicit-stack check: true when any type on `stk` may hold an inline refinement spec (directly, inside `values`,
/// `?`, `or`, a record field or a container element, or as the compound type heading a two-element `(T pred)` return,
/// `-> ((i64 q (> q 0)) (> result 0))`). Conservatively returns `t` if the node budget is exceeded.
pub fn xa_ref_ty_refined_loop(stk: Val, n: Val) -> Val {
    if stk.is_none() {
        None
    } else if (n > 4096) {
        true
    } else {
        let ty = head(stk);
        let rem = tail(stk);
        if (!(pairp(ty) && al_truthy(&(xa_asm_proper_list_p(ty))))) {
            xa_ref_ty_refined_loop(rem, (n + 1))
        } else if al_truthy(&(xa_ref_spec_maybe_p(ty))) {
            true
        } else if (symbolp(head(ty)) && al_truthy(&(xa_str_in(xa_ref_low(head(ty)), "values", "or", "?")))) {
            xa_ref_ty_refined_loop(xa_append_fast(tail(ty), rem), (n + 1))
        } else if (al_truthy(&(xa_rec_ref_scan_p(ty))) || al_truthy(&(xa_ref_ctr_scan_p(ty)))) {
            true
        } else if pairp(head(ty)) {
            xa_ref_ty_refined_loop(cons(head(ty), rem), (n + 1))
        } else {
            xa_ref_ty_refined_loop(rem, (n + 1))
        }
    }
}

/// True when raw type `ty` may hold an inline refinement spec at any depth.
pub fn xa_ref_ty_refined_p(ty: Val) -> Val {
    (if pairp(ty) { xa_ref_ty_refined_loop(vec![ty], 0) } else { None })
}

/// True when any binder spec of `ps` nests an inline refinement spec, the shallow signal that makes a unit
/// without refined aliases still need the pass.
pub fn xa_ref_binders_refined_p(ps: Val) -> Val {
    if pairp(ps).is_none() {
        None
    } else if (pairp(head(ps)) &&
        pairp(tail(head(ps))) &&
        al_truthy(&(xa_ref_ty_refined_p(nth(1, head(ps)))))) {
        true
    } else {
        xa_ref_binders_refined_p(tail(ps))
    }
}

/// True when a `lambda` parameter list carries refinement syntax: a nested inline spec on a binder type or an
/// inline predicate written directly on the binder (`(x Port (> x 1023))`, `(x i64 strict)`).
pub fn xa_ref_lam_binders_need_p(ps: Val) -> Val {
    if pairp(ps).is_none() {
        None
    } else if (pairp(head(ps)) &&
        al_truthy(&(xa_asm_proper_list_p(head(ps)))) &&
        (xa_list_len(head(ps)) == 3) &&
        symbolp(head(head(ps)))) {
        true
    } else if al_truthy(&(xa_ref_binders_refined_p(vec![head(ps)]))) {
        true
    } else {
        xa_ref_lam_binders_need_p(tail(ps))
    }
}

/// Shape view of a `lambda` parameter list for the pre-macro check: an inline predicate written directly on a
/// binder (`(x T pred)`) is dropped so the binder is checked like `(x T)`; the refinement pass rewrites the
/// predicate into the lambda's always-on entry check later. Every other entry, and an improper tail, is kept.
pub fn xa_ref_lam_strip_preds(ps: Val) -> Val {
    xa_ref_lam_strip_loop(ps, None)
}

/// Worker of `xa-ref-lam-strip-preds`.
pub fn xa_ref_lam_strip_loop(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else if pairp(ps).is_none() {
        xa_rev_prepend(acc, ps)
    } else if (pairp(head(ps)) &&
        al_truthy(&(xa_asm_proper_list_p(head(ps)))) &&
        (xa_list_len(head(ps)) == 3) &&
        symbolp(head(head(ps)))) {
        xa_ref_lam_strip_loop(tail(ps), cons(vec![head(head(ps)), nth(1, head(ps))], acc))
    } else {
        xa_ref_lam_strip_loop(tail(ps), cons(head(ps), acc))
    }
}

/// True when any variant of a `data` form nests an inline refined field spec.
pub fn xa_ref_vars_refined_p(vs: Val) -> Val {
    if pairp(vs).is_none() {
        None
    } else if (pairp(head(vs)) && al_truthy(&(xa_ref_binders_refined_p(tail(head(vs)))))) {
        true
    } else {
        xa_ref_vars_refined_p(tail(vs))
    }
}

/// True when a definition's `->` return annotation nests an inline refinement spec (also on a record field).
pub fn xa_ref_ret_refined_p(rest: Val) -> Val {
    let sig = xa_split_defun_sig(rest);
    (if al_truthy(&(nth(0, sig))) { xa_ref_ty_refined_p(nth(1, sig)) } else { None })
}

/// Shallow scan of the unit's top-level declarations for refinement syntax: a refined alias (or an alias whose
/// container elements are refined), struct, ADT, or a refined parameter or return on a definition.
pub fn xa_ref_needs_top_p(forms: Val) -> Val {
    if forms.is_none() {
        None
    } else {
        let f = head(forms);
        if (pairp(f).is_none() || symbolp(head(f)).is_none() || pairp(tail(f)).is_none()) {
            xa_ref_needs_top_p(tail(forms))
        } else {
            let hn = xa_ref_low(head(f));
            if ((hn == "type") &&
                al_truthy(&(xa_asm_proper_list_p(f))) &&
                (xa_list_len(f) == 3) &&
                al_truthy(&(xa_ref_ty_refined_p(nth(2, f))))) {
                true
            } else if (al_truthy(&(xa_str_in(hn, "struct", "defstruct"))) &&
                (al_truthy(&(xa_ref_binders_refined_p(tail(tail(f))))) ||
                    (pairp(tail(tail(f))) && al_truthy(&(xa_ref_binders_refined_p(nth(2, f))))))) {
                true
            } else if ((hn == "data") && al_truthy(&(xa_ref_vars_refined_p(tail(tail(f)))))) {
                true
            } else if (al_truthy(&(xa_ref_def_head_p(hn))) && al_truthy(&(xa_ref_def_refined_p(f)))) {
                true
            } else if (al_truthy(&(xa_str_in(hn, "impl", "trait"))) &&
                al_truthy(&(xa_ref_members_refined_p(tail(f))))) {
                true
            } else {
                xa_ref_needs_top_p(tail(forms))
            }
        }
    }
}

/// True when a definition form carries an inline refinement on a parameter or on its `->` return.
pub fn xa_ref_def_refined_p(f: Val) -> Val {
    if pairp(tail(f)) {
        if pairp(tail(tail(f))) {
            al_or(xa_ref_binders_refined_p(nth(2, f)), || xa_ref_ret_refined_p(tail(tail(tail(f)))))
        } else {
            None
        }
    } else {
        None
    }
}

/// True when any definition member of a `trait` or `impl` body, or any required trait method, carries an inline
/// refinement. Only the desugaring turns it into the contract and base type the trait lowering compares, so an `impl`
/// whose unit had no other refinement syntax failed "must return i64" on `-> (i64 r (> r 0))` in every compiled build
/// while alien-eval ran it.
pub fn xa_ref_members_refined_p(ms: Val) -> Val {
    if pairp(ms).is_none() {
        None
    } else if (pairp(head(ms)) &&
        symbolp(head(head(ms))) &&
        al_truthy(&(xa_ref_def_head_p(xa_ref_low(head(head(ms)))))) &&
        al_truthy(&(xa_ref_def_refined_p(head(ms))))) {
        true
    } else if (al_truthy(&(xa_ref_req_method_p(head(ms)))) &&
        (al_truthy(&(xa_ref_binders_refined_p(nth(1, head(ms))))) ||
            al_truthy(&(xa_ref_ty_refined_p(nth(3, head(ms))))))) {
        true
    } else {
        xa_ref_members_refined_p(tail(ms))
    }
}

/// True when string `s` contains an ASCII uppercase letter from index `i` onward.
pub fn xa_ref_has_upper_p(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let c = al_at(s, i);
        ((c >= 65) && (c <= 90))
    })) {
        true
    } else {
        xa_ref_has_upper_p(s, al_wrap((i + 1)), n)
    }
}

/// Classifies a form head symbol for `xa-ref-lam-refined-p` without allocating on common lowercase symbols:
/// 1 quote/quasiquote, 2 lambda, 3 let/let*/par-let, 4 bind/mv-let, 5 if-some/when-some, 0 other.
pub fn xa_ref_lam_head_kind(c: Val) -> Val {
    if (c.is_none() || (!symbolp(c))) {
        0
    } else if (al_eq(c, sym("quote")) || al_eq(c, sym("quasiquote"))) {
        1
    } else if al_eq(c, sym("lambda")) {
        2
    } else if (al_eq(c, sym("let")) || al_eq(c, sym("let*")) || al_eq(c, sym("par-let"))) {
        3
    } else if (al_eq(c, sym("bind")) || al_eq(c, sym("mv-let"))) {
        4
    } else if (al_eq(c, sym("if-some")) || al_eq(c, sym("when-some"))) {
        5
    } else {
        let s = c.to_string();
        let n = s.len();
        if ((n >= 3) && (n <= 10) && al_truthy(&(xa_ref_has_upper_p(s, 0, n)))) {
            let hs = string_downcase(s);
            if al_truthy(&(xa_str_in(hs, "quote", "quasiquote"))) {
                1
            } else if (hs == "lambda") {
                2
            } else if al_truthy(&(xa_str_in(hs, "let", "let*", "par-let"))) {
                3
            } else if al_truthy(&(xa_str_in(hs, "bind", "mv-let"))) {
                4
            } else if al_truthy(&(xa_str_in(hs, "if-some", "when-some"))) {
                5
            } else {
                0
            }
        } else {
            0
        }
    }
}

/// Pushes every compound element (and improper pair tail) of list spine `xs` onto `rem`, never treating spine tails
/// as form heads.
pub fn xa_ref_lam_push_spine(xs: Val, rem: Val) -> Val {
    if xs.is_none() {
        rem
    } else if (!pairp(xs)) {
        rem
    } else if pairp(head(xs)) {
        xa_ref_lam_push_spine(tail(xs), cons(head(xs), rem))
    } else {
        xa_ref_lam_push_spine(tail(xs), rem)
    }
}

/// True when some `lambda` or typed `let` / `bind` binder ANYWHERE in the unit carries an inline refinement
/// (`xa-ref-node-refined-p`). A unit whose top level declares no refined alias, struct, ADT or definition can still write
/// one there, and only this deeper worklist scan sees it; without it the pass never ran and the refinement was silently
/// dropped, or rejected as a malformed type. The worklist holds element forms only (`xa-ref-lam-push-spine`): every
/// element of a node is pushed on its own, never a list tail, which `(list quasiquote (lambda ...))` made read as a
/// quasiquote. Quoted data and vector literals are skipped and a `quasiquote` contributes only its holes' code
/// (`xa-ref-qq-code`); heads are classified without allocating (`xa-ref-lam-head-kind`).
pub fn xa_ref_lam_refined_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)).is_none() {
        xa_ref_lam_refined_p(tail(stk))
    } else {
        let x = head(stk);
        let rem = tail(stk);
        let hk = xa_ref_lam_head_kind(head(x));
        if ((hk == 1) && (xa_ref_low(head(x)) == "quasiquote")) {
            xa_ref_lam_refined_p(xa_append_fast(xa_ref_qq_code(x), rem))
        } else if ((hk == 1) || al_eq(head(x), sym("__xa_vec_lit"))) {
            xa_ref_lam_refined_p(rem)
        } else if al_truthy(&(xa_ref_node_refined_p(x, hk))) {
            true
        } else {
            let rem1 = xa_ref_lam_push_spine(tail(x), rem);
            xa_ref_lam_refined_p((if pairp(head(x)) { cons(head(x), rem1) } else { rem1 }))
        }
    }
}

/// True when one code node, its head classified by `xa-ref-lam-head-kind` as `hk`, carries an inline refinement the
/// desugaring reads: a `lambda` parameter or `->` return (over a parameter list `xa-ref-lam-form-p` accepts), or a
/// typed binder of a `let` / `let*` / `par-let` binding list or of a `bind` / `mv-let` variable list.
pub fn xa_ref_node_refined_p(x: Val, hk: Val) -> Val {
    if pairp(tail(x)).is_none() {
        None
    } else if (hk == 2) {
        if pairp(tail(tail(x))) {
            if al_truthy(&(xa_ref_lam_plist_p(nth(1, x)))) {
                al_or(xa_ref_lam_binders_need_p(nth(1, x)), || xa_ref_ret_refined_p(tail(tail(x))))
            } else {
                None
            }
        } else {
            None
        }
    } else if (hk == 3) {
        (if pairp(tail(tail(x))) { xa_ref_bnds_refined_p(nth(1, x)) } else { None })
    } else if (hk == 4) {
        if pairp(tail(tail(x))) {
            (if pairp(tail(tail(tail(x)))) { xa_ref_binders_refined_p(nth(1, x)) } else { None })
        } else {
            None
        }
    } else if (hk == 5) {
        if pairp(tail(tail(x))) {
            if pairp(nth(1, x)) {
                (if pairp(head(nth(1, x))) { xa_ref_bnds_refined_p(nth(1, x)) } else { None })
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

/// True when a `let` binding list holds a typed binding `((name T) init)` whose `T` may spell a refinement.
pub fn xa_ref_bnds_refined_p(bs: Val) -> Val {
    if pairp(bs).is_none() {
        None
    } else if (al_truthy(&(xa_ref_typed_bnd_p(head(bs)))) &&
        al_truthy(&(xa_ref_ty_refined_p(nth(1, head(head(bs))))))) {
        true
    } else {
        xa_ref_bnds_refined_p(tail(bs))
    }
}

/// Decides whether a unit uses any refinement syntax at all, so an ordinary program pays one top-level pass
/// and, only when that finds nothing, one read-only tree scan for inline `lambda` refinements.
pub fn xa_ref_needs_p(forms: Val) -> Val {
    if xa_ref_needs_top_p(forms).is_none() {
        xa_ref_lam_refined_p(forms)
    } else {
        true
    }
}

/// Rewrites all top-level declarations of the unit under the resolved refinement table.
pub fn xa_ref_rw_top(forms: Val, rtab: Val, tnames: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        if (pairp(f).is_none() || symbolp(head(f)).is_none() || pairp(tail(f)).is_none()) {
            xa_ref_rw_top(tail(forms), rtab, tnames, cons(f, acc))
        } else {
            let hn = xa_ref_low(head(f));
            if (hn == "type") {
                xa_ref_rw_top(tail(forms), rtab, tnames, cons(xa_ref_rw_type_form(f, tnames), acc))
            } else if al_truthy(&(xa_str_in(hn, "struct", "defstruct"))) {
                xa_ref_rw_top(tail(forms), rtab, tnames, cons(xa_ref_rw_struct(f, rtab, tnames), acc))
            } else if (hn == "data") {
                xa_ref_rw_top(tail(forms), rtab, tnames, cons(xa_ref_rw_data(f, rtab, tnames), acc))
            } else if (al_truthy(&(xa_ref_def_head_p(hn))) && pairp(tail(tail(f)))) {
                xa_ref_rw_top(tail(forms), rtab, tnames, cons(xa_ref_rw_def(f, rtab, tnames), acc))
            } else if (hn == "impl") {
                xa_ref_rw_top(tail(forms), rtab, tnames, cons(xa_ref_rw_members(f, rtab, tnames, xa_ref_scope_tps(f, None), None), acc))
            } else if (hn == "trait") {
                xa_ref_rw_top(tail(forms), rtab, tnames, cons(xa_ref_rw_trait(f, rtab, tnames, xa_ref_scope_tps(f, None)), acc))
            } else {
                xa_ref_rw_top(tail(forms), rtab, tnames, cons(f, acc))
            }
        }
    }
}

/// Scans a worklist of element forms for a symbol naming a refined alias, skipping quoted data, vector literals, the
/// template part of a `quasiquote` (only its holes are code, `xa-ref-qq-code`) and the level's own binder, whose name may
/// legitimately coincide with a declared alias (`(type P (i64 p (>= p 1)))` folds both to `p`). Each element of a node
/// is pushed on its own and a list tail never is, so `(list quasiquote (lambda ((z Even)) z))` cannot pass for a template.
pub fn xa_ref_names_alias_loop(stk: Val, rtab: Val, skip: Val) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)) {
        let x = head(stk);
        let hs = xa_ref_low2(head(x));
        if al_truthy(&(xa_str_in(hs, "quote", "__xa_vec_lit"))) {
            xa_ref_names_alias_loop(tail(stk), rtab, skip)
        } else if (hs == "quasiquote") {
            xa_ref_names_alias_loop(xa_append_fast(xa_ref_qq_code(x), tail(stk)), rtab, skip)
        } else {
            xa_ref_names_alias_loop(xa_tgx_push_elems(x, tail(stk)), rtab, skip)
        }
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        (xa_ref_low(head(stk)) == skip).is_none() &&
        (!((xa_sb_has_p(xa_ref_low(head(stk)), rtab)).is_none()))) {
        xa_ref_low(head(stk))
    } else {
        xa_ref_names_alias_loop(tail(stk), rtab, skip)
    }
}

/// Scans one resolved alias level by level, so each level's predicates are checked with that level's own
/// binder exempted; returns the offending alias name or nil.
pub fn xa_ref_self_hit_lvs(lvs: Val, fset: Val) -> Val {
    if lvs.is_none() {
        None
    } else {
        let hit = xa_ref_names_alias_loop(tail(head(lvs)), fset, xa_ref_low(head(head(lvs))));
        if hit.is_none() {
            xa_ref_self_hit_lvs(tail(lvs), fset)
        } else {
            hit
        }
    }
}

/// Rejects a refinement predicate that names a refined alias or a record alias (`fset`, the unit's refined and plain
/// aliases plus `xa-ref-rec-alias-set`). Such a predicate is only meaningful as an annotation inside the predicate
/// itself (a `lambda` binder, say), and expanding it would re-enter the very alias being expanded, so it fails closed
/// instead of growing without bound: `(type Bad (i64 q (let (((r RecA) ...)) t)))` beside a record alias `RecA` naming
/// `Bad` overflowed alien-eval's stack under `--check-contracts`. `rtab` holds each alias's resolved levels.
pub fn xa_ref_chk_no_self(names: Val, rtab: Val, fset: Val) -> Val {
    if names.is_none() {
        true
    } else {
        let nm = head(names);
        let lvs = xa_sb_get_val(nm, rtab);
        let hit = xa_ref_self_hit_lvs(lvs, fset);
        if hit.is_none() {
            xa_ref_chk_no_self(tail(names), rtab, fset)
        } else {
            panic!("{}", concat("Type error: refinement predicate of ", concat(nm, concat(" may not name the refined type alias ", hit))));
        }
    }
}

/// True for a record alias declaration `(type Name (record ...))`, generic `(type (Name a) ...)` included.
pub fn xa_ref_rec_alias_form_p(f: Val) -> Val {
    if pairp(f) {
        if symbolp(head(f)) {
            if (xa_ref_low2(head(f)) == "type") {
                if al_truthy(&(xa_asm_proper_list_p(f))) {
                    (if (xa_list_len(f) == 3) { xa_rec_type_p(nth(2, f)) } else { None })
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

/// Lowercased name a `type` header declares, plain `Name` or generic `(Name a ...)`, or "" for any other shape.
pub fn xa_ref_type_form_name(hdr: Val) -> Val {
    if (symbolp(hdr) && (!hdr.is_none())) {
        xa_ref_low(hdr)
    } else if (pairp(hdr) && symbolp(head(hdr)) && (!head(hdr).is_none())) {
        xa_ref_low(head(hdr))
    } else {
        ""
    }
}

/// Lowercased names of the record aliases a unit sees, the names whose use expands a record's field contracts: every
/// `(type Name (record ...))`, generic or not, the record aliases `extra` imported from other units, and to a fixed
/// point every alias whose target is one of them (`(type Cfg2 Cfg)`). nil when there is none.
pub fn xa_ref_rec_alias_set(forms: Val, extra: Val) -> Val {
    let seed = xa_str_list_to_avl(extra, xa_ref_rec_alias_seed(forms, None));
    if seed.is_none() {
        None
    } else {
        xa_ref_rec_alias_fix(forms, seed, 0)
    }
}

/// The names of the record alias declarations among `forms` added to `acc`.
pub fn xa_ref_rec_alias_seed(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else if al_truthy(&(xa_ref_rec_alias_form_p(head(forms)))) {
        xa_ref_rec_alias_seed(tail(forms), xa_avl_put(xa_ref_type_form_name(nth(1, head(forms))), true, acc))
    } else {
        xa_ref_rec_alias_seed(tail(forms), acc)
    }
}

/// Adds every alias whose symbol target is in `set` until a pass adds none (at most 64 passes, one per chain link).
pub fn xa_ref_rec_alias_fix(forms: Val, set_2: Val, n: Val) -> Val {
    let r = xa_ref_rec_alias_step(forms, set_2, 0);
    if ((tail(r) == 0) || (n > 64)) {
        head(r)
    } else {
        xa_ref_rec_alias_fix(forms, head(r), (n + 1))
    }
}

/// One pass of `xa-ref-rec-alias-fix` as `(set . added-count)`.
pub fn xa_ref_rec_alias_step(forms: Val, set_2: Val, added: Val) -> Val {
    if forms.is_none() {
        cons(set_2, added)
    } else {
        let f = head(forms);
        let nm = if (pairp(f) &&
                symbolp(head(f)) &&
                (xa_ref_low2(head(f)) == "type") &&
                al_truthy(&(xa_asm_proper_list_p(f))) &&
                (xa_list_len(f) == 3) &&
                symbolp(nth(2, f)) &&
                (!((nth(2, f)).is_none())) &&
                (!((xa_sb_has_p(xa_ref_low(nth(2, f)), set_2)).is_none()))) {
            xa_ref_type_form_name(nth(1, f))
        } else {
            ""
        };
        if ((nm == "") || (!((xa_sb_has_p(nm, set_2)).is_none()))) {
            xa_ref_rec_alias_step(tail(forms), set_2, added)
        } else {
            xa_ref_rec_alias_step(tail(forms), xa_avl_put(nm, true, set_2), (added + 1))
        }
    }
}

/// Rejects a record alias whose field types reach the alias again (`(type L (record (:v i64) (:next :opt (? L))))`,
/// directly or through another record, container or plain alias), in declaration order, with the type-alias expander's
/// own message. The expander runs after this pass, so the record contracts expanded such an alias at its first use
/// without bound and the compiler died with a stack overflow; alien-eval reports the cycle at the declaration.
pub fn xa_ref_chk_rec_cycles(forms: Val, ratab: Val, ctab: Val, tnames: Val) -> Val {
    if (forms.is_none() || ratab.is_none()) {
        true
    } else if (al_truthy(&(xa_ref_rec_alias_form_p(head(forms)))) &&
        al_truthy(&(xa_ref_rec_cyc_walk(vec![nth(2, head(forms))], xa_ref_type_form_name(nth(1, head(forms))), None, ratab, ctab, tnames, 0)))) {
        panic!("{}", concat("Type error: cyclic type alias ", xa_ref_type_form_name(nth(1, head(forms)))));
    } else {
        xa_ref_chk_rec_cycles(tail(forms), ratab, ctab, tnames)
    }
}

/// True when a type position on the worklist reaches the record alias `start`: through `(? ...)`, the field types of a
/// record (`xa-ref-rec-leaves`), the key and element types of a container (`xa-ref-ctr-elems`), the target of a record,
/// container or parameterized record alias, each alias followed once (`seen`, at most 4096 steps). Predicates are code,
/// never followed (`xa-ref-chk-rec-self` bans a record alias there).
pub fn xa_ref_rec_cyc_walk(todo: Val, start: Val, seen: Val, ratab: Val, ctab: Val, tnames: Val, n: Val) -> Val {
    if (todo.is_none() || (n > 4096)) {
        None
    } else {
        let u = head(xa_ref_unwrap_opt(head(todo), 0));
        let h = (if (symbolp(u) && (!u.is_none())) { xa_ref_low(u) } else { (if (pairp(u) &&
            al_truthy(&(xa_asm_proper_list_p(u))) &&
            symbolp(head(u)) &&
            (!head(u).is_none()) &&
            xa_rec_type_p(u).is_none()) { xa_ref_low(head(u)) } else { None }) });
        let rest = tail(todo);
        if ((!h.is_none()) && ((h == start) || al_truthy(&(xa_ref_rec_chain_hit_p(h, start, ratab, 0))))) {
            true
        } else if al_truthy(&(xa_rec_type_p(u))) {
            xa_ref_rec_cyc_walk(xa_append_fast(xa_ref_rec_leaves(vec![u], None), rest), start, seen, ratab, ctab, tnames, (n + 1))
        } else if (!((xa_ref_ctr_elems(u, tnames)).is_none())) {
            xa_ref_rec_cyc_walk(xa_append_fast(xa_ref_ctr_elems(u, tnames), rest), start, seen, ratab, ctab, tnames, (n + 1))
        } else if (h.is_none() || (!((xa_sb_has_p(h, seen)).is_none()))) {
            xa_ref_rec_cyc_walk(rest, start, seen, ratab, ctab, tnames, (n + 1))
        } else {
            let rt = xa_rec_refine_target(u, ratab);
            let ct = (if symbolp(u) { xa_sb_get_val(h, ctab) } else { None });
            let nxt = (if (!rt.is_none()) { vec![rt] } else { (if (!ct.is_none()) { vec![ct] } else { None }) });
            xa_ref_rec_cyc_walk(xa_append_fast(nxt, rest), start, xa_avl_put(h, true, seen), ratab, ctab, tnames, (n + 1))
        }
    }
}

/// True when the plain alias chain from `nm` (`(type L2 L)`, at most 16 hops) passes through the alias `start`.
pub fn xa_ref_rec_chain_hit_p(nm: Val, start: Val, ratab: Val, n: Val) -> Val {
    let e = xa_sb_get_val(nm, ratab);
    if ((n > 16) || e.is_none() || symbolp(e).is_none()) {
        None
    } else if (xa_ref_low(e) == start) {
        true
    } else {
        xa_ref_rec_chain_hit_p(xa_ref_low(e), start, ratab, (n + 1))
    }
}

/// Rejects a record alias whose field spec predicates name a record alias (`rset`), itself included: each use expands
/// those specs, so `(type L (record (:k (i64 p (let (((r L) (map ':k p))) t)))))` re-entered `L` and overflowed
/// alien-eval's stack under `--check-contracts`. A refined alias stays nameable there (`(let (((z Even) p)) t)` checks
/// `Even`), and a refined alias's predicate may name neither kind (`xa-ref-chk-no-self`), so no cycle runs through one.
/// The specs are read through container key and element types and nested records too (`xa-ref-spec-leaves`): `(:v (vec
/// (i64 p (let (((r L) ...)) t))))` slipped past, and `rset` carries every container alias that reaches a record alias.
pub fn xa_ref_chk_rec_self(forms: Val, rset: Val, tn: Val) -> Val {
    if (forms.is_none() || rset.is_none()) {
        true
    } else if al_truthy(&(xa_ref_rec_alias_form_p(head(forms)))) {
        let f = head(forms);
        let hit = xa_ref_rec_self_hit(xa_ref_spec_leaves(vec![nth(2, f)], tn, None), rset, tn, xa_ref_hdr_tpset(nth(1, f)));
        if hit.is_none() {
            xa_ref_chk_rec_self(tail(forms), rset, tn)
        } else {
            panic!("{}", concat("Type error: refinement predicate of ", concat(xa_ref_type_form_name(nth(1, f)), concat(" may not name the refined type alias ", hit))));
        }
    } else {
        xa_ref_chk_rec_self(tail(forms), rset, tn)
    }
}

/// First name of `rset` that the predicates of a refinement spec among the field types `ts` mention, each spec's own
/// binder exempted (`xa-ref-names-alias-loop`), or nil.
pub fn xa_ref_rec_self_hit(ts: Val, rset: Val, tn: Val, tps: Val) -> Val {
    if ts.is_none() {
        None
    } else if (xa_ref_spec_kind(head(ts), tn, tps) == 2) {
        let hit = xa_ref_names_alias_loop(tail(tail(head(ts))), rset, xa_ref_low(nth(1, head(ts))));
        if hit.is_none() {
            xa_ref_rec_self_hit(tail(ts), rset, tn, tps)
        } else {
            hit
        }
    } else {
        xa_ref_rec_self_hit(tail(ts), rset, tn, tps)
    }
}

/// Rewrites one `impl` member definition. Parameter refinements are desugared exactly as on a
/// top-level definition. A refined RETURN becomes a leading `ensures` instead of the `(T pred)` return slot:
/// the slot changes the member's declared return type, which both the trait/impl signature comparison and
/// the type-alias expander read verbatim (`-> Port` would turn into the type application `(Port pred)`),
/// while an `ensures` leaves the declared type byte-identical and reaches the same contract lowering. So
/// `(impl (HasPort Svc) (def get-port ((x Svc)) -> Port ...))` enforces `Port` under `--check-contracts`
/// exactly as the same definition does at top level. `ctps` holds the type parameters of the enclosing
/// parameterized impl, which a member's `(x a)` names as surely as its own generic header. Writes into refined
/// containers in the body get their element checks (`xa-ref-wr-body`).
pub fn xa_ref_rw_member_def(f: Val, rtab: Val, tnames: Val, ctps: Val) -> Val {
    let hdr = nth(1, f);
    let tps = (if pairp(hdr) { nth(2, xa_parse_fn_hdr(hdr, "Function error")) } else { None });
    let tpset = xa_str_list_to_avl(tps, ctps);
    let ctx = concat(xa_ref_low(head(f)), concat(" ", xa_def_hdr_name(hdr).to_string()));
    let sig = xa_split_defun_sig(tail(tail(tail(f))));
    let _hy = xa_ref_hy_chk_def(nth(2, f), sig, rtab, tnames, tpset, ctx);
    let nps = xa_ref_rw_binders(nth(2, f), rtab, tnames, tpset, ctx, None);
    let hasret = nth(0, sig);
    let rawret = (if al_truthy(&(hasret)) { nth(1, sig) } else { None });
    let isvals = (if al_truthy(&(hasret)) { xa_ref_values_ret_p(rawret) } else { None });
    let vr = if al_truthy(&(isvals)) {
        xa_ref_rw_values_slots(tail(rawret), 0, rtab, tnames, tpset, ctx, None, None)
    } else {
        None
    };
    let nr = if (al_truthy(&(hasret)) && isvals.is_none()) {
        xa_ref_rw_ret(rawret, rtab, tnames, tpset, ctx)
    } else {
        None
    };
    let refined = if al_truthy(&(hasret)) {
        if isvals.is_none() {
            if (nr == rawret).is_none() {
                if pairp(nr) {
                    (if al_truthy(&(xa_asm_proper_list_p(nr))) { (xa_list_len(nr) == 2) } else { None })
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
    };
    let wbody = xa_ref_wr_body(nth(4, sig), nth(2, f), rtab, tnames, tpset, ctx);
    let body = (if (al_truthy(&(isvals)) && (!tail(vr).is_none())) { xa_append_fast(tail(vr), wbody) } else { (if al_truthy(&(refined)) { cons(vec![sym("ensures"), nth(1, nr)], wbody) } else { wbody }) });
    let withcap = (if al_truthy(&(nth(2, sig))) { cons(nth(3, sig), body) } else { body });
    let nret = (if al_truthy(&(isvals)) { head(vr) } else { (if al_truthy(&(refined)) { head(nr) } else { rawret }) });
    let nrest = (if al_truthy(&(hasret)) { cons(sym("->"), cons(nret, withcap)) } else { withcap });
    cons(head(f), cons(hdr, cons(nps, nrest)))
}

/// Rewrites the member definitions of an `impl` body, so an `impl` method carries the same synthesized contracts a
/// top-level definition does, parameters and return alike.
pub fn xa_ref_rw_members(f: Val, rtab: Val, tnames: Val, ctps: Val, acc: Val) -> Val {
    if f.is_none() {
        reverse(acc)
    } else {
        let m = head(f);
        xa_ref_rw_members(tail(f), rtab, tnames, ctps, cons(
            if (pairp(m) &&
                    symbolp(head(m)) &&
                    al_truthy(&(xa_ref_def_head_p(xa_ref_low(head(m))))) &&
                    pairp(tail(m)) &&
                    pairp(tail(tail(m)))) {
                xa_ref_rw_member_def(m, rtab, tnames, ctps)
            } else {
                m
            },
            acc
        ))
    }
}

/// Rewrites a `trait` for its lowering, which reads two-element `(x T)` parameters only: in a default `(def m ...)` and
/// a required `(m ((x T) ...) -> R ...)` method alike, each refined parameter keeps its base type and its refinement
/// becomes a `(requires pred)` clause, and a refined return its base type plus an `(ensures pred)` clause, ahead of the
/// method's own contracts. The lowering carries those clauses onto every impl of the method, overriding or inheriting,
/// and compares each impl signature with the base types: a required method kept its refinements in the signature (an
/// impl typed `i64` failed "must have type (i64 p (> p 0))", a refined alias `Even` was silently dropped), and a default
/// method's refined parameter became the three-element entry the trait parser rejects.
pub fn xa_ref_rw_trait(f: Val, rtab: Val, tnames: Val, ctps: Val) -> Val {
    cons(head(f), cons(nth(1, f), xa_ref_rw_trait_ms(xa_ref_tail(2, f), rtab, tnames, ctps, None)))
}

/// Rewrites each member of a trait body (`xa-ref-rw-trait`); a `:super <spec>` clause and any other entry stay verbatim.
pub fn xa_ref_rw_trait_ms(ms: Val, rtab: Val, tnames: Val, ctps: Val, acc: Val) -> Val {
    if pairp(ms).is_none() {
        xa_rev_prepend(acc, ms)
    } else if ((xa_ref_low2(head(ms)) == ":super") && pairp(tail(ms))) {
        xa_ref_rw_trait_ms(tail(tail(ms)), rtab, tnames, ctps, cons(nth(1, ms), cons(head(ms), acc)))
    } else if (pairp(head(ms)) &&
        symbolp(head(head(ms))) &&
        al_truthy(&(xa_ref_def_head_p(xa_ref_low(head(head(ms)))))) &&
        pairp(tail(head(ms))) &&
        pairp(tail(tail(head(ms))))) {
        xa_ref_rw_trait_ms(tail(ms), rtab, tnames, ctps, cons(xa_ref_rw_trait_def(head(ms), rtab, tnames, ctps), acc))
    } else if al_truthy(&(xa_ref_req_method_p(head(ms)))) {
        xa_ref_rw_trait_ms(tail(ms), rtab, tnames, ctps, cons(xa_ref_rw_trait_sig(head(ms), rtab, tnames, ctps), acc))
    } else {
        xa_ref_rw_trait_ms(tail(ms), rtab, tnames, ctps, cons(head(ms), acc))
    }
}

/// One default `(def m ((x T) ...) -> R [!cap] body ...)` of a trait with its refinements lowered into leading contract
/// clauses, which the trait parser reads as the method's own contracts (`xa-ref-rw-trait`).
pub fn xa_ref_rw_trait_def(f: Val, rtab: Val, tnames: Val, ctps: Val) -> Val {
    let hdr = nth(1, f);
    let tps = (if pairp(hdr) { nth(2, xa_parse_fn_hdr(hdr, "Function error")) } else { None });
    let tpset = xa_str_list_to_avl(tps, ctps);
    let ctx = concat(xa_ref_low(head(f)), concat(" ", xa_def_hdr_name(hdr).to_string()));
    let sig = xa_split_defun_sig(xa_ref_tail(3, f));
    let _hy = xa_ref_hy_chk_def(nth(2, f), sig, rtab, tnames, tpset, ctx);
    let pr = xa_ref_trait_params(nth(2, f), rtab, tnames, tpset, ctx, None, None);
    let rr = if al_truthy(&(nth(0, sig))) {
        xa_ref_trait_ret(nth(1, sig), rtab, tnames, tpset, ctx)
    } else {
        None
    };
    let body = xa_append_fast(tail(pr), xa_append_fast(tail(rr), nth(4, sig)));
    let withcap = (if al_truthy(&(nth(2, sig))) { cons(nth(3, sig), body) } else { body });
    let nrest = if al_truthy(&(nth(0, sig))) {
        cons(sym("->"), cons((if rr.is_none() { nth(1, sig) } else { head(rr) }), withcap))
    } else {
        withcap
    };
    cons(head(f), cons(hdr, cons(head(pr), nrest)))
}

/// One required `(m ((x T) ...) -> R [!cap] contract ...)` method of a trait with its refinements lowered into contract
/// clauses ahead of its own (`xa-ref-rw-trait`), after the hygiene check those clauses need: in every impl they are
/// carried onto, the trait's parameters are in scope of each `requires` and `result` too of each `ensures`.
pub fn xa_ref_rw_trait_sig(m: Val, rtab: Val, tnames: Val, ctps: Val) -> Val {
    let ctx = concat("method ", xa_ref_low(head(m)));
    let sp = xa_ref_sig_parts(m);
    let _hy = xa_ref_hy_chk_def(nth(1, m), vec![true, nth(0, sp)], rtab, tnames, ctps, ctx);
    let pr = xa_ref_trait_params(nth(1, m), rtab, tnames, ctps, ctx, None, None);
    let rr = xa_ref_trait_ret(nth(0, sp), rtab, tnames, ctps, ctx);
    let ctrs = xa_append_fast(tail(pr), xa_append_fast(tail(rr), nth(3, sp)));
    let tail_2 = (if al_truthy(&(nth(1, sp))) { cons(nth(2, sp), ctrs) } else { ctrs });
    cons(
        head(m),
        cons(head(pr), cons(nth(2, m), cons((if rr.is_none() { nth(0, sp) } else { head(rr) }), tail_2)))
    )
}

/// The parameters of a trait method with every refined two-element `(x T)` entry at its base type, consed onto one
/// `(requires pred)` clause per refined entry in order; any other entry stays verbatim for the trait parser.
pub fn xa_ref_trait_params(ps: Val, rtab: Val, tnames: Val, tpset: Val, ctx: Val, pacc: Val, racc: Val) -> Val {
    if pairp(ps).is_none() {
        cons(xa_rev_prepend(pacc, ps), reverse(racc))
    } else {
        let p = head(ps);
        let r = if (pairp(p) &&
                al_truthy(&(xa_asm_proper_list_p(p))) &&
                symbolp(head(p)) &&
                (!head(p).is_none()) &&
                pairp(tail(p)) &&
                tail(tail(p)).is_none()) {
            xa_ref_type_pred(nth(1, p), head(p), rtab, tnames, tpset, ctx)
        } else {
            None
        };
        if r.is_none() {
            xa_ref_trait_params(tail(ps), rtab, tnames, tpset, ctx, cons(p, pacc), racc)
        } else {
            xa_ref_trait_params(tail(ps), rtab, tnames, tpset, ctx, cons(vec![head(p), head(r)], pacc), cons(vec![sym("requires"), tail(r)], racc))
        }
    }
}

/// Base type and `(ensures pred)` clauses of a refined trait method return, exactly as `xa-ref-rw-ret` rewrites it (a
/// refined alias, an inline spec, a nullable `(? T)`, or a two-element `(Alias pred)` over a refined alias) and as
/// `xa-ref-rw-values-slots` rewrites each slot of a multi-value `(values T0 T1 ...)` return, or nil when it carries none:
/// a plain two-element `(T pred)` return stays in the signature, where the trait lowering compares it as written.
pub fn xa_ref_trait_ret(rawret: Val, rtab: Val, tnames: Val, tpset: Val, ctx: Val) -> Val {
    if al_truthy(&(xa_ref_values_ret_p(rawret))) {
        let vr = xa_ref_rw_values_slots(tail(rawret), 0, rtab, tnames, tpset, ctx, None, None);
        if tail(vr).is_none() {
            None
        } else {
            vr
        }
    } else {
        let nr = xa_ref_rw_ret(rawret, rtab, tnames, tpset, ctx);
        if ((nr == rawret).is_none() &&
            pairp(nr) &&
            al_truthy(&(xa_asm_proper_list_p(nr))) &&
            (xa_list_len(nr) == 2)) {
            cons(head(nr), vec![vec![sym("ensures"), nth(1, nr)]])
        } else {
            None
        }
    }
}

/// Lowercased names of the unit's own REFINED `(type Name (Base b pred ...))` aliases, read from the RAW
/// forms. The desugaring rewrites each into a plain `(type Name Base)`, so the interface writer has no other
/// way to tell a published refined alias apart from a plain one.
pub fn xa_ref_refined_names(forms: Val) -> Val {
    xa_ref_refined_names_loop(forms, xa_ref_collect_tnames(forms, None), None)
}

/// Worker of `xa-ref-refined-names` with the unit's declared type names resolved once.
pub fn xa_ref_refined_names_loop(forms: Val, tnames: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (xa_ref_low(head(f)) == "type") &&
            al_truthy(&(xa_asm_proper_list_p(f))) &&
            (xa_list_len(f) == 3) &&
            (xa_ref_spec_kind(nth(2, f), tnames, xa_ref_hdr_tpset(nth(1, f))) == 2)) {
            xa_ref_refined_names_loop(tail(forms), tnames, cons(string_downcase(nth(0, xa_parse_type_hdr(nth(1, f), "Type error"))), acc))
        } else {
            xa_ref_refined_names_loop(tail(forms), tnames, acc)
        }
    }
}

/// Desugars every refinement type alias, refined parameter, return and struct/ADT field of a unit into the
/// inline refinement slots the rest of the pipeline already lowers, before type-alias expansion and therefore
/// before contract lowering. Idempotent: a desugared unit declares no refined alias and is returned unchanged.
pub fn xa_ref_desugar(forms: Val) -> Val {
    xa_ref_desugar_if(forms, None)
}

/// Lowers every refined `lambda` nested in an alias predicate once, up front, so each expansion carries the checks
/// the lambda pass gives any other lambda. The guards a refined `lambda` binder synthesizes are never walked again,
/// so such an inner refinement went unchecked at -O1 and reached the -O2 pre-checks as a malformed parameter.
pub fn xa_ref_lower_lams(names: Val, src: Val, tnames: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        xa_ref_lower_lams(tail(names), src, tnames, xa_avl_put(head(names), xa_ref_lower_lvs(xa_sb_get_val(head(names), src), tnames, None), acc))
    }
}

/// `xa-ref-lower-lams` over the `(binder . predicates)` levels of one resolved alias.
pub fn xa_ref_lower_lvs(lvs: Val, tnames: Val, acc: Val) -> Val {
    if lvs.is_none() {
        reverse(acc)
    } else {
        xa_ref_lower_lvs(tail(lvs), tnames, cons(cons(head(head(lvs)), xa_ref_lam_eval(tail(head(lvs)), None, tnames, None, None, None)), acc))
    }
}

/// The record alias table with the field spec predicates of every record lowered up front, as `xa-ref-lower-lams` lowers
/// a refined alias's, a generic alias's under its own type parameters. The lambda pass synthesizes a `let`, `bind` or
/// `lambda` binder's record check from this table and never walks that check again, so `(let (((z Even) p)) t)` or a
/// refined `lambda` in a record alias's field spec waived `Even` on such a binder. The definition contracts read the
/// table as written: the lambda pass walks them afterwards. A record alias's predicates name no record alias and no
/// container alias that reaches one (`xa-ref-chk-rec-self`), so `rtab1`, the lowered refined aliases with the lowered
/// container alias table (`xa-ref-lower-ctab`), is all they need: lowered without the container table, a field spec's
/// `(let (((v Evens) ...)) t)` checked no element of `v`.
pub fn xa_ref_lower_ratab(ks: Val, ratab: Val, rtab1: Val, tnames: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let e = xa_sb_get_val(head(ks), ratab);
        xa_ref_lower_ratab(tail(ks), ratab, rtab1, tnames, xa_avl_put(
            head(ks),
            (if al_truthy(&(xa_rec_type_p(e))) { xa_ref_lower_rec(e, rtab1, tnames, None) } else { (if (al_truthy(&(xa_rec_palias_p(e))) && al_truthy(&(xa_rec_type_p(nth(2, e))))) { vec![
                nth(0, e),
                nth(1, e),
                xa_ref_lower_rec(nth(2, e), rtab1, tnames, xa_str_list_to_avl(nth(1, e), None))
            ] } else { e }) }),
            acc
        ))
    }
}

/// A record or container type with every refinement spec among its field and element types, at any depth and under
/// `(? ...)`, lowered by the lambda pass under the spec's own scope; every other type is kept as it is (`xa-rec-strip-ref`
/// shape).
pub fn xa_ref_lower_rec(typ: Val, rtab: Val, tnames: Val, tps: Val) -> Val {
    let uw = xa_ref_unwrap_opt(typ, 0);
    xa_ref_rewrap_opt(xa_ref_lower_rec_core(head(uw), rtab, tnames, tps), tail(uw))
}

/// `xa-ref-lower-rec` of a type with its `(? ...)` wrappers already peeled: a record's field types and a container's
/// type arguments are lowered in turn, so a spec inside `(:v (vec (i64 p (let (((z Even) p)) t))))` is lowered too
/// (left as written, a `let` or `lambda` binder typed with such a record alias waived `Even`).
pub fn xa_ref_lower_rec_core(typ: Val, rtab: Val, tnames: Val, tps: Val) -> Val {
    if al_truthy(&(xa_rec_type_p(typ))) {
        cons(head(typ), xa_ref_lower_rec_items(tail(typ), rtab, tnames, tps, None))
    } else if (!((xa_ref_ctr_parts(typ, tnames)).is_none())) {
        cons(head(typ), xa_ref_lower_rec_list(tail(typ), rtab, tnames, tps, None))
    } else if (xa_ref_spec_kind(typ, tnames, tps) == 2) {
        cons(head(typ), cons(nth(1, typ), xa_ref_lam_eval(tail(tail(typ)), rtab, tnames, tps, None, None)))
    } else {
        typ
    }
}

/// `xa-ref-lower-rec` over each type argument of a container annotation (a length index is kept as it is).
pub fn xa_ref_lower_rec_list(xs: Val, rtab: Val, tnames: Val, tps: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        xa_rev_prepend(acc, xs)
    } else {
        xa_ref_lower_rec_list(tail(xs), rtab, tnames, tps, cons(xa_ref_lower_rec(head(xs), rtab, tnames, tps), acc))
    }
}

/// Lowers the field types of a record form's items (`(:k T)`, `(:k :opt T)`), keeping `&open` and its row.
pub fn xa_ref_lower_rec_items(items: Val, rtab: Val, tnames: Val, tps: Val, acc: Val) -> Val {
    if pairp(items).is_none() {
        xa_rev_prepend(acc, items)
    } else if al_truthy(&(xa_rec_sym_is_p(head(items), "&open"))) {
        xa_rev_prepend(acc, items)
    } else if (pairp(head(items)) &&
        al_truthy(&(xa_asm_proper_list_p(head(items)))) &&
        (xa_list_len(head(items)) == 2)) {
        xa_ref_lower_rec_items(tail(items), rtab, tnames, tps, cons(vec![head(head(items)), xa_ref_lower_rec(nth(1, head(items)), rtab, tnames, tps)], acc))
    } else if (pairp(head(items)) &&
        al_truthy(&(xa_asm_proper_list_p(head(items)))) &&
        (xa_list_len(head(items)) == 3)) {
        xa_ref_lower_rec_items(tail(items), rtab, tnames, tps, cons(
            vec![
                head(head(items)),
                nth(1, head(items)),
                xa_ref_lower_rec(nth(2, head(items)), rtab, tnames, tps)
            ],
            acc
        ))
    } else {
        xa_ref_lower_rec_items(tail(items), rtab, tnames, tps, cons(head(items), acc))
    }
}

/// Audits the field specs of every record alias declaration under the alias's own scope, as alien-eval walks its
/// declarations (`xae-t12-sc-push-decl`): each refined `let`, `bind` or `lambda` nested in them takes the hygiene and
/// type-parameter checks (`xa-ref-hy-walk`), so `(type (R a) (record (:k (i64 p (let (((b (i64 a (> a 0))) p)) t)))))`
/// fails at its declaration, as the same spec in a generic definition does, and not only where `(R (list i64))` expands
/// it. `tn` carries no record alias table, so a field naming another record alias is left to that alias's own audit.
pub fn xa_ref_chk_rec_decls(forms: Val, rtab: Val, tn: Val) -> Val {
    if forms.is_none() {
        true
    } else if al_truthy(&(xa_ref_rec_alias_form_p(head(forms)))) {
        let _w = xa_ref_hy_walk(xa_ref_hy_push_spec(nth(2, head(forms)), cons(None, xa_ref_hdr_tpset(nth(1, head(forms)))), tn, None), rtab, tn);
        xa_ref_chk_rec_decls(tail(forms), rtab, tn)
    } else {
        xa_ref_chk_rec_decls(tail(forms), rtab, tn)
    }
}

/// Rejects an exported refined alias whose predicate reaches a name its module keeps private. The predicate is
/// expanded at every use site, and code outside the module may not name a non-exported symbol, so exporting `Even`
/// over a `def-` helper `even-p` compiled yet left `geo/Even` unusable everywhere outside `geo`. An exported record or
/// container alias takes the same check over the field and element specs its uses expand (`xa-ref-chk-exported-recs`).
pub fn xa_ref_chk_exported(forms: Val, names: Val, rtab: Val, tn: Val) -> Val {
    let pm = nth(1, xa_mod_find_privmeta(forms, None, None, None, None));
    if pm.is_none() {
        true
    } else {
        if al_truthy(&(xa_ref_chk_exported_loop(names, rtab, pm))) {
            xa_ref_chk_exported_recs(forms, rtab, tn, pm)
        } else {
            None
        }
    }
}

/// Worker of `xa-ref-chk-exported` over the unit's alias names; a top-level or private alias is exempt.
pub fn xa_ref_chk_exported_loop(names: Val, rtab: Val, pm: Val) -> Val {
    if names.is_none() {
        true
    } else {
        let nm = string_downcase(head(names));
        let sl = xa_mod_last_slash(nm, 0, -1);
        let hit = if ((sl < 0) || (!((xa_mod_priv_hit(nm, pm)).is_none()))) {
            None
        } else {
            xa_ref_priv_hit(vec![xa_sb_get_val(head(names), rtab)], pm)
        };
        if hit.is_none() {
            xa_ref_chk_exported_loop(tail(names), rtab, pm)
        } else {
            xa_ref_exported_err(nm, hit)
        }
    }
}

/// Raises the diagnostic for exported alias `nm` reaching the private `(name . module)` symbol `hit`.
pub fn xa_ref_exported_err(nm: Val, hit: Val) -> Val {
    let pn = head(hit);
    let psl = xa_mod_last_slash(pn, 0, -1);
    let mem = if (psl < 0) {
        pn
    } else {
        (&pn[(psl + 1)..pn.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    };
    panic!("{}", concat("Module error: exported refined type alias ", concat(nm, concat(" calls private symbol ", concat(mem, concat(" of module ", concat(tail(hit), concat("; export ", concat(mem, " or keep the alias private")))))))));
}

/// Rejects an exported record alias or container alias whose field or element specs reach a name its module keeps private
/// (`xa-ref-rec-reach`), as `xa-ref-chk-exported-loop` rejects a refined alias: every use outside the module expands
/// them, so `(type Cfg (record (:port (i64 p (pos-p p)))))` over a `def-` helper `pos-p` failed "symbol pos-p is not
/// exported" in every single-unit build while `--xao-cache` and alien-eval called the private helper from outside the
/// module, and an exported `(type Evens (vec PrivEven))` or `(:v (vec PrivEven))` field went unaudited.
pub fn xa_ref_chk_exported_recs(forms: Val, rtab: Val, tn: Val, pm: Val) -> Val {
    if forms.is_none() {
        true
    } else if (al_truthy(&(xa_ref_rec_alias_form_p(head(forms)))) ||
        al_truthy(&(xa_ref_ctr_alias_form_p(head(forms), rtab)))) {
        let f = head(forms);
        let nm = xa_ref_type_form_name(nth(1, f));
        let hit = if ((xa_mod_last_slash(nm, 0, -1) < 0) || (!((xa_mod_priv_hit(nm, pm)).is_none()))) {
            None
        } else {
            xa_ref_priv_hit(xa_ref_rec_reach(vec![nth(2, f)], None, rtab, tn, xa_ref_hdr_tpset(nth(1, f)), None, 0), pm)
        };
        if hit.is_none() {
            xa_ref_chk_exported_recs(tail(forms), rtab, tn, pm)
        } else {
            xa_ref_exported_err(nm, hit)
        }
    } else {
        xa_ref_chk_exported_recs(tail(forms), rtab, tn, pm)
    }
}

/// True for a `(type Name T)` declaration of a container alias the table of `rtab` keeps (`xa-ref-collect-ctr-aliases`).
pub fn xa_ref_ctr_alias_form_p(f: Val, rtab: Val) -> Val {
    if pairp(f) {
        if symbolp(head(f)) {
            if (xa_ref_low2(head(f)) == "type") {
                if al_truthy(&(xa_asm_proper_list_p(f))) {
                    (
                        (xa_list_len(f) == 3) &&
                        (
                            symbolp(nth(1, f)) &&
                            (
                                (!((nth(1, f)).is_none())) &&
                                (!((xa_sb_get_val(xa_ref_low(nth(1, f)), xa_sb_get_val(" ?ctralias", rtab))).is_none()))
                            )
                        )
                    )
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

/// The code a record or container type's check expands, as a list of predicate trees: the predicates of each refinement
/// spec among its field, key and element types plus the levels of its refined alias base, the levels of each refined
/// alias field type, and those of every record alias (`xa-rec-refine-target`) and container alias a field or element
/// names, each alias expanded once (at most 512 steps); a container's key and element types are read in turn.
pub fn xa_ref_rec_reach(todo: Val, seen: Val, rtab: Val, tn: Val, tps: Val, acc: Val, n: Val) -> Val {
    if (todo.is_none() || (n > 512)) {
        acc
    } else {
        let u = head(xa_ref_unwrap_opt(head(todo), 0));
        let rt = if al_truthy(&(xa_rec_type_p(u))) {
            None
        } else {
            xa_rec_refine_target(u, xa_sb_get_val(" ?recalias", rtab))
        };
        let key = xa_ref_low2((if pairp(u) { head(u) } else { u }));
        let ct = if ((!rt.is_none()) || symbolp(u).is_none() || (!((xa_sb_has_p(key, tps)).is_none()))) {
            None
        } else {
            xa_sb_get_val(key, xa_sb_get_val(" ?ctralias", rtab))
        };
        if (al_truthy(&(xa_rec_type_p(u))) || (!((xa_ref_ctr_elems(u, tn)).is_none()))) {
            xa_ref_rec_reach(xa_append_fast(xa_ref_type_kids(u, tn), tail(todo)), seen, rtab, tn, tps, acc, (n + 1))
        } else if (((!rt.is_none()) || (!ct.is_none())) && (!((xa_sb_has_p(key, seen)).is_none()))) {
            xa_ref_rec_reach(tail(todo), seen, rtab, tn, tps, acc, (n + 1))
        } else if (!rt.is_none()) {
            xa_ref_rec_reach(xa_append_fast(xa_ref_rec_leaves(vec![rt], None), tail(todo)), xa_avl_put(key, true, seen), rtab, tn, tps, acc, (n + 1))
        } else if (!ct.is_none()) {
            xa_ref_rec_reach(cons(ct, tail(todo)), xa_avl_put(key, true, seen), rtab, tn, tps, acc, (n + 1))
        } else if (xa_ref_spec_kind(u, tn, tps) == 2) {
            xa_ref_rec_reach(tail(todo), seen, rtab, tn, tps, cons(tail(tail(u)), cons(xa_sb_get_val(key, rtab), acc)), (n + 1))
        } else if (symbolp(u) && (!u.is_none())) {
            xa_ref_rec_reach(tail(todo), seen, rtab, tn, tps, cons(xa_sb_get_val(key, rtab), acc), (n + 1))
        } else {
            xa_ref_rec_reach(tail(todo), seen, rtab, tn, tps, acc, (n + 1))
        }
    }
}

/// First symbol of a tree that the module privacy map marks private, as its `(name . module)` hit, or nil.
pub fn xa_ref_priv_hit(stk: Val, pm: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        if pairp(x) {
            xa_ref_priv_hit(cons(head(x), cons(tail(x), tail(stk))), pm)
        } else if (symbolp(x) && (!x.is_none()) && (!((xa_mod_priv_hit(xa_ref_low(x), pm)).is_none()))) {
            xa_mod_priv_hit(xa_ref_low(x), pm)
        } else {
            xa_ref_priv_hit(tail(stk), pm)
        }
    }
}

/// `xa-ref-desugar` seeded with the sibling interface metas `ifm`, so an alias refined in another compilation unit
/// keeps its predicate here; a unit with foreign refinement marks always runs the pass, which also validates them.
/// Top-level forms are rewritten with the plain tables (`xa-ref-rw-top`); the lambda pass then reads the record aliases
/// with their field specs lowered and the record alias table in its type names (`xa-ref-build-tabs`), for the use-site
/// walk of those field specs (`xa-ref-hy-push-recal`).
pub fn xa_ref_desugar_if(forms: Val, ifm: Val) -> Val {
    let ft = xa_ref_foreign_tabs(ifm, None, None);
    if (head(ft).is_none() && tail(ft).is_none() && xa_ref_needs_p(forms).is_none()) {
        forms
    } else {
        let bt = xa_ref_build_tabs(forms, ft, xa_ref_foreign_tnames(ifm, None));
        let top = xa_ref_rw_top(forms, nth(0, bt), nth(1, bt), None);
        xa_mpat_ref_mark(
            xa_ref_ctr_add_helpers(xa_ref_rw_lams(top, nth(2, bt), nth(3, bt), None)),
            nth(0, bt)
        )
    }
}

/// True for the field-spec tail shapes `xa-mac-validate-fields` accepts: nothing, or exactly one refinement
/// predicate.
pub fn xa_ref_field_tail_ok_p(tl: Val) -> Val {
    (tl.is_none() || (pairp(tl) && (tail(tl).is_none() && pairp(head(tl)))))
}

/// Constructor parameter of one field spec, carrying the field invariant as an inline refinement so the
/// generated `make-<T>` gets a `requires` for every refined field.
pub fn xa_ref_mk_param(sp: Val) -> Val {
    if (pairp(sp) && pairp(tail(sp))).is_none() {
        xa_mac_field_name(sp)
    } else if xa_air_v_param_facts(sp).is_none() {
        vec![head(sp), nth(1, sp)]
    } else {
        vec![head(sp), nth(1, sp), xa_air_v_param_facts(sp)]
    }
}

/// Accessor return annotation of one field spec: a refined field returns `(T pred)`, which the contract lowering
/// turns into an `ensures` over `result`.
pub fn xa_ref_acc_ret(sp: Val) -> Val {
    let p = xa_air_v_param_facts(sp);
    if p.is_none() {
        nth(1, sp)
    } else {
        vec![nth(1, sp), xa_ref_bind_pred(p, head(sp), sym("result"))]
    }
}

/// Updater value parameter of one field spec: a refined field gives `<T>-with-<field>` a `requires` on the new
/// value under the updater's own binder name.
pub fn xa_ref_upd_param(sp: Val, vsym: Val) -> Val {
    let p = xa_air_v_param_facts(sp);
    if p.is_none() {
        vec![vsym, nth(1, sp)]
    } else {
        vec![vsym, nth(1, sp), xa_ref_bind_pred(p, head(sp), vsym)]
    }
}

/// Declared type name inside a `"struct:<name>"` tag, the spelling the encapsulation diagnostic names.
pub fn xa_ref_type_nm(v: Val) -> Val {
    if (stringp(v) && (v.len() >= 7) && al_truthy(&(string_eq_at(v, 0, "struct:")))) {
        (&v[7..v.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        v
    }
}

/// Rejects `vec-set` / `put` into a declared struct or ADT value, sealing the forgery hole that let a write
/// build a value of a declared type that its constructor would never produce. No caller is exempt: the
/// generated updater rebuilds the value through its constructor op instead of storing into it.
pub fn xa_ref_vecset_seal(hn: Val, name: Val) -> Val {
    panic!("{}", concat("Type error: ", concat(hn, concat(" cannot mutate or forge struct/ADT value of type ", concat(name, concat("; use constructor or ", concat(name, "-with-<field>")))))));
}

/// Declared struct or ADT name of one closed-union member, or nil when the member names no declared type.
pub fn xa_ref_union_mem_nm(m: Val, st0: Val) -> Val {
    let nm = (if (stringp(m) && al_truthy(&(xa_ref_prefix_p(m, "struct:")))) { (&m[7..m.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) } else { (if (pairp(m) && (head(m) == "g") && stringp(nth(1, m))) { nth(1, m) } else { None }) });
    if (nm.is_none() || (xa_sb_get_val(concat(" ?typmeta:", nm), st0)).is_none()) {
        None
    } else {
        nm
    }
}

/// Node budget of the write-seal type walk, so a pathological type code can never make the seal loop.
pub fn xa_ref_seal_lim() -> Val {
    4096
}

/// Direct children of a union-shaped type code: the member list of a closed union `("or" (m ...))`, both
/// sides of the two-sided join `("u" t1 t2)` that `pfold` and friends build, and the inner type of a
/// nullable `("?" t)`. Nil for every other type code, which the struct and ADT paths own.
pub fn xa_ref_union_parts(t0: Val) -> Val {
    if pairp(t0).is_none() {
        None
    } else if ((head(t0) == "or") && pairp(tail(t0)) && pairp(nth(1, t0))) {
        nth(1, t0)
    } else if ((head(t0) == "u") && pairp(tail(t0))) {
        tail(t0)
    } else if ((head(t0) == "?") && pairp(tail(t0))) {
        tail(t0)
    } else {
        None
    }
}

/// Seals the first declared struct or ADT reachable through the union wrappers of a written type, opening
/// `("or" ...)`, `("u" t1 t2)` and `("?" ...)` as it goes. A worklist rather than recursion, so a union
/// nested inside a union (a `pfold` accumulator joined with an optional, say) is opened to the same depth.
pub fn xa_ref_vecset_seal_stk(stk: Val, hn: Val, st0: Val, n: Val) -> Val {
    if stk.is_none() {
        true
    } else if (n > xa_ref_seal_lim()) {
        true
    } else {
        let m = head(stk);
        let nm = xa_ref_union_mem_nm(m, st0);
        if nm.is_none() {
            xa_ref_vecset_seal_stk(xa_append_fast(xa_ref_union_parts(m), tail(stk)), hn, st0, (n + 1))
        } else {
            xa_ref_vecset_seal(hn, nm)
        }
    }
}

/// Union entry point of the write seal; a non-union type is left to the struct and ADT paths.
pub fn xa_ref_vecset_or_seal(hn: Val, t0: Val, st0: Val) -> Val {
    xa_ref_vecset_seal_stk(xa_ref_union_parts(t0), hn, st0, 0)
}

/// Resolves one `!e` token of an alias body against the substitution map, returning the effect argument the
/// instantiation bound to it, or the token unchanged when the alias does not parameterize it.
pub fn xa_ta_sub_eff_tok(x: Val, submap: Val) -> Val {
    if symbolp(x).is_none() {
        x
    } else {
        let hit = xa_avl_get(string_downcase(x.to_string()), submap);
        if hit.is_none() {
            x
        } else {
            tail(hit)
        }
    }
}

/// Substitutes effect arguments into every item of an `(!c1 !e ...)` effect list, splicing a list-valued
/// argument in place and dropping `!pure` (the empty effect), which may not appear inside an effect list.
pub fn xa_ta_sub_eff_list(xs: Val, submap: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        reverse(acc)
    } else {
        let v = xa_ta_sub_eff_tok(head(xs), submap);
        if v.is_none() {
            xa_ta_sub_eff_list(tail(xs), submap, acc)
        } else if (symbolp(v) && (string_downcase(v.to_string()) == "!pure")) {
            xa_ta_sub_eff_list(tail(xs), submap, acc)
        } else if (pairp(v) && al_truthy(&(xa_asm_proper_list_p(v)))) {
            xa_ta_sub_eff_list(tail(xs), submap, xa_rev_prepend(v, acc))
        } else {
            xa_ta_sub_eff_list(tail(xs), submap, cons(v, acc))
        }
    }
}

/// Substitutes the instantiated effect arguments into the `eff` slot of a `(fn (A ...) R eff)` inside a type
/// alias body, so `(type (Handler !e) (fn (i64) i64 !e))` expands to `(fn (i64) i64 !pure)` at `(Handler !pure)`
/// and to `(fn (i64) i64 !io)` at `(Handler !io)`. Without it the alias leaves an out-of-scope `!e` behind,
/// which both rejects legitimate parameters and silently casts an effectful callback to a pure one.
pub fn xa_ta_sub_eff(eff: Val, submap: Val) -> Val {
    if submap.is_none() {
        eff
    } else {
        let r = (if symbolp(eff) { xa_ta_sub_eff_tok(eff, submap) } else { (if (pairp(eff) && al_truthy(&(xa_asm_proper_list_p(eff)))) { {
            let l = xa_ta_sub_eff_list(eff, submap, None);
            if l.is_none() {
                sym("!pure")
            } else {
                l
            }
        } } else { eff }) });
        if al_truthy(&(xa_fn_eff_syntax_p(r))) {
            r
        } else {
            panic!("{}", "Type error: a type alias effect parameter needs an effect argument");
        }
    }
}

/// Fast pre-scan checking whether an expression tree contains any `__xa_contract_assert` or `__xa_contract_check`
/// marker. The worklist holds element forms only, so a list tail such as the `(quasiquote ...)` of
/// `(list quasiquote (let ...))` is never read as a form and skipped with the marker inside it.
pub fn xa_ref_has_assert_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)).is_none() {
        xa_ref_has_assert_p(tail(stk))
    } else {
        let x = head(stk);
        let rem = tail(stk);
        let hd = head(x);
        if (al_eq(hd, sym("quote")) || al_eq(hd, sym("quasiquote"))) {
            xa_ref_has_assert_p(rem)
        } else if (al_eq(hd, sym("__xa_contract_assert")) || al_eq(hd, sym("__xa_contract_check"))) {
            true
        } else if (symbolp(hd) && (!hd.is_none()) && (xa_ref_lam_head_kind(hd) == 1)) {
            xa_ref_has_assert_p(rem)
        } else {
            let rem1 = xa_ref_lam_push_spine(tail(x), rem);
            xa_ref_has_assert_p((if pairp(hd) { cons(hd, rem1) } else { rem1 }))
        }
    }
}

/// Explicit-stack post-order walk lowering every `(__xa_contract_assert pred msg)` marker to an active
/// `(if pred nil (__xa_contract_fail msg))` check when `check-p` is non-nil, or erasing it to `nil` otherwise, and
/// every `__xa_contract_check` write-check marker through `xa-ref-lower-check`. `elem` marks an element form: only one
/// is a quoted datum or a marker, never a list tail.
pub fn xa_ref_lower_assert_ev(x: Val, check_p: Val, elem: Val, kstk: Val) -> Val {
    if pairp(x).is_none() {
        xa_ref_lower_assert_cont(x, check_p, kstk)
    } else if (al_truthy(&(elem)) &&
        symbolp(head(x)) &&
        al_truthy(&(xa_str_in(xa_ref_low(head(x)), "quote", "quasiquote")))) {
        xa_ref_lower_assert_cont(x, check_p, kstk)
    } else {
        xa_ref_lower_assert_ev(head(x), check_p, true, cons(vec![0, tail(x), elem], kstk))
    }
}

/// Continuation machine of `xa-ref-lower-assert-ev`, rewriting completed `__xa_contract_assert` and
/// `__xa_contract_check` element nodes.
pub fn xa_ref_lower_assert_cont(val: Val, check_p: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        if (head(fr) == 0) {
            xa_ref_lower_assert_ev(nth(1, fr), check_p, None, cons(vec![1, val, nth(2, fr)], rem))
        } else {
            let node = cons(nth(1, fr), val);
            let out = (if (al_truthy(&(nth(2, fr))) &&
                symbolp(head(node)) &&
                (head(node).to_string() == "__xa_contract_assert") &&
                pairp(tail(node)) &&
                pairp(tail(tail(node)))) { if al_truthy(&(check_p)) {
                vec![sym("if"), nth(1, node), None, vec![sym("__xa_contract_fail"), nth(2, node)]]
            } else {
                None
            } } else { (if (al_truthy(&(nth(2, fr))) &&
                symbolp(head(node)) &&
                (head(node).to_string() == "__xa_contract_check") &&
                al_truthy(&(xa_asm_proper_list_p(node))) &&
                (xa_list_len(node) == 5)) { xa_ref_lower_check(node, check_p) } else { node }) });
            xa_ref_lower_assert_cont(out, check_p, rem)
        }
    }
}

/// Lowers one `(__xa_contract_check expr var pred msg)` write-check marker: under `--check-contracts` the value is
/// bound once to `var` and returned only when `pred` holds, otherwise the marker erases to `expr` itself.
pub fn xa_ref_lower_check(node: Val, check_p: Val) -> Val {
    if al_truthy(&(check_p)) {
        vec![
            sym("let"),
            vec![vec![nth(2, node), nth(1, node)]],
            vec![sym("if"), nth(3, node), nth(2, node), vec![sym("__xa_contract_fail"), nth(4, node)]]
        ]
    } else {
        nth(1, node)
    }
}

/// Entry point lowering `__xa_contract_assert` markers inside `x` only when the fast pre-scan finds one.
pub fn xa_ref_lower_asserts(x: Val, check_p: Val) -> Val {
    if al_truthy(&(xa_ref_has_assert_p(vec![x]))) {
        xa_ref_lower_assert_ev(x, check_p, true, None)
    } else {
        x
    }
}

/// `xa-ref-lower-asserts` over each expression of a contract clause list (`requires`, `ensures`, `decreases` and the
/// inline parameter and return refinements folded into them), in order. A refined typed `let` or `bind` inside a
/// contract, or inside an alias predicate a contract carries, leaves its marker there: lowering only the body spliced
/// the bare marker into every `--check-contracts` build ("Unbound variable: __xa_contract_assert").
pub fn xa_ref_lower_assert_list(xs: Val, check_p: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        xa_rev_prepend(acc, xs)
    } else {
        xa_ref_lower_assert_list(tail(xs), check_p, cons(xa_ref_lower_asserts(head(xs), check_p), acc))
    }
}

/// Parses a decimal non-negative integer string `s` starting at `idx`, returning the integer value.
pub fn xa_parse_uint_str(s: Val, idx: Val, acc: Val) -> Val {
    if (idx >= s.len()) {
        acc
    } else {
        let c = (char_code((&s[idx..(idx + 1)] /* approximate: byte-string sub, panics off a UTF-8 boundary */)) - 48);
        if ((c >= 0) && (c <= 9)) {
            xa_parse_uint_str(s, (idx + 1), ((acc * 10) + c))
        } else {
            acc
        }
    }
}

