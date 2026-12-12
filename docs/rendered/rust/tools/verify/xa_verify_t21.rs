// [Alien pure view (rust) | 282 fns, 0 structs | 0 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Short-circuiting Result binder `(cons ok val)` local to this shard, so it depends on no tool's macro.
// macro
pub fn xat21_let_ok(bnds: Val, body: Val) -> Val {
    if bnds.is_none() {
        if tail(body).is_none() {
            head(body)
        } else {
            vec![sym("progn"), unquote_splicing(body)]
        }
    } else {
        let b = head(bnds);
        vec![sym("let"), vec![vec![sym("res#"), nth(1, b)]], vec![sym("if"), vec![sym("null"), vec![sym("car"), sym("res#")]], sym("res#"), vec![sym("let"), vec![vec![head(b), vec![sym("cdr"), sym("res#")]]], vec![sym("xat21-let-ok"), tail(bnds), unquote_splicing(body)]]]]
    }
}

/// Canonical lowercase spelling of a symbol or type, the key of every table in this shard.
pub fn xat21_lc(x: Val) -> Val {
    string_downcase((if symbolp(x) { x.to_string() } else { format_sexp(x) }))
}

/// Length of a proper list, or -1 for an improper one.
pub fn xat21_plen_loop(xs: Val, n: i64) -> i64 {
    if xs.is_none() {
        n
    } else if pairp(xs) {
        xat21_plen_loop(tail(xs), al_wrap((n + 1)))
    } else {
        -1
    }
}

/// Length of a proper list, or -1.
pub fn xat21_plen(xs: Val) -> i64 {
    xat21_plen_loop(xs, 0)
}

/// True for a proper list (nil included).
pub fn xat21_plist_p(xs: Val) -> bool {
    (xat21_plen(xs) >= 0)
}

/// True for a non-nil symbol other than `t`.
pub fn xat21_name_p(x: Val) -> bool {
    (symbolp(x) && ((!x.is_none()) && (!(al_eq(x, true)))))
}

/// True when `x` is the symbol spelled `name` (case-insensitively).
pub fn xat21_is(x: Val, name: String) -> bool {
    (if al_truthy(&(xat21_name_p(x))) { (xat21_lc(x) == name) } else { None })
}

/// True when a form is a proper list headed by the symbol spelled `name`.
pub fn xat21_form_p(f: Val, name: String) -> bool {
    if pairp(f) {
        (if al_truthy(&(xat21_plist_p(f))) { xat21_is(head(f), name) } else { None })
    } else {
        None
    }
}

/// True for a `def`-family head.
pub fn xat21_def_head_p(h: Val) -> bool {
    al_or(
        xat21_is(h, "def"),
        || al_or(xat21_is(h, "defun"), || al_or(xat21_is(h, "def-"), || xat21_is(h, "defun-local")))
    )
}

/// True for an effect symbol `!e` / `!io` (never the unique sigil `!T` of a type: those are lists or longer names
/// the caller never passes here).
pub fn xat21_eff_sym_p(x: Val) -> bool {
    (if al_truthy(&(xat21_name_p(x))) { string_eq_at(xat21_lc(x), 0, "!") } else { None })
}

/// True for an effect clause: an effect symbol or a non-empty proper list of them.
pub fn xat21_eff_clause_p(x: Val) -> bool {
    if al_truthy(&(xat21_eff_sym_p(x))) {
        true
    } else if (pairp(x) && al_truthy(&(xat21_plist_p(x)))) {
        xat21_all_eff_p(x)
    } else {
        None
    }
}

/// True when every element of a proper list is an effect symbol.
pub fn xat21_all_eff_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if al_truthy(&(xat21_eff_sym_p(head(xs)))) {
        xat21_all_eff_p(tail(xs))
    } else {
        None
    }
}

/// True when an effect clause names only `!pure`.
pub fn xat21_pure_clause_p(x: Val) -> bool {
    if x.is_none() {
        true
    } else if al_truthy(&(xat21_eff_sym_p(x))) {
        (xat21_lc(x) == "!pure")
    } else if pairp(x) {
        (if al_truthy(&(xat21_pure_clause_p(head(x)))) { xat21_pure_clause_p(tail(x)) } else { None })
    } else {
        None
    }
}

/// Append two proper lists.
pub fn xat21_app(a: Val, b: Val) -> Val {
    if a.is_none() {
        b
    } else {
        append(a, b)
    }
}

/// Membership of a string in a list of strings.
pub fn xat21_smem_p(s: String, xs: Val) -> bool {
    if xs.is_none() {
        None
    } else if (s == head(xs)) {
        true
    } else {
        xat21_smem_p(s, tail(xs))
    }
}

/// Add a string to a list unless present, keeping first-seen order (the list is built reversed).
pub fn xat21_sadd(s: String, xs: Val) -> Val {
    if al_truthy(&(xat21_smem_p(s, xs))) {
        xs
    } else {
        cons(s, xs)
    }
}

/// Hex digit of a nibble.
pub fn xat21_hex(v: i64) -> String {
    (&"0123456789abcdef"[v..al_wrap((v + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// Injective z-encoding loop: `[a-y0-9]` kept, every other byte (`z` included) written `z` plus two hex digits.
pub fn xat21_zenc_loop(s: String, i: i64, n: i64, acc: String) -> String {
    if (i >= n) {
        acc
    } else {
        let c = al_at(s, i);
        xat21_zenc_loop(s, al_wrap((i + 1)), n, concat(acc, if (((c >= 97) && (c <= 121)) || ((c >= 48) && (c <= 57))) {
            (&s[i..al_wrap((i + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            concat("z", xat21_hex(al_wrap(al_div(c, 16))), xat21_hex(al_mod(c, 16)))
        }))
    }
}

/// Module-qualified z-encoding of a lowercased name or type key (`a/Point` and `b/Point` never collide).
pub fn xat21_zenc(s: String) -> String {
    xat21_zenc_loop(s, 0, s.len(), "")
}

/// Leading clauses `(requires ...)` / `(ensures ...)` / `(decreases ...)` of a body, as a list.
pub fn xat21_contracts(body: Val, acc: Val) -> Val {
    if (pairp(body) &&
        pairp(head(body)) &&
        (al_truthy(&(xat21_is(head(head(body)), "requires"))) ||
            al_truthy(&(xat21_is(head(head(body)), "ensures"))) ||
            al_truthy(&(xat21_is(head(head(body)), "decreases"))))) {
        xat21_contracts(tail(body), cons(head(body), acc))
    } else {
        reverse(acc)
    }
}

/// Requires/ensures clauses only (a wrapper re-states them; termination stays with the impl).
pub fn xat21_req_ens(cs: Val, acc: Val) -> Val {
    if cs.is_none() {
        reverse(acc)
    } else if al_truthy(&(xat21_is(head(head(cs)), "decreases"))) {
        xat21_req_ens(tail(cs), acc)
    } else {
        xat21_req_ens(tail(cs), cons(head(cs), acc))
    }
}

/// True when a contract list carries a `decreases` clause.
pub fn xat21_has_decreases_p(cs: Val) -> bool {
    if cs.is_none() {
        None
    } else if al_truthy(&(xat21_is(head(head(cs)), "decreases"))) {
        true
    } else {
        xat21_has_decreases_p(tail(cs))
    }
}

/// Split a `def` form `(def name params [-> R] [effects] body...)` into `(vec name params ret effects body)`.
pub fn xat21_split_def(f: Val) -> Val {
    let nm = (if pairp(nth(1, f)) { head(nth(1, f)) } else { nth(1, f) });
    let r0 = tail(tail(tail(f)));
    let has_ret = if pairp(r0) {
        (if al_truthy(&(xat21_is(head(r0), "->"))) { pairp(tail(r0)) } else { None })
    } else {
        None
    };
    let ret = (if al_truthy(&(has_ret)) { head(tail(r0)) } else { None });
    let r1 = (if al_truthy(&(has_ret)) { tail(tail(r0)) } else { r0 });
    let has_eff = if pairp(r1) {
        (if pairp(tail(r1)) { xat21_eff_clause_p(head(r1)) } else { None })
    } else {
        None
    };
    let eff = (if al_truthy(&(has_eff)) { head(r1) } else { None });
    let body = (if al_truthy(&(has_eff)) { tail(r1) } else { r1 });
    vec![nm, nth(2, f), ret, eff, body]
}

/// Header type variables of a generic def `(def (name a b :where ...) ...)`: the symbols before any keyword,
/// effect variables excluded.
pub fn xat21_hdr_tvs(hdr: Val, acc: Val) -> Val {
    if (!pairp(hdr)) {
        reverse(acc)
    } else if (al_truthy(&(xat21_name_p(head(hdr)))) &&
        al_truthy(&(string_eq_at(xat21_lc(head(hdr)), 0, ":")))) {
        reverse(acc)
    } else if al_truthy(&(xat21_eff_sym_p(head(hdr)))) {
        xat21_hdr_tvs(tail(hdr), acc)
    } else if al_truthy(&(xat21_name_p(head(hdr)))) {
        xat21_hdr_tvs(tail(hdr), cons(xat21_lc(head(hdr)), acc))
    } else if (pairp(head(hdr)) && al_truthy(&(xat21_name_p(head(head(hdr)))))) {
        xat21_hdr_tvs(tail(hdr), cons(xat21_lc(head(head(hdr))), acc))
    } else {
        xat21_hdr_tvs(tail(hdr), acc)
    }
}

/// Name and type of one parameter spec: `x`, `(x T)` or `(x T pred)`; `(cons name type-or-nil)`.
pub fn xat21_param(p: Val) -> Val {
    if al_truthy(&(xat21_name_p(p))) {
        cons(p, None)
    } else if (pairp(p) && al_truthy(&(xat21_name_p(head(p)))) && pairp(tail(p))) {
        cons(head(p), head(tail(p)))
    } else if (pairp(p) && al_truthy(&(xat21_name_p(head(p))))) {
        cons(head(p), None)
    } else {
        cons(None, None)
    }
}

/// Symbols mentioned anywhere in a tree (quoted data included: freshness must avoid every spelling).
pub fn xat21_syms_loop(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else if pairp(head(stk)) {
        xat21_syms_loop(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), acc)
    } else if al_truthy(&(xat21_name_p(head(stk)))) {
        xat21_syms_loop(tail(stk), map_put(acc, xat21_lc(head(stk)), true))
    } else {
        xat21_syms_loop(tail(stk), acc)
    }
}

/// Set (map) of every lowercased symbol spelling in a tree.
pub fn xat21_syms(tree: Val) -> Val {
    xat21_syms_loop(vec![tree], HashMap::new())
}

/// Fresh name `<base><k>` absent from a symbol set.
pub fn xat21_fresh(base: String, used: Val, k: i64) -> String {
    let s = concat(base, k.to_string());
    if used.contains_key(s) {
        xat21_fresh(base, used, al_wrap((k + 1)))
    } else {
        s
    }
}

/// Method record of a trait signature item `(m params -> R [effects] contracts...)`:
/// `(vec name params ret effects contracts default-p)`.
pub fn xat21_parse_sig(it: Val) -> Val {
    let r0 = tail(tail(it));
    let has_ret = if pairp(r0) {
        (if al_truthy(&(xat21_is(head(r0), "->"))) { pairp(tail(r0)) } else { None })
    } else {
        None
    };
    let ret = (if al_truthy(&(has_ret)) { head(tail(r0)) } else { None });
    let r1 = (if al_truthy(&(has_ret)) { tail(tail(r0)) } else { r0 });
    let has_eff = (if pairp(r1) { xat21_eff_clause_p(head(r1)) } else { None });
    let eff = (if al_truthy(&(has_eff)) { head(r1) } else { None });
    let cs = (if al_truthy(&(has_eff)) { tail(r1) } else { r1 });
    vec![head(it), nth(1, it), ret, eff, xat21_contracts(cs, None), None]
}

/// Method record of a trait default method `(def m params ...)`.
pub fn xat21_parse_default(it: Val) -> Val {
    let sd = xat21_split_def(it);
    vec![
        al_at(sd, 0),
        al_at(sd, 1),
        al_at(sd, 2),
        al_at(sd, 3),
        xat21_contracts(al_at(sd, 4), None),
        true
    ]
}

/// Walk trait items, accumulating `(vec supers methods assocs)`; `in-super` consumes super specs after `:super`.
pub fn xat21_trait_items(its: Val, in_super: Val, sups: Val, ms: Val, asc: Val) -> Val {
    if (!pairp(its)) {
        vec![reverse(sups), reverse(ms), reverse(asc)]
    } else {
        let it = head(its);
        if al_truthy(&(xat21_is(it, ":super"))) {
            xat21_trait_items(tail(its), true, sups, ms, asc)
        } else if (pairp(it) && al_truthy(&(xat21_is(head(it), ":type"))) && pairp(tail(it))) {
            xat21_trait_items(tail(its), None, sups, ms, cons(xat21_lc(head(tail(it))), asc))
        } else if (pairp(it) && al_truthy(&(xat21_def_head_p(head(it))))) {
            xat21_trait_items(tail(its), None, sups, cons(xat21_parse_default(it), ms), asc)
        } else if (al_truthy(&(in_super)) &&
            pairp(it) &&
            al_truthy(&(xat21_name_p(head(it)))) &&
            pairp(tail(it)) &&
            al_truthy(&(xat21_name_p(head(tail(it)))))) {
            xat21_trait_items(tail(its), true, cons(xat21_lc(head(it)), sups), ms, asc)
        } else if (pairp(it) &&
            al_truthy(&(xat21_name_p(head(it)))) &&
            pairp(tail(it)) &&
            al_truthy(&(xat21_plist_p(head(tail(it)))))) {
            xat21_trait_items(tail(its), None, sups, cons(xat21_parse_sig(it), ms), asc)
        } else {
            xat21_trait_items(tail(its), None, sups, ms, asc)
        }
    }
}

/// Trait record `(vec name tvar-lc effect-params supers methods assocs form)` of `(trait (Name a !e ...) ...)`.
pub fn xat21_parse_trait(f: Val) -> Val {
    let hdr = nth(1, f);
    let r = xat21_trait_items(tail(tail(f)), None, None, None, None);
    vec![
        head(hdr),
        xat21_lc(head(tail(hdr))),
        xat21_effs_of(tail(tail(hdr)), None),
        al_at(r, 0),
        al_at(r, 1),
        al_at(r, 2),
        f
    ]
}

/// Lowercased effect symbols of a header tail.
pub fn xat21_effs_of(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else if al_truthy(&(xat21_eff_sym_p(head(xs)))) {
        xat21_effs_of(tail(xs), cons(xat21_lc(head(xs)), acc))
    } else {
        xat21_effs_of(tail(xs), acc)
    }
}

/// Impl items: `(cons assoc-map method-defs)`.
pub fn xat21_impl_items(its: Val, am: Val, ds: Val) -> Val {
    if (!pairp(its)) {
        cons(am, reverse(ds))
    } else if (pairp(head(its)) &&
        al_truthy(&(xat21_is(head(head(its)), ":type"))) &&
        (xat21_plen(head(its)) >= 3)) {
        xat21_impl_items(tail(its), map_put(am, xat21_lc(nth(1, head(its))), nth(2, head(its))), ds)
    } else if (pairp(head(its)) && al_truthy(&(xat21_def_head_p(head(head(its)))))) {
        xat21_impl_items(tail(its), am, cons(head(its), ds))
    } else {
        xat21_impl_items(tail(its), am, ds)
    }
}

/// True when an impl method definition declares a non-pure effect clause.
pub fn xat21_defs_impure_p(ds: Val) -> bool {
    if ds.is_none() {
        None
    } else if (!(al_truthy(&(xat21_pure_clause_p(al_at(xat21_split_def(head(ds)), 3)))))) {
        true
    } else {
        xat21_defs_impure_p(tail(ds))
    }
}

/// Impl record `(vec trait-lc type type-key effect-args assoc-map defs pimpl-p form impure-p)`, or nil when the
/// form names no known trait. A parameterized impl `(impl (a :where ...) (T (Bx a)) ...)` is flagged pimpl.
pub fn xat21_parse_impl(f: Val, traits: Val) -> Val {
    let h1 = nth(1, f);
    let conc = if pairp(h1) {
        if al_truthy(&(xat21_name_p(head(h1)))) {
            traits.contains_key(xat21_lc(head(h1)))
        } else {
            None
        }
    } else {
        None
    };
    let hdr = (if al_truthy(&(conc)) { h1 } else { nth(2, f) });
    let its = (if al_truthy(&(conc)) { tail(tail(f)) } else { tail(tail(tail(f))) });
    if (!(pairp(hdr) &&
        al_truthy(&(xat21_name_p(head(hdr)))) &&
        traits.contains_key(xat21_lc(head(hdr))) &&
        pairp(tail(hdr)))) {
        None
    } else {
        let ia = xat21_impl_items(its, HashMap::new(), None);
        let effs = tail(tail(hdr));
        vec![
            xat21_lc(head(hdr)),
            head(tail(hdr)),
            xat21_lc(head(tail(hdr))),
            effs,
            head(ia),
            tail(ia),
            (!al_truthy(&(conc))),
            f,
            (if (!al_truthy(&(xat21_pure_clause_p(effs)))) { true } else { xat21_defs_impure_p(tail(ia)) })
        ]
    }
}

/// Name and type parameters of a declaration header `Name` or `(Name a ...)`.
pub fn xat21_decl_hdr(h: Val) -> Val {
    if pairp(h) {
        cons(head(h), xat21_hdr_tvs(tail(h), None))
    } else {
        cons(h, None)
    }
}

/// Field types of struct fields (`(f T)` or a bare `f`, typed `any`).
pub fn xat21_field_tys(fs: Val, acc: Val) -> Val {
    if (!pairp(fs)) {
        reverse(acc)
    } else if (pairp(head(fs)) && pairp(tail(head(fs)))) {
        xat21_field_tys(tail(fs), cons(head(tail(head(fs))), acc))
    } else if al_truthy(&(xat21_name_p(head(fs)))) {
        xat21_field_tys(tail(fs), cons(sym("any"), acc))
    } else {
        xat21_field_tys(tail(fs), acc)
    }
}

/// Variant table of a `data` declaration: ctor-lc -> field types.
pub fn xat21_variants(vs: Val, acc: Val) -> Val {
    if (!pairp(vs)) {
        acc
    } else if al_truthy(&(xat21_name_p(head(vs)))) {
        xat21_variants(tail(vs), map_put(acc, xat21_lc(head(vs)), None))
    } else if (pairp(head(vs)) && al_truthy(&(xat21_name_p(head(head(vs)))))) {
        xat21_variants(tail(vs), map_put(acc, xat21_lc(head(head(vs))), xat21_field_tys(tail(head(vs)), None)))
    } else {
        xat21_variants(tail(vs), acc)
    }
}

/// Candidate maker names of a struct: `make-S`, plus `<q>/make-<s>` and `<q>__make-<s>` at every qualifier split,
/// covering both module flatteners (`m/S` in alien-lean, `m__S` in alien-verify). A user def of the same name wins in
/// `xat21-tyof-call`, so a candidate never overrides a declared return type.
pub fn xat21_maker_names(nlc: String, i: i64, acc: Val) -> Val {
    if (i >= nlc.len()) {
        acc
    } else if (al_at(nlc, i) == 47) {
        xat21_maker_names(nlc, al_wrap((i + 1)), cons(
            concat((&nlc[0..al_wrap((i + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), "make-", (&nlc[al_wrap((i + 1))..nlc.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
            acc
        ))
    } else if (al_truthy(&(string_eq_at(nlc, i, "__"))) && (i > 0) && (al_wrap((i + 2)) < nlc.len())) {
        xat21_maker_names(nlc, al_wrap((i + 1)), cons(
            concat((&nlc[0..al_wrap((i + 2))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), "make-", (&nlc[al_wrap((i + 2))..nlc.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
            acc
        ))
    } else {
        xat21_maker_names(nlc, al_wrap((i + 1)), acc)
    }
}

/// Register maker candidates.
pub fn xat21_add_makers(ns: Val, nlc: Val, acc: Val) -> Val {
    if ns.is_none() {
        acc
    } else {
        xat21_add_makers(tail(ns), nlc, map_put(acc, head(ns), nlc))
    }
}

/// Index of the last `/` in a string, or -1.
pub fn xat21_last_slash(s: String, i: i64, last: i64) -> i64 {
    if (i >= s.len()) {
        last
    } else if (al_at(s, i) == 47) {
        xat21_last_slash(s, al_wrap((i + 1)), i)
    } else {
        xat21_last_slash(s, al_wrap((i + 1)), last)
    }
}

/// Fresh empty declaration table:
/// 0 traits, 1 impls (list), 2 structs, 3 datas, 4 aliases, 5 defs, 6 makers, 7 ctors, 8 method->trait,
/// 9 nominal aliases (Wave-T21 newtypes over a scalar, kept as their own type keys).
pub fn xat21_empty_st() -> Val {
    vec![
        HashMap::new(),
        None,
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new()
    ]
}

/// Register one trait and its method names.
pub fn xat21_add_trait(st: Val, f: Val) -> Val {
    let tr = xat21_parse_trait(f);
    let tlc = xat21_lc(al_at(tr, 0));
    map_put(map_put(st, 0, map_put(al_at(st, 0), tlc, tr)), 8, xat21_add_mnames(al_at(tr, 4), tlc, al_at(st, 8)))
}

/// Map each method name of a trait to the trait.
pub fn xat21_add_mnames(ms: Val, tlc: Val, acc: Val) -> Val {
    if ms.is_none() {
        acc
    } else {
        xat21_add_mnames(tail(ms), tlc, map_put(acc, xat21_lc(al_at(head(ms), 0)), tlc))
    }
}

/// Register one struct, data or alias declaration.
pub fn xat21_add_type(st: Val, f: Val) -> Val {
    let hd = xat21_decl_hdr(nth(1, f));
    let nlc = xat21_lc(head(hd));
    if (al_truthy(&(xat21_is(head(f), "struct"))) || al_truthy(&(xat21_is(head(f), "defstruct")))) {
        map_put(map_put(st, 2, map_put(al_at(st, 2), nlc, vec![head(hd), tail(hd), xat21_field_tys(tail(tail(f)), None)])), 6, xat21_add_makers(xat21_maker_names(nlc, 0, vec![concat("make-", nlc)]), nlc, al_at(st, 6)))
    } else if al_truthy(&(xat21_is(head(f), "data"))) {
        let vm = xat21_variants(tail(tail(f)), HashMap::new());
        map_put(map_put(st, 3, map_put(al_at(st, 3), nlc, vec![head(hd), tail(hd), vm])), 7, xat21_add_ctors(map_keys(vm), nlc, al_at(st, 7)))
    } else {
        map_put(st, 4, map_put(al_at(st, 4), nlc, vec![head(hd), tail(hd), nth(2, f)]))
    }
}

/// Map every constructor of a data type to the type.
pub fn xat21_add_ctors(ks: Val, nlc: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xat21_add_ctors(tail(ks), nlc, map_put(acc, head(ks), nlc))
    }
}

/// Register one top-level def: `(vec name tvars params ret)`.
pub fn xat21_add_def(st: Val, f: Val) -> Val {
    let sd = xat21_split_def(f);
    let tvs = (if pairp(nth(1, f)) { xat21_hdr_tvs(tail(nth(1, f)), None) } else { None });
    if al_truthy(&(xat21_name_p(al_at(sd, 0)))) {
        map_put(st, 5, map_put(al_at(st, 5), xat21_lc(al_at(sd, 0)), vec![al_at(sd, 0), tvs, al_at(sd, 1), al_at(sd, 2)]))
    } else {
        st
    }
}

/// First pass: traits and types (impls need the trait table).
pub fn xat21_collect_a(forms: Val, st: Val) -> Val {
    if forms.is_none() {
        st
    } else {
        let f = head(forms);
        xat21_collect_a(tail(forms), (if (!(pairp(f) && al_truthy(&(xat21_plist_p(f))) && pairp(tail(f)))) { st } else { (if (al_truthy(&(xat21_is(head(f), "trait"))) &&
            pairp(nth(1, f)) &&
            al_truthy(&(xat21_name_p(head(nth(1, f)))))) { xat21_add_trait(st, f) } else { (if (al_truthy(&(xat21_is(head(f), "struct"))) ||
            al_truthy(&(xat21_is(head(f), "defstruct"))) ||
            al_truthy(&(xat21_is(head(f), "data"))) ||
            (al_truthy(&(xat21_is(head(f), "type"))) && (xat21_plen(f) == 3))) { xat21_add_type(st, f) } else { (if al_truthy(&(xat21_def_head_p(head(f)))) { xat21_add_def(st, f) } else { st }) }) }) }))
    }
}

/// Second pass: impls.
pub fn xat21_collect_b(forms: Val, st: Val) -> Val {
    if forms.is_none() {
        map_put(st, 1, reverse(al_at(st, 1)))
    } else {
        let f = head(forms);
        let ir = (if al_truthy(&(xat21_form_p(f, "impl"))) { xat21_parse_impl(f, al_at(st, 0)) } else { None });
        xat21_collect_b(tail(forms), (if ir.is_none() { st } else { map_put(st, 1, cons(ir, al_at(st, 1))) }))
    }
}

/// Declaration table of a flattened program.
pub fn xat21_collect(forms: Val) -> Val {
    xat21_collect_nt(forms, HashMap::new())
}

/// Declaration table of a flattened program whose 0-arity aliases named in `nts` are nominal newtypes: they keep
/// their own type key (never expanded to the base) and count as ground, so dispatch matches the compiler's.
pub fn xat21_collect_nt(forms: Val, nts: Val) -> Val {
    xat21_collect_b(forms, xat21_collect_a(forms, map_put(xat21_empty_st(), 9, nts)))
}

/// Base of an inline-refined spelling: `(T pred)` and `(T b pred ...)` read as `T`; anything else unchanged.
pub fn xat21_unrefine(ty: Val) -> Val {
    if (!(pairp(ty) &&
        al_truthy(&(xat21_plist_p(ty))) &&
        al_truthy(&(xat21_name_p(head(ty)))) &&
        pairp(tail(ty)))) {
        ty
    } else if ((xat21_plen(ty) == 2) &&
        pairp(head(tail(ty))) &&
        al_truthy(&(xat21_name_p(head(head(tail(ty)))))) &&
        (!al_truthy(&(xat21_type_head_p(head(head(tail(ty)))))))) {
        head(ty)
    } else if ((xat21_plen(ty) >= 3) && al_truthy(&(xat21_name_p(head(tail(ty))))) && pairp(nth(2, ty))) {
        head(ty)
    } else {
        ty
    }
}

/// Container and type-constructor heads, which never start a refinement.
pub fn xat21_type_head_p(h: Val) -> bool {
    let s = xat21_lc(h);
    (
        (s == "list") ||
        (
            (s == "vec") ||
            (
                (s == "map") ||
                (
                    (s == "pvec") ||
                    (
                        (s == "set") ||
                        (
                            (s == "?") ||
                            (
                                (s == "or") ||
                                (
                                    (s == "fn") ||
                                    (
                                        (s == "dyn") ||
                                        (
                                            (s == "record") ||
                                            (
                                                (s == "tuple") ||
                                                (
                                                    (s == "values") ||
                                                    ((s == "pair") || ((s == "i64-vec") || ((s == "f64-vec") || ((s == "u8-vec") || (s == "and")))))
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
        )
    )
}

/// Normalize a type: expand 0-arity aliases (refined aliases to their base), recursively, with bounded fuel.
pub fn xat21_norm_ty(ty: Val, st: Val, fuel: i64) -> Val {
    if (fuel <= 0) {
        ty
    } else if al_truthy(&(xat21_name_p(ty))) {
        let a = al_map_get_or(al_at(st, 4), xat21_lc(ty), None);
        if ((!a.is_none()) && (al_at(a, 1)).is_none() && (!((al_at(st, 9)).contains_key(xat21_lc(ty))))) {
            xat21_norm_ty(xat21_unrefine(al_at(a, 2)), st, al_wrap((fuel - 1)))
        } else {
            ty
        }
    } else if (pairp(ty) &&
        al_truthy(&(xat21_plist_p(ty))) &&
        al_truthy(&(xat21_name_p(head(ty)))) &&
        (al_at(st, 4)).contains_key(xat21_lc(head(ty))) &&
        (!((al_at((al_at(st, 4)).get(xat21_lc(head(ty))), 1)).is_none()))) {
        let a = (al_at(st, 4)).get(xat21_lc(head(ty)));
        xat21_norm_ty(xat21_subst_ty(xat21_unrefine(al_at(a, 2)), xat21_zip_sm(al_at(a, 1), tail(ty), HashMap::new())), st, al_wrap((fuel - 1)))
    } else if (pairp(ty) && al_truthy(&(xat21_plist_p(ty))) && (!(al_truthy(&(xat21_is(head(ty), "dyn")))))) {
        xat21_norm_list(ty, st, al_wrap((fuel - 1)), None)
    } else {
        ty
    }
}

/// Normalize every element of a type list.
pub fn xat21_norm_list(xs: Val, st: Val, fuel: i64, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xat21_norm_list(tail(xs), st, fuel, cons(xat21_norm_ty(head(xs), st, fuel), acc))
    }
}

/// Canonical key of a type after alias normalization.
pub fn xat21_ty_key(ty: Val, st: Val) -> String {
    xat21_lc(xat21_norm_ty(ty, st, 16))
}

/// First symbol of a type that is a type variable in `tvs` (a map of lowercased names), or nil.
pub fn xat21_ty_tvar(ty: Val, tvs: Val) -> Val {
    if al_truthy(&(xat21_name_p(ty))) {
        if tvs.contains_key(xat21_lc(ty)) {
            xat21_lc(ty)
        } else {
            None
        }
    } else if pairp(ty) {
        let a = xat21_ty_tvar(head(ty), tvs);
        if a.is_none() {
            xat21_ty_tvar(tail(ty), tvs)
        } else {
            a
        }
    } else {
        None
    }
}

/// Map of a list of lowercased names.
pub fn xat21_set_of(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xat21_set_of(tail(xs), map_put(acc, head(xs), true))
    }
}

/// Substitute type variables (lowercased keys of `sm`) in a type.
pub fn xat21_subst_ty(ty: Val, sm: Val) -> Val {
    if al_truthy(&(xat21_name_p(ty))) {
        al_map_get_or(sm, xat21_lc(ty), ty)
    } else if pairp(ty) {
        cons(xat21_subst_ty(head(ty), sm), xat21_subst_ty(tail(ty), sm))
    } else {
        ty
    }
}

/// Zip type parameters with arguments into a substitution map.
pub fn xat21_zip_sm(ps: Val, as_: Val, acc: Val) -> Val {
    if (ps.is_none() || (!pairp(as_))) {
        acc
    } else {
        xat21_zip_sm(tail(ps), tail(as_), map_put(acc, head(ps), head(as_)))
    }
}

/// D5 scan: the first of "dyn", "fn" or "any" a packed type mentions through its fields, elements, aliases and
/// nested declarations (bounded), or nil.
pub fn xat21_ty_bad(ty: Val, st: Val, seen: Val, fuel: i64) -> Val {
    if (fuel <= 0) {
        "any"
    } else if ty.is_none() {
        None
    } else if al_truthy(&(xat21_name_p(ty))) {
        xat21_name_bad(xat21_lc(ty), None, st, seen, fuel)
    } else if (!pairp(ty)) {
        None
    } else if al_truthy(&(xat21_is(head(ty), "dyn"))) {
        "dyn"
    } else if al_truthy(&(xat21_is(head(ty), "fn"))) {
        "fn"
    } else if (al_truthy(&(xat21_name_p(head(ty)))) &&
        ((al_at(st, 2)).contains_key(xat21_lc(head(ty))) ||
            (al_at(st, 3)).contains_key(xat21_lc(head(ty))) ||
            (al_at(st, 4)).contains_key(xat21_lc(head(ty))))) {
        let a = xat21_list_bad(tail(ty), st, seen, fuel);
        if a.is_none() {
            xat21_name_bad(xat21_lc(head(ty)), tail(ty), st, seen, fuel)
        } else {
            a
        }
    } else {
        xat21_list_bad(ty, st, seen, fuel)
    }
}

/// D5 scan of a list of types.
pub fn xat21_list_bad(xs: Val, st: Val, seen: Val, fuel: i64) -> Val {
    if (!pairp(xs)) {
        None
    } else {
        let a = xat21_ty_bad(head(xs), st, seen, al_wrap((fuel - 1)));
        if a.is_none() {
            xat21_list_bad(tail(xs), st, seen, fuel)
        } else {
            a
        }
    }
}

/// D5 scan of a declared name applied to `args`: struct fields, data variant fields and alias targets.
pub fn xat21_name_bad(nlc: String, args: Val, st: Val, seen: Val, fuel: i64) -> Val {
    if (nlc == "any") {
        "any"
    } else if (nlc == "fn") {
        "fn"
    } else if seen.contains_key(nlc) {
        None
    } else if (al_at(st, 2)).contains_key(nlc) {
        let s = (al_at(st, 2)).get(nlc);
        xat21_list_bad(xat21_subst_ty(al_at(s, 2), xat21_zip_sm(al_at(s, 1), args, HashMap::new())), st, map_put(seen, nlc, true), al_wrap((fuel - 1)))
    } else if (al_at(st, 3)).contains_key(nlc) {
        let d = (al_at(st, 3)).get(nlc);
        xat21_vars_bad(map_keys(al_at(d, 2)), al_at(d, 2), xat21_zip_sm(al_at(d, 1), args, HashMap::new()), st, map_put(seen, nlc, true), al_wrap((fuel - 1)))
    } else if (al_at(st, 4)).contains_key(nlc) {
        let a = (al_at(st, 4)).get(nlc);
        xat21_ty_bad(xat21_subst_ty(xat21_unrefine(al_at(a, 2)), xat21_zip_sm(al_at(a, 1), args, HashMap::new())), st, map_put(seen, nlc, true), al_wrap((fuel - 1)))
    } else {
        None
    }
}

/// D5 scan of data variants.
pub fn xat21_vars_bad(ks: Val, vm: Val, sm: Val, st: Val, seen: Val, fuel: i64) -> Val {
    if ks.is_none() {
        None
    } else {
        let a = xat21_list_bad(xat21_subst_ty(vm.get(head(ks)), sm), st, seen, fuel);
        if a.is_none() {
            xat21_vars_bad(tail(ks), vm, sm, st, seen, fuel)
        } else {
            a
        }
    }
}

/// Supertrait closure of a trait in depth-first pre-order with first-visit de-duplication (Wave-T18 B8).
pub fn xat21_closure(stk: Val, st: Val, acc: Val) -> Val {
    if stk.is_none() {
        reverse(acc)
    } else if al_truthy(&(xat21_smem_p(head(stk), acc))) {
        xat21_closure(tail(stk), st, acc)
    } else {
        let tr = al_map_get_or(al_at(st, 0), head(stk), None);
        xat21_closure(xat21_app((if tr.is_none() { None } else { al_at(tr, 3) }), tail(stk)), st, cons(head(stk), acc))
    }
}

/// Associated-type names of a trait closure, in walk order.
pub fn xat21_closure_assocs(tls: Val, st: Val, acc: Val) -> Val {
    if tls.is_none() {
        reverse(acc)
    } else {
        let tr = al_map_get_or(al_at(st, 0), head(tls), None);
        xat21_closure_assocs(tail(tls), st, (if tr.is_none() { acc } else { xat21_app(reverse(al_at(tr, 5)), acc) }))
    }
}

/// Parse a dyn spec `T` or `(T E ... (= (A) Ty) ...)` into `(vec trait-lc effects assoc-map)`.
pub fn xat21_spec(spec: Val) -> Val {
    if pairp(spec) {
        vec![
            xat21_lc(head(spec)),
            xat21_spec_effs(tail(spec), None),
            xat21_spec_assocs(tail(spec), HashMap::new())
        ]
    } else {
        vec![xat21_lc(spec), None, HashMap::new()]
    }
}

/// Effect arguments of a dyn spec tail, one per effect parameter and kept raw: every tail element that is not an
/// associated-type binding `(= (A) T)`, so a nested effect list such as `((!fs))` is never dropped.
pub fn xat21_spec_effs(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else if (pairp(head(xs)) && al_truthy(&(xat21_is(head(head(xs)), "=")))) {
        xat21_spec_effs(tail(xs), acc)
    } else {
        xat21_spec_effs(tail(xs), cons(head(xs), acc))
    }
}

/// Concrete effect names the variance filter understands (`!pure` included).
pub fn xat21_known_effect_p(s: String) -> bool {
    (
        (s == "!pure") ||
        (
            (s == "!io") ||
            (
                (s == "!fs") ||
                (
                    (s == "!fs-ro") ||
                    (
                        (s == "!fs-rw") ||
                        (
                            (s == "!net") ||
                            (
                                (s == "!exec") ||
                                ((s == "!actors") || ((s == "!jit") || ((s == "!try") || ((s == "!dyn") || (s == "!ffi")))))
                            )
                        )
                    )
                )
            )
        )
    )
}

/// True when an effect argument is provably `!pure`: absent, or (nested lists of) `!pure` only. An effect variable,
/// an unknown name or any other shape is not provably pure, so the variance filter then excludes nothing.
pub fn xat21_provably_pure_p(x: Val) -> bool {
    if x.is_none() {
        true
    } else if al_truthy(&(xat21_name_p(x))) {
        (xat21_lc(x) == "!pure")
    } else if stringp(x) {
        (x == "!pure")
    } else if pairp(x) {
        if al_truthy(&(xat21_provably_pure_p(head(x)))) {
            xat21_provably_pure_p(tail(x))
        } else {
            None
        }
    } else {
        None
    }
}

/// True when an impl effect argument names a concrete non-pure effect (anywhere in a nested list).
pub fn xat21_concrete_effect_p(x: Val) -> bool {
    if x.is_none() {
        None
    } else if al_truthy(&(xat21_name_p(x))) {
        if al_truthy(&(xat21_known_effect_p(xat21_lc(x)))) {
            (!(xat21_lc(x) == "!pure"))
        } else {
            None
        }
    } else if pairp(x) {
        al_or(xat21_concrete_effect_p(head(x)), || xat21_concrete_effect_p(tail(x)))
    } else {
        None
    }
}

/// Associated-type bindings `(= (A) Ty)` of a dyn spec tail.
pub fn xat21_spec_assocs(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        acc
    } else if (pairp(head(xs)) && al_truthy(&(xat21_is(head(head(xs)), "="))) && (xat21_plen(head(xs)) == 3)) {
        let a = nth(1, head(xs));
        xat21_spec_assocs(tail(xs), map_put(acc, xat21_lc((if pairp(a) { head(a) } else { a })), nth(2, head(xs))))
    } else {
        xat21_spec_assocs(tail(xs), acc)
    }
}

/// Canonical associated-type key of a binding map over a trait's closure assocs (declaration order).
pub fn xat21_akey(names: Val, am: Val, st: Val, acc: String) -> String {
    if names.is_none() {
        acc
    } else {
        xat21_akey(tail(names), am, st, if am.contains_key(head(names)) {
            concat(acc, ";", head(names), "=", xat21_ty_key(am.get(head(names)), st))
        } else {
            acc
        })
    }
}

/// Group key `trait|assocs` of a parsed spec.
pub fn xat21_gkey(sp: Val, st: Val) -> String {
    concat(al_at(sp, 0), "|", xat21_akey(xat21_closure_assocs(xat21_closure(vec![al_at(sp, 0)], st, None), st, None), al_at(sp, 2), st, ""))
}

/// Bind one name to a type (nil = unknown) in a scope map.
pub fn xat21_env_bind(env: Val, nm: Val, ty: Val) -> Val {
    if al_truthy(&(xat21_name_p(nm))) {
        map_put(env, xat21_lc(nm), vec![ty])
    } else {
        env
    }
}

/// Type stored for a declared parameter or binder type: a `(vec 'tp a)` marker for a type variable in scope.
pub fn xat21_decl_ty(ty: Val, tvs: Val) -> Val {
    if ty.is_none() {
        None
    } else if (al_truthy(&(xat21_name_p(ty))) && tvs.contains_key(xat21_lc(ty))) {
        vec![sym("tp"), xat21_lc(ty)]
    } else {
        xat21_unrefine(ty)
    }
}

/// Scope of a parameter list.
pub fn xat21_param_env(ps: Val, env: Val, tvs: Val) -> Val {
    if (!pairp(ps)) {
        env
    } else {
        let p = xat21_param(head(ps));
        xat21_param_env(tail(ps), xat21_env_bind(env, head(p), xat21_decl_ty(tail(p), tvs)), tvs)
    }
}

/// Forget every variable a `match` pattern binds, typing `(: v T)` binders with `T` and skipping constructor heads.
pub fn xat21_pat_env(pat: Val, env: Val, tvs: Val, st: Val) -> Val {
    if (pairp(pat) &&
        al_truthy(&(xat21_is(head(pat), ":"))) &&
        (xat21_plen(pat) == 3) &&
        al_truthy(&(xat21_name_p(nth(1, pat))))) {
        xat21_env_bind(env, nth(1, pat), xat21_decl_ty(nth(2, pat), tvs))
    } else if (pairp(pat) && al_truthy(&(xat21_is(head(pat), "quote")))) {
        env
    } else if (pairp(pat) && al_truthy(&(xat21_name_p(head(pat))))) {
        xat21_pat_list_env(tail(pat), env, tvs, st)
    } else if pairp(pat) {
        xat21_pat_env(tail(pat), xat21_pat_env(head(pat), env, tvs, st), tvs, st)
    } else if (al_truthy(&(xat21_name_p(pat))) &&
        (!(xat21_lc(pat) == "_")) &&
        (!((al_at(st, 7)).contains_key(xat21_lc(pat))))) {
        xat21_env_bind(env, pat, None)
    } else {
        env
    }
}

/// Bind variables across sub-patterns of a compound `match` pattern.
pub fn xat21_pat_list_env(ps: Val, env: Val, tvs: Val, st: Val) -> Val {
    if (!pairp(ps)) {
        env
    } else {
        xat21_pat_list_env(tail(ps), xat21_pat_env(head(ps), env, tvs, st), tvs, st)
    }
}

/// Bind every name of an `mv-let` / `bind` binder list (with optional `(: v T)` or `(v T)` annotations).
pub fn xat21_vars_env(vs: Val, env: Val, tvs: Val) -> Val {
    if (!pairp(vs)) {
        env
    } else if (pairp(head(vs)) &&
        al_truthy(&(xat21_is(head(head(vs)), ":"))) &&
        (xat21_plen(head(vs)) == 3) &&
        al_truthy(&(xat21_name_p(nth(1, head(vs)))))) {
        xat21_vars_env(tail(vs), xat21_env_bind(env, nth(1, head(vs)), xat21_decl_ty(nth(2, head(vs)), tvs)), tvs)
    } else if (pairp(head(vs)) && al_truthy(&(xat21_name_p(head(head(vs))))) && pairp(tail(head(vs)))) {
        xat21_vars_env(tail(vs), xat21_env_bind(env, head(head(vs)), xat21_decl_ty(head(tail(head(vs))), tvs)), tvs)
    } else if al_truthy(&(xat21_name_p(head(vs)))) {
        xat21_vars_env(tail(vs), xat21_env_bind(env, head(vs), None), tvs)
    } else {
        xat21_vars_env(tail(vs), env, tvs)
    }
}

/// Element type of a `(list T)`, `(vec T)` or `(pvec T)` type, or nil.
pub fn xat21_elem_ty(ty: Val) -> Val {
    if (pairp(ty) &&
        (xat21_plen(ty) == 2) &&
        (al_truthy(&(xat21_is(head(ty), "list"))) ||
            al_truthy(&(xat21_is(head(ty), "vec"))) ||
            al_truthy(&(xat21_is(head(ty), "pvec"))))) {
        head(tail(ty))
    } else {
        None
    }
}

/// Infer type parameters of a generic constructor from argument types: `(S T1 ...)`, or a `(vec 'tp a)` marker
/// naming the first parameter left unresolved.
pub fn xat21_gen_app(nm: Val, tps: Val, ftys: Val, args: Val, env: Val, cx: Val) -> Val {
    let sm = xat21_infer_tps(ftys, args, env, cx, HashMap::new());
    xat21_gen_app_loop(nm, tps, sm, None)
}

/// Build the instance type or the unresolved marker.
pub fn xat21_gen_app_loop(nm: Val, tps: Val, sm: Val, acc: Val) -> Val {
    if tps.is_none() {
        cons(nm, reverse(acc))
    } else if sm.contains_key(head(tps)) {
        xat21_gen_app_loop(nm, tail(tps), sm, cons(sm.get(head(tps)), acc))
    } else {
        vec![sym("tp-unres"), head(tps)]
    }
}

/// Bind a field type that is exactly a type parameter to the argument's concrete type.
pub fn xat21_infer_tps(ftys: Val, args: Val, env: Val, cx: Val, sm: Val) -> Val {
    if ((!pairp(ftys)) || (!pairp(args))) {
        sm
    } else {
        let at1 = xat21_tyof(head(args), env, cx);
        xat21_infer_tps(tail(ftys), tail(args), env, cx, if (al_truthy(&(xat21_name_p(head(ftys)))) &&
                (!at1.is_none()) &&
                (!vecp(at1)) &&
                (!sm.contains_key(xat21_lc(head(ftys))))) {
            map_put(sm, xat21_lc(head(ftys)), at1)
        } else {
            sm
        })
    }
}

/// Static type of an expression, nil when unknown, or a `(vec 'tp a)` marker for a type variable.
pub fn xat21_tyof(e: Val, env: Val, cx: Val) -> Val {
    let st = al_at(cx, 0);
    if al_truthy(&(integerp(e))) {
        sym("i64")
    } else if stringp(e) {
        sym("str")
    } else if al_eq(e, true) {
        sym("bool")
    } else if al_truthy(&(xat21_name_p(e))) {
        let b = al_map_get_or(env, xat21_lc(e), None);
        if (!b.is_none()) {
            head(b)
        } else if (al_at(st, 7)).contains_key(xat21_lc(e)) {
            xat21_ctor_ty(xat21_lc(e), None, env, cx)
        } else {
            None
        }
    } else if (!(pairp(e) && al_truthy(&(xat21_plist_p(e))) && al_truthy(&(xat21_name_p(head(e)))))) {
        None
    } else {
        xat21_tyof_call(e, env, cx)
    }
}

/// Static type of a call form (see `xat21-tyof`).
pub fn xat21_tyof_call(e: Val, env: Val, cx: Val) -> Val {
    let st = al_at(cx, 0);
    let h = xat21_lc(head(e));
    let lhs = (if al_truthy(&(xat21_special_head_p(head(e)))) { None } else { al_map_get_or(env, h, None) });
    if (!lhs.is_none()) {
        None
    } else if ((h == "pack-dyn") && pairp(tail(e))) {
        vec![sym("dyn"), head(tail(e))]
    } else if (al_at(st, 5)).contains_key(h) {
        let d = (al_at(st, 5)).get(h);
        if ((al_at(d, 3)).is_none() ||
            (!((xat21_ty_tvar(al_at(d, 3), xat21_set_of(al_at(d, 1), HashMap::new()))).is_none()))) {
            None
        } else {
            xat21_unrefine(al_at(d, 3))
        }
    } else if (al_at(st, 6)).contains_key(h) {
        let s = (al_at(st, 2)).get((al_at(st, 6)).get(h));
        if (al_at(s, 1)).is_none() {
            al_at(s, 0)
        } else {
            xat21_gen_app(al_at(s, 0), al_at(s, 1), al_at(s, 2), tail(e), env, cx)
        }
    } else if (al_at(st, 7)).contains_key(h) {
        xat21_ctor_ty(h, tail(e), env, cx)
    } else if ((h == "car") || (h == "first")) {
        xat21_elem_ty(xat21_tyof(nth(1, e), env, cx))
    } else if (h == "nth") {
        xat21_elem_ty(xat21_tyof(nth(2, e), env, cx))
    } else if (h == "cdr") {
        let t1 = xat21_tyof(nth(1, e), env, cx);
        if xat21_elem_ty(t1).is_none() {
            None
        } else {
            t1
        }
    } else if (h == "progn") {
        xat21_tyof(xat21_last(tail(e)), env, cx)
    } else if (((h == "let") || (h == "let*")) && pairp(tail(e))) {
        xat21_tyof(xat21_last(tail(tail(e))), head(xat21_binds_env(head(tail(e)), env, cx, (h == "let*"), None)), cx)
    } else if ((h == "if") && (xat21_plen(e) == 4)) {
        let a = xat21_tyof(nth(2, e), env, cx);
        let b = xat21_tyof(nth(3, e), env, cx);
        if ((!a.is_none()) && (!vecp(a)) && (!b.is_none()) && (xat21_ty_key(a, st) == xat21_ty_key(b, st))) {
            a
        } else {
            None
        }
    } else {
        None
    }
}

/// Last element of a proper list.
pub fn xat21_last(xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if tail(xs).is_none() {
        head(xs)
    } else {
        xat21_last(tail(xs))
    }
}

/// Type of a data constructor application (generic data types infer their parameters).
pub fn xat21_ctor_ty(clc: String, args: Val, env: Val, cx: Val) -> Val {
    let st = al_at(cx, 0);
    let d = (al_at(st, 3)).get((al_at(st, 7)).get(clc));
    if (al_at(d, 1)).is_none() {
        al_at(d, 0)
    } else {
        xat21_gen_app(al_at(d, 0), al_at(d, 1), (al_at(d, 2)).get(clc), args, env, cx)
    }
}

/// Extend a scope with `let` bindings; `seq` threads earlier binders into later initializers (`let*`).
/// Returns `(cons env' inner-env-for-inits)` where the second is unused by callers that walk separately.
pub fn xat21_binds_env(bs: Val, env: Val, cx: Val, seq: Val, acc: Val) -> Val {
    if (!pairp(bs)) {
        cons(xat21_bind_all(reverse(acc), env), None)
    } else {
        let b = head(bs);
        let nm = (if (pairp(b) && pairp(head(b))) { head(head(b)) } else { (if pairp(b) { head(b) } else { b }) });
        let dty = (if (pairp(b) && pairp(head(b)) && pairp(tail(head(b)))) { head(tail(head(b))) } else { None });
        let src_env = (if al_truthy(&(seq)) { xat21_bind_all(reverse(acc), env) } else { env });
        let ty = if dty.is_none() {
            (if (pairp(b) && pairp(tail(b))) { xat21_tyof(nth(1, b), src_env, cx) } else { None })
        } else {
            xat21_decl_ty(dty, al_at(cx, 2))
        };
        xat21_binds_env(tail(bs), env, cx, seq, cons(cons(nm, ty), acc))
    }
}

/// Apply `(name . type)` pairs to a scope in order.
pub fn xat21_bind_all(ps: Val, env: Val) -> Val {
    if ps.is_none() {
        env
    } else {
        xat21_bind_all(tail(ps), xat21_env_bind(env, head(head(ps)), tail(head(ps))))
    }
}

/// Walk a list of expressions under one scope.
pub fn xat21_walk_list(es: Val, env: Val, cx: Val, acc: Val, out: Val) -> Val {
    if es.is_none() {
        cons(reverse(out), acc)
    } else if (!pairp(es)) {
        cons(xat21_app(reverse(out), es), acc)
    } else {
        let r = xat21_walk(head(es), env, cx, acc);
        xat21_walk_list(tail(es), env, cx, tail(r), cons(head(r), out))
    }
}

/// Walk `let` / `let*` / `par-let`: initializers in the outer (or threaded) scope, bodies in the extended one.
pub fn xat21_walk_let(e: Val, env: Val, cx: Val, acc: Val) -> Val {
    let seq = xat21_is(head(e), "let*");
    let be = xat21_binds_env(head(tail(e)), env, cx, seq, None);
    let ri = xat21_walk_binds(head(tail(e)), env, cx, acc, seq, None);
    let rb = xat21_walk_list(tail(tail(e)), head(be), cx, tail(ri), None);
    cons(cons(head(e), cons(head(ri), head(rb))), tail(rb))
}

/// Walk binding initializers, threading the scope for `let*`.
pub fn xat21_walk_binds(bs: Val, env: Val, cx: Val, acc: Val, seq: Val, out: Val) -> Val {
    if (!pairp(bs)) {
        cons(reverse(out), acc)
    } else {
        let b = head(bs);
        if (pairp(b) && pairp(tail(b))) {
            let r = xat21_walk(nth(1, b), env, cx, acc);
            let env2 = (if al_truthy(&(seq)) { head(xat21_binds_env(vec![b], env, cx, None, None)) } else { env });
            xat21_walk_binds(tail(bs), env2, cx, tail(r), seq, cons(cons(head(b), cons(head(r), tail(tail(b)))), out))
        } else {
            xat21_walk_binds(tail(bs), env, cx, acc, seq, cons(b, out))
        }
    }
}

/// Walk `mv-let` / `bind`: `(head (vars) init body...)`, vars unknown-typed in the body.
pub fn xat21_walk_mv(e: Val, env: Val, cx: Val, acc: Val) -> Val {
    let ri = xat21_walk(nth(2, e), env, cx, acc);
    let env2 = xat21_vars_env(nth(1, e), env, al_at(cx, 2));
    let rb = xat21_walk_list(tail(tail(tail(e))), env2, cx, tail(ri), None);
    cons(cons(head(e), cons(nth(1, e), cons(head(ri), head(rb)))), tail(rb))
}

/// Walk `lambda`: typed or untyped parameters shadow the enclosing scope.
pub fn xat21_walk_lambda(e: Val, env: Val, cx: Val, acc: Val) -> Val {
    let penv = xat21_param_env(head(tail(e)), env, al_at(cx, 2));
    let rp = xat21_walk_params(head(tail(e)), penv, cx, acc, None);
    let rb = xat21_walk_list(tail(tail(e)), penv, cx, tail(rp), None);
    cons(cons(head(e), cons(head(rp), head(rb))), tail(rb))
}

/// Walk the predicates of `(x T pred ...)` parameter specs (code under the parameter scope: a pack site may hide in
/// a parameter refinement), keeping names and types as written.
pub fn xat21_walk_params(ps: Val, env: Val, cx: Val, acc: Val, out: Val) -> Val {
    if (!pairp(ps)) {
        cons(xat21_app(reverse(out), ps), acc)
    } else if (pairp(head(ps)) && al_truthy(&(xat21_plist_p(head(ps)))) && (xat21_plen(head(ps)) >= 3)) {
        let r = xat21_walk_list(tail(tail(head(ps))), env, cx, acc, None);
        xat21_walk_params(tail(ps), env, cx, tail(r), cons(cons(head(head(ps)), cons(head(tail(head(ps))), head(r))), out))
    } else {
        xat21_walk_params(tail(ps), env, cx, acc, cons(head(ps), out))
    }
}

/// Walk `match`-family clauses: pattern variables shadow; `(: v T)` binders carry `T`.
pub fn xat21_walk_clauses(cs: Val, env: Val, cx: Val, acc: Val, out: Val) -> Val {
    if (!pairp(cs)) {
        cons(reverse(out), acc)
    } else if (!(pairp(head(cs)) && al_truthy(&(xat21_plist_p(head(cs)))))) {
        xat21_walk_clauses(tail(cs), env, cx, acc, cons(head(cs), out))
    } else {
        let rb = xat21_walk_list(tail(head(cs)), xat21_pat_env(head(head(cs)), env, al_at(cx, 2), al_at(cx, 0)), cx, acc, None);
        xat21_walk_clauses(tail(cs), env, cx, tail(rb), cons(cons(head(head(cs)), head(rb)), out))
    }
}

/// Walk `case` clauses: keys are data, bodies are code.
pub fn xat21_walk_case(cs: Val, env: Val, cx: Val, acc: Val, out: Val) -> Val {
    if (!pairp(cs)) {
        cons(reverse(out), acc)
    } else if (!pairp(head(cs))) {
        xat21_walk_case(tail(cs), env, cx, acc, cons(head(cs), out))
    } else {
        let rb = xat21_walk_list(tail(head(cs)), env, cx, acc, None);
        xat21_walk_case(tail(cs), env, cx, tail(rb), cons(cons(head(head(cs)), head(rb)), out))
    }
}

/// Add a site or factor record to the accumulator.
pub fn xat21_acc_site(acc: Val, s: Val) -> Val {
    vec![cons(s, al_at(acc, 0)), al_at(acc, 1)]
}

pub fn xat21_acc_factor(acc: Val, f: Val) -> Val {
    vec![al_at(acc, 0), cons(f, al_at(acc, 1))]
}

/// Walk one expression.
pub fn xat21_walk(e: Val, env: Val, cx: Val, acc: Val) -> Val {
    if (!(pairp(e) && al_truthy(&(xat21_plist_p(e))))) {
        cons(e, acc)
    } else if (!al_truthy(&(xat21_name_p(head(e))))) {
        xat21_walk_list(e, env, cx, acc, None)
    } else if al_truthy(&(xat21_special_head_p(head(e)))) {
        xat21_walk_form(e, env, cx, acc)
    } else if env.contains_key(xat21_lc(head(e))) {
        xat21_walk_list(e, env, cx, acc, None)
    } else {
        xat21_walk_form(e, env, cx, acc)
    }
}

/// Special forms the compiler keeps special even when a local binder takes their name (a parameter named `let` or
/// `pack-dyn` does not turn `(let ...)` or `(pack-dyn ...)` into a call), so the walk never lets a binder shadow them.
pub fn xat21_special_head_p(h: Val) -> bool {
    let s = xat21_lc(h);
    (
        (s == "quote") ||
        (
            (s == "pack-dyn") ||
            (
                (s == "let") ||
                (
                    (s == "let*") ||
                    (
                        (s == "par-let") ||
                        (
                            (s == "mv-let") ||
                            (
                                (s == "bind") ||
                                (
                                    (s == "lambda") ||
                                    (
                                        (s == "match") ||
                                        (
                                            (s == "recv-match") ||
                                            (
                                                (s == "case") ||
                                                ((s == "progn") || ((s == "if") || ((s == "cond") || ((s == "and") || (s == "or")))))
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
    )
}

/// Walk a form headed by a symbol that is not a local binder.
pub fn xat21_walk_form(e: Val, env: Val, cx: Val, acc: Val) -> Val {
    let h = xat21_lc(head(e));
    if (h == "quote") {
        cons(e, acc)
    } else if ((h == "pack-dyn") && (xat21_plen(e) == 3)) {
        xat21_walk_pack(e, env, cx, acc)
    } else if (((h == "let") || (h == "let*") || (h == "par-let")) &&
        (xat21_plen(e) >= 2) &&
        al_truthy(&(xat21_plist_p(head(tail(e)))))) {
        xat21_walk_let(e, env, cx, acc)
    } else if (((h == "mv-let") || (h == "bind")) && (xat21_plen(e) >= 3)) {
        xat21_walk_mv(e, env, cx, acc)
    } else if ((h == "lambda") && (xat21_plen(e) >= 2)) {
        xat21_walk_lambda(e, env, cx, acc)
    } else if (((h == "match") || (h == "recv-match")) && (xat21_plen(e) >= 2)) {
        let rs = xat21_walk(head(tail(e)), env, cx, acc);
        let rc = xat21_walk_clauses(tail(tail(e)), env, cx, tail(rs), None);
        cons(cons(head(e), cons(head(rs), head(rc))), tail(rc))
    } else if ((h == "case") && (xat21_plen(e) >= 2)) {
        let rs = xat21_walk(head(tail(e)), env, cx, acc);
        let rc = xat21_walk_case(tail(tail(e)), env, cx, tail(rs), None);
        cons(cons(head(e), cons(head(rs), head(rc))), tail(rc))
    } else if ((al_at(al_at(cx, 0), 8)).contains_key(h) && pairp(tail(e))) {
        let r = xat21_walk_list(tail(e), env, cx, xat21_acc_factor(acc, vec![al_at(cx, 1), (al_at(al_at(cx, 0), 8)).get(h), xat21_tyof(head(tail(e)), env, cx)]), None);
        cons(cons(head(e), head(r)), tail(r))
    } else {
        let r = xat21_walk_list(tail(e), env, cx, acc, None);
        cons(cons(head(e), head(r)), tail(r))
    }
}

/// Resolve one pack site: its group, kind (`conc` or `tparam`), concrete type key or type variable, or a
/// D1/D2/D5 diagnostic, and rewrite it through the table when the group is generated.
pub fn xat21_walk_pack(e: Val, env: Val, cx: Val, acc: Val) -> Val {
    let st = al_at(cx, 0);
    let rx = xat21_walk(nth(2, e), env, cx, acc);
    let sp = xat21_spec(nth(1, e));
    let gk = xat21_gkey(sp, st);
    let ty = xat21_tyof(nth(2, e), env, cx);
    let site = xat21_site_of(e, sp, gk, ty, cx);
    let g = al_map_get_or(al_at(cx, 3), gk, None);
    let out = (if (g.is_none() || (!((al_at(site, 5)).is_none()))) { vec![head(e), nth(1, e), head(rx)] } else { (if al_eq(al_at(site, 2), sym("tparam")) { vec![al_at(g, 2), head(rx)] } else { {
        let c = al_map_get_or(al_at(g, 1), al_at(site, 3), None);
        if c.is_none() {
            vec![head(e), nth(1, e), head(rx)]
        } else {
            vec![c, head(rx)]
        }
    } }) });
    cons(out, xat21_acc_site(tail(rx), site))
}

/// Site record `(vec group trait kind value ctx error type)`.
pub fn xat21_site_of(e: Val, sp: Val, gk: Val, ty: Val, cx: Val) -> Val {
    let st = al_at(cx, 0);
    let txt = concat("(pack-dyn ", format_sexp(nth(1, e)), " ...)");
    let ctx = al_at(cx, 1);
    let nty = (if (ty.is_none() || vecp(ty)) { ty } else { xat21_norm_ty(ty, st, 16) });
    let tv = (if (nty.is_none() || vecp(nty)) { None } else { xat21_ty_tvar(nty, al_at(cx, 2)) });
    if nty.is_none() {
        vec![gk, al_at(sp, 0), sym("err"), None, ctx, xat21_msg_d1(txt, ctx), None, txt]
    } else if (vecp(nty) && al_eq(al_at(nty, 0), sym("tp")) && (al_at(cx, 2)).contains_key(al_at(nty, 1))) {
        vec![gk, al_at(sp, 0), sym("tparam"), al_at(nty, 1), ctx, None, None, txt]
    } else if vecp(nty) {
        vec![gk, al_at(sp, 0), sym("err"), None, ctx, xat21_msg_d2(txt, ctx, al_at(nty, 1)), None, txt]
    } else if (!tv.is_none()) {
        vec![gk, al_at(sp, 0), sym("err"), None, ctx, xat21_msg_d2(txt, ctx, tv), None, txt]
    } else if (!xat21_ty_bad_dyn(nty).is_none()) {
        vec![
            gk,
            al_at(sp, 0),
            sym("err"),
            None,
            ctx,
            xat21_msg_d5(al_at(sp, 0), xat21_lc(nty), "dyn"),
            None,
            txt
        ]
    } else {
        vec![gk, al_at(sp, 0), sym("conc"), xat21_lc(nty), ctx, None, nty, txt]
    }
}

/// True when a type mentions `(dyn ...)` syntactically (packing a dyn value).
pub fn xat21_ty_bad_dyn(ty: Val) -> Val {
    if (!pairp(ty)) {
        None
    } else if al_truthy(&(xat21_is(head(ty), "dyn"))) {
        true
    } else {
        al_or(xat21_ty_bad_dyn(head(ty)), || xat21_ty_bad_dyn(tail(ty)))
    }
}

/// D1: the packed operand's concrete type is not statically determined.
pub fn xat21_msg_d1(txt: String, ctx: String) -> String {
    concat("Unmodelled dyn pack site: cannot determine the concrete type packed at ", txt, " in ", ctx)
}

/// D2: a type parameter is left unresolved (or the instance set has no match).
pub fn xat21_msg_d2(txt: String, ctx: String, a: String) -> String {
    concat("Unmodelled dyn pack site: ", txt, " in ", ctx, " leaves type parameter ", a, " unresolved within the instance budget")
}

/// D3: a reached `(dyn T)` has an empty closed set.
pub fn xat21_msg_d3(tn: String, ctx: String) -> String {
    concat("Unmodelled dyn value: (dyn ", tn, ") has no pack site in the verified program (needed by ", ctx, ")")
}

/// D4: a packed type's method is impure.
pub fn xat21_msg_d4(tn: String, ty: String, m: String) -> String {
    concat("Unmodelled dyn value: (dyn ", tn, ") packs ", ty, ", whose method ", m, " is impure")
}

/// D5: a packed type contains a dyn, fn or any value.
pub fn xat21_msg_d5(tn: String, ty: String, what: String) -> String {
    concat("Unmodelled dyn value: (dyn ", tn, ") packs ", ty, ", which contains a ", what, " value")
}

/// D6: an exported trait in a partial program.
pub fn xat21_msg_d6(tn: String) -> String {
    concat("Unmodelled dyn value: (dyn ", tn, ") is exported and the verified input is not a whole program, so its pack sites are not closed")
}

/// D7: a precompiled unit may pack the trait.
pub fn xat21_msg_d7(tn: String, u: String) -> String {
    concat("Unmodelled dyn value: (dyn ", tn, ") may be packed by precompiled unit ", u)
}

/// D8: recursion through a dispatcher without a measure on every member.
pub fn xat21_msg_d8(f: String, tn: String) -> String {
    concat("Unmodelled dyn recursion: ", f, " reaches itself through (dyn ", tn, ") with no termination measure")
}

/// D9: case-split budget or instance cap exceeded.
pub fn xat21_msg_d9(tn: String, ctx: String, n: i64) -> String {
    concat("Unmodelled dyn value: (dyn ", tn, ") in ", ctx, " exceeds the closed-world budget (", n.to_string(), " cases)")
}

/// Closed-world budgets: case splits per context (D9) and packed types per trait (instance fixpoint cap).
pub fn xat21_split_cap() -> i64 {
    256
}

pub fn xat21_inst_cap() -> i64 {
    64
}

/// Module information of the pre-flattening program: `(vec exported-traits module-names imports meta-forms)`,
/// exported traits as qualified lowercase `m/t` names.
pub fn xat21_mod_info(forms: Val, ex: Val, mods: Val, imps: Val, metas: Val) -> Val {
    if (!pairp(forms)) {
        vec![ex, mods, imps, metas]
    } else {
        let f = head(forms);
        if (al_truthy(&(xat21_form_p(f, "module"))) &&
            pairp(tail(f)) &&
            al_truthy(&(xat21_name_p(head(tail(f)))))) {
            let r = xat21_mod_info(tail(tail(f)), None, None, imps, metas);
            xat21_mod_info(tail(forms), xat21_app(xat21_mod_exports(xat21_lc(head(tail(f))), tail(tail(f)), xat21_mod_traits(tail(tail(f)), None)), ex), cons(xat21_lc(head(tail(f))), mods), al_at(r, 2), al_at(r, 3))
        } else if (al_truthy(&(xat21_form_p(f, "import"))) &&
            pairp(tail(f)) &&
            al_truthy(&(xat21_name_p(head(tail(f)))))) {
            xat21_mod_info(tail(forms), ex, mods, cons(xat21_lc(head(tail(f))), imps), metas)
        } else if (al_truthy(&(xat21_form_p(f, "__xa_impl_meta"))) ||
            al_truthy(&(xat21_form_p(f, "__xa_impl_meta2")))) {
            xat21_mod_info(tail(forms), ex, mods, imps, cons(f, metas))
        } else {
            xat21_mod_info(tail(forms), ex, mods, imps, metas)
        }
    }
}

/// Lowercased base names of the traits a module body declares.
pub fn xat21_mod_traits(body: Val, acc: Val) -> Val {
    if (!pairp(body)) {
        acc
    } else if (al_truthy(&(xat21_form_p(head(body), "trait"))) && pairp(nth(1, head(body)))) {
        xat21_mod_traits(tail(body), cons(xat21_lc(head(nth(1, head(body)))), acc))
    } else {
        xat21_mod_traits(tail(body), acc)
    }
}

/// Qualified names of the module's traits listed in its `(export ...)` clauses.
pub fn xat21_mod_exports(m: String, body: Val, trs: Val) -> Val {
    if (!pairp(body)) {
        None
    } else if al_truthy(&(xat21_form_p(head(body), "export"))) {
        xat21_app(xat21_exp_hits(m, tail(head(body)), trs, None), xat21_mod_exports(m, tail(body), trs))
    } else {
        xat21_mod_exports(m, tail(body), trs)
    }
}

/// Exported names that are traits of the module.
pub fn xat21_exp_hits(m: String, xs: Val, trs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        acc
    } else if (al_truthy(&(xat21_name_p(head(xs)))) && al_truthy(&(xat21_smem_p(xat21_lc(head(xs)), trs)))) {
        xat21_exp_hits(m, tail(xs), trs, cons(concat(m, "/", xat21_lc(head(xs))), cons(concat(m, "__", xat21_lc(head(xs))), acc)))
    } else {
        xat21_exp_hits(m, tail(xs), trs, acc)
    }
}

/// True when the flattened program defines `main` or `xa-cli-main` (a whole program).
pub fn xat21_whole_p(forms: Val) -> bool {
    if forms.is_none() {
        None
    } else if (pairp(head(forms)) &&
        al_truthy(&(xat21_def_head_p(head(head(forms))))) &&
        pairp(tail(head(forms))) &&
        (al_truthy(&(xat21_is(nth(1, head(forms)), "main"))) ||
            al_truthy(&(xat21_is(nth(1, head(forms)), "xa-cli-main"))))) {
        true
    } else {
        xat21_whole_p(tail(forms))
    }
}

/// Base name of a qualified trait name (`m/t` -> `t`).
pub fn xat21_base(s: String) -> String {
    let i = xat21_last_slash(s, 0, -1);
    if (i < 0) {
        s
    } else {
        (&s[al_wrap((i + 1))..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Unit label of an impl metadata record: its first symbol or string, or `unknown`.
pub fn xat21_meta_unit(f: Val) -> String {
    if (pairp(tail(f)) && stringp(head(tail(f)))) {
        head(tail(f))
    } else if (pairp(tail(f)) && al_truthy(&(xat21_name_p(head(tail(f)))))) {
        xat21_lc(head(tail(f)))
    } else {
        "unknown"
    }
}

/// D7 (impl records): the first metadata record mentioning the trait's name.
pub fn xat21_meta_hit(tn: String, metas: Val) -> Val {
    if metas.is_none() {
        None
    } else if al_truthy(&({
        let ss = xat21_syms(head(metas));
        if ss.contains_key(tn) {
            true
        } else {
            if ss.contains_key(xat21_base(tn)) {
                true
            } else {
                xat21_str_mention_p(vec![head(metas)], xat21_base(tn))
            }
        }
    })) {
        xat21_meta_unit(head(metas))
    } else {
        xat21_meta_hit(tn, tail(metas))
    }
}

/// True when a string literal in a tree mentions a name (impl records may carry names as strings).
pub fn xat21_str_mention_p(stk: Val, nm: String) -> bool {
    if stk.is_none() {
        None
    } else if pairp(head(stk)) {
        xat21_str_mention_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), nm)
    } else if (stringp(head(stk)) && (string_find(string_downcase(head(stk)), nm, 0) >= 0)) {
        true
    } else {
        xat21_str_mention_p(tail(stk), nm)
    }
}

/// First import of a module the input does not define (a precompiled unit), or nil.
pub fn xat21_ext_import(imps: Val, mods: Val) -> Val {
    if imps.is_none() {
        None
    } else if al_truthy(&(xat21_smem_p(head(imps), mods))) {
        xat21_ext_import(tail(imps), mods)
    } else {
        head(imps)
    }
}

/// D6 / D7 for one trait: nil when closed, else the diagnostic.
pub fn xat21_closed_err(tn: String, mi: Val, whole: Val) -> Val {
    let exported = xat21_smem_p(tn, al_at(mi, 0));
    let mh = xat21_meta_hit(tn, al_at(mi, 3));
    if (!mh.is_none()) {
        xat21_msg_d7(tn, mh)
    } else if (al_truthy(&(exported)) && (!al_truthy(&(whole)))) {
        xat21_msg_d6(tn)
    } else if (al_truthy(&(exported)) && (!((xat21_ext_import(al_at(mi, 2), al_at(mi, 1))).is_none()))) {
        xat21_msg_d7(tn, xat21_ext_import(al_at(mi, 2), al_at(mi, 1)))
    } else {
        None
    }
}

/// Occurrences `(vec group trait ctx effects assoc-map)` of every `(dyn spec)` and `(pack-dyn spec ...)` in a tree.
pub fn xat21_occ(stk: Val, ctx: String, st: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else if (!(pairp(head(stk)) && al_truthy(&(xat21_plist_p(head(stk)))))) {
        xat21_occ(tail(stk), ctx, st, acc)
    } else if al_truthy(&(xat21_is(head(head(stk)), "quote"))) {
        xat21_occ(tail(stk), ctx, st, acc)
    } else if ((al_truthy(&(xat21_is(head(head(stk)), "dyn"))) && (xat21_plen(head(stk)) == 2)) ||
        (al_truthy(&(xat21_is(head(head(stk)), "pack-dyn"))) && (xat21_plen(head(stk)) == 3))) {
        let sp = xat21_spec(nth(1, head(stk)));
        xat21_occ(xat21_app(tail(tail(head(stk))), tail(stk)), ctx, st, cons(vec![xat21_gkey(sp, st), al_at(sp, 0), ctx, al_at(sp, 1), al_at(sp, 2)], acc))
    } else {
        xat21_occ(xat21_app(head(stk), tail(stk)), ctx, st, acc)
    }
}

/// True when a parameter list mentions a `dyn` type (a law quantifying over dyn keeps the Wave-T18 message).
pub fn xat21_params_dyn_p(ps: Val) -> bool {
    (!((xat21_occ(vec![ps], "", xat21_empty_st(), None)).is_none()))
}

/// Walk a def-like form `(head name params tail...)`: the tail is walked under the parameter scope.
pub fn xat21_walk_def(f: Val, st: Val, ctx: String, tvs: Val, table: Val, acc: Val) -> Val {
    let cx = vec![st, ctx, tvs, table];
    let penv = xat21_param_env(nth(2, f), HashMap::new(), tvs);
    let rp = xat21_walk_params(nth(2, f), penv, cx, acc, None);
    let r = xat21_walk_list(tail(tail(tail(f))), penv, cx, tail(rp), None);
    cons(cons(head(f), cons(nth(1, f), cons(head(rp), head(r)))), tail(r))
}

/// Walk the defs of an impl body (type variables of a parameterized impl header in scope).
pub fn xat21_walk_impl_items(its: Val, st: Val, ctx: String, tvs: Val, table: Val, acc: Val, out: Val) -> Val {
    if (!pairp(its)) {
        cons(reverse(out), acc)
    } else if (pairp(head(its)) &&
        al_truthy(&(xat21_def_head_p(head(head(its))))) &&
        (xat21_plen(head(its)) >= 3)) {
        let r = xat21_walk_def(head(its), st, ctx, tvs, table, acc);
        xat21_walk_impl_items(tail(its), st, ctx, tvs, table, tail(r), cons(head(r), out))
    } else if (pairp(head(its)) &&
        al_truthy(&(xat21_name_p(head(head(its))))) &&
        pairp(tail(head(its))) &&
        al_truthy(&(xat21_plist_p(head(tail(head(its))))))) {
        let penv = xat21_param_env(head(tail(head(its))), HashMap::new(), tvs);
        let rp = xat21_walk_params(head(tail(head(its))), penv, vec![st, ctx, tvs, table], acc, None);
        let r = xat21_walk_list(tail(tail(head(its))), penv, vec![st, ctx, tvs, table], tail(rp), None);
        xat21_walk_impl_items(tail(its), st, ctx, tvs, table, tail(r), cons(cons(head(head(its)), cons(head(rp), head(r))), out))
    } else {
        xat21_walk_impl_items(tail(its), st, ctx, tvs, table, acc, cons(head(its), out))
    }
}

/// Walk one impl form.
pub fn xat21_walk_impl(f: Val, st: Val, table: Val, acc: Val) -> Val {
    let ir = xat21_parse_impl(f, al_at(st, 0));
    let conc = ((!ir.is_none()) && (!(al_truthy(&(al_at(ir, 6))))));
    let nhead = (if al_truthy(&(conc)) { 2 } else { 3 });
    let tvs = if (ir.is_none() || al_truthy(&(conc))) {
        HashMap::new()
    } else {
        xat21_set_of(xat21_hdr_tvs(nth(1, f), None), HashMap::new())
    };
    let ctx = (if ir.is_none() { "impl" } else { concat("impl ", al_at(ir, 0), " for ", al_at(ir, 2)) });
    let r = xat21_walk_impl_items(xat21_drop(f, nhead), st, ctx, tvs, table, acc, None);
    cons(xat21_app(xat21_take(f, nhead, None), head(r)), tail(r))
}

/// First `n` elements of a list.
pub fn xat21_take(xs: Val, n: i64, acc: Val) -> Val {
    if ((n <= 0) || (!pairp(xs))) {
        reverse(acc)
    } else {
        xat21_take(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))
    }
}

/// List without its first `n` elements.
pub fn xat21_drop(xs: Val, n: i64) -> Val {
    if ((n <= 0) || (!pairp(xs))) {
        xs
    } else {
        xat21_drop(tail(xs), al_wrap((n - 1)))
    }
}

/// Walk the default methods of a trait (its type variable in scope).
pub fn xat21_walk_trait(f: Val, st: Val, table: Val, acc: Val) -> Val {
    let hdr = nth(1, f);
    let tvs = xat21_set_of(vec![xat21_lc(head(tail(hdr)))], HashMap::new());
    let r = xat21_walk_impl_items(tail(tail(f)), st, concat("trait ", xat21_lc(head(hdr))), tvs, table, acc, None);
    cons(cons(head(f), cons(hdr, head(r))), tail(r))
}

/// Walk one top-level form: `(vec new-form acc skipped-p occurrences)`. Unreached effect-only defs are kept as
/// written (Wave-T18 scrubs them later) but their pack sites still join the closed set; a law over a dyn
/// parameter is kept so the Wave-T18 message reports it.
pub fn xat21_walk_top(f: Val, st: Val, reach: Val, table: Val, acc: Val) -> Val {
    if (!(pairp(f) && al_truthy(&(xat21_plist_p(f))) && al_truthy(&(xat21_name_p(head(f)))))) {
        vec![f, acc, None, None]
    } else if (al_truthy(&(xat21_def_head_p(head(f)))) && (xat21_plen(f) >= 3)) {
        let nm = (if pairp(nth(1, f)) { head(nth(1, f)) } else { nth(1, f) });
        let lc = xat21_lc(nm);
        let tvs = if pairp(nth(1, f)) {
            xat21_set_of(xat21_hdr_tvs(tail(nth(1, f)), None), HashMap::new())
        } else {
            HashMap::new()
        };
        let r = xat21_walk_def(f, st, concat("defun ", lc), tvs, table, acc);
        let reached = (reach.is_none() || reach.contains_key(lc));
        if al_truthy(&(reached)) {
            vec![head(r), tail(r), None, xat21_occ(vec![f], concat("defun ", lc), st, None)]
        } else {
            vec![f, vec![al_at(tail(r), 0), al_at(acc, 1)], true, None]
        }
    } else if al_truthy(&(xat21_is(head(f), "impl"))) {
        let r = xat21_walk_impl(f, st, table, acc);
        let ir = xat21_parse_impl(f, al_at(st, 0));
        let ctx = (if ir.is_none() { "impl" } else { concat("impl ", al_at(ir, 0), " for ", al_at(ir, 2)) });
        vec![head(r), tail(r), None, xat21_occ(vec![f], ctx, st, None)]
    } else if (al_truthy(&(xat21_is(head(f), "trait"))) && pairp(nth(1, f)) && pairp(tail(nth(1, f)))) {
        let r = xat21_walk_trait(f, st, table, acc);
        vec![
            head(r),
            tail(r),
            None,
            xat21_occ(vec![f], concat("trait ", xat21_lc(head(nth(1, f)))), st, None)
        ]
    } else if ((al_truthy(&(xat21_is(head(f), "law"))) ||
            al_truthy(&(xat21_is(head(f), "bidi-law"))) ||
            al_truthy(&(xat21_is(head(f), "verify-theorem")))) &&
        (xat21_plen(f) >= 3)) {
        if al_truthy(&(xat21_params_dyn_p(nth(2, f)))) {
            vec![f, acc, true, None]
        } else {
            let r = xat21_walk_def(f, st, concat("law ", xat21_lc(nth(1, f))), HashMap::new(), table, acc);
            vec![head(r), tail(r), None, xat21_occ(vec![f], concat("law ", xat21_lc(nth(1, f))), st, None)]
        }
    } else if (al_truthy(&(xat21_is(head(f), "struct"))) ||
        al_truthy(&(xat21_is(head(f), "defstruct"))) ||
        al_truthy(&(xat21_is(head(f), "data"))) ||
        al_truthy(&(xat21_is(head(f), "type")))) {
        let ctx = concat("type ", xat21_lc((if pairp(nth(1, f)) { head(nth(1, f)) } else { nth(1, f) })));
        let r = xat21_walk_list(tail(f), HashMap::new(), vec![st, ctx, HashMap::new(), table], acc, None);
        vec![cons(head(f), head(r)), tail(r), None, xat21_occ(vec![f], ctx, st, None)]
    } else {
        let r = xat21_walk(f, HashMap::new(), vec![st, "top-level", HashMap::new(), table], acc);
        vec![head(r), tail(r), None, xat21_occ(vec![f], "top-level", st, None)]
    }
}

/// Walk every form: `(vec new-forms acc skipped-flags occurrences)` in source order.
pub fn xat21_walk_all(forms: Val, st: Val, reach: Val, table: Val, acc: Val, out: Val, skips: Val, occs: Val) -> Val {
    if forms.is_none() {
        vec![reverse(out), acc, reverse(skips), occs]
    } else {
        let r = xat21_walk_top(head(forms), st, reach, table, acc);
        xat21_walk_all(tail(forms), st, reach, table, al_at(r, 1), cons(al_at(r, 0), out), cons(al_at(r, 2), skips), xat21_app(reverse(al_at(r, 3)), occs))
    }
}

/// Replace every `(dyn spec)` outside quoted data by its generated ADT name (groups absent from the table stay).
pub fn xat21_rw_dyn(e: Val, st: Val, table: Val) -> Val {
    if (!pairp(e)) {
        e
    } else if (!al_truthy(&(xat21_plist_p(e)))) {
        e
    } else if al_truthy(&(xat21_is(head(e), "quote"))) {
        e
    } else if (al_truthy(&(xat21_is(head(e), "dyn"))) && (xat21_plen(e) == 2)) {
        let g = al_map_get_or(table, xat21_gkey(xat21_spec(nth(1, e)), st), None);
        if g.is_none() {
            e
        } else {
            al_at(g, 0)
        }
    } else {
        xat21_rw_dyn_list(e, st, table, None)
    }
}

/// `xat21-rw-dyn` over a list.
pub fn xat21_rw_dyn_list(xs: Val, st: Val, table: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xat21_rw_dyn_list(tail(xs), st, table, cons(xat21_rw_dyn(head(xs), st, table), acc))
    }
}

/// Groups of reached occurrences: group key -> `(vec trait first-ctx effect-lists assoc-map)`.
pub fn xat21_groups(occs: Val, acc: Val) -> Val {
    if occs.is_none() {
        acc
    } else {
        let o = head(occs);
        let g = al_map_get_or(acc, al_at(o, 0), None);
        xat21_groups(tail(occs), map_put(acc, al_at(o, 0), if g.is_none() {
            vec![al_at(o, 1), al_at(o, 2), vec![al_at(o, 3)], al_at(o, 4)]
        } else {
            vec![al_at(g, 0), al_at(g, 1), cons(al_at(o, 3), al_at(g, 2)), al_at(g, 3)]
        }))
    }
}

/// Concrete impls of a trait (`pimpl` false), in source order.
pub fn xat21_impls_of(tn: String, irs: Val, acc: Val) -> Val {
    if irs.is_none() {
        reverse(acc)
    } else if ((al_at(head(irs), 0) == tn) && (!(al_truthy(&(al_at(head(irs), 6)))))) {
        xat21_impls_of(tn, tail(irs), cons(head(irs), acc))
    } else {
        xat21_impls_of(tn, tail(irs), acc)
    }
}

/// True when a trait has a parameterized impl.
pub fn xat21_has_pimpl_p(tn: String, irs: Val) -> bool {
    if irs.is_none() {
        None
    } else if ((al_at(head(irs), 0) == tn) && al_truthy(&(al_at(head(irs), 6)))) {
        true
    } else {
        xat21_has_pimpl_p(tn, tail(irs))
    }
}

/// One-way match of a parameterized impl type pattern against a concrete type: a substitution map or nil.
pub fn xat21_pat_match(pat: Val, ty: Val, tvs: Val, sm: Val) -> Val {
    if sm.is_none() {
        None
    } else if (al_truthy(&(xat21_name_p(pat))) && tvs.contains_key(xat21_lc(pat))) {
        let b = al_map_get_or(sm, xat21_lc(pat), None);
        if b.is_none() {
            map_put(sm, xat21_lc(pat), ty)
        } else if (xat21_lc(b) == xat21_lc(ty)) {
            sm
        } else {
            None
        }
    } else if (pairp(pat) && pairp(ty)) {
        xat21_pat_match(tail(pat), tail(ty), tvs, xat21_pat_match(head(pat), head(ty), tvs, sm))
    } else if (pat.is_none() && ty.is_none()) {
        sm
    } else if (al_truthy(&(xat21_name_p(pat))) &&
        al_truthy(&(xat21_name_p(ty))) &&
        (xat21_lc(pat) == xat21_lc(ty))) {
        sm
    } else {
        None
    }
}

/// Impl serving trait `tn` at concrete type `ty` (key `ck`): an exact concrete impl, else a matching
/// parameterized impl (its instance), else nil.
pub fn xat21_find_impl(tn: String, ck: String, ty: Val, st: Val, irs: Val) -> Val {
    if irs.is_none() {
        None
    } else if (!(al_at(head(irs), 0) == tn)) {
        xat21_find_impl(tn, ck, ty, st, tail(irs))
    } else if ((!(al_truthy(&(al_at(head(irs), 6))))) && (xat21_ty_key(al_at(head(irs), 1), st) == ck)) {
        head(irs)
    } else if (al_truthy(&(al_at(head(irs), 6))) &&
        (!((xat21_pat_match(al_at(head(irs), 1), ty, xat21_set_of(xat21_hdr_tvs(nth(1, al_at(head(irs), 7)), None), HashMap::new()), map_put(HashMap::new(), "", true))).is_none()))) {
        head(irs)
    } else {
        xat21_find_impl(tn, ck, ty, st, tail(irs))
    }
}

/// Associated-type filter (O-M2): drop an impl only when one of its bindings provably differs from the group's.
pub fn xat21_assoc_ok_p(ks: Val, am: Val, ir: Val, st: Val) -> bool {
    if ks.is_none() {
        true
    } else if al_truthy(&(al_at(ir, 6))) {
        true
    } else if (!((al_at(ir, 4)).contains_key(head(ks)))) {
        xat21_assoc_ok_p(tail(ks), am, ir, st)
    } else if ((!(xat21_ty_key((al_at(ir, 4)).get(head(ks)), st) == xat21_ty_key(am.get(head(ks)), st))) &&
        al_truthy(&(xat21_ground_p(xat21_norm_ty((al_at(ir, 4)).get(head(ks)), st, 16), st))) &&
        al_truthy(&(xat21_ground_p(xat21_norm_ty(am.get(head(ks)), st, 16), st)))) {
        None
    } else {
        xat21_assoc_ok_p(tail(ks), am, ir, st)
    }
}

/// True when a normalized type mentions only builtin scalar names, container heads and declared struct / data names,
/// so two such types with different keys are provably different (no alias, type variable or unknown name left).
pub fn xat21_ground_p(ty: Val, st: Val) -> bool {
    if ty.is_none() {
        true
    } else if al_truthy(&(integerp(ty))) {
        true
    } else if al_truthy(&(xat21_name_p(ty))) {
        let s = xat21_lc(ty);
        if (s == "i64") {
            true
        } else {
            if (s == "int") {
                true
            } else {
                if (s == "str") {
                    true
                } else {
                    if (s == "bool") {
                        true
                    } else {
                        if (s == "sym") {
                            true
                        } else {
                            if (s == "f64") {
                                true
                            } else {
                                if (s == "num") {
                                    true
                                } else {
                                    if (s == "any") {
                                        true
                                    } else {
                                        al_or(
                                            xat21_type_head_p(ty),
                                            || (
                                                (al_at(st, 2)).contains_key(s) ||
                                                ((al_at(st, 3)).contains_key(s) || (al_at(st, 9)).contains_key(s))
                                            )
                                        )
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    } else if pairp(ty) {
        (if al_truthy(&(xat21_ground_p(head(ty), st))) { xat21_ground_p(tail(ty), st) } else { None })
    } else {
        None
    }
}

/// True when effect parameter `e` of a trait is covariant: it occurs in no method parameter or return type.
pub fn xat21_covariant_p(e: String, tr: Val) -> bool {
    xat21_cov_loop(e, al_at(tr, 4))
}

/// Covariance scan over method records.
pub fn xat21_cov_loop(e: String, ms: Val) -> bool {
    if ms.is_none() {
        true
    } else if al_truthy(&({
        let ss = xat21_syms(vec![al_at(head(ms), 1), al_at(head(ms), 2)]);
        ss.contains_key(e)
    })) {
        None
    } else {
        xat21_cov_loop(e, tail(ms))
    }
}

/// Effect-variance filter (Wave-T18 rule B10), applied only where it is provable: an impl with a concrete non-pure
/// effect argument at a covariant parameter can never be packed into a `dyn` type whose argument there is `!pure`.
/// Every other combination (effect variables, the `!fs` lattice, nested lists) keeps the impl (a larger closed set).
pub fn xat21_variance_ok_p(ps: Val, ia: Val, oa: Val, tr: Val, ir: Val) -> bool {
    if ps.is_none() {
        true
    } else if (al_truthy(&(xat21_covariant_p(head(ps), tr))) &&
        (!(al_truthy(&(al_at(ir, 6))))) &&
        al_truthy(&(xat21_provably_pure_p((if pairp(oa) { head(oa) } else { None })))) &&
        al_truthy(&(xat21_concrete_effect_p((if pairp(ia) { head(ia) } else { None }))))) {
        None
    } else {
        xat21_variance_ok_p(tail(ps), (if pairp(ia) { tail(ia) } else { None }), (if pairp(oa) { tail(oa) } else { None }), tr, ir)
    }
}

/// True when some occurrence of the group admits the impl by variance.
pub fn xat21_any_occ_ok_p(effls: Val, tr: Val, ir: Val) -> bool {
    if effls.is_none() {
        None
    } else if al_truthy(&(xat21_variance_ok_p(al_at(tr, 2), al_at(ir, 3), head(effls), tr, ir))) {
        true
    } else {
        xat21_any_occ_ok_p(tail(effls), tr, ir)
    }
}

/// Add a variant `(vec type-key type impl)` unless already present.
pub fn xat21_add_variant(vs: Val, ck: Val, ty: Val, ir: Val) -> Val {
    if al_truthy(&(xat21_has_variant_p(vs, ck))) {
        vs
    } else {
        cons(vec![ck, ty, ir], vs)
    }
}

/// True when a variant list holds a type key.
pub fn xat21_has_variant_p(vs: Val, ck: String) -> bool {
    if vs.is_none() {
        None
    } else if (al_at(head(vs), 0) == ck) {
        true
    } else {
        xat21_has_variant_p(tail(vs), ck)
    }
}

/// Variants of a group from the concrete and type-parameter sites of its trait:
/// `(cons t (cons variants tparam-p))` or `(cons nil err)` (site diagnostics D1/D2/D5 first).
pub fn xat21_variants_of(sites: Val, tn: Val, g: Val, st: Val, vs: Val, tp: Val) -> Val {
    if sites.is_none() {
        cons(true, cons(reverse(vs), tp))
    } else {
        let s = head(sites);
        let tr = (al_at(st, 0)).get(tn);
        if (!(al_at(s, 1) == tn)) {
            xat21_variants_of(tail(sites), tn, g, st, vs, tp)
        } else if (!((al_at(s, 5)).is_none())) {
            cons(None, al_at(s, 5))
        } else if al_eq(al_at(s, 2), sym("tparam")) {
            if al_truthy(&(xat21_has_pimpl_p(tn, al_at(st, 1)))) {
                cons(None, xat21_msg_d2(al_at(s, 7), al_at(s, 4), al_at(s, 3)))
            } else {
                xat21_variants_of(tail(sites), tn, g, st, xat21_add_impls(xat21_impls_of(tn, al_at(st, 1), None), g, tr, st, vs), true)
            }
        } else {
            let ir = xat21_find_impl(tn, al_at(s, 3), al_at(s, 6), st, al_at(st, 1));
            if ir.is_none() {
                cons(None, xat21_msg_d2(al_at(s, 7), al_at(s, 4), al_at(s, 3)))
            } else if (al_truthy(&(xat21_assoc_ok_p(map_keys(al_at(g, 3)), al_at(g, 3), ir, st))) &&
                al_truthy(&(xat21_any_occ_ok_p(al_at(g, 2), tr, ir)))) {
                xat21_variants_of(tail(sites), tn, g, st, xat21_add_variant(vs, al_at(s, 3), al_at(s, 6), ir), tp)
            } else {
                xat21_variants_of(tail(sites), tn, g, st, vs, tp)
            }
        }
    }
}

/// Add every concrete impl of the trait that passes the filters (a pack at a type parameter, O-H2).
pub fn xat21_add_impls(irs: Val, g: Val, tr: Val, st: Val, vs: Val) -> Val {
    if irs.is_none() {
        vs
    } else if (al_truthy(&(xat21_assoc_ok_p(map_keys(al_at(g, 3)), al_at(g, 3), head(irs), st))) &&
        al_truthy(&(xat21_any_occ_ok_p(al_at(g, 2), tr, head(irs))))) {
        xat21_add_impls(tail(irs), g, tr, st, xat21_add_variant(vs, xat21_ty_key(al_at(head(irs), 1), st), al_at(head(irs), 1), head(irs)))
    } else {
        xat21_add_impls(tail(irs), g, tr, st, vs)
    }
}

/// Name of the first impure method of an impl (for D4), falling back to the trait's first method.
pub fn xat21_impure_method(ir: Val, tr: Val) -> String {
    let d = xat21_first_eff_def(al_at(ir, 5));
    if (!d.is_none()) {
        xat21_lc(d)
    } else if pairp(al_at(tr, 4)) {
        xat21_lc(al_at(head(al_at(tr, 4)), 0))
    } else {
        "?"
    }
}

/// Name of the first impl def declaring a non-pure effect clause, or nil.
pub fn xat21_first_eff_def(ds: Val) -> Val {
    if ds.is_none() {
        None
    } else if (!(al_truthy(&(xat21_pure_clause_p(al_at(xat21_split_def(head(ds)), 3)))))) {
        al_at(xat21_split_def(head(ds)), 0)
    } else {
        xat21_first_eff_def(tail(ds))
    }
}

/// D4 / D5 over the variants of one group: nil when every variant is pure and dyn/fn/any-free.
pub fn xat21_variant_err(tn: String, vs: Val, st: Val) -> Val {
    if vs.is_none() {
        None
    } else if al_truthy(&(al_at(al_at(head(vs), 2), 8))) {
        xat21_msg_d4(tn, al_at(head(vs), 0), xat21_impure_method(al_at(head(vs), 2), (al_at(st, 0)).get(tn)))
    } else if (!((xat21_ty_bad(al_at(head(vs), 1), st, HashMap::new(), 24)).is_none())) {
        xat21_msg_d5(tn, al_at(head(vs), 0), xat21_ty_bad(al_at(head(vs), 1), st, HashMap::new(), 24))
    } else {
        xat21_variant_err(tn, tail(vs), st)
    }
}

/// Check one group: `(cons t (cons variants tparam-p))` or `(cons nil diagnostic)`, in rule order
/// site diagnostics, D6/D7, D3, D9 (instance cap), D4, D5.
pub fn xat21_check_group(g: Val, sites: Val, st: Val, mi: Val, whole: Val) -> Val {
    let tn = al_at(g, 0);
    if (!((al_at(st, 0)).contains_key(tn))) {
        cons(None, xat21_msg_d3(tn, al_at(g, 1)))
    } else {
        xat21_let_ok((vr(xat21_variants_of(reverse(sites), tn, g, st, None, None)))(), {
            let vs = head(vr);
            let ce = xat21_closed_err(tn, mi, whole);
            if (!ce.is_none()) {
                cons(None, ce)
            } else if vs.is_none() {
                cons(None, xat21_msg_d3(tn, al_at(g, 1)))
            } else if (xat21_plen(vs) > xat21_inst_cap()) {
                cons(None, xat21_msg_d9(tn, al_at(g, 1), xat21_plen(vs)))
            } else if (!((xat21_variant_err(tn, vs, st)).is_none())) {
                cons(None, xat21_variant_err(tn, vs, st))
            } else {
                cons(true, vr)
            }
        })
    }
}

/// Data type name of a group: `__xa_dyn_<trait>` plus `_<assoc-key>` when associated types are bound, each part
/// module-qualified and z-encoded (z-encoding never emits `_`, so the separator keeps the name injective).
pub fn xat21_dname(gk: String) -> String {
    concat("__xa_dyn_", xat21_gpart(gk))
}

/// Encoded group part `<trait>` or `<trait>_<assoc-key>`.
pub fn xat21_gpart(gk: String) -> String {
    let i = string_find(gk, "|", 0);
    let tn = if (i < 0) {
        gk
    } else {
        (&gk[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    };
    let ak = if (i < 0) {
        ""
    } else {
        (&gk[al_wrap((i + 1))..gk.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    };
    if (ak.len() == 0) {
        xat21_zenc(tn)
    } else {
        concat(xat21_zenc(tn), "_", xat21_zenc(ak))
    }
}

/// Variant constructor of one packed type in a group.
pub fn xat21_cname(gk: String, ck: String) -> Symbol {
    string_to_symbol(concat("__xa_dync_", xat21_gpart(gk), "__", xat21_zenc(ck)))
}

/// Receiver wrapper name for one (group, packed type, trait, method).
pub fn xat21_wname(gk: String, ck: String, tn: String, m: String) -> Symbol {
    string_to_symbol(concat("__xa_dynw_", xat21_gpart(gk), "__", xat21_zenc(ck), "__", xat21_zenc(tn), "__", xat21_zenc(m)))
}

/// Constructor table `type-key -> ctor` of a variant list.
pub fn xat21_ctor_map(gk: String, vs: Val, acc: Val) -> Val {
    if vs.is_none() {
        acc
    } else {
        xat21_ctor_map(gk, tail(vs), map_put(acc, al_at(head(vs), 0), xat21_cname(gk, al_at(head(vs), 0))))
    }
}

/// `(data D (ctor (__xa_self C)) ...)`.
pub fn xat21_gen_data(gk: String, vs: Val) -> Val {
    cons(sym("data"), cons(string_to_symbol(xat21_dname(gk)), xat21_gen_vars(gk, vs, None)))
}

/// Variant specs of the generated data type.
pub fn xat21_gen_vars(gk: String, vs: Val, acc: Val) -> Val {
    if vs.is_none() {
        reverse(acc)
    } else {
        xat21_gen_vars(gk, tail(vs), cons(vec![xat21_cname(gk, al_at(head(vs), 0)), vec![sym("__xa_self"), al_at(head(vs), 1)]], acc))
    }
}

/// Substitute associated types in a method type: a bare `A` or `(A tv)` becomes its binding.
pub fn xat21_assoc_subst(ty: Val, am: Val) -> Val {
    if (al_truthy(&(xat21_name_p(ty))) && am.contains_key(xat21_lc(ty))) {
        am.get(xat21_lc(ty))
    } else if (pairp(ty) &&
        (xat21_plen(ty) == 2) &&
        al_truthy(&(xat21_name_p(head(ty)))) &&
        am.contains_key(xat21_lc(head(ty))) &&
        al_truthy(&(xat21_name_p(head(tail(ty)))))) {
        am.get(xat21_lc(head(ty)))
    } else if pairp(ty) {
        cons(xat21_assoc_subst(head(ty), am), xat21_assoc_subst(tail(ty), am))
    } else {
        ty
    }
}

/// Parameter list with the receiver retyped to `rty` and the rest assoc-substituted.
pub fn xat21_sub_params(ps: Val, rty: Val, am: Val, first: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        let p = head(ps);
        let pr = xat21_param(p);
        xat21_sub_params(tail(ps), rty, am, None, cons(
            (if al_truthy(&(first)) { vec![head(pr), rty] } else { (if pairp(p) { cons(head(p), xat21_assoc_subst(tail(p), am)) } else { p }) }),
            acc
        ))
    }
}

/// Argument names of a parameter list.
pub fn xat21_arg_names(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        xat21_arg_names(tail(ps), cons(head(xat21_param(head(ps))), acc))
    }
}

/// Merge two assoc maps, the first winning.
pub fn xat21_am_merge(a: Val, b: Val) -> Val {
    xat21_am_merge_loop(map_keys(a), a, b)
}

pub fn xat21_am_merge_loop(ks: Val, a: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xat21_am_merge_loop(tail(ks), a, map_put(acc, head(ks), a.get(head(ks))))
    }
}

/// Assoc bindings a packed type supplies for trait `u`, merged over the group's.
pub fn xat21_var_am(v: Val, u: String, gam: Val, st: Val) -> Val {
    let ir = xat21_find_impl(u, al_at(v, 0), al_at(v, 1), st, al_at(st, 1));
    xat21_am_merge((if ir.is_none() { HashMap::new() } else { al_at(ir, 4) }), gam)
}

/// `(def name params [-> R] [contracts] body)`.
pub fn xat21_mk_def(nm: Val, ps: Val, ret: Val, cs: Val, body: Val) -> Val {
    cons(
        sym("def"),
        cons(
            nm,
            cons(
                ps,
                xat21_app((if ret.is_none() { None } else { vec![sym("->"), ret] }), xat21_app(cs, vec![body]))
            )
        )
    )
}

/// Receiver wrappers of one method across a group's variants.
pub fn xat21_gen_wrappers(gk: String, vs: Val, u: String, mr: Val, gam: Val, st: Val, acc: Val) -> Val {
    if vs.is_none() {
        acc
    } else {
        let v = head(vs);
        let am = xat21_var_am(v, u, gam, st);
        let ps = xat21_sub_params(al_at(mr, 1), al_at(v, 1), am, true, None);
        let w = xat21_mk_def(xat21_wname(gk, al_at(v, 0), u, xat21_lc(al_at(mr, 0))), ps, xat21_assoc_subst(al_at(mr, 2), am), xat21_req_ens(al_at(mr, 4), None), cons(al_at(mr, 0), xat21_arg_names(ps, None)));
        xat21_gen_wrappers(gk, tail(vs), u, mr, gam, st, cons(w, acc))
    }
}

/// Match clauses of a dispatcher: one arm per variant calling its wrapper on the receiver.
pub fn xat21_gen_arms(gk: String, vs: Val, u: String, mr: Val, rest: Val, acc: Val) -> Val {
    if vs.is_none() {
        reverse(acc)
    } else {
        let v = head(vs);
        xat21_gen_arms(gk, tail(vs), u, mr, rest, cons(
            vec![
                vec![xat21_cname(gk, al_at(v, 0)), sym("__xa_r")],
                cons(xat21_wname(gk, al_at(v, 0), u, xat21_lc(al_at(mr, 0))), cons(sym("__xa_r"), rest))
            ],
            acc
        ))
    }
}

/// Dispatcher def of one method: a total `match` over the closed set.
pub fn xat21_gen_dispatch(gk: String, vs: Val, u: String, mr: Val, gam: Val, dsym: Val) -> Val {
    let ps = xat21_sub_params(al_at(mr, 1), dsym, gam, true, None);
    let names = xat21_arg_names(ps, None);
    xat21_mk_def(al_at(mr, 0), ps, xat21_assoc_subst(al_at(mr, 2), gam), None, cons(sym("match"), cons(head(names), xat21_gen_arms(gk, vs, u, mr, tail(names), None))))
}

/// `(:type A T)` items an impl of trait `u` for the data type carries.
pub fn xat21_gen_assoc_items(as_: Val, gam: Val, vs: Val, u: Val, st: Val, acc: Val) -> Val {
    if as_.is_none() {
        reverse(acc)
    } else {
        let b = (if gam.contains_key(head(as_)) { gam.get(head(as_)) } else { (if vs.is_none() { None } else { al_map_get_or(xat21_var_am(head(vs), u, HashMap::new(), st), head(as_), None) }) });
        xat21_gen_assoc_items(tail(as_), gam, vs, u, st, (if b.is_none() { acc } else { cons(vec![sym(":type"), string_to_symbol(head(as_)), b], acc) }))
    }
}

/// Dispatchers and wrappers for every method of one trait of the closure: `(cons impl-form wrappers)`.
pub fn xat21_gen_trait_impl(gk: String, vs: Val, u: String, gam: Val, dsym: Val, pk: Val, st: Val) -> Val {
    let tr = (al_at(st, 0)).get(u);
    let ms = al_at(tr, 4);
    let ws = xat21_gen_all_wrappers(gk, vs, u, ms, gam, st, None);
    let ds = xat21_gen_all_dispatch(gk, vs, u, ms, gam, dsym, None);
    let pkd = if pk.is_none() {
        None
    } else {
        vec![xat21_mk_def(pk, vec![vec![sym("__xa_v"), dsym]], dsym, None, sym("__xa_v"))]
    };
    let its = xat21_app(xat21_gen_assoc_items(al_at(tr, 5), gam, vs, u, st, None), xat21_app(ds, pkd));
    cons(cons(sym("impl"), cons(vec![al_at(tr, 0), dsym], its)), ws)
}

/// Wrappers of every method.
pub fn xat21_gen_all_wrappers(gk: String, vs: Val, u: String, ms: Val, gam: Val, st: Val, acc: Val) -> Val {
    if ms.is_none() {
        acc
    } else {
        xat21_gen_all_wrappers(gk, vs, u, tail(ms), gam, st, xat21_gen_wrappers(gk, vs, u, head(ms), gam, st, acc))
    }
}

/// Dispatchers of every method.
pub fn xat21_gen_all_dispatch(gk: String, vs: Val, u: String, ms: Val, gam: Val, dsym: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else {
        xat21_gen_all_dispatch(gk, vs, u, tail(ms), gam, dsym, cons(xat21_gen_dispatch(gk, vs, u, head(ms), gam, dsym), acc))
    }
}

/// Generated forms of one group: `(vec data-form impls wrappers)`; the packer goes on the group trait's impl.
pub fn xat21_gen_group(gk: String, g: Val, vs: Val, pk: Val, st: Val) -> Val {
    let dsym = string_to_symbol(xat21_dname(gk));
    xat21_gen_closure(gk, vs, xat21_closure(vec![al_at(g, 0)], st, None), al_at(g, 3), dsym, pk, al_at(g, 0), st, vec![xat21_gen_data(gk, vs), None, None])
}

/// Walk the supertrait closure generating one impl per trait.
pub fn xat21_gen_closure(gk: String, vs: Val, tls: Val, gam: Val, dsym: Val, pk: Val, tn: String, st: Val, acc: Val) -> Val {
    if tls.is_none() {
        acc
    } else {
        let r = xat21_gen_trait_impl(gk, vs, head(tls), gam, dsym, (if (head(tls) == tn) { pk } else { None }), st);
        xat21_gen_closure(gk, vs, tail(tls), gam, dsym, pk, tn, st, vec![al_at(acc, 0), cons(head(r), al_at(acc, 1)), xat21_app(tail(r), al_at(acc, 2))])
    }
}

/// True when a trait has a type-parameter pack site.
pub fn xat21_tparam_site_p(tn: String, sites: Val) -> Val {
    if sites.is_none() {
        None
    } else if ((al_at(head(sites), 1) == tn) && al_eq(al_at(head(sites), 2), sym("tparam"))) {
        head(sites)
    } else {
        xat21_tparam_site_p(tn, tail(sites))
    }
}

/// Concrete impl of the trait missing from the variants (a type-parameter pack must cover every impl), or nil.
pub fn xat21_uncovered_impl(irs: Val, vs: Val, st: Val) -> Val {
    if irs.is_none() {
        None
    } else if al_truthy(&(xat21_has_variant_p(vs, xat21_ty_key(al_at(head(irs), 1), st)))) {
        xat21_uncovered_impl(tail(irs), vs, st)
    } else {
        head(irs)
    }
}

/// Build the rewrite table over all groups: `(cons t (vec table gens pk-map))` or the first diagnostic.
/// table: group key -> `(vec data-sym ctor-map packer size closure)`; pk-map: trait -> `(vec packer data-sym ctor-map)`.
pub fn xat21_build_table(gks: Val, groups: Val, sites: Val, st: Val, mi: Val, whole: Val, used: Val, table: Val, gens: Val, pkm: Val) -> Val {
    if gks.is_none() {
        cons(true, vec![table, reverse(gens), pkm])
    } else {
        let gk = head(gks);
        let g = groups.get(gk);
        let tn = al_at(g, 0);
        xat21_let_ok((vr(xat21_check_group(g, sites, st, mi, whole)))(), {
            let vs = head(vr);
            let tps = xat21_tparam_site_p(tn, sites);
            let unc = if tps.is_none() {
                None
            } else {
                xat21_uncovered_impl(xat21_impls_of(tn, al_at(st, 1), None), vs, st)
            };
            let pk = if tps.is_none() {
                None
            } else {
                string_to_symbol(xat21_fresh(concat("xadynpack-", xat21_zenc(tn), "-"), used, 0))
            };
            let cm = xat21_ctor_map(gk, vs, HashMap::new());
            let dsym = string_to_symbol(xat21_dname(gk));
            if (!unc.is_none()) {
                cons(None, xat21_msg_d2(al_at(tps, 7), al_at(tps, 4), al_at(tps, 3)))
            } else if ((!tps.is_none()) && pkm.contains_key(tn)) {
                cons(None, xat21_msg_d2(al_at(tps, 7), al_at(tps, 4), al_at(tps, 3)))
            } else {
                xat21_build_table(tail(gks), groups, sites, st, mi, whole, (if pk.is_none() { used } else { map_put(used, pk.to_string(), true) }), map_put(table, gk, vec![dsym, cm, pk, xat21_plen(vs), xat21_closure(vec![tn], st, None)]), cons(xat21_gen_group(gk, g, vs, pk, st), gens), (if pk.is_none() { pkm } else { map_put(pkm, tn, vec![pk, dsym, cm]) }))
            }
        })
    }
}

/// Add the packer signature to a trait form and packer defs to its concrete impls.
pub fn xat21_wire_pk(f: Val, st: Val, pkm: Val) -> Val {
    if (al_truthy(&(xat21_form_p(f, "trait"))) &&
        pairp(nth(1, f)) &&
        pkm.contains_key(xat21_lc(head(nth(1, f))))) {
        let p = pkm.get(xat21_lc(head(nth(1, f))));
        xat21_app(f, vec![vec![al_at(p, 0), vec![vec![sym("__xa_v"), head(tail(nth(1, f)))]], sym("->"), al_at(p, 1)]])
    } else if al_truthy(&(xat21_form_p(f, "impl"))) {
        let ir = xat21_parse_impl(f, al_at(st, 0));
        if (ir.is_none() || al_truthy(&(al_at(ir, 6))) || (!(pkm.contains_key(al_at(ir, 0))))) {
            f
        } else {
            let p = pkm.get(al_at(ir, 0));
            let c = al_map_get_or(al_at(p, 2), xat21_ty_key(al_at(ir, 1), st), None);
            xat21_app(f, vec![xat21_mk_def(al_at(p, 0), vec![vec![sym("__xa_v"), al_at(ir, 1)]], al_at(p, 1), None, vec![c, sym("__xa_v")])])
        }
    } else {
        f
    }
}

/// Rewrite pass output: dyn types replaced and packers wired, skipped forms untouched.
pub fn xat21_finish_forms(fs: Val, skips: Val, st: Val, table: Val, pkm: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else {
        xat21_finish_forms(tail(fs), tail(skips), st, table, pkm, cons(
            if al_truthy(&(head(skips))) {
                head(fs)
            } else {
                xat21_wire_pk(xat21_rw_dyn(head(fs), st, table), st, pkm)
            },
            acc
        ))
    }
}

/// Call-graph node index of a program: `(cons nodes targets)`. nodes: label -> `(vec body user-p decreases-p)`;
/// targets: symbol -> labels it may call (a trait method name reaches every impl and default of that method).
pub fn xat21_cg_index(forms: Val, st: Val, nodes: Val, tg: Val) -> Val {
    if forms.is_none() {
        cons(nodes, tg)
    } else {
        let f = head(forms);
        if (pairp(f) &&
            al_truthy(&(xat21_def_head_p(head(f)))) &&
            (xat21_plen(f) >= 3) &&
            al_truthy(&(xat21_name_p((if pairp(nth(1, f)) { head(nth(1, f)) } else { nth(1, f) }))))) {
            let sd = xat21_split_def(f);
            let lc = xat21_lc(al_at(sd, 0));
            let lb = concat("def:", lc);
            xat21_cg_index(tail(forms), st, map_put(nodes, lb, vec![
                al_at(sd, 4),
                (!(al_truthy(&(string_eq_at(lc, 0, "__xa_dyn"))))),
                xat21_has_decreases_p(xat21_contracts(al_at(sd, 4), None))
            ]), map_put(tg, lc, vec![lb]))
        } else if al_truthy(&(xat21_form_p(f, "impl"))) {
            let ir = xat21_parse_impl(f, al_at(st, 0));
            if ir.is_none() {
                xat21_cg_index(tail(forms), st, nodes, tg)
            } else {
                let r = xat21_cg_methods(al_at(ir, 5), concat("m:", al_at(ir, 0), "|", al_at(ir, 2), "|"), (!(al_truthy(&(string_eq_at(al_at(ir, 2), 0, "__xa_dyn"))))), (al_at(st, 0)).get(al_at(ir, 0)), nodes, tg);
                xat21_cg_index(tail(forms), st, head(r), tail(r))
            }
        } else if (al_truthy(&(xat21_form_p(f, "trait"))) && pairp(nth(1, f))) {
            let r = xat21_cg_methods(xat21_trait_defaults(tail(tail(f)), None), concat("dm:", xat21_lc(head(nth(1, f))), "|"), true, al_map_get_or(al_at(st, 0), xat21_lc(head(nth(1, f))), None), nodes, tg);
            xat21_cg_index(tail(forms), st, head(r), tail(r))
        } else {
            xat21_cg_index(tail(forms), st, nodes, tg)
        }
    }
}

/// Default method defs of trait items.
pub fn xat21_trait_defaults(its: Val, acc: Val) -> Val {
    if (!pairp(its)) {
        reverse(acc)
    } else if (pairp(head(its)) && al_truthy(&(xat21_def_head_p(head(head(its)))))) {
        xat21_trait_defaults(tail(its), cons(head(its), acc))
    } else {
        xat21_trait_defaults(tail(its), acc)
    }
}

/// Register method nodes; a method counts as measured when its def or the trait signature has `decreases`.
pub fn xat21_cg_methods(ds: Val, pfx: String, user: Val, tr: Val, nodes: Val, tg: Val) -> Val {
    if ds.is_none() {
        cons(nodes, tg)
    } else {
        let sd = xat21_split_def(head(ds));
        let mlc = xat21_lc(al_at(sd, 0));
        let lb = concat(pfx, mlc);
        let dec = al_or(xat21_has_decreases_p(xat21_contracts(al_at(sd, 4), None)), || xat21_sig_dec_p(tr, mlc));
        xat21_cg_methods(tail(ds), pfx, user, tr, map_put(nodes, lb, vec![al_at(sd, 4), user, dec]), map_put(tg, mlc, cons(lb, al_map_get_or(tg, mlc, None))))
    }
}

/// True when the trait signature of a method carries `decreases`.
pub fn xat21_sig_dec_p(tr: Val, mlc: String) -> bool {
    if tr.is_none() {
        None
    } else {
        xat21_sig_dec_loop(al_at(tr, 4), mlc)
    }
}

pub fn xat21_sig_dec_loop(ms: Val, mlc: String) -> bool {
    if ms.is_none() {
        None
    } else if (xat21_lc(al_at(head(ms), 0)) == mlc) {
        xat21_has_decreases_p(al_at(head(ms), 4))
    } else {
        xat21_sig_dec_loop(tail(ms), mlc)
    }
}

/// Successor labels of a node.
pub fn xat21_succ(lb: String, idx: Val) -> Val {
    let n = al_map_get_or(head(idx), lb, None);
    if n.is_none() {
        None
    } else {
        xat21_succ_loop(map_keys(xat21_syms(al_at(n, 0))), tail(idx), None)
    }
}

pub fn xat21_succ_loop(ks: Val, tg: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xat21_succ_loop(tail(ks), tg, xat21_app(al_map_get_or(tg, head(ks), None), acc))
    }
}

/// Reachable labels from a stack (excluding nothing; `seen` is the visited set).
pub fn xat21_bfs(stk: Val, idx: Val, seen: Val) -> Val {
    if stk.is_none() {
        seen
    } else if seen.contains_key(head(stk)) {
        xat21_bfs(tail(stk), idx, seen)
    } else {
        xat21_bfs(xat21_app(xat21_succ(head(stk), idx), tail(stk)), idx, map_put(seen, head(stk), true))
    }
}

/// D8: for every dispatcher on a cycle, every user member of its cycle needs a `decreases` clause.
pub fn xat21_chk_d8(lbs: Val, idx: Val) -> Val {
    if lbs.is_none() {
        cons(true, None)
    } else if (!(al_truthy(&(string_eq_at(head(lbs), 0, "m:"))) &&
        (string_find(head(lbs), "|__xa_dyn", 0) >= 0))) {
        xat21_chk_d8(tail(lbs), idx)
    } else {
        let fwd = xat21_bfs(xat21_succ(head(lbs), idx), idx, HashMap::new());
        if (!fwd.contains_key(head(lbs))) {
            xat21_chk_d8(tail(lbs), idx)
        } else {
            let bad = xat21_d8_member(map_keys(fwd), head(lbs), idx);
            if bad.is_none() {
                xat21_chk_d8(tail(lbs), idx)
            } else {
                cons(None, xat21_msg_d8(bad, xat21_label_trait(head(lbs))))
            }
        }
    }
}

/// First unmeasured user member of the cycle through `disp`, by display name, or nil.
pub fn xat21_d8_member(ls: Val, disp: String, idx: Val) -> Val {
    if ls.is_none() {
        None
    } else if al_truthy(&({
        let n = al_map_get_or(head(idx), head(ls), None);
        if (!n.is_none()) {
            if al_truthy(&(al_at(n, 1))) {
                (
                    (!(al_truthy(&(al_at(n, 2))))) &&
                    (xat21_bfs(xat21_succ(head(ls), idx), idx, HashMap::new())).contains_key(disp)
                )
            } else {
                None
            }
        } else {
            None
        }
    })) {
        xat21_label_name(head(ls))
    } else {
        xat21_d8_member(tail(ls), disp, idx)
    }
}

/// Display name of a node label (`def:f` -> `f`, `m:t|c|m` -> `m`).
pub fn xat21_label_name(lb: String) -> String {
    let i = xat21_last_bar(lb, 0, -1);
    if (i >= 0) {
        (&lb[al_wrap((i + 1))..lb.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        (&lb[al_wrap((string_find(lb, ":", 0) + 1))..lb.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Index of the last `|`.
pub fn xat21_last_bar(s: String, i: i64, last: i64) -> i64 {
    if (i >= s.len()) {
        last
    } else if (al_at(s, i) == 124) {
        xat21_last_bar(s, al_wrap((i + 1)), i)
    } else {
        xat21_last_bar(s, al_wrap((i + 1)), last)
    }
}

/// Trait of a method label `m:t|c|m`.
pub fn xat21_label_trait(lb: String) -> String {
    (&lb[2..string_find(lb, "|", 0)] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// Closed-set size a dispatch factor may split on: its own group, or the largest group whose closure holds the
/// method's trait when the receiver type is unknown; 0 for a statically known non-dyn receiver.
pub fn xat21_factor_size(f: Val, table: Val, st: Val) -> Val {
    let raw = if ((al_at(f, 2)).is_none() || vecp(al_at(f, 2))) {
        al_at(f, 2)
    } else {
        xat21_norm_ty(al_at(f, 2), st, 16)
    };
    let ty = {
        let uq = xat21_unq(raw);
        if uq.is_none() {
            raw
        } else {
            uq
        }
    };
    if (pairp(ty) && al_truthy(&(xat21_is(head(ty), "dyn")))) {
        let g = al_map_get_or(table, xat21_gkey(xat21_spec(head(tail(ty))), st), None);
        if g.is_none() {
            0
        } else {
            al_at(g, 3)
        }
    } else if ty.is_none() {
        xat21_max_size(map_keys(table), table, al_at(f, 1), 0)
    } else {
        0
    }
}

/// Largest group size whose supertrait closure contains a trait.
pub fn xat21_max_size(ks: Val, table: Val, tn: String, m: i64) -> i64 {
    if ks.is_none() {
        m
    } else {
        let g = table.get(head(ks));
        xat21_max_size(tail(ks), table, tn, if (al_truthy(&(xat21_smem_p(tn, al_at(g, 4)))) && (al_at(g, 3) > m)) {
            al_at(g, 3)
        } else {
            m
        })
    }
}

/// D9: the product of dispatch splits within one context stays within the case-split budget.
pub fn xat21_chk_d9(fs: Val, table: Val, st: Val, prods: Val) -> Val {
    if fs.is_none() {
        cons(true, None)
    } else {
        let f = head(fs);
        let n = xat21_factor_size(f, table, st);
        if (n <= 1) {
            xat21_chk_d9(tail(fs), table, st, prods)
        } else {
            let p = al_wrap((al_map_get_or(prods, al_at(f, 0), 1) * n));
            if (p > xat21_split_cap()) {
                cons(None, xat21_msg_d9(al_at(f, 1), al_at(f, 0), p))
            } else {
                xat21_chk_d9(tail(fs), table, st, map_put(prods, al_at(f, 0), p))
            }
        }
    }
}

/// True when any `dyn` or `pack-dyn` form occurs outside quoted data.
pub fn xat21_has_dyn_p(stk: Val) -> bool {
    if stk.is_none() {
        None
    } else if (!pairp(head(stk))) {
        xat21_has_dyn_p(tail(stk))
    } else if al_truthy(&(xat21_is(head(head(stk)), "quote"))) {
        xat21_has_dyn_p(tail(stk))
    } else if (al_truthy(&(xat21_is(head(head(stk)), "dyn"))) ||
        al_truthy(&(xat21_is(head(head(stk)), "pack-dyn")))) {
        true
    } else {
        xat21_has_dyn_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    }
}

/// Generated forms flattened: data types first, then the rewritten program, then wrappers and impls.
pub fn xat21_gen_forms(gens: Val, datas: Val, rest: Val) -> Val {
    if gens.is_none() {
        cons(reverse(datas), rest)
    } else {
        xat21_gen_forms(tail(gens), cons(al_at(head(gens), 0), datas), xat21_app(al_at(head(gens), 2), xat21_app(reverse(al_at(head(gens), 1)), rest)))
    }
}

/// Closed-world `dyn` elimination over a module-flattened, thread-expanded program. `pre` is the program before
/// module flattening (exports, imports and impl records for D6/D7); `reach` maps the lowercased names of reached
/// defs (nil: every def is reached). Returns `(cons t forms)` or `(cons nil diagnostic)`; a program with no reached
/// `dyn` is returned unchanged so the Wave-T18 checks keep their messages for unmodelled shapes.
pub fn xat21_dyn_desugar(forms: Val, pre: Val, reach: Val) -> Val {
    xat21_dyn_desugar_nt(forms, pre, reach, HashMap::new())
}

/// `xat21-dyn-desugar` with the nominal newtype aliases `nts` (lowercased names) kept as distinct packed types.
pub fn xat21_dyn_desugar_nt(forms: Val, pre: Val, reach: Val, nts: Val) -> Val {
    if (!al_truthy(&(xat21_has_dyn_p(vec![forms])))) {
        cons(true, forms)
    } else {
        let st = xat21_collect_nt(forms, nts);
        let w1 = xat21_walk_all(forms, st, reach, HashMap::new(), vec![None, None], None, None, None);
        if (al_at(w1, 3)).is_none() {
            cons(true, forms)
        } else {
            xat21_let_ok((tab(xat21_build_table(map_keys(xat21_groups(al_at(w1, 3), HashMap::new())), xat21_groups(al_at(w1, 3), HashMap::new()), al_at(al_at(w1, 1), 0), st, xat21_mod_info(pre, None, None, None, None), xat21_whole_p(forms), xat21_syms(forms), HashMap::new(), None, HashMap::new())))(_d9(xat21_chk_d9(al_at(al_at(w1, 1), 1), al_at(tab, 0), st, HashMap::new()))), {
                let w2 = xat21_walk_all(forms, st, reach, al_at(tab, 0), vec![None, None], None, None, None);
                let body = xat21_finish_forms(al_at(w2, 0), al_at(w2, 2), st, al_at(tab, 0), al_at(tab, 2), None);
                let gf = xat21_gen_forms(al_at(tab, 1), None, None);
                let out = xat21_app(head(gf), xat21_app(body, xat21_rw_dyn_list(tail(gf), st, al_at(tab, 0), None)));
                let idx = xat21_cg_index(out, xat21_collect_nt(out, nts), HashMap::new(), HashMap::new());
                xat21_let_ok((_d8(xat21_chk_d8(map_keys(head(idx)), idx)))(), cons(true, out))
            })
        }
    }
}

/// `alien-verify` entry (Section 5.1): closed-world dyn elimination before the Wave-T18 pass; `nts` names the Wave-T21
/// newtypes over a scalar, which `alien-verify` models as 0-arity aliases but packs as their own nominal types.
pub fn xan_t21_dyn_desugar(forms: Val, pre: Val, reach: Val, nts: Val) -> Val {
    xat21_dyn_desugar_nt(forms, pre, reach, nts)
}

/// R1: an inline refinement type in a position that is not modelled.
pub fn xat21_msg_r1(ty: Val, ctx: String) -> String {
    concat("Unmodelled refinement: inline refinement type ", format_sexp(ty), " nested inside ", ctx, " is not supported; declare a (type ...) alias")
}

/// R2: a lambda outside `(funcall (lambda ...) args)`.
pub fn xat21_msg_r2(ctx: String) -> String {
    concat("Unmodelled refinement predicate in ", ctx, ": a lambda is supported only as (funcall (lambda ...) args)")
}

/// R3: an impure or unmodelled operation in a predicate.
pub fn xat21_msg_r3(ctx: String, op: Val) -> String {
    concat("Unmodelled refinement predicate in ", ctx, ": ", xat21_lc(op), " is not a pure modelled operation")
}

/// Free name in an inline refinement predicate (the binder-only rule's message, widened to the inline scope).
pub fn xat21_msg_free(ctx: String, n: Val) -> String {
    concat("Refinement predicate in ", ctx, " uses the free name '", xat21_lc(n), "'; an inline refinement may mention only its binder, the parameters, result and its own let-bound names")
}

/// Reserved binder spelling.
pub fn xat21_msg_reserved(b: Val) -> String {
    concat("Invalid binder ", xat21_lc(b), ": the __xa_ prefix is reserved")
}

/// Duplicate binder in a predicate `let` or `lambda`.
pub fn xat21_msg_dup(what: String, nm: Val, form: String, ctx: String) -> String {
    concat("Duplicate ", what, " ", xat21_lc(nm), " in ", form, " in ", ctx)
}

/// True for a user binder spelled with the reserved `__xa_` prefix.
pub fn xat21_reserved_p(b: Val) -> bool {
    (if al_truthy(&(xat21_name_p(b))) { string_eq_at(xat21_lc(b), 0, "__xa_") } else { None })
}

/// True for a binder name the compiler refuses with "Forbidden internal compiler op" (a refinement binder, a `let`,
/// `let*` or `par-let` name, a lambda, `mv-let` or `bind` binder, a pattern variable): a reserved name, or `quote`,
/// which it cannot bind, so both tools would otherwise verify a program that never builds.
pub fn xat21_pred_binder_bad_p(b: Val) -> bool {
    al_or(
        xat21_reserved_p(b),
        || (if al_truthy(&(xat21_name_p(b))) { (xat21_lc(b) == "quote") } else { None })
    )
}

/// Refusal text for xat21-pred-binder-bad-p.
pub fn xat21_msg_pred_binder(b: Val) -> String {
    if al_truthy(&(xat21_reserved_p(b))) {
        xat21_msg_reserved(b)
    } else {
        "Invalid binder quote: the compiler cannot bind the name of the quote form"
    }
}

/// True for a two-element `(quote x)` form, which the compiler's declaration check reads as a quoted type.
pub fn xat21_quote_form_p(x: Val) -> bool {
    if pairp(x) {
        if al_truthy(&(xat21_is(head(x), "quote"))) {
            (pairp(tail(x)) && tail(tail(x)).is_none())
        } else {
            None
        }
    } else {
        None
    }
}

/// True when the symbol `quote` occurs in a declaration (a parameter spec or a return type) outside a two-element
/// `(quote x)` form: the compiler refuses it there, while a plain `(quote T)` parameter passes as a quoted type.
pub fn xat21_decl_quote_p(d: Val) -> bool {
    if al_truthy(&(xat21_name_p(d))) {
        xat21_is(d, "quote")
    } else if ((!pairp(d)) || al_truthy(&(xat21_quote_form_p(d)))) {
        None
    } else {
        xat21_decl_quote_list_p(d)
    }
}

/// `xat21-decl-quote-p` over each element of a list (a dotted tail included); a tail such as the `(quote 0)` of
/// `(> quote 0)` is never read as a quoted form.
pub fn xat21_decl_quote_list_p(xs: Val) -> bool {
    if pairp(xs) {
        al_or(xat21_decl_quote_p(head(xs)), || xat21_decl_quote_list_p(tail(xs)))
    } else {
        xat21_decl_quote_p(xs)
    }
}

/// Refusal text for a signature that uses `quote` where the compiler's declaration check refuses it.
pub fn xat21_msg_decl_quote(ctx: String) -> String {
    concat("Invalid quote in the signature of ", ctx, ": the compiler refuses the quote symbol in a parameter or return type")
}

/// Declared parameterized type names (lowercased) of a program, modules included.
pub fn xat21_param_types(forms: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else if (pairp(head(forms)) && al_truthy(&(xat21_is(head(head(forms)), "module")))) {
        xat21_param_types(tail(forms), xat21_param_types(tail(tail(head(forms))), acc))
    } else if (pairp(head(forms)) &&
        pairp(tail(head(forms))) &&
        pairp(nth(1, head(forms))) &&
        (al_truthy(&(xat21_is(head(head(forms)), "struct"))) ||
            al_truthy(&(xat21_is(head(head(forms)), "defstruct"))) ||
            al_truthy(&(xat21_is(head(head(forms)), "data"))) ||
            al_truthy(&(xat21_is(head(head(forms)), "type")))) &&
        al_truthy(&(xat21_name_p(head(nth(1, head(forms))))))) {
        xat21_param_types(tail(forms), map_put(acc, xat21_lc(head(nth(1, head(forms)))), true))
    } else {
        xat21_param_types(tail(forms), acc)
    }
}

/// Builtin and syntax type names a refinement binder may not take.
pub fn xat21_builtin_ty_p(x: Val) -> bool {
    let s = xat21_lc(x);
    al_or(
        xat21_type_head_p(x),
        || (
            (s == "i64") ||
            (
                (s == "int") ||
                (
                    (s == "num") ||
                    (
                        (s == "number") ||
                        (
                            (s == "f64") ||
                            (
                                (s == "str") ||
                                (
                                    (s == "bool") ||
                                    ((s == "sym") || ((s == "any") || ((s == "fixnum") || ((s == "nil") || (s == "t")))))
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// True for the inline refinement shape `(T b p1 ... pk)`: an atomic base (never a container head or a declared
/// parameterized type), a binder symbol that is not a type name, and one or more predicate lists.
pub fn xat21_refine_shape_p(ty: Val, ptys: Val) -> bool {
    if pairp(ty) {
        if al_truthy(&(xat21_plist_p(ty))) {
            if (xat21_plen(ty) >= 3) {
                if al_truthy(&(xat21_name_p(head(ty)))) {
                    if (!al_truthy(&(xat21_type_head_p(head(ty))))) {
                        if (!ptys.contains_key(xat21_lc(head(ty)))) {
                            if (!ptys.contains_key(xat21_base(xat21_lc(head(ty))))) {
                                if (!(al_truthy(&(string_eq_at(xat21_lc(head(ty)), 0, "!"))))) {
                                    if al_truthy(&(xat21_name_p(head(tail(ty))))) {
                                        if (!al_truthy(&(xat21_builtin_ty_p(head(tail(ty)))))) {
                                            xat21_all_lists_p(tail(tail(ty)))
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

/// True when every element is a non-empty proper list.
pub fn xat21_all_lists_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (pairp(head(xs)) && al_truthy(&(xat21_plist_p(head(xs))))) {
        xat21_all_lists_p(tail(xs))
    } else {
        None
    }
}

/// First inline refinement nested anywhere inside a type (below its top), or nil.
pub fn xat21_nested_refine(ty: Val, ptys: Val) -> Val {
    if (!pairp(ty)) {
        None
    } else if (!al_truthy(&(xat21_plist_p(ty)))) {
        None
    } else {
        xat21_nested_list(tail(ty), ptys)
    }
}

pub fn xat21_nested_list(xs: Val, ptys: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xat21_refine_shape_p(head(xs), ptys))) {
        head(xs)
    } else {
        let a = xat21_nested_refine(head(xs), ptys);
        if a.is_none() {
            xat21_nested_list(tail(xs), ptys)
        } else {
            a
        }
    }
}

/// Heads a refinement predicate may never use (effects, mutation, dynamic calls): R3.
pub fn xat21_impure_head_p(h: Val) -> bool {
    let s = xat21_lc(h);
    (
        (s == "setq") ||
        (
            (s == "set!") ||
            (
                (s == "while") ||
                (
                    (s == "funcall") ||
                    (
                        (s == "apply") ||
                        (
                            (s == "print") ||
                            (
                                (s == "println") ||
                                (
                                    (s == "prin1") ||
                                    (
                                        (s == "write-file") ||
                                        (
                                            (s == "read-file") ||
                                            (
                                                (s == "sys-exec") ||
                                                (
                                                    (s == "spawn") ||
                                                    (
                                                        (s == "send") ||
                                                        (
                                                            (s == "recv") ||
                                                            (
                                                                (s == "future") ||
                                                                (
                                                                    (s == "await") ||
                                                                    (
                                                                        (s == "defvar") ||
                                                                        (
                                                                            (s == "error") ||
                                                                            ((s == "xa-try") || ((s == "vec-set!") || ((s == "put!") || (s == "push!"))))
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
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Binding builtins outside the Section 5.5 predicate grammar: the renamer never freshens their binders, so a
/// substituted subject or a renamed `let` name could land inside one and read the wrong binding (R3).
pub fn xat21_binder_head_p(h: Val) -> bool {
    let s = xat21_lc(h);
    (
        (s == "if-some") ||
        ((s == "when-some") || ((s == "if-match") || ((s == "when-match") || (s == "recv-match"))))
    )
}

/// Kind test of a typed lambda parameter (the compiler's parameter guard), or nil for an unsupported type (R2).
pub fn xat21_kind_test(ty: Val, v: Val) -> Val {
    let s = (if al_truthy(&(xat21_name_p(ty))) { xat21_lc(ty) } else { "" });
    if ((s == "i64") || (s == "fixnum")) {
        vec![sym("fixnump"), v]
    } else if (s == "int") {
        vec![sym("integerp"), v]
    } else if ((s == "num") || (s == "number")) {
        vec![sym("numberp"), v]
    } else if (s == "str") {
        vec![sym("stringp"), v]
    } else if (s == "sym") {
        vec![sym("symbolp"), v]
    } else if (s == "any") {
        true
    } else {
        None
    }
}

/// Rename/reduce state: `(vec used counter param-types)` (param-types: lowercased parameter -> type key, used to
/// drop a kind test the parameter guard already established); results are `(cons t (cons expr state))` or `(cons nil msg)`.
pub fn xat21_fresh_sym(rs: Val) -> Val {
    let s = xat21_fresh("__xa_rf", al_at(rs, 0), al_at(rs, 1));
    cons(
        string_to_symbol(s),
        vec![map_put(al_at(rs, 0), s, true), al_wrap((al_at(rs, 1) + 1)), al_at(rs, 2)]
    )
}

/// Beta-reduce, rename and purity-check a predicate under renaming map `ren` (lowercased old -> new symbol).
pub fn xat21_rp(e: Val, ren: Val, rs: Val, ctx: String) -> Val {
    if al_truthy(&(xat21_name_p(e))) {
        cons(true, cons(al_map_get_or(ren, xat21_lc(e), e), rs))
    } else if (!(pairp(e) && al_truthy(&(xat21_plist_p(e))))) {
        cons(true, cons(e, rs))
    } else if al_truthy(&(xat21_is(head(e), "quote"))) {
        cons(true, cons(e, rs))
    } else if pairp(head(e)) {
        if al_truthy(&(xat21_form_p(head(e), "lambda"))) {
            cons(None, xat21_msg_r2(ctx))
        } else {
            xat21_rp_list(e, ren, rs, ctx, None)
        }
    } else if al_truthy(&(xat21_is(head(e), "lambda"))) {
        cons(None, xat21_msg_r2(ctx))
    } else if (al_truthy(&(xat21_is(head(e), "funcall"))) &&
        pairp(tail(e)) &&
        al_truthy(&(xat21_form_p(head(tail(e)), "lambda")))) {
        xat21_rp_beta(e, ren, rs, ctx)
    } else if al_truthy(&(xat21_impure_head_p(head(e)))) {
        cons(None, xat21_msg_r3(ctx, head(e)))
    } else if ((al_truthy(&(xat21_is(head(e), "let"))) || al_truthy(&(xat21_is(head(e), "let*")))) &&
        (xat21_plen(e) >= 3) &&
        al_truthy(&(xat21_plist_p(head(tail(e)))))) {
        xat21_rp_let(e, ren, rs, ctx)
    } else if (al_truthy(&(xat21_is(head(e), "par-let"))) ||
        al_truthy(&(xat21_is(head(e), "mv-let"))) ||
        al_truthy(&(xat21_is(head(e), "bind"))) ||
        al_truthy(&(xat21_is(head(e), "match"))) ||
        al_truthy(&(xat21_is(head(e), "case"))) ||
        al_truthy(&(xat21_binder_head_p(head(e))))) {
        cons(None, xat21_msg_r3(ctx, head(e)))
    } else if al_truthy(&(xat21_is(head(e), "cond"))) {
        xat21_rp_cond(tail(e), ren, rs, ctx, None)
    } else {
        xat21_let_ok((r(xat21_rp_list(tail(e), ren, rs, ctx, None)))(), {
            let hd = if (al_truthy(&(xat21_name_p(head(e)))) && (!al_truthy(&(xat21_special_head_p(head(e)))))) {
                al_map_get_or(ren, xat21_lc(head(e)), head(e))
            } else {
                head(e)
            };
            cons(true, cons(cons(hd, head(r)), tail(r)))
        })
    }
}

/// `xat21-rp` over a list.
pub fn xat21_rp_list(es: Val, ren: Val, rs: Val, ctx: String, acc: Val) -> Val {
    if es.is_none() {
        cons(true, cons(reverse(acc), rs))
    } else {
        xat21_let_ok((r(xat21_rp(head(es), ren, rs, ctx)))(), xat21_rp_list(tail(es), ren, tail(r), ctx, cons(head(r), acc)))
    }
}

/// `cond` clauses: every clause element, its test included, is a value position (renamed like any other).
pub fn xat21_rp_cond(cs: Val, ren: Val, rs: Val, ctx: String, acc: Val) -> Val {
    if cs.is_none() {
        cons(true, cons(cons(sym("cond"), reverse(acc)), rs))
    } else if (pairp(head(cs)) && al_truthy(&(xat21_plist_p(head(cs))))) {
        xat21_let_ok((r(xat21_rp_list(head(cs), ren, rs, ctx, None)))(), xat21_rp_cond(tail(cs), ren, tail(r), ctx, cons(head(r), acc)))
    } else {
        cons(None, xat21_msg_r3(ctx, sym("cond")))
    }
}

/// Rename `let` / `let*` binders: initializers under the outer (let) or growing (let*) map, bodies under the new one.
pub fn xat21_rp_let(e: Val, ren: Val, rs: Val, ctx: String) -> Val {
    xat21_let_ok((bs(xat21_rp_binds(head(tail(e)), ren, ren, rs, ctx, xat21_is(head(e), "let*"), HashMap::new(), None)))(), {
        let ren2 = al_at(bs, 1);
        let rs2 = al_at(bs, 2);
        xat21_let_ok((body(xat21_rp_list(tail(tail(e)), ren2, rs2, ctx, None)))(), cons(true, cons(cons(head(e), cons(al_at(bs, 0), head(body))), tail(body))))
    })
}

/// Binding list renaming: `(cons t (vec binds new-map state))`.
pub fn xat21_rp_binds(bs: Val, ren0: Val, ren: Val, rs: Val, ctx: String, seq: Val, seen: Val, acc: Val) -> Val {
    if bs.is_none() {
        cons(true, vec![reverse(acc), ren, rs])
    } else {
        let b = head(bs);
        let nm = (if (pairp(b) && pairp(head(b))) { head(head(b)) } else { (if pairp(b) { head(b) } else { b }) });
        if (!(pairp(b) && al_truthy(&(xat21_name_p(nm))) && pairp(tail(b)))) {
            cons(None, xat21_msg_r3(ctx, sym("let")))
        } else if al_truthy(&(xat21_pred_binder_bad_p(nm))) {
            cons(None, xat21_msg_pred_binder(nm))
        } else if ((!al_truthy(&(seq))) && seen.contains_key(xat21_lc(nm))) {
            cons(None, xat21_msg_dup("binding", nm, "let", ctx))
        } else if (pairp(head(b)) &&
            pairp(tail(head(b))) &&
            al_truthy(&(xat21_refine_shape_p(head(tail(head(b))), HashMap::new())))) {
            cons(None, xat21_msg_r1(head(tail(head(b))), ctx))
        } else {
            xat21_let_ok((iv(xat21_rp(nth(1, b), (if al_truthy(&(seq)) { ren } else { ren0 }), rs, ctx)))(), {
                let fr = xat21_fresh_sym(tail(iv));
                let nb = if pairp(head(b)) {
                    vec![cons(head(fr), tail(head(b))), head(iv)]
                } else {
                    vec![head(fr), head(iv)]
                };
                xat21_rp_binds(tail(bs), ren0, map_put(ren, xat21_lc(nm), head(fr)), tail(fr), ctx, seq, map_put(seen, xat21_lc(nm), true), cons(nb, acc))
            })
        }
    }
}

/// Reduce `(funcall (lambda (p ...) body...) a ...)` to `let`, typed parameters keeping their kind test (R2 for
/// arity mismatch, `&rest`, a return annotation, a refined or unsupported parameter type).
pub fn xat21_rp_beta(e: Val, ren: Val, rs: Val, ctx: String) -> Val {
    let lam = head(tail(e));
    let ps = nth(1, lam);
    let args = tail(tail(e));
    let body = tail(tail(lam));
    if ((!al_truthy(&(xat21_plist_p(ps)))) ||
        (!(xat21_plen(ps) == xat21_plen(args))) ||
        body.is_none() ||
        (pairp(body) && al_truthy(&(xat21_is(head(body), "->"))))) {
        cons(None, xat21_msg_r2(ctx))
    } else {
        xat21_let_ok((ra(xat21_rp_list(args, ren, rs, ctx, None)))(bs(xat21_beta_binds(ps, head(ra), None, None, ctx, al_at(tail(ra), 2), HashMap::new()))), xat21_rp_beta_bind(head(bs), xat21_and_tests(tail(bs), (if tail(body).is_none() { head(body) } else { cons(sym("progn"), body) })), ren, tail(ra), ctx, None))
    }
}

/// Bind the already-renamed arguments of a reduced lambda to fresh names (the arguments are never walked twice) and
/// rename, reduce and check the body under the extended map: `(cons t (cons (let ...) rs))`.
pub fn xat21_rp_beta_bind(binds: Val, body: Val, ren: Val, rs: Val, ctx: String, acc: Val) -> Val {
    if binds.is_none() {
        xat21_let_ok((rb(xat21_rp(body, ren, rs, ctx)))(), cons(true, cons(vec![sym("let"), reverse(acc), head(rb)], tail(rb))))
    } else {
        let fr = xat21_fresh_sym(rs);
        xat21_rp_beta_bind(tail(binds), body, map_put(ren, xat21_lc(head(head(binds))), head(fr)), tail(fr), ctx, cons(vec![head(fr), head(tail(head(binds)))], acc))
    }
}

/// Let bindings and kind tests of a reduced lambda: `(cons t (cons binds tests))`.
pub fn xat21_beta_binds(ps: Val, args: Val, bs: Val, ts: Val, ctx: String, pts: Val, seen: Val) -> Val {
    if ps.is_none() {
        cons(true, cons(reverse(bs), reverse(ts)))
    } else {
        let p = head(ps);
        let nm = (if (pairp(p) && (xat21_plen(p) == 2)) { head(p) } else { p });
        let ty = (if (pairp(p) && (xat21_plen(p) == 2)) { head(tail(p)) } else { None });
        if ((!al_truthy(&(xat21_name_p(nm)))) || al_truthy(&(xat21_is(nm, "&rest")))) {
            cons(None, xat21_msg_r2(ctx))
        } else if al_truthy(&(xat21_pred_binder_bad_p(nm))) {
            cons(None, xat21_msg_pred_binder(nm))
        } else if seen.contains_key(xat21_lc(nm)) {
            cons(None, xat21_msg_dup("parameter", nm, "lambda", ctx))
        } else if (!pairp(p)) {
            xat21_beta_binds(tail(ps), tail(args), cons(vec![nm, head(args)], bs), ts, ctx, pts, map_put(seen, xat21_lc(nm), true))
        } else if (!((xat21_kind_test(ty, nm)).is_none())) {
            xat21_beta_binds(tail(ps), tail(args), cons(vec![nm, head(args)], bs), {
                let k = xat21_kind_test(ty, nm);
                if (al_eq(k, true) || al_truthy(&(xat21_guarded_p(head(args), ty, pts)))) {
                    ts
                } else {
                    cons(k, ts)
                }
            }, ctx, pts, map_put(seen, xat21_lc(nm), true))
        } else {
            cons(None, xat21_msg_r2(ctx))
        }
    }
}

/// `(and tests... body)` or `body` alone.
pub fn xat21_and_tests(ts: Val, body: Val) -> Val {
    if ts.is_none() {
        body
    } else {
        cons(sym("and"), xat21_app(ts, vec![body]))
    }
}

/// Scope-aware free-name scan (Section 5.5 rule 1): the first symbol in a value position (never a call head,
/// never quoted data, never a keyword) that is neither in `bound` nor bound by an enclosing predicate `let` /
/// `let*` (whose initializers are checked outside their own binding), or nil.
pub fn xat21_pred_free(e: Val, bound: Val) -> Val {
    if al_truthy(&(xat21_name_p(e))) {
        if (bound.contains_key(xat21_lc(e)) || al_truthy(&(string_eq_at(xat21_lc(e), 0, ":")))) {
            None
        } else {
            e
        }
    } else if (!(pairp(e) && al_truthy(&(xat21_plist_p(e))))) {
        None
    } else if al_truthy(&(xat21_is(head(e), "quote"))) {
        None
    } else if ((al_truthy(&(xat21_is(head(e), "let"))) || al_truthy(&(xat21_is(head(e), "let*")))) &&
        (xat21_plen(e) >= 3) &&
        al_truthy(&(xat21_plist_p(head(tail(e)))))) {
        xat21_pred_free_let(head(tail(e)), tail(tail(e)), bound, bound, xat21_is(head(e), "let*"))
    } else if al_truthy(&(xat21_is(head(e), "cond"))) {
        xat21_pred_free_cond(tail(e), bound)
    } else if pairp(head(e)) {
        xat21_pred_free_list(e, bound)
    } else {
        xat21_pred_free_list(tail(e), bound)
    }
}

/// Free-name scan over a list.
pub fn xat21_pred_free_list(xs: Val, bound: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else {
        let a = xat21_pred_free(head(xs), bound);
        if a.is_none() {
            xat21_pred_free_list(tail(xs), bound)
        } else {
            a
        }
    }
}

/// Free-name scan over `cond` clauses: clause tests and bodies are all value positions.
pub fn xat21_pred_free_cond(cs: Val, bound: Val) -> Val {
    if (!pairp(cs)) {
        None
    } else if (pairp(head(cs)) && al_truthy(&(xat21_plist_p(head(cs))))) {
        let a = xat21_pred_free_list(head(cs), bound);
        if a.is_none() {
            xat21_pred_free_cond(tail(cs), bound)
        } else {
            a
        }
    } else {
        let a = xat21_pred_free(head(cs), bound);
        if a.is_none() {
            xat21_pred_free_cond(tail(cs), bound)
        } else {
            a
        }
    }
}

/// Free-name scan of a `let` / `let*`.
pub fn xat21_pred_free_let(bs: Val, body: Val, outer: Val, bound: Val, seq: Val) -> Val {
    if bs.is_none() {
        xat21_pred_free_list(body, bound)
    } else {
        let b = head(bs);
        let nm = (if (pairp(b) && pairp(head(b))) { head(head(b)) } else { (if pairp(b) { head(b) } else { b }) });
        let a = if (pairp(b) && pairp(tail(b))) {
            xat21_pred_free(nth(1, b), (if al_truthy(&(seq)) { bound } else { outer }))
        } else {
            None
        };
        if (!a.is_none()) {
            a
        } else {
            xat21_pred_free_let(tail(bs), body, outer, xat21_env_bind_set(bound, nm), seq)
        }
    }
}

/// Add a name to a bound set.
pub fn xat21_env_bind_set(bound: Val, nm: Val) -> Val {
    if al_truthy(&(xat21_name_p(nm))) {
        map_put(bound, xat21_lc(nm), true)
    } else {
        bound
    }
}

/// Delegation target of the binder-only alias / field checks: the first free name of a predicate list closed over
/// `binders` (a list of symbols), with predicate-local `let` names bound in their bodies.
pub fn xat21_pred_free_bad(preds: Val, binders: Val) -> Val {
    xat21_pred_free_list(preds, xat21_names_set(binders, HashMap::new()))
}

pub fn xat21_names_set(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xat21_names_set(tail(xs), xat21_env_bind_set(acc, head(xs)))
    }
}

/// Substitute a symbol in value positions of an expression, preserving special-form heads, quotes, and let/let* shadowing.
pub fn xat21_subst_sym(e: Val, from: Val, to: Val) -> Val {
    if (al_truthy(&(xat21_name_p(e))) && (xat21_lc(e) == xat21_lc(from))) {
        to
    } else if (!(pairp(e) && al_truthy(&(xat21_plist_p(e))))) {
        e
    } else if al_truthy(&(xat21_is(head(e), "quote"))) {
        e
    } else if ((al_truthy(&(xat21_is(head(e), "let"))) || al_truthy(&(xat21_is(head(e), "let*")))) &&
        (xat21_plen(e) >= 3) &&
        al_truthy(&(xat21_plist_p(head(tail(e)))))) {
        let is_star = xat21_is(head(e), "let*");
        let br = xat21_subst_binds(head(tail(e)), from, to, is_star, None, None);
        let nbs = head(br);
        let shad = tail(br);
        let nbody = if al_truthy(&(shad)) {
            tail(tail(e))
        } else {
            xat21_subst_list(tail(tail(e)), from, to, None)
        };
        cons(head(e), cons(nbs, nbody))
    } else if al_truthy(&(xat21_is(head(e), "cond"))) {
        cons(head(e), xat21_subst_cond(tail(e), from, to, None))
    } else if (al_truthy(&(xat21_name_p(head(e)))) && al_truthy(&(xat21_special_head_p(head(e))))) {
        cons(head(e), xat21_subst_list(tail(e), from, to, None))
    } else {
        xat21_subst_list(e, from, to, None)
    }
}

/// Value-position substitution over `cond` clauses: every clause element (test included) is a value expression.
pub fn xat21_subst_cond(cs: Val, from: Val, to: Val, acc: Val) -> Val {
    if cs.is_none() {
        reverse(acc)
    } else if (pairp(head(cs)) && al_truthy(&(xat21_plist_p(head(cs))))) {
        xat21_subst_cond(tail(cs), from, to, cons(xat21_subst_list(head(cs), from, to, None), acc))
    } else {
        xat21_subst_cond(tail(cs), from, to, cons(xat21_subst_sym(head(cs), from, to), acc))
    }
}

/// Value-position substitution over a list of expressions.
pub fn xat21_subst_list(xs: Val, from: Val, to: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xat21_subst_list(tail(xs), from, to, cons(xat21_subst_sym(head(xs), from, to), acc))
    }
}

/// Binder symbol name of a `let` / `let*` entry (`x` or `(x T)`), or nil.
pub fn xat21_bind_lhs_name(lhs: Val) -> Val {
    if al_truthy(&(xat21_name_p(lhs))) {
        lhs
    } else if (pairp(lhs) && al_truthy(&(xat21_name_p(head(lhs))))) {
        head(lhs)
    } else {
        None
    }
}

/// Value-position substitution over `let` / `let*` binding initializers, stopping when `let*` shadows `from`.
/// Returns `(cons rewritten-binds shadowed-p)`.
pub fn xat21_subst_binds(bs: Val, from: Val, to: Val, is_star: Val, shad: Val, acc: Val) -> Val {
    if bs.is_none() {
        cons(reverse(acc), shad)
    } else {
        let b = head(bs);
        let nb = if (pairp(b) && pairp(tail(b)) && (!(al_truthy(&(is_star)) && al_truthy(&(shad))))) {
            cons(head(b), cons(xat21_subst_sym(nth(1, b), from, to), tail(tail(b))))
        } else {
            b
        };
        let bn = (if pairp(b) { xat21_bind_lhs_name(head(b)) } else { None });
        let nshad = (if al_truthy(&(shad)) { shad } else { ((!bn.is_none()) && (xat21_lc(bn) == xat21_lc(from))) });
        xat21_subst_binds(tail(bs), from, to, is_star, nshad, cons(nb, acc))
    }
}

/// Rename, reduce and substitute an inline refinement's predicates into one conjunction: `(cons t (cons q rs))`.
pub fn xat21_rf_conj(preds: Val, binder: Val, subj: Val, base: Val, rs: Val, ctx: String) -> Val {
    xat21_let_ok((r(xat21_rp_list(preds, HashMap::new(), xat21_rs_with(rs, xat21_lc(binder), base), ctx, None)))(), {
        let ps = xat21_subst_list(head(r), binder, subj, None);
        cons(
            true,
            cons(
                (if tail(ps).is_none() { head(ps) } else { cons(sym("and"), ps) }),
                vec![al_at(tail(r), 0), al_at(tail(r), 1), al_at(rs, 2)]
            )
        )
    })
}

/// State with one name's static type (lowercased) set in the parameter-type map, or removed when the type is not a
/// plain name, so a stale outer type never vouches for a kind test.
pub fn xat21_rs_with(rs: Val, nm: String, ty: Val) -> Val {
    let m = (if (al_at(rs, 2)).is_none() { HashMap::new() } else { al_at(rs, 2) });
    vec![
        al_at(rs, 0),
        al_at(rs, 1),
        (if al_truthy(&(xat21_name_p(ty))) { map_put(m, nm, xat21_lc(ty)) } else { map_del(m, nm) })
    ]
}

/// Rewrite one parameter spec: inline / nullable inline refinements to the binder form, binder-form predicates
/// renamed and reduced (a refused binder-form name rejected); R1 for a refinement nested below a container.
/// `(cons t (cons spec rs))`.
pub fn xat21_rf_param(p: Val, ptys: Val, bound: Val, rs: Val, ctx: String) -> Val {
    let nm = head(xat21_param(p));
    if al_truthy(&(xat21_reserved_p(nm))) {
        cons(None, xat21_msg_reserved(nm))
    } else if (!(pairp(p) && pairp(tail(p)))) {
        cons(true, cons(p, rs))
    } else if (tail(tail(p)).is_none() && al_truthy(&(xat21_refine_shape_p(head(tail(p)), ptys)))) {
        xat21_rf_checked(nm, head(head(tail(p))), tail(tail(head(tail(p)))), head(tail(head(tail(p)))), None, ptys, bound, rs, ctx)
    } else if (tail(tail(p)).is_none() &&
        pairp(head(tail(p))) &&
        al_truthy(&(xat21_is(head(head(tail(p))), "?"))) &&
        (xat21_plen(head(tail(p))) == 2) &&
        al_truthy(&(xat21_refine_shape_p(nth(1, head(tail(p))), ptys)))) {
        let ty = nth(1, head(tail(p)));
        xat21_rf_checked(nm, vec![sym("?"), head(ty)], tail(tail(ty)), head(tail(ty)), true, ptys, bound, rs, ctx)
    } else if (!((xat21_nested_refine(head(tail(p)), ptys)).is_none())) {
        cons(None, xat21_msg_r1(xat21_nested_refine(head(tail(p)), ptys), ctx))
    } else if (pairp(tail(tail(p))) && al_truthy(&(xat21_pred_binder_bad_p(nm)))) {
        cons(None, xat21_msg_pred_binder(nm))
    } else if pairp(tail(tail(p))) {
        xat21_let_ok((r(xat21_rp_list(tail(tail(p)), HashMap::new(), rs, ctx, None)))(), cons(true, cons(cons(head(p), cons(head(tail(p)), head(r))), tail(r))))
    } else {
        cons(true, cons(p, rs))
    }
}

/// Build `(x T q)` (or the nullable form), checking reserved binders and predicate scope.
pub fn xat21_rf_checked(nm: Val, base: Val, preds: Val, binder: Val, nullable: Val, ptys: Val, bound: Val, rs: Val, ctx: String) -> Val {
    if al_truthy(&(xat21_pred_binder_bad_p(binder))) {
        cons(None, xat21_msg_pred_binder(binder))
    } else {
        xat21_let_ok((c(xat21_rf_conj(preds, binder, nm, (if pairp(base) { None } else { base }), rs, ctx)))(), {
            let free = xat21_pred_free(head(c), bound);
            if (!free.is_none()) {
                cons(None, xat21_msg_free(ctx, free))
            } else {
                cons(
                    true,
                    cons(
                        vec![
                            nm,
                            base,
                            (if al_truthy(&(nullable)) { vec![sym("or"), vec![sym("null"), nm], head(c)] } else { head(c) })
                        ],
                        tail(c)
                    )
                )
            }
        })
    }
}

/// Rewrite a parameter list.
pub fn xat21_rf_params(ps: Val, ptys: Val, bound: Val, rs: Val, ctx: String, acc: Val) -> Val {
    if (!pairp(ps)) {
        cons(true, cons(xat21_app(reverse(acc), ps), rs))
    } else {
        xat21_let_ok((r(xat21_rf_param(head(ps), ptys, bound, rs, ctx)))(), xat21_rf_params(tail(ps), ptys, bound, tail(r), ctx, cons(head(r), acc)))
    }
}

/// Rewrite a return type: `(T r p ...)` to `(T q)` with `r := result`; `(T pred)` predicates renamed; R1 nested.
pub fn xat21_rf_ret(rt: Val, ptys: Val, bound: Val, rs: Val, ctx: String) -> Val {
    if al_truthy(&(xat21_refine_shape_p(rt, ptys))) {
        if al_truthy(&(xat21_pred_binder_bad_p(head(tail(rt))))) {
            cons(None, xat21_msg_pred_binder(head(tail(rt))))
        } else {
            xat21_let_ok((c(xat21_rf_conj(tail(tail(rt)), head(tail(rt)), sym("result"), head(rt), rs, ctx)))(), {
                let free = xat21_pred_free(head(c), map_put(bound, "result", true));
                if (!free.is_none()) {
                    cons(None, xat21_msg_free(ctx, free))
                } else {
                    cons(true, cons(vec![head(rt), head(c)], tail(c)))
                }
            })
        }
    } else if (pairp(rt) &&
        (xat21_plen(rt) == 2) &&
        al_truthy(&(xat21_name_p(head(rt)))) &&
        (!al_truthy(&(xat21_type_head_p(head(rt))))) &&
        (!ptys.contains_key(xat21_lc(head(rt)))) &&
        pairp(head(tail(rt))) &&
        al_truthy(&(xat21_name_p(head(head(tail(rt)))))) &&
        (!al_truthy(&(xat21_type_head_p(head(head(tail(rt)))))))) {
        xat21_let_ok((r(xat21_rp(head(tail(rt)), HashMap::new(), rs, ctx)))(), cons(true, cons(vec![head(rt), head(r)], tail(r))))
    } else if (!((xat21_nested_refine(rt, ptys)).is_none())) {
        cons(None, xat21_msg_r1(xat21_nested_refine(rt, ptys), ctx))
    } else if al_truthy(&(xat21_refine_shape_p(xat21_unq(rt), ptys))) {
        cons(None, xat21_msg_r1(rt, ctx))
    } else {
        cons(true, cons(rt, rs))
    }
}

/// Inner type of a nullable `(? T)`, else nil.
pub fn xat21_unq(ty: Val) -> Val {
    if (pairp(ty) && al_truthy(&(xat21_is(head(ty), "?"))) && (xat21_plen(ty) == 2)) {
        head(tail(ty))
    } else {
        None
    }
}

/// Body scan: reserved binders, refined `let` / `lambda` / `match` annotations (R1).
pub fn xat21_rf_scan(stk: Val, ptys: Val, ctx: String) -> Val {
    if stk.is_none() {
        None
    } else if (!(pairp(head(stk)) && al_truthy(&(xat21_plist_p(head(stk)))))) {
        xat21_rf_scan(tail(stk), ptys, ctx)
    } else if al_truthy(&(xat21_is(head(head(stk)), "quote"))) {
        xat21_rf_scan(tail(stk), ptys, ctx)
    } else {
        let e = head(stk);
        let bad = (if ((al_truthy(&(xat21_is(head(e), "let"))) ||
                al_truthy(&(xat21_is(head(e), "let*"))) ||
                al_truthy(&(xat21_is(head(e), "par-let")))) &&
            pairp(tail(e)) &&
            al_truthy(&(xat21_plist_p(head(tail(e)))))) { xat21_binds_bad(head(tail(e)), ptys, ctx) } else { (if (al_truthy(&(xat21_is(head(e), "lambda"))) &&
            pairp(tail(e)) &&
            al_truthy(&(xat21_plist_p(head(tail(e)))))) { xat21_params_bad(head(tail(e)), ptys, ctx) } else { (if ((al_truthy(&(xat21_is(head(e), "mv-let"))) || al_truthy(&(xat21_is(head(e), "bind")))) &&
            pairp(tail(e)) &&
            al_truthy(&(xat21_plist_p(head(tail(e)))))) { xat21_params_bad(head(tail(e)), ptys, ctx) } else { (if ((al_truthy(&(xat21_is(head(e), "match"))) || al_truthy(&(xat21_is(head(e), "recv-match")))) &&
            (xat21_plen(e) >= 2)) { xat21_clauses_bad(tail(tail(e)), ptys, ctx) } else { None }) }) }) });
        if (!bad.is_none()) {
            bad
        } else {
            xat21_rf_scan(xat21_app(e, tail(stk)), ptys, ctx)
        }
    }
}

/// Reserved or refined binders in `match` / `recv-match` clause patterns.
pub fn xat21_clauses_bad(cs: Val, ptys: Val, ctx: String) -> Val {
    if (!pairp(cs)) {
        None
    } else if (pairp(head(cs)) && al_truthy(&(xat21_plist_p(head(cs))))) {
        let b = xat21_pat_bad(head(head(cs)), ptys, ctx);
        if (!b.is_none()) {
            b
        } else {
            xat21_clauses_bad(tail(cs), ptys, ctx)
        }
    } else {
        xat21_clauses_bad(tail(cs), ptys, ctx)
    }
}

/// Refused (reserved or `quote`) or refined binders in one `match` pattern.
pub fn xat21_pat_bad(pat: Val, ptys: Val, ctx: String) -> Val {
    if (pairp(pat) &&
        al_truthy(&(xat21_is(head(pat), ":"))) &&
        (xat21_plen(pat) == 3) &&
        al_truthy(&(xat21_name_p(nth(1, pat))))) {
        let ty = nth(2, pat);
        if al_truthy(&(xat21_pred_binder_bad_p(nth(1, pat)))) {
            xat21_msg_pred_binder(nth(1, pat))
        } else if (al_truthy(&(xat21_refine_shape_p(ty, ptys))) || (!((xat21_nested_refine(ty, ptys)).is_none()))) {
            xat21_msg_r1(ty, ctx)
        } else {
            None
        }
    } else if (pairp(pat) && al_truthy(&(xat21_is(head(pat), "quote")))) {
        None
    } else if (pairp(pat) && al_truthy(&(xat21_name_p(head(pat))))) {
        xat21_pat_list_bad(tail(pat), ptys, ctx)
    } else if pairp(pat) {
        let a = xat21_pat_bad(head(pat), ptys, ctx);
        if (!a.is_none()) {
            a
        } else {
            xat21_pat_bad(tail(pat), ptys, ctx)
        }
    } else if al_truthy(&(xat21_pred_binder_bad_p(pat))) {
        xat21_msg_pred_binder(pat)
    } else {
        None
    }
}

/// Scan sub-patterns of a compound `match` pattern.
pub fn xat21_pat_list_bad(ps: Val, ptys: Val, ctx: String) -> Val {
    if (!pairp(ps)) {
        None
    } else {
        let a = xat21_pat_bad(head(ps), ptys, ctx);
        if (!a.is_none()) {
            a
        } else {
            xat21_pat_list_bad(tail(ps), ptys, ctx)
        }
    }
}

/// Refused (reserved or `quote`) or refined `let` / `let*` / `par-let` binders: the compiler refuses such a name
/// plain or typed.
pub fn xat21_binds_bad(bs: Val, ptys: Val, ctx: String) -> Val {
    if (!pairp(bs)) {
        None
    } else {
        let b = head(bs);
        let nm = (if (pairp(b) && pairp(head(b))) { head(head(b)) } else { (if pairp(b) { head(b) } else { b }) });
        let ty = (if (pairp(b) && pairp(head(b)) && pairp(tail(head(b)))) { head(tail(head(b))) } else { None });
        if al_truthy(&(xat21_pred_binder_bad_p(nm))) {
            xat21_msg_pred_binder(nm)
        } else if ((!ty.is_none()) &&
            (al_truthy(&(xat21_refine_shape_p(ty, ptys))) || (!((xat21_nested_refine(ty, ptys)).is_none())))) {
            xat21_msg_r1(ty, ctx)
        } else {
            xat21_binds_bad(tail(bs), ptys, ctx)
        }
    }
}

/// Refused or refined lambda / `mv-let` / `bind` binders; a two-element `(quote T)` binder passes, as the compiler
/// reads it as a quoted type.
pub fn xat21_params_bad(ps: Val, ptys: Val, ctx: String) -> Val {
    if (!pairp(ps)) {
        None
    } else {
        let p = xat21_param(head(ps));
        if (al_truthy(&(xat21_pred_binder_bad_p(head(p)))) &&
            (!al_truthy(&(xat21_quote_form_p(head(ps)))))) {
            xat21_msg_pred_binder(head(p))
        } else if ((!tail(p).is_none()) &&
            (al_truthy(&(xat21_refine_shape_p(tail(p), ptys))) ||
                (!((xat21_nested_refine(tail(p), ptys)).is_none())))) {
            xat21_msg_r1(tail(p), ctx)
        } else {
            xat21_params_bad(tail(ps), ptys, ctx)
        }
    }
}

/// Names of a parameter list as a bound set.
pub fn xat21_param_set(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        acc
    } else {
        xat21_param_set(tail(ps), xat21_env_bind_set(acc, head(xat21_param(head(ps)))))
    }
}

/// Rewrite a def-like form `(head name params [-> R] tail...)` (also trait signatures `(m params -> R ...)`, where
/// `off` is 1 instead of 2): parameters, return type, the compiler's `quote` declaration check and a body scan.
pub fn xat21_rf_def(f: Val, off: i64, ptys: Val, rs0: Val) -> Val {
    let nm = nth(al_wrap((off - 1)), f);
    let ctx = xat21_lc((if pairp(nm) { head(nm) } else { nm }));
    let ps = nth(off, f);
    let rest = xat21_drop(f, al_wrap((off + 1)));
    let rt = if (pairp(rest) && al_truthy(&(xat21_is(head(rest), "->"))) && pairp(tail(rest))) {
        head(tail(rest))
    } else {
        None
    };
    let rs = vec![
        al_at(rs0, 0),
        al_at(rs0, 1),
        (if al_truthy(&(xat21_plist_p(ps))) { xat21_param_types_map(ps, HashMap::new()) } else { None })
    ];
    let bound = xat21_param_set(ps, HashMap::new());
    if (!al_truthy(&(xat21_plist_p(ps)))) {
        cons(true, cons(f, rs))
    } else {
        xat21_let_ok((pr(xat21_rf_params(ps, ptys, bound, rs, ctx, None)))(
            rr(
                if (pairp(rest) && al_truthy(&(xat21_is(head(rest), "->"))) && pairp(tail(rest))) {
                    xat21_rf_ret(head(tail(rest)), ptys, bound, xat21_rs_with(tail(pr), "result", xat21_unrefine(rt)), ctx)
                } else {
                    cons(true, cons(None, tail(pr)))
                }
            )
        ), {
            let bad = if (al_truthy(&(xat21_decl_quote_list_p(ps))) || al_truthy(&(xat21_decl_quote_p(rt)))) {
                xat21_msg_decl_quote(ctx)
            } else {
                xat21_rf_scan(vec![rest], ptys, ctx)
            };
            let rest2 = if (pairp(rest) && al_truthy(&(xat21_is(head(rest), "->"))) && pairp(tail(rest))) {
                cons(sym("->"), cons(head(rr), tail(tail(rest))))
            } else {
                rest
            };
            if (!bad.is_none()) {
                cons(None, bad)
            } else {
                cons(true, cons(xat21_app(xat21_take(f, off, None), cons(head(pr), rest2)), tail(rr)))
            }
        })
    }
}

/// Rename the predicates of a refinement-shaped type in a declaration (aliases, fields), keeping its binder.
pub fn xat21_rf_decl_ty(ty: Val, ptys: Val, rs: Val, ctx: String) -> Val {
    if (!(al_truthy(&(xat21_refine_shape_p(ty, ptys))))) {
        cons(true, cons(ty, rs))
    } else if al_truthy(&(xat21_pred_binder_bad_p(head(tail(ty))))) {
        cons(None, xat21_msg_pred_binder(head(tail(ty))))
    } else {
        xat21_let_ok((r(xat21_rp_list(tail(tail(ty)), HashMap::new(), rs, ctx, None)))(), cons(true, cons(cons(head(ty), cons(head(tail(ty)), head(r))), tail(r))))
    }
}

/// Rename field refinements of a struct field list or a data variant's fields.
pub fn xat21_rf_fields(fs: Val, ptys: Val, rs: Val, ctx: String, acc: Val) -> Val {
    if (!pairp(fs)) {
        cons(true, cons(xat21_app(reverse(acc), fs), rs))
    } else if (pairp(head(fs)) && (xat21_plen(head(fs)) == 2)) {
        xat21_let_ok((r(xat21_rf_decl_ty(head(tail(head(fs))), ptys, rs, ctx)))(), xat21_rf_fields(tail(fs), ptys, tail(r), ctx, cons(vec![head(head(fs)), head(r)], acc)))
    } else {
        xat21_rf_fields(tail(fs), ptys, rs, ctx, cons(head(fs), acc))
    }
}

/// Rename field refinements of every data variant.
pub fn xat21_rf_variants(vs: Val, ptys: Val, rs: Val, ctx: String, acc: Val) -> Val {
    if (!pairp(vs)) {
        cons(true, cons(xat21_app(reverse(acc), vs), rs))
    } else if (pairp(head(vs)) && al_truthy(&(xat21_name_p(head(head(vs)))))) {
        xat21_let_ok((r(xat21_rf_fields(tail(head(vs)), ptys, rs, ctx, None)))(), xat21_rf_variants(tail(vs), ptys, tail(r), ctx, cons(cons(head(head(vs)), head(r)), acc)))
    } else {
        xat21_rf_variants(tail(vs), ptys, rs, ctx, cons(head(vs), acc))
    }
}

/// Rewrite trait or impl items: defs, and (traits) method signatures.
pub fn xat21_rf_items(its: Val, ptys: Val, rs: Val, sig_ok: Val, acc: Val) -> Val {
    if (!pairp(its)) {
        cons(true, cons(xat21_app(reverse(acc), its), rs))
    } else if (pairp(head(its)) &&
        al_truthy(&(xat21_def_head_p(head(head(its))))) &&
        (xat21_plen(head(its)) >= 3)) {
        xat21_let_ok((r(xat21_rf_def(head(its), 2, ptys, rs)))(), xat21_rf_items(tail(its), ptys, tail(r), sig_ok, cons(head(r), acc)))
    } else if (al_truthy(&(sig_ok)) &&
        pairp(head(its)) &&
        al_truthy(&(xat21_name_p(head(head(its))))) &&
        pairp(tail(head(its))) &&
        al_truthy(&(xat21_plist_p(head(tail(head(its)))))) &&
        (!(al_truthy(&(string_eq_at(xat21_lc(head(head(its))), 0, ":")))))) {
        xat21_let_ok((r(xat21_rf_def(head(its), 1, ptys, rs)))(), xat21_rf_items(tail(its), ptys, tail(r), sig_ok, cons(head(r), acc)))
    } else {
        xat21_rf_items(tail(its), ptys, rs, sig_ok, cons(head(its), acc))
    }
}

/// Rewrite one top-level or module form.
pub fn xat21_rf_form(f: Val, ptys: Val, rs: Val) -> Val {
    if (!(pairp(f) &&
        al_truthy(&(xat21_plist_p(f))) &&
        al_truthy(&(xat21_name_p(head(f)))) &&
        pairp(tail(f)))) {
        cons(true, cons(f, rs))
    } else if al_truthy(&(xat21_is(head(f), "module"))) {
        xat21_let_ok((r(xat21_rf_forms(tail(tail(f)), ptys, rs, None)))(), cons(true, cons(cons(head(f), cons(head(tail(f)), head(r))), tail(r))))
    } else if (al_truthy(&(xat21_def_head_p(head(f)))) && (xat21_plen(f) >= 3)) {
        xat21_rf_def(f, 2, ptys, rs)
    } else if al_truthy(&(xat21_is(head(f), "trait"))) {
        xat21_let_ok((r(xat21_rf_items(tail(tail(f)), ptys, rs, true, None)))(), cons(true, cons(cons(head(f), cons(head(tail(f)), head(r))), tail(r))))
    } else if al_truthy(&(xat21_is(head(f), "impl"))) {
        xat21_let_ok((r(xat21_rf_items(tail(f), ptys, rs, None, None)))(), cons(true, cons(cons(head(f), head(r)), tail(r))))
    } else if (al_truthy(&(xat21_is(head(f), "type"))) && (xat21_plen(f) == 3)) {
        xat21_let_ok((r(xat21_rf_decl_ty(nth(2, f), ptys, rs, concat("type ", xat21_lc((if pairp(nth(1, f)) { head(nth(1, f)) } else { nth(1, f) }))))))(), cons(true, cons(vec![head(f), nth(1, f), head(r)], tail(r))))
    } else if (al_truthy(&(xat21_is(head(f), "struct"))) || al_truthy(&(xat21_is(head(f), "defstruct")))) {
        xat21_let_ok((r(xat21_rf_fields(tail(tail(f)), ptys, rs, "struct", None)))(), cons(true, cons(cons(head(f), cons(head(tail(f)), head(r))), tail(r))))
    } else if al_truthy(&(xat21_is(head(f), "data"))) {
        xat21_let_ok((r(xat21_rf_variants(tail(tail(f)), ptys, rs, "data", None)))(), cons(true, cons(cons(head(f), cons(head(tail(f)), head(r))), tail(r))))
    } else {
        let bad = xat21_rf_scan(vec![f], ptys, "top-level");
        if bad.is_none() {
            cons(true, cons(f, rs))
        } else {
            cons(None, bad)
        }
    }
}

/// Rewrite a form list.
pub fn xat21_rf_forms(fs: Val, ptys: Val, rs: Val, acc: Val) -> Val {
    if (!pairp(fs)) {
        cons(true, cons(reverse(acc), rs))
    } else {
        xat21_let_ok((r(xat21_rf_form(head(fs), ptys, rs)))(), xat21_rf_forms(tail(fs), ptys, tail(r), cons(head(r), acc)))
    }
}

/// Refinement front end over a raw program (modules included): `(cons t forms)` or `(cons nil diagnostic)`.
pub fn xat21_refine_desugar(forms: Val) -> Val {
    xat21_let_ok((r(xat21_rf_forms(forms, xat21_param_types(forms, HashMap::new()), vec![xat21_syms(forms), 0, None], None)))(), cons(true, head(r)))
}

/// `alien-verify` entry for Sections 5.4 and 5.5.
pub fn xan_t21_refine_desugar(forms: Val) -> Val {
    xat21_refine_desugar(forms)
}

/// `alien-verify` delegation target of the binder-only free-name checks (Section 5.5 rule 1).
pub fn xan_t21_pred_free(preds: Val, binder: Val) -> Val {
    xat21_pred_free_bad(preds, vec![binder])
}

/// True when a lambda argument is a parameter whose own declared type is exactly the lambda parameter's type, so
/// the parameter guard already established the kind test.
pub fn xat21_guarded_p(a: Val, ty: Val, pts: Val) -> bool {
    if al_truthy(&(xat21_name_p(a))) {
        if (!pts.is_none()) {
            if pts.contains_key(xat21_lc(a)) {
                (if al_truthy(&(xat21_name_p(ty))) { (pts.get(xat21_lc(a)) == xat21_lc(ty)) } else { None })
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

/// Parameter type map of a parameter list, for `xat21-guarded-p` (a return predicate adds `result` separately).
pub fn xat21_param_types_map(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        acc
    } else {
        let p = xat21_param(head(ps));
        xat21_param_types_map(tail(ps), if (al_truthy(&(xat21_name_p(head(p)))) && al_truthy(&(xat21_name_p(tail(p))))) {
            map_put(acc, xat21_lc(head(p)), xat21_lc(tail(p)))
        } else {
            acc
        })
    }
}

/// Closed-world dyn and refinement programs that must verify: `(vec name source)`.
pub fn xat21_st_good() -> Val {
    vec![
        vec![
            "t21_d4_variance_ok",
            "(trait (Source s !e) (read-key ((x s) (k str)) -> i64 !e)) (struct Mem (v i64)) (struct Disk (v i64)) (impl (Source Mem) (def read-key ((x Mem) (k str)) -> i64 1)) (impl (Source Disk !fs) (def read-key ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0))) (def run ((d (dyn Source))) -> i64 (ensures (>= result 1)) (read-key d \"k\")) (def io-shell ((d Disk)) -> i64 !fs (progn (read-key (pack-dyn (Source !fs) d) \"k\") 0)) (def main () -> i64 (run (pack-dyn Source (make-Mem 1))))"
        ],
        vec![
            "t21_eff_refined_ret",
            "(trait (Source s !e) (read-key ((x s)) -> i64 !e)) (struct Mem (v i64)) (impl (Source Mem) (def read-key ((x Mem)) -> i64 2)) (def run ((d (dyn Source))) -> (i64 (>= result 1)) (read-key d)) (def main () -> i64 (run (pack-dyn Source (make-Mem 1))))"
        ],
        vec![
            "t21_pos_assoc",
            "(trait (Seq c) (:type Elem) (first ((x c)) -> (Elem c))) (struct Nums (n i64)) (struct Ones (n i64)) (impl (Seq Nums) (:type Elem i64) (def first ((x Nums)) -> i64 5)) (impl (Seq Ones) (:type Elem i64) (def first ((x Ones)) -> i64 1)) (def head2 ((d (dyn (Seq (= (Elem) i64))))) -> (i64 (>= result 1)) (first d)) (def main () -> i64 (+ (head2 (pack-dyn (Seq (= (Elem) i64)) (make-Nums 4))) (head2 (pack-dyn (Seq (= (Elem) i64)) (make-Ones 4)))))"
        ],
        vec![
            "t21_dyn_closed_ok",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))"
        ],
        vec![
            "t21_pos_dead_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))"
        ],
        vec![
            "t21_pos_default",
            "(trait (Greet s) (who ((x s)) -> i64) (def hello ((x s)) -> i64 (if (> (who x) 1) 12 11))) (struct P (n i64)) (struct Q (n i64)) (impl (Greet P) (def who ((x P)) -> i64 1)) (impl (Greet Q) (def who ((x Q)) -> i64 2) (def hello ((x Q)) -> i64 30)) (def hi ((g (dyn Greet))) -> (i64 (>= result 11)) (hello g)) (def main () -> i64 (hi (pack-dyn Greet (make-Q 1)))) (def dead () -> i64 (hi (pack-dyn Greet (make-P 1))))"
        ],
        vec![
            "t21_pos_generic_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def (wrap a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (wrap (make-One 3))))"
        ],
        vec![
            "t21_pos_module",
            "(module a (export Get get-val Pt make-Pt) (trait (Get s) (get-val ((x s)) -> i64)) (struct Pt (v i64)) (impl (Get Pt) (def get-val ((x Pt)) -> i64 1))) (module b (export Pt make-Pt) (import a :as aa) (struct Pt (v i64)) (impl (aa/Get Pt) (def get-val ((x Pt)) -> i64 2))) (import a) (import b :as bb) (def run ((d (dyn a/Get))) -> (i64 (>= result 1)) (a/get-val d)) (def main () -> i64 (+ (run (pack-dyn a/Get (a/make-Pt 1))) (run (pack-dyn a/Get (bb/make-Pt 1)))))"
        ],
        vec![
            "t21_pos_offset",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 (if (> (One-v x) 0) 1 0))) (impl (Get Two) (def get-val ((x Two)) -> i64 (if (> (Two-v x) 0) 1 0))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d)) (def main () -> (list i64) (list (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))"
        ],
        vec![
            "t21_pos_super",
            "(trait (Named s) (nm ((x s)) -> i64)) (trait (Shape s) :super (Named s) (area ((x s)) -> i64)) (struct Sq (w i64)) (struct Ci (r i64)) (impl (Named Sq) (def nm ((x Sq)) -> i64 1)) (impl (Named Ci) (def nm ((x Ci)) -> i64 2)) (impl (Shape Sq) (def area ((x Sq)) -> i64 4)) (impl (Shape Ci) (def area ((x Ci)) -> i64 3)) (def show ((d (dyn Shape))) -> (i64 (>= result 4)) (+ (nm d) (area d))) (def main () -> i64 (+ (show (pack-dyn Shape (make-Sq 4))) (show (pack-dyn Shape (make-Ci 1)))))"
        ],
        vec![
            "t21_rf_pos_beta_let_arg",
            "(def f ((x i64 (funcall (lambda (q) (> q 0)) (let ((y x)) (+ y 1))))) -> (i64 (>= result 0)) x)"
        ],
        vec![
            "t21_rf_pos_capture",
            "(type Small (i64 x (let ((y 5)) (< x y)))) (def f ((y Small)) -> (i64 (< result 5)) y)"
        ],
        vec![
            "t21_rf_pos_inline",
            "(def half ((x (i64 p (and (> p 0) (< p 1000))))) -> (i64 r (>= r 0)) (/ x 2))"
        ],
        vec![
            "t21_rf_pos_lambda",
            "(def g ((x i64 (funcall (lambda (q) (> q 0)) x))) -> (i64 (> result 0)) x)"
        ],
        vec![
            "t21_rf_pos_lambda_typed",
            "(def g ((x i64 (funcall (lambda ((q i64)) (> q 0)) x))) -> (i64 (> result 0)) x)"
        ],
        vec![
            "t21_rf_pos_let_alias",
            "(type Pos (i64 x (let ((y (- x 1))) (>= y 0)))) (def f ((a Pos)) -> (i64 (> result 0)) a)"
        ],
        vec![
            "t21_rf_pos_mod_param_type",
            "(module m (export MyPair make-MyPair MyPair-a) (struct (MyPair a b) (a a) (b b))) (import m) (struct Foo (v i64)) (def f ((p (m/MyPair Foo (list i64)))) -> (i64 (>= result 0)) 1)"
        ],
        vec![
            "t21_rf_pos_params",
            "(def sub2 ((a (i64 q (and (> q 0) (< q 1000)))) (b (i64 p (and (< p a) (> p 0))))) -> (i64 r (> r 0)) (- a b))"
        ],
        vec![
            "t21_pos_cross_dyn",
            "(trait (Get a) (get-val ((x a)) -> i64 (ensures (>= result 1)))) (trait (Use a) (use-it ((x a) (g (dyn Get))) -> i64 (ensures (>= result 1)))) (struct One (v i64)) (struct U1 (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Use U1) (def use-it ((x U1) (g (dyn Get))) -> i64 (get-val g))) (def run ((u (dyn Use)) (g (dyn Get))) -> (i64 (>= result 1)) (use-it u g)) (def main () -> i64 (run (pack-dyn Use (make-U1 0)) (pack-dyn Get (make-One 1))))"
        ],
        vec![
            "t21_pos_match_ctor_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (data Opt (Non) (Som (v i64))) (impl (Get Opt) (def get-val ((x Opt)) -> i64 (match x ((Som v) 1) (Non 0)))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d)) (def f ((o Opt)) -> i64 (match o ((Som v) (run (pack-dyn Get (Som 1)))) (Non 0))) (def main () -> i64 (f (Som 1)))"
        ],
        vec![
            "t21_rf_pos_callhead_let",
            "(def f ((x (i64 let (let ((y let)) (> y 0))))) -> (i64 (> result 0)) x)"
        ],
        vec!["t21_rf_pos_callhead_if", "(def f ((x (i64 if (if (> if 0) t nil)))) -> (i64 (> result 0)) x)"],
        vec![
            "t21_rf_pos_quote_param",
            "(def f ((quote i64)) -> (i64 (> result 0)) (requires (> quote 0)) quote)"
        ],
        vec![
            "t21_rf_pos_quote_param_inline",
            "(def f ((quote (i64 v (> v 0)))) -> (i64 (> result 0)) quote)"
        ]
    ]
}

/// Kernel negatives `(vec name source spec witness)`: the false contract must be refuted at theorem `spec`; a
/// non-nil `witness` is a Lean proposition (the claim's negation on a concrete packed value) proved by `decide`.
pub fn xat21_st_refuted() -> Val {
    vec![
        vec![
            "t21_neg_alias_pred_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (type Sneaky (i64 x (> (run (pack-dyn Get (make-Two 0))) x))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ],
        vec![
            "t21_neg_assoc_palias",
            "(type (Id a) a) (trait (Seq c) (:type Elem) (first ((x c)) -> (Elem c))) (struct One (v i64)) (struct Two (v i64)) (impl (Seq One) (:type Elem i64) (def first ((x One)) -> i64 1)) (impl (Seq Two) (:type Elem (Id i64)) (def first ((x Two)) -> (Id i64) 2)) (def run ((d (dyn (Seq (= (Elem) i64))))) -> (i64 (= result 1)) (first d)) (def main () -> i64 (+ (run (pack-dyn (Seq (= (Elem) i64)) (make-One 0))) (run (pack-dyn (Seq (= (Elem) i64)) (make-Two 0)))))",
            "run_spec",
            None
        ],
        vec![
            "t21_neg_dyn_const",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ],
        vec![
            "t21_neg_eff_refined_ret",
            "(trait (Source s !e) (read-key ((x s)) -> i64 !e)) (struct Mem (v i64)) (impl (Source Mem) (def read-key ((x Mem)) -> i64 2)) (def run ((d (dyn Source))) -> (i64 (>= result 3)) (read-key d)) (def main () -> i64 (run (pack-dyn Source (make-Mem 1))))",
            "run_spec",
            "¬ (run_typed (XaDynSource.__xa_dync_source__mem (Mem.mk 1)) ≥ 3)"
        ],
        vec![
            "t21_neg_dyn_dead_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def dead () -> i64 (run (pack-dyn Get (make-Two 0)))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ],
        vec![
            "t21_neg_default",
            "(trait (Greet s) (who ((x s)) -> i64) (def hello ((x s)) -> i64 (if (> (who x) 1) 12 11))) (struct P (n i64)) (struct Q (n i64)) (impl (Greet P) (def who ((x P)) -> i64 1)) (impl (Greet Q) (def who ((x Q)) -> i64 2) (def hello ((x Q)) -> i64 30)) (def hi ((g (dyn Greet))) -> (i64 (<= result 20)) (hello g)) (def main () -> i64 (hi (pack-dyn Greet (make-Q 1)))) (def dead () -> i64 (hi (pack-dyn Greet (make-P 1))))",
            "hi_spec",
            "¬ (hi_typed (XaDynGreet.__xa_dync_greet__q (Q.mk 1)) ≤ 20)"
        ],
        vec![
            "t21_neg_dyn_default_method_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (trait (Mk a) (mk ((x a)) -> i64) (def mk2 ((x a)) -> i64 (get-val (pack-dyn Get (make-Two 0))))) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (Mk One) (def mk ((x One)) -> i64 0)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ],
        vec![
            "t21_neg_dyn_generic_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def (wrap a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (wrap (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ],
        vec![
            "t21_neg_dyn_impl_body_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (trait (Mk a) (mk ((x a)) -> i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (Mk One) (def mk ((x One)) -> i64 (get-val (pack-dyn Get (make-Two 0))))) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ],
        vec![
            "t21_neg_module",
            "(module a (export Get get-val Pt make-Pt) (trait (Get s) (get-val ((x s)) -> i64)) (struct Pt (v i64)) (impl (Get Pt) (def get-val ((x Pt)) -> i64 1))) (module b (export Pt make-Pt) (import a :as aa) (struct Pt (v i64)) (impl (aa/Get Pt) (def get-val ((x Pt)) -> i64 2))) (import a) (import b :as bb) (def run ((d (dyn a/Get))) -> (i64 (= result 1)) (a/get-val d)) (def main () -> i64 (+ (run (pack-dyn a/Get (a/make-Pt 1))) (run (pack-dyn a/Get (bb/make-Pt 1)))))",
            "run_spec",
            None
        ],
        vec![
            "t21_neg_dyn_offset",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 (if (> (One-v x) 0) 1 0))) (impl (Get Two) (def get-val ((x Two)) -> i64 (if (> (Two-v x) 0) 1 -1))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d)) (def main () -> (list i64) (list (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) ≥ 0)"
        ],
        vec![
            "t21_neg_shadow_lambda",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def hide ((x One)) -> i64 !io (funcall (lambda ((x Two)) -> i64 (run (pack-dyn Get x))) (make-Two 0))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ],
        vec![
            "t21_neg_dyn_shadow_let",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def hide ((x One)) -> i64 (let ((x (make-Two 0))) (run (pack-dyn Get x)))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ],
        vec![
            "t21_neg_shadow_letstar",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def hide ((y i64)) -> i64 (let* ((x (make-One 1)) (x (make-Two 1))) (run (pack-dyn Get x)))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ],
        vec![
            "t21_neg_super",
            "(trait (Named s) (nm ((x s)) -> i64)) (trait (Shape s) :super (Named s) (area ((x s)) -> i64)) (struct Sq (w i64)) (struct Ci (r i64)) (impl (Named Sq) (def nm ((x Sq)) -> i64 1)) (impl (Named Ci) (def nm ((x Ci)) -> i64 2)) (impl (Shape Sq) (def area ((x Sq)) -> i64 4)) (impl (Shape Ci) (def area ((x Ci)) -> i64 3)) (def show ((d (dyn Shape))) -> (i64 (= result 6)) (+ (nm d) (area d))) (def main () -> i64 (+ (show (pack-dyn Shape (make-Sq 4))) (show (pack-dyn Shape (make-Ci 1)))))",
            "show_v_spec",
            "¬ (show_v_typed (XaDynShape.__xa_dync_shape__sq (Sq.mk 4)) = 6)"
        ],
        vec![
            "t21_neg_dyn_two_values",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d1 (dyn Get)) (d2 (dyn Get))) -> (i64 (= result 0)) (- (get-val d1) (get-val d2))) (def main () -> i64 (run (pack-dyn Get (make-One 3)) (pack-dyn Get (make-Two 0))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__one (One.mk 0)) (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 0)"
        ],
        vec![
            "t21_neg_refine_capture",
            "(type Small (i64 x (let ((y 5)) (< x y)))) (def f ((y Small)) -> (i64 (> result 100)) y)",
            "f_spec",
            "¬ (f_typed 0 (by decide) > 100)"
        ],
        vec![
            "t21_rf_neg_inline",
            "(def half ((x (i64 p (and (> p 0) (< p 1000))))) -> (i64 r (>= r 10)) (/ x 2))",
            "half_spec",
            "¬ (half_typed 1 (by decide) ≥ 10)"
        ],
        vec![
            "t21_rf_neg_lambda",
            "(def g ((x i64 (funcall (lambda (q) (> q 0)) x))) -> (i64 (> result 1)) x)",
            "g_spec",
            "¬ (g_typed 1 (by decide) > 1)"
        ],
        vec![
            "t21_rf_neg_lambda_typed",
            "(def g ((x i64 (funcall (lambda ((q i64)) (> q 0)) x))) -> (i64 (> result 1)) x)",
            "g_spec",
            "¬ (g_typed 1 (by decide) > 1)"
        ],
        vec![
            "t21_rf_neg_let_alias",
            "(type Pos (i64 x (let ((y (- x 1))) (>= y 0)))) (def f ((a Pos)) -> (i64 (> result 1)) a)",
            "f_spec",
            "¬ (f_typed 1 (by decide) > 1)"
        ],
        vec![
            "t21_neg_default_self_dyn",
            "(trait (Get a) (get-val ((x a)) -> i64) (def as-dyn ((x a)) -> (dyn Get) (pack-dyn Get x))) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (as-dyn (make-One 1))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ],
        vec![
            "t21_neg_bind_typed_shadow",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def f ((a One)) -> i64 (bind ((a Two) (n i64)) (values (make-Two 0) 0) (run (pack-dyn Get a)))) (def main () -> i64 (+ (run (pack-dyn Get (make-One 1))) (f (make-One 1))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ]
    ]
}

/// Fail-closed programs `(vec name source expected-substring)` (D1 to D9, R1 to R3, reserved binders, free names).
pub fn xat21_st_bad() -> Val {
    vec![
        vec![
            "t21_d1_match_shadow",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (data Opt (Non) (Som (v Two))) (def hide ((o Opt) (x One)) -> i64 (match o ((Som x) (run (pack-dyn Get x))) (_ 0))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "cannot determine the concrete type"
        ],
        vec![
            "t21_d1_untyped",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def mk (x) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "Unmodelled dyn pack site: cannot determine the concrete type packed at (pack-dyn get ...) in defun mk"
        ],
        vec![
            "t21_d2_generic_struct",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct (Bx a) (v a)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (a :where (Get a)) (Get (Bx a)) (def get-val ((x (Bx a))) -> i64 (get-val (Bx-v x)))) (def (mk a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get (make-Bx x))) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "leaves type parameter a unresolved within the instance budget"
        ],
        vec![
            "t21_d2_pimpl_tparam",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct (Bx a) (v a)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (a :where (Get a)) (Get (Bx a)) (def get-val ((x (Bx a))) -> i64 (get-val (Bx-v x)))) (def (wrap a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (wrap (make-One 3))))",
            "leaves type parameter a unresolved within the instance budget"
        ],
        vec![
            "t21_d3_nopack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d))",
            "Unmodelled dyn value: (dyn get) has no pack site in the verified program (needed by defun run)"
        ],
        vec![
            "t21_d4_impure",
            "(trait (Source s !e) (read-key ((x s) (k str)) -> i64 !e)) (struct Mem (v i64)) (struct Disk (v i64)) (impl (Source Mem) (def read-key ((x Mem) (k str)) -> i64 1)) (impl (Source Disk !fs) (def read-key ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0))) (def run ((d (dyn (Source !fs)))) -> i64 !fs (read-key d \"k\")) (def pure-run ((d (dyn (Source !fs)))) -> (i64 (>= result 0)) 0) (def main () -> i64 !fs (+ (run (pack-dyn (Source !fs) (make-Disk 1))) (run (pack-dyn (Source !fs) (make-Mem 1)))))",
            "Unmodelled dyn value: (dyn source) packs disk, whose method read-key is impure"
        ],
        vec![
            "t21_d4_nested_effect_list",
            "(trait (Tag s) (tag ((x s)) -> i64)) (trait (Source s !e) :super (Tag s) (read-key ((x s) (k str)) -> i64 !e)) (struct Mem (v i64)) (struct Disk (v i64)) (impl (Tag Mem) (def tag ((x Mem)) -> i64 1)) (impl (Tag Disk) (def tag ((x Disk)) -> i64 2)) (impl (Source Mem) (def read-key ((x Mem) (k str)) -> i64 1)) (impl (Source Disk !fs) (def read-key ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 2))) (def run ((d (dyn (Source ((!fs)))))) -> (i64 (= result 1)) (tag d)) (def main () -> i64 !io (+ (run (pack-dyn (Source ((!fs))) (make-Mem 1))) (run (pack-dyn (Source ((!fs))) (make-Disk 1)))))",
            "Unmodelled dyn value: (dyn source) packs disk, whose method read-key is impure"
        ],
        vec![
            "t21_d5_any_field",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct ABox (f any)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get ABox) (def get-val ((x ABox)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-ABox 1)))))",
            "which contains a any value"
        ],
        vec![
            "t21_d5_fn_field",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct FBox (f (fn (i64) i64))) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get FBox) (def get-val ((x FBox)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-FBox (lambda ((v i64)) -> i64 v))))))",
            "Unmodelled dyn value: (dyn get) packs fbox, which contains a fn value"
        ],
        vec![
            "t21_d6_exported",
            "(module a (export Get get-val Pt make-Pt) (trait (Get s) (get-val ((x s)) -> i64)) (struct Pt (v i64)) (impl (Get Pt) (def get-val ((x Pt)) -> i64 1))) (import a) (def run ((d (dyn a/Get))) -> (i64 (>= result 1)) (a/get-val d)) (def lib-use () -> i64 (run (pack-dyn a/Get (a/make-Pt 1))))",
            "is exported and the verified input is not a whole program, so its pack sites are not closed"
        ],
        vec![
            "t21_d7_meta",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (__xa_impl_meta \"other_unit\" get three) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "Unmodelled dyn value: (dyn get) may be packed by precompiled unit"
        ],
        vec![
            "t21_d8_rec",
            "(trait (Get a) (get-val ((x a) (n i64)) -> i64)) (struct One (v i64)) (def walk ((n i64)) -> i64 (if (<= n 0) 0 (get-val (pack-dyn Get (make-One 1)) (- n 1)))) (impl (Get One) (def get-val ((x One) (n i64)) -> i64 (walk n))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d 3)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "Unmodelled dyn recursion: walk reaches itself through (dyn get) with no termination measure"
        ],
        vec![
            "t21_d9_budget",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (+ (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d))) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 3)))))",
            "exceeds the closed-world budget (512 cases)"
        ],
        vec![
            "t21_thread_bad_pack_dyn",
            "(def f ((x i64)) -> i64 (ensures (= result x)) (->> x (pack-dyn Foo)))",
            "Invalid ->> step:"
        ],
        vec![
            "t21_thread_bad_if_some",
            "(def f ((x (? i64))) -> i64 (->> x (if-some (v 1) v)))",
            "Invalid ->> step:"
        ],
        vec![
            "t21_law_dyn",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (law lget ((d (dyn Get))) (get-val d) (get-val d)) (def bad ((d (dyn Get))) -> i64 0) (def main () -> i64 (bad (pack-dyn Get (make-One 3))))",
            "(dyn get) in law lget"
        ],
        vec!["t21_rf_free", "(def f ((x (i64 p (> p z)))) -> i64 x)", "uses the free name 'z'"],
        vec![
            "t21_rf_r1_container",
            "(def f ((xs (list (i64 p (> p 0))))) -> i64 0)",
            "Unmodelled refinement: inline refinement type"
        ],
        vec![
            "t21_rf_r1_let",
            "(def f ((x i64)) -> i64 (let (((y (i64 p (> p 0))) x)) y))",
            "Unmodelled refinement: inline refinement type"
        ],
        vec![
            "t21_rf_r2",
            "(def f ((x i64 (let ((g (lambda (q) q))) (> x 0)))) -> i64 x)",
            "a lambda is supported only as (funcall (lambda ...) args)"
        ],
        vec![
            "t21_rf_r3",
            "(def f ((x i64 (let ((y 1)) (setq y 2) (> x y)))) -> i64 x)",
            "setq is not a pure modelled operation"
        ],
        vec![
            "t21_rf_r3_if_some",
            "(def f ((o (? i64)) (x (i64 b (if-some (x o) (< b x) t)))) -> (i64 (= result 0)) (if (null o) 0 1))",
            "if-some is not a pure modelled operation"
        ],
        vec![
            "t21_rf_r3_when_some_let",
            "(def g ((o (? i64)) (x i64 (let ((y 100)) (or (null o) (when-some (y o) (< x y)))))) -> (i64 (< result 100)) (if (null o) 0 x))",
            "when-some is not a pure modelled operation"
        ],
        vec![
            "t21_rf_r3_if_match",
            "(data Opt (Som (v i64)) (Non)) (def f ((o Opt) (x (i64 b (if-match (Som x) o (< b x) t)))) -> (i64 (= result 0)) (match o ((Som v) 1) (_ 0)))",
            "if-match is not a pure modelled operation"
        ],
        vec![
            "t21_rf_reserved",
            "(def f ((x i64)) -> i64 (let ((__xa_q x)) __xa_q))",
            "Invalid binder __xa_q: the __xa_ prefix is reserved"
        ],
        vec![
            "t21_rf_reserved_inline",
            "(def f ((x (i64 __xa_p (> __xa_p 0)))) -> i64 x)",
            "Invalid binder __xa_p: the __xa_ prefix is reserved"
        ],
        vec![
            "t21_rf_reserved_type",
            "(type Bad (i64 __xa_v (> __xa_v 0))) (def f ((x Bad)) -> i64 x)",
            "Invalid binder __xa_v: the __xa_ prefix is reserved"
        ],
        vec![
            "t21_rf_reserved_match",
            "(data Opt (Non) (Som (v i64))) (def f ((o Opt)) -> i64 (match o ((Som __xa_v) __xa_v) (_ 0)))",
            "Invalid binder __xa_v: the __xa_ prefix is reserved"
        ],
        vec![
            "t21_rf_dup_let",
            "(def f ((x i64 (let ((y x) (y 5)) (> y 0)))) -> i64 x)",
            "Duplicate binding y in let"
        ],
        vec![
            "t21_rf_dup_lambda",
            "(def f ((x i64 (funcall (lambda (q q) (> q 0)) x 5))) -> i64 x)",
            "Duplicate parameter q in lambda"
        ],
        vec![
            "t21_rf_free_cond",
            "(def f ((x (i64 p (cond (z (> p 0)) (t (> p 1)))))) -> i64 x)",
            "uses the free name 'z'"
        ],
        vec![
            "t21_rf_quote_binder",
            "(def f ((x (i64 quote (> quote 0)))) -> (i64 (> result 0)) x)",
            "Invalid binder quote: the compiler cannot bind the name of the quote form"
        ],
        vec![
            "t21_rf_quote_let",
            "(def f ((x (i64 p (let ((QUOTE (> p 0))) quote)))) -> (i64 (> result 0)) x)",
            "Invalid binder quote: the compiler cannot bind the name of the quote form"
        ],
        vec![
            "t21_rf_quote_ret",
            "(def f ((x i64)) -> (i64 quote (> quote 0)) (if (> x 0) x 1))",
            "Invalid binder quote: the compiler cannot bind the name of the quote form"
        ],
        vec![
            "t21_rf_quote_lambda",
            "(def f ((x (i64 p (funcall (lambda (quote) (> quote 0)) p)))) -> (i64 (> result 0)) x)",
            "Invalid binder quote: the compiler cannot bind the name of the quote form"
        ],
        xat21_st_qbind("t21_rf_quote_requires_let", "(def f ((x i64)) -> (i64 (> result 0)) (requires (let ((quote (> x 0))) quote)) x)"),
        xat21_st_qbind("t21_rf_quote_requires_let_uc", "(def f ((x i64)) -> (i64 (> result 0)) (requires (let ((QUOTE (> x 0))) quote)) x)"),
        xat21_st_qbind("t21_rf_quote_ensures_let", "(def f ((x i64)) -> i64 (ensures (let ((quote (> result 0))) quote)) (if (> x 0) x 1))"),
        xat21_st_qbind("t21_rf_quote_ensures_letstar", "(def f ((x i64)) -> i64 (ensures (let* ((a (> result 0)) (quote a)) quote)) (if (> x 0) x 1))"),
        xat21_st_qbind("t21_rf_quote_decreases_let", "(def f ((n i64)) -> i64 (requires (>= n 0)) (decreases (let ((quote n)) quote)) (if (= n 0) 0 (f (- n 1))))"),
        xat21_st_qbind("t21_rf_quote_body_let", "(def f ((x i64)) -> (i64 (> result 0)) (let ((quote 1)) (if (> x 0) x quote)))"),
        xat21_st_qbind("t21_rf_quote_body_letstar", "(def f ((x i64)) -> (i64 (> result 0)) (let* ((quote 1)) (if (> x 0) x quote)))"),
        xat21_st_qbind("t21_rf_quote_body_parlet", "(def f ((x i64)) -> (i64 (> result 0)) (par-let ((quote 1)) (if (> x 0) x quote)))"),
        xat21_st_qbind("t21_rf_quote_body_typed_let", "(def f ((x i64)) -> (i64 (> result 0)) (let (((quote i64) 1)) (if (> x 0) x quote)))"),
        xat21_st_qbind("t21_rf_quote_param_binder", "(def f ((quote i64 (> quote 0))) -> (i64 (> result 0)) quote)"),
        xat21_st_qbind("t21_rf_quote_param_binder_uc", "(def f ((QUOTE i64 (> quote 0))) -> (i64 (> result 0)) quote)"),
        xat21_st_qbind("t21_rf_quote_mv_let", "(def f ((x i64)) -> (i64 (> result 0)) (mv-let (quote b) (values 1 2) (if (> x 0) x quote)))"),
        xat21_st_qbind("t21_rf_quote_bind", "(def f ((x i64)) -> (i64 (> result 0)) (bind (quote b) (values 1 2) (if (> x 0) x quote)))"),
        xat21_st_qbind("t21_rf_quote_match", "(data Opt (Non) (Som (v i64))) (def f ((o Opt)) -> (i64 (>= result 0)) (match o ((Som quote) (if (> quote 0) quote 0)) (_ 0)))"),
        vec![
            "t21_rf_quote_sig_param_pred",
            "(def f ((quote i64) (y i64 (> y quote))) -> (i64 (> result 0)) (requires (> quote 0)) y)",
            "Invalid quote in the signature of f: the compiler refuses the quote symbol in a parameter or return type"
        ],
        vec![
            "t21_rf_quote_sig_inline_pred",
            "(def f ((quote i64) (y (i64 v (> v quote)))) -> (i64 (> result 0)) (requires (> quote 0)) y)",
            "Invalid quote in the signature of f: the compiler refuses the quote symbol in a parameter or return type"
        ],
        vec![
            "t21_rf_quote_sig_ret_pred",
            "(def f ((quote i64)) -> (i64 (>= result quote)) quote)",
            "Invalid quote in the signature of f: the compiler refuses the quote symbol in a parameter or return type"
        ]
    ]
}

/// Fail-closed case `(vec name source text)` expecting the exact refused `quote` binder diagnostic.
pub fn xat21_st_qbind(name: String, src: String) -> Val {
    vec![name, src, "Invalid binder quote: the compiler cannot bind the name of the quote form"]
}

