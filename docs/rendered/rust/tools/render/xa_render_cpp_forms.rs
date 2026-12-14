// [Alien pure view (rust) | 113 fns, 0 structs | 0 effectful]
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

/// Compile a `(vec ...)` match pattern into a C++20 `al_is_vec` + length check conjoined with element predicates.
pub fn xar_cpp_pat_vec(pats: Val, idx: Val, n: Val, scrut: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(pats)) {
        let hdr = concat("al_is_vec(", scrut, ") && (al_len(", scrut, ") == ", xar_cpp_int_lit(n), ")");
        concat("(", string_join(cons(hdr, reverse(acc)), " && "), ")")
    } else {
        xar_cpp_pat_vec(tail(pats), al_wrap((idx + 1)), n, scrut, env, stbl, cons(
            xar_cpp_pat_cond(head(pats), concat("al_at_c<", idx.to_string(), ">(", scrut, ")"), env, stbl),
            acc
        ))
    }
}

/// Check whether a C++20 scrutinee variable has a known static `std::variant` ADT type owning variant `hn`.
pub fn xar_cpp_scrut_is_variant_p(scrut: Val, hn: Val, env: Val, stbl: Val) -> Val {
    if stbl.is_none() {
        None
    } else {
        let (ak, _bk, _m, _tm) = xar_resolve_adt_var(hn, env, stbl);
        let adt_tname = (if ak.is_none() { None } else { stbl.get(concat("__cpp_vowner_", ak)) });
        let lt = stbl.get(concat("__cpp_ltype_", scrut));
        if stringp(adt_tname) {
            if stringp(lt) {
                if (!(stbl.contains_key(concat("__cpp_single_", ak)))) {
                    xar_cpp_type_matches_p(lt, adt_tname)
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
}

/// Format a C++20 field access over a pointer `v->field` or value `v.field`.
pub fn xar_cpp_field_access(base: Val, is_ptr: Val, raw_field: Val, kw: Val) -> Val {
    concat(base, (if al_truthy(&(is_ptr)) { "->" } else { "." }), xar_cpp_sanitize_ident(raw_field, kw))
}

/// Test whether field `raw-field` on struct/variant `hn` was boxed in `AlBox<T>` during prescan.
pub fn xar_cpp_pat_field_boxed_p(hn: Val, raw_field: Val, env: Val, stbl: Val) -> Val {
    if (stbl.is_none() || hn.is_none()) {
        None
    } else {
        let bx = stbl.get("__cpp_acc_boxed");
        if bx.is_none() {
            None
        } else {
            let flow = string_downcase(raw_field);
            let cm = xar_env_curmod(env);
            let (tmod, mem) = xar_resolve_mod_sym(hn, true, env, stbl);
            let base = if (!tmod.is_none()) {
                concat(tmod, "/", string_downcase(mem), "-", flow)
            } else {
                concat(string_downcase(hn), "-", flow)
            };
            let cm_key = (if ((!tmod.is_none()) || cm.is_none()) { None } else { concat(cm, "/", base) });
            (bx.contains_key(base) || ((!cm_key.is_none()) && bx.contains_key(cm_key)))
        }
    }
}

/// Compile struct/ADT pattern sub-patterns into C++20 field predicates over a bound pointer or direct struct.
pub fn xar_cpp_pat_struct_fields_direct(fields: Val, args: Val, base: Val, is_ptr: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if ((!pairp(fields)) || (!pairp(args))) {
        reverse(acc)
    } else {
        let facc = xar_cpp_field_access(base, is_ptr, head(fields).to_string(), xar_cpp_stbl_kw(stbl));
        let sub = xar_cpp_pat_cond(head(args), facc, env, stbl);
        xar_cpp_pat_struct_fields_direct(tail(fields), tail(args), base, is_ptr, env, stbl, (if (sub == "true") { acc } else { cons(sub, acc) }))
    }
}

/// Compile a nested struct/ADT variant pattern into a C++20 `al_get_if<T>` predicate conjoined with field predicates.
pub fn xar_cpp_pat_struct(hn: Val, fields: Val, args: Val, scrut: Val, env: Val, stbl: Val) -> Val {
    let kw = xar_cpp_stbl_kw(stbl);
    let sname = xar_cpp_pat_struct_name(hn, scrut, env, stbl, kw);
    let is_single = xar_cpp_single_adt_p(hn, env, stbl);
    let direct = (if al_truthy(&(is_single)) { xar_cpp_scrut_is_struct_p(scrut, sname, stbl) } else { None });
    let use_std = xar_cpp_scrut_is_variant_p(scrut, hn, env, stbl);
    let get_expr = if al_truthy(&(use_std)) {
        concat("std::get_if<", sname, ">(&", scrut, ")")
    } else {
        concat("al_get_if<", sname, ">(", scrut, ")")
    };
    let hdr = (if al_truthy(&(direct)) { "true" } else { concat("(", get_expr, " != nullptr)") });
    let base = (if al_truthy(&(direct)) { scrut } else { concat("(*", get_expr, ")") });
    let subs = xar_cpp_pat_struct_fields_direct(fields, args, base, None, env, stbl, None);
    if subs.is_none() {
        hdr
    } else if al_truthy(&(direct)) {
        if tail(subs).is_none() {
            head(subs)
        } else {
            concat("(", string_join(subs, " && "), ")")
        }
    } else {
        concat("(", string_join(cons(hdr, subs), " && "), ")")
    }
}

/// Compile a quoted literal pattern into a C++20 equality test.
pub fn xar_cpp_pat_quote_eq(q: Val, scrut: Val) -> Val {
    if q.is_none() {
        concat("al_is_null(", scrut, ")")
    } else if al_eq(q, true) {
        concat("al_eq(", scrut, ", true)")
    } else if (numberp(q) || al_truthy(&(xar_finite_f64_p(q))) || stringp(q) || symbolp(q)) {
        concat("al_eq(", scrut, ", ", xar_cpp_render_quote(q), ")")
    } else {
        concat("al_equal(", scrut, ", ", xar_cpp_render_quote(q), ")")
    }
}

/// Compile a single Alien `match` pattern into a C++20 boolean predicate expression over `scrut`, using `al_eq` for literal arms.
pub fn xar_cpp_pat_cond(pat: Val, scrut: Val, env: Val, stbl: Val) -> Val {
    let null_fn = if ((!stbl.is_none()) && al_truthy(&(stbl.get(concat("__cpp_is_list_", scrut))))) {
        "al_list_empty("
    } else {
        "al_is_null("
    };
    if pat.is_none() {
        concat(null_fn, scrut, ")")
    } else if al_eq(pat, true) {
        concat("al_eq(", scrut, ", true)")
    } else if numberp(pat) {
        concat("al_eq(", scrut, ", ", xar_cpp_int_lit(pat), ")")
    } else if f64p(pat) {
        if al_truthy(&(xar_finite_f64_p(pat))) {
            concat("al_eq(", scrut, ", ", xar_cpp_f64_lit(pat), ")")
        } else {
            concat("al_equal(", scrut, ", ", xar_cpp_f64_lit(pat), ")")
        }
    } else if stringp(pat) {
        concat("al_equal(", scrut, ", ", xar_cpp_escape_str(pat), ")")
    } else if symbolp(pat) {
        let nm = pat.to_string();
        if (nm == "nil") {
            concat(null_fn, scrut, ")")
        } else if (nm == "t") {
            concat("al_eq(", scrut, ", true)")
        } else if al_truthy(&(xar_cpp_keyword_sym_p(nm))) {
            concat("al_eq(", scrut, ", al_sym(", xar_cpp_escape_str(nm), "))")
        } else if al_truthy(&(xar_adt_zero_field_in_p(pat, env, stbl))) {
            xar_cpp_pat_struct(nm, None, None, scrut, env, stbl)
        } else {
            "true"
        }
    } else if (!pairp(pat)) {
        "true"
    } else if (symbolp(head(pat)) && al_eq(head(pat), sym("quote"))) {
        if head(tail(pat)).is_none() {
            concat(null_fn, scrut, ")")
        } else {
            xar_cpp_pat_quote_eq(head(tail(pat)), scrut)
        }
    } else if (symbolp(head(pat)) && al_eq(head(pat), sym("__xa_vec_lit"))) {
        concat("al_equal(", scrut, ", ", xar_cpp_render_quote(pat), ")")
    } else if symbolp(head(pat)) {
        let hn = head(pat).to_string();
        let args = tail(pat);
        if (hn == "or") {
            xar_cpp_pat_or(args, scrut, env, stbl, None)
        } else if (hn == "cons") {
            if (xar_proper_list_len(args) == 2) {
                concat("(al_is_pair(", scrut, ") && ", xar_cpp_pat_cond(head(args), concat("al_head(", scrut, ")"), env, stbl), " && ", xar_cpp_pat_cond(head(tail(args)), concat("al_tail(", scrut, ")"), env, stbl), ")")
            } else {
                "false"
            }
        } else if (hn == "list") {
            xar_cpp_pat_list(args, scrut, env, stbl)
        } else if (hn == "vec") {
            xar_cpp_pat_vec(args, 0, xar_proper_list_len(args), scrut, env, stbl, None)
        } else if al_truthy(&(xar_stbl_has_in_p(hn, env, stbl))) {
            xar_cpp_pat_struct(hn, xar_stbl_get_fields_in(hn, env, stbl), args, scrut, env, stbl)
        } else {
            "false"
        }
    } else {
        "false"
    }
}

/// Collect pattern variable bindings from a `(vec ...)` pattern using indexed `al_at_c<idx>(scrut)` accessors.
pub fn xar_cpp_pat_collect_vec_binds(pats: Val, idx: Val, access: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(pats)) {
        acc
    } else {
        xar_cpp_pat_collect_vec_binds(tail(pats), al_wrap((idx + 1)), access, env, stbl, xar_cpp_pat_collect_binds(head(pats), concat("al_at_c<", idx.to_string(), ">(", access, ")"), env, stbl, acc))
    }
}

/// Collect pattern variable bindings from struct/ADT fields over a bound pointer (`v->f`) or value (`v.f`), marking boxed fields.
pub fn xar_cpp_pat_collect_struct_binds_direct(hn: Val, fields: Val, args: Val, base: Val, is_ptr: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if ((!pairp(fields)) || (!pairp(args))) {
        acc
    } else {
        let fraw = head(fields).to_string();
        let facc = xar_cpp_field_access(base, is_ptr, fraw, xar_cpp_stbl_kw(stbl));
        let p = head(args);
        let acc2 = if (symbolp(p) &&
                (!(p.to_string() == "_")) &&
                (!(p.to_string() == "nil")) &&
                (!(p.to_string() == "t")) &&
                (!al_truthy(&(xar_cpp_keyword_sym_p(p.to_string())))) &&
                (!(al_truthy(&(xar_adt_zero_field_in_p(p, env, stbl)))))) {
            cons(vec![p, facc, xar_cpp_pat_field_boxed_p(hn, fraw, env, stbl)], acc)
        } else {
            xar_cpp_pat_collect_binds(p, facc, env, stbl, acc)
        };
        xar_cpp_pat_collect_struct_binds_direct(hn, tail(fields), tail(args), base, is_ptr, env, stbl, acc2)
    }
}

/// Walk a `match` pattern and accumulate `#(var access-expr is-boxed)` triples for every non-wildcard pattern variable.
pub fn xar_cpp_pat_collect_binds(pat: Val, access: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
        acc
    } else if symbolp(pat) {
        let nm = pat.to_string();
        if ((nm == "_") ||
            (nm == "nil") ||
            (nm == "t") ||
            al_truthy(&(xar_cpp_keyword_sym_p(nm))) ||
            al_truthy(&(xar_adt_zero_field_in_p(pat, env, stbl)))) {
            acc
        } else {
            cons(vec![pat, access, None], acc)
        }
    } else if (!pairp(pat)) {
        acc
    } else if (symbolp(head(pat)) &&
        (al_eq(head(pat), sym("quote")) ||
            al_eq(head(pat), sym("__xa_vec_lit")) ||
            al_eq(head(pat), sym("or")))) {
        acc
    } else if symbolp(head(pat)) {
        let hn = head(pat).to_string();
        let args = tail(pat);
        if ((hn == "cons") && (xar_proper_list_len(args) == 2)) {
            xar_cpp_pat_collect_binds(head(tail(args)), concat("al_tail(", access, ")"), env, stbl, xar_cpp_pat_collect_binds(head(args), concat("al_head(", access, ")"), env, stbl, acc))
        } else if (hn == "list") {
            xar_cpp_pat_collect_list_binds(args, access, env, stbl, acc)
        } else if (hn == "vec") {
            xar_cpp_pat_collect_vec_binds(args, 0, access, env, stbl, acc)
        } else if al_truthy(&(xar_stbl_has_in_p(hn, env, stbl))) {
            let sname = xar_cpp_pat_struct_name(hn, access, env, stbl, xar_cpp_stbl_kw(stbl));
            let is_single = xar_cpp_single_adt_p(hn, env, stbl);
            let direct = (if al_truthy(&(is_single)) { xar_cpp_scrut_is_struct_p(access, sname, stbl) } else { None });
            let use_std = xar_cpp_scrut_is_variant_p(access, hn, env, stbl);
            let base = (if al_truthy(&(direct)) { access } else { (if al_truthy(&(use_std)) { concat("(*std::get_if<", sname, ">(&", access, "))") } else { concat("(*al_get_if<", sname, ">(", access, "))") }) });
            xar_cpp_pat_collect_struct_binds_direct(hn, xar_stbl_get_fields_in(hn, env, stbl), args, base, None, env, stbl, acc)
        } else {
            acc
        }
    } else {
        acc
    }
}

/// Test whether raw symbol name starts with `_` (intentional unused binder convention) so C++20 emits `[[maybe_unused]]`.
pub fn xar_cpp_under_prefixed_p(sym_2: Val) -> Val {
    if symbolp(sym_2) {
        {
            let s = sym_2.to_string();
            ((s.len() > 1) && (al_at(s, 0) == 95))
        }
    } else {
        None
    }
}

/// Emit pattern variable bindings for a C++20 `match` arm, unwrapping `AlBox<std::variant<...>>` via `al_unbox` and respecting `setq` mutability and `[[maybe_unused]]`.
pub fn xar_cpp_emit_pat_binds(bnds: Val, lvl: Val, env: Val, stbl: Val, body_refs: Val, acc: Val) -> Val {
    if bnds.is_none() {
        (env, stbl, bytes_concat(reverse(acc)))
    } else {
        let b = head(bnds);
        let sym_2 = al_at(b, 0);
        let rhs0 = al_at(b, 1);
        let is_box = al_at(b, 2);
        let rhs = (if al_truthy(&(is_box)) { concat("al_unbox(", rhs0, ")") } else { rhs0 });
        let pad = xar_cpp_indent(lvl);
        let is_mut = xar_cpp_sym_mut_in_p(sym_2, stbl);
        let is_unused = al_or(
            xar_cpp_under_prefixed_p(sym_2),
            || ((!body_refs.is_none()) && (symbolp(sym_2) && (!body_refs.contains_key(sym_2.to_string()))))
        );
        let mu_pfx = (if al_truthy(&(is_unused)) { "[[maybe_unused]] " } else { "" });
        let c_pfx = (if al_truthy(&(is_mut)) { "" } else { "const " });
        let (nm, env2) = xar_cpp_env_alloc(sym_2, env);
        let stbl2 = if (al_truthy(&(is_box)) && (!stbl.is_none())) {
            map_put(stbl, concat("__cpp_ltype_", nm), "AlBox<>")
        } else {
            stbl
        };
        xar_cpp_emit_pat_binds(tail(bnds), lvl, env2, stbl2, body_refs, cons(concat(pad, mu_pfx, c_pfx, "auto ", nm, " = ", rhs, ";\n"), acc))
    }
}

/// Inspect whether a top-level `match` pattern is a direct struct or ADT variant pattern for `std::get_if`/`al_get_if`.
pub fn xar_cpp_match_struct_pat_info(pat: Val, scrut: Val, env: Val, stbl: Val) -> Val {
    let kw = xar_cpp_stbl_kw(stbl);
    if (symbolp(pat) && al_truthy(&(xar_adt_zero_field_in_p(pat, env, stbl)))) {
        let hn = pat.to_string();
        let sname = xar_cpp_pat_struct_name(hn, scrut, env, stbl, kw);
        let is_single = xar_cpp_single_adt_p(hn, env, stbl);
        let direct = (if al_truthy(&(is_single)) { xar_cpp_scrut_is_struct_p(scrut, sname, stbl) } else { None });
        let use_std = xar_cpp_scrut_is_variant_p(scrut, hn, env, stbl);
        (true, hn, sname, None, None, direct, use_std)
    } else if (pairp(pat) &&
        symbolp(head(pat)) &&
        al_truthy(&(xar_stbl_has_in_p(head(pat).to_string(), env, stbl)))) {
        let hn = head(pat).to_string();
        let sname = xar_cpp_pat_struct_name(hn, scrut, env, stbl, kw);
        let fields = xar_stbl_get_fields_in(hn, env, stbl);
        let is_single = xar_cpp_single_adt_p(hn, env, stbl);
        let direct = (if al_truthy(&(is_single)) { xar_cpp_scrut_is_struct_p(scrut, sname, stbl) } else { None });
        let use_std = xar_cpp_scrut_is_variant_p(scrut, hn, env, stbl);
        (true, hn, sname, fields, tail(pat), direct, use_std)
    } else {
        (None, None, None, None, None, None, None)
    }
}

/// Non-truncating whitespace flattener for inline C++20 guard lambdas that preserves spaces inside string literals.
pub fn xar_cpp_flatten_ws_loop(s: Val, i: Val, n: Val, seg: Val, in_str: Val, esc: Val, in_ws: Val, acc: Val) -> Val {
    if (i >= n) {
        let acc2 = if ((!al_truthy(&(in_ws))) && (i > seg)) {
            cons((&s[seg..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
        } else {
            acc
        };
        let acc3 = (if (pairp(acc2) && (head(acc2) == " ")) { tail(acc2) } else { acc2 });
        bytes_concat(reverse(acc3))
    } else {
        let cc = al_at(s, i);
        if al_truthy(&(in_str)) {
            if al_truthy(&(esc)) {
                xar_cpp_flatten_ws_loop(s, al_wrap((i + 1)), n, seg, true, None, None, acc)
            } else if (cc == 92) {
                xar_cpp_flatten_ws_loop(s, al_wrap((i + 1)), n, seg, true, true, None, acc)
            } else if (cc == 34) {
                xar_cpp_flatten_ws_loop(s, al_wrap((i + 1)), n, seg, None, None, None, acc)
            } else {
                xar_cpp_flatten_ws_loop(s, al_wrap((i + 1)), n, seg, true, None, None, acc)
            }
        } else if (cc == 34) {
            xar_cpp_flatten_ws_loop(s, al_wrap((i + 1)), n, seg, true, None, None, acc)
        } else if ((cc == 10) || (cc == 13)) {
            let acc2 = if ((!al_truthy(&(in_ws))) && (i > seg)) {
                cons((&s[seg..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            };
            let acc3 = (if (al_truthy(&(in_ws)) || acc2.is_none()) { acc2 } else { cons(" ", acc2) });
            xar_cpp_flatten_ws_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), None, None, true, acc3)
        } else if (al_truthy(&(in_ws)) && ((cc == 32) || (cc == 9))) {
            xar_cpp_flatten_ws_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), None, None, true, acc)
        } else {
            xar_cpp_flatten_ws_loop(s, al_wrap((i + 1)), n, (if al_truthy(&(in_ws)) { i } else { seg }), None, None, None, acc)
        }
    }
}

/// Flatten multi-line C++20 statements onto a single line without any length truncation.
pub fn xar_cpp_flatten_ws(s: Val) -> Val {
    xar_cpp_flatten_ws_loop(s, 0, s.len(), 0, None, None, true, None)
}

/// Render a `:when` guard expression with pattern bindings available inside a non-truncating C++20 IIFE predicate.
pub fn xar_cpp_render_guard_with_binds(guard: Val, bnds: Val, env: Val, stbl: Val) -> Val {
    if bnds.is_none() {
        xar_cpp_render_cond(guard, env, stbl)
    } else {
        let grefs = xar_cpp_collect_form_refs(guard, HashMap::new());
        let cap = xar_cpp_cap_ref(stbl);
        let stbl_in = xar_cpp_stbl_in_fn(stbl);
        let (env2, stbl2, bnd_s) = xar_cpp_emit_pat_binds(bnds, 0, env, stbl_in, grefs, None);
        let gstr = xar_cpp_render_cond(guard, env2, stbl2);
        concat(cap, "() -> bool { ", xar_cpp_flatten_ws(bnd_s), " return ", gstr, "; }()")
    }
}

/// Emit a C++20 fallback statement when a `match`, `cond`, or `if` block ends without matching in return mode.
pub fn xar_cpp_emit_nil_fallback(mode: Val, lvl: Val, env: Val, stbl: Val, _multi_ret: Val) -> Val {
    let pad = xar_cpp_indent(lvl);
    let rty0 = (if stbl.is_none() { None } else { stbl.get("__cpp_cur_ret_ty") });
    let rty = xar_cpp_resolve_alias(rty0, env, stbl);
    if (mode == "void") {
        ""
    } else if (stringp(rty) && al_truthy(&(string_eq_at(rty, 0, "std::optional<")))) {
        concat(pad, "return std::nullopt;\n")
    } else if (stringp(rty) && (rty == "bool")) {
        concat(pad, "return false;\n")
    } else if (mode == "ret-typed") {
        concat(pad, "return {};\n")
    } else {
        concat(pad, "return nullptr;\n")
    }
}

/// Emit C++20 `if` arms for expanded alternatives of a guarded `(or ...)` pattern.
pub fn xar_cpp_render_match_or_guarded(scrut: Val, alts: Val, guard: Val, body: Val, rem: Val, mode: Val, lvl: Val, env: Val, stbl: Val, first: Val, is_adt: Val, multi_ret: Val, done_var: Val, prev_conds: Val, acc: Val) -> Val {
    if alts.is_none() {
        let acc2 = (if al_truthy(&(first)) { acc } else { cons(concat(xar_cpp_indent(lvl), "}\n"), acc) });
        xar_cpp_render_match_clauses_loop(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, done_var, acc2)
    } else {
        let pat = head(alts);
        let is_wild = if al_eq(pat, sym("_")) {
            true
        } else {
            (if al_truthy(&(is_adt)) { al_eq(pat, true) } else { None })
        };
        let cond_base = (if al_truthy(&(is_wild)) { "true" } else { xar_cpp_pat_cond(pat, scrut, env, stbl) });
        let base_true = (cond_base == "true");
        let pad = xar_cpp_indent(lvl);
        let bnds = if al_truthy(&(is_wild)) {
            None
        } else {
            reverse(xar_cpp_pat_collect_binds(pat, scrut, env, stbl, None))
        };
        let brefs = xar_cpp_collect_form_refs(body, HashMap::new());
        let (env2, stbl2, bnd_s) = xar_cpp_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, stbl, brefs, None);
        let gstr = xar_cpp_render_guard_with_binds(guard, bnds, env, stbl);
        let c1 = (if al_truthy(&(base_true)) { gstr } else { concat(cond_base, " && ", gstr) });
        let c2 = xar_prepend_prev_negs(prev_conds, c1, "go");
        let c3 = (if done_var.is_none() { c2 } else { concat("!", done_var, " && (", c2, ")") });
        let cond_s = xar_indent_cont(c3, pad);
        let mark = if done_var.is_none() {
            ""
        } else {
            concat(xar_cpp_indent(al_wrap((lvl + 1))), done_var, " = true;\n")
        };
        let bstr = xar_cpp_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl2, multi_ret, None);
        let hdr = concat(pad, (if al_truthy(&(first)) { "if (" } else { "} else if (" }), cond_s, ") {\n");
        xar_cpp_render_match_or_guarded(scrut, tail(alts), guard, body, rem, mode, lvl, env, stbl, None, is_adt, multi_ret, done_var, cons(cond_base, prev_conds), cons(bstr, cons(mark, cons(bnd_s, cons(hdr, acc)))))
    }
}

/// Check whether any clause in a `match` clause list carries a `:when` guard (used to add `done` flag in void mode).
pub fn xar_cpp_match_has_guard_p(clauses: Val) -> Val {
    if (!pairp(clauses)) {
        None
    } else if (!pairp(head(clauses))) {
        xar_cpp_match_has_guard_p(tail(clauses))
    } else {
        let (_p, has_g, _g, _b) = xar_split_match_clause(head(clauses));
        if al_truthy(&(has_g)) {
            true
        } else {
            xar_cpp_match_has_guard_p(tail(clauses))
        }
    }
}

/// Emit sequential C++20 `if` blocks for `match` clauses using `std::get_if<...>(&scrut)` / `al_get_if<...>(scrut)`.
pub fn xar_cpp_render_match_clauses_loop(scrut: Val, clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, is_adt: Val, multi_ret: Val, done_var: Val, acc: Val) -> Val {
    if (!pairp(clauses)) {
        bytes_concat(reverse(cons(xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret), acc)))
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_cpp_render_match_clauses_loop(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, done_var, acc)
        } else {
            let (pat, has_g, guard, raw_body) = xar_split_match_clause(cl);
            let body = (if raw_body.is_none() { vec![None] } else { raw_body });
            if al_truthy(&(xar_pat_has_or_binds_in_p(pat, env, stbl))) {
                let alts = xar_pat_expand_ors_in(pat, env, stbl);
                if al_truthy(&(has_g)) {
                    xar_cpp_render_match_or_guarded(scrut, alts, guard, body, rem, mode, lvl, env, stbl, true, is_adt, multi_ret, done_var, None, acc)
                } else {
                    xar_cpp_render_match_clauses_loop(scrut, xar_or_plain_clauses(alts, body, rem), mode, lvl, env, stbl, is_adt, multi_ret, done_var, acc)
                }
            } else {
                let is_wild = if al_eq(pat, sym("_")) {
                    true
                } else {
                    (if al_truthy(&(is_adt)) { al_eq(pat, true) } else { None })
                };
                let pad = xar_cpp_indent(lvl);
                let pad1 = xar_cpp_indent(al_wrap((lvl + 1)));
                let pad2 = xar_cpp_indent(al_wrap((lvl + 2)));
                let mark1 = (if done_var.is_none() { "" } else { concat(pad1, done_var, " = true;\n") });
                let mark2 = (if done_var.is_none() { "" } else { concat(pad2, done_var, " = true;\n") });
                let done_pfx = (if done_var.is_none() { "" } else { concat("!", done_var, " && ") });
                let brefs = (if al_truthy(&(is_wild)) { HashMap::new() } else { (if al_truthy(&(has_g)) { xar_cpp_collect_form_refs(guard, xar_cpp_collect_form_refs(body, HashMap::new())) } else { xar_cpp_collect_form_refs(body, HashMap::new()) }) });
                let (is_sp, sp_hn, sname, fields, pargs, direct, use_std) = if al_truthy(&(is_wild)) {
    (None, None, None, None, None, None, None)
} else {
    xar_cpp_match_struct_pat_info(pat, scrut, env, stbl)
};
                if al_truthy(&(is_sp)) {
                    if al_truthy(&(direct)) {
                        let sub_conds = xar_cpp_pat_struct_fields_direct(fields, pargs, scrut, None, env, stbl, None);
                        let bnds = reverse(xar_cpp_pat_collect_struct_binds_direct(sp_hn, fields, pargs, scrut, None, env, stbl, None));
                        if (sub_conds.is_none() && (!al_truthy(&(has_g))) && done_var.is_none()) {
                            let (env2, stbl2, bs0) = xar_cpp_emit_pat_binds(bnds, lvl, env, stbl, brefs, None);
                            let b0 = xar_cpp_render_stmts(body, mode, lvl, env2, stbl2, multi_ret, None);
                            bytes_concat(reverse(cons(b0, cons(bs0, acc))))
                        } else {
                            let sub_c = (if sub_conds.is_none() { "true" } else { string_join(sub_conds, " && ") });
                            let full_c = (if done_var.is_none() { sub_c } else { (if (sub_c == "true") { concat("!", done_var) } else { concat("!", done_var, " && (", sub_c, ")") }) });
                            let (env2, stbl2, bnd_s) = xar_cpp_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, stbl, brefs, None);
                            let inner = if al_truthy(&(has_g)) {
                                {
                                    let gstr = xar_indent_cont(xar_cpp_strip_outer_parens(xar_cpp_render_cond(guard, env2, stbl2)), pad1);
                                    let bstr = xar_cpp_render_stmts(body, mode, al_wrap((lvl + 2)), env2, stbl2, multi_ret, None);
                                    concat(bnd_s, pad1, "if (", gstr, ") {\n", mark2, bstr, pad1, "}\n")
                                }
                            } else {
                                concat(bnd_s, mark1, xar_cpp_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl2, multi_ret, None))
                            };
                            let blk = concat(pad, "if (", xar_indent_cont(full_c, pad), ") {\n", inner, pad, "}\n");
                            xar_cpp_render_match_clauses_loop(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, done_var, cons(blk, acc))
                        }
                    } else {
                        let (sv, env_s) = xar_cpp_env_alloc(sym("xar_v"), env);
                        let get_call = if al_truthy(&(use_std)) {
                            concat("std::get_if<", sname, ">(&", scrut, ")")
                        } else {
                            concat("al_get_if<", sname, ">(", scrut, ")")
                        };
                        let sub_conds = xar_cpp_pat_struct_fields_direct(fields, pargs, sv, true, env, stbl, None);
                        let bnds = reverse(xar_cpp_pat_collect_struct_binds_direct(sp_hn, fields, pargs, sv, true, env, stbl, None));
                        let need_void = (sub_conds.is_none() && bnds.is_none());
                        let cond_tail = (if (done_var.is_none() && sub_conds.is_none()) { "" } else { (if sub_conds.is_none() { concat("; !", done_var, " && ", sv, " != nullptr") } else { concat("; ", done_pfx, sv, " != nullptr && ", if tail(sub_conds).is_none() {
                            head(sub_conds)
                        } else {
                            concat("(", string_join(sub_conds, " && "), ")")
                        }) }) });
                        let hdr = concat(pad, "if (const auto* ", sv, " = ", get_call, cond_tail, ") {\n");
                        let (env2, stbl2, bnd_s) = xar_cpp_emit_pat_binds(bnds, al_wrap((lvl + 1)), env_s, stbl, brefs, None);
                        let vvoid = (if al_truthy(&(need_void)) { concat(pad1, "(void)", sv, ";\n") } else { "" });
                        let inner = if al_truthy(&(has_g)) {
                            {
                                let gstr = xar_indent_cont(xar_cpp_strip_outer_parens(xar_cpp_render_cond(guard, env2, stbl2)), pad1);
                                let bstr = xar_cpp_render_stmts(body, mode, al_wrap((lvl + 2)), env2, stbl2, multi_ret, None);
                                concat(vvoid, bnd_s, pad1, "if (", gstr, ") {\n", mark2, bstr, pad1, "}\n")
                            }
                        } else {
                            concat(vvoid, bnd_s, mark1, xar_cpp_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl2, multi_ret, None))
                        };
                        let blk = concat(hdr, inner, pad, "}\n");
                        xar_cpp_render_match_clauses_loop(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, done_var, cons(blk, acc))
                    }
                } else {
                    let cond_base = (if al_truthy(&(is_wild)) { "true" } else { xar_cpp_pat_cond(pat, scrut, env, stbl) });
                    let base_true = (cond_base == "true");
                    let bnds = if al_truthy(&(is_wild)) {
                        None
                    } else {
                        reverse(xar_cpp_pat_collect_binds(pat, scrut, env, stbl, None))
                    };
                    if (al_truthy(&(base_true)) && (!al_truthy(&(has_g))) && done_var.is_none()) {
                        let (env2, stbl2, bs0) = xar_cpp_emit_pat_binds(bnds, lvl, env, stbl, brefs, None);
                        let b0 = xar_cpp_render_stmts(body, mode, lvl, env2, stbl2, multi_ret, None);
                        bytes_concat(reverse(cons(b0, cons(bs0, acc))))
                    } else if (al_truthy(&(base_true)) && (!al_truthy(&(has_g)))) {
                        let (env2, stbl2, bnd_s) = xar_cpp_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, stbl, brefs, None);
                        let bstr = xar_cpp_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl2, multi_ret, None);
                        let blk = concat(pad, "if (!", done_var, ") {\n", bnd_s, mark1, bstr, pad, "}\n");
                        bytes_concat(reverse(cons(blk, acc)))
                    } else if al_truthy(&(base_true)) {
                        let (env2, stbl2, bnd_s) = xar_cpp_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, stbl, brefs, None);
                        let gstr = xar_indent_cont(xar_cpp_strip_outer_parens(xar_cpp_render_cond(guard, env2, stbl2)), pad1);
                        let bstr = xar_cpp_render_stmts(body, mode, al_wrap((lvl + 2)), env2, stbl2, multi_ret, None);
                        let blk = if done_var.is_none() {
                            concat(pad, "{\n", bnd_s, pad1, "if (", gstr, ") {\n", bstr, pad1, "}\n", pad, "}\n")
                        } else {
                            concat(pad, "if (!", done_var, ") {\n", bnd_s, pad1, "if (", gstr, ") {\n", mark2, bstr, pad1, "}\n", pad, "}\n")
                        };
                        xar_cpp_render_match_clauses_loop(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, done_var, cons(blk, acc))
                    } else {
                        let full_c = (if done_var.is_none() { cond_base } else { concat("!", done_var, " && (", cond_base, ")") });
                        let (env2, stbl2, bnd_s) = xar_cpp_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, stbl, brefs, None);
                        let inner = if al_truthy(&(has_g)) {
                            {
                                let gstr = xar_indent_cont(xar_cpp_strip_outer_parens(xar_cpp_render_cond(guard, env2, stbl2)), pad1);
                                let bstr = xar_cpp_render_stmts(body, mode, al_wrap((lvl + 2)), env2, stbl2, multi_ret, None);
                                concat(bnd_s, pad1, "if (", gstr, ") {\n", mark2, bstr, pad1, "}\n")
                            }
                        } else {
                            concat(bnd_s, mark1, xar_cpp_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl2, multi_ret, None))
                        };
                        let blk = concat(pad, "if (", xar_indent_cont(xar_cpp_strip_outer_parens(full_c), pad), ") {\n", inner, pad, "}\n");
                        xar_cpp_render_match_clauses_loop(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, done_var, cons(blk, acc))
                    }
                }
            }
        }
    }
}

/// Emit all clauses for a C++20 `match` statement, introducing a `done` flag when in void mode.
pub fn xar_cpp_render_match_clauses(scrut: Val, clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, is_adt: Val, multi_ret: Val) -> Val {
    if ((mode == "void") && (pairp(tail(clauses)) || al_truthy(&(xar_cpp_match_has_guard_p(clauses))))) {
        let (dv, env2) = xar_cpp_env_alloc(sym("xar_mdone"), env);
        concat(xar_cpp_indent(lvl), "bool ", dv, " = false;\n", xar_cpp_render_match_clauses_loop(scrut, clauses, mode, lvl, env2, stbl, is_adt, multi_ret, dv, None))
    } else {
        xar_cpp_render_match_clauses_loop(scrut, clauses, mode, lvl, env, stbl, is_adt, multi_ret, None, None)
    }
}

/// Pre-scan an AST body once to collect every `(setq sym ...)` target symbol string into a HAMT map for O(1) mutability checks.
pub fn xar_cpp_collect_muts(forms: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else {
        let a = head(forms);
        if symbolp(a) {
            if (al_eq(a, sym("quote")) || al_eq(a, sym("quasiquote"))) {
                acc
            } else if (al_eq(a, sym("setq")) && pairp(tail(forms)) && symbolp(head(tail(forms)))) {
                let s = head(tail(forms)).to_string();
                let acc1 = (if acc.contains_key(s) { acc } else { map_put(acc, s, true) });
                xar_cpp_collect_muts(tail(tail(forms)), acc1)
            } else {
                xar_cpp_collect_muts(tail(forms), acc)
            }
        } else if pairp(a) {
            xar_cpp_collect_muts(tail(forms), xar_cpp_collect_muts(a, acc))
        } else {
            xar_cpp_collect_muts(tail(forms), acc)
        }
    }
}

/// O(1) mutability lookup against the function body's pre-scanned `setq` target map stored in `stbl`.
pub fn xar_cpp_sym_mut_in_p(sym_2: Val, stbl: Val) -> Val {
    if symbolp(sym_2) {
        if (!stbl.is_none()) {
            {
                let m = stbl.get("__cpp_muts");
                ((!m.is_none()) && m.contains_key(sym_2.to_string()))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Emit a rendered C++20 expression as a `return expr;` statement or a void statement.
pub fn xar_cpp_emit_ret_str(s: Val, mode: Val, lvl: Val, _multi_ret: Val) -> Val {
    let pad = xar_cpp_indent(lvl);
    let s2 = xar_indent_cont(s, pad);
    if (mode == "void") {
        concat(pad, "(void)(", s2, ");\n")
    } else {
        concat(pad, "return ", s2, ";\n")
    }
}

/// Format a single C++20 local binding, widening mutable `nullptr` to `AlVal` and marking `_`-prefixed bindings `[[maybe_unused]]`.
pub fn xar_cpp_emit_let_line(nm: Val, rstr: Val, ty_s: Val, is_mut: Val, is_u: Val, is_unused: Val, pad: Val) -> Val {
    let r2 = xar_indent_cont(rstr, pad);
    let mu_pfx = (if al_truthy(&(is_unused)) { "[[maybe_unused]] " } else { "" });
    let c_pfx = (if al_truthy(&(is_mut)) { "" } else { "const " });
    let ucmt = (if al_truthy(&(is_u)) { " // !unique" } else { "" });
    if (nm == "_") {
        concat(pad, "(void)(", r2, ");", ucmt, "\n")
    } else if (!ty_s.is_none()) {
        concat(pad, mu_pfx, c_pfx, ty_s, " ", nm, " = ", r2, ";", ucmt, "\n")
    } else if (al_truthy(&(is_mut)) && (rstr == "nullptr")) {
        concat(pad, mu_pfx, "AlVal ", nm, " = nullptr;", ucmt, "\n")
    } else {
        concat(pad, mu_pfx, c_pfx, "auto ", nm, " = ", r2, ";", ucmt, "\n")
    }
}

/// Check whether an expression is a call to a prescanned `-> (? T)` function or a `__xar_t15_call` returning `(? T)` so unannotated `let` bindings track `std::optional<>` for narrowing.
pub fn xar_cpp_expr_is_opt_call_p(e: Val, env: Val, stbl: Val) -> Val {
    if (stbl.is_none() || (!(pairp(e) && symbolp(head(e))))) {
        None
    } else if ((head(e).to_string() == "__xar_t15_call") && pairp(tail(e)) && pairp(head(tail(e)))) {
        xar_ty_opt_p(nth(5, head(tail(e))))
    } else {
        let ofns = stbl.get("__cpp_fn_opt");
        if ofns.is_none() {
            None
        } else {
            let hn = head(e).to_string();
            let cm = xar_env_curmod(env);
            let low = string_downcase(hn);
            (((!cm.is_none()) && ofns.contains_key(concat(cm, "/", low))) || ofns.contains_key(low))
        }
    }
}

/// Evaluate parallel `let`/`par-let` RHS expressions in the outer scope before allocating fresh C++20 names.
pub fn xar_cpp_let_prep_loop(bnds: Val, _body: Val, outer_env: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if bnds.is_none() {
        (reverse(acc), env, stbl)
    } else {
        let b = head(bnds);
        let lhs = (if pairp(b) { head(b) } else { b });
        let rhs = (if (pairp(b) && pairp(tail(b))) { head(tail(b)) } else { None });
        let (sym_2, has_ty, ty) = xar_split_let_lhs(lhs);
        let ty_s = if al_truthy(&(has_ty)) {
            xar_cpp_render_type(ty, xar_env_kw(env), outer_env, stbl)
        } else {
            None
        };
        let rstr = if (!ty_s.is_none()) {
            xar_cpp_render_typed_expr(rhs, ty_s, outer_env, stbl)
        } else {
            xar_cpp_render_expr(rhs, outer_env, stbl)
        };
        let is_mut = xar_cpp_sym_mut_in_p(sym_2, stbl);
        let is_u = (if al_truthy(&(has_ty)) { xar_ty_is_unique_p(ty) } else { None });
        let is_unused = xar_cpp_under_prefixed_p(sym_2);
        let is_bx = (if ty_s.is_none() { xar_cpp_expr_is_boxed_p(rhs, outer_env, stbl) } else { None });
        let is_opt = if ty_s.is_none() {
            (if (!al_truthy(&(is_bx))) { xar_cpp_expr_is_opt_call_p(rhs, outer_env, stbl) } else { None })
        } else {
            None
        };
        let is_lst = if al_truthy(&(has_ty)) {
            xar_cpp_alien_ty_is_list_p(ty, outer_env, stbl)
        } else {
            xar_cpp_expr_is_list_p(rhs, outer_env, stbl)
        };
        let (nm, env2) = xar_cpp_env_alloc_wild(sym_2, env);
        let stbl1 = (if ((!(nm == "_")) && stringp(ty_s) && (!stbl.is_none())) { map_put(stbl, concat("__cpp_ltype_", nm), ty_s) } else { (if ((!(nm == "_")) && al_truthy(&(is_bx)) && (!stbl.is_none())) { map_put(stbl, concat("__cpp_ltype_", nm), "AlBox<>") } else { (if ((!(nm == "_")) && al_truthy(&(is_opt)) && (!stbl.is_none())) { map_put(stbl, concat("__cpp_ltype_", nm), "std::optional<>") } else { stbl }) }) });
        let stbl2 = if ((!(nm == "_")) && al_truthy(&(is_lst)) && (!stbl1.is_none())) {
            map_put(stbl1, concat("__cpp_is_list_", nm), true)
        } else {
            stbl1
        };
        xar_cpp_let_prep_loop(tail(bnds), _body, outer_env, env2, stbl2, cons(vec![nm, rstr, ty_s, is_mut, is_u, is_unused], acc))
    }
}

/// Emit prepared `let`/`par-let` variable declarations at the requested C++20 indentation level.
pub fn xar_cpp_emit_let_bnds(pbnds: Val, lvl: Val, acc: Val) -> Val {
    if pbnds.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let b = head(pbnds);
        let line = xar_cpp_emit_let_line(al_at(b, 0), al_at(b, 1), al_at(b, 2), al_at(b, 3), al_at(b, 4), al_at(b, 5), xar_cpp_indent(lvl));
        xar_cpp_emit_let_bnds(tail(pbnds), lvl, cons(line, acc))
    }
}

/// Emit sequential `let*` bindings in C++20, extending the lexical scope and local type table after each binding.
pub fn xar_cpp_letstar_emit_loop(bnds: Val, _body: Val, lvl: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if bnds.is_none() {
        (env, stbl, bytes_concat(reverse(acc)))
    } else {
        let b = head(bnds);
        let lhs = (if pairp(b) { head(b) } else { b });
        let rhs = (if (pairp(b) && pairp(tail(b))) { head(tail(b)) } else { None });
        let (sym_2, has_ty, ty) = xar_split_let_lhs(lhs);
        let ty_s = (if al_truthy(&(has_ty)) { xar_cpp_render_type(ty, xar_env_kw(env), env, stbl) } else { None });
        let rstr = if (!ty_s.is_none()) {
            xar_cpp_render_typed_expr(rhs, ty_s, env, stbl)
        } else {
            xar_cpp_render_expr(rhs, env, stbl)
        };
        let is_mut = xar_cpp_sym_mut_in_p(sym_2, stbl);
        let is_u = (if al_truthy(&(has_ty)) { xar_ty_is_unique_p(ty) } else { None });
        let is_unused = xar_cpp_under_prefixed_p(sym_2);
        let is_bx = (if ty_s.is_none() { xar_cpp_expr_is_boxed_p(rhs, env, stbl) } else { None });
        let is_opt = if ty_s.is_none() {
            (if (!al_truthy(&(is_bx))) { xar_cpp_expr_is_opt_call_p(rhs, env, stbl) } else { None })
        } else {
            None
        };
        let is_lst = if al_truthy(&(has_ty)) {
            xar_cpp_alien_ty_is_list_p(ty, env, stbl)
        } else {
            xar_cpp_expr_is_list_p(rhs, env, stbl)
        };
        let (nm, env2) = xar_cpp_env_alloc_wild(sym_2, env);
        let stbl1 = (if ((!(nm == "_")) && stringp(ty_s) && (!stbl.is_none())) { map_put(stbl, concat("__cpp_ltype_", nm), ty_s) } else { (if ((!(nm == "_")) && al_truthy(&(is_bx)) && (!stbl.is_none())) { map_put(stbl, concat("__cpp_ltype_", nm), "AlBox<>") } else { (if ((!(nm == "_")) && al_truthy(&(is_opt)) && (!stbl.is_none())) { map_put(stbl, concat("__cpp_ltype_", nm), "std::optional<>") } else { stbl }) }) });
        let stbl2 = if ((!(nm == "_")) && al_truthy(&(is_lst)) && (!stbl1.is_none())) {
            map_put(stbl1, concat("__cpp_is_list_", nm), true)
        } else {
            stbl1
        };
        let line = xar_cpp_emit_let_line(nm, rstr, ty_s, is_mut, is_u, is_unused, xar_cpp_indent(lvl));
        xar_cpp_letstar_emit_loop(tail(bnds), _body, lvl, env2, stbl2, cons(line, acc))
    }
}

/// Allocate unique C++20 target variable names for `mv-let`/`bind` structured bindings, tracking mutability and discarded `_` slots.
pub fn xar_cpp_mvlet_bind_loop(vars: Val, env: Val, stbl: Val, acc_n: Val, acc_m: Val, acc_u: Val, acc_disc: Val) -> Val {
    if vars.is_none() {
        (reverse(acc_n), reverse(acc_m), reverse(acc_u), reverse(acc_disc), env)
    } else {
        let (sym_2, _ht, _ty) = xar_split_let_lhs(head(vars));
        let is_wild = (symbolp(sym_2) && (sym_2.to_string() == "_"));
        let alloc_sym = (if al_truthy(&(is_wild)) { sym("xar_unused") } else { sym_2 });
        let is_mut = (if (!al_truthy(&(is_wild))) { xar_cpp_sym_mut_in_p(sym_2, stbl) } else { None });
        let is_un = (if al_truthy(&(is_wild)) { is_wild } else { xar_cpp_under_prefixed_p(sym_2) });
        let (nm, env2) = xar_cpp_env_alloc(alloc_sym, env);
        xar_cpp_mvlet_bind_loop(tail(vars), env2, stbl, cons(nm, acc_n), cons(is_mut, acc_m), cons(is_un, acc_u), (if al_truthy(&(is_wild)) { cons(nm, acc_disc) } else { acc_disc }))
    }
}

/// Check whether any boolean in a list is truthy.
pub fn xar_cpp_any_true_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&(head(xs))) {
        true
    } else {
        xar_cpp_any_true_p(tail(xs))
    }
}

/// Emit `(void)nm;` suppression lines for discarded `_` structured-binding slots so `-Werror=unused-variable` never triggers.
pub fn xar_cpp_emit_void_lines(nms: Val, pad: Val, acc: Val) -> Val {
    if nms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xar_cpp_emit_void_lines(tail(nms), pad, cons(concat(pad, "(void)", head(nms), ";\n"), acc))
    }
}

/// Emit individual `const auto v = e;` (or `auto v = e;`) bindings when `mv-let`/`bind` unpacks a direct `(values ...)` producer, evaluating any surplus values for side effects.
pub fn xar_cpp_emit_mvlet_direct(nms: Val, muts: Val, unuses: Val, vars: Val, exprs: Val, pad: Val, acc: Val) -> Val {
    if exprs.is_none() {
        bytes_concat(reverse(acc))
    } else if nms.is_none() {
        xar_cpp_emit_mvlet_direct(None, None, None, None, tail(exprs), pad, cons(concat(pad, "(void)(", xar_indent_cont(head(exprs), pad), ");\n"), acc))
    } else {
        let (sym_2, _ht, _ty) = xar_split_let_lhs(head(vars));
        let is_wild = (symbolp(sym_2) && (sym_2.to_string() == "_"));
        let e2 = xar_indent_cont(head(exprs), pad);
        let line = if al_truthy(&(is_wild)) {
            concat(pad, "(void)(", e2, ");\n")
        } else {
            {
                let mu = (if al_truthy(&(head(unuses))) { "[[maybe_unused]] " } else { "" });
                let cp = (if al_truthy(&(head(muts))) { "" } else { "const " });
                if (al_truthy(&(head(muts))) && (head(exprs) == "nullptr")) {
                    concat(pad, mu, "AlVal ", head(nms), " = nullptr;\n")
                } else {
                    concat(pad, mu, cp, "auto ", head(nms), " = ", e2, ";\n")
                }
            }
        };
        xar_cpp_emit_mvlet_direct(tail(nms), tail(muts), tail(unuses), tail(vars), tail(exprs), pad, cons(line, acc))
    }
}

/// Test whether `prod` is a scalar literal that can never evaluate to a multi-value `std::tuple`.
pub fn xar_cpp_scalar_lit_p(prod: Val) -> Val {
    (prod.is_none() || (al_eq(prod, true) || (numberp(prod) || (f64p(prod) || stringp(prod)))))
}

/// Emit a C++20 `bind`/`mv-let` binding: 1-var `bind` unwraps `std::tuple` via `al_first_val` while passing scalars through, direct bindings for `(values ...)`, or structured binding with `setq` mutability.
pub fn xar_cpp_emit_mvlet(vars: Val, prod: Val, lvl: Val, env: Val, stbl: Val) -> Val {
    let pad = xar_cpp_indent(lvl);
    if (vars.is_none() || (!al_truthy(&(xar_proper_list_p(vars))))) {
        (env, stbl, xar_cpp_emit_ret_str(xar_cpp_render_expr(prod, env, stbl), "void", lvl, None))
    } else if tail(vars).is_none() {
        let (sym_2, has_ty, ty) = xar_split_let_lhs(head(vars));
        let ty_s = (if al_truthy(&(has_ty)) { xar_cpp_render_type(ty, xar_env_kw(env), env, stbl) } else { None });
        let is_mut = xar_cpp_sym_mut_in_p(sym_2, stbl);
        let is_u = (if al_truthy(&(has_ty)) { xar_ty_is_unique_p(ty) } else { None });
        let is_un = xar_cpp_under_prefixed_p(sym_2);
        let (nm, env2) = xar_cpp_env_alloc_wild(sym_2, env);
        let stbl2 = if ((!(nm == "_")) && stringp(ty_s) && (!stbl.is_none())) {
            map_put(stbl, concat("__cpp_ltype_", nm), ty_s)
        } else {
            stbl
        };
        if (pairp(prod) && symbolp(head(prod)) && al_eq(head(prod), sym("values"))) {
            let vargs = tail(prod);
            let e0 = (if pairp(vargs) { if (!ty_s.is_none()) {
                xar_cpp_render_typed_expr(head(vargs), ty_s, env, stbl)
            } else {
                xar_cpp_render_expr(head(vargs), env, stbl)
            } } else { (if (!ty_s.is_none()) { xar_cpp_render_typed_expr(None, ty_s, env, stbl) } else { "nullptr" }) });
            let extras = if (pairp(vargs) && pairp(tail(vargs))) {
                xar_cpp_emit_mvlet_direct(None, None, None, None, xar_cpp_render_expr_list(tail(vargs), env, stbl, None), pad, None)
            } else {
                ""
            };
            (env2, stbl2, concat(xar_cpp_emit_let_line(nm, e0, ty_s, is_mut, is_u, is_un, pad), extras))
        } else {
            let rstr0 = if (!ty_s.is_none()) {
                xar_cpp_render_typed_expr(prod, ty_s, env, stbl)
            } else {
                xar_cpp_render_expr(prod, env, stbl)
            };
            let no_wrap = al_or(xar_cpp_scalar_lit_p(prod), || ((rstr0 == "{}") || (rstr0 == "std::nullopt")));
            let rstr = (if al_truthy(&(no_wrap)) { rstr0 } else { concat("al_first_val(", rstr0, ")") });
            (env2, stbl2, xar_cpp_emit_let_line(nm, rstr, ty_s, is_mut, is_u, is_un, pad))
        }
    } else {
        let (nms, muts, unuses, discs, env2) = xar_cpp_mvlet_bind_loop(vars, env, stbl, None, None, None, None);
        if (pairp(prod) &&
            symbolp(head(prod)) &&
            al_eq(head(prod), sym("values")) &&
            (xar_proper_list_len(tail(prod)) >= xar_proper_list_len(nms))) {
            (env2, stbl, xar_cpp_emit_mvlet_direct(nms, muts, unuses, vars, xar_cpp_render_expr_list(tail(prod), env, stbl, None), pad, None))
        } else {
            let raw_rhs = if al_truthy(&(xar_cpp_compound_form_p(prod))) {
                xar_cpp_render_iife_ret(
                    prod,
                    xar_cpp_tuple_alval_loop(xar_proper_list_len(nms), None),
                    true,
                    env,
                    stbl
                )
            } else {
                xar_cpp_render_expr(prod, env, stbl)
            };
            let rhs = xar_indent_cont(raw_rhs, pad);
            let any_mut = xar_cpp_any_true_p(muts);
            let c_pfx = (if al_truthy(&(any_mut)) { "" } else { "const " });
            let voids = xar_cpp_emit_void_lines(discs, pad, None);
            (env2, stbl, concat(pad, c_pfx, "auto [", string_join(nms, ", "), "] = ", rhs, ";\n", voids))
        }
    }
}

/// Check whether an outer `(...)` pair spans the entire string `s` (matching depth stays > 0 until the final byte).
pub fn xar_cpp_wrapped_parens_loop(s: Val, i: Val, last: Val, depth: Val, in_str: Val, esc: Val) -> Val {
    if (i >= last) {
        (depth == 1)
    } else {
        let c = al_at(s, i);
        if al_truthy(&(in_str)) {
            if al_truthy(&(esc)) {
                xar_cpp_wrapped_parens_loop(s, al_wrap((i + 1)), last, depth, true, None)
            } else if (c == 92) {
                xar_cpp_wrapped_parens_loop(s, al_wrap((i + 1)), last, depth, true, true)
            } else if (c == 34) {
                xar_cpp_wrapped_parens_loop(s, al_wrap((i + 1)), last, depth, None, None)
            } else {
                xar_cpp_wrapped_parens_loop(s, al_wrap((i + 1)), last, depth, true, None)
            }
        } else if (c == 34) {
            xar_cpp_wrapped_parens_loop(s, al_wrap((i + 1)), last, depth, true, None)
        } else if (c == 40) {
            xar_cpp_wrapped_parens_loop(s, al_wrap((i + 1)), last, al_wrap((depth + 1)), None, None)
        } else if (c == 41) {
            let nd = al_wrap((depth - 1));
            if (nd <= 0) {
                None
            } else {
                xar_cpp_wrapped_parens_loop(s, al_wrap((i + 1)), last, nd, None, None)
            }
        } else {
            xar_cpp_wrapped_parens_loop(s, al_wrap((i + 1)), last, depth, None, None)
        }
    }
}

/// Strip redundant outermost `(...)` around an `if`/`while` condition so Clang `-Werror=parentheses-equality` never triggers.
pub fn xar_cpp_strip_outer_parens(s: Val) -> Val {
    let n = s.len();
    if ((n >= 2) &&
        (al_at(s, 0) == 40) &&
        (al_at(s, al_wrap((n - 1))) == 41) &&
        al_truthy(&(xar_cpp_wrapped_parens_loop(s, 1, al_wrap((n - 1)), 1, None, None)))) {
        xar_cpp_strip_outer_parens((&s[1..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        s
    }
}

/// Tail-recursively render arbitrarily deep nested C++20 `if`/`cond` statements in O(1) stack and O(N) time.
// local
fn xar_cpp_ifcond_loop(work: Val, mode: Val, stbl: Val, multi_ret: Val, acc: Val) -> String {
    if work.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let fr = head(work);
        let rem = tail(work);
        let tag = al_at(fr, 0);
        if al_eq(tag, sym("raw")) {
            xar_cpp_ifcond_loop(rem, mode, stbl, multi_ret, cons(al_at(fr, 1), acc))
        } else if al_eq(tag, sym("stmts")) {
            xar_cpp_ifcond_loop(rem, mode, stbl, multi_ret, cons(
                xar_cpp_render_stmts(al_at(fr, 1), mode, al_at(fr, 2), al_at(fr, 3), stbl, multi_ret, None),
                acc
            ))
        } else if al_eq(tag, sym("stmt")) {
            let e = al_at(fr, 1);
            let lvl = al_at(fr, 2);
            let env = al_at(fr, 3);
            let ip = xar_if_parts(e);
            if (!ip.is_none()) {
                xar_cpp_ifcond_loop(cons(vec![sym("if-chain"), al_at(ip, 0), al_at(ip, 1), al_at(ip, 2), lvl, true, env], rem), mode, stbl, multi_ret, acc)
            } else if (pairp(e) && symbolp(head(e)) && al_eq(head(e), sym("cond"))) {
                xar_cpp_ifcond_loop(cons(vec![sym("cond-chain"), tail(e), lvl, true, env], rem), mode, stbl, multi_ret, acc)
            } else {
                xar_cpp_ifcond_loop(rem, mode, stbl, multi_ret, cons(xar_cpp_render_stmts(vec![e], mode, lvl, env, stbl, multi_ret, None), acc))
            }
        } else if al_eq(tag, sym("if-chain")) {
            let tst = al_at(fr, 1);
            let thn = al_at(fr, 2);
            let els = al_at(fr, 3);
            let lvl = al_at(fr, 4);
            let is_first = al_at(fr, 5);
            let env = al_at(fr, 6);
            let pad = xar_cpp_indent(lvl);
            let cstr = xar_indent_cont(xar_cpp_strip_outer_parens(xar_cpp_render_cond(tst, env, stbl)), pad);
            let hdr = concat(pad, (if al_truthy(&(is_first)) { "if (" } else { "} else if (" }), cstr, ") {\n");
            let eip = xar_if_parts(els);
            let after = (if (!eip.is_none()) { cons(vec![sym("if-chain"), al_at(eip, 0), al_at(eip, 1), al_at(eip, 2), lvl, None, env], rem) } else { (if (els.is_none() && (mode == "void")) { cons(vec![sym("raw"), concat(pad, "}\n")], rem) } else { (if (els.is_none() && (mode == "ret-typed")) { cons(
                vec![
                    sym("raw"),
                    concat(pad, "} else {\n", xar_cpp_emit_nil_fallback(mode, al_wrap((lvl + 1)), env, stbl, multi_ret), pad, "}\n")
                ],
                rem
            ) } else { cons(
                vec![sym("raw"), concat(pad, "} else {\n")],
                cons(
                    vec![sym("stmt"), els, al_wrap((lvl + 1)), env],
                    cons(vec![sym("raw"), concat(pad, "}\n")], rem)
                )
            ) }) }) });
            xar_cpp_ifcond_loop(cons(vec![sym("stmt"), thn, al_wrap((lvl + 1)), env], after), mode, stbl, multi_ret, cons(hdr, acc))
        } else {
            let clauses = al_at(fr, 1);
            let lvl = al_at(fr, 2);
            let is_first = al_at(fr, 3);
            let env = al_at(fr, 4);
            if (!pairp(clauses)) {
                let tail_2 = (if (!(mode == "void")) { {
                    let pad = xar_cpp_indent(lvl);
                    if al_truthy(&(is_first)) {
                        xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret)
                    } else {
                        concat(pad, "} else {\n", xar_cpp_emit_nil_fallback(mode, al_wrap((lvl + 1)), env, stbl, multi_ret), pad, "}\n")
                    }
                } } else { (if al_truthy(&(is_first)) { "" } else { concat(xar_cpp_indent(lvl), "}\n") }) });
                xar_cpp_ifcond_loop(rem, mode, stbl, multi_ret, (if (tail_2.len() == 0) { acc } else { cons(tail_2, acc) }))
            } else {
                let cl = head(clauses);
                let crem = tail(clauses);
                if (!pairp(cl)) {
                    xar_cpp_ifcond_loop(cons(vec![sym("cond-chain"), crem, lvl, is_first, env], rem), mode, stbl, multi_ret, acc)
                } else {
                    let tst = head(cl);
                    let no_body = tail(cl).is_none();
                    let body = (if al_truthy(&(no_body)) { vec![tst] } else { tail(cl) });
                    let is_else = (
                        (al_eq(tst, true) && xar_env_rmap(env).get("t").is_none()) ||
                        (pairp(tst) && (al_eq(head(tst), sym("quote")) && al_eq(head(tail(tst)), true)))
                    );
                    let pad = xar_cpp_indent(lvl);
                    let bfr = if (pairp(body) && tail(body).is_none()) {
                        vec![
                            sym("stmt"),
                            head(body),
                            (if (al_truthy(&(is_else)) && al_truthy(&(is_first))) { lvl } else { al_wrap((lvl + 1)) }),
                            env
                        ]
                    } else {
                        vec![
                            sym("stmts"),
                            body,
                            (if (al_truthy(&(is_else)) && al_truthy(&(is_first))) { lvl } else { al_wrap((lvl + 1)) }),
                            env
                        ]
                    };
                    if al_truthy(&(is_else)) {
                        if al_truthy(&(is_first)) {
                            xar_cpp_ifcond_loop(cons(bfr, rem), mode, stbl, multi_ret, acc)
                        } else {
                            xar_cpp_ifcond_loop(cons(bfr, cons(vec![sym("raw"), concat(pad, "}\n")], rem)), mode, stbl, multi_ret, cons(concat(pad, "} else {\n"), acc))
                        }
                    } else if al_truthy(&(no_body)) {
                        let (cv, env2) = xar_cpp_env_alloc(sym("xar_cond"), env);
                        let tstr = xar_indent_cont(xar_cpp_render_expr(tst, env, stbl), pad);
                        let tchk = if al_truthy(&(xar_cpp_expr_is_list_p(tst, env, stbl))) {
                            concat("!al_list_empty(", cv, ")")
                        } else {
                            concat("al_truthy(", cv, ")")
                        };
                        let hdr = concat(pad, (if al_truthy(&(is_first)) { "if (" } else { "} else if (" }), "const auto ", cv, " = ", tstr, "; ", tchk, ") {\n");
                        let bstr = xar_cpp_emit_ret_str(cv, mode, al_wrap((lvl + 1)), multi_ret);
                        xar_cpp_ifcond_loop(cons(vec![sym("cond-chain"), crem, lvl, None, env2], rem), mode, stbl, multi_ret, cons(bstr, cons(hdr, acc)))
                    } else {
                        let cstr = xar_indent_cont(xar_cpp_strip_outer_parens(xar_cpp_render_cond(tst, env, stbl)), pad);
                        let hdr = concat(pad, (if al_truthy(&(is_first)) { "if (" } else { "} else if (" }), cstr, ") {\n");
                        xar_cpp_ifcond_loop(cons(bfr, cons(vec![sym("cond-chain"), crem, lvl, None, env], rem)), mode, stbl, multi_ret, cons(hdr, acc))
                    }
                }
            }
        }
    }
}

/// Render nested `(if ...)` trees as flat C++20 `if (...) { ... } else if (...) { ... } else { ... }` chains.
pub fn xar_cpp_render_if_chain(tst: Val, thn: Val, els: Val, mode: Val, lvl: Val, env: Val, stbl: Val, is_first: Val, multi_ret: Val, acc: Val) -> Val {
    xar_cpp_ifcond_loop(vec![vec![sym("if-chain"), tst, thn, els, lvl, is_first, env]], mode, stbl, multi_ret, acc)
}

/// Render `(cond ...)` clauses as C++20 `if / else if / else` statements, preserving single-eval test-only clauses.
pub fn xar_cpp_render_cond_chain(clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, is_first: Val, multi_ret: Val, acc: Val) -> Val {
    xar_cpp_ifcond_loop(vec![vec![sym("cond-chain"), clauses, lvl, is_first, env]], mode, stbl, multi_ret, acc)
}

/// Check whether every non-default key in a `(case ...)` clause list is a unique 64-bit integer safe for C++ `switch`.
pub fn xar_cpp_case_keys_int_p(ks: Val, seen: Val) -> Val {
    if ks.is_none() {
        (true, seen)
    } else if (!pairp(ks)) {
        (None, seen)
    } else if (numberp(head(ks)) &&
        (head(ks) <= 9223372036854775807) &&
        (head(ks) >= -9223372036854775808) &&
        (!seen.contains_key(head(ks).to_string()))) {
        xar_cpp_case_keys_int_p(tail(ks), map_put(seen, head(ks).to_string(), true))
    } else {
        (None, seen)
    }
}

/// Check whether all clauses in a `(case ...)` expression can be lowered to a native C++ `switch`.
pub fn xar_cpp_case_all_int_p(clauses: Val, seen: Val, has_key: Val) -> Val {
    if (!pairp(clauses)) {
        has_key
    } else {
        let cl = head(clauses);
        if (!pairp(cl)) {
            xar_cpp_case_all_int_p(tail(clauses), seen, has_key)
        } else {
            let kpat = head(cl);
            if al_truthy(&(xar_case_default_p(kpat))) {
                has_key
            } else {
                let keys = xar_case_keys(kpat);
                let (ok, seen2) = xar_cpp_case_keys_int_p(keys, seen);
                if al_truthy(&(ok)) {
                    xar_cpp_case_all_int_p(tail(clauses), seen2, (if al_truthy(&(has_key)) { has_key } else { (!keys.is_none()) }))
                } else {
                    None
                }
            }
        }
    }
}

/// Emit `case K:` labels for a list of integer keys inside a C++20 `switch` statement.
pub fn xar_cpp_switch_case_labels(ks: Val, pad: Val, acc: Val) -> Val {
    if (!pairp(ks)) {
        bytes_concat(reverse(acc))
    } else {
        xar_cpp_switch_case_labels(tail(ks), pad, cons(concat(pad, "case ", xar_cpp_int_lit(head(ks)), ":\n"), acc))
    }
}

/// Split `(case ...)` clauses into non-default integer clauses and an optional default clause body.
pub fn xar_cpp_split_case_default(clauses: Val, acc: Val) -> Val {
    if (!pairp(clauses)) {
        (reverse(acc), None, None)
    } else {
        let cl = head(clauses);
        if (!pairp(cl)) {
            xar_cpp_split_case_default(tail(clauses), acc)
        } else if al_truthy(&(xar_case_default_p(head(cl)))) {
            (reverse(acc), true, (if tail(cl).is_none() { vec![None] } else { tail(cl) }))
        } else {
            xar_cpp_split_case_default(tail(clauses), cons(cl, acc))
        }
    }
}

/// Emit C++20 `switch` `case`/`default` arms with `{ ... break; }` scoping and optional `hit-var` tracking.
pub fn xar_cpp_render_switch_clauses_opt(clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, has_def: Val, multi_ret: Val, hit_var: Val, emit_break_def: Val, acc: Val) -> Val {
    if (!pairp(clauses)) {
        let acc2 = (if al_truthy(&(emit_break_def)) { cons(concat(xar_cpp_indent(lvl), "default: break;\n"), acc) } else { (if ((!al_truthy(&(has_def))) && (!(mode == "void"))) { cons(
            concat(xar_cpp_indent(lvl), "default: {\n", xar_cpp_emit_nil_fallback(mode, al_wrap((lvl + 1)), env, stbl, multi_ret), xar_cpp_indent(lvl), "}\n"),
            acc
        ) } else { acc }) });
        bytes_concat(reverse(acc2))
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_cpp_render_switch_clauses_opt(rem, mode, lvl, env, stbl, has_def, multi_ret, hit_var, emit_break_def, acc)
        } else {
            let kpat = head(cl);
            let body = (if tail(cl).is_none() { vec![None] } else { tail(cl) });
            let is_else = xar_case_default_p(kpat);
            let pad = xar_cpp_indent(lvl);
            let pad1 = xar_cpp_indent(al_wrap((lvl + 1)));
            let keys = (if al_truthy(&(is_else)) { None } else { xar_case_keys(kpat) });
            if ((!al_truthy(&(is_else))) && keys.is_none()) {
                xar_cpp_render_switch_clauses_opt(rem, mode, lvl, env, stbl, has_def, multi_ret, hit_var, emit_break_def, acc)
            } else if (al_truthy(&(is_else)) && al_truthy(&(has_def))) {
                xar_cpp_render_switch_clauses_opt(None, mode, lvl, env, stbl, has_def, multi_ret, hit_var, emit_break_def, acc)
            } else {
                let lbl = if al_truthy(&(is_else)) {
                    concat(pad, "default: {\n")
                } else {
                    concat(xar_cpp_switch_case_labels(keys, pad, None), pad, "{\n")
                };
                let mark = (if hit_var.is_none() { "" } else { concat(pad1, hit_var, " = true;\n") });
                let bstr = xar_cpp_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, multi_ret, None);
                let brk = (if (mode == "void") { concat(pad1, "break;\n") } else { "" });
                let arm = concat(lbl, mark, bstr, brk, pad, "}\n");
                xar_cpp_render_switch_clauses_opt((if al_truthy(&(is_else)) { None } else { rem }), mode, lvl, env, stbl, (if al_truthy(&(has_def)) { has_def } else { is_else }), multi_ret, hit_var, emit_break_def, cons(arm, acc))
            }
        }
    }
}

/// Build an `||`-joined C++20 equality test comparing `kv` against each non-integer `case` key.
pub fn xar_cpp_case_if_cond(kv: Val, keys: Val, acc: Val) -> Val {
    if (!pairp(keys)) {
        string_join(reverse(acc), " || ")
    } else {
        xar_cpp_case_if_cond(kv, tail(keys), cons(concat("al_equal(", kv, ", ", xar_cpp_render_quote(head(keys)), ")"), acc))
    }
}

/// Emit C++20 `if / else if / else` arms for `(case ...)` forms with symbol, string, or mixed keys.
pub fn xar_cpp_render_case_if_clauses(kv: Val, clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, is_first: Val, multi_ret: Val, acc: Val) -> Val {
    if (!pairp(clauses)) {
        if (!(mode == "void")) {
            let pad = xar_cpp_indent(lvl);
            let tail_2 = if al_truthy(&(is_first)) {
                xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret)
            } else {
                concat(pad, "} else {\n", xar_cpp_emit_nil_fallback(mode, al_wrap((lvl + 1)), env, stbl, multi_ret), pad, "}\n")
            };
            bytes_concat(reverse(cons(tail_2, acc)))
        } else if al_truthy(&(is_first)) {
            bytes_concat(reverse(acc))
        } else {
            bytes_concat(reverse(cons(concat(xar_cpp_indent(lvl), "}\n"), acc)))
        }
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_cpp_render_case_if_clauses(kv, rem, mode, lvl, env, stbl, is_first, multi_ret, acc)
        } else {
            let kpat = head(cl);
            let body = (if tail(cl).is_none() { vec![None] } else { tail(cl) });
            let is_else = xar_case_default_p(kpat);
            let pad = xar_cpp_indent(lvl);
            let keys = (if al_truthy(&(is_else)) { None } else { xar_case_keys(kpat) });
            if ((!al_truthy(&(is_else))) && keys.is_none()) {
                xar_cpp_render_case_if_clauses(kv, rem, mode, lvl, env, stbl, is_first, multi_ret, acc)
            } else if al_truthy(&(is_else)) {
                if al_truthy(&(is_first)) {
                    bytes_concat(reverse(cons(xar_cpp_render_stmts(body, mode, lvl, env, stbl, multi_ret, None), acc)))
                } else {
                    let hdr = concat(pad, "} else {\n");
                    let bstr = xar_cpp_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, multi_ret, None);
                    bytes_concat(reverse(cons(concat(pad, "}\n"), cons(bstr, cons(hdr, acc)))))
                }
            } else {
                let cstr = xar_cpp_case_if_cond(kv, keys, None);
                let hdr = concat(pad, (if al_truthy(&(is_first)) { "if (" } else { "} else if (" }), cstr, ") {\n");
                let bstr = xar_cpp_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, multi_ret, None);
                xar_cpp_render_case_if_clauses(kv, rem, mode, lvl, env, stbl, None, multi_ret, cons(bstr, cons(hdr, acc)))
            }
        }
    }
}

/// Check whether a `case` key expression is statically known to have a C++20 integral type (no `al_is_int` runtime guard needed).
pub fn xar_cpp_static_int_key_p(key: Val, kstr: Val, env: Val, stbl: Val) -> Val {
    if numberp(key) {
        true
    } else if (symbolp(key) && (!stbl.is_none())) {
        let lt = xar_cpp_resolve_alias(stbl.get(concat("__cpp_ltype_", kstr)), env, stbl);
        (
            (lt == "int64_t") ||
            ((lt == "int32_t") || ((lt == "uint32_t") || ((lt == "uint64_t") || (lt == "uint8_t"))))
        )
    } else {
        None
    }
}

/// Render `(case ...)` as a native C++20 `switch` for integer keys (guarded by `al_is_int` on dynamic `AlVal` keys) or `if`/`else if`.
pub fn xar_cpp_render_case_stmt(key: Val, clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, multi_ret: Val) -> Val {
    let pad = xar_cpp_indent(lvl);
    let pad1 = xar_cpp_indent(al_wrap((lvl + 1)));
    let kstr = xar_indent_cont(xar_cpp_render_expr(key, env, stbl), pad);
    let (kv, env2) = xar_cpp_env_alloc(sym("xar_case_k"), env);
    if al_truthy(&(xar_cpp_case_all_int_p(clauses, HashMap::new(), None))) {
        if al_truthy(&(xar_cpp_static_int_key_p(key, kstr, env, stbl))) {
            concat(pad, "const auto ", kv, " = ", kstr, ";\n", pad, "switch (al_int(", kv, ")) {\n", xar_cpp_render_switch_clauses_opt(clauses, mode, al_wrap((lvl + 1)), env2, stbl, None, multi_ret, None, None, None), pad, "}\n")
        } else {
            let (int_cls, has_def, def_body) = xar_cpp_split_case_default(clauses, None);
            if (mode == "void") {
                if al_truthy(&(has_def)) {
                    let (hv, env3) = xar_cpp_env_alloc(sym("xar_case_hit"), env2);
                    concat(pad, "const auto ", kv, " = ", kstr, ";\n", pad, "bool ", hv, " = false;\n", pad, "if (al_is_int(", kv, ")) {\n", pad1, "switch (al_int(", kv, ")) {\n", xar_cpp_render_switch_clauses_opt(int_cls, mode, al_wrap((lvl + 2)), env3, stbl, true, multi_ret, hv, true, None), pad1, "}\n", pad, "}\n", pad, "if (!", hv, ") {\n", xar_cpp_render_stmts(def_body, mode, al_wrap((lvl + 1)), env3, stbl, multi_ret, None), pad, "}\n")
                } else {
                    concat(pad, "const auto ", kv, " = ", kstr, ";\n", pad, "if (al_is_int(", kv, ")) {\n", pad1, "switch (al_int(", kv, ")) {\n", xar_cpp_render_switch_clauses_opt(int_cls, mode, al_wrap((lvl + 2)), env2, stbl, true, multi_ret, None, true, None), pad1, "}\n", pad, "}\n")
                }
            } else {
                concat(pad, "const auto ", kv, " = ", kstr, ";\n", pad, "if (al_is_int(", kv, ")) {\n", pad1, "switch (al_int(", kv, ")) {\n", xar_cpp_render_switch_clauses_opt(int_cls, mode, al_wrap((lvl + 2)), env2, stbl, true, multi_ret, None, true, None), pad1, "}\n", pad, "}\n", if al_truthy(&(has_def)) {
                    xar_cpp_render_stmts(def_body, mode, lvl, env2, stbl, multi_ret, None)
                } else {
                    xar_cpp_emit_nil_fallback(mode, lvl, env2, stbl, multi_ret)
                })
            }
        }
    } else {
        concat(pad, "const auto ", kv, " = ", kstr, ";\n", xar_cpp_render_case_if_clauses(kv, clauses, mode, lvl, env2, stbl, true, multi_ret, None))
    }
}

/// Render `(match ...)` in C++20 by binding the scrutinee once by value (`const auto`) and emitting `std::get_if`/`al_get_if` chains.
pub fn xar_cpp_render_match_stmt(scrut: Val, clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, multi_ret: Val) -> Val {
    let pad = xar_cpp_indent(lvl);
    let sstr = xar_indent_cont(xar_cpp_render_expr(scrut, env, stbl), pad);
    let is_adt = xar_match_adt_in_p(clauses, env, stbl);
    let (mv, env2) = xar_cpp_env_alloc(sym("xar_m"), env);
    let slt = if (symbolp(scrut) && (!stbl.is_none())) {
        stbl.get(concat("__cpp_ltype_", sstr))
    } else {
        None
    };
    let stbl1 = (if stringp(slt) { map_put(stbl, concat("__cpp_ltype_", mv), slt) } else { stbl });
    let stbl2 = if ((!stbl1.is_none()) && al_truthy(&(xar_cpp_expr_is_list_p(scrut, env, stbl)))) {
        map_put(stbl1, concat("__cpp_is_list_", mv), true)
    } else {
        stbl1
    };
    let mstr = xar_cpp_render_match_clauses(mv, clauses, mode, lvl, env2, stbl2, is_adt, multi_ret);
    let bind_s = if (!(al_truthy(&(xar_str_contains_p(mstr, mv))))) {
        concat(pad, "(void)(", sstr, ");\n")
    } else {
        concat(pad, "const auto ", mv, " = ", sstr, ";\n")
    };
    concat(bind_s, mstr)
}

/// Render `(recv-match ...)` in C++20 using `al_recv()` or `al_recv_timeout(...)`.
pub fn xar_cpp_render_recv_match_stmt(clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, multi_ret: Val) -> Val {
    let (pcls, has_after, to_e, abody) = xar_split_recv_clauses(clauses, None);
    let pad = xar_cpp_indent(lvl);
    let is_adt = xar_match_adt_in_p(pcls, env, stbl);
    if (!al_truthy(&(has_after))) {
        let (mv, env2) = xar_cpp_env_alloc(sym("xar_msg"), env);
        concat(pad, "const auto ", mv, " = al_recv(); // recv-match\n", if pcls.is_none() {
            xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret)
        } else {
            xar_cpp_render_match_clauses(mv, pcls, mode, lvl, env2, stbl, is_adt, multi_ret)
        })
    } else {
        let (msgv, env1) = xar_cpp_env_alloc(sym("xar_msg"), env);
        let (mv, env2) = xar_cpp_env_alloc(sym("xar_m"), env1);
        let tstr = xar_cpp_render_expr(to_e, env, stbl);
        let pad1 = xar_cpp_indent(al_wrap((lvl + 1)));
        let astr = xar_cpp_render_stmts(abody, mode, al_wrap((lvl + 1)), env1, stbl, multi_ret, None);
        let mstr = if pcls.is_none() {
            xar_cpp_emit_nil_fallback(mode, al_wrap((lvl + 1)), env, stbl, multi_ret)
        } else {
            xar_cpp_render_match_clauses(mv, pcls, mode, al_wrap((lvl + 1)), env2, stbl, is_adt, multi_ret)
        };
        concat(pad, "const auto ", msgv, " = al_recv_timeout(", tstr, "); // recv-match\n", pad, "if (al_is_null(", msgv, ")) {\n", astr, pad, "} else {\n", if pcls.is_none() {
            ""
        } else {
            concat(pad1, "const auto ", mv, " = al_at_c<1>(", msgv, ");\n")
        }, mstr, pad, "}\n")
    }
}

/// Render a sequence of Alien body forms into C++20 statements in `ret`, `ret-typed`, or `void` mode.
pub fn xar_cpp_render_stmts(stmts: Val, mode: Val, lvl: Val, env: Val, stbl: Val, multi_ret: Val, acc: Val) -> Val {
    if (!pairp(stmts)) {
        bytes_concat(reverse(cons(xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret), acc)))
    } else {
        let cur = head(stmts);
        let rem = tail(stmts);
        if pairp(rem) {
            let s1 = if al_truthy(&(xar_stmt_needs_block_p(cur, true))) {
                {
                    let pad = xar_cpp_indent(lvl);
                    concat(pad, "{\n", xar_cpp_render_stmts(vec![cur], "void", al_wrap((lvl + 1)), env, stbl, None, None), pad, "}\n")
                }
            } else {
                xar_cpp_render_stmts(vec![cur], "void", lvl, env, stbl, None, None)
            };
            xar_cpp_render_stmts(rem, mode, lvl, env, stbl, multi_ret, cons(s1, acc))
        } else if (pairp(cur) && symbolp(head(cur))) {
            let hn = head(cur).to_string();
            let args = tail(cur);
            if (hn == "progn") {
                if args.is_none() {
                    bytes_concat(reverse(cons(xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret), acc)))
                } else {
                    xar_cpp_render_stmts(args, mode, lvl, env, stbl, multi_ret, acc)
                }
            } else if (hn == "with-arena") {
                let pad = xar_cpp_indent(lvl);
                let cbody = (if args.is_none() { vec![None] } else { args });
                bytes_concat(
                    reverse(
                        cons(
                            concat(pad, "// with-arena\n", xar_cpp_render_stmts(cbody, mode, lvl, env, stbl, multi_ret, None)),
                            acc
                        )
                    )
                )
            } else if (al_truthy(&(xar_str_eq2(hn, "let", "par-let"))) && pairp(args)) {
                let bnds = head(args);
                let body = (if tail(args).is_none() { vec![None] } else { tail(args) });
                let is_par = (hn == "par-let");
                let pad = xar_cpp_indent(lvl);
                if (!al_truthy(&(xar_proper_list_p(bnds)))) {
                    xar_cpp_render_stmts(body, mode, lvl, env, stbl, multi_ret, acc)
                } else {
                    let (pbnds, env2, stbl2) = xar_cpp_let_prep_loop(bnds, body, env, env, stbl, None);
                    let cmt = (if al_truthy(&(is_par)) { concat(pad, "// par-let\n") } else { "" });
                    let bstr = concat(cmt, xar_cpp_emit_let_bnds(pbnds, lvl, None));
                    xar_cpp_render_stmts(body, mode, lvl, env2, stbl2, multi_ret, cons(bstr, acc))
                }
            } else if ((hn == "let*") && pairp(args)) {
                let bnds = head(args);
                let body = (if tail(args).is_none() { vec![None] } else { tail(args) });
                if (!al_truthy(&(xar_proper_list_p(bnds)))) {
                    xar_cpp_render_stmts(body, mode, lvl, env, stbl, multi_ret, acc)
                } else {
                    let (env2, stbl2, bstr) = xar_cpp_letstar_emit_loop(bnds, body, lvl, env, stbl, None);
                    xar_cpp_render_stmts(body, mode, lvl, env2, stbl2, multi_ret, cons(bstr, acc))
                }
            } else if (al_truthy(&(xar_str_eq2(hn, "mv-let", "bind"))) && pairp(args) && pairp(tail(args))) {
                let vars = head(args);
                let prod = head(tail(args));
                let body = (if tail(tail(args)).is_none() { vec![None] } else { tail(tail(args)) });
                let (env2, stbl2, bstr) = xar_cpp_emit_mvlet(vars, prod, lvl, env, stbl);
                xar_cpp_render_stmts(body, mode, lvl, env2, stbl2, multi_ret, cons(bstr, acc))
            } else if (hn == "if") {
                let n = xar_proper_list_len(args);
                if (n < 2) {
                    bytes_concat(reverse(cons(xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret), acc)))
                } else {
                    let tst = head(args);
                    let thn = head(tail(args));
                    let els = (if (n >= 3) { head(tail(tail(args))) } else { None });
                    let s = xar_cpp_render_if_chain(tst, thn, els, mode, lvl, env, stbl, true, multi_ret, None);
                    bytes_concat(reverse(cons(s, acc)))
                }
            } else if (hn == "cond") {
                bytes_concat(reverse(cons(xar_cpp_render_cond_chain(args, mode, lvl, env, stbl, true, multi_ret, None), acc)))
            } else if (hn == "->>") {
                xar_cpp_render_stmts(vec![xar_desugar_thread(args, env)], mode, lvl, env, stbl, multi_ret, acc)
            } else if ((hn == "case") && pairp(args)) {
                bytes_concat(reverse(cons(xar_cpp_render_case_stmt(head(args), tail(args), mode, lvl, env, stbl, multi_ret), acc)))
            } else if ((hn == "match") && pairp(args)) {
                bytes_concat(reverse(cons(xar_cpp_render_match_stmt(head(args), tail(args), mode, lvl, env, stbl, multi_ret), acc)))
            } else if ((hn == "recv-match") && pairp(args)) {
                bytes_concat(reverse(cons(xar_cpp_render_recv_match_stmt(args, mode, lvl, env, stbl, multi_ret), acc)))
            } else if (hn == "error") {
                let pad = xar_cpp_indent(lvl);
                let vals = xar_cpp_render_expr_list(args, env, stbl, None);
                let arg_s = al_list_head_or(vals, "\"error\"");
                bytes_concat(reverse(cons(concat(pad, "throw std::runtime_error(al_str(", arg_s, "));\n"), acc)))
            } else if ((hn == "setq") && (xar_proper_list_len(args) == 2) && symbolp(head(args))) {
                let pad = xar_cpp_indent(lvl);
                let vnm = xar_cpp_env_lookup(head(args).to_string(), env, stbl);
                let val = xar_indent_cont(xar_cpp_render_expr(head(tail(args)), env, stbl), pad);
                let asgn = concat(pad, vnm, " = ", val, ";\n");
                let tail_2 = (if (mode == "void") { "" } else { concat(pad, "return ", vnm, ";\n") });
                bytes_concat(reverse(cons(concat(asgn, tail_2), acc)))
            } else if ((hn == "while") && pairp(args)) {
                let pad = xar_cpp_indent(lvl);
                let cstr = xar_indent_cont(xar_cpp_strip_outer_parens(xar_cpp_render_cond(head(args), env, stbl)), pad);
                let bstr = xar_cpp_render_stmts(tail(args), "void", al_wrap((lvl + 1)), env, stbl, None, None);
                let loop_s = concat(pad, "while (", cstr, ") {\n", bstr, pad, "}\n");
                let tail_2 = (if (mode == "void") { "" } else { xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret) });
                bytes_concat(reverse(cons(concat(loop_s, tail_2), acc)))
            } else if (hn == "catch-return") {
                let pad = xar_cpp_indent(lvl);
                let cap = xar_cpp_cap_ref(stbl);
                let cbody = (if args.is_none() { vec![None] } else { args });
                let stbl_any = map_put(xar_cpp_stbl_in_fn(stbl), "__cpp_cur_ret_ty", None);
                let bstr = xar_cpp_render_stmts(cbody, "ret", al_wrap((lvl + 1)), env, stbl_any, None, None);
                let call = concat("al_catch_return(", cap, "() -> AlVal {\n", bstr, pad, "})");
                bytes_concat(reverse(cons(xar_cpp_emit_ret_str(call, mode, lvl, multi_ret), acc)))
            } else if (hn == "return-val") {
                let pad = xar_cpp_indent(lvl);
                let vstr = if args.is_none() {
                    "nullptr"
                } else {
                    xar_indent_cont(xar_cpp_render_expr(head(args), env, stbl), pad)
                };
                bytes_concat(reverse(cons(concat(pad, "al_return_val(", vstr, ");\n"), acc)))
            } else if (hn == "values") {
                let rty_cur = if ((!al_truthy(&(multi_ret))) || stbl.is_none()) {
                    None
                } else {
                    xar_cpp_resolve_alias(stbl.get("__cpp_cur_ret_ty"), env, stbl)
                };
                let tup_ets = xar_cpp_tuple_elem_tys(rty_cur);
                let vals = if (al_truthy(&(multi_ret)) && (!tup_ets.is_none())) {
                    xar_cpp_render_tuple_args(args, tup_ets, env, stbl, None)
                } else {
                    xar_cpp_render_expr_list(args, env, stbl, None)
                };
                let n = xar_proper_list_len(vals);
                let pad = xar_cpp_indent(lvl);
                if (mode == "void") {
                    bytes_concat(reverse(cons(concat(pad, "(void)al_values(", xar_indent_cont(string_join(vals, ", "), pad), ");\n"), acc)))
                } else if (n == 0) {
                    bytes_concat(reverse(cons(xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret), acc)))
                } else if (n == 1) {
                    bytes_concat(reverse(cons(concat(pad, "return ", xar_indent_cont(head(vals), pad), ";\n"), acc)))
                } else if al_truthy(&(multi_ret)) {
                    bytes_concat(
                        reverse(
                            cons(
                                concat(pad, "return std::make_tuple(", xar_indent_cont(string_join(vals, ", "), pad), ");\n"),
                                acc
                            )
                        )
                    )
                } else {
                    bytes_concat(reverse(cons(concat(pad, "return al_values(", xar_indent_cont(string_join(vals, ", "), pad), ");\n"), acc)))
                }
            } else {
                let estr = if (mode == "void") {
                    xar_cpp_render_expr(cur, env, stbl)
                } else {
                    xar_cpp_render_ret_expr(cur, env, stbl)
                };
                bytes_concat(reverse(cons(xar_cpp_emit_ret_str(estr, mode, lvl, multi_ret), acc)))
            }
        } else {
            let estr = if (mode == "void") {
                xar_cpp_render_expr(cur, env, stbl)
            } else {
                xar_cpp_render_ret_expr(cur, env, stbl)
            };
            bytes_concat(reverse(cons(xar_cpp_emit_ret_str(estr, mode, lvl, multi_ret), acc)))
        }
    }
}

/// Extract raw parameter name strings matching `xar-cpp-bind-params-loop` order (its `&rest` tail binds one name, macro or not) for unused-parameter detection.
pub fn xar_cpp_raw_param_names_loop(ps: Val, is_macro: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else if (pairp(ps) && symbolp(head(ps)) && (string_downcase(head(ps).to_string()) == "&rest")) {
        if pairp(tail(ps)) {
            let (sym_2, _ht, _ty, _hp, _pr) = xar_split_typed_param(head(tail(ps)));
            reverse(cons((if symbolp(sym_2) { sym_2.to_string() } else { "_" }), acc))
        } else {
            reverse(acc)
        }
    } else if pairp(ps) {
        let (sym_2, _ht, _ty, _hp, _pr) = xar_split_typed_param(head(ps));
        xar_cpp_raw_param_names_loop(tail(ps), is_macro, cons((if symbolp(sym_2) { sym_2.to_string() } else { "_" }), acc))
    } else if symbolp(ps) {
        reverse(cons(ps.to_string(), acc))
    } else {
        reverse(acc)
    }
}

/// Check whether any type expression in a list mentions a template parameter in `tpset`.
pub fn xar_ty_list_mentions_tpset_p(xs: Val, tpset: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xar_ty_mentions_tpset_p(head(xs), tpset))) {
        true
    } else {
        xar_ty_list_mentions_tpset_p(tail(xs), tpset)
    }
}

/// Check whether a raw type expression mentions any template type parameter in `tpset`, used by
/// C++20 to wrap generic `std::function<...>` parameters in `std::type_identity_t<...>` so lambdas
/// do not block template argument deduction.
pub fn xar_ty_mentions_tpset_p(ty: Val, tpset: Val) -> bool {
    if tpset.is_none() {
        None
    } else if symbolp(ty) {
        let (_isb, nm) = xar_strip_bang(string_downcase(ty.to_string()));
        tpset.contains_key(nm)
    } else if (pairp(ty) && symbolp(head(ty))) {
        let (_isb, hn) = xar_strip_bang(string_downcase(head(ty).to_string()));
        if al_truthy(&(xar_str_eq2(hn, "fn", "function"))) {
            let args = tail(ty);
            al_or(
                (if pairp(args) { xar_ty_list_mentions_tpset_p(head(args), tpset) } else { None }),
                || if pairp(args) {
                    (if pairp(tail(args)) { xar_ty_mentions_tpset_p(head(tail(args)), tpset) } else { None })
                } else {
                    None
                }
            )
        } else {
            xar_ty_list_mentions_tpset_p(tail(ty), tpset)
        }
    } else if pairp(ty) {
        xar_ty_list_mentions_tpset_p(ty, tpset)
    } else {
        None
    }
}

/// Render a C++20 parameter type, wrapping `std::function<...>` in `std::type_identity_t<...>` when
/// it references an enclosing template parameter so callers can pass lambdas directly.
pub fn xar_cpp_render_param_type(ty: Val, kw: Val, env: Val, stbl: Val) -> String {
    if al_truthy(&(xar_t21_bor_type_p(ty))) {
        xar_t21_bor_view_cpp(ty, kw, env, stbl)
    } else {
        let base = xar_cpp_render_type(ty, kw, env, stbl);
        let tpset = xar_eff_tpset(None, stbl);
        if (al_truthy(&(xar_ty_is_fn_p(ty))) &&
            (!tpset.is_none()) &&
            al_truthy(&(xar_ty_mentions_tpset_p(ty, tpset)))) {
            concat("std::type_identity_t<", base, ">")
        } else {
            base
        }
    }
}

/// Record rendered C++20 parameter types in `stbl` so `match` knows static `std::variant` and struct scrutinees.
pub fn xar_cpp_record_param_types(pnames: Val, ptypes: Val, stbl: Val) -> Val {
    if (pnames.is_none() || ptypes.is_none()) {
        stbl
    } else {
        let nm = head(pnames);
        let ty = head(ptypes);
        xar_cpp_record_param_types(tail(pnames), tail(ptypes), if (stringp(ty) && (!(nm == "_"))) {
            if ((ty == "AlVal") || (ty == "auto")) {
                map_put(stbl, concat("__cpp_vty_", nm), ty)
            } else {
                map_put(map_put(stbl, concat("__cpp_ltype_", nm), ty), concat("__cpp_vty_", nm), ty)
            }
        } else {
            stbl
        })
    }
}

/// Record which bound parameters have static Alien `list` types (including `&rest` tails) so `(null xs)` distinguishes empty lists from empty vectors.
pub fn xar_cpp_record_param_lists(pnames: Val, raw_params: Val, is_macro: Val, env: Val, stbl: Val) -> Val {
    if (pnames.is_none() || raw_params.is_none()) {
        stbl
    } else if (pairp(raw_params) &&
        symbolp(head(raw_params)) &&
        (string_downcase(head(raw_params).to_string()) == "&rest")) {
        let nm = head(pnames);
        if (nm == "_") {
            stbl
        } else {
            map_put(stbl, concat("__cpp_is_list_", nm), true)
        }
    } else if pairp(raw_params) {
        let (_sym, has_ty, ty, _hp, _pr) = xar_split_typed_param(head(raw_params));
        let nm = head(pnames);
        let st2 = if ((!(nm == "_")) &&
                al_truthy(&(has_ty)) &&
                al_truthy(&(xar_cpp_alien_ty_is_list_p(ty, env, stbl)))) {
            map_put(stbl, concat("__cpp_is_list_", nm), true)
        } else {
            stbl
        };
        xar_cpp_record_param_lists(tail(pnames), tail(raw_params), is_macro, env, st2)
    } else if (symbolp(raw_params) && al_truthy(&(is_macro))) {
        let nm = head(pnames);
        if (nm == "_") {
            stbl
        } else {
            map_put(stbl, concat("__cpp_is_list_", nm), true)
        }
    } else {
        stbl
    }
}

/// Format bound parameter names and C++20 types for forward prototypes, collecting a variadic `&rest`
/// tail into one `const std::vector<T>& nm` parameter (`T` is `AlVal` when the tail is untyped) and
/// emitting unnamed types for `_`.
pub fn xar_cpp_fmt_params(pnames: Val, ptypes: Val, has_rest: Val, acc: Val) -> Val {
    if pnames.is_none() {
        string_join(reverse(acc), ", ")
    } else {
        let nm = head(pnames);
        let ty = head(ptypes);
        let is_last = tail(pnames).is_none();
        let rest_ty = (if (ty.is_none() || (ty == "auto")) { "AlVal" } else { ty });
        let entry = (if (al_truthy(&(has_rest)) && al_truthy(&(is_last))) { concat("const std::vector<", rest_ty, ">&", (if (nm == "_") { "" } else { concat(" ", nm) })) } else { (if (nm == "_") { ty } else { concat(ty, " ", nm) }) });
        xar_cpp_fmt_params(tail(pnames), tail(ptypes), has_rest, cons(entry, acc))
    }
}

/// Format parameter declarations for function/lambda definitions, marking unused parameters `[[maybe_unused]]` for `-Werror=unused-parameter` and keeping the typed `&rest` element type the prototype declares.
pub fn xar_cpp_fmt_params_def_loop(pnames: Val, ptypes: Val, raws: Val, has_rest: Val, used_syms: Val, acc: Val) -> Val {
    if pnames.is_none() {
        string_join(reverse(acc), ", ")
    } else {
        let nm = head(pnames);
        let ty = head(ptypes);
        let raw = (if pairp(raws) { head(raws) } else { "_" });
        let rem_r = (if pairp(raws) { tail(raws) } else { None });
        let is_last = tail(pnames).is_none();
        let rest_ty = (if (ty.is_none() || (ty == "auto")) { "AlVal" } else { ty });
        let is_unused = ((!(nm == "_")) && ((!used_syms.is_none()) && (!used_syms.contains_key(raw))));
        let mu = (if al_truthy(&(is_unused)) { "[[maybe_unused]] " } else { "" });
        let elide_wild = ((nm == "_") && (used_syms.is_none() || (!used_syms.contains_key(raw))));
        let entry = (if (al_truthy(&(has_rest)) && al_truthy(&(is_last))) { concat((if al_truthy(&(elide_wild)) { "" } else { mu }), "const std::vector<", rest_ty, ">&", (if al_truthy(&(elide_wild)) { "" } else { concat(" ", nm) })) } else { (if al_truthy(&(elide_wild)) { ty } else { concat(mu, ty, " ", nm) }) });
        xar_cpp_fmt_params_def_loop(tail(pnames), tail(ptypes), rem_r, has_rest, used_syms, cons(entry, acc))
    }
}

/// Format function or lambda definition parameters with `[[maybe_unused]]` on parameters absent from `used-syms`.
pub fn xar_cpp_fmt_params_def(pnames: Val, ptypes: Val, raw_params: Val, has_rest: Val, used_syms: Val, is_macro: Val) -> Val {
    let raws = xar_cpp_raw_param_names_loop(raw_params, is_macro, None);
    xar_cpp_fmt_params_def_loop(pnames, ptypes, raws, has_rest, used_syms, None)
}

/// Inspect a list of `cond`/`case`/`match` clauses for a multi-value `(values ...)` tail arity >= 2.
pub fn xar_cpp_clauses_values_arity(clauses: Val, is_match: Val) -> Val {
    if (!pairp(clauses)) {
        0
    } else {
        let cl = head(clauses);
        let a = (if (!pairp(cl)) { 0 } else { (if al_truthy(&(is_match)) { {
            let (_p, _hg, _g, b) = xar_split_match_clause(cl);
            xar_cpp_body_values_arity(b)
        } } else { (if pairp(tail(cl)) { xar_cpp_body_values_arity(tail(cl)) } else { 0 }) }) });
        if (a >= 2) {
            a
        } else {
            xar_cpp_clauses_values_arity(tail(clauses), is_match)
        }
    }
}

/// Inspect a single expression in tail position to infer multi-return `(values ...)` arity (including `cond`/`case`/`match`).
pub fn xar_cpp_expr_values_arity(e: Val) -> Val {
    if (!(pairp(e) && symbolp(head(e)))) {
        0
    } else {
        let hn = head(e).to_string();
        let args = tail(e);
        if (hn == "values") {
            xar_proper_list_len(args)
        } else if ((hn == "let") || (hn == "let*") || (hn == "par-let")) {
            if (pairp(args) && pairp(tail(args))) {
                xar_cpp_body_values_arity(tail(args))
            } else {
                0
            }
        } else if ((hn == "mv-let") || (hn == "bind")) {
            if (pairp(args) && pairp(tail(args)) && pairp(tail(tail(args)))) {
                xar_cpp_body_values_arity(tail(tail(args)))
            } else {
                0
            }
        } else if ((hn == "progn") || (hn == "with-arena")) {
            xar_cpp_body_values_arity(args)
        } else if ((hn == "if") && (xar_proper_list_len(args) >= 2)) {
            let a1 = xar_cpp_expr_values_arity(head(tail(args)));
            if (a1 >= 2) {
                a1
            } else if pairp(tail(tail(args))) {
                xar_cpp_expr_values_arity(head(tail(tail(args))))
            } else {
                0
            }
        } else if (hn == "cond") {
            xar_cpp_clauses_values_arity(args, None)
        } else if ((hn == "case") && pairp(args)) {
            xar_cpp_clauses_values_arity(tail(args), None)
        } else if ((hn == "match") && pairp(args)) {
            xar_cpp_clauses_values_arity(tail(args), true)
        } else {
            0
        }
    }
}

/// Render the prototype line for a C++20 function or macro, using concrete `std::tuple<AlVal, ...>` (never deduced `auto`) for inferred multi-return.
pub fn xar_cpp_render_defun_proto(form: Val, kind_tag: Val, env0: Val, stbl: Val) -> Val {
    let (_fn_sym, fn_raw, tparams0) = xar_split_fn_hdr(head(tail(form)));
    let (tparams_all, evars) = xar_partition_tparams(tparams0);
    let lenvs = xar_t12_len_tparams(form, tparams_all);
    let tparams = xar_t12_strip_len_tps(tparams_all, lenvs, None);
    let params = head(tail(tail(form)));
    let rest = tail(tail(tail(form)));
    let kw = xar_env_kw(env0);
    let cm = xar_env_curmod(env0);
    let fn_name = xar_cpp_fn_name_for(fn_raw, cm, kw);
    let mod_ctx = xar_env_to_mod_ctx(env0);
    if (!(params.is_none() || pairp(params) || symbolp(params))) {
        ""
    } else {
        let (tvars, tpset0) = xar_cpp_disambig_tparams(tparams, kw, env0, stbl, None);
        let tpset = xar_t12_tpset_with_lens(tpset0, lenvs);
        let bounds = xar_tparam_bounds(tparams, xar_hdr_constraints(head(tail(form))), None);
        let evset = (if evars.is_none() { None } else { xar_tparam_strs_to_set(evars, HashMap::new()) });
        let stbl_tp = xar_stbl_with_evset(xar_stbl_with_tpset(stbl, tpset), evset);
        let tdecl = (if (!xar_t15_where(head(tail(form))).is_none()) { xar_t15_cpp_tparams_decl(head(tail(form)), tvars, bounds, env0, stbl_tp, kw, tpset) } else { (if al_truthy(&(xar_any_bounds_p(bounds))) { xar_cpp_tparams_decl_b(tvars, bounds, env0, stbl, kw, None, None) } else { xar_cpp_fmt_tparams_decl_opts(tvars, true, None) }) });
        let (has_ret, raw_ret, _hc, _cs, _rq, _en, _dc, body) = xar_split_defun_parts_ev(rest, evset);
        let (ret_ty_expr, _hrp, _rpred) = if al_truthy(&(has_ret)) {
    xar_split_ret_refinement_tp(raw_ret, stbl_tp, tpset, mod_ctx)
} else {
    (None, None, None)
};
        let (pnames, ptypes, has_rest, _pr, _up, env1) = xar_cpp_bind_params(params, (kind_tag == "macro"), env0, stbl_tp);
        let inferred_mv = (if al_truthy(&(has_ret)) { 0 } else { xar_cpp_body_values_arity(body) });
        let ret_ann = (if al_truthy(&(has_ret)) { xar_cpp_render_ret_type_tp(ret_ty_expr, kw, env1, stbl_tp, tpset) } else { (if (inferred_mv >= 2) { xar_cpp_tuple_alval_loop(inferred_mv, None) } else { "AlVal" }) });
        let pstr = xar_cpp_fmt_params(pnames, ptypes, has_rest, None);
        concat(tdecl, "[[nodiscard]] ", ret_ann, " ", fn_name, "(", pstr, ");\n")
    }
}

/// Collect non-quoted symbols inside a quasiquote template matching `want` (or all when `want` is `nil`), skipping leaf atoms inline.
pub fn xar_cpp_collect_qq_refs_in(expr: Val, depth: Val, want: Val, acc: Val) -> Val {
    if (!pairp(expr)) {
        acc
    } else {
        let a = head(expr);
        if (symbolp(a) &&
            (al_eq(a, sym("unquote")) || al_eq(a, sym("unquote-splicing"))) &&
            pairp(tail(expr))) {
            if (depth == 1) {
                xar_cpp_collect_form_refs_in(head(tail(expr)), want, acc)
            } else {
                xar_cpp_collect_qq_refs_in(head(tail(expr)), al_wrap((depth - 1)), want, acc)
            }
        } else if (symbolp(a) && al_eq(a, sym("quasiquote")) && pairp(tail(expr))) {
            xar_cpp_collect_qq_refs_in(head(tail(expr)), al_wrap((depth + 1)), want, acc)
        } else if pairp(a) {
            xar_cpp_collect_qq_refs_in(tail(expr), depth, want, xar_cpp_collect_qq_refs_in(a, depth, want, acc))
        } else {
            xar_cpp_collect_qq_refs_in(tail(expr), depth, want, acc)
        }
    }
}

/// Single-pass filtered symbol collector inserting referenced symbols matching `want` (or all when `nil`) into `acc`, handling leaf atoms inline.
pub fn xar_cpp_collect_form_refs_in(expr: Val, want: Val, acc: Val) -> Val {
    if pairp(expr) {
        let a = head(expr);
        if symbolp(a) {
            if al_eq(a, sym("quote")) {
                acc
            } else if al_eq(a, sym("quasiquote")) {
                if pairp(tail(expr)) {
                    xar_cpp_collect_qq_refs_in(head(tail(expr)), 1, want, acc)
                } else {
                    acc
                }
            } else {
                let s = a.to_string();
                let acc1 = if ((want.is_none() || want.contains_key(s)) && (!acc.contains_key(s))) {
                    map_put(acc, s, true)
                } else {
                    acc
                };
                xar_cpp_collect_form_refs_in(tail(expr), want, acc1)
            }
        } else if pairp(a) {
            xar_cpp_collect_form_refs_in(tail(expr), want, xar_cpp_collect_form_refs_in(a, want, acc))
        } else {
            xar_cpp_collect_form_refs_in(tail(expr), want, acc)
        }
    } else if symbolp(expr) {
        let s = expr.to_string();
        if ((want.is_none() || want.contains_key(s)) && (!acc.contains_key(s))) {
            map_put(acc, s, true)
        } else {
            acc
        }
    } else {
        acc
    }
}

/// Single-pass symbol collector inserting every referenced symbol name in `expr` into HAMT set `acc` (O(|expr|)).
pub fn xar_cpp_collect_form_refs(expr: Val, acc: Val) -> Val {
    xar_cpp_collect_form_refs_in(expr, None, acc)
}

/// Fused single-pass AST walk collecting both `(setq sym ...)` targets and referenced symbols in `want` (when non-nil).
pub fn xar_cpp_collect_muts_and_used(expr: Val, want: Val, muts: Val, used: Val) -> Val {
    if pairp(expr) {
        let a = head(expr);
        if symbolp(a) {
            if al_eq(a, sym("quote")) {
                (muts, used)
            } else if al_eq(a, sym("quasiquote")) {
                if ((!want.is_none()) && pairp(tail(expr))) {
                    (muts, xar_cpp_collect_qq_refs_in(head(tail(expr)), 1, want, used))
                } else {
                    (muts, used)
                }
            } else if (al_eq(a, sym("setq")) && pairp(tail(expr)) && symbolp(head(tail(expr)))) {
                let sv = head(tail(expr)).to_string();
                let m1 = (if muts.contains_key(sv) { muts } else { map_put(muts, sv, true) });
                let u1 = if ((!want.is_none()) && want.contains_key(sv) && (!used.contains_key(sv))) {
                    map_put(used, sv, true)
                } else {
                    used
                };
                let u2 = if ((!want.is_none()) && want.contains_key("setq") && (!u1.contains_key("setq"))) {
                    map_put(u1, "setq", true)
                } else {
                    u1
                };
                xar_cpp_collect_muts_and_used(tail(tail(expr)), want, m1, u2)
            } else {
                let u1 = if (!want.is_none()) {
                    {
                        let s = a.to_string();
                        if (want.contains_key(s) && (!used.contains_key(s))) {
                            map_put(used, s, true)
                        } else {
                            used
                        }
                    }
                } else {
                    used
                };
                xar_cpp_collect_muts_and_used(tail(expr), want, muts, u1)
            }
        } else if pairp(a) {
            let (m1, u1) = xar_cpp_collect_muts_and_used(a, want, muts, used);
            xar_cpp_collect_muts_and_used(tail(expr), want, m1, u1)
        } else {
            xar_cpp_collect_muts_and_used(tail(expr), want, muts, used)
        }
    } else if ((!want.is_none()) && symbolp(expr)) {
        let s = expr.to_string();
        if (want.contains_key(s) && (!used.contains_key(s))) {
            (muts, map_put(used, s, true))
        } else {
            (muts, used)
        }
    } else {
        (muts, used)
    }
}

/// Check whether a form is a `def`/`defun`/`def-`/`defun-local`/`defmacro` callable declaration.
pub fn xar_cpp_is_fn_or_macro_p(f: Val) -> Val {
    if pairp(f) {
        if symbolp(head(f)) {
            if (xar_proper_list_len(f) >= 3) {
                al_or(
                    if (al_eq(head(f), sym("def")) ||
                            al_eq(head(f), sym("defun")) ||
                            al_eq(head(f), sym("def-")) ||
                            al_eq(head(f), sym("defun-local"))) {
                        xar_fn_hdr_p(head(tail(f)))
                    } else {
                        None
                    },
                    || (al_eq(head(f), sym("defmacro")) && symbolp(head(tail(f))))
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

/// Extract the raw name and kind tag of a `def`/`defmacro` form, or `nil`.
pub fn xar_cpp_fn_form_info(f: Val) -> Val {
    if (!al_truthy(&(xar_cpp_is_fn_or_macro_p(f)))) {
        (None, None)
    } else {
        let hn = head(f);
        if al_eq(hn, sym("defmacro")) {
            (head(tail(f)).to_string(), "macro")
        } else {
            let (_fsym, fraw, _tps) = xar_split_fn_hdr(head(tail(f)));
            (fraw, (if (al_eq(hn, sym("def-")) || al_eq(hn, sym("defun-local"))) { "local" } else { "pub" }))
        }
    }
}

/// Emit `struct Name;` forward declarations for surviving structs in `forms` right before function prototypes.
pub fn xar_cpp_collect_struct_fwds_loop(forms: Val, idx: Val, last_ty: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if forms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (al_eq(head(f), sym("struct")) || al_eq(head(f), sym("defstruct"))) &&
            pairp(tail(f)) &&
            (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
            let (_ssym, sname_raw, tparams) = xar_split_type_hdr(head(tail(f)));
            let kw = xar_env_kw(env);
            let cm = xar_env_curmod(env);
            let cname = xar_cpp_decl_pascal(sname_raw, cm, stbl, kw);
            if (!(last_ty.get(cname) == idx)) {
                xar_cpp_collect_struct_fwds_loop(rem, al_wrap((idx + 1)), last_ty, env, stbl, acc)
            } else {
                let (tvars, _tpset) = xar_cpp_disambig_tparams(tparams, kw, env, stbl, vec![cname]);
                let tdecl = xar_cpp_fmt_tparams_decl(tvars, None);
                xar_cpp_collect_struct_fwds_loop(rem, al_wrap((idx + 1)), last_ty, env, stbl, cons(concat(tdecl, "struct ", cname, ";\n"), acc))
            }
        } else {
            xar_cpp_collect_struct_fwds_loop(rem, al_wrap((idx + 1)), last_ty, env, stbl, acc)
        }
    }
}

/// Collect forward declarations and the set of forward-declared C++ function names in O(N).
pub fn xar_cpp_collect_fwd_decls_loop(forms: Val, idx: Val, last_val: Val, want_fns: Val, seen_refs: Val, env: Val, stbl: Val, acc: Val, fwd_set: Val) -> Val {
    if forms.is_none() {
        ((if acc.is_none() { "" } else { concat(bytes_concat(reverse(acc)), "\n") }), fwd_set)
    } else {
        let f = head(forms);
        let rem = tail(forms);
        let skip_seen = (
            pairp(f) &&
            (symbolp(head(f)) && (al_eq(head(f), sym("export")) || al_eq(head(f), sym("import"))))
        );
        let kw = xar_env_kw(env);
        let cm = xar_env_curmod(env);
        let (fraw, ktag) = xar_cpp_fn_form_info(f);
        let cn = (if fraw.is_none() { None } else { xar_cpp_fn_name_for(fraw, cm, kw) });
        let is_surv = (if fraw.is_none() { true } else { (last_val.get(cn) == idx) });
        let needs_fwd = if (!fraw.is_none()) {
            (if al_truthy(&(is_surv)) { seen_refs.contains_key(fraw) } else { None })
        } else {
            None
        };
        let proto = (if al_truthy(&(needs_fwd)) { xar_cpp_render_defun_proto(f, ktag, env, stbl) } else { "" });
        let has_p = (proto.len() > 0);
        let acc2 = (if al_truthy(&(has_p)) { cons(proto, acc) } else { acc });
        let fwd2 = (if al_truthy(&(has_p)) { map_put(fwd_set, cn, true) } else { fwd_set });
        let seen2 = if (al_truthy(&(skip_seen)) || (!al_truthy(&(is_surv)))) {
            seen_refs
        } else {
            xar_cpp_collect_form_refs_in(f, want_fns, seen_refs)
        };
        xar_cpp_collect_fwd_decls_loop(rem, al_wrap((idx + 1)), last_val, want_fns, seen2, env, stbl, acc2, fwd2)
    }
}

/// Render a top-level or namespace `def`/`defun`/`def-`/`defmacro` as a clean C++20 function or `inline const auto`.
pub fn xar_cpp_render_defun_env(form: Val, kind_tag: Val, env0: Val, stbl: Val) -> Val {
    let (_fn_sym, fn_raw, tparams0) = xar_split_fn_hdr(head(tail(form)));
    let (tparams_all, evars) = xar_partition_tparams(tparams0);
    let lenvs = xar_t12_len_tparams(form, tparams_all);
    let tparams = xar_t12_strip_len_tps(tparams_all, lenvs, None);
    let params = head(tail(tail(form)));
    let rest = tail(tail(tail(form)));
    let kw = xar_env_kw(env0);
    let cm = xar_env_curmod(env0);
    let fn_name = xar_cpp_fn_name_for(fn_raw, cm, kw);
    let mod_ctx = xar_env_to_mod_ctx(env0);
    let fwd_fns = stbl.get("__cpp_fwd_fns");
    let was_fwd = ((!fwd_fns.is_none()) && fwd_fns.contains_key(fn_name));
    let (tvars, tpset0) = xar_cpp_disambig_tparams(tparams, kw, env0, stbl, None);
    let tpset = xar_t12_tpset_with_lens(tpset0, lenvs);
    let bounds = xar_tparam_bounds(tparams, xar_hdr_constraints(head(tail(form))), None);
    let evset = (if evars.is_none() { None } else { xar_tparam_strs_to_set(evars, HashMap::new()) });
    let stbl_tp = xar_stbl_with_evset(xar_stbl_with_tpset(stbl, tpset), evset);
    let tdecl = (if (!xar_t15_where(head(tail(form))).is_none()) { xar_t15_cpp_tparams_decl(head(tail(form)), tvars, bounds, env0, stbl_tp, kw, tpset) } else { (if al_truthy(&(xar_any_bounds_p(bounds))) { xar_cpp_tparams_decl_b(tvars, bounds, env0, stbl, kw, None, None) } else { xar_cpp_fmt_tparams_decl_opts(tvars, (!al_truthy(&(was_fwd))), None) }) });
    if (!(params.is_none() || pairp(params) || symbolp(params))) {
        concat("inline const auto ", fn_name, " = ", xar_cpp_render_expr(params, env0, stbl), ";\n\n")
    } else {
        let (has_ret, raw_ret, has_cap, cap_spec, reqs0, ens0, decs, body) = xar_split_defun_parts_ev(rest, evset);
        let (ret_ty_expr, has_rpred, rpred) = if al_truthy(&(has_ret)) {
    xar_split_ret_refinement_tp(raw_ret, stbl_tp, tpset, mod_ctx)
} else {
    (None, None, None)
};
        let (pnames, ptypes, has_rest, param_reqs, uniq_ps, env1) = xar_cpp_bind_params(params, (kind_tag == "macro"), env0, stbl_tp);
        let is_mac = (kind_tag == "macro");
        let reqs = xar_append_fast(param_reqs, reqs0);
        let ens = (if al_truthy(&(has_rpred)) { cons(rpred, ens0) } else { ens0 });
        let want_ps = (if params.is_none() { None } else { xar_cpp_param_raw_set(params, is_mac, HashMap::new()) });
        let (muts0, used0) = xar_cpp_collect_muts_and_used(body, want_ps, HashMap::new(), HashMap::new());
        let muts = (if (map_keys(muts0).len() == 0) { None } else { muts0 });
        let stbl_in = map_put(map_put(xar_cpp_stbl_in_fn(stbl_tp), "__cpp_muts", muts), "__cpp_cur_ret_ty", None);
        let stbl_fn0 = xar_cpp_record_param_types(pnames, ptypes, stbl_in);
        let stbl_fn = xar_cpp_record_param_lists(pnames, params, is_mac, env1, stbl_fn0);
        let inferred_mv = (if al_truthy(&(has_ret)) { 0 } else { xar_cpp_body_values_arity(body) });
        let multi_ret = al_or(
            (if al_truthy(&(has_ret)) { xar_cpp_multi_ret_ty_p(ret_ty_expr) } else { None }),
            || (inferred_mv >= 2)
        );
        let ret_ann = (if al_truthy(&(has_ret)) { xar_cpp_render_ret_type_tp(ret_ty_expr, kw, env1, stbl_fn, tpset) } else { (if (inferred_mv >= 2) { xar_cpp_tuple_alval_loop(inferred_mv, None) } else { "AlVal" }) });
        let ret_mode = (if ((ret_ann == "AlVal") || (ret_ann.len() == 0)) { "ret" } else { "ret-typed" });
        let stbl_body = if (ret_mode == "ret-typed") {
            map_put(stbl_fn, "__cpp_cur_ret_ty", ret_ann)
        } else {
            map_put(stbl_fn, "__cpp_cur_ret_ty", None)
        };
        let uniq_all = if (al_truthy(&(has_ret)) && al_truthy(&(xar_ty_is_unique_p(ret_ty_expr)))) {
            xar_append_fast(uniq_ps, vec![concat("-> ", ret_ty_expr.to_string())])
        } else {
            uniq_ps
        };
        let cap_s = (if al_truthy(&(has_cap)) { xar_fmt_cap_spec(cap_spec) } else { (if (!evars.is_none()) { string_join(evars, " ") } else { None }) });
        let kind_cmt = (if (kind_tag == "local") { "// local\n" } else { (if al_truthy(&(is_mac)) { "// macro\n" } else { "" }) });
        let cap_cmt = if cap_s.is_none() {
            ""
        } else {
            concat("// effects: ", xar_cpp_sanitize_comment(cap_s, None), "\n")
        };
        let uniq_cmt = if uniq_all.is_none() {
            ""
        } else {
            concat("// !unique: ", xar_cpp_sanitize_comment(string_join(uniq_all, ", "), None), "\n")
        };
        let used1 = if (want_ps.is_none() || reqs.is_none()) {
            used0
        } else {
            xar_cpp_collect_form_refs_in(reqs, want_ps, used0)
        };
        let used2 = if (want_ps.is_none() || ens.is_none()) {
            used1
        } else {
            xar_cpp_collect_form_refs_in(ens, want_ps, used1)
        };
        let used_syms = if (want_ps.is_none() || decs.is_none()) {
            used2
        } else {
            xar_cpp_collect_form_refs_in(decs, want_ps, used2)
        };
        let dec_s = xar_cpp_render_contract_comments(decs, "decreases", env1, stbl_fn, None);
        let req_s = xar_cpp_render_contract_asserts(reqs, "requires", env1, stbl_fn, None);
        let pstr = xar_cpp_fmt_params_def(pnames, ptypes, params, has_rest, used_syms, is_mac);
        let bstr = (if ens.is_none() { xar_cpp_render_stmts(body, ret_mode, 1, env1, stbl_body, multi_ret, None) } else { (if al_truthy(&(multi_ret)) { concat(xar_cpp_render_contract_comments(ens, "ensures", env1, stbl_fn, None), xar_cpp_render_stmts(body, ret_mode, 1, env1, stbl_body, multi_ret, None)) } else { {
            let (res_nm, env_ens) = xar_cpp_env_alloc(sym("result"), env1);
            let stbl_ens = if (stringp(ret_ann) && (!(ret_ann == "AlVal"))) {
                map_put(stbl_fn, concat("__cpp_ltype_", res_nm), ret_ann)
            } else {
                stbl_fn
            };
            let res_bind = if (pairp(body) && tail(body).is_none() && (!al_truthy(&(xar_cpp_compound_form_p(head(body)))))) {
                concat("  const ", ret_ann, " ", res_nm, " = ", xar_cpp_render_ret_expr(head(body), env1, stbl_body), ";\n")
            } else {
                concat("  const ", ret_ann, " ", res_nm, " = [&]() -> ", ret_ann, " {\n", xar_cpp_render_stmts(body, ret_mode, 2, env1, stbl_body, None, None), "  }();\n")
            };
            concat(res_bind, xar_cpp_render_contract_asserts(ens, "ensures", env_ens, stbl_ens, None), "  return ", res_nm, ";\n")
        } }) });
        concat(kind_cmt, cap_cmt, uniq_cmt, tdecl, "[[nodiscard]] ", ret_ann, " ", fn_name, "(", pstr, ") {\n", dec_s, req_s, bstr, "}\n\n")
    }
}

/// Prepare deduplicated C++20 struct field names, constructor param names, and field types (boxing recursive/incomplete types in `AlBox<T>`).
pub fn xar_cpp_prep_struct_fields(fields: Val, env: Val, stbl: Val, kw: Val, tpset: Val, box_set: Val, acc_fn: Val, acc_pn: Val, acc_t: Val, seen_f: Val) -> Val {
    if (!pairp(fields)) {
        (reverse(acc_fn), reverse(acc_pn), reverse(acc_t))
    } else {
        let (fsym, has_ty, ty) = xar_split_typed_item(head(fields));
        let fbase = xar_cpp_sanitize_ident(fsym.to_string(), kw);
        let fnm = (if seen_f.contains_key(fbase) { xar_mangle_fresh(fbase, 2, seen_f, seen_f) } else { fbase });
        let pnm = fnm;
        let stbl_b = if (box_set.is_none() || stbl.is_none()) {
            stbl
        } else {
            map_put(stbl, "__cpp_box_types", box_set)
        };
        let fty = if al_truthy(&(has_ty)) {
            xar_cpp_render_type_tp(ty, kw, env, stbl_b, tpset)
        } else {
            "AlVal"
        };
        xar_cpp_prep_struct_fields(tail(fields), env, stbl, kw, tpset, box_set, cons(fnm, acc_fn), cons(pnm, acc_pn), cons(fty, acc_t), map_put(seen_f, fnm, true))
    }
}

/// Format C++20 struct member declarations as 2-space indented `Type field;` lines.
pub fn xar_cpp_struct_field_lines(fnames: Val, ftypes: Val, acc: Val) -> Val {
    if fnames.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xar_cpp_struct_field_lines(tail(fnames), tail(ftypes), cons(concat("  ", head(ftypes), " ", head(fnames), ";\n"), acc))
    }
}

/// Format brace-initializer arguments as comma-separated `std::move(param)` items for C++20 constructors.
pub fn xar_cpp_ctor_inits(pnames: Val, acc: Val) -> Val {
    if pnames.is_none() {
        string_join(reverse(acc), ", ")
    } else {
        xar_cpp_ctor_inits(tail(pnames), cons(concat("std::move(", head(pnames), ")"), acc))
    }
}

/// Render `(struct ...)` / `(defstruct ...)` as a C++20 `struct Name { ... };` plus an inline `make_name` constructor unless user-defined.
pub fn xar_cpp_render_defstruct_env(form: Val, env: Val, stbl: Val, fwd_types: Val, box_set: Val) -> Val {
    let (_ssym, sname_raw, tparams) = xar_split_type_hdr(head(tail(form)));
    let kw = xar_env_kw(env);
    let cm = xar_env_curmod(env);
    let slow = string_downcase(sname_raw);
    let cname = xar_cpp_decl_pascal(sname_raw, cm, stbl, kw);
    let was_fwd = ((!fwd_types.is_none()) && fwd_types.contains_key(slow));
    let (tvars, tpset) = xar_cpp_disambig_tparams(tparams, kw, env, stbl, vec![cname]);
    let tdecl = xar_cpp_fmt_tparams_decl_opts(tvars, (!al_truthy(&(was_fwd))), None);
    let tdecl_ctor = xar_cpp_fmt_tparams_decl(tvars, None);
    let tuse = xar_cpp_fmt_tparams_use(tvars);
    let stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams);
    let fields = xar_struct_fields_ctx(
        form,
        stbl_tp,
        (if tpset.is_none() { HashMap::new() } else { tpset }),
        xar_env_to_mod_ctx(env)
    );
    let bset = map_put((if box_set.is_none() { HashMap::new() } else { box_set }), slow, true);
    let (fnames, pnames, ftypes) = xar_cpp_prep_struct_fields(fields, env, stbl_tp, kw, tpset, bset, None, None, None, HashMap::new());
    let sdef = if fnames.is_none() {
        concat(tdecl, "struct ", cname, " {};\n\n")
    } else {
        concat(tdecl, "struct ", cname, " {\n", xar_cpp_struct_field_lines(fnames, ftypes, None), "};\n\n")
    };
    let make_raw = concat("make-", sname_raw);
    let user_has_make = (!xar_env_rmap(env).get(make_raw).is_none());
    let make_fn = xar_cpp_sanitize_ident(make_raw, kw);
    let ctor = if al_truthy(&(user_has_make)) {
        ""
    } else {
        concat(tdecl_ctor, "[[nodiscard]] inline ", cname, tuse, " ", make_fn, "(", xar_cpp_ctor_params(pnames, ftypes, None), ") {\n", "  return ", cname, tuse, "{", xar_cpp_ctor_inits(pnames, None), "};\n", "}\n\n")
    };
    concat(sdef, ctor)
}

/// Collect PascalCase names of a `data`/`deftype` ADT and all its variants for seeding template-parameter disambiguation.
pub fn xar_cpp_data_decl_names(variants: Val, tname: Val, cm: Val, stbl: Val, kw: Val, single_same: Val, acc: Val) -> Val {
    if variants.is_none() {
        cons(tname, acc)
    } else {
        let v = head(variants);
        let vraw = (if pairp(v) { head(v).to_string() } else { v.to_string() });
        let vname0 = xar_cpp_decl_pascal(vraw, cm, stbl, kw);
        let vname = if ((!al_truthy(&(single_same))) && (vname0 == tname)) {
            concat(vname0, "Variant")
        } else {
            vname0
        };
        xar_cpp_data_decl_names(tail(variants), tname, cm, stbl, kw, single_same, cons(vname, cons(vname0, acc)))
    }
}

/// Check whether a type AST expression references any type name in `tset` (for recursive or forward-referenced types).
pub fn xar_cpp_ty_refs_set_p(ty: Val, tset: Val) -> Val {
    if tset.is_none() {
        None
    } else if symbolp(ty) {
        let (_isb, nm) = xar_strip_bang(string_downcase(ty.to_string()));
        tset.contains_key(nm)
    } else if (pairp(ty) && symbolp(head(ty))) {
        let (_isb, hn) = xar_strip_bang(string_downcase(head(ty).to_string()));
        if tset.contains_key(hn) {
            true
        } else if ((hn == "?") || (hn == "tuple") || (hn == "pair") || (hn == "struct")) {
            xar_cpp_ty_list_refs_set_p(tail(ty), tset)
        } else {
            None
        }
    } else {
        None
    }
}

/// Check whether any type expression in a list references a type in `tset`.
pub fn xar_cpp_ty_list_refs_set_p(tys: Val, tset: Val) -> Val {
    if (!pairp(tys)) {
        None
    } else if al_truthy(&(xar_cpp_ty_refs_set_p(head(tys), tset))) {
        true
    } else {
        xar_cpp_ty_list_refs_set_p(tail(tys), tset)
    }
}

/// Collect into `acc` every type name from `cand-set` referenced directly (or inside `?`/`pair`/`tuple`) by `ty`.
pub fn xar_cpp_collect_ty_refs(ty: Val, cand_set: Val, acc: Val) -> Val {
    if cand_set.is_none() {
        acc
    } else if symbolp(ty) {
        let (_isb, nm) = xar_strip_bang(string_downcase(ty.to_string()));
        if cand_set.contains_key(nm) {
            map_put(acc, nm, true)
        } else {
            acc
        }
    } else if (pairp(ty) && symbolp(head(ty))) {
        let (_isb, hn) = xar_strip_bang(string_downcase(head(ty).to_string()));
        let a1 = (if cand_set.contains_key(hn) { map_put(acc, hn, true) } else { acc });
        xar_cpp_collect_ty_list_refs(tail(ty), cand_set, a1)
    } else {
        acc
    }
}

/// Collect type references across a list of type expressions.
pub fn xar_cpp_collect_ty_list_refs(tys: Val, cand_set: Val, acc: Val) -> Val {
    if (!pairp(tys)) {
        acc
    } else {
        xar_cpp_collect_ty_list_refs(tail(tys), cand_set, xar_cpp_collect_ty_refs(head(tys), cand_set, acc))
    }
}

/// Collect type references from a list of struct/variant field descriptors.
pub fn xar_cpp_collect_fields_ty_refs(fields: Val, cand_set: Val, acc: Val) -> Val {
    if (!pairp(fields)) {
        acc
    } else {
        let (_fs, has_ty, ty) = xar_split_typed_item(head(fields));
        xar_cpp_collect_fields_ty_refs(tail(fields), cand_set, (if al_truthy(&(has_ty)) { xar_cpp_collect_ty_refs(ty, cand_set, acc) } else { acc }))
    }
}

/// Collect type references across all variants of a `(data ...)` / `(deftype ...)` form.
pub fn xar_cpp_collect_variants_ty_refs(vs: Val, cand_set: Val, acc: Val) -> Val {
    if (!pairp(vs)) {
        acc
    } else {
        let v = head(vs);
        xar_cpp_collect_variants_ty_refs(tail(vs), cand_set, (if pairp(v) { xar_cpp_collect_fields_ty_refs(tail(v), cand_set, acc) } else { acc }))
    }
}

/// Test whether any variant field in a `(data ...)` / `(deftype ...)` form references `tlow` (self-recursive ADT).
pub fn xar_cpp_fields_ref_self_p(fields: Val, tlow: Val) -> Val {
    if (!pairp(fields)) {
        None
    } else {
        let (_fs, has_ty, ty) = xar_split_typed_item(head(fields));
        if (al_truthy(&(has_ty)) &&
            al_truthy(&(xar_cpp_ty_refs_set_p(ty, map_put(HashMap::new(), tlow, true))))) {
            true
        } else {
            xar_cpp_fields_ref_self_p(tail(fields), tlow)
        }
    }
}

/// Test whether any variant of an ADT is self-recursive.
pub fn xar_cpp_data_is_self_rec_p(variants: Val, tlow: Val) -> Val {
    if (!pairp(variants)) {
        None
    } else {
        let v = head(variants);
        if (pairp(v) && al_truthy(&(xar_cpp_fields_ref_self_p(tail(v), tlow)))) {
            true
        } else {
            xar_cpp_data_is_self_rec_p(tail(variants), tlow)
        }
    }
}

/// Collect variant type expressions (`Variant` or `Variant<A>`) for `using Name = std::variant<...>;`.
pub fn xar_cpp_data_variant_types(variants: Val, tname: Val, tvars: Val, cm: Val, stbl: Val, kw: Val, single_same: Val, acc: Val) -> Val {
    if variants.is_none() {
        reverse(acc)
    } else {
        let v = head(variants);
        let vraw = (if pairp(v) { head(v).to_string() } else { v.to_string() });
        let vname0 = xar_cpp_decl_pascal(vraw, cm, stbl, kw);
        let vname = if ((!al_truthy(&(single_same))) && (vname0 == tname)) {
            concat(vname0, "Variant")
        } else {
            vname0
        };
        let tuse = xar_cpp_fmt_tparams_use(tvars);
        xar_cpp_data_variant_types(tail(variants), tname, tvars, cm, stbl, kw, single_same, cons(concat(vname, tuse), acc))
    }
}

/// Emit forward `struct Variant;` declarations (with `= AlVal` defaults on first decl) for recursive or forward-referenced C++20 ADTs.
pub fn xar_cpp_render_data_fwd_decls(variants: Val, tname: Val, tvars: Val, cm: Val, stbl: Val, kw: Val, single_same: Val, acc: Val) -> Val {
    if variants.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let v = head(variants);
        let vraw = (if pairp(v) { head(v).to_string() } else { v.to_string() });
        let vname0 = xar_cpp_decl_pascal(vraw, cm, stbl, kw);
        let vname = if ((!al_truthy(&(single_same))) && (vname0 == tname)) {
            concat(vname0, "Variant")
        } else {
            vname0
        };
        let tdecl = xar_cpp_fmt_tparams_decl_opts(tvars, true, None);
        xar_cpp_render_data_fwd_decls(tail(variants), tname, tvars, cm, stbl, kw, single_same, cons(concat(tdecl, "struct ", vname, ";\n"), acc))
    }
}

/// Render each `(data ...)` / `(deftype ...)` ADT variant as a C++20 `struct` definition.
pub fn xar_cpp_render_data_variants(variants: Val, env: Val, tname: Val, tvars: Val, tpset: Val, stbl: Val, kw: Val, single_same: Val, with_defs: Val, box_set: Val, acc: Val) -> Val {
    if variants.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let v = head(variants);
        let vraw = (if pairp(v) { head(v).to_string() } else { v.to_string() });
        let vname0 = xar_cpp_decl_pascal(vraw, xar_env_curmod(env), stbl, kw);
        let vname = if ((!al_truthy(&(single_same))) && (vname0 == tname)) {
            concat(vname0, "Variant")
        } else {
            vname0
        };
        let fields = (if pairp(v) { tail(v) } else { None });
        let tdecl = xar_cpp_fmt_tparams_decl_opts(tvars, with_defs, None);
        let (fnames, _pnames, ftypes) = xar_cpp_prep_struct_fields(fields, env, stbl, kw, tpset, box_set, None, None, None, HashMap::new());
        let vdef = if fnames.is_none() {
            concat(tdecl, "struct ", vname, " {};\n\n")
        } else {
            concat(tdecl, "struct ", vname, " {\n", xar_cpp_struct_field_lines(fnames, ftypes, None), "};\n\n")
        };
        xar_cpp_render_data_variants(tail(variants), env, tname, tvars, tpset, stbl, kw, single_same, with_defs, box_set, cons(vdef, acc))
    }
}

/// Render an algebraic `(data ...)` / `(deftype ...)` type as variant structs + `using Name = std::variant<...>;` (or `std::monostate` when empty).
pub fn xar_cpp_render_data_env(form: Val, env: Val, stbl: Val, fwd_types: Val, box_set: Val) -> Val {
    let (_tsym, tname_raw, tparams) = xar_split_type_hdr(head(tail(form)));
    let kw = xar_env_kw(env);
    let cm = xar_env_curmod(env);
    let tlow = string_downcase(tname_raw);
    let tname = xar_cpp_decl_pascal(tname_raw, cm, stbl, kw);
    let vs = tail(tail(form));
    let single_same = if pairp(vs) {
        if tail(vs).is_none() {
            {
                let v0 = head(vs);
                let vraw = (if pairp(v0) { head(v0).to_string() } else { v0.to_string() });
                (xar_cpp_decl_pascal(vraw, cm, stbl, kw) == tname)
            }
        } else {
            None
        }
    } else {
        None
    };
    let decl_names = xar_cpp_data_decl_names(vs, tname, cm, stbl, kw, single_same, None);
    let was_fwd = ((!fwd_types.is_none()) && fwd_types.contains_key(tlow));
    let (tvars, tpset) = xar_cpp_disambig_tparams(tparams, kw, env, stbl, decl_names);
    let stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams);
    let tdecl_def = xar_cpp_fmt_tparams_decl_opts(tvars, true, None);
    let is_rec = if (!al_truthy(&(single_same))) {
        (if (!vs.is_none()) { xar_cpp_data_is_self_rec_p(vs, tlow) } else { None })
    } else {
        None
    };
    let vtypes = xar_cpp_data_variant_types(vs, tname, tvars, cm, stbl, kw, single_same, None);
    let bset = map_put((if box_set.is_none() { HashMap::new() } else { box_set }), tlow, true);
    let alias_def = (if al_truthy(&(single_same)) { "" } else { (if vtypes.is_none() { concat(tdecl_def, "using ", tname, " = std::monostate;\n\n") } else { concat(tdecl_def, "using ", tname, " = std::variant<", string_join(vtypes, ", "), ">;\n\n") }) });
    if al_truthy(&(was_fwd)) {
        xar_cpp_render_data_variants(vs, env, tname, tvars, tpset, stbl_tp, kw, single_same, None, bset, None)
    } else if al_truthy(&(is_rec)) {
        concat(xar_cpp_render_data_fwd_decls(vs, tname, tvars, cm, stbl, kw, single_same, None), alias_def, xar_cpp_render_data_variants(vs, env, tname, tvars, tpset, stbl_tp, kw, single_same, None, bset, None))
    } else {
        concat(xar_cpp_render_data_variants(vs, env, tname, tvars, tpset, stbl_tp, kw, single_same, true, bset, None), alias_def)
    }
}

/// Render a `(type Alias Target)` or generic `(type (Alias tp1 ...) Target)` declaration as a C++20 `using` alias.
pub fn xar_cpp_render_type_alias_env(form: Val, env: Val, stbl: Val) -> Val {
    let (_tsym, tname_raw, tparams) = xar_split_type_hdr(head(tail(form)));
    let kw = xar_env_kw(env);
    let cname = xar_cpp_decl_pascal(tname_raw, xar_env_curmod(env), stbl, kw);
    let (tvars, tpset) = xar_cpp_disambig_tparams(tparams, kw, env, stbl, vec![cname]);
    let tdecl = xar_cpp_fmt_tparams_decl_opts(tvars, true, None);
    let stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams);
    let rhs = xar_cpp_render_type_tp(head(tail(tail(form))), kw, env, stbl_tp, tpset);
    concat(tdecl, "using ", cname, " = ", rhs, ";\n\n")
}

/// Render `(import ...)` forms as clean C++20 `// using ...` / `// namespace ...` comments.
pub fn xar_cpp_render_import(args: Val, kw: Val) -> Val {
    if (args.is_none() || (!symbolp(head(args)))) {
        ""
    } else {
        let mraw = head(args).to_string();
        let ns = xar_cpp_fmt_mod_path(mraw, kw);
        let (has_al, alias, has_on, onlys) = xar_parse_import_opts(tail(args), None, None, None, None);
        if (al_truthy(&(has_on)) && al_truthy(&(xar_proper_list_p(onlys)))) {
            concat("// using ", xar_cpp_sanitize_comment(
                concat(ns, "::{", string_join(xar_export_names(onlys, None), ", "), "}"),
                None
            ), "\n")
        } else if al_truthy(&(has_al)) {
            concat("// namespace ", xar_cpp_sanitize_comment(concat(xar_cpp_sanitize_ident(alias.to_string(), kw), " = ", ns), None), "  (import ", xar_cpp_sanitize_comment(mraw, None), ")\n")
        } else {
            concat("// using namespace ", xar_cpp_sanitize_comment(ns, None), "  (import ", xar_cpp_sanitize_comment(mraw, None), ")\n")
        }
    }
}

/// Compute last-definition indices for value/type deduplication plus the set of raw value names defined in this scope.
pub fn xar_cpp_scope_last_defs(forms: Val, idx: Val, env: Val, stbl: Val, last_val: Val, last_ty: Val, all_tys: Val, raw_vals: Val) -> Val {
    if forms.is_none() {
        (last_val, last_ty, all_tys, raw_vals)
    } else {
        let f = head(forms);
        let rem = tail(forms);
        let kw = xar_env_kw(env);
        let cm = xar_env_curmod(env);
        if (!(pairp(f) && symbolp(head(f)))) {
            xar_cpp_scope_last_defs(rem, al_wrap((idx + 1)), env, stbl, last_val, last_ty, all_tys, raw_vals)
        } else {
            let hn = head(f).to_string();
            let flen = xar_proper_list_len(f);
            if al_truthy(&(xar_cpp_is_fn_or_macro_p(f))) {
                let (fraw, _kt) = xar_cpp_fn_form_info(f);
                let cn = xar_cpp_fn_name_for(fraw, cm, kw);
                xar_cpp_scope_last_defs(rem, al_wrap((idx + 1)), env, stbl, map_put(last_val, cn, idx), last_ty, all_tys, map_put(raw_vals, fraw, true))
            } else if ((hn == "defvar") && (flen >= 2) && symbolp(head(tail(f)))) {
                let raw = head(tail(f)).to_string();
                let vn = xar_cpp_sanitize_ident(raw, kw);
                xar_cpp_scope_last_defs(rem, al_wrap((idx + 1)), env, stbl, map_put(last_val, vn, idx), last_ty, all_tys, map_put(raw_vals, raw, true))
            } else if ((al_truthy(&(xar_str_eq2(hn, "struct", "defstruct"))) ||
                    al_truthy(&(xar_str_eq2(hn, "data", "deftype"))) ||
                    (hn == "type") ||
                    (hn == "newtype")) &&
                (flen >= 2) &&
                (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
                let (_ts, traw, _tps) = xar_split_type_hdr(head(tail(f)));
                let cn = xar_cpp_decl_pascal(traw, cm, stbl, kw);
                let tlow = string_downcase(traw);
                xar_cpp_scope_last_defs(rem, al_wrap((idx + 1)), env, stbl, last_val, map_put(last_ty, cn, idx), (if (hn == "type") { all_tys } else { map_put(all_tys, tlow, true) }), raw_vals)
            } else {
                xar_cpp_scope_last_defs(rem, al_wrap((idx + 1)), env, stbl, last_val, last_ty, all_tys, raw_vals)
            }
        }
    }
}

/// Collect raw names of functions, macros, and `defvar`s directly defined inside a module body.
pub fn xar_cpp_mod_local_vals(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if al_truthy(&(xar_cpp_is_fn_or_macro_p(f))) {
            let (fraw, _kt) = xar_cpp_fn_form_info(f);
            xar_cpp_mod_local_vals(rem, map_put(acc, fraw, true))
        } else if (pairp(f) &&
            symbolp(head(f)) &&
            al_eq(head(f), sym("defvar")) &&
            pairp(tail(f)) &&
            symbolp(head(tail(f)))) {
            xar_cpp_mod_local_vals(rem, map_put(acc, head(tail(f)).to_string(), true))
        } else {
            xar_cpp_mod_local_vals(rem, acc)
        }
    }
}

/// Check whether an expression references any symbol in `outer-vals` that is not shadowed by `local-vals`.
pub fn xar_cpp_expr_refs_outer_p(expr: Val, outer_vals: Val, local_vals: Val) -> Val {
    if symbolp(expr) {
        let s = expr.to_string();
        (outer_vals.contains_key(s) && (!local_vals.contains_key(s)))
    } else if (!pairp(expr)) {
        None
    } else if (symbolp(head(expr)) &&
        (al_eq(head(expr), sym("quote")) || al_eq(head(expr), sym("quasiquote")))) {
        None
    } else {
        al_or(
            xar_cpp_expr_refs_outer_p(head(expr), outer_vals, local_vals),
            || xar_cpp_expr_refs_outer_p(tail(expr), outer_vals, local_vals)
        )
    }
}

/// Check whether an inline `(module ...)` body references any enclosing-scope `def`/`defmacro`/`defvar`.
pub fn xar_cpp_mod_refs_outer_p(mod_body: Val, raw_vals: Val) -> Val {
    if (map_keys(raw_vals).len() == 0) {
        None
    } else {
        let lvals = xar_cpp_mod_local_vals(mod_body, HashMap::new());
        xar_cpp_expr_refs_outer_p(mod_body, raw_vals, lvals)
    }
}

/// Test whether a top-level/module form is a type declaration (`struct`/`defstruct`/`data`/`deftype`/`type`).
pub fn xar_cpp_type_decl_form_p(f: Val) -> Val {
    if pairp(f) {
        if symbolp(head(f)) {
            {
                let hn = head(f).to_string();
                let flen = xar_proper_list_len(f);
                al_or(
                    if al_truthy(&(al_or(xar_str_eq2(hn, "struct", "defstruct"), || xar_str_eq2(hn, "data", "deftype")))) {
                        (
                            (flen >= 2) &&
                            (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))
                        )
                    } else {
                        None
                    },
                    || (
                        ((hn == "type") || (hn == "newtype")) &&
                        (
                            (flen >= 3) &&
                            (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))
                        )
                    )
                )
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Collect type references from an impl's member parameter and return annotations for C++20 forward decls.
pub fn xar_cpp_impl_ty_refs_loop(ds: Val, all_tys: Val, acc: Val) -> Val {
    if ds.is_none() {
        acc
    } else {
        let (params, has_ret, ret) = xar_def_sig_parts(head(ds));
        let a1 = xar_cpp_collect_fields_ty_refs(params, all_tys, acc);
        let a2 = (if al_truthy(&(has_ret)) { xar_cpp_collect_ty_refs(ret, all_tys, a1) } else { a1 });
        xar_cpp_impl_ty_refs_loop(tail(ds), all_tys, a2)
    }
}

/// Identify sibling `struct`/`data` types referenced before their definition (including top-level types
/// used in caller-side impl prototypes hoisted into an earlier module namespace) so they get forward decls.
pub fn xar_cpp_find_fwd_types(forms: Val, idx: Val, last_ty: Val, all_tys: Val, defined: Val, env: Val, stbl: Val, need_fwd: Val) -> Val {
    if forms.is_none() {
        need_fwd
    } else {
        let f = head(forms);
        let rem = tail(forms);
        let kw = xar_env_kw(env);
        let cm = xar_env_curmod(env);
        if (pairp(f) && symbolp(head(f)) && (head(f).to_string() == "import")) {
            xar_cpp_find_fwd_types(rem, al_wrap((idx + 1)), last_ty, all_tys, defined, xar_cpp_env_apply_import(env, f, stbl), stbl, need_fwd)
        } else if al_truthy(&(xar_impl_form_p(f))) {
            let (traw, ty) = xar_impl_hdr(f);
            let tkey = xar_resolve_trait_key_env(traw, env, stbl);
            let tmod = xar_trait_key_mod(tkey, stbl);
            let hoisted = (
                (cm.is_none() && (!tmod.is_none())) ||
                ((cm == tmod) && (!((xar_trait_form_of(tkey, stbl)).is_none())))
            );
            let nf2 = if al_truthy(&(hoisted)) {
                {
                    let refs = xar_cpp_impl_ty_refs_loop(xar_impl_members(f), all_tys, xar_cpp_collect_ty_refs(ty, all_tys, HashMap::new()));
                    xar_cpp_mark_undef_refs(map_keys(refs), HashMap::new(), "", need_fwd)
                }
            } else {
                need_fwd
            };
            xar_cpp_find_fwd_types(rem, al_wrap((idx + 1)), last_ty, all_tys, defined, env, stbl, nf2)
        } else if (!al_truthy(&(xar_cpp_type_decl_form_p(f)))) {
            xar_cpp_find_fwd_types(rem, al_wrap((idx + 1)), last_ty, all_tys, defined, env, stbl, need_fwd)
        } else {
            let hn = head(f).to_string();
            let (_ts, traw, _tps) = xar_split_type_hdr(head(tail(f)));
            let cn = xar_cpp_decl_pascal(traw, cm, stbl, kw);
            let tlow = string_downcase(traw);
            if (!(last_ty.get(cn) == idx)) {
                xar_cpp_find_fwd_types(rem, al_wrap((idx + 1)), last_ty, all_tys, defined, env, stbl, need_fwd)
            } else {
                let refs = (if al_truthy(&(xar_str_eq2(hn, "struct", "defstruct"))) { {
                    let fields = xar_struct_fields_ctx(f, stbl, HashMap::new(), xar_env_to_mod_ctx(env));
                    xar_cpp_collect_fields_ty_refs(fields, all_tys, HashMap::new())
                } } else { (if al_truthy(&(xar_str_eq2(hn, "data", "deftype"))) { xar_cpp_collect_variants_ty_refs(tail(tail(f)), all_tys, HashMap::new()) } else { (if ((hn == "type") || (hn == "newtype")) { xar_cpp_collect_ty_refs(head(tail(tail(f))), all_tys, HashMap::new()) } else { HashMap::new() }) }) });
                let nf2 = xar_cpp_mark_undef_refs(map_keys(refs), defined, tlow, need_fwd);
                xar_cpp_find_fwd_types(rem, al_wrap((idx + 1)), last_ty, all_tys, map_put(defined, tlow, true), env, stbl, nf2)
            }
        }
    }
}

/// Add any referenced type in `ks` that is neither already defined nor equal to `self-low` into `need-fwd`.
pub fn xar_cpp_mark_undef_refs(ks: Val, defined: Val, self_low: Val, need_fwd: Val) -> Val {
    if ks.is_none() {
        need_fwd
    } else {
        let k = head(ks);
        xar_cpp_mark_undef_refs(tail(ks), defined, self_low, if ((k == self_low) || defined.contains_key(k)) {
            need_fwd
        } else {
            map_put(need_fwd, k, true)
        })
    }
}

/// Emit forward declarations (`struct B;` or variant structs + `using B = std::variant<...>;`) for sibling types referenced before definition.
pub fn xar_cpp_emit_fwd_types_loop(forms: Val, idx: Val, last_ty: Val, need_fwd: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if forms.is_none() {
        if acc.is_none() {
            ""
        } else {
            concat(bytes_concat(reverse(acc)), "\n")
        }
    } else {
        let f = head(forms);
        let rem = tail(forms);
        let kw = xar_env_kw(env);
        let cm = xar_env_curmod(env);
        if (!al_truthy(&(xar_cpp_type_decl_form_p(f)))) {
            xar_cpp_emit_fwd_types_loop(rem, al_wrap((idx + 1)), last_ty, need_fwd, env, stbl, acc)
        } else {
            let hn = head(f).to_string();
            let (_ts, traw, tparams) = xar_split_type_hdr(head(tail(f)));
            let cn = xar_cpp_decl_pascal(traw, cm, stbl, kw);
            let tlow = string_downcase(traw);
            if ((!(last_ty.get(cn) == idx)) || (!need_fwd.contains_key(tlow))) {
                xar_cpp_emit_fwd_types_loop(rem, al_wrap((idx + 1)), last_ty, need_fwd, env, stbl, acc)
            } else if al_truthy(&(xar_str_eq2(hn, "struct", "defstruct"))) {
                let (tvars, _tpset) = xar_cpp_disambig_tparams(tparams, kw, env, stbl, vec![cn]);
                let tdecl = xar_cpp_fmt_tparams_decl_opts(tvars, true, None);
                xar_cpp_emit_fwd_types_loop(rem, al_wrap((idx + 1)), last_ty, need_fwd, env, stbl, cons(concat(tdecl, "struct ", cn, ";\n"), acc))
            } else if al_truthy(&(xar_str_eq2(hn, "data", "deftype"))) {
                let vs = tail(tail(f));
                let single_same = if pairp(vs) {
                    if tail(vs).is_none() {
                        {
                            let v0 = head(vs);
                            let vraw = (if pairp(v0) { head(v0).to_string() } else { v0.to_string() });
                            (xar_cpp_decl_pascal(vraw, cm, stbl, kw) == cn)
                        }
                    } else {
                        None
                    }
                } else {
                    None
                };
                let decl_names = xar_cpp_data_decl_names(vs, cn, cm, stbl, kw, single_same, None);
                let (tvars, _tpset) = xar_cpp_disambig_tparams(tparams, kw, env, stbl, decl_names);
                let tdecl = xar_cpp_fmt_tparams_decl_opts(tvars, true, None);
                let vtypes = xar_cpp_data_variant_types(vs, cn, tvars, cm, stbl, kw, single_same, None);
                let vfwds = xar_cpp_render_data_fwd_decls(vs, cn, tvars, cm, stbl, kw, single_same, None);
                let alias = (if al_truthy(&(single_same)) { "" } else { (if vtypes.is_none() { concat(tdecl, "using ", cn, " = std::monostate;\n") } else { concat(tdecl, "using ", cn, " = std::variant<", string_join(vtypes, ", "), ">;\n") }) });
                xar_cpp_emit_fwd_types_loop(rem, al_wrap((idx + 1)), last_ty, need_fwd, env, stbl, cons(concat(vfwds, alias), acc))
            } else {
                xar_cpp_emit_fwd_types_loop(rem, al_wrap((idx + 1)), last_ty, need_fwd, env, stbl, acc)
            }
        }
    }
}

/// Partition `forms` into Pass 1 (exports, imports, types, and modules in source order) and Pass 2 (`def`/`defmacro`/`defvar`/split module values/exprs).
pub fn xar_cpp_partition_scope(forms: Val, idx: Val, raw_vals: Val, p1: Val, p2: Val, split_mods: Val) -> Val {
    if forms.is_none() {
        (reverse(p1), reverse(p2), split_mods)
    } else {
        let f = head(forms);
        let rem = tail(forms);
        let is_pair = (pairp(f) && symbolp(head(f)));
        let hn = (if al_truthy(&(is_pair)) { head(f).to_string() } else { "" });
        let flen = (if al_truthy(&(is_pair)) { xar_proper_list_len(f) } else { 0 });
        let is_mod = if al_truthy(&(is_pair)) {
            ((hn == "module") && ((flen >= 2) && symbolp(head(tail(f)))))
        } else {
            None
        };
        if al_truthy(&(is_mod)) {
            if al_truthy(&(xar_cpp_mod_refs_outer_p(tail(tail(f)), raw_vals))) {
                xar_cpp_partition_scope(rem, al_wrap((idx + 1)), raw_vals, cons(cons(idx, f), p1), cons(cons(idx, f), p2), map_put(split_mods, idx, true))
            } else {
                xar_cpp_partition_scope(rem, al_wrap((idx + 1)), raw_vals, cons(cons(idx, f), p1), p2, split_mods)
            }
        } else if (al_truthy(&(xar_cpp_type_decl_form_p(f))) ||
            al_truthy(&(xar_trait_form_p(f))) ||
            (al_truthy(&(is_pair)) &&
                ((hn == "import") || (hn == "export") || (hn == "extern-c") || (hn == "export-c")))) {
            xar_cpp_partition_scope(rem, al_wrap((idx + 1)), raw_vals, cons(cons(idx, f), p1), p2, split_mods)
        } else {
            xar_cpp_partition_scope(rem, al_wrap((idx + 1)), raw_vals, p1, cons(cons(idx, f), p2), split_mods)
        }
    }
}

/// Build the set of `all-tys` minus `defined` (i.e. types in this scope not yet defined at the current Pass-1 point).
pub fn xar_cpp_diff_sets(ks: Val, defined: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        xar_cpp_diff_sets(tail(ks), defined, (if defined.contains_key(k) { acc } else { map_put(acc, k, true) }))
    }
}

/// Render the Pass 1 (type/import/export) half of a split `(module ...)` and return saved state for its Pass 2 half.
pub fn xar_cpp_render_module_p1(form: Val, env: Val, stbl: Val, annotate: Val, docmap: Val, doc_pfx: Val) -> Val {
    let mname = head(tail(form)).to_string();
    let mlow = string_downcase(mname);
    let kw = xar_env_kw(env);
    let ns = xar_cpp_fmt_mod_path(mname, kw);
    let body = tail(tail(form));
    let menv0 = xar_env_with_mod(
        xar_env_with_used(xar_cpp_env_empty(stbl), xar_env_used(env)),
        mlow,
        HashMap::new(),
        HashMap::new()
    );
    let menv = xar_cpp_env_seed_top_defs(body, menv0);
    let (last_val, last_ty, all_tys, raw_vals) = xar_cpp_scope_last_defs(body, 0, menv, stbl, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
    let (mp1, mp2, msplit) = xar_cpp_partition_scope(body, 0, raw_vals, None, None, HashMap::new());
    let need_fwd = xar_cpp_find_fwd_types(body, 0, last_ty, all_tys, HashMap::new(), menv, stbl, HashMap::new());
    let type_fwds = xar_cpp_emit_fwd_types_loop(body, 0, last_ty, need_fwd, menv, stbl, None);
    let (menv1, mp1_str, msplit_st) = xar_cpp_render_pass1(mp1, last_ty, all_tys, need_fwd, HashMap::new(), msplit, HashMap::new(), stbl, annotate, menv, docmap, doc_pfx, None);
    let p1_inner = concat(type_fwds, mp1_str);
    let p1_code = if (p1_inner.len() == 0) {
        ""
    } else {
        concat("namespace ", ns, " {\n\n", p1_inner, "}  // namespace ", ns, "\n\n")
    };
    let state = vec![ns, body, menv1, last_val, mp2, msplit, msplit_st, doc_pfx, (p1_code.len() > 0)];
    (p1_code, state)
}

/// Render Pass 1 forms (exports, imports, types, and modules in source order) before function forward decls.
pub fn xar_cpp_render_pass1(items: Val, last_ty: Val, all_tys: Val, fwd_types: Val, defined: Val, split_mods: Val, split_states: Val, stbl: Val, annotate: Val, env: Val, docmap: Val, doc_pfx: Val, acc: Val) -> Val {
    if items.is_none() {
        (env, bytes_concat(reverse(acc)), split_states)
    } else {
        let item = head(items);
        let idx = head(item);
        let f = tail(item);
        let rem = tail(items);
        let hn = (if (pairp(f) && symbolp(head(f))) { head(f).to_string() } else { "" });
        let kw = xar_env_kw(env);
        let cm = xar_env_curmod(env);
        if (hn == "import") {
            let env2 = xar_cpp_env_apply_import(env, f, stbl);
            let code = xar_cpp_render_import(tail(f), kw);
            let next_is_imp = (
                pairp(rem) &&
                (
                    pairp(tail(head(rem))) &&
                    (symbolp(head(tail(head(rem)))) && (head(tail(head(rem))).to_string() == "import"))
                )
            );
            let code2 = (if ((!al_truthy(&(next_is_imp))) && (code.len() > 0)) { concat(code, "\n") } else { code });
            let ann = (if al_truthy(&(annotate)) { xar_cpp_annotate_line(f) } else { "" });
            xar_cpp_render_pass1(rem, last_ty, all_tys, fwd_types, defined, split_mods, split_states, stbl, annotate, env2, docmap, doc_pfx, cons(code2, cons(ann, acc)))
        } else if (hn == "export") {
            let code = concat("// export: ", xar_cpp_sanitize_comment(string_join(xar_export_names(tail(f), None), ", "), None), "\n\n");
            let ann = (if al_truthy(&(annotate)) { xar_cpp_annotate_line(f) } else { "" });
            xar_cpp_render_pass1(rem, last_ty, all_tys, fwd_types, defined, split_mods, split_states, stbl, annotate, env, docmap, doc_pfx, cons(code, cons(ann, acc)))
        } else if (hn == "extern-c") {
            let code = xar_render_extern_c(f, env, "cpp");
            let ann = (if al_truthy(&(annotate)) { xar_cpp_annotate_line(f) } else { "" });
            xar_cpp_render_pass1(rem, last_ty, all_tys, fwd_types, defined, split_mods, split_states, stbl, annotate, env, docmap, doc_pfx, cons(code, cons(ann, acc)))
        } else if (hn == "export-c") {
            let code = xar_render_export_c(f, env, "cpp");
            let ann = (if al_truthy(&(annotate)) { xar_cpp_annotate_line(f) } else { "" });
            xar_cpp_render_pass1(rem, last_ty, all_tys, fwd_types, defined, split_mods, split_states, stbl, annotate, env, docmap, doc_pfx, cons(code, cons(ann, acc)))
        } else if al_truthy(&(xar_trait_form_p(f))) {
            let code = xar_cpp_render_trait_env(f, env, stbl);
            let ann = (if al_truthy(&(annotate)) { xar_cpp_annotate_line(f) } else { "" });
            let doc = xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx);
            xar_cpp_render_pass1(rem, last_ty, all_tys, fwd_types, defined, split_mods, split_states, stbl, annotate, env, docmap, doc_pfx, cons(code, cons(doc, cons(ann, acc))))
        } else if (hn == "module") {
            let cpfx = (if (doc_pfx == "t:") { concat("m:", idx.to_string(), ":") } else { "" });
            if split_mods.contains_key(idx) {
                let (p1_code, mstate) = xar_cpp_render_module_p1(f, env, stbl, annotate, docmap, cpfx);
                let ann = (if (al_truthy(&(annotate)) && (p1_code.len() > 0)) { xar_cpp_annotate_line(f) } else { "" });
                let doc = (if (p1_code.len() > 0) { xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx) } else { "" });
                let acc2 = (if (p1_code.len() > 0) { cons(p1_code, cons(doc, cons(ann, acc))) } else { acc });
                xar_cpp_render_pass1(rem, last_ty, all_tys, fwd_types, defined, split_mods, map_put(split_states, idx, mstate), stbl, annotate, env, docmap, doc_pfx, acc2)
            } else {
                let code = xar_cpp_render_module_env(f, env, stbl, annotate, docmap, cpfx);
                let ann = (if al_truthy(&(annotate)) { xar_cpp_annotate_line(f) } else { "" });
                let doc = xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx);
                xar_cpp_render_pass1(rem, last_ty, all_tys, fwd_types, defined, split_mods, split_states, stbl, annotate, env, docmap, doc_pfx, cons(code, cons(doc, cons(ann, acc))))
            }
        } else {
            let (_ts, traw, _tps) = xar_split_type_hdr(head(tail(f)));
            let cn = xar_cpp_decl_pascal(traw, cm, stbl, kw);
            let tlow = string_downcase(traw);
            if (!(last_ty.get(cn) == idx)) {
                xar_cpp_render_pass1(rem, last_ty, all_tys, fwd_types, defined, split_mods, split_states, stbl, annotate, env, docmap, doc_pfx, acc)
            } else {
                let undef_set = xar_cpp_diff_sets(map_keys(all_tys), defined, HashMap::new());
                let code = (if al_truthy(&(xar_str_eq2(hn, "struct", "defstruct"))) { xar_cpp_render_defstruct_env(f, env, stbl, fwd_types, undef_set) } else { (if al_truthy(&(xar_str_eq2(hn, "data", "deftype"))) { xar_cpp_render_data_env(f, env, stbl, fwd_types, undef_set) } else { (if (hn == "newtype") { xar_t21a_render_cpp_decl(f, env, stbl) } else { xar_cpp_render_type_alias_env(f, env, stbl) }) }) });
                let ann = (if al_truthy(&(annotate)) { xar_cpp_annotate_line(f) } else { "" });
                let doc = xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx);
                xar_cpp_render_pass1(rem, last_ty, all_tys, fwd_types, map_put(defined, tlow, true), split_mods, split_states, stbl, annotate, env, docmap, doc_pfx, cons(code, cons(doc, cons(ann, acc))))
            }
        }
    }
}

/// Add both bare symbol and trailing `/member` suffix into `acc` so cross-module references match split-module forward decls.
pub fn xar_cpp_add_member_refs(ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let s = head(ks);
        let sl = xar_last_slash_loop(s, 0, s.len(), -1);
        let a1 = map_put(acc, s, true);
        let a2 = if ((sl > 0) && (al_wrap((sl + 1)) < s.len())) {
            map_put(a1, (&s[al_wrap((sl + 1))..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), true)
        } else {
            a1
        };
        xar_cpp_add_member_refs(tail(ks), a2)
    }
}

/// Collect prototypes for functions inside a split module referenced by any earlier form in the enclosing scope.
pub fn xar_cpp_collect_mod_needed_protos(body: Val, idx: Val, last_val: Val, want_refs: Val, menv: Val, stbl: Val, acc: Val) -> Val {
    if body.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let f = head(body);
        let kw = xar_env_kw(menv);
        let cm = xar_env_curmod(menv);
        let (fraw, ktag) = xar_cpp_fn_form_info(f);
        let is_surv = ((!fraw.is_none()) && (last_val.get(xar_cpp_fn_name_for(fraw, cm, kw)) == idx));
        let proto = if (al_truthy(&(is_surv)) && want_refs.contains_key(fraw)) {
            xar_cpp_render_defun_proto(f, ktag, menv, stbl)
        } else {
            ""
        };
        let acc2 = (if (proto.len() > 0) { cons(proto, acc) } else { acc });
        xar_cpp_collect_mod_needed_protos(tail(body), al_wrap((idx + 1)), last_val, want_refs, menv, stbl, acc2)
    }
}

/// Emit `namespace M { protos... }` forward decls for split modules whose functions are referenced by earlier enclosing forms.
pub fn xar_cpp_emit_split_mod_fwds(forms: Val, idx: Val, split_mods: Val, split_states: Val, seen_refs: Val, stbl: Val, acc: Val) -> Val {
    if forms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if split_mods.contains_key(idx) {
            let st = split_states.get(idx);
            let ns = al_at(st, 0);
            let body = al_at(st, 1);
            let menv1 = al_at(st, 2);
            let mlast_val = al_at(st, 3);
            let want = xar_cpp_add_member_refs(map_keys(seen_refs), HashMap::new());
            let protos = xar_cpp_collect_mod_needed_protos(body, 0, mlast_val, want, menv1, stbl, None);
            let blk = if (protos.len() == 0) {
                ""
            } else {
                concat("namespace ", ns, " {\n", protos, "}  // namespace ", ns, "\n\n")
            };
            let seen2 = xar_cpp_collect_form_refs(f, seen_refs);
            xar_cpp_emit_split_mod_fwds(rem, al_wrap((idx + 1)), split_mods, split_states, seen2, stbl, (if (blk.len() > 0) { cons(blk, acc) } else { acc }))
        } else {
            let skip = (
                pairp(f) &&
                (symbolp(head(f)) && (al_eq(head(f), sym("export")) || al_eq(head(f), sym("import"))))
            );
            let seen2 = (if al_truthy(&(skip)) { seen_refs } else { xar_cpp_collect_form_refs(f, seen_refs) });
            xar_cpp_emit_split_mod_fwds(rem, al_wrap((idx + 1)), split_mods, split_states, seen2, stbl, acc)
        }
    }
}

/// Render the Pass 2 (value definitions, internal forward decls, and init blocks) half of a split `(module ...)`.
pub fn xar_cpp_render_module_p2(mstate: Val, stbl: Val, annotate: Val, docmap: Val) -> Val {
    let ns = al_at(mstate, 0);
    let body = al_at(mstate, 1);
    let menv1 = al_at(mstate, 2);
    let mlast_val = al_at(mstate, 3);
    let mp2 = al_at(mstate, 4);
    let msplit = al_at(mstate, 5);
    let msplit_st = al_at(mstate, 6);
    let cpfx = al_at(mstate, 7);
    let (mfn_fwds, mfwd_set) = xar_cpp_collect_fwd_decls_loop(body, 0, mlast_val, None, HashMap::new(), menv1, stbl, None, HashMap::new());
    let msplit_fwds = if (map_keys(msplit).len() == 0) {
        ""
    } else {
        xar_cpp_emit_split_mod_fwds(body, 0, msplit, msplit_st, HashMap::new(), stbl, None)
    };
    let mp2_str = xar_cpp_render_pass2(mp2, mlast_val, msplit_st, map_put(stbl, "__cpp_fwd_fns", mfwd_set), annotate, menv1, docmap, cpfx, None);
    let inner = concat(mfn_fwds, msplit_fwds, mp2_str);
    if (inner.len() == 0) {
        ""
    } else {
        concat("namespace ", ns, " {\n\n", inner, "}  // namespace ", ns, "\n\n")
    }
}

/// Render Pass 2 forms (`def`/`defmacro`/`defvar`/split module values/top-level exprs) skipping shadowed redefinitions.
pub fn xar_cpp_render_pass2(items: Val, last_val: Val, split_states: Val, stbl: Val, annotate: Val, env: Val, docmap: Val, doc_pfx: Val, acc: Val) -> Val {
    if items.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let item = head(items);
        let idx = head(item);
        let f = tail(item);
        let rem = tail(items);
        let kw = xar_env_kw(env);
        let cm = xar_env_curmod(env);
        if al_truthy(&(xar_impl_form_p(f))) {
            let code = xar_cpp_render_impl_env(f, env, stbl);
            let ann = (if al_truthy(&(annotate)) { xar_cpp_annotate_line(f) } else { "" });
            let doc = xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx);
            xar_cpp_render_pass2(rem, last_val, split_states, stbl, annotate, env, docmap, doc_pfx, cons(code, cons(doc, cons(ann, acc))))
        } else if al_truthy(&(xar_cpp_is_fn_or_macro_p(f))) {
            let (fraw, ktag) = xar_cpp_fn_form_info(f);
            let cn = xar_cpp_fn_name_for(fraw, cm, kw);
            if (!(last_val.get(cn) == idx)) {
                xar_cpp_render_pass2(rem, last_val, split_states, stbl, annotate, env, docmap, doc_pfx, acc)
            } else {
                let code = xar_cpp_render_defun_env(f, ktag, env, stbl);
                let ann = (if al_truthy(&(annotate)) { xar_cpp_annotate_line(f) } else { "" });
                let doc = xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx);
                xar_cpp_render_pass2(rem, last_val, split_states, stbl, annotate, env, docmap, doc_pfx, cons(code, cons(doc, cons(ann, acc))))
            }
        } else if (pairp(f) &&
            symbolp(head(f)) &&
            (head(f).to_string() == "defvar") &&
            (xar_proper_list_len(f) >= 2) &&
            symbolp(head(tail(f)))) {
            let vn = xar_cpp_sanitize_ident(head(tail(f)).to_string(), kw);
            if (!(last_val.get(vn) == idx)) {
                xar_cpp_render_pass2(rem, last_val, split_states, stbl, annotate, env, docmap, doc_pfx, acc)
            } else {
                let vval = if (xar_proper_list_len(f) >= 3) {
                    xar_cpp_render_expr(head(tail(tail(f))), env, stbl)
                } else {
                    "nullptr"
                };
                let ann = (if al_truthy(&(annotate)) { xar_cpp_annotate_line(f) } else { "" });
                let doc = xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx);
                xar_cpp_render_pass2(rem, last_val, split_states, stbl, annotate, env, docmap, doc_pfx, cons(concat("inline auto ", vn, " = ", vval, ";\n\n"), cons(doc, cons(ann, acc))))
            }
        } else if (pairp(f) &&
            symbolp(head(f)) &&
            (head(f).to_string() == "module") &&
            (xar_proper_list_len(f) >= 2) &&
            symbolp(head(tail(f)))) {
            let mstate = (if split_states.is_none() { None } else { split_states.get(idx) });
            if (!mstate.is_none()) {
                let code = xar_cpp_render_module_p2(mstate, stbl, annotate, docmap);
                let had_p1 = al_at(mstate, 8);
                let ann = if (al_truthy(&(annotate)) && (!al_truthy(&(had_p1))) && (code.len() > 0)) {
                    xar_cpp_annotate_line(f)
                } else {
                    ""
                };
                let doc = if ((!al_truthy(&(had_p1))) && (code.len() > 0)) {
                    xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx)
                } else {
                    ""
                };
                let acc2 = (if (code.len() > 0) { cons(code, cons(doc, cons(ann, acc))) } else { acc });
                xar_cpp_render_pass2(rem, last_val, split_states, stbl, annotate, env, docmap, doc_pfx, acc2)
            } else {
                let cpfx = (if (doc_pfx == "t:") { concat("m:", idx.to_string(), ":") } else { "" });
                let code = xar_cpp_render_module_env(f, env, stbl, annotate, docmap, cpfx);
                let ann = (if al_truthy(&(annotate)) { xar_cpp_annotate_line(f) } else { "" });
                let doc = xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx);
                xar_cpp_render_pass2(rem, last_val, split_states, stbl, annotate, env, docmap, doc_pfx, cons(code, cons(doc, cons(ann, acc))))
            }
        } else {
            let muts0 = xar_cpp_collect_muts(f, HashMap::new());
            let muts = (if (map_keys(muts0).len() == 0) { None } else { muts0 });
            let stbl_in = map_put(xar_cpp_stbl_in_fn(stbl), "__cpp_muts", muts);
            let code = concat("[[maybe_unused]] static const int xar_init_", idx.to_string(), " = []() -> int {\n", xar_cpp_render_stmts(vec![f], "void", 1, env, stbl_in, None, None), "  return 0;\n}();\n\n");
            let ann = (if al_truthy(&(annotate)) { xar_cpp_annotate_line(f) } else { "" });
            xar_cpp_render_pass2(rem, last_val, split_states, stbl, annotate, env, docmap, doc_pfx, cons(code, cons(ann, acc)))
        }
    }
}

/// Render a full C++20 scope (top-level or namespace): type forward decls -> Pass 1 types/imports/modules -> O(N) struct/fn/macro/split-mod forward decls -> Pass 2 defs/inits.
pub fn xar_cpp_render_scope(forms: Val, env: Val, stbl: Val, annotate: Val, docmap: Val, doc_pfx: Val) -> Val {
    let (last_val, last_ty, all_tys, raw_vals) = xar_cpp_scope_last_defs(forms, 0, env, stbl, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
    let (p1, p2, split_mods) = xar_cpp_partition_scope(forms, 0, raw_vals, None, None, HashMap::new());
    let need_fwd = xar_cpp_find_fwd_types(forms, 0, last_ty, all_tys, HashMap::new(), env, stbl, HashMap::new());
    let type_fwds = xar_cpp_emit_fwd_types_loop(forms, 0, last_ty, need_fwd, env, stbl, None);
    let (env1, p1_str, split_states) = xar_cpp_render_pass1(p1, last_ty, all_tys, need_fwd, HashMap::new(), split_mods, HashMap::new(), stbl, annotate, env, docmap, doc_pfx, None);
    let t15_specs = xar_t15_cpp_collect_impl_decls(forms, env1, stbl, None);
    let (fn_fwds0, fwd_set) = xar_cpp_collect_fwd_decls_loop(forms, 0, last_val, raw_vals, HashMap::new(), env1, stbl, None, HashMap::new());
    let fn_fwds = if (fn_fwds0.len() == 0) {
        ""
    } else {
        concat(xar_cpp_collect_struct_fwds_loop(forms, 0, last_ty, env1, stbl, None), fn_fwds0)
    };
    let split_fwds = if (map_keys(split_mods).len() == 0) {
        ""
    } else {
        xar_cpp_emit_split_mod_fwds(forms, 0, split_mods, split_states, HashMap::new(), stbl, None)
    };
    let p2_str = xar_cpp_render_pass2(p2, last_val, split_states, map_put(stbl, "__cpp_fwd_fns", fwd_set), annotate, env1, docmap, doc_pfx, None);
    concat(type_fwds, p1_str, t15_specs, fn_fwds, split_fwds, p2_str)
}

/// Render a `(module ...)` block as a C++20 `namespace mod::path { ... }  // namespace mod::path` block.
pub fn xar_cpp_render_module_env(form: Val, env: Val, stbl: Val, annotate: Val, docmap: Val, doc_pfx: Val) -> Val {
    let mname = head(tail(form)).to_string();
    let mlow = string_downcase(mname);
    let kw = xar_env_kw(env);
    let ns = xar_cpp_fmt_mod_path(mname, kw);
    let body = tail(tail(form));
    let menv0 = xar_env_with_mod(
        xar_env_with_used(xar_cpp_env_empty(stbl), xar_env_used(env)),
        mlow,
        HashMap::new(),
        HashMap::new()
    );
    let menv = xar_cpp_env_seed_top_defs(body, menv0);
    let bstr = xar_cpp_render_scope(body, menv, stbl, annotate, docmap, doc_pfx);
    concat("namespace ", ns, " {\n\n", bstr, "}  // namespace ", ns, "\n\n")
}

