// [Alien pure view (rust) | 69 fns, 0 structs | 1 effectful]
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

/// True when stypes `st` declares at least one newtype, so the module needs erasure.
pub fn xa_nte_needed_p(st: Val) -> Val {
    ((!st.is_none()) && (!((xa_sb_get_val(" ?nt", st)).is_none())))
}

/// Erased base code of newtype `n`, following its resolved raw base (`any` when unknown).
pub fn xa_nte_name_code(n: Val, st: Val) -> Val {
    let rep = xa_nt_rep(n, st);
    if rep.is_none() {
        0
    } else {
        xa_nte_code(xa_norm_type_in(head(rep), st, true, None, true), st)
    }
}

/// Nullable form of an erased code, mirroring `xa-norm-opt-type-in`.
pub fn xa_nte_opt(c: Val) -> Val {
    if ((c == 0) || (c == "bool") || (c == "list")) {
        c
    } else if (c == 1) {
        "opt:i64"
    } else if (stringp(c) && al_truthy(&(xa_typ_is_opt_p(c)))) {
        c
    } else if stringp(c) {
        concat("opt:", c)
    } else {
        c
    }
}

/// Erases one code: nominal strings, their nullable strings and every member of compound descriptors.
pub fn xa_nte_code(c: Val, st: Val) -> Val {
    if al_truthy(&(xa_nt_code_p(c))) {
        xa_nte_name_code(xa_nt_code_name(c), st)
    } else if (stringp(c) && (c.len() > 7) && al_truthy(&(string_eq_at(c, 0, "opt:nt:")))) {
        xa_nte_opt(head(xa_nte_codes(vec![(&c[4..c.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)], st, None)))
    } else if (pairp(c) && (al_eq(head(c), sym("or")) || al_eq(head(c), sym("or-inf")))) {
        xa_nte_union(head(c), xa_nte_codes(tail(c), st, None))
    } else if (pairp(c) && al_eq(head(c), sym("opt"))) {
        cons(sym("opt"), head(xa_nte_codes(vec![tail(c)], st, None)))
    } else if pairp(c) {
        xa_nte_codes(c, st, None)
    } else {
        c
    }
}

/// Erases each code of a list, keeping an improper tail.
pub fn xa_nte_codes(xs: Val, st: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs).is_none() {
        xa_rev_prepend(acc, xa_nte_code(xs, st))
    } else {
        xa_nte_codes(tail(xs), st, cons(xa_nte_code(head(xs), st), acc))
    }
}

/// Re-normalizes an erased union: duplicates merge, an `any` member widens to `any`, one member stands alone.
pub fn xa_nte_union(hd: Val, ms: Val) -> Val {
    let u = xa_nte_dedupe(ms, None);
    if (!((member(0, u)).is_none())) {
        0
    } else if u.is_none() {
        0
    } else if tail(u).is_none() {
        head(u)
    } else {
        cons(hd, u)
    }
}

/// Members of `ms` without duplicates, in first-occurrence order.
pub fn xa_nte_dedupe(ms: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else if al_truthy(&(member(head(ms), acc))) {
        xa_nte_dedupe(tail(ms), acc)
    } else {
        xa_nte_dedupe(tail(ms), cons(head(ms), acc))
    }
}

/// Erases the codes of every function-type entry `(params . ret)` of a table.
pub fn xa_nte_ftab(ft: Val, st: Val) -> Val {
    if ft.is_none() {
        ft
    } else {
        xa_nte_ftab_loop(map_keys(ft), ft, st)
    }
}

/// Loop of `xa-nte-ftab` over the table's keys.
pub fn xa_nte_ftab_loop(ks: Val, ft: Val, st: Val) -> Val {
    if ks.is_none() {
        ft
    } else {
        let e = ft.get(head(ks));
        xa_nte_ftab_loop(tail(ks), (if pairp(e) { map_put(ft, head(ks), xa_nte_code(e, st)) } else { ft }), st)
    }
}

/// Erases the struct and ADT field codes of stypes (`struct:<n>`, `data:<n>`) and marks the module erased.
pub fn xa_nte_st0(st: Val) -> Val {
    xa_sb_put(" ?nt_erased", true, xa_nte_st0_loop(map_keys(st), st, st))
}

/// Loop of `xa-nte-st0`; codes are read through the unerased table `st0`.
pub fn xa_nte_st0_loop(ks: Val, st: Val, st0: Val) -> Val {
    if ks.is_none() {
        st
    } else {
        let k = head(ks);
        xa_nte_st0_loop(tail(ks), if (stringp(k) &&
                (al_truthy(&(string_eq_at(k, 0, "struct:"))) || al_truthy(&(string_eq_at(k, 0, "data:"))))) {
            map_put(st, k, xa_nte_code(st.get(k), st0))
        } else {
            st
        }, st0)
    }
}

/// Newtype names recorded in stypes.
pub fn xa_nte_names(st: Val) -> Val {
    let ns = xa_sb_get_val(" ?nt_names", st);
    if pairp(ns) {
        ns
    } else {
        None
    }
}

/// Adds the four helpers of newtype `n` to helper map `hm` as `name -> (kind n code raw)`.
pub fn xa_nte_add_helpers(n: Val, st: Val, hm: Val) -> Val {
    let m = xa_sb_get_val(concat(" ?ntmeta:", n), st);
    let rep = xa_nt_rep(n, st);
    let fld = nth(4, m);
    let code = xa_nte_name_code(n, st);
    let raw = head(rep);
    let mp = xa_split_mod_prefix(n);
    let h1 = map_put(hm, concat(head(mp), concat("make-", tail(mp))), vec![sym("mk"), n, code, raw]);
    let h2 = map_put(h1, concat(n, concat("-", fld)), vec![sym("acc"), n, code, raw]);
    let h3 = map_put(h2, concat(n, concat("-with-", fld)), vec![sym("with"), n, code, raw]);
    if al_truthy(&(nth(2, rep))) {
        h3
    } else {
        map_put(h3, concat(n, "-p"), vec![sym("pred"), n, code, raw])
    }
}

/// Helper map of every newtype in stypes.
pub fn xa_nte_helpers(ns: Val, st: Val, hm: Val) -> Val {
    if ns.is_none() {
        hm
    } else {
        xa_nte_helpers(tail(ns), st, xa_nte_add_helpers(head(ns), st, hm))
    }
}

/// Adds the names a binding list or parameter list binds.
pub fn xa_nte_bind_names(bs: Val, acc: Val) -> Val {
    if bs.is_none() {
        acc
    } else if (symbolp(bs) && (!bs.is_none())) {
        map_put(acc, string_downcase(bs.to_string()), true)
    } else if pairp(bs).is_none() {
        acc
    } else if (symbolp(head(bs)) && (!head(bs).is_none())) {
        xa_nte_bind_names(tail(bs), map_put(acc, string_downcase(head(bs).to_string()), true))
    } else if (pairp(head(bs)) && symbolp(head(head(bs))) && (!head(head(bs)).is_none())) {
        xa_nte_bind_names(tail(bs), map_put(acc, string_downcase(head(head(bs)).to_string()), true))
    } else {
        xa_nte_bind_names(tail(bs), acc)
    }
}

/// True when expression `e` (already erased) statically has base kind `code` in context `cx`
/// (`(hm ft st pcodes lenv notc)`): literals, typed parameters, guard forms, known builtin and user results.
pub fn xa_nte_known_p(e: Val, code: Val, cx: Val) -> Val {
    ((code == 0) || (xa_nte_kind_of(e, cx) == code))
}

/// Statically known base kind of an erased expression, or nil: fixnum, f64 and string literals (a BigInt literal
/// is not a fixnum), variables of the kind environment, guard forms, and known builtin and user results.
pub fn xa_nte_kind_of(e: Val, cx: Val) -> Val {
    if f64p(e) {
        "f64"
    } else if numberp(e) {
        if al_truthy(&(xa_fixnum_fits(e))) {
            1
        } else {
            None
        }
    } else if stringp(e) {
        "str"
    } else if (symbolp(e) && (!e.is_none())) {
        xa_sb_get_val(string_downcase(e.to_string()), nth(4, cx))
    } else if pairp(e).is_none() {
        None
    } else if symbolp(head(e)).is_none() {
        None
    } else if ((head(e).to_string() == "quote") &&
        pairp(tail(e)) &&
        (numberp(nth(1, e)) || f64p(nth(1, e)) || stringp(nth(1, e)))) {
        xa_nte_kind_of(nth(1, e), cx)
    } else if (head(e).to_string() == "quote") {
        None
    } else {
        xa_nte_call_kind(string_downcase(head(e).to_string()), e, cx)
    }
}

/// Call arm of `xa-nte-kind-of`: a guard identity, a user function or builtin result code.
pub fn xa_nte_call_kind(hn: Val, e: Val, cx: Val) -> Val {
    let fe = xa_sb_get_val(hn, nth(1, cx));
    if (hn == "__xa_ntguard") {
        nth(1, e)
    } else if al_truthy(&(xa_sb_has_p(hn, nth(6, cx)))) {
        None
    } else if pairp(fe) {
        if (tail(fe) == 0) {
            None
        } else {
            tail(fe)
        }
    } else if (!((xa_sb_get_val(hn, nth(0, cx))).is_none())) {
        None
    } else {
        let bt = xa_typ_builtin_ret(xa_bi_name(hn), xa_list_len(tail(e)));
        if ((bt == 0) || pairp(bt)) {
            None
        } else {
            bt
        }
    }
}

/// Guard identity for an erased helper operand: the operand itself when its kind is known, else a let-bound
/// representation test raising the AIR entry-guard error.
pub fn xa_nte_guard_expr(e: Val, code: Val, raw: Val, cx: Val) -> Val {
    if al_truthy(&(xa_nte_known_p(e, code, cx))) {
        e
    } else {
        let g = string_to_symbol("__xa_ntg");
        vec![
            sym("__xa_ntguard"),
            code,
            vec![
                sym("let"),
                vec![vec![g, e]],
                vec![
                    sym("if"),
                    xa_nt_rep_test(g, raw, nth(2, cx)),
                    g,
                    vec![sym("__xa_b_error"), "Runtime type error\n"]
                ]
            ]
        ]
    }
}

/// Rewrites one helper call (exact arity) into its guard identity, or nil to keep the call.
pub fn xa_nte_call(h: Val, args: Val, cx: Val) -> Val {
    let kind = nth(0, h);
    let code = nth(2, h);
    let raw = nth(3, h);
    let n = xa_list_len(args);
    if (al_eq(kind, sym("mk")) && (n == 1)) {
        xa_nte_guard_expr(head(args), code, raw, cx)
    } else if (al_eq(kind, sym("acc")) && (n == 1)) {
        xa_nte_guard_expr(head(args), code, raw, cx)
    } else if (al_eq(kind, sym("with")) && (n == 2)) {
        let u = xa_nte_guard_expr(head(args), code, raw, cx);
        let v = xa_nte_guard_expr(nth(1, args), code, raw, cx);
        if (symbolp(u) || numberp(u) || stringp(u)) {
            v
        } else {
            vec![sym("let"), vec![vec![string_to_symbol("__xa_ntu0"), u]], v]
        }
    } else if (al_eq(kind, sym("pred")) && (n == 1)) {
        let a = head(args);
        if (symbolp(a) && (!a.is_none())) {
            xa_nt_rep_test(a, raw, nth(2, cx))
        } else {
            vec![
                sym("let"),
                vec![vec![string_to_symbol("__xa_ntg"), a]],
                xa_nt_rep_test(string_to_symbol("__xa_ntg"), raw, nth(2, cx))
            ]
        }
    } else {
        None
    }
}

/// Erases one expression: casts vanish, unshadowed helper calls become guard identities, quoted data, vector literals,
/// and `case` datum keys are kept verbatim, and `cond` clauses are erased element by element.
pub fn xa_nte_expr(e: Val, cx: Val) -> Val {
    if pairp(e).is_none() {
        e
    } else if symbolp(head(e)).is_none() {
        xa_nte_list(e, cx, None)
    } else if head(e).is_none() {
        xa_nte_list(e, cx, None)
    } else {
        let hn = string_downcase(head(e).to_string());
        if ((hn == "quote") || (hn == "__xa_vec_lit")) {
            e
        } else if (al_truthy(&(xa_nt_cast_head_p(hn))) && pairp(tail(e)) && pairp(tail(tail(e)))) {
            xa_nte_expr(nth(2, e), cx)
        } else if ((hn == "case") && pairp(tail(e))) {
            cons(
                head(e),
                cons(head(xa_nte_list(vec![nth(1, e)], cx, None)), xa_nte_case_cls(tail(tail(e)), cx, None))
            )
        } else if (hn == "cond") {
            cons(head(e), xa_nte_cond_cls(tail(e), cx, None))
        } else if ((hn == "let") && pairp(tail(e)) && al_truthy(&(xa_asm_proper_list_p(nth(1, e))))) {
            xa_nte_let(e, cx)
        } else if ((hn == "let*") && pairp(tail(e)) && al_truthy(&(xa_asm_proper_list_p(nth(1, e))))) {
            let r = xa_nte_letstar_binds(nth(1, e), cx, None);
            cons(head(e), cons(head(r), xa_nte_list(tail(tail(e)), tail(r), None)))
        } else if (al_truthy(&(xa_str_in(hn, "lambda", "fn-lambda"))) && pairp(tail(e))) {
            cons(head(e), cons(nth(1, e), xa_nte_list(tail(tail(e)), xa_nte_cx_forget(cx, nth(1, e)), None)))
        } else if (al_truthy(&(xa_str_in(hn, "mv-let", "bind", "multiple-value-bind"))) &&
            pairp(tail(e)) &&
            pairp(tail(tail(e)))) {
            cons(
                head(e),
                cons(
                    nth(1, e),
                    cons(
                        head(xa_nte_list(vec![nth(2, e)], cx, None)),
                        xa_nte_list(tail(tail(tail(e))), xa_nte_cx_forget(cx, nth(1, e)), None)
                    )
                )
            )
        } else {
            let h = xa_sb_get_val(hn, nth(0, cx));
            let args = xa_nte_list(tail(e), cx, None);
            let r = if (pairp(h) && (xa_sb_has_p(hn, nth(6, cx))).is_none()) {
                xa_nte_call(h, args, cx)
            } else {
                None
            };
            if r.is_none() {
                cons(head(e), args)
            } else {
                r
            }
        }
    }
}

/// Erases `case` clause bodies while keeping each clause's datum key head verbatim.
pub fn xa_nte_case_cls(cls: Val, cx: Val, acc: Val) -> Val {
    if cls.is_none() {
        reverse(acc)
    } else if pairp(cls).is_none() {
        xa_rev_prepend(acc, cls)
    } else if (pairp(head(cls)) && al_truthy(&(xa_asm_proper_list_p(head(cls))))) {
        xa_nte_case_cls(tail(cls), cx, cons(cons(head(head(cls)), xa_nte_list(tail(head(cls)), cx, None)), acc))
    } else {
        xa_nte_case_cls(tail(cls), cx, cons(head(cls), acc))
    }
}

/// Erases each test and body expression of `cond` clauses without treating the clause pair as a call.
pub fn xa_nte_cond_cls(cls: Val, cx: Val, acc: Val) -> Val {
    if cls.is_none() {
        reverse(acc)
    } else if pairp(cls).is_none() {
        xa_rev_prepend(acc, cls)
    } else if (pairp(head(cls)) && al_truthy(&(xa_asm_proper_list_p(head(cls))))) {
        xa_nte_cond_cls(tail(cls), cx, cons(xa_nte_list(head(cls), cx, None), acc))
    } else {
        xa_nte_cond_cls(tail(cls), cx, cons(head(cls), acc))
    }
}

/// Context `cx` with the names a binder list binds removed from the kind environment and added to lexical shadows.
pub fn xa_nte_cx_forget(cx: Val, bs: Val) -> Val {
    let env = xa_nte_forget_env(map_keys(xa_nte_bind_names(bs, HashMap::new())), nth(4, cx));
    let shad = xa_nte_bind_names(bs, nth(6, cx));
    vec![nth(0, cx), nth(1, cx), nth(2, cx), nth(3, cx), env, nth(5, cx), shad]
}

/// Removes every name of `ns` from kind environment `env`.
pub fn xa_nte_forget_env(ns: Val, env: Val) -> Val {
    if (ns.is_none() || env.is_none()) {
        env
    } else {
        xa_nte_forget_env(tail(ns), map_del(env, head(ns)))
    }
}

/// Erases `let*` bindings in order, each initializer seeing the kinds and shadows of earlier binders; returns
/// `(bindings . cx)` with the body context.
pub fn xa_nte_letstar_binds(bs: Val, cx: Val, acc: Val) -> Val {
    if pairp(bs).is_none() {
        cons(xa_rev_prepend(acc, bs), cx)
    } else if (pairp(head(bs)) && al_truthy(&(xa_asm_proper_list_p(head(bs))))) {
        let b = cons(head(head(bs)), xa_nte_list(tail(head(bs)), cx, None));
        let nenv = xa_nte_let_env(vec![b], nth(4, cx), cx);
        let nshad = xa_nte_bind_names(vec![b], nth(6, cx));
        xa_nte_letstar_binds(tail(bs), xa_nte_cx_env_shad(cx, nenv, nshad), cons(b, acc))
    } else {
        xa_nte_letstar_binds(tail(bs), cx, cons(head(bs), acc))
    }
}

/// Context `cx` with updated kind environment `env` and lexical shadow set `shad`.
pub fn xa_nte_cx_env_shad(cx: Val, env: Val, shad: Val) -> Val {
    vec![nth(0, cx), nth(1, cx), nth(2, cx), nth(3, cx), env, nth(5, cx), shad]
}

/// Erases a `let`, recording each binder's known base kind and lexical shadow for the body.
pub fn xa_nte_let(e: Val, cx: Val) -> Val {
    let bs = xa_nte_let_binds(nth(1, e), cx, None);
    let lenv = xa_nte_let_env(bs, nth(4, cx), cx);
    let shad = xa_nte_bind_names(bs, nth(6, cx));
    let cx2 = vec![nth(0, cx), nth(1, cx), nth(2, cx), nth(3, cx), lenv, nth(5, cx), shad];
    cons(head(e), cons(bs, xa_nte_list(tail(tail(e)), cx2, None)))
}

/// Erased binding list of a `let`.
pub fn xa_nte_let_binds(bs: Val, cx: Val, acc: Val) -> Val {
    if bs.is_none() {
        reverse(acc)
    } else if (pairp(head(bs)) && al_truthy(&(xa_asm_proper_list_p(head(bs))))) {
        xa_nte_let_binds(tail(bs), cx, cons(cons(head(head(bs)), xa_nte_list(tail(head(bs)), cx, None)), acc))
    } else {
        xa_nte_let_binds(tail(bs), cx, cons(head(bs), acc))
    }
}

/// Kind environment after a `let`: rebound names are forgotten, then two-element bindings whose erased initializer
/// has a statically known base kind (literal, guard, typed result) are recorded.
pub fn xa_nte_let_env(bs: Val, env: Val, cx: Val) -> Val {
    if bs.is_none() {
        env
    } else if (pairp(head(bs)) && symbolp(head(head(bs))) && (!head(head(bs)).is_none())) {
        let nm = string_downcase(head(head(bs)).to_string());
        let init = if (pairp(tail(head(bs))) && tail(tail(head(bs))).is_none()) {
            nth(1, head(bs))
        } else {
            None
        };
        let k0 = if (pairp(tail(head(bs))) && tail(tail(head(bs))).is_none()) {
            xa_nte_kind_of(init, cx)
        } else {
            None
        };
        let k = (if (k0 == 0) { None } else { k0 });
        xa_nte_let_env(tail(bs), if k.is_none() {
            (if env.is_none() { env } else { map_del(env, nm) })
        } else {
            map_put((if env.is_none() { HashMap::new() } else { env }), nm, k)
        }, cx)
    } else {
        xa_nte_let_env(tail(bs), env, cx)
    }
}

/// Erases each element of a list, keeping an improper tail.
pub fn xa_nte_list(xs: Val, cx: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs).is_none() {
        xa_rev_prepend(acc, xs)
    } else {
        xa_nte_list(tail(xs), cx, cons(xa_nte_expr(head(xs), cx), acc))
    }
}

/// Parameter kind environment `name -> erased code` of one function from its parameter list and erased codes.
pub fn xa_nte_param_env(ps: Val, codes: Val, acc: Val) -> Val {
    if (pairp(ps).is_none() || pairp(codes).is_none()) {
        acc
    } else {
        let p = head(ps);
        let nm = (if (symbolp(p) && (!p.is_none())) { string_downcase(p.to_string()) } else { (if (pairp(p) && symbolp(head(p)) && (!head(p).is_none())) { string_downcase(head(p).to_string()) } else { None }) });
        xa_nte_param_env(tail(ps), tail(codes), (if (nm.is_none() || (head(codes) == 0)) { acc } else { map_put(acc, nm, head(codes)) }))
    }
}

/// Erases the bodies of every function in `names` (the record's slot 3 holds its body forms).
pub fn xa_nte_funs(names: Val, funs: Val, hm: Val, ft: Val, st: Val, notc: Val) -> Val {
    if names.is_none() {
        funs
    } else {
        let frec = xa_sb_get_val(head(names), funs);
        if (pairp(frec).is_none() || pairp(tail(tail(tail(frec)))).is_none()) {
            xa_nte_funs(tail(names), funs, hm, ft, st, notc)
        } else {
            let fe = xa_sb_get_val(head(names), ft);
            let penv = xa_nte_param_env(nth(2, frec), (if pairp(fe) { head(fe) } else { None }), HashMap::new());
            let shad = xa_nte_bind_names(nth(2, frec), HashMap::new());
            let cx = vec![hm, ft, st, None, penv, notc, shad];
            let nbody = xa_nte_list(nth(3, frec), cx, None);
            let nrec = cons(
                nth(0, frec),
                cons(nth(1, frec), cons(nth(2, frec), cons(nbody, tail(tail(tail(tail(frec)))))))
            );
            xa_nte_funs(tail(names), map_put(funs, head(names), nrec), hm, ft, st, notc)
        }
    }
}

/// Replaces the `__xa_ntguard` markers the rewriting left with their plain guard expressions.
pub fn xa_nte_unmark(e: Val) -> Val {
    if pairp(e).is_none() {
        e
    } else if (symbolp(head(e)) && (head(e).to_string() == "quote")) {
        e
    } else if (symbolp(head(e)) && (head(e).to_string() == "__xa_ntguard")) {
        xa_nte_unmark(nth(2, e))
    } else {
        xa_nte_unmark_list(e, None)
    }
}

/// List loop of `xa-nte-unmark`.
pub fn xa_nte_unmark_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs).is_none() {
        xa_rev_prepend(acc, xs)
    } else {
        xa_nte_unmark_list(tail(xs), cons(xa_nte_unmark(head(xs)), acc))
    }
}

/// Erases a module whose stypes declare newtypes: tables, fixed-parameter codes, function bodies and top-level
/// forms; sets ` ?nt_erased`. `ft` and `st` are the tables to erase and store.
pub fn xa_nte_cmod_with(mod_: Val, ft: Val, st: Val) -> Val {
    let hm = xa_nte_helpers(xa_nte_names(st), st, HashMap::new());
    let notc = (!((xa_nth_safe(6, xa_cmod_cflags(mod_))).is_none()));
    let keep = (if al_truthy(&(xa_cmod_contracts_p(mod_))) { true } else { None });
    let hm2 = (if al_truthy(&(keep)) { xa_nte_drop_refined(hm, st) } else { hm });
    let ft1 = xa_nte_ftab(ft, st);
    let funs = xa_nte_funs(xa_cmod_xcmfunord(mod_), xa_cmod_xcmfuns(mod_), hm2, ft1, st, notc);
    let tops = xa_cmod_xcmtops(mod_);
    let ntops = if tops.is_none() {
        tops
    } else {
        xa_nte_list(tops, vec![hm2, ft1, st, None, HashMap::new(), notc, HashMap::new()], None)
    };
    let pfx = xa_cmod_xcmobjpfx(mod_);
    let ord = if (stringp(pfx) && (pfx.len() > 0)) {
        xa_cmod_xcmfunord(mod_)
    } else {
        xa_nte_live_ord(xa_cmod_xcmfunord(mod_), funs, hm2, ntops, xa_cmod_xcmexports(mod_))
    };
    let v = tail(tail(tail(mod_)));
    let fix = xa_cmod_xcmfixparams(mod_);
    let mod1 = xa_cmod_with_v(
        mod_,
        map_put(map_put(map_put(map_put(v, 0, funs), 1, ord), 4, ntops), 17, (if fix.is_none() { fix } else { xa_nte_code(fix, st) }))
    );
    xa_cmod_set_typtbl(mod1, vec![ft1, xa_nte_st0(st)])
}

/// Adds every symbol name occurring in the forms of proper list `cur` (quoted data skipped) to set `acc`, keeping
/// the pending list tails on `stk` so a nested list costs one cons instead of one per element.
pub fn xa_nte_syms(cur: Val, stk: Val, acc: Val) -> Val {
    if (!pairp(cur)) {
        if stk.is_none() {
            acc
        } else {
            xa_nte_syms(head(stk), tail(stk), acc)
        }
    } else {
        let e = head(cur);
        if (symbolp(e) && (!e.is_none())) {
            xa_nte_syms(tail(cur), stk, map_put(acc, string_downcase(e.to_string()), true))
        } else if pairp(e).is_none() {
            xa_nte_syms(tail(cur), stk, acc)
        } else if (symbolp(head(e)) && (head(e).to_string() == "quote")) {
            xa_nte_syms(tail(cur), stk, acc)
        } else if al_truthy(&(xa_asm_proper_list_p(e))) {
            xa_nte_syms(e, (if tail(cur).is_none() { stk } else { cons(tail(cur), stk) }), acc)
        } else {
            xa_nte_syms(tail(cur), stk, acc)
        }
    }
}

/// Symbols referenced by the bodies of the non-helper functions of `names`.
pub fn xa_nte_ref_syms(names: Val, funs: Val, hm: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let frec = xa_sb_get_val(head(names), funs);
        xa_nte_ref_syms(tail(names), funs, hm, if (al_truthy(&(xa_sb_has_p(head(names), hm))) || pairp(frec).is_none()) {
            acc
        } else {
            xa_nte_syms(vec![nth(3, frec)], None, acc)
        })
    }
}

/// Function order without the erased helpers nothing references any more (exported helpers stay), so an erased
/// program carries no dead wrapper functions.
pub fn xa_nte_live_ord(names: Val, funs: Val, hm: Val, tops: Val, exps: Val) -> Val {
    let refs = xa_nte_ref_syms(names, funs, hm, xa_nte_syms(vec![tops], None, HashMap::new()));
    xa_nte_live_ord_loop(names, hm, refs, exps, None)
}

/// Filter loop of `xa-nte-live-ord`.
pub fn xa_nte_live_ord_loop(names: Val, hm: Val, refs: Val, exps: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else if (al_truthy(&(xa_sb_has_p(head(names), hm))) &&
        (xa_sb_has_p(head(names), refs)).is_none() &&
        (member(head(names), exps)).is_none()) {
        xa_nte_live_ord_loop(tail(names), hm, refs, exps, acc)
    } else {
        xa_nte_live_ord_loop(tail(names), hm, refs, exps, cons(head(names), acc))
    }
}

/// Drops the helpers of refined newtypes from the rewrite map, so under `--check-contracts` they stay calls.
pub fn xa_nte_drop_refined(hm: Val, st: Val) -> Val {
    xa_nte_drop_refined_loop(map_keys(hm), hm, st)
}

/// Loop of `xa-nte-drop-refined`.
pub fn xa_nte_drop_refined_loop(ks: Val, hm: Val, st: Val) -> Val {
    if ks.is_none() {
        hm
    } else {
        let h = hm.get(head(ks));
        let m = xa_sb_get_val(concat(" ?ntmeta:", nth(1, h)), st);
        xa_nte_drop_refined_loop(tail(ks), if (pairp(m) && (!((nth(5, m)).is_none())) && (!(al_eq(nth(0, h), sym("pred"))))) {
            map_del(hm, head(ks))
        } else {
            hm
        }, st)
    }
}

/// Erases `mod` once (idempotent through ` ?nt_erased`); a module without newtypes is returned unchanged.
pub fn xa_nte_cmod(mod_: Val) -> Val {
    let tt = xa_cmod_typtbl(mod_);
    let st = (if tt.is_none() { None } else { head(tail(tt)) });
    if (xa_nte_needed_p(st).is_none() || al_truthy(&(xa_sb_has_p(" ?nt_erased", st)))) {
        mod_
    } else {
        xa_nte_finish(xa_nte_cmod_with(mod_, head(tt), st))
    }
}

/// Removes the internal guard markers from the erased module's function bodies and top-level forms.
pub fn xa_nte_finish(mod_: Val) -> Val {
    let funs = xa_nte_finish_funs(xa_cmod_xcmfunord(mod_), xa_cmod_xcmfuns(mod_));
    let tops = xa_cmod_xcmtops(mod_);
    let v = tail(tail(tail(mod_)));
    xa_cmod_with_v(
        mod_,
        map_put(map_put(v, 0, funs), 4, (if tops.is_none() { tops } else { xa_nte_unmark_list(tops, None) }))
    )
}

/// Loop of `xa-nte-finish` over function records.
pub fn xa_nte_finish_funs(names: Val, funs: Val) -> Val {
    if names.is_none() {
        funs
    } else {
        let frec = xa_sb_get_val(head(names), funs);
        xa_nte_finish_funs(tail(names), if (pairp(frec) && pairp(tail(tail(tail(frec))))) {
            map_put(funs, head(names), cons(
                nth(0, frec),
                cons(
                    nth(1, frec),
                    cons(nth(2, frec), cons(xa_nte_unmark_list(nth(3, frec), None), tail(tail(tail(tail(frec))))))
                )
            ))
        } else {
            funs
        })
    }
}

/// True when a code tree still holds a nominal code.
pub fn xa_nte_code_left_p(c: Val) -> Val {
    xa_nt_code_has_nt_p(c)
}

/// First function-type entry of `ks` that still holds a nominal code, or nil.
pub fn xa_nte_ft_left(ks: Val, ft: Val) -> Val {
    if ks.is_none() {
        None
    } else if al_truthy(&(xa_nte_code_left_p(ft.get(head(ks))))) {
        head(ks)
    } else {
        xa_nte_ft_left(tail(ks), ft)
    }
}

/// True when a form of proper list `cur` still holds a cast (quoted data skipped); pending list tails wait on `stk`,
/// so the walk conses once per nested list and converts each head symbol to a string once.
pub fn xa_nte_cast_left_p(cur: Val, stk: Val) -> Val {
    if (!pairp(cur)) {
        if stk.is_none() {
            None
        } else {
            xa_nte_cast_left_p(head(stk), tail(stk))
        }
    } else if pairp(head(cur)).is_none() {
        xa_nte_cast_left_p(tail(cur), stk)
    } else {
        let e = head(cur);
        let hs = (if (symbolp(head(e)) && (!head(e).is_none())) { head(e).to_string() } else { None });
        if (hs == "quote") {
            xa_nte_cast_left_p(tail(cur), stk)
        } else if (al_truthy(&(hs)) && al_truthy(&(xa_nt_cast_head_p(hs)))) {
            true
        } else if al_truthy(&(xa_asm_proper_list_p(e))) {
            xa_nte_cast_left_p(e, (if tail(cur).is_none() { stk } else { cons(tail(cur), stk) }))
        } else {
            xa_nte_cast_left_p(tail(cur), stk)
        }
    }
}

/// First function of `names` whose body still holds a cast, or nil.
pub fn xa_nte_fn_cast_left(names: Val, funs: Val) -> Val {
    if names.is_none() {
        None
    } else if al_truthy(&({
        let frec = xa_sb_get_val(head(names), funs);
        (if pairp(frec) { xa_nte_cast_left_p(vec![nth(3, frec)], None) } else { None })
    })) {
        head(names)
    } else {
        xa_nte_fn_cast_left(tail(names), funs)
    }
}

/// Fails the build when a module with newtypes reaches a representation consumer unerased, or when any nominal
/// code or cast survived erasure.
pub fn xa_nte_assert_done(mod_: Val) -> Val {
    let tt = xa_cmod_typtbl(mod_);
    let ft = (if tt.is_none() { None } else { head(tt) });
    let st = (if tt.is_none() { None } else { head(tail(tt)) });
    if xa_nte_needed_p(st).is_none() {
        mod_
    } else if (xa_sb_has_p(" ?nt_erased", st)).is_none() {
        panic!("{}", "Internal error: newtype erasure did not run");
    } else {
        let fl = (if ft.is_none() { None } else { xa_nte_ft_left(map_keys(ft), ft) });
        let cl = xa_nte_fn_cast_left(xa_cmod_xcmfunord(mod_), xa_cmod_xcmfuns(mod_));
        if (!fl.is_none()) {
            panic!("{}", concat("Internal error: newtype code nt:", concat(fl, " survived erasure")));
        } else if (!cl.is_none()) {
            panic!("{}", concat("Internal error: newtype code nt:", concat(cl, " survived erasure")));
        } else {
            mod_
        }
    }
}

/// Shared frontend tail: with no newtype, today's `-O2` precheck, transforms and type pass byte for byte; with one,
/// nominal checks and erasure first, then a rebuilt `-O2` table, the `-O2` steps on the erased module and the
/// final type pass. Returns `(module . deferred-check)` like `xa-air-prep-cmod-tail`.
// !caps: (!jit !try)
pub fn xa_nte_stage(mod1c: Val, mres0: Val, o2: Val, pre_done: Val, defer_gtyp: Val) -> Val {
    let tt = xa_cmod_typtbl(mod1c);
    let st = (if tt.is_none() { None } else { head(tail(tt)) });
    if xa_nte_needed_p(st).is_none() {
        let mod1pre = (if al_truthy(&(o2)) { xa_o2_precheck_mod_with(mod1c, mres0) } else { mod1c });
        let mod1t0 = if al_truthy(&(o2)) {
            nth(0, xa_o2_transform_mod_mres_opts(mod1pre, mres0, pre_done))
        } else {
            mod1pre
        };
        let mod1t = if al_eq(o2, sym("size")) {
            xa_cmod_set_o2(mod1t0, cons(sym("size"), tail(xa_cmod_xcmo2(mod1t0))))
        } else {
            mod1t0
        };
        xa_infer_types_mod_core(mod1t, (!al_truthy(&(pre_done))), true, defer_gtyp)
    } else {
        let notc = (!((xa_nth_safe(6, xa_cmod_cflags(mod1c))).is_none()));
        let mode = if al_truthy(&(notc)) {
            xa_nte_cmod(mod1c)
        } else {
            head(xa_infer_types_mod_core(mod1c, (!al_truthy(&(pre_done))), None, None))
        };
        let _d = xa_nte_assert_done(mode);
        let mres1 = if al_truthy(&(o2)) {
            xa_o2_mres_build(xa_cmod_xcmfunord(mode), xa_cmod_xcmfuns(mode), None)
        } else {
            None
        };
        let mod1pre = (if al_truthy(&(o2)) { xa_o2_precheck_mod_with(mode, mres1) } else { mode });
        let mod1t0 = if al_truthy(&(o2)) {
            nth(0, xa_o2_transform_mod_mres_opts(mod1pre, mres1, true))
        } else {
            mod1pre
        };
        let mod1t = if al_eq(o2, sym("size")) {
            xa_cmod_set_o2(mod1t0, cons(sym("size"), tail(xa_cmod_xcmo2(mod1t0))))
        } else {
            mod1t0
        };
        let tr = xa_infer_types_mod_core(mod1t, None, true, None);
        cons(xa_nte_assert_done(head(tr)), tail(tr))
    }
}

/// Validates a seven-element `(__xa_newtype_meta name ntparams tparams base field preds)` record.
pub fn xa_nte_valid_meta_p(m: Val) -> Val {
    if pairp(m) {
        if al_truthy(&(xa_asm_proper_list_p(m))) {
            if (xa_list_len(m) == 7) {
                if al_truthy(&(xa_nte_lc_name_p(nth(1, m)))) {
                    if numberp(nth(2, m)) {
                        if (nth(2, m) >= 0) {
                            if al_truthy(&(xa_asm_proper_list_p(nth(3, m)))) {
                                if (xa_list_len(nth(3, m)) == nth(2, m)) {
                                    if al_truthy(&(xa_nte_lc_names_p(nth(3, m)))) {
                                        if al_truthy(&(if symbolp(nth(4, m)) {
                                                true
                                            } else {
                                                if pairp(nth(4, m)) {
                                                    (if al_truthy(&(xa_asm_proper_list_p(nth(4, m)))) { symbolp(head(nth(4, m))) } else { None })
                                                } else {
                                                    None
                                                }
                                            })) {
                                            if (!((nth(4, m)).is_none())) {
                                                if al_truthy(&(xa_nte_clean_p(vec![nth(4, m)]))) {
                                                    if al_truthy(&(xa_nte_lc_name_p(nth(5, m)))) {
                                                        if al_truthy(&(xa_asm_proper_list_p(nth(6, m)))) {
                                                            xa_nte_clean_p(vec![nth(6, m)])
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

/// True for a non-empty lowercase name string.
pub fn xa_nte_lc_name_p(s: Val) -> Val {
    (stringp(s) && ((s.len() > 0) && (string_downcase(s) == s)))
}

/// True when every element is a non-empty lowercase name string.
pub fn xa_nte_lc_names_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if al_truthy(&(xa_nte_lc_name_p(head(xs)))) {
        xa_nte_lc_names_p(tail(xs))
    } else {
        None
    }
}

/// True when a published form tree holds no internal `__xa_` symbol and no non-data atom.
pub fn xa_nte_clean_p(stk: Val) -> Val {
    if stk.is_none() {
        true
    } else if pairp(head(stk)) {
        xa_nte_clean_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        al_truthy(&(string_eq_at(string_downcase(head(stk).to_string()), 0, "__xa_")))) {
        None
    } else if (head(stk).is_none() || symbolp(head(stk)) || numberp(head(stk)) || stringp(head(stk))) {
        xa_nte_clean_p(tail(stk))
    } else {
        None
    }
}

/// Lowercased newtype names of the records among `metas` (raw meta forms).
pub fn xa_nte_meta_names(metas: Val, acc: Val) -> Val {
    if pairp(metas).is_none() {
        acc
    } else if al_truthy(&(xa_nt_meta_form_p(head(metas)))) {
        xa_nte_meta_names(tail(metas), cons(nth(1, head(metas)), acc))
    } else {
        xa_nte_meta_names(tail(metas), acc)
    }
}

/// Lowercased symbol name with one leading `!` (unique) or `&` (borrow) sigil stripped, matching the linker's
/// `xal-t21a-strip-sigil`, so `&Buf` and `!Buf` mention newtype `buf`.
pub fn xa_nte_strip_sigil(s: Val) -> Val {
    if ((s.len() > 1) &&
        (((&s[0..1] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "!") ||
            ((&s[0..1] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "&"))) {
        (&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        s
    }
}

/// True when a form tree mentions one of the newtype names `ns` as a symbol, bare or behind a `!` / `&` sigil (quoted
/// data included: signature stubs carry types only).
pub fn xa_nte_mentions_p(stk: Val, ns: Val) -> Val {
    if stk.is_none() {
        None
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        al_truthy(&(member(xa_nte_strip_sigil(string_downcase(head(stk).to_string())), ns)))) {
        true
    } else if pairp(head(stk)) {
        xa_nte_mentions_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), ns)
    } else {
        xa_nte_mentions_p(tail(stk), ns)
    }
}

/// True when an interface needs the `(__xa_xif_feat "t21")` marker: it publishes a newtype record or a signature
/// that mentions a newtype (local or imported).
pub fn xa_nte_iface_t21_p(pub_metas: Val, defs: Val, ns: Val) -> Val {
    if (!((xa_nte_meta_names(pub_metas, None)).is_none())) {
        true
    } else {
        (if (!ns.is_none()) { xa_nte_mentions_p(vec![defs, pub_metas], ns) } else { None })
    }
}

/// True when one interface item is a Wave-T21 record: a newtype record, or a signature mentioning a newtype of `ns`.
pub fn xa_nte_item_t21_p(it: Val, ns: Val) -> Val {
    if al_truthy(&(xa_xif_item_kind_p(it, "xif-meta"))) {
        al_or(
            xa_nt_meta_form_p(nth(1, it)),
            || if (!ns.is_none()) {
                (if pairp(nth(1, it)) { xa_nte_mentions_p(vec![tail(nth(1, it))], ns) } else { None })
            } else {
                None
            }
        )
    } else if al_truthy(&(xa_xif_item_kind_p(it, "xif-sig"))) {
        (if (!ns.is_none()) { xa_nte_mentions_p(vec![nth(3, it)], ns) } else { None })
    } else {
        None
    }
}

/// Newtype names published by the newtype records among interface items.
pub fn xa_nte_item_names(items: Val, acc: Val) -> Val {
    if pairp(items).is_none() {
        acc
    } else if (al_truthy(&(xa_xif_item_kind_p(head(items), "xif-meta"))) &&
        al_truthy(&(xa_nt_meta_form_p(nth(1, head(items)))))) {
        xa_nte_item_names(tail(items), cons(nth(1, nth(1, head(items))), acc))
    } else {
        xa_nte_item_names(tail(items), acc)
    }
}

/// Group check over interface items: a Wave-T21 record outside any producer group, or inside a group whose
/// `(xif-unit <idx> <t21-p>)` boundary says nil, is rejected. Returns the items with the boundaries dropped.
pub fn xa_nte_chk_groups(items: Val, ns: Val, cur: Val, ok: Val, acc: Val) -> Val {
    if pairp(items).is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_xif_item_kind_p(head(items), "xif-unit"))) {
        let b = head(items);
        xa_nte_chk_groups(tail(items), ns, (if pairp(tail(b)) { nth(1, b) } else { "?" }), (pairp(tail(b)) && (pairp(tail(tail(b))) && (!((nth(2, b)).is_none())))), acc)
    } else if (ok.is_none() && al_truthy(&(xa_nte_item_t21_p(head(items), ns)))) {
        panic!("{}", concat("cross-unit interface of ", concat((if numberp(cur) { cur.to_string() } else { cur.to_string() }), " uses Wave-T21 records without the t21 marker")));
    } else {
        xa_nte_chk_groups(tail(items), ns, cur, ok, cons(head(items), acc))
    }
}

/// True when interface items carry at least one producer boundary.
pub fn xa_nte_has_units_p(items: Val) -> Val {
    if pairp(items).is_none() {
        None
    } else if al_truthy(&(xa_xif_item_kind_p(head(items), "xif-unit"))) {
        true
    } else {
        xa_nte_has_units_p(tail(items))
    }
}

/// Validates and flattens linker-provided interface items: without boundaries a list must hold no Wave-T21 record
/// unless it carries the t21 marker of a direct (single-producer) import; with boundaries every group is checked.
pub fn xa_nte_items(items: Val) -> Val {
    let ns = xa_nte_item_names(items, None);
    if al_truthy(&(xa_nte_has_units_p(items))) {
        xa_nte_chk_groups(items, ns, "?", None, None)
    } else if ns.is_none() {
        items
    } else if al_truthy(&(xa_nte_has_t21_marker_p(items))) {
        items
    } else {
        xa_nte_chk_groups(items, ns, "?", None, None)
    }
}

/// True when interface items include the `(__xa_xif_feat "t21")` marker.
pub fn xa_nte_has_t21_marker_p(items: Val) -> Val {
    if pairp(items).is_none() {
        None
    } else if (al_truthy(&(xa_xif_item_kind_p(head(items), "xif-meta"))) &&
        pairp(nth(1, head(items))) &&
        symbolp(head(nth(1, head(items)))) &&
        ((head(nth(1, head(items)))).to_string() == "__xa_xif_feat") &&
        (tail(nth(1, head(items))) == vec!["t21"])) {
        true
    } else {
        xa_nte_has_t21_marker_p(tail(items))
    }
}

/// User spelling of a published signature: internal `(__xa_ntu N B)` prints as the bare affine `N` and
/// `(__xa_ntb N B)` as `&N`, so XIF1 text never carries internal heads.
pub fn xa_nte_user_spell(e: Val) -> Val {
    if pairp(e).is_none() {
        e
    } else if al_truthy(&(xa_nt_ntu_p(e))) {
        nth(1, e)
    } else if al_truthy(&(xa_nt_ntb_p(e))) {
        let r = nth(1, e);
        if pairp(r) {
            cons(string_to_symbol(concat("&", head(r).to_string())), tail(r))
        } else {
            string_to_symbol(concat("&", r.to_string()))
        }
    } else {
        xa_nte_spell_list(e, None)
    }
}

/// List loop of `xa-nte-user-spell`, keeping an improper tail.
pub fn xa_nte_spell_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs).is_none() {
        xa_rev_prepend(acc, xs)
    } else {
        xa_nte_spell_list(tail(xs), cons(xa_nte_user_spell(head(xs)), acc))
    }
}

/// Ownership reconstruction for imported signatures: every `(xif-sig name arity stub)` stub has its `!N`, `&N` and
/// bare affine `N` types rewritten from the imported newtype records before slot extraction (no-op without one).
pub fn xa_nte_rw_items(items: Val, ifm: Val) -> Val {
    if (xa_nte_meta_names(ifm, None)).is_none() {
        items
    } else {
        xa_nte_rw_items_loop(items, xa_nt_collect_bases(ifm, HashMap::new()), None)
    }
}

/// Loop of `xa-nte-rw-items`.
pub fn xa_nte_rw_items_loop(items: Val, tbl: Val, acc: Val) -> Val {
    if pairp(items).is_none() {
        reverse(acc)
    } else if (al_truthy(&(xa_xif_item_kind_p(head(items), "xif-sig"))) &&
        pairp(tail(tail(tail(head(items)))))) {
        let it = head(items);
        xa_nte_rw_items_loop(tail(items), tbl, cons(vec![head(it), nth(1, it), nth(2, it), xa_nt_rw_expr(nth(3, it), tbl)], acc))
    } else {
        xa_nte_rw_items_loop(tail(items), tbl, cons(head(items), acc))
    }
}

