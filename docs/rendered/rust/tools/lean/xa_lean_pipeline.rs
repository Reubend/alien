// [Alien pure view (rust) | 220 fns, 0 structs | 0 effectful]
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

/// Rejects special forms and declarations from being used as thread-last (`->>`) pipeline steps.
pub fn xal_thread_bad_head_p(hn: Val) -> Val {
    (
        (hn == "quote") ||
        (
            (hn == "__xa_vec_lit") ||
            (
                (hn == "if") ||
                (
                    (hn == "cond") ||
                    (
                        (hn == "case") ||
                        (
                            (hn == "match") ||
                            (
                                (hn == "recv-match") ||
                                (
                                    (hn == "if-some") ||
                                    (
                                        (hn == "when-some") ||
                                        (
                                            (hn == "if-match") ||
                                            (
                                                (hn == "when-match") ||
                                                (
                                                    (hn == "pack-dyn") ||
                                                    (
                                                        (hn == "let") ||
                                                        (
                                                            (hn == "let*") ||
                                                            (
                                                                (hn == "par-let") ||
                                                                (
                                                                    (hn == "mv-let") ||
                                                                    (
                                                                        (hn == "bind") ||
                                                                        (
                                                                            (hn == "lambda") ||
                                                                            (
                                                                                (hn == "progn") ||
                                                                                (
                                                                                    (hn == "and") ||
                                                                                    (
                                                                                        (hn == "or") ||
                                                                                        (
                                                                                            (hn == "def") ||
                                                                                            (
                                                                                                (hn == "defun") ||
                                                                                                (
                                                                                                    (hn == "def-") ||
                                                                                                    (
                                                                                                        (hn == "defun-local") ||
                                                                                                        (
                                                                                                            (hn == "struct") ||
                                                                                                            (
                                                                                                                (hn == "defstruct") ||
                                                                                                                (
                                                                                                                    (hn == "newtype") ||
                                                                                                                    (
                                                                                                                        (hn == "data") ||
                                                                                                                        (
                                                                                                                            (hn == "module") ||
                                                                                                                            (
                                                                                                                                (hn == "import") ||
                                                                                                                                (
                                                                                                                                    (hn == "export") ||
                                                                                                                                    (
                                                                                                                                        (hn == "setq") ||
                                                                                                                                        (
                                                                                                                                            (hn == "defvar") ||
                                                                                                                                            (
                                                                                                                                                (hn == "while") ||
                                                                                                                                                (
                                                                                                                                                    (hn == "with-arena") ||
                                                                                                                                                    (
                                                                                                                                                        (hn == "catch-return") ||
                                                                                                                                                        (
                                                                                                                                                            (hn == "return-val") ||
                                                                                                                                                            (
                                                                                                                                                                (hn == "values") ||
                                                                                                                                                                (
                                                                                                                                                                    (hn == "future") ||
                                                                                                                                                                    (
                                                                                                                                                                        (hn == "map") ||
                                                                                                                                                                        (
                                                                                                                                                                            (hn == "->>") ||
                                                                                                                                                                            (
                                                                                                                                                                                (hn == "quasiquote") ||
                                                                                                                                                                                (
                                                                                                                                                                                    (hn == "unquote") ||
                                                                                                                                                                                    ((hn == "unquote-splicing") || ((hn == "defmacro") || ((hn == "nil") || (hn == "t"))))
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

/// Fast scan checking whether any form in the program mentions the `->>` threading macro.
pub fn xal_has_thread_loop(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if al_eq(e, sym("->>")) {
            true
        } else if pairp(e) {
            xal_has_thread_loop(cons(head(e), cons(tail(e), rem)))
        } else {
            xal_has_thread_loop(rem)
        }
    }
}

/// Collects every symbol appearing in the program so fresh `->>` temp bindings (`__th_N`) cannot capture user vars.
pub fn xal_thread_used_loop(stk: Val, used: Val) -> Val {
    if stk.is_none() {
        used
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if symbolp(e) {
            xal_thread_used_loop(rem, map_put(used, string_downcase(e.to_string()), true))
        } else if pairp(e) {
            xal_thread_used_loop(cons(head(e), cons(tail(e), rem)), used)
        } else {
            xal_thread_used_loop(rem, used)
        }
    }
}

/// Allocates the next hygienic `__th_N` temporary symbol not present in the program's used-symbol set.
pub fn xal_thread_fresh(n: Val, used: Val) -> Val {
    let nm = concat("__th_", n.to_string());
    if used.contains_key(nm) {
        xal_thread_fresh(al_wrap((n + 1)), used)
    } else {
        (string_to_symbol(nm), al_wrap((n + 1)), map_put(used, nm, true))
    }
}

/// Appends the threaded temporary symbol as the last argument of one `->>` step (bare fn or call list).
pub fn xal_thread_apply_step(st: Val, tsym: Val) -> Val {
    if symbolp(st) {
        if (st.is_none() ||
            al_eq(st, true) ||
            al_truthy(&(xal_thread_bad_head_p(string_downcase(st.to_string()))))) {
            cons(None, concat("Invalid ->> step: ", format_sexp(st)))
        } else {
            cons(true, vec![st, tsym])
        }
    } else if (pairp(st) && al_truthy(&(xal_proper_list_p(st)))) {
        let shd = head(st);
        if (pairp(shd) ||
            (symbolp(shd) &&
                (!shd.is_none()) &&
                (!(al_eq(shd, true))) &&
                (!al_truthy(&(xal_thread_bad_head_p(string_downcase(shd.to_string()))))))) {
            cons(true, append(st, vec![tsym]))
        } else {
            cons(None, concat("Invalid ->> step: ", format_sexp(st)))
        }
    } else {
        cons(None, concat("Invalid ->> step: ", format_sexp(st)))
    }
}

/// Lowers a multi-step `->>` pipeline into a hygienic `let*` chain matching the compiler's `->>` expansion.
pub fn xal_thread_build_letstar(steps: Val, prev_sym: Val, n: Val, used: Val, acc: Val) -> Val {
    let ar = xal_thread_apply_step(head(steps), prev_sym);
    if head(ar).is_none() {
        (None, tail(ar), n, used)
    } else if tail(steps).is_none() {
        (true, vec![sym("let*"), reverse(acc), tail(ar)], n, used)
    } else {
        let (nsym, n1, u1) = xal_thread_fresh(n, used);
        xal_thread_build_letstar(tail(steps), nsym, n1, u1, cons(vec![nsym, tail(ar)], acc))
    }
}

/// Expands `->>` forms across a list of argument or body expressions while threading the hygiene counter.
pub fn xal_thread_expand_list(xs: Val, n: Val, used: Val, acc: Val) -> Val {
    if xs.is_none() {
        (true, reverse(acc), n, used)
    } else {
        let (ok, v, n1, u1) = xal_thread_expand_expr(head(xs), n, used);
        if ok.is_none() {
            (None, v, n1, u1)
        } else {
            xal_thread_expand_list(tail(xs), n1, u1, cons(v, acc))
        }
    }
}

/// Expands `->>` forms inside `let`/`let*`/`par-let` initializer expressions.
pub fn xal_thread_expand_bnds(bnds: Val, n: Val, used: Val, acc: Val) -> Val {
    if bnds.is_none() {
        (true, reverse(acc), n, used)
    } else {
        let b = head(bnds);
        if (pairp(b) && al_truthy(&(xal_proper_list_p(b))) && (xal_proper_list_len(b) == 2)) {
            let (ok, rv, n1, u1) = xal_thread_expand_expr(head(tail(b)), n, used);
            if ok.is_none() {
                (None, rv, n1, u1)
            } else {
                xal_thread_expand_bnds(tail(bnds), n1, u1, cons(vec![head(b), rv], acc))
            }
        } else {
            xal_thread_expand_bnds(tail(bnds), n, used, cons(b, acc))
        }
    }
}

/// Expands `->>` forms across all test and body expressions of `cond` clauses.
pub fn xal_thread_expand_cond(cls: Val, n: Val, used: Val, acc: Val) -> Val {
    if cls.is_none() {
        (true, reverse(acc), n, used)
    } else {
        let cl = head(cls);
        if (pairp(cl) && al_truthy(&(xal_proper_list_p(cl)))) {
            let (ok, cl2, n1, u1) = xal_thread_expand_list(cl, n, used, None);
            if ok.is_none() {
                (None, cl2, n1, u1)
            } else {
                xal_thread_expand_cond(tail(cls), n1, u1, cons(cl2, acc))
            }
        } else {
            xal_thread_expand_cond(tail(cls), n, used, cons(cl, acc))
        }
    }
}

/// Expands `->>` forms inside `case` clause bodies without altering datum key lists.
pub fn xal_thread_expand_case(cls: Val, n: Val, used: Val, acc: Val) -> Val {
    if cls.is_none() {
        (true, reverse(acc), n, used)
    } else {
        let cl = head(cls);
        if (pairp(cl) && al_truthy(&(xal_proper_list_p(cl)))) {
            let (ok, b2, n1, u1) = xal_thread_expand_list(tail(cl), n, used, None);
            if ok.is_none() {
                (None, b2, n1, u1)
            } else {
                xal_thread_expand_case(tail(cls), n1, u1, cons(cons(head(cl), b2), acc))
            }
        } else {
            xal_thread_expand_case(tail(cls), n, used, cons(cl, acc))
        }
    }
}

/// Expands `->>` forms inside `match` `:when` guards and arm bodies while leaving patterns intact.
pub fn xal_thread_expand_match(cls: Val, n: Val, used: Val, acc: Val) -> Val {
    if cls.is_none() {
        (true, reverse(acc), n, used)
    } else {
        let cl = head(cls);
        if (pairp(cl) && al_truthy(&(xal_proper_list_p(cl))) && pairp(tail(cl))) {
            let pat = head(cl);
            let rest = tail(cl);
            if (symbolp(head(rest)) &&
                (string_downcase(head(rest).to_string()) == ":when") &&
                pairp(tail(rest)) &&
                pairp(tail(tail(rest)))) {
                let (ok, g2, n1, u1) = xal_thread_expand_expr(head(tail(rest)), n, used);
                if ok.is_none() {
                    (None, g2, n1, u1)
                } else {
                    let (ok2, b2, n2, u2) = xal_thread_expand_list(tail(tail(rest)), n1, u1, None);
                    if ok2.is_none() {
                        (None, b2, n2, u2)
                    } else {
                        xal_thread_expand_match(tail(cls), n2, u2, cons(cons(pat, cons(head(rest), cons(g2, b2))), acc))
                    }
                }
            } else {
                let (ok, b2, n1, u1) = xal_thread_expand_list(rest, n, used, None);
                if ok.is_none() {
                    (None, b2, n1, u1)
                } else {
                    xal_thread_expand_match(tail(cls), n1, u1, cons(cons(pat, b2), acc))
                }
            }
        } else {
            xal_thread_expand_match(tail(cls), n, used, cons(cl, acc))
        }
    }
}

/// Recursively expands every `->>` expression into hygienic `let*` chains while skipping quoted datums.
pub fn xal_thread_expand_expr(expr: Val, n: Val, used: Val) -> Val {
    if (!pairp(expr)) {
        (true, expr, n, used)
    } else if (!al_truthy(&(xal_proper_list_p(expr)))) {
        if (symbolp(head(expr)) && (string_downcase(head(expr).to_string()) == "->>")) {
            (None, "Malformed ->>: improper argument list", n, used)
        } else {
            (true, expr, n, used)
        }
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if (!symbolp(hd)) {
            xal_thread_expand_list(expr, n, used, None)
        } else {
            let hn = string_downcase(hd.to_string());
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                (true, expr, n, used)
            } else if (hn == "->>") {
                if args.is_none() {
                    (None, "Syntax error: ->> requires at least 1 argument", n, used)
                } else if tail(args).is_none() {
                    xal_thread_expand_expr(head(args), n, used)
                } else {
                    let (tsym, n1, u1) = xal_thread_fresh(n, used);
                    let (ok, built, n2, u2) = xal_thread_build_letstar(tail(args), tsym, n1, u1, vec![vec![tsym, head(args)]]);
                    if ok.is_none() {
                        (None, built, n2, u2)
                    } else {
                        xal_thread_expand_expr(built, n2, u2)
                    }
                }
            } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) &&
                pairp(args) &&
                al_truthy(&(xal_proper_list_p(head(args))))) {
                let (ok, b2, n1, u1) = xal_thread_expand_bnds(head(args), n, used, None);
                if ok.is_none() {
                    (None, b2, n1, u1)
                } else {
                    let (ok2, bd2, n2, u2) = xal_thread_expand_list(tail(args), n1, u1, None);
                    if ok2.is_none() {
                        (None, bd2, n2, u2)
                    } else {
                        (true, cons(hd, cons(b2, bd2)), n2, u2)
                    }
                }
            } else if (((hn == "mv-let") || (hn == "bind")) && pairp(args) && pairp(tail(args))) {
                let (ok, p2, n1, u1) = xal_thread_expand_expr(head(tail(args)), n, used);
                if ok.is_none() {
                    (None, p2, n1, u1)
                } else {
                    let (ok2, bd2, n2, u2) = xal_thread_expand_list(tail(tail(args)), n1, u1, None);
                    if ok2.is_none() {
                        (None, bd2, n2, u2)
                    } else {
                        (true, cons(hd, cons(head(args), cons(p2, bd2))), n2, u2)
                    }
                }
            } else if ((hn == "lambda") && pairp(args)) {
                let rest = tail(args);
                if (pairp(rest) &&
                    al_truthy(&(xal_arrow_sym_p(head(rest)))) &&
                    pairp(tail(rest)) &&
                    pairp(tail(tail(rest)))) {
                    let (ok, bd2, n1, u1) = xal_thread_expand_list(tail(tail(rest)), n, used, None);
                    if ok.is_none() {
                        (None, bd2, n1, u1)
                    } else {
                        (true, cons(hd, cons(head(args), cons(head(rest), cons(head(tail(rest)), bd2)))), n1, u1)
                    }
                } else {
                    let (ok, bd2, n1, u1) = xal_thread_expand_list(rest, n, used, None);
                    if ok.is_none() {
                        (None, bd2, n1, u1)
                    } else {
                        (true, cons(hd, cons(head(args), bd2)), n1, u1)
                    }
                }
            } else if (hn == "cond") {
                let (ok, c2, n1, u1) = xal_thread_expand_cond(args, n, used, None);
                if ok.is_none() {
                    (None, c2, n1, u1)
                } else {
                    (true, cons(hd, c2), n1, u1)
                }
            } else if ((hn == "case") && pairp(args)) {
                let (ok, k2, n1, u1) = xal_thread_expand_expr(head(args), n, used);
                if ok.is_none() {
                    (None, k2, n1, u1)
                } else {
                    let (ok2, c2, n2, u2) = xal_thread_expand_case(tail(args), n1, u1, None);
                    if ok2.is_none() {
                        (None, c2, n2, u2)
                    } else {
                        (true, cons(hd, cons(k2, c2)), n2, u2)
                    }
                }
            } else if ((hn == "match") && pairp(args)) {
                let (ok, s2, n1, u1) = xal_thread_expand_expr(head(args), n, used);
                if ok.is_none() {
                    (None, s2, n1, u1)
                } else {
                    let (ok2, c2, n2, u2) = xal_thread_expand_match(tail(args), n1, u1, None);
                    if ok2.is_none() {
                        (None, c2, n2, u2)
                    } else {
                        (true, cons(hd, cons(s2, c2)), n2, u2)
                    }
                }
            } else {
                let (ok, a2, n1, u1) = xal_thread_expand_list(args, n, used, None);
                if ok.is_none() {
                    (None, a2, n1, u1)
                } else {
                    (true, cons(hd, a2), n1, u1)
                }
            }
        }
    }
}

/// Expands `->>` forms appearing inside parameter refinement predicates `(x ty pred)`.
pub fn xal_thread_expand_params(ps: Val, n: Val, used: Val, acc: Val) -> Val {
    if ps.is_none() {
        (true, reverse(acc), n, used)
    } else {
        let p = head(ps);
        if (pairp(p) && al_truthy(&(xal_proper_list_p(p))) && (xal_proper_list_len(p) == 3)) {
            let (ok, pr2, n1, u1) = xal_thread_expand_expr(nth(2, p), n, used);
            if ok.is_none() {
                (None, pr2, n1, u1)
            } else {
                xal_thread_expand_params(tail(ps), n1, u1, cons(vec![head(p), head(tail(p)), pr2], acc))
            }
        } else {
            xal_thread_expand_params(tail(ps), n, used, cons(p, acc))
        }
    }
}

/// Expands `->>` forms across a function's return refinement, contracts, and body after its parameter list.
pub fn xal_thread_expand_rest(rest: Val, n: Val, used: Val) -> Val {
    if (pairp(rest) &&
        symbolp(head(rest)) &&
        (string_downcase(head(rest).to_string()) == "->") &&
        pairp(tail(rest)) &&
        pairp(tail(tail(rest)))) {
        let rt = head(tail(rest));
        let after = tail(tail(rest));
        let (ok, rt2, n1, u1) = if (pairp(rt) &&
        al_truthy(&(xal_proper_list_p(rt))) &&
        (xal_proper_list_len(rt) == 2) &&
        pairp(head(tail(rt)))) {
    {
        let (okp, pr2, np, up) = xal_thread_expand_expr(head(tail(rt)), n, used);
        if okp.is_none() {
            (None, pr2, np, up)
        } else {
            (true, vec![head(rt), pr2], np, up)
        }
    }
} else {
    (true, rt, n, used)
};
        if ok.is_none() {
            (None, rt2, n1, u1)
        } else if (pairp(after) && al_truthy(&(xal_cap_form_p(head(after)))) && pairp(tail(after))) {
            let (ok2, b2, n2, u2) = xal_thread_expand_list(tail(after), n1, u1, None);
            if ok2.is_none() {
                (None, b2, n2, u2)
            } else {
                (true, cons(head(rest), cons(rt2, cons(head(after), b2))), n2, u2)
            }
        } else {
            let (ok2, b2, n2, u2) = xal_thread_expand_list(after, n1, u1, None);
            if ok2.is_none() {
                (None, b2, n2, u2)
            } else {
                (true, cons(head(rest), cons(rt2, b2)), n2, u2)
            }
        }
    } else if (pairp(rest) && al_truthy(&(xal_cap_form_p(head(rest)))) && pairp(tail(rest))) {
        let (ok, b2, n1, u1) = xal_thread_expand_list(tail(rest), n, used, None);
        if ok.is_none() {
            (None, b2, n1, u1)
        } else {
            (true, cons(head(rest), b2), n1, u1)
        }
    } else {
        xal_thread_expand_list(rest, n, used, None)
    }
}

/// Expands `->>` across all top-level functions, laws, and expressions while leaving type declarations untouched.
pub fn xal_thread_expand_top_loop(forms: Val, n: Val, used: Val, acc: Val) -> Val {
    if forms.is_none() {
        cons(true, reverse(acc))
    } else {
        let f = head(forms);
        if (pairp(f) && al_truthy(&(xal_proper_list_p(f))) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "struct") ||
                (hn == "defstruct") ||
                (hn == "data") ||
                (hn == "type") ||
                (hn == "export") ||
                (hn == "extern-c") ||
                (hn == "export-c")) {
                xal_thread_expand_top_loop(tail(forms), n, used, cons(f, acc))
            } else if (((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) &&
                pairp(tail(f)) &&
                pairp(tail(tail(f))) &&
                al_truthy(&(xal_proper_list_p(nth(2, f))))) {
                let (ok, ps2, n1, u1) = xal_thread_expand_params(nth(2, f), n, used, None);
                if ok.is_none() {
                    cons(None, ps2)
                } else {
                    let (ok2, r2, n2, u2) = xal_thread_expand_rest(tail(tail(tail(f))), n1, u1);
                    if ok2.is_none() {
                        cons(None, r2)
                    } else {
                        xal_thread_expand_top_loop(tail(forms), n2, u2, cons(cons(head(f), cons(head(tail(f)), cons(ps2, r2))), acc))
                    }
                }
            } else if (((hn == "law") || (hn == "bidi-law") || (hn == "verify-theorem")) &&
                (xal_proper_list_len(f) >= 5) &&
                symbolp(head(tail(f))) &&
                al_truthy(&(xal_proper_list_p(nth(2, f))))) {
                let (ok1, l2, n1, u1) = xal_thread_expand_expr(nth(3, f), n, used);
                if ok1.is_none() {
                    cons(None, l2)
                } else {
                    let (ok2, r2, n2, u2) = xal_thread_expand_expr(nth(4, f), n1, u1);
                    if ok2.is_none() {
                        cons(None, r2)
                    } else {
                        xal_thread_expand_top_loop(tail(forms), n2, u2, cons(
                            cons(
                                head(f),
                                cons(head(tail(f)), cons(nth(2, f), cons(l2, cons(r2, tail(tail(tail(tail(tail(f)))))))))
                            ),
                            acc
                        ))
                    }
                }
            } else {
                let (ok, f2, n1, u1) = xal_thread_expand_expr(f, n, used);
                if ok.is_none() {
                    cons(None, f2)
                } else {
                    xal_thread_expand_top_loop(tail(forms), n1, u1, cons(f2, acc))
                }
            }
        } else if (pairp(f) && symbolp(head(f)) && (string_downcase(head(f).to_string()) == "->>")) {
            cons(None, "Malformed ->>: improper argument list")
        } else {
            xal_thread_expand_top_loop(tail(forms), n, used, cons(f, acc))
        }
    }
}

/// Top-level `->>` expansion pass running after module flattening so extractor and compiler desugar identically.
pub fn xal_expand_thread_forms(forms: Val) -> Val {
    if (!al_truthy(&(xal_has_thread_loop(vec![forms])))) {
        cons(true, forms)
    } else {
        let used = xal_thread_used_loop(vec![forms], HashMap::new());
        xal_thread_expand_top_loop(forms, 1, used, None)
    }
}

/// Returns a 4-value failure tuple `(nil msg 0 0)` for `xal-translate-program`.
pub fn xal_fail_mv4(msg: Val) -> Val {
    (None, msg, 0, 0)
}

/// Tests whether a pattern contains an `or` sub-pattern outside quoted data.
pub fn xal_pat_has_or_p(pat: Val) -> Val {
    if (!pairp(pat)) {
        None
    } else if (!al_truthy(&(xal_proper_list_p(pat)))) {
        None
    } else if (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit"))) {
        None
    } else if al_eq(head(pat), sym("or")) {
        true
    } else {
        xal_pats_have_or_p(tail(pat))
    }
}

/// Tests whether any pattern in a list contains an `or` sub-pattern.
pub fn xal_pats_have_or_p(pats: Val) -> Val {
    if (!pairp(pats)) {
        None
    } else if al_truthy(&(xal_pat_has_or_p(head(pats)))) {
        true
    } else {
        xal_pats_have_or_p(tail(pats))
    }
}

/// Counts the or-free disjuncts of a pattern, saturating at 129 so huge products are never built.
pub fn xal_pat_disj_count(pat: Val) -> Val {
    if ((!pairp(pat)) ||
        (!al_truthy(&(xal_proper_list_p(pat)))) ||
        al_eq(head(pat), sym("quote")) ||
        al_eq(head(pat), sym("__xa_vec_lit"))) {
        1
    } else if al_eq(head(pat), sym("or")) {
        xal_pat_disj_count_sum(tail(pat), 0)
    } else {
        xal_pat_disj_count_prod(tail(pat), 1)
    }
}

/// Saturating sum of the disjunct counts of `or` alternatives.
pub fn xal_pat_disj_count_sum(alts: Val, acc: Val) -> Val {
    if (acc > 128) {
        129
    } else if alts.is_none() {
        acc
    } else {
        xal_pat_disj_count_sum(tail(alts), al_wrap((acc + xal_pat_disj_count(head(alts)))))
    }
}

/// Saturating product of the disjunct counts of compound-pattern arguments (0 when an argument is an empty `or`).
pub fn xal_pat_disj_count_prod(args: Val, acc: Val) -> Val {
    if (acc == 0) {
        0
    } else if (acc > 128) {
        129
    } else if args.is_none() {
        acc
    } else {
        xal_pat_disj_count_prod(tail(args), al_wrap((acc * xal_pat_disj_count(head(args)))))
    }
}

/// Lists a pattern's or-free disjuncts, leftmost `or` varying slowest (the compiler's distribution order).
pub fn xal_pat_disjuncts(pat: Val) -> Val {
    if ((!pairp(pat)) ||
        (!al_truthy(&(xal_proper_list_p(pat)))) ||
        al_eq(head(pat), sym("quote")) ||
        al_eq(head(pat), sym("__xa_vec_lit"))) {
        vec![pat]
    } else if al_eq(head(pat), sym("or")) {
        xal_pat_disjuncts_alts(tail(pat), None)
    } else {
        xal_cons_each(head(pat), xal_pat_combos(tail(pat)))
    }
}

/// Concatenates the disjuncts of each `or` alternative in order.
pub fn xal_pat_disjuncts_alts(alts: Val, racc: Val) -> Val {
    if alts.is_none() {
        reverse(racc)
    } else {
        xal_pat_disjuncts_alts(tail(alts), xal_rev_append(xal_pat_disjuncts(head(alts)), racc))
    }
}

/// Cartesian product of the arguments' disjunct lists, leftmost argument varying slowest.
pub fn xal_pat_combos(args: Val) -> Val {
    if args.is_none() {
        vec![None]
    } else {
        let rest = xal_pat_combos(tail(args));
        xal_pat_combos_each(xal_pat_disjuncts(head(args)), rest, None)
    }
}

/// Prefixes every combination in `rest` with each disjunct of the current argument, in order.
pub fn xal_pat_combos_each(ds: Val, rest: Val, racc: Val) -> Val {
    if ds.is_none() {
        reverse(racc)
    } else {
        xal_pat_combos_each(tail(ds), rest, xal_rev_append(xal_cons_each(head(ds), rest), racc))
    }
}

/// Conses `x` onto every list in `xss`.
pub fn xal_cons_each(x: Val, xss: Val) -> Val {
    if xss.is_none() {
        None
    } else {
        cons(cons(x, head(xss)), xal_cons_each(x, tail(xss)))
    }
}

/// Normalizes one match clause pattern: bare `else` -> `_`; nested `or`s distributed (empty `or`s are left for the
/// validator to reject; more than 128 disjuncts fails closed like the compiler).
pub fn xal_mnorm_pat(pat: Val) -> Val {
    if (symbolp(pat) && (!pat.is_none()) && (string_downcase(pat.to_string()) == "else")) {
        cons(true, sym("_"))
    } else if (!al_truthy(&(xal_pat_has_or_p(pat)))) {
        cons(true, pat)
    } else {
        let n = xal_pat_disj_count(pat);
        if (n == 0) {
            cons(true, pat)
        } else if (n > 128) {
            cons(None, "Match error: or-pattern expansion exceeds 128 branches")
        } else {
            let ds = xal_pat_disjuncts(pat);
            cons(true, (if tail(ds).is_none() { head(ds) } else { cons(sym("or"), ds) }))
        }
    }
}

/// Normalizes the pattern of every clause in a `match`/`recv-match` clause list (non-pattern entries kept).
pub fn xal_mnorm_clauses(cls: Val, racc: Val) -> Val {
    if cls.is_none() {
        cons(true, reverse(racc))
    } else if (!pairp(cls)) {
        cons(true, xal_rev_append(racc, cls))
    } else if (!pairp(head(cls))) {
        xal_mnorm_clauses(tail(cls), cons(head(cls), racc))
    } else if (pairp(head(head(cls))) &&
        symbolp(head(head(head(cls)))) &&
        (string_downcase(head(head(head(cls))).to_string()) == ":after")) {
        xal_mnorm_clauses(tail(cls), cons(head(cls), racc))
    } else {
        xal_let_ok(
            np(xal_mnorm_pat(head(head(cls))))(),
            xal_mnorm_clauses(tail(cls), cons(cons(np, tail(head(cls))), racc))
        )
    }
}

/// Normalizes the clause patterns of one `match`/`recv-match` form.
pub fn xal_mnorm_match_form(e: Val) -> Val {
    if al_eq(head(e), sym("recv-match")) {
        xal_let_ok((ncls(xal_mnorm_clauses(tail(e), None)))(), cons(true, cons(head(e), ncls)))
    } else if pairp(tail(e)) {
        xal_let_ok(
            (ncls(xal_mnorm_clauses(tail(tail(e)), None)))(),
            cons(true, cons(head(e), cons(head(tail(e)), ncls)))
        )
    } else {
        cons(true, e)
    }
}

/// Explicit-stack rewriter applying `xal-mnorm-match-form` to every `match`/`recv-match` in an expression tree;
/// quoted data and `case` clause key datum lists are left untouched. Returns `(t . expr)` or `(nil . err)`.
pub fn xal_mnorm_eval(e: Val, kstk: Val) -> Val {
    if ((!pairp(e)) ||
        (!al_truthy(&(xal_proper_list_p(e)))) ||
        al_eq(head(e), sym("quote")) ||
        al_eq(head(e), sym("__xa_vec_lit")) ||
        al_eq(head(e), sym("quasiquote"))) {
        xal_mnorm_cont(cons(true, e), kstk)
    } else if (al_eq(head(e), sym("case")) && pairp(tail(e))) {
        xal_mnorm_eval(head(tail(e)), cons(vec![vec![head(e)], tail(tail(e)), true], kstk))
    } else {
        let r = if (al_eq(head(e), sym("match")) || al_eq(head(e), sym("recv-match"))) {
            xal_mnorm_match_form(e)
        } else {
            cons(true, e)
        };
        if head(r).is_none() {
            r
        } else {
            xal_mnorm_eval(head(tail(r)), cons(vec![None, tail(tail(r)), None], kstk))
        }
    }
}

/// Continuation step of `xal-mnorm-eval` rebuilding normalized lists bottom-up while keeping `case` key datums verbatim.
pub fn xal_mnorm_cont(res: Val, kstk: Val) -> Val {
    if head(res).is_none() {
        res
    } else if kstk.is_none() {
        res
    } else {
        let fr = head(kstk);
        let done = cons(tail(res), al_at(fr, 0));
        let todo = al_at(fr, 1);
        let is_case = al_at(fr, 2);
        if todo.is_none() {
            xal_mnorm_cont(cons(true, reverse(done)), tail(kstk))
        } else if al_truthy(&(is_case)) {
            let cl = head(todo);
            let rem = tail(todo);
            if (pairp(cl) && al_truthy(&(xal_proper_list_p(cl))) && pairp(tail(cl))) {
                xal_mnorm_eval(head(tail(cl)), cons(vec![vec![head(cl)], tail(tail(cl)), None], cons(vec![done, rem, true], tail(kstk))))
            } else {
                xal_mnorm_cont(cons(true, cl), cons(vec![done, rem, true], tail(kstk)))
            }
        } else {
            xal_mnorm_eval(head(todo), cons(vec![done, tail(todo), None], tail(kstk)))
        }
    }
}

/// Packs a 4-slot failure vector `(vec nil msg 0 0)` for arena-wrapped translation steps.
pub fn xal_fail_vec4(msg: Val) -> Val {
    vec![None, msg, 0, 0]
}

/// Push all defun bodies and `requires`/`ensures`/`decreases` clauses onto one flat worklist for shared static soundness gates.
pub fn xal_collect_stk_from_defuns(defuns: Val, acc: Val) -> Val {
    if defuns.is_none() {
        acc
    } else {
        let drec = head(defuns);
        xal_collect_stk_from_defuns(tail(defuns), xal_rev_append(
            al_at(drec, 6),
            xal_rev_append(al_at(drec, 7), xal_rev_append(al_at(drec, 8), xal_rev_append(al_at(drec, 2), acc)))
        ))
    }
}

/// Push both sides of every parsed law onto the shared static-validation expression worklist.
pub fn xal_collect_stk_from_laws(laws: Val, acc: Val) -> Val {
    if laws.is_none() {
        acc
    } else {
        let f = head(laws);
        xal_collect_stk_from_laws(tail(laws), cons(nth(3, f), cons(nth(4, f), acc)))
    }
}

/// Runs all static soundness and hygiene gates (duplicates, collisions, matches, div0, typed-vecs, type topo-sort).
pub fn xal_translate_validate(tdecls: Val, defuns: Val, laws: Val, top_other: Val, tenv: Val) -> Val {
    let stk0 = xal_rev_append(top_other, None);
    let stk1 = xal_collect_stk_from_laws(laws, stk0);
    let stk2 = xal_collect_stk_from_defuns(defuns, stk1);
    xal_let_ok(
        (_dup(xal_check_dup_tdecls_loop(tdecls, HashMap::new(), HashMap::new())))(
            _col(xal_check_lean_collisions(tdecls, defuns, laws, tenv)),
            _mat(xal_check_match_dups_loop(stk2, tenv)),
            _dz(xal_check_div0_loop(stk2)),
            _iv(xal_check_i64vec_parsed(defuns, laws, top_other, tenv)),
            _in(xal_check_intnum_parsed(defuns, laws, top_other, tenv))
        ),
        xal_topo_sort_tdecls(tdecls)
    )
}

/// PROOF-2: a function with `requires` carries a proof obligation at every call site, which only the
/// typed extraction generates (_h_req).  An untyped function (extracted to the AVal model) that calls
/// or references such a function would silently skip the obligation, so fail closed (same rule as
/// alien-verify: "cannot call typed/contracted function ... from untyped function").
/// Lists functions whose preconditions or proof-carrying signatures require a checked caller.
pub fn xal_collect_req_names(defuns: Val, tenv: Val, acc: Val) -> Val {
    if defuns.is_none() {
        acc
    } else if ((!((al_at(head(defuns), 6)).is_none())) ||
        al_truthy(&(xal_t14_signature_proof_p(head(defuns), tenv)))) {
        xal_collect_req_names(tail(defuns), tenv, map_put(acc, al_at(head(defuns), 0), true))
    } else {
        xal_collect_req_names(tail(defuns), tenv, acc)
    }
}

/// Scans an untyped function body for any call or reference to a precondition-bearing function.
pub fn xal_find_req_mention(stk: Val, reqs: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        if e.is_none() {
            xal_find_req_mention(tail(stk), reqs)
        } else if symbolp(e) {
            if reqs.contains_key(e) {
                e
            } else {
                xal_find_req_mention(tail(stk), reqs)
            }
        } else if pairp(e) {
            xal_find_req_mention(cons(head(e), cons(tail(e), tail(stk))), reqs)
        } else if vecp(e) {
            xal_find_req_mention(tail(stk), reqs)
        } else {
            xal_find_req_mention(tail(stk), reqs)
        }
    }
}

/// Enforces PROOF-2 by rejecting untyped functions that call or mention functions with unchecked `requires` contracts.
pub fn xal_check_untyped_req_calls(defuns: Val, tsigs: Val, reqs: Val) -> Val {
    if defuns.is_none() {
        cons(true, None)
    } else if tsigs.contains_key(al_at(head(defuns), 0)) {
        xal_check_untyped_req_calls(tail(defuns), tsigs, reqs)
    } else {
        let hit = xal_find_req_mention(al_at(head(defuns), 2), reqs);
        if hit.is_none() {
            xal_check_untyped_req_calls(tail(defuns), tsigs, reqs)
        } else {
            cons(
                None,
                concat("Lean verify error: untyped function '", (al_at(head(defuns), 0)).to_string(), "' calls or references '", hit.to_string(), "' which has requires or a proof-carrying signature; add type annotations to the caller so the precondition is checked")
            )
        }
    }
}

/// Reject precondition-bearing references in laws: their AVal backend has no call-site proof arguments.
// local
fn xal_check_law_req_calls(laws: Vec<Val>, reqs: HashMap<Symbol, bool>) -> (bool, Val) {
    if laws.is_none() {
        cons(true, None)
    } else {
        let law = head(laws);
        let hit = xal_find_req_mention(vec![nth(3, law), nth(4, law)], reqs);
        if hit.is_none() {
            xal_check_law_req_calls(tail(laws), reqs)
        } else {
            cons(
                None,
                concat("Lean verify error: law '", (nth(1, law)).to_string(), "' calls or references '", hit.to_string(), "' which has requires; use a typed ensures instead")
            )
        }
    }
}

/// Returns the theorem name declared on the line starting at i (`theorem n` or `@[attr] theorem n`), or nil.
// local
fn xal_line_theorem_name(s: String, i: i64, eol: i64) -> Val {
    let at_p = string_eq_at(s, i, "@[");
    let k = (if al_truthy(&(string_eq_at(s, i, "theorem "))) { al_wrap((i + 8)) } else { (if al_truthy(&(at_p)) { {
        let j = string_find(s, "] theorem ", i);
        if ((j >= 0) && (j < eol)) {
            al_wrap((j + 10))
        } else {
            -1
        }
    } } else { -1 }) });
    if (k < 0) {
        None
    } else {
        let e = string_find(s, " ", k);
        if ((e < 0) || (e > eol) || (e == k)) {
            None
        } else {
            (&s[k..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }
}

/// Renders one `#print axioms` line per name, in reverse list order onto acc.
// local
fn xal_axiom_audit_lines(names: Vec<String>, acc: Vec<String>) -> Vec<String> {
    if names.is_none() {
        acc
    } else {
        xal_axiom_audit_lines(tail(names), cons(concat("#print axioms ", head(names), "\n"), acc))
    }
}

/// Collects, in reverse order, the public theorem names declared at line starts of s from byte i on.
// local
fn xal_collect_theorem_names(s: String, i: i64, acc: Vec<String>) -> Vec<String> {
    if (i >= s.len()) {
        acc
    } else {
        let nl = bytes_find_byte(s, i, 10);
        let eol = (if (nl < 0) { s.len() } else { nl });
        let nm = xal_line_theorem_name(s, i, eol);
        let acc2 = (if nm.is_none() { acc } else { cons(nm, acc) });
        if (nl < 0) {
            acc2
        } else {
            xal_collect_theorem_names(s, al_wrap((nl + 1)), acc2)
        }
    }
}

/// Renders a `#print axioms` line for each inlined prelude theorem when the body already audits its own theorems,
/// so a file that carries any audit command audits every public theorem it declares (full-coverage proof gate).
// local
fn xal_prelude_axiom_audits(s_pre: String, body: String, use_pre: Val) -> String {
    if (al_truthy(&(use_pre)) || (!(al_truthy(&(xal_str_contains_p(body, "\n#print axioms ")))))) {
        ""
    } else {
        let rnames = xal_collect_theorem_names(s_pre, 0, None);
        if rnames.is_none() {
            ""
        } else {
            concat("-- Axiom audits of the inlined prelude theorems\n", string_join(xal_axiom_audit_lines(rnames, None), ""), "\n")
        }
    }
}

/// Runs call-graph/SCC/fuel analysis and emits the Lean 4 namespace with either inline prelude or AlienPrelude .olean import;
/// `rec-preds` is the Lean text of the Wave-T15 record shape predicates, emitted after the type declarations.
pub fn xal_translate_emit_opts(mod_name: Val, defuns: Val, tdecls_ord: Val, laws: Val, def_map: Val, tenv: Val, use_pre: Val, rec_preds: Val) -> Val {
    let cg = xal_build_callgraph_loop(defuns, def_map, HashMap::new());
    let cyc = xal_find_cycles(defuns, cg);
    let (nf, mut_) = xal_fuel_closures(cg, cyc);
    let (nonf, mutf, wrapf) = xal_split_defuns_loop(defuns, nf, mut_, None, None, None);
    let nonf_ord = xal_topo_sort(nonf, cg);
    let wrapf_ord = xal_topo_sort(wrapf, cg);
    let cg_noself = xal_build_noself_cg_loop(mutf, cg, HashMap::new());
    let mutf_ord = xal_topo_sort(mutf, cg_noself);
    let s_pre = (if al_eq(use_pre, sym("open")) { xal_emit_prelude_open(mod_name) } else { (if al_truthy(&(use_pre)) { xal_emit_prelude_import(mod_name) } else { xal_emit_prelude(mod_name) }) });
    let s_types = xal_emit_type_decls_loop(tdecls_ord, xal_tenv_smap(tenv), xal_tenv_dmap(tenv), None);
    let nonf_res = xal_emit_nonfuel_defuns_loop(nonf_ord, nf, HashMap::new(), tenv, cg, None);
    if (al_at(nonf_res, 0)).is_none() {
        vec![None, al_at(nonf_res, 1), 0, 0]
    } else {
        let s_nonf = al_at(nonf_res, 1);
        let tsigs1 = al_at(nonf_res, 2);
        let s_mut = (if mutf.is_none() { "" } else { (if tail(mutf).is_none() { xal_emit_mutual_defun(head(mutf), nf, tenv) } else { concat("mutual\n", xal_emit_defuns_loop(mutf, 2, nf, tenv, None), "end\n\n") }) });
        let s_wrap = xal_emit_defuns_loop(wrapf_ord, 3, nf, tenv, None);
        let mut_t_res = xal_emit_rec_typed_loop(mutf_ord, cyc, cg, nf, tsigs1, tenv, None);
        if (al_at(mut_t_res, 0)).is_none() {
            vec![None, al_at(mut_t_res, 1), 0, 0]
        } else {
            let wrap_t_res = xal_emit_rec_typed_loop(wrapf_ord, cyc, cg, nf, al_at(mut_t_res, 2), tenv, None);
            if (al_at(wrap_t_res, 0)).is_none() {
                vec![None, al_at(wrap_t_res, 1), 0, 0]
            } else {
                let reqs = xal_collect_req_names(defuns, tenv, HashMap::new());
                let rq = xal_let_ok(
                    (_c(xal_t14_check_untyped_ctors(defuns, al_at(wrap_t_res, 2), tenv)))(),
                    if (reqs.len() == 0) {
                        cons(true, None)
                    } else {
                        xal_let_ok(
                            (_r(xal_check_law_req_calls(laws, reqs)))(),
                            xal_check_untyped_req_calls(defuns, al_at(wrap_t_res, 2), reqs)
                        )
                    }
                );
                if head(rq).is_none() {
                    vec![None, tail(rq), 0, 0]
                } else {
                    let s_rec_t = concat(al_at(mut_t_res, 1), al_at(wrap_t_res, 1));
                    let s_laws = xal_emit_laws_loop(laws, nf, def_map, cg, tenv, None);
                    let body = bytes_concat(vec![s_types, rec_preds, s_nonf, s_mut, s_wrap, s_rec_t, s_laws]);
                    let out = bytes_concat(vec![s_pre, body, xal_prelude_axiom_audits(s_pre, body, use_pre), "end ", mod_name, "\n"]);
                    let dcnt = xal_proper_list_len(defuns);
                    let lcnt = xal_count_lines(out);
                    vec![true, out, dcnt, lcnt]
                }
            }
        }
    }
}

/// Runs call-graph/SCC/fuel analysis and emits the standalone Lean 4 namespace with inline prelude.
pub fn xal_translate_emit(mod_name: Val, defuns: Val, tdecls_ord: Val, laws: Val, def_map: Val, tenv: Val) -> Val {
    xal_translate_emit_opts(mod_name, defuns, tdecls_ord, laws, def_map, tenv, None, "")
}

/// Test for a possible normalizer target before rebuilding ordinary programs. Dotted and quoted data can
/// trigger the slow path, but no match/recv-match head that the rewriter could visit is missed.
// local
fn xal_mnorm_needed_p(e: Val, pending: Vec<Val>) -> bool {
    if pairp(e) {
        let hd = head(e);
        if al_eq(hd, sym("match")) {
            true
        } else {
            if al_eq(hd, sym("recv-match")) {
                true
            } else {
                if pairp(hd) {
                    xal_mnorm_needed_p(hd, cons(tail(e), pending))
                } else {
                    xal_mnorm_needed_p(tail(e), pending)
                }
            }
        }
    } else if pending.is_none() {
        None
    } else {
        xal_mnorm_needed_p(head(pending), tail(pending))
    }
}

/// Name of a top-level definition form (generic `(name a !e)` headers included), or nil for any other form.
// local
fn xal_roots_def_name(f: Val) -> Val {
    if (pairp(f) &&
        pairp(tail(f)) &&
        (al_eq(head(f), sym("def")) ||
            al_eq(head(f), sym("def-")) ||
            al_eq(head(f), sym("defun")) ||
            al_eq(head(f), sym("defun-local")))) {
        let h = head(tail(f));
        if symbolp(h) {
            h
        } else if (pairp(h) && symbolp(head(h))) {
            head(h)
        } else {
            None
        }
    } else {
        None
    }
}

/// Indexes the definitions of a flattened program by name.
// local
fn xal_roots_def_map(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let nm = xal_roots_def_name(head(forms));
        xal_roots_def_map(tail(forms), (if nm.is_none() { acc } else { map_put(acc, nm, head(forms)) }))
    }
}

/// Definition names matching one requested root: the exact name, or a module-qualified `m/name` for `name`.
// local
fn xal_roots_matches(root: Val, keys: Val, acc: Val) -> Val {
    if keys.is_none() {
        acc
    } else {
        let k = head(keys).to_string();
        let hit = (
            (k == root) ||
            (
                (k.len() > root.len()) &&
                ((&k[al_wrap((k.len() - al_wrap((root.len() + 1))))..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == concat("/", root))
            )
        );
        xal_roots_matches(root, tail(keys), (if al_truthy(&(hit)) { cons(head(keys), acc) } else { acc }))
    }
}

/// Resolves every root to exactly one definition, failing closed on a missing or ambiguous name.
// local
fn xal_roots_resolve_all(roots: Val, keys: Val, acc: Val) -> Val {
    if roots.is_none() {
        cons(true, reverse(acc))
    } else {
        let ms = xal_roots_matches(head(roots), keys, None);
        if ms.is_none() {
            cons(None, concat("--roots: no definition named ", head(roots)))
        } else if (!tail(ms).is_none()) {
            cons(None, concat("--roots: ambiguous definition name ", head(roots)))
        } else {
            xal_roots_resolve_all(tail(roots), keys, cons(head(ms), acc))
        }
    }
}

/// Marks every definition reachable from the worklist: any symbol occurring in a kept body that names a definition
/// is kept (a conservative over-approximation of the call graph, so no callee is ever dropped).
// local
fn xal_roots_close(stk: Val, defs: Val, keep: Val) -> Val {
    if stk.is_none() {
        keep
    } else {
        let x = head(stk);
        let rest = tail(stk);
        if pairp(x) {
            xal_roots_close(cons(head(x), cons(tail(x), rest)), defs, keep)
        } else if vecp(x) {
            xal_roots_close(xal_rev_append(reverse(xal_vec_to_list(x)), rest), defs, keep)
        } else if (symbolp(x) && (!x.is_none()) && defs.contains_key(x) && (!keep.contains_key(x))) {
            xal_roots_close(cons(defs.get(x), rest), defs, map_put(keep, x, true))
        } else {
            xal_roots_close(rest, defs, keep)
        }
    }
}

/// Keeps every non-definition form and exactly the definitions reachable from the roots, in source order.
// local
fn xal_roots_filter(forms: Val, keep: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let nm = xal_roots_def_name(head(forms));
        xal_roots_filter(tail(forms), keep, (if (nm.is_none() || keep.contains_key(nm)) { cons(head(forms), acc) } else { acc }))
    }
}

/// `--roots` slicing: prunes a flattened program to the call-graph closure of the named roots, failing closed on an
/// unknown root and re-running the non-UTF-8 literal check over what is kept (only pruned code may hold such bytes).
pub fn xal_roots_prune(forms: Val, roots: Val) -> Val {
    let defs = xal_roots_def_map(forms, HashMap::new());
    xal_let_ok(
        (resolved(xal_roots_resolve_all(roots, map_keys(defs), None)))(),
        {
            let keep = xal_roots_close(xal_list_map(
                (|k| {
                    defs.get(k)
                }),
                resolved
            ), defs, xal_roots_mark(resolved, HashMap::new()));
            let kept = xal_roots_filter(forms, keep, None);
            if al_truthy(&(xal_has_non_utf8_p(vec![kept]))) {
                cons(None, xal_non_utf8_msg())
            } else {
                cons(true, kept)
            }
        }
    )
}

/// Seeds the reachability set with the resolved roots themselves.
// local
fn xal_roots_mark(names: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        xal_roots_mark(tail(names), map_put(acc, head(names), true))
    }
}

/// End-to-end AST-to-Lean 4 pipeline with optional precompiled AlienPrelude import (for --self-test).
pub fn xal_translate_program_opts(forms0: Val, mod_name: Val, use_pre: Val) -> Val {
    xal_translate_program_roots(forms0, mod_name, use_pre, None)
}

/// Pipeline core: `roots` (a list of definition names, or nil for the whole program) slices the flattened program
/// before the purity audit, so only the named definitions and their callees must have a Lean model.
pub fn xal_translate_program_roots(forms0: Val, mod_name: Val, use_pre: Val, roots: Val) -> Val {
    xal_let_ok_or(
        xal_fail_mv4,
        (_internal((if al_truthy(&(xal_has_sym_loop(vec![forms0], sym("__xat_match_field")))) { cons(None, "Type error: reserved ADT field marker") } else { (if (!((xal_t15_find_sym(vec![forms0], "__xal_t18_")).is_none())) { cons(None, "Reserved extractor name is not allowed in source: __xal_t18_") } else { cons(true, None) }) })))(
            t21af(xal_t21a_desugar(forms0)),
            rf0(xal_t21_refine_desugar(t21af)),
            t18f(xal_t18a_desugar(xal_mv_box_forms(rf0))),
            nforms(
                if al_truthy(&(xal_mnorm_needed_p(t18f, None))) {
                    xal_mnorm_eval(t18f, None)
                } else {
                    cons(true, t18f)
                }
            ),
            _pc(xal_t9c_precheck_raw(nforms)),
            mforms(xal_expand_modules(nforms)),
            t21f(xal_t21_dyn_desugar(mforms, nforms, roots)),
            t18bf(xal_t18b_desugar(t21f, roots)),
            t15(xal_t15_desugar(t18bf)),
            tforms(xal_t9c_desugar(al_at(t15, 0))),
            forms1(xal_expand_thread_forms(tforms)),
            forms((if roots.is_none() { cons(true, forms1) } else { xal_roots_prune(forms1, roots) })),
            pinfo(xal_verify_purity_and_parse(forms))
        ),
        {
            let parsed = tail(pinfo);
            let (defuns, tdecls0, laws, def_map, tenv00, top_other) = xal_collect_parsed_loop(
            parsed,
            None,
            None,
            None,
            None,
            HashMap::new(),
            HashMap::new(),
            HashMap::new(),
            HashMap::new(),
            HashMap::new()
        );
            let (tdecls, tenv0) = xal_t21a_resolve_tenv(tdecls0, tenv00);
            let tenv = xal_tenv_with_rmap(tenv0, al_at(t15, 2));
            let vres = xal_translate_validate(tdecls, defuns, laws, top_other, tenv);
            if head(vres).is_none() {
                (None, tail(vres), 0, 0)
            } else {
                let t14 = xal_t14_check_unextracted(parsed, top_other, defuns, tenv, xal_t12_ctor_ref_names(forms));
                if head(t14).is_none() {
                    (None, tail(t14), 0, 0)
                } else {
                    let r = xal_translate_emit_opts(mod_name, defuns, tail(vres), laws, def_map, tenv, use_pre, al_at(t15, 1));
                    (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3))
                }
            }
        }
    )
}

/// End-to-end AST-to-Lean 4 pipeline: module expansion, `->>` desugaring, purity/soundness audits, and standalone emission.
pub fn xal_translate_program(forms0: Val, mod_name: Val) -> Val {
    xal_translate_program_opts(forms0, mod_name, None)
}

/// Lowercased head symbol of a list form; the empty string marks anything that is not a symbol-headed list.
// local
fn xal_t9c_head(f: Val) -> String {
    if (pairp(f) && symbolp(head(f)) && (!head(f).is_none())) {
        string_downcase(head(f).to_string())
    } else {
        ""
    }
}

/// Push vector elements onto a worklist so the reserved-namespace scan inspects vector literals too.
// local
fn xal_t9c_push_vec(v: Val, i: i64, stk: Vec<Val>) -> Vec<Val> {
    if (i < 0) {
        stk
    } else {
        xal_t9c_push_vec(v, al_wrap((i - 1)), cons(al_at(v, i), stk))
    }
}

/// First symbol anywhere in the worklist that invades the generated `__xat_` namespace, or nil when user code
/// leaves the reserved namespace alone.
// local
fn xal_t9c_reserved_hit(stk: Vec<Val>) -> Option<String> {
    if stk.is_none() {
        None
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        al_truthy(&(xal_str_contains_p(string_downcase(head(stk).to_string()), "__xat_")))) {
        head(stk).to_string()
    } else if pairp(head(stk)) {
        xal_t9c_reserved_hit(cons(caar(stk), cons(cdar(stk), tail(stk))))
    } else if vecp(head(stk)) {
        xal_t9c_reserved_hit(xal_t9c_push_vec(head(stk), al_wrap((head(stk).len() - 1)), tail(stk)))
    } else {
        xal_t9c_reserved_hit(tail(stk))
    }
}

/// Reports whether any `!`-sigil symbol occurs in a form, the gate that keeps trait methods and impl members pure.
// local
fn xal_t9c_has_bang(stk: Vec<Val>) -> bool {
    if stk.is_none() {
        None
    } else if al_truthy(&(xal_sym_bang_p(head(stk)))) {
        true
    } else if pairp(head(stk)) {
        xal_t9c_has_bang(cons(caar(stk), cons(cdar(stk), tail(stk))))
    } else {
        xal_t9c_has_bang(tail(stk))
    }
}

/// A 2+-element list anywhere in a def header tail is the `(tyvar Trait ...)` marker of a constrained generic.
// local
fn xal_t9c_has_constraint_p(xs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if (pairp(head(xs)) &&
        al_truthy(&(xal_proper_list_p(head(xs)))) &&
        (xal_proper_list_len(head(xs)) >= 2)) {
        true
    } else {
        xal_t9c_has_constraint_p(tail(xs))
    }
}

/// Classifies a form as one of the three T9C constructs, returning nil for every ordinary top-level form.
// local
fn xal_t9c_kind(f: Val) -> Val {
    let hn = xal_t9c_head(f);
    if (hn == "trait") {
        sym("trait")
    } else if (hn == "impl") {
        sym("impl")
    } else if (((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) &&
        pairp(tail(f)) &&
        pairp(head(tail(f))) &&
        al_truthy(&(xal_proper_list_p(head(tail(f))))) &&
        al_truthy(&(xal_t9c_has_constraint_p(tail(head(tail(f))))))) {
        sym("generic")
    } else {
        None
    }
}

/// Lets programs without any trait construct skip the whole pass unchanged.
// local
fn xal_t9c_any_p(forms: Val) -> bool {
    if (!pairp(forms)) {
        None
    } else if (!xal_t9c_kind(head(forms)).is_none()) {
        true
    } else {
        xal_t9c_any_p(tail(forms))
    }
}

/// Residual guard against an UNFLATTENED module form reaching the trait pass. Module-scoped `(trait ...)` and
/// `(impl ...)` are fully modelled: the module flattener runs first and hands this pass the qualified `m/Name`
/// declarations, so this check can only fire on a module body the flattener did not rewrite.
// local
fn xal_t9c_check_modules(forms: Val, inmod: bool) -> XalRespair {
    if (!pairp(forms)) {
        cons(true, None)
    } else {
        let f = head(forms);
        let k = xal_t9c_kind(f);
        if (al_truthy(&(inmod)) && (!k.is_none())) {
            cons(
                None,
                concat("Trait error: ", k.to_string(), " declarations inside a module are not yet modelled by Lean 4 extraction")
            )
        } else if ((xal_t9c_head(f) == "module") && al_truthy(&(xal_proper_list_p(f))) && pairp(tail(f))) {
            xal_let_ok(
                (_r(xal_t9c_check_modules(tail(tail(f)), true)))(),
                xal_t9c_check_modules(tail(forms), inmod)
            )
        } else {
            xal_t9c_check_modules(tail(forms), inmod)
        }
    }
}

/// Splits a list after `n` elements so a def's signature prefix can be kept verbatim.
// local
fn xal_t9c_split_at(xs: Val, n: i64, acc: Vec<Val>) -> (Val, Val) {
    if ((n <= 0) || (!pairp(xs))) {
        cons(reverse(acc), xs)
    } else {
        xal_t9c_split_at(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))
    }
}

/// Recognizes a def's effect annotation, either one `!tag` symbol or a parenthesized list of them.
// local
fn xal_t9c_eff_spec_p(x: Val) -> bool {
    al_or(
        xal_sym_bang_p(x),
        || if pairp(x) {
            if al_truthy(&(xal_proper_list_p(x))) {
                xal_list_all_p(
                    (|y| {
                        xal_sym_bang_p(y)
                    }),
                    x
                )
            } else {
                None
            }
        } else {
            None
        }
    )
}

/// Structural type comparison with ASCII case folding: an impl signature must equal the trait signature with
/// the trait type variable substituted.
// local
fn xal_t9c_type_eq_p(a: Val, b: Val) -> bool {
    if (symbolp(a) && symbolp(b)) {
        (string_downcase(a.to_string()) == string_downcase(b.to_string()))
    } else if (pairp(a) && pairp(b)) {
        if al_truthy(&(xal_t9c_type_eq_p(head(a), head(b)))) {
            xal_t9c_type_eq_p(tail(a), tail(b))
        } else {
            None
        }
    } else {
        (a == b)
    }
}

/// Compares two typed parameter lists position by position, ignoring the parameter names.
// local
fn xal_t9c_param_types_eq_p(a: Val, b: Val) -> bool {
    if ((!pairp(a)) && (!pairp(b))) {
        true
    } else if ((!pairp(a)) || (!pairp(b))) {
        None
    } else if (!(al_truthy(&(xal_t9c_type_eq_p(nth(1, head(a)), nth(1, head(b))))))) {
        None
    } else {
        xal_t9c_param_types_eq_p(tail(a), tail(b))
    }
}

/// Parallel symbol substitution over a form tree, used for type instantiation and positional contract renaming;
/// quoted data is never rewritten.
// local
fn xal_t9c_subst(e: Val, sub: HashMap<String, Val>) -> Val {
    if (symbolp(e) && (!e.is_none())) {
        let low = string_downcase(e.to_string());
        if sub.contains_key(low) {
            sub.get(low)
        } else {
            e
        }
    } else if (!pairp(e)) {
        e
    } else if (al_eq(head(e), sym("quote")) || al_eq(head(e), sym("quasiquote"))) {
        e
    } else {
        xal_t9c_subst_list(e, sub, None)
    }
}

/// Spine-iterative helper of the substituting tree walk, preserving any dotted tail.
// local
fn xal_t9c_subst_list(xs: Val, sub: HashMap<String, Val>, acc: Vec<Val>) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (!pairp(xs)) {
        xal_rev_append(acc, xs)
    } else {
        xal_t9c_subst_list(tail(xs), sub, cons(xal_t9c_subst(head(xs), sub), acc))
    }
}

/// Parses a typed parameter list into `(name type)` pairs, rejecting bare or malformed trait parameters.
// local
fn xal_t9c_parse_params(ps: Val, what: String, seen: HashMap<String, bool>, acc: Vec<Val>) -> XalRespair {
    if ps.is_none() {
        cons(true, reverse(acc))
    } else if (!pairp(ps)) {
        cons(None, concat("Trait error: malformed parameter list in ", what))
    } else {
        let p = head(ps);
        if (!(pairp(p) &&
            al_truthy(&(xal_proper_list_p(p))) &&
            (xal_proper_list_len(p) == 2) &&
            symbolp(head(p)) &&
            (!head(p).is_none()))) {
            cons(None, concat("Trait error: every parameter of ", what, " must be a typed (name type) pair"))
        } else {
            let low = string_downcase(head(p).to_string());
            if seen.contains_key(low) {
                cons(None, concat("Trait error: duplicate parameter ", low, " in ", what))
            } else if (low == "result") {
                cons(
                    None,
                    concat("Trait error: ", what, " may not name a parameter result (result names the return value in contracts)")
                )
            } else {
                xal_t9c_parse_params(tail(ps), what, map_put(seen, low, true), cons(p, acc))
            }
        }
    }
}

/// A trait method spec is bodyless: everything after the return type must be a `requires` or `ensures` contract.
// local
fn xal_t9c_only_contracts(xs: Val, what: String) -> XalRespair {
    if xs.is_none() {
        cons(true, true)
    } else if (!pairp(xs)) {
        cons(None, concat("Trait error: malformed contract list in ", what))
    } else if al_truthy(&({
        let hn = xal_t9c_head(head(xs));
        ((hn == "requires") || (hn == "ensures"))
    })) {
        xal_t9c_only_contracts(tail(xs), what)
    } else {
        cons(None, concat("Trait error: ", what, " must be bodyless with only requires/ensures contracts"))
    }
}

/// Splits a def tail into its leading contracts and the remaining body forms.
// local
fn xal_t9c_split_contracts(xs: Val, acc: Vec<Val>) -> (Val, Val) {
    if (pairp(xs) &&
        al_truthy(&({
            let hn = xal_t9c_head(head(xs));
            ((hn == "requires") || (hn == "ensures"))
        }))) {
        xal_t9c_split_contracts(tail(xs), cons(head(xs), acc))
    } else {
        cons(reverse(acc), xs)
    }
}

/// A punctuation-only head is an operator spelling, never a legal trait method or constrained generic name,
/// so the reserved-name test requires at least one ASCII letter.
// local
fn xal_t9c_has_letter_p(s: String, i: i64) -> bool {
    if (i >= s.len()) {
        None
    } else if ((al_at(s, i) >= 97) && (al_at(s, i) <= 122)) {
        true
    } else if ((al_at(s, i) >= 65) && (al_at(s, i) <= 90)) {
        true
    } else {
        xal_t9c_has_letter_p(s, al_wrap((i + 1)))
    }
}

/// A trait method or constrained generic name becomes a call head during resolution, so a name that shadows a
/// builtin, special form, declaration keyword, contract clause or type name would redirect unrelated calls
/// into an impl and model a program the compiler never produces; such names are refused.
/// Rejects a name that would capture an unrelated call: a builtin, special form, declaration keyword, type
/// name, punctuation-only or `__` name.  A module-qualified `m/cmp` produced by the flattener is exempt from
/// the builtin and type-name checks (qualification already prevents capture) but keeps the `__` and
/// has-a-letter rules.
// local
fn xal_t9c_reserved_name_p(nm: Val) -> bool {
    if (!(symbolp(nm) && (!nm.is_none()) && (!(al_eq(nm, true))))) {
        true
    } else {
        let low = string_downcase(nm.to_string());
        if al_truthy(&(xal_t9c_qual_name_p(low))) {
            xal_t9c_reserved_base_p(xal_t9c_base_name(low))
        } else {
            al_or(xal_t9c_reserved_base_p(low), || (xal_last_slash_loop(low, 0, -1) >= 0))
        }
    }
}

/// The reserved-name test on one unqualified name, applied to the BASE component of a flattened `m/cmp`
/// exactly as the compiler's own trait-method check does, so a module trait may not name a method `len`.
// local
fn xal_t9c_reserved_base_p(low: String) -> bool {
    let nm = string_to_symbol(low);
    al_or(
        xal_impure_op_p(nm),
        || al_or(
            xal_pure_builtin_p(nm),
            || al_or(
                xal_thread_bad_head_p(low),
                || al_or(
                    xal_known_type_sym_p(nm),
                    || al_or(
                        xal_reserved_type_name_p(nm),
                        || al_or(
                            xal_rest_sym_p(nm),
                            || if (low == "type") {
                                true
                            } else {
                                if (low == "trait") {
                                    true
                                } else {
                                    if (low == "impl") {
                                        true
                                    } else {
                                        if (low == "result") {
                                            true
                                        } else {
                                            if (low == "->") {
                                                true
                                            } else {
                                                if (low == "_") {
                                                    true
                                                } else {
                                                    if (low == "law") {
                                                        true
                                                    } else {
                                                        if (low == "bidi-law") {
                                                            true
                                                        } else {
                                                            if (low == "verify-theorem") {
                                                                true
                                                            } else {
                                                                if (low == "requires") {
                                                                    true
                                                                } else {
                                                                    if (low == "ensures") {
                                                                        true
                                                                    } else {
                                                                        if (low == "decreases") {
                                                                            true
                                                                        } else {
                                                                            if (low == "extern-c") {
                                                                                true
                                                                            } else {
                                                                                if (low == "export-c") {
                                                                                    true
                                                                                } else {
                                                                                    if (low == "recv-match") {
                                                                                        true
                                                                                    } else {
                                                                                        if (low == "when") {
                                                                                            true
                                                                                        } else {
                                                                                            if (low == "unless") {
                                                                                                true
                                                                                            } else {
                                                                                                if (low == "assert") {
                                                                                                    true
                                                                                                } else {
                                                                                                    if (low == "unquote") {
                                                                                                        true
                                                                                                    } else {
                                                                                                        if (low == "unquote-splicing") {
                                                                                                            true
                                                                                                        } else {
                                                                                                            if (low == "quasiquote") {
                                                                                                                true
                                                                                                            } else {
                                                                                                                al_or(xal_str_starts_with_p(low, "__"), || (!(al_truthy(&(xal_t9c_has_letter_p(low, 0))))))
                                                                                                            }
                                                                                                        }
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        )
                    )
                )
            )
        )
    )
}

/// Registers one struct field's generated accessor and `-with-` updater names.
// local
fn xal_t9c_put_field(sn: Val, fn_: Val, acc: HashMap<String, bool>) -> HashMap<String, bool> {
    map_put(map_put(acc, string_downcase((xal_struct_op_sym_get(sn, fn_)).to_string()), true), string_downcase((xal_struct_op_sym_set(sn, fn_)).to_string()), true)
}

/// Registers every symbol of an `export` list so a module export cannot be captured after an unqualified import.
// local
fn xal_t9c_put_syms(xs: Val, acc: HashMap<String, bool>) -> HashMap<String, bool> {
    if (!pairp(xs)) {
        acc
    } else if (symbolp(head(xs)) && (!head(xs).is_none()) && (!(al_eq(head(xs), true)))) {
        xal_t9c_put_syms(tail(xs), map_put(acc, string_downcase(head(xs).to_string()), true))
    } else {
        xal_t9c_put_syms(tail(xs), acc)
    }
}

/// Collects a struct's field operator names in both the flat and parenthesized field-list spellings; a field
/// entry this pass cannot read fails the program closed rather than leaving a capturable free name.
// local
fn xal_t9c_struct_ops(sn: Val, flds: Val, acc: HashMap<String, bool>) -> XalRespair {
    if flds.is_none() {
        cons(true, acc)
    } else if (!pairp(flds)) {
        cons(None, "Trait error: unreadable struct field list; a trait method could capture its operators")
    } else {
        let fd = head(flds);
        if (symbolp(fd) && (!fd.is_none()) && (!(al_eq(fd, true)))) {
            xal_t9c_struct_ops(sn, tail(flds), xal_t9c_put_field(sn, fd, acc))
        } else if (pairp(fd) && symbolp(head(fd)) && (!head(fd).is_none())) {
            xal_t9c_struct_ops(sn, tail(flds), xal_t9c_put_field(sn, head(fd), acc))
        } else if (pairp(fd) && pairp(head(fd))) {
            xal_let_ok((inner(xal_t9c_struct_ops(sn, fd, acc)))(), xal_t9c_struct_ops(sn, tail(flds), inner))
        } else {
            cons(None, "Trait error: unreadable struct field; a trait method could capture its operators")
        }
    }
}

/// Collects a `data` declaration's variant constructor names, bare nullary variants included, with each variant's
/// generated `<variant>-p` predicate (as the native verifier's `xan-t9c-sop-var` does); an unreadable variant fails the
/// program closed.
// local
fn xal_t9c_data_ops(vs: Val, acc: HashMap<String, bool>) -> XalRespair {
    if vs.is_none() {
        cons(true, acc)
    } else if (!pairp(vs)) {
        cons(
            None,
            "Trait error: unreadable data variant list; a trait method could capture its constructors"
        )
    } else {
        let v = head(vs);
        if (symbolp(v) && (!v.is_none()) && (!(al_eq(v, true)))) {
            let vlow = string_downcase(v.to_string());
            xal_t9c_data_ops(tail(vs), map_put(map_put(acc, vlow, true), concat(vlow, "-p"), true))
        } else if (pairp(v) && symbolp(head(v)) && (!head(v).is_none())) {
            let vlow = string_downcase(head(v).to_string());
            xal_let_ok(
                (a(xal_t9c_var_field_ops(vlow, tail(v), map_put(map_put(acc, vlow, true), concat(vlow, "-p"), true))))(),
                xal_t9c_data_ops(tail(vs), a)
            )
        } else {
            cons(None, "Trait error: unreadable data variant; a trait method could capture its constructors")
        }
    }
}

/// Registers the accessor names one data variant's fields generate, so no trait method can capture one.
// local
fn xal_t9c_var_field_ops(vlow: String, fs: Val, acc: HashMap<String, bool>) -> XalRespair {
    if fs.is_none() {
        cons(true, acc)
    } else if (!pairp(fs)) {
        cons(
            None,
            "Trait error: unreadable data variant field list; a trait method could capture its accessors"
        )
    } else if (pairp(head(fs)) && pairp(head(head(fs)))) {
        xal_let_ok(
            (inner(xal_t9c_var_field_ops(vlow, head(fs), acc)))(),
            xal_t9c_var_field_ops(vlow, tail(fs), inner)
        )
    } else if (pairp(head(fs)) && symbolp(head(head(fs))) && (!head(head(fs)).is_none())) {
        xal_t9c_var_field_ops(vlow, tail(fs), map_put(acc, concat(vlow, "-", string_downcase(head(head(fs)).to_string())), true))
    } else if (symbolp(head(fs)) && (!head(fs).is_none()) && (!(al_eq(head(fs), true)))) {
        xal_t9c_var_field_ops(vlow, tail(fs), map_put(acc, concat(vlow, "-", string_downcase(head(fs).to_string())), true))
    } else {
        cons(None, "Trait error: unreadable data variant field; a trait method could capture its accessors")
    }
}

/// Collects every call head a program's declarations introduce, generated struct and data operators, FFI
/// bindings, export lists and module bodies included (an unqualified import lands those at top level), so no
/// trait method or constrained generic can capture one of them.
// local
fn xal_t9c_decl_names(forms: Val, acc: HashMap<String, bool>) -> XalRespair {
    if (!pairp(forms)) {
        cons(true, acc)
    } else {
        let f = head(forms);
        let hn = xal_t9c_head(f);
        let hdr = (if (pairp(f) && pairp(tail(f))) { head(tail(f)) } else { None });
        let nm = (if (symbolp(hdr) && (!hdr.is_none()) && (!(al_eq(hdr, true)))) { hdr } else { (if (pairp(hdr) && symbolp(head(hdr)) && (!head(hdr).is_none())) { head(hdr) } else { None }) });
        let acc1 = (if nm.is_none() { acc } else { map_put(acc, string_downcase(nm.to_string()), true) });
        if ((hn == "struct") || (hn == "defstruct")) {
            if nm.is_none() {
                cons(None, "Trait error: unreadable struct declaration; a trait method could capture its operators")
            } else {
                xal_let_ok(
                    (a(xal_t9c_struct_ops(nm, tail(tail(f)), map_put(map_put(acc1, string_downcase(xal_struct_op_sym_make(nm).to_string()), true), string_downcase(xal_struct_op_sym_pred(nm).to_string()), true))))(),
                    xal_t9c_decl_names(tail(forms), a)
                )
            }
        } else if (hn == "data") {
            if nm.is_none() {
                cons(
                    None,
                    "Trait error: unreadable data declaration; a trait method could capture its constructors"
                )
            } else {
                xal_let_ok(
                    (a(xal_t9c_data_ops(tail(tail(f)), map_put(acc1, string_downcase(xal_struct_op_sym_pred(nm).to_string()), true))))(),
                    xal_t9c_decl_names(tail(forms), a)
                )
            }
        } else if (hn == "module") {
            xal_let_ok((a(xal_t9c_decl_names(tail(tail(f)), acc1)))(), xal_t9c_decl_names(tail(forms), a))
        } else if (hn == "export") {
            xal_t9c_decl_names(tail(forms), xal_t9c_put_syms(tail(f), acc))
        } else if ((hn == "type") || (hn == "extern-c") || (hn == "export-c") || (hn == "defvar")) {
            xal_t9c_decl_names(tail(forms), acc1)
        } else if (((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) &&
            xal_t9c_kind(f).is_none()) {
            xal_t9c_decl_names(tail(forms), acc1)
        } else {
            xal_t9c_decl_names(tail(forms), acc)
        }
    }
}

/// True when at least one typed parameter of a trait method carries the trait's type variable.
// local
fn xal_t9c_params_have_tv_p(ps: Val, tvlow: String) -> bool {
    if (!pairp(ps)) {
        None
    } else if al_truthy(&({
        let ty = nth(1, head(ps));
        (symbolp(ty) && ((!ty.is_none()) && (string_downcase(ty.to_string()) == tvlow)))
    })) {
        true
    } else {
        xal_t9c_params_have_tv_p(tail(ps), tvlow)
    }
}

/// True when a lowercased name is a module-qualified `mod/base` produced by the flattener: exactly one `/`,
/// with a non-empty module prefix and a non-empty base component.
// local
fn xal_t9c_qual_name_p(low: String) -> bool {
    let sl = xal_last_slash_loop(low, 0, -1);
    ((sl > 0) && ((al_wrap((sl + 1)) < low.len()) && (sl == xal_t9c_first_slash(low, 0))))
}

/// Index of the first `/` byte of a name, or -1 when it has none.
// local
fn xal_t9c_first_slash(s: String, i: i64) -> i64 {
    if (i >= s.len()) {
        -1
    } else if (al_at(s, i) == 47) {
        i
    } else {
        xal_t9c_first_slash(s, al_wrap((i + 1)))
    }
}

/// The unqualified base component of a flattened `mod/name`, the spelling the compiler's naming contract
/// uses for the METHOD component of an `__xat_impl_...` helper.
// local
fn xal_t9c_base_name(low: String) -> String {
    let sl = xal_last_slash_loop(low, 0, -1);
    if (sl < 0) {
        low
    } else {
        (&low[al_wrap((sl + 1))..low.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Tests whether a symbol carries a `/`, the marker of a module-qualified name.
// local
fn xal_t9c_slash_sym_p(s: Val) -> bool {
    (
        symbolp(s) &&
        (
            (!s.is_none()) &&
            ((!(al_eq(s, true))) && (xal_last_slash_loop(string_downcase(s.to_string()), 0, -1) >= 0))
        )
    )
}

/// Rejects a hand-written `/` in a trait or trait-method declaration name before module flattening: only the
/// flattener may introduce the qualified `m/ord` spelling, so `(trait (Ord/x a) ...)` stays rejected.
// local
fn xal_t9c_precheck_trait_body(xs: Val) -> XalRespair {
    if (!pairp(xs)) {
        cons(true, None)
    } else if al_truthy(&(xal_mod_super_kw_p(head(xs)))) {
        if pairp(tail(xs)) {
            xal_t9c_precheck_trait_body(tail(tail(xs)))
        } else {
            cons(true, None)
        }
    } else if (pairp(head(xs)) &&
        al_truthy(&(xal_proper_list_p(head(xs)))) &&
        pairp(tail(head(xs))) &&
        symbolp(head(head(xs))) &&
        (!head(head(xs)).is_none())) {
        let m = head(xs);
        let h = string_downcase(head(m).to_string());
        let nm = (if ((h == "def") || (h == "defun")) { (if pairp(head(tail(m))) { head(head(tail(m))) } else { head(tail(m)) }) } else { (if (h == ":type") { head(tail(m)) } else { head(m) }) });
        if al_truthy(&(xal_t9c_slash_sym_p(nm))) {
            cons(None, concat("Trait error: invalid trait method name ", nm.to_string()))
        } else {
            xal_t9c_precheck_trait_body(tail(xs))
        }
    } else {
        xal_t9c_precheck_trait_body(tail(xs))
    }
}

/// Pre-flattening scan of one form (recursing into module bodies) for hand-written qualified trait names.
// local
fn xal_t9c_precheck_form(f: Val) -> XalRespair {
    let hn = xal_t9c_head(f);
    if (hn == "module") {
        if al_truthy(&(xal_proper_list_p(f))) {
            xal_t9c_precheck_list(tail(tail(f)))
        } else {
            cons(true, None)
        }
    } else if (hn == "trait") {
        let hdr = (if (al_truthy(&(xal_proper_list_p(f))) && pairp(tail(f))) { head(tail(f)) } else { None });
        if al_truthy(&(xal_t9c_slash_sym_p((if pairp(hdr) { head(hdr) } else { hdr })))) {
            cons(
                None,
                concat("Trait error: invalid trait name ", (if pairp(hdr) { head(hdr) } else { hdr }).to_string())
            )
        } else if al_truthy(&(xal_proper_list_p(f))) {
            xal_t9c_precheck_trait_body(tail(tail(f)))
        } else {
            cons(true, None)
        }
    } else {
        cons(true, None)
    }
}

/// Threads the pre-flattening trait-name scan across a list of forms.
// local
fn xal_t9c_precheck_list(forms: Val) -> XalRespair {
    if (!pairp(forms)) {
        cons(true, None)
    } else {
        xal_let_ok(r(xal_t9c_precheck_form(head(forms)))(), xal_t9c_precheck_list(tail(forms)))
    }
}

/// Wave-T11 entry point: refuses hand-written module-qualified trait and trait-method declaration names
/// before `xal-expand-modules` introduces the flattener's own `m/ord` and `m/cmp` spellings.
pub fn xal_t9c_precheck_raw(forms: Val) -> XalRespair {
    xal_t9c_precheck_list(forms)
}

/// Validates one bodyless trait method spec and records its name, parameters, return type, contracts and an
/// empty default body.
// local
fn xal_t9c_parse_method(m: Val, tname: Symbol, tvlow: String, decls: HashMap<String, bool>) -> XalRespair {
    if (!(pairp(m) && al_truthy(&(xal_proper_list_p(m))) && (xal_proper_list_len(m) >= 4))) {
        cons(None, concat("Trait error: malformed method spec in trait ", tname.to_string()))
    } else if (!(symbolp(head(m)) && (!head(m).is_none()) && (!(al_eq(head(m), true))))) {
        cons(None, concat("Trait error: a method name in trait ", tname.to_string(), " must be a symbol"))
    } else if al_truthy(&(xal_t9c_reserved_name_p(head(m)))) {
        cons(
            None,
            concat("Trait error: reserved name: method ", head(m).to_string(), " of trait ", tname.to_string(), " shadows a builtin, special form, declaration keyword or type name")
        )
    } else if decls.contains_key(string_downcase(head(m).to_string())) {
        cons(
            None,
            concat("Trait error: reserved name: method ", head(m).to_string(), " of trait ", tname.to_string(), " collides with a declaration or generated operator of this program")
        )
    } else if (!(al_eq(nth(2, m), sym("->")))) {
        cons(
            None,
            concat("Trait error: method ", head(m).to_string(), " of trait ", tname.to_string(), " needs an explicit -> return type")
        )
    } else if al_truthy(&(xal_t9c_has_bang(m))) {
        cons(
            None,
            concat("Trait error: method ", head(m).to_string(), " of trait ", tname.to_string(), " may not carry an effect tag")
        )
    } else {
        let what = concat("method ", head(m).to_string(), " of trait ", tname.to_string());
        let cs = tail(tail(tail(tail(m))));
        xal_let_ok(
            (ps(xal_t9c_parse_params(head(tail(m)), what, HashMap::new(), None)))(_c(xal_t9c_only_contracts(cs, what))),
            if (!(al_truthy(&(xal_t9c_params_have_tv_p(ps, tvlow))))) {
                cons(None, concat("Trait error: ", what, " has no receiver parameter of type ", tvlow))
            } else {
                cons(true, vec![head(m), ps, nth(3, m), cs, None])
            }
        )
    }
}

/// Validates a trait DEFAULT method `(def m ((x a) ...) -> R contracts... body...)`: an impl that omits the
/// method inherits this body, instantiated and verified at the impl's concrete type.
// local
fn xal_t9c_parse_default_method(d: Val, tname: Symbol, tvlow: String, decls: HashMap<String, bool>) -> XalRespair {
    if (!(pairp(d) && al_truthy(&(xal_proper_list_p(d))) && (xal_proper_list_len(d) >= 5))) {
        cons(None, concat("Trait error: malformed default method in trait ", tname.to_string()))
    } else if (!(symbolp(head(tail(d))) && (!head(tail(d)).is_none()) && (!(al_eq(head(tail(d)), true))))) {
        cons(
            None,
            concat("Trait error: a default method of trait ", tname.to_string(), " needs a plain symbol name (no type parameters)")
        )
    } else if al_truthy(&(xal_t9c_has_bang(d))) {
        cons(
            None,
            concat("Trait error: default method ", head(tail(d)).to_string(), " of trait ", tname.to_string(), " may not carry an effect tag")
        )
    } else {
        let nm = head(tail(d));
        let rest = tail(tail(tail(tail(tail(d)))));
        let sp = xal_t9c_split_contracts(rest, None);
        let cs = head(sp);
        let body = tail(sp);
        let hdr = cons(nm, cons(nth(2, d), cons(sym("->"), cons(nth(4, d), cs))));
        if (!(al_eq(nth(3, d), sym("->")))) {
            cons(
                None,
                concat("Trait error: default method ", nm.to_string(), " of trait ", tname.to_string(), " needs an explicit -> return type")
            )
        } else if body.is_none() {
            cons(
                None,
                concat("Trait error: default method ", nm.to_string(), " of trait ", tname.to_string(), " has no body")
            )
        } else {
            xal_let_ok(
                (mr(xal_t9c_parse_method(hdr, tname, tvlow, decls)))(),
                cons(true, vec![al_at(mr, 0), al_at(mr, 1), al_at(mr, 2), al_at(mr, 3), body])
            )
        }
    }
}

/// Collects a trait's method specs and default methods, enforcing name uniqueness inside the trait and across
/// every declared trait.
// local
fn xal_t9c_parse_methods(ms: Val, tname: Symbol, tvlow: String, owners: HashMap<String, String>, decls: HashMap<String, bool>, acc: Vec<Val>) -> XalRespair {
    if ms.is_none() {
        cons(true, cons(reverse(acc), owners))
    } else if (!pairp(ms)) {
        cons(None, concat("Trait error: malformed method list in trait ", tname.to_string()))
    } else {
        xal_let_ok(
            (mr(
                if al_truthy(&(xal_t9c_dflt_method_p(head(ms)))) {
                    xal_t9c_parse_default_method(head(ms), tname, tvlow, decls)
                } else {
                    xal_t9c_parse_method(head(ms), tname, tvlow, decls)
                }
            ))(),
            {
                let low = string_downcase((al_at(mr, 0)).to_string());
                if owners.contains_key(low) {
                    cons(None, concat("Trait error: duplicate trait method name ", low))
                } else {
                    xal_t9c_parse_methods(tail(ms), tname, tvlow, map_put(owners, low, string_downcase(tname.to_string())), decls, cons(mr, acc))
                }
            }
        )
    }
}

/// Recognizes a trait body element written as a full `(def ...)`, which declares a DEFAULT method.
// local
fn xal_t9c_dflt_method_p(m: Val) -> bool {
    let h = xal_t9c_head(m);
    ((h == "def") || (h == "defun"))
}

/// Splits an optional leading `:super <supertraits>` option off a trait body, returning the lowercased
/// supertrait names and the remaining method list.
// local
fn xal_t9c_split_super(xs: Val, tname: Symbol, tvlow: String) -> XalRespair {
    if (!(pairp(xs) && al_truthy(&(xal_mod_super_kw_p(head(xs)))))) {
        cons(true, cons(None, xs))
    } else if (!pairp(tail(xs))) {
        cons(None, concat("Trait error: :super of trait ", tname.to_string(), " needs a supertrait list"))
    } else {
        xal_let_ok(
            (_a(xal_t9c_super_args_ok_p(head(tail(xs)), tname, tvlow)))(ss(xal_t9c_super_names(head(tail(xs)), tname, None))),
            cons(true, cons(ss, tail(tail(xs))))
        )
    }
}

/// A supertrait must be applied to the trait's OWN type variable: `:super (Eq a)` on `(trait (Ord a) ...)`,
/// never `(Eq i64)` or `(Eq b)`, which would name an unrelated instance.
// local
fn xal_t9c_super_args_ok_p(ss: Val, tname: Symbol, tvlow: String) -> XalRespair {
    if (!pairp(ss)) {
        cons(true, None)
    } else if (symbolp(head(ss)) && (!head(ss).is_none()) && (!(al_eq(head(ss), true)))) {
        if ((xal_proper_list_len(ss) == 2) &&
            symbolp(nth(1, ss)) &&
            (string_downcase((nth(1, ss)).to_string()) == tvlow)) {
            cons(true, None)
        } else {
            cons(
                None,
                concat("Trait error: supertrait ", format_sexp(ss), " of trait ", tname.to_string(), " must be applied to the trait type parameter ", tvlow)
            )
        }
    } else {
        xal_t9c_super_args_list_ok_p(ss, tname, tvlow)
    }
}

/// Checks every element of a `:super ((Eq a) (Show a))` list.
// local
fn xal_t9c_super_args_list_ok_p(ss: Val, tname: Symbol, tvlow: String) -> XalRespair {
    if (!pairp(ss)) {
        cons(true, None)
    } else {
        xal_let_ok(
            (_r(xal_t9c_super_args_ok_p(head(ss), tname, tvlow)))(),
            xal_t9c_super_args_list_ok_p(tail(ss), tname, tvlow)
        )
    }
}

/// Reads one `:super` argument, accepting a single `(Eq a)` application or a list of them, and returning the
/// lowercased supertrait names.
// local
fn xal_t9c_super_names(ss: Val, tname: Symbol, acc: Vec<String>) -> XalRespair {
    if (pairp(ss) &&
        al_truthy(&(xal_proper_list_p(ss))) &&
        symbolp(head(ss)) &&
        (!head(ss).is_none()) &&
        (!(al_eq(head(ss), true)))) {
        cons(true, vec![string_downcase(head(ss).to_string())])
    } else if ss.is_none() {
        cons(None, concat("Trait error: empty :super list on trait ", tname.to_string()))
    } else if pairp(ss) {
        xal_t9c_super_names_loop(ss, tname, None)
    } else if (symbolp(ss) && (!ss.is_none())) {
        cons(true, vec![string_downcase(ss.to_string())])
    } else {
        cons(None, concat("Trait error: malformed :super list on trait ", tname.to_string()))
    }
}

/// Reads every element of a `:super ((Eq a) (Show a))` list.
// local
fn xal_t9c_super_names_loop(ss: Val, tname: Symbol, acc: Vec<String>) -> XalRespair {
    if ss.is_none() {
        cons(true, reverse(acc))
    } else if (!pairp(ss)) {
        cons(None, concat("Trait error: malformed :super list on trait ", tname.to_string()))
    } else {
        let s = head(ss);
        if (pairp(s) && al_truthy(&(xal_proper_list_p(s))) && symbolp(head(s)) && (!head(s).is_none())) {
            xal_t9c_super_names_loop(tail(ss), tname, cons(string_downcase(head(s).to_string()), acc))
        } else if (symbolp(s) && (!s.is_none()) && (!(al_eq(s, true)))) {
            xal_t9c_super_names_loop(tail(ss), tname, cons(string_downcase(s.to_string()), acc))
        } else {
            cons(None, concat("Trait error: malformed supertrait in :super of trait ", tname.to_string()))
        }
    }
}

/// Validates a `(trait (Name tyvar) [:super ...] spec ...)` declaration and returns its record with the updated owner map.
// local
fn xal_t9c_parse_trait(f: Val, owners: HashMap<String, String>, decls: HashMap<String, bool>) -> XalRespair {
    let hdr = (if (al_truthy(&(xal_proper_list_p(f))) && pairp(tail(f))) { head(tail(f)) } else { None });
    if (!(al_truthy(&(xal_proper_list_p(f))) && (xal_proper_list_len(f) >= 3))) {
        cons(None, "Trait error: a trait needs a (TraitName tyvar) header and at least one method spec")
    } else if (!(pairp(hdr) &&
        al_truthy(&(xal_proper_list_p(hdr))) &&
        (xal_proper_list_len(hdr) == 2) &&
        symbolp(head(hdr)) &&
        (!head(hdr).is_none()) &&
        (!(al_eq(head(hdr), true))))) {
        cons(None, "Trait error: malformed trait header, expected (TraitName tyvar)")
    } else if (al_truthy(&(xal_decl_reserved_type_name_p(head(hdr)))) ||
        (al_truthy(&(xal_known_type_sym_p(head(hdr)))) && (!al_truthy(&(xal_num_type_p(head(hdr)))))) ||
        al_truthy(&({
            let low = string_downcase(head(hdr).to_string());
            ((xal_last_slash_loop(low, 0, -1) >= 0) && (!al_truthy(&(xal_t9c_qual_name_p(low)))))
        }))) {
        cons(None, concat("Trait error: invalid trait name ", head(hdr).to_string()))
    } else if (!al_truthy(&(xal_tparam_sym_valid_p(head(tail(hdr)))))) {
        cons(None, concat("Trait error: invalid trait type parameter ", head(tail(hdr)).to_string()))
    } else {
        xal_let_ok(
            (sr(xal_t9c_split_super(tail(tail(f)), head(hdr), string_downcase(head(tail(hdr)).to_string()))))(),
            if tail(sr).is_none() {
                cons(None, concat("Trait error: trait ", head(hdr).to_string(), " declares no method"))
            } else {
                xal_let_ok(
                    (mr(xal_t9c_parse_methods(tail(sr), head(hdr), string_downcase(head(tail(hdr)).to_string()), owners, decls, None)))(),
                    cons(true, cons(vec![head(hdr), head(tail(hdr)), head(mr), head(sr)], tail(mr)))
                )
            }
        )
    }
}

/// First T9C pass: builds the trait table and the global method-to-trait owner map.
// local
fn xal_t9c_collect_traits(forms: Val, traits: HashMap<String, Val>, owners: HashMap<String, String>, decls: HashMap<String, bool>) -> XalRespair {
    if (!pairp(forms)) {
        cons(true, cons(traits, owners))
    } else if al_eq(xal_t9c_kind(head(forms)), sym("trait")) {
        xal_let_ok(
            (tr(xal_t9c_parse_trait(head(forms), owners, decls)))(),
            {
                let low = string_downcase((al_at(head(tr), 0)).to_string());
                if traits.contains_key(low) {
                    cons(None, concat("Trait error: duplicate trait declaration ", low))
                } else {
                    xal_t9c_collect_traits(tail(forms), map_put(traits, low, head(tr)), tail(tr), decls)
                }
            }
        )
    } else {
        xal_t9c_collect_traits(tail(forms), traits, owners, decls)
    }
}

/// Finds a trait method record by its lowercased name.
// local
fn xal_t9c_find_method(ms: Vec<Val>, low: String) -> Val {
    if ms.is_none() {
        None
    } else if (string_downcase((al_at(head(ms), 0)).to_string()) == low) {
        head(ms)
    } else {
        xal_t9c_find_method(tail(ms), low)
    }
}

/// Reports the first trait method an impl failed to define, so a partial impl can never reach the kernel.
// local
fn xal_t9c_missing_method(ms: Vec<Val>, got: HashMap<String, bool>) -> Option<String> {
    if ms.is_none() {
        None
    } else if got.contains_key(string_downcase((al_at(head(ms), 0)).to_string())) {
        xal_t9c_missing_method(tail(ms), got)
    } else {
        string_downcase((al_at(head(ms), 0)).to_string())
    }
}

/// Splits an impl member def into its name, parameters, return type, own contracts and body forms.
// local
fn xal_t9c_parse_member(d: Val, what: String) -> XalRespair {
    if (!(xal_t9c_head(d) == "def")) {
        cons(None, concat("Trait error: every member of ", what, " must be a `def` form"))
    } else if (!(al_truthy(&(xal_proper_list_p(d))) && (xal_proper_list_len(d) >= 5))) {
        cons(None, concat("Trait error: malformed member def in ", what))
    } else if (!(symbolp(head(tail(d))) && (!head(tail(d)).is_none()) && (!(al_eq(head(tail(d)), true))))) {
        cons(None, concat("Trait error: a member of ", what, " must have a plain method name"))
    } else if (!(al_eq(nth(3, d), sym("->")))) {
        cons(
            None,
            concat("Trait error: member ", head(tail(d)).to_string(), " of ", what, " needs an explicit -> return type")
        )
    } else if al_truthy(&(xal_t9c_has_bang(d))) {
        cons(
            None,
            concat("Trait error: member ", head(tail(d)).to_string(), " of ", what, " may not carry an effect tag")
        )
    } else {
        let rest = tail(tail(tail(tail(tail(d)))));
        let sp = xal_t9c_split_contracts(rest, None);
        if (!pairp(tail(sp))) {
            cons(None, concat("Trait error: member ", head(tail(d)).to_string(), " of ", what, " has no body"))
        } else {
            xal_let_ok(
                (ps(xal_t9c_parse_params(nth(2, d), concat("member ", head(tail(d)).to_string(), " of ", what), HashMap::new(), None)))(),
                cons(true, vec![head(tail(d)), ps, nth(4, d), head(sp), tail(sp)])
            )
        }
    }
}

/// Builds the positional rename carrying a trait method's parameter names onto one impl's parameter names,
/// keeping parameter renaming separate from type-variable substitution so value binders never become type names.
// local
fn xal_t9c_contract_sub(tps: Val, ips: Val, sub: HashMap<String, Val>) -> HashMap<String, Val> {
    if ((!pairp(tps)) || (!pairp(ips))) {
        sub
    } else {
        xal_t9c_contract_sub(tail(tps), tail(ips), map_put(sub, string_downcase(head(head(tps)).to_string()), head(head(ips))))
    }
}

/// Collects the lowercase target names of a parameter rename map so inner binders colliding with them can be
/// alpha-renamed away instead of capturing free occurrences of the renamed trait parameters.
// local
fn xal_t9c_contract_targets(ips: Val, acc: HashMap<String, bool>) -> HashMap<String, bool> {
    if (!pairp(ips)) {
        acc
    } else {
        xal_t9c_contract_targets(tail(ips), map_put(acc, string_downcase(head(head(ips)).to_string()), true))
    }
}

/// Alpha-renames one local binder `(name [ty])` or `name` if it collides with `targets`, otherwise drops it from
/// `psub` when it shadows a renamed trait parameter, and substitutes any type annotation with `tsub` only.
// local
fn xal_t9c_sc_binder(bv: Val, psub: HashMap<String, Val>, tsub: HashMap<String, Val>, targets: HashMap<String, bool>, seq: i64) -> Vec<Val> {
    let typed = if pairp(bv) {
        if al_truthy(&(xal_proper_list_p(bv))) {
            ((xal_proper_list_len(bv) == 2) && (symbolp(head(bv)) && (!head(bv).is_none())))
        } else {
            None
        }
    } else {
        None
    };
    let nm = (if al_truthy(&(typed)) { head(bv) } else { (if (symbolp(bv) && (!bv.is_none())) { bv } else { None }) });
    if nm.is_none() {
        vec![bv, psub, targets, seq]
    } else {
        let low = string_downcase(nm.to_string());
        let nt = (if al_truthy(&(typed)) { xal_t9c_subst(nth(1, bv), tsub) } else { None });
        if targets.contains_key(low) {
            let fresh = string_to_symbol(concat("__xat_cv_", seq.to_string()));
            let nbv = (if al_truthy(&(typed)) { vec![fresh, nt] } else { fresh });
            vec![
                nbv,
                map_put(psub, low, fresh),
                map_put(targets, string_downcase(fresh.to_string()), true),
                al_wrap((seq + 1))
            ]
        } else {
            let nbv = (if al_truthy(&(typed)) { vec![nm, nt] } else { nm });
            vec![nbv, (if psub.contains_key(low) { map_del(psub, low) } else { psub }), targets, seq]
        }
    }
}

/// Alpha-renames a list of parameter/bind binders for capture-avoiding contract substitution.
// local
fn xal_t9c_sc_binders(ps: Val, psub: HashMap<String, Val>, tsub: HashMap<String, Val>, targets: HashMap<String, bool>, seq: i64, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(ps)) {
        vec![xal_rev_append(acc, ps), psub, targets, seq]
    } else {
        let r = xal_t9c_sc_binder(head(ps), psub, tsub, targets, seq);
        xal_t9c_sc_binders(tail(ps), al_at(r, 1), tsub, al_at(r, 2), al_at(r, 3), cons(al_at(r, 0), acc))
    }
}

/// Alpha-renames variables bound inside a `match` pattern while leaving constructor heads and literals untouched.
// local
fn xal_t9c_sc_pat(pat: Val, psub: HashMap<String, Val>, targets: HashMap<String, bool>, seq: i64) -> Vec<Val> {
    if (symbolp(pat) && (!pat.is_none()) && (!(al_eq(pat, true))) && (!(pat.to_string() == "_"))) {
        let low = string_downcase(pat.to_string());
        if targets.contains_key(low) {
            let fresh = string_to_symbol(concat("__xat_cv_", seq.to_string()));
            vec![
                fresh,
                map_put(psub, low, fresh),
                map_put(targets, string_downcase(fresh.to_string()), true),
                al_wrap((seq + 1))
            ]
        } else {
            vec![pat, (if psub.contains_key(low) { map_del(psub, low) } else { psub }), targets, seq]
        }
    } else if (pairp(pat) && al_truthy(&(xal_proper_list_p(pat)))) {
        if (symbolp(head(pat)) &&
            (!head(pat).is_none()) &&
            (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("quasiquote")))) {
            vec![pat, psub, targets, seq]
        } else {
            let r = xal_t9c_sc_pat_list(tail(pat), psub, targets, seq, None);
            vec![cons(head(pat), al_at(r, 0)), al_at(r, 1), al_at(r, 2), al_at(r, 3)]
        }
    } else {
        vec![pat, psub, targets, seq]
    }
}

/// Alpha-renames each subpattern of a constructor pattern in order.
// local
fn xal_t9c_sc_pat_list(ps: Val, psub: HashMap<String, Val>, targets: HashMap<String, bool>, seq: i64, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(ps)) {
        vec![xal_rev_append(acc, ps), psub, targets, seq]
    } else {
        let r = xal_t9c_sc_pat(head(ps), psub, targets, seq);
        xal_t9c_sc_pat_list(tail(ps), al_at(r, 1), al_at(r, 2), al_at(r, 3), cons(al_at(r, 0), acc))
    }
}

/// Capture-avoidingly substitutes a list of contract expressions, threading the fresh-binder counter.
// local
fn xal_t9c_sc_list(xs: Val, psub: HashMap<String, Val>, tsub: HashMap<String, Val>, targets: HashMap<String, bool>, seq: i64, acc: Vec<Val>) -> (Val, i64) {
    if xs.is_none() {
        cons(reverse(acc), seq)
    } else if (!pairp(xs)) {
        cons(xal_rev_append(acc, xs), seq)
    } else {
        let r = xal_t9c_subst_contract(head(xs), psub, tsub, targets, seq);
        xal_t9c_sc_list(tail(xs), psub, tsub, targets, tail(r), cons(head(r), acc))
    }
}

/// Capture-avoidingly substitutes `let`/`let*`/`par-let` bindings in a trait contract.
// local
fn xal_t9c_sc_binds(bs: Val, ipsub: HashMap<String, Val>, cpsub: HashMap<String, Val>, tsub: HashMap<String, Val>, targets: HashMap<String, bool>, seq: bool, cnt: i64, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(bs)) {
        vec![xal_rev_append(acc, bs), cpsub, targets, cnt]
    } else if (!(pairp(head(bs)) &&
        al_truthy(&(xal_proper_list_p(head(bs)))) &&
        (xal_proper_list_len(head(bs)) == 2))) {
        xal_t9c_sc_binds(tail(bs), ipsub, cpsub, tsub, targets, seq, cnt, cons(head(bs), acc))
    } else {
        let b = head(bs);
        let ir = xal_t9c_subst_contract(nth(1, b), ipsub, tsub, targets, cnt);
        let br = xal_t9c_sc_binder(head(b), cpsub, tsub, targets, tail(ir));
        xal_t9c_sc_binds(tail(bs), (if al_truthy(&(seq)) { al_at(br, 1) } else { ipsub }), al_at(br, 1), tsub, al_at(br, 2), seq, al_at(br, 3), cons(vec![al_at(br, 0), head(ir)], acc))
    }
}

/// Capture-avoidingly substitutes `match` clauses in a trait contract.
// local
fn xal_t9c_sc_match_cls(cls: Val, psub: HashMap<String, Val>, tsub: HashMap<String, Val>, targets: HashMap<String, bool>, seq: i64, acc: Vec<Val>) -> (Val, i64) {
    if cls.is_none() {
        cons(reverse(acc), seq)
    } else if (!pairp(cls)) {
        cons(xal_rev_append(acc, cls), seq)
    } else {
        let sp = xal_split_match_clause(head(cls));
        if (al_at(sp, 0)).is_none() {
            xal_t9c_sc_match_cls(tail(cls), psub, tsub, targets, seq, cons(head(cls), acc))
        } else {
            let pr = xal_t9c_sc_pat(al_at(sp, 1), psub, targets, seq);
            let gr = if al_truthy(&(al_at(sp, 2))) {
                xal_t9c_subst_contract(al_at(sp, 3), al_at(pr, 1), tsub, al_at(pr, 2), al_at(pr, 3))
            } else {
                cons(None, al_at(pr, 3))
            };
            let br = xal_t9c_sc_list(al_at(sp, 4), al_at(pr, 1), tsub, al_at(pr, 2), tail(gr), None);
            let cl2 = if al_truthy(&(al_at(sp, 2))) {
                cons(al_at(pr, 0), cons(head(tail(head(cls))), cons(head(gr), head(br))))
            } else {
                cons(al_at(pr, 0), head(br))
            };
            xal_t9c_sc_match_cls(tail(cls), psub, tsub, targets, tail(br), cons(cl2, acc))
        }
    }
}

/// Capture-avoidingly substitutes `case` clause bodies in a trait contract without touching literal datum keys.
// local
fn xal_t9c_sc_case_cls(cls: Val, psub: HashMap<String, Val>, tsub: HashMap<String, Val>, targets: HashMap<String, bool>, seq: i64, acc: Vec<Val>) -> (Val, i64) {
    if cls.is_none() {
        cons(reverse(acc), seq)
    } else if (!pairp(cls)) {
        cons(xal_rev_append(acc, cls), seq)
    } else if (!(pairp(head(cls)) && al_truthy(&(xal_proper_list_p(head(cls)))))) {
        xal_t9c_sc_case_cls(tail(cls), psub, tsub, targets, seq, cons(head(cls), acc))
    } else {
        let br = xal_t9c_sc_list(tail(head(cls)), psub, tsub, targets, seq, None);
        xal_t9c_sc_case_cls(tail(cls), psub, tsub, targets, tail(br), cons(cons(head(head(cls)), head(br)), acc))
    }
}

/// Capture-avoidingly substitutes `cond` clauses in a trait contract.
// local
fn xal_t9c_sc_cond_cls(cls: Val, psub: HashMap<String, Val>, tsub: HashMap<String, Val>, targets: HashMap<String, bool>, seq: i64, acc: Vec<Val>) -> (Val, i64) {
    if cls.is_none() {
        cons(reverse(acc), seq)
    } else if (!pairp(cls)) {
        cons(xal_rev_append(acc, cls), seq)
    } else if (!(pairp(head(cls)) && al_truthy(&(xal_proper_list_p(head(cls)))))) {
        xal_t9c_sc_cond_cls(tail(cls), psub, tsub, targets, seq, cons(head(cls), acc))
    } else {
        let br = xal_t9c_sc_list(head(cls), psub, tsub, targets, seq, None);
        xal_t9c_sc_cond_cls(tail(cls), psub, tsub, targets, tail(br), cons(head(br), acc))
    }
}

/// Capture-avoiding, scope-aware substitution for trait contracts: renames free trait parameters via `psub`
/// (alpha-renaming any colliding local binder), substitutes type annotations via `tsub` only, and preserves quotes.
// local
fn xal_t9c_subst_contract(e: Val, psub: HashMap<String, Val>, tsub: HashMap<String, Val>, targets: HashMap<String, bool>, seq: i64) -> (Val, i64) {
    if (symbolp(e) && (!e.is_none())) {
        let low = string_downcase(e.to_string());
        cons((if psub.contains_key(low) { psub.get(low) } else { e }), seq)
    } else if (!pairp(e)) {
        cons(e, seq)
    } else if (!al_truthy(&(xal_proper_list_p(e)))) {
        cons(e, seq)
    } else if (al_eq(head(e), sym("quote")) ||
        al_eq(head(e), sym("quasiquote")) ||
        al_eq(head(e), sym("__xa_vec_lit"))) {
        cons(e, seq)
    } else {
        let hn = xal_t9c_head(e);
        if (((hn == "let") || (hn == "let*") || (hn == "par-let")) && pairp(tail(e))) {
            let br = xal_t9c_sc_binds(head(tail(e)), psub, psub, tsub, targets, (hn == "let*"), seq, None);
            let bod = xal_t9c_sc_list(tail(tail(e)), al_at(br, 1), tsub, al_at(br, 2), al_at(br, 3), None);
            cons(cons(head(e), cons(al_at(br, 0), head(bod))), tail(bod))
        } else if ((hn == "lambda") && pairp(tail(e))) {
            let pr = xal_t9c_sc_binders(head(tail(e)), psub, tsub, targets, seq, None);
            let rest = tail(tail(e));
            let hasr = (pairp(rest) && (al_eq(head(rest), sym("->")) && pairp(tail(rest))));
            let pre = (if al_truthy(&(hasr)) { vec![sym("->"), xal_t9c_subst(nth(1, rest), tsub)] } else { None });
            let bod = xal_t9c_sc_list((if al_truthy(&(hasr)) { tail(tail(rest)) } else { rest }), al_at(pr, 1), tsub, al_at(pr, 2), al_at(pr, 3), None);
            cons(cons(head(e), cons(al_at(pr, 0), xal_append_fast(pre, head(bod)))), tail(bod))
        } else if (((hn == "bind") || (hn == "mv-let")) && pairp(tail(e)) && pairp(tail(tail(e)))) {
            let prod = xal_t9c_subst_contract(nth(2, e), psub, tsub, targets, seq);
            let pr = xal_t9c_sc_binders(head(tail(e)), psub, tsub, targets, tail(prod), None);
            let bod = xal_t9c_sc_list(tail(tail(tail(e))), al_at(pr, 1), tsub, al_at(pr, 2), al_at(pr, 3), None);
            cons(cons(head(e), cons(al_at(pr, 0), cons(head(prod), head(bod)))), tail(bod))
        } else if ((hn == "match") && pairp(tail(e))) {
            let sr = xal_t9c_subst_contract(head(tail(e)), psub, tsub, targets, seq);
            let cr = xal_t9c_sc_match_cls(tail(tail(e)), psub, tsub, targets, tail(sr), None);
            cons(cons(head(e), cons(head(sr), head(cr))), tail(cr))
        } else if ((hn == "case") && pairp(tail(e))) {
            let sr = xal_t9c_subst_contract(head(tail(e)), psub, tsub, targets, seq);
            let cr = xal_t9c_sc_case_cls(tail(tail(e)), psub, tsub, targets, tail(sr), None);
            cons(cons(head(e), cons(head(sr), head(cr))), tail(cr))
        } else if (hn == "cond") {
            let cr = xal_t9c_sc_cond_cls(tail(e), psub, tsub, targets, seq, None);
            cons(cons(head(e), head(cr)), tail(cr))
        } else if symbolp(head(e)) {
            let ar = xal_t9c_sc_list(tail(e), psub, tsub, targets, seq, None);
            cons(cons(head(e), head(ar)), tail(ar))
        } else {
            xal_t9c_sc_list(e, psub, tsub, targets, seq, None)
        }
    }
}

/// Lowercase hex digit of one nibble, the alphabet of the `z<hh>` escape of the shared naming contract.
// local
fn xal_t9c_hex(v: i64) -> String {
    (&"0123456789abcdef"[v..al_wrap((v + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// Z-encodes one lowercased name component in O(N) time using chunk accumulation and `bytes-concat`.
// local
fn xal_t9c_zenc_loop(s: String, i: i64, n: i64, seg: i64, acc: Val) -> String {
    if (i >= n) {
        if (acc.is_none() && (seg == 0)) {
            s
        } else {
            bytes_concat(
                reverse(
                    if (seg < n) {
                        cons((&s[seg..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
                    } else {
                        acc
                    }
                )
            )
        }
    } else {
        let c = al_at(s, i);
        if ((!(c == 122)) && (((c >= 97) && (c <= 122)) || ((c >= 48) && (c <= 57)))) {
            xal_t9c_zenc_loop(s, al_wrap((i + 1)), n, seg, acc)
        } else {
            let acc1 = if (i > seg) {
                cons((&s[seg..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            };
            let esc = (if (c == 122) { "zz" } else { concat("z", xal_t9c_hex((c >> 4)), xal_t9c_hex((c & 15))) });
            xal_t9c_zenc_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(esc, acc1))
        }
    }
}

/// Z-encoded component of a generated name.
// local
fn xal_t9c_zenc(s: String) -> String {
    xal_t9c_zenc_loop(s, 0, s.len(), 0, None)
}

/// The compiler's impl helper name `__xat_impl_<trait>_<type>_<method>`, so an extracted theorem names the very
/// function the compiled binary calls.  The trait component carries the qualified `m/ord`, while the method
/// component uses the unqualified BASE name `cmp`, matching `xa-tr-base-name`.
// local
fn xal_t9c_impl_name(tlow: String, ty: String, mlow: String) -> Symbol {
    string_to_symbol(concat("__xat_impl_", xal_t9c_zenc(tlow), "_", xal_t9c_zenc(ty), "_", xal_t9c_zenc(xal_t9c_base_name(mlow))))
}

/// Checks one impl member against its trait method and lowers it to a concrete `__xat_impl_...` defun whose
/// trait contracts, renamed positionally without variable capture, precede the impl's own contracts and body.
// local
fn xal_t9c_lower_member(mem: Val, trec: Vec<Val>, tlow: String, ctys: String, hty: Val, what: String) -> XalRespair {
    xal_let_ok(
        (mr(xal_t9c_parse_member(mem, what)))(),
        {
            let mlow = string_downcase((al_at(mr, 0)).to_string());
            let tm = xal_t9c_find_method(al_at(trec, 2), mlow);
            if tm.is_none() {
                cons(None, concat("Trait error: ", what, " defines unknown method ", mlow))
            } else if (!(xal_proper_list_len(al_at(mr, 1)) == xal_proper_list_len(al_at(tm, 1)))) {
                cons(None, concat("Trait error: ", what, " method ", mlow, " has the wrong parameter count"))
            } else {
                let tsub = map_put(HashMap::new(), string_downcase((al_at(trec, 1)).to_string()), hty);
                let wantp = xal_t9c_subst(al_at(tm, 1), tsub);
                let wantr = xal_t9c_subst(al_at(tm, 2), tsub);
                if (!(al_truthy(&(xal_t9c_param_types_eq_p(wantp, al_at(mr, 1)))))) {
                    cons(
                        None,
                        concat("Trait error: ", what, " method ", mlow, " has a parameter type that differs from the trait signature")
                    )
                } else if (!(al_truthy(&(xal_t9c_type_eq_p(wantr, al_at(mr, 2)))))) {
                    cons(
                        None,
                        concat("Trait error: ", what, " method ", mlow, " has a return type that differs from the trait signature")
                    )
                } else {
                    let psub = xal_t9c_contract_sub(al_at(tm, 1), al_at(mr, 1), HashMap::new());
                    let targets = xal_t9c_contract_targets(al_at(mr, 1), HashMap::new());
                    let tcs = head(xal_t9c_sc_list(al_at(tm, 3), psub, tsub, targets, 0, None));
                    let nm = xal_t9c_impl_name(tlow, ctys, mlow);
                    cons(
                        true,
                        cons(
                            mlow,
                            cons(
                                sym("def"),
                                cons(
                                    nm,
                                    cons(
                                        al_at(mr, 1),
                                        cons(
                                            sym("->"),
                                            cons(al_at(mr, 2), xal_append_fast(tcs, xal_append_fast(al_at(mr, 3), al_at(mr, 4))))
                                        )
                                    )
                                )
                            )
                        )
                    )
                }
            }
        }
    )
}

/// Lowers every member of one impl block in source order, rejecting duplicate members.
// local
fn xal_t9c_lower_members(ms: Val, trec: Vec<Val>, tlow: String, ctys: String, hty: Val, what: String, got: HashMap<String, bool>, acc: Vec<Val>) -> XalRespair {
    if ms.is_none() {
        cons(true, cons(reverse(acc), got))
    } else if (!pairp(ms)) {
        cons(None, concat("Trait error: malformed member list in ", what))
    } else {
        xal_let_ok(
            (lr(xal_t9c_lower_member(head(ms), trec, tlow, ctys, hty, what)))(),
            if got.contains_key(head(lr)) {
                cons(None, concat("Trait error: duplicate member ", head(lr), " in ", what))
            } else {
                xal_t9c_lower_members(tail(ms), trec, tlow, ctys, hty, what, map_put(got, head(lr), true), cons(tail(lr), acc))
            }
        )
    }
}

/// The lowercased supertrait names of a parsed trait record (empty for a trait with no `:super`).
// local
fn xal_t9c_trait_supers(trec: Vec<Val>) -> Vec<String> {
    if (trec.len() >= 4) {
        al_at(trec, 3)
    } else {
        None
    }
}

/// The default body of a trait method record, or nil for a bodyless spec.
// local
fn xal_t9c_method_body(m: Vec<Val>) -> Val {
    if (m.len() >= 5) {
        al_at(m, 4)
    } else {
        None
    }
}

/// Worklist closure over the supertrait relation: every name must be a declared trait, and the bounded fuel
/// makes the walk total even on a malformed table.
// local
fn xal_t9c_closure_loop(work: Vec<String>, traits: HashMap<String, Val>, fuel: i64, seen: HashMap<String, bool>, acc: Vec<String>) -> XalRespair {
    if work.is_none() {
        cons(true, reverse(acc))
    } else if (fuel <= 0) {
        cons(None, "Trait error: supertrait chain is too deep")
    } else if (!traits.contains_key(head(work))) {
        cons(None, concat("Trait error: undeclared supertrait ", head(work)))
    } else if seen.contains_key(head(work)) {
        xal_t9c_closure_loop(tail(work), traits, al_wrap((fuel - 1)), seen, acc)
    } else {
        xal_t9c_closure_loop(xal_append_fast(xal_t9c_trait_supers(traits.get(head(work))), tail(work)), traits, al_wrap((fuel - 1)), map_put(seen, head(work), true), cons(head(work), acc))
    }
}

/// Transitive supertrait closure of one trait's direct supertraits.
// local
fn xal_t9c_supers_of(tlow: String, traits: HashMap<String, Val>) -> XalRespair {
    xal_t9c_closure_loop(xal_t9c_trait_supers(traits.get(tlow)), traits, 512, HashMap::new(), None)
}

/// Rejects an undeclared supertrait and any supertrait cycle (a trait that is its own supertrait).
// local
fn xal_t9c_check_supers(keys: Vec<String>, traits: HashMap<String, Val>) -> XalRespair {
    if keys.is_none() {
        cons(true, None)
    } else {
        xal_let_ok(
            (cl(xal_t9c_supers_of(head(keys), traits)))(),
            if al_truthy(&(xal_t9c_str_mem_p(head(keys), cl))) {
                cons(None, concat("Trait error: supertrait cycle involving trait ", head(keys)))
            } else {
                xal_t9c_check_supers(tail(keys), traits)
            }
        )
    }
}

/// Collects every `(impl (Trait Ty) ...)` pair of the program, so an impl's supertrait obligations can be
/// checked against impls declared later in the file.
// local
fn xal_t9c_impl_pairs(forms: Val, mts: HashMap<String, bool>, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(forms)) {
        reverse(acc)
    } else {
        let f = head(forms);
        if ((!(al_eq(xal_t9c_kind(f), sym("impl")))) || al_truthy(&(xal_t9c_param_impl_p(f)))) {
            xal_t9c_impl_pairs(tail(forms), mts, acc)
        } else {
            let hdr = (if (al_truthy(&(xal_proper_list_p(f))) && pairp(tail(f))) { head(tail(f)) } else { None });
            xal_t9c_impl_pairs(tail(forms), mts, (if (!(pairp(hdr) &&
                al_truthy(&(xal_proper_list_p(hdr))) &&
                (xal_proper_list_len(hdr) == 2) &&
                symbolp(head(hdr)) &&
                (!head(hdr).is_none()))) { acc } else { (if (symbolp(nth(1, hdr)) && (!((nth(1, hdr)).is_none()))) { cons(cons(string_downcase(head(hdr).to_string()), string_downcase((nth(1, hdr)).to_string())), acc) } else { (if pairp(nth(1, hdr)) { cons(
                cons(
                    string_downcase(head(hdr).to_string()),
                    xal_t9c_ty_key(xal_t9c_ty_of(nth(1, hdr), HashMap::new(), mts))
                ),
                acc
            ) } else { acc }) }) }))
        }
    }
}

/// Tests membership of a `(trait . type)` impl pair in the program's collected impl list.
// local
fn xal_t9c_pair_mem_p(tlow: String, ty: String, ps: Vec<Val>) -> bool {
    if ps.is_none() {
        None
    } else if ((head(head(ps)) == tlow) && (tail(head(ps)) == ty)) {
        true
    } else {
        xal_t9c_pair_mem_p(tlow, ty, tail(ps))
    }
}

/// Every supertrait of an implemented trait must itself be implemented for the same concrete type.
// local
fn xal_t9c_check_super_impls_1(sups: Vec<String>, ty: String, tlow: String, ps: Vec<Val>) -> XalRespair {
    if sups.is_none() {
        cons(true, None)
    } else if al_truthy(&(xal_t9c_pair_mem_p(head(sups), ty, ps))) {
        xal_t9c_check_super_impls_1(tail(sups), ty, tlow, ps)
    } else {
        cons(
            None,
            concat("Trait error: impl of trait ", tlow, " for ", ty, " needs an impl of its supertrait ", head(sups), " for ", ty)
        )
    }
}

/// Checks the supertrait obligation of every impl in the program.
// local
fn xal_t9c_check_super_impls(ps: Vec<Val>, all: Vec<Val>, traits: HashMap<String, Val>) -> XalRespair {
    if ps.is_none() {
        cons(true, None)
    } else {
        let tlow = head(head(ps));
        if (!traits.contains_key(tlow)) {
            xal_t9c_check_super_impls(tail(ps), all, traits)
        } else {
            xal_let_ok(
                (sups(xal_t9c_supers_of(tlow, traits)))(_r(xal_t9c_check_super_impls_1(sups, tail(head(ps)), tlow, all))),
                xal_t9c_check_super_impls(tail(ps), all, traits)
            )
        }
    }
}

/// Instantiates every trait default method an impl omitted, at the impl's concrete type, and lowers it like an
/// ordinary member so the trait's contracts are verified at that type; a bodyless method stays mandatory.
// local
fn xal_t9c_add_defaults(ms: Vec<Val>, trec: Vec<Val>, tlow: String, ctys: String, hty: Val, what: String, got: HashMap<String, bool>, acc: Vec<Val>) -> XalRespair {
    if ms.is_none() {
        cons(true, reverse(acc))
    } else if got.contains_key(string_downcase((al_at(head(ms), 0)).to_string())) {
        xal_t9c_add_defaults(tail(ms), trec, tlow, ctys, hty, what, got, acc)
    } else if xal_t9c_method_body(head(ms)).is_none() {
        cons(
            None,
            concat("Trait error: ", what, " is missing method ", string_downcase((al_at(head(ms), 0)).to_string()))
        )
    } else {
        let m = head(ms);
        let tvlow = string_downcase((al_at(trec, 1)).to_string());
        let tsub = map_put(HashMap::new(), tvlow, hty);
        let tvset = map_put(HashMap::new(), tvlow, true);
        let nps = xal_t9c_subst_binders(al_at(m, 1), tsub, None);
        let nret = xal_t9c_subst(al_at(m, 2), tsub);
        xal_let_ok(
            (nbody(xal_t9c_inst_list(xal_t9c_method_body(m), tsub, tvset, None)))(),
            {
                let synth = cons(sym("def"), cons(al_at(m, 0), cons(nps, cons(sym("->"), cons(nret, nbody)))));
                xal_let_ok(
                    (lr(xal_t9c_lower_member(synth, trec, tlow, ctys, hty, what)))(),
                    xal_t9c_add_defaults(tail(ms), trec, tlow, ctys, hty, what, got, cons(tail(lr), acc))
                )
            }
        )
    }
}

/// Validates an `(impl (Trait Ty) def ...)` block and returns its key together with the generated defuns.
/// `Ty` is a type NAME or, for a monomorphized parameterized impl, a concrete container type expression
/// whose canonical key (`(list i64)`) becomes the type component of the lowered helper names.
// local
fn xal_t9c_lower_impl(f: Val, traits: HashMap<String, Val>, impls: HashMap<String, bool>, mts: HashMap<String, bool>, gen: bool) -> XalRespair {
    let hdr = (if (al_truthy(&(xal_proper_list_p(f))) && pairp(tail(f))) { head(tail(f)) } else { None });
    if (!(al_truthy(&(xal_proper_list_p(f))) && (xal_proper_list_len(f) >= 2))) {
        cons(None, "Trait error: malformed impl block")
    } else if (!(pairp(hdr) &&
        al_truthy(&(xal_proper_list_p(hdr))) &&
        (xal_proper_list_len(hdr) == 2) &&
        symbolp(head(hdr)) &&
        (!head(hdr).is_none()) &&
        ((symbolp(nth(1, hdr)) && (!((nth(1, hdr)).is_none()))) ||
            (pairp(nth(1, hdr)) && al_truthy(&(xal_proper_list_p(nth(1, hdr)))))))) {
        cons(None, "Trait error: malformed impl header, expected (TraitName ConcreteType)")
    } else {
        let tlow = string_downcase(head(hdr).to_string());
        let hty = nth(1, hdr);
        let cty = xal_t9c_ty_of(hty, HashMap::new(), mts);
        let ctys = (if symbolp(hty) { string_downcase(hty.to_string()) } else { (if cty.is_none() { format_sexp(hty) } else { xal_t9c_ty_key(cty) }) });
        let what = concat("impl (", tlow, " ", ctys, ")");
        let key = concat(tlow, "/", ctys);
        if (!traits.contains_key(tlow)) {
            cons(None, concat("Trait error: impl of undeclared trait ", tlow))
        } else if (!(al_truthy(&(xal_t9c_concrete_ty_p(cty, mts))) ||
            (al_truthy(&(gen)) && al_truthy(&(xal_t9c_container_ty_p(cty, mts)))))) {
            cons(
                None,
                concat("Trait error: unmodeled trait type ", ctys, "; only i64, bool, str and declared pure struct or data types whose fields are", " themselves modelled may carry an impl, and a container type only through a", " parameterized impl")
            )
        } else if impls.contains_key(key) {
            cons(None, concat("Trait error: duplicate impl of trait ", tlow, " for ", ctys))
        } else {
            let trec = traits.get(tlow);
            xal_let_ok(
                (lr(xal_t9c_lower_members(tail(tail(f)), trec, tlow, ctys, hty, what, HashMap::new(), None)))(),
                xal_let_ok(
                    (dr(xal_t9c_add_defaults(al_at(trec, 2), trec, tlow, ctys, hty, what, tail(lr), None)))(),
                    cons(true, cons(key, xal_append_fast(head(lr), dr)))
                )
            )
        }
    }
}

/// Validates one type variable's list of trait bounds `(Trait1 Trait2 ...)`, rejecting undeclared or duplicate bounds.
// local
fn xal_t9c_parse_bounds(ts: Val, fname: Symbol, tv: Val, traits: HashMap<String, Val>, seen: HashMap<String, bool>, acc: Vec<String>) -> XalRespair {
    if (!pairp(ts)) {
        cons(true, reverse(acc))
    } else {
        let tn = head(ts);
        let tlow = (if (symbolp(tn) && (!tn.is_none())) { string_downcase(tn.to_string()) } else { "" });
        if (!traits.contains_key(tlow)) {
            cons(
                None,
                concat("Trait error: generic ", fname.to_string(), " constrains ", tv.to_string(), " by undeclared trait ", tn.to_string())
            )
        } else if seen.contains_key(tlow) {
            cons(
                None,
                concat("Trait error: duplicate trait constraint ", tlow, " on ", tv.to_string(), " in generic ", fname.to_string())
            )
        } else {
            xal_t9c_parse_bounds(tail(ts), fname, tv, traits, map_put(seen, tlow, true), cons(tlow, acc))
        }
    }
}

/// Closes a type variable's declared trait bounds under the supertrait relation: a bound `Ord` whose
/// `:super` names `Eq` grants `Eq` on that variable inside the constrained generic.
// local
fn xal_t9c_close_bounds(bs: Vec<String>, traits: HashMap<String, Val>) -> XalRespair {
    if bs.is_none() {
        cons(true, bs)
    } else {
        xal_t9c_closure_loop(bs, traits, 512, HashMap::new(), None)
    }
}

/// Parses a constrained generic header, partitioning `(tyvar Trait ...)` constraints from preserved `!e` binders
/// and rejecting a bare value type parameter or a constraint naming an undeclared or duplicate trait.
// local
fn xal_t9c_parse_hdr(xs: Val, fname: Symbol, traits: HashMap<String, Val>, seen: HashMap<String, bool>, cacc: Vec<Val>, eacc: Vec<Val>) -> XalRespair {
    if xs.is_none() {
        cons(true, cons(reverse(cacc), reverse(eacc)))
    } else if (!pairp(xs)) {
        cons(None, concat("Trait error: malformed header of generic ", fname.to_string()))
    } else if al_truthy(&(xal_sym_bang_p(head(xs)))) {
        if (!al_truthy(&(xal_eff_var_sym_p(head(xs))))) {
            cons(
                None,
                concat("Trait error: invalid effect binder ", head(xs).to_string(), " in generic ", fname.to_string())
            )
        } else {
            xal_t9c_parse_hdr(tail(xs), fname, traits, seen, cacc, cons(head(xs), eacc))
        }
    } else if (!(pairp(head(xs)) &&
        al_truthy(&(xal_proper_list_p(head(xs)))) &&
        (xal_proper_list_len(head(xs)) >= 2))) {
        cons(
            None,
            concat("Trait error: every type parameter of constrained generic ", fname.to_string(), " must be a (tyvar Trait ...) constraint")
        )
    } else {
        let tv = head(head(xs));
        if (!al_truthy(&(xal_tparam_sym_valid_p(tv)))) {
            cons(
                None,
                concat("Trait error: invalid constrained type parameter ", tv.to_string(), " in generic ", fname.to_string())
            )
        } else if seen.contains_key(string_downcase(tv.to_string())) {
            cons(
                None,
                concat("Trait error: duplicate type parameter ", tv.to_string(), " in generic ", fname.to_string())
            )
        } else {
            xal_let_ok(
                (bnds0(xal_t9c_parse_bounds(tail(head(xs)), fname, tv, traits, HashMap::new(), None)))(bnds(xal_t9c_close_bounds(bnds0, traits))),
                xal_t9c_parse_hdr(tail(xs), fname, traits, map_put(seen, string_downcase(tv.to_string()), true), cons(cons(tv, bnds), cacc), eacc)
            )
        }
    }
}

/// True for a type expression built only from proper lists: a dotted one is refused rather than carried into
/// substitution, where it would crash the pass instead of failing closed.
// local
fn xal_t9c_ty_proper_p(ty: Val) -> bool {
    if (!pairp(ty)) {
        true
    } else if (!al_truthy(&(xal_proper_list_p(ty)))) {
        None
    } else {
        xal_t9c_ty_proper_list_p(ty)
    }
}

/// Component check of `xal-t9c-ty-proper-p`.
// local
fn xal_t9c_ty_proper_list_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else if (!al_truthy(&(xal_t9c_ty_proper_p(head(xs))))) {
        None
    } else {
        xal_t9c_ty_proper_list_p(tail(xs))
    }
}

/// Refuses a constrained generic whose parameter list carries a type expression this pass cannot substitute.
// local
fn xal_t9c_params_proper_p(ps: Val, fname: Symbol) -> XalRespair {
    if (!pairp(ps)) {
        cons(true, true)
    } else if (pairp(head(ps)) &&
        al_truthy(&(xal_proper_list_p(head(ps)))) &&
        (xal_proper_list_len(head(ps)) >= 2) &&
        (!(al_truthy(&(xal_t9c_ty_proper_p(nth(1, head(ps)))))))) {
        cons(
            None,
            concat("Trait error: malformed parameter type in constrained generic ", fname.to_string())
        )
    } else {
        xal_t9c_params_proper_p(tail(ps), fname)
    }
}

/// Parses a constrained generic def into `(vec keyword name constraints effects params signature tail)`.
// local
fn xal_t9c_parse_generic(f: Val, traits: HashMap<String, Val>, decls: HashMap<String, bool>) -> XalRespair {
    let hdr = (if (al_truthy(&(xal_proper_list_p(f))) && pairp(tail(f))) { head(tail(f)) } else { None });
    if (!(al_truthy(&(xal_proper_list_p(f))) &&
        (xal_proper_list_len(f) >= 4) &&
        pairp(hdr) &&
        al_truthy(&(xal_proper_list_p(hdr))) &&
        symbolp(head(hdr)) &&
        (!head(hdr).is_none()) &&
        (!(al_eq(head(hdr), true))))) {
        cons(None, "Trait error: malformed constrained generic def")
    } else {
        let fname = head(hdr);
        if (al_truthy(&(xal_t9c_reserved_name_p(fname))) ||
            decls.contains_key(string_downcase(fname.to_string()))) {
            cons(
                None,
                concat("Trait error: reserved name: constrained generic ", fname.to_string(), " shadows a builtin, special form, declaration keyword, type name", " or another declaration of this program")
            )
        } else {
            xal_let_ok(
                (_pp(xal_t9c_params_proper_p(nth(2, f), fname)))(hr(xal_t9c_parse_hdr(tail(hdr), fname, traits, HashMap::new(), None, None))),
                {
                    let rest = tail(tail(tail(f)));
                    let n1 = (if (pairp(rest) && al_eq(head(rest), sym("->")) && pairp(tail(rest))) { 2 } else { 0 });
                    let sp1 = xal_t9c_split_at(rest, n1, None);
                    let n2 = (if (pairp(tail(sp1)) && al_truthy(&(xal_t9c_eff_spec_p(head(tail(sp1)))))) { 1 } else { 0 });
                    let sp2 = xal_t9c_split_at(tail(sp1), n2, None);
                    cons(
                        true,
                        vec![
                            head(f),
                            fname,
                            head(hr),
                            tail(hr),
                            nth(2, f),
                            xal_append_fast(head(sp1), head(sp2)),
                            tail(sp2)
                        ]
                    )
                }
            )
        }
    }
}

/// Maps each constrained type variable to its concrete instantiation for one product combination.
// local
fn xal_t9c_build_sub(cs: Vec<Val>, tys: Vec<String>, sub: HashMap<String, Val>) -> HashMap<String, Val> {
    if (cs.is_none() || tys.is_none()) {
        sub
    } else {
        xal_t9c_build_sub(tail(cs), tail(tys), map_put(sub, string_downcase(head(head(cs)).to_string()), string_to_symbol(head(tys))))
    }
}

/// Set of a generic's constrained type variables mapped to their lists of required trait names.
// local
fn xal_t9c_tvset(cs: Vec<Val>, acc: HashMap<String, Val>) -> HashMap<String, Val> {
    if cs.is_none() {
        acc
    } else {
        xal_t9c_tvset(tail(cs), map_put(acc, string_downcase(head(head(cs)).to_string()), tail(head(cs))))
    }
}

/// Collects z-encoded instance type suffixes in O(N) time.
// local
fn xal_t9c_inst_parts(tys: Vec<String>, acc: Val) -> Vec<String> {
    if tys.is_none() {
        reverse(acc)
    } else {
        xal_t9c_inst_parts(tail(tys), cons(xal_t9c_zenc(head(tys)), cons("_", acc)))
    }
}

/// Builds the locked instance name `<fname>__xat_<ty1>[_<ty2>...]`.
// local
fn xal_t9c_inst_name(fname: Symbol, tys: Vec<String>, acc: String) -> String {
    bytes_concat(cons(fname.to_string(), cons("__xat", cons(acc, xal_t9c_inst_parts(tys, None)))))
}

/// Rewrites a binder's declared type while leaving the bound name alone (supporting inline-refined params too).
// local
fn xal_t9c_subst_binder(bv: Val, sub: HashMap<String, Val>) -> Val {
    if (pairp(bv) && al_truthy(&(xal_proper_list_p(bv))) && (xal_proper_list_len(bv) == 2)) {
        vec![head(bv), xal_t9c_subst(nth(1, bv), sub)]
    } else if (pairp(bv) && al_truthy(&(xal_proper_list_p(bv))) && (xal_proper_list_len(bv) == 3)) {
        vec![head(bv), xal_t9c_subst(nth(1, bv), sub), nth(2, bv)]
    } else {
        bv
    }
}

/// Substitutes the declared type of every typed entry in a parameter or binder list.
// local
fn xal_t9c_subst_binders(ps: Val, sub: HashMap<String, Val>, acc: Vec<Val>) -> Val {
    if (!pairp(ps)) {
        xal_rev_append(acc, ps)
    } else {
        xal_t9c_subst_binders(tail(ps), sub, cons(xal_t9c_subst_binder(head(ps), sub), acc))
    }
}

/// Instantiates a generic body: type variables are replaced inside type annotations only, and one found in a
/// value position fails closed instead of silently becoming a concrete type name.
// local
fn xal_t9c_inst_expr(e: Val, sub: HashMap<String, Val>, tvset: HashMap<String, Val>) -> XalRespair {
    if (symbolp(e) && (!e.is_none()) && tvset.contains_key(string_downcase(e.to_string()))) {
        cons(
            None,
            concat("Trait error: type variable ", string_downcase(e.to_string()), " used in a value position of a constrained generic")
        )
    } else if (!pairp(e)) {
        cons(true, e)
    } else if (al_eq(head(e), sym("quote")) || al_eq(head(e), sym("quasiquote"))) {
        cons(true, e)
    } else {
        let hn = xal_t9c_head(e);
        if ((hn == "let") || (hn == "let*") || (hn == "par-let")) {
            xal_t9c_inst_let(e, sub, tvset)
        } else if (hn == "lambda") {
            xal_t9c_inst_lambda(e, sub, tvset)
        } else if ((hn == "bind") || (hn == "mv-let")) {
            xal_t9c_inst_bind(e, sub, tvset)
        } else {
            xal_t9c_inst_list(e, sub, tvset, None)
        }
    }
}

/// Instantiates each element of a form list, preserving any dotted tail.
// local
fn xal_t9c_inst_list(xs: Val, sub: HashMap<String, Val>, tvset: HashMap<String, Val>, acc: Vec<Val>) -> XalRespair {
    if xs.is_none() {
        cons(true, reverse(acc))
    } else if (!pairp(xs)) {
        cons(true, xal_rev_append(acc, xs))
    } else {
        xal_let_ok(
            (r(xal_t9c_inst_expr(head(xs), sub, tvset)))(),
            xal_t9c_inst_list(tail(xs), sub, tvset, cons(r, acc))
        )
    }
}

/// Instantiates a `let`-family form: binder annotations are substituted, initializers and body are walked.
// local
fn xal_t9c_inst_let(e: Val, sub: HashMap<String, Val>, tvset: HashMap<String, Val>) -> XalRespair {
    if (!pairp(tail(e))) {
        xal_t9c_inst_list(e, sub, tvset, None)
    } else {
        xal_let_ok(
            (bs(xal_t9c_inst_binds(head(tail(e)), sub, tvset, None)))(body(xal_t9c_inst_list(tail(tail(e)), sub, tvset, None))),
            cons(true, cons(head(e), cons(bs, body)))
        )
    }
}

/// Substitutes each typed binder's annotation and instantiates its initializer.
// local
fn xal_t9c_inst_binds(bs: Val, sub: HashMap<String, Val>, tvset: HashMap<String, Val>, acc: Vec<Val>) -> XalRespair {
    if (!pairp(bs)) {
        cons(true, xal_rev_append(acc, bs))
    } else if (!(pairp(head(bs)) &&
        al_truthy(&(xal_proper_list_p(head(bs)))) &&
        (xal_proper_list_len(head(bs)) == 2))) {
        xal_let_ok(
            (r(xal_t9c_inst_expr(head(bs), sub, tvset)))(),
            xal_t9c_inst_binds(tail(bs), sub, tvset, cons(r, acc))
        )
    } else {
        xal_let_ok(
            (ir(xal_t9c_inst_expr(nth(1, head(bs)), sub, tvset)))(),
            xal_t9c_inst_binds(tail(bs), sub, tvset, cons(vec![xal_t9c_subst_binder(head(head(bs)), sub), ir], acc))
        )
    }
}

/// Instantiates a lambda: parameter and return annotations are substituted, the body is walked.
// local
fn xal_t9c_inst_lambda(e: Val, sub: HashMap<String, Val>, tvset: HashMap<String, Val>) -> XalRespair {
    if (!pairp(tail(e))) {
        cons(true, e)
    } else {
        let ps = xal_t9c_subst_binders(head(tail(e)), sub, None);
        let rest = tail(tail(e));
        let hasr = (pairp(rest) && (al_eq(head(rest), sym("->")) && pairp(tail(rest))));
        let pre = (if al_truthy(&(hasr)) { vec![sym("->"), xal_t9c_subst(nth(1, rest), sub)] } else { None });
        let body = (if al_truthy(&(hasr)) { tail(tail(rest)) } else { rest });
        xal_let_ok(
            (br(xal_t9c_inst_list(body, sub, tvset, None)))(),
            cons(true, cons(head(e), cons(ps, xal_append_fast(pre, br))))
        )
    }
}

/// Instantiates `bind` / `mv-let`: binder annotations are substituted, producer and body are walked.
// local
fn xal_t9c_inst_bind(e: Val, sub: HashMap<String, Val>, tvset: HashMap<String, Val>) -> XalRespair {
    if (!(pairp(tail(e)) && pairp(tail(tail(e))))) {
        xal_t9c_inst_list(e, sub, tvset, None)
    } else {
        xal_let_ok(
            (pr(xal_t9c_inst_expr(nth(2, e), sub, tvset)))(br(xal_t9c_inst_list(tail(tail(tail(e))), sub, tvset, None))),
            cons(true, cons(head(e), cons(xal_t9c_subst_binders(head(tail(e)), sub, None), cons(pr, br))))
        )
    }
}

/// Builds one monomorphic instance of a constrained generic for a concrete type assignment.
// local
fn xal_t9c_make_instance(g: Vec<Val>, tys: Vec<String>) -> XalRespair {
    let sub = xal_t9c_build_sub(al_at(g, 2), tys, HashMap::new());
    let tvset = xal_t9c_tvset(al_at(g, 2), HashMap::new());
    let nm = string_to_symbol(xal_t9c_inst_name(al_at(g, 1), tys, ""));
    let hdr = (if (al_at(g, 3)).is_none() { nm } else { cons(nm, al_at(g, 3)) });
    let ps = xal_t9c_subst_binders(al_at(g, 4), sub, None);
    let pre = xal_t9c_subst(al_at(g, 5), sub);
    xal_let_ok(
        (tail(xal_t9c_inst_list(al_at(g, 6), sub, tvset, None)))(),
        cons(true, cons(al_at(g, 0), cons(hdr, cons(ps, xal_append_fast(pre, tail)))))
    )
}

/// True when `ty` implements every trait in `tr-list`.
// local
fn xal_t9c_has_all_impls_p(tr_list: Vec<String>, ty: String, impls: HashMap<String, bool>) -> bool {
    if tr_list.is_none() {
        true
    } else if (!(impls.contains_key(concat(head(tr_list), "/", ty)))) {
        None
    } else {
        xal_t9c_has_all_impls_p(tail(tr_list), ty, impls)
    }
}

/// Concrete types implementing every trait in `tr-list`, in the locked i64, bool, str order.
// local
fn xal_t9c_impl_types(tr_list: Vec<String>, impls: HashMap<String, bool>, cands: Vec<String>, acc: Vec<String>) -> Vec<String> {
    if cands.is_none() {
        reverse(acc)
    } else if al_truthy(&(xal_t9c_has_all_impls_p(tr_list, head(cands), impls))) {
        xal_t9c_impl_types(tr_list, impls, tail(cands), cons(head(cands), acc))
    } else {
        xal_t9c_impl_types(tr_list, impls, tail(cands), acc)
    }
}

/// Per-constraint candidate type lists in header order; a constraint set with no common impl fails closed.
// local
fn xal_t9c_cand_lists(cs: Vec<Val>, impls: HashMap<String, bool>, cands: Vec<String>, acc: Vec<Val>) -> XalRespair {
    if cs.is_none() {
        cons(true, reverse(acc))
    } else {
        let tr_list = tail(head(cs));
        let tys = xal_t9c_impl_types(tr_list, impls, cands, None);
        if tys.is_none() {
            cons(None, concat("Trait error: missing impl: trait ", head(tr_list), " has no matching impl"))
        } else {
            xal_t9c_cand_lists(tail(cs), impls, cands, cons(tys, acc))
        }
    }
}

/// Prefixes one concrete type onto every tail combination of the cartesian product.
// local
fn xal_t9c_prod_cons(h: String, tails: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if tails.is_none() {
        reverse(acc)
    } else {
        xal_t9c_prod_cons(h, tail(tails), cons(cons(h, head(tails)), acc))
    }
}

/// Joins each head type's expansions so the first type variable varies slowest.
// local
fn xal_t9c_prod_join(heads: Vec<String>, tails: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if heads.is_none() {
        acc
    } else {
        xal_t9c_prod_join(tail(heads), tails, xal_append_fast(acc, xal_t9c_prod_cons(head(heads), tails, None)))
    }
}

/// Cartesian product of the per-constraint type lists, in header order.
// local
fn xal_t9c_prod(lists: Vec<Val>) -> Vec<Val> {
    if lists.is_none() {
        vec![None]
    } else {
        xal_t9c_prod_join(head(lists), xal_t9c_prod(tail(lists)), None)
    }
}

/// Builds every instance of one combination list, keeping product order.
// local
fn xal_t9c_make_instances(g: Vec<Val>, combos: Vec<Val>, acc: Vec<Val>) -> XalRespair {
    if combos.is_none() {
        cons(true, reverse(acc))
    } else {
        xal_let_ok(
            (inst(xal_t9c_make_instance(g, head(combos))))(),
            xal_t9c_make_instances(g, tail(combos), cons(inst, acc))
        )
    }
}

/// Expands one constrained generic into its instances while enforcing the 64-instance per-program cap.
// local
fn xal_t9c_expand_generic(g: Vec<Val>, impls: HashMap<String, bool>, cands: Vec<String>, budget: i64) -> XalRespair {
    xal_let_ok(
        (lists(xal_t9c_cand_lists(al_at(g, 2), impls, cands, None)))(),
        if (xal_t9c_prod_count(lists, 1, budget) > budget) {
            cons(None, "Trait error: constrained generic expansion exceeds the 64-instance per-program cap")
        } else {
            {
                let combos = xal_t9c_prod(lists);
                let n = xal_proper_list_len(combos);
                if (n > budget) {
                    cons(None, "Trait error: constrained generic expansion exceeds the 64-instance per-program cap")
                } else {
                    xal_let_ok(
                        (insts(xal_t9c_make_instances(g, combos, None)))(),
                        cons(true, cons(insts, al_wrap((budget - n))))
                    )
                }
            }
        }
    )
}

/// Size of the cartesian product, saturating at `cap` so a huge count is reported without being built.
// local
fn xal_t9c_prod_count(lists: Vec<Val>, acc: i64, cap: i64) -> i64 {
    if lists.is_none() {
        acc
    } else if (acc > cap) {
        acc
    } else {
        xal_t9c_prod_count(tail(lists), al_wrap((acc * xal_proper_list_len(head(lists)))), cap)
    }
}

/// Membership check for a trait name inside one type variable's list of required trait bounds.
// local
fn xal_t9c_str_mem_p(s: String, xs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if (s == head(xs)) {
        true
    } else {
        xal_t9c_str_mem_p(s, tail(xs))
    }
}

/// True when every trait in `req` appears in `have`.
// local
fn xal_t9c_bounds_subset_p(req: Vec<String>, have: Val) -> bool {
    if req.is_none() {
        true
    } else if (!(al_truthy(&(xal_t9c_str_mem_p(head(req), have))))) {
        None
    } else {
        xal_t9c_bounds_subset_p(tail(req), have)
    }
}

/// The scalars this extractor models exactly, the base case of every modelled type.
// local
fn xal_t9c_scalar_ty_p(s: Val) -> bool {
    (stringp(s) && ((s == "i64") || ((s == "int") || ((s == "bool") || (s == "str")))))
}

/// Canonical name of a declared type, type variable or scalar, or nil when the extractor does not model it.
// local
fn xal_t9c_named_ty(ty: Val, tvmap: HashMap<String, Val>, mts: HashMap<String, bool>) -> Option<String> {
    if (!(symbolp(ty) && (!ty.is_none()) && (!(al_eq(ty, true))))) {
        None
    } else {
        let s = string_downcase(ty.to_string());
        if al_truthy(&(xal_t9c_scalar_ty_p(s))) {
            s
        } else if tvmap.contains_key(s) {
            s
        } else if mts.contains_key(s) {
            s
        } else {
            None
        }
    }
}

/// Static type of a declared annotation for T9C dispatch: a scalar, a declared pure struct or data type, a
/// header type variable while checking a generic pre-substitution, one of the container shapes an element is
/// read back out of (`("list" T)`, `("vec" T)`, `("pair" A B)`), an optional `("?" T)` or map `("map" K V)` that
/// constrained-generic solving matches structurally, or nil (unknown), which fails closed.
// local
fn xal_t9c_ty_of(ty: Val, tvmap: HashMap<String, Val>, mts: HashMap<String, bool>) -> Val {
    if symbolp(ty) {
        xal_t9c_named_ty(ty, tvmap, mts)
    } else if (!(pairp(ty) && al_truthy(&(xal_proper_list_p(ty))) && symbolp(head(ty)) && (!head(ty).is_none()))) {
        None
    } else {
        let h = string_downcase(head(ty).to_string());
        let n = xal_proper_list_len(ty);
        if ((n == 2) && (h == "list")) {
            let e = xal_t9c_ty_of(nth(1, ty), tvmap, mts);
            if e.is_none() {
                None
            } else {
                vec!["list", e]
            }
        } else if ((n == 2) && (h == "pvec")) {
            let e = xal_t9c_ty_of(nth(1, ty), tvmap, mts);
            if e.is_none() {
                None
            } else {
                vec!["pvec", e]
            }
        } else if ((n == 2) && (h == "vec")) {
            let e = xal_t9c_ty_of(nth(1, ty), tvmap, mts);
            if e.is_none() {
                None
            } else {
                vec!["vec", e]
            }
        } else if ((n == 3) && (h == "vec") && numberp(nth(2, ty))) {
            let e = xal_t9c_ty_of(nth(1, ty), tvmap, mts);
            if e.is_none() {
                None
            } else {
                vec!["vec", e]
            }
        } else if ((n == 3) && (h == "pair")) {
            let a = xal_t9c_ty_of(nth(1, ty), tvmap, mts);
            let b = xal_t9c_ty_of(nth(2, ty), tvmap, mts);
            if (a.is_none() || b.is_none()) {
                None
            } else {
                vec!["pair", a, b]
            }
        } else if ((n == 2) && (h == "?")) {
            let e = xal_t9c_ty_of(nth(1, ty), tvmap, mts);
            if e.is_none() {
                None
            } else {
                vec!["?", e]
            }
        } else if ((n == 3) && (h == "map")) {
            let k = xal_t9c_ty_of(nth(1, ty), tvmap, mts);
            let v = xal_t9c_ty_of(nth(2, ty), tvmap, mts);
            if (k.is_none() || v.is_none()) {
                None
            } else {
                vec!["map", k, v]
            }
        } else if ((n == 2) && pairp(head(tail(ty)))) {
            xal_t9c_named_ty(head(ty), tvmap, mts)
        } else {
            None
        }
    }
}

/// Head of a container type value produced by `xal-t9c-ty-of`, or the empty string for a named type.
// local
fn xal_t9c_cty_head(ty: Val) -> String {
    if (pairp(ty) && al_truthy(&(xal_proper_list_p(ty))) && stringp(head(ty))) {
        head(ty)
    } else {
        ""
    }
}

/// Type `car` reads: the element of a list, or the left component of a pair.
// local
fn xal_t9c_car_ty(ty: Val) -> Val {
    let h = xal_t9c_cty_head(ty);
    if ((h == "list") || (h == "pvec")) {
        nth(1, ty)
    } else if (h == "pair") {
        nth(1, ty)
    } else {
        None
    }
}

/// Type `cdr` returns: a list spine keeps its own type, a pair yields its right component.
// local
fn xal_t9c_cdr_ty(ty: Val) -> Val {
    let h = xal_t9c_cty_head(ty);
    if (h == "list") {
        ty
    } else if (h == "pair") {
        nth(2, ty)
    } else {
        None
    }
}

/// Element type `at` and `vec-ref` read out of a vector.
// local
fn xal_t9c_vec_elem_ty(ty: Val) -> Val {
    let h = xal_t9c_cty_head(ty);
    if ((h == "vec") || (h == "pvec")) {
        nth(1, ty)
    } else {
        None
    }
}

/// True for a concrete type a trait may be implemented at: a modelled scalar or a declared pure struct or
/// data type, never a container and never a type variable.
// local
fn xal_t9c_concrete_ty_p(s: Val, mts: HashMap<String, bool>) -> bool {
    (if stringp(s) { al_or(xal_t9c_scalar_ty_p(s), || mts.contains_key(s)) } else { None })
}

/// Field types one struct declaration declares, with a readability flag: an unreadable field spec leaves the
/// whole declaration unmodelled rather than modelled with a guessed field.
// local
fn xal_t9c_mts_sfields(fs: Val, acc: Vec<Val>) -> (bool, Val) {
    if fs.is_none() {
        cons(true, reverse(acc))
    } else if (pairp(fs) && pairp(head(fs)) && pairp(head(head(fs)))) {
        let inner = xal_t9c_mts_sfields(head(fs), None);
        if head(inner).is_none() {
            cons(None, None)
        } else {
            let rest = xal_t9c_mts_sfields(tail(fs), None);
            if head(rest).is_none() {
                cons(None, None)
            } else {
                cons(true, xal_append_fast(reverse(acc), xal_append_fast(tail(inner), tail(rest))))
            }
        }
    } else if (!(pairp(fs) &&
        pairp(head(fs)) &&
        al_truthy(&(xal_proper_list_p(head(fs)))) &&
        (xal_proper_list_len(head(fs)) >= 2) &&
        symbolp(head(head(fs))) &&
        (!head(head(fs)).is_none()))) {
        cons(None, None)
    } else {
        xal_t9c_mts_sfields(tail(fs), cons(xal_t21a_strip_ntbase(nth(1, head(fs))), acc))
    }
}

/// Flattens a grouped field list into the flat `(name type ...)` specs the operation tables index.
// local
fn xal_t9c_flat_fields(fs: Val, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(fs)) {
        reverse(acc)
    } else if (pairp(head(fs)) && pairp(head(head(fs)))) {
        xal_t9c_flat_fields(tail(fs), xal_rev_append(xal_t9c_flat_fields(head(fs), None), acc))
    } else {
        xal_t9c_flat_fields(tail(fs), cons(xal_t21a_flat_field(head(fs)), acc))
    }
}

/// Field types of every variant of one data declaration, with the same readability flag.
// local
fn xal_t9c_mts_dfields(vars: Val, acc: Vec<Val>) -> (bool, Val) {
    if vars.is_none() {
        cons(true, acc)
    } else if (symbolp(head(vars)) && (!head(vars).is_none()) && (!(al_eq(head(vars), true)))) {
        xal_t9c_mts_dfields(tail(vars), acc)
    } else if (pairp(head(vars)) &&
        al_truthy(&(xal_proper_list_p(head(vars)))) &&
        symbolp(head(head(vars))) &&
        (!head(head(vars)).is_none())) {
        let r = xal_t9c_mts_sfields(tail(head(vars)), None);
        if head(r).is_none() {
            cons(None, None)
        } else {
            xal_t9c_mts_dfields(tail(vars), xal_append_fast(acc, tail(r)))
        }
    } else {
        cons(None, None)
    }
}

/// Candidate declared types with their field types, in declaration order. A parameterized header or an
/// unreadable field shape is left out, so such a type is never modelled and every impl on it fails closed.
// local
fn xal_t9c_mts_cands(forms: Val, acc: HashMap<String, Val>, order: Vec<String>) -> (Val, Val) {
    if (!pairp(forms)) {
        cons(acc, reverse(order))
    } else {
        let f = head(forms);
        let hn = xal_t9c_head(f);
        let nm = if (pairp(f) &&
                pairp(tail(f)) &&
                symbolp(head(tail(f))) &&
                (!head(tail(f)).is_none()) &&
                (!(al_eq(head(tail(f)), true)))) {
            head(tail(f))
        } else {
            None
        };
        let r = (if nm.is_none() { cons(None, None) } else { (if ((hn == "struct") || (hn == "defstruct")) { xal_t9c_mts_sfields(tail(tail(f)), None) } else { (if (hn == "data") { xal_t9c_mts_dfields(tail(tail(f)), None) } else { cons(None, None) }) }) });
        if head(r).is_none() {
            xal_t9c_mts_cands(tail(forms), acc, order)
        } else {
            xal_t9c_mts_cands(tail(forms), map_put(acc, string_downcase(nm.to_string()), tail(r)), cons(string_downcase(nm.to_string()), order))
        }
    }
}

/// True when every field type of one candidate is a modelled scalar or a type still in the candidate set.
// local
fn xal_t9c_mts_fields_ok_p(tys: Val, cur: HashMap<String, bool>) -> bool {
    if tys.is_none() {
        true
    } else if (!(symbolp(head(tys)) &&
        (!head(tys).is_none()) &&
        (!(al_eq(head(tys), true))) &&
        al_truthy(&({
            let s = string_downcase(head(tys).to_string());
            al_or(xal_t9c_scalar_ty_p(s), || cur.contains_key(s))
        })))) {
        None
    } else {
        xal_t9c_mts_fields_ok_p(tail(tys), cur)
    }
}

/// One removal round over the surviving set, dropping every type that declares an unmodelled field type.
// local
fn xal_t9c_mts_round(keys: Vec<String>, cands: HashMap<String, Val>, cur: HashMap<String, bool>, acc: HashMap<String, bool>) -> HashMap<String, bool> {
    if keys.is_none() {
        acc
    } else {
        xal_t9c_mts_round(tail(keys), cands, cur, if al_truthy(&(xal_t9c_mts_fields_ok_p(al_map_get_or(cands, head(keys), None), cur))) {
            map_put(acc, head(keys), true)
        } else {
            acc
        })
    }
}

/// Greatest fixpoint of the removal round: one unmodelled field (a float, a container, an unknown name)
/// removes its owner and every type that reaches it, while recursive declarations of modelled fields survive.
// local
fn xal_t9c_mts_fix(cands: HashMap<String, Val>, cur: HashMap<String, bool>, fuel: i64) -> HashMap<String, bool> {
    let nxt = xal_t9c_mts_round(map_keys(cur), cands, cur, HashMap::new());
    if ((nxt.len() == cur.len()) || (fuel <= 0)) {
        nxt
    } else {
        xal_t9c_mts_fix(cands, nxt, al_wrap((fuel - 1)))
    }
}

/// Seeds the fixpoint with every candidate name.
// local
fn xal_t9c_mts_seed(keys: Vec<String>, acc: HashMap<String, bool>) -> HashMap<String, bool> {
    if keys.is_none() {
        acc
    } else {
        xal_t9c_mts_seed(tail(keys), map_put(acc, head(keys), true))
    }
}

/// Keeps the declaration order of the modelled types, so monomorphization order stays deterministic.
// local
fn xal_t9c_mts_keep(order: Vec<String>, mts: HashMap<String, bool>, acc: Vec<String>) -> Vec<String> {
    if order.is_none() {
        reverse(acc)
    } else if mts.contains_key(head(order)) {
        xal_t9c_mts_keep(tail(order), mts, cons(head(order), acc))
    } else {
        xal_t9c_mts_keep(tail(order), mts, acc)
    }
}

/// Declared struct and data types this extractor models exactly, as a set and in declaration order.
// local
fn xal_t9c_mts(forms: Val) -> (Val, Val) {
    let cr = xal_t9c_mts_cands(forms, HashMap::new(), None);
    let mts = xal_t9c_mts_fix(head(cr), xal_t9c_mts_seed(tail(cr), HashMap::new()), xal_proper_list_len(tail(cr)));
    cons(mts, xal_t9c_mts_keep(tail(cr), mts, None))
}

/// Result types of the accessors and functional updaters one struct declaration generates.
// local
fn xal_t9c_sop_fields(nstr: String, nm: Val, fs: Val, tvmap: HashMap<String, Val>, mts: HashMap<String, bool>, acc: HashMap<String, Val>) -> HashMap<String, Val> {
    if fs.is_none() {
        acc
    } else {
        let fnm = string_downcase(head(head(fs)).to_string());
        let fty = xal_t9c_ty_of(nth(1, head(fs)), tvmap, mts);
        xal_t9c_sop_fields(nstr, nm, tail(fs), tvmap, mts, map_put((if fty.is_none() { acc } else { map_put(acc, concat(nstr, "-", fnm), fty) }), concat(nstr, "-with-", fnm), nstr))
    }
}

/// Result types of the operations one data variant generates: its constructor, predicate and accessors.
// local
fn xal_t9c_sop_var(nstr: String, v: Val, tvmap: HashMap<String, Val>, mts: HashMap<String, bool>, acc: HashMap<String, Val>) -> HashMap<String, Val> {
    if (symbolp(v) && (!v.is_none()) && (!(al_eq(v, true)))) {
        map_put(map_put(acc, string_downcase(v.to_string()), nstr), concat(string_downcase(v.to_string()), "-p"), "bool")
    } else {
        let vstr = string_downcase(head(v).to_string());
        xal_t9c_sop_vfields(vstr, xal_t9c_flat_fields(tail(v), None), tvmap, mts, map_put(map_put(acc, vstr, nstr), concat(vstr, "-p"), "bool"))
    }
}

/// Accessor result types of one data variant's fields.
// local
fn xal_t9c_sop_vfields(vstr: String, fs: Val, tvmap: HashMap<String, Val>, mts: HashMap<String, bool>, acc: HashMap<String, Val>) -> HashMap<String, Val> {
    if fs.is_none() {
        acc
    } else {
        let fnm = string_downcase(head(head(fs)).to_string());
        let fty = xal_t9c_ty_of(nth(1, head(fs)), tvmap, mts);
        xal_t9c_sop_vfields(vstr, tail(fs), tvmap, mts, (if fty.is_none() { acc } else { map_put(acc, concat(vstr, "-", fnm), fty) }))
    }
}

/// Result types of every operation the readable struct and data declarations generate, so a trait call on a
/// field read or on a freshly constructed record resolves at the type the compiler gives it.
// local
fn xal_t9c_sops(forms: Val, mts: HashMap<String, bool>, acc: HashMap<String, Val>) -> HashMap<String, Val> {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        let hn = xal_t9c_head(f);
        let nm = if (pairp(f) &&
                pairp(tail(f)) &&
                symbolp(head(tail(f))) &&
                (!head(tail(f)).is_none()) &&
                (!(al_eq(head(tail(f)), true)))) {
            head(tail(f))
        } else {
            None
        };
        let nstr = (if nm.is_none() { "" } else { string_downcase(nm.to_string()) });
        if nm.is_none() {
            xal_t9c_sops(tail(forms), mts, acc)
        } else if ((hn == "struct") || (hn == "defstruct")) {
            let r = xal_t9c_mts_sfields(tail(tail(f)), None);
            if head(r).is_none() {
                xal_t9c_sops(tail(forms), mts, acc)
            } else {
                xal_t9c_sops(tail(forms), mts, xal_t9c_sop_fields(nstr, nm, xal_t9c_flat_fields(tail(tail(f)), None), HashMap::new(), mts, map_put(map_put(acc, string_downcase(xal_struct_op_sym_make(nm).to_string()), nstr), concat(nstr, "-p"), "bool")))
            }
        } else if (hn == "data") {
            let r = xal_t9c_mts_dfields(tail(tail(f)), None);
            if head(r).is_none() {
                xal_t9c_sops(tail(forms), mts, acc)
            } else {
                xal_t9c_sops(tail(forms), mts, xal_t9c_sop_vars(nstr, tail(tail(f)), mts, map_put(acc, concat(nstr, "-p"), "bool")))
            }
        } else {
            xal_t9c_sops(tail(forms), mts, acc)
        }
    }
}

/// Walks every variant of one data declaration.
// local
fn xal_t9c_sop_vars(nstr: String, vars: Val, mts: HashMap<String, bool>, acc: HashMap<String, Val>) -> HashMap<String, Val> {
    if vars.is_none() {
        acc
    } else {
        xal_t9c_sop_vars(nstr, tail(vars), mts, xal_t9c_sop_var(nstr, head(vars), HashMap::new(), mts, acc))
    }
}

/// Declared parameters of every plain (non-parameterized) def and of the constructors, accessors and updaters the
/// readable struct and data declarations generate, one `(type . annotation)` pair per parameter (an untyped one is
/// `(nil . nil)`), so a generic body cannot pass a value of a caller type variable where one declares a concrete type.
// local
fn xal_t9c_psigs(forms: Val, mts: HashMap<String, bool>, acc: HashMap<String, Val>) -> HashMap<String, Val> {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        let hn = xal_t9c_head(f);
        let nm = if (pairp(f) &&
                pairp(tail(f)) &&
                symbolp(head(tail(f))) &&
                (!head(tail(f)).is_none()) &&
                (!(al_eq(head(tail(f)), true)))) {
            head(tail(f))
        } else {
            None
        };
        let nstr = (if nm.is_none() { "" } else { string_downcase(nm.to_string()) });
        if nm.is_none() {
            xal_t9c_psigs(tail(forms), mts, acc)
        } else if (((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) &&
            pairp(tail(tail(f)))) {
            xal_t9c_psigs(tail(forms), mts, map_put(acc, nstr, xal_t9c_psig_params(nth(2, f), mts, None)))
        } else if ((hn == "struct") || (hn == "defstruct")) {
            let fs = xal_t9c_flat_fields(tail(tail(f)), None);
            let self_ = cons(nstr, nm);
            xal_t9c_psigs(tail(forms), mts, xal_t9c_psig_sfields(nstr, self_, fs, mts, map_put(map_put(acc, concat("make-", nstr), xal_t9c_psig_params(fs, mts, None)), string_downcase(xal_struct_op_sym_make(nm).to_string()), xal_t9c_psig_params(fs, mts, None))))
        } else if (hn == "data") {
            xal_t9c_psigs(tail(forms), mts, xal_t9c_psig_vars(cons(nstr, nm), tail(tail(f)), mts, acc))
        } else {
            xal_t9c_psigs(tail(forms), mts, acc)
        }
    }
}

/// `(type . annotation)` pairs of one parameter or field list, in order.
// local
fn xal_t9c_psig_params(ps: Val, mts: HashMap<String, bool>, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        let p = head(ps);
        xal_t9c_psig_params(tail(ps), mts, cons(
            if (pairp(p) && pairp(tail(p)) && symbolp(head(p))) {
                cons(xal_t9c_ty_of(nth(1, p), HashMap::new(), mts), nth(1, p))
            } else {
                cons(None, None)
            },
            acc
        ))
    }
}

/// Accessor and updater parameters of one struct's fields: `<s>-<f>` takes the struct, `<s>-with-<f>` the struct and
/// the field's type.
// local
fn xal_t9c_psig_sfields(nstr: String, self_: Val, fs: Val, mts: HashMap<String, bool>, acc: HashMap<String, Val>) -> HashMap<String, Val> {
    if (!pairp(fs)) {
        acc
    } else {
        let fd = head(fs);
        let ok = (pairp(fd) && (pairp(tail(fd)) && (symbolp(head(fd)) && (!head(fd).is_none()))));
        let fnm = (if al_truthy(&(ok)) { string_downcase(head(fd).to_string()) } else { "" });
        xal_t9c_psig_sfields(nstr, self_, tail(fs), mts, if (!al_truthy(&(ok))) {
            acc
        } else {
            map_put(map_put(acc, concat(nstr, "-", fnm), vec![self_]), concat(nstr, "-with-", fnm), vec![self_, cons(xal_t9c_ty_of(nth(1, fd), HashMap::new(), mts), nth(1, fd))])
        })
    }
}

/// Constructor and accessor parameters of every variant of one data declaration: a variant constructor takes its
/// fields and a field accessor `<v>-<f>` the data type.
// local
fn xal_t9c_psig_vars(self_: Val, vars: Val, mts: HashMap<String, bool>, acc: HashMap<String, Val>) -> HashMap<String, Val> {
    if (!pairp(vars)) {
        acc
    } else {
        let v = head(vars);
        xal_t9c_psig_vars(self_, tail(vars), mts, if (pairp(v) && symbolp(head(v)) && (!head(v).is_none())) {
            {
                let vstr = string_downcase(head(v).to_string());
                let fs = xal_t9c_flat_fields(tail(v), None);
                xal_t9c_psig_vfields(vstr, self_, fs, map_put(acc, vstr, xal_t9c_psig_params(fs, mts, None)))
            }
        } else {
            acc
        })
    }
}

/// Field accessor parameters `<v>-<f>` of one data variant.
// local
fn xal_t9c_psig_vfields(vstr: String, self_: Val, fs: Val, acc: HashMap<String, Val>) -> HashMap<String, Val> {
    if (!pairp(fs)) {
        acc
    } else {
        xal_t9c_psig_vfields(vstr, self_, tail(fs), if (pairp(head(fs)) && symbolp(head(head(fs))) && (!head(head(fs)).is_none())) {
            map_put(acc, concat(vstr, "-", string_downcase(head(head(fs)).to_string())), vec![self_])
        } else {
            acc
        })
    }
}

/// Carries the declaration-generated operation types into the return-type table, never over a type a
/// definition of the same name already supplied.
// local
fn xal_t9c_defret_sops(keys: Vec<String>, sops: HashMap<String, Val>, acc: HashMap<String, Val>) -> HashMap<String, Val> {
    if keys.is_none() {
        acc
    } else {
        xal_t9c_defret_sops(tail(keys), sops, if (al_map_get_or(acc, head(keys), None)).is_none() {
            map_put(acc, head(keys), sops.get(head(keys)))
        } else {
            acc
        })
    }
}

/// Collects all binder names from a parameter or `bind` list so shadowing checks can reject colliding locals.
// local
fn xal_t9c_binder_names(ps: Val, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        let p = head(ps);
        xal_t9c_binder_names(tail(ps), (if (pairp(p) && symbolp(head(p)) && (!head(p).is_none())) { cons(head(p), acc) } else { (if (symbolp(p) && (!p.is_none())) { cons(p, acc) } else { acc }) }))
    }
}

/// Collects every symbol in a pattern tree so `match` arms cannot shadow trait methods or constrained generics.
// local
fn xal_t9c_pat_names(stk: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if stk.is_none() {
        acc
    } else if (symbolp(head(stk)) && (!head(stk).is_none())) {
        xal_t9c_pat_names(tail(stk), cons(head(stk), acc))
    } else if pairp(head(stk)) {
        xal_t9c_pat_names(cons(caar(stk), cons(cdar(stk), tail(stk))), acc)
    } else {
        xal_t9c_pat_names(tail(stk), acc)
    }
}

/// Refuses any local binder that shadows a trait method or constrained generic name, preventing silent mis-dispatch
/// into an impl when runtime calls would resolve to the local binding instead.
// local
fn xal_t9c_check_shadow(names: Vec<Val>, ctx: Vec<Val>) -> XalRespair {
    if names.is_none() {
        cons(true, true)
    } else {
        let nm = head(names);
        if (!(symbolp(nm) && (!nm.is_none()))) {
            xal_t9c_check_shadow(tail(names), ctx)
        } else {
            let low = string_downcase(nm.to_string());
            if (al_at(ctx, 0)).contains_key(low) {
                cons(None, concat("Trait error: binder ", low, " may not shadow trait method ", low))
            } else if (al_at(ctx, 3)).contains_key(low) {
                cons(None, concat("Trait error: binder ", low, " may not shadow constrained generic ", low))
            } else {
                xal_t9c_check_shadow(tail(names), ctx)
            }
        }
    }
}

/// Clears every symbol a pattern or binder list can bind: this pass types only a def's own parameters and
/// `let` binders, so a shadowed name must lose its declared type rather than keep a stale one.
// local
fn xal_t9c_clear_pat(stk: Vec<Val>, env: HashMap<String, Val>) -> HashMap<String, Val> {
    if stk.is_none() {
        env
    } else if (symbolp(head(stk)) && (!head(stk).is_none())) {
        xal_t9c_clear_pat(tail(stk), map_put(env, string_downcase(head(stk).to_string()), None))
    } else if pairp(head(stk)) {
        xal_t9c_clear_pat(cons(caar(stk), cons(cdar(stk), tail(stk))), env)
    } else {
        xal_t9c_clear_pat(tail(stk), env)
    }
}

/// Seeds a def body's static type environment from its typed or refined parameters; untyped ones stay unknown.
// local
fn xal_t9c_param_env(ps: Val, tvmap: HashMap<String, Val>, mts: HashMap<String, bool>, env: HashMap<String, Val>) -> HashMap<String, Val> {
    if (!pairp(ps)) {
        env
    } else {
        let p = head(ps);
        if (pairp(p) &&
            al_truthy(&(xal_proper_list_p(p))) &&
            al_truthy(&({
                let n = xal_proper_list_len(p);
                ((n == 2) || (n == 3))
            })) &&
            symbolp(head(p)) &&
            (!head(p).is_none())) {
            xal_t9c_param_env(tail(ps), tvmap, mts, map_put(env, string_downcase(head(p).to_string()), xal_t9c_ty_of(nth(1, p), tvmap, mts)))
        } else if (symbolp(p) && (!p.is_none())) {
            xal_t9c_param_env(tail(ps), tvmap, mts, map_put(env, string_downcase(p.to_string()), None))
        } else {
            xal_t9c_param_env(tail(ps), tvmap, mts, env)
        }
    }
}

/// Rewrites a call's arguments, returning the rewritten list together with their inferred static types.
// local
fn xal_t9c_rw_args(xs: Val, env: HashMap<String, Val>, ctx: Vec<Val>, aacc: Vec<Val>, tacc: Vec<Val>) -> XalRespair {
    if (!pairp(xs)) {
        cons(true, vec![reverse(aacc), reverse(tacc)])
    } else {
        xal_let_ok(
            (r(xal_t9c_rw(head(xs), env, ctx)))(),
            xal_t9c_rw_args(tail(xs), env, ctx, cons(al_at(r, 0), aacc), cons(al_at(r, 1), tacc))
        )
    }
}

/// Rewrites every expression of a form list under one environment, preserving order and any dotted tail.
// local
fn xal_t9c_rw_list(xs: Val, env: HashMap<String, Val>, ctx: Vec<Val>, acc: Vec<Val>) -> XalRespair {
    if xs.is_none() {
        cons(true, reverse(acc))
    } else if (!pairp(xs)) {
        cons(true, xal_rev_append(acc, xs))
    } else {
        xal_let_ok(
            (r(xal_t9c_rw(head(xs), env, ctx)))(),
            xal_t9c_rw_list(tail(xs), env, ctx, cons(al_at(r, 0), acc))
        )
    }
}

/// True when every inferred argument type in `tys` is `"i64"`.
// local
fn xal_t9c_all_i64_tys_p(tys: Vec<Val>) -> bool {
    if tys.is_none() {
        true
    } else if (!(head(tys) == "i64")) {
        None
    } else {
        xal_t9c_all_i64_tys_p(tail(tys))
    }
}

/// Infers the static result type of a plain call to a total builtin or declared def, returning nil when unknown.
/// `string-length` and `char-code` stay unknown: the compiler's resolver does not type them as receivers either. Inside
/// a generic body (`'check` mode), operand-typed builtins (`fx*`, `<`/`>`/`<=`/`>=`, `cat`/`string-append`) and plain
/// defs or struct/data ops with non-`any` parameters stay unknown if any required operand has unknown type, since that
/// operand may hide a caller type variable (for example `(car (list x))`) that the compiler rejects there.
// local
fn xal_t9c_plain_ret_ty(hn: String, atys: Vec<Val>, ctx: Vec<Val>) -> Val {
    let dr = al_map_get_or(al_at(ctx, 4), hn, None);
    let chk = al_eq(al_at(ctx, 6), sym("check"));
    if (!dr.is_none()) {
        if (al_truthy(&(chk)) &&
            (al_at(ctx, 8)).contains_key(hn) &&
            (!(al_truthy(&(xal_t9c_psig_all_known_p((al_at(ctx, 8)).get(hn), atys)))))) {
            None
        } else {
            dr
        }
    } else if ((hn == "car") && (xal_proper_list_len(atys) == 1)) {
        xal_t9c_car_ty(head(atys))
    } else if ((hn == "cdr") && (xal_proper_list_len(atys) == 1)) {
        xal_t9c_cdr_ty(head(atys))
    } else if (((hn == "at") || (hn == "vec-ref")) && (xal_proper_list_len(atys) == 2)) {
        xal_t9c_vec_elem_ty(head(atys))
    } else if ((hn == "fx+") ||
        (hn == "fx-") ||
        (hn == "fx*") ||
        (hn == "fxand") ||
        (hn == "fxor") ||
        (hn == "fxxor") ||
        (hn == "fxshl") ||
        (hn == "fxshr") ||
        (hn == "fxmulhi")) {
        if (al_truthy(&(chk)) && (!al_truthy(&(xal_t9c_all_known_p(atys))))) {
            None
        } else {
            "i64"
        }
    } else if (hn == "len") {
        "i64"
    } else if (((hn == "+") || (hn == "-") || (hn == "*")) &&
        pairp(atys) &&
        al_truthy(&(xal_t9c_all_i64_tys_p(atys)))) {
        "i64"
    } else if ((hn == "not") || (hn == "null") || (hn == "=") || (hn == "equal") || (hn == "eq")) {
        "bool"
    } else if ((hn == "<") ||
        (hn == ">") ||
        (hn == "<=") ||
        (hn == ">=") ||
        (hn == "fx=") ||
        (hn == "fx<") ||
        (hn == "fx>") ||
        (hn == "fx<=") ||
        (hn == "fx>=")) {
        if (al_truthy(&(chk)) && (!al_truthy(&(xal_t9c_all_known_p(atys))))) {
            None
        } else {
            "bool"
        }
    } else if (hn == "str") {
        "str"
    } else if ((hn == "cat") || (hn == "string-append")) {
        if (al_truthy(&(chk)) && (!al_truthy(&(xal_t9c_all_known_p(atys))))) {
            None
        } else {
            "str"
        }
    } else if ((hn == "if") && (xal_proper_list_len(atys) == 3)) {
        xal_t9c_join_ty(nth(1, atys), nth(2, atys))
    } else if ((hn == "progn") && pairp(atys)) {
        nth(al_wrap((xal_proper_list_len(atys) - 1)), atys)
    } else if (hn == "list") {
        xal_t9c_lit_ty("list-lit", atys)
    } else if (hn == "vec") {
        xal_t9c_lit_ty("vec-lit", atys)
    } else if ((hn == "cons") && (xal_proper_list_len(atys) == 2)) {
        xal_t9c_cons_lit_ty(head(atys), nth(1, atys))
    } else if ((hn == "reverse") && (xal_proper_list_len(atys) == 1)) {
        xal_t9c_as_lit_ty("list", head(atys))
    } else if ((hn == "append") && pairp(atys)) {
        xal_t9c_append_lit_ty(atys, vec!["list-lit"])
    } else {
        None
    }
}

/// True when no inferred type in `tys` is unknown.
// local
fn xal_t9c_all_known_p(tys: Vec<Val>) -> bool {
    if tys.is_none() {
        true
    } else if head(tys).is_none() {
        None
    } else {
        xal_t9c_all_known_p(tail(tys))
    }
}

/// Type of an `if` whose branches have types `t1` and `t2`: their common type, or the literal form of a list or
/// vector both branches are (a declared `(list T)` joins a `(list ...)` literal of T, or nil, as `("list-lit" T)`).
// local
fn xal_t9c_join_ty(t1: Val, t2: Val) -> Val {
    if ((!t1.is_none()) && (t1 == t2)) {
        t1
    } else if (t1.is_none() || t2.is_none()) {
        None
    } else {
        let l1 = xal_t9c_as_lit_ty("list", t1);
        let l2 = xal_t9c_as_lit_ty("list", t2);
        let v1 = xal_t9c_as_lit_ty("vec", t1);
        let v2 = xal_t9c_as_lit_ty("vec", t2);
        if ((!l1.is_none()) && (!l2.is_none())) {
            xal_t9c_meet_lit_ty(l1, l2)
        } else if ((!v1.is_none()) && (!v2.is_none())) {
            xal_t9c_meet_lit_ty(v1, v2)
        } else {
            None
        }
    }
}

/// Literal form `("list-lit" ...)` (or `("vec-lit" ...)` for `kind` "vec") of a declared or literal container type of
/// that kind, else nil.
// local
fn xal_t9c_as_lit_ty(kind: String, ty: Val) -> Val {
    let h = xal_t9c_cty_head(ty);
    let lit = concat(kind, "-lit");
    if (h == lit) {
        ty
    } else if ((h == kind) && (xal_proper_list_len(ty) == 2)) {
        vec![lit, nth(1, ty)]
    } else {
        None
    }
}

/// Common literal type of two literal container types of one kind: an empty literal takes the other's element type,
/// equal element types are kept, and different ones are unknown.
// local
fn xal_t9c_meet_lit_ty(a: Val, b: Val) -> Val {
    if tail(a).is_none() {
        b
    } else if tail(b).is_none() {
        a
    } else if (nth(1, a) == nth(1, b)) {
        a
    } else {
        None
    }
}

/// Type of `(append l ...)`: the literal list type every argument shares, or nil when one is not a list of the
/// common element type.
// local
fn xal_t9c_append_lit_ty(tys: Vec<Val>, acc: Val) -> Val {
    if tys.is_none() {
        acc
    } else {
        let l = xal_t9c_as_lit_ty("list", head(tys));
        if l.is_none() {
            None
        } else {
            let m = xal_t9c_meet_lit_ty(acc, l);
            if m.is_none() {
                None
            } else {
                xal_t9c_append_lit_ty(tail(tys), m)
            }
        }
    }
}

/// Literal container type `(head T)` when every element type is the one named type T, `(head)` when there are no
/// elements, else nil (unknown).
// local
fn xal_t9c_lit_ty(head_2: String, atys: Vec<Val>) -> Val {
    if atys.is_none() {
        vec![head_2]
    } else if (stringp(head(atys)) && al_truthy(&(xal_t9c_all_ty_p(tail(atys), head(atys))))) {
        vec![head_2, head(atys)]
    } else {
        None
    }
}

/// True when every type in `tys` is the named type `ty`.
// local
fn xal_t9c_all_ty_p(tys: Vec<Val>, ty: String) -> bool {
    if tys.is_none() {
        true
    } else if (!(head(tys) == ty)) {
        None
    } else {
        xal_t9c_all_ty_p(tail(tys), ty)
    }
}

/// Type of `(cons e l)`: a literal list of e's named type when l is a list (literal or declared) of that type or the
/// empty literal, a literal pair `("pair-lit" E L)` when l has a known non-list type, else nil (unknown).
// local
fn xal_t9c_cons_lit_ty(ety: Val, lty: Val) -> Val {
    let h = xal_t9c_cty_head(lty);
    if (ety.is_none() || lty.is_none()) {
        None
    } else if ((h == "list") || (h == "list-lit")) {
        if (!stringp(ety)) {
            None
        } else if ((h == "list-lit") && tail(lty).is_none()) {
            vec!["list-lit", ety]
        } else if (nth(1, lty) == ety) {
            vec!["list-lit", ety]
        } else {
            None
        }
    } else {
        vec!["pair-lit", ety, lty]
    }
}

/// Collects def parameters whose static type is a runtime-guarded non-callable scalar (`i64` or `str`; never `bool`,
/// container elements, or local bindings), used solely to restrict `xal-t9c-fold-functionp-p` to sound cases.
// local
fn xal_t9c_guarded_params(ps: Val, tvmap: HashMap<String, Val>, mts: HashMap<String, bool>, acc: HashMap<String, bool>) -> HashMap<String, bool> {
    if (!pairp(ps)) {
        acc
    } else {
        let p = head(ps);
        if (pairp(p) &&
            al_truthy(&(xal_proper_list_p(p))) &&
            al_truthy(&({
                let n = xal_proper_list_len(p);
                ((n == 2) || (n == 3))
            })) &&
            symbolp(head(p)) &&
            (!head(p).is_none())) {
            let ty = xal_t9c_ty_of(nth(1, p), tvmap, mts);
            xal_t9c_guarded_params(tail(ps), tvmap, mts, if ((ty == "i64") || (ty == "str")) {
                map_put(acc, string_downcase(head(p).to_string()), true)
            } else {
                acc
            })
        } else {
            xal_t9c_guarded_params(tail(ps), tvmap, mts, acc)
        }
    }
}

/// True when any top-level, module, or progn declaration introduces a macro or name matching `target`.
// local
fn xal_t9c_macro_or_progn_defines_p(forms: Val, target: String) -> bool {
    if (!pairp(forms)) {
        None
    } else {
        let f = head(forms);
        let hn = xal_t9c_head(f);
        let hdr = (if (pairp(f) && pairp(tail(f))) { head(tail(f)) } else { None });
        let nm = (if (symbolp(hdr) && (!hdr.is_none()) && (!(al_eq(hdr, true)))) { hdr } else { (if (pairp(hdr) && symbolp(head(hdr)) && (!head(hdr).is_none())) { head(hdr) } else { None }) });
        if ((hn == "defmacro") && (!nm.is_none()) && (string_downcase(nm.to_string()) == target)) {
            true
        } else if (hn == "module") {
            al_or(
                xal_t9c_macro_or_progn_defines_p(tail(tail(f)), target),
                || xal_t9c_macro_or_progn_defines_p(tail(forms), target)
            )
        } else if (hn == "progn") {
            let pr = xal_t9c_decl_names(tail(f), HashMap::new());
            if head(pr).is_none() {
                true
            } else {
                if tail(pr).contains_key(target) {
                    true
                } else {
                    al_or(
                        xal_t9c_macro_or_progn_defines_p(tail(f), target),
                        || xal_t9c_macro_or_progn_defines_p(tail(forms), target)
                    )
                }
            }
        } else {
            xal_t9c_macro_or_progn_defines_p(tail(forms), target)
        }
    }
}

/// Replaces slot 10 (the runtime-guarded scalar parameter set) in T9C rewrite context `ctx`.
// local
fn xal_t9c_with_guarded(ctx: Vec<Val>, gp: HashMap<String, bool>) -> Vec<Val> {
    vec![
        al_at(ctx, 0),
        al_at(ctx, 1),
        al_at(ctx, 2),
        al_at(ctx, 3),
        al_at(ctx, 4),
        al_at(ctx, 5),
        al_at(ctx, 6),
        al_at(ctx, 7),
        al_at(ctx, 8),
        al_at(ctx, 9),
        gp,
        al_at(ctx, 11)
    ]
}

/// Deletes every symbol name in `names` from guarded-parameter map `gp`.
// local
fn xal_t9c_del_guarded(names: Vec<Val>, gp: HashMap<String, bool>) -> HashMap<String, bool> {
    if (names.is_none() || (gp.len() == 0)) {
        gp
    } else {
        let nm = head(names);
        xal_t9c_del_guarded(tail(names), if (symbolp(nm) && (!nm.is_none())) {
            map_del(gp, string_downcase(nm.to_string()))
        } else {
            gp
        })
    }
}

/// Drops shadowed binder names from slot 10 of `ctx`, returning `ctx` unchanged in O(1) when no guarded params remain.
// local
fn xal_t9c_drop_guarded(names: Vec<Val>, ctx: Vec<Val>) -> Vec<Val> {
    let gp = al_at(ctx, 10);
    if (names.is_none() || (gp.len() == 0)) {
        ctx
    } else {
        xal_t9c_with_guarded(ctx, xal_t9c_del_guarded(names, gp))
    }
}

/// Folds functionp only when unshadowed globally and locally on a runtime-guarded scalar def parameter (`i64` or `str`).
// local
fn xal_t9c_fold_functionp_p(hn: String, args: Val, arg_types: Vec<Val>, env: HashMap<String, Val>, ctx: Vec<Val>) -> bool {
    if al_eq(al_at(ctx, 6), sym("rw")) {
        if al_truthy(&(al_at(ctx, 11))) {
            (
                (hn == "functionp") &&
                (
                    (!env.contains_key(hn)) &&
                    (
                        (!((al_at(ctx, 8)).contains_key(hn))) &&
                        (
                            pairp(args) &&
                            (
                                tail(args).is_none() &&
                                (
                                    symbolp(head(args)) &&
                                    (
                                        (!head(args).is_none()) &&
                                        (al_at(ctx, 10)).contains_key(string_downcase(head(args).to_string()))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Rewrites an ordinary call or special form, inferring concrete scalar types from known defs, `if`, and total builtins.
/// Inside a generic body (`'check` mode) a named call's arguments are first checked by `xal-t9c-check-plain-args`.
// local
fn xal_t9c_rw_plain(e: Val, hn: String, env: HashMap<String, Val>, ctx: Vec<Val>) -> XalRespair {
    xal_let_ok(
        (hr((if symbolp(head(e)) { cons(true, vec![head(e), None]) } else { xal_t9c_rw(head(e), env, ctx) })))(
            ar(xal_t9c_rw_args(tail(e), env, ctx, None, None)),
            _ck(
                if (al_eq(al_at(ctx, 6), sym("check")) && symbolp(head(e)) && (!env.contains_key(hn))) {
                    xal_t9c_check_plain_args(hn, al_at(ar, 1), ctx)
                } else {
                    cons(true, true)
                }
            )
        ),
        if al_truthy(&(xal_t9c_fold_functionp_p(hn, al_at(ar, 0), al_at(ar, 1), env, ctx))) {
            cons(true, vec![None, "bool"])
        } else {
            cons(true, vec![cons(al_at(hr, 0), al_at(ar, 0)), xal_t9c_plain_ret_ty(hn, al_at(ar, 1), ctx)])
        }
    )
}

