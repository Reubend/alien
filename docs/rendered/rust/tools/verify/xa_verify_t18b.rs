// [Alien pure view (rust) | 204 fns, 0 structs | 0 effectful]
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

/// True when symbol `x` is a concrete builtin capability token (`!io`, `!fs`, ..., `!ffi`).
// local
fn xan_t18b_cap_tok_p(x: Val) -> bool {
    if symbolp(x) {
        if (!x.is_none()) {
            {
                let s = x.to_string();
                if (s.len() > 1) {
                    if (al_at(s, 0) == 33) {
                        xan_cap_name_valid_p(string_downcase((&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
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

/// True when symbol `x` is the explicit empty effect token `!pure`.
// local
fn xan_t18b_pure_tok_p(x: Val) -> bool {
    (symbolp(x) && ((!x.is_none()) && (string_downcase(x.to_string()) == "!pure")))
}

/// True when `x` is a syntactically valid effect argument: `()`, `!pure`, `!cap`, `!e`, or a list of effect args.
pub fn xan_t18b_eff_arg_p(x: Val) -> bool {
    if x.is_none() {
        true
    } else if symbolp(x) {
        al_or(xan_t18b_pure_tok_p(x), || al_or(xan_t18b_cap_tok_p(x), || xan_eff_var_p(x)))
    } else if (pairp(x) && al_truthy(&(xan_proper_list_p(x)))) {
        xan_t18b_eff_arg_list_p(x)
    } else {
        None
    }
}

/// True when every element of list `xs` is an effect argument.
// local
fn xan_t18b_eff_arg_list_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if al_truthy(&(xan_t18b_eff_arg_p(head(xs)))) {
        xan_t18b_eff_arg_list_p(tail(xs))
    } else {
        None
    }
}

/// Insert string `s` into sorted deduplicated list `xs` in ascending lexicographic order.
// local
fn xan_t18b_ins_str(s: String, xs: Val) -> Val {
    if xs.is_none() {
        vec![s]
    } else if (s == head(xs)) {
        xs
    } else if al_truthy(&(xan_t15_str_lt(s, head(xs), 0))) {
        cons(s, xs)
    } else {
        cons(head(xs), xan_t18b_ins_str(s, tail(xs)))
    }
}

/// Sort and deduplicate a list of lowercase effect strings.
// local
fn xan_t18b_sort_strs(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xan_t18b_sort_strs(tail(xs), xan_t18b_ins_str(head(xs), acc))
    }
}

/// Flatten an effect spec under substitution map `em` (`"!e" -> list-of-strs`), allowing symbolic vars in `eps`.
// local
fn xan_t18b_eff_flat(e: Val, em: Val, eps: Val, acc: Val) -> Val {
    if e.is_none() {
        cons(true, acc)
    } else if symbolp(e) {
        let low = string_downcase(e.to_string());
        if (low == "!pure") {
            cons(true, acc)
        } else if al_truthy(&(xan_t18b_cap_tok_p(e))) {
            cons(true, cons(low, acc))
        } else if (al_truthy(&(xan_eff_var_p(e))) && em.contains_key(low)) {
            cons(true, xan_append_fast(em.get(low), acc))
        } else if (al_truthy(&(xan_eff_var_p(e))) && (!((member(low, eps)).is_none()))) {
            cons(true, cons(low, acc))
        } else if al_truthy(&(xan_eff_var_p(e))) {
            cons(None, low)
        } else {
            cons(None, low)
        }
    } else if (pairp(e) && al_truthy(&(xan_proper_list_p(e)))) {
        xan_t18b_eff_flat_list(e, em, eps, acc)
    } else {
        cons(None, format_sexp(e))
    }
}

/// Flatten every element of a list effect spec.
// local
fn xan_t18b_eff_flat_list(xs: Val, em: Val, eps: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(true, acc)
    } else {
        let r = xan_t18b_eff_flat(head(xs), em, eps, acc);
        if head(r).is_none() {
            r
        } else {
            xan_t18b_eff_flat_list(tail(xs), em, eps, tail(r))
        }
    }
}

/// Normalize an effect spec to a sorted deduplicated list of lowercase effect strings (`nil` means `!pure`).
pub fn xan_t18b_eff_norm(e: Val, em: Val, eps: Val) -> Val {
    let r = xan_t18b_eff_flat(e, em, eps, None);
    if head(r).is_none() {
        r
    } else {
        cons(true, xan_t18b_sort_strs(tail(r), None))
    }
}

/// Format a normalized effect list (`nil` -> `"!pure"`, single -> `"!fs"`, multiple -> `"(!fs !io)"`).
pub fn xan_t18b_eff_fmt(eff: Val) -> String {
    if eff.is_none() {
        "!pure"
    } else if tail(eff).is_none() {
        head(eff)
    } else {
        concat("(", xan_t18b_join_sp(eff, ""), ")")
    }
}

/// Join a list of strings with single spaces.
// local
fn xan_t18b_join_sp(xs: Val, acc: String) -> String {
    if xs.is_none() {
        acc
    } else if (acc.len() == 0) {
        xan_t18b_join_sp(tail(xs), head(xs))
    } else {
        xan_t18b_join_sp(tail(xs), concat(acc, " ", head(xs)))
    }
}

/// Convert a normalized effect list back into an AST capability clause (nil for pure, symbol, or list).
// local
fn xan_t18b_eff_to_ast(eff: Val) -> Val {
    if eff.is_none() {
        None
    } else if tail(eff).is_none() {
        string_to_symbol(head(eff))
    } else {
        xan_t18b_syms(eff)
    }
}

/// Convert a list of strings into symbols.
// local
fn xan_t18b_syms(xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else {
        cons(string_to_symbol(head(xs)), xan_t18b_syms(tail(xs)))
    }
}

/// True when single capability string `c` is covered by normalized effect list `b` (`!fs` subsumes `!fs-ro`/`!fs-rw`).
// local
fn xan_t18b_cap_in_p(c: String, b: Val) -> bool {
    (
        (!((member(c, b)).is_none())) ||
        (((c == "!fs-ro") || (c == "!fs-rw")) && (!((member("!fs", b)).is_none())))
    )
}

/// True when normalized effect list `a` is a subset of normalized effect list `b`.
pub fn xan_t18b_eff_subset_p(a: Val, b: Val) -> bool {
    if a.is_none() {
        true
    } else if al_truthy(&(xan_t18b_cap_in_p(head(a), b))) {
        xan_t18b_eff_subset_p(tail(a), b)
    } else {
        None
    }
}

/// Union two normalized effect lists into a sorted deduplicated list.
pub fn xan_t18b_eff_union(a: Val, b: Val) -> Val {
    xan_t18b_sort_strs(xan_append_fast(a, b), None)
}

/// Check variance-directed effect satisfaction: covariant (`actual <= req`), contravariant (`req <= actual`), invariant (`=`).
pub fn xan_t18b_eff_compat_p(var: Val, actual: Val, req: Val) -> bool {
    if al_eq(var, sym("co")) {
        xan_t18b_eff_subset_p(actual, req)
    } else if al_eq(var, sym("contra")) {
        xan_t18b_eff_subset_p(req, actual)
    } else {
        (actual == req)
    }
}

/// Human-readable variance name for Section 3.2 rule 12 diagnostics.
// local
fn xan_t18b_var_name(v: Val) -> String {
    if al_eq(v, sym("co")) {
        "covariant"
    } else if al_eq(v, sym("contra")) {
        "contravariant"
    } else {
        "invariant"
    }
}

/// First effect variable occurring anywhere inside an effect arg `e`, or nil if concrete.
// local
fn xan_t18b_first_evar(e: Val) -> Val {
    if e.is_none() {
        None
    } else if al_truthy(&(xan_eff_var_p(e))) {
        string_downcase(e.to_string())
    } else if pairp(e) {
        let h = xan_t18b_first_evar(head(e));
        if h.is_none() {
            xan_t18b_first_evar(tail(e))
        } else {
            h
        }
    } else {
        None
    }
}

/// True when symbol `x` spells `name` case-insensitively.
// local
fn xan_t18b_is(x: Val, name: String) -> bool {
    (symbolp(x) && ((!x.is_none()) && (string_downcase(x.to_string()) == name)))
}

/// True when any symbol in `xs` starts with `!` or is a `(!e ...)` list.
// local
fn xan_t18b_hdr_has_bang_p(xs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xan_sym_bang_p(head(xs)))) {
        true
    } else if (pairp(head(xs)) && al_truthy(&(xan_sym_bang_p(head(head(xs)))))) {
        true
    } else {
        xan_t18b_hdr_has_bang_p(tail(xs))
    }
}

/// True when any list headed by `dyn` or `pack-dyn` occurs outside quoted data.
// local
fn xan_t18b_has_dyn_p(stk: Val) -> bool {
    if stk.is_none() {
        None
    } else if (!pairp(head(stk))) {
        xan_t18b_has_dyn_p(tail(stk))
    } else if al_eq(head(head(stk)), sym("quote")) {
        xan_t18b_has_dyn_p(tail(stk))
    } else if (al_truthy(&(xan_t18b_is(head(head(stk)), "dyn"))) ||
        al_truthy(&(xan_t18b_is(head(head(stk)), "pack-dyn")))) {
        true
    } else {
        xan_t18b_has_dyn_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    }
}

/// True when any trait method (in any trait) carries an effect variable `!e` in its signature.
// local
fn xan_t18b_trait_has_evar_p(ms: Val) -> bool {
    if (!pairp(ms)) {
        None
    } else if (!pairp(head(ms))) {
        xan_t18b_trait_has_evar_p(tail(ms))
    } else if (!xan_t18b_first_evar_unquoted(vec![head(ms)]).is_none()) {
        true
    } else {
        xan_t18b_trait_has_evar_p(tail(ms))
    }
}

/// First effect variable occurring anywhere in a form worklist outside `quote`.
// local
fn xan_t18b_first_evar_unquoted(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else if al_truthy(&(xan_eff_var_p(head(stk)))) {
        string_downcase(head(stk).to_string())
    } else if (!pairp(head(stk))) {
        xan_t18b_first_evar_unquoted(tail(stk))
    } else if al_eq(head(head(stk)), sym("quote")) {
        xan_t18b_first_evar_unquoted(tail(stk))
    } else {
        xan_t18b_first_evar_unquoted(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    }
}

/// Fast presence check: true when a program uses Wave-T18B effect traits, `dyn`/`pack-dyn`, or pimpl `:where`.
pub fn xan_t18b_present_p(forms: Val) -> bool {
    if forms.is_none() {
        None
    } else if al_truthy(&(xan_t18b_has_dyn_p(vec![head(forms)]))) {
        true
    } else if (pairp(head(forms)) &&
        al_eq(head(head(forms)), sym("trait")) &&
        pairp(tail(head(forms))) &&
        pairp(head(tail(head(forms)))) &&
        (al_truthy(&(xan_t18b_hdr_has_bang_p(tail(head(tail(head(forms))))))) ||
            al_truthy(&(xan_t18b_trait_has_evar_p(tail(tail(head(forms)))))))) {
        true
    } else if (al_truthy(&(xan_t15_pimpl_p(head(forms)))) &&
        pairp(head(tail(head(forms)))) &&
        (!((member(sym(":where"), head(tail(head(forms))))).is_none()))) {
        true
    } else {
        xan_t18b_present_p(tail(forms))
    }
}

/// First symbol in `stk` containing substring `needle`, or nil.
// local
fn xan_t18b_find_sym(stk: Val, needle: String) -> Val {
    if stk.is_none() {
        None
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        (string_find(string_downcase(head(stk).to_string()), needle, 0) >= 0)) {
        head(stk)
    } else if pairp(head(stk)) {
        xan_t18b_find_sym(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), needle)
    } else {
        xan_t18b_find_sym(tail(stk), needle)
    }
}

/// Extract the lowercased trait name from a `(dyn spec)` or `(pack-dyn spec expr)` specification.
pub fn xan_t18b_dyn_trait_of(spec: Val) -> String {
    if (symbolp(spec) && (!spec.is_none())) {
        string_downcase(spec.to_string())
    } else if (pairp(spec) && symbolp(head(spec)) && (!head(spec).is_none())) {
        string_downcase(head(spec).to_string())
    } else {
        "unknown"
    }
}

/// Scan a type expression for `(dyn spec)` or a type name recorded in `dyn-types`, returning the trait name or nil.
// local
fn xan_t18b_dyn_in_type(ty: Val, dyn_types: Val) -> Val {
    if ty.is_none() {
        None
    } else if symbolp(ty) {
        al_map_get_or(dyn_types, string_downcase(ty.to_string()), None)
    } else if (!pairp(ty)) {
        None
    } else if al_eq(head(ty), sym("quote")) {
        None
    } else if (al_truthy(&(xan_t18b_is(head(ty), "dyn"))) && pairp(tail(ty))) {
        xan_t18b_dyn_trait_of(head(tail(ty)))
    } else if (symbolp(head(ty)) && dyn_types.contains_key(string_downcase(head(ty).to_string()))) {
        dyn_types.get(string_downcase(head(ty).to_string()))
    } else {
        let a = xan_t18b_dyn_in_type(head(ty), dyn_types);
        if a.is_none() {
            xan_t18b_dyn_in_type(tail(ty), dyn_types)
        } else {
            a
        }
    }
}

/// One pass collecting type aliases, structs, and data types that mention `(dyn ...)` or an already-marked dyn type.
// local
fn xan_t18b_dyn_types_pass(forms: Val, dts: Val) -> Val {
    if forms.is_none() {
        dts
    } else {
        let f = head(forms);
        xan_t18b_dyn_types_pass(tail(forms), (if (!(pairp(f) && al_truthy(&(xan_proper_list_p(f))) && pairp(tail(f)))) { dts } else { (if (al_eq(head(f), sym("type")) && (xan_proper_list_len(f) == 3)) { {
            let nm = string_downcase((if pairp(head(tail(f))) { head(head(tail(f))) } else { head(tail(f)) }).to_string());
            let hit = xan_t18b_dyn_in_type(nth(2, f), dts);
            if ((!hit.is_none()) && (!dts.contains_key(nm))) {
                map_put(dts, nm, hit)
            } else {
                dts
            }
        } } else { (if (al_eq(head(f), sym("struct")) ||
            al_eq(head(f), sym("defstruct")) ||
            al_eq(head(f), sym("data"))) { {
            let nm = string_downcase((if pairp(head(tail(f))) { head(head(tail(f))) } else { head(tail(f)) }).to_string());
            let hit = xan_t18b_dyn_in_type(tail(tail(f)), dts);
            if ((!hit.is_none()) && (!dts.contains_key(nm))) {
                map_put(map_put(dts, nm, hit), concat("make-", nm), hit)
            } else {
                dts
            }
        } } else { dts }) }) }))
    }
}

/// Fixpoint map of every type alias, struct, or data name that carries a `(dyn ...)` value (bounded).
// local
fn xan_t18b_collect_dyn_types(forms: Val, dts: Val, fuel: i64) -> Val {
    if (fuel <= 0) {
        dts
    } else {
        let dts2 = xan_t18b_dyn_types_pass(forms, dts);
        if (dts2.len() == dts.len()) {
            dts2
        } else {
            xan_t18b_collect_dyn_types(forms, dts2, al_wrap((fuel - 1)))
        }
    }
}

/// First `(dyn <t>)` or `(pack-dyn <t> ...)` or dyn-carrying type reference in a worklist (skipping `quote`).
// local
fn xan_t18b_find_dyn_work(stk: Val, dts: Val) -> Val {
    if stk.is_none() {
        None
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        dts.contains_key(string_downcase(head(stk).to_string()))) {
        dts.get(string_downcase(head(stk).to_string()))
    } else if (!pairp(head(stk))) {
        xan_t18b_find_dyn_work(tail(stk), dts)
    } else if al_eq(head(head(stk)), sym("quote")) {
        xan_t18b_find_dyn_work(tail(stk), dts)
    } else if ((al_truthy(&(xan_t18b_is(head(head(stk)), "dyn"))) ||
            al_truthy(&(xan_t18b_is(head(head(stk)), "pack-dyn")))) &&
        pairp(tail(head(stk)))) {
        xan_t18b_dyn_trait_of(head(tail(head(stk))))
    } else {
        xan_t18b_find_dyn_work(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), dts)
    }
}

/// Partition a trait header parameter list into `(cons type-param-syms eff-param-strs)` per Section 3.2 rule 1.
// local
fn xan_t18b_split_trait_hdr(ps: Val, tn: String, tps: Val, eps: Val, seen: HashMap<String, bool>) -> Val {
    if ps.is_none() {
        cons(true, cons(reverse(tps), reverse(eps)))
    } else if (pairp(head(ps)) && al_truthy(&(xan_sym_bang_p(head(head(ps)))))) {
        cons(
            None,
            concat("Trait error: effect parameter ", string_downcase(head(head(ps)).to_string()), " of trait ", tn, " cannot carry trait constraints")
        )
    } else if al_truthy(&(xan_sym_bang_p(head(ps)))) {
        let low = string_downcase(head(ps).to_string());
        if (!al_truthy(&(xan_eff_var_p(head(ps))))) {
            cons(None, concat("Trait error: invalid effect parameter ", low, " in the header of trait ", tn))
        } else if seen.contains_key(low) {
            cons(None, concat("Trait error: trait ", tn, " declares effect parameter ", low, " twice"))
        } else {
            xan_t18b_split_trait_hdr(tail(ps), tn, tps, cons(low, eps), map_put(seen, low, true))
        }
    } else {
        xan_t18b_split_trait_hdr(tail(ps), tn, cons(head(ps), tps), eps, seen)
    }
}

/// Extract the optional effect clause directly after `-> R` in a method tail, returning `(cons eff-raw rest)`.
// local
fn xan_t18b_method_eff_tail(rest: Val) -> Val {
    let after = if (pairp(rest) && al_truthy(&(xan_arrow_sym_p(head(rest)))) && pairp(tail(rest))) {
        tail(tail(rest))
    } else {
        rest
    };
    if (pairp(after) && al_truthy(&(xan_t18b_method_cap_p(head(after))))) {
        cons(head(after), tail(after))
    } else {
        cons(None, after)
    }
}

/// True when `x` is a method effect clause (`!pure`, `!cap`, `!e`, or non-empty list of effect tokens, never a contract).
// local
fn xan_t18b_method_cap_p(x: Val) -> bool {
    if symbolp(x) {
        if (!x.is_none()) {
            al_or(xan_t18b_pure_tok_p(x), || al_or(xan_t18b_cap_tok_p(x), || xan_eff_var_p(x)))
        } else {
            None
        }
    } else if (pairp(x) && al_truthy(&(xan_proper_list_p(x))) && al_truthy(&(xan_sym_bang_p(head(x))))) {
        xan_t18b_eff_arg_list_p(x)
    } else {
        None
    }
}

/// First undeclared effect variable inside a `(fn (...) R eff)` type or nested type expression, or nil.
// local
fn xan_t18b_undecl_in_type(ty: Val, eps: Val) -> Val {
    if (!pairp(ty)) {
        None
    } else if al_eq(head(ty), sym("quote")) {
        None
    } else if ((al_truthy(&(xan_t18b_is(head(ty), "fn"))) || al_truthy(&(xan_t18b_is(head(ty), "function")))) &&
        al_truthy(&(xan_proper_list_p(ty))) &&
        (xan_proper_list_len(ty) == 4)) {
        let ev = xan_t18b_first_undecl_eff(nth(3, ty), eps);
        if (!ev.is_none()) {
            ev
        } else {
            let p = xan_t18b_undecl_in_list(head(tail(ty)), eps);
            if (!p.is_none()) {
                p
            } else {
                xan_t18b_undecl_in_type(nth(2, ty), eps)
            }
        }
    } else {
        xan_t18b_undecl_in_list(tail(ty), eps)
    }
}

/// Scan a list of types for an undeclared effect variable.
// local
fn xan_t18b_undecl_in_list(xs: Val, eps: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else {
        let r = xan_t18b_undecl_in_type(head(xs), eps);
        if (!r.is_none()) {
            r
        } else {
            xan_t18b_undecl_in_list(tail(xs), eps)
        }
    }
}

/// First effect variable in effect spec `e` that is not in `eps`, or nil.
// local
fn xan_t18b_first_undecl_eff(e: Val, eps: Val) -> Val {
    if e.is_none() {
        None
    } else if al_truthy(&(xan_eff_var_p(e))) {
        let low = string_downcase(e.to_string());
        if (member(low, eps)).is_none() {
            low
        } else {
            None
        }
    } else if pairp(e) {
        let a = xan_t18b_first_undecl_eff(head(e), eps);
        if (!a.is_none()) {
            a
        } else {
            xan_t18b_first_undecl_eff(tail(e), eps)
        }
    } else {
        None
    }
}

/// Parse a trait method spec or default def into `#(name params ret eff-raw rest default-form)`.
// local
fn xan_t18b_parse_method(m: Val) -> Val {
    let is_def = xan_def_head_p(head(m));
    let nm = (if al_truthy(&(is_def)) { head(tail(m)) } else { head(m) });
    let ps = (if al_truthy(&(is_def)) { nth(2, m) } else { head(tail(m)) });
    let rest = (if al_truthy(&(is_def)) { tail(tail(tail(m))) } else { tail(tail(m)) });
    let rt = if (pairp(rest) && al_truthy(&(xan_arrow_sym_p(head(rest)))) && pairp(tail(rest))) {
        head(tail(rest))
    } else {
        None
    };
    let et = xan_t18b_method_eff_tail(rest);
    vec![
        string_downcase(nm.to_string()),
        ps,
        rt,
        head(et),
        tail(et),
        (if al_truthy(&(is_def)) { m } else { None })
    ]
}

/// Check every method of a trait for undeclared effect variables (Section 3.2 rule 2, all traits).
// local
fn xan_t18b_chk_method_effs(ms: Val, eps: Val, tn: String) -> Val {
    if ms.is_none() {
        cons(true, None)
    } else {
        let m = head(ms);
        let mn = al_at(m, 0);
        let ptys = xan_t18b_param_tys(al_at(m, 1), None);
        let bad = al_or(
            xan_t18b_first_undecl_eff(al_at(m, 3), eps),
            || al_or(xan_t18b_undecl_in_list(ptys, eps), || xan_t18b_undecl_in_type(al_at(m, 2), eps))
        );
        if (!bad.is_none()) {
            cons(
                None,
                concat("Trait error: undeclared effect variable ", bad, " in method ", mn, " of trait ", tn)
            )
        } else {
            xan_t18b_chk_method_effs(tail(ms), eps, tn)
        }
    }
}

/// Extract declared parameter types from a parameter list (nil for untyped parameters).
// local
fn xan_t18b_param_tys(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        let p = head(ps);
        xan_t18b_param_tys(tail(ps), cons((if (pairp(p) && pairp(tail(p))) { head(tail(p)) } else { None }), acc))
    }
}

/// Record polarity occurrences (`pos` = t for positive, nil for negative) of effect vars in an effect spec.
// local
fn xan_t18b_pol_eff(e: Val, pos: bool, eps: Val, pmap: Val) -> Val {
    if e.is_none() {
        pmap
    } else if al_truthy(&(xan_eff_var_p(e))) {
        let low = string_downcase(e.to_string());
        if (member(low, eps)).is_none() {
            pmap
        } else {
            let cur = al_map_get_or(pmap, low, 0);
            let bit = (if al_truthy(&(pos)) { 1 } else { 2 });
            map_put(pmap, low, (if (cur == 0) { bit } else { (if (cur == bit) { cur } else { 3 }) }))
        }
    } else if pairp(e) {
        xan_t18b_pol_eff(tail(e), pos, eps, xan_t18b_pol_eff(head(e), pos, eps, pmap))
    } else {
        pmap
    }
}

/// Record polarity occurrences of effect vars inside a type expression (`fn` flips polarity for params).
// local
fn xan_t18b_pol_type(ty: Val, pos: bool, eps: Val, pmap: Val) -> Val {
    if (!pairp(ty)) {
        pmap
    } else if al_eq(head(ty), sym("quote")) {
        pmap
    } else if ((al_truthy(&(xan_t18b_is(head(ty), "fn"))) || al_truthy(&(xan_t18b_is(head(ty), "function")))) &&
        al_truthy(&(xan_proper_list_p(ty))) &&
        (xan_proper_list_len(ty) >= 3)) {
        let m1 = xan_t18b_pol_list(head(tail(ty)), (!al_truthy(&(pos))), eps, pmap);
        let m2 = xan_t18b_pol_type(nth(2, ty), pos, eps, m1);
        if (xan_proper_list_len(ty) >= 4) {
            xan_t18b_pol_eff(nth(3, ty), pos, eps, m2)
        } else {
            m2
        }
    } else {
        xan_t18b_pol_list(tail(ty), pos, eps, pmap)
    }
}

/// Apply `xan-t18b-pol-type` across a list of types.
// local
fn xan_t18b_pol_list(xs: Val, pos: bool, eps: Val, pmap: Val) -> Val {
    if (!pairp(xs)) {
        pmap
    } else {
        xan_t18b_pol_list(tail(xs), pos, eps, xan_t18b_pol_type(head(xs), pos, eps, pmap))
    }
}

/// Accumulate polarity occurrences across all trait methods (params negative, return and method effect positive).
// local
fn xan_t18b_pol_methods(ms: Val, eps: Val, pmap: Val) -> Val {
    if ms.is_none() {
        pmap
    } else {
        let m = head(ms);
        let ptys = xan_t18b_param_tys(al_at(m, 1), None);
        let __th_1 = pmap;
        let __th_2 = xan_t18b_pol_list(ptys, None, eps, __th_1);
        let __th_3 = xan_t18b_pol_type(al_at(m, 2), true, eps, __th_2);
        let __th_4 = xan_t18b_pol_eff(al_at(m, 3), true, eps, __th_3);
        xan_t18b_pol_methods(tail(ms), eps, __th_4)
    }
}

/// Validate that every effect parameter is used (Rule 4) and convert polarity masks into `'co`/`'contra`/`'inv` (Rule 5).
// local
fn xan_t18b_build_varmap(eps: Val, pmap: Val, tn: String, acc: Val) -> Val {
    if eps.is_none() {
        cons(true, acc)
    } else {
        let ep = head(eps);
        let bits = al_map_get_or(pmap, ep, 0);
        if (bits == 0) {
            cons(
                None,
                concat("Trait error: effect parameter ", ep, " of trait ", tn, " is not used by any method")
            )
        } else if (bits == 1) {
            xan_t18b_build_varmap(tail(eps), pmap, tn, map_put(acc, ep, sym("co")))
        } else if (bits == 2) {
            xan_t18b_build_varmap(tail(eps), pmap, tn, map_put(acc, ep, sym("contra")))
        } else {
            xan_t18b_build_varmap(tail(eps), pmap, tn, map_put(acc, ep, sym("inv")))
        }
    }
}

/// Parse a trait body into `#(assocs methods supers)`.
// local
fn xan_t18b_trait_body(ms: Val, assocs: Val, methods: Val, supers: Val) -> Val {
    if (!pairp(ms)) {
        cons(true, vec![assocs, reverse(methods), supers])
    } else if al_truthy(&(xan_t18b_is(head(ms), ":super"))) {
        if (!pairp(tail(ms))) {
            cons(None, "Trait error: :super needs a supertrait")
        } else {
            let sv = head(tail(ms));
            xan_t18b_trait_body(tail(tail(ms)), assocs, methods, (if (pairp(sv) && pairp(head(sv))) { sv } else { (if pairp(sv) { vec![sv] } else { vec![vec![sv]] }) }))
        }
    } else if (pairp(head(ms)) && al_truthy(&(xan_t18b_is(head(head(ms)), ":type")))) {
        let d = head(ms);
        if (!(pairp(tail(d)) && symbolp(head(tail(d))) && (!head(tail(d)).is_none()))) {
            cons(None, "Trait error: malformed associated type")
        } else if al_truthy(&(xan_t15_space_sym_p(head(tail(d))))) {
            cons(
                None,
                concat("Type error: type name |", head(tail(d)).to_string(), "| is reserved: names may not start with a space")
            )
        } else if assocs.contains_key(head(tail(d)).to_string()) {
            cons(None, concat("Trait error: associated type ", head(tail(d)).to_string(), " declared twice"))
        } else {
            xan_t18b_trait_body(tail(ms), map_put(assocs, head(tail(d)).to_string(), xan_t18b_strs(tail(tail(d)))), methods, supers)
        }
    } else if (pairp(head(ms)) && symbolp(head(head(ms))) && al_truthy(&(xan_proper_list_p(head(ms))))) {
        xan_t18b_trait_body(tail(ms), assocs, cons(xan_t18b_parse_method(head(ms)), methods), supers)
    } else {
        cons(None, "Trait error: malformed trait entry")
    }
}

/// Convert a list of symbols into strings.
// local
fn xan_t18b_strs(xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else {
        cons(head(xs).to_string(), xan_t18b_strs(tail(xs)))
    }
}

/// True when symbol string `v` occurs in type `ty` outside associated-type projections.
// local
fn xan_t18b_mentions_p(ty: Val, v: String, assocs: Val) -> bool {
    if (symbolp(ty) && (!ty.is_none())) {
        (ty.to_string() == v)
    } else if (!pairp(ty)) {
        None
    } else if (symbolp(head(ty)) && assocs.contains_key(head(ty).to_string())) {
        None
    } else {
        xan_t18b_mentions_list_p(tail(ty), v, assocs)
    }
}

/// Apply `xan-t18b-mentions-p` across a list of types.
// local
fn xan_t18b_mentions_list_p(xs: Val, v: String, assocs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xan_t18b_mentions_p(head(xs), v, assocs))) {
        true
    } else {
        xan_t18b_mentions_list_p(tail(xs), v, assocs)
    }
}

/// Validate that every method has a non-reserved name and mentions every trait type parameter.
// local
fn xan_t18b_chk_methods(ms: Val, tps: Val, assocs: Val, tn: String) -> Val {
    if ms.is_none() {
        cons(true, None)
    } else if al_truthy(&(xan_t9c_reserved_name_p(string_to_symbol(al_at(head(ms), 0))))) {
        cons(None, concat("Trait error: method name ", al_at(head(ms), 0), " is reserved"))
    } else {
        let miss = xan_t18b_first_unmentioned(tps, head(ms), assocs);
        if miss.is_none() {
            xan_t18b_chk_methods(tail(ms), tps, assocs, tn)
        } else {
            cons(
                None,
                concat("Trait error: method ", al_at(head(ms), 0), " of trait ", tn, " does not mention type parameter ", miss)
            )
        }
    }
}

/// First trait type parameter never mentioned by method `m`.
// local
fn xan_t18b_first_unmentioned(tps: Val, m: Val, assocs: Val) -> Val {
    if tps.is_none() {
        None
    } else if (al_truthy(&(xan_t18b_mentions_list_p(xan_t18b_param_tys(al_at(m, 1), None), head(tps), assocs))) ||
        al_truthy(&(xan_t18b_mentions_p(al_at(m, 2), head(tps), assocs)))) {
        xan_t18b_first_unmentioned(tail(tps), m, assocs)
    } else {
        head(tps)
    }
}

/// Register all method names of trait `tn` into `mmap`, rejecting cross-trait clashes.
// local
fn xan_t18b_reg_methods(ms: Val, tn: String, mmap: Val) -> Val {
    if ms.is_none() {
        cons(true, mmap)
    } else {
        let mn = al_at(head(ms), 0);
        if mmap.contains_key(mn) {
            cons(None, concat("Trait error: method ", mn, " is declared by traits ", mmap.get(mn), " and ", tn))
        } else {
            xan_t18b_reg_methods(tail(ms), tn, map_put(mmap, mn, tn))
        }
    }
}

/// Register all associated type names of trait `tn` into `amap`, rejecting cross-trait clashes.
// local
fn xan_t18b_reg_assocs(ks: Val, tn: String, amap: Val) -> Val {
    if ks.is_none() {
        cons(true, amap)
    } else {
        let an = head(ks);
        if amap.contains_key(an) {
            cons(
                None,
                concat("Trait error: associated type ", an, " is declared by traits ", amap.get(an), " and ", tn)
            )
        } else {
            xan_t18b_reg_assocs(tail(ks), tn, map_put(amap, an, tn))
        }
    }
}

/// Validate one `(trait ...)` form: checks Rule 2 on every trait and registers effect-parameterized traits in `st`.
/// Context `st` = `#(etraits mmap insts pimpls gens other-impls assocs sigs)`.
// local
fn xan_t18b_add_trait(f: Val, st: Val) -> Val {
    let hdr = head(tail(f));
    let tn = string_downcase(head(hdr).to_string());
    xan_let_ok(
        (sp(xan_t18b_split_trait_hdr(tail(hdr), tn, None, None, HashMap::new())))(body(xan_t18b_trait_body(tail(tail(f)), HashMap::new(), None, None))),
        {
            let tps = head(sp);
            let eps = tail(sp);
            let assocs = al_at(body, 0);
            let methods = al_at(body, 1);
            let supers = al_at(body, 2);
            xan_let_ok(
                (_me(xan_t18b_chk_method_effs(methods, eps, tn)))(),
                (if eps.is_none() { cons(true, st) } else { (if tps.is_none() { cons(None, concat("Trait error: trait ", tn, " needs at least one type parameter")) } else { {
                    let tp_strs = xan_t18b_strs(tps);
                    xan_let_ok(
                        (_dup(
                            if (al_at(st, 0)).contains_key(tn) {
                                cons(None, concat("Trait error: duplicate trait ", tn))
                            } else {
                                cons(true, None)
                            }
                        ))(
                            _ms(xan_t18b_chk_methods(methods, tp_strs, assocs, tn)),
                            vm(xan_t18b_build_varmap(eps, xan_t18b_pol_methods(methods, eps, HashMap::new()), tn, HashMap::new())),
                            mm2(xan_t18b_reg_methods(methods, tn, al_at(st, 1))),
                            am2(xan_t18b_reg_assocs(map_keys(assocs), tn, al_at(st, 6)))
                        ),
                        {
                            let trec = vec![tn, tp_strs, eps, vm, assocs, methods, supers];
                            cons(
                                true,
                                vec![
                                    map_put(al_at(st, 0), tn, trec),
                                    mm2,
                                    al_at(st, 2),
                                    al_at(st, 3),
                                    al_at(st, 4),
                                    al_at(st, 5),
                                    am2,
                                    al_at(st, 7)
                                ]
                            )
                        }
                    )
                } }) })
            )
        }
    )
}

/// Collect all traits in `forms`, validating Rule 2 on every trait and indexing effect-parameterized traits.
// local
fn xan_t18b_collect_traits(forms: Val, st: Val) -> Val {
    if forms.is_none() {
        cons(true, st)
    } else if (pairp(head(forms)) &&
        al_eq(head(head(forms)), sym("trait")) &&
        al_truthy(&(xan_proper_list_p(head(forms)))) &&
        pairp(tail(head(forms))) &&
        pairp(head(tail(head(forms)))) &&
        symbolp(head(head(tail(head(forms)))))) {
        xan_let_ok((st2(xan_t18b_add_trait(head(forms), st)))(), xan_t18b_collect_traits(tail(forms), st2))
    } else {
        xan_t18b_collect_traits(tail(forms), st)
    }
}

/// Reject shorthand `(a Trait)` constraints when `Trait` is an effect-parameterized trait (Section 3.2 rule 10).
// local
fn xan_t18b_chk_shorthand_list(ps: Val, etraits: Val, ctx: String) -> Val {
    if (!pairp(ps)) {
        cons(true, None)
    } else if al_eq(head(ps), sym(":where")) {
        cons(true, None)
    } else if (pairp(head(ps)) &&
        al_truthy(&(xan_proper_list_p(head(ps)))) &&
        (xan_proper_list_len(head(ps)) >= 2) &&
        symbolp(head(head(ps)))) {
        let bad = xan_t18b_first_etrait(tail(head(ps)), etraits);
        if (!bad.is_none()) {
            cons(
                None,
                concat("Type error: constraint (", head(head(ps)).to_string(), " ", bad, ") in ", ctx, " must give the effect arguments of trait ", bad, "; write :where (", bad, " ", head(head(ps)).to_string(), " !e)")
            )
        } else {
            xan_t18b_chk_shorthand_list(tail(ps), etraits, ctx)
        }
    } else {
        xan_t18b_chk_shorthand_list(tail(ps), etraits, ctx)
    }
}

/// First symbol in `ts` naming an effect-parameterized trait in `etraits`, or nil.
// local
fn xan_t18b_first_etrait(ts: Val, etraits: Val) -> Val {
    if (!pairp(ts)) {
        None
    } else if (symbolp(head(ts)) && etraits.contains_key(string_downcase(head(ts).to_string()))) {
        string_downcase(head(ts).to_string())
    } else {
        xan_t18b_first_etrait(tail(ts), etraits)
    }
}

/// Check every constrained generic and parameterized impl header in `forms` against Rule 10 shorthand.
// local
fn xan_t18b_chk_all_shorthand(forms: Val, etraits: Val) -> Val {
    if forms.is_none() {
        cons(true, None)
    } else {
        let f = head(forms);
        if (pairp(f) &&
            al_truthy(&(xan_def_head_p(head(f)))) &&
            pairp(tail(f)) &&
            pairp(head(tail(f))) &&
            al_truthy(&(xan_proper_list_p(head(tail(f)))))) {
            xan_let_ok(
                (_r(xan_t18b_chk_shorthand_list(tail(head(tail(f))), etraits, string_downcase(head(head(tail(f))).to_string()))))(),
                xan_t18b_chk_all_shorthand(tail(forms), etraits)
            )
        } else if (al_truthy(&(xan_t15_pimpl_p(f))) && pairp(head(tail(f)))) {
            xan_let_ok(
                (_r(xan_t18b_chk_shorthand_list(head(tail(f)), etraits, concat("impl of ", string_downcase((head(nth(2, f))).to_string())))))(),
                xan_t18b_chk_all_shorthand(tail(forms), etraits)
            )
        } else {
            xan_t18b_chk_all_shorthand(tail(forms), etraits)
        }
    }
}

/// Split impl head args `(T1 ... Tn [E1 ... Ek])` into `(cons types effs)` given `n` type params and `m` effect params.
// local
fn xan_t18b_split_impl_args(raw: Val, n: i64, m: i64, tn: String) -> Val {
    let len_r = xan_proper_list_len(raw);
    if (len_r < n) {
        cons(
            None,
            concat("Type error: trait ", tn, " expects ", n.to_string(), " type arguments, got ", len_r.to_string())
        )
    } else if (len_r > al_wrap((n + m))) {
        cons(
            None,
            concat("Impl error: too many effect arguments for trait ", tn, " (expected at most ", m.to_string(), ")")
        )
    } else {
        let tys = xan_t15_taken(raw, n);
        let effs = xan_t15_dropn(raw, n);
        if (!al_truthy(&(xan_t18b_eff_arg_list_p(effs)))) {
            cons(None, concat("Impl error: invalid effect argument in impl of trait ", tn))
        } else {
            cons(true, cons(tys, xan_t18b_pad_effs(effs, m)))
        }
    }
}

/// Pad an effect argument list to length `m` with `nil` (`!pure`).
// local
fn xan_t18b_pad_effs(es: Val, m: i64) -> Val {
    if (m <= 0) {
        None
    } else if pairp(es) {
        cons(head(es), xan_t18b_pad_effs(tail(es), al_wrap((m - 1))))
    } else {
        cons(None, xan_t18b_pad_effs(None, al_wrap((m - 1))))
    }
}

/// Normalize a list of effect args under `em` and allowed `eps`, failing if any effect var is disallowed.
// local
fn xan_t18b_norm_eff_list(es: Val, em: Val, eps: Val, acc: Val) -> Val {
    if es.is_none() {
        cons(true, reverse(acc))
    } else {
        let r = xan_t18b_eff_norm(head(es), em, eps);
        if head(r).is_none() {
            r
        } else {
            xan_t18b_norm_eff_list(tail(es), em, eps, cons(tail(r), acc))
        }
    }
}

/// Extract the declared effect clause from an impl member `def` form, returning `(cons ok norm-eff)`.
// local
fn xan_t18b_def_eff(d: Val, em: Val, eps: Val) -> Val {
    let rest0 = tail(tail(tail(d)));
    let rest1 = if (pairp(rest0) && al_truthy(&(xan_arrow_sym_p(head(rest0)))) && pairp(tail(rest0))) {
        tail(tail(rest0))
    } else {
        rest0
    };
    let raw_eff = if (pairp(rest1) && al_truthy(&(xan_t18b_method_cap_p(head(rest1)))) && pairp(tail(rest1))) {
        head(rest1)
    } else {
        None
    };
    xan_t18b_eff_norm(raw_eff, em, eps)
}

/// Check that every impl method's declared effect clause matches `norm(sigma(trait_method_eff))` (Rule 8).
// local
fn xan_t18b_chk_impl_effs(ms: Val, defs: Val, em: Val, eps: Val, tn: String, ty: String) -> Val {
    if ms.is_none() {
        cons(true, None)
    } else {
        let m = head(ms);
        let mn = al_at(m, 0);
        let d = al_map_get_or(defs, mn, None);
        if d.is_none() {
            xan_t18b_chk_impl_effs(tail(ms), defs, em, eps, tn, ty)
        } else {
            let exp = xan_t18b_eff_norm(al_at(m, 3), em, eps);
            let got = xan_t18b_def_eff(d, em, eps);
            if (head(exp).is_none() || head(got).is_none() || (!(tail(exp) == tail(got)))) {
                cons(
                    None,
                    concat("Impl error: method ", mn, " of trait ", tn, " for ", ty, " declares effects that differ from the trait")
                )
            } else {
                xan_t18b_chk_impl_effs(tail(ms), defs, em, eps, tn, ty)
            }
        }
    }
}

/// Find the first impure `(ep . eff)` binding of a concrete instance (or method with concrete cap), or nil if all pure.
// local
fn xan_t18b_impure_info(tr: Val, ty: String, norm_effs: Val) -> Val {
    let hit = xan_t18b_first_impure_ep(al_at(tr, 2), norm_effs);
    if (!hit.is_none()) {
        vec![al_at(tr, 0), ty, head(hit), xan_t18b_eff_fmt(tail(hit))]
    } else {
        let mhit = xan_t18b_first_impure_method(al_at(tr, 5), xan_t15_zip_map(al_at(tr, 2), norm_effs, HashMap::new()));
        if mhit.is_none() {
            None
        } else {
            vec![al_at(tr, 0), ty, head(al_at(tr, 2)), xan_t18b_eff_fmt(mhit)]
        }
    }
}

/// First `(ep . eff)` pair where `eff` is non-empty, or nil.
// local
fn xan_t18b_first_impure_ep(eps: Val, effs: Val) -> Val {
    if (eps.is_none() || effs.is_none()) {
        None
    } else if (!head(effs).is_none()) {
        cons(head(eps), head(effs))
    } else {
        xan_t18b_first_impure_ep(tail(eps), tail(effs))
    }
}

/// First method whose normalized substituted effect is non-empty, or nil.
// local
fn xan_t18b_first_impure_method(ms: Val, em: Val) -> Val {
    if ms.is_none() {
        None
    } else {
        let r = xan_t18b_eff_norm(al_at(head(ms), 3), em, None);
        if (al_truthy(&(head(r))) && (!tail(r).is_none())) {
            tail(r)
        } else {
            xan_t18b_first_impure_method(tail(ms), em)
        }
    }
}

/// Format a concrete type tuple as space-separated canonical keys.
// local
fn xan_t18b_tuple_text(tup: Val) -> String {
    if tup.is_none() {
        ""
    } else if tail(tup).is_none() {
        format_sexp(head(tup))
    } else {
        concat(format_sexp(head(tup)), " ", xan_t18b_tuple_text(tail(tup)))
    }
}

/// Substitute effect map `em` (`"!e" -> norm-cap-list`) inside `(fn (...) R eff)` annotations of type `ty`.
// local
fn xan_t18b_subst_eff_ty(ty: Val, em: Val) -> Val {
    if (!pairp(ty)) {
        ty
    } else if al_eq(head(ty), sym("quote")) {
        ty
    } else if ((al_truthy(&(xan_t18b_is(head(ty), "fn"))) || al_truthy(&(xan_t18b_is(head(ty), "function")))) &&
        al_truthy(&(xan_proper_list_p(ty))) &&
        (xan_proper_list_len(ty) == 4)) {
        let ps = xan_t18b_subst_eff_ty_list(head(tail(ty)), em);
        let rt = xan_t18b_subst_eff_ty(nth(2, ty), em);
        let nr = xan_t18b_eff_norm(nth(3, ty), em, None);
        let ne = if al_truthy(&(head(nr))) {
            (if tail(nr).is_none() { sym("!pure") } else { xan_t18b_eff_to_ast(tail(nr)) })
        } else {
            nth(3, ty)
        };
        vec![head(ty), ps, rt, ne]
    } else {
        cons(xan_t18b_subst_eff_ty(head(ty), em), xan_t18b_subst_eff_ty_list(tail(ty), em))
    }
}

/// Apply `xan-t18b-subst-eff-ty` across a list of types.
// local
fn xan_t18b_subst_eff_ty_list(xs: Val, em: Val) -> Val {
    if (!pairp(xs)) {
        xs
    } else {
        cons(xan_t18b_subst_eff_ty(head(xs), em), xan_t18b_subst_eff_ty_list(tail(xs), em))
    }
}

/// Substitute type bindings `bm` and effect bindings `em` in def `d`, updating its capability clause cleanly.
// local
fn xan_t18b_subst_def(d: Val, bm: Val, em: Val) -> Val {
    let d1 = xan_t15_map_annots(
        d,
        (|ty| {
            xan_t18b_subst_eff_ty(xan_t15_tsubst(ty, bm), em)
        })
    );
    let rest0 = tail(tail(tail(d1)));
    let has_ret = if pairp(rest0) {
        (if al_truthy(&(xan_arrow_sym_p(head(rest0)))) { pairp(tail(rest0)) } else { None })
    } else {
        None
    };
    let rest1 = (if al_truthy(&(has_ret)) { tail(tail(rest0)) } else { rest0 });
    let has_cap = if pairp(rest1) {
        (if al_truthy(&(xan_t18b_method_cap_p(head(rest1)))) { pairp(tail(rest1)) } else { None })
    } else {
        None
    };
    let body = (if al_truthy(&(has_cap)) { tail(rest1) } else { rest1 });
    let nr = if al_truthy(&(has_cap)) {
        xan_t18b_eff_norm(head(rest1), em, None)
    } else {
        cons(true, None)
    };
    let ncap = if (al_truthy(&(has_cap)) && al_truthy(&(head(nr))) && (!tail(nr).is_none())) {
        xan_t18b_eff_to_ast(tail(nr))
    } else {
        None
    };
    let tail1 = (if ncap.is_none() { body } else { cons(ncap, body) });
    let tail2 = (if al_truthy(&(has_ret)) { cons(head(rest0), cons(head(tail(rest0)), tail1)) } else { tail1 });
    cons(head(d1), cons(head(tail(d1)), cons(nth(2, d1), tail2)))
}

/// Split impl member forms into `#(defs binds)`.
// local
fn xan_t18b_impl_members(ms: Val, defs: Val, binds: Val, tn: String) -> Val {
    if (!pairp(ms)) {
        cons(true, vec![defs, binds])
    } else if (pairp(head(ms)) &&
        al_truthy(&(xan_def_head_p(head(head(ms))))) &&
        pairp(tail(head(ms))) &&
        symbolp(head(tail(head(ms))))) {
        let mn = string_downcase(head(tail(head(ms))).to_string());
        if defs.contains_key(mn) {
            cons(None, concat("Impl error: method ", mn, " defined twice in an impl of ", tn))
        } else {
            xan_t18b_impl_members(tail(ms), map_put(defs, mn, head(ms)), binds, tn)
        }
    } else if (pairp(head(ms)) &&
        al_truthy(&(xan_t18b_is(head(head(ms)), ":type"))) &&
        (xan_proper_list_len(head(ms)) == 3) &&
        symbolp(head(tail(head(ms))))) {
        let an = head(tail(head(ms))).to_string();
        if binds.contains_key(an) {
            cons(None, concat("Impl error: associated type ", an, " bound twice in an impl of ", tn))
        } else {
            xan_t18b_impl_members(tail(ms), defs, map_put(binds, an, nth(2, head(ms))), tn)
        }
    } else {
        cons(None, concat("Impl error: malformed impl member in an impl of ", tn))
    }
}

/// Check impl completeness: all methods defined or defaulted, no unknown methods, all associated types bound.
// local
fn xan_t18b_chk_impl_complete(tr: Val, defs: Val, binds: Val, what: String) -> Val {
    let miss = xan_t18b_missing_method(al_at(tr, 5), defs);
    let unk = xan_t18b_unknown_key(map_keys(defs), xan_t18b_mset(al_at(tr, 5), HashMap::new()));
    let unb = xan_t18b_unknown_key(map_keys(al_at(tr, 4)), binds);
    let stray = xan_t18b_unknown_key(map_keys(binds), al_at(tr, 4));
    if (!miss.is_none()) {
        cons(
            None,
            concat("Impl error: impl of trait ", al_at(tr, 0), " for ", what, " does not define method ", miss)
        )
    } else if (!unk.is_none()) {
        cons(None, concat("Impl error: ", unk, " is not a method of trait ", al_at(tr, 0)))
    } else if (!unb.is_none()) {
        cons(
            None,
            concat("Impl error: impl of trait ", al_at(tr, 0), " for ", what, " does not bind associated type ", unb)
        )
    } else if (!stray.is_none()) {
        cons(None, concat("Impl error: ", stray, " is not an associated type of trait ", al_at(tr, 0)))
    } else {
        cons(true, None)
    }
}

/// First method with neither an impl def nor a default body.
// local
fn xan_t18b_missing_method(ms: Val, defs: Val) -> Val {
    if ms.is_none() {
        None
    } else if (defs.contains_key(al_at(head(ms), 0)) || (!((al_at(head(ms), 5)).is_none()))) {
        xan_t18b_missing_method(tail(ms), defs)
    } else {
        al_at(head(ms), 0)
    }
}

/// Method names as a lookup map.
// local
fn xan_t18b_mset(ms: Val, acc: Val) -> Val {
    if ms.is_none() {
        acc
    } else {
        xan_t18b_mset(tail(ms), map_put(acc, al_at(head(ms), 0), true))
    }
}

/// First key in `ks` absent from map `m`.
// local
fn xan_t18b_unknown_key(ks: Val, m: Val) -> Val {
    if ks.is_none() {
        None
    } else if m.contains_key(head(ks)) {
        xan_t18b_unknown_key(tail(ks), m)
    } else {
        head(ks)
    }
}

/// Parse and register one concrete impl of an effect-parameterized trait.
// local
fn xan_t18b_add_cimpl(f: Val, st: Val) -> Val {
    let head_2 = head(tail(f));
    let tn = string_downcase(head(head_2).to_string());
    let tr = (al_at(st, 0)).get(tn);
    xan_let_ok(
        (sp(xan_t18b_split_impl_args(tail(head_2), xan_proper_list_len(al_at(tr, 1)), xan_proper_list_len(al_at(tr, 2)), tn)))(),
        {
            let tup = head(sp);
            let eff_raw = tail(sp);
            let ty = xan_t18b_tuple_text(tup);
            let ev = xan_t18b_first_evar(eff_raw);
            if (!ev.is_none()) {
                cons(
                    None,
                    concat("Impl error: concrete impl of trait ", tn, " for ", ty, " cannot use effect variable ", ev)
                )
            } else {
                xan_let_ok(
                    (ne(xan_t18b_norm_eff_list(eff_raw, HashMap::new(), None, None)))(
                        mb(xan_t18b_impl_members(tail(tail(f)), HashMap::new(), HashMap::new(), tn)),
                        _c(xan_t18b_chk_impl_complete(tr, al_at(mb, 0), al_at(mb, 1), ty)),
                        _e(xan_t18b_chk_impl_effs(al_at(tr, 5), al_at(mb, 0), xan_t15_zip_map(al_at(tr, 2), ne, HashMap::new()), None, tn, ty))
                    ),
                    {
                        let imp = xan_t18b_impure_info(tr, ty, ne);
                        let inst = vec![tn, tup, ne, al_at(mb, 0), al_at(mb, 1), sym("concrete"), imp.is_none(), imp];
                        cons(
                            true,
                            vec![
                                al_at(st, 0),
                                al_at(st, 1),
                                map_put(al_at(st, 2), tn, xan_append_fast(al_map_get_or(al_at(st, 2), tn, None), vec![inst])),
                                al_at(st, 3),
                                al_at(st, 4),
                                al_at(st, 5),
                                al_at(st, 6),
                                al_at(st, 7)
                            ]
                        )
                    }
                )
            }
        }
    )
}

/// Split a parameterized impl parameter list `(iparam ... [:where c ...])` into `#(tdecls ieps wcs)`.
// local
fn xan_t18b_parse_pimpl_hdr(ps: Val, tdecls: Val, ieps: Val) -> Val {
    if (!pairp(ps)) {
        cons(true, vec![reverse(tdecls), reverse(ieps), None])
    } else if al_eq(head(ps), sym(":where")) {
        if tail(ps).is_none() {
            cons(None, "Type error: :where needs at least one constraint")
        } else {
            cons(true, vec![reverse(tdecls), reverse(ieps), tail(ps)])
        }
    } else if al_truthy(&(xan_sym_bang_p(head(ps)))) {
        if al_truthy(&(xan_eff_var_p(head(ps)))) {
            xan_t18b_parse_pimpl_hdr(tail(ps), tdecls, cons(string_downcase(head(ps).to_string()), ieps))
        } else {
            cons(None, concat("Impl error: invalid effect parameter ", string_downcase(head(ps).to_string())))
        }
    } else if pairp(head(ps)) {
        xan_t18b_parse_pimpl_hdr(tail(ps), cons(xan_t18b_strs(head(ps)), tdecls), ieps)
    } else {
        xan_t18b_parse_pimpl_hdr(tail(ps), cons(vec![head(ps).to_string()], tdecls), ieps)
    }
}

/// First impl effect parameter in `ieps` not occurring in effect position of any `:where` constraint in `wcs`.
// local
fn xan_t18b_undetermined_iep(ieps: Val, wcs: Val, etraits: Val) -> Val {
    if ieps.is_none() {
        None
    } else if al_truthy(&(xan_t18b_iep_in_where_p(head(ieps), wcs, etraits))) {
        xan_t18b_undetermined_iep(tail(ieps), wcs, etraits)
    } else {
        head(ieps)
    }
}

/// True when effect var `ep` appears in the effect argument position of at least one trait constraint in `wcs`.
// local
fn xan_t18b_iep_in_where_p(ep: String, wcs: Val, etraits: Val) -> bool {
    if (!pairp(wcs)) {
        None
    } else {
        let c = head(wcs);
        if (pairp(c) && symbolp(head(c)) && etraits.contains_key(string_downcase(head(c).to_string()))) {
            let tr = etraits.get(string_downcase(head(c).to_string()));
            let ea = xan_t15_dropn(tail(c), xan_proper_list_len(al_at(tr, 1)));
            if al_truthy(&(xan_t18b_eff_mentions_p(ea, ep))) {
                true
            } else {
                xan_t18b_iep_in_where_p(ep, tail(wcs), etraits)
            }
        } else {
            xan_t18b_iep_in_where_p(ep, tail(wcs), etraits)
        }
    }
}

/// True when effect var string `ep` occurs inside effect list/atom `e`.
// local
fn xan_t18b_eff_mentions_p(e: Val, ep: String) -> bool {
    if e.is_none() {
        None
    } else if symbolp(e) {
        (string_downcase(e.to_string()) == ep)
    } else if pairp(e) {
        al_or(xan_t18b_eff_mentions_p(head(e), ep), || xan_t18b_eff_mentions_p(tail(e), ep))
    } else {
        None
    }
}

/// Parse and register one parameterized impl of an effect-parameterized trait.
// local
fn xan_t18b_add_pimpl(f: Val, st: Val) -> Val {
    let head_2 = nth(2, f);
    let tn = string_downcase(head(head_2).to_string());
    let tr = (al_at(st, 0)).get(tn);
    xan_let_ok(
        (ph(xan_t18b_parse_pimpl_hdr(head(tail(f)), None, None)))(
            sp(xan_t18b_split_impl_args(tail(head_2), xan_proper_list_len(al_at(tr, 1)), xan_proper_list_len(al_at(tr, 2)), tn)),
            mb(xan_t18b_impl_members(xan_t15_dropn(f, 3), HashMap::new(), HashMap::new(), tn))
        ),
        {
            let tdecls = al_at(ph, 0);
            let ieps = al_at(ph, 1);
            let wcs = al_at(ph, 2);
            let pats = head(sp);
            let peffs = tail(sp);
            let undet = xan_t18b_undetermined_iep(ieps, wcs, al_at(st, 0));
            if (!undet.is_none()) {
                cons(
                    None,
                    concat("Impl error: effect parameter ", undet, " of impl of trait ", tn, " is not determined by a :where constraint")
                )
            } else {
                xan_let_ok(
                    (ne(xan_t18b_norm_eff_list(peffs, HashMap::new(), ieps, None)))(
                        _c(xan_t18b_chk_impl_complete(tr, al_at(mb, 0), al_at(mb, 1), xan_t18b_tuple_text(pats))),
                        _e(xan_t18b_chk_impl_effs(al_at(tr, 5), al_at(mb, 0), xan_t15_zip_map(al_at(tr, 2), ne, HashMap::new()), ieps, tn, xan_t18b_tuple_text(pats)))
                    ),
                    {
                        let pi = vec![tn, tdecls, ieps, wcs, pats, peffs, al_at(mb, 0), al_at(mb, 1)];
                        cons(
                            true,
                            vec![
                                al_at(st, 0),
                                al_at(st, 1),
                                al_at(st, 2),
                                map_put(al_at(st, 3), tn, cons(pi, al_map_get_or(al_at(st, 3), tn, None))),
                                al_at(st, 4),
                                al_at(st, 5),
                                al_at(st, 6),
                                al_at(st, 7)
                            ]
                        )
                    }
                )
            }
        }
    )
}

/// True when `f` is an `(impl ...)` targeting a trait in `etraits`.
// local
fn xan_t18b_impl_of_etrait_p(f: Val, etraits: Val) -> bool {
    if pairp(f) {
        if al_eq(head(f), sym("impl")) {
            if al_truthy(&(xan_proper_list_p(f))) {
                if (xan_proper_list_len(f) >= 2) {
                    {
                        let h = (if al_truthy(&(xan_t15_pimpl_p(f))) { nth(2, f) } else { head(tail(f)) });
                        (pairp(h) && (symbolp(head(h)) && etraits.contains_key(string_downcase(head(h).to_string()))))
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

/// Collect all impls of effect-parameterized traits and index non-effect concrete impls for mixed constraints.
// local
fn xan_t18b_collect_impls(forms: Val, st: Val) -> Val {
    if forms.is_none() {
        cons(true, st)
    } else if al_truthy(&(xan_t18b_impl_of_etrait_p(head(forms), al_at(st, 0)))) {
        xan_let_ok(
            (st2(
                if al_truthy(&(xan_t15_pimpl_p(head(forms)))) {
                    xan_t18b_add_pimpl(head(forms), st)
                } else {
                    xan_t18b_add_cimpl(head(forms), st)
                }
            ))(),
            xan_t18b_collect_impls(tail(forms), st2)
        )
    } else if (pairp(head(forms)) &&
        al_eq(head(head(forms)), sym("impl")) &&
        al_truthy(&(xan_proper_list_p(head(forms)))) &&
        (!al_truthy(&(xan_t15_pimpl_p(head(forms))))) &&
        pairp(head(tail(head(forms)))) &&
        symbolp(head(head(tail(head(forms))))) &&
        pairp(tail(head(tail(head(forms)))))) {
        let h = head(tail(head(forms)));
        let tn = string_downcase(head(h).to_string());
        let k = format_sexp(tail(h));
        xan_t18b_collect_impls(tail(forms), vec![
            al_at(st, 0),
            al_at(st, 1),
            al_at(st, 2),
            al_at(st, 3),
            al_at(st, 4),
            map_put(al_at(st, 5), tn, cons(k, al_map_get_or(al_at(st, 5), tn, None))),
            al_at(st, 6),
            al_at(st, 7)
        ])
    } else {
        xan_t18b_collect_impls(tail(forms), st)
    }
}

/// First elements of a list of lists.
// local
fn xan_t18b_map_car(xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else {
        cons(head(head(xs)), xan_t18b_map_car(tail(xs)))
    }
}

/// Two impl target patterns unify (ignoring effect arguments, per Rule 11).
// local
fn xan_t18b_unify_pos(p: Val, q: Val, vp: Val, vq: Val) -> bool {
    if (symbolp(p) && (!p.is_none()) && (!((member(p.to_string(), vp)).is_none()))) {
        true
    } else if (symbolp(q) && (!q.is_none()) && (!((member(q.to_string(), vq)).is_none()))) {
        true
    } else if (pairp(p) &&
        pairp(q) &&
        al_eq(head(p), head(q)) &&
        (xan_proper_list_len(p) == xan_proper_list_len(q))) {
        xan_t18b_unify_list(tail(p), tail(q), vp, vq)
    } else {
        (format_sexp(p) == format_sexp(q))
    }
}

/// Apply `xan-t18b-unify-pos` across equal-length pattern lists.
// local
fn xan_t18b_unify_list(ps: Val, qs: Val, vp: Val, vq: Val) -> bool {
    if (!pairp(ps)) {
        true
    } else if al_truthy(&(xan_t18b_unify_pos(head(ps), head(qs), vp, vq))) {
        xan_t18b_unify_list(tail(ps), tail(qs), vp, vq)
    } else {
        None
    }
}

/// Coherence check (Rule 11): no two impls of one effect trait may have unifying target tuples (effects excluded).
// local
fn xan_t18b_chk_overlap(tns: Val, st: Val) -> Val {
    if tns.is_none() {
        cons(true, None)
    } else {
        let tn = head(tns);
        let c_pats = xan_t18b_inst_pats(al_map_get_or(al_at(st, 2), tn, None), None);
        let p_pats = xan_t18b_pimpl_pats(al_map_get_or(al_at(st, 3), tn, None), None);
        let bad = xan_t18b_first_overlap(xan_append_fast(c_pats, p_pats));
        if bad.is_none() {
            xan_t18b_chk_overlap(tail(tns), st)
        } else {
            cons(None, concat("Impl error: overlapping impls of trait ", tn, " for ", bad))
        }
    }
}

/// Extract `(tuple . nil)` pairs for concrete instances.
// local
fn xan_t18b_inst_pats(is: Val, acc: Val) -> Val {
    if is.is_none() {
        acc
    } else if al_eq(al_at(head(is), 5), sym("concrete")) {
        xan_t18b_inst_pats(tail(is), cons(cons(al_at(head(is), 1), None), acc))
    } else {
        xan_t18b_inst_pats(tail(is), acc)
    }
}

/// Extract `(pats . vars)` pairs for parameterized impls.
// local
fn xan_t18b_pimpl_pats(pis: Val, acc: Val) -> Val {
    if pis.is_none() {
        acc
    } else {
        xan_t18b_pimpl_pats(tail(pis), cons(cons(al_at(head(pis), 4), xan_t18b_map_car(al_at(head(pis), 1))), acc))
    }
}

/// First overlapping pair of `(pats . vars)` entries, formatted as `(<t1>) and (<t2>)`.
// local
fn xan_t18b_first_overlap(pats: Val) -> Val {
    if pats.is_none() {
        None
    } else {
        let hit = xan_t18b_overlap_with(head(pats), tail(pats));
        if hit.is_none() {
            xan_t18b_first_overlap(tail(pats))
        } else {
            hit
        }
    }
}

/// Check one pattern against all later patterns.
// local
fn xan_t18b_overlap_with(p: Val, qs: Val) -> Val {
    if qs.is_none() {
        None
    } else if al_truthy(&(xan_t18b_unify_list(head(p), head(head(qs)), tail(p), tail(head(qs))))) {
        concat("(", xan_t18b_tuple_text(head(p)), ") and (", xan_t18b_tuple_text(head(head(qs))), ")")
    } else {
        xan_t18b_overlap_with(p, tail(qs))
    }
}

/// Look up an instance of effect trait `tn` at exact concrete type tuple `tup`, or nil.
pub fn xan_t18b_find_inst(tn: String, tup: Val, st: Val) -> Val {
    xan_t18b_find_inst_loop(al_map_get_or(al_at(st, 2), tn, None), format_sexp(tup))
}

/// Loop helper of `xan-t18b-find-inst`.
// local
fn xan_t18b_find_inst_loop(is: Val, k: String) -> Val {
    if is.is_none() {
        None
    } else if (format_sexp(al_at(head(is), 1)) == k) {
        head(is)
    } else {
        xan_t18b_find_inst_loop(tail(is), k)
    }
}

/// Check whether a concrete tuple `tup` satisfies plain trait `tn` in `other-impls`.
// local
fn xan_t18b_other_impl_p(tn: String, tup: Val, st: Val) -> bool {
    (!((member(format_sexp(tup), al_map_get_or(al_at(st, 5), tn, None))).is_none()))
}

/// True when every variable in `vars` is bound in `bm`.
// local
fn xan_t18b_all_bound(vars: Val, bm: Val) -> bool {
    if vars.is_none() {
        true
    } else if bm.contains_key(head(vars)) {
        xan_t18b_all_bound(tail(vars), bm)
    } else {
        None
    }
}

/// Substitute `bm` across a list of types.
// local
fn xan_t18b_tsubst_list(xs: Val, bm: Val) -> Val {
    if (!pairp(xs)) {
        xs
    } else {
        cons(xan_t15_tsubst(head(xs), bm), xan_t18b_tsubst_list(tail(xs), bm))
    }
}

/// Bind or variance-check effect arguments `eas` against concrete instance effects `ieffs` of trait `tr`.
/// Returns `(cons ok updated-em)` or `(cons nil (vec tn ty-text ep actual-str req-str var-name))`.
// local
fn xan_t18b_match_eff_args(eas: Val, ieffs: Val, eps: Val, varmap: Val, em: Val, iep_set: Val, tn: String, ty: String) -> Val {
    if (eas.is_none() || ieffs.is_none() || eps.is_none()) {
        cons(true, em)
    } else {
        let ea = head(eas);
        let actual = head(ieffs);
        let ep = head(eps);
        if (al_truthy(&(xan_eff_var_p(ea))) &&
            (!((member(string_downcase(ea.to_string()), iep_set)).is_none()))) {
            let ev = string_downcase(ea.to_string());
            let u = xan_t18b_eff_union(al_map_get_or(em, ev, None), actual);
            xan_t18b_match_eff_args(tail(eas), tail(ieffs), tail(eps), varmap, map_put(em, ev, u), iep_set, tn, ty)
        } else {
            let nr = xan_t18b_eff_norm(ea, HashMap::new(), None);
            if (al_truthy(&(head(nr))) &&
                al_truthy(&(xan_t18b_eff_compat_p(varmap.get(ep), actual, tail(nr))))) {
                xan_t18b_match_eff_args(tail(eas), tail(ieffs), tail(eps), varmap, em, iep_set, tn, ty)
            } else {
                cons(
                    None,
                    vec![
                        tn,
                        ty,
                        ep,
                        xan_t18b_eff_fmt(actual),
                        xan_t18b_eff_fmt((if al_truthy(&(head(nr))) { tail(nr) } else { None })),
                        xan_t18b_var_name(varmap.get(ep))
                    ]
                )
            }
        }
    }
}

/// Check shorthand bounds `tdecls` and `:where` constraints `wcs` of a parameterized impl under `bm`, returning `(cons ok em)`.
// local
fn xan_t18b_pimpl_check_cs(wcs: Val, bm: Val, em: Val, ieps: Val, st: Val) -> Val {
    if wcs.is_none() {
        cons(true, em)
    } else {
        let c = head(wcs);
        if (!(pairp(c) && symbolp(head(c)))) {
            cons(None, None)
        } else if (al_at(st, 0)).contains_key(string_downcase(head(c).to_string())) {
            let tn2 = string_downcase(head(c).to_string());
            let tr2 = (al_at(st, 0)).get(tn2);
            let n2 = xan_proper_list_len(al_at(tr2, 1));
            let m2 = xan_proper_list_len(al_at(tr2, 2));
            let tup2 = xan_t18b_tsubst_list(xan_t15_taken(tail(c), n2), bm);
            let ea2 = xan_t18b_pad_effs(xan_t15_dropn(tail(c), n2), m2);
            let inst2 = xan_t18b_find_inst(tn2, tup2, st);
            if inst2.is_none() {
                cons(None, None)
            } else {
                let mr = xan_t18b_match_eff_args(ea2, al_at(inst2, 2), al_at(tr2, 2), al_at(tr2, 3), em, ieps, tn2, xan_t18b_tuple_text(tup2));
                if head(mr).is_none() {
                    cons(None, None)
                } else {
                    xan_t18b_pimpl_check_cs(tail(wcs), bm, tail(mr), ieps, st)
                }
            }
        } else {
            let tn2 = string_downcase(head(c).to_string());
            let tup2 = xan_t18b_tsubst_list(tail(c), bm);
            if al_truthy(&(xan_t18b_other_impl_p(tn2, tup2, st))) {
                xan_t18b_pimpl_check_cs(tail(wcs), bm, em, ieps, st)
            } else {
                cons(None, None)
            }
        }
    }
}

/// Check legacy single-parameter shorthand bounds in `tdecls`.
// local
fn xan_t18b_pimpl_shorthand_ok(tdecls: Val, bm: Val, st: Val) -> bool {
    if tdecls.is_none() {
        true
    } else if al_truthy(&(xan_t18b_has_all_other(tail(head(tdecls)), bm.get(head(head(tdecls))), st))) {
        xan_t18b_pimpl_shorthand_ok(tail(tdecls), bm, st)
    } else {
        None
    }
}

/// True when type `ty` implements every plain trait in `trs`.
// local
fn xan_t18b_has_all_other(trs: Val, ty: Val, st: Val) -> bool {
    if trs.is_none() {
        true
    } else if al_truthy(&(xan_t18b_other_impl_p(string_downcase(head(trs)), vec![ty], st))) {
        xan_t18b_has_all_other(tail(trs), ty, st)
    } else {
        None
    }
}

/// Try instantiating parameterized impl `pi` at concrete tuple `tup`; returns concrete instance vec or nil.
// local
fn xan_t18b_pimpl_try(pi: Val, tup: Val, st: Val) -> Val {
    let vars = xan_t18b_map_car(al_at(pi, 1));
    let m = xan_t15_match_list(al_at(pi, 4), tup, vars, HashMap::new(), HashMap::new());
    if (head(m).is_none() ||
        (!(al_truthy(&(xan_t18b_all_bound(vars, tail(m)))))) ||
        (!(al_truthy(&(xan_t18b_pimpl_shorthand_ok(al_at(pi, 1), tail(m), st)))))) {
        None
    } else {
        let cr = xan_t18b_pimpl_check_cs(al_at(pi, 3), tail(m), HashMap::new(), al_at(pi, 2), st);
        if head(cr).is_none() {
            None
        } else {
            let em = tail(cr);
            let nr = xan_t18b_norm_eff_list(al_at(pi, 5), em, None, None);
            if head(nr).is_none() {
                None
            } else {
                let tr = (al_at(st, 0)).get(al_at(pi, 0));
                let ty = xan_t18b_tuple_text(tup);
                let sdefs = xan_t18b_subst_defs(map_keys(al_at(pi, 6)), al_at(pi, 6), tail(m), em, HashMap::new());
                let sbinds = xan_t18b_subst_binds(map_keys(al_at(pi, 7)), al_at(pi, 7), tail(m), HashMap::new());
                let imp = xan_t18b_impure_info(tr, ty, tail(nr));
                vec![al_at(pi, 0), tup, tail(nr), sdefs, sbinds, sym("param"), imp.is_none(), imp]
            }
        }
    }
}

/// Substitute type bindings `bm` and effect bindings `em` into every member def map entry.
// local
fn xan_t18b_subst_defs(ks: Val, defs: Val, bm: Val, em: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xan_t18b_subst_defs(tail(ks), defs, bm, em, map_put(acc, head(ks), xan_t18b_subst_def(defs.get(head(ks)), bm, em)))
    }
}

/// Substitute type bindings `bm` into associated-type binding map entries.
// local
fn xan_t18b_subst_binds(ks: Val, binds: Val, bm: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xan_t18b_subst_binds(tail(ks), binds, bm, map_put(acc, head(ks), xan_t15_tsubst(binds.get(head(ks)), bm)))
    }
}

/// Add instance `inst` to `st` if not already present.
// local
fn xan_t18b_add_inst(inst: Val, st: Val) -> Val {
    if (inst.is_none() || (!((xan_t18b_find_inst(al_at(inst, 0), al_at(inst, 1), st)).is_none()))) {
        st
    } else {
        vec![
            al_at(st, 0),
            al_at(st, 1),
            map_put(al_at(st, 2), al_at(inst, 0), xan_append_fast(al_map_get_or(al_at(st, 2), al_at(inst, 0), None), vec![inst])),
            al_at(st, 3),
            al_at(st, 4),
            al_at(st, 5),
            al_at(st, 6),
            al_at(st, 7)
        ]
    }
}

/// Collect closed type annotations from defs and impl targets as demand for parameterized impls.
// local
fn xan_t18b_demand(forms: Val, st: Val, acc: Val) -> Val {
    if forms.is_none() {
        xan_t18b_demand_insts(map_keys(al_at(st, 2)), st, acc)
    } else if (pairp(head(forms)) &&
        al_truthy(&(xan_def_head_p(head(head(forms))))) &&
        al_truthy(&(xan_proper_list_p(head(forms)))) &&
        (xan_proper_list_len(head(forms)) >= 4) &&
        symbolp(head(tail(head(forms))))) {
        let d = head(forms);
        let rest0 = tail(tail(tail(d)));
        let rt = if (pairp(rest0) && al_truthy(&(xan_arrow_sym_p(head(rest0)))) && pairp(tail(rest0))) {
            vec![head(tail(rest0))]
        } else {
            None
        };
        xan_t18b_demand(tail(forms), st, xan_t18b_subterms(xan_append_fast(xan_t18b_param_tys(nth(2, d), None), rt), acc))
    } else {
        xan_t18b_demand(tail(forms), st, acc)
    }
}

/// Add concrete instance tuple types to the demand list.
// local
fn xan_t18b_demand_insts(tns: Val, st: Val, acc: Val) -> Val {
    if tns.is_none() {
        acc
    } else {
        xan_t18b_demand_insts(tail(tns), st, xan_t18b_demand_inst_list((al_at(st, 2)).get(head(tns)), acc))
    }
}

/// Add each instance's tuple types to demand.
// local
fn xan_t18b_demand_inst_list(is: Val, acc: Val) -> Val {
    if is.is_none() {
        acc
    } else {
        xan_t18b_demand_inst_list(tail(is), xan_t18b_subterms(al_at(head(is), 1), acc))
    }
}

/// Extract key-deduplicated type subterms from a type stack.
// local
fn xan_t18b_subterms(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else if (pairp(head(stk)) && al_truthy(&(xan_proper_list_p(head(stk)))) && symbolp(head(head(stk)))) {
        xan_t18b_subterms(xan_append_fast(tail(head(stk)), tail(stk)), xan_t18b_add_ty(head(stk), acc))
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        (!al_truthy(&(xan_t15_kw_p(head(stk))))) &&
        (!al_truthy(&(xan_sym_bang_p(head(stk)))))) {
        xan_t18b_subterms(tail(stk), xan_t18b_add_ty(head(stk), acc))
    } else {
        xan_t18b_subterms(tail(stk), acc)
    }
}

/// Add `ty` to `acc` if its key is absent.
// local
fn xan_t18b_add_ty(ty: Val, acc: Val) -> Val {
    if al_truthy(&(xan_t18b_ty_mem(format_sexp(ty), acc))) {
        acc
    } else {
        cons(ty, acc)
    }
}

/// True when key `k` matches some type in `tys`.
// local
fn xan_t18b_ty_mem(k: String, tys: Val) -> bool {
    if tys.is_none() {
        None
    } else if (format_sexp(head(tys)) == k) {
        true
    } else {
        xan_t18b_ty_mem(k, tail(tys))
    }
}

/// Run bounded fixpoint instantiation of parameterized impls against demanded types.
// local
fn xan_t18b_inst_fix(dem: Val, st: Val, fuel: i64) -> Val {
    if (fuel <= 0) {
        st
    } else {
        let st2 = xan_t18b_inst_round(map_keys(al_at(st, 3)), dem, st);
        if (xan_t18b_inst_count(map_keys(al_at(st2, 2)), st2, 0) == xan_t18b_inst_count(map_keys(al_at(st, 2)), st, 0)) {
            st2
        } else {
            xan_t18b_inst_fix(dem, st2, al_wrap((fuel - 1)))
        }
    }
}

/// Count total concrete instances in `st`.
// local
fn xan_t18b_inst_count(tns: Val, st: Val, n: i64) -> i64 {
    if tns.is_none() {
        n
    } else {
        xan_t18b_inst_count(tail(tns), st, al_wrap((n + xan_proper_list_len((al_at(st, 2)).get(head(tns))))))
    }
}

/// One round trying every parameterized impl over matching demanded tuples.
// local
fn xan_t18b_inst_round(tns: Val, dem: Val, st: Val) -> Val {
    if tns.is_none() {
        st
    } else {
        xan_t18b_inst_round(tail(tns), dem, xan_t18b_inst_pimpls((al_at(st, 3)).get(head(tns)), dem, st))
    }
}

/// Try each parameterized impl in `pis`.
// local
fn xan_t18b_inst_pimpls(pis: Val, dem: Val, st: Val) -> Val {
    if pis.is_none() {
        st
    } else {
        xan_t18b_inst_pimpls(tail(pis), dem, xan_t18b_inst_tuples(head(pis), xan_t18b_pimpl_cands(al_at(head(pis), 4), xan_t18b_map_car(al_at(head(pis), 1)), dem), st))
    }
}

/// Candidate tuples for parameterized impl patterns from demanded types.
// local
fn xan_t18b_pimpl_cands(pats: Val, vars: Val, dem: Val) -> Val {
    if pats.is_none() {
        vec![None]
    } else {
        xan_t18b_cross(xan_t18b_pos_cands(head(pats), vars, dem, None), xan_t18b_pimpl_cands(tail(pats), vars, dem), None)
    }
}

/// Demanded types matching one pattern position.
// local
fn xan_t18b_pos_cands(p: Val, vars: Val, dem: Val, acc: Val) -> Val {
    if dem.is_none() {
        acc
    } else if al_truthy(&(head(xan_t15_match(p, head(dem), vars, HashMap::new(), HashMap::new())))) {
        xan_t18b_pos_cands(p, vars, tail(dem), cons(head(dem), acc))
    } else {
        xan_t18b_pos_cands(p, vars, tail(dem), acc)
    }
}

/// Bounded Cartesian product.
// local
fn xan_t18b_cross(xs: Val, rest: Val, acc: Val) -> Val {
    if (xs.is_none() || (xan_proper_list_len(acc) > 256)) {
        acc
    } else {
        xan_t18b_cross(tail(xs), rest, xan_append_fast(xan_t18b_cons_each(head(xs), rest, None), acc))
    }
}

/// Prefix `x` onto each tuple in `ts`.
// local
fn xan_t18b_cons_each(x: Val, ts: Val, acc: Val) -> Val {
    if ts.is_none() {
        acc
    } else {
        xan_t18b_cons_each(x, tail(ts), cons(cons(x, head(ts)), acc))
    }
}

/// Try `pi` on every candidate tuple in `tuples`.
// local
fn xan_t18b_inst_tuples(pi: Val, tuples: Val, st: Val) -> Val {
    if tuples.is_none() {
        st
    } else {
        xan_t18b_inst_tuples(pi, tail(tuples), xan_t18b_add_inst(xan_t18b_pimpl_try(pi, head(tuples), st), st))
    }
}

/// Try serving an on-demand missing instance `(tn . tup)` from parameterized impls.
// local
fn xan_t18b_serve_need(need: Val, st: Val) -> Val {
    xan_t18b_serve_loop(al_map_get_or(al_at(st, 3), head(need), None), tail(need), st)
}

/// Loop helper of `xan-t18b-serve-need`.
// local
fn xan_t18b_serve_loop(pis: Val, tup: Val, st: Val) -> Val {
    if pis.is_none() {
        None
    } else {
        let i = xan_t18b_pimpl_try(head(pis), tup, st);
        if i.is_none() {
            xan_t18b_serve_loop(tail(pis), tup, st)
        } else {
            i
        }
    }
}

/// Split generic header `(g ... [:where c ...])` into `#(name tvars geps cs)`.
// local
fn xan_t18b_parse_gen_hdr(hdr: Val) -> Val {
    let g = string_downcase(head(hdr).to_string());
    let sw = xan_t15_split_where(tail(hdr), None);
    xan_t18b_split_gen_pre(head(sw), g, None, None, (if al_eq(tail(sw), sym("none")) { None } else { tail(sw) }))
}

/// Partition generic pre-`:where` params into type vars, shorthand constraints, and effect vars.
// local
fn xan_t18b_split_gen_pre(ps: Val, g: String, tvs: Val, eps: Val, cs: Val) -> Val {
    if (!pairp(ps)) {
        vec![g, reverse(tvs), reverse(eps), cs]
    } else if al_truthy(&(xan_sym_bang_p(head(ps)))) {
        xan_t18b_split_gen_pre(tail(ps), g, tvs, cons(string_downcase(head(ps).to_string()), eps), cs)
    } else if (pairp(head(ps)) && symbolp(head(head(ps)))) {
        xan_t18b_split_gen_pre(tail(ps), g, cons(head(head(ps)).to_string(), tvs), eps, xan_t18b_shorthand_cs(tail(head(ps)), head(head(ps)), cs))
    } else if (symbolp(head(ps)) && (!head(ps).is_none())) {
        xan_t18b_split_gen_pre(tail(ps), g, cons(head(ps).to_string(), tvs), eps, cs)
    } else {
        xan_t18b_split_gen_pre(tail(ps), g, tvs, eps, cs)
    }
}

/// Expand `(a T1 T2)` into `(T1 a)` and `(T2 a)` constraints.
// local
fn xan_t18b_shorthand_cs(trs: Val, v: Val, cs: Val) -> Val {
    if (!pairp(trs)) {
        cs
    } else {
        xan_t18b_shorthand_cs(tail(trs), v, cons(vec![head(trs), v], cs))
    }
}

/// True when constraint list `cs` mentions at least one trait in `etraits`.
// local
fn xan_t18b_cs_uses_etrait_p(cs: Val, etraits: Val) -> bool {
    if (!pairp(cs)) {
        None
    } else if (pairp(head(cs)) &&
        symbolp(head(head(cs))) &&
        etraits.contains_key(string_downcase(head(head(cs)).to_string()))) {
        true
    } else {
        xan_t18b_cs_uses_etrait_p(tail(cs), etraits)
    }
}

/// Validate every constraint of an effect-trait constrained generic `g`.
// local
fn xan_t18b_chk_gen_cs(cs: Val, geps: Val, st: Val, g: String) -> Val {
    if cs.is_none() {
        cons(true, None)
    } else if (!(pairp(head(cs)) && al_truthy(&(xan_proper_list_p(head(cs)))) && symbolp(head(head(cs))))) {
        cons(None, concat("Type error: malformed constraint in ", g))
    } else if al_eq(head(head(cs)), sym("=")) {
        if ((xan_proper_list_len(head(cs)) == 3) &&
            pairp(head(tail(head(cs)))) &&
            symbolp(head(head(tail(head(cs))))) &&
            (al_at(st, 6)).contains_key(head(head(tail(head(cs)))).to_string())) {
            xan_t18b_chk_gen_cs(tail(cs), geps, st, g)
        } else {
            cons(None, concat("Type error: malformed equality constraint in ", g))
        }
    } else if (al_at(st, 0)).contains_key(string_downcase(head(head(cs)).to_string())) {
        let tn = string_downcase(head(head(cs)).to_string());
        let tr = (al_at(st, 0)).get(tn);
        let n = xan_proper_list_len(al_at(tr, 1));
        let m = xan_proper_list_len(al_at(tr, 2));
        let argc = xan_proper_list_len(tail(head(cs)));
        if ((argc < n) || (argc > al_wrap((n + m)))) {
            cons(
                None,
                concat("Type error: trait ", tn, " expects ", n.to_string(), " type arguments, got ", argc.to_string())
            )
        } else {
            let ea = xan_t15_dropn(tail(head(cs)), n);
            let bad = xan_t18b_first_undecl_eff(ea, geps);
            if (!bad.is_none()) {
                cons(None, concat("Type error: undeclared effect variable ", bad, " in :where of ", g))
            } else {
                xan_t18b_chk_gen_cs(tail(cs), geps, st, g)
            }
        }
    } else {
        xan_t18b_chk_gen_cs(tail(cs), geps, st, g)
    }
}

/// Solve a constraint list over all instances (pure and impure), returning a list of `#(tm em imp)` solutions.
// local
fn xan_t18b_solve_cs(cs: Val, tvars: Val, geps: Val, sols: Val, st: Val) -> Val {
    if (sols.is_none() || cs.is_none()) {
        sols
    } else if (xan_proper_list_len(sols) > 64) {
        sols
    } else {
        xan_t18b_solve_cs(tail(cs), tvars, geps, xan_t18b_solve_one(head(cs), tvars, geps, sols, st, None), st)
    }
}

/// Extend every partial solution by one constraint `c`.
// local
fn xan_t18b_solve_one(c: Val, tvars: Val, geps: Val, sols: Val, st: Val, acc: Val) -> Val {
    if sols.is_none() {
        acc
    } else {
        xan_t18b_solve_one(c, tvars, geps, tail(sols), st, xan_append_fast(xan_t18b_ext_sol(c, tvars, geps, head(sols), st), acc))
    }
}

/// All extensions of one partial solution `#(tm em imp)` by constraint `c`.
// local
fn xan_t18b_ext_sol(c: Val, tvars: Val, geps: Val, sol: Val, st: Val) -> Val {
    let tn = string_downcase(head(c).to_string());
    let tm = al_at(sol, 0);
    let em = al_at(sol, 1);
    let imp = al_at(sol, 2);
    if al_eq(head(c), sym("=")) {
        let a = xan_t18b_norm_proj(xan_t15_tsubst(head(tail(c)), tm), st);
        let b = xan_t18b_norm_proj(xan_t15_tsubst(nth(2, c), tm), st);
        if (al_truthy(&(head(a))) &&
            al_truthy(&(head(b))) &&
            (format_sexp(tail(a)) == format_sexp(tail(b)))) {
            vec![sol]
        } else {
            None
        }
    } else if (al_at(st, 0)).contains_key(tn) {
        let tr = (al_at(st, 0)).get(tn);
        let n = xan_proper_list_len(al_at(tr, 1));
        let m = xan_proper_list_len(al_at(tr, 2));
        let targs = xan_t15_taken(tail(c), n);
        let eargs = xan_t18b_pad_effs(xan_t15_dropn(tail(c), n), m);
        xan_t18b_ext_etrait(tr, targs, eargs, tvars, geps, tm, em, imp, al_map_get_or(al_at(st, 2), tn, None), None)
    } else {
        let tup = xan_t18b_tsubst_list(tail(c), tm);
        if al_truthy(&(xan_t18b_other_impl_p(tn, tup, st))) {
            vec![sol]
        } else {
            None
        }
    }
}

/// Extend a solution over every instance of effect trait `tr` matching `targs` and `eargs`.
// local
fn xan_t18b_ext_etrait(tr: Val, targs: Val, eargs: Val, tvars: Val, geps: Val, tm: Val, em: Val, imp: Val, is: Val, acc: Val) -> Val {
    if is.is_none() {
        acc
    } else {
        let inst = head(is);
        let m = xan_t15_match_list(targs, al_at(inst, 1), tvars, tm, HashMap::new());
        if head(m).is_none() {
            xan_t18b_ext_etrait(tr, targs, eargs, tvars, geps, tm, em, imp, tail(is), acc)
        } else {
            let er = xan_t18b_match_eff_args(eargs, al_at(inst, 2), al_at(tr, 2), al_at(tr, 3), em, geps, al_at(tr, 0), xan_t18b_tuple_text(al_at(inst, 1)));
            if head(er).is_none() {
                xan_t18b_ext_etrait(tr, targs, eargs, tvars, geps, tm, em, imp, tail(is), acc)
            } else {
                let imp2 = (if (!imp.is_none()) { imp } else { al_at(inst, 7) });
                xan_t18b_ext_etrait(tr, targs, eargs, tvars, geps, tm, em, imp, tail(is), cons(vec![tail(m), tail(er), imp2], acc))
            }
        }
    }
}

/// Normalize an associated-type projection `(Assoc T ...)` through the effect-trait instance table.
// local
fn xan_t18b_norm_proj(ty: Val, st: Val) -> Val {
    if (!pairp(ty)) {
        cons(true, ty)
    } else if al_eq(head(ty), sym("quote")) {
        cons(true, ty)
    } else if (symbolp(head(ty)) && (al_at(st, 6)).contains_key(head(ty).to_string())) {
        let an = head(ty).to_string();
        let tn = (al_at(st, 6)).get(an);
        let inst = xan_t18b_find_inst(tn, tail(ty), st);
        if inst.is_none() {
            cons(
                None,
                concat("Type error: projection (", an, " ", xan_t18b_tuple_text(tail(ty)), ") has no impl")
            )
        } else {
            cons(true, al_map_get_or(al_at(inst, 4), an, None))
        }
    } else {
        cons(true, ty)
    }
}

/// Collect constrained type variables appearing in `cs`.
// local
fn xan_t18b_cs_vars(cs: Val, tvars: Val, acc: Val) -> Val {
    if cs.is_none() {
        acc
    } else {
        xan_t18b_cs_vars(tail(cs), tvars, xan_t18b_vars_in(vec![head(cs)], tvars, acc))
    }
}

/// Collect variables from `tvars` occurring in `stk`.
// local
fn xan_t18b_vars_in(stk: Val, tvars: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else if pairp(head(stk)) {
        xan_t18b_vars_in(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), tvars, acc)
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        (!((member(head(stk).to_string(), tvars)).is_none())) &&
        (member(head(stk).to_string(), acc)).is_none()) {
        xan_t18b_vars_in(tail(stk), tvars, cons(head(stk).to_string(), acc))
    } else {
        xan_t18b_vars_in(tail(stk), tvars, acc)
    }
}

/// Deduplicate full solutions and mark each with `pure-p` (checking the generic's own substituted effect clause too).
// local
fn xan_t18b_finish_sols(sols: Val, cvars: Val, f: Val, geps: Val, acc: Val, seen: Val) -> Val {
    if sols.is_none() {
        reverse(acc)
    } else {
        let s = head(sols);
        let tm = al_at(s, 0);
        let em = al_at(s, 1);
        let imp = al_at(s, 2);
        if (!(al_truthy(&(xan_t18b_all_bound(cvars, tm))))) {
            xan_t18b_finish_sols(tail(sols), cvars, f, geps, acc, seen)
        } else {
            let k = format_sexp(xan_t18b_sol_tuple(tm, cvars));
            if seen.contains_key(k) {
                xan_t18b_finish_sols(tail(sols), cvars, f, geps, acc, seen)
            } else {
                let de = xan_t18b_def_eff(f, em, None);
                let pure_p = if imp.is_none() {
                    (if al_truthy(&(head(de))) { tail(de).is_none() } else { None })
                } else {
                    None
                };
                xan_t18b_finish_sols(tail(sols), cvars, f, geps, cons(vec![tm, em, pure_p, imp], acc), map_put(seen, k, true))
            }
        }
    }
}

/// Tuple of bound types for `cvars` in order.
// local
fn xan_t18b_sol_tuple(tm: Val, cvars: Val) -> Val {
    if cvars.is_none() {
        None
    } else {
        cons(tm.get(head(cvars)), xan_t18b_sol_tuple(tm, tail(cvars)))
    }
}

/// Collect and solve every constrained generic in `forms` whose constraints mention an effect trait.
// local
fn xan_t18b_collect_gens(forms: Val, st: Val, gens: Val) -> Val {
    if forms.is_none() {
        cons(true, gens)
    } else {
        let f = head(forms);
        if (pairp(f) &&
            al_truthy(&(xan_def_head_p(head(f)))) &&
            pairp(tail(f)) &&
            pairp(head(tail(f))) &&
            al_truthy(&(xan_proper_list_p(head(tail(f)))))) {
            let gh = xan_t18b_parse_gen_hdr(head(tail(f)));
            let g = al_at(gh, 0);
            let tvars = al_at(gh, 1);
            let geps = al_at(gh, 2);
            let cs = al_at(gh, 3);
            if (!(al_truthy(&(xan_t18b_cs_uses_etrait_p(cs, al_at(st, 0)))))) {
                xan_t18b_collect_gens(tail(forms), st, gens)
            } else {
                xan_let_ok(
                    (_c(xan_t18b_chk_gen_cs(cs, geps, st, g)))(),
                    {
                        let cvars = xan_t18b_cs_vars(cs, tvars, None);
                        let raw = xan_t18b_solve_cs(cs, tvars, geps, vec![vec![HashMap::new(), HashMap::new(), None]], st);
                        let sols = xan_t18b_finish_sols(raw, cvars, f, geps, None, HashMap::new());
                        xan_t18b_collect_gens(tail(forms), st, map_put(gens, g, vec![g, tvars, geps, cvars, cs, f, sols]))
                    }
                )
            }
        } else {
            xan_t18b_collect_gens(tail(forms), st, gens)
        }
    }
}

/// Register struct constructor (`make-S` and module-flattened `m__make-S`) and field-accessor signatures into `sigs`.
// local
fn xan_t18b_struct_sigs(f: Val, sigs: Val) -> Val {
    let hdr = head(tail(f));
    let is_p = (if pairp(hdr) { xan_proper_list_p(hdr) } else { None });
    let sn = (if al_truthy(&(is_p)) { head(hdr) } else { hdr });
    let raw_tps = (if al_truthy(&(is_p)) { tail(hdr) } else { None });
    let tvs = xan_t18b_struct_tvs(raw_tps, None);
    let self_ty = (if al_truthy(&(is_p)) { hdr } else { sn });
    let fs = if (pairp(tail(tail(f))) && pairp(head(tail(tail(f)))) && pairp(head(head(tail(tail(f)))))) {
        head(tail(tail(f)))
    } else {
        tail(tail(f))
    };
    let ftys = xan_t18b_param_tys(fs, None);
    let sstr = string_downcase(sn.to_string());
    let cut = xan_t9c_last_uu(sstr, 0, 0);
    let ctor_sig = vec![tvs, ftys, self_ty];
    let s1 = map_put(sigs, concat("make-", sstr), ctor_sig);
    let s2 = if (cut > 0) {
        map_put(s1, concat((&sstr[0..cut] /* approximate: byte-string sub, panics off a UTF-8 boundary */), "make-", (&sstr[cut..sstr.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)), ctor_sig)
    } else {
        s1
    };
    xan_t18b_struct_acc_sigs(sstr, tvs, self_ty, fs, s2)
}

/// Extract type-variable names (excluding effect variables) from a struct header tail.
// local
fn xan_t18b_struct_tvs(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else if (symbolp(head(ps)) && (!head(ps).is_none()) && (!al_truthy(&(xan_sym_bang_p(head(ps)))))) {
        xan_t18b_struct_tvs(tail(ps), cons(head(ps).to_string(), acc))
    } else {
        xan_t18b_struct_tvs(tail(ps), acc)
    }
}

/// Register `struct-field` accessor and `struct-with-field` updater signatures for each field.
// local
fn xan_t18b_struct_acc_sigs(sstr: String, tvs: Val, self_ty: Val, fs: Val, sigs: Val) -> Val {
    if (!pairp(fs)) {
        sigs
    } else {
        let fl = head(fs);
        if (pairp(fl) && symbolp(head(fl)) && pairp(tail(fl))) {
            let fn_ = string_downcase(head(fl).to_string());
            let ft = head(tail(fl));
            let s1 = map_put(sigs, concat(sstr, "-", fn_), vec![tvs, vec![self_ty], ft]);
            let s2 = map_put(s1, concat(sstr, "-with-", fn_), vec![tvs, vec![self_ty, ft], self_ty]);
            xan_t18b_struct_acc_sigs(sstr, tvs, self_ty, tail(fs), s2)
        } else {
            xan_t18b_struct_acc_sigs(sstr, tvs, self_ty, tail(fs), sigs)
        }
    }
}

/// Collect plain def and struct constructor/accessor signatures `(tvars ptys ret)` for local type inference.
// local
fn xan_t18b_collect_psigs(forms: Val, gens: Val, sigs: Val) -> Val {
    if forms.is_none() {
        sigs
    } else {
        let f = head(forms);
        if (pairp(f) &&
            (al_eq(head(f), sym("struct")) || al_eq(head(f), sym("defstruct"))) &&
            al_truthy(&(xan_proper_list_p(f))) &&
            pairp(tail(f))) {
            xan_t18b_collect_psigs(tail(forms), gens, xan_t18b_struct_sigs(f, sigs))
        } else if (pairp(f) &&
            al_truthy(&(xan_def_head_p(head(f)))) &&
            al_truthy(&(xan_proper_list_p(f))) &&
            (xan_proper_list_len(f) >= 4) &&
            al_truthy(&(xan_proper_list_p(nth(2, f))))) {
            let hdr = head(tail(f));
            let nm = (if pairp(hdr) { head(hdr) } else { hdr });
            let low = (if symbolp(nm) { string_downcase(nm.to_string()) } else { "" });
            let rest0 = tail(tail(tail(f)));
            let rt = if (pairp(rest0) && al_truthy(&(xan_arrow_sym_p(head(rest0)))) && pairp(tail(rest0))) {
                head(tail(rest0))
            } else {
                None
            };
            xan_t18b_collect_psigs(tail(forms), gens, if (symbolp(nm) && (!gens.contains_key(low))) {
                map_put(sigs, low, vec![
                    (if pairp(hdr) { al_at(xan_t18b_parse_gen_hdr(hdr), 1) } else { None }),
                    xan_t18b_param_tys(nth(2, f), None),
                    rt
                ])
            } else {
                sigs
            })
        } else {
            xan_t18b_collect_psigs(tail(forms), gens, sigs)
        }
    }
}

/// True when def form `f` declares a concrete capability clause (and no contracts).
// local
fn xan_t18b_uncontracted_eff_def_p(f: Val) -> bool {
    if (!(pairp(f) &&
        al_truthy(&(xan_def_head_p(head(f)))) &&
        al_truthy(&(xan_proper_list_p(f))) &&
        (xan_proper_list_len(f) >= 4))) {
        None
    } else {
        let rest0 = tail(tail(tail(f)));
        let rest1 = if (pairp(rest0) && al_truthy(&(xan_arrow_sym_p(head(rest0)))) && pairp(tail(rest0))) {
            tail(tail(rest0))
        } else {
            rest0
        };
        if pairp(rest1) {
            if al_truthy(&(xan_cap_form_p(head(rest1)))) {
                (pairp(tail(rest1)) && (!al_truthy(&(xan_t18b_has_contract_p(tail(rest1))))))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True when any leading clause of a def body is `requires`, `ensures`, or `decreases`.
// local
fn xan_t18b_has_contract_p(xs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if (pairp(head(xs)) &&
        symbolp(head(head(xs))) &&
        al_truthy(&({
            let h = string_downcase(head(head(xs)).to_string());
            ((h == "requires") || ((h == "ensures") || (h == "decreases")))
        }))) {
        true
    } else {
        None
    }
}

/// Map lowercased top-level def names to their forms and seed requested targets (pure defs, contracted defs, laws, exprs).
// local
fn xan_t18b_reach_seeds(forms: Val, defs: Val, seeds: Val) -> Val {
    if forms.is_none() {
        cons(defs, seeds)
    } else {
        let f = head(forms);
        if (pairp(f) && al_truthy(&(xan_def_head_p(head(f)))) && pairp(tail(f))) {
            let hdr = head(tail(f));
            let nm = (if pairp(hdr) { head(hdr) } else { hdr });
            let low = (if symbolp(nm) { string_downcase(nm.to_string()) } else { "" });
            let defs2 = (if (low.len() > 0) { map_put(defs, low, f) } else { defs });
            let eff_only = xan_t18b_uncontracted_eff_def_p(f);
            xan_t18b_reach_seeds(tail(forms), defs2, (if al_truthy(&(eff_only)) { seeds } else { cons(f, seeds) }))
        } else if (pairp(f) &&
            al_truthy(&(member(head(f), vec![sym("law"), sym("bidi-law"), sym("verify-theorem")])))) {
            xan_t18b_reach_seeds(tail(forms), defs, cons(f, seeds))
        } else if (pairp(f) &&
            (!(al_truthy(&(member(
                head(f),
                vec![
                    sym("trait"),
                    sym("impl"),
                    sym("struct"),
                    sym("defstruct"),
                    sym("data"),
                    sym("type"),
                    sym("export"),
                    sym("export-c"),
                    sym("extern-c")
                ]
            )))))) {
            xan_t18b_reach_seeds(tail(forms), defs, cons(f, seeds))
        } else {
            xan_t18b_reach_seeds(tail(forms), defs, seeds)
        }
    }
}

/// Compute conservative transitive call-graph closure of reachable top-level def names from `seeds`.
// local
fn xan_t18b_reach_close(stk: Val, defs: Val, reach: Val) -> Val {
    if stk.is_none() {
        reach
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if pairp(x) {
            if al_eq(head(x), sym("quote")) {
                xan_t18b_reach_close(rem, defs, reach)
            } else {
                xan_t18b_reach_close(cons(head(x), cons(tail(x), rem)), defs, reach)
            }
        } else if (symbolp(x) && (!x.is_none())) {
            let low = string_downcase(x.to_string());
            if (defs.contains_key(low) && (!reach.contains_key(low))) {
                xan_t18b_reach_close(cons(defs.get(low), rem), defs, map_put(reach, low, true))
            } else {
                xan_t18b_reach_close(rem, defs, reach)
            }
        } else {
            xan_t18b_reach_close(rem, defs, reach)
        }
    }
}

/// Mark initial seed def names in `reach` and close over symbol references.
// local
fn xan_t18b_compute_reach(forms: Val) -> Val {
    let ds = xan_t18b_reach_seeds(forms, HashMap::new(), None);
    let defs = head(ds);
    let seeds = tail(ds);
    let r0 = xan_t18b_mark_seed_defs(seeds, HashMap::new());
    xan_t18b_reach_close(seeds, defs, r0)
}

/// Mark every seed def's lowercased name in `reach`.
// local
fn xan_t18b_mark_seed_defs(seeds: Val, reach: Val) -> Val {
    if seeds.is_none() {
        reach
    } else {
        let f = head(seeds);
        xan_t18b_mark_seed_defs(tail(seeds), if (pairp(f) && al_truthy(&(xan_def_head_p(head(f)))) && pairp(tail(f))) {
            {
                let nm = (if pairp(head(tail(f))) { head(head(tail(f))) } else { head(tail(f)) });
                if symbolp(nm) {
                    map_put(reach, string_downcase(nm.to_string()), true)
                } else {
                    reach
                }
            }
        } else {
            reach
        })
    }
}

/// Fail closed on any `(dyn <t>)` or `(pack-dyn <t> ...)` in any requested/reachable form (Section 10.1 verify text).
// local
fn xan_t18b_chk_reach_dyn(forms: Val, reach: Val, dts: Val) -> Val {
    if forms.is_none() {
        cons(true, None)
    } else {
        let f = head(forms);
        if (pairp(f) && al_truthy(&(xan_def_head_p(head(f)))) && pairp(tail(f))) {
            let nm = (if pairp(head(tail(f))) { head(head(tail(f))) } else { head(tail(f)) });
            let low = (if symbolp(nm) { string_downcase(nm.to_string()) } else { "" });
            if (!reach.contains_key(low)) {
                xan_t18b_chk_reach_dyn(tail(forms), reach, dts)
            } else {
                let hit = xan_t18b_find_dyn_work(vec![tail(tail(f))], dts);
                if (!hit.is_none()) {
                    cons(None, concat("Unmodelled dyn value: (dyn ", hit, ") in defun ", low))
                } else {
                    xan_t18b_chk_reach_dyn(tail(forms), reach, dts)
                }
            }
        } else if (pairp(f) &&
            al_truthy(&(member(head(f), vec![sym("law"), sym("bidi-law"), sym("verify-theorem")]))) &&
            pairp(tail(f))) {
            let hit = xan_t18b_find_dyn_work(vec![tail(tail(f))], dts);
            if (!hit.is_none()) {
                cons(
                    None,
                    concat("Unmodelled dyn value: (dyn ", hit, ") in law ", string_downcase(head(tail(f)).to_string()))
                )
            } else {
                xan_t18b_chk_reach_dyn(tail(forms), reach, dts)
            }
        } else if (pairp(f) &&
            (!(al_truthy(&(member(
                head(f),
                vec![
                    sym("trait"),
                    sym("impl"),
                    sym("struct"),
                    sym("defstruct"),
                    sym("data"),
                    sym("type"),
                    sym("export"),
                    sym("export-c"),
                    sym("extern-c")
                ]
            )))))) {
            let hit = xan_t18b_find_dyn_work(vec![f], dts);
            if (!hit.is_none()) {
                cons(None, concat("Unmodelled dyn value: (dyn ", hit, ") in top-level"))
            } else {
                xan_t18b_chk_reach_dyn(tail(forms), reach, dts)
            }
        } else {
            xan_t18b_chk_reach_dyn(tail(forms), reach, dts)
        }
    }
}

/// Lowered name of an effect-trait method at concrete tuple `tup`.
pub fn xan_t18b_impl_name(tn: String, tup: Val, m: String) -> Val {
    string_to_symbol(concat("__xt18_impl_", xan_t9c_zenc(tn), "_", xan_t18b_comps(tup), "_", xan_t9c_zenc(m)))
}

/// Lowered name of an effect-trait constrained generic at solution tuple `tup`.
pub fn xan_t18b_gen_inst_name(g: String, tup: Val) -> Val {
    string_to_symbol(concat(g, "__xt18_", (if tup.is_none() { "unit" } else { xan_t18b_comps(tup) })))
}

/// Join z-encoded type keys of `tup` with `__`.
// local
fn xan_t18b_comps(tup: Val) -> String {
    if tail(tup).is_none() {
        xan_t9c_zenc(format_sexp(head(tup)))
    } else {
        concat(xan_t9c_zenc(format_sexp(head(tup))), "__", xan_t18b_comps(tail(tup)))
    }
}

/// Format the exact Section 3.3 alien-verify diagnostic for an impure trait instance.
// local
fn xan_t18b_impure_err(info: Val) -> String {
    concat("Impure trait instance: ", al_at(info, 0), " for ", al_at(info, 1), " binds ", al_at(info, 2), " to ", al_at(info, 3), "; only pure instances are verified")
}

/// Walker success/failure records: `#(ok expr ty need)`.
// local
fn xan_t18b_wok(e: Val, ty: Val) -> Val {
    vec![true, e, ty, None]
}

// local
fn xan_t18b_wbad(msg: String, need: Val) -> Val {
    vec![None, msg, None, need]
}

/// Resolve a trait method call to a pure monomorphic impl, failing closed with Section 3.3 text on impure instances.
// local
fn xan_t18b_res_method(tr: Val, mrec: Val, atys: Val, want: Val, st: Val) -> Val {
    let tps = al_at(tr, 1);
    let ptys = xan_t18b_param_tys(al_at(mrec, 1), None);
    let m1 = xan_t15_match_list(ptys, atys, tps, HashMap::new(), al_at(st, 6));
    let m2 = if (al_truthy(&(head(m1))) && (!want.is_none()) && (!((al_at(mrec, 2)).is_none()))) {
        xan_t15_match(al_at(mrec, 2), want, tps, tail(m1), al_at(st, 6))
    } else {
        m1
    };
    if head(m1).is_none() {
        xan_t18b_wbad(concat("Type error: arguments of trait method ", al_at(mrec, 0), " do not match its declared types"), None)
    } else if head(m2).is_none() {
        xan_t18b_wbad(concat("Type error: result of trait method ", al_at(mrec, 0), " does not match the expected type"), None)
    } else if (!(al_truthy(&(xan_t18b_all_bound(tps, tail(m2)))))) {
        xan_t18b_wbad(concat("Type error: cannot determine type parameter of trait ", al_at(tr, 0), " at call to ", al_at(mrec, 0)), None)
    } else {
        let tup = xan_t18b_sol_tuple(tail(m2), tps);
        let inst = xan_t18b_find_inst(al_at(tr, 0), tup, st);
        if inst.is_none() {
            xan_t18b_wbad(concat("Type error: types (", xan_t18b_tuple_text(tup), ") do not implement trait ", al_at(tr, 0)), cons(al_at(tr, 0), tup))
        } else if (!(al_truthy(&(al_at(inst, 6))))) {
            xan_t18b_wbad(xan_t18b_impure_err(al_at(inst, 7)), None)
        } else {
            let bm = xan_t15_zip_map(tps, tup, HashMap::new());
            let rt0 = xan_t15_tsubst(al_at(mrec, 2), bm);
            let nr = xan_t18b_norm_proj(rt0, st);
            xan_t18b_wok(xan_t18b_impl_name(al_at(tr, 0), tup, al_at(mrec, 0)), (if al_truthy(&(head(nr))) { tail(nr) } else { None }))
        }
    }
}

/// Diagnose why concrete binding `bm` failed a constrained generic `gr`: check Rule 12 effect variance first.
// local
fn xan_t18b_gen_miss_msg(gr: Val, bm: Val, st: Val) -> String {
    let emiss = xan_t18b_first_eff_miss(al_at(gr, 4), al_at(gr, 2), bm, st, al_at(gr, 0));
    if (!emiss.is_none()) {
        emiss
    } else {
        concat("Type error: types (", xan_t18b_tuple_text(xan_t18b_sol_tuple(bm, al_at(gr, 3))), ") do not satisfy the constraints of ", al_at(gr, 0))
    }
}

/// First `:where` constraint failing due to effect variance mismatch, formatted per Section 3.2 rule 12.
// local
fn xan_t18b_first_eff_miss(cs: Val, geps: Val, bm: Val, st: Val, g: String) -> Val {
    if cs.is_none() {
        None
    } else {
        let c = head(cs);
        if (pairp(c) &&
            symbolp(head(c)) &&
            (al_at(st, 0)).contains_key(string_downcase(head(c).to_string()))) {
            let tn = string_downcase(head(c).to_string());
            let tr = (al_at(st, 0)).get(tn);
            let n = xan_proper_list_len(al_at(tr, 1));
            let m = xan_proper_list_len(al_at(tr, 2));
            let tup = xan_t18b_tsubst_list(xan_t15_taken(tail(c), n), bm);
            let ea = xan_t18b_pad_effs(xan_t15_dropn(tail(c), n), m);
            let inst = xan_t18b_find_inst(tn, tup, st);
            if inst.is_none() {
                xan_t18b_first_eff_miss(tail(cs), geps, bm, st, g)
            } else {
                let mr = xan_t18b_match_eff_args(ea, al_at(inst, 2), al_at(tr, 2), al_at(tr, 3), HashMap::new(), geps, tn, xan_t18b_tuple_text(tup));
                if head(mr).is_none() {
                    let v = tail(mr);
                    concat("Type error: impl ", al_at(v, 0), " for ", al_at(v, 1), " has effects ", al_at(v, 3), " incompatible with ", al_at(v, 4), " required by ", g, " (", al_at(v, 5), " effect parameter ", al_at(v, 2), ")")
                } else {
                    xan_t18b_first_eff_miss(tail(cs), geps, bm, st, g)
                }
            }
        } else {
            xan_t18b_first_eff_miss(tail(cs), geps, bm, st, g)
        }
    }
}

/// Find a solution matching tuple key `k` in `sols`.
// local
fn xan_t18b_find_sol(sols: Val, k: String, cvars: Val) -> Val {
    if sols.is_none() {
        None
    } else if (format_sexp(xan_t18b_sol_tuple(al_at(head(sols), 0), cvars)) == k) {
        head(sols)
    } else {
        xan_t18b_find_sol(tail(sols), k, cvars)
    }
}

/// Resolve a call to an effect-trait constrained generic `gr`, failing closed on impure specializations or variance mismatch.
// local
fn xan_t18b_res_gen(gr: Val, atys: Val, want: Val, st: Val) -> Val {
    let f = al_at(gr, 5);
    let ptys = xan_t18b_param_tys(nth(2, f), None);
    let rest0 = tail(tail(tail(f)));
    let rt = if (pairp(rest0) && al_truthy(&(xan_arrow_sym_p(head(rest0)))) && pairp(tail(rest0))) {
        head(tail(rest0))
    } else {
        None
    };
    let m1 = xan_t15_match_list(ptys, atys, al_at(gr, 1), HashMap::new(), al_at(st, 6));
    let m2 = if (al_truthy(&(head(m1))) && (!want.is_none()) && (!rt.is_none())) {
        xan_t15_match(rt, want, al_at(gr, 1), tail(m1), al_at(st, 6))
    } else {
        m1
    };
    if (!(al_truthy(&(head(m1))) && al_truthy(&(head(m2))))) {
        xan_t18b_wbad(concat("Type error: arguments of ", al_at(gr, 0), " do not match its declared types"), None)
    } else if (!(al_truthy(&(xan_t18b_all_bound(al_at(gr, 3), tail(m2)))))) {
        xan_t18b_wbad(concat("Type error: cannot determine type parameter of ", al_at(gr, 0), " at this call"), None)
    } else {
        let tup = xan_t18b_sol_tuple(tail(m2), al_at(gr, 3));
        let sol = xan_t18b_find_sol(al_at(gr, 6), format_sexp(tup), al_at(gr, 3));
        if sol.is_none() {
            xan_t18b_wbad(xan_t18b_gen_miss_msg(gr, tail(m2), st), None)
        } else if (!(al_truthy(&(al_at(sol, 2))))) {
            xan_t18b_wbad(if (al_at(sol, 3)).is_none() {
                concat("Impure trait instance: ", al_at(gr, 0), " for ", xan_t18b_tuple_text(tup), " is effectful; only pure instances are verified")
            } else {
                xan_t18b_impure_err(al_at(sol, 3))
            }, None)
        } else {
            let nr = xan_t18b_norm_proj(xan_t15_tsubst(rt, tail(m2)), st);
            xan_t18b_wok(xan_t18b_gen_inst_name(al_at(gr, 0), tup), (if al_truthy(&(head(nr))) { tail(nr) } else { None }))
        }
    }
}

/// Rewrite an expression, resolving effect-trait method and generic calls while threading local types.
// local
fn xan_t18b_tw(e: Val, env: Val, want: Val, st: Val) -> Val {
    if numberp(e) {
        xan_t18b_wok(e, (if al_truthy(&(xan_bigint_lit_p(e))) { sym("int") } else { sym("i64") }))
    } else if stringp(e) {
        xan_t18b_wok(e, sym("str"))
    } else if al_eq(e, true) {
        xan_t18b_wok(e, sym("bool"))
    } else if symbolp(e) {
        xan_t18b_wok(e, if ((!e.is_none()) && env.contains_key(e) && (!(al_eq(env.get(e), sym("none"))))) {
            env.get(e)
        } else {
            None
        })
    } else if (!(pairp(e) && al_truthy(&(xan_proper_list_p(e))))) {
        xan_t18b_wok(e, None)
    } else if al_eq(head(e), sym("quote")) {
        xan_t18b_wok(e, (if (pairp(tail(e)) && symbolp(head(tail(e)))) { sym("sym") } else { None }))
    } else if (!symbolp(head(e))) {
        let r = xan_t18b_tw_args(e, env, st, None, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t18b_wok(al_at(r, 1), None)
        }
    } else if env.contains_key(head(e)) {
        xan_t18b_tw_plain(e, env, st)
    } else if al_truthy(&(member(head(e), vec![sym("let"), sym("let*"), sym("par-let")]))) {
        xan_t18b_tw_let(e, env, want, st)
    } else if al_truthy(&(member(head(e), vec![sym("bind"), sym("mv-let"), sym("match"), sym("case")]))) {
        xan_t18b_tw_scoped(e, env, st)
    } else if al_eq(head(e), sym("lambda")) {
        xan_t18b_tw_lambda(e, env, st)
    } else if al_truthy(&(member(head(e), vec![sym("if"), sym("progn"), sym("when"), sym("unless")]))) {
        xan_t18b_tw_ctl(e, env, want, st)
    } else if al_eq(head(e), sym("cond")) {
        xan_t18b_tw_cond(e, env, want, st)
    } else {
        xan_t18b_tw_call(e, env, want, st)
    }
}

/// Rewrite an argument list, returning `#(ok exprs types need)`.
// local
fn xan_t18b_tw_args(xs: Val, env: Val, st: Val, acc: Val, tacc: Val) -> Val {
    if (!pairp(xs)) {
        vec![true, reverse(acc), reverse(tacc), None]
    } else {
        let r = xan_t18b_tw(head(xs), env, None, st);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t18b_tw_args(tail(xs), env, st, cons(al_at(r, 1), acc), cons(al_at(r, 2), tacc))
        }
    }
}

/// Rewrite a non-trait call and infer builtin return types where known.
// local
fn xan_t18b_tw_plain(e: Val, env: Val, st: Val) -> Val {
    let r = xan_t18b_tw_args(tail(e), env, st, None, None);
    if (al_at(r, 0)).is_none() {
        r
    } else {
        xan_t18b_wok(cons(head(e), al_at(r, 1)), (if env.contains_key(head(e)) { None } else { xan_t18b_plain_ret(head(e), al_at(r, 2), st) }))
    }
}

/// Return type of a builtin or known plain def / struct constructor or field accessor (instantiating type vars).
// local
fn xan_t18b_plain_ret(hd: Val, atys: Val, st: Val) -> Val {
    let s = string_downcase(hd.to_string());
    if al_truthy(&(xan_t9c_bool_op_p(s))) {
        sym("bool")
    } else if al_truthy(&(xan_t9c_int_op_p(s))) {
        sym("i64")
    } else if al_truthy(&(xan_t9c_str_op_p(s))) {
        sym("str")
    } else if ((s == "car") && pairp(atys)) {
        xan_t9c_car_ty(head(atys))
    } else if ((s == "cdr") && pairp(atys)) {
        xan_t9c_cdr_ty(head(atys))
    } else if (al_at(st, 7)).contains_key(s) {
        let sig = (al_at(st, 7)).get(s);
        let tvs = head(sig);
        let ptys = head(tail(sig));
        let rt = nth(2, sig);
        if rt.is_none() {
            None
        } else if tvs.is_none() {
            rt
        } else {
            let m = xan_t15_match_list(ptys, atys, tvs, HashMap::new(), HashMap::new());
            if al_truthy(&(head(m))) {
                xan_t15_tsubst(rt, tail(m))
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Rewrite a call form: dispatch effect-trait methods, effect-trait generics, or plain calls.
// local
fn xan_t18b_tw_call(e: Val, env: Val, want: Val, st: Val) -> Val {
    let h = string_downcase(head(e).to_string());
    if (al_at(st, 1)).contains_key(h) {
        let tr = (al_at(st, 0)).get((al_at(st, 1)).get(h));
        let mrec = xan_t18b_find_mrec(al_at(tr, 5), h);
        let r = xan_t18b_tw_args(tail(e), env, st, None, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            let rr = xan_t18b_res_method(tr, mrec, al_at(r, 2), want, st);
            if (al_at(rr, 0)).is_none() {
                rr
            } else {
                xan_t18b_wok(cons(al_at(rr, 1), al_at(r, 1)), al_at(rr, 2))
            }
        }
    } else if (al_at(st, 4)).contains_key(h) {
        let gr = (al_at(st, 4)).get(h);
        let r = xan_t18b_tw_args(tail(e), env, st, None, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            let rr = xan_t18b_res_gen(gr, al_at(r, 2), want, st);
            if (al_at(rr, 0)).is_none() {
                rr
            } else {
                xan_t18b_wok(cons(al_at(rr, 1), al_at(r, 1)), al_at(rr, 2))
            }
        }
    } else {
        xan_t18b_tw_plain(e, env, st)
    }
}

/// Look up method record `h` in trait method list `ms`.
// local
fn xan_t18b_find_mrec(ms: Val, h: String) -> Val {
    if ms.is_none() {
        None
    } else if (al_at(head(ms), 0) == h) {
        head(ms)
    } else {
        xan_t18b_find_mrec(tail(ms), h)
    }
}

/// Rewrite `let`/`let*`/`par-let`, extending `env` with annotated or inferred binder types.
// local
fn xan_t18b_tw_let(e: Val, env: Val, want: Val, st: Val) -> Val {
    if (!(pairp(tail(e)) && al_truthy(&(xan_proper_list_p(head(tail(e))))))) {
        xan_t18b_tw_plain(e, env, st)
    } else {
        let br = xan_t18b_tw_binds(head(tail(e)), env, al_eq(head(e), sym("let*")), env, st, None);
        if (al_at(br, 0)).is_none() {
            br
        } else {
            let r = xan_t18b_tw_tails(tail(tail(e)), al_at(br, 2), want, st, None, None);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xan_t18b_wok(cons(head(e), cons(al_at(br, 1), al_at(r, 1))), al_at(r, 2))
            }
        }
    }
}

/// Rewrite let bindings sequentially or in parallel.
// local
fn xan_t18b_tw_binds(bs: Val, env: Val, seq: bool, outer: Val, st: Val, acc: Val) -> Val {
    if (!pairp(bs)) {
        vec![true, reverse(acc), env, None]
    } else {
        let b = head(bs);
        if (!(pairp(b) && pairp(tail(b)) && tail(tail(b)).is_none())) {
            xan_t18b_tw_binds(tail(bs), env, seq, outer, st, cons(b, acc))
        } else {
            let typed = pairp(head(b));
            let nm = (if al_truthy(&(typed)) { head(head(b)) } else { head(b) });
            let ty = (if al_truthy(&(typed)) { head(tail(head(b))) } else { None });
            let r = xan_t18b_tw(head(tail(b)), (if al_truthy(&(seq)) { env } else { outer }), ty, st);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xan_t18b_tw_binds(tail(bs), if symbolp(nm) {
                    map_put(env, nm, (if al_truthy(&(typed)) { ty } else { (if (al_at(r, 2)).is_none() { sym("none") } else { al_at(r, 2) }) }))
                } else {
                    env
                }, seq, outer, st, cons(vec![head(b), al_at(r, 1)], acc))
            }
        }
    }
}

/// Rewrite body forms, passing `want` to the tail expression.
// local
fn xan_t18b_tw_tails(xs: Val, env: Val, want: Val, st: Val, acc: Val, ty: Val) -> Val {
    if (!pairp(xs)) {
        vec![true, reverse(acc), ty, None]
    } else {
        let r = xan_t18b_tw(head(xs), env, (if tail(xs).is_none() { want } else { None }), st);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t18b_tw_tails(tail(xs), env, want, st, cons(al_at(r, 1), acc), al_at(r, 2))
        }
    }
}

/// Rewrite `bind`/`mv-let`/`match`/`case`, shadowing pattern variables.
// local
fn xan_t18b_tw_scoped(e: Val, env: Val, st: Val) -> Val {
    if (!(pairp(tail(e)) && pairp(tail(tail(e))))) {
        xan_t18b_tw_plain(e, env, st)
    } else {
        let bind_p = member(head(e), vec![sym("bind"), sym("mv-let")]);
        let pr = xan_t18b_tw((if al_truthy(&(bind_p)) { nth(2, e) } else { head(tail(e)) }), env, None, st);
        if (al_at(pr, 0)).is_none() {
            pr
        } else if al_truthy(&(bind_p)) {
            let r = xan_t18b_tw_tails(tail(tail(tail(e))), xan_t15_env_none(xan_t15_pat_syms(head(tail(e)), None), env), None, st, None, None);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xan_t18b_wok(cons(head(e), cons(head(tail(e)), cons(al_at(pr, 1), al_at(r, 1)))), None)
            }
        } else {
            let r = xan_t18b_tw_arms(tail(tail(e)), env, al_eq(head(e), sym("match")), st, None);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xan_t18b_wok(cons(head(e), cons(al_at(pr, 1), al_at(r, 1))), None)
            }
        }
    }
}

/// Rewrite `match`/`case` arms.
// local
fn xan_t18b_tw_arms(cls: Val, env: Val, pat: bool, st: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        vec![true, reverse(acc), None, None]
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xan_proper_list_p(cl))))) {
            xan_t18b_wbad("Trait error: malformed match or case clause", None)
        } else {
            let r = xan_t18b_tw_tails(tail(cl), (if al_truthy(&(pat)) { xan_t15_env_none(xan_t15_pat_syms(head(cl), None), env) } else { env }), None, st, None, None);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xan_t18b_tw_arms(tail(cls), env, pat, st, cons(cons(head(cl), al_at(r, 1)), acc))
            }
        }
    }
}

/// Rewrite `lambda` bodies under parameter types.
// local
fn xan_t18b_tw_lambda(e: Val, env: Val, st: Val) -> Val {
    if (!(pairp(tail(e)) && al_truthy(&(xan_proper_list_p(head(tail(e))))))) {
        xan_t18b_tw_plain(e, env, st)
    } else {
        let has_ret = if pairp(tail(tail(e))) {
            (if al_truthy(&(xan_arrow_sym_p(nth(2, e)))) { pairp(tail(tail(tail(e)))) } else { None })
        } else {
            None
        };
        let head_2 = if al_truthy(&(has_ret)) {
            vec![sym("lambda"), head(tail(e)), nth(2, e), nth(3, e)]
        } else {
            vec![sym("lambda"), head(tail(e))]
        };
        let body = (if al_truthy(&(has_ret)) { tail(tail(tail(tail(e)))) } else { tail(tail(e)) });
        let r = xan_t18b_tw_tails(body, xan_t15_param_env(head(tail(e)), env), (if al_truthy(&(has_ret)) { nth(3, e) } else { None }), st, None, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t18b_wok(xan_append_fast(head_2, al_at(r, 1)), None)
        }
    }
}

/// Rewrite `if`/`progn`/`when`/`unless`.
// local
fn xan_t18b_tw_ctl(e: Val, env: Val, want: Val, st: Val) -> Val {
    if al_eq(head(e), sym("progn")) {
        let r = xan_t18b_tw_tails(tail(e), env, want, st, None, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t18b_wok(cons(sym("progn"), al_at(r, 1)), al_at(r, 2))
        }
    } else if (!pairp(tail(e))) {
        xan_t18b_wok(e, None)
    } else {
        let c = xan_t18b_tw(head(tail(e)), env, None, st);
        if (al_at(c, 0)).is_none() {
            c
        } else {
            let r = xan_t18b_tw_branches(tail(tail(e)), env, want, st, None, None, al_eq(head(e), sym("if")));
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xan_t18b_wok(cons(head(e), cons(al_at(c, 1), al_at(r, 1))), al_at(r, 2))
            }
        }
    }
}

/// Rewrite `if`/`when`/`unless` branches.
// local
fn xan_t18b_tw_branches(xs: Val, env: Val, want: Val, st: Val, acc: Val, tys: Val, all: bool) -> Val {
    if (!pairp(xs)) {
        vec![
            true,
            reverse(acc),
            (if (al_truthy(&(all)) && pairp(tys) && (!head(tys).is_none())) { head(tys) } else { None }),
            None
        ]
    } else {
        let r = xan_t18b_tw(head(xs), env, (if (al_truthy(&(all)) || tail(xs).is_none()) { want } else { None }), st);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t18b_tw_branches(tail(xs), env, want, st, cons(al_at(r, 1), acc), cons(al_at(r, 2), tys), all)
        }
    }
}

/// Rewrite `cond` clauses.
// local
fn xan_t18b_tw_cond(e: Val, env: Val, want: Val, st: Val) -> Val {
    let r = xan_t18b_tw_cls(tail(e), env, want, st, None);
    if (al_at(r, 0)).is_none() {
        r
    } else {
        xan_t18b_wok(cons(sym("cond"), al_at(r, 1)), None)
    }
}

/// Loop helper for `cond` clauses.
// local
fn xan_t18b_tw_cls(cls: Val, env: Val, want: Val, st: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        vec![true, reverse(acc), None, None]
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xan_proper_list_p(cl))))) {
            xan_t18b_tw_cls(tail(cls), env, want, st, cons(cl, acc))
        } else {
            let r = xan_t18b_tw_tails(cl, env, want, st, None, None);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xan_t18b_tw_cls(tail(cls), env, want, st, cons(al_at(r, 1), acc))
            }
        }
    }
}

/// Expected tail type of a declared return: an inline refined scalar return `(T pred)` over a builtin scalar
/// contributes its base `T`, since the predicate is a contract and never part of the type a trait method's
/// declared result must match (a scalar name takes no type arguments, so no applied type is unwrapped here).
// local
fn xan_t18b_want_ret(rt: Val) -> Val {
    if (pairp(rt) &&
        al_truthy(&(xan_proper_list_p(rt))) &&
        (xan_proper_list_len(rt) == 2) &&
        symbolp(head(rt)) &&
        (!head(rt).is_none()) &&
        pairp(head(tail(rt))) &&
        al_truthy(&(xan_t18b_scalar_ty_p(string_downcase(head(rt).to_string()))))) {
        head(rt)
    } else {
        rt
    }
}

/// Builtin scalar type names, the only ones an inline refined return may wrap.
// local
fn xan_t18b_scalar_ty_p(s: String) -> bool {
    (
        (s == "i64") ||
        (
            (s == "int") ||
            (
                (s == "integer") ||
                (
                    (s == "fixnum") ||
                    (
                        (s == "num") ||
                        (
                            (s == "number") ||
                            (
                                (s == "f64") ||
                                (
                                    (s == "float") ||
                                    (
                                        (s == "bool") ||
                                        ((s == "boolean") || ((s == "str") || ((s == "string") || ((s == "sym") || (s == "symbol")))))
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

/// Rewrite one `def` form under its parameter types.
// local
fn xan_t18b_tw_def(d: Val, st: Val) -> Val {
    if (!(al_truthy(&(xan_proper_list_p(d))) &&
        (xan_proper_list_len(d) >= 4) &&
        al_truthy(&(xan_proper_list_p(nth(2, d)))))) {
        xan_t18b_wok(d, None)
    } else {
        let rest0 = tail(tail(tail(d)));
        let has_ret = if pairp(rest0) {
            (if al_truthy(&(xan_arrow_sym_p(head(rest0)))) { pairp(tail(rest0)) } else { None })
        } else {
            None
        };
        let rt = (if al_truthy(&(has_ret)) { head(tail(rest0)) } else { None });
        let rest1 = (if al_truthy(&(has_ret)) { tail(tail(rest0)) } else { rest0 });
        let has_cap = if pairp(rest1) {
            (if al_truthy(&(xan_cap_form_p(head(rest1)))) { pairp(tail(rest1)) } else { None })
        } else {
            None
        };
        let body = (if al_truthy(&(has_cap)) { tail(rest1) } else { rest1 });
        let r = xan_t18b_tw_tails(body, xan_t15_param_env(nth(2, d), HashMap::new()), xan_t18b_want_ret(rt), st, None, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            let t1 = (if al_truthy(&(has_cap)) { cons(head(rest1), al_at(r, 1)) } else { al_at(r, 1) });
            let t2 = (if al_truthy(&(has_ret)) { cons(head(rest0), cons(rt, t1)) } else { t1 });
            xan_t18b_wok(cons(head(d), cons(head(tail(d)), cons(nth(2, d), t2))), None)
        }
    }
}

/// Scrub `(dyn ...)` annotations to `any` and `(pack-dyn ...)` / effect-trait calls in an unreached effectful def.
// local
fn xan_t18b_scrub_ty(ty: Val, dts: Val) -> Val {
    if ty.is_none() {
        None
    } else if symbolp(ty) {
        if dts.contains_key(string_downcase(ty.to_string())) {
            sym("any")
        } else {
            ty
        }
    } else if (!pairp(ty)) {
        ty
    } else if al_eq(head(ty), sym("quote")) {
        ty
    } else if al_truthy(&(xan_t18b_is(head(ty), "dyn"))) {
        sym("any")
    } else if (symbolp(head(ty)) && dts.contains_key(string_downcase(head(ty).to_string()))) {
        sym("any")
    } else {
        cons(xan_t18b_scrub_ty(head(ty), dts), xan_t18b_scrub_ty_list(tail(ty), dts))
    }
}

/// Scrub a list of type expressions.
// local
fn xan_t18b_scrub_ty_list(xs: Val, dts: Val) -> Val {
    if (!pairp(xs)) {
        xs
    } else {
        cons(xan_t18b_scrub_ty(head(xs), dts), xan_t18b_scrub_ty_list(tail(xs), dts))
    }
}

/// Scrub an expression inside an unreached effectful def while preserving all non-dyn/non-etrait subexpressions.
// local
fn xan_t18b_scrub_expr(e: Val, st: Val, dts: Val) -> Val {
    if (!(pairp(e) && al_truthy(&(xan_proper_list_p(e))))) {
        e
    } else if al_eq(head(e), sym("quote")) {
        e
    } else if (al_truthy(&(xan_t18b_is(head(e), "pack-dyn"))) && (xan_proper_list_len(e) == 3)) {
        vec![sym("progn"), xan_t18b_scrub_expr(nth(2, e), st, dts), 0]
    } else if (symbolp(head(e)) &&
        ((al_at(st, 1)).contains_key(string_downcase(head(e).to_string())) ||
            (al_at(st, 4)).contains_key(string_downcase(head(e).to_string())))) {
        cons(sym("progn"), xan_append_fast(xan_t18b_scrub_expr_list(tail(e), st, dts), vec![0]))
    } else {
        cons(head(e), xan_t18b_scrub_expr_list(tail(e), st, dts))
    }
}

/// Scrub a list of expressions in an unreached effectful def.
// local
fn xan_t18b_scrub_expr_list(xs: Val, st: Val, dts: Val) -> Val {
    if (!pairp(xs)) {
        xs
    } else {
        cons(xan_t18b_scrub_expr(head(xs), st, dts), xan_t18b_scrub_expr_list(tail(xs), st, dts))
    }
}

/// Scrub an unreached effectful def so downstream parsing skips it cleanly without dropping other subexpressions.
// local
fn xan_t18b_scrub_eff_def(d: Val, st: Val, dts: Val) -> Val {
    let d1 = xan_t15_map_annots(
        d,
        (|ty| {
            xan_t18b_scrub_ty(ty, dts)
        })
    );
    let rest0 = tail(tail(tail(d1)));
    let has_ret = if pairp(rest0) {
        (if al_truthy(&(xan_arrow_sym_p(head(rest0)))) { pairp(tail(rest0)) } else { None })
    } else {
        None
    };
    let rest1 = (if al_truthy(&(has_ret)) { tail(tail(rest0)) } else { rest0 });
    let has_cap = if pairp(rest1) {
        (if al_truthy(&(xan_cap_form_p(head(rest1)))) { pairp(tail(rest1)) } else { None })
    } else {
        None
    };
    let body = (if al_truthy(&(has_cap)) { tail(rest1) } else { rest1 });
    let sb = xan_t18b_scrub_expr_list(body, st, dts);
    let t1 = (if al_truthy(&(has_cap)) { cons(head(rest1), sb) } else { sb });
    let t2 = (if al_truthy(&(has_ret)) { cons(head(rest0), cons(head(tail(rest0)), t1)) } else { t1 });
    cons(head(d1), cons(head(tail(d1)), cons(nth(2, d1), t2)))
}

/// Emit monomorphic pure methods for every pure instance of every effect trait.
// local
fn xan_t18b_emit_pure_insts(tns: Val, st: Val, acc: Val) -> Val {
    if tns.is_none() {
        vec![true, acc, None, None]
    } else {
        let r = xan_t18b_emit_inst_list((al_at(st, 2)).get(head(tns)), st, acc);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t18b_emit_pure_insts(tail(tns), st, al_at(r, 1))
        }
    }
}

/// Emit pure instances of one trait (skipping impure instances: reachable calls to them already fail closed).
// local
fn xan_t18b_emit_inst_list(is: Val, st: Val, acc: Val) -> Val {
    if is.is_none() {
        vec![true, acc, None, None]
    } else if (!(al_truthy(&(al_at(head(is), 6))))) {
        xan_t18b_emit_inst_list(tail(is), st, acc)
    } else {
        let inst = head(is);
        let tr = (al_at(st, 0)).get(al_at(inst, 0));
        let r = xan_t18b_emit_inst_methods(al_at(tr, 5), tr, inst, st, acc);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t18b_emit_inst_list(tail(is), st, al_at(r, 1))
        }
    }
}

/// Emit every method of one pure instance, substituting types, associated types, and pure effects.
// local
fn xan_t18b_emit_inst_methods(ms: Val, tr: Val, inst: Val, st: Val, acc: Val) -> Val {
    if ms.is_none() {
        vec![true, acc, None, None]
    } else {
        let m = head(ms);
        let own = al_map_get_or(al_at(inst, 3), al_at(m, 0), None);
        let bm0 = if own.is_none() {
            xan_t15_zip_map(al_at(tr, 1), al_at(inst, 1), HashMap::new())
        } else {
            HashMap::new()
        };
        let bm = xan_t18b_bind_assocs(map_keys(al_at(tr, 4)), inst, bm0);
        let em = xan_t15_zip_map(al_at(tr, 2), al_at(inst, 2), HashMap::new());
        let d0 = xan_t18b_subst_def((if own.is_none() { al_at(m, 5) } else { own }), bm, em);
        let d1 = xan_t15_map_annots(
            d0,
            (|ty| {
                let nr = xan_t18b_norm_proj(ty, st);
                if al_truthy(&(head(nr))) {
                    tail(nr)
                } else {
                    ty
                }
            })
        );
        let d2 = cons(head(d1), cons(xan_t18b_impl_name(al_at(tr, 0), al_at(inst, 1), al_at(m, 0)), tail(tail(d1))));
        let r = xan_t18b_tw_def(d2, st);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t18b_emit_inst_methods(tail(ms), tr, inst, st, cons(al_at(r, 1), acc))
        }
    }
}

/// Bind bare associated type names to an instance's bound types.
// local
fn xan_t18b_bind_assocs(as_: Val, inst: Val, bm: Val) -> Val {
    if as_.is_none() {
        bm
    } else {
        xan_t18b_bind_assocs(tail(as_), inst, map_put(bm, head(as_), al_map_get_or(al_at(inst, 4), head(as_), None)))
    }
}

/// Emit pure specializations of every effect-trait constrained generic.
// local
fn xan_t18b_emit_pure_gens(gns: Val, st: Val, acc: Val) -> Val {
    if gns.is_none() {
        vec![true, acc, None, None]
    } else {
        let gr = (al_at(st, 4)).get(head(gns));
        let r = xan_t18b_emit_gen_sols(gr, al_at(gr, 6), st, acc);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t18b_emit_pure_gens(tail(gns), st, al_at(r, 1))
        }
    }
}

/// Emit pure specializations of one generic `gr`.
// local
fn xan_t18b_emit_gen_sols(gr: Val, sols: Val, st: Val, acc: Val) -> Val {
    if sols.is_none() {
        vec![true, acc, None, None]
    } else if (!(al_truthy(&(al_at(head(sols), 2))))) {
        xan_t18b_emit_gen_sols(gr, tail(sols), st, acc)
    } else {
        let s = head(sols);
        let tup = xan_t18b_sol_tuple(al_at(s, 0), al_at(gr, 3));
        let nm = xan_t18b_gen_inst_name(al_at(gr, 0), tup);
        let d0 = xan_t18b_subst_def(al_at(gr, 5), al_at(s, 0), al_at(s, 1));
        let d1 = xan_t15_map_annots(
            d0,
            (|ty| {
                let nr = xan_t18b_norm_proj(ty, st);
                if al_truthy(&(head(nr))) {
                    tail(nr)
                } else {
                    ty
                }
            })
        );
        let d2 = cons(head(d1), cons(nm, tail(tail(d1))));
        let r = xan_t18b_tw_def(d2, st);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t18b_emit_gen_sols(gr, tail(sols), st, cons(al_at(r, 1), acc))
        }
    }
}

/// Rewrite all top-level forms: drop consumed effect traits/impls/generics, rewrite reachable defs, scrub unreached eff defs.
// local
fn xan_t18b_emit_forms(forms: Val, st: Val, reach: Val, dts: Val, acc: Val) -> Val {
    if forms.is_none() {
        vec![true, reverse(acc), None, None]
    } else {
        let f = head(forms);
        if (!pairp(f)) {
            xan_t18b_emit_forms(tail(forms), st, reach, dts, cons(f, acc))
        } else if (al_eq(head(f), sym("trait")) &&
            pairp(tail(f)) &&
            pairp(head(tail(f))) &&
            symbolp(head(head(tail(f)))) &&
            (al_at(st, 0)).contains_key(string_downcase(head(head(tail(f))).to_string()))) {
            xan_t18b_emit_forms(tail(forms), st, reach, dts, acc)
        } else if al_truthy(&(xan_t18b_impl_of_etrait_p(f, al_at(st, 0)))) {
            xan_t18b_emit_forms(tail(forms), st, reach, dts, acc)
        } else if (al_truthy(&(xan_def_head_p(head(f)))) &&
            pairp(tail(f)) &&
            pairp(head(tail(f))) &&
            symbolp(head(head(tail(f)))) &&
            (al_at(st, 4)).contains_key(string_downcase(head(head(tail(f))).to_string()))) {
            xan_t18b_emit_forms(tail(forms), st, reach, dts, acc)
        } else if (al_truthy(&(xan_def_head_p(head(f)))) && pairp(tail(f))) {
            let nm = (if pairp(head(tail(f))) { head(head(tail(f))) } else { head(tail(f)) });
            let low = (if symbolp(nm) { string_downcase(nm.to_string()) } else { "" });
            if (!reach.contains_key(low)) {
                xan_t18b_emit_forms(tail(forms), st, reach, dts, cons(xan_t18b_scrub_eff_def(f, st, dts), acc))
            } else {
                let r = xan_t18b_tw_def(f, st);
                if (al_at(r, 0)).is_none() {
                    r
                } else {
                    xan_t18b_emit_forms(tail(forms), st, reach, dts, cons(al_at(r, 1), acc))
                }
            }
        } else if (al_truthy(&(member(head(f), vec![sym("law"), sym("bidi-law"), sym("verify-theorem")]))) &&
            (xan_proper_list_len(f) == 5)) {
            let rl = xan_t18b_tw(nth(3, f), xan_t15_param_env(nth(2, f), HashMap::new()), None, st);
            if (al_at(rl, 0)).is_none() {
                rl
            } else {
                let rr = xan_t18b_tw(nth(4, f), xan_t15_param_env(nth(2, f), HashMap::new()), None, st);
                if (al_at(rr, 0)).is_none() {
                    rr
                } else {
                    xan_t18b_emit_forms(tail(forms), st, reach, dts, cons(vec![head(f), head(tail(f)), nth(2, f), al_at(rl, 1), al_at(rr, 1)], acc))
                }
            }
        } else if (al_eq(head(f), sym("type")) &&
            pairp(tail(f)) &&
            (!((xan_t18b_dyn_in_type(nth(2, f), dts)).is_none()))) {
            xan_t18b_emit_forms(tail(forms), st, reach, dts, acc)
        } else if (al_truthy(&(member(head(f), vec![sym("struct"), sym("defstruct"), sym("data")]))) &&
            pairp(tail(f)) &&
            (!((xan_t18b_dyn_in_type(tail(tail(f)), dts)).is_none()))) {
            xan_t18b_emit_forms(tail(forms), st, reach, dts, acc)
        } else {
            xan_t18b_emit_forms(tail(forms), st, reach, dts, cons(f, acc))
        }
    }
}

/// Zero-instance check (Wave-T15 rule -> ok:false): every effect-trait constrained generic must have >= 1 pure instance.
// local
fn xan_t18b_chk_zero_gens(gns: Val, gens: Val) -> Val {
    if gns.is_none() {
        cons(true, None)
    } else {
        let gr = gens.get(head(gns));
        let ps = xan_t18b_count_pure_sols(al_at(gr, 6), 0);
        if (ps == 0) {
            cons(
                None,
                concat("Verification target ", al_at(gr, 0), " has zero checked instances: no pure impl satisfies its constraints")
            )
        } else {
            xan_t18b_chk_zero_gens(tail(gns), gens)
        }
    }
}

/// Count pure solutions in `sols`.
// local
fn xan_t18b_count_pure_sols(sols: Val, n: i64) -> i64 {
    if sols.is_none() {
        n
    } else {
        xan_t18b_count_pure_sols(tail(sols), (if al_truthy(&(al_at(head(sols), 2))) { al_wrap((n + 1)) } else { n }))
    }
}

/// Zero-instance check: every effect-trait default method must be inherited by >= 1 pure instance.
// local
fn xan_t18b_chk_zero_defaults(tns: Val, st: Val) -> Val {
    if tns.is_none() {
        cons(true, None)
    } else {
        let tr = (al_at(st, 0)).get(head(tns));
        let is = xan_t18b_pure_insts(al_map_get_or(al_at(st, 2), head(tns), None), None);
        let bad = xan_t18b_unused_default(al_at(tr, 5), is);
        if (!bad.is_none()) {
            cons(
                None,
                concat("Verification target default method ", bad, " of trait ", head(tns), " has zero checked instances (no pure instance inherits it)")
            )
        } else {
            xan_t18b_chk_zero_defaults(tail(tns), st)
        }
    }
}

/// Filter pure instances of a trait.
// local
fn xan_t18b_pure_insts(is: Val, acc: Val) -> Val {
    if is.is_none() {
        reverse(acc)
    } else if al_truthy(&(al_at(head(is), 6))) {
        xan_t18b_pure_insts(tail(is), cons(head(is), acc))
    } else {
        xan_t18b_pure_insts(tail(is), acc)
    }
}

/// First default method not inherited by any pure instance.
// local
fn xan_t18b_unused_default(ms: Val, is: Val) -> Val {
    if ms.is_none() {
        None
    } else if ((!((al_at(head(ms), 5)).is_none())) &&
        (!(al_truthy(&(xan_t18b_inherits_p(al_at(head(ms), 0), is)))))) {
        al_at(head(ms), 0)
    } else {
        xan_t18b_unused_default(tail(ms), is)
    }
}

/// True when some instance in `is` does not override method `m`.
// local
fn xan_t18b_inherits_p(m: String, is: Val) -> bool {
    if is.is_none() {
        None
    } else if (!((al_at(head(is), 3)).contains_key(m))) {
        true
    } else {
        xan_t18b_inherits_p(m, tail(is))
    }
}

/// Check supertrait obligations on every concrete instance (including effect variance compatibility).
// local
fn xan_t18b_chk_all_supers(tns: Val, st: Val) -> Val {
    if tns.is_none() {
        cons(true, None)
    } else {
        xan_let_ok(
            (_r(xan_t18b_chk_inst_list_supers(al_map_get_or(al_at(st, 2), head(tns), None), st)))(),
            xan_t18b_chk_all_supers(tail(tns), st)
        )
    }
}

/// Check supertrait obligations for one trait's instance list.
// local
fn xan_t18b_chk_inst_list_supers(is: Val, st: Val) -> Val {
    if is.is_none() {
        cons(true, None)
    } else {
        let inst = head(is);
        let tr = (al_at(st, 0)).get(al_at(inst, 0));
        xan_let_ok(
            (_s(xan_t18b_chk_inst_supers(al_at(tr, 6), tr, inst, st)))(),
            xan_t18b_chk_inst_list_supers(tail(is), st)
        )
    }
}

/// Check every supertrait of instance `inst`.
// local
fn xan_t18b_chk_inst_supers(ss: Val, tr: Val, inst: Val, st: Val) -> Val {
    if ss.is_none() {
        cons(true, None)
    } else {
        let sup = string_downcase(head(head(ss)).to_string());
        let bm = xan_t15_zip_map(al_at(tr, 1), al_at(inst, 1), HashMap::new());
        let em = xan_t15_zip_map(al_at(tr, 2), al_at(inst, 2), HashMap::new());
        if (al_at(st, 0)).contains_key(sup) {
            let str0 = (al_at(st, 0)).get(sup);
            let n = xan_proper_list_len(al_at(str0, 1));
            let m = xan_proper_list_len(al_at(str0, 2));
            let tup = xan_t18b_tsubst_list(xan_t15_taken(tail(head(ss)), n), bm);
            let ea = xan_t18b_pad_effs(xan_t15_dropn(tail(head(ss)), n), m);
            let sinst = xan_t18b_find_inst(sup, tup, st);
            if sinst.is_none() {
                cons(
                    None,
                    concat("Type error: types (", xan_t18b_tuple_text(tup), ") do not implement trait ", sup, " required by the impl of ", al_at(tr, 0), " for (", xan_t18b_tuple_text(al_at(inst, 1)), ")")
                )
            } else {
                let req = xan_t18b_norm_eff_list(ea, em, None, None);
                let ok = if al_truthy(&(head(req))) {
                    xan_t18b_super_effs_ok(al_at(sinst, 2), tail(req), al_at(str0, 2), al_at(str0, 3))
                } else {
                    None
                };
                if al_truthy(&(ok)) {
                    xan_t18b_chk_inst_supers(tail(ss), tr, inst, st)
                } else {
                    cons(
                        None,
                        concat("Type error: supertrait ", sup, " for (", xan_t18b_tuple_text(tup), ") has incompatible effects for impl of ", al_at(tr, 0))
                    )
                }
            }
        } else {
            let tup = xan_t18b_tsubst_list(tail(head(ss)), bm);
            if al_truthy(&(xan_t18b_other_impl_p(sup, tup, st))) {
                xan_t18b_chk_inst_supers(tail(ss), tr, inst, st)
            } else {
                cons(
                    None,
                    concat("Type error: types (", xan_t18b_tuple_text(tup), ") do not implement trait ", sup, " required by the impl of ", al_at(tr, 0), " for (", xan_t18b_tuple_text(al_at(inst, 1)), ")")
                )
            }
        }
    }
}

/// True when every supertrait effect argument satisfies its variance against `req`.
// local
fn xan_t18b_super_effs_ok(actuals: Val, reqs: Val, eps: Val, varmap: Val) -> bool {
    if (actuals.is_none() || reqs.is_none() || eps.is_none()) {
        true
    } else if al_truthy(&(xan_t18b_eff_compat_p(varmap.get(head(eps)), head(actuals), head(reqs)))) {
        xan_t18b_super_effs_ok(tail(actuals), tail(reqs), tail(eps), varmap)
    } else {
        None
    }
}

/// Zero-instance check: every effect-trait parameterized impl must yield >= 1 pure checked instance.
// local
fn xan_t18b_chk_zero_pimpls(tns: Val, st: Val) -> Val {
    if tns.is_none() {
        cons(true, None)
    } else {
        let tn = head(tns);
        let pis = (al_at(st, 3)).get(tn);
        let pure_is = xan_t18b_pure_insts(al_map_get_or(al_at(st, 2), tn, None), None);
        let bad = xan_t18b_unused_pimpl(pis, pure_is);
        if (!bad.is_none()) {
            cons(
                None,
                concat("Verification target impl of ", tn, " for (", xan_t18b_tuple_text(al_at(bad, 4)), ") has zero checked instances")
            )
        } else {
            xan_t18b_chk_zero_pimpls(tail(tns), st)
        }
    }
}

/// First parameterized impl with no pure generated instance matching its patterns.
// local
fn xan_t18b_unused_pimpl(pis: Val, is: Val) -> Val {
    if pis.is_none() {
        None
    } else if al_truthy(&(xan_t18b_pimpl_has_inst_p(head(pis), is))) {
        xan_t18b_unused_pimpl(tail(pis), is)
    } else {
        head(pis)
    }
}

/// True when some parameterized-origin pure instance in `is` matches `pi`'s patterns.
// local
fn xan_t18b_pimpl_has_inst_p(pi: Val, is: Val) -> bool {
    if is.is_none() {
        None
    } else if (al_eq(al_at(head(is), 5), sym("param")) &&
        al_truthy(&(head(xan_t15_match_list(
            al_at(pi, 4),
            al_at(head(is), 1),
            xan_t18b_map_car(al_at(pi, 1)),
            HashMap::new(),
            HashMap::new()
        ))))) {
        true
    } else {
        xan_t18b_pimpl_has_inst_p(pi, tail(is))
    }
}

/// Emission round with bounded on-demand parameterized impl instantiation.
// local
fn xan_t18b_rounds(forms: Val, st: Val, reach: Val, dts: Val, n: i64) -> Val {
    xan_let_ok(
        (_o(xan_t18b_chk_overlap(map_keys(al_at(st, 0)), st)))(
            _s(xan_t18b_chk_all_supers(map_keys(al_at(st, 0)), st)),
            gens(xan_t18b_collect_gens(forms, st, HashMap::new()))
        ),
        {
            let sigs = xan_t18b_collect_psigs(forms, gens, HashMap::new());
            let st2 = vec![al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), gens, al_at(st, 5), al_at(st, 6), sigs];
            let r = xan_t18b_emit_forms(forms, st2, reach, dts, None);
            let gi = if al_truthy(&(al_at(r, 0))) {
                xan_t18b_emit_pure_insts(map_keys(al_at(st2, 2)), st2, None)
            } else {
                r
            };
            let gg = if (al_truthy(&(al_at(r, 0))) && al_truthy(&(al_at(gi, 0)))) {
                xan_t18b_emit_pure_gens(map_keys(gens), st2, al_at(gi, 1))
            } else {
                gi
            };
            if (al_truthy(&(al_at(r, 0))) && al_truthy(&(al_at(gi, 0))) && al_truthy(&(al_at(gg, 0)))) {
                xan_let_ok(
                    (_zg(xan_t18b_chk_zero_gens(map_keys(gens), gens)))(
                        _zp(xan_t18b_chk_zero_pimpls(map_keys(al_at(st2, 3)), st2)),
                        _zd(xan_t18b_chk_zero_defaults(map_keys(al_at(st2, 0)), st2))
                    ),
                    cons(true, xan_append_fast(al_at(r, 1), reverse(al_at(gg, 1))))
                )
            } else if ((!((al_at(gg, 3)).is_none())) &&
                (n < 8) &&
                (!((xan_t18b_serve_need(al_at(gg, 3), st)).is_none()))) {
                xan_t18b_rounds(forms, xan_t18b_add_inst(xan_t18b_serve_need(al_at(gg, 3), st), st), reach, dts, al_wrap((n + 1)))
            } else {
                cons(None, al_at(gg, 1))
            }
        }
    )
}

/// Entry point for Wave-T18B proof-tool parity in alien-verify (runs right before xan-t15-desugar).
pub fn xan_t18b_desugar(forms: Val) -> Val {
    if (!al_truthy(&(xan_t18b_present_p(forms)))) {
        cons(true, forms)
    } else {
        let rs = xan_t18b_find_sym(vec![forms], "__xt18_");
        let re = xan_t15_rec_impl_err(forms);
        if (!rs.is_none()) {
            cons(None, concat("Trait error: symbol ", rs.to_string(), " uses the reserved __xt18_ namespace"))
        } else if (!re.is_none()) {
            cons(None, re)
        } else {
            let dts = xan_t18b_collect_dyn_types(forms, HashMap::new(), 16);
            let reach = xan_t18b_compute_reach(forms);
            xan_let_ok(
                (_dn(xan_t18b_chk_reach_dyn(forms, reach, dts)))(
                    _al(
                        xan_t15_alias_targets(
                            forms,
                            xan_t15_alias_names(forms, HashMap::new()),
                            xan_t15_trait_names(forms, HashMap::new())
                        )
                    ),
                    st1(
                        xan_t18b_collect_traits(forms, vec![
                            HashMap::new(),
                            HashMap::new(),
                            HashMap::new(),
                            HashMap::new(),
                            HashMap::new(),
                            HashMap::new(),
                            HashMap::new(),
                            HashMap::new()
                        ])
                    ),
                    _sh(xan_t18b_chk_all_shorthand(forms, al_at(st1, 0))),
                    st2(xan_t18b_collect_impls(forms, st1))
                ),
                if ((al_at(st2, 0)).len() == 0) {
                    {
                        let r = xan_t18b_emit_forms(forms, st2, reach, dts, None);
                        if al_truthy(&(al_at(r, 0))) {
                            cons(true, al_at(r, 1))
                        } else {
                            cons(None, al_at(r, 1))
                        }
                    }
                } else {
                    {
                        let st3 = xan_t18b_inst_fix(xan_t18b_demand(forms, st2, None), st2, 16);
                        xan_t18b_rounds(forms, st3, reach, dts, 0)
                    }
                }
            )
        }
    }
}

