// [Alien pure view (rust) | 218 fns, 0 structs | 0 effectful]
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

/// Walk every form for an `int`, `num` or `number` symbol outside call-head and quoted positions,
/// returning `(values uses-int uses-num)` straight from the AST (comments and strings never count).
pub fn xar_num_type_uses(forms: Val) -> Val {
    xar_num_uses_loop(forms, None, None)
}

/// Worklist walk of `xar-num-type-uses`.
// local
fn xar_num_uses_loop(todo: Val, ui: Val, un: Val) -> Val {
    if todo.is_none() {
        (ui, un)
    } else if (!pairp(todo)) {
        (ui, un)
    } else {
        let x = head(todo);
        if symbolp(x) {
            let k = xar_num_kind_of_type(x);
            xar_num_uses_loop(tail(todo), (if al_truthy(&(ui)) { ui } else { al_eq(k, sym("int")) }), (if al_truthy(&(un)) { un } else { al_eq(k, sym("num")) }))
        } else if (pairp(x) &&
            symbolp(head(x)) &&
            al_truthy(&(xar_str_eq2(head(x).to_string(), "quote", "quasiquote")))) {
            xar_num_uses_loop(tail(todo), ui, un)
        } else if (pairp(x) && symbolp(head(x))) {
            xar_num_uses_loop(xar_append_fast(xar_strip_nonlist0(tail(x)), tail(todo)), ui, un)
        } else if pairp(x) {
            xar_num_uses_loop(xar_append_fast(xar_strip_nonlist0(x), tail(todo)), ui, un)
        } else {
            xar_num_uses_loop(tail(todo), ui, un)
        }
    }
}

/// Proper-list prefix of a possibly dotted list.
// local
fn xar_strip_nonlist0(xs: Val) -> Val {
    if pairp(xs) {
        cons(head(xs), xar_strip_nonlist0(tail(xs)))
    } else {
        None
    }
}

/// Header name of a definition form, lowercased, or `""`.
// local
fn xar_np_def_name(f: Val) -> String {
    let h = head(tail(f));
    if symbolp(h) {
        string_downcase(h.to_string())
    } else if (pairp(h) && symbolp(head(h))) {
        string_downcase(head(h).to_string())
    } else {
        ""
    }
}

/// True for a `def`/`def-`/`defun`/`defun-local` form with a parameter list.
// local
fn xar_np_def_p(f: Val) -> bool {
    if pairp(f) {
        if symbolp(head(f)) {
            if al_truthy(&(al_or(
                    xar_str_eq2(head(f).to_string(), "def", "def-"),
                    || xar_str_eq2(head(f).to_string(), "defun", "defun-local")
                ))) {
                (pairp(tail(f)) && pairp(tail(tail(f))))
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

/// Return kind and per-parameter kinds of a definition, the call-site facts the pass needs.
// local
fn xar_np_sig(f: Val) -> Val {
    let params = head(tail(tail(f)));
    let rest = tail(tail(tail(f)));
    let rk = if (pairp(rest) &&
            symbolp(head(rest)) &&
            al_truthy(&(xar_str_eq2(head(rest).to_string(), "->", "|->|"))) &&
            pairp(tail(rest))) {
        xar_num_kind_of_type(head(tail(rest)))
    } else {
        None
    };
    vec![rk, xar_np_param_kinds(params, None)]
}

/// Kinds of a parameter list (stopping at `&rest`, whose collected list is never numeric).
// local
fn xar_np_param_kinds(params: Val, acc: Val) -> Val {
    if (!pairp(params)) {
        reverse(acc)
    } else if (symbolp(head(params)) && (string_downcase(head(params).to_string()) == "&rest")) {
        reverse(acc)
    } else if (pairp(head(params)) && pairp(tail(head(params)))) {
        xar_np_param_kinds(tail(params), cons(xar_num_kind_of_type(head(tail(head(params)))), acc))
    } else {
        xar_np_param_kinds(tail(params), cons(None, acc))
    }
}

/// Collect `fn-low -> #(ret-kind param-kinds)` for every definition (top level and in modules).
// local
fn xar_np_ftbl(forms: Val, tbl: Val) -> Val {
    if (!pairp(forms)) {
        tbl
    } else if al_truthy(&(xar_np_def_p(head(forms)))) {
        xar_np_ftbl(tail(forms), map_put(tbl, xar_np_def_name(head(forms)), xar_np_sig(head(forms))))
    } else if (pairp(head(forms)) &&
        symbolp(head(head(forms))) &&
        (head(head(forms)).to_string() == "module")) {
        xar_np_ftbl(tail(forms), xar_np_ftbl(tail(tail(head(forms))), tbl))
    } else {
        xar_np_ftbl(tail(forms), tbl)
    }
}

/// Bind typed parameters to their numeric kinds and shadow untyped ones.
// local
fn xar_np_bind_params(params: Val, env: Val) -> Val {
    if (!pairp(params)) {
        env
    } else if symbolp(head(params)) {
        xar_np_bind_params(tail(params), map_del(env, string_downcase(head(params).to_string())))
    } else if (pairp(head(params)) && symbolp(head(head(params))) && pairp(tail(head(params)))) {
        let k = xar_num_kind_of_type(head(tail(head(params))));
        let nm = string_downcase(head(head(params)).to_string());
        xar_np_bind_params(tail(params), (if k.is_none() { map_del(env, nm) } else { map_put(env, nm, k) }))
    } else {
        xar_np_bind_params(tail(params), env)
    }
}

/// Helper symbol for one checked operation (`al-int-add`, `al-num-mul`, ...).
// local
fn xar_np_op_sym(kind: String, op: String) -> Val {
    string_to_symbol(concat("al-", kind, "-", xar_np_op_name(op)))
}

/// Name of an arithmetic operator inside a helper symbol.
// local
fn xar_np_op_name(op: String) -> String {
    if (op == "+") {
        "add"
    } else if (op == "-") {
        "sub"
    } else {
        "mul"
    }
}

/// Fold operands left-associatively into nested binary helper calls.
// local
fn xar_np_fold(hs: Val, args: Val) -> Val {
    if tail(args).is_none() {
        head(args)
    } else {
        xar_np_fold(hs, cons(vec![hs, head(args), head(tail(args))], tail(tail(args))))
    }
}

/// Wrap a Rust value bound for a `num` slot in `al-num-from` unless it is already a `num`.
// local
fn xar_np_num_arg(e: Val, k: Val, lang: String) -> Val {
    if ((lang == "rust") && (!(al_eq(k, sym("num"))))) {
        vec![string_to_symbol("al-num-from"), e]
    } else {
        e
    }
}

/// Rewrite a list of expressions, returning `(values exprs kinds)`.
// local
fn xar_np_list(xs: Val, env: Val, ftbl: Val, lang: String, acc_e: Val, acc_k: Val) -> Val {
    if (!pairp(xs)) {
        (reverse(acc_e), reverse(acc_k))
    } else {
        let (e, k) = xar_np_expr(head(xs), env, ftbl, lang);
        xar_np_list(tail(xs), env, ftbl, lang, cons(e, acc_e), cons(k, acc_k))
    }
}

/// Rewrite call arguments for a callee whose parameters have numeric kinds (Rust `num` slots).
// local
fn xar_np_call_args(es: Val, ks: Val, pks: Val, lang: String, acc: Val) -> Val {
    if es.is_none() {
        reverse(acc)
    } else {
        xar_np_call_args(tail(es), tail(ks), (if pairp(pks) { tail(pks) } else { None }), lang, cons(
            if (pairp(pks) && al_eq(head(pks), sym("num"))) {
                xar_np_num_arg(head(es), head(ks), lang)
            } else {
                head(es)
            },
            acc
        ))
    }
}

/// Rewrite `let`/`let*`/`par-let` bindings, threading numeric kinds into the body environment.
// local
fn xar_np_bindings(bs: Val, env0: Val, env: Val, ftbl: Val, lang: String, seq: bool, acc: Val) -> Val {
    if (!pairp(bs)) {
        (reverse(acc), env)
    } else {
        let b = head(bs);
        if (!(pairp(b) && pairp(tail(b)))) {
            xar_np_bindings(tail(bs), env0, env, ftbl, lang, seq, cons(b, acc))
        } else {
            let lhs = head(b);
            let typed = (pairp(lhs) && (symbolp(head(lhs)) && pairp(tail(lhs))));
            let nm = (if al_truthy(&(typed)) { string_downcase(head(lhs).to_string()) } else { (if symbolp(lhs) { string_downcase(lhs.to_string()) } else { "" }) });
            let dk = (if al_truthy(&(typed)) { xar_num_kind_of_type(head(tail(lhs))) } else { None });
            let (ie, ik) = xar_np_expr(head(tail(b)), (if al_truthy(&(seq)) { env } else { env0 }), ftbl, lang);
            let k = (if al_truthy(&(typed)) { dk } else { ik });
            let ie2 = (if al_eq(dk, sym("num")) { xar_np_num_arg(ie, ik, lang) } else { ie });
            let env2 = (if (nm == "") { env } else { (if k.is_none() { map_del(env, nm) } else { map_put(env, nm, k) }) });
            xar_np_bindings(tail(bs), env0, env2, ftbl, lang, seq, cons(cons(lhs, cons(ie2, tail(tail(b)))), acc))
        }
    }
}

/// Rewrite one expression, returning `(values expr kind)`: arithmetic touching a `num` operand calls
/// the checked `al-num-*` helpers in every non-JS target, arithmetic touching an `int` operand calls the
/// checked `al-int-*` helpers in the fixed-width targets (Rust, Go, C++20), and Rust `num` slots get
/// explicit conversions. JavaScript and TypeScript need none: BigInt and Number already behave so.
pub fn xar_np_expr(e: Val, env: Val, ftbl: Val, lang: String) -> Val {
    if (symbolp(e) && (!e.is_none()) && (!(al_eq(e, true)))) {
        (e, al_map_get_or(env, string_downcase(e.to_string()), None))
    } else if (!pairp(e)) {
        (e, None)
    } else if (!symbolp(head(e))) {
        let (es, _ks) = xar_np_list(e, env, ftbl, lang, None, None);
        (es, None)
    } else {
        let hn = string_downcase(head(e).to_string());
        if al_truthy(&(xar_str_eq2(hn, "quote", "quasiquote"))) {
            (e, None)
        } else if (((hn == "+") || (hn == "-") || (hn == "*")) &&
            pairp(tail(e)) &&
            al_truthy(&(xar_proper_list_p(e)))) {
            let (es, ks) = xar_np_list(tail(e), env, ftbl, lang, None, None);
            let has_num = xar_str_in_list_p(
                "num",
                xar_map_list(
                    ks,
                    (|k| {
                        if k.is_none() {
                            ""
                        } else {
                            k.to_string()
                        }
                    })
                )
            );
            let has_int = xar_str_in_list_p(
                "int",
                xar_map_list(
                    ks,
                    (|k| {
                        if k.is_none() {
                            ""
                        } else {
                            k.to_string()
                        }
                    })
                )
            );
            let fixed = xar_str_eq2(lang, "rust", "go");
            let int_ok = (if al_truthy(&(fixed)) { fixed } else { (lang == "cpp") });
            let args = (if ((hn == "-") && tail(es).is_none()) { cons(0, es) } else { es });
            if al_truthy(&(has_num)) {
                (xar_np_fold(xar_np_op_sym("num", hn), args), sym("num"))
            } else if (al_truthy(&(has_int)) && al_truthy(&(int_ok))) {
                (xar_np_fold(xar_np_op_sym("int", hn), args), sym("int"))
            } else if al_truthy(&(has_int)) {
                (cons(head(e), es), sym("int"))
            } else {
                (cons(head(e), es), None)
            }
        } else if ((lang == "go") &&
            (al_truthy(&(xar_str_eq2(hn, "<", ">"))) || al_truthy(&(xar_str_eq2(hn, "<=", ">=")))) &&
            pairp(tail(e)) &&
            pairp(tail(tail(e))) &&
            tail(tail(tail(e))).is_none()) {
            let (es, ks) = xar_np_list(tail(e), env, ftbl, lang, None, None);
            if (al_eq(head(ks), sym("num")) || al_eq(head(tail(ks)), sym("num"))) {
                (cons(
                    string_to_symbol(concat("al-num-", (if (hn == "<") { "lt" } else { (if (hn == ">") { "gt" } else { (if (hn == "<=") { "le" } else { "ge" }) }) }))),
                    es
                ), None)
            } else {
                (cons(head(e), es), None)
            }
        } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) &&
            pairp(tail(e)) &&
            al_truthy(&(xar_proper_list_p(head(tail(e)))))) {
            let (bs, env2) = xar_np_bindings(head(tail(e)), env, env, ftbl, lang, (hn == "let*"), None);
            let (body, ks) = xar_np_list(tail(tail(e)), env2, ftbl, lang, None, None);
            (cons(head(e), cons(bs, body)), (if ks.is_none() { None } else { xar_list_last(ks) }))
        } else if ((hn == "lambda") && pairp(tail(e))) {
            let (body, _ks) = xar_np_list(tail(tail(e)), xar_np_bind_params(head(tail(e)), env), ftbl, lang, None, None);
            (cons(head(e), cons(head(tail(e)), body)), None)
        } else if al_truthy(&(xar_np_def_p(e))) {
            (xar_np_def(e, env, ftbl, lang), None)
        } else if ((hn == "if") && pairp(tail(e))) {
            let (es, ks) = xar_np_list(tail(e), env, ftbl, lang, None, None);
            (cons(head(e), es), if pairp(tail(ks)) {
                al_or(head(tail(ks)), || (if pairp(tail(tail(ks))) { head(tail(tail(ks))) } else { None }))
            } else {
                None
            })
        } else if (hn == "progn") {
            let (es, ks) = xar_np_list(tail(e), env, ftbl, lang, None, None);
            (cons(head(e), es), (if ks.is_none() { None } else { xar_list_last(ks) }))
        } else if ftbl.contains_key(hn) {
            let (es, ks) = xar_np_list(tail(e), env, ftbl, lang, None, None);
            let sig = ftbl.get(hn);
            (cons(head(e), xar_np_call_args(es, ks, al_at(sig, 1), lang, None)), al_at(sig, 0))
        } else if al_truthy(&(xar_proper_list_p(e))) {
            let (es, _ks) = xar_np_list(tail(e), env, ftbl, lang, None, None);
            (cons(head(e), es), None)
        } else {
            (e, None)
        }
    }
}

/// Rewrite one definition's body under its typed parameters, converting a Rust `num` function's
/// non-`num` tail value with `al-num-from`.
pub fn xar_np_def(f: Val, env: Val, ftbl: Val, lang: String) -> Val {
    let params = head(tail(tail(f)));
    let rest = tail(tail(tail(f)));
    let has_ret = if pairp(rest) {
        if symbolp(head(rest)) {
            if al_truthy(&(xar_str_eq2(head(rest).to_string(), "->", "|->|"))) {
                pairp(tail(rest))
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let rk = (if al_truthy(&(has_ret)) { xar_num_kind_of_type(head(tail(rest))) } else { None });
    let pre = (if al_truthy(&(has_ret)) { vec![head(rest), head(tail(rest))] } else { None });
    let tail_2 = (if al_truthy(&(has_ret)) { tail(tail(rest)) } else { rest });
    let env2 = xar_np_bind_params(params, env);
    let (es, ks) = xar_np_list(tail_2, env2, ftbl, lang, None, None);
    let es2 = if (al_eq(rk, sym("num")) &&
            (lang == "rust") &&
            pairp(es) &&
            (!(al_eq(xar_list_last(ks), sym("num"))))) {
        xar_append_fast(
            xar_np_butlast(es, None),
            vec![vec![string_to_symbol("al-num-from"), xar_list_last(es)]]
        )
    } else {
        es
    };
    cons(head(f), cons(head(tail(f)), cons(params, xar_append_fast(pre, es2))))
}

/// All elements of a proper list except its last.
// local
fn xar_np_butlast(xs: Val, acc: Val) -> Val {
    if (xs.is_none() || tail(xs).is_none()) {
        reverse(acc)
    } else {
        xar_np_butlast(tail(xs), cons(head(xs), acc))
    }
}

/// Rewrite the definitions of one scope: top-level and module definitions, impl members and trait
/// default bodies.
// local
fn xar_np_forms(forms: Val, ftbl: Val, lang: String) -> Val {
    xar_map_list(
        forms,
        (|f| {
            if al_truthy(&(xar_np_def_p(f))) {
                xar_np_def(f, HashMap::new(), ftbl, lang)
            } else if (pairp(f) &&
                symbolp(head(f)) &&
                al_truthy(&(xar_str_eq2(head(f).to_string(), "impl", "trait"))) &&
                pairp(tail(f)) &&
                al_truthy(&(xar_proper_list_p(tail(tail(f)))))) {
                cons(
                    head(f),
                    cons(
                        head(tail(f)),
                        xar_map_list(
                            tail(tail(f)),
                            (|d| {
                                if al_truthy(&(xar_np_def_p(d))) {
                                    xar_np_def(d, HashMap::new(), ftbl, lang)
                                } else {
                                    d
                                }
                            })
                        )
                    )
                )
            } else if (pairp(f) &&
                symbolp(head(f)) &&
                (head(f).to_string() == "module") &&
                pairp(tail(f)) &&
                al_truthy(&(xar_proper_list_p(tail(tail(f)))))) {
                cons(head(f), cons(head(tail(f)), xar_np_forms(tail(tail(f)), ftbl, lang)))
            } else {
                f
            }
        })
    )
}

/// Wave-T11 numeric pass: route arithmetic on `int` / `num` values through checked helpers so no
/// target silently wraps or mixes an exact integer with an f64 (only when the program uses them).
pub fn xar_t11_num_pass(forms: Val, lang: String) -> Val {
    if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
        forms
    } else {
        let (ui, un) = xar_num_type_uses(forms);
        if (!(al_truthy(&(ui)) || al_truthy(&(un)))) {
            forms
        } else {
            xar_np_forms(forms, xar_np_ftbl(forms, HashMap::new()), lang)
        }
    }
}

/// Stable reorder moving dispatch entries whose head label (read by `label-of`) is `num`/`number`
/// after all others, so the any-number impl never shadows an `int`, `i64` or `f64` impl.
pub fn xar_num_impls_last(xs: Val, label_of: Val) -> Val {
    xar_append_fast(
        xar_filter(
            xs,
            (|x| {
                (!(al_truthy(&(xar_str_eq2(label_of(x), "num", "number")))))
            })
        ),
        xar_filter(
            xs,
            (|x| {
                xar_str_eq2(label_of(x), "num", "number")
            })
        )
    )
}

/// Prepare a program for one target: desugar default methods, route `int`/`num` arithmetic through
/// checked helpers, and return `(values forms info)`, where `info` maps `norms` (user names), `ui` /
/// `un` (whether `int` / `num` types appear) and `helpers` (checked helpers called) read off the AST.
pub fn xar_t11_prepare(forms: Val, lang: String) -> Val {
    let norms = xar_user_norms(forms);
    let pre = xar_t18b_prepare_pre(forms, lang);
    let (ui, un) = xar_num_type_uses(pre);
    let out = xar_t21_prepare_vecops(
        xar_t15_prepare(
            xar_t18b_prepare_dyn(xar_t11_num_pass(xar_t11_desugar(pre, lang), lang), lang),
            lang
        ),
        lang
    );
    (out, map_put(map_put(map_put(map_put(HashMap::new(), "norms", norms), "ui", ui), "un", un), "helpers", xar_t11_helper_uses(out, HashMap::new())))
}

/// Set of checked-helper stems (`int_add`, `num_from`, ...) called anywhere in the prepared forms,
/// read from call heads only, so a string or comment naming a helper never emits it.
// local
fn xar_t11_helper_uses(todo: Val, acc: Val) -> Val {
    if (!pairp(todo)) {
        acc
    } else if (!pairp(head(todo))) {
        xar_t11_helper_uses(tail(todo), acc)
    } else {
        let x = head(todo);
        let hd = head(x);
        let acc2 = if (symbolp(hd) && (!xar_t11_helper_op(hd.to_string()).is_none())) {
            map_put(acc, xar_t11_helper_stem(hd.to_string()), true)
        } else {
            acc
        };
        if (symbolp(hd) && al_truthy(&(xar_str_eq2(hd.to_string(), "quote", "quasiquote")))) {
            xar_t11_helper_uses(tail(todo), acc2)
        } else {
            xar_t11_helper_uses(xar_append_fast(xar_strip_nonlist0(x), tail(todo)), acc2)
        }
    }
}

/// Helper stem of a checked helper symbol (`al-int-add` -> `int_add`).
// local
fn xar_t11_helper_stem(nm: String) -> String {
    let rest = (&nm[3..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
    let d = string_find(rest, "-", 0);
    concat((&rest[0..d] /* approximate: byte-string sub, panics off a UTF-8 boundary */), "_", (&rest[al_wrap((d + 1))..rest.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
}

/// Record the user-name set, the AST facts and the collision-free numeric type names of one target.
pub fn xar_t11_stbl(stbl: Val, info: Val, lang: String) -> Val {
    let norms = info.get("norms");
    let s0 = map_put(map_put(map_put(map_put((if stbl.is_none() { HashMap::new() } else { stbl }), "__user_norms", norms), "__t11_uses_int", info.get("ui")), "__t11_uses_num", info.get("un")), "__t11_helpers", info.get("helpers"));
    let int_base = (if (lang == "rust") { "AlienInt" } else { "AlInt" });
    map_put(map_put(s0, "__t11_int_name", xar_fresh_name(int_base, norms)), "__t11_num_name", xar_fresh_name("AlienNum", norms))
}

/// Collision-free spelling of a synthesized top-level name in the target (`OrdDefaults`, `Ord_i64`).
pub fn xar_t11_fresh(base: String, stbl: Val) -> String {
    xar_fresh_name(base, (if stbl.is_none() { None } else { stbl.get("__user_norms") }))
}

/// Rendered name of the exact-integer type alias in Rust, Go and C++20.
pub fn xar_t11_int_name(stbl: Val, lang: String) -> String {
    al_map_get_or((if stbl.is_none() { HashMap::new() } else { stbl }), "__t11_int_name", (if (lang == "rust") { "AlienInt" } else { "AlInt" }))
}

/// Rendered name of the Rust any-number type.
pub fn xar_t11_num_name(stbl: Val) -> String {
    al_map_get_or((if stbl.is_none() { HashMap::new() } else { stbl }), "__t11_num_name", "AlienNum")
}

/// Exact-numeric preamble of one target: the `int`/`num` type aliases the program's types use and the
/// checked helpers the prepared AST calls, each stating the target's limit so no answer is silently wrong.
pub fn xar_t11_num_prelude(lang: String, stbl: Val) -> String {
    let used = al_map_get_or((if stbl.is_none() { HashMap::new() } else { stbl }), "__t11_helpers", HashMap::new());
    let any_num = (
        used.contains_key("num_add") ||
        (
            used.contains_key("num_sub") ||
            (
                used.contains_key("num_mul") ||
                (
                    used.contains_key("num_from") ||
                    (
                        used.contains_key("num_lt") ||
                        (used.contains_key("num_gt") || (used.contains_key("num_le") || used.contains_key("num_ge")))
                    )
                )
            )
        )
    );
    let any_int = (used.contains_key("int_add") || (used.contains_key("int_sub") || used.contains_key("int_mul")));
    let ui = if al_truthy(&(any_int)) {
        any_int
    } else {
        if al_truthy(&(any_num)) {
            any_num
        } else {
            (if (!stbl.is_none()) { stbl.get("__t11_uses_int") } else { None })
        }
    };
    let un = if al_truthy(&(any_num)) {
        any_num
    } else {
        (if (!stbl.is_none()) { stbl.get("__t11_uses_num") } else { None })
    };
    if (lang == "rust") {
        xar_t11_rust_prelude(stbl, ui, un, any_int, any_num)
    } else if (lang == "cpp") {
        xar_t11_cpp_prelude(stbl, ui, any_int, any_num)
    } else if (lang == "go") {
        xar_t11_go_prelude(stbl, ui, any_int, any_num, used)
    } else if (lang == "py") {
        if al_truthy(&(any_num)) {
            xar_t11_py_num_helpers()
        } else {
            ""
        }
    } else {
        ""
    }
}

/// Rust `int`/`num` aliases and checked helpers: `int` is `i128`, `num` an enum of exact integer or f64.
// local
fn xar_t11_rust_prelude(stbl: Val, ui: Val, un: Val, any_int: Val, any_num: Val) -> String {
    let iname = xar_t11_int_name(stbl, "rust");
    let nname = xar_t11_num_name(stbl);
    concat(if (al_truthy(&(ui)) || al_truthy(&(un))) {
        concat("// Alien `int` is an exact integer; this Rust view spells it i128 (", iname, "): int arithmetic is checked and\n", "// panics past the i128 range, and an integer literal outside it is a compile error.\n", "pub type ", iname, " = i128;\n")
    } else {
        ""
    }, if (al_truthy(&(any_int)) || al_truthy(&(any_num)) || al_truthy(&(un))) {
        concat(xar_t11_rust_int_fn("add", "checked_add", iname), xar_t11_rust_int_fn("sub", "checked_sub", iname), xar_t11_rust_int_fn("mul", "checked_mul", iname))
    } else {
        ""
    }, if al_truthy(&(un)) {
        concat("// Alien `num` is any number: an exact integer or an f64; mixing the two in arithmetic or a comparison panics,\n", "// as Alien raises a type error.\n", "#[derive(Debug, Clone, Copy, PartialEq)]\n", "pub enum ", nname, " {\n    Int(", iname, "),\n    F64(f64),\n}\n", xar_t11_rust_from(nname, "i32", concat("Int(x as ", iname, ")")), xar_t11_rust_from(nname, "i64", concat("Int(x as ", iname, ")")), xar_t11_rust_from(nname, "i128", "Int(x)"), xar_t11_rust_from(nname, "f64", "F64(x)"), "impl PartialOrd for ", nname, " {\n", "    fn partial_cmp(&self, o: &Self) -> Option<std::cmp::Ordering> {\n", "        match (self, o) {\n", "            (", nname, "::Int(a), ", nname, "::Int(b)) => a.partial_cmp(b),\n", "            (", nname, "::F64(a), ", nname, "::F64(b)) => a.partial_cmp(b),\n", "            _ => panic!(\"Alien num comparison: cannot mix int and f64\"),\n", "        }\n    }\n}\n", "impl std::fmt::Display for ", nname, " {\n", "    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {\n", "        match self {\n            ", nname, "::Int(v) => write!(f, \"{}\", v),\n            ", nname, "::F64(v) => write!(f, \"{:?}\", v),\n        }\n    }\n}\n", "pub fn al_num_from<T: Into<", nname, ">>(x: T) -> ", nname, " {\n    x.into()\n}\n", "pub fn al_num_arith(a: ", nname, ", b: ", nname, ", op: char) -> ", nname, " {\n", "    match (a, b) {\n", "        (", nname, "::Int(x), ", nname, "::Int(y)) => ", nname, "::Int(match op { '+' => al_int_add(x, y), '-' => al_int_sub(x, y), _ => al_int_mul(x, y) }),\n", "        (", nname, "::F64(x), ", nname, "::F64(y)) => ", nname, "::F64(match op { '+' => x + y, '-' => x - y, _ => x * y }),\n", "        _ => panic!(\"Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)\"),\n", "    }\n}\n", xar_t11_rust_num_fn("add", "+", "Add", nname), xar_t11_rust_num_fn("sub", "-", "Sub", nname), xar_t11_rust_num_fn("mul", "*", "Mul", nname))
    } else {
        ""
    }, (if (al_truthy(&(ui)) || al_truthy(&(un))) { "\n" } else { "" }))
}

/// One checked Rust `int` helper.
// local
fn xar_t11_rust_int_fn(op: String, chk: String, iname: String) -> String {
    concat("pub fn al_int_", op, "(a: impl Into<", iname, ">, b: impl Into<", iname, ">) -> ", iname, " {\n", "    a.into().", chk, "(b.into()).expect(\"Alien int overflow: exceeds the Rust view's i128 range\")\n}\n")
}

/// One `From` conversion into the Rust `num` enum.
// local
fn xar_t11_rust_from(nname: String, src: String, a: String) -> String {
    concat("impl From<", src, "> for ", nname, " {\n    fn from(x: ", src, ") -> Self {\n        ", nname, "::", a, "\n    }\n}\n")
}

/// One Rust `num` helper plus its operator impl.
// local
fn xar_t11_rust_num_fn(op: String, sym_op: String, tr: String, nname: String) -> String {
    concat("pub fn al_num_", op, "(a: impl Into<", nname, ">, b: impl Into<", nname, ">) -> ", nname, " {\n", "    al_num_arith(a.into(), b.into(), '", sym_op, "')\n}\n", "impl std::ops::", tr, " for ", nname, " {\n    type Output = ", nname, ";\n", "    fn ", op, "(self, o: ", nname, ") -> ", nname, " {\n        al_num_arith(self, o, '", sym_op, "')\n    }\n}\n")
}

/// C++20 `int` alias and checked helpers: `int` is a 64-bit `AlInt`, `num` an `AlVal`.
// local
fn xar_t11_cpp_prelude(stbl: Val, ui: Val, any_int: Val, any_num: Val) -> String {
    let iname = xar_t11_int_name(stbl, "cpp");
    concat(if al_truthy(&(ui)) {
        concat("// Alien `int` is an exact integer; this C++20 view spells it as 64-bit ", iname, ": int arithmetic is checked and\n", "// throws std::overflow_error past the int64_t range, as does evaluating an integer literal beyond it.\n", "using ", iname, " = int64_t;\n")
    } else {
        ""
    }, if (al_truthy(&(any_int)) || al_truthy(&(any_num))) {
        concat(xar_t11_cpp_int_fn("add", iname), xar_t11_cpp_int_fn("sub", iname), xar_t11_cpp_int_fn("mul", iname))
    } else {
        ""
    }, if al_truthy(&(any_num)) {
        concat("// Alien `num` (any number) is an AlVal holding an int64_t or a double; mixing the two in arithmetic\n", "// throws std::domain_error, as Alien raises a type error.\n", "[[nodiscard]] inline AlVal al_num_arith(const AlVal& a, const AlVal& b, char op) {\n", "  if (a.is_int() && b.is_int()) return AlVal(op == '+' ? al_int_add(a.iv, b.iv) : op == '-' ? al_int_sub(a.iv, b.iv) : al_int_mul(a.iv, b.iv));\n", "  if (a.is_f64() && b.is_f64()) return AlVal(op == '+' ? a.fv + b.fv : op == '-' ? a.fv - b.fv : a.fv * b.fv);\n", "  throw std::domain_error(\"Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)\");\n", "}\n", "[[nodiscard]] inline AlVal al_num_add(const AlVal& a, const AlVal& b) { return al_num_arith(a, b, '+'); }\n", "[[nodiscard]] inline AlVal al_num_sub(const AlVal& a, const AlVal& b) { return al_num_arith(a, b, '-'); }\n", "[[nodiscard]] inline AlVal al_num_mul(const AlVal& a, const AlVal& b) { return al_num_arith(a, b, '*'); }\n")
    } else {
        ""
    }, (if al_truthy(&(ui)) { "\n" } else { "" }))
}

/// One checked C++20 `int` helper.
// local
fn xar_t11_cpp_int_fn(op: String, iname: String) -> String {
    concat("[[nodiscard]] inline ", iname, " al_int_", op, "(", iname, " a, ", iname, " b) {\n", "  ", iname, " r;\n", "  if (__builtin_", op, "_overflow(a, b, &r)) throw std::overflow_error(\"Alien int overflow: exceeds the C++20 view's 64-bit range\");\n", "  return r;\n}\n")
}

/// Go `int` alias and checked helpers: `int` is a 64-bit `AlInt`, `num` an `any`.
// local
fn xar_t11_go_prelude(stbl: Val, ui: Val, any_int: Val, any_num: Val, used: Val) -> String {
    let iname = xar_t11_int_name(stbl, "go");
    concat(if al_truthy(&(ui)) {
        concat("// Alien `int` is an exact integer; this Go view spells it as 64-bit ", iname, ": int arithmetic is checked and\n", "// panics past the int64 range, and an integer literal beyond it is a compile error.\n", "type ", iname, " = int64\n\n")
    } else {
        ""
    }, if (al_truthy(&(any_int)) || al_truthy(&(any_num))) {
        concat("func alIntAdd(a, b ", iname, ") ", iname, " {\n\tr := a + b\n\tif (b > 0 && r < a) || (b < 0 && r > a) {\n\t\tpanic(\"Alien int overflow: exceeds the Go view's 64-bit range\")\n\t}\n\treturn r\n}\n\n", "func alIntSub(a, b ", iname, ") ", iname, " {\n\tr := a - b\n\tif (b < 0 && r < a) || (b > 0 && r > a) {\n\t\tpanic(\"Alien int overflow: exceeds the Go view's 64-bit range\")\n\t}\n\treturn r\n}\n\n", "func alIntMul(a, b ", iname, ") ", iname, " {\n\tif a == 0 || b == 0 {\n\t\treturn 0\n\t}\n\tr := a * b\n", "\tif r/b != a || (a == -1 && b == -1<<63) || (b == -1 && a == -1<<63) {\n\t\tpanic(\"Alien int overflow: exceeds the Go view's 64-bit range\")\n\t}\n\treturn r\n}\n\n")
    } else {
        ""
    }, if al_truthy(&(any_num)) {
        concat("// Alien `num` (any number) is an any holding an int64 or a float64; mixing the two panics, as Alien raises a type error.\n", "func alNumInt(x any) (", iname, ", bool) {\n\tswitch v := x.(type) {\n\tcase int64:\n\t\treturn v, true\n\tcase int:\n\t\treturn ", iname, "(v), true\n\t}\n\treturn 0, false\n}\n\n", "func alNumArith(a, b any, op byte) any {\n\tai, aok := alNumInt(a)\n\tbi, bok := alNumInt(b)\n\tif aok && bok {\n\t\tswitch op {\n\t\tcase '+':\n\t\t\treturn alIntAdd(ai, bi)\n\t\tcase '-':\n\t\t\treturn alIntSub(ai, bi)\n\t\t}\n\t\treturn alIntMul(ai, bi)\n\t}\n", "\taf, afok := a.(float64)\n\tbf, bfok := b.(float64)\n\tif afok && bfok {\n\t\tswitch op {\n\t\tcase '+':\n\t\t\treturn af + bf\n\t\tcase '-':\n\t\t\treturn af - bf\n\t\t}\n\t\treturn af * bf\n\t}\n", "\tpanic(\"Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)\")\n}\n\n", "func alNumAdd(a, b any) any { return alNumArith(a, b, '+') }\n\n", "func alNumSub(a, b any) any { return alNumArith(a, b, '-') }\n\n", "func alNumMul(a, b any) any { return alNumArith(a, b, '*') }\n\n")
    } else {
        ""
    }, if (used.contains_key("num_lt") ||
            used.contains_key("num_gt") ||
            used.contains_key("num_le") ||
            used.contains_key("num_ge")) {
        concat("func alNumCmp(a, b any) int {\n\tai, aok := alNumInt(a)\n\tbi, bok := alNumInt(b)\n\tif aok && bok {\n\t\tif ai < bi {\n\t\t\treturn -1\n\t\t} else if ai > bi {\n\t\t\treturn 1\n\t\t}\n\t\treturn 0\n\t}\n", "\taf, afok := a.(float64)\n\tbf, bfok := b.(float64)\n\tif afok && bfok {\n\t\tif af < bf {\n\t\t\treturn -1\n\t\t} else if af > bf {\n\t\t\treturn 1\n\t\t}\n\t\treturn 0\n\t}\n", "\tpanic(\"Alien num comparison: cannot mix int and f64\")\n}\n\n", "func alNumLt(a, b any) bool { return alNumCmp(a, b) < 0 }\n\n", "func alNumGt(a, b any) bool { return alNumCmp(a, b) > 0 }\n\n", "func alNumLe(a, b any) bool { return alNumCmp(a, b) <= 0 }\n\n", "func alNumGe(a, b any) bool { return alNumCmp(a, b) >= 0 }\n\n")
    } else {
        ""
    })
}

/// Python checked `num` helpers: mixing an int with a float raises TypeError, as Alien does.
// local
fn xar_t11_py_num_helpers() -> String {
    concat("def _al_num_chk(a, b):  # Alien `num`: an exact int or a float; mixing the two is a type error as in Alien\n", "    if isinstance(a, bool) or isinstance(b, bool) or (type(a) is float) != (type(b) is float):\n", "        raise TypeError(\"Alien num arithmetic: cannot mix int and f64\")\n", "def al_num_add(a, b): _al_num_chk(a, b); return a + b\n", "def al_num_sub(a, b): _al_num_chk(a, b); return a - b\n", "def al_num_mul(a, b): _al_num_chk(a, b); return a * b\n")
}

/// Erlang checked `num` helpers appended after the module's functions when the prepared AST calls them.
pub fn xar_t11_erl_num_helpers(info: Val) -> String {
    if (!(al_truthy(&({
        let h = info.get("helpers");
        (h.contains_key("num_add") || (h.contains_key("num_sub") || h.contains_key("num_mul")))
    })))) {
        ""
    } else {
        concat("%% Alien `num`: an exact integer or a float; mixing the two is a type error as in Alien\n", "al_num_add(A, B) when is_integer(A), is_integer(B); is_float(A), is_float(B) -> A + B;\n", "al_num_add(A, B) -> erlang:error({badarith, {cannot_mix_int_and_f64, A, B}}).\n\n", "al_num_sub(A, B) when is_integer(A), is_integer(B); is_float(A), is_float(B) -> A - B;\n", "al_num_sub(A, B) -> erlang:error({badarith, {cannot_mix_int_and_f64, A, B}}).\n\n", "al_num_mul(A, B) when is_integer(A), is_integer(B); is_float(A), is_float(B) -> A * B;\n", "al_num_mul(A, B) -> erlang:error({badarith, {cannot_mix_int_and_f64, A, B}}).\n\n")
    }
}

/// Parameter list, return marker and return type of a definition, the pieces a generated forwarder or
/// interface method reuses verbatim.
pub fn xar_def_sig_parts(d: Val) -> Val {
    let params = xar_strip_rest_marker(head(tail(tail(d))), None);
    let rest = tail(tail(tail(d)));
    let (has_ret, raw_ret, _hc, _cs, _rq, _en, _dc, _body) = xar_split_defun_parts_ev(rest, None);
    (params, has_ret, raw_ret)
}

/// Recognize a `!`-prefixed symbol in a type-argument position (a static capability `!io`, a declared
/// `!e` effect variable, or a `!Type` uniqueness sigil), which is the only shape an effect argument takes.
pub fn xar_bang_sym_p(x: Val) -> bool {
    if symbolp(x) {
        {
            let s = x.to_string();
            ((s.len() > 1) && (al_at(s, 0) == 33))
        }
    } else {
        None
    }
}

/// Lowercased name of a `!`-prefixed symbol with the sigil removed (`!fs-ro` -> `fs-ro`).
pub fn xar_bang_sym_name(x: Val) -> String {
    let s = x.to_string();
    string_downcase((&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
}

/// Recognize a static capability argument (`!io`, `!fs-ro`, ...) applied to an effect-parameterized type.
pub fn xar_cap_type_arg_p(x: Val) -> bool {
    if al_truthy(&(xar_bang_sym_p(x))) {
        xar_cap_name_valid_p(xar_bang_sym_name(x))
    } else {
        None
    }
}

/// Recognize an effect argument filling a slot the applied header does not resolve: when the type constructor is
/// imported or otherwise unknown, a `!`-symbol naming one of the enclosing function's declared effect variables is
/// an effect argument, never a value type (a `!Node` uniqueness sigil names no effect variable and stays a value).
pub fn xar_evset_eff_arg_p(a: Val, tp: Val, evset: Val) -> bool {
    if (tp == "") {
        if (!evset.is_none()) {
            if al_truthy(&(xar_bang_sym_p(a))) {
                evset.contains_key(string_downcase(a.to_string()))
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

/// Recognize built-in Alien type constructors whose arguments must never be stripped as user effect arguments.
pub fn xar_builtin_type_ctor_p(hn: String) -> bool {
    if (hn == "?") {
        true
    } else {
        if (hn == "or") {
            true
        } else {
            if (hn == "tuple") {
                true
            } else {
                if (hn == "values") {
                    true
                } else {
                    if (hn == "future") {
                        true
                    } else {
                        if (hn == "pid") {
                            true
                        } else {
                            if (hn == "list") {
                                true
                            } else {
                                if (hn == "vec") {
                                    true
                                } else {
                                    if (hn == "pvec") {
                                        true
                                    } else {
                                        if (hn == "map") {
                                            true
                                        } else {
                                            if (hn == "pair") {
                                                true
                                            } else {
                                                if (hn == "fn") {
                                                    true
                                                } else {
                                                    if (hn == "function") {
                                                        true
                                                    } else {
                                                        (if (hn == "struct") { true } else { xar_prim_vec_head_p(hn) })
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

/// Recognize one erased effect argument of a type application: a capability (`!io`), a capability set
/// (`(!io !fs)`), the pure spec `()` (on declared effect slots or unresolved constructors), any `!`-symbol
/// filling a declared `!e` slot of the applied header, or a declared effect variable applied to an unresolved constructor.
pub fn xar_eff_type_arg_p(a: Val, tp: Val, evset: Val) -> bool {
    let tp_eff = (if stringp(tp) { xar_eff_var_str_p(tp) } else { None });
    if al_truthy(&(xar_bang_sym_p(a))) {
        al_or(
            xar_cap_type_arg_p(a),
            || (if al_truthy(&(tp_eff)) { tp_eff } else { xar_evset_eff_arg_p(a, tp, evset) })
        )
    } else if a.is_none() {
        (if al_truthy(&(tp_eff)) { tp_eff } else { (tp == "") })
    } else if (pairp(a) &&
        al_truthy(&(xar_proper_list_p(a))) &&
        al_truthy(&(xar_all_p(a, xar_eff_sym_valid_p)))) {
        true
    } else {
        None
    }
}

/// Walk a type application's arguments against the applied declaration's header parameters in
/// lockstep, dropping every argument that fills an `!e` effect slot (or names a capability directly).
pub fn xar_strip_eff_args_loop(args: Val, tps: Val, evset: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let a = head(args);
        let tp = (if pairp(tps) { head(tps) } else { "" });
        let rem_tps = (if pairp(tps) { tail(tps) } else { None });
        if al_truthy(&(xar_eff_type_arg_p(a, tp, evset))) {
            xar_strip_eff_args_loop(tail(args), rem_tps, evset, acc)
        } else {
            xar_strip_eff_args_loop(tail(args), rem_tps, evset, cons(a, acc))
        }
    }
}

/// Cheap guard: could any argument be an effect spec at all (so the applied header is resolved only
/// for the rare effect-parameterized application)?
pub fn xar_any_eff_shaped_arg_p(args: Val) -> bool {
    if (!pairp(args)) {
        None
    } else if (head(args).is_none() ||
        al_truthy(&(xar_bang_sym_p(head(args)))) ||
        (pairp(head(args)) &&
            al_truthy(&(xar_proper_list_p(head(args)))) &&
            al_truthy(&(xar_all_p(head(args), xar_eff_sym_valid_p))))) {
        true
    } else {
        xar_any_eff_shaped_arg_p(tail(args))
    }
}

/// Erase effect arguments from `(Router !io)` / `(Route str i64 !io)` / `(Router ())` so every target's
/// type parameter list carries value types only; built-in constructors, uniqueness sigils (`!vec`, `!Node`),
/// and the `compact` view are untouched.
pub fn xar_strip_eff_type_args(args: Val, hn: Val, stbl: Val, mod_ctx: Val) -> Val {
    if (al_truthy(&(xar_builtin_type_ctor_p(hn))) || (!al_truthy(&(xar_any_eff_shaped_arg_p(args))))) {
        args
    } else {
        xar_strip_eff_args_loop(args, xar_resolve_type_tparams(hn, stbl, mod_ctx), xar_cur_evset(stbl), None)
    }
}

/// Literal natural-number length of a length-indexed vector annotation, or -1 when the argument is
/// missing, is not an integer literal, is negative, or exceeds i64 (`(vec T n)` with a symbolic `n`
/// stays unindexed).
pub fn xar_vec_len_lit(x: Val) -> i64 {
    if (numberp(x) && (!f64p(x)) && (x >= 0) && (x <= 9223372036854775807)) {
        x
    } else {
        -1
    }
}

/// Declared length of `(vec T N)` / `(pvec T N)`, or -1 for a plain one-argument vector annotation.
pub fn xar_vec_tail_len(args: Val) -> i64 {
    if (pairp(args) && pairp(tail(args)) && tail(tail(args)).is_none()) {
        xar_vec_len_lit(head(tail(args)))
    } else {
        -1
    }
}

/// Declared length of a primitive `(f64-vec N)`-style annotation, or -1 when it carries no literal length.
pub fn xar_prim_vec_len(args: Val) -> i64 {
    if (pairp(args) && tail(args).is_none()) {
        xar_vec_len_lit(head(args))
    } else {
        -1
    }
}

/// Recognize the five length-indexable primitive vector heads (`f64-vec`, `i64-vec`, `f32-vec`, `i32-vec`, `u8-vec`).
pub fn xar_prim_vec_head_p(nm: String) -> bool {
    (
        (nm == "f64-vec") ||
        ((nm == "i64-vec") || ((nm == "f32-vec") || ((nm == "i32-vec") || (nm == "u8-vec"))))
    )
}

/// `/* len=N */` provenance comment appended to targets whose type system cannot carry the length itself.
pub fn xar_len_cmt(n: i64) -> String {
    concat(" /* len=", n.to_string(), " */")
}

/// Element type of a primitive length-indexed vector in Python, JS/TS, or Rust (Rust uses it to build `[T; N]`).
pub fn xar_prim_vec_elem(nm: String, lang: String) -> String {
    if (nm == "f64-vec") {
        xar_lang_case(lang, "float", "number", "f64")
    } else if (nm == "f32-vec") {
        xar_lang_case(lang, "float", "number", "f32")
    } else if (nm == "i64-vec") {
        xar_lang_case(lang, "int", "bigint", "i64")
    } else if (nm == "i32-vec") {
        xar_lang_case(lang, "int", "number", "i32")
    } else {
        xar_lang_case(lang, "int", "number", "u8")
    }
}

/// Go element type of a primitive length-indexed vector, used to build `[]T /* len=N */`.
pub fn xar_go_prim_vec_elem(nm: String) -> String {
    if (nm == "f64-vec") {
        "float64"
    } else if (nm == "f32-vec") {
        "float32"
    } else if (nm == "i64-vec") {
        "int64"
    } else if (nm == "i32-vec") {
        "int32"
    } else {
        "uint8"
    }
}

/// C++20 element type of a primitive length-indexed vector, used to build `std::vector<T> /* len=N */`.
pub fn xar_cpp_prim_vec_elem(nm: String) -> String {
    if (nm == "f64-vec") {
        "double"
    } else if (nm == "f32-vec") {
        "float"
    } else if (nm == "i64-vec") {
        "int64_t"
    } else if (nm == "i32-vec") {
        "int32_t"
    } else {
        "uint8_t"
    }
}

/// Erlang element type of a primitive length-indexed vector: Erlang lists carry no length, so
/// `(f64-vec N)` is the same `list(float())` its unindexed spelling renders as.
pub fn xar_erl_prim_vec_elem(nm: String) -> String {
    if ((nm == "f64-vec") || (nm == "f32-vec")) {
        "float()"
    } else {
        "integer()"
    }
}

/// Convert a declaration's generic type parameters (excluding `!`-prefixed effect variables) into collision-free target identifiers and a scoped lookup map.
pub fn xar_disambig_tparams(tps: Val, kw: Val, is_go: Val) -> Val {
    let (vtps, _evs) = xar_partition_tparams(tps);
    if vtps.is_none() {
        (None, None)
    } else {
        xar_disambig_tparams_loop(vtps, kw, is_go, HashMap::new(), None, HashMap::new())
    }
}

/// Recognize Alien's built-in primitive and container type names (ignoring any leading `!` uniqueness
/// sigil).
pub fn xar_known_prim_type_p(nm0: Val) -> Val {
    let (_ub, nm) = xar_strip_bang(nm0);
    (
        (nm == "i64") ||
        (
            (nm == "int") ||
            (
                (nm == "fixnum") ||
                (
                    (nm == "num") ||
                    (
                        (nm == "number") ||
                        (
                            (nm == "f64") ||
                            (
                                (nm == "float") ||
                                (
                                    (nm == "bool") ||
                                    (
                                        (nm == "boolean") ||
                                        (
                                            (nm == "str") ||
                                            (
                                                (nm == "string") ||
                                                (
                                                    (nm == "sym") ||
                                                    (
                                                        (nm == "symbol") ||
                                                        (
                                                            (nm == "slice") ||
                                                            (
                                                                (nm == "f64-vec") ||
                                                                (
                                                                    (nm == "i64-vec") ||
                                                                    (
                                                                        (nm == "f32-vec") ||
                                                                        (
                                                                            (nm == "i32-vec") ||
                                                                            (
                                                                                (nm == "u8-vec") ||
                                                                                (
                                                                                    (nm == "vec") ||
                                                                                    (
                                                                                        (nm == "vector") ||
                                                                                        (
                                                                                            (nm == "pvec") ||
                                                                                            (
                                                                                                (nm == "map") ||
                                                                                                (
                                                                                                    (nm == "pid") ||
                                                                                                    (
                                                                                                        (nm == "any") ||
                                                                                                        (
                                                                                                            (nm == "val") ||
                                                                                                            (
                                                                                                                (nm == "list") ||
                                                                                                                (
                                                                                                                    (nm == "pair") ||
                                                                                                                    (
                                                                                                                        (nm == "tuple") ||
                                                                                                                        (
                                                                                                                            (nm == "future") ||
                                                                                                                            ((nm == "fn") || ((nm == "function") || ((nm == "values") || (nm == "struct"))))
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

/// Check whether a lowercased symbol was declared as a generic type parameter anywhere in the file.
pub fn xar_all_tparams_has_p(nm: Val, stbl: Val) -> Val {
    if (!stbl.is_none()) {
        {
            let atp = stbl.get("__all_tparams");
            ((!atp.is_none()) && atp.contains_key(nm))
        }
    } else {
        None
    }
}

/// Look up the declared type-parameter list for a generic type across qualified, module-local,
/// imported, and top-level scopes.
pub fn xar_resolve_type_tparams(hn: Val, stbl: Val, mod_ctx: Val) -> Val {
    if stbl.is_none() {
        None
    } else {
        let sl = xar_last_slash_loop(hn, 0, hn.len(), -1);
        if ((sl > 0) && (al_wrap((sl + 1)) < hn.len())) {
            let pfx = (&hn[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let mem = (&hn[al_wrap((sl + 1))..hn.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let al = (if mod_ctx.is_none() { None } else { mod_ctx.get(concat("__al_", pfx)) });
            let tm = (if al.is_none() { pfx } else { al });
            stbl.get(concat("__type_tparams_", tm, "/", mem))
        } else {
            let hit_cm = if mod_ctx.is_none() {
                None
            } else {
                {
                    let cm = mod_ctx.get("__curmod");
                    if cm.is_none() {
                        None
                    } else {
                        stbl.get(concat("__type_tparams_", cm, "/", hn))
                    }
                }
            };
            if (!hit_cm.is_none()) {
                hit_cm
            } else {
                let uq = (if mod_ctx.is_none() { None } else { mod_ctx.get(concat("__uq_", hn)) });
                let hit_uq = (if uq.is_none() { None } else { stbl.get(concat("__type_tparams_", uq, "/", hn)) });
                if (!hit_uq.is_none()) {
                    hit_uq
                } else {
                    stbl.get(concat("__type_tparams_", hn))
                }
            }
        }
    }
}

/// Check whether a type name resolves to a known non-generic (0-arity) struct or ADT in the current
/// module context.
pub fn xar_has_zero_type_in_ctx_p(nm: Val, stbl: Val, mod_ctx: Val) -> Val {
    if stbl.is_none() {
        None
    } else {
        let sl = xar_last_slash_loop(nm, 0, nm.len(), -1);
        if ((sl > 0) && (al_wrap((sl + 1)) < nm.len())) {
            let pfx = (&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let mem = (&nm[al_wrap((sl + 1))..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let al = (if mod_ctx.is_none() { None } else { mod_ctx.get(concat("__al_", pfx)) });
            let tm = (if al.is_none() { pfx } else { al });
            (
                stbl.contains_key(concat("__type_", tm, "/", mem)) &&
                (stbl.get(concat("__type_tparams_", tm, "/", mem))).is_none()
            )
        } else {
            let hit_cm = if mod_ctx.is_none() {
                None
            } else {
                {
                    let cm = mod_ctx.get("__curmod");
                    (
                        (!cm.is_none()) &&
                        (
                            stbl.contains_key(concat("__type_", cm, "/", nm)) &&
                            (stbl.get(concat("__type_tparams_", cm, "/", nm))).is_none()
                        )
                    )
                }
            };
            if al_truthy(&(hit_cm)) {
                true
            } else {
                let uq = (if mod_ctx.is_none() { None } else { mod_ctx.get(concat("__uq_", nm)) });
                if ((!uq.is_none()) &&
                    stbl.contains_key(concat("__type_", uq, "/", nm)) &&
                    (stbl.get(concat("__type_tparams_", uq, "/", nm))).is_none()) {
                    true
                } else {
                    (
                        (stbl.contains_key(nm) || stbl.contains_key(concat("__type_", nm))) &&
                        (stbl.get(concat("__type_tparams_", nm))).is_none()
                    )
                }
            }
        }
    }
}

/// Return true when every element of a list is a valid Alien type expression in the current module
/// context.
pub fn xar_is_type_expr_list_ctx_p(xs: Val, stbl: Val, tpset: Val, mod_ctx: Val) -> Val {
    if xs.is_none() {
        true
    } else if (pairp(xs) && al_truthy(&(xar_is_type_expr_ctx_p(head(xs), stbl, tpset, mod_ctx)))) {
        xar_is_type_expr_list_ctx_p(tail(xs), stbl, tpset, mod_ctx)
    } else {
        None
    }
}

/// Validate whether an S-expression is a well-formed Alien type annotation (primitive, generic param,
/// compound, or user type).
pub fn xar_is_type_expr_ctx_p(ty: Val, stbl: Val, tpset: Val, mod_ctx: Val) -> Val {
    if (al_truthy(&(xar_t15_record_p(ty))) ||
        al_truthy(&(xar_t15_projection_trait(ty, stbl))) ||
        al_truthy(&(xar_t18b_dyn_type_p(ty)))) {
        true
    } else if al_truthy(&(xar_t12_sym_lit_p(ty))) {
        true
    } else if al_truthy(&(xar_t12_refine_p(ty, stbl, mod_ctx))) {
        true
    } else if symbolp(ty) {
        let (isb, nm) = xar_strip_bang(string_downcase(ty.to_string()));
        if al_truthy(&(isb)) {
            al_or(
                xar_known_prim_type_p(nm),
                || if ((!tpset.is_none()) && tpset.contains_key(nm)) {
                    true
                } else {
                    xar_all_tparams_has_p(nm, stbl)
                }
            )
        } else {
            al_or(
                xar_known_prim_type_p(nm),
                || if ((!tpset.is_none()) && tpset.contains_key(nm)) {
                    true
                } else {
                    al_or(xar_all_tparams_has_p(nm, stbl), || xar_has_zero_type_in_ctx_p(nm, stbl, mod_ctx))
                }
            )
        }
    } else if (pairp(ty) &&
        al_truthy(&(xar_proper_list_p(ty))) &&
        symbolp(head(ty)) &&
        (!head(ty).is_none()) &&
        (!(al_eq(head(ty), true)))) {
        let (isb, hn) = xar_strip_bang(string_downcase(head(ty).to_string()));
        let args = tail(ty);
        let n = xar_proper_list_len(args);
        if (al_truthy(&(isb)) && (hn == "vec")) {
            if al_truthy(&(if (n == 1) {
                    true
                } else {
                    if (n == 2) {
                        if (xar_vec_tail_len(args) >= 0) {
                            true
                        } else {
                            al_or(
                                xar_t12_len_var_p(head(tail(args)), stbl, tpset),
                                || xar_t21_compound_len_p(head(tail(args)), stbl, tpset)
                            )
                        }
                    } else {
                        None
                    }
                })) {
                xar_is_type_expr_ctx_p(head(args), stbl, tpset, mod_ctx)
            } else {
                None
            }
        } else if (al_truthy(&(isb)) && (hn == "map")) {
            (if (n == 2) { xar_is_type_expr_list_ctx_p(args, stbl, tpset, mod_ctx) } else { None })
        } else if al_truthy(&(xar_prim_vec_head_p(hn))) {
            if (n == 1) {
                if (xar_prim_vec_len(args) >= 0) {
                    true
                } else {
                    al_or(
                        xar_t12_len_var_p(head(args), stbl, tpset),
                        || xar_t21_compound_len_p(head(args), stbl, tpset)
                    )
                }
            } else {
                None
            }
        } else if al_truthy(&(isb)) {
            None
        } else if ((hn == "vec") || (hn == "pvec")) {
            if al_truthy(&(if (n == 1) {
                    true
                } else {
                    if (n == 2) {
                        if (xar_vec_tail_len(args) >= 0) {
                            true
                        } else {
                            al_or(
                                xar_t12_len_var_p(head(tail(args)), stbl, tpset),
                                || xar_t21_compound_len_p(head(tail(args)), stbl, tpset)
                            )
                        }
                    } else {
                        None
                    }
                })) {
                xar_is_type_expr_ctx_p(head(args), stbl, tpset, mod_ctx)
            } else {
                None
            }
        } else if ((hn == "list") || (hn == "?") || (hn == "future")) {
            (if (n == 1) { xar_is_type_expr_ctx_p(head(args), stbl, tpset, mod_ctx) } else { None })
        } else if al_truthy(&(xar_str_eq2(hn, "map", "pair"))) {
            (if (n == 2) { xar_is_type_expr_list_ctx_p(args, stbl, tpset, mod_ctx) } else { None })
        } else if al_truthy(&(xar_str_eq2(hn, "values", "tuple"))) {
            xar_is_type_expr_list_ctx_p(args, stbl, tpset, mod_ctx)
        } else if (hn == "struct") {
            (if (n == 1) { xar_is_type_expr_ctx_p(head(args), stbl, tpset, mod_ctx) } else { None })
        } else if (hn == "or") {
            (if (n >= 2) { xar_is_type_expr_list_ctx_p(args, stbl, tpset, mod_ctx) } else { None })
        } else if (hn == "pid") {
            (if (n == 1) { xar_is_type_expr_ctx_p(head(args), stbl, tpset, mod_ctx) } else { None })
        } else if al_truthy(&(xar_str_eq2(hn, "fn", "function"))) {
            if al_truthy(&(if (n == 2) {
                    true
                } else {
                    (if (n == 3) { xar_eff_spec_valid_p(head(tail(tail(args)))) } else { None })
                })) {
                if al_truthy(&(xar_proper_list_p(head(args)))) {
                    if al_truthy(&(xar_is_type_expr_list_ctx_p(head(args), stbl, tpset, mod_ctx))) {
                        xar_is_type_expr_ctx_p(head(tail(args)), stbl, tpset, mod_ctx)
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
            let lowhd = string_downcase(head(ty).to_string());
            let tps = xar_resolve_type_tparams(lowhd, stbl, mod_ctx);
            let vargs = xar_strip_eff_type_args(args, lowhd, stbl, mod_ctx);
            if (!tps.is_none()) {
                if (xar_proper_list_len(vargs) == xar_proper_list_len(xar_value_tparams(tps))) {
                    xar_is_type_expr_list_ctx_p(vargs, stbl, tpset, mod_ctx)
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

/// Convenience wrapper validating a type expression with local type parameters and no module context.
pub fn xar_is_type_expr_in_p(ty: Val, stbl: Val, tpset: Val) -> Val {
    xar_is_type_expr_ctx_p(ty, stbl, tpset, None)
}

/// Convenience wrapper validating a type expression against the top-level symbol table.
pub fn xar_is_type_expr_p(ty: Val, stbl: Val) -> Val {
    xar_is_type_expr_ctx_p(ty, stbl, None, None)
}

/// Destructure a parameter or field item into `(values sym has-ty ty has-pred pred)` supporting `(x
/// T)` and `(x T pred)` refinements.
pub fn xar_split_typed_param(item: Val) -> Val {
    if (pairp(item) && symbolp(head(item)) && pairp(tail(item))) {
        if tail(tail(item)).is_none() {
            (head(item), true, head(tail(item)), None, None)
        } else if (pairp(tail(tail(item))) && tail(tail(tail(item))).is_none()) {
            (head(item), true, head(tail(item)), true, head(tail(tail(item))))
        } else {
            (sym("_"), None, None, None, None)
        }
    } else if symbolp(item) {
        (item, None, None, None, None)
    } else {
        (sym("_"), None, None, None, None)
    }
}

/// Destructure a possibly typed field/parameter `(name Type)` into `(values sym has-ty ty)`.
pub fn xar_split_typed_item(item: Val) -> Val {
    let (sym_2, has_ty, ty, _hp, _p) = xar_split_typed_param(item);
    (sym_2, has_ty, ty)
}

/// Split a `let` binder into `(values lhs has-ty ty)` when written with a gradual type annotation `(x
/// Type)`.
pub fn xar_split_let_lhs(lhs: Val) -> Val {
    if (pairp(lhs) && symbolp(head(lhs)) && pairp(tail(lhs)) && tail(tail(lhs)).is_none()) {
        (head(lhs), true, head(tail(lhs)))
    } else {
        (lhs, None, None)
    }
}

/// Find the index closing the parenthesis opened at index 0, or -1 when it is never closed.
pub fn xar_paren_close_idx(s: Val, i: Val, n: Val, depth: Val) -> Val {
    if (i >= n) {
        -1
    } else if (al_at(s, i) == 40) {
        xar_paren_close_idx(s, al_wrap((i + 1)), n, al_wrap((depth + 1)))
    } else if (al_at(s, i) == 41) {
        if (depth <= 1) {
            i
        } else {
            xar_paren_close_idx(s, al_wrap((i + 1)), n, al_wrap((depth - 1)))
        }
    } else {
        xar_paren_close_idx(s, al_wrap((i + 1)), n, depth)
    }
}

/// True only when a rendered type string is wrapped in ONE outer parenthesis pair, so a union of two
/// parenthesized function types is still parenthesized before `[]` or `| null` is appended.
pub fn xar_paren_wrapped_p(s: Val) -> Val {
    let n = s.len();
    ((n >= 2) && ((al_at(s, 0) == 40) && (xar_paren_close_idx(s, 0, n, 0) == al_wrap((n - 1)))))
}

/// Splice a nested closed union's members into its parent so `(or i64 (or str bool))` renders as one
/// flat set of alternatives on every target (unions are associative, and Go block comments cannot
/// nest).
pub fn xar_flatten_or_args_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (pairp(head(xs)) &&
        symbolp(head(head(xs))) &&
        al_truthy(&(xar_proper_list_p(head(xs)))) &&
        (string_downcase(head(head(xs)).to_string()) == "or")) {
        xar_flatten_or_args_loop(tail(xs), xar_rev_append(xar_flatten_or_args(tail(head(xs))), acc))
    } else {
        xar_flatten_or_args_loop(tail(xs), cons(head(xs), acc))
    }
}

/// Flatten the member list of a closed union, recursively splicing nested `(or ...)` members.
pub fn xar_flatten_or_args(xs: Val) -> Val {
    if al_truthy(&(xar_proper_list_p(xs))) {
        xar_flatten_or_args_loop(xs, None)
    } else {
        xs
    }
}

/// Recognize the `nil` member of a closed union, written either as the empty list or as the bare
/// symbol `nil`, so `(or T nil)` can be hoisted into the nullable wrapper every target spells itself.
pub fn xar_ty_nil_member_p(x: Val) -> Val {
    (x.is_none() || (symbolp(x) && (string_downcase(x.to_string()) == "nil")))
}

/// Partition a flattened union member list into "saw a nil member" plus the surviving members.
pub fn xar_or_split_nil_loop(xs: Val, has: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        (has, reverse(acc))
    } else if al_truthy(&(xar_ty_nil_member_p(head(xs)))) {
        xar_or_split_nil_loop(tail(xs), true, acc)
    } else {
        xar_or_split_nil_loop(tail(xs), has, cons(head(xs), acc))
    }
}

/// Recognize the nullable wrapper `(? T)` so a canonicalized union never nests two of them.
pub fn xar_ty_opt_p(ty: Val) -> Val {
    (
        pairp(ty) &&
        (
            symbolp(head(ty)) &&
            ((!head(ty).is_none()) && ((head(ty).to_string() == "?") && pairp(tail(ty))))
        )
    )
}

/// Canonicalize a closed union that lists `nil` among its members into the nullable wrapper `(? T)`,
/// so every target emits its own idiomatic nullable spelling instead of falling back to the dynamic
/// `Any`/`unknown`/`AlienVal`/`any` type that a literal `nil` alternative would otherwise force.
pub fn xar_canon_or_nil_ty(ty: Val) -> Val {
    if (!(pairp(ty) && symbolp(head(ty)) && (!head(ty).is_none()) && al_truthy(&(xar_proper_list_p(ty))))) {
        ty
    } else {
        let hn = string_downcase(head(ty).to_string());
        if (hn == "or") {
            let (has_nil, mems) = xar_or_split_nil_loop(xar_flatten_or_args(tail(ty)), None, None);
            if (!al_truthy(&(has_nil))) {
                ty
            } else {
                let base = (if mems.is_none() { None } else { (if tail(mems).is_none() { head(mems) } else { cons(sym("or"), mems) }) });
                if base.is_none() {
                    None
                } else {
                    vec![sym("?"), xar_canon_or_nil_ty(base)]
                }
            }
        } else if ((hn == "?") && pairp(tail(ty))) {
            let inner = xar_canon_or_nil_ty(head(tail(ty)));
            if al_truthy(&(xar_ty_opt_p(inner))) {
                inner
            } else if al_eq(inner, head(tail(ty))) {
                ty
            } else {
                vec![sym("?"), inner]
            }
        } else {
            ty
        }
    }
}

/// Resolve a bare, non-generic type-alias name to the type expression it was declared with, honoring
/// module-qualified names, the enclosing module, and unqualified imports; nil when it names no alias.
pub fn xar_type_alias_target(ty: Val, env: Val, stbl: Val) -> Val {
    if (stbl.is_none() || ty.is_none() || (!symbolp(ty))) {
        None
    } else {
        let raw = ty.to_string();
        let n = raw.len();
        let sl = xar_last_slash_loop(raw, 0, n, -1);
        if ((sl > 0) && (al_wrap((sl + 1)) < n)) {
            let pfx = string_downcase((&raw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let meml = string_downcase((&raw[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let al = (if env.is_none() { None } else { xar_env_aliases(env) });
            let tm = (if al.is_none() { pfx } else { al_map_get_or(al, pfx, pfx) });
            stbl.get(concat("__type_target_", tm, "/", meml))
        } else {
            let low = string_downcase(raw);
            let cm = (if env.is_none() { None } else { xar_env_curmod(env) });
            let hit_cm = (if cm.is_none() { None } else { stbl.get(concat("__type_target_", cm, "/", low)) });
            if (!hit_cm.is_none()) {
                hit_cm
            } else {
                let uq = (if env.is_none() { None } else { xar_env_unqual(env) });
                let tm = (if uq.is_none() { None } else { uq.get(low) });
                let hit_uq = (if tm.is_none() { None } else { stbl.get(concat("__type_target_", tm, "/", low)) });
                if (!hit_uq.is_none()) {
                    hit_uq
                } else {
                    stbl.get(concat("__type_target_", low))
                }
            }
        }
    }
}

/// Follow a chain of bare type aliases to the underlying type expression, bounded so a cyclic
/// declaration can never spin, and returning the original expression when nothing resolves.
pub fn xar_expand_ty_alias(ty: Val, env: Val, stbl: Val, depth: Val) -> Val {
    if (depth <= 0) {
        ty
    } else {
        let tgt = xar_type_alias_target(ty, env, stbl);
        if tgt.is_none() {
            ty
        } else {
            xar_expand_ty_alias(tgt, env, stbl, al_wrap((depth - 1)))
        }
    }
}

/// Drop duplicate rendered union alternatives, preserving first-occurrence order, so targets that
/// collapse several Alien types onto one spelling (`sym` and `str` both become `str` in Python) do
/// not print that spelling twice.
pub fn xar_dedup_strs_loop(xs: Val, seen: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if seen.contains_key(head(xs)) {
        xar_dedup_strs_loop(tail(xs), seen, acc)
    } else {
        xar_dedup_strs_loop(tail(xs), map_put(seen, head(xs), true), cons(head(xs), acc))
    }
}

/// Deduplicate a list of rendered type strings in declaration order.
pub fn xar_dedup_strs(xs: Val) -> Val {
    xar_dedup_strs_loop(xs, HashMap::new(), None)
}

/// Skip ASCII spaces and tabs forward from `i` inside `s[0..end)` for O(N) block-comment stripping.
// local
fn xar_strip_ws_fwd(s: String, i: i64, end: i64) -> i64 {
    if ((i < end) &&
        al_truthy(&({
            let c = al_at(s, i);
            ((c == 32) || ((c == 9) || ((c == 10) || (c == 13))))
        }))) {
        xar_strip_ws_fwd(s, al_wrap((i + 1)), end)
    } else {
        i
    }
}

/// Skip ASCII spaces and tabs backward from `end` inside `s[lo..end)` for O(N) block-comment stripping.
// local
fn xar_strip_ws_bwd(s: String, lo: i64, end: i64) -> i64 {
    if ((end > lo) &&
        al_truthy(&({
            let c = al_at(s, al_wrap((end - 1)));
            ((c == 32) || ((c == 9) || ((c == 10) || (c == 13))))
        }))) {
        xar_strip_ws_bwd(s, lo, al_wrap((end - 1)))
    } else {
        end
    }
}

/// Single-pass O(N) scanner stripping every closed `/* ... */` span while matching iterative prefix trimming.
// local
fn xar_strip_blk_cmts_loop(s: String, pos: i64, n: i64, have_text: bool, acc: Val) -> String {
    let i = string_find(s, "/*", pos);
    if (i < 0) {
        if (acc.is_none() && (pos == 0)) {
            s
        } else {
            bytes_concat(
                reverse(
                    if (pos < n) {
                        cons((&s[pos..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
                    } else {
                        acc
                    }
                )
            )
        }
    } else {
        let e = string_find(s, "*/", al_wrap((i + 2)));
        if (e < 0) {
            if (acc.is_none() && (pos == 0)) {
                s
            } else {
                bytes_concat(
                    reverse(
                        if (pos < n) {
                            cons((&s[pos..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
                        } else {
                            acc
                        }
                    )
                )
            }
        } else {
            let lo = (if al_truthy(&(have_text)) { pos } else { xar_strip_ws_fwd(s, pos, i) });
            let hi = xar_strip_ws_bwd(s, lo, i);
            let acc1 = if (lo < hi) {
                cons((&s[lo..hi] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            };
            xar_strip_blk_cmts_loop(s, al_wrap((e + 2)), n, (if al_truthy(&(have_text)) { have_text } else { (lo < hi) }), acc1)
        }
    }
}

/// Remove `/* ... */` spans from a rendered type string so a nested union comment never lands inside
/// an enclosing union comment (block comments nest in neither Go nor C++).
pub fn xar_strip_blk_cmts(s: Val) -> Val {
    xar_strip_blk_cmts_loop(s, 0, s.len(), None, None)
}

/// Strip embedded block comments from every rendered union alternative in order.
pub fn xar_strip_blk_cmts_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xar_strip_blk_cmts_list(tail(xs), cons(xar_strip_blk_cmts(head(xs)), acc))
    }
}

/// Render a list of Alien type expressions into target-language type strings in order.
pub fn xar_render_type_list_in(tys: Val, lang: Val, kw: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(tys)) {
        reverse(acc)
    } else {
        xar_render_type_list_in(tail(tys), lang, kw, env, stbl, cons(xar_render_type_in(head(tys), lang, kw, env, stbl), acc))
    }
}

/// Render a list of Alien type expressions without a lexical/module scope environment.
pub fn xar_render_type_list(tys: Val, lang: Val, kw: Val, stbl: Val, acc: Val) -> Val {
    xar_render_type_list_in(tys, lang, kw, None, stbl, acc)
}

/// Synthesize positional TypeScript function-type parameter lists (`a0: T0, a1: T1`).
pub fn xar_ts_fn_args_loop(tys: Val, idx: Val, acc: Val) -> Val {
    if tys.is_none() {
        string_join(reverse(acc), ", ")
    } else {
        xar_ts_fn_args_loop(tail(tys), al_wrap((idx + 1)), cons(concat("a", idx.to_string(), ": ", head(tys)), acc))
    }
}

/// Render atomic types, resolving type parameters before primitive and scoped names.
// local
fn xar_render_type_symbol(ty: Val, lang: String, kw: Val, env: Val, stbl: Val) -> String {
    let is_js = xar_str_eq2(lang, "js", "ts");
    let (isb, nm0) = xar_strip_bang(string_downcase(ty.to_string()));
    let nm = nm0;
    let raw_sym = if al_truthy(&(isb)) {
        (&ty.to_string()[1..ty.to_string().len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        ty.to_string()
    };
    let eff_tp = xar_eff_tpset(None, stbl);
    if ((!eff_tp.is_none()) && eff_tp.contains_key(nm)) {
        let hit = eff_tp.get(nm);
        if stringp(hit) {
            hit
        } else {
            xar_pascal_ident(nm, kw)
        }
    } else if al_truthy(&(xar_str_eq2(nm, "i64", "fixnum"))) {
        xar_lang_case(lang, "int", "bigint", "i64")
    } else if (nm == "int") {
        xar_lang_case(lang, "int", "bigint", xar_t11_int_name(stbl, "rust"))
    } else if al_truthy(&(xar_str_eq2(nm, "num", "number"))) {
        xar_lang_case(lang, "int | float", "(bigint | number)", xar_t11_num_name(stbl))
    } else if al_truthy(&(xar_str_eq2(nm, "f64", "float"))) {
        xar_lang_case(lang, "float", "number", "f64")
    } else if al_truthy(&(xar_str_eq2(nm, "bool", "boolean"))) {
        if al_truthy(&(is_js)) {
            "boolean"
        } else {
            "bool"
        }
    } else if al_truthy(&(xar_str_eq2(nm, "str", "string"))) {
        xar_lang_case(lang, "str", "string", "String")
    } else if al_truthy(&(xar_str_eq2(nm, "sym", "symbol"))) {
        xar_lang_case(lang, "str", "string", "Symbol")
    } else if (nm == "slice") {
        xar_lang_case(lang, "str", "string", "&str")
    } else if (nm == "f64-vec") {
        xar_lang_case(lang, "list[float]", "Float64Array", "Vec<f64>")
    } else if (nm == "i64-vec") {
        xar_lang_case(lang, "list[int]", "bigint[]", "Vec<i64>")
    } else if (nm == "f32-vec") {
        xar_lang_case(lang, "list[float]", "Float32Array", "Vec<f32>")
    } else if (nm == "i32-vec") {
        xar_lang_case(lang, "list[int]", "Int32Array", "Vec<i32>")
    } else if (nm == "u8-vec") {
        xar_lang_case(lang, "list[int]", "Uint8Array", "Vec<u8>")
    } else if (nm == "pid") {
        "Pid"
    } else if ((nm == "any") || (nm == "val") || (nm == "t")) {
        xar_lang_case(lang, "Any", "unknown", "Val")
    } else if ((nm == "list") || (nm == "vec") || (nm == "vector") || (nm == "pvec")) {
        xar_lang_case(lang, "list[Any]", "readonly unknown[]", "Vec<Val>")
    } else if (nm == "map") {
        xar_lang_case(lang, "dict[Any, Any]", "ReadonlyMap<unknown, unknown>", "HashMap<Val, Val>")
    } else if (nm == "pair") {
        xar_lang_case(lang, "tuple[Any, Any]", "[unknown, unknown]", "(Val, Val)")
    } else if (nm == "future") {
        xar_lang_case(lang, "Future[Any]", "Promise<any>", "Future<Value>")
    } else if (nm == "tuple") {
        xar_lang_case(lang, "tuple[Any, ...]", "readonly unknown[]", "Vec<Val>")
    } else if env.is_none() {
        xar_lookup_pascal(raw_sym, stbl, kw)
    } else {
        xar_lookup_pascal_in(raw_sym, env, stbl, kw, lang)
    }
}

/// Render a normalized type application with effect arguments erased.
// local
fn xar_render_type_application(ty: Val, lang: String, kw: Val, env: Val, stbl: Val) -> String {
    let (_isb, hn) = xar_strip_bang(string_downcase(head(ty).to_string()));
    let args = xar_strip_eff_type_args(tail(ty), hn, stbl, xar_env_to_mod_ctx(env));
    let stbl_sub = xar_stbl_rust_dyn(stbl, lang);
    if (hn == "?") {
        let inner = if pairp(args) {
            xar_render_type_in(head(args), lang, kw, env, stbl_sub)
        } else {
            xar_render_type_in(sym("any"), lang, kw, env, stbl_sub)
        };
        if (lang == "py") {
            concat(inner, " | None")
        } else if (lang == "js") {
            concat("(", inner, " | null)")
        } else if (lang == "ts") {
            if (al_truthy(&(xar_str_contains_p(inner, "=>"))) && (!al_truthy(&(xar_paren_wrapped_p(inner))))) {
                concat("(", inner, ") | null")
            } else {
                concat(inner, " | null")
            }
        } else {
            concat("Option<", inner, ">")
        }
    } else if (hn == "tuple") {
        let ts = xar_render_type_list_in(args, lang, kw, env, stbl_sub, None);
        xar_lang_case(
            lang,
            (if ts.is_none() { "tuple[()]" } else { concat("tuple[", string_join(ts, ", "), "]") }),
            concat("[", string_join(ts, ", "), "]"),
            (if ts.is_none() { "()" } else { (if tail(ts).is_none() { concat("(", head(ts), ",)") } else { concat("(", string_join(ts, ", "), ")") }) })
        )
    } else if (hn == "future") {
        let elem = if pairp(args) {
            xar_render_type_in(head(args), lang, kw, env, stbl_sub)
        } else {
            xar_lang_case(lang, "Any", "any", "Value")
        };
        xar_lang_case(
            lang,
            concat("Future[", elem, "]"),
            concat("Promise<", elem, ">"),
            concat("Future<", elem, ">")
        )
    } else if ((hn == "list") || (hn == "vec") || (hn == "pvec")) {
        let elem = if pairp(args) {
            xar_render_type_in(head(args), lang, kw, env, stbl_sub)
        } else {
            xar_render_type_in(sym("any"), lang, kw, env, stbl_sub)
        };
        let vlen = (if (hn == "list") { -1 } else { xar_vec_tail_len(args) });
        let slen = xar_t12_len_ident(
            if (hn == "list") {
                ""
            } else {
                xar_t12_vec_tail_len_sym(args, stbl, xar_eff_tpset(None, stbl))
            },
            kw
        );
        let ts_arr = if ((al_truthy(&(xar_str_contains_p(elem, "=>"))) ||
                    al_truthy(&(xar_str_contains_p(elem, " | "))) ||
                    al_truthy(&(xar_str_contains_p(elem, "/*"))) ||
                    ((elem.len() >= 9) &&
                        ((&elem[0..9] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "readonly "))) &&
                (!al_truthy(&(xar_paren_wrapped_p(elem))))) {
            concat("readonly (", elem, ")[]")
        } else {
            concat("readonly ", elem, "[]")
        };
        if (slen.len() > 0) {
            xar_t12_sym_len_str("", elem, ts_arr, slen, lang, None)
        } else if (vlen < 0) {
            xar_lang_case(lang, concat("list[", elem, "]"), ts_arr, concat("Vec<", elem, ">"))
        } else if (lang == "py") {
            concat("Annotated[list[", elem, "], ", vlen.to_string(), "]")
        } else if (lang == "js") {
            concat("Array<", elem, ">")
        } else if (lang == "ts") {
            concat(ts_arr, xar_len_cmt(vlen))
        } else {
            concat("[", elem, "; ", vlen.to_string(), "]")
        }
    } else if al_truthy(&(xar_prim_vec_head_p(hn))) {
        let vlen = xar_prim_vec_len(args);
        let slen = xar_t12_len_ident(xar_t12_prim_vec_len_sym(args, stbl, xar_eff_tpset(None, stbl)), kw);
        let base = xar_render_type_in(head(ty), lang, kw, env, stbl);
        if (slen.len() > 0) {
            xar_t12_sym_len_str(base, "", "", slen, lang, true)
        } else if (vlen < 0) {
            base
        } else if (lang == "py") {
            concat("Annotated[", base, ", ", vlen.to_string(), "]")
        } else if (lang == "js") {
            base
        } else if (lang == "ts") {
            concat(base, xar_len_cmt(vlen))
        } else {
            concat("[", xar_prim_vec_elem(hn, lang), "; ", vlen.to_string(), "]")
        }
    } else if (hn == "map") {
        let kt = if pairp(args) {
            xar_render_type_in(head(args), lang, kw, env, stbl_sub)
        } else {
            xar_render_type_in(sym("any"), lang, kw, env, stbl_sub)
        };
        let vt = if (pairp(args) && pairp(tail(args))) {
            xar_render_type_in(head(tail(args)), lang, kw, env, stbl_sub)
        } else {
            xar_render_type_in(sym("any"), lang, kw, env, stbl_sub)
        };
        xar_lang_case(
            lang,
            concat("dict[", kt, ", ", vt, "]"),
            concat("ReadonlyMap<", kt, ", ", vt, ">"),
            concat("HashMap<", kt, ", ", vt, ">")
        )
    } else if (hn == "pair") {
        let at = if pairp(args) {
            xar_render_type_in(head(args), lang, kw, env, stbl_sub)
        } else {
            xar_render_type_in(sym("any"), lang, kw, env, stbl_sub)
        };
        let bt = if (pairp(args) && pairp(tail(args))) {
            xar_render_type_in(head(tail(args)), lang, kw, env, stbl_sub)
        } else {
            xar_render_type_in(sym("any"), lang, kw, env, stbl_sub)
        };
        xar_lang_case(
            lang,
            concat("tuple[", at, ", ", bt, "]"),
            concat("[", at, ", ", bt, "]"),
            concat("(", at, ", ", bt, ")")
        )
    } else if (hn == "values") {
        let ts = xar_render_type_list_in(args, lang, kw, env, stbl_sub, None);
        xar_lang_case(
            lang,
            (if ts.is_none() { "tuple[()]" } else { (if tail(ts).is_none() { head(ts) } else { concat("tuple[", string_join(ts, ", "), "]") }) }),
            if (pairp(ts) && tail(ts).is_none()) {
                head(ts)
            } else {
                concat("[", string_join(ts, ", "), "]")
            },
            (if ts.is_none() { "()" } else { (if tail(ts).is_none() { head(ts) } else { concat("(", string_join(ts, ", "), ")") }) })
        )
    } else if al_truthy(&(xar_str_eq2(hn, "fn", "function"))) {
        let ps = if (pairp(args) && al_truthy(&(xar_proper_list_p(head(args))))) {
            xar_render_type_list_in(head(args), lang, kw, env, stbl_sub, None)
        } else {
            None
        };
        let rt = if (pairp(args) && pairp(tail(args))) {
            xar_render_type_in(head(tail(args)), lang, kw, env, stbl_sub)
        } else {
            xar_render_type_in(sym("any"), lang, kw, env, stbl_sub)
        };
        let rs_dyn = ((lang == "rust") && ((!stbl.is_none()) && stbl.contains_key("__rust_dyn_fn")));
        xar_lang_case(
            lang,
            concat("Callable[[", string_join(ps, ", "), "], ", rt, "]"),
            concat("((", xar_ts_fn_args_loop(ps, 0, None), ") => ", rt, ")"),
            if al_truthy(&(rs_dyn)) {
                concat("Box<dyn Fn(", string_join(ps, ", "), ") -> ", rt, ">")
            } else {
                concat("impl Fn(", string_join(ps, ", "), ") -> ", rt)
            }
        )
    } else if (hn == "struct") {
        if (pairp(args) && tail(args).is_none()) {
            xar_render_type_in(head(args), lang, kw, env, stbl)
        } else {
            xar_render_type_in(sym("any"), lang, kw, env, stbl)
        }
    } else if (hn == "or") {
        xar_t12_or_str(args, lang, kw, env, stbl_sub)
    } else if (hn == "pid") {
        if pairp(args) {
            let m = xar_render_type_in(head(args), lang, kw, env, stbl_sub);
            if (lang == "py") {
                concat("Pid[", m, "]")
            } else {
                concat("Pid<", m, ">")
            }
        } else {
            "Pid"
        }
    } else {
        let cname = if env.is_none() {
            xar_lookup_pascal(head(ty).to_string(), stbl, kw)
        } else {
            xar_lookup_pascal_in(head(ty).to_string(), env, stbl, kw, lang)
        };
        let ts = xar_render_type_list_in(args, lang, kw, env, stbl_sub, None);
        if ts.is_none() {
            cname
        } else if (lang == "py") {
            concat(cname, "[", string_join(ts, ", "), "]")
        } else {
            concat(cname, "<", string_join(ts, ", "), ">")
        }
    }
}

/// Normalize Alien type syntax and select the shared target's atomic or applied type renderer.
pub fn xar_render_type_in(ty0: Val, lang: Val, kw: Val, env: Val, stbl: Val) -> Val {
    let ty = xar_canon_or_nil_ty(ty0);
    if al_truthy(&(xar_t15_record_p(ty))) {
        xar_t15_render_record(ty, lang, kw, env, stbl, None)
    } else if al_truthy(&(xar_t18b_dyn_type_p(ty))) {
        xar_t18b_render_dyn_type(ty, lang, kw, env, stbl, None)
    } else if al_truthy(&(xar_t15_projection_trait(ty, stbl))) {
        xar_t15_render_projection(ty, lang, kw, env, stbl)
    } else if al_truthy(&(xar_t12_sym_lit_p(ty))) {
        xar_t12_sym_union_str(vec![xar_t12_sym_lit_name(ty)], lang)
    } else if al_truthy(&(xar_t12_refine_p(ty, stbl, xar_env_to_mod_ctx(env)))) {
        xar_t12_refine_decorate(
            xar_render_type_in(xar_t12_refine_base(ty), lang, kw, env, stbl),
            xar_t12_refine_note(ty),
            lang
        )
    } else if symbolp(ty) {
        xar_render_type_symbol(ty, lang, kw, env, stbl)
    } else if (pairp(ty) && symbolp(head(ty))) {
        xar_render_type_application(ty, lang, kw, env, stbl)
    } else {
        xar_render_type_in(sym("any"), lang, kw, env, stbl)
    }
}

/// Translate an Alien type expression into target syntax without an active module scope.
pub fn xar_render_type(ty: Val, lang: Val, kw: Val, stbl: Val) -> Val {
    xar_render_type_in(ty, lang, kw, None, stbl)
}

/// Insert a list of generic type-parameter names into a lookup set.
pub fn xar_tparam_strs_to_set(tps: XarStrlist, m: XarStrset) -> XarStrset {
    if tps.is_none() {
        m
    } else {
        xar_tparam_strs_to_set(tail(tps), map_put(m, head(tps), true))
    }
}

/// Check whether a compound type application carries a module-qualified constructor or an effect-shaped argument
/// (e.g. `(ExtRouter !e)`, `(ExtRouter !io)`, `(ExtRouter ())`, `(m/ExtBox i64)`) so single-field structs using
/// imported/external parameterized types are never split into two untyped fields.
pub fn xar_ext_type_app_p(ty: Val, evset: Val) -> bool {
    if pairp(ty) {
        if symbolp(head(ty)) {
            if (!head(ty).is_none()) {
                if (!(al_eq(head(ty), true))) {
                    if al_truthy(&(xar_proper_list_p(ty))) {
                        if pairp(tail(ty)) {
                            {
                                let hs = head(ty).to_string();
                                if (string_find(hs, "/", 0) >= 0) {
                                    true
                                } else {
                                    xar_any_eff_arg_for_evset_p(tail(ty), evset)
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
        } else {
            None
        }
    } else {
        None
    }
}

/// True when any argument of a type application is a concrete capability, `()`, capability list, or active `!e`.
pub fn xar_any_eff_arg_for_evset_p(args: Val, evset: Val) -> bool {
    if (!pairp(args)) {
        None
    } else if al_truthy(&({
        let a = head(args);
        if a.is_none() {
            true
        } else {
            al_or(
                xar_cap_type_arg_p(a),
                || al_or(
                    xar_evset_eff_arg_p(a, "", evset),
                    || if pairp(a) {
                        (if al_truthy(&(xar_proper_list_p(a))) { xar_all_p(a, xar_eff_sym_valid_p) } else { None })
                    } else {
                        None
                    }
                )
            )
        }
    })) {
        true
    } else {
        xar_any_eff_arg_for_evset_p(tail(args), evset)
    }
}

/// Stats vec: (vec defuns structs eff-fns sys-exec jit spawn pmap stbl io)
/// Normalize both `(struct S f1 f2)` and `(struct S (f1 f2))` field syntax, distinguishing a single
/// typed field `(x i64)` (including imported effect-parameterized types) from a field list.
pub fn xar_struct_fields_ctx(form: Val, stbl: Val, tpset: Val, mod_ctx: Val) -> Val {
    let r2 = tail(tail(form));
    if r2.is_none() {
        None
    } else if pairp(tail(r2)) {
        r2
    } else {
        let f0 = head(r2);
        if f0.is_none() {
            None
        } else if symbolp(f0) {
            r2
        } else if pairp(f0) {
            if (symbolp(head(f0)) &&
                pairp(tail(f0)) &&
                tail(tail(f0)).is_none() &&
                (al_truthy(&(xar_is_type_expr_ctx_p(head(tail(f0)), stbl, tpset, mod_ctx))) ||
                    al_truthy(&(xar_ext_type_app_p(head(tail(f0)), xar_cur_evset(stbl)))))) {
                r2
            } else {
                f0
            }
        } else {
            r2
        }
    }
}

/// Extract normalized struct field specs using a local type-parameter set and no module context.
pub fn xar_struct_fields_with(form: Val, stbl: Val, tpset: Val) -> Val {
    xar_struct_fields_ctx(form, stbl, tpset, None)
}

/// Extract normalized struct field specs by deriving the type- and effect-parameter sets from the struct header.
pub fn xar_struct_fields(form: Val, stbl: Val) -> Val {
    let (_sym, _raw, tps) = xar_split_type_hdr(head(tail(form)));
    let tpset = xar_tparam_strs_to_set(xar_value_tparams(tps), HashMap::new());
    let stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tps);
    xar_struct_fields_with(form, stbl_tp, tpset)
}

/// Strip optional type annotations from struct/variant field specs, returning bare field name symbols.
pub fn xar_field_names_loop(fields: Val, acc: Val) -> Val {
    if (!pairp(fields)) {
        reverse(acc)
    } else {
        let (fnm, _has, _ty) = xar_split_typed_item(head(fields));
        xar_field_names_loop(tail(fields), cons(fnm, acc))
    }
}

/// Extract raw field type expressions (`nil` for untyped or type-parameterized fields) from struct/variant specs.
pub fn xar_field_tys_loop(fields: Val, tpset: Val, acc: Val) -> Val {
    if (!pairp(fields)) {
        reverse(acc)
    } else {
        let (_fnm, has_ty, ty) = xar_split_typed_item(head(fields));
        let keep = if al_truthy(&(has_ty)) {
            if (!symbolp(ty)) {
                true
            } else {
                if tpset.is_none() {
                    true
                } else {
                    {
                        let (_isb, nm) = xar_strip_bang(string_downcase(ty.to_string()));
                        (!tpset.contains_key(nm))
                    }
                }
            }
        } else {
            None
        };
        xar_field_tys_loop(tail(fields), tpset, cons((if al_truthy(&(keep)) { ty } else { None }), acc))
    }
}

/// Peel leading `(requires ...)`, `(ensures ...)`, and `(decreases ...)` contract clauses off a
/// function body.
pub fn xar_split_contracts_loop(forms: Val, reqs_rev: Val, ens_rev: Val, decs_rev: Val) -> Val {
    if (pairp(forms) &&
        pairp(tail(forms)) &&
        pairp(head(forms)) &&
        al_truthy(&(xar_proper_list_p(head(forms)))) &&
        symbolp(head(head(forms)))) {
        let hn = string_downcase(head(head(forms)).to_string());
        if (hn == "requires") {
            xar_split_contracts_loop(tail(forms), xar_rev_append(tail(head(forms)), reqs_rev), ens_rev, decs_rev)
        } else if (hn == "ensures") {
            xar_split_contracts_loop(tail(forms), reqs_rev, xar_rev_append(tail(head(forms)), ens_rev), decs_rev)
        } else if (hn == "decreases") {
            xar_split_contracts_loop(tail(forms), reqs_rev, ens_rev, xar_rev_append(tail(head(forms)), decs_rev))
        } else {
            (reverse(reqs_rev), reverse(ens_rev), reverse(decs_rev), forms)
        }
    } else {
        (reverse(reqs_rev), reverse(ens_rev), reverse(decs_rev), (if forms.is_none() { vec![None] } else { forms }))
    }
}

/// Recognize the twelve static capability/effect names (`io`, `fs-ro`, `fs-rw`, `fs`, `net`, `exec`,
/// `actors`, `jit`, `try`, `dyn`, `ffi`, `pure`).
pub fn xar_cap_name_valid_p(low: Val) -> Val {
    (
        (low == "io") ||
        (
            (low == "fs-ro") ||
            (
                (low == "fs-rw") ||
                (
                    (low == "fs") ||
                    (
                        (low == "net") ||
                        (
                            (low == "exec") ||
                            (
                                (low == "actors") ||
                                ((low == "jit") || ((low == "try") || ((low == "dyn") || ((low == "ffi") || (low == "pure")))))
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Validate a single static `!cap` capability annotation symbol.
pub fn xar_cap_sym_valid_p(x: Val) -> Val {
    if symbolp(x) {
        {
            let s = x.to_string();
            if (s.len() > 1) {
                if (al_at(s, 0) == 33) {
                    xar_cap_name_valid_p(string_downcase((&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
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

/// Validate a single `!`-prefixed capability or declared effect-variable symbol in a `def` header.
pub fn xar_cap_sym_valid_ev_p(x: Val, evset: Val) -> Val {
    al_or(
        xar_cap_sym_valid_p(x),
        || ((!evset.is_none()) && (symbolp(x) && evset.contains_key(string_downcase(x.to_string()))))
    )
}

/// Validate that every element of a capability list `(!io !fs ...)` is a valid static capability symbol.
pub fn xar_cap_list_valid_p(xs: Val) -> bool {
    (if al_truthy(&(xar_proper_list_p(xs))) { xar_all_p(xs, xar_cap_sym_valid_p) } else { None })
}

/// Validate that every element of a capability/effect list is a static capability or declared effect variable.
pub fn xar_cap_list_valid_ev_p(xs: Val, evset: Val) -> bool {
    if al_truthy(&(xar_proper_list_p(xs))) {
        xar_all_p(
            xs,
            (|x| {
                xar_cap_sym_valid_ev_p(x, evset)
            })
        )
    } else {
        None
    }
}

/// Check whether a form is a valid static capability spec (`!cap` or non-empty proper list `(!cap ...)`).
pub fn xar_cap_spec_valid_p(c0: Val) -> Val {
    al_or(
        xar_cap_sym_valid_p(c0),
        || if pairp(c0) {
            (if al_truthy(&(xar_proper_list_p(c0))) { xar_cap_list_valid_p(c0) } else { None })
        } else {
            None
        }
    )
}

/// Check whether a form is a valid `def` capability/effect spec under the function's declared effect-variable set.
pub fn xar_cap_spec_valid_ev_p(c0: Val, evset: Val) -> Val {
    al_or(
        xar_cap_sym_valid_ev_p(c0, evset),
        || if pairp(c0) {
            (if al_truthy(&(xar_proper_list_p(c0))) { xar_cap_list_valid_ev_p(c0, evset) } else { None })
        } else {
            None
        }
    )
}

/// Validate a single `!`-prefixed effect/capability symbol in `(fn (A ...) R eff)` type position.
pub fn xar_eff_sym_valid_p(x: Val) -> Val {
    if symbolp(x) {
        {
            let s = x.to_string();
            ((s.len() > 1) && (al_at(s, 0) == 33))
        }
    } else {
        None
    }
}

/// Check whether a form is a valid 3rd-argument `(fn ...)` effect spec (`()`, `!pure`, `!cap`, `!e`, or `(!cap !e ...)`).
pub fn xar_eff_spec_valid_p(c0: Val) -> Val {
    if c0.is_none() {
        true
    } else {
        al_or(
            xar_eff_sym_valid_p(c0),
            || if pairp(c0) {
                (if al_truthy(&(xar_proper_list_p(c0))) { xar_all_p(c0, xar_eff_sym_valid_p) } else { None })
            } else {
                None
            }
        )
    }
}

/// Return true if a capability spec denotes pure-only (`!pure` or `(!pure ...)`).
pub fn xar_cap_spec_pure_p(c0: Val) -> Val {
    if symbolp(c0) {
        (string_downcase(c0.to_string()) == "!pure")
    } else if (pairp(c0) && al_truthy(&(xar_proper_list_p(c0)))) {
        xar_all_p(
            c0,
            (|x| {
                (symbolp(x) && (string_downcase(x.to_string()) == "!pure"))
            })
        )
    } else {
        None
    }
}

/// Peel an optional static capability or declared effect-variable spec from a function header when followed by a body.
pub fn xar_split_defun_cap_ev(rest: Val, evset: Val) -> Val {
    if (pairp(rest) && pairp(tail(rest))) {
        let c0 = head(rest);
        if al_truthy(&(xar_cap_spec_valid_ev_p(c0, evset))) {
            (true, c0, tail(rest))
        } else {
            (None, None, rest)
        }
    } else {
        (None, None, rest)
    }
}

/// Peel an optional static capability annotation (`!io` or `(!io !fs)`) from a function's header when
/// followed by a body.
pub fn xar_split_defun_cap(rest: Val) -> Val {
    xar_split_defun_cap_ev(rest, None)
}

/// Format a multi-capability spec list back into `(!a !b)` text for rendered doc comments.
pub fn xar_fmt_cap_spec_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        concat("(", string_join(reverse(acc), " "), ")")
    } else {
        xar_fmt_cap_spec_list(tail(xs), cons(head(xs).to_string(), acc))
    }
}

/// Render a single or list capability spec as readable Alien text for header comments.
pub fn xar_fmt_cap_spec(c0: Val) -> Val {
    if symbolp(c0) {
        c0.to_string()
    } else if pairp(c0) {
        xar_fmt_cap_spec_list(c0, None)
    } else {
        ""
    }
}

/// Split a refined return type `(T pred)` from a compound type expression while honoring local type parameters.
pub fn xar_split_ret_refinement_tp(rawret: Val, stbl: Val, tpset: Val, mod_ctx: Val) -> Val {
    if (pairp(rawret) &&
        al_truthy(&(xar_proper_list_p(rawret))) &&
        pairp(tail(rawret)) &&
        tail(tail(rawret)).is_none()) {
        let t0 = head(rawret);
        let p0 = head(tail(rawret));
        if al_eq(p0, sym("result")) {
            (t0, true, p0)
        } else if ((!pairp(p0)) || al_truthy(&(xar_is_type_expr_ctx_p(rawret, stbl, tpset, mod_ctx)))) {
            (rawret, None, None)
        } else {
            (t0, true, p0)
        }
    } else {
        (rawret, None, None)
    }
}

/// Split a refined return type `(T pred)` from a compound type expression (such as `(list i64)`) in
/// function signatures.
pub fn xar_split_ret_refinement_ctx(rawret: Val, stbl: Val, mod_ctx: Val) -> Val {
    xar_split_ret_refinement_tp(rawret, stbl, None, mod_ctx)
}

/// Top-level wrapper splitting a refined return type `(T pred)` without a module context.
pub fn xar_split_ret_refinement(rawret: Val, stbl: Val) -> Val {
    xar_split_ret_refinement_ctx(rawret, stbl, None)
}

/// Peel an optional `-> RetType` annotation off the start of a function's body forms.
pub fn xar_split_defun_body(rest: Val) -> Val {
    if (pairp(rest) &&
        symbolp(head(rest)) &&
        al_eq(head(rest), sym("->")) &&
        pairp(tail(rest)) &&
        pairp(tail(tail(rest)))) {
        (true, head(tail(rest)), tail(tail(rest)))
    } else {
        (None, None, (if rest.is_none() { vec![None] } else { rest }))
    }
}

/// Parse a function header's optional return type, capability/effect spec (honoring declared `evset`), contract clauses, and body.
pub fn xar_split_defun_parts_ev(rest: Val, evset: Val) -> Val {
    let (has_ret, ret_ty, after_ret) = xar_split_defun_body(rest);
    let (has_cap, cap_spec, rem) = xar_split_defun_cap_ev(after_ret, evset);
    let (reqs, ens, decs, body) = xar_split_contracts_loop(rem, None, None, None);
    (has_ret, ret_ty, has_cap, cap_spec, reqs, ens, decs, body)
}

/// Parse a function header's optional return type, static capability spec, contract clauses
/// (`requires`/`ensures`/`decreases`), and body.
pub fn xar_split_defun_parts_ex(rest: Val) -> Val {
    xar_split_defun_parts_ev(rest, None)
}

/// Parse a function's return type, contracts, and body while ignoring its capability annotation.
pub fn xar_split_defun_parts(rest: Val) -> Val {
    let (has_ret, ret_ty, _hc, _cs, reqs, ens, decs, body) = xar_split_defun_parts_ex(rest);
    (has_ret, ret_ty, reqs, ens, decs, body)
}

/// Push elements of a (possibly dotted) S-expression onto an explicit worklist stack for
/// tail-recursive traversal.
pub fn xar_push_list_rev(xs: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else if pairp(xs) {
        xar_push_list_rev(tail(xs), cons(head(xs), stk))
    } else {
        cons(xs, stk)
    }
}

/// Test whether a callee name is an mmap, Unix-socket, or streaming subprocess pipe I/O primitive
/// counted in the render summary banner.
pub fn xar_is_io_builtin_p(hn: Val) -> Val {
    (
        (hn == "mmap-file") ||
        (
            (hn == "unix-listen") ||
            (
                (hn == "unix-accept") ||
                (
                    (hn == "unix-connect") ||
                    (
                        (hn == "unix-read-line") ||
                        (
                            (hn == "unix-write") ||
                            (
                                (hn == "unix-close") ||
                                (
                                    (hn == "proc-spawn") ||
                                    ((hn == "proc-write") || ((hn == "proc-read-line") || (hn == "proc-wait")))
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Tail-recursive AST walk counting effectful primitives (`sys-exec`, JIT, `spawn`, `pmap`,
/// mmap/socket I/O) outside quotes.
pub fn xar_prescan_expr_loop(stk: Val, sx: Val, jt: Val, sp: Val, pm: Val, io: Val) -> Val {
    if stk.is_none() {
        (sx, jt, sp, pm, io)
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if (!pairp(e)) {
            xar_prescan_expr_loop(rem, sx, jt, sp, pm, io)
        } else {
            let hd = head(e);
            if (!symbolp(hd)) {
                xar_prescan_expr_loop(xar_push_list_rev(e, rem), sx, jt, sp, pm, io)
            } else {
                let hn = hd.to_string();
                if al_truthy(&(xar_str_eq2(hn, "quote", "__xa_vec_lit"))) {
                    xar_prescan_expr_loop(rem, sx, jt, sp, pm, io)
                } else {
                    let nsx = (if (hn == "sys-exec") { al_wrap((sx + 1)) } else { sx });
                    let njt = if ((hn == "xa-jit-call") ||
                            (hn == "xa-jit-sandbox") ||
                            (hn == "xa-jit-sandbox-stats") ||
                            (hn == "xa-jit-sandbox-isolated")) {
                        al_wrap((jt + 1))
                    } else {
                        jt
                    };
                    let nsp = (if (hn == "spawn") { al_wrap((sp + 1)) } else { sp });
                    let npm = (if (hn == "pmap") { al_wrap((pm + 1)) } else { pm });
                    let nio = (if al_truthy(&(xar_is_io_builtin_p(hn))) { al_wrap((io + 1)) } else { io });
                    xar_prescan_expr_loop(xar_push_list_rev(tail(e), rem), nsx, njt, nsp, npm, nio)
                }
            }
        }
    }
}

/// Check whether any field of a `data` variant sanitizes to a candidate JS/TS discriminant property
/// name.
pub fn xar_data_fields_have_name_p(fields: Val, target: Val, kw: Val) -> Val {
    if (!pairp(fields)) {
        None
    } else {
        let (fsym, _has, _ty) = xar_split_typed_item(head(fields));
        let fnm = xar_sanitize_ident(fsym.to_string(), "js", kw);
        if (fnm == target) {
            true
        } else {
            xar_data_fields_have_name_p(tail(fields), target, kw)
        }
    }
}

/// Check whether any variant of an ADT already uses a candidate discriminant property name.
pub fn xar_data_variants_have_field_p(variants: Val, target: Val, kw: Val) -> Val {
    if (!pairp(variants)) {
        None
    } else {
        let v = head(variants);
        if (pairp(v) && al_truthy(&(xar_data_fields_have_name_p(tail(v), target, kw)))) {
            true
        } else {
            xar_data_variants_have_field_p(tail(variants), target, kw)
        }
    }
}

/// Prepend `_` to the JS/TS ADT discriminant tag (`tag`, `_tag`, ...) until it avoids every variant
/// field name.
pub fn xar_data_pick_dtag_loop(variants: Val, cand: Val, kw: Val) -> Val {
    if al_truthy(&(xar_data_variants_have_field_p(variants, cand, kw))) {
        xar_data_pick_dtag_loop(variants, concat("_", cand), kw)
    } else {
        cand
    }
}

/// Choose a collision-free discriminant property name (`tag` by default) for a JS/TS tagged-union ADT.
pub fn xar_data_pick_dtag(variants: Val) -> Val {
    xar_data_pick_dtag_loop(variants, "tag", xar_kw_js())
}

/// Mark which variant fields recursively reference the enclosing ADT so Rust rendering wraps them in
/// `Box<T>`.
pub fn xar_data_self_flags(fields: Val, tlow: Val, acc: Val) -> Val {
    if (!pairp(fields)) {
        reverse(acc)
    } else {
        let (_fsym, has_ty, ty) = xar_split_typed_item(head(fields));
        let is_self = if al_truthy(&(has_ty)) {
            (
                (symbolp(ty) && (string_downcase(ty.to_string()) == tlow)) ||
                (pairp(ty) && (symbolp(head(ty)) && (string_downcase(head(ty).to_string()) == tlow)))
            )
        } else {
            None
        };
        xar_data_self_flags(tail(fields), tlow, cons(is_self, acc))
    }
}

/// Record the original spelling only for tokens that contribute to the casing map.
// local
fn xar_decl_case_put(src: String, start: i64, end: i64, cases: HashMap<Val, Val>) -> HashMap<Val, Val> {
    let tok = (&src[start..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
    map_put(cases, string_downcase(tok), tok)
}

/// Single-pass raw-source scanner capturing original declaration casing of `data`, `struct`, and
/// variant names before reader case-folding.
// local
fn xar_scan_decl_cases_loop(src: String, idx: i64, n: i64, depth: i64, kind: i64, inmod: bool, quoted: bool, cases: HashMap<Val, Val>) -> HashMap<Val, Val> {
    let p = xar_skip_ws(src, idx, n);
    if (p >= n) {
        cases
    } else {
        let cc = al_at(src, p);
        let d_top = (if al_truthy(&(inmod)) { 2 } else { 1 });
        let d_hdr = (if al_truthy(&(inmod)) { 3 } else { 2 });
        if (cc == 39) {
            xar_scan_decl_cases_loop(src, al_wrap((p + 1)), n, depth, kind, inmod, (if (depth == 0) { true } else { quoted }), cases)
        } else if (cc == 34) {
            let end = xar_cs_skip_str(src, al_wrap((p + 1)), n);
            let nkind = (if ((depth == d_top) && ((kind == 1) || (kind == 2) || (kind == 3))) { 0 } else { kind });
            xar_scan_decl_cases_loop(src, end, n, depth, nkind, inmod, None, cases)
        } else if ((cc == 35) && (al_wrap((p + 1)) < n) && (al_at(src, al_wrap((p + 1))) == 40)) {
            if (depth == 0) {
                xar_scan_decl_cases_loop(src, xar_fast_skip_sexpr(src, al_wrap((p + 2)), n, 1), n, 0, 0, None, None, cases)
            } else {
                let nkind = (if ((depth == d_top) && (kind == 4)) { 6 } else { (if ((depth == d_top) && ((kind == 1) || (kind == 2) || (kind == 3))) { 0 } else { kind }) });
                xar_scan_decl_cases_loop(src, al_wrap((p + 2)), n, al_wrap((depth + 1)), nkind, inmod, None, cases)
            }
        } else if (cc == 40) {
            if ((depth == 0) && al_truthy(&(quoted))) {
                xar_scan_decl_cases_loop(src, xar_fast_skip_sexpr(src, al_wrap((p + 1)), n, 1), n, 0, 0, None, None, cases)
            } else {
                let nkind = (if (depth == 0) { 1 } else { (if ((depth == 1) && (kind == 11)) { 1 } else { (if ((depth == d_top) && (kind == 2)) { 7 } else { (if ((depth == d_top) && (kind == 3)) { 8 } else { (if ((depth == d_top) && (kind == 4)) { 5 } else { (if ((depth == d_top) && ((kind == 1) || (kind == 2) || (kind == 3))) { 0 } else { (if ((depth == d_hdr) && (kind == 5)) { 6 } else { kind }) }) }) }) }) }) });
                xar_scan_decl_cases_loop(src, al_wrap((p + 1)), n, al_wrap((depth + 1)), nkind, inmod, None, cases)
            }
        } else if (cc == 41) {
            if (depth <= 0) {
                xar_scan_decl_cases_loop(src, al_wrap((p + 1)), n, 0, 0, None, None, cases)
            } else {
                let nd = al_wrap((depth - 1));
                let ninmod = (if (nd == 0) { None } else { inmod });
                let nd_top = (if al_truthy(&(ninmod)) { 2 } else { 1 });
                let nkind = (if (nd == 0) { 0 } else { (if (al_truthy(&(ninmod)) && (nd == 1)) { 11 } else { (if ((nd == nd_top) && ((kind == 5) || (kind == 6) || (kind == 7) || (kind == 9))) { 4 } else { kind }) }) });
                xar_scan_decl_cases_loop(src, al_wrap((p + 1)), n, nd, nkind, ninmod, None, cases)
            }
        } else {
            let end0 = xar_atom_end(src, p, n, p);
            let end = (if (end0 <= p) { al_wrap((p + 1)) } else { end0 });
            if ((depth == d_top) && (kind == 1)) {
                let low = string_downcase((&src[p..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                let nk = (if (low == "data") { 2 } else { (if ((low == "struct") ||
                    (low == "defstruct") ||
                    (low == "type") ||
                    (low == "newtype") ||
                    (low == "trait")) { 3 } else { (if ((depth == 1) && (low == "module")) { 10 } else { 0 }) }) });
                if (nk == 0) {
                    xar_scan_decl_cases_loop(src, xar_fast_skip_sexpr(src, end, n, 1), n, (if al_truthy(&(inmod)) { 1 } else { 0 }), (if al_truthy(&(inmod)) { 11 } else { 0 }), inmod, None, cases)
                } else {
                    xar_scan_decl_cases_loop(src, end, n, depth, nk, inmod, None, cases)
                }
            } else if ((depth == 1) && (kind == 10)) {
                xar_scan_decl_cases_loop(src, end, n, depth, 11, true, None, cases)
            } else if ((depth == d_top) && (kind == 2)) {
                xar_scan_decl_cases_loop(src, end, n, depth, 4, inmod, None, xar_decl_case_put(src, p, end, cases))
            } else if ((depth == d_top) && (kind == 3)) {
                xar_scan_decl_cases_loop(src, xar_fast_skip_sexpr(src, end, n, 1), n, (if al_truthy(&(inmod)) { 1 } else { 0 }), (if al_truthy(&(inmod)) { 11 } else { 0 }), inmod, None, xar_decl_case_put(src, p, end, cases))
            } else if ((depth == d_hdr) && (kind == 7)) {
                xar_scan_decl_cases_loop(src, end, n, depth, 9, inmod, None, xar_decl_case_put(src, p, end, cases))
            } else if ((depth == d_hdr) && (kind == 8)) {
                xar_scan_decl_cases_loop(src, xar_fast_skip_sexpr(src, end, n, 2), n, (if al_truthy(&(inmod)) { 1 } else { 0 }), (if al_truthy(&(inmod)) { 11 } else { 0 }), inmod, None, xar_decl_case_put(src, p, end, cases))
            } else if ((depth == d_top) && (kind == 4)) {
                xar_scan_decl_cases_loop(src, end, n, depth, 4, inmod, None, xar_decl_case_put(src, p, end, cases))
            } else if ((depth == d_hdr) && (kind == 5)) {
                xar_scan_decl_cases_loop(src, end, n, depth, 6, inmod, None, xar_decl_case_put(src, p, end, cases))
            } else {
                xar_scan_decl_cases_loop(src, end, n, depth, kind, inmod, None, cases)
            }
        }
    }
}

/// Build a lowercased-to-original-case map for type and variant declarations from raw Alien source
/// text.
pub fn xar_scan_decl_cases(src: Val) -> Val {
    if (src.is_none() || (!stringp(src))) {
        HashMap::new()
    } else {
        let n = src.len();
        xar_scan_decl_cases_loop(src, xar_skip_shebang(src, n), n, 0, 0, None, None, HashMap::new())
    }
}

/// Advance past leading `;` comment delimiters so extracted docblock text begins at the comment body.
pub fn xar_doc_strip_semi(s: Val, i: Val, end: Val) -> Val {
    if ((i < end) && (al_at(s, i) == 59)) {
        xar_doc_strip_semi(s, al_wrap((i + 1)), end)
    } else {
        i
    }
}

/// Trim trailing CR bytes from CRLF comment lines so scanned docblocks stay LF-normalized.
pub fn xar_doc_strip_cr(s: Val, i: Val, end: Val) -> Val {
    if ((end > i) && (al_at(s, al_wrap((end - 1))) == 13)) {
        xar_doc_strip_cr(s, i, al_wrap((end - 1)))
    } else {
        end
    }
}

/// Detect decorative divider lines (`===`, `---`, `***`, etc.) so section rules never attach as docblocks.
pub fn xar_doc_divider_loop(s: Val, i: Val, n: Val, cnt: Val) -> Val {
    if (i >= n) {
        (cnt >= 3)
    } else {
        let c = al_at(s, i);
        if ((c == 32) || (c == 9)) {
            xar_doc_divider_loop(s, al_wrap((i + 1)), n, cnt)
        } else if ((c == 61) || (c == 45) || (c == 95) || (c == 42) || (c == 126) || (c == 35)) {
            xar_doc_divider_loop(s, al_wrap((i + 1)), n, al_wrap((cnt + 1)))
        } else {
            None
        }
    }
}

/// Strip comment delimiters and one optional space from a comment line, resetting pending lines on divider banners.
pub fn xar_doc_add_comment_line(src: Val, i: Val, end: Val, pending: Val) -> Val {
    let e = xar_doc_strip_cr(src, i, end);
    let s0 = xar_doc_strip_semi(src, i, e);
    let s1 = (if ((s0 < e) && (al_at(src, s0) == 32)) { al_wrap((s0 + 1)) } else { s0 });
    let line = (&src[s1..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
    if al_truthy(&(xar_doc_divider_loop(line, 0, line.len(), 0))) {
        None
    } else {
        cons(line, pending)
    }
}

/// Tail-recursively check whether a slice contains only spaces, tabs, or CR bytes for docblock trimming.
pub fn xar_doc_blank_loop(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let c = al_at(s, i);
        if ((c == 32) || (c == 9) || (c == 13)) {
            xar_doc_blank_loop(s, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// Check whether a scanned docblock line is whitespace-only so outer blank lines can be stripped.
pub fn xar_doc_blank_line_p(s: Val) -> Val {
    xar_doc_blank_loop(s, 0, s.len())
}

/// Drop leading blank lines from an accumulated docblock line list before finalizing it.
pub fn xar_doc_trim_head(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&(xar_doc_blank_line_p(head(xs)))) {
        xar_doc_trim_head(tail(xs))
    } else {
        xs
    }
}

/// Trim outer blank lines and restore top-to-bottom order for a collected docblock, returning nil if empty.
pub fn xar_doc_finalize(pending: Val) -> Val {
    let t1 = xar_doc_trim_head(pending);
    if t1.is_none() {
        None
    } else {
        xar_doc_trim_head(reverse(t1))
    }
}

/// Finalize pending docblock lines and store them under a form's positional key when non-empty.
pub fn xar_doc_put(docmap: Val, key: Val, pending: Val) -> Val {
    let lines = xar_doc_finalize(pending);
    if lines.is_none() {
        docmap
    } else {
        map_put(docmap, key, lines)
    }
}

/// Advance past whitespace and comments at docblock-eligible depths, collecting contiguous comment lines and resetting on blank lines.
pub fn xar_doc_skip_ws(src: Val, i: Val, n: Val, at_bol: Val, pending: Val) -> Val {
    if (i >= n) {
        (n, pending)
    } else {
        let cc = al_at(src, i);
        if ((cc == 32) || (cc == 9) || (cc == 13) || (cc == 11) || (cc == 12)) {
            xar_doc_skip_ws(src, al_wrap((i + 1)), n, at_bol, pending)
        } else if (cc == 10) {
            xar_doc_skip_ws(src, al_wrap((i + 1)), n, true, (if al_truthy(&(at_bol)) { None } else { pending }))
        } else if (cc == 59) {
            let nl = bytes_find_byte(src, al_wrap((i + 1)), 10);
            let end = (if (nl < 0) { n } else { nl });
            let nxt = (if (nl < 0) { n } else { al_wrap((nl + 1)) });
            let npend = (if al_truthy(&(at_bol)) { xar_doc_add_comment_line(src, i, end, pending) } else { pending });
            xar_doc_skip_ws(src, nxt, n, true, npend)
        } else {
            (i, pending)
        }
    }
}

/// Walk raw Alien source tracking paren depth and top-level `(module ...)` state to index contiguous docblocks
/// under `t:<idx>` (top-level) and `m:<mod>:<subidx>` (module-level) positional keys.
pub fn xar_scan_docblocks_loop(src: Val, idx: Val, n: Val, depth: Val, mod_st: Val, top_idx: Val, sub_idx: Val, quoted: Val, at_bol: Val, pending: Val, docmap: Val) -> Val {
    let collect_p = ((!al_truthy(&(quoted))) && ((depth == 0) || ((depth == 1) && (mod_st == 3))));
    let (p, pend) = if al_truthy(&(collect_p)) {
    xar_doc_skip_ws(src, idx, n, at_bol, pending)
} else {
    (xar_skip_ws(src, idx, n), None)
};
    if (p >= n) {
        docmap
    } else {
        let cc = al_at(src, p);
        if ((cc == 39) || (cc == 96) || (cc == 44)) {
            let step = if ((cc == 44) && (al_wrap((p + 1)) < n) && (al_at(src, al_wrap((p + 1))) == 64)) {
                2
            } else {
                1
            };
            let nmod = (if ((depth == 1) && ((mod_st == 1) || (mod_st == 2))) { 0 } else { mod_st });
            let nq = (if ((depth == 0) || ((depth == 1) && (mod_st == 3))) { true } else { quoted });
            xar_scan_docblocks_loop(src, al_wrap((p + step)), n, depth, nmod, top_idx, sub_idx, nq, None, None, docmap)
        } else if (cc == 34) {
            let nxt = xar_cs_skip_str(src, al_wrap((p + 1)), n);
            let nmod = (if ((depth == 1) && ((mod_st == 1) || (mod_st == 2))) { 0 } else { mod_st });
            let ntop = (if (depth == 0) { al_wrap((top_idx + 1)) } else { top_idx });
            let nsub = (if ((depth == 1) && (mod_st == 3)) { al_wrap((sub_idx + 1)) } else { sub_idx });
            xar_scan_docblocks_loop(src, nxt, n, depth, nmod, ntop, nsub, None, None, None, docmap)
        } else if ((cc == 35) && (al_wrap((p + 1)) < n) && (al_at(src, al_wrap((p + 1))) == 40)) {
            if (depth == 0) {
                xar_scan_docblocks_loop(src, xar_fast_skip_sexpr(src, al_wrap((p + 2)), n, 1), n, 0, 0, al_wrap((top_idx + 1)), 0, None, None, None, docmap)
            } else if ((depth == 1) && (mod_st == 3)) {
                xar_scan_docblocks_loop(src, xar_fast_skip_sexpr(src, al_wrap((p + 2)), n, 1), n, 1, 3, top_idx, al_wrap((sub_idx + 1)), None, None, None, docmap)
            } else {
                let nmod = (if ((depth == 1) && ((mod_st == 1) || (mod_st == 2))) { 0 } else { mod_st });
                xar_scan_docblocks_loop(src, al_wrap((p + 2)), n, al_wrap((depth + 1)), nmod, top_idx, sub_idx, None, None, None, docmap)
            }
        } else if (cc == 40) {
            if (depth == 0) {
                if al_truthy(&(quoted)) {
                    xar_scan_docblocks_loop(src, xar_fast_skip_sexpr(src, al_wrap((p + 1)), n, 1), n, 0, 0, al_wrap((top_idx + 1)), 0, None, None, None, docmap)
                } else {
                    let dm2 = xar_doc_put(docmap, concat("t:", top_idx.to_string()), pend);
                    xar_scan_docblocks_loop(src, al_wrap((p + 1)), n, 1, 1, top_idx, 0, None, None, None, dm2)
                }
            } else if ((depth == 1) && (mod_st == 3)) {
                let dm2 = if al_truthy(&(quoted)) {
                    docmap
                } else {
                    xar_doc_put(docmap, concat("m:", top_idx.to_string(), ":", sub_idx.to_string()), pend)
                };
                xar_scan_docblocks_loop(src, xar_fast_skip_sexpr(src, al_wrap((p + 1)), n, 1), n, 1, 3, top_idx, al_wrap((sub_idx + 1)), None, None, None, dm2)
            } else {
                let nmod = (if ((depth == 1) && ((mod_st == 1) || (mod_st == 2))) { 0 } else { mod_st });
                xar_scan_docblocks_loop(src, al_wrap((p + 1)), n, al_wrap((depth + 1)), nmod, top_idx, sub_idx, None, None, None, docmap)
            }
        } else if (cc == 41) {
            if (depth <= 0) {
                xar_scan_docblocks_loop(src, al_wrap((p + 1)), n, 0, 0, top_idx, 0, None, None, None, docmap)
            } else if (depth == 1) {
                xar_scan_docblocks_loop(src, al_wrap((p + 1)), n, 0, 0, al_wrap((top_idx + 1)), 0, None, None, None, docmap)
            } else if ((depth == 2) && (mod_st == 3)) {
                xar_scan_docblocks_loop(src, al_wrap((p + 1)), n, 1, 3, top_idx, al_wrap((sub_idx + 1)), None, None, None, docmap)
            } else {
                xar_scan_docblocks_loop(src, al_wrap((p + 1)), n, al_wrap((depth - 1)), mod_st, top_idx, sub_idx, None, None, None, docmap)
            }
        } else {
            let end0 = xar_atom_end(src, p, n, p);
            let end = (if (end0 <= p) { al_wrap((p + 1)) } else { end0 });
            if (depth == 0) {
                xar_scan_docblocks_loop(src, end, n, 0, 0, al_wrap((top_idx + 1)), 0, None, None, None, docmap)
            } else if ((depth == 1) && (mod_st == 1)) {
                let tok = (&src[p..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let low = string_downcase(tok);
                if ((low == "module") || (tok == "|module|")) {
                    xar_scan_docblocks_loop(src, end, n, 1, 2, top_idx, 0, None, None, None, docmap)
                } else {
                    xar_scan_docblocks_loop(src, xar_fast_skip_sexpr(src, end, n, 1), n, 0, 0, al_wrap((top_idx + 1)), 0, None, None, None, docmap)
                }
            } else if ((depth == 1) && (mod_st == 2)) {
                xar_scan_docblocks_loop(src, end, n, 1, 3, top_idx, 0, None, None, None, docmap)
            } else if ((depth == 1) && (mod_st == 3)) {
                xar_scan_docblocks_loop(src, end, n, 1, 3, top_idx, al_wrap((sub_idx + 1)), None, None, None, docmap)
            } else {
                xar_scan_docblocks_loop(src, end, n, depth, mod_st, top_idx, sub_idx, None, None, None, docmap)
            }
        }
    }
}

/// Build a positional docblock map from raw Alien source text, returning an empty map for non-string or nil input.
pub fn xar_scan_docblocks(src: Val) -> Val {
    if (src.is_none() || (!stringp(src))) {
        HashMap::new()
    } else {
        let n = src.len();
        xar_scan_docblocks_loop(src, xar_skip_shebang(src, n), n, 0, 0, 0, 0, None, true, None, HashMap::new())
    }
}

/// Compute the base PascalCase identifier for a type or variant, honoring original source casing when
/// scanned.
pub fn xar_pascal_base_for(raw: Val, cases: Val) -> Val {
    let low = string_downcase(raw);
    let orig = {
        let c = (if cases.is_none() { None } else { cases.get(low) });
        if c.is_none() {
            raw
        } else {
            c
        }
    };
    xar_pascal_loop(orig, 0, orig.len(), true, None)
}

/// Record declared generic value type parameters (excluding `!e` effect vars) and their Python TypeVar names in the symbol table.
pub fn xar_add_tparams_map(tps: Val, stbl: Val) -> Val {
    let (vtps, _evs) = xar_partition_tparams(tps);
    if vtps.is_none() {
        stbl
    } else {
        let (tvars, _tpm) = xar_disambig_tparams(vtps, xar_kw_py(), None);
        let old = stbl.get("__all_tparams");
        let m0 = (if old.is_none() { HashMap::new() } else { old });
        let m1 = xar_tparam_strs_to_set(vtps, m0);
        let oldv = stbl.get("__all_tvar_names");
        let v0 = (if oldv.is_none() { HashMap::new() } else { oldv });
        let v1 = xar_tparam_strs_to_set(tvars, v0);
        map_put(map_put(map_put(stbl, "__all_tparams", m1), "__all_tvar_names", v1), "__has_generics", true)
    }
}

/// Register generated `<struct>-<field>` getters and `<struct>-with-<field>` updaters in an inline
/// module's definition set.
pub fn xar_mod_add_struct_def_names(mdefs: Val, slow: Val, fnames: Val) -> Val {
    if fnames.is_none() {
        mdefs
    } else {
        let fn_ = string_downcase(head(fnames).to_string());
        let d1 = map_put(map_put(mdefs, concat(slow, "-", fn_), true), concat(slow, "-with-", fn_), true);
        xar_mod_add_struct_def_names(d1, slow, tail(fnames))
    }
}

/// Register ADT variant constructors, `-p` predicates, and `<variant>-<field>` accessors in an inline
/// module's definition set.
pub fn xar_mod_add_data_var_defs(mdefs: Val, variants: Val) -> Val {
    if (!pairp(variants)) {
        mdefs
    } else {
        let v = head(variants);
        if symbolp(v) {
            let vlow = string_downcase(v.to_string());
            xar_mod_add_data_var_defs(map_put(map_put(mdefs, vlow, true), concat(vlow, "-p"), true), tail(variants))
        } else if (pairp(v) && symbolp(head(v))) {
            let vlow = string_downcase(head(v).to_string());
            let fnames = xar_field_names_loop(tail(v), None);
            let d0 = map_put(map_put(mdefs, vlow, true), concat(vlow, "-p"), true);
            let d1 = xar_mod_add_variant_field_defs(d0, vlow, fnames);
            xar_mod_add_data_var_defs(d1, tail(variants))
        } else {
            xar_mod_add_data_var_defs(mdefs, tail(variants))
        }
    }
}

/// Register `<variant>-<field>` accessor names for one ADT variant in an inline module's definition
/// set.
pub fn xar_mod_add_variant_field_defs(mdefs: Val, vlow: Val, fnames: Val) -> Val {
    if fnames.is_none() {
        mdefs
    } else {
        let fn_ = string_downcase(head(fnames).to_string());
        xar_mod_add_variant_field_defs(map_put(mdefs, concat(vlow, "-", fn_), true), vlow, tail(fnames))
    }
}

/// Record an inline module's `(export ...)` symbols (or `*`/`:all` wildcard export) in the symbol
/// table.
pub fn xar_prescan_mod_exps(args: Val, stbl: Val, mlow: Val) -> Val {
    if args.is_none() {
        stbl
    } else {
        let a = head(args);
        if symbolp(a) {
            let low = string_downcase(a.to_string());
            if al_truthy(&(xar_str_eq2(low, "*", ":all"))) {
                xar_prescan_mod_exps(tail(args), map_put(stbl, concat("__mod_exp_all_", mlow), true), mlow)
            } else {
                let cur = stbl.get(concat("__mod_exps_", mlow));
                let m1 = map_put((if cur.is_none() { HashMap::new() } else { cur }), low, true);
                xar_prescan_mod_exps(tail(args), map_put(stbl, concat("__mod_exps_", mlow), m1), mlow)
            }
        } else {
            xar_prescan_mod_exps(tail(args), stbl, mlow)
        }
    }
}

/// Add a lowercased value/function name to an inline module's `__mod_defs_<mod>` registry when inside
/// a module.
pub fn xar_mod_put_def(stbl: Val, mod_pfx: Val, sym_low: Val) -> Val {
    if mod_pfx.is_none() {
        stbl
    } else {
        let cur = stbl.get(concat("__mod_defs_", mod_pfx));
        map_put(stbl, concat("__mod_defs_", mod_pfx), map_put((if cur.is_none() { HashMap::new() } else { cur }), sym_low, true))
    }
}

/// Collect raw variant names of a `(data ...)` declaration in source order so renderers can emit
/// tag/class runtime dispatch checks across multi-impl trait forwarders.
pub fn xar_data_var_raws(vs: Val, acc: Val) -> Val {
    if (!pairp(vs)) {
        reverse(acc)
    } else {
        let v = head(vs);
        xar_data_var_raws(tail(vs), (if symbolp(v) { cons(v.to_string(), acc) } else { (if (pairp(v) && symbolp(head(v))) { cons(head(v).to_string(), acc) } else { acc }) }))
    }
}

/// Register every variant of a `data` ADT in the symbol table with its fields, owning ADT, recursion
/// flags, and PascalCase base.
pub fn xar_prescan_data_variants(tlow: Val, variants: Val, stbl: Val, cases: Val, mod_pfx: Val) -> Val {
    if (!pairp(variants)) {
        stbl
    } else {
        let v = head(variants);
        if symbolp(v) {
            let vraw = v.to_string();
            let vlow = string_downcase(vraw);
            let pbase = xar_pascal_base_for(vraw, cases);
            let key = (if mod_pfx.is_none() { vlow } else { concat(mod_pfx, "/", vlow) });
            let st00 = map_put(map_put(map_put(map_put(stbl, key, None), concat("__adt_", key), tlow), concat("__adt_self_", key), None), concat("__pascal_", key), pbase);
            let st0 = map_put(st00, concat((if mod_pfx.is_none() { "__top_type_" } else { "__mod_type_" }), key), true);
            xar_prescan_data_variants(tlow, tail(variants), st0, cases, mod_pfx)
        } else if (pairp(v) && symbolp(head(v))) {
            let vraw = head(v).to_string();
            let vlow = string_downcase(vraw);
            let pbase = xar_pascal_base_for(vraw, cases);
            let fnames = xar_field_names_loop(tail(v), None);
            let tkey = (if mod_pfx.is_none() { tlow } else { concat(mod_pfx, "/", tlow) });
            let ttps = stbl.get(concat("__type_tparams_", tkey));
            let ttpset = (if ttps.is_none() { None } else { xar_tparam_strs_to_set(ttps, HashMap::new()) });
            let ftys = xar_field_tys_loop(tail(v), ttpset, None);
            let sflags = xar_data_self_flags(tail(v), tlow, None);
            let key = (if mod_pfx.is_none() { vlow } else { concat(mod_pfx, "/", vlow) });
            let st00 = map_put(map_put(map_put(map_put(map_put(stbl, key, fnames), concat("__ftys_", key), ftys), concat("__adt_", key), tlow), concat("__adt_self_", key), sflags), concat("__pascal_", key), pbase);
            let st0 = map_put(st00, concat((if mod_pfx.is_none() { "__top_type_" } else { "__mod_type_" }), key), true);
            xar_prescan_data_variants(tlow, tail(variants), st0, cases, mod_pfx)
        } else {
            xar_prescan_data_variants(tlow, tail(variants), stbl, cases, mod_pfx)
        }
    }
}

/// Extract the `(impl ...)` form from a prescanned impl record vector `#(form impl-mod aliases unqual)`.
pub fn xar_impl_rec_form(r: Val) -> Val {
    if vecp(r) {
        al_at(r, 0)
    } else {
        r
    }
}

/// Extract the enclosing inline module name (or `nil`) from a prescanned impl record.
pub fn xar_impl_rec_mod(r: Val) -> Val {
    if vecp(r) {
        al_at(r, 1)
    } else {
        None
    }
}

/// Extract the import-alias map from a prescanned impl record.
pub fn xar_impl_rec_al(r: Val) -> Val {
    if vecp(r) {
        al_at(r, 2)
    } else {
        HashMap::new()
    }
}

/// Extract the unqualified-import map from a prescanned impl record.
pub fn xar_impl_rec_uq(r: Val) -> Val {
    if vecp(r) {
        al_at(r, 3)
    } else {
        HashMap::new()
    }
}

/// Rebuild a scope env matching the module and import scope where impl record `r` was written.
pub fn xar_impl_rec_env(r: Val, env: Val) -> Val {
    vec![
        HashMap::new(),
        HashMap::new(),
        xar_env_kw(env),
        xar_impl_rec_mod(r),
        xar_impl_rec_al(r),
        xar_impl_rec_uq(r)
    ]
}

/// Extract alias (`__al_*`) or unqualified-import (`__uq_*`) submaps from a prescan `mod-ctx` map.
pub fn xar_ctx_extract_pfx_loop(ks: Val, mod_ctx: Val, pfx: String, plen: i64, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        xar_ctx_extract_pfx_loop(tail(ks), mod_ctx, pfx, plen, if ((k.len() > plen) &&
                ((&k[0..plen] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == pfx)) {
            map_put(acc, (&k[plen..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), mod_ctx.get(k))
        } else {
            acc
        })
    }
}

/// Extract the alias map (`alias -> mod`) from a prescan `mod-ctx`.
pub fn xar_ctx_aliases(mod_ctx: Val) -> Val {
    if mod_ctx.is_none() {
        HashMap::new()
    } else {
        xar_ctx_extract_pfx_loop(map_keys(mod_ctx), mod_ctx, "__al_", 5, HashMap::new())
    }
}

/// Extract the unqualified-import map (`sym -> mod`) from a prescan `mod-ctx`.
pub fn xar_ctx_unqual(mod_ctx: Val) -> Val {
    if mod_ctx.is_none() {
        HashMap::new()
    } else {
        xar_ctx_extract_pfx_loop(map_keys(mod_ctx), mod_ctx, "__uq_", 5, HashMap::new())
    }
}

/// Resolve a surface trait name (`Ord`, `m/Ord`, `o/Ord`, or a bare slash-containing trait `|S/a|`) to its canonical key.
pub fn xar_resolve_trait_key_raw(traw: String, curmod: Val, aliases: Val, unqual: Val, stbl: Val) -> String {
    let low = string_downcase(traw);
    let uq_m = (if unqual.is_none() { None } else { unqual.get(low) });
    if ((!curmod.is_none()) &&
        (!stbl.is_none()) &&
        stbl.contains_key(concat("__trait_", curmod, "/", low))) {
        concat(curmod, "/", low)
    } else if ((!uq_m.is_none()) &&
        (!stbl.is_none()) &&
        stbl.contains_key(concat("__trait_", uq_m, "/", low))) {
        concat(uq_m, "/", low)
    } else if ((!stbl.is_none()) && stbl.contains_key(concat("__trait_", low))) {
        low
    } else {
        let n = traw.len();
        let fsl = bytes_find_byte(traw, 0, 47);
        let sl = xar_last_slash_loop(traw, 0, n, -1);
        if ((fsl > 0) &&
            (al_wrap((fsl + 1)) < n) &&
            (!stbl.is_none()) &&
            al_truthy(&({
                let pfx0 = string_downcase((&traw[0..fsl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                let mem0 = string_downcase((&traw[al_wrap((fsl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                let tm0 = (if aliases.is_none() { pfx0 } else { al_map_get_or(aliases, pfx0, pfx0) });
                stbl.contains_key(concat("__trait_", tm0, "/", mem0))
            }))) {
            let pfx0 = string_downcase((&traw[0..fsl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let mem0 = string_downcase((&traw[al_wrap((fsl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let tm0 = (if aliases.is_none() { pfx0 } else { al_map_get_or(aliases, pfx0, pfx0) });
            concat(tm0, "/", mem0)
        } else if ((sl > 0) && (al_wrap((sl + 1)) < n)) {
            let pfx = string_downcase((&traw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let mem = string_downcase((&traw[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let tm = (if aliases.is_none() { pfx } else { al_map_get_or(aliases, pfx, pfx) });
            concat(tm, "/", mem)
        } else if ((!uq_m.is_none()) && (!stbl.is_none()) && al_truthy(&(xar_inline_mod_p(uq_m, stbl)))) {
            concat(uq_m, "/", low)
        } else {
            low
        }
    }
}

/// Resolve a surface trait name in a rendering scope `env` to its canonical trait key.
pub fn xar_resolve_trait_key_env(traw: String, env: Val, stbl: Val) -> String {
    if env.is_none() {
        xar_resolve_trait_key_raw(traw, None, None, None, stbl)
    } else {
        xar_resolve_trait_key_raw(traw, xar_env_curmod(env), xar_env_aliases(env), xar_env_unqual(env), stbl)
    }
}

/// Resolve a surface trait name in a prescan `mod-ctx` to its canonical trait key.
pub fn xar_resolve_trait_key_ctx(traw: String, mod_ctx: Val, stbl: Val) -> String {
    if mod_ctx.is_none() {
        xar_resolve_trait_key_raw(traw, None, None, None, stbl)
    } else {
        let low = string_downcase(traw);
        let cm = mod_ctx.get("__curmod");
        let uq_m = mod_ctx.get(concat("__uq_", low));
        if ((!cm.is_none()) && (!stbl.is_none()) && stbl.contains_key(concat("__trait_", cm, "/", low))) {
            concat(cm, "/", low)
        } else if ((!uq_m.is_none()) &&
            (!stbl.is_none()) &&
            stbl.contains_key(concat("__trait_", uq_m, "/", low))) {
            concat(uq_m, "/", low)
        } else if ((!stbl.is_none()) && stbl.contains_key(concat("__trait_", low))) {
            low
        } else {
            let n = traw.len();
            let fsl = bytes_find_byte(traw, 0, 47);
            let sl = xar_last_slash_loop(traw, 0, n, -1);
            if ((fsl > 0) &&
                (al_wrap((fsl + 1)) < n) &&
                (!stbl.is_none()) &&
                al_truthy(&({
                    let pfx0 = string_downcase((&traw[0..fsl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                    let mem0 = string_downcase((&traw[al_wrap((fsl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                    let tm0 = al_map_get_or(mod_ctx, concat("__al_", pfx0), pfx0);
                    stbl.contains_key(concat("__trait_", tm0, "/", mem0))
                }))) {
                let pfx0 = string_downcase((&traw[0..fsl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                let mem0 = string_downcase((&traw[al_wrap((fsl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                let tm0 = al_map_get_or(mod_ctx, concat("__al_", pfx0), pfx0);
                concat(tm0, "/", mem0)
            } else if ((sl > 0) && (al_wrap((sl + 1)) < n)) {
                let pfx = string_downcase((&traw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                let mem = string_downcase((&traw[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                let tm = al_map_get_or(mod_ctx, concat("__al_", pfx), pfx);
                concat(tm, "/", mem)
            } else if ((!uq_m.is_none()) && (!stbl.is_none()) && al_truthy(&(xar_inline_mod_p(uq_m, stbl)))) {
                concat(uq_m, "/", low)
            } else {
                low
            }
        }
    }
}

/// Resolve a surface method call head (`cmp`, `m/cmp`, `o/cmp`, or a bare slash method) to `(values canonical-trait-key bare-method-low)`.
pub fn xar_method_trait_in(raw: String, env: Val, stbl: Val) -> Val {
    if stbl.is_none() {
        (None, string_downcase(raw))
    } else {
        let low = string_downcase(raw);
        let cm = (if env.is_none() { None } else { xar_env_curmod(env) });
        let uq = (if env.is_none() { None } else { xar_env_unqual(env) });
        let tm_uq = (if uq.is_none() { None } else { uq.get(low) });
        let hit_cm = (if cm.is_none() { None } else { stbl.get(concat("__trait_of_", cm, "/", low)) });
        let hit_uq = (if tm_uq.is_none() { None } else { stbl.get(concat("__trait_of_", tm_uq, "/", low)) });
        let hit_top = stbl.get(concat("__trait_of_", low));
        if (!hit_cm.is_none()) {
            (hit_cm, low)
        } else if (!hit_uq.is_none()) {
            (hit_uq, low)
        } else if (!hit_top.is_none()) {
            (hit_top, low)
        } else {
            let n = raw.len();
            let fsl = if ((raw == "/") || (raw == "fx/") || (raw == "f64/")) {
                -1
            } else {
                bytes_find_byte(raw, 0, 47)
            };
            let sl = if ((raw == "/") || (raw == "fx/") || (raw == "f64/")) {
                -1
            } else {
                xar_last_slash_loop(raw, 0, n, -1)
            };
            let al = (if env.is_none() { None } else { xar_env_aliases(env) });
            if ((fsl > 0) &&
                (al_wrap((fsl + 1)) < n) &&
                al_truthy(&({
                    let pfx0 = string_downcase((&raw[0..fsl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                    let mem0 = string_downcase((&raw[al_wrap((fsl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                    let tm0 = (if al.is_none() { pfx0 } else { al_map_get_or(al, pfx0, pfx0) });
                    (!((stbl.get(concat("__trait_of_", tm0, "/", mem0))).is_none()))
                }))) {
                let pfx0 = string_downcase((&raw[0..fsl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                let mem0 = string_downcase((&raw[al_wrap((fsl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                let tm0 = (if al.is_none() { pfx0 } else { al_map_get_or(al, pfx0, pfx0) });
                (stbl.get(concat("__trait_of_", tm0, "/", mem0)), mem0)
            } else if ((sl > 0) && (al_wrap((sl + 1)) < n)) {
                let pfx = string_downcase((&raw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                let mem = string_downcase((&raw[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                let tm = (if al.is_none() { pfx } else { al_map_get_or(al, pfx, pfx) });
                (stbl.get(concat("__trait_of_", tm, "/", mem)), mem)
            } else {
                (None, low)
            }
        }
    }
}

/// Record each trait method's owning canonical trait key, module def entry, and lowercased name list.
pub fn xar_prescan_trait_methods(tkey: String, mod_pfx: Val, ms: Val, stbl: Val, macc: Val) -> Val {
    if ms.is_none() {
        map_put(stbl, concat("__trait_methods_", tkey), reverse(macc))
    } else {
        let mlow = string_downcase(head(head(ms)).to_string());
        let mkey = (if mod_pfx.is_none() { mlow } else { concat(mod_pfx, "/", mlow) });
        let k = concat("__trait_of_", mkey);
        let s1 = (if stbl.contains_key(k) { stbl } else { map_put(stbl, k, tkey) });
        let s2 = xar_mod_put_def(s1, mod_pfx, mlow);
        xar_prescan_trait_methods(tkey, mod_pfx, tail(ms), s2, cons(mlow, macc))
    }
}

/// Register a Wave-T9C `trait` declaration under its canonical key (`ord` or `m/ord`), its PascalCase
/// base, its method index, and its enclosing module's definition table.
pub fn xar_prescan_trait(f: Val, stbl: Val, cases: Val, mod_pfx: Val) -> Val {
    let (traw, _tv) = xar_trait_hdr(f);
    let tlow = string_downcase(traw);
    let tkey = (if mod_pfx.is_none() { tlow } else { concat(mod_pfx, "/", tlow) });
    let s0 = map_put(map_put(map_put(map_put(map_put(map_put(xar_mod_put_def(stbl, mod_pfx, tlow), concat("__trait_", tkey), f), concat("__trait_pascal_", tkey), xar_pascal_base_for(traw, cases)), concat("__trait_mod_", tkey), (if mod_pfx.is_none() { "" } else { mod_pfx })), concat("__trait_base_", tkey), tlow), "__has_traits", true), "__has_trait_decl", true);
    let syn = xar_trait_synth_names(f);
    let s1 = if syn.is_none() {
        s0
    } else {
        map_put(s0, "__synth_defs", xar_rev_set_add(syn, al_map_get_or(s0, "__synth_defs", HashMap::new())))
    };
    xar_prescan_trait_methods(tkey, mod_pfx, xar_trait_methods(f), xar_t15_register_projections(f, tkey, s1), None)
}

/// Add every string of a list to a set map, the shape `__synth_defs` keeps its names in.
// local
fn xar_rev_set_add(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        xar_rev_set_add(tail(xs), map_put(m, head(xs), true))
    }
}

/// Add a list of lowercased method names into an inline module's export map `exps`.
pub fn xar_put_exp_list(ms: Val, exps: Val) -> Val {
    if ms.is_none() {
        exps
    } else {
        xar_put_exp_list(tail(ms), map_put(exps, head(ms), true))
    }
}

/// Extend `__mod_exps_<mpfx>` with the methods of every exported trait declared in `mpfx`, matching
/// the compiler rule that `(export Ord)` exports `Ord`'s methods with it.
pub fn xar_prescan_expand_trait_exps_loop(ks: Val, mpfx: String, stbl: Val, exps: Val) -> Val {
    if ks.is_none() {
        exps
    } else {
        let ms = stbl.get(concat("__trait_methods_", mpfx, "/", head(ks)));
        xar_prescan_expand_trait_exps_loop(tail(ks), mpfx, stbl, (if ms.is_none() { exps } else { xar_put_exp_list(ms, exps) }))
    }
}

/// Apply trait-method export expansion to `__mod_exps_<mpfx>` after a module body finishes Pass 1.
pub fn xar_prescan_expand_trait_exps(stbl: Val, mpfx: String) -> Val {
    let exps = stbl.get(concat("__mod_exps_", mpfx));
    if exps.is_none() {
        stbl
    } else {
        map_put(stbl, concat("__mod_exps_", mpfx), xar_prescan_expand_trait_exps_loop(map_keys(exps), mpfx, stbl, exps))
    }
}

/// Register the per-impl function names an impl expands into, so module-scope resolution and name
/// mangling treat them exactly like hand-written top-level definitions.
pub fn xar_prescan_impl_names(ds: Val, stbl: Val, mod_pfx: Val) -> Val {
    if ds.is_none() {
        stbl
    } else {
        let (_fs, fraw, _tps) = xar_split_fn_hdr(head(tail(head(ds))));
        xar_prescan_impl_names(tail(ds), xar_mod_put_def(stbl, mod_pfx, string_downcase(fraw)), mod_pfx)
    }
}

/// Append one `impl` record (carrying its source module and import context) to its canonical trait's
/// implementation list, mark the synthesized default stubs it inherits, and register its expanded
/// member names in `mod-pfx`.
pub fn xar_prescan_impl_ctx(f: Val, stbl: Val, mod_ctx: Val, mod_pfx: Val) -> Val {
    let (traw, ty) = xar_impl_hdr(f);
    let tkey = xar_resolve_trait_key_ctx(traw, mod_ctx, stbl);
    let k = concat("__impls_", tkey);
    let prev = al_map_get_or(stbl, k, None);
    let rec = vec![f, mod_pfx, xar_ctx_aliases(mod_ctx), xar_ctx_unqual(mod_ctx)];
    let s0 = map_put(map_put(stbl, k, xar_append_fast(prev, vec![rec])), "__has_traits", true);
    let s1 = xar_mark_stub_defs(xar_impl_default_stub_lows(f), xar_impl_base_raw_in(tkey, mod_pfx, ty), s0);
    xar_prescan_impl_names(xar_impl_renamed_members_in(f, tkey, mod_pfx), s1, mod_pfx)
}

/// Record the expanded names of an impl's synthesized default stubs (`ord-i64-le`) under
/// `__stub_def_<name>`, so annotations can leave them out.
// local
fn xar_mark_stub_defs(lows: Val, base: String, stbl: Val) -> Val {
    if lows.is_none() {
        stbl
    } else {
        xar_mark_stub_defs(tail(lows), base, map_put(stbl, concat("__stub_def_", base, "-", head(lows)), true))
    }
}

/// Trait declaration form registered under a canonical trait key (`"ord"` or `"m/ord"`), or `nil`.
pub fn xar_trait_form_of(tkey: Val, stbl: Val) -> Val {
    if stbl.is_none() {
        None
    } else {
        stbl.get(concat("__trait_", tkey))
    }
}

/// Impl records `#(form impl-mod aliases unqual)` registered for a canonical trait key, in source order.
pub fn xar_trait_impl_recs(tkey: Val, stbl: Val) -> Val {
    if stbl.is_none() {
        None
    } else {
        al_map_get_or(stbl, concat("__impls_", tkey), None)
    }
}

/// Impl AST forms registered for a canonical trait key, in source order.
pub fn xar_trait_impls(tkey: Val, stbl: Val) -> Val {
    xar_map_list(
        xar_trait_impl_recs(tkey, stbl),
        (|r| {
            xar_impl_rec_form(r)
        })
    )
}

/// True when `(f, impl-mod)` is the last registered impl record in `recs`.
pub fn xar_impl_is_last_rec_p(f: Val, impl_mod: Val, recs: Val) -> bool {
    if recs.is_none() {
        true
    } else if tail(recs).is_none() {
        ((f == xar_impl_rec_form(head(recs))) && (impl_mod == xar_impl_rec_mod(head(recs))))
    } else {
        xar_impl_is_last_rec_p(f, impl_mod, tail(recs))
    }
}

/// Accept a `struct`/`type`/`data` header that is a bare name symbol or a `(Name tparam ...)` list.
// local
fn xar_core_m_type_hdr_p(hdr: Val) -> bool {
    (symbolp(hdr) || (pairp(hdr) && symbolp(head(hdr))))
}

/// True when `(f, impl-mod)` is the last impl record in `recs` that belongs to module `want-mod`.
pub fn xar_impl_is_last_in_mod_p(f: Val, impl_mod: Val, want_mod: Val, recs: Val) -> bool {
    let in_mod = xar_filter(
        recs,
        (|r| {
            (xar_impl_rec_mod(r) == want_mod)
        })
    );
    (if (!in_mod.is_none()) { xar_impl_is_last_rec_p(f, impl_mod, in_mod) } else { None })
}

/// True when `recs` contains at least one impl record written inside `want-mod`.
pub fn xar_trait_has_impl_in_mod_p(want_mod: Val, recs: Val) -> bool {
    (!((xar_filter(
        recs,
        (|r| {
            (xar_impl_rec_mod(r) == want_mod)
        })
    )).is_none()))
}

/// Lowercased canonical trait key declaring a method key (`"cmp"` or `"m/cmp"`), or `nil`.
pub fn xar_method_trait(mkey: Val, stbl: Val) -> Val {
    if stbl.is_none() {
        None
    } else {
        stbl.get(concat("__trait_of_", mkey))
    }
}

/// Enclosing inline module of canonical trait key `tkey` (nil for top-level traits, even when the trait name contains `/`).
pub fn xar_trait_key_mod(tkey: String, stbl: Val) -> Val {
    if ((!stbl.is_none()) && stbl.contains_key(concat("__trait_mod_", tkey))) {
        let m = stbl.get(concat("__trait_mod_", tkey));
        if (m == "") {
            None
        } else {
            m
        }
    } else {
        xar_key_mod(tkey)
    }
}

/// Unqualified base name of canonical trait key `tkey`, preserving literal `/` inside a declared trait name.
pub fn xar_trait_key_base(tkey: String, stbl: Val) -> String {
    if ((!stbl.is_none()) && stbl.contains_key(concat("__trait_base_", tkey))) {
        stbl.get(concat("__trait_base_", tkey))
    } else {
        xar_key_base(tkey)
    }
}

/// True when a trait `tkey` may own the monomorphic forwarder of method `mlow` in its declaring module:
/// that module must not define `mlow` as an ordinary function, and no earlier trait in that module
/// may declare the same method.
pub fn xar_trait_owns_method_p(tkey: String, mlow: String, stbl: Val) -> bool {
    let tmod = xar_trait_key_mod(tkey, stbl);
    let mkey = (if tmod.is_none() { mlow } else { concat(tmod, "/", mlow) });
    if (!(stbl.contains_key(concat("__def_name_", mkey)))) {
        {
            let owner = xar_method_trait(mkey, stbl);
            (owner.is_none() || (owner == tkey))
        }
    } else {
        None
    }
}

/// Rendered trait name for a target identifier namespace, honoring module qualification in Py/JS
/// (`M__Ord`), TS (`Ord` / `m.Ord`), and Rust (`Ord` / `crate::m::Ord` / `crate::Ord`).
pub fn xar_trait_pascal_in(traw: String, env: Val, stbl: Val, kw: Val, lang: String) -> String {
    let tkey = xar_resolve_trait_key_env(traw, env, stbl);
    let tmod = xar_trait_key_mod(tkey, stbl);
    let tbase = xar_trait_key_base(tkey, stbl);
    let hit = (if stbl.is_none() { None } else { stbl.get(concat("__trait_pascal_", tkey)) });
    let pbase = xar_fix_ident_head(
        (if hit.is_none() { xar_pascal_loop(tbase, 0, tbase.len(), true, None) } else { hit }),
        kw
    );
    let cm = (if env.is_none() { None } else { xar_env_curmod(env) });
    if (tmod.is_none() && (lang == "rust") && (!cm.is_none())) {
        concat("crate::", pbase)
    } else if tmod.is_none() {
        pbase
    } else if al_truthy(&(xar_str_eq2(lang, "py", "js"))) {
        xar_fix_ident_head(concat(xar_mod_pascal_pfx(tmod, kw), "__", pbase), kw)
    } else if (lang == "ts") {
        if (cm == tmod) {
            pbase
        } else {
            concat(xar_fmt_mod_path(tmod, "ts", kw), ".", pbase)
        }
    } else if (lang == "rust") {
        if (cm == tmod) {
            pbase
        } else {
            concat("crate::", xar_fmt_mod_path(tmod, "rust", kw), "::", pbase)
        }
    } else {
        pbase
    }
}

/// Rendered trait name without module scope (falls back to raw spelling for external traits).
pub fn xar_trait_pascal(traw: Val, stbl: Val, kw: Val) -> String {
    let tlow = string_downcase(traw);
    let hit = (if stbl.is_none() { None } else { stbl.get(concat("__trait_pascal_", tlow)) });
    xar_fix_ident_head(
        (if hit.is_none() { xar_pascal_loop(traw, 0, traw.len(), true, None) } else { hit }),
        kw
    )
}

/// First pre-scan pass registering inline modules, exports, defs, `struct`/`data` headers, type
/// parameters, and ADT variants.
pub fn xar_prescan_type_hdrs_loop(forms: Val, stbl: Val, cases: Val, mod_pfx: Val) -> Val {
    if (!pairp(forms)) {
        stbl
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (!(pairp(f) && symbolp(head(f)))) {
            xar_prescan_type_hdrs_loop(rem, stbl, cases, mod_pfx)
        } else {
            let hn = head(f).to_string();
            if ((hn == "module") && pairp(tail(f)) && symbolp(head(tail(f)))) {
                let mpfx = string_downcase(head(tail(f)).to_string());
                let mroot = head(xar_split_dot_loop(mpfx, 0, mpfx.len(), 0, None));
                let s0 = map_put(map_put(stbl, concat("__inline_mod_", mpfx), true), concat("__inline_mod_root_", mroot), true);
                let s1 = xar_prescan_type_hdrs_loop(tail(tail(f)), s0, cases, mpfx);
                let s2 = xar_prescan_expand_trait_exps(s1, mpfx);
                xar_prescan_type_hdrs_loop(rem, s2, cases, mod_pfx)
            } else if ((hn == "export") && (!mod_pfx.is_none())) {
                xar_prescan_type_hdrs_loop(rem, xar_prescan_mod_exps(tail(f), stbl, mod_pfx), cases, mod_pfx)
            } else if al_truthy(&(xar_trait_form_p(f))) {
                xar_prescan_type_hdrs_loop(rem, xar_prescan_trait(f, stbl, cases, mod_pfx), cases, mod_pfx)
            } else if al_truthy(&(xar_impl_form_p(f))) {
                xar_prescan_type_hdrs_loop(rem, map_put(stbl, "__has_traits", true), cases, mod_pfx)
            } else if (((hn == "defun") || (hn == "defun-local") || (hn == "def") || (hn == "def-")) &&
                pairp(tail(f)) &&
                al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) {
                let (_fsym, fraw, _tps) = xar_split_fn_hdr(head(tail(f)));
                let low = string_downcase(fraw);
                let dkey = (if mod_pfx.is_none() { low } else { concat(mod_pfx, "/", low) });
                xar_prescan_type_hdrs_loop(rem, map_put(xar_mod_put_def(stbl, mod_pfx, low), concat("__def_name_", dkey), true), cases, mod_pfx)
            } else if ((hn == "type") &&
                pairp(tail(f)) &&
                pairp(tail(tail(f))) &&
                al_truthy(&(xar_core_m_type_hdr_p(head(tail(f)))))) {
                let (_tsym, traw, tps) = xar_split_type_hdr(head(tail(f)));
                let tlow = string_downcase(traw);
                let tpbase = xar_pascal_base_for(traw, cases);
                let key = (if mod_pfx.is_none() { tlow } else { concat(mod_pfx, "/", tlow) });
                let st00 = map_put(map_put(map_put(stbl, concat("__type_", key), true), concat("__pascal_", key), tpbase), "__has_type_alias", true);
                let st0a = map_put(st00, concat((if mod_pfx.is_none() { "__top_type_" } else { "__mod_type_" }), key), true);
                let st0 = if tps.is_none() {
                    map_put(st0a, concat("__type_target_", key), head(tail(tail(f))))
                } else {
                    st0a
                };
                let st1 = (if tps.is_none() { st0 } else { map_put(st0, concat("__type_tparams_", key), tps) });
                let st2 = xar_mod_put_def(st1, mod_pfx, tlow);
                xar_prescan_type_hdrs_loop(rem, st2, cases, mod_pfx)
            } else if al_truthy(&(xar_t21a_newtype_form_p(f))) {
                xar_prescan_type_hdrs_loop(rem, xar_t21a_prescan_newtype(f, stbl, cases, mod_pfx), cases, mod_pfx)
            } else if (al_truthy(&(xar_str_eq2(hn, "defstruct", "struct"))) &&
                pairp(tail(f)) &&
                al_truthy(&(xar_core_m_type_hdr_p(head(tail(f)))))) {
                let (_ssym, sname, tps) = xar_split_type_hdr(head(tail(f)));
                let slow = string_downcase(sname);
                let pbase = xar_pascal_base_for(sname, cases);
                let key = (if mod_pfx.is_none() { slow } else { concat(mod_pfx, "/", slow) });
                let st00 = map_put(map_put(map_put(stbl, concat("__type_", key), true), concat("__is_struct_", key), true), concat("__pascal_", key), pbase);
                let st0 = map_put(st00, concat((if mod_pfx.is_none() { "__top_type_" } else { "__mod_type_" }), key), true);
                let st1 = if tps.is_none() {
                    st0
                } else {
                    xar_add_tparams_map(tps, map_put(st0, concat("__type_tparams_", key), tps))
                };
                let st2 = xar_mod_put_def(xar_mod_put_def(xar_mod_put_def(st1, mod_pfx, slow), mod_pfx, concat("make-", slow)), mod_pfx, concat(slow, "-p"));
                xar_prescan_type_hdrs_loop(rem, st2, cases, mod_pfx)
            } else if ((hn == "data") && pairp(tail(f)) && al_truthy(&(xar_core_m_type_hdr_p(head(tail(f)))))) {
                let (_tsym, traw, tps) = xar_split_type_hdr(head(tail(f)));
                let tlow = string_downcase(traw);
                let tpbase = xar_pascal_base_for(traw, cases);
                let dtag = xar_data_pick_dtag(tail(tail(f)));
                let vraws = xar_data_var_raws(tail(tail(f)), None);
                let key = (if mod_pfx.is_none() { tlow } else { concat(mod_pfx, "/", tlow) });
                let st00 = map_put(map_put(map_put(map_put(stbl, concat("__type_", key), true), concat("__adt_dtag_", key), dtag), concat("__adt_vraws_", key), vraws), concat("__pascal_", key), tpbase);
                let st0 = map_put(st00, concat((if mod_pfx.is_none() { "__top_type_" } else { "__mod_type_" }), key), true);
                let st1 = if tps.is_none() {
                    st0
                } else {
                    xar_add_tparams_map(tps, map_put(st0, concat("__type_tparams_", key), tps))
                };
                let st2 = xar_mod_put_def(xar_mod_put_def(st1, mod_pfx, tlow), mod_pfx, concat(tlow, "-p"));
                let md0 = if mod_pfx.is_none() {
                    HashMap::new()
                } else {
                    al_map_get_or(st2, concat("__mod_defs_", mod_pfx), HashMap::new())
                };
                let md1 = xar_mod_add_data_var_defs(md0, tail(tail(f)));
                let st3 = (if mod_pfx.is_none() { st2 } else { map_put(st2, concat("__mod_defs_", mod_pfx), md1) });
                let st4 = xar_prescan_data_variants(tlow, tail(tail(f)), st3, cases, mod_pfx);
                xar_prescan_type_hdrs_loop(rem, map_put(st4, "__has_adt", true), cases, mod_pfx)
            } else {
                xar_prescan_type_hdrs_loop(rem, stbl, cases, mod_pfx)
            }
        }
    }
}

/// Create a module-resolution context map seeded with the current inline module name (if any).
pub fn xar_mod_ctx_empty(curmod: Val) -> Val {
    if curmod.is_none() {
        HashMap::new()
    } else {
        map_put(HashMap::new(), "__curmod", curmod)
    }
}

/// Bind explicitly listed `:only` imported symbols to their source module in a pre-scan module
/// context.
pub fn xar_mod_ctx_add_only(ctx: Val, tm: Val, xs: Val) -> Val {
    if xs.is_none() {
        ctx
    } else if pairp(xs) {
        xar_mod_ctx_add_only(map_put(ctx, concat("__uq_", string_downcase(head(xs).to_string())), tm), tm, tail(xs))
    } else {
        ctx
    }
}

/// Bind all exported or defined symbols of an imported inline module into a pre-scan module context.
pub fn xar_mod_ctx_add_all_mod(ctx: Val, tm: Val, mdefs: Val) -> Val {
    if mdefs.is_none() {
        ctx
    } else {
        xar_mod_ctx_add_only_keys(ctx, tm, map_keys(mdefs))
    }
}

/// Tail-recursively register a list of lowercased member keys as unqualified imports from a target
/// module.
pub fn xar_mod_ctx_add_only_keys(ctx: Val, tm: Val, ks: Val) -> Val {
    if ks.is_none() {
        ctx
    } else {
        xar_mod_ctx_add_only_keys(map_put(ctx, concat("__uq_", head(ks)), tm), tm, tail(ks))
    }
}

/// Update a pre-scan module context with an `(import ...)` form's alias (`:as`), `:only` filter, or
/// whole-module exports.
pub fn xar_mod_ctx_apply_import(ctx: Val, f: Val, stbl: Val) -> Val {
    if (!(pairp(tail(f)) && symbolp(head(tail(f))))) {
        ctx
    } else {
        let tm = string_downcase(head(tail(f)).to_string());
        let (has_al, alias, has_on, onlys) = xar_parse_import_opts(tail(tail(f)), None, None, None, None);
        let apfx = (if al_truthy(&(has_al)) { string_downcase(alias.to_string()) } else { tm });
        let c1 = map_put(ctx, concat("__al_", apfx), tm);
        if al_truthy(&(has_al)) {
            c1
        } else if (al_truthy(&(has_on)) && al_truthy(&(xar_proper_list_p(onlys)))) {
            xar_mod_ctx_add_only(c1, tm, onlys)
        } else {
            let exps = (if stbl.is_none() { None } else { stbl.get(concat("__mod_exps_", tm)) });
            if (!exps.is_none()) {
                xar_mod_ctx_add_all_mod(c1, tm, exps)
            } else {
                xar_mod_ctx_add_all_mod(c1, tm, (if stbl.is_none() { None } else { stbl.get(concat("__mod_defs_", tm)) }))
            }
        }
    }
}

/// Second pre-scan pass resolving `struct` field lists (now that all type headers are known) and
/// registering struct accessors.
pub fn xar_prescan_type_fields_loop(forms: Val, stbl: Val, mod_ctx: Val, mod_pfx: Val) -> Val {
    if (!pairp(forms)) {
        stbl
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (!(pairp(f) && symbolp(head(f)))) {
            xar_prescan_type_fields_loop(rem, stbl, mod_ctx, mod_pfx)
        } else {
            let hn = head(f).to_string();
            if ((hn == "module") && pairp(tail(f)) && symbolp(head(tail(f)))) {
                let mpfx = string_downcase(head(tail(f)).to_string());
                let s1 = xar_prescan_type_fields_loop(tail(tail(f)), stbl, xar_mod_ctx_empty(mpfx), mpfx);
                xar_prescan_type_fields_loop(rem, s1, mod_ctx, mod_pfx)
            } else if (hn == "import") {
                xar_prescan_type_fields_loop(rem, stbl, xar_mod_ctx_apply_import(mod_ctx, f, stbl), mod_pfx)
            } else if al_truthy(&(xar_impl_form_p(f))) {
                xar_prescan_type_fields_loop(rem, xar_prescan_impl_ctx(f, stbl, mod_ctx, mod_pfx), mod_ctx, mod_pfx)
            } else if (al_truthy(&(xar_str_eq2(hn, "defstruct", "struct"))) &&
                pairp(tail(f)) &&
                al_truthy(&(xar_core_m_type_hdr_p(head(tail(f)))))) {
                let (_ssym, sname, tps) = xar_split_type_hdr(head(tail(f)));
                let slow = string_downcase(sname);
                let tpset = xar_tparam_strs_to_set(xar_value_tparams(tps), HashMap::new());
                let stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tps);
                let fields = xar_struct_fields_ctx(f, stbl_tp, tpset, mod_ctx);
                let fnames = xar_field_names_loop(fields, None);
                let ftys = xar_field_tys_loop(fields, tpset, None);
                let st0 = if mod_pfx.is_none() {
                    map_put(map_put(map_put(stbl, sname, fnames), slow, fnames), concat("__ftys_", slow), ftys)
                } else {
                    {
                        let qlow = concat(mod_pfx, "/", slow);
                        let md0 = al_map_get_or(stbl, concat("__mod_defs_", mod_pfx), HashMap::new());
                        map_put(map_put(map_put(map_put(stbl, concat(mod_pfx, "/", sname), fnames), qlow, fnames), concat("__ftys_", qlow), ftys), concat("__mod_defs_", mod_pfx), xar_mod_add_struct_def_names(md0, slow, fnames))
                    }
                };
                xar_prescan_type_fields_loop(rem, st0, mod_ctx, mod_pfx)
            } else {
                xar_prescan_type_fields_loop(rem, stbl, mod_ctx, mod_pfx)
            }
        }
    }
}

/// Extract refinement predicate expressions from typed function parameters so effect pre-scanning
/// inspects them too.
pub fn xar_prescan_param_preds(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else if pairp(ps) {
        let (_sym, _ht, _ty, hp, pred) = xar_split_typed_param(head(ps));
        xar_prescan_param_preds(tail(ps), (if al_truthy(&(hp)) { cons(pred, acc) } else { acc }))
    } else {
        reverse(acc)
    }
}

/// Third pre-scan pass counting functions, types, effectful definitions, and effectful primitives
/// across top-level and module bodies.
pub fn xar_prescan_top_loop_mod(forms: Val, df: Val, st: Val, ef: Val, sx: Val, jt: Val, sp: Val, pm: Val, io: Val, stbl: Val, cases: Val, mod_ctx: Val, mod_pfx: Val) -> Val {
    if (!pairp(forms)) {
        vec![df, st, ef, sx, jt, sp, pm, stbl, io]
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (!pairp(f)) {
            xar_prescan_top_loop_mod(rem, df, st, ef, sx, jt, sp, pm, io, stbl, cases, mod_ctx, mod_pfx)
        } else {
            let hd = head(f);
            if (!symbolp(hd)) {
                let (nsx, njt, nsp, npm, nio) = xar_prescan_expr_loop(vec![f], sx, jt, sp, pm, io);
                xar_prescan_top_loop_mod(rem, df, st, ef, nsx, njt, nsp, npm, nio, stbl, cases, mod_ctx, mod_pfx)
            } else {
                let hn = hd.to_string();
                if ((hn == "module") && pairp(tail(f)) && symbolp(head(tail(f)))) {
                    let mpfx = string_downcase(head(tail(f)).to_string());
                    let mres = xar_prescan_top_loop_mod(tail(tail(f)), df, st, ef, sx, jt, sp, pm, io, stbl, cases, xar_mod_ctx_empty(mpfx), mpfx);
                    xar_core_m_prescan_resume(rem, mres, cases, mod_ctx, mod_pfx)
                } else if (hn == "import") {
                    xar_prescan_top_loop_mod(rem, df, st, ef, sx, jt, sp, pm, io, stbl, cases, xar_mod_ctx_apply_import(mod_ctx, f, stbl), mod_pfx)
                } else if (hn == "export") {
                    xar_prescan_top_loop_mod(rem, df, st, ef, sx, jt, sp, pm, io, stbl, cases, mod_ctx, mod_pfx)
                } else if al_truthy(&(xar_trait_form_p(f))) {
                    xar_prescan_top_loop_mod(rem, df, st, ef, sx, jt, sp, pm, io, stbl, cases, mod_ctx, mod_pfx)
                } else if al_truthy(&(xar_impl_form_p(f))) {
                    let (traw, _ty) = xar_impl_hdr(f);
                    let tkey = xar_resolve_trait_key_ctx(traw, mod_ctx, stbl);
                    let mres = xar_prescan_top_loop_mod(xar_impl_renamed_members_in(f, tkey, mod_pfx), df, st, ef, sx, jt, sp, pm, io, stbl, cases, mod_ctx, mod_pfx);
                    xar_core_m_prescan_resume(rem, mres, cases, mod_ctx, mod_pfx)
                } else if ((hn == "defun") || (hn == "defun-local") || (hn == "def") || (hn == "def-")) {
                    let tps0 = if (pairp(tail(f)) && al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) {
                        {
                            let (_fs, _fr, ts) = xar_split_fn_hdr(head(tail(f)));
                            ts
                        }
                    } else {
                        None
                    };
                    let (tps, evars) = xar_partition_tparams(tps0);
                    let tpset = (if tps.is_none() { None } else { xar_tparam_strs_to_set(tps, HashMap::new()) });
                    let evset = (if evars.is_none() { None } else { xar_tparam_strs_to_set(evars, HashMap::new()) });
                    let rest = (if (pairp(tail(f)) && pairp(tail(tail(f)))) { tail(tail(tail(f))) } else { None });
                    let ppreds = if (pairp(tail(f)) && pairp(tail(tail(f)))) {
                        xar_prescan_param_preds(head(tail(tail(f))), None)
                    } else {
                        None
                    };
                    let (hr, rty, hc, cs, reqs, ens, decs, body) = xar_split_defun_parts_ev(rest, evset);
                    let (_rbase, hrp, rpred) = if al_truthy(&(hr)) {
    xar_split_ret_refinement_tp(rty, stbl, tpset, mod_ctx)
} else {
    (None, None, None)
};
                    let e0 = xar_push_list_rev(ppreds, xar_push_list_rev(reqs, xar_push_list_rev(ens, xar_push_list_rev(decs, xar_push_list_rev(body, None)))));
                    let all_e = (if al_truthy(&(hrp)) { cons(rpred, e0) } else { e0 });
                    let is_eff = (if al_truthy(&(hc)) { (!al_truthy(&(xar_cap_spec_pure_p(cs)))) } else { None });
                    let (nsx, njt, nsp, npm, nio) = xar_prescan_expr_loop(all_e, sx, jt, sp, pm, io);
                    xar_prescan_top_loop_mod(rem, al_wrap((df + 1)), st, (if al_truthy(&(is_eff)) { al_wrap((ef + 1)) } else { ef }), nsx, njt, nsp, npm, nio, xar_t15_register_record_return(f, rty, stbl), cases, mod_ctx, mod_pfx)
                } else if ((hn == "type") && pairp(tail(f)) && pairp(tail(tail(f)))) {
                    xar_prescan_top_loop_mod(rem, df, st, ef, sx, jt, sp, pm, io, stbl, cases, mod_ctx, mod_pfx)
                } else if ((hn == "defstruct") || (hn == "struct") || (hn == "data")) {
                    if (pairp(tail(f)) && al_truthy(&(xar_core_m_type_hdr_p(head(tail(f)))))) {
                        xar_prescan_top_loop_mod(rem, df, al_wrap((st + 1)), ef, sx, jt, sp, pm, io, stbl, cases, mod_ctx, mod_pfx)
                    } else {
                        xar_prescan_top_loop_mod(rem, df, st, ef, sx, jt, sp, pm, io, stbl, cases, mod_ctx, mod_pfx)
                    }
                } else {
                    let (nsx, njt, nsp, npm, nio) = xar_prescan_expr_loop(vec![f], sx, jt, sp, pm, io);
                    xar_prescan_top_loop_mod(rem, df, st, ef, nsx, njt, nsp, npm, nio, stbl, cases, mod_ctx, mod_pfx)
                }
            }
        }
    }
}

/// Continue the top-level pre-scan over REM from the counters and symbol table a nested module or
/// impl-body pre-scan returned as #(df st ef sx jt sp pm stbl io).
// local
fn xar_core_m_prescan_resume(rem: Val, mres: Val, cases: Val, mod_ctx: Val, mod_pfx: Val) -> Val {
    xar_prescan_top_loop_mod(rem, al_at(mres, 0), al_at(mres, 1), al_at(mres, 2), al_at(mres, 3), al_at(mres, 4), al_at(mres, 5), al_at(mres, 6), al_at(mres, 8), al_at(mres, 7), cases, mod_ctx, mod_pfx)
}

/// Record every variadic `&rest` function as `__varfn_<key>` -> fixed leading parameter count, so a
/// target without variadics (Rust) can pack a call's trailing arguments into the single tail argument
/// its rendered parameter list declares.
pub fn xar_prescan_varfns_loop(forms: Val, stbl: Val, mod_pfx: Val) -> Val {
    if (!pairp(forms)) {
        stbl
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (!(pairp(f) && symbolp(head(f)))) {
            xar_prescan_varfns_loop(rem, stbl, mod_pfx)
        } else {
            let hn = string_downcase(head(f).to_string());
            let flen = xar_proper_list_len(f);
            if ((hn == "module") && (flen >= 2) && symbolp(head(tail(f)))) {
                xar_prescan_varfns_loop(rem, xar_prescan_varfns_loop(tail(tail(f)), stbl, string_downcase(head(tail(f)).to_string())), mod_pfx)
            } else if ((flen >= 3) &&
                ((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) &&
                al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) {
                let (_fsym, fraw, _tps) = xar_split_fn_hdr(head(tail(f)));
                let k = xar_fn_fixed_arity(head(tail(tail(f))), None, 0);
                let low = string_downcase(fraw);
                let key = (if mod_pfx.is_none() { low } else { concat(mod_pfx, "/", low) });
                xar_prescan_varfns_loop(rem, (if (k >= 0) { map_put(stbl, concat("__varfn_", key), k) } else { stbl }), mod_pfx)
            } else {
                xar_prescan_varfns_loop(rem, stbl, mod_pfx)
            }
        }
    }
}

/// Fixed leading parameter count of a `(lambda (... &rest tail) ...)` form, or -1 when the
/// expression is not a variadic lambda, so a target without variadic closures can pack its tail.
pub fn xar_lambda_rest_k(e: Val) -> Val {
    if (pairp(e) &&
        symbolp(head(e)) &&
        (!head(e).is_none()) &&
        (string_downcase(head(e).to_string()) == "lambda") &&
        pairp(tail(e)) &&
        pairp(head(tail(e)))) {
        xar_fn_fixed_arity(head(tail(e)), None, 0)
    } else {
        -1
    }
}

/// Record one local binder in the `__lamvar_` table, poisoning the entry to -1 as soon as the same
/// name is bound twice with different shapes so no call site is ever packed on a guess.
pub fn xar_prescan_lamvars_put(stbl: Val, nm: Val, k: Val) -> Val {
    let key = concat("__lamvar_", string_downcase(nm));
    let prev = stbl.get(key);
    if prev.is_none() {
        map_put(stbl, key, k)
    } else if (prev == k) {
        stbl
    } else {
        map_put(stbl, key, -1)
    }
}

/// Record every `let`/`let*`/`bind` binder, mapping a name bound to a variadic `&rest` lambda to its
/// fixed arity and poisoning every other binder of that name.
pub fn xar_prescan_lamvars_binds(bs: Val, stbl: Val) -> Val {
    if (!pairp(bs)) {
        stbl
    } else {
        let b = head(bs);
        let s1 = (if (pairp(b) && symbolp(head(b)) && (!head(b).is_none()) && pairp(tail(b))) { xar_prescan_lamvars_put(stbl, head(b).to_string(), xar_lambda_rest_k(head(tail(b)))) } else { (if (symbolp(b) && (!b.is_none())) { xar_prescan_lamvars_put(stbl, b.to_string(), -1) } else { stbl }) });
        xar_prescan_lamvars_binds(tail(bs), s1)
    }
}

/// Poison every function or lambda parameter name, since a parameter holding a closure carries no
/// statically known rest arity.
pub fn xar_prescan_lamvars_params(ps: Val, stbl: Val) -> Val {
    if (!pairp(ps)) {
        if (symbolp(ps) && (!ps.is_none())) {
            xar_prescan_lamvars_put(stbl, ps.to_string(), -1)
        } else {
            stbl
        }
    } else {
        let p = head(ps);
        let nm = (if (symbolp(p) && (!p.is_none())) { p.to_string() } else { (if (pairp(p) && symbolp(head(p)) && (!head(p).is_none())) { head(p).to_string() } else { None }) });
        let s1 = (if nm.is_none() { stbl } else { xar_prescan_lamvars_put(stbl, nm, -1) });
        xar_prescan_lamvars_params(tail(ps), s1)
    }
}

/// Push a form's children onto the pre-scan work list, skipping the improper lists the typed
/// append rejects (quoted dotted pairs reach this walk as ordinary data).
pub fn xar_prescan_lamvars_push(xs: Val, rem: Val) -> Val {
    if al_truthy(&(xar_proper_list_p(xs))) {
        xar_append_fast(xs, rem)
    } else {
        rem
    }
}

/// Walk every form recording which local names always hold a variadic `&rest` lambda, so Rust, C++20
/// and Erlang can pack the trailing arguments of a `funcall` on such a name into the single list or
/// vector parameter their rendered closure signature declares.
pub fn xar_prescan_lamvars_loop(stk: Val, stbl: Val) -> Val {
    if (!pairp(stk)) {
        stbl
    } else {
        let f = head(stk);
        let rem = tail(stk);
        if (!pairp(f)) {
            xar_prescan_lamvars_loop(rem, stbl)
        } else if (!(symbolp(head(f)) && (!head(f).is_none()))) {
            xar_prescan_lamvars_loop(xar_prescan_lamvars_push(f, rem), stbl)
        } else {
            let hn = string_downcase(head(f).to_string());
            if (pairp(tail(f)) &&
                ((hn == "let") || (hn == "let*") || (hn == "par-let") || (hn == "bind") || (hn == "mv-let"))) {
                xar_prescan_lamvars_loop(xar_prescan_lamvars_push(tail(tail(f)), rem), xar_prescan_lamvars_binds(head(tail(f)), stbl))
            } else if ((hn == "lambda") && pairp(tail(f))) {
                xar_prescan_lamvars_loop(xar_prescan_lamvars_push(tail(tail(f)), rem), xar_prescan_lamvars_params(head(tail(f)), stbl))
            } else if (pairp(tail(f)) &&
                pairp(tail(tail(f))) &&
                ((hn == "def") ||
                    (hn == "def-") ||
                    (hn == "defun") ||
                    (hn == "defun-local") ||
                    (hn == "defmacro"))) {
                xar_prescan_lamvars_loop(xar_prescan_lamvars_push(tail(tail(tail(f))), rem), xar_prescan_lamvars_params(head(tail(tail(f))), stbl))
            } else if al_truthy(&(xar_str_eq2(hn, "quote", "quasiquote"))) {
                xar_prescan_lamvars_loop(rem, stbl)
            } else {
                xar_prescan_lamvars_loop(xar_prescan_lamvars_push(tail(f), rem), stbl)
            }
        }
    }
}

/// Fixed leading parameter count of the variadic `&rest` lambda a `funcall` targets, whether written
/// inline or named by a local binding the pre-scan proved always holds one; -1 when neither applies.
pub fn xar_lamvar_call_k(callee: Val, stbl: Val) -> Val {
    let k = xar_lambda_rest_k(callee);
    if (k >= 0) {
        k
    } else if (stbl.is_none() || callee.is_none() || (!symbolp(callee))) {
        -1
    } else {
        let hit = stbl.get(concat("__lamvar_", string_downcase(callee.to_string())));
        if hit.is_none() {
            -1
        } else {
            hit
        }
    }
}

/// Push every element of a form onto the length-indexed-vector scan worklist paired with its active type-param set.
pub fn xar_sized_vec_push(f: Val, tpset: Val, stk: Val) -> Val {
    if (!pairp(f)) {
        stk
    } else {
        xar_sized_vec_push(tail(f), tpset, cons(cons(head(f), tpset), stk))
    }
}

/// Extract the enclosing declaration's value type-parameter set when a form introduces a generic header,
/// so `(vec a 4)` inside `(def (f a) ...)` / `(struct (S a) ...)` / `(data (D a) ...)` / `(type (T a) ...)`
/// is recognized as a length-indexed vector and emits Python's `from typing import Annotated`.
pub fn xar_sized_vec_child_tpset(f: Val, cur_tpset: Val) -> Val {
    if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
        let hn = string_downcase(head(f).to_string());
        if ((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) {
            if al_truthy(&(xar_fn_hdr_p(head(tail(f))))) {
                let (_fs, _fr, tps) = xar_split_fn_hdr(head(tail(f)));
                let vtps = xar_value_tparams(tps);
                if vtps.is_none() {
                    cur_tpset
                } else {
                    xar_tparam_strs_to_set(vtps, (if cur_tpset.is_none() { HashMap::new() } else { cur_tpset }))
                }
            } else {
                cur_tpset
            }
        } else if ((hn == "struct") || (hn == "defstruct") || (hn == "data") || (hn == "type")) {
            if pairp(head(tail(f))) {
                let (_ts, _tr, tps) = xar_split_type_hdr(head(tail(f)));
                let vtps = xar_value_tparams(tps);
                if vtps.is_none() {
                    cur_tpset
                } else {
                    xar_tparam_strs_to_set(vtps, (if cur_tpset.is_none() { HashMap::new() } else { cur_tpset }))
                }
            } else {
                cur_tpset
            }
        } else {
            cur_tpset
        }
    } else {
        cur_tpset
    }
}

/// Recognize a length-indexed vector annotation (`(vec T N)`, `(pvec T N)`, `(f64-vec N)`, ...), using
/// the element type (under the active generic `tpset`) to reject value forms such as `(vec 1 2)`.
pub fn xar_sized_vec_form_p(f: Val, stbl: Val, tpset: Val) -> Val {
    if pairp(f) {
        if symbolp(head(f)) {
            if (!head(f).is_none()) {
                if (!(al_eq(head(f), true))) {
                    if al_truthy(&(xar_proper_list_p(f))) {
                        {
                            let (_isb, hn) = xar_strip_bang(string_downcase(head(f).to_string()));
                            let args = tail(f);
                            if al_truthy(&(xar_prim_vec_head_p(hn))) {
                                ((xar_prim_vec_len(args) >= 0) || ((xar_t12_prim_vec_len_sym(args, stbl, tpset)).len() > 0))
                            } else if ((hn == "vec") || (hn == "pvec")) {
                                if ((xar_vec_tail_len(args) >= 0) || ((xar_t12_vec_tail_len_sym(args, stbl, tpset)).len() > 0)) {
                                    xar_is_type_expr_ctx_p(head(args), stbl, (if tpset.is_none() { HashMap::new() } else { tpset }), None)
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

/// Flag programs that annotate a length-indexed vector anywhere, so the Python view imports
/// `Annotated` exactly when its `Annotated[list[T], N]` annotations need the name.
pub fn xar_prescan_sized_vec_loop(stk: Val, stbl: Val) -> Val {
    if (!pairp(stk)) {
        stbl
    } else {
        let it = head(stk);
        let f = head(it);
        let tpset = tail(it);
        let rem = tail(stk);
        if (!pairp(f)) {
            xar_prescan_sized_vec_loop(rem, stbl)
        } else if al_truthy(&(xar_sized_vec_form_p(f, stbl, tpset))) {
            map_put(stbl, "__has_sized_vec", true)
        } else {
            xar_prescan_sized_vec_loop(xar_sized_vec_push(f, xar_sized_vec_child_tpset(f, tpset), rem), stbl)
        }
    }
}

/// Run the four-phase pre-scan (type headers, struct fields, variadic functions, effect/def counts)
/// and return the summary stats vector.
pub fn xar_prescan_top_loop(forms: Val, df: Val, st: Val, ef: Val, sx: Val, jt: Val, sp: Val, pm: Val, io: Val, stbl: Val, cases: Val) -> Val {
    let s1 = xar_prescan_type_hdrs_loop(forms, stbl, cases, None);
    let s1b = (if s1.contains_key("__has_adt") { s1 } else { map_put(s1, "__no_adt", true) });
    let s2 = xar_prescan_type_fields_loop(forms, s1b, HashMap::new(), None);
    let s3 = xar_prescan_varfns_loop(forms, s2, None);
    let s4 = xar_prescan_lamvars_loop(forms, s3);
    let s5 = xar_prescan_sized_vec_loop(vec![cons(forms, None)], s4);
    let s6 = xar_t12_prescan_flags(forms, s5);
    xar_prescan_top_loop_mod(forms, df, st, ef, sx, jt, sp, pm, io, s6, cases, HashMap::new(), None)
}

/// Pre-scan parsed forms using a pre-extracted raw-source declaration casing table.
pub fn xar_prescan_with_cases(forms: Val, cases: Val) -> Val {
    xar_prescan_top_loop(forms, 0, 0, 0, 0, 0, 0, 0, 0, HashMap::new(), cases)
}

/// Pre-scan parsed forms with an empty casing table when original source text is unavailable.
pub fn xar_prescan(forms: Val) -> Val {
    xar_prescan_with_cases(forms, HashMap::new())
}

/// Format non-zero effect counts (`sys-exec`, `xa-jit-call`, `spawn`, `pmap`, `io`) into a
/// comma-separated banner summary.
pub fn xar_format_effects(stats: Vec<Val>) -> Val {
    let sx = al_at(stats, 3);
    let jt = al_at(stats, 4);
    let sp = al_at(stats, 5);
    let pm = al_at(stats, 6);
    let io = al_vec_get_or(stats, 8, 0);
    let p5 = (if (io > 0) { vec![concat("io=", io.to_string())] } else { None });
    let p4 = (if (pm > 0) { cons(concat("pmap=", pm.to_string()), p5) } else { p5 });
    let p3 = (if (sp > 0) { cons(concat("spawn=", sp.to_string()), p4) } else { p4 });
    let p2 = (if (jt > 0) { cons(concat("xa-jit-call=", jt.to_string()), p3) } else { p3 });
    let p1 = (if (sx > 0) { cons(concat("sys-exec=", sx.to_string()), p2) } else { p2 });
    if p1.is_none() {
        None
    } else {
        string_join(p1, ", ")
    }
}

/// Emit deduplicated `T = TypeVar("T")` declarations for all generic TypeVar names used in a Python rendering.
pub fn xar_render_py_tvar_names(vs: XarStrlist, acc: XarStrlist) -> String {
    if vs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let tv = head(vs);
        xar_render_py_tvar_names(tail(vs), cons(concat(tv, " = TypeVar(\"", tv, "\")\n"), acc))
    }
}

/// Emit the target-language file header banner (summary stats, effects, JS BigInt note, and Python
/// dataclass/typing imports).
pub fn xar_render_banner(stats: Val, lang: Val) -> Val {
    let df = al_at(stats, 0);
    let st = al_at(stats, 1);
    let ef = al_at(stats, 2);
    let stbl = al_at(stats, 7);
    let has_gen = ((!stbl.is_none()) && stbl.contains_key("__has_generics"));
    let cmt = (if (lang == "py") { "# " } else { "// " });
    let lname = (if (lang == "py") { "python" } else { lang });
    let head_2 = concat(cmt, "[Alien pure view (", lname, ") | ", df.to_string(), " fns, ", st.to_string(), " structs | ", ef.to_string(), " effectful]\n");
    let eff = xar_format_effects(stats);
    let eff_line = (if eff.is_none() { "" } else { concat(cmt, "effects: ", eff, "\n") });
    let int_line = if ((lang == "js") || (lang == "ts")) {
        concat(cmt, "integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;\n", cmt, "mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.\n")
    } else {
        ""
    };
    let py_dc = if ((lang == "py") && (st > 0)) {
        "from __future__ import annotations\nfrom dataclasses import dataclass\n"
    } else {
        ""
    };
    let py_gen = if ((lang == "py") && al_truthy(&(has_gen))) {
        {
            let atv = stbl.get("__all_tvar_names");
            let vs = (if atv.is_none() { None } else { map_keys(atv) });
            concat((if (st > 0) { "" } else { "from __future__ import annotations\n" }), "from typing import Generic, TypeVar\n", xar_render_py_tvar_names(vs, None))
        }
    } else {
        ""
    };
    let py_ann = if ((lang == "py") &&
            (!stbl.is_none()) &&
            (stbl.contains_key("__has_sized_vec") || stbl.contains_key("__has_refine"))) {
        concat((if ((st > 0) || al_truthy(&(has_gen))) { "" } else { "from __future__ import annotations\n" }), "from typing import Annotated\n")
    } else {
        ""
    };
    let py_lit = if ((lang == "py") && (!stbl.is_none()) && stbl.contains_key("__has_sym_lit")) {
        concat(if ((st > 0) || al_truthy(&(has_gen)) || (py_ann.len() > 0)) {
            ""
        } else {
            "from __future__ import annotations\n"
        }, "from typing import Literal\n")
    } else {
        ""
    };
    let py_tr = if ((lang == "py") && (!stbl.is_none()) && stbl.contains_key("__has_trait_decl")) {
        concat(if ((st > 0) || al_truthy(&(has_gen)) || (py_ann.len() > 0) || (py_lit.len() > 0)) {
            ""
        } else {
            "from __future__ import annotations\n"
        }, "from typing import Protocol\n")
    } else {
        ""
    };
    let py_nt = if ((lang == "py") && (!stbl.is_none()) && stbl.contains_key("__has_newtype")) {
        concat(if ((st > 0) ||
                al_truthy(&(has_gen)) ||
                (py_ann.len() > 0) ||
                (py_lit.len() > 0) ||
                (py_tr.len() > 0)) {
            ""
        } else {
            "from __future__ import annotations\n"
        }, "from typing import Any, NewType\n")
    } else {
        ""
    };
    concat(head_2, eff_line, int_line, py_dc, py_gen, py_ann, py_lit, py_tr, py_nt)
}

