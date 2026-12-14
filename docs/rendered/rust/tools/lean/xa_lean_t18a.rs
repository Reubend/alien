// [Alien pure view (rust) | 87 fns, 0 structs | 0 effectful]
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

/// A bindable name: a symbol other than nil and t.
// local
fn xal_t18a_name_sym_p(x: Val) -> bool {
    (symbolp(x) && ((!x.is_none()) && (!(al_eq(x, true)))))
}

/// Lowercased name of a non-nil symbol, or "" for anything else.
// local
fn xal_t18a_nm(x: Val) -> String {
    if (symbolp(x) && (!x.is_none())) {
        string_downcase(x.to_string())
    } else {
        ""
    }
}

/// True for one of the four reserved optional-binding form names.
pub fn xal_t18a_bform_p(x: Val) -> bool {
    let s = xal_t18a_nm(x);
    ((s == "if-some") || ((s == "when-some") || ((s == "if-match") || (s == "when-match"))))
}

/// A bindable variable of a binding form: a name symbol that is not a keyword.
// local
fn xal_t18a_var_p(x: Val) -> bool {
    (if al_truthy(&(xal_t18a_name_sym_p(x))) { (!al_truthy(&(xal_t15_kw_p(x)))) } else { None })
}

/// Shallow scan for a symbol spelling the reserved `__xt18a_` prefix; quoted data is skipped.
// local
fn xal_t18a_find_res(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)) {
        if al_eq(head(head(stk)), sym("quote")) {
            xal_t18a_find_res(tail(stk))
        } else {
            xal_t18a_find_res(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
        }
    } else if al_truthy(&(xal_str_contains_p(xal_t18a_nm(head(stk)), "__xt18a_"))) {
        head(stk)
    } else {
        xal_t18a_find_res(tail(stk))
    }
}

/// Fast path: does the program spell any Wave-T18A head (`record`, `:` or a binding form) outside quoted data?
// local
fn xal_t18a_present_p(stk: Val) -> bool {
    if stk.is_none() {
        None
    } else if pairp(head(stk)) {
        if al_eq(head(head(stk)), sym("quote")) {
            xal_t18a_present_p(tail(stk))
        } else {
            xal_t18a_present_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
        }
    } else if al_truthy(&({
        let s = xal_t18a_nm(head(stk));
        if (s == "record") {
            true
        } else {
            (if (s == ":") { true } else { xal_t18a_bform_p(head(stk)) })
        }
    })) {
        true
    } else {
        xal_t18a_present_p(tail(stk))
    }
}

/// Wave-T18A pre-pass entry: reject reserved spellings, then validate and lower every form.
pub fn xal_t18a_desugar(forms: Val) -> Val {
    let rs = xal_t18a_find_res(vec![forms]);
    if (!rs.is_none()) {
        cons(None, concat("Reserved extractor name is not allowed in source: ", rs.to_string()))
    } else if (!al_truthy(&(xal_t18a_present_p(vec![forms])))) {
        cons(true, xal_t18a_adt_pass(forms, xal_t18a_variants(forms, HashMap::new())))
    } else {
        xal_let_ok(
            (fs(xal_t18a_dx_list(forms, 0, None)))(),
            xal_t18a_ty_pass(xal_t18a_adt_pass(fs, xal_t18a_variants(fs, HashMap::new())), xal_t18a_ty_ctx(fs, HashMap::new(), HashMap::new()), None, None)
        )
    }
}

/// Rewrite every element of a list at gensym depth `d`.
// local
fn xal_t18a_dx_list(xs: Val, d: i64, acc: Val) -> Val {
    if (!pairp(xs)) {
        cons(true, xal_append_fast(reverse(acc), xs))
    } else {
        xal_let_ok((e(xal_t18a_dx(head(xs), d)))(), xal_t18a_dx_list(tail(xs), d, cons(e, acc)))
    }
}

/// Name a definition form binds, or nil.
// local
fn xal_t18a_def_name(e: Val) -> Val {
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
fn xal_t18a_dx(e: Val, d: i64) -> Val {
    if (!(pairp(e) && al_truthy(&(xal_proper_list_p(e))))) {
        cons(true, e)
    } else if al_eq(head(e), sym("quote")) {
        cons(true, e)
    } else if al_truthy(&(xal_t18a_bform_p(head(e)))) {
        xal_let_ok((lo(xal_t18a_lower_bform(e, d)))(), xal_t18a_dx(lo, al_wrap((d + 1))))
    } else if ((al_truthy(&(xal_t15c_def_head_p(head(e)))) || al_eq(head(e), sym("defmacro"))) &&
        al_truthy(&(xal_t18a_bform_p(xal_t18a_def_name(e))))) {
        cons(None, concat("Cannot redefine builtin/special op '", xal_t18a_nm(xal_t18a_def_name(e)), "'"))
    } else if al_eq(head(e), sym("match")) {
        xal_t18a_dx_match(e, d)
    } else if (al_eq(head(e), sym("case")) && pairp(tail(e))) {
        xal_let_ok(
            (k(xal_t18a_dx(head(tail(e)), d)))(cls(xal_t18a_dx_case(tail(tail(e)), d, None))),
            cons(true, cons(sym("case"), cons(k, cls)))
        )
    } else if al_eq(head(e), sym("->>")) {
        let bad = xal_t18a_bad_step(tail(e));
        if bad.is_none() {
            xal_t18a_dx_list(e, d, None)
        } else {
            cons(None, concat("Invalid ->> step: ", format_sexp(bad)))
        }
    } else {
        xal_t18a_dx_list(e, d, None)
    }
}

/// `case` clauses: datums verbatim, bodies rewritten.
// local
fn xal_t18a_dx_case(cls: Val, d: i64, acc: Val) -> Val {
    if (!pairp(cls)) {
        cons(true, reverse(acc))
    } else if (!(pairp(head(cls)) && al_truthy(&(xal_proper_list_p(head(cls)))))) {
        xal_t18a_dx_case(tail(cls), d, cons(head(cls), acc))
    } else {
        xal_let_ok(
            (b(xal_t18a_dx_list(tail(head(cls)), d, None)))(),
            xal_t18a_dx_case(tail(cls), d, cons(cons(head(head(cls)), b), acc))
        )
    }
}

/// First `->>` step headed by a binding form (a bad thread head, like every other special form), or nil.
// local
fn xal_t18a_bad_step(steps: Val) -> Val {
    if (!pairp(steps)) {
        None
    } else if (al_truthy(&(xal_t18a_bform_p(head(steps)))) ||
        (pairp(head(steps)) && al_truthy(&(xal_t18a_bform_p(head(head(steps))))))) {
        head(steps)
    } else {
        xal_t18a_bad_step(tail(steps))
    }
}

/// Gensym `__xt18a_g<d>_<i>`: depth-indexed so a nested form never captures an outer one's temporaries.
// local
fn xal_t18a_gs(d: i64, i: i64) -> Val {
    string_to_symbol(concat("__xt18a_g", d.to_string(), "_", i.to_string()))
}

/// Validate one binding-list entry `(x e)` or `((x T) e)`.
// local
fn xal_t18a_bind_ok_p(b: Val) -> bool {
    if pairp(b) {
        if al_truthy(&(xal_proper_list_p(b))) {
            if (xal_proper_list_len(b) == 2) {
                al_or(
                    xal_t18a_var_p(head(b)),
                    || if pairp(head(b)) {
                        if al_truthy(&(xal_proper_list_p(head(b)))) {
                            (if (xal_proper_list_len(head(b)) == 2) { xal_t18a_var_p(head(head(b))) } else { None })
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
fn xal_t18a_parse_binds(b: Val, who: String) -> Val {
    let msg = concat(who, ": expected (var expr) or ((var expr) ...) with valid variable symbols");
    if (!(pairp(b) && al_truthy(&(xal_proper_list_p(b))))) {
        cons(None, msg)
    } else if symbolp(head(b)) {
        if al_truthy(&(xal_t18a_bind_ok_p(b))) {
            cons(true, vec![b])
        } else {
            cons(None, msg)
        }
    } else if al_truthy(&(xal_list_all_p(
        (|x| {
            xal_t18a_bind_ok_p(x)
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
fn xal_t18a_nest(gs: Val, dflt: Val, inner: Val) -> Val {
    if gs.is_none() {
        inner
    } else {
        vec![sym("if"), vec![sym("null"), head(gs)], dflt, xal_t18a_nest(tail(gs), dflt, inner)]
    }
}

/// `let` binding each user binder (exactly as written, typed or not) to its gensym.
// local
fn xal_t18a_user_let(bs: Val, gs: Val, body: Val) -> Val {
    vec![sym("let"), xal_t18a_zip_binds(bs, gs, None), body]
}

/// Pair binders with gensyms: `((lhs1 g1) ...)`.
// local
fn xal_t18a_zip_binds(bs: Val, gs: Val, acc: Val) -> Val {
    if (bs.is_none() || gs.is_none()) {
        reverse(acc)
    } else {
        xal_t18a_zip_binds(tail(bs), tail(gs), cons(vec![head(head(bs)), head(gs)], acc))
    }
}

/// Lower `(if-some binds then else)`: one else, no capture, every binder re-narrowed before `then` (exact: a later
/// gensym is non-nil only when every earlier one was).
// local
fn xal_t18a_lower_some(bs: Val, then: Val, els: Val, d: i64) -> Val {
    let gs = xal_t18a_gens(xal_proper_list_len(bs), d, 0, None);
    let inits = xal_t18a_inits_full(bs, gs, None, None);
    let last_g = head(reverse(gs));
    let body = xal_t18a_nest(reverse(tail(reverse(gs))), els, xal_t18a_user_let(bs, gs, then));
    vec![sym("let*"), inits, vec![sym("if"), vec![sym("null"), last_g], els, body]]
}

/// Gensyms g0 .. g(n-1) at depth `d`.
// local
fn xal_t18a_gens(n: i64, d: i64, i: i64, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xal_t18a_gens(n, d, al_wrap((i + 1)), cons(xal_t18a_gs(d, i), acc))
    }
}

/// Initializers with each earlier binder in scope: `(gi (if (null g1) nil ... (let ((b1 g1) ...) ei)))`.
// local
fn xal_t18a_inits_full(bs: Val, gs: Val, pbs: Val, acc: Val) -> Val {
    if bs.is_none() {
        reverse(acc)
    } else {
        let pgs = xal_t18a_taken(gs, xal_proper_list_len(pbs));
        let e = head(tail(head(bs)));
        let init = if pbs.is_none() {
            e
        } else {
            xal_t18a_nest(pgs, None, xal_t18a_user_let(reverse(pbs), pgs, e))
        };
        xal_t18a_inits_full(tail(bs), gs, cons(head(bs), pbs), cons(vec![nth(xal_proper_list_len(pbs), gs), init], acc))
    }
}

/// First `n` elements of a list.
// local
fn xal_t18a_taken(xs: Val, n: i64) -> Val {
    if ((n <= 0) || (!pairp(xs))) {
        None
    } else {
        cons(head(xs), xal_t18a_taken(tail(xs), al_wrap((n - 1))))
    }
}

/// `(progn body ...)` or nil for an empty body.
// local
fn xal_t18a_progn(body: Val) -> Val {
    if body.is_none() {
        None
    } else {
        cons(sym("progn"), body)
    }
}

/// Lower one binding form (contract section 5), with the expander's diagnostics.
// local
fn xal_t18a_lower_bform(e: Val, d: i64) -> Val {
    let s = xal_t18a_nm(head(e));
    let n = xal_proper_list_len(e);
    if (s == "if-some") {
        if (n < 3) {
            cons(None, "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols")
        } else if (n > 4) {
            cons(None, "if-some: expected at most 1 else expression")
        } else {
            xal_let_ok(
                (bs(xal_t18a_parse_binds(nth(1, e), "if-some")))(),
                cons(true, xal_t18a_lower_some(bs, nth(2, e), (if (n == 4) { nth(3, e) } else { None }), d))
            )
        }
    } else if (s == "when-some") {
        if (n < 2) {
            cons(None, "when-some: expected (var expr) or ((var expr) ...) with valid variable symbols")
        } else {
            xal_let_ok(
                (bs(xal_t18a_parse_binds(nth(1, e), "when-some")))(),
                cons(true, xal_t18a_lower_some(bs, xal_t18a_progn(tail(tail(e))), None, d))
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
                    vec![nth(1, e), xal_t18a_progn(tail(tail(tail(e))))],
                    vec![sym("_"), None]
                ]
            )
        }
    }
}

/// Pattern rewrite result: `(vec t pattern defaults)` with defaults in written order, or `(vec nil msg nil)`.
// local
fn xal_t18a_pr(p: Val, ds: Val) -> Val {
    vec![true, p, ds]
}

/// Failure result of the pattern rewrite.
// local
fn xal_t18a_pbad(msg: String) -> Val {
    vec![None, msg, None]
}

/// The malformed-field diagnostic.
// local
fn xal_t18a_bad_field(it: Val) -> Val {
    xal_t18a_pbad(concat("Match error: malformed record field pattern ", format_sexp(it), ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"))
}

/// The pun / defaulted-binder diagnostic for a `t` or `nil` binder.
// local
fn xal_t18a_tnil_err(it: Val, k: String, nm: String) -> Val {
    xal_t18a_pbad(concat("Match error: record pattern pun ", format_sexp(it), " cannot bind ", nm, "; write (", k, " name)"))
}

/// `t` or `nil` (also spelled as symbols), the literals that may never bind.
// local
fn xal_t18a_tnil_p(x: Val) -> bool {
    (x.is_none() || (al_eq(x, true) || ((xal_t18a_nm(x) == "t") || (xal_t18a_nm(x) == "nil"))))
}

/// Split record items into `(fields . open-p)`, or nil when an `&open` is not last.
// local
fn xal_t18a_rec_items(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(reverse(acc), None)
    } else if (xal_t18a_nm(head(xs)) == "&open") {
        if tail(xs).is_none() {
            cons(reverse(acc), true)
        } else {
            None
        }
    } else {
        xal_t18a_rec_items(tail(xs), cons(head(xs), acc))
    }
}

/// Parse one field item into `(vec t (key mode sub dflt))` (mode `req`, `opt` or `dflt`), or a failure.
// local
fn xal_t18a_parse_field(it: Val) -> Val {
    if (!(pairp(it) && al_truthy(&(xal_proper_list_p(it))))) {
        xal_t18a_bad_field(it)
    } else {
        let k = head(it);
        let ks = xal_t18a_nm(k);
        let n = xal_proper_list_len(it);
        let opt2 = ((n >= 2) && (xal_t18a_nm(nth(1, it)) == ":opt"));
        if (!al_truthy(&(xal_t15_kw_p(k)))) {
            xal_t18a_pbad(concat("Match error: record pattern key must be a keyword symbol, got ", format_sexp(k)))
        } else if (n == 1) {
            let nm = (&ks[1..ks.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            if ((nm == "t") || (nm == "nil")) {
                xal_t18a_tnil_err(it, ks, nm)
            } else {
                vec![true, vec![ks, sym("req"), string_to_symbol(nm), None], None]
            }
        } else if ((n == 2) && (!al_truthy(&(opt2)))) {
            vec![true, vec![ks, sym("req"), nth(1, it), None], None]
        } else if ((n == 3) && al_truthy(&(opt2))) {
            vec![true, vec![ks, sym("opt"), nth(2, it), None], None]
        } else if ((n == 4) && al_truthy(&(opt2))) {
            let x = nth(2, it);
            if al_truthy(&(xal_t18a_tnil_p(x))) {
                xal_t18a_tnil_err(it, ks, (if x.is_none() { "nil" } else { xal_t18a_nm(x) }))
            } else if symbolp(x) {
                vec![true, vec![ks, sym("dflt"), x, nth(3, it)], None]
            } else {
                xal_t18a_pbad(concat("Match error: record pattern default for ", ks, " needs a binder or _ (a refutable pattern cannot follow a default)"))
            }
        } else {
            xal_t18a_bad_field(it)
        }
    }
}

/// A literal sub-pattern of a record field becomes a class test followed by the literal, the same runtime test,
/// so the model never compares an unvalidated map value against a literal directly.
// local
fn xal_t18a_lit_lower(p: Val) -> Val {
    if stringp(p) {
        vec![sym("__xt18a_ty"), vec![sym("quote"), sym("str")], p]
    } else if numberp(p) {
        vec![
            sym("__xt18a_ty"),
            vec![
                sym("quote"),
                if ((p >= -1152921504606846976) && (p <= 1152921504606846975)) {
                    sym("i64")
                } else {
                    sym("int")
                }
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
fn xal_t18a_rw_fields(its: Val, inor: bool, seen: Val, ds: Val, acc: Val) -> Val {
    if its.is_none() {
        vec![true, reverse(acc), ds]
    } else {
        let fr = xal_t18a_parse_field(head(its));
        if (al_at(fr, 0)).is_none() {
            fr
        } else {
            let f = al_at(fr, 1);
            let k = nth(0, f);
            let mode = nth(1, f);
            if seen.contains_key(k) {
                xal_t18a_pbad(concat("Match error: duplicate record pattern key ", k))
            } else if (al_truthy(&(inor)) && al_eq(mode, sym("dflt"))) {
                xal_t18a_pbad("Match error: record pattern defaults are not allowed inside an or pattern")
            } else if al_eq(mode, sym("dflt")) {
                let enc = vec![
                    sym("__xt18a_f"),
                    vec![sym("quote"), vec![string_to_symbol(k), sym("dflt"), xal_proper_list_len(ds)]],
                    nth(2, f)
                ];
                xal_t18a_rw_fields(tail(its), inor, map_put(seen, k, true), xal_append_fast(ds, vec![nth(3, f)]), cons(enc, acc))
            } else {
                let sr = xal_t18a_rw_pat(nth(2, f), inor, ds);
                if (al_at(sr, 0)).is_none() {
                    sr
                } else {
                    xal_t18a_rw_fields(tail(its), inor, map_put(seen, k, true), al_at(sr, 2), cons(
                        vec![
                            sym("__xt18a_f"),
                            vec![sym("quote"), vec![string_to_symbol(k), mode, 0]],
                            xal_t18a_lit_lower(al_at(sr, 1))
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
fn xal_t18a_rw_pat(p: Val, inor: bool, ds: Val) -> Val {
    let hn = (if (pairp(p) && al_truthy(&(xal_proper_list_p(p)))) { xal_t18a_nm(head(p)) } else { "" });
    if (hn == "") {
        xal_t18a_pr(p, ds)
    } else if ((hn == "quote") || (hn == "__xa_vec_lit") || (hn == "__xan_float")) {
        xal_t18a_pr(p, ds)
    } else if (hn == "record") {
        let ir = xal_t18a_rec_items(tail(p), None);
        if ir.is_none() {
            xal_t18a_pbad("Match error: &open must end a record pattern")
        } else {
            let fr = xal_t18a_rw_fields(head(ir), inor, HashMap::new(), ds, None);
            if (al_at(fr, 0)).is_none() {
                fr
            } else {
                xal_t18a_pr(cons(
                    sym("__xt18a_rec"),
                    cons(
                        vec![sym("quote"), vec![(if al_truthy(&(tail(ir))) { sym("open") } else { sym("closed") })]],
                        al_at(fr, 1)
                    )
                ), al_at(fr, 2))
            }
        }
    } else if (hn == ":") {
        if (!(xal_proper_list_len(p) == 3)) {
            xal_t18a_pbad(concat("Match error: type pattern expects (: pattern type), got ", format_sexp(p)))
        } else {
            let sr = xal_t18a_rw_pat(nth(1, p), inor, ds);
            if (al_at(sr, 0)).is_none() {
                sr
            } else {
                xal_t18a_pr(vec![sym("__xt18a_ty"), vec![sym("quote"), nth(2, p)], al_at(sr, 1)], al_at(sr, 2))
            }
        }
    } else {
        let ar = xal_t18a_rw_pat_list(tail(p), (if al_truthy(&(inor)) { inor } else { (hn == "or") }), ds, None);
        if (al_at(ar, 0)).is_none() {
            ar
        } else {
            xal_t18a_pr(cons(head(p), al_at(ar, 1)), al_at(ar, 2))
        }
    }
}

/// Rewrite a list of sub-patterns left to right.
// local
fn xal_t18a_rw_pat_list(ps: Val, inor: bool, ds: Val, acc: Val) -> Val {
    if ps.is_none() {
        vec![true, reverse(acc), ds]
    } else {
        let r = xal_t18a_rw_pat(head(ps), inor, ds);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xal_t18a_rw_pat_list(tail(ps), inor, al_at(r, 2), cons(al_at(r, 1), acc))
        }
    }
}

/// Binder-like symbols of a rewritten pattern (every non-head symbol outside quoted data).
// local
fn xal_t18a_pat_syms(p: Val, acc: Val) -> Val {
    if (symbolp(p) && (!p.is_none())) {
        cons(p, acc)
    } else if (!(pairp(p) && al_truthy(&(xal_proper_list_p(p))))) {
        acc
    } else if al_eq(head(p), sym("quote")) {
        acc
    } else {
        xal_t18a_pat_syms_list(tail(p), acc)
    }
}

/// xal-t18a-pat-syms over a list.
// local
fn xal_t18a_pat_syms_list(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        xal_t18a_pat_syms_list(tail(ps), xal_t18a_pat_syms(head(ps), acc))
    }
}

/// First symbol of an expression (outside quoted data) that is in `names`, or nil.
// local
fn xal_t18a_mentions(stk: Val, names: Val) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)) {
        if al_eq(head(head(stk)), sym("quote")) {
            xal_t18a_mentions(tail(stk), names)
        } else {
            xal_t18a_mentions(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), names)
        }
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        (!(al_eq(head(stk), sym("_")))) &&
        al_truthy(&(member(head(stk), names)))) {
        head(stk)
    } else {
        xal_t18a_mentions(tail(stk), names)
    }
}

/// True for a rewritten record or type pattern head.
pub fn xal_t18a_new_pat_p(p: Val) -> bool {
    (pairp(p) && (al_eq(head(p), sym("__xt18a_rec")) || al_eq(head(p), sym("__xt18a_ty"))))
}

/// Rewrite one match clause, returning `(vec t clause typed-p)`: the pattern is re-encoded, the guard and body
/// rewritten, and the arm's defaults moved into a synthetic `:when (__xt18a_dg (__xt18a_ds d ...) guard)`.
// local
fn xal_t18a_dx_arm(cl: Val, d: i64) -> Val {
    let sr = xal_split_match_clause(cl);
    if (al_at(sr, 0)).is_none() {
        vec![true, cl, None]
    } else {
        let pr = xal_t18a_rw_pat(al_at(sr, 1), None, None);
        if (al_at(pr, 0)).is_none() {
            pr
        } else {
            let ds = al_at(pr, 2);
            let hit = xal_t18a_mentions(vec![ds], xal_t18a_pat_syms(al_at(pr, 1), None));
            if (!hit.is_none()) {
                xal_t18a_pbad(concat("Unmodelled record pattern default: a default names ", hit.to_string(), ", a binder of its own arm (a default sees only the scope enclosing the match)"))
            } else {
                xal_t18a_arm_out(al_at(pr, 1), ds, sr, d)
            }
        }
    }
}

/// Rewrite the guard, body and defaults of a clause and assemble it.
// local
fn xal_t18a_arm_out(pat: Val, ds: Val, sr: Val, d: i64) -> Val {
    let gr = (if al_truthy(&(al_at(sr, 2))) { xal_t18a_dx(al_at(sr, 3), d) } else { cons(true, true) });
    let br = xal_t18a_dx_list(al_at(sr, 4), d, None);
    let dr = xal_t18a_dx_list(ds, d, None);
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
            xal_t18a_new_pat_p(pat)
        ]
    }
}

/// Rewrite every arm; a typed match (a top-level record or type arm) gains the `__xt18a_end` arm that models its
/// runtime `Match failure` fallthrough.
// local
fn xal_t18a_dx_arms(cls: Val, d: i64, typed: bool, acc: Val) -> Val {
    if (!pairp(cls)) {
        cons(
            true,
            reverse((if al_truthy(&(typed)) { cons(vec![sym("__xt18a_end"), None], acc) } else { acc }))
        )
    } else {
        let r = xal_t18a_dx_arm(head(cls), d);
        if (al_at(r, 0)).is_none() {
            cons(None, al_at(r, 1))
        } else {
            xal_t18a_dx_arms(tail(cls), d, (if al_truthy(&(typed)) { typed } else { al_at(r, 2) }), cons(al_at(r, 1), acc))
        }
    }
}

/// `match`: scrutinee and arms rewritten; the top-level literal arms of a typed match become class tests followed
/// by the literal (the same runtime test), so a `nil` or string arm also works on a union scrutinee.
// local
fn xal_t18a_dx_match(e: Val, d: i64) -> Val {
    if (!pairp(tail(e))) {
        cons(true, e)
    } else {
        xal_let_ok(
            (s(xal_t18a_dx(head(tail(e)), d)))(cls(xal_t18a_dx_arms(tail(tail(e)), d, None, None))),
            cons(
                true,
                cons(
                    sym("match"),
                    cons(
                        s,
                        if al_truthy(&(xal_t18a_typed_cls_p(cls))) {
                            xal_list_map(
                                (|cl| {
                                    xal_t18a_lower_top(cl)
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
fn xal_t18a_variants(forms: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else if (!(pairp(head(forms)) && pairp(tail(head(forms))))) {
        xal_t18a_variants(tail(forms), acc)
    } else if (xal_t18a_nm(head(head(forms))) == "module") {
        xal_t18a_variants(tail(forms), xal_t18a_variants(tail(tail(head(forms))), acc))
    } else if (xal_t18a_nm(head(head(forms))) == "data") {
        let dn = if pairp(head(tail(head(forms)))) {
            head(head(tail(head(forms))))
        } else {
            head(tail(head(forms)))
        };
        xal_t18a_variants(tail(forms), xal_t18a_put_variants(tail(tail(head(forms))), dn, acc))
    } else {
        xal_t18a_variants(tail(forms), acc)
    }
}

/// Record the variants of one data declaration.
// local
fn xal_t18a_put_variants(vs: Val, dn: Val, acc: Val) -> Val {
    if (!pairp(vs)) {
        acc
    } else if pairp(head(vs)) {
        xal_t18a_put_variants(tail(vs), dn, map_put(acc, head(head(vs)), dn))
    } else if symbolp(head(vs)) {
        xal_t18a_put_variants(tail(vs), dn, map_put(acc, head(vs), dn))
    } else {
        xal_t18a_put_variants(tail(vs), dn, acc)
    }
}

/// Data type of a top-level variant arm pattern, or nil.
// local
fn xal_t18a_arm_data(pat: Val, vars: Val) -> Val {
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
fn xal_t18a_adt_typed_p(cls: Val, vars: Val) -> bool {
    let ds = xal_t18a_filter((|x| {
        (!x.is_none())
    }), xal_t18a_map((|cl| {
        if pairp(cl) {
            xal_t18a_arm_data(head(cl), vars)
        } else {
            None
        }
    }), cls));
    if (!ds.is_none()) {
        al_or(
            xal_t18a_any_p((|cl| {
                (pairp(cl) && head(cl).is_none())
            }), cls),
            || xal_t18a_any_p((|d| {
                (!(al_eq(d, head(ds))))
            }), ds)
        )
    } else {
        None
    }
}

/// Second pass over the rewritten program: matches typed by their variant arms gain the fallthrough arm, and in every
/// typed match a variant arm first tests its data type (so it reads from a value narrowed to that type).
// local
fn xal_t18a_adt_pass(e: Val, vars: Val) -> Val {
    if (!(pairp(e) && al_truthy(&(xal_proper_list_p(e))))) {
        e
    } else if al_eq(head(e), sym("quote")) {
        e
    } else if (al_eq(head(e), sym("match")) && pairp(tail(e))) {
        let cls = xal_t18a_map((|cl| {
            if pairp(cl) {
                cons(head(cl), xal_t18a_adt_pass(tail(cl), vars))
            } else {
                cl
            }
        }), tail(tail(e)));
        let typed = al_or(xal_t18a_typed_cls_p(cls), || xal_t18a_adt_typed_p(cls, vars));
        let cls2 = (if (!al_truthy(&(typed))) { cls } else { (if al_truthy(&(xal_t18a_typed_cls_p(cls))) { cls } else { xal_append_fast(
            xal_t18a_map((|cl| {
                xal_t18a_lower_top(cl)
            }), cls),
            vec![vec![sym("__xt18a_end"), None]]
        ) }) });
        cons(
            sym("match"),
            cons(
                xal_t18a_adt_pass(head(tail(e)), vars),
                if al_truthy(&(typed)) {
                    xal_t18a_map((|cl| {
                        xal_t18a_wrap_variant(cl, vars)
                    }), cls2)
                } else {
                    cls2
                }
            )
        )
    } else {
        xal_t18a_map((|x| {
            xal_t18a_adt_pass(x, vars)
        }), e)
    }
}

/// A variant arm of a typed match tests its data type first: `(__xt18a_ty (quote D) pattern)`.
// local
fn xal_t18a_wrap_variant(cl: Val, vars: Val) -> Val {
    let d = (if pairp(cl) { xal_t18a_arm_data(head(cl), vars) } else { None });
    if d.is_none() {
        cl
    } else {
        cons(vec![sym("__xt18a_ty"), vec![sym("quote"), d], head(cl)], tail(cl))
    }
}

/// Lower the literal pattern of one clause (the `__xt18a_end` marker and non-literals are kept).
// local
fn xal_t18a_lower_top(cl: Val) -> Val {
    if (pairp(cl) && (!(al_eq(head(cl), sym("__xt18a_end"))))) {
        cons(xal_t18a_lit_lower(head(cl)), tail(cl))
    } else {
        cl
    }
}

/// Type context of the pre-pass: `(vec aliases nominals)` over every declaration in the program (modules included):
/// plain aliases map a name to its body, nominals map a struct or data name to its type-parameter count.
// local
fn xal_t18a_ty_ctx(forms: Val, aliases: Val, noms: Val) -> Val {
    if (!pairp(forms)) {
        vec![aliases, noms]
    } else if (!(pairp(head(forms)) && pairp(tail(head(forms))))) {
        xal_t18a_ty_ctx(tail(forms), aliases, noms)
    } else {
        let f = head(forms);
        let hd = xal_t18a_nm(head(f));
        let nm = (if pairp(head(tail(f))) { head(head(tail(f))) } else { head(tail(f)) });
        let np = (if pairp(head(tail(f))) { xal_proper_list_len(tail(head(tail(f)))) } else { 0 });
        if (hd == "module") {
            let c = xal_t18a_ty_ctx(tail(tail(f)), aliases, noms);
            xal_t18a_ty_ctx(tail(forms), al_at(c, 0), al_at(c, 1))
        } else if ((hd == "type") && symbolp(head(tail(f))) && pairp(tail(tail(f)))) {
            xal_t18a_ty_ctx(tail(forms), map_put(aliases, xal_t18a_nm(head(tail(f))), (if aliases.contains_key(xal_t18a_nm(head(tail(f)))) { sym("__xt18a_dup") } else { nth(2, f) })), noms)
        } else if al_truthy(&(member(hd, vec!["struct", "defstruct", "data"]))) {
            xal_t18a_ty_ctx(tail(forms), aliases, map_put(noms, xal_t18a_nm(nm), np))
        } else {
            xal_t18a_ty_ctx(tail(forms), aliases, noms)
        }
    }
}

/// Builtin type names a type pattern tests directly.
// local
fn xal_t18a_builtin_ty_p(s: String) -> bool {
    (!((member(
        s,
        vec![
            "i64",
            "fixnum",
            "int",
            "integer",
            "num",
            "number",
            "f64",
            "float",
            "str",
            "string",
            "sym",
            "symbol",
            "bool",
            "boolean",
            "any",
            "val",
            "list",
            "vec",
            "vector",
            "map",
            "i64-vec",
            "i32-vec",
            "u8-vec",
            "f32-vec",
            "f64-vec"
        ]
    )).is_none()))
}

/// Expand and check a type pattern's type: `(cons t type)` over builtins, 0-arity declared nominals, quoted symbols
/// and the `?` / `or` / container forms, or the fail-closed diagnostic.
// local
fn xal_t18a_ty_exp(ty: Val, ctx: Val, tps: Val, depth: i64) -> Val {
    let s = xal_t18a_nm((if pairp(ty) { head(ty) } else { ty }));
    if (depth > 16) {
        cons(None, concat("Match error: type pattern cannot test ", format_sexp(ty)))
    } else if ty.is_none() {
        cons(true, None)
    } else if symbolp(ty) {
        if al_truthy(&(xal_t18a_builtin_ty_p(s))) {
            cons(true, ty)
        } else if al_truthy(&(member(s, vec!["fn", "function", "slice", "pid", "future", "strbuf", "pvec"]))) {
            cons(None, concat("Unmodelled type pattern ", format_sexp(ty)))
        } else if al_truthy(&(member(ty, tps))) {
            cons(None, concat("Match error: type pattern cannot test ", format_sexp(ty)))
        } else if (al_at(ctx, 1)).contains_key(s) {
            if ((al_at(ctx, 1)).get(s) == 0) {
                cons(true, ty)
            } else {
                cons(None, concat("Unmodelled type pattern ", format_sexp(ty)))
            }
        } else if (al_at(ctx, 0)).contains_key(s) {
            xal_t18a_alias_exp(ty, (al_at(ctx, 0)).get(s), ctx, tps, depth)
        } else {
            cons(None, concat("Match error: type pattern cannot test ", format_sexp(ty)))
        }
    } else if (!(pairp(ty) && al_truthy(&(xal_proper_list_p(ty))))) {
        cons(None, concat("Match error: type pattern cannot test ", format_sexp(ty)))
    } else if ((s == "quote") &&
        (xal_proper_list_len(ty) == 2) &&
        (al_eq(head(tail(ty)), true) || al_truthy(&(xal_t18a_name_sym_p(head(tail(ty))))))) {
        cons(true, ty)
    } else if ((s == "?") && (xal_proper_list_len(ty) == 2)) {
        xal_let_ok(
            (x(xal_t18a_ty_exp(head(tail(ty)), ctx, tps, al_wrap((depth + 1)))))(),
            cons(true, vec![sym("?"), x])
        )
    } else if ((s == "or") && (xal_proper_list_len(ty) >= 3)) {
        xal_let_ok(
            (xs(xal_t18a_ty_exp_list(tail(ty), ctx, tps, depth, None)))(),
            cons(true, cons(sym("or"), xs))
        )
    } else if al_truthy(&(member(s, vec!["list", "vec", "tuple", "map"]))) {
        cons(true, (if (s == "tuple") { sym("vec") } else { string_to_symbol(s) }))
    } else {
        cons(None, concat("Unmodelled type pattern ", format_sexp(ty)))
    }
}

/// xal-t18a-ty-exp over the members of an `or` type.
// local
fn xal_t18a_ty_exp_list(tys: Val, ctx: Val, tps: Val, depth: i64, acc: Val) -> Val {
    if tys.is_none() {
        cons(true, reverse(acc))
    } else {
        xal_let_ok(
            (x(xal_t18a_ty_exp(head(tys), ctx, tps, al_wrap((depth + 1)))))(),
            xal_t18a_ty_exp_list(tail(tys), ctx, tps, depth, cons(x, acc))
        )
    }
}

/// Expand an alias body: a record or refined alias fails closed (a pattern tests only the runtime class, and
/// alien-lean models record shapes only at typed boundaries), an ambiguous alias cannot be tested.
// local
fn xal_t18a_alias_exp(ty: Val, body: Val, ctx: Val, tps: Val, depth: i64) -> Val {
    let bh = (if pairp(body) { xal_t18a_nm(head(body)) } else { "" });
    if al_eq(body, sym("__xt18a_dup")) {
        cons(None, concat("Match error: type pattern cannot test ", format_sexp(ty)))
    } else if ((bh == "record") || (bh == "!record")) {
        cons(None, concat("Unmodelled type pattern ", format_sexp(ty)))
    } else if (pairp(body) &&
        (xal_proper_list_len(body) >= 3) &&
        symbolp(head(tail(body))) &&
        (!(al_truthy(&(member(
            bh,
            vec!["or", "?", "list", "vec", "tuple", "map", "quote", "fn", "pid", "future", "pvec", "pair"]
        )))))) {
        cons(None, concat("Unmodelled type pattern ", format_sexp(ty)))
    } else {
        let r = xal_t18a_ty_exp(body, ctx, tps, al_wrap((depth + 1)));
        if al_truthy(&(head(r))) {
            r
        } else if al_truthy(&(xal_str_contains_p(tail(r), "Unmodelled"))) {
            cons(None, concat("Unmodelled type pattern ", format_sexp(ty)))
        } else {
            r
        }
    }
}

/// Type parameters a definition header declares (keywords such as `:where` and constraint lists excluded).
// local
fn xal_t18a_def_tps(f: Val) -> Val {
    if (pairp(tail(f)) && pairp(head(tail(f)))) {
        xal_t18a_filter_syms(tail(head(tail(f))), None)
    } else {
        None
    }
}

/// Plain symbols of a header tail, stopping at the first keyword.
// local
fn xal_t18a_filter_syms(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else if al_truthy(&(xal_t15_kw_p(head(xs)))) {
        reverse(acc)
    } else if al_truthy(&(xal_t18a_name_sym_p(head(xs)))) {
        xal_t18a_filter_syms(tail(xs), cons(head(xs), acc))
    } else {
        xal_t18a_filter_syms(tail(xs), acc)
    }
}

/// Prepend reversed list `rxs` onto `tail`, preserving improper dotted tails without tripping list guards.
// local
fn xal_t18a_rev_onto(rxs: Val, tail_2: Val) -> Val {
    if rxs.is_none() {
        tail_2
    } else {
        xal_t18a_rev_onto(tail(rxs), cons(head(rxs), tail_2))
    }
}

/// Rewrite every type pattern's type (inside its quote) through xal-t18a-ty-exp, tracking the enclosing type
/// parameters; returns `(cons t forms)` or the first diagnostic.
// local
fn xal_t18a_ty_pass(e: Val, ctx: Val, tps: Val, acc: Val) -> Val {
    if (!pairp(e)) {
        cons(true, xal_t18a_rev_onto(acc, e))
    } else {
        xal_let_ok(
            (x(xal_t18a_ty_node(head(e), ctx, tps)))(),
            xal_t18a_ty_pass(tail(e), ctx, tps, cons(x, acc))
        )
    }
}

/// One node of xal-t18a-ty-pass.
// local
fn xal_t18a_ty_node(e: Val, ctx: Val, tps: Val) -> Val {
    if (!pairp(e)) {
        cons(true, e)
    } else if al_eq(head(e), sym("quote")) {
        cons(true, e)
    } else if (al_eq(head(e), sym("__xt18a_ty")) && (xal_proper_list_len(e) == 3)) {
        xal_let_ok(
            (ty(xal_t18a_ty_exp(head(tail(head(tail(e)))), ctx, tps, 0)))(p(xal_t18a_ty_node(nth(2, e), ctx, tps))),
            cons(true, vec![sym("__xt18a_ty"), vec![sym("quote"), ty], p])
        )
    } else if al_truthy(&(xal_t15c_def_head_p(head(e)))) {
        xal_t18a_ty_pass(e, ctx, xal_append_fast(xal_t18a_def_tps(e), tps), None)
    } else {
        xal_t18a_ty_pass(e, ctx, tps, None)
    }
}

/// True for a pattern encoding this shard emits.
pub fn xal_t18a_pat_p(pat: Val) -> bool {
    (pairp(pat) && (al_eq(head(pat), sym("__xt18a_rec")) || al_eq(head(pat), sym("__xt18a_ty"))))
}

/// Lean key of a record field key symbol.
// local
fn xal_t18a_key(k: Val) -> String {
    concat("(AVal.sym ", xal_lean_str(string_downcase(k.to_string())), ")")
}

/// `(aMapGet sv key)`, a field's value (nil when the key is absent).
// local
fn xal_t18a_get(sv: String, k: Val) -> String {
    concat("(aMapGet ", sv, " ", xal_t18a_key(k), ")")
}

/// `(aMapHasB sv key)`, a field's presence.
// local
fn xal_t18a_has(sv: String, k: Val) -> String {
    concat("(aMapHasB ", sv, " ", xal_t18a_key(k), ")")
}

/// The field specs `(k mode idx sub)` of a record pattern encoding.
// local
fn xal_t18a_fields(pat: Val) -> Val {
    xal_list_map(
        (|f| {
            let sp = head(tail(head(tail(f))));
            vec![nth(0, sp), nth(1, sp), nth(2, sp), nth(2, f)]
        }),
        tail(tail(pat))
    )
}

/// Lean `Option Bool` test of a type pattern's runtime class (contract section 3); `i64` is aIsFix61, never `int`.
pub fn xal_t18a_ty_test(ty: Val, sv: String, vmap: Val, smap: Val) -> Val {
    let s = xal_t18a_nm(ty);
    if ty.is_none() {
        concat("(some (decide (", sv, " = AVal.nil)))")
    } else if ((s == "i64") || (s == "fixnum")) {
        concat("(some (aTruth (aIsFix61 ", sv, ")))")
    } else if ((s == "int") || (s == "integer")) {
        concat("(some (aIsInt ", sv, "))")
    } else if ((s == "num") || (s == "number")) {
        concat("(some (aIsNum ", sv, "))")
    } else if ((s == "f64") || (s == "float")) {
        concat("(some (aIsFloat ", sv, "))")
    } else if ((s == "str") || (s == "string")) {
        concat("(some (aIsStr ", sv, "))")
    } else if ((s == "sym") || (s == "symbol")) {
        concat("(some (aIsSym ", sv, "))")
    } else if ((s == "bool") || (s == "boolean")) {
        concat("(some (decide (", sv, " = aTrue) || decide (", sv, " = AVal.nil)))")
    } else if ((s == "any") || (s == "val")) {
        "(some true)"
    } else if (s == "list") {
        concat("(some (aIsList ", sv, "))")
    } else if ((s == "vec") || (s == "vector")) {
        concat("(some (aTruth (aVecP ", sv, ")))")
    } else if (s == "map") {
        concat("(some (aTruth (aMapP ", sv, ")))")
    } else if al_truthy(&(member(s, vec!["i64-vec", "i32-vec", "u8-vec", "f32-vec", "f64-vec"]))) {
        concat("(some (aTruth (", tail(assoc(
            s,
            vec![
                cons("i64-vec", "aI64VecP"),
                cons("i32-vec", "aI32VecP"),
                cons("u8-vec", "aU8VecP"),
                cons("f32-vec", "aF32VecP"),
                cons("f64-vec", "aF64VecP")
            ]
        )), " ", sv, ")))")
    } else if pairp(ty) {
        xal_t18a_ty_test_form(ty, sv, vmap, smap)
    } else if ((!smap.is_none()) && smap.contains_key(ty)) {
        concat("(some (", xal_struct_guard_pred(ty, smap.get(ty)), " ", sv, "))")
    } else if (!((xal_t18a_variant_tags(ty, vmap)).is_none())) {
        concat("(some (", xal_join(
            xal_list_map(
                (|tg| {
                    concat("aIsDataTag ", xal_lean_str(tg), " ", sv)
                }),
                xal_t18a_variant_tags(ty, vmap)
            ),
            " || "
        ), "))")
    } else {
        "none"
    }
}

/// Compound type tests: a quoted symbol, `(? T)` and `(or T ...)`.
// local
fn xal_t18a_ty_test_form(ty: Val, sv: String, vmap: Val, smap: Val) -> Val {
    let s = xal_t18a_nm(head(ty));
    if (s == "quote") {
        concat("(some (decide (", sv, " = ", xal_emit_datum(head(tail(ty))), ")))")
    } else if (s == "?") {
        concat("(aPatOr (some (decide (", sv, " = AVal.nil))) ", xal_t18a_ty_test(head(tail(ty)), sv, vmap, smap), ")")
    } else if (s == "or") {
        let ts = xal_list_map(
            (|x| {
                xal_t18a_ty_test(x, sv, vmap, smap)
            }),
            tail(ty)
        );
        xal_fold_left("aPatOr", tail(ts), head(ts))
    } else {
        "none"
    }
}

/// Data tags of every variant of data type `d` (by its declared name), or nil when `d` is not a data type.
// local
fn xal_t18a_variant_tags(d: Val, vmap: Val) -> Val {
    if vmap.is_none() {
        None
    } else {
        xal_t18a_vtags_loop(map_keys(vmap), vmap, xal_t18a_nm(d), None)
    }
}

/// Loop of xal-t18a-variant-tags.
// local
fn xal_t18a_vtags_loop(ks: Val, vmap: Val, dn: String, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        let vi = vmap.get(head(ks));
        xal_t18a_vtags_loop(tail(ks), vmap, dn, if (xal_t18a_nm(al_at(vi, 0)) == dn) {
            cons(xal_data_tag(al_at(vi, 0), al_at(vi, 1)), acc)
        } else {
            acc
        })
    }
}

/// Conditions of a record or type pattern, appended to the reversed accumulator like xal-aval-pat-conds.
pub fn xal_t18a_pat_conds(pat: Val, sv: String, vmap: Val, smap: Val, acc: Val) -> Val {
    if al_eq(head(pat), sym("__xt18a_ty")) {
        xal_aval_pat_conds(
            nth(2, pat),
            sv,
            vmap,
            smap,
            cons(xal_t18a_ty_test(head(tail(head(tail(pat)))), sv, vmap, smap), acc)
        )
    } else {
        let fs = xal_t18a_fields(pat);
        let acc1 = xal_t18a_field_conds(fs, sv, vmap, smap, cons(concat("(some (aTruth (aMapP ", sv, ")))"), acc));
        if al_eq(head(head(tail(head(tail(pat))))), sym("closed")) {
            cons(concat("(some (decide (aMapLenN ", sv, " = ", xal_t18a_count(fs, sv), ")))"), acc1)
        } else {
            acc1
        }
    }
}

/// Field conditions in written order: presence for a required key, the sub-pattern over the value (nil when an
/// optional key is absent), nothing for a defaulted field.
// local
fn xal_t18a_field_conds(fs: Val, sv: String, vmap: Val, smap: Val, acc: Val) -> Val {
    if fs.is_none() {
        acc
    } else {
        let f = head(fs);
        let k = nth(0, f);
        let mode = nth(1, f);
        xal_t18a_field_conds(tail(fs), sv, vmap, smap, (if al_eq(mode, sym("dflt")) { acc } else { (if al_eq(mode, sym("req")) { xal_aval_pat_conds(
            nth(3, f),
            xal_t18a_get(sv, k),
            vmap,
            smap,
            cons(concat("(some ", xal_t18a_has(sv, k), ")"), acc)
        ) } else { xal_aval_pat_conds(nth(3, f), xal_t18a_get(sv, k), vmap, smap, acc) }) }))
    }
}

/// Number of listed keys present, as a Lean Nat expression (a closed pattern requires it to equal the map's length).
// local
fn xal_t18a_count(fs: Val, sv: String) -> String {
    if fs.is_none() {
        "0"
    } else {
        xal_join(
            xal_list_map(
                (|f| {
                    concat("(if ", xal_t18a_has(sv, head(f)), " then 1 else 0)")
                }),
                fs
            ),
            " + "
        )
    }
}

/// Bindings of a record or type pattern: field values (a defaulted binder reads the value when present, else the
/// arm's evaluated default `__xal_t18d<i>`).
pub fn xal_t18a_pat_binds(pat: Val, sv: String, vmap: Val, smap: Val, bnds: Val, bvs: Val) -> Val {
    if al_eq(head(pat), sym("__xt18a_ty")) {
        xal_aval_pat_binds(nth(2, pat), sv, vmap, smap, bnds, bvs)
    } else {
        xal_t18a_field_binds(xal_t18a_fields(pat), sv, vmap, smap, bnds, bvs)
    }
}

/// Loop of xal-t18a-pat-binds over the fields.
// local
fn xal_t18a_field_binds(fs: Val, sv: String, vmap: Val, smap: Val, bnds: Val, bvs: Val) -> Val {
    if fs.is_none() {
        cons(bnds, bvs)
    } else {
        let f = head(fs);
        let k = nth(0, f);
        let sub = nth(3, f);
        if al_eq(nth(1, f), sym("dflt")) {
            xal_t18a_field_binds(tail(fs), sv, vmap, smap, if al_eq(sub, sym("_")) {
                bnds
            } else {
                cons(
                    cons(
                        xal_lean_var(sub),
                        concat("(if ", xal_t18a_has(sv, k), " then ", xal_t18a_get(sv, k), " else __xal_t18d", (nth(2, f)).to_string(), ")")
                    ),
                    bnds
                )
            }, (if al_eq(sub, sym("_")) { bvs } else { cons(sub, bvs) }))
        } else {
            let r = xal_aval_pat_binds(sub, xal_t18a_get(sv, k), vmap, smap, bnds, bvs);
            xal_t18a_field_binds(tail(fs), sv, vmap, smap, head(r), tail(r))
        }
    }
}

/// Presence expressions `(idx . has-expr)` of every defaulted field of a pattern, in written depth-first order.
// local
fn xal_t18a_dflt_presence(pat: Val, sv: String, vmap: Val, smap: Val, acc: Val) -> Val {
    if (!(pairp(pat) && al_truthy(&(xal_proper_list_p(pat))) && symbolp(head(pat)))) {
        acc
    } else if al_eq(head(pat), sym("__xt18a_ty")) {
        xal_t18a_dflt_presence(nth(2, pat), sv, vmap, smap, acc)
    } else if al_eq(head(pat), sym("__xt18a_rec")) {
        xal_t18a_dflt_fields(xal_t18a_fields(pat), sv, vmap, smap, acc)
    } else if al_eq(head(pat), sym("quote")) {
        acc
    } else if (al_eq(head(pat), sym("cons")) && (xal_proper_list_len(pat) == 3)) {
        xal_t18a_dflt_presence(nth(2, pat), concat("(aCdr ", sv, ")"), vmap, smap, xal_t18a_dflt_presence(nth(1, pat), concat("(aCar ", sv, ")"), vmap, smap, acc))
    } else if al_eq(head(pat), sym("list")) {
        xal_t18a_dflt_presence(xal_desugar_list_pat(tail(pat)), sv, vmap, smap, acc)
    } else if al_eq(head(pat), sym("vec")) {
        xal_t18a_dflt_vec(tail(pat), sv, 0, vmap, smap, acc)
    } else if (((!vmap.is_none()) && vmap.contains_key(head(pat))) ||
        ((!smap.is_none()) && smap.contains_key(head(pat)))) {
        xal_t18a_dflt_vec(tail(pat), sv, 1, vmap, smap, acc)
    } else {
        acc
    }
}

/// xal-t18a-dflt-presence over vector, struct and variant slots.
// local
fn xal_t18a_dflt_vec(ps: Val, sv: String, i: i64, vmap: Val, smap: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        xal_t18a_dflt_vec(tail(ps), sv, al_wrap((i + 1)), vmap, smap, xal_t18a_dflt_presence(head(ps), concat("(aVecRef ", sv, " (AVal.int ", i.to_string(), "))"), vmap, smap, acc))
    }
}

/// xal-t18a-dflt-presence over record fields (a nested record's defaults follow its parent field's).
// local
fn xal_t18a_dflt_fields(fs: Val, sv: String, vmap: Val, smap: Val, acc: Val) -> Val {
    if fs.is_none() {
        acc
    } else {
        let f = head(fs);
        xal_t18a_dflt_fields(tail(fs), sv, vmap, smap, if al_eq(nth(1, f), sym("dflt")) {
            xal_append_fast(acc, vec![cons(nth(2, f), xal_t18a_has(sv, nth(0, f)))])
        } else {
            xal_t18a_dflt_presence(nth(3, f), xal_t18a_get(sv, nth(0, f)), vmap, smap, acc)
        })
    }
}

/// Synthetic guard carrying an arm's defaults: `(__xt18a_dg (__xt18a_ds d ...) guard)`.
pub fn xal_t18a_dg_p(g: Val) -> bool {
    (
        pairp(g) &&
        (
            al_eq(head(g), sym("__xt18a_dg")) &&
            (pairp(tail(g)) && (pairp(head(tail(g))) && al_eq(head(head(tail(g))), sym("__xt18a_ds"))))
        )
    )
}

/// Clauses this shard emits itself: the typed-match fallthrough marker and arms carrying defaults.
pub fn xal_t18a_clause_p(sr: Val) -> bool {
    if al_eq(al_at(sr, 1), sym("__xt18a_end")) {
        true
    } else {
        (if al_truthy(&(al_at(sr, 2))) { xal_t18a_dg_p(al_at(sr, 3)) } else { None })
    }
}

/// A typed match carries the `__xt18a_end` arm.
pub fn xal_t18a_typed_cls_p(cls: Val) -> bool {
    if (!pairp(cls)) {
        None
    } else if (pairp(head(cls)) && al_eq(head(head(cls)), sym("__xt18a_end"))) {
        true
    } else {
        xal_t18a_typed_cls_p(tail(cls))
    }
}

/// Prepare a T18a default-carrying match arm as `(cons cond-str-or-nil arm-body)` without recursing on REST.
pub fn xal_t18a_prep_clause(sr: Val, nf: Val, int_vars: Val, tenv: Val, bvars: Val) -> Val {
    let pat = al_at(sr, 1);
    let guard = al_at(sr, 3);
    let ds = tail(head(tail(guard)));
    let g = nth(2, guard);
    let body = (if (al_at(sr, 4)).is_none() { vec![None] } else { al_at(sr, 4) });
    let vmap = xal_tenv_vmap(tenv);
    let smap = xal_tenv_smap(tenv);
    let conds = reverse(xal_aval_pat_conds(pat, "__xal_m", vmap, smap, None));
    let bres = xal_aval_pat_binds(pat, "__xal_m", vmap, smap, None, None);
    let new_bvs = xal_append_fast(tail(bres), bvars);
    let iv2 = xal_remove_syms(tail(bres), int_vars);
    let raw = xal_emit_progn(body, nf, iv2, tenv, new_bvs);
    let inner = if al_eq(g, true) {
        raw
    } else {
        concat("(if aTruth ", xal_emit_expr(g, nf, iv2, tenv, new_bvs), " then ", raw, " else __xal_fall ())")
    };
    let arm = xal_t18a_wrap_dflts(xal_t18a_dflt_presence(pat, "__xal_m", vmap, smap, None), ds, xal_aval_wrap_binds_rev(head(bres), inner), nf, int_vars, tenv, bvars);
    cons((if conds.is_none() { None } else { xal_aval_join_pat_conds(conds) }), arm)
}

/// Emit a shard clause: the fallthrough marker yields `AVal.err "Match failure"`; an arm with defaults tests its
/// pattern, then evaluates each absent default in written order in the scope enclosing the match (an `AVal.err`
/// default is the arm's result, never a fallthrough), then binds, then runs the real guard and the body.
pub fn xal_t18a_emit_clause(sr: Val, rest: Val, nf: Val, int_vars: Val, tenv: Val, bvars: Val, is_adt: Val) -> Val {
    if al_eq(al_at(sr, 1), sym("__xt18a_end")) {
        "(AVal.err \"Match failure\")"
    } else {
        let pr = xal_t18a_prep_clause(sr, nf, int_vars, tenv, bvars);
        let cstr = head(pr);
        let arm = tail(pr);
        let next_str = xal_emit_match_clauses(rest, nf, int_vars, tenv, bvars, is_adt);
        concat("(let __xal_fall := fun (_ : Unit) => ", next_str, "; ", (if cstr.is_none() { arm } else { xal_match_pat_test_as(cstr, arm, next_str, "__xal_fall ()") }), ")")
    }
}

/// Wrap an arm in its defaults, first default outermost: `__xal_t18d<i>` is nil when the key is present (the default
/// is never evaluated) and the default's value otherwise; an `AVal.err` default is returned as the arm's result.
// local
fn xal_t18a_wrap_dflts(pres: Val, ds: Val, inner: String, nf: Val, int_vars: Val, tenv: Val, bvars: Val) -> String {
    if pres.is_none() {
        inner
    } else {
        let p = head(pres);
        let v = concat("__xal_t18d", head(p).to_string());
        concat("(let ", v, " := (if ", tail(p), " then AVal.nil else ", xal_emit_expr(nth(head(p), ds), nf, int_vars, tenv, bvars), "); ", "if aIsErr ", v, " then ", v, " else ", xal_t18a_wrap_dflts(tail(pres), ds, inner, nf, int_vars, tenv, bvars), ")")
    }
}

/// Expression heads of the synthetic default carrier (the purity audit walks their arguments as expressions).
pub fn xal_t18a_expr_head_p(hd: Val) -> bool {
    (al_eq(hd, sym("__xt18a_dg")) || al_eq(hd, sym("__xt18a_ds")))
}

/// Keep the elements satisfying `pred`.
// local
fn xal_t18a_filter(pred: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&(pred(head(xs)))) {
        cons(head(xs), xal_t18a_filter(pred, tail(xs)))
    } else {
        xal_t18a_filter(pred, tail(xs))
    }
}

/// True when some element satisfies `pred`.
// local
fn xal_t18a_any_p(pred: Val, xs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(pred(head(xs)))) {
        true
    } else {
        xal_t18a_any_p(pred, tail(xs))
    }
}

/// Untyped map (the pre-pass walks arbitrary source data).
// local
fn xal_t18a_map(f: Val, xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else {
        cons(f(head(xs)), xal_t18a_map(f, tail(xs)))
    }
}

