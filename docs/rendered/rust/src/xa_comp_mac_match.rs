// [Alien pure view (rust) | 162 fns, 0 structs | 0 effectful]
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

/// Wraps multiple forms in `progn`, returning `nil` or the single form directly when no wrapper is needed.
pub fn xa_mac_mk_progn(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if tail(xs).is_none() {
        head(xs)
    } else {
        cons(sym("progn"), xs)
    }
}

/// Right-folds a reversed list of test expressions into nested binary `(and ...)` forms.
pub fn xa_mac_mk_and_loop(rxs: Val, acc: Val) -> Val {
    if rxs.is_none() {
        acc
    } else {
        xa_mac_mk_and_loop(tail(rxs), vec![sym("and"), head(rxs), acc])
    }
}

/// Conjoins pattern test expressions into nested `and` forms (`t` when empty).
pub fn xa_mac_mk_and(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if tail(xs).is_none() {
        head(xs)
    } else {
        let rxs = reverse(xs);
        xa_mac_mk_and_loop(tail(rxs), head(rxs))
    }
}

/// Checks whether any disjunct is constant `t` so `xa-mac-mk-or` can collapse the whole disjunction to `t`.
pub fn xa_mac_has_true_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_eq(head(xs), true) {
        true
    } else {
        xa_mac_has_true_p(tail(xs))
    }
}

/// Right-folds a reversed list of test expressions into nested binary `(or ...)` forms.
pub fn xa_mac_mk_or_loop(rxs: Val, acc: Val) -> Val {
    if rxs.is_none() {
        acc
    } else {
        xa_mac_mk_or_loop(tail(rxs), vec![sym("or"), head(rxs), acc])
    }
}

/// Disjoins pattern test expressions into nested `or` forms, collapsing to `t` if any branch is trivially true.
pub fn xa_mac_mk_or(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&(xa_mac_has_true_p(xs))) {
        true
    } else if tail(xs).is_none() {
        head(xs)
    } else {
        let rxs = reverse(xs);
        xa_mac_mk_or_loop(tail(rxs), head(rxs))
    }
}

/// Right-folds reversed `(list ...)` pattern elements into nested `(cons ... nil)` patterns.
pub fn xa_mac_desugar_list_loop(rpats: Val, acc: Val) -> Val {
    if rpats.is_none() {
        acc
    } else {
        xa_mac_desugar_list_loop(tail(rpats), vec![sym("cons"), head(rpats), acc])
    }
}

/// Lowers a `(list p1 ... pn)` match pattern into nested `cons` patterns.
pub fn xa_mac_desugar_list(pats: Val) -> Val {
    xa_mac_desugar_list_loop(reverse(pats), None)
}

/// Tests whether a pattern atom is a binding variable (excluding wildcard `_` and literals `nil`, `t`); `else`
/// binds like any name, only a bare top-level `else` clause head is a catch-all (`xa-mac-norm-top-else`).
pub fn xa_mac_pat_is_var_p(pat: Val) -> Val {
    if symbolp(pat).is_none() {
        None
    } else {
        let nm = string_downcase(pat.to_string());
        ((!(nm == "_")) && ((!(nm == "nil")) && (!(nm == "t"))))
    }
}

/// Explicit-stack walk testing whether a pattern contains any binding variables outside quoted literals.
pub fn xa_mac_pat_has_vars_loop(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let p = head(stk);
        let rem = tail(stk);
        if al_truthy(&(xa_mac_pat_is_var_p(p))) {
            true
        } else if pairp(p).is_none() {
            xa_mac_pat_has_vars_loop(rem)
        } else {
            let hd = head(p);
            if (symbolp(hd) &&
                ((string_downcase(hd.to_string()) == "quote") || (hd.to_string() == "__xa_vec_lit"))) {
                xa_mac_pat_has_vars_loop(rem)
            } else {
                xa_mac_pat_has_vars_loop(xa_rev_prepend(tail(p), rem))
            }
        }
    }
}

/// Predicate reporting whether a match pattern binds at least one variable.
pub fn xa_mac_pat_has_vars_p(pat: Val) -> Val {
    xa_mac_pat_has_vars_loop(vec![pat])
}

/// The user-form preflight reserves __xa_ binders before match expansion.
/// Generated tests and projections can therefore call __xa_b_ aliases directly.
/// Pairs each vector, struct, or ADT subpattern with its `__xa_b_vec-ref` projection expression.
pub fn xa_mac_pt_vec_items(args: Val, vs: Val, idx: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        xa_mac_pt_vec_items(tail(args), vs, (idx + 1), cons(cons(head(args), vec![sym("__xa_b_vec-ref"), vs, idx]), acc))
    }
}

/// Pairs every alternative of an `or`-pattern with the same scrutinee symbol for test compilation.
pub fn xa_mac_pt_or_items(args: Val, vs: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        xa_mac_pt_or_items(tail(args), vs, cons(cons(head(args), vs), acc))
    }
}

/// Emits the tightest equality test (`__xa_b_null`, `__xa_b_eq` for symbols/fixnums, else `__xa_b_equal`)
/// for a quote pattern.
pub fn xa_mac_pt_quote(pat: Val, qv: Val, vexpr: Val) -> Val {
    if qv.is_none() {
        vec![sym("__xa_b_null"), vexpr]
    } else if (symbolp(qv) || (numberp(qv) && al_truthy(&(xa_fixnum_fits(qv))))) {
        vec![sym("__xa_b_eq"), vexpr, pat]
    } else {
        vec![sym("__xa_b_equal"), vexpr, pat]
    }
}

/// Explicit-stack continuation compiler lowering a `match` pattern to a boolean predicate over a scrutinee.
pub fn xa_mac_pt_eval(pat: Val, vexpr: Val, allow_adt: Val, kstk: Val, stbl: Val, gid: Val) -> Val {
    if pat.is_none() {
        xa_mac_pt_cont(vec![sym("__xa_b_null"), vexpr], allow_adt, kstk, stbl, gid)
    } else if al_eq(pat, true) {
        xa_mac_pt_cont(vec![sym("__xa_b_eq"), vexpr, vec![sym("quote"), true]], allow_adt, kstk, stbl, gid)
    } else if numberp(pat) {
        if al_truthy(&(xa_fixnum_fits(pat))) {
            xa_mac_pt_cont(vec![sym("__xa_b_eq"), vexpr, pat], allow_adt, kstk, stbl, gid)
        } else {
            xa_mac_pt_cont(vec![sym("__xa_b_equal"), vexpr, pat], allow_adt, kstk, stbl, gid)
        }
    } else if stringp(pat) {
        xa_mac_pt_cont(vec![sym("__xa_b_equal"), vexpr, pat], allow_adt, kstk, stbl, gid)
    } else if symbolp(pat) {
        let nm = string_downcase(pat.to_string());
        if (nm == "nil") {
            xa_mac_pt_cont(vec![sym("__xa_b_null"), vexpr], allow_adt, kstk, stbl, gid)
        } else if (nm == "t") {
            xa_mac_pt_cont(vec![sym("__xa_b_eq"), vexpr, vec![sym("quote"), true]], allow_adt, kstk, stbl, gid)
        } else {
            let vhit = (if al_truthy(&(allow_adt)) { xa_avl_get(concat("__data_var:", nm), stbl) } else { None });
            if vhit.is_none() {
                xa_mac_pt_cont(true, allow_adt, kstk, stbl, gid)
            } else {
                let vrec = tail(vhit);
                let nf = xa_list_len(nth(3, vrec));
                if (!(nf == 0)) {
                    panic!("{}", concat("Match error: variant ", concat(nm, concat(" expects ", concat(nf.to_string(), " fields, got 0")))));
                } else {
                    let tagk = nth(2, vrec);
                    if symbolp(vexpr) {
                        xa_mac_pt_cont(vec![
                            sym("and"),
                            vec![sym("__xa_b_vecp"), vexpr],
                            vec![
                                sym("and"),
                                vec![sym("__xa_b_fx="), vec![sym("__xa_b_vec-len"), vexpr], 1],
                                vec![sym("__xa_b_eq"), vec![sym("__xa_b_vec-ref"), vexpr, 0], tagk]
                            ]
                        ], allow_adt, kstk, stbl, gid)
                    } else {
                        let gp = xa_mac_gensym(gid);
                        let vs = head(gp);
                        let gid1 = tail(gp);
                        let hdr = vec![
                            sym("and"),
                            vec![sym("__xa_b_vecp"), vs],
                            vec![
                                sym("and"),
                                vec![sym("__xa_b_fx="), vec![sym("__xa_b_vec-len"), vs], 1],
                                vec![sym("__xa_b_eq"), vec![sym("__xa_b_vec-ref"), vs, 0], tagk]
                            ]
                        ];
                        xa_mac_pt_cont(hdr, allow_adt, cons(vec![2, vs, vexpr], kstk), stbl, gid1)
                    }
                }
            }
        }
    } else if pairp(pat).is_none() {
        xa_mac_pt_cont(vec![sym("__xa_b_equal"), vexpr, pat], allow_adt, kstk, stbl, gid)
    } else {
        let hd = head(pat);
        let args = tail(pat);
        if symbolp(hd).is_none() {
            panic!("{}", "match: invalid pattern");
        } else {
            let hn = string_downcase(hd.to_string());
            if (hn == "quote") {
                if (pairp(args) && tail(args).is_none()) {
                    xa_mac_pt_cont(xa_mac_pt_quote(pat, head(args), vexpr), allow_adt, kstk, stbl, gid)
                } else {
                    panic!("{}", "Match error: quote pattern expects 1 argument");
                }
            } else if (hn == "__xa_vec_lit") {
                xa_mac_pt_cont(vec![sym("__xa_b_equal"), vexpr, pat], allow_adt, kstk, stbl, gid)
            } else if (hn == "list") {
                xa_mac_pt_eval(xa_mac_desugar_list(args), vexpr, allow_adt, kstk, stbl, gid)
            } else {
                xa_mac_pt_compound(hn, args, vexpr, allow_adt, kstk, stbl, gid)
            }
        }
    }
}

/// Hoists a non-symbol scrutinee into a fresh gensym before compiling compound pattern tests so it evaluates once.
pub fn xa_mac_pt_compound(hn: Val, args: Val, vexpr: Val, allow_adt: Val, kstk: Val, stbl: Val, gid: Val) -> Val {
    if symbolp(vexpr) {
        xa_mac_pt_compound_sym(hn, args, vexpr, allow_adt, kstk, stbl, gid)
    } else {
        let gp = xa_mac_gensym(gid);
        let vs = head(gp);
        let gid1 = tail(gp);
        xa_mac_pt_compound_sym(hn, args, vs, allow_adt, cons(vec![2, vs, vexpr], kstk), stbl, gid1)
    }
}

/// Compiles structural predicates for `cons`, `vec`, `or`, struct, and ADT variant patterns with arity checking.
pub fn xa_mac_pt_compound_sym(hn: Val, args: Val, vs: Val, allow_adt: Val, kstk: Val, stbl: Val, gid: Val) -> Val {
    if (hn == "cons") {
        if (!(xa_list_len(args) == 2)) {
            panic!("{}", "match: cons pattern expects 2 args");
        } else {
            let p1 = head(args);
            let p2 = nth(1, args);
            let fr = vec![0, vec![vec![sym("__xa_b_pairp"), vs]], vec![cons(p2, vec![sym("__xa_b_cdr"), vs])]];
            xa_mac_pt_eval(p1, vec![sym("__xa_b_car"), vs], allow_adt, cons(fr, kstk), stbl, gid)
        }
    } else if (hn == "vec") {
        let k = xa_list_len(args);
        let hdr = vec![
            sym("and"),
            vec![sym("__xa_b_vecp"), vs],
            vec![sym("__xa_b_fx="), vec![sym("__xa_b_vec-len"), vs], k]
        ];
        if args.is_none() {
            xa_mac_pt_cont(hdr, allow_adt, kstk, stbl, gid)
        } else {
            let items = xa_mac_pt_vec_items(args, vs, 0, None);
            let fr = vec![0, vec![hdr], tail(items)];
            xa_mac_pt_eval(head(head(items)), tail(head(items)), allow_adt, cons(fr, kstk), stbl, gid)
        }
    } else if (hn == "or") {
        if args.is_none() {
            xa_mac_pt_cont(None, allow_adt, kstk, stbl, gid)
        } else {
            let items = xa_mac_pt_or_items(args, vs, None);
            let fr = vec![1, None, tail(items)];
            xa_mac_pt_eval(head(head(items)), tail(head(items)), allow_adt, cons(fr, kstk), stbl, gid)
        }
    } else {
        let shit = xa_avl_get(string_downcase(hn), stbl);
        if shit.is_none() {
            let vhit = xa_avl_get(concat("__data_var:", string_downcase(hn)), stbl);
            if vhit.is_none() {
                panic!("{}", concat("match: unknown pattern head: ", hn));
            } else {
                let vrec = tail(vhit);
                let tagk = nth(2, vrec);
                let nf = xa_list_len(nth(3, vrec));
                if (!(xa_list_len(args) == nf)) {
                    panic!("{}", concat("Match error: variant ", concat(string_downcase(hn), concat(" expects ", concat(nf.to_string(), concat(" fields, got ", xa_list_len(args).to_string()))))));
                } else {
                    let hdr = vec![
                        sym("and"),
                        vec![sym("__xa_plain_vec_p"), vs],
                        vec![
                            sym("and"),
                            vec![sym("__xa_b_fx="), vec![sym("__xa_b_vec-len"), vs], (nf + 1)],
                            vec![sym("__xa_b_eq"), vec![sym("__xa_b_vec-ref"), vs, 0], tagk]
                        ]
                    ];
                    if args.is_none() {
                        xa_mac_pt_cont(hdr, allow_adt, kstk, stbl, gid)
                    } else {
                        let items = xa_mac_pt_vec_items(args, vs, 1, None);
                        let fr = vec![0, vec![hdr], tail(items)];
                        xa_mac_pt_eval(head(head(items)), tail(head(items)), allow_adt, cons(fr, kstk), stbl, gid)
                    }
                }
            }
        } else {
            let tag = head(tail(shit));
            let nf = tail(tail(shit));
            let rhit = xa_avl_get(concat("__struct_raw:", string_downcase(hn)), stbl);
            let rk = (if rhit.is_none() { None } else { tail(rhit) });
            if (!(xa_list_len(args) == nf)) {
                panic!("{}", concat("match: wrong arity for struct ", hn));
            } else {
                let hdr = (if al_eq(rk, sym("f64")) { vec![sym("__xa_raw_f64_struct_p"), vs, nf, vec![sym("quote"), tag]] } else { (if al_eq(rk, sym("i64")) { vec![sym("__xa_raw_i64_struct_p"), vs, nf, vec![sym("quote"), tag]] } else { vec![
                    sym("and"),
                    vec![sym("__xa_plain_vec_p"), vs],
                    vec![
                        sym("and"),
                        vec![sym("__xa_b_fx="), vec![sym("__xa_b_vec-len"), vs], (nf + 1)],
                        vec![sym("__xa_b_eq"), vec![sym("__xa_b_vec-ref"), vs, 0], vec![sym("quote"), tag]]
                    ]
                ] }) });
                if args.is_none() {
                    xa_mac_pt_cont(hdr, allow_adt, kstk, stbl, gid)
                } else {
                    let items = xa_mac_pt_vec_items(args, vs, 1, None);
                    let fr = vec![0, vec![hdr], tail(items)];
                    xa_mac_pt_eval(head(head(items)), tail(head(items)), allow_adt, cons(fr, kstk), stbl, gid)
                }
            }
        }
    }
}

/// Continuation handler for `xa-mac-pt-eval` combining tests with `and`, `or`, or hoisted scrutinee `let` bindings.
pub fn xa_mac_pt_cont(val: Val, allow_adt: Val, kstk: Val, stbl: Val, gid: Val) -> Val {
    if kstk.is_none() {
        cons(val, gid)
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 0) {
            let done = nth(1, fr);
            let todo = nth(2, fr);
            let ndone = (if al_eq(val, true) { done } else { cons(val, done) });
            if todo.is_none() {
                xa_mac_pt_cont(xa_mac_mk_and(reverse(ndone)), allow_adt, rem, stbl, gid)
            } else {
                let nxt = head(todo);
                xa_mac_pt_eval(head(nxt), tail(nxt), allow_adt, cons(vec![0, ndone, tail(todo)], rem), stbl, gid)
            }
        } else if (kind == 1) {
            let done = nth(1, fr);
            let todo = nth(2, fr);
            let ndone = cons(val, done);
            if todo.is_none() {
                xa_mac_pt_cont(xa_mac_mk_or(reverse(ndone)), allow_adt, rem, stbl, gid)
            } else {
                let nxt = head(todo);
                xa_mac_pt_eval(head(nxt), tail(nxt), allow_adt, cons(vec![1, ndone, tail(todo)], rem), stbl, gid)
            }
        } else {
            let vs = nth(1, fr);
            let vexpr = nth(2, fr);
            let wrapped = (if al_eq(val, true) { true } else { vec![sym("let"), vec![vec![vs, vexpr]], val] });
            xa_mac_pt_cont(wrapped, allow_adt, rem, stbl, gid)
        }
    }
}

/// Pushes variable-bearing vector/struct/variant subpatterns onto the binding worklist with `__xa_b_vec-ref`
/// projections.
pub fn xa_mac_pb_push_vec(pats: Val, vs: Val, idx: Val, stk: Val) -> Val {
    if pats.is_none() {
        stk
    } else {
        let p = head(pats);
        let nstk = if al_truthy(&(xa_mac_pat_has_vars_p(p))) {
            cons(cons(p, vec![sym("__xa_b_vec-ref"), vs, idx]), stk)
        } else {
            stk
        };
        xa_mac_pb_push_vec(tail(pats), vs, (idx - 1), nstk)
    }
}

/// Field read of slot `idx` (1-based) of a matched ADT variant `vname` held in `vs`. A field with a declared type
/// reads through a 4-slot `(__xa_uniq nil read nil (quote (accessor type)))` marker: `xa-gtyp-eval-uniq` types the
/// binder exactly like the accessor call `(<variant>-<field> vs)`, and the annotation strip drops it before codegen.
pub fn xa_mac_adt_fld_proj(vs: Val, idx: Val, vname: Val, stbl: Val) -> Val {
    let proj = vec![sym("__xa_b_vec-ref"), vs, idx];
    let vrec = if (vname.is_none() || symbolp(vs).is_none()) {
        None
    } else {
        xa_sb_get_val(concat("__data_var:", vname), stbl)
    };
    let fnm = (if vrec.is_none() { None } else { xa_nth_safe((idx - 1), nth(3, vrec)) });
    let drec = (if fnm.is_none() { None } else { xa_sb_get_val(concat("__data_type:", nth(0, vrec)), stbl) });
    let raws = (if drec.is_none() { None } else { tail(assoc(vname, nth(5, drec))) });
    let rawt = (if pairp(raws) { xa_nth_safe((idx - 1), raws) } else { 0 });
    if (fnm.is_none() || rawt.is_none() || (rawt == 0)) {
        proj
    } else {
        let acc = string_to_symbol(concat(vname, concat("-", string_downcase(fnm.to_string()))));
        let hint = if (nth(4, drec)).is_none() {
            None
        } else {
            xa_mac_mfld_hint(rawt, nth(0, vrec), nth(4, drec), vs, stbl)
        };
        vec![
            sym("__xa_uniq"),
            None,
            proj,
            None,
            vec![
                sym("quote"),
                (if hint.is_none() { vec![acc, nth(0, vrec)] } else { vec![acc, nth(0, vrec), hint] })
            ]
        ]
    }
}

/// Instantiated raw field type of a generic ADT's field for the legacy mono pass, which cannot instantiate generic
/// accessors: the ADT parameters are replaced by the matched value's declared type arguments (` ?mvty:<v>`); nil when
/// any parameter stays unknown or the type mentions an effect token (only the generic checker models effects).
pub fn xa_mac_mfld_hint(rawt: Val, tname: Val, tps: Val, vs: Val, stbl: Val) -> Val {
    let srt = xa_sb_get_val(concat(" ?mvty:", vs.to_string()), stbl);
    let targs = if (pairp(srt) &&
            symbolp(head(srt)) &&
            (!head(srt).is_none()) &&
            (string_downcase(head(srt).to_string()) == tname)) {
        tail(srt)
    } else {
        None
    };
    let h = xa_mac_ty_subst_eval(rawt, tps, targs, None);
    if al_truthy(&(xa_mac_ty_opaque_p(vec![h], stbl))) {
        None
    } else {
        h
    }
}

/// True when a raw type worklist holds an unknown (0) slot, an effect token, or a type parameter of the enclosing
/// definition (a trait specialization rewrites those only inside type annotations) outside a quoted symbol.
pub fn xa_mac_ty_opaque_p(stk: Val, stbl: Val) -> Val {
    if stk.is_none() {
        None
    } else if (head(stk) == 0) {
        true
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        ((al_at(head(stk).to_string(), 0) == 33) ||
            al_truthy(&(xa_mac_fn_tparam_p(string_downcase(head(stk).to_string()), stbl))))) {
        true
    } else if (pairp(head(stk)) && (head(head(stk)) == sym("quote"))) {
        xa_mac_ty_opaque_p(tail(stk), stbl)
    } else if pairp(head(stk)) {
        xa_mac_ty_opaque_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), stbl)
    } else {
        xa_mac_ty_opaque_p(tail(stk), stbl)
    }
}

/// Explicit-stack substitution of ADT type parameters `tps` by `targs` at every position of a raw type (an
/// unbound parameter becomes 0); quoted symbols are left alone.
pub fn xa_mac_ty_subst_eval(rt: Val, tps: Val, targs: Val, kstk: Val) -> Val {
    if (symbolp(rt) && (!rt.is_none())) {
        xa_mac_ty_subst_cont(xa_mac_mat_targ_for(string_downcase(rt.to_string()), rt, tps, targs), tps, targs, kstk)
    } else if (pairp(rt) && (head(rt) == sym("quote"))) {
        xa_mac_ty_subst_cont(rt, tps, targs, kstk)
    } else if pairp(rt) {
        xa_mac_ty_subst_eval(head(rt), tps, targs, cons(vec![None, tail(rt)], kstk))
    } else {
        xa_mac_ty_subst_cont(rt, tps, targs, kstk)
    }
}

/// Continuation step of `xa-mac-ty-subst-eval` rebuilding each list once its elements are substituted.
pub fn xa_mac_ty_subst_cont(val: Val, tps: Val, targs: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let ndone = cons(val, nth(0, fr));
        let todo = nth(1, fr);
        if pairp(todo) {
            xa_mac_ty_subst_eval(head(todo), tps, targs, cons(vec![ndone, tail(todo)], tail(kstk)))
        } else {
            xa_mac_ty_subst_cont(xa_rev_prepend(ndone, todo), tps, targs, tail(kstk))
        }
    }
}

/// Records the declared raw type of a bound match value `vs` as ` ?mvty:<vs>` (from a typed scrutinee parameter or
/// from a field-read marker's instantiated hint), so nested field reads can instantiate generic field types.
pub fn xa_mac_mvty_note(vs: Val, ve: Val, stbl: Val) -> Val {
    let spec = (if (pairp(ve) && (head(ve) == sym("__xa_uniq"))) { xa_gtyp_mfld_spec(tail(ve)) } else { None });
    if (pairp(spec) && pairp(tail(tail(spec)))) {
        xa_avl_put(concat(" ?mvty:", vs.to_string()), nth(2, spec), stbl)
    } else {
        stbl
    }
}

/// Pushes variable-bearing ADT variant field subpatterns (last field first) paired with typed field reads.
pub fn xa_mac_pb_push_adt(pats: Val, vs: Val, idx: Val, vname: Val, stbl: Val, stk: Val) -> Val {
    if pats.is_none() {
        stk
    } else {
        let p = head(pats);
        let nstk = if al_truthy(&(xa_mac_pat_has_vars_p(p))) {
            cons(cons(p, xa_mac_adt_fld_proj(vs, idx, vname, stbl)), stk)
        } else {
            stk
        };
        xa_mac_pb_push_adt(tail(pats), vs, (idx - 1), vname, stbl, nstk)
    }
}

/// Explicit-stack extractor producing `let*` variable bindings from a matched pattern without re-testing structure.
pub fn xa_mac_pb_loop(stk: Val, allow_adt: Val, bnds: Val, stbl: Val, gid: Val) -> Val {
    if stk.is_none() {
        cons(reverse(bnds), gid)
    } else {
        let top = head(stk);
        let rem = tail(stk);
        let p = head(top);
        let ve = tail(top);
        if al_truthy(&(if al_truthy(&(xa_mac_pat_is_var_p(p))) {
            (
                allow_adt.is_none() ||
                (xa_sb_has_p(concat("__data_var:", string_downcase(p.to_string())), stbl)).is_none()
            )
        } else {
            None
        })) {
            xa_mac_pb_loop(rem, allow_adt, cons(vec![p, ve], bnds), stbl, gid)
        } else if pairp(p).is_none() {
            xa_mac_pb_loop(rem, allow_adt, bnds, stbl, gid)
        } else {
            let hd = head(p);
            let args = tail(p);
            if symbolp(hd).is_none() {
                xa_mac_pb_loop(rem, allow_adt, bnds, stbl, gid)
            } else {
                let hn = string_downcase(hd.to_string());
                if ((hn == "quote") || (hn == "__xa_vec_lit") || (hn == "or")) {
                    xa_mac_pb_loop(rem, allow_adt, bnds, stbl, gid)
                } else if (hn == "list") {
                    xa_mac_pb_loop(cons(cons(xa_mac_desugar_list(args), ve), rem), allow_adt, bnds, stbl, gid)
                } else if xa_mac_pat_has_vars_p(p).is_none() {
                    xa_mac_pb_loop(rem, allow_adt, bnds, stbl, gid)
                } else {
                    xa_mac_pb_compound(hn, args, ve, rem, allow_adt, bnds, stbl, gid)
                }
            }
        }
    }
}

/// Binds a non-symbol projection expression to a gensym before destructuring its subpatterns.
pub fn xa_mac_pb_compound(hn: Val, args: Val, ve: Val, rem: Val, allow_adt: Val, bnds: Val, stbl: Val, gid: Val) -> Val {
    if symbolp(ve) {
        xa_mac_pb_compound_sym(hn, args, ve, rem, allow_adt, bnds, stbl, gid)
    } else {
        let gp = xa_mac_gensym(gid);
        let vs = head(gp);
        let gid1 = tail(gp);
        xa_mac_pb_compound_sym(hn, args, vs, rem, allow_adt, cons(vec![vs, ve], bnds), xa_mac_mvty_note(vs, ve, stbl), gid1)
    }
}

/// Dispatches subpattern binding extraction for `cons`, `vec`, struct, and ADT variant patterns.
pub fn xa_mac_pb_compound_sym(hn: Val, args: Val, vs: Val, rem: Val, allow_adt: Val, bnds: Val, stbl: Val, gid: Val) -> Val {
    if (hn == "cons") {
        let p1 = head(args);
        let p2 = nth(1, args);
        let s1 = if al_truthy(&(xa_mac_pat_has_vars_p(p2))) {
            cons(cons(p2, vec![sym("__xa_b_cdr"), vs]), rem)
        } else {
            rem
        };
        let s2 = if al_truthy(&(xa_mac_pat_has_vars_p(p1))) {
            cons(cons(p1, vec![sym("__xa_b_car"), vs]), s1)
        } else {
            s1
        };
        xa_mac_pb_loop(s2, allow_adt, bnds, stbl, gid)
    } else if (hn == "vec") {
        let k = xa_list_len(args);
        let s1 = xa_mac_pb_push_vec(reverse(args), vs, (k - 1), rem);
        xa_mac_pb_loop(s1, allow_adt, bnds, stbl, gid)
    } else {
        let shit = xa_avl_get(string_downcase(hn), stbl);
        if shit.is_none() {
            let vhit = xa_avl_get(concat("__data_var:", string_downcase(hn)), stbl);
            if vhit.is_none() {
                xa_mac_pb_loop(rem, allow_adt, bnds, stbl, gid)
            } else {
                let nf = xa_list_len(nth(3, tail(vhit)));
                let s1 = xa_mac_pb_push_adt(reverse(args), vs, nf, string_downcase(hn), stbl, rem);
                xa_mac_pb_loop(s1, allow_adt, bnds, stbl, gid)
            }
        } else {
            let nf = tail(tail(shit));
            let s1 = xa_mac_pb_push_vec(reverse(args), vs, nf, rem);
            xa_mac_pb_loop(s1, allow_adt, bnds, stbl, gid)
        }
    }
}

/// Wraps a match arm body in a `let*` for all bindings of an `or`-free pattern (no-op when no variables are bound).
pub fn xa_mac_bind_simple(pat: Val, vsym: Val, allow_adt: Val, body: Val, stbl: Val, gid: Val) -> Val {
    if xa_mac_pat_has_vars_p(pat).is_none() {
        cons(body, gid)
    } else {
        let res = xa_mac_pb_loop(vec![cons(pat, vsym)], allow_adt, None, stbl, gid);
        let bnds = head(res);
        let gid1 = tail(res);
        if bnds.is_none() {
            cons(body, gid1)
        } else {
            cons(vec![sym("let*"), bnds, body], gid1)
        }
    }
}

/// Rewrites a bare top-level `else` clause head to the non-binding wildcard `_` (in every `match` and
/// `recv-match`); an `else` nested inside a pattern stays an ordinary binding variable.
pub fn xa_mac_norm_top_else(pat: Val) -> Val {
    if (symbolp(pat) && (!pat.is_none()) && (string_downcase(pat.to_string()) == "else")) {
        sym("_")
    } else {
        pat
    }
}

/// Splits a `match` clause `(pat [:when guard] body...)` into `(pat has-guard guard body)` and validates its shape.
pub fn xa_mac_split_match_clause(cl: Val) -> Val {
    if (pairp(cl).is_none() || xa_mac_proper_list_p(cl).is_none()) {
        panic!("{}", "Match error: invalid match clause");
    } else {
        let pat = xa_mac_norm_top_else(head(cl));
        let crest = tail(cl);
        if (pairp(crest) && symbolp(head(crest)) && (string_downcase(head(crest).to_string()) == ":when")) {
            if pairp(tail(crest)).is_none() {
                panic!("{}", "Match error: :when expects guard expression");
            } else if pairp(tail(tail(crest))).is_none() {
                panic!("{}", "Match error: missing body after :when guard");
            } else {
                vec![pat, true, nth(1, crest), tail(tail(crest))]
            }
        } else {
            vec![pat, None, true, crest]
        }
    }
}

/// Checks whether every key in a list is present in an AVL set for `or`-pattern binder equality verification.
pub fn xa_mac_avl_subset_p(ks: Val, b: Val) -> Val {
    if ks.is_none() {
        true
    } else if (xa_sb_has_p(head(ks), b)).is_none() {
        None
    } else {
        xa_mac_avl_subset_p(tail(ks), b)
    }
}

/// Tests whether two AVL variable sets contain identical keys.
pub fn xa_mac_avl_set_eq_p(a: Val, b: Val) -> Val {
    let la = (if a.is_none() { 0 } else { a.len() });
    let lb = (if b.is_none() { 0 } else { b.len() });
    if (!(la == lb)) {
        None
    } else if (la == 0) {
        true
    } else {
        xa_mac_avl_subset_p(map_keys(a), b)
    }
}

/// Distinguishes a pattern binding variable from a nullary ADT variant constructor name.
pub fn xa_mac_pat_var_sym_p(p: Val, allow_adt: Val, stbl: Val) -> Val {
    if al_truthy(&(xa_mac_pat_is_var_p(p))) {
        if al_truthy(&(allow_adt)) {
            (xa_sb_has_p(concat("__data_var:", string_downcase(p.to_string())), stbl)).is_none()
        } else {
            true
        }
    } else {
        None
    }
}

/// Collects the AVL set of variables bound by a pattern (sampling the first alternative of each `or`-pattern).
pub fn xa_mac_pat_flat_vars_loop(stk: Val, allow_adt: Val, stbl: Val, vset: Val) -> Val {
    if stk.is_none() {
        vset
    } else {
        let p = head(stk);
        let rem = tail(stk);
        if al_truthy(&(xa_mac_pat_var_sym_p(p, allow_adt, stbl))) {
            xa_mac_pat_flat_vars_loop(rem, allow_adt, stbl, xa_avl_put(string_downcase(p.to_string()), p.to_string(), vset))
        } else if pairp(p).is_none() {
            xa_mac_pat_flat_vars_loop(rem, allow_adt, stbl, vset)
        } else {
            let hd = head(p);
            if symbolp(hd).is_none() {
                xa_mac_pat_flat_vars_loop(rem, allow_adt, stbl, vset)
            } else {
                let hn = string_downcase(hd.to_string());
                if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                    xa_mac_pat_flat_vars_loop(rem, allow_adt, stbl, vset)
                } else if (hn == "or") {
                    if pairp(tail(p)) {
                        xa_mac_pat_flat_vars_loop(cons(head(tail(p)), rem), allow_adt, stbl, vset)
                    } else {
                        xa_mac_pat_flat_vars_loop(rem, allow_adt, stbl, vset)
                    }
                } else {
                    xa_mac_pat_flat_vars_loop(xa_rev_prepend(tail(p), rem), allow_adt, stbl, vset)
                }
            }
        }
    }
}

/// Prepends all values for the given key list from a map/tree onto the accumulator for `xa-mac-avl-vals-stk`.
pub fn xa_mac_avl_vals_collect(ks: Val, tr: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_mac_avl_vals_collect(tail(ks), tr, cons(tr.get(head(ks)), acc))
    }
}

/// Explicit-stack traversal returning all values stored in an AVL tree.
pub fn xa_mac_avl_vals_stk(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let tr = head(stk);
        let rem = tail(stk);
        if tr.is_none() {
            xa_mac_avl_vals_stk(rem, acc)
        } else {
            xa_mac_avl_vals_stk(rem, xa_mac_avl_vals_collect(map_keys(tr), tr, acc))
        }
    }
}

/// Explicit-stack scan collecting the alternative lists of every `or`-subpattern for binder consistency checks.
pub fn xa_mac_collect_ors_loop(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let p = head(stk);
        let rem = tail(stk);
        if (pairp(p).is_none() || symbolp(head(p)).is_none()) {
            xa_mac_collect_ors_loop(rem, acc)
        } else {
            let hn = string_downcase(head(p).to_string());
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                xa_mac_collect_ors_loop(rem, acc)
            } else {
                let nacc = (if (hn == "or") { cons(tail(p), acc) } else { acc });
                xa_mac_collect_ors_loop(xa_rev_prepend(tail(p), rem), nacc)
            }
        }
    }
}

/// Verifies every remaining alternative of an `or`-pattern binds the exact same variable set as the first.
pub fn xa_mac_check_or_alts_loop(alts: Val, ref_: Val, allow_adt: Val, stbl: Val) -> Val {
    if alts.is_none() {
        true
    } else {
        let vi = xa_mac_pat_flat_vars_loop(vec![head(alts)], allow_adt, stbl, None);
        if al_truthy(&(xa_mac_avl_set_eq_p(ref_, vi))) {
            xa_mac_check_or_alts_loop(tail(alts), ref_, allow_adt, stbl)
        } else {
            panic!("{}", "Match error: or-pattern alternatives must bind identical variables");
        }
    }
}

/// Validates one `or`-pattern is a non-empty proper list whose alternatives all bind identical variables.
pub fn xa_mac_check_one_or(args: Val, allow_adt: Val, stbl: Val) -> Val {
    if (xa_mac_proper_list_p(args).is_none() || args.is_none()) {
        panic!("{}", "Match error: invalid or-pattern");
    } else {
        let ref_ = xa_mac_pat_flat_vars_loop(vec![head(args)], allow_adt, stbl, None);
        xa_mac_check_or_alts_loop(tail(args), ref_, allow_adt, stbl)
    }
}

/// Iteratively validates all `or`-subpatterns collected from a match arm.
pub fn xa_mac_check_or_list_loop(ors: Val, allow_adt: Val, stbl: Val) -> Val {
    if ors.is_none() {
        true
    } else {
        let _ok = xa_mac_check_one_or(head(ors), allow_adt, stbl);
        xa_mac_check_or_list_loop(tail(ors), allow_adt, stbl)
    }
}

/// Enforces the invariant that all alternatives of every `or`-pattern in a clause bind the same variables.
pub fn xa_mac_check_or_vars_pat(pat: Val, allow_adt: Val, stbl: Val) -> Val {
    xa_mac_check_or_list_loop(xa_mac_collect_ors_loop(vec![pat], None), allow_adt, stbl)
}

/// Explicit-stack scan detecting whether any `or`-subpattern binds variables.
pub fn xa_mac_pat_has_or_vars_loop(stk: Val, allow_adt: Val, stbl: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let p = head(stk);
        let rem = tail(stk);
        if (pairp(p).is_none() || symbolp(head(p)).is_none()) {
            xa_mac_pat_has_or_vars_loop(rem, allow_adt, stbl)
        } else {
            let hn = string_downcase(head(p).to_string());
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                xa_mac_pat_has_or_vars_loop(rem, allow_adt, stbl)
            } else if (hn == "or") {
                if (!((xa_mac_pat_flat_vars_loop(vec![p], allow_adt, stbl, None)).is_none())) {
                    true
                } else {
                    xa_mac_pat_has_or_vars_loop(rem, allow_adt, stbl)
                }
            } else {
                xa_mac_pat_has_or_vars_loop(xa_rev_prepend(tail(p), rem), allow_adt, stbl)
            }
        }
    }
}

/// Predicate deciding whether a pattern needs `or`-pattern binding distribution.
pub fn xa_mac_pat_has_or_vars_p(pat: Val, allow_adt: Val, stbl: Val) -> Val {
    xa_mac_pat_has_or_vars_loop(vec![pat], allow_adt, stbl)
}

/// Substitutes each alternative of a located `or`-subpattern back into its surrounding zipper context.
pub fn xa_mac_pat_plug_or_alts(alts: Val, ctx: Val, acc: Val) -> Val {
    if alts.is_none() {
        reverse(acc)
    } else {
        xa_mac_pat_plug_or_alts(tail(alts), ctx, cons(xa_mac_pat_plug_ctx(head(alts), ctx), acc))
    }
}

/// Rebuilds a pattern by zipping a replacement subpattern back through its enclosing list frames.
pub fn xa_mac_pat_plug_ctx(val: Val, ctx: Val) -> Val {
    if ctx.is_none() {
        val
    } else {
        let fr = head(ctx);
        let done = nth(0, fr);
        let todo = nth(1, fr);
        xa_mac_pat_plug_ctx(xa_rev_prepend(done, cons(val, todo)), tail(ctx))
    }
}

/// Explicit-zipper search finding the leftmost `or`-subpattern and returning its one-step distributed expansion.
pub fn xa_mac_pat_find_or(cur: Val, ctx: Val, stk: Val) -> Val {
    if pairp(cur) {
        let hd = head(cur);
        if (symbolp(hd) &&
            ((string_downcase(hd.to_string()) == "quote") || (hd.to_string() == "__xa_vec_lit"))) {
            xa_mac_pat_find_or_cont(cur, ctx, stk)
        } else if (symbolp(hd) && (string_downcase(hd.to_string()) == "or")) {
            xa_mac_pat_plug_or_alts(tail(cur), ctx, None)
        } else {
            xa_mac_pat_find_or(head(cur), cons(vec![None, tail(cur)], ctx), stk)
        }
    } else {
        xa_mac_pat_find_or_cont(cur, ctx, stk)
    }
}

/// Continuation step of `xa-mac-pat-find-or` moving across sibling pattern elements and ascending zipper frames.
pub fn xa_mac_pat_find_or_cont(val: Val, ctx: Val, stk: Val) -> Val {
    if ctx.is_none() {
        None
    } else {
        let fr = head(ctx);
        let ndone = cons(val, nth(0, fr));
        let todo = nth(1, fr);
        if pairp(todo) {
            xa_mac_pat_find_or(head(todo), cons(vec![ndone, tail(todo)], tail(ctx)), stk)
        } else {
            xa_mac_pat_find_or_cont(reverse(ndone), tail(ctx), stk)
        }
    }
}

/// Distributes nested `or`-patterns into a flat disjunct list, rejecting expansions exceeding 128 branches.
pub fn xa_mac_pat_dist_ors(todo: Val, done: Val, cnt: Val) -> Val {
    if todo.is_none() {
        reverse(done)
    } else {
        let p = head(todo);
        let expanded = xa_mac_pat_find_or(p, None, None);
        if expanded.is_none() {
            xa_mac_pat_dist_ors(tail(todo), cons(p, done), cnt)
        } else {
            let nc = (cnt + xa_list_len(expanded));
            if (nc > 128) {
                panic!("{}", "Match error: or-pattern expansion exceeds 128 branches");
            } else {
                xa_mac_pat_dist_ors(xa_append_fast(expanded, tail(todo)), done, nc)
            }
        }
    }
}

/// Converts a list of variable-name strings into symbols for multi-value `or`-pattern bindings.
pub fn xa_mac_strs_to_syms(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_mac_strs_to_syms(tail(xs), cons(string_to_symbol(head(xs)), acc))
    }
}

/// Constructs a list of `n` `nil` values used as failure defaults in `mv-let` `or`-pattern matching.
pub fn xa_mac_mk_nils(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_mac_mk_nils((n - 1), cons(None, acc))
    }
}

/// Builds `let` bindings unpacking matched `or`-pattern variables from a boxed vector when > 7 variables are bound.
pub fn xa_mac_vec_pack_bnds(vsyms: Val, pkgsym: Val, idx: Val, acc: Val) -> Val {
    if vsyms.is_none() {
        reverse(acc)
    } else {
        xa_mac_vec_pack_bnds(tail(vsyms), pkgsym, (idx + 1), cons(vec![head(vsyms), vec![sym("__xa_b_vec-ref"), pkgsym, idx]], acc))
    }
}

/// Generates an `if` cascade testing each `or` disjunct and returning bound variables on the first match.
pub fn xa_mac_or_vals_loop(rdisjs: Val, vsym: Val, allow_adt: Val, succ_vals: Val, stbl: Val, gid: Val, acc: Val) -> Val {
    if rdisjs.is_none() {
        cons(acc, gid)
    } else {
        let dj = head(rdisjs);
        let tr = xa_mac_pt_eval(dj, vsym, allow_adt, None, stbl, gid);
        let tst = head(tr);
        let gid1 = tail(tr);
        let br = xa_mac_bind_simple(dj, vsym, allow_adt, succ_vals, stbl, gid1);
        let bexpr = head(br);
        let gid2 = tail(br);
        let nacc = (if al_eq(tst, true) { bexpr } else { vec![sym("if"), tst, bexpr, acc] });
        xa_mac_or_vals_loop(tail(rdisjs), vsym, allow_adt, succ_vals, stbl, gid2, nacc)
    }
}

/// Compiles a disjunction of variable-free ADT variant field tests into a single boolean predicate.
pub fn xa_mac_adt_or_tests(disjs: Val, vsym: Val, stbl: Val, gid: Val, acc: Val) -> Val {
    if disjs.is_none() {
        cons(xa_mac_mk_or(reverse(acc)), gid)
    } else {
        let fr = xa_mac_adt_fields_eval(head(disjs), vsym, 1, stbl, gid, None);
        xa_mac_adt_or_tests(tail(disjs), vsym, stbl, tail(fr), cons(head(fr), acc))
    }
}

/// Gives each selected pattern value a hidden slot so fallthrough retains the enclosing lexical scope.
pub fn xa_mac_or_mv_slots(vars: Val, gid: Val, slots: Val, bnds: Val) -> Val {
    if vars.is_none() {
        vec![reverse(slots), reverse(bnds), gid]
    } else {
        let gp = xa_mac_gensym(gid);
        xa_mac_or_mv_slots(tail(vars), tail(gp), cons(head(gp), slots), cons(vec![head(vars), head(gp)], bnds))
    }
}

/// Projects the immutable bindings for the guard and accepted body while keeping both continuations in tail position.
pub fn xa_mac_or_selected_arm(ok: Val, bnds: Val, hasg: Val, guard: Val, body: Val, fallback: Val) -> Val {
    let test = (if al_truthy(&(hasg)) { vec![sym("if"), ok, vec![sym("let"), bnds, guard], None] } else { ok });
    vec![sym("if"), test, vec![sym("let"), bnds, body], fallback]
}

/// Compiles a variable-bearing `or`-pattern without duplicating the arm body (`mv-let` for <= 7 vars, packed vec above).
pub fn xa_mac_or_bind_once(disjs: Val, vsym: Val, allow_adt: Val, vnames: Val, hasg: Val, guard: Val, body: Val, next_acc: Val, stbl: Val, gid: Val, isadt: Val) -> Val {
    let vsyms = xa_mac_strs_to_syms(vnames, None);
    if vsyms.is_none() {
        let tr = if al_truthy(&(isadt)) {
            xa_mac_adt_or_tests(disjs, vsym, stbl, gid, None)
        } else {
            xa_mac_pt_eval((if tail(disjs).is_none() { head(disjs) } else { cons(sym("or"), disjs) }), vsym, allow_adt, None, stbl, gid)
        };
        let tst = head(tr);
        let gid1 = tail(tr);
        let ft = if al_truthy(&(hasg)) {
            (if al_eq(tst, true) { guard } else { vec![sym("and"), tst, guard] })
        } else {
            tst
        };
        cons((if al_eq(ft, true) { body } else { vec![sym("if"), ft, body, next_acc] }), gid1)
    } else if (xa_list_len(vsyms) <= 7) {
        let gp = xa_mac_gensym(gid);
        let oksym = head(gp);
        let gid1 = tail(gp);
        let defvals = cons(sym("values"), xa_mac_mk_nils((xa_list_len(vsyms) + 1), None));
        let succvals = cons(sym("values"), cons(vec![sym("quote"), true], vsyms));
        let mr = if al_truthy(&(isadt)) {
            xa_mac_adt_sub_or_vals(reverse(disjs), vsym, succvals, stbl, gid1, defvals)
        } else {
            xa_mac_or_vals_loop(reverse(disjs), vsym, allow_adt, succvals, stbl, gid1, defvals)
        };
        let slots = xa_mac_or_mv_slots(vsyms, tail(mr), None, None);
        let arm = xa_mac_or_selected_arm(oksym, nth(1, slots), hasg, guard, body, next_acc);
        cons(vec![sym("mv-let"), cons(oksym, head(slots)), head(mr), arm], nth(2, slots))
    } else {
        let gp = xa_mac_gensym(gid);
        let pkgsym = head(gp);
        let gid1 = tail(gp);
        let succpkg = cons(sym("__xa_b_vec"), cons(vec![sym("quote"), true], vsyms));
        let mr = if al_truthy(&(isadt)) {
            xa_mac_adt_sub_or_vals(reverse(disjs), vsym, succpkg, stbl, gid1, None)
        } else {
            xa_mac_or_vals_loop(reverse(disjs), vsym, allow_adt, succpkg, stbl, gid1, None)
        };
        let bnds = xa_mac_vec_pack_bnds(vsyms, pkgsym, 1, None);
        cons(
            vec![
                sym("let"),
                vec![vec![pkgsym, head(mr)]],
                xa_mac_or_selected_arm(pkgsym, bnds, hasg, guard, body, next_acc)
            ],
            tail(mr)
        )
    }
}

/// Top-level pattern binder for `bind` and match arms, routing variable-bearing `or`-patterns through
/// `xa-mac-or-bind-once`.
pub fn xa_mac_pat_bind(pat: Val, vsym: Val, allow_adt: Val, body: Val, stbl: Val, gid: Val) -> Val {
    if xa_mac_pat_has_vars_p(pat).is_none() {
        cons(body, gid)
    } else if al_truthy(&(xa_mac_pat_has_or_vars_p(pat, allow_adt, stbl))) {
        let disjs = xa_mac_pat_dist_ors(vec![pat], None, 0);
        let vnames = reverse(xa_mac_avl_vals_stk(vec![xa_mac_pat_flat_vars_loop(vec![pat], allow_adt, stbl, None)], None));
        xa_mac_or_bind_once(disjs, vsym, allow_adt, vnames, None, true, body, None, stbl, gid, None)
    } else {
        xa_mac_bind_simple(pat, vsym, allow_adt, body, stbl, gid)
    }
}

/// Compiles one `match` arm (plain, `:when`-guarded, or variable-bearing `or`-pattern) into an `if`/`let*` branch.
pub fn xa_mac_match_clause_one(pat: Val, hasg: Val, guard: Val, body: Val, vsym: Val, allow_adt: Val, stbl: Val, gid: Val, next_acc: Val) -> Val {
    if (xa_mac_pat_has_or_vars_p(pat, allow_adt, stbl)).is_none() {
        let tr = xa_mac_pt_eval(pat, vsym, allow_adt, None, stbl, gid);
        let tst = head(tr);
        let gid1 = tail(tr);
        if hasg.is_none() {
            let br = xa_mac_pat_bind(pat, vsym, allow_adt, body, stbl, gid1);
            let bexpr = head(br);
            let gid2 = tail(br);
            cons((if al_eq(tst, true) { bexpr } else { vec![sym("if"), tst, bexpr, next_acc] }), gid2)
        } else {
            let res = xa_mac_pb_loop(vec![cons(pat, vsym)], allow_adt, None, stbl, gid1);
            let bnds = head(res);
            let gid2 = tail(res);
            if bnds.is_none() {
                let ft = (if al_eq(tst, true) { guard } else { vec![sym("and"), tst, guard] });
                cons(vec![sym("if"), ft, body, next_acc], gid2)
            } else {
                let gc = vec![sym("let*"), bnds, vec![sym("if"), guard, true, None]];
                let ft = (if al_eq(tst, true) { gc } else { vec![sym("if"), tst, gc, None] });
                let tb = vec![sym("let*"), bnds, body];
                cons(vec![sym("if"), ft, tb, next_acc], gid2)
            }
        }
    } else {
        let disjs = xa_mac_pat_dist_ors(vec![pat], None, 0);
        let vnames = reverse(xa_mac_avl_vals_stk(vec![xa_mac_pat_flat_vars_loop(vec![pat], allow_adt, stbl, None)], None));
        xa_mac_or_bind_once(disjs, vsym, allow_adt, vnames, hasg, guard, body, next_acc, stbl, gid, None)
    }
}

/// Right-folds reversed split `match` clauses into an `if` chain while enforcing sandbox AST size caps per arm.
pub fn xa_mac_match_scls_loop(rscls: Val, vsym: Val, allow_adt: Val, stbl: Val, gid: Val, acc: Val) -> Val {
    if rscls.is_none() {
        cons(acc, gid)
    } else {
        let scl = head(rscls);
        let pat = nth(0, scl);
        let hasg = nth(1, scl);
        let guard = nth(2, scl);
        let body = xa_mac_mk_progn(nth(3, scl));
        let mr = xa_mac_match_clause_one(pat, hasg, guard, body, vsym, allow_adt, stbl, gid, acc);
        let _chk = xa_mac_sbx_chk(head(mr), stbl);
        xa_mac_match_scls_loop(tail(rscls), vsym, allow_adt, stbl, tail(mr), head(mr))
    }
}

/// Pre-parses all raw `match` clauses into `(pat has-guard guard body)` tuples.
pub fn xa_mac_split_all_clauses(clauses: Val, acc: Val) -> Val {
    if clauses.is_none() {
        reverse(acc)
    } else {
        xa_mac_split_all_clauses(tail(clauses), cons(xa_mac_split_match_clause(head(clauses)), acc))
    }
}

/// Tail-recursive proper-list predicate used across `match` and ADT pattern validation.
pub fn xa_mac_proper_list_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        xa_mac_proper_list_p(tail(xs))
    } else {
        None
    }
}

/// Explicit-stack scan finding whether a top-level pattern (including `or` branches) names an ADT variant.
pub fn xa_mac_adt_detect_pat(stk: Val, stbl: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let pat = head(stk);
        let rem = tail(stk);
        if (pairp(pat) && symbolp(head(pat))) {
            let hn = string_downcase(head(pat).to_string());
            if (hn == "or") {
                xa_mac_adt_detect_pat(xa_append_fast((if al_truthy(&(xa_mac_proper_list_p(tail(pat)))) { tail(pat) } else { None }), rem), stbl)
            } else {
                let vhit = xa_avl_get(concat("__data_var:", hn), stbl);
                if vhit.is_none() {
                    xa_mac_adt_detect_pat(rem, stbl)
                } else {
                    let vrec = tail(vhit);
                    vec![head(vrec), nth(5, vrec)]
                }
            }
        } else if symbolp(pat) {
            let sn = string_downcase(pat.to_string());
            if ((sn == "_") || (sn == "else") || (sn == "t") || (sn == "nil")) {
                xa_mac_adt_detect_pat(rem, stbl)
            } else {
                let vhit = xa_avl_get(concat("__data_var:", sn), stbl);
                if vhit.is_none() {
                    xa_mac_adt_detect_pat(rem, stbl)
                } else {
                    let vrec = tail(vhit);
                    vec![head(vrec), nth(5, vrec)]
                }
            }
        } else {
            xa_mac_adt_detect_pat(rem, stbl)
        }
    }
}

/// Detects whether a `match` targets an ADT so exhaustiveness checking and `case` jump-table lowering can run.
pub fn xa_mac_adt_detect(clauses: Val, stbl: Val) -> Val {
    if clauses.is_none() {
        None
    } else {
        let cl = head(clauses);
        let hit = (if pairp(cl) { xa_mac_adt_detect_pat(vec![head(cl)], stbl) } else { None });
        if hit.is_none() {
            xa_mac_adt_detect(tail(clauses), stbl)
        } else {
            hit
        }
    }
}

/// Explicit-stack scan checking whether an ADT variant appears at any depth inside a pattern.
pub fn xa_mac_has_any_adt_pat(stk: Val, stbl: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let pat = head(stk);
        let rem = tail(stk);
        if (pairp(pat) && symbolp(head(pat))) {
            let hn = string_downcase(head(pat).to_string());
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                xa_mac_has_any_adt_pat(rem, stbl)
            } else if (!((xa_sb_has_p(concat("__data_var:", hn), stbl)).is_none())) {
                true
            } else {
                xa_mac_has_any_adt_pat(xa_append_fast((if al_truthy(&(xa_mac_proper_list_p(tail(pat)))) { tail(pat) } else { None }), rem), stbl)
            }
        } else if symbolp(pat) {
            let sn = string_downcase(pat.to_string());
            if ((sn == "_") || (sn == "else") || (sn == "t") || (sn == "nil")) {
                xa_mac_has_any_adt_pat(rem, stbl)
            } else if (!((xa_sb_has_p(concat("__data_var:", sn), stbl)).is_none())) {
                true
            } else {
                xa_mac_has_any_adt_pat(rem, stbl)
            }
        } else {
            xa_mac_has_any_adt_pat(rem, stbl)
        }
    }
}

/// Reports whether any clause in a `match` mentions an ADT variant anywhere inside its pattern.
pub fn xa_mac_has_any_adt_p(clauses: Val, stbl: Val) -> Val {
    if clauses.is_none() {
        None
    } else {
        let cl = head(clauses);
        if (pairp(cl) && al_truthy(&(xa_mac_has_any_adt_pat(vec![head(cl)], stbl)))) {
            true
        } else {
            xa_mac_has_any_adt_p(tail(clauses), stbl)
        }
    }
}

/// Reports whether any parsed `recv-match` clause mentions an ADT variant anywhere inside its pattern.
pub fn xa_mac_has_any_adt_recv(pcls: Val, stbl: Val) -> Val {
    if pcls.is_none() {
        None
    } else {
        let cl = head(pcls);
        if (pairp(cl) &&
            pairp(head(cl)) &&
            al_truthy(&(xa_mac_has_any_adt_pat(vec![head(head(cl))], stbl)))) {
            true
        } else {
            xa_mac_has_any_adt_recv(tail(pcls), stbl)
        }
    }
}

/// Structural equality check detecting duplicate unguarded ADT variant patterns in earlier match arms.
pub fn xa_mac_adt_pat_in_list_p(p: Val, ps: Val) -> Val {
    if ps.is_none() {
        None
    } else if (p == head(ps)) {
        true
    } else {
        xa_mac_adt_pat_in_list_p(p, tail(ps))
    }
}

/// Checks whether an ADT variant pattern's fields are all plain variables/wildcards (no literals or nested
/// constructors).
pub fn xa_mac_adt_simple_fields_p(pats: Val, stbl: Val) -> Val {
    if pats.is_none() {
        true
    } else {
        let p = head(pats);
        if symbolp(p) {
            let nm = string_downcase(p.to_string());
            if ((nm == "nil") || (nm == "t")) {
                None
            } else if (!((xa_sb_has_p(concat("__data_var:", nm), stbl)).is_none())) {
                None
            } else {
                xa_mac_adt_simple_fields_p(tail(pats), stbl)
            }
        } else {
            None
        }
    }
}

/// Normalizes top-level `t`/`else` catch-all patterns in an ADT `match` to `_` before validation and
/// exhaustiveness checks.
pub fn xa_mac_adt_norm_scls(scls: Val, acc: Val) -> Val {
    if scls.is_none() {
        reverse(acc)
    } else {
        let scl = head(scls);
        let pat = nth(0, scl);
        let npat = if (symbolp(pat) &&
                ((string_downcase(pat.to_string()) == "t") || (string_downcase(pat.to_string()) == "else"))) {
            sym("_")
        } else {
            pat
        };
        xa_mac_adt_norm_scls(tail(scls), cons(vec![npat, nth(1, scl), nth(2, scl), nth(3, scl)], acc))
    }
}

/// Generates `let` bindings projecting each non-wildcard field of a simple ADT variant pattern via typed field reads.
pub fn xa_mac_adt_build_bnds(pats: Val, vsym: Val, idx: Val, vname: Val, stbl: Val, acc: Val) -> Val {
    if pats.is_none() {
        reverse(acc)
    } else {
        let p = head(pats);
        let nacc = if (p.to_string() == "_") {
            acc
        } else {
            cons(vec![p, xa_mac_adt_fld_proj(vsym, idx, vname, stbl)], acc)
        };
        xa_mac_adt_build_bnds(tail(pats), vsym, (idx + 1), vname, stbl, nacc)
    }
}

/// Tests whether a Maranget pattern-matrix cell is a wildcard/binding variable rather than a literal or nullary variant.
pub fn xa_mac_mat_is_wild_p(p: Val, stbl: Val) -> Val {
    if symbolp(p) {
        let sn = string_downcase(p.to_string());
        if (sn == "_") {
            true
        } else if ((sn == "nil") || (sn == "t")) {
            None
        } else {
            (xa_sb_has_p(concat("__data_var:", sn), stbl)).is_none()
        }
    } else {
        None
    }
}

/// Checks whether every cell in a pattern-matrix row is a wildcard, making that row unconditionally matching.
pub fn xa_mac_mat_row_wild_p(row: Val, stbl: Val) -> Val {
    if row.is_none() {
        true
    } else if al_truthy(&(xa_mac_mat_is_wild_p(head(row), stbl))) {
        xa_mac_mat_row_wild_p(tail(row), stbl)
    } else {
        None
    }
}

/// Reports whether a pattern matrix contains an all-wildcard row that satisfies exhaustiveness.
pub fn xa_mac_mat_any_wild_row_p(rows: Val, stbl: Val) -> Val {
    if rows.is_none() {
        None
    } else if al_truthy(&(xa_mac_mat_row_wild_p(head(rows), stbl))) {
        true
    } else {
        xa_mac_mat_any_wild_row_p(tail(rows), stbl)
    }
}

/// Builds `n` `_` wildcards used when specializing a wildcard cell for an `n`-ary ADT constructor.
pub fn xa_mac_mat_mk_wilds(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_mac_mat_mk_wilds((n - 1), cons(sym("_"), acc))
    }
}

/// Replaces column `c` in a pattern-matrix row with a subpattern list during specialization or `or` expansion.
pub fn xa_mac_mat_replace_col(row: Val, c: Val, sub: Val, acc: Val) -> Val {
    if row.is_none() {
        reverse(acc)
    } else if (c == 0) {
        xa_mac_mat_replace_col(tail(row), (c - 1), sub, xa_rev_prepend(sub, acc))
    } else {
        xa_mac_mat_replace_col(tail(row), (c - 1), sub, cons(head(row), acc))
    }
}

/// Flattens nested `(or ...)` patterns in a matrix cell into a flat list of alternatives.
pub fn xa_mac_mat_flat_ors(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        reverse(acc)
    } else {
        let p = head(stk);
        let rem = tail(stk);
        if (pairp(p) && symbolp(head(p)) && (string_downcase(head(p).to_string()) == "or")) {
            xa_mac_mat_flat_ors(xa_append_fast(tail(p), rem), acc)
        } else {
            xa_mac_mat_flat_ors(rem, cons(p, acc))
        }
    }
}

/// Duplicates a pattern-matrix row once per flattened `or`-alternative at column `c`.
pub fn xa_mac_mat_expand_col_alts(row: Val, c: Val, alts: Val, acc: Val) -> Val {
    if alts.is_none() {
        acc
    } else {
        xa_mac_mat_expand_col_alts(row, c, tail(alts), cons(xa_mac_mat_replace_col(row, c, vec![head(alts)], None), acc))
    }
}

/// Expands all `or`-patterns in column `c` across a pattern matrix prior to constructor specialization.
pub fn xa_mac_mat_expand_col_rows(rows: Val, c: Val, acc: Val) -> Val {
    if rows.is_none() {
        reverse(acc)
    } else {
        let row = head(rows);
        let pc = nth(c, row);
        if (pairp(pc) && symbolp(head(pc)) && (string_downcase(head(pc).to_string()) == "or")) {
            let alts = xa_mac_mat_flat_ors(tail(pc), None);
            xa_mac_mat_expand_col_rows(tail(rows), c, xa_mac_mat_expand_col_alts(row, c, reverse(alts), acc))
        } else {
            xa_mac_mat_expand_col_rows(tail(rows), c, cons(row, acc))
        }
    }
}

/// Checks whether column `c` of a pattern matrix contains at least one non-wildcard constructor.
pub fn xa_mac_mat_col_has_nonwild_p(rows: Val, c: Val, stbl: Val) -> Val {
    if rows.is_none() {
        None
    } else if al_truthy(&(xa_mac_mat_is_wild_p(nth(c, head(rows)), stbl))) {
        xa_mac_mat_col_has_nonwild_p(tail(rows), c, stbl)
    } else {
        true
    }
}

/// Picks the leftmost column with a non-wildcard pattern for Maranget matrix splitting (or `-1` if all wild).
pub fn xa_mac_mat_find_col(rows: Val, c: Val, ncols: Val, stbl: Val) -> Val {
    if (c >= ncols) {
        -1
    } else if al_truthy(&(xa_mac_mat_col_has_nonwild_p(rows, c, stbl))) {
        c
    } else {
        xa_mac_mat_find_col(rows, (c + 1), ncols, stbl)
    }
}

/// Tests whether a name is an explicit type parameter of the enclosing function (`(def (name tp ...) ...)`), recorded
/// under "__fn_tparams" in the definition-scoped macro table.
pub fn xa_mac_fn_tparam_p(s: Val, stbl: Val) -> Val {
    let h = (if stbl.is_none() { None } else { xa_avl_get("__fn_tparams", stbl) });
    if h.is_none() {
        None
    } else {
        (!((xa_sb_has_p(s, tail(h))).is_none()))
    }
}

/// Resolves an instantiated raw (or normalized "struct:") column type to `(data-record . type-args)` for a declared
/// ADT; type variables, builtins, structs and unknown instantiations (0) yield nil, an open domain.
pub fn xa_mac_mat_resolve(rt: Val, stbl: Val) -> Val {
    if rt.is_none() {
        None
    } else if symbolp(rt) {
        let s = string_downcase(rt.to_string());
        if (al_truthy(&(xa_all_tparams_type_p(s, stbl, None))) ||
            al_truthy(&(xa_mac_fn_tparam_p(s, stbl)))) {
            None
        } else {
            let d = xa_sb_get_val(concat("__data_type:", s), stbl);
            if d.is_none() {
                None
            } else {
                cons(d, None)
            }
        }
    } else if (pairp(rt) && symbolp(head(rt)) && (!head(rt).is_none()) && al_truthy(&(xa_proper_list_p(rt)))) {
        let d = xa_sb_get_val(concat("__data_type:", string_downcase(head(rt).to_string())), stbl);
        if d.is_none() {
            None
        } else {
            cons(d, tail(rt))
        }
    } else if al_truthy(&(xa_typ_is_struct_p(rt))) {
        let d = xa_sb_get_val(
            concat("__data_type:", (&rt[7..rt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
            stbl
        );
        if d.is_none() {
            None
        } else {
            cons(d, None)
        }
    } else {
        None
    }
}

/// Returns the type argument bound to the ADT type parameter `s` (0 when the instantiation is unknown), or
/// `rt` unchanged when `s` is not one of the ADT's parameters.
pub fn xa_mac_mat_targ_for(s: Val, rt: Val, tps: Val, targs: Val) -> Val {
    if tps.is_none() {
        rt
    } else if (s == head(tps)) {
        if pairp(targs) {
            head(targs)
        } else {
            0
        }
    } else {
        xa_mac_mat_targ_for(s, rt, tail(tps), (if pairp(targs) { tail(targs) } else { None }))
    }
}

/// Explicit-stack substitution of an ADT's type parameters inside a raw field type, so nested generic fields
/// carry the scrutinee's instantiation (an unknown parameter becomes 0, an open domain).
pub fn xa_mac_mat_subst_eval(rt: Val, tps: Val, targs: Val, kstk: Val) -> Val {
    if (symbolp(rt) && (!rt.is_none())) {
        xa_mac_mat_subst_cont(xa_mac_mat_targ_for(string_downcase(rt.to_string()), rt, tps, targs), tps, targs, kstk)
    } else if (pairp(rt) && pairp(tail(rt)) && al_truthy(&(xa_proper_list_p(rt)))) {
        xa_mac_mat_subst_eval(head(tail(rt)), tps, targs, cons(vec![head(rt), None, tail(tail(rt))], kstk))
    } else {
        xa_mac_mat_subst_cont(rt, tps, targs, kstk)
    }
}

/// Continuation step of `xa-mac-mat-subst-eval` rebuilding substituted `(Head arg...)` type applications.
pub fn xa_mac_mat_subst_cont(val: Val, tps: Val, targs: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let ndone = cons(val, nth(1, fr));
        let todo = nth(2, fr);
        if todo.is_none() {
            xa_mac_mat_subst_cont(cons(nth(0, fr), reverse(ndone)), tps, targs, tail(kstk))
        } else {
            xa_mac_mat_subst_eval(head(todo), tps, targs, cons(vec![nth(0, fr), ndone, tail(todo)], tail(kstk)))
        }
    }
}

/// Instantiates a variant's field domains for the exhaustiveness matrix from its raw field types under the
/// column's type arguments, falling back to the normalized field type when no raw type was recorded.
pub fn xa_mac_mat_field_domains(types: Val, raw: Val, tps: Val, targs: Val, acc: Val) -> Val {
    if types.is_none() {
        reverse(acc)
    } else {
        xa_mac_mat_field_domains(tail(types), (if pairp(raw) { tail(raw) } else { None }), tps, targs, cons(
            (if pairp(raw) { xa_mac_mat_subst_eval(head(raw), tps, targs, None) } else { head(types) }),
            acc
        ))
    }
}

/// Specializes a pattern matrix on column `c` for one ADT variant, keeping matching rows and expanding wildcards.
pub fn xa_mac_mat_spec_rows(rows: Val, c: Val, vname: Val, varity: Val, stbl: Val, acc: Val) -> Val {
    if rows.is_none() {
        reverse(acc)
    } else {
        let row = head(rows);
        let pc = nth(c, row);
        if al_truthy(&(xa_mac_mat_is_wild_p(pc, stbl))) {
            let nr = xa_mac_mat_replace_col(row, c, xa_mac_mat_mk_wilds(varity, None), None);
            xa_mac_mat_spec_rows(tail(rows), c, vname, varity, stbl, cons(nr, acc))
        } else if (al_truthy(&(vname)) &&
            pairp(pc) &&
            symbolp(head(pc)) &&
            (string_downcase(head(pc).to_string()) == vname) &&
            (xa_list_len(tail(pc)) == varity)) {
            let nr = xa_mac_mat_replace_col(row, c, tail(pc), None);
            xa_mac_mat_spec_rows(tail(rows), c, vname, varity, stbl, cons(nr, acc))
        } else if (al_truthy(&(vname)) &&
            symbolp(pc) &&
            (string_downcase(pc.to_string()) == vname) &&
            (varity == 0)) {
            let nr = xa_mac_mat_replace_col(row, c, None, None);
            xa_mac_mat_spec_rows(tail(rows), c, vname, varity, stbl, cons(nr, acc))
        } else {
            xa_mac_mat_spec_rows(tail(rows), c, vname, varity, stbl, acc)
        }
    }
}

/// Pushes each constructor's specialized rows with the corresponding field types.
pub fn xa_mac_mat_push_vmeta(vmeta: Val, drec: Val, targs: Val, rows: Val, types: Val, c: Val, stbl: Val, work: Val) -> Val {
    if vmeta.is_none() {
        work
    } else {
        let vent = head(vmeta);
        let raw = tail(assoc(head(vent), nth(5, drec)));
        let fields = xa_mac_mat_field_domains(nth(3, vent), raw, nth(4, drec), targs, None);
        let srows = xa_mac_mat_spec_rows(rows, c, head(vent), xa_list_len(fields), stbl, None);
        let stypes = xa_mac_mat_replace_col(types, c, fields, None);
        xa_mac_mat_push_vmeta(tail(vmeta), drec, targs, rows, types, c, stbl, cons(cons(srows, stypes), work))
    }
}

/// Proves nested ADT coverage over declared field domains using a pattern-matrix worklist.
pub fn xa_mac_mat_exhaust_loop(work: Val, stbl: Val) -> Val {
    if work.is_none() {
        true
    } else {
        let rows = head(head(work));
        let types = tail(head(work));
        let rem = tail(work);
        if rows.is_none() {
            None
        } else if al_truthy(&(xa_mac_mat_any_wild_row_p(rows, stbl))) {
            xa_mac_mat_exhaust_loop(rem, stbl)
        } else {
            let c = xa_mac_mat_find_col(rows, 0, xa_list_len(types), stbl);
            let erows = xa_mac_mat_expand_col_rows(rows, c, None);
            let dr = xa_mac_mat_resolve(nth(c, types), stbl);
            if al_truthy(&(dr)) {
                xa_mac_mat_exhaust_loop(xa_mac_mat_push_vmeta(nth(2, head(dr)), head(dr), tail(dr), erows, types, c, stbl, rem), stbl)
            } else {
                let defaults = xa_mac_mat_spec_rows(erows, c, None, 0, stbl, None);
                let stypes = xa_mac_mat_replace_col(types, c, None, None);
                xa_mac_mat_exhaust_loop(cons(cons(defaults, stypes), rem), stbl)
            }
        }
    }
}

/// Gathers unguarded field-pattern rows for one ADT variant to prove exhaustiveness of nested subpatterns.
pub fn xa_mac_adt_ung_vrows(scls: Val, vn: Val, acc: Val) -> Val {
    if scls.is_none() {
        reverse(acc)
    } else {
        let scl = head(scls);
        if al_truthy(&(nth(1, scl))) {
            xa_mac_adt_ung_vrows(tail(scls), vn, acc)
        } else {
            let subs = xa_mac_adt_collect_subs(vec![scl], vn, None);
            xa_mac_adt_ung_vrows(tail(scls), vn, xa_mac_adt_ung_subs_rows(subs, acc))
        }
    }
}

/// Extracts field-pattern lists from collected unguarded variant sub-clauses into pattern-matrix rows.
pub fn xa_mac_adt_ung_subs_rows(subs: Val, acc: Val) -> Val {
    if subs.is_none() {
        acc
    } else {
        xa_mac_adt_ung_subs_rows(tail(subs), cons(nth(0, head(subs)), acc))
    }
}

/// Declared raw type of a scrutinee naming a typed, never-rebound parameter of the enclosing definition (see
/// `xa-mac-def-scope-stbl`), or nil.
pub fn xa_mac_scrut_rawt(scrut: Val, stbl: Val) -> Val {
    let pm = (if (symbolp(scrut) && (!scrut.is_none())) { xa_sb_get_val(" ?mtparams", stbl) } else { None });
    if pm.is_none() {
        None
    } else {
        xa_sb_get_val(string_downcase(scrut.to_string()), pm)
    }
}

/// Finds the declared type arguments of a scrutinee naming a typed, never-rebound parameter of the enclosing
/// definition (see `xa-mac-def-scope-stbl`) whose type is the matched ADT; nil leaves type parameters open.
pub fn xa_mac_scrut_targs(scrut: Val, tname: Val, stbl: Val) -> Val {
    let pm = (if (symbolp(scrut) && (!scrut.is_none())) { xa_sb_get_val(" ?mtparams", stbl) } else { None });
    if pm.is_none() {
        None
    } else {
        let rt = xa_sb_get_val(string_downcase(scrut.to_string()), pm);
        if (pairp(rt) &&
            symbolp(head(rt)) &&
            (!head(rt).is_none()) &&
            (string_downcase(head(rt).to_string()) == tname)) {
            tail(rt)
        } else {
            None
        }
    }
}

/// Enforces ADT match exhaustiveness across all declared variants via direct hits or Maranget matrix solving.
/// `targs` are the scrutinee's declared type arguments (nil when unknown, leaving type-parameter fields open).
pub fn xa_mac_adt_check_exhaust(vmeta: Val, seen: Val, tname: Val, scls: Val, targs: Val, stbl: Val) -> Val {
    if vmeta.is_none() {
        true
    } else {
        let vn = head(head(vmeta));
        if (!((xa_sb_has_p(vn, seen)).is_none())) {
            xa_mac_adt_check_exhaust(tail(vmeta), seen, tname, scls, targs, stbl)
        } else {
            let rows = xa_mac_adt_ung_vrows(scls, vn, None);
            let drec = xa_sb_get_val(concat("__data_type:", tname), stbl);
            let raw = tail(assoc(vn, nth(5, drec)));
            let types = xa_mac_mat_field_domains(nth(3, head(vmeta)), raw, nth(4, drec), targs, None);
            if ((!rows.is_none()) && al_truthy(&(xa_mac_mat_exhaust_loop(vec![cons(rows, types)], stbl)))) {
                xa_mac_adt_check_exhaust(tail(vmeta), seen, tname, scls, targs, stbl)
            } else {
                panic!("{}", concat("Non-exhaustive match on ", concat(tname, concat(": missing variant ", vn))));
            }
        }
    }
}

/// Validates ADT `or`-pattern branches for variant membership, field arity, duplicates, and wildcard mixing.
pub fn xa_mac_adt_or_check2(stk: Val, tname: Val, stbl: Val, hasg: Val, preseen: Val, seen: Val, seenpats: Val, owild: Val, ohasvar: Val) -> Val {
    if stk.is_none() {
        vec![seen, seenpats, owild, ohasvar]
    } else {
        let p = head(stk);
        let rem = tail(stk);
        if (p.is_none() || (symbolp(p) && (string_downcase(p.to_string()) == "nil"))) {
            panic!("{}", "Match error: invalid nil pattern in data match");
        } else if (pairp(p) && symbolp(head(p))) {
            let hn = string_downcase(head(p).to_string());
            let fargs = tail(p);
            if xa_mac_proper_list_p(fargs).is_none() {
                panic!("{}", "Match error: invalid pattern list in data match");
            } else if (hn == "or") {
                if fargs.is_none() {
                    panic!("{}", "Match error: empty or-pattern in data match");
                } else {
                    xa_mac_adt_or_check2(xa_append_fast(fargs, rem), tname, stbl, hasg, preseen, seen, seenpats, owild, ohasvar)
                }
            } else {
                let vhit = xa_avl_get(concat("__data_var:", hn), stbl);
                if vhit.is_none() {
                    panic!("{}", concat("Match error: unknown variant ", hn));
                } else {
                    let vrec = tail(vhit);
                    let vtname = head(vrec);
                    if (!(vtname == tname)) {
                        panic!("{}", concat("Match error: variant ", concat(hn, concat(" does not belong to data type ", tname))));
                    } else {
                        let exp = xa_list_len(nth(3, vrec));
                        let got = xa_list_len(fargs);
                        if (!(got == exp)) {
                            panic!("{}", concat("Match error: variant ", concat(hn, concat(" expects ", concat(exp.to_string(), concat(" fields, got ", got.to_string()))))));
                        } else if (!((xa_sb_has_p(hn, preseen)).is_none())) {
                            panic!("{}", concat("Match error: duplicate pattern for variant ", hn));
                        } else if (hasg.is_none() && al_truthy(&(xa_mac_adt_pat_in_list_p(p, seenpats)))) {
                            panic!("{}", concat("Match error: duplicate pattern for variant ", hn));
                        } else {
                            let nseen = if (hasg.is_none() && al_truthy(&(xa_mac_adt_simple_fields_p(fargs, stbl)))) {
                                xa_avl_put(hn, true, seen)
                            } else {
                                seen
                            };
                            let nspats = (if al_truthy(&(hasg)) { seenpats } else { cons(p, seenpats) });
                            xa_mac_adt_or_check2(rem, tname, stbl, hasg, preseen, nseen, nspats, owild, true)
                        }
                    }
                }
            }
        } else if symbolp(p) {
            let sn = string_downcase(p.to_string());
            if (sn == "t") {
                xa_mac_adt_or_check2(rem, tname, stbl, hasg, preseen, seen, seenpats, owild, ohasvar)
            } else {
                let vhit = xa_avl_get(concat("__data_var:", sn), stbl);
                if vhit.is_none() {
                    xa_mac_adt_or_check2(rem, tname, stbl, hasg, preseen, seen, seenpats, true, ohasvar)
                } else {
                    let vrec = tail(vhit);
                    let vtname = head(vrec);
                    if (!(vtname == tname)) {
                        panic!("{}", concat("Match error: variant ", concat(sn, concat(" does not belong to data type ", tname))));
                    } else {
                        let exp = xa_list_len(nth(3, vrec));
                        if (!(exp == 0)) {
                            panic!("{}", concat("Match error: variant ", concat(sn, concat(" expects ", concat(exp.to_string(), " fields, got 0")))));
                        } else if (!((xa_sb_has_p(sn, preseen)).is_none())) {
                            panic!("{}", concat("Match error: duplicate pattern for variant ", sn));
                        } else if (hasg.is_none() && al_truthy(&(xa_mac_adt_pat_in_list_p(p, seenpats)))) {
                            panic!("{}", concat("Match error: duplicate pattern for variant ", sn));
                        } else {
                            let nseen = (if al_truthy(&(hasg)) { seen } else { xa_avl_put(sn, true, seen) });
                            let nspats = (if al_truthy(&(hasg)) { seenpats } else { cons(p, seenpats) });
                            xa_mac_adt_or_check2(rem, tname, stbl, hasg, preseen, nseen, nspats, owild, true)
                        }
                    }
                }
            }
        } else {
            panic!("{}", "Match error: invalid pattern in data match");
        }
    }
}

/// Validates ADT `match` clauses (forbidding `nil`, foreign variants, duplicates, unreachable arms) and
/// jump-table eligibility.
pub fn xa_mac_adt_validate_scls(scls: Val, tname: Val, stbl: Val, seen: Val, seenpats: Val, haswild: Val, sawgwild: Val, canjtbl: Val) -> Val {
    if scls.is_none() {
        vec![seen, haswild, canjtbl]
    } else if al_truthy(&(haswild)) {
        panic!("{}", "Match error: unreachable arm after wildcard");
    } else {
        let scl = head(scls);
        let pat = nth(0, scl);
        let hasg = nth(1, scl);
        if (pat.is_none() || (symbolp(pat) && (string_downcase(pat.to_string()) == "nil"))) {
            panic!("{}", "Match error: invalid nil pattern in data match");
        } else if (pairp(pat) && symbolp(head(pat))) {
            let hn = string_downcase(head(pat).to_string());
            let fargs = tail(pat);
            if xa_mac_proper_list_p(fargs).is_none() {
                panic!("{}", "Match error: invalid pattern list in data match");
            } else if (hn == "or") {
                if fargs.is_none() {
                    panic!("{}", "Match error: empty or-pattern in data match");
                } else {
                    let ores = xa_mac_adt_or_check2(fargs, tname, stbl, hasg, seen, seen, seenpats, None, None);
                    let nseen = nth(0, ores);
                    let nseenpats = nth(1, ores);
                    let owild = nth(2, ores);
                    let ohasvar = nth(3, ores);
                    let nj = if (al_truthy(&(sawgwild)) || (al_truthy(&(owild)) && al_truthy(&(ohasvar)))) {
                        None
                    } else {
                        canjtbl
                    };
                    let nsgw = if al_truthy(&(sawgwild)) {
                        sawgwild
                    } else {
                        (if al_truthy(&(hasg)) { owild } else { None })
                    };
                    let nhw = (if (hasg.is_none() && al_truthy(&(owild))) { true } else { haswild });
                    xa_mac_adt_validate_scls(tail(scls), tname, stbl, nseen, nseenpats, nhw, nsgw, nj)
                }
            } else {
                let vhit = xa_avl_get(concat("__data_var:", hn), stbl);
                if vhit.is_none() {
                    panic!("{}", concat("Match error: unknown variant ", hn));
                } else {
                    let vrec = tail(vhit);
                    let vtname = head(vrec);
                    if (!(vtname == tname)) {
                        panic!("{}", concat("Match error: variant ", concat(hn, concat(" does not belong to data type ", tname))));
                    } else {
                        let exp = xa_list_len(nth(3, vrec));
                        let got = xa_list_len(fargs);
                        if (!(got == exp)) {
                            panic!("{}", concat("Match error: variant ", concat(hn, concat(" expects ", concat(exp.to_string(), concat(" fields, got ", got.to_string()))))));
                        } else if (!((xa_sb_has_p(hn, seen)).is_none())) {
                            panic!("{}", concat("Match error: duplicate pattern for variant ", hn));
                        } else if (hasg.is_none() && al_truthy(&(xa_mac_adt_pat_in_list_p(pat, seenpats)))) {
                            panic!("{}", concat("Match error: duplicate pattern for variant ", hn));
                        } else {
                            let nj = (if al_truthy(&(sawgwild)) { None } else { canjtbl });
                            let nseen = if (hasg.is_none() && al_truthy(&(xa_mac_adt_simple_fields_p(fargs, stbl)))) {
                                xa_avl_put(hn, true, seen)
                            } else {
                                seen
                            };
                            let nspats = (if al_truthy(&(hasg)) { seenpats } else { cons(pat, seenpats) });
                            xa_mac_adt_validate_scls(tail(scls), tname, stbl, nseen, nspats, haswild, sawgwild, nj)
                        }
                    }
                }
            }
        } else if symbolp(pat) {
            let sn = string_downcase(pat.to_string());
            if ((sn == "_") || (sn == "else") || (sn == "t")) {
                if al_truthy(&(hasg)) {
                    xa_mac_adt_validate_scls(tail(scls), tname, stbl, seen, seenpats, haswild, true, canjtbl)
                } else {
                    xa_mac_adt_validate_scls(tail(scls), tname, stbl, seen, seenpats, true, sawgwild, canjtbl)
                }
            } else {
                let vhit = xa_avl_get(concat("__data_var:", sn), stbl);
                if vhit.is_none() {
                    if al_truthy(&(hasg)) {
                        xa_mac_adt_validate_scls(tail(scls), tname, stbl, seen, seenpats, haswild, true, canjtbl)
                    } else {
                        xa_mac_adt_validate_scls(tail(scls), tname, stbl, seen, seenpats, true, sawgwild, canjtbl)
                    }
                } else {
                    let vrec = tail(vhit);
                    let vtname = head(vrec);
                    if (!(vtname == tname)) {
                        panic!("{}", concat("Match error: variant ", concat(sn, concat(" does not belong to data type ", tname))));
                    } else {
                        let exp = xa_list_len(nth(3, vrec));
                        if (!(exp == 0)) {
                            panic!("{}", concat("Match error: variant ", concat(sn, concat(" expects ", concat(exp.to_string(), " fields, got 0")))));
                        } else if (!((xa_sb_has_p(sn, seen)).is_none())) {
                            panic!("{}", concat("Match error: duplicate pattern for variant ", sn));
                        } else if (hasg.is_none() && al_truthy(&(xa_mac_adt_pat_in_list_p(pat, seenpats)))) {
                            panic!("{}", concat("Match error: duplicate pattern for variant ", sn));
                        } else {
                            let nj = (if al_truthy(&(sawgwild)) { None } else { canjtbl });
                            let nseen = (if al_truthy(&(hasg)) { seen } else { xa_avl_put(sn, true, seen) });
                            let nspats = (if al_truthy(&(hasg)) { seenpats } else { cons(pat, seenpats) });
                            xa_mac_adt_validate_scls(tail(scls), tname, stbl, nseen, nspats, haswild, sawgwild, nj)
                        }
                    }
                }
            }
        } else {
            panic!("{}", "Match error: invalid pattern in data match");
        }
    }
}

/// Checks whether a top-level ADT pattern (or any `or` branch inside it) acts as a wildcard catch-all.
pub fn xa_mac_adt_pat_has_wild_loop(stk: Val, stbl: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let p = head(stk);
        let rem = tail(stk);
        if symbolp(p) {
            let sn = string_downcase(p.to_string());
            if ((sn == "_") ||
                (sn == "else") ||
                (sn == "t") ||
                (xa_sb_has_p(concat("__data_var:", sn), stbl)).is_none()) {
                true
            } else {
                xa_mac_adt_pat_has_wild_loop(rem, stbl)
            }
        } else if (pairp(p) && symbolp(head(p)) && (string_downcase(head(p).to_string()) == "or")) {
            xa_mac_adt_pat_has_wild_loop(xa_append_fast(tail(p), rem), stbl)
        } else {
            xa_mac_adt_pat_has_wild_loop(rem, stbl)
        }
    }
}

/// Splits ADT `match` clauses at the first wildcard into leading variant arms (for `case`) and trailing fallbacks.
pub fn xa_mac_adt_split_wilds(scls: Val, stbl: Val, vacc: Val) -> Val {
    if scls.is_none() {
        cons(reverse(vacc), None)
    } else {
        let scl = head(scls);
        if al_truthy(&(xa_mac_adt_pat_has_wild_loop(vec![nth(0, scl)], stbl))) {
            cons(reverse(vacc), scls)
        } else {
            xa_mac_adt_split_wilds(tail(scls), stbl, cons(scl, vacc))
        }
    }
}

/// Flattens an `or`-pattern in an ADT arm and extracts field sub-clauses belonging to one variant.
pub fn xa_mac_adt_collect_sub_or(alts: Val, vname: Val, hasg: Val, guard: Val, body: Val, acc: Val) -> Val {
    if alts.is_none() {
        acc
    } else {
        let p = head(alts);
        if (pairp(p) && symbolp(head(p)) && (string_downcase(head(p).to_string()) == "or")) {
            xa_mac_adt_collect_sub_or(xa_append_fast(tail(p), tail(alts)), vname, hasg, guard, body, acc)
        } else if (pairp(p) && symbolp(head(p)) && (string_downcase(head(p).to_string()) == vname)) {
            xa_mac_adt_collect_sub_or(tail(alts), vname, hasg, guard, body, cons(vec![tail(p), hasg, guard, body], acc))
        } else if (symbolp(p) && (string_downcase(p.to_string()) == vname)) {
            xa_mac_adt_collect_sub_or(tail(alts), vname, hasg, guard, body, cons(vec![None, hasg, guard, body], acc))
        } else {
            xa_mac_adt_collect_sub_or(tail(alts), vname, hasg, guard, body, acc)
        }
    }
}

/// Collects all variant-prefix sub-clauses matching a specific ADT variant name.
pub fn xa_mac_adt_collect_subs(vcls: Val, vname: Val, acc: Val) -> Val {
    if vcls.is_none() {
        reverse(acc)
    } else {
        let scl = head(vcls);
        let pat = nth(0, scl);
        let hasg = nth(1, scl);
        let guard = nth(2, scl);
        let body = nth(3, scl);
        if (pairp(pat) && symbolp(head(pat))) {
            let hn = string_downcase(head(pat).to_string());
            if (hn == "or") {
                xa_mac_adt_collect_subs(tail(vcls), vname, xa_mac_adt_collect_sub_or(tail(pat), vname, hasg, guard, body, acc))
            } else if (hn == vname) {
                xa_mac_adt_collect_subs(tail(vcls), vname, cons(vec![tail(pat), hasg, guard, body], acc))
            } else {
                xa_mac_adt_collect_subs(tail(vcls), vname, acc)
            }
        } else if (symbolp(pat) && (string_downcase(pat.to_string()) == vname)) {
            xa_mac_adt_collect_subs(tail(vcls), vname, cons(vec![None, hasg, guard, body], acc))
        } else {
            xa_mac_adt_collect_subs(tail(vcls), vname, acc)
        }
    }
}

/// Compiles conjunctive field-pattern predicates for an ADT variant arm over `__xa_b_vec-ref` slots starting at 1.
pub fn xa_mac_adt_fields_eval(fargs: Val, vsym: Val, idx: Val, stbl: Val, gid: Val, tests: Val) -> Val {
    if fargs.is_none() {
        cons(xa_mac_mk_and(reverse(tests)), gid)
    } else {
        let tr = xa_mac_pt_eval(head(fargs), vec![sym("__xa_b_vec-ref"), vsym, idx], true, None, stbl, gid);
        let ntests = (if al_eq(head(tr), true) { tests } else { cons(head(tr), tests) });
        xa_mac_adt_fields_eval(tail(fargs), vsym, (idx + 1), stbl, tail(tr), ntests)
    }
}

/// Pushes variable-bearing ADT field subpatterns onto the binding worklist paired with typed field reads.
pub fn xa_mac_adt_fields_push(fargs: Val, vsym: Val, idx: Val, vname: Val, stbl: Val, stk: Val) -> Val {
    if fargs.is_none() {
        stk
    } else {
        let fa = head(fargs);
        let nstk = if al_truthy(&(xa_mac_pat_has_vars_p(fa))) {
            cons(cons(fa, xa_mac_adt_fld_proj(vsym, idx, vname, stbl)), stk)
        } else {
            stk
        };
        xa_mac_adt_fields_push(tail(fargs), vsym, (idx + 1), vname, stbl, nstk)
    }
}

/// Extracts `let*` variable bindings for all fields of the matched ADT variant that `xa-mac-adt-build-arms`
/// records under `" ?mvar"`.
pub fn xa_mac_adt_fields_bnds(fargs: Val, vsym: Val, stbl: Val, gid: Val) -> Val {
    let stk = reverse(xa_mac_adt_fields_push(fargs, vsym, 1, xa_sb_get_val(" ?mvar", stbl), stbl, None));
    if stk.is_none() {
        cons(None, gid)
    } else {
        xa_mac_pb_loop(stk, true, None, stbl, gid)
    }
}

/// Checks whether any field pattern of an ADT variant arm contains a variable-bearing `or`-pattern.
pub fn xa_mac_adt_fields_has_or_vars_p(fargs: Val, stbl: Val) -> Val {
    if fargs.is_none() {
        None
    } else if al_truthy(&(xa_mac_pat_has_or_vars_p(head(fargs), true, stbl))) {
        true
    } else {
        xa_mac_adt_fields_has_or_vars_p(tail(fargs), stbl)
    }
}

/// Compiles one `or`-free ADT variant sub-clause (with optional `:when` guard) into a conditional branch.
pub fn xa_mac_adt_sub_one_flat(fargs: Val, hasg: Val, guard: Val, body: Val, vsym: Val, stbl: Val, gid: Val, next_acc: Val) -> Val {
    let fr = xa_mac_adt_fields_eval(fargs, vsym, 1, stbl, gid, None);
    let tst = head(fr);
    let gid1 = tail(fr);
    let br = xa_mac_adt_fields_bnds(fargs, vsym, stbl, gid1);
    let bnds = head(br);
    let gid2 = tail(br);
    if hasg.is_none() {
        let bexpr = (if bnds.is_none() { body } else { vec![sym("let*"), bnds, body] });
        cons((if al_eq(tst, true) { bexpr } else { vec![sym("if"), tst, bexpr, next_acc] }), gid2)
    } else if bnds.is_none() {
        let ft = (if al_eq(tst, true) { guard } else { vec![sym("and"), tst, guard] });
        cons(vec![sym("if"), ft, body, next_acc], gid2)
    } else {
        let gc = vec![sym("let*"), bnds, vec![sym("if"), guard, true, None]];
        let ft = (if al_eq(tst, true) { gc } else { vec![sym("if"), tst, gc, None] });
        let tb = vec![sym("let*"), bnds, body];
        cons(vec![sym("if"), ft, tb, next_acc], gid2)
    }
}

/// Builds an `if` cascade over distributed ADT field-pattern disjuncts returning matched bindings on first hit.
pub fn xa_mac_adt_sub_or_vals(rfpats: Val, vsym: Val, succ_vals: Val, stbl: Val, gid: Val, acc: Val) -> Val {
    if rfpats.is_none() {
        cons(acc, gid)
    } else {
        let fa = head(rfpats);
        let fr = xa_mac_adt_fields_eval(fa, vsym, 1, stbl, gid, None);
        let tst = head(fr);
        let gid1 = tail(fr);
        let br = xa_mac_adt_fields_bnds(fa, vsym, stbl, gid1);
        let bnds = head(br);
        let gid2 = tail(br);
        let bexpr = (if bnds.is_none() { succ_vals } else { vec![sym("let*"), bnds, succ_vals] });
        let nacc = (if al_eq(tst, true) { bexpr } else { vec![sym("if"), tst, bexpr, acc] });
        xa_mac_adt_sub_or_vals(tail(rfpats), vsym, succ_vals, stbl, gid2, nacc)
    }
}

/// Strips the temporary `__xa_flds` wrapper symbol from distributed ADT field-list disjuncts.
pub fn xa_mac_adt_sub_disj_args(fdisjs: Val, acc: Val) -> Val {
    if fdisjs.is_none() {
        reverse(acc)
    } else {
        xa_mac_adt_sub_disj_args(tail(fdisjs), cons(tail(head(fdisjs)), acc))
    }
}

/// Lowers one ADT variant sub-clause, routing variable-bearing field `or`-patterns through `xa-mac-or-bind-once`.
pub fn xa_mac_adt_sub_one(fargs: Val, hasg: Val, guard: Val, body: Val, vsym: Val, stbl: Val, gid: Val, next_acc: Val) -> Val {
    if (xa_mac_adt_fields_has_or_vars_p(fargs, stbl)).is_none() {
        xa_mac_adt_sub_one_flat(fargs, hasg, guard, body, vsym, stbl, gid, next_acc)
    } else {
        let fpat = cons(sym("__xa_flds"), fargs);
        let fdisjs = xa_mac_adt_sub_disj_args(xa_mac_pat_dist_ors(vec![fpat], None, 0), None);
        let vnames = reverse(xa_mac_avl_vals_stk(vec![xa_mac_pat_flat_vars_loop(fargs, true, stbl, None)], None));
        xa_mac_or_bind_once(fdisjs, vsym, true, vnames, hasg, guard, body, next_acc, stbl, gid, true)
    }
}

/// Bounded AST node counter. Walk each cdr spine directly and queue only nested pair heads.
pub fn xa_mac_count_nodes_spine(e: Val, stk: Val, cnt: Val, maxcnt: Val) -> Val {
    if (cnt > maxcnt) {
        cnt
    } else if (!pairp(e)) {
        xa_mac_count_nodes_lim(stk, (cnt + 1), maxcnt)
    } else if pairp(head(e)) {
        xa_mac_count_nodes_spine(tail(e), cons(head(e), stk), (cnt + 1), maxcnt)
    } else {
        xa_mac_count_nodes_spine(tail(e), stk, (cnt + 2), maxcnt)
    }
}

/// Bounded explicit-stack AST node counter used to short-circuit sandbox size checks.
pub fn xa_mac_count_nodes_lim(stk: Val, cnt: Val, maxcnt: Val) -> Val {
    if stk.is_none() {
        cnt
    } else if (cnt > maxcnt) {
        cnt
    } else {
        xa_mac_count_nodes_spine(head(stk), tail(stk), cnt, maxcnt)
    }
}

/// Enforces the sandbox expansion size limit (`__sbx_nodelim`) to block exponential macro-expansion bombs.
pub fn xa_mac_sbx_chk(expr: Val, stbl: Val) -> Val {
    let hit = xa_avl_get("__sbx_nodelim", stbl);
    if hit.is_none() {
        true
    } else {
        let lim = tail(hit);
        if (xa_mac_count_nodes_lim(vec![expr], 0, lim) > lim) {
            panic!("{}", "Sandbox error: expanded expression too large");
        } else {
            true
        }
    }
}

/// Right-folds multiple sub-clauses for the same ADT variant into a fallback chain ending at `elsebody`.
pub fn xa_mac_adt_subchain_loop(rsubs: Val, vsym: Val, stbl: Val, gid: Val, acc: Val) -> Val {
    if rsubs.is_none() {
        cons(acc, gid)
    } else {
        let sc = head(rsubs);
        let fargs = nth(0, sc);
        let hasg = nth(1, sc);
        let guard = nth(2, sc);
        let body = xa_mac_mk_progn(nth(3, sc));
        let sr = xa_mac_adt_sub_one(fargs, hasg, guard, body, vsym, stbl, gid, acc);
        let _chk = xa_mac_sbx_chk(head(sr), stbl);
        xa_mac_adt_subchain_loop(tail(rsubs), vsym, stbl, tail(sr), head(sr))
    }
}

/// Emits `case` jump-table arms per ADT variant with runtime arity-corruption guards and fast direct `let` bindings.
pub fn xa_mac_adt_build_arms(vmeta: Val, vcls: Val, vsym: Val, stbl: Val, elsebody: Val, gid: Val, arms: Val) -> Val {
    if vmeta.is_none() {
        cons(reverse(arms), gid)
    } else {
        let vent = head(vmeta);
        let vname = nth(0, vent);
        let tagk = nth(1, vent);
        let exp = xa_list_len(nth(2, vent));
        let subs = xa_mac_adt_collect_subs(vcls, vname, None);
        if subs.is_none() {
            xa_mac_adt_build_arms(tail(vmeta), vcls, vsym, stbl, elsebody, gid, arms)
        } else {
            let s0 = head(subs);
            if (tail(subs).is_none() &&
                (nth(1, s0)).is_none() &&
                al_truthy(&(xa_mac_adt_simple_fields_p(nth(0, s0), stbl)))) {
                let bnds = xa_mac_adt_build_bnds(nth(0, s0), vsym, 1, vname, stbl, None);
                let bexpr = xa_mac_mk_progn(nth(3, s0));
                let armbody0 = (if bnds.is_none() { bexpr } else { vec![sym("let"), bnds, bexpr] });
                let armbody = vec![
                    sym("if"),
                    vec![sym("__xa_b_fx="), vec![sym("__xa_b_vec-len"), vsym], (exp + 1)],
                    armbody0,
                    vec![sym("__xa_b_error"), "Match error: corrupted ADT arity"]
                ];
                let arm = vec![vec![tagk], armbody];
                xa_mac_adt_build_arms(tail(vmeta), vcls, vsym, stbl, elsebody, gid, cons(arm, arms))
            } else {
                let cr = xa_mac_adt_subchain_loop(reverse(subs), vsym, xa_avl_put(" ?mvar", vname, stbl), gid, elsebody);
                let armbody = vec![
                    sym("if"),
                    vec![sym("__xa_b_fx="), vec![sym("__xa_b_vec-len"), vsym], (exp + 1)],
                    head(cr),
                    vec![sym("__xa_b_error"), "Match error: corrupted ADT arity"]
                ];
                let arm = vec![vec![tagk], armbody];
                xa_mac_adt_build_arms(tail(vmeta), vcls, vsym, stbl, elsebody, tail(cr), cons(arm, arms))
            }
        }
    }
}

/// Pushes `or`-pattern alternatives onto the duplicate-variable checker worklist, capping expansion at 64 branches.
pub fn xa_mac_pat_dup_push_or(args: Val, rem: Val, seen: Val, alts: Val, brcnt: Val) -> Val {
    if args.is_none() {
        cons(alts, brcnt)
    } else {
        let nb = (brcnt + 1);
        if (nb > 64) {
            panic!("{}", "Match error: pattern or-expansion limit exceeded");
        } else {
            xa_mac_pat_dup_push_or(tail(args), rem, seen, cons(cons(cons(head(args), rem), seen), alts), nb)
        }
    }
}

/// Explicit-stack checker verifying no match pattern binds the same variable twice along any `or` path.
pub fn xa_mac_pat_dup_loop(stk: Val, seen: Val, alts: Val, allow_adt: Val, stbl: Val, brcnt: Val, orsteps: Val, steps: Val) -> Val {
    if (steps > 65536) {
        panic!("{}", "Match pattern complexity limit exceeded");
    } else {
        let nsteps = (steps + 1);
        if stk.is_none() {
            if alts.is_none() {
                true
            } else {
                let nx = head(alts);
                xa_mac_pat_dup_loop(head(nx), tail(nx), tail(alts), allow_adt, stbl, brcnt, orsteps, nsteps)
            }
        } else {
            let p = head(stk);
            let rem = tail(stk);
            if al_truthy(&(if al_truthy(&(xa_mac_pat_is_var_p(p))) {
                if al_truthy(&(allow_adt)) {
                    (xa_sb_has_p(concat("__data_var:", string_downcase(p.to_string())), stbl)).is_none()
                } else {
                    true
                }
            } else {
                None
            })) {
                let nm = p.to_string();
                let low = string_downcase(nm);
                if (!((xa_sb_has_p(low, seen)).is_none())) {
                    panic!("{}", concat("Match error: duplicate pattern variable ", nm));
                } else {
                    xa_mac_pat_dup_loop(rem, xa_avl_put(low, true, seen), alts, allow_adt, stbl, brcnt, orsteps, nsteps)
                }
            } else if pairp(p).is_none() {
                xa_mac_pat_dup_loop(rem, seen, alts, allow_adt, stbl, brcnt, orsteps, nsteps)
            } else {
                let hd = head(p);
                if symbolp(hd).is_none() {
                    xa_mac_pat_dup_loop(rem, seen, alts, allow_adt, stbl, brcnt, orsteps, nsteps)
                } else {
                    let hn = string_downcase(hd.to_string());
                    if xa_proper_list_p(tail(p)).is_none() {
                        panic!("{}", (if (hn == "or") { "match: invalid or pattern" } else { "match: invalid pattern list" }));
                    } else if (hn == "quote") {
                        if (pairp(tail(p)) && tail(tail(p)).is_none()) {
                            xa_mac_pat_dup_loop(rem, seen, alts, allow_adt, stbl, brcnt, orsteps, nsteps)
                        } else {
                            panic!("{}", "Match error: quote pattern expects 1 argument");
                        }
                    } else if (hn == "__xa_vec_lit") {
                        xa_mac_pat_dup_loop(rem, seen, alts, allow_adt, stbl, brcnt, orsteps, nsteps)
                    } else if (hn == "or") {
                        let nos = (orsteps + 1);
                        if (nos > 512) {
                            panic!("{}", "Match error: pattern or-expansion limit exceeded");
                        } else if tail(p).is_none() {
                            xa_mac_pat_dup_loop(rem, seen, alts, allow_adt, stbl, brcnt, nos, nsteps)
                        } else {
                            let pr = xa_mac_pat_dup_push_or(tail(tail(p)), rem, seen, alts, brcnt);
                            xa_mac_pat_dup_loop(cons(head(tail(p)), rem), seen, head(pr), allow_adt, stbl, tail(pr), nos, nsteps)
                        }
                    } else {
                        xa_mac_pat_dup_loop(xa_rev_prepend(tail(p), rem), seen, alts, allow_adt, stbl, brcnt, orsteps, nsteps)
                    }
                }
            }
        }
    }
}

/// Enforces duplicate-variable and `or`-variable-consistency invariants across every clause of a `match`.
pub fn xa_mac_check_clause_dups(scls: Val, allow_adt: Val, stbl: Val) -> Val {
    if scls.is_none() {
        true
    } else {
        let cl = head(scls);
        let _ok = if pairp(cl) {
            xa_mac_pat_dup_loop(vec![head(cl)], None, None, allow_adt, stbl, 1, 0, 0)
        } else {
            true
        };
        let _orok = (if pairp(cl) { xa_mac_check_or_vars_pat(head(cl), allow_adt, stbl) } else { true });
        xa_mac_check_clause_dups(tail(scls), allow_adt, stbl)
    }
}

/// Tests whether an ADT `or`-pattern spans more than one variant, disabling single-variant `case` grouping.
pub fn xa_mac_adt_or_multi_p(alts: Val, seen: Val) -> Val {
    if alts.is_none() {
        None
    } else {
        let p = head(alts);
        if (pairp(p) && symbolp(head(p))) {
            let hn = string_downcase(head(p).to_string());
            if (hn == "or") {
                xa_mac_adt_or_multi_p(xa_append_fast(tail(p), tail(alts)), seen)
            } else if seen.is_none() {
                xa_mac_adt_or_multi_p(tail(alts), hn)
            } else if (hn == seen) {
                xa_mac_adt_or_multi_p(tail(alts), seen)
            } else {
                true
            }
        } else if symbolp(p) {
            let sn = string_downcase(p.to_string());
            if seen.is_none() {
                xa_mac_adt_or_multi_p(tail(alts), sn)
            } else if (sn == seen) {
                xa_mac_adt_or_multi_p(tail(alts), seen)
            } else {
                true
            }
        } else {
            true
        }
    }
}

/// Forces sequential lowering when grouping an OR arm by tag could change its guard or alternative order.
pub fn xa_mac_adt_needs_sequential_or_p(vcls: Val, stbl: Val) -> Val {
    if vcls.is_none() {
        None
    } else {
        let pat = nth(0, head(vcls));
        if (pairp(pat) && symbolp(head(pat)) && (string_downcase(head(pat).to_string()) == "or")) {
            if (al_truthy(&(nth(1, head(vcls)))) || al_truthy(&(xa_mac_adt_or_multi_p(tail(pat), None)))) {
                true
            } else {
                xa_mac_adt_needs_sequential_or_p(tail(vcls), stbl)
            }
        } else {
            xa_mac_adt_needs_sequential_or_p(tail(vcls), stbl)
        }
    }
}

/// Counts unquoted occurrences of a placeholder symbol to check whether `case` arms fall back to the `else` expression.
pub fn xa_mac_count_sym_loop(stk: Val, target: Val, cnt: Val) -> Val {
    if stk.is_none() {
        cnt
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if al_eq(e, target) {
            xa_mac_count_sym_loop(rem, target, (cnt + 1))
        } else if pairp(e) {
            let hd = head(e);
            if (symbolp(hd) &&
                ((string_downcase(hd.to_string()) == "quote") || (hd.to_string() == "__xa_vec_lit"))) {
                xa_mac_count_sym_loop(rem, target, cnt)
            } else {
                xa_mac_count_sym_loop(cons(head(e), cons(tail(e), rem)), target, cnt)
            }
        } else {
            xa_mac_count_sym_loop(rem, target, cnt)
        }
    }
}

/// Explicit-stack rewriter substituting the `else` placeholder symbol inside generated ADT `case` arms.
pub fn xa_mac_subst_sym_eval(expr: Val, target: Val, rep: Val, kstk: Val) -> Val {
    if al_eq(expr, target) {
        xa_mac_subst_sym_cont(rep, target, rep, kstk)
    } else if pairp(expr) {
        let hd = head(expr);
        if (symbolp(hd) &&
            ((string_downcase(hd.to_string()) == "quote") || (hd.to_string() == "__xa_vec_lit"))) {
            xa_mac_subst_sym_cont(expr, target, rep, kstk)
        } else {
            xa_mac_subst_sym_eval(hd, target, rep, cons(vec![0, tail(expr)], kstk))
        }
    } else {
        xa_mac_subst_sym_cont(expr, target, rep, kstk)
    }
}

/// Continuation step of `xa-mac-subst-sym-eval` rebuilding cons cells bottom-up.
pub fn xa_mac_subst_sym_cont(val: Val, target: Val, rep: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        if (head(fr) == 0) {
            xa_mac_subst_sym_eval(nth(1, fr), target, rep, cons(vec![1, val], rem))
        } else {
            xa_mac_subst_sym_cont(cons(nth(1, fr), val), target, rep, rem)
        }
    }
}

/// Main `match` macro expander: typed matches and arms with record or type patterns go to `xa-mpat-expand-match`;
/// every other match expands exactly as before through `xa-mac-expand-match-base`.
pub fn xa_mac_expand_match(scrut: Val, clauses: Val, stbl: Val, gid: Val) -> Val {
    let scls = xa_mac_split_all_clauses(clauses, None);
    let kind = xa_mpat_match_kind(scls, stbl);
    if kind.is_none() {
        xa_mac_expand_match_base(scrut, xa_mpat_desyn_clauses(clauses, None), stbl, gid)
    } else {
        xa_mpat_expand_match(scrut, scls, stbl, gid, kind)
    }
}

/// Untyped `match` expander: validates patterns, checks ADT exhaustiveness, and emits a tag `case` table
/// or `if` chain.
pub fn xa_mac_expand_match_base(scrut: Val, clauses: Val, stbl0: Val, gid0: Val) -> Val {
    let scls0 = xa_mac_split_all_clauses(clauses, None);
    let adt = xa_mac_adt_detect(clauses, stbl0);
    let allow_adt = (if (!adt.is_none()) { true } else { xa_mac_has_any_adt_p(clauses, stbl0) });
    let _dup = xa_mac_check_clause_dups(scls0, allow_adt, stbl0);
    let gp = xa_mac_gensym(gid0);
    let vsym = head(gp);
    let gid1 = tail(gp);
    let srt = xa_mac_scrut_rawt(scrut, stbl0);
    let stbl = if srt.is_none() {
        stbl0
    } else {
        xa_avl_put(concat(" ?mvty:", vsym.to_string()), srt, stbl0)
    };
    let res = if adt.is_none() {
        {
            let cr = xa_mac_match_scls_loop(reverse(scls0), vsym, allow_adt, stbl, gid1, None);
            cons(vec![sym("let"), vec![vec![vsym, scrut]], head(cr)], tail(cr))
        }
    } else {
        {
            let tname = head(adt);
            let vmeta = nth(1, adt);
            let scls = xa_mac_adt_norm_scls(scls0, None);
            let vres = xa_mac_adt_validate_scls(scls, tname, stbl, None, None, None, None, true);
            let seen = nth(0, vres);
            let haswild = nth(1, vres);
            let canjtbl = nth(2, vres);
            let targs = xa_mac_scrut_targs(scrut, tname, stbl);
            let _ok = if haswild.is_none() {
                xa_mac_adt_check_exhaust(vmeta, seen, tname, scls, targs, stbl)
            } else {
                true
            };
            let sp = (if al_truthy(&(canjtbl)) { xa_mac_adt_split_wilds(scls, stbl, None) } else { None });
            if (canjtbl.is_none() || al_truthy(&(xa_mac_adt_needs_sequential_or_p(head(sp), stbl)))) {
                let cr = xa_mac_match_scls_loop(reverse(scls), vsym, true, stbl, gid1, (if al_truthy(&(haswild)) { None } else { vec![sym("__xa_b_error"), "Match failure"] }));
                cons(vec![sym("let"), vec![vec![vsym, scrut]], head(cr)], tail(cr))
            } else {
                let vcls = head(sp);
                let wcls = tail(sp);
                let egp = xa_mac_gensym(gid1);
                let esym = head(egp);
                let ar = xa_mac_adt_build_arms(vmeta, vcls, vsym, stbl, esym, tail(egp), None);
                let scnt = xa_mac_count_sym_loop(vec![head(ar)], esym, 0);
                if ((scnt > 0) && (!wcls.is_none())) {
                    let cr = xa_mac_match_scls_loop(reverse(scls), vsym, true, stbl, tail(egp), (if al_truthy(&(haswild)) { None } else { vec![sym("__xa_b_error"), "Match failure"] }));
                    cons(vec![sym("let"), vec![vec![vsym, scrut]], head(cr)], tail(cr))
                } else {
                    let er = if wcls.is_none() {
                        cons(vec![sym("__xa_b_error"), "Match failure"], tail(ar))
                    } else {
                        xa_mac_match_scls_loop(reverse(wcls), vsym, true, stbl, tail(ar), (if al_truthy(&(haswild)) { None } else { vec![sym("__xa_b_error"), "Match failure"] }))
                    };
                    let elsebody = head(er);
                    let arms2 = (if (scnt == 0) { head(ar) } else { xa_mac_subst_sym_eval(head(ar), esym, elsebody, None) });
                    let tagexpr = vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("__xa_b_vecp"), vsym],
                            vec![sym("__xa_b_fx>="), vec![sym("__xa_b_vec-len"), vsym], 1]
                        ],
                        vec![sym("__xa_b_vec-ref"), vsym, 0],
                        -1
                    ];
                    let caseexpr = cons(sym("case"), cons(tagexpr, xa_append_fast(arms2, vec![vec![sym("else"), elsebody]])));
                    cons(vec![sym("let"), vec![vec![vsym, scrut]], caseexpr], tail(er))
                }
            }
        }
    };
    let _chk = xa_mac_sbx_chk(head(res), stbl);
    res
}

/// Explicit-stack continuation helper recursively macro-expanding every element of a list.
pub fn xa_mac_rw_list(xs: Val, kstk: Val, stbl: Val, gid: Val) -> Val {
    if xs.is_none() {
        xa_mac_rw_cont(None, kstk, stbl, gid)
    } else {
        xa_mac_rw_eval(head(xs), cons(vec![0, None, tail(xs)], kstk), stbl, gid)
    }
}

/// Explicit-stack continuation helper macro-expanding `case` clause bodies while leaving key datums intact.
/// Delegates to `xa-mac-rw-clauses-mode` with `pat-p` nil so literal `case` datum keys never shadow `map`.
pub fn xa_mac_rw_clauses(cls: Val, kstk: Val, stbl: Val, gid: Val) -> Val {
    if cls.is_none() {
        xa_mac_rw_cont(None, kstk, stbl, gid)
    } else {
        xa_mac_rw_clauses_mode(cls, None, kstk, stbl, gid)
    }
}

/// Validates a typed `let`/`let*` binder `((x T) init)` and returns `(unique-base . raw-type)` so macro
/// expansion preserves the declared type for `xa-gtyp-*` checking.
/// Strips a leading `!` from a unique container type symbol or parameterized form (for `(? !T)` binders).
// local
fn xa_strip_uniq_type(typ: Val) -> Val {
    if symbolp(typ) {
        string_to_symbol((&typ.to_string()[1..typ.to_string().len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if (pairp(typ) && symbolp(head(typ))) {
        cons(
            string_to_symbol((&head(typ).to_string()[1..head(typ).to_string().len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
            tail(typ)
        )
    } else {
        typ
    }
}

/// Validates a typed `let`/`let*` binder `((x T) init)` and returns `(cons utyp stripped-type)` (`utyp` is the
/// base container name for `!T` and `(? !T)`, else nil).
pub fn xa_mac_rw_bnd_type_in(b: Val, stbl: Val) -> Val {
    if (pairp(b) && pairp(head(b))) {
        let lhs = head(b);
        if (symbolp(head(lhs)).is_none() || pairp(tail(lhs)).is_none() || (!tail(tail(lhs)).is_none())) {
            panic!("{}", "Invalid typed binding in let/let*");
        } else {
            let rawt = nth(1, lhs);
            let _vchk = xa_chk_not_values_type(rawt);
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
            let opt_u = if pairp(rawt) {
                if symbolp(head(rawt)) {
                    if (head(rawt).to_string() == "?") {
                        if pairp(tail(rawt)) {
                            (if tail(tail(rawt)).is_none() { xa_type_is_unique_p(nth(1, rawt)) } else { None })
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
            let chk_t = (if al_truthy(&(opt_u)) { vec![sym("?"), xa_strip_uniq_type(nth(1, rawt))] } else { rawt });
            let _chk = xa_norm_type_val_in(chk_t, stbl, None, fntp, true);
            let _bchk = xa_bor_chk_not_here(rawt);
            let utyp = (if al_truthy(&(opt_u)) { xa_type_unique_base(nth(1, rawt)) } else { (if al_truthy(&(xa_type_is_unique_p(rawt))) { xa_type_unique_base(rawt) } else { None }) });
            cons(utyp, chk_t)
        }
    } else {
        None
    }
}

/// Validates a typed `let`/`let*` binder `((x T) init)` and returns the base container name when `T` is `!T`.
pub fn xa_mac_rw_bnd_unique_in(b: Val, stbl: Val) -> Val {
    let ti = xa_mac_rw_bnd_type_in(b, stbl);
    if ti.is_none() {
        None
    } else {
        head(ti)
    }
}

/// Explicit-stack macro rewriter for `let`/`let*` that strips/checks binder types and tags `!T` bindings
/// with `__xa_uniq`.
pub fn xa_mac_rw_let(hd: Val, args: Val, kstk: Val, stbl: Val, gid: Val) -> Val {
    let bnds = head(args);
    let body = tail(args);
    if bnds.is_none() {
        xa_mac_rw_list(body, cons(vec![1, vec![hd, None]], kstk), stbl, gid)
    } else {
        let b0 = head(bnds);
        xa_mac_rw_eval(
            nth(1, b0),
            cons(vec![2, hd, None, tail(bnds), body, xa_mac_bnd_var(b0), xa_mac_rw_bnd_type_in(b0, stbl)], kstk),
            stbl,
            gid
        )
    }
}

/// Explicit-stack macro rewriter expanding all test and body expressions of a `cond` form.
pub fn xa_mac_rw_cond(hd: Val, args: Val, kstk: Val, stbl: Val, gid: Val) -> Val {
    if args.is_none() {
        xa_mac_rw_cont(vec![hd], kstk, stbl, gid)
    } else {
        let k1 = cons(vec![1, vec![hd]], kstk);
        xa_mac_rw_list(head(args), cons(vec![3, None, tail(args)], k1), stbl, gid)
    }
}

/// Parses `recv-match` clauses (patterns, `:when` guards, and final `((:after ms) ...)` timeout) with syntax checks.
pub fn xa_mac_parse_recv_raw(clauses: Val, seen_after: Val, pcls: Val, after_spec: Val) -> Val {
    if clauses.is_none() {
        if (pcls.is_none() && seen_after.is_none()) {
            panic!("{}", "recv-match: expected at least one clause");
        } else {
            vec![reverse(pcls), seen_after, after_spec]
        }
    } else if pairp(clauses).is_none() {
        panic!("{}", "Malformed recv-match: improper argument list");
    } else {
        let cl = head(clauses);
        if (pairp(cl).is_none() || xa_proper_list_p(cl).is_none()) {
            panic!("{}", "recv-match: invalid clause");
        } else if al_truthy(&(seen_after)) {
            panic!("{}", "recv-match: :after clause must be last");
        } else {
            let c0 = head(cl);
            if (symbolp(c0) && (string_downcase(c0.to_string()) == ":after")) {
                panic!("{}", "recv-match: :after clause must be ((:after timeout-ms) body...)");
            } else if (pairp(c0) && symbolp(head(c0)) && (string_downcase(head(c0).to_string()) == ":after")) {
                if (pairp(tail(c0)).is_none() || (!tail(tail(c0)).is_none())) {
                    panic!("{}", "recv-match: :after expects 1 timeout expression");
                } else {
                    xa_mac_parse_recv_raw(tail(clauses), true, pcls, cons(nth(1, c0), tail(cl)))
                }
            } else {
                let crest = tail(cl);
                if (pairp(crest) && symbolp(head(crest)) && (string_downcase(head(crest).to_string()) == ":when")) {
                    if pairp(tail(crest)).is_none() {
                        panic!("{}", "recv-match: :when expects guard expression");
                    } else {
                        let item = vec![xa_mac_norm_top_else(c0), true, nth(1, crest), tail(tail(crest))];
                        xa_mac_parse_recv_raw(tail(clauses), None, cons(item, pcls), after_spec)
                    }
                } else {
                    let item = vec![xa_mac_norm_top_else(c0), None, true, crest];
                    xa_mac_parse_recv_raw(tail(clauses), None, cons(item, pcls), after_spec)
                }
            }
        }
    }
}

/// Encodes parsed `recv-match` clauses as pseudo-clauses so `xa-mac-rw-clauses` expands guards and bodies uniformly.
pub fn xa_mac_recv_to_clauses_loop(pcls: Val, acc: Val) -> Val {
    if pcls.is_none() {
        reverse(acc)
    } else {
        let cl = head(pcls);
        let enc = cons(vec![head(cl), nth(1, cl)], cons(nth(2, cl), nth(3, cl)));
        xa_mac_recv_to_clauses_loop(tail(pcls), cons(enc, acc))
    }
}

/// Appends any `:after` timeout arm under `__xa_after_tag` onto the encoded `recv-match` clause list.
pub fn xa_mac_recv_to_clauses(parsed: Val) -> Val {
    let base = xa_mac_recv_to_clauses_loop(head(parsed), None);
    if al_truthy(&(nth(1, parsed))) {
        xa_append_fast(base, vec![cons(vec![sym("__xa_after_tag")], nth(2, parsed))])
    } else {
        base
    }
}

/// Scans `recv-match` pattern heads for ADT variants to enable ADT pattern matching on mailbox messages.
pub fn xa_mac_adt_detect_recv(pcls: Val, stbl: Val) -> Val {
    if pcls.is_none() {
        None
    } else {
        let cl = head(pcls);
        let hit = xa_mac_adt_detect_pat(vec![head(head(cl))], stbl);
        if hit.is_none() {
            xa_mac_adt_detect_recv(tail(pcls), stbl)
        } else {
            hit
        }
    }
}

/// Separates expanded `recv-match` pattern clauses from the optional `__xa_after_tag` timeout arm.
pub fn xa_mac_recv_split_after(rws: Val, pacc: Val) -> Val {
    if rws.is_none() {
        vec![reverse(pacc), None, None]
    } else {
        let cl = head(rws);
        if (head(head(cl)) == sym("__xa_after_tag")) {
            vec![reverse(pacc), true, tail(cl)]
        } else {
            xa_mac_recv_split_after(tail(rws), cons(cl, pacc))
        }
    }
}

/// Emits the AST loop restoring skipped message envelopes to the actor stash in original arrival order.
pub fn xa_mac_recv_stash_expr(qsym: Val, sksym: Val) -> Val {
    vec![
        sym("progn"),
        vec![
            sym("__xa_while"),
            vec![sym("__xa_b_pairp"), sksym],
            vec![
                sym("progn"),
                vec![sym("__xa_setq"), qsym, vec![sym("__xa_b_cons"), vec![sym("__xa_b_car"), sksym], qsym]],
                vec![sym("__xa_setq"), sksym, vec![sym("__xa_b_cdr"), sksym]]
            ]
        ],
        vec![sym("__xa_recv_stash_put"), qsym]
    ]
}

/// Wraps a `recv-match` `:when` guard: installs the skipped, peeked and remaining stash envelopes in `TLS[65480]` FIFO
/// order (enveloping an MPSC message once), then reconciles the post-guard stash purely by envelope identity. The
/// installed view is cached in the view symbol (rsyms 10) and reused while it stays exact (skipping a message keeps
/// its content), so a scan of N messages whose guards all run builds the view once instead of N times.
pub fn xa_mac_recv_guard_wrap(rguard: Val, rsyms: Val, gid: Val) -> Val {
    let mgsym = nth(0, rsyms);
    let qsym = nth(1, rsyms);
    let sksym = nth(2, rsyms);
    let stlsym = nth(5, rsyms);
    let q0oksym = nth(7, rsyms);
    let mesym = nth(9, rsyms);
    let vwsym = nth(10, rsyms);
    let g0 = xa_mac_gensym(gid);
    let accsym = head(g0);
    let g1 = xa_mac_gensym(tail(g0));
    let tmpsym = head(g1);
    let g2 = xa_mac_gensym(tail(g1));
    let savedsym = head(g2);
    let g3 = xa_mac_gensym(tail(g2));
    let gvsym = head(g3);
    let g4 = xa_mac_gensym(tail(g3));
    let postsym = head(g4);
    let g5 = xa_mac_gensym(tail(g4));
    let sfsym = head(g5);
    let g6 = xa_mac_gensym(tail(g5));
    let cursym = head(g6);
    let g7 = xa_mac_gensym(tail(g6));
    let nsksym = head(g7);
    let build_saved = vec![
        sym("let"),
        vec![vec![accsym, vec![sym("__xa_b_cons"), mesym, qsym]], vec![tmpsym, sksym]],
        vec![
            sym("__xa_while"),
            vec![sym("__xa_b_pairp"), tmpsym],
            vec![
                sym("progn"),
                vec![sym("__xa_setq"), accsym, vec![sym("__xa_b_cons"), vec![sym("__xa_b_car"), tmpsym], accsym]],
                vec![sym("__xa_setq"), tmpsym, vec![sym("__xa_b_cdr"), tmpsym]]
            ]
        ],
        accsym
    ];
    let reconcile = vec![
        sym("let"),
        vec![vec![sfsym, savedsym], vec![cursym, postsym], vec![nsksym, None]],
        vec![sym("__xa_setq"), q0oksym, None],
        vec![sym("__xa_setq"), vwsym, None],
        vec![
            sym("__xa_while"),
            vec![
                sym("and"),
                vec![sym("__xa_b_pairp"), cursym],
                vec![sym("__xa_b_not"), vec![sym("__xa_b_eq"), vec![sym("__xa_b_car"), sfsym], mesym]]
            ],
            vec![
                sym("if"),
                vec![sym("__xa_b_eq"), vec![sym("__xa_b_car"), cursym], vec![sym("__xa_b_car"), sfsym]],
                vec![
                    sym("progn"),
                    vec![sym("__xa_setq"), nsksym, vec![sym("__xa_b_cons"), vec![sym("__xa_b_car"), cursym], nsksym]],
                    vec![sym("__xa_setq"), cursym, vec![sym("__xa_b_cdr"), cursym]],
                    vec![sym("__xa_setq"), sfsym, vec![sym("__xa_b_cdr"), sfsym]]
                ],
                vec![sym("__xa_setq"), sfsym, vec![sym("__xa_b_cdr"), sfsym]]
            ]
        ],
        vec![sym("__xa_setq"), sksym, nsksym],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("__xa_b_pairp"), cursym],
                vec![sym("__xa_b_eq"), vec![sym("__xa_b_car"), cursym], mesym]
            ],
            vec![sym("__xa_setq"), qsym, vec![sym("__xa_b_cdr"), cursym]],
            vec![sym("progn"), vec![sym("__xa_setq"), stlsym, true], vec![sym("__xa_setq"), qsym, cursym]]
        ]
    ];
    let wrapped = vec![
        sym("progn"),
        vec![sym("if"), mesym, None, vec![sym("__xa_setq"), mesym, vec![sym("__xa_b_cons"), mgsym, None]]],
        vec![
            sym("let"),
            vec![
                vec![
                    savedsym,
                    vec![sym("progn"), vec![sym("if"), vwsym, None, vec![sym("__xa_setq"), vwsym, build_saved]], vwsym]
                ]
            ],
            vec![sym("__xa_recv_stash_put"), savedsym],
            vec![
                sym("let"),
                vec![vec![gvsym, rguard]],
                vec![
                    sym("let"),
                    vec![vec![postsym, vec![sym("__xa_recv_stash_take")]]],
                    vec![sym("if"), vec![sym("__xa_b_eq"), postsym, savedsym], None, reconcile]
                ],
                gvsym
            ]
        ]
    ];
    cons(wrapped, tail(g7))
}

/// Checks whether any parsed `recv-match` pattern clause carries a `:when` guard.
pub fn xa_mac_recv_has_guard_p(pcls: Val) -> Val {
    if pcls.is_none() {
        None
    } else if al_truthy(&(nth(1, head(head(pcls))))) {
        true
    } else {
        xa_mac_recv_has_guard_p(tail(pcls))
    }
}

/// Returns list of pattern variable symbols for a `recv-match` pattern.
pub fn xa_mac_recv_pvars(pat: Val, allow_adt: Val, stbl: Val) -> Val {
    xa_mac_strs_to_syms(reverse(xa_mac_avl_vals_stk(vec![xa_mac_pat_flat_vars_loop(vec![pat], allow_adt, stbl, None)], None)), None)
}

/// Generates gensym capture temporaries for each pattern variable.
pub fn xa_mac_recv_gen_caps(pvars: Val, gid: Val, acc: Val) -> Val {
    if pvars.is_none() {
        cons(reverse(acc), gid)
    } else {
        let g = xa_mac_gensym(gid);
        xa_mac_recv_gen_caps(tail(pvars), tail(g), cons(head(g), acc))
    }
}

/// Builds `__xa_setq` capture chain copying pattern variables into their capture temps.
pub fn xa_mac_recv_cap_setqs(pvars: Val, caps: Val, acc: Val) -> Val {
    if pvars.is_none() {
        reverse(acc)
    } else {
        xa_mac_recv_cap_setqs(tail(pvars), tail(caps), cons(vec![sym("__xa_setq"), head(caps), head(pvars)], acc))
    }
}

/// Accumulates `(cap nil)` let-bindings for capture temporaries.
pub fn xa_mac_recv_acc_capbnds(caps: Val, acc: Val) -> Val {
    if caps.is_none() {
        acc
    } else {
        xa_mac_recv_acc_capbnds(tail(caps), cons(vec![head(caps), None], acc))
    }
}

/// Zips pattern variable symbols and capture temps into `((v1 cap1) ...)` let-bindings.
pub fn xa_mac_recv_zip_bnds(pvars: Val, caps: Val, acc: Val) -> Val {
    if pvars.is_none() {
        reverse(acc)
    } else {
        xa_mac_recv_zip_bnds(tail(pvars), tail(caps), cons(vec![head(pvars), head(caps)], acc))
    }
}

/// Wraps a clause body in a `let` rebinding pattern variables from their capture temporaries.
pub fn xa_mac_recv_rebind_body(pvars: Val, caps: Val, bexpr: Val) -> Val {
    if pvars.is_none() {
        bexpr
    } else {
        vec![sym("let"), xa_mac_recv_zip_bnds(pvars, caps, None), bexpr]
    }
}

/// Tail-recursively folds reversed dispatch entries into an `if`-chain dispatching on `armsym`.
pub fn xa_mac_recv_build_dispatch_loop(rdinfo: Val, armsym: Val, acc: Val) -> Val {
    if rdinfo.is_none() {
        acc
    } else {
        let entry = head(rdinfo);
        let aidx = head(entry);
        let pvars = nth(1, entry);
        let caps = nth(2, entry);
        let bexpr = nth(3, entry);
        let rbody = xa_mac_recv_rebind_body(pvars, caps, bexpr);
        xa_mac_recv_build_dispatch_loop(tail(rdinfo), armsym, vec![sym("if"), vec![sym("__xa_b_eq"), armsym, aidx], rbody, acc])
    }
}

/// Builds an `if`-chain dispatching on `armsym` to evaluate each clause body in tail position.
/// When `has-fb` is nil, the last arm becomes the unconditional else branch (no dead-nil residual).
pub fn xa_mac_recv_build_dispatch(dinfo: Val, armsym: Val, has_fb: Val, fallback: Val) -> Val {
    if dinfo.is_none() {
        fallback
    } else {
        let rd = reverse(dinfo);
        if al_truthy(&(has_fb)) {
            xa_mac_recv_build_dispatch_loop(rd, armsym, fallback)
        } else {
            let last_e = head(rd);
            let last_body = xa_mac_recv_rebind_body(nth(1, last_e), nth(2, last_e), nth(3, last_e));
            xa_mac_recv_build_dispatch_loop(tail(rd), armsym, last_body)
        }
    }
}

/// Compiles `recv-match` arms with TCO: pattern tests capture variables and set an arm index inside the loop,
/// then clause bodies execute in tail position after the loop via dispatch on the arm index.
pub fn xa_mac_recv_clauses_loop(rcls: Val, rsyms: Val, any_g: Val, allow_adt: Val, stbl: Val, gid: Val, acc: Val, aidx: Val, dacc: Val, capbnds: Val) -> Val {
    if rcls.is_none() {
        let mexpr = (if acc.is_none() { None } else { (if tail(acc).is_none() { head(acc) } else { cons(sym("or"), acc) }) });
        vec![mexpr, gid, reverse(dacc), reverse(capbnds)]
    } else {
        let mgsym = nth(0, rsyms);
        let qsym = nth(1, rsyms);
        let sksym = nth(2, rsyms);
        let rssym = nth(3, rsyms);
        let dnsym = nth(4, rsyms);
        let stlsym = nth(5, rsyms);
        let q0sym = nth(6, rsyms);
        let q0oksym = nth(7, rsyms);
        let fromqsym = nth(8, rsyms);
        let cl = head(rcls);
        let hdr = head(cl);
        let pat = head(hdr);
        let hasg = nth(1, hdr);
        let rguard0 = head(tail(cl));
        let rbody = tail(tail(cl));
        let _dup = xa_mac_pat_dup_loop(vec![pat], None, None, allow_adt, stbl, 1, 0, 0);
        let _orok = xa_mac_check_or_vars_pat(pat, allow_adt, stbl);
        let bexpr0 = xa_mac_mk_progn(rbody);
        let pvars = xa_mac_recv_pvars(pat, allow_adt, stbl);
        let gc = xa_mac_recv_gen_caps(pvars, gid, None);
        let caps = head(gc);
        let gid1 = tail(gc);
        let cap_setqs = xa_mac_recv_cap_setqs(pvars, caps, None);
        let act = cons(
            sym("progn"),
            cons(
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("__xa_b_not"), fromqsym], q0oksym],
                    vec![sym("__xa_recv_stash_put"), q0sym],
                    xa_mac_recv_stash_expr(qsym, sksym)
                ],
                xa_append_fast(
                    cap_setqs,
                    vec![vec![sym("__xa_setq"), rssym, aidx], vec![sym("__xa_setq"), dnsym, true], true]
                )
            )
        );
        let gw = if al_truthy(&(hasg)) {
            xa_mac_recv_guard_wrap(rguard0, rsyms, gid1)
        } else {
            cons(rguard0, gid1)
        };
        let mr = xa_mac_match_clause_one(pat, hasg, head(gw), act, mgsym, allow_adt, stbl, tail(gw), None);
        let cl_expr = (if al_truthy(&(any_g)) { vec![sym("if"), stlsym, None, head(mr)] } else { head(mr) });
        let dentry = vec![aidx, pvars, caps, bexpr0];
        let new_capbnds = xa_mac_recv_acc_capbnds(caps, capbnds);
        xa_mac_recv_clauses_loop(tail(rcls), rsyms, any_g, allow_adt, stbl, tail(mr), cons(cl_expr, acc), (aidx + 1), cons(dentry, dacc), new_capbnds)
    }
}

/// Emits the guarded `recv-match` mailbox drain run after each blocking pull: it invalidates the cached guard view and
/// moves up to 64 + (messages drained so far) further already-queued messages into the scan queue as envelopes, so the
/// view is rebuilt once per batch rather than once per message. Draining stops at an empty mailbox (never blocks).
pub fn xa_mac_recv_drain_exprs(qsym: Val, q0oksym: Val, vwsym: Val, dtsym: Val, dasym: Val, dcsym: Val, dmsym: Val, dgsym: Val) -> Val {
    vec![
        vec![sym("__xa_setq"), vwsym, None],
        vec![
            sym("let"),
            vec![vec![dasym, None], vec![dcsym, 0], vec![dmsym, true]],
            vec![
                sym("__xa_while"),
                dmsym,
                vec![
                    sym("if"),
                    vec![sym("__xa_b_fx<"), dcsym, vec![sym("__xa_b_fx+"), dtsym, 64]],
                    vec![
                        sym("let"),
                        vec![vec![dgsym, vec![sym("__xa_recv_mbox_raw"), 0]]],
                        vec![
                            sym("if"),
                            vec![sym("__xa_b_null"), dgsym],
                            vec![sym("__xa_setq"), dmsym, None],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("__xa_setq"),
                                    dasym,
                                    vec![sym("__xa_b_cons"), vec![sym("__xa_b_cons"), vec![sym("__xa_b_cdr"), dgsym], None], dasym]
                                ],
                                vec![sym("__xa_setq"), dcsym, vec![sym("__xa_b_fx+"), dcsym, 1]]
                            ]
                        ]
                    ],
                    vec![sym("__xa_setq"), dmsym, None]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("__xa_b_null"), dasym],
                None,
                vec![
                    sym("progn"),
                    vec![sym("__xa_setq"), qsym, vec![sym("__xa_b_reverse"), dasym]],
                    vec![sym("__xa_setq"), q0oksym, None],
                    vec![sym("__xa_setq"), dtsym, vec![sym("__xa_b_fx+"), dtsym, dcsym]]
                ]
            ]
        ]
    ]
}

/// Lowers `recv-match` into an actor mailbox-scanning `__xa_while` loop with TCO: clause bodies execute in tail
/// position after the loop via arm-index dispatch, enabling self-recursive actor loops without stack overflow.
pub fn xa_mac_expand_recv_match(rws: Val, stbl: Val, gid: Val) -> Val {
    let sp = xa_mac_recv_split_after(rws, None);
    let pcls = head(sp);
    let hasafter = nth(1, sp);
    let aspec = nth(2, sp);
    let any_g = xa_mac_recv_has_guard_p(pcls);
    let allow_adt = if (!((xa_mac_adt_detect_recv(pcls, stbl)).is_none())) {
        true
    } else {
        xa_mac_has_any_adt_recv(pcls, stbl)
    };
    let g0 = xa_mac_gensym(gid);
    let dlsym = head(g0);
    let g1 = xa_mac_gensym(tail(g0));
    let q0sym = head(g1);
    let g2 = xa_mac_gensym(tail(g1));
    let qsym = head(g2);
    let g3 = xa_mac_gensym(tail(g2));
    let q0oksym = head(g3);
    let g4 = xa_mac_gensym(tail(g3));
    let fromqsym = head(g4);
    let g5 = xa_mac_gensym(tail(g4));
    let sksym = head(g5);
    let g6 = xa_mac_gensym(tail(g5));
    let rssym = head(g6);
    let g7 = xa_mac_gensym(tail(g6));
    let dnsym = head(g7);
    let g8 = xa_mac_gensym(tail(g7));
    let hvsym = head(g8);
    let g9 = xa_mac_gensym(tail(g8));
    let mgsym = head(g9);
    let g10 = xa_mac_gensym(tail(g9));
    let gotsym = head(g10);
    let g11 = xa_mac_gensym(tail(g10));
    let stlsym = head(g11);
    let g12 = xa_mac_gensym(tail(g11));
    let mesym = head(g12);
    let g13 = (if al_truthy(&(any_g)) { xa_mac_gensym(tail(g12)) } else { g12 });
    let vwsym = (if al_truthy(&(any_g)) { head(g13) } else { None });
    let rsyms = vec![mgsym, qsym, sksym, rssym, dnsym, stlsym, q0sym, q0oksym, fromqsym, mesym, vwsym];
    let cr = xa_mac_recv_clauses_loop(reverse(pcls), rsyms, any_g, allow_adt, stbl, tail(g13), None, 1, None, None);
    let match_expr = head(cr);
    let gd0 = (if al_truthy(&(any_g)) { xa_mac_gensym(nth(1, cr)) } else { None });
    let dtsym = (if al_truthy(&(any_g)) { head(gd0) } else { None });
    let gd1 = (if al_truthy(&(any_g)) { xa_mac_gensym(tail(gd0)) } else { None });
    let dasym = (if al_truthy(&(any_g)) { head(gd1) } else { None });
    let gd2 = (if al_truthy(&(any_g)) { xa_mac_gensym(tail(gd1)) } else { None });
    let dcsym = (if al_truthy(&(any_g)) { head(gd2) } else { None });
    let gd3 = (if al_truthy(&(any_g)) { xa_mac_gensym(tail(gd2)) } else { None });
    let dmsym = (if al_truthy(&(any_g)) { head(gd3) } else { None });
    let gd4 = (if al_truthy(&(any_g)) { xa_mac_gensym(tail(gd3)) } else { None });
    let dgsym = (if al_truthy(&(any_g)) { head(gd4) } else { None });
    let gid_f = (if al_truthy(&(any_g)) { tail(gd4) } else { nth(1, cr) });
    let dispatch_info = nth(2, cr);
    let capture_bnds = nth(3, cr);
    let ams = (if al_truthy(&(hasafter)) { head(aspec) } else { None });
    let abody = (if al_truthy(&(hasafter)) { xa_mac_mk_progn(tail(aspec)) } else { None });
    let after_fallback = (if al_truthy(&(hasafter)) { abody } else { None });
    let dispatch = xa_mac_recv_build_dispatch(dispatch_info, rssym, hasafter, after_fallback);
    let to_act = vec![
        sym("progn"),
        vec![
            sym("__xa_recv_stash_put"),
            vec![
                sym("if"),
                q0oksym,
                q0sym,
                vec![sym("if"), vec![sym("__xa_b_null"), sksym], None, vec![sym("__xa_b_reverse"), sksym]]
            ]
        ],
        vec![sym("__xa_setq"), rssym, 0],
        vec![sym("__xa_setq"), hvsym, None],
        vec![sym("__xa_setq"), dnsym, true]
    ];
    let pop_or_wait = vec![
        sym("if"),
        vec![sym("__xa_b_pairp"), qsym],
        vec![
            sym("progn"),
            vec![sym("__xa_setq"), mesym, vec![sym("__xa_b_car"), qsym]],
            vec![sym("__xa_setq"), mgsym, vec![sym("__xa_b_car"), mesym]],
            vec![sym("__xa_setq"), qsym, vec![sym("__xa_b_cdr"), qsym]],
            vec![sym("__xa_setq"), fromqsym, true],
            vec![sym("__xa_setq"), stlsym, None],
            vec![sym("__xa_setq"), hvsym, true]
        ],
        vec![
            sym("let"),
            vec![vec![gotsym, vec![sym("__xa_recv_mbox_raw"), dlsym]]],
            vec![
                sym("if"),
                vec![sym("__xa_b_null"), gotsym],
                to_act,
                xa_append_fast(
                    vec![
                        sym("progn"),
                        vec![sym("__xa_setq"), mgsym, vec![sym("__xa_b_cdr"), gotsym]],
                        vec![sym("__xa_setq"), mesym, None],
                        vec![sym("__xa_setq"), fromqsym, None],
                        vec![sym("__xa_setq"), stlsym, None],
                        vec![sym("__xa_setq"), hvsym, true]
                    ],
                    if al_truthy(&(any_g)) {
                        xa_mac_recv_drain_exprs(qsym, q0oksym, vwsym, dtsym, dasym, dcsym, dmsym, dgsym)
                    } else {
                        None
                    }
                )
            ]
        ]
    ];
    let skip_act = vec![
        sym("progn"),
        vec![sym("if"), fromqsym, None, vec![sym("__xa_setq"), q0oksym, None]],
        vec![
            sym("__xa_setq"),
            sksym,
            vec![
                sym("__xa_b_cons"),
                vec![sym("if"), mesym, mesym, vec![sym("__xa_b_cons"), mgsym, None]],
                sksym
            ]
        ]
    ];
    let disp = if match_expr.is_none() {
        skip_act
    } else {
        vec![
            sym("if"),
            match_expr,
            None,
            (if al_truthy(&(any_g)) { vec![sym("if"), stlsym, None, skip_act] } else { skip_act })
        ]
    };
    let wloop = vec![
        sym("__xa_while"),
        vec![sym("__xa_b_not"), dnsym],
        vec![sym("progn"), pop_or_wait, vec![sym("if"), hvsym, disp, None]]
    ];
    let form = vec![
        sym("let"),
        vec![
            vec![dlsym, vec![sym("__xa_recv_deadline"), ams]],
            vec![q0sym, vec![sym("__xa_recv_stash_take")]]
        ],
        vec![
            sym("let"),
            xa_append_fast(
                vec![
                    vec![qsym, q0sym],
                    vec![q0oksym, true],
                    vec![fromqsym, None],
                    vec![sksym, None],
                    vec![dnsym, None],
                    vec![rssym, None],
                    vec![hvsym, None],
                    vec![mgsym, None],
                    vec![mesym, None],
                    vec![stlsym, None]
                ],
                xa_append_fast(
                    (if al_truthy(&(any_g)) { vec![vec![vwsym, q0sym], vec![dtsym, 0]] } else { None }),
                    capture_bnds
                )
            ),
            wloop,
            dispatch
        ]
    ];
    let _chk = xa_mac_sbx_chk(form, stbl);
    cons(form, gid_f)
}

/// Validates `par-let` binding list shapes and any typed/`!T` binder annotations before thunk generation.
pub fn xa_mac_par_validate_bnds(bnds: Val, stbl: Val) -> Val {
    if bnds.is_none() {
        true
    } else {
        let b = head(bnds);
        if (pairp(b).is_none() ||
            xa_proper_list_p(b).is_none() ||
            pairp(tail(b)).is_none() ||
            (!tail(tail(b)).is_none())) {
            panic!("{}", "par-let: expected bindings and body");
        } else {
            let lhs = head(b);
            if symbolp(lhs) {
                xa_mac_par_validate_bnds(tail(bnds), stbl)
            } else if pairp(lhs) {
                let _chk = xa_mac_rw_bnd_unique_in(b, stbl);
                xa_mac_par_validate_bnds(tail(bnds), stbl)
            } else {
                panic!("{}", "par-let: expected bindings and body");
            }
        }
    }
}

/// Wraps each `par-let` initializer in a zero-arg lambda thunk (preserving `__xa_uniq` wrappers) for `__xa_par_run`.
pub fn xa_mac_par_build_thunks(lhss: Val, vals: Val, stbl: Val, acc: Val) -> Val {
    if lhss.is_none() {
        reverse(acc)
    } else {
        let lhs = head(lhss);
        let val0 = head(vals);
        let tinfo = xa_mac_rw_bnd_type_in(vec![lhs, None], stbl);
        let tbody = if tinfo.is_none() {
            val0
        } else {
            vec![sym("__xa_uniq"), head(tinfo), val0, vec![sym("quote"), tail(tinfo)]]
        };
        xa_mac_par_build_thunks(tail(lhss), tail(vals), stbl, cons(vec![sym("lambda"), None, tbody], acc))
    }
}

/// Builds `let` bindings extracting each `par-let` result via `__xa_par_ref` and re-applying `__xa_uniq` tags.
pub fn xa_mac_par_build_extracts(lhss: Val, gsym: Val, idx: Val, stbl: Val, acc: Val) -> Val {
    if lhss.is_none() {
        reverse(acc)
    } else {
        let lhs = head(lhss);
        let rawrhs = vec![sym("__xa_par_ref"), gsym, idx];
        let tinfo = xa_mac_rw_bnd_type_in(vec![lhs, None], stbl);
        let bvar = xa_mac_bnd_var(vec![lhs, None]);
        let vrhs = if tinfo.is_none() {
            rawrhs
        } else {
            vec![sym("__xa_uniq"), head(tinfo), rawrhs, vec![sym("quote"), tail(tinfo)]]
        };
        xa_mac_par_build_extracts(tail(lhss), gsym, (idx + 1), stbl, cons(vec![bvar, vrhs], acc))
    }
}

/// Explicit-stack macro rewriter lowering `par-let` into parallel thunk execution via `__xa_par_run`.
pub fn xa_mac_rw_par_let(args: Val, kstk: Val, stbl: Val, gid: Val) -> Val {
    if (pairp(args).is_none() ||
        xa_proper_list_p(args).is_none() ||
        pairp(tail(args)).is_none() ||
        xa_proper_list_p(head(args)).is_none()) {
        panic!("{}", "par-let: expected bindings and body");
    } else {
        let bnds = head(args);
        let body = tail(args);
        let _ok = xa_mac_par_validate_bnds(bnds, stbl);
        if bnds.is_none() {
            xa_mac_rw_list(body, cons(vec![12, None, None], kstk), stbl, gid)
        } else {
            let b0 = head(bnds);
            xa_mac_rw_eval(nth(1, b0), cons(vec![11, None, tail(bnds), vec![head(b0)], body], kstk), stbl, gid)
        }
    }
}

/// Explicit-stack macro rewriter validating 1-arg `(future e)` and lowering it to `(__xa_future (lambda () e))`.
pub fn xa_mac_rw_future(args: Val, kstk: Val, stbl: Val, gid: Val) -> Val {
    if (pairp(args).is_none() || xa_proper_list_p(args).is_none() || (!tail(args).is_none())) {
        panic!("{}", "future expects 1 argument");
    } else {
        xa_mac_rw_eval(head(args), cons(vec![10], kstk), stbl, gid)
    }
}

/// Rejects special forms and macro/definition heads as `->>` pipeline steps (preserving One Reader parity).
pub fn xa_mac_thread_bad_head_p(hn: Val) -> Val {
    xa_str_in(
        hn,
        "quote",
        "__xa_vec_lit",
        "if",
        "cond",
        "case",
        "match",
        "recv-match",
        "let",
        "let*",
        "par-let",
        "mv-let",
        "bind",
        "lambda",
        "progn",
        "and",
        "or",
        "def",
        "defun",
        "def-",
        "defun-local",
        "struct",
        "defstruct",
        "data",
        "module",
        "import",
        "export",
        "setq",
        "defvar",
        "while",
        "with-arena",
        "catch-return",
        "return-val",
        "values",
        "future",
        "map",
        "->>",
        "quasiquote",
        "unquote",
        "unquote-splicing",
        "defmacro",
        "if-some",
        "when-some",
        "if-match",
        "when-match",
        "pack-dyn",
        "newtype"
    )
}

/// Validates every `->>` pipeline step is a callable symbol or proper list with a non-special-form head.
pub fn xa_chk_shape_thread_steps(steps: Val) -> Val {
    if steps.is_none() {
        true
    } else {
        let st = head(steps);
        if symbolp(st) {
            if (st.is_none() || al_truthy(&(xa_mac_thread_bad_head_p(string_downcase(st.to_string()))))) {
                panic!("{}", concat("Invalid ->> step: ", format_sexp(st)));
            } else {
                xa_chk_shape_thread_steps(tail(steps))
            }
        } else if (pairp(st) && (xa_chk_plen(st, 0) > 0)) {
            let shd = head(st);
            if (pairp(shd) ||
                (symbolp(shd) && xa_mac_thread_bad_head_p(string_downcase(shd.to_string())).is_none())) {
                xa_chk_shape_thread_steps(tail(steps))
            } else {
                panic!("{}", concat("Invalid ->> step: ", format_sexp(st)));
            }
        } else {
            panic!("{}", concat("Invalid ->> step: ", format_sexp(st)));
        }
    }
}

/// Appends the threaded temp after the shape pass has validated every pipeline step.
pub fn xa_mac_thread_apply(step: Val, tsym: Val) -> Val {
    if symbolp(step) {
        vec![step, tsym]
    } else {
        xa_append_fast(step, vec![tsym])
    }
}

/// Builds the `let*` chain threading a single hygienic `__th_` variable left-to-right through `->>` steps.
pub fn xa_mac_thread_build(steps: Val, tsym: Val, acc: Val) -> Val {
    if tail(steps).is_none() {
        vec![sym("let*"), reverse(acc), xa_mac_thread_apply(head(steps), tsym)]
    } else {
        xa_mac_thread_build(tail(steps), tsym, cons(vec![tsym, xa_mac_thread_apply(head(steps), tsym)], acc))
    }
}

/// Expands `->>` thread-last pipelines with sandbox size checks and recursively expands the result.
pub fn xa_mac_rw_thread(args: Val, kstk: Val, stbl: Val, gid: Val) -> Val {
    if (pairp(args).is_none() || xa_proper_list_p(args).is_none()) {
        panic!("{}", "Syntax error: ->> requires at least 1 argument");
    } else {
        let _chk = xa_chk_shape_thread_steps(tail(args));
        if tail(args).is_none() {
            xa_mac_rw_eval(head(args), kstk, stbl, gid)
        } else {
            let gs = xa_mac_gensym_pfx("__th_", gid);
            let tsym = head(gs);
            let gid1 = tail(gs);
            let form = xa_mac_thread_build(tail(args), tsym, vec![vec![tsym, head(args)]]);
            let _sbx = xa_mac_sbx_chk(form, stbl);
            xa_mac_rw_eval(form, kstk, stbl, gid1)
        }
    }
}

/// Continuation helper for `case` (`pat-p` nil) and `match`/`recv-match` (`pat-p` t) clauses; when a pattern
/// binds `map`, shadows `map` for that clause's guard and body while restoring the outer `stbl` before the next clause.
pub fn xa_mac_rw_clauses_mode(cls: Val, pat_p: Val, kstk: Val, stbl: Val, gid: Val) -> Val {
    if cls.is_none() {
        xa_mac_rw_cont(None, kstk, stbl, gid)
    } else {
        let cl0 = head(cls);
        let k1 = cons(vec![4, None, tail(cls), head(cl0), pat_p], kstk);
        let sc = xa_mac_with_map_shad(
            (if al_truthy(&(pat_p)) { xa_mac_pat_binds_map_p(head(cl0)) } else { None }),
            stbl,
            k1
        );
        xa_mac_rw_list(tail(cl0), tail(sc), head(sc), gid)
    }
}

