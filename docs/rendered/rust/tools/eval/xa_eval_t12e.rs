// [Alien pure view (rust) | 108 fns, 0 structs | 6 effectful]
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

/// Capability names a definite effect clause may carry (`!dyn` admits every effect, so it is never definite).
pub fn xae_t12e_cap_name_p(s: Val) -> bool {
    (
        stringp(s) &&
        (
            (s == "!io") ||
            (
                (s == "!fs-ro") ||
                (
                    (s == "!fs-rw") ||
                    (
                        (s == "!fs") ||
                        (
                            (s == "!net") ||
                            ((s == "!exec") || ((s == "!actors") || ((s == "!jit") || ((s == "!try") || (s == "!ffi")))))
                        )
                    )
                )
            )
        )
    )
}

/// True when every element of a proper list is a capability name.
pub fn xae_t12e_all_caps_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else if al_truthy(&(xae_t12e_cap_name_p(xae_t12s_nm(head(xs))))) {
        xae_t12e_all_caps_p(tail(xs))
    } else {
        None
    }
}

/// Lowercase capability names of a capability list.
pub fn xae_t12e_cap_names(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        xae_t12s_uniq(reverse(acc), None)
    } else {
        xae_t12e_cap_names(tail(xs), cons(xae_t12s_nm(head(xs)), acc))
    }
}

/// Definite effect set of an effect clause or effect type argument: `!pure` is the empty set (nil), a capability
/// or a non-empty capability list is its names; an effect variable, `!dyn`, `()` or anything else is `unk`.
pub fn xae_t12e_eff_of(x: Val) -> Val {
    let nm = xae_t12s_nm(x);
    if (nm == "!pure") {
        None
    } else if al_truthy(&(xae_t12e_cap_name_p(nm))) {
        vec![nm]
    } else if (pairp(x) && al_truthy(&(xae_case_proper_p(x))) && al_truthy(&(xae_t12e_all_caps_p(x)))) {
        xae_t12e_cap_names(x, None)
    } else {
        sym("unk")
    }
}

/// Union of two effect name lists.
pub fn xae_t12e_union(a: Val, b: Val) -> Val {
    xae_t12s_uniq(append(a, b), None)
}

/// Compiler-style display of an effect set: `()` when empty, the single name, or a parenthesized list.
pub fn xae_t12e_eff_disp(effs: Val) -> String {
    if effs.is_none() {
        "()"
    } else if tail(effs).is_none() {
        head(effs)
    } else {
        concat("(", xae_t12e_join(effs, ""), ")")
    }
}

/// Space-separated join of effect names in O(N) time.
pub fn xae_t12e_join(xs: Val, acc: String) -> String {
    let joined = string_join(xs, " ");
    if (acc == "") {
        joined
    } else if (joined == "") {
        acc
    } else {
        concat(acc, " ", joined)
    }
}

/// Key under which the audit stores its struct table in its private copy of the declaration map.
pub fn xae_t12e_skey() -> Val {
    sym("__xa_t12s_structs")
}

/// Struct table entry #(params fields) of a lowercase struct name, or nil (params are lowercase strings, `!e` kept).
pub fn xae_t12e_struct(nm: Val, smap: Val) -> Val {
    let tbl = smap.get(xae_t12e_skey());
    if tbl.is_none() {
        None
    } else {
        tbl.get(nm)
    }
}

/// Field type expressions of a struct form's field list, or `bad` when a field is not a plain `(name T ...)` spec.
pub fn xae_t12e_field_tys(fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else if (pairp(fs) &&
        pairp(head(fs)) &&
        al_truthy(&(xae_t12s_nm(head(head(fs))))) &&
        pairp(tail(head(fs))) &&
        al_truthy(&(xae_case_proper_p(head(fs))))) {
        xae_t12e_field_tys(tail(fs), cons(head(tail(head(fs))), acc))
    } else {
        sym("bad")
    }
}

/// Lowercase names of a struct header's parameters.
pub fn xae_t12e_hdr_params(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        xae_t12e_hdr_params(tail(ps), cons(xae_t12s_nm(head(ps)), acc))
    }
}

/// Records one `struct` / `defstruct` form in the struct table; a malformed one, or a name declared twice, is
/// recorded as `bad` so no check relies on it.
pub fn xae_t12e_add_struct(f: Val, acc: Val) -> Val {
    let hdr = head(tail(f));
    let nm = (if pairp(hdr) { xae_t12s_nm(head(hdr)) } else { xae_t12s_nm(hdr) });
    let ps = (if pairp(hdr) { xae_t12e_hdr_params(tail(hdr), None) } else { None });
    let fs = xae_t12e_field_tys(tail(tail(f)), None);
    if nm.is_none() {
        acc
    } else if (acc.contains_key(nm) || al_eq(fs, sym("bad")) || (!al_truthy(&(xae_case_proper_p(f))))) {
        map_put(acc, nm, sym("bad"))
    } else {
        map_put(acc, nm, vec![ps, fs])
    }
}

/// Collects every top-level struct declaration (inside `progn`, `module` and `__xa_mod_top` wrappers).
pub fn xae_t12e_collect_structs(forms: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        let hn = xae_t12s_hd(f);
        if (((hn == "progn") || (hn == "module")) && al_truthy(&(xae_case_proper_p(f)))) {
            xae_t12e_collect_structs(tail(forms), xae_t12e_collect_structs(tail(f), acc))
        } else if ((hn == "__xa_mod_top") && (xae_proper_list_len_loop(f, 0) >= 3)) {
            xae_t12e_collect_structs(tail(forms), xae_t12e_collect_structs(vec![nth(2, f)], acc))
        } else if (((hn == "struct") || (hn == "defstruct")) && pairp(tail(f))) {
            xae_t12e_collect_structs(tail(forms), xae_t12e_add_struct(f, acc))
        } else {
            xae_t12e_collect_structs(tail(forms), acc)
        }
    }
}

/// The one effect parameter of a struct whose header declares exactly that (`(struct (Router !e) ...)`), or nil.
pub fn xae_t12e_sole_eff_param(st: Val) -> Val {
    if (vecp(st) &&
        pairp(al_at(st, 0)) &&
        (tail(al_at(st, 0))).is_none() &&
        stringp(head(al_at(st, 0))) &&
        ((head(al_at(st, 0))).len() > 1) &&
        (al_at(head(al_at(st, 0)), 0) == 33)) {
        head(al_at(st, 0))
    } else {
        None
    }
}

/// Static type of an annotation the T12 table does not cover: `(S E)` on a struct whose only parameter is an effect
/// parameter, with a definite effect argument, is `#(nom s effs)`; a `fn` type with a definite effect clause is
/// `#(fnref effs)`; anything else is unknown.
pub fn xae_t12e_app_sty(et: Val, hd: String, smap: Val, tpset: Val) -> Val {
    let n = xae_proper_list_len_loop(tail(et), 0);
    if tpset.contains_key(hd) {
        None
    } else if (((hd == "fn") || (hd == "function")) && (n == 3)) {
        let ef = xae_t12e_eff_of(nth(3, et));
        if al_eq(ef, sym("unk")) {
            None
        } else {
            vec![sym("fnref"), ef]
        }
    } else if ((n == 1) && (!((xae_t12e_sole_eff_param(xae_t12e_struct(hd, smap))).is_none()))) {
        let ef = xae_t12e_eff_of(head(tail(et)));
        if al_eq(ef, sym("unk")) {
            None
        } else {
            vec![sym("nom"), hd, ef]
        }
    } else {
        None
    }
}

/// Display of a nominal effect type, `(router !io)`.
pub fn xae_t12e_nom_disp(s: Val) -> String {
    concat("(", al_at(s, 1), " ", xae_t12e_eff_disp(al_at(s, 2)), ")")
}

/// Lower bound on the effects a reference to top-level function `nm` carries (nil when none is known).
pub fn xae_t12e_fn_effs(nm: String, cx: Val) -> Val {
    al_map_get_or(xae_t12s_cx_effmap(cx), nm, None)
}

/// Static type of a free symbol naming a top-level function with a known non-empty effect, or nil.
pub fn xae_t12e_sym_sty(nm: String, cx: Val) -> Val {
    let ef = xae_t12e_fn_effs(nm, cx);
    if ef.is_none() {
        None
    } else {
        vec![sym("fnref"), ef]
    }
}

/// Static type of a `lambda` literal whose body definitely performs an effect, or nil.
pub fn xae_t12e_lambda_sty(args: Val, env: Val, cx: Val) -> Val {
    if (!pairp(args)) {
        None
    } else {
        let ef = xae_t12e_scan(xae_t12e_push_all(xae_t12s_body(tail(args)), xae_t12s_bind_params(head(args), env, cx), None), cx, None);
        if ef.is_none() {
            None
        } else {
            vec![sym("fnref"), ef]
        }
    }
}

/// Effects one constructor argument lends the struct's effect parameter `ep` through field type `fty`: a `fn`
/// field whose effect clause is `ep` takes the argument's function effects, a `(S2 ep)` field its nominal effects.
pub fn xae_t12e_field_effs(fty: Val, ep: String, s: Val) -> Val {
    if (!(pairp(fty) && al_truthy(&(xae_case_proper_p(fty))))) {
        None
    } else if (((xae_t12s_hd(fty) == "fn") || (xae_t12s_hd(fty) == "function")) &&
        (xae_proper_list_len_loop(fty, 0) == 4) &&
        (xae_t12s_nm(nth(3, fty)) == ep) &&
        al_eq(xae_t12s_tag(s), sym("fnref"))) {
        al_at(s, 1)
    } else if ((xae_proper_list_len_loop(fty, 0) == 2) &&
        (xae_t12s_nm(head(tail(fty))) == ep) &&
        al_eq(xae_t12s_tag(s), sym("nom")) &&
        (xae_t12s_hd(fty) == al_at(s, 1))) {
        al_at(s, 2)
    } else {
        None
    }
}

/// Union of the effects every constructor argument lends the effect parameter, a lower bound on the instance's.
pub fn xae_t12e_ctor_effs(ftys: Val, args: Val, ep: String, env: Val, cx: Val, acc: Val) -> Val {
    if ((!pairp(ftys)) || (!pairp(args))) {
        acc
    } else {
        xae_t12e_ctor_effs(tail(ftys), tail(args), ep, env, cx, xae_t12e_union(acc, xae_t12e_field_effs(head(ftys), ep, xae_t12s_sty(head(args), env, cx))))
    }
}

/// Static type of `(make-S a ...)` for a struct whose only parameter is an effect parameter: `#(nom s effs)` with
/// the effects its arguments lend that parameter (a lower bound), or nil for any other call.
pub fn xae_t12e_ctor_sty(hn: String, args: Val, env: Val, cx: Val) -> Val {
    if (!((hn.len() > 5) &&
        ((&hn[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "make-"))) {
        None
    } else {
        let sn = (&hn[5..hn.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let st = xae_t12e_struct(sn, xae_t12s_cx_smap(cx));
        let ep = xae_t12e_sole_eff_param(st);
        if (ep.is_none() ||
            (al_map_get_or(xae_t12s_cx_counts(cx), hn, 0) > 0) ||
            (!(xae_proper_list_len_loop(args, 0) == xae_proper_list_len_loop(al_at(st, 1), 0)))) {
            None
        } else {
            vec![sym("nom"), sn, xae_t12e_ctor_effs(al_at(st, 1), args, ep, env, cx, None)]
        }
    }
}

/// Nominal element type shared by every element of a container literal, effects unioned, or nil when an element
/// is not a nominal effect type of the same struct.
pub fn xae_t12e_noms_join(xs: Val, env: Val, cx: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        acc
    } else {
        let s = xae_t12s_sty(head(xs), env, cx);
        if (!(al_eq(xae_t12s_tag(s), sym("nom")))) {
            None
        } else if acc.is_none() {
            xae_t12e_noms_join(tail(xs), env, cx, s)
        } else if (al_at(s, 1) == al_at(acc, 1)) {
            xae_t12e_noms_join(tail(xs), env, cx, vec![sym("nom"), al_at(s, 1), xae_t12e_union(al_at(acc, 2), al_at(s, 2))])
        } else {
            None
        }
    }
}

/// Static type of a `(vec e ...)` / `(list e ...)` literal of nominal effect values: `#(vlit nom n)` or `#(llit nom)`
/// (flow checks only: `car` of a heterogeneous list keeps its first element's type, never this join).
pub fn xae_t12e_lit_sty(hn: String, args: Val, env: Val, cx: Val) -> Val {
    let j = (if pairp(args) { xae_t12e_noms_join(args, env, cx, None) } else { None });
    if j.is_none() {
        None
    } else if (hn == "vec") {
        vec![sym("vlit"), j, xae_proper_list_len_loop(args, 0)]
    } else {
        vec![sym("llit"), j]
    }
}

/// Effects every call of a builtin performs, from the capability table the runtime check uses (`xae-bi-cap-name`,
/// mirroring the compiler's `xa-op-required-cap`): `!io`, `!fs-rw`, ... or the parts of a composite such as `io+fs-ro`.
pub fn xae_t12e_bi_effs(hn: String) -> Val {
    let cn = xae_bi_cap_name(hn);
    if cn.is_none() {
        None
    } else {
        xae_t12e_cap_parts(cn, 0, 0, None)
    }
}

/// Splits a capability name on `+` into `!`-prefixed effect names.
pub fn xae_t12e_cap_parts(cn: String, start: i64, i: i64, acc: Val) -> Val {
    if (i >= cn.len()) {
        reverse(
            cons(
                concat("!", (&cn[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
                acc
            )
        )
    } else if (al_at(cn, i) == 43) {
        xae_t12e_cap_parts(cn, al_wrap((i + 1)), al_wrap((i + 1)), cons(
            concat("!", (&cn[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
            acc
        ))
    } else {
        xae_t12e_cap_parts(cn, start, al_wrap((i + 1)), acc)
    }
}

/// Pushes every expression of a body onto the effect-scan worklist under scope `env`.
pub fn xae_t12e_push_all(xs: Val, env: Val, rem: Val) -> Val {
    if (!pairp(xs)) {
        rem
    } else {
        xae_t12e_push_all(tail(xs), env, cons(cons(head(xs), env), rem))
    }
}

/// Scope with every symbol of a binder list or pattern bound as an unknown local (over-shadowing only hides calls).
pub fn xae_t12e_shadow(x: Val, env: Val) -> Val {
    xae_t12s_bind_all_syms(vec![x], env)
}

/// Scope with the name of every `let` binding bound as an unknown local.
pub fn xae_t12e_shadow_bnds(bnds: Val, env: Val) -> Val {
    if (!pairp(bnds)) {
        env
    } else {
        let nm = xae_t12s_bnd_name(head(bnds));
        xae_t12e_shadow_bnds(tail(bnds), (if nm.is_none() { env } else { map_put(env, nm, None) }))
    }
}

/// Pushes every `let` binding initializer onto the effect-scan worklist under scope `env`.
pub fn xae_t12e_push_inits(bnds: Val, env: Val, rem: Val) -> Val {
    if (!pairp(bnds)) {
        rem
    } else {
        xae_t12e_push_inits(tail(bnds), env, if (pairp(head(bnds)) && pairp(tail(head(bnds)))) {
            cons(cons(head(tail(head(bnds))), env), rem)
        } else {
            rem
        })
    }
}

/// Pushes the bodies of `case` clauses (never their unevaluated keys) onto the effect-scan worklist.
pub fn xae_t12e_push_arms(cls: Val, env: Val, rem: Val) -> Val {
    if (!pairp(cls)) {
        rem
    } else {
        xae_t12e_push_arms(tail(cls), env, (if pairp(head(cls)) { xae_t12e_push_all(tail(head(cls)), env, rem) } else { rem }))
    }
}

/// Effects the head call of one form performs itself: an unshadowed effectful builtin, a top-level function with a
/// known effect, or `funcall` / `apply` of a local whose declared `fn` type carries one.
pub fn xae_t12e_head_effs(hn: String, args: Val, env: Val, cx: Val) -> Val {
    if env.contains_key(hn) {
        None
    } else if al_truthy(&(xae_t12s_bi_p(hn, env, cx))) {
        if (((hn == "funcall") || (hn == "apply")) && pairp(args) && symbolp(head(args))) {
            let s = xae_t12s_sty(head(args), env, cx);
            if al_eq(xae_t12s_tag(s), sym("fnref")) {
                al_at(s, 1)
            } else {
                None
            }
        } else {
            xae_t12e_bi_effs(hn)
        }
    } else {
        xae_t12e_fn_effs(hn, cx)
    }
}

/// Worklist scan collecting a lower bound on the effects evaluating the queued `(expr . scope)` items performs.
/// Bodies of `lambda`s an expression merely creates are latent and skipped, except a `lambda` applied directly by
/// `funcall`; quoted data, `case` keys, nested definitions and pattern-binding forms are skipped too.
pub fn xae_t12e_scan(stk: Val, cx: Val, acc: Val) -> Val {
    if (!pairp(stk)) {
        acc
    } else {
        let e = head(head(stk));
        let env = tail(head(stk));
        let rem = tail(stk);
        let hn = xae_t12s_hd(e);
        if (!pairp(e)) {
            xae_t12e_scan(rem, cx, acc)
        } else if hn.is_none() {
            xae_t12e_scan(xae_t12e_push_all(e, env, rem), cx, acc)
        } else if env.contains_key(hn) {
            xae_t12e_scan(xae_t12e_push_all(tail(e), env, rem), cx, acc)
        } else if (al_truthy(&(xae_t12s_opaque_p(hn))) ||
            al_truthy(&(xae_t12s_def_head_p(hn))) ||
            (hn == "lambda") ||
            (hn == "match") ||
            (hn == "recv-match")) {
            xae_t12e_scan(rem, cx, acc)
        } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) && pairp(tail(e))) {
            let env2 = xae_t12e_shadow_bnds(head(tail(e)), env);
            xae_t12e_scan(xae_t12e_push_inits(head(tail(e)), (if (hn == "let*") { env2 } else { env }), xae_t12e_push_all(tail(tail(e)), env2, rem)), cx, acc)
        } else if (((hn == "bind") || (hn == "mv-let")) && pairp(tail(e)) && pairp(tail(tail(e)))) {
            xae_t12e_scan(cons(
                cons(nth(2, e), env),
                xae_t12e_push_all(tail(tail(tail(e))), xae_t12e_shadow(head(tail(e)), env), rem)
            ), cx, acc)
        } else if ((hn == "let") || (hn == "let*") || (hn == "par-let") || (hn == "bind") || (hn == "mv-let")) {
            xae_t12e_scan(rem, cx, acc)
        } else if (hn == "case") {
            xae_t12e_scan(if pairp(tail(e)) {
                cons(cons(head(tail(e)), env), xae_t12e_push_arms(tail(tail(e)), env, rem))
            } else {
                rem
            }, cx, acc)
        } else if ((hn == "funcall") &&
            al_truthy(&(xae_t12s_bi_p(hn, env, cx))) &&
            pairp(tail(e)) &&
            (xae_t12s_hd(head(tail(e))) == "lambda") &&
            pairp(tail(head(tail(e))))) {
            xae_t12e_scan(xae_t12e_push_all(xae_t12s_body(tail(tail(head(tail(e))))), xae_t12s_bind_params(head(tail(head(tail(e)))), env, cx), xae_t12e_push_all(tail(tail(e)), env, rem)), cx, acc)
        } else {
            xae_t12e_scan(xae_t12e_push_all(tail(e), env, rem), cx, xae_t12e_union(acc, xae_t12e_head_effs(hn, tail(e), env, cx)))
        }
    }
}

/// Top-level definitions in program order (inside `progn`, `module` and `__xa_mod_top` wrappers).
pub fn xae_t12e_top_defs(forms: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        let hn = xae_t12s_hd(f);
        if (((hn == "progn") || (hn == "module")) && al_truthy(&(xae_case_proper_p(f)))) {
            xae_t12e_top_defs(tail(forms), xae_t12e_top_defs(tail(f), acc))
        } else if ((hn == "__xa_mod_top") && (xae_proper_list_len_loop(f, 0) >= 3)) {
            xae_t12e_top_defs(tail(forms), xae_t12e_top_defs(vec![nth(2, f)], acc))
        } else if (al_truthy(&(xae_t12s_def_head_p(hn))) && (!xae_t12s_def_name(f).is_none())) {
            xae_t12e_top_defs(tail(forms), cons(f, acc))
        } else {
            xae_t12e_top_defs(tail(forms), acc)
        }
    }
}

/// Effects one top-level definition's body definitely performs, under the current effect table; nil for a name
/// defined more than once or a header with effect parameters (its effect depends on the call).
pub fn xae_t12e_def_effs(f: Val, cx: Val) -> Val {
    let hinfo = xae_parse_fn_hdr(head(tail(f)));
    let nm = xae_t12s_def_name(f);
    if ((al_map_get_or(xae_t12s_cx_counts(cx), nm, 0) > 1) || (!((al_at(hinfo, 3)).is_none()))) {
        None
    } else {
        let cx2 = vec![
            (al_at(hinfo, 0)).to_string(),
            al_at(hinfo, 2),
            xae_t12s_cx_sigs(cx),
            xae_t12s_cx_smap(cx),
            xae_t12s_cx_counts(cx),
            xae_t12s_cx_effmap(cx)
        ];
        xae_t12e_scan(xae_t12e_push_all(xae_t12s_body(tail(tail(tail(f)))), xae_t12s_bind_params(nth(2, f), HashMap::new(), cx2), None), cx2, None)
    }
}

/// One round over the top-level definitions: returns (values effmap changed).
pub fn xae_t12e_effs_round(defs: Val, cx: Val, effmap: Val, changed: bool) -> Val {
    if (!pairp(defs)) {
        (effmap, changed)
    } else {
        let cx1 = vec![
            None,
            HashMap::new(),
            xae_t12s_cx_sigs(cx),
            xae_t12s_cx_smap(cx),
            xae_t12s_cx_counts(cx),
            effmap
        ];
        let nm = xae_t12s_def_name(head(defs));
        let old = al_map_get_or(effmap, nm, None);
        let new = xae_t12e_union(old, xae_t12e_def_effs(head(defs), cx1));
        if (xae_proper_list_len_loop(new, 0) == xae_proper_list_len_loop(old, 0)) {
            xae_t12e_effs_round(tail(defs), cx, effmap, changed)
        } else {
            xae_t12e_effs_round(tail(defs), cx, map_put(effmap, nm, new), true)
        }
    }
}

/// Least fixpoint of the per-definition effect lower bounds across the call graph (bounded rounds; stopping early
/// only leaves effects out, which never refuses a program).
pub fn xae_t12e_effmap(defs: Val, cx: Val, effmap: Val, rounds: i64) -> Val {
    if (rounds <= 0) {
        effmap
    } else {
        let (m2, changed) = xae_t12e_effs_round(defs, cx, effmap, None);
        if al_truthy(&(changed)) {
            xae_t12e_effmap(defs, cx, m2, al_wrap((rounds - 1)))
        } else {
            m2
        }
    }
}

/// True when an annotation makes a definite POSITIVE effect claim that the compiler's `xa-gtyp-eff-claim-p` also
/// sees: a definite effect argument of a declared struct, a `fn` type with a definite effect clause (or a claiming
/// result), a builtin container, nullable or handle wrapping one, or a declared struct whose fields claim one.
pub fn xae_t12e_claim_p(te: Val, tps: Val, cx: Val, depth: i64) -> bool {
    let et = xae_t12s_resolve(te, xae_t12s_cx_smap(cx), tps, 32);
    if ((depth <= 0) || et.is_none()) {
        None
    } else if symbolp(et) {
        if tps.contains_key(xae_t12s_nm(et)) {
            None
        } else {
            xae_t12e_struct_claim_p(xae_t12s_nm(et), cx, depth)
        }
    } else if (!(pairp(et) && al_truthy(&(xae_case_proper_p(et))) && al_truthy(&(xae_t12s_nm(head(et)))))) {
        None
    } else if tps.contains_key(xae_t12s_hd(et)) {
        None
    } else {
        xae_t12e_claim_app_p(et, xae_t12s_hd(et), tps, cx, depth)
    }
}

/// `xae-t12e-claim-p` for a type constructor application.
pub fn xae_t12e_claim_app_p(et: Val, hd: String, tps: Val, cx: Val, depth: i64) -> bool {
    let n = xae_proper_list_len_loop(tail(et), 0);
    if ((hd == "fn") || (hd == "function")) {
        if (n == 3) {
            if (!(al_eq(xae_t12e_eff_of(nth(3, et)), sym("unk")))) {
                true
            } else {
                xae_t12e_claim_p(nth(2, et), tps, cx, al_wrap((depth - 1)))
            }
        } else if (n == 2) {
            xae_t12e_claim_p(nth(2, et), tps, cx, al_wrap((depth - 1)))
        } else {
            None
        }
    } else if ((hd == "vec") || (hd == "list") || (hd == "pvec") || (hd == "?") || (hd == "pid")) {
        (if (n >= 1) { xae_t12e_claim_p(head(tail(et)), tps, cx, al_wrap((depth - 1))) } else { None })
    } else if (hd == "map") {
        (if (n == 2) { xae_t12e_claim_p(nth(2, et), tps, cx, al_wrap((depth - 1))) } else { None })
    } else if vecp(xae_t12e_struct(hd, xae_t12s_cx_smap(cx))) {
        al_or(
            xae_t12e_pos_eff_arg_p(hd, tail(et), 0, xae_t12s_cx_smap(cx)),
            || xae_t12e_struct_claim_p(hd, cx, depth)
        )
    } else {
        None
    }
}

/// True when some definite effect argument (`!pure`, a capability or a capability list) of `(S a0 a1 ...)` sits at a
/// parameter of struct `S` that occurs in a positive position of its fields: an effect parameter used only where the
/// holder supplies values (a callback's parameter) makes no positive claim, as in the compiler's variance rule.
pub fn xae_t12e_pos_eff_arg_p(sn: String, args: Val, idx: i64, smap: Val) -> bool {
    if (!pairp(args)) {
        None
    } else if ((symbolp(head(args)) || pairp(head(args))) &&
        (!(al_eq(xae_t12e_eff_of(head(args)), sym("unk")))) &&
        al_truthy(&(head(xae_t12e_param_pol(sn, idx, smap, 6))))) {
        true
    } else {
        xae_t12e_pos_eff_arg_p(sn, tail(args), al_wrap((idx + 1)), smap)
    }
}

/// Polarity of parameter `idx` of declared struct `sn` across its field types, as `(positive-p . negative-p)`: a field
/// reads positively, a function type's parameters flip, its result and effect keep the polarity, builtin containers
/// keep it, a nested declared struct applies its own parameter's polarity, and any other type constructor is not
/// looked into (no occurrence). Depth-bounded; an unknown struct or index is `(nil . nil)`.
pub fn xae_t12e_param_pol(sn: String, idx: i64, smap: Val, depth: i64) -> Val {
    let st = xae_t12e_struct(sn, smap);
    if ((depth <= 0) || (!vecp(st)) || (idx >= xae_proper_list_len_loop(al_at(st, 0), 0))) {
        cons(None, None)
    } else {
        xae_t12e_occ(xae_t12e_push_pol(al_at(st, 1), true, None), nth(idx, al_at(st, 0)), smap, depth, cons(None, None))
    }
}

/// Pushes each type of a list onto the polarity worklist with polarity `pol`.
pub fn xae_t12e_push_pol(xs: Val, pol: bool, rem: Val) -> Val {
    if (!pairp(xs)) {
        rem
    } else {
        xae_t12e_push_pol(tail(xs), pol, cons(cons(head(xs), pol), rem))
    }
}

/// Pushes the arguments of a nested declared struct application, each with the polarity its parameter has there.
pub fn xae_t12e_push_nested(sn: String, args: Val, idx: i64, pol: bool, smap: Val, depth: i64, rem: Val) -> Val {
    if (!pairp(args)) {
        rem
    } else {
        let pp = xae_t12e_param_pol(sn, idx, smap, al_wrap((depth - 1)));
        let r1 = (if al_truthy(&(head(pp))) { cons(cons(head(args), pol), rem) } else { rem });
        let r2 = (if al_truthy(&(tail(pp))) { cons(cons(head(args), (!al_truthy(&(pol)))), r1) } else { r1 });
        xae_t12e_push_nested(sn, tail(args), al_wrap((idx + 1)), pol, smap, depth, r2)
    }
}

/// Worklist of `(type . positive-p)` items accumulating whether parameter `target` occurs positively / negatively.
pub fn xae_t12e_occ(stk: Val, target: Val, smap: Val, depth: i64, acc: Val) -> Val {
    if (!pairp(stk)) {
        acc
    } else {
        let ty = head(head(stk));
        let pol = tail(head(stk));
        let rem = tail(stk);
        let hd = xae_t12s_hd(ty);
        if symbolp(ty) {
            xae_t12e_occ(rem, target, smap, depth, if (xae_t12s_nm(ty) == target) {
                (if al_truthy(&(pol)) { cons(true, tail(acc)) } else { cons(head(acc), true) })
            } else {
                acc
            })
        } else if (!(pairp(ty) && al_truthy(&(xae_case_proper_p(ty))))) {
            xae_t12e_occ(rem, target, smap, depth, acc)
        } else if hd.is_none() {
            xae_t12e_occ(xae_t12e_push_pol(ty, pol, rem), target, smap, depth, acc)
        } else if ((hd == "fn") || (hd == "function")) {
            xae_t12e_occ(xae_t12e_push_pol((if pairp(tail(ty)) { tail(tail(ty)) } else { None }), pol, xae_t12e_push_pol((if pairp(tail(ty)) { head(tail(ty)) } else { None }), (!al_truthy(&(pol))), rem)), target, smap, depth, acc)
        } else if ((hd == "vec") ||
            (hd == "list") ||
            (hd == "pvec") ||
            (hd == "?") ||
            (hd == "map") ||
            (hd == "or")) {
            xae_t12e_occ(xae_t12e_push_pol(tail(ty), pol, rem), target, smap, depth, acc)
        } else if vecp(xae_t12e_struct(hd, smap)) {
            xae_t12e_occ(xae_t12e_push_nested(hd, tail(ty), 0, pol, smap, depth, rem), target, smap, depth, acc)
        } else {
            xae_t12e_occ(rem, target, smap, depth, acc)
        }
    }
}

/// True when a declared struct's own field types make a definite positive claim (its own parameters claim nothing).
pub fn xae_t12e_struct_claim_p(nm: Val, cx: Val, depth: i64) -> bool {
    let st = (if nm.is_none() { None } else { xae_t12e_struct(nm, xae_t12s_cx_smap(cx)) });
    if vecp(st) {
        xae_t12e_fields_claim_p(al_at(st, 1), xae_t12e_tpset(al_at(st, 0), HashMap::new()), cx, al_wrap((depth - 1)))
    } else {
        None
    }
}

/// Set of a struct header's parameter names.
pub fn xae_t12e_tpset(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        acc
    } else {
        xae_t12e_tpset(tail(ps), (if head(ps).is_none() { acc } else { map_put(acc, head(ps), true) }))
    }
}

/// True when some field type makes a definite positive claim.
pub fn xae_t12e_fields_claim_p(ftys: Val, tps: Val, cx: Val, depth: i64) -> bool {
    if (!pairp(ftys)) {
        None
    } else if al_truthy(&(xae_t12e_claim_p(head(ftys), tps, cx, depth))) {
        true
    } else {
        xae_t12e_fields_claim_p(tail(ftys), tps, cx, depth)
    }
}

/// True when nominal source `s` (`#(nom n effs)`) with a non-empty effect lower bound meets a target that resolves
/// to the same struct applied to `!pure`.
pub fn xae_t12e_nom_pure_bad_p(te: Val, tps: Val, s: Val, cx: Val) -> bool {
    let et = xae_t12s_resolve(te, xae_t12s_cx_smap(cx), tps, 32);
    if al_eq(xae_t12s_tag(s), sym("nom")) {
        if (!((al_at(s, 2)).is_none())) {
            if pairp(et) {
                if al_truthy(&(xae_case_proper_p(et))) {
                    if (xae_proper_list_len_loop(et, 0) == 2) {
                        if (xae_t12s_hd(et) == al_at(s, 1)) {
                            if (!(tps.contains_key(al_at(s, 1)))) {
                                if xae_t12e_eff_of(head(tail(et))).is_none() {
                                    if (!(al_eq(xae_t12e_eff_of(head(tail(et))), sym("unk")))) {
                                        head(xae_t12e_param_pol(al_at(s, 1), 0, xae_t12s_cx_smap(cx), 6))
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

/// Element type of a resolved `(vec T ...)` / `(list T)` target with head `hd`, or nil.
pub fn xae_t12e_elem_of(te: Val, tps: Val, cx: Val, hd: String) -> Val {
    let et = xae_t12s_resolve(te, xae_t12s_cx_smap(cx), tps, 32);
    if (pairp(et) &&
        al_truthy(&(xae_case_proper_p(et))) &&
        (xae_t12s_hd(et) == hd) &&
        pairp(tail(et)) &&
        ((hd == "vec") || tail(tail(et)).is_none())) {
        head(tail(et))
    } else {
        None
    }
}

/// Element type of a source container type: a vector or list literal's join, or a declared container's element.
pub fn xae_t12e_src_elem(s: Val) -> Val {
    let tg = xae_t12s_tag(s);
    if (al_eq(tg, sym("vlit")) || al_eq(tg, sym("llit")) || al_eq(tg, sym("lst"))) {
        al_at(s, 1)
    } else if (al_eq(tg, sym("bare")) && (s.len() > 3)) {
        al_at(s, 3)
    } else if (al_eq(tg, sym("vn")) && (s.len() > 4)) {
        al_at(s, 4)
    } else {
        None
    }
}

/// Display of a source type for an effect-flow diagnostic, `(vec (router !io))` style.
pub fn xae_t12e_src_disp(s: Val) -> String {
    let tg = xae_t12s_tag(s);
    if al_eq(tg, sym("nom")) {
        xae_t12e_nom_disp(s)
    } else if al_eq(tg, sym("vlit")) {
        concat("(vec ", xae_t12e_nom_disp(al_at(s, 1)), ")")
    } else if (al_eq(tg, sym("llit")) || al_eq(tg, sym("lst"))) {
        concat("(list ", xae_t12e_src_disp(al_at(s, 1)), ")")
    } else if al_eq(tg, sym("any")) {
        "any"
    } else {
        xae_t12s_disp(s)
    }
}

/// True when a source value carrying a definite effect cannot flow into the target: a nominal effect value, or a
/// vector / list whose nominal elements carry one, against the same struct applied to `!pure`.
pub fn xae_t12e_eff_src_bad_p(te: Val, tps: Val, s: Val, cx: Val) -> bool {
    let tg = xae_t12s_tag(s);
    if al_eq(tg, sym("nom")) {
        xae_t12e_nom_pure_bad_p(te, tps, s, cx)
    } else if (al_eq(tg, sym("vlit")) || al_eq(tg, sym("bare")) || al_eq(tg, sym("vn"))) {
        let el = xae_t12e_elem_of(te, tps, cx, "vec");
        if (!el.is_none()) {
            xae_t12e_nom_pure_bad_p(el, tps, xae_t12e_src_elem(s), cx)
        } else {
            None
        }
    } else if (al_eq(tg, sym("llit")) || al_eq(tg, sym("lst"))) {
        let el = xae_t12e_elem_of(te, tps, cx, "list");
        if (!el.is_none()) {
            xae_t12e_nom_pure_bad_p(el, tps, xae_t12e_src_elem(s), cx)
        } else {
            None
        }
    } else {
        None
    }
}

/// Display of a target annotation: call-site length and type parameters print as `_`, and a bare declared struct
/// prints as `struct:<name>`, as in the compiler's diagnostics.
pub fn xae_t12e_tgt_disp(te: Val, tps: Val, cx: Val, call: bool) -> String {
    let et = xae_t12s_resolve(te, xae_t12s_cx_smap(cx), tps, 32);
    if (symbolp(et) &&
        (!tps.contains_key(xae_t12s_nm(et))) &&
        vecp(xae_t12e_struct(xae_t12s_nm(et), xae_t12s_cx_smap(cx)))) {
        concat("struct:", xae_t12s_nm(et))
    } else if et.is_none() {
        xae_t12s_fmt(te)
    } else if al_truthy(&(call)) {
        xae_t12s_fmt(xae_t12s_subst(et, xae_t12e_under_map(map_keys(tps), HashMap::new())))
    } else {
        xae_t12s_fmt(et)
    }
}

/// Maps each type parameter name to the `_` placeholder.
pub fn xae_t12e_under_map(ks: Val, acc: Val) -> Val {
    if (!pairp(ks)) {
        acc
    } else {
        xae_t12e_under_map(tail(ks), map_put(acc, head(ks), sym("_")))
    }
}

/// Error text when source type `s` cannot flow into target annotation `te` for an effect reason, else nil: a value
/// with a definite effect against a `!pure` claim, or a definitely-`any` value against any definite positive claim.
pub fn xae_t12e_flow_bad(te: Val, tps: Val, s: Val, cx: Val, call: bool) -> Val {
    if (te.is_none() || s.is_none()) {
        None
    } else if al_eq(xae_t12s_tag(s), sym("any")) {
        if al_truthy(&(xae_t12e_claim_p(te, tps, cx, 8))) {
            concat("expected ", xae_t12e_tgt_disp(te, tps, cx, call), ", got any")
        } else {
            None
        }
    } else if al_truthy(&(xae_t12e_eff_src_bad_p(te, tps, s, cx))) {
        concat("expected ", xae_t12e_tgt_disp(te, tps, cx, call), ", got ", xae_t12e_src_disp(s))
    } else {
        None
    }
}

/// Definite effect set of a target that resolves to a `fn` type with a definite effect clause (nil for `!pure`),
/// or `unk` for every other target.
pub fn xae_t12e_fn_eff(te: Val, tps: Val, cx: Val) -> Val {
    let et = xae_t12s_resolve(te, xae_t12s_cx_smap(cx), tps, 32);
    if (pairp(et) &&
        al_truthy(&(xae_case_proper_p(et))) &&
        ((xae_t12s_hd(et) == "fn") || (xae_t12s_hd(et) == "function")) &&
        (xae_proper_list_len_loop(et, 0) == 4)) {
        xae_t12e_eff_of(nth(3, et))
    } else {
        sym("unk")
    }
}

/// Checks one call argument of static type `s` against parameter annotation `te`. A `fn` parameter with a definite
/// effect clause refuses a definitely-`any` value, and a pure one also a function with a definite effect, with the
/// compiler's capability diagnostics; every other target goes through `xae-t12e-flow-bad`.
pub fn xae_t12e_chk_arg(callee: String, te: Val, tps: Val, s: Val, cx: Val) -> Val {
    let fe = (if te.is_none() { sym("unk") } else { xae_t12e_fn_eff(te, tps, cx) });
    if te.is_none() {
        true
    } else if al_eq(fe, sym("unk")) {
        let bad = xae_t12e_flow_bad(te, tps, s, cx, true);
        if bad.is_none() {
            true
        } else {
            xae_t12s_fail(cx, concat("argument to ", callee, " ", bad))
        }
    } else if al_eq(xae_t12s_tag(s), sym("any")) {
        xae_raise(concat("Capability error in ", xae_t12s_cx_fn(cx), ": polymorphic or dynamic effect argument to ", callee, " exceeds expected ", xae_t12e_eff_disp(fe)))
    } else if (fe.is_none() && al_eq(xae_t12s_tag(s), sym("fnref")) && (!((al_at(s, 1)).is_none()))) {
        xae_raise(concat("Capability error in ", xae_t12s_cx_fn(cx), ": argument to ", callee, " has effect ", xae_t12e_eff_disp(al_at(s, 1)), " exceeding expected ()"))
    } else {
        true
    }
}

/// Constructor signatures for structs without parameters: `make-<s>` takes the declared field types in order
/// (a generic struct's fields mention its parameters, so its constructor is not checked this way).
pub fn xae_t12e_ctor_sigs(ks: Val, smap: Val, counts: Val, sigs: Val) -> Val {
    if (!pairp(ks)) {
        sigs
    } else {
        let st = xae_t12e_struct(head(ks), smap);
        let cn = concat("make-", head(ks));
        xae_t12e_ctor_sigs(tail(ks), smap, counts, if (vecp(st) &&
                (al_at(st, 0)).is_none() &&
                (!sigs.contains_key(cn)) &&
                (al_map_get_or(counts, cn, 0) == 0)) {
            map_put(sigs, cn, vec![
                HashMap::new(),
                xae_t12s_param_stys(xae_t12e_pseudo_params(al_at(st, 1), None), smap, HashMap::new(), None),
                None,
                xae_proper_list_len_loop(al_at(st, 1), 0),
                al_at(st, 1)
            ])
        } else {
            sigs
        })
    }
}

/// Field types as `(f T)` pseudo parameter specs, for `xae-t12s-param-stys`.
pub fn xae_t12e_pseudo_params(ftys: Val, acc: Val) -> Val {
    if (!pairp(ftys)) {
        reverse(acc)
    } else {
        xae_t12e_pseudo_params(tail(ftys), cons(vec![sym("f"), head(ftys)], acc))
    }
}

/// Raw parameter annotations and type-parameter set of a callee form whose signature is certain: an unshadowed
/// top-level definition (or generated constructor) name, or a `lambda` literal with a positional parameter list.
pub fn xae_t12e_callee_ptes(f: Val, env: Val, cx: Val) -> Val {
    if symbolp(f) {
        let nm = xae_t12s_nm(f);
        let sig = (if (nm.is_none() || env.contains_key(nm)) { None } else { xae_t12s_cx_sigs(cx).get(nm) });
        if vecp(sig) {
            cons(al_at(sig, 4), al_at(sig, 0))
        } else {
            None
        }
    } else if ((xae_t12s_hd(f) == "lambda") &&
        (!env.contains_key("lambda")) &&
        pairp(tail(f)) &&
        (!al_truthy(&(xae_t12s_variadic_p(head(tail(f))))))) {
        cons(xae_t12_raw_param_tys(head(tail(f)), None), xae_t12s_cx_tps(cx))
    } else {
        None
    }
}

/// Checks each argument against the matching parameter annotation for the effect-claim rules only.
pub fn xae_t12e_chk_each(callee: String, ptes: Val, tps: Val, args: Val, env: Val, cx: Val) -> Val {
    if ((!pairp(ptes)) || (!pairp(args))) {
        true
    } else {
        xae_t12e_chk_arg(callee, head(ptes), tps, xae_t12s_sty(head(args), env, cx), cx);
        xae_t12e_chk_each(callee, tail(ptes), tps, tail(args), env, cx)
    }
}

/// Checks `(funcall f a ...)` of a callee with a certain signature against its parameters' effect claims, reporting
/// the compiler's `argument to funcall` / `argument to apply` diagnostics.
pub fn xae_t12e_chk_funcall(callee: String, f: Val, args: Val, env: Val, cx: Val) -> Val {
    let pr = xae_t12e_callee_ptes(f, env, cx);
    if (pr.is_none() ||
        (!(xae_proper_list_len_loop(head(pr), 0) == xae_proper_list_len_loop(args, 0)))) {
        true
    } else {
        xae_t12e_chk_each(callee, head(pr), tail(pr), args, env, cx)
    }
}

/// Checks `(apply f a ... (list b ...))` whose spread argument is a literal list, as the call it spreads into.
pub fn xae_t12e_chk_apply(f: Val, rest: Val, env: Val, cx: Val) -> Val {
    let lst = xae_t12s_last(rest);
    if ((xae_t12s_hd(lst) == "list") &&
        (!env.contains_key("list")) &&
        al_truthy(&(xae_case_proper_p(lst)))) {
        xae_t12e_chk_funcall("apply", f, append(xae_t12e_butlast(rest, None), tail(lst)), env, cx)
    } else {
        true
    }
}

/// All but the last element of a non-empty proper list.
pub fn xae_t12e_butlast(xs: Val, acc: Val) -> Val {
    if (!pairp(tail(xs))) {
        reverse(acc)
    } else {
        xae_t12e_butlast(tail(xs), cons(head(xs), acc))
    }
}

/// Validates type annotations inside any 3-element `(x T pred)` inline predicate of a `lambda` parameter list.
pub fn xae_t12e_validate_lam_preds(ps: Val, smap: Val, tpset: Val, effset: Val) -> bool {
    if (!pairp(ps)) {
        true
    } else {
        let p = head(ps);
        if (pairp(p) && pairp(tail(p)) && pairp(tail(tail(p))) && tail(tail(tail(p))).is_none()) {
            xae_validate_expr_types(nth(2, p), smap, tpset, effset);
        } else {
            true;
        }
        xae_t12e_validate_lam_preds(tail(ps), smap, tpset, effset)
    }
}

/// Splits a `lambda` `-> rawret` annotation into `(base-ret . pred-over-__xa_lrr-or-nil)`, mirroring `xa-ref-lam-ret-pred`.
pub fn xae_t12e_split_lam_ret(rawret: Val, smap: Val, tpset: Val) -> Val {
    let ps = xae_t12_preds_for(rawret, smap, tpset, sym("__xa_lrr"));
    if pairp(ps) {
        cons(
            (if al_truthy(&(xae_t12_refine_p(rawret, smap, tpset))) { head(rawret) } else { rawret }),
            xae_t12_conj(ps)
        )
    } else if (pairp(rawret) &&
        al_truthy(&(xae_case_proper_p(rawret))) &&
        (xae_proper_list_len_loop(rawret, 0) == 2) &&
        (!head(rawret).is_none()) &&
        al_truthy(&(xae_t12_ret_pred_form_p(head(tail(rawret)), smap, tpset)))) {
        let ps2 = xae_t12_preds_for(head(rawret), smap, tpset, sym("__xa_lrr"));
        if ps2.is_none() {
            cons(rawret, None)
        } else {
            let p2 = xae_t12_rebind_pred(head(tail(rawret)), "result", sym("__xa_lrr"));
            cons(
                if al_truthy(&(xae_t12_refine_p(head(rawret), smap, tpset))) {
                    head(head(rawret))
                } else {
                    head(rawret)
                },
                xae_t12_conj(append(ps2, vec![p2]))
            )
        }
    } else {
        cons(rawret, None)
    }
}

/// Builds always-on entry guard forms for every refined parameter `(x T)` or `(x T pred)` of a `lambda`.
// local
fn xae_t12e_lam_param_guards(ps: Val, smap: Val, tpset: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        let p = head(ps);
        if al_truthy(&(xae_rest_marker_p(p))) {
            reverse(acc)
        } else if (pairp(p) && symbolp(head(p)) && (!head(p).is_none()) && pairp(tail(p))) {
            let nm = head(p);
            let tps = xae_t12_preds_for(head(tail(p)), smap, tpset, nm);
            let preds = if (pairp(tail(tail(p))) && tail(tail(tail(p))).is_none()) {
                append(tps, vec![nth(2, p)])
            } else {
                tps
            };
            let g = if preds.is_none() {
                None
            } else {
                vec![
                    sym("if"),
                    xae_t12_conj(preds),
                    None,
                    vec![
                        sym("__xa_b_error"),
                        concat("Type error: lambda parameter ", nm.to_string(), " failed refinement check")
                    ]
                ]
            };
            xae_t12e_lam_param_guards(tail(ps), smap, tpset, (if g.is_none() { acc } else { cons(g, acc) }))
        } else {
            xae_t12e_lam_param_guards(tail(ps), smap, tpset, acc)
        }
    }
}

/// Wraps a `lambda` body with its always-on parameter and return refinement checks, mirroring `xa-ref-rw-lam`.
pub fn xae_t12e_wrap_lam_body(ps: Val, ret_pred: Val, body: Val, smap: Val, tpset: Val) -> Val {
    let gs = xae_t12e_lam_param_guards(ps, smap, tpset, None);
    let body1 = if ret_pred.is_none() {
        body
    } else {
        {
            let bexpr = (if (pairp(body) && tail(body).is_none()) { head(body) } else { cons(sym("progn"), body) });
            vec![
                vec![
                    sym("let"),
                    vec![vec![sym("__xa_lrr"), bexpr]],
                    vec![
                        sym("if"),
                        ret_pred,
                        sym("__xa_lrr"),
                        vec![sym("__xa_b_error"), "Type error: lambda return failed refinement check"]
                    ]
                ]
            ]
        }
    };
    if gs.is_none() {
        body1
    } else {
        append(gs, body1)
    }
}

/// Splits a container type into `#(kind key-type elem-type)` (`kind` in `'list`, `'vec`, `'pvec`, `'map`, `'uniq`), or nil.
pub fn xae_t12e_ctr_parts(u: Val, smap: Val) -> Val {
    if (!(pairp(u) && al_truthy(&(xae_case_proper_p(u))) && symbolp(head(u)) && (!head(u).is_none()))) {
        None
    } else {
        let h = string_downcase(head(u).to_string());
        let n = xae_proper_list_len_loop(u, 0);
        if (!((xae_lookup_tdecl_arity(h, smap)).is_none())) {
            None
        } else if ((n == 2) && (h == "list")) {
            vec![sym("list"), None, head(tail(u))]
        } else if ((n == 2) && ((h == "vec") || (h == "vector"))) {
            vec![sym("vec"), None, head(tail(u))]
        } else if ((n == 2) && (h == "pvec")) {
            vec![sym("pvec"), None, head(tail(u))]
        } else if ((n == 3) && ((h == "vec") || (h == "vector")) && al_truthy(&(xae_t12_len_idx_p(nth(2, u))))) {
            vec![sym("vec"), None, head(tail(u))]
        } else if ((n == 3) && (h == "map")) {
            vec![sym("map"), head(tail(u)), nth(2, u)]
        } else if ((n == 2) && (h == "!vec")) {
            vec![sym("uniq"), None, head(tail(u))]
        } else if ((n == 3) && (h == "!vec") && al_truthy(&(xae_t12_len_idx_p(nth(2, u))))) {
            vec![sym("uniq"), None, head(tail(u))]
        } else if ((n == 3) && (h == "!map")) {
            vec![sym("uniq"), head(tail(u)), nth(2, u)]
        } else {
            None
        }
    }
}

/// Cycle-safe wrapper around `xae-t12-preds-for` for container elements, keeping visited alias names in `seen`.
// local
fn xae_t12e_el_preds(texpr: Val, smap: Val, tpset: Val, to: Val, seen: Val) -> Val {
    if al_truthy(&(xae_t12_opt_type_p(texpr))) {
        let inner = xae_t12e_el_preds(head(tail(texpr)), smap, tpset, to, seen);
        if inner.is_none() {
            None
        } else {
            vec![vec![sym("if"), vec![sym("null"), to], true, xae_t12_conj(inner)]]
        }
    } else if (symbolp(texpr) && (!texpr.is_none()) && seen.contains_key(string_downcase(texpr.to_string()))) {
        None
    } else {
        let r = xae_t12_refine_of(texpr, smap, tpset);
        if (!r.is_none()) {
            xae_t12_lvl_preds(tail(r), head(r), to, None)
        } else {
            let rnm = xae_t12_recal_name(texpr, smap, tpset);
            if ((!(rnm == "")) && seen.contains_key(rnm)) {
                None
            } else if (!((xae_t15_rec_refine_preds(texpr, smap, tpset, to)).is_none())) {
                xae_t15_rec_refine_preds(texpr, smap, tpset, to)
            } else {
                xae_t12e_ctr_preds_for(texpr, smap, tpset, to, seen)
            }
        }
    }
}

/// Builds the `__xae_b_ref_all` predicate list for a container type or container-alias name bound to `to`, or nil.
pub fn xae_t12e_ctr_preds_for(texpr: Val, smap: Val, tpset: Val, to: Val, seen: Val) -> Val {
    if (symbolp(texpr) && (!texpr.is_none()) && (!al_truthy(&(xae_sym_bang_p(texpr))))) {
        let nm = string_downcase(texpr.to_string());
        if (tpset.contains_key(nm) || seen.contains_key(nm)) {
            None
        } else {
            let arec = xae_lookup_alias(nm, smap);
            if (arec.is_none() || (!((al_at(arec, 0)).is_none()))) {
                None
            } else {
                let rhs = al_at(arec, 1);
                if al_truthy(&(xae_t12_opt_type_p(rhs))) {
                    let inner = xae_t12e_ctr_preds_for(head(tail(rhs)), smap, tpset, to, map_put(seen, nm, true));
                    if inner.is_none() {
                        None
                    } else {
                        vec![vec![sym("if"), vec![sym("null"), to], true, xae_t12_conj(inner)]]
                    }
                } else {
                    xae_t12e_ctr_preds_for(rhs, smap, tpset, to, map_put(seen, nm, true))
                }
            }
        }
    } else if al_truthy(&(xae_t12_opt_type_p(texpr))) {
        let inner = xae_t12e_ctr_preds_for(head(tail(texpr)), smap, tpset, to, seen);
        if inner.is_none() {
            None
        } else {
            vec![vec![sym("if"), vec![sym("null"), to], true, xae_t12_conj(inner)]]
        }
    } else {
        let parts = xae_t12e_ctr_parts(texpr, smap);
        if parts.is_none() {
            None
        } else {
            let kind = al_at(parts, 0);
            let kt = al_at(parts, 1);
            let vt = al_at(parts, 2);
            let kps = (if kt.is_none() { None } else { xae_t12e_el_preds(kt, smap, tpset, sym("__xa_re"), seen) });
            let vps = (if vt.is_none() { None } else { xae_t12e_el_preds(vt, smap, tpset, sym("__xa_re"), seen) });
            if al_eq(kind, sym("uniq")) {
                if (pairp(kps) || pairp(vps)) {
                    xae_raise("Type error: refined element type in a unique container is not supported; use (vec T) / (map K V)")
                } else {
                    None
                }
            } else if (kps.is_none() && vps.is_none()) {
                None
            } else {
                vec![
                    vec![
                        sym("__xae_b_ref_all"),
                        vec![sym("quote"), kind],
                        to,
                        if kps.is_none() {
                            None
                        } else {
                            vec![sym("lambda"), vec![sym("__xa_re")], xae_t12_conj(kps)]
                        },
                        if vps.is_none() {
                            None
                        } else {
                            vec![sym("lambda"), vec![sym("__xa_re")], xae_t12_conj(vps)]
                        }
                    ]
                ]
            }
        }
    }
}

/// Tail-recursive list element refinement loop for internal `__xae_b_ref_all`.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_t12e_all_list_d(xs: Val, vf: Val, genv: Val, d: i64) -> Val {
    if (!pairp(xs)) {
        (true, genv)
    } else {
        let (r, ng) = xae_apply_tail_d(vf, vec![head(xs)], genv, d);
        if al_truthy(&(xae_single(r))) {
            xae_t12e_all_list_d(tail(xs), vf, ng, d)
        } else {
            (None, ng)
        }
    }
}

/// Tail-recursive vector element refinement loop for internal `__xae_b_ref_all`.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_t12e_all_vec_d(v: Val, vf: Val, i: i64, n: i64, genv: Val, d: i64) -> Val {
    if (i >= n) {
        (true, genv)
    } else {
        let (r, ng) = xae_apply_tail_d(vf, vec![al_at(v, i)], genv, d);
        if al_truthy(&(xae_single(r))) {
            xae_t12e_all_vec_d(v, vf, al_wrap((i + 1)), n, ng, d)
        } else {
            (None, ng)
        }
    }
}

/// Tail-recursive persistent-vector element refinement loop using unshadowable `xa-pvec-ref`.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_t12e_all_pvec_d(v: Val, vf: Val, i: i64, n: i64, genv: Val, d: i64) -> Val {
    if (i >= n) {
        (true, genv)
    } else {
        let (r, ng) = xae_apply_tail_d(vf, vec![xa_pvec_ref(v, i)], genv, d);
        if al_truthy(&(xae_single(r))) {
            xae_t12e_all_pvec_d(v, vf, al_wrap((i + 1)), n, ng, d)
        } else {
            (None, ng)
        }
    }
}

/// Tail-recursive map key/value refinement loop for internal `__xae_b_ref_all`.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_t12e_all_map_d(m: Val, ks: Val, kf: Val, vf: Val, genv: Val, d: i64) -> Val {
    if (!pairp(ks)) {
        (true, genv)
    } else {
        let k = head(ks);
        let (kok, ng1) = (if kf.is_none() { (true, genv) } else { xae_apply_tail_d(kf, vec![k], genv, d) });
        if (!al_truthy(&(xae_single(kok)))) {
            (None, ng1)
        } else {
            let (vok, ng2) = (if vf.is_none() { (true, ng1) } else { xae_apply_tail_d(vf, vec![m.get(k)], ng1, d) });
            if (!al_truthy(&(xae_single(vok)))) {
                (None, ng2)
            } else {
                xae_t12e_all_map_d(m, tail(ks), kf, vf, ng2, d)
            }
        }
    }
}

/// Tail-recursive `(key . val)` pair refinement loop for wrapped nan-map entries.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_t12e_all_pairs_d(ps: Val, kf: Val, vf: Val, genv: Val, d: i64) -> Val {
    if (!pairp(ps)) {
        (true, genv)
    } else {
        let p = head(ps);
        let (kok, ng1) = (if kf.is_none() { (true, genv) } else { xae_apply_tail_d(kf, vec![head(p)], genv, d) });
        if (!al_truthy(&(xae_single(kok)))) {
            (None, ng1)
        } else {
            let (vok, ng2) = (if vf.is_none() { (true, ng1) } else { xae_apply_tail_d(vf, vec![tail(p)], ng1, d) });
            if (!al_truthy(&(xae_single(vok)))) {
                (None, ng2)
            } else {
                xae_t12e_all_pairs_d(tail(ps), kf, vf, ng2, d)
            }
        }
    }
}

/// Evaluates internal `(__xae_b_ref_all kind container key-fn val-fn)` shadow-proof element checks.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_t12e_eval_ref_all_d(args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    let (vals, ng) = xae_eval_args_d(args, lenv, genv, d);
    let kind = head(vals);
    let ctr = head(tail(vals));
    let kf = nth(2, vals);
    let vf = nth(3, vals);
    if al_eq(kind, sym("list")) {
        xae_t12e_all_list_d(ctr, vf, ng, d)
    } else if al_eq(kind, sym("vec")) {
        if al_truthy(&(xae_vecp(ctr))) {
            let u = xae_vec_unwrap(ctr);
            xae_t12e_all_vec_d(u, vf, 0, u.len(), ng, d)
        } else {
            (true, ng)
        }
    } else if al_eq(kind, sym("pvec")) {
        if al_truthy(&(xa_pvec_ok_p(ctr))) {
            xae_t12e_all_pvec_d(ctr, vf, 0, xa_pvec_len(ctr), ng, d)
        } else {
            (true, ng)
        }
    } else if al_eq(kind, sym("map")) {
        if al_truthy(&(xae_nan_map_p(ctr))) {
            let bm = xae_nan_map_base(ctr);
            let (bok, ng1) = xae_t12e_all_map_d(bm, map_keys(bm), kf, vf, ng, d);
            if al_truthy(&(bok)) {
                xae_t12e_all_pairs_d(xae_nan_map_entries(ctr), kf, vf, ng1, d)
            } else {
                (None, ng1)
            }
        } else if al_truthy(&(xae_mapp(ctr))) {
            xae_t12e_all_map_d(ctr, map_keys(ctr), kf, vf, ng, d)
        } else {
            (true, ng)
        }
    } else {
        (true, ng)
    }
}

/// Resolves a declared binder type (peeling `?` and following container-alias chains) to `#(kind kt vt)` or nil.
// local
fn xae_t12e_wr_parts(rawt: Val, smap: Val, tpset: Val, depth: i64) -> Val {
    if (rawt.is_none() || (depth > 16)) {
        None
    } else {
        let u = xae_t12_unwrap_opt(rawt);
        if (symbolp(u) && (!u.is_none()) && (!tpset.contains_key(string_downcase(u.to_string())))) {
            let arec = xae_lookup_alias(string_downcase(u.to_string()), smap);
            if ((!arec.is_none()) && (al_at(arec, 0)).is_none()) {
                xae_t12e_wr_parts(al_at(arec, 1), smap, tpset, al_wrap((depth + 1)))
            } else {
                None
            }
        } else {
            xae_t12e_ctr_parts(u, smap)
        }
    }
}

/// Peels `(progn ... last)` wrappers off a write receiver expression so `(vec-set (progn xs) 0 v)` stays tracked.
// local
fn xae_t12e_wr_recv(c: Val) -> Val {
    if (pairp(c) &&
        symbolp(head(c)) &&
        (!head(c).is_none()) &&
        (string_downcase(head(c).to_string()) == "progn") &&
        pairp(tail(c)) &&
        al_truthy(&(xae_case_proper_p(c)))) {
        xae_t12e_wr_recv(head(reverse(c)))
    } else {
        c
    }
}

/// Extends write-check scope `env` with a parameter or `bind` variable list.
// local
fn xae_t12e_wr_env_params(ps: Val, env: Val) -> Val {
    if (!pairp(ps)) {
        env
    } else {
        let p = head(ps);
        if (pairp(p) && symbolp(head(p)) && (!head(p).is_none()) && pairp(tail(p))) {
            xae_t12e_wr_env_params(tail(ps), map_put(env, string_downcase(head(p).to_string()), head(tail(p))))
        } else if (symbolp(p) && (!p.is_none())) {
            xae_t12e_wr_env_params(tail(ps), map_put(env, string_downcase(p.to_string()), sym("shadow")))
        } else {
            xae_t12e_wr_env_params(tail(ps), env)
        }
    }
}

/// Extends write-check scope `env` with one `let`/`let*` binding `(lhs init)`, propagating untyped aliases of tracked vars.
// local
fn xae_t12e_wr_env_let1(b: Val, oenv: Val, env: Val) -> Val {
    if (!(pairp(b) && pairp(tail(b)) && tail(tail(b)).is_none())) {
        env
    } else {
        let lhs = head(b);
        if (pairp(lhs) && symbolp(head(lhs)) && (!head(lhs).is_none()) && pairp(tail(lhs))) {
            map_put(env, string_downcase(head(lhs).to_string()), head(tail(lhs)))
        } else if (symbolp(lhs) && (!lhs.is_none())) {
            let rc = xae_t12e_wr_recv(head(tail(b)));
            let ty = if (symbolp(rc) && (!rc.is_none())) {
                al_map_get_or(oenv, string_downcase(rc.to_string()), None)
            } else {
                None
            };
            map_put(env, string_downcase(lhs.to_string()), (if (ty.is_none() || al_eq(ty, sym("shadow"))) { sym("shadow") } else { ty }))
        } else {
            env
        }
    }
}

/// Wraps a written element or merged map expression in a runtime refinement check under `--check-contracts`.
// local
fn xae_t12e_wr_wrap(expr: Val, etype: Val, smap: Val, tpset: Val, hs: String, rc: Val, mid: String) -> Val {
    let ps = (if etype.is_none() { None } else { xae_t12_preds_for(etype, smap, tpset, sym("__xa_rv")) });
    if ps.is_none() {
        expr
    } else {
        vec![
            sym("let"),
            vec![vec![sym("__xa_rv"), expr]],
            vec![
                sym("if"),
                xae_t12_conj(ps),
                sym("__xa_rv"),
                vec![
                    sym("__xa_b_error"),
                    concat("Contract violation: ", hs, " ", mid, " ", rc.to_string(), " failed refinement check")
                ]
            ]
        ]
    }
}

/// Rewrites a direct container write node (`vec-set`, `put`, `map-put`, `pvec-set`, `pvec-push`, `map-merge`).
// local
fn xae_t12e_wr_fix_direct(node: Val, env: Val, smap: Val, tpset: Val) -> Val {
    let hs = if (pairp(node) && symbolp(head(node)) && (!head(node).is_none())) {
        string_downcase(head(node).to_string())
    } else {
        ""
    };
    let is_wr = (
        (hs == "vec-set") ||
        (
            (hs == "put") ||
            ((hs == "map-put") || ((hs == "pvec-set") || ((hs == "pvec-push") || (hs == "map-merge"))))
        )
    );
    let n = (if al_truthy(&(is_wr)) { xae_proper_list_len_loop(node, 0) } else { 0 });
    let c = (if (n > 2) { head(tail(node)) } else { None });
    let rc = xae_t12e_wr_recv(c);
    let ty = if (al_truthy(&(is_wr)) && symbolp(rc) && (!rc.is_none()) && (!env.contains_key(hs))) {
        al_map_get_or(env, string_downcase(rc.to_string()), None)
    } else {
        None
    };
    let parts = if (ty.is_none() || al_eq(ty, sym("shadow"))) {
        None
    } else {
        xae_t12e_wr_parts(ty, smap, tpset, 0)
    };
    let kind = (if parts.is_none() { None } else { al_at(parts, 0) });
    if ((n == 4) && al_eq(kind, sym("vec")) && ((hs == "vec-set") || (hs == "put"))) {
        vec![
            head(node),
            c,
            nth(2, node),
            xae_t12e_wr_wrap(nth(3, node), al_at(parts, 2), smap, tpset, hs, rc, "element written into")
        ]
    } else if ((n == 4) && al_eq(kind, sym("map")) && ((hs == "put") || (hs == "map-put"))) {
        vec![
            head(node),
            c,
            xae_t12e_wr_wrap(nth(2, node), al_at(parts, 1), smap, tpset, hs, rc, "element written into"),
            xae_t12e_wr_wrap(nth(3, node), al_at(parts, 2), smap, tpset, hs, rc, "element written into")
        ]
    } else if ((n == 4) && al_eq(kind, sym("pvec")) && (hs == "pvec-set")) {
        vec![
            head(node),
            c,
            nth(2, node),
            xae_t12e_wr_wrap(nth(3, node), al_at(parts, 2), smap, tpset, hs, rc, "element written into")
        ]
    } else if ((n == 3) && al_eq(kind, sym("pvec")) && (hs == "pvec-push")) {
        vec![
            head(node),
            c,
            xae_t12e_wr_wrap(nth(2, node), al_at(parts, 2), smap, tpset, hs, rc, "element written into")
        ]
    } else if ((n == 3) && al_eq(kind, sym("map")) && (hs == "map-merge")) {
        vec![
            head(node),
            c,
            xae_t12e_wr_wrap(nth(2, node), vec![sym("map"), al_at(parts, 1), al_at(parts, 2)], smap, tpset, hs, rc, "entries merged into")
        ]
    } else {
        node
    }
}

/// Rewrites a rebuilt call node (direct or via unshadowed `funcall`) when it writes into a refined container binder.
// local
fn xae_t12e_wr_fix(node: Val, env: Val, smap: Val, tpset: Val) -> Val {
    let hs = if (pairp(node) && symbolp(head(node)) && (!head(node).is_none())) {
        string_downcase(head(node).to_string())
    } else {
        ""
    };
    if ((hs == "funcall") &&
        pairp(tail(node)) &&
        symbolp(head(tail(node))) &&
        (!head(tail(node)).is_none()) &&
        (!env.contains_key("funcall"))) {
        cons(head(node), xae_t12e_wr_fix_direct(tail(node), env, smap, tpset))
    } else {
        xae_t12e_wr_fix_direct(node, env, smap, tpset)
    }
}

/// Shadows every variable symbol of a pattern in write-check scope `env`.
/// Extracts the keyword name `:k` of a record pattern key symbol, or nil.
// local
fn xae_t12e_kw_name(x: Val) -> Val {
    if (symbolp(x) && (!x.is_none()) && (!(al_eq(x, true)))) {
        let s = x.to_string();
        if ((s.len() >= 2) && (al_at(s, 0) == 58)) {
            s
        } else {
            None
        }
    } else {
        None
    }
}

/// Pushes the binder sub-patterns (and punned key binders) of a `(record ...)` pattern onto `stk`, skipping keys and defaults.
pub fn xae_t12e_pat_rec_items(its: Val, stk: Val) -> Val {
    if (!pairp(its)) {
        stk
    } else {
        let it = head(its);
        if (!(pairp(it) && al_truthy(&(xae_case_proper_p(it))))) {
            xae_t12e_pat_rec_items(tail(its), stk)
        } else {
            let n = xae_proper_list_len_loop(it, 0);
            if ((n == 1) && al_truthy(&(xae_t12e_kw_name(head(it))))) {
                let kw = xae_t12e_kw_name(head(it));
                xae_t12e_pat_rec_items(tail(its), cons(
                    string_to_symbol((&kw[1..kw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
                    stk
                ))
            } else if (n == 2) {
                xae_t12e_pat_rec_items(tail(its), cons(nth(1, it), stk))
            } else if ((n == 3) || (n == 4)) {
                xae_t12e_pat_rec_items(tail(its), cons(nth(2, it), stk))
            } else {
                xae_t12e_pat_rec_items(tail(its), stk)
            }
        }
    }
}

/// Collects record default expressions `("D" expr)` and type pattern annotations `("T" texpr)` from a pattern stack.
// local
fn xae_t12e_pat_slots_l(stk: Val, acc: Val) -> Val {
    if (!pairp(stk)) {
        reverse(acc)
    } else {
        let p = head(stk);
        let rem = tail(stk);
        if (!(pairp(p) && symbolp(head(p)) && (!head(p).is_none()) && al_truthy(&(xae_case_proper_p(p))))) {
            xae_t12e_pat_slots_l(rem, acc)
        } else {
            let hs = string_downcase(head(p).to_string());
            if ((hs == "quote") || (hs == "__xa_vec_lit")) {
                xae_t12e_pat_slots_l(rem, acc)
            } else if ((hs == ":") && (xae_proper_list_len_loop(p, 0) == 3)) {
                xae_t12e_pat_slots_l(cons(nth(1, p), rem), cons(vec!["T", nth(2, p)], acc))
            } else if (hs == "record") {
                xae_t12e_pat_slots_rec(tail(p), rem, acc)
            } else {
                xae_t12e_pat_slots_l(xae_t12_push_elems(tail(p), rem), acc)
            }
        }
    }
}

/// Steps through `(record ...)` items collecting default expressions and pushing nested sub-patterns for `xae-t12e-pat-slots-l`.
// local
fn xae_t12e_pat_slots_rec(its: Val, rem: Val, acc: Val) -> Val {
    if (!pairp(its)) {
        xae_t12e_pat_slots_l(rem, acc)
    } else {
        let it = head(its);
        if (!(pairp(it) && al_truthy(&(xae_case_proper_p(it))))) {
            xae_t12e_pat_slots_rec(tail(its), rem, acc)
        } else {
            let n = xae_proper_list_len_loop(it, 0);
            if (n == 4) {
                xae_t12e_pat_slots_rec(tail(its), rem, cons(vec!["D", nth(3, it)], acc))
            } else if (n == 3) {
                xae_t12e_pat_slots_rec(tail(its), cons(nth(2, it), rem), acc)
            } else if (n == 2) {
                xae_t12e_pat_slots_rec(tail(its), cons(nth(1, it), rem), acc)
            } else {
                xae_t12e_pat_slots_rec(tail(its), rem, acc)
            }
        }
    }
}

/// Pushes record default expressions and inline type-pattern specs of `pat` onto the free-variable scan worklist under `sc`.
pub fn xae_t12e_fv_push_pat_code(pat: Val, sc: Val, smap: Val, stk: Val) -> Val {
    xae_t12e_fv_push_slots(xae_t12e_pat_slots_l(vec![pat], None), sc, smap, stk)
}

/// Worker pushing `("D" expr)` and `("T" texpr)` pattern slots for `xae-t12e-fv-push-pat-code`.
// local
fn xae_t12e_fv_push_slots(slots: Val, sc: Val, smap: Val, stk: Val) -> Val {
    if (!pairp(slots)) {
        stk
    } else {
        let s = head(slots);
        xae_t12e_fv_push_slots(tail(slots), sc, smap, (if (head(s) == "D") { cons(cons(nth(1, s), sc), stk) } else { (if (head(s) == "T") { xae_t12_fv_push_spec(nth(1, s), sc, smap, stk) } else { stk }) }))
    }
}

/// Pushes record default expressions and inline type-pattern specs of `pat` onto the hygiene scan worklist under `env`.
pub fn xae_t12e_sc_push_pat_code(pat: Val, env: Val, smap: Val, stk: Val) -> Val {
    xae_t12e_sc_push_slots(xae_t12e_pat_slots_l(vec![pat], None), env, smap, stk)
}

/// Worker pushing `("D" expr)` and `("T" texpr)` pattern slots for `xae-t12e-sc-push-pat-code`.
// local
fn xae_t12e_sc_push_slots(slots: Val, env: Val, smap: Val, stk: Val) -> Val {
    if (!pairp(slots)) {
        stk
    } else {
        let s = head(slots);
        xae_t12e_sc_push_slots(tail(slots), env, smap, (if (head(s) == "D") { cons(cons(nth(1, s), env), stk) } else { (if (head(s) == "T") { xae_t12_sc_push_spec(nth(1, s), env, stk, smap) } else { stk }) }))
    }
}

/// Shadows every variable bound by a pattern (handling `record` puns/sub-patterns and `(: pat T)` without shadowing defaults).
// local
fn xae_t12e_wr_shadow_pat(pat: Val, env: Val) -> Val {
    xae_t12e_wr_shadow_stk(vec![pat], env)
}

/// Explicit-stack worker for `xae-t12e-wr-shadow-pat`.
// local
fn xae_t12e_wr_shadow_stk(stk: Val, env: Val) -> Val {
    if (!pairp(stk)) {
        env
    } else if pairp(head(stk)) {
        let p = head(stk);
        let hs = if (symbolp(head(p)) && (!head(p).is_none())) {
            string_downcase(head(p).to_string())
        } else {
            ""
        };
        if ((hs == "quote") || (hs == "__xa_vec_lit")) {
            xae_t12e_wr_shadow_stk(tail(stk), env)
        } else if (hs == "record") {
            xae_t12e_wr_shadow_stk(xae_t12e_pat_rec_items(tail(p), tail(stk)), env)
        } else if ((hs == ":") && al_truthy(&(xae_case_proper_p(p))) && (xae_proper_list_len_loop(p, 0) == 3)) {
            xae_t12e_wr_shadow_stk(cons(nth(1, p), tail(stk)), env)
        } else {
            xae_t12e_wr_shadow_stk(cons(head(p), cons(tail(p), tail(stk))), env)
        }
    } else if (symbolp(head(stk)) && (!head(stk).is_none())) {
        xae_t12e_wr_shadow_stk(tail(stk), map_put(env, string_downcase(head(stk).to_string()), sym("shadow")))
    } else {
        xae_t12e_wr_shadow_stk(tail(stk), env)
    }
}

/// Rewrites record default expressions inside a pattern under outer scope `env`.
// local
fn xae_t12e_wr_pat(pat: Val, env: Val, smap: Val, tpset: Val) -> Val {
    if (!(pairp(pat) &&
        symbolp(head(pat)) &&
        (!head(pat).is_none()) &&
        al_truthy(&(xae_case_proper_p(pat))))) {
        pat
    } else {
        let hs = string_downcase(head(pat).to_string());
        if ((hs == "quote") || (hs == "__xa_vec_lit")) {
            pat
        } else if (hs == "record") {
            cons(head(pat), xae_t12e_wr_pat_rec(tail(pat), env, smap, tpset, None))
        } else if ((hs == ":") && (xae_proper_list_len_loop(pat, 0) == 3)) {
            vec![head(pat), xae_t12e_wr_pat(nth(1, pat), env, smap, tpset), nth(2, pat)]
        } else {
            cons(head(pat), xae_t12e_wr_pat_list(tail(pat), env, smap, tpset, None))
        }
    }
}

/// Rewrites sub-patterns of a compound pattern for `xae-t12e-wr-pat`.
// local
fn xae_t12e_wr_pat_list(ps: Val, env: Val, smap: Val, tpset: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        xae_rev_onto(acc, ps)
    } else {
        xae_t12e_wr_pat_list(tail(ps), env, smap, tpset, cons(xae_t12e_wr_pat(head(ps), env, smap, tpset), acc))
    }
}

/// Rewrites record field items inside a pattern, applying write-checks to `(:k :opt b dflt)` default expressions.
// local
fn xae_t12e_wr_pat_rec(its: Val, env: Val, smap: Val, tpset: Val, acc: Val) -> Val {
    if (!pairp(its)) {
        xae_rev_onto(acc, its)
    } else {
        let it = head(its);
        if (!(pairp(it) && al_truthy(&(xae_case_proper_p(it))))) {
            xae_t12e_wr_pat_rec(tail(its), env, smap, tpset, cons(it, acc))
        } else {
            let n = xae_proper_list_len_loop(it, 0);
            let nit = (if (n == 4) { vec![nth(0, it), nth(1, it), nth(2, it), xae_t12e_wr_expr(nth(3, it), env, smap, tpset)] } else { (if (n == 3) { vec![nth(0, it), nth(1, it), xae_t12e_wr_pat(nth(2, it), env, smap, tpset)] } else { (if (n == 2) { vec![nth(0, it), xae_t12e_wr_pat(nth(1, it), env, smap, tpset)] } else { it }) }) });
            xae_t12e_wr_pat_rec(tail(its), env, smap, tpset, cons(nit, acc))
        }
    }
}

/// Rewrites a list of expressions for element write checks under `env`.
// local
fn xae_t12e_wr_exprs(xs: Val, env: Val, smap: Val, tpset: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        xae_rev_onto(acc, xs)
    } else {
        xae_t12e_wr_exprs(tail(xs), env, smap, tpset, cons(xae_t12e_wr_expr(head(xs), env, smap, tpset), acc))
    }
}

/// Rewrites parallel `let`/`par-let` bindings under outer `oenv` and returns `(nbnds . body-env)`.
// local
fn xae_t12e_wr_let_bnds(bs: Val, oenv: Val, cur: Val, smap: Val, tpset: Val, acc: Val) -> Val {
    if (!pairp(bs)) {
        cons(reverse(acc), cur)
    } else {
        let b = head(bs);
        let nb = if (pairp(b) && pairp(tail(b)) && tail(tail(b)).is_none()) {
            vec![head(b), xae_t12e_wr_expr(head(tail(b)), oenv, smap, tpset)]
        } else {
            b
        };
        xae_t12e_wr_let_bnds(tail(bs), oenv, xae_t12e_wr_env_let1(b, oenv, cur), smap, tpset, cons(nb, acc))
    }
}

/// Rewrites sequential `let*` bindings and returns `(nbnds . body-env)`.
// local
fn xae_t12e_wr_letstar_bnds(bs: Val, env: Val, smap: Val, tpset: Val, acc: Val) -> Val {
    if (!pairp(bs)) {
        cons(reverse(acc), env)
    } else {
        let b = head(bs);
        let nb = if (pairp(b) && pairp(tail(b)) && tail(tail(b)).is_none()) {
            vec![head(b), xae_t12e_wr_expr(head(tail(b)), env, smap, tpset)]
        } else {
            b
        };
        xae_t12e_wr_letstar_bnds(tail(bs), xae_t12e_wr_env_let1(b, env, env), smap, tpset, cons(nb, acc))
    }
}

/// Rewrites `cond` clauses (each clause is an expression sequence, never a call form).
// local
fn xae_t12e_wr_cond(cls: Val, env: Val, smap: Val, tpset: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        reverse(acc)
    } else {
        let cl = head(cls);
        xae_t12e_wr_cond(tail(cls), env, smap, tpset, cons((if pairp(cl) { xae_t12e_wr_exprs(cl, env, smap, tpset, None) } else { cl }), acc))
    }
}

/// Rewrites `case`/`match`/`recv-match` clauses, rewriting record pattern defaults and shadowing pattern vars when `pat-p`.
// local
fn xae_t12e_wr_cls(cls: Val, env: Val, pat_p: bool, smap: Val, tpset: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        reverse(acc)
    } else {
        let cl = head(cls);
        if pairp(cl) {
            let npat = (if al_truthy(&(pat_p)) { xae_t12e_wr_pat(head(cl), env, smap, tpset) } else { head(cl) });
            let cenv = (if al_truthy(&(pat_p)) { xae_t12e_wr_shadow_pat(head(cl), env) } else { env });
            xae_t12e_wr_cls(tail(cls), env, pat_p, smap, tpset, cons(cons(npat, xae_t12e_wr_exprs(tail(cl), cenv, smap, tpset, None)), acc))
        } else {
            xae_t12e_wr_cls(tail(cls), env, pat_p, smap, tpset, cons(cl, acc))
        }
    }
}

/// Rewrites one expression inserting element write checks for refined container binders under `--check-contracts`.
// local
fn xae_t12e_wr_expr(e: Val, env: Val, smap: Val, tpset: Val) -> Val {
    if (!(pairp(e) && al_truthy(&(xae_case_proper_p(e))))) {
        e
    } else {
        let hd = head(e);
        let args = tail(e);
        let hs = if (symbolp(head(e)) && (!head(e).is_none())) {
            string_downcase(head(e).to_string())
        } else {
            ""
        };
        if ((hs == "quote") || (hs == "quasiquote") || (hs == "__xa_vec_lit")) {
            e
        } else if (((hs == "let") || (hs == "par-let")) && pairp(args) && pairp(tail(args))) {
            let r = xae_t12e_wr_let_bnds(head(args), env, env, smap, tpset, None);
            cons(hd, cons(head(r), xae_t12e_wr_exprs(tail(args), tail(r), smap, tpset, None)))
        } else if ((hs == "let*") && pairp(args) && pairp(tail(args))) {
            let r = xae_t12e_wr_letstar_bnds(head(args), env, smap, tpset, None);
            cons(hd, cons(head(r), xae_t12e_wr_exprs(tail(args), tail(r), smap, tpset, None)))
        } else if ((hs == "lambda") && pairp(args) && pairp(tail(args))) {
            let benv = xae_t12e_wr_env_params(head(args), env);
            let rest = tail(args);
            let has_ret = xae_return_arrow_p(rest);
            if al_truthy(&(has_ret)) {
                cons(
                    hd,
                    cons(
                        head(args),
                        cons(
                            head(rest),
                            cons(head(tail(rest)), xae_t12e_wr_exprs(tail(tail(rest)), benv, smap, tpset, None))
                        )
                    )
                )
            } else {
                cons(hd, cons(head(args), xae_t12e_wr_exprs(rest, benv, smap, tpset, None)))
            }
        } else if (((hs == "bind") || (hs == "mv-let")) &&
            pairp(args) &&
            pairp(tail(args)) &&
            pairp(tail(tail(args)))) {
            let benv = xae_t12e_wr_env_params(head(args), env);
            cons(
                hd,
                cons(
                    head(args),
                    cons(
                        xae_t12e_wr_expr(head(tail(args)), env, smap, tpset),
                        xae_t12e_wr_exprs(tail(tail(args)), benv, smap, tpset, None)
                    )
                )
            )
        } else if (hs == "cond") {
            cons(hd, xae_t12e_wr_cond(args, env, smap, tpset, None))
        } else if (((hs == "match") || (hs == "case")) && pairp(args)) {
            cons(
                hd,
                cons(
                    xae_t12e_wr_expr(head(args), env, smap, tpset),
                    xae_t12e_wr_cls(tail(args), env, (hs == "match"), smap, tpset, None)
                )
            )
        } else if (hs == "recv-match") {
            cons(hd, xae_t12e_wr_cls(args, env, true, smap, tpset, None))
        } else if (((hs == "if-some") || (hs == "when-some")) && pairp(args) && pairp(tail(args))) {
            let bnds = head(args);
            if (pairp(bnds) && symbolp(head(bnds)) && pairp(tail(bnds)) && tail(tail(bnds)).is_none()) {
                let ne = xae_t12e_wr_expr(head(tail(bnds)), env, smap, tpset);
                let benv = xae_t12e_wr_env_let1(bnds, env, env);
                if (hs == "if-some") {
                    if pairp(tail(tail(args))) {
                        vec![
                            hd,
                            vec![head(bnds), ne],
                            xae_t12e_wr_expr(head(tail(args)), benv, smap, tpset),
                            xae_t12e_wr_expr(nth(2, args), env, smap, tpset)
                        ]
                    } else {
                        vec![hd, vec![head(bnds), ne], xae_t12e_wr_expr(head(tail(args)), benv, smap, tpset)]
                    }
                } else {
                    cons(hd, cons(vec![head(bnds), ne], xae_t12e_wr_exprs(tail(args), benv, smap, tpset, None)))
                }
            } else {
                let r = xae_t12e_wr_letstar_bnds(bnds, env, smap, tpset, None);
                if (hs == "if-some") {
                    if pairp(tail(tail(args))) {
                        vec![
                            hd,
                            head(r),
                            xae_t12e_wr_expr(head(tail(args)), tail(r), smap, tpset),
                            xae_t12e_wr_expr(nth(2, args), env, smap, tpset)
                        ]
                    } else {
                        vec![hd, head(r), xae_t12e_wr_expr(head(tail(args)), tail(r), smap, tpset)]
                    }
                } else {
                    cons(hd, cons(head(r), xae_t12e_wr_exprs(tail(args), tail(r), smap, tpset, None)))
                }
            }
        } else if (((hs == "if-match") || (hs == "when-match")) &&
            pairp(args) &&
            pairp(tail(args)) &&
            pairp(tail(tail(args)))) {
            let npat = xae_t12e_wr_pat(head(args), env, smap, tpset);
            let benv = xae_t12e_wr_shadow_pat(head(args), env);
            let ne = xae_t12e_wr_expr(head(tail(args)), env, smap, tpset);
            if (hs == "if-match") {
                if pairp(tail(tail(tail(args)))) {
                    vec![
                        hd,
                        npat,
                        ne,
                        xae_t12e_wr_expr(nth(2, args), benv, smap, tpset),
                        xae_t12e_wr_expr(nth(3, args), env, smap, tpset)
                    ]
                } else {
                    vec![hd, npat, ne, xae_t12e_wr_expr(nth(2, args), benv, smap, tpset)]
                }
            } else {
                cons(hd, cons(npat, cons(ne, xae_t12e_wr_exprs(tail(tail(args)), benv, smap, tpset, None))))
            }
        } else {
            xae_t12e_wr_fix(xae_t12e_wr_exprs(e, env, smap, tpset, None), env, smap, tpset)
        }
    }
}

/// Rewrites the body of a `def`/`def-`/`defun`/`defun-local` form while preserving signature, caps, and contracts.
// local
fn xae_t12e_wr_def(f: Val, smap: Val) -> Val {
    if ((!pairp(tail(f))) || (!pairp(tail(tail(f)))) || (!pairp(tail(tail(tail(f)))))) {
        f
    } else {
        let hinfo = xae_parse_fn_hdr(head(tail(f)));
        let tpset = al_at(hinfo, 2);
        let ps = nth(2, f);
        let env0 = xae_t12e_wr_env_params(ps, HashMap::new());
        let after = tail(tail(tail(f)));
        let has_ret = xae_return_arrow_p(after);
        let after1 = (if al_truthy(&(has_ret)) { tail(tail(after)) } else { after });
        let has_cap = if pairp(after1) {
            (if pairp(tail(after1)) { xae_trait_cap_form_p(head(after1)) } else { None })
        } else {
            None
        };
        let after2 = (if al_truthy(&(has_cap)) { tail(after1) } else { after1 });
        let (ctrs, body) = xae_t12e_wr_split_ctrs(after2, None);
        let nbody = xae_t12e_wr_exprs(body, env0, smap, tpset, None);
        let t1 = append(ctrs, nbody);
        let t2 = (if al_truthy(&(has_cap)) { cons(head(after1), t1) } else { t1 });
        let t3 = (if al_truthy(&(has_ret)) { cons(head(after), cons(head(tail(after)), t2)) } else { t2 });
        cons(head(f), cons(head(tail(f)), cons(ps, t3)))
    }
}

/// Splits leading `requires`/`ensures`/`decreases` clauses from a definition body, leaving at least one body form.
// local
fn xae_t12e_wr_split_ctrs(xs: Val, acc: Val) -> Val {
    if (pairp(xs) &&
        pairp(tail(xs)) &&
        pairp(head(xs)) &&
        symbolp(head(head(xs))) &&
        (!head(head(xs)).is_none()) &&
        al_truthy(&({
            let h = string_downcase(head(head(xs)).to_string());
            ((h == "requires") || ((h == "ensures") || (h == "decreases")))
        }))) {
        xae_t12e_wr_split_ctrs(tail(xs), cons(head(xs), acc))
    } else {
        (reverse(acc), xs)
    }
}

/// Rewrites method definitions inside an `impl` block.
// local
fn xae_t12e_wr_impl_items(xs: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        let it = head(xs);
        xae_t12e_wr_impl_items(tail(xs), smap, cons(
            if (pairp(it) && al_truthy(&(xae_impl_def_head_p(head(it))))) {
                xae_t12e_wr_def(it, smap)
            } else {
                it
            },
            acc
        ))
    }
}

/// Rewrites one top-level form to enforce element write checks on refined containers under `--check-contracts`.
// local
fn xae_t12e_wr_top(f: Val, smap: Val) -> Val {
    if (!(pairp(f) && symbolp(head(f)) && (!head(f).is_none()))) {
        f
    } else {
        let h = string_downcase(head(f).to_string());
        if (h == "progn") {
            cons(head(f), xae_t12e_wr_program(tail(f), smap))
        } else if ((h == "__xa_mod_top") && pairp(tail(f)) && pairp(tail(tail(f)))) {
            vec![head(f), head(tail(f)), xae_t12e_wr_top(nth(2, f), smap)]
        } else if al_truthy(&(xae_impl_def_head_p(head(f)))) {
            xae_t12e_wr_def(f, smap)
        } else if (h == "impl") {
            cons(head(f), xae_t12e_wr_impl_items(tail(f), smap, None))
        } else if ((h == "struct") ||
            (h == "defstruct") ||
            (h == "data") ||
            (h == "type") ||
            (h == "trait") ||
            (h == "export") ||
            (h == "extern-c") ||
            (h == "export-c") ||
            (h == "defmacro")) {
            f
        } else {
            xae_t12e_wr_expr(f, HashMap::new(), smap, HashMap::new())
        }
    }
}

/// Rewrites every top-level form of an expanded program with element write checks (called only under `--check-contracts`).
pub fn xae_t12e_wr_program(forms: Val, smap: Val) -> Val {
    if (!pairp(forms)) {
        None
    } else {
        cons(xae_t12e_wr_top(head(forms), smap), xae_t12e_wr_program(tail(forms), smap))
    }
}

