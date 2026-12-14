// [Alien pure view (rust) | 38 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Tail of `x` after `n` elements, or nil when the structure runs out (improper lists included).
pub fn xae_list_tail(x: Val, n: i64) -> Val {
    if (!pairp(x)) {
        None
    } else if (n <= 0) {
        x
    } else {
        xae_list_tail(tail(x), al_wrap((n - 1)))
    }
}

/// Element `n` of `x`, or nil when `x` is shorter or improper.
pub fn xae_list_nth(x: Val, n: i64) -> Val {
    let tl = xae_list_tail(x, n);
    if pairp(tl) {
        head(tl)
    } else {
        None
    }
}

/// Adds the lowercase names a `let`-style binding list binds to `bnd`, typed binders `((name T) init)` included.
pub fn xae_bind_names(bs: Val, bnd: XaeStrSet) -> XaeStrSet {
    if (!pairp(bs)) {
        bnd
    } else {
        xae_bind_names(tail(bs), xae_bind_one(xae_bind_name(head(bs)), bnd))
    }
}

/// The name one binding pair binds, plain `(name init)` or typed `((name T) init)`, or nil.
pub fn xae_bind_name(b: Val) -> Val {
    if (!pairp(b)) {
        None
    } else {
        let h = head(b);
        if (symbolp(h) && (!h.is_none())) {
            h
        } else if (pairp(h) && symbolp(head(h)) && (!head(h).is_none())) {
            head(h)
        } else {
            None
        }
    }
}

/// Adds one binder name to `bnd`.
pub fn xae_bind_one(nm: Val, bnd: XaeStrSet) -> XaeStrSet {
    if nm.is_none() {
        bnd
    } else {
        map_put(bnd, string_downcase(nm.to_string()), true)
    }
}

/// Pushes each element of `xs` onto the call-head work stack under binder set `bnd`.
pub fn xae_uses_push(xs: Val, bnd: XaeStrSet, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(xs)) {
        stk
    } else {
        xae_uses_push(tail(xs), bnd, cons(cons(head(xs), bnd), stk))
    }
}

/// Pushes each clause body of a `match` (`patp`: under the pattern's variables, never its constructor head) or of a
/// `case` (its keys are data, and bind nothing).
pub fn xae_uses_clauses(cs: Val, bnd: XaeStrSet, patp: bool, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(cs)) {
        stk
    } else {
        xae_uses_clauses(tail(cs), bnd, patp, {
            let c = head(cs);
            if (!pairp(c)) {
                stk
            } else {
                xae_uses_push(xae_list_tail(c, 1), (if al_truthy(&(patp)) { xae_sym_set_loop(xae_pat_vars(head(c)), bnd) } else { bnd }), stk)
            }
        })
    }
}

/// The variable positions of a match pattern: every element but a constructor head, which names a data variant.
pub fn xae_pat_vars(p: Val) -> Val {
    if (pairp(p) && symbolp(head(p)) && (!head(p).is_none())) {
        xae_list_tail(p, 1)
    } else {
        vec![p]
    }
}

/// Lowercase names called in head position, as the compiler's `xa-mod-uses-loop` collects them: lexically bound names
/// (parameters, `let` / `bind` / `lambda` / `match` binders) and quoted data never count, while threading steps and
/// the unquoted parts of a quasiquote template do.
pub fn xae_uses_loop(stk: Vec<Val>, acc: XaeStrSet) -> XaeStrSet {
    if stk.is_none() {
        acc
    } else {
        let it = head(stk);
        let x = head(it);
        let bnd = tail(it);
        let rem = tail(stk);
        let hn = (if pairp(x) { xae_top_head(x) } else { "" });
        if (!pairp(x)) {
            xae_uses_loop(rem, acc)
        } else if ((hn == "quote") || (hn == "__xa_vec_lit")) {
            xae_uses_loop(rem, acc)
        } else if (hn == "quasiquote") {
            xae_uses_loop(xae_uses_unquotes(vec![cons(xae_list_nth(x, 1), 0)], bnd, rem), acc)
        } else if ((hn == "let") || (hn == "let*") || (hn == "par-let")) {
            xae_uses_loop(xae_uses_let(x, hn, bnd, rem), acc)
        } else if ((hn == "lambda") || (hn == "bind") || (hn == "mv-let")) {
            xae_uses_loop(xae_uses_push(xae_list_tail(x, (if (hn == "lambda") { 2 } else { 3 })), xae_sym_set_loop(vec![xae_list_nth(x, 1)], bnd), (if (hn == "lambda") { rem } else { xae_uses_push(vec![xae_list_nth(x, 2)], bnd, rem) })), acc)
        } else if ((hn == "match") || (hn == "recv-match")) {
            xae_uses_loop(xae_uses_clauses(xae_list_tail(x, 2), bnd, true, xae_uses_push(vec![xae_list_nth(x, 1)], bnd, rem)), acc)
        } else if (hn == "case") {
            xae_uses_loop(xae_uses_clauses(xae_list_tail(x, 2), bnd, None, xae_uses_push(vec![xae_list_nth(x, 1)], bnd, rem)), acc)
        } else if (hn == "cond") {
            xae_uses_loop(xae_uses_cond_clauses(xae_list_tail(x, 1), bnd, rem), acc)
        } else if ((hn == "->>") || (hn == "->")) {
            xae_uses_loop(xae_uses_steps(xae_list_tail(x, 1), bnd, rem), acc)
        } else {
            let h = head(x);
            let nm = (if (symbolp(h) && (!h.is_none())) { string_downcase(h.to_string()) } else { None });
            let acc2 = (if (nm.is_none() || bnd.contains_key(nm)) { acc } else { map_put(acc, nm, true) });
            xae_uses_loop(xae_uses_push((if pairp(h) { x } else { xae_list_tail(x, 1) }), bnd, rem), acc2)
        }
    }
}

/// Pushes a `let` family form: the body sees every binder, while a `let*` initializer sees only the binders before
/// it and a `let` or `par-let` initializer only the outer ones.
pub fn xae_uses_let(x: Val, hn: String, bnd: XaeStrSet, rem: Vec<Val>) -> Vec<Val> {
    let bs = xae_list_nth(x, 1);
    let nb = xae_bind_names(bs, bnd);
    xae_uses_let_inits(bs, (hn == "let*"), bnd, xae_uses_push(xae_list_tail(x, 2), nb, rem))
}

/// Pushes each initializer of a binding list under the binders in scope for it.
pub fn xae_uses_let_inits(bs: Val, seq: bool, bnd: XaeStrSet, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(bs)) {
        stk
    } else {
        xae_uses_let_inits(tail(bs), seq, (if al_truthy(&(seq)) { xae_bind_one(xae_bind_name(head(bs)), bnd) } else { bnd }), xae_uses_push(xae_list_tail(head(bs), 1), bnd, stk))
    }
}

/// Pushes vector template elements at the current quote depth rather than interpreting their list spine as syntax.
pub fn xae_uses_qq_elems(xs: Val, depth: i64, stk: Vec<Val>) -> Vec<Val> {
    if xs.is_none() {
        stk
    } else if pairp(xs) {
        xae_uses_qq_elems(tail(xs), depth, cons(cons(head(xs), depth), stk))
    } else {
        cons(cons(xs, depth), stk)
    }
}

/// Pushes only live, depth-zero unquotes onto the call-head stack under the surrounding lexical bindings.
pub fn xae_uses_unquotes(stk: Vec<Val>, bnd: XaeStrSet, acc: Vec<Val>) -> Vec<Val> {
    if stk.is_none() {
        acc
    } else {
        let it = head(stk);
        let x = head(it);
        let depth = tail(it);
        let rem = tail(stk);
        if vecp(x) {
            xae_uses_unquotes(xae_mfl_push_vec(x, al_wrap((x.len() - 1)), depth, rem), bnd, acc)
        } else if (!pairp(x)) {
            xae_uses_unquotes(rem, bnd, acc)
        } else {
            let hn = xae_top_head(x);
            let args = tail(x);
            let unary = (pairp(args) && tail(args).is_none());
            if (hn == "__xa_vec_lit") {
                xae_uses_unquotes(xae_uses_qq_elems(args, depth, rem), bnd, acc)
            } else if (al_truthy(&(unary)) && (hn == "quasiquote")) {
                xae_uses_unquotes(cons(cons(head(args), al_wrap((depth + 1))), rem), bnd, acc)
            } else if (al_truthy(&(unary)) && ((hn == "unquote") || (hn == "unquote-splicing"))) {
                if (depth == 0) {
                    xae_uses_unquotes(rem, bnd, cons(cons(head(args), bnd), acc))
                } else {
                    xae_uses_unquotes(cons(cons(head(args), al_wrap((depth - 1))), rem), bnd, acc)
                }
            } else {
                xae_uses_unquotes(cons(cons(head(x), depth), cons(cons(args, depth), rem)), bnd, acc)
            }
        }
    }
}

/// Pushes the steps of a `->>` / `->` chain: a bare symbol step names the function the chain calls.
pub fn xae_uses_steps(xs: Val, bnd: XaeStrSet, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(xs)) {
        stk
    } else {
        xae_uses_steps(tail(xs), bnd, if (symbolp(head(xs)) && (!head(xs).is_none())) {
            cons(cons(vec![head(xs)], bnd), stk)
        } else {
            cons(cons(head(xs), bnd), stk)
        })
    }
}

/// Pushes every element of each `cond` clause: a clause is a test plus body forms, never a call.
pub fn xae_uses_cond_clauses(cs: Val, bnd: XaeStrSet, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(cs)) {
        stk
    } else {
        xae_uses_cond_clauses(tail(cs), bnd, (if pairp(head(cs)) { xae_uses_push(head(cs), bnd, stk) } else { stk }))
    }
}

/// Body forms of a definition: the `-> <type>` return annotation and the effect tags after it name types and effects,
/// not calls, so the scanner starts after them.
pub fn xae_def_body(rest: Val) -> Val {
    if (!pairp(rest)) {
        None
    } else if (symbolp(head(rest)) && (head(rest).to_string() == "->")) {
        xae_def_body(xae_list_tail(rest, 2))
    } else if al_truthy(&(xae_eff_form_p(head(rest)))) {
        xae_def_body(tail(rest))
    } else {
        rest
    }
}

/// Whether a form is an effect tag (`!io`) or a list of them.
pub fn xae_eff_form_p(x: Val) -> bool {
    if (symbolp(x) && (!x.is_none())) {
        xae_bang_name_p(x.to_string())
    } else if (pairp(x) && symbolp(head(x)) && (!head(x).is_none())) {
        xae_bang_name_p(head(x).to_string())
    } else {
        None
    }
}

/// Whether a symbol name starts with `!`.
pub fn xae_bang_name_p(s: String) -> bool {
    (
        (s.len() > 1) &&
        ((&s[0..1] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "!")
    )
}

/// Adds the lowercase parameter names of a definition header's parameter list to `bnd`.
pub fn xae_param_names(ps: Val, bnd: XaeStrSet) -> XaeStrSet {
    if (!pairp(ps)) {
        bnd
    } else {
        xae_param_names(tail(ps), {
            let p = head(ps);
            if (symbolp(p) && (!p.is_none())) {
                map_put(bnd, string_downcase(p.to_string()), true)
            } else if (pairp(p) && symbolp(head(p)) && (!head(p).is_none())) {
                map_put(bnd, string_downcase(head(p).to_string()), true)
            } else {
                bnd
            }
        })
    }
}

/// Call heads of one module-body form (the compiler's `xa-mod-form-uses`): a definition's body under its parameter
/// names, an impl block's methods, a `defmacro` body raw, or a top-level expression.
pub fn xae_form_uses(f: Val, acc: XaeStrSet) -> XaeStrSet {
    let hn = xae_top_head(f);
    if ((hn == "import") || (hn == "export") || (hn == "type")) {
        acc
    } else if ((hn == "struct") || (hn == "defstruct")) {
        xae_uses_loop(xae_uses_specs(xae_list_tail(f, 2), HashMap::new(), None), acc)
    } else if (hn == "data") {
        xae_uses_loop(xae_uses_variant_specs(xae_list_tail(f, 2), None), acc)
    } else if (hn == "trait") {
        xae_trait_uses(xae_list_tail(f, 2), acc)
    } else if ((hn == "defmacro") && pairp(tail(f))) {
        xae_sym_set_loop(vec![xae_list_tail(f, 2)], acc)
    } else if (((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) &&
        pairp(tail(f))) {
        let bnd = xae_param_names(xae_list_nth(f, 2), HashMap::new());
        xae_uses_loop(xae_uses_push(xae_def_body(xae_list_tail(f, 3)), bnd, xae_uses_specs(xae_list_nth(f, 2), bnd, None)), acc)
    } else if ((hn == "impl") && pairp(tail(f))) {
        xae_mod_impl_uses(xae_list_tail(f, 2), acc)
    } else {
        xae_uses_loop(vec![cons(f, HashMap::new())], acc)
    }
}

/// Pushes the refinement predicate of each `(name type pred ...)` spec: a predicate is code, a type is not.
pub fn xae_uses_specs(ps: Val, bnd: XaeStrSet, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(ps)) {
        stk
    } else {
        xae_uses_specs(tail(ps), bnd, (if pairp(head(ps)) { xae_uses_push(xae_list_tail(head(ps), 2), bnd, stk) } else { stk }))
    }
}

/// Pushes the refinement predicates of every variant's fields in a `data` declaration.
pub fn xae_uses_variant_specs(vs: Val, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(vs)) {
        stk
    } else {
        xae_uses_variant_specs(tail(vs), if pairp(head(vs)) {
            xae_uses_specs(xae_list_tail(head(vs), 1), HashMap::new(), stk)
        } else {
            stk
        })
    }
}

/// Call heads of the default method bodies a trait declaration carries; its signatures declare no calls.
pub fn xae_trait_uses(ms: Val, acc: XaeStrSet) -> XaeStrSet {
    if (!pairp(ms)) {
        acc
    } else {
        xae_trait_uses(tail(ms), if (pairp(head(ms)) &&
                symbolp(head(head(ms))) &&
                al_truthy(&({
                    let h = string_downcase(head(head(ms)).to_string());
                    ((h == "def") || ((h == "def-") || ((h == "defun") || (h == "defun-local"))))
                }))) {
            xae_form_uses(head(ms), acc)
        } else {
            acc
        })
    }
}

/// Call heads of an impl block's method definitions.
pub fn xae_mod_impl_uses(ms: Val, acc: XaeStrSet) -> XaeStrSet {
    if (!pairp(ms)) {
        acc
    } else {
        xae_mod_impl_uses(tail(ms), (if pairp(head(ms)) { xae_form_uses(head(ms), acc) } else { acc }))
    }
}

/// Call heads of a whole module body.
pub fn xae_mod_body_uses(body: Val, acc: XaeStrSet) -> XaeStrSet {
    if (!pairp(body)) {
        acc
    } else {
        xae_mod_body_uses(tail(body), xae_form_uses(head(body), acc))
    }
}

/// Lowercase method names of the `(trait ...)` forms in a module body, as a set.
pub fn xae_mod_own_trait_methods(body: Val, acc: XaeStrSet) -> XaeStrSet {
    if (!pairp(body)) {
        acc
    } else {
        xae_mod_own_trait_methods(tail(body), if (xae_top_head(head(body)) == "trait") {
            xae_mod_spec_head_set(xae_list_tail(head(body), 2), None, acc)
        } else {
            acc
        })
    }
}

/// Method names a trait body declares: a signature names itself by its head, a default method by the name after
/// `def`, while a `:super` keyword and the supertrait spec that follows it name no method at all.
pub fn xae_mod_spec_head_set(ms: Val, skip: bool, acc: XaeStrSet) -> XaeStrSet {
    if (!pairp(ms)) {
        acc
    } else {
        let x = head(ms);
        let kw = if symbolp(x) {
            (if (!x.is_none()) { xae_kw_name_p(x.to_string()) } else { None })
        } else {
            None
        };
        let nm = (if (al_truthy(&(skip)) || al_truthy(&(kw))) { None } else { xae_trait_elem_name(x) });
        xae_mod_spec_head_set(tail(ms), kw, (if nm.is_none() { acc } else { map_put(acc, string_downcase(nm.to_string()), true) }))
    }
}

/// Method name of one trait body element, or nil when it declares none.
pub fn xae_trait_elem_name(x: Val) -> Val {
    if (!pairp(x)) {
        None
    } else if (!symbolp(head(x))) {
        None
    } else if al_truthy(&({
        let h = string_downcase(head(x).to_string());
        ((h == "def") || ((h == "def-") || ((h == "defun") || (h == "defun-local"))))
    })) {
        let hdr = xae_list_nth(x, 1);
        if pairp(hdr) {
            head(hdr)
        } else {
            hdr
        }
    } else if (string_find(head(x).to_string(), "/", 0) >= 0) {
        None
    } else {
        head(x)
    }
}

/// Whether a symbol name is a keyword (`:super`).
pub fn xae_kw_name_p(s: String) -> bool {
    (
        (s.len() > 1) &&
        ((&s[0..1] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == ":")
    )
}

/// Adds each name of `ks` the body calls to `acc` as `name -> "<what> in module <mname>"`, skipping its own trait
/// methods (`own`); `pfx` is nil for the body's own definitions and macros or the module an import binds `ks` from.
pub fn xae_mod_scope_binds(ks: XaeStrList, own: XaeStrSet, uses: XaeStrSet, pfx: Val, mname: String, acc: XaeStrMap) -> XaeStrMap {
    if ks.is_none() {
        acc
    } else {
        xae_mod_scope_binds(tail(ks), own, uses, pfx, mname, if (own.contains_key(head(ks)) || (!uses.contains_key(head(ks)))) {
            acc
        } else {
            map_put(acc, head(ks), concat(if pfx.is_none() {
                concat("the definition of ", head(ks))
            } else {
                concat("imported ", pfx, "/", head(ks))
            }, " in module ", mname))
        })
    }
}

/// Adds the names each unqualified `(import ...)` clause of a module body binds and calls (`:only` names, or every
/// export when there is neither `:as` nor `:only`) to `acc` through `xae-mod-scope-binds`.
pub fn xae_mod_import_binds(body: Val, modmap: HashMap<String, Vec<Val>>, uses: XaeStrSet, mname: String, acc: XaeStrMap) -> XaeStrMap {
    if (!pairp(body)) {
        acc
    } else {
        let f = head(body);
        let tname = if ((xae_top_head(f) == "import") &&
                pairp(tail(f)) &&
                symbolp(head(tail(f))) &&
                (!head(tail(f)).is_none())) {
            string_downcase(head(tail(f)).to_string())
        } else {
            None
        };
        let mrec = (if tname.is_none() { None } else { modmap.get(tname) });
        let opts = if mrec.is_none() {
            None
        } else {
            xae_mod_parse_imp_opts(tail(tail(f)), tname, al_at(mrec, 0), None, HashMap::new(), None)
        };
        let ks = if (opts.is_none() || (!((al_at(opts, 0)).is_none()))) {
            None
        } else {
            map_keys((if al_truthy(&(al_at(opts, 2))) { al_at(opts, 1) } else { al_at(mrec, 0) }))
        };
        xae_mod_import_binds(tail(body), modmap, uses, mname, xae_mod_scope_binds(ks, HashMap::new(), uses, tname, mname, acc))
    }
}

/// Every unqualified name the `(module ...)` bodies of `forms` bind and call, merged into one map
/// `name -> "<what> in module <m>"` for the trait-method capture checks.
pub fn xae_mod_scope_binds_all(forms: Val, modmap: HashMap<String, Vec<Val>>, acc: XaeStrMap) -> XaeStrMap {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        let mname = if ((xae_top_head(f) == "module") &&
                pairp(tail(f)) &&
                symbolp(head(tail(f))) &&
                (!head(tail(f)).is_none())) {
            string_downcase(head(tail(f)).to_string())
        } else {
            None
        };
        let mrec = (if mname.is_none() { None } else { modmap.get(mname) });
        let body = (if mrec.is_none() { None } else { tail(tail(f)) });
        let uses = (if mrec.is_none() { HashMap::new() } else { xae_mod_body_uses(body, HashMap::new()) });
        xae_mod_scope_binds_all(tail(forms), modmap, if mrec.is_none() {
            acc
        } else {
            xae_mod_import_binds(body, modmap, uses, mname, xae_mod_scope_binds(map_keys(al_at(mrec, 1)), xae_mod_own_trait_methods(body, HashMap::new()), uses, None, mname, acc))
        })
    }
}

/// First `(method . trait)` of the top-level traits of `forms` whose method name is a key of `binds`, or nil.
pub fn xae_mod_trait_bind_hit(forms: Val, binds: XaeStrMap) -> Val {
    if (!pairp(forms)) {
        None
    } else {
        let f = xae_unwrap_mod_top(head(forms));
        let hit = if ((xae_top_head(f) == "trait") &&
                pairp(tail(f)) &&
                pairp(head(tail(f))) &&
                symbolp(head(head(tail(f))))) {
            xae_trait_macro_hit_ms(tail(tail(f)), string_downcase(head(head(tail(f))).to_string()), binds)
        } else {
            None
        };
        if hit.is_none() {
            xae_mod_trait_bind_hit(tail(forms), binds)
        } else {
            hit
        }
    }
}

/// Rejects any top-level trait of `forms`, written or emitted by a macro wave, whose method name a module-scope
/// binding of `binds` takes and calls.
pub fn xae_mod_chk_scope_binds(forms: Val, binds: XaeStrMap) -> bool {
    if (binds.len() == 0) {
        true
    } else {
        let hit = xae_mod_trait_bind_hit(forms, binds);
        if hit.is_none() {
            true
        } else {
            xae_raise(concat("Trait error: method ", head(hit), " of trait ", tail(hit), " collides with ", binds.get(head(hit))))
        }
    }
}

/// The private `(name . owning-module)` a lowercase name resolves to in `privmap`, or nil: an impl helper is as private
/// as the trait it implements and a `<mod>/<fn>__xat_<suffix>` specialization as `<mod>/<fn>` (`xa-mod-priv-hit`).
pub fn xae_mod_priv_hit(low: String, privmap: XaeStrMap) -> Val {
    let pmod = privmap.get(low);
    if (!pmod.is_none()) {
        cons(low, pmod)
    } else {
        let tr = xae_xat_helper_trait(low);
        let cut = (if tr.is_none() { xae_xat_rfind(low, "__xat_") } else { -1 });
        if (!tr.is_none()) {
            if (string_find(tr, "/", 0) >= 0) {
                xae_mod_priv_hit(tr, privmap)
            } else {
                None
            }
        } else if ((cut > 0) && (string_find(low, "/", 0) >= 0)) {
            xae_mod_priv_hit((&low[0..cut] /* approximate: byte-string sub, panics off a UTF-8 boundary */), privmap)
        } else {
            None
        }
    }
}

/// Pre-macro privacy audit checking that no form (including defmacro bodies) references another module's private symbols.
pub fn xae_mod_chk_all_privs_pre(forms: Val, privmap: Val) -> Val {
    if ((privmap.len() == 0) || forms.is_none()) {
        true
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "__xa_mod_top") &&
                pairp(tail(f)) &&
                pairp(tail(tail(f))) &&
                tail(tail(tail(f))).is_none()) {
                xae_mod_chk_priv_stk(vec![nth(2, f)], privmap, head(tail(f)));
                xae_mod_chk_all_privs_pre(tail(forms), privmap)
            } else if (((hn == "def") ||
                    (hn == "defun") ||
                    (hn == "def-") ||
                    (hn == "defun-local") ||
                    (hn == "defmacro")) &&
                pairp(tail(f)) &&
                (!xae_def_hdr_name(head(tail(f))).is_none())) {
                let chk = (if pairp(head(tail(f))) { cons(tail(head(tail(f))), tail(tail(f))) } else { tail(tail(f)) });
                xae_mod_chk_priv_stk(
                    vec![chk],
                    privmap,
                    xae_mod_priv_of_fn(xae_def_hdr_name(head(tail(f))).to_string())
                );
                xae_mod_chk_all_privs_pre(tail(forms), privmap)
            } else if (((hn == "struct") || (hn == "defstruct") || (hn == "data") || (hn == "type")) &&
                pairp(tail(f)) &&
                (!xae_def_hdr_name(head(tail(f))).is_none())) {
                xae_mod_chk_priv_stk(
                    vec![tail(tail(f))],
                    privmap,
                    xae_mod_priv_of_fn(xae_def_hdr_name(head(tail(f))).to_string())
                );
                xae_mod_chk_all_privs_pre(tail(forms), privmap)
            } else if (hn == "export") {
                xae_mod_chk_export_priv(tail(f), privmap);
                xae_mod_chk_all_privs_pre(tail(forms), privmap)
            } else {
                xae_mod_chk_priv_stk(vec![f], privmap, None);
                xae_mod_chk_all_privs_pre(tail(forms), privmap)
            }
        } else {
            xae_mod_chk_priv_stk(vec![f], privmap, None);
            xae_mod_chk_all_privs_pre(tail(forms), privmap)
        }
    }
}

/// Rejects a top-level `trait` (a macro-generated one included) whose name an unqualified top-level import binds,
/// exactly as module flattening rejects a written one (the compiler's `xa-umac-chk-trait-names`).
pub fn xae_trait_chk_unqual_names(forms: Val, unqual: Val) -> bool {
    if ((!pairp(forms)) || (unqual.len() == 0)) {
        true
    } else {
        let f = xae_unwrap_mod_top(head(forms));
        let tn = if ((xae_top_head(f) == "trait") &&
                pairp(tail(f)) &&
                pairp(head(tail(f))) &&
                symbolp(head(head(tail(f)))) &&
                (!head(head(tail(f))).is_none())) {
            string_downcase(head(head(tail(f))).to_string())
        } else {
            None
        };
        let hit = (if tn.is_none() { None } else { unqual.get(tn) });
        if hit.is_none() {
            xae_trait_chk_unqual_names(tail(forms), unqual)
        } else {
            xae_raise(concat("Module error: top-level definition of ", tn, " conflicts with imported ", tail(hit)))
        }
    }
}

/// Extracts the owning module prefix from a qualified function name, or nil for top-level definitions.
pub fn xae_mod_priv_of_fn(fnm: String) -> Val {
    let low = string_downcase(fnm);
    let sl = xae_mod_last_slash(low, 0, -1);
    if (sl < 0) {
        None
    } else {
        (&low[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

