// [Alien pure view (rust) | 146 fns, 0 structs | 0 effectful]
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

/// Lowercased name of a non-nil symbol, or "" for anything else.
// local
fn xan_t18a_nm(x: Val) -> String {
    if (symbolp(x) && (!x.is_none())) {
        string_downcase(x.to_string())
    } else {
        ""
    }
}

/// True for one of the four reserved optional-binding form names.
pub fn xan_t18a_bform_p(x: Val) -> bool {
    let s = xan_t18a_nm(x);
    ((s == "if-some") || ((s == "when-some") || ((s == "if-match") || (s == "when-match"))))
}

/// A bindable variable of a binding form: a name symbol that is not a keyword.
// local
fn xan_t18a_var_p(x: Val) -> bool {
    (if al_truthy(&(xan_name_sym_p(x))) { (!al_truthy(&(xan_t15_kw_p(x)))) } else { None })
}

/// Shallow scan for a symbol spelling the reserved `__xt18a_` prefix; quoted data is skipped.
// local
fn xan_t18a_find_res(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)) {
        if al_eq(head(head(stk)), sym("quote")) {
            xan_t18a_find_res(tail(stk))
        } else {
            xan_t18a_find_res(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
        }
    } else if al_truthy(&(xan_str_contains_p(xan_t18a_nm(head(stk)), "__xt18a_"))) {
        head(stk)
    } else {
        xan_t18a_find_res(tail(stk))
    }
}

/// Fast path: does the program spell any Wave-T18A head (`record`, `:` or a binding form) outside quoted data?
// local
fn xan_t18a_present_p(stk: Val) -> bool {
    if stk.is_none() {
        None
    } else if pairp(head(stk)) {
        if al_eq(head(head(stk)), sym("quote")) {
            xan_t18a_present_p(tail(stk))
        } else {
            xan_t18a_present_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
        }
    } else if al_truthy(&({
        let s = xan_t18a_nm(head(stk));
        if (s == "record") {
            true
        } else {
            (if (s == ":") { true } else { xan_t18a_bform_p(head(stk)) })
        }
    })) {
        true
    } else {
        xan_t18a_present_p(tail(stk))
    }
}

/// Wave-T18A pre-pass entry: reject reserved spellings, then validate and lower every form.
pub fn xan_t18a_desugar(forms: Val) -> Val {
    let rs = xan_t18a_find_res(vec![forms]);
    if (!rs.is_none()) {
        cons(None, concat("Reserved verifier name is not allowed in source: ", rs.to_string()))
    } else if (!al_truthy(&(xan_t18a_present_p(vec![forms])))) {
        cons(true, xan_t18a_adt_pass(forms, xan_t18a_variants(forms, HashMap::new())))
    } else {
        xan_let_ok(
            (fs(xan_t18a_dx_list(forms, 0, None)))(),
            cons(true, xan_t18a_adt_pass(fs, xan_t18a_variants(fs, HashMap::new())))
        )
    }
}

/// Rewrite every element of a list at gensym depth `d`.
// local
fn xan_t18a_dx_list(xs: Val, d: i64, acc: Val) -> Val {
    if (!pairp(xs)) {
        cons(true, xan_append_fast(reverse(acc), xs))
    } else {
        xan_let_ok((e(xan_t18a_dx(head(xs), d)))(), xan_t18a_dx_list(tail(xs), d, cons(e, acc)))
    }
}

/// Name a definition form binds, or nil.
// local
fn xan_t18a_def_name(e: Val) -> Val {
    if (!pairp(tail(e))) {
        None
    } else if pairp(head(tail(e))) {
        head(head(tail(e)))
    } else {
        head(tail(e))
    }
}

/// Rewrite one expression: binding forms are lowered, `match` arms re-encoded, `case` datums and quoted data kept.
// local
fn xan_t18a_dx(e: Val, d: i64) -> Val {
    if (!(pairp(e) && al_truthy(&(xan_proper_list_p(e))))) {
        cons(true, e)
    } else if al_eq(head(e), sym("quote")) {
        cons(true, e)
    } else if al_truthy(&(xan_t18a_bform_p(head(e)))) {
        xan_let_ok((lo(xan_t18a_lower_bform(e, d)))(), xan_t18a_dx(lo, al_wrap((d + 1))))
    } else if ((al_truthy(&(xan_def_head_p(head(e)))) || al_eq(head(e), sym("defmacro"))) &&
        al_truthy(&(xan_t18a_bform_p(xan_t18a_def_name(e))))) {
        cons(None, concat("Cannot redefine builtin/special op '", xan_t18a_nm(xan_t18a_def_name(e)), "'"))
    } else if al_eq(head(e), sym("match")) {
        xan_t18a_dx_match(e, d)
    } else if (al_eq(head(e), sym("case")) && pairp(tail(e))) {
        xan_let_ok(
            (k(xan_t18a_dx(head(tail(e)), d)))(cls(xan_t18a_dx_case(tail(tail(e)), d, None))),
            cons(true, cons(sym("case"), cons(k, cls)))
        )
    } else if al_eq(head(e), sym("->>")) {
        let bad = xan_t18a_bad_step(tail(e));
        if bad.is_none() {
            xan_t18a_dx_list(e, d, None)
        } else {
            cons(None, concat("Invalid ->> step: ", format_sexp(bad)))
        }
    } else {
        xan_t18a_dx_list(e, d, None)
    }
}

/// `case` clauses: datums verbatim, bodies rewritten.
// local
fn xan_t18a_dx_case(cls: Val, d: i64, acc: Val) -> Val {
    if (!pairp(cls)) {
        cons(true, reverse(acc))
    } else if (!(pairp(head(cls)) && al_truthy(&(xan_proper_list_p(head(cls)))))) {
        xan_t18a_dx_case(tail(cls), d, cons(head(cls), acc))
    } else {
        xan_let_ok(
            (b(xan_t18a_dx_list(tail(head(cls)), d, None)))(),
            xan_t18a_dx_case(tail(cls), d, cons(cons(head(head(cls)), b), acc))
        )
    }
}

/// First `->>` step headed by a binding form (a bad thread head, like every other special form), or nil.
// local
fn xan_t18a_bad_step(steps: Val) -> Val {
    if (!pairp(steps)) {
        None
    } else if (al_truthy(&(xan_t18a_bform_p(head(steps)))) ||
        (pairp(head(steps)) && al_truthy(&(xan_t18a_bform_p(head(head(steps))))))) {
        head(steps)
    } else {
        xan_t18a_bad_step(tail(steps))
    }
}

/// Gensym `__xt18a_g<d>_<i>`: depth-indexed so a nested form never captures an outer one's temporaries.
// local
fn xan_t18a_gs(d: i64, i: i64) -> Val {
    string_to_symbol(concat("__xt18a_g", d.to_string(), "_", i.to_string()))
}

/// Validate one binding-list entry `(x e)` or `((x T) e)`.
// local
fn xan_t18a_bind_ok_p(b: Val) -> bool {
    if pairp(b) {
        if al_truthy(&(xan_proper_list_p(b))) {
            if (xan_proper_list_len(b) == 2) {
                al_or(
                    xan_t18a_var_p(head(b)),
                    || if pairp(head(b)) {
                        if al_truthy(&(xan_proper_list_p(head(b)))) {
                            (if (xan_proper_list_len(head(b)) == 2) { xan_t18a_var_p(head(head(b))) } else { None })
                        } else {
                            None
                        }
                    } else {
                        None
                    }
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
}

/// Parse the binding part of `if-some` / `when-some` into a list of `(lhs e)` entries, or an error.
// local
fn xan_t18a_parse_binds(b: Val, who: String) -> Val {
    let msg = concat(who, ": expected (var expr) or ((var expr) ...) with valid variable symbols");
    if (!(pairp(b) && al_truthy(&(xan_proper_list_p(b))))) {
        cons(None, msg)
    } else if symbolp(head(b)) {
        if al_truthy(&(xan_t18a_bind_ok_p(b))) {
            cons(true, vec![b])
        } else {
            cons(None, msg)
        }
    } else if al_truthy(&(xan_list_all_p(
        (|x| {
            xan_t18a_bind_ok_p(x)
        }),
        b
    ))) {
        cons(true, b)
    } else {
        cons(None, msg)
    }
}

/// `(if (null g1) dflt (if (null g2) dflt ... inner))` over a list of gensyms.
// local
fn xan_t18a_nest(gs: Val, dflt: Val, inner: Val) -> Val {
    if gs.is_none() {
        inner
    } else {
        vec![sym("if"), vec![sym("null"), head(gs)], dflt, xan_t18a_nest(tail(gs), dflt, inner)]
    }
}

/// `let*` binding each user binder (exactly as written, typed or not) to its gensym, matching compiler `xa-mpat-if-some`.
// local
fn xan_t18a_user_let(bs: Val, gs: Val, body: Val) -> Val {
    vec![sym("let*"), xan_t18a_zip_binds(bs, gs, None), body]
}

/// Pair binders with gensyms: `((lhs1 g1) ...)`.
// local
fn xan_t18a_zip_binds(bs: Val, gs: Val, acc: Val) -> Val {
    if (bs.is_none() || gs.is_none()) {
        reverse(acc)
    } else {
        xan_t18a_zip_binds(tail(bs), tail(gs), cons(vec![head(head(bs)), head(gs)], acc))
    }
}

/// Lower `(if-some binds then else)`: one else, no capture, every binder re-narrowed before `then` (exact: a later
/// gensym is non-nil only when every earlier one was).
// local
fn xan_t18a_lower_some(bs: Val, then: Val, els: Val, d: i64) -> Val {
    let gs = xan_t18a_gens(xan_proper_list_len(bs), d, 0, None);
    let inits = xan_t18a_inits_full(bs, gs, None, None);
    let last_g = head(reverse(gs));
    let body = xan_t18a_nest(reverse(tail(reverse(gs))), els, xan_t18a_user_let(bs, gs, then));
    vec![sym("let*"), inits, vec![sym("if"), vec![sym("null"), last_g], els, body]]
}

/// Gensyms g0 .. g(n-1) at depth `d`.
// local
fn xan_t18a_gens(n: i64, d: i64, i: i64, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xan_t18a_gens(n, d, al_wrap((i + 1)), cons(xan_t18a_gs(d, i), acc))
    }
}

/// Initializers with each earlier binder in scope: `(gi (if (null g1) nil ... (let ((b1 g1) ...) ei)))`.
// local
fn xan_t18a_inits_full(bs: Val, gs: Val, pbs: Val, acc: Val) -> Val {
    if bs.is_none() {
        reverse(acc)
    } else {
        let pgs = xan_t18a_taken(gs, xan_proper_list_len(pbs));
        let e = head(tail(head(bs)));
        let init = if pbs.is_none() {
            e
        } else {
            xan_t18a_nest(pgs, None, xan_t18a_user_let(reverse(pbs), pgs, e))
        };
        xan_t18a_inits_full(tail(bs), gs, cons(head(bs), pbs), cons(vec![nth(xan_proper_list_len(pbs), gs), init], acc))
    }
}

/// First `n` elements of a list.
// local
fn xan_t18a_taken(xs: Val, n: i64) -> Val {
    if ((n <= 0) || (!pairp(xs))) {
        None
    } else {
        cons(head(xs), xan_t18a_taken(tail(xs), al_wrap((n - 1))))
    }
}

/// `(progn body ...)` or nil for an empty body.
// local
fn xan_t18a_progn(body: Val) -> Val {
    if body.is_none() {
        None
    } else {
        cons(sym("progn"), body)
    }
}

/// Lower one binding form (contract section 5), with the expander's diagnostics.
// local
fn xan_t18a_lower_bform(e: Val, d: i64) -> Val {
    let s = xan_t18a_nm(head(e));
    let n = xan_proper_list_len(e);
    if (s == "if-some") {
        if (n < 3) {
            cons(None, "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols")
        } else if (n > 4) {
            cons(None, "if-some: expected at most 1 else expression")
        } else {
            xan_let_ok(
                (bs(xan_t18a_parse_binds(nth(1, e), "if-some")))(),
                cons(true, xan_t18a_lower_some(bs, nth(2, e), (if (n == 4) { nth(3, e) } else { None }), d))
            )
        }
    } else if (s == "when-some") {
        if (n < 2) {
            cons(None, "when-some: expected (var expr) or ((var expr) ...) with valid variable symbols")
        } else {
            xan_let_ok(
                (bs(xan_t18a_parse_binds(nth(1, e), "when-some")))(),
                cons(true, xan_t18a_lower_some(bs, xan_t18a_progn(tail(tail(e))), None, d))
            )
        }
    } else if (s == "if-match") {
        if ((n < 4) || (n > 5)) {
            cons(None, "if-match: expected (if-match pattern expr then [else])")
        } else {
            cons(
                true,
                vec![
                    sym("match"),
                    nth(2, e),
                    vec![nth(1, e), nth(3, e)],
                    vec![sym("_"), (if (n == 5) { nth(4, e) } else { None })]
                ]
            )
        }
    } else {
        if (n < 3) {
            cons(None, "when-match: expected (when-match pattern expr body ...)")
        } else {
            cons(
                true,
                vec![
                    sym("match"),
                    nth(2, e),
                    vec![nth(1, e), xan_t18a_progn(tail(tail(tail(e))))],
                    vec![sym("_"), None]
                ]
            )
        }
    }
}

/// Pattern rewrite result: `(vec t pattern defaults)` with defaults in written order, or `(vec nil msg nil)`.
// local
fn xan_t18a_pr(p: Val, ds: Val) -> Val {
    vec![true, p, ds]
}

/// Failure result of the pattern rewrite.
// local
fn xan_t18a_pbad(msg: String) -> Val {
    vec![None, msg, None]
}

/// The malformed-field diagnostic.
// local
fn xan_t18a_bad_field(it: Val) -> Val {
    xan_t18a_pbad(concat("Match error: malformed record field pattern ", format_sexp(it), ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"))
}

/// The pun / defaulted-binder diagnostic for a `t` or `nil` binder.
// local
fn xan_t18a_tnil_err(it: Val, k: String, nm: String) -> Val {
    xan_t18a_pbad(concat("Match error: record pattern pun ", format_sexp(it), " cannot bind ", nm, "; write (", k, " name)"))
}

/// `t` or `nil` (also spelled as symbols), the literals that may never bind.
// local
fn xan_t18a_tnil_p(x: Val) -> bool {
    (x.is_none() || (al_eq(x, true) || ((xan_t18a_nm(x) == "t") || (xan_t18a_nm(x) == "nil"))))
}

/// Split record items into `(fields . open-p)`, or nil when an `&open` is not last.
// local
fn xan_t18a_rec_items(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(reverse(acc), None)
    } else if (xan_t18a_nm(head(xs)) == "&open") {
        if tail(xs).is_none() {
            cons(reverse(acc), true)
        } else {
            None
        }
    } else {
        xan_t18a_rec_items(tail(xs), cons(head(xs), acc))
    }
}

/// Parse one field item into `(vec t (key mode sub dflt))` (mode `req`, `opt` or `dflt`), or a failure.
// local
fn xan_t18a_parse_field(it: Val) -> Val {
    if (!(pairp(it) && al_truthy(&(xan_proper_list_p(it))))) {
        xan_t18a_bad_field(it)
    } else {
        let k = head(it);
        let ks = xan_t18a_nm(k);
        let n = xan_proper_list_len(it);
        let opt2 = ((n >= 2) && (xan_t18a_nm(nth(1, it)) == ":opt"));
        if (!al_truthy(&(xan_t15_kw_p(k)))) {
            xan_t18a_pbad(concat("Match error: record pattern key must be a keyword symbol, got ", format_sexp(k)))
        } else if (n == 1) {
            let nm = (&ks[1..ks.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            if ((nm == "t") || (nm == "nil")) {
                xan_t18a_tnil_err(it, ks, nm)
            } else {
                vec![true, vec![ks, sym("req"), string_to_symbol(nm), None], None]
            }
        } else if ((n == 2) && (!al_truthy(&(opt2)))) {
            vec![true, vec![ks, sym("req"), nth(1, it), None], None]
        } else if ((n == 3) && al_truthy(&(opt2))) {
            vec![true, vec![ks, sym("opt"), nth(2, it), None], None]
        } else if ((n == 4) && al_truthy(&(opt2))) {
            let x = nth(2, it);
            if al_truthy(&(xan_t18a_tnil_p(x))) {
                xan_t18a_tnil_err(it, ks, (if x.is_none() { "nil" } else { xan_t18a_nm(x) }))
            } else if symbolp(x) {
                vec![true, vec![ks, sym("dflt"), x, nth(3, it)], None]
            } else {
                xan_t18a_pbad(concat("Match error: record pattern default for ", ks, " needs a binder or _ (a refutable pattern cannot follow a default)"))
            }
        } else {
            xan_t18a_bad_field(it)
        }
    }
}

/// A literal sub-pattern of a record field becomes a class test followed by the literal, the same runtime test,
/// so the model never compares an unvalidated map value against a literal directly.
// local
fn xan_t18a_lit_lower(p: Val) -> Val {
    if stringp(p) {
        vec![sym("__xt18a_ty"), vec![sym("quote"), sym("str")], p]
    } else if numberp(p) {
        vec![
            sym("__xt18a_ty"),
            vec![
                sym("quote"),
                (if ((p >= xan_fx_min()) && (p <= xan_fx_max())) { sym("i64") } else { sym("int") })
            ],
            p
        ]
    } else if p.is_none() {
        vec![sym("__xt18a_ty"), vec![sym("quote"), None], sym("_")]
    } else if al_eq(p, true) {
        vec![sym("__xt18a_ty"), vec![sym("quote"), vec![sym("quote"), true]], sym("_")]
    } else if (pairp(p) && al_eq(head(p), sym("quote"))) {
        vec![sym("__xt18a_ty"), vec![sym("quote"), p], sym("_")]
    } else {
        p
    }
}

/// Rewrite the fields of one record pattern in written order, threading the arm's default list.
// local
fn xan_t18a_rw_fields(its: Val, inor: bool, seen: Val, ds: Val, acc: Val) -> Val {
    if its.is_none() {
        vec![true, reverse(acc), ds]
    } else {
        let fr = xan_t18a_parse_field(head(its));
        if (al_at(fr, 0)).is_none() {
            fr
        } else {
            let f = al_at(fr, 1);
            let k = nth(0, f);
            let mode = nth(1, f);
            if seen.contains_key(k) {
                xan_t18a_pbad(concat("Match error: duplicate record pattern key ", k))
            } else if (al_truthy(&(inor)) && al_eq(mode, sym("dflt"))) {
                xan_t18a_pbad("Match error: record pattern defaults are not allowed inside an or pattern")
            } else if al_eq(mode, sym("dflt")) {
                let enc = vec![
                    sym("__xt18a_f"),
                    vec![sym("quote"), vec![string_to_symbol(k), sym("dflt"), xan_proper_list_len(ds)]],
                    nth(2, f)
                ];
                xan_t18a_rw_fields(tail(its), inor, map_put(seen, k, true), xan_append_fast(ds, vec![nth(3, f)]), cons(enc, acc))
            } else {
                let sr = xan_t18a_rw_pat(nth(2, f), inor, ds);
                if (al_at(sr, 0)).is_none() {
                    sr
                } else {
                    xan_t18a_rw_fields(tail(its), inor, map_put(seen, k, true), al_at(sr, 2), cons(
                        vec![
                            sym("__xt18a_f"),
                            vec![sym("quote"), vec![string_to_symbol(k), mode, 0]],
                            xan_t18a_lit_lower(al_at(sr, 1))
                        ],
                        acc
                    ))
                }
            }
        }
    }
}

/// Rewrite a pattern: `(record ...)` and `(: p T)` get their reserved encodings, every other compound pattern
/// is rewritten argument by argument (an `or` marks its alternatives), literals and binders are kept.
// local
fn xan_t18a_rw_pat(p: Val, inor: bool, ds: Val) -> Val {
    let hn = (if (pairp(p) && al_truthy(&(xan_proper_list_p(p)))) { xan_t18a_nm(head(p)) } else { "" });
    if (hn == "") {
        xan_t18a_pr(p, ds)
    } else if ((hn == "quote") || (hn == "__xa_vec_lit") || (hn == "__xan_float")) {
        xan_t18a_pr(p, ds)
    } else if (hn == "record") {
        let ir = xan_t18a_rec_items(tail(p), None);
        if ir.is_none() {
            xan_t18a_pbad("Match error: &open must end a record pattern")
        } else {
            let fr = xan_t18a_rw_fields(head(ir), inor, HashMap::new(), ds, None);
            if (al_at(fr, 0)).is_none() {
                fr
            } else {
                xan_t18a_pr(cons(
                    sym("__xt18a_rec"),
                    cons(
                        vec![sym("quote"), vec![(if al_truthy(&(tail(ir))) { sym("open") } else { sym("closed") })]],
                        al_at(fr, 1)
                    )
                ), al_at(fr, 2))
            }
        }
    } else if (hn == ":") {
        if (!(xan_proper_list_len(p) == 3)) {
            xan_t18a_pbad(concat("Match error: type pattern expects (: pattern type), got ", format_sexp(p)))
        } else {
            let sr = xan_t18a_rw_pat(nth(1, p), inor, ds);
            if (al_at(sr, 0)).is_none() {
                sr
            } else {
                xan_t18a_pr(vec![sym("__xt18a_ty"), vec![sym("quote"), nth(2, p)], al_at(sr, 1)], al_at(sr, 2))
            }
        }
    } else {
        let ar = xan_t18a_rw_pat_list(tail(p), (if al_truthy(&(inor)) { inor } else { (hn == "or") }), ds, None);
        if (al_at(ar, 0)).is_none() {
            ar
        } else {
            xan_t18a_pr(cons(head(p), al_at(ar, 1)), al_at(ar, 2))
        }
    }
}

/// Rewrite a list of sub-patterns left to right.
// local
fn xan_t18a_rw_pat_list(ps: Val, inor: bool, ds: Val, acc: Val) -> Val {
    if ps.is_none() {
        vec![true, reverse(acc), ds]
    } else {
        let r = xan_t18a_rw_pat(head(ps), inor, ds);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t18a_rw_pat_list(tail(ps), inor, al_at(r, 2), cons(al_at(r, 1), acc))
        }
    }
}

/// Binder-like symbols of a rewritten pattern (every non-head symbol outside quoted data).
// local
fn xan_t18a_pat_syms(p: Val, acc: Val) -> Val {
    if (symbolp(p) && (!p.is_none())) {
        cons(p, acc)
    } else if (!(pairp(p) && al_truthy(&(xan_proper_list_p(p))))) {
        acc
    } else if al_eq(head(p), sym("quote")) {
        acc
    } else {
        xan_t18a_pat_syms_list(tail(p), acc)
    }
}

/// xan-t18a-pat-syms over a list.
// local
fn xan_t18a_pat_syms_list(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        xan_t18a_pat_syms_list(tail(ps), xan_t18a_pat_syms(head(ps), acc))
    }
}

/// First symbol of an expression (outside quoted data) that is in `names`, or nil.
// local
fn xan_t18a_mentions(stk: Val, names: Val) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)) {
        if al_eq(head(head(stk)), sym("quote")) {
            xan_t18a_mentions(tail(stk), names)
        } else {
            xan_t18a_mentions(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), names)
        }
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        (!(al_eq(head(stk), sym("_")))) &&
        al_truthy(&(member(head(stk), names)))) {
        head(stk)
    } else {
        xan_t18a_mentions(tail(stk), names)
    }
}

/// True for a rewritten record or type pattern head.
pub fn xan_t18a_new_pat_p(p: Val) -> bool {
    (pairp(p) && (al_eq(head(p), sym("__xt18a_rec")) || al_eq(head(p), sym("__xt18a_ty"))))
}

/// Rewrite one match clause, returning `(vec t clause typed-p)`: the pattern is re-encoded, the guard and body
/// rewritten, and the arm's defaults moved into a synthetic `:when (__xt18a_dg (__xt18a_ds d ...) guard)`.
// local
fn xan_t18a_dx_arm(cl: Val, d: i64) -> Val {
    let sr = xan_split_match_clause(cl);
    if (al_at(sr, 0)).is_none() {
        vec![true, cl, None]
    } else {
        let pr = xan_t18a_rw_pat(al_at(sr, 1), None, None);
        if (al_at(pr, 0)).is_none() {
            pr
        } else {
            let ds = al_at(pr, 2);
            let hit = xan_t18a_mentions(vec![ds], xan_t18a_pat_syms(al_at(pr, 1), None));
            if (!hit.is_none()) {
                xan_t18a_pbad(concat("Unmodelled record pattern default: a default names ", hit.to_string(), ", a binder of its own arm (a default sees only the scope enclosing the match)"))
            } else {
                xan_t18a_arm_out(al_at(pr, 1), ds, sr, d)
            }
        }
    }
}

/// Rewrite the guard, body and defaults of a clause and assemble it.
// local
fn xan_t18a_arm_out(pat: Val, ds: Val, sr: Val, d: i64) -> Val {
    let gr = (if al_truthy(&(al_at(sr, 2))) { xan_t18a_dx(al_at(sr, 3), d) } else { cons(true, true) });
    let br = xan_t18a_dx_list(al_at(sr, 4), d, None);
    let dr = xan_t18a_dx_list(ds, d, None);
    if head(gr).is_none() {
        vec![None, tail(gr), None]
    } else if head(br).is_none() {
        vec![None, tail(br), None]
    } else if head(dr).is_none() {
        vec![None, tail(dr), None]
    } else {
        let g = (if (!ds.is_none()) { vec![sym("__xt18a_dg"), cons(sym("__xt18a_ds"), tail(dr)), tail(gr)] } else { (if al_truthy(&(al_at(sr, 2))) { tail(gr) } else { None }) });
        vec![
            true,
            if g.is_none() {
                cons(pat, tail(br))
            } else {
                cons(pat, cons(sym(":when"), cons(g, tail(br))))
            },
            xan_t18a_new_pat_p(pat)
        ]
    }
}

/// Rewrite every arm; a typed match (a top-level record or type arm) gains the `__xt18a_end` arm that models its
/// runtime `Match failure` fallthrough.
// local
fn xan_t18a_dx_arms(cls: Val, d: i64, typed: bool, acc: Val) -> Val {
    if (!pairp(cls)) {
        cons(
            true,
            reverse((if al_truthy(&(typed)) { cons(vec![sym("__xt18a_end"), None], acc) } else { acc }))
        )
    } else {
        let r = xan_t18a_dx_arm(head(cls), d);
        if (al_at(r, 0)).is_none() {
            cons(None, al_at(r, 1))
        } else {
            xan_t18a_dx_arms(tail(cls), d, (if al_truthy(&(typed)) { typed } else { al_at(r, 2) }), cons(al_at(r, 1), acc))
        }
    }
}

/// `match`: scrutinee and arms rewritten; the top-level literal arms of a typed match become class tests followed
/// by the literal (the same runtime test), so a `nil` or string arm also works on a union scrutinee.
// local
fn xan_t18a_dx_match(e: Val, d: i64) -> Val {
    if (!pairp(tail(e))) {
        cons(true, e)
    } else {
        xan_let_ok(
            (s(xan_t18a_dx(head(tail(e)), d)))(cls(xan_t18a_dx_arms(tail(tail(e)), d, None, None))),
            cons(
                true,
                cons(
                    sym("match"),
                    cons(
                        s,
                        if al_truthy(&(xan_t18a_typed_cls_p(cls))) {
                            xan_list_map(
                                (|cl| {
                                    xan_t18a_lower_top(cl)
                                }),
                                cls
                            )
                        } else {
                            cls
                        }
                    )
                )
            )
        )
    }
}

/// Variant name -> data type name over every `data` declaration of the program (module bodies included).
// local
fn xan_t18a_variants(forms: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else if (!(pairp(head(forms)) && pairp(tail(head(forms))))) {
        xan_t18a_variants(tail(forms), acc)
    } else if (xan_t18a_nm(head(head(forms))) == "module") {
        xan_t18a_variants(tail(forms), xan_t18a_variants(tail(tail(head(forms))), acc))
    } else if (xan_t18a_nm(head(head(forms))) == "data") {
        let dn = if pairp(head(tail(head(forms)))) {
            head(head(tail(head(forms))))
        } else {
            head(tail(head(forms)))
        };
        xan_t18a_variants(tail(forms), xan_t18a_put_variants(tail(tail(head(forms))), dn, acc))
    } else {
        xan_t18a_variants(tail(forms), acc)
    }
}

/// Record the variants of one data declaration.
// local
fn xan_t18a_put_variants(vs: Val, dn: Val, acc: Val) -> Val {
    if (!pairp(vs)) {
        acc
    } else if pairp(head(vs)) {
        xan_t18a_put_variants(tail(vs), dn, map_put(acc, head(head(vs)), dn))
    } else if symbolp(head(vs)) {
        xan_t18a_put_variants(tail(vs), dn, map_put(acc, head(vs), dn))
    } else {
        xan_t18a_put_variants(tail(vs), dn, acc)
    }
}

/// Data type of a top-level variant arm pattern, or nil.
// local
fn xan_t18a_arm_data(pat: Val, vars: Val) -> Val {
    if (symbolp(pat) && (!pat.is_none()) && vars.contains_key(pat)) {
        vars.get(pat)
    } else if (pairp(pat) && symbolp(head(pat)) && (!head(pat).is_none()) && vars.contains_key(head(pat))) {
        vars.get(head(pat))
    } else {
        None
    }
}

/// Typed by its variant arms (contract section 4): a `nil` arm beside variant arms, or variants of two data types.
// local
fn xan_t18a_adt_typed_p(cls: Val, vars: Val) -> bool {
    let ds = xan_t18a_filter((|x| {
        (!x.is_none())
    }), xan_t18a_map((|cl| {
        if pairp(cl) {
            xan_t18a_arm_data(head(cl), vars)
        } else {
            None
        }
    }), cls));
    if (!ds.is_none()) {
        al_or(
            xan_list_any_p(
                (|cl| {
                    (pairp(cl) && head(cl).is_none())
                }),
                cls
            ),
            || xan_list_any_p(
                (|d| {
                    (!(al_eq(d, head(ds))))
                }),
                ds
            )
        )
    } else {
        None
    }
}

/// Second pass over the rewritten program: matches typed by their variant arms gain the fallthrough arm, and in every
/// typed match a variant arm first tests its data type (so it reads from a value narrowed to that type).
// local
fn xan_t18a_adt_pass(e: Val, vars: Val) -> Val {
    if (!(pairp(e) && al_truthy(&(xan_proper_list_p(e))))) {
        e
    } else if al_eq(head(e), sym("quote")) {
        e
    } else if (al_eq(head(e), sym("match")) && pairp(tail(e))) {
        let cls = xan_t18a_map((|cl| {
            if pairp(cl) {
                cons(head(cl), xan_t18a_adt_pass(tail(cl), vars))
            } else {
                cl
            }
        }), tail(tail(e)));
        let typed = al_or(xan_t18a_typed_cls_p(cls), || xan_t18a_adt_typed_p(cls, vars));
        let cls2 = (if (!al_truthy(&(typed))) { cls } else { (if al_truthy(&(xan_t18a_typed_cls_p(cls))) { cls } else { xan_append_fast(
            xan_t18a_map((|cl| {
                xan_t18a_lower_top(cl)
            }), cls),
            vec![vec![sym("__xt18a_end"), None]]
        ) }) });
        cons(
            sym("match"),
            cons(
                xan_t18a_adt_pass(head(tail(e)), vars),
                if al_truthy(&(typed)) {
                    xan_t18a_map((|cl| {
                        xan_t18a_wrap_variant(cl, vars)
                    }), cls2)
                } else {
                    cls2
                }
            )
        )
    } else {
        xan_t18a_map((|x| {
            xan_t18a_adt_pass(x, vars)
        }), e)
    }
}

/// A variant arm of a typed match tests its data type first: `(__xt18a_ty (quote D) pattern)`.
// local
fn xan_t18a_wrap_variant(cl: Val, vars: Val) -> Val {
    let d = (if pairp(cl) { xan_t18a_arm_data(head(cl), vars) } else { None });
    if d.is_none() {
        cl
    } else {
        cons(vec![sym("__xt18a_ty"), vec![sym("quote"), d], head(cl)], tail(cl))
    }
}

/// Untyped map (the pre-pass walks arbitrary source data).
// local
fn xan_t18a_map(f: Val, xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else {
        cons(f(head(xs)), xan_t18a_map(f, tail(xs)))
    }
}

/// Lower the literal pattern of one clause (the `__xt18a_end` marker and non-literals are kept).
// local
fn xan_t18a_lower_top(cl: Val) -> Val {
    if (pairp(cl) && (!(al_eq(head(cl), sym("__xt18a_end"))))) {
        cons(xan_t18a_lit_lower(head(cl)), tail(cl))
    } else {
        cl
    }
}

/// Class of a type pattern's type: `fix` (i64 / fixnum), `int`, `num`, `float`, `str`, `sym`, `bool`, `nilc`,
/// `any`, `list`, `vec`, `map`, `(pk pred kind)` for packed vectors, `(symlit "s")`, `(nom kind)` for a declared
/// 0-arity struct or data type, `(rec kind)` for a structural record, `(opt C)` and `(or C ...)`. Returns
/// `(cons t class)`, or the fail-closed `Unmodelled type pattern <T>` / `Match error: type pattern cannot test <T>`.
pub fn xan_t18a_ty_class(ty: Val, genv: Val) -> Val {
    if ty.is_none() {
        cons(true, sym("nilc"))
    } else if symbolp(ty) {
        xan_t18a_ty_class_sym(ty, genv)
    } else if (!(pairp(ty) && al_truthy(&(xan_proper_list_p(ty))))) {
        xan_t18a_cannot(ty)
    } else {
        xan_t18a_ty_class_form(ty, genv)
    }
}

/// The fail-closed diagnostic of a type with no model in alien-verify.
// local
fn xan_t18a_unmod(ty: Val) -> Val {
    cons(None, concat("Unmodelled type pattern ", format_sexp(ty)))
}

/// The expander's diagnostic for a type with no runtime test.
// local
fn xan_t18a_cannot(ty: Val) -> Val {
    cons(None, concat("Match error: type pattern cannot test ", format_sexp(ty)))
}

/// Class of a bare type name.
// local
fn xan_t18a_ty_class_sym(ty: Val, genv: Val) -> Val {
    let s = xan_t18a_nm(ty);
    let tctx = xan_ge_tctx(genv);
    let tps = (if tctx.is_none() { HashMap::new() } else { al_at(tctx, 3) });
    let pk = xan_packed_vec_kind(s);
    if ((s == "i64") || (s == "fixnum")) {
        cons(true, sym("fix"))
    } else if ((s == "int") || (s == "integer")) {
        cons(true, sym("int"))
    } else if ((s == "num") || (s == "number")) {
        cons(true, sym("num"))
    } else if ((s == "f64") || (s == "float")) {
        cons(true, sym("float"))
    } else if ((s == "str") || (s == "string")) {
        cons(true, sym("str"))
    } else if ((s == "sym") || (s == "symbol")) {
        cons(true, sym("sym"))
    } else if ((s == "bool") || (s == "boolean")) {
        cons(true, sym("bool"))
    } else if ((s == "any") || (s == "val")) {
        cons(true, sym("any"))
    } else if (s == "list") {
        cons(true, sym("list"))
    } else if ((s == "vec") || (s == "vector")) {
        cons(true, sym("vec"))
    } else if (s == "map") {
        cons(true, sym("map"))
    } else if (!pk.is_none()) {
        cons(true, vec![sym("pk"), string_to_symbol(concat(s, "p")), pk])
    } else if al_truthy(&(member(
        s,
        vec!["fn", "function", "slice", "pid", "future", "strbuf", "ext-bytes", "mut-bytes", "pvec"]
    ))) {
        xan_t18a_unmod(ty)
    } else if ((!tps.is_none()) && tps.contains_key(ty)) {
        xan_t18a_cannot(ty)
    } else {
        xan_t18a_ty_class_named(ty, genv)
    }
}

/// Class of a declared name (struct, data, alias): resolve it through the function's type context.
// local
fn xan_t18a_ty_class_named(ty: Val, genv: Val) -> Val {
    if xan_ge_tctx(genv).is_none() {
        xan_t18a_cannot(ty)
    } else {
        let rr = xan_vc_resolve_local_kind(ty, genv, None, "type pattern");
        if head(rr).is_none() {
            xan_t18a_cannot(ty)
        } else {
            let ex = head(tail(rr));
            let k = tail(tail(rr));
            if (pairp(k) && al_eq(head(k), sym("struct")) && tail(tail(k)).is_none()) {
                cons(
                    true,
                    if al_truthy(&(xan_str_contains_p(xan_t18a_nm(head(tail(k))), xan_t15_rec_pfx()))) {
                        vec![sym("rec"), k]
                    } else {
                        vec![sym("nom"), k]
                    }
                )
            } else if (pairp(k) && al_eq(head(k), sym("data")) && tail(tail(k)).is_none()) {
                cons(true, vec![sym("nom"), k])
            } else if (pairp(k) && (al_eq(head(k), sym("struct")) || al_eq(head(k), sym("data")))) {
                xan_t18a_unmod(ty)
            } else if (ex == ty) {
                xan_t18a_cannot(ty)
            } else {
                xan_t18a_alias_class(ty, ex, genv)
            }
        }
    }
}

/// An alias expands to a structural type: classify the expansion, failing closed on a refined alias (a pattern
/// tests only the base, so its binder may not carry the refinement).
// local
fn xan_t18a_alias_class(ty: Val, ex: Val, genv: Val) -> Val {
    if (pairp(ex) && al_eq(head(ex), sym("__xan_ref"))) {
        xan_t18a_unmod(ty)
    } else {
        let r = xan_t18a_ty_class(ex, genv);
        if al_truthy(&(head(r))) {
            r
        } else {
            cons(None, tail(r))
        }
    }
}

/// Class of a compound type form.
// local
fn xan_t18a_ty_class_form(ty: Val, genv: Val) -> Val {
    let s = xan_t18a_nm(head(ty));
    let n = xan_proper_list_len(tail(ty));
    if ((s == "quote") && (n == 1) && al_truthy(&(xan_name_sym_p(head(tail(ty)))))) {
        cons(true, vec![sym("symlit"), xan_t18a_nm(head(tail(ty)))])
    } else if ((s == "quote") && (n == 1) && al_eq(head(tail(ty)), true)) {
        cons(true, vec![sym("symlit"), "t"])
    } else if ((s == "?") && (n == 1)) {
        xan_let_ok((c(xan_t18a_ty_class(head(tail(ty)), genv)))(), cons(true, vec![sym("opt"), c]))
    } else if ((s == "or") && (n >= 2)) {
        xan_let_ok((cs(xan_t18a_ty_class_list(tail(ty), genv, None)))(), cons(true, cons(sym("or"), cs)))
    } else if ((s == "list") && (n == 1)) {
        cons(true, sym("list"))
    } else if (((s == "vec") && (n >= 1)) || (s == "tuple")) {
        cons(true, sym("vec"))
    } else if ((s == "map") && (n == 2)) {
        cons(true, sym("map"))
    } else if ((s == "__xan_nom") && (n == 1)) {
        xan_t18a_ty_class_named(head(tail(ty)), genv)
    } else if al_truthy(&(member(s, vec!["fn", "pid", "future", "pvec", "record", "!record", "pair", "values", "__xan_ref"]))) {
        xan_t18a_unmod(ty)
    } else if al_truthy(&(xan_t15_rec_form_p(ty))) {
        xan_t18a_unmod(ty)
    } else {
        xan_t18a_ty_class_named(ty, genv)
    }
}

/// Classes of the members of an `or` type.
// local
fn xan_t18a_ty_class_list(tys: Val, genv: Val, acc: Val) -> Val {
    if tys.is_none() {
        cons(true, reverse(acc))
    } else {
        xan_let_ok(
            (c(xan_t18a_ty_class(head(tys), genv)))(),
            xan_t18a_ty_class_list(tail(tys), genv, cons(c, acc))
        )
    }
}

/// Can a value of atomic member kind `m` pass class `c`'s runtime test: `yes` (always), `no` (never) or `maybe`?
pub fn xan_t18a_cm(c: Val, m0: Val) -> Val {
    let m = (if al_truthy(&(xan_t12_ref_k_p(m0))) { xan_t12_ref_k_base(m0) } else { m0 });
    if al_eq(c, sym("any")) {
        sym("yes")
    } else if (al_eq(m, sym("any")) ||
        (pairp(m) && al_eq(head(m), sym("tparam"))) ||
        al_truthy(&(xan_utd_p(m)))) {
        sym("maybe")
    } else if pairp(c) {
        xan_t18a_cm_form(c, m)
    } else {
        xan_t18a_cm_leaf(c, m)
    }
}

/// xan-t18a-cm for the scalar and container leaf classes.
// local
fn xan_t18a_cm_leaf(c: Val, m: Val) -> Val {
    let lst = if al_eq(m, sym("null")) {
        true
    } else {
        if al_eq(m, sym("empty-list")) {
            true
        } else {
            al_or(
                xan_list_kind_p(m),
                || (al_eq(m, sym("pair")) || (pairp(m) && al_eq(head(m), sym("pair"))))
            )
        }
    };
    let nilv = (al_eq(m, sym("null")) || al_eq(m, sym("empty-list")));
    let __xar_case_k = c;
    if __xar_case_k == sym("fix") {
        if al_eq(m, sym("int")) {
            sym("yes")
        } else if (al_eq(m, sym("exint")) || al_eq(m, sym("num"))) {
            sym("maybe")
        } else if al_truthy(&(else_)) {
            sym("no")
        } else {
            None
        }
    } else if __xar_case_k == sym("int") {
        if al_truthy(&(xan_int_k_p(m))) {
            sym("yes")
        } else if al_eq(m, sym("num")) {
            sym("maybe")
        } else if al_truthy(&(else_)) {
            sym("no")
        } else {
            None
        }
    } else if __xar_case_k == sym("num") {
        if (al_truthy(&(xan_int_k_p(m))) || al_eq(m, sym("num")) || al_eq(m, sym("float"))) {
            sym("yes")
        } else if al_truthy(&(else_)) {
            sym("no")
        } else {
            None
        }
    } else if __xar_case_k == sym("float") {
        if al_eq(m, sym("float")) {
            sym("yes")
        } else if al_eq(m, sym("num")) {
            sym("maybe")
        } else if al_truthy(&(else_)) {
            sym("no")
        } else {
            None
        }
    } else if __xar_case_k == sym("str") {
        if al_eq(m, sym("str")) {
            sym("yes")
        } else {
            sym("no")
        }
    } else if __xar_case_k == sym("sym") {
        if (al_eq(m, sym("sym")) || al_truthy(&(xan_t12_symset_k_p(m)))) {
            sym("yes")
        } else if al_eq(m, sym("bool")) {
            sym("maybe")
        } else if al_truthy(&(else_)) {
            sym("no")
        } else {
            None
        }
    } else if __xar_case_k == sym("bool") {
        if (al_eq(m, sym("bool")) || al_truthy(&(nilv))) {
            sym("yes")
        } else if (al_truthy(&(lst)) || al_eq(m, sym("sym"))) {
            sym("maybe")
        } else if al_truthy(&(xan_t12_symset_k_p(m))) {
            if al_truthy(&(member("t", tail(m)))) {
                sym("maybe")
            } else {
                sym("no")
            }
        } else if al_truthy(&(else_)) {
            sym("no")
        } else {
            None
        }
    } else if __xar_case_k == sym("nilc") {
        if al_truthy(&(nilv)) {
            sym("yes")
        } else if (al_eq(m, sym("bool")) || al_truthy(&(lst))) {
            sym("maybe")
        } else if al_truthy(&(else_)) {
            sym("no")
        } else {
            None
        }
    } else if __xar_case_k == sym("list") {
        if al_truthy(&(lst)) {
            sym("yes")
        } else if al_eq(m, sym("bool")) {
            sym("maybe")
        } else if al_truthy(&(else_)) {
            sym("no")
        } else {
            None
        }
    } else if __xar_case_k == sym("vec") {
        if ((!al_truthy(&(xan_t18a_rec_kind_p(m)))) &&
            (al_truthy(&(xan_vec_kind_p(m))) ||
                al_truthy(&(xan_tuple_kind_p(m))) ||
                al_eq(m, sym("pvec")) ||
                (pairp(m) &&
                    (al_eq(head(m), sym("pvec")) || al_eq(head(m), sym("struct")) || al_eq(head(m), sym("data")))))) {
            sym("yes")
        } else {
            sym("no")
        }
    } else if __xar_case_k == sym("map") {
        if (al_eq(m, sym("map")) ||
            (pairp(m) && al_eq(head(m), sym("map"))) ||
            al_truthy(&(xan_t18a_rec_kind_p(m)))) {
            sym("yes")
        } else {
            sym("no")
        }
    } else {
        sym("maybe")
    }
}

/// True for the struct kind a structural record (Wave-T15 encoding) has.
// local
fn xan_t18a_rec_kind_p(m: Val) -> bool {
    if pairp(m) {
        if al_eq(head(m), sym("struct")) {
            xan_str_contains_p(xan_t18a_nm(head(tail(m))), xan_t15_rec_pfx())
        } else {
            None
        }
    } else {
        None
    }
}

/// xan-t18a-cm for compound classes.
// local
fn xan_t18a_cm_form(c: Val, m: Val) -> Val {
    let hd = head(c);
    if al_eq(hd, sym("pk")) {
        if al_eq(m, nth(2, c)) {
            sym("yes")
        } else {
            sym("no")
        }
    } else if al_eq(hd, sym("symlit")) {
        if al_truthy(&(xan_t12_symset_k_p(m))) {
            if al_truthy(&(member(head(tail(c)), tail(m)))) {
                if tail(tail(m)).is_none() {
                    sym("yes")
                } else {
                    sym("maybe")
                }
            } else {
                sym("no")
            }
        } else if al_eq(m, sym("sym")) {
            sym("maybe")
        } else if al_eq(m, sym("bool")) {
            if (head(tail(c)) == "t") {
                sym("maybe")
            } else {
                sym("no")
            }
        } else {
            sym("no")
        }
    } else if al_eq(hd, sym("nom")) {
        if (m == head(tail(c))) {
            sym("yes")
        } else if (pairp(m) && (al_eq(head(m), sym("struct")) || al_eq(head(m), sym("data")))) {
            sym("no")
        } else if (al_truthy(&(xan_vec_kind_p(m))) ||
            al_truthy(&(xan_tuple_kind_p(m))) ||
            al_eq(m, sym("pvec")) ||
            (pairp(m) && al_eq(head(m), sym("pvec")))) {
            sym("maybe")
        } else {
            sym("no")
        }
    } else if al_eq(hd, sym("rec")) {
        if (m == head(tail(c))) {
            sym("yes")
        } else if (al_truthy(&(xan_t18a_rec_kind_p(m))) ||
            al_eq(m, sym("map")) ||
            (pairp(m) && al_eq(head(m), sym("map")))) {
            sym("maybe")
        } else {
            sym("no")
        }
    } else if al_eq(hd, sym("opt")) {
        xan_t18a_cm_or2(xan_t18a_cm(sym("nilc"), m), xan_t18a_cm(head(tail(c)), m))
    } else {
        xan_t18a_cm_or(tail(c), m, sym("no"))
    }
}

/// Join of two verdicts (a value passes `(? C)` when it passes `nilc` or `C`): yes if either is yes, no if both are.
// local
fn xan_t18a_cm_or2(a: Val, b: Val) -> Val {
    if (al_eq(a, sym("yes")) || al_eq(b, sym("yes"))) {
        sym("yes")
    } else if (al_eq(a, sym("maybe")) || al_eq(b, sym("maybe"))) {
        sym("maybe")
    } else {
        sym("no")
    }
}

/// Join of the member verdicts of an `or` class: yes if any part says yes, no if all say no.
// local
fn xan_t18a_cm_or(cs: Val, m: Val, acc: Val) -> Val {
    if cs.is_none() {
        acc
    } else {
        let r = xan_t18a_cm(head(cs), m);
        if al_eq(r, sym("yes")) {
            sym("yes")
        } else if al_eq(r, sym("maybe")) {
            xan_t18a_cm_or(tail(cs), m, sym("maybe"))
        } else {
            xan_t18a_cm_or(tail(cs), m, acc)
        }
    }
}

/// Natural kind of a value that passed class `c`'s runtime test when its static kind says nothing, or nil.
// local
fn xan_t18a_nat_kind(c: Val) -> Val {
    if pairp(c) {
        let __xar_case_k = head(c);
        if __xar_case_k == sym("pk") {
            nth(2, c)
        } else if __xar_case_k == sym("symlit") {
            cons(sym("symset-inf"), vec![head(tail(c))])
        } else if __xar_case_k == sym("opt") {
            let k = xan_t18a_nat_kind(head(tail(c)));
            if k.is_none() {
                None
            } else {
                xan_make_union_kind(vec![sym("null"), k])
            }
        } else if __xar_case_k == sym("or") {
            let ks = xan_list_map(
                (|x| {
                    xan_t18a_nat_kind(x)
                }),
                tail(c)
            );
            if al_truthy(&(member(None, ks))) {
                None
            } else {
                xan_make_union_kind(ks)
            }
        } else {
            None
        }
    } else {
        let __xar_case_k = c;
        if __xar_case_k == sym("fix") {
            sym("int")
        } else if __xar_case_k == sym("int") {
            sym("exint")
        } else if __xar_case_k == sym("num") {
            sym("num")
        } else if __xar_case_k == sym("float") {
            sym("float")
        } else if __xar_case_k == sym("str") {
            sym("str")
        } else if __xar_case_k == sym("sym") {
            sym("sym")
        } else if __xar_case_k == sym("bool") {
            sym("bool")
        } else if __xar_case_k == sym("nilc") {
            sym("null")
        } else if __xar_case_k == sym("list") {
            sym("list")
        } else if __xar_case_k == sym("vec") {
            sym("vec")
        } else if __xar_case_k == sym("map") {
            sym("map")
        } else {
            None
        }
    }
}

/// Atomic member kinds of a scrutinee kind with refinement views stripped to their runtime base.
// local
fn xan_t18a_members(k: Val) -> Val {
    xan_list_map(
        (|m| {
            if al_truthy(&(xan_t12_ref_k_p(m))) {
                xan_t12_ref_k_base(m)
            } else {
                m
            }
        }),
        xan_kind_atomic_members(k)
    )
}

/// Runtime view of a scrutinee kind: an unvalidated value may hold anything (`any`); refinements are stripped.
// local
fn xan_t18a_base(sk0: Val) -> Val {
    if al_truthy(&(xan_utd_p(sk0))) {
        sym("any")
    } else {
        xan_make_union_kind(xan_t18a_members(sk0))
    }
}

/// Split one state on a 1-argument runtime predicate, pruning dead states: `(cons t (vec true-sts false-sts))`.
// local
fn xan_t18a_pred_split(op: Val, sv: Val, k: Val, st: Val) -> Val {
    let sp = xan_vc_split_type_pred_one(op, sv, k, st);
    xan_let_ok(
        (tp(xan_vc_prune_states(head(sp), None)))(fp(xan_vc_prune_states(tail(sp), None))),
        cons(true, vec![tp, fp])
    )
}

/// Split one state on `fixnump`: the true side is an exact integer inside [-2^60, 2^60-1] (the range itself is
/// attached to the narrowed binder); neither side is pruned by kind, as `fixnump` refines `numberp`.
// local
fn xan_t18a_fix_split(sv: Val, st: Val) -> Val {
    let root = xan_vc_narrow_root_vid(sv, al_at(st, 1));
    let ar = xan_st_app(st, "pred:fixnump", cons(sym("pred"), sym("fixnump")), vec![root], sym("bool"));
    let t_st = xan_st_assert_val_tag_eq(xan_st_add_tne(tail(ar), head(ar), xan_st_false_id()), root, 1);
    let f_st = xan_st_add_teq(tail(ar), head(ar), xan_st_false_id());
    xan_let_ok(
        (tp(xan_vc_prune_states(vec![t_st], None)))(fp(xan_vc_prune_states(vec![f_st], None))),
        cons(true, vec![tp, fp])
    )
}

/// Split one state on identity with a symbol literal (`t` is the canonical true term).
// local
fn xan_t18a_eq_split(sv: Val, s: String, st: Val) -> Val {
    let lr = if (s == "t") {
        cons(xan_st_true_id(), st)
    } else {
        xan_st_lit(st, string_to_symbol(s), sym("sym"))
    };
    let s1 = tail(lr);
    xan_let_ok(
        (tp(xan_vc_prune_states(vec![xan_st_add_teq(s1, sv, head(lr))], None)))(fp(xan_vc_prune_states(vec![xan_st_add_tne(s1, sv, head(lr))], None))),
        cons(true, vec![tp, fp])
    )
}

/// Split every state of a list by class `c`, accumulating both sides.
// local
fn xan_t18a_split_sts(c: Val, ty: Val, sv: Val, k: Val, sts: Val, tacc: Val, facc: Val) -> Val {
    if sts.is_none() {
        cons(true, vec![tacc, facc])
    } else {
        xan_let_ok(
            (r(xan_t18a_cls_split(c, ty, sv, k, head(sts))))(),
            xan_t18a_split_sts(c, ty, sv, k, tail(sts), xan_append_fast(tacc, al_at(r, 0)), xan_append_fast(facc, al_at(r, 1)))
        )
    }
}

/// Two-step split: `c1` first, then `c2` on the states `c1` rejected (bool, list, num, `(? T)`).
// local
fn xan_t18a_split2(c1: Val, c2: Val, ty: Val, sv: Val, k: Val, st: Val) -> Val {
    xan_let_ok(
        (r1(xan_t18a_cls_split(c1, ty, sv, k, st)))(r2(xan_t18a_split_sts(c2, ty, sv, k, al_at(r1, 1), None, None))),
        cons(true, vec![xan_append_fast(al_at(r1, 0), al_at(r2, 0)), al_at(r2, 1)])
    )
}

/// Sequential split over the parts of an `or` class.
// local
fn xan_t18a_split_or(cs: Val, ty: Val, sv: Val, k: Val, sts: Val, tacc: Val) -> Val {
    if cs.is_none() {
        cons(true, vec![tacc, sts])
    } else {
        xan_let_ok(
            (r(xan_t18a_split_sts(head(cs), ty, sv, k, sts, None, None)))(),
            xan_t18a_split_or(tail(cs), ty, sv, k, al_at(r, 1), xan_append_fast(tacc, al_at(r, 0)))
        )
    }
}

/// Runtime split of one state by the exact runtime test of class `c` (contract section 3).
// local
fn xan_t18a_cls_split(c: Val, ty: Val, sv: Val, k: Val, st: Val) -> Val {
    if al_eq(c, sym("any")) {
        cons(true, vec![vec![st], None])
    } else if al_eq(c, sym("fix")) {
        xan_t18a_fix_split(sv, st)
    } else if pairp(c) {
        let __xar_case_k = head(c);
        if __xar_case_k == sym("pk") {
            xan_t18a_pred_split(nth(1, c), sv, k, st)
        } else if __xar_case_k == sym("symlit") {
            xan_t18a_eq_split(sv, head(tail(c)), st)
        } else if __xar_case_k == sym("opt") {
            xan_t18a_split2(sym("nilc"), head(tail(c)), ty, sv, k, st)
        } else if __xar_case_k == sym("or") {
            xan_t18a_split_or(tail(c), ty, sv, k, vec![st], None)
        } else {
            cons(
                None,
                concat("Unmodelled type pattern ", format_sexp(ty), " against a value of kind ", k.to_string())
            )
        }
    } else {
        let __xar_case_k = c;
        if __xar_case_k == sym("int") {
            xan_t18a_pred_split(sym("numberp"), sv, k, st)
        } else if __xar_case_k == sym("float") {
            xan_t18a_pred_split(sym("f64p"), sv, k, st)
        } else if __xar_case_k == sym("str") {
            xan_t18a_pred_split(sym("stringp"), sv, k, st)
        } else if __xar_case_k == sym("sym") {
            xan_t18a_pred_split(sym("symbolp"), sv, k, st)
        } else if __xar_case_k == sym("nilc") {
            xan_t18a_pred_split(sym("null"), sv, k, st)
        } else if __xar_case_k == sym("vec") {
            xan_t18a_pred_split(sym("vecp"), sv, k, st)
        } else if __xar_case_k == sym("map") {
            xan_t18a_pred_split(sym("mapp"), sv, k, st)
        } else if __xar_case_k == sym("list") {
            xan_t18a_split2(sym("nilc"), vec![sym("pk"), sym("pairp"), sym("pair")], ty, sv, k, st)
        } else if __xar_case_k == sym("bool") {
            xan_t18a_split2(sym("nilc"), vec![sym("symlit"), "t"], ty, sv, k, st)
        } else if __xar_case_k == sym("num") {
            xan_t18a_split2(sym("int"), sym("float"), ty, sv, k, st)
        } else {
            cons(None, concat("Unmodelled type pattern ", format_sexp(ty)))
        }
    }
}

/// Runtime predicates whose kind-level verdicts can decide a union exactly.
// local
fn xan_t18a_preds() -> Val {
    vec![
        sym("numberp"),
        sym("stringp"),
        sym("f64p"),
        sym("symbolp"),
        sym("null"),
        sym("pairp"),
        sym("vecp"),
        sym("mapp"),
        sym("pvecp"),
        sym("i64-vecp"),
        sym("i32-vecp"),
        sym("u8-vecp"),
        sym("f32-vecp"),
        sym("f64-vecp"),
        sym("pidp"),
        sym("slicep"),
        sym("strbufp"),
        sym("ext-bytes-p"),
        sym("mut-bytes-p"),
        sym("functionp")
    ]
}

/// Does `(op v)` with polarity `pol` select exactly the `yes` members (no member undecided either way)?
// local
fn xan_t18a_exact_p(op: Val, pol: bool, ms: Val, vs: Val) -> bool {
    if ms.is_none() {
        true
    } else if al_eq(head(vs), sym("maybe")) {
        None
    } else {
        let p = xan_pred_kind_match(op, head(ms));
        let want = (if al_truthy(&(pol)) { al_eq(head(vs), sym("yes")) } else { al_eq(head(vs), sym("no")) });
        if (!(al_eq(p, sym("maybe")))) {
            if al_eq(al_eq(p, sym("yes")), want) {
                xan_t18a_exact_p(op, pol, tail(ms), tail(vs))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// First `(op . pol)` deciding the member verdicts exactly, or nil.
// local
fn xan_t18a_find_pred(ops: Val, ms: Val, vs: Val) -> Val {
    if ops.is_none() {
        None
    } else if al_truthy(&(xan_t18a_exact_p(head(ops), true, ms, vs))) {
        cons(head(ops), true)
    } else if al_truthy(&(xan_t18a_exact_p(head(ops), None, ms, vs))) {
        cons(head(ops), None)
    } else {
        xan_t18a_find_pred(tail(ops), ms, vs)
    }
}

/// Members whose verdict is `yes`.
// local
fn xan_t18a_yes_members(ms: Val, vs: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else if al_eq(head(vs), sym("yes")) {
        xan_t18a_yes_members(tail(ms), tail(vs), cons(head(ms), acc))
    } else {
        xan_t18a_yes_members(tail(ms), tail(vs), acc)
    }
}

/// The binder value of a state that passed a test, at kind `k`: a `union-narrow` view of the scrutinee's root
/// term (so later narrowing peels it), carrying the fixnum range when `k` is `int`.
// local
fn xan_t18a_narrow(sv: Val, k: Val, st: Val) -> Val {
    if al_eq(k, sym("null")) {
        vec![sv, sym("null"), st]
    } else {
        let root = xan_vc_narrow_root_vid(sv, al_at(st, 1));
        let ur = xan_st_app(st, concat("union-narrow:", k.to_string()), cons(sym("union-narrow"), k), vec![root], k);
        let s2 = if al_eq(k, sym("int")) {
            xan_st_assume_range(tail(ur), head(ur), xan_fx_min(), xan_fx_max())
        } else {
            tail(ur)
        };
        vec![head(ur), k, s2]
    }
}

/// Narrowed binder values for every matched state.
// local
fn xan_t18a_narrow_all(sv: Val, k: Val, sts: Val, acc: Val) -> Val {
    if sts.is_none() {
        reverse(acc)
    } else {
        xan_t18a_narrow_all(sv, k, tail(sts), cons(xan_t18a_narrow(sv, k, head(sts)), acc))
    }
}

/// Split one state by type pattern class `c`: `(cons t (vec matched-values fall-states))` where each matched
/// value is `(vec vid kind st)`. Static kinds decide what they can; an exact predicate narrows a union; anything
/// else runs the class's own runtime test and gives the binder the class's natural kind.
pub fn xan_t18a_ty_split(c: Val, ty: Val, sv: Val, sk0: Val, st: Val) -> Val {
    let base = xan_t18a_base(sk0);
    let ms = xan_t18a_members(base);
    let vs = xan_list_map(
        (|m| {
            xan_t18a_cm(c, m)
        }),
        ms
    );
    if al_truthy(&(xan_list_all_p(
        (|v| {
            al_eq(v, sym("yes"))
        }),
        vs
    ))) {
        cons(true, vec![vec![vec![sv, sk0, st]], None])
    } else if al_truthy(&(xan_list_all_p(
        (|v| {
            al_eq(v, sym("no"))
        }),
        vs
    ))) {
        cons(true, vec![None, vec![st]])
    } else if al_truthy(&(xan_list_any_p(
        (|m| {
            xan_t18a_rec_kind_p(m)
        }),
        ms
    ))) {
        cons(
            None,
            concat("Unmodelled type pattern ", format_sexp(ty), " against a value of kind ", base.to_string(), " (structural record member)")
        )
    } else {
        let fp = xan_t18a_find_pred(xan_t18a_preds(), ms, vs);
        if (!fp.is_none()) {
            xan_t18a_ty_split_pred(head(fp), tail(fp), sv, base, xan_make_union_kind(xan_t18a_yes_members(ms, vs, None)), st)
        } else if al_truthy(&(xan_t18a_nominal_members_p(ms, vs))) {
            xan_t18a_member_split(sv, ms, vs, st)
        } else {
            xan_t18a_ty_split_cls(c, ty, sv, base, st)
        }
    }
}

/// Members that are pairwise-disjoint runtime classes decided by the verdicts: distinct struct / data types and nil.
// local
fn xan_t18a_nominal_members_p(ms: Val, vs: Val) -> bool {
    if al_truthy(&(xan_list_all_p(
            (|v| {
                (!(al_eq(v, sym("maybe"))))
            }),
            vs
        ))) {
        xan_list_all_p(
            (|m| {
                (
                    al_eq(m, sym("null")) ||
                    (
                        pairp(m) &&
                        (
                            (al_eq(head(m), sym("struct")) || al_eq(head(m), sym("data"))) &&
                            (tail(tail(m)).is_none() && (!al_truthy(&(xan_t18a_rec_kind_p(m)))))
                        )
                    )
                )
            }),
            ms
        )
    } else {
        None
    }
}

/// Case split on which member a value of a union of disjoint nominal types holds: a member-index term keyed by the
/// exact member list (a value holds exactly one of them), so a later test of the same scrutinee closes the split.
// local
fn xan_t18a_member_split(sv: Val, ms: Val, vs: Val, st: Val) -> Val {
    let root = xan_vc_narrow_root_vid(sv, al_at(st, 1));
    let ir = xan_st_app(st, concat("t18a-member:", format_sexp(ms)), sym("t18a-member"), vec![root], sym("int"));
    xan_t18a_member_states(sv, head(ir), ms, vs, 0, tail(ir), None, None)
}

/// One state per member: matched members bind the value narrowed to that member, the others fall through.
// local
fn xan_t18a_member_states(sv: Val, mid: i64, ms: Val, vs: Val, i: i64, st: Val, macc: Val, facc: Val) -> Val {
    if ms.is_none() {
        xan_let_ok((fp(xan_vc_prune_states(reverse(facc), None)))(), cons(true, vec![reverse(macc), fp]))
    } else {
        let si = xan_st_add_eq_int(st, xan_lin_add(xan_lin_var(mid), xan_lin_const((0 - i))));
        xan_let_ok(
            (pr(xan_vc_prune_states(vec![si], None)))(),
            (if pr.is_none() { xan_t18a_member_states(sv, mid, tail(ms), tail(vs), al_wrap((i + 1)), st, macc, facc) } else { (if al_eq(head(vs), sym("yes")) { xan_t18a_member_states(sv, mid, tail(ms), tail(vs), al_wrap((i + 1)), st, cons(xan_t18a_narrow(sv, head(ms), head(pr)), macc), facc) } else { xan_t18a_member_states(sv, mid, tail(ms), tail(vs), al_wrap((i + 1)), st, macc, cons(head(pr), facc)) }) })
        )
    }
}

/// Exact-predicate split: the matched side narrows to the `yes` members (an unchecked `bool` stays unvalidated);
/// the rejected side is case-split on the runtime tags of the `no` members, so later arms can close it.
// local
fn xan_t18a_ty_split_pred(op: Val, pol: bool, sv: Val, base: Val, nk: Val, st: Val) -> Val {
    xan_let_ok(
        (r(xan_t18a_pred_split(op, sv, base, st)))(),
        {
            let ms = (if al_truthy(&(pol)) { al_at(r, 0) } else { al_at(r, 1) });
            let fs = (if al_truthy(&(pol)) { al_at(r, 1) } else { al_at(r, 0) });
            let k = (if al_truthy(&(xan_bool_or_opt_bool_p(nk))) { xan_utd_kind(nk) } else { nk });
            let tags = xan_t18a_no_tags(xan_t18a_members(base), xan_list_map(
                (|m| {
                    xan_t18a_cm_or_yes(op, pol, m)
                }),
                xan_t18a_members(base)
            ), None);
            xan_let_ok(
                (fs2((if tags.is_none() { cons(true, fs) } else { xan_t18a_tag_split(sv, fs, tags, None) })))(),
                cons(true, vec![xan_t18a_narrow_all(sv, k, ms, None), fs2])
            )
        }
    )
}

/// Membership of `m` on the rejected side of `(op v)` with polarity `pol`: `no` when the predicate selects it.
// local
fn xan_t18a_cm_or_yes(op: Val, pol: bool, m: Val) -> Val {
    let p = al_eq(xan_pred_kind_match(op, m), sym("yes"));
    if al_eq(p, pol) {
        sym("yes")
    } else {
        sym("no")
    }
}

/// Distinct runtime tags of the rejected members, or nil when one has none (then no case split is made).
// local
fn xan_t18a_no_tags(ms: Val, vs: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else if al_eq(head(vs), sym("yes")) {
        xan_t18a_no_tags(tail(ms), tail(vs), acc)
    } else {
        let tg = xan_kind_disjoint_tag(head(ms));
        if tg.is_none() {
            None
        } else if al_truthy(&(member(tg, acc))) {
            xan_t18a_no_tags(tail(ms), tail(vs), acc)
        } else {
            xan_t18a_no_tags(tail(ms), tail(vs), cons(tg, acc))
        }
    }
}

/// One state per possible runtime tag of the value (a validated union holds one of its members' tags).
// local
fn xan_t18a_tag_split(sv: Val, sts: Val, tags: Val, acc: Val) -> Val {
    if sts.is_none() {
        xan_vc_prune_states(reverse(acc), None)
    } else {
        let root = xan_vc_narrow_root_vid(sv, al_at(head(sts), 1));
        xan_t18a_tag_split(sv, tail(sts), tags, xan_rev_append(
            xan_list_map(
                (|tg| {
                    xan_st_assert_val_tag_eq(head(sts), root, tg)
                }),
                tags
            ),
            acc
        ))
    }
}

/// Class-test split: the matched side gets the class's natural kind (its runtime test establishes it).
// local
fn xan_t18a_ty_split_cls(c: Val, ty: Val, sv: Val, base: Val, st: Val) -> Val {
    let nk = xan_t18a_nat_kind(c);
    if nk.is_none() {
        cons(
            None,
            concat("Unmodelled type pattern ", format_sexp(ty), " against a value of kind ", base.to_string())
        )
    } else {
        xan_let_ok(
            (r(xan_t18a_cls_split(c, ty, sv, base, st)))(),
            cons(
                true,
                vec![xan_t18a_same_int(sv, base, xan_t18a_narrow_all(sv, nk, al_at(r, 0), None), None), al_at(r, 1)]
            )
        )
    }
}

/// A fixnum view of an exact-integer scrutinee equals it (LIA), as the `fixnump` narrowing of a typed `if` does.
// local
fn xan_t18a_same_int(sv: Val, base: Val, brs: Val, acc: Val) -> Val {
    if brs.is_none() {
        reverse(acc)
    } else if (al_eq(al_at(head(brs), 1), sym("int")) && al_truthy(&(xan_int_k_p(base)))) {
        let b = head(brs);
        xan_t18a_same_int(sv, base, tail(brs), cons(
            vec![
                al_at(b, 0),
                sym("int"),
                xan_st_add_eq_int(al_at(b, 2), xan_lin_add(xan_lin_var(al_at(b, 0)), xan_lin_var_c(sv, -1)))
            ],
            acc
        ))
    } else {
        xan_t18a_same_int(sv, base, tail(brs), cons(head(brs), acc))
    }
}

/// Value kind of a map kind (`any` for a bare `map`).
// local
fn xan_t18a_map_vk(k: Val) -> Val {
    if (pairp(k) && al_eq(head(k), sym("map")) && pairp(tail(k))) {
        tail(tail(k))
    } else {
        sym("any")
    }
}

/// True for a bare or parameterized map kind.
// local
fn xan_t18a_map_k_p(k: Val) -> bool {
    (al_eq(k, sym("map")) || (pairp(k) && al_eq(head(k), sym("map"))))
}

/// Map views of a scrutinee: `(cons t (vec rows fall-states))`, each row `(vec map-term value-kind st)`. A value
/// that may not be a map is split on `mapp` first; a structural record (struct-encoded) fails closed.
// local
fn xan_t18a_map_view(sv: Val, sk0: Val, st: Val) -> Val {
    let base = xan_t18a_base(sk0);
    let ms = xan_t18a_members(base);
    let maps = xan_t18a_filter((|m| {
        xan_t18a_map_k_p(m)
    }), ms);
    let anyp = xan_list_any_p(
        (|m| {
            xan_t18a_opaque_p(m)
        }),
        ms
    );
    if al_truthy(&(xan_t18a_map_k_p(base))) {
        cons(true, vec![vec![vec![sv, xan_t18a_map_vk(base), st]], None])
    } else if al_truthy(&(xan_list_any_p(
        (|m| {
            xan_t18a_rec_kind_p(m)
        }),
        ms
    ))) {
        cons(
            None,
            concat("Unmodelled record pattern on a structural record value of kind ", base.to_string(), " (alien-verify models record patterns over map values)")
        )
    } else if (maps.is_none() && (!al_truthy(&(anyp)))) {
        cons(true, vec![None, vec![st]])
    } else {
        let mk = (if ((!al_truthy(&(anyp))) && tail(maps).is_none()) { head(maps) } else { sym("map") });
        xan_let_ok(
            (r(xan_t18a_pred_split(sym("mapp"), sv, base, st)))(),
            cons(
                true,
                vec![
                    xan_list_map(
                        (|b| {
                            vec![al_at(b, 0), xan_t18a_map_vk(mk), al_at(b, 2)]
                        }),
                        xan_t18a_narrow_all(sv, mk, al_at(r, 0), None)
                    ),
                    al_at(r, 1)
                ]
            )
        )
    }
}

/// Keep the elements satisfying `pred`.
// local
fn xan_t18a_filter(pred: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&(pred(head(xs)))) {
        cons(head(xs), xan_t18a_filter(pred, tail(xs)))
    } else {
        xan_t18a_filter(pred, tail(xs))
    }
}

/// A member kind that says nothing about the runtime value (`any`, a type parameter or an unvalidated kind).
// local
fn xan_t18a_opaque_p(m: Val) -> bool {
    if al_eq(m, sym("any")) {
        true
    } else {
        (if (pairp(m) && al_eq(head(m), sym("tparam"))) { true } else { xan_utd_p(m) })
    }
}

/// Match a sub-pattern against one value on one state (field values are never trusted invariant carriers).
// local
fn xan_t18a_sub(p: Val, vid: Val, k: Val, env: Val, st: Val, genv: Val) -> Val {
    xan_vc_match_arm_sts(p, vid, k, env, vec![st], genv, None, None, None, None)
}

/// Pending defaults of an arm, in written order, under a reserved environment key.
// local
fn xan_t18a_pend_key() -> Val {
    sym("__xt18a_pend")
}

/// Rows `(vec env st present-count)` from matched `(env . st)` pairs.
// local
fn xan_t18a_rows(ests: Val, cnt: i64, acc: Val) -> Val {
    if ests.is_none() {
        acc
    } else {
        xan_t18a_rows(tail(ests), cnt, cons(vec![head(head(ests)), tail(head(ests)), cnt], acc))
    }
}

/// One field on one row: probe presence (`map-has`, the same term user code reads) and the value, then apply the
/// field's mode. Returns `(cons t (vec rows fall-states))`.
// local
fn xan_t18a_field_row(k: Val, mode: Val, idx: i64, sub: Val, mid: Val, vk: Val, row: Val, genv: Val) -> Val {
    let env = al_at(row, 0);
    let cnt = al_at(row, 2);
    let kr = xan_st_lit(al_at(row, 1), k, sym("sym"));
    let hr = xan_st_app(tail(kr), "map-has", sym("map-has"), vec![mid, head(kr)], sym("bool"));
    let vr = xan_st_app(tail(hr), "t18a-map-get", sym("t18a-map-get"), vec![mid, head(kr)], vk);
    let s0 = tail(vr);
    let uk = xan_utd_kind(vk);
    xan_let_ok(
        (ps(xan_vc_prune_states(vec![xan_st_add_tne(s0, head(hr), xan_st_false_id())], None)))(as_(xan_vc_prune_states(vec![xan_st_add_teq(s0, head(hr), xan_st_false_id())], None))),
        (if al_eq(mode, sym("dflt")) { cons(
            true,
            vec![
                xan_append_fast(
                    xan_list_map(
                        (|s| {
                            vec![
                                (if al_eq(sub, sym("_")) { env } else { map_put(env, sub, cons(head(vr), uk)) }),
                                s,
                                al_wrap((cnt + 1))
                            ]
                        }),
                        ps
                    ),
                    xan_list_map(
                        (|s| {
                            vec![
                                map_put(env, xan_t18a_pend_key(), xan_append_fast(al_map_get_or(env, xan_t18a_pend_key(), None), vec![cons(sub, idx)])),
                                s,
                                cnt
                            ]
                        }),
                        as_
                    )
                ),
                None
            ]
        ) } else { xan_t18a_field_sub(mode, sub, head(vr), uk, env, cnt, ps, as_, genv) })
    )
}

/// Required / optional field: the sub-pattern runs on the present value; an absent optional key matches it
/// against nil, an absent required key falls through.
// local
fn xan_t18a_field_sub(mode: Val, sub: Val, vid: Val, uk: Val, env: Val, cnt: i64, ps: Val, as_: Val, genv: Val) -> Val {
    xan_let_ok(
        (pr(
            if ps.is_none() {
                cons(true, vec![None, None])
            } else {
                xan_t18a_sub(sub, vid, uk, env, head(ps), genv)
            }
        ))(
            ar(
                if (as_.is_none() || al_eq(mode, sym("req"))) {
                    cons(true, vec![None, None])
                } else {
                    xan_t18a_sub(sub, xan_st_false_id(), sym("null"), env, head(as_), genv)
                }
            )
        ),
        cons(
            true,
            vec![
                xan_t18a_rows(al_at(ar, 0), cnt, xan_t18a_rows(al_at(pr, 0), al_wrap((cnt + 1)), None)),
                xan_append_fast(
                    al_at(pr, 1),
                    xan_append_fast(al_at(ar, 1), (if al_eq(mode, sym("req")) { as_ } else { None }))
                )
            ]
        )
    )
}

/// Apply one field to every row.
// local
fn xan_t18a_field_rows(f: Val, mid: Val, vk: Val, rows: Val, genv: Val, racc: Val, facc: Val) -> Val {
    if rows.is_none() {
        cons(true, vec![racc, facc])
    } else {
        let spec = head(tail(head(tail(f))));
        xan_let_ok(
            (r(xan_t18a_field_row(nth(0, spec), nth(1, spec), nth(2, spec), nth(2, f), mid, vk, head(rows), genv)))(),
            xan_t18a_field_rows(f, mid, vk, tail(rows), genv, xan_append_fast(racc, al_at(r, 0)), xan_append_fast(facc, al_at(r, 1)))
        )
    }
}

/// Apply the fields in written order (a nested record's probes run only on rows where its parent field matched).
// local
fn xan_t18a_fields(fs: Val, mid: Val, vk: Val, rows: Val, genv: Val, facc: Val) -> Val {
    if (fs.is_none() || rows.is_none()) {
        cons(true, vec![rows, facc])
    } else {
        xan_let_ok(
            (r(xan_t18a_field_rows(head(fs), mid, vk, rows, genv, None, None)))(),
            xan_t18a_fields(tail(fs), mid, vk, al_at(r, 0), genv, xan_append_fast(facc, al_at(r, 1)))
        )
    }
}

/// Number of distinct literal keys a state's hypotheses prove present in map term `mid` (`map-has` terms
/// recorded as not false): a sound lower bound on the map's length.
// local
fn xan_t18a_known_keys(mid: Val, st: Val) -> Val {
    xan_proper_list_len(xan_t18a_known_loop(mid, al_at(st, 1), al_at(st, 5), None))
}

/// Loop of xan-t18a-known-keys over the term-disequality hypotheses.
// local
fn xan_t18a_known_loop(mid: Val, terms: Val, tnes: Val, acc: Val) -> Val {
    if tnes.is_none() {
        acc
    } else {
        let p = head(tnes);
        let hid = (if (tail(p) == xan_st_false_id()) { head(p) } else { (if (head(p) == xan_st_false_id()) { tail(p) } else { -1 }) });
        let d = (if terms.contains_key(hid) { terms.get(hid) } else { None });
        let kid = if ((!d.is_none()) &&
                al_eq(al_at(d, 0), sym("app")) &&
                al_eq(al_at(d, 1), sym("map-has")) &&
                pairp(al_at(d, 2)) &&
                (head(al_at(d, 2)) == mid) &&
                pairp(tail(al_at(d, 2))) &&
                al_truthy(&(xan_t18a_lit_sym_term_p(head(tail(al_at(d, 2))), terms)))) {
            head(tail(al_at(d, 2)))
        } else {
            None
        };
        xan_t18a_known_loop(mid, terms, tail(tnes), (if (kid.is_none() || al_truthy(&(member(kid, acc)))) { acc } else { cons(kid, acc) }))
    }
}

/// True for a hash-consed symbol literal term (distinct ids are distinct symbols).
// local
fn xan_t18a_lit_sym_term_p(tid: Val, terms: Val) -> bool {
    let d = (if terms.contains_key(tid) { terms.get(tid) } else { None });
    (
        (!d.is_none()) &&
        (
            al_eq(al_at(d, 0), sym("app")) &&
            (
                pairp(al_at(d, 1)) &&
                (
                    al_eq(head(al_at(d, 1)), sym("lit")) &&
                    (
                        symbolp(tail(al_at(d, 1))) &&
                        ((!((tail(al_at(d, 1))).is_none())) && al_eq(al_at(d, 3), sym("sym")))
                    )
                )
            )
        )
    )
}

/// Closed record: the map's length equals the number of listed keys present on the row (and is at least the
/// number of distinct keys the path already proves present).
// local
fn xan_t18a_closed_rows(mid: Val, rows: Val, macc: Val, facc: Val) -> Val {
    if rows.is_none() {
        cons(true, vec![macc, facc])
    } else {
        let row = head(rows);
        let cnt = al_at(row, 2);
        let lr = xan_st_app(al_at(row, 1), "t18a-map-len", sym("t18a-map-len"), vec![mid], sym("int"));
        let lid = head(lr);
        let s1 = xan_st_add_le(
            tail(lr),
            xan_lin_add(xan_lin_var_c(lid, -1), xan_lin_const(xan_t18a_known_keys(mid, tail(lr))))
        );
        xan_let_ok(
            (mp(
                xan_vc_prune_states(
                    vec![xan_st_add_eq_int(s1, xan_lin_add(xan_lin_var(lid), xan_lin_const((0 - cnt))))],
                    None
                )
            ))(
                fp(
                    xan_vc_prune_states(
                        vec![
                            xan_st_add_le(s1, xan_lin_add(xan_lin_var(lid), xan_lin_const((1 - cnt)))),
                            xan_st_add_le(s1, xan_lin_add(xan_lin_var_c(lid, -1), xan_lin_const((cnt + 1))))
                        ],
                        None
                    )
                )
            ),
            xan_t18a_closed_rows(mid, tail(rows), xan_append_fast(
                macc,
                xan_list_map(
                    (|s| {
                        cons(al_at(row, 0), s)
                    }),
                    mp
                )
            ), xan_append_fast(facc, fp))
        )
    }
}

/// A record pattern on one map view.
// local
fn xan_t18a_rec_row(closed: Val, fs: Val, mv: Val, env: Val, genv: Val) -> Val {
    xan_let_ok(
        (r(xan_t18a_fields(fs, al_at(mv, 0), al_at(mv, 1), vec![vec![env, al_at(mv, 2), 0]], genv, None)))(),
        if al_truthy(&(closed)) {
            xan_let_ok(
                (c(xan_t18a_closed_rows(al_at(mv, 0), al_at(r, 0), None, None)))(),
                cons(true, vec![al_at(c, 0), xan_append_fast(al_at(r, 1), al_at(c, 1))])
            )
        } else {
            cons(
                true,
                vec![
                    xan_list_map(
                        (|row| {
                            cons(al_at(row, 0), al_at(row, 1))
                        }),
                        al_at(r, 0)
                    ),
                    al_at(r, 1)
                ]
            )
        }
    )
}

/// A record pattern on every map view.
// local
fn xan_t18a_rec_views(closed: Val, fs: Val, mvs: Val, env: Val, genv: Val, macc: Val, facc: Val) -> Val {
    if mvs.is_none() {
        cons(true, vec![macc, facc])
    } else {
        xan_let_ok(
            (r(xan_t18a_rec_row(closed, fs, head(mvs), env, genv)))(),
            xan_t18a_rec_views(closed, fs, tail(mvs), env, genv, xan_append_fast(macc, al_at(r, 0)), xan_append_fast(facc, al_at(r, 1)))
        )
    }
}

/// True for a pattern this shard models (`__xt18a_end` is the typed-match fallthrough marker).
pub fn xan_t18a_pat_p(pat: Val) -> bool {
    if al_eq(pat, sym("__xt18a_end")) {
        true
    } else {
        al_or(xan_t18a_new_pat_p(pat), || (pairp(pat) && al_eq(head(pat), sym("__xt18a_srec"))))
    }
}

/// Match a Wave-T18A pattern on one state: `(cons t (vec matched-(env . st) fall-states))` like xan-vc-match-pat.
pub fn xan_t18a_vc_match_pat(pat: Val, sv: Val, sk0: Val, env: Val, st: Val, genv: Val, trust_inv: Val) -> Val {
    if al_eq(pat, sym("__xt18a_end")) {
        cons(
            None,
            "Match failure: a typed match falls through every arm on a reachable path (runtime error \"Match failure\")"
        )
    } else if al_eq(head(pat), sym("__xt18a_ty")) {
        let ty = head(tail(head(tail(pat))));
        xan_let_ok(
            (c(xan_t18a_ty_class(ty, genv)))(
                cs(xan_t18a_bool_cases(sv, sk0, st)),
                sp(xan_t18a_ty_split_sts(c, ty, sv, sk0, cs, None, None))
            ),
            xan_t18a_ty_subs(nth(2, pat), al_at(sp, 0), env, genv, trust_inv, None, al_at(sp, 1))
        )
    } else if al_eq(head(pat), sym("__xt18a_srec")) {
        xan_t18a_vc_srec(pat, sv, sk0, env, st, genv)
    } else {
        xan_let_ok(
            (mv(xan_t18a_map_view(sv, sk0, st)))(r(xan_t18a_rec_views(al_eq(head(head(tail(head(tail(pat))))), sym("closed")), tail(tail(pat)), al_at(mv, 0), env, genv, None, None))),
            cons(true, vec![al_at(r, 0), xan_append_fast(al_at(mv, 1), al_at(r, 1))])
        )
    }
}

/// Type pattern split over several states: `(cons t (vec matched-values fall-states))` as `xan-t18a-ty-split`.
// local
fn xan_t18a_ty_split_sts(c: Val, ty: Val, sv: Val, sk0: Val, sts: Val, macc: Val, facc: Val) -> Val {
    if sts.is_none() {
        cons(true, vec![macc, facc])
    } else {
        xan_let_ok(
            (r(xan_t18a_ty_split(c, ty, sv, sk0, head(sts))))(),
            xan_t18a_ty_split_sts(c, ty, sv, sk0, tail(sts), xan_append_fast(macc, al_at(r, 0)), xan_append_fast(facc, al_at(r, 1)))
        )
    }
}

/// Case split of a validated scrutinee with a `bool` member (a validated `bool` is exactly `t` or `nil`): the value is
/// `t` (symbol tag), `nil` (null tag) or, when other members remain, neither (tagged by those members when each has a
/// disjoint tag), so the `t` and `nil` arms of a typed match each close their half. An unvalidated value is not split.
// local
fn xan_t18a_bool_cases(sv: Val, sk0: Val, st: Val) -> Val {
    let ms = (if al_truthy(&(xan_utd_p(sk0))) { None } else { xan_t18a_members(xan_t18a_base(sk0)) });
    if (!(al_truthy(&(member(sym("bool"), ms))))) {
        cons(true, vec![st])
    } else {
        let root = xan_vc_narrow_root_vid(sv, al_at(st, 1));
        let others = xan_t18a_filter((|m| {
            (!(al_eq(m, sym("bool"))))
        }), ms);
        let tags = xan_t18a_no_tags(others, xan_list_map(
            (|m| {
                sym("no")
            }),
            others
        ), None);
        let rest = xan_t18a_bool_ne(sv, root, st);
        let rs = (if others.is_none() { None } else { (if tags.is_none() { vec![rest] } else { xan_list_map(
            (|tg| {
                xan_st_assert_val_tag_eq(rest, root, tg)
            }),
            tags
        ) }) });
        xan_vc_prune_states(
            cons(
                xan_t18a_bool_is(sv, root, xan_st_true_id(), 3, st),
                cons(xan_t18a_bool_is(sv, root, xan_st_false_id(), 14, st), rs)
            ),
            None
        )
    }
}

/// State where the scrutinee (its narrowed view and root term alike, one runtime value) is the boolean term `b`.
// local
fn xan_t18a_bool_is(sv: Val, root: Val, b: i64, tag: i64, st: Val) -> Val {
    xan_st_assert_val_tag_eq(xan_st_add_teq(xan_st_add_teq(st, sv, b), root, b), root, tag)
}

/// State where the scrutinee is neither `t` nor `nil`.
// local
fn xan_t18a_bool_ne(sv: Val, root: Val, st: Val) -> Val {
    let s1 = xan_st_add_tne(xan_st_add_tne(st, sv, xan_st_true_id()), sv, xan_st_false_id());
    xan_st_add_tne(xan_st_add_tne(s1, root, xan_st_true_id()), root, xan_st_false_id())
}

/// The inner pattern of a type pattern on every narrowed value.
/// A value narrowed to a data type is expanded into its variants first, as the ADT match does for its scrutinee.
// local
fn xan_t18a_ty_subs(p: Val, brs: Val, env: Val, genv: Val, trust_inv: Val, macc: Val, facc: Val) -> Val {
    if brs.is_none() {
        cons(true, vec![macc, facc])
    } else {
        let b = head(brs);
        let k = al_at(b, 1);
        let adt = (pairp(k) && al_eq(head(k), sym("data")));
        xan_let_ok(
            (sts(
                if al_truthy(&(adt)) {
                    xan_vc_expand_adt_sts(al_at(b, 0), k, vec![al_at(b, 2)], genv, None)
                } else {
                    cons(true, vec![al_at(b, 2)])
                }
            ))(
                r(
                    xan_vc_match_arm_sts(
                        p,
                        al_at(b, 0),
                        k,
                        env,
                        sts,
                        genv,
                        None,
                        (if al_truthy(&(trust_inv)) { (!al_truthy(&(xan_utd_p(k)))) } else { None }),
                        None,
                        None
                    )
                )
            ),
            xan_t18a_ty_subs(p, tail(brs), env, genv, trust_inv, xan_append_fast(macc, al_at(r, 0)), xan_append_fast(facc, al_at(r, 1)))
        )
    }
}

/// Synthetic guard carrying an arm's defaults: `(__xt18a_dg (__xt18a_ds d ...) guard)`.
pub fn xan_t18a_dg_p(g: Val) -> bool {
    (
        pairp(g) &&
        (
            al_eq(head(g), sym("__xt18a_dg")) &&
            (pairp(tail(g)) && (pairp(head(tail(g))) && al_eq(head(head(tail(g))), sym("__xt18a_ds"))))
        )
    )
}

/// True when a clause guard is a real `:when` guard (not only the carrier of defaults).
pub fn xan_t18a_real_guard_p(hasg: Val, g: Val) -> bool {
    if al_truthy(&(hasg)) {
        (!(al_truthy(&(xan_t18a_dg_p(g))) && al_eq(nth(2, g), true)))
    } else {
        None
    }
}

/// Guard phase of a match arm: phase 2 first (every pending default of each matched state, in written order,
/// evaluated in the scope enclosing the match), then the real `:when` guard. Returns `(cons t (run . guard-false))`.
pub fn xan_t18a_guard_ests(hasg: Val, guard: Val, ests: Val, env: Val, genv: Val) -> Val {
    if al_truthy(&(xan_t18a_dg_p(guard))) {
        xan_let_ok(
            (e2(xan_t18a_run_dflts(ests, tail(head(tail(guard))), env, genv, None)))(),
            if al_eq(nth(2, guard), true) {
                cons(true, cons(e2, None))
            } else {
                xan_vc_eval_guard_ests(nth(2, guard), e2, genv, None, None)
            }
        )
    } else if al_truthy(&(xan_list_any_p(
        (|es| {
            head(es).contains_key(xan_t18a_pend_key())
        }),
        ests
    ))) {
        cons(None, "Internal verifier error: record pattern defaults without their carrier guard")
    } else if al_truthy(&(hasg)) {
        xan_vc_eval_guard_ests(guard, ests, genv, None, None)
    } else {
        cons(true, cons(ests, None))
    }
}

/// Run the pending defaults of every matched state.
// local
fn xan_t18a_run_dflts(ests: Val, ds: Val, env: Val, genv: Val, acc: Val) -> Val {
    if ests.is_none() {
        cons(true, acc)
    } else {
        let es = head(ests);
        let pend = al_map_get_or(head(es), xan_t18a_pend_key(), None);
        xan_let_ok(
            (r(xan_t18a_run_pend(pend, ds, env, vec![cons(map_del(head(es), xan_t18a_pend_key()), tail(es))], genv)))(),
            if (al_wrap((xan_proper_list_len(acc) + xan_proper_list_len(r))) > 128) {
                cons(None, "Verification failed: branch limit (128) exceeded")
            } else {
                xan_t18a_run_dflts(tail(ests), ds, env, genv, xan_append_fast(acc, r))
            }
        )
    }
}

/// Evaluate pending defaults `(binder . index)` in order on every state, binding each result.
// local
fn xan_t18a_run_pend(pend: Val, ds: Val, env: Val, ests: Val, genv: Val) -> Val {
    if pend.is_none() {
        cons(true, ests)
    } else {
        xan_let_ok(
            (r(xan_t18a_eval_dflt(head(head(pend)), nth(tail(head(pend)), ds), env, ests, genv, None)))(),
            xan_t18a_run_pend(tail(pend), ds, env, r, genv)
        )
    }
}

/// One default on every state: evaluated with the enclosing environment, bound into the arm's environment.
// local
fn xan_t18a_eval_dflt(b: Val, d: Val, env: Val, ests: Val, genv: Val, acc: Val) -> Val {
    if ests.is_none() {
        cons(true, acc)
    } else {
        let es = head(ests);
        xan_let_ok(
            (brs(xan_vc_eval(d, env, tail(es), genv, None)))(),
            xan_t18a_eval_dflt(b, d, env, tail(ests), genv, xan_append_fast(
                acc,
                xan_list_map(
                    (|br| {
                        cons(
                            if al_eq(b, sym("_")) {
                                head(es)
                            } else {
                                map_put(head(es), b, cons(al_at(br, 0), al_at(br, 1)))
                            },
                            al_at(br, 2)
                        )
                    }),
                    brs
                )
            ))
        )
    }
}

/// A typed match carries the `__xt18a_end` arm (its static exhaustiveness belongs to the compiler's checker).
pub fn xan_t18a_typed_cls_p(cls: Val) -> bool {
    if pairp(cls) {
        xan_list_any_p(
            (|cl| {
                (pairp(cl) && al_eq(head(cl), sym("__xt18a_end")))
            }),
            cls
        )
    } else {
        None
    }
}

/// Pattern heads the audit walks as structure: record, field and type encodings.
pub fn xan_t18a_pat_head_p(hd: Val) -> bool {
    (
        al_eq(hd, sym("__xt18a_rec")) ||
        (
            al_eq(hd, sym("__xt18a_f")) ||
            (
                al_eq(hd, sym("__xt18a_ty")) ||
                (al_eq(hd, sym("__xt18a_srec")) || al_eq(hd, sym("__xt18a_sf")))
            )
        )
    )
}

/// Expression heads of the synthetic default carrier.
pub fn xan_t18a_expr_head_p(hd: Val) -> bool {
    (al_eq(hd, sym("__xt18a_dg")) || al_eq(hd, sym("__xt18a_ds")))
}

/// True when every arm of a match can run on a structural record scrutinee: record, type, wildcard and
/// fallthrough-marker patterns only.
pub fn xan_t18a_t15_arms_p(cls: Val) -> bool {
    xan_list_all_p(
        (|cl| {
            if pairp(cl) {
                {
                    let p = head(cl);
                    if al_eq(p, sym("_")) {
                        true
                    } else {
                        (if al_eq(p, sym("__xt18a_end")) { true } else { xan_t18a_new_pat_p(p) })
                    }
                }
            } else {
                None
            }
        }),
        cls
    )
}

/// Wave-T15 delegation for `(match r ...)` on a record value `r`: record patterns are resolved against the record's
/// declared fields (accessors, presence flags, closedness) and the arms are rewritten by the Wave-T15 walker.
pub fn xan_t18a_t15_match(e: Val, sr: Val, wenv: Val, want: Val) -> Val {
    let rc = al_at(wenv, 1);
    let cls = xan_list_map(
        (|cl| {
            cons(xan_t18a_t15_pat(head(cl), al_at(sr, 2), rc), tail(cl))
        }),
        tail(tail(e))
    );
    let r = xan_t15_rw_arms(cls, wenv, want, true, None, None);
    if (al_at(r, 0)).is_none() {
        r
    } else {
        xan_t15_ok(cons(sym("match"), cons(al_at(sr, 1), al_at(r, 1))), xan_t15_join_kinds(al_at(r, 2)))
    }
}

/// Resolve one pattern against record shape `sname` (other patterns are kept).
// local
fn xan_t18a_t15_pat(p: Val, sname: String, rc: Val) -> Val {
    if (pairp(p) && al_eq(head(p), sym("__xt18a_ty"))) {
        vec![sym("__xt18a_ty"), head(tail(p)), xan_t18a_t15_pat(nth(2, p), sname, rc)]
    } else if (pairp(p) && al_eq(head(p), sym("__xt18a_rec")) && (al_at(rc, 1)).contains_key(sname)) {
        let ri = (al_at(rc, 1)).get(sname);
        let fs = tail(tail(p));
        let listed = xan_list_map(
            (|f| {
                head(head(tail(head(tail(f))))).to_string()
            }),
            fs
        );
        cons(
            sym("__xt18a_srec"),
            cons(
                vec![
                    sym("quote"),
                    vec![
                        al_eq(head(head(tail(head(tail(p))))), sym("closed")),
                        al_at(ri, 1),
                        xan_t18a_t15_unlisted(ri, al_at(ri, 2), listed, None)
                    ]
                ],
                xan_list_map(
                    (|f| {
                        xan_t18a_t15_field(f, ri, rc)
                    }),
                    fs
                )
            )
        )
    } else {
        p
    }
}

/// Presence of every declared key a pattern does not list: `t` (required, always present), `(slot accessor)` (a
/// never-nil optional key) or its flag accessor.
// local
fn xan_t18a_t15_unlisted(ri: Val, fs: Val, listed: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else if al_truthy(&(member(al_at(head(fs), 0), listed))) {
        xan_t18a_t15_unlisted(ri, tail(fs), listed, acc)
    } else {
        xan_t18a_t15_unlisted(ri, tail(fs), listed, cons(
            (if al_truthy(&(al_at(head(fs), 1))) { true } else { (if al_truthy(&(xan_t15_nonnil_ty_p(al_at(head(fs), 2)))) { vec![sym("slot"), xan_t15_rec_op(al_at(ri, 0), xan_t15_kfield(al_at(head(fs), 3)))] } else { xan_t15_rec_op(al_at(ri, 0), xan_t15_hfield(al_at(head(fs), 3))) }) }),
            acc
        ))
    }
}

/// One field: `(__xt18a_sf (quote (k mode idx value-accessor presence-accessor)) sub)`; an undeclared key has no
/// accessors, a required key no presence flag, and an optional key of a never-nil type is present exactly when its
/// slot is non-nil (`slot`, the Wave-T15 get-or rule); a record sub-pattern of a record-typed field is resolved too.
// local
fn xan_t18a_t15_field(f: Val, ri: Val, rc: Val) -> Val {
    let spec = head(tail(head(tail(f))));
    let k = head(spec).to_string();
    let fd = xan_t18a_t15_field_of(al_at(ri, 2), k);
    let kacc = (if fd.is_none() { None } else { xan_t15_rec_op(al_at(ri, 0), xan_t15_kfield(al_at(fd, 3))) });
    let hacc = (if (fd.is_none() || al_truthy(&(al_at(fd, 1)))) { None } else { (if al_truthy(&(xan_t15_nonnil_ty_p(al_at(fd, 2)))) { sym("slot") } else { xan_t15_rec_op(al_at(ri, 0), xan_t15_hfield(al_at(fd, 3))) }) });
    let fty = (if fd.is_none() { None } else { al_at(fd, 2) });
    let sub = if (symbolp(fty) && (!fty.is_none()) && (al_at(rc, 1)).contains_key(fty.to_string())) {
        xan_t18a_t15_pat(nth(2, f), fty.to_string(), rc)
    } else {
        nth(2, f)
    };
    vec![
        sym("__xt18a_sf"),
        vec![sym("quote"), vec![head(spec), nth(1, spec), nth(2, spec), kacc, hacc]],
        sub
    ]
}

/// Declared field of a record shape by key.
// local
fn xan_t18a_t15_field_of(fs: Val, k: String) -> Val {
    if fs.is_none() {
        None
    } else if (al_at(head(fs), 0) == k) {
        head(fs)
    } else {
        xan_t18a_t15_field_of(tail(fs), k)
    }
}

/// Evaluate accessor `acc` on the scrutinee through a reserved binder, reusing the struct model's facts.
// local
fn xan_t18a_acc_env(sv: Val, sk: Val, env: Val) -> Val {
    map_put(env, sym("__xt18a_s"), cons(sv, sk))
}

/// One resolved field on one row `(vec env st)`: returns `(cons t (vec rows fall-states))`.
// local
fn xan_t18a_sfield_row(spec: Val, sub: Val, sv: Val, sk: Val, rclosed: bool, row: Val, genv: Val) -> Val {
    let env = al_at(row, 0);
    let st = al_at(row, 1);
    let mode = nth(1, spec);
    let kacc = nth(3, spec);
    let hacc = nth(4, spec);
    if (kacc.is_none() && (!al_truthy(&(rclosed)))) {
        cons(
            None,
            concat("Unmodelled record pattern: key ", head(spec).to_string(), " is not declared by an open record type")
        )
    } else if kacc.is_none() {
        xan_t18a_sfield_absent(spec, sub, env, st, genv)
    } else if al_eq(hacc, sym("slot")) {
        xan_t18a_sfield_slot(spec, sub, sv, sk, env, st, genv)
    } else {
        xan_let_ok(
            (pr(
                if hacc.is_none() {
                    cons(true, cons(vec![st], None))
                } else {
                    xan_vc_eval_cond(vec![hacc, sym("__xt18a_s")], xan_t18a_acc_env(sv, sk, env), st, genv)
                }
            ))(
                vr(xan_t18a_sfield_present(spec, sub, sv, sk, env, head(pr), genv, None, None)),
                ar(xan_t18a_sfield_absent_all(spec, sub, env, tail(pr), genv, None, None))
            ),
            cons(
                true,
                vec![xan_append_fast(al_at(vr, 0), al_at(ar, 0)), xan_append_fast(al_at(vr, 1), al_at(ar, 1))]
            )
        )
    }
}

/// Never-nil optional field: read the slot once; its nil side is the absent key, its non-nil side the present value.
// local
fn xan_t18a_sfield_slot(spec: Val, sub: Val, sv: Val, sk: Val, env: Val, st: Val, genv: Val) -> Val {
    xan_let_ok(
        (brs(xan_vc_eval(vec![nth(3, spec), sym("__xt18a_s")], xan_t18a_acc_env(sv, sk, env), st, genv, None)))(vs(xan_t18a_views_all(brs, genv, None))),
        {
            let nils = xan_t18a_filter((|v| {
                al_eq(al_at(v, 1), sym("null"))
            }), vs);
            let vals = xan_t18a_filter((|v| {
                (!(al_eq(al_at(v, 1), sym("null"))))
            }), vs);
            xan_let_ok(
                (pr(xan_t18a_sfield_views(nth(1, spec), sub, env, vals, genv, None, None)))(
                    ar(
                        xan_t18a_sfield_absent_all(spec, sub, env, xan_list_map(
                            (|v| {
                                al_at(v, 2)
                            }),
                            nils
                        ), genv, None, None)
                    )
                ),
                cons(
                    true,
                    vec![xan_append_fast(al_at(pr, 0), al_at(ar, 0)), xan_append_fast(al_at(pr, 1), al_at(ar, 1))]
                )
            )
        }
    )
}

/// Non-nil views of every read branch.
// local
fn xan_t18a_views_all(brs: Val, genv: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, acc)
    } else {
        xan_let_ok(
            (vs(xan_t18a_nonnull_views(head(brs), genv)))(),
            xan_t18a_views_all(tail(brs), genv, xan_append_fast(acc, vs))
        )
    }
}

/// Present field on every state: read the value and match (or bind) the sub-pattern.
// local
fn xan_t18a_sfield_present(spec: Val, sub: Val, sv: Val, sk: Val, env: Val, sts: Val, genv: Val, racc: Val, facc: Val) -> Val {
    if sts.is_none() {
        cons(true, vec![racc, facc])
    } else {
        xan_let_ok(
            (brs(
                xan_vc_eval(
                    vec![nth(3, spec), sym("__xt18a_s")],
                    xan_t18a_acc_env(sv, sk, env),
                    head(sts),
                    genv,
                    None
                )
            ))(r(xan_t18a_sfield_brs(nth(1, spec), sub, env, brs, genv, None, None))),
            xan_t18a_sfield_present(spec, sub, sv, sk, env, tail(sts), genv, xan_append_fast(racc, al_at(r, 0)), xan_append_fast(facc, al_at(r, 1)))
        )
    }
}

/// Match or bind the sub-pattern on every read value branch; a nullable slot is split on `null` first so the
/// non-nil side carries the narrowed kind (exact: a nil value simply matches the sub-pattern against nil).
// local
fn xan_t18a_sfield_brs(mode: Val, sub: Val, env: Val, brs: Val, genv: Val, racc: Val, facc: Val) -> Val {
    if brs.is_none() {
        cons(true, vec![racc, facc])
    } else {
        let b = head(brs);
        xan_let_ok(
            (vs(xan_t18a_nonnull_views(b, genv)))(),
            xan_let_ok(
                (r(xan_t18a_sfield_views(mode, sub, env, vs, genv, None, None)))(),
                xan_t18a_sfield_brs(mode, sub, env, tail(brs), genv, xan_append_fast(racc, al_at(r, 0)), xan_append_fast(facc, al_at(r, 1)))
            )
        )
    }
}

/// Views `(vec vid kind st)` of a read value: itself, or for a nullable kind its nil and narrowed non-nil sides.
// local
fn xan_t18a_nonnull_views(b: Val, genv: Val) -> Val {
    if (!(al_truthy(&(xan_opt_kind_p(xan_strip_utd(al_at(b, 1))))))) {
        cons(true, vec![b])
    } else {
        let env = map_put(HashMap::new(), sym("__xt18a_v"), cons(al_at(b, 0), al_at(b, 1)));
        xan_let_ok(
            (cr(xan_vc_eval_cond(vec![sym("null"), sym("__xt18a_v")], env, al_at(b, 2), genv)))(),
            {
                let nn = xan_vc_narrow_nonnull_ests(
                    vec![sym("null"), sym("__xt18a_v")],
                    None,
                    xan_vc_tag_env(env, tail(cr), None)
                );
                cons(
                    true,
                    xan_append_fast(
                        xan_list_map(
                            (|s| {
                                vec![xan_st_false_id(), sym("null"), s]
                            }),
                            head(cr)
                        ),
                        xan_list_map(
                            (|es| {
                                let bk = head(es).get(sym("__xt18a_v"));
                                vec![head(bk), tail(bk), tail(es)]
                            }),
                            nn
                        )
                    )
                )
            }
        )
    }
}

/// Match or bind the sub-pattern on each value view.
// local
fn xan_t18a_sfield_views(mode: Val, sub: Val, env: Val, vs: Val, genv: Val, racc: Val, facc: Val) -> Val {
    if vs.is_none() {
        cons(true, vec![racc, facc])
    } else if al_eq(mode, sym("dflt")) {
        let b = head(vs);
        xan_t18a_sfield_views(mode, sub, env, tail(vs), genv, cons(
            vec![
                (if al_eq(sub, sym("_")) { env } else { map_put(env, sub, cons(al_at(b, 0), al_at(b, 1))) }),
                al_at(b, 2)
            ],
            racc
        ), facc)
    } else {
        let b = head(vs);
        xan_let_ok(
            (r(
                xan_vc_match_arm_sts(
                    sub,
                    al_at(b, 0),
                    al_at(b, 1),
                    env,
                    vec![al_at(b, 2)],
                    genv,
                    None,
                    None,
                    None,
                    None
                )
            ))(),
            xan_t18a_sfield_views(mode, sub, env, tail(vs), genv, xan_append_fast(
                racc,
                xan_list_map(
                    (|es| {
                        vec![head(es), tail(es)]
                    }),
                    al_at(r, 0)
                )
            ), xan_append_fast(facc, al_at(r, 1)))
        )
    }
}

/// Absent field on every state.
// local
fn xan_t18a_sfield_absent_all(spec: Val, sub: Val, env: Val, sts: Val, genv: Val, racc: Val, facc: Val) -> Val {
    if sts.is_none() {
        cons(true, vec![racc, facc])
    } else {
        xan_let_ok(
            (r(xan_t18a_sfield_absent(spec, sub, env, head(sts), genv)))(),
            xan_t18a_sfield_absent_all(spec, sub, env, tail(sts), genv, xan_append_fast(racc, al_at(r, 0)), xan_append_fast(facc, al_at(r, 1)))
        )
    }
}

/// Absent field on one state: a required key falls through, an optional one matches nil, a default is pending.
// local
fn xan_t18a_sfield_absent(spec: Val, sub: Val, env: Val, st: Val, genv: Val) -> Val {
    let mode = nth(1, spec);
    if al_eq(mode, sym("req")) {
        cons(true, vec![None, vec![st]])
    } else if al_eq(mode, sym("dflt")) {
        cons(
            true,
            vec![
                vec![
                    vec![
                        map_put(env, xan_t18a_pend_key(), xan_append_fast(al_map_get_or(env, xan_t18a_pend_key(), None), vec![cons(sub, nth(2, spec))])),
                        st
                    ]
                ],
                None
            ]
        )
    } else {
        xan_let_ok(
            (r(
                xan_vc_match_arm_sts(
                    sub,
                    xan_st_false_id(),
                    sym("null"),
                    env,
                    vec![st],
                    genv,
                    None,
                    None,
                    None,
                    None
                )
            ))(),
            cons(
                true,
                vec![
                    xan_list_map(
                        (|es| {
                            vec![head(es), tail(es)]
                        }),
                        al_at(r, 0)
                    ),
                    al_at(r, 1)
                ]
            )
        )
    }
}

/// Apply one resolved field to every row.
// local
fn xan_t18a_sfield_rows(f: Val, sv: Val, sk: Val, rclosed: bool, rows: Val, genv: Val, racc: Val, facc: Val) -> Val {
    if rows.is_none() {
        cons(true, vec![racc, facc])
    } else {
        xan_let_ok(
            (r(xan_t18a_sfield_row(head(tail(head(tail(f)))), nth(2, f), sv, sk, rclosed, head(rows), genv)))(),
            xan_t18a_sfield_rows(f, sv, sk, rclosed, tail(rows), genv, xan_append_fast(racc, al_at(r, 0)), xan_append_fast(facc, al_at(r, 1)))
        )
    }
}

/// Closed pattern on a closed record: every declared key the pattern does not list must be absent.
// local
fn xan_t18a_unlisted_rows(accs: Val, sv: Val, sk: Val, rows: Val, genv: Val, facc: Val) -> Val {
    if (accs.is_none() || rows.is_none()) {
        cons(true, vec![rows, facc])
    } else if al_eq(head(accs), true) {
        cons(
            true,
            vec![
                None,
                xan_append_fast(
                    facc,
                    xan_list_map(
                        (|r| {
                            al_at(r, 1)
                        }),
                        rows
                    )
                )
            ]
        )
    } else if pairp(head(accs)) {
        xan_let_ok(
            (r(xan_t18a_slot_rows(head(tail(head(accs))), sv, sk, rows, genv, None, None)))(),
            xan_t18a_unlisted_rows(tail(accs), sv, sk, al_at(r, 0), genv, xan_append_fast(facc, al_at(r, 1)))
        )
    } else {
        xan_let_ok(
            (r(xan_t18a_flag_rows(head(accs), sv, sk, rows, genv, None, None)))(),
            xan_t18a_unlisted_rows(tail(accs), sv, sk, al_at(r, 0), genv, xan_append_fast(facc, al_at(r, 1)))
        )
    }
}

/// Split rows on a never-nil optional slot: nil (absent) rows continue, non-nil (present) ones fall through.
// local
fn xan_t18a_slot_rows(kacc: Val, sv: Val, sk: Val, rows: Val, genv: Val, racc: Val, facc: Val) -> Val {
    if rows.is_none() {
        cons(true, vec![racc, facc])
    } else {
        let row = head(rows);
        xan_let_ok(
            (brs(
                xan_vc_eval(
                    vec![kacc, sym("__xt18a_s")],
                    xan_t18a_acc_env(sv, sk, al_at(row, 0)),
                    al_at(row, 1),
                    genv,
                    None
                )
            ))(vs(xan_t18a_views_all(brs, genv, None))),
            xan_t18a_slot_rows(kacc, sv, sk, tail(rows), genv, xan_append_fast(
                racc,
                xan_list_map(
                    (|v| {
                        vec![al_at(row, 0), al_at(v, 2)]
                    }),
                    xan_t18a_filter((|v| {
                        al_eq(al_at(v, 1), sym("null"))
                    }), vs)
                )
            ), xan_append_fast(
                facc,
                xan_list_map(
                    (|v| {
                        al_at(v, 2)
                    }),
                    xan_t18a_filter((|v| {
                        (!(al_eq(al_at(v, 1), sym("null"))))
                    }), vs)
                )
            ))
        )
    }
}

/// Split rows on a presence flag: absent rows continue, present ones fall through.
// local
fn xan_t18a_flag_rows(hacc: Val, sv: Val, sk: Val, rows: Val, genv: Val, racc: Val, facc: Val) -> Val {
    if rows.is_none() {
        cons(true, vec![racc, facc])
    } else {
        let row = head(rows);
        xan_let_ok(
            (cr(
                xan_vc_eval_cond(
                    vec![hacc, sym("__xt18a_s")],
                    xan_t18a_acc_env(sv, sk, al_at(row, 0)),
                    al_at(row, 1),
                    genv
                )
            ))(),
            xan_t18a_flag_rows(hacc, sv, sk, tail(rows), genv, xan_append_fast(
                racc,
                xan_list_map(
                    (|s| {
                        vec![al_at(row, 0), s]
                    }),
                    tail(cr)
                )
            ), xan_append_fast(facc, head(cr)))
        )
    }
}

/// A resolved record pattern on a structural record value (validated by its typed boundary).
pub fn xan_t18a_vc_srec(pat: Val, sv: Val, sk0: Val, env: Val, st: Val, genv: Val) -> Val {
    let spec = head(tail(head(tail(pat))));
    let pclosed = nth(0, spec);
    let rclosed = nth(1, spec);
    if (!al_truthy(&(xan_t18a_rec_kind_p(sk0)))) {
        cons(
            None,
            concat("Unmodelled record pattern on a value of kind ", sk0.to_string(), " (a structural record is expected)")
        )
    } else if (al_truthy(&(pclosed)) && (!al_truthy(&(rclosed)))) {
        cons(None, "Unmodelled record pattern: a closed pattern on an open record type")
    } else {
        xan_let_ok(
            (r(xan_t18a_sfields(tail(tail(pat)), sv, sk0, rclosed, vec![vec![env, st]], genv, None)))(
                c(
                    if al_truthy(&(pclosed)) {
                        xan_t18a_unlisted_rows(nth(2, spec), sv, sk0, al_at(r, 0), genv, None)
                    } else {
                        cons(true, vec![al_at(r, 0), None])
                    }
                )
            ),
            cons(
                true,
                vec![
                    xan_list_map(
                        (|row| {
                            cons(al_at(row, 0), al_at(row, 1))
                        }),
                        al_at(c, 0)
                    ),
                    xan_append_fast(al_at(r, 1), al_at(c, 1))
                ]
            )
        )
    }
}

/// Apply the resolved fields in written order.
// local
fn xan_t18a_sfields(fs: Val, sv: Val, sk: Val, rclosed: bool, rows: Val, genv: Val, facc: Val) -> Val {
    if (fs.is_none() || rows.is_none()) {
        cons(true, vec![rows, facc])
    } else {
        xan_let_ok(
            (r(xan_t18a_sfield_rows(head(fs), sv, sk, rclosed, rows, genv, None, None)))(),
            xan_t18a_sfields(tail(fs), sv, sk, rclosed, al_at(r, 0), genv, xan_append_fast(facc, al_at(r, 1)))
        )
    }
}

