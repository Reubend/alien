// [Alien pure view (rust) | 114 fns, 0 structs | 10 effectful]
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

/// Unique sentinel marking pending Phase 2 record defaults inside a Phase 1 lenv prefix.
pub fn xae_t18_dflt_tag() -> Val {
    None
}

/// True when `pat` is a `(record ...)` pattern form.
pub fn xae_t18_rec_pat_p(pat: Val) -> bool {
    (
        pairp(pat) &&
        (
            symbolp(head(pat)) &&
            ((!head(pat).is_none()) && (string_downcase(head(pat).to_string()) == "record"))
        )
    )
}

/// True when `pat` is a `(: ...)` type pattern form.
pub fn xae_t18_ty_pat_p(pat: Val) -> bool {
    (
        pairp(pat) &&
        (
            symbolp(head(pat)) &&
            ((!head(pat).is_none()) && (string_downcase(head(pat).to_string()) == ":"))
        )
    )
}

/// True when `x` is a valid non-nil, non-t, non-`_`, non-keyword variable symbol for binding forms.
pub fn xae_t18_valid_var_sym_p(x: Val) -> bool {
    if (x.is_none() || al_eq(x, true) || (!symbolp(x))) {
        None
    } else {
        let s = string_downcase(x.to_string());
        ((!(s == "nil")) && ((!(s == "t")) && ((!(s == "_")) && (!al_truthy(&(xae_t15_kw_sym_p(s)))))))
    }
}

/// True when `x` is the symbol `t` or `nil` (returns "t", "nil", or nil).
// local
fn xae_t18_bool_lit_name(x: Val) -> Val {
    if x.is_none() {
        "nil"
    } else if al_eq(x, true) {
        "t"
    } else if symbolp(x) {
        let s = string_downcase(x.to_string());
        if (s == "nil") {
            "nil"
        } else if (s == "t") {
            "t"
        } else {
            None
        }
    } else {
        None
    }
}

/// Validates the binder slot of `(:k :opt x dflt)`, rejecting t/nil (pun diagnostic) and refutable patterns.
// local
fn xae_t18_chk_dflt_binder(fp: Val, k: Val, x: Val, allow_adt: Val, dvar_p: Val) -> bool {
    let bl = xae_t18_bool_lit_name(x);
    if (!bl.is_none()) {
        xae_raise(concat("Match error: record pattern pun ", xae_format_sexp(fp), " cannot bind ", bl, "; write (", xae_format_sexp(k), " name)"))
    } else if (!symbolp(x)) {
        xae_raise(concat("Match error: record pattern default for ", xae_format_sexp(k), " needs a binder or _ (a refutable pattern cannot follow a default)"))
    } else if al_truthy(&({
        let low = string_downcase(x.to_string());
        (if (!(low == "_")) { dvar_p(low) } else { None })
    })) {
        xae_raise(concat("Match error: record pattern default for ", string_downcase(k.to_string()), " needs a binder or _ (a variant is not a binder)"))
    } else {
        true
    }
}

/// Raises the canonical malformed record field pattern diagnostic for `fp`.
// local
fn xae_t18_bad_fpat(fp: Val) -> Val {
    xae_raise(concat("Match error: malformed record field pattern ", xae_format_sexp(fp), ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"))
}

/// True when `x` is the keyword symbol `:opt` (case-insensitive).
// local
fn xae_t18_opt_kw_p(x: Val) -> bool {
    (symbolp(x) && ((!x.is_none()) && (string_downcase(x.to_string()) == ":opt")))
}

/// Parses one record field pattern into `#(klow ksym mode subpat dflt fp)` with exact Section 6 diagnostics.
// local
fn xae_t18_parse_fpat(fp: Val, seen: Val, in_or: bool, allow_adt: bool, dvar_p: Val) -> Val {
    let n = (if pairp(fp) { xae_proper_list_len_loop(fp, 0) } else { -1 });
    if ((n < 1) || (n > 4)) {
        xae_t18_bad_fpat(fp)
    } else {
        let k = head(fp);
        let klow = (if (symbolp(k) && (!k.is_none())) { string_downcase(k.to_string()) } else { "" });
        if (!al_truthy(&(xae_t15_kw_sym_p(klow)))) {
            xae_raise(concat("Match error: record pattern key must be a keyword symbol, got ", xae_format_sexp(k)))
        } else if seen.contains_key(klow) {
            xae_raise(concat("Match error: duplicate record pattern key ", xae_format_sexp(k)))
        } else if (n == 1) {
            let ks = k.to_string();
            let bstr = (&ks[1..ks.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let blow = string_downcase(bstr);
            if ((blow == "t") || (blow == "nil")) {
                xae_raise(concat("Match error: record pattern pun ", xae_format_sexp(fp), " cannot bind ", blow, "; write (", xae_format_sexp(k), " name)"))
            } else if ((!(blow == "_")) && al_truthy(&(dvar_p(blow)))) {
                xae_raise(concat("Match error: record pattern pun (", klow, ") names a variant; write (", klow, " name)"))
            } else {
                vec![klow, string_to_symbol(klow), sym("pun"), string_to_symbol(bstr), None, fp]
            }
        } else if (n == 2) {
            if al_truthy(&(xae_t18_opt_kw_p(head(tail(fp))))) {
                xae_t18_bad_fpat(fp)
            } else {
                vec![klow, string_to_symbol(klow), sym("req"), head(tail(fp)), None, fp]
            }
        } else if (n == 3) {
            if (!al_truthy(&(xae_t18_opt_kw_p(head(tail(fp)))))) {
                xae_t18_bad_fpat(fp)
            } else {
                vec![klow, string_to_symbol(klow), sym("opt"), nth(2, fp), None, fp]
            }
        } else {
            if (!al_truthy(&(xae_t18_opt_kw_p(head(tail(fp)))))) {
                xae_t18_bad_fpat(fp)
            } else if al_truthy(&(in_or)) {
                xae_raise("Match error: record pattern defaults are not allowed inside an or pattern")
            } else {
                xae_t18_chk_dflt_binder(fp, k, nth(2, fp), allow_adt, dvar_p);
                vec![klow, string_to_symbol(klow), sym("dflt"), nth(2, fp), nth(3, fp), fp]
            }
        }
    }
}

/// Walks `(cdr pat)` of a `(record ...)` pattern into `#(closed fields)` in written order.
// local
fn xae_t18_parse_rec_loop(xs: Val, seen: Val, acc: Val, in_or: bool, allow_adt: bool, dvar_p: Val) -> Val {
    if xs.is_none() {
        vec![true, reverse(acc)]
    } else {
        let el = head(xs);
        let rest = tail(xs);
        if (symbolp(el) && (!el.is_none()) && (string_downcase(el.to_string()) == "&open")) {
            if rest.is_none() {
                vec![None, reverse(acc)]
            } else {
                xae_raise("Match error: &open must end a record pattern")
            }
        } else {
            let fld = xae_t18_parse_fpat(el, seen, in_or, allow_adt, dvar_p);
            xae_t18_parse_rec_loop(rest, map_put(seen, al_at(fld, 0), true), cons(fld, acc), in_or, allow_adt, dvar_p)
        }
    }
}

/// Validates and parses `(record fpat ... [&open])` into `#(closed fields)`.
pub fn xae_t18_parse_rec_pat(pat: Val, in_or: bool, allow_adt: bool, dvar_p: Val) -> Val {
    if (!al_truthy(&(xae_proper_list_p(tail(pat))))) {
        xae_raise("match: invalid pattern list")
    } else {
        xae_t18_parse_rec_loop(tail(pat), HashMap::new(), None, in_or, allow_adt, dvar_p)
    }
}

/// Validates and parses `(: p T)` into `(p . T)`, raising the exact Section 6 diagnostic if malformed.
pub fn xae_t18_parse_ty_pat(pat: Val) -> Val {
    if (pairp(pat) &&
        al_truthy(&(xae_proper_list_p(tail(pat)))) &&
        (xae_proper_list_len_loop(tail(pat), 0) == 2)) {
        cons(head(tail(pat)), nth(2, pat))
    } else {
        xae_raise(concat("Match error: type pattern expects (: pattern type), got ", xae_format_sexp(pat)))
    }
}

/// Extracts the active generic type-parameter map from an evaluator lexical environment, or an empty map.
pub fn xae_t18_lenv_tpset(lenv: Val) -> Val {
    let hit = xae_lenv_find(sym("__xa_tscope"), lenv);
    if (pairp(hit) && pairp(tail(hit))) {
        head(tail(hit))
    } else {
        HashMap::new()
    }
}

/// Evaluates a builtin leaf type name against `val`, returning `(ok . bool)` or `'unknown` if not a builtin leaf.
// local
fn xae_t18_leaf_test(s: String, val: Val) -> Val {
    if ((s == "i64") || (s == "fixnum")) {
        cons(
            sym("ok"),
            (if numberp(val) { (if (!f64p(val)) { xae_fix61p(val) } else { None }) } else { None })
        )
    } else if ((s == "int") || (s == "integer")) {
        cons(sym("ok"), (numberp(val) && (!f64p(val))))
    } else if ((s == "num") || (s == "number")) {
        cons(sym("ok"), (numberp(val) || f64p(val)))
    } else if ((s == "f64") || (s == "float")) {
        cons(sym("ok"), f64p(val))
    } else if ((s == "str") || (s == "string")) {
        cons(sym("ok"), stringp(val))
    } else if ((s == "sym") || (s == "symbol")) {
        cons(sym("ok"), (symbolp(val) && (!val.is_none())))
    } else if ((s == "bool") || (s == "boolean")) {
        cons(sym("ok"), (al_eq(val, true) || val.is_none()))
    } else if (s == "nil") {
        cons(sym("ok"), val.is_none())
    } else if (s == "any") {
        cons(sym("ok"), true)
    } else if (s == "list") {
        cons(sym("ok"), (val.is_none() || pairp(val)))
    } else if (s == "pair") {
        cons(sym("ok"), pairp(val))
    } else if ((s == "vec") || (s == "vector") || (s == "tuple")) {
        cons(sym("ok"), xae_vecp(val))
    } else if (s == "pvec") {
        cons(sym("ok"), (if al_truthy(&(xae_plain_vec_p(val))) { pvecp(val) } else { None }))
    } else if (s == "map") {
        cons(sym("ok"), xae_mapp(val))
    } else if (s == "strbuf") {
        cons(sym("ok"), strbufp(val))
    } else if (s == "slice") {
        cons(sym("ok"), slicep(val))
    } else if ((s == "fn") || (s == "function")) {
        cons(
            sym("ok"),
            (if al_truthy(&(functionp(val))) { (!al_truthy(&(xae_futurep(val)))) } else { None })
        )
    } else if (s == "pid") {
        cons(sym("ok"), pidp(val))
    } else if (s == "future") {
        cons(sym("ok"), xae_futurep(val))
    } else if (s == "i64-vec") {
        cons(sym("ok"), i64_vecp(val))
    } else if (s == "f64-vec") {
        cons(sym("ok"), f64_vecp(val))
    } else if (s == "f32-vec") {
        cons(sym("ok"), f32_vecp(val))
    } else if (s == "i32-vec") {
        cons(sym("ok"), i32_vecp(val))
    } else if (s == "u8-vec") {
        cons(sym("ok"), u8_vecp(val))
    } else {
        sym("unknown")
    }
}

/// True when `s` is a testable builtin leaf type name.
// local
fn xae_t18_builtin_leaf_p(s: String) -> bool {
    pairp(xae_t18_leaf_test(s, None))
}

/// Tests `val` against a nominal struct, newtype, or ADT name in `smap`, returning `(ok . bool)` or `'unknown`.
// local
fn xae_t18_nominal_test(nm: Val, val: Val, smap: Val) -> Val {
    let st = xae_struct_lookup(nm, smap);
    if (!st.is_none()) {
        cons(sym("ok"), (!((xae_pattern_payload(val, head(st), al_wrap((tail(st) + 1)), smap)).is_none())))
    } else {
        let low = string_downcase(nm.to_string());
        let dt = smap.get(string_to_symbol(concat("__dtype:", low)));
        if al_truthy(&(xae_t21a_is_newtype_p(low, smap))) {
            cons(sym("ok"), xae_t21a_type_pat_test(low, val, smap))
        } else if dt.is_none() {
            sym("unknown")
        } else {
            cons(
                sym("ok"),
                if al_truthy(&(xae_plain_vec_p(val))) {
                    if (val.len() >= 1) {
                        {
                            let tg = al_at(val, 0);
                            if numberp(tg) {
                                if (!f64p(tg)) {
                                    if al_truthy(&(xae_fix61p(tg))) {
                                        ((tg >= head(dt)) && (tg < al_wrap((head(dt) + tail(dt)))))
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
                    } else {
                        None
                    }
                } else {
                    None
                }
            )
        }
    }
}

/// Tests every field of a parsed record type against map value `val` using strict T18 field tests.
// local
fn xae_t18_rectype_fields_test(fields: Val, val: Val, smap: Val, tpset: Val, present_cnt: i64) -> Val {
    if fields.is_none() {
        (true, present_cnt)
    } else {
        let f = head(fields);
        let ksym = string_to_symbol(al_at(f, 0));
        let optp = al_at(f, 1);
        let ft = al_at(f, 2);
        let fv = val.get(ksym);
        let pres = (if al_truthy(&(fv)) { true } else { val.contains_key(ksym) });
        if ((!al_truthy(&(optp))) && (!al_truthy(&(pres)))) {
            (None, 0)
        } else if (!al_truthy(&(pres))) {
            xae_t18_rectype_fields_test(tail(fields), val, smap, tpset, present_cnt)
        } else if (!(al_truthy(&(xae_t18_type_test_p(ft, fv, smap, tpset))))) {
            (None, 0)
        } else {
            xae_t18_rectype_fields_test(tail(fields), val, smap, tpset, al_wrap((present_cnt + 1)))
        }
    }
}

/// Tests an `(or T1 ...)` type pattern member list against `val`.
// local
fn xae_t18_or_type_test(ts: Val, val: Val, smap: Val, tpset: Val) -> bool {
    if ts.is_none() {
        None
    } else if al_truthy(&(xae_t18_type_test_p(head(ts), val, smap, tpset))) {
        true
    } else {
        xae_t18_or_type_test(tail(ts), val, smap, tpset)
    }
}

/// Tests a compound expanded type `(hs ...)` against `val` per Contract Section 3.
// local
fn xae_t18_compound_type_test(ty: Val, raw_ty: Val, val: Val, smap: Val, tpset: Val) -> bool {
    let hd = head(ty);
    let args = tail(ty);
    let hs = string_downcase(hd.to_string());
    let n = xae_proper_list_len_loop(args, 0);
    if (n < 0) {
        xae_raise(concat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty)))
    } else if ((hs == "quote") && (n == 1)) {
        let qv = head(args);
        if (symbolp(qv) && (!qv.is_none()) && (!(al_eq(qv, true))) && (qv.to_string().len() > 0)) {
            al_eq(val, qv)
        } else {
            xae_raise(concat("Type error: invalid quoted type '", xae_format_sexp(qv), ", expected a symbol literal"))
        }
    } else if ((hs == "?") && (n == 1)) {
        (if val.is_none() { true } else { xae_t18_type_test_p(head(args), val, smap, tpset) })
    } else if ((hs == "or") && (n >= 1)) {
        xae_t18_or_type_test(args, val, smap, tpset)
    } else if al_truthy(&(xae_t15_record_head_p(hs))) {
        if (!al_truthy(&(xae_mapp(val)))) {
            None
        } else {
            let rec = xae_t15_parse_record(ty);
            let bv = (if al_truthy(&(xae_nan_map_p(val))) { xae_nan_map_base(val) } else { val });
            let (ok, pcnt) = xae_t18_rectype_fields_test(al_at(rec, 1), bv, smap, tpset, 0);
            if al_truthy(&(ok)) {
                ((!(al_truthy(&(al_at(rec, 0))))) || (xae_map_len_val(val) == pcnt))
            } else {
                None
            }
        }
    } else if ((hs == "struct") && (n == 1) && symbolp(head(args))) {
        xae_t18_type_test_p(head(args), val, smap, tpset)
    } else if ((hs == "list") && (n == 1)) {
        (val.is_none() || pairp(val))
    } else if ((hs == "pair") && (n == 2)) {
        pairp(val)
    } else if (((hs == "vec") || (hs == "vector")) && ((n == 1) || (n == 2))) {
        xae_vecp(val)
    } else if ((hs == "tuple") && (n >= 1)) {
        xae_vecp(val)
    } else if ((hs == "pvec") && (n == 1)) {
        (if al_truthy(&(xae_plain_vec_p(val))) { pvecp(val) } else { None })
    } else if ((hs == "map") && (n == 2)) {
        xae_mapp(val)
    } else if (((hs == "fn") || (hs == "function")) && ((n == 2) || (n == 3))) {
        (if al_truthy(&(functionp(val))) { (!al_truthy(&(xae_futurep(val)))) } else { None })
    } else if ((hs == "pid") && (n == 1)) {
        pidp(val)
    } else if ((hs == "future") && (n == 1)) {
        xae_futurep(val)
    } else if ((hs == "i64-vec") && (n == 1)) {
        i64_vecp(val)
    } else if ((hs == "f64-vec") && (n == 1)) {
        f64_vecp(val)
    } else if ((hs == "f32-vec") && (n == 1)) {
        f32_vecp(val)
    } else if ((hs == "i32-vec") && (n == 1)) {
        i32_vecp(val)
    } else if ((hs == "u8-vec") && (n == 1)) {
        u8_vecp(val)
    } else if ((hs == "dyn") && (n == 1)) {
        let sp = xae_t18b_try_parse_dyn_spec(head(args));
        xae_raise(concat("Match error: type pattern cannot test (dyn ", (if sp.is_none() { xae_format_sexp(head(args)) } else { al_at(sp, 0) }), "); call a trait method instead"))
    } else if al_truthy(&(xae_t12_refine_p(ty, smap, tpset))) {
        xae_t18_type_test_p(head(ty), val, smap, tpset)
    } else {
        let nr = xae_t18_nominal_test(hd, val, smap);
        if pairp(nr) {
            tail(nr)
        } else {
            xae_raise(concat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty)))
        }
    }
}

/// Evaluates runtime type test `test(T, val)` for `(: p T)` after expanding type aliases.
pub fn xae_t18_type_test_p(raw_ty: Val, val: Val, smap: Val, tpset: Val) -> bool {
    let ty = xae_expand_type(raw_ty, smap, tpset, HashMap::new(), HashMap::new());
    if ty.is_none() {
        val.is_none()
    } else if symbolp(ty) {
        let low = string_downcase(ty.to_string());
        if tpset.contains_key(low) {
            xae_raise(concat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty)))
        } else {
            let lr = xae_t18_leaf_test(low, val);
            if pairp(lr) {
                tail(lr)
            } else {
                let nr = xae_t18_nominal_test(ty, val, smap);
                if pairp(nr) {
                    tail(nr)
                } else {
                    xae_raise(concat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty)))
                }
            }
        }
    } else if (pairp(ty) && symbolp(head(ty)) && (!head(ty).is_none())) {
        xae_t18_compound_type_test(ty, raw_ty, val, smap, tpset)
    } else {
        xae_raise(concat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty)))
    }
}

/// Validates every field type of a parsed record type using `chk-fn`.
// local
fn xae_t18_chk_rec_ftypes(fields: Val, chk_fn: Val) -> bool {
    if fields.is_none() {
        true
    } else {
        chk_fn(al_at(head(fields), 2));
        xae_t18_chk_rec_ftypes(tail(fields), chk_fn)
    }
}

/// Validates every member of a type list using `chk-fn`.
// local
fn xae_t18_chk_ty_list(ts: Val, chk_fn: Val) -> bool {
    if ts.is_none() {
        true
    } else {
        chk_fn(head(ts));
        xae_t18_chk_ty_list(tail(ts), chk_fn)
    }
}

/// Validates a compound expanded type is testable, parameterized by nominal-exists predicate and recursive checker.
// local
fn xae_t18_chk_compound_ty(ty: Val, raw_ty: Val, nom_p: Val, refine_p: Val, rec_chk: Val) -> bool {
    let hd = head(ty);
    let args = tail(ty);
    let hs = string_downcase(hd.to_string());
    let n = xae_proper_list_len_loop(args, 0);
    if (n < 0) {
        xae_raise(concat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty)))
    } else if ((hs == "quote") && (n == 1)) {
        let qv = head(args);
        if (symbolp(qv) && (!qv.is_none()) && (!(al_eq(qv, true))) && (qv.to_string().len() > 0)) {
            true
        } else {
            xae_raise(concat("Type error: invalid quoted type '", xae_format_sexp(qv), ", expected a symbol literal"))
        }
    } else if ((hs == "?") && (n == 1)) {
        rec_chk(head(args))
    } else if ((hs == "or") && (n >= 1)) {
        xae_t18_chk_ty_list(args, rec_chk)
    } else if al_truthy(&(xae_t15_record_head_p(hs))) {
        xae_t18_chk_rec_ftypes(al_at(xae_t15_parse_record(ty), 1), rec_chk)
    } else if ((hs == "struct") && (n == 1) && symbolp(head(args))) {
        rec_chk(head(args))
    } else if (((hs == "list") && (n == 1)) ||
        ((hs == "pair") && (n == 2)) ||
        (((hs == "vec") || (hs == "vector")) && ((n == 1) || (n == 2))) ||
        ((hs == "tuple") && (n >= 1)) ||
        ((hs == "pvec") && (n == 1)) ||
        ((hs == "map") && (n == 2)) ||
        (((hs == "fn") || (hs == "function")) && ((n == 2) || (n == 3))) ||
        ((hs == "pid") && (n == 1)) ||
        ((hs == "future") && (n == 1)) ||
        (((hs == "i64-vec") ||
                (hs == "f64-vec") ||
                (hs == "f32-vec") ||
                (hs == "i32-vec") ||
                (hs == "u8-vec")) &&
            (n == 1))) {
        true
    } else if ((hs == "dyn") && (n == 1)) {
        let sp = xae_t18b_try_parse_dyn_spec(head(args));
        xae_raise(concat("Match error: type pattern cannot test (dyn ", (if sp.is_none() { xae_format_sexp(head(args)) } else { al_at(sp, 0) }), "); call a trait method instead"))
    } else if al_truthy(&(refine_p(ty))) {
        rec_chk(head(ty))
    } else if al_truthy(&(nom_p(hs))) {
        true
    } else {
        xae_raise(concat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty)))
    }
}

/// Validates at runtime that `raw-ty` in `(: p T)` is a testable type (even when an arm is not reached).
pub fn xae_t18_rt_type_valid_p(raw_ty: Val, smap: Val, tpset: Val) -> bool {
    let ty = xae_expand_type(raw_ty, smap, tpset, HashMap::new(), HashMap::new());
    if ty.is_none() {
        true
    } else if symbolp(ty) {
        let low = string_downcase(ty.to_string());
        if tpset.contains_key(low) {
            xae_raise(concat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty)))
        } else if al_truthy(&(xae_t18_builtin_leaf_p(low))) {
            true
        } else if ((!((xae_struct_lookup(ty, smap)).is_none())) ||
            al_truthy(&(xae_t21a_is_newtype_p(low, smap))) ||
            (!((smap.get(string_to_symbol(concat("__dtype:", low)))).is_none()))) {
            true
        } else {
            xae_raise(concat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty)))
        }
    } else if (pairp(ty) && symbolp(head(ty)) && (!head(ty).is_none())) {
        xae_t18_chk_compound_ty(ty, raw_ty, (|hs| {
            if (!((xae_struct_lookup(string_to_symbol(hs), smap)).is_none())) {
                true
            } else {
                al_or(
                    xae_t21a_is_newtype_p(hs, smap),
                    || (!((smap.get(string_to_symbol(concat("__dtype:", hs)))).is_none()))
                )
            }
        }), (|x| {
            xae_t12_refine_p(x, smap, tpset)
        }), (|sub| {
            xae_t18_rt_type_valid_p(sub, smap, tpset)
        }))
    } else {
        xae_raise(concat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty)))
    }
}

/// Static-audit counterpart checking that `raw-ty` in `(: p T)` is testable using `tbl` and enclosing `fntps`.
pub fn xae_t18_smv_type_valid_p(raw_ty: Val, tbl: Val, fntps: Val) -> bool {
    let smap = al_map_get_or(tbl, " smap", HashMap::new());
    let sub = xae_smv_id_sub(map_keys(fntps), HashMap::new());
    let ty0 = xae_smv_expand_type(raw_ty, sub, tbl);
    let ty = if ((ty0 == raw_ty) && (smap.len() > 0)) {
        xae_expand_type(raw_ty, smap, fntps, HashMap::new(), HashMap::new())
    } else {
        ty0
    };
    if ty.is_none() {
        true
    } else if symbolp(ty) {
        let low = string_downcase(ty.to_string());
        if fntps.contains_key(low) {
            xae_raise(concat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty)))
        } else if al_truthy(&(xae_t18_builtin_leaf_p(low))) {
            true
        } else if ((!((tbl.get(concat("s:", low))).is_none())) ||
            (!((tbl.get(concat("d:", low))).is_none())) ||
            (!((xae_struct_lookup(ty, smap)).is_none())) ||
            al_truthy(&(xae_t21a_is_newtype_p(low, smap))) ||
            (!((smap.get(string_to_symbol(concat("__dtype:", low)))).is_none()))) {
            true
        } else {
            xae_raise(concat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty)))
        }
    } else if (pairp(ty) && symbolp(head(ty)) && (!head(ty).is_none())) {
        xae_t18_chk_compound_ty(ty, raw_ty, (|hs| {
            if (!((tbl.get(concat("s:", hs))).is_none())) {
                true
            } else {
                if (!((tbl.get(concat("d:", hs))).is_none())) {
                    true
                } else {
                    if (!((xae_struct_lookup(string_to_symbol(hs), smap)).is_none())) {
                        true
                    } else {
                        al_or(
                            xae_t21a_is_newtype_p(hs, smap),
                            || (!((smap.get(string_to_symbol(concat("__dtype:", hs)))).is_none()))
                        )
                    }
                }
            }
        }), (|x| {
            (if (smap.len() > 0) { xae_t12_refine_p(x, smap, fntps) } else { None })
        }), (|subt| {
            xae_t18_smv_type_valid_p(subt, tbl, fntps)
        }))
    } else {
        xae_raise(concat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty)))
    }
}

/// Matches parsed record fields left-to-right in Phase 1 against host map `bv` (total key count `mlen`), deferring absent defaults into `lenv`.
// local
fn xae_t18_match_rec_fields(fields: Val, bv: Val, mlen: i64, lenv: Val, genv: Val, pcnt: i64, closed: bool) -> Val {
    if fields.is_none() {
        if (al_truthy(&(closed)) && (!(mlen == pcnt))) {
            None
        } else {
            cons(true, lenv)
        }
    } else {
        let f = head(fields);
        let ksym = al_at(f, 1);
        let mode = al_at(f, 2);
        let sub = al_at(f, 3);
        let dflt = al_at(f, 4);
        let rv = bv.get(ksym);
        let pres = (if al_truthy(&(rv)) { true } else { bv.contains_key(ksym) });
        let np = (if al_truthy(&(pres)) { al_wrap((pcnt + 1)) } else { pcnt });
        if al_eq(mode, sym("pun")) {
            if (!al_truthy(&(pres))) {
                None
            } else {
                let nl = (if al_eq(sub, sym("_")) { lenv } else { cons(cons(sub, rv), lenv) });
                xae_t18_match_rec_fields(tail(fields), bv, mlen, nl, genv, np, closed)
            }
        } else if al_eq(mode, sym("req")) {
            if (!al_truthy(&(pres))) {
                None
            } else {
                let r1 = xae_match_pat(sub, rv, lenv, genv);
                if r1.is_none() {
                    None
                } else {
                    xae_t18_match_rec_fields(tail(fields), bv, mlen, tail(r1), genv, np, closed)
                }
            }
        } else if al_eq(mode, sym("opt")) {
            let r1 = xae_match_pat(sub, (if al_truthy(&(pres)) { rv } else { None }), lenv, genv);
            if r1.is_none() {
                None
            } else {
                xae_t18_match_rec_fields(tail(fields), bv, mlen, tail(r1), genv, np, closed)
            }
        } else {
            if al_truthy(&(pres)) {
                let nl = (if al_eq(sub, sym("_")) { lenv } else { cons(cons(sub, rv), lenv) });
                xae_t18_match_rec_fields(tail(fields), bv, mlen, nl, genv, np, closed)
            } else {
                let nl = cons(cons(xae_t18_dflt_tag, cons(sub, dflt)), lenv);
                xae_t18_match_rec_fields(tail(fields), bv, mlen, nl, genv, np, closed)
            }
        }
    }
}

/// Phase 1 match handler for `(record fpat ... [&open])`.
pub fn xae_t18_match_record(pat: Val, val: Val, lenv: Val, genv: Val) -> Val {
    let smap = xae_genv_structs(genv);
    let rec = xae_t18_parse_rec_pat(pat, None, true, (|low| {
        (!((xae_dvar_lookup(string_to_symbol(low), smap)).is_none()))
    }));
    if (!al_truthy(&(xae_mapp(val)))) {
        None
    } else {
        let bv = (if al_truthy(&(xae_nan_map_p(val))) { xae_nan_map_base(val) } else { val });
        xae_t18_match_rec_fields(al_at(rec, 1), bv, xae_map_len_val(val), lenv, genv, 0, al_at(rec, 0))
    }
}

/// Phase 1 match handler for `(: p T)`.
pub fn xae_t18_match_type(pat: Val, val: Val, lenv: Val, genv: Val) -> Val {
    let pr = xae_t18_parse_ty_pat(pat);
    let sub = head(pr);
    let raw_ty = tail(pr);
    let smap = xae_genv_structs(genv);
    let tpset = xae_t18_lenv_tpset(lenv);
    if al_truthy(&(xae_t18_type_test_p(raw_ty, val, smap, tpset))) {
        xae_match_pat(sub, val, lenv, genv)
    } else {
        None
    }
}

/// Returns true iff any entry between `cur` and `base` (by pointer identity) is a deferred Phase 2 default.
// local
fn xae_t18_has_dflt_p(cur: Val, base: Val) -> bool {
    if (cur.is_none() || al_eq(cur, base)) {
        None
    } else if (pairp(head(cur)) && al_eq(head(head(cur)), xae_t18_dflt_tag)) {
        true
    } else {
        xae_t18_has_dflt_p(tail(cur), base)
    }
}

/// Splits the Phase 1 prefix `cur..base` into `(regular-bindings . written-order-defaults)`.
// local
fn xae_t18_split_arm_env(cur: Val, base: Val, reg: Val, dflts: Val) -> Val {
    if (cur.is_none() || al_eq(cur, base)) {
        cons(reg, dflts)
    } else if (pairp(head(cur)) && al_eq(head(head(cur)), xae_t18_dflt_tag)) {
        xae_t18_split_arm_env(tail(cur), base, reg, cons(tail(head(cur)), dflts))
    } else {
        xae_t18_split_arm_env(tail(cur), base, cons(head(cur), reg), dflts)
    }
}

/// Prepends reversed regular bindings onto `base` while preserving original binding order.
// local
fn xae_t18_prepend_reg(reg: Val, base: Val) -> Val {
    if reg.is_none() {
        base
    } else {
        xae_t18_prepend_reg(tail(reg), cons(head(reg), base))
    }
}

/// Evaluates pending absent defaults in written order in the enclosing `base-lenv`, adding non-_ binders.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_t18_eval_dflts_d(dflts: Val, base_lenv: Val, out_lenv: Val, genv: Val, d: i64) -> Val {
    if dflts.is_none() {
        (out_lenv, genv)
    } else {
        let entry = head(dflts);
        let bsym = head(entry);
        let dexpr = tail(entry);
        let (dv, ng) = xae_eval_nt_d(dexpr, base_lenv, genv, d);
        let nl = (if al_eq(bsym, sym("_")) { out_lenv } else { cons(cons(bsym, dv), out_lenv) });
        xae_t18_eval_dflts_d(tail(dflts), base_lenv, nl, ng, d)
    }
}

/// Runs Phase 2 for a matched arm: evaluates any deferred record defaults in enclosing `base-lenv`.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_t18_finish_arm_d(arm_lenv: Val, base_lenv: Val, genv: Val, d: i64) -> Val {
    if (!(al_truthy(&(xae_t18_has_dflt_p(arm_lenv, base_lenv))))) {
        (arm_lenv, genv)
    } else {
        let sp = xae_t18_split_arm_env(arm_lenv, base_lenv, None, None);
        let reg_lenv = xae_t18_prepend_reg(head(sp), base_lenv);
        xae_t18_eval_dflts_d(tail(sp), base_lenv, reg_lenv, genv, d)
    }
}

/// Scans top-level pattern alternatives (flattening top-level `or`), tracking record/type arms, nil arms, and ADT owners.
// local
fn xae_t18_scan_top_pats(stk: Val, dt_fn: Val, has_nil: Val, first_dt: Val) -> bool {
    if stk.is_none() {
        None
    } else {
        let p = head(stk);
        let rem = tail(stk);
        if (p.is_none() || (symbolp(p) && (string_downcase(p.to_string()) == "nil"))) {
            if (!first_dt.is_none()) {
                true
            } else {
                xae_t18_scan_top_pats(rem, dt_fn, true, first_dt)
            }
        } else if (pairp(p) && symbolp(head(p)) && (!head(p).is_none())) {
            let hn = string_downcase(head(p).to_string());
            if ((hn == "record") || (hn == ":")) {
                true
            } else if (hn == "or") {
                xae_t18_scan_top_pats(append((if al_truthy(&(xae_proper_list_p(tail(p)))) { tail(p) } else { None }), rem), dt_fn, has_nil, first_dt)
            } else {
                let dt = dt_fn(hn);
                if dt.is_none() {
                    xae_t18_scan_top_pats(rem, dt_fn, has_nil, first_dt)
                } else if al_truthy(&(has_nil)) {
                    true
                } else if first_dt.is_none() {
                    xae_t18_scan_top_pats(rem, dt_fn, has_nil, dt)
                } else if (!(dt == first_dt)) {
                    true
                } else {
                    xae_t18_scan_top_pats(rem, dt_fn, has_nil, first_dt)
                }
            }
        } else if symbolp(p) {
            let sn = string_downcase(p.to_string());
            if ((sn == "_") || (sn == "else") || (sn == "t")) {
                xae_t18_scan_top_pats(rem, dt_fn, has_nil, first_dt)
            } else {
                let dt = dt_fn(sn);
                if dt.is_none() {
                    xae_t18_scan_top_pats(rem, dt_fn, has_nil, first_dt)
                } else if al_truthy(&(has_nil)) {
                    true
                } else if first_dt.is_none() {
                    xae_t18_scan_top_pats(rem, dt_fn, has_nil, dt)
                } else if (!(dt == first_dt)) {
                    true
                } else {
                    xae_t18_scan_top_pats(rem, dt_fn, has_nil, first_dt)
                }
            }
        } else {
            xae_t18_scan_top_pats(rem, dt_fn, has_nil, first_dt)
        }
    }
}

/// Collects raw top-level arm patterns from raw match clauses.
// local
fn xae_t18_cls_pats(cls: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        reverse(acc)
    } else if pairp(head(cls)) {
        xae_t18_cls_pats(tail(cls), cons(head(head(cls)), acc))
    } else {
        xae_t18_cls_pats(tail(cls), acc)
    }
}

/// Collects top-level arm patterns from split SMV clauses `#(pat hasg guard body)`.
// local
fn xae_t18_scls_pats(scls: Val, acc: Val) -> Val {
    if scls.is_none() {
        reverse(acc)
    } else {
        xae_t18_scls_pats(tail(scls), cons(al_at(head(scls), 0), acc))
    }
}

/// Runtime typed-match detector per Contract Section 4 (record/: arm, nil beside variant, or >=2 data types).
pub fn xae_t18_typed_match_p(cls: Val, smap: Val) -> bool {
    xae_t18_scan_top_pats(xae_t18_cls_pats(cls, None), (|hn| {
        smap.get(string_to_symbol(concat("__dvar_dt:", hn)))
    }), None, None)
}

/// Static-audit typed-match detector using `tbl`'s `"v:<name>"` variant-to-ADT map.
pub fn xae_t18_smv_typed_match_p(scls: Val, tbl: Val) -> bool {
    xae_t18_scan_top_pats(xae_t18_scls_pats(scls, None), (|hn| {
        let v = xae_smv_var(tbl, hn);
        if v.is_none() {
            None
        } else {
            al_at(v, 0)
        }
    }), None, None)
}

/// Adds a binder symbol (skipping `_`) to a runtime duplicate-check `seen` map.
// local
fn xae_t18_rt_add_binder(sym0: Val, seen: Val) -> Val {
    if (sym0.is_none() || al_eq(sym0, sym("_"))) {
        seen
    } else if seen.contains_key(sym0) {
        xae_raise(concat("Match error: duplicate pattern variable ", sym0.to_string()))
    } else {
        map_put(seen, sym0, true)
    }
}

/// Runtime duplicate-variable checker for `(record ...)` patterns.
pub fn xae_t18_pat_dups_rec(pat: Val, genv: Val, seen: Val) -> Val {
    let smap = xae_genv_structs(genv);
    let rec = xae_t18_parse_rec_pat(pat, None, true, (|low| {
        (!((xae_dvar_lookup(string_to_symbol(low), smap)).is_none()))
    }));
    xae_t18_pat_dups_rec_loop(al_at(rec, 1), genv, seen)
}

/// Helper folding runtime duplicate checks across parsed record fields.
// local
fn xae_t18_pat_dups_rec_loop(fields: Val, genv: Val, seen: Val) -> Val {
    if fields.is_none() {
        seen
    } else {
        let f = head(fields);
        let mode = al_at(f, 2);
        let sub = al_at(f, 3);
        let ns = if (al_eq(mode, sym("pun")) || al_eq(mode, sym("dflt"))) {
            xae_t18_rt_add_binder(sub, seen)
        } else {
            xae_pat_check_dups(sub, genv, seen)
        };
        xae_t18_pat_dups_rec_loop(tail(fields), genv, ns)
    }
}

/// Runtime `or`-variable collector for `(record ...)` patterns.
pub fn xae_t18_pat_or_vars_rec(pat: Val, genv: Val, acc: Val) -> Val {
    let smap = xae_genv_structs(genv);
    let rec = xae_t18_parse_rec_pat(pat, None, true, (|low| {
        (!((xae_dvar_lookup(string_to_symbol(low), smap)).is_none()))
    }));
    xae_t18_pat_or_vars_rec_loop(al_at(rec, 1), genv, acc)
}

/// Helper collecting bound variables across parsed record fields.
// local
fn xae_t18_pat_or_vars_rec_loop(fields: Val, genv: Val, acc: Val) -> Val {
    if fields.is_none() {
        acc
    } else {
        let f = head(fields);
        let mode = al_at(f, 2);
        let sub = al_at(f, 3);
        let na = (if (al_eq(mode, sym("pun")) || al_eq(mode, sym("dflt"))) { (if (sub.is_none() || al_eq(sub, sym("_"))) { acc } else { map_put(acc, sub, true) }) } else { xae_pat_or_vars(sub, genv, acc) });
        xae_t18_pat_or_vars_rec_loop(tail(fields), genv, na)
    }
}

/// Runtime validator for record patterns, type patterns, and defaults-inside-or across any pattern tree.
pub fn xae_t18_validate_pat_rt(pat: Val, smap: Val, tpset: Val, in_or: bool) -> bool {
    if ((!pairp(pat)) || (!symbolp(head(pat)))) {
        true
    } else if (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit"))) {
        true
    } else if al_truthy(&(xae_t18_ty_pat_p(pat))) {
        let pr = xae_t18_parse_ty_pat(pat);
        xae_t18_rt_type_valid_p(tail(pr), smap, tpset);
        xae_t18_validate_pat_rt(head(pr), smap, tpset, in_or)
    } else if al_truthy(&(xae_t18_rec_pat_p(pat))) {
        let rec = xae_t18_parse_rec_pat(pat, in_or, true, (|low| {
            (!((xae_dvar_lookup(string_to_symbol(low), smap)).is_none()))
        }));
        xae_t18_validate_rec_subs_rt(al_at(rec, 1), smap, tpset, in_or)
    } else if al_eq(head(pat), sym("or")) {
        xae_t18_validate_pats_rt(tail(pat), smap, tpset, true)
    } else {
        xae_t18_validate_pats_rt(tail(pat), smap, tpset, in_or)
    }
}

/// Applies `xae-t18-validate-pat-rt` to each sub-pattern of a list.
// local
fn xae_t18_validate_pats_rt(pats: Val, smap: Val, tpset: Val, in_or: bool) -> bool {
    if pairp(pats) {
        xae_t18_validate_pat_rt(head(pats), smap, tpset, in_or);
        xae_t18_validate_pats_rt(tail(pats), smap, tpset, in_or)
    } else {
        true
    }
}

/// Applies `xae-t18-validate-pat-rt` to each `req`/`opt` field sub-pattern of a parsed record pattern.
// local
fn xae_t18_validate_rec_subs_rt(fields: Val, smap: Val, tpset: Val, in_or: bool) -> bool {
    if fields.is_none() {
        true
    } else {
        let f = head(fields);
        if (al_eq(al_at(f, 2), sym("req")) || al_eq(al_at(f, 2), sym("opt"))) {
            xae_t18_validate_pat_rt(al_at(f, 3), smap, tpset, in_or);
        } else {
            true;
        }
        xae_t18_validate_rec_subs_rt(tail(fields), smap, tpset, in_or)
    }
}

/// Rejects any record pattern default nested inside an `or` pattern (checked before `or`-distribution strips `or`).
pub fn xae_t18_chk_no_dflt_in_or(pat: Val, in_or: bool) -> bool {
    if ((!pairp(pat)) || (!symbolp(head(pat)))) {
        true
    } else if (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit"))) {
        true
    } else if al_truthy(&(xae_t18_ty_pat_p(pat))) {
        if (pairp(tail(pat)) && pairp(tail(tail(pat)))) {
            xae_t18_chk_no_dflt_in_or(head(tail(pat)), in_or)
        } else {
            true
        }
    } else if al_truthy(&(xae_t18_rec_pat_p(pat))) {
        xae_t18_chk_rec_no_dflt_in_or(tail(pat), in_or)
    } else if (string_downcase(head(pat).to_string()) == "or") {
        xae_t18_chk_list_no_dflt_in_or(tail(pat), true)
    } else {
        xae_t18_chk_list_no_dflt_in_or(tail(pat), in_or)
    }
}

/// Helper rejecting defaults inside record fields when `in-or` is true and recursing on sub-patterns.
// local
fn xae_t18_chk_rec_no_dflt_in_or(args: Val, in_or: bool) -> bool {
    if (!pairp(args)) {
        true
    } else {
        let el = head(args);
        if (pairp(el) && al_truthy(&(xae_proper_list_p(el)))) {
            let n = xae_proper_list_len_loop(el, 0);
            if ((n == 2) && (!al_truthy(&(xae_t18_opt_kw_p(head(tail(el))))))) {
                xae_t18_chk_no_dflt_in_or(head(tail(el)), in_or);
            } else if ((n == 3) && al_truthy(&(xae_t18_opt_kw_p(head(tail(el)))))) {
                xae_t18_chk_no_dflt_in_or(nth(2, el), in_or);
            } else if ((n == 4) && al_truthy(&(xae_t18_opt_kw_p(head(tail(el))))) && al_truthy(&(in_or))) {
                xae_raise("Match error: record pattern defaults are not allowed inside an or pattern");
            } else {
                true;
            }
        } else {
            true;
        }
        xae_t18_chk_rec_no_dflt_in_or(tail(args), in_or)
    }
}

/// Helper mapping `xae-t18-chk-no-dflt-in-or` over a sub-pattern list.
// local
fn xae_t18_chk_list_no_dflt_in_or(ps: Val, in_or: bool) -> bool {
    if pairp(ps) {
        xae_t18_chk_no_dflt_in_or(head(ps), in_or);
        xae_t18_chk_list_no_dflt_in_or(tail(ps), in_or)
    } else {
        true
    }
}

/// Static-audit `xae-smv-pt-chk` handler for `(record ...)` and `(: ...)` patterns (with `in-or` tracking).
pub fn xae_t18_smv_pt_chk_rec(pat: Val, allow_adt: Val, tbl: Val, in_or: bool) -> bool {
    let rec = xae_t18_parse_rec_pat(pat, in_or, allow_adt, (|low| {
        (!((xae_smv_var(tbl, low)).is_none()))
    }));
    xae_t18_smv_pt_chk_rec_subs(al_at(rec, 1), allow_adt, tbl, in_or)
}

/// Recursively checks `req`/`opt` sub-patterns of a parsed record pattern in static audit.
// local
fn xae_t18_smv_pt_chk_rec_subs(fields: Val, allow_adt: Val, tbl: Val, in_or: bool) -> bool {
    if fields.is_none() {
        true
    } else {
        let f = head(fields);
        if (al_eq(al_at(f, 2), sym("req")) || al_eq(al_at(f, 2), sym("opt"))) {
            xae_t18_smv_pt_chk_or(al_at(f, 3), allow_adt, tbl, in_or);
        } else {
            true;
        }
        xae_t18_smv_pt_chk_rec_subs(tail(fields), allow_adt, tbl, in_or)
    }
}

/// Static-audit `xae-smv-pt-chk` handler for `(: p T)` patterns.
pub fn xae_t18_smv_pt_chk_ty(pat: Val, allow_adt: Val, tbl: Val, in_or: bool) -> bool {
    let pr = xae_t18_parse_ty_pat(pat);
    let fntps = al_map_get_or(tbl, " fntps", HashMap::new());
    xae_t18_smv_type_valid_p(tail(pr), tbl, fntps);
    xae_t18_smv_pt_chk_or(head(pr), allow_adt, tbl, in_or)
}

/// In-or-aware static pattern checker delegating back to `xae-smv-pt-chk` outside `or` contexts.
pub fn xae_t18_smv_pt_chk_or(pat: Val, allow_adt: Val, tbl: Val, in_or: bool) -> bool {
    if (!al_truthy(&(in_or))) {
        xae_smv_pt_chk(pat, allow_adt, tbl)
    } else if (!pairp(pat)) {
        xae_smv_pt_chk(pat, allow_adt, tbl)
    } else if (!symbolp(head(pat))) {
        xae_raise("match: invalid pattern")
    } else {
        let hn = string_downcase(head(pat).to_string());
        if ((hn == "quote") || (hn == "__xa_vec_lit")) {
            true
        } else if (hn == "record") {
            xae_t18_smv_pt_chk_rec(pat, allow_adt, tbl, true)
        } else if (hn == ":") {
            xae_t18_smv_pt_chk_ty(pat, allow_adt, tbl, true)
        } else if ((hn == "list") || (hn == "vec") || (hn == "or")) {
            xae_t18_smv_pt_chk_or_list(tail(pat), allow_adt, tbl, true)
        } else if (hn == "cons") {
            if (xae_proper_list_len_loop(tail(pat), 0) == 2) {
                xae_t18_smv_pt_chk_or_list(tail(pat), allow_adt, tbl, true)
            } else {
                xae_raise("match: cons pattern expects 2 args")
            }
        } else if (!((tbl.get(concat("s:", hn))).is_none())) {
            if (xae_proper_list_len_loop(tail(pat), 0) == tbl.get(concat("s:", hn))) {
                xae_t18_smv_pt_chk_or_list(tail(pat), allow_adt, tbl, true)
            } else {
                xae_raise(concat("match: wrong arity for struct ", hn))
            }
        } else {
            let v = xae_smv_var(tbl, hn);
            if v.is_none() {
                xae_raise(concat("match: unknown pattern head: ", hn))
            } else {
                xae_smv_chk_arity(hn, v, xae_proper_list_len_loop(tail(pat), 0));
                xae_t18_smv_pt_chk_or_list(tail(pat), allow_adt, tbl, true)
            }
        }
    }
}

/// Maps `xae-t18-smv-pt-chk-or` across a sub-pattern list.
pub fn xae_t18_smv_pt_chk_or_list(xs: Val, allow_adt: Val, tbl: Val, in_or: bool) -> bool {
    if pairp(xs) {
        xae_t18_smv_pt_chk_or(head(xs), allow_adt, tbl, in_or);
        xae_t18_smv_pt_chk_or_list(tail(xs), allow_adt, tbl, in_or)
    } else {
        true
    }
}

/// Extracts binders and sub-patterns from raw record pattern args leniently (syntax errors checked by pt-chk).
pub fn xae_t18_rec_extract_items(args: Val, binders_acc: Val, subpats_acc: Val) -> Val {
    if (!pairp(args)) {
        cons(reverse(binders_acc), reverse(subpats_acc))
    } else {
        let el = head(args);
        if (pairp(el) && al_truthy(&(xae_proper_list_p(el)))) {
            let n = xae_proper_list_len_loop(el, 0);
            let k = head(el);
            if ((n == 1) &&
                symbolp(k) &&
                (!k.is_none()) &&
                al_truthy(&(xae_t15_kw_sym_p(string_downcase(k.to_string()))))) {
                let ks = k.to_string();
                let bstr = (&ks[1..ks.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let blow = string_downcase(bstr);
                if ((blow == "_") || (blow == "t") || (blow == "nil")) {
                    xae_t18_rec_extract_items(tail(args), binders_acc, subpats_acc)
                } else {
                    xae_t18_rec_extract_items(tail(args), cons(string_to_symbol(bstr), binders_acc), subpats_acc)
                }
            } else if ((n == 2) && (!al_truthy(&(xae_t18_opt_kw_p(head(tail(el))))))) {
                xae_t18_rec_extract_items(tail(args), binders_acc, cons(head(tail(el)), subpats_acc))
            } else if ((n == 3) && al_truthy(&(xae_t18_opt_kw_p(head(tail(el)))))) {
                xae_t18_rec_extract_items(tail(args), binders_acc, cons(nth(2, el), subpats_acc))
            } else if ((n == 4) &&
                al_truthy(&(xae_t18_opt_kw_p(head(tail(el))))) &&
                symbolp(nth(2, el)) &&
                (!((nth(2, el)).is_none()))) {
                let bx = nth(2, el);
                let blow = string_downcase(bx.to_string());
                if ((blow == "_") || (blow == "t") || (blow == "nil")) {
                    xae_t18_rec_extract_items(tail(args), binders_acc, subpats_acc)
                } else {
                    xae_t18_rec_extract_items(tail(args), cons(bx, binders_acc), subpats_acc)
                }
            } else {
                xae_t18_rec_extract_items(tail(args), binders_acc, subpats_acc)
            }
        } else {
            xae_t18_rec_extract_items(tail(args), binders_acc, subpats_acc)
        }
    }
}

/// Adds extracted record-pattern binders (puns and default binders) into a duplicate-check `seen` set.
pub fn xae_t18_smv_add_binders_dup(bs: Val, seen: Val) -> Val {
    if bs.is_none() {
        seen
    } else {
        let low = string_downcase(head(bs).to_string());
        if seen.contains_key(low) {
            xae_raise(concat("Match error: duplicate pattern variable ", head(bs).to_string()))
        } else {
            xae_t18_smv_add_binders_dup(tail(bs), map_put(seen, low, true))
        }
    }
}

/// Adds extracted record-pattern binders into a lowercase string set without duplicate errors.
pub fn xae_t18_add_binders_set(bs: Val, acc: Val) -> Val {
    if bs.is_none() {
        acc
    } else {
        xae_t18_add_binders_set(tail(bs), map_put(acc, string_downcase(head(bs).to_string()), true))
    }
}

/// Walks default expressions inside any record pattern nested in `pat`, invoking `walk-fn` on each default.
pub fn xae_t18_walk_pat_dflts(pat: Val, walk_fn: Val) -> bool {
    if ((!pairp(pat)) || (!symbolp(head(pat)))) {
        true
    } else if (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit"))) {
        true
    } else if al_truthy(&(xae_t18_ty_pat_p(pat))) {
        if (pairp(tail(pat)) && pairp(tail(tail(pat)))) {
            xae_t18_walk_pat_dflts(head(tail(pat)), walk_fn)
        } else {
            true
        }
    } else if al_truthy(&(xae_t18_rec_pat_p(pat))) {
        xae_t18_walk_rec_dflts_loop(tail(pat), walk_fn)
    } else {
        xae_t18_walk_pats_dflts_loop(tail(pat), walk_fn)
    }
}

/// Helper walking record field patterns for default expressions and nested sub-pattern defaults.
// local
fn xae_t18_walk_rec_dflts_loop(args: Val, walk_fn: Val) -> bool {
    if (!pairp(args)) {
        true
    } else {
        let el = head(args);
        if (pairp(el) && al_truthy(&(xae_proper_list_p(el)))) {
            let n = xae_proper_list_len_loop(el, 0);
            if (n == 2) {
                xae_t18_walk_pat_dflts(head(tail(el)), walk_fn);
            } else if ((n == 3) && al_truthy(&(xae_t18_opt_kw_p(head(tail(el)))))) {
                xae_t18_walk_pat_dflts(nth(2, el), walk_fn);
            } else if ((n == 4) && al_truthy(&(xae_t18_opt_kw_p(head(tail(el)))))) {
                walk_fn(nth(3, el));
            } else {
                true;
            }
        } else {
            true;
        }
        xae_t18_walk_rec_dflts_loop(tail(args), walk_fn)
    }
}

/// Helper walking a list of sub-patterns for nested record defaults.
// local
fn xae_t18_walk_pats_dflts_loop(ps: Val, walk_fn: Val) -> bool {
    if pairp(ps) {
        xae_t18_walk_pat_dflts(head(ps), walk_fn);
        xae_t18_walk_pats_dflts_loop(tail(ps), walk_fn)
    } else {
        true
    }
}

/// Walks default expressions across all match clauses (called from SMV, prevalidation, and type validation).
pub fn xae_t18_walk_cls_dflts(cls: Val, walk_fn: Val) -> bool {
    if (!pairp(cls)) {
        true
    } else {
        if pairp(head(cls)) {
            xae_t18_walk_pat_dflts(head(head(cls)), walk_fn);
        } else {
            true;
        }
        xae_t18_walk_cls_dflts(tail(cls), walk_fn)
    }
}

/// Validates and parses one multi-binding entry `(x e)` or `((x T) e)` into `#(x raw-ty init)`.
// local
fn xae_t18_parse_one_some_bnd(b: Val, hn: String) -> Val {
    let n = (if pairp(b) { xae_proper_list_len_loop(b, 0) } else { -1 });
    if (!(n == 2)) {
        xae_raise(concat(hn, ": expected (var expr) or ((var expr) ...) with valid variable symbols"))
    } else {
        let lhs = head(b);
        let init = head(tail(b));
        if al_truthy(&(xae_t18_valid_var_sym_p(lhs))) {
            vec![lhs, None, init]
        } else if (pairp(lhs) &&
            (xae_proper_list_len_loop(lhs, 0) == 2) &&
            al_truthy(&(xae_t18_valid_var_sym_p(head(lhs))))) {
            vec![head(lhs), head(tail(lhs)), init]
        } else {
            xae_raise(concat(hn, ": expected (var expr) or ((var expr) ...) with valid variable symbols"))
        }
    }
}

/// Parses a multi-binding list `((x e) ...)` of `if-some`/`when-some`.
// local
fn xae_t18_parse_some_bnds_list(bnds: Val, hn: String, acc: Val) -> Val {
    if bnds.is_none() {
        reverse(acc)
    } else {
        xae_t18_parse_some_bnds_list(tail(bnds), hn, cons(xae_t18_parse_one_some_bnd(head(bnds), hn), acc))
    }
}

/// Parses `(if-some bnds then [else])` or `(when-some bnds body ...)` into `#(bnds then/body has-else else)`.
pub fn xae_t18_parse_some(hn: String, args: Val) -> Val {
    let n = xae_proper_list_len_loop(args, 0);
    let is_if = (hn == "if-some");
    if (n < 2) {
        xae_raise(concat(hn, ": expected (var expr) or ((var expr) ...) with valid variable symbols"))
    } else if (al_truthy(&(is_if)) && (n > 3)) {
        xae_raise("if-some: expected at most 1 else expression")
    } else {
        let bnds = head(args);
        if ((!pairp(bnds)) || (!al_truthy(&(xae_proper_list_p(bnds))))) {
            xae_raise(concat(hn, ": expected (var expr) or ((var expr) ...) with valid variable symbols"))
        } else {
            let pb = (if symbolp(head(bnds)) { if ((xae_proper_list_len_loop(bnds, 0) == 2) && al_truthy(&(xae_t18_valid_var_sym_p(head(bnds))))) {
                vec![vec![head(bnds), None, head(tail(bnds))]]
            } else {
                xae_raise(concat(hn, ": expected (var expr) or ((var expr) ...) with valid variable symbols"))
            } } else { (if pairp(head(bnds)) { xae_t18_parse_some_bnds_list(bnds, hn, None) } else { xae_raise(concat(hn, ": expected (var expr) or ((var expr) ...) with valid variable symbols")) }) });
            if al_truthy(&(is_if)) {
                vec![pb, head(tail(args)), (n == 3), (if (n == 3) { nth(2, args) } else { None })]
            } else {
                vec![pb, tail(args), None, None]
            }
        }
    }
}

/// Parses `(if-match pat e then [else])` or `(when-match pat e body ...)` into `#(pat e then/body has-else else)`.
pub fn xae_t18_parse_ifmatch(hn: String, args: Val) -> Val {
    let n = xae_proper_list_len_loop(args, 0);
    let is_if = (hn == "if-match");
    if (al_truthy(&(is_if)) && ((n < 3) || (n > 4))) {
        xae_raise("if-match: expected (if-match pattern expr then [else])")
    } else if ((!al_truthy(&(is_if))) && (n < 3)) {
        xae_raise("when-match: expected (when-match pattern expr body ...)")
    } else if al_truthy(&(is_if)) {
        vec![
            head(args),
            head(tail(args)),
            nth(2, args),
            (n == 4),
            (if (n == 4) { nth(3, args) } else { None })
        ]
    } else {
        vec![head(args), head(tail(args)), tail(tail(args)), None, None]
    }
}

/// Evaluates sequential `if-some`/`when-some` bindings, short-circuiting to `else` (or nil) on the first nil.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_t18_eval_some_loop(bnds: Val, cur_lenv: Val, base_lenv: Val, genv: Val, is_if: bool, body: Val, has_else: bool, else_e: Val, d: i64) -> Val {
    if bnds.is_none() {
        let mg = if ((xae_genv_hot_redef(genv) == 0) && al_truthy(&(xae_lenv_has_hot_bi_p(cur_lenv, base_lenv)))) {
            map_put(genv, 16, 1)
        } else {
            genv
        };
        if al_truthy(&(is_if)) {
            xae_eval_raw_d(body, cur_lenv, mg, d)
        } else {
            xae_eval_seq_d(body, cur_lenv, mg, d)
        }
    } else {
        let b = head(bnds);
        let var = al_at(b, 0);
        let rawt = al_at(b, 1);
        let init = al_at(b, 2);
        let (v, ng) = xae_eval_nt_d(init, cur_lenv, genv, d);
        if v.is_none() {
            if (al_truthy(&(is_if)) && al_truthy(&(has_else))) {
                xae_eval_raw_d(else_e, base_lenv, ng, d)
            } else {
                (None, ng)
            }
        } else {
            let nl = cons(cons(var, v), cur_lenv);
            let ng2 = if ((xae_genv_hot_redef(ng) == 0) && al_truthy(&(xae_hot_bi_p(var)))) {
                map_put(ng, 16, 1)
            } else {
                ng
            };
            if rawt.is_none() {
                xae_t18_eval_some_loop(tail(bnds), nl, base_lenv, ng2, is_if, body, has_else, else_e, d)
            } else {
                let (_ok, ng3) = xae_t12_check_typed_binder(
    vec![var, rawt],
    nl,
    ng2,
    (if al_truthy(&(is_if)) { "if-some" } else { "when-some" })
);
                xae_t18_eval_some_loop(tail(bnds), nl, base_lenv, ng3, is_if, body, has_else, else_e, d)
            }
        }
    }
}

/// Evaluates `(if-some ...)` or `(when-some ...)` in tail position.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_t18_eval_some_d(hn: String, args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    let sp = xae_t18_parse_some(hn, args);
    xae_t18_eval_some_loop(al_at(sp, 0), lenv, lenv, genv, (hn == "if-some"), al_at(sp, 1), al_at(sp, 2), al_at(sp, 3), d)
}

/// Evaluates `(if-match ...)` or `(when-match ...)` in tail position with two-phase record defaults.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_t18_eval_ifmatch_d(hn: String, args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    let sp = xae_t18_parse_ifmatch(hn, args);
    let npat = xae_norm_top_pat(al_at(sp, 0), None);
    let is_if = (hn == "if-match");
    let smap = xae_genv_structs(genv);
    let tpset = xae_t18_lenv_tpset(lenv);
    xae_pat_check_dups(npat, genv, HashMap::new());
    xae_pat_check_ors(npat, genv);
    xae_t18_validate_pat_rt(npat, smap, tpset, None);
    let (scrut, ng1) = xae_eval_nt_d(al_at(sp, 1), lenv, genv, d);
    let res = xae_match_pat(npat, scrut, lenv, ng1);
    if res.is_none() {
        if (al_truthy(&(is_if)) && al_truthy(&(al_at(sp, 3)))) {
            xae_eval_raw_d(al_at(sp, 4), lenv, ng1, d)
        } else {
            (None, ng1)
        }
    } else {
        let (alenv, ng2) = xae_t18_finish_arm_d(tail(res), lenv, ng1, d);
        let mg = if ((xae_genv_hot_redef(ng2) == 0) && al_truthy(&(xae_lenv_has_hot_bi_p(alenv, lenv)))) {
            map_put(ng2, 16, 1)
        } else {
            ng2
        };
        if al_truthy(&(is_if)) {
            xae_eval_raw_d(al_at(sp, 2), alenv, mg, d)
        } else {
            xae_eval_seq_d(al_at(sp, 2), alenv, mg, d)
        }
    }
}

/// Validates `if-some`/`when-some` bindings and bodies in `xae-smv-walk`.
pub fn xae_t18_smv_walk_some(hn: String, args: Val, ctx: Val) -> bool {
    let sp = xae_t18_parse_some(hn, args);
    xae_t18_smv_walk_some_bnds(al_at(sp, 0), ctx);
    if (hn == "if-some") {
        xae_smv_walk(al_at(sp, 1), ctx);
        if al_truthy(&(al_at(sp, 2))) {
            xae_smv_walk(al_at(sp, 3), ctx)
        } else {
            true
        }
    } else {
        xae_smv_walk_list(al_at(sp, 1), ctx)
    }
}

/// Walks initializers of parsed `if-some`/`when-some` bindings in `xae-smv-walk`.
// local
fn xae_t18_smv_walk_some_bnds(bnds: Val, ctx: Val) -> bool {
    if bnds.is_none() {
        true
    } else {
        xae_smv_walk(al_at(head(bnds), 2), ctx);
        xae_t18_smv_walk_some_bnds(tail(bnds), ctx)
    }
}

/// Validates `if-match`/`when-match` expressions and patterns in `xae-smv-walk`.
pub fn xae_t18_smv_walk_ifmatch(hn: String, args: Val, ctx: Val) -> bool {
    let sp = xae_t18_parse_ifmatch(hn, args);
    let npat = xae_norm_top_pat(al_at(sp, 0), None);
    let tbl = map_put(al_at(ctx, 0), " fntps", al_at(ctx, 1));
    let allow_adt = xae_smv_any_adt_pat(vec![npat], tbl);
    xae_smv_walk(al_at(sp, 1), ctx);
    xae_t18_walk_pat_dflts(npat, (|e| {
        xae_smv_walk(e, ctx)
    }));
    if (hn == "if-match") {
        xae_smv_walk(al_at(sp, 2), ctx);
        if al_truthy(&(al_at(sp, 3))) {
            xae_smv_walk(al_at(sp, 4), ctx);
        } else {
            true;
        }
    } else {
        xae_smv_walk_list(al_at(sp, 2), ctx);
    }
    xae_smv_dup_loop(vec![npat], HashMap::new(), None, allow_adt, tbl, 1, 0, 0);
    xae_smv_check_or_vars(npat, allow_adt, tbl);
    xae_smv_arm_chk(npat, allow_adt, tbl)
}

/// Collects binder names from `if-some`/`when-some` for `xae-smv-binders`.
pub fn xae_t18_smv_some_binders(args: Val, acc: Val) -> Val {
    if (pairp(args) && pairp(head(args))) {
        let bnds = head(args);
        if symbolp(head(bnds)) {
            map_put(acc, string_downcase(head(bnds).to_string()), true)
        } else {
            xae_smv_bnd_names(bnds, acc)
        }
    } else {
        acc
    }
}

/// Prevalidates `if-some`/`when-some` bindings and bodies for forbidden symbols.
pub fn xae_t18_pv_some(hn: String, args: Val) -> bool {
    let sp = xae_t18_parse_some(hn, args);
    xae_t18_pv_some_bnds(al_at(sp, 0));
    if (hn == "if-some") {
        xae_pv_expr(al_at(sp, 1), None);
        if al_truthy(&(al_at(sp, 2))) {
            xae_pv_expr(al_at(sp, 3), None)
        } else {
            true
        }
    } else {
        xae_pv_exprs(al_at(sp, 1), None)
    }
}

/// Checks forbidden binder names and initializer expressions in `if-some`/`when-some`.
// local
fn xae_t18_pv_some_bnds(bnds: Val) -> bool {
    if bnds.is_none() {
        true
    } else {
        let b = head(bnds);
        let v = al_at(b, 0);
        if al_truthy(&(xae_pv_bad_bind_p(v.to_string(), true))) {
            xae_pv_forbid(v.to_string());
        } else {
            true;
        }
        if (!((al_at(b, 1)).is_none())) {
            xae_pv_decl(al_at(b, 1));
        } else {
            true;
        }
        xae_pv_expr(al_at(b, 2), None);
        xae_t18_pv_some_bnds(tail(bnds))
    }
}

/// Prevalidates `if-match`/`when-match` expressions and record defaults (leaving patterns unwalked as calls).
pub fn xae_t18_pv_ifmatch(hn: String, args: Val) -> bool {
    let sp = xae_t18_parse_ifmatch(hn, args);
    xae_pv_expr(al_at(sp, 1), None);
    xae_t18_walk_pat_dflts(al_at(sp, 0), (|e| {
        xae_pv_expr(e, None)
    }));
    if (hn == "if-match") {
        xae_pv_expr(al_at(sp, 2), None);
        if al_truthy(&(al_at(sp, 3))) {
            xae_pv_expr(al_at(sp, 4), None)
        } else {
            true
        }
    } else {
        xae_pv_exprs(al_at(sp, 2), None)
    }
}

/// Validates type annotations in `if-some`/`when-some` (typed binders and sub-expressions).
pub fn xae_t18_validate_some_types(hn: String, args: Val, smap: Val, tpset: Val, effset: Val) -> bool {
    let sp = xae_t18_parse_some(hn, args);
    xae_t18_validate_some_bnds_types(al_at(sp, 0), smap, tpset, effset);
    if (hn == "if-some") {
        xae_validate_expr_types(al_at(sp, 1), smap, tpset, effset);
        if al_truthy(&(al_at(sp, 2))) {
            xae_validate_expr_types(al_at(sp, 3), smap, tpset, effset)
        } else {
            true
        }
    } else {
        xae_validate_exprs_types(al_at(sp, 1), smap, tpset, effset)
    }
}

/// Validates optional type annotations and initializers of `if-some`/`when-some` bindings.
// local
fn xae_t18_validate_some_bnds_types(bnds: Val, smap: Val, tpset: Val, effset: Val) -> bool {
    if bnds.is_none() {
        true
    } else {
        let b = head(bnds);
        if (!((al_at(b, 1)).is_none())) {
            xae_chk_not_values_type(xae_validate_and_expand_type(al_at(b, 1), smap, tpset, effset));
        } else {
            true;
        }
        xae_validate_expr_types(al_at(b, 2), smap, tpset, effset);
        xae_t18_validate_some_bnds_types(tail(bnds), smap, tpset, effset)
    }
}

/// Validates type annotations in `if-match`/`when-match` expressions and pattern defaults.
pub fn xae_t18_validate_ifmatch_types(hn: String, args: Val, smap: Val, tpset: Val, effset: Val) -> bool {
    let sp = xae_t18_parse_ifmatch(hn, args);
    xae_validate_expr_types(al_at(sp, 1), smap, tpset, effset);
    xae_t18_walk_pat_dflts(al_at(sp, 0), (|e| {
        xae_validate_expr_types(e, smap, tpset, effset)
    }));
    if (hn == "if-match") {
        xae_validate_expr_types(al_at(sp, 2), smap, tpset, effset);
        if al_truthy(&(al_at(sp, 3))) {
            xae_validate_expr_types(al_at(sp, 4), smap, tpset, effset)
        } else {
            true
        }
    } else {
        xae_validate_exprs_types(al_at(sp, 2), smap, tpset, effset)
    }
}

/// Module-rewrites a `(record ...)` pattern: qualifies defaults in enclosing `base-lex`, leaves keys literal, binds puns/vars.
pub fn xae_t18_mod_rw_rec_pat(args: Val, base_lex: Val, env: Val, pvars: Val, acc: Val) -> Val {
    if (!pairp(args)) {
        cons(reverse(acc), pvars)
    } else {
        let el = head(args);
        if (pairp(el) && al_truthy(&(xae_proper_list_p(el)))) {
            let n = xae_proper_list_len_loop(el, 0);
            let k = head(el);
            if ((n == 1) &&
                symbolp(k) &&
                (!k.is_none()) &&
                al_truthy(&(xae_t15_kw_sym_p(string_downcase(k.to_string()))))) {
                let ks = k.to_string();
                let blow = string_downcase((&ks[1..ks.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                xae_t18_mod_rw_rec_pat(tail(args), base_lex, env, if ((blow == "_") || (blow == "t") || (blow == "nil")) {
                    pvars
                } else {
                    map_put(pvars, blow, true)
                }, cons(el, acc))
            } else if ((n == 2) && (!al_truthy(&(xae_t18_opt_kw_p(head(tail(el))))))) {
                let r1 = xae_mod_subpat_eval(head(tail(el)), None, env, pvars, base_lex);
                xae_t18_mod_rw_rec_pat(tail(args), base_lex, env, tail(r1), cons(vec![k, head(r1)], acc))
            } else if ((n == 3) && al_truthy(&(xae_t18_opt_kw_p(head(tail(el)))))) {
                let r1 = xae_mod_subpat_eval(nth(2, el), None, env, pvars, base_lex);
                xae_t18_mod_rw_rec_pat(tail(args), base_lex, env, tail(r1), cons(vec![k, head(tail(el)), head(r1)], acc))
            } else if ((n == 4) && al_truthy(&(xae_t18_opt_kw_p(head(tail(el)))))) {
                let bx = nth(2, el);
                let ndflt = xae_mod_rw_expr(nth(3, el), base_lex, env);
                let np = if (symbolp(bx) && (!bx.is_none())) {
                    {
                        let blow = string_downcase(bx.to_string());
                        if ((blow == "_") || (blow == "t") || (blow == "nil")) {
                            pvars
                        } else {
                            map_put(pvars, blow, true)
                        }
                    }
                } else {
                    pvars
                };
                xae_t18_mod_rw_rec_pat(tail(args), base_lex, env, np, cons(vec![k, head(tail(el)), bx, ndflt], acc))
            } else {
                xae_t18_mod_rw_rec_pat(tail(args), base_lex, env, pvars, cons(el, acc))
            }
        } else {
            xae_t18_mod_rw_rec_pat(tail(args), base_lex, env, pvars, cons(el, acc))
        }
    }
}

/// Module-rewrites `if-some`/`when-some` bindings sequentially and scopes binders over then/body only (not else).
pub fn xae_t18_mod_rw_some(hd: Val, hn: String, args: Val, lex: Val, env: Val) -> Val {
    let bnds = head(args);
    let is_if = (hn == "if-some");
    if (!(pairp(bnds) && al_truthy(&(xae_proper_list_p(bnds))))) {
        cons(hd, xae_mod_rw_exprs(args, lex, env))
    } else if symbolp(head(bnds)) {
        if (xae_proper_list_len_loop(bnds, 0) == 2) {
            let ne = xae_mod_rw_expr(head(tail(bnds)), lex, env);
            let nlex = map_put(lex, string_downcase(head(bnds).to_string()), true);
            let nb = vec![head(bnds), ne];
            if al_truthy(&(is_if)) {
                let nt = xae_mod_rw_expr(head(tail(args)), nlex, env);
                if pairp(tail(tail(args))) {
                    vec![hd, nb, nt, xae_mod_rw_expr(nth(2, args), lex, env)]
                } else {
                    vec![hd, nb, nt]
                }
            } else {
                cons(hd, cons(nb, xae_mod_rw_exprs(tail(args), nlex, env)))
            }
        } else {
            cons(hd, xae_mod_rw_exprs(args, lex, env))
        }
    } else {
        let br = xae_mod_rw_let_bnds(bnds, lex, lex, true, env, None);
        let rbnds = head(br);
        let blex = tail(br);
        if al_truthy(&(is_if)) {
            let nt = xae_mod_rw_expr(head(tail(args)), blex, env);
            if pairp(tail(tail(args))) {
                vec![hd, rbnds, nt, xae_mod_rw_expr(nth(2, args), lex, env)]
            } else {
                vec![hd, rbnds, nt]
            }
        } else {
            cons(hd, cons(rbnds, xae_mod_rw_exprs(tail(args), blex, env)))
        }
    }
}

/// Module-rewrites `if-match`/`when-match` (pat binders scope over then/body only, never else).
pub fn xae_t18_mod_rw_ifmatch(hd: Val, hn: String, args: Val, lex: Val, env: Val) -> Val {
    let is_if = (hn == "if-match");
    let pr = xae_mod_pat_eval(head(args), None, env, lex);
    let npat = head(pr);
    let clex = tail(pr);
    let ne = xae_mod_rw_expr(head(tail(args)), lex, env);
    if al_truthy(&(is_if)) {
        let nt = xae_mod_rw_expr(nth(2, args), clex, env);
        if pairp(tail(tail(tail(args)))) {
            vec![hd, npat, ne, nt, xae_mod_rw_expr(nth(3, args), lex, env)]
        } else {
            vec![hd, npat, ne, nt]
        }
    } else {
        cons(hd, cons(npat, cons(ne, xae_mod_rw_exprs(tail(tail(args)), clex, env))))
    }
}

/// Macro-expands record pattern defaults in `pat` under enclosing `lex` without touching keys or types.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_t18_mac_exp_pat(pat: Val, mmap: Val, lex: Val, mid: Val, tot: Val, menv: Val) -> Val {
    if ((!pairp(pat)) || (!symbolp(head(pat)))) {
        (pat, mid, tot)
    } else if (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit"))) {
        (pat, mid, tot)
    } else if al_truthy(&(xae_t18_ty_pat_p(pat))) {
        if (pairp(tail(pat)) && pairp(tail(tail(pat)))) {
            let (np, m1, t1) = xae_t18_mac_exp_pat(head(tail(pat)), mmap, lex, mid, tot, menv);
            (cons(head(pat), cons(np, tail(tail(pat)))), m1, t1)
        } else {
            (pat, mid, tot)
        }
    } else if al_truthy(&(xae_t18_rec_pat_p(pat))) {
        let (nf, m1, t1) = xae_t18_mac_exp_rec_args(tail(pat), mmap, lex, mid, tot, menv, None);
        (cons(head(pat), nf), m1, t1)
    } else {
        let (ns, m1, t1) = xae_t18_mac_exp_pat_list(tail(pat), mmap, lex, mid, tot, menv, None);
        (cons(head(pat), ns), m1, t1)
    }
}

/// Helper macro-expanding record field sub-patterns and default expressions.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_t18_mac_exp_rec_args(args: Val, mmap: Val, lex: Val, mid: Val, tot: Val, menv: Val, acc: Val) -> Val {
    if (!pairp(args)) {
        (reverse(acc), mid, tot)
    } else {
        let el = head(args);
        if (pairp(el) && al_truthy(&(xae_proper_list_p(el)))) {
            let n = xae_proper_list_len_loop(el, 0);
            if ((n == 2) && (!al_truthy(&(xae_t18_opt_kw_p(head(tail(el))))))) {
                let (np, m1, t1) = xae_t18_mac_exp_pat(head(tail(el)), mmap, lex, mid, tot, menv);
                xae_t18_mac_exp_rec_args(tail(args), mmap, lex, m1, t1, menv, cons(vec![head(el), np], acc))
            } else if ((n == 3) && al_truthy(&(xae_t18_opt_kw_p(head(tail(el)))))) {
                let (np, m1, t1) = xae_t18_mac_exp_pat(nth(2, el), mmap, lex, mid, tot, menv);
                xae_t18_mac_exp_rec_args(tail(args), mmap, lex, m1, t1, menv, cons(vec![head(el), head(tail(el)), np], acc))
            } else if ((n == 4) && al_truthy(&(xae_t18_opt_kw_p(head(tail(el)))))) {
                let (nd, m1, t1) = xae_mac_exp_expr(nth(3, el), mmap, lex, 0, mid, tot, menv);
                xae_t18_mac_exp_rec_args(tail(args), mmap, lex, m1, t1, menv, cons(vec![head(el), head(tail(el)), nth(2, el), nd], acc))
            } else {
                xae_t18_mac_exp_rec_args(tail(args), mmap, lex, mid, tot, menv, cons(el, acc))
            }
        } else {
            xae_t18_mac_exp_rec_args(tail(args), mmap, lex, mid, tot, menv, cons(el, acc))
        }
    }
}

/// Helper macro-expanding a list of sub-patterns.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_t18_mac_exp_pat_list(ps: Val, mmap: Val, lex: Val, mid: Val, tot: Val, menv: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        (reverse(acc), mid, tot)
    } else {
        let (np, m1, t1) = xae_t18_mac_exp_pat(head(ps), mmap, lex, mid, tot, menv);
        xae_t18_mac_exp_pat_list(tail(ps), mmap, lex, m1, t1, menv, cons(np, acc))
    }
}

/// Macro-expands `if-some`/`when-some` bindings and branches with proper sequential lexical shadowing.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_t18_mac_exp_some(hd: Val, hn: String, args: Val, mmap: Val, lex: Val, mid: Val, tot: Val, menv: Val) -> Val {
    let bnds = head(args);
    let is_if = (hn == "if-some");
    if (!(pairp(bnds) && al_truthy(&(xae_proper_list_p(bnds))))) {
        let (na, m1, t1) = xae_mac_exp_list(args, mmap, lex, mid, tot, menv, None);
        (cons(hd, na), m1, t1)
    } else if (symbolp(head(bnds)) && (xae_proper_list_len_loop(bnds, 0) == 2)) {
        let (ne, m1, t1) = xae_mac_exp_expr(head(tail(bnds)), mmap, lex, 0, mid, tot, menv);
        let nlex = map_put(lex, string_downcase(head(bnds).to_string()), true);
        let nb = vec![head(bnds), ne];
        if al_truthy(&(is_if)) {
            let (nt, m2, t2) = xae_mac_exp_expr(head(tail(args)), mmap, nlex, 0, m1, t1, menv);
            if pairp(tail(tail(args))) {
                let (nel, m3, t3) = xae_mac_exp_expr(nth(2, args), mmap, lex, 0, m2, t2, menv);
                (vec![hd, nb, nt, nel], m3, t3)
            } else {
                (vec![hd, nb, nt], m2, t2)
            }
        } else {
            let (nbody, m2, t2) = xae_mac_exp_list(tail(args), mmap, nlex, m1, t1, menv, None);
            (cons(hd, cons(nb, nbody)), m2, t2)
        }
    } else {
        let (nb, blex, m1, t1) = xae_mac_exp_let_bnds(bnds, mmap, lex, lex, true, mid, tot, menv, None);
        if al_truthy(&(is_if)) {
            let (nt, m2, t2) = xae_mac_exp_expr(head(tail(args)), mmap, blex, 0, m1, t1, menv);
            if pairp(tail(tail(args))) {
                let (nel, m3, t3) = xae_mac_exp_expr(nth(2, args), mmap, lex, 0, m2, t2, menv);
                (vec![hd, nb, nt, nel], m3, t3)
            } else {
                (vec![hd, nb, nt], m2, t2)
            }
        } else {
            let (nbody, m2, t2) = xae_mac_exp_list(tail(args), mmap, blex, m1, t1, menv, None);
            (cons(hd, cons(nb, nbody)), m2, t2)
        }
    }
}

/// Macro-expands `if-match`/`when-match` scrutinee, pattern defaults, and branches under pattern shadowing.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_t18_mac_exp_ifmatch(hd: Val, hn: String, args: Val, mmap: Val, lex: Val, mid: Val, tot: Val, menv: Val) -> Val {
    let is_if = (hn == "if-match");
    let (npat, m0, t0) = xae_t18_mac_exp_pat(head(args), mmap, lex, mid, tot, menv);
    let (ne, m1, t1) = xae_mac_exp_expr(head(tail(args)), mmap, lex, 0, m0, t0, menv);
    let nlex = xae_mac_clause_pat_lex(npat, lex);
    if al_truthy(&(is_if)) {
        let (nt, m2, t2) = xae_mac_exp_expr(nth(2, args), mmap, nlex, 0, m1, t1, menv);
        if pairp(tail(tail(tail(args)))) {
            let (nel, m3, t3) = xae_mac_exp_expr(nth(3, args), mmap, lex, 0, m2, t2, menv);
            (vec![hd, npat, ne, nt, nel], m3, t3)
        } else {
            (vec![hd, npat, ne, nt], m2, t2)
        }
    } else {
        let (nbody, m2, t2) = xae_mac_exp_list(tail(tail(args)), mmap, nlex, m1, t1, menv, None);
        (cons(hd, cons(npat, cons(ne, nbody))), m2, t2)
    }
}

/// Pushes macro-use work items for record defaults nested in `pat` onto `stk` under enclosing `lex`.
pub fn xae_t18_mac_uses_pat_dflts(pat: Val, lex: Val, stk: Val) -> Val {
    if ((!pairp(pat)) || (!symbolp(head(pat)))) {
        stk
    } else if (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit"))) {
        stk
    } else if al_truthy(&(xae_t18_ty_pat_p(pat))) {
        if (pairp(tail(pat)) && pairp(tail(tail(pat)))) {
            xae_t18_mac_uses_pat_dflts(head(tail(pat)), lex, stk)
        } else {
            stk
        }
    } else if al_truthy(&(xae_t18_rec_pat_p(pat))) {
        xae_t18_mac_uses_rec_dflts(tail(pat), lex, stk)
    } else {
        xae_t18_mac_uses_pats_dflts(tail(pat), lex, stk)
    }
}

/// Helper pushing default expressions from record field patterns onto the macro-use stack.
// local
fn xae_t18_mac_uses_rec_dflts(args: Val, lex: Val, stk: Val) -> Val {
    if (!pairp(args)) {
        stk
    } else {
        let el = head(args);
        let s1 = if (pairp(el) && al_truthy(&(xae_proper_list_p(el)))) {
            {
                let n = xae_proper_list_len_loop(el, 0);
                if ((n == 2) && (!al_truthy(&(xae_t18_opt_kw_p(head(tail(el))))))) {
                    xae_t18_mac_uses_pat_dflts(head(tail(el)), lex, stk)
                } else if ((n == 3) && al_truthy(&(xae_t18_opt_kw_p(head(tail(el)))))) {
                    xae_t18_mac_uses_pat_dflts(nth(2, el), lex, stk)
                } else if ((n == 4) && al_truthy(&(xae_t18_opt_kw_p(head(tail(el)))))) {
                    cons(cons(nth(3, el), lex), stk)
                } else {
                    stk
                }
            }
        } else {
            stk
        };
        xae_t18_mac_uses_rec_dflts(tail(args), lex, s1)
    }
}

/// Helper pushing default expressions from a list of sub-patterns onto the macro-use stack.
// local
fn xae_t18_mac_uses_pats_dflts(ps: Val, lex: Val, stk: Val) -> Val {
    if (!pairp(ps)) {
        stk
    } else {
        xae_t18_mac_uses_pats_dflts(tail(ps), lex, xae_t18_mac_uses_pat_dflts(head(ps), lex, stk))
    }
}

/// Pushes macro-use work items for `if-some`/`when-some` onto `rem`.
pub fn xae_t18_mac_uses_some(hn: String, tl: Val, lex: Val, rem: Val) -> Val {
    let bnds = head(tl);
    let is_if = (hn == "if-some");
    if (!(pairp(bnds) && al_truthy(&(xae_proper_list_p(bnds))))) {
        xae_mac_push_lex(tl, lex, rem)
    } else if (symbolp(head(bnds)) && (xae_proper_list_len_loop(bnds, 0) == 2)) {
        let nlex = map_put(lex, string_downcase(head(bnds).to_string()), true);
        let r1 = cons(cons(head(tail(bnds)), lex), rem);
        if al_truthy(&(is_if)) {
            let r2 = cons(cons(head(tail(tl)), nlex), r1);
            if pairp(tail(tail(tl))) {
                cons(cons(nth(2, tl), lex), r2)
            } else {
                r2
            }
        } else {
            xae_mac_push_lex(tail(tl), nlex, r1)
        }
    } else {
        let pr = xae_mac_uses_let_bnds(bnds, lex, lex, true, rem);
        if al_truthy(&(is_if)) {
            let r1 = cons(cons(head(tail(tl)), tail(pr)), head(pr));
            if pairp(tail(tail(tl))) {
                cons(cons(nth(2, tl), lex), r1)
            } else {
                r1
            }
        } else {
            xae_mac_push_lex(tail(tl), tail(pr), head(pr))
        }
    }
}

/// Pushes macro-use work items for `if-match`/`when-match` (including record defaults) onto `rem`.
pub fn xae_t18_mac_uses_ifmatch(hn: String, tl: Val, lex: Val, rem: Val) -> Val {
    let pat = head(tl);
    let is_if = (hn == "if-match");
    let nlex = xae_mac_clause_pat_lex(pat, lex);
    let r0 = xae_t18_mac_uses_pat_dflts(pat, lex, cons(cons(head(tail(tl)), lex), rem));
    if al_truthy(&(is_if)) {
        let r1 = cons(cons(nth(2, tl), nlex), r0);
        if pairp(tail(tail(tail(tl)))) {
            cons(cons(nth(3, tl), lex), r1)
        } else {
            r1
        }
    } else {
        xae_mac_push_lex(tail(tail(tl)), nlex, r0)
    }
}

/// Maps `xae-smv-plug` over expanded `or` alternatives of a `(: p T)` sub-pattern without touching `T`.
// local
fn xae_t18_plug_ty_alts(hd: Val, alts: Val, tail_2: Val, ctx: Val, acc: Val) -> Val {
    if alts.is_none() {
        reverse(acc)
    } else {
        xae_t18_plug_ty_alts(hd, tail(alts), tail_2, ctx, cons(xae_smv_plug(cons(hd, cons(head(alts), tail_2)), ctx), acc))
    }
}

/// Finds the leftmost `or` inside `(: p T)`'s `p` only (ignoring `T`), else continues `xae-smv-find-or-cont`.
pub fn xae_t18_smv_find_or_ty(cur: Val, ctx: Val) -> Val {
    if (pairp(tail(cur)) && pairp(tail(tail(cur)))) {
        let alts = xae_smv_find_or(head(tail(cur)), None);
        if alts.is_none() {
            xae_smv_find_or_cont(cur, ctx)
        } else {
            xae_t18_plug_ty_alts(head(cur), alts, tail(tail(cur)), ctx, None)
        }
    } else {
        xae_smv_find_or_cont(cur, ctx)
    }
}

/// Rebuilds a record pattern for each expanded `or` alternative in one field slot and plugs into `ctx`.
// local
fn xae_t18_plug_rec_alts(hd: Val, prev_rev: Val, field_fn: Val, alts: Val, rest: Val, ctx: Val, acc: Val) -> Val {
    if alts.is_none() {
        reverse(acc)
    } else {
        let nrec = cons(hd, xae_rev_onto(prev_rev, cons(field_fn(head(alts)), rest)));
        xae_t18_plug_rec_alts(hd, prev_rev, field_fn, tail(alts), rest, ctx, cons(xae_smv_plug(nrec, ctx), acc))
    }
}

/// Searches `req`/`opt` sub-patterns of a `(record ...)` pattern for a leftmost `or`, skipping keys and defaults.
// local
fn xae_t18_smv_find_or_rec_loop(hd: Val, xs: Val, prev_rev: Val, cur: Val, ctx: Val) -> Val {
    if (!pairp(xs)) {
        xae_smv_find_or_cont(cur, ctx)
    } else {
        let el = head(xs);
        let rest = tail(xs);
        if (pairp(el) && al_truthy(&(xae_proper_list_p(el)))) {
            let n = xae_proper_list_len_loop(el, 0);
            if ((n == 2) && (!al_truthy(&(xae_t18_opt_kw_p(head(tail(el))))))) {
                let alts = xae_smv_find_or(head(tail(el)), None);
                if alts.is_none() {
                    xae_t18_smv_find_or_rec_loop(hd, rest, cons(el, prev_rev), cur, ctx)
                } else {
                    xae_t18_plug_rec_alts(hd, prev_rev, (|a| {
                        vec![head(el), a]
                    }), alts, rest, ctx, None)
                }
            } else if ((n == 3) && al_truthy(&(xae_t18_opt_kw_p(head(tail(el)))))) {
                let alts = xae_smv_find_or(nth(2, el), None);
                if alts.is_none() {
                    xae_t18_smv_find_or_rec_loop(hd, rest, cons(el, prev_rev), cur, ctx)
                } else {
                    xae_t18_plug_rec_alts(hd, prev_rev, (|a| {
                        vec![head(el), head(tail(el)), a]
                    }), alts, rest, ctx, None)
                }
            } else {
                xae_t18_smv_find_or_rec_loop(hd, rest, cons(el, prev_rev), cur, ctx)
            }
        } else {
            xae_t18_smv_find_or_rec_loop(hd, rest, cons(el, prev_rev), cur, ctx)
        }
    }
}

/// Entry point for `xae-smv-find-or` on `(record ...)` patterns.
pub fn xae_t18_smv_find_or_rec(cur: Val, ctx: Val) -> Val {
    xae_t18_smv_find_or_rec_loop(head(cur), tail(cur), None, cur, ctx)
}

/// Finds the first dyn trait name inside `raw-ty`, looking through type aliases, `?`, `or`, and `u` (never into containers).
pub fn xae_t18b_dyn_trait_in(raw_ty: Val, smap: Val, tpset: Val, depth: i64) -> Val {
    if (raw_ty.is_none() || (depth > 32)) {
        None
    } else {
        let ty = xae_expand_type(raw_ty, smap, tpset, HashMap::new(), HashMap::new());
        if al_truthy(&(xae_t18b_dyn_form_p(ty))) {
            let sp = (if pairp(tail(ty)) { xae_t18b_try_parse_dyn_spec(head(tail(ty))) } else { None });
            if sp.is_none() {
                None
            } else {
                al_at(sp, 0)
            }
        } else if (pairp(ty) && symbolp(head(ty)) && (!head(ty).is_none())) {
            let hs = string_downcase(head(ty).to_string());
            if ((hs == "?") && pairp(tail(ty))) {
                xae_t18b_dyn_trait_in(head(tail(ty)), smap, tpset, al_wrap((depth + 1)))
            } else if ((hs == "or") || (hs == "u")) {
                xae_t18b_dyn_trait_in_list(tail(ty), smap, tpset, al_wrap((depth + 1)))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Scans union member types for the first dyn trait name.
// local
fn xae_t18b_dyn_trait_in_list(ts: Val, smap: Val, tpset: Val, depth: i64) -> Val {
    if (!pairp(ts)) {
        None
    } else {
        let hit = xae_t18b_dyn_trait_in(head(ts), smap, tpset, depth);
        if (!hit.is_none()) {
            hit
        } else {
            xae_t18b_dyn_trait_in_list(tail(ts), smap, tpset, depth)
        }
    }
}

/// Returns the trait name when `raw-ty` is purely `(dyn T)` (or nullable `(? (dyn T))`), never a multi-member union.
// local
fn xae_t18b_pure_dyn_trait(raw_ty: Val, smap: Val, tpset: Val, depth: i64) -> Val {
    if (raw_ty.is_none() || (depth > 32)) {
        None
    } else {
        let ty = xae_expand_type(raw_ty, smap, tpset, HashMap::new(), HashMap::new());
        if al_truthy(&(xae_t18b_dyn_form_p(ty))) {
            let sp = (if pairp(tail(ty)) { xae_t18b_try_parse_dyn_spec(head(tail(ty))) } else { None });
            if sp.is_none() {
                None
            } else {
                al_at(sp, 0)
            }
        } else if (pairp(ty) &&
            symbolp(head(ty)) &&
            (!head(ty).is_none()) &&
            (string_downcase(head(ty).to_string()) == "?") &&
            pairp(tail(ty))) {
            xae_t18b_pure_dyn_trait(head(tail(ty)), smap, tpset, al_wrap((depth + 1)))
        } else {
            None
        }
    }
}

/// Raises the compiler-parity static opacity diagnostic naming the current function (when inside one) and trait `tn`.
// local
fn xae_t18b_opaque_err(tn: String, ctx: Val) -> Val {
    let fnm = al_vec_get_or(ctx, 4, None);
    xae_raise(concat("Type error", (if fnm.is_none() { "" } else { concat(" in ", fnm) }), ": dyn values are opaque; call a trait method of ", tn))
}

/// Checks that no argument at index `i < lim` has a statically dyn type.
// local
fn xae_t18b_chk_opaque_args(args: Val, i: i64, lim: i64, env: Val, tpset: Val, ctx: Val) -> bool {
    if ((!pairp(args)) || (i >= lim)) {
        true
    } else {
        let ty = xae_t18b_infer_ty(head(args), env, tpset, ctx);
        let tn = xae_t18b_dyn_trait_in(ty, al_at(ctx, 0), tpset, 0);
        if (!tn.is_none()) {
            xae_t18b_opaque_err(tn, ctx)
        } else {
            xae_t18b_chk_opaque_args(tail(args), al_wrap((i + 1)), lim, env, tpset, ctx)
        }
    }
}

/// Checks that no key argument (even positions) of a `(map k v ...)` literal has a statically dyn type.
// local
fn xae_t18b_chk_opaque_keys(args: Val, env: Val, tpset: Val, ctx: Val) -> bool {
    if (!pairp(args)) {
        true
    } else {
        let ty = xae_t18b_infer_ty(head(args), env, tpset, ctx);
        let tn = xae_t18b_dyn_trait_in(ty, al_at(ctx, 0), tpset, 0);
        if (!tn.is_none()) {
            xae_t18b_opaque_err(tn, ctx)
        } else {
            xae_t18b_chk_opaque_keys((if pairp(tail(args)) { tail(tail(args)) } else { None }), env, tpset, ctx)
        }
    }
}

/// Enforces `(dyn Trait)` opacity on builtin calls, mirroring the compiler's `xa-trdyn-bi-opaque`.
pub fn xae_t18b_chk_bi_opaque(h: String, args: Val, env: Val, tpset: Val, ctx: Val) -> bool {
    if (env.contains_key(h) ||
        (al_at(ctx, 1)).contains_key(h) ||
        (al_at(ctx, 2)).contains_key(h) ||
        (al_at(ctx, 3)).contains_key(h) ||
        (!((xae_trait_of_method(h, al_at(ctx, 0))).is_none()))) {
        true
    } else if ((h == "funcall") && pairp(args) && symbolp(head(args)) && (!head(args).is_none())) {
        xae_t18b_chk_bi_opaque(string_downcase(head(args).to_string()), tail(args), env, tpset, ctx)
    } else if ((h == "at") ||
        (h == "vec-ref") ||
        (h == "elt") ||
        (h == "nth") ||
        (h == "len") ||
        (h == "vec-len") ||
        (h == "length") ||
        (h == "equal") ||
        (h == "eq") ||
        (h == "=") ||
        (h == "hash") ||
        (h == "vec->list") ||
        (h == "vec-slice") ||
        (h == "vec-sub") ||
        (h == "vec-append") ||
        (h == "vec-take") ||
        (h == "vec-drop") ||
        (h == "vec-tail") ||
        (h == "vec-copy") ||
        (h == "vec-concat") ||
        (h == "pvec-ref") ||
        (h == "pvec-get") ||
        (h == "pvec-get-or") ||
        (h == "pvec-len") ||
        (h == "slice") ||
        (h == "sub") ||
        (h == "car") ||
        (h == "cdr") ||
        (h == "first") ||
        (h == "rest") ||
        (h == "reverse") ||
        (h == "string-length") ||
        (h == "aref")) {
        xae_t18b_chk_opaque_args(args, 0, 1000, env, tpset, ctx)
    } else if ((h == "put") ||
        (h == "get") ||
        (h == "get-or") ||
        (h == "map-get") ||
        (h == "map-get-or") ||
        (h == "map-put") ||
        (h == "has") ||
        (h == "map-has") ||
        (h == "del") ||
        (h == "map-del") ||
        (h == "vec-set") ||
        (h == "vec-get-or")) {
        xae_t18b_chk_opaque_args(args, 0, 2, env, tpset, ctx)
    } else if ((h == "vec-push") || (h == "pvec-push") || (h == "pvec-set")) {
        xae_t18b_chk_opaque_args(args, 0, 1, env, tpset, ctx)
    } else if (h == "pmap-vec") {
        if (pairp(args) && pairp(tail(args))) {
            xae_t18b_chk_opaque_args(tail(args), 0, 1, env, tpset, ctx)
        } else {
            true
        }
    } else if (h == "pfold") {
        if (pairp(args) && pairp(tail(args)) && pairp(tail(tail(args))) && pairp(tail(tail(tail(args))))) {
            xae_t18b_chk_opaque_args(tail(tail(tail(args))), 0, 1, env, tpset, ctx)
        } else {
            true
        }
    } else if (h == "map") {
        xae_t18b_chk_opaque_keys(args, env, tpset, ctx)
    } else {
        true
    }
}

/// True when `raw-ty` (expanded, peeling `?` and `or`) contains a `vec`, `vector`, or `tuple` type pattern member.
// local
fn xae_t18b_ty_vec_like_p(raw_ty: Val, smap: Val, tpset: Val, depth: i64) -> bool {
    if (raw_ty.is_none() || (depth > 32)) {
        None
    } else {
        let ty = xae_expand_type(raw_ty, smap, tpset, HashMap::new(), HashMap::new());
        if (symbolp(ty) && (!ty.is_none())) {
            let s = string_downcase(ty.to_string());
            ((s == "vec") || ((s == "vector") || (s == "tuple")))
        } else if (pairp(ty) && symbolp(head(ty)) && (!head(ty).is_none())) {
            let hs = string_downcase(head(ty).to_string());
            if ((hs == "vec") || (hs == "vector") || (hs == "tuple")) {
                true
            } else if ((hs == "?") && pairp(tail(ty))) {
                xae_t18b_ty_vec_like_p(head(tail(ty)), smap, tpset, al_wrap((depth + 1)))
            } else if (hs == "or") {
                xae_t18b_ty_vec_like_list_p(tail(ty), smap, tpset, al_wrap((depth + 1)))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Scans a union member list for any vec/vector/tuple member.
// local
fn xae_t18b_ty_vec_like_list_p(ts: Val, smap: Val, tpset: Val, depth: i64) -> bool {
    if (!pairp(ts)) {
        None
    } else if al_truthy(&(xae_t18b_ty_vec_like_p(head(ts), smap, tpset, depth))) {
        true
    } else {
        xae_t18b_ty_vec_like_list_p(tail(ts), smap, tpset, depth)
    }
}

/// True when `raw-ty` expands to a structural `(record ...)` or `map` type that can never match a pure `(dyn T)`.
// local
fn xae_t18b_ty_rec_or_map_p(raw_ty: Val, smap: Val, tpset: Val) -> bool {
    let ty = xae_expand_type(raw_ty, smap, tpset, HashMap::new(), HashMap::new());
    if (symbolp(ty) && (!ty.is_none())) {
        (string_downcase(ty.to_string()) == "map")
    } else if (pairp(ty) && symbolp(head(ty)) && (!head(ty).is_none())) {
        let hs = string_downcase(head(ty).to_string());
        al_or(xae_t15_record_head_p(hs), || (hs == "map"))
    } else {
        None
    }
}

/// Recursively checks `pat` against scrutinee type `sty` for forged dyn tags, opaque vector/literal patterns,
/// impossible record patterns, and nested sub-pattern opacity (`cons`, `list`, `vec`, `record`, struct/ADT, `:`, `or`).
pub fn xae_t18b_chk_pat_opaque(pat: Val, sty: Val, arm_idx: i64, smap: Val, tpset: Val, ctx: Val) -> bool {
    let dyn_tn = xae_t18b_dyn_trait_in(sty, smap, tpset, 0);
    let pure_tn = xae_t18b_pure_dyn_trait(sty, smap, tpset, 0);
    if vecp(pat) {
        if al_truthy(&(xae_t18b_has_forged_dyn_p(pat))) {
            xae_raise("Type error: dyn values are built only by pack-dyn")
        } else if (!dyn_tn.is_none()) {
            xae_t18b_opaque_err(dyn_tn, ctx)
        } else {
            true
        }
    } else if (!(pairp(pat) && symbolp(head(pat)) && (!head(pat).is_none()))) {
        true
    } else {
        let hn = string_downcase(head(pat).to_string());
        let fnm = al_vec_get_or(ctx, 4, None);
        if (hn == "quote") {
            if al_truthy(&(xae_t18b_has_forged_dyn_p(tail(pat)))) {
                xae_raise("Type error: dyn values are built only by pack-dyn")
            } else {
                true
            }
        } else if (hn == "__xa_vec_lit") {
            if al_truthy(&(xae_t18b_has_forged_dyn_p(tail(pat)))) {
                xae_raise("Type error: dyn values are built only by pack-dyn")
            } else if (!dyn_tn.is_none()) {
                xae_t18b_opaque_err(dyn_tn, ctx)
            } else {
                true
            }
        } else if (hn == "or") {
            xae_t18b_chk_pats_opaque(tail(pat), sty, arm_idx, smap, tpset, ctx)
        } else if (hn == "vec") {
            if (!dyn_tn.is_none()) {
                xae_t18b_opaque_err(dyn_tn, ctx)
            } else {
                xae_t18b_chk_vec_subpats(tail(pat), sty, arm_idx, smap, tpset, ctx)
            }
        } else if ((hn == ":") && pairp(tail(pat)) && pairp(tail(tail(pat)))) {
            let sub = head(tail(pat));
            let rty = nth(2, pat);
            if ((!dyn_tn.is_none()) && al_truthy(&(xae_t18b_ty_vec_like_p(rty, smap, tpset, 0)))) {
                xae_t18b_opaque_err(dyn_tn, ctx)
            } else if ((!pure_tn.is_none()) && al_truthy(&(xae_t18b_ty_rec_or_map_p(rty, smap, tpset)))) {
                xae_raise(concat("Type error", (if fnm.is_none() { "" } else { concat(" in ", fnm) }), ": match arm ", arm_idx.to_string(), " (", xae_format_sexp(pat), ") can never match struct: dyn:", xae_t18b_dyn_nom(pure_tn)))
            } else {
                xae_t18b_chk_pat_opaque(sub, sty, arm_idx, smap, tpset, ctx)
            }
        } else if (hn == "record") {
            if (!pure_tn.is_none()) {
                xae_raise(concat("Type error", (if fnm.is_none() { "" } else { concat(" in ", fnm) }), ": match arm ", arm_idx.to_string(), " (", xae_format_sexp(pat), ") can never match struct: dyn:", xae_t18b_dyn_nom(pure_tn)))
            } else {
                xae_t18b_chk_rec_subpats(tail(pat), sty, arm_idx, smap, tpset, ctx)
            }
        } else {
            xae_t18b_chk_nested_pat(hn, tail(pat), sty, arm_idx, smap, tpset, ctx)
        }
    }
}

/// Applies `xae-t18b-chk-pat-opaque` across every alternative of an `or` pattern.
// local
fn xae_t18b_chk_pats_opaque(ps: Val, sty: Val, arm_idx: i64, smap: Val, tpset: Val, ctx: Val) -> bool {
    if (!pairp(ps)) {
        true
    } else {
        xae_t18b_chk_pat_opaque(head(ps), sty, arm_idx, smap, tpset, ctx);
        xae_t18b_chk_pats_opaque(tail(ps), sty, arm_idx, smap, tpset, ctx)
    }
}

/// Checks paired sub-patterns against corresponding element types (or nil when the type list ends).
// local
fn xae_t18b_chk_zip_pats(ps: Val, ts: Val, arm_idx: i64, smap: Val, tpset: Val, ctx: Val) -> bool {
    if (!pairp(ps)) {
        true
    } else {
        xae_t18b_chk_pat_opaque(head(ps), (if pairp(ts) { head(ts) } else { None }), arm_idx, smap, tpset, ctx);
        xae_t18b_chk_zip_pats(tail(ps), (if pairp(ts) { tail(ts) } else { None }), arm_idx, smap, tpset, ctx)
    }
}

/// Checks every sub-pattern in `ps` against one uniform element type `ety`.
// local
fn xae_t18b_chk_all_pats(ps: Val, ety: Val, arm_idx: i64, smap: Val, tpset: Val, ctx: Val) -> bool {
    if (!pairp(ps)) {
        true
    } else {
        xae_t18b_chk_pat_opaque(head(ps), ety, arm_idx, smap, tpset, ctx);
        xae_t18b_chk_all_pats(tail(ps), ety, arm_idx, smap, tpset, ctx)
    }
}

/// Descends into `(vec p ...)` sub-patterns using element/tuple types from expanded `sty`.
// local
fn xae_t18b_chk_vec_subpats(ps: Val, sty: Val, arm_idx: i64, smap: Val, tpset: Val, ctx: Val) -> bool {
    let u = if sty.is_none() {
        None
    } else {
        xae_expand_type(xae_t12_unwrap_opt(sty), smap, tpset, HashMap::new(), HashMap::new())
    };
    let ch = if (pairp(u) && symbolp(head(u)) && (!head(u).is_none())) {
        xae_unbang_type_str(head(u))
    } else {
        ""
    };
    if (((ch == "vec") || (ch == "vector")) && pairp(tail(u))) {
        xae_t18b_chk_all_pats(ps, head(tail(u)), arm_idx, smap, tpset, ctx)
    } else if (ch == "tuple") {
        xae_t18b_chk_zip_pats(ps, tail(u), arm_idx, smap, tpset, ctx)
    } else {
        xae_t18b_chk_all_pats(ps, None, arm_idx, smap, tpset, ctx)
    }
}

/// Descends into `(record f ...)` field sub-patterns using field types from an expanded record or map `sty`.
// local
fn xae_t18b_chk_rec_subpats(fargs: Val, sty: Val, arm_idx: i64, smap: Val, tpset: Val, ctx: Val) -> bool {
    if (!pairp(fargs)) {
        true
    } else {
        let u = if sty.is_none() {
            None
        } else {
            xae_expand_type(xae_t12_unwrap_opt(sty), smap, tpset, HashMap::new(), HashMap::new())
        };
        let ch = if (pairp(u) && symbolp(head(u)) && (!head(u).is_none())) {
            xae_unbang_type_str(head(u))
        } else {
            ""
        };
        let rfs = (if al_truthy(&(xae_t15_record_head_p(ch))) { al_at(xae_t15_parse_record(u), 1) } else { None });
        let mvt = (if ((ch == "map") && pairp(tail(tail(u)))) { vec![sym("?"), nth(2, u)] } else { None });
        xae_t18b_chk_rec_fargs(fargs, rfs, mvt, arm_idx, smap, tpset, ctx)
    }
}

/// Walks raw record pattern entries checking `(:k sub)` and `(:k :opt sub)` sub-patterns against their field types.
// local
fn xae_t18b_chk_rec_fargs(fargs: Val, rfs: Val, mvt: Val, arm_idx: i64, smap: Val, tpset: Val, ctx: Val) -> bool {
    if (!pairp(fargs)) {
        true
    } else {
        let el = head(fargs);
        if (pairp(el) && al_truthy(&(xae_proper_list_p(el))) && symbolp(head(el)) && (!head(el).is_none())) {
            let n = xae_proper_list_len_loop(el, 0);
            let kw = string_downcase(head(el).to_string());
            let ft0 = (if rfs.is_none() { mvt } else { xae_t18b_rec_fty(rfs, kw, None) });
            if ((n == 2) && (!al_truthy(&(xae_t18_opt_kw_p(head(tail(el))))))) {
                xae_t18b_chk_pat_opaque(head(tail(el)), ft0, arm_idx, smap, tpset, ctx);
            } else if ((n == 3) && al_truthy(&(xae_t18_opt_kw_p(head(tail(el)))))) {
                xae_t18b_chk_pat_opaque(nth(2, el), (if ft0.is_none() { None } else { vec![sym("?"), ft0] }), arm_idx, smap, tpset, ctx);
            } else {
                true;
            }
        } else {
            true;
        }
        xae_t18b_chk_rec_fargs(tail(fargs), rfs, mvt, arm_idx, smap, tpset, ctx)
    }
}

/// Descends into `cons`, `list`, and struct/ADT constructor sub-patterns using component types from expanded `sty`.
// local
fn xae_t18b_chk_nested_pat(hn: String, args: Val, sty: Val, arm_idx: i64, smap: Val, tpset: Val, ctx: Val) -> bool {
    let u = if sty.is_none() {
        None
    } else {
        xae_expand_type(xae_t12_unwrap_opt(sty), smap, tpset, HashMap::new(), HashMap::new())
    };
    let ch = if (pairp(u) && symbolp(head(u)) && (!head(u).is_none())) {
        xae_unbang_type_str(head(u))
    } else {
        ""
    };
    if ((hn == "cons") && pairp(args) && pairp(tail(args))) {
        if ((ch == "list") && pairp(tail(u))) {
            xae_t18b_chk_pat_opaque(head(args), head(tail(u)), arm_idx, smap, tpset, ctx);
            xae_t18b_chk_pat_opaque(head(tail(args)), u, arm_idx, smap, tpset, ctx)
        } else if ((ch == "pair") && pairp(tail(tail(u)))) {
            xae_t18b_chk_pat_opaque(head(args), head(tail(u)), arm_idx, smap, tpset, ctx);
            xae_t18b_chk_pat_opaque(head(tail(args)), nth(2, u), arm_idx, smap, tpset, ctx)
        } else {
            xae_t18b_chk_all_pats(args, None, arm_idx, smap, tpset, ctx)
        }
    } else if (hn == "list") {
        xae_t18b_chk_all_pats(args, (if ((ch == "list") && pairp(tail(u))) { head(tail(u)) } else { None }), arm_idx, smap, tpset, ctx)
    } else {
        let sctors = al_at(ctx, 2);
        let mp = xae_split_mod_prefix(hn);
        let crec = al_or(sctors.get(concat(head(mp), "make-", tail(mp))), || sctors.get(hn));
        let ftys = (if crec.is_none() { None } else { (if (pairp(al_at(crec, 1)) &&
            pairp(u) &&
            (ch == al_at(crec, 0)) &&
            (xae_proper_list_len_loop(al_at(crec, 1), 0) == xae_proper_list_len_loop(tail(u), 0))) { xae_t15_subst_many_list(
            al_at(crec, 2),
            xae_t18b_zip_binds(al_at(crec, 1), tail(u), HashMap::new()),
            None
        ) } else { al_at(crec, 2) }) });
        xae_t18b_chk_zip_pats(args, ftys, arm_idx, smap, tpset, ctx)
    }
}

