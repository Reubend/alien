// [Alien pure view (rust) | 127 fns, 0 structs | 0 effectful]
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

/// Lowercase name of a non-nil symbol, or nil for every other value.
pub fn xae_t12s_nm(x: Val) -> Val {
    if (symbolp(x) && (!x.is_none())) {
        string_downcase(x.to_string())
    } else {
        None
    }
}

/// Lowercase head name of a form whose head is a non-nil symbol, else nil.
pub fn xae_t12s_hd(e: Val) -> Val {
    if pairp(e) {
        xae_t12s_nm(head(e))
    } else {
        None
    }
}

/// Tag of a static type record (`sym`, `syms`, `vn`, `bare`, `pid`, `lst`), or nil for an unknown type.
pub fn xae_t12s_tag(s: Val) -> Val {
    if vecp(s) {
        al_at(s, 0)
    } else {
        None
    }
}

/// Wraps a known inner type in a `pid` / `lst` record; an unknown inner type leaves the whole type unknown.
pub fn xae_t12s_wrap(tag: Val, inner: Val) -> Val {
    if inner.is_none() {
        None
    } else {
        vec![tag, inner]
    }
}

/// Seed a string membership map from a list of lowercase member names for O(N) set queries.
// local
fn xae_t12s_str_set(xs: Val, m: Val) -> Val {
    if (!pairp(xs)) {
        m
    } else {
        xae_t12s_str_set(tail(xs), map_put(m, head(xs), true))
    }
}

/// Map-backed O(N) helper for `xae-t12s-uniq`.
// local
fn xae_t12s_uniq_seen(ms: Val, seen: Val, acc: Val) -> Val {
    if (!pairp(ms)) {
        reverse(acc)
    } else if seen.contains_key(head(ms)) {
        xae_t12s_uniq_seen(tail(ms), seen, acc)
    } else {
        xae_t12s_uniq_seen(tail(ms), map_put(seen, head(ms), true), cons(head(ms), acc))
    }
}

/// Drops repeated member names from a singleton member list, keeping first occurrences in order.
pub fn xae_t12s_uniq(ms: Val, acc: Val) -> Val {
    xae_t12s_uniq_seen(ms, xae_t12s_str_set(acc, HashMap::new()), acc)
}

/// Map-backed O(N) subset loop for `xae-t12s-subset-p`.
// local
fn xae_t12s_subset_map_p(a: Val, bset: Val) -> bool {
    if (!pairp(a)) {
        true
    } else if bset.contains_key(head(a)) {
        xae_t12s_subset_map_p(tail(a), bset)
    } else {
        None
    }
}

/// True when every member of `a` is also a member of `b`.
pub fn xae_t12s_subset_p(a: Val, b: Val) -> bool {
    if (!pairp(a)) {
        true
    } else {
        xae_t12s_subset_map_p(a, xae_t12s_str_set(b, HashMap::new()))
    }
}

/// Length slot of a declared length-indexed type: an integer literal stays a count, a header parameter becomes its
/// lowercase name (a rigid length inside its own definition, a flexible one at a call site), anything else nil.
pub fn xae_t12s_len_slot(x: Val, tpset: Val) -> Val {
    if (numberp(x) && (!f64p(x)) && (x >= 0) && (x <= 1048576)) {
        x
    } else if (al_truthy(&(xae_t12_len_sym_p(x))) && tpset.contains_key(string_downcase(x.to_string()))) {
        string_downcase(x.to_string())
    } else {
        None
    }
}

/// Length-indexed vector record #(vn kind elem-display len elem-type) for a declared `(vec T L)` / `(f64-vec L)`,
/// or nil when the length is unusable.
pub fn xae_t12s_vn_sty(kind: String, edisp: Val, lx: Val, tpset: Val, esty: Val) -> Val {
    let l = xae_t12s_len_slot(lx, tpset);
    if l.is_none() {
        None
    } else {
        vec![sym("vn"), kind, edisp, l, esty]
    }
}

/// Static type of an annotation: `sym`, a closed singleton set, a length-indexed or unindexed vector, a typed
/// actor handle or a typed list, after resolving its outer alias layers; every other annotation is unknown (nil).
pub fn xae_t12s_ety_sty(te: Val, smap: Val, tpset: Val) -> Val {
    let et = xae_t12s_resolve(te, smap, tpset, 32);
    let nm = xae_t12s_nm(et);
    if (!nm.is_none()) {
        if ((nm == "sym") || (nm == "symbol")) {
            vec![sym("sym")]
        } else if (nm == "vec") {
            vec![sym("bare"), "vec", "vec"]
        } else if al_truthy(&(xae_typed_vec_head_p(nm))) {
            vec![sym("bare"), nm, nm]
        } else {
            None
        }
    } else if al_truthy(&(xae_t12_quote_type_p(et))) {
        let s = xae_t12_singleton_name(et);
        if s.is_none() {
            None
        } else {
            vec![sym("syms"), vec![s]]
        }
    } else if (!(pairp(et) && al_truthy(&(xae_case_proper_p(et))))) {
        None
    } else {
        xae_t12s_ety_app(et, xae_t12s_hd(et), smap, tpset)
    }
}

/// Static type of a type constructor application (the parameterized half of `xae-t12s-ety-sty`).
pub fn xae_t12s_ety_app(et: Val, hd: Val, smap: Val, tpset: Val) -> Val {
    let args = tail(et);
    let n = xae_proper_list_len_loop(tail(et), 0);
    if hd.is_none() {
        None
    } else if (hd == "or") {
        let ms = xae_t12_singleton_members(xae_t12s_resolve_all(args, smap, tpset, None), None);
        if ms.is_none() {
            None
        } else {
            vec![sym("syms"), xae_t12s_uniq(ms, None)]
        }
    } else if ((hd == "vec") && (n == 2)) {
        xae_t12s_vn_sty("vec", cons(sym("raw"), head(args)), head(tail(args)), tpset, xae_t12s_ety_sty(head(args), smap, tpset))
    } else if ((hd == "vec") && (n == 1)) {
        vec![sym("bare"), cons(sym("vec"), head(args)), "vec", xae_t12s_ety_sty(head(args), smap, tpset)]
    } else if (al_truthy(&(xae_typed_vec_head_p(hd))) && (n == 1)) {
        xae_t12s_vn_sty(hd, None, head(args), tpset, None)
    } else if ((hd == "pid") && (n == 1)) {
        xae_t12s_wrap(sym("pid"), xae_t12s_ety_sty(head(args), smap, tpset))
    } else if ((hd == "list") && (n == 1)) {
        xae_t12s_wrap(sym("lst"), xae_t12s_ety_sty(head(args), smap, tpset))
    } else {
        xae_t12e_app_sty(et, hd, smap, tpset)
    }
}

/// Substitutes alias type parameters (lowercase name -> argument) throughout an alias body, leaving quoted
/// singletons untouched.
pub fn xae_t12s_subst(e: Val, sub: Val) -> Val {
    if symbolp(e) {
        let k = xae_t12s_nm(e);
        if ((!k.is_none()) && sub.contains_key(k)) {
            sub.get(k)
        } else {
            e
        }
    } else if al_truthy(&(xae_t12_quote_type_p(e))) {
        e
    } else if pairp(e) {
        cons(xae_t12s_subst(head(e), sub), xae_t12s_subst(tail(e), sub))
    } else {
        e
    }
}

/// Pairs alias type parameter names with the arguments of one alias application.
pub fn xae_t12s_sub_map(tps: Val, args: Val, acc: Val) -> Val {
    if ((!pairp(tps)) || (!pairp(args))) {
        acc
    } else {
        xae_t12s_sub_map(tail(tps), tail(args), map_put(acc, head(tps), head(args)))
    }
}

/// Resolves the outer alias layers of an annotation WITHOUT ever raising: an alias applied to the wrong number of
/// arguments, or a chain deeper than `depth` (a cycle), yields nil so the annotation stays unknown and the
/// evaluator's own validation reports it in its usual order. Non-alias heads are returned unchanged.
pub fn xae_t12s_resolve(te: Val, smap: Val, tpset: Val, depth: i64) -> Val {
    if (depth <= 0) {
        None
    } else if symbolp(te) {
        let s = xae_t12s_nm(te);
        if (s.is_none() || tpset.contains_key(s) || al_truthy(&(xae_sym_bang_p(te)))) {
            te
        } else {
            let arec = xae_lookup_alias(s, smap);
            if arec.is_none() {
                te
            } else if (!((al_at(arec, 0)).is_none())) {
                None
            } else {
                xae_t12s_resolve(al_at(arec, 1), smap, tpset, al_wrap((depth - 1)))
            }
        }
    } else if (pairp(te) &&
        al_truthy(&(xae_t12s_nm(head(te)))) &&
        al_truthy(&(xae_case_proper_p(te))) &&
        (!al_truthy(&(xae_sym_bang_p(head(te)))))) {
        let s = xae_t12s_nm(head(te));
        let arec = (if tpset.contains_key(s) { None } else { xae_lookup_alias(s, smap) });
        if arec.is_none() {
            te
        } else if (!(xae_proper_list_len_loop(al_at(arec, 0), 0) == xae_proper_list_len_loop(tail(te), 0))) {
            None
        } else {
            xae_t12s_resolve(xae_t12s_subst(al_at(arec, 1), xae_t12s_sub_map(al_at(arec, 0), tail(te), HashMap::new())), smap, tpset, al_wrap((depth - 1)))
        }
    } else {
        te
    }
}

/// Resolves every member of a type list (an unresolvable member stays nil, so the list is not all singletons).
pub fn xae_t12s_resolve_all(xs: Val, smap: Val, tpset: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        xae_t12s_resolve_all(tail(xs), smap, tpset, cons(xae_t12s_resolve(head(xs), smap, tpset, 32), acc))
    }
}

/// Static type of a surface annotation in a declaration scope (`tpset` holds the header's type parameters).
pub fn xae_t12s_decl_sty(texpr: Val, smap: Val, tpset: Val) -> Val {
    xae_t12s_ety_sty(texpr, smap, tpset)
}

/// Tail-recursively push reversed elements of XS onto STK with space separators for O(N) O(1)-stack formatting.
// local
fn xae_t12s_fmt_push_rev(rxs: Val, stk: Val) -> Val {
    if (!pairp(rxs)) {
        stk
    } else {
        let s1 = cons(cons(1, head(rxs)), stk);
        let s2 = (if pairp(tail(rxs)) { cons(cons(0, " "), s1) } else { s1 });
        xae_t12s_fmt_push_rev(tail(rxs), s2)
    }
}

/// Iterative O(N) chunk builder for `xae-t12s-fmt`: work items are `(0 . literal-str)` or `(1 . type-expr)`.
// local
fn xae_t12s_fmt_work(stk: Val, acc: Val) -> String {
    if (!pairp(stk)) {
        bytes_concat(reverse(acc))
    } else {
        let item = head(stk);
        let rem = tail(stk);
        if (head(item) == 0) {
            xae_t12s_fmt_work(rem, cons(tail(item), acc))
        } else {
            let t0 = tail(item);
            if al_truthy(&(xae_t12_quote_type_p(t0))) {
                xae_t12s_fmt_work(rem, cons(string_downcase(xae_format_sexp(head(tail(t0)))), cons("'", acc)))
            } else if symbolp(t0) {
                let s = if t0.is_none() {
                    "nil"
                } else {
                    {
                        let d = string_downcase(t0.to_string());
                        if (d == "!pure") {
                            "()"
                        } else {
                            d
                        }
                    }
                };
                xae_t12s_fmt_work(rem, cons(s, acc))
            } else if (!(pairp(t0) && al_truthy(&(xae_case_proper_p(t0))))) {
                xae_t12s_fmt_work(rem, cons(string_downcase(xae_format_sexp(t0)), acc))
            } else if ((xae_t12s_hd(t0) == "fn") &&
                (xae_proper_list_len_loop(t0, 0) == 4) &&
                al_truthy(&(xae_t12s_pure_eff_p(nth(3, t0))))) {
                xae_t12s_fmt_work(xae_t12s_fmt_push_rev(vec![nth(2, t0), head(tail(t0)), head(t0)], cons(cons(0, ")"), rem)), cons("(", acc))
            } else {
                xae_t12s_fmt_work(xae_t12s_fmt_push_rev(reverse(t0), cons(cons(0, ")"), rem)), cons("(", acc))
            }
        }
    }
}

/// Space-separated display of a list of type expressions.
pub fn xae_t12s_fmt_list(xs: Val, acc: String) -> String {
    let joined = xae_t12s_fmt_work(xae_t12s_fmt_push_rev(reverse(xs), None), None);
    if (acc == "") {
        joined
    } else if (joined == "") {
        acc
    } else {
        concat(acc, " ", joined)
    }
}

/// True for an effect clause that constrains nothing (`!pure` or `()`), which the compiler's display omits.
pub fn xae_t12s_pure_eff_p(x: Val) -> bool {
    (x.is_none() || (xae_t12s_nm(x) == "!pure"))
}

/// Compiler-style display of a type expression: lowercase names, `'s` singletons, `()` for a `!pure` effect
/// argument and no effect clause on a pure `fn` type, so diagnostics read like the compiler's.
pub fn xae_t12s_fmt(t0: Val) -> String {
    xae_t12s_fmt_work(vec![cons(1, t0)], None)
}

/// Lazily format a `'bare` display slot (string or deferred `(vec . elem-ast)`).
// local
fn xae_t12s_bare_disp(d: Val) -> String {
    if stringp(d) {
        d
    } else {
        concat("(vec ", xae_t12s_fmt(tail(d)), ")")
    }
}

/// Lazily format a `'vn` element display slot (nil, string, or deferred `(raw . elem-ast)`).
// local
fn xae_t12s_vn_edisp(d: Val) -> Val {
    if d.is_none() {
        None
    } else if stringp(d) {
        d
    } else {
        xae_t12s_fmt(tail(d))
    }
}

/// Display of one length slot: a count, a rigid parameter name, or `_` for an unbound flexible one.
pub fn xae_t12s_len_disp(l: Val) -> String {
    if l.is_none() {
        "_"
    } else if stringp(l) {
        l
    } else {
        l.to_string()
    }
}

/// Display of a length-indexed vector type with an explicit length slot.
pub fn xae_t12s_vn_disp(s: Val, l: Val) -> String {
    let ed = xae_t12s_vn_edisp(al_at(s, 2));
    if ed.is_none() {
        concat("(", al_at(s, 1), " ", xae_t12s_len_disp(l), ")")
    } else {
        concat("(", al_at(s, 1), " ", ed, " ", xae_t12s_len_disp(l), ")")
    }
}

/// Display of a closed singleton member list: `'get` for one member, `(or 'get 'post)` for several.
pub fn xae_t12s_syms_disp(ms: Val) -> String {
    if tail(ms).is_none() {
        concat("'", head(ms))
    } else {
        concat("(or", xae_t12s_syms_join(ms, ""), ")")
    }
}

/// Collect ` 'member` chunks in O(N) time for `xae-t12s-syms-join`.
// local
fn xae_t12s_syms_parts(ms: Val, acc: Val) -> Val {
    if (!pairp(ms)) {
        reverse(acc)
    } else {
        xae_t12s_syms_parts(tail(ms), cons(head(ms), cons(" '", acc)))
    }
}

/// Appends ` 'member` for every singleton member.
pub fn xae_t12s_syms_join(ms: Val, acc: String) -> String {
    if (!pairp(ms)) {
        acc
    } else {
        concat(acc, bytes_concat(xae_t12s_syms_parts(ms, None)))
    }
}

/// Compiler-style display of a static type record.
pub fn xae_t12s_disp(s: Val) -> String {
    let tg = xae_t12s_tag(s);
    if al_eq(tg, sym("sym")) {
        "sym"
    } else if al_eq(tg, sym("syms")) {
        xae_t12s_syms_disp(al_at(s, 1))
    } else if al_eq(tg, sym("vn")) {
        xae_t12s_vn_disp(s, al_at(s, 3))
    } else if al_eq(tg, sym("bare")) {
        xae_t12s_bare_disp(al_at(s, 1))
    } else if al_eq(tg, sym("pid")) {
        concat("(pid ", xae_t12s_disp(al_at(s, 1)), ")")
    } else if al_eq(tg, sym("lst")) {
        concat("(list ", xae_t12s_disp(al_at(s, 1)), ")")
    } else {
        "any"
    }
}

/// Display of the source type when it cannot flow into closed singleton members `tms`, or nil when it flows (or
/// is unknown): a plain `sym` never narrows to a singleton, and a set with an extra member is refused whole.
pub fn xae_t12s_sym_bad(tms: Val, s: Val) -> Val {
    let tg = xae_t12s_tag(s);
    if al_eq(tg, sym("sym")) {
        "sym"
    } else if (al_eq(tg, sym("syms")) && (!(al_truthy(&(xae_t12s_subset_p(al_at(s, 1), tms)))))) {
        xae_t12s_disp(s)
    } else {
        None
    }
}

/// Join of two branch types: equal types stay, two singleton sets form their union, a singleton set and `sym`
/// widen to `sym`, and two nominal effect types of one struct (or two function references) union their effect lower
/// bounds, as the compiler's covariant effect join does; every other pairing is unknown.
pub fn xae_t12s_join(a: Val, b: Val) -> Val {
    let ta = xae_t12s_tag(a);
    let tb = xae_t12s_tag(b);
    if (ta.is_none() || tb.is_none()) {
        None
    } else if (a == b) {
        a
    } else if (al_eq(ta, sym("bare")) &&
        al_eq(tb, sym("bare")) &&
        (al_at(a, 2) == al_at(b, 2)) &&
        (xae_t12s_bare_disp(al_at(a, 1)) == xae_t12s_bare_disp(al_at(b, 1)))) {
        a
    } else if (al_eq(ta, sym("syms")) && al_eq(tb, sym("syms"))) {
        vec![sym("syms"), xae_t12s_uniq(append(al_at(a, 1), al_at(b, 1)), None)]
    } else if (al_eq(ta, sym("syms")) && al_eq(tb, sym("sym"))) {
        b
    } else if (al_eq(ta, sym("sym")) && al_eq(tb, sym("syms"))) {
        a
    } else if (al_eq(ta, sym("nom")) && al_eq(tb, sym("nom")) && (al_at(a, 1) == al_at(b, 1))) {
        vec![sym("nom"), al_at(a, 1), xae_t12e_union(al_at(a, 2), al_at(b, 2))]
    } else if (al_eq(ta, sym("fnref")) && al_eq(tb, sym("fnref"))) {
        vec![sym("fnref"), xae_t12e_union(al_at(a, 1), al_at(b, 1))]
    } else {
        None
    }
}

/// True when a type mentions a header length parameter by name (as opposed to a literal count) anywhere.
pub fn xae_t12s_has_var_p(s: Val) -> bool {
    let tg = xae_t12s_tag(s);
    if al_eq(tg, sym("vn")) {
        stringp(al_at(s, 3))
    } else if (al_eq(tg, sym("pid")) || al_eq(tg, sym("lst"))) {
        xae_t12s_has_var_p(al_at(s, 1))
    } else {
        None
    }
}

/// Length-mismatch clause the compiler appends to an argument error (`length mismatch: n vs 2` when a rigid
/// parameter is involved, `vector length mismatch: expected 2, got 3` for two counts).
pub fn xae_t12s_len_msg(want: Val, got: Val) -> String {
    if (stringp(want) || stringp(got)) {
        concat("length mismatch: ", xae_t12s_len_disp(want), " vs ", xae_t12s_len_disp(got))
    } else {
        concat("vector length mismatch: expected ", xae_t12s_len_disp(want), ", got ", xae_t12s_len_disp(got))
    }
}

/// Flow of one argument type `s` into length-indexed parameter `p` under the call's flexible length bindings.
/// Returns (values error-text-or-nil bindings): an unindexed vector of the same kind is refused, and a length
/// that disagrees with the parameter's literal or already-bound flexible length is a mismatch.
pub fn xae_t12s_vn_arg(p: Val, s: Val, binds: Val) -> Val {
    let tg = xae_t12s_tag(s);
    let pl = al_at(p, 3);
    if (al_eq(tg, sym("bare")) && (al_at(s, 2) == al_at(p, 1))) {
        (concat("expected ", xae_t12s_vn_disp(p, (if stringp(pl) { binds.get(pl) } else { pl })), ", got ", xae_t12s_bare_disp(al_at(s, 1))), binds)
    } else if (al_eq(tg, sym("vn")) && (al_at(s, 1) == al_at(p, 1))) {
        let cur = (if stringp(pl) { binds.get(pl) } else { pl });
        let sl = al_at(s, 3);
        if cur.is_none() {
            (None, map_put(binds, pl, sl))
        } else if (cur == sl) {
            (None, binds)
        } else {
            (concat("expected ", xae_t12s_vn_disp(p, cur), ", got ", xae_t12s_disp(s), "; ", xae_t12s_len_msg(cur, sl)), binds)
        }
    } else {
        (None, binds)
    }
}

/// Error text when a returned type `s` cannot flow into declared return type `r`, else nil. Inside its own
/// definition a length parameter is rigid, so only the identical length (or count) is accepted.
pub fn xae_t12s_ret_bad(r: Val, s: Val) -> Val {
    let tr = xae_t12s_tag(r);
    let ts = xae_t12s_tag(s);
    if al_eq(tr, sym("syms")) {
        let bad = xae_t12s_sym_bad(al_at(r, 1), s);
        if bad.is_none() {
            None
        } else {
            concat("expected ", xae_t12s_disp(r), ", got ", bad)
        }
    } else if (!(al_eq(tr, sym("vn")))) {
        None
    } else if (al_eq(ts, sym("bare")) && (al_at(s, 2) == al_at(r, 1))) {
        concat("expected ", xae_t12s_disp(r), ", got ", xae_t12s_bare_disp(al_at(s, 1)))
    } else if (al_eq(ts, sym("vn")) && (al_at(s, 1) == al_at(r, 1)) && (!(al_at(s, 3) == al_at(r, 3)))) {
        concat("expected ", xae_t12s_disp(r), ", got ", xae_t12s_disp(s))
    } else {
        None
    }
}

/// True when a parameter list is not a fixed positional list (an `&rest`-style marker or a dotted tail), so
/// positional argument checks are skipped for it.
pub fn xae_t12s_variadic_p(ps: Val) -> bool {
    if ps.is_none() {
        None
    } else if (!pairp(ps)) {
        true
    } else if (symbolp(head(ps)) &&
        (!head(ps).is_none()) &&
        (head(ps).to_string().len() > 0) &&
        (al_at(head(ps).to_string(), 0) == 38)) {
        true
    } else {
        xae_t12s_variadic_p(tail(ps))
    }
}

/// Static types of a parameter list's annotations in positional order (nil for an untyped parameter).
pub fn xae_t12s_param_stys(ps: Val, smap: Val, tpset: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        let p = head(ps);
        xae_t12s_param_stys(tail(ps), smap, tpset, cons(
            if (pairp(p) && pairp(tail(p))) {
                xae_t12s_decl_sty(head(tail(p)), smap, tpset)
            } else {
                None
            },
            acc
        ))
    }
}

/// Declared return annotation following `->` at the head of a definition tail, or nil.
pub fn xae_t12s_ret_texpr(rest: Val) -> Val {
    if (pairp(rest) && (xae_t12s_nm(head(rest)) == "->") && pairp(tail(rest))) {
        head(tail(rest))
    } else {
        None
    }
}

/// Static type of a declared return annotation. The evaluator reads a 2-element `(T pred)` whose second element
/// is a predicate (it mentions `result` or has a predicate head) as a return contract, not a type application,
/// so such an annotation is left unknown here; nil when absent.
pub fn xae_t12s_ret_sty(rt: Val, smap: Val, tpset: Val) -> Val {
    if (rt.is_none() || al_truthy(&(xae_t12s_ret_contract_p(rt)))) {
        None
    } else {
        xae_t12s_decl_sty(rt, smap, tpset)
    }
}

/// True for a 2-element return annotation the evaluator reads as a `(T pred)` return contract.
pub fn xae_t12s_ret_contract_p(rt: Val) -> bool {
    if pairp(rt) {
        if (xae_proper_list_len_loop(rt, 0) == 2) {
            if (xae_t12s_nm(head(tail(rt))) == "result") {
                true
            } else {
                if pairp(head(tail(rt))) {
                    al_or(xae_ret_mentions_result_p(head(tail(rt))), || xae_ret_pred_head_p(head(tail(rt))))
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

/// Signature record #(tpset param-types return-type arity raw-param-annotations) of one top-level definition, or
/// `dup` for a definition whose parameter list is not positional.
pub fn xae_t12s_sig(f: Val, smap: Val) -> Val {
    let hinfo = xae_parse_fn_hdr(head(tail(f)));
    let tpset = al_at(hinfo, 2);
    let ps = nth(2, f);
    let rt = xae_t12s_ret_texpr(tail(tail(tail(f))));
    if al_truthy(&(xae_t12s_variadic_p(ps))) {
        sym("dup")
    } else {
        vec![
            tpset,
            xae_t12s_param_stys(ps, smap, tpset, None),
            xae_t12s_ret_sty(rt, smap, tpset),
            xae_proper_list_len_loop(ps, 0),
            xae_t12_raw_param_tys(ps, None)
        ]
    }
}

/// True for the four function definition heads.
pub fn xae_t12s_def_head_p(hn: Val) -> bool {
    ((hn == "def") || ((hn == "def-") || ((hn == "defun") || (hn == "defun-local"))))
}

/// Name a definition form binds, or nil when its header is malformed.
pub fn xae_t12s_def_name(f: Val) -> Val {
    if (pairp(tail(f)) && pairp(tail(tail(f)))) {
        let h = head(tail(f));
        if al_truthy(&(xae_t12s_nm(h))) {
            xae_t12s_nm(h)
        } else if pairp(h) {
            xae_t12s_nm(head(h))
        } else {
            None
        }
    } else {
        None
    }
}

/// Counts every definition name anywhere in the program (nested bodies, `impl` blocks and data included), so a
/// name bound more than once is never checked against one of its signatures.
pub fn xae_t12s_count_defs(stk: Val, acc: Val) -> Val {
    if (!pairp(stk)) {
        acc
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if (!pairp(x)) {
            xae_t12s_count_defs(rem, acc)
        } else if (al_truthy(&(xae_t12s_def_head_p(xae_t12s_hd(x)))) && (!xae_t12s_def_name(x).is_none())) {
            let nm = xae_t12s_def_name(x);
            xae_t12s_count_defs(cons(tail(x), rem), map_put(acc, nm, al_wrap((1 + al_map_get_or(acc, nm, 0)))))
        } else if ((xae_t12s_hd(x) == "data") && pairp(tail(x))) {
            xae_t12s_count_defs(rem, xae_t12s_count_variants(tail(tail(x)), acc))
        } else {
            xae_t12s_count_defs(cons(head(x), cons(tail(x), rem)), acc)
        }
    }
}

/// Counts the constructor name of every variant of a `data` form like a definition, so a struct constructor
/// signature never stands in for a same-named ADT constructor.
pub fn xae_t12s_count_variants(vs: Val, acc: Val) -> Val {
    if (!pairp(vs)) {
        acc
    } else {
        let nm = (if pairp(head(vs)) { xae_t12s_nm(head(head(vs))) } else { xae_t12s_nm(head(vs)) });
        xae_t12s_count_variants(tail(vs), (if nm.is_none() { acc } else { map_put(acc, nm, al_wrap((1 + al_map_get_or(acc, nm, 0)))) }))
    }
}

/// Collects the signature of every top-level definition (inside `progn`, `module` and `__xa_mod_top` wrappers).
pub fn xae_t12s_collect(forms: Val, smap: Val, counts: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        let hn = xae_t12s_hd(f);
        if (((hn == "progn") || (hn == "module")) && al_truthy(&(xae_case_proper_p(f)))) {
            xae_t12s_collect(tail(forms), smap, counts, xae_t12s_collect(tail(f), smap, counts, acc))
        } else if ((hn == "__xa_mod_top") && (xae_proper_list_len_loop(f, 0) >= 3)) {
            xae_t12s_collect(tail(forms), smap, counts, xae_t12s_collect(vec![nth(2, f)], smap, counts, acc))
        } else if (al_truthy(&(xae_t12s_def_head_p(hn))) && (!xae_t12s_def_name(f).is_none())) {
            let nm = xae_t12s_def_name(f);
            xae_t12s_collect(tail(forms), smap, counts, map_put(acc, nm, (if (al_map_get_or(counts, nm, 0) > 1) { sym("dup") } else { xae_t12s_sig(f, smap) })))
        } else {
            xae_t12s_collect(tail(forms), smap, counts, acc)
        }
    }
}

/// Context record: #(enclosing-function-name-or-nil tpset fsigs smap def-counts effmap). A nil name (top-level code) disables checks.
pub fn xae_t12s_cx_fn(cx: Val) -> Val {
    al_at(cx, 0)
}

/// Header type parameters in scope.
pub fn xae_t12s_cx_tps(cx: Val) -> Val {
    al_at(cx, 1)
}

/// Collected top-level signatures.
pub fn xae_t12s_cx_sigs(cx: Val) -> Val {
    al_at(cx, 2)
}

/// Declaration map for alias expansion.
pub fn xae_t12s_cx_smap(cx: Val) -> Val {
    al_at(cx, 3)
}

/// Definition name -> number of definitions of that name anywhere in the program.
pub fn xae_t12s_cx_counts(cx: Val) -> Val {
    al_at(cx, 4)
}

/// Top-level function name -> lower bound on the effects its body performs (`xa_eval_t12e.aln`).
pub fn xae_t12s_cx_effmap(cx: Val) -> Val {
    al_at(cx, 5)
}

/// Usable signature of an unshadowed call head with `argc` arguments, or nil.
pub fn xae_t12s_call_sig(hn: Val, args: Val, env: Val, cx: Val) -> Val {
    if env.contains_key(hn) {
        None
    } else {
        let sig = xae_t12s_cx_sigs(cx).get(hn);
        if (vecp(sig) && (al_at(sig, 3) == xae_proper_list_len_loop(args, 0))) {
            sig
        } else {
            None
        }
    }
}

/// True when an unshadowed builtin head is in effect: no local binding and no user definition of that name.
pub fn xae_t12s_bi_p(hn: Val, env: Val, cx: Val) -> bool {
    ((!env.contains_key(hn)) && (!xae_t12s_cx_sigs(cx).contains_key(hn)))
}

/// Element count of a literal list argument (`nil`, `'(...)`, an unshadowed `(list ...)`), mirroring the
/// compiler's `xa-gtyp-lit-list-len`, or nil.
pub fn xae_t12s_lit_list_len(x: Val, env: Val, cx: Val) -> Val {
    if x.is_none() {
        0
    } else if (!pairp(x)) {
        None
    } else if al_truthy(&(xae_t12_quote_type_p(x))) {
        let q = head(tail(x));
        if q.is_none() {
            0
        } else if (pairp(q) && al_truthy(&(xae_case_proper_p(q)))) {
            xae_proper_list_len_loop(q, 0)
        } else {
            None
        }
    } else if ((xae_t12s_hd(x) == "list") &&
        al_truthy(&(xae_case_proper_p(x))) &&
        al_truthy(&(xae_t12s_bi_p("list", env, cx)))) {
        xae_proper_list_len_loop(tail(x), 0)
    } else {
        None
    }
}

/// Packed kind constructed by a 1-argument `<kind>-from-list`, or nil.
pub fn xae_t12s_fromlist_kind(hn: String) -> Val {
    let n = hn.len();
    if ((n > 10) &&
        ((&hn[al_wrap((n - 10))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "-from-list") &&
        al_truthy(&(xae_typed_vec_head_p((&hn[0..al_wrap((n - 10))] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))) {
        (&hn[0..al_wrap((n - 10))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        None
    }
}

/// Packed kind constructed by a 2-argument `<kind>-make`, or nil.
pub fn xae_t12s_make_kind(hn: String) -> Val {
    let n = hn.len();
    if ((n > 5) &&
        ((&hn[al_wrap((n - 5))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "-make") &&
        al_truthy(&(xae_typed_vec_head_p((&hn[0..al_wrap((n - 5))] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))) {
        (&hn[0..al_wrap((n - 5))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        None
    }
}

/// Packed kind of a length-preserving elementwise builtin, whose result has its first argument's length.
pub fn xae_t12s_keeplen_kind(hn: String) -> Val {
    if ((hn == "f64-vec-add") || (hn == "f64-vec-mul") || (hn == "f64-vec-scale")) {
        "f64-vec"
    } else if ((hn == "f32-vec-add") || (hn == "f32-vec-scale")) {
        "f32-vec"
    } else if (hn == "i32-vec-add") {
        "i32-vec"
    } else {
        None
    }
}

/// Type of a packed-vector builtin result: a literal length infers `(kind N)`, a non-literal one the unindexed
/// kind, and an elementwise op keeps its first argument's length; nil for every other call.
pub fn xae_t12s_packed_sty(hn: Val, args: Val, env: Val, cx: Val) -> Val {
    let n = xae_proper_list_len_loop(args, 0);
    let fk = xae_t12s_fromlist_kind(hn);
    let mk = xae_t12s_make_kind(hn);
    let kk = xae_t12s_keeplen_kind(hn);
    if ((!fk.is_none()) && (n == 1)) {
        let l = xae_t12s_lit_list_len(head(args), env, cx);
        if ((!l.is_none()) && (l <= 1048576)) {
            vec![sym("vn"), fk, None, l]
        } else {
            vec![sym("bare"), fk, fk]
        }
    } else if ((!mk.is_none()) && (n == 2)) {
        let l = head(args);
        if (numberp(l) && (!f64p(l)) && (l >= 0) && (l <= 1048576)) {
            vec![sym("vn"), mk, None, l]
        } else if al_truthy(&(xae_t21_maybe_len_expr_p(l))) {
            None
        } else {
            vec![sym("bare"), mk, mk]
        }
    } else if ((!kk.is_none()) && (n == 2)) {
        let s0 = xae_t12s_sty(head(args), env, cx);
        if (al_eq(xae_t12s_tag(s0), sym("vn")) && (al_at(s0, 1) == kk)) {
            vec![sym("vn"), kk, None, al_at(s0, 3)]
        } else {
            None
        }
    } else {
        None
    }
}

/// Flexible length bindings a call establishes, ignoring mismatches (the walker reports those).
pub fn xae_t12s_call_binds(pstys: Val, args: Val, env: Val, cx: Val, binds: Val) -> Val {
    if ((!pairp(pstys)) || (!pairp(args))) {
        binds
    } else {
        let p = head(pstys);
        if al_eq(xae_t12s_tag(p), sym("vn")) {
            let (_err, b2) = xae_t12s_vn_arg(p, xae_t12s_sty(head(args), env, cx), binds);
            xae_t12s_call_binds(tail(pstys), tail(args), env, cx, b2)
        } else {
            xae_t12s_call_binds(tail(pstys), tail(args), env, cx, binds)
        }
    }
}

/// Result type of a call to a user definition: its declared return type, with a returned length parameter
/// resolved through the call's bindings; a type that still mentions a parameter is unknown, and so is a declared
/// `any` result (the compiler types such a call from the definition's body, not as gradual `any`).
pub fn xae_t12s_call_ret(sig: Val, args: Val, env: Val, cx: Val) -> Val {
    let r = al_at(sig, 2);
    if al_eq(xae_t12s_tag(r), sym("any")) {
        None
    } else if (!al_truthy(&(xae_t12s_has_var_p(r)))) {
        r
    } else if (al_eq(xae_t12s_tag(r), sym("vn")) && stringp(al_at(r, 3))) {
        let l = (xae_t12s_call_binds(al_at(sig, 1), args, env, cx, HashMap::new())).get(al_at(r, 3));
        if l.is_none() {
            None
        } else {
            vec![sym("vn"), al_at(r, 1), al_at(r, 2), l]
        }
    } else {
        None
    }
}

/// Common element type of a homogeneous `(list ...)` literal, or nil when any element differs or is unknown: the
/// compiler keeps a heterogeneous literal's element types positionally, so `car` of one is its FIRST element's
/// type, never a join of all of them.
pub fn xae_t12s_join_all(xs: Val, env: Val, cx: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        acc
    } else if (acc == xae_t12s_sty(head(xs), env, cx)) {
        xae_t12s_join_all(tail(xs), env, cx, acc)
    } else {
        None
    }
}

/// Last element of a non-empty proper list.
pub fn xae_t12s_last(xs: Val) -> Val {
    if pairp(tail(xs)) {
        xae_t12s_last(tail(xs))
    } else {
        head(xs)
    }
}

/// Static type of a compound expression with an unshadowed symbol head.
pub fn xae_t12s_sty_form(hn: String, args: Val, env: Val, cx: Val) -> Val {
    let sig = xae_t12s_call_sig(hn, args, env, cx);
    if (!sig.is_none()) {
        xae_t12s_call_ret(sig, args, env, cx)
    } else if xae_t12s_cx_sigs(cx).contains_key(hn) {
        None
    } else if (hn == "if") {
        if (pairp(args) && pairp(tail(args)) && pairp(tail(tail(args)))) {
            xae_t12s_join(xae_t12s_sty(head(tail(args)), xae_t12s_narrow(head(args), true, env, cx), cx), xae_t12s_sty(nth(2, args), xae_t12s_narrow(head(args), None, env, cx), cx))
        } else {
            None
        }
    } else if (hn == "progn") {
        if pairp(args) {
            xae_t12s_sty(xae_t12s_last(args), env, cx)
        } else {
            None
        }
    } else if (hn == "cond") {
        xae_t12s_cond_sty(args, env, cx, None)
    } else if ((hn == "let") || (hn == "let*")) {
        if (pairp(args) && pairp(tail(args))) {
            xae_t12s_sty(xae_t12s_last(tail(args)), xae_t12s_let_env(hn, head(args), env, cx), cx)
        } else {
            None
        }
    } else if ((hn == "list") && pairp(args)) {
        let l = xae_t12s_wrap(sym("lst"), xae_t12s_join_all(tail(args), env, cx, xae_t12s_sty(head(args), env, cx)));
        if l.is_none() {
            xae_t12e_lit_sty(hn, args, env, cx)
        } else {
            l
        }
    } else if ((hn == "car") && pairp(args) && tail(args).is_none()) {
        let s = xae_t12s_sty(head(args), env, cx);
        if al_eq(xae_t12s_tag(s), sym("lst")) {
            al_at(s, 1)
        } else {
            None
        }
    } else if (hn == "lambda") {
        xae_t12e_lambda_sty(args, env, cx)
    } else if (hn == "vec") {
        xae_t12e_lit_sty(hn, args, env, cx)
    } else {
        let c = xae_t12e_ctor_sty(hn, args, env, cx);
        if c.is_none() {
            xae_t12s_packed_sty(hn, args, env, cx)
        } else {
            c
        }
    }
}

/// True for a `cond` test that always holds: an unshadowed `t` or `else`, or a number or string literal.
pub fn xae_t12s_uncond_p(c: Val, env: Val) -> bool {
    (
        numberp(c) ||
        (
            stringp(c) ||
            (
                (al_eq(c, true) || ((xae_t12s_nm(c) == "t") || (xae_t12s_nm(c) == "else"))) &&
                (!env.contains_key(xae_t12s_nm(c)))
            )
        )
    )
}

/// Join of the returned arms of a `cond` up to its first unconditional clause, narrowing each arm by its test and
/// later arms by the negation of earlier ones; unknown when no unconditional clause ends it (the value may be nil).
pub fn xae_t12s_cond_sty(cls: Val, env: Val, cx: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        None
    } else if (!(pairp(head(cls)) && pairp(tail(head(cls))))) {
        None
    } else {
        let cl = head(cls);
        let s = xae_t12s_sty(xae_t12s_last(tail(cl)), xae_t12s_narrow(head(cl), true, env, cx), cx);
        let j = (if acc.is_none() { s } else { xae_t12s_join(acc, s) });
        if j.is_none() {
            None
        } else if al_truthy(&(xae_t12s_uncond_p(head(cl), env))) {
            j
        } else {
            xae_t12s_cond_sty(tail(cls), xae_t12s_narrow(head(cl), None, env, cx), cx, j)
        }
    }
}

/// Static type of an expression under scope `env` (lowercase name -> type or nil), or nil when unknown.
pub fn xae_t12s_sty(e: Val, env: Val, cx: Val) -> Val {
    if symbolp(e) {
        if e.is_none() {
            None
        } else if env.contains_key(string_downcase(e.to_string())) {
            env.get(string_downcase(e.to_string()))
        } else {
            xae_t12e_sym_sty(string_downcase(e.to_string()), cx)
        }
    } else if (!pairp(e)) {
        None
    } else if (al_truthy(&(xae_t12_quote_type_p(e))) && (!env.contains_key("quote"))) {
        let s = xae_t12_singleton_name(e);
        if s.is_none() {
            None
        } else {
            vec![sym("syms"), vec![s]]
        }
    } else {
        let hn = xae_t12s_hd(e);
        if (hn.is_none() || env.contains_key(hn)) {
            None
        } else {
            xae_t12s_sty_form(hn, tail(e), env, cx)
        }
    }
}

/// Forgets the static type of every scoped name an expression mentions (names it never binds are left alone),
/// the conservative fallback for a test this audit does not model: the compiler may narrow those names there.
pub fn xae_t12s_drop_mentioned(stk: Val, env: Val) -> Val {
    if ((!pairp(stk)) || (env.len() == 0)) {
        env
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            let k = xae_t12s_nm(x);
            xae_t12s_drop_mentioned(rem, (if ((!k.is_none()) && (!env.get(k).is_none())) { map_put(env, k, None) } else { env }))
        } else if pairp(x) {
            xae_t12s_drop_mentioned(cons(head(x), cons(tail(x), rem)), env)
        } else if vecp(x) {
            xae_t12s_drop_mentioned(append(xae_vec_to_list(x, 0, x.len(), None), rem), env)
        } else {
            xae_t12s_drop_mentioned(rem, env)
        }
    }
}

/// Marks a scope as possibly unreachable: the compiler may prove a branch dead (its narrowed local becomes the
/// bottom type) and then accepts anything there, so every check under a marked scope is skipped. The key is a
/// string no source symbol can spell.
pub fn xae_t12s_dead(env: Val) -> Val {
    map_put(env, " dead", true)
}

/// True when a scope is marked possibly unreachable.
pub fn xae_t12s_dead_p(env: Val) -> bool {
    env.contains_key(" dead")
}

/// True when an expression mentions any name bound in the local scope (a parameter or binder of any type).
pub fn xae_t12s_mentions_local_p(stk: Val, env: Val) -> bool {
    if ((!pairp(stk)) || (env.len() == 0)) {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            if ((!x.is_none()) && env.contains_key(string_downcase(x.to_string()))) {
                true
            } else {
                xae_t12s_mentions_local_p(rem, env)
            }
        } else if pairp(x) {
            xae_t12s_mentions_local_p(cons(head(x), cons(tail(x), rem)), env)
        } else if vecp(x) {
            xae_t12s_mentions_local_p(append(xae_vec_to_list(x, 0, x.len(), None), rem), env)
        } else {
            xae_t12s_mentions_local_p(rem, env)
        }
    }
}

/// Narrowing of a local through `(eq x 's)` / `(equal x 's)`, mirroring the compiler's `xa-sym-narrow-eq`: the
/// true branch keeps only `'s`, the false branch drops it from a closed set, and a plain `sym` becomes `'s` on the
/// true branch only. A branch the test proves unreachable is marked dead, as is either branch of a test on a local
/// whose type this audit does not track (a nullable or otherwise unmodeled closed set may make it dead).
pub fn xae_t12s_narrow_eq(c: Val, pol: bool, env: Val) -> Val {
    let pr = xae_t12_eq_pair(tail(c));
    if pr.is_none() {
        if al_truthy(&(xae_t12s_mentions_local_p(vec![c], env))) {
            xae_t12s_dead(env)
        } else {
            env
        }
    } else if (!env.contains_key(head(pr))) {
        env
    } else {
        let k = head(pr);
        let nm = tail(pr);
        let ty = env.get(k);
        let tg = xae_t12s_tag(ty);
        if ty.is_none() {
            xae_t12s_dead(env)
        } else if al_eq(tg, sym("sym")) {
            if al_truthy(&(pol)) {
                map_put(env, k, vec![sym("syms"), vec![nm]])
            } else {
                env
            }
        } else if (al_eq(tg, sym("syms")) && al_truthy(&(pol))) {
            if al_truthy(&(xae_t12_mem_p(nm, al_at(ty, 1)))) {
                map_put(env, k, vec![sym("syms"), vec![nm]])
            } else {
                xae_t12s_dead(env)
            }
        } else if al_eq(tg, sym("syms")) {
            let rest = xae_t12_drop_mem(nm, al_at(ty, 1), None);
            if rest.is_none() {
                xae_t12s_dead(env)
            } else {
                map_put(env, k, vec![sym("syms"), rest])
            }
        } else {
            map_put(env, k, None)
        }
    }
}

/// Comparison builtins: their result says nothing about any argument's type, so the compiler never narrows on them.
pub fn xae_t12s_cmp_head_p(hn: String) -> bool {
    (
        (hn == "<") ||
        (
            (hn == ">") ||
            (
                (hn == "<=") ||
                (
                    (hn == ">=") ||
                    (
                        (hn == "=") ||
                        (
                            (hn == "fx<") ||
                            (
                                (hn == "fx>") ||
                                (
                                    (hn == "fx<=") ||
                                    (
                                        (hn == "fx>=") ||
                                        (
                                            (hn == "fx=") ||
                                            ((hn == "f64<") || ((hn == "f64>") || ((hn == "f64<=") || ((hn == "f64>=") || (hn == "f64=")))))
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

/// True for a test the compiler cannot narrow on: a comparison, or a call to a local or user-defined function
/// (only builtin type predicates, `null`, equality and generated struct/ADT predicates narrow).
pub fn xae_t12s_inert_test_p(hn: String, env: Val, cx: Val) -> bool {
    if env.contains_key(hn) {
        true
    } else {
        (if xae_t12s_cx_sigs(cx).contains_key(hn) { true } else { xae_t12s_cmp_head_p(hn) })
    }
}

/// Collect the proper prefix of `cs` in reverse order into `acc` without crashing on improper lists.
// local
fn xae_t12s_rev_prefix(cs: Val, acc: Val) -> Val {
    if (!pairp(cs)) {
        acc
    } else {
        xae_t12s_rev_prefix(tail(cs), cons(head(cs), acc))
    }
}

/// Push reversed operand list `rcs` onto `stk` tagged with polarity `pol`.
// local
fn xae_t12s_push_pol(rcs: Val, pol: bool, stk: Val) -> Val {
    if rcs.is_none() {
        stk
    } else {
        xae_t12s_push_pol(tail(rcs), pol, cons(cons(head(rcs), pol), stk))
    }
}

/// Explicit-stack worker narrowing a branch scope across `eq`/`equal`, `not`, `and`, `or`, and inert/constant tests.
// local
fn xae_t12s_narrow_work(stk: Val, env: Val, cx: Val) -> Val {
    if (stk.is_none() || al_truthy(&(xae_t12s_dead_p(env)))) {
        env
    } else {
        let c = head(head(stk));
        let pol = tail(head(stk));
        let rest = tail(stk);
        let hn = xae_t12s_hd(c);
        if c.is_none() {
            xae_t12s_narrow_work(rest, (if al_truthy(&(pol)) { xae_t12s_dead(env) } else { env }), cx)
        } else if symbolp(c) {
            xae_t12s_narrow_work(rest, (if env.contains_key(string_downcase(c.to_string())) { xae_t12s_drop_mentioned(vec![c], env) } else { (if al_truthy(&(pol)) { env } else { xae_t12s_dead(env) }) }), cx)
        } else if (!pairp(c)) {
            xae_t12s_narrow_work(rest, (if al_truthy(&(pol)) { env } else { xae_t12s_dead(env) }), cx)
        } else if hn.is_none() {
            xae_t12s_narrow_work(rest, xae_t12s_dead(env), cx)
        } else if al_truthy(&(xae_t12s_inert_test_p(hn, env, cx))) {
            xae_t12s_narrow_work(rest, xae_t12s_drop_mentioned(vec![c], env), cx)
        } else if ((hn == "eq") || (hn == "equal")) {
            xae_t12s_narrow_work(rest, xae_t12s_narrow_eq(c, pol, env), cx)
        } else if ((hn == "not") && pairp(tail(c)) && tail(tail(c)).is_none()) {
            xae_t12s_narrow_work(cons(cons(head(tail(c)), (!al_truthy(&(pol)))), rest), env, cx)
        } else if ((hn == "and") && al_truthy(&(pol))) {
            xae_t12s_narrow_work(xae_t12s_push_pol(xae_t12s_rev_prefix(tail(c), None), true, rest), env, cx)
        } else if ((hn == "or") && (!al_truthy(&(pol)))) {
            xae_t12s_narrow_work(xae_t12s_push_pol(xae_t12s_rev_prefix(tail(c), None), None, rest), env, cx)
        } else if al_truthy(&(xae_t12s_mentions_local_p(vec![c], env))) {
            xae_t12s_narrow_work(rest, xae_t12s_dead(env), cx)
        } else {
            xae_t12s_narrow_work(rest, env, cx)
        }
    }
}

/// Scope of one branch of a test. `eq`/`equal` against a quoted symbol, `not`, a conjunction on its true branch
/// and a disjunction on its false branch are modeled; an inert test forgets the names it mentions; any other test
/// (a type predicate, `null`, a struct predicate, ...) that mentions a local may prove the branch dead, so the
/// branch is marked dead. A constant test marks its never-taken branch dead.
pub fn xae_t12s_narrow(c: Val, pol: bool, env: Val, cx: Val) -> Val {
    if al_truthy(&(xae_t12s_dead_p(env))) {
        env
    } else {
        xae_t12s_narrow_work(vec![cons(c, pol)], env, cx)
    }
}

/// Binds one parameter or typed binder: a bare name is unknown, `(x T ...)` takes its declared type.
pub fn xae_t12s_bind_param(p: Val, env: Val, cx: Val) -> Val {
    if al_truthy(&(xae_t12s_nm(p))) {
        map_put(env, xae_t12s_nm(p), None)
    } else if (pairp(p) && al_truthy(&(xae_t12s_nm(head(p)))) && pairp(tail(p))) {
        map_put(env, xae_t12s_nm(head(p)), xae_t12s_decl_sty(head(tail(p)), xae_t12s_cx_smap(cx), xae_t12s_cx_tps(cx)))
    } else {
        env
    }
}

/// Scope of a definition's parameters: as `xae-t12s-bind-params`, except that a parameter of a positional parameter
/// list that is untyped or declared `any` is gradual `any` (the compiler types it so; a `let` binder or a return
/// annotated `any` keeps its initializer's type instead), which the effect-claim checks rely on.
pub fn xae_t12s_bind_def_params(ps: Val, env: Val, cx: Val) -> Val {
    if al_truthy(&(xae_t12s_variadic_p(ps))) {
        xae_t12s_bind_params(ps, env, cx)
    } else {
        xae_t12s_bind_def_loop(ps, env, cx)
    }
}

/// Worker of `xae-t12s-bind-def-params`.
pub fn xae_t12s_bind_def_loop(ps: Val, env: Val, cx: Val) -> Val {
    if (!pairp(ps)) {
        env
    } else if al_truthy(&(xae_t12s_nm(head(ps)))) {
        xae_t12s_bind_def_loop(tail(ps), map_put(env, xae_t12s_nm(head(ps)), vec![sym("any")]), cx)
    } else if (pairp(head(ps)) &&
        al_truthy(&(xae_t12s_nm(head(head(ps))))) &&
        pairp(tail(head(ps))) &&
        (xae_t12s_nm(xae_t12s_resolve(head(tail(head(ps))), xae_t12s_cx_smap(cx), xae_t12s_cx_tps(cx), 32)) == "any")) {
        xae_t12s_bind_def_loop(tail(ps), map_put(env, xae_t12s_nm(head(head(ps))), vec![sym("any")]), cx)
    } else {
        xae_t12s_bind_def_loop(tail(ps), xae_t12s_bind_param(head(ps), env, cx), cx)
    }
}

/// Extends a scope with every entry of a parameter or binder list.
pub fn xae_t12s_bind_params(ps: Val, env: Val, cx: Val) -> Val {
    if (!pairp(ps)) {
        env
    } else {
        xae_t12s_bind_params(tail(ps), xae_t12s_bind_param(head(ps), env, cx), cx)
    }
}

/// Type one `let` / `let*` binding gives its name: the declared type when annotated, else the initializer's
/// inferred type (the compiler infers an unannotated `let` binder from its initializer).
pub fn xae_t12s_bnd_ty(b: Val, ienv: Val, cx: Val) -> Val {
    let lhs = head(b);
    if pairp(lhs) {
        if pairp(tail(lhs)) {
            xae_t12s_decl_sty(head(tail(lhs)), xae_t12s_cx_smap(cx), xae_t12s_cx_tps(cx))
        } else {
            None
        }
    } else if pairp(tail(b)) {
        xae_t12s_sty(head(tail(b)), ienv, cx)
    } else {
        None
    }
}

/// Name a `let` binding introduces, or nil.
pub fn xae_t12s_bnd_name(b: Val) -> Val {
    if (!pairp(b)) {
        xae_t12s_nm(b)
    } else if pairp(head(b)) {
        xae_t12s_nm(head(head(b)))
    } else {
        xae_t12s_nm(head(b))
    }
}

/// Scope after a `let` (parallel: initializers see `env0`) or `let*` (sequential) binding list.
pub fn xae_t12s_let_env(hn: Val, bnds: Val, env: Val, cx: Val) -> Val {
    xae_t12s_let_env_loop((hn == "let*"), bnds, env, env, cx)
}

/// Accumulates `let` / `let*` bindings into `env`, typing each initializer in `env0` or the growing scope.
pub fn xae_t12s_let_env_loop(seq: bool, bnds: Val, env0: Val, env: Val, cx: Val) -> Val {
    if (!pairp(bnds)) {
        env
    } else {
        let b = head(bnds);
        let nm = xae_t12s_bnd_name(b);
        xae_t12s_let_env_loop(seq, tail(bnds), env0, if nm.is_none() {
            env
        } else {
            map_put(env, nm, if pairp(b) {
                xae_t12s_bnd_ty(b, (if al_truthy(&(seq)) { env } else { env0 }), cx)
            } else {
                None
            })
        }, cx)
    }
}

/// Binds every symbol of a `match` pattern as an unknown local, so a pattern variable never resolves to an outer
/// binding or a top-level definition of the same name.
pub fn xae_t12s_bind_all_syms(stk: Val, env: Val) -> Val {
    if (!pairp(stk)) {
        env
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            xae_t12s_bind_all_syms(rem, (if x.is_none() { env } else { map_put(env, string_downcase(x.to_string()), None) }))
        } else if pairp(x) {
            xae_t12s_bind_all_syms(cons(head(x), cons(tail(x), rem)), env)
        } else if vecp(x) {
            xae_t12s_bind_all_syms(append(xae_vec_to_list(x, 0, x.len(), None), rem), env)
        } else {
            xae_t12s_bind_all_syms(rem, env)
        }
    }
}

/// Raises the compiler's `Type error in <fn>: <what>` diagnostic.
pub fn xae_t12s_fail(cx: Val, what: String) -> Val {
    xae_raise(concat("Type error in ", xae_t12s_cx_fn(cx), ": ", what))
}

/// Checks each argument of a call to a user definition against its parameter's singleton or length-indexed
/// type, threading the call's flexible length bindings left to right, and against its effect claims.
pub fn xae_t12s_chk_args(callee: Val, pstys: Val, ptes: Val, tps: Val, args: Val, env: Val, cx: Val, binds: Val) -> Val {
    if ((!pairp(pstys)) || (!pairp(args))) {
        true
    } else {
        let p = head(pstys);
        let tg = xae_t12s_tag(p);
        let s = xae_t12s_sty(head(args), env, cx);
        if al_eq(tg, sym("syms")) {
            let bad = xae_t12s_sym_bad(al_at(p, 1), s);
            if bad.is_none() {
                xae_t12e_chk_arg(callee, (if pairp(ptes) { head(ptes) } else { None }), tps, s, cx);
                xae_t12s_chk_args(callee, tail(pstys), (if pairp(ptes) { tail(ptes) } else { None }), tps, tail(args), env, cx, binds)
            } else {
                xae_t12s_fail(cx, concat("argument to ", callee, " expected ", xae_t12s_disp(p), ", got ", bad))
            }
        } else if al_eq(tg, sym("vn")) {
            let (err, b2) = xae_t12s_vn_arg(p, s, binds);
            if err.is_none() {
                xae_t12e_chk_arg(callee, (if pairp(ptes) { head(ptes) } else { None }), tps, s, cx);
                xae_t12s_chk_args(callee, tail(pstys), (if pairp(ptes) { tail(ptes) } else { None }), tps, tail(args), env, cx, b2)
            } else {
                xae_t12s_fail(cx, concat("argument to ", callee, " ", err))
            }
        } else {
            xae_t12e_chk_arg(callee, (if pairp(ptes) { head(ptes) } else { None }), tps, s, cx);
            xae_t12s_chk_args(callee, tail(pstys), (if pairp(ptes) { tail(ptes) } else { None }), tps, tail(args), env, cx, binds)
        }
    }
}

/// Checks `(send p msg)` on a typed actor handle: the protocol of `(pid T)` is invariant, so a message outside
/// a singleton protocol is refused wherever the handle came from.
pub fn xae_t12s_chk_send(args: Val, env: Val, cx: Val) -> Val {
    let ps = xae_t12s_sty(head(args), env, cx);
    if (al_eq(xae_t12s_tag(ps), sym("pid")) && al_eq(xae_t12s_tag(al_at(ps, 1)), sym("syms"))) {
        let bad = xae_t12s_sym_bad(al_at(al_at(ps, 1), 1), xae_t12s_sty(head(tail(args)), env, cx));
        if bad.is_none() {
            true
        } else {
            xae_t12s_fail(cx, concat("argument to send expected ", xae_t12s_disp(al_at(ps, 1)), ", got ", bad))
        }
    } else {
        true
    }
}

/// Checks one call inside a definition body (top-level code is left to evaluation).
pub fn xae_t12s_chk_call(hn: String, args: Val, env: Val, cx: Val) -> Val {
    if (xae_t12s_cx_fn(cx).is_none() || al_truthy(&(xae_t12s_dead_p(env)))) {
        true
    } else {
        let sig = xae_t12s_call_sig(hn, args, env, cx);
        if (!sig.is_none()) {
            xae_t12s_chk_args(hn, al_at(sig, 1), al_at(sig, 4), al_at(sig, 0), args, env, cx, HashMap::new())
        } else if ((hn == "send") &&
            al_truthy(&(xae_t12s_bi_p(hn, env, cx))) &&
            (xae_proper_list_len_loop(args, 0) == 2)) {
            xae_t12s_chk_send(args, env, cx)
        } else if ((hn == "funcall") && al_truthy(&(xae_t12s_bi_p(hn, env, cx))) && pairp(args)) {
            xae_t12e_chk_funcall("funcall", head(args), tail(args), env, cx)
        } else if ((hn == "apply") &&
            al_truthy(&(xae_t12s_bi_p(hn, env, cx))) &&
            pairp(args) &&
            pairp(tail(args))) {
            xae_t12e_chk_apply(head(args), tail(args), env, cx)
        } else {
            true
        }
    }
}

/// Checks a typed `let` / `let*` binder against its initializer: a closed singleton set, and the effect claims.
pub fn xae_t12s_chk_bnd(b: Val, ienv: Val, cx: Val) -> Val {
    if ((!xae_t12s_cx_fn(cx).is_none()) &&
        (!al_truthy(&(xae_t12s_dead_p(ienv)))) &&
        pairp(b) &&
        pairp(head(b)) &&
        pairp(tail(head(b))) &&
        pairp(tail(b))) {
        let d = xae_t12s_decl_sty(head(tail(head(b))), xae_t12s_cx_smap(cx), xae_t12s_cx_tps(cx));
        let s = xae_t12s_sty(head(tail(b)), ienv, cx);
        let bad = (if al_eq(xae_t12s_tag(d), sym("syms")) { xae_t12s_sym_bad(al_at(d, 1), s) } else { None });
        let ebad = if bad.is_none() {
            xae_t12e_flow_bad(head(tail(head(b))), xae_t12s_cx_tps(cx), s, cx, None)
        } else {
            None
        };
        if (!bad.is_none()) {
            xae_t12s_fail(cx, concat("let binding expected ", xae_t12s_disp(d), ", got ", bad))
        } else if (!ebad.is_none()) {
            xae_t12s_fail(cx, concat("let binding ", ebad))
        } else {
            true
        }
    } else {
        true
    }
}

/// Checks every returned arm of a definition body against its declared return type, descending through `if`,
/// `cond`, `progn`, `let` and `let*` tails with the same narrowing the walker applies.
pub fn xae_t12s_chk_tail(e: Val, env: Val, cx: Val, r: Val) -> Val {
    let hn = xae_t12s_hd(e);
    if (hn.is_none() || env.contains_key(hn)) {
        xae_t12s_chk_ret_one(e, env, cx, r)
    } else if (hn == "if") {
        if (pairp(tail(e)) && pairp(tail(tail(e)))) {
            xae_t12s_chk_tail(nth(2, e), xae_t12s_narrow(head(tail(e)), true, env, cx), cx, r);
            if pairp(tail(tail(tail(e)))) {
                xae_t12s_chk_tail(nth(3, e), xae_t12s_narrow(head(tail(e)), None, env, cx), cx, r)
            } else {
                true
            }
        } else {
            true
        }
    } else if (hn == "progn") {
        if pairp(tail(e)) {
            xae_t12s_chk_tail(xae_t12s_last(tail(e)), env, cx, r)
        } else {
            true
        }
    } else if ((hn == "let") || (hn == "let*")) {
        if (pairp(tail(e)) && pairp(tail(tail(e)))) {
            xae_t12s_chk_tail(xae_t12s_last(tail(tail(e))), xae_t12s_let_env(hn, head(tail(e)), env, cx), cx, r)
        } else {
            true
        }
    } else if (hn == "cond") {
        xae_t12s_chk_cond_tails(tail(e), env, cx, r)
    } else {
        xae_t12s_chk_ret_one(e, env, cx, r)
    }
}

/// Checks the returned arm of each `cond` clause, narrowing later clauses by the negation of earlier tests.
pub fn xae_t12s_chk_cond_tails(cls: Val, env: Val, cx: Val, r: Val) -> Val {
    if (!pairp(cls)) {
        true
    } else {
        let cl = head(cls);
        if (pairp(cl) && pairp(tail(cl))) {
            xae_t12s_chk_tail(xae_t12s_last(tail(cl)), xae_t12s_narrow(head(cl), true, env, cx), cx, r);
            xae_t12s_chk_cond_tails(tail(cls), xae_t12s_narrow(head(cl), None, env, cx), cx, r)
        } else {
            xae_t12s_chk_cond_tails(tail(cls), (if pairp(cl) { xae_t12s_narrow(head(cl), None, env, cx) } else { env }), cx, r)
        }
    }
}

/// Checks one returned expression against the declared return record #(type annotation).
pub fn xae_t12s_chk_ret_one(e: Val, env: Val, cx: Val, r: Val) -> Val {
    if al_truthy(&(xae_t12s_dead_p(env))) {
        true
    } else {
        let s = xae_t12s_sty(e, env, cx);
        let bad = (if (al_at(r, 0)).is_none() { None } else { xae_t12s_ret_bad(al_at(r, 0), s) });
        let ebad = if bad.is_none() {
            xae_t12e_flow_bad(al_at(r, 1), xae_t12s_cx_tps(cx), s, cx, None)
        } else {
            None
        };
        if (!bad.is_none()) {
            xae_t12s_fail(cx, concat("return ", bad))
        } else if (!ebad.is_none()) {
            xae_t12s_fail(cx, concat("return ", ebad))
        } else {
            true
        }
    }
}

/// Parses a length-indexed vector type `(vec T L)` / `(!vec T L)` / `(f64-vec L)` into #(kind elem len), mirroring
/// the compiler's `xa-vecn-parse` (the length still unvalidated), or nil.
pub fn xae_t12s_vecn_parse(typ: Val) -> Val {
    if (!(pairp(typ) && al_truthy(&(xae_t12s_nm(head(typ)))) && al_truthy(&(xae_case_proper_p(typ))))) {
        None
    } else {
        let raw = xae_t12s_nm(head(typ));
        let kind = if ((raw.len() > 1) && (al_at(raw, 0) == 33)) {
            (&raw[1..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            raw
        };
        let args = tail(typ);
        let n = xae_proper_list_len_loop(args, 0);
        if ((kind == "vec") && (n == 2) && al_truthy(&(xae_t12s_len_arg_p(head(tail(args)))))) {
            vec![kind, head(args), head(tail(args))]
        } else if (al_truthy(&(xae_typed_vec_head_p(kind))) &&
            (n == 1) &&
            al_truthy(&(xae_t12s_len_arg_p(head(args))))) {
            vec![kind, None, head(args)]
        } else {
            None
        }
    }
}

/// True for an integer literal, a plausible length parameter name, or a compound length form.
pub fn xae_t12s_len_arg_p(x: Val) -> bool {
    if pairp(x) {
        true
    } else {
        (if (numberp(x) && (!f64p(x))) { true } else { xae_t12_len_sym_p(x) })
    }
}

/// Pushes a list of type arguments onto the role-scan worklist, all in value-type position.
pub fn xae_t12s_roles_push_args(xs: Val, rem: Val) -> Val {
    if (!pairp(xs)) {
        rem
    } else {
        xae_t12s_roles_push_args(tail(xs), cons(cons(head(xs), None), rem))
    }
}

/// Pushes the value type of each `(key T)` field of a record type (an `&open` row variable plays neither role).
pub fn xae_t12s_rec_roles_push(items: Val, rem: Val) -> Val {
    if (!pairp(items)) {
        rem
    } else if (xae_t12s_nm(head(items)) == "&open") {
        rem
    } else if (pairp(head(items)) && al_truthy(&(xae_case_proper_p(head(items)))) && pairp(tail(head(items)))) {
        xae_t12s_rec_roles_push(tail(items), cons(cons(xae_t12s_last(head(items)), None), rem))
    } else {
        xae_t12s_rec_roles_push(tail(items), rem)
    }
}

/// Pushes the type arguments of one type expression, tagging a vector length slot, mirroring the compiler's
/// `xa-vecn-roles-push`: a `(fn ...)` parameter list is a list of types, not a constructor application.
pub fn xae_t12s_roles_push(typ: Val, rem: Val) -> Val {
    let pr = xae_t12s_vecn_parse(typ);
    let hn = xae_t12s_hd(typ);
    if (!pr.is_none()) {
        let l = al_at(pr, 2);
        let rem1 = (if pairp(l) { xae_t21_roles_push_len(l, rem) } else { cons(cons(l, true), rem) });
        if (al_at(pr, 1)).is_none() {
            rem1
        } else {
            cons(cons(al_at(pr, 1), None), rem1)
        }
    } else if (!(pairp(typ) && al_truthy(&(xae_case_proper_p(typ))))) {
        rem
    } else if ((hn == "record") || (hn == "!record")) {
        xae_t12s_rec_roles_push(tail(typ), rem)
    } else if ((hn == "fn") && pairp(tail(typ))) {
        xae_t12s_roles_push_args(head(tail(typ)), xae_t12s_roles_push_args(tail(tail(typ)), rem))
    } else if symbolp(head(typ)) {
        xae_t12s_roles_push_args(tail(typ), rem)
    } else {
        xae_t12s_roles_push_args(typ, rem)
    }
}

/// Worklist walk collecting the header parameters used as vector lengths (in discovery order) and as value
/// types; returns (values lens vals).
pub fn xae_t12s_roles_loop(stk: Val, tpset: Val, lens: Val, vals: Val) -> Val {
    if (!pairp(stk)) {
        (reverse(lens), vals)
    } else {
        let it = head(stk);
        let typ = head(it);
        let rem = tail(stk);
        if (al_truthy(&(tail(it))) && symbolp(typ)) {
            if (al_truthy(&(xae_t12_len_sym_p(typ))) && tpset.contains_key(string_downcase(typ.to_string()))) {
                xae_t12s_roles_loop(rem, tpset, cons(string_downcase(typ.to_string()), lens), vals)
            } else {
                xae_t12s_roles_loop(rem, tpset, lens, vals)
            }
        } else if symbolp(typ) {
            let s = xae_t12s_nm(typ);
            if ((!s.is_none()) && tpset.contains_key(s)) {
                xae_t12s_roles_loop(rem, tpset, lens, map_put(vals, s, true))
            } else {
                xae_t12s_roles_loop(rem, tpset, lens, vals)
            }
        } else if (pairp(typ) && al_truthy(&(xae_case_proper_p(typ)))) {
            xae_t12s_roles_loop(xae_t12s_roles_push(typ, rem), tpset, lens, vals)
        } else {
            xae_t12s_roles_loop(rem, tpset, lens, vals)
        }
    }
}

/// Signature type annotations in role-scan form: every typed parameter, then every `-> T` in the definition tail.
pub fn xae_t12s_sig_types(ps: Val, rest: Val, acc: Val) -> Val {
    if pairp(ps) {
        xae_t12s_sig_types(tail(ps), rest, if (pairp(head(ps)) && al_truthy(&(xae_case_proper_p(head(ps)))) && pairp(tail(head(ps)))) {
            cons(cons(head(tail(head(ps))), None), acc)
        } else {
            acc
        })
    } else if (!pairp(rest)) {
        acc
    } else if ((xae_t12s_nm(head(rest)) == "->") && pairp(tail(rest))) {
        xae_t12s_sig_types(None, tail(tail(rest)), cons(cons(head(tail(rest)), None), acc))
    } else {
        xae_t12s_sig_types(None, tail(rest), acc)
    }
}

/// Rejects a generic header that uses one parameter as BOTH a vector length and a value type, mirroring the
/// compiler's `xa-vecn-chk-sig-roles`: no instantiation could satisfy both roles.
pub fn xae_t12s_chk_roles(fname: String, tpset: Val, ps: Val, rest: Val) -> Val {
    if (tpset.len() == 0) {
        true
    } else {
        let (lens, vals) = xae_t12s_roles_loop(xae_t12s_sig_types(ps, rest, None), tpset, None, HashMap::new());
        let bad = xae_t12_hy_first_hit(lens, vals);
        if bad.is_none() {
            true
        } else {
            xae_raise(concat("Type error in ", fname, ": parameter ", bad, " is used both as a vector length and as a value type; use two separate parameters"))
        }
    }
}

/// Walks a list of expressions.
pub fn xae_t12s_walk_list(xs: Val, env: Val, cx: Val) -> Val {
    if (!pairp(xs)) {
        true
    } else {
        xae_t12s_walk(head(xs), env, cx);
        xae_t12s_walk_list(tail(xs), env, cx)
    }
}

/// Body of a definition or `lambda` tail without its leading `-> RetType` annotation.
pub fn xae_t12s_body(rest: Val) -> Val {
    if (pairp(rest) && (xae_t12s_nm(head(rest)) == "->") && pairp(tail(rest))) {
        tail(tail(rest))
    } else {
        rest
    }
}

/// Audits one definition: the header role check, every body form under the typed-parameter scope, and the
/// returned arms against the declared return type. A name defined more than once is audited under a dead scope,
/// since only one of its bodies is the program's (the compiler checks the definition that survives).
pub fn xae_t12s_walk_def(args: Val, env: Val, cx: Val) -> Val {
    if (!(pairp(args) && pairp(tail(args)))) {
        true
    } else {
        let hinfo = xae_parse_fn_hdr(head(args));
        let fname = (al_at(hinfo, 0)).to_string();
        let tpset = al_at(hinfo, 2);
        let _rc = if (pairp(head(args)) && pairp(tail(tail(args)))) {
            xae_t12s_chk_roles(fname, tpset, head(tail(args)), tail(tail(args)))
        } else {
            true
        };
        let _dc = xae_t12c_chk_def(
            fname,
            head(tail(args)),
            tail(tail(args)),
            al_at(hinfo, 4),
            if (!xae_t12s_ret_texpr(tail(tail(args))).is_none()) {
                true
            } else {
                xae_caps_typed_params_p(head(tail(args)))
            },
            cx
        );
        let cx2 = vec![
            fname,
            tpset,
            xae_t12s_cx_sigs(cx),
            xae_t12s_cx_smap(cx),
            xae_t12s_cx_counts(cx),
            xae_t12s_cx_effmap(cx)
        ];
        let env1 = xae_t12s_bind_def_params(head(tail(args)), env, cx2);
        let env2 = if (al_map_get_or(xae_t12s_cx_counts(cx), string_downcase(fname), 0) > 1) {
            xae_t12s_dead(env1)
        } else {
            env1
        };
        let rt = xae_t12s_ret_texpr(tail(tail(args)));
        let body = xae_t12s_body(tail(tail(args)));
        xae_t12s_walk_list(body, env2, cx2);
        if ((!rt.is_none()) && pairp(body) && (!al_truthy(&(xae_t12s_ret_contract_p(rt))))) {
            xae_t12s_chk_tail(xae_t12s_last(body), env2, cx2, vec![xae_t12s_ret_sty(rt, xae_t12s_cx_smap(cx2), tpset), rt])
        } else {
            true
        }
    }
}

/// Audits a `lambda` body under its binders (the enclosing definition's type parameters stay in scope).
pub fn xae_t12s_walk_lambda(args: Val, env: Val, cx: Val) -> Val {
    if (!pairp(args)) {
        true
    } else {
        xae_t12s_walk_list(xae_t12s_body(tail(args)), xae_t12s_bind_params(head(args), env, cx), cx)
    }
}

/// Walks each binding's initializer, checking typed singleton binders, in parallel or sequential scope.
pub fn xae_t12s_walk_bnds(bnds: Val, seq: bool, env0: Val, env: Val, cx: Val) -> Val {
    if (!pairp(bnds)) {
        true
    } else {
        let b = head(bnds);
        let ienv = (if al_truthy(&(seq)) { env } else { env0 });
        if pairp(b) {
            xae_t12s_walk_list(tail(b), ienv, cx);
        } else {
            true;
        }
        xae_t12s_chk_bnd(b, ienv, cx);
        xae_t12s_walk_bnds(tail(bnds), seq, env0, (if al_truthy(&(seq)) { xae_t12s_let_env_loop(true, vec![b], env0, env, cx) } else { env }), cx)
    }
}

/// Audits `let` / `let*`: initializers, then the body under the binders' declared or inferred types.
pub fn xae_t12s_walk_let(hn: String, args: Val, env: Val, cx: Val) -> Val {
    if (!pairp(args)) {
        true
    } else {
        xae_t12s_walk_bnds(head(args), (hn == "let*"), env, env, cx);
        xae_t12s_walk_list(tail(args), xae_t12s_let_env(hn, head(args), env, cx), cx)
    }
}

/// Audits `par-let`: initializers in the outer scope, the body with only the binders' declared types.
pub fn xae_t12s_walk_par_let(args: Val, env: Val, cx: Val) -> Val {
    if (!pairp(args)) {
        true
    } else {
        xae_t12s_walk_bnds(head(args), None, env, env, cx);
        xae_t12s_walk_list(tail(args), xae_t12s_par_env(head(args), env, cx), cx)
    }
}

/// Scope after a `par-let` binding list: annotated binders keep their declared type, the rest are unknown.
pub fn xae_t12s_par_env(bnds: Val, env: Val, cx: Val) -> Val {
    if (!pairp(bnds)) {
        env
    } else {
        xae_t12s_par_env(tail(bnds), (if pairp(head(bnds)) { xae_t12s_bind_param(head(head(bnds)), env, cx) } else { env }), cx)
    }
}

/// Audits `bind` / `mv-let`: the producer in the outer scope, the body under the binders.
pub fn xae_t12s_walk_bind(args: Val, env: Val, cx: Val) -> Val {
    if (!(pairp(args) && pairp(tail(args)))) {
        true
    } else {
        xae_t12s_walk(head(tail(args)), env, cx);
        xae_t12s_walk_list(tail(tail(args)), xae_t12s_bind_params(head(args), env, cx), cx)
    }
}

/// True when `e` is an unshadowed, non-inert `and` (for `pol = t`) or `or` (for `pol = nil`) short-circuit form.
// local
fn xae_t12s_sc_match_p(e: Val, pol: bool, env: Val, cx: Val) -> bool {
    let hn = xae_t12s_hd(e);
    (
        (!hn.is_none()) &&
        (
            (hn == (if al_truthy(&(pol)) { "and" } else { "or" })) &&
            (!(al_truthy(&(xae_t12s_inert_test_p(hn, env, cx)))))
        )
    )
}

/// Audits `e` and returns its `pol`-narrowed scope in one O(N) pass without re-traversing nested `and`/`or`.
// local
fn xae_t12s_walk_narrow(e: Val, pol: bool, env: Val, cx: Val) -> Val {
    if al_truthy(&(xae_t12s_sc_match_p(e, pol, env, cx))) {
        xae_t12s_walk_sc_env(tail(e), pol, env, cx, true)
    } else {
        xae_t12s_walk(e, env, cx);
        xae_t12s_narrow(e, pol, env, cx)
    }
}

/// Walks short-circuit `and`/`or` operands once, computing the final narrowed scope only when `need-env` is true.
// local
fn xae_t12s_walk_sc_env(args: Val, pol: bool, env: Val, cx: Val, need_env: bool) -> Val {
    if (!pairp(args)) {
        env
    } else if (!pairp(tail(args))) {
        if al_truthy(&(need_env)) {
            xae_t12s_walk_narrow(head(args), pol, env, cx)
        } else {
            xae_t12s_walk(head(args), env, cx);
            env
        }
    } else {
        xae_t12s_walk_sc_env(tail(args), pol, xae_t12s_walk_narrow(head(args), pol, env, cx), cx, need_env)
    }
}

/// Audits `if` with narrowing on both branches without re-traversing nested `and`/`or` tests.
pub fn xae_t12s_walk_if(args: Val, env: Val, cx: Val) -> Val {
    if (!pairp(args)) {
        true
    } else {
        let c = head(args);
        let has_t = pairp(tail(args));
        let has_f = pairp(tail(tail(args)));
        let m_t = (if al_truthy(&(has_t)) { xae_t12s_sc_match_p(c, true, env, cx) } else { None });
        let m_f = if (!al_truthy(&(m_t))) {
            (if al_truthy(&(has_f)) { xae_t12s_sc_match_p(c, None, env, cx) } else { None })
        } else {
            None
        };
        if al_truthy(&(m_t)) {
            let et = xae_t12s_walk_narrow(c, true, env, cx);
            xae_t12s_walk(head(tail(args)), et, cx);
            if al_truthy(&(has_f)) {
                xae_t12s_walk_list(tail(tail(args)), xae_t12s_narrow(c, None, env, cx), cx)
            } else {
                true
            }
        } else if al_truthy(&(m_f)) {
            let ef = xae_t12s_walk_narrow(c, None, env, cx);
            if al_truthy(&(has_t)) {
                xae_t12s_walk(head(tail(args)), xae_t12s_narrow(c, true, env, cx), cx);
            } else {
                true;
            }
            xae_t12s_walk_list(tail(tail(args)), ef, cx)
        } else {
            xae_t12s_walk(c, env, cx);
            if al_truthy(&(has_t)) {
                xae_t12s_walk(head(tail(args)), xae_t12s_narrow(c, true, env, cx), cx);
            } else {
                true;
            }
            if al_truthy(&(has_f)) {
                xae_t12s_walk_list(tail(tail(args)), xae_t12s_narrow(c, None, env, cx), cx)
            } else {
                true
            }
        }
    }
}

/// Audits `cond` clauses, narrowing each body by its test and later clauses by earlier tests' negation in O(N).
pub fn xae_t12s_walk_cond(cls: Val, env: Val, cx: Val) -> Val {
    if (!pairp(cls)) {
        true
    } else {
        let cl = head(cls);
        let more = pairp(tail(cls));
        if (!pairp(cl)) {
            xae_t12s_walk_cond(tail(cls), env, cx)
        } else {
            let test = head(cl);
            let has_b = pairp(tail(cl));
            let m_t = (if al_truthy(&(has_b)) { xae_t12s_sc_match_p(test, true, env, cx) } else { None });
            let m_f = if (!al_truthy(&(m_t))) {
                (if al_truthy(&(more)) { xae_t12s_sc_match_p(test, None, env, cx) } else { None })
            } else {
                None
            };
            if al_truthy(&(m_t)) {
                let et = xae_t12s_walk_narrow(test, true, env, cx);
                xae_t12s_walk_list(tail(cl), et, cx);
                if al_truthy(&(more)) {
                    xae_t12s_walk_cond(tail(cls), xae_t12s_narrow(test, None, env, cx), cx)
                } else {
                    true
                }
            } else if al_truthy(&(m_f)) {
                let ef = xae_t12s_walk_narrow(test, None, env, cx);
                if al_truthy(&(has_b)) {
                    xae_t12s_walk_list(tail(cl), xae_t12s_narrow(test, true, env, cx), cx);
                } else {
                    true;
                }
                xae_t12s_walk_cond(tail(cls), ef, cx)
            } else {
                xae_t12s_walk(test, env, cx);
                if al_truthy(&(has_b)) {
                    xae_t12s_walk_list(tail(cl), xae_t12s_narrow(test, true, env, cx), cx);
                } else {
                    true;
                }
                if al_truthy(&(more)) {
                    xae_t12s_walk_cond(tail(cls), xae_t12s_narrow(test, None, env, cx), cx)
                } else {
                    true
                }
            }
        }
    }
}

/// Audits short-circuit `and` / `or` operands, narrowing each by the operands before it.
pub fn xae_t12s_walk_sc(args: Val, pol: bool, env: Val, cx: Val) -> Val {
    xae_t12s_walk_sc_env(args, pol, env, cx, None);
    true
}

/// Audits `case`: arm bodies forget the scrutinee's names (the compiler may narrow them per arm).
pub fn xae_t12s_walk_case(args: Val, env: Val, cx: Val) -> Val {
    if (!pairp(args)) {
        true
    } else {
        xae_t12s_walk(head(args), env, cx);
        xae_t12s_walk_arms(tail(args), xae_t12s_drop_mentioned(vec![head(args)], env), cx, None)
    }
}

/// Walks the bodies of `case` / `match` clauses; with `pats`, each clause's pattern symbols are bound unknown.
pub fn xae_t12s_walk_arms(cls: Val, env: Val, cx: Val, pats: bool) -> Val {
    if (!pairp(cls)) {
        true
    } else {
        if pairp(head(cls)) {
            xae_t12s_walk_list(tail(head(cls)), (if al_truthy(&(pats)) { xae_t12s_bind_all_syms(vec![head(head(cls))], env) } else { env }), cx);
        } else {
            true;
        }
        xae_t12s_walk_arms(tail(cls), env, cx, pats)
    }
}

/// Audits `match` / `recv-match`: the scrutinee, then each arm under its pattern binders. Patterns, ADT tags and
/// `:when` guards narrow (and may prove an arm dead, or narrow a later arm by a failed guard) in ways this audit
/// does not model, so the arms are walked under a scope marked dead: nested definitions keep their role check.
pub fn xae_t12s_walk_match(hn: String, args: Val, env: Val, cx: Val) -> Val {
    if (hn == "recv-match") {
        xae_t12s_walk_arms(args, xae_t12s_dead(env), cx, true)
    } else if (!pairp(args)) {
        true
    } else {
        xae_t12s_walk(head(args), env, cx);
        xae_t12s_walk_arms(tail(args), xae_t12s_dead(env), cx, true)
    }
}

/// Forms whose operands are data, declarations or constructs this audit does not model; they are not walked.
pub fn xae_t12s_opaque_p(hn: String) -> bool {
    (
        (hn == "quote") ||
        (
            (hn == "quasiquote") ||
            (
                (hn == "__xa_vec_lit") ||
                (
                    (hn == "->>") ||
                    (
                        (hn == "struct") ||
                        (
                            (hn == "defstruct") ||
                            (
                                (hn == "data") ||
                                (
                                    (hn == "type") ||
                                    (
                                        (hn == "trait") ||
                                        (
                                            (hn == "impl") ||
                                            (
                                                (hn == "export") ||
                                                ((hn == "import") || ((hn == "defmacro") || ((hn == "extern-c") || (hn == "export-c"))))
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

/// Dispatches one compound form with a symbol head.
pub fn xae_t12s_walk_form(hn: String, args: Val, env: Val, cx: Val) -> Val {
    if (hn == "impl") {
        xae_t12c_chk_impl(args, cx)
    } else if al_truthy(&(xae_t12s_opaque_p(hn))) {
        true
    } else if al_truthy(&(xae_t12s_def_head_p(hn))) {
        xae_t12s_walk_def(args, env, cx)
    } else if (hn == "lambda") {
        xae_t12s_walk_lambda(args, env, cx)
    } else if ((hn == "let") || (hn == "let*")) {
        xae_t12s_walk_let(hn, args, env, cx)
    } else if (hn == "par-let") {
        xae_t12s_walk_par_let(args, env, cx)
    } else if ((hn == "bind") || (hn == "mv-let")) {
        xae_t12s_walk_bind(args, env, cx)
    } else if (hn == "if") {
        xae_t12s_walk_if(args, env, cx)
    } else if (hn == "cond") {
        xae_t12s_walk_cond(args, env, cx)
    } else if ((hn == "and") && (!env.contains_key("and"))) {
        xae_t12s_walk_sc(args, true, env, cx)
    } else if ((hn == "or") && (!env.contains_key("or"))) {
        xae_t12s_walk_sc(args, None, env, cx)
    } else if (hn == "case") {
        xae_t12s_walk_case(args, env, cx)
    } else if ((hn == "match") || (hn == "recv-match")) {
        xae_t12s_walk_match(hn, args, env, cx)
    } else {
        xae_t12s_walk_list(args, env, cx);
        xae_t12s_chk_call(hn, args, env, cx)
    }
}

/// Walks one expression for the static singleton and length checks.
pub fn xae_t12s_walk(e: Val, env: Val, cx: Val) -> Val {
    if (!pairp(e)) {
        true
    } else if xae_t12s_hd(e).is_none() {
        xae_t12s_walk_list(e, env, cx)
    } else {
        xae_t12s_walk_form(xae_t12s_hd(e), tail(e), env, cx)
    }
}

/// Runs the static singleton-symbol and length-variable checks over a whole expanded program.
pub fn xae_t12s_program(forms: Val, smap0: Val) -> Val {
    let counts = xae_t12s_count_defs(vec![forms], HashMap::new());
    let structs = xae_t12e_collect_structs(forms, HashMap::new());
    let smap = map_put(smap0, xae_t12e_skey(), structs);
    let sigs0 = xae_t12s_collect(forms, smap, counts, HashMap::new());
    let sigs = xae_t12e_ctor_sigs(map_keys(structs), smap, counts, sigs0);
    let cx0 = vec![None, HashMap::new(), sigs, smap, counts, HashMap::new()];
    let effmap = xae_t12e_effmap(xae_t12e_top_defs(forms, None), cx0, HashMap::new(), 16);
    xae_t12s_walk_list(forms, HashMap::new(), vec![None, HashMap::new(), sigs, smap, counts, effmap])
}

