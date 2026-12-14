// [Alien pure view (rust) | 52 fns, 0 structs | 2 effectful]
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

/// Lowercase symbols of a work list of forms (vectors included) added to `acc`.
pub fn xal_sym_set_loop(stk: Vec<Val>, acc: XalStrset) -> XalStrset {
    if stk.is_none() {
        acc
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            xal_sym_set_loop(rem, (if x.is_none() { acc } else { map_put(acc, string_downcase(x.to_string()), true) }))
        } else if pairp(x) {
            xal_sym_set_loop(cons(head(x), cons(tail(x), rem)), acc)
        } else if vecp(x) {
            xal_sym_set_loop(xal_vec_onto(x, al_wrap((x.len() - 1)), rem), acc)
        } else {
            xal_sym_set_loop(rem, acc)
        }
    }
}

/// Elements `0..i` of vector `v` prepended in order onto `rem`.
pub fn xal_vec_onto(v: Vec<Val>, i: i64, rem: Vec<Val>) -> Vec<Val> {
    if (i < 0) {
        rem
    } else {
        xal_vec_onto(v, al_wrap((i - 1)), cons(al_at(v, i), rem))
    }
}

/// Lowercase head name of a symbol-headed form, or "".
pub fn xal_form_head(f: Val) -> String {
    if (pairp(f) && symbolp(head(f)) && (!head(f).is_none())) {
        string_downcase(head(f).to_string())
    } else {
        ""
    }
}

/// True when `hn` is one of the two names.
pub fn xal_head2_p(hn: String, a: String, b: String) -> bool {
    ((hn == a) || (hn == b))
}

/// Tail of `x` after `n` elements, or nil when the structure runs out (improper lists included).
pub fn xal_list_tail(x: Val, n: i64) -> Val {
    if (!pairp(x)) {
        None
    } else if (n <= 0) {
        x
    } else {
        xal_list_tail(tail(x), al_wrap((n - 1)))
    }
}

/// Element `n` of `x`, or nil when `x` is shorter or improper.
pub fn xal_list_nth(x: Val, n: i64) -> Val {
    let tl = xal_list_tail(x, n);
    if pairp(tl) {
        head(tl)
    } else {
        None
    }
}

/// Adds the lowercase names a `let`-style binding list binds to `bnd`, typed binders `((name T) init)` included.
pub fn xal_bind_names(bs: Val, bnd: XalStrset) -> XalStrset {
    if (!pairp(bs)) {
        bnd
    } else {
        xal_bind_names(tail(bs), xal_bind_one(xal_bind_name(head(bs)), bnd))
    }
}

/// The name one binding pair binds, plain `(name init)` or typed `((name T) init)`, or nil.
pub fn xal_bind_name(b: Val) -> Val {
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
pub fn xal_bind_one(nm: Val, bnd: XalStrset) -> XalStrset {
    if nm.is_none() {
        bnd
    } else {
        map_put(bnd, string_downcase(nm.to_string()), true)
    }
}

/// Pushes each element of `xs` onto the call-head work stack under binder set `bnd`.
pub fn xal_uses_push(xs: Val, bnd: XalStrset, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(xs)) {
        stk
    } else {
        xal_uses_push(tail(xs), bnd, cons(cons(head(xs), bnd), stk))
    }
}

/// Pushes each clause body of a `match` (`patp`: under the pattern's variables, never its constructor head) or of a
/// `case` (its keys are data, and bind nothing).
pub fn xal_uses_clauses(cs: Val, bnd: XalStrset, patp: bool, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(cs)) {
        stk
    } else {
        xal_uses_clauses(tail(cs), bnd, patp, {
            let c = head(cs);
            if (!pairp(c)) {
                stk
            } else {
                xal_uses_push(xal_list_tail(c, 1), (if al_truthy(&(patp)) { xal_sym_set_loop(xal_pat_vars(head(c)), bnd) } else { bnd }), stk)
            }
        })
    }
}

/// The variable positions of a match pattern: every element but a constructor head, which names a data variant.
pub fn xal_pat_vars(p: Val) -> Val {
    if (pairp(p) && symbolp(head(p)) && (!head(p).is_none())) {
        xal_list_tail(p, 1)
    } else {
        vec![p]
    }
}

/// Lowercase names called in head position, as the compiler's `xa-mod-uses-loop` collects them: lexically bound names
/// (parameters, `let` / `bind` / `lambda` / `match` binders) and quoted data never count, while threading steps and
/// the unquoted parts of a quasiquote template do.
pub fn xal_uses_loop(stk: Vec<Val>, acc: XalStrset) -> XalStrset {
    if stk.is_none() {
        acc
    } else {
        let it = head(stk);
        let x = head(it);
        let bnd = tail(it);
        let rem = tail(stk);
        let hn = (if pairp(x) { xal_form_head(x) } else { "" });
        if (!pairp(x)) {
            xal_uses_loop(rem, acc)
        } else if al_truthy(&(xal_head2_p(hn, "quote", "__xa_vec_lit"))) {
            xal_uses_loop(rem, acc)
        } else if (hn == "quasiquote") {
            xal_uses_loop(xal_uses_unquotes(vec![cons(xal_list_nth(x, 1), 0)], bnd, rem), acc)
        } else if (al_truthy(&(xal_head2_p(hn, "let", "let*"))) || (hn == "par-let")) {
            xal_uses_loop(xal_uses_let(x, hn, bnd, rem), acc)
        } else if (al_truthy(&(xal_head2_p(hn, "lambda", "bind"))) || (hn == "mv-let")) {
            xal_uses_loop(xal_uses_push(xal_list_tail(x, (if (hn == "lambda") { 2 } else { 3 })), xal_sym_set_loop(vec![xal_list_nth(x, 1)], bnd), (if (hn == "lambda") { rem } else { xal_uses_push(vec![xal_list_nth(x, 2)], bnd, rem) })), acc)
        } else if al_truthy(&(xal_head2_p(hn, "match", "recv-match"))) {
            xal_uses_loop(xal_uses_clauses(xal_list_tail(x, 2), bnd, true, xal_uses_push(vec![xal_list_nth(x, 1)], bnd, rem)), acc)
        } else if (hn == "case") {
            xal_uses_loop(xal_uses_clauses(xal_list_tail(x, 2), bnd, None, xal_uses_push(vec![xal_list_nth(x, 1)], bnd, rem)), acc)
        } else if (hn == "cond") {
            xal_uses_loop(xal_uses_cond_clauses(xal_list_tail(x, 1), bnd, rem), acc)
        } else if al_truthy(&(xal_head2_p(hn, "->>", "->"))) {
            xal_uses_loop(xal_uses_steps(xal_list_tail(x, 1), bnd, rem), acc)
        } else {
            let h = head(x);
            let nm = (if (symbolp(h) && (!h.is_none())) { string_downcase(h.to_string()) } else { None });
            let acc2 = (if (nm.is_none() || bnd.contains_key(nm)) { acc } else { map_put(acc, nm, true) });
            xal_uses_loop(xal_uses_push((if pairp(h) { x } else { xal_list_tail(x, 1) }), bnd, rem), acc2)
        }
    }
}

/// Pushes a `let` family form: the body sees every binder, while a `let*` initializer sees only the binders before
/// it and a `let` or `par-let` initializer only the outer ones.
pub fn xal_uses_let(x: Val, hn: String, bnd: XalStrset, rem: Vec<Val>) -> Vec<Val> {
    let bs = xal_list_nth(x, 1);
    let nb = xal_bind_names(bs, bnd);
    xal_uses_let_inits(bs, (hn == "let*"), bnd, xal_uses_push(xal_list_tail(x, 2), nb, rem))
}

/// Pushes each initializer of a binding list under the binders in scope for it.
pub fn xal_uses_let_inits(bs: Val, seq: bool, bnd: XalStrset, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(bs)) {
        stk
    } else {
        xal_uses_let_inits(tail(bs), seq, (if al_truthy(&(seq)) { xal_bind_one(xal_bind_name(head(bs)), bnd) } else { bnd }), xal_uses_push(xal_list_tail(head(bs), 1), bnd, stk))
    }
}

/// Pushes vector template elements at the current quote depth rather than interpreting their list spine as syntax.
pub fn xal_uses_qq_elems(xs: Val, depth: i64, stk: Vec<Val>) -> Vec<Val> {
    if xs.is_none() {
        stk
    } else if pairp(xs) {
        xal_uses_qq_elems(tail(xs), depth, cons(cons(head(xs), depth), stk))
    } else {
        cons(cons(xs, depth), stk)
    }
}

/// Pushes only live, depth-zero unquotes onto the call-head stack under the surrounding lexical bindings.
pub fn xal_uses_unquotes(stk: Vec<Val>, bnd: XalStrset, acc: Vec<Val>) -> Vec<Val> {
    if stk.is_none() {
        acc
    } else {
        let it = head(stk);
        let x = head(it);
        let depth = tail(it);
        let rem = tail(stk);
        if vecp(x) {
            xal_uses_unquotes(xal_uses_qq_elems(xal_vec_onto(x, al_wrap((x.len() - 1)), None), depth, rem), bnd, acc)
        } else if (!pairp(x)) {
            xal_uses_unquotes(rem, bnd, acc)
        } else {
            let hn = xal_form_head(x);
            let args = tail(x);
            let unary = (pairp(args) && tail(args).is_none());
            if (hn == "__xa_vec_lit") {
                xal_uses_unquotes(xal_uses_qq_elems(args, depth, rem), bnd, acc)
            } else if (al_truthy(&(unary)) && (hn == "quasiquote")) {
                xal_uses_unquotes(cons(cons(head(args), al_wrap((depth + 1))), rem), bnd, acc)
            } else if (al_truthy(&(unary)) && al_truthy(&(xal_head2_p(hn, "unquote", "unquote-splicing")))) {
                if (depth == 0) {
                    xal_uses_unquotes(rem, bnd, cons(cons(head(args), bnd), acc))
                } else {
                    xal_uses_unquotes(cons(cons(head(args), al_wrap((depth - 1))), rem), bnd, acc)
                }
            } else {
                xal_uses_unquotes(cons(cons(head(x), depth), cons(cons(args, depth), rem)), bnd, acc)
            }
        }
    }
}

/// Pushes the steps of a `->>` / `->` chain: a bare symbol step names the function the chain calls.
pub fn xal_uses_steps(xs: Val, bnd: XalStrset, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(xs)) {
        stk
    } else {
        xal_uses_steps(tail(xs), bnd, if (symbolp(head(xs)) && (!head(xs).is_none())) {
            cons(cons(vec![head(xs)], bnd), stk)
        } else {
            cons(cons(head(xs), bnd), stk)
        })
    }
}

/// Pushes every element of each `cond` clause: a clause is a test plus body forms, never a call.
pub fn xal_uses_cond_clauses(cs: Val, bnd: XalStrset, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(cs)) {
        stk
    } else {
        xal_uses_cond_clauses(tail(cs), bnd, (if pairp(head(cs)) { xal_uses_push(head(cs), bnd, stk) } else { stk }))
    }
}

/// Body forms of a definition: the `-> <type>` return annotation and the effect tags after it name types and effects,
/// not calls, so the scanner starts after them.
pub fn xal_def_body(rest: Val) -> Val {
    if (!pairp(rest)) {
        None
    } else if (symbolp(head(rest)) && (head(rest).to_string() == "->")) {
        xal_def_body(xal_list_tail(rest, 2))
    } else if al_truthy(&(xal_eff_form_p(head(rest)))) {
        xal_def_body(tail(rest))
    } else {
        rest
    }
}

/// Whether a form is an effect tag (`!io`) or a list of them.
pub fn xal_eff_form_p(x: Val) -> bool {
    if (symbolp(x) && (!x.is_none())) {
        xal_bang_name_p(x.to_string())
    } else if (pairp(x) && symbolp(head(x)) && (!head(x).is_none())) {
        xal_bang_name_p(head(x).to_string())
    } else {
        None
    }
}

/// Whether a symbol name starts with `!`.
pub fn xal_bang_name_p(s: String) -> bool {
    (
        (s.len() > 1) &&
        ((&s[0..1] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "!")
    )
}

/// Adds the lowercase parameter names of a definition header's parameter list to `bnd`.
pub fn xal_param_names(ps: Val, bnd: XalStrset) -> XalStrset {
    if (!pairp(ps)) {
        bnd
    } else {
        xal_param_names(tail(ps), {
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

/// Call heads of one module-body form (see the compiler's `xa-mod-form-uses`): a definition's body under its
/// parameter names, an impl block's methods, a `defmacro` body raw, or a top-level expression.
pub fn xal_form_uses(f: Val, acc: XalStrset) -> XalStrset {
    let hn = xal_form_head(f);
    if (al_truthy(&(xal_head2_p(hn, "import", "export"))) || (hn == "type")) {
        acc
    } else if al_truthy(&(xal_head2_p(hn, "struct", "defstruct"))) {
        xal_uses_loop(xal_uses_specs(xal_list_tail(f, 2), HashMap::new(), None), acc)
    } else if (hn == "data") {
        xal_uses_loop(xal_uses_variant_specs(xal_list_tail(f, 2), None), acc)
    } else if (hn == "trait") {
        xal_trait_uses(xal_list_tail(f, 2), acc)
    } else if ((hn == "defmacro") && pairp(tail(f))) {
        xal_sym_set_loop(vec![xal_list_tail(f, 2)], acc)
    } else if ((al_truthy(&(xal_head2_p(hn, "def", "def-"))) ||
            al_truthy(&(xal_head2_p(hn, "defun", "defun-local")))) &&
        pairp(tail(f))) {
        let bnd = xal_param_names(xal_list_nth(f, 2), HashMap::new());
        xal_uses_loop(xal_uses_push(xal_def_body(xal_list_tail(f, 3)), bnd, xal_uses_specs(xal_list_nth(f, 2), bnd, None)), acc)
    } else if ((hn == "impl") && pairp(tail(f))) {
        xal_impl_uses(xal_list_tail(f, 2), acc)
    } else {
        xal_uses_loop(vec![cons(f, HashMap::new())], acc)
    }
}

/// Pushes the refinement predicate of each `(name type pred ...)` spec: a predicate is code, a type is not.
pub fn xal_uses_specs(ps: Val, bnd: XalStrset, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(ps)) {
        stk
    } else {
        xal_uses_specs(tail(ps), bnd, (if pairp(head(ps)) { xal_uses_push(xal_list_tail(head(ps), 2), bnd, stk) } else { stk }))
    }
}

/// Pushes the refinement predicates of every variant's fields in a `data` declaration.
pub fn xal_uses_variant_specs(vs: Val, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(vs)) {
        stk
    } else {
        xal_uses_variant_specs(tail(vs), if pairp(head(vs)) {
            xal_uses_specs(xal_list_tail(head(vs), 1), HashMap::new(), stk)
        } else {
            stk
        })
    }
}

/// Call heads of the default method bodies a trait declaration carries; its signatures declare no calls.
pub fn xal_trait_uses(ms: Val, acc: XalStrset) -> XalStrset {
    if (!pairp(ms)) {
        acc
    } else {
        xal_trait_uses(tail(ms), if (pairp(head(ms)) &&
                symbolp(head(head(ms))) &&
                al_truthy(&({
                    let h = string_downcase(head(head(ms)).to_string());
                    al_or(xal_head2_p(h, "def", "def-"), || xal_head2_p(h, "defun", "defun-local"))
                }))) {
            xal_form_uses(head(ms), acc)
        } else {
            acc
        })
    }
}

/// Call heads of an impl block's method definitions.
pub fn xal_impl_uses(ms: Val, acc: XalStrset) -> XalStrset {
    if (!pairp(ms)) {
        acc
    } else {
        xal_impl_uses(tail(ms), (if pairp(head(ms)) { xal_form_uses(head(ms), acc) } else { acc }))
    }
}

/// Call heads of a whole module body.
pub fn xal_mod_body_uses(body: Val, acc: XalStrset) -> XalStrset {
    if (!pairp(body)) {
        acc
    } else {
        xal_mod_body_uses(tail(body), xal_form_uses(head(body), acc))
    }
}

/// Lowercase method names of the `(trait ...)` forms of a module body.
pub fn xal_mod_own_methods(body: Val, acc: XalStrset) -> XalStrset {
    if (!pairp(body)) {
        acc
    } else {
        xal_mod_own_methods(tail(body), if (xal_form_head(head(body)) == "trait") {
            xal_sym_set_loop(xal_spec_heads(xal_list_tail(head(body), 2), None, None), acc)
        } else {
            acc
        })
    }
}

/// Method names a trait body declares: a signature names itself by its head, a default method by the name after
/// `def`, while a `:super` keyword and the supertrait spec that follows it name no method at all.
pub fn xal_spec_heads(ms: Val, skip: bool, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(ms)) {
        acc
    } else {
        let x = head(ms);
        let kw = if symbolp(x) {
            (if (!x.is_none()) { xal_kw_name_p(x.to_string()) } else { None })
        } else {
            None
        };
        let nm = (if (al_truthy(&(skip)) || al_truthy(&(kw))) { None } else { xal_trait_elem_name(x) });
        xal_spec_heads(tail(ms), kw, (if nm.is_none() { acc } else { cons(nm, acc) }))
    }
}

/// Method name of one trait body element, or nil when it declares none.
pub fn xal_trait_elem_name(x: Val) -> Val {
    if (!pairp(x)) {
        None
    } else if (!symbolp(head(x))) {
        None
    } else if al_truthy(&({
        let h = string_downcase(head(x).to_string());
        al_or(xal_head2_p(h, "def", "def-"), || xal_head2_p(h, "defun", "defun-local"))
    })) {
        let hdr = xal_list_nth(x, 1);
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
pub fn xal_kw_name_p(s: String) -> bool {
    (
        (s.len() > 1) &&
        ((&s[0..1] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == ":")
    )
}

/// `(name . description)` of each definition, macro, struct, data or type a module body declares, generated struct
/// and ADT helpers included (`make-<s>`, `<s>-p`, `<s>-<field>`, `<s>-with-<field>`, variant constructors and their
/// accessors), matching the compiler's `xa-mod-scan-body` names.
pub fn xal_mod_local_names(body: Val, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(body)) {
        acc
    } else {
        let f = head(body);
        let hn = xal_form_head(f);
        xal_mod_local_names(tail(body), (if ((al_truthy(&(xal_head2_p(hn, "def", "def-"))) ||
                al_truthy(&(xal_head2_p(hn, "defun", "defun-local"))) ||
                (hn == "defmacro")) &&
            pairp(tail(f))) { xal_named_def((if pairp(head(tail(f))) { head(head(tail(f))) } else { head(tail(f)) }), acc) } else { (if (al_truthy(&(xal_head2_p(hn, "struct", "defstruct"))) && pairp(tail(f))) { xal_struct_names(xal_decl_name(head(tail(f))), xal_list_tail(f, 2), acc) } else { (if ((hn == "data") && pairp(tail(f))) { xal_data_names(xal_decl_name(head(tail(f))), xal_list_tail(f, 2), acc) } else { (if ((hn == "type") && pairp(tail(f))) { xal_named_def(xal_decl_sym(head(tail(f))), acc) } else { acc }) }) }) }))
    }
}

/// Lowercase name of a `struct` / `data` / `type` header, which may carry type parameters.
pub fn xal_decl_name(hdr: Val) -> String {
    let s = xal_decl_sym(hdr);
    if symbolp(s) {
        string_downcase(s.to_string())
    } else {
        ""
    }
}

/// Head symbol of a declaration header, plain or parameterized.
pub fn xal_decl_sym(hdr: Val) -> Val {
    if (pairp(hdr) && symbolp(head(hdr))) {
        head(hdr)
    } else {
        hdr
    }
}

/// Records one declared name with its description, skipping anything that is not a symbol.
pub fn xal_named_def(s: Val, acc: Vec<Val>) -> Vec<Val> {
    if ((!symbolp(s)) || s.is_none()) {
        acc
    } else {
        let nm = string_downcase(s.to_string());
        cons(cons(nm, concat("the definition of ", nm)), acc)
    }
}

/// Records a struct's own name plus every helper its expansion generates.
pub fn xal_struct_names(nm: String, fields: Val, acc: Vec<Val>) -> Vec<Val> {
    if (nm.len() == 0) {
        acc
    } else {
        xal_field_names(nm, fields, cons(
            cons(nm, concat("the definition of ", nm)),
            cons(
                cons(concat("make-", nm), concat("the definition of make-", nm)),
                cons(cons(concat(nm, "-p"), concat("the definition of ", concat(nm, "-p"))), acc)
            )
        ))
    }
}

/// Records the accessor and updater of each struct field.
pub fn xal_field_names(nm: String, fields: Val, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(fields)) {
        acc
    } else {
        xal_field_names(nm, tail(fields), {
            let fn_ = xal_decl_name(head(fields));
            if (fn_.len() == 0) {
                acc
            } else {
                cons(
                    cons(concat(nm, concat("-", fn_)), concat("the definition of ", concat(nm, concat("-", fn_)))),
                    cons(
                        cons(
                            concat(nm, concat("-with-", fn_)),
                            concat("the definition of ", concat(nm, concat("-with-", fn_)))
                        ),
                        acc
                    )
                )
            }
        })
    }
}

/// Records an ADT's own name, its predicate and every variant constructor, predicate and field accessor.
pub fn xal_data_names(nm: String, vars: Val, acc: Vec<Val>) -> Vec<Val> {
    if (nm.len() == 0) {
        acc
    } else {
        xal_variant_names(vars, cons(
            cons(nm, concat("the definition of ", nm)),
            cons(cons(concat(nm, "-p"), concat("the definition of ", concat(nm, "-p"))), acc)
        ))
    }
}

/// Records one ADT variant's constructor, predicate and field accessors.
pub fn xal_variant_names(vars: Val, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(vars)) {
        acc
    } else {
        xal_variant_names(tail(vars), {
            let vn = (if pairp(head(vars)) { xal_decl_name(head(head(vars))) } else { xal_decl_name(head(vars)) });
            if (vn.len() == 0) {
                acc
            } else {
                xal_variant_fields(vn, xal_list_tail(head(vars), 1), cons(
                    cons(vn, concat("the definition of ", vn)),
                    cons(cons(concat(vn, "-p"), concat("the definition of ", concat(vn, "-p"))), acc)
                ))
            }
        })
    }
}

/// Records the accessor of each ADT variant field; a variant has no `-with-` updater, unlike a struct field.
pub fn xal_variant_fields(nm: String, fields: Val, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(fields)) {
        acc
    } else {
        xal_variant_fields(nm, tail(fields), {
            let fn_ = xal_decl_name(head(fields));
            if (fn_.len() == 0) {
                acc
            } else {
                cons(
                    cons(concat(nm, concat("-", fn_)), concat("the definition of ", concat(nm, concat("-", fn_)))),
                    acc
                )
            }
        })
    }
}

/// Owner map of module-scope captures across all unit sources: each name a `(module ...)` body binds unqualified (an
/// import, a definition or a macro, not its own trait methods) and also uses, as `name -> (unit . description)`, so a
/// top-level trait method of any unit named like it is rejected as the compiler's `xa-mod-chk-scope-traits` rejects it
/// within one unit. Read only when some unit declares a trait.
// !caps: !fs-ro
pub fn xal_scope_owner_map(paths: XalStrlist, mod_exps: HashMap<String, XalStrlist>, i: i64, acc: HashMap<String, Val>) -> Val {
    if paths.is_none() {
        acc
    } else {
        let src = read_file(head(paths));
        let n = (if stringp(src) { src.len() } else { 0 });
        let r = if ((n > 0) && (string_find(string_downcase(src), "module", 0) >= 0)) {
            try_parse_lisp((&src[xal_skip_shebang(src, n)..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            None
        };
        xal_scope_owner_map(tail(paths), mod_exps, al_wrap((i + 1)), if ((!r.is_none()) && al_eq(al_at(r, 0), sym("ok"))) {
            xal_unit_scope_owners(al_at(r, 1), mod_exps, i, acc)
        } else {
            acc
        })
    }
}

/// Adds the module-scope bindings of each `(module ...)` form of one parsed unit to `acc` (see `xal-scope-owner-map`).
pub fn xal_unit_scope_owners(forms: Vec<Val>, mod_exps: HashMap<String, XalStrlist>, i: i64, acc: HashMap<String, Val>) -> HashMap<String, Val> {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        xal_unit_scope_owners(tail(forms), mod_exps, i, if ((xal_form_head(f) == "module") &&
                pairp(tail(f)) &&
                symbolp(head(tail(f))) &&
                (!head(tail(f)).is_none())) {
            {
                let body = tail(tail(f));
                xal_put_scope_owners(xal_mod_import_names(body, mod_exps, xal_mod_local_names(body, None)), xal_mod_body_uses(body, HashMap::new()), xal_mod_own_methods(body, HashMap::new()), string_downcase(head(tail(f)).to_string()), i, acc)
            }
        } else {
            acc
        })
    }
}

/// Records `name -> (unit . "<description> in module <m>")` for every binding of `binds` the module body uses and
/// that is not one of its own trait methods.
pub fn xal_put_scope_owners(binds: Vec<Val>, uses: XalStrset, own: XalStrset, mname: String, i: i64, acc: HashMap<String, Val>) -> HashMap<String, Val> {
    if binds.is_none() {
        acc
    } else {
        xal_put_scope_owners(tail(binds), uses, own, mname, i, {
            let nm = head(head(binds));
            if (uses.contains_key(nm) && (!own.contains_key(nm))) {
                map_put(acc, nm, cons(i, concat(tail(head(binds)), " in module ", mname)))
            } else {
                acc
            }
        })
    }
}

/// Collects unqualified names bound by top-level `(import ...)` forms using `mod-exps`.
pub fn xal_import_names_loop(forms: Vec<Val>, mod_exps: HashMap<String, XalStrlist>, acc: XalStrlist) -> XalStrlist {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (!head(f).is_none()) &&
            (string_downcase(head(f).to_string()) == "import") &&
            pairp(tail(f)) &&
            symbolp(head(tail(f))) &&
            (!head(tail(f)).is_none())) {
            let tname = string_downcase(head(tail(f)).to_string());
            let op = xal_import_opts(tail(tail(f)), None, None, None);
            let has_as = head(op);
            let has_only = head(tail(op));
            let only_syms = tail(tail(op));
            if al_truthy(&(has_as)) {
                xal_import_names_loop(tail(forms), mod_exps, acc)
            } else if al_truthy(&(has_only)) {
                xal_import_names_loop(tail(forms), mod_exps, xal_sym_names_lower(only_syms, acc))
            } else {
                xal_import_names_loop(tail(forms), mod_exps, xal_str_prepend(al_map_get_or(mod_exps, tname, None), acc))
            }
        } else {
            xal_import_names_loop(tail(forms), mod_exps, acc)
        }
    }
}

/// Unqualified imported names of one unit source (handles uppercase `IMPORT` and `|...|`-escaped spellings).
pub fn xal_src_unqual_import_names(src: String, mod_exps: HashMap<String, XalStrlist>) -> XalStrlist {
    if (!((bytes_find_byte(src, 0, 124) >= 0) || (string_find(string_downcase(src), "import", 0) >= 0))) {
        None
    } else {
        let n = src.len();
        let r = try_parse_lisp((&src[xal_skip_shebang(src, n)..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        if al_eq(al_at(r, 0), sym("ok")) {
            xal_import_names_loop(al_at(r, 1), mod_exps, None)
        } else {
            None
        }
    }
}

/// Owner map of unqualified top-level imported names across all unit sources. Read only when some unit declares a trait.
// !caps: !fs-ro
pub fn xal_import_owner_map(paths: XalStrlist, mod_exps: HashMap<String, XalStrlist>, i: i64, acc: HashMap<String, i64>) -> Val {
    if paths.is_none() {
        acc
    } else {
        let src = read_file(head(paths));
        xal_import_owner_map(tail(paths), mod_exps, al_wrap((i + 1)), if stringp(src) {
            xal_put_owner(xal_src_unqual_import_names(src, mod_exps), i, acc)
        } else {
            acc
        })
    }
}

/// Records unit `i` as the owner of every name in `names`.
pub fn xal_put_owner(names: XalStrlist, i: i64, acc: HashMap<String, i64>) -> HashMap<String, i64> {
    if names.is_none() {
        acc
    } else {
        xal_put_owner(tail(names), i, map_put(acc, head(names), i))
    }
}

/// Whether a unit's effective source is an authenticated `.xme` macro expansion rather than a user source file: only
/// those carry the compiler's module privacy record, and only their compile and interface entry points read one.
pub fn xal_xme_source_p(path: String) -> bool {
    let n = path.len();
    (if (n > 4) { string_eq_at(path, al_wrap((n - 4)), ".xme") } else { None })
}

/// The `-xme` entry name for an authenticated macro expansion, or `fn` unchanged for a user source file.
pub fn xal_xme_call_fn(fn_: String, path: String) -> String {
    if al_truthy(&(xal_xme_source_p(path))) {
        concat(fn_, "-xme")
    } else {
        fn_
    }
}

/// Copies `(name -> unit-idx)` entries for `ks` from `src` into `dst`.
pub fn xal_merge_owner_keys(ks: XalStrlist, src: HashMap<String, i64>, dst: HashMap<String, i64>) -> HashMap<String, i64> {
    if ks.is_none() {
        dst
    } else {
        xal_merge_owner_keys(tail(ks), src, map_put(dst, head(ks), src.get(head(ks))))
    }
}

