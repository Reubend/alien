// [Alien pure view (rust) | 227 fns, 0 structs | 2 effectful]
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

/// True when `texpr` is a `(dyn ...)` proper list form.
pub fn xae_t18b_dyn_form_p(texpr: Val) -> bool {
    if pairp(texpr) {
        if al_truthy(&(xae_case_proper_p(texpr))) {
            (
                symbolp(head(texpr)) &&
                ((!head(texpr).is_none()) && (string_downcase(head(texpr).to_string()) == "dyn"))
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// True when `x` is a `!`-prefixed effect symbol (excluding FBIP uniqueness bases like `!vec`).
pub fn xae_t18b_eff_atom_p(x: Val) -> bool {
    xae_eff_sym_shape_p(x)
}

/// True when every element of a non-empty proper list `xs` is a `!`-prefixed effect atom (or nested effect list).
// local
fn xae_t18b_eff_list_elems_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        if al_truthy(&(al_or(
                xae_t18b_eff_atom_p(head(xs)),
                || (if pairp(head(xs)) { xae_t18b_eff_list_elems_p(head(xs)) } else { None })
            ))) {
            xae_t18b_eff_list_elems_p(tail(xs))
        } else {
            None
        }
    } else {
        None
    }
}

/// True when `x` has the syntactic shape of an effect argument: `!cap`, `!pure`, `!e`, or `(!cap ...)`.
pub fn xae_t18b_eff_arg_p(x: Val) -> bool {
    al_or(xae_t18b_eff_atom_p(x), || (if pairp(x) { xae_t18b_eff_list_elems_p(x) } else { None }))
}

/// Counts the non-effect type parameters in a raw trait header parameter list.
pub fn xae_t18b_hdr_tp_count(ps: Val) -> i64 {
    xae_t18b_hdr_tp_count_loop(ps, 0)
}

/// Tail-recursive counter skipping `!`-prefixed effect parameters in a trait header.
// local
fn xae_t18b_hdr_tp_count_loop(ps: Val, acc: i64) -> i64 {
    if (!pairp(ps)) {
        acc
    } else {
        let p = head(ps);
        xae_t18b_hdr_tp_count_loop(tail(ps), if (al_truthy(&(xae_sym_bang_p(p))) || (pairp(p) && al_truthy(&(xae_sym_bang_p(head(p)))))) {
            acc
        } else {
            al_wrap((acc + 1))
        })
    }
}

/// Extracts lowercased non-effect type parameter names from a trait header parameter list.
pub fn xae_t18b_strip_eff_syms(ps: Val) -> Val {
    xae_t18b_strip_eff_syms_loop(ps, None)
}

/// Accumulates lowercased non-effect symbols from `ps`.
// local
fn xae_t18b_strip_eff_syms_loop(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        let p = head(ps);
        if (symbolp(p) && (!p.is_none()) && (!al_truthy(&(xae_sym_bang_p(p))))) {
            xae_t18b_strip_eff_syms_loop(tail(ps), cons(string_downcase(p.to_string()), acc))
        } else {
            xae_t18b_strip_eff_syms_loop(tail(ps), acc)
        }
    }
}

/// Splits an impl target or `:where` argument list into `(values type-args eff-args bad-order-p)`.
pub fn xae_t18b_split_eff_args(xs: Val) -> Val {
    xae_t18b_split_eff_loop(xs, None, None, None)
}

/// Walks `xs`, collecting leading type arguments and trailing effect arguments; flags any type after an effect.
// local
fn xae_t18b_split_eff_loop(xs: Val, tacc: Val, eacc: Val, in_eff: bool) -> Val {
    if (!pairp(xs)) {
        (reverse(tacc), reverse(eacc), None)
    } else {
        let x = head(xs);
        if al_truthy(&(xae_t18b_eff_arg_p(x))) {
            xae_t18b_split_eff_loop(tail(xs), tacc, cons(x, eacc), true)
        } else if al_truthy(&(in_eff)) {
            (reverse(tacc), reverse(eacc), true)
        } else {
            xae_t18b_split_eff_loop(tail(xs), cons(x, tacc), eacc, None)
        }
    }
}

/// Strips trailing effect arguments from an impl target list or `:where` constraint argument list.
pub fn xae_t18b_strip_eff_args(xs: Val) -> Val {
    let (targs, _eargs, _bad) = xae_t18b_split_eff_args(xs);
    targs
}

/// Returns the lowercase type-parameter name when `:where` trait constraint `w` has one bare type arg in `tpset`.
pub fn xae_t18b_unary_wcon_tp(w: Val, tpset: Val) -> Val {
    if (!(al_eq(al_at(w, 0), sym("trait")))) {
        None
    } else {
        let targs = xae_t18b_strip_eff_args(al_at(w, 2));
        if (pairp(targs) &&
            tail(targs).is_none() &&
            symbolp(head(targs)) &&
            (!head(targs).is_none()) &&
            tpset.contains_key(string_downcase(head(targs).to_string()))) {
            string_downcase(head(targs).to_string())
        } else {
            None
        }
    }
}

/// Lexicographic byte comparison `a < b` on strings for canonical effect sorting.
// local
fn xae_t18b_str_lt_loop(a: String, b: String, i: i64, na: i64, nb: i64) -> bool {
    if ((i >= na) && (i >= nb)) {
        None
    } else if (i >= na) {
        true
    } else if (i >= nb) {
        None
    } else if (al_at(a, i) < al_at(b, i)) {
        true
    } else if (al_at(a, i) > al_at(b, i)) {
        None
    } else {
        xae_t18b_str_lt_loop(a, b, al_wrap((i + 1)), na, nb)
    }
}

/// True when string `a` sorts strictly before string `b`.
// local
fn xae_t18b_str_lt_p(a: String, b: String) -> bool {
    xae_t18b_str_lt_loop(a, b, 0, a.len(), b.len())
}

/// Inserts string `s` into a sorted, deduplicated list of strings.
// local
fn xae_t18b_insert_sorted(s: String, xs: Val) -> Val {
    if xs.is_none() {
        vec![s]
    } else if (s == head(xs)) {
        xs
    } else if al_truthy(&(xae_t18b_str_lt_p(s, head(xs)))) {
        cons(s, xs)
    } else {
        cons(head(xs), xae_t18b_insert_sorted(s, tail(xs)))
    }
}

/// Inserts every string from `items` into sorted deduplicated list `acc`.
// local
fn xae_t18b_insert_all(items: Val, acc: Val) -> Val {
    if (!pairp(items)) {
        acc
    } else {
        xae_t18b_insert_all(tail(items), xae_t18b_insert_sorted(head(items), acc))
    }
}

/// Flattens an effect expression with substitution map `sub` (`"!e"` -> list of cap/var strings) into raw strings.
// local
fn xae_t18b_flatten_eff(e: Val, sub: Val, acc: Val) -> Val {
    if e.is_none() {
        acc
    } else if symbolp(e) {
        let low = string_downcase(e.to_string());
        if (low == "!pure") {
            acc
        } else if sub.contains_key(low) {
            xae_t18b_insert_all(sub.get(low), acc)
        } else {
            xae_t18b_insert_sorted(low, acc)
        }
    } else if pairp(e) {
        xae_t18b_flatten_eff(tail(e), sub, xae_t18b_flatten_eff(head(e), sub, acc))
    } else {
        acc
    }
}

/// Normalizes an effect specification under substitution `sub`: substituted, flattened, `!pure` dropped, deduped, sorted.
pub fn xae_t18b_norm_eff(e: Val, sub: Val) -> Val {
    xae_t18b_flatten_eff(e, sub, None)
}

/// Formats a normalized effect list (`nil` -> `"!pure"`, singleton -> `"!fs"`, multi -> `"(!fs !io)"`).
pub fn xae_t18b_fmt_eff(nf: Val) -> String {
    if nf.is_none() {
        "!pure"
    } else if tail(nf).is_none() {
        head(nf)
    } else {
        concat("(", string_join(nf, " "), ")")
    }
}

/// Converts a normalized effect list back to surface syntax (`!pure`, `!cap`, or `(!cap1 !cap2)`).
// local
fn xae_t18b_nf_to_sexp(nf: Val) -> Val {
    if nf.is_none() {
        sym("!pure")
    } else if tail(nf).is_none() {
        string_to_symbol(head(nf))
    } else {
        xae_syms_of(nf, None)
    }
}

/// Checks whether normalized impl effects `eff-nf` satisfy required `req-nf` under variance `v` (`'co`, `'contra`, `'inv`).
pub fn xae_t18b_eff_var_ok_p(eff_nf: Val, req_nf: Val, v: Symbol) -> bool {
    if al_eq(v, sym("co")) {
        xae_eff_subset_p(eff_nf, req_nf)
    } else if al_eq(v, sym("contra")) {
        xae_eff_subset_p(req_nf, eff_nf)
    } else {
        (eff_nf == req_nf)
    }
}

/// Renders variance symbol `'co` / `'contra` / `'inv` as diagnostic prose (`covariant` / `contravariant` / `invariant`).
// local
fn xae_t18b_var_name(v: Symbol) -> String {
    if al_eq(v, sym("co")) {
        "covariant"
    } else if al_eq(v, sym("contra")) {
        "contravariant"
    } else {
        "invariant"
    }
}

/// Reads the Wave-T18B trait effect metadata `#(eps vars super-effs)` from `smap`, or nil if none.
pub fn xae_t18b_trait_eff_rec(tname: String, smap: Val) -> Val {
    smap.get(string_to_symbol(concat("__trait_eff:", tname)))
}

/// Returns the declared effect parameter list of trait `tname` (or nil).
pub fn xae_t18b_trait_eps(tname: String, smap: Val) -> Val {
    let r = xae_t18b_trait_eff_rec(tname, smap);
    if r.is_none() {
        None
    } else {
        al_at(r, 0)
    }
}

/// Returns the per-effect-parameter variance list of trait `tname` (or nil).
pub fn xae_t18b_trait_vars(tname: String, smap: Val) -> Val {
    let r = xae_t18b_trait_eff_rec(tname, smap);
    if r.is_none() {
        None
    } else {
        al_at(r, 1)
    }
}

/// True when any element in normalized effect list `nf` is an effect variable (not a builtin capability).
// local
fn xae_t18b_nf_has_var_p(nf: Val) -> bool {
    if (!pairp(nf)) {
        None
    } else if al_truthy(&({
        let s = head(nf);
        let b = if (s.len() > 1) {
            (&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            ""
        };
        (!al_truthy(&(xae_cap_name_valid_p(b))))
    })) {
        true
    } else {
        xae_t18b_nf_has_var_p(tail(nf))
    }
}

/// Returns the first effect variable in a raw effect expression (not `!pure` and not a valid capability), or nil.
// local
fn xae_t18b_first_eff_var(e: Val) -> Val {
    if e.is_none() {
        None
    } else if symbolp(e) {
        let low = string_downcase(e.to_string());
        let base = if ((low.len() > 1) && (al_at(low, 0) == 33)) {
            (&low[1..low.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            ""
        };
        if ((base == "pure") || al_truthy(&(xae_cap_name_valid_p(base)))) {
            None
        } else {
            low
        }
    } else if pairp(e) {
        let h = xae_t18b_first_eff_var(head(e));
        if (!h.is_none()) {
            h
        } else {
            xae_t18b_first_eff_var(tail(e))
        }
    } else {
        None
    }
}

/// Pads trailing missing effect arguments up to `want` with `'!pure`.
// local
fn xae_t18b_pad_effs(es: Val, want: i64) -> Val {
    let got = xae_proper_list_len_loop(es, 0);
    if (got >= want) {
        es
    } else {
        append(es, xae_t18b_repeat_pure(al_wrap((want - got)), None))
    }
}

/// Builds a list of `n` `'!pure` symbols.
// local
fn xae_t18b_repeat_pure(n: i64, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xae_t18b_repeat_pure(al_wrap((n - 1)), cons(sym("!pure"), acc))
    }
}

/// True when a raw `(trait (Name ...) ...)` header includes any `!`-prefixed effect parameter or `(!e ...)` form.
pub fn xae_t18b_trait_has_eff_p(args: Val) -> bool {
    if pairp(args) {
        if pairp(head(args)) {
            if al_truthy(&(xae_case_proper_p(head(args)))) {
                xae_t18b_list_has_eff_param_p(tail(head(args)))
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

/// Scans header parameter list `ps` for any `!`-prefixed symbol or pair headed by one.
// local
fn xae_t18b_list_has_eff_param_p(ps: Val) -> bool {
    if (!pairp(ps)) {
        None
    } else if (al_truthy(&(xae_sym_bang_p(head(ps)))) ||
        (pairp(head(ps)) && al_truthy(&(xae_sym_bang_p(head(head(ps))))))) {
        true
    } else {
        xae_t18b_list_has_eff_param_p(tail(ps))
    }
}

/// Validates a single effect token in a trait method's effect clause against capabilities, `!pure`, and `effset`.
// local
fn xae_t18b_chk_method_eff_atom(x: Val, effset: Val, mlow: String, tname: String) -> bool {
    if (!(symbolp(x) && (!x.is_none()) && al_truthy(&(xae_sym_bang_p(x))))) {
        xae_raise(concat("Trait error: method ", mlow, " of trait ", tname, " has a malformed effect clause"))
    } else {
        let low = string_downcase(x.to_string());
        let base = if (low.len() > 1) {
            (&low[1..low.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            ""
        };
        if ((base == "pure") || al_truthy(&(xae_cap_name_valid_p(base))) || effset.contains_key(low)) {
            true
        } else {
            xae_raise(concat("Trait error: undeclared effect variable ", low, " in method ", mlow, " of trait ", tname))
        }
    }
}

/// Validates every element of a parenthesized method effect list.
// local
fn xae_t18b_chk_method_eff_list(xs: Val, effset: Val, mlow: String, tname: String) -> bool {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        xae_raise(concat("Trait error: method ", mlow, " of trait ", tname, " has a malformed effect clause"))
    } else {
        if pairp(head(xs)) {
            xae_t18b_chk_method_eff_list(head(xs), effset, mlow, tname);
        } else {
            xae_t18b_chk_method_eff_atom(head(xs), effset, mlow, tname);
        }
        xae_t18b_chk_method_eff_list(tail(xs), effset, mlow, tname)
    }
}

/// Validates a trait method's effect clause for any trait (with or without effect parameters), rejecting undeclared `!e`.
pub fn xae_t18b_chk_method_eff(eff: Val, effset: Val, mlow: String, tname: String) -> bool {
    if eff.is_none() {
        true
    } else if symbolp(eff) {
        xae_t18b_chk_method_eff_atom(eff, effset, mlow, tname)
    } else if (pairp(eff) && al_truthy(&(xae_case_proper_p(eff)))) {
        xae_t18b_chk_method_eff_list(eff, effset, mlow, tname)
    } else {
        xae_raise(concat("Trait error: method ", mlow, " of trait ", tname, " has a malformed effect clause"))
    }
}

/// Partitions trait header parameters into `(values tps eps)` with Wave-T18B rule 1 diagnostics.
// local
fn xae_t18b_parse_trait_params(ps: Val, tname: String, seen: Val, tpacc: Val, epacc: Val) -> Val {
    if (!pairp(ps)) {
        if tpacc.is_none() {
            xae_raise(concat("Trait error: trait ", tname, " expects at least 1 type parameter"))
        } else {
            (reverse(tpacc), reverse(epacc))
        }
    } else {
        let p = head(ps);
        if (pairp(p) && symbolp(head(p)) && (!head(p).is_none()) && al_truthy(&(xae_sym_bang_p(head(p))))) {
            xae_raise(concat("Trait error: effect parameter ", string_downcase(head(p).to_string()), " of trait ", tname, " cannot carry trait constraints"))
        } else if (!(symbolp(p) && (!p.is_none()))) {
            xae_raise(concat("Trait error: invalid type parameter in trait ", tname))
        } else {
            let raw = p.to_string();
            let low = string_downcase(raw);
            if al_truthy(&(xae_sym_bang_p(p))) {
                let base = if (low.len() > 1) {
                    (&low[1..low.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                } else {
                    ""
                };
                if ((base.len() == 0) ||
                    (base == "pure") ||
                    (base == "unique") ||
                    al_truthy(&(xae_cap_name_valid_p(base))) ||
                    al_truthy(&(xae_type_fbip_base_p(base))) ||
                    (string_find(raw, "/", 0) >= 0)) {
                    xae_raise(concat("Trait error: invalid effect parameter ", low, " in the header of trait ", tname))
                } else if seen.contains_key(low) {
                    xae_raise(concat("Trait error: trait ", tname, " declares effect parameter ", low, " twice"))
                } else {
                    xae_t18b_parse_trait_params(tail(ps), tname, map_put(seen, low, true), tpacc, cons(low, epacc))
                }
            } else if al_truthy(&(xae_t15_kw_sym_p(low))) {
                xae_raise(concat("Type error: keyword ", low, " is not a type parameter"))
            } else if (al_truthy(&(xae_known_type_sym_p(p))) || (string_find(raw, "/", 0) >= 0)) {
                xae_raise(concat("Trait error: invalid type parameter ", low, " in trait ", tname))
            } else if seen.contains_key(low) {
                xae_raise(concat("Trait error: trait ", tname, " declares type parameter ", low, " twice"))
            } else {
                xae_t18b_parse_trait_params(tail(ps), tname, map_put(seen, low, true), cons(low, tpacc), epacc)
            }
        }
    }
}

/// Parses a Wave-T18B trait header `(Name tp ... ep ...)` into `(values tname tps eps)`.
// local
fn xae_t18b_parse_trait_hdr(hdr: Val, smap: Val) -> Val {
    if ((!pairp(hdr)) ||
        (!al_truthy(&(xae_case_proper_p(hdr)))) ||
        (!symbolp(head(hdr))) ||
        head(hdr).is_none() ||
        (!pairp(tail(hdr)))) {
        xae_raise("Trait error: expected (trait (Name a ...) ...)")
    } else {
        let raw = head(hdr).to_string();
        let _sp = xae_t15_chk_no_lead_space(raw);
        let low = string_downcase(raw);
        if (al_truthy(&(xae_sym_bang_p(head(hdr)))) ||
            al_truthy(&(xae_user_type_name_clash_p(string_to_symbol(xae_base_name(low))))) ||
            al_truthy(&(xae_t15_kw_sym_p(xae_base_name(low)))) ||
            (!al_truthy(&(xae_qual_name_ok_p(low))))) {
            xae_raise(concat("Trait error: invalid trait name ", low))
        } else if (!((xae_lookup_trait(low, smap)).is_none())) {
            xae_raise(concat("Trait error: duplicate trait ", low))
        } else if ((!((smap.get(string_to_symbol(concat("__stype:", low)))).is_none())) ||
            (!((smap.get(string_to_symbol(concat("__dtype:", low)))).is_none())) ||
            (!((xae_lookup_alias(low, smap)).is_none()))) {
            xae_raise(concat("Trait error: trait ", low, " conflicts with an existing type"))
        } else {
            let (tps, eps) = xae_t18b_parse_trait_params(tail(hdr), low, HashMap::new(), None, None);
            (low, tps, eps)
        }
    }
}

/// Validates an effect argument expression against capabilities, `!pure`, and declared `effset`.
// local
fn xae_t18b_chk_eff_arg(e: Val, effset: Val, ctx: String) -> bool {
    if e.is_none() {
        true
    } else if symbolp(e) {
        if (!al_truthy(&(xae_t18b_eff_atom_p(e)))) {
            xae_raise(concat("Type error: invalid effect argument ", xae_format_sexp(e), " in ", ctx))
        } else {
            let low = string_downcase(e.to_string());
            let base = (&low[1..low.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            if ((base == "pure") || al_truthy(&(xae_cap_name_valid_p(base))) || effset.contains_key(low)) {
                true
            } else {
                xae_raise(concat("Type error: unknown effect ", low))
            }
        }
    } else if (pairp(e) && al_truthy(&(xae_case_proper_p(e)))) {
        xae_t18b_chk_eff_arg_list(e, effset, ctx)
    } else {
        xae_raise(concat("Type error: invalid effect argument ", xae_format_sexp(e), " in ", ctx))
    }
}

/// Validates each effect argument in a list against `effset`.
// local
fn xae_t18b_chk_eff_arg_list(es: Val, effset: Val, ctx: String) -> bool {
    if (!pairp(es)) {
        true
    } else {
        xae_t18b_chk_eff_arg(head(es), effset, ctx);
        xae_t18b_chk_eff_arg_list(tail(es), effset, ctx)
    }
}

/// Parses `:super` entries that may carry trailing effect arguments into `(values sups smaps seffs)`.
// local
fn xae_t18b_parse_supers(es: Val, tname: String, tps: Val, effset: Val, smap: Val, seen: Val, nacc: Val, macc: Val, eacc: Val) -> Val {
    if (!pairp(es)) {
        (reverse(nacc), reverse(macc), reverse(eacc))
    } else {
        let e = head(es);
        if (!(pairp(e) &&
            al_truthy(&(xae_case_proper_p(e))) &&
            symbolp(head(e)) &&
            (!head(e).is_none()) &&
            pairp(tail(e)))) {
            xae_raise(concat("Trait error: malformed supertrait ", xae_format_sexp(e), " in trait ", tname))
        } else {
            let sn = string_downcase(head(e).to_string());
            let strec = xae_lookup_trait(sn, smap);
            if (sn == tname) {
                xae_raise(concat("Trait error: supertrait cycle: ", tname, " -> ", tname))
            } else if strec.is_none() {
                xae_raise(concat("Trait error: unknown supertrait ", sn, " of trait ", tname))
            } else {
                let (targs, eargs, bad) = xae_t18b_split_eff_args(tail(e));
                let want_t = xae_proper_list_len_loop(xae_t15_trec_tps(strec), 0);
                let got_t = xae_proper_list_len_loop(targs, 0);
                let want_e = xae_proper_list_len_loop(xae_t18b_trait_eps(sn, smap), 0);
                let got_e = xae_proper_list_len_loop(eargs, 0);
                if al_truthy(&(bad)) {
                    xae_raise(concat("Trait error: malformed supertrait ", xae_format_sexp(e), " in trait ", tname))
                } else if (!(want_t == got_t)) {
                    xae_raise(concat("Type error: trait ", sn, " expects ", want_t.to_string(), " type arguments, got ", got_t.to_string()))
                } else if (got_e > want_e) {
                    xae_raise(concat("Trait error: supertrait ", sn, " of trait ", tname, " expects at most ", want_e.to_string(), " effect arguments, got ", got_e.to_string()))
                } else {
                    let _ec = xae_t18b_chk_eff_arg_list(eargs, effset, concat("supertrait ", sn));
                    let idxs = xae_t15_super_arg_idxs(targs, tps, sn, tname, None);
                    let skey = concat(sn, ":", xae_format_sexp(idxs));
                    let padded = xae_t18b_pad_effs(eargs, want_e);
                    if seen.contains_key(skey) {
                        xae_raise(concat("Trait error: duplicate supertrait ", sn, " in trait ", tname))
                    } else {
                        xae_t18b_parse_supers(tail(es), tname, tps, effset, smap, map_put(seen, skey, true), (if al_truthy(&(xae_eff_member_p(sn, nacc))) { nacc } else { cons(sn, nacc) }), cons(cons(sn, idxs), macc), cons(cons(sn, padded), eacc))
                    }
                }
            }
        }
    }
}

/// Validates every `(name type)` entry of a trait method signature under both `tpset` and `effset`.
// local
fn xae_t18b_chk_method_params(ps: Val, mlow: String, tname: String, smap: Val, tpset: Val, effset: Val) -> bool {
    if ps.is_none() {
        true
    } else if (!pairp(ps)) {
        xae_raise(concat("Trait error: malformed parameter list of method ", mlow, " in trait ", tname))
    } else {
        let p = head(ps);
        if ((!pairp(p)) ||
            (!(xae_proper_list_len_loop(p, 0) == 2)) ||
            (!symbolp(head(p))) ||
            head(p).is_none()) {
            xae_raise(concat("Trait error: method ", mlow, " of trait ", tname, " requires typed parameters ((x a) ...)"))
        } else {
            xae_validate_and_expand_ret_type(head(tail(p)), smap, tpset, effset);
            xae_t18b_chk_method_params(tail(ps), mlow, tname, smap, tpset, effset)
        }
    }
}

/// Parses one method signature or default method of an effect-parameterized trait.
// local
fn xae_t18b_parse_trait_method(item: Val, tname: String, tps: Val, tpset: Val, effset: Val, amap: Val, seen: Val, smap: Val) -> Val {
    let is_def = (if pairp(item) { xae_impl_def_head_p(head(item)) } else { None });
    let msig = (if al_truthy(&(is_def)) { tail(item) } else { item });
    let n = (if pairp(msig) { xae_proper_list_len_loop(msig, 0) } else { -1 });
    if ((!pairp(msig)) || (!symbolp(head(msig))) || head(msig).is_none()) {
        xae_raise(concat("Trait error: malformed method signature in trait ", tname))
    } else {
        let mraw = head(msig).to_string();
        let mlow = string_downcase(mraw);
        let params0 = (if (n >= 2) { head(tail(msig)) } else { None });
        let arrow = (if (n >= 3) { nth(2, msig) } else { None });
        let ret0 = (if (n >= 4) { nth(3, msig) } else { None });
        let tail_2 = (if (n >= 4) { tail(tail(tail(tail(msig)))) } else { None });
        let has_eff = (if pairp(tail_2) { xae_trait_cap_form_p(head(tail_2)) } else { None });
        let eff = (if al_truthy(&(has_eff)) { head(tail_2) } else { None });
        let rest = (if al_truthy(&(has_eff)) { tail(tail_2) } else { tail_2 });
        let owner = xae_trait_of_method(mlow, smap);
        if ((mraw.len() == 0) ||
            (!al_truthy(&(xae_qual_name_ok_p(mlow)))) ||
            al_truthy(&(xae_sym_bang_p(head(msig))))) {
            xae_raise(concat("Trait error: invalid method name ", mlow, " in trait ", tname))
        } else if (seen.contains_key(mlow) ||
            (!owner.is_none()) ||
            (!((smap.get(string_to_symbol(concat("__trait_at:", mlow)))).is_none()))) {
            xae_raise(concat("Trait error: method ", mlow, " of trait ", tname, " collides with an existing trait member"))
        } else if ((n < 4) || (!symbolp(arrow)) || (!(string_downcase(arrow.to_string()) == "->"))) {
            xae_raise(concat("Trait error: method ", mlow, " of trait ", tname, " must declare a return type"))
        } else if (xae_proper_list_len_loop(params0, 0) < 1) {
            xae_raise(concat("Trait error: method ", mlow, " of trait ", tname, " requires at least 1 parameter"))
        } else if al_truthy(&(xae_params_bind_result_p(params0))) {
            xae_raise(concat("Trait error: method ", mlow, " of trait ", tname, " may not name a parameter result"))
        } else {
            let _rn = xae_chk_reserved_name(string_to_symbol(mlow));
            let _ef = xae_t18b_chk_method_eff(eff, effset, mlow, tname);
            let params = xae_t15_expand_params_assoc(params0, amap, tps, None);
            let ret = xae_t15_expand_bare_assoc(ret0, amap, tps);
            let _uq = xae_trait_chk_unique(params, ret, mlow, tname);
            let _pc = xae_t18b_chk_method_params(params, mlow, tname, smap, tpset, effset);
            let _rc = xae_validate_and_expand_ret_type(
                head(xae_split_ret_refinement(ret, smap, tpset)),
                smap,
                tpset,
                effset
            );
            let _mn = xae_t15_chk_method_mentions_all(tps, params, ret, mlow, tname, smap);
            let self_ = {
                let si = xae_trait_self_idx(params, head(tps), 0);
                if (si < 0) {
                    0
                } else {
                    si
                }
            };
            let ar = xae_proper_list_len_loop(params, 0);
            if al_truthy(&(is_def)) {
                let (ctrs, body) = xae_trait_split_ctrs(rest, None);
                if (!pairp(body)) {
                    xae_raise(concat("Trait error: default method ", mlow, " of trait ", tname, " has no body"))
                } else {
                    let _bv = xae_validate_exprs_types(body, smap, tpset, effset);
                    vec![
                        mlow,
                        params,
                        ret,
                        eff,
                        self_,
                        ar,
                        ctrs,
                        vec![(if al_truthy(&(has_eff)) { vec![eff] } else { None }), body]
                    ]
                }
            } else {
                xae_trait_chk_contracts(rest, mlow, tname);
                vec![mlow, params, ret, eff, self_, ar, rest]
            }
        }
    }
}

/// Parses all methods of an effect-parameterized trait in declaration order.
// local
fn xae_t18b_parse_trait_methods(ms: Val, tname: String, tps: Val, tpset: Val, effset: Val, amap: Val, seen: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(ms)) {
        reverse(acc)
    } else {
        let rec = xae_t18b_parse_trait_method(head(ms), tname, tps, tpset, effset, amap, seen, smap);
        xae_t18b_parse_trait_methods(tail(ms), tname, tps, tpset, effset, amap, map_put(seen, al_at(rec, 0), true), smap, cons(rec, acc))
    }
}

/// True when any method in `ms` mentions effect parameter `ep` in its params, return type, or effect clause.
// local
fn xae_t18b_ms_use_ep_p(ms: Val, ep: String) -> bool {
    if (!pairp(ms)) {
        None
    } else if al_truthy(&({
        let m = head(ms);
        al_or(
            xae_t12_mentions_p(al_at(m, 3), ep),
            || al_or(xae_t12_mentions_p(al_at(m, 2), ep), || xae_t12_mentions_p(al_at(m, 1), ep))
        )
    })) {
        true
    } else {
        xae_t18b_ms_use_ep_p(tail(ms), ep)
    }
}

/// True when any supertrait effect argument list in `seffs` mentions effect parameter `ep`.
// local
fn xae_t18b_seffs_use_ep_p(seffs: Val, ep: String) -> bool {
    if (!pairp(seffs)) {
        None
    } else if al_truthy(&(xae_t12_mentions_p(tail(head(seffs)), ep))) {
        true
    } else {
        xae_t18b_seffs_use_ep_p(tail(seffs), ep)
    }
}

/// Rejects any declared trait effect parameter not mentioned by any method or supertrait effect argument.
// local
fn xae_t18b_chk_eparams_used(eps: Val, ms: Val, seffs: Val, tname: String) -> bool {
    if (!pairp(eps)) {
        true
    } else if (al_truthy(&(xae_t18b_ms_use_ep_p(ms, head(eps)))) ||
        al_truthy(&(xae_t18b_seffs_use_ep_p(seffs, head(eps))))) {
        xae_t18b_chk_eparams_used(tail(eps), ms, seffs, tname)
    } else {
        xae_raise(concat("Trait error: effect parameter ", head(eps), " of trait ", tname, " is not used by any method"))
    }
}

/// Polarity walk for trait effect-parameter variance, supporting `fn`, `dyn`, `record`, containers, and user types.
// local
fn xae_t18b_evar_walk(ty: Val, pol: i64, effps: Val, smap: Val, acc: Val) -> Val {
    if al_truthy(&(xae_sym_bang_p(ty))) {
        xae_evar_mark(ty, pol, effps, acc)
    } else if (!pairp(ty)) {
        acc
    } else if (!al_truthy(&(xae_case_proper_p(ty)))) {
        acc
    } else if al_truthy(&(xae_t18b_eff_arg_p(ty))) {
        xae_t18b_evar_walk_list(ty, pol, effps, smap, acc)
    } else if (!(symbolp(head(ty)) && (!head(ty).is_none()))) {
        xae_t18b_evar_walk_list(ty, 3, effps, smap, acc)
    } else {
        let h = xae_unbang_type_str(head(ty));
        let as_ = tail(ty);
        if ((h == "fn") || (h == "function")) {
            let a1 = xae_t18b_evar_walk_list((if (pairp(as_) && pairp(head(as_))) { head(as_) } else { None }), xae_evar_flip(pol), effps, smap, acc);
            let a2 = if (pairp(as_) && pairp(tail(as_))) {
                xae_t18b_evar_walk(head(tail(as_)), pol, effps, smap, a1)
            } else {
                a1
            };
            if (pairp(as_) && pairp(tail(as_)) && pairp(tail(tail(as_)))) {
                xae_t18b_evar_walk(nth(2, as_), pol, effps, smap, a2)
            } else {
                a2
            }
        } else if (h == "dyn") {
            xae_t18b_evar_walk_dyn(as_, pol, effps, smap, acc)
        } else if (h == "record") {
            xae_t18b_evar_walk_rec(as_, pol, effps, smap, acc)
        } else if ((h == "vec") || (h == "map")) {
            xae_t18b_evar_walk_list(as_, 3, effps, smap, acc)
        } else if al_truthy(&(xae_builtin_type_ctor_p(h))) {
            xae_t18b_evar_walk_list(as_, pol, effps, smap, acc)
        } else {
            xae_t18b_evar_walk_uargs(as_, smap.get(xae_evar_key(h)), pol, effps, smap, acc)
        }
    }
}

/// Walks a list of type expressions at one polarity.
// local
fn xae_t18b_evar_walk_list(ts: Val, pol: i64, effps: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(ts)) {
        acc
    } else {
        xae_t18b_evar_walk_list(tail(ts), pol, effps, smap, xae_t18b_evar_walk(head(ts), pol, effps, smap, acc))
    }
}

/// Walks user-type arguments using recorded variance list `vl`.
// local
fn xae_t18b_evar_walk_uargs(as_: Val, vl: Val, pol: i64, effps: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(as_)) {
        acc
    } else {
        let p = if (al_truthy(&(xae_t18b_eff_arg_p(head(as_)))) && pairp(vl) && al_eq(head(vl), sym("co"))) {
            pol
        } else {
            3
        };
        xae_t18b_evar_walk_uargs(tail(as_), (if pairp(vl) { tail(vl) } else { None }), pol, effps, smap, xae_t18b_evar_walk(head(as_), p, effps, smap, acc))
    }
}

/// Walks `(record (:k T) ...)` field types at polarity `pol`.
// local
fn xae_t18b_evar_walk_rec(as_: Val, pol: i64, effps: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(as_)) {
        acc
    } else {
        let f = head(as_);
        let ft = (if (pairp(f) && (xae_proper_list_len_loop(f, 0) == 2)) { head(tail(f)) } else { (if (pairp(f) && (xae_proper_list_len_loop(f, 0) == 3)) { nth(2, f) } else { None }) });
        xae_t18b_evar_walk_rec(tail(as_), pol, effps, smap, (if ft.is_none() { acc } else { xae_t18b_evar_walk(ft, pol, effps, smap, acc) }))
    }
}

/// Walks `(dyn (Tr E ... (= (A) T) ...))` using `Tr`'s own effect variances and invariant associated types.
// local
fn xae_t18b_evar_walk_dyn(as_: Val, pol: i64, effps: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(as_)) {
        acc
    } else {
        let sp = xae_t18b_try_parse_dyn_spec(head(as_));
        if sp.is_none() {
            acc
        } else {
            let vars = xae_t18b_trait_vars(al_at(sp, 0), smap);
            let a1 = xae_t18b_evar_walk_seff_args(al_at(sp, 1), vars, pol, effps, smap, acc);
            xae_t18b_evar_walk_assoc_binds(al_at(sp, 2), effps, smap, a1)
        }
    }
}

/// Walks effect arguments against a trait's variance list (`'co`, `'contra`, `'inv`).
// local
fn xae_t18b_evar_walk_seff_args(es: Val, vars: Val, pol: i64, effps: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(es)) {
        acc
    } else {
        let v = (if pairp(vars) { head(vars) } else { sym("inv") });
        let p = (if al_eq(v, sym("co")) { pol } else { (if al_eq(v, sym("contra")) { xae_evar_flip(pol) } else { 3 }) });
        xae_t18b_evar_walk_seff_args(tail(es), (if pairp(vars) { tail(vars) } else { None }), pol, effps, smap, xae_t18b_evar_walk(head(es), p, effps, smap, acc))
    }
}

/// Walks bound associated types in a `dyn` spec at invariant polarity `3`.
// local
fn xae_t18b_evar_walk_assoc_binds(abinds: Val, effps: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(abinds)) {
        acc
    } else {
        xae_t18b_evar_walk_assoc_binds(tail(abinds), effps, smap, xae_t18b_evar_walk(tail(head(abinds)), 3, effps, smap, acc))
    }
}

/// Walks all methods of a trait to accumulate per-effect-parameter polarities.
// local
fn xae_t18b_evar_walk_methods(ms: Val, effps: Val, tpset: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(ms)) {
        acc
    } else {
        let m = head(ms);
        let ptys = xae_evar_expand(xae_t15_param_tys(al_at(m, 1), None), smap, tpset, None);
        let rty = xae_expand_type(al_at(m, 2), smap, tpset, HashMap::new(), HashMap::new());
        let __th_1 = acc;
        let __th_2 = xae_t18b_evar_walk_list(ptys, 2, effps, smap, __th_1);
        let __th_3 = xae_t18b_evar_walk(rty, 1, effps, smap, __th_2);
        let __th_4 = xae_t18b_evar_walk(al_at(m, 3), 1, effps, smap, __th_3);
        xae_t18b_evar_walk_methods(tail(ms), effps, tpset, smap, __th_4)
    }
}

/// Propagates supertrait effect variances onto a subtrait's effect parameters.
// local
fn xae_t18b_evar_walk_supers(seffs: Val, effps: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(seffs)) {
        acc
    } else {
        let se = head(seffs);
        let svars = xae_t18b_trait_vars(head(se), smap);
        xae_t18b_evar_walk_supers(tail(seffs), effps, smap, xae_t18b_evar_walk_seff_args(tail(se), svars, 1, effps, smap, acc))
    }
}

/// Converts recorded polarities (1 -> `'co`, 2 -> `'contra`, 3 -> `'inv`) into a variance list matching `eps`.
// local
fn xae_t18b_pols_to_vars(eps: Val, pols: Val, acc: Val) -> Val {
    if (!pairp(eps)) {
        reverse(acc)
    } else {
        let p = al_map_get_or(pols, head(eps), 0);
        xae_t18b_pols_to_vars(tail(eps), pols, cons((if (p == 2) { sym("contra") } else { (if (p == 3) { sym("inv") } else { sym("co") }) }), acc))
    }
}

/// Computes the variance list (`'co`, `'contra`, `'inv`) for each effect parameter of a trait.
// local
fn xae_t18b_compute_trait_vars(eps: Val, ms: Val, seffs: Val, tpset: Val, smap: Val) -> Val {
    let effps = xae_tparam_set(eps, HashMap::new());
    let p1 = xae_t18b_evar_walk_methods(ms, effps, tpset, smap, HashMap::new());
    let p2 = xae_t18b_evar_walk_supers(seffs, effps, smap, p1);
    xae_t18b_pols_to_vars(eps, p2, None)
}

/// Evaluates an effect-parameterized `(trait (Name tp ... !e ...) [:super ...] ...)` declaration.
pub fn xae_t18b_eval_trait(args: Val, genv: Val) -> Val {
    let smap = xae_genv_structs(genv);
    let (tname, tps, eps) = xae_t18b_parse_trait_hdr(head(args), smap);
    let tpset = xae_tparam_set(tps, HashMap::new());
    let effset = xae_tparam_set(eps, HashMap::new());
    let body = tail(args);
    let has_sup = (if pairp(body) { xae_super_kw_p(head(body)) } else { None });
    let sup_es = if al_truthy(&(has_sup)) {
        if (!pairp(tail(body))) {
            xae_raise(concat("Trait error: :super of trait ", tname, " names no supertrait"))
        } else {
            {
                let es = xae_super_spec_entries(head(tail(body)));
                if es.is_none() {
                    xae_raise(concat("Trait error: malformed :super clause in trait ", tname))
                } else {
                    es
                }
            }
        }
    } else {
        None
    };
    let raw_items = (if al_truthy(&(has_sup)) { tail(tail(body)) } else { body });
    let (sups, smaps, seffs) = xae_t18b_parse_supers(sup_es, tname, tps, effset, smap, HashMap::new(), None, None, None);
    let (aes, mitems) = xae_t15_split_trait_items(raw_items, None, None);
    if (mitems.is_none() && sups.is_none() && aes.is_none()) {
        xae_raise(concat("Trait error: trait ", tname, " declares no methods"))
    } else {
        let assocs = xae_t15_parse_assocs(aes, tname, tps, tpset, smap, HashMap::new(), None);
        let smap1 = xae_t15_reg_assocs(assocs, tname, xae_proper_list_len_loop(tps, 0), smap);
        let amap = xae_t15_assoc_map(assocs, HashMap::new());
        let ms = xae_t18b_parse_trait_methods(mitems, tname, tps, tpset, effset, amap, HashMap::new(), smap1, None);
        let _eu = xae_t18b_chk_eparams_used(eps, ms, seffs, tname);
        let _mm = xae_trait_chk_method_mods(ms, tname);
        let _fr = xae_trait_chk_free(ms, tname, genv);
        let vars = xae_t18b_compute_trait_vars(eps, ms, seffs, tpset, smap1);
        let trec = vec![tname, head(tps), ms, sups, tps, assocs, smaps];
        let smap2 = map_put(map_put(map_put(smap1, sym("__xat_any_trait"), true), xae_trait_key(tname), trec), string_to_symbol(concat("__trait_eff:", tname)), vec![eps, vars, seffs]);
        let g1 = xae_genv_with_structs(genv, smap2);
        let g2 = xae_trait_register_methods(ms, tname, g1);
        let _dc = if tail(tps).is_none() {
            xae_trait_chk_defaults(ms, tname, head(tps), sups, xae_genv_structs(g2))
        } else {
            true
        };
        (string_to_symbol(tname), g2)
    }
}

/// Rejects shorthand `(a Tr ...)` constraints on an effect-parameterized trait in a `def` or `impl` header.
pub fn xae_t18b_chk_hdr_shorthand(hdr: Val, ctx: String, smap: Val) -> bool {
    if (!pairp(hdr)) {
        true
    } else {
        let ps = (if (symbolp(head(hdr)) && (!head(hdr).is_none())) { tail(hdr) } else { hdr });
        xae_t18b_chk_shorthand_list(ps, ctx, smap)
    }
}

/// Walks raw header items before `:where`, rejecting `(a Tr)` when `Tr` declares effect parameters.
// local
fn xae_t18b_chk_shorthand_list(ps: Val, ctx: String, smap: Val) -> bool {
    if (!pairp(ps)) {
        true
    } else {
        let p = head(ps);
        if (symbolp(p) && (!p.is_none()) && (string_downcase(p.to_string()) == ":where")) {
            true
        } else if (pairp(p) && symbolp(head(p)) && (!head(p).is_none()) && pairp(tail(p))) {
            xae_t18b_chk_shorthand_traits(tail(p), string_downcase(head(p).to_string()), ctx, smap);
            xae_t18b_chk_shorthand_list(tail(ps), ctx, smap)
        } else {
            xae_t18b_chk_shorthand_list(tail(ps), ctx, smap)
        }
    }
}

/// Rejects any trait in `trs` that declares effect parameters with the Section 3.2 rule 10 diagnostic.
// local
fn xae_t18b_chk_shorthand_traits(trs: Val, tp: String, ctx: String, smap: Val) -> bool {
    if (!pairp(trs)) {
        true
    } else {
        let tr = head(trs);
        if (symbolp(tr) &&
            (!tr.is_none()) &&
            pairp(xae_t18b_trait_eps(string_downcase(tr.to_string()), smap))) {
            let tn = string_downcase(tr.to_string());
            xae_raise(concat("Type error: constraint (", tp, " ", tn, ") in ", ctx, " must give the effect arguments of trait ", tn, "; write :where (", tn, " ", tp, " !e)"))
        } else {
            xae_t18b_chk_shorthand_traits(tail(trs), tp, ctx, smap)
        }
    }
}

/// Validates `:where` constraints of a `def` or parameterized `impl` header, accepting trailing effect arguments.
pub fn xae_t18b_validate_where_cons(wcons: Val, ctx: String, tpset: Val, effset: Val, smap: Val) -> bool {
    if (!pairp(wcons)) {
        true
    } else {
        let c = head(wcons);
        if al_eq(al_at(c, 0), sym("trait")) {
            let tr = al_at(c, 1);
            let trec = xae_lookup_trait(tr, smap);
            if trec.is_none() {
                xae_raise(concat("Type error: unknown trait ", tr, " in :where of ", ctx))
            } else {
                let (targs, eargs, bad) = xae_t18b_split_eff_args(al_at(c, 2));
                let want_t = xae_proper_list_len_loop(xae_t15_trec_tps(trec), 0);
                let got_t = xae_proper_list_len_loop(targs, 0);
                let want_e = xae_proper_list_len_loop(xae_t18b_trait_eps(tr, smap), 0);
                let got_e = xae_proper_list_len_loop(eargs, 0);
                if al_truthy(&(bad)) {
                    xae_raise(concat("Type error: malformed :where constraint for trait ", tr, " in ", ctx))
                } else if (!(got_t == want_t)) {
                    xae_raise(concat("Type error: trait ", tr, " expects ", want_t.to_string(), " type arguments, got ", got_t.to_string()))
                } else if (got_e > want_e) {
                    xae_raise(concat("Type error: trait ", tr, " expects at most ", want_e.to_string(), " effect arguments, got ", got_e.to_string()))
                } else {
                    xae_t18b_chk_eff_arg_list(eargs, effset, ctx);
                    xae_t18b_validate_where_cons(tail(wcons), ctx, tpset, effset, smap)
                }
            }
        } else {
            let anm = al_at(c, 1);
            let arec = xae_t15_lookup_assoc(anm, smap);
            if arec.is_none() {
                xae_raise(concat("Type error: unknown associated type ", anm, " in :where of ", ctx))
            } else {
                xae_t18b_validate_where_cons(tail(wcons), ctx, tpset, effset, smap)
            }
        }
    }
}

/// True when an `(impl ...)` form involves Wave-T18B effect traits, impl effect args, impl effect params, or `:where`.
pub fn xae_t18b_impl_needs_p(args: Val, smap: Val) -> bool {
    if (!(pairp(args) && al_truthy(&(xae_case_proper_p(args))))) {
        None
    } else {
        let isp = if al_truthy(&(xae_t15_impl_par_form_p(args))) {
            (!(al_truthy(&(xae_impl_plain_hdr_p(head(args), smap)))))
        } else {
            None
        };
        let hdr = (if al_truthy(&(isp)) { head(tail(args)) } else { head(args) });
        let tname = if (pairp(hdr) && symbolp(head(hdr)) && (!head(hdr).is_none())) {
            string_downcase(head(hdr).to_string())
        } else {
            ""
        };
        if ((!(tname == "")) && (!((xae_t18b_trait_eff_rec(tname, smap)).is_none()))) {
            true
        } else {
            al_or(
                (if pairp(hdr) { xae_t18b_list_has_eff_arg_p(tail(hdr)) } else { None }),
                || if al_truthy(&(isp)) {
                    (if pairp(head(args)) { xae_t18b_par_hdr_has_t18b_p(head(args)) } else { None })
                } else {
                    None
                }
            )
        }
    }
}

/// True when `xs` contains any effect argument shape.
// local
fn xae_t18b_list_has_eff_arg_p(xs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xae_t18b_eff_arg_p(head(xs)))) {
        true
    } else {
        xae_t18b_list_has_eff_arg_p(tail(xs))
    }
}

/// True when a parameterized impl parameter list declares an `!e` effect parameter or a `:where` tail.
// local
fn xae_t18b_par_hdr_has_t18b_p(ps: Val) -> bool {
    if (!pairp(ps)) {
        None
    } else if al_truthy(&(xae_sym_bang_p(head(ps)))) {
        true
    } else if (symbolp(head(ps)) &&
        (!head(ps).is_none()) &&
        (string_downcase(head(ps).to_string()) == ":where")) {
        true
    } else {
        xae_t18b_par_hdr_has_t18b_p(tail(ps))
    }
}

/// Builds an effect substitution map `ep_i -> norm(earg_i)`.
// local
fn xae_t18b_build_esub(eps: Val, eargs: Val, acc: Val) -> Val {
    if ((!pairp(eps)) || (!pairp(eargs))) {
        acc
    } else {
        xae_t18b_build_esub(tail(eps), tail(eargs), map_put(acc, head(eps), xae_t18b_norm_eff(head(eargs), HashMap::new())))
    }
}

/// Normalizes every effect argument in `eargs` into a list of sorted capability-name lists.
// local
fn xae_t18b_norm_eff_list(eargs: Val, acc: Val) -> Val {
    if (!pairp(eargs)) {
        reverse(acc)
    } else {
        xae_t18b_norm_eff_list(tail(eargs), cons(xae_t18b_norm_eff(head(eargs), HashMap::new()), acc))
    }
}

/// Substitutes effect variables in `esub` inside `fn`, `dyn`, and user-type effect slots of surface type `texpr`.
// local
fn xae_t18b_subst_eff_type(texpr: Val, esub: Val) -> Val {
    if (esub.len() == 0) {
        texpr
    } else if al_truthy(&(xae_sym_bang_p(texpr))) {
        let low = string_downcase(texpr.to_string());
        if esub.contains_key(low) {
            xae_t18b_nf_to_sexp(esub.get(low))
        } else {
            texpr
        }
    } else if (!pairp(texpr)) {
        texpr
    } else if (!al_truthy(&(xae_case_proper_p(texpr)))) {
        texpr
    } else if al_truthy(&(xae_t18b_eff_arg_p(texpr))) {
        xae_t18b_nf_to_sexp(xae_t18b_norm_eff(texpr, esub))
    } else if (symbolp(head(texpr)) && (!head(texpr).is_none())) {
        let hs = string_downcase(head(texpr).to_string());
        let as_ = tail(texpr);
        if (((hs == "fn") || (hs == "function")) && pairp(as_) && pairp(tail(as_))) {
            let nps = xae_t18b_subst_eff_type_list(head(as_), esub, None);
            let nr = xae_t18b_subst_eff_type(head(tail(as_)), esub);
            if pairp(tail(tail(as_))) {
                let nf = xae_t18b_norm_eff(nth(2, as_), esub);
                if nf.is_none() {
                    vec![head(texpr), nps, nr]
                } else {
                    vec![head(texpr), nps, nr, xae_t18b_nf_to_sexp(nf)]
                }
            } else {
                vec![head(texpr), nps, nr]
            }
        } else if (hs == "dyn") {
            cons(head(texpr), xae_t18b_subst_eff_type_list(as_, esub, None))
        } else {
            cons(head(texpr), xae_t18b_subst_eff_type_list(as_, esub, None))
        }
    } else {
        xae_t18b_subst_eff_type_list(texpr, esub, None)
    }
}

/// Maps `xae-t18b-subst-eff-type` across a list.
// local
fn xae_t18b_subst_eff_type_list(xs: Val, esub: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        xae_t18b_subst_eff_type_list(tail(xs), esub, cons(xae_t18b_subst_eff_type(head(xs), esub), acc))
    }
}

/// Checks that every effect variable in `eps` appears in the effect position of at least one `:where` trait constraint.
// local
fn xae_t18b_chk_impl_det(eps: Val, wcons: Val, tname: String) -> bool {
    if (!pairp(eps)) {
        true
    } else if al_truthy(&(xae_t18b_wcons_det_ep_p(wcons, head(eps)))) {
        xae_t18b_chk_impl_det(tail(eps), wcons, tname)
    } else {
        xae_raise(concat("Impl error: effect parameter ", head(eps), " of impl of trait ", tname, " is not determined by a :where constraint"))
    }
}

/// True when `ep` occurs in the trailing effect arguments of some `:where` trait constraint in `wcons`.
// local
fn xae_t18b_wcons_det_ep_p(wcons: Val, ep: String) -> bool {
    if (!pairp(wcons)) {
        None
    } else {
        let c = head(wcons);
        if al_eq(al_at(c, 0), sym("trait")) {
            let (_ta, ea, _b) = xae_t18b_split_eff_args(al_at(c, 2));
            if al_truthy(&(xae_t12_mentions_p(ea, ep))) {
                true
            } else {
                xae_t18b_wcons_det_ep_p(tail(wcons), ep)
            }
        } else {
            xae_t18b_wcons_det_ep_p(tail(wcons), ep)
        }
    }
}

/// Compiles and installs each `(def m ...)` of a Wave-T18B impl, enforcing normalized effect agreement under `esub`.
// local
fn xae_t18b_install_impl_defs(dfs: Val, trec: Val, tname: String, key: String, tpset: Val, effset: Val, esub: Val, abinds: Val, genv: Val, tbl: Val) -> Val {
    if (!pairp(dfs)) {
        (tbl, genv)
    } else {
        let d = head(dfs);
        if (!(pairp(d) &&
            al_truthy(&(xae_case_proper_p(d))) &&
            al_truthy(&(xae_impl_def_head_p(head(d)))) &&
            pairp(tail(d)) &&
            symbolp(head(tail(d))) &&
            (!head(tail(d)).is_none()))) {
            xae_raise(concat("Impl error: malformed method definition in impl of trait ", tname))
        } else {
            let mlow = string_downcase(head(tail(d)).to_string());
            let rec = xae_trait_method_rec(al_at(trec, 2), mlow);
            if rec.is_none() {
                xae_raise(concat("Impl error: trait ", tname, " has no method ", mlow))
            } else if tbl.contains_key(string_to_symbol(al_at(rec, 0))) {
                xae_raise(concat("Impl error: duplicate method ", al_at(rec, 0), " in impl of trait ", tname, " for ", key))
            } else {
                let mnm = al_at(rec, 0);
                let params_raw = nth(2, d);
                let _ar = xae_impl_chk_arity(params_raw, rec, mnm, tname, key);
                let after = tail(tail(tail(d)));
                let has_ret = xae_return_arrow_p(after);
                let rawret = (if al_truthy(&(has_ret)) { xae_return_type_with_body(after, "impl") } else { None });
                let after1 = (if al_truthy(&(has_ret)) { tail(tail(after)) } else { after });
                let impl_eff = xae_defun_cap_spec(after1);
                let rem = xae_split_defun_cap(after1, effset);
                let exp_nf = xae_t18b_norm_eff(al_at(rec, 3), esub);
                let got_nf = xae_t18b_norm_eff(impl_eff, HashMap::new());
                let _ec = if (exp_nf == got_nf) {
                    true
                } else {
                    xae_raise(concat("Impl error: method ", mnm, " of trait ", tname, " for ", key, " declares effects that differ from the trait"))
                };
                let cinfo = xae_split_contracts_loop(rem, None, None, None);
                let body = al_at(cinfo, 3);
                let smap = xae_genv_structs(genv);
                let pinfo = xae_parse_params_with_reqs(params_raw, "impl", smap, tpset, effset);
                let _rv = if (al_at(pinfo, 2) >= 0) {
                    xae_raise(concat("Impl error: method ", mnm, " of trait ", tname, " cannot take &rest parameters"))
                } else {
                    true
                };
                let _rtv = if al_truthy(&(has_ret)) {
                    xae_validate_and_expand_ret_type(
                        head(xae_split_ret_refinement(rawret, smap, tpset)),
                        smap,
                        tpset,
                        effset
                    )
                } else {
                    true
                };
                let _bv = xae_validate_exprs_types(body, smap, tpset, effset);
                let binds = xae_trait_ctr_binds(al_at(rec, 1), params_raw, None);
                let tctrs = (if (rec.len() >= 7) { al_at(rec, 6) } else { None });
                let treqs = xae_trait_ctr_preds(tctrs, "requires", binds, None);
                let tens = xae_trait_ctr_preds(tctrs, "ensures", binds, None);
                let preqs = append(al_at(pinfo, 1), append(treqs, al_at(cinfo, 0)));
                let pens = append(tens, al_at(cinfo, 1));
                let clenv = if ((tpset.len() > 0) || (effset.len() > 0)) {
                    vec![cons(sym("__xa_tscope"), cons(tpset, effset))]
                } else {
                    None
                };
                let clo = xae_make_clo_tr(
                    al_at(pinfo, 0),
                    body,
                    clenv,
                    genv,
                    concat(tname, ":", key, ":", mnm),
                    preqs,
                    pens,
                    al_at(cinfo, 2),
                    xae_opt_pts(xae_params_ptypes(params_raw, tpset, smap)),
                    if al_truthy(&(has_ret)) {
                        xae_ret_marker(head(xae_split_ret_refinement(rawret, smap, tpset)), tpset, smap)
                    } else {
                        None
                    },
                    -1
                );
                let ng = xae_env_define_global(
                    string_to_symbol(xae_xat_impl_name(tname, key, mnm)),
                    clo,
                    xae_env_define_global(xae_impl_fn_sym(tname, key, mnm), clo, genv)
                );
                xae_t18b_install_impl_defs(tail(dfs), trec, tname, key, tpset, effset, esub, abinds, ng, map_put(tbl, string_to_symbol(mnm), true))
            }
        }
    }
}

/// Installs omitted default methods on a Wave-T18B impl after substituting type targets, assocs, and effects.
// local
fn xae_t18b_fill_defaults(ms: Val, tname: String, key: String, submap: Val, esub: Val, tpset: Val, effset: Val, genv: Val, tbl: Val) -> Val {
    if (!pairp(ms)) {
        (tbl, genv)
    } else {
        let rec = head(ms);
        let mnm = al_at(rec, 0);
        if ((!tbl.get(string_to_symbol(mnm)).is_none()) || (rec.len() < 8) || (!(vecp(al_at(rec, 7))))) {
            xae_t18b_fill_defaults(tail(ms), tname, key, submap, esub, tpset, effset, genv, tbl)
        } else {
            let dvec = al_at(rec, 7);
            let params_raw = xae_t18b_subst_eff_type(xae_t15_subst_many(al_at(rec, 1), submap), esub);
            let ret_raw = xae_t18b_subst_eff_type(xae_t15_subst_many(al_at(rec, 2), submap), esub);
            let smap = xae_genv_structs(genv);
            let pinfo = xae_parse_params_with_reqs(params_raw, "impl", smap, tpset, effset);
            let clo = xae_make_clo_tr(
                al_at(pinfo, 0),
                al_at(dvec, 1),
                None,
                genv,
                concat(tname, ":", key, ":", mnm),
                al_at(pinfo, 1),
                None,
                None,
                xae_opt_pts(xae_params_ptypes(params_raw, tpset, smap)),
                xae_ret_marker(ret_raw, tpset, smap),
                -1
            );
            let ng = xae_env_define_global(
                string_to_symbol(xae_xat_impl_name(tname, key, mnm)),
                clo,
                xae_env_define_global(xae_impl_fn_sym(tname, key, mnm), clo, genv)
            );
            xae_t18b_fill_defaults(tail(ms), tname, key, submap, esub, tpset, effset, ng, map_put(tbl, string_to_symbol(mnm), true))
        }
    }
}

/// Evaluates a Wave-T18B concrete or parameterized `(impl ...)` with effect arguments and/or `:where`.
pub fn xae_t18b_eval_impl(args: Val, genv: Val) -> Val {
    let smap = xae_genv_structs(genv);
    let isp = if al_truthy(&(xae_t15_impl_par_form_p(args))) {
        (!(al_truthy(&(xae_impl_plain_hdr_p(head(args), smap)))))
    } else {
        None
    };
    let hdr = (if al_truthy(&(isp)) { head(tail(args)) } else { head(args) });
    let items = (if al_truthy(&(isp)) { tail(tail(args)) } else { tail(args) });
    if (!(pairp(hdr) &&
        al_truthy(&(xae_case_proper_p(hdr))) &&
        symbolp(head(hdr)) &&
        (!head(hdr).is_none()))) {
        xae_raise("Impl error: expected (impl (Trait Type ...) ...)")
    } else {
        let tname = string_downcase(head(hdr).to_string());
        let trec = xae_lookup_trait(tname, smap);
        if trec.is_none() {
            xae_raise(concat("Impl error: unknown trait ", tname))
        } else {
            let (targets, eargs, bad) = xae_t18b_split_eff_args(tail(hdr));
            let tps = xae_t15_trec_tps(trec);
            let eps = xae_t18b_trait_eps(tname, smap);
            let want_t = xae_proper_list_len_loop(tps, 0);
            let got_t = xae_proper_list_len_loop(targets, 0);
            let want_e = xae_proper_list_len_loop(eps, 0);
            let got_e = xae_proper_list_len_loop(eargs, 0);
            if al_truthy(&(bad)) {
                xae_raise(concat("Impl error: malformed impl header for trait ", tname))
            } else if (!(want_t == got_t)) {
                xae_raise(concat("Type error: trait ", tname, " expects ", want_t.to_string(), " type arguments, got ", got_t.to_string()))
            } else if (got_e > want_e) {
                xae_raise(concat("Impl error: trait ", tname, " expects at most ", want_e.to_string(), " effect arguments, got ", got_e.to_string()))
            } else if al_truthy(&(isp)) {
                xae_t18b_eval_impl_par(head(args), targets, xae_t18b_pad_effs(eargs, want_e), items, trec, tname, eps, smap, genv)
            } else {
                xae_t18b_eval_impl_conc(targets, xae_t18b_pad_effs(eargs, want_e), items, trec, tname, eps, smap, genv)
            }
        }
    }
}

/// Checks concrete impl effect arguments for forbidden effect variables before normalizing.
// local
fn xae_t18b_chk_conc_effs(eargs: Val, tname: String, key: String) -> bool {
    if (!pairp(eargs)) {
        true
    } else {
        let fv = xae_t18b_first_eff_var(head(eargs));
        if (!fv.is_none()) {
            xae_raise(concat("Impl error: concrete impl of trait ", tname, " for ", key, " cannot use effect variable ", fv))
        } else {
            xae_t18b_chk_conc_effs(tail(eargs), tname, key)
        }
    }
}

/// Evaluates a concrete Wave-T18B impl `(impl (Trait T1 ... [E1 ...]) ...)`.
// local
fn xae_t18b_eval_impl_conc(targets: Val, eargs: Val, items: Val, trec: Val, tname: String, eps: Val, smap: Val, genv: Val) -> Val {
    let tys = xae_t15_chk_conc_targets(targets, tname, smap, None);
    let key = xae_t15_tuple_key(tys);
    let _ce = xae_t18b_chk_conc_effs(eargs, tname, key);
    let pats = xae_t15_conc_pats(tys, None);
    let _ov = xae_t15_chk_overlap(pats, key, tname, smap);
    let _dp = if (xae_lookup_impl(tname, key, smap)).is_none() {
        true
    } else {
        xae_raise(concat("Impl error: duplicate impl of trait ", tname, " for ", key))
    };
    let esub = xae_t18b_build_esub(eps, eargs, HashMap::new());
    let neffs = xae_t18b_norm_eff_list(eargs, None);
    let (abs_2, dfs) = xae_t15_split_trait_items(items, None, None);
    let abinds = xae_t15_parse_impl_assocs(abs_2, trec, tname, key, HashMap::new(), smap, HashMap::new());
    let submap = xae_t15_build_submap(xae_t15_trec_tps(trec), targets, abinds, HashMap::new());
    let (tbl1, g1) = xae_t18b_install_impl_defs(dfs, trec, tname, key, HashMap::new(), HashMap::new(), esub, abinds, genv, HashMap::new());
    let (tbl2, g2) = xae_t18b_fill_defaults(al_at(trec, 2), tname, key, submap, esub, HashMap::new(), HashMap::new(), g1, tbl1);
    let _cm = xae_impl_chk_complete(al_at(trec, 2), tbl2, tname, key);
    let sm0 = xae_genv_structs(g2);
    let old_ps = al_map_get_or(sm0, string_to_symbol(concat("__impl_pats:", tname)), None);
    let ent = vec![key, pats, None, abinds, targets];
    let pend = vec![tname, key, targets, HashMap::new(), None, abinds, trec];
    let sm1 = map_put(map_put(map_put(map_put(map_put(sm0, xae_impl_key(tname, key), tbl2), string_to_symbol(concat("__impl_pats:", tname)), cons(ent, old_ps)), string_to_symbol(concat("__impl_at:", tname, ":", key)), abinds), string_to_symbol(concat("__impl_eff:", tname, ":", key)), vec![sym("conc"), neffs]), sym("__xat_t15_pending"), cons(pend, al_map_get_or(sm0, sym("__xat_t15_pending"), None)));
    (string_to_symbol(concat(tname, ":", key)), xae_genv_with_structs(g2, sm1))
}

/// Evaluates a parameterized Wave-T18B impl `(impl (iparam ... [:where ...]) (Trait P ... [E ...]) ...)`.
// local
fn xae_t18b_eval_impl_par(tpdecls: Val, targets: Val, eargs: Val, items: Val, trec: Val, tname: String, trait_eps: Val, smap: Val, genv: Val) -> Val {
    let _sh = xae_t18b_chk_shorthand_list(tpdecls, concat("impl ", tname), smap);
    let (tps, eps, cns, wcons) = xae_parse_fn_tparams_loop(tpdecls, concat("impl ", tname), HashMap::new(), None, None, None);
    if tps.is_none() {
        xae_raise(concat("Impl error: parameterized impl of trait ", tname, " declares no type parameters"))
    } else {
        let tpset = xae_tparam_set(tps, HashMap::new());
        let effset = xae_tparam_set(eps, HashMap::new());
        let cns2 = xae_t15_merge_unary_wcons(wcons, tpset, cns);
        let _wc = xae_t18b_validate_where_cons(wcons, concat("impl ", tname), tpset, effset, smap);
        let _dt = xae_t18b_chk_impl_det(eps, wcons, tname);
        let _ea = xae_t18b_chk_eff_arg_list(eargs, effset, concat("impl ", tname));
        let (pats, _seen) = xae_t15_parse_pat_tuple(targets, tpset, tname, smap, HashMap::new(), None, None);
        let key = xae_t15_pat_key(pats, None);
        let _ov = xae_t15_chk_overlap(pats, key, tname, smap);
        let _dp = if (xae_lookup_impl(tname, key, smap)).is_none() {
            true
        } else {
            xae_raise(concat("Impl error: duplicate impl of trait ", tname, " for ", key))
        };
        let _cv = xae_impl_par_chk_cons(cns2, tname, key, smap);
        let esub = xae_t18b_build_esub(trait_eps, eargs, HashMap::new());
        let (abs_2, dfs) = xae_t15_split_trait_items(items, None, None);
        let abinds = xae_t15_parse_impl_assocs(abs_2, trec, tname, key, tpset, smap, HashMap::new());
        let submap = xae_t15_build_submap(xae_t15_trec_tps(trec), targets, abinds, HashMap::new());
        let (tbl1, g1) = xae_t18b_install_impl_defs(dfs, trec, tname, key, tpset, effset, esub, abinds, genv, HashMap::new());
        let (tbl2, g2) = xae_t18b_fill_defaults(al_at(trec, 2), tname, key, submap, esub, tpset, effset, g1, tbl1);
        let _cm = xae_impl_chk_complete(al_at(trec, 2), tbl2, tname, key);
        let sm0 = xae_genv_structs(g2);
        let old_ps = al_map_get_or(sm0, string_to_symbol(concat("__impl_pats:", tname)), None);
        let ent = vec![key, pats, cns2, abinds, targets];
        let pend = vec![tname, key, targets, tpset, cns2, abinds, trec];
        let sm1 = map_put(map_put(map_put(map_put(map_put(sm0, xae_impl_key(tname, key), tbl2), string_to_symbol(concat("__impl_pats:", tname)), cons(ent, old_ps)), string_to_symbol(concat("__impl_at:", tname, ":", key)), abinds), string_to_symbol(concat("__impl_eff:", tname, ":", key)), vec![sym("par"), tps, eps, wcons, eargs, pats]), sym("__xat_t15_pending"), cons(pend, al_map_get_or(sm0, sym("__xat_t15_pending"), None)));
        (string_to_symbol(concat(tname, ":", key)), xae_genv_with_structs(g2, sm1))
    }
}

/// Rejects `!dyn` anywhere inside a `dyn` effect argument with the Section 4.2 diagnostic.
// local
fn xae_t18b_chk_no_dyn_eff(e: Val, tname: String) -> bool {
    if e.is_none() {
        true
    } else if symbolp(e) {
        if (string_downcase(e.to_string()) == "!dyn") {
            xae_raise(concat("Type error: !dyn is not an effect argument of (dyn ", tname, ")"))
        } else {
            true
        }
    } else if pairp(e) {
        xae_t18b_chk_no_dyn_eff(head(e), tname);
        xae_t18b_chk_no_dyn_eff(tail(e), tname)
    } else {
        true
    }
}

/// Parses `(= (Assoc) T)` inside a `dyn` spec into `(anm . T)`, or raises a malformed dyn diagnostic.
// local
fn xae_t18b_parse_dyn_assoc(x: Val, tname: String) -> Val {
    if (pairp(x) &&
        al_truthy(&(xae_case_proper_p(x))) &&
        (xae_proper_list_len_loop(x, 0) == 3) &&
        symbolp(head(x)) &&
        (!head(x).is_none()) &&
        (string_downcase(head(x).to_string()) == "=") &&
        pairp(head(tail(x))) &&
        al_truthy(&(xae_case_proper_p(head(tail(x))))) &&
        (xae_proper_list_len_loop(head(tail(x)), 0) == 1) &&
        symbolp(head(head(tail(x)))) &&
        (!head(head(tail(x))).is_none())) {
        cons(string_downcase(head(head(tail(x))).to_string()), nth(2, x))
    } else {
        xae_raise(concat("Type error: malformed dyn binding ", xae_format_sexp(x), " in (dyn ", tname, ")"))
    }
}

/// Walks `(cdr spec)` of `(Trait E ... (= (Assoc) T) ...)` into `(values eff-args assoc-binds)`.
// local
fn xae_t18b_parse_dyn_items(xs: Val, tname: String, eacc: Val, aacc: Val, seen: Val, in_assoc: bool) -> Val {
    if (!pairp(xs)) {
        (reverse(eacc), reverse(aacc))
    } else {
        let x = head(xs);
        if ((!al_truthy(&(in_assoc))) && al_truthy(&(xae_t18b_eff_arg_p(x)))) {
            xae_t18b_chk_no_dyn_eff(x, tname);
            xae_t18b_parse_dyn_items(tail(xs), tname, cons(x, eacc), aacc, seen, None)
        } else if (pairp(x) &&
            symbolp(head(x)) &&
            (!head(x).is_none()) &&
            (string_downcase(head(x).to_string()) == "=")) {
            let ab = xae_t18b_parse_dyn_assoc(x, tname);
            if seen.contains_key(head(ab)) {
                xae_raise(concat("Type error: duplicate associated type binding ", head(ab), " in (dyn ", tname, ")"))
            } else {
                xae_t18b_parse_dyn_items(tail(xs), tname, eacc, cons(ab, aacc), map_put(seen, head(ab), true), true)
            }
        } else {
            xae_raise(concat("Type error: malformed dyn type (dyn (", tname, " ...))"))
        }
    }
}

/// Parses a `dyn-spec` (`Trait` or `(Trait E ... (= (Assoc) T) ...)`) into `#(tname eff-args assoc-binds)`.
pub fn xae_t18b_parse_dyn_spec(spec: Val) -> Val {
    if (symbolp(spec) && (!spec.is_none())) {
        vec![string_downcase(spec.to_string()), None, None]
    } else if (pairp(spec) &&
        al_truthy(&(xae_case_proper_p(spec))) &&
        symbolp(head(spec)) &&
        (!head(spec).is_none())) {
        let tname = string_downcase(head(spec).to_string());
        let (eargs, abinds) = xae_t18b_parse_dyn_items(tail(spec), tname, None, None, HashMap::new(), None);
        vec![tname, eargs, abinds]
    } else {
        xae_raise(concat("Type error: malformed dyn type (dyn ", xae_format_sexp(spec), ")"))
    }
}

/// Non-throwing version of `xae-t18b-parse-dyn-spec` for predicate and variance walkers; returns nil if malformed.
pub fn xae_t18b_try_parse_dyn_spec(spec: Val) -> Val {
    if (symbolp(spec) && (!spec.is_none())) {
        vec![string_downcase(spec.to_string()), None, None]
    } else if (pairp(spec) &&
        al_truthy(&(xae_case_proper_p(spec))) &&
        symbolp(head(spec)) &&
        (!head(spec).is_none())) {
        xae_t18b_try_dyn_items(tail(spec), string_downcase(head(spec).to_string()), None, None, None)
    } else {
        None
    }
}

/// Non-throwing parser for `dyn-spec` trailing items.
// local
fn xae_t18b_try_dyn_items(xs: Val, tname: String, eacc: Val, aacc: Val, in_assoc: bool) -> Val {
    if (!pairp(xs)) {
        vec![tname, reverse(eacc), reverse(aacc)]
    } else {
        let x = head(xs);
        if ((!al_truthy(&(in_assoc))) && al_truthy(&(xae_t18b_eff_arg_p(x)))) {
            xae_t18b_try_dyn_items(tail(xs), tname, cons(x, eacc), aacc, None)
        } else if (pairp(x) &&
            al_truthy(&(xae_case_proper_p(x))) &&
            (xae_proper_list_len_loop(x, 0) == 3) &&
            symbolp(head(x)) &&
            (!head(x).is_none()) &&
            (string_downcase(head(x).to_string()) == "=") &&
            pairp(head(tail(x))) &&
            al_truthy(&(xae_case_proper_p(head(tail(x))))) &&
            (xae_proper_list_len_loop(head(tail(x)), 0) == 1) &&
            symbolp(head(head(tail(x)))) &&
            (!head(head(tail(x))).is_none())) {
            xae_t18b_try_dyn_items(tail(xs), tname, eacc, cons(cons(string_downcase(head(head(tail(x))).to_string()), nth(2, x)), aacc), true)
        } else {
            None
        }
    }
}

/// Validates bangs inside `(dyn ...)` for `xae-validate-type-expr-bangs-in`.
pub fn xae_t18b_validate_dyn_bangs(texpr: Val, args: Val) -> bool {
    if (!(pairp(args) && tail(args).is_none())) {
        xae_raise("Type error: dyn expects 1 type argument")
    } else {
        let sp = xae_t18b_parse_dyn_spec(head(args));
        xae_t18b_validate_dyn_abinds_bangs(al_at(sp, 2))
    }
}

/// Validates bangs on every bound associated type `T` of a `dyn` spec (disallowing `!` inside).
// local
fn xae_t18b_validate_dyn_abinds_bangs(abinds: Val) -> bool {
    if (!pairp(abinds)) {
        true
    } else {
        xae_validate_type_expr_bangs_in(tail(head(abinds)), None, None);
        xae_t18b_validate_dyn_abinds_bangs(tail(abinds))
    }
}

/// True when any bound associated type in `(dyn ...)` carries a `!` uniqueness annotation.
pub fn xae_t18b_dyn_has_unique_p(texpr: Val) -> bool {
    if (!(pairp(tail(texpr)) && tail(tail(texpr)).is_none())) {
        None
    } else {
        let sp = xae_t18b_try_parse_dyn_spec(head(tail(texpr)));
        if sp.is_none() {
            None
        } else {
            xae_t18b_abinds_have_unique_p(al_at(sp, 2))
        }
    }
}

/// Walks bound associated types checking `xae-type-has-unique-p`.
// local
fn xae_t18b_abinds_have_unique_p(abinds: Val) -> bool {
    if (!pairp(abinds)) {
        None
    } else if al_truthy(&(xae_type_has_unique_p(tail(head(abinds))))) {
        true
    } else {
        xae_t18b_abinds_have_unique_p(tail(abinds))
    }
}

/// Shape check for `(dyn ...)` inside `xae-type-expr-p`.
pub fn xae_t18b_dyn_type_expr_p(args: Val, smap: Val, tpset: Val) -> bool {
    if pairp(args) {
        if tail(args).is_none() {
            {
                let sp = xae_t18b_try_parse_dyn_spec(head(args));
                (if (!sp.is_none()) { xae_t18b_abinds_type_expr_p(al_at(sp, 2), smap, tpset) } else { None })
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Checks every bound associated type in `abinds` satisfies `xae-type-expr-p`.
// local
fn xae_t18b_abinds_type_expr_p(abinds: Val, smap: Val, tpset: Val) -> bool {
    if (!pairp(abinds)) {
        true
    } else if al_truthy(&(xae_type_expr_p(tail(head(abinds)), smap, tpset))) {
        xae_t18b_abinds_type_expr_p(tail(abinds), smap, tpset)
    } else {
        None
    }
}

/// Collects alias references inside bound associated types of `(dyn ...)`.
pub fn xae_t18b_alias_refs_dyn(texpr: Val, tpset: Val, smap: Val, acc: Val) -> Val {
    if (!(pairp(tail(texpr)) && tail(tail(texpr)).is_none())) {
        acc
    } else {
        let sp = xae_t18b_try_parse_dyn_spec(head(tail(texpr)));
        if sp.is_none() {
            acc
        } else {
            xae_t18b_alias_refs_abinds(al_at(sp, 2), tpset, smap, acc)
        }
    }
}

/// Accumulates alias references across `abinds`.
// local
fn xae_t18b_alias_refs_abinds(abinds: Val, tpset: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(abinds)) {
        acc
    } else {
        xae_t18b_alias_refs_abinds(tail(abinds), tpset, smap, xae_alias_refs_loop(tail(head(abinds)), tpset, smap, acc))
    }
}

/// Expands type aliases and effect-parameter substitutions inside `(dyn ...)` for `xae-expand-type-in`.
pub fn xae_t18b_expand_dyn_in(texpr: Val, smap: Val, tpset: Val, submap: Val, visiting: Val, budget: i64) -> Val {
    let args = tail(texpr);
    if (!(pairp(args) && tail(args).is_none())) {
        (texpr, 1, budget)
    } else {
        let spec = head(args);
        if symbolp(spec) {
            (texpr, 1, budget)
        } else if (!(pairp(spec) && al_truthy(&(xae_case_proper_p(spec))) && symbolp(head(spec)))) {
            (texpr, 1, budget)
        } else {
            let (nitems, sz, b1) = xae_t18b_expand_dyn_items(tail(spec), smap, tpset, submap, visiting, budget, None, 1);
            (vec![head(texpr), cons(head(spec), nitems)], al_wrap((1 + sz)), b1)
        }
    }
}

/// Expands effect arguments and `(= (A) T)` entries inside a `dyn` spec.
// local
fn xae_t18b_expand_dyn_items(xs: Val, smap: Val, tpset: Val, submap: Val, visiting: Val, budget: i64, acc: Val, sz: i64) -> Val {
    if (!pairp(xs)) {
        (reverse(acc), sz, budget)
    } else {
        let x = head(xs);
        if al_truthy(&(xae_t18b_eff_arg_p(x))) {
            let se0 = (if symbolp(x) { xae_subst_eff(x, submap) } else { xae_subst_eff_elems(x, submap, None) });
            let se = (if se0.is_none() { sym("!pure") } else { se0 });
            xae_t18b_expand_dyn_items(tail(xs), smap, tpset, submap, visiting, budget, cons(se, acc), al_wrap((sz + 1)))
        } else if (pairp(x) &&
            (xae_proper_list_len_loop(x, 0) == 3) &&
            symbolp(head(x)) &&
            (string_downcase(head(x).to_string()) == "=")) {
            let (et, esz, b1) = xae_expand_type_in(nth(2, x), smap, tpset, submap, visiting, budget);
            xae_t18b_expand_dyn_items(tail(xs), smap, tpset, submap, visiting, b1, cons(vec![head(x), head(tail(x)), et], acc), al_wrap((sz + esz)))
        } else {
            xae_t18b_expand_dyn_items(tail(xs), smap, tpset, submap, visiting, budget, cons(x, acc), al_wrap((sz + 1)))
        }
    }
}

/// Module-flattens a `dyn-spec` (`Trait` or `(Trait E ... (= (Assoc) T) ...)`).
pub fn xae_t18b_mod_rw_dyn_spec(spec: Val, tpset: Val, env: Val) -> Val {
    if (symbolp(spec) && (!spec.is_none())) {
        xae_mod_rw_sym(spec, HashMap::new(), None, env)
    } else if (pairp(spec) &&
        al_truthy(&(xae_case_proper_p(spec))) &&
        symbolp(head(spec)) &&
        (!head(spec).is_none())) {
        cons(
            xae_mod_rw_sym(head(spec), HashMap::new(), None, env),
            xae_t18b_mod_rw_dyn_items(tail(spec), tpset, env, None)
        )
    } else {
        spec
    }
}

/// Module-flattens the effect and associated-type binding items of a `dyn-spec`.
// local
fn xae_t18b_mod_rw_dyn_items(xs: Val, tpset: Val, env: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        let x = head(xs);
        xae_t18b_mod_rw_dyn_items(tail(xs), tpset, env, cons(
            if (pairp(x) &&
                    (xae_proper_list_len_loop(x, 0) == 3) &&
                    symbolp(head(x)) &&
                    (string_downcase(head(x).to_string()) == "=") &&
                    pairp(head(tail(x))) &&
                    symbolp(head(head(tail(x))))) {
                vec![
                    head(x),
                    vec![xae_mod_rw_sym(head(head(tail(x))), HashMap::new(), None, env)],
                    xae_mod_rw_type(nth(2, x), tpset, env)
                ]
            } else {
                x
            },
            acc
        ))
    }
}

/// Module-flattens a `(dyn ...)` type expression.
pub fn xae_t18b_mod_rw_dyn_type(texpr: Val, tpset: Val, env: Val) -> Val {
    if (pairp(tail(texpr)) && tail(tail(texpr)).is_none()) {
        vec![head(texpr), xae_t18b_mod_rw_dyn_spec(head(tail(texpr)), tpset, env)]
    } else {
        texpr
    }
}

/// Module-flattens a `(pack-dyn spec expr)` expression.
pub fn xae_t18b_mod_rw_pack_dyn(hd: Val, args: Val, lex: Val, env: Val) -> Val {
    if (pairp(args) && pairp(tail(args)) && tail(tail(args)).is_none()) {
        vec![
            hd,
            xae_t18b_mod_rw_dyn_spec(head(args), xae_mod_env_tpset(env), env),
            xae_mod_rw_expr(head(tail(args)), lex, env)
        ]
    } else {
        cons(hd, xae_mod_rw_exprs(args, lex, env))
    }
}

/// True when `texpr` mentions type parameter `tp` outside direct `(Assoc tp)` associated-type projections.
// local
fn xae_t18b_mentions_self_p(texpr: Val, tp: String, smap: Val) -> bool {
    if (symbolp(texpr) && (!texpr.is_none())) {
        (string_downcase(texpr.to_string()) == tp)
    } else if (al_truthy(&(xae_t12_quote_type_p(texpr))) || al_truthy(&(xae_sym_bang_p(texpr)))) {
        None
    } else if (pairp(texpr) && symbolp(head(texpr)) && (!head(texpr).is_none())) {
        let hs = string_downcase(head(texpr).to_string());
        if ((!((xae_t15_lookup_assoc(hs, smap)).is_none())) &&
            pairp(tail(texpr)) &&
            tail(tail(texpr)).is_none() &&
            symbolp(head(tail(texpr))) &&
            (!head(tail(texpr)).is_none()) &&
            (string_downcase(head(tail(texpr)).to_string()) == tp)) {
            None
        } else if al_truthy(&(xae_t15_record_head_p(hs))) {
            xae_t18b_rec_mentions_self_p(tail(texpr), tp, smap)
        } else if ((hs == "fn") || (hs == "function")) {
            al_or(
                if pairp(tail(texpr)) {
                    xae_t18b_list_mentions_self_p(head(tail(texpr)), tp, smap)
                } else {
                    None
                },
                || if pairp(tail(texpr)) {
                    if pairp(tail(tail(texpr))) {
                        xae_t18b_mentions_self_p(nth(2, texpr), tp, smap)
                    } else {
                        None
                    }
                } else {
                    None
                }
            )
        } else {
            xae_t18b_list_mentions_self_p(tail(texpr), tp, smap)
        }
    } else if pairp(texpr) {
        al_or(
            xae_t18b_mentions_self_p(head(texpr), tp, smap),
            || xae_t18b_mentions_self_p(tail(texpr), tp, smap)
        )
    } else {
        None
    }
}

/// Checks whether any field type in a raw `(record ...)` body mentions `tp`.
// local
fn xae_t18b_rec_mentions_self_p(xs: Val, tp: String, smap: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else {
        let f = head(xs);
        let ft = (if (pairp(f) && (xae_proper_list_len_loop(f, 0) == 2)) { head(tail(f)) } else { (if (pairp(f) && (xae_proper_list_len_loop(f, 0) == 3)) { nth(2, f) } else { None }) });
        if ((!ft.is_none()) && al_truthy(&(xae_t18b_mentions_self_p(ft, tp, smap)))) {
            true
        } else {
            xae_t18b_rec_mentions_self_p(tail(xs), tp, smap)
        }
    }
}

/// Checks whether any element in `xs` mentions `tp` outside direct associated-type projections.
// local
fn xae_t18b_list_mentions_self_p(xs: Val, tp: String, smap: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xae_t18b_mentions_self_p(head(xs), tp, smap))) {
        true
    } else {
        xae_t18b_list_mentions_self_p(tail(xs), tp, smap)
    }
}

/// Returns nil when trait `tname` is object safe, or the exact Section 4.2 reason string when it is not.
// local
fn xae_t18b_obj_safe_reason(tname: String, smap: Val, seen: Val) -> Val {
    let trec = xae_lookup_trait(tname, smap);
    if trec.is_none() {
        None
    } else if seen.contains_key(tname) {
        None
    } else {
        let own = xae_t18b_own_safe_reason(trec, smap);
        if (!own.is_none()) {
            own
        } else {
            xae_t18b_supers_obj_safe_reason(al_at(trec, 3), smap, map_put(seen, tname, true))
        }
    }
}

/// Rules O1 to O3 for one trait record alone (one type parameter, every method dispatching on Self and mentioning it
/// nowhere else), or nil when it passes them.
// local
fn xae_t18b_own_safe_reason(trec: Val, smap: Val) -> Val {
    let tps = xae_t15_trec_tps(trec);
    let ntps = xae_proper_list_len_loop(tps, 0);
    if (!(ntps == 1)) {
        concat("it has ", ntps.to_string(), " type parameters (dyn needs exactly one)")
    } else {
        xae_t18b_methods_obj_safe_reason(al_at(trec, 2), head(tps), smap)
    }
}

/// Checks rules O2 and O3 across every method of a 1-parameter trait, returning the first failure reason or nil.
// local
fn xae_t18b_methods_obj_safe_reason(ms: Val, tp: String, smap: Val) -> Val {
    if (!pairp(ms)) {
        None
    } else {
        let m = head(ms);
        let mnm = al_at(m, 0);
        let ps = al_at(m, 1);
        let ret = al_at(m, 2);
        let p0ok = (
            pairp(ps) &&
            (
                pairp(head(ps)) &&
                (
                    pairp(tail(head(ps))) &&
                    (
                        symbolp(head(tail(head(ps)))) &&
                        ((!head(tail(head(ps))).is_none()) && (string_downcase(head(tail(head(ps))).to_string()) == tp))
                    )
                )
            )
        );
        let rest_ptys = (if pairp(ps) { xae_t15_param_tys(tail(ps), None) } else { None });
        if (!al_truthy(&(p0ok))) {
            concat("method ", mnm, " does not take Self as its first parameter")
        } else if (al_truthy(&(xae_t18b_list_mentions_self_p(rest_ptys, tp, smap))) ||
            al_truthy(&(xae_t18b_mentions_self_p(ret, tp, smap)))) {
            concat("method ", mnm, " mentions Self outside its receiver")
        } else {
            xae_t18b_methods_obj_safe_reason(tail(ms), tp, smap)
        }
    }
}

/// Checks rule O4 as the compiler does (`xa-trdyn-chk-supers`): every transitive supertrait, breadth-first with first-visit
/// de-duplication, must take no effect parameters and pass O1 to O3 itself; the reason names the first one that fails.
// local
fn xae_t18b_supers_obj_safe_reason(sups: Val, smap: Val, seen: Val) -> Val {
    if (!pairp(sups)) {
        None
    } else {
        let s = head(sups);
        let trec = xae_lookup_trait(s, smap);
        if seen.contains_key(s) {
            xae_t18b_supers_obj_safe_reason(tail(sups), smap, seen)
        } else if (pairp(xae_t18b_trait_eps(s, smap)) ||
            (al_truthy(&(trec)) && (!((xae_t18b_own_safe_reason(trec, smap)).is_none())))) {
            concat("supertrait ", s, " is not object safe")
        } else {
            xae_t18b_supers_obj_safe_reason(append(tail(sups), (if trec.is_none() { None } else { al_at(trec, 3) })), smap, map_put(seen, s, true))
        }
    }
}

/// Enforces Section 4.2 object safety (O1-O4) on trait `tname`, raising the exact Trait error on failure.
pub fn xae_t18b_chk_object_safe(tname: String, smap: Val) -> bool {
    let trec = xae_lookup_trait(tname, smap);
    if trec.is_none() {
        xae_raise(concat("Type error: unknown trait ", tname, " in a dyn type"))
    } else {
        let reason = xae_t18b_obj_safe_reason(tname, smap, HashMap::new());
        if reason.is_none() {
            true
        } else {
            xae_raise(concat("Trait error: trait ", tname, " is not object safe: ", reason))
        }
    }
}

/// Returns canonical DFS pre-order trait list with first-visit deduplication starting from `tname`.
// local
fn xae_t18b_dfs_traits(tname: String, smap: Val) -> Val {
    let (ord, _vis) = xae_t18b_dfs_visit(tname, smap, HashMap::new(), None);
    reverse(ord)
}

/// Recursive DFS pre-order visitor collecting trait names in `acc` (reversed) with visited set `vis`.
// local
fn xae_t18b_dfs_visit(tname: String, smap: Val, vis: Val, acc: Val) -> Val {
    if vis.contains_key(tname) {
        (acc, vis)
    } else {
        let trec = xae_lookup_trait(tname, smap);
        if trec.is_none() {
            (acc, vis)
        } else {
            xae_t18b_dfs_visit_list(al_at(trec, 3), smap, map_put(vis, tname, true), cons(tname, acc))
        }
    }
}

/// Visits each supertrait in `:super` declaration order, threading `vis` and `acc`.
// local
fn xae_t18b_dfs_visit_list(sups: Val, smap: Val, vis: Val, acc: Val) -> Val {
    if (!pairp(sups)) {
        (acc, vis)
    } else {
        let (a1, v1) = xae_t18b_dfs_visit(head(sups), smap, vis, acc);
        xae_t18b_dfs_visit_list(tail(sups), smap, v1, a1)
    }
}

/// Returns canonical DFS pre-order vtable method slots `#(owner-tr mname arity)` for `(dyn tname)`.
pub fn xae_t18b_dyn_slots(tname: String, smap: Val) -> Val {
    xae_t18b_collect_slots(xae_t18b_dfs_traits(tname, smap), smap, None)
}

/// Appends each trait's methods in declaration order across canonical trait list `trs`.
// local
fn xae_t18b_collect_slots(trs: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(trs)) {
        reverse(acc)
    } else {
        let trec = xae_lookup_trait(head(trs), smap);
        xae_t18b_collect_slots(tail(trs), smap, (if trec.is_none() { acc } else { xae_t18b_append_mslots(head(trs), al_at(trec, 2), acc) }))
    }
}

/// Prepends `#(owner-tr mname arity)` for each method record in `ms` onto `acc`.
// local
fn xae_t18b_append_mslots(tr: String, ms: Val, acc: Val) -> Val {
    if (!pairp(ms)) {
        acc
    } else {
        let m = head(ms);
        xae_t18b_append_mslots(tr, tail(ms), cons(vec![tr, al_at(m, 0), al_at(m, 5)], acc))
    }
}

/// Finds the 0-based vtable slot index of method `(want-tr, mname)` in `(dyn dyn-tr)`, or -1 if absent.
pub fn xae_t18b_dyn_method_slot(dyn_tr: String, want_tr: String, mname: String, smap: Val) -> i64 {
    xae_t18b_find_slot(xae_t18b_dyn_slots(dyn_tr, smap), want_tr, mname, 0)
}

/// Linear search over canonical vtable slots for `(want-tr, mname)`.
// local
fn xae_t18b_find_slot(slots: Val, want_tr: String, mname: String, idx: i64) -> i64 {
    if (!pairp(slots)) {
        -1
    } else {
        let s = head(slots);
        if ((al_at(s, 0) == want_tr) && (al_at(s, 1) == mname)) {
            idx
        } else {
            xae_t18b_find_slot(tail(slots), want_tr, mname, al_wrap((idx + 1)))
        }
    }
}

/// Collects map `anm -> owner-tr` of all associated types declared by `tname` and its transitive supertraits.
// local
fn xae_t18b_all_dyn_assocs(tname: String, smap: Val) -> Val {
    xae_t18b_all_assocs_loop(xae_t18b_dfs_traits(tname, smap), smap, HashMap::new())
}

/// Inserts each trait's associated types into `acc`.
// local
fn xae_t18b_all_assocs_loop(trs: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(trs)) {
        acc
    } else {
        let trec = xae_lookup_trait(head(trs), smap);
        xae_t18b_all_assocs_loop(tail(trs), smap, if trec.is_none() {
            acc
        } else {
            xae_t18b_put_assocs(xae_t15_trec_assocs(trec), head(trs), acc)
        })
    }
}

/// Records each associated type vector `#(anm bounds)` under `anm -> owner-tr`.
// local
fn xae_t18b_put_assocs(as_: Val, tr: String, acc: Val) -> Val {
    if (!pairp(as_)) {
        acc
    } else {
        xae_t18b_put_assocs(tail(as_), tr, map_put(acc, al_at(head(as_), 0), tr))
    }
}

/// Builds lowercase lookup map from `((anm . T) ...)` assoc bindings.
// local
fn xae_t18b_abind_map(abinds: Val, acc: Val) -> Val {
    if (!pairp(abinds)) {
        acc
    } else {
        xae_t18b_abind_map(tail(abinds), map_put(acc, head(head(abinds)), tail(head(abinds))))
    }
}

/// Checks that every associated type in `abinds` belongs to `amap` and every used associated type is bound.
pub fn xae_t18b_chk_dyn_assocs(tname: String, abinds: Val, smap: Val) -> bool {
    let amap = xae_t18b_all_dyn_assocs(tname, smap);
    let bmap = xae_t18b_abind_map(abinds, HashMap::new());
    xae_t18b_chk_abinds_known(abinds, amap, tname);
    xae_t18b_chk_dyn_assocs_trs(xae_t18b_dfs_traits(tname, smap), tname, amap, bmap, smap)
}

/// Rejects any `(= (Assoc) T)` binding in `(dyn tname)` whose `Assoc` is not declared by `tname` or a supertrait.
// local
fn xae_t18b_chk_abinds_known(abinds: Val, amap: Val, tname: String) -> bool {
    if (!pairp(abinds)) {
        true
    } else if (!amap.contains_key(head(head(abinds)))) {
        xae_raise(concat("Type error: trait ", tname, " has no associated type ", head(head(abinds))))
    } else {
        xae_t18b_chk_abinds_known(tail(abinds), amap, tname)
    }
}

/// Checks every method across `trs` binds every associated type it mentions in `bmap`.
// local
fn xae_t18b_chk_dyn_assocs_trs(trs: Val, root: String, amap: Val, bmap: Val, smap: Val) -> bool {
    if (!pairp(trs)) {
        true
    } else {
        let trec = xae_lookup_trait(head(trs), smap);
        if trec.is_none() {
            true;
        } else {
            xae_t18b_chk_dyn_assocs_ms(al_at(trec, 2), root, amap, bmap);
        }
        xae_t18b_chk_dyn_assocs_trs(tail(trs), root, amap, bmap, smap)
    }
}

/// Checks every method record in `ms` for unbound associated types referenced in params or return type.
// local
fn xae_t18b_chk_dyn_assocs_ms(ms: Val, root: String, amap: Val, bmap: Val) -> bool {
    if (!pairp(ms)) {
        true
    } else {
        let m = head(ms);
        let mnm = al_at(m, 0);
        let u1 = xae_t18b_first_unbound_assoc(xae_t15_param_tys(al_at(m, 1), None), amap, bmap);
        let u2 = (if u1.is_none() { xae_t18b_first_unbound_assoc(al_at(m, 2), amap, bmap) } else { u1 });
        if (!u2.is_none()) {
            xae_raise(concat("Type error: (dyn ", root, ") must bind associated type ", u2, " used by method ", mnm, "; write (dyn (", root, " (= (", u2, ") T)))"))
        } else {
            xae_t18b_chk_dyn_assocs_ms(tail(ms), root, amap, bmap)
        }
    }
}

/// Finds the first associated type in `amap` referenced in `x` that is absent from `bmap`.
// local
fn xae_t18b_first_unbound_assoc(x: Val, amap: Val, bmap: Val) -> Val {
    if (symbolp(x) && (!x.is_none())) {
        let low = string_downcase(x.to_string());
        if (amap.contains_key(low) && (!bmap.contains_key(low))) {
            low
        } else {
            None
        }
    } else if pairp(x) {
        let h = xae_t18b_first_unbound_assoc(head(x), amap, bmap);
        if (!h.is_none()) {
            h
        } else {
            xae_t18b_first_unbound_assoc(tail(x), amap, bmap)
        }
    } else {
        None
    }
}

/// Validates a `(dyn ...)` type expression (syntax, `!dyn` ban, effect vars, bound types, and when traits are loaded,
/// object safety, effect arg count, and associated type bindings).
pub fn xae_t18b_validate_dyn_type(args: Val, smap: Val, tpset: Val, effset: Val) -> bool {
    if (!(pairp(args) && tail(args).is_none())) {
        xae_raise("Type error: dyn expects 1 type argument")
    } else {
        let sp = xae_t18b_parse_dyn_spec(head(args));
        let tname = al_at(sp, 0);
        let eargs = al_at(sp, 1);
        let abinds = al_at(sp, 2);
        let _ea = xae_t18b_chk_eff_arg_list(eargs, effset, concat("(dyn ", tname, ")"));
        let _ab = xae_t18b_validate_abind_tys(abinds, smap, tpset, effset);
        let trec = xae_lookup_trait(tname, smap);
        if trec.is_none() {
            true
        } else {
            let want_e = xae_proper_list_len_loop(xae_t18b_trait_eps(tname, smap), 0);
            let got_e = xae_proper_list_len_loop(eargs, 0);
            if (got_e > want_e) {
                xae_raise(concat("Type error: (dyn ", tname, ") expects at most ", want_e.to_string(), " effect arguments, got ", got_e.to_string()))
            } else {
                xae_t18b_chk_object_safe(tname, smap);
                xae_t18b_chk_dyn_assocs(tname, abinds, smap)
            }
        }
    }
}

/// Validates each bound type `T` in `abinds` with `xae-validate-type-expr`.
// local
fn xae_t18b_validate_abind_tys(abinds: Val, smap: Val, tpset: Val, effset: Val) -> bool {
    if (!pairp(abinds)) {
        true
    } else {
        xae_validate_type_expr(tail(head(abinds)), smap, tpset, effset, true, None);
        xae_t18b_validate_abind_tys(tail(abinds), smap, tpset, effset)
    }
}

/// Validates a `(pack-dyn spec expr)` expression during `xae-validate-expr-types` (a T21A.6 impl-key marker may follow).
pub fn xae_t18b_validate_pack_dyn_expr(args: Val, smap: Val, tpset: Val, effset: Val) -> bool {
    if (!(pairp(args) &&
        pairp(tail(args)) &&
        (tail(tail(args)).is_none() || (!(xae_t21n_pack_okey(args) == ""))))) {
        xae_raise("Type error: pack-dyn expects (pack-dyn dyn-spec expr)")
    } else {
        xae_t18b_validate_dyn_type(vec![head(args)], smap, tpset, effset);
        xae_validate_expr_types(head(tail(args)), smap, tpset, effset)
    }
}

/// Normalizes `(dyn spec)` into runtime guard descriptor `"dyn:<tname>"`.
pub fn xae_t18b_norm_dyn(typ: Val, smap: Val) -> String {
    if (pairp(tail(typ)) && tail(tail(typ)).is_none()) {
        let sp = xae_t18b_try_parse_dyn_spec(head(tail(typ)));
        if sp.is_none() {
            "vec"
        } else {
            concat("dyn:", al_at(sp, 0))
        }
    } else {
        "vec"
    }
}

/// Tag text after `__struct_ dyn:` of a dyn over trait `tname`, the compiler's nominal (`xa-trdyn-nom-name`): a plain
/// name (non-empty, not `|`-led, no `|(`) as is, any other length-prefixed as `|<len>:<tname>`, so a printed dyn value
/// is identical in both engines.
pub fn xae_t18b_dyn_nom(tname: String) -> String {
    if ((tname.len() > 0) && (!(al_at(tname, 0) == 124)) && (string_find(tname, "|(", 0) < 0)) {
        tname
    } else {
        concat("|", tname.len().to_string(), ":", tname)
    }
}

/// Trait name of the tag text after `__struct_ dyn:` (`xae-t18b-dyn-nom` inverted).
pub fn xae_t18b_dyn_unnom(s: String) -> String {
    let c = (if ((s.len() > 2) && (al_at(s, 0) == 124)) { string_find(s, ":", 1) } else { -1 });
    let n = (if (c > 1) { xae_parse_uint_loop(s, 1, c, 0) } else { -1 });
    if ((n >= 0) && (n <= al_wrap((s.len() - al_wrap((c + 1)))))) {
        (&s[al_wrap((c + 1))..al_wrap((c + al_wrap((1 + n))))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        s
    }
}

/// Runtime guard for `"dyn:<tname>"`: plain vector of length `N + 2` with exact slot-0 tag
/// `|__struct_ dyn:<nom>|`, `<nom>` the `xae-t18b-dyn-nom` spelling of `tname`.
pub fn xae_t18b_dyn_ok_p(pt: String, v: Val, smap: Val) -> bool {
    let tname = (&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
    let slots = xae_t18b_dyn_slots(tname, smap);
    let tag = string_to_symbol(concat("__struct_ dyn:", xae_t18b_dyn_nom(tname)));
    if al_truthy(&(xae_plain_vec_p(v))) {
        ((v.len() == al_wrap((xae_proper_list_len_loop(slots, 0) + 2))) && al_eq(al_at(v, 0), tag))
    } else {
        None
    }
}

/// True when runtime value `v` is a plain vector carrying a `|__struct_ dyn:<trait>|` tag in slot 0.
pub fn xae_t18b_dyn_val_p(v: Val) -> bool {
    if al_truthy(&(xae_plain_vec_p(v))) {
        if (v.len() >= 2) {
            if symbolp(al_at(v, 0)) {
                xae_str_pfx_p(string_downcase((al_at(v, 0)).to_string()), "__struct_ dyn:")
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

/// Runtime dispatch for calling trait method `(tr, m)` on a `dyn` value `dval`.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_t18b_disp_dyn(dval: Val, tr: String, m: String, arg_vals: Val, smap: Val, genv: Val, d: i64) -> Val {
    let tags = string_downcase((al_at(dval, 0)).to_string());
    let dyn_tr = xae_t18b_dyn_unnom((&tags[14..tags.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
    let sidx = xae_t18b_dyn_method_slot(dyn_tr, tr, m, smap);
    if (sidx < 0) {
        xae_raise(concat("Type error: type (dyn ", dyn_tr, ") does not implement trait ", tr, " (calling trait method ", m, ")"))
    } else if (al_wrap((2 + sidx)) >= dval.len()) {
        xae_raise("Runtime type error")
    } else {
        xae_apply_tail_d(al_at(dval, al_wrap((2 + sidx))), arg_vals, genv, d)
    }
}

/// Generates thunk parameter symbols `(_a1 _a2 ...)` for the `k` non-receiver parameters of a method.
// local
fn xae_t18b_thunk_arg_syms(k: i64, i: i64, acc: Val) -> Val {
    if (i > k) {
        reverse(acc)
    } else {
        xae_t18b_thunk_arg_syms(k, al_wrap((i + 1)), cons(string_to_symbol(concat("_a", i.to_string())), acc))
    }
}

/// Generates a list of `k` zeros (unconstrained parameter guard slots for thunk extra args).
// local
fn xae_t18b_zero_list(k: i64, acc: Val) -> Val {
    if (k <= 0) {
        acc
    } else {
        xae_t18b_zero_list(al_wrap((k - 1)), cons(0, acc))
    }
}

/// Builds the interpreter closure thunks for every canonical DFS vtable slot of `(dyn tname)` on receiver `self-val`;
/// a non-empty `okey` (the static impl key of a newtype operand, T21A.6) replaces run-time impl resolution, and a slot
/// whose parameterized-impl method has a specialization in `ospecs` (xae-t21n-pack-slot-fn) calls it instead of the
/// generic impl method. Such a slot runs only the run-time element check of its check marker (xae-t21n-pack-slot-chk,
/// the positions bound to bare template variables): the static pass emits the specialization list only after checking
/// every constraint of the instantiation at the operand's static type (xae-t21n-chk-pack) at a closed binding or over
/// an erased element (xae-t21n-pack-tr-specs), while the erased value would show a run-time check only the newtype's
/// base type (wrongly rejecting `(pack-dyn W (list u))` for a `UserId` u when only `UserId`, not `i64`, implements W).
// local
fn xae_t18b_build_thunks(slots: Val, tname: String, self_val: Val, smap: Val, genv: Val, okey: String, ospecs: Val, acc: Val) -> Val {
    if (!pairp(slots)) {
        reverse(acc)
    } else {
        let sl = head(slots);
        let otr = al_at(sl, 0);
        let mnm = al_at(sl, 1);
        let ar = al_at(sl, 2);
        let rkey = (if (okey == "") { xae_trait_resolve_val(otr, self_val, smap) } else { okey });
        let sfn = if (rkey.is_none() || (!pairp(ospecs))) {
            None
        } else {
            xae_t21n_pack_slot_fn(ospecs, otr, rkey, mnm)
        };
        if rkey.is_none() {
            xae_raise(concat("Type error: type ", xae_trait_val_tyname(self_val, smap), " does not implement trait ", otr))
        } else {
            let _pc = if sfn.is_none() {
                xae_trait_par_chk(otr, rkey, self_val, smap)
            } else {
                xae_t21n_pack_slot_chk(ospecs, otr, rkey, self_val, smap)
            };
            let callee = (if sfn.is_none() { xae_impl_fn_sym(otr, rkey, mnm) } else { sfn });
            let fn_ = xae_genv_bindings(genv).get(callee);
            if (!al_truthy(&(functionp(fn_)))) {
                xae_raise(concat("Type error: impl of trait ", otr, " for type ", rkey, " defines no method ", mnm))
            } else {
                let extras = xae_t18b_thunk_arg_syms(al_wrap((ar - 1)), 1, None);
                let params = cons(sym("_d"), extras);
                let body = vec![cons(callee, cons(vec![sym("__xae_b_vec-ref"), sym("_d"), 1], extras))];
                let ptypes = cons(concat("dyn:", tname), xae_t18b_zero_list(al_wrap((ar - 1)), None));
                let clo = xae_make_clo_t(
                    params,
                    body,
                    None,
                    genv,
                    concat("__xat_dyn_", tname, "_", rkey, "_", mnm),
                    None,
                    None,
                    None,
                    ptypes,
                    None
                );
                xae_t18b_build_thunks(tail(slots), tname, self_val, smap, genv, okey, ospecs, cons(clo, acc))
            }
        }
    }
}

/// Runtime check on concrete impl effects and associated types at `pack-dyn` (catches top-level mismatches pre-call).
// local
fn xae_t18b_rt_chk_pack(tname: String, spec: Val, eargs: Val, abinds: Val, self_val: Val, smap: Val, okey: String) -> bool {
    let rkey = (if (okey == "") { xae_trait_resolve_val(tname, self_val, smap) } else { okey });
    let eps = xae_t18b_trait_eps(tname, smap);
    let vars = xae_t18b_trait_vars(tname, smap);
    let padded = xae_t18b_pad_effs(eargs, xae_proper_list_len_loop(eps, 0));
    let ierec = if rkey.is_none() {
        None
    } else {
        smap.get(string_to_symbol(concat("__impl_eff:", tname, ":", rkey)))
    };
    let spec_str = string_downcase(xae_format_sexp(vec![sym("dyn"), spec]));
    if ((!ierec.is_none()) && al_eq(al_at(ierec, 0), sym("conc"))) {
        xae_t18b_chk_pack_effs_loop(eps, vars, al_at(ierec, 1), padded, tname, rkey, spec_str);
    } else {
        true;
    }
    if ((!rkey.is_none()) && pairp(abinds)) {
        let amap = xae_t18b_all_dyn_assocs(tname, smap);
        xae_t18b_rt_chk_pack_assocs(abinds, amap, tname, rkey, spec_str, smap)
    } else {
        true
    }
}

/// Checks concrete impl associated-type bindings against `abinds` at runtime `pack-dyn`.
// local
fn xae_t18b_rt_chk_pack_assocs(abinds: Val, amap: Val, tname: String, rkey: String, spec_str: String, smap: Val) -> bool {
    if (!pairp(abinds)) {
        true
    } else {
        let anm = head(head(abinds));
        let req_ty = xae_expand_type(tail(head(abinds)), smap, HashMap::new(), HashMap::new(), HashMap::new());
        let otr = al_map_get_or(amap, anm, tname);
        let ikey = xae_trait_resolve_name(otr, rkey, smap);
        let im = if ikey.is_none() {
            None
        } else {
            smap.get(string_to_symbol(concat("__impl_at:", otr, ":", ikey)))
        };
        let got_raw = (if im.is_none() { None } else { im.get(anm) });
        if ((!got_raw.is_none()) &&
            (!(al_truthy(&(xae_t15_has_open_ty_p(got_raw, HashMap::new(), smap)))))) {
            let got_ty = xae_expand_type(got_raw, smap, HashMap::new(), HashMap::new(), HashMap::new());
            if (!(string_downcase(xae_format_sexp(got_ty)) == string_downcase(xae_format_sexp(req_ty)))) {
                xae_raise(concat("Type error: pack-dyn: impl ", tname, " for ", rkey, " binds ", anm, " to ", string_downcase(xae_format_sexp(got_ty)), ", but ", spec_str, " requires ", string_downcase(xae_format_sexp(req_ty))))
            } else {
                xae_t18b_rt_chk_pack_assocs(tail(abinds), amap, tname, rkey, spec_str, smap)
            }
        } else {
            xae_t18b_rt_chk_pack_assocs(tail(abinds), amap, tname, rkey, spec_str, smap)
        }
    }
}

/// Evaluates `(pack-dyn dyn-spec expr)` into `#(|__struct_ dyn:<trait>| self th1 ... thN)`; the T21A.6 pass may
/// append an unforgeable impl-key marker for a newtype operand (`xae-t21n-pack-okey`).
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_t18b_eval_pack_dyn_d(args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if (!(pairp(args) &&
        pairp(tail(args)) &&
        (tail(tail(args)).is_none() || (!(xae_t21n_pack_okey(args) == ""))))) {
        xae_raise("Type error: pack-dyn expects (pack-dyn dyn-spec expr)")
    } else {
        let smap = xae_genv_structs(genv);
        let spec = head(args);
        let sp = xae_t18b_parse_dyn_spec(spec);
        let tname = al_at(sp, 0);
        let eargs = al_at(sp, 1);
        let abinds = al_at(sp, 2);
        let _os = xae_t18b_chk_object_safe(tname, smap);
        let _ab = xae_t18b_chk_dyn_assocs(tname, abinds, smap);
        let want_e = xae_proper_list_len_loop(xae_t18b_trait_eps(tname, smap), 0);
        if (xae_proper_list_len_loop(eargs, 0) > want_e) {
            xae_raise(concat("Type error: (dyn ", tname, ") expects at most ", want_e.to_string(), " effect arguments"))
        } else {
            let (self_val, ng1) = xae_eval_nt_d(head(tail(args)), lenv, genv, d);
            let smap1 = xae_genv_structs(ng1);
            let slots = xae_t18b_dyn_slots(tname, smap1);
            let okey = xae_t21n_pack_okey(args);
            let thunks = xae_t18b_build_thunks(slots, tname, self_val, smap1, ng1, okey, xae_t21n_pack_ospecs(args), None);
            let _rc = xae_t18b_rt_chk_pack(tname, spec, eargs, abinds, self_val, smap1, okey);
            let tag = string_to_symbol(concat("__struct_ dyn:", xae_t18b_dyn_nom(tname)));
            (apply(vec, cons(tag, cons(self_val, thunks))), ng1)
        }
    }
}

/// Checks impl effect list `got-nfs` against required `req-es` per effect parameter and variance for `pack-dyn`.
// local
fn xae_t18b_chk_pack_effs_loop(eps: Val, vars: Val, got_nfs: Val, req_es: Val, tname: String, cstr: String, spec_str: String) -> bool {
    if ((!pairp(eps)) || (!pairp(req_es))) {
        true
    } else {
        let ep = head(eps);
        let v = (if pairp(vars) { head(vars) } else { sym("inv") });
        let gnf = (if pairp(got_nfs) { head(got_nfs) } else { None });
        let rnf = xae_t18b_norm_eff(head(req_es), HashMap::new());
        if (al_truthy(&(xae_t18b_nf_has_var_p(gnf))) ||
            al_truthy(&(xae_t18b_nf_has_var_p(rnf))) ||
            al_truthy(&(xae_t18b_eff_var_ok_p(gnf, rnf, v)))) {
            xae_t18b_chk_pack_effs_loop(tail(eps), (if pairp(vars) { tail(vars) } else { None }), (if pairp(got_nfs) { tail(got_nfs) } else { None }), tail(req_es), tname, cstr, spec_str)
        } else {
            xae_raise(concat("Type error: pack-dyn: impl ", tname, " for ", cstr, " has effects ", xae_t18b_fmt_eff(gnf), " incompatible with ", spec_str, " (", xae_t18b_var_name(v), " effect parameter ", ep, ")"))
        }
    }
}

/// Checks impl effect list `got-nfs` against required `req-es` for a `:where` call constraint (Section 3.2 rule 12).
// local
fn xae_t18b_chk_where_effs_loop(eps: Val, vars: Val, got_nfs: Val, req_es: Val, tname: String, cstr: String, fnm: String) -> bool {
    if ((!pairp(eps)) || (!pairp(req_es))) {
        true
    } else {
        let ep = head(eps);
        let v = (if pairp(vars) { head(vars) } else { sym("inv") });
        let gnf = (if pairp(got_nfs) { head(got_nfs) } else { None });
        let rnf = xae_t18b_norm_eff(head(req_es), HashMap::new());
        if (al_truthy(&(xae_t18b_nf_has_var_p(gnf))) ||
            al_truthy(&(xae_t18b_nf_has_var_p(rnf))) ||
            al_truthy(&(xae_t18b_eff_var_ok_p(gnf, rnf, v)))) {
            xae_t18b_chk_where_effs_loop(tail(eps), (if pairp(vars) { tail(vars) } else { None }), (if pairp(got_nfs) { tail(got_nfs) } else { None }), tail(req_es), tname, cstr, fnm)
        } else {
            xae_raise(concat("Type error: impl ", tname, " for ", cstr, " has effects ", xae_t18b_fmt_eff(gnf), " incompatible with ", xae_t18b_fmt_eff(rnf), " required by ", fnm, " (", xae_t18b_var_name(v), " effect parameter ", ep, ")"))
        }
    }
}

/// Matches concrete raw type `cty` against a single impl pattern `pat`, returning `(values ok binds)`.
// local
fn xae_t18b_match_pat(pat: Val, cty: Val, binds: Val) -> Val {
    let k = al_at(pat, 0);
    if al_eq(k, sym("var")) {
        (true, map_put(binds, al_at(pat, 1), cty))
    } else if al_eq(k, sym("conc")) {
        if (symbolp(cty) && (!cty.is_none()) && (string_downcase(cty.to_string()) == al_at(pat, 1))) {
            (true, binds)
        } else {
            (None, binds)
        }
    } else if al_eq(k, sym("ctor")) {
        if (pairp(cty) &&
            symbolp(head(cty)) &&
            (!head(cty).is_none()) &&
            (string_downcase(head(cty).to_string()) == al_at(pat, 1)) &&
            (xae_proper_list_len_loop(tail(cty), 0) == xae_proper_list_len_loop(al_at(pat, 2), 0))) {
            (true, xae_t18b_zip_binds(al_at(pat, 2), tail(cty), binds))
        } else {
            (None, binds)
        }
    } else {
        (None, binds)
    }
}

/// Binds each pattern variable name in `vars` to the corresponding concrete type argument in `args`.
pub fn xae_t18b_zip_binds(vars: Val, args: Val, binds: Val) -> Val {
    if ((!pairp(vars)) || (!pairp(args))) {
        binds
    } else {
        xae_t18b_zip_binds(tail(vars), tail(args), map_put(binds, head(vars), head(args)))
    }
}

/// Matches a tuple of concrete types `ctys` against pattern tuple `pats`.
// local
fn xae_t18b_match_pats(pats: Val, ctys: Val, binds: Val) -> Val {
    if (pats.is_none() && ctys.is_none()) {
        (true, binds)
    } else if (pats.is_none() || ctys.is_none()) {
        (None, binds)
    } else {
        let (ok, b1) = xae_t18b_match_pat(head(pats), head(ctys), binds);
        if al_truthy(&(ok)) {
            xae_t18b_match_pats(tail(pats), tail(ctys), b1)
        } else {
            (None, binds)
        }
    }
}

/// Finds the matching registered impl entry `(values key binds abinds)` for `(tname, ctys)` in `smap`.
// local
fn xae_t18b_find_impl_entry(tname: String, ctys: Val, smap: Val) -> Val {
    let hit = xae_t18b_find_in_pats(al_map_get_or(smap, string_to_symbol(concat("__impl_pats:", tname)), None), ctys);
    if (!hit.is_none()) {
        hit
    } else if (pairp(ctys) && tail(ctys).is_none() && symbolp(head(ctys)) && (!head(ctys).is_none())) {
        let rk = xae_trait_resolve_name(tname, string_downcase(head(ctys).to_string()), smap);
        if rk.is_none() {
            None
        } else {
            vec![
                rk,
                HashMap::new(),
                al_map_get_or(smap, string_to_symbol(concat("__impl_at:", tname, ":", rk)), HashMap::new())
            ]
        }
    } else if (pairp(ctys) && tail(ctys).is_none() && pairp(head(ctys)) && symbolp(head(head(ctys)))) {
        let hd = string_downcase(head(head(ctys)).to_string());
        let rk = xae_trait_resolve_name(tname, hd, smap);
        if rk.is_none() {
            None
        } else {
            vec![
                rk,
                HashMap::new(),
                al_map_get_or(smap, string_to_symbol(concat("__impl_at:", tname, ":", rk)), HashMap::new())
            ]
        }
    } else {
        None
    }
}

/// Scans `__impl_pats` entries for one matching `ctys`, returning `#(key binds abinds)` or nil.
// local
fn xae_t18b_find_in_pats(entries: Val, ctys: Val) -> Val {
    if (!pairp(entries)) {
        None
    } else {
        let e = head(entries);
        let (ok, b) = xae_t18b_match_pats(al_at(e, 1), ctys, HashMap::new());
        if al_truthy(&(ok)) {
            vec![al_at(e, 0), b, al_at(e, 3)]
        } else {
            xae_t18b_find_in_pats(tail(entries), ctys)
        }
    }
}

/// Resolves `Eff(tname, ctys)` as `(t . norm-eff-list)` when an impl matches, or `nil` when no impl exists.
pub fn xae_t18b_eff_of(tname: String, ctys: Val, smap: Val, depth: i64) -> Val {
    if (depth > 16) {
        None
    } else {
        let hit = xae_t18b_find_impl_entry(tname, ctys, smap);
        if hit.is_none() {
            None
        } else {
            let key = al_at(hit, 0);
            let tbinds = al_at(hit, 1);
            let ierec = smap.get(string_to_symbol(concat("__impl_eff:", tname, ":", key)));
            let want = xae_proper_list_len_loop(xae_t18b_trait_eps(tname, smap), 0);
            if ierec.is_none() {
                cons(true, xae_t18b_empty_eff_lists(want, None))
            } else if al_eq(al_at(ierec, 0), sym("conc")) {
                cons(true, al_at(ierec, 1))
            } else {
                let wcons = al_at(ierec, 3);
                let raw_ea = al_at(ierec, 4);
                let esub = xae_t18b_solve_par_esub(wcons, tbinds, smap, al_wrap((depth + 1)), HashMap::new());
                cons(true, xae_t18b_eval_eff_list(raw_ea, esub, None))
            }
        }
    }
}

/// Builds a list of `n` empty (`!pure`) normalized effect lists.
// local
fn xae_t18b_empty_eff_lists(n: i64, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xae_t18b_empty_eff_lists(al_wrap((n - 1)), cons(None, acc))
    }
}

/// Evaluates each effect argument in `eargs` under `esub` into normalized cap lists.
// local
fn xae_t18b_eval_eff_list(eargs: Val, esub: Val, acc: Val) -> Val {
    if (!pairp(eargs)) {
        reverse(acc)
    } else {
        xae_t18b_eval_eff_list(tail(eargs), esub, cons(xae_t18b_norm_eff(head(eargs), esub), acc))
    }
}

/// Solves determined effect parameters of a parameterized impl from its `:where` constraints via `xae-t18b-eff-of`.
// local
fn xae_t18b_solve_par_esub(wcons: Val, tbinds: Val, smap: Val, depth: i64, acc: Val) -> Val {
    if (!pairp(wcons)) {
        acc
    } else {
        let c = head(wcons);
        if (!(al_eq(al_at(c, 0), sym("trait")))) {
            xae_t18b_solve_par_esub(tail(wcons), tbinds, smap, depth, acc)
        } else {
            let (targs, eargs, _b) = xae_t18b_split_eff_args(al_at(c, 2));
            let tr = al_at(c, 1);
            let sub_targs = xae_t15_subst_many_list(targs, tbinds, None);
            let effs = xae_t18b_eff_of(tr, sub_targs, smap, depth);
            xae_t18b_solve_par_esub(tail(wcons), tbinds, smap, depth, (if effs.is_none() { acc } else { xae_t18b_bind_eff_vars(eargs, tail(effs), acc) }))
        }
    }
}

/// Unions resolved effect lists into `acc` for each bare effect variable in `eargs`.
// local
fn xae_t18b_bind_eff_vars(eargs: Val, effs: Val, acc: Val) -> Val {
    if ((!pairp(eargs)) || (!pairp(effs))) {
        acc
    } else {
        let ea = head(eargs);
        xae_t18b_bind_eff_vars(tail(eargs), tail(effs), if al_truthy(&(xae_t18b_eff_atom_p(ea))) {
            {
                let low = string_downcase(ea.to_string());
                let base = (&low[1..low.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                if ((base == "pure") || al_truthy(&(xae_cap_name_valid_p(base)))) {
                    acc
                } else {
                    map_put(acc, low, xae_t18b_insert_all(head(effs), al_map_get_or(acc, low, None)))
                }
            }
        } else {
            acc
        })
    }
}

/// Audits a parameterized or plain `impl` during `xae-xat-audit-top-form`, passing the impl's `effset` to its methods.
pub fn xae_t18b_audit_top_impl(args: Val, smap: Val) -> bool {
    if (!pairp(args)) {
        true
    } else {
        let isp = if al_truthy(&(xae_t15_impl_par_form_p(args))) {
            (!(al_truthy(&(xae_impl_plain_hdr_p(head(args), smap)))))
        } else {
            None
        };
        let items = (if al_truthy(&(isp)) { tail(tail(args)) } else { tail(args) });
        if al_truthy(&(isp)) {
            let (_tps, eps, _cns, _wc) = xae_parse_fn_tparams_loop(head(args), "impl", HashMap::new(), None, None, None);
            xae_t18b_audit_impl_defs(items, xae_tparam_set(eps, HashMap::new()), smap)
        } else {
            xae_t18b_audit_impl_defs(items, HashMap::new(), smap)
        }
    }
}

/// Audits each `(def ...)` inside an impl using the enclosing impl's `effset`.
// local
fn xae_t18b_audit_impl_defs(dfs: Val, effset: Val, smap: Val) -> bool {
    if (!pairp(dfs)) {
        true
    } else {
        let d = head(dfs);
        if (pairp(d) &&
            al_truthy(&(xae_impl_def_head_p(head(d)))) &&
            pairp(tail(d)) &&
            pairp(tail(tail(d))) &&
            pairp(tail(tail(tail(d))))) {
            let dargs = tail(d);
            let params = head(tail(dargs));
            let tpset = xae_implicit_tpset(smap);
            let after = tail(tail(dargs));
            let has_ret = xae_return_arrow_p(after);
            let rpair = if al_truthy(&(has_ret)) {
                xae_split_ret_refinement(head(tail(after)), smap, tpset)
            } else {
                cons(None, None)
            };
            let rty = (if al_truthy(&(has_ret)) { xae_xat_decl_tyname(head(rpair), tpset, smap) } else { "" });
            let after1 = (if al_truthy(&(has_ret)) { tail(tail(after)) } else { after });
            let rem = xae_split_defun_cap(after1, effset);
            let cinfo = xae_split_contracts_loop(rem, None, None, None);
            let reqs = append(xae_xat_param_preds(params, None), al_at(cinfo, 0));
            let ens = (if tail(rpair).is_none() { al_at(cinfo, 1) } else { cons(tail(rpair), al_at(cinfo, 1)) });
            let sh0 = xae_xat_shadow_params(params, HashMap::new(), tpset, smap);
            xae_xat_audit_def_parts(al_at(cinfo, 3), reqs, ens, al_at(cinfo, 2), sh0, rty, smap, true);
        } else {
            true;
        }
        xae_t18b_audit_impl_defs(tail(dfs), effset, smap)
    }
}

/// Fast-path gate: true only when the program mentions `dyn`, `pack-dyn`, or any effect-parameterized trait.
// local
fn xae_t18b_prog_needs_audit_p(forms: Val, smap: Val) -> bool {
    al_or(xae_t18b_smap_has_eff_trait_p(map_keys(smap)), || xae_t18b_forms_mention_dyn_p(forms))
}

/// Checks whether `smap` holds any `__trait_eff:*` key.
// local
fn xae_t18b_smap_has_eff_trait_p(ks: Val) -> bool {
    if (!pairp(ks)) {
        None
    } else if al_truthy(&(xae_str_pfx_p(head(ks).to_string(), "__trait_eff:"))) {
        true
    } else {
        xae_t18b_smap_has_eff_trait_p(tail(ks))
    }
}

/// Scans forms for any `dyn`, `pack-dyn`, or `|__struct_ dyn:...|` symbol (inside pairs or vectors).
// local
fn xae_t18b_forms_mention_dyn_p(x: Val) -> bool {
    if (symbolp(x) && (!x.is_none())) {
        let low = string_downcase(x.to_string());
        if (low == "dyn") {
            true
        } else {
            (if (low == "pack-dyn") { true } else { xae_str_pfx_p(low, "__struct_ dyn:") })
        }
    } else if vecp(x) {
        xae_t18b_vec_mention_dyn_p(x, 0, x.len())
    } else if pairp(x) {
        if (symbolp(head(x)) &&
            (!head(x).is_none()) &&
            al_truthy(&({
                let h = string_downcase(head(x).to_string());
                ((h == "quote") || (h == "quasiquote"))
            }))) {
            xae_t18b_has_forged_dyn_p(tail(x))
        } else {
            al_or(xae_t18b_forms_mention_dyn_p(head(x)), || xae_t18b_forms_mention_dyn_p(tail(x)))
        }
    } else {
        None
    }
}

/// Scans vector elements for `dyn`, `pack-dyn`, or `|__struct_ dyn:...|`.
// local
fn xae_t18b_vec_mention_dyn_p(v: Val, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else if al_truthy(&(xae_t18b_forms_mention_dyn_p(al_at(v, i)))) {
        true
    } else {
        xae_t18b_vec_mention_dyn_p(v, al_wrap((i + 1)), n)
    }
}

/// True when `x` (symbol, vector, or pair tree) contains a forged `|__struct_ dyn:...|` tag symbol.
pub fn xae_t18b_has_forged_dyn_p(x: Val) -> bool {
    if (symbolp(x) && (!x.is_none())) {
        xae_str_pfx_p(string_downcase(x.to_string()), "__struct_ dyn:")
    } else if vecp(x) {
        xae_t18b_vec_forged_dyn_p(x, 0, x.len())
    } else if pairp(x) {
        al_or(xae_t18b_has_forged_dyn_p(head(x)), || xae_t18b_has_forged_dyn_p(tail(x)))
    } else {
        None
    }
}

/// Scans vector elements for a forged `|__struct_ dyn:...|` tag symbol.
// local
fn xae_t18b_vec_forged_dyn_p(v: Val, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else if al_truthy(&(xae_t18b_has_forged_dyn_p(al_at(v, i)))) {
        true
    } else {
        xae_t18b_vec_forged_dyn_p(v, al_wrap((i + 1)), n)
    }
}

/// Collects function signatures, struct constructors/accessors, and ADT constructors into `#(smap fsigs sctors saccs)`.
// local
fn xae_t18b_collect_ctx(forms: Val, smap: Val) -> Val {
    xae_t18b_collect_ctx_loop(forms, smap, HashMap::new(), HashMap::new(), HashMap::new())
}

/// Spine loop populating static audit context maps from top-level forms.
// local
fn xae_t18b_collect_ctx_loop(forms: Val, smap: Val, fsigs: Val, sctors: Val, saccs: Val) -> Val {
    if (!pairp(forms)) {
        vec![smap, fsigs, sctors, saccs, None]
    } else {
        let f = head(forms);
        let h = if (pairp(f) && symbolp(head(f)) && (!head(f).is_none())) {
            string_downcase(head(f).to_string())
        } else {
            ""
        };
        if (h == "progn") {
            xae_t18b_collect_ctx_loop(append(tail(f), tail(forms)), smap, fsigs, sctors, saccs)
        } else if (((h == "struct") || (h == "defstruct")) && pairp(tail(f))) {
            let hi = xae_parse_type_hdr(head(tail(f)), "Struct error");
            let sn = al_at(hi, 0);
            let tps = al_at(hi, 2);
            let mp = xae_split_mod_prefix(sn);
            let mk = concat(head(mp), "make-", tail(mp));
            let rfs = xae_defstruct_raw_fields(tail(tail(f)), xae_tparam_set(tps, HashMap::new()), smap);
            let ftys = xae_t18b_struct_ftys(rfs, None);
            let sa2 = xae_t18b_add_struct_accs(sn, tps, rfs, saccs);
            xae_t18b_collect_ctx_loop(tail(forms), smap, fsigs, map_put(sctors, mk, vec![sn, tps, ftys]), sa2)
        } else if ((h == "data") && pairp(tail(f))) {
            let hi = xae_parse_type_hdr(head(tail(f)), "Data error");
            let dn = al_at(hi, 0);
            let tps = al_at(hi, 2);
            let sc2 = xae_t18b_add_data_ctors(tail(tail(f)), dn, tps, sctors);
            xae_t18b_collect_ctx_loop(tail(forms), smap, fsigs, sc2, saccs)
        } else if (al_truthy(&(xae_impl_def_head_p((if pairp(f) { head(f) } else { None })))) &&
            pairp(tail(f)) &&
            pairp(tail(tail(f)))) {
            let hi = xae_parse_fn_hdr(head(tail(f)));
            let fnm = string_downcase((al_at(hi, 0)).to_string());
            let ptys = xae_t15_param_tys(nth(2, f), None);
            let after = tail(tail(tail(f)));
            let rty = (if al_truthy(&(xae_return_arrow_p(after))) { head(tail(after)) } else { None });
            xae_t18b_collect_ctx_loop(tail(forms), smap, map_put(fsigs, fnm, vec![fnm, al_at(hi, 1), al_at(hi, 3), ptys, rty, al_at(hi, 5), al_vec_get_or(hi, 6, None)]), sctors, saccs)
        } else {
            xae_t18b_collect_ctx_loop(tail(forms), smap, fsigs, sctors, saccs)
        }
    }
}

/// Extracts raw field types (defaulting untyped fields to `nil`) from normalized struct raw fields.
// local
fn xae_t18b_struct_ftys(rfs: Val, acc: Val) -> Val {
    if (!pairp(rfs)) {
        reverse(acc)
    } else {
        let f = head(rfs);
        xae_t18b_struct_ftys(tail(rfs), cons((if (pairp(f) && pairp(tail(f))) { head(tail(f)) } else { None }), acc))
    }
}

/// Registers struct field accessors `<sn>-<field>` -> `#(sn tps fty)` in `saccs`.
// local
fn xae_t18b_add_struct_accs(sn: String, tps: Val, rfs: Val, acc: Val) -> Val {
    if (!pairp(rfs)) {
        acc
    } else {
        let f = head(rfs);
        let fnm = (if pairp(f) { string_downcase(head(f).to_string()) } else { string_downcase(f.to_string()) });
        let fty = (if (pairp(f) && pairp(tail(f))) { head(tail(f)) } else { None });
        xae_t18b_add_struct_accs(sn, tps, tail(rfs), (if fty.is_none() { acc } else { map_put(acc, concat(sn, "-", fnm), vec![sn, tps, fty]) }))
    }
}

/// Registers ADT variant constructors into `sctors`.
// local
fn xae_t18b_add_data_ctors(vs: Val, dn: String, tps: Val, acc: Val) -> Val {
    if (!pairp(vs)) {
        acc
    } else {
        let v = head(vs);
        if (symbolp(v) && (!v.is_none())) {
            xae_t18b_add_data_ctors(tail(vs), dn, tps, map_put(acc, string_downcase(v.to_string()), vec![dn, tps, None]))
        } else if (pairp(v) && symbolp(head(v)) && (!head(v).is_none())) {
            let ftys = xae_t18b_struct_ftys(tail(v), None);
            xae_t18b_add_data_ctors(tail(vs), dn, tps, map_put(acc, string_downcase(head(v).to_string()), vec![dn, tps, ftys]))
        } else {
            xae_t18b_add_data_ctors(tail(vs), dn, tps, acc)
        }
    }
}

/// Walks any surface type expression and validates every nested `(dyn ...)` against loaded traits in `smap`.
// local
fn xae_t18b_audit_ty_expr(texpr: Val, smap: Val, tpset: Val, effset: Val) -> bool {
    if (!pairp(texpr)) {
        true
    } else if al_truthy(&(xae_t18b_dyn_form_p(texpr))) {
        xae_t18b_validate_dyn_type(tail(texpr), smap, tpset, effset);
        let sp = xae_t18b_try_parse_dyn_spec(head(tail(texpr)));
        if sp.is_none() {
            true
        } else {
            xae_t18b_audit_abind_tys(al_at(sp, 2), smap, tpset, effset)
        }
    } else if al_truthy(&(xae_t12_quote_type_p(texpr))) {
        true
    } else {
        xae_t18b_audit_ty_list(texpr, smap, tpset, effset)
    }
}

/// Walks a list of type subexpressions checking nested `(dyn ...)` forms.
// local
fn xae_t18b_audit_ty_list(xs: Val, smap: Val, tpset: Val, effset: Val) -> bool {
    if (!pairp(xs)) {
        true
    } else {
        xae_t18b_audit_ty_expr(head(xs), smap, tpset, effset);
        xae_t18b_audit_ty_list(tail(xs), smap, tpset, effset)
    }
}

/// Walks bound types in `abinds` for nested `(dyn ...)` checks.
// local
fn xae_t18b_audit_abind_tys(abinds: Val, smap: Val, tpset: Val, effset: Val) -> bool {
    if (!pairp(abinds)) {
        true
    } else {
        xae_t18b_audit_ty_expr(tail(head(abinds)), smap, tpset, effset);
        xae_t18b_audit_abind_tys(tail(abinds), smap, tpset, effset)
    }
}

/// Infers a conservative raw surface type for expression `e` under `env`, `tpset`, and audit `ctx`.
pub fn xae_t18b_infer_ty(e: Val, env: Val, tpset: Val, ctx: Val) -> Val {
    if e.is_none() {
        None
    } else if al_eq(e, true) {
        sym("bool")
    } else if stringp(e) {
        sym("str")
    } else if f64p(e) {
        sym("f64")
    } else if numberp(e) {
        if al_truthy(&(xae_fix61p(e))) {
            sym("i64")
        } else {
            sym("int")
        }
    } else if symbolp(e) {
        al_map_get_or(env, string_downcase(e.to_string()), None)
    } else if (pairp(e) && al_truthy(&(xae_case_proper_p(e))) && symbolp(head(e)) && (!head(e).is_none())) {
        xae_t18b_infer_call(string_downcase(head(e).to_string()), tail(e), env, tpset, ctx)
    } else {
        None
    }
}

/// Joins two branch types, preserving an `(or ...)` union whenever either branch carries a `(dyn Trait)` type so
/// opacity checks still see dyn values flowing through mixed-type conditionals.
// local
fn xae_t18b_join_dyn(t1: Val, t2: Val, smap: Val, tpset: Val) -> Val {
    if ((!t1.is_none()) &&
        (!t2.is_none()) &&
        (string_downcase(xae_format_sexp(t1)) == string_downcase(xae_format_sexp(t2)))) {
        t1
    } else if ((!((xae_t18b_dyn_trait_in(t1, smap, tpset, 0)).is_none())) ||
        (!((xae_t18b_dyn_trait_in(t2, smap, tpset, 0)).is_none()))) {
        vec![
            sym("or"),
            (if t1.is_none() { sym("any") } else { t1 }),
            (if t2.is_none() { sym("any") } else { t2 })
        ]
    } else {
        None
    }
}

/// Infers the shared raw surface type of an exhaustive `cond` under `xae-t18b-infer-ty`, keeping dyn unions.
// local
fn xae_t18b_infer_cond(cls: Val, env: Val, tpset: Val, ctx: Val, first: Val) -> Val {
    if (!pairp(cls)) {
        None
    } else {
        let cl = head(cls);
        let rem = tail(cls);
        if (!(pairp(cl) && al_truthy(&(xae_case_proper_p(cl))) && pairp(tail(cl)))) {
            None
        } else {
            let ty = xae_t18b_infer_seq(tail(cl), env, tpset, ctx);
            let acc = (if first.is_none() { ty } else { xae_t18b_join_dyn(first, ty, al_at(ctx, 0), tpset) });
            if acc.is_none() {
                None
            } else if rem.is_none() {
                if (symbolp(head(cl)) &&
                    (!head(cl).is_none()) &&
                    al_truthy(&({
                        let s = string_downcase(head(cl).to_string());
                        (((s == "t") || (s == "else")) && (!env.contains_key(s)))
                    }))) {
                    acc
                } else if (!((xae_t18b_dyn_trait_in(acc, al_at(ctx, 0), tpset, 0)).is_none())) {
                    vec![sym("?"), acc]
                } else {
                    None
                }
            } else {
                xae_t18b_infer_cond(rem, env, tpset, ctx, acc)
            }
        }
    }
}

/// Infers the shared raw surface type of a `match` under `xae-t18b-infer-ty`, keeping dyn unions.
// local
fn xae_t18b_infer_match(cls: Val, env: Val, tpset: Val, ctx: Val, first: Val) -> Val {
    if (!pairp(cls)) {
        first
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xae_case_proper_p(cl))) && pairp(tail(cl)))) {
            None
        } else {
            let env2 = xae_t18b_shadow_pat(head(cl), env);
            let rest = tail(cl);
            let body = if (pairp(rest) &&
                    symbolp(head(rest)) &&
                    (!head(rest).is_none()) &&
                    (string_downcase(head(rest).to_string()) == ":when") &&
                    pairp(tail(rest))) {
                tail(tail(rest))
            } else {
                rest
            };
            let ty = xae_t18b_infer_seq(body, env2, tpset, ctx);
            let acc = (if first.is_none() { ty } else { xae_t18b_join_dyn(first, ty, al_at(ctx, 0), tpset) });
            if acc.is_none() {
                None
            } else {
                xae_t18b_infer_match(tail(cls), env, tpset, ctx, acc)
            }
        }
    }
}

/// Infers the joined raw surface type of a `case` form under `xae-t18b-infer-ty`, keeping dyn unions.
// local
fn xae_t18b_infer_case(cls: Val, env: Val, tpset: Val, ctx: Val, first: Val) -> Val {
    if (!pairp(cls)) {
        first
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xae_case_proper_p(cl))) && pairp(tail(cl)))) {
            None
        } else {
            let ty = xae_t18b_infer_seq(tail(cl), env, tpset, ctx);
            let acc = (if first.is_none() { ty } else { xae_t18b_join_dyn(first, ty, al_at(ctx, 0), tpset) });
            if acc.is_none() {
                None
            } else {
                xae_t18b_infer_case(tail(cls), env, tpset, ctx, acc)
            }
        }
    }
}

/// Infers the raw surface type of a call or special form for `pack-dyn` and `:where` auditing.
// local
fn xae_t18b_infer_call(h: String, args: Val, env: Val, tpset: Val, ctx: Val) -> Val {
    let smap = al_at(ctx, 0);
    if (h == "quote") {
        if (!pairp(args)) {
            None
        } else if al_eq(head(args), true) {
            sym("bool")
        } else if (symbolp(head(args)) && (!head(args).is_none())) {
            sym("sym")
        } else if f64p(head(args)) {
            sym("f64")
        } else if stringp(head(args)) {
            sym("str")
        } else if (numberp(head(args)) && al_truthy(&(xae_fix61p(head(args))))) {
            sym("i64")
        } else {
            None
        }
    } else if ((h == "pack-dyn") && pairp(args)) {
        vec![sym("dyn"), head(args)]
    } else if ((h == "let") || (h == "let*") || (h == "par-let")) {
        if pairp(args) {
            xae_t18b_infer_seq(tail(args), xae_t18b_bind_let_env(head(args), env, env, (h == "let*"), tpset, ctx), tpset, ctx)
        } else {
            None
        }
    } else if ((h == "progn") || (h == "with-arena") || (h == "catch-return")) {
        xae_t18b_infer_seq(args, env, tpset, ctx)
    } else if ((h == "if") && (xae_proper_list_len_loop(args, 0) == 3)) {
        let t1 = xae_t18b_infer_ty(head(tail(args)), env, tpset, ctx);
        let t2 = xae_t18b_infer_ty(nth(2, args), env, tpset, ctx);
        if ((!t1.is_none()) && (nth(2, args)).is_none()) {
            vec![sym("?"), t1]
        } else if (head(tail(args)).is_none() && (!t2.is_none())) {
            vec![sym("?"), t2]
        } else {
            xae_t18b_join_dyn(t1, t2, smap, tpset)
        }
    } else if ((h == "if") && (xae_proper_list_len_loop(args, 0) == 2)) {
        let t1 = xae_t18b_infer_ty(head(tail(args)), env, tpset, ctx);
        if (!((xae_t18b_dyn_trait_in(t1, smap, tpset, 0)).is_none())) {
            vec![sym("?"), t1]
        } else {
            None
        }
    } else if (h == "cond") {
        xae_t18b_infer_cond(args, env, tpset, ctx, None)
    } else if ((h == "case") && pairp(args) && pairp(tail(args))) {
        xae_t18b_infer_case(tail(args), env, tpset, ctx, None)
    } else if ((h == "match") && pairp(args) && pairp(tail(args))) {
        xae_t18b_infer_match(tail(args), env, tpset, ctx, None)
    } else if ((h == "car") ||
        (h == "first") ||
        (h == "list-head-or") ||
        (h == "cadr") ||
        (h == "cdr") ||
        (h == "rest") ||
        (h == "cddr") ||
        (h == "at") ||
        (h == "vec-ref") ||
        (h == "vec-get-or") ||
        (h == "elt") ||
        (h == "nth") ||
        (h == "pvec-ref") ||
        (h == "pvec-get") ||
        (h == "pvec-get-or") ||
        (h == "get") ||
        (h == "map-get") ||
        (h == "get-or") ||
        (h == "map-get-or") ||
        (h == "vec-set") ||
        (h == "pvec-set") ||
        (h == "pvec-push") ||
        (h == "put") ||
        (h == "map-put")) {
        if env.contains_key(h) {
            None
        } else {
            xae_t18b_infer_coll(h, args, env, tpset, ctx)
        }
    } else if env.contains_key(h) {
        None
    } else if (al_at(ctx, 2)).contains_key(h) {
        xae_t18b_infer_ctor((al_at(ctx, 2)).get(h), args, env, tpset, ctx)
    } else if (al_at(ctx, 3)).contains_key(h) {
        xae_t18b_infer_acc((al_at(ctx, 3)).get(h), args, env, tpset, ctx)
    } else if (al_at(ctx, 1)).contains_key(h) {
        xae_t18b_infer_fn_call((al_at(ctx, 1)).get(h), args, env, tpset, ctx)
    } else {
        xae_t18b_infer_bi(h, args, env, tpset, ctx)
    }
}

/// Result type of an unshadowed builtin call, the table of the compiler's `xa-tr-builtin-ty` (trait Pass B), so a
/// `pack-dyn` operand such as `(+ n 1)` or `(< a b)` (one a macro template often splices in) resolves the same
/// receiver in both engines; nil for any other builtin.
// local
fn xae_t18b_infer_bi(h: String, args: Val, env: Val, tpset: Val, ctx: Val) -> Val {
    if (xae_str_index(h, vec!["len", "fx+", "fx-", "fx*", "fx/", "string-find", "int", "byte"], 0) >= 0) {
        sym("i64")
    } else if (xae_str_index(h, vec!["cat", "str", "sub", "string-downcase", "string-upcase", "format-sexp"], 0) >= 0) {
        sym("str")
    } else if (h == "sym") {
        sym("sym")
    } else if (xae_str_index(
        h,
        vec![
            "null",
            "pairp",
            "vecp",
            "mapp",
            "numberp",
            "stringp",
            "symbolp",
            "f64p",
            "not",
            "equal",
            "eq",
            "<",
            ">",
            "<=",
            ">=",
            "=",
            "fx<",
            "fx>",
            "fx<=",
            "fx>=",
            "fx=",
            "f64<",
            "f64>",
            "f64="
        ],
        0
    ) >= 0) {
        sym("bool")
    } else if (xae_str_index(h, vec!["f64+", "f64-", "f64*", "f64/", "float"], 0) >= 0) {
        sym("f64")
    } else if (h == "list") {
        xae_t18b_uniform_list_ty(xae_t18b_infer_list(args, env, tpset, ctx, None), None)
    } else if (xae_str_index(h, vec!["+", "-", "*"], 0) >= 0) {
        let tys = xae_t18b_infer_list(args, env, tpset, ctx, None);
        if al_truthy(&(xae_t18b_all_named_p(tys, "i64"))) {
            sym("i64")
        } else if al_truthy(&(xae_t18b_all_named_p(tys, "f64"))) {
            sym("f64")
        } else {
            None
        }
    } else {
        None
    }
}

/// True when every inferred type of `tys` is the named type `want` (case-insensitive), as `xa-tr-all-ty-p`.
// local
fn xae_t18b_all_named_p(tys: Val, want: String) -> bool {
    if tys.is_none() {
        true
    } else if (symbolp(head(tys)) &&
        (!head(tys).is_none()) &&
        (string_downcase(head(tys).to_string()) == want)) {
        xae_t18b_all_named_p(tail(tys), want)
    } else {
        None
    }
}

/// `(list T)` when every element type of `tys` is known and they all agree, else nil, as `xa-tr-uniform-ty`.
// local
fn xae_t18b_uniform_list_ty(tys: Val, first: Val) -> Val {
    if tys.is_none() {
        if first.is_none() {
            None
        } else {
            vec![sym("list"), first]
        }
    } else if head(tys).is_none() {
        None
    } else if first.is_none() {
        xae_t18b_uniform_list_ty(tail(tys), head(tys))
    } else if (string_downcase(xae_format_sexp(head(tys))) == string_downcase(xae_format_sexp(first))) {
        xae_t18b_uniform_list_ty(tail(tys), first)
    } else {
        None
    }
}

/// Looks up the field type of keyword `klow` in a parsed `(record ...)` field list, wrapping optional fields when `wrap-opt`.
pub fn xae_t18b_rec_fty(fields: Val, klow: String, wrap_opt: bool) -> Val {
    if (!pairp(fields)) {
        None
    } else if (al_at(head(fields), 0) == klow) {
        if (al_truthy(&(wrap_opt)) && al_truthy(&(al_at(head(fields), 1)))) {
            vec![sym("?"), al_at(head(fields), 2)]
        } else {
            al_at(head(fields), 2)
        }
    } else {
        xae_t18b_rec_fty(tail(fields), klow, wrap_opt)
    }
}

/// Extracts a lowercase keyword string from a literal `':k` or `:k` expression, or "".
// local
fn xae_t18b_lit_kw(e: Val) -> String {
    let k = if (pairp(e) &&
            symbolp(head(e)) &&
            (string_downcase(head(e).to_string()) == "quote") &&
            pairp(tail(e)) &&
            tail(tail(e)).is_none()) {
        head(tail(e))
    } else {
        e
    };
    if (symbolp(k) && (!k.is_none()) && al_truthy(&(xae_t15_kw_sym_p(string_downcase(k.to_string()))))) {
        string_downcase(k.to_string())
    } else {
        ""
    }
}

/// Infers element/container result type for standard collection read/update builtins after expanding aliases.
// local
fn xae_t18b_infer_coll(h: String, args: Val, env: Val, tpset: Val, ctx: Val) -> Val {
    if (!pairp(args)) {
        None
    } else {
        let ct0 = xae_t18b_infer_ty(head(args), env, tpset, ctx);
        let ct = if ct0.is_none() {
            None
        } else {
            xae_expand_type(ct0, al_at(ctx, 0), tpset, HashMap::new(), HashMap::new())
        };
        let ch = if (pairp(ct) && symbolp(head(ct)) && (!head(ct).is_none())) {
            xae_unbang_type_str(head(ct))
        } else {
            ""
        };
        if ct.is_none() {
            None
        } else if ((h == "car") || (h == "first") || (h == "list-head-or") || (h == "cadr")) {
            if (((ch == "list") || (ch == "pair")) && pairp(tail(ct))) {
                head(tail(ct))
            } else {
                None
            }
        } else if ((h == "cdr") || (h == "rest") || (h == "cddr")) {
            if (ch == "list") {
                ct
            } else if ((ch == "pair") && pairp(tail(tail(ct)))) {
                nth(2, ct)
            } else {
                None
            }
        } else if ((h == "at") ||
            (h == "vec-ref") ||
            (h == "vec-get-or") ||
            (h == "elt") ||
            (h == "nth") ||
            (h == "pvec-ref") ||
            (h == "pvec-get") ||
            (h == "pvec-get-or")) {
            if (((ch == "vec") || (ch == "vector") || (ch == "pvec") || (ch == "list")) && pairp(tail(ct))) {
                head(tail(ct))
            } else if (((ch == "tuple") || (ch == "pair")) &&
                pairp(tail(args)) &&
                al_truthy(&(integerp(head(tail(args))))) &&
                (head(tail(args)) >= 0)) {
                let slots = tail(ct);
                if (head(tail(args)) < xae_proper_list_len_loop(slots, 0)) {
                    nth(head(tail(args)), slots)
                } else {
                    None
                }
            } else {
                None
            }
        } else if ((h == "get") || (h == "map-get") || (h == "get-or") || (h == "map-get-or")) {
            let is_or = ((h == "get-or") || (h == "map-get-or"));
            if ((ch == "map") && pairp(tail(tail(ct)))) {
                if al_truthy(&(is_or)) {
                    nth(2, ct)
                } else {
                    vec![sym("?"), nth(2, ct)]
                }
            } else if (al_truthy(&(xae_t15_record_head_p(ch))) && pairp(tail(args))) {
                let kw = xae_t18b_lit_kw(head(tail(args)));
                if (kw == "") {
                    None
                } else {
                    xae_t18b_rec_fty(al_at(xae_t15_parse_record(ct), 1), kw, (!al_truthy(&(is_or))))
                }
            } else {
                None
            }
        } else if ((h == "vec-set") ||
            (h == "pvec-set") ||
            (h == "pvec-push") ||
            (h == "put") ||
            (h == "map-put")) {
            ct0
        } else {
            None
        }
    }
}

// local
fn xae_t18b_infer_ctor(crec: Val, args: Val, env: Val, tpset: Val, ctx: Val) -> Val {
    let sn = al_at(crec, 0);
    let tps = al_at(crec, 1);
    let ftys = al_at(crec, 2);
    if tps.is_none() {
        string_to_symbol(sn)
    } else {
        let ctpset = xae_tparam_set(tps, HashMap::new());
        let atys = xae_t18b_infer_list(args, env, tpset, ctx, None);
        let (ok, b) = xae_t15_match_ty_list(ftys, atys, ctpset, al_at(ctx, 0), HashMap::new());
        if (al_truthy(&(ok)) && al_truthy(&(xae_t12s_subset_map_p(tps, b)))) {
            cons(string_to_symbol(sn), xae_t18b_lookup_tps(tps, b, None))
        } else {
            None
        }
    }
}

/// Infers the field type of a struct accessor call `(Box-v b)`.
// local
fn xae_t18b_infer_acc(arec: Val, args: Val, env: Val, tpset: Val, ctx: Val) -> Val {
    if (!(pairp(args) && tail(args).is_none())) {
        None
    } else {
        let sn = al_at(arec, 0);
        let tps = al_at(arec, 1);
        let fty = al_at(arec, 2);
        if tps.is_none() {
            fty
        } else {
            let vt = xae_t18b_infer_ty(head(args), env, tpset, ctx);
            if (pairp(vt) &&
                symbolp(head(vt)) &&
                (string_downcase(head(vt).to_string()) == sn) &&
                (xae_proper_list_len_loop(tail(vt), 0) == xae_proper_list_len_loop(tps, 0))) {
                xae_t15_subst_many(fty, xae_t18b_zip_binds(tps, tail(vt), HashMap::new()))
            } else {
                None
            }
        }
    }
}

/// Infers the return type of a call to a top-level typed `def`.
// local
fn xae_t18b_infer_fn_call(sig: Val, args: Val, env: Val, tpset: Val, ctx: Val) -> Val {
    let tps = al_at(sig, 1);
    let rty = al_at(sig, 4);
    if rty.is_none() {
        None
    } else if tps.is_none() {
        rty
    } else {
        let ftpset = xae_tparam_set(tps, HashMap::new());
        let atys = xae_t18b_infer_list(args, env, tpset, ctx, None);
        let (ok, b) = xae_t15_match_ty_list(al_at(sig, 3), atys, ftpset, al_at(ctx, 0), HashMap::new());
        if (al_truthy(&(ok)) && al_truthy(&(xae_t12s_subset_map_p(tps, b)))) {
            xae_t15_subst_many(rty, b)
        } else {
            None
        }
    }
}

/// Looks up each type parameter in `b`, preserving order.
// local
fn xae_t18b_lookup_tps(tps: Val, b: Val, acc: Val) -> Val {
    if (!pairp(tps)) {
        reverse(acc)
    } else {
        xae_t18b_lookup_tps(tail(tps), b, cons(b.get(head(tps)), acc))
    }
}

/// Infers raw types across an argument list.
// local
fn xae_t18b_infer_list(es: Val, env: Val, tpset: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(es)) {
        reverse(acc)
    } else {
        xae_t18b_infer_list(tail(es), env, tpset, ctx, cons(xae_t18b_infer_ty(head(es), env, tpset, ctx), acc))
    }
}

/// Infers the type of the last expression in a sequence.
// local
fn xae_t18b_infer_seq(es: Val, env: Val, tpset: Val, ctx: Val) -> Val {
    if (!pairp(es)) {
        None
    } else if tail(es).is_none() {
        xae_t18b_infer_ty(head(es), env, tpset, ctx)
    } else {
        xae_t18b_infer_seq(tail(es), env, tpset, ctx)
    }
}

/// Extends `env` with raw types from `let`/`let*`/`par-let` bindings.
// local
fn xae_t18b_bind_let_env(bnds: Val, outer: Val, cur: Val, is_star: bool, tpset: Val, ctx: Val) -> Val {
    if (!pairp(bnds)) {
        cur
    } else {
        let b = head(bnds);
        let renv = (if al_truthy(&(is_star)) { cur } else { outer });
        if (!(pairp(b) && pairp(tail(b)))) {
            xae_t18b_bind_let_env(tail(bnds), outer, cur, is_star, tpset, ctx)
        } else {
            let lhs = head(b);
            if (pairp(lhs) && symbolp(head(lhs)) && (!head(lhs).is_none()) && pairp(tail(lhs))) {
                xae_t18b_bind_let_env(tail(bnds), outer, map_put(cur, string_downcase(head(lhs).to_string()), head(tail(lhs))), is_star, tpset, ctx)
            } else if (symbolp(lhs) && (!lhs.is_none())) {
                xae_t18b_bind_let_env(tail(bnds), outer, map_put(cur, string_downcase(lhs.to_string()), xae_t18b_infer_ty(head(tail(b)), renv, tpset, ctx)), is_star, tpset, ctx)
            } else {
                xae_t18b_bind_let_env(tail(bnds), outer, cur, is_star, tpset, ctx)
            }
        }
    }
}

/// Extends `env` with parameter types from a `((x T) ...)` parameter list (untyped params shadow with `nil`).
// local
fn xae_t18b_bind_params_env(ps: Val, env: Val) -> Val {
    if (!pairp(ps)) {
        env
    } else {
        let p = head(ps);
        if (pairp(p) && symbolp(head(p)) && (!head(p).is_none()) && pairp(tail(p))) {
            xae_t18b_bind_params_env(tail(ps), map_put(env, string_downcase(head(p).to_string()), head(tail(p))))
        } else if (symbolp(p) && (!p.is_none())) {
            xae_t18b_bind_params_env(tail(ps), map_put(env, string_downcase(p.to_string()), None))
        } else {
            xae_t18b_bind_params_env(tail(ps), env)
        }
    }
}

/// Checks whether generic type variable `tp` is constrained by trait `want-tr` (directly or via supertrait).
// local
fn xae_t18b_tp_has_trait_p(tp: String, want_tr: String, cns: Val, wcons: Val, smap: Val) -> bool {
    al_or(
        xae_t18b_traits_cover_p(xae_tcon_traits_of(cns, tp), want_tr, smap, 0),
        || xae_t18b_wcons_cover_p(wcons, tp, want_tr, smap)
    )
}

/// True when any trait in `trs` equals `want` or inherits `want` as a supertrait.
// local
fn xae_t18b_traits_cover_p(trs: Val, want: String, smap: Val, depth: i64) -> bool {
    if ((!pairp(trs)) || (depth > 16)) {
        None
    } else if (head(trs) == want) {
        true
    } else {
        let trec = xae_lookup_trait(head(trs), smap);
        let sups = (if trec.is_none() { None } else { al_at(trec, 3) });
        if al_truthy(&(xae_t18b_traits_cover_p(sups, want, smap, al_wrap((depth + 1))))) {
            true
        } else {
            xae_t18b_traits_cover_p(tail(trs), want, smap, depth)
        }
    }
}

/// True when any `:where` trait constraint on bare `tp` covers `want-tr`.
// local
fn xae_t18b_wcons_cover_p(wcons: Val, tp: String, want_tr: String, smap: Val) -> bool {
    if (!pairp(wcons)) {
        None
    } else {
        let c = head(wcons);
        if (al_eq(al_at(c, 0), sym("trait")) &&
            al_truthy(&({
                let ta = xae_t18b_strip_eff_args(al_at(c, 2));
                (
                    pairp(ta) &&
                    (tail(ta).is_none() && (symbolp(head(ta)) && (string_downcase(head(ta).to_string()) == tp)))
                )
            })) &&
            al_truthy(&(xae_t18b_traits_cover_p(vec![al_at(c, 1)], want_tr, smap, 0)))) {
            true
        } else {
            xae_t18b_wcons_cover_p(tail(wcons), tp, want_tr, smap)
        }
    }
}

/// Finds concrete `:where (tname tp E ...)` effect args for generic type variable `tp`, or nil if none.
// local
fn xae_t18b_wcon_effs_of(wcons: Val, tp: String, tname: String) -> Val {
    if (!pairp(wcons)) {
        None
    } else {
        let c = head(wcons);
        if (al_eq(al_at(c, 0), sym("trait")) && (al_at(c, 1) == tname)) {
            let (ta, ea, _b) = xae_t18b_split_eff_args(al_at(c, 2));
            if (pairp(ta) &&
                tail(ta).is_none() &&
                symbolp(head(ta)) &&
                (string_downcase(head(ta).to_string()) == tp)) {
                cons(true, ea)
            } else {
                xae_t18b_wcon_effs_of(tail(wcons), tp, tname)
            }
        } else {
            xae_t18b_wcon_effs_of(tail(wcons), tp, tname)
        }
    }
}

/// Checks static `pack-dyn` rules (known receiver type, impl existence, effect variance, assoc type equality).
// local
fn xae_t18b_audit_pack_dyn(args: Val, env: Val, tpset: Val, effset: Val, cns: Val, wcons: Val, ctx: Val) -> bool {
    if (!(pairp(args) && pairp(tail(args)) && tail(tail(args)).is_none())) {
        xae_raise("Type error: pack-dyn expects (pack-dyn dyn-spec expr)")
    } else {
        let smap = al_at(ctx, 0);
        let spec = head(args);
        let sp = xae_t18b_parse_dyn_spec(spec);
        let tname = al_at(sp, 0);
        let eargs = al_at(sp, 1);
        let abinds = al_at(sp, 2);
        let _kt = if (xae_lookup_trait(tname, smap)).is_none() {
            xae_raise(concat("Type error: unknown trait ", tname, " in a dyn type"))
        } else {
            true
        };
        let _vd = xae_t18b_validate_dyn_type(vec![spec], smap, tpset, effset);
        let _ea = xae_t18b_audit_expr(head(tail(args)), env, tpset, effset, cns, wcons, ctx);
        let cty0 = xae_t18b_infer_ty(head(tail(args)), env, tpset, ctx);
        if (cty0.is_none() || (symbolp(cty0) && (string_downcase(cty0.to_string()) == "any"))) {
            xae_raise(concat("Type error: pack-dyn needs a statically known receiver type for trait ", tname, "; annotate the operand"))
        } else {
            let cty = xae_expand_type(cty0, smap, tpset, HashMap::new(), HashMap::new());
            if (symbolp(cty) && tpset.contains_key(string_downcase(cty.to_string()))) {
                let tp = string_downcase(cty.to_string());
                if (!(al_truthy(&(xae_t18b_tp_has_trait_p(tp, tname, cns, wcons, smap))))) {
                    xae_raise(concat("Type error: type ", tp, " does not implement trait ", tname))
                } else {
                    let wres = xae_t18b_wcon_effs_of(wcons, tp, tname);
                    if wres.is_none() {
                        true
                    } else {
                        let eps = xae_t18b_trait_eps(tname, smap);
                        let vars = xae_t18b_trait_vars(tname, smap);
                        let want = xae_proper_list_len_loop(eps, 0);
                        let gnfs = xae_t18b_norm_eff_list(xae_t18b_pad_effs(tail(wres), want), None);
                        let req = xae_t18b_pad_effs(eargs, want);
                        let spec_str = string_downcase(xae_format_sexp(vec![sym("dyn"), spec]));
                        xae_t18b_chk_pack_effs_loop(eps, vars, gnfs, req, tname, tp, spec_str)
                    }
                }
            } else {
                xae_t18b_chk_pack_conc(tname, spec, eargs, abinds, cty, smap)
            }
        }
    }
}

/// Checks concrete receiver type `cty` against `(dyn spec)`: impls (incl. supers), effect variance, and assoc types.
// local
fn xae_t18b_chk_pack_conc(tname: String, spec: Val, eargs: Val, abinds: Val, cty: Val, smap: Val) -> bool {
    let cstr = string_downcase(xae_format_sexp(cty));
    let spec_str = string_downcase(xae_format_sexp(vec![sym("dyn"), spec]));
    let eps = xae_t18b_trait_eps(tname, smap);
    let vars = xae_t18b_trait_vars(tname, smap);
    let padded = xae_t18b_pad_effs(eargs, xae_proper_list_len_loop(eps, 0));
    let effs = xae_t18b_eff_of(tname, vec![cty], smap, 0);
    if effs.is_none() {
        xae_raise(concat("Type error: type ", cstr, " does not implement trait ", tname))
    } else {
        xae_t18b_chk_pack_effs_loop(eps, vars, tail(effs), padded, tname, cstr, spec_str);
        xae_t18b_chk_pack_supers(xae_t18b_dfs_traits(tname, smap), cty, cstr, smap);
        xae_t18b_chk_pack_assocs(abinds, xae_t18b_all_dyn_assocs(tname, smap), tname, cty, cstr, spec_str, smap)
    }
}

/// Checks that concrete type `cty` implements every supertrait in `trs`.
// local
fn xae_t18b_chk_pack_supers(trs: Val, cty: Val, cstr: String, smap: Val) -> bool {
    if (!pairp(trs)) {
        true
    } else if (xae_t18b_find_impl_entry(head(trs), vec![cty], smap)).is_none() {
        xae_raise(concat("Type error: type ", cstr, " does not implement trait ", head(trs)))
    } else {
        xae_t18b_chk_pack_supers(tail(trs), cty, cstr, smap)
    }
}

/// Checks every `(= (A) T)` binding in `abinds` matches `cty`'s impl binding for `A`.
// local
fn xae_t18b_chk_pack_assocs(abinds: Val, amap: Val, tname: String, cty: Val, cstr: String, spec_str: String, smap: Val) -> bool {
    if (!pairp(abinds)) {
        true
    } else {
        let anm = head(head(abinds));
        let req_ty = xae_expand_type(tail(head(abinds)), smap, HashMap::new(), HashMap::new(), HashMap::new());
        let otr = al_map_get_or(amap, anm, tname);
        let hit = xae_t18b_find_impl_entry(otr, vec![cty], smap);
        let raw_got = (if hit.is_none() { None } else { (al_at(hit, 2)).get(anm) });
        if raw_got.is_none() {
            xae_t18b_chk_pack_assocs(tail(abinds), amap, tname, cty, cstr, spec_str, smap)
        } else {
            let sub_got = xae_t15_subst_many(raw_got, al_at(hit, 1));
            let got_ty = xae_expand_type(sub_got, smap, HashMap::new(), HashMap::new(), HashMap::new());
            let gs = string_downcase(xae_format_sexp(got_ty));
            let rs = string_downcase(xae_format_sexp(req_ty));
            if (!(gs == rs)) {
                xae_raise(concat("Type error: pack-dyn: impl ", tname, " for ", cstr, " binds ", anm, " to ", gs, ", but ", spec_str, " requires ", rs))
            } else {
                xae_t18b_chk_pack_assocs(tail(abinds), amap, tname, cty, cstr, spec_str, smap)
            }
        }
    }
}

/// Checks concrete `:where (Tr ... E ...)` effect bounds on a call to a constrained generic `fnm`.
// local
fn xae_t18b_audit_where_call(fnm: String, sig: Val, args: Val, env: Val, tpset: Val, ctx: Val) -> bool {
    let wcons = al_at(sig, 6);
    if wcons.is_none() {
        true
    } else {
        let smap = al_at(ctx, 0);
        let ftps = al_at(sig, 1);
        let ftpset = xae_tparam_set(ftps, HashMap::new());
        let atys = xae_t18b_infer_list(args, env, tpset, ctx, None);
        let (ok, b) = xae_t15_match_ty_list(al_at(sig, 3), atys, ftpset, smap, HashMap::new());
        if (!al_truthy(&(ok))) {
            true
        } else {
            xae_t18b_chk_where_list(wcons, b, fnm, tpset, smap)
        }
    }
}

/// Walks `:where` constraints checking each trait constraint whose target types are concrete against concrete `E`.
// local
fn xae_t18b_chk_where_list(wcons: Val, binds: Val, fnm: String, outer_tpset: Val, smap: Val) -> bool {
    if (!pairp(wcons)) {
        true
    } else {
        let c = head(wcons);
        if al_eq(al_at(c, 0), sym("trait")) {
            let (targs, eargs, _b) = xae_t18b_split_eff_args(al_at(c, 2));
            let tr = al_at(c, 1);
            let eps = xae_t18b_trait_eps(tr, smap);
            let vars = xae_t18b_trait_vars(tr, smap);
            if pairp(eps) {
                let stargs = xae_t15_subst_many_list(targs, binds, None);
                let ctys = xae_t18b_expand_ty_list(stargs, smap, outer_tpset, None);
                if al_truthy(&(xae_t18b_all_conc_tys_p(ctys, outer_tpset))) {
                    let padded = xae_t18b_pad_effs(eargs, xae_proper_list_len_loop(eps, 0));
                    let effs = xae_t18b_eff_of(tr, ctys, smap, 0);
                    let cstr = if (pairp(ctys) && tail(ctys).is_none()) {
                        string_downcase(xae_format_sexp(head(ctys)))
                    } else {
                        string_downcase(xae_format_sexp(ctys))
                    };
                    if effs.is_none() {
                        true;
                    } else {
                        xae_t18b_chk_where_effs_loop(eps, vars, tail(effs), padded, tr, cstr, fnm);
                    }
                } else {
                    true;
                }
            } else {
                true;
            }
        } else {
            true;
        }
        xae_t18b_chk_where_list(tail(wcons), binds, fnm, outer_tpset, smap)
    }
}

/// Expands aliases across a list of types for concrete `:where` checking.
// local
fn xae_t18b_expand_ty_list(xs: Val, smap: Val, tpset: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        xae_t18b_expand_ty_list(tail(xs), smap, tpset, cons(xae_expand_type(head(xs), smap, tpset, HashMap::new(), HashMap::new()), acc))
    }
}

/// True when every type in `xs` is non-nil and not an open type parameter in `tpset`.
// local
fn xae_t18b_all_conc_tys_p(xs: Val, tpset: Val) -> bool {
    if (!pairp(xs)) {
        true
    } else if (head(xs).is_none() ||
        (symbolp(head(xs)) && tpset.contains_key(string_downcase(head(xs).to_string())))) {
        None
    } else {
        xae_t18b_all_conc_tys_p(tail(xs), tpset)
    }
}

/// Conservatively shadows pattern-bound variable symbols in `env` so a match arm body never inherits a shadowed outer type.
// local
fn xae_t18b_shadow_pat(pat: Val, env: Val) -> Val {
    if (symbolp(pat) && (!pat.is_none())) {
        let s = string_downcase(pat.to_string());
        if ((s == "_") || (s == "t") || (s == "nil") || al_truthy(&(xae_t15_kw_sym_p(s)))) {
            env
        } else {
            map_put(env, s, None)
        }
    } else if (!(pairp(pat) && symbolp(head(pat)) && (!head(pat).is_none()))) {
        env
    } else {
        let hn = string_downcase(head(pat).to_string());
        if ((hn == "quote") || (hn == "__xa_vec_lit")) {
            env
        } else if ((hn == ":") && pairp(tail(pat))) {
            xae_t18b_shadow_pat(head(tail(pat)), env)
        } else if (hn == "record") {
            let it = xae_t18_rec_extract_items(tail(pat), None, None);
            xae_t18b_shadow_pat_list(tail(it), xae_t18b_shadow_pat_list(head(it), env))
        } else {
            xae_t18b_shadow_pat_list(tail(pat), env)
        }
    }
}

/// Applies `xae-t18b-shadow-pat` across a list of sub-patterns or binder symbols.
// local
fn xae_t18b_shadow_pat_list(ps: Val, env: Val) -> Val {
    if (!pairp(ps)) {
        env
    } else {
        xae_t18b_shadow_pat_list(tail(ps), xae_t18b_shadow_pat(head(ps), env))
    }
}

/// Audits `if-some`/`when-some` bindings and branches in `xae-t18b-audit-expr`, peeling `(? T)` on bound values.
// local
fn xae_t18b_audit_some(h: String, args: Val, env: Val, tpset: Val, effset: Val, cns: Val, wcons: Val, ctx: Val) -> bool {
    if (!(pairp(args) && pairp(tail(args)))) {
        true
    } else {
        let sp = xae_t18_parse_some(h, args);
        let env2 = xae_t18b_audit_some_bnds(al_at(sp, 0), env, tpset, effset, cns, wcons, ctx);
        if (h == "if-some") {
            xae_t18b_audit_expr(al_at(sp, 1), env2, tpset, effset, cns, wcons, ctx);
            if al_truthy(&(al_at(sp, 2))) {
                xae_t18b_audit_expr(al_at(sp, 3), env, tpset, effset, cns, wcons, ctx)
            } else {
                true
            }
        } else {
            xae_t18b_audit_exprs(al_at(sp, 1), env2, tpset, effset, cns, wcons, ctx)
        }
    }
}

/// Audits sequential `if-some`/`when-some` bindings and extends `env` with non-nil inferred or declared types.
// local
fn xae_t18b_audit_some_bnds(bnds: Val, env: Val, tpset: Val, effset: Val, cns: Val, wcons: Val, ctx: Val) -> Val {
    if (!pairp(bnds)) {
        env
    } else {
        let b = head(bnds);
        let var = string_downcase((al_at(b, 0)).to_string());
        let dty = al_at(b, 1);
        let init = al_at(b, 2);
        let _a = (if dty.is_none() { true } else { xae_t18b_audit_ty_expr(dty, al_at(ctx, 0), tpset, effset) });
        let _e = xae_t18b_audit_expr(init, env, tpset, effset, cns, wcons, ctx);
        let ity = (if (!dty.is_none()) { dty } else { xae_t18b_infer_ty(init, env, tpset, ctx) });
        let nt = if (pairp(ity) &&
                symbolp(head(ity)) &&
                (!head(ity).is_none()) &&
                (string_downcase(head(ity).to_string()) == "?") &&
                pairp(tail(ity))) {
            head(tail(ity))
        } else {
            ity
        };
        xae_t18b_audit_some_bnds(tail(bnds), map_put(env, var, nt), tpset, effset, cns, wcons, ctx)
    }
}

/// Audits `if-match`/`when-match` scrutinee, pattern opacity, record defaults, and branches.
// local
fn xae_t18b_audit_ifmatch(h: String, args: Val, env: Val, tpset: Val, effset: Val, cns: Val, wcons: Val, ctx: Val) -> bool {
    if (!(pairp(args) && pairp(tail(args)) && pairp(tail(tail(args))))) {
        true
    } else {
        let sp = xae_t18_parse_ifmatch(h, args);
        let pat = al_at(sp, 0);
        let scrut = al_at(sp, 1);
        let _s = xae_t18b_audit_expr(scrut, env, tpset, effset, cns, wcons, ctx);
        let sty = xae_t18b_infer_ty(scrut, env, tpset, ctx);
        let _op = xae_t18b_chk_pat_opaque(pat, sty, 1, al_at(ctx, 0), tpset, ctx);
        let _df = xae_t18_walk_pat_dflts(
            pat,
            (|de| {
                xae_t18b_audit_expr(de, env, tpset, effset, cns, wcons, ctx)
            })
        );
        let env2 = xae_t18b_shadow_pat(pat, env);
        if (h == "if-match") {
            xae_t18b_audit_expr(al_at(sp, 2), env2, tpset, effset, cns, wcons, ctx);
            if al_truthy(&(al_at(sp, 3))) {
                xae_t18b_audit_expr(al_at(sp, 4), env, tpset, effset, cns, wcons, ctx)
            } else {
                true
            }
        } else {
            xae_t18b_audit_exprs(al_at(sp, 2), env2, tpset, effset, cns, wcons, ctx)
        }
    }
}

/// Walks one expression checking `(pack-dyn ...)`, forged `|__struct_ dyn:...|` tags (quoted or quasiquoted data
/// included, as the compiler's `xa-trdyn-chk-forge`), opacity, `:where` calls, nested `(dyn ...)` and quasiquote holes.
// local
fn xae_t18b_audit_expr(e: Val, env: Val, tpset: Val, effset: Val, cns: Val, wcons: Val, ctx: Val) -> bool {
    if vecp(e) {
        if al_truthy(&(xae_t18b_has_forged_dyn_p(e))) {
            xae_raise("Type error: dyn values are built only by pack-dyn")
        } else {
            true
        }
    } else if (!(pairp(e) && al_truthy(&(xae_case_proper_p(e))))) {
        true
    } else {
        let hd = head(e);
        let args = tail(e);
        if (!(symbolp(hd) && (!hd.is_none()))) {
            xae_t18b_audit_exprs(e, env, tpset, effset, cns, wcons, ctx)
        } else {
            let h = string_downcase(hd.to_string());
            if ((h == "quote") || (h == "quasiquote")) {
                if al_truthy(&(xae_t18b_has_forged_dyn_p(args))) {
                    xae_raise("Type error: dyn values are built only by pack-dyn")
                } else if (h == "quasiquote") {
                    xae_t18b_audit_exprs(xae_t12_qq_code(e), env, tpset, effset, cns, wcons, ctx)
                } else {
                    true
                }
            } else if (h == "__xa_vec_lit") {
                if al_truthy(&(xae_t18b_has_forged_dyn_p(args))) {
                    xae_raise("Type error: dyn values are built only by pack-dyn")
                } else {
                    true
                }
            } else if (h == "pack-dyn") {
                xae_t18b_audit_pack_dyn(args, env, tpset, effset, cns, wcons, ctx)
            } else if ((h == "vec") &&
                pairp(args) &&
                pairp(head(args)) &&
                symbolp(head(head(args))) &&
                (string_downcase(head(head(args)).to_string()) == "quote") &&
                pairp(tail(head(args))) &&
                symbolp(head(tail(head(args)))) &&
                al_truthy(&(xae_str_pfx_p(string_downcase(head(tail(head(args))).to_string()), "__struct_ dyn:")))) {
                xae_raise("Type error: dyn values are built only by pack-dyn")
            } else if ((h == "let") || (h == "let*") || (h == "par-let")) {
                if pairp(args) {
                    let env2 = xae_t18b_audit_let_bnds(head(args), env, env, (h == "let*"), tpset, effset, cns, wcons, ctx);
                    xae_t18b_audit_exprs(tail(args), env2, tpset, effset, cns, wcons, ctx)
                } else {
                    true
                }
            } else if (h == "lambda") {
                xae_t18b_audit_lambda(args, env, tpset, effset, cns, wcons, ctx)
            } else if ((h == "bind") || (h == "mv-let")) {
                if (pairp(args) && pairp(tail(args))) {
                    xae_t18b_audit_param_tys(head(args), al_at(ctx, 0), tpset, effset);
                    xae_t18b_audit_expr(head(tail(args)), env, tpset, effset, cns, wcons, ctx);
                    xae_t18b_audit_exprs(tail(tail(args)), xae_t18b_bind_params_env(head(args), env), tpset, effset, cns, wcons, ctx)
                } else {
                    true
                }
            } else if (h == "cond") {
                xae_t18b_audit_cond(args, env, tpset, effset, cns, wcons, ctx)
            } else if (h == "case") {
                if pairp(args) {
                    xae_t18b_audit_expr(head(args), env, tpset, effset, cns, wcons, ctx);
                    xae_t18b_audit_case_cls(tail(args), env, tpset, effset, cns, wcons, ctx)
                } else {
                    true
                }
            } else if (h == "match") {
                if pairp(args) {
                    let _s = xae_t18b_audit_expr(head(args), env, tpset, effset, cns, wcons, ctx);
                    let sty = xae_t18b_infer_ty(head(args), env, tpset, ctx);
                    xae_t18b_audit_match_cls(tail(args), sty, 1, env, tpset, effset, cns, wcons, ctx)
                } else {
                    true
                }
            } else if (h == "recv-match") {
                xae_t18b_audit_match_cls(args, None, 1, env, tpset, effset, cns, wcons, ctx)
            } else if ((h == "if-some") || (h == "when-some")) {
                xae_t18b_audit_some(h, args, env, tpset, effset, cns, wcons, ctx)
            } else if ((h == "if-match") || (h == "when-match")) {
                xae_t18b_audit_ifmatch(h, args, env, tpset, effset, cns, wcons, ctx)
            } else {
                xae_t18b_audit_exprs(args, env, tpset, effset, cns, wcons, ctx);
                xae_t18b_chk_bi_opaque(h, args, env, tpset, ctx);
                if ((!env.contains_key(h)) && (al_at(ctx, 1)).contains_key(h)) {
                    xae_t18b_audit_where_call(h, (al_at(ctx, 1)).get(h), args, env, tpset, ctx)
                } else {
                    true
                }
            }
        }
    }
}

/// Audits a sequence of expressions.
// local
fn xae_t18b_audit_exprs(es: Val, env: Val, tpset: Val, effset: Val, cns: Val, wcons: Val, ctx: Val) -> bool {
    if (!pairp(es)) {
        true
    } else {
        xae_t18b_audit_expr(head(es), env, tpset, effset, cns, wcons, ctx);
        xae_t18b_audit_exprs(tail(es), env, tpset, effset, cns, wcons, ctx)
    }
}

/// Audits `let`/`let*`/`par-let` binding annotations and initializers, returning the extended type env.
// local
fn xae_t18b_audit_let_bnds(bnds: Val, outer: Val, cur: Val, is_star: bool, tpset: Val, effset: Val, cns: Val, wcons: Val, ctx: Val) -> Val {
    if (!pairp(bnds)) {
        cur
    } else {
        let b = head(bnds);
        let renv = (if al_truthy(&(is_star)) { cur } else { outer });
        if (!(pairp(b) && pairp(tail(b)))) {
            xae_t18b_audit_let_bnds(tail(bnds), outer, cur, is_star, tpset, effset, cns, wcons, ctx)
        } else {
            let lhs = head(b);
            if (pairp(lhs) && pairp(tail(lhs))) {
                xae_t18b_audit_ty_expr(head(tail(lhs)), al_at(ctx, 0), tpset, effset);
            } else {
                true;
            }
            xae_t18b_audit_exprs(tail(b), renv, tpset, effset, cns, wcons, ctx);
            let next = (if (pairp(lhs) && symbolp(head(lhs)) && (!head(lhs).is_none()) && pairp(tail(lhs))) { map_put(cur, string_downcase(head(lhs).to_string()), head(tail(lhs))) } else { (if (symbolp(lhs) && (!lhs.is_none())) { map_put(cur, string_downcase(lhs.to_string()), xae_t18b_infer_ty(head(tail(b)), renv, tpset, ctx)) } else { cur }) });
            xae_t18b_audit_let_bnds(tail(bnds), outer, next, is_star, tpset, effset, cns, wcons, ctx)
        }
    }
}

/// Audits a `lambda` form's parameter/return type annotations and body expressions.
// local
fn xae_t18b_audit_lambda(args: Val, env: Val, tpset: Val, effset: Val, cns: Val, wcons: Val, ctx: Val) -> bool {
    if (!pairp(args)) {
        true
    } else {
        let ps = head(args);
        let after = tail(args);
        let has_ret = xae_return_arrow_p(after);
        let body = (if al_truthy(&(has_ret)) { tail(tail(after)) } else { after });
        xae_t18b_audit_param_tys(ps, al_at(ctx, 0), tpset, effset);
        if al_truthy(&(has_ret)) {
            xae_t18b_audit_ty_expr(head(tail(after)), al_at(ctx, 0), tpset, effset);
        } else {
            true;
        }
        xae_t18b_audit_exprs(body, xae_t18b_bind_params_env(ps, env), tpset, effset, cns, wcons, ctx)
    }
}

/// Audits `cond` clause lists.
// local
fn xae_t18b_audit_cond(cls: Val, env: Val, tpset: Val, effset: Val, cns: Val, wcons: Val, ctx: Val) -> bool {
    if (!pairp(cls)) {
        true
    } else {
        if pairp(head(cls)) {
            xae_t18b_audit_exprs(head(cls), env, tpset, effset, cns, wcons, ctx);
        } else {
            true;
        }
        xae_t18b_audit_cond(tail(cls), env, tpset, effset, cns, wcons, ctx)
    }
}

/// Audits `case` clause bodies.
// local
fn xae_t18b_audit_case_cls(cls: Val, env: Val, tpset: Val, effset: Val, cns: Val, wcons: Val, ctx: Val) -> bool {
    if (!pairp(cls)) {
        true
    } else {
        if pairp(head(cls)) {
            xae_t18b_audit_exprs(tail(head(cls)), env, tpset, effset, cns, wcons, ctx);
        } else {
            true;
        }
        xae_t18b_audit_case_cls(tail(cls), env, tpset, effset, cns, wcons, ctx)
    }
}

/// Audits `match` / `recv-match` clause patterns (for dyn opacity), record defaults, guards, and bodies.
// local
fn xae_t18b_audit_match_cls(cls: Val, sty: Val, arm_idx: i64, env: Val, tpset: Val, effset: Val, cns: Val, wcons: Val, ctx: Val) -> bool {
    if (!pairp(cls)) {
        true
    } else {
        let cl = head(cls);
        if pairp(cl) {
            let pat = head(cl);
            let _op = xae_t18b_chk_pat_opaque(pat, sty, arm_idx, al_at(ctx, 0), tpset, ctx);
            let _df = xae_t18_walk_pat_dflts(
                pat,
                (|de| {
                    xae_t18b_audit_expr(de, env, tpset, effset, cns, wcons, ctx)
                })
            );
            let aenv = xae_t18b_shadow_pat(pat, env);
            let rest = tail(cl);
            if (pairp(rest) &&
                symbolp(head(rest)) &&
                (string_downcase(head(rest).to_string()) == ":when") &&
                pairp(tail(rest))) {
                xae_t18b_audit_expr(head(tail(rest)), aenv, tpset, effset, cns, wcons, ctx);
                xae_t18b_audit_exprs(tail(tail(rest)), aenv, tpset, effset, cns, wcons, ctx);
            } else {
                xae_t18b_audit_exprs(rest, aenv, tpset, effset, cns, wcons, ctx);
            }
        } else {
            true;
        }
        xae_t18b_audit_match_cls(tail(cls), sty, al_wrap((arm_idx + 1)), env, tpset, effset, cns, wcons, ctx)
    }
}

/// Audits parameter type annotations in `((x T) ...)` for nested `(dyn ...)` types.
// local
fn xae_t18b_audit_param_tys(ps: Val, smap: Val, tpset: Val, effset: Val) -> bool {
    if (!pairp(ps)) {
        true
    } else {
        let p = head(ps);
        if (pairp(p) && pairp(tail(p))) {
            xae_t18b_audit_ty_expr(head(tail(p)), smap, tpset, effset);
        } else {
            true;
        }
        xae_t18b_audit_param_tys(tail(ps), smap, tpset, effset)
    }
}

/// Audits one top-level `def` or impl method form under extra `tpset`/`effset`/`cns`/`wcons`.
// local
fn xae_t18b_audit_def(f: Val, extra_tpset: Val, extra_effset: Val, extra_cns: Val, extra_wcons: Val, ctx: Val) -> bool {
    if ((!pairp(tail(f))) || (!pairp(tail(tail(f)))) || (!pairp(tail(tail(tail(f)))))) {
        true
    } else {
        let smap = al_at(ctx, 0);
        let hinfo = xae_parse_fn_hdr(head(tail(f)));
        let tpset = map_merge(extra_tpset, al_at(hinfo, 2));
        let effset = map_merge(extra_effset, al_at(hinfo, 4));
        let cns = append(extra_cns, al_at(hinfo, 5));
        let wcons = append(extra_wcons, al_vec_get_or(hinfo, 6, None));
        let ps = nth(2, f);
        let after = tail(tail(tail(f)));
        let has_ret = xae_return_arrow_p(after);
        let after1 = (if al_truthy(&(has_ret)) { tail(tail(after)) } else { after });
        let has_cap = if pairp(after1) {
            (if pairp(tail(after1)) { xae_trait_cap_form_p(head(after1)) } else { None })
        } else {
            None
        };
        let rem = (if al_truthy(&(has_cap)) { tail(after1) } else { after1 });
        let cinfo = xae_split_contracts_loop(rem, None, None, None);
        let env0 = xae_t18b_bind_params_env(ps, HashMap::new());
        let fnm = string_downcase((al_at(hinfo, 0)).to_string());
        let ctx1 = map_put(ctx, 4, fnm);
        xae_t18b_audit_param_tys(ps, smap, tpset, effset);
        if al_truthy(&(has_ret)) {
            xae_t18b_audit_ty_expr(head(tail(after)), smap, tpset, effset);
        } else {
            true;
        }
        xae_t18b_audit_exprs(al_at(cinfo, 3), env0, tpset, effset, cns, wcons, ctx1)
    }
}

/// Audits one top-level form for Wave-T18B static rules (`dyn` object safety in decls, `pack-dyn`, `:where` effects).
// local
fn xae_t18b_audit_top(f: Val, ctx: Val) -> bool {
    if (!(pairp(f) && symbolp(head(f)) && (!head(f).is_none()))) {
        xae_t18b_audit_expr(f, HashMap::new(), HashMap::new(), HashMap::new(), None, None, ctx)
    } else {
        let h = string_downcase(head(f).to_string());
        let smap = al_at(ctx, 0);
        if (h == "progn") {
            xae_t18b_audit_forms(tail(f), ctx)
        } else if ((h == "struct") || (h == "defstruct")) {
            let hi = xae_parse_type_hdr(head(tail(f)), "Struct error");
            let tpset = xae_tparam_set(al_at(hi, 2), HashMap::new());
            let effset = xae_evar_effps(al_at(hi, 2), HashMap::new());
            xae_t18b_audit_ty_list(tail(tail(f)), smap, tpset, effset)
        } else if (h == "data") {
            let hi = xae_parse_type_hdr(head(tail(f)), "Data error");
            let tpset = xae_tparam_set(al_at(hi, 2), HashMap::new());
            let effset = xae_evar_effps(al_at(hi, 2), HashMap::new());
            xae_t18b_audit_ty_list(tail(tail(f)), smap, tpset, effset)
        } else if (h == "type") {
            if (pairp(tail(f)) && pairp(tail(tail(f)))) {
                let hi = xae_parse_type_alias_hdr(head(tail(f)));
                let tps = al_at(hi, 2);
                let tpset = xae_tparam_set(tps, HashMap::new());
                let effset = xae_evar_effps(tps, HashMap::new());
                xae_t18b_audit_ty_expr(nth(2, f), smap, tpset, effset)
            } else {
                true
            }
        } else if (h == "trait") {
            true
        } else if (h == "impl") {
            xae_t18b_audit_impl(tail(f), ctx)
        } else if al_truthy(&(xae_impl_def_head_p(head(f)))) {
            xae_t18b_audit_def(f, HashMap::new(), HashMap::new(), None, None, ctx)
        } else if ((h == "export") ||
            (h == "extern-c") ||
            (h == "export-c") ||
            (h == "defmacro") ||
            (h == "__xa_mod_priv_meta") ||
            (h == "__xa_type_meta")) {
            true
        } else {
            xae_t18b_audit_expr(f, HashMap::new(), HashMap::new(), HashMap::new(), None, None, ctx)
        }
    }
}

/// Audits all method definitions inside an `impl` form under its impl-level type/effect parameters and constraints.
// local
fn xae_t18b_audit_impl(args: Val, ctx: Val) -> bool {
    if (!pairp(args)) {
        true
    } else {
        let smap = al_at(ctx, 0);
        let isp = if al_truthy(&(xae_t15_impl_par_form_p(args))) {
            (!(al_truthy(&(xae_impl_plain_hdr_p(head(args), smap)))))
        } else {
            None
        };
        let items = (if al_truthy(&(isp)) { tail(tail(args)) } else { tail(args) });
        if al_truthy(&(isp)) {
            let (tps, eps, cns, wcons) = xae_parse_fn_tparams_loop(head(args), "impl", HashMap::new(), None, None, None);
            let tpset = xae_tparam_set(tps, HashMap::new());
            let effset = xae_tparam_set(eps, HashMap::new());
            let cns2 = xae_t15_merge_unary_wcons(wcons, tpset, cns);
            xae_t18b_audit_impl_items(items, tpset, effset, cns2, wcons, ctx)
        } else {
            xae_t18b_audit_impl_items(items, HashMap::new(), HashMap::new(), None, None, ctx)
        }
    }
}

/// Audits each `(def ...)` and `(:type ...)` entry inside an `impl` block.
// local
fn xae_t18b_audit_impl_items(items: Val, tpset: Val, effset: Val, cns: Val, wcons: Val, ctx: Val) -> bool {
    if (!pairp(items)) {
        true
    } else {
        let it = head(items);
        if (pairp(it) && al_truthy(&(xae_impl_def_head_p(head(it))))) {
            xae_t18b_audit_def(it, tpset, effset, cns, wcons, ctx);
        } else if (al_truthy(&(xae_t15_assoc_form_p(it))) && (xae_proper_list_len_loop(it, 0) == 3)) {
            xae_t18b_audit_ty_expr(nth(2, it), al_at(ctx, 0), tpset, effset);
        } else {
            true;
        }
        xae_t18b_audit_impl_items(tail(items), tpset, effset, cns, wcons, ctx)
    }
}

/// Audits every top-level form in `forms`.
// local
fn xae_t18b_audit_forms(forms: Val, ctx: Val) -> bool {
    if (!pairp(forms)) {
        true
    } else {
        xae_t18b_audit_top(head(forms), ctx);
        xae_t18b_audit_forms(tail(forms), ctx)
    }
}

/// Registers both plain and generic struct constructors into `smap` for Wave-T15 raw type inference.
pub fn xae_t18b_reg_struct_ctor(f: Val, smap: Val) -> Val {
    let hdr = head(tail(f));
    if (symbolp(hdr) && (!hdr.is_none())) {
        let sn = string_downcase(hdr.to_string());
        let mp = xae_split_mod_prefix(sn);
        let mk = concat(head(mp), "make-", tail(mp));
        map_put(smap, string_to_symbol(concat("__t15_ctor:", mk)), string_to_symbol(sn))
    } else if (pairp(hdr) && symbolp(head(hdr)) && (!head(hdr).is_none())) {
        let hi = xae_parse_type_hdr(hdr, "Struct error");
        let sn = al_at(hi, 0);
        let tps = al_at(hi, 2);
        let mp = xae_split_mod_prefix(sn);
        let mk = concat(head(mp), "make-", tail(mp));
        let rfs = xae_defstruct_raw_fields(tail(tail(f)), xae_tparam_set(tps, HashMap::new()), smap);
        let ftys = xae_t18b_struct_ftys(rfs, None);
        map_put(smap, string_to_symbol(concat("__t15_gctor:", mk)), vec![sn, tps, ftys])
    } else {
        smap
    }
}

/// Infers an instantiated generic struct type for `(make-S arg ...)` during Wave-T15 raw type inference.
pub fn xae_t18b_infer_t15_gctor(grec: Val, args: Val, env: Val, ctx: Val) -> Val {
    let sn = al_at(grec, 0);
    let tps = al_at(grec, 1);
    let ftys = al_at(grec, 2);
    let ctpset = xae_tparam_set(tps, HashMap::new());
    let atys = xae_t15_infer_arg_tys(args, env, ctx, None);
    let (ok, b) = xae_t15_match_ty_list(ftys, atys, ctpset, al_at(ctx, 0), HashMap::new());
    if (al_truthy(&(ok)) && al_truthy(&(xae_t12s_subset_map_p(tps, b)))) {
        cons(string_to_symbol(sn), xae_t18b_lookup_tps(tps, b, None))
    } else {
        None
    }
}

/// Post-load Wave-T18B static audit over `forms` once all traits and impls are registered in `smap`.
pub fn xae_t18b_audit_program(forms: Val, smap: Val) -> bool {
    if (!(al_truthy(&(xae_t18b_prog_needs_audit_p(forms, smap))))) {
        true
    } else {
        xae_t18b_audit_forms(forms, xae_t18b_collect_ctx(forms, smap))
    }
}

/// Constraint entries `#(trait param-index)` of a definition's `:where` clause that determine an effect variable
/// of its capability clause: the constraint's first type argument must be the declared type of a parameter
/// (index -1 when none is, so the call is charged the trait's upper bound).
pub fn xae_t18b_caps_wspec(wcons: Val, params: Val, effset: Val, acc: Val) -> Val {
    if (!pairp(wcons)) {
        reverse(acc)
    } else {
        let c = head(wcons);
        if (vecp(c) &&
            al_eq(al_at(c, 0), sym("trait")) &&
            pairp(al_at(c, 2)) &&
            al_truthy(&(xae_caps_mentions_p(tail(al_at(c, 2)), effset)))) {
            xae_t18b_caps_wspec(tail(wcons), params, effset, cons(
                vec![
                    string_downcase((al_at(c, 1)).to_string()),
                    xae_t18b_param_of_type(params, head(al_at(c, 2)), 0)
                ],
                acc
            ))
        } else {
            xae_t18b_caps_wspec(tail(wcons), params, effset, acc)
        }
    }
}

/// Index of the first parameter annotated exactly with type `ty`, or -1.
pub fn xae_t18b_param_of_type(ps: Val, ty: Val, i: i64) -> i64 {
    if (!pairp(ps)) {
        -1
    } else if (pairp(head(ps)) &&
        pairp(tail(head(ps))) &&
        (xae_format_sexp(head(tail(head(ps)))) == xae_format_sexp(ty))) {
        i
    } else {
        xae_t18b_param_of_type(tail(ps), ty, al_wrap((i + 1)))
    }
}

/// Capabilities the instances selected by constraint entries may use: the exact effects of the impl a concrete
/// argument selects, else the trait's upper bound (every capability any of its impls names), which bounds every
/// instance, parameterized impls included.
pub fn xae_t18b_caps_wspec_ub(ws: Val, arg_vals: Val, genv: Val) -> i64 {
    if (!pairp(ws)) {
        0
    } else {
        let w = head(ws);
        let tr = al_at(w, 0);
        let i = al_at(w, 1);
        let smap = xae_genv_structs(genv);
        let v = if ((i >= 0) && (i < xae_proper_list_len_loop(arg_vals, 0))) {
            nth(i, arg_vals)
        } else {
            None
        };
        let ty = (if (i >= 0) { xae_trait_val_tyname(v, smap) } else { None });
        let r = (if ty.is_none() { None } else { xae_t18b_eff_of(tr, vec![string_to_symbol(ty)], smap, 0) });
        let m = if (al_truthy(&(r)) && al_truthy(&(xae_t18b_caps_lists_concrete_p(tail(r))))) {
            xae_t18b_caps_lists_mask(tail(r), 0)
        } else {
            xae_t18b_trait_caps_ub(tr, smap)
        };
        (m | xae_t18b_caps_wspec_ub(tail(ws), arg_vals, genv))
    }
}

/// True when normalized effect lists name only capabilities (no effect variable left open).
pub fn xae_t18b_caps_lists_concrete_p(ls: Val) -> bool {
    if (!pairp(ls)) {
        true
    } else if al_truthy(&(xae_t18b_caps_names_p(head(ls)))) {
        xae_t18b_caps_lists_concrete_p(tail(ls))
    } else {
        None
    }
}

/// True when every `"!cap"` of a normalized effect list is a capability name.
pub fn xae_t18b_caps_names_p(xs: Val) -> bool {
    if (!pairp(xs)) {
        true
    } else if (stringp(head(xs)) &&
        (head(xs).len() > 1) &&
        al_truthy(&(xae_cap_name_valid_p((&head(xs)[1..head(xs).len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))) {
        xae_t18b_caps_names_p(tail(xs))
    } else {
        None
    }
}

/// OR of the capability masks of normalized effect lists.
pub fn xae_t18b_caps_lists_mask(ls: Val, acc: i64) -> i64 {
    if (!pairp(ls)) {
        acc
    } else {
        xae_t18b_caps_lists_mask(tail(ls), (acc | xae_t18b_caps_names_mask(head(ls), 0)))
    }
}

/// OR of the capability masks of one normalized effect list.
pub fn xae_t18b_caps_names_mask(xs: Val, acc: i64) -> i64 {
    if (!pairp(xs)) {
        acc
    } else if (stringp(head(xs)) && (head(xs).len() > 1)) {
        let m = xae_cap_name_mask((&head(xs)[1..head(xs).len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        xae_t18b_caps_names_mask(tail(xs), (if (m > 0) { (acc | m) } else { acc }))
    } else {
        xae_t18b_caps_names_mask(tail(xs), acc)
    }
}

/// Upper bound on any instance's effects for trait `tr`: every capability named in an effect argument of any impl.
pub fn xae_t18b_trait_caps_ub(tr: String, smap: Val) -> i64 {
    xae_t18b_impl_effs_ub(map_keys(smap), concat("__impl_eff:", concat(tr, ":")), smap, 0)
}

/// Worker of `xae-t18b-trait-caps-ub` over the type registry keys.
pub fn xae_t18b_impl_effs_ub(ks: Val, pfx: String, smap: Val, acc: i64) -> i64 {
    if (!pairp(ks)) {
        acc
    } else {
        let k = head(ks);
        let ks2 = (if symbolp(k) { k.to_string() } else { "" });
        let hit = (
            (ks2.len() >= pfx.len()) &&
            ((&ks2[0..pfx.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == pfx)
        );
        let rec = (if al_truthy(&(hit)) { smap.get(k) } else { None });
        let m = (if (!vecp(rec)) { 0 } else { (if al_eq(al_at(rec, 0), sym("conc")) { xae_t18b_caps_lists_mask(al_at(rec, 1), 0) } else { xae_t18b_caps_raw_mask(al_at(rec, 4), 0) }) });
        xae_t18b_impl_effs_ub(tail(ks), pfx, smap, (acc | m))
    }
}

/// Capability mask of the concrete capabilities in raw impl effect arguments (variables skipped).
pub fn xae_t18b_caps_raw_mask(xs: Val, acc: i64) -> i64 {
    if (!pairp(xs)) {
        acc
    } else if (symbolp(head(xs)) && (!head(xs).is_none())) {
        let s = string_downcase(head(xs).to_string());
        let m = if (s.len() > 1) {
            xae_cap_name_mask((&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            0
        };
        xae_t18b_caps_raw_mask(tail(xs), (if (m > 0) { (acc | m) } else { acc }))
    } else if pairp(head(xs)) {
        xae_t18b_caps_raw_mask(tail(xs), xae_t18b_caps_raw_mask(head(xs), acc))
    } else {
        xae_t18b_caps_raw_mask(tail(xs), acc)
    }
}

