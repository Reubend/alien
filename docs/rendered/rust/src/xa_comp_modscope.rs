// [Alien pure view (rust) | 158 fns, 0 structs | 17 effectful]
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Lowercase method names of the `(trait ...)` forms in a module body, as an AVL set.
pub fn xa_mod_own_trait_methods(body: Val, acc: Val) -> Val {
    if pairp(body).is_none() {
        acc
    } else {
        xa_mod_own_trait_methods(tail(body), if (xa_mpm_head(head(body)) == "trait") {
            xa_mpm_put_syms(xa_mod_spec_heads(xa_list_tail_safe(head(body), 2), None, None), acc)
        } else {
            acc
        })
    }
}

/// Method names a trait body declares: a signature names itself by its head, a default method by the name after
/// `def`, while a `:super` keyword and the supertrait spec that follows it name no method at all.
pub fn xa_mod_spec_heads(ms: Val, skip: Val, acc: Val) -> Val {
    if pairp(ms).is_none() {
        acc
    } else {
        let x = head(ms);
        let kw = if symbolp(x) {
            (if (!x.is_none()) { xa_mod_kw_name_p(x.to_string()) } else { None })
        } else {
            None
        };
        let nm = (if (al_truthy(&(skip)) || al_truthy(&(kw))) { None } else { xa_mod_trait_elem_name(x) });
        xa_mod_spec_heads(tail(ms), kw, (if nm.is_none() { acc } else { cons(nm, acc) }))
    }
}

/// Method name of one trait body element, or nil when it declares none.
pub fn xa_mod_trait_elem_name(x: Val) -> Val {
    if pairp(x).is_none() {
        None
    } else if symbolp(head(x)).is_none() {
        None
    } else if al_truthy(&(xa_str_in(string_downcase(head(x).to_string()), "def", "def-", "defun", "defun-local"))) {
        xa_def_hdr_name(xa_list_nth_safe(x, 1))
    } else if (string_find(head(x).to_string(), "/", 0) >= 0) {
        None
    } else {
        head(x)
    }
}

/// Whether a symbol name is a keyword (`:super`).
pub fn xa_mod_kw_name_p(s: Val) -> Val {
    (
        (s.len() > 1) &&
        ((&s[0..1] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == ":")
    )
}

/// Tail of `x` after `n` elements, or nil when the structure runs out (improper lists included).
pub fn xa_list_tail_safe(x: Val, n: Val) -> Val {
    if pairp(x).is_none() {
        None
    } else if (n <= 0) {
        x
    } else {
        xa_list_tail_safe(tail(x), (n - 1))
    }
}

/// Element `n` of `x`, or nil when `x` is shorter or improper.
pub fn xa_list_nth_safe(x: Val, n: Val) -> Val {
    let tl = xa_list_tail_safe(x, n);
    if pairp(tl) {
        head(tl)
    } else {
        None
    }
}

/// Adds the lowercase names a `let`-style binding list binds to `bnd`, typed binders `((name T) init)` included.
pub fn xa_mod_uses_bind_names(bs: Val, bnd: Val) -> Val {
    if pairp(bs).is_none() {
        bnd
    } else {
        xa_mod_uses_bind_names(tail(bs), xa_mod_uses_bind_one(xa_mod_uses_bind_name(head(bs)), bnd))
    }
}

/// The name one binding pair binds, plain `(name init)` or typed `((name T) init)`, or nil.
pub fn xa_mod_uses_bind_name(b: Val) -> Val {
    if pairp(b).is_none() {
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
pub fn xa_mod_uses_bind_one(nm: Val, bnd: Val) -> Val {
    if nm.is_none() {
        bnd
    } else {
        xa_avl_put(string_downcase(nm.to_string()), true, bnd)
    }
}

/// Adds every lowercase symbol of a parameter list to `bnd`.
pub fn xa_mod_uses_pat_names(stk: Val, bnd: Val) -> Val {
    if stk.is_none() {
        bnd
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if (symbolp(x) && (!x.is_none())) {
            xa_mod_uses_pat_names(rem, xa_avl_put(string_downcase(x.to_string()), true, bnd))
        } else if pairp(x) {
            xa_mod_uses_pat_names(cons(head(x), cons(tail(x), rem)), bnd)
        } else {
            xa_mod_uses_pat_names(rem, bnd)
        }
    }
}

/// Queues sub-patterns and adds record pun binders from record pattern field items `fs` without throwing on malformed input.
pub fn xa_mod_pat_rec_fields(fs: Val, stk: Val, bnd: Val) -> Val {
    if pairp(fs).is_none() {
        cons(stk, bnd)
    } else {
        let it = head(fs);
        let n = (if (pairp(it) && al_truthy(&(xa_proper_list_p(it)))) { xa_list_len(it) } else { 0 });
        if (n == 1) {
            let ks = xa_rec_kw_name(head(it));
            if ks.is_none() {
                xa_mod_pat_rec_fields(tail(fs), stk, bnd)
            } else {
                let nm = string_downcase((&ks[1..ks.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                xa_mod_pat_rec_fields(tail(fs), stk, (if al_truthy(&(xa_str_in(nm, "_", "nil", "t"))) { bnd } else { xa_avl_put(nm, true, bnd) }))
            }
        } else if (n == 2) {
            xa_mod_pat_rec_fields(tail(fs), cons(nth(1, it), stk), bnd)
        } else if ((n == 3) || (n == 4)) {
            xa_mod_pat_rec_fields(tail(fs), cons(nth(2, it), stk), bnd)
        } else {
            xa_mod_pat_rec_fields(tail(fs), stk, bnd)
        }
    }
}

/// Explicit-stack walk extracting every lowercase binder name of pattern worklist `stk` into AVL set `bnd`
/// (handling `record` puns/defaults, `(: p T)` type patterns, and skipping `quote`, `__xa_vec_lit`, and `_`/`nil`/`t`).
pub fn xa_mod_pat_bind_loop(stk: Val, bnd: Val) -> Val {
    if stk.is_none() {
        bnd
    } else {
        let p = head(stk);
        let rem = tail(stk);
        if (p.is_none() || al_eq(p, true) || numberp(p) || stringp(p)) {
            xa_mod_pat_bind_loop(rem, bnd)
        } else if symbolp(p) {
            let sn = string_downcase(p.to_string());
            xa_mod_pat_bind_loop(rem, (if al_truthy(&(xa_str_in(sn, "_", "nil", "t"))) { bnd } else { xa_avl_put(sn, true, bnd) }))
        } else if pairp(p) {
            let hn = if (symbolp(head(p)) && (!head(p).is_none())) {
                string_downcase(head(p).to_string())
            } else {
                ""
            };
            if al_truthy(&(xa_str_in(hn, "quote", "__xa_vec_lit"))) {
                xa_mod_pat_bind_loop(rem, bnd)
            } else if (hn == ":") {
                xa_mod_pat_bind_loop((if pairp(tail(p)) { cons(nth(1, p), rem) } else { rem }), bnd)
            } else if (hn == "record") {
                let pr = xa_mod_pat_rec_fields(tail(p), rem, bnd);
                xa_mod_pat_bind_loop(head(pr), tail(pr))
            } else {
                xa_mod_pat_bind_loop(xa_mod_push_any(tail(p), rem), bnd)
            }
        } else {
            xa_mod_pat_bind_loop(rem, bnd)
        }
    }
}

/// Adds the binder names of one match clause pattern `pat` to `bnd` (bare top-level `else` catch-all binds nothing).
pub fn xa_mod_clause_pat_bind_avl(pat: Val, bnd: Val) -> Val {
    if (symbolp(pat) && (!pat.is_none()) && (string_downcase(pat.to_string()) == "else")) {
        bnd
    } else {
        xa_mod_pat_bind_loop(vec![pat], bnd)
    }
}

/// Pushes each element of `xs` onto the call-head work stack under binder set `bnd`.
pub fn xa_mod_uses_push(xs: Val, bnd: Val, stk: Val) -> Val {
    if pairp(xs).is_none() {
        stk
    } else {
        xa_mod_uses_push(tail(xs), bnd, cons(cons(head(xs), bnd), stk))
    }
}

/// Pushes each clause body of a `match` / `recv-match` (`patp`: under the pattern's variables, with `(:after ms)`
/// timeouts when `isrecv` and record defaults scanned under outer `bnd`) or of a `case` (keys are data).
pub fn xa_mod_uses_clauses(cs: Val, bnd: Val, patp: Val, isrecv: Val, stk: Val) -> Val {
    if pairp(cs).is_none() {
        stk
    } else {
        xa_mod_uses_clauses(tail(cs), bnd, patp, isrecv, {
            let c = head(cs);
            if pairp(c).is_none() {
                stk
            } else if (al_truthy(&(isrecv)) &&
                pairp(head(c)) &&
                symbolp(head(head(c))) &&
                (string_downcase(head(head(c)).to_string()) == ":after") &&
                pairp(tail(head(c)))) {
                xa_mod_uses_push(xa_list_tail_safe(c, 1), bnd, cons(cons(nth(1, head(c)), bnd), stk))
            } else {
                xa_mod_uses_push(xa_list_tail_safe(c, 1), (if al_truthy(&(patp)) { xa_mod_clause_pat_bind_avl(head(c), bnd) } else { bnd }), (if al_truthy(&(patp)) { xa_mod_uses_push(xa_mpat_dflt_exprs(head(c)), bnd, stk) } else { stk }))
            }
        })
    }
}

/// Pushes `if-some` / `when-some` sequential initializers, then-branch (under new binders), and optional else (outer `bnd`).
pub fn xa_mod_uses_some(x: Val, hn: Val, bnd: Val, rem: Val) -> Val {
    let spec = xa_list_nth_safe(x, 1);
    let bs = (if (pairp(spec) && symbolp(head(spec))) { vec![spec] } else { spec });
    let nb = xa_mod_uses_bind_names(bs, bnd);
    let rest = xa_list_tail_safe(x, 2);
    let s0 = if (hn == "if-some") {
        {
            let s1 = (if (pairp(rest) && pairp(tail(rest))) { cons(cons(nth(1, rest), bnd), rem) } else { rem });
            if pairp(rest) {
                cons(cons(head(rest), nb), s1)
            } else {
                s1
            }
        }
    } else {
        xa_mod_uses_push(rest, nb, rem)
    };
    xa_mod_uses_let_inits(bs, true, bnd, s0)
}

/// Pushes `if-match` / `when-match` scrutinee, record defaults, then/body (under pattern binders), and optional else (outer `bnd`).
pub fn xa_mod_uses_ifmatch(x: Val, hn: Val, bnd: Val, rem: Val) -> Val {
    let pat = xa_list_nth_safe(x, 1);
    let scr = xa_list_nth_safe(x, 2);
    let rest = xa_list_tail_safe(x, 3);
    let nb = xa_mod_pat_bind_loop(vec![pat], bnd);
    let s0 = if (hn == "if-match") {
        {
            let s1 = (if (pairp(rest) && pairp(tail(rest))) { cons(cons(nth(1, rest), bnd), rem) } else { rem });
            if pairp(rest) {
                cons(cons(head(rest), nb), s1)
            } else {
                s1
            }
        }
    } else {
        xa_mod_uses_push(rest, nb, rem)
    };
    cons(cons(scr, bnd), xa_mod_uses_push(xa_mpat_dflt_exprs(pat), bnd, s0))
}

/// Lowercase names called in head position by the work stack's expressions, as an AVL set. Lexically bound names
/// (parameters, `let` / `bind` / `lambda` / `match` / `if-some` / `if-match` binders) and quoted data never count:
/// only a call of a free name can be captured by a module-scope binding of that name. Threading steps (`->>`, `->`)
/// name functions in argument position, and `quasiquote` templates are code wherever they unquote, so both are scanned.
pub fn xa_mod_uses_loop(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let it = head(stk);
        let x = head(it);
        let bnd = tail(it);
        let rem = tail(stk);
        let hn = (if pairp(x) { xa_mpm_head(x) } else { "" });
        if pairp(x).is_none() {
            xa_mod_uses_loop(rem, acc)
        } else if al_truthy(&(xa_str_in(hn, "quote", "__xa_vec_lit"))) {
            xa_mod_uses_loop(rem, acc)
        } else if (hn == "quasiquote") {
            xa_mod_uses_loop(xa_mod_uses_push(xa_chk_push_qq_unq_raw(vec![cons(xa_list_nth_safe(x, 1), 0)], None), bnd, rem), acc)
        } else if al_truthy(&(xa_str_in(hn, "let", "let*", "par-let"))) {
            xa_mod_uses_loop(xa_mod_uses_let(x, hn, bnd, rem), acc)
        } else if al_truthy(&(xa_str_in(hn, "lambda", "bind", "mv-let"))) {
            xa_mod_uses_loop(xa_mod_uses_push(xa_list_tail_safe(x, (if (hn == "lambda") { 2 } else { 3 })), xa_mod_uses_pat_names(vec![xa_list_nth_safe(x, 1)], bnd), (if (hn == "lambda") { rem } else { xa_mod_uses_push(vec![xa_list_nth_safe(x, 2)], bnd, rem) })), acc)
        } else if (hn == "match") {
            xa_mod_uses_loop(xa_mod_uses_clauses(xa_list_tail_safe(x, 2), bnd, true, None, xa_mod_uses_push(vec![xa_list_nth_safe(x, 1)], bnd, rem)), acc)
        } else if (hn == "recv-match") {
            xa_mod_uses_loop(xa_mod_uses_clauses(xa_list_tail_safe(x, 1), bnd, true, true, rem), acc)
        } else if al_truthy(&(xa_str_in(hn, "if-some", "when-some"))) {
            xa_mod_uses_loop(xa_mod_uses_some(x, hn, bnd, rem), acc)
        } else if al_truthy(&(xa_str_in(hn, "if-match", "when-match"))) {
            xa_mod_uses_loop(xa_mod_uses_ifmatch(x, hn, bnd, rem), acc)
        } else if (hn == "case") {
            xa_mod_uses_loop(xa_mod_uses_clauses(xa_list_tail_safe(x, 2), bnd, None, None, xa_mod_uses_push(vec![xa_list_nth_safe(x, 1)], bnd, rem)), acc)
        } else if (hn == "cond") {
            xa_mod_uses_loop(xa_mod_uses_cond_clauses(xa_list_tail_safe(x, 1), bnd, rem), acc)
        } else if al_truthy(&(xa_str_in(hn, "->>", "->"))) {
            xa_mod_uses_loop(xa_mod_uses_steps(xa_list_tail_safe(x, 1), bnd, rem), acc)
        } else {
            let h = head(x);
            let nm = (if (symbolp(h) && (!h.is_none())) { string_downcase(h.to_string()) } else { None });
            let acc2 = if (nm.is_none() || (!((xa_sb_has_p(nm, bnd)).is_none()))) {
                acc
            } else {
                xa_avl_put(nm, true, acc)
            };
            xa_mod_uses_loop(xa_mod_uses_push((if pairp(h) { x } else { xa_list_tail_safe(x, 1) }), bnd, rem), acc2)
        }
    }
}

/// Pushes a `let` family form: the body sees every binder, while a `let*` initializer sees only the binders before
/// it and a `let` or `par-let` initializer only the outer ones.
pub fn xa_mod_uses_let(x: Val, hn: Val, bnd: Val, rem: Val) -> Val {
    let bs = xa_list_nth_safe(x, 1);
    let nb = xa_mod_uses_bind_names(bs, bnd);
    xa_mod_uses_let_inits(bs, (hn == "let*"), bnd, xa_mod_uses_push(xa_list_tail_safe(x, 2), nb, rem))
}

/// Pushes each initializer of a binding list under the binders in scope for it.
pub fn xa_mod_uses_let_inits(bs: Val, seq: Val, bnd: Val, stk: Val) -> Val {
    if pairp(bs).is_none() {
        stk
    } else {
        xa_mod_uses_let_inits(tail(bs), seq, if al_truthy(&(seq)) {
            xa_mod_uses_bind_one(xa_mod_uses_bind_name(head(bs)), bnd)
        } else {
            bnd
        }, xa_mod_uses_push(xa_list_tail_safe(head(bs), 1), bnd, stk))
    }
}

/// Pushes the steps of a `->>` / `->` chain: a bare symbol step names the function the chain calls.
pub fn xa_mod_uses_steps(xs: Val, bnd: Val, stk: Val) -> Val {
    if pairp(xs).is_none() {
        stk
    } else {
        xa_mod_uses_steps(tail(xs), bnd, if (symbolp(head(xs)) && (!head(xs).is_none())) {
            cons(cons(vec![head(xs)], bnd), stk)
        } else {
            cons(cons(head(xs), bnd), stk)
        })
    }
}

/// Pushes every element of each `cond` clause: a clause is a test plus body forms, never a call.
pub fn xa_mod_uses_cond_clauses(cs: Val, bnd: Val, stk: Val) -> Val {
    if pairp(cs).is_none() {
        stk
    } else {
        xa_mod_uses_cond_clauses(tail(cs), bnd, (if pairp(head(cs)) { xa_mod_uses_push(head(cs), bnd, stk) } else { stk }))
    }
}

/// Body forms of a definition: the `-> <type>` return annotation and the effect tags that follow it name types and
/// effects, not calls, so the scanner starts after them.
pub fn xa_mod_def_body(rest: Val) -> Val {
    if pairp(rest).is_none() {
        None
    } else if (symbolp(head(rest)) && (head(rest).to_string() == "->")) {
        xa_mod_def_body(xa_list_tail_safe(rest, 2))
    } else if al_truthy(&(xa_mod_eff_form_p(head(rest)))) {
        xa_mod_def_body(tail(rest))
    } else {
        rest
    }
}

/// Whether a form is an effect tag (`!io`) or a list of them.
pub fn xa_mod_eff_form_p(x: Val) -> Val {
    if (symbolp(x) && (!x.is_none())) {
        xa_mod_bang_name_p(x.to_string())
    } else if (pairp(x) && symbolp(head(x)) && (!head(x).is_none())) {
        xa_mod_bang_name_p(head(x).to_string())
    } else {
        None
    }
}

/// Whether a symbol name starts with `!`.
pub fn xa_mod_bang_name_p(s: Val) -> Val {
    (
        (s.len() > 1) &&
        ((&s[0..1] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "!")
    )
}

/// Adds the lowercase parameter names of a definition header's parameter list to `bnd`.
pub fn xa_mod_uses_param_names(ps: Val, bnd: Val) -> Val {
    if pairp(ps).is_none() {
        bnd
    } else {
        xa_mod_uses_param_names(tail(ps), {
            let p = head(ps);
            if (symbolp(p) && (!p.is_none())) {
                xa_avl_put(string_downcase(p.to_string()), true, bnd)
            } else if (pairp(p) && symbolp(head(p)) && (!head(p).is_none())) {
                xa_avl_put(string_downcase(head(p).to_string()), true, bnd)
            } else {
                bnd
            }
        })
    }
}

/// Call heads of one module-body form: a definition's body under its parameter names, an impl block's methods, or a
/// top-level expression. A `defmacro` body is walked raw (every symbol of a template can become a call head), and
/// declarations and `import` / `export` clauses name nothing the body calls.
pub fn xa_mod_form_uses(f: Val, acc: Val) -> Val {
    let hn = xa_mpm_head(f);
    if al_truthy(&(xa_str_in(hn, "import", "export", "type"))) {
        acc
    } else if al_truthy(&(xa_str_in(hn, "struct", "defstruct"))) {
        xa_mod_uses_loop(xa_mod_uses_specs(xa_list_tail_safe(f, 2), None, None), acc)
    } else if (hn == "data") {
        xa_mod_uses_loop(xa_mod_uses_variant_specs(xa_list_tail_safe(f, 2), None), acc)
    } else if (hn == "trait") {
        xa_mod_trait_uses(xa_list_tail_safe(f, 2), acc)
    } else if ((hn == "defmacro") && pairp(tail(f))) {
        xa_mpm_sym_set_loop(vec![xa_list_tail_safe(f, 2)], acc)
    } else if (al_truthy(&(xa_str_in(hn, "def", "def-", "defun", "defun-local"))) && pairp(tail(f))) {
        let bnd = xa_mod_uses_param_names(xa_list_nth_safe(f, 2), None);
        xa_mod_uses_loop(xa_mod_uses_push(xa_mod_def_body(xa_list_tail_safe(f, 3)), bnd, xa_mod_uses_specs(xa_list_nth_safe(f, 2), bnd, None)), acc)
    } else if ((hn == "impl") && pairp(tail(f))) {
        xa_mod_impl_uses(xa_list_tail_safe(f, 2), acc)
    } else {
        xa_mod_uses_loop(vec![cons(f, None)], acc)
    }
}

/// Pushes the refinement predicate of each `(name type pred ...)` spec: a predicate is code, a type is not.
pub fn xa_mod_uses_specs(ps: Val, bnd: Val, stk: Val) -> Val {
    if pairp(ps).is_none() {
        stk
    } else {
        xa_mod_uses_specs(tail(ps), bnd, (if pairp(head(ps)) { xa_mod_uses_push(xa_list_tail_safe(head(ps), 2), bnd, stk) } else { stk }))
    }
}

/// Pushes the refinement predicates of every variant's fields in a `data` declaration.
pub fn xa_mod_uses_variant_specs(vs: Val, stk: Val) -> Val {
    if pairp(vs).is_none() {
        stk
    } else {
        xa_mod_uses_variant_specs(tail(vs), if pairp(head(vs)) {
            xa_mod_uses_specs(xa_list_tail_safe(head(vs), 1), None, stk)
        } else {
            stk
        })
    }
}

/// Call heads of the default method bodies a trait declaration carries; its signatures declare no calls.
pub fn xa_mod_trait_uses(ms: Val, acc: Val) -> Val {
    if pairp(ms).is_none() {
        acc
    } else {
        xa_mod_trait_uses(tail(ms), if (pairp(head(ms)) &&
                symbolp(head(head(ms))) &&
                al_truthy(&(xa_str_in(string_downcase(head(head(ms)).to_string()), "def", "def-", "defun", "defun-local")))) {
            xa_mod_form_uses(head(ms), acc)
        } else {
            acc
        })
    }
}

/// Call heads of an impl block's method definitions.
pub fn xa_mod_impl_uses(ms: Val, acc: Val) -> Val {
    if pairp(ms).is_none() {
        acc
    } else {
        xa_mod_impl_uses(tail(ms), (if pairp(head(ms)) { xa_mod_form_uses(head(ms), acc) } else { acc }))
    }
}

/// Call heads of a whole module body.
pub fn xa_mod_body_uses(body: Val, acc: Val) -> Val {
    if pairp(body).is_none() {
        acc
    } else {
        xa_mod_body_uses(tail(body), xa_mod_form_uses(head(body), acc))
    }
}

/// Adds each name of `ks` the module body calls to `acc` as `name -> "<what> in module <mname>"`, skipping the
/// methods of its own traits (`own`), which shadow a top-level trait's method of the same name by design; `pfx` is
/// nil for the body's own definitions and macros or the module an unqualified import binds `ks` from.
pub fn xa_mod_scope_binds(ks: Val, own: Val, uses: Val, pfx: Val, mname: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_mod_scope_binds(tail(ks), own, uses, pfx, mname, if (al_truthy(&(xa_sb_has_p(head(ks), own))) || (xa_sb_has_p(head(ks), uses)).is_none()) {
            acc
        } else {
            xa_avl_put(
                head(ks),
                concat(if pfx.is_none() {
                    concat("the definition of ", head(ks))
                } else {
                    concat("imported ", concat(pfx, concat("/", head(ks))))
                }, concat(" in module ", mname)),
                acc
            )
        })
    }
}

/// Adds the names each unqualified `(import ...)` clause of a module body binds and calls (`:only` names, or every
/// export when there is neither `:as` nor `:only`) to `acc` through `xa-mod-scope-binds`.
pub fn xa_mod_import_binds(body: Val, modmap: Val, uses: Val, mname: Val, acc: Val) -> Val {
    if pairp(body).is_none() {
        acc
    } else {
        let f = head(body);
        let tname = if ((xa_mpm_head(f) == "import") && pairp(tail(f)) && symbolp(nth(1, f))) {
            string_downcase((nth(1, f)).to_string())
        } else {
            None
        };
        let mhit = (if tname.is_none() { None } else { xa_avl_get(tname, modmap) });
        let expmap = (if mhit.is_none() { None } else { nth(0, tail(mhit)) });
        let opts = if mhit.is_none() {
            None
        } else {
            xa_mod_parse_imp_opts(tail(tail(f)), tname, expmap, None, None, None)
        };
        let ks = if (opts.is_none() || (!((nth(0, opts)).is_none()))) {
            None
        } else {
            xa_avl_keys_stk(vec![(if al_truthy(&(nth(2, opts))) { nth(1, opts) } else { expmap })], None)
        };
        xa_mod_import_binds(tail(body), modmap, uses, mname, xa_mod_scope_binds(ks, None, uses, tname, mname, acc))
    }
}

/// Every unqualified name the `(module ...)` bodies of `forms` bind and call, merged into one map
/// `name -> "<what> in module <m>"` for the trait-method capture checks.
pub fn xa_mod_scope_binds_all(forms: Val, modmap: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        acc
    } else {
        let f = head(forms);
        let mname = if ((xa_mpm_head(f) == "module") && pairp(tail(f)) && symbolp(nth(1, f))) {
            string_downcase((nth(1, f)).to_string())
        } else {
            None
        };
        let mhit = (if mname.is_none() { None } else { xa_avl_get(mname, modmap) });
        let body = (if mhit.is_none() { None } else { tail(tail(f)) });
        let uses = (if mhit.is_none() { None } else { xa_mod_body_uses(body, None) });
        xa_mod_scope_binds_all(tail(forms), modmap, if uses.is_none() {
            acc
        } else {
            xa_mod_import_binds(body, modmap, uses, mname, xa_mod_scope_binds(xa_avl_keys_stk(vec![nth(1, tail(mhit))], None), xa_mod_own_trait_methods(body, None), uses, None, mname, acc))
        })
    }
}

/// Module-scope bindings of a unit's own modules, collected before macro expansion flattens them so every wave's
/// macro-generated top-level `(trait ...)` is checked against them too (`xa-umac-chk-scope-traits`).
pub fn xa_mod_scope_bind_map(forms: Val, ifm: Val) -> Val {
    let outer_types = xa_mod_ifm_types(ifm, None);
    let seed_mods = xa_mod_ifm_mods(ifm, None);
    let global_types = xa_mod_prescan_types(forms, outer_types);
    let global_decls = xa_mod_put_tdecls(xa_avl_keys_stk(vec![global_types], None), global_types, None);
    let mod_exptyps = xa_mod_prescan_mod_exptyps(
        forms,
        xa_mod_seed_exptyps(xa_avl_keys_stk(vec![seed_mods], None), seed_mods, None)
    );
    let col = xa_mod_collect_loop(forms, seed_mods, None, None, None, global_decls, mod_exptyps);
    xa_mod_scope_binds_all(forms, nth(0, col), None)
}

/// A trait method visible in a module body (a top-level trait's, or one a sibling interface seeds) may not be called
/// there under a name an unqualified binding of that body takes (a definition, a macro or an unqualified import),
/// exactly as at the top level: the binding would silently capture the call.
pub fn xa_mod_chk_scope_traits(forms: Val, ifm: Val, modmap: Val) -> Val {
    let binds = (if modmap.is_none() { None } else { xa_mod_scope_binds_all(forms, modmap, None) });
    if binds.is_none() {
        true
    } else {
        xa_umac_chk_scope_traits((if ifm.is_none() { forms } else { xa_append_fast(forms, ifm) }), binds)
    }
}

/// Rejects any top-level trait of `forms`, written or emitted by a macro wave, whose method name a module-scope
/// binding of `binds` takes and calls.
pub fn xa_umac_chk_scope_traits(forms: Val, binds: Val) -> Val {
    if binds.is_none() {
        true
    } else {
        let hit = xa_tr_macro_hit(xa_mod_trait_forms(forms, None), binds);
        if hit.is_none() {
            true
        } else {
            panic!("{}", concat("Trait error: method ", concat(head(hit), concat(" of trait ", concat(tail(hit), concat(" collides with ", tail(xa_avl_get(head(hit), binds))))))));
        }
    }
}

/// The top-level `(trait ...)` forms and seeded `__xa_trait_meta` records of `forms`, in order.
pub fn xa_mod_trait_forms(forms: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        reverse(acc)
    } else {
        let hn = xa_mpm_head(head(forms));
        xa_mod_trait_forms(tail(forms), if al_truthy(&(xa_str_in(hn, "trait", "__xa_trait_meta", "__xa_trait_meta2"))) {
            cons(head(forms), acc)
        } else {
            acc
        })
    }
}

/// Union the unit's written module privacy with its authenticated expansion metadata; written ownership wins.
pub fn xa_mod_unit_privmap(forms: Val, ifm: Val, xme: Val) -> Val {
    let own = if al_truthy(&(xa_mod_has_forms_p(forms))) {
        tail(xa_mod_unit_iface(forms, ifm))
    } else {
        None
    };
    if xme.is_none() {
        own
    } else {
        xa_mod_priv_union(xa_avl_keys_stk(vec![xme], None), xme, own)
    }
}

/// Adds the entries of `src` that `dst` does not already own.
pub fn xa_mod_priv_union(ks: Val, src: Val, dst: Val) -> Val {
    if ks.is_none() {
        dst
    } else {
        xa_mod_priv_union(tail(ks), src, if (xa_avl_get(head(ks), dst)).is_none() {
            xa_avl_put(head(ks), tail(xa_avl_get(head(ks), src)), dst)
        } else {
            dst
        })
    }
}

/// Write privacy, optional vector aliases, and optional module interface metas in the authenticated XME payload.
pub fn xa_mod_privmeta_src_ex(privmap: Val, aliases: Val, mod_metas: Val) -> Val {
    if (privmap.is_none() && aliases.is_none() && mod_metas.is_none()) {
        None
    } else {
        let pm = vec![sym("quote"), xa_mod_priv_alist(xa_avl_keys_stk(vec![privmap], None), privmap, None)];
        if (!mod_metas.is_none()) {
            vec![
                sym("__xa_mod_priv_meta"),
                pm,
                vec![sym("quote"), aliases],
                vec![sym("quote"), xa_xao_mod_metas_to_entries(mod_metas, None)]
            ]
        } else if aliases.is_none() {
            vec![sym("__xa_mod_priv_meta"), pm]
        } else {
            vec![sym("__xa_mod_priv_meta"), pm, vec![sym("quote"), aliases]]
        }
    }
}

/// `((name . owner) ...)` of a privacy map, in canonical key order.
pub fn xa_mod_priv_alist(ks: Val, privmap: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        xa_mod_priv_alist(tail(ks), privmap, cons(cons(head(ks), tail(xa_avl_get(head(ks), privmap))), acc))
    }
}

/// Whether `forms` carry a top-level privacy record.
pub fn xa_mod_has_privmeta_p(forms: Val) -> Val {
    if pairp(forms).is_none() {
        None
    } else if (xa_mpm_head(head(forms)) == "__xa_mod_priv_meta") {
        true
    } else {
        xa_mod_has_privmeta_p(tail(forms))
    }
}

/// Decode authenticated XME records into `(list forms privmap mod-metas)` with shared vector identity restored.
pub fn xa_mod_xao_xme_meta(forms: Val) -> Val {
    if xa_mod_has_privmeta_p(forms).is_none() {
        vec![forms, None, None]
    } else {
        xa_mod_xao_privmeta_loop(forms, None, None, None, None)
    }
}

/// Decode the authenticated XME records, returning `(forms . privmap)` with shared vector identity restored.
pub fn xa_mod_xao_privmeta(forms: Val) -> Val {
    let r = xa_mod_xao_xme_meta(forms);
    cons(nth(0, r), nth(1, r))
}

/// Separate metadata from code before restoring aliases; ordinary compiler entry points reject the record.
pub fn xa_mod_xao_privmeta_loop(forms: Val, pm: Val, aliases: Val, mods: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        vec![xa_xme_restore_aliases(reverse(acc), aliases), pm, mods]
    } else {
        let f = head(forms);
        if (xa_mpm_head(f) == "__xa_mod_priv_meta") {
            let a = xa_list_nth_safe(f, 2);
            let m = xa_list_nth_safe(f, 3);
            let nmods = if (pairp(m) && al_eq(head(m), sym("quote"))) {
                xa_append_fast(mods, xa_xao_read_pre_mods(xa_list_nth_safe(m, 1), None))
            } else {
                mods
            };
            xa_mod_xao_privmeta_loop(tail(forms), xa_mod_priv_from_src(xa_list_nth_safe(f, 1), pm), (if (pairp(a) && al_eq(head(a), sym("quote"))) { xa_list_nth_safe(a, 1) } else { aliases }), nmods, acc)
        } else {
            xa_mod_xao_privmeta_loop(tail(forms), pm, aliases, mods, cons(f, acc))
        }
    }
}

/// Rebuilds a privacy map from the `((name . owner) ...)` alist a printed record carries; entries of any other shape
/// are ignored, and a hand-written record can only make more names private, never fewer.
pub fn xa_mod_priv_from_src(x: Val, pm: Val) -> Val {
    xa_mod_priv_put_alist((if ((xa_mpm_head(x) == "quote") && pairp(tail(x))) { xa_list_nth_safe(x, 1) } else { x }), pm)
}

/// Accumulating half of `xa-mod-priv-from-src`.
pub fn xa_mod_priv_put_alist(al: Val, pm: Val) -> Val {
    if pairp(al).is_none() {
        pm
    } else {
        xa_mod_priv_put_alist(tail(al), {
            let e = head(al);
            if (pairp(e) && stringp(head(e)) && stringp(tail(e))) {
                xa_avl_put(head(e), tail(e), pm)
            } else {
                panic!("{}", "Module error: malformed module privacy record");
            }
        })
    }
}

/// Leading `(module ...)` forms of `forms` and the forms after them: `(mods . rest)`.
pub fn xa_mpp_split(forms: Val, acc: Val) -> Val {
    if (pairp(forms) && (xa_mpm_head(head(forms)) == "module")) {
        xa_mpp_split(tail(forms), cons(head(forms), acc))
    } else {
        cons(reverse(acc), forms)
    }
}

/// True when no form of `forms` is a `(module ...)` declaration.
pub fn xa_mpp_no_mods_p(forms: Val) -> Val {
    if pairp(forms).is_none() {
        true
    } else if (xa_mpm_head(head(forms)) == "module") {
        None
    } else {
        xa_mpp_no_mods_p(tail(forms))
    }
}

/// Body forms of module `mname` without the definitions the reference expansion pruned (`mname/name` absent from
/// `rdefs`, e.g. helpers only its macros called).
pub fn xa_mpp_keep_defs(body: Val, mname: Val, rdefs: Val, acc: Val) -> Val {
    if pairp(body).is_none() {
        reverse(acc)
    } else {
        let nm = xa_umac_any_def_name(head(body));
        xa_mpp_keep_defs(tail(body), mname, rdefs, if ((!nm.is_none()) && (xa_avl_get(concat(mname, concat("/", nm)), rdefs)).is_none()) {
            acc
        } else {
            cons(head(body), acc)
        })
    }
}

/// Header clauses with the macro names of `mset` dropped from every `(export ...)`: the expansion consumed the macros.
pub fn xa_mpp_hdrs(hdrs: Val, mset: Val, acc: Val) -> Val {
    if hdrs.is_none() {
        reverse(acc)
    } else {
        let f = head(hdrs);
        xa_mpp_hdrs(tail(hdrs), mset, cons(
            if (xa_mpm_head(f) == "export") {
                cons(head(f), xa_mpp_drop_syms(tail(f), mset, None))
            } else {
                f
            },
            acc
        ))
    }
}

/// Elements of `syms` other than symbols naming a key of `mset`.
pub fn xa_mpp_drop_syms(syms: Val, mset: Val, acc: Val) -> Val {
    if pairp(syms).is_none() {
        reverse(acc)
    } else {
        xa_mpp_drop_syms(tail(syms), mset, if (symbolp(head(syms)) &&
                (!head(syms).is_none()) &&
                (!((xa_avl_get(string_downcase(head(syms).to_string()), mset)).is_none()))) {
            acc
        } else {
            cons(head(syms), acc)
        })
    }
}

/// Expands a module body's own macros in isolation, as Tier 1 does (`xa-mpm-body-prep`, the waves, `xa-mpm-body-post`),
/// returning `(t . expanded-body)`, or nil when any step rejects the body.
// !caps: (!try !jit)
pub fn xa_mpp_expand_body(body: Val) -> Val {
    let pr = xa_try(
        (|| {
            xa_mpm_body_prep(body)
        })
    );
    if (!(al_at(pr, 0) == sym("ok"))) {
        None
    } else {
        let res = xa_umac_run_pass_try_mpm(
            body,
            al_at(pr, 1),
            0,
            None,
            xa_umac_total_fuel(),
            None,
            None,
            xa_mpm_sym_set_loop(vec![body], None)
        );
        if head(res).is_none() {
            None
        } else {
            let po = xa_try(
                (|| {
                    xa_mpm_body_post(head(tail(res)), tail(tail(res)))
                })
            );
            if (al_at(po, 0) == sym("ok")) {
                cons(true, al_at(po, 1))
            } else {
                None
            }
        }
    }
}

/// Module form `mf` with its own macros expanded inside its body and the definitions the reference expansion pruned
/// dropped (`xa-mpp-keep-defs`), or nil when its body cannot be expanded on its own.
// !caps: (!try !jit)
pub fn xa_mpp_module(mf: Val, rdefs: Val) -> Val {
    let sp = xa_try(
        (|| {
            xa_mpm_split_body(tail(tail(mf)), None, None)
        })
    );
    if (!(al_at(sp, 0) == sym("ok"))) {
        None
    } else {
        let hdrs = head(al_at(sp, 1));
        let body = tail(al_at(sp, 1));
        let mset = xa_mpm_macro_names(body, None);
        let eb = (if mset.is_none() { cons(true, body) } else { xa_mpp_expand_body(body) });
        if eb.is_none() {
            None
        } else {
            cons(
                sym("module"),
                cons(
                    nth(1, mf),
                    xa_append_fast(
                        xa_mpp_hdrs(hdrs, mset, None),
                        xa_mpp_keep_defs(tail(eb), string_downcase((nth(1, mf)).to_string()), rdefs, None)
                    )
                )
            )
        }
    }
}

/// `xa-mpp-module` of every leading module form, `(t . modules)`, or nil if any of them fails.
// !caps: (!try !jit)
pub fn xa_mpp_modules(mods: Val, rdefs: Val, acc: Val) -> Val {
    if mods.is_none() {
        cons(true, reverse(acc))
    } else {
        let m2 = xa_mpp_module(head(mods), rdefs);
        if m2.is_none() {
            None
        } else {
            xa_mpp_modules(tail(mods), rdefs, cons(m2, acc))
        }
    }
}

/// `(import <mod> :only ())` for each module of `mods`: canonical qualified access with no unqualified binding.
pub fn xa_mpp_imports(mods: Val, acc: Val) -> Val {
    if mods.is_none() {
        reverse(acc)
    } else {
        xa_mpp_imports(tail(mods), cons(vec![sym("import"), nth(1, head(mods)), sym(":only"), None], acc))
    }
}

/// `xs` without its first `n` elements.
pub fn xa_mpp_drop(xs: Val, n: Val) -> Val {
    if ((n <= 0) || pairp(xs).is_none()) {
        xs
    } else {
        xa_mpp_drop(tail(xs), (n - 1))
    }
}

/// Module-preserving source of `forms0` equal (up to gensym numbering) to its flattened reference expansion `ref`, or
/// nil: the leading modules stay `(module ...)` forms (own macros expanded inside, as in Tier 1), the rest comes from
/// `ref`. Flattened text loses the privacy only `__xa_mod_priv_meta` gives struct/data/trait helpers, so a Tier-2
/// cached build of it would export what the direct build keeps private; macro-free programs print the same way, so a
/// Tier-1 pre-expanded bundle and its uncached original give identical `--expand-macros` text.
// !caps: (!try !jit)
pub fn xa_mpp_source(forms0: Val, ref_: Val) -> Val {
    let forms = xa_norm_vec_lits(forms0);
    let sp = xa_mpp_split(forms, None);
    let mods = head(sp);
    let mr = if (mods.is_none() || xa_mpp_no_mods_p(tail(sp)).is_none()) {
        None
    } else {
        xa_mpp_modules(mods, xa_mpm_def_names(ref_, None), None)
    };
    let fr = if mr.is_none() {
        None
    } else {
        xa_try(
            (|| {
                xa_mpm_flatten(tail(mr))
            })
        )
    };
    if (fr.is_none() || (!(al_at(fr, 0) == sym("ok")))) {
        None
    } else {
        let cand = xa_append_fast(
            tail(mr),
            xa_append_fast(xa_mpp_imports(mods, None), xa_mpp_drop(ref_, xa_list_len(al_at(fr, 1))))
        );
        let txt = xa_fmt_src_prog_loop(cand, None, xa_std_lparen(), xa_std_rparen());
        let chk = xa_try(
            (|| {
                let back = xa_norm_vec_lits(xa_std_parse_lisp(txt));
                if al_truthy(&(xa_umac_has_defmacro_p(back))) {
                    None
                } else {
                    xa_expand_program(back)
                }
            })
        );
        if ((al_at(chk, 0) == sym("ok")) &&
            (!((al_at(chk, 1)).is_none())) &&
            al_truthy(&(xa_mpm_alpha_eq(xa_norm_vec_lits(ref_), xa_norm_vec_lits(al_at(chk, 1)))))) {
            txt
        } else {
            None
        }
    }
}

/// The private `(name . owning-module)` a lowercase name resolves to in `privmap`, or nil. An impl helper
/// `__xat_impl_*` is as private as the trait it implements, and a specialization or check copy
/// `<mod>/<fn>__xat_<suffix>` as its template `<mod>/<fn>`, so a macro synthesizing such a name reaches nothing
/// the module keeps private.
pub fn xa_mod_priv_hit(low: Val, privmap: Val) -> Val {
    let hit = xa_avl_get(low, privmap);
    if (!hit.is_none()) {
        cons(low, tail(hit))
    } else {
        let tr = xa_tr_helper_trait(low);
        let cut = (if tr.is_none() { xa_tr_last_xat(low, 0, -1) } else { -1 });
        if (!tr.is_none()) {
            if (string_find(tr, "/", 0) < 0) {
                None
            } else {
                xa_mod_priv_hit(tr, privmap)
            }
        } else if ((cut > 0) && (string_find(low, "/", 0) >= 0)) {
            xa_mod_priv_hit((&low[0..cut] /* approximate: byte-string sub, panics off a UTF-8 boundary */), privmap)
        } else {
            None
        }
    }
}

/// Drops the `__xa_trait_meta` / impl records of traits a module keeps private, so a sibling unit never sees (or can
/// name) a trait its owner does not export. A private trait named in a public signature stays visible so that
/// signature keeps typechecking, matched by its full `<module>/<trait>` name: an unrelated public type of the same
/// base name must not republish it.
pub fn xa_xif_pub_trait_metas(metas: Val, privmap: Val, sig_types: Val, acc: Val) -> Val {
    if privmap.is_none() {
        metas
    } else if pairp(metas).is_none() {
        reverse(acc)
    } else {
        let m = head(metas);
        let nm = if (pairp(m) && pairp(tail(m)) && stringp(nth(1, m))) {
            string_downcase(nth(1, m))
        } else {
            None
        };
        let keep = (
            nm.is_none() ||
            ((xa_mod_priv_hit(nm, privmap)).is_none() || (!((xa_sb_has_p(nm, sig_types)).is_none())))
        );
        xa_xif_pub_trait_metas(tail(metas), privmap, sig_types, (if al_truthy(&(keep)) { cons(m, acc) } else { acc }))
    }
}

/// Print the canonical macro expansion for tooling, preserving module structure when possible.
// !caps: (!try !jit)
pub fn xa_expand_program_source(forms0: Val) -> Val {
    xa_expand_program_source_mode(forms0, None)
}

/// Return only the nocache marker when the expansion cannot be safely read back for compilation.
// !caps: (!try !jit)
pub fn xa_expand_program_source_cacheable(forms0: Val) -> Val {
    xa_expand_program_source_mode(forms0, true)
}

/// Share the source printer, but let tooling request text even when flattening loses privacy or vector identity.
// !caps: (!try !jit)
pub fn xa_expand_program_source_mode(forms0: Val, cacheable: Val) -> Val {
    let fp = xa_expand_program_pm(forms0, None);
    let forms = head(fp);
    if forms.is_none() {
        ""
    } else if (al_truthy(&(cacheable)) && al_truthy(&(xa_esq_loop(forms, HashMap::new())))) {
        ";; xa-nocache: shared vector literal\n"
    } else {
        let mp = xa_mpp_source(forms0, forms);
        if stringp(mp) {
            mp
        } else {
            let loses_p = xa_mod_flat_drops_privacy_p(forms, tail(fp));
            if (al_truthy(&(cacheable)) && al_truthy(&(loses_p))) {
                ";; xa-nocache: flattened module privacy\n"
            } else {
                concat((if al_truthy(&(loses_p)) { xa_mod_nocache_marker() } else { "" }), xa_fmt_src_prog_loop(forms, None, xa_std_lparen(), xa_std_rparen()))
            }
        }
    }
}

/// Whether flattening `forms` loses privacy the expansion knew: a definition keeps it as `defun-local`, but a
/// `struct`, `data`, `trait` or `impl` declaration of a module with private names expands into helpers only the
/// privacy map can mark, so text carrying one is not reusable.
pub fn xa_mod_flat_drops_privacy_p(forms: Val, privmap: Val) -> Val {
    if privmap.is_none() {
        None
    } else {
        xa_mod_flat_decl_p(forms, xa_mod_priv_owners(xa_avl_keys_stk(vec![privmap], None), privmap, None))
    }
}

/// The set of modules that own a private name.
pub fn xa_mod_priv_owners(ks: Val, privmap: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_mod_priv_owners(tail(ks), privmap, xa_avl_put(tail(xa_avl_get(head(ks), privmap)), true, acc))
    }
}

/// Whether any flattened declaration belongs to a module of `owners`.
pub fn xa_mod_flat_decl_p(forms: Val, owners: Val) -> Val {
    if pairp(forms).is_none() {
        None
    } else if al_truthy(&(xa_mod_decl_owner_p(head(forms), owners))) {
        true
    } else {
        xa_mod_flat_decl_p(tail(forms), owners)
    }
}

/// Whether one form declares a `struct`, `data`, `trait` or `impl` owned by a module of `owners`.
pub fn xa_mod_decl_owner_p(f: Val, owners: Val) -> Val {
    let hn = xa_mpm_head(f);
    let hdr = if al_truthy(&(xa_str_in(hn, "struct", "defstruct", "data", "trait", "impl"))) {
        xa_list_nth_safe(f, 1)
    } else {
        None
    };
    let nm0 = (if pairp(hdr) { head(hdr) } else { hdr });
    let nm = (if (symbolp(nm0) && (!nm0.is_none())) { string_downcase(nm0.to_string()) } else { None });
    let sl = (if nm.is_none() { -1 } else { xa_mod_last_slash(nm, 0, -1) });
    (
        (sl > 0) &&
        (!((xa_sb_has_p((&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */), owners)).is_none()))
    )
}

/// Leading comment line marking printed source whose module privacy the flattening dropped: the CLI never caches it.
pub fn xa_mod_nocache_marker() -> Val {
    ";; xa-mod-flat: module privacy is not preserved in this flattened expansion; not cacheable\n"
}

/// Checks a symbol against `privmap` (through `xa-mod-priv-hit`) and raises a privacy error if referenced from
/// outside its owning module.
pub fn xa_mod_priv_fail(low: Val, privmap: Val, ownmod: Val) -> Val {
    let hit = xa_mod_priv_hit(low, privmap);
    if (hit.is_none() || ((!ownmod.is_none()) && (tail(hit) == ownmod))) {
        true
    } else {
        let nm = head(hit);
        let sl = xa_mod_last_slash(nm, 0, -1);
        let mem = if (sl < 0) {
            nm
        } else {
            (&nm[(sl + 1)..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        };
        panic!("{}", concat("Module error: symbol ", concat(mem, concat(" is not exported by module ", tail(hit)))));
    }
}

/// Program frontend expansion returning `(forms . privmap)`: the privacy map of this unit's `(module ...)` forms, or
/// the one a cached or cross-unit expansion carried in its `(__xa_mod_priv_meta ...)` record, so the caller can
/// localize the struct, data and trait helpers that `xa-prep-forms-opts` generates after this point.
// !caps: !jit
pub fn xa_expand_program_pm(forms0: Val, ifm: Val) -> Val {
    if al_truthy(&(xa_umac_has_defmacro_p(forms0))) {
        xa_expand_user_macros_pm(forms0, None, ifm)
    } else {
        let forms = xa_norm_vec_lits(forms0);
        let spm = None;
        let _chk = xa_check_no_internal_ops(forms);
        let _chkx = xa_umac_chk_no_xam_defs(forms);
        let _nchk = xa_mod_chk_nested_modimp(forms);
        let hasm = xa_mod_has_forms_p(forms);
        if hasm.is_none() {
            cons(xa_nt_desugar_forms(forms), spm)
        } else {
            let ex = xa_expand_modules_if(xa_nt_desugar_forms(forms), ifm);
            let pm = nth(1, xa_mod_find_privmeta(ex, None, None, None, None));
            cons(xa_mod_enforce_privs(ex), (if pm.is_none() { spm } else { pm }))
        }
    }
}

/// Shares the frontend with standalone builds while keeping XIF type names visible during module flattening.
// !caps: !jit
pub fn xa_expand_program_if(forms0: Val, ifm: Val) -> Val {
    head(xa_expand_program_pm(forms0, ifm))
}

/// Rejects a top-level `(trait (Name ...) ...)` that a macro wave produced (or a module macro left in a `__xa_mod_top`
/// wrapper) whose name an unqualified top-level import binds, exactly as module flattening rejects a written one.
pub fn xa_umac_chk_trait_names(forms: Val, unqual: Val) -> Val {
    if (unqual.is_none() || pairp(forms).is_none()) {
        true
    } else {
        let f0 = head(forms);
        let f = if ((xa_mpm_head(f0) == "__xa_mod_top") && pairp(tail(f0)) && pairp(tail(tail(f0)))) {
            nth(2, f0)
        } else {
            f0
        };
        let hdr = (if ((xa_mpm_head(f) == "trait") && pairp(tail(f))) { nth(1, f) } else { None });
        let tn = if (pairp(hdr) && symbolp(head(hdr)) && (!head(hdr).is_none())) {
            string_downcase(head(hdr).to_string())
        } else {
            None
        };
        let hit = (if tn.is_none() { None } else { xa_avl_get(tn, unqual) });
        if hit.is_none() {
            xa_umac_chk_trait_names(tail(forms), unqual)
        } else {
            panic!("{}", concat("Module error: top-level definition of ", concat(tn, concat(" conflicts with imported ", tail(tail(hit))))));
        }
    }
}

/// The `.xme` variant `alien-link` calls for a unit it compiles from the authenticated macro-expansion cache: only
/// here is a `(__xa_mod_priv_meta ...)` record read, carrying the privacy of the modules that expansion flattened.
// !caps: (!jit !io !try)
pub fn xa_compile_xao_a64_xme(forms: Val, objid: Val, extforms: Val) -> Val {
    let u = xa_xao_unpack_extforms(extforms);
    xa_compile_xao_a64_core_fmt(forms, objid, head(u), None, tail(u), None, true)
}

/// `XAO7` sibling of `xa-compile-xao-a64-xme`.
// !caps: (!jit !io !try)
pub fn xa_compile_xao7_a64_xme(forms: Val, objid: Val, extforms: Val) -> Val {
    let u = xa_xao_unpack_extforms(extforms);
    xa_compile_xao_a64_core_fmt(forms, objid, head(u), None, tail(u), true, true)
}

/// The `.xme` variant `alien-link` calls for a unit it compiles from the authenticated macro-expansion cache: only
/// here is a `(__xa_mod_priv_meta ...)` record read, carrying the privacy of the modules that expansion flattened.
// !caps: (!jit !io !try)
pub fn xa_compile_xao_air_x64_xme(forms: Val, objid: Val, extforms: Val) -> Val {
    let u = xa_xao_unpack_extforms(extforms);
    xa_compile_xao_air_x64_core_fmt(forms, objid, head(u), None, tail(u), None, true)
}

/// `XAO7` sibling of `xa-compile-xao-air-x64-xme`.
// !caps: (!jit !io !try)
pub fn xa_compile_xao7_air_x64_xme(forms: Val, objid: Val, extforms: Val) -> Val {
    let u = xa_xao_unpack_extforms(extforms);
    xa_compile_xao_air_x64_core_fmt(forms, objid, head(u), None, tail(u), true, true)
}

/// The `.xme` variant of `xa-xao-iface-with`: reads the privacy record of an authenticated macro expansion.
// !caps: (!jit !try)
pub fn xa_xao_iface_with_xme(forms0: Val, extforms: Val) -> Val {
    let _shape = if (extforms.is_none() || (pairp(extforms) && tail(extforms).is_none())) {
        true
    } else {
        panic!("{}", "Malformed XAO extforms")
    };
    let items0 = (if pairp(extforms) { head(extforms) } else { None });
    let _ok = xa_xao_chk_ifitems(items0);
    let items = xa_nte_items(items0);
    let _t18 = xa_tref_chk_items_t18(items, None, None);
    let ifm = xa_xif_pick_item_metas(items, None);
    xa_xao_iface_core(forms0, ifm, xa_xif_pick_dbase_pins(items, None), ifm.is_none(), true)
}

/// The `.xme` variant of `xa-xao-iface`: reads the privacy record of an authenticated macro expansion.
// !caps: (!jit !try)
pub fn xa_xao_iface_xme(forms0: Val) -> Val {
    xa_xao_iface_core(forms0, None, None, true, true)
}

/// Expanded source contains every vector in print order, plus a sparse list of `(use prior)` aliases for source
/// objects seen twice. Do not intern equal contents: they only select a bounded identity-lookup bucket.
pub fn xa_xme_vec_aliases(forms: Val) -> Val {
    xa_xme_alias_scan(vec![forms], HashMap::new(), 0, None)
}

/// Match the source printer's raw and normalized vector forms, including quoted and nested data.
pub fn xa_xme_vec_p(x: Val) -> Val {
    (if vecp(x) { true } else { xa_fmt_src_is_veclit_p(x) })
}

/// Return the vector's elements in source order regardless of its representation.
pub fn xa_xme_vec_elems(x: Val) -> Val {
    if vecp(x) {
        xa_xme_raw_elems(x, al_wrap((x.len() - 1)), None)
    } else {
        tail(x)
    }
}

/// Build the sequence of children without recursion on vector depth.
pub fn xa_xme_raw_elems(x: Val, i: Val, acc: Val) -> Val {
    if (i < 0) {
        acc
    } else {
        xa_xme_raw_elems(x, al_wrap((i - 1)), cons(al_vec_ref(x, i), acc))
    }
}

/// Search only as far as AIR's identity bucket window, keeping the cost bounded even for identical contents.
pub fn xa_xme_alias_find(entries: Val, x: Val, fuel: Val) -> Val {
    if (entries.is_none() || (fuel == 0)) {
        None
    } else if al_eq(head(head(entries)), x) {
        tail(head(entries))
    } else {
        xa_xme_alias_find(tail(entries), x, al_wrap((fuel - 1)))
    }
}

/// Walk the syntax in the same preorder as the source printer: vector before its children, then left to right.
pub fn xa_xme_alias_scan(stk: Val, seen: Val, i: Val, aliases: Val) -> Val {
    if stk.is_none() {
        reverse(aliases)
    } else {
        let x = head(stk);
        let rest = tail(stk);
        if al_truthy(&(xa_xme_vec_p(x))) {
            let key = xa_esq_key(x);
            let ents = seen.get(key);
            let hit = xa_xme_alias_find(ents, x, 256);
            let kids = xa_append_fast(xa_xme_vec_elems(x), rest);
            if hit.is_none() {
                xa_xme_alias_scan(kids, map_put(seen, key, cons(cons(x, i), ents)), al_wrap((i + 1)), aliases)
            } else {
                xa_xme_alias_scan(kids, seen, al_wrap((i + 1)), cons(vec![i, hit], aliases))
            }
        } else if pairp(x) {
            xa_xme_alias_scan(cons(head(x), cons(tail(x), rest)), seen, i, aliases)
        } else {
            xa_xme_alias_scan(rest, seen, i, aliases)
        }
    }
}

/// Index the sparse alias records and mark their referenced ordinals as canonical values to retain during re-read.
pub fn xa_xme_alias_index(aliases: Val, idx: Val, prev: Val) -> Val {
    if aliases.is_none() {
        idx
    } else {
        let a = (if pairp(aliases) { head(aliases) } else { None });
        if (pairp(a) &&
            pairp(tail(a)) &&
            tail(tail(a)).is_none() &&
            numberp(head(a)) &&
            (!f64p(head(a))) &&
            numberp(nth(1, a)) &&
            (!(f64p(nth(1, a)))) &&
            (head(a) > prev) &&
            (nth(1, a) >= 0) &&
            (nth(1, a) < head(a))) {
            let prior = nth(1, a);
            xa_xme_alias_index(tail(aliases), map_put(map_put(idx, prior, prior), head(a), prior), head(a))
        } else {
            panic!("{}", "Malformed XME vector identity metadata");
        }
    }
}

/// Normalize first: normalizing two shared raw vectors separately would rebuild two distinct literal forms again.
pub fn xa_xme_restore_aliases(forms: Val, aliases: Val) -> Val {
    if aliases.is_none() {
        forms
    } else {
        xa_xme_restore_loop(vec![cons(0, xa_norm_vec_lits(forms))], None, 0, xa_xme_alias_index(aliases, HashMap::new(), -1), HashMap::new())
    }
}

/// Schedule vector children from right to left so the explicit worklist visits them in source order.
pub fn xa_xme_restore_kids(rev: Val, stk: Val) -> Val {
    if rev.is_none() {
        stk
    } else {
        xa_xme_restore_kids(tail(rev), cons(cons(0, head(rev)), stk))
    }
}

/// Rebuild just the paths to aliases, retaining the first vector object for each referenced ordinal.
pub fn xa_xme_restore_loop(stk: Val, vals: Val, i: Val, pending: Val, saved: Val) -> Val {
    if stk.is_none() {
        if (pending.len() == 0) {
            head(vals)
        } else {
            panic!("{}", "Unresolved XME vector identity metadata");
        }
    } else {
        let fr = head(stk);
        let kind = head(fr);
        let x = tail(fr);
        let rest = tail(stk);
        if al_eq(kind, 1) {
            let a = nth(1, vals);
            let d = head(vals);
            xa_xme_restore_loop(rest, cons((if (al_eq(a, head(x)) && al_eq(d, tail(x))) { x } else { cons(a, d) }), tail(tail(vals))), i, pending, saved)
        } else if al_eq(kind, 2) {
            let ord = nth(0, x);
            let orig = nth(1, x);
            let kids = nth(2, x);
            let p = xa_nvl_pop_n(xa_list_len(kids), vals, None);
            let elems = head(p);
            let prior = pending.get(ord);
            if ((!prior.is_none()) && (!(al_eq(ord, prior)))) {
                let v = saved.get(prior);
                if v.is_none() {
                    panic!("{}", "Missing XME vector identity target");
                } else {
                    xa_xme_restore_loop(rest, cons(v, tail(p)), i, map_del(pending, ord), saved)
                }
            } else {
                let v = (if al_truthy(&(xa_nvl_same_p(elems, kids))) { orig } else { (if vecp(orig) { apply(vec, elems) } else { cons(sym("__xa_vec_lit"), elems) }) });
                if prior.is_none() {
                    xa_xme_restore_loop(rest, cons(v, tail(p)), i, pending, saved)
                } else {
                    xa_xme_restore_loop(rest, cons(v, tail(p)), i, map_del(pending, ord), map_put(saved, ord, v))
                }
            }
        } else if al_truthy(&(xa_xme_vec_p(x))) {
            let kids = xa_xme_vec_elems(x);
            let resume = cons(cons(2, vec![i, x, kids]), rest);
            xa_xme_restore_loop(xa_xme_restore_kids(reverse(kids), resume), vals, al_wrap((i + 1)), pending, saved)
        } else if pairp(x) {
            xa_xme_restore_loop(cons(cons(0, head(x)), cons(cons(0, tail(x)), cons(cons(1, x), rest))), vals, i, pending, saved)
        } else {
            xa_xme_restore_loop(rest, cons(x, vals), i, pending, saved)
        }
    }
}

/// Expand one XAO unit. Attach literal aliases alongside privacy metadata, leaving its source readable by the linker.
// !caps: !jit
pub fn xa_xao_expand_unit_xme(unit_forms: Val, prelude_items: Val, unit_idx_str: Val) -> Val {
    let res = xa_xao_expand_unit_core(unit_forms, prelude_items, unit_idx_str);
    let forms = xa_norm_vec_lits(nth(0, res));
    let hdr = concat(";; xao-xme-meta: ", concat(xa_std_format_sexp(vec![nth(1, res), nth(2, res)]), "\n"));
    let meta = xa_mod_privmeta_src_ex(nth(3, res), xa_xme_vec_aliases(forms), nth(4, res));
    let out = (if meta.is_none() { forms } else { xa_append_fast(forms, vec![meta]) });
    let body = if out.is_none() {
        ""
    } else {
        xa_fmt_src_prog_loop(out, None, xa_std_lparen(), xa_std_rparen())
    };
    concat(hdr, body)
}

/// Find identical vector datum `d` in bucket `ents`, returning `'hit`, `'miss`, or `'full` after `lim` entries.
pub fn xa_esq_find(ents: Val, d: Val, lim: Val) -> Val {
    if ents.is_none() {
        sym("miss")
    } else if (lim <= 0) {
        sym("full")
    } else if al_eq(head(ents), d) {
        sym("hit")
    } else {
        xa_esq_find(tail(ents), d, al_wrap((lim - 1)))
    }
}

/// Count the pairs on `x`'s spine (improper tails allowed) for large-vector bucket keys.
pub fn xa_esq_plen(x: Val, n: Val) -> Val {
    if pairp(x) {
        xa_esq_plen(tail(x), al_wrap((n + 1)))
    } else {
        n
    }
}

/// Bucket key for a vector datum: compact printed text when <=128 nodes, else element count or spine length.
pub fn xa_esq_key(d: Val) -> Val {
    if al_truthy(&(xa_air_l_small_sexp_p(d, None, 128))) {
        concat("C:", xa_std_format_sexp(d))
    } else if vecp(d) {
        concat("V:", number_to_string(d.len()))
    } else {
        concat("L:", number_to_string(xa_esq_plen(d, 0)))
    }
}

/// Check whether `d` is a vector datum (raw vector or `(__xa_vec_lit ...)` form).
pub fn xa_esq_vec_p(d: Val) -> Val {
    (vecp(d) || (pairp(d) && (symbolp(head(d)) && (symbol_to_string(head(d)) == "__xa_vec_lit"))))
}

/// Record vector datum `d` in `seen`, failing closed (nil) on a duplicate object or a >256-entry equal-content bucket.
pub fn xa_esq_note(d: Val, seen: Val) -> Val {
    let k = xa_esq_key(d);
    let ents = seen.get(k);
    if al_eq(xa_esq_find(ents, d, 256), sym("miss")) {
        map_put(seen, k, cons(d, ents))
    } else {
        None
    }
}

/// Walk worklist `stk`; t when one quoted or code-position vector datum object is reached from two sites (or hits cap).
pub fn xa_esq_loop(stk: Val, seen: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rest = tail(stk);
        if vecp(x) {
            let s1 = xa_esq_note(x, seen);
            if s1.is_none() {
                true
            } else {
                xa_esq_loop(rest, s1)
            }
        } else if (!pairp(x)) {
            xa_esq_loop(rest, seen)
        } else if (symbolp(head(x)) && (symbol_to_string(head(x)) == "quote") && pairp(tail(x))) {
            let d = head(tail(x));
            if al_truthy(&(xa_esq_vec_p(d))) {
                let s1 = xa_esq_note(d, seen);
                if s1.is_none() {
                    true
                } else {
                    xa_esq_loop(rest, s1)
                }
            } else {
                xa_esq_loop(rest, seen)
            }
        } else if al_truthy(&(xa_esq_vec_p(x))) {
            let s1 = xa_esq_note(x, seen);
            if s1.is_none() {
                true
            } else {
                xa_esq_loop(rest, s1)
            }
        } else {
            xa_esq_loop(cons(head(x), cons(tail(x), rest)), seen)
        }
    }
}

/// Enforces module privacy on `(__xa_uniq kind expr (quote T))`, checking the type quote only when `chk-types-p` is set.
pub fn xa_mod_chk_priv_uniq(args: Val, rem: Val, privmap: Val, ownmod: Val, chk_types_p: Val) -> Val {
    let _tok = if (al_truthy(&(chk_types_p)) && pairp(args) && pairp(tail(args)) && pairp(tail(tail(args)))) {
        xa_mod_chk_priv_quote(vec![nth(2, args)], privmap, ownmod)
    } else {
        true
    };
    let next = (if (pairp(args) && pairp(tail(args))) { cons(nth(1, args), rem) } else { rem });
    xa_mod_chk_priv_loop_ex(next, privmap, ownmod, chk_types_p)
}

/// True when `insts[i..n-1]` contains only `h.const` instructions.
// local
fn xa_obj_fs_only_const_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else if ((xa_air_inst_op(al_vec_ref(insts, i))).to_string() == "h.const") {
        xa_obj_fs_only_const_p(insts, al_wrap((i + 1)), n)
    } else {
        None
    }
}

/// True when `fn` (optional module init top-fn) is trivial: 1 block with only `h.const` and `ret`.
// local
fn xa_obj_fs_fn_trivial_p(fn_: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    if (!(blks.len() == 1)) {
        None
    } else {
        let b0 = blks[0];
        let tm = xa_air_blk_term(b0);
        let insts = xa_air_blk_insts(b0);
        if (!tm.is_none()) {
            if (xa_air_term_op(tm).to_string() == "ret") {
                xa_obj_fs_only_const_p(insts, 0, insts.len())
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Find AIR-L function by name in `fns`, or nil.
// local
fn xa_obj_fs_find_fn(fns: Val, nm: Val) -> Val {
    if fns.is_none() {
        None
    } else if (xa_air_fn_name(head(fns)).to_string() == nm) {
        head(fns)
    } else {
        xa_obj_fs_find_fn(tail(fns), nm)
    }
}

/// Fail-closed pre-check for `--freestanding` native `--lib --out-obj`.
// local
fn xa_obj_fs_validate(lmod: Val, cmod0: Val, top_fn: Val, exps: Val, exts: Val, cbs: Val) -> Val {
    let tf = (if stringp(top_fn) { xa_obj_fs_find_fn(xa_air_mod_funcs(lmod), top_fn) } else { None });
    if exps.is_none() {
        panic!("{}", "--freestanding requires at least one export-c declaration");
    } else if pairp(exts) {
        panic!("{}", "--freestanding forbids extern-c host imports");
    } else if pairp(cbs) {
        panic!("{}", "--freestanding forbids callback trampolines");
    } else if pairp(xa_cmod_xcmglobord(cmod0)) {
        panic!("{}", "--freestanding forbids mutable/global runtime state");
    } else if ((!tf.is_none()) && (!al_truthy(&(xa_obj_fs_fn_trivial_p(tf))))) {
        panic!("{}", "--freestanding forbids non-trivial top-level module initialization");
    } else {
        true
    }
}

/// Shared static data IR (`8 B` single atomic guard word + `rt_val_t` + 3 NUL-terminated error strings).
// local
fn xa_obj_fs_data_x64() -> Val {
    vec![
        vec![50],
        vec![0, "rt_lib_fs_guard"],
        vec![46, 1],
        vec![0, "rt_val_t"],
        vec![46, 11],
        vec![0, "rt_fs_msg_uninit"],
        vec![48, "alien: library not initialized"],
        vec![49, 1],
        vec![50],
        vec![0, "rt_fs_msg_ovf"],
        vec![48, "alien: integer argument out of fixnum range"],
        vec![49, 1],
        vec![50],
        vec![0, "rt_fs_msg_shut"],
        vec![48, "alien: library already shut down"],
        vec![49, 1],
        vec![50]
    ]
}

/// Emit x86-64 freestanding error return sequence for return type `ret-ty` and sentinel `on-err`.
// local
fn xa_obj_fs_x64_ret_err(ret_ty: Val, on_err: Val, acc: Val) -> Val {
    let v = (if numberp(on_err) { on_err } else { 0 });
    if (ret_ty == "void") {
        cons(vec![21], acc)
    } else if ((ret_ty == "f64") || (ret_ty == "f32")) {
        cons(vec![21], cons(vec![168, 0, 0], acc))
    } else if (v == 0) {
        cons(vec![21], cons(vec![27, 0, 0], acc))
    } else {
        cons(vec![21], cons(vec![4, 0, v], acc))
    }
}

/// Emit the 5 x86-64 freestanding lifecycle exports using one linearizable 7-state atomic word (`rt_lib_fs_guard`).
// local
fn xa_obj_fs_x64_lifecycle(lib_pfx: Val) -> Val {
    let pfx = (if stringp(lib_pfx) { lib_pfx } else { "" });
    vec![
        vec![0, concat(pfx, "alien_abi_version")],
        vec![4, 0, 1],
        vec![21],
        vec![0, concat(pfx, "alien_lib_thread_detach")],
        vec![27, 0, 0],
        vec![21],
        vec![0, concat(pfx, "alien_last_error")],
        vec![16, 11, "rt_lib_fs_guard"],
        vec![10, 11, 2],
        vec![5, "e", ".Lfs_le_ovf"],
        vec![10, 11, 5],
        vec![5, "e", ".Lfs_le_shut"],
        vec![10, 11, 4],
        vec![5, "e", ".Lfs_le_un"],
        vec![10, 11, 6],
        vec![5, "e", ".Lfs_le_un"],
        vec![27, 0, 0],
        vec![21],
        vec![0, ".Lfs_le_ovf"],
        vec![15, 0, "rt_fs_msg_ovf"],
        vec![21],
        vec![0, ".Lfs_le_shut"],
        vec![15, 0, "rt_fs_msg_shut"],
        vec![21],
        vec![0, ".Lfs_le_un"],
        vec![15, 0, "rt_fs_msg_uninit"],
        vec![21],
        vec![0, concat(pfx, "alien_lib_shutdown")],
        vec![15, 10, "rt_lib_fs_guard"],
        vec![4, 11, 3],
        vec![73, 10, 0, 11],
        vec![27, 0, 0],
        vec![21],
        vec![0, concat(pfx, "alien_lib_init")],
        vec![15, 10, "rt_lib_fs_guard"],
        vec![0, ".Lfs_init_lp"],
        vec![2, 0, 10, 0],
        vec![10, 0, 1],
        vec![5, "e", ".Lfs_init_go"],
        vec![10, 0, 4],
        vec![5, "e", ".Lfs_init_go"],
        vec![10, 0, 0],
        vec![5, "e", ".Lfs_init_ok"],
        vec![10, 0, 2],
        vec![5, "e", ".Lfs_init_ok"],
        vec![4, 11, 5],
        vec![74, 10, 0, 11],
        vec![5, "ne", ".Lfs_init_lp"],
        vec![4, 0, -1],
        vec![21],
        vec![0, ".Lfs_init_go"],
        vec![27, 11, 11],
        vec![74, 10, 0, 11],
        vec![5, "ne", ".Lfs_init_lp"],
        vec![0, ".Lfs_init_ok"],
        vec![27, 0, 0],
        vec![21]
    ]
}

/// True when export param list `ps` has at least one 64-bit integer param whose range check sets ZF on `%r11`.
// local
fn xa_obj_fs_x64_has_chk64_p(ps: Val) -> Val {
    if ps.is_none() {
        None
    } else if al_truthy(&({
        let fty = xa_be_x64_param_fty(head(ps));
        ((fty == "i64") || ((fty == "int") || ((fty == "u64") || (fty == "c-ptr"))))
    })) {
        true
    } else {
        xa_obj_fs_x64_has_chk64_p(tail(ps))
    }
}

/// Scan AIR-L instructions `i..n-1` of a freestanding pure-scalar helper; returns `(cons ok callees)`.
// local
fn xa_obj_fs_air_insts_callees(insts: Val, i: Val, n: Val, fn_lbl_map: Val, acc: Val) -> Val {
    if (i >= n) {
        cons(true, acc)
    } else {
        let ins = al_vec_ref(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let args = xa_air_inst_args(ins);
        if ((op == "call") || (op == "call.u")) {
            let cnm = xa_air_v_callee_name(args);
            let clbl = (if stringp(cnm) { xa_obj_resolve_fn_lbl(cnm, fn_lbl_map) } else { None });
            if stringp(clbl) {
                xa_obj_fs_air_insts_callees(insts, al_wrap((i + 1)), n, fn_lbl_map, cons(cons(clbl, None), acc))
            } else {
                cons(None, None)
            }
        } else if (!al_truthy(&(xa_be_x64_leaf_air_op_ok_p(op)))) {
            cons(None, None)
        } else if ((op == "h.const") &&
            al_truthy(&({
                let a0 = (if pairp(args) { head(args) } else { None });
                (!(pairp(a0) &&
                    (al_eq(head(a0), sym("imm-i")) ||
                        al_eq(head(a0), sym("imm-nil")) ||
                        al_eq(head(a0), sym("imm-t")))))
            }))) {
            cons(None, None)
        } else {
            xa_obj_fs_air_insts_callees(insts, al_wrap((i + 1)), n, fn_lbl_map, acc)
        }
    }
}

/// Scan AIR-L blocks `b..nb-1` of a freestanding pure-scalar helper; propagates `req-fix` along tailcall edges.
// local
fn xa_obj_fs_air_blks_callees(blks: Val, b: Val, nb: Val, fn_lbl_map: Val, vt: Val, req_fix: Val, acc: Val) -> Val {
    if (b >= nb) {
        cons(true, acc)
    } else {
        let blk = al_vec_ref(blks, b);
        let insts = xa_air_blk_insts(blk);
        let ir = xa_obj_fs_air_insts_callees(insts, 0, insts.len(), fn_lbl_map, acc);
        let tm = xa_air_blk_term(blk);
        let top0 = (if tm.is_none() { "" } else { xa_air_term_op(tm) });
        let top = (if stringp(top0) { top0 } else { top0.to_string() });
        let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        if head(ir).is_none() {
            cons(None, None)
        } else if ((top == "ret") && pairp(targs) && tail(targs).is_none()) {
            let rv = head(targs);
            let rv_ok = if req_fix.is_none() {
                true
            } else {
                al_or(
                    if al_eq(xa_air_v_op_tag(rv), sym("imm-i")) {
                        xa_air_l_fixnum_fits(xa_air_v_op_arg1(rv))
                    } else {
                        None
                    },
                    || if al_eq(xa_air_v_op_tag(rv), sym("var")) {
                        xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(rv), vt), "fix")
                    } else {
                        None
                    }
                )
            };
            if al_truthy(&(rv_ok)) {
                xa_obj_fs_air_blks_callees(blks, al_wrap((b + 1)), nb, fn_lbl_map, vt, req_fix, tail(ir))
            } else {
                cons(None, None)
            }
        } else if ((top == "jump") || (top == "br")) {
            xa_obj_fs_air_blks_callees(blks, al_wrap((b + 1)), nb, fn_lbl_map, vt, req_fix, tail(ir))
        } else if ((top == "tailcall") || (top == "tailcall.u")) {
            let cnm = xa_air_v_callee_name(targs);
            let clbl = (if stringp(cnm) { xa_obj_resolve_fn_lbl(cnm, fn_lbl_map) } else { None });
            if stringp(clbl) {
                xa_obj_fs_air_blks_callees(blks, al_wrap((b + 1)), nb, fn_lbl_map, vt, req_fix, cons(cons(clbl, req_fix), tail(ir)))
            } else {
                cons(None, None)
            }
        } else {
            cons(None, None)
        }
    }
}

/// Per-export transitive closure of zero-GC pure-scalar helpers; `todo` holds `(lbl . req-fix)` pairs.
// local
fn xa_obj_fs_air_closure(todo: Val, idx: Val, fn_lbl_map: Val, vis: Val) -> Val {
    if todo.is_none() {
        vis
    } else {
        let item = head(todo);
        let lbl = head(item);
        let rfx = tail(item);
        let prev = vis.get(lbl);
        if (al_eq(prev, sym("fix")) || ((!prev.is_none()) && rfx.is_none())) {
            xa_obj_fs_air_closure(tail(todo), idx, fn_lbl_map, vis)
        } else {
            let hit = idx.get(lbl);
            if (hit.is_none() || (!(xa_list_len(xa_air_fn_rets(head(hit))) == 1))) {
                None
            } else {
                let fn_ = head(hit);
                let blks = xa_air_fn_blocks(fn_);
                let r = xa_obj_fs_air_blks_callees(blks, 0, blks.len(), fn_lbl_map, xa_air_fn_valtbl(fn_), rfx, None);
                if head(r).is_none() {
                    None
                } else {
                    xa_obj_fs_air_closure(xa_append_fast(tail(r), tail(todo)), idx, fn_lbl_map, map_put(vis, lbl, (if al_truthy(&(rfx)) { sym("fix") } else { true })))
                }
            }
        }
    }
}

// local
fn xa_obj_fs_merge_keys(ks: Val, dst: Val) -> Val {
    if ks.is_none() {
        dst
    } else {
        xa_obj_fs_merge_keys(tail(ks), map_put(dst, head(ks), true))
    }
}

// local
fn xa_obj_fs_call_sig_ok_p(params: Val, ret_ty: Val) -> Val {
    if al_truthy(&(xa_be_x64_leaf_sig_ok_td_p(params, ret_ty, None, 0, 0))) {
        (
            (!al_truthy(&(xa_be_leaf_has_f64_p(params)))) &&
            ((ret_ty == "i64") || ((ret_ty == "int") || ((ret_ty == "bool") || (ret_ty == "void"))))
        )
    } else {
        None
    }
}

/// Positive opcode allowlist for x86-64 freestanding helper MIR (no indexed heap loads/stores `40..45/190`, no XMM `220`, no `%gs:`, no syscall, no indirect call/jmp).
// local
fn xa_obj_fs_x64_op_ok_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == 0 || __xar_case_k == 1 || __xar_case_k == 2 || __xar_case_k == 3 || __xar_case_k == 4 || __xar_case_k == 5 || __xar_case_k == 6 || __xar_case_k == 7 || __xar_case_k == 8 || __xar_case_k == 9 || __xar_case_k == 10 || __xar_case_k == 11 || __xar_case_k == 12 || __xar_case_k == 13 || __xar_case_k == 14 || __xar_case_k == 15 || __xar_case_k == 16 || __xar_case_k == 18 || __xar_case_k == 19 || __xar_case_k == 20 || __xar_case_k == 21 || __xar_case_k == 22 || __xar_case_k == 23 || __xar_case_k == 24 || __xar_case_k == 25 || __xar_case_k == 26 || __xar_case_k == 27 || __xar_case_k == 28 || __xar_case_k == 29 || __xar_case_k == 30 || __xar_case_k == 31 || __xar_case_k == 32 || __xar_case_k == 33 || __xar_case_k == 34 || __xar_case_k == 35 || __xar_case_k == 36 || __xar_case_k == 37 || __xar_case_k == 38 || __xar_case_k == 39 || __xar_case_k == 51 || __xar_case_k == 52 || __xar_case_k == 56 || __xar_case_k == 57 || __xar_case_k == 58 || __xar_case_k == 61 || __xar_case_k == 62 || __xar_case_k == 63 || __xar_case_k == 64 || __xar_case_k == 65 || __xar_case_k == 66 || __xar_case_k == 67 || __xar_case_k == 69 || __xar_case_k == 76 || __xar_case_k == 77 || __xar_case_k == 78 || __xar_case_k == 137 || __xar_case_k == 138 || __xar_case_k == 139 || __xar_case_k == 140 || __xar_case_k == 141 || __xar_case_k == 142 || __xar_case_k == 143 || __xar_case_k == 144 || __xar_case_k == 145 || __xar_case_k == 148 || __xar_case_k == 163 || __xar_case_k == 183 || __xar_case_k == 189 || __xar_case_k == 191 || __xar_case_k == 207 || __xar_case_k == 261 || __xar_case_k == 263 {
        true
    } else if __xar_case_k == sym("otherwise") {
        None
    } else {
        unreachable!("non-exhaustive case")
    }
}

// local
fn xa_obj_fs_x64_csave_p(r: Val) -> Val {
    (numberp(r) && ((r == 3) || ((r == 5) || ((r >= 12) && (r <= 15)))))
}

// local
fn xa_obj_fs_x64_local_defs(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        xa_obj_fs_x64_local_defs(tail(xs), (if (pairp(ins) && (head(ins) == 0)) { map_put(m, nth(1, ins), true) } else { m }))
    }
}

/// Split control-transfer vs data targets on x86-64 (prevents jumping to `rt_val_t` or loading code labels).
// local
fn xa_obj_fs_x64_ctl_target(ins: Val) -> Val {
    let op = (if pairp(ins) { head(ins) } else { -1 });
    if ((op == 5) || (op == 6)) {
        nth(2, ins)
    } else if ((op == 7) || (op == 8) || (op == 9)) {
        nth(1, ins)
    } else {
        None
    }
}

// local
fn xa_obj_fs_x64_data_target(ins: Val) -> Val {
    let op = (if pairp(ins) { head(ins) } else { -1 });
    if ((op == 15) || (op == 16)) {
        nth(2, ins)
    } else if (op == 17) {
        nth(1, ins)
    } else {
        None
    }
}

// local
fn xa_obj_fs_x64_dst_reg(ins: Val) -> Val {
    let op = (if pairp(ins) { head(ins) } else { -1 });
    if ((op == 1) ||
        (op == 2) ||
        (op == 4) ||
        (op == 11) ||
        (op == 12) ||
        (op == 14) ||
        (op == 15) ||
        (op == 16) ||
        (op == 23) ||
        (op == 24) ||
        (op == 25) ||
        (op == 26) ||
        (op == 27) ||
        (op == 29) ||
        (op == 30) ||
        (op == 31) ||
        (op == 32) ||
        (op == 33) ||
        (op == 34) ||
        (op == 35) ||
        (op == 36) ||
        (op == 37) ||
        (op == 38) ||
        (op == 56) ||
        (op == 57) ||
        (op == 58) ||
        (op == 61) ||
        (op == 62) ||
        (op == 63) ||
        (op == 64) ||
        (op == 67) ||
        (op == 69) ||
        (op == 77) ||
        (op == 78) ||
        (op == 137) ||
        (op == 138) ||
        (op == 139) ||
        (op == 141) ||
        (op == 143) ||
        (op == 148) ||
        (op == 163) ||
        (op == 183) ||
        (op == 189) ||
        (op == 207) ||
        (op == 261)) {
        nth(1, ins)
    } else if ((op == 76) || (op == 140) || (op == 145)) {
        nth(2, ins)
    } else {
        -1
    }
}

/// Parse contiguous x86-64 canonical prologue starting at `(18 5) (1 5 4)` with NO interior labels.
/// Records exact `[rbp + off]` save slot per callee-saved register; forbids any `push` after `sub rsp, N`
/// and requires every prologue store strictly below saved `rbp` (`off <= -8`) and disjoint from prior slots.
// local
fn xa_obj_fs_x64_parse_prol_saves(xs: Val, slot_m: Val, s_offs: Val, push_off: Val, sub_seen: Val) -> Val {
    if xs.is_none() {
        vec![slot_m, s_offs, None]
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { -1 });
        if ((!al_truthy(&(sub_seen))) &&
            (op == 20) &&
            (!(al_truthy(&(xa_obj_fs_off_hits_slot_p(push_off, s_offs)))))) {
            xa_obj_fs_x64_parse_prol_saves(tail(xs), slot_m, cons(push_off, s_offs), al_wrap((push_off - 8)), None)
        } else if ((!al_truthy(&(sub_seen))) &&
            (op == 18) &&
            (!(al_truthy(&(xa_obj_fs_off_hits_slot_p(push_off, s_offs)))))) {
            xa_obj_fs_x64_parse_prol_saves(tail(xs), map_put(slot_m, nth(1, ins), push_off), cons(push_off, s_offs), al_wrap((push_off - 8)), None)
        } else if ((op == 12) && (nth(1, ins) == 4)) {
            xa_obj_fs_x64_parse_prol_saves(tail(xs), slot_m, s_offs, push_off, true)
        } else if ((op == 3) &&
            (nth(1, ins) == 5) &&
            al_truthy(&(xa_obj_fs_x64_csave_p(nth(3, ins)))) &&
            numberp(nth(2, ins)) &&
            (nth(2, ins) <= -8) &&
            (!(al_truthy(&(xa_obj_fs_off_hits_slot_p(nth(2, ins), s_offs)))))) {
            xa_obj_fs_x64_parse_prol_saves(tail(xs), map_put(slot_m, nth(3, ins), nth(2, ins)), cons(nth(2, ins), s_offs), push_off, sub_seen)
        } else {
            vec![slot_m, s_offs, xs]
        }
    }
}

// local
fn xa_obj_fs_x64_parse_prol(fr: Val) -> Val {
    if (pairp(fr) && pairp(tail(fr)) && (head(fr) == vec![18, 5]) && (nth(1, fr) == vec![1, 5, 4])) {
        xa_obj_fs_x64_parse_prol_saves(tail(tail(fr)), HashMap::new(), None, -8, None)
    } else {
        None
    }
}

/// Walk backwards from epilogue teardown; first-seen (last-before-ret) load per register is its final architectural value.
// local
fn xa_obj_fs_x64_collect_restores(rev_prev: Val, m: Val) -> Val {
    if rev_prev.is_none() {
        m
    } else {
        let ins = head(rev_prev);
        let op = (if pairp(ins) { head(ins) } else { -1 });
        if ((op == 2) && (nth(2, ins) == 5) && al_truthy(&(xa_obj_fs_x64_csave_p(nth(1, ins))))) {
            let r = nth(1, ins);
            xa_obj_fs_x64_collect_restores(tail(rev_prev), (if m.contains_key(r) { m } else { map_put(m, r, nth(3, ins)) }))
        } else {
            m
        }
    }
}

// local
fn xa_obj_fs_slots_match_p(ks: Val, slot_m: Val, rest_m: Val) -> Val {
    if ks.is_none() {
        true
    } else if (rest_m.get(head(ks)) == slot_m.get(head(ks))) {
        xa_obj_fs_slots_match_p(tail(ks), slot_m, rest_m)
    } else {
        None
    }
}

/// Check overlap of an 8-byte slot `[off, off+8)` against accumulated saved slot offsets `offs`.
// local
fn xa_obj_fs_off_hits_slot_p(off: Val, offs: Val) -> Val {
    if offs.is_none() {
        None
    } else if ((off < al_wrap((head(offs) + 8))) && (al_wrap((off + 8)) > head(offs))) {
        true
    } else {
        xa_obj_fs_off_hits_slot_p(off, tail(offs))
    }
}

/// Truncate an audited block's instructions immediately after its first `ret` or unconditional `jmp`/`b`
/// so zero dead trailing instructions after a terminator can ever enter `.text` unaudited.
// local
fn xa_obj_fs_trim_block(xs: Val, is_a64: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { None });
        let term_p = if al_truthy(&(is_a64)) {
            (al_eq(op, sym("ret")) || al_eq(op, sym("b")))
        } else {
            (numberp(op) && ((op == 21) || ((op == 7) || (op == 8))))
        };
        if al_truthy(&(term_p)) {
            reverse(cons(ins, acc))
        } else {
            xa_obj_fs_trim_block(tail(xs), is_a64, cons(ins, acc))
        }
    }
}

/// Re-emit ONLY CFG-audited reachable blocks (trimmed at their audited terminator) in layout order.
// local
fn xa_obj_fs_keep_seen_blks(blks: Val, seen: Val, is_a64: Val, acc: Val) -> Val {
    if blks.is_none() {
        xa_obj_flatten_irs_rev(reverse(acc), None)
    } else {
        let b = head(blks);
        let lbl = head(b);
        if seen.contains_key(lbl) {
            let hdr = (if al_truthy(&(is_a64)) { vec![sym("lbl"), lbl] } else { vec![0, lbl] });
            xa_obj_fs_keep_seen_blks(tail(blks), seen, is_a64, cons(cons(hdr, xa_obj_fs_trim_block(tail(b), is_a64, None)), acc))
        } else {
            xa_obj_fs_keep_seen_blks(tail(blks), seen, is_a64, acc)
        }
    }
}

/// 2-state CFG frame proof for x86-64 helpers: every reachable block has a unique frame state (`'pre` or `'framed`).
/// Pre-frame blocks may not write callee-saved GPRs or call; entering canonical prologue transitions `'pre -> 'framed`;
/// framed blocks preserve `rbp` and saved `[rbp+off]` slots immutably, allow `call` only to `need`, and restore exact slots on exit.
// local
fn xa_obj_fs_x64_blk_step(xs: Val, st: Val, slot_m: Val, s_offs: Val, code_ok: Val, need: Val, prev: Val, succs: Val) -> Val {
    if xs.is_none() {
        vec![true, st, slot_m, s_offs, succs]
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { -1 });
        if (al_eq(st, sym("pre")) && (ins == vec![18, 5])) {
            let pr = xa_obj_fs_x64_parse_prol(xs);
            if pr.is_none() {
                vec![None, "non-canonical x86-64 prologue"]
            } else {
                xa_obj_fs_x64_blk_step(nth(2, pr), sym("framed"), nth(0, pr), nth(1, pr), code_ok, need, None, succs)
            }
        } else {
            let ctl = xa_obj_fs_x64_ctl_target(ins);
            let dat = xa_obj_fs_x64_data_target(ins);
            let dst = xa_obj_fs_x64_dst_reg(ins);
            let is_jcc = ((op == 5) || (op == 6));
            let is_jmp = ((op == 7) || (op == 8));
            let is_call = (op == 9);
            let is_tail = (if al_truthy(&(is_jmp)) { (stringp(ctl) && need.contains_key(ctl)) } else { None });
            let is_exit = (if (op == 21) { true } else { is_tail });
            let is_store = ((op == 3) || ((op == 39) || ((op == 142) || (op == 144))));
            let bad_store = if al_truthy(&(is_store)) {
                if (!(al_eq(st, sym("framed")))) {
                    true
                } else {
                    if (!(nth(1, ins) == 5)) {
                        true
                    } else {
                        if (!(numberp(nth(2, ins)))) {
                            true
                        } else {
                            (if (nth(2, ins) > -8) { true } else { xa_obj_fs_off_hits_slot_p(nth(2, ins), s_offs) })
                        }
                    }
                }
            } else {
                None
            };
            let is_epil_mov_rsp = (
                al_eq(st, sym("framed")) &&
                ((ins == vec![1, 4, 5]) && (pairp(tail(xs)) && (head(tail(xs)) == vec![19, 5])))
            );
            let is_epil_pop = if al_eq(st, sym("framed")) {
                if (ins == vec![19, 5]) {
                    if pairp(tail(xs)) {
                        {
                            let nx = head(tail(xs));
                            let nop = (if pairp(nx) { head(nx) } else { -1 });
                            (
                                (nop == 21) ||
                                (((nop == 7) || (nop == 8)) && (stringp(nth(1, nx)) && need.contains_key(nth(1, nx))))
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
            };
            let epil_ok = if ((!(al_eq(st, sym("framed")))) || (!al_truthy(&(is_exit)))) {
                true
            } else {
                if pairp(prev) {
                    if pairp(tail(prev)) {
                        if (head(prev) == vec![19, 5]) {
                            if (nth(1, prev) == vec![1, 4, 5]) {
                                xa_obj_fs_slots_match_p(map_keys(slot_m), slot_m, xa_obj_fs_x64_collect_restores(tail(tail(prev)), HashMap::new()))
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
            };
            let err = (if (!al_truthy(&(xa_obj_fs_x64_op_ok_p(op)))) { concat("disallowed opcode ", op.to_string()) } else { (if (al_truthy(&(is_call)) && ((!stringp(ctl)) || (!need.contains_key(ctl)))) { "call target outside audited helpers" } else { (if ((!al_truthy(&(is_call))) && stringp(ctl) && (!code_ok.contains_key(ctl))) { concat("disallowed ctl target ", ctl) } else { (if (stringp(dat) && (!((op == 16) && (dat == "rt_val_t")))) { concat("disallowed data target ", dat) } else { (if (al_eq(st, sym("pre")) && ((op == 18) || (op == 19) || (op == 20) || al_truthy(&(is_call)))) { "stack/call before prologue" } else { (if (al_eq(st, sym("pre")) && (dst == 4)) { "clobbered rsp before prologue" } else { (if (al_eq(st, sym("pre")) && al_truthy(&(xa_obj_fs_x64_csave_p(dst)))) { concat("pre-frame csave write ", dst.to_string()) } else { (if (al_eq(st, sym("framed")) &&
                ((op == 18) || (op == 20) || ((op == 19) && (!al_truthy(&(is_epil_pop)))))) { "unbalanced push/pop" } else { (if (al_eq(st, sym("framed")) && (dst == 5)) { "clobbered rbp" } else { (if (al_eq(st, sym("framed")) && (dst == 4) && (!al_truthy(&(is_epil_mov_rsp)))) { "clobbered rsp" } else { (if al_truthy(&(bad_store)) { "store outside framed local spill slots" } else { (if (al_eq(st, sym("framed")) &&
                al_truthy(&(xa_obj_fs_x64_csave_p(dst))) &&
                (!slot_m.contains_key(dst))) { concat("unsaved csave reg ", dst.to_string()) } else { (if (!al_truthy(&(epil_ok))) { "missing/mismatched epilogue restore" } else { None }) }) }) }) }) }) }) }) }) }) }) }) });
            if (!err.is_none()) {
                vec![None, concat(err, " in ", ins.to_string())]
            } else if al_truthy(&(is_exit)) {
                vec![true, st, slot_m, s_offs, succs]
            } else if (al_truthy(&(is_jmp)) && (!ctl.is_none())) {
                vec![true, st, slot_m, s_offs, cons(vec![ctl, st, slot_m, s_offs], succs)]
            } else if (al_truthy(&(is_jcc)) && (!ctl.is_none())) {
                xa_obj_fs_x64_blk_step(tail(xs), st, slot_m, s_offs, code_ok, need, cons(ins, prev), cons(vec![ctl, st, slot_m, s_offs], succs))
            } else {
                xa_obj_fs_x64_blk_step(tail(xs), st, slot_m, s_offs, code_ok, need, cons(ins, prev), succs)
            }
        }
    }
}

// local
fn xa_obj_fs_x64_cfg_audit(wl: Val, bmap: Val, nmap: Val, code_ok: Val, need: Val, seen: Val) -> Val {
    if wl.is_none() {
        cons(true, seen)
    } else {
        let it = head(wl);
        let lbl = nth(0, it);
        let st = nth(1, it);
        let sm = nth(2, it);
        let so = nth(3, it);
        let prev = seen.get(lbl);
        if (!prev.is_none()) {
            if (al_eq(nth(0, prev), st) && (nth(1, prev) == sm) && (nth(2, prev) == so)) {
                xa_obj_fs_x64_cfg_audit(tail(wl), bmap, nmap, code_ok, need, seen)
            } else {
                cons(None, concat("frame-state conflict at block ", lbl.to_string()))
            }
        } else if (!bmap.contains_key(lbl)) {
            cons(None, concat("missing local block ", lbl.to_string()))
        } else {
            let ins = bmap.get(lbl);
            let r = xa_obj_fs_x64_blk_step(ins, st, sm, so, code_ok, need, None, None);
            if head(r).is_none() {
                cons(None, nth(1, r))
            } else {
                let ft_p = {
                    let rv = reverse(ins);
                    if rv.is_none() {
                        true
                    } else {
                        {
                            let op = (if pairp(head(rv)) { head(head(rv)) } else { -1 });
                            ((!(op == 21)) && ((!(op == 7)) && (!(op == 8))))
                        }
                    }
                };
                let nxt = (if al_truthy(&(ft_p)) { nmap.get(lbl) } else { None });
                let wl1 = if nxt.is_none() {
                    tail(wl)
                } else {
                    cons(vec![nxt, nth(1, r), nth(2, r), nth(3, r)], tail(wl))
                };
                xa_obj_fs_x64_cfg_audit(xa_append_fast(nth(4, r), wl1), bmap, nmap, code_ok, need, map_put(seen, lbl, vec![st, sm, so]))
            }
        }
    }
}

// local
fn xa_obj_fs_x64_strip_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_be_x64_leaf_stack_chk_p(xs))) {
        xa_obj_fs_x64_strip_loop(tail(tail(tail(xs))), acc)
    } else if (head(xs) == vec![150, 224, 0]) {
        xa_obj_fs_x64_strip_loop(tail(xs), acc)
    } else {
        xa_obj_fs_x64_strip_loop(tail(xs), cons(head(xs), acc))
    }
}

// local
fn xa_obj_fs_x64_strip_fn(ir: Val, need: Val) -> Val {
    if (ir.is_none() || (!pairp(head(ir))) || (!(head(head(ir)) == 0))) {
        cons(None, "missing entry label")
    } else {
        let hdr = head(ir);
        let flbl = nth(1, hdr);
        let b0 = xa_be_x64_leaf_strip_dbg(tail(ir), None);
        let b1 = xa_obj_fs_x64_strip_loop(b0, None);
        let code_ok = xa_obj_fs_x64_local_defs(ir, need);
        let blks = xa_be_x64_leaf_split(b1, flbl, None, None);
        let bmap = xa_be_x64_leaf_blk_map(blks, HashMap::new());
        let nmap = xa_be_x64_leaf_next_map(blks, HashMap::new());
        let ar = if b1.is_none() {
            cons(None, "empty body")
        } else {
            xa_obj_fs_x64_cfg_audit(vec![vec![flbl, sym("pre"), HashMap::new(), None]], bmap, nmap, code_ok, need, HashMap::new())
        };
        if al_truthy(&(head(ar))) {
            cons(true, xa_obj_fs_keep_seen_blks(blks, tail(ar), None, None))
        } else {
            ar
        }
    }
}

// local
fn xa_obj_fs_x64_ext_refs(insts: Val, def_m: Val, acc: Val) -> Val {
    if insts.is_none() {
        acc
    } else {
        let ins = head(insts);
        let c = xa_obj_fs_x64_ctl_target(ins);
        let d = xa_obj_fs_x64_data_target(ins);
        let lbl = (if stringp(c) { c } else { d });
        xa_obj_fs_x64_ext_refs(tail(insts), def_m, (if (stringp(lbl) && def_m.get(lbl).is_none()) { cons(lbl, acc) } else { acc }))
    }
}

/// Drop trailing `(141 0)` (`movzbl %al, %eax`) before `(21)` (`ret`) in a straight-line body when `%rax` is already 0 on entry
/// and untouched before `(140 cc 0)` (proven by `nn-fast-p` + `nnz-p` where every edge to `l-tag` has `%rax == 0`).
// local
fn xa_obj_fs_x64_drop_rax0_zext(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        None
    } else if ((head(head(xs)) == 140) &&
        (nth(2, head(xs)) == 0) &&
        pairp(tail(xs)) &&
        (head(tail(xs)) == vec![141, 0]) &&
        pairp(tail(tail(xs))) &&
        (head(tail(tail(xs))) == vec![21]) &&
        tail(tail(tail(xs))).is_none()) {
        reverse(cons(vec![21], cons(head(xs), acc)))
    } else if al_truthy(&({
        let op = head(head(xs));
        (
            (op == 0) ||
            ((op == 5) || ((op == 6) || ((op == 7) || ((op == 8) || ((op == 9) || (op == 21))))))
        )
    })) {
        None
    } else {
        let m = xa_be_x64_ccw_ins_gpr_mask(head(xs));
        if ((m >= 0) && ((m & 1) == 0)) {
            xa_obj_fs_x64_drop_rax0_zext(tail(xs), cons(head(xs), acc))
        } else {
            None
        }
    }
}

/// Reuse entry-proven `%r11 == 0` in straight-line freestanding leaf body: replace `(163 u u)` + `(76 cc d u)` with `(76 cc d 11)`
/// when `r11` is otherwise unused and `u` is only read by `(76 cc d u)`. Returns rewritten body or original `body`.
// local
fn xa_obj_fs_x64_r11_ok_p(xs: Val, u: Val) -> Val {
    if xs.is_none() {
        true
    } else if (head(xs) == vec![21]) {
        tail(xs).is_none()
    } else if al_truthy(&({
        let op = head(head(xs));
        (
            (op == 0) ||
            ((op == 5) || ((op == 6) || ((op == 7) || ((op == 8) || ((op == 9) || (op == 21))))))
        )
    })) {
        None
    } else if ((head(head(xs)) == 76) &&
        (nth(3, head(xs)) == u) &&
        (!(nth(2, head(xs)) == u)) &&
        (!(nth(2, head(xs)) == 11))) {
        xa_obj_fs_x64_r11_ok_p(tail(xs), u)
    } else {
        let m = xa_be_x64_ccw_ins_gpr_mask(head(xs));
        if ((m >= 0) && ((m & al_wrap((1 << 11))) == 0) && ((m & al_wrap((1 << (u & 63)))) == 0)) {
            xa_obj_fs_x64_r11_ok_p(tail(xs), u)
        } else {
            None
        }
    }
}

// local
fn xa_obj_fs_x64_r11_rw(xs: Val, u: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        xa_obj_fs_x64_r11_rw(tail(xs), u, cons(
            if ((head(ins) == 76) && (nth(3, ins) == u)) {
                vec![76, nth(1, ins), nth(2, ins), 11]
            } else {
                ins
            },
            acc
        ))
    }
}

// local
fn xa_obj_fs_x64_reuse_r11_zero(xs: Val, pre: Val) -> Val {
    if xs.is_none() {
        None
    } else if ((head(head(xs)) == 163) &&
        (nth(1, head(xs)) == nth(2, head(xs))) &&
        (!(nth(1, head(xs)) == 0)) &&
        (!(nth(1, head(xs)) == 11)) &&
        al_truthy(&(xa_obj_fs_x64_r11_ok_p(tail(xs), nth(1, head(xs)))))) {
        xa_rev_prepend(pre, xa_obj_fs_x64_r11_rw(tail(xs), nth(1, head(xs)), None))
    } else if ((head(head(xs)) == 4) && (!(nth(1, head(xs)) == 11))) {
        xa_obj_fs_x64_reuse_r11_zero(tail(xs), cons(head(xs), pre))
    } else {
        None
    }
}

/// Emit one x86-64 freestanding export trampoline: single-load fast path + linearizable single-word atomic CAS slow path.
// local
fn xa_obj_fs_x64_tramp(d: Val, flbl: Val, idx: Val, fn_lbl_map: Val, td: Val, need: Val) -> Val {
    let c_sym = xa_ffi_exp_c_sym(d);
    let params = xa_ffi_exp_params(d);
    let ret_ty = xa_ffi_exp_ret(d).to_string();
    let on_err = xa_ffi_exp_on_error(d);
    let untag_r = xa_be_x64_leaf_untag_clone_try_ex(d, flbl, idx, td);
    let untag0 = (if untag_r.is_none() { None } else { head(untag_r) });
    let nnz_p = (if (!untag_r.is_none()) { tail(untag_r) } else { None });
    let clone0 = (if untag0.is_none() { xa_be_x64_leaf_clone_try(d, flbl, idx, td) } else { untag0 });
    let untag_p = (!untag0.is_none());
    let cl_res = (if (!clone0.is_none()) { cons(clone0, need) } else { (if (!(al_truthy(&(xa_obj_fs_call_sig_ok_p(params, ret_ty))))) { None } else { {
        let req_fx = ((ret_ty == "i64") || (ret_ty == "int"));
        let cl = xa_obj_fs_air_closure(vec![cons(flbl, req_fx)], idx, fn_lbl_map, HashMap::new());
        if cl.is_none() {
            None
        } else {
            cons(
                xa_append_fast(
                    vec![vec![18, 5], vec![9, flbl], vec![19, 5]],
                    xa_append_fast(xa_be_x64_leaf_ret_conv(ret_ty), vec![vec![21]])
                ),
                xa_obj_fs_merge_keys(map_keys(cl), need)
            )
        }
    } }) });
    if cl_res.is_none() {
        panic!("{}", concat("--freestanding requires zero-GC pure-scalar exports (failed on ", c_sym, ")"));
    } else {
        let body0 = head(cl_res);
        let need1 = tail(cl_res);
        let has64 = xa_obj_fs_x64_has_chk64_p(params);
        let nn_fast_p = if al_truthy(&(untag_p)) {
            (if al_truthy(&(has64)) { (xa_list_len(params) <= 5) } else { None })
        } else {
            None
        };
        let body1 = if (al_truthy(&(nn_fast_p)) && al_truthy(&(nnz_p)) && pairp(body0) && (head(head(body0)) == 0)) {
            {
                let dz = xa_obj_fs_x64_drop_rax0_zext(tail(body0), None);
                if dz.is_none() {
                    body0
                } else {
                    cons(head(body0), dz)
                }
            }
        } else {
            body0
        };
        let body = if (al_truthy(&(nn_fast_p)) && pairp(body1) && (head(head(body1)) == 0)) {
            {
                let rz = xa_obj_fs_x64_reuse_r11_zero(tail(body1), None);
                if rz.is_none() {
                    body1
                } else {
                    cons(head(body1), rz)
                }
            }
        } else {
            body1
        };
        let l_slow = concat(".Lfs_slow_", c_sym);
        let l_ovf = concat(".Lfs_ovf_", c_sym);
        let l_tag = concat(".Lfs_tag_", c_sym);
        let l_ok = (if al_truthy(&(nnz_p)) { concat(".Lfs_ok_", c_sym) } else { l_tag });
        let l_uninit = concat(".Lfs_uninit_", c_sym);
        let l_sh = concat(".Lfs_sh_", c_sym);
        let l_retu = concat(".Lfs_retu_", c_sym);
        let g0a = cons(vec![16, 11, "rt_lib_fs_guard"], cons(vec![0, c_sym], vec![vec![51]]));
        let g0 = (if al_truthy(&(has64)) { g0a } else { cons(vec![10, 11, 0], g0a) });
        let g1 = cons(
            vec![5, "ne", l_slow],
            if al_truthy(&(nn_fast_p)) {
                xa_be_x64_leaf_chk_nn_args(params, g0)
            } else {
                xa_be_x64_leaf_chk_args_td(params, None, g0)
            }
        );
        let g2 = if al_truthy(&(untag_p)) {
            cons(vec![0, l_tag], g1)
        } else {
            xa_be_x64_leaf_tag_args_td(params, 0, 0, 0, None, cons(vec![0, l_tag], g1))
        };
        let s0 = cons(vec![27, 11, 11], vec![vec![0, l_slow]]);
        let s1 = if al_truthy(&(has64)) {
            cons(vec![5, "ne", l_ovf], xa_be_x64_leaf_chk_args_td(params, None, s0))
        } else {
            s0
        };
        let s1b = if al_truthy(&(nn_fast_p)) {
            {
                let __th_1 = s1;
                let __th_2 = cons(vec![16, 0, "rt_lib_fs_guard"], __th_1);
                let __th_3 = cons(vec![10, 0, 0], __th_2);
                cons(vec![5, "e", l_ok], __th_3)
            }
        } else {
            s1
        };
        let s1c = {
            let __th_1 = s1b;
            let __th_2 = cons(vec![15, 10, "rt_lib_fs_guard"], __th_1);
            let __th_3 = cons(vec![4, 0, 2], __th_2);
            let __th_4 = cons(vec![27, 11, 11], __th_3);
            let __th_5 = cons(vec![74, 10, 0, 11], __th_4);
            let __th_6 = cons(vec![5, "e", l_ok], __th_5);
            let __th_7 = cons(vec![10, 0, 0], __th_6);
            let __th_8 = cons(vec![5, "e", l_ok], __th_7);
            cons(vec![7, l_uninit], __th_8)
        };
        let s1d = if al_truthy(&(nnz_p)) {
            {
                let __th_1 = s1c;
                let __th_2 = cons(vec![0, l_ok], __th_1);
                let __th_3 = xa_be_x64_leaf_nn_test_rax(params, 0, None, __th_2);
                let __th_4 = cons(vec![5, "e", l_tag], __th_3);
                let __th_5 = cons(vec![27, 0, 0], __th_4);
                cons(vec![21], __th_5)
            }
        } else {
            s1c
        };
        let s2 = {
            let __th_1 = s1d;
            let __th_2 = cons(vec![0, l_ovf], __th_1);
            let __th_3 = cons(vec![15, 10, "rt_lib_fs_guard"], __th_2);
            let __th_4 = cons(vec![27, 0, 0], __th_3);
            let __th_5 = cons(vec![4, 11, 2], __th_4);
            let __th_6 = cons(vec![74, 10, 0, 11], __th_5);
            let __th_7 = cons(vec![5, "e", l_retu], __th_6);
            let __th_8 = cons(vec![10, 0, 2], __th_7);
            let __th_9 = cons(vec![5, "e", l_retu], __th_8);
            let __th_10 = cons(vec![0, l_uninit], __th_9);
            let __th_11 = cons(vec![10, 0, 1], __th_10);
            let __th_12 = cons(vec![5, "ne", l_sh], __th_11);
            let __th_13 = cons(vec![4, 11, 4], __th_12);
            let __th_14 = cons(vec![74, 10, 0, 11], __th_13);
            let __th_15 = cons(vec![5, "ne", l_slow], __th_14);
            let __th_16 = cons(vec![7, l_retu], __th_15);
            let __th_17 = cons(vec![0, l_sh], __th_16);
            let __th_18 = cons(vec![10, 0, 3], __th_17);
            let __th_19 = cons(vec![5, "e", concat(l_sh, "_w")], __th_18);
            let __th_20 = cons(vec![10, 0, 5], __th_19);
            let __th_21 = cons(vec![5, "ne", l_retu], __th_20);
            let __th_22 = cons(vec![0, concat(l_sh, "_w")], __th_21);
            let __th_23 = cons(vec![4, 11, 6], __th_22);
            let __th_24 = cons(vec![74, 10, 0, 11], __th_23);
            let __th_25 = cons(vec![5, "ne", l_slow], __th_24);
            let __th_26 = cons(vec![0, l_retu], __th_25);
            xa_obj_fs_x64_ret_err(ret_ty, on_err, __th_26)
        };
        cons(xa_rev_prepend(g2, xa_append_fast(body, reverse(s2))), need1)
    }
}

// local
fn xa_obj_fs_x64_emit_helpers(u_irs: Val, need: Val, acc: Val) -> Val {
    if u_irs.is_none() {
        xa_obj_flatten_irs_rev(reverse(acc), None)
    } else {
        let ir = head(u_irs);
        let lbl = (if (pairp(ir) && pairp(head(ir)) && (head(head(ir)) == 0)) { nth(1, head(ir)) } else { None });
        if (stringp(lbl) && need.contains_key(lbl)) {
            let st = xa_obj_fs_x64_strip_fn(ir, need);
            if head(st).is_none() {
                panic!("{}", concat("--freestanding rejected non-freestanding x86-64 helper ", concat(lbl, concat(": ", tail(st)))));
            } else {
                xa_obj_fs_x64_emit_helpers(tail(u_irs), need, cons(tail(st), acc))
            }
        } else {
            xa_obj_fs_x64_emit_helpers(tail(u_irs), need, acc)
        }
    }
}

// local
fn xa_obj_fs_x64_tramps_loop(exps: Val, fn_lbl_map: Val, idx: Val, td: Val, need: Val, acc: Val) -> Val {
    if exps.is_none() {
        cons(xa_obj_flatten_irs_rev(reverse(acc), None), need)
    } else {
        let d = head(exps);
        let flbl = xa_obj_resolve_fn_lbl(xa_ffi_exp_alien_fn(d), fn_lbl_map);
        let r = xa_obj_fs_x64_tramp(d, flbl, idx, fn_lbl_map, td, need);
        xa_obj_fs_x64_tramps_loop(tail(exps), fn_lbl_map, idx, td, tail(r), cons(head(r), acc))
    }
}

/// Emit a freestanding zero-GC, zero-libc, `0`-undefined-symbol x86-64-linux ELF64 `.o` object.
// !caps: (!fs-ro !try)
pub fn xa_obj_emit_x64_freestanding(lmod1: Val, cmod0: Val, top_fn: Val, exps: Val, exts: Val, cbs: Val, lib_pfx: Val, tgt_desc: Val, fn_lbl_map: Val, u_irs: Val) -> Val {
    let _v = xa_obj_fs_validate(lmod1, cmod0, top_fn, exps, exts, cbs);
    let idx = xa_be_x64_leaf_index(xa_air_mod_funcs(lmod1), u_irs, HashMap::new());
    let life_ir = xa_obj_fs_x64_lifecycle(lib_pfx);
    let tr = xa_obj_fs_x64_tramps_loop(exps, fn_lbl_map, idx, tgt_desc, HashMap::new(), None);
    let help_ir = xa_obj_fs_x64_emit_helpers(u_irs, tail(tr), None);
    let ncode = xa_norm_insts(xa_append_fast(life_ir, xa_append_fast(head(tr), help_ir)));
    let ndata = xa_norm_insts(xa_obj_fs_data_x64());
    let def_m = {
        let __th_1 = HashMap::new();
        let __th_2 = xa_obj_x64_collect_defs(ncode, __th_1);
        xa_obj_x64_collect_defs(ndata, __th_2)
    };
    let ext_syms = xa_obj_fs_x64_ext_refs(ncode, def_m, None);
    let _z = if ext_syms.is_none() {
        true
    } else {
        panic!("{}", concat("--freestanding internal error: unresolved external symbols: ", ext_syms.to_string()))
    };
    let gdefs = xa_append_fast(xa_obj_life_names_opt(lib_pfx, None), xa_obj_export_c_syms(exps, None));
    let bopts = vec![
        cons(sym("lib-p"), true),
        cons(sym("lib-pfx"), (if stringp(lib_pfx) { lib_pfx } else { "" })),
        cons(sym("rt-bss-labels"), None),
        cons(sym("tc-r15"), None),
        cons(sym("win64"), None),
        cons(sym("target"), tgt_desc)
    ];
    let bundle = xa_emit_x64_obj_bundle_opts(ncode, ndata, 0, gdefs, None, bopts);
    xa_obj_emit_elf_with_dbg(bundle, cmod0, tgt_desc)
}

/// Emit AArch64 freestanding error return sequence for return type `ret-ty` and sentinel `on-err`.
// local
fn xa_obj_fs_a64_ret_err(ret_ty: Val, on_err: Val, acc: Val) -> Val {
    let v = (if numberp(on_err) { on_err } else { 0 });
    if (ret_ty == "void") {
        cons(vec![sym("ret")], acc)
    } else if ((ret_ty == "f64") || (ret_ty == "f32")) {
        cons(vec![sym("ret")], cons(vec![sym("fmov-dx"), 0, 0], cons(vec![sym("movz"), 0, 0, 0], acc)))
    } else {
        cons(vec![sym("ret")], xa_be_a64_emit_imm64_onto(0, v, acc))
    }
}

/// Emit the 5 AArch64 freestanding lifecycle exports using one linearizable 7-state atomic word (`rt_lib_fs_guard`).
// local
fn xa_obj_fs_a64_lifecycle(lib_pfx: Val) -> Val {
    let pfx = (if stringp(lib_pfx) { lib_pfx } else { "" });
    vec![
        vec![sym("lbl"), concat(pfx, "alien_abi_version")],
        vec![sym("movz"), 0, 1, 0],
        vec![sym("ret")],
        vec![sym("lbl"), concat(pfx, "alien_lib_thread_detach")],
        vec![sym("movz"), 0, 0, 0],
        vec![sym("ret")],
        vec![sym("lbl"), concat(pfx, "alien_last_error")],
        vec![sym("adr-lbl"), 9, "rt_lib_fs_guard"],
        vec![sym("ldar-x"), 10, 9],
        vec![sym("cmp-i"), 10, 2],
        vec![sym("bcond"), "eq", ".Lfs_a64_le_ovf"],
        vec![sym("cmp-i"), 10, 5],
        vec![sym("bcond"), "eq", ".Lfs_a64_le_shut"],
        vec![sym("cmp-i"), 10, 4],
        vec![sym("bcond"), "eq", ".Lfs_a64_le_un"],
        vec![sym("cmp-i"), 10, 6],
        vec![sym("bcond"), "eq", ".Lfs_a64_le_un"],
        vec![sym("movz"), 0, 0, 0],
        vec![sym("ret")],
        vec![sym("lbl"), ".Lfs_a64_le_ovf"],
        vec![sym("adr-lbl"), 0, "rt_fs_msg_ovf"],
        vec![sym("ret")],
        vec![sym("lbl"), ".Lfs_a64_le_shut"],
        vec![sym("adr-lbl"), 0, "rt_fs_msg_shut"],
        vec![sym("ret")],
        vec![sym("lbl"), ".Lfs_a64_le_un"],
        vec![sym("adr-lbl"), 0, "rt_fs_msg_uninit"],
        vec![sym("ret")],
        vec![sym("lbl"), concat(pfx, "alien_lib_shutdown")],
        vec![sym("adr-lbl"), 9, "rt_lib_fs_guard"],
        vec![sym("movz"), 10, 3, 0],
        vec![sym("stlr-x"), 10, 9],
        vec![sym("movz"), 0, 0, 0],
        vec![sym("ret")],
        vec![sym("lbl"), concat(pfx, "alien_lib_init")],
        vec![sym("adr-lbl"), 9, "rt_lib_fs_guard"],
        vec![sym("lbl"), ".Lfs_a64_init_lp"],
        vec![sym("ldaxr-x"), 10, 9],
        vec![sym("cmp-i"), 10, 1],
        vec![sym("bcond"), "eq", ".Lfs_a64_init_go"],
        vec![sym("cmp-i"), 10, 4],
        vec![sym("bcond"), "eq", ".Lfs_a64_init_go"],
        vec![sym("cbz"), 10, ".Lfs_a64_init_ok"],
        vec![sym("cmp-i"), 10, 2],
        vec![sym("bcond"), "eq", ".Lfs_a64_init_ok"],
        vec![sym("movz"), 11, 5, 0],
        vec![sym("stlxr-x"), 12, 11, 9],
        vec![sym("cbnz"), 12, ".Lfs_a64_init_lp"],
        vec![sym("movn"), 0, 0, 0],
        vec![sym("ret")],
        vec![sym("lbl"), ".Lfs_a64_init_go"],
        vec![sym("movz"), 11, 0, 0],
        vec![sym("stlxr-x"), 12, 11, 9],
        vec![sym("cbnz"), 12, ".Lfs_a64_init_lp"],
        vec![sym("lbl"), ".Lfs_a64_init_ok"],
        vec![sym("movz"), 0, 0, 0],
        vec![sym("ret")]
    ]
}

/// Positive AArch64 helper MIR audit: opcode allowlist + no `x28` + split code/data target + path/slot-sound frame proof.
// local
fn xa_obj_fs_a64_inst_ok_p(ins: Val) -> Val {
    let op = (if pairp(ins) { head(ins) } else { None });
    let __xar_case_k = op;
    if __xar_case_k == sym("lbl") || __xar_case_k == sym("b") || __xar_case_k == sym("bl") || __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("ret") || __xar_case_k == sym("nop") || __xar_case_k == sym("align8") || __xar_case_k == sym("align16") || __xar_case_k == sym("align32") {
        true
    } else if __xar_case_k == sym("movz") || __xar_case_k == sym("movk") || __xar_case_k == sym("movn") || __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("cset") || __xar_case_k == sym("ccmp-i") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("adrp-ldr-lbl") {
        (!(nth(1, ins) == 28))
    } else if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("mov-sp") || __xar_case_k == sym("add-sp") || __xar_case_k == sym("sub-sp") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("str-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("str-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") {
        ((!(nth(1, ins) == 28)) && (!(nth(2, ins) == 28)))
    } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("add-ext") || __xar_case_k == sym("sub-ext") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("stp-pre") || __xar_case_k == sym("ldp-post") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("ldp-off") {
        ((!(nth(1, ins) == 28)) && ((!(nth(2, ins) == 28)) && (!(nth(3, ins) == 28))))
    } else if __xar_case_k == sym("madd") || __xar_case_k == sym("msub") {
        (
            (!(nth(1, ins) == 28)) &&
            ((!(nth(2, ins) == 28)) && ((!(nth(3, ins) == 28)) && (!(nth(4, ins) == 28))))
        )
    } else if __xar_case_k == sym("otherwise") {
        None
    } else {
        unreachable!("non-exhaustive case")
    }
}

// local
fn xa_obj_fs_a64_local_defs(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        xa_obj_fs_a64_local_defs(tail(xs), (if (pairp(ins) && al_eq(head(ins), sym("lbl"))) { map_put(m, nth(1, ins), true) } else { m }))
    }
}

// local
fn xa_obj_fs_a64_ctl_target(ins: Val) -> Val {
    if (!pairp(ins)) {
        None
    } else {
        let __xar_case_k = head(ins);
        if __xar_case_k == sym("b") || __xar_case_k == sym("bl") {
            nth(1, ins)
        } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz-far") {
            nth(2, ins)
        } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz-far") {
            nth(3, ins)
        } else if __xar_case_k == sym("otherwise") {
            None
        } else {
            unreachable!("non-exhaustive case")
        }
    }
}

// local
fn xa_obj_fs_a64_data_target(ins: Val) -> Val {
    if (!pairp(ins)) {
        None
    } else {
        let __xar_case_k = head(ins);
        if __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("adrp-ldr-lbl") {
            nth(2, ins)
        } else if __xar_case_k == sym("otherwise") {
            None
        } else {
            unreachable!("non-exhaustive case")
        }
    }
}

// local
fn xa_obj_fs_a64_csave_p(r: Val) -> Val {
    (numberp(r) && (((r >= 19) && (r <= 27)) || ((r == 29) || (r == 30))))
}

// local
fn xa_obj_fs_a64_wr_reg(ins: Val) -> Val {
    let op = (if pairp(ins) { head(ins) } else { None });
    let __xar_case_k = op;
    if __xar_case_k == sym("movz") || __xar_case_k == sym("movk") || __xar_case_k == sym("movn") || __xar_case_k == sym("cset") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("adrp-ldr-lbl") || __xar_case_k == sym("mov-rr") || __xar_case_k == sym("mov-sp") || __xar_case_k == sym("add-sp") || __xar_case_k == sym("sub-sp") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("add-ext") || __xar_case_k == sym("sub-ext") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("madd") || __xar_case_k == sym("msub") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldar-x") {
        nth(1, ins)
    } else if __xar_case_k == sym("otherwise") {
        -1
    } else {
        unreachable!("non-exhaustive case")
    }
}

/// Split AArch64 helper body into layout-ordered blocks `(lbl . insts)`.
// local
fn xa_obj_fs_a64_split_blks(xs: Val, cur: Val, insts: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(cons(cons(cur, reverse(insts)), acc))
    } else if (pairp(head(xs)) && al_eq(head(head(xs)), sym("lbl"))) {
        xa_obj_fs_a64_split_blks(tail(xs), nth(1, head(xs)), None, cons(cons(cur, reverse(insts)), acc))
    } else {
        xa_obj_fs_a64_split_blks(tail(xs), cur, cons(head(xs), insts), acc)
    }
}

/// Parse contiguous AArch64 canonical prologue starting at `(stp-pre 29 30 31 -2) (mov-rr 29 31)` with NO interior labels.
/// Requires every prologue store strictly below saved `x29`/`x30` (`off <= -8`, `stp-off <= -16`) and disjoint from prior slots.
// local
fn xa_obj_fs_a64_parse_prol_saves(xs: Val, slot_m: Val, s_offs: Val) -> Val {
    if xs.is_none() {
        vec![slot_m, s_offs, None]
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { None });
        if ((al_eq(op, sym("sub-i")) || al_eq(op, sym("sub-i12")) || al_eq(op, sym("sub-ext"))) &&
            (nth(1, ins) == 31) &&
            (nth(2, ins) == 31)) {
            xa_obj_fs_a64_parse_prol_saves(tail(xs), slot_m, s_offs)
        } else if (al_eq(op, sym("stp-off")) &&
            (nth(3, ins) == 29) &&
            numberp(nth(4, ins)) &&
            al_truthy(&({
                let b0 = al_wrap((nth(4, ins) * 8));
                (
                    (b0 <= -16) &&
                    (
                        (!(al_truthy(&(xa_obj_fs_off_hits_slot_p(b0, s_offs))))) &&
                        (!(al_truthy(&(xa_obj_fs_off_hits_slot_p(al_wrap((b0 + 8)), s_offs)))))
                    )
                )
            }))) {
            let r1 = nth(1, ins);
            let r2 = nth(2, ins);
            let b0 = al_wrap((nth(4, ins) * 8));
            let b1 = al_wrap((b0 + 8));
            let m1 = (if ((r1 >= 19) && (r1 <= 27)) { map_put(slot_m, r1, b0) } else { slot_m });
            let m2 = (if ((r2 >= 19) && (r2 <= 27)) { map_put(m1, r2, b1) } else { m1 });
            xa_obj_fs_a64_parse_prol_saves(tail(xs), m2, cons(b1, cons(b0, s_offs)))
        } else if ((al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x"))) &&
            (nth(2, ins) == 29) &&
            numberp(nth(3, ins)) &&
            (nth(3, ins) <= -8) &&
            (!(al_truthy(&(xa_obj_fs_off_hits_slot_p(nth(3, ins), s_offs)))))) {
            let r1 = nth(1, ins);
            let off = nth(3, ins);
            xa_obj_fs_a64_parse_prol_saves(tail(xs), (if ((r1 >= 19) && (r1 <= 27)) { map_put(slot_m, r1, off) } else { slot_m }), cons(off, s_offs))
        } else if (al_eq(op, sym("movz")) || al_eq(op, sym("movk")) || al_eq(op, sym("nop"))) {
            if (nth(1, ins) == 16) {
                xa_obj_fs_a64_parse_prol_saves(tail(xs), slot_m, s_offs)
            } else {
                vec![slot_m, s_offs, xs]
            }
        } else {
            vec![slot_m, s_offs, xs]
        }
    }
}

// local
fn xa_obj_fs_a64_parse_prol(fr: Val) -> Val {
    if (pairp(fr) &&
        pairp(tail(fr)) &&
        (head(fr) == vec![sym("stp-pre"), 29, 30, 31, -2]) &&
        (nth(1, fr) == vec![sym("mov-rr"), 29, 31])) {
        xa_obj_fs_a64_parse_prol_saves(tail(tail(fr)), HashMap::new(), None)
    } else {
        None
    }
}

/// Walk backwards from epilogue teardown; first-seen (last-before-ret) restore per reg is its final architectural value.
// local
fn xa_obj_fs_a64_collect_restores(rev_prev: Val, m: Val) -> Val {
    if rev_prev.is_none() {
        m
    } else {
        let ins = head(rev_prev);
        let op = (if pairp(ins) { head(ins) } else { None });
        if (al_eq(op, sym("ldp-off")) && (nth(3, ins) == 29)) {
            let r1 = nth(1, ins);
            let r2 = nth(2, ins);
            let b0 = al_wrap((nth(4, ins) * 8));
            let m1 = (if ((r1 >= 19) && (r1 <= 27) && (!m.contains_key(r1))) { map_put(m, r1, b0) } else { m });
            let m2 = if ((r2 >= 19) && (r2 <= 27) && (!m1.contains_key(r2))) {
                map_put(m1, r2, al_wrap((b0 + 8)))
            } else {
                m1
            };
            xa_obj_fs_a64_collect_restores(tail(rev_prev), m2)
        } else if ((al_eq(op, sym("ldur-x")) || al_eq(op, sym("ldr-x"))) &&
            (nth(2, ins) == 29) &&
            (nth(1, ins) >= 19) &&
            (nth(1, ins) <= 27)) {
            let r = nth(1, ins);
            xa_obj_fs_a64_collect_restores(tail(rev_prev), (if m.contains_key(r) { m } else { map_put(m, r, nth(3, ins)) }))
        } else {
            m
        }
    }
}

/// 2-state CFG frame proof for AArch64 helpers (`'pre` vs `'framed`, `bl` restricted to `need`, immutable saved slots, reachable-only emit).
// local
fn xa_obj_fs_a64_blk_step(xs: Val, st: Val, slot_m: Val, s_offs: Val, code_ok: Val, need: Val, prev: Val, succs: Val) -> Val {
    if xs.is_none() {
        vec![true, st, slot_m, s_offs, succs]
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { None });
        if (al_eq(st, sym("pre")) && (ins == vec![sym("stp-pre"), 29, 30, 31, -2])) {
            let pr = xa_obj_fs_a64_parse_prol(xs);
            if pr.is_none() {
                vec![None, None, None, None, None]
            } else {
                xa_obj_fs_a64_blk_step(nth(2, pr), sym("framed"), nth(0, pr), nth(1, pr), code_ok, need, None, succs)
            }
        } else {
            let ctl = xa_obj_fs_a64_ctl_target(ins);
            let dat = xa_obj_fs_a64_data_target(ins);
            let wr1 = (if al_eq(op, sym("ldp-off")) { nth(1, ins) } else { xa_obj_fs_a64_wr_reg(ins) });
            let wr2 = (if al_eq(op, sym("ldp-off")) { nth(2, ins) } else { -1 });
            let is_b = al_eq(op, sym("b"));
            let is_bl = al_eq(op, sym("bl"));
            let is_tail = (if al_truthy(&(is_b)) { (stringp(ctl) && need.contains_key(ctl)) } else { None });
            let is_exit = (if al_eq(op, sym("ret")) { true } else { is_tail });
            let is_cond = (
                al_eq(op, sym("bcond")) ||
                (
                    al_eq(op, sym("bcond-far")) ||
                    (
                        al_eq(op, sym("cbz")) ||
                        (
                            al_eq(op, sym("cbnz")) ||
                            (
                                al_eq(op, sym("cbz-far")) ||
                                (
                                    al_eq(op, sym("cbnz-far")) ||
                                    (
                                        al_eq(op, sym("tbz")) ||
                                        (al_eq(op, sym("tbnz")) || (al_eq(op, sym("tbz-far")) || al_eq(op, sym("tbnz-far"))))
                                    )
                                )
                            )
                        )
                    )
                )
            );
            let is_stp = al_eq(op, sym("stp-off"));
            let is_str = (
                al_eq(op, sym("stur-x")) ||
                (
                    al_eq(op, sym("str-x")) ||
                    (
                        al_eq(op, sym("stur-w")) ||
                        (al_eq(op, sym("str-w")) || (al_eq(op, sym("stur-b")) || al_eq(op, sym("str-b"))))
                    )
                )
            );
            let bad_store = al_or(
                if al_truthy(&(is_stp)) {
                    if (!(al_eq(st, sym("framed")))) {
                        true
                    } else {
                        if (!(nth(3, ins) == 29)) {
                            true
                        } else {
                            if (!(numberp(nth(4, ins)))) {
                                true
                            } else {
                                if (al_wrap((nth(4, ins) * 8)) > -16) {
                                    true
                                } else {
                                    al_or(
                                        xa_obj_fs_off_hits_slot_p(al_wrap((nth(4, ins) * 8)), s_offs),
                                        || xa_obj_fs_off_hits_slot_p(al_wrap((al_wrap((nth(4, ins) * 8)) + 8)), s_offs)
                                    )
                                }
                            }
                        }
                    }
                } else {
                    None
                },
                || if al_truthy(&(is_str)) {
                    if (!(al_eq(st, sym("framed")))) {
                        true
                    } else {
                        if (!(nth(2, ins) == 29)) {
                            true
                        } else {
                            if (!(numberp(nth(3, ins)))) {
                                true
                            } else {
                                (if (nth(3, ins) > -8) { true } else { xa_obj_fs_off_hits_slot_p(nth(3, ins), s_offs) })
                            }
                        }
                    }
                } else {
                    None
                }
            );
            let is_epil_mov_sp = (
                al_eq(st, sym("framed")) &&
                (
                    (ins == vec![sym("mov-rr"), 31, 29]) &&
                    (pairp(tail(xs)) && (head(tail(xs)) == vec![sym("ldp-post"), 29, 30, 31, 2]))
                )
            );
            let is_epil_ldp = if al_eq(st, sym("framed")) {
                if (ins == vec![sym("ldp-post"), 29, 30, 31, 2]) {
                    if pairp(tail(xs)) {
                        {
                            let nx = head(tail(xs));
                            let nop = (if pairp(nx) { head(nx) } else { None });
                            (
                                al_eq(nop, sym("ret")) ||
                                (al_eq(nop, sym("b")) && (stringp(nth(1, nx)) && need.contains_key(nth(1, nx))))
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
            };
            let epil_ok = if ((!(al_eq(st, sym("framed")))) || (!al_truthy(&(is_exit)))) {
                true
            } else {
                if pairp(prev) {
                    if pairp(tail(prev)) {
                        if (head(prev) == vec![sym("ldp-post"), 29, 30, 31, 2]) {
                            if (nth(1, prev) == vec![sym("mov-rr"), 31, 29]) {
                                xa_obj_fs_slots_match_p(map_keys(slot_m), slot_m, xa_obj_fs_a64_collect_restores(tail(tail(prev)), HashMap::new()))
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
            };
            let wr_ok = if al_eq(st, sym("pre")) {
                (
                    (!(wr1 == 31)) &&
                    (
                        (!(wr2 == 31)) &&
                        ((!al_truthy(&(xa_obj_fs_a64_csave_p(wr1)))) && (!al_truthy(&(xa_obj_fs_a64_csave_p(wr2)))))
                    )
                )
            } else {
                if al_truthy(&((if (!(wr1 == 31)) { true } else { is_epil_mov_sp }))) {
                    (
                        (!(wr2 == 31)) &&
                        (
                            (!(wr1 == 29)) &&
                            (
                                (!(wr1 == 30)) &&
                                (
                                    (!(wr2 == 29)) &&
                                    (
                                        (!(wr2 == 30)) &&
                                        (
                                            ((!al_truthy(&(xa_obj_fs_a64_csave_p(wr1)))) || slot_m.contains_key(wr1)) &&
                                            ((!al_truthy(&(xa_obj_fs_a64_csave_p(wr2)))) || slot_m.contains_key(wr2))
                                        )
                                    )
                                )
                            )
                        )
                    )
                } else {
                    None
                }
            };
            let ok = if al_truthy(&(xa_obj_fs_a64_inst_ok_p(ins))) {
                if ((!al_truthy(&(is_bl))) || (stringp(ctl) && need.contains_key(ctl))) {
                    if al_truthy(&(if al_truthy(&(is_bl)) {
                            is_bl
                        } else {
                            (ctl.is_none() || ((!stringp(ctl)) || code_ok.contains_key(ctl)))
                        })) {
                        if (dat.is_none() || (al_eq(op, sym("adr-ldr-x")) && (dat == "rt_val_t"))) {
                            if (al_eq(st, sym("framed")) ||
                                    ((!al_truthy(&(is_bl))) && (!(al_eq(op, sym("stp-pre")))) && (!(al_eq(op, sym("ldp-post")))))) {
                                if al_truthy(&(if al_eq(st, sym("pre")) {
                                        true
                                    } else {
                                        if (!(al_eq(op, sym("stp-pre")))) {
                                            (if (!(al_eq(op, sym("ldp-post")))) { true } else { is_epil_ldp })
                                        } else {
                                            None
                                        }
                                    })) {
                                    if (!al_truthy(&(bad_store))) {
                                        (if al_truthy(&(wr_ok)) { epil_ok } else { None })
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
            };
            if (!al_truthy(&(ok))) {
                vec![None, None, None, None, None]
            } else if al_truthy(&(is_exit)) {
                vec![true, st, slot_m, s_offs, succs]
            } else if (al_truthy(&(is_b)) && (!ctl.is_none())) {
                vec![true, st, slot_m, s_offs, cons(vec![ctl, st, slot_m, s_offs], succs)]
            } else if (al_truthy(&(is_cond)) && (!ctl.is_none())) {
                xa_obj_fs_a64_blk_step(tail(xs), st, slot_m, s_offs, code_ok, need, cons(ins, prev), cons(vec![ctl, st, slot_m, s_offs], succs))
            } else {
                xa_obj_fs_a64_blk_step(tail(xs), st, slot_m, s_offs, code_ok, need, cons(ins, prev), succs)
            }
        }
    }
}

// local
fn xa_obj_fs_a64_cfg_audit(wl: Val, bmap: Val, nmap: Val, code_ok: Val, need: Val, seen: Val) -> Val {
    if wl.is_none() {
        seen
    } else {
        let it = head(wl);
        let lbl = nth(0, it);
        let st = nth(1, it);
        let sm = nth(2, it);
        let so = nth(3, it);
        let prev = seen.get(lbl);
        if (!prev.is_none()) {
            if (al_eq(nth(0, prev), st) && (nth(1, prev) == sm) && (nth(2, prev) == so)) {
                xa_obj_fs_a64_cfg_audit(tail(wl), bmap, nmap, code_ok, need, seen)
            } else {
                None
            }
        } else if (!bmap.contains_key(lbl)) {
            None
        } else {
            let ins = bmap.get(lbl);
            let r = xa_obj_fs_a64_blk_step(ins, st, sm, so, code_ok, need, None, None);
            if head(r).is_none() {
                None
            } else {
                let ft_p = {
                    let rv = reverse(ins);
                    if rv.is_none() {
                        true
                    } else {
                        {
                            let op = (if pairp(head(rv)) { head(head(rv)) } else { None });
                            ((!(al_eq(op, sym("ret")))) && (!(al_eq(op, sym("b")))))
                        }
                    }
                };
                let nxt = (if al_truthy(&(ft_p)) { nmap.get(lbl) } else { None });
                let wl1 = if nxt.is_none() {
                    tail(wl)
                } else {
                    cons(vec![nxt, nth(1, r), nth(2, r), nth(3, r)], tail(wl))
                };
                xa_obj_fs_a64_cfg_audit(xa_append_fast(nth(4, r), wl1), bmap, nmap, code_ok, need, map_put(seen, lbl, vec![st, sm, so]))
            }
        }
    }
}

// local
fn xa_obj_fs_a64_strip_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (pairp(tail(xs)) &&
        pairp(tail(tail(xs))) &&
        (head(xs) == vec![sym("ldr-x"), 16, 28, 504]) &&
        (nth(1, xs) == vec![sym("cmp-sp"), 31, 16]) &&
        (nth(2, xs) == vec![sym("bcond"), "ls", "rt_sb_stack_err"])) {
        xa_obj_fs_a64_strip_loop(tail(tail(tail(xs))), acc)
    } else if (head(xs) == vec![sym("str-x"), 31, 28, 224]) {
        xa_obj_fs_a64_strip_loop(tail(xs), acc)
    } else {
        xa_obj_fs_a64_strip_loop(tail(xs), cons(head(xs), acc))
    }
}

// local
fn xa_obj_fs_a64_strip_fn(ir: Val, need: Val) -> Val {
    if (ir.is_none() || (!pairp(head(ir))) || (!(al_eq(head(head(ir)), sym("lbl"))))) {
        None
    } else {
        let flbl = nth(1, head(ir));
        let body = xa_obj_fs_a64_strip_loop(tail(ir), None);
        let code_ok = xa_obj_fs_a64_local_defs(ir, need);
        let blks = xa_obj_fs_a64_split_blks(body, flbl, None, None);
        let bmap = xa_be_x64_leaf_blk_map(blks, HashMap::new());
        let nmap = xa_be_x64_leaf_next_map(blks, HashMap::new());
        let seen = if body.is_none() {
            None
        } else {
            xa_obj_fs_a64_cfg_audit(vec![vec![flbl, sym("pre"), HashMap::new(), None]], bmap, nmap, code_ok, need, HashMap::new())
        };
        if seen.is_none() {
            None
        } else {
            xa_obj_fs_keep_seen_blks(blks, seen, true, None)
        }
    }
}

/// Emit one AArch64 freestanding export trampoline: single acquire load fast path + linearizable single-word LL/SC CAS slow path.
// local
fn xa_obj_fs_a64_tramp(d: Val, flbl: Val, idx: Val, fn_lbl_map: Val, need: Val) -> Val {
    let c_sym = xa_ffi_exp_c_sym(d);
    let params = xa_ffi_exp_params(d);
    let ret_ty = xa_ffi_exp_ret(d).to_string();
    let on_err = xa_ffi_exp_on_error(d);
    let untag0 = xa_be_a64_leaf_untag_clone_try(d, flbl, idx);
    let clone0 = (if untag0.is_none() { xa_be_a64_leaf_clone_try(d, flbl, idx) } else { untag0 });
    let untag_p = (!untag0.is_none());
    let cl_res = (if (!clone0.is_none()) { cons(clone0, need) } else { (if (!(al_truthy(&(xa_obj_fs_call_sig_ok_p(params, ret_ty))))) { None } else { {
        let req_fx = ((ret_ty == "i64") || (ret_ty == "int"));
        let cl = xa_obj_fs_air_closure(vec![cons(flbl, req_fx)], idx, fn_lbl_map, HashMap::new());
        let rc = (if ((ret_ty == "i64") || (ret_ty == "int")) { vec![vec![sym("sbfm"), 0, 0, 3, 63], vec![sym("ret")]] } else { (if (ret_ty == "bool") { vec![vec![sym("cmp-i"), 0, 7], vec![sym("cset"), 0, "ne"], vec![sym("ret")]] } else { vec![vec![sym("ret")]] }) });
        if cl.is_none() {
            None
        } else {
            cons(
                xa_append_fast(
                    vec![
                        vec![sym("stp-pre"), 29, 30, 31, -2],
                        vec![sym("bl"), flbl],
                        vec![sym("ldp-post"), 29, 30, 31, 2]
                    ],
                    rc
                ),
                xa_obj_fs_merge_keys(map_keys(cl), need)
            )
        }
    } }) });
    if cl_res.is_none() {
        panic!("{}", concat("--freestanding requires zero-GC pure-scalar exports (failed on ", c_sym, ")"));
    } else {
        let body = head(cl_res);
        let need1 = tail(cl_res);
        let l_slow = concat(".Lfs_a64_slow_", c_sym);
        let l_cas = concat(".Lfs_a64_cas_", c_sym);
        let l_tag = concat(".Lfs_a64_tag_", c_sym);
        let l_ovf = concat(".Lfs_a64_ovf_", c_sym);
        let l_ocas = concat(".Lfs_a64_ocas_", c_sym);
        let l_uninit = concat(".Lfs_a64_un_", c_sym);
        let l_sh = concat(".Lfs_a64_sh_", c_sym);
        let l_shw = concat(".Lfs_a64_shw_", c_sym);
        let l_retu = concat(".Lfs_a64_ru_", c_sym);
        let g0 = {
            let __th_1 = vec![vec![sym("lbl"), c_sym]];
            let __th_2 = cons(vec![sym("adr-lbl"), 9, "rt_lib_fs_guard"], __th_1);
            let __th_3 = cons(vec![sym("ldar-x"), 9, 9], __th_2);
            cons(vec![sym("cbnz"), 9, l_slow], __th_3)
        };
        let g1 = xa_be_a64_leaf_check_args(params, 0, l_slow, g0);
        let g2 = if al_truthy(&(untag_p)) {
            cons(vec![sym("lbl"), l_tag], g1)
        } else {
            xa_be_a64_leaf_tag_args(params, 0, cons(vec![sym("lbl"), l_tag], g1))
        };
        let s0 = xa_be_a64_leaf_check_args(params, 0, l_ovf, vec![vec![sym("lbl"), l_slow]]);
        let s1 = {
            let __th_1 = s0;
            let __th_2 = cons(vec![sym("adr-lbl"), 9, "rt_lib_fs_guard"], __th_1);
            let __th_3 = cons(vec![sym("lbl"), l_cas], __th_2);
            let __th_4 = cons(vec![sym("ldaxr-x"), 10, 9], __th_3);
            let __th_5 = cons(vec![sym("cbz"), 10, l_tag], __th_4);
            let __th_6 = cons(vec![sym("cmp-i"), 10, 2], __th_5);
            let __th_7 = cons(vec![sym("bcond"), "ne", l_uninit], __th_6);
            let __th_8 = cons(vec![sym("movz"), 11, 0, 0], __th_7);
            let __th_9 = cons(vec![sym("stlxr-x"), 12, 11, 9], __th_8);
            let __th_10 = cons(vec![sym("cbnz"), 12, l_cas], __th_9);
            let __th_11 = cons(vec![sym("b"), l_tag], __th_10);
            let __th_12 = cons(vec![sym("lbl"), l_ovf], __th_11);
            let __th_13 = cons(vec![sym("adr-lbl"), 9, "rt_lib_fs_guard"], __th_12);
            let __th_14 = cons(vec![sym("lbl"), l_ocas], __th_13);
            let __th_15 = cons(vec![sym("ldaxr-x"), 10, 9], __th_14);
            let __th_16 = cons(vec![sym("cmp-i"), 10, 2], __th_15);
            let __th_17 = cons(vec![sym("bcond"), "eq", l_retu], __th_16);
            let __th_18 = cons(vec![sym("cbnz"), 10, l_uninit], __th_17);
            let __th_19 = cons(vec![sym("movz"), 11, 2, 0], __th_18);
            let __th_20 = cons(vec![sym("stlxr-x"), 12, 11, 9], __th_19);
            let __th_21 = cons(vec![sym("cbnz"), 12, l_ocas], __th_20);
            let __th_22 = cons(vec![sym("b"), l_retu], __th_21);
            let __th_23 = cons(vec![sym("lbl"), l_uninit], __th_22);
            let __th_24 = cons(vec![sym("cmp-i"), 10, 1], __th_23);
            let __th_25 = cons(vec![sym("bcond"), "ne", l_sh], __th_24);
            let __th_26 = cons(vec![sym("movz"), 11, 4, 0], __th_25);
            let __th_27 = cons(vec![sym("stlxr-x"), 12, 11, 9], __th_26);
            let __th_28 = cons(vec![sym("cbnz"), 12, l_slow], __th_27);
            let __th_29 = cons(vec![sym("b"), l_retu], __th_28);
            let __th_30 = cons(vec![sym("lbl"), l_sh], __th_29);
            let __th_31 = cons(vec![sym("cmp-i"), 10, 3], __th_30);
            let __th_32 = cons(vec![sym("bcond"), "eq", l_shw], __th_31);
            let __th_33 = cons(vec![sym("cmp-i"), 10, 5], __th_32);
            let __th_34 = cons(vec![sym("bcond"), "ne", l_retu], __th_33);
            let __th_35 = cons(vec![sym("lbl"), l_shw], __th_34);
            let __th_36 = cons(vec![sym("movz"), 11, 6, 0], __th_35);
            let __th_37 = cons(vec![sym("stlxr-x"), 12, 11, 9], __th_36);
            let __th_38 = cons(vec![sym("cbnz"), 12, l_slow], __th_37);
            let __th_39 = cons(vec![sym("lbl"), l_retu], __th_38);
            xa_obj_fs_a64_ret_err(ret_ty, on_err, __th_39)
        };
        cons(xa_rev_prepend(g2, xa_append_fast(body, reverse(s1))), need1)
    }
}

// local
fn xa_obj_fs_a64_emit_helpers(u_irs: Val, need: Val, acc: Val) -> Val {
    if u_irs.is_none() {
        xa_obj_flatten_irs_rev(reverse(acc), None)
    } else {
        let ir = head(u_irs);
        let lbl = if (pairp(ir) && pairp(head(ir)) && al_eq(head(head(ir)), sym("lbl"))) {
            nth(1, head(ir))
        } else {
            None
        };
        if (stringp(lbl) && need.contains_key(lbl)) {
            let st = xa_obj_fs_a64_strip_fn(ir, need);
            if st.is_none() {
                panic!("{}", concat("--freestanding rejected non-freestanding AArch64 helper ", lbl));
            } else {
                xa_obj_fs_a64_emit_helpers(tail(u_irs), need, cons(st, acc))
            }
        } else {
            xa_obj_fs_a64_emit_helpers(tail(u_irs), need, acc)
        }
    }
}

// local
fn xa_obj_fs_a64_tramps_loop(exps: Val, fn_lbl_map: Val, idx: Val, need: Val, acc: Val) -> Val {
    if exps.is_none() {
        cons(xa_obj_flatten_irs_rev(reverse(acc), None), need)
    } else {
        let d = head(exps);
        let flbl = xa_obj_resolve_fn_lbl(xa_ffi_exp_alien_fn(d), fn_lbl_map);
        let r = xa_obj_fs_a64_tramp(d, flbl, idx, fn_lbl_map, need);
        xa_obj_fs_a64_tramps_loop(tail(exps), fn_lbl_map, idx, tail(r), cons(head(r), acc))
    }
}

/// Collect any control/data label referenced in AArch64 freestanding IR that is missing from `def-m`.
// local
fn xa_obj_fs_a64_ext_refs(insts: Val, def_m: Val, acc: Val) -> Val {
    if insts.is_none() {
        acc
    } else {
        let ins = head(insts);
        let c = xa_obj_fs_a64_ctl_target(ins);
        let d = xa_obj_fs_a64_data_target(ins);
        let lbl = (if stringp(c) { c } else { d });
        xa_obj_fs_a64_ext_refs(tail(insts), def_m, (if (stringp(lbl) && def_m.get(lbl).is_none()) { cons(lbl, acc) } else { acc }))
    }
}

/// Build freestanding zero-GC, zero-libc, `0`-undefined-symbol AArch64 IR payload for `xa-obj-a64-build-bundle`.
pub fn xa_obj_build_a64_freestanding_ir(lmod1: Val, cmod0: Val, top_fn: Val, exps: Val, exts: Val, cbs: Val, lib_pfx: Val, fn_lbl_map: Val, u_irs: Val) -> Val {
    let _v = xa_obj_fs_validate(lmod1, cmod0, top_fn, exps, exts, cbs);
    let idx = xa_be_a64_leaf_index(xa_air_mod_funcs(lmod1), u_irs, HashMap::new());
    let tr = xa_obj_fs_a64_tramps_loop(exps, fn_lbl_map, idx, HashMap::new(), None);
    let help_ir = xa_obj_fs_a64_emit_helpers(u_irs, tail(tr), None);
    let code_all = xa_append_fast(xa_obj_fs_a64_lifecycle(lib_pfx), xa_append_fast(head(tr), help_ir));
    let data_all = xa_be_a64_x86data_to_a64_loop(xa_obj_fs_data_x64(), None);
    let def_m = xa_obj_fs_a64_local_defs(data_all, xa_obj_fs_a64_local_defs(code_all, HashMap::new()));
    let ext_syms = xa_obj_fs_a64_ext_refs(code_all, def_m, None);
    let _z = if ext_syms.is_none() {
        true
    } else {
        panic!("{}", concat("--freestanding internal error: unresolved AArch64 external symbols: ", ext_syms.to_string()))
    };
    let gdefs = xa_append_fast(xa_obj_life_names_opt(lib_pfx, None), xa_obj_export_c_syms(exps, None));
    vec![code_all, data_all, 0, gdefs, None, xa_cmod_xcmdbg(cmod0)]
}

