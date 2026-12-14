// [Alien pure view (rust) | 170 fns, 0 structs | 0 effectful]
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

/// Lowercased head name of a compound pattern, or "" for an atom or a non-symbol head.
pub fn xa_mpat_hn(p: Val) -> Val {
    if (pairp(p) && symbolp(head(p)) && (!head(p).is_none())) {
        string_downcase(head(p).to_string())
    } else {
        ""
    }
}

/// True for a `(record ...)` pattern.
pub fn xa_mpat_rec_p(p: Val) -> Val {
    (xa_mpat_hn(p) == "record")
}

/// True for a `(: p T)` type pattern.
pub fn xa_mpat_ty_p(p: Val) -> Val {
    (xa_mpat_hn(p) == ":")
}

/// Wraps a compiler-generated pure read so the generic checker types it `any` without typing the read itself:
/// probe reads may touch keys or slots a member of the scrutinee type lacks, and binder types come from markers.
pub fn xa_mpat_many(e: Val) -> Val {
    vec![sym("__xa_uniq"), None, e, None, vec![sym("quote"), vec![sym("__xa_many")]]]
}

/// Builds a 4-slot typing marker `(__xa_uniq nil e nil (quote spec))`.
pub fn xa_mpat_mark(e: Val, spec: Val) -> Val {
    vec![sym("__xa_uniq"), None, e, None, vec![sym("quote"), spec]]
}

/// Splits record pattern items into `(items . open-p)`, rejecting an `&open` that is not the last item.
pub fn xa_mpat_rec_items(args: Val, acc: Val) -> Val {
    if args.is_none() {
        cons(reverse(acc), None)
    } else if pairp(args).is_none() {
        panic!("{}", "Match error: &open must end a record pattern");
    } else if al_truthy(&(xa_rec_sym_is_p(head(args), "&open"))) {
        if tail(args).is_none() {
            cons(reverse(acc), true)
        } else {
            panic!("{}", "Match error: &open must end a record pattern");
        }
    } else {
        xa_mpat_rec_items(tail(args), cons(head(args), acc))
    }
}

/// Raises the malformed record field diagnostic for field item `it`.
pub fn xa_mpat_bad_field(it: Val) -> Val {
    panic!("{}", concat("Match error: malformed record field pattern ", concat(format_sexp(it), ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)")));
}

/// True for `t` and `nil`, the literal patterns that may never bind.
pub fn xa_mpat_tnil_p(x: Val) -> Val {
    if x.is_none() {
        true
    } else {
        if al_eq(x, true) {
            true
        } else {
            (if symbolp(x) { xa_str_in(string_downcase(x.to_string()), "t", "nil") } else { None })
        }
    }
}

/// Rejects a pun or a defaulted binder that would bind `t` or `nil`.
pub fn xa_mpat_tnil_err(it: Val, kstr: Val, nm: Val) -> Val {
    panic!("{}", concat("Match error: record pattern pun ", concat(format_sexp(it), concat(" cannot bind ", concat(nm, concat("; write (", concat(kstr, " name)")))))));
}

/// Parses the defaulted field `(:k :opt x dflt)`, whose binder slot must be a variable symbol or `_`.
pub fn xa_mpat_parse_dflt(it: Val, kstr: Val) -> Val {
    let x = nth(2, it);
    if al_truthy(&(xa_mpat_tnil_p(x))) {
        xa_mpat_tnil_err(it, kstr, (if x.is_none() { "nil" } else { string_downcase(x.to_string()) }))
    } else if symbolp(x) {
        vec![kstr, "dflt", x, nth(3, it)]
    } else {
        panic!("{}", concat("Match error: record pattern default for ", concat(kstr, " needs a binder or _ (a refutable pattern cannot follow a default)")));
    }
}

/// Parses one record pattern field into `(key mode sub dflt [pun])` with mode "req", "opt" or "dflt"; a pun's
/// sub-pattern is the binder named after the key, flagged so validation can reject a pun naming a variant.
pub fn xa_mpat_parse_field(it: Val) -> Val {
    if (pairp(it).is_none() || xa_proper_list_p(it).is_none()) {
        xa_mpat_bad_field(it)
    } else {
        let k = head(it);
        let kstr = xa_rec_kw_name(k);
        let n = xa_list_len(it);
        if kstr.is_none() {
            panic!("{}", concat("Match error: record pattern key must be a keyword symbol, got ", format_sexp(k)));
        } else if (n == 1) {
            let nm = string_downcase((&kstr[1..kstr.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            if al_truthy(&(xa_str_in(nm, "t", "nil"))) {
                xa_mpat_tnil_err(it, kstr, nm)
            } else {
                vec![kstr, "req", string_to_symbol(nm), None, true]
            }
        } else if ((n == 2) && (xa_rec_sym_is_p(nth(1, it), ":opt")).is_none()) {
            vec![kstr, "req", nth(1, it), None]
        } else if ((n == 3) && al_truthy(&(xa_rec_sym_is_p(nth(1, it), ":opt")))) {
            vec![kstr, "opt", nth(2, it), None]
        } else if ((n == 4) && al_truthy(&(xa_rec_sym_is_p(nth(1, it), ":opt")))) {
            xa_mpat_parse_dflt(it, kstr)
        } else {
            xa_mpat_bad_field(it)
        }
    }
}

/// Parses field items in written order, rejecting a repeated key.
pub fn xa_mpat_parse_fields(items: Val, seen: Val, acc: Val) -> Val {
    if items.is_none() {
        reverse(acc)
    } else {
        let f = xa_mpat_parse_field(head(items));
        let k = head(f);
        if (!((xa_sb_has_p(k, seen)).is_none())) {
            panic!("{}", concat("Match error: duplicate record pattern key ", k));
        } else {
            xa_mpat_parse_fields(tail(items), xa_avl_put(k, true, seen), cons(f, acc))
        }
    }
}

/// Parses a record pattern into `(fields open-p)`; fields keep their written order.
pub fn xa_mpat_parse_rec(p: Val) -> Val {
    let ir = xa_mpat_rec_items(tail(p), None);
    vec![xa_mpat_parse_fields(head(ir), None, None), tail(ir)]
}

/// Validates a type pattern `(: p T)` and returns `(p . T)`.
pub fn xa_mpat_parse_ty(p: Val) -> Val {
    if (al_truthy(&(xa_proper_list_p(p))) && (xa_list_len(p) == 3)) {
        cons(nth(1, p), nth(2, p))
    } else {
        panic!("{}", concat("Match error: type pattern expects (: pattern type), got ", format_sexp(p)));
    }
}

/// Sub-patterns of parsed record fields in written order.
pub fn xa_mpat_field_subs(fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else {
        xa_mpat_field_subs(tail(fs), cons(nth(2, head(fs)), acc))
    }
}

/// True when a parsed field list holds a defaulted field.
pub fn xa_mpat_has_dflt_p(fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if (nth(1, head(fs)) == "dflt") {
        true
    } else {
        xa_mpat_has_dflt_p(tail(fs))
    }
}

/// Sub-patterns of a pattern: a record's field patterns (never keys or defaults), a type pattern's inner pattern
/// (never its type), every argument of another compound pattern, and none for literals.
pub fn xa_mpat_kids(p: Val) -> Val {
    let hn = xa_mpat_hn(p);
    if ((hn == "") || (hn == "quote") || (hn == "__xa_vec_lit")) {
        None
    } else if (hn == "record") {
        xa_mpat_field_subs(head(xa_mpat_parse_rec(p)), None)
    } else if (hn == ":") {
        vec![head(xa_mpat_parse_ty(p))]
    } else if al_truthy(&(xa_proper_list_p(tail(p)))) {
        tail(p)
    } else {
        None
    }
}

/// Pushes `(kid . flag)` frames so the first kid is processed first.
pub fn xa_mpat_push_kids(rks: Val, flag: Val, rem: Val) -> Val {
    if rks.is_none() {
        rem
    } else {
        xa_mpat_push_kids(tail(rks), flag, cons(cons(head(rks), flag), rem))
    }
}

/// Validates every record and type pattern inside a pattern: shapes, keys, defaults only on binders and never
/// under an `or`, and no pun or defaulted binder naming a variant. Frames are `(pattern . under-or-p)`.
pub fn xa_mpat_validate_loop(stk: Val, stbl: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let p = head(head(stk));
        let inor = tail(head(stk));
        let rem = tail(stk);
        let hn = xa_mpat_hn(p);
        if (hn == "record") {
            let fs = head(xa_mpat_parse_rec(p));
            let _vb = xa_mpat_chk_var_binders(fs, stbl);
            if (al_truthy(&(inor)) && al_truthy(&(xa_mpat_has_dflt_p(fs)))) {
                panic!("{}", "Match error: record pattern defaults are not allowed inside an or pattern");
            } else {
                xa_mpat_validate_loop(xa_mpat_push_kids(reverse(xa_mpat_field_subs(fs, None)), inor, rem), stbl)
            }
        } else if (hn == "or") {
            xa_mpat_validate_loop(xa_mpat_push_kids(reverse(xa_mpat_kids(p)), true, rem), stbl)
        } else {
            xa_mpat_validate_loop(xa_mpat_push_kids(reverse(xa_mpat_kids(p)), inor, rem), stbl)
        }
    }
}

/// Rejects a pun or a defaulted binder whose name is a variant: as a pattern symbol it would test the variant
/// instead of binding the field.
pub fn xa_mpat_chk_var_binders(fs: Val, stbl: Val) -> Val {
    if fs.is_none() {
        true
    } else if al_truthy(&({
        let f = head(fs);
        if al_truthy(&(al_or(nth(4, f), || (nth(1, f) == "dflt")))) {
            (
                symbolp(nth(2, f)) &&
                (
                    (!((nth(2, f)).is_none())) &&
                    pairp(xa_sb_get_val(concat("__data_var:", string_downcase((nth(2, f)).to_string())), stbl))
                )
            )
        } else {
            None
        }
    })) {
        let f = head(fs);
        if al_truthy(&(nth(4, f))) {
            panic!("{}", concat("Match error: record pattern pun (", concat(head(f), concat(") names a variant; write (", concat(head(f), " name)")))));
        } else {
            panic!("{}", concat("Match error: record pattern default for ", concat(head(f), " needs a binder or _ (a variant is not a binder)")));
        }
    } else {
        xa_mpat_chk_var_binders(tail(fs), stbl)
    }
}

/// Explicit-stack scan for a record pattern (`want-rec`) or for any record or type pattern; never parses, so it
/// is safe on malformed input.
pub fn xa_mpat_has_loop(stk: Val, want_rec: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let p = head(stk);
        let rem = tail(stk);
        let hn = xa_mpat_hn(p);
        if (hn == "record") {
            true
        } else if (hn == ":") {
            if al_truthy(&(want_rec)) {
                xa_mpat_has_loop((if pairp(tail(p)) { cons(nth(1, p), rem) } else { rem }), want_rec)
            } else {
                true
            }
        } else if ((hn == "") || (hn == "quote") || (hn == "__xa_vec_lit")) {
            xa_mpat_has_loop(rem, want_rec)
        } else if al_truthy(&(xa_proper_list_p(tail(p)))) {
            xa_mpat_has_loop(xa_rev_prepend(tail(p), rem), want_rec)
        } else {
            xa_mpat_has_loop(rem, want_rec)
        }
    }
}

/// True when a pattern contains a record or type pattern at any depth.
pub fn xa_mpat_rich_p(p: Val) -> Val {
    xa_mpat_has_loop(vec![p], None)
}

/// True when a pattern contains a record pattern at any depth.
pub fn xa_mpat_has_rec_p(p: Val) -> Val {
    xa_mpat_has_loop(vec![p], true)
}

/// Explicit-stack rewrite of a pattern for the existing scanners. Mode "dup" keeps binders (a record becomes a
/// `vec` pattern over its field sub-patterns, a type pattern its inner pattern); mode "mat" replaces every record
/// and type pattern with a refutable literal, so the ADT matrix never counts them as covering.
pub fn xa_mpat_view_eval(p: Val, mode: Val, kstk: Val) -> Val {
    let hn = xa_mpat_hn(p);
    if ((hn == "") || (hn == "quote") || (hn == "__xa_vec_lit") || xa_proper_list_p(p).is_none()) {
        xa_mpat_view_cont(p, mode, kstk)
    } else if ((mode == "mat") && ((hn == "record") || (hn == ":"))) {
        xa_mpat_view_cont(vec![sym("quote"), sym("__xa_rich")], mode, kstk)
    } else if (hn == ":") {
        xa_mpat_view_eval(head(xa_mpat_parse_ty(p)), mode, kstk)
    } else if (hn == "record") {
        xa_mpat_view_list(sym("vec"), xa_mpat_field_subs(head(xa_mpat_parse_rec(p)), None), mode, kstk)
    } else {
        xa_mpat_view_list(head(p), tail(p), mode, kstk)
    }
}

/// Starts the rewrite of the items of a compound pattern headed by `hd`.
pub fn xa_mpat_view_list(hd: Val, items: Val, mode: Val, kstk: Val) -> Val {
    if items.is_none() {
        xa_mpat_view_cont(vec![hd], mode, kstk)
    } else {
        xa_mpat_view_eval(head(items), mode, cons(vec![vec![hd], tail(items)], kstk))
    }
}

/// Continuation of `xa-mpat-view-eval`, rebuilding each compound pattern once its items are rewritten.
pub fn xa_mpat_view_cont(val: Val, mode: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let ndone = cons(val, nth(0, fr));
        let todo = nth(1, fr);
        if pairp(todo) {
            xa_mpat_view_eval(head(todo), mode, cons(vec![ndone, tail(todo)], tail(kstk)))
        } else {
            xa_mpat_view_cont(reverse(ndone), mode, tail(kstk))
        }
    }
}

/// Rewrites the pattern of every split clause `(pat hasg guard body)` into its legacy view.
pub fn xa_mpat_view_scls(scls: Val, mode: Val, acc: Val) -> Val {
    if scls.is_none() {
        reverse(acc)
    } else {
        let cl = head(scls);
        xa_mpat_view_scls(tail(scls), mode, cons(cons(xa_mpat_view_eval(head(cl), mode, None), tail(cl)), acc))
    }
}

/// Binder symbols of a pattern in a stable order (first `or` alternative), read from its binder-preserving view.
pub fn xa_mpat_binders(p: Val, allow_adt: Val, stbl: Val) -> Val {
    let vw = xa_mpat_view_eval(p, "dup", None);
    xa_mac_strs_to_syms(
        reverse(xa_mac_avl_vals_stk(vec![xa_mac_pat_flat_vars_loop(vec![vw], allow_adt, stbl, None)], None)),
        None
    )
}

/// Rebuilds a record field item around a rewritten sub-pattern `s`.
pub fn xa_mpat_field_item(f: Val, s: Val) -> Val {
    let k = string_to_symbol(head(f));
    let mode = nth(1, f);
    if (mode == "req") {
        vec![k, s]
    } else if (mode == "opt") {
        vec![k, sym(":opt"), s]
    } else {
        vec![k, sym(":opt"), s, nth(3, f)]
    }
}

/// Rebuilds record field items from parsed fields and rewritten sub-patterns (same order).
pub fn xa_mpat_field_items(fs: Val, subs: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else {
        xa_mpat_field_items(tail(fs), tail(subs), cons(xa_mpat_field_item(head(fs), head(subs)), acc))
    }
}

/// Splits a compound pattern into `(data . kids)`: data is `("gen" hd)`, `(":" hd T)` or `("rec" hd fields open)`.
pub fn xa_mpat_decompose(p: Val) -> Val {
    let hn = xa_mpat_hn(p);
    if (hn == ":") {
        let pt = xa_mpat_parse_ty(p);
        cons(vec![":", head(p), tail(pt)], vec![head(pt)])
    } else if (hn == "record") {
        let pr = xa_mpat_parse_rec(p);
        cons(vec!["rec", head(p), head(pr), nth(1, pr)], xa_mpat_field_subs(head(pr), None))
    } else {
        cons(vec!["gen", head(p)], tail(p))
    }
}

/// Inverse of `xa-mpat-decompose` over rewritten kids.
pub fn xa_mpat_recompose(data: Val, kids: Val) -> Val {
    let kind = head(data);
    if (kind == ":") {
        vec![nth(1, data), head(kids), nth(2, data)]
    } else if (kind == "rec") {
        let items = xa_mpat_field_items(nth(2, data), kids, None);
        cons(
            nth(1, data),
            (if al_truthy(&(nth(3, data))) { xa_append_fast(items, vec![sym("&open")]) } else { items })
        )
    } else {
        cons(nth(1, data), kids)
    }
}

/// Prepends every alternative of one child to one partial reversed kid list.
pub fn xa_mpat_cross_one(part: Val, alts: Val, acc: Val) -> Val {
    if alts.is_none() {
        acc
    } else {
        xa_mpat_cross_one(part, tail(alts), cons(cons(head(alts), part), acc))
    }
}

/// Cartesian step: extends every partial kid list with every alternative of the next child (capped at 128).
pub fn xa_mpat_cross(parts: Val, alts: Val, acc: Val) -> Val {
    if (xa_list_len(acc) > 128) {
        panic!("{}", "Match error: or-pattern expansion exceeds 128 branches");
    } else if parts.is_none() {
        reverse(acc)
    } else {
        xa_mpat_cross(tail(parts), alts, xa_mpat_cross_one(head(parts), alts, acc))
    }
}

/// Recomposes every partial kid list into a full pattern.
pub fn xa_mpat_recompose_all(data: Val, parts: Val, acc: Val) -> Val {
    if parts.is_none() {
        reverse(acc)
    } else {
        xa_mpat_recompose_all(data, tail(parts), cons(xa_mpat_recompose(data, reverse(head(parts))), acc))
    }
}

/// Explicit-stack expansion of a pattern into its `or`-free alternatives, descending only into sub-pattern
/// positions (never types, keys or defaults).
pub fn xa_mpat_alts_eval(p: Val, kstk: Val) -> Val {
    let hn = xa_mpat_hn(p);
    if ((hn == "") || (hn == "quote") || (hn == "__xa_vec_lit") || xa_proper_list_p(p).is_none()) {
        xa_mpat_alts_cont(vec![p], kstk)
    } else if (hn == "or") {
        if tail(p).is_none() {
            xa_mpat_alts_cont(None, kstk)
        } else {
            xa_mpat_alts_eval(nth(1, p), cons(vec!["or", None, tail(tail(p))], kstk))
        }
    } else {
        let dk = xa_mpat_decompose(p);
        if tail(dk).is_none() {
            xa_mpat_alts_cont(vec![p], kstk)
        } else {
            xa_mpat_alts_eval(head(tail(dk)), cons(vec!["cmp", head(dk), vec![None], tail(tail(dk))], kstk))
        }
    }
}

/// Continuation of `xa-mpat-alts-eval` combining child alternatives.
pub fn xa_mpat_alts_cont(val: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        if (head(fr) == "or") {
            let acc = xa_append_fast(nth(1, fr), val);
            let todo = nth(2, fr);
            if (xa_list_len(acc) > 128) {
                panic!("{}", "Match error: or-pattern expansion exceeds 128 branches");
            } else if todo.is_none() {
                xa_mpat_alts_cont(acc, rem)
            } else {
                xa_mpat_alts_eval(head(todo), cons(vec!["or", acc, tail(todo)], rem))
            }
        } else {
            let parts = xa_mpat_cross(nth(2, fr), val, None);
            let todo = nth(3, fr);
            if todo.is_none() {
                xa_mpat_alts_cont(xa_mpat_recompose_all(nth(1, fr), parts, None), rem)
            } else {
                xa_mpat_alts_eval(head(todo), cons(vec!["cmp", nth(1, fr), parts, tail(todo)], rem))
            }
        }
    }
}

/// Raises the no-runtime-test diagnostic for a raw type (a type parameter, an unknown name, `values`, ...).
pub fn xa_mpat_untestable(rt: Val) -> Val {
    panic!("{}", concat("Match error: type pattern cannot test ", format_sexp(rt)));
}

/// Shadow-proof 61-bit fixnum test, the `i64` spelling of `xa-inline-type-guard-base`.
pub fn xa_mpat_fix_test(v: Val) -> Val {
    vec![
        sym("and"),
        vec![sym("__xa_b_numberp"), v],
        vec![sym("__xa_b_not"), vec![sym("__xa_b_f64p"), v]],
        vec![sym("__xa_b_>="), v, -1152921504606846976],
        vec![sym("__xa_b_<="), v, 1152921504606846975]
    ]
}

/// Test for a builtin type name (bare containers test their kind only); nil when `nm` is not a builtin. `bool` is
/// strict everywhere: exactly `t` or `nil`.
pub fn xa_mpat_tt_prim(nm: Val, v: Val) -> Val {
    if (nm == "any") {
        true
    } else if al_truthy(&(xa_str_in(nm, "i64", "fixnum"))) {
        xa_mpat_fix_test(v)
    } else if al_truthy(&(xa_str_in(nm, "int", "integer"))) {
        vec![
            sym("and"),
            vec![sym("__xa_b_numberp"), v],
            vec![sym("__xa_b_not"), vec![sym("__xa_b_f64p"), v]]
        ]
    } else if al_truthy(&(xa_str_in(nm, "num", "number"))) {
        vec![sym("or"), vec![sym("__xa_b_numberp"), v], vec![sym("__xa_b_f64p"), v]]
    } else if al_truthy(&(xa_str_in(nm, "f64", "float"))) {
        vec![sym("__xa_b_f64p"), v]
    } else if al_truthy(&(xa_str_in(nm, "str", "string"))) {
        vec![sym("__xa_b_stringp"), v]
    } else if al_truthy(&(xa_str_in(nm, "sym", "symbol"))) {
        vec![sym("__xa_b_symbolp"), v]
    } else if al_truthy(&(xa_str_in(nm, "bool", "boolean"))) {
        vec![sym("or"), vec![sym("__xa_b_eq"), v, vec![sym("quote"), true]], vec![sym("__xa_b_null"), v]]
    } else if (nm == "nil") {
        vec![sym("__xa_b_null"), v]
    } else if (nm == "list") {
        vec![sym("or"), vec![sym("__xa_b_null"), v], vec![sym("__xa_b_pairp"), v]]
    } else if (nm == "pair") {
        vec![sym("__xa_b_pairp"), v]
    } else if al_truthy(&(xa_str_in(nm, "vec", "vector", "tuple"))) {
        vec![sym("__xa_b_vecp"), v]
    } else if (nm == "map") {
        vec![sym("__xa_b_mapp"), v]
    } else if al_truthy(&(xa_str_in(nm, "fn", "function"))) {
        vec![sym("__xa_b_functionp"), v]
    } else if al_truthy(&(xa_str_in(
        nm,
        "slice",
        "strbuf",
        "ext-bytes",
        "mut-bytes",
        "pid",
        "future",
        "pvec",
        "i64-vec",
        "f64-vec",
        "f32-vec",
        "i32-vec",
        "u8-vec"
    ))) {
        xa_inline_type_guard_base(v, nm, None)
    } else {
        None
    }
}

/// A list of `n` wildcard patterns.
pub fn xa_mpat_wilds(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_mpat_wilds((n - 1), cons(sym("_"), acc))
    }
}

/// Disjunction of the header tests of every variant of a data type record `drec` over symbol `v`.
pub fn xa_mpat_tt_variants(vmeta: Val, v: Val, stbl: Val, gid: Val, acc: Val) -> Val {
    if vmeta.is_none() {
        cons(xa_mac_mk_or(reverse(acc)), gid)
    } else {
        let ent = head(vmeta);
        let vs = string_to_symbol(head(ent));
        let nf = xa_list_len(nth(2, ent));
        let tr = xa_mac_pt_eval(
            (if (nf == 0) { vs } else { cons(vs, xa_mpat_wilds(nf, None)) }),
            v,
            true,
            None,
            stbl,
            gid
        );
        xa_mpat_tt_variants(tail(vmeta), v, stbl, tail(tr), cons(head(tr), acc))
    }
}

/// Header test of a nominal named `nm` (data type: any variant; struct: its header, including raw unboxed
/// structs), or nil when `nm` names neither.
pub fn xa_mpat_tt_nominal(nm: Val, v: Val, stbl: Val, gid: Val) -> Val {
    let drec = xa_sb_get_val(concat("__data_type:", nm), stbl);
    let shit = xa_avl_get(nm, stbl);
    if pairp(drec) {
        xa_mpat_tt_variants(nth(2, drec), v, stbl, gid, None)
    } else if ((!shit.is_none()) &&
        pairp(tail(shit)) &&
        symbolp(head(tail(shit))) &&
        numberp(tail(tail(shit)))) {
        xa_mac_pt_eval(
            cons(string_to_symbol(nm), xa_mpat_wilds(tail(tail(shit)), None)),
            v,
            None,
            None,
            stbl,
            gid
        )
    } else {
        None
    }
}

/// Test of a type name: a declared nominal shadows only `num` / `number`; otherwise builtins first.
pub fn xa_mpat_tt_name(rt: Val, v: Val, stbl: Val, gid: Val) -> Val {
    let nm = string_downcase(rt.to_string());
    let nom = if (xa_builtin_type_name_p(nm).is_none() || al_truthy(&(xa_num_prim_name_p(nm)))) {
        xa_mpat_tt_nominal(nm, v, stbl, gid)
    } else {
        None
    };
    if (!nom.is_none()) {
        nom
    } else {
        let pt = xa_mpat_tt_prim(nm, v);
        if pt.is_none() {
            xa_mpat_untestable(rt)
        } else {
            cons(pt, gid)
        }
    }
}

/// True for an inline refinement spec `(Base binder pred ...)` over a builtin base.
pub fn xa_mpat_refine_form_p(rt: Val) -> Val {
    if al_truthy(&(xa_proper_list_p(rt))) {
        if (xa_list_len(rt) >= 3) {
            if symbolp(head(rt)) {
                if symbolp(nth(1, rt)) {
                    if (!((nth(1, rt)).is_none())) {
                        if pairp(nth(2, rt)) {
                            {
                                let s = string_downcase(head(rt).to_string());
                                if xa_ref_param_head_p(s).is_none() {
                                    al_or(xa_builtin_type_name_p(s), || xa_num_prim_name_p(s))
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
    } else {
        None
    }
}

/// Starts the record type test over symbol `v`: `(and (mapp v) (let* (probes) (and field-tests... count)))`.
pub fn xa_mpat_tt_rec_start(rt: Val, v: Val, stbl: Val, gid: Val, kstk: Val) -> Val {
    let pr = xa_rec_parse(rt);
    let fr = vec!["rec", v, nth(0, pr), None, None, 0, None, (!(al_truthy(&(nth(1, pr))))), None];
    xa_mpat_tt_rec_next(fr, stbl, gid, kstk)
}

/// Emits the probes of the next record field and evaluates its type test, or finishes the record test.
pub fn xa_mpat_tt_rec_next(fr: Val, stbl: Val, gid: Val, kstk: Val) -> Val {
    let v = nth(1, fr);
    let fields = nth(2, fr);
    if fields.is_none() {
        xa_mpat_tt_cont(xa_mpat_tt_rec_done(fr), stbl, gid, kstk)
    } else {
        let f = head(fields);
        let qk = vec![sym("quote"), string_to_symbol(head(f))];
        let g1 = xa_mac_gensym(gid);
        let g2 = xa_mac_gensym(tail(g1));
        let r = head(g1);
        let h = head(g2);
        let bnds = cons(
            vec![h, vec![sym("if"), r, true, xa_mpat_many(vec![sym("__xa_b_map-has"), v, qk])]],
            cons(vec![r, xa_mpat_many(vec![sym("__xa_b_map-get"), v, qk])], nth(4, fr))
        );
        let nfr = vec![
            "rec",
            v,
            tail(fields),
            nth(3, fr),
            bnds,
            nth(5, fr),
            nth(6, fr),
            nth(7, fr),
            vec![r, h, nth(1, f)]
        ];
        xa_mpat_tt_eval(nth(2, f), r, stbl, tail(g2), cons(nfr, kstk))
    }
}

/// Closes a record test frame into its final expression.
pub fn xa_mpat_tt_rec_done(fr: Val) -> Val {
    let v = nth(1, fr);
    let conj = nth(3, fr);
    let cnt = xa_mpat_count_expr(nth(5, fr), nth(6, fr));
    let conj2 = if al_truthy(&(nth(7, fr))) {
        cons(vec![sym("__xa_b_fx="), xa_mpat_many(vec![sym("__xa_b_map-len"), v]), cnt], conj)
    } else {
        conj
    };
    let body = xa_mac_mk_and(reverse(conj2));
    if ((nth(4, fr)).is_none() && al_eq(body, true)) {
        vec![sym("__xa_b_mapp"), v]
    } else {
        vec![sym("and"), vec![sym("__xa_b_mapp"), v], vec![sym("let*"), reverse(nth(4, fr)), body]]
    }
}

/// Expected `map-len` of a closed record: `nreq` plus one for each presence flag in `hs` that holds.
pub fn xa_mpat_count_expr(nreq: Val, hs: Val) -> Val {
    if hs.is_none() {
        nreq
    } else {
        xa_mpat_count_expr(vec![sym("__xa_b_fx+"), nreq, vec![sym("if"), head(hs), 1, 0]], tail(hs))
    }
}

/// Explicit-stack builder of the runtime test of raw type `rt` over symbol `v`; returns `(expr . gid)`.
pub fn xa_mpat_tt_eval(rt: Val, v: Val, stbl: Val, gid: Val, kstk: Val) -> Val {
    if rt.is_none() {
        xa_mpat_tt_cont(vec![sym("__xa_b_null"), v], stbl, gid, kstk)
    } else if (symbolp(rt) && al_truthy(&(xa_trdyn_name_p(string_downcase(rt.to_string()))))) {
        xa_trdyn_pat_untestable(string_downcase(rt.to_string()))
    } else if (pairp(rt) &&
        symbolp(head(rt)) &&
        al_truthy(&(xa_trdyn_name_p(string_downcase(head(rt).to_string()))))) {
        xa_trdyn_pat_untestable(string_downcase(head(rt).to_string()))
    } else if (!((xa_nt_step_name(rt, stbl)).is_none())) {
        xa_mpat_tt_cont(xa_nt_rep_test(v, head(xa_nt_rep(xa_nt_step_name(rt, stbl), stbl)), stbl), stbl, gid, kstk)
    } else if symbolp(rt) {
        let r = xa_mpat_tt_name(rt, v, stbl, gid);
        xa_mpat_tt_cont(head(r), stbl, tail(r), kstk)
    } else if (pairp(rt) && symbolp(head(rt)) && (!head(rt).is_none())) {
        let hs = string_downcase(head(rt).to_string());
        if (hs == "quote") {
            xa_mpat_tt_cont(xa_sym_guard_ast(v, xa_sym_type_quote_name(rt)), stbl, gid, kstk)
        } else if (hs == "or") {
            if tail(rt).is_none() {
                xa_mpat_tt_cont(None, stbl, gid, kstk)
            } else {
                xa_mpat_tt_eval(nth(1, rt), v, stbl, gid, cons(vec!["or", None, tail(tail(rt)), v], kstk))
            }
        } else if (hs == "?") {
            if pairp(tail(rt)) {
                xa_mpat_tt_eval(nth(1, rt), v, stbl, gid, cons(vec!["opt", v], kstk))
            } else {
                xa_mpat_untestable(rt)
            }
        } else if al_truthy(&(xa_rec_type_p(rt))) {
            xa_mpat_tt_rec_start(rt, v, stbl, gid, kstk)
        } else if (hs == "__xa_refined") {
            xa_mpat_tt_eval(nth(1, rt), v, stbl, gid, kstk)
        } else if ((hs == "struct") && pairp(tail(rt)) && symbolp(nth(1, rt)) && tail(tail(rt)).is_none()) {
            xa_mpat_tt_eval(nth(1, rt), v, stbl, gid, kstk)
        } else if (!xa_vecn_parse(rt).is_none()) {
            let vk = nth(0, xa_vecn_parse(rt));
            xa_mpat_tt_cont((if (vk == "vec") { vec![sym("__xa_b_vecp"), v] } else { xa_mpat_tt_prim(vk, v) }), stbl, gid, kstk)
        } else if al_truthy(&(xa_type_is_unique_p(rt))) {
            xa_mpat_tt_eval(string_to_symbol(xa_type_unique_base(rt)), v, stbl, gid, kstk)
        } else if al_truthy(&(xa_mpat_refine_form_p(rt))) {
            xa_mpat_tt_eval(head(rt), v, stbl, gid, kstk)
        } else if al_truthy(&(xa_str_in(
            hs,
            "vec",
            "vector",
            "list",
            "map",
            "pvec",
            "pair",
            "tuple",
            "pid",
            "future",
            "fn",
            "function"
        ))) {
            xa_mpat_tt_cont(xa_mpat_tt_prim(hs, v), stbl, gid, kstk)
        } else {
            let nom = xa_mpat_tt_nominal(hs, v, stbl, gid);
            if nom.is_none() {
                xa_mpat_untestable(rt)
            } else {
                xa_mpat_tt_cont(head(nom), stbl, tail(nom), kstk)
            }
        }
    } else {
        xa_mpat_untestable(rt)
    }
}

/// Continuation of `xa-mpat-tt-eval`: `or` disjunctions, `?` wrappers and record field conjuncts.
pub fn xa_mpat_tt_cont(val: Val, stbl: Val, gid: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        cons(val, gid)
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == "or") {
            let done = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_mpat_tt_cont(xa_mac_mk_or(reverse(done)), stbl, gid, rem)
            } else {
                xa_mpat_tt_eval(head(todo), nth(3, fr), stbl, gid, cons(vec!["or", done, tail(todo), nth(3, fr)], rem))
            }
        } else if (kind == "opt") {
            xa_mpat_tt_cont(if al_eq(val, true) {
                true
            } else {
                vec![sym("or"), vec![sym("__xa_b_null"), nth(1, fr)], val]
            }, stbl, gid, rem)
        } else {
            let cur = nth(8, fr);
            let h = nth(1, cur);
            let req = nth(2, cur);
            let conj = (if al_truthy(&(req)) { cons((if al_eq(val, true) { h } else { vec![sym("and"), h, val] }), nth(3, fr)) } else { (if al_eq(val, true) { nth(3, fr) } else { cons(vec![sym("if"), h, val, true], nth(3, fr)) }) });
            let nreq = (if al_truthy(&(req)) { (nth(5, fr) + 1) } else { nth(5, fr) });
            let hs = (if al_truthy(&(req)) { nth(6, fr) } else { cons(h, nth(6, fr)) });
            let nfr = vec!["rec", nth(1, fr), nth(2, fr), conj, nth(4, fr), nreq, hs, nth(7, fr), None];
            xa_mpat_tt_rec_next(nfr, stbl, gid, rem)
        }
    }
}

/// Runtime test of raw type `rt` over symbol `v`; returns `(expr . gid)`.
pub fn xa_mpat_type_test(rt: Val, v: Val, stbl: Val, gid: Val) -> Val {
    xa_mpat_tt_eval(rt, v, stbl, gid, None)
}

/// True for the wildcard symbol `_`.
pub fn xa_mpat_wild_p(p: Val) -> Val {
    (symbolp(p) && ((!p.is_none()) && (p.to_string() == "_")))
}

/// Field descriptor marker: the static type of field `kstr` of the map described by `msdx` in `mode`, narrowed by `rsum`.
pub fn xa_mpat_fsdx(msdx: Val, kstr: Val, mode: Val, pri: Val, rsum: Val) -> Val {
    xa_mpat_mark(None, vec![sym("__xa_mfld"), msdx, string_to_symbol(kstr), mode, pri, rsum])
}

/// Pushes `(0 kid v sdx nil)` items for slot reads of kids (skipping wildcards), binding each read to a temporary;
/// `rd` builds the runtime read of slot `i` and `sd` its descriptor. Returns `(stk steps gid)`.
pub fn xa_mpat_pc_slots(kids: Val, i: Val, v: Val, sdx: Val, rds: Val, sds: Val, stk: Val, steps: Val, gid: Val) -> Val {
    if kids.is_none() {
        vec![stk, steps, gid]
    } else {
        let k = head(kids);
        if al_truthy(&(xa_mpat_wild_p(k))) {
            xa_mpat_pc_slots(tail(kids), (i + 1), v, sdx, tail(rds), tail(sds), stk, steps, gid)
        } else {
            let gp = xa_mac_gensym(gid);
            let tmp = head(gp);
            xa_mpat_pc_slots(tail(kids), (i + 1), v, sdx, tail(rds), tail(sds), cons(vec![0, k, tmp, head(sds), None], stk), cons(vec![sym("b"), tmp, xa_mpat_many(head(rds))], steps), tail(gp))
        }
    }
}

/// Slot reads `(vec-ref v i)` for i from `i0` over `n` kids, plus their descriptors over `sdx`.
pub fn xa_mpat_vref_reads(n: Val, i: Val, v: Val, acc: Val) -> Val {
    if (n <= 0) {
        reverse(acc)
    } else {
        xa_mpat_vref_reads((n - 1), (i + 1), v, cons(vec![sym("__xa_b_vec-ref"), v, i], acc))
    }
}

/// Descriptors of variant field reads: `(let ((vs <sdx narrowed to D>)) <typed field read>)` per field.
pub fn xa_mpat_var_sds(n: Val, i: Val, vs: Val, nsdx: Val, vname: Val, stbl: Val, acc: Val) -> Val {
    if (n <= 0) {
        reverse(acc)
    } else {
        xa_mpat_var_sds((n - 1), (i + 1), vs, nsdx, vname, stbl, cons(vec![sym("let"), vec![vec![vs, nsdx]], xa_mac_adt_fld_proj(vs, i, vname, stbl)], acc))
    }
}

/// Reverses kid items so the first kid is processed first.
pub fn xa_mpat_rev_items(stk0: Val, stk: Val) -> Val {
    if stk0.is_none() {
        stk
    } else {
        xa_mpat_rev_items(tail(stk0), cons(head(stk0), stk))
    }
}

/// Compiles a struct or variant pattern: header test, then one temporary per non-wildcard field. The fields read a
/// value narrowed by a marker naming the variant (or the struct) and the priors `apri` of a top-level position, so the
/// checker decides its admissibility as it does a typed match's variant or struct arm (a vector forging the header, a
/// newtype over the nominal); a struct's fields then read that narrowed value.
pub fn xa_mpat_pc_nominal(p: Val, v: Val, sdx: Val, apri: Val, rem: Val, steps: Val, gid: Val, ctx: Val) -> Val {
    let stbl = nth(3, ctx);
    let hn = xa_mpat_hn(p);
    let args = tail(p);
    let shit = xa_avl_get(hn, stbl);
    let vrec = (if shit.is_none() { xa_sb_get_val(concat("__data_var:", hn), stbl) } else { None });
    let nf = (if (!shit.is_none()) { tail(tail(shit)) } else { (if pairp(vrec) { xa_list_len(nth(3, vrec)) } else { -1 }) });
    if ((nf < 0) || (!(nf == xa_list_len(args)))) {
        let _e = xa_mac_pt_eval(p, v, true, None, stbl, gid);
        vec![rem, steps, gid]
    } else {
        let hr = xa_mac_pt_eval(cons(head(p), xa_mpat_wilds(nf, None)), v, true, None, stbl, gid);
        let steps1 = (if al_eq(head(hr), true) { steps } else { cons(vec![true, head(hr)], steps) });
        let gp = xa_mac_gensym(tail(hr));
        let rds = xa_mpat_vref_reads(nf, 1, v, None);
        let sds = if shit.is_none() {
            xa_mpat_var_sds(nf, 1, head(gp), xa_mpat_mark(sdx, vec![
                sym("__xa_mty"),
                string_to_symbol(nth(0, vrec)),
                None,
                sym("variant"),
                string_to_symbol(hn),
                apri
            ]), hn, stbl, None)
        } else {
            xa_mpat_vref_reads(nf, 1, xa_mpat_mark(sdx, vec![sym("__xa_mty"), string_to_symbol(hn), None, sym("struct"), string_to_symbol(hn), apri]), None)
        };
        let r = xa_mpat_pc_slots(args, 1, v, sdx, rds, sds, None, steps1, tail(gp));
        vec![xa_mpat_rev_items(nth(0, r), rem), nth(1, r), nth(2, r)]
    }
}

/// True when `nm` (lowercased) names a declared struct or ADT nominal in `stbl`.
pub fn xa_mpat_nom_in_stbl_p(nm: Val, stbl: Val) -> Val {
    let shit = xa_avl_get(nm, stbl);
    (
        pairp(xa_sb_get_val(concat("__data_type:", nm), stbl)) ||
        (
            (!shit.is_none()) &&
            (pairp(tail(shit)) && (symbolp(head(tail(shit))) && numberp(tail(tail(shit)))))
        )
    )
}

/// Explicit-stack check: true when every raw type on `stk` has a runtime guard that provably rejects `nil`
/// (excludes `any`, `nil`, `bool`, `sym`, `list`, `?`, enclosing function type parameters and unknown names).
pub fn xa_mpat_rawt_nonnil_loop(stk: Val, stbl: Val, tps: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let rt = head(stk);
        let rem = tail(stk);
        if rt.is_none() {
            None
        } else if symbolp(rt) {
            let nm = string_downcase(rt.to_string());
            if ((tps.is_none() || (xa_sb_has_p(nm, tps)).is_none()) &&
                (al_truthy(&(xa_str_in(
                        nm,
                        "i64",
                        "fixnum",
                        "int",
                        "integer",
                        "num",
                        "number",
                        "f64",
                        "float",
                        "str",
                        "string",
                        "pair",
                        "vec",
                        "vector",
                        "tuple",
                        "pvec",
                        "map",
                        "fn",
                        "function",
                        "slice",
                        "strbuf",
                        "ext-bytes",
                        "mut-bytes",
                        "pid",
                        "future",
                        "i64-vec",
                        "f64-vec",
                        "f32-vec",
                        "i32-vec",
                        "u8-vec"
                    ))) ||
                    al_truthy(&(xa_mpat_nom_in_stbl_p(nm, stbl))))) {
                xa_mpat_rawt_nonnil_loop(rem, stbl, tps)
            } else {
                None
            }
        } else if (pairp(rt) && al_truthy(&(xa_proper_list_p(rt))) && symbolp(head(rt)) && (!head(rt).is_none())) {
            let hs = string_downcase(head(rt).to_string());
            if ((!tps.is_none()) && (!((xa_sb_has_p(hs, tps)).is_none()))) {
                None
            } else if al_truthy(&(xa_rec_type_p(rt))) {
                xa_mpat_rawt_nonnil_loop(rem, stbl, tps)
            } else if (hs == "__xa_refined") {
                if pairp(tail(rt)) {
                    xa_mpat_rawt_nonnil_loop(cons(nth(1, rt), rem), stbl, tps)
                } else {
                    None
                }
            } else if (hs == "struct") {
                if (pairp(tail(rt)) && symbolp(nth(1, rt))) {
                    xa_mpat_rawt_nonnil_loop(cons(nth(1, rt), rem), stbl, tps)
                } else {
                    None
                }
            } else if (hs == "or") {
                if pairp(tail(rt)) {
                    xa_mpat_rawt_nonnil_loop(xa_append_fast(tail(rt), rem), stbl, tps)
                } else {
                    None
                }
            } else if al_truthy(&(xa_str_in(
                hs,
                "vec",
                "vector",
                "map",
                "pvec",
                "pair",
                "tuple",
                "pid",
                "future",
                "fn",
                "function",
                "i64-vec",
                "f64-vec",
                "f32-vec",
                "i32-vec",
                "u8-vec",
                "!vec",
                "!map",
                "!i64-vec",
                "!f64-vec",
                "!f32-vec",
                "!i32-vec",
                "!u8-vec",
                "&vec",
                "&map",
                "&i64-vec",
                "&f64-vec",
                "&f32-vec",
                "&i32-vec",
                "&u8-vec"
            ))) {
                xa_mpat_rawt_nonnil_loop(rem, stbl, tps)
            } else if al_truthy(&(xa_mpat_refine_form_p(rt))) {
                xa_mpat_rawt_nonnil_loop(cons(head(rt), rem), stbl, tps)
            } else if al_truthy(&(xa_mpat_nom_in_stbl_p(hs, stbl))) {
                xa_mpat_rawt_nonnil_loop(rem, stbl, tps)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True when every runtime value passing raw type `rt`'s guard is provably non-`nil`.
pub fn xa_mpat_rawt_nonnil_p(rt: Val, stbl: Val) -> Val {
    xa_mpat_rawt_nonnil_loop(vec![rt], stbl, xa_sb_get_val("__fn_tparams", stbl))
}

/// True when `or`-free pattern `p` can never match runtime value `nil`, allowing a `"req"` record field to skip its
/// `map-has` presence test without changing absent vs present-`nil` behavior.
pub fn xa_mpat_rejects_nil_p(p: Val, allow_adt: Val, stbl: Val) -> Val {
    if p.is_none() {
        None
    } else if (al_eq(p, true) || stringp(p) || numberp(p) || f64p(p)) {
        true
    } else if symbolp(p) {
        let s = string_downcase(p.to_string());
        if (s == "t") {
            true
        } else {
            if al_truthy(&(allow_adt)) {
                (
                    (!(al_truthy(&(xa_str_in(s, "nil", "_"))))) &&
                    pairp(xa_sb_get_val(concat("__data_var:", s), stbl))
                )
            } else {
                None
            }
        }
    } else if pairp(p) {
        let hn = xa_mpat_hn(p);
        if (hn == "quote") {
            (pairp(tail(p)) && (!((nth(1, p)).is_none())))
        } else if ((hn == "__xa_vec_lit") || al_truthy(&(xa_str_in(hn, "cons", "vec", "record")))) {
            true
        } else if (hn == "list") {
            pairp(tail(p))
        } else if (hn == ":") {
            if (al_truthy(&(xa_proper_list_p(p))) && (xa_list_len(p) == 3)) {
                if al_truthy(&(xa_mpat_rawt_nonnil_p(nth(2, p), stbl))) {
                    true
                } else {
                    xa_mpat_rejects_nil_p(nth(1, p), allow_adt, stbl)
                }
            } else {
                None
            }
        } else {
            xa_mpat_nom_in_stbl_p(hn, stbl)
        }
    } else {
        None
    }
}

/// Safe non-throwing parser of a `(record ...)` parameter raw type into `((kstr req rawT) ...)` for static field
/// non-nil and presence proofs, returning `nil` on any non-record or malformed shape.
pub fn xa_mpat_srt_fields_loop(items: Val, acc: Val) -> Val {
    if items.is_none() {
        reverse(acc)
    } else if (!pairp(items)) {
        None
    } else if al_truthy(&(xa_rec_sym_is_p(head(items), "&open"))) {
        if (tail(items).is_none() || (tail(tail(items)).is_none() && symbolp(nth(1, items)))) {
            reverse(acc)
        } else {
            None
        }
    } else {
        let it = head(items);
        if (pairp(it) && al_truthy(&(xa_proper_list_p(it)))) {
            let kstr = xa_rec_kw_name(head(it));
            let n = xa_list_len(it);
            if kstr.is_none() {
                None
            } else if (n == 2) {
                xa_mpat_srt_fields_loop(tail(items), cons(vec![kstr, true, nth(1, it)], acc))
            } else if ((n == 3) && al_truthy(&(xa_rec_sym_is_p(nth(1, it), ":opt")))) {
                xa_mpat_srt_fields_loop(tail(items), cons(vec![kstr, None, nth(2, it)], acc))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Parses `srt` when it is a `(record ...)` / `(!record ...)` / `(&record ...)` type into `(ok . fields)`, else nil.
pub fn xa_mpat_srt_rec(srt: Val) -> Val {
    if (al_truthy(&(xa_rec_type_p(srt))) && al_truthy(&(xa_proper_list_p(srt)))) {
        let fs = xa_mpat_srt_fields_loop(tail(srt), None);
        if ((!fs.is_none()) ||
            tail(srt).is_none() ||
            al_truthy(&(xa_rec_sym_is_p(head(tail(srt)), "&open")))) {
            cons(true, fs)
        } else {
            None
        }
    } else {
        None
    }
}

/// Decides presence-check kind for one record field: `'always` (statically present), `'skip` (sub-pattern rejects nil),
/// `'rk` (`rk` itself is non-nil iff present), `'none` (unneeded), or `'has` (needs `map-has` when `rk` is nil).
pub fn xa_mpat_field_hkind(f: Val, closed: Val, top: Val, ctx: Val) -> Val {
    let kstr = head(f);
    let mode = nth(1, f);
    let rinfo = (if al_truthy(&(top)) { nth(4, ctx) } else { None });
    let rf = if (pairp(rinfo) && (!tail(rinfo).is_none())) {
        xa_rec_field_of(tail(rinfo), kstr)
    } else {
        None
    };
    let fnn = (if (!rf.is_none()) { xa_mpat_rawt_nonnil_p(nth(2, rf), nth(3, ctx)) } else { None });
    let freq = (if al_truthy(&(fnn)) { nth(1, rf) } else { None });
    if (mode == "req") {
        if al_truthy(&(freq)) {
            sym("always")
        } else if al_truthy(&(xa_mpat_rejects_nil_p(nth(2, f), nth(2, ctx), nth(3, ctx)))) {
            sym("skip")
        } else if al_truthy(&(fnn)) {
            sym("rk")
        } else {
            sym("has")
        }
    } else if (mode == "opt") {
        if (!al_truthy(&(closed))) {
            sym("none")
        } else if al_truthy(&(freq)) {
            sym("always")
        } else if al_truthy(&(fnn)) {
            sym("rk")
        } else {
            sym("has")
        }
    } else {
        if al_truthy(&(fnn)) {
            sym("rk")
        } else {
            sym("has")
        }
    }
}

/// Allocates presence-flag work for a record pattern's fields; returns `(items hks nreq gid)` with items in order.
pub fn xa_mpat_pc_fields(fs: Val, m: Val, msdx: Val, top: Val, closed: Val, rsum: Val, ctx: Val, items: Val, hks: Val, nreq: Val, gid: Val) -> Val {
    if fs.is_none() {
        vec![reverse(items), hks, nreq, gid]
    } else {
        let f = head(fs);
        let kstr = head(f);
        let mode = nth(1, f);
        let fcache = (if al_truthy(&(top)) { nth(5, ctx) } else { None });
        let cached = (if fcache.is_none() { None } else { xa_sb_get_val(kstr, fcache) });
        let g1 = (if cached.is_none() { xa_mac_gensym(gid) } else { cons(cached, gid) });
        let rk = head(g1);
        let hkd = xa_mpat_field_hkind(f, closed, top, ctx);
        let g2 = (if al_eq(hkd, sym("has")) { xa_mac_gensym(tail(g1)) } else { cons(None, tail(g1)) });
        let h = head(g2);
        let defer_p = ((!al_truthy(&(closed))) && ((mode == "dflt") && cached.is_none()));
        let hks1 = if (al_truthy(&(closed)) && (!(mode == "req"))) {
            (if al_eq(hkd, sym("has")) { cons(h, hks) } else { (if al_eq(hkd, sym("rk")) { cons(rk, hks) } else { hks }) })
        } else {
            hks
        };
        let nreq1 = if ((mode == "req") || (al_truthy(&(closed)) && al_eq(hkd, sym("always")))) {
            (nreq + 1)
        } else {
            nreq
        };
        xa_mpat_pc_fields(tail(fs), m, msdx, top, closed, rsum, ctx, cons(vec![1, f, m, msdx, rk, h, top, cached, hkd, defer_p, rsum], items), hks1, nreq1, tail(g2))
    }
}

/// Compiles a record pattern over temporary `v`: optional `mapp` (elided when statically or previously proven), then
/// per-field probe items and the closed count test.
pub fn xa_mpat_pc_record(p: Val, v: Val, sdx: Val, top: Val, rem: Val, steps: Val, gid: Val, ctx: Val) -> Val {
    let pr = xa_mpat_parse_rec(p);
    let closed = (!(al_truthy(&(nth(1, pr)))));
    let rsum = xa_mpat_summary(p, nth(2, ctx), nth(3, ctx));
    let sm = (if al_truthy(&(top)) { nth(6, ctx) } else { None });
    let steps1 = (if al_eq(sm, true) { steps } else { (if (symbolp(sm) && (!sm.is_none())) { cons(vec![true, sm], steps) } else { cons(vec![true, vec![sym("__xa_b_mapp"), v]], steps) }) });
    let fr = xa_mpat_pc_fields(nth(0, pr), v, sdx, top, closed, rsum, ctx, None, None, 0, gid);
    let tail_2 = if al_truthy(&(closed)) {
        cons(vec![2, v, nth(2, fr), reverse(nth(1, fr))], rem)
    } else {
        rem
    };
    vec![xa_mpat_rev_items(reverse(nth(0, fr)), tail_2), steps1, nth(3, fr)]
}

/// Compiles one record field probe: reuses cached reads, skips redundant `map-has` when sound, and defers `&open`
/// defaulted field probes to Phase 2 so failing arms never touch them.
pub fn xa_mpat_pc_field(it: Val, rem: Val, steps: Val, dflts: Val, gid: Val, ctx: Val) -> Val {
    let f = nth(1, it);
    let m = nth(2, it);
    let msdx = nth(3, it);
    let rk = nth(4, it);
    let hk = nth(5, it);
    let pri = (if al_truthy(&(nth(6, it))) { nth(1, ctx) } else { None });
    let cached = nth(7, it);
    let hkd = nth(8, it);
    let defer_p = nth(9, it);
    let rsum = nth(10, it);
    let kstr = head(f);
    let mode = nth(1, f);
    let qk = vec![sym("quote"), string_to_symbol(kstr)];
    if al_truthy(&(defer_p)) {
        vec![
            rem,
            steps,
            cons(
                vec![
                    nth(2, f),
                    rk,
                    hk,
                    nth(3, f),
                    xa_mpat_fsdx(msdx, kstr, sym("dflt"), pri, rsum),
                    msdx,
                    kstr,
                    pri,
                    m,
                    qk,
                    hkd,
                    rsum
                ],
                dflts
            ),
            gid
        ]
    } else {
        let s1 = if (!cached.is_none()) {
            steps
        } else {
            cons(vec![sym("b"), rk, xa_mpat_many(vec![sym("__xa_b_map-get"), m, qk])], steps)
        };
        let s2 = if al_eq(hkd, sym("has")) {
            cons(
                vec![sym("b"), hk, vec![sym("if"), rk, true, xa_mpat_many(vec![sym("__xa_b_map-has"), m, qk])]],
                s1
            )
        } else {
            s1
        };
        let pres = (if al_eq(hkd, sym("has")) { hk } else { (if al_eq(hkd, sym("rk")) { rk } else { None }) });
        if (mode == "req") {
            vec![
                cons(vec![0, nth(2, f), rk, xa_mpat_fsdx(msdx, kstr, sym("req"), pri, rsum), None], rem),
                (if pres.is_none() { s2 } else { cons(vec![true, pres], s2) }),
                dflts,
                gid
            ]
        } else if (mode == "opt") {
            vec![
                cons(vec![0, nth(2, f), rk, xa_mpat_fsdx(msdx, kstr, sym("opt"), pri, rsum), None], rem),
                s2,
                dflts,
                gid
            ]
        } else {
            vec![
                rem,
                s2,
                cons(
                    vec![
                        nth(2, f),
                        rk,
                        pres,
                        nth(3, f),
                        xa_mpat_fsdx(msdx, kstr, sym("dflt"), pri, rsum),
                        msdx,
                        kstr,
                        pri,
                        None,
                        None,
                        None,
                        rsum
                    ],
                    dflts
                ),
                gid
            ]
        }
    }
}

/// Compiles one pattern item; returns `(stk steps outs gid)`.
pub fn xa_mpat_pc_pat(it: Val, rem: Val, steps: Val, outs: Val, gid: Val, ctx: Val) -> Val {
    let p = nth(1, it);
    let v = nth(2, it);
    let sdx = nth(3, it);
    let top = nth(4, it);
    let allow_adt = nth(2, ctx);
    let stbl = nth(3, ctx);
    let hn = xa_mpat_hn(p);
    if al_truthy(&(xa_mac_pat_var_sym_p(p, allow_adt, stbl))) {
        vec![rem, steps, cons(vec![p, v, sdx], outs), gid]
    } else if al_truthy(&(xa_mpat_wild_p(p))) {
        vec![rem, steps, outs, gid]
    } else if ((hn == "") || (hn == "quote") || (hn == "__xa_vec_lit")) {
        let tr = xa_mac_pt_eval(p, v, allow_adt, None, stbl, gid);
        vec![
            rem,
            (if al_eq(head(tr), true) { steps } else { cons(vec![true, head(tr)], steps) }),
            outs,
            tail(tr)
        ]
    } else if (hn == "list") {
        vec![cons(vec![0, xa_mac_desugar_list(tail(p)), v, sdx, top], rem), steps, outs, gid]
    } else if (hn == "cons") {
        if (!(xa_list_len(tail(p)) == 2)) {
            panic!("{}", "match: cons pattern expects 2 args");
        } else {
            let r = xa_mpat_pc_slots(tail(p), 0, v, sdx, vec![vec![sym("__xa_b_car"), v], vec![sym("__xa_b_cdr"), v]], vec![vec![sym("__xa_b_car"), sdx], vec![sym("__xa_b_cdr"), sdx]], None, cons(vec![true, vec![sym("__xa_b_pairp"), v]], steps), gid);
            vec![xa_mpat_rev_items(nth(0, r), rem), nth(1, r), outs, nth(2, r)]
        }
    } else if (hn == "vec") {
        let k = xa_list_len(tail(p));
        let tst = vec![
            sym("and"),
            vec![sym("__xa_b_vecp"), v],
            vec![sym("__xa_b_fx="), xa_mpat_many(vec![sym("__xa_b_vec-len"), v]), k]
        ];
        let r = xa_mpat_pc_slots(tail(p), 0, v, sdx, xa_mpat_vref_reads(k, 0, v, None), xa_mpat_vref_reads(k, 0, sdx, None), None, cons(vec![true, tst], steps), gid);
        vec![xa_mpat_rev_items(nth(0, r), rem), nth(1, r), outs, nth(2, r)]
    } else if (hn == "record") {
        let r = xa_mpat_pc_record(p, v, sdx, top, rem, steps, gid, ctx);
        vec![nth(0, r), nth(1, r), outs, nth(2, r)]
    } else if (hn == ":") {
        let pt = xa_mpat_parse_ty(p);
        let pri = (if al_truthy(&(top)) { nth(1, ctx) } else { None });
        let tsdx = xa_mpat_mark(sdx, vec![sym("__xa_mty"), tail(pt), pri]);
        let tr = xa_mpat_type_test(tail(pt), v, stbl, gid);
        let chk = vec![true, xa_mpat_mark(true, vec![sym("__xa_mchk"), tsdx])];
        vec![
            cons(vec![0, head(pt), v, tsdx, None], rem),
            if al_eq(head(tr), true) {
                cons(chk, steps)
            } else {
                cons(vec![true, head(tr)], cons(chk, steps))
            },
            outs,
            tail(tr)
        ]
    } else if (hn == "or") {
        panic!("{}", "Match error: internal: or pattern reached the probe compiler");
    } else {
        let r = xa_mpat_pc_nominal(p, v, sdx, (if al_truthy(&(top)) { nth(1, ctx) } else { None }), rem, steps, gid, ctx);
        vec![nth(0, r), nth(1, r), outs, nth(2, r)]
    }
}

/// Explicit-stack probe compiler over work items; returns `(steps dflts outs gid)` (steps and dflts newest first).
pub fn xa_mpat_pc_loop(stk: Val, steps: Val, dflts: Val, outs: Val, gid: Val, ctx: Val) -> Val {
    if stk.is_none() {
        vec![steps, dflts, outs, gid]
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let kind = head(it);
        if (kind == 0) {
            let r = xa_mpat_pc_pat(it, rem, steps, outs, gid, ctx);
            xa_mpat_pc_loop(nth(0, r), nth(1, r), dflts, nth(2, r), nth(3, r), ctx)
        } else if (kind == 1) {
            let r = xa_mpat_pc_field(it, rem, steps, dflts, gid, ctx);
            xa_mpat_pc_loop(nth(0, r), nth(1, r), nth(2, r), outs, nth(3, r), ctx)
        } else {
            let tst = vec![
                sym("__xa_b_fx="),
                xa_mpat_many(vec![sym("__xa_b_map-len"), nth(1, it)]),
                xa_mpat_count_expr(nth(2, it), nth(3, it))
            ];
            xa_mpat_pc_loop(rem, cons(vec![true, tst], steps), dflts, outs, gid, ctx)
        }
    }
}

/// Phase 2: binds every defaulted field in written order (emitting deferred `&open` probes first, then
/// `(if present value default)` with the default expanded and wrapped for the checker); returns `(binds outs gid)`.
pub fn xa_mpat_pc_dflts(ds: Val, binds: Val, outs: Val, gid: Val, stbl: Val) -> Val {
    if ds.is_none() {
        vec![reverse(binds), outs, gid]
    } else {
        let d = head(ds);
        let x = nth(0, d);
        let rk = nth(1, d);
        let pres0 = nth(2, d);
        let dm = nth(8, d);
        let dqk = nth(9, d);
        let dhkd = nth(10, d);
        let b1 = if dm.is_none() {
            binds
        } else {
            cons(vec![rk, xa_mpat_many(vec![sym("__xa_b_map-get"), dm, dqk])], binds)
        };
        let b2 = if ((!dm.is_none()) && al_eq(dhkd, sym("has"))) {
            cons(vec![pres0, vec![sym("if"), rk, true, xa_mpat_many(vec![sym("__xa_b_map-has"), dm, dqk])]], b1)
        } else {
            b1
        };
        let ptest = (if ((!dm.is_none()) && al_eq(dhkd, sym("rk"))) { rk } else { pres0 });
        let rw = xa_mac_rw_eval(nth(3, d), None, stbl, gid);
        let wrapped = xa_mpat_mark(head(rw), vec![sym("__xa_mdflt"), nth(5, d), string_to_symbol(nth(6, d)), nth(7, d), nth(11, d)]);
        let gp = xa_mac_gensym(tail(rw));
        let tmp = head(gp);
        xa_mpat_pc_dflts(tail(ds), cons(vec![tmp, vec![sym("if"), ptest, rk, wrapped]], b2), (if al_truthy(&(xa_mpat_wild_p(x))) { outs } else { cons(vec![x, tmp, nth(4, d)], outs) }), tail(gp), stbl)
    }
}

/// Compiles an `or`-free pattern against root `g`; returns `(steps p2binds outs gid)`.
pub fn xa_mpat_probe(pat: Val, g: Val, ctx: Val, gid: Val) -> Val {
    let r = xa_mpat_pc_loop(vec![vec![0, pat, g, g, true]], None, None, None, gid, ctx);
    let d = xa_mpat_pc_dflts(reverse(nth(1, r)), None, nth(2, r), nth(3, r), nth(3, ctx));
    vec![nth(0, r), nth(0, d), nth(1, d), nth(2, d)]
}

/// Folds newest-first steps around `acc`: temporaries become `let`s, tests `(and e acc)` when `fail` is `nil`
/// (avoiding `t`/`nil` materialization in truthiness probes) or `(if e acc fail)` otherwise.
pub fn xa_mpat_fold(steps: Val, acc: Val, fail: Val) -> Val {
    if steps.is_none() {
        acc
    } else if al_eq(head(head(steps)), sym("b")) {
        xa_mpat_fold(tail(steps), vec![sym("let"), vec![vec![nth(1, head(steps)), nth(2, head(steps))]], acc], fail)
    } else {
        let e = nth(1, head(steps));
        xa_mpat_fold(tail(steps), (if al_eq(e, true) { acc } else { (if (fail.is_none() && al_eq(acc, true)) { e } else { (if fail.is_none() { vec![sym("and"), e, acc] } else { vec![sym("if"), e, acc, fail] }) }) }), fail)
    }
}

/// `(tmp sdx)` an alternative recorded for binder `x`, matched case-insensitively.
pub fn xa_mpat_out_of(x: Val, outs: Val) -> Val {
    if outs.is_none() {
        panic!("{}", concat("Match error: or-pattern alternatives must bind identical variables, missing ", x.to_string()));
    } else if (string_downcase(head(head(outs)).to_string()) == string_downcase(x.to_string())) {
        tail(head(outs))
    } else {
        xa_mpat_out_of(x, tail(outs))
    }
}

/// Temporaries (and descriptors) of every binder in `vnames` order: returns `(tmps . sdxs)`.
pub fn xa_mpat_outs_for(vnames: Val, outs: Val, tmps: Val, sdxs: Val) -> Val {
    if vnames.is_none() {
        cons(reverse(tmps), reverse(sdxs))
    } else {
        let o = xa_mpat_out_of(head(vnames), outs);
        xa_mpat_outs_for(tail(vnames), outs, cons(head(o), tmps), cons(nth(1, o), sdxs))
    }
}

/// Success and failure results of an alternative's probe for `nv` binders.
pub fn xa_mpat_succ(nv: Val, tmps: Val) -> Val {
    if (nv == 0) {
        true
    } else if (nv <= 7) {
        cons(sym("values"), cons(vec![sym("quote"), true], tmps))
    } else {
        cons(sym("__xa_b_vec"), cons(vec![sym("quote"), true], tmps))
    }
}

/// Failure result matching `xa-mpat-succ`.
pub fn xa_mpat_fail(nv: Val) -> Val {
    if ((nv > 0) && (nv <= 7)) {
        cons(sym("values"), xa_mac_mk_nils((nv + 1), None))
    } else {
        None
    }
}

/// Compiles every alternative into its probe expression; returns `(codes sdx-lists gid)` in order.
pub fn xa_mpat_alt_codes(alts: Val, vnames: Val, nv: Val, ctx: Val, gid: Val, codes: Val, sdxl: Val) -> Val {
    if alts.is_none() {
        vec![reverse(codes), reverse(sdxl), gid]
    } else {
        let pr = xa_mpat_probe(head(alts), nth(0, ctx), ctx, gid);
        let ts = xa_mpat_outs_for(vnames, nth(2, pr), None, None);
        let succ = xa_mpat_succ(nv, head(ts));
        let body = (if (nth(1, pr)).is_none() { succ } else { vec![sym("let*"), nth(1, pr), succ] });
        let code = xa_mpat_fold(nth(0, pr), body, xa_mpat_fail(nv));
        xa_mpat_alt_codes(tail(alts), vnames, nv, ctx, nth(3, pr), cons(code, codes), cons(tail(ts), sdxl))
    }
}

/// Fresh gensyms, `n` of them; returns `(syms . gid)`.
pub fn xa_mpat_gensyms(n: Val, gid: Val, acc: Val) -> Val {
    if (n <= 0) {
        cons(reverse(acc), gid)
    } else {
        let gp = xa_mac_gensym(gid);
        xa_mpat_gensyms((n - 1), tail(gp), cons(head(gp), acc))
    }
}

/// Chains alternative probes (reversed list) so the first that matches supplies the binder values.
pub fn xa_mpat_chain_alts(rcodes: Val, nv: Val, acc: Val, gid: Val) -> Val {
    if rcodes.is_none() {
        cons(acc, gid)
    } else {
        let c = head(rcodes);
        if (nv == 0) {
            xa_mpat_chain_alts(tail(rcodes), nv, vec![sym("if"), c, true, acc], gid)
        } else if (nv <= 7) {
            let gs = xa_mpat_gensyms((nv + 1), gid, None);
            let ok = head(head(gs));
            let ss = tail(head(gs));
            xa_mpat_chain_alts(tail(rcodes), nv, vec![
                sym("mv-let"),
                head(gs),
                c,
                vec![sym("if"), ok, cons(sym("values"), cons(vec![sym("quote"), true], ss)), acc]
            ], tail(gs))
        } else {
            let gp = xa_mac_gensym(gid);
            xa_mpat_chain_alts(tail(rcodes), nv, vec![sym("let"), vec![vec![head(gp), c]], vec![sym("if"), head(gp), head(gp), acc]], tail(gp))
        }
    }
}

/// The i-th descriptor of every alternative, de-duplicated, as an `__xa_msrc` spec.
pub fn xa_mpat_msrc(sdxl: Val, i: Val, acc: Val) -> Val {
    if sdxl.is_none() {
        cons(sym("__xa_msrc"), reverse(acc))
    } else {
        let d = nth(i, head(sdxl));
        xa_mpat_msrc(tail(sdxl), i, (if al_truthy(&(xa_mpat_member_equal_p(d, acc))) { acc } else { cons(d, acc) }))
    }
}

/// True when `x` is `equal` to an element of `xs`.
pub fn xa_mpat_member_equal_p(x: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (x == head(xs)) {
        true
    } else {
        xa_mpat_member_equal_p(x, tail(xs))
    }
}

/// Binder bindings at the arm site: each binder reads its slot through an `__xa_msrc` typing marker.
pub fn xa_mpat_site_binds(vnames: Val, slots: Val, sdxl: Val, i: Val, acc: Val) -> Val {
    if vnames.is_none() {
        reverse(acc)
    } else {
        xa_mpat_site_binds(tail(vnames), tail(slots), sdxl, (i + 1), cons(vec![head(vnames), xa_mpat_mark(head(slots), xa_mpat_msrc(sdxl, i, None))], acc))
    }
}

/// Slot reads of a packed binder vector `pk` (slot 0 is the success flag).
pub fn xa_mpat_pk_slots(n: Val, pk: Val, i: Val, acc: Val) -> Val {
    if (i > n) {
        reverse(acc)
    } else {
        xa_mpat_pk_slots(n, pk, (i + 1), cons(vec![sym("__xa_b_vec-ref"), pk, i], acc))
    }
}

/// Symbols occurring in an expression (explicit stack), added to an AVL set.
pub fn xa_mpat_syms_in(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else if pairp(head(stk)) {
        xa_mpat_syms_in(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), acc)
    } else if (symbolp(head(stk)) && (!head(stk).is_none())) {
        xa_mpat_syms_in(tail(stk), xa_avl_put(head(stk).to_string(), true, acc))
    } else {
        xa_mpat_syms_in(tail(stk), acc)
    }
}

/// Keeps the temporaries (newest-first steps) that binders need, transitively; returns binds in order.
pub fn xa_mpat_needed_binds(steps: Val, need: Val, acc: Val) -> Val {
    if steps.is_none() {
        acc
    } else if (al_eq(head(head(steps)), sym("b")) &&
        al_truthy(&(xa_sb_has_p((nth(1, head(steps))).to_string(), need)))) {
        xa_mpat_needed_binds(tail(steps), xa_mpat_syms_in(vec![nth(2, head(steps))], need), cons(vec![nth(1, head(steps)), nth(2, head(steps))], acc))
    } else {
        xa_mpat_needed_binds(tail(steps), need, acc)
    }
}

/// Wraps `e` in `let*` over `bnds` when there are any.
pub fn xa_mpat_let_star_(bnds: Val, e: Val) -> Val {
    if bnds.is_none() {
        e
    } else {
        vec![sym("let*"), bnds, e]
    }
}

/// Record-free single-alternative arm: a pure test, then the binders re-read their positions (pure projections)
/// inside the accepted branch, exactly like an ordinary pattern arm.
pub fn xa_mpat_simple_arm(alt: Val, vnames: Val, hasg: Val, guard: Val, body: Val, next: Val, ctx: Val, gid: Val) -> Val {
    let pr = xa_mpat_probe(alt, nth(0, ctx), ctx, gid);
    let ts = xa_mpat_outs_for(vnames, nth(2, pr), None, None);
    let tst = xa_mpat_fold(nth(0, pr), true, None);
    let need = xa_mpat_syms_in(head(ts), None);
    let pb = xa_mpat_needed_binds(nth(0, pr), need, None);
    let sb = xa_mpat_site_binds(vnames, head(ts), vec![tail(ts)], 0, None);
    let bnds = xa_append_fast(pb, sb);
    let gb = xa_mpat_let_star_(bnds, guard);
    let tb = xa_mpat_let_star_(bnds, body);
    cons(
        (if (al_eq(tst, true) && hasg.is_none()) { tb } else { (if al_eq(tst, true) { vec![sym("if"), gb, tb, next] } else { (if hasg.is_none() { vec![sym("if"), tst, tb, next] } else { vec![sym("if"), vec![sym("if"), tst, gb, None], tb, next] }) }) }),
        nth(3, pr)
    )
}

/// True when `e` is a tiny fallback expression safe to repeat across up to 4 test arms without code bloat.
pub fn xa_mpat_trivial_fail_p(e: Val) -> Val {
    ((!pairp(e)) || (e == vec![sym("__xa_b_error"), "Match failure"]))
}

/// Number of non-trivial `'t` test steps in `steps`.
pub fn xa_mpat_count_tests(steps: Val, acc: Val) -> Val {
    if steps.is_none() {
        acc
    } else if (al_eq(head(head(steps)), true) && (!(al_eq(nth(1, head(steps)), true)))) {
        xa_mpat_count_tests(tail(steps), (acc + 1))
    } else {
        xa_mpat_count_tests(tail(steps), acc)
    }
}

/// True when AST `e` has at most `lim` cons/atom nodes (explicit-stack bounded counter for avoiding fallback bloat).
pub fn xa_mpat_small_expr_loop(stk: Val, n: Val, lim: Val) -> Val {
    if (n > lim) {
        None
    } else if stk.is_none() {
        true
    } else if pairp(head(stk)) {
        xa_mpat_small_expr_loop(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), (n + 1), lim)
    } else {
        xa_mpat_small_expr_loop(tail(stk), (n + 1), lim)
    }
}

/// True when `e` fits within `lim` AST nodes.
pub fn xa_mpat_small_expr_p(e: Val, lim: Val) -> Val {
    xa_mpat_small_expr_loop(vec![e], 0, lim)
}

/// Single-alternative record arm with no guard and a trivial fallback: folds probe tests directly around Phase-2
/// defaults and binder bindings without `mv-let` / `values` scaffolding.
pub fn xa_mpat_direct_rec_arm(alt: Val, vnames: Val, body: Val, next: Val, ctx: Val, gid: Val) -> Val {
    let pr = xa_mpat_probe(alt, nth(0, ctx), ctx, gid);
    let ts = xa_mpat_outs_for(vnames, nth(2, pr), None, None);
    if (xa_mpat_count_tests(nth(0, pr), 0) <= 4) {
        let sb = xa_mpat_site_binds(vnames, head(ts), vec![tail(ts)], 0, None);
        let arm_body = xa_mpat_let_star_(xa_append_fast(nth(1, pr), sb), body);
        cons(xa_mpat_fold(nth(0, pr), arm_body, next), nth(3, pr))
    } else {
        let nv = xa_list_len(vnames);
        let succ = xa_mpat_succ(nv, head(ts));
        let pbody = (if (nth(1, pr)).is_none() { succ } else { vec![sym("let*"), nth(1, pr), succ] });
        let code = xa_mpat_fold(nth(0, pr), pbody, xa_mpat_fail(nv));
        let sdxl = vec![tail(ts)];
        xa_mpat_mv_wrap(code, sdxl, vnames, nv, None, None, body, next, nth(3, pr))
    }
}

/// Wraps a compiled multi-value or packed-vector probe `code` into the arm dispatch expression.
pub fn xa_mpat_mv_wrap(code: Val, sdxl: Val, vnames: Val, nv: Val, hasg: Val, guard: Val, body: Val, next: Val, gid: Val) -> Val {
    if (nv == 0) {
        cons(
            vec![
                sym("if"),
                (if al_truthy(&(hasg)) { vec![sym("if"), code, guard, None] } else { code }),
                body,
                next
            ],
            gid
        )
    } else if (nv <= 7) {
        let gs = xa_mpat_gensyms((nv + 1), gid, None);
        let ok = head(head(gs));
        let binds = xa_mpat_site_binds(vnames, tail(head(gs)), sdxl, 0, None);
        cons(
            vec![sym("mv-let"), head(gs), code, xa_mac_or_selected_arm(ok, binds, hasg, guard, body, next)],
            tail(gs)
        )
    } else {
        let gp = xa_mac_gensym(gid);
        let pk = head(gp);
        let binds = xa_mpat_site_binds(vnames, xa_mpat_pk_slots(nv, pk, 1, None), sdxl, 0, None);
        cons(
            vec![sym("let"), vec![vec![pk, code]], xa_mac_or_selected_arm(pk, binds, hasg, guard, body, next)],
            tail(gp)
        )
    }
}

/// Compiles one arm whose pattern holds record or type patterns. `ctx` is `(g priors allow-adt stbl rinfo fcache sm)`.
pub fn xa_mpat_rich_arm(pat: Val, hasg: Val, guard: Val, body: Val, next: Val, ctx: Val, gid: Val) -> Val {
    let allow_adt = nth(2, ctx);
    let stbl = nth(3, ctx);
    let _v = xa_mpat_validate_loop(vec![cons(pat, None)], stbl);
    let vnames = xa_mpat_binders(pat, allow_adt, stbl);
    let nv = xa_list_len(vnames);
    let alts = xa_mpat_alts_eval(pat, None);
    if alts.is_none() {
        cons(next, gid)
    } else if (tail(alts).is_none() && xa_mpat_has_rec_p(pat).is_none()) {
        xa_mpat_simple_arm(head(alts), vnames, hasg, guard, body, next, ctx, gid)
    } else if (tail(alts).is_none() &&
        hasg.is_none() &&
        (nv > 0) &&
        al_truthy(&(xa_mpat_trivial_fail_p(next)))) {
        xa_mpat_direct_rec_arm(head(alts), vnames, body, next, ctx, gid)
    } else {
        xa_mpat_mv_arm(alts, vnames, nv, hasg, guard, body, next, ctx, gid)
    }
}

/// Arm with records or several alternatives: one probe expression yields the success flag and binder values
/// (`mv-let` up to 7 binders, a packed vector beyond), so nothing is re-probed and no default runs twice.
pub fn xa_mpat_mv_arm(alts: Val, vnames: Val, nv: Val, hasg: Val, guard: Val, body: Val, next: Val, ctx: Val, gid: Val) -> Val {
    let ac = xa_mpat_alt_codes(alts, vnames, nv, ctx, gid, None, None);
    let rc = reverse(nth(0, ac));
    let ch = xa_mpat_chain_alts(tail(rc), nv, head(rc), nth(2, ac));
    xa_mpat_mv_wrap(head(ch), nth(1, ac), vnames, nv, hasg, guard, body, next, tail(ch))
}

/// True for an irrefutable sub-pattern: a binder or `_`.
pub fn xa_mpat_irref_p(p: Val, allow_adt: Val, stbl: Val) -> Val {
    al_or(xa_mpat_wild_p(p), || xa_mac_pat_var_sym_p(p, allow_adt, stbl))
}

/// True when every pattern of `ps` is irrefutable.
pub fn xa_mpat_all_irref_p(ps: Val, allow_adt: Val, stbl: Val) -> Val {
    if ps.is_none() {
        true
    } else if al_truthy(&(xa_mpat_irref_p(head(ps), allow_adt, stbl))) {
        xa_mpat_all_irref_p(tail(ps), allow_adt, stbl)
    } else {
        None
    }
}

/// Summary of a literal or quoted atom pattern.
pub fn xa_mpat_sum_atom(p: Val) -> Val {
    if p.is_none() {
        vec!["nil"]
    } else if al_eq(p, true) {
        vec!["t"]
    } else if stringp(p) {
        vec!["lit", "str"]
    } else if f64p(p) {
        vec!["lit", "f64"]
    } else if numberp(p) {
        vec!["lit", (if al_truthy(&(xa_fixnum_fits(p))) { "fix" } else { "big" })]
    } else if (symbolp(p) && al_truthy(&(xa_str_in(string_downcase(p.to_string()), "nil")))) {
        vec!["nil"]
    } else if (symbolp(p) && al_truthy(&(xa_str_in(string_downcase(p.to_string()), "t")))) {
        vec!["t"]
    } else if (xa_mpat_hn(p) == "quote") {
        let qv = nth(1, p);
        if qv.is_none() {
            vec!["nil"]
        } else if al_eq(qv, true) {
            vec!["t"]
        } else if symbolp(qv) {
            vec!["sym", qv.to_string()]
        } else if stringp(qv) {
            vec!["lit", "str"]
        } else if f64p(qv) {
            vec!["lit", "f64"]
        } else if numberp(qv) {
            vec!["lit", (if al_truthy(&(xa_fixnum_fits(qv))) { "fix" } else { "big" })]
        } else {
            vec!["lit", "other"]
        }
    } else {
        vec!["lit", "other"]
    }
}

/// Summary of a struct or variant pattern (`args` nil for a nullary variant symbol).
pub fn xa_mpat_sum_nominal(hn: Val, args: Val, allow_adt: Val, stbl: Val) -> Val {
    let shit = xa_avl_get(hn, stbl);
    let vrec = xa_sb_get_val(concat("__data_var:", hn), stbl);
    if (!shit.is_none()) {
        vec!["struct", hn, xa_mpat_all_irref_p(args, allow_adt, stbl)]
    } else if pairp(vrec) {
        vec!["var", nth(0, vrec), hn, xa_mpat_all_irref_p(args, allow_adt, stbl)]
    } else {
        vec!["other"]
    }
}

/// Explicit-stack summary builder (records and `or` recurse through frames).
pub fn xa_mpat_sum_eval(p: Val, allow_adt: Val, stbl: Val, kstk: Val) -> Val {
    let hn = xa_mpat_hn(p);
    if al_truthy(&(xa_mpat_irref_p(p, allow_adt, stbl))) {
        xa_mpat_sum_cont(vec!["w"], allow_adt, stbl, kstk)
    } else if (symbolp(p) &&
        (!p.is_none()) &&
        (!(al_eq(p, true))) &&
        pairp(xa_sb_get_val(concat("__data_var:", string_downcase(p.to_string())), stbl)) &&
        (xa_str_in(string_downcase(p.to_string()), "t", "nil")).is_none()) {
        xa_mpat_sum_cont(xa_mpat_sum_nominal(string_downcase(p.to_string()), None, allow_adt, stbl), allow_adt, stbl, kstk)
    } else if ((hn == "") || (hn == "quote")) {
        xa_mpat_sum_cont(xa_mpat_sum_atom(p), allow_adt, stbl, kstk)
    } else if (hn == "__xa_vec_lit") {
        xa_mpat_sum_cont(vec!["lit", "vec"], allow_adt, stbl, kstk)
    } else if xa_proper_list_p(p).is_none() {
        xa_mpat_sum_cont(vec!["other"], allow_adt, stbl, kstk)
    } else if (hn == "list") {
        xa_mpat_sum_cont((if tail(p).is_none() { vec!["nil"] } else { vec!["pair", None] }), allow_adt, stbl, kstk)
    } else if (hn == "cons") {
        xa_mpat_sum_cont(vec!["pair", xa_mpat_all_irref_p(tail(p), allow_adt, stbl)], allow_adt, stbl, kstk)
    } else if (hn == "vec") {
        xa_mpat_sum_cont(vec!["vec"], allow_adt, stbl, kstk)
    } else if (hn == ":") {
        let pt = xa_mpat_parse_ty(p);
        xa_mpat_sum_cont(vec!["ty", tail(pt), xa_mpat_irref_p(head(pt), allow_adt, stbl)], allow_adt, stbl, kstk)
    } else if (hn == "record") {
        let pr = xa_mpat_parse_rec(p);
        if head(pr).is_none() {
            xa_mpat_sum_cont(vec!["rec", (!(al_truthy(&(nth(1, pr))))), None], allow_adt, stbl, kstk)
        } else {
            xa_mpat_sum_eval(nth(2, head(head(pr))), allow_adt, stbl, cons(vec!["rec", (!(al_truthy(&(nth(1, pr))))), None, head(pr)], kstk))
        }
    } else if (hn == "or") {
        if tail(p).is_none() {
            xa_mpat_sum_cont(vec!["or", None], allow_adt, stbl, kstk)
        } else {
            xa_mpat_sum_eval(nth(1, p), allow_adt, stbl, cons(vec!["or", None, tail(tail(p))], kstk))
        }
    } else {
        xa_mpat_sum_cont(xa_mpat_sum_nominal(hn, tail(p), allow_adt, stbl), allow_adt, stbl, kstk)
    }
}

/// Continuation of `xa-mpat-sum-eval`.
pub fn xa_mpat_sum_cont(val: Val, allow_adt: Val, stbl: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        if (head(fr) == "or") {
            let done = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_mpat_sum_cont(vec!["or", reverse(done)], allow_adt, stbl, rem)
            } else {
                xa_mpat_sum_eval(head(todo), allow_adt, stbl, cons(vec!["or", done, tail(todo)], rem))
            }
        } else {
            let f = head(nth(3, fr));
            let done = cons(vec![head(f), nth(1, f), val], nth(2, fr));
            let todo = tail(nth(3, fr));
            if todo.is_none() {
                xa_mpat_sum_cont(vec!["rec", nth(1, fr), reverse(done)], allow_adt, stbl, rem)
            } else {
                xa_mpat_sum_eval(nth(2, head(todo)), allow_adt, stbl, cons(vec!["rec", nth(1, fr), done, todo], rem))
            }
        }
    }
}

/// Summary of a top-level arm pattern.
pub fn xa_mpat_summary(p: Val, allow_adt: Val, stbl: Val) -> Val {
    xa_mpat_sum_eval(p, allow_adt, stbl, None)
}

/// Data type of a top-level variant summary (a variant, or an `or` of variants of one data type), else nil.
pub fn xa_mpat_sum_data(s: Val) -> Val {
    xa_mpat_sum_data_loop(vec![s], None)
}

/// Worklist of `xa-mpat-sum-data`: every leaf must be a variant summary of the same data type.
pub fn xa_mpat_sum_data_loop(stk: Val, d: Val) -> Val {
    if stk.is_none() {
        d
    } else if (head(head(stk)) == "var") {
        if (d.is_none() || (d == nth(1, head(stk)))) {
            xa_mpat_sum_data_loop(tail(stk), nth(1, head(stk)))
        } else {
            None
        }
    } else if ((head(head(stk)) == "or") && pairp(nth(1, head(stk)))) {
        xa_mpat_sum_data_loop(xa_append_fast(nth(1, head(stk)), tail(stk)), d)
    } else {
        None
    }
}

/// Distinct data types of top-level variant summaries.
pub fn xa_mpat_sum_datas(sums: Val, acc: Val) -> Val {
    if sums.is_none() {
        reverse(acc)
    } else {
        let d = xa_mpat_sum_data(head(sums));
        xa_mpat_sum_datas(tail(sums), (if (d.is_none() || al_truthy(&(xa_mpat_member_equal_p(d, acc)))) { acc } else { cons(d, acc) }))
    }
}

/// Matrix-view clauses whose top-level summary is a variant arm of data type `d`.
pub fn xa_mpat_data_scls(mscls: Val, sums: Val, d: Val, acc: Val) -> Val {
    if mscls.is_none() {
        reverse(acc)
    } else {
        xa_mpat_data_scls(tail(mscls), tail(sums), d, (if (xa_mpat_sum_data(head(sums)) == d) { cons(head(mscls), acc) } else { acc }))
    }
}

/// Variants of `vmeta` that the unguarded variant arms `dscls` do not cover (Maranget matrix per variant).
pub fn xa_mpat_missing_vars(vmeta: Val, drec: Val, dscls: Val, stbl: Val, acc: Val) -> Val {
    if vmeta.is_none() {
        reverse(acc)
    } else {
        let vent = head(vmeta);
        let vn = head(vent);
        let rows = xa_mac_adt_ung_vrows(dscls, vn, None);
        let raw = tail(assoc(vn, nth(5, drec)));
        let types = xa_mac_mat_field_domains(nth(3, vent), raw, nth(4, drec), None, None);
        let ok = (if (!rows.is_none()) { xa_mac_mat_exhaust_loop(vec![cons(rows, types)], stbl) } else { None });
        xa_mpat_missing_vars(tail(vmeta), drec, dscls, stbl, (if al_truthy(&(ok)) { acc } else { cons(vn, acc) }))
    }
}

/// Variant names of a data type record.
pub fn xa_mpat_vnames(vmeta: Val, acc: Val) -> Val {
    if vmeta.is_none() {
        reverse(acc)
    } else {
        xa_mpat_vnames(tail(vmeta), cons(head(head(vmeta)), acc))
    }
}

/// Per data type of the arms: `(data (variants ...) (uncovered-by-variant-arms ...))`.
pub fn xa_mpat_adt_info(datas: Val, mscls: Val, sums: Val, stbl: Val, acc: Val) -> Val {
    if datas.is_none() {
        reverse(acc)
    } else {
        let d = head(datas);
        let drec = xa_sb_get_val(concat("__data_type:", d), stbl);
        let vmeta = (if pairp(drec) { nth(2, drec) } else { None });
        let dscls = xa_mpat_data_scls(mscls, sums, d, None);
        xa_mpat_adt_info(tail(datas), mscls, sums, stbl, cons(
            vec![d, xa_mpat_vnames(vmeta, None), xa_mpat_missing_vars(vmeta, drec, dscls, stbl, None)],
            acc
        ))
    }
}

/// True for the synthetic wildcard `__xa_msyn` that `if-match` / `when-match` place in their fallback arm.
pub fn xa_mpat_syn_p(p: Val) -> Val {
    (symbolp(p) && ((!p.is_none()) && (p.to_string() == "__xa_msyn")))
}

/// Data type of a top-level variant pattern (a variant, a nullary variant symbol or an `or` of them), else nil.
pub fn xa_mpat_top_data(p: Val, stbl: Val) -> Val {
    let hn = (if (symbolp(p) && (!p.is_none()) && (!(al_eq(p, true)))) { string_downcase(p.to_string()) } else { (if al_truthy(&(xa_mpat_rec_p(p))) { "" } else { xa_mpat_hn(p) }) });
    if (hn == "or") {
        if pairp(tail(p)) {
            xa_mpat_top_data(nth(1, p), stbl)
        } else {
            None
        }
    } else if (hn == "") {
        None
    } else {
        let vrec = xa_sb_get_val(concat("__data_var:", hn), stbl);
        if pairp(vrec) {
            nth(0, vrec)
        } else {
            None
        }
    }
}

/// Top-level alternatives of a clause pattern: the leaves of nested top-level `or` patterns, else the pattern.
pub fn xa_mpat_top_alts(stk: Val, acc: Val, n: Val) -> Val {
    if (stk.is_none() || (n > 4096)) {
        reverse(acc)
    } else if ((xa_mpat_hn(head(stk)) == "or") && al_truthy(&(xa_proper_list_p(tail(head(stk)))))) {
        xa_mpat_top_alts(xa_append_fast(tail(head(stk)), tail(stk)), acc, (n + 1))
    } else {
        xa_mpat_top_alts(tail(stk), cons(head(stk), acc), (n + 1))
    }
}

/// Scans split clauses for the typed-match triggers; returns `(rich-any rich-top nil-arm datas)`.
pub fn xa_mpat_scan_scls(scls: Val, stbl: Val, rich: Val, top: Val, nilp: Val, datas: Val) -> Val {
    if scls.is_none() {
        vec![rich, top, nilp, datas]
    } else {
        let p = head(head(scls));
        xa_mpat_scan_alts(tail(scls), stbl, (if al_truthy(&(rich)) { rich } else { xa_mpat_rich_p(p) }), top, nilp, datas, xa_mpat_top_alts(vec![p], None, 0))
    }
}

/// Folds the top-level alternatives of one clause into the scan state, then continues with the next clause.
pub fn xa_mpat_scan_alts(scls: Val, stbl: Val, rich: Val, top: Val, nilp: Val, datas: Val, alts: Val) -> Val {
    if alts.is_none() {
        xa_mpat_scan_scls(scls, stbl, rich, top, nilp, datas)
    } else {
        let p = head(alts);
        let d = xa_mpat_top_data(p, stbl);
        xa_mpat_scan_alts(scls, stbl, rich, (if al_truthy(&(top)) { top } else { al_or(xa_mpat_rec_p(p), || xa_mpat_ty_p(p)) }), if al_truthy(&(nilp)) {
            nilp
        } else {
            (p.is_none() || (symbolp(p) && (string_downcase(p.to_string()) == "nil")))
        }, if (d.is_none() || al_truthy(&(xa_mpat_member_equal_p(d, datas)))) {
            datas
        } else {
            cons(d, datas)
        }, tail(alts))
    }
}

/// Classifies a match: "typed" (a top-level record or type arm, a `nil` arm beside variants, variants of two
/// data types, or variants plus a nested record or type pattern), "rich" (only nested ones), or nil (unchanged).
pub fn xa_mpat_match_kind(scls: Val, stbl: Val) -> Val {
    let sc = xa_mpat_scan_scls(scls, stbl, None, None, None, None);
    let rich = nth(0, sc);
    let datas = nth(3, sc);
    if al_truthy(&(nth(1, sc))) {
        "typed"
    } else if (al_truthy(&(nth(2, sc))) && (!datas.is_none())) {
        "typed"
    } else if (pairp(datas) && pairp(tail(datas))) {
        "typed"
    } else if (al_truthy(&(rich)) && (!datas.is_none())) {
        "typed"
    } else if al_truthy(&(rich)) {
        "rich"
    } else {
        None
    }
}

/// Replaces a final synthetic `__xa_msyn` clause head with `_` in raw clauses (for the unchanged expansion).
pub fn xa_mpat_desyn_clauses(clauses: Val, acc: Val) -> Val {
    if clauses.is_none() {
        reverse(acc)
    } else if (tail(clauses).is_none() &&
        pairp(head(clauses)) &&
        al_truthy(&(xa_mpat_syn_p(head(head(clauses)))))) {
        reverse(cons(cons(sym("_"), tail(head(clauses))), acc))
    } else {
        xa_mpat_desyn_clauses(tail(clauses), cons(head(clauses), acc))
    }
}

/// Untyped chain over reversed split clauses: rich arms through the probe compiler, others as before.
pub fn xa_mpat_rich_loop(rscls: Val, g: Val, allow_adt: Val, stbl: Val, rinfo: Val, fcache: Val, sm: Val, gid: Val, acc: Val) -> Val {
    if rscls.is_none() {
        cons(acc, gid)
    } else {
        let scl = head(rscls);
        let pat = nth(0, scl);
        let body = xa_mac_mk_progn(nth(3, scl));
        let mr = if al_truthy(&(xa_mpat_rich_p(pat))) {
            xa_mpat_rich_arm(pat, nth(1, scl), nth(2, scl), body, acc, vec![g, None, allow_adt, stbl, rinfo, fcache, sm], gid)
        } else {
            xa_mac_match_clause_one(pat, nth(1, scl), nth(2, scl), body, g, allow_adt, stbl, gid, acc)
        };
        let _chk = xa_mac_sbx_chk(head(mr), stbl);
        xa_mpat_rich_loop(tail(rscls), g, allow_adt, stbl, rinfo, fcache, sm, tail(mr), head(mr))
    }
}

/// Summaries of the unguarded arms before each arm (priors), per arm in order (order-independent shared-tail list).
pub fn xa_mpat_priors(scls: Val, sums: Val, acc: Val, out: Val) -> Val {
    if scls.is_none() {
        reverse(out)
    } else {
        xa_mpat_priors(tail(scls), tail(sums), (if al_truthy(&(nth(1, head(scls)))) { acc } else { cons(head(sums), acc) }), cons(acc, out))
    }
}

/// One arm of a typed match. Variant arms read their fields from a gensym narrowed to their data type; a final
/// binder arm binds the residual; record and type arms go through the probe compiler.
pub fn xa_mpat_typed_arm(scl: Val, sum_2: Val, pri: Val, g: Val, allow_adt: Val, stbl: Val, rinfo: Val, fcache: Val, sm: Val, gid: Val, next: Val) -> Val {
    let pat = nth(0, scl);
    let hasg = nth(1, scl);
    let guard = nth(2, scl);
    let body = xa_mac_mk_progn(nth(3, scl));
    let d = xa_mpat_sum_data(sum_2);
    if al_truthy(&(xa_mpat_rich_p(pat))) {
        xa_mpat_rich_arm(pat, hasg, guard, body, next, vec![g, pri, allow_adt, stbl, rinfo, fcache, sm], gid)
    } else if (!d.is_none()) {
        let gp = xa_mac_gensym(gid);
        let vn = head(gp);
        let mr = xa_mac_match_clause_one(pat, hasg, guard, body, vn, true, stbl, tail(gp), next);
        cons(
            vec![
                sym("let"),
                vec![vec![vn, xa_mpat_mark(g, vec![sym("__xa_mty"), string_to_symbol(d), None, sym("variant")])]],
                head(mr)
            ],
            tail(mr)
        )
    } else if al_truthy(&(xa_mac_pat_var_sym_p(pat, allow_adt, stbl))) {
        let b = vec![vec![pat, xa_mpat_mark(g, vec![sym("__xa_mty"), sym("any"), pri])]];
        cons(
            if al_truthy(&(hasg)) {
                vec![sym("if"), vec![sym("let"), b, guard], vec![sym("let"), b, body], next]
            } else {
                vec![sym("let"), b, body]
            },
            gid
        )
    } else {
        xa_mac_match_clause_one(pat, hasg, guard, body, g, allow_adt, stbl, gid, next)
    }
}

/// Typed chain over reversed clauses with their summaries and priors (all reversed).
pub fn xa_mpat_typed_loop(rscls: Val, rsums: Val, rpris: Val, g: Val, allow_adt: Val, stbl: Val, rinfo: Val, fcache: Val, sm: Val, gid: Val, acc: Val) -> Val {
    if rscls.is_none() {
        cons(acc, gid)
    } else {
        let mr = xa_mpat_typed_arm(head(rscls), head(rsums), head(rpris), g, allow_adt, stbl, rinfo, fcache, sm, gid, acc);
        let _chk = xa_mac_sbx_chk(head(mr), stbl);
        xa_mpat_typed_loop(tail(rscls), tail(rsums), tail(rpris), g, allow_adt, stbl, rinfo, fcache, sm, tail(mr), head(mr))
    }
}

/// Records the field keys of one record pattern into `(fset cnts order)` for multi-arm hoisting.
pub fn xa_mpat_count_rec_fields(fs: Val, first_p: Val, fset: Val, cnts: Val, order: Val) -> Val {
    if fs.is_none() {
        vec![fset, cnts, order]
    } else {
        let k = head(head(fs));
        let prev = xa_sb_get_val(k, cnts);
        let nc = (if prev.is_none() { 1 } else { (prev + 1) });
        let norder = (if prev.is_none() { cons(k, order) } else { order });
        let nfset = (if al_truthy(&(first_p)) { xa_avl_put(k, true, fset) } else { fset });
        xa_mpat_count_rec_fields(tail(fs), first_p, nfset, xa_avl_put(k, nc, cnts), norder)
    }
}

/// Counts top-level field-key occurrences across a consecutive run of `(record ...)` clauses (forward order).
pub fn xa_mpat_run_key_stats(scls: Val, first_p: Val, fset: Val, cnts: Val, order: Val) -> Val {
    if scls.is_none() {
        vec![fset, cnts, reverse(order)]
    } else {
        let fs = head(xa_mpat_parse_rec(nth(0, head(scls))));
        let st = xa_mpat_count_rec_fields(fs, first_p, fset, cnts, order);
        xa_mpat_run_key_stats(tail(scls), None, nth(0, st), nth(1, st), nth(2, st))
    }
}

/// Picks up to `lim` repeated keys to hoist: any key probed in >= 2 arms and in the first arm (or >= 3 arms).
pub fn xa_mpat_select_hoist(order: Val, fset: Val, cnts: Val, lim: Val, acc: Val) -> Val {
    if (order.is_none() || (lim <= 0)) {
        reverse(acc)
    } else {
        let k = head(order);
        let c = xa_sb_get_val(k, cnts);
        if ((c >= 2) && (al_truthy(&(xa_sb_has_p(k, fset))) || (c >= 3))) {
            xa_mpat_select_hoist(tail(order), fset, cnts, (lim - 1), cons(k, acc))
        } else {
            xa_mpat_select_hoist(tail(order), fset, cnts, lim, acc)
        }
    }
}

/// Allocates hoisted `map-get` temporaries for `keys`; returns `(fcache binds gid)` with binds in forward order.
pub fn xa_mpat_alloc_fcache(keys: Val, g: Val, mok: Val, gid: Val, fcache: Val, binds: Val) -> Val {
    if keys.is_none() {
        vec![fcache, reverse(binds), gid]
    } else {
        let k = head(keys);
        let gp = xa_mac_gensym(gid);
        let ck = head(gp);
        let rd = xa_mpat_many(vec![sym("__xa_b_map-get"), g, vec![sym("quote"), string_to_symbol(k)]]);
        let rhs = (if mok.is_none() { rd } else { vec![sym("if"), mok, rd, None] });
        xa_mpat_alloc_fcache(tail(keys), g, mok, tail(gp), xa_avl_put(k, ck, fcache), cons(vec![ck, rhs], binds))
    }
}

/// Splits forward clauses/summaries/priors into chunks: `('rec-run rscls rsums rpris fwd-scls)` for >= 2 consecutive
/// top-level `(record ...)` arms, or `('one scl sum pri)` otherwise; returns chunks in reversed order.
pub fn xa_mpat_chunk_arms(scls: Val, sums: Val, pris: Val, r_scls: Val, r_sums: Val, r_pris: Val, acc: Val) -> Val {
    if scls.is_none() {
        xa_mpat_flush_run(r_scls, r_sums, r_pris, acc)
    } else if al_truthy(&(xa_mpat_rec_p(nth(0, head(scls))))) {
        xa_mpat_chunk_arms(tail(scls), (if sums.is_none() { None } else { tail(sums) }), (if pris.is_none() { None } else { tail(pris) }), cons(head(scls), r_scls), (if sums.is_none() { None } else { cons(head(sums), r_sums) }), (if pris.is_none() { None } else { cons(head(pris), r_pris) }), acc)
    } else {
        let acc1 = xa_mpat_flush_run(r_scls, r_sums, r_pris, acc);
        xa_mpat_chunk_arms(tail(scls), (if sums.is_none() { None } else { tail(sums) }), (if pris.is_none() { None } else { tail(pris) }), None, None, None, cons(
            vec![
                sym("one"),
                head(scls),
                (if sums.is_none() { None } else { head(sums) }),
                (if pris.is_none() { None } else { head(pris) })
            ],
            acc1
        ))
    }
}

/// Flushes an accumulated reversed record run onto `acc` (a 1-arm run stays `'one`, >= 2 becomes `'rec-run`).
pub fn xa_mpat_flush_run(r_scls: Val, r_sums: Val, r_pris: Val, acc: Val) -> Val {
    if r_scls.is_none() {
        acc
    } else if tail(r_scls).is_none() {
        cons(
            vec![
                sym("one"),
                head(r_scls),
                (if r_sums.is_none() { None } else { head(r_sums) }),
                (if r_pris.is_none() { None } else { head(r_pris) })
            ],
            acc
        )
    } else {
        cons(vec![sym("rec-run"), r_scls, r_sums, r_pris, reverse(r_scls)], acc)
    }
}

/// Compiles one consecutive record-arm run with one hoisted `mapp` test and one hoisted `map-get` per repeated key.
pub fn xa_mpat_compile_rec_run(ch: Val, g: Val, allow_adt: Val, stbl: Val, rinfo: Val, typed_p: Val, gid: Val, acc: Val) -> Val {
    let rscls = nth(1, ch);
    let rsums = nth(2, ch);
    let rpris = nth(3, ch);
    let st = xa_mpat_run_key_stats(nth(4, ch), true, None, None, None);
    let hkeys = xa_mpat_select_hoist(nth(2, st), nth(0, st), nth(1, st), 8, None);
    let known_rec = (!rinfo.is_none());
    let small_acc = (if (!al_truthy(&(known_rec))) { xa_mpat_small_expr_p(acc, 24) } else { None });
    let mgp = if (al_truthy(&(known_rec)) || al_truthy(&(small_acc))) {
        cons(None, gid)
    } else {
        xa_mac_gensym(gid)
    };
    let mok = head(mgp);
    let fc = xa_mpat_alloc_fcache(hkeys, g, mok, tail(mgp), None, None);
    let sm = (if mok.is_none() { true } else { mok });
    let inner = if al_truthy(&(typed_p)) {
        xa_mpat_typed_loop(rscls, rsums, rpris, g, allow_adt, stbl, rinfo, nth(0, fc), sm, nth(2, fc), acc)
    } else {
        xa_mpat_rich_loop(rscls, g, allow_adt, stbl, rinfo, nth(0, fc), sm, nth(2, fc), acc)
    };
    let wrapped = (if al_truthy(&(known_rec)) { xa_mpat_let_star_(nth(1, fc), head(inner)) } else { (if al_truthy(&(small_acc)) { vec![sym("if"), vec![sym("__xa_b_mapp"), g], xa_mpat_let_star_(nth(1, fc), head(inner)), acc] } else { vec![sym("let*"), cons(vec![mok, vec![sym("__xa_b_mapp"), g]], nth(1, fc)), head(inner)] }) });
    let _chk = xa_mac_sbx_chk(wrapped, stbl);
    cons(wrapped, tail(inner))
}

/// Compiles reversed arm chunks bottom-up, sharing `mapp` and repeated field probes across consecutive record arms.
pub fn xa_mpat_compile_chunks(rchunks: Val, g: Val, allow_adt: Val, stbl: Val, rinfo: Val, typed_p: Val, gid: Val, acc: Val) -> Val {
    if rchunks.is_none() {
        cons(acc, gid)
    } else {
        let ch = head(rchunks);
        let sm = (if (!rinfo.is_none()) { true } else { None });
        let mr = if al_eq(head(ch), sym("rec-run")) {
            xa_mpat_compile_rec_run(ch, g, allow_adt, stbl, rinfo, typed_p, gid, acc)
        } else {
            {
                let r1 = if al_truthy(&(typed_p)) {
                    xa_mpat_typed_arm(nth(1, ch), nth(2, ch), nth(3, ch), g, allow_adt, stbl, rinfo, None, sm, gid, acc)
                } else {
                    {
                        let scl = nth(1, ch);
                        let pat = nth(0, scl);
                        let body = xa_mac_mk_progn(nth(3, scl));
                        if al_truthy(&(xa_mpat_rich_p(pat))) {
                            xa_mpat_rich_arm(pat, nth(1, scl), nth(2, scl), body, acc, vec![g, None, allow_adt, stbl, rinfo, None, sm], gid)
                        } else {
                            xa_mac_match_clause_one(pat, nth(1, scl), nth(2, scl), body, g, allow_adt, stbl, gid, acc)
                        }
                    }
                };
                let _chk = xa_mac_sbx_chk(head(r1), stbl);
                r1
            }
        };
        xa_mpat_compile_chunks(tail(rchunks), g, allow_adt, stbl, rinfo, typed_p, tail(mr), head(mr))
    }
}

/// Summaries of every clause.
pub fn xa_mpat_summaries(scls: Val, allow_adt: Val, stbl: Val, acc: Val) -> Val {
    if scls.is_none() {
        reverse(acc)
    } else {
        xa_mpat_summaries(tail(scls), allow_adt, stbl, cons(xa_mpat_summary(head(head(scls)), allow_adt, stbl), acc))
    }
}

/// `(pat summary guarded-p synthetic-p)` per arm for the `__xa_mexh` marker.
pub fn xa_mpat_mexh_arms(scls: Val, sums: Val, synidx: Val, i: Val, acc: Val) -> Val {
    if scls.is_none() {
        reverse(acc)
    } else {
        xa_mpat_mexh_arms(tail(scls), tail(sums), synidx, (i + 1), cons(vec![head(head(scls)), head(sums), nth(1, head(scls)), (i == synidx)], acc))
    }
}

/// Index of a final synthetic arm, or -1; and the clauses with its head replaced by `_`.
pub fn xa_mpat_syn_split(scls: Val) -> Val {
    let n = xa_list_len(scls);
    if ((n > 0) && al_truthy(&(xa_mpat_syn_p(head(nth((n - 1), scls)))))) {
        cons((n - 1), xa_mpat_desyn_clauses(scls, None))
    } else {
        cons(-1, scls)
    }
}

/// Expands a typed or rich match (`kind` from `xa-mpat-match-kind`) over split clauses.
pub fn xa_mpat_expand_match(scrut: Val, scls0: Val, stbl0: Val, gid0: Val, kind: Val) -> Val {
    let ss = xa_mpat_syn_split(scls0);
    let scls = tail(ss);
    let _v = xa_mpat_validate_all(scls, stbl0);
    let view = xa_mpat_view_scls(scls, "dup", None);
    let adt = xa_mac_adt_detect(view, stbl0);
    let allow_adt = (if (!adt.is_none()) { true } else { xa_mac_has_any_adt_p(view, stbl0) });
    let _dup = xa_mac_check_clause_dups(view, allow_adt, stbl0);
    let gp = xa_mac_gensym(gid0);
    let g = head(gp);
    let srt = xa_mac_scrut_rawt(scrut, stbl0);
    let rinfo = xa_mpat_srt_rec(srt);
    let stbl = (if srt.is_none() { stbl0 } else { xa_avl_put(concat(" ?mvty:", g.to_string()), srt, stbl0) });
    if (kind == "rich") {
        let rchunks = xa_mpat_chunk_arms(scls, None, None, None, None, None, None);
        let cr = xa_mpat_compile_chunks(rchunks, g, allow_adt, stbl, rinfo, None, tail(gp), None);
        cons(vec![sym("let"), vec![vec![g, scrut]], head(cr)], tail(cr))
    } else {
        let sums = xa_mpat_summaries(scls, allow_adt, stbl, None);
        let pris = xa_mpat_priors(scls, sums, None, None);
        let rchunks = xa_mpat_chunk_arms(scls, sums, pris, None, None, None, None);
        let cr = xa_mpat_compile_chunks(rchunks, g, allow_adt, stbl, rinfo, true, tail(gp), vec![sym("__xa_b_error"), "Match failure"]);
        let mscls = xa_mpat_view_scls(scls, "mat", None);
        let info = xa_mpat_adt_info(xa_mpat_sum_datas(sums, None), mscls, sums, stbl, None);
        let spec = vec![sym("__xa_mexh"), g, xa_mpat_mexh_arms(scls, sums, head(ss), 0, None), info];
        cons(vec![sym("let"), vec![vec![g, scrut]], xa_mpat_mark(head(cr), spec)], tail(cr))
    }
}

/// Validates the record and type patterns of every clause.
pub fn xa_mpat_validate_all(scls: Val, stbl: Val) -> Val {
    if scls.is_none() {
        true
    } else {
        let _v = xa_mpat_validate_loop(vec![cons(head(head(scls)), None)], stbl);
        xa_mpat_validate_all(tail(scls), stbl)
    }
}

/// True for the name of one of the four binding forms (the frontend scan sets its macro-expansion flag for them).
pub fn xa_mpat_bform_name_p(s: Val) -> Val {
    xa_str_in(s, "if-some", "when-some", "if-match", "when-match")
}

/// True for a symbol usable as a binder: not `nil`, `t`, `_`, a keyword or empty.
pub fn xa_mpat_var_ok_p(x: Val) -> Val {
    if symbolp(x) {
        if (!x.is_none()) {
            if (!(al_eq(x, true))) {
                {
                    let s = x.to_string();
                    (
                        (s.len() > 0) &&
                        ((!(al_at(s, 0) == 58)) && (xa_str_in(string_downcase(s), "nil", "t", "_")).is_none())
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

/// True for a binding entry `(x e)` or `((x T) e)`.
pub fn xa_mpat_bnd_ok_p(b: Val) -> Val {
    if pairp(b) {
        if al_truthy(&(xa_proper_list_p(b))) {
            if (xa_list_len(b) == 2) {
                al_or(
                    xa_mpat_var_ok_p(head(b)),
                    || if pairp(head(b)) {
                        if al_truthy(&(xa_proper_list_p(head(b)))) {
                            (if (xa_list_len(head(b)) == 2) { xa_mpat_var_ok_p(head(head(b))) } else { None })
                        } else {
                            None
                        }
                    } else {
                        None
                    }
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
}

/// True when every entry of a binding list is well formed.
pub fn xa_mpat_bnds_ok_p(bs: Val) -> Val {
    if bs.is_none() {
        true
    } else if pairp(bs).is_none() {
        None
    } else if al_truthy(&(xa_mpat_bnd_ok_p(head(bs)))) {
        xa_mpat_bnds_ok_p(tail(bs))
    } else {
        None
    }
}

/// Normalizes the binding spec of `if-some` / `when-some` into a binding list, or raises the shape diagnostic.
pub fn xa_mpat_some_bnds(nm: Val, spec: Val) -> Val {
    if (pairp(spec) && symbolp(head(spec)) && al_truthy(&(xa_mpat_bnd_ok_p(spec)))) {
        vec![spec]
    } else if (pairp(spec) && pairp(head(spec)) && al_truthy(&(xa_mpat_bnds_ok_p(spec)))) {
        spec
    } else {
        panic!("{}", concat(nm, ": expected (var expr) or ((var expr) ...) with valid variable symbols"));
    }
}

/// Binder of entry `b` as written (`x` or `(x T)`) bound to `e` in a `let` binding.
pub fn xa_mpat_bnd_as(b: Val, e: Val) -> Val {
    vec![head(b), e]
}

/// `let` bindings of entries `bs` to gensyms `gs`: every binder reads its gensym through an `__xa_nn` (non-nil)
/// marker, which both the generic checker and Pass B's local inferencer type as the non-`nil` part.
pub fn xa_mpat_some_binds(bs: Val, gs: Val, acc: Val) -> Val {
    if bs.is_none() {
        reverse(acc)
    } else {
        xa_mpat_some_binds(tail(bs), tail(gs), cons(xa_mpat_bnd_as(head(bs), xa_mpat_mark(head(gs), vec![sym("__xa_nn")])), acc))
    }
}

/// The `let*` chain of gensyms: g1 = e1, gi = (if (null g{i-1}) nil (let (<b1..b{i-1}>) ei)).
pub fn xa_mpat_some_chain(bs: Val, gs: Val, done: Val, dgs: Val, acc: Val) -> Val {
    if bs.is_none() {
        reverse(acc)
    } else {
        let b = head(bs);
        let g = head(gs);
        let init = if done.is_none() {
            nth(1, b)
        } else {
            vec![
                sym("if"),
                vec![sym("__xa_b_null"), head(dgs)],
                None,
                vec![sym("let*"), xa_mpat_some_binds(reverse(done), reverse(dgs), None), nth(1, b)]
            ]
        };
        xa_mpat_some_chain(tail(bs), tail(gs), cons(b, done), cons(g, dgs), cons(vec![g, init], acc))
    }
}

/// Expands `if-some` (and `when-some` via `then`): one `else`, typed binders at every placement.
pub fn xa_mpat_if_some(nm: Val, spec: Val, then: Val, else_: Val, gid: Val) -> Val {
    let bs = xa_mpat_some_bnds(nm, spec);
    let gsr = xa_mpat_gensyms(xa_list_len(bs), gid, None);
    let gs = head(gsr);
    let chain = xa_mpat_some_chain(bs, gs, None, None, None);
    let last = nth((xa_list_len(gs) - 1), gs);
    cons(
        vec![
            sym("let*"),
            chain,
            vec![
                sym("if"),
                vec![sym("__xa_b_null"), last],
                else_,
                vec![sym("let*"), xa_mpat_some_binds(bs, gs, None), then]
            ]
        ],
        tail(gsr)
    )
}

/// Rewrites one of the four binding forms into core forms (`let*` / `if` / `match`); returns `(form . gid)`.
pub fn xa_mpat_binding_form(hn: Val, args: Val, gid: Val) -> Val {
    let n = xa_chk_plen(args, 0);
    if (hn == "if-some") {
        if (n < 2) {
            panic!("{}", "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols");
        } else if (n > 3) {
            panic!("{}", "if-some: expected at most 1 else expression");
        } else {
            xa_mpat_if_some("if-some", head(args), nth(1, args), (if (n == 3) { nth(2, args) } else { None }), gid)
        }
    } else if (hn == "when-some") {
        if (n < 2) {
            panic!("{}", "when-some: expected (var expr) or ((var expr) ...) with valid variable symbols");
        } else {
            xa_mpat_if_some("when-some", head(args), xa_mac_mk_progn(tail(args)), None, gid)
        }
    } else if (hn == "if-match") {
        if ((n < 3) || (n > 4)) {
            panic!("{}", "if-match: expected (if-match pattern expr then [else])");
        } else {
            cons(
                vec![
                    sym("match"),
                    nth(1, args),
                    vec![head(args), nth(2, args)],
                    vec![sym("__xa_msyn"), (if (n == 4) { nth(3, args) } else { None })]
                ],
                gid
            )
        }
    } else {
        if (n < 3) {
            panic!("{}", "when-match: expected (when-match pattern expr body ...)");
        } else {
            cons(
                vec![
                    sym("match"),
                    nth(1, args),
                    vec![head(args), xa_mac_mk_progn(tail(tail(args)))],
                    vec![sym("__xa_msyn"), None]
                ],
                gid
            )
        }
    }
}

/// True when a pattern holds a type or a record pattern (so it may carry slots).
pub fn xa_mpat_pslots_p(p: Val) -> Val {
    xa_mpat_rich_p(p)
}

/// Pushes record field items as `(item . "f")` frames, first item on top.
pub fn xa_mpat_push_items(ritems: Val, rem: Val) -> Val {
    if ritems.is_none() {
        rem
    } else {
        xa_mpat_push_items(tail(ritems), cons(cons(head(ritems), "f"), rem))
    }
}

/// Slot of one record field item: a default `("D" e)` (also pushing its binder sub-pattern in full mode), a pun
/// `("B" sym)` in full mode, or nil after pushing the field's sub-pattern; returns `(slot . stk)`.
pub fn xa_mpat_pslot_item(it: Val, rem: Val, full: Val) -> Val {
    if xa_proper_list_p(it).is_none() {
        cons(None, rem)
    } else if (xa_list_len(it) == 4) {
        cons(
            vec!["D", nth(3, it)],
            (if al_truthy(&(full)) { cons(cons(nth(2, it), "p"), rem) } else { rem })
        )
    } else if (xa_list_len(it) == 3) {
        cons(None, cons(cons(nth(2, it), "p"), rem))
    } else if (xa_list_len(it) == 2) {
        cons(None, cons(cons(nth(1, it), "p"), rem))
    } else if (al_truthy(&(full)) && (xa_list_len(it) == 1) && al_truthy(&(xa_rec_kw_name(head(it))))) {
        cons(
            vec![
                "B",
                string_to_symbol((&xa_rec_kw_name(head(it))[1..xa_rec_kw_name(head(it)).len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
            ],
            rem
        )
    } else {
        cons(None, rem)
    }
}

/// Explicit-stack pre-order collection of the type and default slots of a pattern; in `full` mode every maximal
/// record-and-type-free sub-pattern is a `("P" p)` slot (not descended) and every pun a `("B" sym)` slot.
pub fn xa_mpat_pslots_loop(stk: Val, acc: Val, full: Val) -> Val {
    if stk.is_none() {
        reverse(acc)
    } else {
        let top = head(stk);
        let rem = tail(stk);
        if (tail(top) == "f") {
            let r = xa_mpat_pslot_item(head(top), rem, full);
            xa_mpat_pslots_loop(tail(r), (if head(r).is_none() { acc } else { cons(head(r), acc) }), full)
        } else {
            let p = head(top);
            let hn = xa_mpat_hn(p);
            if (al_truthy(&(full)) && xa_mpat_rich_p(p).is_none()) {
                xa_mpat_pslots_loop(rem, cons(vec!["P", p], acc), full)
            } else if ((hn == "") || (hn == "quote") || (hn == "__xa_vec_lit") || xa_proper_list_p(p).is_none()) {
                xa_mpat_pslots_loop(rem, acc, full)
            } else if (hn == ":") {
                if (xa_list_len(p) == 3) {
                    xa_mpat_pslots_loop(cons(cons(nth(1, p), "p"), rem), cons(vec!["T", nth(2, p)], acc), full)
                } else {
                    xa_mpat_pslots_loop(rem, acc, full)
                }
            } else if (hn == "record") {
                xa_mpat_pslots_loop(xa_mpat_push_items(reverse(tail(p)), rem), acc, full)
            } else {
                xa_mpat_pslots_loop(xa_mpat_push_kids(reverse(tail(p)), "p", rem), acc, full)
            }
        }
    }
}

/// Type and default slots of a pattern, pre-order.
pub fn xa_mpat_pslots(p: Val) -> Val {
    xa_mpat_pslots_loop(vec![cons(p, "p")], None, None)
}

/// Full slots of a pattern (types, defaults, puns and maximal plain sub-patterns), pre-order.
pub fn xa_mpat_pslots_full(p: Val) -> Val {
    xa_mpat_pslots_loop(vec![cons(p, "p")], None, true)
}

/// Rebuilds a record field item, taking a new default (and its binder sub-pattern in full mode) or a pun slot in full
/// mode from `vals`, or rebuilding its sub-pattern; returns `(item . vals)`.
pub fn xa_mpat_pfill_item(it: Val, vals: Val, full: Val) -> Val {
    if xa_proper_list_p(it).is_none() {
        cons(it, vals)
    } else if (xa_list_len(it) == 4) {
        if al_truthy(&(full)) {
            let r = xa_mpat_pfill_eval(nth(2, it), tail(vals), None, full);
            cons(vec![nth(0, it), nth(1, it), head(r), head(vals)], tail(r))
        } else {
            cons(vec![nth(0, it), nth(1, it), nth(2, it), head(vals)], tail(vals))
        }
    } else if (xa_list_len(it) == 3) {
        let r = xa_mpat_pfill_eval(nth(2, it), vals, None, full);
        cons(vec![nth(0, it), nth(1, it), head(r)], tail(r))
    } else if (xa_list_len(it) == 2) {
        let r = xa_mpat_pfill_eval(nth(1, it), vals, None, full);
        cons(vec![nth(0, it), head(r)], tail(r))
    } else if (al_truthy(&(full)) && (xa_list_len(it) == 1) && al_truthy(&(xa_rec_kw_name(head(it))))) {
        cons(it, tail(vals))
    } else {
        cons(it, vals)
    }
}

/// Rebuilds record items in order; returns `(items . vals)`.
pub fn xa_mpat_pfill_items(items: Val, vals: Val, acc: Val, full: Val) -> Val {
    if items.is_none() {
        cons(reverse(acc), vals)
    } else {
        let r = xa_mpat_pfill_item(head(items), vals, full);
        xa_mpat_pfill_items(tail(items), tail(r), cons(head(r), acc), full)
    }
}

/// Explicit-stack pattern rebuild consuming new slot values in pre-order; returns `(pattern . vals)`.
pub fn xa_mpat_pfill_eval(p: Val, vals: Val, kstk: Val, full: Val) -> Val {
    let hn = xa_mpat_hn(p);
    if (al_truthy(&(full)) && xa_mpat_rich_p(p).is_none()) {
        xa_mpat_pfill_cont(head(vals), tail(vals), kstk, full)
    } else if ((hn == "") || (hn == "quote") || (hn == "__xa_vec_lit") || xa_proper_list_p(p).is_none()) {
        xa_mpat_pfill_cont(p, vals, kstk, full)
    } else if (hn == ":") {
        if (xa_list_len(p) == 3) {
            xa_mpat_pfill_eval(nth(1, p), tail(vals), cons(vec![":", head(p), head(vals)], kstk), full)
        } else {
            xa_mpat_pfill_cont(p, vals, kstk, full)
        }
    } else if (hn == "record") {
        let r = xa_mpat_pfill_items(tail(p), vals, None, full);
        xa_mpat_pfill_cont(cons(head(p), head(r)), tail(r), kstk, full)
    } else if tail(p).is_none() {
        xa_mpat_pfill_cont(p, vals, kstk, full)
    } else {
        xa_mpat_pfill_eval(nth(1, p), vals, cons(vec!["l", vec![head(p)], tail(tail(p))], kstk), full)
    }
}

/// Continuation of `xa-mpat-pfill-eval`.
pub fn xa_mpat_pfill_cont(val: Val, vals: Val, kstk: Val, full: Val) -> Val {
    if kstk.is_none() {
        cons(val, vals)
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        if (head(fr) == ":") {
            xa_mpat_pfill_cont(vec![nth(1, fr), val, nth(2, fr)], vals, rem, full)
        } else {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if pairp(todo) {
                xa_mpat_pfill_eval(head(todo), vals, cons(vec!["l", ndone, tail(todo)], rem), full)
            } else {
                xa_mpat_pfill_cont(reverse(ndone), vals, rem, full)
            }
        }
    }
}

/// Rebuilds pattern `p` with new slot values `vals` (same order as `xa-mpat-pslots`).
pub fn xa_mpat_pfill(p: Val, vals: Val) -> Val {
    head(xa_mpat_pfill_eval(p, vals, None, None))
}

/// Rebuilds pattern `p` with new full-slot values (same order as `xa-mpat-pslots-full`).
pub fn xa_mpat_pfill_full(p: Val, vals: Val) -> Val {
    head(xa_mpat_pfill_eval(p, vals, None, true))
}

/// Default expressions of a pattern's record fields (pre-order), for walkers that only need the expressions.
pub fn xa_mpat_dflt_exprs(p: Val) -> Val {
    if xa_mpat_pslots_p(p).is_none() {
        None
    } else {
        xa_mpat_dflt_exprs_loop(xa_mpat_pslots(p), None)
    }
}

/// Keeps the values of `("D" e)` slots.
pub fn xa_mpat_dflt_exprs_loop(slots: Val, acc: Val) -> Val {
    if slots.is_none() {
        reverse(acc)
    } else if (head(head(slots)) == "D") {
        xa_mpat_dflt_exprs_loop(tail(slots), cons(nth(1, head(slots)), acc))
    } else {
        xa_mpat_dflt_exprs_loop(tail(slots), acc)
    }
}

/// Values of slots, without their tags.
pub fn xa_mpat_slot_vals(slots: Val, acc: Val) -> Val {
    if slots.is_none() {
        reverse(acc)
    } else {
        xa_mpat_slot_vals(tail(slots), cons(nth(1, head(slots)), acc))
    }
}

/// Refined-alias marking for `xa-ref-desugar`: wraps the type of every type pattern that names a refined alias in
/// `(__xa_refined T)`, since refined aliases are erased to their base type before the checker sees the pattern.
pub fn xa_mpat_ref_mark_slots(slots: Val, rtab: Val, acc: Val) -> Val {
    if slots.is_none() {
        reverse(acc)
    } else {
        let s = head(slots);
        let v = nth(1, s);
        xa_mpat_ref_mark_slots(tail(slots), rtab, cons(
            if ((head(s) == "T") && al_truthy(&(xa_mpat_names_refined_p(vec![v], rtab)))) {
                vec![sym("__xa_refined"), v, format_sexp(v)]
            } else {
                v
            },
            acc
        ))
    }
}

/// True when a raw type mentions a refined alias name of `rtab` (outside quotes).
pub fn xa_mpat_names_refined_p(stk: Val, rtab: Val) -> Val {
    if stk.is_none() {
        None
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        (!((xa_avl_get(string_downcase(head(stk).to_string()), rtab)).is_none()))) {
        true
    } else if (pairp(head(stk)) && (xa_mpat_hn(head(stk)) == "quote")) {
        xa_mpat_names_refined_p(tail(stk), rtab)
    } else if pairp(head(stk)) {
        xa_mpat_names_refined_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), rtab)
    } else {
        xa_mpat_names_refined_p(tail(stk), rtab)
    }
}

/// Marks refined-alias pattern types in the clauses of every `match` in `forms` (explicit-stack tree rebuild).
pub fn xa_mpat_ref_mark_eval(e: Val, rtab: Val, kstk: Val) -> Val {
    if pairp(e).is_none() {
        xa_mpat_ref_mark_cont(e, rtab, kstk)
    } else if (xa_mpat_hn(e) == "quote") {
        xa_mpat_ref_mark_cont(e, rtab, kstk)
    } else if ((xa_mpat_hn(e) == "match") && pairp(tail(e)) && al_truthy(&(xa_proper_list_p(e)))) {
        xa_mpat_ref_mark_eval(cons(sym("__xa_mrm_match"), cons(nth(1, e), xa_mpat_ref_mark_cls(tail(tail(e)), rtab, None))), rtab, kstk)
    } else if (al_truthy(&(xa_str_in(xa_mpat_hn(e), "if-match", "when-match"))) &&
        pairp(tail(e)) &&
        al_truthy(&(xa_proper_list_p(e)))) {
        let p = nth(1, e);
        xa_mpat_ref_mark_eval(cons(
            if (xa_mpat_hn(e) == "if-match") {
                sym("__xa_mrm_if_match")
            } else {
                sym("__xa_mrm_when_match")
            },
            cons(
                if al_truthy(&(xa_mpat_pslots_p(p))) {
                    xa_mpat_pfill(p, xa_mpat_ref_mark_slots(xa_mpat_pslots(p), rtab, None))
                } else {
                    p
                },
                tail(tail(e))
            )
        ), rtab, kstk)
    } else {
        xa_mpat_ref_mark_eval(head(e), rtab, cons(vec![None, tail(e)], kstk))
    }
}

/// Continuation of `xa-mpat-ref-mark-eval`; restores the `match` head after its clauses were marked.
pub fn xa_mpat_ref_mark_cont(val: Val, rtab: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let ndone = cons(val, nth(0, fr));
        let todo = nth(1, fr);
        if pairp(todo) {
            xa_mpat_ref_mark_eval(head(todo), rtab, cons(vec![ndone, tail(todo)], tail(kstk)))
        } else {
            let r = xa_rev_prepend(ndone, todo);
            xa_mpat_ref_mark_cont(xa_mpat_ref_unsentinel(r), rtab, tail(kstk))
        }
    }
}

/// Restores the head a marking sentinel stands for.
pub fn xa_mpat_ref_unsentinel(r: Val) -> Val {
    if al_eq(head(r), sym("__xa_mrm_match")) {
        cons(sym("match"), tail(r))
    } else if al_eq(head(r), sym("__xa_mrm_if_match")) {
        cons(sym("if-match"), tail(r))
    } else if al_eq(head(r), sym("__xa_mrm_when_match")) {
        cons(sym("when-match"), tail(r))
    } else {
        r
    }
}

/// Marks the patterns of match clauses.
pub fn xa_mpat_ref_mark_cls(cls: Val, rtab: Val, acc: Val) -> Val {
    if pairp(cls).is_none() {
        xa_rev_prepend(acc, cls)
    } else if (pairp(head(cls)) && al_truthy(&(xa_mpat_pslots_p(head(head(cls)))))) {
        let p = head(head(cls));
        xa_mpat_ref_mark_cls(tail(cls), rtab, cons(
            cons(xa_mpat_pfill(p, xa_mpat_ref_mark_slots(xa_mpat_pslots(p), rtab, None)), tail(head(cls))),
            acc
        ))
    } else {
        xa_mpat_ref_mark_cls(tail(cls), rtab, cons(head(cls), acc))
    }
}

/// Entry point used by `xa-ref-desugar` when the unit declares refined aliases; aliases whose bodies mention a
/// refined alias (`(type PosRec (record (:x Pos)))`) count as refined too.
pub fn xa_mpat_ref_mark(forms: Val, rtab: Val) -> Val {
    if rtab.is_none() {
        forms
    } else {
        xa_mpat_ref_mark_eval(forms, xa_mpat_ref_closure(xa_mpat_alias_defs(forms, None, 0), rtab, 0), None)
    }
}

/// `(name . target)` of every plain or generic `(type Name Target)` / `(type (Name a ...) Target)` alias at top level
/// or in a module body.
pub fn xa_mpat_alias_defs(stk: Val, acc: Val, n: Val) -> Val {
    if (stk.is_none() || (n > 1000000)) {
        acc
    } else {
        let f = head(stk);
        if (pairp(f) &&
            (xa_mpat_hn(f) == "type") &&
            pairp(tail(f)) &&
            pairp(tail(tail(f))) &&
            al_truthy(&({
                let nm = xa_def_hdr_name(nth(1, f));
                (symbolp(nm) && (!nm.is_none()))
            }))) {
            xa_mpat_alias_defs(tail(stk), cons(cons(string_downcase((xa_def_hdr_name(nth(1, f))).to_string()), nth(2, f)), acc), (n + 1))
        } else if (pairp(f) && (xa_mpat_hn(f) == "module") && al_truthy(&(xa_proper_list_p(f)))) {
            xa_mpat_alias_defs(xa_append_fast(tail(f), tail(stk)), acc, (n + 1))
        } else {
            xa_mpat_alias_defs(tail(stk), acc, (n + 1))
        }
    }
}

/// Fixpoint: adds every alias whose target mentions a refined name until nothing changes.
pub fn xa_mpat_ref_closure(defs: Val, rtab: Val, n: Val) -> Val {
    let r = xa_mpat_ref_closure_step(defs, rtab, None);
    if (tail(r).is_none() || (n > 256)) {
        head(r)
    } else {
        xa_mpat_ref_closure(defs, head(r), (n + 1))
    }
}

/// One closure pass; returns `(rtab . changed-p)`.
pub fn xa_mpat_ref_closure_step(defs: Val, rtab: Val, changed: Val) -> Val {
    if defs.is_none() {
        cons(rtab, changed)
    } else if ((xa_avl_get(head(head(defs)), rtab)).is_none() &&
        al_truthy(&(xa_mpat_names_refined_p(vec![tail(head(defs))], rtab)))) {
        xa_mpat_ref_closure_step(tail(defs), xa_avl_put(head(head(defs)), true, rtab), true)
    } else {
        xa_mpat_ref_closure_step(tail(defs), rtab, changed)
    }
}

