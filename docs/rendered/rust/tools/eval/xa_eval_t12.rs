// [Alien pure view (rust) | 273 fns, 0 structs | 2 effectful]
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

/// Recognizes the reader's spelling of a singleton symbol literal type: `'ok` arrives as `(quote ok)`.
pub fn xae_t12_quote_type_p(texpr: Val) -> bool {
    (
        pairp(texpr) &&
        (
            symbolp(head(texpr)) &&
            (
                (!head(texpr).is_none()) &&
                (
                    (string_downcase(head(texpr).to_string()) == "quote") &&
                    (pairp(tail(texpr)) && tail(tail(texpr)).is_none())
                )
            )
        )
    )
}

/// Lowercase payload name of a singleton type, or nil when the quoted payload cannot inhabit one
/// (a list, string, number, or the reserved nil/t/_ spellings).
pub fn xae_t12_singleton_name(texpr: Val) -> Val {
    let p = head(tail(texpr));
    if (symbolp(p) && (!p.is_none())) {
        let low = string_downcase(p.to_string());
        if ((low == "nil") || (low == "t") || (low == "_")) {
            None
        } else {
            low
        }
    } else {
        None
    }
}

/// Validates a singleton symbol literal type, returning its lowercase name and rejecting every other payload.
pub fn xae_t12_chk_singleton(texpr: Val) -> Val {
    let low = xae_t12_singleton_name(texpr);
    if low.is_none() {
        xae_raise(concat("Type error: invalid singleton symbol literal type ", xae_format_sexp(texpr), " (only a plain symbol inhabits a singleton)"))
    } else {
        low
    }
}

/// Runtime descriptor of a validated singleton symbol literal type.
pub fn xae_t12_singleton_pt(texpr: Val) -> String {
    concat("sym:", xae_t12_chk_singleton(texpr))
}

/// Guard for a `sym:<name>` descriptor: only that one symbol inhabits it (symbols are case-insensitive).
pub fn xae_t12_singleton_ok_p(pt: String, v: Val) -> bool {
    (
        symbolp(v) &&
        (
            (!v.is_none()) &&
            (string_downcase(v.to_string()) == (&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        )
    )
}

/// Recognizes a length-variable vector descriptor `xlen:<head>:<var>`, built for `(f64-vec N)` with a symbolic N.
pub fn xae_t12_lenvar_pt_p(pt: Val) -> bool {
    (if stringp(pt) { xae_str_pfx_p(pt, "xlen:") } else { None })
}

/// Container head name of a length-variable descriptor (`vec`, `f64-vec`, `u8-vec`, ...).
pub fn xae_t12_lenvar_head(pt: String) -> String {
    (&pt[5..string_find(pt, ":", 5)] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// Length-variable name carried by a length-variable descriptor.
pub fn xae_t12_lenvar_var(pt: String) -> String {
    (&pt[al_wrap((string_find(pt, ":", 5) + 1))..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// Readable spelling of a length-indexed vector type for guard diagnostics.
pub fn xae_t12_lenvar_name(pt: String) -> String {
    concat("(", xae_t12_lenvar_head(pt), " ", xae_t12_lenvar_var(pt), ")")
}

/// Descriptor prefix a resolved concrete length uses, per length-indexed family.
pub fn xae_t12_len_pfx(hd: String) -> String {
    if (hd == "vec") {
        "vecn:"
    } else {
        xae_typed_vec_pfx(hd)
    }
}

/// Builds the erased length-variable descriptor for one length-indexed container head.
pub fn xae_t12_lenvar_pt(hd: String, x: Val) -> String {
    concat("xlen:", hd, ":", string_downcase(x.to_string()))
}

/// True for a length index spelled as a header type variable rather than an integer literal: a plain symbol that
/// is not a builtin type name, so `(vec i64 str)` keeps reporting its own arity error.
pub fn xae_t12_len_sym_p(x: Val) -> bool {
    (
        symbolp(x) &&
        (
            (!x.is_none()) &&
            (
                (!(al_eq(x, true))) &&
                ((!al_truthy(&(xae_sym_bang_p(x)))) && (!al_truthy(&(xae_known_type_sym_p(x)))))
            )
        )
    )
}

/// Rejects a symbolic length index that no enclosing generic header declares, so a typo never erases silently.
pub fn xae_t12_chk_lenvar_scope(x: Val, tpset: Val, texpr: Val) -> Val {
    if (al_truthy(&(xae_t12_len_sym_p(x))) &&
        (!(al_truthy(&(xae_lr_tp_p(tpset, string_downcase(x.to_string()))))))) {
        xae_raise(concat("Type error: undeclared length variable ", string_downcase(x.to_string()), " in ", xae_format_sexp(texpr)))
    } else {
        true
    }
}

/// Element count of any length-indexed container value, or -1 when the value carries no length.
pub fn xae_t12_val_len(v: Val) -> i64 {
    if f64_vecp(v) {
        v.len()
    } else if i64_vecp(v) {
        v.len()
    } else if f32_vecp(v) {
        v.len()
    } else if i32_vecp(v) {
        v.len()
    } else if u8_vecp(v) {
        v.len()
    } else if al_truthy(&(xae_plain_vec_p(v))) {
        v.len()
    } else {
        -1
    }
}

/// True when any parameter descriptor carries a length variable; the only case the entry equality check runs.
pub fn xae_t12_any_lenvar_p(pts: Val) -> bool {
    if pairp(pts) {
        al_or(xae_t12_lenvar_pt_p(head(pts)), || xae_t12_any_lenvar_p(tail(pts)))
    } else {
        None
    }
}

/// Length bound to a length variable by the first parameter annotated with it, or -1 when none supplies one.
pub fn xae_t12_lookup_lenvar(var: String, pts: Val, vals: Val) -> i64 {
    if (pts.is_none() || vals.is_none()) {
        -1
    } else if (al_truthy(&(xae_t12_lenvar_pt_p(head(pts)))) && (xae_t12_lenvar_var(head(pts)) == var)) {
        xae_t12_val_len(head(vals))
    } else {
        xae_t12_lookup_lenvar(var, tail(pts), tail(vals))
    }
}

/// Walks the parameter descriptors once, trapping as soon as two parameters sharing a length variable disagree.
pub fn xae_t12_lenvar_loop(pts: Val, vals: Val, seen: Val, cname: String) -> Val {
    if (pts.is_none() || vals.is_none()) {
        true
    } else if (!al_truthy(&(xae_t12_lenvar_pt_p(head(pts))))) {
        xae_t12_lenvar_loop(tail(pts), tail(vals), seen, cname)
    } else {
        let var = xae_t12_lenvar_var(head(pts));
        let l = xae_t12_val_len(head(vals));
        let prev = seen.get(var);
        if (l < 0) {
            xae_t12_lenvar_loop(tail(pts), tail(vals), seen, cname)
        } else if prev.is_none() {
            xae_t12_lenvar_loop(tail(pts), tail(vals), map_put(seen, var, l), cname)
        } else if (prev == l) {
            xae_t12_lenvar_loop(tail(pts), tail(vals), seen, cname)
        } else {
            xae_raise(concat("Type error: length variable ", var, " in ", cname, ": expected ", prev.to_string(), ", got ", l.to_string()))
        }
    }
}

/// Entry guard enforcing that every parameter annotated with one length variable has the same length.
pub fn xae_t12_check_lenvars(pts: Val, vals: Val, cname: String) -> Val {
    if al_truthy(&(xae_t12_any_lenvar_p(pts))) {
        xae_t12_lenvar_loop(pts, vals, HashMap::new(), cname)
    } else {
        true
    }
}

/// Resolves a `-> (f64-vec N)` return descriptor against the call's actual argument lengths so the exit guard
/// checks exactly the length the entry guard bound; every other return descriptor passes through untouched.
pub fn xae_t12_rt_lenvar(rt: Val, pts: Val, vals: Val) -> Val {
    if (!al_truthy(&(xae_t12_lenvar_pt_p(rt)))) {
        rt
    } else {
        let hd = xae_t12_lenvar_head(rt);
        let l = xae_t12_lookup_lenvar(xae_t12_lenvar_var(rt), pts, vals);
        if (l < 0) {
            hd
        } else {
            concat(xae_t12_len_pfx(hd), l.to_string())
        }
    }
}

/// Heads that already spell a parameterized constructor or a quoted singleton, so they never base a refinement.
pub fn xae_t12_refine_bad_head_p(s: String) -> bool {
    al_or(
        xae_builtin_type_ctor_p(s),
        || al_or(xae_typed_vec_head_p(s), || ((s == "quote") || ((s == "record") || (s == "!record"))))
    )
}

/// True when every element of a proper list is a pair, the shape each refinement predicate must have.
pub fn xae_t12_all_pairs_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else if (!pairp(head(xs))) {
        None
    } else {
        xae_t12_all_pairs_p(tail(xs))
    }
}

/// True for a usable refinement binder: a non-nil symbol that is not the reserved nil/t/_ spelling.
pub fn xae_t12_binder_p(b: Val) -> bool {
    if symbolp(b) {
        if (!b.is_none()) {
            {
                let s = string_downcase(b.to_string());
                ((!(s == "t")) && ((!(s == "_")) && (!(s == "nil"))))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Shape-only refinement test for the `!`-annotation pre-pass, which has no declaration scope to consult.
pub fn xae_t12_refine_shape_p(texpr: Val) -> bool {
    if pairp(texpr) {
        if (xae_proper_list_len_loop(texpr, 0) >= 3) {
            if symbolp(head(texpr)) {
                if (!head(texpr).is_none()) {
                    if (!al_truthy(&(xae_sym_bang_p(head(texpr))))) {
                        if (!al_truthy(&(xae_t12_refine_bad_head_p(string_downcase(head(texpr).to_string()))))) {
                            if al_truthy(&(xae_t12_binder_p(head(tail(texpr))))) {
                                xae_t12_all_pairs_p(tail(tail(texpr)))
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

/// True when a refinement head names a non-parameterized type: an atomic builtin, a 0-arity user type, or
/// another refinement alias.  This is what tells `(i64 p (>= p 0))` apart from `(Map2 k (list v))`.
pub fn xae_t12_refine_base_p(hd: Val, smap: Val, tpset: Val) -> bool {
    let s = string_downcase(hd.to_string());
    if (!tpset.contains_key(s)) {
        al_or(
            xae_atomic_type_sym_p(hd),
            || {
                let ar = xae_lookup_tdecl_arity(s, smap);
                ((!ar.is_none()) && (ar == 0))
            }
        )
    } else {
        None
    }
}

/// Recognizes a Wave-T12 refinement type expression `(Base b p1 ...)` in a declaration scope.
pub fn xae_t12_refine_p(texpr: Val, smap: Val, tpset: Val) -> bool {
    if al_truthy(&(xae_t12_refine_shape_p(texpr))) {
        xae_t12_refine_base_p(head(texpr), smap, tpset)
    } else {
        None
    }
}

/// True when a refinement as WRITTEN in a scope binds a name of the scope's generic type parameters `tpset`. The guide
/// requires a binder that names no type or type parameter, and the compiler's `xa-ref-spec-kind` reads such a spec as
/// the type application it spells, so `(i64 a (even-p a))` under `(def (f a) ...)` is no refinement of `i64`. Only the
/// written annotation is tested: an alias body expanded into the scope keeps its own binder (`p` of
/// `(type Even (i64 p ...))` beside `(def (g p) ...)`).
pub fn xae_t12_binder_tp_p(texpr: Val, smap: Val, tpset: Val) -> bool {
    if al_truthy(&(xae_t12_refine_p(texpr, smap, tpset))) {
        tpset.contains_key(string_downcase(head(tail(texpr)).to_string()))
    } else {
        None
    }
}

/// Rejects a written annotation whose refinement binder is a type parameter of its scope with the compiler's own
/// diagnostic for the type application it spells.
pub fn xae_t12_chk_binder_tp(texpr: Val, smap: Val, tpset: Val) -> Val {
    if al_truthy(&(xae_t12_binder_tp_p(texpr, smap, tpset))) {
        xae_t12_raise_tapp(texpr, smap)
    } else {
        true
    }
}

/// Raises the compiler's arity diagnostic for a refinement-shaped `(Base b pred ...)` read as the type application of
/// its 0-arity base, which names a type alias (`Type alias pos ...`) or any other type (`Type i64 ...`).
pub fn xae_t12_raise_tapp(texpr: Val, smap: Val) -> Val {
    let b = string_downcase(head(texpr).to_string());
    xae_raise(concat("Type error: Type ", (if (xae_lookup_alias(b, smap)).is_none() { "" } else { "alias " }), b, " expects 0 type arguments, got ", (xae_proper_list_len_loop(tail(texpr), 0)).to_string()))
}

/// `xae-t12-chk-binder-tp` for an annotation validated under `tpset`, which for a non-generic definition is the implicit
/// scope of every generic struct and ADT parameter (`__all_tparams`): such a name is no type parameter of the
/// definition, so the compiler reads `(i64 E (> E 0))` there as a refinement. The exact per-declaration scopes are
/// checked over the whole program by `xae-t12-sc-walk`.
pub fn xae_t12_chk_binder_tp_own(texpr: Val, smap: Val, tpset: Val) -> Val {
    if (al_truthy(&(xae_t12_binder_tp_p(texpr, smap, tpset))) &&
        (!((al_map_get_or(smap, sym("__all_tparams"), HashMap::new())).contains_key(string_downcase(head(tail(texpr)).to_string()))))) {
        xae_t12_chk_binder_tp(texpr, smap, tpset)
    } else {
        true
    }
}

/// Substitutes a refinement binder throughout a predicate expression, leaving quoted and vector-literal data untouched.
pub fn xae_t12_subst_sym(e: Val, from: String, to: Val) -> Val {
    if (symbolp(e) && (!e.is_none()) && (string_downcase(e.to_string()) == from)) {
        to
    } else if (pairp(e) &&
        symbolp(head(e)) &&
        (!head(e).is_none()) &&
        al_truthy(&({
            let hs = string_downcase(head(e).to_string());
            ((hs == "quote") || (hs == "__xa_vec_lit"))
        }))) {
        e
    } else if pairp(e) {
        cons(xae_t12_subst_sym(head(e), from, to), xae_t12_subst_sym(tail(e), from, to))
    } else {
        e
    }
}

/// True when a predicate holds a binding, clause, template or definition form outside quoted data: such a form has
/// datum, pattern, binder or type positions where a plain rename of the binder rewrites what is not a reference.
pub fn xae_t12_structured_p(stk: Val) -> bool {
    if (!pairp(stk)) {
        None
    } else {
        let x = head(stk);
        let hs = if (pairp(x) && symbolp(head(x)) && (!head(x).is_none())) {
            string_downcase(head(x).to_string())
        } else {
            ""
        };
        if (!pairp(x)) {
            xae_t12_structured_p(tail(stk))
        } else if ((hs == "quote") || (hs == "__xa_vec_lit")) {
            xae_t12_structured_p(tail(stk))
        } else if ((hs == "let") ||
            (hs == "let*") ||
            (hs == "par-let") ||
            (hs == "lambda") ||
            (hs == "bind") ||
            (hs == "mv-let") ||
            (hs == "case") ||
            (hs == "cond") ||
            (hs == "match") ||
            (hs == "recv-match") ||
            (hs == "quasiquote") ||
            (hs == "def") ||
            (hs == "def-") ||
            (hs == "defun") ||
            (hs == "defun-local") ||
            (hs == "defmacro")) {
            true
        } else {
            xae_t12_structured_p(xae_t12_push_elems(x, tail(stk)))
        }
    }
}

/// Pushes every element of a (possibly dotted) list onto a worklist, a dotted tail as one more element.
pub fn xae_t12_push_elems(xs: Val, stk: Val) -> Val {
    if pairp(xs) {
        xae_t12_push_elems(tail(xs), cons(head(xs), stk))
    } else if xs.is_none() {
        stk
    } else {
        cons(xs, stk)
    }
}

/// True when a symbol named `nm` occurs anywhere in `e` (quoted data included, which only makes the test stricter).
pub fn xae_t12_mentions_p(e: Val, nm: String) -> bool {
    if (symbolp(e) && (!e.is_none())) {
        (string_downcase(e.to_string()) == nm)
    } else if pairp(e) {
        al_or(xae_t12_mentions_p(head(e), nm), || xae_t12_mentions_p(tail(e), nm))
    } else {
        None
    }
}

/// Rewrites one predicate onto `to`. Renaming the binder keeps a plain call or operator predicate exactly as written
/// (and so its contract message), but two shapes bind the binder with a `let` instead, the capture-avoiding form the
/// compiler always emits: a predicate that already mentions `to` would capture the renamed binder (`(let ((x 1)) (= p
/// x))` on a parameter `x` became the tautology `(= x x)`), and a structured one would have a `case` key, a `match`
/// constructor or a type annotation renamed (`(case p ((p) t) ...)` keyed on `x` inverted the contract).
pub fn xae_t12_rebind_pred(e: Val, from: String, to: Val) -> Val {
    if ((symbolp(to) &&
            (!to.is_none()) &&
            (!(from == string_downcase(to.to_string()))) &&
            al_truthy(&(xae_t12_mentions_p(e, string_downcase(to.to_string()))))) ||
        al_truthy(&(xae_t12_structured_p(vec![e])))) {
        vec![sym("let"), vec![vec![string_to_symbol(from), to]], e]
    } else {
        xae_t12_subst_sym(e, from, to)
    }
}

/// Rewrites every predicate of a refinement's predicate list onto `to`.
pub fn xae_t12_subst_preds(ps: Val, from: String, to: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        xae_t12_subst_preds(tail(ps), from, to, cons(xae_t12_rebind_pred(head(ps), from, to), acc))
    }
}

/// Head of a chain level kept inside an expanded refinement: `(__xa_t12_lvl b p ...)` holds an inner alias's
/// predicates under that alias's OWN binder `b`, as the compiler's per-level `(binder . predicates)` lists do.
pub fn xae_t12_lvl_p(e: Val) -> bool {
    (
        pairp(e) &&
        (
            symbolp(head(e)) &&
            (
                (!head(e).is_none()) &&
                (
                    (string_downcase(head(e).to_string()) == "__xa_t12_lvl") &&
                    (pairp(tail(e)) && (symbolp(head(tail(e))) && (!head(tail(e)).is_none())))
                )
            )
        )
    )
}

/// Merges an expanded base into one refinement: a refined base contributes its chain levels first, each under its own
/// binder, so a chained alias reads as the conjunction of the whole chain with the outermost clause last. Renaming a
/// base's predicates onto this binder put them in its scope: `(type StartsA (NonEmpty len ...))` made `NonEmpty`'s
/// `(len s)` call the checked string, trapping "Not callable" on valid data and hiding the call from the R2 check.
pub fn xae_t12_refine_merge(eb: Val, b: Val, preds: Val, smap: Val, tpset: Val) -> Val {
    if al_truthy(&(xae_t12_refine_p(eb, smap, tpset))) {
        cons(
            head(eb),
            cons(b, append(xae_t12_base_lvls(tail(tail(eb)), head(tail(eb)), None, None), preds))
        )
    } else {
        cons(eb, cons(b, preds))
    }
}

/// Chain levels of an expanded refined base: its own levels as they are, then its outermost predicates gathered into
/// one level under its binder `bb`.
pub fn xae_t12_base_lvls(ps: Val, bb: Val, lacc: Val, pacc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(
            if pacc.is_none() {
                lacc
            } else {
                cons(cons(sym("__xa_t12_lvl"), cons(bb, reverse(pacc))), lacc)
            }
        )
    } else if al_truthy(&(xae_t12_lvl_p(head(ps)))) {
        xae_t12_base_lvls(tail(ps), bb, cons(head(ps), lacc), pacc)
    } else {
        xae_t12_base_lvls(tail(ps), bb, lacc, cons(head(ps), pacc))
    }
}

/// Validates a refinement in a type position: its base must be a legal non-parameterized type, and at least one
/// predicate must be present (the shape test already requires each to be a pair).
pub fn xae_t12_validate_refine(texpr: Val, smap: Val, tpset: Val, effset: Val) -> Val {
    xae_validate_type_expr(head(texpr), smap, tpset, effset, None, None);
    if pairp(tail(tail(texpr))) {
        true
    } else {
        xae_raise(concat("Type error: refinement ", xae_format_sexp(texpr), " needs at least one predicate"))
    }
}

/// Module-pass check that a refinement head names a non-parameterized type, given the module rewriter's own
/// arity maps.  It is what keeps `(Pair2 k (list v))` on a two-parameter type from reading as a refinement.
pub fn xae_t12_mod_refine_base_arity_p(hd: Val, typs: Val, aliases: Val, modmap: Val, tpset: Val) -> bool {
    let s = string_downcase(hd.to_string());
    if (!tpset.contains_key(s)) {
        al_or(
            xae_atomic_type_sym_p(hd),
            || {
                let ar = xae_mod_lookup_type_arity(s, typs, aliases, modmap);
                ((!ar.is_none()) && (ar == 0))
            }
        )
    } else {
        None
    }
}

/// Same check against a module rewrite env, for the type and macro-template rewriters, the top-level types (slot 12)
/// included so a top-level refined base or two-parameter type is classified as the compiler does. The caller gates
/// this behind the cheap shape test, so the arity maps are only built for refinement-shaped nodes.
pub fn xae_t12_mod_refine_base_p(hd: Val, tpset: Val, env: Val) -> bool {
    xae_t12_mod_refine_base_arity_p(hd, map_merge(al_vec_get_or(env, 12, HashMap::new()), xae_mod_all_types_map(env)), al_at(env, 5), al_at(env, 6), tpset)
}

/// Cheap pre-test before any alias expansion: only a refinement expression itself, or a symbol naming a
/// non-generic alias, can expand into a refinement.  Every other annotation is left alone so a malformed one
/// keeps reporting its own diagnostic, in its own order.
pub fn xae_t12_maybe_refined_p(texpr: Val, smap: Val, tpset: Val) -> bool {
    al_or(
        xae_t12_refine_p(texpr, smap, tpset),
        || if symbolp(texpr) {
            if (!texpr.is_none()) {
                if (!al_truthy(&(xae_sym_bang_p(texpr)))) {
                    if (!tpset.contains_key(string_downcase(texpr.to_string()))) {
                        {
                            let arec = xae_lookup_alias(string_downcase(texpr.to_string()), smap);
                            ((!arec.is_none()) && (al_at(arec, 0)).is_none())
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
    )
}

/// Expands a surface type and, when it refines a base type, reports (binder-name . predicates); nil otherwise.
pub fn xae_t12_refine_of(texpr: Val, smap: Val, tpset: Val) -> Val {
    if (!(al_truthy(&(xae_t12_maybe_refined_p(texpr, smap, tpset))))) {
        None
    } else {
        let et = xae_expand_type(texpr, smap, tpset, HashMap::new(), HashMap::new());
        if al_truthy(&(xae_t12_refine_p(et, smap, tpset))) {
            cons(string_downcase(head(tail(et)).to_string()), tail(tail(et)))
        } else {
            None
        }
    }
}

/// Refinement predicates of a type annotation rewritten onto a concrete name: a parameter, a field, `result`,
/// or a nullable `(? T)` wrapper (enforced whenever the value is non-nil).
pub fn xae_t12_preds_for(texpr: Val, smap: Val, tpset: Val, to: Val) -> Val {
    if (pairp(texpr) &&
        symbolp(head(texpr)) &&
        (!head(texpr).is_none()) &&
        (string_downcase(head(texpr).to_string()) == "?") &&
        pairp(tail(texpr)) &&
        tail(tail(texpr)).is_none()) {
        let inner = xae_t12_preds_for(head(tail(texpr)), smap, tpset, to);
        if inner.is_none() {
            None
        } else {
            vec![vec![sym("if"), vec![sym("null"), to], true, xae_t12_conj(inner)]]
        }
    } else {
        let r = xae_t12_refine_of(texpr, smap, tpset);
        if r.is_none() {
            let rp = xae_t15_rec_refine_preds(texpr, smap, tpset, to);
            if rp.is_none() {
                xae_t12e_ctr_preds_for(texpr, smap, tpset, to, HashMap::new())
            } else {
                rp
            }
        } else {
            xae_t12_lvl_preds(tail(r), head(r), to, None)
        }
    }
}

/// Rewrites a refinement's predicates onto `to`: a chain level's from that level's own binder, the outermost ones
/// from `b`, so no level is ever rebound under another level's binder.
pub fn xae_t12_lvl_preds(ps: Val, b: String, to: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else if al_truthy(&(xae_t12_lvl_p(head(ps)))) {
        xae_t12_lvl_preds(tail(ps), b, to, xae_rev_append(
            xae_t12_subst_preds(tail(tail(head(ps))), string_downcase(head(tail(head(ps))).to_string()), to, None),
            acc
        ))
    } else {
        xae_t12_lvl_preds(tail(ps), b, to, cons(xae_t12_rebind_pred(head(ps), b, to), acc))
    }
}

/// One `(let ((b to)) p ...)` form per chain level of a refinement's predicate list, the outermost level last: the
/// capture-free shape the use-site hygiene scan reads, each level under its own binder exactly as the compiler's.
pub fn xae_t12_lvl_lets(ps: Val, b: String, to: Val, acc: Val, outer: Val) -> Val {
    if (!pairp(ps)) {
        reverse(
            if outer.is_none() {
                acc
            } else {
                cons(cons(sym("let"), cons(vec![vec![string_to_symbol(b), to]], reverse(outer))), acc)
            }
        )
    } else if al_truthy(&(xae_t12_lvl_p(head(ps)))) {
        xae_t12_lvl_lets(tail(ps), b, to, cons(cons(sym("let"), cons(vec![vec![head(tail(head(ps))), to]], tail(tail(head(ps))))), acc), outer)
    } else {
        xae_t12_lvl_lets(tail(ps), b, to, acc, cons(head(ps), outer))
    }
}

/// Conjoins a refinement's predicates into one expression (implicit conjunction), or nil when there are none.
pub fn xae_t12_conj(ps: Val) -> Val {
    if ps.is_none() {
        None
    } else if tail(ps).is_none() {
        head(ps)
    } else {
        cons(sym("and"), ps)
    }
}

/// Collects refinement predicates for every slot of a multi-value `(values T0 T1 ...)` return annotation.
pub fn xae_t12_values_ret_preds(slots: Val, idx: i64, smap: Val, tpset: Val, acc: Val) -> Val {
    if (!pairp(slots)) {
        reverse(acc)
    } else {
        let rsym = (if (idx == 0) { sym("result") } else { string_to_symbol(concat("__xa_cr", idx.to_string())) });
        let ps = xae_t12_preds_for(head(slots), smap, tpset, rsym);
        xae_t12_values_ret_preds(tail(slots), al_wrap((idx + 1)), smap, tpset, xae_rev_append(ps, acc))
    }
}

/// Splits a refinement return annotation (`-> Port`, `-> (? Port)`, `-> (values Port ...)`, or inline) into its
/// base type and the conjunction of its predicates over `result` / `__xa_cr<k>`; nil when unrefined.
pub fn xae_t12_ret_refine(rawret: Val, smap: Val, tpset: Val) -> Val {
    if (pairp(rawret) &&
        symbolp(head(rawret)) &&
        (!head(rawret).is_none()) &&
        (string_downcase(head(rawret).to_string()) == "values") &&
        pairp(tail(rawret))) {
        let vps = xae_t12_values_ret_preds(tail(rawret), 0, smap, tpset, None);
        if vps.is_none() {
            None
        } else {
            cons(rawret, xae_t12_conj(vps))
        }
    } else {
        let ps = xae_t12_preds_for(rawret, smap, tpset, sym("result"));
        if ps.is_none() {
            None
        } else {
            cons(
                (if al_truthy(&(xae_t12_refine_p(rawret, smap, tpset))) { head(rawret) } else { rawret }),
                xae_t12_conj(ps)
            )
        }
    }
}

/// Enforces a typed `let` / `let*` / `bind` binder's refinement predicate under `--check-contracts`.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_t12_check_typed_binder(lhs: Val, lenv: XaeLenv, genv: Val, who: String) -> Val {
    if (al_truthy(&(xae_genv_ctr(genv))) &&
        pairp(lhs) &&
        symbolp(head(lhs)) &&
        (!head(lhs).is_none()) &&
        pairp(tail(lhs)) &&
        tail(tail(lhs)).is_none()) {
        let smap = xae_genv_structs(genv);
        let tsent = xae_lenv_find(sym("__xa_tscope"), lenv);
        let tpset = (if tsent.is_none() { HashMap::new() } else { head(tail(tsent)) });
        let ps = xae_t12_preds_for(head(tail(lhs)), smap, tpset, head(lhs));
        if ps.is_none() {
            (true, genv)
        } else {
            xae_check_contract_list(ps, lenv, genv, who, who)
        }
    } else {
        (true, genv)
    }
}

/// Enforces every refined typed binder of a `bind` / `mv-let` binder list under `--check-contracts`.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_t12_check_bind_list(raw_vars: Val, lenv: XaeLenv, genv: Val, who: String) -> Val {
    if ((!al_truthy(&(xae_genv_ctr(genv)))) || (!pairp(raw_vars))) {
        (true, genv)
    } else {
        let (_ok, ng) = xae_t12_check_typed_binder(head(raw_vars), lenv, genv, who);
        xae_t12_check_bind_list(tail(raw_vars), lenv, ng, who)
    }
}

/// Binds single or multi-value return slots (`result`, `__xa_cr1`, ...) into `call-lenv` for `ensures` checking.
pub fn xae_t12_bind_ens_results(res: Val, call_lenv: XaeLenv) -> XaeLenv {
    if al_truthy(&(xae_mvp(res))) {
        xae_t12_bind_ens_slots(tail(res), 0, call_lenv)
    } else {
        cons(cons(sym("result"), xae_single(res)), call_lenv)
    }
}

/// Helper binding positional multi-value slots into `env` for `ensures` evaluation.
pub fn xae_t12_bind_ens_slots(vals: Val, idx: i64, env: XaeLenv) -> XaeLenv {
    if (!pairp(vals)) {
        env
    } else {
        let rsym = (if (idx == 0) { sym("result") } else { string_to_symbol(concat("__xa_cr", idx.to_string())) });
        xae_t12_bind_ens_slots(tail(vals), al_wrap((idx + 1)), cons(cons(rsym, head(vals)), env))
    }
}

/// Conjoins the predicates of a refined type heading a two-element `-> (T pred)` return ahead of its inline predicate,
/// given the `(base . pred)` split of that return, and strips the refinement off the base: `-> (Port (< result 100))`
/// checks `Port` as well, as the compiler's `xa-ref-rw-ret` does, where only the inline bound was checked and `(f 0)`
/// passed `--check-contracts`. The head may be any refined type, an inline spec `(i64 q (> q 0))` or a nullable
/// `(? Even)` / `(? (i64 q ...))` included: those were left out, so their predicates were silently dropped.
pub fn xae_t12_ret_alias2(rp: Val, smap: Val, tpset: Val) -> Val {
    if tail(rp).is_none() {
        rp
    } else {
        let ps = xae_t12_preds_for(head(rp), smap, tpset, sym("result"));
        if ps.is_none() {
            rp
        } else {
            cons(xae_t12_unrefine(head(rp), smap), xae_t12_conj(append(ps, vec![tail(rp)])))
        }
    }
}

/// A type expression with every refinement replaced by its base type, at any depth: the type a trait or impl
/// signature check compares, since the compiler desugars `(x Port)` and `(x (i64 r (> r 0)))` to an `i64` parameter
/// plus a contract before it compares an impl against its trait. A `fn` parameter list is a list of types, never
/// itself a refinement (`(i64 str (list i64))` only looks like one).
pub fn xae_t12_unrefine(ty: Val, smap: Val) -> Val {
    if (!pairp(ty)) {
        ty
    } else if al_truthy(&(xae_t12_refine_p(ty, smap, HashMap::new()))) {
        xae_t12_unrefine(head(ty), smap)
    } else if (symbolp(head(ty)) &&
        (!head(ty).is_none()) &&
        pairp(tail(ty)) &&
        pairp(head(tail(ty))) &&
        al_truthy(&({
            let h = string_downcase(head(ty).to_string());
            ((h == "fn") || (h == "function"))
        }))) {
        cons(
            head(ty),
            cons(
                xae_t12_unrefine_list(head(tail(ty)), smap, None),
                xae_t12_unrefine_list(tail(tail(ty)), smap, None)
            )
        )
    } else {
        xae_t12_unrefine_list(ty, smap, None)
    }
}

/// Spine walk of `xae-t12-unrefine` over the elements of one type expression (a dotted tail is kept as it is).
pub fn xae_t12_unrefine_list(xs: Val, smap: Val, acc: Val) -> Val {
    if pairp(xs) {
        xae_t12_unrefine_list(tail(xs), smap, cons(xae_t12_unrefine(head(xs), smap), acc))
    } else {
        xae_rev_onto(acc, xs)
    }
}

/// Constructor `requires` clauses for a declaration's fields: each refined field's predicates rewritten onto that
/// field's own constructor parameter, in field order.
pub fn xae_t12_field_reqs(raw_fields: Val, fields: Val, smap: Val, tpset: Val) -> Val {
    if ((!pairp(raw_fields)) || (!pairp(fields))) {
        None
    } else {
        append(
            if (pairp(head(raw_fields)) && pairp(tail(head(raw_fields)))) {
                xae_t12_preds_for(head(tail(head(raw_fields))), smap, tpset, head(fields))
            } else {
                None
            },
            xae_t12_field_reqs(tail(raw_fields), tail(fields), smap, tpset)
        )
    }
}

/// Per-field `requires` clauses for the generated functional updaters, rewritten onto the updater's reserved
/// `__xa_snv` parameter (the compiler's name): a user-visible `nv` was captured by a field predicate calling `nv`.
pub fn xae_t12_field_upd_reqs(raw_fields: Val, smap: Val, tpset: Val) -> Val {
    if (!pairp(raw_fields)) {
        None
    } else {
        cons(
            if (pairp(head(raw_fields)) && pairp(tail(head(raw_fields)))) {
                xae_t12_preds_for(head(tail(head(raw_fields))), smap, tpset, sym("__xa_snv"))
            } else {
                None
            },
            xae_t12_field_upd_reqs(tail(raw_fields), smap, tpset)
        )
    }
}

/// Lexical environment a generated struct or ADT helper closes over: the declaration's type parameters as the
/// `__xa_tscope` a generic definition's closure carries, so a field invariant's `(lambda ((y E)) ...)` validates `E` as
/// the parameter under `--check-contracts` instead of failing "unknown type e"; nil for a non-generic declaration.
pub fn xae_t12_tscope(tpset: Val) -> Val {
    if (tpset.len() == 0) {
        None
    } else {
        vec![cons(sym("__xa_tscope"), cons(tpset, HashMap::new()))]
    }
}

/// Base type of a refined annotation: its alias-expanded form with every refinement stripped, a `(struct X)` read as `X`.
pub fn xae_t12_base_type(texpr: Val, smap: Val, tpset: Val) -> Val {
    xae_type_unstruct(xae_t12_unrefine(xae_expand_type(texpr, smap, tpset, HashMap::new(), HashMap::new()), smap))
}

/// Desugars one trait method signature's refinements into the contract clauses the trait carries onto every impl of the
/// method, overriding or inheriting, as the compiler's `xa-ref-rw-trait` does: a refined `(x T)` parameter keeps its base
/// type plus a `(requires pred)` clause, a refined return (`-> Even`, `-> (i64 r (> r 0))`, a two-element `-> (Even pred)`)
/// its base type plus an `(ensures pred)` clause, ahead of the method's own contracts. Returns `#(params ret contracts)`.
/// Comparing the impl with the refined types left the predicates out: `(y (i64 p (> p 0)))` and `-> Even` were accepted
/// and silently dropped under `--check-contracts` while every compiled build rejected the impl.
pub fn xae_t12_trait_sig(params: Val, ret: Val, ctrs: Val, smap: Val, tpset: Val) -> Val {
    let (ps, reqs) = xae_t12_trait_params(params, smap, tpset, None, None);
    let rr = xae_t12_trait_ret(ret, smap, tpset);
    vec![
        ps,
        (if rr.is_none() { ret } else { head(rr) }),
        append(reqs, append((if rr.is_none() { None } else { vec![vec![sym("ensures"), tail(rr)]] }), ctrs))
    ]
}

/// Parameters of a trait method with each refined `(x T)` entry at its base type, and a `(requires p)` clause for every
/// predicate of each refined entry, in order. Any other entry stays verbatim for the parameter checks.
pub fn xae_t12_trait_params(ps: Val, smap: Val, tpset: Val, pacc: Val, racc: Val) -> Val {
    if (!pairp(ps)) {
        (reverse(pacc), reverse(racc))
    } else {
        let p = head(ps);
        let preds = if (pairp(p) &&
                symbolp(head(p)) &&
                (!head(p).is_none()) &&
                pairp(tail(p)) &&
                tail(tail(p)).is_none()) {
            xae_t12_preds_for(head(tail(p)), smap, tpset, head(p))
        } else {
            None
        };
        if preds.is_none() {
            xae_t12_trait_params(tail(ps), smap, tpset, cons(p, pacc), racc)
        } else {
            xae_t12_trait_params(tail(ps), smap, tpset, cons(vec![head(p), xae_t12_base_type(head(tail(p)), smap, tpset)], pacc), xae_t12_reqs_onto(preds, racc))
        }
    }
}

/// Pushes one `(requires p)` clause per predicate onto a reversed clause list.
pub fn xae_t12_reqs_onto(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        acc
    } else {
        xae_t12_reqs_onto(tail(ps), cons(vec![sym("requires"), head(ps)], acc))
    }
}

/// Base type and `result` predicate of a refined trait method return, the split the compiler's `xa-ref-trait-ret` makes: a
/// refined alias or inline spec, or a two-element `(T pred)` over a refined type `T` (an alias, an inline spec or a
/// nullable `(? ...)` of either) whose `pred` is a call form or `result` (`xae-split-ret-refinement-tp`); nil for any
/// other return, a plain two-element `(T pred)` and an ill-formed `(Even b)` included, which stay in the signature as
/// written.
pub fn xae_t12_trait_ret(ret: Val, smap: Val, tpset: Val) -> Val {
    let rr = xae_t12_ret_refine(ret, smap, tpset);
    if (!rr.is_none()) {
        cons(xae_t12_base_type(ret, smap, tpset), tail(rr))
    } else if (pairp(ret) &&
        (xae_proper_list_len_loop(ret, 0) == 2) &&
        (!head(ret).is_none()) &&
        al_truthy(&(xae_t12_ret_pred_form_p(head(tail(ret)), smap, tpset)))) {
        let aps = xae_t12_preds_for(head(ret), smap, tpset, sym("result"));
        if aps.is_none() {
            None
        } else {
            cons(xae_t12_base_type(head(ret), smap, tpset), xae_t12_conj(append(aps, vec![head(tail(ret))])))
        }
    } else {
        None
    }
}

/// True when the second element `p0` of a two-element `(T p0)` return can be its predicate, as
/// `xae-split-ret-refinement-tp` splits one: a call form, never a quoted datum `'foo` (a singleton type), or the bare
/// `result` unless a type parameter or a 0-arity type of that name hides it.
pub fn xae_t12_ret_pred_form_p(p0: Val, smap: Val, tpset: Val) -> bool {
    if (pairp(p0) && (!al_truthy(&(xae_t12_quote_type_p(p0))))) {
        true
    } else {
        if al_eq(p0, sym("result")) {
            if (!tpset.contains_key("result")) {
                {
                    let ar = xae_lookup_tdecl_arity("result", smap);
                    (ar.is_none() || (!(ar == 0)))
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True when a lowercase name is one of a closed union's singleton members.
pub fn xae_t12_mem_p(s: String, mems: Val) -> bool {
    if pairp(mems) {
        (if (head(mems) == s) { true } else { xae_t12_mem_p(s, tail(mems)) })
    } else {
        None
    }
}

/// Seed a string membership map from `keys` for O(N) missing-member scanning.
// local
fn xae_t12_key_set(ks: Val, m: Val) -> Val {
    if (!pairp(ks)) {
        m
    } else {
        xae_t12_key_set(tail(ks), map_put(m, head(ks), true))
    }
}

/// Map-backed O(N) loop collecting uncovered singleton union members in declaration order.
// local
fn xae_t12_missing_set(mems: Val, kset: Val, acc: Val) -> Val {
    if (!pairp(mems)) {
        reverse(acc)
    } else if kset.contains_key(head(mems)) {
        xae_t12_missing_set(tail(mems), kset, acc)
    } else {
        xae_t12_missing_set(tail(mems), kset, cons(head(mems), acc))
    }
}

/// Members of a closed union that no `case` arm key covers, in declaration order.
pub fn xae_t12_missing(mems: Val, keys: Val, acc: Val) -> Val {
    xae_t12_missing_set(mems, xae_t12_key_set(keys, HashMap::new()), acc)
}

/// Collect `'member` chunks in O(N) time for singleton union formatting.
// local
fn xae_t12_mems_chunks(mems: Val, acc: Val) -> Val {
    if (!pairp(mems)) {
        reverse(acc)
    } else {
        xae_t12_mems_chunks(tail(mems), cons(concat("'", head(mems)), acc))
    }
}

/// Renders a singleton member list as the `'get | 'post` spelling used in every T12 case diagnostic.
pub fn xae_t12_mems_name(mems: Val, acc: String) -> String {
    let joined = string_join(xae_t12_mems_chunks(mems, None), " | ");
    if (acc == "") {
        joined
    } else if (joined == "") {
        acc
    } else {
        concat(acc, " | ", joined)
    }
}

/// Collects the singleton member names of a closed union, or nil when any member is not a singleton (a mixed
/// union such as `(or 'ok str)` is deliberately not exhaustiveness-checked).
pub fn xae_t12_singleton_members(ms: Val, acc: Val) -> Val {
    if (!pairp(ms)) {
        reverse(acc)
    } else if (!al_truthy(&(xae_t12_quote_type_p(head(ms))))) {
        None
    } else {
        let nm = xae_t12_singleton_name(head(ms));
        if nm.is_none() {
            None
        } else {
            xae_t12_singleton_members(tail(ms), cons(nm, acc))
        }
    }
}

/// Static type of an already-expanded annotation for the T12 audits in O(N) without re-expanding nested containers.
// local
fn xae_t12_static_ty_exp(et: Val, noms: Val) -> Val {
    if al_truthy(&(xae_t12_quote_type_p(et))) {
        let nm = xae_t12_singleton_name(et);
        if nm.is_none() {
            None
        } else {
            cons(sym("syms"), vec![nm])
        }
    } else if (pairp(et) && symbolp(head(et)) && (!head(et).is_none())) {
        let hd = string_downcase(head(et).to_string());
        if (hd == "or") {
            let ms = xae_t12_singleton_members(tail(et), None);
            if ms.is_none() {
                let nm = xae_t12_union_nom(tail(et), noms);
                if nm.is_none() {
                    None
                } else {
                    cons(sym("nom"), nm)
                }
            } else {
                cons(sym("syms"), ms)
            }
        } else if ((hd == "?") && pairp(tail(et)) && tail(tail(et)).is_none()) {
            let in_ = xae_t12_static_ty_exp(head(tail(et)), noms);
            if in_.is_none() {
                None
            } else {
                cons(sym("opt"), in_)
            }
        } else if (((hd == "list") || (hd == "vec") || (hd == "pvec")) && pairp(tail(et))) {
            let el = xae_t12_static_ty_exp(head(tail(et)), noms);
            if el.is_none() {
                None
            } else {
                cons(sym("cont"), el)
            }
        } else if ((hd == "pair") && pairp(tail(et)) && pairp(tail(tail(et))) && tail(tail(tail(et))).is_none()) {
            let a = xae_t12_static_ty_exp(head(tail(et)), noms);
            let b = xae_t12_static_ty_exp(nth(2, et), noms);
            if (a.is_none() && b.is_none()) {
                None
            } else {
                cons(sym("pair"), cons(a, b))
            }
        } else {
            None
        }
    } else if (symbolp(et) && (!et.is_none()) && noms.contains_key(string_downcase(et.to_string()))) {
        cons(sym("nom"), string_downcase(et.to_string()))
    } else {
        None
    }
}

/// Static type of one annotation for the T12 audits, expanding aliases once at entry.
pub fn xae_t12_static_ty(texpr: Val, smap: Val, tpset: Val, noms: Val) -> Val {
    xae_t12_static_ty_exp(xae_expand_type(texpr, smap, tpset, HashMap::new(), HashMap::new()), noms)
}

/// First declared struct or ADT member of a closed union, so narrowing a union away is not a back door into a
/// struct value: the store seal fires on `(or Pt1 Pt2)` exactly as it does on `Pt1`.
pub fn xae_t12_union_nom(ms: Val, noms: Val) -> Val {
    if (!pairp(ms)) {
        None
    } else if (symbolp(head(ms)) &&
        (!head(ms).is_none()) &&
        noms.contains_key(string_downcase(head(ms).to_string()))) {
        string_downcase(head(ms).to_string())
    } else {
        xae_t12_union_nom(tail(ms), noms)
    }
}

pub fn xae_t12_case_keys(cls: Val, acc: Val, dflt: Val) -> Val {
    if (!pairp(cls)) {
        (reverse(acc), dflt)
    } else {
        let cl = head(cls);
        if (!pairp(cl)) {
            xae_t12_case_keys(tail(cls), acc, dflt)
        } else {
            let chd = head(cl);
            if (symbolp(chd) &&
                (!chd.is_none()) &&
                al_truthy(&({
                    let s = string_downcase(chd.to_string());
                    ((s == "else") || (s == "t"))
                }))) {
                xae_t12_case_keys(tail(cls), acc, true)
            } else if (pairp(chd) && al_truthy(&(xae_case_proper_p(chd)))) {
                xae_t12_case_keys(tail(cls), xae_rev_append(chd, acc), dflt)
            } else if chd.is_none() {
                xae_t12_case_keys(tail(cls), acc, dflt)
            } else {
                xae_t12_case_keys(tail(cls), cons(chd, acc), dflt)
            }
        }
    }
}

/// Rejects the `(quote s)` key spelling: `case` datums are unevaluated, so it compares against a two-element
/// list and can never match the symbol the scrutinee holds.
pub fn xae_t12_reject_quoted_key(k: Val) -> Val {
    let nm = xae_t12_singleton_name(k);
    xae_raise(concat("Type error: case key ", xae_format_sexp(k), " never matches a symbol (case keys are unevaluated datums); write the bare key (", (if nm.is_none() { "sym" } else { nm }), ")"))
}

/// Checks each `case` key of a closed singleton-union scrutinee: non-members are unreachable and repeats are
/// duplicates, whether they repeat across arms or inside one arm's key list. `open` (a catch-all over a lone
/// singleton, matching the compiler's open dispatch) skips the reachability test but still rejects quoted
/// and repeated keys.
pub fn xae_t12_chk_case_keys(keys: Val, mems: Val, seen: Val, open: Val) -> Val {
    if (!pairp(keys)) {
        true
    } else {
        let k = head(keys);
        if al_truthy(&(xae_t12_quote_type_p(k))) {
            xae_t12_reject_quoted_key(k)
        } else if (al_truthy(&(open)) && (!(symbolp(k) && (!k.is_none())))) {
            xae_t12_chk_case_keys(tail(keys), mems, seen, open)
        } else if (!(symbolp(k) && (!k.is_none()))) {
            xae_raise(concat("Type error: unreachable case arm key ", xae_format_sexp(k), ": not a member of ", xae_t12_mems_name(mems, "")))
        } else if seen.contains_key(string_downcase(k.to_string())) {
            xae_raise(concat("Type error: duplicate case arm key '", string_downcase(k.to_string())))
        } else if ((!al_truthy(&(open))) &&
            (!(al_truthy(&(xae_t12_mem_p(string_downcase(k.to_string()), mems)))))) {
            xae_raise(concat("Type error: unreachable case arm key '", string_downcase(k.to_string()), ": not a member of ", xae_t12_mems_name(mems, "")))
        } else {
            xae_t12_chk_case_keys(tail(keys), mems, map_put(seen, string_downcase(k.to_string()), true), open)
        }
    }
}

/// Lowercase names of the collected `case` keys, for the coverage comparison against the union's members.
pub fn xae_t12_key_names(keys: Val, acc: Val) -> Val {
    if (!pairp(keys)) {
        reverse(acc)
    } else {
        xae_t12_key_names(tail(keys), cons(string_downcase(head(keys).to_string()), acc))
    }
}

/// Full static audit of one `case` over a closed singleton union: key legality, then coverage when no default arm
/// absorbs the remaining members. Declared 2+ member unions (`inf` = nil) keep reachability under a catch-all,
/// while narrowed/inferred unions (`inf` = t) and lone singletons get the open scan.
pub fn xae_t12_chk_case_arms(mems: Val, cls: Val, inf: bool) -> Val {
    let (keys, dflt) = xae_t12_case_keys(cls, None, None);
    xae_t12_chk_case_keys(keys, mems, HashMap::new(), if al_truthy(&(dflt)) {
        (if al_truthy(&(inf)) { inf } else { (!pairp(tail(mems))) })
    } else {
        None
    });
    if al_truthy(&(dflt)) {
        true
    } else {
        let miss = xae_t12_missing(mems, xae_t12_key_names(keys, None), None);
        if miss.is_none() {
            true
        } else {
            xae_raise(concat("Type error: non-exhaustive case over ", xae_t12_mems_name(mems, ""), ": missing ", xae_t12_mems_name(miss, "")))
        }
    }
}

/// Looks up the audited static type a name carries in the current scope, or nil for anything untracked.
pub fn xae_t12_env_ty(x: Val, env: Val) -> Val {
    if (symbolp(x) && (!x.is_none())) {
        env.get(string_downcase(x.to_string()))
    } else {
        None
    }
}

/// Drops one member name from a closed singleton member list.
pub fn xae_t12_drop_mem(nm: String, mems: Val, acc: Val) -> Val {
    if (!pairp(mems)) {
        reverse(acc)
    } else if (head(mems) == nm) {
        xae_t12_drop_mem(nm, tail(mems), acc)
    } else {
        xae_t12_drop_mem(nm, tail(mems), cons(head(mems), acc))
    }
}

/// Extracts `(var-key . sym-name)` from an `(eq x 's)` / `(equal 's x)` test, else nil.
pub fn xae_t12_eq_pair(args: Val) -> Val {
    if (!(pairp(args) && pairp(tail(args)) && tail(tail(args)).is_none())) {
        None
    } else {
        let a = head(args);
        let b = head(tail(args));
        let an = (if al_truthy(&(xae_t12_quote_type_p(a))) { xae_t12_singleton_name(a) } else { None });
        let bn = (if al_truthy(&(xae_t12_quote_type_p(b))) { xae_t12_singleton_name(b) } else { None });
        if (an.is_none() && (!bn.is_none()) && symbolp(a) && (!a.is_none())) {
            cons(string_downcase(a.to_string()), bn)
        } else if (bn.is_none() && (!an.is_none()) && symbolp(b) && (!b.is_none())) {
            cons(string_downcase(b.to_string()), an)
        } else {
            None
        }
    }
}

/// Narrows a closed singleton union (or optional wrapper around one) under an equality test and branch polarity.
pub fn xae_t12_narrow_sym_ty(ty: Val, nm: String, pol: bool) -> Val {
    if (!pairp(ty)) {
        ty
    } else if al_eq(head(ty), sym("opt")) {
        let in_ = xae_t12_narrow_sym_ty(tail(ty), nm, pol);
        if al_truthy(&(pol)) {
            in_
        } else if in_.is_none() {
            None
        } else {
            cons(sym("opt"), in_)
        }
    } else if (al_eq(head(ty), sym("syms")) || al_eq(head(ty), sym("syms-inf"))) {
        let ms = tail(ty);
        if al_truthy(&(pol)) {
            if al_truthy(&(xae_t12_mem_p(nm, ms))) {
                cons(sym("syms-inf"), vec![nm])
            } else {
                ty
            }
        } else {
            let rest = xae_t12_drop_mem(nm, ms, None);
            if rest.is_none() {
                ty
            } else {
                cons(sym("syms-inf"), rest)
            }
        }
    } else {
        ty
    }
}

/// Collect the proper prefix of `cs` in reverse order into `acc` without crashing on improper lists.
// local
fn xae_t12_rev_prefix(cs: Val, acc: Val) -> Val {
    if (!pairp(cs)) {
        acc
    } else {
        xae_t12_rev_prefix(tail(cs), cons(head(cs), acc))
    }
}

/// Push reversed operand list `rcs` onto `stk` tagged with polarity `pol`.
// local
fn xae_t12_push_pol(rcs: Val, pol: bool, stk: Val) -> Val {
    if rcs.is_none() {
        stk
    } else {
        xae_t12_push_pol(tail(rcs), pol, cons(cons(head(rcs), pol), stk))
    }
}

/// Explicit-stack worker applying flow-sensitive narrowing for `if`/`cond`/`and`/`or`/`not`/`null`/`eq`/`equal`.
// local
fn xae_t12_narrow_work(stk: Val, env: Val) -> Val {
    if (stk.is_none() || (env.len() == 0)) {
        env
    } else {
        let cond_e = head(head(stk));
        let pol = tail(head(stk));
        let rest = tail(stk);
        if (symbolp(cond_e) && (!cond_e.is_none())) {
            let k = string_downcase(cond_e.to_string());
            let ty = env.get(k);
            xae_t12_narrow_work(rest, if (al_truthy(&(pol)) && pairp(ty) && al_eq(head(ty), sym("opt"))) {
                map_put(env, k, tail(ty))
            } else {
                env
            })
        } else if (!(pairp(cond_e) && symbolp(head(cond_e)) && (!head(cond_e).is_none()))) {
            xae_t12_narrow_work(rest, env)
        } else {
            let hn = string_downcase(head(cond_e).to_string());
            let args = tail(cond_e);
            if env.contains_key(hn) {
                xae_t12_narrow_work(rest, env)
            } else if ((hn == "not") && pairp(args) && tail(tail(cond_e)).is_none()) {
                xae_t12_narrow_work(cons(cons(head(args), (!al_truthy(&(pol)))), rest), env)
            } else if ((hn == "and") && al_truthy(&(pol))) {
                xae_t12_narrow_work(xae_t12_push_pol(xae_t12_rev_prefix(args, None), true, rest), env)
            } else if ((hn == "or") && (!al_truthy(&(pol)))) {
                xae_t12_narrow_work(xae_t12_push_pol(xae_t12_rev_prefix(args, None), None, rest), env)
            } else if ((hn == "null") &&
                pairp(args) &&
                tail(args).is_none() &&
                symbolp(head(args)) &&
                (!head(args).is_none())) {
                let k = string_downcase(head(args).to_string());
                let ty = env.get(k);
                xae_t12_narrow_work(rest, if ((!al_truthy(&(pol))) && pairp(ty) && al_eq(head(ty), sym("opt"))) {
                    map_put(env, k, tail(ty))
                } else {
                    env
                })
            } else if ((hn == "eq") || (hn == "equal")) {
                let pr = xae_t12_eq_pair(args);
                if pr.is_none() {
                    xae_t12_narrow_work(rest, env)
                } else {
                    let ty = env.get(head(pr));
                    xae_t12_narrow_work(rest, if ty.is_none() {
                        env
                    } else {
                        map_put(env, head(pr), xae_t12_narrow_sym_ty(ty, tail(pr), pol))
                    })
                }
            } else {
                xae_t12_narrow_work(rest, env)
            }
        }
    }
}

/// Applies flow-sensitive narrowing for unshadowed `if` / `cond` / `and` / `or` / `not` / `null` / `eq` / `equal` to `env`.
pub fn xae_t12_narrow_env(cond_e: Val, pol: bool, env: Val) -> Val {
    if (env.len() == 0) {
        env
    } else {
        xae_t12_narrow_work(vec![cons(cond_e, pol)], env)
    }
}

/// Finds the parameter index whose raw type equals generic type parameter `tp`, or -1.
pub fn xae_t12_find_tparam_idx(ptys: Val, tp: String, idx: i64) -> i64 {
    if (!pairp(ptys)) {
        -1
    } else if (symbolp(head(ptys)) &&
        (!head(ptys).is_none()) &&
        (string_downcase(head(ptys).to_string()) == tp)) {
        idx
    } else {
        xae_t12_find_tparam_idx(tail(ptys), tp, al_wrap((idx + 1)))
    }
}

/// Resolves the audited static type of a scrutinee expression: a local variable, unshadowed container read,
/// or unshadowed annotated/generic call.
pub fn xae_t12_expr_ty(e: Val, env: Val, fsigs: Val, smap: Val, noms: Val) -> Val {
    if (symbolp(e) && (!e.is_none())) {
        env.get(string_downcase(e.to_string()))
    } else if (!(pairp(e) && symbolp(head(e)) && (!head(e).is_none()))) {
        None
    } else {
        let hn = string_downcase(head(e).to_string());
        let args = tail(e);
        if env.contains_key(hn) {
            None
        } else if ((hn == "car") && pairp(args) && tail(args).is_none()) {
            let ct = xae_t12_expr_ty(head(args), env, fsigs, smap, noms);
            if (pairp(ct) && al_eq(head(ct), sym("cont"))) {
                tail(ct)
            } else if (pairp(ct) && al_eq(head(ct), sym("pair"))) {
                head(tail(ct))
            } else {
                None
            }
        } else if ((hn == "cdr") && pairp(args) && tail(args).is_none()) {
            let ct = xae_t12_expr_ty(head(args), env, fsigs, smap, noms);
            if (pairp(ct) && al_eq(head(ct), sym("pair"))) {
                tail(tail(ct))
            } else {
                None
            }
        } else if (((hn == "vec-ref") || (hn == "pvec-ref") || (hn == "at")) && pairp(args)) {
            let ct = xae_t12_expr_ty(head(args), env, fsigs, smap, noms);
            if (pairp(ct) && al_eq(head(ct), sym("cont"))) {
                tail(ct)
            } else {
                None
            }
        } else if ((hn == "nth") && pairp(args) && pairp(tail(args))) {
            let ct = xae_t12_expr_ty(head(tail(args)), env, fsigs, smap, noms);
            if (pairp(ct) && al_eq(head(ct), sym("cont"))) {
                tail(ct)
            } else {
                None
            }
        } else if fsigs.contains_key(hn) {
            let sig = fsigs.get(hn);
            let tpset = al_at(sig, 0);
            let ptys = al_at(sig, 1);
            let rty = al_at(sig, 2);
            if rty.is_none() {
                None
            } else if (symbolp(rty) && tpset.contains_key(string_downcase(rty.to_string()))) {
                let ix = xae_t12_find_tparam_idx(ptys, string_downcase(rty.to_string()), 0);
                if ((ix >= 0) && (ix < xae_proper_list_len_loop(args, 0))) {
                    xae_t12_expr_ty(nth(ix, args), env, fsigs, smap, noms)
                } else {
                    None
                }
            } else {
                xae_t12_static_ty(rty, smap, tpset, noms)
            }
        } else {
            None
        }
    }
}

/// Collects raw parameter/return types of top-level function definitions for call-return auditing.
pub fn xae_t12_collect_fsigs(forms: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        if (!(pairp(f) && symbolp(head(f)) && (!head(f).is_none()))) {
            xae_t12_collect_fsigs(tail(forms), acc)
        } else {
            let hn = string_downcase(head(f).to_string());
            if (((hn == "progn") || (hn == "module")) && al_truthy(&(xae_case_proper_p(f)))) {
                xae_t12_collect_fsigs(tail(forms), xae_t12_collect_fsigs(tail(f), acc))
            } else if ((hn == "__xa_mod_top") && (xae_proper_list_len_loop(f, 0) >= 3)) {
                xae_t12_collect_fsigs(tail(forms), xae_t12_collect_fsigs(vec![nth(2, f)], acc))
            } else if (((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) &&
                pairp(tail(f)) &&
                pairp(tail(tail(f)))) {
                let hinfo = xae_parse_fn_hdr(head(tail(f)));
                let fnm = string_downcase((al_at(hinfo, 0)).to_string());
                let tpset = al_at(hinfo, 2);
                let ptys = xae_t12_raw_param_tys(nth(2, f), None);
                let rest = tail(tail(tail(f)));
                let rty = if (pairp(rest) &&
                        symbolp(head(rest)) &&
                        (string_downcase(head(rest).to_string()) == "->") &&
                        pairp(tail(rest))) {
                    head(tail(rest))
                } else {
                    None
                };
                xae_t12_collect_fsigs(tail(forms), map_put(acc, fnm, vec![tpset, ptys, rty]))
            } else {
                xae_t12_collect_fsigs(tail(forms), acc)
            }
        }
    }
}

/// Extracts raw parameter type expressions (nil for untyped params) in positional order.
pub fn xae_t12_raw_param_tys(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        let p = head(ps);
        xae_t12_raw_param_tys(tail(ps), cons((if (pairp(p) && pairp(tail(p))) { head(tail(p)) } else { None }), acc))
    }
}

/// Walks a list of expressions for the T12 static audits.
pub fn xae_t12_walk_list(xs: Val, env: Val, noms: Val, smap: Val, fsigs: Val) -> Val {
    if pairp(xs) {
        xae_t12_walk(head(xs), env, noms, smap, fsigs);
        xae_t12_walk_list(tail(xs), env, noms, smap, fsigs)
    } else {
        true
    }
}

/// Records one typed binder's audited static type, forgetting any outer name it shadows.
pub fn xae_t12_bind_one(p: Val, env: Val, noms: Val, smap: Val, tpset: Val) -> Val {
    if (symbolp(p) && (!p.is_none())) {
        map_put(env, string_downcase(p.to_string()), None)
    } else if (pairp(p) && symbolp(head(p)) && (!head(p).is_none()) && pairp(tail(p))) {
        map_put(env, string_downcase(head(p).to_string()), xae_t12_static_ty(head(tail(p)), smap, tpset, noms))
    } else {
        env
    }
}

/// Extends a scope with every binder of a parameter or binder list, typed entries included.
pub fn xae_t12_bind_params(ps: Val, env: Val, noms: Val, smap: Val, tpset: Val) -> Val {
    if (!pairp(ps)) {
        env
    } else {
        xae_t12_bind_params(tail(ps), xae_t12_bind_one(head(ps), env, noms, smap, tpset), noms, smap, tpset)
    }
}

/// Audits a `def`/`def-`/`defun`/`defun-local` body under a scope built from its typed parameters.
pub fn xae_t12_walk_def(args: Val, env: Val, noms: Val, smap: Val, fsigs: Val) -> Val {
    if ((!pairp(args)) || (!pairp(tail(args)))) {
        true
    } else {
        let hinfo = xae_parse_fn_hdr(head(args));
        let tpset = al_at(hinfo, 2);
        xae_t12_walk_list(tail(tail(args)), xae_t12_bind_params(head(tail(args)), env, noms, smap, tpset), noms, smap, fsigs)
    }
}

/// Audits a `lambda` body under a scope extended with its own binders.
pub fn xae_t12_walk_lambda(args: Val, env: Val, noms: Val, smap: Val, fsigs: Val) -> Val {
    if (!pairp(args)) {
        true
    } else {
        xae_t12_walk_list(tail(args), xae_t12_bind_params(head(args), env, noms, smap, HashMap::new()), noms, smap, fsigs)
    }
}

/// Audits `let` / `let*` / `par-let`: sequential scope for `let*`, parallel scope for `let`/`par-let`.
pub fn xae_t12_walk_let(hn: Val, args: Val, env: Val, noms: Val, smap: Val, fsigs: Val) -> Val {
    if (!pairp(args)) {
        true
    } else if (hn == "let*") {
        xae_t12_walk_letstar_bnds(head(args), tail(args), env, noms, smap, fsigs)
    } else {
        xae_t12_walk_bnd_inits(head(args), env, noms, smap, fsigs);
        xae_t12_walk_list(tail(args), xae_t12_bind_bnds(head(args), env, noms, smap), noms, smap, fsigs)
    }
}

/// Walks `let*` bindings sequentially so each binding's static type is visible to later initializers.
pub fn xae_t12_walk_letstar_bnds(bnds: Val, body: Val, env: Val, noms: Val, smap: Val, fsigs: Val) -> Val {
    if (!pairp(bnds)) {
        xae_t12_walk_list(body, env, noms, smap, fsigs)
    } else {
        let b = head(bnds);
        if pairp(b) {
            xae_t12_walk_list(tail(b), env, noms, smap, fsigs);
        } else {
            true;
        }
        xae_t12_walk_letstar_bnds(tail(bnds), body, (if pairp(b) { xae_t12_bind_one(head(b), env, noms, smap, HashMap::new()) } else { env }), noms, smap, fsigs)
    }
}

/// Walks the initializer expressions of a binding list.
pub fn xae_t12_walk_bnd_inits(bnds: Val, env: Val, noms: Val, smap: Val, fsigs: Val) -> Val {
    if (!pairp(bnds)) {
        true
    } else {
        if pairp(head(bnds)) {
            xae_t12_walk_list(tail(head(bnds)), env, noms, smap, fsigs);
        } else {
            true;
        }
        xae_t12_walk_bnd_inits(tail(bnds), env, noms, smap, fsigs)
    }
}

/// Extends a scope with every binding-list left-hand side, typed `(x T)` forms included.
pub fn xae_t12_bind_bnds(bnds: Val, env: Val, noms: Val, smap: Val) -> Val {
    if (!pairp(bnds)) {
        env
    } else {
        xae_t12_bind_bnds(tail(bnds), if pairp(head(bnds)) {
            xae_t12_bind_one(head(head(bnds)), env, noms, smap, HashMap::new())
        } else {
            env
        }, noms, smap)
    }
}

/// Audits `bind` / `mv-let`: the producer in the outer scope, the body under the extended one.
pub fn xae_t12_walk_bind(args: Val, env: Val, noms: Val, smap: Val, fsigs: Val) -> Val {
    if ((!pairp(args)) || (!pairp(tail(args)))) {
        true
    } else {
        xae_t12_walk(head(tail(args)), env, noms, smap, fsigs);
        xae_t12_walk_list(tail(tail(args)), xae_t12_bind_params(head(args), env, noms, smap, HashMap::new()), noms, smap, fsigs)
    }
}

/// Walks only the bodies of clause lists whose binders this audit does not model, with a cleared scope so a
/// pattern variable can never be mistaken for an outer binding.
pub fn xae_t12_walk_cl_bodies(cls: Val, env: Val, noms: Val, smap: Val, fsigs: Val, clear: bool) -> Val {
    if (!pairp(cls)) {
        true
    } else {
        if pairp(head(cls)) {
            xae_t12_walk_list(tail(head(cls)), (if al_truthy(&(clear)) { HashMap::new() } else { env }), noms, smap, fsigs);
        } else {
            true;
        }
        xae_t12_walk_cl_bodies(tail(cls), env, noms, smap, fsigs, clear)
    }
}

/// Audits `if` with flow-sensitive narrowing on both branches without re-traversing nested `and`/`or` tests.
pub fn xae_t12_walk_if(args: Val, env: Val, noms: Val, smap: Val, fsigs: Val) -> Val {
    if (!pairp(args)) {
        true
    } else {
        let c = head(args);
        let has_t = pairp(tail(args));
        let has_f = pairp(tail(tail(args)));
        let m_t = (if al_truthy(&(has_t)) { xae_t12_sc_match_p(c, true, env) } else { None });
        let m_f = if (!al_truthy(&(m_t))) {
            (if al_truthy(&(has_f)) { xae_t12_sc_match_p(c, None, env) } else { None })
        } else {
            None
        };
        if al_truthy(&(m_t)) {
            let et = xae_t12_walk_narrow(c, true, env, noms, smap, fsigs);
            xae_t12_walk(head(tail(args)), et, noms, smap, fsigs);
            if al_truthy(&(has_f)) {
                xae_t12_walk(nth(2, args), xae_t12_narrow_env(c, None, env), noms, smap, fsigs)
            } else {
                true
            }
        } else if al_truthy(&(m_f)) {
            let ef = xae_t12_walk_narrow(c, None, env, noms, smap, fsigs);
            if al_truthy(&(has_t)) {
                xae_t12_walk(head(tail(args)), xae_t12_narrow_env(c, true, env), noms, smap, fsigs);
            } else {
                true;
            }
            xae_t12_walk(nth(2, args), ef, noms, smap, fsigs)
        } else {
            xae_t12_walk(c, env, noms, smap, fsigs);
            if al_truthy(&(has_t)) {
                xae_t12_walk(head(tail(args)), xae_t12_narrow_env(c, true, env), noms, smap, fsigs);
            } else {
                true;
            }
            if al_truthy(&(has_f)) {
                xae_t12_walk(nth(2, args), xae_t12_narrow_env(c, None, env), noms, smap, fsigs)
            } else {
                true
            }
        }
    }
}

/// Audits `cond` clauses sequentially, propagating negated test narrowings in O(N) without re-traversing `and`/`or`.
pub fn xae_t12_walk_cond(cls: Val, env: Val, noms: Val, smap: Val, fsigs: Val) -> Val {
    if (!pairp(cls)) {
        true
    } else {
        let cl = head(cls);
        let more = pairp(tail(cls));
        if (!pairp(cl)) {
            xae_t12_walk_cond(tail(cls), env, noms, smap, fsigs)
        } else {
            let test = head(cl);
            let has_b = pairp(tail(cl));
            let m_t = (if al_truthy(&(has_b)) { xae_t12_sc_match_p(test, true, env) } else { None });
            let m_f = if (!al_truthy(&(m_t))) {
                (if al_truthy(&(more)) { xae_t12_sc_match_p(test, None, env) } else { None })
            } else {
                None
            };
            if al_truthy(&(m_t)) {
                let et = xae_t12_walk_narrow(test, true, env, noms, smap, fsigs);
                xae_t12_walk_list(tail(cl), et, noms, smap, fsigs);
                if al_truthy(&(more)) {
                    xae_t12_walk_cond(tail(cls), xae_t12_narrow_env(test, None, env), noms, smap, fsigs)
                } else {
                    true
                }
            } else if al_truthy(&(m_f)) {
                let ef = xae_t12_walk_narrow(test, None, env, noms, smap, fsigs);
                if al_truthy(&(has_b)) {
                    xae_t12_walk_list(tail(cl), xae_t12_narrow_env(test, true, env), noms, smap, fsigs);
                } else {
                    true;
                }
                xae_t12_walk_cond(tail(cls), ef, noms, smap, fsigs)
            } else {
                xae_t12_walk(test, env, noms, smap, fsigs);
                if al_truthy(&(has_b)) {
                    xae_t12_walk_list(tail(cl), xae_t12_narrow_env(test, true, env), noms, smap, fsigs);
                } else {
                    true;
                }
                if al_truthy(&(more)) {
                    xae_t12_walk_cond(tail(cls), xae_t12_narrow_env(test, None, env), noms, smap, fsigs)
                } else {
                    true
                }
            }
        }
    }
}

/// Audits one `case`: its scrutinee, the arm keys when the scrutinee has a closed singleton-union type, and
/// every arm body.
pub fn xae_t12_walk_case(args: Val, env: Val, noms: Val, smap: Val, fsigs: Val) -> Val {
    if (!pairp(args)) {
        true
    } else {
        let ty = xae_t12_expr_ty(head(args), env, fsigs, smap, noms);
        xae_t12_walk(head(args), env, noms, smap, fsigs);
        if (pairp(ty) && al_eq(head(ty), sym("syms"))) {
            xae_t12_chk_case_arms(tail(ty), tail(args), None);
        } else if (pairp(ty) && al_eq(head(ty), sym("syms-inf"))) {
            xae_t12_chk_case_arms(tail(ty), tail(args), true);
        } else {
            true;
        }
        xae_t12_walk_cl_bodies(tail(args), env, noms, smap, fsigs, None)
    }
}

/// Statically rejects `(vec-set s i v)` / `(put s i v)` on a value whose static type is a declared struct or
/// ADT (a closed union with such a member included): structs are vectors at run time, so the write would reach
/// a field slot past its declared type and its invariant.  The seal is unconditional, matching the compiler,
/// `alien-verify` and `alien-lean`.
pub fn xae_t12_walk_store(op: Val, args: Val, env: Val, noms: Val, smap: Val, fsigs: Val) -> Val {
    let ty = (if pairp(args) { xae_t12_env_ty(head(args), env) } else { None });
    if (pairp(ty) && al_eq(head(ty), sym("nom"))) {
        xae_raise(concat("Type error: ", concat(op, concat(" on a value of struct or ADT type ", concat(tail(ty), " is not allowed (it would bypass that type's declared field invariants)")))));
    } else {
        true;
    }
    xae_t12_walk_list(args, env, noms, smap, fsigs)
}

/// True when `e` is an unshadowed `and` (for `pol = t`) or `or` (for `pol = nil`) short-circuit form.
// local
fn xae_t12_sc_match_p(e: Val, pol: bool, env: Val) -> bool {
    if pairp(e) {
        if symbolp(head(e)) {
            if (!head(e).is_none()) {
                {
                    let hn = string_downcase(head(e).to_string());
                    ((hn == (if al_truthy(&(pol)) { "and" } else { "or" })) && (!env.contains_key(hn)))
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

/// Audits `e` and computes its `pol`-narrowed scope in one O(N) pass without re-traversing nested `and`/`or`.
// local
fn xae_t12_walk_narrow(e: Val, pol: bool, env: Val, noms: Val, smap: Val, fsigs: Val) -> Val {
    if al_truthy(&(xae_t12_sc_match_p(e, pol, env))) {
        xae_t12_walk_sc_env(tail(e), pol, env, noms, smap, fsigs, true)
    } else {
        xae_t12_walk(e, env, noms, smap, fsigs);
        xae_t12_narrow_env(e, pol, env)
    }
}

/// Walks short-circuit `and`/`or` operands once, computing the final narrowed scope only when `need-env` is true.
// local
fn xae_t12_walk_sc_env(args: Val, pol: bool, env: Val, noms: Val, smap: Val, fsigs: Val, need_env: bool) -> Val {
    if (!pairp(args)) {
        env
    } else if (!pairp(tail(args))) {
        if al_truthy(&(need_env)) {
            xae_t12_walk_narrow(head(args), pol, env, noms, smap, fsigs)
        } else {
            xae_t12_walk(head(args), env, noms, smap, fsigs);
            env
        }
    } else {
        xae_t12_walk_sc_env(tail(args), pol, xae_t12_walk_narrow(head(args), pol, env, noms, smap, fsigs), noms, smap, fsigs, need_env)
    }
}

/// Audits short-circuit `and` / `or` operands sequentially, propagating truthy or falsy narrowings forward.
pub fn xae_t12_walk_sc(args: Val, pol: bool, env: Val, noms: Val, smap: Val, fsigs: Val) -> Val {
    xae_t12_walk_sc_env(args, pol, env, noms, smap, fsigs, None);
    true
}

/// Walks one expression for the Wave-T12 static audits, threading the scope of names whose static type is a
/// closed singleton union or a declared struct/ADT.
pub fn xae_t12_walk(e: Val, env: Val, noms: Val, smap: Val, fsigs: Val) -> Val {
    if (!pairp(e)) {
        true
    } else if (!(symbolp(head(e)) && (!head(e).is_none()))) {
        xae_t12_walk_list(e, env, noms, smap, fsigs)
    } else {
        let hn = string_downcase(head(e).to_string());
        let args = tail(e);
        if ((hn == "quote") || (hn == "__xa_vec_lit") || (hn == "quasiquote")) {
            true
        } else if (hn == "pack-dyn") {
            if (pairp(args) && pairp(tail(args))) {
                xae_t12_walk(head(tail(args)), env, noms, smap, fsigs)
            } else {
                true
            }
        } else if ((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) {
            xae_t12_walk_def(args, env, noms, smap, fsigs)
        } else if (hn == "lambda") {
            xae_t12_walk_lambda(args, env, noms, smap, fsigs)
        } else if ((hn == "let") || (hn == "let*") || (hn == "par-let")) {
            xae_t12_walk_let(hn, args, env, noms, smap, fsigs)
        } else if ((hn == "bind") || (hn == "mv-let")) {
            xae_t12_walk_bind(args, env, noms, smap, fsigs)
        } else if (hn == "if") {
            xae_t12_walk_if(args, env, noms, smap, fsigs)
        } else if (hn == "cond") {
            xae_t12_walk_cond(args, env, noms, smap, fsigs)
        } else if ((hn == "and") && (!env.contains_key("and"))) {
            xae_t12_walk_sc(args, true, env, noms, smap, fsigs)
        } else if ((hn == "or") && (!env.contains_key("or"))) {
            xae_t12_walk_sc(args, None, env, noms, smap, fsigs)
        } else if (hn == "case") {
            xae_t12_walk_case(args, env, noms, smap, fsigs)
        } else if (hn == "vec-set") {
            xae_t12_walk_store("vec-set", args, env, noms, smap, fsigs)
        } else if (hn == "put") {
            xae_t12_walk_store("put", args, env, noms, smap, fsigs)
        } else if (hn == "match") {
            if pairp(args) {
                xae_t12_walk(head(args), env, noms, smap, fsigs);
            } else {
                true;
            }
            xae_t12_walk_cl_bodies(tail(args), env, noms, smap, fsigs, true)
        } else if (hn == "recv-match") {
            xae_t12_walk_cl_bodies(args, env, noms, smap, fsigs, true)
        } else if ((hn == "struct") ||
            (hn == "defstruct") ||
            (hn == "data") ||
            (hn == "type") ||
            (hn == "trait") ||
            (hn == "export") ||
            (hn == "import") ||
            (hn == "defmacro")) {
            true
        } else {
            xae_t12_walk_list(args, env, noms, smap, fsigs)
        }
    }
}

/// Collects the lowercase names of every declared struct and ADT: the Wave-T12 struct-write seal is
/// unconditional, so a `vec-set` into any value whose static type is a declared `struct` or `data` type is
/// rejected here exactly as the compiler, `alien-verify` and `alien-lean` reject it, whether or not the
/// declaration carries a refinement field invariant.
pub fn xae_t12_collect_noms(forms: Val, acc: Val, smap: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        if (!(pairp(f) && symbolp(head(f)) && (!head(f).is_none()))) {
            xae_t12_collect_noms(tail(forms), acc, smap)
        } else {
            let hn = string_downcase(head(f).to_string());
            if (((hn == "progn") || (hn == "module")) && al_truthy(&(xae_case_proper_p(f)))) {
                xae_t12_collect_noms(tail(forms), xae_t12_collect_noms(tail(f), acc, smap), smap)
            } else if ((hn == "__xa_mod_top") && (xae_proper_list_len_loop(f, 0) >= 3)) {
                xae_t12_collect_noms(tail(forms), xae_t12_collect_noms(vec![nth(2, f)], acc, smap), smap)
            } else if (((hn == "struct") || (hn == "defstruct") || (hn == "data")) && pairp(tail(f))) {
                xae_t12_collect_noms(tail(forms), xae_t12_add_nom(head(tail(f)), acc), smap)
            } else {
                xae_t12_collect_noms(tail(forms), acc, smap)
            }
        }
    }
}

/// Records one declaration header's lowercase type name, accepting both plain and generic `(Name T ...)` headers.
pub fn xae_t12_add_nom(hdr: Val, acc: Val) -> Val {
    if (symbolp(hdr) && (!hdr.is_none())) {
        map_put(acc, string_downcase(hdr.to_string()), true)
    } else if (pairp(hdr) && symbolp(head(hdr)) && (!head(hdr).is_none())) {
        map_put(acc, string_downcase(head(hdr).to_string()), true)
    } else {
        acc
    }
}

/// Node budget of the free-variable scan of an alias predicate; a predicate past the budget is accepted, so
/// the check never turns a pathological but legal predicate into an evaluation error.  Mirrors
/// `xa-ref-fv-lim` in `src/xa_comp_refine.aln`.
pub fn xae_t12_fv_lim() -> Val {
    2048
}

/// Binding and clause special forms the free-variable scan models exactly: their binders extend the scope and only
/// their expression positions are scanned (a `case` key and a `match` pattern are data). Mirrors the compiler's
/// `xa-ref-fv-binder-head-p` in `src/xa_comp_refine.aln`.
pub fn xae_t12_fv_binder_head_p(s: String) -> bool {
    (
        (s == "let") ||
        (
            (s == "let*") ||
            (
                (s == "lambda") ||
                (
                    (s == "par-let") ||
                    (
                        (s == "bind") ||
                        (
                            (s == "mv-let") ||
                            (
                                (s == "if-some") ||
                                (
                                    (s == "when-some") ||
                                    (
                                        (s == "if-match") ||
                                        (
                                            (s == "when-match") ||
                                            ((s == "case") || ((s == "match") || ((s == "recv-match") || (s == "cond"))))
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

/// Heads whose sub-expression the scan skips: `quote` and a vector literal, whose data are not expressions (a `quasiquote`
/// template is data too, but its holes are code: `xae-t12-qq-code`). Every other form has all of its arguments scanned,
/// so an unmodelled binder fails closed instead of waving the whole predicate through (a `case` or `match` anywhere in
/// it used to let `(case p ((0) t) (t (= p y)))` read the use site's `y`).
pub fn xae_t12_fv_opaque_head_p(s: String) -> bool {
    ((s == "quote") || (s == "__xa_vec_lit"))
}

/// True for a well-formed `(quasiquote T)` form. Mirrors the compiler's `xa-ref-qq-form-p`.
pub fn xae_t12_qq_form_p(e: Val) -> bool {
    (
        pairp(e) &&
        (
            symbolp(head(e)) &&
            (
                (!head(e).is_none()) &&
                (
                    (string_downcase(head(e).to_string()) == "quasiquote") &&
                    (pairp(tail(e)) && tail(tail(e)).is_none())
                )
            )
        )
    )
}

/// The code of a `(quasiquote T)` form: the operands of its depth-0 `,` / `,@` holes, or nil for a malformed form. Every
/// other part of `T` is data, never a reference, a call or a `lambda`. Mirrors the compiler's `xa-ref-qq-code`.
pub fn xae_t12_qq_code(e: Val) -> Val {
    if al_truthy(&(xae_t12_qq_form_p(e))) {
        xae_t12_qq_holes(vec![cons(head(tail(e)), 0)], None)
    } else {
        None
    }
}

/// Collects the operands of the depth-0 holes of the templates on a `(template . depth)` worklist with the nesting depth
/// `xae-eval-qq` tracks: a nested backquote deepens a template, a hole at a positive depth only shallows it, and each
/// element of a vector literal is a template of its own, whether the reader gave it as a vector (`` `#(a ,y) ``, how
/// alien-eval reads `#(...)`) or as an `__xa_vec_lit` list. Mirrors the compiler's `xa-chk-push-qq-unq-raw`: dropping a
/// vector's holes let a free `y`, a captured `even-p` and a self-naming alias through every static check.
pub fn xae_t12_qq_holes(stk: Val, acc: Val) -> Val {
    if (!pairp(stk)) {
        acc
    } else {
        let e = head(head(stk));
        let d = tail(head(stk));
        let rem = tail(stk);
        let hs = if (pairp(e) && symbolp(head(e)) && (!head(e).is_none())) {
            string_downcase(head(e).to_string())
        } else {
            ""
        };
        let one = (pairp(e) && (pairp(tail(e)) && tail(tail(e)).is_none()));
        if vecp(e) {
            xae_t12_qq_holes(xae_t12_qq_push_vec(e, al_wrap((e.len() - 1)), d, rem), acc)
        } else if (!pairp(e)) {
            xae_t12_qq_holes(rem, acc)
        } else if (hs == "__xa_vec_lit") {
            xae_t12_qq_holes(xae_t12_qq_push_elems(tail(e), d, rem), acc)
        } else if (al_truthy(&(one)) && ((hs == "unquote") || (hs == "unquote-splicing"))) {
            if (d == 0) {
                xae_t12_qq_holes(rem, cons(head(tail(e)), acc))
            } else {
                xae_t12_qq_holes(cons(cons(head(tail(e)), al_wrap((d - 1))), rem), acc)
            }
        } else if (al_truthy(&(one)) && (hs == "quasiquote")) {
            xae_t12_qq_holes(cons(cons(head(tail(e)), al_wrap((d + 1))), rem), acc)
        } else {
            xae_t12_qq_holes(cons(cons(head(e), d), cons(cons(tail(e), d), rem)), acc)
        }
    }
}

/// Pushes every element of a vector template, from index `i` down, onto a `(template . depth)` worklist.
pub fn xae_t12_qq_push_vec(v: Val, i: i64, d: i64, stk: Val) -> Val {
    if (i < 0) {
        stk
    } else {
        xae_t12_qq_push_vec(v, al_wrap((i - 1)), d, cons(cons(al_at(v, i), d), stk))
    }
}

/// Pushes every element of a vector literal's element list onto a `(template . depth)` worklist, a dotted tail as one
/// more element.
pub fn xae_t12_qq_push_elems(xs: Val, d: i64, stk: Val) -> Val {
    if pairp(xs) {
        xae_t12_qq_push_elems(tail(xs), d, cons(cons(head(xs), d), stk))
    } else if xs.is_none() {
        stk
    } else {
        cons(cons(xs, d), stk)
    }
}

/// Core special forms, which no local binding shadows: `(let ((or f)) (or a b))` still means the special form. Mirrors
/// the compiler's `xa-chk-shape-special-p`.
pub fn xae_t12_special_p(s: String) -> bool {
    (
        (s == "if") ||
        (
            (s == "let") ||
            (
                (s == "par-let") ||
                (
                    (s == "let*") ||
                    (
                        (s == "quote") ||
                        (
                            (s == "setq") ||
                            (
                                (s == "while") ||
                                (
                                    (s == "lambda") ||
                                    (
                                        (s == "bind") ||
                                        (
                                            (s == "mv-let") ||
                                            (
                                                (s == "case") ||
                                                (
                                                    (s == "cond") ||
                                                    (
                                                        (s == "defvar") ||
                                                        (
                                                            (s == "match") ||
                                                            (
                                                                (s == "recv-match") ||
                                                                (
                                                                    (s == "def") ||
                                                                    (
                                                                        (s == "defun") ||
                                                                        (
                                                                            (s == "def-") ||
                                                                            (
                                                                                (s == "defun-local") ||
                                                                                (
                                                                                    (s == "return-val") ||
                                                                                    (
                                                                                        (s == "progn") ||
                                                                                        (
                                                                                            (s == "and") ||
                                                                                            (
                                                                                                (s == "or") ||
                                                                                                (
                                                                                                    (s == "with-arena") ||
                                                                                                    (
                                                                                                        (s == "catch-return") ||
                                                                                                        (
                                                                                                            (s == "values") ||
                                                                                                            (
                                                                                                                (s == "future") ||
                                                                                                                ((s == "->>") || ((s == "quasiquote") || ((s == "unquote") || (s == "unquote-splicing"))))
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

/// Names that are values in their own right rather than references: `t`, `nil`, `_`, a keyword, an effect token.
pub fn xae_t12_fv_literal_sym_p(x: Val) -> bool {
    if x.is_none() {
        true
    } else {
        if al_eq(x, true) {
            true
        } else {
            {
                let s = string_downcase(x.to_string());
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
pub fn xae_t12_fv_bnd_name(b: Val) -> Val {
    if symbolp(b) {
        b
    } else if (!pairp(b)) {
        None
    } else if symbolp(head(b)) {
        head(b)
    } else if (pairp(head(b)) && symbolp(head(head(b)))) {
        head(head(b))
    } else {
        None
    }
}

/// Adds every name a binding or parameter list introduces to the scope map.
pub fn xae_t12_fv_add_names(bs: Val, sc: Val) -> Val {
    if (!pairp(bs)) {
        sc
    } else {
        let nm = xae_t12_fv_bnd_name(head(bs));
        xae_t12_fv_add_names(tail(bs), if (symbolp(nm) && (!nm.is_none())) {
            map_put(sc, string_downcase(nm.to_string()), true)
        } else {
            sc
        })
    }
}

/// Pushes every initializer expression of a `let` binding list onto the scan worklist under scope `sc`.
pub fn xae_t12_fv_push_inits(bs: Val, sc: Val, stk: Val) -> Val {
    if (!pairp(bs)) {
        stk
    } else {
        let b = head(bs);
        xae_t12_fv_push_inits(tail(bs), sc, (if (pairp(b) && pairp(tail(b))) { cons(cons(nth(1, b), sc), stk) } else { stk }))
    }
}

/// Pushes every form of a body list onto the scan worklist under scope `sc`.
pub fn xae_t12_fv_push_body(es: Val, sc: Val, stk: Val) -> Val {
    if (!pairp(es)) {
        stk
    } else {
        xae_t12_fv_push_body(tail(es), sc, cons(cons(head(es), sc), stk))
    }
}

/// Pushes every initializer of a `let*` binding list under the scope in effect AT that binding: the names earlier
/// bindings introduce and no later one, so `(let* ((a y) (y 1)) (= p a))` cannot back-shadow the free `y`.
pub fn xae_t12_fv_push_inits_seq(bs: Val, sc: Val, stk: Val) -> Val {
    if (!pairp(bs)) {
        stk
    } else {
        let b = head(bs);
        let nm = xae_t12_fv_bnd_name(b);
        let nstk = (if (pairp(b) && pairp(tail(b))) { cons(cons(nth(1, b), sc), stk) } else { stk });
        xae_t12_fv_push_inits_seq(tail(bs), if (symbolp(nm) && (!nm.is_none())) {
            map_put(sc, string_downcase(nm.to_string()), true)
        } else {
            sc
        }, nstk)
    }
}

/// True when a bare pattern symbol binds a variable: not `_`, `t` or `nil`, no qualified constructor name and no ADT
/// variant (registered, or declared in the program under `__t12var:`). Mirrors the compiler's `xa-ref-pat-var-p`.
pub fn xae_t12_fv_pat_var_p(x: Val, smap: Val) -> bool {
    if symbolp(x) {
        if (!x.is_none()) {
            if (!(al_eq(x, true))) {
                {
                    let s = string_downcase(x.to_string());
                    (
                        (!(s == "_")) &&
                        (
                            (!(s == "t")) &&
                            (
                                (!(s == "nil")) &&
                                (
                                    ((s.len() == 0) || (!(al_at(s, 0) == 58))) &&
                                    (
                                        (string_find(s, "/", 0) < 0) &&
                                        (
                                            (xae_dvar_lookup(x, smap)).is_none() &&
                                            (smap.get(string_to_symbol(concat("__t12var:", s)))).is_none()
                                        )
                                    )
                                )
                            )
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

/// Marks every ADT variant a program's `data` declarations introduce under `__t12var:<name>`, so the static scans
/// tell a nullary constructor pattern from a pattern variable before any `data` form is evaluated.
pub fn xae_t12_collect_vars(forms: Val, smap: Val) -> Val {
    if (!pairp(forms)) {
        smap
    } else {
        let f = head(forms);
        xae_t12_collect_vars(tail(forms), if (pairp(f) && symbolp(head(f)) && (!head(f).is_none()) && al_truthy(&(xae_case_proper_p(f)))) {
            {
                let hn = string_downcase(head(f).to_string());
                if ((hn == "progn") || (hn == "module")) {
                    xae_t12_collect_vars(tail(f), smap)
                } else if ((hn == "__xa_mod_top") && (xae_proper_list_len_loop(f, 0) >= 3)) {
                    xae_t12_collect_vars(vec![nth(2, f)], smap)
                } else if ((hn == "data") && pairp(tail(f))) {
                    xae_t12_put_vars(tail(tail(f)), smap)
                } else {
                    smap
                }
            }
        } else {
            smap
        })
    }
}

/// Records each variant name of one `data` declaration, bare (`Non`) or with fields (`(Som v)`).
pub fn xae_t12_put_vars(vs: Val, smap: Val) -> Val {
    if (!pairp(vs)) {
        smap
    } else if (symbolp(head(vs)) && (!head(vs).is_none())) {
        xae_t12_put_vars(tail(vs), map_put(smap, string_to_symbol(concat("__t12var:", string_downcase(head(vs).to_string()))), true))
    } else if (pairp(head(vs)) && symbolp(head(head(vs))) && (!head(head(vs)).is_none())) {
        xae_t12_put_vars(tail(vs), map_put(smap, string_to_symbol(concat("__t12var:", string_downcase(head(head(vs)).to_string()))), true))
    } else {
        xae_t12_put_vars(tail(vs), smap)
    }
}

/// Adds the variables a `match` pattern binds to the scope map, handling `record` puns/sub-patterns and `(: pat T)`
/// type patterns without treating keys, default expressions, or types as binders.
pub fn xae_t12_fv_pat_names(stk: Val, smap: Val, sc: Val) -> Val {
    if (!pairp(stk)) {
        sc
    } else if pairp(head(stk)) {
        let p = head(stk);
        let hs = if (symbolp(head(p)) && (!head(p).is_none())) {
            string_downcase(head(p).to_string())
        } else {
            ""
        };
        if ((hs == "") || (hs == "quote") || (hs == "__xa_vec_lit")) {
            xae_t12_fv_pat_names(tail(stk), smap, sc)
        } else if (hs == "record") {
            xae_t12_fv_pat_names(xae_t12e_pat_rec_items(tail(p), tail(stk)), smap, sc)
        } else if ((hs == ":") && al_truthy(&(xae_case_proper_p(p))) && (xae_proper_list_len_loop(p, 0) == 3)) {
            xae_t12_fv_pat_names(cons(nth(1, p), tail(stk)), smap, sc)
        } else {
            xae_t12_fv_pat_names(xae_t12_push_elems(tail(p), tail(stk)), smap, sc)
        }
    } else if al_truthy(&(xae_t12_fv_pat_var_p(head(stk), smap))) {
        xae_t12_fv_pat_names(tail(stk), smap, map_put(sc, string_downcase(head(stk).to_string()), true))
    } else {
        xae_t12_fv_pat_names(tail(stk), smap, sc)
    }
}

/// True for a `cond` / `case` catch-all clause head (`t` or `else`).
pub fn xae_t12_fv_def_head_p(hd: Val) -> bool {
    if symbolp(hd) {
        if (!hd.is_none()) {
            {
                let s = string_downcase(hd.to_string());
                ((s == "t") || (s == "else"))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True for the `(:after ms)` head of a `recv-match` timeout clause, which binds nothing.
pub fn xae_t12_recv_after_p(c0: Val) -> bool {
    (
        pairp(c0) &&
        (
            symbolp(head(c0)) &&
            ((!head(c0).is_none()) && (string_downcase(head(c0).to_string()) == ":after"))
        )
    )
}

/// Scope a `match` / `recv-match` clause guard and body see: the clause pattern's variables, none for a bare `else`.
pub fn xae_t12_clause_binds(pat: Val, smap: Val, sc: Val) -> Val {
    if (symbolp(pat) && (!pat.is_none()) && (string_downcase(pat.to_string()) == "else")) {
        sc
    } else {
        xae_t12_fv_pat_names(vec![pat], smap, sc)
    }
}

/// Pushes the expression positions of `cond` (mode 0: test and body), `case` (1: body only, the keys are datums) and
/// `match` / `recv-match` (2: guard and body under the clause pattern's variables, an `(:after ms)` clause unscoped).
pub fn xae_t12_fv_push_clauses(cls: Val, sc: Val, mode: i64, smap: Val, stk: Val) -> Val {
    if (!pairp(cls)) {
        stk
    } else if (!pairp(head(cls))) {
        xae_t12_fv_push_clauses(tail(cls), sc, mode, smap, cons(cons(head(cls), sc), stk))
    } else if (mode == 0) {
        xae_t12_fv_push_clauses(tail(cls), sc, mode, smap, xae_t12_fv_push_body((if al_truthy(&(xae_t12_fv_def_head_p(head(head(cls))))) { tail(head(cls)) } else { head(cls) }), sc, stk))
    } else if (mode == 1) {
        xae_t12_fv_push_clauses(tail(cls), sc, mode, smap, xae_t12_fv_push_body(tail(head(cls)), sc, stk))
    } else if al_truthy(&(xae_t12_recv_after_p(head(head(cls))))) {
        xae_t12_fv_push_clauses(tail(cls), sc, mode, smap, xae_t12_fv_push_body(tail(head(head(cls))), sc, xae_t12_fv_push_body(tail(head(cls)), sc, stk)))
    } else {
        xae_t12_fv_push_clauses(tail(cls), sc, mode, smap, xae_t12e_fv_push_pat_code(
            head(head(cls)),
            sc,
            smap,
            xae_t12_fv_push_body(tail(head(cls)), xae_t12_clause_binds(head(head(cls)), smap, sc), stk)
        ))
    }
}

/// Pushes the predicates of a refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper as the
/// checks read it (`xae-t12-preds-for`), under the scope extended with its binder, and those of every field spec of an
/// inline record (`xae-t12-rec-leaves`) or element and key spec of a container (`xae-t12-ctr-elems`) under the same
/// scope, where the record or element check runs. Mirrors `xa-ref-fv-push-spec`.
pub fn xae_t12_fv_push_spec(texpr: Val, sc: Val, smap: Val, stk: Val) -> Val {
    let u = xae_t12_unwrap_opt(texpr);
    if al_truthy(&(xae_t12_refine_p(u, smap, HashMap::new()))) {
        xae_t12_fv_push_body(tail(tail(u)), map_put(sc, string_downcase(head(tail(u)).to_string()), true), stk)
    } else if al_truthy(&(xae_t15_record_form_p(u))) {
        xae_t12_fv_push_leaves(xae_t12_rec_leaves(vec![u], None), sc, smap, stk)
    } else if pairp(xae_t12_ctr_elems(u, smap)) {
        xae_t12_fv_push_leaves(xae_t12_ctr_elems(u, smap), sc, smap, stk)
    } else {
        stk
    }
}

/// The key and element types of a container annotation whose elements a Wave-T18D refinement may check: `(list E)`,
/// `(vec E)`, `(vec E N)`, `(pvec E)`, `(map K V)` and the unique `(!vec E)`, `(!vec E N)`, `(!map K V)`, unless the
/// unit declares a type of that head; nil for any other type. Mirrors the compiler's `xa-ref-ctr-elems`.
pub fn xae_t12_ctr_elems(u: Val, smap: Val) -> Val {
    if (!(pairp(u) && al_truthy(&(xae_case_proper_p(u))) && symbolp(head(u)) && (!head(u).is_none()))) {
        None
    } else {
        let h = string_downcase(head(u).to_string());
        let n = xae_proper_list_len_loop(u, 0);
        if (!((xae_lookup_tdecl_arity(h, smap)).is_none())) {
            None
        } else if ((n == 2) &&
            ((h == "list") || (h == "vec") || (h == "vector") || (h == "pvec") || (h == "!vec"))) {
            vec![head(tail(u))]
        } else if ((n == 3) &&
            ((h == "vec") || (h == "vector") || (h == "!vec")) &&
            al_truthy(&(xae_t12_len_idx_p(nth(2, u))))) {
            vec![head(tail(u))]
        } else if ((n == 3) && ((h == "map") || (h == "!map"))) {
            vec![head(tail(u)), nth(2, u)]
        } else {
            None
        }
    }
}

/// `xae-t12-ctr-elems` of a non-unique container, whose element and key types the compiler refines (Wave-T18D); a
/// unique `(!vec E)` / `(!map K V)` carries no element refinement.
pub fn xae_t12_ctr_ref_elems(u: Val, smap: Val) -> Val {
    if (pairp(u) &&
        symbolp(head(u)) &&
        (!head(u).is_none()) &&
        al_truthy(&(string_eq_at(head(u).to_string(), 0, "!")))) {
        None
    } else {
        xae_t12_ctr_elems(u, smap)
    }
}

/// True for the length index of a length-indexed `(vec E N)`: an integer literal or a symbol (a header length
/// variable), as the compiler's `xa-ref-len-idx-p` reads it.
pub fn xae_t12_len_idx_p(x: Val) -> bool {
    al_or(
        integerp(x),
        || if (symbolp(x) && (!x.is_none())) {
            true
        } else {
            if pairp(x) {
                if al_truthy(&(xae_case_proper_p(x))) {
                    (
                        symbolp(head(x)) &&
                        (
                            (!head(x).is_none()) &&
                            ((head(x).to_string() == "+") || ((head(x).to_string() == "-") || (head(x).to_string() == "*")))
                        )
                    )
                } else {
                    None
                }
            } else {
                None
            }
        }
    )
}

/// `xae-t12-fv-push-spec` over the field types of a record (`xae-t12-rec-leaves`), none of them a record.
pub fn xae_t12_fv_push_leaves(ts: Val, sc: Val, smap: Val, stk: Val) -> Val {
    if (!pairp(ts)) {
        stk
    } else {
        xae_t12_fv_push_leaves(tail(ts), sc, smap, xae_t12_fv_push_spec(head(ts), sc, smap, stk))
    }
}

/// Field types of the inline records on a worklist, each read through its nullable `(? ...)` wrappers: every `(:k T)` /
/// `(:k :opt T)` field type that is no record itself, a nested record contributing its own fields instead; an `&open`
/// row holds no type. Mirrors the compiler's `xa-ref-rec-leaves`.
pub fn xae_t12_rec_leaves(stk: Val, acc: Val) -> Val {
    if (!pairp(stk)) {
        acc
    } else {
        let u = xae_t12_unwrap_opt(head(stk));
        if al_truthy(&(xae_t15_record_form_p(u))) {
            xae_t12_rec_leaves(xae_t12_rec_types(tail(u), tail(stk)), acc)
        } else {
            xae_t12_rec_leaves(tail(stk), cons(u, acc))
        }
    }
}

/// Pushes the type of every `(:k T)` / `(:k :opt T)` item of a record's items onto `stk`.
pub fn xae_t12_rec_types(items: Val, stk: Val) -> Val {
    if (!pairp(items)) {
        stk
    } else if (pairp(head(items)) &&
        al_truthy(&(xae_case_proper_p(head(items)))) &&
        (xae_proper_list_len_loop(head(items), 0) >= 2)) {
        xae_t12_rec_types(tail(items), cons(head(reverse(head(items))), stk))
    } else {
        xae_t12_rec_types(tail(items), stk)
    }
}

/// The type inside every nullable `(? ...)` wrapper of a type annotation.
pub fn xae_t12_unwrap_opt(texpr: Val) -> Val {
    if al_truthy(&(xae_t12_opt_type_p(texpr))) {
        xae_t12_unwrap_opt(head(tail(texpr)))
    } else {
        texpr
    }
}

/// The types directly inside a type the refinement checks read through, its `(? ...)` wrappers already peeled: the
/// field types of an inline record (`xae-t12-rec-leaves`) or the key and element types of a container
/// (`xae-t12-ctr-elems`); nil for any other type. Mirrors the compiler's `xa-ref-type-kids`.
pub fn xae_t12_type_kids(u: Val, smap: Val) -> Val {
    if al_truthy(&(xae_t15_record_form_p(u))) {
        xae_t12_rec_leaves(vec![u], None)
    } else {
        xae_t12_ctr_elems(u, smap)
    }
}

/// The leaf types of a worklist of types read through `(? ...)` wrappers, inline record field types and container key
/// and element types (`xae-t12-type-kids`): the positions whose refinement specs a record or element check runs.
/// Mirrors the compiler's `xa-ref-spec-leaves`.
pub fn xae_t12_spec_leaves(stk: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(stk)) {
        acc
    } else {
        let u = xae_t12_unwrap_opt(head(stk));
        let ks = xae_t12_type_kids(u, smap);
        if pairp(ks) {
            xae_t12_spec_leaves(append(ks, tail(stk)), smap, acc)
        } else {
            xae_t12_spec_leaves(tail(stk), smap, cons(u, acc))
        }
    }
}

/// True for an alias target the compiler's container alias table holds besides a plain name: a container form
/// (`xae-t12-ctr-elems`) or a nullable `(? T)` (`xa-ref-talias-target-p`).
pub fn xae_t12_ctr_form_p(tg: Val, smap: Val) -> bool {
    (if pairp(xae_t12_ctr_elems(tg, smap)) { true } else { xae_t12_opt_type_p(tg) })
}

/// True for a typed `let` binding `((name T) init)`.
pub fn xae_t12_typed_bnd_p(b: Val) -> bool {
    if pairp(b) {
        if pairp(tail(b)) {
            (if tail(tail(b)).is_none() { xae_t12_typed_var_p(head(b)) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Pushes the inline spec predicates of each typed binding of a `let` / `par-let` (`seq` nil) or `let*` (`seq` t)
/// binding list under the scope its check sees (`xae-eval-let-bnds-d`, `xae-eval-letstar-bnds-d`): the outer scope and
/// the binder itself, plus every earlier binder of a `let*`. Mirrors `xa-ref-fv-push-bnd-specs`.
pub fn xae_t12_fv_push_bnd_specs(bs: Val, sc: Val, seq: bool, smap: Val, stk: Val) -> Val {
    if (!pairp(bs)) {
        stk
    } else {
        let bsc = xae_t12_fv_add_names(vec![head(bs)], sc);
        xae_t12_fv_push_bnd_specs(tail(bs), (if al_truthy(&(seq)) { bsc } else { sc }), seq, smap, if al_truthy(&(xae_t12_typed_bnd_p(head(bs)))) {
            xae_t12_fv_push_spec(head(tail(head(head(bs)))), bsc, smap, stk)
        } else {
            stk
        })
    }
}

/// Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `sc`, which binds
/// every variable. Mirrors `xa-ref-fv-push-var-specs`.
pub fn xae_t12_fv_push_var_specs(vs: Val, sc: Val, smap: Val, stk: Val) -> Val {
    if (!pairp(vs)) {
        stk
    } else if al_truthy(&(xae_t12_typed_var_p(head(vs)))) {
        xae_t12_fv_push_var_specs(tail(vs), sc, smap, xae_t12_fv_push_spec(head(tail(head(vs))), sc, smap, stk))
    } else {
        xae_t12_fv_push_var_specs(tail(vs), sc, smap, stk)
    }
}

/// Pushes the inline refinements of a `lambda`'s parameters (the `(x T pred)` slot and an inline spec's predicates)
/// and of its `->` return under its parameter scope: an inline spec's predicates, and the predicate of a two-element
/// `(Alias pred)` return over a 0-arity declared type under the scope plus `result`, which the compiled always-on guard
/// binds. Mirrors the compiler's `xa-ref-fv-push-lam-refs` and `xa-ref-fv-push-lam-ret`.
pub fn xae_t12_fv_push_lam_refs(ps: Val, rest: Val, sc: Val, smap: Val, stk: Val) -> Val {
    let rr = if (pairp(rest) &&
            symbolp(head(rest)) &&
            (!head(rest).is_none()) &&
            (string_downcase(head(rest).to_string()) == "->") &&
            pairp(tail(rest))) {
        head(tail(rest))
    } else {
        None
    };
    let s1 = (if rr.is_none() { stk } else { (if (pairp(rr) &&
        al_truthy(&(xae_case_proper_p(rr))) &&
        (xae_proper_list_len_loop(rr, 0) == 2) &&
        (pairp(head(rr)) ||
            (symbolp(head(rr)) &&
                (!head(rr).is_none()) &&
                al_truthy(&({
                    let ar = xae_lookup_tdecl_arity(string_downcase(head(rr).to_string()), smap);
                    ((!ar.is_none()) && (ar == 0))
                })))) &&
        al_truthy(&(xae_t12_ret_pred_form_p(head(tail(rr)), smap, HashMap::new())))) { xae_t12_fv_push_spec(head(rr), sc, smap, cons(cons(head(tail(rr)), map_put(sc, "result", true)), stk)) } else { xae_t12_fv_push_spec(rr, sc, smap, stk) }) });
    xae_t12_fv_push_param_refs(ps, sc, smap, s1)
}

/// Pushes the inline refinements of every `lambda` parameter entry.
pub fn xae_t12_fv_push_param_refs(ps: Val, sc: Val, smap: Val, stk: Val) -> Val {
    if (!pairp(ps)) {
        stk
    } else if (pairp(head(ps)) && pairp(tail(head(ps)))) {
        let p = head(ps);
        let s1 = xae_t12_fv_push_spec(head(tail(p)), sc, smap, stk);
        xae_t12_fv_push_param_refs(tail(ps), sc, smap, (if pairp(tail(tail(p))) { cons(cons(nth(2, p), sc), s1) } else { s1 }))
    } else {
        xae_t12_fv_push_param_refs(tail(ps), sc, smap, stk)
    }
}

/// Pushes the expression positions of one modelled binding or clause form under the scopes its binders open, the
/// inline spec of a typed `let` / `let*` / `par-let` binder or `bind` / `mv-let` variable included: alien-eval checks
/// each where its binder is bound, so a free `y` in `(let (((a (i64 q (= q y))) p)) a)` read the use site's `y`.
pub fn xae_t12_fv_push_binder(e: Val, sc: Val, smap: Val, rem: Val) -> Val {
    let hs = string_downcase(head(e).to_string());
    let bs = (if pairp(tail(e)) { head(tail(e)) } else { None });
    let nsc = xae_t12_fv_add_names(bs, sc);
    if (hs == "lambda") {
        xae_t12_fv_push_lam_refs(bs, tail(tail(e)), nsc, smap, xae_t12_fv_push_body(xae_t12_fv_lam_body(e), nsc, rem))
    } else if ((hs == "let") || (hs == "par-let")) {
        xae_t12_fv_push_bnd_specs(bs, sc, None, smap, xae_t12_fv_push_inits(bs, sc, xae_t12_fv_push_body(tail(tail(e)), nsc, rem)))
    } else if (hs == "let*") {
        xae_t12_fv_push_bnd_specs(bs, sc, true, smap, xae_t12_fv_push_inits_seq(bs, sc, xae_t12_fv_push_body(tail(tail(e)), nsc, rem)))
    } else if ((hs == "if-some") || (hs == "when-some")) {
        let sbs = (if (pairp(bs) && symbolp(head(bs))) { vec![bs] } else { bs });
        let snsc = xae_t12_fv_add_names(sbs, sc);
        let rest = tail(tail(e));
        let then_es = (if (hs == "if-some") { (if pairp(rest) { vec![head(rest)] } else { None }) } else { rest });
        let else_es = (if ((hs == "if-some") && pairp(rest)) { tail(rest) } else { None });
        xae_t12_fv_push_bnd_specs(sbs, sc, true, smap, xae_t12_fv_push_inits_seq(sbs, sc, xae_t12_fv_push_body(then_es, snsc, xae_t12_fv_push_body(else_es, sc, rem))))
    } else if ((hs == "if-match") || (hs == "when-match")) {
        let pat = xae_t12_nth_or(1, e);
        let scrut = xae_t12_nth_or(2, e);
        let rest = xae_t12_tail(3, e);
        let psc = xae_t12_clause_binds(pat, smap, sc);
        let then_es = (if (hs == "if-match") { (if pairp(rest) { vec![head(rest)] } else { None }) } else { rest });
        let else_es = (if ((hs == "if-match") && pairp(rest)) { tail(rest) } else { None });
        xae_t12e_fv_push_pat_code(
            pat,
            sc,
            smap,
            cons(cons(scrut, sc), xae_t12_fv_push_body(then_es, psc, xae_t12_fv_push_body(else_es, sc, rem)))
        )
    } else if ((hs == "bind") || (hs == "mv-let")) {
        xae_t12_fv_push_var_specs(bs, nsc, smap, cons(
            cons((if pairp(tail(tail(e))) { head(tail(tail(e))) } else { None }), sc),
            xae_t12_fv_push_body((if pairp(tail(tail(e))) { tail(tail(tail(e))) } else { None }), nsc, rem)
        ))
    } else if (hs == "cond") {
        xae_t12_fv_push_clauses(tail(e), sc, 0, smap, rem)
    } else if (hs == "case") {
        cons(cons(bs, sc), xae_t12_fv_push_clauses(tail(tail(e)), sc, 1, smap, rem))
    } else if (hs == "recv-match") {
        xae_t12_fv_push_clauses(tail(e), sc, 2, smap, rem)
    } else {
        cons(cons(bs, sc), xae_t12_fv_push_clauses(tail(tail(e)), sc, 2, smap, rem))
    }
}

/// Body forms of a `lambda`, skipping the parameter list and an optional `-> RetType` annotation, whose two
/// tokens are types rather than expressions.
pub fn xae_t12_fv_lam_body(e: Val) -> Val {
    let rest = tail(tail(e));
    if (pairp(rest) &&
        symbolp(head(rest)) &&
        (!head(rest).is_none()) &&
        (string_downcase(head(rest).to_string()) == "->")) {
        tail(tail(rest))
    } else {
        rest
    }
}

/// Records call head `h` unless it names the binder, a name bound inside the predicate or a core special form.
pub fn xae_t12_fv_add_head(h: Val, bsym: Val, sc: Val, hs: Val) -> Val {
    let s = string_downcase(h.to_string());
    if ((s == string_downcase(bsym.to_string())) ||
        sc.contains_key(s) ||
        al_truthy(&(xae_t12_special_p(s)))) {
        hs
    } else {
        map_put(hs, s, true)
    }
}

/// Worklist scan of an alias predicate rejecting any free value name: only the alias binder, a name bound
/// inside the predicate and a call head (a function name) may appear.  A refined alias is expanded at every
/// use site, so a free name would silently capture whatever the use site happens to bind under that name
/// (`(type EqY (i64 p (= p y)))` used on `(def f ((x EqY) (y i64)) ...)` would read the caller's `y`). Returns the
/// map `hs` extended with every free call head; a nil `ctx` only collects heads, and a `t` `ctx` every free value name
/// too (`xae-t12-free-refs`). Mirrors `xa-ref-fv-scan`.
pub fn xae_t12_fv_scan(stk: Val, bsym: Val, ctx: Val, hs: Val, smap: Val, n: i64) -> Val {
    if (!pairp(stk)) {
        hs
    } else if (n > xae_t12_fv_lim()) {
        hs
    } else {
        let it = head(stk);
        let e = head(it);
        let sc = tail(it);
        let rem = tail(stk);
        if al_truthy(&(xae_t12_fv_literal_sym_p(e))) {
            xae_t12_fv_scan(rem, bsym, ctx, hs, smap, al_wrap((n + 1)))
        } else if (symbolp(e) &&
            (ctx.is_none() ||
                (string_downcase(e.to_string()) == string_downcase(bsym.to_string())) ||
                sc.contains_key(string_downcase(e.to_string())))) {
            xae_t12_fv_scan(rem, bsym, ctx, hs, smap, al_wrap((n + 1)))
        } else if (symbolp(e) && al_eq(ctx, true)) {
            xae_t12_fv_scan(rem, bsym, ctx, map_put(hs, string_downcase(e.to_string()), true), smap, al_wrap((n + 1)))
        } else if symbolp(e) {
            xae_raise(concat("Type error: refinement predicate in ", concat(ctx, concat(" references free variable ", concat(e.to_string(), concat("; only the binder ", concat(bsym.to_string(), " and function names may appear")))))))
        } else if (!pairp(e)) {
            xae_t12_fv_scan(rem, bsym, ctx, hs, smap, al_wrap((n + 1)))
        } else if (!al_truthy(&(xae_case_proper_p(e)))) {
            xae_t12_fv_scan(rem, bsym, ctx, hs, smap, al_wrap((n + 1)))
        } else if (!symbolp(head(e))) {
            xae_t12_fv_scan(xae_t12_fv_push_body(e, sc, rem), bsym, ctx, hs, smap, al_wrap((n + 1)))
        } else if al_truthy(&(xae_t12_fv_opaque_head_p(string_downcase(head(e).to_string())))) {
            xae_t12_fv_scan(rem, bsym, ctx, hs, smap, al_wrap((n + 1)))
        } else if (string_downcase(head(e).to_string()) == "quasiquote") {
            xae_t12_fv_scan(xae_t12_fv_push_body(xae_t12_qq_code(e), sc, rem), bsym, ctx, hs, smap, al_wrap((n + 1)))
        } else if al_truthy(&(xae_t12_fv_binder_head_p(string_downcase(head(e).to_string())))) {
            xae_t12_fv_scan(xae_t12_fv_push_binder(e, sc, smap, rem), bsym, ctx, hs, smap, al_wrap((n + 1)))
        } else {
            xae_t12_fv_scan(xae_t12_fv_push_body(tail(e), sc, rem), bsym, ctx, xae_t12_fv_add_head(head(e), bsym, sc, hs), smap, al_wrap((n + 1)))
        }
    }
}

/// Runs the free-variable check over every predicate of one refined alias.
pub fn xae_t12_fv_chk_preds(ps: Val, bsym: Val, ctx: String, smap: Val) -> Val {
    if (!pairp(ps)) {
        true
    } else {
        let _r = xae_t12_fv_scan(vec![cons(head(ps), HashMap::new())], bsym, ctx, HashMap::new(), smap, 0);
        xae_t12_fv_chk_preds(tail(ps), bsym, ctx, smap)
    }
}

/// Checks one `(type Name Target)` form in one of two passes, as the compiler orders them (`xa-ref-collect-refs` and
/// `xa-ref-fv-chk-type-forms`, then `xa-ref-chk-no-self`, `xa-ref-chk-rec-self` and `xa-ref-chk-ctr-self`): `mode` 0 runs
/// the free-variable check, so a refined target may only constrain its own binder, and the specs a record, container or
/// nullable target holds (`xae-t12-spec-leaves`: record fields, container elements and keys, at any depth) theirs;
/// `mode` 1 refuses a refined target's predicate naming a refined, record, container or plain alias (`bans` slot 0), a
/// record target's spec naming a record or plain alias or a container alias reaching a record alias (slot 1), and a
/// container alias's element spec naming a container, plain or record alias (slot 2), each its own included, rather than
/// re-entering an alias being expanded: `(type L (record (:k (i64 p (let (((r L) (map ':k p))) t)))))` overflowed the
/// stack under `--check-contracts`. Reading record fields only, `(type BadCtr (vec (i64 p (= p y))))` and a record
/// field `(:v (vec (i64 p (= p y))))` read the caller's `y` here while every compiled build rejected them.
pub fn xae_t12_chk_alias_fv(f: Val, smap: Val, bans: Val, mode: i64) -> Val {
    if (!(pairp(f) &&
        (xae_proper_list_len_loop(f, 0) == 3) &&
        (al_truthy(&(xae_t12_refine_shape_p(nth(2, f)))) ||
            al_truthy(&(xae_t15_record_form_p(nth(2, f)))) ||
            al_truthy(&(xae_t12_ctr_form_p(nth(2, f), smap)))))) {
        true
    } else {
        let tgt = nth(2, f);
        let hdr = nth(1, f);
        let nm = (if (symbolp(hdr) && (!hdr.is_none())) { string_downcase(hdr.to_string()) } else { (if (pairp(hdr) && symbolp(head(hdr)) && (!head(hdr).is_none())) { string_downcase(head(hdr).to_string()) } else { "" }) });
        let tpset = if (pairp(hdr) && al_truthy(&(xae_case_proper_p(hdr)))) {
            xae_tparam_set(tail(hdr), HashMap::new())
        } else {
            HashMap::new()
        };
        let rec = xae_t15_record_form_p(tgt);
        let ctr = (if (!al_truthy(&(rec))) { xae_t12_ctr_form_p(tgt, smap) } else { None });
        let hit = (if (mode == 0) { None } else { (if al_truthy(&(rec)) { xae_t12_rec_self_hit(xae_t12_spec_leaves(vec![tgt], smap, None), al_at(bans, 1), smap, tpset) } else { (if (al_truthy(&(ctr)) && symbolp(hdr)) { xae_t12_rec_self_hit(xae_t12_spec_leaves(vec![tgt], smap, None), al_at(bans, 2), smap, tpset) } else { (if al_truthy(&(ctr)) { None } else { (if al_truthy(&(xae_t12_refine_base_p(head(tgt), smap, tpset))) { xae_t12_names_alias(tail(tail(tgt)), al_at(bans, 0), string_downcase(head(tail(tgt)).to_string())) } else { None }) }) }) }) });
        if (!hit.is_none()) {
            xae_raise(concat("Type error: refinement predicate of ", concat(nm, concat(" may not name the refined type alias ", hit))))
        } else if (mode == 1) {
            true
        } else if (al_truthy(&(rec)) || al_truthy(&(ctr))) {
            xae_t12_fv_chk_rec(xae_t12_spec_leaves(vec![tgt], smap, None), concat("type ", nm), smap, tpset)
        } else if (!(al_truthy(&(xae_t12_refine_base_p(head(tgt), smap, tpset))))) {
            true
        } else {
            xae_t12_fv_chk_preds(tail(tail(tgt)), head(tail(tgt)), concat("type ", nm), smap)
        }
    }
}

/// First name of `rset` that the predicates of a refinement spec among the field types `ts` mention, each spec's own
/// binder exempted, or nil. Mirrors the compiler's `xa-ref-rec-self-hit`.
pub fn xae_t12_rec_self_hit(ts: Val, rset: Val, smap: Val, tpset: Val) -> Val {
    if ((!pairp(ts)) || (rset.len() == 0)) {
        None
    } else if al_truthy(&(xae_t12_refine_p(head(ts), smap, tpset))) {
        let hit = xae_t12_names_alias(tail(tail(head(ts))), rset, string_downcase(head(tail(head(ts))).to_string()));
        if hit.is_none() {
            xae_t12_rec_self_hit(tail(ts), rset, smap, tpset)
        } else {
            hit
        }
    } else {
        xae_t12_rec_self_hit(tail(ts), rset, smap, tpset)
    }
}

/// The lowercase names of a program's record aliases, `(type Name (record ...))` generic or not, and to a fixed point
/// those of every alias whose target names one of them (`(type Cfg2 Cfg)`): the names whose use expands a record's field
/// contracts. Mirrors the compiler's `xa-ref-rec-alias-set`.
pub fn xae_t12_rec_alias_set(forms: Val) -> Val {
    let tfs = xae_t12_type_forms(forms, None);
    xae_t12_rec_alias_fix(tfs, xae_t12_rec_alias_seed(tfs, HashMap::new()), 0)
}

/// Every three-element `(type Hdr Target)` form of a program, inside `progn`, `module` and `__xa_mod_top` wrappers too.
pub fn xae_t12_type_forms(forms: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        if (!(pairp(f) && symbolp(head(f)) && (!head(f).is_none()) && al_truthy(&(xae_case_proper_p(f))))) {
            xae_t12_type_forms(tail(forms), acc)
        } else {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "progn") || (hn == "module")) {
                xae_t12_type_forms(tail(forms), xae_t12_type_forms(tail(f), acc))
            } else if ((hn == "__xa_mod_top") && (xae_proper_list_len_loop(f, 0) >= 3)) {
                xae_t12_type_forms(tail(forms), xae_t12_type_forms(vec![nth(2, f)], acc))
            } else if ((hn == "type") && (xae_proper_list_len_loop(f, 0) == 3)) {
                xae_t12_type_forms(tail(forms), cons(f, acc))
            } else {
                xae_t12_type_forms(tail(forms), acc)
            }
        }
    }
}

/// The names of the record alias declarations among the `type` forms `tfs` added to `acc`.
pub fn xae_t12_rec_alias_seed(tfs: Val, acc: Val) -> Val {
    if (!pairp(tfs)) {
        acc
    } else if al_truthy(&(xae_t15_record_form_p(nth(2, head(tfs))))) {
        xae_t12_rec_alias_seed(tail(tfs), xae_t12_add_nom(head(tail(head(tfs))), acc))
    } else {
        xae_t12_rec_alias_seed(tail(tfs), acc)
    }
}

/// Adds every alias whose symbol target is in `set` until a pass adds none (at most 64 passes).
pub fn xae_t12_rec_alias_fix(tfs: Val, set_2: Val, n: i64) -> Val {
    let ns = xae_t12_rec_alias_step(tfs, set_2);
    if ((ns.len() == set_2.len()) || (n > 64)) {
        ns
    } else {
        xae_t12_rec_alias_fix(tfs, ns, al_wrap((n + 1)))
    }
}

/// One pass of `xae-t12-rec-alias-fix`.
pub fn xae_t12_rec_alias_step(tfs: Val, set_2: Val) -> Val {
    if (!pairp(tfs)) {
        set_2
    } else {
        let tg = nth(2, head(tfs));
        xae_t12_rec_alias_step(tail(tfs), if (symbolp(tg) && (!tg.is_none()) && set_2.contains_key(string_downcase(tg.to_string()))) {
            xae_t12_add_nom(head(tail(head(tfs))), set_2)
        } else {
            set_2
        })
    }
}

/// The lowercase names of the non-generic aliases the compiler's container alias table holds (`xa-ref-collect-ctr-aliases`):
/// every `(type Name T)` whose target is a container, a nullable `(? T)` or a plain name. A refined alias's predicate may
/// name none of them (`xa-ref-chk-no-self`), and a container alias's element spec no container one.
pub fn xae_t12_ctr_alias_set(tfs: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(tfs)) {
        acc
    } else {
        let hdr = head(tail(head(tfs)));
        let tg = nth(2, head(tfs));
        xae_t12_ctr_alias_set(tail(tfs), smap, if (symbolp(hdr) &&
                (!hdr.is_none()) &&
                (al_truthy(&(xae_t12_ctr_form_p(tg, smap))) ||
                    (symbolp(tg) && (!tg.is_none()) && (!(al_eq(tg, true)))))) {
            map_put(acc, string_downcase(hdr.to_string()), true)
        } else {
            acc
        })
    }
}

/// `rset` with every plain alias and every container or nullable alias reaching a record alias (`xae-t12-ctr-reaches-p`)
/// added: the names a record alias's field spec may not mention, as the compiler's record alias table and
/// `xa-ref-ctr-rec-set` give them, or `(type Rs (vec Rec))` let `Rec` re-enter itself.
pub fn xae_t12_ctr_rec_set(tfs: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(tfs)) {
        acc
    } else {
        let hdr = head(tail(head(tfs)));
        let tg = nth(2, head(tfs));
        let take = if symbolp(hdr) {
            if (!hdr.is_none()) {
                if (symbolp(tg) && (!tg.is_none()) && (!(al_eq(tg, true)))) {
                    true
                } else {
                    if al_truthy(&(xae_t12_ctr_form_p(tg, smap))) {
                        xae_t12_ctr_reaches_p(vec![tg], smap, HashMap::new(), 0)
                    } else {
                        None
                    }
                }
            } else {
                None
            }
        } else {
            None
        };
        xae_t12_ctr_rec_set(tail(tfs), smap, (if al_truthy(&(take)) { map_put(acc, string_downcase(hdr.to_string()), true) } else { acc }))
    }
}

/// True when a type on the worklist names a record alias (`xae-t12-recal-name`), directly or through `(? ...)`, container
/// key and element types, inline record fields and container aliases (`xae-t12-ctral-rhs`), each alias followed once (at
/// most 4096 steps). Mirrors the compiler's `xa-ref-ctr-reaches-p`.
pub fn xae_t12_ctr_reaches_p(stk: Val, smap: Val, seen: Val, n: i64) -> bool {
    if ((!pairp(stk)) || (n > 4096)) {
        None
    } else {
        let u = xae_t12_unwrap_opt(head(stk));
        let cn = xae_t12_ctral_name(u, smap, HashMap::new());
        if (!(xae_t12_recal_name(u, smap, HashMap::new()) == "")) {
            true
        } else if ((!(cn == "")) && (!seen.contains_key(cn))) {
            xae_t12_ctr_reaches_p(cons(xae_t12_ctral_rhs(cn, smap, 0), tail(stk)), smap, map_put(seen, cn, true), al_wrap((n + 1)))
        } else {
            xae_t12_ctr_reaches_p(append(xae_t12_type_kids(u, smap), tail(stk)), smap, seen, al_wrap((n + 1)))
        }
    }
}

/// Runs the free-variable check over every refinement spec among the field types `ts` of a record alias
/// (`xae-t12-rec-leaves`), each spec's predicates against its own binder: a record alias is expanded at every use site
/// like a refined one, so `(type E (record (:k (i64 q (= q y)))))` read the caller's `y`. Mirrors `xa-ref-fv-chk-rec`.
pub fn xae_t12_fv_chk_rec(ts: Val, ctx: String, smap: Val, tpset: Val) -> Val {
    if (!pairp(ts)) {
        true
    } else if al_truthy(&(xae_t12_refine_p(head(ts), smap, tpset))) {
        xae_t12_fv_chk_preds(tail(tail(head(ts))), head(tail(head(ts))), ctx, smap);
        xae_t12_fv_chk_rec(tail(ts), ctx, smap, tpset)
    } else {
        xae_t12_fv_chk_rec(tail(ts), ctx, smap, tpset)
    }
}

/// First refined-alias name mentioned anywhere inside a predicate, in a value or a type position alike; such a
/// predicate would re-enter the alias being expanded, so it fails closed instead of growing without bound.
/// The refinement's own binder is exempt: it is a local binding that may legally share an alias's spelling. Quoted data,
/// vector literals and the template part of a `quasiquote` are skipped, as the compiler's `xa-ref-names-alias-loop`
/// skips them: `'(Even b)` is data, and reading it as a mention rejected an alias the compiler accepts.
pub fn xae_t12_names_alias(e: Val, rtab: Val, bnd: String) -> Val {
    xae_t12_names_alias_loop(vec![e], rtab, bnd)
}

/// Worklist half of `xae-t12-names-alias` over element forms only, as the compiler's scan: every element of a node is
/// pushed on its own and a list tail never is, so `(list quasiquote (lambda ((z Even)) z))` cannot pass for a template.
pub fn xae_t12_names_alias_loop(stk: Val, rtab: Val, bnd: String) -> Val {
    if (!pairp(stk)) {
        None
    } else {
        let e = head(stk);
        let hs = if (pairp(e) && symbolp(head(e)) && (!head(e).is_none())) {
            string_downcase(head(e).to_string())
        } else {
            ""
        };
        if (symbolp(e) &&
            (!e.is_none()) &&
            (!(string_downcase(e.to_string()) == bnd)) &&
            rtab.contains_key(string_downcase(e.to_string()))) {
            string_downcase(e.to_string())
        } else if (!pairp(e)) {
            xae_t12_names_alias_loop(tail(stk), rtab, bnd)
        } else if ((hs == "quote") || (hs == "__xa_vec_lit")) {
            xae_t12_names_alias_loop(tail(stk), rtab, bnd)
        } else if (hs == "quasiquote") {
            xae_t12_names_alias_loop(append(xae_t12_qq_code(e), tail(stk)), rtab, bnd)
        } else {
            xae_t12_names_alias_loop(xae_t12_push_elems(e, tail(stk)), rtab, bnd)
        }
    }
}

/// Collects the lowercase name of every refined `(type Name (Base b pred ...))` alias in a program, so the
/// self-reference check knows which names re-enter a refinement.
pub fn xae_t12_collect_ref_aliases(forms: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        if (!(pairp(f) && symbolp(head(f)) && (!head(f).is_none()))) {
            xae_t12_collect_ref_aliases(tail(forms), smap, acc)
        } else {
            let hn = string_downcase(head(f).to_string());
            if (((hn == "progn") || (hn == "module")) && al_truthy(&(xae_case_proper_p(f)))) {
                xae_t12_collect_ref_aliases(tail(forms), smap, xae_t12_collect_ref_aliases(tail(f), smap, acc))
            } else if ((hn == "__xa_mod_top") && (xae_proper_list_len_loop(f, 0) >= 3)) {
                xae_t12_collect_ref_aliases(tail(forms), smap, xae_t12_collect_ref_aliases(vec![nth(2, f)], smap, acc))
            } else if ((hn == "type") &&
                (xae_proper_list_len_loop(f, 0) == 3) &&
                al_truthy(&(xae_t12_refine_shape_p(nth(2, f))))) {
                xae_t12_collect_ref_aliases(tail(forms), smap, xae_t12_add_nom(nth(1, f), acc))
            } else {
                xae_t12_collect_ref_aliases(tail(forms), smap, acc)
            }
        }
    }
}

/// Walks a whole expanded program applying the alias capture checks of pass `mode` (`xae-t12-chk-alias-fv`, under the
/// ban sets `bans`) to every `(type ...)` declaration, inside `progn`, `module` and rewritten `__xa_mod_top` wrappers alike.
pub fn xae_t12_chk_aliases(forms: Val, smap: Val, bans: Val, mode: i64) -> Val {
    if (!pairp(forms)) {
        true
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && (!head(f).is_none())) {
            let hn = string_downcase(head(f).to_string());
            if (((hn == "progn") || (hn == "module")) && al_truthy(&(xae_case_proper_p(f)))) {
                xae_t12_chk_aliases(tail(f), smap, bans, mode);
            } else if ((hn == "__xa_mod_top") && (xae_proper_list_len_loop(f, 0) >= 3)) {
                xae_t12_chk_aliases(vec![nth(2, f)], smap, bans, mode);
            } else if (hn == "type") {
                xae_t12_chk_alias_fv(f, smap, bans, mode);
            } else {
                true;
            }
        } else {
            true;
        }
        xae_t12_chk_aliases(tail(forms), smap, bans, mode)
    }
}

/// Free call heads of a predicate list: the function names its calls reach from the declaration site.
pub fn xae_t12_hy_heads(ps: Val, smap: Val, hs: Val) -> Val {
    if (!pairp(ps)) {
        hs
    } else {
        xae_t12_hy_heads(tail(ps), smap, xae_t12_fv_scan(vec![cons(head(ps), HashMap::new())], None, None, hs, smap, 0))
    }
}

/// Free names of a predicate list: every function it calls and every value name it reads without binding it itself, a
/// function passed by value (`(funcall even-p y)`) included. Mirrors the compiler's `xa-ref-free-refs`.
pub fn xae_t12_free_refs(ps: Val, smap: Val, hs: Val) -> Val {
    if (!pairp(ps)) {
        hs
    } else {
        xae_t12_free_refs(tail(ps), smap, xae_t12_fv_scan(vec![cons(head(ps), HashMap::new())], None, true, hs, smap, 0))
    }
}

/// Alias-contributed predicates of a binder or return annotation over `to`, one `(let ((b to)) p ...)` per chain level
/// (`xae-t12-lvl-lets`): those of a refined alias name, of the refined alias base of an inline spec, of the inner type of
/// a nullable `(? T)`, of every field type of an inline record (`xae-t12-rec-leaves`), of every element and key type of a
/// container annotation (`xae-t12-ctr-elems`), every element predicate of a container alias (`xae-t12-ctr-alias-part`),
/// or (`ret`) of the type heading a two-element `(T pred)` return with a predicate-shaped `pred`
/// (`xae-t12-ret-pred-form-p`). A type parameter of `tpset` and any other annotation contribute nothing, and an inline
/// predicate belongs to its own use site. Scanning each level under its own binder, never the renamed predicates, keeps
/// `(p 1)` from reading as a call of `to`. Mirrors `xa-ref-alias-part`.
pub fn xae_t12_alias_part(rawt: Val, smap: Val, tpset: Val, to: Val, ret: bool) -> Val {
    if al_truthy(&(xae_t12_opt_type_p(rawt))) {
        xae_t12_alias_part(head(tail(rawt)), smap, tpset, to, None)
    } else if al_truthy(&(xae_t15_record_form_p(rawt))) {
        xae_t12_alias_parts(xae_t12_rec_leaves(vec![rawt], None), smap, tpset, to, None)
    } else if pairp(xae_t12_ctr_elems(rawt, smap)) {
        xae_t12_alias_parts(xae_t12_ctr_elems(rawt, smap), smap, tpset, to, None)
    } else if (al_truthy(&(ret)) &&
        pairp(rawt) &&
        (xae_proper_list_len_loop(rawt, 0) == 2) &&
        al_truthy(&(xae_t12_ret_pred_form_p(head(tail(rawt)), smap, tpset)))) {
        xae_t12_alias_part(head(rawt), smap, tpset, to, None)
    } else {
        let r = (if (symbolp(rawt) && (!rawt.is_none())) { xae_t12_refine_of(rawt, smap, tpset) } else { (if (pairp(rawt) && al_truthy(&(xae_t12_refine_p(rawt, smap, tpset)))) { xae_t12_refine_of(head(rawt), smap, tpset) } else { None }) });
        if (!r.is_none()) {
            xae_t12_lvl_lets(tail(r), head(r), to, None, None)
        } else if (!(xae_t12_recal_name(rawt, smap, tpset) == "")) {
            xae_t12_rec_alias_part(rawt, smap, tpset, to)
        } else if (symbolp(rawt) && (!rawt.is_none())) {
            xae_t12_ctr_alias_part(rawt, smap, tpset, to)
        } else {
            None
        }
    }
}

/// Every field predicate of the record a record alias names (`(type E (record (:port Pos)))` or
/// `(type E (record (:port (i64 p (pos-p p)))))`, chained or generic), inline field specs included, plus any
/// alias-contributed predicates of a generic record alias's type arguments. Mirrors `xae-t12-ctr-alias-part`.
pub fn xae_t12_rec_alias_part(rawt: Val, smap: Val, tpset: Val, to: Val) -> Val {
    let nm = xae_t12_recal_name(rawt, smap, tpset);
    let rhs = (if (nm == "") { None } else { xae_t12_recal_rhs(nm, smap, 0) });
    let arec = (if (nm == "") { None } else { xae_lookup_alias(nm, smap) });
    let rtps = if ((!arec.is_none()) && pairp(al_at(arec, 0))) {
        xae_tparam_set(al_at(arec, 0), tpset)
    } else {
        tpset
    };
    let own = if rhs.is_none() {
        None
    } else {
        xae_t12_ctr_full_parts(vec![rhs], smap, rtps, to, None, map_put(HashMap::new(), nm, true), 0)
    };
    if pairp(rawt) {
        append(own, xae_t12_alias_parts(tail(rawt), smap, tpset, to, None))
    } else {
        own
    }
}

/// Every element and key predicate of the container a container alias name declares (`(type Evens (list Even))`,
/// chained or nullable), inline element specs included: the declaration is expanded at the use site. nil for a type
/// parameter of `tpset` or any other name. Mirrors the compiler's `xa-ref-ctr-alias-part`.
pub fn xae_t12_ctr_alias_part(rawt: Val, smap: Val, tpset: Val, to: Val) -> Val {
    let nm = string_downcase(rawt.to_string());
    if tpset.contains_key(nm) {
        None
    } else {
        let rhs = xae_t12_ctr_alias_rhs(nm, smap, 0);
        if rhs.is_none() {
            None
        } else {
            xae_t12_ctr_full_parts(vec![rhs], smap, tpset, to, None, map_put(HashMap::new(), nm, true), 0)
        }
    }
}

/// The target the non-generic alias `nm` declares, followed through plain and nullable alias chains (16 hops), when it
/// is a container or a nullable container whose elements may be refined; nil otherwise.
pub fn xae_t12_ctr_alias_rhs(nm: String, smap: Val, n: i64) -> Val {
    let arec = (if (n > 16) { None } else { xae_lookup_alias(nm, smap) });
    if (arec.is_none() || (!((al_at(arec, 0)).is_none()))) {
        None
    } else {
        let u = xae_t12_unwrap_opt(al_at(arec, 1));
        if pairp(xae_t12_ctr_ref_elems(u, smap)) {
            al_at(arec, 1)
        } else if (symbolp(u) && (!u.is_none())) {
            xae_t12_ctr_alias_rhs(string_downcase(u.to_string()), smap, al_wrap((n + 1)))
        } else {
            None
        }
    }
}

/// Worker of `xae-t12-ctr-alias-part` over a worklist of types as written: the predicate levels of every refined alias
/// and inline refinement spec found through `(? ...)` wrappers, container elements, record fields and container aliases
/// (each followed once, `seen`), one `(let ((b to)) p ...)` each, at most 512 steps.
pub fn xae_t12_ctr_full_parts(todo: Val, smap: Val, tpset: Val, to: Val, acc: Val, seen: Val, n: i64) -> Val {
    if ((!pairp(todo)) || (n > 512)) {
        acc
    } else {
        let u = xae_t12_unwrap_opt(head(todo));
        let rest = tail(todo);
        if (symbolp(u) && (!u.is_none())) {
            let nm = string_downcase(u.to_string());
            let r = xae_t12_refine_of(u, smap, tpset);
            let rnm = if ((!r.is_none()) || seen.contains_key(nm)) {
                ""
            } else {
                xae_t12_recal_name(u, smap, tpset)
            };
            let crhs = if ((!r.is_none()) || (!(rnm == "")) || seen.contains_key(nm) || tpset.contains_key(nm)) {
                None
            } else {
                xae_t12_ctr_alias_rhs(nm, smap, 0)
            };
            if (!r.is_none()) {
                xae_t12_ctr_full_parts(rest, smap, tpset, to, append(acc, xae_t12_lvl_lets(tail(r), head(r), to, None, None)), seen, al_wrap((n + 1)))
            } else if (!(rnm == "")) {
                let arec = xae_lookup_alias(rnm, smap);
                let rtps = if ((!arec.is_none()) && pairp(al_at(arec, 0))) {
                    xae_tparam_set(al_at(arec, 0), tpset)
                } else {
                    tpset
                };
                let acc1 = xae_t12_ctr_full_parts(vec![xae_t12_recal_rhs(rnm, smap, 0)], smap, rtps, to, acc, map_put(seen, rnm, true), al_wrap((n + 1)));
                xae_t12_ctr_full_parts(rest, smap, tpset, to, acc1, map_put(seen, rnm, true), al_wrap((n + 1)))
            } else if (!crhs.is_none()) {
                xae_t12_ctr_full_parts(cons(crhs, rest), smap, tpset, to, acc, map_put(seen, nm, true), al_wrap((n + 1)))
            } else {
                xae_t12_ctr_full_parts(rest, smap, tpset, to, acc, seen, al_wrap((n + 1)))
            }
        } else if (!(xae_t12_recal_name(u, smap, tpset) == "")) {
            let rnm = xae_t12_recal_name(u, smap, tpset);
            let acc1 = if seen.contains_key(rnm) {
                acc
            } else {
                {
                    let arec = xae_lookup_alias(rnm, smap);
                    let rtps = if ((!arec.is_none()) && pairp(al_at(arec, 0))) {
                        xae_tparam_set(al_at(arec, 0), tpset)
                    } else {
                        tpset
                    };
                    xae_t12_ctr_full_parts(vec![xae_t12_recal_rhs(rnm, smap, 0)], smap, rtps, to, acc, map_put(seen, rnm, true), al_wrap((n + 1)))
                }
            };
            let acc2 = if pairp(u) {
                append(acc1, xae_t12_alias_parts(tail(u), smap, tpset, to, None))
            } else {
                acc1
            };
            xae_t12_ctr_full_parts(rest, smap, tpset, to, acc2, map_put(seen, rnm, true), al_wrap((n + 1)))
        } else if al_truthy(&(xae_t12_refine_p(u, smap, tpset))) {
            xae_t12_ctr_full_parts(cons(head(u), rest), smap, tpset, to, append(
                acc,
                xae_t12_lvl_lets(tail(tail(u)), string_downcase(head(tail(u)).to_string()), to, None, None)
            ), seen, al_wrap((n + 1)))
        } else if pairp(xae_t12_ctr_ref_elems(u, smap)) {
            xae_t12_ctr_full_parts(append(xae_t12_ctr_ref_elems(u, smap), rest), smap, tpset, to, acc, seen, al_wrap((n + 1)))
        } else if al_truthy(&(xae_t15_record_form_p(u))) {
            xae_t12_ctr_full_parts(append(xae_t12_rec_leaves(vec![u], None), rest), smap, tpset, to, acc, seen, al_wrap((n + 1)))
        } else {
            xae_t12_ctr_full_parts(rest, smap, tpset, to, acc, seen, al_wrap((n + 1)))
        }
    }
}

/// `xae-t12-alias-part` of every field type of an inline record (`xae-t12-rec-leaves`), appended in turn.
pub fn xae_t12_alias_parts(ts: Val, smap: Val, tpset: Val, to: Val, acc: Val) -> Val {
    if (!pairp(ts)) {
        acc
    } else {
        xae_t12_alias_parts(tail(ts), smap, tpset, to, append(acc, xae_t12_alias_part(head(ts), smap, tpset, to, None)))
    }
}

/// True for a nullable `(? T)` type annotation.
pub fn xae_t12_opt_type_p(texpr: Val) -> bool {
    (
        pairp(texpr) &&
        (
            symbolp(head(texpr)) &&
            (
                (!head(texpr).is_none()) &&
                (
                    (string_downcase(head(texpr).to_string()) == "?") &&
                    (pairp(tail(texpr)) && tail(tail(texpr)).is_none())
                )
            )
        )
    )
}

/// True for a multi-value `(values T0 T1 ...)` return annotation.
pub fn xae_t12_values_type_p(texpr: Val) -> bool {
    (
        pairp(texpr) &&
        (
            symbolp(head(texpr)) &&
            (
                (!head(texpr).is_none()) &&
                ((string_downcase(head(texpr).to_string()) == "values") && pairp(tail(texpr)))
            )
        )
    )
}

/// Hygiene of a `->` return refinement under `locals`, the names its `ensures` sees: one return type, or every slot of a
/// multi-value `(values T0 T1 ...)` return, slot `k` checked over `result` / `__xa_cr<k>` (`xae-t12-values-ret-preds`).
pub fn xae_t12_hy_chk_ret(rawret: Val, locals: Val, smap: Val, tpset: Val, ctx: String) -> Val {
    if al_truthy(&(xae_t12_values_type_p(rawret))) {
        xae_t12_hy_chk_binders(xae_t12_slot_specs(tail(rawret), 0, None), locals, smap, tpset, ctx)
    } else {
        xae_t12_hy_chk(xae_t12_alias_part(rawret, smap, tpset, sym("result"), true), locals, smap, ctx)
    }
}

/// The slots of a `(values T0 T1 ...)` return as `(name T)` specs over the names their `ensures` binds.
pub fn xae_t12_slot_specs(slots: Val, idx: i64, acc: Val) -> Val {
    if (!pairp(slots)) {
        reverse(acc)
    } else {
        xae_t12_slot_specs(tail(slots), al_wrap((idx + 1)), cons(
            vec![
                (if (idx == 0) { sym("result") } else { string_to_symbol(concat("__xa_cr", idx.to_string())) }),
                head(slots)
            ],
            acc
        ))
    }
}

/// First key of `ks` that the local set binds, or nil.
pub fn xae_t12_hy_first_hit(ks: Val, locals: Val) -> Val {
    if (!pairp(ks)) {
        None
    } else if locals.contains_key(head(ks)) {
        head(ks)
    } else {
        xae_t12_hy_first_hit(tail(ks), locals)
    }
}

/// Rejects a contract whose alias predicates call a name a local binding of the expansion site shadows, with the
/// compiler's exact diagnostic: the synthesized `requires` / `ensures` would call that local instead.
pub fn xae_t12_hy_chk(ps: Val, locals: Val, smap: Val, ctx: String) -> Val {
    if (ps.is_none() || (locals.len() == 0)) {
        true
    } else {
        let hit = xae_t12_hy_first_hit(map_keys(xae_t12_hy_heads(ps, smap, HashMap::new())), locals);
        if hit.is_none() {
            true
        } else {
            xae_raise(concat("Type error: refinement predicate expanded in ", ctx, " calls ", hit, ", which a local binding of the same name shadows there; rename that local"))
        }
    }
}

/// Hygiene of every refined-alias binder of a parameter or field list against the local set.
pub fn xae_t12_hy_chk_binders(ps: Val, locals: Val, smap: Val, tpset: Val, ctx: String) -> Val {
    if (!pairp(ps)) {
        true
    } else if (pairp(head(ps)) &&
        pairp(tail(head(ps))) &&
        symbolp(head(head(ps))) &&
        (!head(head(ps)).is_none())) {
        xae_t12_hy_chk(xae_t12_alias_part(head(tail(head(ps))), smap, tpset, head(head(ps)), None), locals, smap, ctx);
        xae_t12_hy_chk_binders(tail(ps), locals, smap, tpset, ctx)
    } else {
        xae_t12_hy_chk_binders(tail(ps), locals, smap, tpset, ctx)
    }
}

/// Hygiene of one `def` / `defun` / `impl` or trait method: parameter predicates against the parameter names its
/// `requires` sees, the return predicate against those plus `result`. `(def f ((x Even) (even-p (fn (i64) bool))) ...)`
/// accepted an odd `Even` through the caller's `even-p` under `--check-contracts`. Its generic type parameters, and
/// `ctps` of an enclosing trait or parameterized impl, name no alias (`(def (id E) ((x E) (even-p i64)) ...)`).
pub fn xae_t12_hy_chk_def(f: Val, smap: Val, ctps: Val) -> Val {
    if (!(pairp(tail(f)) && pairp(tail(tail(f))))) {
        true
    } else {
        let ps = nth(2, f);
        let hdr = head(tail(f));
        let tpset = (if pairp(hdr) { map_merge(ctps, xae_t12_hdr_tps(tail(hdr), HashMap::new())) } else { ctps });
        let locals = xae_t12_fv_add_names(ps, HashMap::new());
        let ctx = concat(string_downcase(head(f).to_string()), " ", (if pairp(hdr) { head(hdr) } else { hdr }).to_string());
        let after = tail(tail(tail(f)));
        xae_t12_hy_chk_binders(ps, locals, smap, tpset, ctx);
        if (pairp(after) &&
            symbolp(head(after)) &&
            (!head(after).is_none()) &&
            (string_downcase(head(after).to_string()) == "->") &&
            pairp(tail(after))) {
            xae_t12_hy_chk_ret(head(tail(after)), map_put(locals, "result", true), smap, tpset, ctx)
        } else {
            true
        }
    }
}

/// Adds the lowercase name of each bare `a` or constrained `(a Ord ...)` entry of a header parameter list to `tps`,
/// without raising on a malformed entry (declaration validation reports those). Mirrors `xa-ref-tp-names`.
pub fn xae_t12_hdr_tps(ps: Val, tps: Val) -> Val {
    if (!pairp(ps)) {
        tps
    } else if (symbolp(head(ps)) && (!head(ps).is_none())) {
        xae_t12_hdr_tps(tail(ps), map_put(tps, string_downcase(head(ps).to_string()), true))
    } else if (pairp(head(ps)) && symbolp(head(head(ps))) && (!head(head(ps)).is_none())) {
        xae_t12_hdr_tps(tail(ps), map_put(tps, string_downcase(head(head(ps)).to_string()), true))
    } else {
        xae_t12_hdr_tps(tail(ps), tps)
    }
}

/// Type parameters a `trait` or parameterized `impl` form gives its members: `(trait (C a) ...)` and `(impl ((a Ord))
/// (Ord (list a)) ...)` bind `a` in every method signature and body. Mirrors the compiler's `xa-ref-scope-tps`.
pub fn xae_t12_ctr_tps(f: Val, hn: String) -> Val {
    if ((hn == "trait") && pairp(tail(f)) && pairp(head(tail(f)))) {
        xae_t12_hdr_tps(tail(head(tail(f))), HashMap::new())
    } else if ((hn == "impl") &&
        pairp(tail(f)) &&
        pairp(tail(tail(f))) &&
        pairp(head(tail(f))) &&
        pairp(nth(2, f)) &&
        symbolp(head(nth(2, f))) &&
        (!((head(nth(2, f))).is_none())) &&
        (!(al_truthy(&({
            let h = string_downcase((head(nth(2, f))).to_string());
            ((h == "def") || (h == "defun"))
        }))))) {
        xae_t12_hdr_tps(head(tail(f)), HashMap::new())
    } else {
        HashMap::new()
    }
}

/// Hygiene of a `struct` or ADT variant's refined-alias fields: the generated constructor's `requires` sees every field
/// name, and the compiler's generated accessor `ensures` binds `result`.
pub fn xae_t12_hy_chk_fields(fs: Val, smap: Val, tpset: Val, ctx: String) -> Val {
    xae_t12_hy_chk_binders(fs, map_put(xae_t12_fv_add_names(fs, HashMap::new()), "result", true), smap, tpset, ctx)
}

/// Hygiene of one `struct` / `defstruct`, its grouped field-list syntax unwrapped exactly as the evaluator does; its own
/// type parameters name no alias.
pub fn xae_t12_hy_chk_struct(f: Val, smap: Val) -> Val {
    if (!pairp(tail(f))) {
        true
    } else {
        let hinfo = xae_parse_type_hdr(head(tail(f)), "Struct error");
        let tpset = xae_tparam_set(al_at(hinfo, 2), HashMap::new());
        xae_t12_hy_chk_fields(xae_defstruct_raw_fields(tail(tail(f)), tpset, smap), smap, tpset, concat("struct ", string_downcase(al_at(hinfo, 0))))
    }
}

/// Hygiene of every variant of one `data` declaration under its type parameters `tpset`.
pub fn xae_t12_hy_chk_vars(vs: Val, smap: Val, tpset: Val, ctx: String) -> Val {
    if (!pairp(vs)) {
        true
    } else if pairp(head(vs)) {
        xae_t12_hy_chk_fields(xae_rewrite_fields_type_promote(tail(head(vs)), smap, tpset, None), smap, tpset, ctx);
        xae_t12_hy_chk_vars(tail(vs), smap, tpset, ctx)
    } else {
        xae_t12_hy_chk_vars(tail(vs), smap, tpset, ctx)
    }
}

/// Hygiene of one `data` declaration.
pub fn xae_t12_hy_chk_data(f: Val, smap: Val) -> Val {
    let hinfo = xae_parse_type_hdr(head(tail(f)), "Data error");
    xae_t12_hy_chk_vars(tail(tail(f)), smap, xae_tparam_set(al_at(hinfo, 2), HashMap::new()), concat("data ", string_downcase(al_at(hinfo, 0))))
}

/// True for a required (bodyless) trait method `(m ((x T) ...) -> R ...)`: a symbol head that is no definition keyword,
/// a parameter list and the return arrow. Mirrors the compiler's `xa-ref-req-method-p`.
pub fn xae_t12_req_method_p(m: Val) -> bool {
    (
        pairp(m) &&
        (
            symbolp(head(m)) &&
            (
                (!head(m).is_none()) &&
                (
                    (!al_truthy(&(xae_impl_def_head_p(head(m))))) &&
                    (
                        pairp(tail(m)) &&
                        (
                            (head(tail(m)).is_none() || pairp(head(tail(m)))) &&
                            (
                                pairp(tail(tail(m))) &&
                                (
                                    symbolp(nth(2, m)) &&
                                    (
                                        (!((nth(2, m)).is_none())) &&
                                        (((nth(2, m)).to_string() == "->") && pairp(tail(tail(tail(m)))))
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

/// Hygiene of every member of one trait body under its type parameters `ctps`, skipping a `:super <spec>` clause: a
/// default method as a definition, and a required method's refined parameters against its parameter names and its
/// refined return against those plus `result`, the scopes its carried contracts see in each impl. Mirrors the
/// compiler's `xa-ref-rw-trait-sig` check.
pub fn xae_t12_hy_trait(ms: Val, smap: Val, ctps: Val) -> Val {
    if (!pairp(ms)) {
        true
    } else if (symbolp(head(ms)) &&
        (!head(ms).is_none()) &&
        (string_downcase(head(ms).to_string()) == ":super")) {
        xae_t12_hy_trait((if pairp(tail(ms)) { tail(tail(ms)) } else { None }), smap, ctps)
    } else if (pairp(head(ms)) && al_truthy(&(xae_impl_def_head_p(head(head(ms)))))) {
        xae_t12_hy_chk_def(head(ms), smap, ctps);
        xae_t12_hy_trait(tail(ms), smap, ctps)
    } else if al_truthy(&(xae_t12_req_method_p(head(ms)))) {
        let m = head(ms);
        let locals = xae_t12_fv_add_names(head(tail(m)), HashMap::new());
        let ctx = concat("method ", string_downcase(head(m).to_string()));
        xae_t12_hy_chk_binders(head(tail(m)), locals, smap, ctps, ctx);
        xae_t12_hy_chk_ret(nth(3, m), map_put(locals, "result", true), smap, ctps, ctx);
        xae_t12_hy_trait(tail(ms), smap, ctps)
    } else {
        xae_t12_hy_trait(tail(ms), smap, ctps)
    }
}

/// Applies the contract hygiene checks to every definition, `impl` / trait method, `struct` and `data` declaration
/// of an expanded program, inside `progn` and `__xa_mod_top` wrappers alike; `ctps` are the type parameters of an
/// enclosing trait or parameterized impl.
pub fn xae_t12_hy_program(forms: Val, smap: Val, ctps: Val) -> Val {
    if (!pairp(forms)) {
        true
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && (!head(f).is_none()) && al_truthy(&(xae_case_proper_p(f)))) {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "progn") || (hn == "module")) {
                xae_t12_hy_program(tail(f), smap, ctps);
            } else if (hn == "impl") {
                xae_t12_hy_program(tail(f), smap, map_merge(ctps, xae_t12_ctr_tps(f, hn)));
            } else if (hn == "trait") {
                xae_t12_hy_trait(tail(tail(f)), smap, map_merge(ctps, xae_t12_ctr_tps(f, hn)));
            } else if ((hn == "__xa_mod_top") && (xae_proper_list_len_loop(f, 0) >= 3)) {
                xae_t12_hy_program(vec![nth(2, f)], smap, ctps);
            } else if ((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) {
                xae_t12_hy_chk_def(f, smap, ctps);
            } else if ((hn == "struct") || (hn == "defstruct")) {
                xae_t12_hy_chk_struct(f, smap);
            } else if ((hn == "data") && pairp(tail(f))) {
                xae_t12_hy_chk_data(f, smap);
            } else {
                true;
            }
        } else {
            true;
        }
        xae_t12_hy_program(tail(forms), smap, ctps)
    }
}

/// Rejects a written type annotation the compiler reads as an ill-formed type application of a refinement's 0-arity base
/// (`xa-ref-spec-kind`), with its arity diagnostic: a refinement spec `(Base b pred ...)` whose binder `b` is a type
/// parameter of its scope `tps`, and a spec written anywhere but where the desugaring reads one, so inside a `fn` /
/// `or` / generic-struct argument, a unique container, a `lambda` return's `values` slot or an alias body's `(? T)`,
/// where alien-eval accepted it and dropped the predicate. The element and key types of a `list` / `vec` / `pvec` /
/// `map` in a refinement position are refinement positions themselves (Wave-T18D container-element refinements).
/// `mode` names where the annotation sits (`xae-t12-tp-chk-loop`). A refinement's own predicates are code, not types.
pub fn xae_t12_tp_chk_type(texpr: Val, smap: Val, tps: Val, mode: i64) -> Val {
    xae_t12_tp_chk_loop(vec![cons(texpr, mode)], smap, tps)
}

/// Worklist half of `xae-t12-tp-chk-type` over `(node . mode)` items. Mode 0 is a nested type position, which holds no
/// refinement; 1 is a parameter, field or typed binder, a refinement through any `(? T)`; 2 is a definition's return,
/// which adds each `(values ...)` slot and the head of a two-element `(T pred)` return (split as `xae-split-ret-refinement-tp`
/// splits it; a two-element type such as `(list T)` stays a type); 3 is a `lambda` return, which adds only that head; 4
/// is an alias body, a refinement only as it stands. A `(fn (P ...) R)` parameter list is a list of types, each a nested
/// type position, never itself a type node: `(i64 str (list i64))` only looks like a refinement, and reading it as one
/// rejected every valid `(fn (i64 str (list i64)) i64)` (`xae-t12-unrefine` reads it the same way). A Wave-T15 record in
/// any of the modes 1 to 4 makes each field type a mode-1 position (`xae-t12-rec-push`), as the compiler's record
/// desugaring reads it; read as nested type positions, every refined record field failed "Type i64 expects 0 type arguments".
pub fn xae_t12_tp_chk_loop(stk: Val, smap: Val, tps: Val) -> Val {
    if (!pairp(stk)) {
        true
    } else {
        let x = head(head(stk));
        let m = tail(head(stk));
        let rem = tail(stk);
        if (!pairp(x)) {
            xae_t12_tp_chk_loop(rem, smap, tps)
        } else if ((m >= 1) && (m <= 3) && al_truthy(&(xae_t12_opt_type_p(x)))) {
            xae_t12_tp_chk_loop(cons(cons(head(tail(x)), 1), rem), smap, tps)
        } else if ((m >= 1) && al_truthy(&(xae_t15_record_form_p(x)))) {
            xae_t12_tp_chk_loop(xae_t12_rec_push(tail(x), rem), smap, tps)
        } else if ((m == 2) && al_truthy(&(xae_t12_values_type_p(x)))) {
            xae_t12_tp_chk_loop(xae_t12_qq_push_elems(tail(x), 1, rem), smap, tps)
        } else if (((m == 2) || (m == 3)) &&
            (xae_proper_list_len_loop(x, 0) == 2) &&
            al_truthy(&(xae_case_proper_p(x))) &&
            (!((tail(xae_split_ret_refinement_tp(x, smap, tps))).is_none()))) {
            xae_t12_tp_chk_loop(cons(cons(head(x), 1), rem), smap, tps)
        } else if al_truthy(&(xae_t12_fn_type_p(x))) {
            xae_t12_tp_chk_loop(xae_t12_qq_push_elems(head(tail(x)), 0, xae_t12_qq_push_elems(tail(tail(x)), 0, rem)), smap, tps)
        } else if ((m >= 1) && pairp(xae_t12_ctr_ref_elems(x, smap))) {
            xae_t12_tp_chk_loop(xae_t12_tp_push_elems(xae_t12_ctr_ref_elems(x, smap), rem), smap, tps)
        } else if ((m == 0) && al_truthy(&(xae_t12_refine_p(x, smap, tps)))) {
            xae_t12_raise_tapp(x, smap)
        } else if al_truthy(&(xae_t12_binder_tp_p(x, smap, tps))) {
            xae_t12_raise_tapp(x, smap)
        } else if (al_truthy(&(xae_t12_refine_p(x, smap, tps))) ||
            (symbolp(head(x)) && (!head(x).is_none()) && (string_downcase(head(x).to_string()) == "quote"))) {
            xae_t12_tp_chk_loop(rem, smap, tps)
        } else {
            xae_t12_tp_chk_loop(xae_t12_qq_push_elems(x, 0, rem), smap, tps)
        }
    }
}

/// True for a `(fn (P ...) R [eff])` / `(function ...)` type with a parameter list.
pub fn xae_t12_fn_type_p(x: Val) -> bool {
    if pairp(x) {
        if symbolp(head(x)) {
            if (!head(x).is_none()) {
                if pairp(tail(x)) {
                    if pairp(head(tail(x))) {
                        {
                            let h = string_downcase(head(x).to_string());
                            ((h == "fn") || (h == "function"))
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

/// Pushes the element and key types of a container in a refinement position onto the `(node . mode)` worklist: each a
/// refinement position (mode 1), except an inline record, read through any `(? ...)`, whose refined fields the
/// compiler's element checks do not read, so it stays a nested type position (mode 0) as it was before Wave-T18D.
pub fn xae_t12_tp_push_elems(es: Val, stk: Val) -> Val {
    if (!pairp(es)) {
        stk
    } else if al_truthy(&(xae_t15_record_form_p(xae_t12_unwrap_opt(head(es))))) {
        xae_t12_tp_push_elems(tail(es), cons(cons(head(es), 0), stk))
    } else {
        xae_t12_tp_push_elems(tail(es), cons(cons(head(es), 1), stk))
    }
}

/// Pushes the type of every `(:k T)` / `(:k :opt T)` field of a record's items onto the `(node . mode)` worklist as a
/// mode-1 position; an `&open` row and any malformed item push nothing (the record validator reports those).
pub fn xae_t12_rec_push(items: Val, stk: Val) -> Val {
    if (!pairp(items)) {
        stk
    } else if (pairp(head(items)) &&
        al_truthy(&(xae_case_proper_p(head(items)))) &&
        (xae_proper_list_len_loop(head(items), 0) == 2)) {
        xae_t12_rec_push(tail(items), cons(cons(head(tail(head(items))), 1), stk))
    } else if (pairp(head(items)) &&
        al_truthy(&(xae_case_proper_p(head(items)))) &&
        (xae_proper_list_len_loop(head(items), 0) == 3)) {
        xae_t12_rec_push(tail(items), cons(cons(nth(2, head(items)), 1), stk))
    } else {
        xae_t12_rec_push(tail(items), stk)
    }
}

/// The list after the first `k` elements of `x`, or nil when `x` is shorter or dotted before that point.
pub fn xae_t12_tail(k: i64, x: Val) -> Val {
    if (k == 0) {
        x
    } else if pairp(x) {
        xae_t12_tail(al_wrap((k - 1)), tail(x))
    } else {
        None
    }
}

/// Element `k` of `x`, or nil past its end.
pub fn xae_t12_nth_or(k: i64, x: Val) -> Val {
    let tl = xae_t12_tail(k, x);
    if pairp(tl) {
        head(tl)
    } else {
        None
    }
}

/// True for a `def` / `def-` / `defun` / `defun-local` head name.
pub fn xae_t12_def_hs_p(hs: String) -> bool {
    ((hs == "def") || ((hs == "def-") || ((hs == "defun") || (hs == "defun-local"))))
}

/// True when a definition or `lambda` tail starts with a `-> RetType` annotation.
pub fn xae_t12_arrow_p(rest: Val) -> bool {
    (
        pairp(rest) &&
        (
            symbolp(head(rest)) &&
            (
                (!head(rest).is_none()) &&
                ((string_downcase(head(rest).to_string()) == "->") && pairp(tail(rest)))
            )
        )
    )
}

/// Type parameters a declaration opens for everything inside it, added to `tps`: a generic definition, `trait`, generic
/// `struct` / `defstruct` / `data` or `type` header, and a parameterized `impl`. Only a form in declaration position is
/// a declaration (`xae-t12-sc-decl`). Mirrors `xa-ref-scope-tps`.
pub fn xae_t12_sc_tps(x: Val, hs: String, tps: Val) -> Val {
    if ((al_truthy(&(xae_t12_def_hs_p(hs))) ||
            (hs == "trait") ||
            (hs == "struct") ||
            (hs == "defstruct") ||
            (hs == "data") ||
            (hs == "type")) &&
        pairp(tail(x)) &&
        pairp(head(tail(x)))) {
        xae_t12_hdr_tps(tail(head(tail(x))), tps)
    } else if (hs == "impl") {
        map_merge(tps, xae_t12_ctr_tps(x, hs))
    } else {
        tps
    }
}

/// The walker scope `env` with the names a binder or parameter list introduces added to its value binders.
pub fn xae_t12_sc_env_add(bs: Val, env: Val) -> Val {
    cons(xae_t12_fv_add_names(bs, head(env)), tail(env))
}

/// The walker scope `env` with the one lowercase name `s` added to its value binders.
pub fn xae_t12_sc_env_put(s: String, env: Val) -> Val {
    cons(map_put(head(env), s, true), tail(env))
}

/// Pushes every element of a (possibly dotted) form list under one scope; an atom tail holds no form.
pub fn xae_t12_sc_push_list(xs: Val, env: Val, stk: Val) -> Val {
    if pairp(xs) {
        xae_t12_sc_push_list(tail(xs), env, cons(cons(head(xs), env), stk))
    } else {
        stk
    }
}

/// Pushes every element of a (possibly dotted) form list as a form in declaration position, a `#(form env)` item.
pub fn xae_t12_sc_push_decls(xs: Val, env: Val, stk: Val) -> Val {
    if pairp(xs) {
        xae_t12_sc_push_decls(tail(xs), env, cons(vec![head(xs), env], stk))
    } else {
        stk
    }
}

/// Explicit-stack walk of an expanded program over `(node . (locals . tps))` expression items and `#(form env)` items of
/// forms in declaration position (`xae-t12-sc-decl`), `locals` the value binders and `tps` the generic type parameters
/// in scope: every written type annotation is checked for a refinement binder naming a type parameter of its scope
/// (`xae-t12-tp-chk-type`), and every refined typed `let` / `let*` / `par-let` / `bind` / `mv-let` binder for the
/// use-site hygiene of the check `xae-t12-check-typed-binder` runs, inside inline refinement predicates too, which are
/// code. Quoted data and vector literals hold no code, and a `quasiquote` only its holes. Mirrors the compiler's
/// `xa-ref-hy-walk`.
pub fn xae_t12_sc_walk(stk: Val, smap: Val) -> Val {
    if (!pairp(stk)) {
        true
    } else if vecp(head(stk)) {
        xae_t12_sc_walk(xae_t12_sc_decl(al_at(head(stk), 0), al_at(head(stk), 1), tail(stk), smap), smap)
    } else if (!pairp(head(head(stk)))) {
        xae_t12_sc_walk(tail(stk), smap)
    } else {
        let x = head(head(stk));
        let hs = if (symbolp(head(x)) && (!head(x).is_none())) {
            string_downcase(head(x).to_string())
        } else {
            ""
        };
        let env = tail(head(stk));
        if ((hs == "quote") || (hs == "__xa_vec_lit")) {
            xae_t12_sc_walk(tail(stk), smap)
        } else if (hs == "quasiquote") {
            xae_t12_sc_walk(xae_t12_sc_push_list(xae_t12_qq_code(x), env, tail(stk)), smap)
        } else {
            xae_t12_sc_chk_node(x, hs, env, smap);
            xae_t12_sc_walk(xae_t12_sc_push(x, hs, env, tail(stk), smap), smap)
        }
    }
}

/// True for a head that declares something in declaration position: a definition, `trait`, `impl`, macro, `struct`,
/// `data` or `type`.
pub fn xae_t12_decl_hs_p(hs: String) -> bool {
    al_or(
        xae_t12_def_hs_p(hs),
        || (
            (hs == "trait") ||
            (
                (hs == "impl") ||
                (
                    (hs == "defmacro") ||
                    ((hs == "struct") || ((hs == "defstruct") || ((hs == "data") || (hs == "type"))))
                )
            )
        )
    )
}

/// Checks and pushes one form in declaration position: a top-level form, an element of a `progn` / `module` or the form
/// of a `__xa_mod_top` wrapper there, or a member of an `impl` / `trait` body there. Only there does a definition,
/// `struct`, `data`, `type`, `trait` or `impl` head declare anything, opening its header's type parameters
/// (`xae-t12-sc-tps`); in an expression it calls a local of that name, whose arguments are code: `(type (+ 0 p) ...)`
/// read `p` as a type parameter and falsely rejected a spec binder `p`, and `(type (let (((a Even) y)) a))` dropped the
/// `let` from every check. Mirrors the compiler's `xa-ref-hy-push-decl`.
pub fn xae_t12_sc_decl(f: Val, env: Val, stk: Val, smap: Val) -> Val {
    let hs = if (pairp(f) && symbolp(head(f)) && (!head(f).is_none())) {
        string_downcase(head(f).to_string())
    } else {
        ""
    };
    if ((hs == "progn") || (hs == "module")) {
        xae_t12_sc_push_decls(tail(f), env, stk)
    } else if ((hs == "__xa_mod_top") && pairp(tail(f)) && pairp(tail(tail(f)))) {
        cons(vec![nth(2, f), env], stk)
    } else if (!al_truthy(&(xae_t12_decl_hs_p(hs)))) {
        cons(cons(f, env), stk)
    } else {
        let denv = cons(head(env), xae_t12_sc_tps(f, hs, tail(env)));
        xae_t12_sc_chk_decl(f, hs, denv, smap);
        xae_t12_sc_push_decl(f, hs, denv, stk, smap)
    }
}

/// The declaration-scope checks one declaration owes: the types of a definition's parameters and return, of the fields
/// of a `struct` or of every `data` variant, of an alias body and of a `trait`'s required-method signatures
/// (`xae-t12-tp-chk-type`).
pub fn xae_t12_sc_chk_decl(f: Val, hs: String, env: Val, smap: Val) -> Val {
    let tps = tail(env);
    if al_truthy(&(xae_t12_def_hs_p(hs))) {
        xae_t12_sc_chk_sig(xae_t12_nth_or(2, f), xae_t12_tail(3, f), smap, tps, 2)
    } else if ((hs == "struct") || (hs == "defstruct")) {
        xae_t12_sc_chk_fields(xae_defstruct_raw_fields(xae_t12_tail(2, f), tps, smap), smap, tps)
    } else if (hs == "data") {
        xae_t12_sc_chk_variants(xae_t12_tail(2, f), smap, tps)
    } else if ((hs == "type") && (xae_proper_list_len_loop(f, 0) == 3)) {
        xae_t12_tp_chk_type(nth(2, f), smap, tps, 4)
    } else if (hs == "trait") {
        xae_t12_sc_chk_trait(xae_t12_tail(2, f), smap, tps)
    } else {
        true
    }
}

/// Pushes the code of one declaration under the scopes its checks see: a definition's parts (`xae-t12-sc-push-def`), an
/// `impl`'s members as declarations in turn, a `trait`'s members (`xae-t12-sc-push-trait`), a macro body under its
/// parameters, the field specs of a `struct` or of every `data` variant under the field names and `result`, the
/// predicates of a refined alias `(type Name (Base b pred ...))` under its binder, and those of each field spec of a
/// record alias `(type Name (record ...))`, generic or not, under the spec's binder and the alias's type parameters
/// (`xae-t12-sc-push-raw-leaves`): every use expands them, so `(type (R a) (record (:k (i64 p (let (((b (i64 a (> a 0)))
/// p)) t)))))` ran here while the compiler rejected `(R (list i64))`. A generic refined alias's predicates are read by
/// neither tool, and so not walked. Mirrors the compiler's `xa-ref-chk-rec-decls`.
pub fn xae_t12_sc_push_decl(f: Val, hs: String, env: Val, stk: Val, smap: Val) -> Val {
    if al_truthy(&(xae_t12_def_hs_p(hs))) {
        xae_t12_sc_push_def(xae_t12_nth_or(2, f), xae_t12_tail(3, f), env, stk, smap)
    } else if (hs == "impl") {
        xae_t12_sc_push_decls(tail(f), env, stk)
    } else if (hs == "trait") {
        xae_t12_sc_push_trait(xae_t12_tail(2, f), env, stk, smap)
    } else if (hs == "defmacro") {
        xae_t12_sc_push_list(tail(f), xae_t12_sc_env_add(xae_t12_nth_or(2, f), env), stk)
    } else if ((hs == "struct") || (hs == "defstruct")) {
        xae_t12_sc_push_fields(xae_defstruct_raw_fields(xae_t12_tail(2, f), tail(env), smap), env, stk, smap)
    } else if (hs == "data") {
        xae_t12_sc_push_vars(xae_t12_tail(2, f), env, stk, smap)
    } else if (!(xae_proper_list_len_loop(f, 0) == 3)) {
        stk
    } else if al_truthy(&(xae_t15_record_form_p(nth(2, f)))) {
        xae_t12_sc_push_raw_leaves(xae_t12_rec_leaves(vec![nth(2, f)], None), env, stk, smap)
    } else if (symbolp(head(tail(f))) &&
        (!head(tail(f)).is_none()) &&
        al_truthy(&(xae_t12_refine_p(nth(2, f), smap, tail(env))))) {
        xae_t12_sc_push_spec(nth(2, f), env, stk, smap)
    } else {
        stk
    }
}

/// Pushes the predicates of each refinement spec among a record's field types `ts` under `env` plus the spec's binder;
/// a field naming a record alias is left to that alias's own declaration walk.
pub fn xae_t12_sc_push_raw_leaves(ts: Val, env: Val, stk: Val, smap: Val) -> Val {
    if (!pairp(ts)) {
        stk
    } else if al_truthy(&(xae_t12_refine_p(head(ts), smap, tail(env)))) {
        xae_t12_sc_push_raw_leaves(tail(ts), env, xae_t12_sc_push_list(tail(tail(head(ts))), xae_t12_sc_env_put(string_downcase(head(tail(head(ts))).to_string()), env), stk), smap)
    } else {
        xae_t12_sc_push_raw_leaves(tail(ts), env, stk, smap)
    }
}

/// Pushes the sub-forms of one expression node with the scope each sees, as the compiler's `xa-ref-hy-push` does: `let`
/// initializers outside and bodies inside the binders, `let*` initializers under the binders before them, each typed
/// binder's inline spec under the binders its check sees (`xae-t12-sc-push-bnd-specs`), `lambda` parts under its
/// parameters (`xae-t12-sc-push-lam`), `bind` / `mv-let` bodies and variable specs under their variables, `match` /
/// `recv-match` bodies under their binders, `case` bodies (never their keys), and every other sub-form under the node's
/// own scope. A definition, `struct`, `data`, `type` or `trait` head here is a call, whose arguments are code.
pub fn xae_t12_sc_push(x: Val, hs: String, env: Val, stk: Val, smap: Val) -> Val {
    if ((hs == "let") || (hs == "par-let")) {
        xae_t12_sc_push_bnd_specs(xae_t12_nth_or(1, x), env, None, xae_t12_sc_push_inits(xae_t12_nth_or(1, x), env, xae_t12_sc_push_list(xae_t12_tail(2, x), xae_t12_sc_env_add(xae_t12_nth_or(1, x), env), stk)), smap)
    } else if (hs == "let*") {
        xae_t12_sc_push_bnd_specs(xae_t12_nth_or(1, x), env, true, xae_t12_sc_push_seq(xae_t12_nth_or(1, x), env, xae_t12_tail(2, x), stk), smap)
    } else if ((hs == "if-some") || (hs == "when-some")) {
        let bs0 = xae_t12_nth_or(1, x);
        let sbs = (if (pairp(bs0) && symbolp(head(bs0))) { vec![bs0] } else { bs0 });
        let rest = xae_t12_tail(2, x);
        let then_es = (if (hs == "if-some") { (if pairp(rest) { vec![head(rest)] } else { None }) } else { rest });
        let else_es = (if ((hs == "if-some") && pairp(rest)) { tail(rest) } else { None });
        xae_t12_sc_push_bnd_specs(sbs, env, true, xae_t12_sc_push_seq(sbs, env, then_es, xae_t12_sc_push_list(else_es, env, stk)), smap)
    } else if (hs == "lambda") {
        xae_t12_sc_push_lam(xae_t12_nth_or(1, x), xae_t12_tail(2, x), env, stk, smap)
    } else if ((hs == "bind") || (hs == "mv-let")) {
        let benv = xae_t12_sc_env_add(xae_t12_nth_or(1, x), env);
        xae_t12_sc_push_var_specs(xae_t12_nth_or(1, x), benv, cons(cons(xae_t12_nth_or(2, x), env), xae_t12_sc_push_list(xae_t12_tail(3, x), benv, stk)), smap)
    } else if ((hs == "if-match") || (hs == "when-match")) {
        let pat = xae_t12_nth_or(1, x);
        let scrut = xae_t12_nth_or(2, x);
        let rest = xae_t12_tail(3, x);
        let penv = cons(xae_t12_clause_binds(pat, smap, head(env)), tail(env));
        let then_es = (if (hs == "if-match") { (if pairp(rest) { vec![head(rest)] } else { None }) } else { rest });
        let else_es = (if ((hs == "if-match") && pairp(rest)) { tail(rest) } else { None });
        xae_t12e_sc_push_pat_code(
            pat,
            env,
            smap,
            cons(cons(scrut, env), xae_t12_sc_push_list(then_es, penv, xae_t12_sc_push_list(else_es, env, stk)))
        )
    } else if (hs == "match") {
        cons(cons(xae_t12_nth_or(1, x), env), xae_t12_sc_push_cls(xae_t12_tail(2, x), env, stk, smap))
    } else if (hs == "recv-match") {
        xae_t12_sc_push_cls(tail(x), env, stk, smap)
    } else if (hs == "case") {
        cons(cons(xae_t12_nth_or(1, x), env), xae_t12_sc_push_inits(xae_t12_tail(2, x), env, stk))
    } else {
        xae_t12_sc_push_list(x, env, stk)
    }
}

/// Pushes the initializers of a `let` / `par-let` binding list under the outer scope.
pub fn xae_t12_sc_push_inits(bs: Val, env: Val, stk: Val) -> Val {
    if (!pairp(bs)) {
        stk
    } else if pairp(head(bs)) {
        xae_t12_sc_push_inits(tail(bs), env, xae_t12_sc_push_list(tail(head(bs)), env, stk))
    } else {
        xae_t12_sc_push_inits(tail(bs), env, stk)
    }
}

/// Pushes each `let*` initializer under the binders before it, then the body under all of them.
pub fn xae_t12_sc_push_seq(bs: Val, env: Val, body: Val, stk: Val) -> Val {
    if (!pairp(bs)) {
        xae_t12_sc_push_list(body, env, stk)
    } else {
        xae_t12_sc_push_seq(tail(bs), xae_t12_sc_env_add(vec![head(bs)], env), body, (if pairp(head(bs)) { xae_t12_sc_push_list(tail(head(bs)), env, stk) } else { stk }))
    }
}

/// Pushes the inline spec predicates of each typed binding of a `let` / `par-let` (`seq` nil) or `let*` (`seq` t)
/// binding list under the scope its check sees: the outer scope and the binder itself, plus every earlier binder of a
/// `let*`. Left out, a `(let (((w Even) q)) w)` nested in such a spec escaped the hygiene and type-parameter checks.
pub fn xae_t12_sc_push_bnd_specs(bs: Val, env: Val, seq: bool, stk: Val, smap: Val) -> Val {
    if (!pairp(bs)) {
        stk
    } else {
        let benv = xae_t12_sc_env_add(vec![head(bs)], env);
        xae_t12_sc_push_bnd_specs(tail(bs), (if al_truthy(&(seq)) { benv } else { env }), seq, if al_truthy(&(xae_t12_typed_bnd_p(head(bs)))) {
            xae_t12_sc_push_spec(head(tail(head(head(bs)))), benv, stk, smap)
        } else {
            stk
        }, smap)
    }
}

/// Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `env`, which binds
/// every variable.
pub fn xae_t12_sc_push_var_specs(vs: Val, env: Val, stk: Val, smap: Val) -> Val {
    if (!pairp(vs)) {
        stk
    } else if al_truthy(&(xae_t12_typed_var_p(head(vs)))) {
        xae_t12_sc_push_var_specs(tail(vs), env, xae_t12_sc_push_spec(head(tail(head(vs))), env, stk, smap), smap)
    } else {
        xae_t12_sc_push_var_specs(tail(vs), env, stk, smap)
    }
}

/// Pushes a definition's code under the scopes its contracts see: its parameters' inline refinements and its body
/// (each leading `ensures` clause under `result` too) under its parameters, and its `->` return refinement under those
/// plus `result` (`xae-t12-sc-push-ret`). `rest` is everything after the parameter list; a capability clause between the
/// return and the body is skipped as `xa-split-defun-sig` skips it, or the `ensures` behind `!io` lost `result`.
pub fn xae_t12_sc_push_def(ps: Val, rest: Val, env: Val, stk: Val, smap: Val) -> Val {
    let penv = xae_t12_sc_env_add(ps, env);
    let s1 = xae_t12_sc_push_specs(ps, penv, stk, smap);
    let s2 = if al_truthy(&(xae_t12_arrow_p(rest))) {
        xae_t12_sc_push_ret(head(tail(rest)), penv, None, s1, smap)
    } else {
        s1
    };
    xae_t12_sc_push_body(xae_t12_skip_cap((if al_truthy(&(xae_t12_arrow_p(rest))) { tail(tail(rest)) } else { rest }), true), penv, s2)
}

/// Pushes a `lambda`'s code under the scopes the compiler's lowering gives it (`xa-ref-hy-push-lam`): its parameters'
/// inline refinements and its body under its parameters, its return refinement under those plus the guard's `__xa_lrr`.
/// A lambda carries no contract clauses, so a leading `(ensures ...)` in its body is a call, under no `result`.
pub fn xae_t12_sc_push_lam(ps: Val, rest: Val, env: Val, stk: Val, smap: Val) -> Val {
    let penv = xae_t12_sc_env_add(ps, env);
    let s1 = xae_t12_sc_push_specs(ps, penv, stk, smap);
    let s2 = if al_truthy(&(xae_t12_arrow_p(rest))) {
        xae_t12_sc_push_ret(head(tail(rest)), xae_t12_sc_env_put("__xa_lrr", penv), true, s1, smap)
    } else {
        s1
    };
    xae_t12_sc_push_list(xae_t12_skip_cap((if al_truthy(&(xae_t12_arrow_p(rest))) { tail(tail(rest)) } else { rest }), true), penv, s2)
}

/// A definition, `lambda` or required-method tail after its `->` return with a leading capability clause (`!io`,
/// `(!io !fs)`) dropped. A definition or `lambda` (`more`) has one only when another form follows it, as
/// `xa-defun-split-cap` reads it; a required method has no body, so its clause may end the tail (`xa-ref-sig-parts`).
pub fn xae_t12_skip_cap(xs: Val, more: bool) -> Val {
    if (pairp(xs) &&
        al_truthy(&(xae_trait_cap_form_p(head(xs)))) &&
        ((!al_truthy(&(more))) || pairp(tail(xs)))) {
        tail(xs)
    } else {
        xs
    }
}

/// Pushes the code of a `->` return annotation as the compiler reads it after desugaring (`xa-ref-hy-push-ret`): each
/// slot spec of a definition's `(values ...)` return, an inline spec read through any `(? ...)` and an inline record's,
/// record alias's, container's or container alias's specs (`xae-t12-sc-push-spec`) under `env` plus `result` for a
/// definition, whose `ensures` binds it, or `env` alone for a `lambda`; and both halves of a two-element `(T pred)`
/// return, `pred` under `env` plus `result` and the spec of `T` under the scope its half of the check sees, which
/// `xa-ref-rw-ret` and `xa-ref-lam-ret-pred` conjoin (left out, a nested refined `let` there escaped the hygiene and
/// type-parameter checks). A one-field `(record (:k T))` is no `(T pred)`, and neither is a `(vec E)`: a `(map K V)`,
/// `(? (vec E))` or `(vec E N)` return was never walked, so a refined `let` in its element spec called a parameter
/// `even-p` here.
pub fn xae_t12_sc_push_ret(rawret: Val, env: Val, lam: bool, stk: Val, smap: Val) -> Val {
    let u = xae_t12_unwrap_opt(rawret);
    let renv = (if al_truthy(&(lam)) { env } else { xae_t12_sc_env_put("result", env) });
    if ((!al_truthy(&(lam))) && al_truthy(&(xae_t12_values_type_p(rawret)))) {
        xae_t12_sc_push_slots(tail(rawret), renv, stk, smap)
    } else if (al_truthy(&(xae_t12_refine_p(u, smap, tail(env)))) ||
        al_truthy(&(xae_t15_record_form_p(u))) ||
        (!(xae_t12_recal_name(u, smap, tail(env)) == "")) ||
        (!(xae_t12_ctral_name(u, smap, tail(env)) == "")) ||
        pairp(xae_t12_ctr_elems(u, smap))) {
        xae_t12_sc_push_spec(u, renv, stk, smap)
    } else if ((!al_truthy(&(xae_t12_opt_type_p(rawret)))) &&
        pairp(rawret) &&
        (xae_proper_list_len_loop(rawret, 0) == 2)) {
        cons(
            cons(head(tail(rawret)), xae_t12_sc_env_put("result", env)),
            xae_t12_sc_push_spec(head(rawret), renv, stk, smap)
        )
    } else {
        stk
    }
}

/// Pushes the spec predicates of every slot of a `(values T0 T1 ...)` return under `env`.
pub fn xae_t12_sc_push_slots(slots: Val, env: Val, stk: Val, smap: Val) -> Val {
    if (!pairp(slots)) {
        stk
    } else {
        xae_t12_sc_push_slots(tail(slots), env, xae_t12_sc_push_spec(head(slots), env, stk, smap), smap)
    }
}

/// Pushes the predicates of an inline refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper,
/// under `env` plus its binder, and those of every field spec of an inline record (`xae-t12-rec-leaves`), of the record
/// a record alias or the container a container alias names (`xae-t12-sc-push-recal`) or of every element and key spec
/// of a container (`xae-t12-ctr-elems`) under `env`; any other annotation holds no code. Mirrors
/// `xa-ref-hy-push-spec`: stopping at a record let a nested `(let (((a Even) p)) ...)` in a `(record (:port (i64 p ...)))`
/// field call a local `even-p`, or name a type parameter, and stopping at a container alias did the same for its
/// element specs.
pub fn xae_t12_sc_push_spec(texpr: Val, env: Val, stk: Val, smap: Val) -> Val {
    let u = xae_t12_unwrap_opt(texpr);
    if al_truthy(&(xae_t12_refine_p(u, smap, tail(env)))) {
        xae_t12_sc_push_list(tail(tail(u)), xae_t12_sc_env_put(string_downcase(head(tail(u)).to_string()), env), stk)
    } else if al_truthy(&(xae_t15_record_form_p(u))) {
        xae_t12_sc_push_leaves(xae_t12_rec_leaves(vec![u], None), env, stk, smap)
    } else if ((!(xae_t12_recal_name(u, smap, tail(env)) == "")) ||
        (!(xae_t12_ctral_name(u, smap, tail(env)) == ""))) {
        xae_t12_sc_push_recal(vec![u], HashMap::new(), env, stk, smap, 0)
    } else if pairp(xae_t12_ctr_elems(u, smap)) {
        xae_t12_sc_push_leaves(xae_t12_ctr_elems(u, smap), env, stk, smap)
    } else {
        stk
    }
}

/// Pushes the spec code of the record a record alias names or the container a container alias names, as written
/// (`xae-t12-recal-rhs`, `xae-t12-ctral-rhs`): a binder typed with the alias has those specs checked at its own site, so a
/// refined `let`, `bind` or `lambda` nested in them takes the hygiene and type-parameter checks there; `(let (((a Even)
/// p)) ...)` in such a spec called a parameter `even-p` of the definition whose binder the alias typed. Nested inline
/// records and container key and element types are read in turn (`xae-t12-type-kids`), so a spec inside `(:v (vec (i64 p
/// ...)))` is walked too, and a record or container alias found there is expanded, each once (at most 512 steps).
/// Mirrors the compiler's `xa-ref-hy-push-recal`.
pub fn xae_t12_sc_push_recal(todo: Val, seen: Val, env: Val, stk: Val, smap: Val, n: i64) -> Val {
    if ((!pairp(todo)) || (n > 512)) {
        stk
    } else {
        let u = xae_t12_unwrap_opt(head(todo));
        let nm = xae_t12_recal_name(u, smap, tail(env));
        let cn = (if (nm == "") { xae_t12_ctral_name(u, smap, tail(env)) } else { "" });
        let al = (if (nm == "") { cn } else { nm });
        if ((!(nm == "")) && (!seen.contains_key(nm))) {
            xae_t12_sc_push_recal(append(xae_t12_rec_leaves(vec![xae_t12_recal_rhs(nm, smap, 0)], None), tail(todo)), map_put(seen, nm, true), env, stk, smap, al_wrap((n + 1)))
        } else if ((!(cn == "")) && (!seen.contains_key(cn))) {
            xae_t12_sc_push_recal(cons(xae_t12_ctral_rhs(cn, smap, 0), tail(todo)), map_put(seen, cn, true), env, stk, smap, al_wrap((n + 1)))
        } else if (!(al == "")) {
            xae_t12_sc_push_recal(tail(todo), seen, env, stk, smap, al_wrap((n + 1)))
        } else if al_truthy(&(xae_t12_refine_p(u, smap, tail(env)))) {
            xae_t12_sc_push_recal(tail(todo), seen, env, xae_t12_sc_push_list(tail(tail(u)), xae_t12_sc_env_put(string_downcase(head(tail(u)).to_string()), env), stk), smap, al_wrap((n + 1)))
        } else {
            xae_t12_sc_push_recal(append(xae_t12_type_kids(u, smap), tail(todo)), seen, env, stk, smap, al_wrap((n + 1)))
        }
    }
}

/// `xae-t12-sc-push-spec` over the field types of a record (`xae-t12-rec-leaves`), none of them a record.
pub fn xae_t12_sc_push_leaves(ts: Val, env: Val, stk: Val, smap: Val) -> Val {
    if (!pairp(ts)) {
        stk
    } else {
        xae_t12_sc_push_leaves(tail(ts), env, xae_t12_sc_push_spec(head(ts), env, stk, smap), smap)
    }
}

/// Pushes the inline refinements of a parameter or field spec list under `env`: each type annotation's spec predicates
/// and each `(x T pred)` predicate slot. Mirrors `xa-ref-hy-push-specs`.
pub fn xae_t12_sc_push_specs(ps: Val, env: Val, stk: Val, smap: Val) -> Val {
    if (!pairp(ps)) {
        stk
    } else if (pairp(head(ps)) && pairp(tail(head(ps)))) {
        xae_t12_sc_push_specs(tail(ps), env, xae_t12_sc_push_list(tail(tail(head(ps))), env, xae_t12_sc_push_spec(head(tail(head(ps))), env, stk, smap)), smap)
    } else {
        xae_t12_sc_push_specs(tail(ps), env, stk, smap)
    }
}

/// Pushes a `struct` or ADT variant's field specs under the scope its generated helpers check them in: every field name
/// and `result`, on top of `env`.
pub fn xae_t12_sc_push_fields(fs: Val, env: Val, stk: Val, smap: Val) -> Val {
    xae_t12_sc_push_specs(fs, xae_t12_sc_env_put("result", xae_t12_sc_env_add(fs, env)), stk, smap)
}

/// Pushes the field specs of every `data` variant, each under its own field names (`xae-t12-sc-push-fields`).
pub fn xae_t12_sc_push_vars(vs: Val, env: Val, stk: Val, smap: Val) -> Val {
    if (!pairp(vs)) {
        stk
    } else if pairp(head(vs)) {
        xae_t12_sc_push_vars(tail(vs), env, xae_t12_sc_push_fields(xae_rewrite_fields_type_promote(tail(head(vs)), smap, tail(env), None), env, stk, smap), smap)
    } else {
        xae_t12_sc_push_vars(tail(vs), env, stk, smap)
    }
}

/// Pushes a body: each leading `requires` / `ensures` / `decreases` clause (never the last form) under `env`, an
/// `ensures` one under `env` plus `result`, then the remaining forms under `env`.
pub fn xae_t12_sc_push_body(body: Val, env: Val, stk: Val) -> Val {
    if (pairp(body) &&
        pairp(tail(body)) &&
        pairp(head(body)) &&
        symbolp(head(head(body))) &&
        (!head(head(body)).is_none()) &&
        al_truthy(&({
            let h = string_downcase(head(head(body)).to_string());
            ((h == "requires") || ((h == "ensures") || (h == "decreases")))
        }))) {
        xae_t12_sc_push_body(tail(body), env, xae_t12_sc_push_list(tail(head(body)), if (string_downcase(head(head(body)).to_string()) == "ensures") {
            cons(map_put(head(env), "result", true), tail(env))
        } else {
            env
        }, stk))
    } else {
        xae_t12_sc_push_list(body, env, stk)
    }
}

/// Pushes `match` / `recv-match` clauses: a guard and body under the variables the pattern binds, an `(:after ms)`
/// timeout clause under the outer scope. The pattern itself is data.
pub fn xae_t12_sc_push_cls(cls: Val, env: Val, stk: Val, smap: Val) -> Val {
    if (!pairp(cls)) {
        stk
    } else if (!pairp(head(cls))) {
        xae_t12_sc_push_cls(tail(cls), env, stk, smap)
    } else if al_truthy(&(xae_t12_recv_after_p(head(head(cls))))) {
        xae_t12_sc_push_cls(tail(cls), env, xae_t12_sc_push_list(head(cls), env, stk), smap)
    } else {
        xae_t12_sc_push_cls(tail(cls), env, xae_t12e_sc_push_pat_code(
            head(head(cls)),
            env,
            smap,
            xae_t12_sc_push_list(tail(head(cls)), cons(xae_t12_clause_binds(head(head(cls)), smap, head(env)), tail(env)), stk)
        ), smap)
    }
}

/// Pushes a trait's members: a default `(def m ...)` as a declaration of its own and a required method's code
/// (`xae-t12-sc-push-sig`), skipping a `:super <spec>` clause.
pub fn xae_t12_sc_push_trait(ms: Val, env: Val, stk: Val, smap: Val) -> Val {
    if (!pairp(ms)) {
        stk
    } else if (symbolp(head(ms)) &&
        (!head(ms).is_none()) &&
        (string_downcase(head(ms).to_string()) == ":super")) {
        xae_t12_sc_push_trait(xae_t12_tail(2, ms), env, stk, smap)
    } else if al_truthy(&(xae_t12_req_method_p(head(ms)))) {
        xae_t12_sc_push_trait(tail(ms), env, xae_t12_sc_push_sig(head(ms), env, stk, smap), smap)
    } else {
        xae_t12_sc_push_trait(tail(ms), env, cons(vec![head(ms), env], stk), smap)
    }
}

/// Pushes a required trait method's code under the scopes of the impls it is carried onto: its parameters' inline
/// refinements and its contract clauses under its parameters (`ensures` under `result` too), and its return refinement
/// under those plus `result`. Mirrors the compiler's `xa-ref-hy-push-sig`, which skips a capability clause before the
/// contracts (`xa-ref-sig-parts`): read as a body form, `!io` ended the clause walk and left `result` out of `ensures`.
pub fn xae_t12_sc_push_sig(m: Val, env: Val, stk: Val, smap: Val) -> Val {
    let penv = xae_t12_sc_env_add(head(tail(m)), env);
    let s1 = xae_t12_sc_push_specs(head(tail(m)), penv, stk, smap);
    let s2 = xae_t12_sc_push_ret(nth(3, m), penv, None, s1, smap);
    xae_t12_sc_push_body(append(xae_t12_skip_cap(xae_t12_tail(4, m), None), vec![true]), penv, s2)
}

/// The declaration-scope checks one walked expression node owes: the parameter and return types of a `lambda` and the
/// type and hygiene of every refined typed binder (`xae-t12-tp-chk-type`, `xae-t12-sc-chk-bnd`).
pub fn xae_t12_sc_chk_node(x: Val, hs: String, env: Val, smap: Val) -> Val {
    let tps = tail(env);
    if (hs == "lambda") {
        let ps = xae_t12_nth_or(1, x);
        let rest = xae_t12_tail(2, x);
        let locals = xae_t12_fv_add_names(ps, head(env));
        xae_t12_sc_chk_sig(ps, rest, smap, tps, 3);
        xae_t12_hy_chk_binders(ps, locals, smap, tps, "lambda");
        if al_truthy(&(xae_t12_arrow_p(rest))) {
            xae_t12_hy_chk_ret(head(tail(rest)), map_put(locals, "__xa_lrr", true), smap, tps, "lambda")
        } else {
            true
        }
    } else if ((hs == "let") || (hs == "par-let")) {
        xae_t12_sc_chk_let(xae_t12_nth_or(1, x), hs, head(env), smap, tps)
    } else if (hs == "let*") {
        xae_t12_sc_chk_seq(xae_t12_nth_or(1, x), head(env), smap, tps)
    } else if ((hs == "if-some") || (hs == "when-some")) {
        let bs = xae_t12_nth_or(1, x);
        if (pairp(bs) && pairp(head(bs))) {
            xae_t12_sc_chk_seq(bs, head(env), smap, tps)
        } else {
            true
        }
    } else if ((hs == "bind") || (hs == "mv-let")) {
        xae_t12_sc_chk_vars(xae_t12_nth_or(1, x), hs, xae_t12_fv_add_names(xae_t12_nth_or(1, x), head(env)), smap, tps)
    } else {
        true
    }
}

/// Checks the parameter types and the `->` return type of one `lambda` (`rmode` 3) or definition (`rmode` 2) signature.
pub fn xae_t12_sc_chk_sig(ps: Val, rest: Val, smap: Val, tps: Val, rmode: i64) -> Val {
    xae_t12_sc_chk_fields(ps, smap, tps);
    if al_truthy(&(xae_t12_arrow_p(rest))) {
        xae_t12_tp_chk_type(head(tail(rest)), smap, tps, rmode)
    } else {
        true
    }
}

/// Checks the type of every `(name T ...)` parameter or field spec of a list.
pub fn xae_t12_sc_chk_fields(fs: Val, smap: Val, tps: Val) -> Val {
    if (!pairp(fs)) {
        true
    } else if (pairp(head(fs)) && pairp(tail(head(fs)))) {
        xae_t12_tp_chk_type(head(tail(head(fs))), smap, tps, 1);
        xae_t12_sc_chk_fields(tail(fs), smap, tps)
    } else {
        xae_t12_sc_chk_fields(tail(fs), smap, tps)
    }
}

/// Checks the field types of every variant of a `data` declaration.
pub fn xae_t12_sc_chk_variants(vs: Val, smap: Val, tps: Val) -> Val {
    if (!pairp(vs)) {
        true
    } else if pairp(head(vs)) {
        xae_t12_sc_chk_fields(xae_rewrite_fields_type_promote(tail(head(vs)), smap, tps, None), smap, tps);
        xae_t12_sc_chk_variants(tail(vs), smap, tps)
    } else {
        xae_t12_sc_chk_variants(tail(vs), smap, tps)
    }
}

/// Checks the parameter and return types of every required method of a trait body.
pub fn xae_t12_sc_chk_trait(ms: Val, smap: Val, tps: Val) -> Val {
    if (!pairp(ms)) {
        true
    } else if al_truthy(&(xae_t12_req_method_p(head(ms)))) {
        xae_t12_sc_chk_fields(head(tail(head(ms))), smap, tps);
        xae_t12_tp_chk_type(nth(3, head(ms)), smap, tps, 2);
        xae_t12_sc_chk_trait(tail(ms), smap, tps)
    } else {
        xae_t12_sc_chk_trait(tail(ms), smap, tps)
    }
}

/// True for a typed binder `(name T)` of a `let` binding or a `bind` / `mv-let` variable list.
pub fn xae_t12_typed_var_p(v: Val) -> bool {
    (
        pairp(v) &&
        (symbolp(head(v)) && ((!head(v).is_none()) && (pairp(tail(v)) && tail(tail(v)).is_none())))
    )
}

/// Checks one typed binder `(name T)` of form `hs`: its type's scope, and its alias-contributed predicates against
/// `locals`, the binders in scope where its contract check runs.
pub fn xae_t12_sc_chk_bnd(v: Val, hs: String, locals: Val, smap: Val, tps: Val) -> Val {
    xae_t12_tp_chk_type(head(tail(v)), smap, tps, 1);
    xae_t12_hy_chk(xae_t12_alias_part(head(tail(v)), smap, tps, head(v), None), locals, smap, concat(hs, " binder ", string_downcase(head(v).to_string())))
}

/// Checks a parallel `let` / `par-let`: each typed binding under the outer scope `locals` and the binder itself, the
/// scope its check sees, never a sibling's.
pub fn xae_t12_sc_chk_let(bs: Val, hs: String, locals: Val, smap: Val, tps: Val) -> Val {
    if (!pairp(bs)) {
        true
    } else if (pairp(head(bs)) && al_truthy(&(xae_t12_typed_var_p(head(head(bs)))))) {
        xae_t12_sc_chk_bnd(head(head(bs)), hs, map_put(locals, string_downcase(head(head(head(bs))).to_string()), true), smap, tps);
        xae_t12_sc_chk_let(tail(bs), hs, locals, smap, tps)
    } else {
        xae_t12_sc_chk_let(tail(bs), hs, locals, smap, tps)
    }
}

/// Checks a `let*`: each typed binding under the outer scope, every earlier binder and itself.
pub fn xae_t12_sc_chk_seq(bs: Val, locals: Val, smap: Val, tps: Val) -> Val {
    if (!pairp(bs)) {
        true
    } else {
        let nl = xae_t12_fv_add_names(vec![head(bs)], locals);
        if (pairp(head(bs)) && al_truthy(&(xae_t12_typed_var_p(head(head(bs)))))) {
            xae_t12_sc_chk_bnd(head(head(bs)), "let*", nl, smap, tps);
        } else {
            true;
        }
        xae_t12_sc_chk_seq(tail(bs), nl, smap, tps)
    }
}

/// Checks a `bind` / `mv-let` variable list: every typed variable under `locals`, which binds all of them.
pub fn xae_t12_sc_chk_vars(vs: Val, hs: String, locals: Val, smap: Val, tps: Val) -> Val {
    if (!pairp(vs)) {
        true
    } else if al_truthy(&(xae_t12_typed_var_p(head(vs)))) {
        xae_t12_sc_chk_bnd(head(vs), hs, locals, smap, tps);
        xae_t12_sc_chk_vars(tail(vs), hs, locals, smap, tps)
    } else {
        xae_t12_sc_chk_vars(tail(vs), hs, locals, smap, tps)
    }
}

/// First symbol of a tree that the module privacy map marks private, as its `(name . module)` hit, or nil. A vector, the
/// reader's `#(...)` (a quasiquote's vector template holes included), is searched element by element.
pub fn xae_t12_priv_hit(stk: Val, privmap: Val) -> Val {
    if (!pairp(stk)) {
        None
    } else {
        let x = head(stk);
        if pairp(x) {
            xae_t12_priv_hit(cons(head(x), cons(tail(x), tail(stk))), privmap)
        } else if vecp(x) {
            xae_t12_priv_hit(xae_t12_vec_onto(x, al_wrap((x.len() - 1)), tail(stk)), privmap)
        } else if (symbolp(x) &&
            (!x.is_none()) &&
            (!((xae_mod_priv_hit(string_downcase(x.to_string()), privmap)).is_none()))) {
            xae_mod_priv_hit(string_downcase(x.to_string()), privmap)
        } else {
            xae_t12_priv_hit(tail(stk), privmap)
        }
    }
}

/// Pushes the elements of vector `v`, from index `i` down, onto a worklist.
pub fn xae_t12_vec_onto(v: Val, i: i64, stk: Val) -> Val {
    if (i < 0) {
        stk
    } else {
        xae_t12_vec_onto(v, al_wrap((i - 1)), cons(al_at(v, i), stk))
    }
}

/// Rejects an exported refined alias whose expanded predicate reaches a name its module keeps private: the predicate
/// is expanded at every use site, and code outside the module may not name a non-exported symbol, so exporting `Even`
/// over a `def-` helper `even-p` left `geo/Even` unusable everywhere outside `geo`. An exported record alias, generic or
/// not, takes the same check over the field specs its uses expand (`xae-t12-rec-reach`): over a private `pos-p`, `(type
/// Cfg (record (:port (i64 p (pos-p p)))))` ran here while every single-unit compiled build failed at the use; an exported
/// container alias takes it over its element specs, as a record's container fields do. Mirrors the compiler's
/// `xa-ref-chk-exported`.
pub fn xae_t12_chk_exported(forms: Val, smap: Val, privmap: Val) -> Val {
    if (!pairp(forms)) {
        true
    } else {
        let f = head(forms);
        let ty = (
            pairp(f) &&
            (
                symbolp(head(f)) &&
                (
                    (!head(f).is_none()) &&
                    ((string_downcase(head(f).to_string()) == "type") && (xae_proper_list_len_loop(f, 0) == 3))
                )
            )
        );
        let rec = (if al_truthy(&(ty)) { xae_t15_record_form_p(nth(2, f)) } else { None });
        let hdr = (if al_truthy(&(ty)) { head(tail(f)) } else { None });
        let ctr = if al_truthy(&(ty)) {
            ((!al_truthy(&(rec))) && (!(xae_t12_ctral_name(hdr, smap, HashMap::new()) == "")))
        } else {
            None
        };
        let nm = (if (al_truthy(&(ty)) && symbolp(hdr) && (!hdr.is_none())) { string_downcase(hdr.to_string()) } else { (if (al_truthy(&(rec)) && pairp(hdr) && symbolp(head(hdr)) && (!head(hdr).is_none())) { string_downcase(head(hdr).to_string()) } else { "" }) });
        let pub_ = ((string_find(nm, "/", 0) >= 0) && (xae_mod_priv_hit(nm, privmap)).is_none());
        let r = if (al_truthy(&(pub_)) && (!al_truthy(&(rec)))) {
            xae_t12_refine_of(hdr, smap, HashMap::new())
        } else {
            None
        };
        let hit = (if (!al_truthy(&(pub_))) { None } else { (if (al_truthy(&(rec)) || al_truthy(&(ctr))) { xae_t12_priv_hit(xae_t12_rec_reach(vec![nth(2, f)], HashMap::new(), smap, (if pairp(hdr) { xae_tparam_set(tail(hdr), HashMap::new()) } else { HashMap::new() }), None, 0), privmap) } else { (if r.is_none() { None } else { xae_t12_priv_hit(vec![tail(r)], privmap) }) }) });
        if hit.is_none() {
            xae_t12_chk_exported(tail(forms), smap, privmap)
        } else {
            let pn = head(hit);
            let sl = xae_mod_last_slash(pn, 0, -1);
            let mem = if (sl < 0) {
                pn
            } else {
                (&pn[al_wrap((sl + 1))..pn.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            };
            xae_raise(concat("Module error: exported refined type alias ", nm, " calls private symbol ", mem, " of module ", tail(hit), "; export ", mem, " or keep the alias private"))
        }
    }
}

/// The code a record or container type's check expands, as a list of predicate lists: each refinement spec's and refined
/// alias field or element type's predicates (`xae-t12-refine-of`, its alias chain included) and those of every record
/// alias (`xae-t12-recal-rhs`) and container alias (`xae-t12-ctral-rhs`) a field or element names, each alias expanded
/// once (at most 512 steps); a container's key and element types are read in turn. Mirrors the compiler's
/// `xa-ref-rec-reach`.
pub fn xae_t12_rec_reach(todo: Val, seen: Val, smap: Val, tpset: Val, acc: Val, n: i64) -> Val {
    if ((!pairp(todo)) || (n > 512)) {
        acc
    } else {
        let u = xae_t12_unwrap_opt(head(todo));
        let nm = xae_t12_recal_name(u, smap, tpset);
        let cn = (if (nm == "") { xae_t12_ctral_name(u, smap, tpset) } else { "" });
        let al = (if (nm == "") { cn } else { nm });
        if (al_truthy(&(xae_t15_record_form_p(u))) || pairp(xae_t12_ctr_elems(u, smap))) {
            xae_t12_rec_reach(append(xae_t12_type_kids(u, smap), tail(todo)), seen, smap, tpset, acc, al_wrap((n + 1)))
        } else if ((!(al == "")) && seen.contains_key(al)) {
            xae_t12_rec_reach(tail(todo), seen, smap, tpset, acc, al_wrap((n + 1)))
        } else if (!(nm == "")) {
            xae_t12_rec_reach(append(xae_t12_rec_leaves(vec![xae_t12_recal_rhs(nm, smap, 0)], None), tail(todo)), map_put(seen, nm, true), smap, tpset, acc, al_wrap((n + 1)))
        } else if (!(cn == "")) {
            xae_t12_rec_reach(cons(xae_t12_ctral_rhs(cn, smap, 0), tail(todo)), map_put(seen, cn, true), smap, tpset, acc, al_wrap((n + 1)))
        } else {
            let r = xae_t12_refine_of(u, smap, tpset);
            xae_t12_rec_reach(tail(todo), seen, smap, tpset, (if r.is_none() { acc } else { cons(tail(r), acc) }), al_wrap((n + 1)))
        }
    }
}

/// Lowercase name of the record alias `u` names, plain `Cfg` or applied `(Cfg i64)` (`xae-t12-recal-rhs`), or ""; a type
/// parameter of `tpset` names no alias. Mirrors the compiler's `xa-ref-recal-name`.
pub fn xae_t12_recal_name(u: Val, smap: Val, tpset: Val) -> String {
    let h = (if (symbolp(u) && (!u.is_none())) { u } else { (if (pairp(u) &&
        al_truthy(&(xae_case_proper_p(u))) &&
        symbolp(head(u)) &&
        (!head(u).is_none()) &&
        (!al_truthy(&(xae_t15_record_form_p(u))))) { head(u) } else { None }) });
    let s = (if h.is_none() { "" } else { string_downcase(h.to_string()) });
    if ((s == "") || tpset.contains_key(s) || (xae_t12_recal_rhs(s, smap, 0)).is_none()) {
        ""
    } else {
        s
    }
}

/// The record form alias `nm` declares, followed through plain and (for 0-arity aliases) nullable alias chains (16 hops)
/// and as written, or nil.
pub fn xae_t12_recal_rhs(nm: String, smap: Val, n: i64) -> Val {
    let arec = (if (n > 16) { None } else { xae_lookup_alias(nm, smap) });
    if arec.is_none() {
        None
    } else {
        let rhs = al_at(arec, 1);
        let u = (if (al_at(arec, 0)).is_none() { xae_t12_unwrap_opt(rhs) } else { rhs });
        if al_truthy(&(xae_t15_record_form_p(u))) {
            u
        } else if (symbolp(u) && (!u.is_none())) {
            xae_t12_recal_rhs(string_downcase(u.to_string()), smap, al_wrap((n + 1)))
        } else {
            None
        }
    }
}

/// Lowercase name of the container alias `u` names (`xae-t12-ctral-rhs`), or ""; a type parameter of `tpset` names no
/// alias. Mirrors the compiler's `xa-ref-ctral-name`.
pub fn xae_t12_ctral_name(u: Val, smap: Val, tpset: Val) -> String {
    let s = (if (symbolp(u) && (!u.is_none())) { string_downcase(u.to_string()) } else { "" });
    if ((s == "") || tpset.contains_key(s) || (xae_t12_ctral_rhs(s, smap, 0)).is_none()) {
        ""
    } else {
        s
    }
}

/// The container or nullable `(? T)` form the non-generic alias `nm` declares (`xae-t12-ctr-form-p`), followed through
/// plain and nullable alias chains (16 hops) and as written, or nil: the targets of the compiler's container alias table.
pub fn xae_t12_ctral_rhs(nm: String, smap: Val, n: i64) -> Val {
    let arec = (if (n > 16) { None } else { xae_lookup_alias(nm, smap) });
    if (arec.is_none() || (!((al_at(arec, 0)).is_none()))) {
        None
    } else {
        let u = xae_t12_unwrap_opt(al_at(arec, 1));
        if al_truthy(&(xae_t12_ctr_form_p(al_at(arec, 1), smap))) {
            al_at(arec, 1)
        } else if (symbolp(u) && (!u.is_none())) {
            xae_t12_ctral_rhs(string_downcase(u.to_string()), smap, al_wrap((n + 1)))
        } else {
            None
        }
    }
}

/// Qualifies a refinement spec annotation written inside lexical scope `lex`: the base as a type, and every predicate
/// as an expression with `lex` and the binder in scope, so a predicate calling a module helper names it qualified
/// while a parameter or local of the same name stays the local.
pub fn xae_t12_mod_rw_rtype(texpr: Val, tpset: Val, env: Val, lex: Val) -> Val {
    cons(
        xae_mod_rw_type(head(texpr), tpset, env),
        cons(
            head(tail(texpr)),
            xae_mod_rw_exprs(
                tail(tail(texpr)),
                map_put(lex, string_downcase(head(tail(texpr)).to_string()), true),
                env
            )
        )
    )
}

/// `xae-mod-rw-type` for an annotation inside lexical scope `lex` (parameters, enclosing locals). A refinement spec is
/// read through the `(? T)` and `(values T ...)` wrappers the checks read it through, through the field types of a
/// `(record ...)` (`xae-t15-mod-rw-record`) and through a container's key and element types (`xae-t12-mod-ctr-p`), keeping
/// `lex`: `xae-mod-rw-type` rewrote a spec there with an empty scope, so a parameter `lim` read by `(? (i64 p (funcall lim
/// p)))` became the module helper `m/lim`, and `(vec (i64 p (pos-p p)))` called a top-level `pos-p` instead of the
/// module's own. Mirrors the compiler's `xa-mod-rw-type-lex`.
pub fn xae_mod_rw_type_lex(texpr: Val, tpset: Val, env: Val, lex: Val) -> Val {
    if al_truthy(&(xae_t21a_ntbase_p(texpr))) {
        vec![xae_t21a_ntbase_tag, xae_mod_rw_type_lex(head(tail(texpr)), tpset, env, lex)]
    } else if al_truthy(&(xae_t12_wrap_type_p(texpr))) {
        cons(head(texpr), xae_mod_rw_wrap_types(tail(texpr), tpset, env, lex, None))
    } else if al_truthy(&(xae_t15_record_form_p(texpr))) {
        xae_t15_mod_rw_record(texpr, tpset, env, lex)
    } else if al_truthy(&(xae_t12_mod_ctr_p(texpr, tpset, env))) {
        cons(
            xae_mod_rw_type(head(texpr), tpset, env),
            xae_mod_rw_wrap_types(tail(texpr), tpset, env, lex, None)
        )
    } else if (al_truthy(&(xae_t12_refine_shape_p(texpr))) &&
        al_truthy(&(xae_t12_mod_refine_base_p(head(texpr), tpset, env)))) {
        xae_t12_mod_rw_rtype(texpr, tpset, env, lex)
    } else {
        xae_mod_rw_type(texpr, tpset, env)
    }
}

/// True for a container annotation whose key and element types may carry refinement specs: a `list`, `vec`, `vector`,
/// `pvec` or `map` form, unique or length-indexed (`xae-t12-ctr-elems`), whose head names neither a type parameter nor a
/// type the module rewrite env sees. Mirrors the compiler's `xa-mod-ctr-type-p`.
pub fn xae_t12_mod_ctr_p(texpr: Val, tpset: Val, env: Val) -> bool {
    if pairp(texpr) {
        if al_truthy(&(xae_case_proper_p(texpr))) {
            if symbolp(head(texpr)) {
                if (!head(texpr).is_none()) {
                    {
                        let h = string_downcase(head(texpr).to_string());
                        let n = xae_proper_list_len_loop(texpr, 0);
                        if al_truthy(&(if ((n == 2) &&
                                    ((h == "list") || (h == "vec") || (h == "vector") || (h == "pvec") || (h == "!vec"))) {
                                true
                            } else {
                                al_or(
                                    if (n == 3) {
                                        if ((h == "vec") || (h == "vector") || (h == "!vec")) {
                                            xae_t12_len_idx_p(nth(2, texpr))
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    },
                                    || ((n == 3) && ((h == "map") || (h == "!map")))
                                )
                            })) {
                            (
                                (!tpset.contains_key(h)) &&
                                (xae_mod_lookup_type_arity(
                                    h,
                                    map_merge(al_vec_get_or(env, 12, HashMap::new()), xae_mod_all_types_map(env)),
                                    al_at(env, 5),
                                    al_at(env, 6)
                                )).is_none()
                            )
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
        } else {
            None
        }
    } else {
        None
    }
}

/// True for a container annotation the module rewriter reads (`xae-t12-mod-ctr-p`) whose key or element types reach an
/// inline refinement spec through `(? T)` wrappers, inline record fields and nested containers: `-> (vec (i64 p (> p (len
/// result))))` is that container type, its spec reading `result`, while `-> (vec (non-empty result))` stays a `(T pred)`
/// return. Mirrors the compiler's `xa-mod-ctr-spec-p`.
pub fn xae_t12_mod_ctr_spec_p(texpr: Val, tpset: Val, env: Val) -> bool {
    if al_truthy(&(xae_t12_mod_ctr_p(texpr, tpset, env))) {
        xae_t12_mod_spec_leaf_p(tail(texpr), tpset, env, 0)
    } else {
        None
    }
}

/// Worklist worker of `xae-t12-mod-ctr-spec-p` over the types on `stk`, bounded by a node budget (false past it).
pub fn xae_t12_mod_spec_leaf_p(stk: Val, tpset: Val, env: Val, n: i64) -> bool {
    if ((!pairp(stk)) || (n > 4096)) {
        None
    } else {
        let u = xae_t12_unwrap_opt(head(stk));
        if (al_truthy(&(xae_t12_refine_shape_p(u))) &&
            al_truthy(&(xae_t12_mod_refine_base_p(head(u), tpset, env)))) {
            true
        } else if al_truthy(&(xae_t15_record_form_p(u))) {
            xae_t12_mod_spec_leaf_p(xae_t12_rec_leaves(vec![u], tail(stk)), tpset, env, al_wrap((n + 1)))
        } else if al_truthy(&(xae_t12_mod_ctr_p(u, tpset, env))) {
            xae_t12_mod_spec_leaf_p(append(tail(u), tail(stk)), tpset, env, al_wrap((n + 1)))
        } else {
            xae_t12_mod_spec_leaf_p(tail(stk), tpset, env, al_wrap((n + 1)))
        }
    }
}

/// True for a container annotation (`xae-t12-ctr-elems`) whose key or element types reach an inline refinement spec
/// (`xae-t12-spec-leaves`), so the two-element return `-> (vec (i64 p (> p (len result))))` is the container type the
/// compiler's desugaring reads, not a `(T pred)` whose predicate `(i64 p ...)` failed `--check-contracts` with
/// `Unbound symbol: i64`.
pub fn xae_t12_ctr_spec_p(texpr: Val, smap: Val, tpset: Val) -> bool {
    let ks = xae_t12_ctr_elems(texpr, smap);
    if pairp(ks) {
        xae_t12_any_refine_p(xae_t12_spec_leaves(ks, smap, None), smap, tpset)
    } else {
        None
    }
}

/// True when some type of `us` is a refinement spec in scope `smap` / `tpset` (`xae-t12-refine-p`).
pub fn xae_t12_any_refine_p(us: Val, smap: Val, tpset: Val) -> bool {
    if (!pairp(us)) {
        None
    } else if al_truthy(&(xae_t12_refine_p(head(us), smap, tpset))) {
        true
    } else {
        xae_t12_any_refine_p(tail(us), smap, tpset)
    }
}

/// True for the nullable `(? T)` and multi-value `(values T ...)` type wrappers, as proper lists.
pub fn xae_t12_wrap_type_p(texpr: Val) -> bool {
    if pairp(texpr) {
        if al_truthy(&(xae_case_proper_p(texpr))) {
            if pairp(tail(texpr)) {
                al_or(xae_t12_opt_type_p(texpr), || xae_t12_values_type_p(texpr))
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

/// `xae-mod-rw-type-lex` over the elements of a type wrapper under the same lexical scope.
pub fn xae_mod_rw_wrap_types(ts: Val, tpset: Val, env: Val, lex: Val, acc: Val) -> Val {
    if (!pairp(ts)) {
        reverse(acc)
    } else {
        xae_mod_rw_wrap_types(tail(ts), tpset, env, lex, cons(xae_mod_rw_type_lex(head(ts), tpset, env, lex), acc))
    }
}

/// Lexical scope a field type's refinement predicates see: the field's own name, bound by every generated contract.
pub fn xae_t12_field_lex(sp: Val) -> Val {
    if (symbolp(head(sp)) && (!head(sp).is_none())) {
        map_put(HashMap::new(), string_downcase(head(sp).to_string()), true)
    } else {
        HashMap::new()
    }
}

/// Qualifies the inline invariant of a `(field T pred)` spec as an expression with the field name in scope; every
/// other spec tail stays verbatim for the field validator.
pub fn xae_t12_mod_rw_field_tail(sp: Val, env: Val) -> Val {
    let tl = tail(tail(sp));
    if (pairp(tl) &&
        tail(tl).is_none() &&
        pairp(head(tl)) &&
        symbolp(head(sp)) &&
        (!head(sp).is_none())) {
        vec![xae_mod_rw_expr(head(tl), xae_t12_field_lex(sp), env)]
    } else {
        tl
    }
}

/// `xae-mtp-rw-type` for a macro-template annotation inside template scope `sc`: a refinement spec keeps its binder
/// and has every predicate rewritten as template code with `sc` and the binder in scope, read through the `(? T)` and
/// `(values T ...)` wrappers, the field types of a `(record ...)` (`xae-mtp-rw-rec-items`) and a container's key and
/// element types (`xae-t12-mod-ctr-p`) too, unless a hole stands for part of the element list, and through each item
/// after a hole head `(,ty T ...)`, which the hole may make any of those wrappers (`xae-mtp-rw-hole-items`). Mirrors the
/// compiler's `xa-mtp-rtype`.
pub fn xae_mtp_rw_rtype(texpr: Val, mlex: Val, env: Val, sc: Val) -> Val {
    if (pairp(texpr) &&
        al_truthy(&(xae_case_proper_p(texpr))) &&
        al_truthy(&(xae_mtp_hole_p(head(texpr)))) &&
        al_truthy(&(xae_t12_mtp_no_hole_tail_p(tail(texpr))))) {
        cons(xae_mtp_hole(head(texpr), mlex, env), xae_mtp_rw_hole_items(tail(texpr), mlex, env, sc, None))
    } else if (al_truthy(&(xae_t12_wrap_type_p(texpr))) &&
        al_truthy(&(xae_t12_mtp_no_hole_tail_p(tail(texpr))))) {
        cons(head(texpr), xae_mtp_rw_wrap_types(tail(texpr), mlex, env, sc, None))
    } else if (al_truthy(&(xae_t15_record_form_p(texpr))) &&
        al_truthy(&(xae_case_proper_p(texpr))) &&
        al_truthy(&(xae_t12_mtp_no_hole_tail_p(tail(texpr))))) {
        cons(head(texpr), xae_mtp_rw_rec_items(tail(texpr), mlex, env, sc, None))
    } else if (al_truthy(&(xae_t12_mod_ctr_p(texpr, xae_mod_env_tpset(env), env))) &&
        al_truthy(&(xae_t12_mtp_no_hole_tail_p(tail(texpr))))) {
        cons(
            xae_mtp_rw_type(head(texpr), mlex, env),
            xae_mtp_rw_wrap_types(tail(texpr), mlex, env, sc, None)
        )
    } else if (al_truthy(&(xae_t12_refine_shape_p(texpr))) &&
        al_truthy(&(xae_t12_mod_refine_base_p(head(texpr), xae_mod_env_tpset(env), env)))) {
        cons(
            xae_mtp_rw_type(head(texpr), mlex, env),
            cons(
                head(tail(texpr)),
                xae_mtp_list(tail(tail(texpr)), xae_mtp_bind(head(tail(texpr)), sc), mlex, env)
            )
        )
    } else {
        xae_mtp_rw_type(texpr, mlex, env)
    }
}

/// Rewrites the items after a hole head `(,ty X ...)`: a keyword-headed `(:k T)` / `(:k :opt T)` record field item as
/// `xae-mtp-rw-rec-items` rewrites one (`,ty` may be `record`), any other item through `xae-mtp-rw-rtype` under template
/// scope `sc`. Mirrors the compiler's `xa-mtp-hole-items`.
pub fn xae_mtp_rw_hole_items(items: Val, mlex: Val, env: Val, sc: Val, acc: Val) -> Val {
    if (!pairp(items)) {
        reverse(acc)
    } else {
        let a = head(items);
        xae_mtp_rw_hole_items(tail(items), mlex, env, sc, cons(
            if (pairp(a) &&
                    al_truthy(&(xae_case_proper_p(a))) &&
                    symbolp(head(a)) &&
                    (!head(a).is_none()) &&
                    al_truthy(&(xae_t15_kw_sym_p(head(a).to_string())))) {
                head(xae_mtp_rw_rec_items(vec![a], mlex, env, sc, None))
            } else {
                xae_mtp_rw_rtype(a, mlex, env, sc)
            },
            acc
        ))
    }
}

/// Rewrites the items of a template record type: a `(:k T)` / `(:k :opt T)` field's type through `xae-mtp-rw-rtype`
/// under template scope `sc`, every other part (a key, the `:opt` marker, a hole item, `&open` and its row) as a plain
/// template type. Mirrors the compiler's `xa-mtp-rec-items`.
pub fn xae_mtp_rw_rec_items(items: Val, mlex: Val, env: Val, sc: Val, acc: Val) -> Val {
    if (!pairp(items)) {
        reverse(acc)
    } else {
        let a = head(items);
        let n = if (pairp(a) && (!al_truthy(&(xae_mtp_hole_p(a)))) && al_truthy(&(xae_case_proper_p(a)))) {
            xae_proper_list_len_loop(a, 0)
        } else {
            0
        };
        xae_mtp_rw_rec_items(tail(items), mlex, env, sc, cons(
            (if (n == 2) { vec![xae_mtp_rw_type(head(a), mlex, env), xae_mtp_rw_rtype(head(tail(a)), mlex, env, sc)] } else { (if (n == 3) { vec![
                xae_mtp_rw_type(head(a), mlex, env),
                xae_mtp_rw_type(head(tail(a)), mlex, env),
                xae_mtp_rw_rtype(nth(2, a), mlex, env, sc)
            ] } else { xae_mtp_rw_type(a, mlex, env) }) }),
            acc
        ))
    }
}

/// `xae-mtp-rw-rtype` over the elements of a template type wrapper under the same template scope.
pub fn xae_mtp_rw_wrap_types(ts: Val, mlex: Val, env: Val, sc: Val, acc: Val) -> Val {
    if (!pairp(ts)) {
        reverse(acc)
    } else {
        xae_mtp_rw_wrap_types(tail(ts), mlex, env, sc, cons(xae_mtp_rw_rtype(head(ts), mlex, env, sc), acc))
    }
}

/// True when no tail of a template element list is an unquote hole, the dotted `(values . ,rest)` shape the template
/// rewriter reads as one hole.
pub fn xae_t12_mtp_no_hole_tail_p(xs: Val) -> bool {
    if (!pairp(xs)) {
        true
    } else if al_truthy(&(xae_mtp_hole_p(xs))) {
        None
    } else {
        xae_t12_mtp_no_hole_tail_p(tail(xs))
    }
}

/// Runs the Wave-T12 static audits over a whole expanded program, after type declarations are prescanned and
/// every annotation has already been validated: the alias capture checks in the compiler's order (every free-variable
/// check, then the alias-mention checks), the exported-alias, hygiene and declaration-scope audits, then the walk. The
/// singleton-symbol and length-variable flow checks (`xae-t12s-program`, tools/eval/xa_eval_t12s.aln) run last.
pub fn xae_t12_static_program(forms: Val, smap: Val, privmap: Val) -> Val {
    let vmap = xae_t12_collect_vars(forms, smap);
    let tfs = xae_t12_type_forms(forms, None);
    let rset = xae_t12_rec_alias_set(forms);
    let cset = xae_t12_ctr_alias_set(tfs, vmap, HashMap::new());
    let rtab = map_merge(map_merge(xae_t12_collect_ref_aliases(forms, smap, HashMap::new()), rset), cset);
    let bans = vec![rtab, xae_t12_ctr_rec_set(tfs, vmap, rset), map_merge(cset, rset)];
    xae_t12_chk_aliases(forms, vmap, bans, 0);
    xae_t12_chk_aliases(forms, vmap, bans, 1);
    if (privmap.len() == 0) {
        true;
    } else {
        xae_t12_chk_exported(forms, smap, privmap);
    }
    xae_t12_hy_program(forms, vmap, HashMap::new());
    xae_t12_sc_walk(xae_t12_sc_push_decls(forms, cons(HashMap::new(), HashMap::new()), None), vmap);
    xae_t12_walk_list(forms, HashMap::new(), xae_t12_collect_noms(forms, HashMap::new(), smap), smap, xae_t12_collect_fsigs(forms, HashMap::new()));
    xae_t12s_program(forms, smap)
}

