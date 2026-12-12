// [Alien pure view (rust) | 214 fns, 0 structs | 0 effectful]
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

/// ---- flow analysis: which quasiquote nodes / quoted symbols of a module's macros (and of the helper functions
/// whose result reaches a macro result) can become part of an expansion ----
/// fl is t when the value of the expression may reach the macro result (the default for anything the analysis does
/// not positively know to be consumed as data). The only constructs that stop the flow are listed in
/// xae-mfl-consume-p (comparisons, predicates, arithmetic, string builders), conditions of if/cond, case keys and
/// the key/probe arguments of lookups (assoc/member/map-get/get). acc collects the nodes (pairs) that are
/// templates and, as strings, the names of variables and functions that were seen in a flowing position (fv, the
/// set of those names from the previous pass, makes let-bound variables and helper results flow: fixpoint).
/// Identifies data-consuming primitives (comparisons, predicates, math, string builders) that halt template flow.
pub fn xae_mfl_consume_p(hn: Val) -> Val {
    (
        (hn == "equal") ||
        (
            (hn == "eq") ||
            (
                (hn == "null") ||
                (
                    (hn == "not") ||
                    (
                        (hn == "pairp") ||
                        (
                            (hn == "symbolp") ||
                            (
                                (hn == "numberp") ||
                                (
                                    (hn == "stringp") ||
                                    (
                                        (hn == "atom") ||
                                        (
                                            (hn == "length") ||
                                            (
                                                (hn == "len") ||
                                                (
                                                    (hn == "has") ||
                                                    (
                                                        (hn == "map-has") ||
                                                        (
                                                            (hn == "str") ||
                                                            (
                                                                (hn == "cat") ||
                                                                (
                                                                    (hn == "format-sexp") ||
                                                                    (
                                                                        (hn == "error") ||
                                                                        (
                                                                            (hn == "=") ||
                                                                            (
                                                                                (hn == "<") ||
                                                                                (
                                                                                    (hn == ">") ||
                                                                                    (
                                                                                        (hn == "<=") ||
                                                                                        (
                                                                                            (hn == ">=") ||
                                                                                            (
                                                                                                (hn == "+") ||
                                                                                                (
                                                                                                    (hn == "-") ||
                                                                                                    (
                                                                                                        (hn == "*") ||
                                                                                                        (
                                                                                                            (hn == "/") ||
                                                                                                            (
                                                                                                                (hn == "mod") ||
                                                                                                                (
                                                                                                                    (hn == "fx=") ||
                                                                                                                    (
                                                                                                                        (hn == "fx<") ||
                                                                                                                        ((hn == "fx>") || ((hn == "fx<=") || ((hn == "fx>=") || ((hn == "fx+") || (hn == "fx-")))))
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

/// results are (parts of) their arguments: the arguments flow when the call's value does
pub fn xae_mfl_derive_p(hn: Val) -> Val {
    (
        (hn == "car") ||
        (
            (hn == "cdr") ||
            (
                (hn == "cadr") ||
                (
                    (hn == "cddr") ||
                    (
                        (hn == "caar") ||
                        (
                            (hn == "nth") ||
                            (
                                (hn == "first") ||
                                ((hn == "second") || ((hn == "third") || ((hn == "rest") || (hn == "last"))))
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Recognizes lookup primitives (assoc, member, map-get, get) whose quoted probe keys are data, not templates.
pub fn xae_mfl_lookup_p(hn: Val) -> Val {
    ((hn == "assoc") || ((hn == "member") || ((hn == "map-get") || (hn == "get"))))
}

/// Pointer-identity membership test used to recognize flow-tagged AST template nodes without structural equality.
pub fn xae_mfl_memq<A>(x: A, xs: Vec<A>) -> bool {
    if xs.is_none() {
        None
    } else if al_eq(x, head(xs)) {
        true
    } else {
        xae_mfl_memq(x, tail(xs))
    }
}

/// Checks whether a symbol's lowercase name is in the set of flowing variable/helper names.
pub fn xae_mfl_name_in_p(v: Val, fv: Val) -> Val {
    (symbolp(v) && ((!v.is_none()) && (!fv.get(string_downcase(v.to_string())).is_none())))
}

/// Checks whether any variable in a bind/mv-let target list (bare or typed pair) is in the flowing-names set.
pub fn xae_mfl_names_in_p(vs: Val, fv: Val) -> Val {
    if pairp(vs).is_none() {
        None
    } else if al_truthy(&(xae_mfl_name_in_p((if pairp(head(vs)) { head(head(vs)) } else { head(vs) }), fv))) {
        true
    } else {
        xae_mfl_names_in_p(tail(vs), fv)
    }
}

/// Recognizes (quote ...) AST nodes during macro template flow analysis.
pub fn xae_mfl_quote_form_p(x: Val) -> Val {
    (
        pairp(x) &&
        (symbolp(head(x)) && ((string_downcase(head(x).to_string()) == "quote") && pairp(tail(x))))
    )
}

/// Recognizes quoted def/defun/def-/defun-local/defmacro keywords so emitted definition names stay use-site local.
pub fn xae_mfl_definer_quote_p(x: Val) -> Val {
    if al_truthy(&(xae_mfl_quote_form_p(x))) {
        if symbolp(nth(1, x)) {
            {
                let s = string_downcase((nth(1, x)).to_string());
                (
                    (s == "def") ||
                    ((s == "defun") || ((s == "def-") || ((s == "defun-local") || (s == "defmacro"))))
                )
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Mutual-recursion helper dispatching sub-expression flow analysis to xae-mfl-expr.
pub fn xae_mfl_sub(e: Val, fl: Val, fv: Val, acc: Val) -> Val {
    xae_mfl_expr(e, fl, fv, acc)
}

/// Runs flow analysis across every expression in a list with a uniform flowing flag.
pub fn xae_mfl_list(xs: Val, fl: Val, fv: Val, acc: Val) -> Val {
    if pairp(xs) {
        xae_mfl_list(tail(xs), fl, fv, xae_mfl_sub(head(xs), fl, fv, acc))
    } else {
        acc
    }
}

/// lookup arguments: quoted probes are only compared, the other arguments (the table) flow with the call
/// a table that is itself computed (a call) and probed with a quoted key is data: its quoted keys must keep matching the
/// plain probe, so it is not a template and the helpers building it keep their run-time values
/// Recognizes non-quote call expressions when detecting computed lookup tables probed by quoted keys.
pub fn xae_mfl_call_form_p(x: Val) -> Val {
    (pairp(x) && (symbolp(head(x)) && (!al_truthy(&(xae_mfl_quote_form_p(x))))))
}

/// Checks whether any argument to a lookup call is a quoted probe literal.
pub fn xae_mfl_any_quote_p(xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xae_mfl_quote_form_p(head(xs)))) {
        true
    } else {
        xae_mfl_any_quote_p(tail(xs))
    }
}

/// Analyzes lookup arguments so quoted probes and computed tables probed by quoted keys do not flow as templates.
pub fn xae_mfl_lookup_args_in(xs: Val, fl: Val, qp: Val, fv: Val, acc: Val) -> Val {
    if pairp(xs) {
        xae_mfl_lookup_args_in(tail(xs), fl, qp, fv, xae_mfl_sub(head(xs), if al_truthy(&(fl)) {
            (
                (!al_truthy(&(xae_mfl_quote_form_p(head(xs))))) &&
                (!(al_truthy(&(qp)) && al_truthy(&(xae_mfl_call_form_p(head(xs))))))
            )
        } else {
            None
        }, fv, acc))
    } else {
        acc
    }
}

/// Entry wrapper analyzing assoc/member/map-get/get arguments for data-vs-template flow.
pub fn xae_mfl_lookup_args(xs: Val, fl: Val, fv: Val, acc: Val) -> Val {
    xae_mfl_lookup_args_in(xs, fl, xae_mfl_any_quote_p(xs), fv, acc)
}

/// (list 'def 'name ...) builds a definition: the quoted name belongs to the use site
pub fn xae_mfl_list_args(xs: Val, fv: Val, acc: Val) -> Val {
    if (pairp(xs) && al_truthy(&(xae_mfl_definer_quote_p(head(xs)))) && pairp(tail(xs))) {
        xae_mfl_list(tail(tail(xs)), true, fv, xae_mfl_sub(nth(1, xs), (!(al_truthy(&(xae_mfl_quote_form_p(nth(1, xs)))))), fv, acc))
    } else {
        xae_mfl_list(xs, true, fv, acc)
    }
}

/// Pushes elements of a quasiquoted vector onto the macro-hygiene flow worklist at the same nesting depth.
pub fn xae_mfl_push_vec(v: Val, i: Val, depth: Val, stk: Val) -> Val {
    if (i < 0) {
        stk
    } else {
        xae_mfl_push_vec(v, al_wrap((i - 1)), depth, cons(cons(al_at(v, i), depth), stk))
    }
}

/// Iterative quasiquote walker that propagates flow into depth-0 unquote holes except under quoted holes ',x.
pub fn xae_mfl_qq_loop(stk: Val, fl: Val, fv: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let top = head(stk);
        let q = head(top);
        let depth = tail(top);
        let rem = tail(stk);
        if vecp(q) {
            xae_mfl_qq_loop(xae_mfl_push_vec(q, al_wrap((q.len() - 1)), depth, rem), fl, fv, acc)
        } else if pairp(q).is_none() {
            xae_mfl_qq_loop(rem, fl, fv, acc)
        } else {
            let hd = head(q);
            let tl = tail(q);
            if (symbolp(hd) &&
                ((string_downcase(hd.to_string()) == "unquote") ||
                    (string_downcase(hd.to_string()) == "unquote-splicing")) &&
                pairp(tl) &&
                tail(tl).is_none()) {
                if (depth == 0) {
                    xae_mfl_qq_loop(rem, fl, fv, xae_mfl_sub(head(tl), fl, fv, acc))
                } else {
                    xae_mfl_qq_loop(cons(cons(head(tl), (depth - 1)), rem), fl, fv, acc)
                }
            } else if (symbolp(hd) &&
                (string_downcase(hd.to_string()) == "quasiquote") &&
                pairp(tl) &&
                tail(tl).is_none()) {
                xae_mfl_qq_loop(cons(cons(head(tl), (depth + 1)), rem), fl, fv, acc)
            } else if (symbolp(hd) &&
                (string_downcase(hd.to_string()) == "quote") &&
                (depth == 0) &&
                pairp(tl) &&
                tail(tl).is_none() &&
                al_truthy(&(xae_mtp_hole_p(head(tl))))) {
                xae_mfl_qq_loop(rem, fl, fv, xae_mfl_sub(nth(1, head(tl)), None, fv, acc))
            } else {
                xae_mfl_qq_loop(cons(cons(hd, depth), cons(cons(tl, depth), rem)), fl, fv, acc)
            }
        }
    }
}

/// Analyzes cond clauses treating tests as non-flowing conditions and trailing bodies as flowing with the cond.
pub fn xae_mfl_clauses(cls: Val, fl: Val, fv: Val, acc: Val) -> Val {
    if pairp(cls).is_none() {
        acc
    } else {
        let cl = head(cls);
        xae_mfl_clauses(tail(cls), fl, fv, (if pairp(cl).is_none() { acc } else { (if pairp(tail(cl)).is_none() { xae_mfl_sub(head(cl), fl, fv, acc) } else { xae_mfl_list(tail(cl), fl, fv, xae_mfl_sub(head(cl), None, fv, acc)) }) }))
    }
}

/// Analyzes case/match/recv-match arm bodies while ignoring pattern/key heads.
pub fn xae_mfl_body_clauses(cls: Val, fl: Val, fv: Val, acc: Val) -> Val {
    if pairp(cls).is_none() {
        acc
    } else {
        let cl = head(cls);
        xae_mfl_body_clauses(tail(cls), fl, fv, (if pairp(cl) { xae_mfl_list(tail(cl), fl, fv, acc) } else { acc }))
    }
}

/// Propagates flow to a let binding's initializer only if the bound variable itself is in the flowing-names set.
pub fn xae_mfl_let_bnds(bnds: Val, fv: Val, acc: Val) -> Val {
    if pairp(bnds).is_none() {
        acc
    } else {
        let b = head(bnds);
        xae_mfl_let_bnds(tail(bnds), fv, if (pairp(b) && pairp(tail(b))) {
            xae_mfl_sub(nth(1, b), xae_mfl_name_in_p((if pairp(head(b)) { head(head(b)) } else { head(b) }), fv), fv, acc)
        } else {
            acc
        })
    }
}

/// Records flowing call nodes/callee names and routes argument flow according to consume/derive/lookup/list rules.
pub fn xae_mfl_call(e: Val, hd: Val, hn: Val, tl: Val, fl: Val, fv: Val, acc: Val) -> Val {
    let acc1 = (if (al_truthy(&(fl)) && (!hd.is_none())) { cons(e, cons(hn, acc)) } else { acc });
    if al_truthy(&(xae_mfl_consume_p(hn))) {
        xae_mfl_list(tl, None, fv, acc1)
    } else if al_truthy(&(xae_mfl_derive_p(hn))) {
        xae_mfl_list(tl, fl, fv, acc1)
    } else if al_truthy(&(xae_mfl_lookup_p(hn))) {
        xae_mfl_lookup_args(tl, fl, fv, acc1)
    } else if ((hn == "map-get-or") || (hn == "get-or")) {
        if (pairp(tl) && pairp(tail(tl))) {
            let acc2 = xae_mfl_lookup_args(vec![head(tl), head(tail(tl))], fl, fv, acc1);
            xae_mfl_list(tail(tail(tl)), fl, fv, acc2)
        } else {
            xae_mfl_list(tl, fl, fv, acc1)
        }
    } else if (hn == "list") {
        xae_mfl_list_args(tl, fv, acc1)
    } else {
        xae_mfl_list(tl, true, fv, acc1)
    }
}

/// Core flow-analysis visitor collecting quasiquote/quoted-symbol template nodes and flowing variable/helper names.
pub fn xae_mfl_expr(e: Val, fl: Val, fv: Val, acc: Val) -> Val {
    if symbolp(e) {
        if (al_truthy(&(fl)) && (!e.is_none())) {
            cons(string_downcase(e.to_string()), acc)
        } else {
            acc
        }
    } else if pairp(e).is_none() {
        acc
    } else {
        let hd = head(e);
        let tl = tail(e);
        if symbolp(hd).is_none() {
            xae_mfl_list(e, true, fv, acc)
        } else {
            let hn = string_downcase(hd.to_string());
            if (hn == "__xa_vec_lit") {
                acc
            } else if (hn == "quote") {
                if (al_truthy(&(fl)) && pairp(tl) && symbolp(head(tl)) && (!head(tl).is_none())) {
                    cons(e, acc)
                } else {
                    acc
                }
            } else if (hn == "quasiquote") {
                if (pairp(tl) && tail(tl).is_none()) {
                    xae_mfl_qq_loop(vec![cons(head(tl), 0)], fl, fv, (if al_truthy(&(fl)) { cons(e, acc) } else { acc }))
                } else {
                    acc
                }
            } else if (hn == "if") {
                if pairp(tl) {
                    xae_mfl_list(tail(tl), fl, fv, xae_mfl_sub(head(tl), None, fv, acc))
                } else {
                    acc
                }
            } else if (hn == "cond") {
                xae_mfl_clauses(tl, fl, fv, acc)
            } else if ((hn == "let") || (hn == "let*") || (hn == "par-let")) {
                if pairp(tl) {
                    xae_mfl_list(tail(tl), fl, fv, xae_mfl_let_bnds(head(tl), fv, acc))
                } else {
                    acc
                }
            } else if ((hn == "bind") || (hn == "mv-let")) {
                if (pairp(tl) && pairp(tail(tl))) {
                    xae_mfl_list(tail(tail(tl)), fl, fv, xae_mfl_sub(nth(1, tl), xae_mfl_names_in_p(head(tl), fv), fv, acc))
                } else {
                    acc
                }
            } else if (hn == "lambda") {
                if pairp(tl) {
                    let after = tail(tl);
                    let body = if (pairp(after) &&
                            symbolp(head(after)) &&
                            (string_downcase(head(after).to_string()) == "->") &&
                            pairp(tail(after))) {
                        tail(tail(after))
                    } else {
                        after
                    };
                    xae_mfl_list(body, fl, fv, acc)
                } else {
                    acc
                }
            } else if (hn == "case") {
                if pairp(tl) {
                    xae_mfl_body_clauses(tail(tl), fl, fv, xae_mfl_sub(head(tl), None, fv, acc))
                } else {
                    acc
                }
            } else if (hn == "match") {
                if pairp(tl) {
                    xae_mfl_body_clauses(tail(tl), fl, fv, xae_mfl_sub(head(tl), true, fv, acc))
                } else {
                    acc
                }
            } else if (hn == "recv-match") {
                xae_mfl_body_clauses(tl, fl, fv, acc)
            } else if ((hn == "and") ||
                (hn == "or") ||
                (hn == "progn") ||
                (hn == "values") ||
                (hn == "catch-return") ||
                (hn == "return-val") ||
                (hn == "with-arena") ||
                (hn == "future") ||
                (hn == "->>")) {
                xae_mfl_list(tl, fl, fv, acc)
            } else {
                xae_mfl_call(e, hd, hn, tl, fl, fv, acc)
            }
        }
    }
}

/// Analyzes a function/macro body so only the final tail expression flows into its return value.
pub fn xae_mfl_body_loop(xs: Val, fv: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        acc
    } else if pairp(tail(xs)).is_none() {
        xae_mfl_sub(head(xs), true, fv, acc)
    } else {
        xae_mfl_body_loop(tail(xs), fv, xae_mfl_sub(head(xs), None, fv, acc))
    }
}

/// body forms of a (def name params [-> ret] [!caps] body...) form
pub fn xae_mfl_def_body(f: Val) -> Val {
    let after = tail(tail(tail(f)));
    let hasret = (pairp(after) && (symbolp(head(after)) && (string_downcase(head(after).to_string()) == "->")));
    let after1 = (if al_truthy(&(hasret)) { tail(tail(after)) } else { after });
    let hascap = if pairp(after1) {
        if pairp(tail(after1)) {
            al_or(
                xae_sym_bang_p(head(after1)),
                || (if pairp(head(after1)) { xae_sym_bang_p(head(head(after1))) } else { None })
            )
        } else {
            None
        }
    } else {
        None
    };
    if al_truthy(&(hascap)) {
        tail(after1)
    } else {
        after1
    }
}

/// the analysable functions of a module: (macro-p name body-forms); macros always return their body's value,
/// helper functions only when some flowing position names them (name in fv)
pub fn xae_mfl_specs(forms: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        xae_mfl_specs(tail(forms), if (pairp(f) && symbolp(head(f)) && pairp(tail(f)) && pairp(tail(tail(f)))) {
            {
                let hn = string_downcase(head(f).to_string());
                if ((hn == "defmacro") && symbolp(nth(1, f))) {
                    cons(vec![true, "", tail(tail(tail(f)))], acc)
                } else if (((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) &&
                    (!((xae_def_hdr_name(nth(1, f))).is_none()))) {
                    cons(
                        vec![None, string_downcase((xae_def_hdr_name(nth(1, f))).to_string()), xae_mfl_def_body(f)],
                        acc
                    )
                } else {
                    acc
                }
            }
        } else {
            acc
        })
    }
}

/// Checks whether a module defines at least one defmacro so hygiene flow analysis can be skipped otherwise.
pub fn xae_mfl_has_macro_p(specs: Val) -> Val {
    if specs.is_none() {
        None
    } else if al_truthy(&(head(head(specs)))) {
        true
    } else {
        xae_mfl_has_macro_p(tail(specs))
    }
}

/// Runs one flow-analysis pass over all module macros and any helper functions currently marked flowing.
pub fn xae_mfl_pass(specs: Val, fv: Val, acc: Val) -> Val {
    if specs.is_none() {
        acc
    } else {
        let sp = head(specs);
        xae_mfl_pass(tail(specs), fv, if (al_truthy(&(nth(0, sp))) || (!((fv.get(nth(1, sp))).is_none()))) {
            xae_mfl_body_loop(nth(2, sp), fv, acc)
        } else {
            acc
        })
    }
}

/// Adds newly discovered flowing variable and helper names into the fixpoint set fv.
pub fn xae_mfl_grow(acc: Val, fv: Val) -> Val {
    if acc.is_none() {
        fv
    } else if (stringp(head(acc)) && fv.get(head(acc)).is_none()) {
        xae_mfl_grow(tail(acc), map_put(fv, head(acc), true))
    } else {
        xae_mfl_grow(tail(acc), fv)
    }
}

/// Filters collected flow-analysis entries down to the pair AST nodes representing hygienic templates.
pub fn xae_mfl_nodes(acc: Val, out: Val) -> Val {
    if acc.is_none() {
        out
    } else if pairp(head(acc)) {
        xae_mfl_nodes(tail(acc), cons(head(acc), out))
    } else {
        xae_mfl_nodes(tail(acc), out)
    }
}

/// Iterates flow-analysis passes until the flowing-names set reaches a fixpoint, returning (fv . template-nodes).
pub fn xae_mfl_fix(specs: Val, fv: Val) -> Val {
    let acc = xae_mfl_pass(specs, fv, None);
    let nf = xae_mfl_grow(acc, fv);
    if al_eq(nf, fv) {
        cons(fv, xae_mfl_nodes(acc, None))
    } else {
        xae_mfl_fix(specs, nf)
    }
}

/// (flowing-names . template-nodes) of a module body (list of forms)
pub fn xae_mfl_module(forms: Val) -> Val {
    let specs = xae_mfl_specs(forms, None);
    if al_truthy(&(xae_mfl_has_macro_p(specs))) {
        xae_mfl_fix(specs, HashMap::new())
    } else {
        cons(HashMap::new(), None)
    }
}

/// ---- scope-aware template walker ----
/// Recognizes unary (unquote ...) and (unquote-splicing ...) holes inside a quasiquote template.
pub fn xae_mtp_hole_p(x: Val) -> Val {
    if pairp(x) {
        if symbolp(head(x)) {
            if pairp(tail(x)) {
                if tail(tail(x)).is_none() {
                    {
                        let hn = string_downcase(head(x).to_string());
                        ((hn == "unquote") || (hn == "unquote-splicing"))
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

/// Rewrites the expression inside an unquote/unquote-splicing hole using the macro's own lexical scope.
pub fn xae_mtp_hole(x: Val, mlex: Val, env: Val) -> Val {
    vec![head(x), xae_mod_rw_expr(nth(1, x), mlex, env)]
}

/// template data / unsupported shapes: nothing is renamed, only unquote holes are processed
pub fn xae_mtp_opaque(f: Val, mlex: Val, env: Val) -> Val {
    xae_mod_rw_qq(f, 0, mlex, env)
}

/// Qualifies a free template symbol in the defining module, leaving unknown-prefix slash symbols untouched.
pub fn xae_mtp_sym(s: Val, sc: Val, env: Val) -> Val {
    let nm = string_downcase(s.to_string());
    let sl = xae_mod_last_slash(nm, 0, -1);
    if ((sl >= 0) &&
        ((sl <= 0) ||
            ((al_at(env, 5)).get((&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */))).is_none())) {
        s
    } else {
        xae_mod_rw_sym(s, sc, None, env)
    }
}

/// Records a template-introduced binder (skipping &rest and unquote holes) into the template lexical scope.
pub fn xae_mtp_bind(x: Val, sc: Val) -> Val {
    let s = (if (pairp(x) && xae_mtp_hole_p(x).is_none()) { head(x) } else { x });
    if (symbolp(s) && (!s.is_none()) && (!(string_downcase(s.to_string()) == "&rest"))) {
        map_put(sc, string_downcase(s.to_string()), true)
    } else {
        sc
    }
}

/// Reverses accumulated template elements onto a possibly dotted tail without losing improper-list shape.
pub fn xae_mtp_rev_onto(acc: Val, tail_2: Val) -> Val {
    if acc.is_none() {
        tail_2
    } else {
        xae_mtp_rev_onto(tail(acc), cons(head(acc), tail_2))
    }
}

/// Mutual-recursion helper dispatching template sub-form rewriting to xae-mtp-expr.
pub fn xae_mtp_sub(f: Val, sc: Val, mlex: Val, env: Val) -> Val {
    xae_mtp_expr(f, sc, mlex, env)
}

/// Rewrites a sequence of template expressions while preserving dotted tails and tail unquote holes.
pub fn xae_mtp_list_loop(xs: Val, sc: Val, mlex: Val, env: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs).is_none() {
        xae_mtp_rev_onto(acc, xs)
    } else if al_truthy(&(xae_mtp_hole_p(xs))) {
        xae_mtp_rev_onto(acc, xae_mtp_hole(xs, mlex, env))
    } else {
        xae_mtp_list_loop(tail(xs), sc, mlex, env, cons(xae_mtp_sub(head(xs), sc, mlex, env), acc))
    }
}

/// Rewrites a list of template sub-expressions under the current template and macro lexical scopes.
pub fn xae_mtp_list(xs: Val, sc: Val, mlex: Val, env: Val) -> Val {
    xae_mtp_list_loop(xs, sc, mlex, env, None)
}

/// names a (proper) parameter / variable list binds; nil when the shape is not a plain list of symbols,
/// typed pairs (name type [default]) whose name may be an unquote hole, and unquote holes
pub fn xae_mtp_params_ok(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if pairp(ps).is_none() {
        None
    } else if al_truthy(&(xae_mtp_hole_p(ps))) {
        true
    } else {
        let p = head(ps);
        if (symbolp(p) ||
            al_truthy(&(xae_mtp_hole_p(p))) ||
            (pairp(p) &&
                (symbolp(head(p)) || al_truthy(&(xae_mtp_hole_p(head(p))))) &&
                pairp(tail(p)) &&
                al_truthy(&(xae_proper_list_p(p))) &&
                (xae_proper_list_len_loop(p, 0) <= 3))) {
            xae_mtp_params_ok(tail(ps))
        } else {
            None
        }
    }
}

/// Maps xae-mtp-rw-type across compound type arguments inside a hygienic macro template.
pub fn xae_mtp_rw_type_list(xs: Val, mlex: Val, env: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xae_mtp_rw_type_list(tail(xs), mlex, env, cons(xae_mtp_rw_type(head(xs), mlex, env), acc))
    }
}

/// Rewrites a type expression inside a macro template, honoring unquote holes, active generic tparams, and fn effect clauses.
pub fn xae_mtp_rw_type(texpr: Val, mlex: Val, env: Val) -> Val {
    if texpr.is_none() {
        None
    } else if al_truthy(&(xae_mtp_hole_p(texpr))) {
        xae_mtp_hole(texpr, mlex, env)
    } else if symbolp(texpr) {
        xae_mod_rw_type(texpr, xae_mod_env_tpset(env), env)
    } else if al_truthy(&(xae_t12_quote_type_p(texpr))) {
        xae_mtp_opaque(texpr, mlex, env)
    } else if (al_truthy(&(xae_t12_refine_shape_p(texpr))) &&
        al_truthy(&(xae_t12_mod_refine_base_p(head(texpr), xae_mod_env_tpset(env), env)))) {
        cons(xae_mtp_rw_type(head(texpr), mlex, env), xae_mtp_opaque(tail(texpr), mlex, env))
    } else if (pairp(texpr) && al_truthy(&(xae_proper_list_p(texpr)))) {
        let hd = head(texpr);
        let args = tail(texpr);
        if (symbolp(hd) &&
            (!hd.is_none()) &&
            al_truthy(&({
                let hs = string_downcase(hd.to_string());
                ((hs == "fn") || (hs == "function"))
            })) &&
            pairp(args) &&
            pairp(tail(args)) &&
            (tail(tail(args)).is_none() || tail(tail(tail(args))).is_none())) {
            let ps = head(args);
            let rps = (if al_truthy(&(xae_mtp_hole_p(ps))) { xae_mtp_hole(ps, mlex, env) } else { (if (pairp(ps) && al_truthy(&(xae_proper_list_p(ps)))) { xae_mtp_rw_type_list(ps, mlex, env, None) } else { xae_mtp_rw_type(ps, mlex, env) }) });
            let rret = xae_mtp_rw_type(head(tail(args)), mlex, env);
            if tail(tail(args)).is_none() {
                vec![hd, rps, rret]
            } else {
                vec![hd, rps, rret, xae_mtp_opaque(nth(2, args), mlex, env)]
            }
        } else {
            xae_mtp_rw_type_list(texpr, mlex, env, None)
        }
    } else {
        xae_mtp_opaque(texpr, mlex, env)
    }
}

/// Checks that every type parameter entry in a template generic def header is a non-nil symbol or unquote hole.
pub fn xae_mtp_hdr_tps_ok(tps: Val) -> Val {
    if tps.is_none() {
        true
    } else if pairp(tps).is_none() {
        None
    } else if ((symbolp(head(tps)) && (!head(tps).is_none())) || al_truthy(&(xae_mtp_hole_p(head(tps))))) {
        xae_mtp_hdr_tps_ok(tail(tps))
    } else {
        None
    }
}

/// Checks whether a template def header is a valid plain name, unquote hole, or generic (name tp1 ...) list.
pub fn xae_mtp_hdr_ok(hdr: Val) -> Val {
    if (symbolp(hdr) && (!hdr.is_none())) {
        true
    } else {
        al_or(
            xae_mtp_hole_p(hdr),
            || if pairp(hdr) {
                if al_truthy(&(xae_proper_list_p(hdr))) {
                    if pairp(tail(hdr)) {
                        if al_truthy(&((if (symbolp(head(hdr)) && (!head(hdr).is_none())) { true } else { xae_mtp_hole_p(head(hdr)) }))) {
                            xae_mtp_hdr_tps_ok(tail(hdr))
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
}

/// Collects literal value type-parameter names (skipping ! effect params) from a template generic def header into a tpset map.
pub fn xae_mtp_hdr_tpset(tps: Val, acc: XaeStrSet) -> XaeStrSet {
    if pairp(tps).is_none() {
        acc
    } else if (symbolp(head(tps)) && (!head(tps).is_none()) && (!al_truthy(&(xae_sym_bang_p(head(tps)))))) {
        xae_mtp_hdr_tpset(tail(tps), map_put(acc, string_downcase(head(tps).to_string()), true))
    } else {
        xae_mtp_hdr_tpset(tail(tps), acc)
    }
}

/// Rewrites unquote holes inside a generic template def header while leaving literal name and tparams intact.
pub fn xae_mtp_rw_hdr_list(xs: Val, mlex: Val, env: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let x = head(xs);
        xae_mtp_rw_hdr_list(tail(xs), mlex, env, cons((if al_truthy(&(xae_mtp_hole_p(x))) { xae_mtp_hole(x, mlex, env) } else { x }), acc))
    }
}

/// Rewrites a plain or generic template def header, processing only unquote holes.
pub fn xae_mtp_rw_hdr(hdr: Val, mlex: Val, env: Val) -> Val {
    if al_truthy(&(xae_mtp_hole_p(hdr))) {
        xae_mtp_hole(hdr, mlex, env)
    } else if pairp(hdr) {
        xae_mtp_rw_hdr_list(hdr, mlex, env, None)
    } else {
        hdr
    }
}

/// Rewrites a template def's -> return type or (T pred) refinement hygienically under the def's tpset and scope. A
/// refinement spec, behind `(? ...)` / `(values ...)` or heading a two-element `(T pred)`, goes through
/// `xae-mtp-rw-rtype` with `result` in scope, as `xae-mod-rw-ret-sig` and the compiler's `xa-mtp-ret` read it: rewritten
/// as a plain type, its module helper stayed bare and called a top-level function of the same name at the use site. A
/// compound head is tested before an unquoted `pred`, so `-> ((i64 p (pos-p p)) ,pred)` qualifies `m/pos-p` too, and it
/// needs a predicate-shaped `pred` (a call form, a hole or `result` that no type parameter or 0-arity type hides, never a
/// quoted datum), as `xae-split-ret-refinement-tp` does. Every predicate sees `result` (`rsc`), also from a `lambda`,
/// whose scope lacks it: a module's `(def- result ...)` turned a lambda's `(Pos (< result 10))` into the private
/// `m/result`. Behind a hole head `(,ty p0)`, a call form `p0` is a predicate only as the compiler's
/// `xa-mtp-ret-refined-p` reads one (`xae-mtp-pred-call-p`), whether or not it mentions `result`, else a type argument
/// read with `xae-mtp-rw-rtype`: rewritten as code, `(Box i64)` met a parameter `Box`, `(list i64)` a private `i64`, and
/// `(Box Result)` or `(i64 result (pos-p result))` crashed. A record is no `(T pred)`. A container return that is no
/// `(T pred)`, including one whose element types reach a spec reading `result` (`xae-t12-mod-ctr-spec-p`), goes through
/// `xae-mtp-rw-rtype` too: read as a plain type, `-> (vec (i64 p (pos-p p)))` left the module helper bare.
pub fn xae_mtp_rw_ret(rawret: Val, sc: Val, mlex: Val, env: Val) -> Val {
    if al_truthy(&(xae_mtp_hole_p(rawret))) {
        xae_mtp_hole(rawret, mlex, env)
    } else {
        let typs = xae_mod_all_types_map(env);
        let aliases = al_at(env, 5);
        let modmap = al_at(env, 6);
        let tpset = xae_mod_env_tpset(env);
        let rsc = map_put(sc, "result", true);
        if (pairp(rawret) && (xae_proper_list_len_loop(rawret, 0) == 2)) {
            let t0 = head(rawret);
            let p0 = head(tail(rawret));
            let res_tp = tpset.contains_key("result");
            let res_ty = {
                let ar = xae_mod_lookup_type_arity("result", typs, aliases, modmap);
                ((!ar.is_none()) && (ar == 0))
            };
            let t0_non_atomic = if symbolp(t0) {
                if (!t0.is_none()) {
                    {
                        let ts = string_downcase(t0.to_string());
                        if (ts == "values") {
                            true
                        } else {
                            if (ts == "fn") {
                                true
                            } else {
                                if (ts == "function") {
                                    true
                                } else {
                                    if (ts == "struct") {
                                        true
                                    } else {
                                        if (ts == "?") {
                                            true
                                        } else {
                                            (if (ts == "tuple") { true } else { xae_t15_record_head_p(ts) })
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else {
                    None
                }
            } else {
                None
            };
            let has_res = (if (!al_truthy(&(res_tp))) { xae_ret_mentions_result_p(p0) } else { None });
            if (pairp(t0) &&
                (!al_truthy(&(xae_mtp_hole_p(t0)))) &&
                ((pairp(p0) && (!al_truthy(&(xae_t12_quote_type_p(p0))))) ||
                    (al_eq(p0, sym("result")) && (!al_truthy(&(res_tp))) && (!al_truthy(&(res_ty)))))) {
                vec![xae_mtp_rw_rtype(t0, mlex, env, rsc), xae_mtp_sub(p0, rsc, mlex, env)]
            } else if al_truthy(&(xae_mtp_hole_p(p0))) {
                xae_mtp_rw_type(rawret, mlex, env)
            } else if ((!al_truthy(&(res_tp))) &&
                (!al_truthy(&(res_ty))) &&
                (!al_truthy(&(t0_non_atomic))) &&
                al_eq(p0, sym("result"))) {
                vec![xae_mtp_rw_type(t0, mlex, env), xae_mtp_sub(p0, rsc, mlex, env)]
            } else if (!pairp(p0)) {
                xae_mtp_rw_type(rawret, mlex, env)
            } else if al_truthy(&(xae_mtp_hole_p(t0))) {
                if al_truthy(&(xae_mtp_pred_call_p(p0, typs, aliases, modmap, tpset))) {
                    vec![xae_mtp_hole(t0, mlex, env), xae_mtp_sub(p0, rsc, mlex, env)]
                } else {
                    xae_mtp_rw_rtype(rawret, mlex, env, rsc)
                }
            } else if (symbolp(t0) && (!t0.is_none())) {
                let ts = string_downcase(t0.to_string());
                if ((ts == "values") || (ts == "?") || al_truthy(&(xae_t15_record_head_p(ts)))) {
                    xae_mtp_rw_rtype(rawret, mlex, env, rsc)
                } else if ((ts == "fn") || (ts == "function") || (ts == "struct") || (ts == "tuple")) {
                    xae_mtp_rw_type(rawret, mlex, env)
                } else if ((ts == "list") ||
                    (ts == "vec") ||
                    (ts == "pvec") ||
                    (ts == "!vec") ||
                    (ts == "map") ||
                    (ts == "!map") ||
                    (ts == "pair") ||
                    (ts == "future")) {
                    if ((al_truthy(&(has_res)) || al_truthy(&(xae_ret_pred_head_p(p0)))) &&
                        (!(al_truthy(&(xae_t12_mod_ctr_spec_p(rawret, tpset, env)))))) {
                        vec![xae_mtp_rw_type(t0, mlex, env), xae_mtp_sub(p0, rsc, mlex, env)]
                    } else {
                        xae_mtp_rw_rtype(rawret, mlex, env, rsc)
                    }
                } else {
                    let ar = xae_mod_lookup_type_arity(ts, typs, aliases, modmap);
                    if ((!ar.is_none()) && (ar > 0)) {
                        if ((ar == 1) &&
                            (!al_truthy(&(has_res))) &&
                            al_truthy(&(xae_mod_type_expr_p(p0, typs, aliases, modmap, tpset)))) {
                            xae_mtp_rw_type(rawret, mlex, env)
                        } else if al_truthy(&(has_res)) {
                            vec![xae_mtp_rw_type(t0, mlex, env), xae_mtp_sub(p0, rsc, mlex, env)]
                        } else {
                            xae_mtp_rw_type(rawret, mlex, env)
                        }
                    } else if al_truthy(&(xae_mod_type_expr_p(rawret, typs, aliases, modmap, tpset))) {
                        xae_mtp_rw_type(rawret, mlex, env)
                    } else {
                        vec![xae_mtp_rw_type(t0, mlex, env), xae_mtp_sub(p0, rsc, mlex, env)]
                    }
                }
            } else {
                vec![xae_mtp_rw_type(t0, mlex, env), xae_mtp_sub(p0, rsc, mlex, env)]
            }
        } else {
            xae_mtp_rw_rtype(rawret, mlex, env, rsc)
        }
    }
}

/// True when the call form `p0` behind a hole return head `(,ty p0)` is a predicate rather than a type argument, as the
/// compiler's `xa-mtp-ret-refined-p` reads it: a predicate-head call other than an `(or ...)` union of types
/// (`xae-mtp-or-type-p`), or a call whose head names no type (`xa-mtp-type-call-p`): it is a symbol, no builtin or `!`
/// type, no `record`, no keyword (a `(:k T)` field item), no `quote` / `opt`, no type parameter and no type the module
/// sees.
pub fn xae_mtp_pred_call_p(p0: Val, typs: Val, aliases: Val, modmap: Val, tpset: Val) -> bool {
    let h = head(p0);
    let s = (if (symbolp(h) && (!h.is_none())) { string_downcase(h.to_string()) } else { "" });
    if al_truthy(&(xae_ret_pred_head_p(p0))) {
        (!(al_truthy(&(xae_mtp_or_type_p(p0, typs, aliases, modmap)))))
    } else if (s == "") {
        None
    } else {
        (!(al_truthy(&(xae_sym_bang_p(h))) ||
            al_truthy(&(xae_known_type_sym_p(h))) ||
            al_truthy(&(xae_t15_record_head_p(s))) ||
            al_truthy(&(xae_t15_kw_sym_p(s))) ||
            (s == "quote") ||
            (s == "opt") ||
            (s == "or") ||
            tpset.contains_key(s) ||
            (!((xae_mod_lookup_type_arity(s, typs, aliases, modmap)).is_none()))))
    }
}

/// True for an `(or T1 T2 ...)` union of types: every member `nil`, a symbol, a quoted singleton, a nested union or an
/// application of a builtin or parameterized module type, never a predicate call. Mirrors `xa-ret-or-type-union-p`.
pub fn xae_mtp_or_type_p(p0: Val, typs: Val, aliases: Val, modmap: Val) -> bool {
    if al_truthy(&(xae_or_head_p(p0))) {
        if al_truthy(&(xae_proper_list_p(p0))) {
            if (xae_proper_list_len_loop(tail(p0), 0) >= 2) {
                xae_mtp_or_args_p(tail(p0), typs, aliases, modmap)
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

/// Member loop of `xae-mtp-or-type-p`.
pub fn xae_mtp_or_args_p(xs: Val, typs: Val, aliases: Val, modmap: Val) -> bool {
    if (!pairp(xs)) {
        true
    } else {
        let a = head(xs);
        if al_truthy(&(if a.is_none() {
                true
            } else {
                if symbolp(a) {
                    true
                } else {
                    al_or(
                        xae_t12_quote_type_p(a),
                        || al_or(
                            xae_mtp_or_type_p(a, typs, aliases, modmap),
                            || if pairp(a) {
                                if symbolp(head(a)) {
                                    if (!head(a).is_none()) {
                                        if (!al_truthy(&(xae_ret_pred_head_p(a)))) {
                                            al_or(
                                                xae_known_type_sym_p(head(a)),
                                                || al_or(
                                                    xae_sym_bang_p(head(a)),
                                                    || {
                                                        let ar = xae_mod_lookup_type_arity(string_downcase(head(a).to_string()), typs, aliases, modmap);
                                                        ((!ar.is_none()) && (ar > 0))
                                                    }
                                                )
                                            )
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
                    )
                }
            })) {
            xae_mtp_or_args_p(tail(xs), typs, aliases, modmap)
        } else {
            None
        }
    }
}

/// Collects literal parameter names before rewriting refinements, leaving unquote holes opaque.
pub fn xae_mtp_params_scope(ps: Val, sc: Val) -> Val {
    if (pairp(ps).is_none() || al_truthy(&(xae_mtp_hole_p(ps)))) {
        sc
    } else {
        xae_mtp_params_scope(tail(ps), xae_mtp_bind(head(ps), sc))
    }
}

/// Rewrites template parameter types, in-scope refinements, and unquote holes, an unquoted typed name `(,p T)`
/// included (in the macro's lexical environment, as the compiler's `xa-mtp-params-loop` does).
pub fn xae_mtp_params_loop(ps: Val, sc: Val, mlex: Val, env: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else if pairp(ps).is_none() {
        xae_mtp_rev_onto(acc, ps)
    } else if al_truthy(&(xae_mtp_hole_p(ps))) {
        xae_mtp_rev_onto(acc, xae_mtp_hole(ps, mlex, env))
    } else {
        let p = head(ps);
        xae_mtp_params_loop(tail(ps), sc, mlex, env, cons(
            (if al_truthy(&(xae_mtp_hole_p(p))) { xae_mtp_hole(p, mlex, env) } else { (if pairp(p) { {
                let pn = (if al_truthy(&(xae_mtp_hole_p(head(p)))) { xae_mtp_hole(head(p), mlex, env) } else { head(p) });
                if pairp(tail(tail(p))) {
                    vec![pn, xae_mtp_rw_rtype(nth(1, p), mlex, env, sc), xae_mtp_sub(nth(2, p), sc, mlex, env)]
                } else {
                    vec![pn, xae_mtp_rw_rtype(nth(1, p), mlex, env, sc)]
                }
            } } else { p }) }),
            acc
        ))
    }
}

/// Returns rewritten template parameters and their scope for the surrounding body and contracts.
pub fn xae_mtp_params(ps: Val, sc: Val, mlex: Val, env: Val) -> Val {
    let psc = xae_mtp_params_scope(ps, sc);
    cons(xae_mtp_params_loop(ps, psc, mlex, env, None), psc)
}

/// Scope-aware template rewriter for (lambda params [-> RetType] body...), falling back to opaque on non-standard shapes.
pub fn xae_mtp_lambda(f: Val, sc: Val, mlex: Val, env: Val) -> Val {
    if (pairp(tail(f)) && al_truthy(&(xae_mtp_params_ok(nth(1, f))))) {
        let pr = xae_mtp_params(nth(1, f), sc, mlex, env);
        let after = tail(tail(f));
        let hasret = (
            pairp(after) &&
            (
                symbolp(head(after)) &&
                (
                    (string_downcase(head(after).to_string()) == "->") &&
                    (pairp(tail(after)) && pairp(tail(tail(after))))
                )
            )
        );
        if al_truthy(&(hasret)) {
            cons(
                head(f),
                cons(
                    head(pr),
                    cons(
                        head(after),
                        cons(
                            xae_mtp_rw_ret(head(tail(after)), tail(pr), mlex, env),
                            xae_mtp_list(tail(tail(after)), tail(pr), mlex, env)
                        )
                    )
                )
            )
        } else {
            cons(head(f), cons(head(pr), xae_mtp_list(after, tail(pr), mlex, env)))
        }
    } else {
        xae_mtp_opaque(f, mlex, env)
    }
}

/// Rewrites leading requires/ensures/decreases clauses of a template def body, scoping result only inside ensures.
pub fn xae_mtp_contracts_body(xs: Val, sc: Val, mlex: Val, env: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs).is_none() {
        xae_mtp_rev_onto(acc, xs)
    } else if al_truthy(&(xae_mtp_hole_p(xs))) {
        xae_mtp_rev_onto(acc, xae_mtp_hole(xs, mlex, env))
    } else {
        let f = head(xs);
        if al_truthy(&(xae_mtp_hole_p(f))) {
            xae_mtp_contracts_body(tail(xs), sc, mlex, env, cons(xae_mtp_hole(f, mlex, env), acc))
        } else if ((!tail(xs).is_none()) && pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "ensures") {
                xae_mtp_contracts_body(tail(xs), sc, mlex, env, cons(cons(head(f), xae_mtp_list(tail(f), map_put(sc, "result", true), mlex, env)), acc))
            } else if ((hn == "requires") || (hn == "decreases")) {
                xae_mtp_contracts_body(tail(xs), sc, mlex, env, cons(cons(head(f), xae_mtp_list(tail(f), sc, mlex, env)), acc))
            } else {
                xae_mtp_list_loop(xs, sc, mlex, env, acc)
            }
        } else {
            xae_mtp_list_loop(xs, sc, mlex, env, acc)
        }
    }
}

/// (def name|(name tp1 ...) params [-> ret] [!caps] body...) emitted by a template: name/tparams belong to use site; params scope contracts/body (`result` only in return refinements and `ensures`).
pub fn xae_mtp_def(f: Val, sc: Val, mlex: Val, env: Val) -> Val {
    let hdr = (if pairp(tail(f)) { nth(1, f) } else { None });
    let after = (if (pairp(tail(f)) && pairp(tail(tail(f)))) { tail(tail(tail(f))) } else { None });
    let isdm = (string_downcase(head(f).to_string()) == "defmacro");
    if (pairp(tail(f)) &&
        pairp(tail(tail(f))) &&
        al_truthy(&(xae_mtp_hdr_ok(hdr))) &&
        (symbolp(hdr) || al_truthy(&(xae_mtp_hole_p(hdr))) || (!al_truthy(&(isdm)))) &&
        al_truthy(&(xae_mtp_params_ok(nth(2, f))))) {
        let hasret = (
            (!al_truthy(&(isdm))) &&
            (pairp(after) && (symbolp(head(after)) && (string_downcase(head(after).to_string()) == "->")))
        );
        let retok = ((!al_truthy(&(hasret))) || (pairp(tail(after)) && pairp(tail(tail(after)))));
        if (!al_truthy(&(retok))) {
            xae_mtp_opaque(f, mlex, env)
        } else {
            let tpset = if (pairp(hdr) && (!al_truthy(&(xae_mtp_hole_p(hdr))))) {
                xae_mtp_hdr_tpset(tail(hdr), HashMap::new())
            } else {
                HashMap::new()
            };
            let env1 = xae_mod_env_with_tpset(env, tpset);
            let pr = xae_mtp_params(nth(2, f), sc, mlex, env1);
            let bsc = tail(pr);
            let nhdr = xae_mtp_rw_hdr(hdr, mlex, env);
            let nret = if al_truthy(&(hasret)) {
                xae_mtp_rw_ret(head(tail(after)), map_put(bsc, "result", true), mlex, env1)
            } else {
                None
            };
            let after1 = (if al_truthy(&(hasret)) { tail(tail(after)) } else { after });
            let hascap = if (!al_truthy(&(isdm))) {
                if pairp(after1) {
                    if pairp(tail(after1)) {
                        al_or(
                            xae_sym_bang_p(head(after1)),
                            || (if pairp(head(after1)) { xae_sym_bang_p(head(head(after1))) } else { None })
                        )
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            };
            let rem = (if al_truthy(&(hascap)) { tail(after1) } else { after1 });
            let nbody = if al_truthy(&(isdm)) {
                xae_mtp_list(rem, bsc, mlex, env1)
            } else {
                xae_mtp_contracts_body(rem, bsc, mlex, env1, None)
            };
            let wcap = (if al_truthy(&(hascap)) { cons(head(after1), nbody) } else { nbody });
            let nrest = (if al_truthy(&(hasret)) { cons(head(after), cons(nret, wcap)) } else { wcap });
            cons(head(f), cons(nhdr, cons(head(pr), nrest)))
        }
    } else {
        xae_mtp_opaque(f, mlex, env)
    }
}

/// Validates that a template let/let* binding list has standard symbol, hole, or (lhs init) entries.
pub fn xae_mtp_bnds_ok(bnds: Val) -> Val {
    if bnds.is_none() {
        true
    } else if pairp(bnds).is_none() {
        None
    } else {
        let b = head(bnds);
        if ((symbolp(b) && (!b.is_none())) ||
            al_truthy(&(xae_mtp_hole_p(b))) ||
            (pairp(b) &&
                al_truthy(&(xae_proper_list_p(b))) &&
                pairp(tail(b)) &&
                tail(tail(b)).is_none() &&
                (symbolp(head(b)) ||
                    al_truthy(&(xae_mtp_hole_p(head(b)))) ||
                    (pairp(head(b)) &&
                        (symbolp(head(head(b))) || al_truthy(&(xae_mtp_hole_p(head(head(b)))))) &&
                        pairp(tail(head(b))) &&
                        tail(tail(head(b))).is_none())))) {
            xae_mtp_bnds_ok(tail(bnds))
        } else {
            None
        }
    }
}

/// rewrite the inits of a let-style binding list; returns (rewritten-bindings . scope-for-body). A typed binder's spec
/// sees the binder itself as well (`xae-mod-rw-bnd-pair`).
pub fn xae_mtp_bnds_loop(bnds: Val, sc: Val, isstar: Val, nsc: Val, mlex: Val, env: Val, acc: Val) -> Val {
    if pairp(bnds).is_none() {
        cons(reverse(acc), nsc)
    } else {
        let b = head(bnds);
        if al_truthy(&(xae_mtp_hole_p(b))) {
            xae_mtp_bnds_loop(tail(bnds), sc, isstar, nsc, mlex, env, cons(xae_mtp_hole(b, mlex, env), acc))
        } else if pairp(b) {
            let lhs = head(b);
            let init = xae_mtp_sub(nth(1, b), (if al_truthy(&(isstar)) { nsc } else { sc }), mlex, env);
            let nlhs = (if al_truthy(&(xae_mtp_hole_p(lhs))) { xae_mtp_hole(lhs, mlex, env) } else { (if pairp(lhs) { vec![
                if al_truthy(&(xae_mtp_hole_p(head(lhs)))) {
                    xae_mtp_hole(head(lhs), mlex, env)
                } else {
                    head(lhs)
                },
                xae_mtp_rw_rtype(
                    nth(1, lhs),
                    mlex,
                    env,
                    xae_mtp_bind(lhs, (if al_truthy(&(isstar)) { nsc } else { sc }))
                )
            ] } else { lhs }) });
            xae_mtp_bnds_loop(tail(bnds), sc, isstar, xae_mtp_bind(lhs, nsc), mlex, env, cons(vec![nlhs, init], acc))
        } else {
            xae_mtp_bnds_loop(tail(bnds), sc, isstar, xae_mtp_bind(b, nsc), mlex, env, cons(b, acc))
        }
    }
}

/// Scope-aware template rewriter for let/let*/par-let, propagating sequential vs parallel binder scopes.
pub fn xae_mtp_let(f: Val, sc: Val, mlex: Val, env: Val) -> Val {
    let bnds = nth(1, f);
    if pairp(tail(f)).is_none() {
        xae_mtp_opaque(f, mlex, env)
    } else if al_truthy(&(xae_mtp_hole_p(bnds))) {
        cons(head(f), cons(xae_mtp_hole(bnds, mlex, env), xae_mtp_list(tail(tail(f)), sc, mlex, env)))
    } else if al_truthy(&(xae_mtp_bnds_ok(bnds))) {
        let isstar = (string_downcase(head(f).to_string()) == "let*");
        let br = xae_mtp_bnds_loop(bnds, sc, isstar, sc, mlex, env, None);
        cons(head(f), cons(head(br), xae_mtp_list(tail(tail(f)), tail(br), mlex, env)))
    } else {
        xae_mtp_opaque(f, mlex, env)
    }
}

/// Scope-aware template rewriter for (bind/mv-let vars producer body...), scoping vars only over body.
pub fn xae_mtp_bind_form(f: Val, sc: Val, mlex: Val, env: Val) -> Val {
    if (pairp(tail(f)) && pairp(tail(tail(f))) && al_truthy(&(xae_mtp_params_ok(nth(1, f))))) {
        let pr = xae_mtp_params(nth(1, f), sc, mlex, env);
        cons(
            head(f),
            cons(
                head(pr),
                cons(xae_mtp_sub(nth(2, f), sc, mlex, env), xae_mtp_list(tail(tail(tail(f))), tail(pr), mlex, env))
            )
        )
    } else {
        xae_mtp_opaque(f, mlex, env)
    }
}

/// Rewrites template cond clauses while preserving unquote holes and dotted tails.
pub fn xae_mtp_cond_cls(cls: Val, sc: Val, mlex: Val, env: Val, acc: Val) -> Val {
    if cls.is_none() {
        reverse(acc)
    } else if pairp(cls).is_none() {
        xae_mtp_rev_onto(acc, cls)
    } else if al_truthy(&(xae_mtp_hole_p(cls))) {
        xae_mtp_rev_onto(acc, xae_mtp_hole(cls, mlex, env))
    } else {
        let cl = head(cls);
        xae_mtp_cond_cls(tail(cls), sc, mlex, env, cons(
            if al_truthy(&(xae_mtp_hole_p(cl))) {
                xae_mtp_hole(cl, mlex, env)
            } else {
                xae_mtp_list(cl, sc, mlex, env)
            },
            acc
        ))
    }
}

/// Rewrites template case clauses keeping datum keys opaque (holes only) and rewriting arm bodies.
pub fn xae_mtp_case_cls(cls: Val, sc: Val, mlex: Val, env: Val, acc: Val) -> Val {
    if cls.is_none() {
        reverse(acc)
    } else if pairp(cls).is_none() {
        xae_mtp_rev_onto(acc, cls)
    } else if al_truthy(&(xae_mtp_hole_p(cls))) {
        xae_mtp_rev_onto(acc, xae_mtp_hole(cls, mlex, env))
    } else {
        let cl = head(cls);
        xae_mtp_case_cls(tail(cls), sc, mlex, env, cons(
            (if al_truthy(&(xae_mtp_hole_p(cl))) { xae_mtp_hole(cl, mlex, env) } else { (if pairp(cl) { cons(xae_mtp_opaque(head(cl), mlex, env), xae_mtp_list(tail(cl), sc, mlex, env)) } else { cl }) }),
            acc
        ))
    }
}

/// Iteratively detects whether a match pattern contains any unquote/unquote-splicing hole.
pub fn xae_mtp_pat_has_hole(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else if al_truthy(&(xae_mtp_hole_p(head(stk)))) {
        true
    } else if pairp(head(stk)) {
        xae_mtp_pat_has_hole(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    } else {
        xae_mtp_pat_has_hole(tail(stk))
    }
}

/// Variables an opaque (hole-carrying) pattern may bind: every binder symbol (including record pun `(:k)` and
/// `(: pat T)` / `(:k :opt pat [dflt])`) except list heads, quoted data, `_`, `t`, and `nil`.
pub fn xae_mtp_pat_syms(stk: Val, sc: Val) -> Val {
    if stk.is_none() {
        sc
    } else if symbolp(head(stk)) {
        let s = string_downcase(head(stk).to_string());
        if (head(stk).is_none() || (s == "_") || (s == "t")) {
            xae_mtp_pat_syms(tail(stk), sc)
        } else {
            xae_mtp_pat_syms(tail(stk), map_put(sc, s, true))
        }
    } else if pairp(head(stk)) {
        let p = head(stk);
        let rem = tail(stk);
        if (symbolp(head(p)) && (!head(p).is_none())) {
            let hs = string_downcase(head(p).to_string());
            if ((hs == "quote") || (hs == "__xa_vec_lit")) {
                xae_mtp_pat_syms(rem, sc)
            } else if ((hs == ":") && pairp(tail(p))) {
                xae_mtp_pat_syms(cons(head(tail(p)), rem), sc)
            } else if ((hs.len() > 1) && (al_at(hs, 0) == 58)) {
                if tail(p).is_none() {
                    let pun = (&hs[1..hs.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                    if ((pun == "_") || (pun == "t") || (pun == "nil")) {
                        xae_mtp_pat_syms(rem, sc)
                    } else {
                        xae_mtp_pat_syms(rem, map_put(sc, pun, true))
                    }
                } else if (pairp(tail(p)) &&
                    symbolp(head(tail(p))) &&
                    (string_downcase(head(tail(p)).to_string()) == ":opt") &&
                    pairp(tail(tail(p)))) {
                    xae_mtp_pat_syms(cons(head(tail(tail(p))), rem), sc)
                } else {
                    xae_mtp_pat_syms(cons(tail(p), rem), sc)
                }
            } else {
                xae_mtp_pat_syms(cons(tail(p), rem), sc)
            }
        } else {
            xae_mtp_pat_syms(cons(head(p), cons(tail(p), rem)), sc)
        }
    } else {
        xae_mtp_pat_syms(tail(stk), sc)
    }
}

/// Rewrites template match/recv-match clauses (including :after and hole-carrying patterns) with per-arm scopes.
pub fn xae_mtp_match_cls(cls: Val, isrecv: Val, sc: Val, mlex: Val, env: Val, acc: Val) -> Val {
    if cls.is_none() {
        reverse(acc)
    } else if pairp(cls).is_none() {
        xae_mtp_rev_onto(acc, cls)
    } else if al_truthy(&(xae_mtp_hole_p(cls))) {
        xae_mtp_rev_onto(acc, xae_mtp_hole(cls, mlex, env))
    } else {
        let cl = head(cls);
        xae_mtp_match_cls(tail(cls), isrecv, sc, mlex, env, cons(
            (if al_truthy(&(xae_mtp_hole_p(cl))) { xae_mtp_hole(cl, mlex, env) } else { (if pairp(cl).is_none() { cl } else { (if (al_truthy(&(isrecv)) &&
                pairp(head(cl)) &&
                symbolp(head(head(cl))) &&
                (string_downcase(head(head(cl)).to_string()) == ":after") &&
                pairp(tail(head(cl)))) { cons(
                vec![head(head(cl)), xae_mtp_sub(nth(1, head(cl)), sc, mlex, env)],
                xae_mtp_list(tail(cl), sc, mlex, env)
            ) } else { (if al_truthy(&(xae_mtp_pat_has_hole(vec![head(cl)]))) { cons(
                xae_mtp_opaque(head(cl), mlex, env),
                xae_mtp_list(tail(cl), xae_mtp_pat_syms(vec![head(cl)], sc), mlex, env)
            ) } else { {
                let pr = xae_mod_pat_eval(head(cl), None, env, sc);
                cons(head(pr), xae_mtp_list(tail(cl), tail(pr), mlex, env))
            } }) }) }) }),
            acc
        ))
    }
}

/// Qualifies a macro-template call head, rewriting unshadowed control/effectful builtins to unshadowable __xa_b_* aliases.
pub fn xae_mtp_call_head(s: Val, sc: Val, env: Val) -> Val {
    let r = xae_mtp_sym(s, sc, env);
    if (symbolp(r) && al_eq(r, s) && (!s.is_none())) {
        let nm = string_downcase(s.to_string());
        if (sc.contains_key(nm).is_none() && al_truthy(&(xae_mtp_shielded_bi_p(nm)))) {
            string_to_symbol(concat("__xa_b_", nm))
        } else {
            r
        }
    } else {
        r
    }
}

/// Scope-aware template rewriter for (if-some/when-some bnds body...), scoping binders over then/body only.
pub fn xae_mtp_some_form(f: Val, is_if: Val, sc: Val, mlex: Val, env: Val) -> Val {
    if pairp(tail(f)).is_none() {
        xae_mtp_opaque(f, mlex, env)
    } else {
        let spec = nth(1, f);
        let rest = tail(tail(f));
        if al_truthy(&(xae_mtp_hole_p(spec))) {
            cons(head(f), cons(xae_mtp_hole(spec, mlex, env), xae_mtp_list(rest, sc, mlex, env)))
        } else if (pairp(spec) &&
            (symbolp(head(spec)) || al_truthy(&(xae_mtp_hole_p(head(spec))))) &&
            al_truthy(&(xae_proper_list_p(spec))) &&
            (xae_proper_list_len_loop(spec, 0) == 2)) {
            let br = xae_mtp_bnds_loop(vec![spec], sc, true, sc, mlex, env, None);
            let nspec = head(head(br));
            let bsc = tail(br);
            if (al_truthy(&(is_if)) && pairp(rest)) {
                cons(
                    head(f),
                    cons(nspec, cons(xae_mtp_sub(head(rest), bsc, mlex, env), xae_mtp_list(tail(rest), sc, mlex, env)))
                )
            } else {
                cons(head(f), cons(nspec, xae_mtp_list(rest, bsc, mlex, env)))
            }
        } else if (pairp(spec) && al_truthy(&(xae_mtp_bnds_ok(spec)))) {
            let br = xae_mtp_bnds_loop(spec, sc, true, sc, mlex, env, None);
            let bsc = tail(br);
            if (al_truthy(&(is_if)) && pairp(rest)) {
                cons(
                    head(f),
                    cons(
                        head(br),
                        cons(xae_mtp_sub(head(rest), bsc, mlex, env), xae_mtp_list(tail(rest), sc, mlex, env))
                    )
                )
            } else {
                cons(head(f), cons(head(br), xae_mtp_list(rest, bsc, mlex, env)))
            }
        } else {
            xae_mtp_opaque(f, mlex, env)
        }
    }
}

/// Scope-aware template rewriter for (if-match/when-match pat scrut body...), scoping pattern binders over then/body only.
pub fn xae_mtp_ifmatch_form(f: Val, is_if: Val, sc: Val, mlex: Val, env: Val) -> Val {
    if (pairp(tail(f)).is_none() || pairp(tail(tail(f))).is_none()) {
        xae_mtp_opaque(f, mlex, env)
    } else {
        let pat = nth(1, f);
        let nscrut = xae_mtp_sub(nth(2, f), sc, mlex, env);
        let rest = tail(tail(tail(f)));
        let pr = if al_truthy(&(xae_mtp_pat_has_hole(vec![pat]))) {
            cons(xae_mtp_opaque(pat, mlex, env), xae_mtp_pat_syms(vec![pat], sc))
        } else {
            xae_mod_pat_eval(pat, None, env, sc)
        };
        let npat = head(pr);
        let psc = tail(pr);
        if (al_truthy(&(is_if)) && pairp(rest)) {
            cons(
                head(f),
                cons(
                    npat,
                    cons(nscrut, cons(xae_mtp_sub(head(rest), psc, mlex, env), xae_mtp_list(tail(rest), sc, mlex, env)))
                )
            )
        } else {
            cons(head(f), cons(npat, cons(nscrut, xae_mtp_list(rest, psc, mlex, env))))
        }
    }
}

/// Main scope-aware quasiquote template rewriter qualifying free module symbols without capturing template binders.
pub fn xae_mtp_expr(f: Val, sc: Val, mlex: Val, env: Val) -> Val {
    if vecp(f) {
        xae_mtp_opaque(f, mlex, env)
    } else if pairp(f).is_none() {
        if (symbolp(f) && (!f.is_none())) {
            xae_mtp_sym(f, sc, env)
        } else {
            f
        }
    } else if al_truthy(&(xae_mtp_hole_p(f))) {
        xae_mtp_hole(f, mlex, env)
    } else if xae_proper_list_p(f).is_none() {
        xae_mtp_opaque(f, mlex, env)
    } else if symbolp(head(f)).is_none() {
        xae_mtp_list(f, sc, mlex, env)
    } else {
        let hn = string_downcase(head(f).to_string());
        if ((hn == "quote") ||
            (hn == "__xa_vec_lit") ||
            (hn == "quasiquote") ||
            (hn == "unquote") ||
            (hn == "unquote-splicing") ||
            (hn == "struct") ||
            (hn == "defstruct") ||
            (hn == "data") ||
            (hn == "type") ||
            (hn == "module") ||
            (hn == "import") ||
            (hn == "export")) {
            xae_mtp_opaque(f, mlex, env)
        } else if ((hn == "let") || (hn == "let*") || (hn == "par-let")) {
            xae_mtp_let(f, sc, mlex, env)
        } else if (hn == "lambda") {
            xae_mtp_lambda(f, sc, mlex, env)
        } else if ((hn == "bind") || (hn == "mv-let")) {
            xae_mtp_bind_form(f, sc, mlex, env)
        } else if ((hn == "if-some") || (hn == "when-some")) {
            xae_mtp_some_form(f, (hn == "if-some"), sc, mlex, env)
        } else if ((hn == "if-match") || (hn == "when-match")) {
            xae_mtp_ifmatch_form(f, (hn == "if-match"), sc, mlex, env)
        } else if ((hn == "def") ||
            (hn == "defun") ||
            (hn == "def-") ||
            (hn == "defun-local") ||
            (hn == "defmacro")) {
            xae_mtp_def(f, sc, mlex, env)
        } else if (hn == "cond") {
            cons(head(f), xae_mtp_cond_cls(tail(f), sc, mlex, env, None))
        } else if (hn == "case") {
            if pairp(tail(f)) {
                cons(
                    head(f),
                    cons(xae_mtp_sub(nth(1, f), sc, mlex, env), xae_mtp_case_cls(tail(tail(f)), sc, mlex, env, None))
                )
            } else {
                f
            }
        } else if (hn == "match") {
            if pairp(tail(f)) {
                cons(
                    head(f),
                    cons(
                        xae_mtp_sub(nth(1, f), sc, mlex, env),
                        xae_mtp_match_cls(tail(tail(f)), None, sc, mlex, env, None)
                    )
                )
            } else {
                f
            }
        } else if (hn == "recv-match") {
            cons(head(f), xae_mtp_match_cls(tail(f), true, sc, mlex, env, None))
        } else if ((hn == "if") ||
            (hn == "and") ||
            (hn == "or") ||
            (hn == "progn") ||
            (hn == "__xa_while") ||
            (hn == "catch-return") ||
            (hn == "return-val") ||
            (hn == "values") ||
            (hn == "with-arena") ||
            (hn == "future") ||
            (hn == "->>")) {
            cons(head(f), xae_mtp_list(tail(f), sc, mlex, env))
        } else {
            cons(xae_mtp_call_head(head(f), sc, env), xae_mtp_list(tail(f), sc, mlex, env))
        }
    }
}

/// names a template defines itself (def/defun/defmacro heads at any depth): they belong to the use site
pub fn xae_mtp_def_names(stk: Val, sc: Val) -> Val {
    if stk.is_none() {
        sc
    } else if pairp(head(stk)).is_none() {
        xae_mtp_def_names(tail(stk), sc)
    } else {
        let x = head(stk);
        let hd = head(x);
        let hn = (if symbolp(hd) { string_downcase(hd.to_string()) } else { "" });
        let dnm = if (((hn == "def") ||
                    (hn == "defun") ||
                    (hn == "def-") ||
                    (hn == "defun-local") ||
                    (hn == "defmacro")) &&
                pairp(tail(x))) {
            xae_def_hdr_name(nth(1, x))
        } else {
            None
        };
        let sc2 = (if (!dnm.is_none()) { map_put(sc, string_downcase(dnm.to_string()), true) } else { sc });
        xae_mtp_def_names(cons(head(x), cons(tail(x), tail(stk))), sc2)
    }
}

/// Entry point for hygienic module template rewriting, pre-seeding scope with use-site def names in the template.
pub fn xae_mod_tpl_root(form: Val, mlex: Val, env: Val) -> Val {
    xae_mtp_expr(form, xae_mtp_def_names(vec![form], HashMap::new()), mlex, env)
}

/// Rewrites expressions inside unquote holes within a quasiquoted vector literal.
pub fn xae_mod_rw_qq_vec(v: Val, i: Val, n: Val, depth: Val, lex: Val, env: Val, acc: Val) -> Val {
    if (i >= n) {
        apply(vec, reverse(acc))
    } else {
        xae_mod_rw_qq_vec(v, al_wrap((i + 1)), n, depth, lex, env, cons(xae_mod_rw_qq(al_at(v, i), depth, lex, env), acc))
    }
}

/// Non-template quasiquote rewriter that leaves template data untouched and rewrites only depth-0 unquote holes.
pub fn xae_mod_rw_qq(form: Val, depth: Val, lex: Val, env: Val) -> Val {
    if vecp(form) {
        xae_mod_rw_qq_vec(form, 0, form.len(), depth, lex, env, None)
    } else if (!pairp(form)) {
        form
    } else {
        let hd = head(form);
        let tl = tail(form);
        if (symbolp(hd) &&
            ((string_downcase(hd.to_string()) == "unquote") ||
                (string_downcase(hd.to_string()) == "unquote-splicing")) &&
            pairp(tl) &&
            tail(tl).is_none()) {
            if (depth == 0) {
                vec![hd, xae_mod_rw_expr(head(tl), lex, env)]
            } else {
                vec![hd, xae_mod_rw_qq(head(tl), al_wrap((depth - 1)), lex, env)]
            }
        } else if (symbolp(hd) &&
            (string_downcase(hd.to_string()) == "quasiquote") &&
            pairp(tl) &&
            tail(tl).is_none()) {
            vec![hd, xae_mod_rw_qq(head(tl), al_wrap((depth + 1)), lex, env)]
        } else {
            cons(xae_mod_rw_qq(hd, depth, lex, env), xae_mod_rw_qq(tl, depth, lex, env))
        }
    }
}

/// macro-time code (a defmacro body, a macro-time helper copy) calls a flowing module helper through its
/// macro-time copy `<mod>/__xa_mh_<name>`; the helper's own run-time definition is never altered
pub fn xae_mod_rw_csym(s: Val, lex: Val, env: Val, callp: Val) -> Val {
    let r = xae_mod_rw_sym(s, lex, None, env);
    if (al_truthy(&(callp)) &&
        (env.len() > 10) &&
        (!((al_at(env, 7)).is_none())) &&
        (!((al_at(env, 0)).is_none())) &&
        symbolp(s) &&
        (!s.is_none())) {
        let nm = string_downcase(s.to_string());
        if ((!lex.contains_key(nm)) &&
            (al_at(env, 10)).contains_key(nm) &&
            (string_downcase(r.to_string()) == concat(al_at(env, 0), "/", nm))) {
            string_to_symbol(concat(al_at(env, 0), "/__xa_mh_", nm))
        } else {
            r
        }
    } else {
        r
    }
}

/// A let-shaped datum is rewritten as a binding form only if every entry is (lhs rhs).
pub fn xae_mod_bnds_pair_list_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else {
        let b = head(xs);
        if pairp(b) {
            if pairp(tail(b)) {
                (if tail(tail(b)).is_none() { xae_mod_bnds_pair_list_p(tail(xs)) } else { None })
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Clause walkers require a proper list of nonempty proper clauses, not raw macro data.
pub fn xae_mod_all_proper_pairs_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else if (pairp(head(xs)) && al_truthy(&(xae_proper_list_p(head(xs))))) {
        xae_mod_all_proper_pairs_p(tail(xs))
    } else {
        None
    }
}

/// Rewrites module expressions without applying special-form walkers to opaque macro arguments.
pub fn xae_mod_rw_expr(expr: Val, lex: Val, env: Val) -> Val {
    if (!pairp(expr)) {
        if symbolp(expr) {
            xae_mod_rw_csym(expr, lex, env, true)
        } else {
            expr
        }
    } else if (!al_truthy(&(xae_proper_list_p(tail(expr))))) {
        expr
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if (!symbolp(hd)) {
            xae_mod_rw_exprs(expr, lex, env)
        } else {
            let hn = string_downcase(hd.to_string());
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                if ((hn == "quote") &&
                    (env.len() > 7) &&
                    (!((al_at(env, 7)).is_none())) &&
                    pairp(args) &&
                    al_truthy(&(xae_mfl_memq(expr, al_at(env, 8))))) {
                    vec![hd, xae_mtp_sym(head(args), HashMap::new(), env)]
                } else {
                    expr
                }
            } else if (hn == "quasiquote") {
                if (!(pairp(args) && tail(args).is_none())) {
                    xae_raise("Malformed quasiquote: expects 1 argument")
                } else {
                    vec![
                        hd,
                        if ((env.len() > 7) &&
                                (!((al_at(env, 7)).is_none())) &&
                                al_truthy(&(xae_mfl_memq(expr, al_at(env, 8))))) {
                            xae_mod_tpl_root(head(args), lex, env)
                        } else {
                            xae_mod_rw_qq(head(args), 0, lex, env)
                        }
                    ]
                }
            } else if (hn == "module") {
                xae_raise("Module error: module must be at top level")
            } else if (hn == "import") {
                xae_raise("Module error: (import ...) is only allowed at top level or inside (module ...)")
            } else if (((hn == "let") || (hn == "par-let") || (hn == "let*")) &&
                pairp(args) &&
                al_truthy(&(xae_mod_bnds_pair_list_p(head(args))))) {
                let br = xae_mod_rw_let_bnds(head(args), lex, lex, (hn == "let*"), env, None);
                let rbnds = head(br);
                let blex = tail(br);
                cons(hd, cons(rbnds, xae_mod_rw_exprs(tail(args), blex, env)))
            } else if (((hn == "mv-let") || (hn == "bind")) &&
                pairp(args) &&
                pairp(tail(args)) &&
                al_truthy(&(xae_proper_list_p(head(args))))) {
                let pr = xae_mod_rw_params(head(args), lex, env);
                let nbnds = head(pr);
                let nlex = tail(pr);
                cons(
                    hd,
                    cons(
                        nbnds,
                        cons(xae_mod_rw_expr(head(tail(args)), lex, env), xae_mod_rw_exprs(tail(tail(args)), nlex, env))
                    )
                )
            } else if ((hn == "lambda") && pairp(args) && al_truthy(&(xae_proper_list_p(head(args))))) {
                let pr = xae_mod_rw_params(head(args), lex, env);
                let nparams = head(pr);
                let nlex = tail(pr);
                let after = tail(args);
                let hasret = (
                    pairp(after) &&
                    (
                        symbolp(head(after)) &&
                        ((string_downcase(head(after).to_string()) == "->") && pairp(tail(after)))
                    )
                );
                if al_truthy(&(hasret)) {
                    let nret = xae_mod_rw_ret_sig(head(tail(after)), nlex, env);
                    cons(
                        hd,
                        cons(nparams, cons(head(after), cons(nret, xae_mod_rw_exprs(tail(tail(after)), nlex, env))))
                    )
                } else {
                    cons(hd, cons(nparams, xae_mod_rw_exprs(after, nlex, env)))
                }
            } else if ((hn == "case") && pairp(args) && al_truthy(&(xae_mod_all_proper_pairs_p(tail(args))))) {
                cons(
                    hd,
                    cons(xae_mod_rw_expr(head(args), lex, env), xae_mod_rw_case_cls(tail(args), lex, env, None))
                )
            } else if ((hn == "cond") && al_truthy(&(xae_mod_all_proper_pairs_p(args)))) {
                cons(hd, xae_mod_rw_cond_cls(args, lex, env, None))
            } else if ((hn == "match") && pairp(args) && al_truthy(&(xae_mod_all_proper_pairs_p(tail(args))))) {
                cons(
                    hd,
                    cons(xae_mod_rw_expr(head(args), lex, env), xae_mod_rw_match_cls(tail(args), None, lex, env, None))
                )
            } else if ((hn == "recv-match") && al_truthy(&(xae_mod_all_proper_pairs_p(args)))) {
                cons(hd, xae_mod_rw_match_cls(args, true, lex, env, None))
            } else if (((hn == "if-some") || (hn == "when-some")) && pairp(args) && pairp(tail(args))) {
                xae_t18_mod_rw_some(hd, hn, args, lex, env)
            } else if (((hn == "if-match") || (hn == "when-match")) &&
                pairp(args) &&
                pairp(tail(args)) &&
                pairp(tail(tail(args)))) {
                xae_t18_mod_rw_ifmatch(hd, hn, args, lex, env)
            } else if (hn == "pack-dyn") {
                xae_t18b_mod_rw_pack_dyn(hd, args, lex, env)
            } else if ((hn == "if") ||
                (hn == "and") ||
                (hn == "or") ||
                (hn == "progn") ||
                (hn == "catch-return") ||
                (hn == "return-val") ||
                (hn == "values") ||
                (hn == "with-arena") ||
                (hn == "future") ||
                (hn == "->>") ||
                (hn == "let") ||
                (hn == "let*") ||
                (hn == "par-let") ||
                (hn == "mv-let") ||
                (hn == "bind") ||
                (hn == "lambda") ||
                (hn == "case") ||
                (hn == "cond") ||
                (hn == "match") ||
                (hn == "recv-match") ||
                (hn == "if-some") ||
                (hn == "when-some") ||
                (hn == "if-match") ||
                (hn == "when-match")) {
                cons(hd, xae_mod_rw_exprs(args, lex, env))
            } else if ((hn == "setq") || (hn == "defvar") || (hn == "while")) {
                xae_raise(concat("Pure error: Alien is strictly pure; ", hn, " is not supported"))
            } else {
                let nhd = xae_mod_rw_csym(hd, lex, env, xae_mfl_memq(expr, al_at(env, 8)));
                cons(nhd, xae_mod_rw_exprs(args, lex, env))
            }
        }
    }
}

/// Tail-recursively applies xae-mod-rw-expr across a list of expressions.
pub fn xae_mod_rw_exprs_loop(xs: Val, lex: Val, env: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xae_mod_rw_exprs_loop(tail(xs), lex, env, cons(xae_mod_rw_expr(head(xs), lex, env), acc))
    }
}

/// Rewrites a list of module expressions under the current lexical shadowing map.
pub fn xae_mod_rw_exprs(xs: Val, lex: Val, env: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        xae_mod_rw_exprs_loop(xs, lex, env, None)
    }
}

/// Merges local module type arities with exported types brought in via unqualified imports.
pub fn xae_mod_all_types_map(env: Vec<Val>) -> XaeStrIntMap {
    let typmap = al_at(env, 2);
    let unqual = al_at(env, 4);
    let modmap = al_at(env, 6);
    xae_mod_collect_typs_unqual(map_keys(unqual), unqual, modmap, typmap)
}

/// Populates a type-arity map with every unqualified-imported symbol that names an exported struct or data type.
pub fn xae_mod_collect_typs_unqual(ks: XaeStrList, unqual: HashMap<String, XaeStrPair>, modmap: HashMap<String, Vec<Val>>, acc: XaeStrIntMap) -> XaeStrIntMap {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let tmod = head(unqual.get(k));
        if al_truthy(&(xae_mod_is_exported_type_p(tmod, k, modmap))) {
            let mrec = modmap.get(tmod);
            let ar0 = (if mrec.is_none() { 0 } else { (al_at(mrec, 2)).get(k) });
            let ar = (if numberp(ar0) { ar0 } else { 0 });
            xae_mod_collect_typs_unqual(tail(ks), unqual, modmap, map_put(acc, k, ar))
        } else {
            xae_mod_collect_typs_unqual(tail(ks), unqual, modmap, acc)
        }
    }
}

/// Resolves the generic parameter arity of a local or alias/module-qualified type name.
pub fn xae_mod_lookup_type_arity(hs: Val, typs: Val, aliases: Val, modmap: Val) -> Val {
    let sl = xae_mod_last_slash(hs, 0, -1);
    if ((sl > 0) && (al_wrap((sl + 1)) < hs.len())) {
        let pfx = (&hs[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let mem = (&hs[al_wrap((sl + 1))..hs.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let ah = (if aliases.is_none() { None } else { aliases.get(pfx) });
        let tm = (if ah.is_none() { pfx } else { al_at(ah, 0) });
        let mrec = (if modmap.is_none() { None } else { modmap.get(tm) });
        if mrec.is_none() {
            None
        } else {
            (al_at(mrec, 2)).get(mem)
        }
    } else {
        typs.get(hs)
    }
}

/// Checks that every argument in a module-level compound type expression is a valid type expression.
pub fn xae_mod_type_expr_list_p(xs: Val, typs: Val, aliases: Val, modmap: Val, tpset: Val) -> Val {
    if xs.is_none() {
        true
    } else if (pairp(xs) && al_truthy(&(xae_mod_type_expr_p(head(xs), typs, aliases, modmap, tpset)))) {
        xae_mod_type_expr_list_p(tail(xs), typs, aliases, modmap, tpset)
    } else {
        None
    }
}

/// Module-pass predicate distinguishing valid type expressions from return-type refinement pairs (T pred).
pub fn xae_mod_type_expr_p(expr: Val, typs: Val, aliases: Val, modmap: Val, tpset: Val) -> Val {
    if symbolp(expr) {
        let ls = if al_truthy(&(xae_t21a_sym_amp_p(expr))) {
            (&string_downcase(expr.to_string())[1..expr.to_string().len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            xae_unbang_type_str(expr)
        };
        al_or(
            xae_atomic_type_sym_p(expr),
            || al_or(
                (if al_truthy(&(xae_sym_bang_p(expr))) { xae_type_fbip_base_p(ls) } else { None }),
                || if tpset.contains_key(string_downcase(expr.to_string())) {
                    true
                } else {
                    {
                        let ar = xae_mod_lookup_type_arity(ls, typs, aliases, modmap);
                        ((!ar.is_none()) && (ar == 0))
                    }
                }
            )
        )
    } else if al_truthy(&(xae_t12_quote_type_p(expr))) {
        (!xae_t12_singleton_name(expr).is_none())
    } else if (al_truthy(&(xae_t12_refine_shape_p(expr))) &&
        al_truthy(&(xae_t12_mod_refine_base_arity_p(head(expr), typs, aliases, modmap, tpset)))) {
        true
    } else if (pairp(expr) &&
        (xae_proper_list_len_loop(expr, 0) >= 0) &&
        symbolp(head(expr)) &&
        (!head(expr).is_none()) &&
        (!(al_eq(head(expr), true)))) {
        let hd = head(expr);
        let args = tail(expr);
        let raw_s = string_downcase(hd.to_string());
        let is_bang = xae_sym_bang_p(hd);
        let s = xae_unbang_type_str(hd);
        let n = xae_proper_list_len_loop(args, 0);
        if al_truthy(&(xae_t15_record_head_p(s))) {
            true
        } else if (s == "dyn") {
            (n == 1)
        } else if (al_truthy(&(is_bang)) && (s == "vec")) {
            if al_truthy(&(if (n == 1) {
                    true
                } else {
                    (if (n == 2) { xae_vec_len_ok_p(head(tail(args))) } else { None })
                })) {
                xae_mod_type_expr_p(head(args), typs, aliases, modmap, tpset)
            } else {
                None
            }
        } else if (al_truthy(&(is_bang)) && (s == "map")) {
            (if (n == 2) { xae_mod_type_expr_list_p(args, typs, aliases, modmap, tpset) } else { None })
        } else if (al_truthy(&(is_bang)) && al_truthy(&(xae_typed_vec_head_p(s)))) {
            (if (n == 1) { xae_vec_len_ok_p(head(args)) } else { None })
        } else if ((al_truthy(&(is_bang)) || al_truthy(&(xae_t21a_sym_amp_p(hd)))) &&
            al_truthy(&({
                let ar = xae_mod_lookup_type_arity((&raw_s[1..raw_s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), typs, aliases, modmap);
                ((!ar.is_none()) && ((ar > 0) && (n == ar)))
            }))) {
            xae_mod_type_expr_list_p(args, typs, aliases, modmap, tpset)
        } else if al_truthy(&(is_bang)) {
            None
        } else if (s == "vec") {
            if al_truthy(&(if (n == 1) {
                    true
                } else {
                    (if (n == 2) { xae_vec_len_ok_p(head(tail(args))) } else { None })
                })) {
                xae_mod_type_expr_p(head(args), typs, aliases, modmap, tpset)
            } else {
                None
            }
        } else if al_truthy(&(xae_typed_vec_head_p(s))) {
            (if (n == 1) { xae_vec_len_ok_p(head(args)) } else { None })
        } else if ((s == "list") || (s == "pvec") || (s == "?") || (s == "future")) {
            (if (n == 1) { xae_mod_type_expr_p(head(args), typs, aliases, modmap, tpset) } else { None })
        } else if ((s == "map") || (s == "pair")) {
            (if (n == 2) { xae_mod_type_expr_list_p(args, typs, aliases, modmap, tpset) } else { None })
        } else if ((s == "values") || (s == "tuple")) {
            (if (n >= 1) { xae_mod_type_expr_list_p(args, typs, aliases, modmap, tpset) } else { None })
        } else if (s == "struct") {
            (if (n == 1) { xae_mod_type_expr_p(head(args), typs, aliases, modmap, tpset) } else { None })
        } else if ((s == "fn") || (s == "function")) {
            if al_truthy(&((if (n == 2) { true } else { (if (n == 3) { xae_fn_eff_shape_p(nth(2, args)) } else { None }) }))) {
                if (xae_proper_list_len_loop(head(args), 0) >= 0) {
                    if al_truthy(&(xae_mod_type_expr_list_p(head(args), typs, aliases, modmap, tpset))) {
                        xae_mod_type_expr_p(head(tail(args)), typs, aliases, modmap, tpset)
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
            let ar = xae_mod_lookup_type_arity(raw_s, typs, aliases, modmap);
            if (!ar.is_none()) {
                if (ar > 0) {
                    (if (n == ar) { xae_mod_type_expr_list_p(args, typs, aliases, modmap, tpset) } else { None })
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
}

/// Rewrites a function's -> return type and optional refinement predicate (binding result in scope). A compound head
/// (an inline spec, `(? spec)`) heads no type application, so `(T pred)` with one and a predicate-shaped `pred` (a call
/// form, never a quoted datum, or a `result` that no type parameter or 0-arity type hides) is a refinement whose head
/// keeps the parameters and `result` in scope too, as the compiler's `xa-mod-rw-ret-sig` reads it: qualified with an
/// empty scope, a parameter `lim` read by `-> ((i64 p (funcall lim p)) (< result 10))` became the module helper `m/lim`.
/// A record return keeps that scope for its field specs (`xae-mod-rw-type-lex`), and so does a container return, whose
/// element specs read `lim` in `-> (vec (i64 p (funcall lim p)))`; a container whose element types reach a spec
/// (`xae-t12-mod-ctr-spec-p`) is that type even when the spec reads `result`: as a predicate, `(i64 p (> p (len result)))`
/// had its binder `p` qualified like a module helper.
pub fn xae_mod_rw_ret_sig(rawret: Val, lex: Val, env: Val) -> Val {
    let typs = xae_mod_all_types_map(env);
    let aliases = al_at(env, 5);
    let modmap = al_at(env, 6);
    let tpset = xae_mod_env_tpset(env);
    if (pairp(rawret) && (xae_proper_list_len_loop(rawret, 0) == 2)) {
        let t0 = head(rawret);
        let p0 = head(tail(rawret));
        let res_tp = tpset.contains_key("result");
        let res_ty = {
            let ar = xae_mod_lookup_type_arity("result", typs, aliases, modmap);
            ((!ar.is_none()) && (ar == 0))
        };
        let t0_non_atomic = if symbolp(t0) {
            if (!t0.is_none()) {
                {
                    let ts = string_downcase(t0.to_string());
                    if (ts == "values") {
                        true
                    } else {
                        if (ts == "fn") {
                            true
                        } else {
                            if (ts == "function") {
                                true
                            } else {
                                if (ts == "struct") {
                                    true
                                } else {
                                    if (ts == "dyn") {
                                        true
                                    } else {
                                        if (ts == "?") {
                                            true
                                        } else {
                                            (if (ts == "tuple") { true } else { xae_t15_record_head_p(ts) })
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                None
            }
        } else {
            None
        };
        let has_res = (if (!al_truthy(&(res_tp))) { xae_ret_mentions_result_p(p0) } else { None });
        if (pairp(t0) &&
            ((pairp(p0) && (!al_truthy(&(xae_t12_quote_type_p(p0))))) ||
                (al_eq(p0, sym("result")) && (!al_truthy(&(res_tp))) && (!al_truthy(&(res_ty)))))) {
            vec![
                xae_mod_rw_type_lex(t0, tpset, env, map_put(lex, "result", true)),
                xae_mod_rw_expr(p0, map_put(lex, "result", true), env)
            ]
        } else if ((!al_truthy(&(res_tp))) &&
            (!al_truthy(&(res_ty))) &&
            (!al_truthy(&(t0_non_atomic))) &&
            al_eq(p0, sym("result"))) {
            vec![xae_mod_rw_type(t0, tpset, env), xae_mod_rw_expr(p0, map_put(lex, "result", true), env)]
        } else if (!pairp(p0)) {
            xae_mod_rw_type(rawret, tpset, env)
        } else if (symbolp(t0) && (!t0.is_none())) {
            let ts = string_downcase(t0.to_string());
            if ((ts == "values") || (ts == "?") || al_truthy(&(xae_t15_record_head_p(ts)))) {
                xae_mod_rw_type_lex(rawret, tpset, env, map_put(lex, "result", true))
            } else if ((ts == "fn") || (ts == "function") || (ts == "struct") || (ts == "dyn") || (ts == "tuple")) {
                xae_mod_rw_type(rawret, tpset, env)
            } else if ((ts == "list") ||
                (ts == "vec") ||
                (ts == "pvec") ||
                (ts == "!vec") ||
                (ts == "map") ||
                (ts == "!map") ||
                (ts == "pair") ||
                (ts == "future")) {
                if ((al_truthy(&(has_res)) || al_truthy(&(xae_ret_pred_head_p(p0)))) &&
                    (!(al_truthy(&(xae_t12_mod_ctr_spec_p(rawret, tpset, env)))))) {
                    vec![xae_mod_rw_type(t0, tpset, env), xae_mod_rw_expr(p0, map_put(lex, "result", true), env)]
                } else {
                    xae_mod_rw_type_lex(rawret, tpset, env, map_put(lex, "result", true))
                }
            } else {
                let ar = xae_mod_lookup_type_arity(ts, typs, aliases, modmap);
                if ((!ar.is_none()) && (ar > 0)) {
                    if ((ar == 1) &&
                        (!al_truthy(&(has_res))) &&
                        al_truthy(&(xae_mod_type_expr_p(p0, typs, aliases, modmap, tpset)))) {
                        xae_mod_rw_type(rawret, tpset, env)
                    } else if al_truthy(&(has_res)) {
                        vec![xae_mod_rw_type(t0, tpset, env), xae_mod_rw_expr(p0, map_put(lex, "result", true), env)]
                    } else {
                        xae_mod_rw_type(rawret, tpset, env)
                    }
                } else if al_truthy(&(xae_mod_type_expr_p(rawret, typs, aliases, modmap, tpset))) {
                    xae_mod_rw_type(rawret, tpset, env)
                } else {
                    vec![xae_mod_rw_type(t0, tpset, env), xae_mod_rw_expr(p0, map_put(lex, "result", true), env)]
                }
            }
        } else {
            vec![xae_mod_rw_type(t0, tpset, env), xae_mod_rw_expr(p0, map_put(lex, "result", true), env)]
        }
    } else {
        xae_mod_rw_type_lex(rawret, tpset, env, map_put(lex, "result", true))
    }
}

/// Rewrites leading requires/decreases/ensures contract clauses (binding result in ensures) followed by body forms.
pub fn xae_mod_rw_contracts_body(xs: Val, lex: Val, env: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let f = head(xs);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "ensures") {
                xae_mod_rw_contracts_body(tail(xs), lex, env, cons(cons(head(f), xae_mod_rw_exprs(tail(f), map_put(lex, "result", true), env)), acc))
            } else if ((hn == "requires") || (hn == "decreases")) {
                xae_mod_rw_contracts_body(tail(xs), lex, env, cons(cons(head(f), xae_mod_rw_exprs(tail(f), lex, env)), acc))
            } else {
                append(reverse(acc), xae_mod_rw_exprs(xs, lex, env))
            }
        } else {
            append(reverse(acc), xae_mod_rw_exprs(xs, lex, env))
        }
    }
}

/// the same environment in macro-time mode: templates are qualified and flowing helpers are called through their copies
pub fn xae_mod_env_mt(env: Val) -> Val {
    vec![
        al_at(env, 0),
        al_at(env, 1),
        al_at(env, 2),
        al_at(env, 3),
        al_at(env, 4),
        al_at(env, 5),
        al_at(env, 6),
        true,
        al_at(env, 8),
        al_at(env, 9),
        al_at(env, 10),
        xae_mod_env_tpset(env),
        al_vec_get_or(env, 12, HashMap::new())
    ]
}

/// names of the module's function definitions that some flowing position names (they get a macro-time copy)
pub fn xae_mfl_copyset(forms: Val, fv: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        xae_mfl_copyset(tail(forms), fv, {
            let dnm = if (pairp(f) &&
                    symbolp(head(f)) &&
                    pairp(tail(f)) &&
                    pairp(tail(tail(f))) &&
                    al_truthy(&({
                        let hn = string_downcase(head(f).to_string());
                        ((hn == "def") || ((hn == "defun") || ((hn == "def-") || (hn == "defun-local"))))
                    }))) {
                xae_def_hdr_name(head(tail(f)))
            } else {
                None
            };
            if ((!dnm.is_none()) && fv.contains_key(string_downcase(dnm.to_string()))) {
                map_put(acc, string_downcase(dnm.to_string()), true)
            } else {
                acc
            }
        })
    }
}

/// Rewrites a def/defun/def-/defun-local definition, qualifying its name, params, return sig, contracts, and body.
pub fn xae_mod_rw_def_form(f: Val, env: Val) -> Val {
    let curmod = al_at(env, 0);
    let hdr = head(tail(f));
    let hinfo = xae_parse_fn_hdr(hdr);
    let fnm = al_at(hinfo, 0);
    let tpset = al_at(hinfo, 2);
    let nfnm = if curmod.is_none() {
        fnm
    } else {
        string_to_symbol(concat(curmod, "/", string_downcase(fnm.to_string())))
    };
    let nhdr = (if pairp(hdr) { cons(nfnm, tail(xae_mod_rw_def_hdr_cons(hdr, env))) } else { nfnm });
    let env1 = xae_mod_env_with_tpset(env, tpset);
    let pr = xae_mod_rw_params(nth(2, f), HashMap::new(), env1);
    let nparams = head(pr);
    let lex0 = tail(pr);
    let after = tail(tail(tail(f)));
    let hasret = (pairp(after) && (symbolp(head(after)) && (string_downcase(head(after).to_string()) == "->")));
    let nret = (if al_truthy(&(hasret)) { xae_mod_rw_ret_sig(head(tail(after)), lex0, env1) } else { None });
    let after1 = (if al_truthy(&(hasret)) { tail(tail(after)) } else { after });
    let hascap = if pairp(after1) {
        if pairp(tail(after1)) {
            al_or(
                xae_sym_bang_p(head(after1)),
                || (if pairp(head(after1)) { xae_sym_bang_p(head(head(after1))) } else { None })
            )
        } else {
            None
        }
    } else {
        None
    };
    let rawcap = (if al_truthy(&(hascap)) { head(after1) } else { None });
    let rem = (if al_truthy(&(hascap)) { tail(after1) } else { after1 });
    let nbody = xae_mod_rw_contracts_body(rem, lex0, env1, None);
    let withcap = (if al_truthy(&(hascap)) { cons(rawcap, nbody) } else { nbody });
    let nrest = (if al_truthy(&(hasret)) { cons(sym("->"), cons(nret, withcap)) } else { withcap });
    cons(head(f), cons(nhdr, cons(nparams, nrest)))
}

/// Rewrites field type annotations inside a module struct or ADT variant declaration, keeping extra spec elements and an
/// improper tail verbatim so the expanded declaration is still rejected exactly as it would be at top level.
pub fn xae_mod_rw_struct_fields(fields: Val, tpset: Val, env: Val, acc: Val) -> Val {
    if fields.is_none() {
        reverse(acc)
    } else if (!pairp(fields)) {
        xae_rev_onto(acc, fields)
    } else {
        let sp = head(fields);
        if (pairp(sp) && pairp(tail(sp))) {
            xae_mod_rw_struct_fields(tail(fields), tpset, env, cons(
                cons(
                    head(sp),
                    cons(
                        xae_mod_rw_type_lex(head(tail(sp)), tpset, env, xae_t12_field_lex(sp)),
                        xae_t12_mod_rw_field_tail(sp, env)
                    )
                ),
                acc
            ))
        } else {
            xae_mod_rw_struct_fields(tail(fields), tpset, env, cons(sp, acc))
        }
    }
}

/// Prepends the reversed accumulator onto tail (restoring source order before an improper tail).
pub fn xae_rev_onto(acc: Val, tail_2: Val) -> Val {
    if pairp(acc) {
        xae_rev_onto(tail(acc), cons(head(acc), tail_2))
    } else {
        tail_2
    }
}

/// Auto-promotes bare-symbol field specs naming a 0-arity module/imported/outer type, in-scope value generic
/// type parameter, or nullary builtin value type to `(<low> <Type>)` before module qualification, preserving
/// improper tails verbatim so malformed field lists stay rejected.
pub fn xae_mod_promote_fields(fields: Val, typs: Val, tpset: Val, acc: Val) -> Val {
    if fields.is_none() {
        reverse(acc)
    } else if (!pairp(fields)) {
        xae_rev_onto(acc, fields)
    } else {
        let sp = head(fields);
        let bare = (symbolp(sp) && ((!sp.is_none()) && (!(al_eq(sp, true)))));
        if bare.is_none() {
            xae_mod_promote_fields(tail(fields), typs, tpset, cons(sp, acc))
        } else {
            let fnm = string_downcase(sp.to_string());
            let ar = typs.get(fnm);
            let prom = (if numberp(ar) { (ar == 0) } else { (if (tpset.contains_key(fnm) && (fnm.len() > 0) && (!(al_at(fnm, 0) == 33))) { true } else { xae_promotable_builtin_p(sp) }) });
            xae_mod_promote_fields(tail(fields), typs, tpset, cons((if al_truthy(&(prom)) { vec![string_to_symbol(fnm), sp] } else { sp }), acc))
        }
    }
}

/// Rewrites ADT variant constructors and field types, auto-promoting bare 0-arity type fields before qualifying
/// variant names and field types, and keeping malformed variants and improper tails verbatim.
pub fn xae_mod_rw_data_vars(vars: Val, curmod: Val, typs: Val, tpset: Val, env: Val, acc: Val) -> Val {
    if vars.is_none() {
        reverse(acc)
    } else if (!pairp(vars)) {
        xae_rev_onto(acc, vars)
    } else {
        let v = head(vars);
        if symbolp(v) {
            let vn = string_downcase(v.to_string());
            let nv = (if curmod.is_none() { v } else { string_to_symbol(concat(curmod, "/", vn)) });
            xae_mod_rw_data_vars(tail(vars), curmod, typs, tpset, env, cons(nv, acc))
        } else if pairp(v) {
            let vn = string_downcase(head(v).to_string());
            let nv = (if curmod.is_none() { head(v) } else { string_to_symbol(concat(curmod, "/", vn)) });
            let fspecs = xae_mod_promote_fields(tail(v), typs, tpset, None);
            let rfs = xae_mod_rw_struct_fields(fspecs, tpset, env, None);
            xae_mod_rw_data_vars(tail(vars), curmod, typs, tpset, env, cons(cons(nv, rfs), acc))
        } else {
            xae_mod_rw_data_vars(tail(vars), curmod, typs, tpset, env, cons(v, acc))
        }
    }
}

/// Qualifies a bare or generic struct/data header type name with the enclosing module prefix.
pub fn xae_mod_rw_top_hdr(hdr: Val, curmod: Val) -> Val {
    if curmod.is_none() {
        hdr
    } else if symbolp(hdr) {
        string_to_symbol(concat(curmod, "/", string_downcase(hdr.to_string())))
    } else {
        cons(string_to_symbol(concat(curmod, "/", string_downcase(head(hdr).to_string()))), tail(hdr))
    }
}

/// the macro-time copy of a flowing helper definition: same source, qualified templates, copy-calling, fresh name
pub fn xae_mod_rw_def_copy(f: Val, env: Val) -> Val {
    let curmod = al_at(env, 0);
    let hdr = head(tail(f));
    let fnm = xae_def_hdr_name(hdr);
    let lowfn = (if fnm.is_none() { "" } else { string_downcase(fnm.to_string()) });
    if ((!curmod.is_none()) &&
        (!fnm.is_none()) &&
        (env.len() > 10) &&
        (al_at(env, 10)).contains_key(lowfn)) {
        let mhsym = string_to_symbol(concat("__xa_mh_", lowfn));
        let mhhdr = (if pairp(hdr) { cons(mhsym, tail(hdr)) } else { mhsym });
        let cf = xae_mod_rw_def_form(cons(head(f), cons(mhhdr, tail(tail(f)))), xae_mod_env_mt(env));
        cons(sym("defun-local"), tail(cf))
    } else {
        None
    }
}

/// Qualifies a trait binder or a method of the named trait under the declaring module.
/// Rejects a source slash rather than letting a binder claim another module's name.
// local
fn xae_mod_qualify_trait_binder(s: Symbol, curmod: Val, tdisp: Val) -> Symbol {
    let nm = string_downcase(s.to_string());
    if (string_find(nm, "/", 0) >= 0) {
        xae_raise(
            if tdisp.is_none() {
                concat("Trait error: invalid trait name ", nm)
            } else {
                concat("Trait error: invalid method name ", nm, " in trait ", tdisp)
            }
        )
    } else if curmod.is_none() {
        string_to_symbol(nm)
    } else {
        string_to_symbol(concat(curmod, "/", nm))
    }
}

/// Qualifies the `requires` / `ensures` / `decreases` clauses of a trait method signature (no body follows them,
/// so unlike a function's contracts every remaining clause is one).
pub fn xae_mod_rw_trait_ctrs(cs: Val, lex: Val, env: Val, acc: Val) -> Val {
    if (!pairp(cs)) {
        reverse(acc)
    } else {
        let c = head(cs);
        if (pairp(c) && symbolp(head(c)) && al_truthy(&(xae_proper_list_p(c)))) {
            let elex = if (string_downcase(head(c).to_string()) == "ensures") {
                map_put(lex, "result", true)
            } else {
                lex
            };
            xae_mod_rw_trait_ctrs(tail(cs), lex, env, cons(cons(head(c), xae_mod_rw_exprs(tail(c), elex, env)), acc))
        } else {
            xae_mod_rw_trait_ctrs(tail(cs), lex, env, cons(c, acc))
        }
    }
}

/// Qualifies the `-> R [!eff] [contracts ...]` tail of one trait method signature, leaving a malformed tail for
/// the trait validator to report. The return goes through `xae-mod-rw-ret-sig`, as an impl method's does (`tpset` rides
/// on the env): read as a plain type, a `-> (i64 (pos-p result))` return left `pos-p` bare while the impl's became
/// `m/pos-p`, and every impl was rejected for returning a different type.
pub fn xae_mod_rw_trait_msig(rest: Val, lex: Val, tpset: Val, env: Val) -> Val {
    if (!(pairp(rest) &&
        symbolp(head(rest)) &&
        (!head(rest).is_none()) &&
        (string_downcase(head(rest).to_string()) == "->") &&
        pairp(tail(rest)))) {
        rest
    } else {
        let nret = xae_mod_rw_ret_sig(head(tail(rest)), lex, xae_mod_env_with_tpset(env, tpset));
        let tail_2 = tail(tail(rest));
        let has = (if pairp(tail_2) { xae_trait_cap_form_p(head(tail_2)) } else { None });
        let ctrs = xae_mod_rw_trait_ctrs((if al_truthy(&(has)) { tail(tail_2) } else { tail_2 }), lex, env, None);
        let wcap = (if al_truthy(&(has)) { cons(head(tail_2), ctrs) } else { ctrs });
        cons(head(rest), cons(nret, wcap))
    }
}

/// Qualifies one `(m ((x a) ...) -> R ...)` trait method declaration: its name becomes a member of the enclosing
/// module and every type and contract expression is resolved in the module's scope. A default `(def m ...)` method
/// is qualified like an impl method, with the trait's type parameter kept unqualified.
pub fn xae_mod_rw_trait_method(m: Val, curmod: Val, tpset: Val, env: Val, tdisp: String) -> Val {
    if al_truthy(&(xae_t15_assoc_form_p(m))) {
        xae_t15_mod_rw_assoc_decl(m, curmod, env, tdisp)
    } else if (pairp(m) && al_truthy(&(xae_impl_def_head_p(head(m))))) {
        xae_mod_rw_impl_method(m, curmod, xae_mod_env_with_tpset(env, tpset), tdisp)
    } else if (!(pairp(m) &&
        symbolp(head(m)) &&
        (!head(m).is_none()) &&
        al_truthy(&(xae_proper_list_p(m))) &&
        pairp(tail(m)))) {
        m
    } else {
        let nm = xae_mod_qualify_trait_binder(head(m), curmod, tdisp);
        let env1 = xae_mod_env_with_tpset(env, tpset);
        let pr = xae_mod_rw_params(head(tail(m)), HashMap::new(), env1);
        let nsig = xae_mod_rw_trait_msig(tail(tail(m)), tail(pr), tpset, env1);
        cons(nm, cons(head(pr), nsig))
    }
}

/// Resolves the trait names of a `:super` spec (one `(Eq a)` entry or a list of them) in the module's scope.
pub fn xae_mod_rw_super_spec(spec: Val, env: Val) -> Val {
    if (pairp(spec) && symbolp(head(spec)) && (!head(spec).is_none())) {
        cons(xae_mod_rw_sym(head(spec), HashMap::new(), None, env), tail(spec))
    } else if (pairp(spec) && al_truthy(&(xae_proper_list_p(spec)))) {
        xae_mod_rw_super_list(spec, env, None)
    } else {
        spec
    }
}

/// Resolves each entry of a supertrait list.
pub fn xae_mod_rw_super_list(es: Val, env: Val, acc: Val) -> Val {
    if (!pairp(es)) {
        reverse(acc)
    } else {
        xae_mod_rw_super_list(tail(es), env, cons(
            if (pairp(head(es)) && symbolp(head(head(es))) && (!head(head(es)).is_none())) {
                cons(xae_mod_rw_sym(head(head(es)), HashMap::new(), None, env), tail(head(es)))
            } else {
                head(es)
            },
            acc
        ))
    }
}

/// Qualifies every method declaration of one trait.
pub fn xae_mod_rw_trait_methods(ms: Val, curmod: Val, tpset: Val, env: Val, tdisp: String, acc: Val) -> Val {
    if (!pairp(ms)) {
        reverse(acc)
    } else {
        xae_mod_rw_trait_methods(tail(ms), curmod, tpset, env, tdisp, cons(xae_mod_rw_trait_method(head(ms), curmod, tpset, env, tdisp), acc))
    }
}

/// Qualifies a `(trait (Name a) ...)` declaration written inside `(module m ...)`: the trait becomes `m/Name`
/// and each method `m/<method>`, the names an importer of `m` reaches them by, so a trait is exported, kept
/// private and aliased exactly as a struct or a function of the same module is.
pub fn xae_mod_rw_trait_form(f: Val, env: Val) -> Val {
    let curmod = al_at(env, 0);
    let hdr = (if pairp(tail(f)) { head(tail(f)) } else { None });
    if (!(al_truthy(&(xae_proper_list_p(f))) &&
        pairp(hdr) &&
        al_truthy(&(xae_proper_list_p(hdr))) &&
        symbolp(head(hdr)) &&
        (!head(hdr).is_none()))) {
        xae_raise("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...)")
    } else {
        let tdisp = string_downcase(head(hdr).to_string());
        let nname = xae_mod_qualify_trait_binder(head(hdr), curmod, None);
        let tpset = xae_mod_tp_set(tail(hdr), HashMap::new());
        let body = tail(tail(f));
        let sup = if pairp(body) {
            (if al_truthy(&(xae_super_kw_p(head(body)))) { pairp(tail(body)) } else { None })
        } else {
            None
        };
        let nsup = if al_truthy(&(sup)) {
            vec![head(body), xae_mod_rw_super_spec(head(tail(body)), env)]
        } else {
            None
        };
        let nms = xae_mod_rw_trait_methods((if al_truthy(&(sup)) { tail(tail(body)) } else { body }), curmod, tpset, env, tdisp, None);
        cons(head(f), cons(cons(nname, tail(hdr)), append(nsup, nms)))
    }
}

/// Collects the type-parameter names of a `(Name a)` trait header, so the trait's own type parameter stays
/// unqualified in every method signature.
pub fn xae_mod_tp_set(ps: Val, acc: XaeStrSet) -> XaeStrSet {
    if (!pairp(ps)) {
        acc
    } else {
        xae_mod_tp_set(tail(ps), if (symbolp(head(ps)) && (!head(ps).is_none())) {
            map_put(acc, string_downcase(head(ps).to_string()), true)
        } else {
            acc
        })
    }
}

/// Qualifies one `(def method ((x T) ...) -> R body)` of an impl block: the method name is qualified by the
/// module writing the impl, and its signature, contracts and body are resolved in that module's scope.
pub fn xae_mod_rw_impl_method(d: Val, curmod: Val, env: Val, tdisp: String) -> Val {
    if al_truthy(&(xae_t15_assoc_form_p(d))) {
        xae_t15_mod_rw_assoc_bind(d, env)
    } else if (!(pairp(d) &&
        symbolp(head(d)) &&
        al_truthy(&(xae_proper_list_p(d))) &&
        al_truthy(&(xae_impl_def_head_p(head(d)))) &&
        pairp(tail(d)) &&
        symbolp(head(tail(d))) &&
        (!head(tail(d)).is_none()) &&
        pairp(tail(tail(d))))) {
        d
    } else {
        let nm = xae_mod_qualify_trait_binder(head(tail(d)), curmod, tdisp);
        let pr = xae_mod_rw_params(nth(2, d), HashMap::new(), env);
        let lex = tail(pr);
        let after = tail(tail(tail(d)));
        let hasret = (
            pairp(after) &&
            (
                symbolp(head(after)) &&
                ((!head(after).is_none()) && (string_downcase(head(after).to_string()) == "->"))
            )
        );
        let nret = (if al_truthy(&(hasret)) { xae_mod_rw_ret_sig(head(tail(after)), lex, env) } else { None });
        let after1 = (if al_truthy(&(hasret)) { tail(tail(after)) } else { after });
        let hascap = if pairp(after1) {
            (if pairp(tail(after1)) { xae_trait_cap_form_p(head(after1)) } else { None })
        } else {
            None
        };
        let rawcap = (if al_truthy(&(hascap)) { head(after1) } else { None });
        let rem = (if al_truthy(&(hascap)) { tail(after1) } else { after1 });
        let nbody = xae_mod_rw_contracts_body(rem, lex, env, None);
        let withcap = (if al_truthy(&(hascap)) { cons(rawcap, nbody) } else { nbody });
        let nrest = (if al_truthy(&(hasret)) { cons(sym("->"), cons(nret, withcap)) } else { withcap });
        cons(head(d), cons(nm, cons(head(pr), nrest)))
    }
}

/// Qualifies every method of one impl block.
pub fn xae_mod_rw_impl_methods(ds: Val, curmod: Val, env: Val, tdisp: String, acc: Val) -> Val {
    if (!pairp(ds)) {
        reverse(acc)
    } else {
        xae_mod_rw_impl_methods(tail(ds), curmod, env, tdisp, cons(xae_mod_rw_impl_method(head(ds), curmod, env, tdisp), acc))
    }
}

/// Qualifies an `(impl (Trait Type) ...)` declaration: the trait name resolves through the module's own
/// declarations and imports to the one canonical identity `m/Trait` (rejecting a trait module `m` keeps
/// private), and the target type through the same type scope every signature uses, so one `(trait, type)` pair
/// names one impl across the whole program wherever either side was declared.
pub fn xae_mod_rw_impl_form(f: Val, env: Val) -> Val {
    if al_truthy(&(xae_impl_par_form_p(tail(f)))) {
        xae_mod_rw_impl_par_form(f, env)
    } else {
        xae_mod_rw_impl_plain_form(f, env)
    }
}

/// Type-parameter names of a parameterized impl's `(a (b Ord) ...)` list.
pub fn xae_mod_cs_tp_set(cs: Val, acc: XaeStrSet) -> XaeStrSet {
    if (!pairp(cs)) {
        acc
    } else if (symbolp(head(cs)) &&
        (!head(cs).is_none()) &&
        (string_downcase(head(cs).to_string()) == ":where")) {
        acc
    } else {
        xae_mod_cs_tp_set(tail(cs), (if (symbolp(head(cs)) && (!head(cs).is_none())) { map_put(acc, string_downcase(head(cs).to_string()), true) } else { (if (pairp(head(cs)) && symbolp(head(head(cs))) && (!head(head(cs)).is_none())) { map_put(acc, string_downcase(head(head(cs)).to_string()), true) } else { acc }) }))
    }
}

/// Qualifies a parameterized `(impl ((a Ord) ...) (Trait (Ctor a ...)) defs ...)`: constraint and trait names resolve
/// in the module's scope, the target and method signatures keep the impl's type parameters unqualified.
pub fn xae_mod_rw_impl_par_form(f: Val, env: Val) -> Val {
    let curmod = al_at(env, 0);
    let cs = head(tail(f));
    let h = nth(2, f);
    let tdisp = string_downcase(head(h).to_string());
    let tpset = xae_mod_cs_tp_set(cs, HashMap::new());
    let env1 = xae_mod_env_with_tpset(env, tpset);
    let ncs = xae_mod_rw_hdr_tcons(cs, env, None);
    let ntr = xae_mod_rw_sym(head(h), HashMap::new(), None, env);
    let ntys = xae_mod_rw_type_list(tail(h), tpset, env1, None);
    let nds = xae_mod_rw_impl_methods(tail(tail(tail(f))), curmod, env1, tdisp, None);
    cons(head(f), cons(ncs, cons(cons(ntr, ntys), nds)))
}

/// Qualifies a plain `(impl (Trait Type ...) defs ...)` (see xae-mod-rw-impl-form).
pub fn xae_mod_rw_impl_plain_form(f: Val, env: Val) -> Val {
    let curmod = al_at(env, 0);
    let hdr = (if pairp(tail(f)) { head(tail(f)) } else { None });
    if (!(al_truthy(&(xae_proper_list_p(f))) &&
        pairp(hdr) &&
        (xae_proper_list_len_loop(hdr, 0) >= 2) &&
        symbolp(head(hdr)) &&
        (!head(hdr).is_none()))) {
        xae_raise("Impl error: expected (impl (Trait Type) (def method ((x Type) ...) -> R body ...) ...)")
    } else {
        let tdisp = string_downcase(head(hdr).to_string());
        let ntr = xae_mod_rw_sym(head(hdr), HashMap::new(), None, env);
        let ntys = xae_mod_rw_type_list(tail(hdr), HashMap::new(), env, None);
        let nds = xae_mod_rw_impl_methods(tail(tail(f)), curmod, env, tdisp, None);
        cons(head(f), cons(cons(ntr, ntys), nds))
    }
}

/// Resolves the trait names of one `(a Ord ...)` constrained type parameter of a def header in the module's
/// scope, so a generic constrained by a module trait names the one canonical trait `m/Ord`.
pub fn xae_mod_rw_hdr_tnames(ts: Val, env: Val, acc: Val) -> Val {
    if ts.is_none() {
        reverse(acc)
    } else if (!pairp(ts)) {
        xae_rev_onto(acc, ts)
    } else {
        xae_mod_rw_hdr_tnames(tail(ts), env, cons(
            if (symbolp(head(ts)) && (!head(ts).is_none())) {
                xae_mod_rw_sym(head(ts), HashMap::new(), None, env)
            } else {
                head(ts)
            },
            acc
        ))
    }
}

/// Resolves the trait constraints of one header type parameter, leaving a plain or malformed one untouched.
pub fn xae_mod_rw_hdr_tcon(p: Val, env: Val) -> Val {
    if (pairp(p) &&
        al_truthy(&(xae_proper_list_p(p))) &&
        symbolp(head(p)) &&
        (!head(p).is_none()) &&
        pairp(tail(p))) {
        cons(head(p), xae_mod_rw_hdr_tnames(tail(p), env, None))
    } else {
        p
    }
}

/// Resolves every trait constraint of a `(f (a Ord) !e)` generic header; a plain `f` header has none.
pub fn xae_mod_rw_hdr_tcons(ps: Val, env: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else if (!pairp(ps)) {
        xae_rev_onto(acc, ps)
    } else if (symbolp(head(ps)) &&
        (!head(ps).is_none()) &&
        (string_downcase(head(ps).to_string()) == ":where")) {
        append(reverse(acc), cons(head(ps), xae_t15_mod_rw_where_list(tail(ps), env, None)))
    } else {
        xae_mod_rw_hdr_tcons(tail(ps), env, cons(xae_mod_rw_hdr_tcon(head(ps), env), acc))
    }
}

/// Resolves the trait constraints of a definition header before it is qualified.
pub fn xae_mod_rw_def_hdr_cons(hdr: Val, env: Val) -> Val {
    if (pairp(hdr) &&
        al_truthy(&(xae_proper_list_p(hdr))) &&
        symbolp(head(hdr)) &&
        (!head(hdr).is_none())) {
        cons(head(hdr), xae_mod_rw_hdr_tcons(tail(hdr), env, None))
    } else {
        hdr
    }
}

/// Flattens modules and imports into top-level qualified forms, returning `(rewritten-forms . top-unqual)` so trait
/// checks can reject unqualified top-level imports colliding with trait methods (including macro-generated traits).
pub fn xae_mod_rw_top_list_u(outer_types: Val, forms: Val, env: Val, stk: Val, acc: Val) -> Val {
    if forms.is_none() {
        if stk.is_none() {
            cons(reverse(acc), al_at(env, 4))
        } else {
            let top = head(stk);
            xae_mod_rw_top_list_u(outer_types, tail(top), head(top), tail(stk), acc)
        }
    } else {
        let f = head(forms);
        let curmod = al_at(env, 0);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "module") {
                let mname = string_downcase(head(tail(f)).to_string());
                let mrec = (al_at(env, 6)).get(mname);
                let mfl = xae_mfl_module(tail(tail(f)));
                let menv = vec![
                    mname,
                    al_at(mrec, 1),
                    al_at(mrec, 2),
                    al_at(mrec, 3),
                    HashMap::new(),
                    HashMap::new(),
                    al_at(env, 6),
                    None,
                    tail(mfl),
                    head(mfl),
                    if (head(mfl).len() == 0) {
                        HashMap::new()
                    } else {
                        xae_mfl_copyset(tail(tail(f)), head(mfl), HashMap::new())
                    },
                    HashMap::new(),
                    outer_types
                ];
                xae_mod_rw_top_list_u(outer_types, tail(tail(f)), menv, cons(cons(env, tail(forms)), stk), acc)
            } else if (hn == "import") {
                let res = xae_mod_process_import(f, curmod, al_at(env, 1), al_at(env, 4), al_at(env, 5), al_at(env, 6));
                let nenv = vec![
                    curmod,
                    al_at(env, 1),
                    al_at(env, 2),
                    al_at(env, 3),
                    head(res),
                    tail(res),
                    al_at(env, 6),
                    None,
                    al_at(env, 8),
                    al_at(env, 9),
                    al_at(env, 10),
                    al_vec_get_or(env, 11, HashMap::new()),
                    al_vec_get_or(env, 12, HashMap::new())
                ];
                xae_mod_rw_top_list_u(outer_types, tail(forms), nenv, stk, acc)
            } else if (hn == "export") {
                if curmod.is_none() {
                    xae_mod_rw_top_list_u(outer_types, tail(forms), env, stk, cons(f, acc))
                } else {
                    xae_mod_rw_top_list_u(outer_types, tail(forms), env, stk, acc)
                }
            } else if ((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) {
                let cp = xae_mod_rw_def_copy(f, env);
                xae_mod_rw_top_list_u(outer_types, tail(forms), env, stk, if cp.is_none() {
                    cons(xae_mod_rw_def_form(f, env), acc)
                } else {
                    cons(cp, cons(xae_mod_rw_def_form(f, env), acc))
                })
            } else if (hn == "defmacro") {
                if ((!al_truthy(&(xae_proper_list_p(f)))) ||
                    (xae_proper_list_len_loop(f, 0) < 4) ||
                    (!symbolp(head(tail(f))))) {
                    xae_raise("Malformed defmacro")
                } else {
                    let fnm = head(tail(f));
                    let nfnm = if curmod.is_none() {
                        fnm
                    } else {
                        string_to_symbol(concat(curmod, "/", string_downcase(fnm.to_string())))
                    };
                    let ps = nth(2, f);
                    let mlex = xae_mac_bind_ps(ps, HashMap::new());
                    let menv2 = if (curmod.is_none() && ((al_at(env, 4)).len() == 0) && ((al_at(env, 5)).len() == 0)) {
                        env
                    } else {
                        xae_mod_env_mt(env)
                    };
                    let nbody = xae_mod_rw_exprs(tail(tail(tail(f))), mlex, menv2);
                    xae_mod_rw_top_list_u(outer_types, tail(forms), env, stk, cons(cons(sym("defmacro"), cons(nfnm, cons(ps, nbody))), acc))
                }
            } else if ((hn == "struct") || (hn == "defstruct")) {
                let hinfo = xae_parse_type_hdr(head(tail(f)), "Struct error");
                let _pchk = if al_truthy(&(xae_proper_list_p(f))) {
                    true
                } else {
                    xae_raise("Struct error: malformed struct form")
                };
                let tpset = xae_tparam_set(al_at(hinfo, 2), HashMap::new());
                let typs = map_merge(outer_types, xae_mod_all_types_map(env));
                let fields0 = xae_mod_raw_struct_fields(tail(tail(f)), tpset, typs);
                let fields = xae_mod_promote_fields(fields0, typs, tpset, None);
                let qname = (if curmod.is_none() { al_at(hinfo, 0) } else { concat(curmod, "/", al_at(hinfo, 0)) });
                let _fchk = xae_validate_fields(fields, "Struct error", qname, HashMap::new());
                let nhdr = xae_mod_rw_top_hdr(head(tail(f)), curmod);
                let nfs = xae_mod_rw_struct_fields(fields, tpset, env, None);
                xae_mod_rw_top_list_u(outer_types, tail(forms), env, stk, cons(cons(head(f), cons(nhdr, nfs)), acc))
            } else if (hn == "data") {
                let hinfo = xae_parse_type_hdr(head(tail(f)), "Data error");
                let tpset = xae_tparam_set(al_at(hinfo, 2), HashMap::new());
                let typs = map_merge(outer_types, xae_mod_all_types_map(env));
                let nhdr = xae_mod_rw_top_hdr(head(tail(f)), curmod);
                let nvs = xae_mod_rw_data_vars(tail(tail(f)), curmod, typs, tpset, env, None);
                xae_mod_rw_top_list_u(outer_types, tail(forms), env, stk, cons(cons(sym("data"), cons(nhdr, nvs)), acc))
            } else if (hn == "type") {
                if (!(xae_proper_list_len_loop(f, 0) == 3)) {
                    xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))")
                } else {
                    let hinfo = xae_parse_type_alias_hdr(head(tail(f)));
                    let tpset = xae_tparam_set(al_at(hinfo, 2), HashMap::new());
                    let nhdr = xae_mod_rw_top_hdr(head(tail(f)), curmod);
                    let nrhs = xae_mod_rw_type(nth(2, f), tpset, env);
                    xae_mod_rw_top_list_u(outer_types, tail(forms), env, stk, cons(vec![sym("type"), nhdr, nrhs], acc))
                }
            } else if (hn == "defvar") {
                xae_raise("Pure error: Alien is strictly pure; defvar is not supported")
            } else if (hn == "trait") {
                let rw = xae_mod_rw_trait_form(f, env);
                let outf = (if curmod.is_none() { rw } else { vec![sym("__xa_mod_top"), curmod, rw] });
                xae_mod_rw_top_list_u(outer_types, tail(forms), env, stk, cons(outf, acc))
            } else if (hn == "impl") {
                let rw = xae_mod_rw_impl_form(f, env);
                let outf = (if curmod.is_none() { rw } else { vec![sym("__xa_mod_top"), curmod, rw] });
                xae_mod_rw_top_list_u(outer_types, tail(forms), env, stk, cons(outf, acc))
            } else {
                let rw = xae_mod_rw_expr(f, HashMap::new(), env);
                let outf = (if curmod.is_none() { rw } else { vec![sym("__xa_mod_top"), curmod, rw] });
                xae_mod_rw_top_list_u(outer_types, tail(forms), env, stk, cons(outf, acc))
            }
        } else {
            let rw = xae_mod_rw_expr(f, HashMap::new(), env);
            let outf = (if curmod.is_none() { rw } else { vec![sym("__xa_mod_top"), curmod, rw] });
            xae_mod_rw_top_list_u(outer_types, tail(forms), env, stk, cons(outf, acc))
        }
    }
}

/// Increments an authorization count for one legitimate module-flattened qualified declaration.
pub fn xae_mod_ac_inc(k: String, acc: XaeStrIntMap) -> XaeStrIntMap {
    map_put(acc, k, al_wrap((al_map_get_or(acc, k, 0) + 1)))
}

/// Consumes one authorization count for a qualified declaration, returning `(ok . updated-counts)`.
pub fn xae_mod_ac_consume(k: String, acc: XaeStrIntMap) -> Val {
    let n = al_map_get_or(acc, k, 0);
    if (n > 0) {
        cons(true, map_put(acc, k, al_wrap((n - 1))))
    } else {
        cons(None, acc)
    }
}

/// Tallies legitimate module-qualified defs, macros, structs, ADTs, type aliases, traits (`trt:<name>`) and impls
/// (`imp:<module>`, one per impl block a module writes, which flattening wraps in `__xa_mod_top`) emitted by module
/// flattening so post-macro enforcement blocks forged `/` declarations.
pub fn xae_mod_build_authcounts(forms: Vec<Val>, acc: XaeStrIntMap) -> XaeStrIntMap {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "trait") || (hn == "impl") || (hn == "__xa_mod_top")) {
                xae_mod_build_authcounts(tail(forms), xae_mod_ac_decl(xae_unwrap_mod_top(f), acc))
            } else if (((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) &&
                (!al_truthy(&(xae_mh_copy_form_p(f)))) &&
                (!xae_def_hdr_name(head(tail(f))).is_none())) {
                let low = string_downcase(xae_def_hdr_name(head(tail(f))).to_string());
                xae_mod_build_authcounts(tail(forms), (if (string_find(low, "/", 0) >= 0) { xae_mod_ac_inc(concat("fn:", low), acc) } else { acc }))
            } else if ((hn == "defmacro") && symbolp(head(tail(f))) && (!head(tail(f)).is_none())) {
                let low = string_downcase(head(tail(f)).to_string());
                xae_mod_build_authcounts(tail(forms), (if (string_find(low, "/", 0) >= 0) { xae_mod_ac_inc(concat("mac:", low), acc) } else { acc }))
            } else if (((hn == "struct") || (hn == "defstruct") || (hn == "data") || (hn == "type")) &&
                (!xae_def_hdr_name(head(tail(f))).is_none())) {
                let low = string_downcase(xae_def_hdr_name(head(tail(f))).to_string());
                xae_mod_build_authcounts(tail(forms), (if (string_find(low, "/", 0) >= 0) { xae_mod_ac_inc(concat("typ:", low), acc) } else { acc }))
            } else {
                xae_mod_build_authcounts(tail(forms), acc)
            }
        } else {
            xae_mod_build_authcounts(tail(forms), acc)
        }
    }
}

/// Rejects definitions emitted inside `__xa_mod_top` whose names contain `/` (forged cross-module definitions): the
/// definition or type name, the variant and field names a declaration derives definitions from
/// (`xae-mod-chk-mtop-members`) and an `extern-c` binding. Module flattening wraps a module's own trait and impl
/// declarations, so those are authorized by `xae-mod-decl-auth` instead.
pub fn xae_mod_chk_mtop_inner_def(inner: Val) -> bool {
    if (pairp(inner) && symbolp(head(inner)) && pairp(tail(inner))) {
        let hn = string_downcase(head(inner).to_string());
        if ((hn == "def") ||
            (hn == "defun") ||
            (hn == "def-") ||
            (hn == "defun-local") ||
            (hn == "defmacro") ||
            (hn == "struct") ||
            (hn == "defstruct") ||
            (hn == "data") ||
            (hn == "type")) {
            let nm0 = xae_def_hdr_name(head(tail(inner)));
            if ((!nm0.is_none()) && (string_find(string_downcase(nm0.to_string()), "/", 0) >= 0)) {
                xae_raise(concat("Module error: identifier cannot contain '/': ", nm0.to_string()))
            } else {
                xae_mod_chk_mtop_members(hn, inner)
            }
        } else if (hn == "extern-c") {
            xae_mod_chk_names_own(xae_mod_decl_names(hn, inner), None)
        } else {
            true
        }
    } else {
        true
    }
}

/// The `xae-mod-chk-decl-members` check of a macro-generated declaration `f` (head `hn`, unqualified type) over the
/// member names that are names under every struct reading (`xae-mod-gen-sure-fields`; xa-mod-chk-mtop-members).
pub fn xae_mod_chk_mtop_members(hn: String, f: Val) -> bool {
    if (hn == "data") {
        xae_mod_chk_variant_members(tail(tail(f)), "")
    } else if ((hn == "struct") || (hn == "defstruct")) {
        xae_mod_chk_no_slash_names(xae_mod_gen_sure_fields(tail(tail(f))))
    } else {
        true
    }
}

/// The lowercase names declaration `f` (head `hn`) binds globally, in order (xa-mod-decl-names): a trait's name (`""`
/// when its header is malformed) and then its members, an impl's methods, or an `extern-c` binding.
pub fn xae_mod_decl_names(hn: String, f: Val) -> Vec<String> {
    let a1 = (if pairp(tail(f)) { head(tail(f)) } else { None });
    if (hn == "trait") {
        cons(
            if (pairp(a1) && symbolp(head(a1)) && (!head(a1).is_none())) {
                string_downcase(head(a1).to_string())
            } else {
                ""
            },
            reverse(xae_mod_trait_members((if pairp(tail(f)) { tail(tail(f)) } else { None }), None))
        )
    } else if (hn == "impl") {
        reverse(xae_mod_impl_members(tail(f), None))
    } else if (symbolp(a1) && (!a1.is_none())) {
        vec![string_downcase(a1.to_string())]
    } else {
        None
    }
}

/// The lowercase member names trait body `ms` binds, onto `acc` (reversed): each required method `(m ...)`, default
/// method (`xae-impl-def-head-p`, as module flattening reads it) and associated type `(:type Name ...)`; the `:super`
/// clause names other traits and is skipped (xa-mod-trait-members).
pub fn xae_mod_trait_members(ms: Val, acc: Vec<String>) -> Vec<String> {
    if (!pairp(ms)) {
        acc
    } else if (al_truthy(&(xae_super_kw_p(head(ms)))) && pairp(tail(ms))) {
        xae_mod_trait_members(tail(tail(ms)), acc)
    } else {
        let m = head(ms);
        let s = (if (!pairp(m)) { None } else { (if (al_truthy(&(xae_t15_assoc_form_p(m))) || al_truthy(&(xae_impl_def_head_p(head(m))))) { (if pairp(tail(m)) { head(tail(m)) } else { None }) } else { head(m) }) });
        xae_mod_trait_members(tail(ms), (if (symbolp(s) && (!s.is_none())) { cons(string_downcase(s.to_string()), acc) } else { acc }))
    }
}

/// The lowercase names of the method definitions among impl entries `xs`, onto `acc` (reversed); the first one's module
/// owns the impl (xa-mod-impl-members).
pub fn xae_mod_impl_members(xs: Val, acc: Vec<String>) -> Vec<String> {
    if (!pairp(xs)) {
        acc
    } else {
        let x = head(xs);
        xae_mod_impl_members(tail(xs), if (pairp(x) &&
                al_truthy(&(xae_impl_def_head_p(head(x)))) &&
                pairp(tail(x)) &&
                symbolp(head(tail(x))) &&
                (!head(tail(x)).is_none())) {
            cons(string_downcase(head(tail(x)).to_string()), acc)
        } else {
            acc
        })
    }
}

/// Rejects the first of `names` (lowercase binder names) that is no member of module `own`: a name carrying `/` must be
/// `own/<member>`, so nil `own` admits `/`-free names only (xa-mod-chk-names-own).
pub fn xae_mod_chk_names_own(names: Val, own: Val) -> bool {
    if (!pairp(names)) {
        true
    } else if ((string_find(head(names), "/", 0) >= 0) &&
        (own.is_none() || (!(xae_name_mod(head(names)) == own)))) {
        xae_raise(concat("Module error: identifier cannot contain '/': ", head(names)))
    } else {
        xae_mod_chk_names_own(tail(names), own)
    }
}

/// Counts one module-flattened trait (`trt:<name>`) or impl (`imp:<module>`) form `f` into `acc`.
pub fn xae_mod_ac_decl(f: Val, acc: XaeStrIntMap) -> XaeStrIntMap {
    let hn = xae_mod_gen_head(f);
    let names = (if ((hn == "trait") || (hn == "impl")) { xae_mod_decl_names(hn, f) } else { None });
    let own = (if pairp(names) { xae_name_mod(head(names)) } else { None });
    if own.is_none() {
        acc
    } else if (hn == "trait") {
        xae_mod_ac_inc(concat("trt:", head(names)), acc)
    } else {
        xae_mod_ac_inc(concat("imp:", own), acc)
    }
}

/// Authorizes trait, impl or `extern-c` form `f` (head `hn`) that module `wown` wraps (nil at top level), returning
/// `(ok . counts)`: its names must be members of its owner (the trait's module, or the module of the impl's first
/// method), and a module-owned one must sit in that module's own wrapper and consume the count flattening gave it; an
/// `extern-c` binding is never module-qualified (xa-mod-enforce-loop).
pub fn xae_mod_decl_auth(hn: String, f: Val, wown: Val, hasauth: bool, ac: XaeStrIntMap) -> Val {
    let names = xae_mod_decl_names(hn, f);
    let own = (if ((!pairp(names)) || (hn == "extern-c")) { None } else { xae_name_mod(head(names)) });
    let _m = xae_mod_chk_names_own(names, own);
    let cr = (if own.is_none() { cons(true, ac) } else { (if (!(own == wown)) { cons(None, ac) } else { (if (!al_truthy(&(hasauth))) { cons(true, ac) } else { xae_mod_ac_consume((if (hn == "trait") { concat("trt:", head(names)) } else { concat("imp:", own) }), ac) }) }) });
    if al_truthy(&(head(cr))) {
        cr
    } else {
        xae_raise(concat("Module error: identifier cannot contain '/': ", head(names)))
    }
}

/// Records all non-exported module definitions as qualified private keys mapped to their owning module.
pub fn xae_mod_add_privs_for(mname: String, ks: XaeStrList, expmap: XaeStrSet, acc: XaeStrMap) -> XaeStrMap {
    if ks.is_none() {
        acc
    } else {
        let d = head(ks);
        if expmap.contains_key(d) {
            xae_mod_add_privs_for(mname, tail(ks), expmap, acc)
        } else {
            xae_mod_add_privs_for(mname, tail(ks), expmap, map_put(acc, concat(mname, "/", d), mname))
        }
    }
}

/// Builds the global map of private qualified module symbols used to enforce encapsulation after macro expansion.
pub fn xae_mod_build_privmap_loop(mns: XaeStrList, modmap: HashMap<String, Vec<Val>>, acc: XaeStrMap) -> XaeStrMap {
    if mns.is_none() {
        acc
    } else {
        let mn = head(mns);
        let mrec = modmap.get(mn);
        let expmap = al_at(mrec, 0);
        let defmap = al_at(mrec, 1);
        xae_mod_build_privmap_loop(tail(mns), modmap, xae_mod_add_privs_for(mn, map_keys(defmap), expmap, acc))
    }
}

/// Iteratively scans an AST tree and raises a Module error if any private symbol is referenced outside its owning module.
/// Impl helpers and specializations are checked as the names they are as private as (`xae-mod-priv-hit`).
pub fn xae_mod_chk_priv_stk(stk: Vec<Val>, privmap: XaeStrMap, ownmod: Val) -> bool {
    if ((privmap.len() == 0) || stk.is_none()) {
        true
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            let hit = xae_mod_priv_hit(string_downcase(x.to_string()), privmap);
            if ((!hit.is_none()) && (ownmod.is_none() || (!(tail(hit) == ownmod)))) {
                let low = head(hit);
                let sl = xae_mod_last_slash(low, 0, -1);
                let mem = if (sl < 0) {
                    low
                } else {
                    (&low[al_wrap((sl + 1))..low.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                };
                xae_raise(concat("Module error: symbol ", mem, " is not exported by module ", tail(hit)))
            } else {
                xae_mod_chk_priv_stk(rem, privmap, ownmod)
            }
        } else if pairp(x) {
            xae_mod_chk_priv_stk(cons(head(x), cons(tail(x), rem)), privmap, ownmod)
        } else if vecp(x) {
            xae_mod_chk_priv_stk(xae_push_vec_work(x, al_wrap((x.len() - 1)), rem), privmap, ownmod)
        } else {
            xae_mod_chk_priv_stk(rem, privmap, ownmod)
        }
    }
}

/// Generated-name collision guard (twin of the compiler's xa-mod-chk-gen-collisions). Macro output in a `__xa_mod_top`
/// wrapper defines global names, so a same-named definition with a different form from another scope (a module, or
/// top-level code) would silently rebind the first scope's calls; such a pair is rejected. Tracked: every `/`-free
/// `def`/`def-`/`defun`/`defun-local` name and every helper a `/`-free `struct`/`defstruct`/`data` declaration
/// generates. One scope may repeat a name (last wins) until a second scope binds it; from then on every definition of
/// it, from any scope, must be equivalent. Every declaration's member names are checked for a forged `/` too
/// (`xae-mod-chk-decl-members`).
pub fn xae_mod_chk_gen_collisions(forms: Vec<Val>, seen: HashMap<String, Val>) -> bool {
    let units = xae_mod_gen_units(xae_mod_gen_own_all(None, forms, None), None);
    xae_mod_gen_scan(units, units, seen, None, xae_mod_gen_decls(forms, HashMap::new()))
}

/// Prepends `(own . x)` for every form x of `xs` (in order) onto `rest`.
pub fn xae_mod_gen_own_all(own: Val, xs: Val, rest: Vec<Val>) -> Vec<Val> {
    append(xae_mod_gen_own_rev(own, xs, None), rest)
}

/// `(own . x)` for each form x of `xs`, preserving order.
pub fn xae_mod_gen_own_rev(own: Val, xs: Val, acc: Vec<Val>) -> Vec<Val> {
    if pairp(xs) {
        xae_mod_gen_own_rev(own, tail(xs), cons(cons(own, head(xs)), acc))
    } else {
        reverse(acc)
    }
}

/// Lowercase head of a top-level form with at least one argument, or "".
pub fn xae_mod_gen_head(f: Val) -> String {
    if (pairp(f) && symbolp(head(f)) && (!head(f).is_none()) && pairp(tail(f))) {
        string_downcase(head(f).to_string())
    } else {
        ""
    }
}

/// Whether `hn` is a definition head (`def`, `def-`, `defun`, `defun-local`).
pub fn xae_mod_gen_def_head_p(hn: String) -> bool {
    ((hn == "def") || ((hn == "def-") || ((hn == "defun") || (hn == "defun-local"))))
}

/// Whether `hn` is a struct/data declaration head (`struct`, `defstruct`, `data`).
pub fn xae_mod_gen_decl_head_p(hn: String) -> bool {
    ((hn == "struct") || ((hn == "defstruct") || (hn == "data")))
}

/// The `(own . form)` units of the work list `stk`, in order: a `progn` body is spliced under its owner and the form of
/// a `(__xa_mod_top mod form)` wrapper belongs to module `mod` (nil owns top-level code).
pub fn xae_mod_gen_units(stk: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if stk.is_none() {
        reverse(acc)
    } else {
        let u = head(stk);
        let f = tail(u);
        let hn = xae_mod_gen_head(f);
        if ((hn == "__xa_mod_top") && pairp(tail(tail(f)))) {
            xae_mod_gen_units(cons(cons(head(tail(f)), nth(2, f)), tail(stk)), acc)
        } else if ((hn == "progn") && al_truthy(&(xae_proper_list_p(f)))) {
            xae_mod_gen_units(xae_mod_gen_own_all(head(u), tail(f), tail(stk)), acc)
        } else {
            xae_mod_gen_units(tail(stk), cons(u, acc))
        }
    }
}

/// Lowercase header name of a definition or type declaration `f`, or "" when it has none.
pub fn xae_mod_gen_hdr_str(f: Val) -> String {
    let nm0 = xae_def_hdr_name(head(tail(f)));
    if nm0.is_none() {
        ""
    } else {
        string_downcase(nm0.to_string())
    }
}

/// Folds the guard over `rest`, a suffix of `units`; `seen` and `pins` as in `xae-mod-gen-note`, `decls` the declared
/// types of `xae-mod-gen-decls`.
pub fn xae_mod_gen_scan(rest: Vec<Val>, units: Vec<Val>, seen: HashMap<String, Val>, pins: Val, decls: Val) -> bool {
    if rest.is_none() {
        true
    } else {
        let own = head(head(rest));
        let f = tail(head(rest));
        let hn = xae_mod_gen_head(f);
        let r = (if al_truthy(&(xae_mod_gen_def_head_p(hn))) { {
            let nm = xae_mod_gen_hdr_str(f);
            if ((nm == "") || (string_find(nm, "/", 0) >= 0)) {
                cons(seen, pins)
            } else {
                xae_mod_gen_note(nm, own, cons((if ((hn == "def") || (hn == "defun")) { sym("def") } else { sym("def-") }), tail(f)), units, seen, pins, decls)
            }
        } } else { (if al_truthy(&(xae_mod_gen_decl_head_p(hn))) { {
            let _m = xae_mod_chk_decl_members(hn, f, decls);
            xae_mod_gen_note_all(xae_mod_gen_decl_names(hn, f, decls), own, vec![
                sym("__xa_gen_decl"),
                cons((if (hn == "data") { sym("data") } else { sym("struct") }), tail(f))
            ], units, seen, pins, decls)
        } } else { cons(seen, pins) }) });
        xae_mod_gen_scan(tail(rest), units, head(r), tail(r), decls)
    }
}

/// `xae-mod-gen-note` for each of `names` with one shared `form`; returns `(seen . pins)`.
pub fn xae_mod_gen_note_all(names: Val, own: Val, form: Val, units: Vec<Val>, seen: HashMap<String, Val>, pins: Val, decls: Val) -> Val {
    if names.is_none() {
        cons(seen, pins)
    } else {
        let r = xae_mod_gen_note(head(names), own, form, units, seen, pins, decls);
        xae_mod_gen_note_all(tail(names), own, form, units, head(r), tail(r), decls)
    }
}

/// Records definition `form` of global name `nm` from scope `own` (a module name, nil for top-level code); returns
/// `(seen . pins)`. `seen` maps a name to `(first-own shared other-own form)`: while one scope owns the name it may
/// redefine it (last wins); an equivalent definition from another scope makes the name shared, and from then on every
/// definition from any scope must stay equivalent. Anything else raises, naming a scope other than `own`. `pins` is nil
/// until a comparison first needs `(list (xae-mod-gen-pins units (map) decls))` (xa-mod-gen-note).
pub fn xae_mod_gen_note(nm: String, own: Val, form: Val, units: Vec<Val>, seen: HashMap<String, Val>, pins: Val, decls: Val) -> Val {
    if (!seen.contains_key(nm)) {
        cons(map_put(seen, nm, vec![own, None, None, form]), pins)
    } else if ((nth(1, seen.get(nm))).is_none() && (own == nth(0, seen.get(nm)))) {
        cons(map_put(seen, nm, vec![own, None, None, form]), pins)
    } else {
        let e = seen.get(nm);
        let pins1 = if ((!pins.is_none()) || (nth(3, e) == form)) {
            pins
        } else {
            vec![xae_mod_gen_pins(units, HashMap::new(), decls)]
        };
        if al_truthy(&(xae_mod_gen_same_p(nth(3, e), form, head(pins1)))) {
            cons(
                if al_truthy(&(nth(1, e))) {
                    seen
                } else {
                    map_put(seen, nm, vec![nth(0, e), true, own, nth(3, e)])
                },
                pins1
            )
        } else {
            xae_raise(concat("Module error: generated definition `", nm, "` in ", xae_mod_gen_scope(own), " conflicts with the one in ", xae_mod_gen_scope((if (al_truthy(&(nth(1, e))) && (own == nth(0, e))) { nth(2, e) } else { nth(0, e) })), " (macro-generated definition names are global; give each expansion a distinct name)"))
        }
    }
}

/// Diagnostic name of a definition scope: `module NAME`, or `top-level code` for nil.
pub fn xae_mod_gen_scope(own: Val) -> String {
    if own.is_none() {
        "top-level code"
    } else {
        concat("module ", own.to_string())
    }
}

/// The global helper names (lowercase) a `/`-free struct/defstruct (`hn`) or data declaration `f` generates; nil for a
/// qualified or unnamed one; `decls` as in `xae-mod-gen-sfields` (xa-mod-gen-decl-names).
pub fn xae_mod_gen_decl_names(hn: String, f: Val, decls: Val) -> Vec<String> {
    let nm = xae_mod_gen_hdr_str(f);
    if ((nm == "") || (string_find(nm, "/", 0) >= 0)) {
        None
    } else if (hn == "data") {
        xae_mod_gen_variant_names(tail(tail(f)), vec![concat(nm, "-p")])
    } else {
        xae_mres_field_names(nm, xae_mod_gen_sfields(head(tail(f)), tail(tail(f)), decls), vec![concat("make-", nm), concat(nm, "-p")])
    }
}

/// Field specs of struct specs `r2` (header `hdr`), read as `xae-defstruct-raw-fields` does: a lone list spec `(a X)`
/// is the typed field `a` when X is surely a type (`xae-mod-gen-sure-type-p`, with the declared types `decls`);
/// otherwise it may be the old-syntax field list `a X ...`, decided later against the type table, whose names include
/// the typed reading's, so its elements are returned (xa-mod-gen-sfields, which also takes an inline refinement).
pub fn xae_mod_gen_sfields(hdr: Val, r2: Val, decls: Val) -> Val {
    let f0 = (if (pairp(r2) && tail(r2).is_none()) { head(r2) } else { None });
    if (!pairp(f0)) {
        r2
    } else if (symbolp(head(f0)) &&
        pairp(tail(f0)) &&
        tail(tail(f0)).is_none() &&
        al_truthy(&(xae_mod_gen_sure_type_p(head(tail(f0)), hdr, decls)))) {
        r2
    } else {
        f0
    }
}

/// Whether field type `x` is a type to the struct reader whatever else the program declares: a type application
/// `(C ...)`, a `/`-qualified name, a `!` name (a unique container), a builtin type both readers take bare
/// (`xae-mod-gen-builtin-type-p`), a declared type of `decls` or one of header `hdr`'s type parameters
/// (xa-mod-gen-sure-type-p).
pub fn xae_mod_gen_sure_type_p(x: Val, hdr: Val, decls: Val) -> bool {
    if al_truthy(&(xae_t21a_ntbase_p(x))) {
        true
    } else if pairp(x) {
        if symbolp(head(x)) {
            (if (!head(x).is_none()) { xae_proper_list_p(x) } else { None })
        } else {
            None
        }
    } else if (symbolp(x) && (!x.is_none())) {
        let s = string_downcase(x.to_string());
        if (string_find(s, "/", 0) >= 0) {
            true
        } else {
            if ((s.len() > 1) && (al_at(s, 0) == 33)) {
                true
            } else {
                al_or(
                    xae_mod_gen_builtin_type_p(x, s),
                    || if decls.contains_key(s) {
                        true
                    } else {
                        (if pairp(hdr) { xae_mod_gen_sym_in_p(s, tail(hdr)) } else { None })
                    }
                )
            }
        }
    } else {
        None
    }
}

/// Builtin type names (`s`, lowercase of symbol `x`) both struct readers take as a bare field type: the known type names
/// but the keywords and non-type spellings the compiler's reader refuses (xa-mod-gen-builtin-type-p).
pub fn xae_mod_gen_builtin_type_p(x: Val, s: String) -> bool {
    if al_truthy(&(xae_known_type_sym_p(x))) {
        (!((s == "values") ||
            (s == "struct") ||
            (s == "data") ||
            (s == "type") ||
            (s == "module") ||
            (s == "import") ||
            (s == "t") ||
            (s == "nil") ||
            (s == "_") ||
            (s == "?") ||
            (s == "tuple")))
    } else {
        None
    }
}

/// The lowercase names (a set) of the struct, defstruct, data and type declarations written directly at top level or as
/// the form of a `(__xa_mod_top mod form)` wrapper, all registered by the prescan before any struct is read; the
/// compiler's reader leaves a `progn` body's declarations unknown, so neither tool counts them (xa-mod-gen-decls).
pub fn xae_mod_gen_decls(forms: Vec<Val>, acc: HashMap<String, Val>) -> HashMap<String, Val> {
    if (!pairp(forms)) {
        acc
    } else {
        let f0 = head(forms);
        let f = if ((xae_mod_gen_head(f0) == "__xa_mod_top") &&
                pairp(tail(tail(f0))) &&
                tail(tail(tail(f0))).is_none()) {
            nth(2, f0)
        } else {
            f0
        };
        let hn = xae_mod_gen_head(f);
        let hdr = (if (hn == "") { None } else { head(tail(f)) });
        let ok = (if (hn == "type") { (xae_proper_list_len_loop(f, 0) == 3) } else { (if al_truthy(&(xae_mod_gen_decl_head_p(hn))) { (symbolp(hdr) || (pairp(hdr) && (xae_proper_list_len_loop(tail(hdr), 0) > 0))) } else { None }) });
        let nm = (if al_truthy(&(ok)) { xae_mod_gen_hdr_str(f) } else { "" });
        xae_mod_gen_decls(tail(forms), (if (nm == "") { acc } else { map_put(acc, nm, true) }))
    }
}

/// Rejects a forged `/` in a member name of struct/defstruct/data declaration `f` (head `hn`): every struct field (read
/// with `decls`) and variant field must be `/`-free under any type name, and every variant too under an unqualified type;
/// a module's own flattened `(data m/T m/V ...)` keeps each variant under its type's prefix `m/` (xa-mod-chk-decl-members).
pub fn xae_mod_chk_decl_members(hn: String, f: Val, decls: Val) -> bool {
    let nm = xae_mod_gen_hdr_str(f);
    let sl = xae_mod_last_slash(nm, 0, -1);
    if (hn == "data") {
        xae_mod_chk_variant_members(tail(tail(f)), if (sl < 0) {
            ""
        } else {
            (&nm[0..al_wrap((sl + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        })
    } else {
        xae_mod_chk_no_slash_names(xae_mod_gen_sfields(head(tail(f)), tail(tail(f)), decls))
    }
}

/// Checks data variants `vars` for `xae-mod-chk-decl-members`: a variant name may carry `/` only inside the prefix `pfx`
/// of its qualified type (empty for an unqualified type), and a variant field never.
pub fn xae_mod_chk_variant_members(vars: Val, pfx: String) -> bool {
    if (!pairp(vars)) {
        true
    } else {
        let v = head(vars);
        let vs = (if pairp(v) { head(v) } else { v });
        let vn = (if (symbolp(vs) && (!vs.is_none())) { string_downcase(vs.to_string()) } else { "" });
        let own_p = (
            (pfx.len() > 0) &&
            (
                (vn.len() >= pfx.len()) &&
                ((&vn[0..pfx.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == pfx)
            )
        );
        let _vn = if (string_find(vn, "/", (if al_truthy(&(own_p)) { pfx.len() } else { 0 })) >= 0) {
            xae_raise(concat("Module error: identifier cannot contain '/': ", vs.to_string()))
        } else {
            true
        };
        let _vf = (if pairp(v) { xae_mod_chk_no_slash_names(tail(v)) } else { true });
        xae_mod_chk_variant_members(tail(vars), pfx)
    }
}

/// Rejects a `/` in the name of any field spec of `specs` (a bare name or `(name T ...)`).
pub fn xae_mod_chk_no_slash_names(specs: Val) -> bool {
    if (!pairp(specs)) {
        true
    } else {
        let fs = xae_mres_field_sym(head(specs));
        let _ok = if (symbolp(fs) && (!fs.is_none()) && (string_find(fs.to_string(), "/", 0) >= 0)) {
            xae_raise(concat("Module error: identifier cannot contain '/': ", fs.to_string()))
        } else {
            true
        };
        xae_mod_chk_no_slash_names(tail(specs))
    }
}

/// The field specs of struct specs `r2` that name a field however the reader takes a lone list spec: a lone `(a X)`
/// gives only `a` (X is a field only when it is no type, so then it carries no `/`); every other spec list is all
/// fields (xa-mod-gen-sure-fields).
pub fn xae_mod_gen_sure_fields(r2: Val) -> Val {
    let f0 = (if (pairp(r2) && tail(r2).is_none()) { head(r2) } else { None });
    if (!pairp(f0)) {
        r2
    } else if (symbolp(head(f0)) && pairp(tail(f0)) && tail(tail(f0)).is_none()) {
        vec![head(f0)]
    } else {
        f0
    }
}

/// Whether some symbol of list `xs` has the lowercase name `s`.
pub fn xae_mod_gen_sym_in_p(s: String, xs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if (symbolp(head(xs)) && (!head(xs).is_none()) && (string_downcase(head(xs).to_string()) == s)) {
        true
    } else {
        xae_mod_gen_sym_in_p(s, tail(xs))
    }
}

/// The `/`-free constructor, predicate and field accessor names of data variants `vars`, onto `acc`.
pub fn xae_mod_gen_variant_names(vars: Val, acc: Vec<String>) -> Vec<String> {
    if (!pairp(vars)) {
        acc
    } else {
        let v = head(vars);
        let vs = (if pairp(v) { head(v) } else { v });
        let vn = (if (symbolp(vs) && (!vs.is_none())) { string_downcase(vs.to_string()) } else { "" });
        xae_mod_gen_variant_names(tail(vars), (if ((vn == "") || (string_find(vn, "/", 0) >= 0)) { acc } else { (if pairp(v) { xae_mres_vfield_names(vn, tail(v), cons(vn, cons(concat(vn, "-p"), acc))) } else { cons(vn, cons(concat(vn, "-p"), acc)) }) }))
    }
}

/// True when generated definitions `a` and `b` are equal up to a consistent renaming of the gensym ids (`__mg_<id>_`) of
/// their local names; a gensym in `pins` (it names a global or is used as data) must match exactly (xa-mod-gen-same-p).
pub fn xae_mod_gen_same_p(a: Val, b: Val, pins: Val) -> bool {
    (
        (a == b) ||
        (xae_mod_gen_canon(vec![a], None, HashMap::new(), 0, pins) == xae_mod_gen_canon(vec![b], None, HashMap::new(), 0, pins))
    )
}

/// Gensym id span of a lowercase symbol name: `(start . end)` of `__mg_<digits>` (end at the `_` after the digits), or
/// nil when the name carries no gensym (the compiler's xa-mpm-mg-span).
pub fn xae_mod_gen_mg_span(s: String) -> Val {
    let i = string_find(s, "__mg_", 0);
    if (i < 0) {
        None
    } else {
        let j = xae_mod_gen_digits_end(s, al_wrap((i + 5)), s.len());
        if ((j > al_wrap((i + 5))) && (j < s.len()) && (al_at(s, j) == 95)) {
            cons(i, j)
        } else {
            None
        }
    }
}

/// Index of the first non-digit byte of `s` at or after `i`.
pub fn xae_mod_gen_digits_end(s: String, i: i64, n: i64) -> i64 {
    if ((i < n) && (al_at(s, i) >= 48) && (al_at(s, i) <= 57)) {
        xae_mod_gen_digits_end(s, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// Flattens a work list of forms into canonical tokens (reversed), renumbering gensym ids by first occurrence (tag "g")
/// except in the names of `pins`, which stay plain symbols (tag "s", exact case) like every other symbol.
pub fn xae_mod_gen_canon(stk: Vec<Val>, acc: Vec<Val>, idmap: Val, nid: i64, pins: Val) -> Vec<Val> {
    if stk.is_none() {
        acc
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if x.is_none() {
            xae_mod_gen_canon(rem, cons(cons("n", None), acc), idmap, nid, pins)
        } else if symbolp(x) {
            let s = x.to_string();
            let ls = string_downcase(s);
            let sp = (if ((!pins.is_none()) && pins.contains_key(ls)) { None } else { xae_mod_gen_mg_span(ls) });
            if sp.is_none() {
                xae_mod_gen_canon(rem, cons(cons("s", s), acc), idmap, nid, pins)
            } else {
                let id = (&s[al_wrap((head(sp) + 5))..tail(sp)] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let k = (if idmap.contains_key(id) { idmap.get(id) } else { nid });
                xae_mod_gen_canon(rem, cons(
                    cons(
                        "g",
                        concat((&s[0..head(sp)] /* approximate: byte-string sub, panics off a UTF-8 boundary */), "__mg_c", k.to_string(), (&s[tail(sp)..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
                    ),
                    acc
                ), (if idmap.contains_key(id) { idmap } else { map_put(idmap, id, k) }), (if idmap.contains_key(id) { nid } else { al_wrap((nid + 1)) }), pins)
            }
        } else if pairp(x) {
            xae_mod_gen_canon(cons(head(x), cons(tail(x), rem)), cons(cons("p", None), acc), idmap, nid, pins)
        } else if vecp(x) {
            xae_mod_gen_canon(xae_push_vec_work(x, al_wrap((x.len() - 1)), rem), cons(cons("v", x.len()), acc), idmap, nid, pins)
        } else {
            xae_mod_gen_canon(rem, cons(cons("a", x), acc), idmap, nid, pins)
        }
    }
}

/// The gensym-bearing (`__mg_`) names (lowercase set) that `xae-mod-gen-same-p` must compare exactly, over the top-level
/// `units`: global names (definition names, struct/data type and helper names, read with the declared types `decls`)
/// and every gensym used as data (`xae-mod-gen-pin-walk`); in any other top-level form, every gensym (xa-mod-gen-pins).
pub fn xae_mod_gen_pins(units: Vec<Val>, acc: Val, decls: Val) -> Val {
    if units.is_none() {
        acc
    } else {
        let f = tail(head(units));
        let hn = xae_mod_gen_head(f);
        xae_mod_gen_pins(tail(units), (if al_truthy(&(xae_mod_gen_def_head_p(hn))) { xae_mod_gen_pin_walk(vec![cons(f, None)], xae_mod_gen_pin_strs(vec![xae_mod_gen_hdr_str(f)], acc)) } else { (if al_truthy(&(xae_mod_gen_decl_head_p(hn))) { xae_mod_gen_pin_walk(vec![cons(f, None)], xae_mod_gen_pin_strs(cons(xae_mod_gen_hdr_str(f), xae_mod_gen_decl_names(hn, f, decls)), acc)) } else { xae_mod_gen_pin_walk(vec![cons(f, true)], acc) }) }), decls)
    }
}

/// Adds each gensym-bearing name of `strs` to the set `acc`.
pub fn xae_mod_gen_pin_strs(strs: Val, acc: Val) -> Val {
    if strs.is_none() {
        acc
    } else if (string_find(head(strs), "__mg_", 0) >= 0) {
        xae_mod_gen_pin_strs(tail(strs), map_put(acc, head(strs), true))
    } else {
        xae_mod_gen_pin_strs(tail(strs), acc)
    }
}

/// Adds to the set `acc` the lowercase name of every gensym-bearing symbol of the work list `stk` of `(x . data)` items
/// that sits in a data position (`data` non-nil): under `quote`, in a vector literal (a raw vector or its `__xa_vec_lit`
/// form), among `case` keys, as the key of a `(record ...)` / `(!record ...)` field (a map key), or inside a `quasiquote`
/// template, whose depth `data` counts so an evaluated `,x` / `,@x` hole stays code (xa-mod-gen-pin-walk).
pub fn xae_mod_gen_pin_walk(stk: Vec<Val>, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let x = head(head(stk));
        let d = tail(head(stk));
        let rem = tail(stk);
        let hn = if (pairp(x) && symbolp(head(x)) && (!head(x).is_none())) {
            string_downcase(head(x).to_string())
        } else {
            ""
        };
        if (symbolp(x) && (!x.is_none())) {
            xae_mod_gen_pin_walk(rem, if al_truthy(&(d)) {
                xae_mod_gen_pin_strs(vec![string_downcase(x.to_string())], acc)
            } else {
                acc
            })
        } else if ((hn == "quote") || (hn == "__xa_vec_lit")) {
            xae_mod_gen_pin_walk(cons(cons(tail(x), true), rem), acc)
        } else if (hn == "quasiquote") {
            xae_mod_gen_pin_walk(cons(
                cons(
                    tail(x),
                    (if d.is_none() { 1 } else { (if al_eq(d, true) { true } else { al_wrap((d + 1)) }) })
                ),
                rem
            ), acc)
        } else if (((hn == "unquote") || (hn == "unquote-splicing")) && numberp(d)) {
            xae_mod_gen_pin_walk(cons(cons(tail(x), (if (d > 1) { al_wrap((d - 1)) } else { None })), rem), acc)
        } else if ((hn == "case") && pairp(tail(x))) {
            xae_mod_gen_pin_walk(cons(cons(head(tail(x)), d), xae_mod_gen_pin_clauses(tail(tail(x)), d, rem)), acc)
        } else if ((hn == "record") || (hn == "!record")) {
            xae_mod_gen_pin_walk(xae_mod_gen_pin_rec(tail(x), d, rem), acc)
        } else if pairp(x) {
            xae_mod_gen_pin_walk(cons(cons(head(x), d), cons(cons(tail(x), d), rem)), acc)
        } else if vecp(x) {
            xae_mod_gen_pin_walk(xae_mod_gen_pin_vec(x, 0, x.len(), rem), acc)
        } else {
            xae_mod_gen_pin_walk(rem, acc)
        }
    }
}

/// Pushes the items `its` of a record type onto `rem` for `xae-mod-gen-pin-walk`: each field's key as data, the rest of
/// the field (`:opt` and its type) and every other item (`&open` and a row variable) as `d` (xa-mod-gen-pin-rec).
pub fn xae_mod_gen_pin_rec(its: Val, d: Val, rem: Vec<Val>) -> Vec<Val> {
    if (!pairp(its)) {
        cons(cons(its, d), rem)
    } else if pairp(head(its)) {
        xae_mod_gen_pin_rec(tail(its), d, cons(cons(head(head(its)), true), cons(cons(tail(head(its)), d), rem)))
    } else {
        xae_mod_gen_pin_rec(tail(its), d, cons(cons(head(its), d), rem))
    }
}

/// Pushes the elements of vector `v` from index `i` onto `rem` as data items.
pub fn xae_mod_gen_pin_vec(v: Val, i: i64, n: i64, rem: Vec<Val>) -> Vec<Val> {
    if (i >= n) {
        rem
    } else {
        xae_mod_gen_pin_vec(v, al_wrap((i + 1)), n, cons(cons(al_at(v, i), true), rem))
    }
}

/// Pushes the `case` clauses `cls` onto `rem` for `xae-mod-gen-pin-walk`: each clause's keys as data, its body as `d`.
pub fn xae_mod_gen_pin_clauses(cls: Val, d: Val, rem: Vec<Val>) -> Vec<Val> {
    if (!pairp(cls)) {
        cons(cons(cls, d), rem)
    } else if pairp(head(cls)) {
        xae_mod_gen_pin_clauses(tail(cls), d, cons(cons(head(head(cls)), true), cons(cons(tail(head(cls)), d), rem)))
    } else {
        xae_mod_gen_pin_clauses(tail(cls), d, cons(cons(head(cls), d), rem))
    }
}

/// Enforces module privacy and authorized qualified declarations across top-level forms, unwrapping `__xa_mod_top` markers
/// and splicing every proper `progn` body (wrapped bodies stay with their module), whose declarations the evaluator runs
/// as top-level ones.
pub fn xae_mod_enforce_privs_loop(forms: Vec<Val>, privmap: XaeStrMap, hasauth: bool, authcounts: XaeStrIntMap, acc: Vec<Val>) -> Vec<Val> {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "progn") && al_truthy(&(xae_proper_list_p(f)))) {
                xae_mod_enforce_privs_loop(append(tail(f), tail(forms)), privmap, hasauth, authcounts, acc)
            } else if ((hn == "__xa_mod_top") &&
                pairp(tail(f)) &&
                pairp(tail(tail(f))) &&
                tail(tail(tail(f))).is_none() &&
                (xae_mod_gen_head(nth(2, f)) == "progn") &&
                al_truthy(&(xae_proper_list_p(nth(2, f))))) {
                xae_mod_enforce_privs_loop(append(reverse(xae_mac_wrap_mtop_onto(head(tail(f)), tail(nth(2, f)), None)), tail(forms)), privmap, hasauth, authcounts, acc)
            } else if ((hn == "__xa_mod_top") &&
                pairp(tail(f)) &&
                pairp(tail(tail(f))) &&
                tail(tail(tail(f))).is_none()) {
                let own = head(tail(f));
                let inn = nth(2, f);
                let ihn = xae_mod_gen_head(inn);
                let _ns = xae_mod_chk_mtop_inner_def(inn);
                let cr = if ((ihn == "trait") || (ihn == "impl")) {
                    xae_mod_decl_auth(ihn, inn, own, hasauth, authcounts)
                } else {
                    cons(true, authcounts)
                };
                let _ok = xae_mod_chk_priv_stk(vec![inn], privmap, own);
                xae_mod_enforce_privs_loop(tail(forms), privmap, hasauth, tail(cr), cons(inn, acc))
            } else if ((hn == "trait") || (hn == "impl") || (hn == "extern-c")) {
                let cr = xae_mod_decl_auth(hn, f, None, hasauth, authcounts);
                let _ok = xae_mod_chk_priv_stk(vec![f], privmap, None);
                xae_mod_enforce_privs_loop(tail(forms), privmap, hasauth, tail(cr), cons(f, acc))
            } else if (((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) &&
                pairp(tail(f)) &&
                (!xae_def_hdr_name(head(tail(f))).is_none())) {
                let fn0 = xae_def_hdr_name(head(tail(f)));
                let lowfn = string_downcase(fn0.to_string());
                let hassl = (string_find(lowfn, "/", 0) >= 0);
                let cr = if (al_truthy(&(hassl)) && al_truthy(&(hasauth))) {
                    xae_mod_ac_consume(concat("fn:", lowfn), authcounts)
                } else {
                    cons(true, authcounts)
                };
                let _auth = if al_truthy(&(head(cr))) {
                    true
                } else {
                    xae_raise(concat("Module error: identifier cannot contain '/': ", fn0.to_string()))
                };
                let own = (if al_truthy(&(hassl)) { xae_mod_priv_of_fn(lowfn) } else { None });
                let chk = (if pairp(head(tail(f))) { cons(tail(head(tail(f))), tail(tail(f))) } else { tail(tail(f)) });
                let _ok = xae_mod_chk_priv_stk(vec![chk], privmap, own);
                xae_mod_enforce_privs_loop(tail(forms), privmap, hasauth, tail(cr), cons(f, acc))
            } else if ((hn == "defmacro") && pairp(tail(f)) && symbolp(head(tail(f))) && (!head(tail(f)).is_none())) {
                let fn0 = head(tail(f));
                let lowfn = string_downcase(fn0.to_string());
                let hassl = (string_find(lowfn, "/", 0) >= 0);
                let cr = if (al_truthy(&(hassl)) && al_truthy(&(hasauth))) {
                    xae_mod_ac_consume(concat("mac:", lowfn), authcounts)
                } else {
                    cons(true, authcounts)
                };
                let _auth = if al_truthy(&(head(cr))) {
                    true
                } else {
                    xae_raise(concat("Module error: identifier cannot contain '/': ", fn0.to_string()))
                };
                let own = (if al_truthy(&(hassl)) { xae_mod_priv_of_fn(lowfn) } else { None });
                let _ok = xae_mod_chk_priv_stk(vec![tail(tail(f))], privmap, own);
                xae_mod_enforce_privs_loop(tail(forms), privmap, hasauth, tail(cr), cons(f, acc))
            } else if (((hn == "struct") || (hn == "defstruct") || (hn == "data") || (hn == "type")) &&
                pairp(tail(f)) &&
                (!xae_def_hdr_name(head(tail(f))).is_none())) {
                let tn0 = xae_def_hdr_name(head(tail(f)));
                let lowt = string_downcase(tn0.to_string());
                let hassl = (string_find(lowt, "/", 0) >= 0);
                let cr = if (al_truthy(&(hassl)) && al_truthy(&(hasauth))) {
                    xae_mod_ac_consume(concat("typ:", lowt), authcounts)
                } else {
                    cons(true, authcounts)
                };
                let _auth = if al_truthy(&(head(cr))) {
                    true
                } else {
                    xae_raise(concat("Module error: identifier cannot contain '/': ", lowt))
                };
                let own = (if al_truthy(&(hassl)) { xae_mod_priv_of_fn(lowt) } else { None });
                let _ok = xae_mod_chk_priv_stk(vec![tail(tail(f))], privmap, own);
                xae_mod_enforce_privs_loop(tail(forms), privmap, hasauth, tail(cr), cons(f, acc))
            } else if (hn == "export") {
                let _ok = xae_mod_chk_export_priv(tail(f), privmap);
                xae_mod_enforce_privs_loop(tail(forms), privmap, hasauth, authcounts, cons(f, acc))
            } else {
                let _ok = xae_mod_chk_priv_stk(vec![f], privmap, None);
                xae_mod_enforce_privs_loop(tail(forms), privmap, hasauth, authcounts, cons(f, acc))
            }
        } else {
            let _ok = xae_mod_chk_priv_stk(vec![f], privmap, None);
            xae_mod_enforce_privs_loop(tail(forms), privmap, hasauth, authcounts, cons(f, acc))
        }
    }
}

/// True for an XAO prelude-mangled name `__xam_p<digit>...` (xa-mod-xam-mangled-p).
pub fn xae_mres_xam_mangled_p(nm: Val) -> Val {
    if (nm.len() >= 8) {
        if ((&nm[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xam_p") {
            {
                let c = al_at(nm, 7);
                ((c >= 48) && (c <= 57))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// `(module . member)` of a lowercase `<mod>/<name>` definition name; nil for an unqualified name, a name with an empty
/// part or an XAO prelude mangling.
pub fn xae_mres_split(nm: Val) -> Val {
    let sl = xae_mod_last_slash(nm, 0, -1);
    if ((sl < 1) || (al_wrap((sl + 1)) == nm.len()) || al_truthy(&(xae_mres_xam_mangled_p(nm)))) {
        None
    } else {
        cons(
            (&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
            (&nm[al_wrap((sl + 1))..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        )
    }
}

/// Member part of a lowercase, possibly `<mod>/`-qualified, name.
pub fn xae_mres_member(nm: Val) -> Val {
    let sl = xae_mod_last_slash(nm, 0, -1);
    if (sl < 0) {
        nm
    } else {
        (&nm[al_wrap((sl + 1))..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Name symbol of a struct or variant field spec (a bare symbol or `(name type ...)`).
pub fn xae_mres_field_sym(spec: Val) -> Val {
    if pairp(spec) {
        head(spec)
    } else {
        spec
    }
}

/// The accessor and updater names `<s>-<field>` and `<s>-with-<field>` of a struct's fields, onto `acc`.
pub fn xae_mres_field_names(s: Val, fields: Val, acc: Val) -> Val {
    if (!pairp(fields)) {
        acc
    } else {
        let fs = xae_mres_field_sym(head(fields));
        xae_mres_field_names(s, tail(fields), if (symbolp(fs) && (!fs.is_none())) {
            {
                let fnm = string_downcase(fs.to_string());
                cons(concat(s, "-", fnm), cons(concat(s, "-with-", fnm), acc))
            }
        } else {
            acc
        })
    }
}

/// The accessor names `<v>-<field>` of a data variant's fields, onto `acc`.
pub fn xae_mres_vfield_names(v: Val, fields: Val, acc: Val) -> Val {
    if (!pairp(fields)) {
        acc
    } else {
        let fs = xae_mres_field_sym(head(fields));
        xae_mres_vfield_names(v, tail(fields), if (symbolp(fs) && (!fs.is_none())) {
            cons(concat(v, "-", string_downcase(fs.to_string())), acc)
        } else {
            acc
        })
    }
}

/// The constructor, predicate and accessor names of data variants, onto `acc`.
pub fn xae_mres_variant_names(vars: Val, acc: Val) -> Val {
    if (!pairp(vars)) {
        acc
    } else {
        let v = head(vars);
        let vs = (if pairp(v) { head(v) } else { v });
        let vn = if (symbolp(vs) && (!vs.is_none())) {
            xae_mres_member(string_downcase(vs.to_string()))
        } else {
            None
        };
        xae_mres_variant_names(tail(vars), (if vn.is_none() { acc } else { (if pairp(v) { xae_mres_vfield_names(vn, tail(v), cons(vn, cons(concat(vn, "-p"), acc))) } else { cons(vn, cons(concat(vn, "-p"), acc)) }) }))
    }
}

/// The function names a module definition form with head `hn` and member name `nm` binds: the name of a definition,
/// or the helpers a struct/defstruct or data declaration generates.
pub fn xae_mres_form_names(hn: Val, f: Val, nm: Val) -> Val {
    if ((hn == "struct") || (hn == "defstruct")) {
        xae_mres_field_names(nm, tail(tail(f)), vec![concat("make-", nm), concat(nm, "-p")])
    } else if (hn == "data") {
        xae_mres_variant_names(tail(tail(f)), vec![concat(nm, "-p")])
    } else {
        vec![nm]
    }
}

/// Add each of `names` to the set `acc`, skipping macro-time helper copies (`__xa_mh_*`).
pub fn xae_mres_put_all(names: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else if ((head(names).len() >= 8) &&
        ((&head(names)[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_mh_")) {
        xae_mres_put_all(tail(names), acc)
    } else {
        xae_mres_put_all(tail(names), map_put(acc, head(names), true))
    }
}

/// Index the module function names of the top-level forms: each module maps to the names its own `<mod>/<name>`
/// definitions and struct/data declarations bind. Macro output in a `__xa_mod_top` wrapper defines global names and
/// belongs to no module (xa-mres-index).
pub fn xae_mres_index(stk: Val, mods: Val) -> Val {
    if stk.is_none() {
        mods
    } else {
        let f = head(stk);
        let rem = tail(stk);
        let hn = if (pairp(f) && symbolp(head(f)) && (!head(f).is_none()) && pairp(tail(f))) {
            string_downcase(head(f).to_string())
        } else {
            ""
        };
        let decl = (
            (hn == "def") ||
            (
                (hn == "defun") ||
                (
                    (hn == "def-") ||
                    ((hn == "defun-local") || ((hn == "struct") || ((hn == "defstruct") || (hn == "data"))))
                )
            )
        );
        let hd = (if al_truthy(&(decl)) { xae_def_hdr_name(head(tail(f))) } else { None });
        let sp = if (symbolp(hd) && (!hd.is_none())) {
            xae_mres_split(string_downcase(hd.to_string()))
        } else {
            None
        };
        if ((hn == "progn") && al_truthy(&(xae_proper_list_p(f)))) {
            xae_mres_index(xae_mac_push_any(tail(f), rem), mods)
        } else if sp.is_none() {
            xae_mres_index(rem, mods)
        } else {
            let m = head(sp);
            xae_mres_index(rem, map_put(mods, m, xae_mres_put_all(xae_mres_form_names(hn, f, tail(sp)), al_map_get_or(mods, m, HashMap::new()))))
        }
    }
}

/// The candidate map of the program `forms` one macro wave expands: each module with at least one function name -> that
/// name set (xae-mres-index).
pub fn xae_mres_cands(forms: Val) -> Val {
    xae_mres_index(forms, HashMap::new())
}

/// Module context of a definition the top-level expander walks: `own` inside a module's top-level form, else the module
/// prefix of the definition's name; nil for a macro-time helper copy or an expander-internal name (__xam_def_ctx).
pub fn xae_mres_def_mod(own: Val, hdr: Val) -> Val {
    if (!own.is_none()) {
        own
    } else {
        let s = (if pairp(hdr) { head(hdr) } else { hdr });
        if (s.is_none() || (!symbolp(s))) {
            None
        } else {
            let nm = string_downcase(s.to_string());
            let n = nm.len();
            let i = xae_mod_last_slash(nm, 0, -1);
            let mb = if (i > 0) {
                (&nm[al_wrap((i + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            } else {
                ""
            };
            if ((i <= 0) ||
                (al_wrap((i + 1)) >= n) ||
                ((n >= 6) &&
                    ((&nm[0..6] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xam_")) ||
                ((mb.len() >= 8) &&
                    ((&mb[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_mh_"))) {
                None
            } else {
                (&nm[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            }
        }
    }
}

/// Lexical seed of a top-level form expanded in module `m`: a map whose key 0 carries `(m . candidates)` when `m` has
/// resolvable names in `cmap` (the shadowing checks only read string keys), else an empty map.
pub fn xae_mres_ctx(m: Val, cmap: Val) -> Val {
    if (stringp(m) && cmap.contains_key(m)) {
        map_put(HashMap::new(), 0, cons(m, cmap.get(m)))
    } else {
        HashMap::new()
    }
}

/// Output `ex` of the macro `mrec` expanded in lexical scope `lex`, resolved when the macro belongs to the module the
/// expansion site is in (__xam_mres_out).
pub fn xae_mres_out(ex: Val, mrec: Val, lex: Val) -> Val {
    let ctx = al_map_get_or(lex, 0, None);
    if (pairp(ctx) && (head(ctx) == al_vec_get_or(mrec, 6, None))) {
        xae_mres_run(vec![vec![0, ex, lex]], None, head(ctx), tail(ctx))
    } else {
        ex
    }
}

/// A free name naming a candidate of module `m` that scope `sc` does not bind becomes `m/<name>`.
pub fn xae_mres_sym(s: Val, sc: Val, m: Val, cands: Val) -> Val {
    if s.is_none() {
        s
    } else {
        let nm = string_downcase(s.to_string());
        if ((!sc.contains_key(nm)) && cands.contains_key(nm)) {
            string_to_symbol(concat(m, "/", nm))
        } else {
            s
        }
    }
}

/// Heads of quoted data, declarations and metadata records, kept as written with all their subforms.
pub fn xae_mres_opq_p(hn: Val) -> Val {
    (
        (hn == "quote") ||
        (
            (hn == "__xa_vec_lit") ||
            (
                (hn == "unquote") ||
                (
                    (hn == "unquote-splicing") ||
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
                                                (hn == "defmacro") ||
                                                (
                                                    (hn == "module") ||
                                                    (
                                                        (hn == "import") ||
                                                        (
                                                            (hn == "export") ||
                                                            (
                                                                (hn == "export-c") ||
                                                                (
                                                                    (hn == "extern-c") ||
                                                                    (
                                                                        (hn == "law") ||
                                                                        (
                                                                            (hn == "bidi-law") ||
                                                                            (
                                                                                (hn == "verify-theorem") ||
                                                                                (
                                                                                    (hn.len() > 5) &&
                                                                                    (
                                                                                        ((&hn[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_") &&
                                                                                        (string_find(hn, "meta", 0) >= 0)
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

/// Special forms whose head stays as written (a module function may share the name) while every argument resolves.
pub fn xae_mres_spf_p(hn: Val) -> Val {
    (
        (hn == "if") ||
        (
            (hn == "and") ||
            (
                (hn == "or") ||
                (
                    (hn == "progn") ||
                    (
                        (hn == "values") ||
                        (
                            (hn == "with-arena") ||
                            (
                                (hn == "catch-return") ||
                                (
                                    (hn == "return-val") ||
                                    ((hn == "future") || ((hn == "->>") || ((hn == "__xa_while") || (hn == "__xa_setq"))))
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Contract clause heads recognized at the start of a definition body.
pub fn xae_mres_ctr_p(hn: Val) -> Val {
    ((hn == "requires") || ((hn == "ensures") || (hn == "decreases")))
}

/// Capability annotation: a `!name` symbol or a list headed by one (__xam_cap_p).
pub fn xae_mres_cap_p(x: Val) -> Val {
    let s = (if pairp(x) { head(x) } else { x });
    (
        symbolp(s) &&
        ((!s.is_none()) && ((s.to_string().len() > 1) && (al_at(s.to_string(), 0) == 33)))
    )
}

/// Proper-list length, or -1 for an improper list.
pub fn xae_mres_len(x: Val) -> Val {
    xae_proper_list_len_loop(x, 0)
}

/// Reverse the work items of `racc` onto `tl`.
pub fn xae_mres_revon(racc: Val, tl: Val) -> Val {
    if racc.is_none() {
        tl
    } else {
        xae_mres_revon(tail(racc), cons(head(racc), tl))
    }
}

/// Push a resolve item for each of the reversed expressions `rxs` onto the work list.
pub fn xae_mres_xr(rxs: Val, sc: Val, wk: Val) -> Val {
    if rxs.is_none() {
        wk
    } else {
        xae_mres_xr(tail(rxs), sc, cons(vec![0, head(rxs), sc], wk))
    }
}

/// Work items resolving each expression of the proper list `xs` in order, on top of `wk`.
pub fn xae_mres_xs(xs: Val, sc: Val, wk: Val) -> Val {
    xae_mres_xr(reverse(xs), sc, wk)
}

/// Pop `n` values into a list ending in `acc`, keeping their push order; returns the new value stack (list . rest).
pub fn xae_mres_pop(n: Val, vs: Val, acc: Val) -> Val {
    if (n <= 0) {
        cons(acc, vs)
    } else {
        xae_mres_pop(al_wrap((n - 1)), tail(vs), cons(head(vs), acc))
    }
}

/// Work items building a parameter list (reversed in `rps`) whose refinement predicates `(x T pred ...)` resolve in the
/// parameter scope `psc`; every other parameter stays as written.
pub fn xae_mres_pr(rps: Val, psc: Val, wk: Val) -> Val {
    if rps.is_none() {
        wk
    } else {
        let p = head(rps);
        xae_mres_pr(tail(rps), psc, if (pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) {
            cons(
                vec![1, head(p)],
                cons(
                    vec![1, head(tail(p))],
                    cons(
                        vec![0, nth(2, p), psc],
                        cons(vec![1, tail(tail(tail(p)))], cons(vec![4], cons(vec![4], cons(vec![4], wk))))
                    )
                )
            )
        } else {
            cons(vec![1, p], wk)
        })
    }
}

/// Work items building one parameter list value (an improper list stays as written).
pub fn xae_mres_ps(ps: Val, psc: Val, wk: Val) -> Val {
    if (xae_mres_len(ps) < 0) {
        cons(vec![1, ps], wk)
    } else {
        xae_mres_pr(reverse(ps), psc, cons(vec![2, xae_mres_len(ps), None], wk))
    }
}

/// Work items for a return type: a refinement `(T pred)` resolves `pred` with `result` in scope.
pub fn xae_mres_rt(rt: Val, psc: Val, wk: Val) -> Val {
    if al_truthy(&(xae_mac_ret_refinement_p(rt))) {
        cons(
            vec![1, head(rt)],
            cons(vec![0, head(tail(rt)), map_put(psc, "result", true)], cons(vec![2, 2, None], wk))
        )
    } else {
        cons(vec![1, rt], wk)
    }
}

/// Work items for a definition body: leading `requires`/`ensures`/`decreases` clauses followed by more forms keep their
/// head (`result` in scope for `ensures` only), then every remaining form resolves in the parameter scope.
pub fn xae_mres_cb(xs: Val, psc: Val, racc: Val, wk: Val) -> Val {
    if (pairp(xs) &&
        pairp(tail(xs)) &&
        pairp(head(xs)) &&
        symbolp(caar(xs)) &&
        (xae_mres_len(head(xs)) >= 1) &&
        al_truthy(&(xae_mres_ctr_p(string_downcase(caar(xs).to_string()))))) {
        xae_mres_cb(tail(xs), psc, cons(
            vec![
                6,
                head(xs),
                if (string_downcase(caar(xs).to_string()) == "ensures") {
                    map_put(psc, "result", true)
                } else {
                    psc
                }
            ],
            racc
        ), wk)
    } else {
        xae_mres_revon(racc, xae_mres_xs(xs, psc, wk))
    }
}

/// Work items for a def-family form: its name, a `-> T` return type and capability annotations stay; parameter
/// refinements, a return refinement, contract clauses and the body resolve with the parameters in scope.
pub fn xae_mres_def(x: Val, sc: Val, wk: Val) -> Val {
    if (xae_mres_len(x) < 3) {
        cons(vec![1, x], wk)
    } else {
        let ps = nth(2, x);
        let psc = xae_mac_bind_ps(ps, sc);
        let rest = tail(tail(tail(x)));
        let hasr = (
            pairp(rest) &&
            (
                symbolp(head(rest)) &&
                ((head(rest).to_string() == "->") && (pairp(tail(rest)) && pairp(tail(tail(rest)))))
            )
        );
        let aft = (if al_truthy(&(hasr)) { tail(tail(rest)) } else { rest });
        let hasc = if pairp(aft) {
            (if al_truthy(&(xae_mres_cap_p(head(aft)))) { pairp(tail(aft)) } else { None })
        } else {
            None
        };
        let tl = xae_mres_cb((if al_truthy(&(hasc)) { tail(aft) } else { aft }), psc, None, cons(vec![2, xae_mres_len(x), None], wk));
        let tl2 = (if al_truthy(&(hasc)) { cons(vec![1, head(aft)], tl) } else { tl });
        let tl3 = if al_truthy(&(hasr)) {
            cons(vec![1, head(rest)], xae_mres_rt(head(tail(rest)), psc, tl2))
        } else {
            tl2
        };
        cons(vec![1, head(x)], cons(vec![1, head(tail(x))], xae_mres_ps(ps, psc, tl3)))
    }
}

/// Work items for `(lambda params [-> T] body...)`: the parameters scope the refinements and the body.
pub fn xae_mres_lam(x: Val, sc: Val, wk: Val) -> Val {
    if (xae_mres_len(x) < 2) {
        cons(vec![1, x], wk)
    } else {
        let ps = head(tail(x));
        let psc = xae_mac_bind_ps(ps, sc);
        let aft = tail(tail(x));
        let hasr = (pairp(aft) && (symbolp(head(aft)) && ((head(aft).to_string() == "->") && pairp(tail(aft)))));
        let tl = xae_mres_xs((if al_truthy(&(hasr)) { tail(tail(aft)) } else { aft }), psc, cons(vec![2, xae_mres_len(x), None], wk));
        let tl2 = if al_truthy(&(hasr)) {
            cons(vec![1, head(aft)], cons(vec![1, head(tail(aft))], tl))
        } else {
            tl
        };
        cons(vec![1, head(x)], xae_mres_ps(ps, psc, tl2))
    }
}

/// Let-binding loop: a `(name init)` binding resolves `init` in the outer scope `osc` (the growing scope `nsc` for
/// `let*`) and binds `name`; any other shape stays and binds its name. Then the body resolves in the scope of every binder.
pub fn xae_mres_bn(bs: Val, osc: Val, isstar: Val, nsc: Val, racc: Val, nb: Val, x: Val, wk: Val) -> Val {
    if bs.is_none() {
        xae_mres_revon(racc, cons(vec![2, nb, None], xae_mres_xs(tail(tail(x)), nsc, cons(vec![2, xae_mres_len(x), None], wk))))
    } else {
        let b = head(bs);
        if (pairp(b) && (xae_mres_len(b) == 2)) {
            xae_mres_bn(tail(bs), osc, isstar, xae_mac_bind_one(head(b), nsc), cons(
                vec![2, 2, None],
                cons(
                    vec![0, head(tail(b)), (if al_truthy(&(isstar)) { nsc } else { osc })],
                    cons(vec![1, head(b)], racc)
                )
            ), al_wrap((nb + 1)), x, wk)
        } else {
            xae_mres_bn(tail(bs), osc, isstar, xae_mac_bind_one(b, nsc), cons(vec![1, b], racc), al_wrap((nb + 1)), x, wk)
        }
    }
}

/// Work items for `let`/`let*`/`par-let` (a malformed form stays as written).
pub fn xae_mres_let(x: Val, isstar: Val, sc: Val, wk: Val) -> Val {
    if ((xae_mres_len(x) < 2) || (xae_mres_len(head(tail(x))) < 0)) {
        cons(vec![1, x], wk)
    } else {
        xae_mres_bn(head(tail(x)), sc, isstar, sc, vec![vec![1, head(x)]], 0, x, wk)
    }
}

/// True for a `recv-match` timeout pattern `(:after ms ...)`.
pub fn xae_mres_aft_p(pat: Val) -> Val {
    (
        pairp(pat) &&
        (
            symbolp(head(pat)) &&
            (
                (!head(pat).is_none()) &&
                ((string_downcase(head(pat).to_string()) == ":after") && pairp(tail(pat)))
            )
        )
    )
}

/// Work items for one clause (mode 0 `cond`: every element; 1 `case`: keys stay; 2 `match` and 3 `recv-match`: the
/// pattern stays and its names scope the arm, a `(:after ms)` timeout resolves in the outer scope).
pub fn xae_mres_cl(cl: Val, sc: Val, mode: Val, wk: Val) -> Val {
    if (xae_mres_len(cl) < 1) {
        cons(vec![1, cl], wk)
    } else if (mode == 0) {
        cons(vec![5, cl, sc], wk)
    } else if (mode == 1) {
        cons(vec![1, head(cl)], xae_mres_xs(tail(cl), sc, cons(vec![2, xae_mres_len(cl), None], wk)))
    } else if ((mode == 3) && al_truthy(&(xae_mres_aft_p(head(cl))))) {
        cons(
            vec![1, caar(cl)],
            cons(
                vec![0, head(tail(head(cl))), sc],
                cons(
                    vec![1, tail(tail(head(cl)))],
                    cons(vec![4], cons(vec![4], xae_mres_xs(tail(cl), sc, cons(vec![2, xae_mres_len(cl), None], wk))))
                )
            )
        )
    } else {
        cons(
            vec![1, head(cl)],
            xae_mres_xs(tail(cl), xae_mac_clause_pat_lex(head(cl), sc), cons(vec![2, xae_mres_len(cl), None], wk))
        )
    }
}

/// Work items for the clauses (reversed in `rcls`), one value each, on top of `wk`.
pub fn xae_mres_clr(rcls: Val, sc: Val, mode: Val, wk: Val) -> Val {
    if rcls.is_none() {
        wk
    } else {
        xae_mres_clr(tail(rcls), sc, mode, xae_mres_cl(head(rcls), sc, mode, wk))
    }
}

/// Work items resolving a proper list headed by the symbol named `hn`.
pub fn xae_mres_form(x: Val, hn: Val, sc: Val, wk: Val) -> Val {
    if al_truthy(&(xae_mres_opq_p(hn))) {
        cons(vec![1, x], wk)
    } else if (hn == "quasiquote") {
        if (xae_mres_len(x) == 2) {
            cons(vec![1, head(x)], cons(vec![3, head(tail(x)), 0, sc], cons(vec![2, 2, None], wk)))
        } else {
            cons(vec![1, x], wk)
        }
    } else if ((hn == "let") || (hn == "let*") || (hn == "par-let")) {
        xae_mres_let(x, (hn == "let*"), sc, wk)
    } else if (hn == "lambda") {
        xae_mres_lam(x, sc, wk)
    } else if ((hn == "bind") || (hn == "mv-let")) {
        if (xae_mres_len(x) >= 3) {
            cons(
                vec![1, head(x)],
                cons(
                    vec![1, head(tail(x))],
                    cons(
                        vec![0, nth(2, x), sc],
                        xae_mres_xs(tail(tail(tail(x))), xae_mac_bind_ps(head(tail(x)), sc), cons(vec![2, xae_mres_len(x), None], wk))
                    )
                )
            )
        } else {
            cons(vec![1, x], wk)
        }
    } else if ((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) {
        xae_mres_def(x, sc, wk)
    } else if (hn == "cond") {
        cons(
            vec![1, head(x)],
            xae_mres_clr(reverse(tail(x)), sc, 0, cons(vec![2, xae_mres_len(x), None], wk))
        )
    } else if ((hn == "case") || (hn == "match")) {
        if (xae_mres_len(x) >= 2) {
            cons(
                vec![1, head(x)],
                cons(
                    vec![0, head(tail(x)), sc],
                    xae_mres_clr(reverse(tail(tail(x))), sc, (if (hn == "case") { 1 } else { 2 }), cons(vec![2, xae_mres_len(x), None], wk))
                )
            )
        } else {
            cons(vec![1, x], wk)
        }
    } else if (hn == "recv-match") {
        cons(
            vec![1, head(x)],
            xae_mres_clr(reverse(tail(x)), sc, 3, cons(vec![2, xae_mres_len(x), None], wk))
        )
    } else if al_truthy(&(xae_mres_spf_p(hn))) {
        cons(vec![6, x, sc], wk)
    } else {
        cons(vec![5, x, sc], wk)
    }
}

/// Work items resolving one expression `x` in scope `sc`.
pub fn xae_mres_ex(x: Val, sc: Val, m: Val, cands: Val, wk: Val) -> Val {
    if symbolp(x) {
        cons(vec![1, xae_mres_sym(x, sc, m, cands)], wk)
    } else if ((!pairp(x)) || (xae_mres_len(x) < 0)) {
        cons(vec![1, x], wk)
    } else if (head(x).is_none() || (!symbolp(head(x)))) {
        cons(vec![5, x, sc], wk)
    } else {
        xae_mres_form(x, string_downcase(head(x).to_string()), sc, wk)
    }
}

/// Work items walking quasiquote template `q` at nesting depth `d`: only the expressions of depth-0 unquote holes resolve.
pub fn xae_mres_qq(q: Val, d: Val, sc: Val, wk: Val) -> Val {
    if (!pairp(q)) {
        cons(vec![1, q], wk)
    } else {
        let hd = head(q);
        let hn = (if (symbolp(hd) && (!hd.is_none())) { string_downcase(hd.to_string()) } else { "" });
        let one = (pairp(tail(q)) && tail(tail(q)).is_none());
        if (al_truthy(&(one)) && ((hn == "unquote") || (hn == "unquote-splicing"))) {
            cons(
                vec![1, hd],
                cons(
                    if (d == 0) {
                        vec![0, head(tail(q)), sc]
                    } else {
                        vec![3, head(tail(q)), al_wrap((d - 1)), sc]
                    },
                    cons(vec![2, 2, None], wk)
                )
            )
        } else if (al_truthy(&(one)) && (hn == "quasiquote")) {
            cons(vec![1, hd], cons(vec![3, head(tail(q)), al_wrap((d + 1)), sc], cons(vec![2, 2, None], wk)))
        } else {
            cons(vec![3, hd, d, sc], cons(vec![3, tail(q), d, sc], cons(vec![4], wk)))
        }
    }
}

/// Work-stack resolver (no native recursion over the output): item kinds 0 resolve an expression, 1 push a value,
/// 2 build a list from the top n values, 3 walk a quasiquote template, 4 cons the top two values, 5 resolve every
/// element of a list, 6 keep a list's head and resolve the rest. Returns the last value left.
pub fn xae_mres_run(wk: Val, vs: Val, m: Val, cands: Val) -> Val {
    if wk.is_none() {
        head(vs)
    } else {
        let it = head(wk);
        let rem = tail(wk);
        let k = head(it);
        if (k == 0) {
            xae_mres_run(xae_mres_ex(head(tail(it)), nth(2, it), m, cands, rem), vs, m, cands)
        } else if (k == 1) {
            xae_mres_run(rem, cons(head(tail(it)), vs), m, cands)
        } else if (k == 2) {
            xae_mres_run(rem, xae_mres_pop(head(tail(it)), vs, nth(2, it)), m, cands)
        } else if (k == 3) {
            xae_mres_run(xae_mres_qq(head(tail(it)), nth(2, it), nth(3, it), rem), vs, m, cands)
        } else if (k == 4) {
            xae_mres_run(rem, cons(cons(head(tail(vs)), head(vs)), tail(tail(vs))), m, cands)
        } else if (k == 5) {
            xae_mres_run(xae_mres_xs(head(tail(it)), nth(2, it), cons(vec![2, xae_mres_len(head(tail(it))), None], rem)), vs, m, cands)
        } else {
            xae_mres_run(cons(
                vec![1, head(head(tail(it)))],
                xae_mres_xs(tail(head(tail(it))), nth(2, it), cons(vec![2, xae_mres_len(head(tail(it))), None], rem))
            ), vs, m, cands)
        }
    }
}

/// Collects lowercase symbol names from a top-level import's :only list without raising on malformed input.
pub fn xae_mod_imp_only_set(syms: Val, acc: Val) -> Val {
    if syms.is_none() {
        cons(true, acc)
    } else if (pairp(syms) && symbolp(head(syms)) && (!head(syms).is_none())) {
        xae_mod_imp_only_set(tail(syms), map_put(acc, string_downcase(head(syms).to_string()), true))
    } else {
        None
    }
}

/// Parses top-level import options to detect unqualified imports (:as absent) and any :only filter without raising.
pub fn xae_mod_imp_unqual_opts(opts: Val, hasonly: Val, onlyset: Val) -> Val {
    if opts.is_none() {
        vec![true, hasonly, onlyset]
    } else if (!symbolp(head(opts))) {
        None
    } else {
        let ks = string_downcase(head(opts).to_string());
        if (ks == ":as") {
            None
        } else if (ks == ":only") {
            if (al_truthy(&(hasonly)) ||
                (!pairp(tail(opts))) ||
                (!al_truthy(&(xae_proper_list_p(head(tail(opts))))))) {
                None
            } else {
                let os = xae_mod_imp_only_set(head(tail(opts)), HashMap::new());
                if os.is_none() {
                    None
                } else {
                    xae_mod_imp_unqual_opts(tail(tail(opts)), true, tail(os))
                }
            }
        } else {
            None
        }
    }
}

/// Adds unqualified-imported exported type arities from one module into the top-level type map for struct parsing.
pub fn xae_mod_imp_add_types(ks: Val, expmap: Val, typmap: Val, hasonly: Val, onlyset: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        if (expmap.contains_key(k) && (hasonly.is_none() || onlyset.contains_key(k))) {
            let ar0 = typmap.get(k);
            let ar = (if numberp(ar0) { ar0 } else { 0 });
            xae_mod_imp_add_types(tail(ks), expmap, typmap, hasonly, onlyset, map_put(acc, k, ar))
        } else {
            xae_mod_imp_add_types(tail(ks), expmap, typmap, hasonly, onlyset, acc)
        }
    }
}

/// Extends top-level type arities with exported types brought into scope by an unqualified top-level (import ...).
pub fn xae_mod_imp_types_step(impform: Val, modmap: Val, typs: Val) -> Val {
    if ((!al_truthy(&(xae_proper_list_p(impform)))) ||
        (!pairp(tail(impform))) ||
        (!symbolp(head(tail(impform))))) {
        typs
    } else {
        let mrec = modmap.get(string_downcase(head(tail(impform)).to_string()));
        if mrec.is_none() {
            typs
        } else {
            let opts = xae_mod_imp_unqual_opts(tail(tail(impform)), None, HashMap::new());
            if opts.is_none() {
                typs
            } else {
                let typmap = al_at(mrec, 2);
                xae_mod_imp_add_types(map_keys(typmap), al_at(mrec, 0), typmap, al_at(opts, 1), al_at(opts, 2), typs)
            }
        }
    }
}

/// Adds the names a top-level struct/data/type/trait declaration defines (type or trait name, constructor, predicate,
/// accessors, updaters) to the top-level definition set, tracking unqualified imported types in source order so
/// single-field structs referencing imported types parse accurately before collision checks.
pub fn xae_mod_top_decl_defs(forms: Val, modmap: Val, toptypes: Val, defs: Val) -> Val {
    if forms.is_none() {
        defs
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "import") {
                xae_mod_top_decl_defs(tail(forms), modmap, xae_mod_imp_types_step(f, modmap, toptypes), defs)
            } else if ((hn == "struct") || (hn == "defstruct")) {
                let hinfo = xae_parse_type_hdr(head(tail(f)), "Struct error");
                let sname = al_at(hinfo, 0);
                let d0 = map_put(map_put(map_put(defs, sname, true), concat("make-", sname), true), concat(sname, "-p"), true);
                let d1 = if al_truthy(&(xae_proper_list_p(f))) {
                    {
                        let fields = xae_mod_raw_struct_fields(tail(tail(f)), xae_tparam_set(al_at(hinfo, 2), HashMap::new()), toptypes);
                        if al_truthy(&(xae_proper_list_p(fields))) {
                            xae_mod_add_struct_defs(sname, fields, d0)
                        } else {
                            d0
                        }
                    }
                } else {
                    d0
                };
                xae_mod_top_decl_defs(tail(forms), modmap, toptypes, d1)
            } else if (hn == "data") {
                let tname = al_at(xae_parse_type_hdr(head(tail(f)), "Data error"), 0);
                xae_mod_top_decl_defs(tail(forms), modmap, toptypes, map_put(map_put(defs, tname, true), concat(tname, "-p"), true))
            } else if (hn == "type") {
                let aname = al_at(xae_parse_type_alias_hdr(head(tail(f))), 0);
                xae_mod_top_decl_defs(tail(forms), modmap, toptypes, map_put(defs, aname, true))
            } else if ((hn == "trait") &&
                pairp(head(tail(f))) &&
                symbolp(head(head(tail(f)))) &&
                (!head(head(tail(f))).is_none())) {
                xae_mod_top_decl_defs(tail(forms), modmap, toptypes, map_put(defs, string_downcase(head(head(tail(f))).to_string()), true))
            } else {
                xae_mod_top_decl_defs(tail(forms), modmap, toptypes, defs)
            }
        } else {
            xae_mod_top_decl_defs(tail(forms), modmap, toptypes, defs)
        }
    }
}

/// Runs module collection, rewriting, and privacy/auth map construction, returning
/// `#(rewritten-forms privmap top-unqual authcounts modmap)`.
pub fn xae_expand_modules_with_privs_u(forms: Val) -> Val {
    let outer_types = xae_mod_prescan_types(forms, HashMap::new());
    let mod_exptyps = xae_mod_prescan_mod_exptyps(forms, HashMap::new());
    let col = xae_mod_collect_loop(
        outer_types,
        mod_exptyps,
        forms,
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new()
    );
    let modmap = al_at(col, 0);
    let privmap = xae_mod_build_privmap_loop(map_keys(modmap), modmap, HashMap::new());
    let topdefs = xae_mod_top_decl_defs(forms, modmap, al_at(col, 2), al_at(col, 1));
    let topmfl = (if (modmap.len() == 0) { cons(HashMap::new(), None) } else { xae_mfl_module(forms) });
    let env0 = vec![
        None,
        topdefs,
        al_at(col, 2),
        al_at(col, 3),
        HashMap::new(),
        HashMap::new(),
        modmap,
        None,
        tail(topmfl),
        head(topmfl),
        HashMap::new(),
        HashMap::new(),
        outer_types
    ];
    let rwp = xae_mod_rw_top_list_u(outer_types, forms, env0, None, None);
    let authcounts = if (modmap.len() == 0) {
        HashMap::new()
    } else {
        xae_mod_build_authcounts(head(rwp), HashMap::new())
    };
    vec![head(rwp), privmap, tail(rwp), authcounts, modmap]
}

/// Pass 1 of type prescanning: indexes struct, data, and type alias arities/bodies while rejecting alias name collisions.
pub fn xae_prescan_collect_loop(forms: Val, smap: Val, sd_seen: Val, al_seen: Val, al_names: Val) -> Val {
    if forms.is_none() {
        cons(smap, reverse(al_names))
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "progn") && al_truthy(&(xae_proper_list_p(f)))) {
                xae_prescan_collect_loop(append(tail(f), tail(forms)), smap, sd_seen, al_seen, al_names)
            } else if ((hn == "struct") || (hn == "defstruct") || (hn == "data")) {
                let hdr = head(tail(f));
                if (symbolp(hdr) && (!hdr.is_none())) {
                    let nm = string_downcase(hdr.to_string());
                    if al_seen.contains_key(nm) {
                        xae_raise(concat("Type error: duplicate type definition ", nm))
                    } else {
                        xae_prescan_collect_loop(tail(forms), xae_t21a_prescan_carrier(f, nm, None, map_put(smap, string_to_symbol(concat("__typ_decl:", nm)), 0)), map_put(sd_seen, nm, true), al_seen, al_names)
                    }
                } else if (pairp(hdr) &&
                    symbolp(head(hdr)) &&
                    (!head(hdr).is_none()) &&
                    (xae_proper_list_len_loop(tail(hdr), 0) > 0)) {
                    let nm = string_downcase(head(hdr).to_string());
                    let ar = xae_proper_list_len_loop(tail(hdr), 0);
                    let tps = xae_collect_sym_strs(tail(hdr), None);
                    if al_seen.contains_key(nm) {
                        xae_raise(concat("Type error: duplicate type definition ", nm))
                    } else {
                        xae_prescan_collect_loop(tail(forms), xae_t21a_prescan_carrier(
                            f,
                            nm,
                            reverse(tps),
                            xae_smap_add_all_tparams(
                                map_put(map_put(smap, string_to_symbol(concat("__typ_decl:", nm)), ar), string_to_symbol(concat("__typ_params:", nm)), reverse(tps)),
                                tps
                            )
                        ), map_put(sd_seen, nm, true), al_seen, al_names)
                    }
                } else {
                    xae_prescan_collect_loop(tail(forms), smap, sd_seen, al_seen, al_names)
                }
            } else if (hn == "type") {
                if (!(xae_proper_list_len_loop(f, 0) == 3)) {
                    xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))")
                } else {
                    let hinfo = xae_parse_type_alias_hdr(head(tail(f)));
                    let nm = al_at(hinfo, 0);
                    let ar = al_at(hinfo, 1);
                    let tps = al_at(hinfo, 2);
                    let rhs = nth(2, f);
                    if al_seen.contains_key(nm) {
                        xae_raise(concat("Type error: duplicate type alias ", nm))
                    } else if sd_seen.contains_key(nm) {
                        xae_raise(concat("Type error: duplicate type definition ", nm))
                    } else {
                        let sm1 = map_put(map_put(map_put(map_put(smap, sym("__xae_has_alias"), true), string_to_symbol(concat("__typ_decl:", nm)), ar), string_to_symbol(concat("__typ_params:", nm)), tps), string_to_symbol(concat("__typ_alias:", nm)), vec![tps, rhs]);
                        xae_prescan_collect_loop(tail(forms), sm1, sd_seen, map_put(al_seen, nm, true), cons(nm, al_names))
                    }
                }
            } else {
                xae_prescan_collect_loop(tail(forms), smap, sd_seen, al_seen, al_names)
            }
        } else {
            xae_prescan_collect_loop(tail(forms), smap, sd_seen, al_seen, al_names)
        }
    }
}

/// Pass 2 of type prescanning: validates every collected type alias RHS for boundness, arities, and expanded validity.
pub fn xae_prescan_validate_aliases(al_names: Val, smap: Val) -> Val {
    if al_names.is_none() {
        true
    } else {
        let arec = xae_lookup_alias(head(al_names), smap);
        if (!arec.is_none()) {
            xae_validate_and_expand_ret_type(
                al_at(arec, 1),
                smap,
                xae_tparam_set(al_at(arec, 0), HashMap::new()),
                xae_tparam_set(al_at(arec, 0), HashMap::new())
            );
        } else {
            true;
        }
        xae_prescan_validate_aliases(tail(al_names), smap)
    }
}

/// Lenient type prescan for intermediate macro-expansion waves where macro-emitted types may not yet be expanded.
pub fn xae_prescan_type_decls_soft(forms: Val, smap: Val) -> Val {
    let res = catch_return(|| cons(
        xae_ok_sentinel,
        head(xae_prescan_collect_loop(forms, smap, HashMap::new(), HashMap::new(), None))
    ));
    if (pairp(res) && al_eq(head(res), xae_ok_sentinel)) {
        tail(res)
    } else {
        smap
    }
}

/// Pre-populates struct, data, and type alias declarations into smap and verifies alias acyclicity and well-formedness.
pub fn xae_prescan_type_decls_loop(forms: Val, smap: Val) -> Val {
    let res = xae_prescan_collect_loop(forms, smap, HashMap::new(), HashMap::new(), None);
    let sm1 = head(res);
    let al_names = tail(res);
    if (!al_names.is_none()) {
        xae_alias_check_all(al_names, HashMap::new(), sm1);
        xae_prescan_validate_aliases(al_names, sm1);
    } else {
        true;
    }
    xae_t21a_finalize_prescan(reverse(al_map_get_or(sm1, sym("__nt_names"), None)), sm1)
}

