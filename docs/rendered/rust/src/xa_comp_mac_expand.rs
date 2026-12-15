// [Alien pure view (rust) | 94 fns, 0 structs | 0 effectful]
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

/// Tests whether a quasiquote-lowered expression is a compile-time constant eligible for `quote` folding.
pub fn xa_qq_const_p(e: Val) -> Val {
    (
        e.is_none() ||
        (
            al_eq(e, true) ||
            (
                numberp(e) ||
                (
                    stringp(e) ||
                    (pairp(e) && (al_eq(head(e), sym("quote")) && (pairp(tail(e)) && tail(tail(e)).is_none())))
                )
            )
        )
    )
}

/// Extracts the runtime datum from a `quote` form or self-evaluating literal during quasiquote folding.
pub fn xa_qq_const_val(e: Val) -> Val {
    if (pairp(e) && al_eq(head(e), sym("quote"))) {
        nth(1, e)
    } else {
        e
    }
}

/// Smart quasiquote list constructor folding constant pairs into `quote` and coalescing into shadow-proof
/// `__xa_b_list` (<=64 args) or `__xa_b_append`.
pub fn xa_qq_mk_cons(a: Val, b: Val) -> Val {
    if (al_truthy(&(xa_qq_const_p(a))) && al_truthy(&(xa_qq_const_p(b)))) {
        vec![sym("quote"), cons(xa_qq_const_val(a), xa_qq_const_val(b))]
    } else if b.is_none() {
        vec![sym("__xa_b_list"), a]
    } else if (pairp(b) && al_eq(head(b), sym("__xa_b_list")) && (xa_list_len(tail(b)) < 64)) {
        cons(sym("__xa_b_list"), cons(a, tail(b)))
    } else if (pairp(b) && al_eq(head(b), sym("__xa_b_list"))) {
        vec![sym("__xa_b_append"), vec![sym("__xa_b_list"), a], b]
    } else if (pairp(b) &&
        al_eq(head(b), sym("__xa_b_append")) &&
        pairp(tail(b)) &&
        pairp(tail(tail(b))) &&
        tail(tail(tail(b))).is_none() &&
        pairp(nth(1, b)) &&
        al_eq(head(nth(1, b)), sym("__xa_b_list"))) {
        if (xa_list_len(tail(nth(1, b))) < 64) {
            vec![sym("__xa_b_append"), cons(sym("__xa_b_list"), cons(a, tail(nth(1, b)))), nth(2, b)]
        } else {
            vec![sym("__xa_b_append"), vec![sym("__xa_b_list"), a], b]
        }
    } else if (pairp(b) && al_eq(head(b), sym("__xa_b_append"))) {
        vec![sym("__xa_b_append"), vec![sym("__xa_b_list"), a], b]
    } else if (pairp(b) &&
        al_eq(head(b), sym("quote")) &&
        pairp(tail(b)) &&
        tail(tail(b)).is_none() &&
        al_truthy(&(xa_asm_proper_list_p(nth(1, b))))) {
        vec![sym("__xa_b_append"), vec![sym("__xa_b_list"), a], b]
    } else {
        vec![sym("__xa_b_cons"), a, b]
    }
}

/// Checks that `quasiquote`, `unquote`, or `unquote-splicing` carries exactly one operand.
pub fn xa_qq_one_arg_p(tl: Val) -> Val {
    (pairp(tl) && tail(tl).is_none())
}

/// Converts a raw vector into a list of its elements for quasiquote lowering.
pub fn xa_qq_vec_to_list(v: Val, i: Val, acc: Val) -> Val {
    if (i < 0) {
        acc
    } else {
        xa_qq_vec_to_list(v, (i - 1), cons(al_vec_ref(v, i), acc))
    }
}

/// Explicit-stack quasiquote element walker for `__xa_vec_lit` templates; handles depth-0 `,@` splicing
/// element-by-element without misinterpreting tail sublists as dotted unquote/quasiquote forms.
pub fn xa_qq_vec_eval(elems: Val, depth: Val, kstk: Val) -> Val {
    if elems.is_none() {
        xa_qq_cont(None, kstk)
    } else {
        let el = head(elems);
        let rest = tail(elems);
        if ((depth == 0) &&
            pairp(el) &&
            symbolp(head(el)) &&
            (string_downcase(head(el).to_string()) == "unquote-splicing")) {
            if xa_qq_one_arg_p(tail(el)).is_none() {
                panic!("{}", "Malformed unquote-splicing: expects 1 argument");
            } else {
                xa_qq_vec_eval(rest, 0, cons(vec![2, nth(1, el)], kstk))
            }
        } else {
            xa_qq_eval(el, depth, cons(vec![5, rest, depth], kstk))
        }
    }
}

/// Explicit-stack quasiquote compiler tracking nesting depth and lowering `,`, `,@`, and `__xa_vec_lit` templates.
pub fn xa_qq_eval(form: Val, depth: Val, kstk: Val) -> Val {
    if vecp(form) {
        xa_qq_vec_eval(xa_qq_vec_to_list(form, (form.len() - 1), None), depth, cons(vec![4, None], kstk))
    } else if pairp(form).is_none() {
        let lit = if (form.is_none() || al_eq(form, true) || numberp(form) || stringp(form)) {
            form
        } else {
            vec![sym("quote"), form]
        };
        xa_qq_cont(lit, kstk)
    } else {
        let hd = head(form);
        let tl = tail(form);
        if (symbolp(hd) && (string_downcase(hd.to_string()) == "__xa_vec_lit")) {
            if xa_asm_proper_list_p(tl).is_none() {
                panic!("{}", "Malformed vector literal");
            } else {
                xa_qq_vec_eval(tl, depth, cons(vec![4, None], kstk))
            }
        } else if (symbolp(hd) && (string_downcase(hd.to_string()) == "unquote")) {
            if xa_qq_one_arg_p(tl).is_none() {
                panic!("{}", "Malformed unquote: expects 1 argument");
            } else if (depth == 0) {
                xa_qq_cont(head(tl), kstk)
            } else {
                xa_qq_eval(head(tl), (depth - 1), cons(vec![3, sym("unquote")], kstk))
            }
        } else if (symbolp(hd) && (string_downcase(hd.to_string()) == "unquote-splicing")) {
            if xa_qq_one_arg_p(tl).is_none() {
                panic!("{}", "Malformed unquote-splicing: expects 1 argument");
            } else if (depth == 0) {
                panic!("{}", "unquote-splicing (,@) only valid inside list quasiquote");
            } else {
                xa_qq_eval(head(tl), (depth - 1), cons(vec![3, sym("unquote-splicing")], kstk))
            }
        } else if (symbolp(hd) && (string_downcase(hd.to_string()) == "quasiquote")) {
            if xa_qq_one_arg_p(tl).is_none() {
                panic!("{}", "Malformed quasiquote: expects 1 argument");
            } else {
                xa_qq_eval(head(tl), (depth + 1), cons(vec![3, sym("quasiquote")], kstk))
            }
        } else if ((depth == 0) &&
            pairp(hd) &&
            symbolp(head(hd)) &&
            (string_downcase(head(hd).to_string()) == "unquote-splicing")) {
            if xa_qq_one_arg_p(tail(hd)).is_none() {
                panic!("{}", "Malformed unquote-splicing: expects 1 argument");
            } else {
                xa_qq_eval(tl, 0, cons(vec![2, nth(1, hd)], kstk))
            }
        } else {
            xa_qq_eval(hd, depth, cons(vec![0, tl, depth], kstk))
        }
    }
}

/// Continuation handler for `xa-qq-eval` assembling folded cons/list/append trees, splice checks, and vector builds.
pub fn xa_qq_cont(val: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 0) {
            xa_qq_eval(nth(1, fr), nth(2, fr), cons(vec![1, val], rem))
        } else if (kind == 1) {
            xa_qq_cont(xa_qq_mk_cons(nth(1, fr), val), rem)
        } else if (kind == 2) {
            let spl = xa_qq_splice_chk(nth(1, fr));
            xa_qq_cont((if val.is_none() { spl } else { vec![sym("__xa_b_append"), spl, val] }), rem)
        } else if (kind == 4) {
            let vres = if al_truthy(&(xa_qq_const_p(val))) {
                cons(sym("__xa_vec_lit"), xa_qq_const_val(val))
            } else {
                vec![sym("__xa_b_apply"), sym("__xa_b_vec"), val]
            };
            xa_qq_cont(vres, rem)
        } else if (kind == 5) {
            xa_qq_vec_eval(nth(1, fr), nth(2, fr), cons(vec![1, val], rem))
        } else {
            xa_qq_cont(xa_qq_mk_cons(vec![sym("quote"), nth(1, fr)], xa_qq_mk_cons(val, None)), rem)
        }
    }
}

/// run-time check of a ,@ operand: one non-allocating pass over the list (xa-std-proper-list-p), same error text as alien-eval
pub fn xa_qq_splice_chk(x: Val) -> Val {
    vec![
        sym("let"),
        vec![vec![sym("__xa_qs"), x]],
        vec![
            sym("if"),
            vec![sym("xa-std-proper-list-p"), sym("__xa_qs")],
            sym("__xa_qs"),
            vec![
                sym("__xa_b_error"),
                vec![
                    sym("__xa_b_cat"),
                    "unquote-splicing: expected proper list, got ",
                    vec![sym("__xa_b_format-sexp"), sym("__xa_qs")]
                ]
            ]
        ]
    ]
}

/// Entry point validating 1-arg `quasiquote` and lowering its template via `xa-qq-eval`.
pub fn xa_qq_expand_args(args: Val) -> Val {
    if xa_qq_one_arg_p(args).is_none() {
        panic!("{}", "Malformed quasiquote: expects 1 argument");
    } else {
        xa_qq_eval(head(args), 0, None)
    }
}

/// Expands a `quasiquote` form, checks sandbox size limits, and recursively macro-expands the lowered AST.
pub fn xa_mac_rw_qq(args: Val, kstk: Val, stbl: Val, gid: Val) -> Val {
    let form = xa_qq_expand_args(args);
    let _sbx = xa_mac_sbx_chk(form, stbl);
    xa_mac_rw_eval(form, kstk, stbl, gid)
}

/// True when `x` is the symbol `map` (case-insensitive).
pub fn xa_mac_sym_is_map_p(x: Val) -> Val {
    (symbolp(x) && ((!x.is_none()) && (string_downcase(x.to_string()) == "map")))
}

/// True when a parameter list (`x`, `(x T ...)`, or dotted rest) binds the name `map`.
pub fn xa_mac_params_bind_map_p(ps: Val) -> Val {
    if ps.is_none() {
        None
    } else if symbolp(ps) {
        xa_mac_sym_is_map_p(ps)
    } else if pairp(ps).is_none() {
        None
    } else if al_truthy(&({
        let p = head(ps);
        al_or(xa_mac_sym_is_map_p(p), || (if pairp(p) { xa_mac_sym_is_map_p(head(p)) } else { None }))
    })) {
        true
    } else {
        xa_mac_params_bind_map_p(tail(ps))
    }
}

/// True when any binding in a `let`/`let*`/`par-let` binding list binds `map`.
pub fn xa_mac_bnds_bind_map_p(bs: Val) -> Val {
    if pairp(bs).is_none() {
        None
    } else if al_truthy(&({
        let b = head(bs);
        (if pairp(b) { xa_mac_sym_is_map_p(xa_mac_bnd_var(b)) } else { None })
    })) {
        true
    } else {
        xa_mac_bnds_bind_map_p(tail(bs))
    }
}

/// True when a `match`/`recv-match` pattern may bind `map` (plain binder or `:map` pun).
pub fn xa_mac_pat_binds_map_p(pat: Val) -> Val {
    (!((xa_sb_has_p("map", xa_mac_pat_syms_avl(vec![pat], None))).is_none()))
}

/// True when any top-level definition in `forms` defines a bare function or global named `map`.
pub fn xa_mac_forms_def_map_p(forms: Val) -> Val {
    if pairp(forms).is_none() {
        None
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            pairp(tail(f)) &&
            al_truthy(&(xa_str_in(string_downcase(head(f).to_string()), "def", "def-", "defun", "defun-local", "defvar"))) &&
            al_truthy(&(xa_mac_sym_is_map_p(xa_def_hdr_name(nth(1, f)))))) {
            true
        } else {
            xa_mac_forms_def_map_p(tail(forms))
        }
    }
}

/// Returns `(stbl' . kstk')`: when `cond-p` holds and `map` is not already shadowed in `stbl`, marks
/// `" ?map_shad"` and pushes a restore frame (`kind 13`) onto `kstk`.
pub fn xa_mac_with_map_shad(cond_p: Val, stbl: Val, kstk: Val) -> Val {
    if (al_truthy(&(cond_p)) && (xa_sb_get_val(" ?map_shad", stbl)).is_none()) {
        cons(xa_avl_put(" ?map_shad", true, stbl), cons(vec![13, stbl], kstk))
    } else {
        cons(stbl, kstk)
    }
}

/// Main explicit-stack macro-expansion evaluator dispatching special forms, `match`, `recv-match`,
/// `par-let`, `->>`, and `map`.
pub fn xa_mac_rw_eval(expr: Val, kstk: Val, stbl: Val, gid: Val) -> Val {
    if pairp(expr).is_none() {
        xa_mac_rw_cont(expr, kstk, stbl, gid)
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if symbolp(hd).is_none() {
            xa_mac_rw_list(expr, kstk, stbl, gid)
        } else {
            let hn = string_downcase(hd.to_string());
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                xa_mac_rw_cont(expr, kstk, stbl, gid)
            } else if ((hn == "let") || (hn == "let*")) {
                xa_mac_rw_let(hd, args, kstk, stbl, gid)
            } else if (hn == "par-let") {
                xa_mac_rw_par_let(args, kstk, stbl, gid)
            } else if (hn == "future") {
                xa_mac_rw_future(args, kstk, stbl, gid)
            } else if (hn == "->>") {
                xa_mac_rw_thread(args, kstk, stbl, gid)
            } else if (hn == "quasiquote") {
                xa_mac_rw_qq(args, kstk, stbl, gid)
            } else if (hn == "unquote") {
                panic!("{}", "Syntax error: unquote outside quasiquote");
            } else if (hn == "unquote-splicing") {
                panic!("{}", "Syntax error: unquote-splicing outside quasiquote");
            } else if (hn == "cond") {
                xa_mac_rw_cond(hd, args, kstk, stbl, gid)
            } else if (hn == "lambda") {
                let lh = xa_parse_lambda_hdr(args);
                let pfx = if al_truthy(&(nth(2, lh))) {
                    vec![hd, nth(0, lh), sym("->"), nth(3, lh)]
                } else {
                    vec![hd, nth(0, lh)]
                };
                let sc = xa_mac_with_map_shad(xa_mac_params_bind_map_p(nth(0, lh)), stbl, cons(vec![1, pfx], kstk));
                xa_mac_rw_list(nth(4, lh), tail(sc), head(sc), gid)
            } else if ((hn == "mv-let") || (hn == "bind")) {
                let nhd = (if (hn == "bind") { sym("mv-let") } else { hd });
                if (pairp(args) && pairp(tail(args)) && al_truthy(&(xa_mac_params_bind_map_p(head(args))))) {
                    xa_mac_rw_eval(nth(1, args), cons(vec![14, nhd, head(args), tail(tail(args))], kstk), stbl, gid)
                } else {
                    xa_mac_rw_list(tail(args), cons(vec![1, vec![nhd, head(args)]], kstk), stbl, gid)
                }
            } else if (hn == "__xa_setq") {
                xa_mac_rw_list(tail(args), cons(vec![1, vec![hd, head(args)]], kstk), stbl, gid)
            } else if (hn == "case") {
                xa_mac_rw_eval(head(args), cons(vec![5, hd, tail(args)], kstk), stbl, gid)
            } else if (hn == "match") {
                xa_mac_rw_eval(head(args), cons(vec![6, tail(args)], kstk), stbl, gid)
            } else if al_truthy(&(xa_str_in(hn, "if-some", "when-some", "if-match", "when-match"))) {
                let bf = xa_mpat_binding_form(hn, args, gid);
                xa_mac_rw_eval(head(bf), kstk, stbl, tail(bf))
            } else if (hn == "recv-match") {
                let parsed = xa_mac_parse_recv_raw(args, None, None, None);
                xa_mac_rw_clauses_mode(xa_mac_recv_to_clauses(parsed), true, cons(vec![9], kstk), stbl, gid)
            } else if ((hn == "map") &&
                al_truthy(&(xa_mac_even_len_p(args))) &&
                (xa_sb_get_val(" ?map_shad", stbl)).is_none()) {
                if args.is_none() {
                    xa_mac_rw_cont(vec![sym("__xa_b_make-map")], kstk, stbl, gid)
                } else {
                    xa_mac_rw_list(args, cons(vec![8], kstk), stbl, gid)
                }
            } else {
                xa_mac_rw_list(args, cons(vec![1, vec![hd]], kstk), stbl, gid)
            }
        }
    }
}

/// Continuation machine for `xa-mac-rw-eval` rebuilding rewritten forms, `__xa_uniq` tags, match trees, and
/// parallel thunks.
pub fn xa_mac_rw_cont(val: Val, kstk: Val, stbl: Val, gid: Val) -> Val {
    if kstk.is_none() {
        cons(val, gid)
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 0) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_mac_rw_cont(reverse(ndone), rem, stbl, gid)
            } else {
                xa_mac_rw_eval(head(todo), cons(vec![0, ndone, tail(todo)], rem), stbl, gid)
            }
        } else if (kind == 1) {
            xa_mac_rw_cont(xa_append_fast(nth(1, fr), val), rem, stbl, gid)
        } else if (kind == 2) {
            let hd = nth(1, fr);
            let tinfo = nth(6, fr);
            let bval = if tinfo.is_none() {
                val
            } else {
                vec![sym("__xa_uniq"), head(tinfo), val, vec![sym("quote"), tail(tinfo)]]
            };
            let ndone = cons(vec![nth(5, fr), bval], nth(2, fr));
            let btodo = nth(3, fr);
            let body = nth(4, fr);
            let is_star = (string_downcase(hd.to_string()) == "let*");
            if btodo.is_none() {
                let sc = xa_mac_with_map_shad(if al_truthy(&(is_star)) {
                    xa_mac_sym_is_map_p(nth(5, fr))
                } else {
                    xa_mac_bnds_bind_map_p(ndone)
                }, stbl, cons(vec![1, vec![hd, reverse(ndone)]], rem));
                xa_mac_rw_list(body, tail(sc), head(sc), gid)
            } else {
                let bn = head(btodo);
                let sc = xa_mac_with_map_shad((if al_truthy(&(is_star)) { xa_mac_sym_is_map_p(nth(5, fr)) } else { None }), stbl, rem);
                xa_mac_rw_eval(nth(1, bn), cons(
                    vec![2, hd, ndone, tail(btodo), body, xa_mac_bnd_var(bn), xa_mac_rw_bnd_type_in(bn, head(sc))],
                    tail(sc)
                ), head(sc), gid)
            }
        } else if (kind == 3) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_mac_rw_cont(reverse(ndone), rem, stbl, gid)
            } else {
                xa_mac_rw_list(head(todo), cons(vec![3, ndone, tail(todo)], rem), stbl, gid)
            }
        } else if (kind == 4) {
            let ncl = cons(nth(3, fr), val);
            let ndone = cons(ncl, nth(1, fr));
            let todo = nth(2, fr);
            let pat_p = xa_nth_safe(4, fr);
            if todo.is_none() {
                xa_mac_rw_cont(reverse(ndone), rem, stbl, gid)
            } else {
                let nxt = head(todo);
                let k1 = cons(vec![4, ndone, tail(todo), head(nxt), pat_p], rem);
                let sc = xa_mac_with_map_shad((if al_truthy(&(pat_p)) { xa_mac_pat_binds_map_p(head(nxt)) } else { None }), stbl, k1);
                xa_mac_rw_list(tail(nxt), tail(sc), head(sc), gid)
            }
        } else if (kind == 5) {
            xa_mac_rw_clauses(nth(2, fr), cons(vec![1, vec![nth(1, fr), val]], rem), stbl, gid)
        } else if (kind == 6) {
            xa_mac_rw_clauses_mode(nth(1, fr), true, cons(vec![7, val], rem), stbl, gid)
        } else if (kind == 7) {
            let mr = xa_mac_expand_match(nth(1, fr), val, stbl, gid);
            xa_mac_rw_cont(head(mr), rem, stbl, tail(mr))
        } else if (kind == 8) {
            xa_mac_rw_cont(xa_mac_build_map_put(val, vec![sym("__xa_b_make-map")]), rem, stbl, gid)
        } else if (kind == 9) {
            let mr = xa_mac_expand_recv_match(val, stbl, gid);
            xa_mac_rw_cont(head(mr), rem, stbl, tail(mr))
        } else if (kind == 10) {
            let form = vec![sym("__xa_future"), vec![sym("lambda"), None, val]];
            let _chk = xa_mac_sbx_chk(form, stbl);
            xa_mac_rw_cont(form, rem, stbl, gid)
        } else if (kind == 11) {
            let ndone = cons(val, nth(1, fr));
            let btodo = nth(2, fr);
            let lhss = nth(3, fr);
            let body = nth(4, fr);
            if btodo.is_none() {
                let sc = xa_mac_with_map_shad(xa_mac_params_bind_map_p(lhss), stbl, cons(vec![12, reverse(lhss), reverse(ndone)], rem));
                xa_mac_rw_list(body, tail(sc), head(sc), gid)
            } else {
                let bn = head(btodo);
                xa_mac_rw_eval(nth(1, bn), cons(vec![11, ndone, tail(btodo), cons(head(bn), lhss), body], rem), stbl, gid)
            }
        } else if (kind == 13) {
            xa_mac_rw_cont(val, rem, nth(1, fr), gid)
        } else if (kind == 14) {
            let sc = xa_mac_with_map_shad(true, stbl, cons(vec![1, vec![nth(1, fr), nth(2, fr), val]], rem));
            xa_mac_rw_list(nth(3, fr), tail(sc), head(sc), gid)
        } else {
            let lhss = nth(1, fr);
            let vals = nth(2, fr);
            if lhss.is_none() {
                let form = cons(sym("let"), cons(None, val));
                let _chk = xa_mac_sbx_chk(form, stbl);
                xa_mac_rw_cont(form, rem, stbl, gid)
            } else {
                let gs = xa_mac_gensym_pfx("__pl_", gid);
                let gsym = head(gs);
                let gid1 = tail(gs);
                let thunks = xa_mac_par_build_thunks(lhss, vals, stbl, None);
                let extbnds = xa_mac_par_build_extracts(lhss, gsym, 0, stbl, None);
                let inner = cons(sym("let"), cons(extbnds, val));
                let form = vec![
                    sym("let"),
                    vec![vec![gsym, vec![sym("__xa_par_run"), cons(sym("__xa_par_vec"), thunks)]]],
                    inner
                ];
                let _chk = xa_mac_sbx_chk(form, stbl);
                xa_mac_rw_cont(form, rem, stbl, gid1)
            }
        }
    }
}

/// Macro-expands any refinement predicate expressions attached to typed `defun` parameters.
pub fn xa_mac_rw_param_preds(ps: Val, stbl: Val, gid: Val, acc: Val) -> Val {
    if ps.is_none() {
        cons(reverse(acc), gid)
    } else {
        let p = head(ps);
        if (pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) {
            let pred = nth(2, p);
            if al_truthy(&(xa_mac_has_match_loop(vec![pred]))) {
                let rw = xa_mac_rw_eval(pred, None, stbl, gid);
                xa_mac_rw_param_preds(tail(ps), stbl, tail(rw), cons(vec![nth(0, p), nth(1, p), head(rw)], acc))
            } else {
                xa_mac_rw_param_preds(tail(ps), stbl, gid, cons(p, acc))
            }
        } else {
            xa_mac_rw_param_preds(tail(ps), stbl, gid, cons(p, acc))
        }
    }
}

/// Macro-expands the parameter and return refinement predicates of the helpers a `struct` / `data` expansion just
/// emitted, the forms of `nacc` ahead of `prev`, as the definition arm does for a written `def`. A field invariant
/// holding a typed `let`, `bind`, `match` or other sugar reached the generated constructor, accessor and updater
/// contracts raw, and `-O2` rejected them ("Malformed let form"). Returns `(forms . gid)`.
pub fn xa_mac_rw_gen_preds(nacc: Val, prev: Val, stbl: Val, gid: Val, racc: Val) -> Val {
    if (al_eq(nacc, prev) || pairp(nacc).is_none()) {
        cons(xa_rev_prepend(racc, nacc), gid)
    } else {
        let r = xa_mac_rw_gen_defun(head(nacc), stbl, gid);
        xa_mac_rw_gen_preds(tail(nacc), prev, stbl, tail(r), cons(head(r), racc))
    }
}

/// One generated helper `(defun hdr params -> ret body)` with its parameter and return predicates macro-expanded under
/// the helper's own type parameters, or the form itself when none needs it. Returns `(form . gid)`.
pub fn xa_mac_rw_gen_defun(f: Val, stbl: Val, gid: Val) -> Val {
    if (
        pairp(f) &&
        (
            symbolp(head(f)) &&
            ((head(f).to_string() == "defun") && (pairp(tail(f)) && pairp(tail(tail(f)))))
        )
    ).is_none() {
        cons(f, gid)
    } else {
        let sig = xa_split_defun_sig(tail(tail(tail(f))));
        let hasret = nth(0, sig);
        if ((xa_mac_params_need_p(nth(2, f))).is_none() &&
            (xa_mac_ret_needs_p(hasret, nth(1, sig))).is_none()) {
            cons(f, gid)
        } else {
            let hdr = nth(1, f);
            let tps = (if pairp(hdr) { nth(2, xa_parse_fn_hdr(hdr, "Function error")) } else { None });
            let fnstbl = if pairp(hdr) {
                xa_avl_put("__fn_tparams", xa_str_list_to_avl(tps, None), stbl)
            } else {
                stbl
            };
            let rwp = xa_mac_rw_param_preds(nth(2, f), fnstbl, gid, None);
            let rwr = xa_mac_rw_ret_pred(hasret, nth(1, sig), fnstbl, tail(rwp));
            let withcap = (if al_truthy(&(nth(2, sig))) { cons(nth(3, sig), nth(4, sig)) } else { nth(4, sig) });
            let nrest = (if al_truthy(&(hasret)) { cons(sym("->"), cons(head(rwr), withcap)) } else { withcap });
            cons(cons(head(f), cons(hdr, cons(head(rwp), nrest))), tail(rwr))
        }
    }
}

/// Macro-expands an optional return-type refinement predicate while leaving plain/generic return types untouched.
pub fn xa_mac_rw_ret_pred(hasret: Val, rawret: Val, stbl: Val, gid: Val) -> Val {
    if hasret.is_none() {
        cons(rawret, gid)
    } else {
        let fntp = if stbl.is_none() {
            None
        } else {
            {
                let h = xa_avl_get("__fn_tparams", stbl);
                if h.is_none() {
                    None
                } else {
                    tail(h)
                }
            }
        };
        let sp = xa_split_ret_refinement_tp(rawret, stbl, None, fntp);
        if tail(sp).is_none() {
            cons(rawret, gid)
        } else if al_truthy(&(xa_mac_has_match_loop(vec![tail(sp)]))) {
            let rw = xa_mac_rw_eval(tail(sp), None, stbl, gid);
            cons(vec![head(sp), head(rw)], tail(rw))
        } else {
            cons(rawret, gid)
        }
    }
}

/// Adds the names bound by a parameter list (bare symbols and `(name T ...)` entries) to an AVL set.
pub fn xa_mac_param_names_avl(ps: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        if (symbolp(ps) && (!ps.is_none())) {
            xa_avl_put(string_downcase(ps.to_string()), true, acc)
        } else {
            acc
        }
    } else {
        let p = head(ps);
        xa_mac_param_names_avl(tail(ps), (if (symbolp(p) && (!p.is_none())) { xa_avl_put(string_downcase(p.to_string()), true, acc) } else { (if (pairp(p) && symbolp(head(p)) && (!head(p).is_none())) { xa_avl_put(string_downcase(head(p).to_string()), true, acc) } else { acc }) }))
    }
}

/// Adds the binder names of a `let`/`let*`/`par-let` binding list (plain or typed binders) to an AVL set.
pub fn xa_mac_bnd_names_avl(bnds: Val, acc: Val) -> Val {
    if pairp(bnds).is_none() {
        acc
    } else {
        let b = head(bnds);
        let v = (if symbolp(b) { b } else { (if pairp(b) { xa_mac_bnd_var(b) } else { None }) });
        xa_mac_bnd_names_avl(tail(bnds), if (symbolp(v) && (!v.is_none())) {
            xa_avl_put(string_downcase(v.to_string()), true, acc)
        } else {
            acc
        })
    }
}

/// Adds every symbol of a pattern (any of them may be a pattern variable, including `:kw` puns) to an AVL set.
pub fn xa_mac_pat_syms_avl(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let p = head(stk);
        if pairp(p) {
            xa_mac_pat_syms_avl(cons(head(p), cons(tail(p), tail(stk))), acc)
        } else if (symbolp(p) && (!p.is_none())) {
            let s = string_downcase(p.to_string());
            let acc1 = xa_avl_put(s, true, acc);
            let acc2 = if ((s.len() >= 2) && (al_at(s, 0) == 58)) {
                xa_avl_put(
                    (&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                    true,
                    acc1
                )
            } else {
                acc1
            };
            xa_mac_pat_syms_avl(tail(stk), acc2)
        } else {
            xa_mac_pat_syms_avl(tail(stk), acc)
        }
    }
}

/// Adds the pattern symbols of every `match`/`recv-match` clause to an AVL set.
pub fn xa_mac_cls_pat_syms_avl(cls: Val, acc: Val) -> Val {
    if pairp(cls).is_none() {
        acc
    } else if pairp(head(cls)) {
        xa_mac_cls_pat_syms_avl(tail(cls), xa_mac_pat_syms_avl(vec![head(head(cls))], acc))
    } else {
        xa_mac_cls_pat_syms_avl(tail(cls), acc)
    }
}

/// Explicit-stack scan collecting every name a definition body may rebind or assign: let/lambda/bind binders,
/// nested definition names and parameters, match/recv-match pattern symbols, and setq/defvar targets.
pub fn xa_mac_body_binders(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if pairp(e).is_none() {
            xa_mac_body_binders(rem, acc)
        } else {
            let hd = head(e);
            let args = tail(e);
            let hn = (if (symbolp(hd) && (!hd.is_none())) { string_downcase(hd.to_string()) } else { "" });
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                xa_mac_body_binders(rem, acc)
            } else {
                let nacc = (if pairp(args).is_none() { acc } else { (if ((hn == "let") || (hn == "let*") || (hn == "par-let")) { xa_mac_bnd_names_avl(head(args), acc) } else { (if ((hn == "lambda") || (hn == "mv-let") || (hn == "bind")) { xa_mac_param_names_avl(head(args), acc) } else { (if ((hn == "def") ||
                    (hn == "defun") ||
                    (hn == "def-") ||
                    (hn == "defun-local") ||
                    (hn == "defmacro")) { xa_mac_param_names_avl((if pairp(tail(args)) { nth(1, args) } else { None }), xa_mac_param_names_avl(vec![head(args)], acc)) } else { (if ((hn == "setq") || (hn == "__xa_setq") || (hn == "defvar")) { xa_mac_param_names_avl(vec![head(args)], acc) } else { (if ((hn == "if-some") ||
                    (hn == "when-some") ||
                    (hn == "if-match") ||
                    (hn == "when-match") ||
                    (hn == "for") ||
                    (hn == "dotimes") ||
                    (hn == "dolist")) { xa_mac_pat_syms_avl(vec![head(args)], acc) } else { (if (hn == "match") { xa_mac_cls_pat_syms_avl(tail(args), acc) } else { (if (hn == "recv-match") { xa_mac_cls_pat_syms_avl(args, acc) } else { acc }) }) }) }) }) }) }) });
                xa_mac_body_binders(xa_ffi_push_any(e, rem), nacc)
            }
        }
    }
}

/// Collects `name -> raw type` for the typed parameters `(name T ...)` that the body never rebinds.
pub fn xa_mac_typed_params(params: Val, rebound: Val, acc: Val) -> Val {
    if pairp(params).is_none() {
        acc
    } else {
        let p = head(params);
        let nacc = if (pairp(p) &&
                symbolp(head(p)) &&
                (!head(p).is_none()) &&
                pairp(tail(p)) &&
                (xa_sb_has_p(string_downcase(head(p).to_string()), rebound)).is_none()) {
            xa_avl_put(string_downcase(head(p).to_string()), nth(1, p), acc)
        } else {
            acc
        };
        xa_mac_typed_params(tail(params), rebound, nacc)
    }
}

/// Scopes a definition body's macro table with typed parameters that are never rebound. Untyped definitions
/// cannot contribute an ADT type argument, so they do not need a whole-body binder scan.
pub fn xa_mac_def_scope_stbl(params: Val, body: Val, stbl: Val) -> Val {
    let typed = xa_mac_typed_params(params, None, None);
    let scoped = if typed.is_none() {
        None
    } else {
        {
            let rebound = xa_mac_body_binders(body, None);
            if rebound.is_none() {
                typed
            } else {
                xa_mac_typed_params(params, rebound, None)
            }
        }
    };
    xa_avl_put(" ?mtparams", scoped, stbl)
}

/// Count only the new output spine cells and their forms. Its unchanged suffix is already counted.
pub fn xa_mac_top_count_new(acc: Val, prev: Val, cnt: Val, lim: Val) -> Val {
    if (cnt > lim) {
        panic!("{}", "Sandbox error: expanded expression too large");
    } else if al_eq(acc, prev) {
        cnt
    } else {
        xa_mac_top_count_new(tail(acc), prev, xa_mac_count_nodes_spine(head(acc), None, (cnt + 1), lim), lim)
    }
}

/// Scopes `stbl` with `__fn_tparams` when a `__xa_mod_top` form wraps a generic `def`/`defun`, so `let` binder
/// validation inside module-scoped generics sees the function's type parameters.
pub fn xa_mac_mod_top_stbl(inner: Val, stbl: Val) -> Val {
    if (pairp(inner) &&
        symbolp(head(inner)) &&
        pairp(tail(inner)) &&
        pairp(nth(1, inner)) &&
        al_truthy(&(xa_str_in(string_downcase(head(inner).to_string()), "def", "def-", "defun", "defun-local")))) {
        let hi = xa_parse_fn_hdr(nth(1, inner), "Function error");
        xa_avl_put("__fn_tparams", xa_str_list_to_avl(nth(2, hi), None), stbl)
    } else {
        stbl
    }
}

/// Check the size of newly emitted forms before expanding the next top-level form.
pub fn xa_mac_top_next(forms: Val, stbl: Val, gid: Val, acc: Val, prev: Val, lim: Val, cnt: Val) -> Val {
    let n = (if lim.is_none() { cnt } else { xa_mac_top_count_new(acc, prev, cnt, lim) });
    xa_mac_expand_top_counted(forms, stbl, gid, acc, lim, n)
}

/// Iterate the top-level expansion, retaining the sandbox node count across steps.
pub fn xa_mac_expand_top_counted(forms: Val, stbl: Val, gid: Val, acc: Val, lim: Val, cnt: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (pairp(f) && symbolp(head(f))) {
            let hn = head(f).to_string();
            if al_truthy(&(xa_nt_carrier_p(f))) {
                let r = xa_mac_rw_gen_preds(xa_nt_expand_decl(f, stbl, acc), acc, stbl, gid, None);
                xa_mac_top_next(rem, stbl, tail(r), head(r), acc, lim, cnt)
            } else if ((hn == "defstruct") || (hn == "struct")) {
                let r = xa_mac_rw_gen_preds(xa_mac_expand_defstruct(f, stbl, acc), acc, stbl, gid, None);
                xa_mac_top_next(rem, stbl, tail(r), head(r), acc, lim, cnt)
            } else if (hn == "data") {
                let r = xa_mac_rw_gen_preds(xa_mac_expand_data(f, stbl, acc), acc, stbl, gid, None);
                xa_mac_top_next(rem, stbl, tail(r), head(r), acc, lim, cnt)
            } else if ((hn == "export") ||
                (hn == "extern-c") ||
                (hn == "export-c") ||
                (hn == "__xa_mod_priv_meta") ||
                (hn == "__xa_struct_meta") ||
                (hn == "__xa_data_meta") ||
                (hn == "__xa_type_meta") ||
                (hn == "__xa_newtype_meta")) {
                xa_mac_top_next(rem, stbl, gid, cons(f, acc), acc, lim, cnt)
            } else if (hn == "__xa_mod_top") {
                let inner = nth(2, f);
                if xa_mac_has_match_loop(vec![inner]).is_none() {
                    xa_mac_top_next(rem, stbl, gid, cons(f, acc), acc, lim, cnt)
                } else {
                    let rw = xa_mac_rw_eval(inner, None, xa_mac_mod_top_stbl(inner, stbl), gid);
                    xa_mac_top_next(rem, stbl, tail(rw), cons(vec![sym("__xa_mod_top"), nth(1, f), head(rw)], acc), acc, lim, cnt)
                }
            } else if ((hn == "defun") || (hn == "defun-local") || (hn == "def") || (hn == "def-")) {
                let normhd = (if ((hn == "def") || (hn == "defun")) { sym("defun") } else { sym("defun-local") });
                let hdr = nth(1, f);
                let fnstbl = if pairp(hdr) {
                    {
                        let hi = xa_parse_fn_hdr(hdr, "Function error");
                        xa_avl_put("__fn_tparams", xa_str_list_to_avl(nth(2, hi), None), stbl)
                    }
                } else {
                    stbl
                };
                let sig = xa_split_defun_sig(tail(tail(tail(f))));
                let hasret = nth(0, sig);
                let rawret = nth(1, sig);
                let hascap = nth(2, sig);
                let rawcap = nth(3, sig);
                let body = nth(4, sig);
                let body_needs = xa_mac_has_match_loop(body);
                if (body_needs.is_none() &&
                    (xa_mac_params_need_p(nth(2, f))).is_none() &&
                    (xa_mac_ret_needs_p(hasret, rawret)).is_none()) {
                    let nf = (if ((hn == "def") || (hn == "def-")) { cons(normhd, tail(f)) } else { f });
                    xa_mac_top_next(rem, stbl, gid, cons(nf, acc), acc, lim, cnt)
                } else {
                    let rwp = xa_mac_rw_param_preds(nth(2, f), fnstbl, gid, None);
                    let rwr = xa_mac_rw_ret_pred(hasret, rawret, fnstbl, tail(rwp));
                    let body_stbl = {
                        let s0 = xa_mac_def_scope_stbl(nth(2, f), body, fnstbl);
                        if (al_truthy(&(xa_mac_params_bind_map_p(nth(2, f)))) &&
                            (xa_sb_get_val(" ?map_shad", s0)).is_none()) {
                            xa_avl_put(" ?map_shad", true, s0)
                        } else {
                            s0
                        }
                    };
                    let rw = if al_truthy(&(body_needs)) {
                        xa_mac_rw_list(body, None, body_stbl, tail(rwr))
                    } else {
                        cons(body, tail(rwr))
                    };
                    let withcap = (if al_truthy(&(hascap)) { cons(rawcap, head(rw)) } else { head(rw) });
                    let nrest = (if al_truthy(&(hasret)) { cons(sym("->"), cons(head(rwr), withcap)) } else { withcap });
                    let nf = cons(normhd, cons(hdr, cons(head(rwp), nrest)));
                    xa_mac_top_next(rem, stbl, tail(rw), cons(nf, acc), acc, lim, cnt)
                }
            } else if xa_mac_has_match_loop(vec![f]).is_none() {
                xa_mac_top_next(rem, stbl, gid, cons(f, acc), acc, lim, cnt)
            } else {
                let rw = xa_mac_rw_eval(f, None, stbl, gid);
                xa_mac_top_next(rem, stbl, tail(rw), cons(head(rw), acc), acc, lim, cnt)
            }
        } else if xa_mac_has_match_loop(vec![f]).is_none() {
            xa_mac_top_next(rem, stbl, gid, cons(f, acc), acc, lim, cnt)
        } else {
            let rw = xa_mac_rw_eval(f, None, stbl, gid);
            xa_mac_top_next(rem, stbl, tail(rw), cons(head(rw), acc), acc, lim, cnt)
        }
    }
}

/// Lower top-level sugar and enforce the same size bound after each step, without rescanning prior output.
pub fn xa_mac_expand_top_loop(forms: Val, stbl: Val, gid: Val, acc: Val) -> Val {
    let stbl1 = if (al_truthy(&(xa_mac_forms_def_map_p(forms))) && (xa_sb_get_val(" ?map_shad", stbl)).is_none()) {
        xa_avl_put(" ?map_shad", true, stbl)
    } else {
        stbl
    };
    let hit = xa_avl_get("__sbx_nodelim", stbl1);
    let lim = tail(hit);
    let cnt = (if hit.is_none() { 0 } else { xa_mac_count_nodes_spine(acc, None, 0, lim) });
    if (al_truthy(&(hit)) && (cnt > lim)) {
        panic!("{}", "Sandbox error: expanded expression too large");
    } else {
        xa_mac_expand_top_counted(forms, stbl1, gid, acc, lim, cnt)
    }
}

/// Whitelist of compiler-synthesized `__xa_*` internal ops forbidden in raw user source code.
pub fn xa_internal_op_name_p(hn: Val) -> Val {
    xa_str_in(
        hn,
        "__xa_raw_f64_struct",
        "__xa_raw_f64_ref",
        "__xa_raw_i64_struct",
        "__xa_raw_i64_ref",
        "__xa_raw_f64_struct_p",
        "__xa_raw_i64_struct_p",
        "__xa_plain_vec_p",
        "__xa_lam_ret",
        "__xa_recv_stash_take",
        "__xa_recv_stash_put",
        "__xa_recv_deadline",
        "__xa_recv_mbox_raw",
        "__xa_uniq",
        "__xa_while",
        "__xa_setq",
        "__xa_str_range_to_sym",
        "__xa_map_get_str_range",
        "__xa_mod_priv_meta",
        "__xa_mod_meta",
        "__xa_mod_top",
        "__xa_contract_fail",
        "__xa_contract_nonnegative",
        "__xa_contract_assert",
        "__xa_contract_check",
        "__xa_str_range_eq",
        "__xa_str_range_to_str",
        "__xa_slice_chk",
        "__xa_struct_meta",
        "__xa_data_meta",
        "__xa_type_meta",
        "__xa_par_run",
        "__xa_future",
        "__xa_par_vec",
        "__xa_par_ref",
        "__xa_ffi_cb",
        "__xa_ntbase",
        "__xa_ntu",
        "__xa_ntb",
        "__xa_ntwrap",
        "__xa_ntunwrap",
        "__xa_newtype_meta"
    )
}

/// Tests whether an identifier uses the `__xa_licm_` prefix exempted for compiler-hoisted LICM bindings.
pub fn xa_chk_licm_pfx_p(s: Val) -> Val {
    (
        (s.len() >= 10) &&
        (
            (al_at(s, 0) == 95) &&
            (
                (al_at(s, 1) == 95) &&
                ((&string_downcase(s)[0..10] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_licm_")
            )
        )
    )
}

/// Tests whether an identifier starts with the reserved `xa-std-` embedded-stdlib prefix (case-insensitive).
pub fn xa_chk_std_bind_p(s: Val) -> Val {
    if (s.len() >= 7) {
        if al_truthy(&({
                let c0 = al_at(s, 0);
                ((c0 == 120) || (c0 == 88))
            })) {
            ((&string_downcase(s)[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa-std-")
        } else {
            None
        }
    } else {
        None
    }
}

/// Rejects local binders naming reserved `__xa_*` compiler internals, `quote`, or `xa-std-*` stdlib hooks.
pub fn xa_chk_bad_local_bind_p(s: Val, allow_licm: Val) -> Val {
    al_or(xa_chk_bad_bind_p(s, allow_licm), || xa_chk_std_bind_p(s))
}

/// Rejects binding `quote`, `__xa_vec_lit`, internal compiler ops, or reserved `__xa_` names (optionally
/// allowing `__xa_licm_` while also rejecting `xa-std-*` local binders when `allow-licm` is true).
pub fn xa_chk_bad_bind_p(s: Val, allow_licm: Val) -> Val {
    let n = s.len();
    if (n < 5) {
        None
    } else {
        let c0 = al_at(s, 0);
        if (c0 == 95) {
            if (al_at(s, 1) == 95) {
                let low = string_downcase(s);
                if (low == "__xa_vec_lit") {
                    true
                } else if al_truthy(&(xa_internal_op_name_p(low))) {
                    true
                } else if ((&low[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_") {
                    if al_truthy(&(allow_licm)) {
                        xa_chk_licm_pfx_p(low).is_none()
                    } else {
                        true
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else if (al_truthy(&(allow_licm)) && ((c0 == 120) || (c0 == 88)) && (n >= 7)) {
            ((&string_downcase(s)[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa-std-")
        } else if ((n == 5) && ((c0 == 113) || (c0 == 81))) {
            (string_downcase(s) == "quote")
        } else {
            None
        }
    }
}

/// Rejects value-position references to internal compiler ops or reserved `__xa_` symbols outside LICM temps.
pub fn xa_chk_bad_val_sym_p(s: Val) -> Val {
    if ((s.len() >= 5) && (al_at(s, 0) == 95) && (al_at(s, 1) == 95)) {
        let low = string_downcase(s);
        if ((low == "__xa_vec_lit") || al_truthy(&(xa_internal_op_name_p(low)))) {
            true
        } else {
            (
                ((&low[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_") &&
                xa_chk_licm_pfx_p(low).is_none()
            )
        }
    } else {
        None
    }
}

/// Recognizes unshadowable control/effectful builtins that module macro templates shield via `__xa_b_*`
/// aliases (`error` plus every non-internal capability-bearing builtin in `xa-op-required-cap`).
pub fn xa_mtp_shielded_bi_p(nm: Val) -> Val {
    (
        (nm == "error") ||
        (
            (!((nm.len() >= 5) &&
                ((&nm[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_"))) &&
            (!xa_op_required_cap(nm).is_none())
        )
    )
}

/// Rejects call-head uses of internal compiler ops or reserved `__xa_` symbols (allowing reader-generated
/// `__xa_vec_lit`, shielded hygienic macro builtin aliases, and stash hooks only in trusted evaluator builds).
pub fn xa_chk_bad_op_head_opts(s: Val, allow_stash: Val) -> Val {
    if ((s.len() >= 5) && (al_at(s, 0) == 95) && (al_at(s, 1) == 95)) {
        let low = string_downcase(s);
        if (al_truthy(&(allow_stash)) &&
            ((low == "__xa_recv_stash_take") || (low == "__xa_recv_stash_put"))) {
            None
        } else if al_truthy(&(xa_internal_op_name_p(low))) {
            true
        } else if (low == "__xa_vec_lit") {
            None
        } else if ((low.len() > 7) &&
            ((&low[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_b_") &&
            al_truthy(&(xa_mtp_shielded_bi_p((&low[7..low.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))) {
            None
        } else {
            ((&low[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_")
        }
    } else {
        None
    }
}

/// Pushes expressions tagged with top-level flag onto the internal-op preflight validation stack.
pub fn xa_chk_push_exprs(xs: Val, istop: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else if pairp(xs) {
        xa_chk_push_exprs(tail(xs), istop, cons(cons(head(xs), istop), acc))
    } else {
        cons(cons(xs, istop), acc)
    }
}

/// Pushes all elements of a proper expression list onto the validation worklist, rejecting dotted tails.
pub fn xa_chk_push_proper_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else if pairp(xs) {
        xa_chk_push_proper_list(tail(xs), cons(head(xs), acc))
    } else {
        panic!("{}", "Malformed expression: improper argument list");
    }
}

/// Pushes expressions of a proper list tagged with top-level flag onto the validation stack, rejecting dotted tails.
pub fn xa_chk_push_proper_exprs(xs: Val, istop: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else if pairp(xs) {
        xa_chk_push_proper_exprs(tail(xs), istop, cons(cons(head(xs), istop), acc))
    } else {
        panic!("{}", "Malformed expression: improper argument list");
    }
}

/// Explicit-stack check ensuring struct/data/type declarations contain no forbidden internal compiler symbols. A
/// `#(...)` vector literal in a refinement predicate (the `__xa_vec_lit` form, or a vector object from the daemon's
/// reader) has only its elements checked: data, and the holes of a quasiquoted template.
pub fn xa_chk_decl_loop(dstk: Val) -> Val {
    if dstk.is_none() {
        true
    } else {
        let d = head(dstk);
        let rem = tail(dstk);
        if symbolp(d) {
            let dn = d.to_string();
            if al_truthy(&(xa_chk_bad_bind_p(dn, None))) {
                panic!("{}", concat("Forbidden internal compiler op in user code: ", dn));
            } else {
                xa_chk_decl_loop(rem)
            }
        } else if al_truthy(&(xa_sym_type_quote_p(d))) {
            xa_chk_decl_loop(rem)
        } else if (pairp(d) && symbolp(head(d)) && (head(d).to_string() == "__xa_vec_lit")) {
            xa_chk_decl_loop(xa_ffi_push_any(tail(d), rem))
        } else if vecp(d) {
            xa_chk_decl_loop(xa_append_fast(xa_qq_vec_to_list(d, (d.len() - 1), None), rem))
        } else if pairp(d) {
            xa_chk_decl_loop(xa_ffi_push_any(d, rem))
        } else {
            xa_chk_decl_loop(rem)
        }
    }
}

/// Validates `let`/`let*`/`par-let` binding names and type specs against reserved internal ops while
/// queueing RHS expressions.
pub fn xa_chk_let_bnds(bnds: Val, acc: Val) -> Val {
    if bnds.is_none() {
        acc
    } else if pairp(bnds).is_none() {
        cons(cons(bnds, None), acc)
    } else {
        let b = head(bnds);
        if pairp(b) {
            let v = head(b);
            let _ok = (if symbolp(v) { if al_truthy(&(xa_chk_bad_local_bind_p(v.to_string(), true))) {
                panic!("{}", concat("Forbidden internal compiler op in user code: ", v.to_string()))
            } else {
                true
            } } else { (if pairp(v) { {
                let vn = head(v);
                if symbolp(vn) {
                    let _vok = if al_truthy(&(xa_chk_bad_local_bind_p(vn.to_string(), true))) {
                        panic!("{}", concat("Forbidden internal compiler op in user code: ", vn.to_string()))
                    } else {
                        true
                    };
                    xa_chk_decl_loop(xa_ffi_push_any(tail(v), None))
                } else {
                    xa_chk_decl_loop(vec![v])
                }
            } } else { true }) });
            xa_chk_let_bnds(tail(bnds), xa_chk_push_exprs(tail(b), None, acc))
        } else {
            let _ok = if (symbolp(b) && al_truthy(&(xa_chk_bad_local_bind_p(b.to_string(), true)))) {
                panic!("{}", concat("Forbidden internal compiler op in user code: ", b.to_string()))
            } else {
                true
            };
            xa_chk_let_bnds(tail(bnds), acc)
        }
    }
}

/// Queues all test and body subexpressions of `cond` clauses for internal-op and shape validation.
pub fn xa_chk_cond_cls(cls: Val, acc: Val) -> Val {
    if cls.is_none() {
        acc
    } else if pairp(cls).is_none() {
        cons(cons(cls, None), acc)
    } else {
        let cl = head(cls);
        if pairp(cl) {
            xa_chk_cond_cls(tail(cls), xa_chk_push_exprs(cl, None, acc))
        } else {
            xa_chk_cond_cls(tail(cls), cons(cons(cl, None), acc))
        }
    }
}

/// Queues `case` clause bodies for validation while skipping literal datum key lists.
pub fn xa_chk_case_cls(cls: Val, acc: Val) -> Val {
    if cls.is_none() {
        acc
    } else if pairp(cls).is_none() {
        cons(cons(cls, None), acc)
    } else {
        let cl = head(cls);
        if pairp(cl) {
            xa_chk_case_cls(tail(cls), xa_chk_push_exprs(tail(cl), None, acc))
        } else {
            xa_chk_case_cls(tail(cls), cons(cons(cl, None), acc))
        }
    }
}

/// Explicit-stack validator rejecting forbidden `__xa_*` binders or op heads inside `match`/`recv-match` patterns.
pub fn xa_chk_pat_loop(pstk: Val) -> Val {
    if pstk.is_none() {
        true
    } else {
        let p = head(pstk);
        let rem = tail(pstk);
        if symbolp(p) {
            let pn = p.to_string();
            if al_truthy(&(xa_chk_bad_local_bind_p(pn, None))) {
                panic!("{}", concat("Forbidden internal compiler op in user code: ", pn));
            } else {
                xa_chk_pat_loop(rem)
            }
        } else if pairp(p).is_none() {
            xa_chk_pat_loop(rem)
        } else {
            let hd = head(p);
            if symbolp(hd) {
                let hn = string_downcase(hd.to_string());
                if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                    xa_chk_pat_loop(rem)
                } else if al_truthy(&(xa_chk_bad_bind_p(hn, None))) {
                    panic!("{}", concat("Forbidden internal compiler op in user code: ", hd.to_string()));
                } else {
                    xa_chk_pat_loop(xa_ffi_push_any(tail(p), rem))
                }
            } else {
                xa_chk_pat_loop(xa_ffi_push_any(p, rem))
            }
        }
    }
}

/// Validates patterns and queues guard/body expressions for every clause of a `match` form.
pub fn xa_chk_match_cls(cls: Val, acc: Val) -> Val {
    if cls.is_none() {
        acc
    } else if pairp(cls).is_none() {
        cons(cons(cls, None), acc)
    } else {
        let cl = head(cls);
        if pairp(cl) {
            let _pok = xa_chk_pat_loop(vec![head(cl)]);
            xa_chk_match_cls(tail(cls), xa_chk_push_exprs(tail(cl), None, acc))
        } else {
            xa_chk_match_cls(tail(cls), cons(cons(cl, None), acc))
        }
    }
}

/// Validates `recv-match` patterns, `:when` guards, bodies, and `:after` timeout clauses against internal compiler ops.
pub fn xa_chk_recv_cls(cls: Val, acc: Val) -> Val {
    if cls.is_none() {
        acc
    } else if pairp(cls).is_none() {
        cons(cons(cls, None), acc)
    } else {
        let cl = head(cls);
        if pairp(cl).is_none() {
            xa_chk_recv_cls(tail(cls), cons(cons(cl, None), acc))
        } else {
            let pat = head(cl);
            if (pairp(pat) && symbolp(head(pat)) && (string_downcase(head(pat).to_string()) == ":after")) {
                xa_chk_recv_cls(tail(cls), xa_chk_push_exprs(tail(cl), None, xa_chk_push_exprs(tail(pat), None, acc)))
            } else {
                let _pok = xa_chk_pat_loop(vec![pat]);
                let rest = tail(cl);
                let exprs = if (pairp(rest) && symbolp(head(rest)) && (string_downcase(head(rest).to_string()) == ":when")) {
                    tail(rest)
                } else {
                    rest
                };
                xa_chk_recv_cls(tail(cls), xa_chk_push_exprs(exprs, None, acc))
            }
        }
    }
}

/// Validates symbol elements as non-internal binders and queues any compound elements for expression checking.
pub fn xa_chk_syms_or_exprs(xs: Val, allow_licm: Val, rem: Val) -> Val {
    if xs.is_none() {
        rem
    } else if pairp(xs).is_none() {
        if symbolp(xs) {
            if al_truthy(&(xa_chk_bad_local_bind_p(xs.to_string(), allow_licm))) {
                panic!("{}", concat("Forbidden internal compiler op in user code: ", xs.to_string()));
            } else {
                rem
            }
        } else {
            cons(cons(xs, None), rem)
        }
    } else {
        let x = head(xs);
        if symbolp(x) {
            if al_truthy(&(xa_chk_bad_local_bind_p(x.to_string(), allow_licm))) {
                panic!("{}", concat("Forbidden internal compiler op in user code: ", x.to_string()));
            } else {
                xa_chk_syms_or_exprs(tail(xs), allow_licm, rem)
            }
        } else {
            xa_chk_syms_or_exprs(tail(xs), allow_licm, cons(cons(x, None), rem))
        }
    }
}

/// Checks whether a `defun` parameter list consists exclusively of symbols or `(name type ...)` specs
/// (an inline refinement spec `(x i64 (> x 0))` included), so parameter and `&rest` validation still runs
/// on a signature whose earlier parameters carry refinements.
pub fn xa_chk_param_list_p(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if pairp(ps).is_none() {
        None
    } else {
        let p = head(ps);
        if symbolp(p) {
            xa_chk_param_list_p(tail(ps))
        } else if (pairp(p) && symbolp(head(p)) && al_truthy(&(xa_asm_proper_list_p(p))) && pairp(tail(p))) {
            xa_chk_param_list_p(tail(ps))
        } else {
            None
        }
    }
}

/// Recognizes the `&rest` variadic marker in a `defun`/`lambda` parameter list. Every reader and
/// `string-to-symbol` fold ASCII case on interning, so `&REST` and `|&Rest|` are this very symbol and one
/// identity test replaces the per-symbol string copies the whole-program `&rest` scans used to pay.
pub fn xa_rest_marker_p(p: Val) -> Val {
    al_eq(p, sym("&rest"))
}

/// Returns the 0-based position of the `&rest` marker in a parameter list (names or specs), or `-1`.
pub fn xa_rest_marker_idx(ps: Val, i: Val) -> Val {
    if pairp(ps).is_none() {
        -1
    } else if al_truthy(&(xa_rest_marker_p(head(ps)))) {
        i
    } else {
        xa_rest_marker_idx(tail(ps), (i + 1))
    }
}

/// Tests whether a raw `&rest` annotation denotes a list type (`list` or `(list T)`); a missing annotation
/// stays gradual and is accepted.
pub fn xa_rest_list_type_p(rawt: Val) -> Val {
    if rawt.is_none() {
        true
    } else if symbolp(rawt) {
        (string_downcase(rawt.to_string()) == "list")
    } else if (pairp(rawt) && symbolp(head(rawt))) {
        (string_downcase(head(rawt).to_string()) == "list")
    } else {
        None
    }
}

/// Validates a `&rest` annotation that has already been through type-alias expansion: a list type is
/// required and `!unique` is rejected.
pub fn xa_chk_rest_type(rawt: Val) -> Val {
    if al_truthy(&(xa_type_is_unique_p(rawt))) {
        panic!("{}", "Type error: &rest parameter cannot be unique");
    } else if al_truthy(&(xa_bor_type_p(rawt))) {
        panic!("{}", xa_bor_pos_msg());
    } else if al_truthy(&(xa_rest_list_type_p(rawt))) {
        true
    } else {
        panic!("{}", "Type error: &rest parameter annotation must be a list type");
    }
}

/// Validates the raw annotation of the rest parameter following a `&rest` marker, if any.
pub fn xa_chk_rest_tail_type(rest: Val) -> Val {
    if (pairp(rest) && pairp(head(rest)) && pairp(tail(head(rest)))) {
        xa_chk_rest_type(nth(1, head(rest)))
    } else {
        true
    }
}

/// Validates the shape of a parameter list after `&rest`: exactly one rest parameter, bare or `(name T)`,
/// and never `!unique` (the list-type requirement is enforced after type-alias expansion).
pub fn xa_chk_rest_tail(rest: Val) -> Val {
    if pairp(rest).is_none() {
        panic!("{}", "Type error: &rest must be followed by a rest parameter");
    } else if (!tail(rest).is_none()) {
        panic!("{}", "Type error: no parameters may follow &rest");
    } else if symbolp(head(rest)) {
        if al_truthy(&(xa_chk_bad_local_bind_p(head(rest).to_string(), None))) {
            panic!("{}", concat("Forbidden internal compiler op in user code: ", head(rest).to_string()));
        } else {
            true
        }
    } else if (pairp(head(rest)) &&
        al_truthy(&(xa_asm_proper_list_p(head(rest)))) &&
        symbolp(head(head(rest))) &&
        pairp(tail(head(rest))) &&
        tail(tail(head(rest))).is_none()) {
        if al_truthy(&(xa_chk_bad_local_bind_p(head(head(rest)).to_string(), None))) {
            panic!("{}", concat("Forbidden internal compiler op in user code: ", head(head(rest)).to_string()));
        } else if al_truthy(&(xa_type_is_unique_p(nth(1, head(rest))))) {
            panic!("{}", "Type error: &rest parameter cannot be unique");
        } else {
            xa_chk_decl_loop(vec![head(rest)])
        }
    } else {
        panic!("{}", "Type error: invalid &rest parameter specification");
    }
}

/// Validates typed `defun`/`lambda` parameter specs, rejecting internal compiler ops and malformed `&rest` tails.
pub fn xa_chk_typed_params(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if pairp(ps).is_none() {
        if (symbolp(ps) && al_truthy(&(xa_chk_bad_local_bind_p(ps.to_string(), None)))) {
            panic!("{}", concat("Forbidden internal compiler op in user code: ", ps.to_string()));
        } else {
            true
        }
    } else {
        let p = head(ps);
        if al_truthy(&(xa_rest_marker_p(p))) {
            xa_chk_rest_tail(tail(ps))
        } else if symbolp(p) {
            if al_truthy(&(xa_chk_bad_local_bind_p(p.to_string(), None))) {
                panic!("{}", concat("Forbidden internal compiler op in user code: ", p.to_string()));
            } else {
                xa_chk_typed_params(tail(ps))
            }
        } else if pairp(p) {
            let _sp = if (symbolp(head(p)) && al_truthy(&(xa_chk_std_bind_p(head(p).to_string())))) {
                panic!("{}", concat("Forbidden internal compiler op in user code: ", head(p).to_string()))
            } else {
                true
            };
            let _ok = xa_chk_decl_loop(vec![p]);
            xa_chk_typed_params(tail(ps))
        } else {
            xa_chk_typed_params(tail(ps))
        }
    }
}

/// Duplicate binder / case-key checks (run on the raw user forms before expansion).
/// Extracts the bound symbol from a bare binder or typed `(name ...)` binder spec for duplicate checking.
pub fn xa_chk_binder_name(b: Val) -> Val {
    if symbolp(b) {
        b
    } else if (pairp(b) && symbolp(head(b))) {
        head(b)
    } else {
        None
    }
}

/// Rejects case-insensitive duplicate parameter or variable names in `defun`, `lambda`, `bind`, and `mv-let`.
pub fn xa_chk_dup_binders(xs: Val, seen: Val, what: Val, ctx: Val) -> Val {
    if pairp(xs).is_none() {
        true
    } else {
        let nm = xa_chk_binder_name(head(xs));
        if nm.is_none() {
            xa_chk_dup_binders(tail(xs), seen, what, ctx)
        } else {
            let key = string_downcase(nm.to_string());
            if ((xa_sb_has_p(key, seen)).is_none()).is_none() {
                panic!("{}", concat("Duplicate ", concat(what, concat(" ", concat(nm.to_string(), concat(" in ", ctx))))));
            } else {
                xa_chk_dup_binders(tail(xs), xa_avl_put(key, true, seen), what, ctx)
            }
        }
    }
}

/// Rejects duplicate variable bindings within parallel `let` and `par-let` binding lists.
pub fn xa_chk_dup_let_bnds(bnds: Val, seen: Val, hn: Val) -> Val {
    if pairp(bnds).is_none() {
        true
    } else {
        let b = head(bnds);
        let nm = (if pairp(b) { xa_chk_binder_name(head(b)) } else { xa_chk_binder_name(b) });
        if nm.is_none() {
            xa_chk_dup_let_bnds(tail(bnds), seen, hn)
        } else {
            let key = string_downcase(nm.to_string());
            if ((xa_sb_has_p(key, seen)).is_none()).is_none() {
                panic!("{}", concat("Duplicate binding ", concat(nm.to_string(), concat(" in ", hn))));
            } else {
                xa_chk_dup_let_bnds(tail(bnds), xa_avl_put(key, true, seen), hn)
            }
        }
    }
}

/// Encodes a `case` key datum with a type prefix (`y:`, `n:`, `s:`, `o:`) so distinct types never falsely collide.
pub fn xa_chk_case_key_tag(k: Val) -> Val {
    if k.is_none() {
        "o:nil"
    } else if symbolp(k) {
        concat("y:", string_downcase(k.to_string()))
    } else if numberp(k) {
        concat("n:", k.to_string())
    } else if stringp(k) {
        concat("s:", k)
    } else {
        concat("o:", k.to_string())
    }
}

/// Inserts `case` clause keys into an AVL set and raises on any duplicate key across arms.
pub fn xa_chk_case_keys(ks: Val, seen: Val) -> Val {
    if pairp(ks).is_none() {
        seen
    } else {
        let tag = xa_chk_case_key_tag(head(ks));
        if ((xa_sb_has_p(tag, seen)).is_none()).is_none() {
            panic!("{}", concat("Duplicate case key ", (if head(ks).is_none() { "nil" } else { head(ks).to_string() })));
        } else {
            xa_chk_case_keys(tail(ks), xa_avl_put(tag, true, seen))
        }
    }
}

/// Walks all non-default `case` arms to enforce uniqueness of every match key before lowering.
pub fn xa_chk_case_dups(cls: Val, seen: Val) -> Val {
    if pairp(cls).is_none() {
        true
    } else {
        let cl = head(cls);
        if (pairp(cl) && xa_case_is_def_head_p(head(cl)).is_none()) {
            let hd = head(cl);
            xa_chk_case_dups(tail(cls), xa_chk_case_keys((if pairp(hd) { hd } else { (if hd.is_none() { None } else { vec![hd] }) }), seen))
        } else {
            xa_chk_case_dups(tail(cls), seen)
        }
    }
}

/// Dispatches pre-expansion duplicate-binder and duplicate-case-key checks by special-form head.
pub fn xa_chk_dup_form(hn: Val, args: Val) -> Val {
    if ((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) {
        let fn0 = (if pairp(args) { xa_def_hdr_name(head(args)) } else { None });
        if ((!fn0.is_none()) && pairp(tail(args))) {
            xa_chk_dup_binders(nth(1, args), None, "parameter", fn0.to_string())
        } else {
            true
        }
    } else if (hn == "lambda") {
        if pairp(args) {
            xa_chk_dup_binders(head(args), None, "parameter", "lambda")
        } else {
            true
        }
    } else if ((hn == "bind") || (hn == "mv-let")) {
        if pairp(args) {
            xa_chk_dup_binders(head(args), None, "variable", hn)
        } else {
            true
        }
    } else if ((hn == "let") || (hn == "par-let")) {
        if pairp(args) {
            xa_chk_dup_let_bnds(head(args), None, hn)
        } else {
            true
        }
    } else if ((hn == "case") && pairp(args)) {
        xa_chk_case_dups(tail(args), None)
    } else {
        true
    }
}

/// Special-form shape checks (run on the raw user forms, so every pipeline -- AOT, JIT, sandbox, --eval-fast -- rejects
/// malformed special forms with a clear message instead of silently compiling them to nil / the first argument).
/// The messages mirror the reference evaluator's.
/// Computes the length of a proper list or returns `-1` if the list is improper (dotted).
pub fn xa_chk_plen(xs: Val, n: Val) -> Val {
    if pairp(xs) {
        xa_chk_plen(tail(xs), (n + 1))
    } else if xs.is_none() {
        n
    } else {
        -1
    }
}

/// Identifies special forms whose argument list shape and arity are strictly checked before expansion.
pub fn xa_chk_shape_special_p(hn: Val) -> Val {
    xa_str_in(
        hn,
        "if",
        "let",
        "par-let",
        "let*",
        "quote",
        "setq",
        "while",
        "lambda",
        "bind",
        "mv-let",
        "case",
        "cond",
        "defvar",
        "match",
        "recv-match",
        "def",
        "defun",
        "def-",
        "defun-local",
        "return-val",
        "progn",
        "and",
        "or",
        "with-arena",
        "catch-return",
        "values",
        "future",
        "->>",
        "quasiquote",
        "unquote",
        "unquote-splicing"
    )
}

/// Validates that a `let`/`let*`/`par-let` binding list is a proper list of 2-element `(binder init)` pairs.
pub fn xa_chk_shape_let_bnds(bnds: Val, hn: Val) -> Val {
    if bnds.is_none() {
        true
    } else if pairp(bnds).is_none() {
        panic!("{}", concat("Malformed ", concat(hn, " bindings list")));
    } else {
        let b = head(bnds);
        let n = (if pairp(b) { xa_chk_plen(b, 0) } else { -1 });
        if ((n == 2) &&
            head(b).is_none().is_none() &&
            (symbolp(head(b)) || (pairp(head(b)) && symbolp(head(head(b)))))) {
            xa_chk_shape_let_bnds(tail(bnds), hn)
        } else {
            panic!("{}", concat("Invalid ", concat(hn, concat(" binding: ", format_sexp(b)))));
        }
    }
}

/// Validates that a parameter list is a proper list of non-nil symbols or `(symbol ...)` typed specs.
pub fn xa_chk_shape_params(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if pairp(ps).is_none() {
        panic!("{}", "Malformed argument list");
    } else {
        let p = head(ps);
        if ((symbolp(p) && p.is_none().is_none()) || (pairp(p) && symbolp(head(p)))) {
            xa_chk_shape_params(tail(ps))
        } else {
            panic!("{}", "Malformed argument list");
        }
    }
}

/// Validates that a `lambda`/`bind`/`mv-let` parameter list contains only non-nil symbols or 2-element `(sym Type)` pairs without `!` unique types.
pub fn xa_chk_shape_lam_bind_params(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if pairp(ps).is_none() {
        panic!("{}", "Malformed argument list");
    } else {
        let p = head(ps);
        if (symbolp(p) && p.is_none().is_none()) {
            xa_chk_shape_lam_bind_params(tail(ps))
        } else if (pairp(p) && (xa_chk_plen(p, 0) == 2) && symbolp(head(p)) && head(p).is_none().is_none()) {
            if al_truthy(&(xa_type_is_unique_p(nth(1, p)))) {
                panic!("{}", "Type error: uniqueness annotation ! is not supported in lambda/bind (unique typed parameters are not supported)");
            } else {
                let _b = xa_bor_chk_lambda_param(nth(1, p));
                xa_chk_shape_lam_bind_params(tail(ps))
            }
        } else {
            panic!("{}", "Malformed argument list");
        }
    }
}

/// Validates `case` clause syntax, rejecting improper datum lists and duplicate `else`/`t` default arms.
pub fn xa_chk_shape_case_cls(cls: Val, seen: Val) -> Val {
    if cls.is_none() {
        true
    } else {
        let cl = head(cls);
        if pairp(cl).is_none() {
            panic!("{}", "Malformed case clauses");
        } else if (xa_chk_plen(cl, 0) < 1) {
            panic!("{}", "Malformed case clauses");
        } else if (pairp(head(cl)) && (xa_chk_plen(head(cl), 0) < 0)) {
            panic!("{}", "Malformed case datum list");
        } else if al_truthy(&(xa_case_is_def_head_p(head(cl)))) {
            if al_truthy(&(seen)) {
                panic!("{}", "Duplicate else clause in case");
            } else {
                xa_chk_shape_case_cls(tail(cls), true)
            }
        } else {
            xa_chk_shape_case_cls(tail(cls), seen)
        }
    }
}

/// Validates that every `cond` clause is a non-empty proper list.
pub fn xa_chk_shape_cond_cls(cls: Val) -> Val {
    if cls.is_none() {
        true
    } else {
        let cl = head(cls);
        if cl.is_none() {
            panic!("{}", "Empty cond clause");
        } else if (xa_chk_plen(cl, 0) < 1) {
            panic!("{}", "Malformed cond clauses");
        } else {
            xa_chk_shape_cond_cls(tail(cls))
        }
    }
}

/// Validates that every `match` clause is a non-empty proper list.
pub fn xa_chk_shape_match_cls(cls: Val) -> Val {
    if cls.is_none() {
        true
    } else {
        let cl = head(cls);
        if (xa_chk_plen(cl, 0) < 1) {
            panic!("{}", "Malformed match clauses");
        } else {
            xa_chk_shape_match_cls(tail(cls))
        }
    }
}

/// Second half of special-form shape validation covering `case`, `cond`, `defvar`, `match`, `def*`,
/// `return-val`, `future`, and `->>`.
pub fn xa_chk_shape_form_b(hn: Val, args: Val, n: Val) -> Val {
    if (hn == "case") {
        if (n < 1) {
            panic!("{}", "case requires a key expression");
        } else {
            xa_chk_shape_case_cls(tail(args), None)
        }
    } else if (hn == "cond") {
        xa_chk_shape_cond_cls(args)
    } else if (hn == "defvar") {
        if ((n == 2) && symbolp(head(args)) && head(args).is_none().is_none()) {
            true
        } else {
            panic!("{}", "defvar requires name and value");
        }
    } else if (hn == "match") {
        if (n < 1) {
            panic!("{}", "match requires a scrutinee expression");
        } else {
            xa_chk_shape_match_cls(tail(args))
        }
    } else if (hn == "recv-match") {
        if (n < 1) {
            panic!("{}", "recv-match: expected at least one clause");
        } else {
            xa_chk_shape_match_cls(args)
        }
    } else if ((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) {
        if ((n >= 3) && symbolp(head(args)) && head(args).is_none().is_none()) {
            xa_chk_shape_params(nth(1, args))
        } else if ((n >= 3) &&
            pairp(head(args)) &&
            al_truthy(&(xa_asm_proper_list_p(head(args)))) &&
            symbolp(head(head(args))) &&
            head(head(args)).is_none().is_none()) {
            let hi = xa_parse_fn_hdr(head(args), "Function error");
            let _rl = xa_vecn_chk_sig_roles(hi, args);
            xa_chk_shape_params(nth(1, args))
        } else {
            panic!("{}", "defun requires name, params, and body");
        }
    } else if (hn == "return-val") {
        if (n > 1) {
            panic!("{}", "return-val expects at most 1 arg");
        } else {
            true
        }
    } else if (hn == "future") {
        if (n == 1) {
            true
        } else {
            panic!("{}", "future expects 1 arg");
        }
    } else if (hn == "->>") {
        if (n < 1) {
            panic!("{}", "Syntax error: ->> requires at least 1 argument");
        } else {
            xa_chk_shape_thread_steps(tail(args))
        }
    } else {
        true
    }
}

/// Reports whether a lambda return type (or any slot of `(values ...)`) contains an unsupported `!` uniqueness annotation;
/// a dotted `(values i64 . str)` tail is no slot, so it is left to type validation's clean error.
pub fn xa_lam_ret_has_uniq_list_p(xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xa_type_is_unique_p(head(xs)))) {
        true
    } else {
        xa_lam_ret_has_uniq_list_p(tail(xs))
    }
}

/// Reports whether a lambda `-> RetType` annotation uses `!` uniqueness (including inside `(values ...)`).
pub fn xa_lam_ret_has_uniq_p(rt: Val) -> Val {
    if al_truthy(&(xa_type_is_unique_p(rt))) {
        true
    } else if (pairp(rt) &&
        symbolp(head(rt)) &&
        (string_downcase(head(rt).to_string()) == "values") &&
        pairp(tail(rt))) {
        xa_lam_ret_has_uniq_list_p(tail(rt))
    } else {
        None
    }
}

/// First half of special-form shape validation covering `if`, `let*`, quote/quasiquote forms, `setq`,
/// `while`, `lambda`, and `mv-let`.
pub fn xa_chk_shape_form_a(hn: Val, args: Val, n: Val) -> Val {
    if (hn == "if") {
        if ((n < 2) || (n > 3)) {
            panic!("{}", "Malformed if");
        } else {
            true
        }
    } else if ((hn == "let") || (hn == "par-let") || (hn == "let*")) {
        if (n < 2) {
            panic!("{}", concat("Malformed ", hn));
        } else {
            xa_chk_shape_let_bnds(head(args), hn)
        }
    } else if (hn == "quote") {
        if (n == 1) {
            true
        } else {
            panic!("{}", "quote expects 1 arg");
        }
    } else if (hn == "quasiquote") {
        if (n == 1) {
            true
        } else {
            panic!("{}", "quasiquote expects 1 arg");
        }
    } else if (hn == "unquote") {
        if (n == 1) {
            true
        } else {
            panic!("{}", "unquote expects 1 arg");
        }
    } else if (hn == "unquote-splicing") {
        if (n == 1) {
            true
        } else {
            panic!("{}", "unquote-splicing expects 1 arg");
        }
    } else if (hn == "setq") {
        if (n == 2).is_none() {
            panic!("{}", "Malformed setq");
        } else if (symbolp(head(args)) && head(args).is_none().is_none()) {
            true
        } else {
            panic!("{}", concat("setq target must be symbol: ", format_sexp(head(args))));
        }
    } else if (hn == "while") {
        if (n < 1) {
            panic!("{}", "Malformed while");
        } else {
            true
        }
    } else if (hn == "lambda") {
        if (n < 2) {
            panic!("{}", "lambda requires params and body");
        } else if (pairp(tail(args)) && symbolp(nth(1, args)) && ((nth(1, args)).to_string() == "->") && (n < 4)) {
            panic!("{}", "Malformed lambda: -> return type requires a body");
        } else if (pairp(tail(args)) &&
            symbolp(nth(1, args)) &&
            ((nth(1, args)).to_string() == "->") &&
            al_truthy(&(xa_lam_ret_has_uniq_p(nth(2, args))))) {
            panic!("{}", "Type error: uniqueness annotation ! is not supported in lambda return type");
        } else {
            xa_chk_shape_lam_bind_params(xa_ref_lam_strip_preds(head(args)))
        }
    } else if ((hn == "bind") || (hn == "mv-let")) {
        if (n < 3) {
            panic!("{}", "mv-let requires vars, producer, and body");
        } else {
            xa_chk_shape_lam_bind_params(head(args))
        }
    } else {
        xa_chk_shape_form_b(hn, args, n)
    }
}

/// Enforces proper argument list and arity/shape invariants for all recognized special forms before expansion.
pub fn xa_chk_shape_form(hn: Val, args: Val) -> Val {
    if al_truthy(&(xa_chk_shape_special_p(hn))) {
        let n = xa_chk_plen(args, 0);
        if (n < 0) {
            panic!("{}", concat("Malformed ", concat(hn, ": improper argument list")));
        } else {
            xa_chk_shape_form_a(hn, args, n)
        }
    } else {
        true
    }
}

/// Runs shape, duplicate-binder, and internal-op checks on a compound user form before macro expansion.
pub fn xa_chk_internal_form(hd: Val, hn: Val, args: Val, istop: Val, rem: Val, allow_stash: Val) -> Val {
    let _shape = xa_chk_shape_form(hn, args);
    if (hn == "quote") {
        xa_check_internal_loop(rem, allow_stash)
    } else if (hn == "__xa_vec_lit") {
        if (xa_chk_plen(args, 0) < 0) {
            panic!("{}", "Malformed vector literal: improper argument list");
        } else {
            xa_check_internal_loop(rem, allow_stash)
        }
    } else {
        let _dup = xa_chk_dup_form(hn, args);
        xa_chk_internal_form_b(hd, hn, args, istop, rem, allow_stash)
    }
}

/// Extracts depth-0 `,` and `,@` unquoted expressions from a `quasiquote` template onto the top-level-tagged
/// check stack.
pub fn xa_chk_push_qq_unq(stk: Val, out: Val) -> Val {
    if stk.is_none() {
        out
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let e = head(it);
        let d = tail(it);
        if pairp(e).is_none() {
            xa_chk_push_qq_unq(rem, out)
        } else {
            let hd = head(e);
            let tl = tail(e);
            if (symbolp(hd) && (string_downcase(hd.to_string()) == "__xa_vec_lit")) {
                xa_chk_push_qq_unq(xa_ffi_push_env_exprs(tl, d, rem), out)
            } else if (symbolp(hd) &&
                ((string_downcase(hd.to_string()) == "unquote") ||
                    (string_downcase(hd.to_string()) == "unquote-splicing")) &&
                pairp(tl) &&
                tail(tl).is_none()) {
                if (d == 0) {
                    xa_chk_push_qq_unq(rem, cons(cons(head(tl), None), out))
                } else {
                    xa_chk_push_qq_unq(cons(cons(head(tl), (d - 1)), rem), out)
                }
            } else if (symbolp(hd) &&
                (string_downcase(hd.to_string()) == "quasiquote") &&
                pairp(tl) &&
                tail(tl).is_none()) {
                xa_chk_push_qq_unq(cons(cons(head(tl), (d + 1)), rem), out)
            } else {
                xa_chk_push_qq_unq(cons(cons(hd, d), cons(cons(tl, d), rem)), out)
            }
        }
    }
}

/// Extracts depth-0 `,` and `,@` unquoted expressions from a `quasiquote` template onto a flat symbol-check stack.
pub fn xa_chk_push_qq_unq_raw(stk: Val, out: Val) -> Val {
    if stk.is_none() {
        out
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let e = head(it);
        let d = tail(it);
        if pairp(e).is_none() {
            xa_chk_push_qq_unq_raw(rem, out)
        } else {
            let hd = head(e);
            let tl = tail(e);
            if (symbolp(hd) && (string_downcase(hd.to_string()) == "__xa_vec_lit")) {
                xa_chk_push_qq_unq_raw(xa_ffi_push_env_exprs(tl, d, rem), out)
            } else if (symbolp(hd) &&
                ((string_downcase(hd.to_string()) == "unquote") ||
                    (string_downcase(hd.to_string()) == "unquote-splicing")) &&
                pairp(tl) &&
                tail(tl).is_none()) {
                if (d == 0) {
                    xa_chk_push_qq_unq_raw(rem, cons(head(tl), out))
                } else {
                    xa_chk_push_qq_unq_raw(cons(cons(head(tl), (d - 1)), rem), out)
                }
            } else if (symbolp(hd) &&
                (string_downcase(hd.to_string()) == "quasiquote") &&
                pairp(tl) &&
                tail(tl).is_none()) {
                xa_chk_push_qq_unq_raw(cons(cons(head(tl), (d + 1)), rem), out)
            } else {
                xa_chk_push_qq_unq_raw(cons(cons(hd, d), cons(cons(tl, d), rem)), out)
            }
        }
    }
}

/// Validates `defmacro` parameter lists (including dotted rest params) against forbidden internal compiler names.
pub fn xa_chk_defmacro_params_bad(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if symbolp(ps) {
        if al_truthy(&(xa_chk_bad_local_bind_p(ps.to_string(), None))) {
            panic!("{}", concat("Forbidden internal compiler op in user code: ", ps.to_string()));
        } else {
            true
        }
    } else if pairp(ps) {
        let p = head(ps);
        let _ok = if (symbolp(p) && al_truthy(&(xa_chk_bad_local_bind_p(p.to_string(), None)))) {
            panic!("{}", concat("Forbidden internal compiler op in user code: ", p.to_string()))
        } else {
            true
        };
        xa_chk_defmacro_params_bad(tail(ps))
    } else {
        true
    }
}

/// Dispatches per-special-form traversal rules for the pre-expansion internal-op security and hygiene check; a top-level
/// `module` body is walked as top-level forms (as in the frontend scan), so its definitions get definition rules.
pub fn xa_chk_internal_form_b(hd: Val, hn: Val, args: Val, istop: Val, rem: Val, allow_stash: Val) -> Val {
    if ((hn == "quote") || (hn == "__xa_vec_lit")) {
        xa_check_internal_loop(rem, allow_stash)
    } else if (hn == "quasiquote") {
        if (pairp(args) && tail(args).is_none()) {
            xa_check_internal_loop(xa_chk_push_qq_unq(vec![cons(head(args), 0)], rem), allow_stash)
        } else {
            xa_check_internal_loop(rem, allow_stash)
        }
    } else if (al_truthy(&(istop)) && (hn == "defmacro")) {
        if (pairp(args) && pairp(tail(args)) && pairp(tail(tail(args)))) {
            let _mok = if (symbolp(head(args)) && al_truthy(&(xa_chk_bad_bind_p(head(args).to_string(), None)))) {
                panic!("{}", concat("Forbidden internal compiler op in user code: ", head(args).to_string()))
            } else {
                true
            };
            let _pok = xa_chk_defmacro_params_bad(nth(1, args));
            xa_check_internal_loop(xa_chk_push_exprs(tail(tail(args)), None, rem), allow_stash)
        } else {
            xa_check_internal_loop(rem, allow_stash)
        }
    } else if al_truthy(&(xa_chk_bad_op_head_opts(hn, allow_stash))) {
        panic!("{}", concat("Forbidden internal compiler op in user code: ", hd.to_string()));
    } else if (al_truthy(&(istop)) && (hn == "trait")) {
        xa_check_internal_loop(xa_chk_trait_args(args, rem), allow_stash)
    } else if (al_truthy(&(istop)) && (hn == "impl")) {
        if pairp(args) {
            let _dok = xa_chk_decl_loop(vec![head(args)]);
            xa_check_internal_loop(xa_chk_push_exprs(tail(args), true, rem), allow_stash)
        } else {
            xa_check_internal_loop(rem, allow_stash)
        }
    } else if ((hn == "let") || (hn == "par-let") || (hn == "let*")) {
        if pairp(args) {
            xa_check_internal_loop(xa_chk_push_exprs(tail(args), None, xa_chk_let_bnds(head(args), rem)), allow_stash)
        } else {
            xa_check_internal_loop(xa_chk_push_exprs(args, None, rem), allow_stash)
        }
    } else if (hn == "cond") {
        xa_check_internal_loop(xa_chk_cond_cls(args, rem), allow_stash)
    } else if (hn == "case") {
        if pairp(args) {
            xa_check_internal_loop(cons(cons(head(args), None), xa_chk_case_cls(tail(args), rem)), allow_stash)
        } else {
            xa_check_internal_loop(xa_chk_push_exprs(args, None, rem), allow_stash)
        }
    } else if (hn == "match") {
        if pairp(args) {
            xa_check_internal_loop(cons(cons(head(args), None), xa_chk_match_cls(tail(args), rem)), allow_stash)
        } else {
            xa_check_internal_loop(xa_chk_push_exprs(args, None, rem), allow_stash)
        }
    } else if (hn == "recv-match") {
        xa_check_internal_loop(xa_chk_recv_cls(args, rem), allow_stash)
    } else if (hn == "lambda") {
        if pairp(args) {
            let _pok = xa_chk_typed_params(head(args));
            let lh = xa_parse_lambda_hdr(args);
            let _rok = (if al_truthy(&(nth(2, lh))) { xa_chk_decl_loop(vec![nth(3, lh)]) } else { true });
            xa_check_internal_loop(xa_chk_push_exprs(nth(4, lh), None, rem), allow_stash)
        } else {
            xa_check_internal_loop(xa_chk_push_exprs(args, None, rem), allow_stash)
        }
    } else if ((hn == "mv-let") || (hn == "bind")) {
        if pairp(args) {
            let _pok = xa_chk_typed_params(head(args));
            xa_check_internal_loop(xa_chk_push_exprs(tail(args), None, rem), allow_stash)
        } else {
            xa_check_internal_loop(xa_chk_push_exprs(args, None, rem), allow_stash)
        }
    } else if ((hn == "setq") || (hn == "defvar")) {
        if pairp(args) {
            let vn = head(args);
            if symbolp(vn) {
                if al_truthy(&(xa_chk_bad_local_bind_p(vn.to_string(), (hn == "setq")))) {
                    panic!("{}", concat("Forbidden internal compiler op in user code: ", vn.to_string()));
                } else {
                    xa_check_internal_loop(xa_chk_push_exprs(tail(args), None, rem), allow_stash)
                }
            } else {
                xa_check_internal_loop(xa_chk_push_exprs(args, None, rem), allow_stash)
            }
        } else {
            xa_check_internal_loop(xa_chk_push_exprs(args, None, rem), allow_stash)
        }
    } else if (al_truthy(&(istop)) &&
        ((hn == "defun") || (hn == "def") || (hn == "def-") || (hn == "defun-local"))) {
        let fn_ = (if pairp(args) { xa_def_hdr_name(head(args)) } else { None });
        if ((!fn_.is_none()) && pairp(tail(args)) && al_truthy(&(xa_chk_param_list_p(nth(1, args))))) {
            let _fnok = if al_truthy(&(xa_chk_bad_bind_p(fn_.to_string(), None))) {
                panic!("{}", concat("Forbidden internal compiler op in user code: ", fn_.to_string()))
            } else {
                true
            };
            let _hdok = (if pairp(head(args)) { xa_chk_decl_loop(vec![head(args)]) } else { true });
            let _pok = xa_chk_typed_params(nth(1, args));
            let rest = tail(tail(args));
            if al_truthy(&(xa_defun_has_ret_p(rest))) {
                let _rok = xa_chk_decl_loop(vec![nth(1, rest)]);
                xa_check_internal_loop(xa_chk_push_exprs(tail(tail(rest)), None, rem), allow_stash)
            } else {
                xa_check_internal_loop(xa_chk_push_exprs(rest, None, rem), allow_stash)
            }
        } else {
            xa_check_internal_loop(xa_chk_push_exprs(args, None, rem), allow_stash)
        }
    } else if (al_truthy(&(istop)) &&
        ((hn == "defstruct") || (hn == "struct") || (hn == "data") || (hn == "type"))) {
        let _dok = xa_chk_decl_loop(xa_ffi_push_any(xa_nt_decl_args(hn, args), None));
        xa_check_internal_loop(rem, allow_stash)
    } else if (al_truthy(&(istop)) && (hn == "export")) {
        xa_check_internal_loop(xa_chk_syms_or_exprs(args, None, rem), allow_stash)
    } else if (al_truthy(&(istop)) && ((hn == "extern-c") || (hn == "export-c"))) {
        let _dok = xa_chk_decl_loop(xa_ffi_push_any(args, None));
        xa_check_internal_loop(rem, allow_stash)
    } else if (al_truthy(&(istop)) &&
        (hn == "module") &&
        pairp(args) &&
        al_truthy(&(xa_asm_proper_list_p(args)))) {
        xa_check_internal_loop(cons(cons(head(args), None), xa_chk_push_exprs(tail(args), true, rem)), allow_stash)
    } else {
        xa_check_internal_loop(xa_chk_push_proper_exprs(args, None, rem), allow_stash)
    }
}

/// Explicit-stack driver checking all user forms for malformed special forms, duplicate binders, and
/// forbidden `__xa_*` ops.
pub fn xa_check_internal_loop(stk: Val, allow_stash: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let top = head(stk);
        let rem = tail(stk);
        let expr = head(top);
        let istop = tail(top);
        if symbolp(expr) {
            let sn = expr.to_string();
            if al_truthy(&(xa_chk_bad_val_sym_p(sn))) {
                panic!("{}", concat("Forbidden internal compiler op in user code: ", sn));
            } else {
                xa_check_internal_loop(rem, allow_stash)
            }
        } else if pairp(expr).is_none() {
            xa_check_internal_loop(rem, allow_stash)
        } else {
            let hd = head(expr);
            if symbolp(hd) {
                xa_chk_internal_form(hd, string_downcase(hd.to_string()), tail(expr), istop, rem, allow_stash)
            } else {
                xa_check_internal_loop(xa_chk_push_proper_exprs(expr, None, rem), allow_stash)
            }
        }
    }
}

/// Preflight gate ensuring forms contain no malformed special forms, duplicate binders, or internal ops
/// (optionally allowing host stash ops in trusted evaluator builds).
pub fn xa_check_no_internal_ops_opts(forms: Val, allow_stash: Val) -> Val {
    xa_check_internal_loop(xa_chk_push_exprs(forms, true, None), allow_stash)
}

/// Preflight gate ensuring raw user code contains no malformed special forms, duplicate binders, or internal
/// `__xa_*` ops.
pub fn xa_check_no_internal_ops(forms: Val) -> Val {
    xa_check_no_internal_ops_opts(forms, None)
}

/// Zero-alloc spine walker for `xa-chk-int-syms-loop`, walking list tails in place and filtering heads by identity
/// and first byte before calling `string-downcase`.
// local
fn xa_chk_int_syms_spine(xs: Val, rem: Val, allow_stash: Val) -> Val {
    if pairp(xs) {
        let e = head(xs);
        let tl = tail(xs);
        if pairp(e) {
            xa_chk_int_syms_loop(cons(e, (if tl.is_none() { rem } else { cons(cons(0, tl), rem) })), allow_stash)
        } else if symbolp(e) {
            let sn = e.to_string();
            if al_truthy(&(xa_chk_bad_val_sym_p(sn))) {
                panic!("{}", concat("Forbidden internal compiler op in user code: ", sn));
            } else {
                xa_chk_int_syms_spine(tl, rem, allow_stash)
            }
        } else {
            xa_chk_int_syms_spine(tl, rem, allow_stash)
        }
    } else if symbolp(xs) {
        let sn = xs.to_string();
        if al_truthy(&(xa_chk_bad_val_sym_p(sn))) {
            panic!("{}", concat("Forbidden internal compiler op in user code: ", sn));
        } else {
            xa_chk_int_syms_loop(rem, allow_stash)
        }
    } else {
        xa_chk_int_syms_loop(rem, allow_stash)
    }
}

/// Lightweight explicit-stack scan rejecting forbidden `__xa_*` symbols without re-running full special-form
/// shape checks.
pub fn xa_chk_int_syms_loop(stk: Val, allow_stash: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if symbolp(e) {
            let sn = e.to_string();
            if al_truthy(&(xa_chk_bad_val_sym_p(sn))) {
                panic!("{}", concat("Forbidden internal compiler op in user code: ", sn));
            } else {
                xa_chk_int_syms_loop(rem, allow_stash)
            }
        } else if pairp(e).is_none() {
            xa_chk_int_syms_loop(rem, allow_stash)
        } else if al_eq(head(e), 0) {
            xa_chk_int_syms_spine(tail(e), rem, allow_stash)
        } else {
            let hd = head(e);
            let tl = tail(e);
            if (al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit"))) {
                xa_chk_int_syms_loop(rem, allow_stash)
            } else if al_eq(hd, sym("quasiquote")) {
                if (pairp(tl) && tail(tl).is_none()) {
                    xa_chk_int_syms_loop(xa_chk_push_qq_unq_raw(vec![cons(head(tl), 0)], rem), allow_stash)
                } else {
                    xa_chk_int_syms_loop(rem, allow_stash)
                }
            } else if symbolp(hd) {
                let raw = hd.to_string();
                let n = raw.len();
                let c0 = (if (n > 0) { al_at(raw, 0) } else { 0 });
                if (((n >= 5) && (c0 == 95) && (al_at(raw, 1) == 95)) ||
                    (((n == 5) || (n == 10)) && ((c0 == 113) || (c0 == 81))) ||
                    ((n == 6) && ((c0 == 115) || (c0 == 83))) ||
                    ((n == 9) && ((c0 == 100) || (c0 == 68)))) {
                    let hn = string_downcase(raw);
                    if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                        xa_chk_int_syms_loop(rem, allow_stash)
                    } else if (hn == "quasiquote") {
                        if (pairp(tl) && tail(tl).is_none()) {
                            xa_chk_int_syms_loop(xa_chk_push_qq_unq_raw(vec![cons(head(tl), 0)], rem), allow_stash)
                        } else {
                            xa_chk_int_syms_loop(rem, allow_stash)
                        }
                    } else if al_truthy(&(xa_chk_bad_op_head_opts(hn, allow_stash))) {
                        panic!("{}", concat("Forbidden internal compiler op in user code: ", hd.to_string()));
                    } else {
                        xa_chk_int_syms_spine(xa_nt_decl_args(hn, tl), rem, allow_stash)
                    }
                } else {
                    xa_chk_int_syms_spine(tl, rem, allow_stash)
                }
            } else {
                xa_chk_int_syms_spine(e, rem, allow_stash)
            }
        }
    }
}

/// Post-module/macro guard ensuring expanded code introduces no forbidden `__xa_*` references
/// (optionally allowing host stash ops in trusted evaluator builds).
pub fn xa_check_no_internal_syms_only_opts(forms: Val, allow_stash: Val) -> Val {
    xa_chk_int_syms_loop(xa_ffi_push_any(forms, None), allow_stash)
}

/// Post-module/macro guard ensuring expanded code introduces no forbidden user-facing `__xa_*` symbol references.
pub fn xa_check_no_internal_syms_only(forms: Val) -> Val {
    xa_check_no_internal_syms_only_opts(forms, None)
}

