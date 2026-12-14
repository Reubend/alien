// [Alien pure view (rust) | 231 fns, 0 structs | 0 effectful]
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

/// Test whether a string appears in a list of strings (used for reserved-name and capability-list checks).
pub fn xa_air_l_cmod_in_str_list_p(s: String, xs: XaAirLStrList) -> bool {
    if xs.is_none() {
        None
    } else if (s == head(xs)) {
        true
    } else {
        xa_air_l_cmod_in_str_list_p(s, tail(xs))
    }
}

/// Convert a compiler-module `struct:<name>` type string into its runtime tag symbol name `__struct_<name>`.
pub fn xa_air_l_cmod_tag_sym_name(pt: String) -> String {
    let low = string_downcase(pt);
    if ((low.len() >= 7) &&
        ((&low[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "struct:")) {
        concat("__struct_", (&low[7..low.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        concat("__struct_", low)
    }
}

/// Collapse a function body expression list into a single expression (wrapping multi-form bodies in `progn`).
pub fn xa_air_l_cmod_body_expr(body: Vec<Val>) -> Val {
    if body.is_none() {
        None
    } else if tail(body).is_none() {
        head(body)
    } else {
        cons(sym("progn"), body)
    }
}

/// Tail-recursively parse a non-empty unsigned decimal integer string, returning `nil` on invalid characters.
pub fn xa_air_l_parse_uint_loop(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let c = al_at(s, i);
        if ((c >= 48) && (c <= 57)) {
            xa_air_l_parse_uint_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + al_wrap((c - 48)))))
        } else {
            None
        }
    }
}

/// Parse a non-empty unsigned decimal string into an integer, or `nil` if empty or non-decimal.
pub fn xa_air_l_parse_uint(s: Val) -> Val {
    if (stringp(s) && (s.len() > 0)) {
        xa_air_l_parse_uint_loop(s, 0, s.len(), 0)
    } else {
        None
    }
}

/// Strip one or more leading `"opt:"` prefixes from a normalized optional runtime type string.
pub fn xa_air_l_strip_opt_pfx(s: Val) -> Val {
    if (stringp(s) &&
        (s.len() >= 5) &&
        ((&s[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "opt:")) {
        xa_air_l_strip_opt_pfx((&s[4..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        s
    }
}

/// True when string `s` starts with prefix `p` and carries at least one byte after it.
pub fn xa_air_l_vn_pfx_p(s: Val, p: Val) -> Val {
    (
        (s.len() > p.len()) &&
        ((&s[0..p.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == p)
    )
}

/// Pair a length-indexed descriptor's AIR kind with the fixed length parsed from its `<N>` suffix, or nil
/// when the suffix is not a decimal count.
pub fn xa_air_l_vn_mk(kind: Val, ns: Val) -> Val {
    if al_truthy(&(xa_vecn_sym_suffix_p(ns))) {
        cons(kind, None)
    } else {
        let n = xa_air_l_parse_uint(ns);
        if n.is_none() {
            None
        } else {
            cons(kind, n)
        }
    }
}

/// Split a Wave-T9B length-indexed vector descriptor (`"vecn:4"`, `"f64vn:16"`, `"i64vn:15"`, `"f32vn:8"`,
/// `"i32vn:4"`, `"u8vn:16"`) into `(air-kind . N)`; nil for every other normalized type code. `"vecn:<N>"` is a
/// plain boxed vector (subtag 104) of exactly `N` elements, exactly the shape `"tup:<N>"` already describes.
pub fn xa_air_l_vn_spec(pt: Val) -> Val {
    if (!stringp(pt)) {
        None
    } else if al_truthy(&(xa_air_l_vn_pfx_p(pt, "vecn:"))) {
        xa_air_l_vn_mk("vec", (&pt[5..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if al_truthy(&(xa_air_l_vn_pfx_p(pt, "f64vn:"))) {
        xa_air_l_vn_mk("f64-vec", (&pt[6..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if al_truthy(&(xa_air_l_vn_pfx_p(pt, "i64vn:"))) {
        xa_air_l_vn_mk("i64-vec", (&pt[6..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if al_truthy(&(xa_air_l_vn_pfx_p(pt, "f32vn:"))) {
        xa_air_l_vn_mk("f32-vec", (&pt[6..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if al_truthy(&(xa_air_l_vn_pfx_p(pt, "i32vn:"))) {
        xa_air_l_vn_mk("i32-vec", (&pt[6..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if al_truthy(&(xa_air_l_vn_pfx_p(pt, "u8vn:"))) {
        xa_air_l_vn_mk("u8-vec", (&pt[5..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        None
    }
}

/// True for a typed (non plain-vector) length-indexed guard descriptor `(tvec <air-kind> N)`.
pub fn xa_air_l_gk_tvec_p(gk: Val) -> Val {
    (pairp(gk) && al_eq(head(gk), sym("tvec")))
}

/// Synthesize an inline primitive predicate expression for the inner type of an `"opt:<inner>"` guard.
pub fn xa_air_l_cmod_prim_guard_expr(var_sym: Val, pt: Val) -> Val {
    if (pt == "i64") {
        vec![sym("__xa_fixp"), var_sym]
    } else if ((pt == "int") || (pt == "integer")) {
        vec![
            sym("and"),
            vec![sym("__xa_b_numberp"), var_sym],
            vec![sym("__xa_b_not"), vec![sym("__xa_b_f64p"), var_sym]]
        ]
    } else if ((pt == "num") || (pt == "number")) {
        vec![sym("or"), vec![sym("__xa_b_numberp"), var_sym], vec![sym("__xa_b_f64p"), var_sym]]
    } else if (pt == "f64") {
        vec![sym("__xa_b_f64p"), var_sym]
    } else if (pt == "str") {
        vec![sym("__xa_b_stringp"), var_sym]
    } else if (pt == "sym") {
        vec![sym("__xa_b_symbolp"), var_sym]
    } else if al_truthy(&(xa_sym_lit_p(pt))) {
        xa_sym_guard_ast(var_sym, xa_sym_lit_name(pt))
    } else if (pt == "pair") {
        vec![sym("__xa_b_pairp"), var_sym]
    } else if (pt == "list") {
        vec![sym("or"), vec![sym("__xa_b_null"), var_sym], vec![sym("__xa_b_pairp"), var_sym]]
    } else if (pt == "fn") {
        vec![sym("__xa_b_functionp"), var_sym]
    } else if (pt == "vec") {
        vec![sym("__xa_b_vecp"), var_sym]
    } else if (pt == "map") {
        vec![sym("__xa_b_mapp"), var_sym]
    } else if (pt == "slice") {
        vec![sym("__xa_b_slicep"), var_sym]
    } else if (pt == "strbuf") {
        vec![sym("__xa_b_strbufp"), var_sym]
    } else if (pt == "ext-bytes") {
        vec![sym("__xa_b_ext-bytes-p"), var_sym]
    } else if (pt == "mut-bytes") {
        vec![sym("__xa_b_mut-bytes-p"), var_sym]
    } else if (pt == "pid") {
        vec![sym("__xa_b_pidp"), var_sym]
    } else if (pt == "future") {
        vec![sym("__xa_b_futurep"), var_sym]
    } else if (pt == "i64-vec") {
        vec![sym("__xa_b_i64-vecp"), var_sym]
    } else if (pt == "f64-vec") {
        vec![sym("__xa_b_f64-vecp"), var_sym]
    } else if (pt == "f32-vec") {
        vec![sym("__xa_b_f32-vecp"), var_sym]
    } else if (pt == "i32-vec") {
        vec![sym("__xa_b_i32-vecp"), var_sym]
    } else if (pt == "u8-vec") {
        vec![sym("__xa_b_u8-vecp"), var_sym]
    } else {
        None
    }
}

/// Synthesize a source-level runtime guard expression for non-optional complex types (`pvec`, `tup:<N>`,
/// the Wave-T9B length-indexed vector descriptors, boxed/raw structs, and ADTs). `future` and `strbuf` use
/// scalar `h.check`, preserving the entry binding's ownership facts.
pub fn xa_air_l_cmod_struct_guard_nonopt(var_sym: Val, pt: Val, cmod: Val) -> Val {
    if (!stringp(pt)) {
        None
    } else if al_truthy(&(xa_typ_rec_code_p(pt))) {
        xa_rec_pred_call(var_sym, pt, cmod)
    } else if al_truthy(&(xa_sym_lit_p(pt))) {
        xa_sym_guard_ast(var_sym, xa_sym_lit_name(pt))
    } else if (!xa_air_l_vn_spec(pt).is_none()) {
        let sp = xa_air_l_vn_spec(pt);
        if (head(sp) == "vec") {
            xa_vecn_guard_and_len(
                vec![sym("__xa_plain_vec_p"), var_sym],
                vec![sym("__xa_b_vec-len"), var_sym],
                tail(sp)
            )
        } else {
            xa_vecn_guard_and_len(
                xa_air_l_cmod_prim_guard_expr(var_sym, head(sp)),
                vec![sym("__xa_b_len"), var_sym],
                tail(sp)
            )
        }
    } else if ((pt.len() >= 5) &&
        ((&pt[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "tup:")) {
        let n = xa_air_l_parse_uint((&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        if n.is_none() {
            None
        } else {
            vec![
                sym("and"),
                vec![sym("__xa_plain_vec_p"), var_sym],
                vec![sym("__xa_b_fx="), vec![sym("__xa_b_vec-len"), var_sym], n]
            ]
        }
    } else if (pt == "pvec") {
        vec![
            sym("and"),
            vec![sym("__xa_plain_vec_p"), var_sym],
            vec![sym("__xa_b_fx="), vec![sym("__xa_b_vec-len"), var_sym], 5],
            vec![sym("__xa_b_eq"), vec![sym("__xa_b_vec-ref"), var_sym, 0], vec![sym("quote"), sym("__pvec")]],
            vec![
                sym("let"),
                vec![
                    vec![sym("__air_pcnt"), vec![sym("__xa_b_vec-ref"), var_sym, 1]],
                    vec![sym("__air_pshf"), vec![sym("__xa_b_vec-ref"), var_sym, 2]],
                    vec![sym("__air_proot"), vec![sym("__xa_b_vec-ref"), var_sym, 3]],
                    vec![sym("__air_ptail"), vec![sym("__xa_b_vec-ref"), var_sym, 4]]
                ],
                vec![
                    sym("and"),
                    vec![sym("__xa_fixp"), sym("__air_pcnt")],
                    vec![sym("__xa_b_fx>="), sym("__air_pcnt"), 0],
                    vec![sym("__xa_b_fx<="), sym("__air_pcnt"), 1152921504606846975],
                    vec![sym("__xa_fixp"), sym("__air_pshf")],
                    vec![sym("__xa_b_fx>="), sym("__air_pshf"), 5],
                    vec![sym("__xa_b_fx<="), sym("__air_pshf"), 60],
                    vec![
                        sym("if"),
                        vec![sym("__xa_b_fx="), sym("__air_pshf"), 60],
                        true,
                        vec![
                            sym("__xa_b_fx="),
                            vec![sym("__xa_b_fxand"), vec![sym("__xa_b_fxshr"), 37191016277640224, sym("__air_pshf")], 1],
                            1
                        ]
                    ],
                    vec![sym("__xa_b_vecp"), sym("__air_ptail")],
                    vec![sym("__xa_b_fx="), vec![sym("__xa_b_vec-len"), sym("__air_ptail")], 32],
                    vec![
                        sym("or"),
                        vec![sym("__xa_b_null"), sym("__air_proot")],
                        vec![
                            sym("and"),
                            vec![sym("__xa_b_vecp"), sym("__air_proot")],
                            vec![sym("__xa_b_fx="), vec![sym("__xa_b_vec-len"), sym("__air_proot")], 32]
                        ]
                    ]
                ]
            ]
        ]
    } else {
        let nf = xa_typ_struct_nf(pt, cmod);
        if numberp(nf) {
            let tsym = string_to_symbol(xa_air_l_cmod_tag_sym_name(pt));
            if (al_truthy(&(xa_typ_struct_all_f64_p(pt, cmod))) && (nf >= 1)) {
                vec![sym("__xa_raw_f64_struct_p"), var_sym, nf, vec![sym("quote"), tsym]]
            } else if (al_truthy(&(xa_typ_struct_all_i64_p(pt, cmod))) && (nf >= 1)) {
                vec![sym("__xa_raw_i64_struct_p"), var_sym, nf, vec![sym("quote"), tsym]]
            } else {
                vec![
                    sym("and"),
                    vec![sym("__xa_plain_vec_p"), var_sym],
                    vec![sym("__xa_b_fx="), vec![sym("__xa_b_vec-len"), var_sym], (nf + 1)],
                    vec![sym("__xa_b_eq"), vec![sym("__xa_b_vec-ref"), var_sym, 0], vec![sym("quote"), tsym]]
                ]
            }
        } else if ((!((xa_typ_data_rec(pt, cmod)).is_none())) ||
            ((pt.len() >= 4) &&
                ((&pt[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "adt:"))) {
            let dpt = if ((pt.len() >= 4) &&
                    ((&pt[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "adt:")) {
                concat("data:", (&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
            } else {
                pt
            };
            let drec = xa_typ_data_rec(dpt, cmod);
            if drec.is_none() {
                None
            } else {
                let base = head(drec);
                let nvars = xa_list_len(nth(1, drec));
                vec![
                    sym("and"),
                    vec![sym("__xa_plain_vec_p"), var_sym],
                    vec![sym("__xa_b_fx>="), vec![sym("__xa_b_vec-len"), var_sym], 1],
                    vec![
                        sym("let"),
                        vec![vec![sym("__air_tag"), vec![sym("__xa_b_vec-ref"), var_sym, 0]]],
                        vec![
                            sym("or"),
                            vec![
                                sym("and"),
                                vec![sym("__xa_fixp"), sym("__air_tag")],
                                vec![sym("__xa_b_fx>="), sym("__air_tag"), base],
                                vec![sym("__xa_b_fx<"), sym("__air_tag"), (base + nvars)]
                            ],
                            vec![
                                sym("and"),
                                vec![sym("__xa_b_numberp"), sym("__air_tag")],
                                vec![sym("__xa_b_>="), sym("__air_tag"), base],
                                vec![sym("__xa_b_<"), sym("__air_tag"), (base + nvars)]
                            ]
                        ]
                    ]
                ]
            }
        } else {
            None
        }
    }
}

/// True for a normalized union type `(cons 'or members)`: a value satisfying any member satisfies the union.
pub fn xa_air_l_ty_or_p(pt: Val) -> Val {
    (pairp(pt) && al_eq(head(pt), sym("or")))
}

/// True for a normalized nullable type `(cons 'opt inner)`.
pub fn xa_air_l_ty_opt_p(pt: Val) -> Val {
    (pairp(pt) && al_eq(head(pt), sym("opt")))
}

/// Inner type of a normalized nullable type, accepting both the dotted `(cons 'opt inner)` spelling and the
/// `(list 'opt inner)` one.
pub fn xa_air_l_ty_opt_inner(pt: Val) -> Val {
    let d = tail(pt);
    if (!pairp(d)) {
        d
    } else if (al_eq(head(d), sym("or")) || al_eq(head(d), sym("opt"))) {
        d
    } else if tail(d).is_none() {
        head(d)
    } else {
        d
    }
}

/// Worklist flattening of a normalized union or nullable type into `(nullable . member-types)`: nested
/// `(or ...)` members collapse into one list and every `(opt ...)` or `"opt:<inner>"` member contributes a
/// single `nil` short-circuit, so one guard chain covers the whole type.
pub fn xa_air_l_ty_flatten_loop(stk: Val, nullable: Val, acc: Val) -> Val {
    if stk.is_none() {
        cons(nullable, reverse(acc))
    } else if al_truthy(&(xa_air_l_ty_or_p(head(stk)))) {
        let ms = tail(head(stk));
        if al_truthy(&(xa_air_proper_list_p(ms))) {
            xa_air_l_ty_flatten_loop(xa_append_fast(ms, tail(stk)), nullable, acc)
        } else {
            xa_air_l_ty_flatten_loop(tail(stk), nullable, cons(0, acc))
        }
    } else if al_truthy(&(xa_air_l_ty_opt_p(head(stk)))) {
        xa_air_l_ty_flatten_loop(cons(xa_air_l_ty_opt_inner(head(stk)), tail(stk)), true, acc)
    } else if (stringp(head(stk)) &&
        (head(stk).len() >= 5) &&
        ((&head(stk)[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "opt:")) {
        xa_air_l_ty_flatten_loop(cons(xa_air_l_strip_opt_pfx(head(stk)), tail(stk)), true, acc)
    } else {
        xa_air_l_ty_flatten_loop(tail(stk), nullable, cons(head(stk), acc))
    }
}

/// Flatten a normalized union or nullable type into `(nullable . member-types)`.
pub fn xa_air_l_ty_flatten(pt: Val) -> Val {
    xa_air_l_ty_flatten_loop(vec![pt], None, None)
}

/// Source-level guard expression for one flattened union member: `1` is a fixnum, a primitive type its own
/// predicate (a `!T` unique annotation guards as its base type), and anything else its struct, ADT, `pvec` or
/// tuple shape check (nil when it has no guard).
pub fn xa_air_l_cmod_member_guard_expr(var_sym: Val, m: Val, cmod: Val) -> Val {
    if (m == 1) {
        vec![sym("__xa_fixp"), var_sym]
    } else if (!stringp(m)) {
        None
    } else {
        let b = if ((m.len() > 1) && (al_at(m, 0) == 33)) {
            (&m[1..m.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            m
        };
        al_or(
            xa_air_l_cmod_prim_guard_expr(var_sym, b),
            || xa_air_l_cmod_struct_guard_nonopt(var_sym, b, cmod)
        )
    }
}

/// Guard expressions of all union members in order, or nil as soon as one member has no synthesizable guard:
/// an unguardable member makes the union unconstrained, so no guard may be emitted for it at all.
pub fn xa_air_l_cmod_or_guard_loop(var_sym: Val, ms: Val, cmod: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else {
        let g = xa_air_l_cmod_member_guard_expr(var_sym, head(ms), cmod);
        if g.is_none() {
            None
        } else {
            xa_air_l_cmod_or_guard_loop(var_sym, tail(ms), cmod, cons(g, acc))
        }
    }
}

/// Synthesize a source-level runtime guard expression for a normalized string type code (`opt:<inner>`,
/// `tup:<N>`, `pvec`, struct or ADT).
pub fn xa_air_l_cmod_str_guard_expr(var_sym: Val, pt: Val, cmod: Val) -> Val {
    if ((pt.len() >= 5) &&
        ((&pt[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "opt:")) {
        let inner = xa_air_l_strip_opt_pfx(pt);
        let ig = al_or(
            xa_air_l_cmod_prim_guard_expr(var_sym, inner),
            || xa_air_l_cmod_struct_guard_nonopt(var_sym, inner, cmod)
        );
        if ig.is_none() {
            None
        } else {
            vec![sym("or"), vec![sym("__xa_b_null"), var_sym], ig]
        }
    } else {
        xa_air_l_cmod_struct_guard_nonopt(var_sym, pt, cmod)
    }
}

/// Synthesize a source-level runtime guard expression validating a struct, ADT, `pvec`, `future`,
/// `tup:<N>`, `opt:<inner>`, `(or ...)` union, or `(opt ...)` nullable value.
pub fn xa_air_l_cmod_struct_guard_expr(var_sym: Val, pt: Val, cmod: Val) -> Val {
    if stringp(pt) {
        xa_air_l_cmod_str_guard_expr(var_sym, pt, cmod)
    } else if (al_truthy(&(xa_air_l_ty_or_p(pt))) || al_truthy(&(xa_air_l_ty_opt_p(pt)))) {
        let fl = xa_air_l_ty_flatten(pt);
        let gs = xa_air_l_cmod_or_guard_loop(var_sym, tail(fl), cmod, None);
        if gs.is_none() {
            None
        } else if head(fl).is_none() {
            if tail(gs).is_none() {
                head(gs)
            } else {
                cons(sym("or"), gs)
            }
        } else {
            cons(sym("or"), cons(vec![sym("__xa_b_null"), var_sym], gs))
        }
    } else {
        None
    }
}

/// Wrap a compiler-module function body in a `let` checking its struct/ADT return guard before returning.
pub fn xa_air_l_cmod_wrap_ret_guard(body: Val, rtype: Val, cmod: Val) -> Val {
    let g = xa_air_l_cmod_struct_guard_expr(sym("__air_ret"), rtype, cmod);
    if g.is_none() {
        body
    } else {
        vec![
            vec![
                sym("let"),
                vec![vec![sym("__air_ret"), xa_air_l_cmod_body_expr(body)]],
                vec![sym("if"), g, sym("__air_ret"), vec![sym("__xa_b_error"), "Runtime type error\n"]]
            ]
        ]
    }
}

/// Check whether any parameter in a compiler-module function signature requires a synthesized struct/ADT/union
/// runtime guard.
pub fn xa_air_l_cmod_has_struct_param_p(ptypes: Val, cmod: Val) -> Val {
    if ptypes.is_none() {
        None
    } else {
        let pt = head(ptypes);
        if (!((xa_air_l_cmod_struct_guard_expr(sym("p"), pt, cmod)).is_none())) {
            true
        } else {
            xa_air_l_cmod_has_struct_param_p(tail(ptypes), cmod)
        }
    }
}

/// Zip parameter symbols with their declared types in reverse order for inside-out guard wrapping.
pub fn xa_air_l_cmod_rev_param_types(params: Vec<Val>, ptypes: Vec<Val>, pacc: Vec<Val>, tacc: Vec<Val>) -> (Vec<Val>, Vec<Val>) {
    if params.is_none() {
        cons(pacc, tacc)
    } else {
        let pt = (if pairp(ptypes) { head(ptypes) } else { 0 });
        let npt = (if pairp(ptypes) { tail(ptypes) } else { None });
        xa_air_l_cmod_rev_param_types(tail(params), npt, cons(head(params), pacc), cons(pt, tacc))
    }
}

/// Wrap a function body in nested `if` runtime struct/ADT parameter guards preserving left-to-right check order.
pub fn xa_air_l_cmod_wrap_param_guards_rev(rparams: Vec<Val>, rptypes: Vec<Val>, body: Vec<Val>, cmod: Val) -> Vec<Val> {
    if (rparams.is_none() || rptypes.is_none()) {
        body
    } else {
        let p = head(rparams);
        let pt = head(rptypes);
        let g0 = xa_rec_param_guard_refine(p, pt, xa_air_l_cmod_struct_guard_expr(p, pt, cmod));
        let g = xa_vecn_join_guard(g0, xa_vecn_param_len_guard(p, pt, tail(rparams), tail(rptypes)));
        let nbody = if g.is_none() {
            body
        } else {
            vec![vec![sym("if"), g, xa_air_l_cmod_body_expr(body), vec![sym("__xa_b_error"), "Runtime type error\n"]]]
        };
        xa_air_l_cmod_wrap_param_guards_rev(tail(rparams), tail(rptypes), nbody, cmod)
    }
}

/// The struct/ADT and linear-length guards are emitted as source calls to pure `__xa_b_*` aliases and special forms
/// (and bind `__air_ret`/`__air_tag`). A user parameter with one of these names would capture them, so such params
/// are alpha-renamed first; the self-tail guard bypass (`xa-air-l-s1-pure-p`) also reads this list as the pure set.
pub fn xa_air_l_cmod_guard_reserved_names() -> XaAirLStrList {
    vec![
        "__xa_b_vecp",
        "__xa_b_vec-len",
        "__xa_b_vec-ref",
        "__xa_b_eq",
        "__xa_b_fx=",
        "__xa_b_fx>=",
        "__xa_b_fx<=",
        "__xa_b_fx<",
        "__xa_fixp",
        "__xa_b_numberp",
        "__xa_b_>=",
        "__xa_b_<",
        "__xa_b_<=",
        "__xa_b_fxand",
        "__xa_b_fxshr",
        "__xa_b_null",
        "__xa_b_f64p",
        "__xa_b_stringp",
        "__xa_b_symbolp",
        "__xa_b_pairp",
        "__xa_b_not",
        "__xa_b_=",
        "__xa_b_+",
        "__xa_b_*",
        "__xa_b_fx-",
        "__xa_b_fxmod",
        "__xa_b_fx/",
        "__xa_b_functionp",
        "__xa_b_mapp",
        "__xa_b_slicep",
        "__xa_b_strbufp",
        "__xa_b_ext-bytes-p",
        "__xa_b_mut-bytes-p",
        "__xa_b_pidp",
        "__xa_b_futurep",
        "__xa_b_i64-vecp",
        "__xa_b_f64-vecp",
        "__xa_b_f32-vecp",
        "__xa_b_i32-vecp",
        "__xa_b_u8-vecp",
        "__xa_b_len",
        "__xa_b_map-has",
        "__xa_b_map-get",
        "__xa_b_map-len",
        "__xa_b_fx+",
        "__xa_b_error",
        "and",
        "or",
        "if",
        "let",
        "quote",
        "__air_ret",
        "__air_tag",
        "__air_rv",
        "__air_pcnt",
        "__air_pshf",
        "__air_proot",
        "__air_ptail",
        "__xa_plain_vec_p",
        "__xa_raw_f64_struct_p",
        "__xa_raw_i64_struct_p"
    ]
}

/// Check whether any parameter name collides with the builtins/temporaries referenced by synthesized
/// struct/ADT guards.
pub fn xa_air_l_cmod_any_reserved_param_p(params: Vec<Val>) -> bool {
    if params.is_none() {
        None
    } else if (symbolp(head(params)) &&
        al_truthy(&(xa_air_l_cmod_in_str_list_p(head(params).to_string(), xa_air_l_cmod_guard_reserved_names())))) {
        true
    } else {
        xa_air_l_cmod_any_reserved_param_p(tail(params))
    }
}

/// Generate fresh `__xa_gp<idx>` alpha-renamed parameter symbols so guard expressions cannot be shadowed
/// by user parameters.
pub fn xa_air_l_cmod_guard_fresh_params(params: Vec<Val>, idx: i64, acc: XaAirLSymList) -> XaAirLSymList {
    if params.is_none() {
        reverse(acc)
    } else {
        xa_air_l_cmod_guard_fresh_params(tail(params), (idx + 1), cons(string_to_symbol(concat("__xa_gp", idx.to_string())), acc))
    }
}

/// Recognize a genuine pre-`-O2` generated `__xa_raw_i64_ref` field accessor (whose i64 result can be a bignum,
/// skipping a fixnum-only return guard).
pub fn xa_air_l_cmod_raw_i64_ref_p(fname: String, body: Vec<Val>, cmod: Val) -> bool {
    let tt = xa_cmod_typtbl(cmod);
    let st = (if tt.is_none() { None } else { head(tail(tt)) });
    xa_typ_stypes_has_ri64_ref_p(fname, body, st)
}

/// Recognize a genuine pre-`-O2` generated raw-i64-struct constructor or single-field `vec-set` updater whose `i64`
/// parameters accept bignums within 64-bit range.
pub fn xa_air_l_cmod_raw_i64_ctor_p(fname: String, rtype: Val, body: Val, cmod: Val) -> Val {
    if (xa_typ_struct_all_i64_p(rtype, cmod)).is_none() {
        None
    } else {
        let tt = xa_cmod_typtbl(cmod);
        let st = (if tt.is_none() { None } else { head(tail(tt)) });
        xa_typ_stypes_has_ri64_ctor_p(fname, body, st)
    }
}

/// Map a compiler-module type code (`1` -> `i64`, primitive type string) to a scalar AIR guard name,
/// excluding `any`/`bool`/struct/ADT/`pvec`/`tup:`/`opt:`/length-indexed types (`future` uses scalar `h.check`).
pub fn xa_air_l_cmod_type_sym_name(tc: Val, allowbig: Val) -> Val {
    if (al_truthy(&(allowbig)) && (tc == 1)) {
        None
    } else if (tc.is_none() || (tc == 0) || (tc == "bool") || (tc == "pvec")) {
        None
    } else if (tc == 1) {
        "i64"
    } else if (!xa_air_l_vn_spec(tc).is_none()) {
        None
    } else if al_truthy(&(xa_sym_lit_p(tc))) {
        None
    } else if stringp(tc) {
        if (((tc.len() >= 7) &&
                ((&tc[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "struct:")) ||
            al_truthy(&(xa_typ_rec_code_p(tc))) ||
            ((tc.len() >= 4) &&
                ((&tc[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "adt:")) ||
            ((tc.len() >= 5) &&
                ((&tc[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "tup:")) ||
            ((tc.len() >= 5) &&
                ((&tc[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "opt:"))) {
            None
        } else {
            tc
        }
    } else {
        None
    }
}

/// Map a type string (stripping any leading `!`) to its canonical AIR guard kind.
pub fn xa_air_l_cmod_guard_kind_str(s: Val) -> Val {
    if ((s.len() > 1) && (al_at(s, 0) == 33)) {
        xa_air_l_guard_kind_sym((&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        xa_air_l_guard_kind_sym(s)
    }
}

/// Validate compiler-module function parameters and pair each name with its scalar AIR guard kind.
pub fn xa_air_l_cmod_collect_params(ps: Val, ptypes: Val, allowbig: Val, seen: Val, raws_rev: Val) -> Val {
    if ps.is_none() {
        xa_air_ok(cons(reverse(raws_rev), seen))
    } else {
        let p = head(ps);
        if (!symbolp(p)) {
            xa_air_err("air-lower: malformed parameter")
        } else {
            let nm = xa_air_l_var_sym_str(p);
            if nm.is_none() {
                xa_air_err("air-lower: invalid parameter name")
            } else if al_truthy(&(xa_sb_has_p(nm, seen))) {
                xa_air_err(concat("air-lower: duplicate parameter ", nm))
            } else {
                let pt = (if pairp(ptypes) { head(ptypes) } else { 0 });
                let npt = (if pairp(ptypes) { tail(ptypes) } else { None });
                let ts = xa_air_l_cmod_type_sym_name(pt, allowbig);
                let gk = (if ts.is_none() { None } else { xa_air_l_cmod_guard_kind_str(ts) });
                xa_air_l_cmod_collect_params(tail(ps), npt, allowbig, xa_sb_put(nm, true, seen), cons(cons(nm, gk), raws_rev))
            }
        }
    }
}

/// Convert a compiler-module function's list of declared capability strings into an AIR capability bitmask.
pub fn xa_air_l_cmod_caps_mask(dcaps: Val, mask: Val) -> Val {
    if dcaps.is_none() {
        xa_air_ok(mask)
    } else {
        let raw = head(dcaps);
        let low = string_downcase(raw);
        let bit = xa_air_cap_bit(low);
        if (low == "pure") {
            xa_air_err("air-lower: !pure is removed; functions are pure by default")
        } else if (bit == 0) {
            xa_air_err(concat("air-lower: unknown capability !", raw))
        } else {
            xa_air_l_cmod_caps_mask(tail(dcaps), (mask | bit))
        }
    }
}

/// Build a non-optional structured return-guard descriptor for structs, `pvec`, `future`, `tup:<N>`, the
/// Wave-T9B length-indexed vector descriptors, or ADTs.
pub fn xa_air_l_cmod_struct_ret_guard_nonopt(pt: Val, cmod: Val) -> Val {
    if (!stringp(pt)) {
        None
    } else if al_truthy(&(xa_sym_lit_p(pt))) {
        vec![sym("symlit"), xa_sym_lit_name(pt)]
    } else if al_truthy(&(xa_typ_rec_code_p(pt))) {
        vec![sym("rec"), xa_rec_code_canon(pt), xa_rec_pred_name(pt, cmod)]
    } else if (pt == "pvec") {
        vec![sym("pvec")]
    } else if (pt == "future") {
        "future"
    } else if (!xa_air_l_vn_spec(pt).is_none()) {
        let sp = xa_air_l_vn_spec(pt);
        if (head(sp) == "vec") {
            vec![sym("tup"), tail(sp)]
        } else if tail(sp).is_none() {
            xa_air_l_cmod_guard_kind_str(head(sp))
        } else {
            vec![sym("tvec"), head(sp), tail(sp)]
        }
    } else if ((pt.len() >= 5) &&
        ((&pt[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "tup:")) {
        let n = xa_air_l_parse_uint((&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        if n.is_none() {
            None
        } else {
            vec![sym("tup"), n]
        }
    } else {
        let nf = xa_typ_struct_nf(pt, cmod);
        if numberp(nf) {
            let tsym = xa_air_l_cmod_tag_sym_name(pt);
            if (al_truthy(&(xa_typ_struct_all_f64_p(pt, cmod))) && (nf >= 1)) {
                vec![sym("raw-f64-struct"), nf, tsym]
            } else if (al_truthy(&(xa_typ_struct_all_i64_p(pt, cmod))) && (nf >= 1)) {
                vec![sym("raw-i64-struct"), nf, tsym]
            } else {
                vec![sym("struct"), nf, tsym]
            }
        } else if ((!((xa_typ_data_rec(pt, cmod)).is_none())) ||
            ((pt.len() >= 4) &&
                ((&pt[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "adt:"))) {
            let dpt = if ((pt.len() >= 4) &&
                    ((&pt[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "adt:")) {
                concat("data:", (&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
            } else {
                pt
            };
            let drec = xa_typ_data_rec(dpt, cmod);
            if drec.is_none() {
                None
            } else {
                vec![sym("adt"), head(drec), xa_list_len(nth(1, drec))]
            }
        } else {
            None
        }
    }
}

/// Structured guard descriptor for one flattened union member: a scalar AIR kind name, or the composite
/// descriptor of a struct, ADT, `pvec` or tuple member (nil when the member has no runtime guard).
pub fn xa_air_l_cmod_member_ret_guard(m: Val, cmod: Val) -> Val {
    if (m == 1) {
        "fix"
    } else if (!stringp(m)) {
        None
    } else {
        al_or(xa_air_l_cmod_struct_ret_guard_nonopt(m, cmod), || xa_air_l_cmod_guard_kind_str(m))
    }
}

/// Member descriptors of a union in order, or nil as soon as one member has no guard (which leaves the union
/// unconstrained, so no guard may be emitted for it).
pub fn xa_air_l_cmod_or_ret_guard_loop(ms: Val, cmod: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else {
        let d = xa_air_l_cmod_member_ret_guard(head(ms), cmod);
        if d.is_none() {
            None
        } else {
            xa_air_l_cmod_or_ret_guard_loop(tail(ms), cmod, cons(d, acc))
        }
    }
}

/// Build a structured return-guard descriptor for a struct, `pvec`, `future`, `tup:<N>`, `opt:<inner>`, ADT,
/// `(or ...)` union, or `(opt ...)` nullable return type.
pub fn xa_air_l_cmod_struct_ret_guard(pt: Val, cmod: Val) -> Val {
    if (al_truthy(&(xa_air_l_ty_or_p(pt))) || al_truthy(&(xa_air_l_ty_opt_p(pt)))) {
        let fl = xa_air_l_ty_flatten(pt);
        let ds = xa_air_l_cmod_or_ret_guard_loop(tail(fl), cmod, None);
        if ds.is_none() {
            None
        } else if head(fl).is_none() {
            if tail(ds).is_none() {
                head(ds)
            } else {
                cons(sym("or"), ds)
            }
        } else {
            vec![sym("opt"), (if tail(ds).is_none() { head(ds) } else { cons(sym("or"), ds) })]
        }
    } else if (!stringp(pt)) {
        None
    } else if ((pt.len() >= 5) &&
        ((&pt[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "opt:")) {
        let inner = xa_air_l_strip_opt_pfx(pt);
        let ig = al_or(xa_air_l_cmod_struct_ret_guard_nonopt(inner, cmod), || xa_air_l_guard_kind_sym(inner));
        if ig.is_none() {
            None
        } else {
            vec![sym("opt"), ig]
        }
    } else {
        xa_air_l_cmod_struct_ret_guard_nonopt(pt, cmod)
    }
}

/// Return type a definition's runtime return guard checks. An unannotated definition's type is only inferred, and
/// the checker infers a singleton symbol type (or a closed union of them) for a body returning symbol literals; its
/// guard widens to plain `sym` (`(? sym)` when nullable), the guard such a body got before Wave-T12, so a tail call
/// to a differently typed callee keeps its constant-space `rt_tail_guard` form. A declared return keeps its exact type.
pub fn xa_air_l_cmod_guard_ret_type(fname: Val, rtype: Val, cmod: Val) -> Val {
    if (!((xa_cmod_declared_retcnt(fname, cmod)).is_none())) {
        rtype
    } else if al_truthy(&(xa_sym_lit_p(rtype))) {
        "sym"
    } else if al_truthy(&(xa_typ_rec_code_p(rtype))) {
        "map"
    } else if (stringp(rtype) &&
        (rtype.len() >= 8) &&
        ((&rtype[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "opt:rec:")) {
        "opt:map"
    } else if (al_truthy(&(xa_air_l_ty_or_p(rtype))) ||
        al_truthy(&(xa_air_l_ty_opt_p(rtype))) ||
        (stringp(rtype) &&
            (rtype.len() >= 5) &&
            ((&rtype[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "opt:"))) {
        let fl = xa_air_l_ty_flatten(rtype);
        if (!al_truthy(&(xa_sym_all_lit_p(tail(fl))))) {
            rtype
        } else if al_truthy(&(head(fl))) {
            "opt:sym"
        } else {
            "sym"
        }
    } else {
        rtype
    }
}

/// Convert one compiled-module (`cmod`) function record into an AIR-lowerable def record with struct/ADT
/// guards, tracing, and caps.
pub fn xa_air_l_cmod_build_def(fname: Val, frec: Val, cmod: Val, ftypes: Val, fncaps: Val, tfn: Val) -> Val {
    if (fname == "xa-std-lparen") {
        xa_air_ok(vec!["xa-std-lparen", None, 1, 0, vec![xa_std_lparen()], None, None, None, None, None])
    } else if (fname == "xa-std-rparen") {
        xa_air_ok(vec!["xa-std-rparen", None, 1, 0, vec![xa_std_rparen()], None, None, None, None, None])
    } else {
        let oparams0 = nth(2, frec);
        let body0 = nth(3, frec);
        let obody1 = (if body0.is_none() { vec![None] } else { body0 });
        let fthit = (if ftypes.is_none() { None } else { xa_sb_get(fname, ftypes) });
        let ptypes = (if fthit.is_none() { None } else { head(tail(fthit)) });
        let rtype = (if fthit.is_none() { 0 } else { xa_air_l_cmod_guard_ret_type(fname, tail(tail(fthit)), cmod) });
        let sguard = xa_air_l_cmod_struct_ret_guard(rtype, cmod);
        let symret = if sguard.is_none() {
            xa_air_l_cmod_struct_guard_expr(sym("__air_ret"), rtype, cmod)
        } else {
            None
        };
        let guard_p = (if (!symret.is_none()) { true } else { xa_air_l_cmod_has_struct_param_p(ptypes, cmod) });
        let rename_p = (if al_truthy(&(guard_p)) { xa_air_l_cmod_any_reserved_param_p(oparams0) } else { None });
        let params0 = if al_truthy(&(rename_p)) {
            xa_air_l_cmod_guard_fresh_params(oparams0, 0, None)
        } else {
            oparams0
        };
        let body1 = if al_truthy(&(rename_p)) {
            vec![cons(sym("let"), cons(xa_trace_param_bnds(oparams0, params0, None), obody1))]
        } else {
            obody1
        };
        let traced_p = (if (!tfn.is_none()) { xa_trace_matches_p(tfn, fname) } else { None });
        let tr = if al_truthy(&(traced_p)) {
            xa_maybe_trace_fn(fname, params0, body1, cmod)
        } else {
            cons(params0, body1)
        };
        let use_params = head(tr);
        let body3 = tail(tr);
        let body3r = xa_vecn_wrap_ret_guards(body3, rtype, symret, use_params, ptypes, cmod);
        let body4 = if (!al_truthy(&(guard_p))) {
            body3r
        } else {
            {
                let rp = xa_air_l_cmod_rev_param_types(use_params, ptypes, None, None);
                xa_vlin_wrap_param_guards(head(rp), tail(rp), body3r, cmod, rtype)
            }
        };
        let body = xa_air_l_strip_contracts(body4);
        let allowbig = xa_air_l_cmod_raw_i64_ctor_p(fname, rtype, obody1, cmod);
        let pr = xa_air_l_cmod_collect_params(use_params, ptypes, allowbig, HashMap::new(), None);
        if al_truthy(&(xa_air_err_p(pr))) {
            pr
        } else if (xa_list_len(use_params) > 1030) {
            xa_air_err(concat("air-lower: Too many function parameters (max 1030) in ", fname))
        } else if body.is_none() {
            xa_air_err(concat("air-lower: empty body in ", fname))
        } else {
            let chit = (if fncaps.is_none() { None } else { xa_sb_get(fname, fncaps) });
            let cspec = (if (chit.is_none() || tail(chit).is_none()) { None } else { tail(chit) });
            let dcaps0 = (if cspec.is_none() { None } else { head(cspec) });
            let need_io = if (!tfn.is_none()) {
                (if al_truthy(&(traced_p)) { traced_p } else { (!al_truthy(&(xa_trace_std_helper_p(fname)))) })
            } else {
                None
            };
            let dcaps = if (al_truthy(&(need_io)) && (xa_air_l_cmod_in_str_list_p("io", dcaps0)).is_none()) {
                cons("io", dcaps0)
            } else {
                dcaps0
            };
            let cr = (if dcaps.is_none() { xa_air_ok(0) } else { xa_air_l_cmod_caps_mask(dcaps, 0) });
            if al_truthy(&(xa_air_err_p(cr))) {
                cr
            } else {
                let pinfo = xa_air_l_finalize_params_loop(head(tail(pr)), tail(tail(pr)), 0, None, None, None);
                let rsym_str = (if (!sguard.is_none()) { None } else { (if ((rtype == 1) && al_truthy(&(xa_air_l_cmod_raw_i64_ref_p(fname, obody1, cmod)))) { None } else { (if (((rtype == 0) ||
                        (rtype == "bool") ||
                        al_truthy(&(xa_air_l_ty_or_p(rtype))) ||
                        al_truthy(&(xa_air_l_ty_opt_p(rtype)))) &&
                    (xa_cmod_declared_retcnt(fname, cmod) == 1)) { "any" } else { xa_air_l_cmod_type_sym_name(rtype, None) }) }) });
                let has_ret = ((!sguard.is_none()) || (!rsym_str.is_none()));
                let rgk = (if (!sguard.is_none()) { sguard } else { (if al_truthy(&(has_ret)) { xa_air_l_cmod_guard_kind_str(rsym_str) } else { None }) });
                let rguards = (if rgk.is_none() { None } else { vec![rgk] });
                let fbip_pn = xa_air_l_cmod_fbip_slot(fname, nth(2, pinfo), cmod);
                let kst = xa_append_fast(
                    if al_truthy(&(guard_p)) {
                        xa_air_l_cmod_raw_struct_params(use_params, ptypes, cmod, None)
                    } else {
                        None
                    },
                    xa_air_l_cmod_uniq_params(fname, use_params, cmod)
                );
                let sgi = if (al_truthy(&(guard_p)) && (!al_truthy(&(traced_p)))) {
                    vec![body3r, use_params, ptypes, xa_air_l_cmod_param_descs(use_params, ptypes, cmod, None), rtype]
                } else {
                    None
                };
                xa_air_ok(
                    xa_dws_def_with_info(
                        vec![
                            fname,
                            nth(0, pinfo),
                            1,
                            tail(cr),
                            body,
                            None,
                            nth(1, pinfo),
                            rguards,
                            has_ret,
                            nth(2, pinfo),
                            fbip_pn,
                            kst,
                            sgi
                        ],
                        fname,
                        cmod
                    )
                )
            }
        }
    }
}

/// FBIP def slot `(rlin-names mlin-names [uret-tbl])`: the `-O2` linear-ownership parameter names, plus the module's
/// uniqueness table when any definition declares a `!T` signature, so a `!T`-returning call result updates in place.
pub fn xa_air_l_cmod_fbip_slot(fname: Val, pnames: Val, cmod: Val) -> Val {
    let pn = if al_truthy(&(xa_cmod_o2_p(cmod))) {
        xa_air_l_cmod_fbip_pnames_loop(fname, pnames, cmod, None, None)
    } else {
        None
    };
    let ut = xa_cmod_utbl(cmod);
    let uret = (if ((!ut.is_none()) && al_truthy(&(xa_sb_has_p(" ?has_uniq", ut)))) { ut } else { None });
    if uret.is_none() {
        pn
    } else if pn.is_none() {
        vec![None, None, uret]
    } else {
        vec![nth(0, pn), nth(1, pn), uret]
    }
}

/// Unique (`!T`) parameters `(pname uniq base)` of a definition from the uniqueness table (whose checker guarantees
/// affine use), for in-place updates (`xa-air-l-fbip-upd-lbl`).
pub fn xa_air_l_cmod_uniq_params(fname: Val, params: Val, cmod: Val) -> Val {
    let uhit = xa_uq_utbl_get(fname, xa_cmod_utbl(cmod));
    if (uhit.is_none() || (!pairp(tail(uhit)))) {
        None
    } else {
        xa_air_l_cmod_uniq_params_loop(params, head(tail(uhit)), None)
    }
}

/// Zip parameter names with their unique container kinds.
pub fn xa_air_l_cmod_uniq_params_loop(params: Val, puniqs: Val, acc: Val) -> Val {
    if (params.is_none() || (!pairp(puniqs))) {
        reverse(acc)
    } else {
        let pn = (if symbolp(head(params)) { symbol_to_string(head(params)) } else { head(params) });
        xa_air_l_cmod_uniq_params_loop(tail(params), tail(puniqs), if (stringp(pn) && stringp(head(puniqs))) {
            cons(vec![pn, sym("uniq"), head(puniqs)], acc)
        } else {
            acc
        })
    }
}

/// Struct guard descriptor (`xa-air-l-cmod-struct-ret-guard`) of each parameter's type, nil for the unguarded ones.
pub fn xa_air_l_cmod_param_descs(params: Val, ptypes: Val, cmod: Val, acc: Val) -> Val {
    if params.is_none() {
        reverse(acc)
    } else {
        xa_air_l_cmod_param_descs(tail(params), (if pairp(ptypes) { tail(ptypes) } else { None }), cmod, cons((if pairp(ptypes) { xa_air_l_cmod_struct_ret_guard(head(ptypes), cmod) } else { None }), acc))
    }
}

/// Struct parameters of a definition whose struct guard wraps the whole body: raw f64/i64 ones `(pname sub nf)`, whose
/// fields can be read unchecked inside it (see `xa-air-l-known-raw-struct-nf`), and boxed ones `(pname 'st (nf . tag))`,
/// whose -O2 inlined accessor calls skip the shape test (see `xa-air-l-sacc-proven-p`).
pub fn xa_air_l_cmod_raw_struct_params(params: Val, ptypes: Val, cmod: Val, acc: Val) -> Val {
    if (params.is_none() || (!pairp(ptypes))) {
        reverse(acc)
    } else {
        let d = xa_air_l_cmod_struct_ret_guard(head(ptypes), cmod);
        let pn = (if symbolp(head(params)) { symbol_to_string(head(params)) } else { head(params) });
        xa_air_l_cmod_raw_struct_params(tail(params), tail(ptypes), cmod, (if (!(pairp(d) && stringp(pn))) { acc } else { (if al_eq(head(d), sym("raw-f64-struct")) { cons(vec![pn, 120, nth(1, d)], acc) } else { (if al_eq(head(d), sym("raw-i64-struct")) { cons(vec![pn, 152, nth(1, d)], acc) } else { (if al_eq(head(d), sym("struct")) { cons(vec![pn, sym("st"), cons(nth(1, d), nth(2, d))], acc) } else { acc }) }) }) }))
    }
}

/// Iterate over a compiler module's ordered function names to build normalized AIR def records and
/// signature entries.
pub fn xa_air_l_cmod_scan_defs_loop(names: Val, funs: Val, cmod: Val, ftypes: Val, fncaps: Val, tfn: Val, fn_sigs: Val, defs_rev: Val) -> Val {
    if names.is_none() {
        xa_air_ok(cons(fn_sigs, defs_rev))
    } else {
        let fname = head(names);
        let fhit = xa_sb_get(fname, funs);
        if fhit.is_none() {
            xa_air_l_cmod_scan_defs_loop(tail(names), funs, cmod, ftypes, fncaps, tfn, fn_sigs, defs_rev)
        } else if al_truthy(&(xa_sb_has_p(fname, fn_sigs))) {
            xa_air_err(concat("air-lower: duplicate function ", fname))
        } else {
            let dr = xa_air_l_cmod_build_def(fname, tail(fhit), cmod, ftypes, fncaps, tfn);
            if al_truthy(&(xa_air_err_p(dr))) {
                dr
            } else {
                let d = tail(dr);
                let nsigs = xa_sb_put(fname, vec![xa_list_len(nth(1, d)), nth(2, d), nth(3, d), nth(7, d), None], fn_sigs);
                xa_air_l_cmod_scan_defs_loop(tail(names), funs, cmod, ftypes, fncaps, tfn, nsigs, cons(d, defs_rev))
            }
        }
    }
}

/// Parse keyword-style `cmod` lowering options (`mod-name`, `pure-clo`, `ext-sigs`) from a property list.
pub fn xa_air_l_cmod_parse_plist(xs: Val, mn: Val, pc: Val, es: Val) -> Val {
    if (xs.is_none() || tail(xs).is_none()) {
        vec![mn, pc, es]
    } else {
        let k = string_downcase(head(xs).to_string());
        let v = head(tail(xs));
        if ((k == "mod-name") || (k == ":mod-name")) {
            xa_air_l_cmod_parse_plist(tail(tail(xs)), (if stringp(v) { v } else { mn }), pc, es)
        } else if ((k == "pure-clo") ||
            (k == ":pure-clo") ||
            (k == "pure-clo-verified") ||
            (k == ":pure-clo-verified")) {
            xa_air_l_cmod_parse_plist(tail(tail(xs)), mn, v, es)
        } else if ((k == "ext-sigs") || (k == ":ext-sigs")) {
            xa_air_l_cmod_parse_plist(tail(tail(xs)), mn, pc, v)
        } else {
            xa_air_l_cmod_parse_plist(tail(tail(xs)), mn, pc, es)
        }
    }
}

/// Normalize flexible `cmod` lowering options (nil, bool, map, plist, or positional list) into `(mod-name
/// pure-clo ext-sigs)`.
pub fn xa_air_l_cmod_parse_opts(opts: Val) -> Val {
    if opts.is_none() {
        vec!["module", None, None]
    } else if al_eq(opts, true) {
        vec!["module", true, None]
    } else if mapp(opts) {
        let mn = opts.get("mod-name");
        vec![(if stringp(mn) { mn } else { "module" }), opts.get("pure-clo"), opts.get("ext-sigs")]
    } else if pairp(opts) {
        if symbolp(head(opts)) {
            xa_air_l_cmod_parse_plist(opts, "module", None, None)
        } else {
            let mn = nth(0, opts);
            vec![
                (if stringp(mn) { mn } else { "module" }),
                (if pairp(tail(opts)) { nth(1, opts) } else { None }),
                (if (pairp(tail(opts)) && pairp(tail(tail(opts)))) { nth(2, opts) } else { None })
            ]
        }
    } else {
        vec!["module", (!opts.is_none()), None]
    }
}

/// True for the kinds a `list` guard accepts (`pair`, `nil`, or the `list` union itself).
pub fn xa_air_l_cw_list_k_p(k: Val) -> Val {
    ((k == "pair") || ((k == "nil") || ((k == "list") || ((k == "plist") || (k == "ppair")))))
}

pub fn xa_air_l_cw_plist_k_p(k: Val) -> Val {
    ((k == "nil") || ((k == "plist") || (k == "ppair")))
}

/// True for the kinds a `number` guard accepts (fixnum, bigint, int union, boxed `f64`, or the `number` union itself).
pub fn xa_air_l_cw_num_k_p(k: Val) -> Val {
    ((k == "fix") || ((k == "bigint") || ((k == "int") || ((k == "f64") || (k == "number")))))
}

/// True for a struct/tuple kind: `(S . desc)` for a value passing guard descriptor `desc` (`(raw-f64-struct nf tag)`,
/// `(raw-i64-struct nf tag)`, `(struct nf tag)`, `(adt base nvars)`, `(pvec)`, or `(tup n)`), or `(R lo hi [len])`
/// for a plain vector whose slot 0 is a fixnum ADT tag in `[lo, hi]` with optional exact length `len`.
pub fn xa_air_l_cw_st_p(k: Val) -> Val {
    (pairp(k) && (al_eq(head(k), sym("s")) || al_eq(head(k), sym("r"))))
}

/// True for an optional nullable kind `(O . inner)`.
pub fn xa_air_l_cw_opt_p(k: Val) -> Val {
    (pairp(k) && al_eq(head(k), sym("o")))
}

/// Exact plain boxed vector (subtag 104) length of a struct/tuple kind, or nil when unknown or raw-struct.
pub fn xa_air_l_cw_st_plain_len(k: Val) -> Val {
    if (!al_truthy(&(xa_air_l_cw_st_p(k)))) {
        None
    } else if al_eq(head(k), sym("s")) {
        let t1 = nth(1, k);
        if al_eq(t1, sym("tup")) {
            nth(2, k)
        } else if al_eq(t1, sym("struct")) {
            al_wrap((nth(2, k) + 1))
        } else if al_eq(t1, sym("pvec")) {
            5
        } else {
            None
        }
    } else if (xa_list_len(k) > 3) {
        nth(3, k)
    } else {
        None
    }
}

/// AIR kind every value of struct/tuple kind `k` has: raw structs and length-indexed typed vectors keep their
/// own subtag kind, the others are plain vectors.
pub fn xa_air_l_cw_st_base(k: Val) -> Val {
    if (al_eq(head(k), sym("m")) || al_eq(head(k), sym("l"))) {
        "map"
    } else if (al_eq(head(k), sym("s")) && al_eq(nth(1, k), sym("raw-f64-struct"))) {
        "raw-f64-struct"
    } else if (al_eq(head(k), sym("s")) && al_eq(nth(1, k), sym("raw-i64-struct"))) {
        "raw-i64-struct"
    } else if (al_eq(head(k), sym("s")) && al_eq(nth(1, k), sym("tvec"))) {
        nth(2, k)
    } else {
        "vec"
    }
}

/// Closed-world kind of a non-optional structured guard descriptor (`struct`, `raw-*`, `adt`, `pvec`, `tup`,
/// `tvec`), else `'none`. A `(or ...)` union admits values of several kinds at once, so it is deliberately
/// unknown here: no caller may read one concrete kind out of it, and no guard of it is ever proven redundant.
pub fn xa_air_l_cw_desc_kind_nonopt(d: Val) -> Val {
    if stringp(d) {
        d
    } else if al_truthy(&(xa_air_l_gk_or_p(d))) {
        sym("none")
    } else if al_truthy(&(xa_air_l_gk_rec_p(d))) {
        vec![sym("m"), nth(1, d)]
    } else if (pairp(d) &&
        (al_eq(head(d), sym("raw-f64-struct")) ||
            al_eq(head(d), sym("raw-i64-struct")) ||
            al_eq(head(d), sym("struct")) ||
            al_eq(head(d), sym("adt")) ||
            al_eq(head(d), sym("pvec")) ||
            al_eq(head(d), sym("tup")) ||
            al_eq(head(d), sym("tvec")))) {
        cons(sym("s"), d)
    } else {
        sym("none")
    }
}

/// Closed-world kind of a structured guard descriptor (`struct`, `raw-*`, `adt`, `pvec`, `tup`, `tvec`, `opt`),
/// else `'none`.
pub fn xa_air_l_cw_desc_kind(d: Val) -> Val {
    if (pairp(d) && al_eq(head(d), sym("opt"))) {
        let ik = xa_air_l_cw_desc_kind_nonopt(xa_air_l_gk_opt_inner(d));
        if (al_eq(ik, sym("none")) || (ik == "nil")) {
            sym("none")
        } else {
            cons(sym("o"), ik)
        }
    } else {
        xa_air_l_cw_desc_kind_nonopt(d)
    }
}

/// True when every value of struct/tuple kind `k` passes the guard of struct/tuple kind `g`: equal kinds, an ADT tag
/// range inside `[base, base + nvars)`, or a plain-vec kind with exact length matching `(S tup n)`.
pub fn xa_air_l_cw_st_sat_p(k: Val, g: Val) -> Val {
    if (k == g) {
        true
    } else if (pairp(k) &&
        al_eq(head(k), sym("r")) &&
        al_eq(head(g), sym("s")) &&
        al_eq(nth(1, g), sym("adt"))) {
        ((nth(1, k) >= nth(2, g)) && (nth(2, k) < (nth(2, g) + nth(3, g))))
    } else if (al_eq(head(g), sym("s")) && al_eq(nth(1, g), sym("tup"))) {
        let kl = xa_air_l_cw_st_plain_len(k);
        (numberp(kl) && (kl == nth(2, g)))
    } else {
        None
    }
}

/// Join of two struct/tuple kinds: equal kind, hull of two ADT tag ranges (preserving equal length), ADT guard covering
/// a range, common exact plain-vec length `(S tup n)`, else join of their AIR kinds.
pub fn xa_air_l_cw_st_join(a: Val, b: Val) -> Val {
    if (a == b) {
        a
    } else if (al_eq(head(a), sym("r")) && al_eq(head(b), sym("r"))) {
        let la = xa_air_l_cw_st_plain_len(a);
        let lb = xa_air_l_cw_st_plain_len(b);
        let lo = (if (nth(1, a) < nth(1, b)) { nth(1, a) } else { nth(1, b) });
        let hi = (if (nth(2, a) > nth(2, b)) { nth(2, a) } else { nth(2, b) });
        if (numberp(la) && (la == lb)) {
            vec![sym("r"), lo, hi, la]
        } else {
            vec![sym("r"), lo, hi]
        }
    } else if (al_eq(head(a), sym("r")) &&
        al_eq(head(b), sym("s")) &&
        al_truthy(&(xa_air_l_cw_st_sat_p(a, b)))) {
        b
    } else if (al_eq(head(b), sym("r")) &&
        al_eq(head(a), sym("s")) &&
        al_truthy(&(xa_air_l_cw_st_sat_p(b, a)))) {
        a
    } else {
        let la = xa_air_l_cw_st_plain_len(a);
        let lb = xa_air_l_cw_st_plain_len(b);
        if (numberp(la) && (la == lb)) {
            vec![sym("s"), sym("tup"), la]
        } else {
            xa_air_l_cw_join(xa_air_l_cw_st_base(a), xa_air_l_cw_st_base(b))
        }
    }
}

/// True for the members of the AIR `vec` family a `vec` guard accepts (plain vectors, raw f64/i64 structs and the
/// struct kinds). A length-indexed typed vector (`(S tvec "f64-vec" N)`) is NOT one: `f64-vec` .. `u8-vec` carry
/// their own header subtags and fail a plain `vec` check.
pub fn xa_air_l_cw_vec_k_p(k: Val) -> Val {
    if (k == "vec") {
        true
    } else {
        if (k == "raw-f64-struct") {
            true
        } else {
            if (k == "raw-i64-struct") {
                true
            } else {
                if al_truthy(&(xa_air_l_cw_st_p(k))) {
                    (!(al_eq(head(k), sym("s")) && al_eq(nth(1, k), sym("tvec"))))
                } else {
                    None
                }
            }
        }
    }
}

/// True for a multiple-value kind `(mv k0 k1 ...)`.
pub fn xa_air_l_cw_mv_p(k: Val) -> Val {
    (pairp(k) && al_eq(head(k), sym("mv")))
}

/// Single-value view of a kind: slot 0 of a multiple-value kind (`nil` for zero values), else the kind itself.
pub fn xa_air_l_cw_k1(k: Val) -> Val {
    if (!al_truthy(&(xa_air_l_cw_mv_p(k)))) {
        k
    } else if pairp(tail(k)) {
        nth(1, k)
    } else {
        "nil"
    }
}

/// Non-nil projection of a single-value kind (used for short-circuiting non-final `or` operands).
pub fn xa_air_l_cw_nonnil(k: Val) -> Val {
    let k1 = xa_air_l_cw_k1(k);
    if (k1 == "nil") {
        sym("bot")
    } else if al_truthy(&(xa_air_l_cw_opt_p(k1))) {
        tail(k1)
    } else if (k1 == "list") {
        "pair"
    } else if (k1 == "plist") {
        "ppair"
    } else {
        k1
    }
}

/// Slotwise join of two multiple-value slot lists; a slot only one side has becomes `'none` (it may be padded).
pub fn xa_air_l_cw_join_slots(as_: Val, bs: Val, acc: Val) -> Val {
    if (as_.is_none() && bs.is_none()) {
        cons(sym("mv"), reverse(acc))
    } else if (as_.is_none() || bs.is_none()) {
        xa_air_l_cw_join_slots((if pairp(as_) { tail(as_) } else { None }), (if pairp(bs) { tail(bs) } else { None }), cons(sym("none"), acc))
    } else {
        xa_air_l_cw_join_slots(tail(as_), tail(bs), cons(xa_air_l_cw_join(head(as_), head(bs)), acc))
    }
}

/// Wrap a non-nil joined kind into `(O . j)` unless it is already unknown, multi-value, `nil`, or `list`.
pub fn xa_air_l_cw_wrap_opt(j: Val) -> Val {
    if (al_eq(j, sym("none")) || al_truthy(&(xa_air_l_cw_mv_p(j)))) {
        sym("none")
    } else if al_eq(j, sym("bot")) {
        "nil"
    } else if ((j == "nil") || (j == "list") || (j == "plist") || al_truthy(&(xa_air_l_cw_opt_p(j)))) {
        j
    } else if (j == "ppair") {
        "plist"
    } else if (j == "pair") {
        "list"
    } else {
        cons(sym("o"), j)
    }
}

/// Least upper bound of two non-optional, non-nil, single-value closed-world kinds.
pub fn xa_air_l_cw_join_nonopt(a: Val, b: Val) -> Val {
    if al_eq(a, sym("bot")) {
        b
    } else if al_eq(b, sym("bot")) {
        a
    } else if (al_eq(a, sym("none")) || al_eq(b, sym("none"))) {
        sym("none")
    } else if (a == b) {
        a
    } else if (al_truthy(&(xa_rec_cw_k_p(a))) || al_truthy(&(xa_rec_cw_k_p(b)))) {
        xa_rec_cw_join_any(a, b)
    } else if (al_truthy(&(xa_air_l_cw_st_p(a))) && al_truthy(&(xa_air_l_cw_st_p(b)))) {
        xa_air_l_cw_st_join(a, b)
    } else if al_truthy(&(xa_air_l_cw_st_p(a))) {
        if stringp(b) {
            xa_air_l_cw_join_nonopt(xa_air_l_cw_st_base(a), b)
        } else {
            sym("none")
        }
    } else if al_truthy(&(xa_air_l_cw_st_p(b))) {
        if stringp(a) {
            xa_air_l_cw_join_nonopt(a, xa_air_l_cw_st_base(b))
        } else {
            sym("none")
        }
    } else if ((!stringp(a)) || (!stringp(b))) {
        sym("none")
    } else if (al_truthy(&(xa_air_l_cw_plist_k_p(a))) && al_truthy(&(xa_air_l_cw_plist_k_p(b)))) {
        "plist"
    } else if (al_truthy(&(xa_air_l_cw_list_k_p(a))) && al_truthy(&(xa_air_l_cw_list_k_p(b)))) {
        "list"
    } else if (al_truthy(&(xa_air_l_int_kind_p(a))) && al_truthy(&(xa_air_l_int_kind_p(b)))) {
        "int"
    } else if (al_truthy(&(xa_air_l_cw_num_k_p(a))) && al_truthy(&(xa_air_l_cw_num_k_p(b)))) {
        "number"
    } else if (al_truthy(&(xa_air_l_cw_vec_k_p(a))) && al_truthy(&(xa_air_l_cw_vec_k_p(b)))) {
        "vec"
    } else {
        sym("none")
    }
}

/// Least upper bound of two closed-world kinds: `'bot` is the identity, `'none` absorbs, multiple-value kinds join
/// slotwise (a single value counting as one slot), `nil` joins with concrete kinds to `(O . k)` (or `list` for `pair`),
/// and mixed list, number or vec family kinds widen to their AIR union.
pub fn xa_air_l_cw_join(a: Val, b: Val) -> Val {
    if al_eq(a, sym("bot")) {
        b
    } else if al_eq(b, sym("bot")) {
        a
    } else if (al_eq(a, sym("none")) || al_eq(b, sym("none"))) {
        sym("none")
    } else if (al_truthy(&(xa_air_l_cw_mv_p(a))) || al_truthy(&(xa_air_l_cw_mv_p(b)))) {
        xa_air_l_cw_join_slots((if al_truthy(&(xa_air_l_cw_mv_p(a))) { tail(a) } else { vec![a] }), (if al_truthy(&(xa_air_l_cw_mv_p(b))) { tail(b) } else { vec![b] }), None)
    } else if (a == b) {
        a
    } else if (a == "nil") {
        xa_air_l_cw_wrap_opt(b)
    } else if (b == "nil") {
        xa_air_l_cw_wrap_opt(a)
    } else if (al_truthy(&(xa_air_l_cw_opt_p(a))) && al_truthy(&(xa_air_l_cw_opt_p(b)))) {
        xa_air_l_cw_wrap_opt(xa_air_l_cw_join_nonopt(tail(a), tail(b)))
    } else if al_truthy(&(xa_air_l_cw_opt_p(a))) {
        xa_air_l_cw_wrap_opt(xa_air_l_cw_join_nonopt(tail(a), b))
    } else if al_truthy(&(xa_air_l_cw_opt_p(b))) {
        xa_air_l_cw_wrap_opt(xa_air_l_cw_join_nonopt(a, tail(b)))
    } else {
        xa_air_l_cw_join_nonopt(a, b)
    }
}

/// True when every value of kind `k` passes the runtime check of guard kind `g`: an `h.check` kind, a struct/tuple
/// guard kind, or an optional `(O . inner)` guard kind (`'bot` passes vacuously).
pub fn xa_air_l_cw_sat_p(k: Val, g: Val) -> Val {
    if al_eq(k, sym("bot")) {
        true
    } else if al_truthy(&(xa_air_l_cw_opt_p(g))) {
        if (k == "nil") {
            true
        } else if al_truthy(&(xa_air_l_cw_opt_p(k))) {
            xa_air_l_cw_sat_p(tail(k), tail(g))
        } else {
            xa_air_l_cw_sat_p(k, tail(g))
        }
    } else if al_truthy(&(xa_air_l_cw_opt_p(k))) {
        (if (g == "list") { xa_air_l_cw_sat_p(tail(k), "list") } else { None })
    } else if al_truthy(&(xa_rec_cw_k_p(g))) {
        xa_rec_cw_sat_p(k, g)
    } else if al_truthy(&(xa_rec_cw_k_p(k))) {
        xa_air_l_cw_sat_p("map", g)
    } else if al_truthy(&(xa_air_l_cw_st_p(g))) {
        xa_air_l_cw_st_sat_p(k, g)
    } else if (al_truthy(&(xa_air_l_cw_st_p(k))) && stringp(g)) {
        xa_air_l_cw_sat_p(xa_air_l_cw_st_base(k), g)
    } else if ((!stringp(k)) || (!stringp(g))) {
        None
    } else if (k == g) {
        true
    } else if (g == "plist") {
        xa_air_l_cw_plist_k_p(k)
    } else if (g == "pair") {
        ((k == "pair") || (k == "ppair"))
    } else if (g == "list") {
        xa_air_l_cw_list_k_p(k)
    } else if (g == "int") {
        xa_air_l_int_kind_p(k)
    } else if (g == "number") {
        xa_air_l_cw_num_k_p(k)
    } else if (g == "vec") {
        xa_air_l_cw_vec_k_p(k)
    } else {
        None
    }
}

/// Runtime kind of a quoted or self-evaluating datum (quoted vectors are plain subtag-104 tuples of known length).
/// A quoted vector literal reaches the walk as the reader's `(__xa_vec_lit e ...)` marker list, never as a `vecp`,
/// so it must be classified as a tuple before the `pairp` arm (matching `xa-air-l-emit-quoted`); misreading it as
/// `"pair"` would elide a `pair` guard on a value that is really a boxed vector.
pub fn xa_air_l_cw_datum_kind(d: Val) -> Val {
    if d.is_none() {
        "nil"
    } else if f64p(d) {
        "f64"
    } else if numberp(d) {
        if al_truthy(&(xa_air_l_fixnum_fits(d))) {
            "fix"
        } else {
            "bigint"
        }
    } else if stringp(d) {
        "string"
    } else if symbolp(d) {
        "symbol"
    } else if (al_truthy(&(xa_air_l_vec_lit_head_p(d))) && al_truthy(&(xa_air_proper_list_p(d)))) {
        vec![sym("s"), sym("tup"), xa_list_len(tail(d))]
    } else if pairp(d) {
        "pair"
    } else if vecp(d) {
        vec![sym("s"), sym("tup"), d.len()]
    } else {
        sym("none")
    }
}

/// Kind proven by an AIR result fact (`fix`, `(kind K)` or `(tag 7)`), else `'none`.
pub fn xa_air_l_cw_fact_kind(f: Val) -> Val {
    if (f == "fix") {
        "fix"
    } else if (pairp(f) && (head(f) == "kind") && pairp(tail(f)) && stringp(nth(1, f))) {
        nth(1, f)
    } else if (pairp(f) && (head(f) == "tag") && pairp(tail(f)) && (nth(1, f) == 7)) {
        "nil"
    } else {
        sym("none")
    }
}

/// Result kind of builtin `bn` applied to argument kinds `kinds` (`argc` of them): the AIR-H proven result fact of the
/// op or runtime routine `xa-air-l-plan-builtin-opts` lowers it to, refined for kind-preserving `put` and string `at`
/// (`'bot` for `error`, `'none` when unknown).
pub fn xa_air_l_cw_bi_kind(bn: Val, argc: Val, kinds: Val) -> Val {
    let hop = (if (!xa_air_l_unary_h_op(bn).is_none()) { xa_air_l_unary_h_op(bn) } else { (if (!xa_air_l_binary_h_op(bn).is_none()) { xa_air_l_binary_h_op(bn) } else { (if (!xa_air_l_ternary_h_op(bn).is_none()) { xa_air_l_ternary_h_op(bn) } else { None }) }) });
    if ((bn == "error") || (bn == "__xa_contract_fail")) {
        sym("bot")
    } else if ((bn == "not") ||
        (bn == "null") ||
        (!xa_air_l_pred_kind(bn).is_none()) ||
        (!xa_air_l_cmp_op(bn).is_none())) {
        sym("none")
    } else if (bn == "fx-") {
        "fix"
    } else if (bn == "__xa_future") {
        "future"
    } else if (bn == "vec-set") {
        let k0 = (if pairp(kinds) { head(kinds) } else { sym("none") });
        let pl = xa_air_l_cw_st_plain_len(k0);
        if al_eq(k0, sym("bot")) {
            sym("bot")
        } else if numberp(pl) {
            vec![sym("s"), sym("tup"), pl]
        } else {
            "vec"
        }
    } else if (bn == "cons") {
        let k1 = (if (pairp(kinds) && pairp(tail(kinds))) { nth(1, kinds) } else { sym("none") });
        if al_eq(k1, sym("bot")) {
            sym("bot")
        } else if al_truthy(&(xa_air_l_cw_plist_k_p(k1))) {
            "ppair"
        } else {
            "pair"
        }
    } else if (bn == "cdr") {
        let k0 = (if pairp(kinds) { head(kinds) } else { sym("none") });
        if al_eq(k0, sym("bot")) {
            sym("bot")
        } else if al_truthy(&(xa_air_l_cw_plist_k_p(k0))) {
            "plist"
        } else {
            sym("none")
        }
    } else if (!hop.is_none()) {
        xa_air_l_cw_fact_kind(xa_air_opt_h_def_proven_fact(hop, None))
    } else if (bn == "list") {
        if (argc == 0) {
            "nil"
        } else {
            "ppair"
        }
    } else if (bn == "vec") {
        vec![sym("s"), sym("tup"), argc]
    } else if ((bn == "cat") || (bn == "string-append")) {
        "string"
    } else if (bn == "map") {
        "map"
    } else if (bn == "put") {
        let k0 = (if pairp(kinds) { head(kinds) } else { sym("none") });
        if al_eq(k0, sym("bot")) {
            sym("bot")
        } else if al_truthy(&(xa_rec_cw_k_p(k0))) {
            "map"
        } else if numberp(xa_air_l_cw_st_plain_len(k0)) {
            vec![sym("s"), sym("tup"), xa_air_l_cw_st_plain_len(k0)]
        } else if (al_truthy(&(xa_air_l_cw_st_p(k0))) &&
            al_eq(head(k0), sym("s")) &&
            al_eq(nth(1, k0), sym("tvec"))) {
            k0
        } else if al_truthy(&(xa_air_l_cw_vec_k_p(k0))) {
            "vec"
        } else if ((k0 == "map") ||
            (k0 == "i64-vec") ||
            (k0 == "f64-vec") ||
            (k0 == "f32-vec") ||
            (k0 == "i32-vec") ||
            (k0 == "u8-vec")) {
            k0
        } else {
            sym("none")
        }
    } else if (bn == "at") {
        if (!pairp(kinds)) {
            sym("none")
        } else if al_eq(head(kinds), sym("bot")) {
            sym("bot")
        } else if (head(kinds) == "string") {
            "fix"
        } else {
            sym("none")
        }
    } else {
        let bi = xa_air_l_rt_builtin(bn);
        if bi.is_none() {
            sym("none")
        } else {
            xa_word_u64_cw_rt_kind(nth(2, bi))
        }
    }
}

/// Result kind of a direct call to `nm`: the kind of a single-value scalar return guard (which the callee checks on
/// every value it returns), else the kind inferred for an unguarded body (`ret-kinds`), else unknown.
pub fn xa_air_l_cw_ret_kind(nm: Val, ctx: Val) -> Val {
    xa_air_l_cw_ret_kind_rk(xa_sb_get_val(nm, ctx[1]), xa_sb_get_val(nm, ctx[4]))
}

/// Kind of a call's result when its callee checks return guard descriptor `d`: a singleton symbol guard, or a union
/// of them, proves `symbol`. `xa-air-l-cw-desc-kind` keeps both unknown, so no such guard is ever proven redundant
/// from a plain `symbol` body kind.
pub fn xa_air_l_cw_ret_desc_kind(d: Val) -> Val {
    if al_truthy(&(xa_air_l_gk_symlit_p(d))) {
        "symbol"
    } else if (al_truthy(&(xa_air_l_gk_or_p(d))) && al_truthy(&(xa_air_l_cw_all_symlit_p(tail(d))))) {
        "symbol"
    } else {
        xa_air_l_cw_desc_kind(d)
    }
}

/// True when every member of a non-empty union guard member list is a singleton symbol descriptor.
pub fn xa_air_l_cw_all_symlit_p(ms: Val) -> Val {
    if (!pairp(ms)) {
        None
    } else if (!al_truthy(&(xa_air_l_gk_symlit_p(head(ms))))) {
        None
    } else if tail(ms).is_none() {
        true
    } else {
        xa_air_l_cw_all_symlit_p(tail(ms))
    }
}

/// xa-air-l-cw-ret-kind for a callee whose signature `sig` and `ret-kinds` entry `rk` (nil when absent) the call site
/// already read. Signatures are lists and inferred kinds are never nil, so each read decides membership too.
pub fn xa_air_l_cw_ret_kind_rk(sig: Val, rk: Val) -> Val {
    let rg = if (pairp(sig) && pairp(tail(sig)) && pairp(tail(tail(sig))) && pairp(tail(tail(tail(sig))))) {
        head(tail(tail(tail(sig))))
    } else {
        None
    };
    if pairp(rg) {
        if (!(tail(rg).is_none() && (nth(1, sig) == 1))) {
            sym("none")
        } else if stringp(head(rg)) {
            if ((head(rg) == "list") && (al_eq(rk, sym("bot")) || al_truthy(&(xa_air_l_cw_plist_k_p(rk))))) {
                rk
            } else {
                head(rg)
            }
        } else {
            xa_air_l_cw_ret_desc_kind(head(rg))
        }
    } else if rk.is_none() {
        sym("none")
    } else {
        rk
    }
}

/// Replace slot `i` of the closed-world context `#(cands fn-sigs proofs escaped ret-kinds callers cur-fn log bi-kinds
/// rec-fields hyps hyp-track called)` (`rec-fields` memoizes `xa-rec-cw-fields` per canonical record text, `hyps` and
/// `hyp-track` are the parameter kind hypotheses of xa-cwh-solve, `called` holds the candidates with a recorded direct
/// call), where `log` is nil or, while a fixpoint walk records its escape and call events, `('log . events-newest-first)`,
/// and `bi-kinds` memoizes the builtin result kinds that depend on the builtin's name alone (xa-air-l-cw-bi-memo).
pub fn xa_air_l_cw_ctx_set(ctx: Val, i: Val, v: Val) -> Val {
    vec![
        (if (i == 0) { v } else { ctx[0] }),
        (if (i == 1) { v } else { ctx[1] }),
        (if (i == 2) { v } else { ctx[2] }),
        (if (i == 3) { v } else { ctx[3] }),
        (if (i == 4) { v } else { ctx[4] }),
        (if (i == 5) { v } else { ctx[5] }),
        (if (i == 6) { v } else { ctx[6] }),
        (if (i == 7) { v } else { ctx[7] }),
        (if (i == 8) { v } else { ctx[8] }),
        (if (i == 9) { v } else { ctx[9] }),
        (if (i == 10) { v } else { ctx[10] }),
        (if (i == 11) { v } else { ctx[11] }),
        (if (i == 12) { v } else { ctx[12] })
    ]
}

/// Mark candidate (or hypothesis-eligible helper) `nm` as escaped (used as a value, shadowed, or called with a
/// mismatched arity). While logging inside `xa-air-l-cw-fix`, only records the event since `ctx[3]` is discarded.
pub fn xa_air_l_cw_escape(nm: Val, ctx: Val) -> Val {
    if (al_truthy(&(xa_sb_has_p(nm, ctx[0]))) || al_truthy(&(xa_cwh_elig_p(nm, ctx)))) {
        let lg = ctx[7];
        if (!lg.is_none()) {
            xa_air_l_cw_ctx_set(ctx, 7, cons(sym("log"), cons(cons(sym("esc"), nm), tail(lg))))
        } else if al_truthy(&(xa_sb_has_p(nm, ctx[3]))) {
            ctx
        } else {
            xa_air_l_cw_ctx_set(ctx, 3, xa_sb_put(nm, true, ctx[3]))
        }
    } else {
        ctx
    }
}

/// While inferring return kinds (`cur-fn` set), remember that the current function calls `nm` so a change of `nm`'s
/// inferred kind re-queues it.
pub fn xa_air_l_cw_note_call(nm: Val, ctx: Val) -> Val {
    xa_air_l_cw_note_call_rk(nm, xa_sb_has_p(nm, ctx[4]), ctx)
}

/// xa-air-l-cw-note-call given whether `nm` has an inferred kind (`in-rk`).
pub fn xa_air_l_cw_note_call_rk(nm: Val, in_rk: Val, ctx: Val) -> Val {
    let cur = ctx[6];
    if ((!stringp(cur)) || (!al_truthy(&(in_rk)))) {
        ctx
    } else {
        let cs = xa_sb_get_val(nm, ctx[5]);
        if ((!cs.is_none()) && al_truthy(&(xa_sb_has_p(cur, cs)))) {
            ctx
        } else {
            xa_air_l_cw_ctx_set(ctx, 5, xa_sb_put(nm, xa_sb_put(cur, true, (if cs.is_none() { HashMap::new() } else { cs })), ctx[5]))
        }
    }
}

/// Bind `nm` to kind `k` in a symbol-keyed closed-world scope `(vars . setq-set)` (unknown when the scope reassigns it);
/// binding a candidate's name shadows the function, so the candidate is conservatively escaped. Returns `(env . ctx)`.
pub fn xa_air_l_cw_bind(nm: Val, k: Val, env: Val, ctx: Val) -> Val {
    let sq = tail(env);
    let vm = head(env);
    cons(
        cons(
            if al_truthy(&(xa_bi_alias_p(nm))) {
                vm
            } else {
                map_put(vm, string_to_symbol(nm), if ((!sq.is_none()) && al_truthy(&(xa_sb_has_p(nm, sq)))) {
                    sym("none")
                } else {
                    xa_air_l_cw_k1(k)
                })
            },
            sq
        ),
        xa_air_l_cw_escape(nm, ctx)
    )
}

/// Bind a name list to a kind list in order (parallel `let`), returning `(env . ctx)`.
pub fn xa_air_l_cw_bind_all(names: Val, kinds: Val, env: Val, ctx: Val) -> Val {
    if names.is_none() {
        cons(env, ctx)
    } else {
        let br = xa_air_l_cw_bind(head(names), (if pairp(kinds) { head(kinds) } else { sym("none") }), env, ctx);
        xa_air_l_cw_bind_all(tail(names), (if pairp(kinds) { tail(kinds) } else { None }), head(br), tail(br))
    }
}

/// Bind `lambda` or `mv-let` names (bare symbols or typed `(x T)` forms) as unknown kinds, returning `(env . ctx)`.
pub fn xa_air_l_cw_bind_unknown(ps: Val, env: Val, ctx: Val) -> Val {
    if (!pairp(ps)) {
        cons(env, ctx)
    } else {
        let p = head(ps);
        let nm = (if symbolp(p) { symbol_to_string(p) } else { (if (pairp(p) && symbolp(head(p))) { symbol_to_string(head(p)) } else { None }) });
        if nm.is_none() {
            xa_air_l_cw_bind_unknown(tail(ps), env, ctx)
        } else {
            let br = xa_air_l_cw_bind(nm, sym("none"), env, ctx);
            xa_air_l_cw_bind_unknown(tail(ps), head(br), tail(br))
        }
    }
}

/// Bind `mv-let`/`bind` names to the slots of producer kind `p`: per-slot kinds of a multiple-value kind, a single
/// value's kind for the first name, `'bot` for all when `p` yields nothing, and unknown otherwise. Returns `(env . ctx)`.
pub fn xa_air_l_cw_bind_mv(vars: Val, p: Val, env: Val, ctx: Val) -> Val {
    if (!pairp(vars)) {
        cons(env, ctx)
    } else {
        let v = head(vars);
        let nm = (if symbolp(v) { symbol_to_string(v) } else { None });
        let k = (if al_eq(p, sym("bot")) { sym("bot") } else { (if al_truthy(&(xa_air_l_cw_mv_p(p))) { (if pairp(tail(p)) { nth(1, p) } else { sym("none") }) } else { p }) });
        let np = (if al_eq(p, sym("bot")) { sym("bot") } else { (if al_truthy(&(xa_air_l_cw_mv_p(p))) { (if pairp(tail(p)) { cons(sym("mv"), tail(tail(p))) } else { sym("none") }) } else { sym("none") }) });
        let br = (if nm.is_none() { cons(env, ctx) } else { xa_air_l_cw_bind(nm, k, env, ctx) });
        xa_air_l_cw_bind_mv(tail(vars), np, head(br), tail(br))
    }
}

/// Make the bound names among `names` unknown (variables a `lambda` body reassigns; captures are by value, so every
/// other captured variable keeps its kind).
pub fn xa_air_l_cw_forget(names: Val, vm: Val) -> Val {
    if names.is_none() {
        vm
    } else {
        let sy = string_to_symbol(head(names));
        xa_air_l_cw_forget(tail(names), (if vm.contains_key(sy) { map_put(vm, sy, sym("none")) } else { vm }))
    }
}

/// Kind of a symbol reference resolved like `xa-air-l-eval`; a candidate used as a value escapes. Returns `(k . ctx)`.
/// Scope kinds are never nil, so one lookup both finds a bound name and reads its kind.
pub fn xa_air_l_cw_sym_kind(e: Val, env: Val, ctx: Val) -> Val {
    let vk = head(env).get(e);
    if (!vk.is_none()) {
        cons(vk, ctx)
    } else {
        let nm = symbol_to_string(e);
        let alias = xa_bi_alias_p(nm);
        if al_truthy(&(alias)) {
            cons("closure", ctx)
        } else if al_eq(e, true) {
            cons("symbol", ctx)
        } else if (al_truthy(&(xa_sb_has_p(nm, ctx[0]))) || al_truthy(&(xa_cwh_elig_p(nm, ctx)))) {
            cons("closure", xa_air_l_cw_escape(nm, ctx))
        } else if al_truthy(&(xa_sb_has_p(nm, ctx[1]))) {
            cons("closure", ctx)
        } else if (nm == "nil") {
            cons("nil", ctx)
        } else if (nm == "t") {
            cons("symbol", ctx)
        } else {
            cons(sym("none"), ctx)
        }
    }
}

/// Prepend a lazy `(evs exprs . env)` frame evaluating `exprs` left to right (xa-air-l-cw-run evaluates the first and
/// re-queues the rest), leaving one kind per expression on the kind stack.
pub fn xa_air_l_cw_push_args(exprs: Val, env: Val, ks: Val) -> Val {
    if pairp(exprs) {
        cons(cons(sym("evs"), cons(exprs, env)), ks)
    } else {
        ks
    }
}

/// Prepend frames evaluating a body sequence (each non-final value popped) so only its last kind remains; an empty
/// body yields `nil`.
pub fn xa_air_l_cw_push_seq(body: Val, env: Val, ks: Val) -> Val {
    if body.is_none() {
        cons(vec![sym("push"), "nil"], ks)
    } else {
        xa_air_l_cw_push_seq_rev(reverse(body), env, ks, true)
    }
}

/// Prepend the frames of a reversed body sequence; `last-p` marks the final expression, whose kind is kept.
pub fn xa_air_l_cw_push_seq_rev(rbody: Val, env: Val, ks: Val, last_p: Val) -> Val {
    if rbody.is_none() {
        ks
    } else {
        xa_air_l_cw_push_seq_rev(tail(rbody), env, if al_truthy(&(last_p)) {
            cons(vec![sym("ev"), head(rbody), env], ks)
        } else {
            cons(vec![sym("ev"), head(rbody), env], cons(vec![sym("pop")], ks))
        }, None)
    }
}

/// Pop `n` kinds, returning `(kinds-in-push-order . rest)`.
pub fn xa_air_l_cw_take(vs: Val, n: Val, acc: Val) -> Val {
    if ((n <= 0) || vs.is_none()) {
        cons(acc, vs)
    } else {
        xa_air_l_cw_take(tail(vs), al_wrap((n - 1)), cons(head(vs), acc))
    }
}

/// Drop `n` kinds from the kind stack.
pub fn xa_air_l_cw_drop(vs: Val, n: Val) -> Val {
    if ((n <= 0) || vs.is_none()) {
        vs
    } else {
        xa_air_l_cw_drop(tail(vs), al_wrap((n - 1)))
    }
}

/// Pop `n` kinds and push their join.
pub fn xa_air_l_cw_pop_join(vs: Val, n: Val, acc: Val) -> Val {
    if ((n <= 0) || vs.is_none()) {
        cons(acc, vs)
    } else {
        xa_air_l_cw_pop_join(tail(vs), al_wrap((n - 1)), xa_air_l_cw_join(acc, head(vs)))
    }
}

/// Builtin a call head resolves to (an `__xa_b_` alias, else a name no local or user function shadows), or nil.
pub fn xa_air_l_cw_bi_head(hd: Val, env: Val, ctx: Val) -> Val {
    if (hd.is_none() || (!symbolp(hd))) {
        None
    } else if head(env).contains_key(hd) {
        None
    } else {
        let hn = symbol_to_string(hd);
        if al_truthy(&(xa_bi_alias_p(hn))) {
            xa_bi_name(hn)
        } else if al_truthy(&(xa_sb_has_p(hn, ctx[1]))) {
            None
        } else {
            hn
        }
    }
}

/// Narrow variable `x` to kind `k` in a symbol-keyed branch scope, keeping an already more precise kind and leaving
/// reassigned (`__xa_setq`) or unbound names alone.
pub fn xa_air_l_cw_narrow(x: Val, k: Val, env: Val) -> Val {
    let vm = head(env);
    let cur = vm.get(x);
    let sq = tail(env);
    if (cur.is_none() ||
        ((!sq.is_none()) && al_truthy(&(xa_sb_has_p(symbol_to_string(x), sq)))) ||
        al_truthy(&(xa_air_l_cw_sat_p(cur, k)))) {
        env
    } else {
        cons(map_put(vm, x, k), sq)
    }
}

/// Branch scopes `(then-env . else-env)` of an atomic test: a builtin type predicate applied to a variable, or a bare
/// `list`-kinded variable (non-nil means `pair`); any other test refines nothing.
pub fn xa_air_l_cw_refine_atom(tst: Val, env: Val, ctx: Val) -> Val {
    if (pairp(tst) &&
        (al_eq(head(tst), sym("__xa_raw_f64_struct_p")) ||
            al_eq(head(tst), sym("__xa_raw_i64_struct_p"))) &&
        al_truthy(&(xa_air_proper_list_p(tst))) &&
        (xa_list_len(tst) == 4) &&
        symbolp(nth(1, tst)) &&
        (!((nth(1, tst)).is_none())) &&
        (!(al_eq(nth(1, tst), true))) &&
        numberp(nth(2, tst)) &&
        (!(f64p(nth(2, tst)))) &&
        al_truthy(&(xa_air_l_fixnum_fits(nth(2, tst)))) &&
        (nth(2, tst) >= 1) &&
        symbolp(xa_air_l_unwrap_tag_sym(nth(3, tst))) &&
        (!((xa_air_l_unwrap_tag_sym(nth(3, tst))).is_none()))) {
        cons(
            xa_air_l_cw_narrow(nth(1, tst), vec![
                sym("s"),
                if al_eq(head(tst), sym("__xa_raw_f64_struct_p")) {
                    sym("raw-f64-struct")
                } else {
                    sym("raw-i64-struct")
                },
                nth(2, tst),
                symbol_to_string(xa_air_l_unwrap_tag_sym(nth(3, tst)))
            ], env),
            env
        )
    } else if (pairp(tst) &&
        al_eq(head(tst), sym("__xa_plain_vec_p")) &&
        al_truthy(&(xa_air_proper_list_p(tst))) &&
        (xa_list_len(tst) == 2) &&
        symbolp(nth(1, tst)) &&
        (!((nth(1, tst)).is_none())) &&
        (!(al_eq(nth(1, tst), true)))) {
        cons(xa_air_l_cw_narrow(nth(1, tst), "vec", env), env)
    } else if (symbolp(tst) && (!tst.is_none()) && (!(al_eq(tst, true)))) {
        let vk = head(env).get(tst);
        if (vk == "plist") {
            cons(xa_air_l_cw_narrow(tst, "ppair", env), xa_air_l_cw_narrow(tst, "nil", env))
        } else if (vk == "list") {
            cons(xa_air_l_cw_narrow(tst, "pair", env), xa_air_l_cw_narrow(tst, "nil", env))
        } else if al_truthy(&(xa_air_l_cw_opt_p(vk))) {
            cons(xa_air_l_cw_narrow(tst, tail(vk), env), xa_air_l_cw_narrow(tst, "nil", env))
        } else {
            cons(env, env)
        }
    } else if (pairp(tst) &&
        pairp(tail(tst)) &&
        tail(tail(tst)).is_none() &&
        symbolp(nth(1, tst)) &&
        (!((nth(1, tst)).is_none())) &&
        (!(al_eq(nth(1, tst), true)))) {
        let bn = xa_air_l_cw_bi_head(head(tst), env, ctx);
        let k = (if bn.is_none() { None } else { xa_air_l_pred_kind(bn) });
        if k.is_none() {
            cons(env, env)
        } else {
            cons(xa_air_l_cw_narrow(nth(1, tst), k, env), env)
        }
    } else {
        cons(env, env)
    }
}

/// Then-scope of an `and` of tests: each atomic conjunct narrows the scope seen by the rest.
pub fn xa_air_l_cw_refine_and(conj: Val, env: Val, ctx: Val) -> Val {
    if (!pairp(conj)) {
        env
    } else {
        xa_air_l_cw_refine_and(tail(conj), head(xa_air_l_cw_refine_atom(head(conj), env, ctx)), ctx)
    }
}

/// Branch scopes of a test: an atomic test, its builtin `null`/`not` negation (scopes swapped), or an `and` form.
pub fn xa_air_l_cw_refine(tst: Val, env: Val, ctx: Val) -> Val {
    let bn = if (pairp(tst) && al_truthy(&(xa_air_proper_list_p(tst)))) {
        xa_air_l_cw_bi_head(head(tst), env, ctx)
    } else {
        None
    };
    if (((bn == "null") || (bn == "not")) && pairp(tail(tst)) && tail(tail(tst)).is_none()) {
        let r = xa_air_l_cw_refine_atom(nth(1, tst), env, ctx);
        cons(tail(r), head(r))
    } else if (bn == "and") {
        cons(xa_air_l_cw_refine_and(tail(tst), env, ctx), env)
    } else {
        xa_air_l_cw_refine_atom(tst, env, ctx)
    }
}

/// Pair each `and` operand with its scope (narrowed by the atomic tests before it), in reverse order.
pub fn xa_air_l_cw_and_scopes(args: Val, env: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(args)) {
        acc
    } else {
        xa_air_l_cw_and_scopes(tail(args), head(xa_air_l_cw_refine_atom(head(args), env, ctx)), ctx, cons(cons(head(args), env), acc))
    }
}

/// Prepend frames for reversed `(expr . scope)` pairs, popping every value but the last.
pub fn xa_air_l_cw_push_scoped_rev(rpairs: Val, ks: Val, last_p: Val) -> Val {
    if rpairs.is_none() {
        ks
    } else {
        xa_air_l_cw_push_scoped_rev(tail(rpairs), if al_truthy(&(last_p)) {
            cons(vec![sym("ev"), head(head(rpairs)), tail(head(rpairs))], ks)
        } else {
            cons(vec![sym("ev"), head(head(rpairs)), tail(head(rpairs))], cons(vec![sym("pop")], ks))
        }, None)
    }
}

/// Prepend frames for reversed `or` operands, projecting each non-final result to its non-nil slot-0 kind.
pub fn xa_air_l_cw_push_or_rev(rargs: Val, env: Val, ks: Val, last_p: Val) -> Val {
    if rargs.is_none() {
        ks
    } else {
        xa_air_l_cw_push_or_rev(tail(rargs), env, cons(
            vec![sym("ev"), head(rargs), env],
            (if al_truthy(&(last_p)) { ks } else { cons(vec![sym("one-nonnil")], ks) })
        ), None)
    }
}

/// True when some `cond` clause always matches (an unshadowed `t`/`else`/`otherwise` test, or a literal test with a body).
pub fn xa_air_l_cw_cond_has_def(cls: Val, env: Val, fn_sigs: Val) -> Val {
    if cls.is_none() {
        None
    } else if (pairp(head(cls)) &&
        al_truthy(&({
            let tst = head(head(cls));
            al_or(
                xa_air_l_cw_cond_default_p(tst, head(env), fn_sigs),
                || (pairp(tail(head(cls))) && (numberp(tst) || stringp(tst)))
            )
        }))) {
        true
    } else {
        xa_air_l_cw_cond_has_def(tail(cls), env, fn_sigs)
    }
}

/// Prepend the frames of reversed `cond` clauses: a default yields its body (or `t`), a 1-element clause its test value,
/// any other clause its body (in the test's then-scope) after the popped test. Malformed clauses yield `'none`.
pub fn xa_air_l_cw_push_cond_rev(rcls: Val, env: Val, ctx: Val, ks: Val) -> Val {
    if rcls.is_none() {
        ks
    } else {
        let cl = head(rcls);
        let fn_sigs = ctx[1];
        xa_air_l_cw_push_cond_rev(tail(rcls), env, ctx, if (!(pairp(cl) && al_truthy(&(xa_air_proper_list_p(cl))))) {
            cons(vec![sym("push"), sym("none")], ks)
        } else {
            {
                let tst = head(cl);
                let body = tail(cl);
                let dflt = al_or(
                    xa_air_l_cw_cond_default_p(tst, head(env), fn_sigs),
                    || ((!body.is_none()) && (numberp(tst) || stringp(tst)))
                );
                if (al_truthy(&(dflt)) && body.is_none()) {
                    cons(vec![sym("push"), "symbol"], ks)
                } else if al_truthy(&(dflt)) {
                    xa_air_l_cw_push_seq(body, env, ks)
                } else if body.is_none() {
                    cons(vec![sym("ev"), tst, env], cons(vec![sym("one")], ks))
                } else {
                    cons(
                        vec![sym("ev"), tst, env],
                        cons(vec![sym("pop")], xa_air_l_cw_push_seq(body, head(xa_air_l_cw_refine(tst, env, ctx)), ks))
                    )
                }
            }
        })
    }
}

/// Prepend the frames of reversed `case` clauses (keys are literal data; empty bodies yield `nil`).
pub fn xa_air_l_cw_push_case_rev(rcls: Val, env: Val, ks: Val) -> Val {
    if rcls.is_none() {
        ks
    } else {
        let cl = head(rcls);
        xa_air_l_cw_push_case_rev(tail(rcls), env, if (!(pairp(cl) && al_truthy(&(xa_air_proper_list_p(cl))))) {
            cons(vec![sym("push"), sym("none")], ks)
        } else {
            xa_air_l_cw_push_seq(tail(cl), env, ks)
        })
    }
}

/// True when some `case` clause is a `t`/`else` default.
pub fn xa_air_l_cw_case_has_def(cls: Val) -> Val {
    if cls.is_none() {
        None
    } else if (pairp(head(cls)) && al_truthy(&(xa_air_l_is_case_default_p(head(head(cls)))))) {
        true
    } else {
        xa_air_l_cw_case_has_def(tail(cls))
    }
}

/// Evaluate the next `let*` binding's right-hand side (bound by a `lets` frame), or queue the body once all are bound.
pub fn xa_air_l_cw_lets_step(bs: Val, body: Val, env: Val, ks: Val, vs: Val, ctx: Val) -> Val {
    if bs.is_none() {
        xa_air_l_cw_run(xa_air_l_cw_push_seq(body, env, ks), vs, ctx)
    } else {
        let b0 = (if pairp(bs) { xa_air_l_let_bind_name(head(bs)) } else { None });
        if b0.is_none() {
            xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
        } else {
            xa_air_l_cw_ev(nth(1, b0), env, cons(vec![sym("lets"), head(b0), tail(bs), body, env], ks), vs, ctx)
        }
    }
}

/// Queue the next `->>` step as a call whose last argument is the threaded value already on the kind stack, resolving
/// the step head like `xa-air-l-eval-thread-step`.
pub fn xa_air_l_cw_thread(steps: Val, env: Val, ks: Val, vs: Val, ctx: Val) -> Val {
    if steps.is_none() {
        xa_air_l_cw_run(ks, vs, ctx)
    } else {
        let step = head(steps);
        if (pairp(step) && (!al_truthy(&(xa_air_proper_list_p(step))))) {
            xa_air_l_cw_run(ks, cons(sym("none"), xa_air_l_cw_drop(vs, 1)), ctx)
        } else {
            let hd = (if pairp(step) { head(step) } else { step });
            let eargs = (if pairp(step) { tail(step) } else { None });
            let argc = al_wrap((xa_list_len(eargs) + 1));
            let k1 = cons(vec![sym("thread"), tail(steps), env], ks);
            if (hd.is_none() || (!symbolp(hd))) {
                xa_air_l_cw_run(xa_air_l_cw_push_args(cons(hd, eargs), env, cons(vec![sym("popn"), al_wrap((argc + 1)), sym("none")], k1)), vs, ctx)
            } else {
                let hn = symbol_to_string(hd);
                if head(env).contains_key(hd) {
                    xa_air_l_cw_run(xa_air_l_cw_push_args(eargs, env, cons(vec![sym("popn"), argc, sym("none")], k1)), vs, ctx)
                } else if al_truthy(&(xa_bi_alias_p(hn))) {
                    xa_air_l_cw_run(xa_air_l_cw_push_args(eargs, env, cons(vec![sym("bit"), xa_bi_name(hn), argc], k1)), vs, ctx)
                } else if al_truthy(&(xa_sb_has_p(hn, ctx[1]))) {
                    if (argc == nth(0, xa_sb_get_val(hn, ctx[1]))) {
                        xa_air_l_cw_run(xa_air_l_cw_push_args(eargs, env, cons(vec![sym("callt"), hn, argc], k1)), vs, ctx)
                    } else {
                        xa_air_l_cw_run(xa_air_l_cw_push_args(eargs, env, cons(vec![sym("popn"), argc, sym("none")], k1)), vs, xa_air_l_cw_escape(hn, ctx))
                    }
                } else {
                    xa_air_l_cw_run(xa_air_l_cw_push_args(eargs, env, cons(vec![sym("bit"), hn, argc], k1)), vs, ctx)
                }
            }
        }
    }
}

/// Queue a call whose head symbol resolves like `xa-air-l-plan-call-opts`: `__xa_b_` alias, lexical closure, user
/// function (a direct call site, or an escape on an arity mismatch), then builtin.
pub fn xa_air_l_cw_ev_call(hd: Val, args: Val, argc: Val, env: Val, ks: Val, vs: Val, ctx: Val) -> Val {
    if head(env).contains_key(hd) {
        xa_air_l_cw_run(xa_air_l_cw_push_args(args, env, cons(vec![sym("popn"), argc, sym("none")], ks)), vs, ctx)
    } else {
        let hn = symbol_to_string(hd);
        let c0 = (if (hn.len() > 0) { al_at(hn, 0) } else { 0 });
        let is_al = (if (c0 == 95) { xa_bi_alias_p(hn) } else { None });
        if ((al_eq(hd, sym("vec")) || (al_truthy(&(is_al)) && al_eq(hd, sym("__xa_b_vec")))) &&
            (al_truthy(&(is_al)) || (!(al_truthy(&(xa_sb_has_p(hn, ctx[1])))))) &&
            (!((xa_air_l_cw_vec_lit_kind(args, argc)).is_none()))) {
            xa_air_l_cw_run(xa_air_l_cw_push_args(args, env, cons(vec![sym("popn"), argc, xa_air_l_cw_vec_lit_kind(args, argc)], ks)), vs, ctx)
        } else if al_truthy(&(is_al)) {
            xa_air_l_cw_run(xa_air_l_cw_push_args(args, env, cons(xa_rec_cw_bi_frame(xa_bi_name(hn), args, argc), ks)), vs, ctx)
        } else {
            let sig = xa_sb_get_val(hn, ctx[1]);
            if sig.is_none() {
                xa_air_l_cw_run(xa_air_l_cw_push_args(args, env, cons(xa_rec_cw_bi_frame(hn, args, argc), ks)), vs, ctx)
            } else if (argc == nth(0, sig)) {
                xa_air_l_cw_run(xa_air_l_cw_push_args(args, env, cons(vec![sym("call"), hn, argc, sig], ks)), vs, ctx)
            } else {
                xa_air_l_cw_run(xa_air_l_cw_push_args(args, env, cons(vec![sym("popn"), argc, sym("none")], ks)), vs, xa_air_l_cw_escape(hn, ctx))
            }
        }
    }
}

/// Element count of a proper list, or -1 for an improper one (xa-air-proper-list-p and xa-list-len in one pass).
pub fn xa_air_l_cw_plen(xs: Val, n: i64) -> i64 {
    if xs.is_none() {
        n
    } else if pairp(xs) {
        xa_air_l_cw_plen(tail(xs), al_wrap((n + 1)))
    } else {
        -1
    }
}

/// Dispatch a list form, mirroring the special forms of `xa-air-l-eval-call` (anything malformed yields `'none`, since
/// lowering rejects it anyway). `e` is a pair, so it is a proper list exactly when its argument list is.
pub fn xa_air_l_cw_ev_list(e: Val, env: Val, ks: Val, vs: Val, ctx: Val) -> Val {
    xa_air_l_cw_ev_form(e, xa_air_l_cw_plen(tail(e), 0), env, ks, vs, ctx)
}

/// xa-air-l-cw-ev-list for a form with argument count `argc` (-1 for an improper list).
pub fn xa_air_l_cw_ev_form(e: Val, argc: Val, env: Val, ks: Val, vs: Val, ctx: Val) -> Val {
    if (argc < 0) {
        xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
    } else {
        let hd = head(e);
        let args = tail(e);
        if (!symbolp(hd)) {
            xa_air_l_cw_run(xa_air_l_cw_push_args(e, env, cons(vec![sym("popn"), al_wrap((argc + 1)), sym("none")], ks)), vs, ctx)
        } else if al_eq(hd, sym("if")) {
            if ((argc < 2) || (argc > 3)) {
                xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
            } else {
                let rf = xa_air_l_cw_refine(nth(0, args), env, ctx);
                xa_air_l_cw_ev(nth(0, args), env, cons(
                    vec![sym("pop")],
                    cons(
                        vec![sym("ev"), nth(1, args), head(rf)],
                        cons(
                            (if (argc == 3) { vec![sym("ev"), nth(2, args), tail(rf)] } else { vec![sym("push"), "nil"] }),
                            cons(vec![sym("join"), 2], ks)
                        )
                    )
                ), vs, ctx)
            }
        } else if al_eq(hd, sym("let")) {
            let sp = (if pairp(args) { xa_air_l_cw_let_split(head(args), None, None) } else { sym("bad") });
            if al_eq(sp, sym("bad")) {
                xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
            } else {
                xa_air_l_cw_run(xa_air_l_cw_push_args(tail(sp), env, cons(vec![sym("letb"), head(sp), tail(args), env], ks)), vs, ctx)
            }
        } else if al_eq(hd, sym("let*")) {
            if (pairp(args) && al_truthy(&(xa_air_proper_list_p(head(args))))) {
                xa_air_l_cw_lets_step(head(args), tail(args), env, ks, vs, ctx)
            } else {
                xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
            }
        } else if al_eq(hd, sym("cond")) {
            let hasdef = xa_air_l_cw_cond_has_def(args, env, ctx[1]);
            let tail_2 = if al_truthy(&(hasdef)) {
                cons(vec![sym("join"), argc], ks)
            } else {
                cons(vec![sym("push"), "nil"], cons(vec![sym("join"), al_wrap((argc + 1))], ks))
            };
            xa_air_l_cw_run(xa_air_l_cw_push_cond_rev(reverse(args), env, ctx, tail_2), vs, ctx)
        } else if al_eq(hd, sym("quote")) {
            xa_air_l_cw_run(ks, cons((if (argc == 1) { xa_air_l_cw_datum_kind(head(args)) } else { sym("none") }), vs), ctx)
        } else if al_eq(hd, sym("and")) {
            if args.is_none() {
                xa_air_l_cw_run(ks, cons("symbol", vs), ctx)
            } else if tail(args).is_none() {
                xa_air_l_cw_ev(head(args), env, ks, vs, ctx)
            } else {
                xa_air_l_cw_run(xa_air_l_cw_push_scoped_rev(xa_air_l_cw_and_scopes(args, env, ctx, None), cons(vec![sym("push"), "nil"], cons(vec![sym("join"), 2], ks)), true), vs, ctx)
            }
        } else if al_eq(hd, sym("or")) {
            if args.is_none() {
                xa_air_l_cw_run(ks, cons("nil", vs), ctx)
            } else {
                xa_air_l_cw_run(xa_air_l_cw_push_or_rev(reverse(args), env, cons(vec![sym("join"), argc], ks), true), vs, ctx)
            }
        } else if (al_eq(hd, sym("progn")) || al_eq(hd, sym("with-arena"))) {
            xa_air_l_cw_run(xa_air_l_cw_push_seq(args, env, ks), vs, ctx)
        } else if al_eq(hd, sym("case")) {
            if (argc < 1) {
                xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
            } else {
                let cls = tail(args);
                let ncl = xa_list_len(cls);
                let tail_2 = if al_truthy(&(xa_air_l_cw_case_has_def(cls))) {
                    cons(vec![sym("join"), ncl], ks)
                } else {
                    cons(vec![sym("push"), "nil"], cons(vec![sym("join"), al_wrap((ncl + 1))], ks))
                };
                xa_air_l_cw_ev(head(args), env, cons(vec![sym("pop")], xa_air_l_cw_push_case_rev(reverse(cls), env, tail_2)), vs, ctx)
            }
        } else if al_eq(hd, sym("__xa_vec_lit")) {
            let k = if ((argc >= 1) &&
                    numberp(head(args)) &&
                    (!f64p(head(args))) &&
                    al_truthy(&(xa_air_l_fixnum_fits(head(args))))) {
                vec![sym("r"), head(args), head(args), argc]
            } else {
                vec![sym("s"), sym("tup"), argc]
            };
            xa_air_l_cw_run(ks, cons(k, vs), ctx)
        } else if al_eq(hd, sym("__xa_uniq")) {
            if (argc >= 2) {
                xa_air_l_cw_ev(nth(1, args), env, ks, vs, ctx)
            } else {
                xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
            }
        } else if al_eq(hd, sym("lambda")) {
            if ((argc < 2) || (!al_truthy(&(xa_air_proper_list_p(head(args)))))) {
                xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
            } else {
                let lsq = xa_air_l_scan_setq_names(tail(args));
                let lvm = (if lsq.is_none() { head(env) } else { xa_air_l_cw_forget(map_keys(lsq), head(env)) });
                let br = xa_air_l_cw_bind_unknown(head(args), cons(lvm, lsq), ctx);
                xa_air_l_cw_run(xa_air_l_cw_push_seq(tail(args), head(br), cons(vec![sym("popn"), 1, "closure"], ks)), vs, tail(br))
            }
        } else if al_eq(hd, sym("values")) {
            xa_air_l_cw_run(xa_air_l_cw_push_args(args, env, cons(vec![sym("values"), argc], ks)), vs, ctx)
        } else if (al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) {
            if ((argc < 2) || (!al_truthy(&(xa_air_proper_list_p(head(args)))))) {
                xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
            } else {
                xa_air_l_cw_ev(nth(1, args), env, cons(vec![sym("mvbind"), head(args), tail(tail(args)), env], ks), vs, ctx)
            }
        } else if al_eq(hd, sym("->>")) {
            if (argc < 1) {
                xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
            } else {
                xa_air_l_cw_ev(head(args), env, cons(vec![sym("thread"), tail(args), env], ks), vs, ctx)
            }
        } else if al_eq(hd, sym("__xa_setq")) {
            if (argc == 2) {
                xa_air_l_cw_ev(nth(1, args), env, cons(vec![sym("popn"), 1, sym("none")], ks), vs, ctx)
            } else {
                xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
            }
        } else if (al_eq(hd, sym("__xa_raw_f64_struct")) || al_eq(hd, sym("__xa_raw_i64_struct"))) {
            if (argc < 1) {
                xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
            } else {
                xa_air_l_cw_run(xa_air_l_cw_push_args(tail(args), env, cons(
                    vec![
                        sym("popn"),
                        al_wrap((argc - 1)),
                        xa_air_l_cw_raw_ctor_kind(al_eq(hd, sym("__xa_raw_f64_struct")), args, argc)
                    ],
                    ks
                )), vs, ctx)
            }
        } else if al_eq(hd, sym("__xa_raw_f64_ref")) {
            if (argc == 2) {
                xa_air_l_cw_run(xa_air_l_cw_push_args(args, env, cons(vec![sym("rawref"), nth(1, args)], ks)), vs, ctx)
            } else {
                xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
            }
        } else if (al_eq(hd, sym("__xa_while")) ||
            al_eq(hd, sym("__xa_raw_i64_ref")) ||
            al_eq(hd, sym("__xa_plain_vec_p")) ||
            al_eq(hd, sym("__xa_raw_f64_struct_p")) ||
            al_eq(hd, sym("__xa_raw_i64_struct_p")) ||
            al_eq(hd, sym("__xa_lam_ret"))) {
            xa_air_l_cw_run(xa_air_l_cw_push_args(args, env, cons(vec![sym("popn"), argc, sym("none")], ks)), vs, ctx)
        } else if al_eq(hd, sym("catch-return")) {
            xa_air_l_cw_run(xa_air_l_cw_push_seq(args, env, cons(vec![sym("popn"), 1, sym("none")], ks)), vs, ctx)
        } else if al_eq(hd, sym("return-val")) {
            xa_air_l_cw_run(xa_air_l_cw_push_args(args, env, cons(vec![sym("popn"), argc, sym("bot")], ks)), vs, ctx)
        } else if (al_eq(hd, sym("def")) ||
            al_eq(hd, sym("def-")) ||
            al_eq(hd, sym("defun")) ||
            al_eq(hd, sym("defun-local")) ||
            al_eq(hd, sym("export"))) {
            xa_air_l_cw_run(ks, cons(sym("none"), vs), ctx)
        } else {
            xa_air_l_cw_ev_call(hd, args, argc, env, ks, vs, ctx)
        }
    }
}

/// Evaluate one AST expression of the closed-world walk: push its kind, or the frames computing it, and resume.
pub fn xa_air_l_cw_ev(e: Val, env: Val, ks: Val, vs: Val, ctx: Val) -> Val {
    if e.is_none() {
        xa_air_l_cw_run(ks, cons("nil", vs), ctx)
    } else if symbolp(e) {
        let vk = head(env).get(e);
        if (!vk.is_none()) {
            xa_air_l_cw_run(ks, cons(vk, vs), ctx)
        } else {
            let r = xa_air_l_cw_sym_kind(e, env, ctx);
            xa_air_l_cw_run(ks, cons(head(r), vs), tail(r))
        }
    } else if pairp(e) {
        xa_air_l_cw_ev_list(e, env, ks, vs, ctx)
    } else {
        xa_air_l_cw_run(ks, cons(xa_air_l_cw_datum_kind(e), vs), ctx)
    }
}

/// Elementwise AND of a candidate's guard proofs with whether each argument kind satisfies its parameter's guard.
pub fn xa_air_l_cw_and_proofs(pg: Val, kinds: Val, old: Val, acc: Val) -> Val {
    if pg.is_none() {
        reverse(acc)
    } else {
        let ok = if pairp(old) {
            if al_truthy(&(head(old))) {
                if head(pg).is_none() {
                    true
                } else {
                    xa_air_l_cw_sat_p((if pairp(kinds) { xa_air_l_cw_k1(head(kinds)) } else { sym("none") }), head(pg))
                }
            } else {
                None
            }
        } else {
            None
        };
        xa_air_l_cw_and_proofs(tail(pg), (if pairp(kinds) { tail(kinds) } else { None }), (if pairp(old) { tail(old) } else { None }), cons((if al_truthy(&(ok)) { true } else { None }), acc))
    }
}

/// Record one direct call of `nm` (argument kinds `kinds`, in order) against its hypotheses and, escaped or not, its
/// guard proofs, marking a candidate called (slot 12). While logging in `xa-air-l-cw-fix`, only appends the log event.
pub fn xa_air_l_cw_record(nm: Val, kinds: Val, ctx0: Val) -> Val {
    let lg = ctx0[7];
    if (!lg.is_none()) {
        if (al_truthy(&(xa_sb_has_p(nm, ctx0[0]))) || al_truthy(&(xa_cwh_elig_p(nm, ctx0)))) {
            xa_air_l_cw_ctx_set(ctx0, 7, cons(sym("log"), cons(cons(sym("rec"), cons(nm, kinds)), tail(lg))))
        } else {
            ctx0
        }
    } else {
        let ctx1 = xa_cwh_note(nm, kinds, ctx0);
        let cs = ctx1[12];
        let cand_p = xa_sb_has_p(nm, ctx1[0]);
        let ctx = if ((!al_truthy(&(cand_p))) || al_truthy(&(xa_sb_has_p(nm, cs)))) {
            ctx1
        } else {
            xa_air_l_cw_ctx_set(ctx1, 12, xa_sb_put(nm, true, cs))
        };
        let pg = xa_sb_get_val(nm, ctx[0]);
        if (!pg.is_none()) {
            let old = xa_sb_get_val(nm, ctx[2]);
            let np = xa_air_l_cw_and_proofs(pg, kinds, old, None);
            if (np == old) {
                ctx
            } else {
                xa_air_l_cw_ctx_set(ctx, 2, xa_sb_put(nm, np, ctx[2]))
            }
        } else {
            ctx
        }
    }
}

/// Single-value views of a kind list (builtin arguments).
pub fn xa_air_l_cw_k1_all(ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        xa_air_l_cw_k1_all(tail(ks), cons(xa_air_l_cw_k1(head(ks)), acc))
    }
}

/// True for the builtins whose xa-air-l-cw-bi-kind result reads their argument kinds (`vec-set`, `put`, `at`) or count
/// (`list`, `vec`); every other builtin's result kind depends on its name alone.
pub fn xa_air_l_cw_bi_dep_p(bn: Val) -> Val {
    (
        (bn == "put") ||
        (
            (bn == "at") ||
            ((bn == "list") || ((bn == "vec") || ((bn == "vec-set") || ((bn == "cons") || (bn == "cdr")))))
        )
    )
}

/// Result kind of a builtin outside xa-air-l-cw-bi-dep-p through the context's per-module memo (result kinds are never
/// nil, so a nil read is a miss). Returns `(kind . ctx)`.
pub fn xa_air_l_cw_bi_memo(bn: Val, ctx: Val) -> Val {
    let hit = xa_sb_get_val(bn, ctx[8]);
    if (!hit.is_none()) {
        cons(hit, ctx)
    } else {
        let k = xa_air_l_cw_bi_kind(bn, 0, None);
        cons(k, xa_air_l_cw_ctx_set(ctx, 8, xa_sb_put(bn, k, ctx[8])))
    }
}

/// Frame interpreter of the closed-world walk over the continuation stack `ks` and kind stack `vs`, returning the final
/// `(vs . ctx)`; `ctx` is the closed-world context of xa-air-l-cw-ctx-set.
pub fn xa_air_l_cw_run(ks: Val, vs: Val, ctx: Val) -> Val {
    if ks.is_none() {
        cons(vs, ctx)
    } else {
        let fr = head(ks);
        let rem = tail(ks);
        let tag = head(fr);
        if al_eq(tag, sym("ev")) {
            let d = tail(fr);
            xa_air_l_cw_ev(head(d), head(tail(d)), rem, vs, ctx)
        } else if al_eq(tag, sym("evs")) {
            let d = tail(fr);
            let xs = head(d);
            let env = tail(d);
            xa_air_l_cw_ev(head(xs), env, (if pairp(tail(xs)) { cons(cons(sym("evs"), cons(tail(xs), env)), rem) } else { rem }), vs, ctx)
        } else if al_eq(tag, sym("pop")) {
            xa_air_l_cw_run(rem, tail(vs), ctx)
        } else if al_eq(tag, sym("push")) {
            xa_air_l_cw_run(rem, cons(head(tail(fr)), vs), ctx)
        } else if al_eq(tag, sym("one")) {
            xa_air_l_cw_run(rem, cons(xa_air_l_cw_k1(head(vs)), tail(vs)), ctx)
        } else if al_eq(tag, sym("one-nonnil")) {
            xa_air_l_cw_run(rem, cons(xa_air_l_cw_nonnil(head(vs)), tail(vs)), ctx)
        } else if al_eq(tag, sym("popn")) {
            let d = tail(fr);
            xa_air_l_cw_run(rem, cons(head(tail(d)), xa_air_l_cw_drop(vs, head(d))), ctx)
        } else if al_eq(tag, sym("join")) {
            let pr = xa_air_l_cw_pop_join(vs, head(tail(fr)), sym("bot"));
            xa_air_l_cw_run(rem, cons(head(pr), tail(pr)), ctx)
        } else if al_eq(tag, sym("bi")) {
            let d = tail(fr);
            let bn = head(d);
            let n = head(tail(d));
            if al_truthy(&(xa_air_l_cw_bi_dep_p(bn))) {
                let pr = xa_air_l_cw_take(vs, n, None);
                xa_air_l_cw_run(rem, cons(xa_air_l_cw_bi_kind(bn, n, xa_air_l_cw_k1_all(head(pr), None)), tail(pr)), ctx)
            } else {
                let mk = xa_air_l_cw_bi_memo(bn, ctx);
                xa_air_l_cw_run(rem, cons(head(mk), xa_air_l_cw_drop(vs, n)), tail(mk))
            }
        } else if al_eq(tag, sym("bit")) {
            if al_truthy(&(xa_air_l_cw_bi_dep_p(nth(1, fr)))) {
                let pr = xa_air_l_cw_take(vs, al_wrap((nth(2, fr) - 1)), None);
                let prev = (if pairp(tail(pr)) { head(tail(pr)) } else { sym("none") });
                xa_air_l_cw_run(rem, cons(
                    xa_air_l_cw_bi_kind(nth(1, fr), nth(2, fr), xa_air_l_cw_k1_all(xa_append_fast(head(pr), vec![prev]), None)),
                    xa_air_l_cw_drop(tail(pr), 1)
                ), ctx)
            } else {
                let mk = xa_air_l_cw_bi_memo(nth(1, fr), ctx);
                xa_air_l_cw_run(rem, cons(head(mk), xa_air_l_cw_drop(vs, nth(2, fr))), tail(mk))
            }
        } else if al_eq(tag, sym("call")) {
            let d = tail(fr);
            let nm = head(d);
            let pr = xa_air_l_cw_take(vs, head(tail(d)), None);
            let rk = xa_sb_get_val(nm, ctx[4]);
            xa_air_l_cw_run(rem, cons(xa_air_l_cw_ret_kind_rk(head(tail(tail(d))), rk), tail(pr)), xa_air_l_cw_note_call_rk(nm, (!rk.is_none()), xa_air_l_cw_record(nm, head(pr), ctx)))
        } else if al_eq(tag, sym("callt")) {
            let pr = xa_air_l_cw_take(vs, al_wrap((nth(2, fr) - 1)), None);
            let prev = (if pairp(tail(pr)) { head(tail(pr)) } else { sym("none") });
            xa_air_l_cw_run(rem, cons(xa_air_l_cw_ret_kind(nth(1, fr), ctx), xa_air_l_cw_drop(tail(pr), 1)), xa_air_l_cw_note_call(nth(1, fr), xa_air_l_cw_record(nth(1, fr), xa_append_fast(head(pr), vec![prev]), ctx)))
        } else if al_eq(tag, sym("values")) {
            let pr = xa_air_l_cw_take(vs, nth(1, fr), None);
            xa_air_l_cw_run(rem, cons(cons(sym("mv"), xa_air_l_cw_k1_all(head(pr), None)), tail(pr)), ctx)
        } else if al_eq(tag, sym("rawref")) {
            let obj = xa_air_l_cw_k1(nth(1, vs));
            let idx = nth(1, fr);
            xa_air_l_cw_run(rem, cons(
                (if al_eq(obj, sym("bot")) { sym("bot") } else { (if (!(numberp(idx) && (!f64p(idx)) && al_truthy(&(xa_air_l_fixnum_fits(idx))) && (idx >= 1))) { sym("none") } else { (if ((obj == "raw-f64-struct") ||
                    (al_truthy(&(xa_air_l_cw_st_p(obj))) && (xa_air_l_cw_st_base(obj) == "raw-f64-struct"))) { "f64" } else { sym("none") }) }) }),
                xa_air_l_cw_drop(vs, 2)
            ), ctx)
        } else if al_eq(tag, sym("letb")) {
            let names = nth(1, fr);
            let pr = xa_air_l_cw_take(vs, xa_list_len(names), None);
            let br = xa_air_l_cw_bind_all(names, head(pr), nth(3, fr), ctx);
            xa_air_l_cw_run(xa_air_l_cw_push_seq(nth(2, fr), head(br), rem), tail(pr), tail(br))
        } else if al_eq(tag, sym("lets")) {
            let br = xa_air_l_cw_bind(nth(1, fr), head(vs), nth(4, fr), ctx);
            xa_air_l_cw_lets_step(nth(2, fr), nth(3, fr), head(br), rem, tail(vs), tail(br))
        } else if al_eq(tag, sym("mvbind")) {
            let br = xa_air_l_cw_bind_mv(nth(1, fr), head(vs), nth(3, fr), ctx);
            xa_air_l_cw_run(xa_air_l_cw_push_seq(nth(2, fr), head(br), rem), tail(vs), tail(br))
        } else if al_eq(tag, sym("thread")) {
            xa_air_l_cw_thread(nth(1, fr), nth(2, fr), rem, vs, ctx)
        } else if (al_eq(tag, sym("rput")) ||
            al_eq(tag, sym("rget")) ||
            al_eq(tag, sym("rlit")) ||
            al_eq(tag, sym("vop"))) {
            let r = xa_rec_cw_step(fr, vs, ctx);
            xa_air_l_cw_run(rem, head(r), tail(r))
        } else {
            xa_air_l_cw_run(rem, vs, ctx)
        }
    }
}

/// Map each parameter's interned symbol to its runtime guard kind (unknown when unguarded or reassigned by `__xa_setq`).
// !unique: vm: !map, -> !map
pub fn xa_air_l_cw_param_env(rnames: Val, pguards: Val, sq: Val, vm: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (!pairp(rnames)) {
        vm
    } else {
        let nm = head(rnames);
        let g = (if pairp(pguards) { head(pguards) } else { None });
        let k = if (g.is_none() || ((!sq.is_none()) && al_truthy(&(xa_sb_has_p(nm, sq))))) {
            sym("none")
        } else {
            g
        };
        xa_air_l_cw_param_env(tail(rnames), (if pairp(pguards) { tail(pguards) } else { None }), sq, (if al_truthy(&(xa_bi_alias_p(nm))) { vm } else { map_put(vm, string_to_symbol(nm), k) }))
    }
}

/// Mark candidates shadowed by a definition's parameter names as escaped.
pub fn xa_air_l_cw_mark_names(rnames: Val, ctx: Val) -> Val {
    if (!pairp(rnames)) {
        ctx
    } else {
        xa_air_l_cw_mark_names(tail(rnames), (if stringp(head(rnames)) { xa_air_l_cw_escape(head(rnames), ctx) } else { ctx }))
    }
}

/// Walk one definition body with its parameters' guard kinds in scope, returning `(body-kind . ctx)`. `sq` is the
/// body's `__xa_setq` name set (xa-air-l-scan-setq-names), computed once so repeated fixpoint walks reuse it.
pub fn xa_air_l_cw_walk_def_sq(d: Val, sq: Val, ctx: Val) -> Val {
    let body = nth(4, d);
    let rnames = nth(9, d);
    let env = cons(
        xa_air_l_cw_param_env(rnames, xa_cwh_guards(nth(0, d), xa_air_l_cw_guards(d), ctx), sq, HashMap::new()),
        sq
    );
    let r = xa_air_l_cw_run(xa_air_l_cw_push_seq(body, env, None), None, xa_air_l_cw_mark_names(rnames, ctx));
    cons((if pairp(head(r)) { head(head(r)) } else { sym("none") }), tail(r))
}

/// Record every definition's direct calls and escapes (the final pass, with converged return kinds); returns
/// `(ctx . body-kinds)` (a name defined twice gets the unknown kind). `sqs` lists each definition's setq name set.
pub fn xa_air_l_cw_scan_defs(defs: Val, sqs: Val, ctx: Val, bks: Val) -> Val {
    if defs.is_none() {
        cons(ctx, bks)
    } else {
        let r = xa_air_l_cw_walk_def_sq(head(defs), head(sqs), ctx);
        let nm = nth(0, head(defs));
        xa_air_l_cw_scan_defs(tail(defs), tail(sqs), tail(r), (if (!stringp(nm)) { bks } else { (if al_truthy(&(xa_sb_has_p(nm, bks))) { xa_sb_put(nm, sym("none"), bks) } else { xa_sb_put(nm, head(r), bks) }) }))
    }
}

/// The setq name set (xa-air-l-scan-setq-names) of every definition body, in definition order.
pub fn xa_air_l_cw_setq_sets(defs: Val, acc: Val) -> Val {
    if defs.is_none() {
        reverse(acc)
    } else {
        xa_air_l_cw_setq_sets(tail(defs), cons(xa_air_l_scan_setq_names(nth(4, head(defs))), acc))
    }
}

/// Def records with optional field 12 (struct guard info, used only by this analysis) dropped.
pub fn xa_air_l_cw_strip_defs(defs: Val, acc: Val) -> Val {
    if defs.is_none() {
        reverse(acc)
    } else {
        xa_air_l_cw_strip_defs(tail(defs), cons(xa_dws_def_keep(head(defs), xa_air_l_cw_first_n(head(defs), 12, None)), acc))
    }
}

/// Definitions whose call results are inferred from their bodies: neither the entry function nor return-guarded.
/// Maps each such name to `(def . setq-set)` (`sqs` lists the setq sets of `defs`).
/// Inferred definitions: every unguarded single-value def (plus `"list"`-guarded defs for proper-list refinement).
pub fn xa_air_l_cw_infer_defs(defs: Val, sqs: Val, dm: Val, acc: Val) -> Val {
    if defs.is_none() {
        cons(dm, reverse(acc))
    } else {
        let d = head(defs);
        let rg = nth(7, d);
        let list_rg = (pairp(rg) && (tail(rg).is_none() && (head(rg) == "list")));
        if ((!((nth(5, d)).is_none())) ||
            (pairp(rg) && (!al_truthy(&(list_rg)))) ||
            (!(stringp(nth(0, d)))) ||
            al_truthy(&(xa_sb_has_p(nth(0, d), dm)))) {
            xa_air_l_cw_infer_defs(tail(defs), tail(sqs), dm, acc)
        } else {
            xa_air_l_cw_infer_defs(tail(defs), tail(sqs), xa_sb_put(nth(0, d), cons(d, head(sqs)), dm), cons(nth(0, d), acc))
        }
    }
}

/// Seed every inferred definition's return kind to `'bot` (least fixpoint start).
pub fn xa_air_l_cw_bot_kinds(names: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        xa_air_l_cw_bot_kinds(tail(names), xa_sb_put(head(names), sym("bot"), acc))
    }
}

/// Push the forms of a body sequence onto the tail-self worklist as `(form . tail-p)` items: the last proper element
/// with flag `tl`, every other element (an improper tail atom included) non-tail.
pub fn xa_air_l_cw_tself_seq(forms: Val, tl: Val, stk: Val) -> Val {
    if forms.is_none() {
        stk
    } else if (!pairp(forms)) {
        cons(cons(forms, None), stk)
    } else if tail(forms).is_none() {
        cons(cons(head(forms), tl), stk)
    } else {
        xa_air_l_cw_tself_seq(tail(forms), tl, cons(cons(head(forms), None), stk))
    }
}

/// Push every element of a (possibly improper) list onto the tail-self worklist as non-tail.
pub fn xa_air_l_cw_tself_all(xs: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else if (!pairp(xs)) {
        cons(cons(xs, None), stk)
    } else {
        xa_air_l_cw_tself_all(tail(xs), cons(cons(head(xs), None), stk))
    }
}

/// Push the clauses of a `cond` (test non-tail, body tail `tl`; a test-only or malformed clause wholly non-tail).
pub fn xa_air_l_cw_tself_cond(cls: Val, tl: Val, stk: Val) -> Val {
    if (!pairp(cls)) {
        xa_air_l_cw_tself_all(cls, stk)
    } else {
        let cl = head(cls);
        xa_air_l_cw_tself_cond(tail(cls), tl, if (pairp(cl) && al_truthy(&(xa_air_proper_list_p(cl))) && pairp(tail(cl))) {
            cons(cons(head(cl), None), xa_air_l_cw_tself_seq(tail(cl), tl, stk))
        } else {
            cons(cons(cl, None), stk)
        })
    }
}

/// Push the clauses of a `case` (literal keys skipped, body tail `tl`; a malformed clause wholly non-tail).
pub fn xa_air_l_cw_tself_case(cls: Val, tl: Val, stk: Val) -> Val {
    if (!pairp(cls)) {
        xa_air_l_cw_tself_all(cls, stk)
    } else {
        let cl = head(cls);
        xa_air_l_cw_tself_case(tail(cls), tl, if (pairp(cl) && al_truthy(&(xa_air_proper_list_p(cl)))) {
            xa_air_l_cw_tself_seq(tail(cl), tl, stk)
        } else {
            cons(cons(cl, None), stk)
        })
    }
}

/// Worklist of xa-air-l-cw-tail-self-p over `(form . tail-p)` items; nil at the first use of `self` that is not the head
/// of a tail-position call.
pub fn xa_air_l_cw_tself_loop(stk: Val, self_: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let it = head(stk);
        let e = head(it);
        let tl = tail(it);
        let rem = tail(stk);
        if al_eq(e, self_) {
            None
        } else if (!pairp(e)) {
            xa_air_l_cw_tself_loop(rem, self_)
        } else {
            let hd = head(e);
            let args = tail(e);
            let argc = xa_air_l_cw_plen(args, 0);
            if (argc < 0) {
                xa_air_l_cw_tself_loop(xa_air_l_cw_tself_all(e, rem), self_)
            } else if al_eq(hd, self_) {
                if al_truthy(&(tl)) {
                    xa_air_l_cw_tself_loop(xa_air_l_cw_tself_all(args, rem), self_)
                } else {
                    None
                }
            } else if al_eq(hd, sym("quote")) {
                xa_air_l_cw_tself_loop(rem, self_)
            } else if (al_eq(hd, sym("if")) && ((argc == 2) || (argc == 3))) {
                xa_air_l_cw_tself_loop(cons(cons(head(args), None), xa_air_l_cw_tself_seq_all(tail(args), tl, rem)), self_)
            } else if al_eq(hd, sym("cond")) {
                xa_air_l_cw_tself_loop(xa_air_l_cw_tself_cond(args, tl, rem), self_)
            } else if (al_eq(hd, sym("case")) && (argc >= 1)) {
                xa_air_l_cw_tself_loop(cons(cons(head(args), None), xa_air_l_cw_tself_case(tail(args), tl, rem)), self_)
            } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("let*"))) && (argc >= 1)) {
                xa_air_l_cw_tself_loop(xa_air_l_cw_tself_binds(head(args), xa_air_l_cw_tself_seq(tail(args), tl, rem)), self_)
            } else if ((al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) && (argc >= 2)) {
                xa_air_l_cw_tself_loop(xa_air_l_cw_tself_all(head(args), cons(cons(nth(1, args), None), xa_air_l_cw_tself_seq(tail(tail(args)), tl, rem))), self_)
            } else if (al_eq(hd, sym("progn")) ||
                al_eq(hd, sym("with-arena")) ||
                al_eq(hd, sym("and")) ||
                al_eq(hd, sym("or"))) {
                xa_air_l_cw_tself_loop(xa_air_l_cw_tself_seq(args, tl, rem), self_)
            } else {
                xa_air_l_cw_tself_loop(xa_air_l_cw_tself_all(e, rem), self_)
            }
        }
    }
}

/// Push every element of each `let` binding (name, type and right-hand side alike) onto the tail-self worklist as
/// non-tail, so a binding is never mistaken for a form headed by its name.
pub fn xa_air_l_cw_tself_binds(bs: Val, stk: Val) -> Val {
    if (!pairp(bs)) {
        if bs.is_none() {
            stk
        } else {
            cons(cons(bs, None), stk)
        }
    } else if pairp(head(bs)) {
        xa_air_l_cw_tself_binds(tail(bs), xa_air_l_cw_tself_all(head(bs), stk))
    } else {
        xa_air_l_cw_tself_binds(tail(bs), cons(cons(head(bs), None), stk))
    }
}

/// Push every element of a list onto the tail-self worklist with flag `tl` (both `if` branches).
pub fn xa_air_l_cw_tself_seq_all(xs: Val, tl: Val, stk: Val) -> Val {
    if pairp(xs) {
        xa_air_l_cw_tself_seq_all(tail(xs), tl, cons(cons(head(xs), tl), stk))
    } else {
        stk
    }
}

/// True when every occurrence of definition `nm`'s name in its body heads a call in tail position. The walk then joins
/// the definition's own kind into the body kind and nowhere else (no argument, binding or test sees it), so when the
/// new kind `nk` is single-valued (every joined kind then is: an `mv` operand keeps a join `mv` unless `'none` absorbs
/// it) the semilattice laws give `F(nk) = F(old) = nk`: a re-walk caused only by that change logs the same body kind
/// and events and changes nothing, so xa-air-l-cw-fix skips it.
pub fn xa_air_l_cw_tail_self_p(nm: Val, body: Val) -> Val {
    xa_air_l_cw_tself_loop(xa_air_l_cw_tself_seq(body, true, None), string_to_symbol(nm))
}

/// Copy of a name list without `nm`.
pub fn xa_air_l_cw_drop_name(names: Val, nm: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else if (head(names) == nm) {
        xa_air_l_cw_drop_name(tail(names), nm, acc)
    } else {
        xa_air_l_cw_drop_name(tail(names), nm, cons(head(names), acc))
    }
}

/// Queue each caller in a caller set that is not already queued; returns `(queue . queued-set)`.
pub fn xa_air_l_cw_enqueue(names: Val, q: Val, qs: Val) -> Val {
    if names.is_none() {
        cons(q, qs)
    } else if al_truthy(&(xa_sb_has_p(head(names), qs))) {
        xa_air_l_cw_enqueue(tail(names), q, qs)
    } else {
        xa_air_l_cw_enqueue(tail(names), cons(head(names), q), xa_sb_put(head(names), true, qs))
    }
}

/// Worklist least fixpoint of the inferred return kinds: reverses backward-BFS incremental queues (non-empty `logs`) so
/// seeded callees converge before their callers, preserving the unique monotone least fixpoint.
pub fn xa_air_l_cw_fix(q: Val, qs: Val, dm: Val, ctx: Val, fuel: Val, logs: Val) -> Val {
    xa_air_l_cw_fix_loop((if (logs.len() > 0) { reverse(q) } else { q }), qs, dm, ctx, fuel, logs)
}

/// Replays one walk's escape and call events (xa-air-l-cw-escape / xa-air-l-cw-record, in walk order) into `ctx`.
pub fn xa_air_l_cw_replay(evs: Val, ctx: Val) -> Val {
    if evs.is_none() {
        ctx
    } else if al_eq(head(head(evs)), sym("esc")) {
        xa_air_l_cw_replay(tail(evs), xa_air_l_cw_escape(tail(head(evs)), ctx))
    } else {
        xa_air_l_cw_replay(tail(evs), xa_air_l_cw_record(head(tail(head(evs))), tail(tail(head(evs))), ctx))
    }
}

/// xa-air-l-cw-scan-defs reusing the fixpoint: when the worklist drains, the last walk of every inferred definition
/// already saw the final return kinds (any later change would have re-queued it), so its body kind and its escape and
/// call events equal those of a fresh walk, and replaying the events in definition order reproduces the scan. Other
/// definitions (entry, return-guarded, a repeated name) are walked as before.
pub fn xa_air_l_cw_scan_logged(defs: Val, sqs: Val, dm: Val, logs: Val, ctx: Val, bks: Val) -> Val {
    if defs.is_none() {
        cons(ctx, bks)
    } else {
        let d = head(defs);
        let nm = nth(0, d);
        let lg = (if stringp(nm) { xa_sb_get_val(nm, logs) } else { None });
        let de = (if lg.is_none() { None } else { xa_sb_get_val(nm, dm) });
        let r = if (pairp(de) && al_eq(head(de), d)) {
            cons(head(lg), xa_air_l_cw_replay(tail(lg), ctx))
        } else {
            xa_air_l_cw_walk_def_sq(d, head(sqs), ctx)
        };
        xa_air_l_cw_scan_logged(tail(defs), tail(sqs), dm, logs, tail(r), (if (!stringp(nm)) { bks } else { (if al_truthy(&(xa_sb_has_p(nm, bks))) { xa_sb_put(nm, sym("none"), bks) } else { xa_sb_put(nm, head(r), bks) }) }))
    }
}

/// Map every inferred return kind to unknown.
pub fn xa_air_l_cw_none_kinds(names: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        xa_air_l_cw_none_kinds(tail(names), xa_sb_put(head(names), sym("none"), acc))
    }
}

/// Names the runtime or toolchain may invoke directly (stdlib hooks, `pvec` helpers, the CLI entry, `__xa_b_` aliases).
pub fn xa_air_l_cw_hook_name_p(nm: String) -> bool {
    al_or(
        xa_bi_alias_p(nm),
        || (
            (
                (nm.len() >= 7) &&
                ((&nm[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa-std-")
            ) ||
            (
                (
                    (nm.len() >= 4) &&
                    ((&nm[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "pvec")
                ) ||
                (nm == "xa-cli-main")
            )
        )
    )
}

/// A definition's parameter guard kinds: scalar `h.check` kinds, plus struct kinds for parameters whose struct guard
/// wraps the body (def field 12, `(body3r use-params ptypes sdescs)`, present only for struct-guarded definitions).
pub fn xa_air_l_cw_guards(d: Val) -> Val {
    let sg = (if (xa_list_len(d) > 12) { nth(12, d) } else { None });
    if sg.is_none() {
        nth(6, d)
    } else {
        xa_air_l_cw_guards_loop(nth(6, d), nth(3, sg), None)
    }
}

/// Zip scalar parameter guards with struct guard descriptors (a scalar guard wins; there is never both).
pub fn xa_air_l_cw_guards_loop(pg: Val, sd: Val, acc: Val) -> Val {
    if (pg.is_none() && sd.is_none()) {
        reverse(acc)
    } else {
        let g = (if pairp(pg) { head(pg) } else { None });
        let d = (if pairp(sd) { head(sd) } else { None });
        let k = (if (!g.is_none()) { g } else { (if d.is_none() { None } else { {
            let dk = xa_air_l_cw_desc_kind(d);
            if al_eq(dk, sym("none")) {
                None
            } else {
                dk
            }
        } }) });
        xa_air_l_cw_guards_loop((if pairp(pg) { tail(pg) } else { None }), (if pairp(sd) { tail(sd) } else { None }), cons(k, acc))
    }
}

/// Candidates: non-entry `def-` functions (never hook names, never named by an explicit `(export ...)`, which makes
/// them resolvable by `--call`) with at least one scalar or struct parameter guard, mapped to their guard kind lists.
pub fn xa_air_l_cw_cands(defs: Val, locals: Val, exports: Val, tfn: Val, acc: Val) -> Val {
    if defs.is_none() {
        acc
    } else {
        let d = head(defs);
        let nm = nth(0, d);
        let local_p = (if stringp(nm) { xa_sb_get_val(nm, locals) } else { None });
        let keep = if al_truthy(&(local_p)) {
            (
                (nth(5, d)).is_none() &&
                (
                    (!(nm == tfn)) &&
                    (
                        (!al_truthy(&(xa_air_l_cw_hook_name_p(nm)))) &&
                        ((!(al_truthy(&(xa_sb_has_p(nm, exports))))) && (!(al_truthy(&(xa_sb_has_p(nm, acc))))))
                    )
                )
            )
        } else {
            None
        };
        let guards = (if al_truthy(&(keep)) { xa_air_l_cw_guards(d) } else { None });
        xa_air_l_cw_cands(tail(defs), locals, exports, tfn, if (al_truthy(&(keep)) && (al_truthy(&(xa_air_l_has_nonnil_p(guards))) || pairp(nth(7, d)))) {
            xa_sb_put(nm, guards, acc)
        } else {
            acc
        })
    }
}

/// Set of the explicitly exported function names (`(export ...)` entries, as strings).
pub fn xa_air_l_cw_export_set(names: Val, acc: Val) -> Val {
    if (!pairp(names)) {
        acc
    } else if stringp(head(names)) {
        xa_air_l_cw_export_set(tail(names), xa_sb_put(head(names), true, acc))
    } else if (symbolp(head(names)) && (!head(names).is_none())) {
        xa_air_l_cw_export_set(tail(names), xa_sb_put(symbol_to_string(head(names)), true, acc))
    } else {
        xa_air_l_cw_export_set(tail(names), acc)
    }
}

/// Seed every candidate's guard proofs to all-true (one slot per parameter).
pub fn xa_air_l_cw_init_proofs(names: Val, cands: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        xa_air_l_cw_init_proofs(tail(names), cands, xa_sb_put(head(names), xa_air_l_cw_trues(xa_sb_get_val(head(names), cands), None), acc))
    }
}

/// One `t` per element of `xs`.
pub fn xa_air_l_cw_trues(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_air_l_cw_trues(tail(xs), cons(true, acc))
    }
}

/// Imported fact for guard kind `g`: `fix`, `(kind K)` for a concrete AIR kind, or nil for the `int`/`list`/`number`
/// unions, whose values span several kinds (a fixnum-only `fix` fact on an `int` would let a BigInt be read as one).
pub fn xa_air_l_cw_kind_fact(g: Val) -> Val {
    if (g == "fix") {
        "fix"
    } else if al_truthy(&(xa_air_l_gk_int_p(g))) {
        None
    } else if (!xa_air_kind_info(g).is_none()) {
        vec!["kind", g]
    } else {
        None
    }
}

/// Drop each proven guard of the guard kinds `cg` (a nil slot in the scalar guards `pg`; a struct/tuple/opt guard is
/// dropped by `xa-air-l-cw-rewrap-body`) and move its AIR kind onto the parameter spec as a fact (none for nullable `O`);
/// returns `(params . pguards)`.
pub fn xa_air_l_cw_rewrite_params(ps: Val, cg: Val, pg: Val, proofs: Val, pacc: Val, gacc: Val) -> Val {
    if ps.is_none() {
        cons(reverse(pacc), reverse(gacc))
    } else {
        let p = head(ps);
        let g = (if pairp(cg) { head(cg) } else { None });
        let ok = (if (!g.is_none()) { (if pairp(proofs) { head(proofs) } else { None }) } else { None });
        let f = (if (!al_truthy(&(ok))) { None } else { (if stringp(g) { xa_air_l_cw_kind_fact(g) } else { (if al_truthy(&(xa_air_l_cw_opt_p(g))) { None } else { xa_air_l_cw_kind_fact(xa_air_l_cw_st_base(g)) }) }) });
        xa_air_l_cw_rewrite_params(tail(ps), (if pairp(cg) { tail(cg) } else { None }), (if pairp(pg) { tail(pg) } else { None }), (if pairp(proofs) { tail(proofs) } else { None }), cons((if f.is_none() { p } else { vec![nth(0, p), nth(1, p), vec![f]] }), pacc), cons((if (al_truthy(&(ok)) || (!pairp(pg))) { None } else { head(pg) }), gacc))
    }
}

/// Per-parameter flags: a struct/tuple/opt guard kind proven at every call site (its body-wrapping guard is dropped).
pub fn xa_air_l_cw_st_drops(cg: Val, proofs: Val, acc: Val) -> Val {
    if cg.is_none() {
        reverse(acc)
    } else {
        xa_air_l_cw_st_drops(tail(cg), (if pairp(proofs) { tail(proofs) } else { None }), cons(
            if al_truthy(&(al_or(
                    xa_air_l_cw_st_p(head(cg)),
                    || al_or(xa_air_l_cw_opt_p(head(cg)), || xa_rec_cw_k_p(head(cg)))
                ))) {
                (if pairp(proofs) { (if al_truthy(&(head(proofs))) { true } else { None }) } else { None })
            } else {
                None
            },
            acc
        ))
    }
}

/// AIR refinement kind string for the inner type of a dropped `(O . inner)` parameter, or nil for unions
/// (the `int` union included: no single kind covers both a fixnum and a BigInt).
pub fn xa_air_l_cw_opt_refine_kind(inner: Val) -> Val {
    if (inner == "fix") {
        "fix"
    } else if al_truthy(&(xa_air_l_gk_int_p(inner))) {
        None
    } else if stringp(inner) {
        if (!xa_air_kind_info(inner).is_none()) {
            inner
        } else {
            None
        }
    } else if (al_truthy(&(xa_air_l_cw_st_p(inner))) || al_truthy(&(xa_rec_cw_k_p(inner)))) {
        xa_air_l_cw_st_base(inner)
    } else {
        None
    }
}

/// Build extra `kst` entries for CW-dropped plain-vec (`(pn 104 len)`, plus `(pn 'st (nf . tag))` for an exact boxed
/// struct) and optional (`(pn 'opt kind)`) parameters.
pub fn xa_air_l_cw_dropped_kst(rnames: Val, cg: Val, proofs: Val, acc: Val) -> Val {
    if (rnames.is_none() || cg.is_none()) {
        acc
    } else {
        let pn = head(rnames);
        let g = head(cg);
        let ok = (if stringp(pn) { (if pairp(proofs) { head(proofs) } else { None }) } else { None });
        let pl = (if al_truthy(&(ok)) { xa_air_l_cw_st_plain_len(g) } else { None });
        let oknd = if (al_truthy(&(ok)) && al_truthy(&(xa_air_l_cw_opt_p(g)))) {
            xa_air_l_cw_opt_refine_kind(tail(g))
        } else {
            None
        };
        let sacc = if (numberp(pl) && al_eq(head(g), sym("s")) && al_eq(nth(1, g), sym("struct"))) {
            vec![vec![pn, sym("st"), cons(nth(2, g), nth(3, g))]]
        } else {
            None
        };
        let nacc = (if numberp(pl) { cons(vec![pn, sym("vs"), cons(104, pl)], cons(vec![pn, 104, pl], xa_append_fast(sacc, acc))) } else { (if (!oknd.is_none()) { cons(vec![pn, sym("opt"), oknd], acc) } else { xa_vlin_sv_cw_dropped_vs(pn, g, ok, acc) }) });
        xa_air_l_cw_dropped_kst(tail(rnames), tail(cg), (if pairp(proofs) { tail(proofs) } else { None }), nacc)
    }
}

/// Rebuild a body from struct guard info `(body3r use-params ptypes sdescs)` exactly as `xa-air-l-cmod-build-def` does,
/// leaving out the struct guards of the dropped parameters.
pub fn xa_air_l_cw_rewrap_body(sgi: Val, drops: Val, cmod: Val) -> Val {
    let rp = xa_air_l_cmod_rev_param_types(nth(1, sgi), xa_vecn_cw_drop_types(nth(2, sgi), drops, None), None, None);
    xa_air_l_strip_contracts(xa_vlin_wrap_param_guards(head(rp), tail(rp), nth(0, sgi), cmod, nth(4, sgi)))
}

/// True when single return guard list `rg` of a one-value definition is satisfied by its body kind `bk`.
pub fn xa_air_l_cw_ret_proven_p(rg: Val, rc: Val, bk: Val) -> Val {
    if pairp(rg) {
        if tail(rg).is_none() {
            if (rc == 1) {
                if (!bk.is_none()) {
                    xa_air_l_cw_sat_p(bk, (if stringp(head(rg)) { head(rg) } else { xa_air_l_cw_desc_kind(head(rg)) }))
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

/// First `n` elements of a list.
pub fn xa_air_l_cw_first_n(xs: Val, n: Val, acc: Val) -> Val {
    if (xs.is_none() || (n <= 0)) {
        reverse(acc)
    } else {
        xa_air_l_cw_first_n(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))
    }
}

/// Append extra `kst` entries onto a 10..12-element def tail `(fbip-pn [kst])`.
pub fn xa_air_l_cw_append_kst(tail_2: Val, extra: Val) -> Val {
    if extra.is_none() {
        tail_2
    } else if tail_2.is_none() {
        vec![None, extra]
    } else if tail(tail_2).is_none() {
        vec![head(tail_2), extra]
    } else {
        vec![head(tail_2), xa_append_fast(nth(1, tail_2), extra)]
    }
}

/// Rewrite non-escaped `def-` candidates (eliding proven scalar/struct/tuple/opt parameter guards and adding dropped
/// plain-vec/opt `kst` hints) and elide proven single return guards on all non-entry definitions; drops field 12.
pub fn xa_air_l_cw_rewrite_defs(defs: Val, ctx: Val, bks: Val, cmod: Val, tfn: Val, acc: Val) -> Val {
    if defs.is_none() {
        reverse(acc)
    } else {
        let d = head(defs);
        let nm = nth(0, d);
        let live = if al_truthy(&(xa_sb_has_p(nm, ctx[0]))) {
            (!(al_truthy(&(xa_sb_has_p(nm, ctx[3])))))
        } else {
            None
        };
        let pf = (if al_truthy(&(live)) { xa_sb_get_val(nm, ctx[2]) } else { None });
        let d12 = xa_air_l_cw_first_n(d, 12, None);
        let rg_elide = if (nth(5, d)).is_none() {
            if (!(nm == tfn)) {
                xa_air_l_cw_ret_proven_p(nth(7, d), nth(2, d), xa_sb_get_val(nm, bks))
            } else {
                None
            }
        } else {
            None
        };
        let rg = (if al_truthy(&(rg_elide)) { None } else { nth(7, d) });
        let nd = (if al_truthy(&(live)) { {
            let cg = xa_air_l_cw_guards(d);
            let pr = xa_air_l_cw_rewrite_params(nth(1, d), cg, nth(6, d), pf, None, None);
            let sgi = (if (xa_list_len(d) > 12) { nth(12, d) } else { None });
            let drops = xa_air_l_cw_st_drops(cg, pf, None);
            let body = if ((!sgi.is_none()) && al_truthy(&(xa_air_l_has_nonnil_p(drops)))) {
                xa_air_l_cw_rewrap_body(sgi, drops, cmod)
            } else {
                nth(4, d)
            };
            let ekst = xa_air_l_cw_dropped_kst(nth(9, d), cg, pf, None);
            xa_append_fast(
                vec![nth(0, d), head(pr), nth(2, d), nth(3, d), body, nth(5, d), tail(pr), rg, nth(8, d), nth(9, d)],
                xa_air_l_cw_append_kst(xa_air_l_def_tail(d12, 10), ekst)
            )
        } } else { (if al_truthy(&(rg_elide)) { xa_append_fast(
            vec![
                nth(0, d),
                nth(1, d),
                nth(2, d),
                nth(3, d),
                nth(4, d),
                nth(5, d),
                nth(6, d),
                None,
                nth(8, d),
                nth(9, d)
            ],
            xa_air_l_def_tail(d12, 10)
        ) } else { d12 }) });
        xa_air_l_cw_rewrite_defs(tail(defs), ctx, bks, cmod, tfn, cons(xa_dws_def_keep(d, nd), acc))
    }
}

/// True when an AST body contains a form the raw-return lowering does not handle (`catch-return`, `return-val`,
/// `with-arena`, `__xa_setq`, `__xa_while`) anywhere (worklist walk).
pub fn xa_air_l_rcc_body_bad_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else if (!pairp(head(stk))) {
        xa_air_l_rcc_body_bad_p(tail(stk))
    } else {
        let e = head(stk);
        let hd = head(e);
        if (symbolp(hd) &&
            al_truthy(&({
                let hn = symbol_to_string(hd);
                (
                    (hn == "catch-return") ||
                    (
                        (hn == "return-val") ||
                        ((hn == "with-arena") || ((hn == "__xa_setq") || (hn == "__xa_while")))
                    )
                )
            }))) {
            true
        } else {
            xa_air_l_rcc_body_bad_p(xa_air_l_rcc_push_items(e, tail(stk)))
        }
    }
}

/// Push the last body form of each `cond`/`case` clause (clauses with a body only).
pub fn xa_air_l_rcc_push_clauses(cls: Val, stk: Val) -> Val {
    if (!pairp(cls)) {
        stk
    } else if (pairp(head(cls)) && pairp(tail(head(cls)))) {
        xa_air_l_rcc_push_clauses(tail(cls), xa_air_l_rcc_push_last(tail(head(cls)), stk))
    } else {
        xa_air_l_rcc_push_clauses(tail(cls), stk)
    }
}

/// Over-approximate the user functions an expression calls in tail position (`fn-sigs` names, shadowing ignored):
/// walks `if` branches, `cond`/`case` clause bodies, the last form of `let`/`let*`/`progn`/`bind`/`mv-let`/`and`/`or`/
/// `__xa_uniq`/`with-arena`/`catch-return` and the last `->>` step. Returns the name set.
pub fn xa_air_l_rcc_tails(stk: Val, fn_sigs: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if (!pairp(e)) {
            xa_air_l_rcc_tails(rem, fn_sigs, acc)
        } else if (!symbolp(head(e))) {
            xa_air_l_rcc_tails(rem, fn_sigs, acc)
        } else {
            let hd = head(e);
            let args = tail(e);
            if al_eq(hd, sym("if")) {
                xa_air_l_rcc_tails((if pairp(args) { xa_air_l_rcc_push_items(tail(args), rem) } else { rem }), fn_sigs, acc)
            } else if (al_eq(hd, sym("cond")) || al_eq(hd, sym("case"))) {
                xa_air_l_rcc_tails(xa_air_l_rcc_push_clauses((if al_eq(hd, sym("case")) { (if pairp(args) { tail(args) } else { None }) } else { args }), rem), fn_sigs, acc)
            } else if (al_eq(hd, sym("let")) ||
                al_eq(hd, sym("let*")) ||
                al_eq(hd, sym("bind")) ||
                al_eq(hd, sym("mv-let"))) {
                xa_air_l_rcc_tails((if pairp(args) { xa_air_l_rcc_push_last(tail(args), rem) } else { rem }), fn_sigs, acc)
            } else if (al_eq(hd, sym("progn")) ||
                al_eq(hd, sym("and")) ||
                al_eq(hd, sym("or")) ||
                al_eq(hd, sym("with-arena")) ||
                al_eq(hd, sym("catch-return")) ||
                al_eq(hd, sym("__xa_uniq"))) {
                xa_air_l_rcc_tails(xa_air_l_rcc_push_last(args, rem), fn_sigs, acc)
            } else if al_eq(hd, sym("->>")) {
                let ls = (if (pairp(args) && pairp(tail(args))) { head(reverse(args)) } else { None });
                let lh = (if symbolp(ls) { ls } else { (if (pairp(ls) && symbolp(head(ls))) { head(ls) } else { None }) });
                xa_air_l_rcc_tails(rem, fn_sigs, if ((!lh.is_none()) && al_truthy(&(xa_sb_has_p(symbol_to_string(lh), fn_sigs)))) {
                    xa_sb_put(symbol_to_string(lh), true, acc)
                } else {
                    acc
                })
            } else {
                let hn = symbol_to_string(hd);
                xa_air_l_rcc_tails(rem, fn_sigs, (if al_truthy(&(xa_sb_has_p(hn, fn_sigs))) { xa_sb_put(hn, true, acc) } else { acc }))
            }
        }
    }
}

/// Every `lambda` form inside an AST (worklist walk), as a list.
pub fn xa_air_l_rcc_lambdas(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else if (!pairp(head(stk))) {
        xa_air_l_rcc_lambdas(tail(stk), acc)
    } else {
        let e = head(stk);
        xa_air_l_rcc_lambdas(xa_air_l_rcc_push_items(e, tail(stk)), (if al_eq(head(e), sym("lambda")) { cons(e, acc) } else { acc }))
    }
}

/// Tail-call map `callee -> (caller-set)` over all definitions; lambda bodies count as the caller "" (never raw).
/// A definition in set `skip` is only entered from outside (no tail-call cycle), so its own tail calls are left out.
pub fn xa_air_l_rcc_tail_map(defs: Val, fn_sigs: Val, skip: Val, acc: Val) -> Val {
    if defs.is_none() {
        acc
    } else {
        let d = head(defs);
        let nm = nth(0, d);
        let body = nth(4, d);
        let t1 = if al_truthy(&(xa_sb_has_p(nm, skip))) {
            None
        } else {
            xa_air_l_rcc_tails(xa_air_l_rcc_push_last(body, None), fn_sigs, HashMap::new())
        };
        let acc1 = xa_air_l_rcc_add_callers((if t1.is_none() { None } else { map_keys(t1) }), (if stringp(nm) { nm } else { "" }), acc);
        let lams = xa_air_l_rcc_lambdas(vec![body], None);
        xa_air_l_rcc_tail_map(tail(defs), fn_sigs, skip, xa_air_l_rcc_lam_tails(lams, fn_sigs, acc1))
    }
}

/// Record each lambda body's tail callees with caller "".
pub fn xa_air_l_rcc_lam_tails(lams: Val, fn_sigs: Val, acc: Val) -> Val {
    if lams.is_none() {
        acc
    } else {
        let lm = head(lams);
        let body = (if (pairp(tail(lm)) && pairp(tail(tail(lm)))) { tail(tail(lm)) } else { None });
        let t1 = xa_air_l_rcc_tails(xa_air_l_rcc_push_last(body, None), fn_sigs, HashMap::new());
        xa_air_l_rcc_lam_tails(tail(lams), fn_sigs, xa_air_l_rcc_add_callers((if t1.is_none() { None } else { map_keys(t1) }), "", acc))
    }
}

/// Add `caller` to the caller set of every callee in `callees`.
pub fn xa_air_l_rcc_add_callers(callees: Val, caller: Val, acc: Val) -> Val {
    if callees.is_none() {
        acc
    } else {
        let cs = xa_sb_get_val(head(callees), acc);
        xa_air_l_rcc_add_callers(tail(callees), caller, xa_sb_put(
            head(callees),
            xa_sb_put(caller, true, (if cs.is_none() { HashMap::new() } else { cs })),
            acc
        ))
    }
}

/// True when some caller in `callers` other than `self` is outside the raw-return set `rset`.
pub fn xa_air_l_rcc_bad_caller_p(callers: Val, self_: Val, rset: Val) -> Val {
    if callers.is_none() {
        None
    } else if ((!(head(callers) == self_)) && (!(al_truthy(&(xa_sb_has_p(head(callers), rset)))))) {
        true
    } else {
        xa_air_l_rcc_bad_caller_p(tail(callers), self_, rset)
    }
}

/// One pass removing raw-return functions tail-called from outside the set; returns `(rset . changed)`.
pub fn xa_air_l_rcc_ret_pass(names: Val, tmap: Val, rset: Val, changed: Val) -> Val {
    if names.is_none() {
        cons(rset, changed)
    } else {
        let nm = head(names);
        let cs = xa_sb_get_val(nm, tmap);
        if ((!cs.is_none()) && al_truthy(&(xa_air_l_rcc_bad_caller_p(map_keys(cs), nm, rset)))) {
            xa_air_l_rcc_ret_pass(tail(names), tmap, map_del(rset, nm), true)
        } else {
            xa_air_l_rcc_ret_pass(tail(names), tmap, rset, changed)
        }
    }
}

/// Greatest fixpoint of the raw-return set (bounded; on exhaustion no function returns raw).
pub fn xa_air_l_rcc_ret_fix(tmap: Val, rset: Val, iters: Val) -> Val {
    if (rset.len() == 0) {
        rset
    } else if (iters <= 0) {
        HashMap::new()
    } else {
        let r = xa_air_l_rcc_ret_pass(map_keys(rset), tmap, rset, None);
        if al_truthy(&(tail(r))) {
            xa_air_l_rcc_ret_fix(tmap, head(r), al_wrap((iters - 1)))
        } else {
            head(r)
        }
    }
}

/// Parameter representation list of a live candidate: "f64" where its `f64` guard is proven at every call site and
/// the body never reassigns the parameter, else "val".
pub fn xa_air_l_rcc_ptys(cg: Val, proofs: Val, rnames: Val, sq: Val, acc: Val) -> Val {
    if cg.is_none() {
        reverse(acc)
    } else {
        let ok = if (head(cg) == "f64") {
            if pairp(proofs) {
                if al_truthy(&(head(proofs))) {
                    (
                        pairp(rnames) &&
                        (stringp(head(rnames)) && (!((!sq.is_none()) && al_truthy(&(xa_sb_has_p(head(rnames), sq))))))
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
        xa_air_l_rcc_ptys(tail(cg), (if pairp(proofs) { tail(proofs) } else { None }), (if pairp(rnames) { tail(rnames) } else { None }), sq, cons((if al_truthy(&(ok)) { "f64" } else { "val" }), acc))
    }
}

/// True when a representation list holds an "f64".
pub fn xa_air_l_rcc_any_f64_p(ptys: Val) -> Val {
    if ptys.is_none() {
        None
    } else if (head(ptys) == "f64") {
        true
    } else {
        xa_air_l_rcc_any_f64_p(tail(ptys))
    }
}

/// Raw `f64` parameter budget of the target: the FP argument registers every raw position must fit in, since raw
/// values never travel in the GC-scanned TC extra-argument area (xmm0..xmm5 on Windows x64, xmm0..xmm7 on x86-64
/// SysV, d0..d7 on AArch64; wasm32 passes every parameter natively). GPR (`val`) positions past the register limit
/// still use that area, so the total parameter count is not limited.
pub fn xa_air_l_rcc_fp_cap(cmod: Val) -> Val {
    if al_truthy(&(xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod)))) {
        6
    } else {
        8
    }
}

/// Keeps the first `k` raw "f64" positions of a representation list and demotes the later ones to "val".
pub fn xa_air_l_rcc_cap_ptys(ptys: Val, k: Val, acc: Val) -> Val {
    if ptys.is_none() {
        reverse(acc)
    } else if (head(ptys) == "f64") {
        xa_air_l_rcc_cap_ptys(tail(ptys), al_wrap((k - 1)), cons((if (k > 0) { "f64" } else { "val" }), acc))
    } else {
        xa_air_l_rcc_cap_ptys(tail(ptys), k, cons(head(ptys), acc))
    }
}

/// Applies xa-air-l-rcc-cap-ptys to every entry of a ptys map, dropping entries left with no raw position.
pub fn xa_air_l_rcc_cap_map(ks: Val, pm: Val, k: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let np = xa_air_l_rcc_cap_ptys(xa_sb_get_val(head(ks), pm), k, None);
        xa_air_l_rcc_cap_map(tail(ks), pm, k, (if al_truthy(&(xa_air_l_rcc_any_f64_p(np))) { xa_sb_put(head(ks), np, acc) } else { acc }))
    }
}

/// First pass over the original definitions: parameter representations of live candidates (any parameter count; the
/// FP register budget is applied afterwards by xa-air-l-rcc-cap-map), and the raw-return seed set (single `f64`
/// return guard, one result, a body the lowering supports). Returns `(ptys-map . rset)`.
pub fn xa_air_l_rcc_seed(defs: Val, ctx: Val, pm: Val, rset: Val) -> Val {
    if defs.is_none() {
        cons(pm, rset)
    } else {
        let d = head(defs);
        let nm = nth(0, d);
        let live = if stringp(nm) {
            if al_truthy(&(xa_sb_has_p(nm, ctx[0]))) {
                (!(al_truthy(&(xa_sb_has_p(nm, ctx[3])))))
            } else {
                None
            }
        } else {
            None
        };
        let gs = (if al_truthy(&(live)) { xa_air_l_cw_guards(d) } else { None });
        let ptys = if (al_truthy(&(live)) && al_truthy(&(xa_air_l_rcc_any_f64_p(gs)))) {
            xa_air_l_rcc_ptys(gs, xa_sb_get_val(nm, ctx[2]), nth(9, d), xa_air_l_scan_setq_names(nth(4, d)), None)
        } else {
            None
        };
        let rg = nth(7, d);
        let rraw = if al_truthy(&(live)) {
            (
                (nth(2, d) == 1) &&
                (
                    pairp(rg) &&
                    (
                        tail(rg).is_none() &&
                        (
                            (head(rg) == "f64") &&
                            (
                                (!(al_truthy(&(xa_air_l_dual_noraw_p(nm, ctx))))) &&
                                (!(al_truthy(&(xa_air_l_rcc_body_bad_p(nth(4, d))))))
                            )
                        )
                    )
                )
            )
        } else {
            None
        };
        xa_air_l_rcc_seed(tail(defs), ctx, if ((!ptys.is_none()) && al_truthy(&(xa_air_l_rcc_any_f64_p(ptys)))) {
            xa_sb_put(nm, ptys, pm)
        } else {
            pm
        }, (if al_truthy(&(rraw)) { xa_sb_put(nm, true, rset) } else { rset }))
    }
}

/// Canonical builtin name of a call head (`__xa_b_` alias prefix stripped), or nil when the head is not a symbol.
pub fn xa_air_l_rcc_head(e: Val) -> Val {
    if (pairp(e) && symbolp(head(e))) {
        xa_bi_name(symbol_to_string(head(e)))
    } else {
        None
    }
}

/// Arity of an f64 builtin H->L lowering consumes unboxed: ternary fused ops, binary arithmetic/comparison, or unary
/// (`f64sqrt`, `f64->str`, and the conversions `f64->int`, `int` and `f64->bits`), else 0 (user functions shadow
/// builtins).
pub fn xa_air_l_rcc_f64_op_class(hn: Val, fn_sigs: Val) -> Val {
    if al_truthy(&(xa_sb_has_p(hn, fn_sigs))) {
        0
    } else if ((hn == "f64-fma") || (hn == "f32-fma")) {
        3
    } else if ((hn == "f64+") ||
        (hn == "f64-") ||
        (hn == "f64*") ||
        (hn == "f64/") ||
        (hn == "f64<") ||
        (hn == "f64>") ||
        (hn == "f64=")) {
        2
    } else if ((hn == "f64sqrt") ||
        (hn == "f64-floor") ||
        (hn == "f64-ceil") ||
        (hn == "f64-trunc") ||
        (hn == "f64->str") ||
        (hn == "f64->int") ||
        (hn == "int") ||
        (hn == "f64->bits")) {
        1
    } else {
        0
    }
}

/// True when an expression is statically an f64: a literal, a proven-f64 parameter (`fpar`), an f64 builtin result, or
/// a call to a function with a single `f64` return guard.
pub fn xa_air_l_rcc_known_f64_p(e: Val, fpar: Val, fn_sigs: Val) -> Val {
    if f64p(e) {
        true
    } else if symbolp(e) {
        xa_sb_has_p(symbol_to_string(e), fpar)
    } else {
        let hn = xa_air_l_rcc_head(e);
        if hn.is_none() {
            None
        } else if (hn == "quote") {
            (pairp(tail(e)) && f64p(head(tail(e))))
        } else if al_truthy(&(xa_sb_has_p(hn, fn_sigs))) {
            let rg = nth(3, xa_sb_get_val(hn, fn_sigs));
            (pairp(rg) && (tail(rg).is_none() && (head(rg) == "f64")))
        } else {
            (
                (hn == "f64-fma") ||
                (
                    (hn == "f32-fma") ||
                    (
                        (hn == "f64+") ||
                        (
                            (hn == "f64-") ||
                            (
                                (hn == "f64*") ||
                                (
                                    (hn == "f64/") ||
                                    (
                                        (hn == "f64sqrt") ||
                                        (
                                            (hn == "f64-floor") ||
                                            (
                                                (hn == "f64-ceil") ||
                                                (
                                                    (hn == "f64-trunc") ||
                                                    (
                                                        (hn == "f64") ||
                                                        (
                                                            (hn == "f64-vec-ref") ||
                                                            (
                                                                (hn == "f32-vec-ref") ||
                                                                (
                                                                    (hn == "f64-vec-dot") ||
                                                                    (
                                                                        (hn == "ffi-read-f64") ||
                                                                        (
                                                                            (hn == "ffi-read-f32") ||
                                                                            (
                                                                                (hn == "ffi-f64-dot-ptr") ||
                                                                                (
                                                                                    (hn == "f32-vec-dot") ||
                                                                                    ((hn == "f32-vec-dot-at") || ((hn == "ext-bytes-f32-dot-at") || (hn == "ext-bytes-f32-l2-at")))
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
    }
}

/// Push each form of a body under lexical shadow map `shad`: the last with context `ctx`, the others with 'none.
pub fn xa_air_l_rcc_push_body(forms: Val, ctx: Val, shad: Val, stk: Val) -> Val {
    if (!pairp(forms)) {
        stk
    } else if (!pairp(tail(forms))) {
        cons(cons(head(forms), cons(ctx, shad)), stk)
    } else {
        xa_air_l_rcc_push_body(tail(forms), ctx, shad, cons(cons(head(forms), cons(sym("none"), shad)), stk))
    }
}

/// Push every element of a (possibly improper) list with context 'none under `shad`.
pub fn xa_air_l_rcc_push_none(xs: Val, shad: Val, stk: Val) -> Val {
    if pairp(xs) {
        xa_air_l_rcc_push_none(tail(xs), shad, cons(cons(head(xs), cons(sym("none"), shad)), stk))
    } else {
        stk
    }
}

/// Push the bodies of `cond` clauses (tests 'none, bodies per `xa-air-l-rcc-push-body`), or of `case` clauses when
/// `case-p` (keys are data), under `shad`.
pub fn xa_air_l_rcc_push_clauses_ctx(cls: Val, ctx: Val, case_p: Val, shad: Val, stk: Val) -> Val {
    if (!pairp(cls)) {
        stk
    } else if (!pairp(head(cls))) {
        xa_air_l_rcc_push_clauses_ctx(tail(cls), ctx, case_p, shad, stk)
    } else {
        let c = head(cls);
        let s1 = (if al_truthy(&(case_p)) { stk } else { cons(cons(head(c), cons(sym("none"), shad)), stk) });
        xa_air_l_rcc_push_clauses_ctx(tail(cls), ctx, case_p, shad, xa_air_l_rcc_push_body(tail(c), ctx, shad, s1))
    }
}

/// True when every value `stk` can produce is statically an f64: the arms of `if`/`cond` and the last form of a
/// `let`/`let*`/`progn` are followed (worklist walk), each leaf passing `xa-air-l-rcc-known-f64-p`.
pub fn xa_air_l_rcc_known_f64_tails_p(stk: Val, fpar: Val, fn_sigs: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let e = head(stk);
        let hn0 = (if (pairp(e) && symbolp(head(e))) { symbol_to_string(head(e)) } else { "" });
        if ((hn0 == "if") && pairp(tail(e)) && pairp(tail(tail(e))) && pairp(tail(tail(tail(e))))) {
            xa_air_l_rcc_known_f64_tails_p(cons(nth(2, e), cons(nth(3, e), tail(stk))), fpar, fn_sigs)
        } else if (hn0 == "cond") {
            xa_air_l_rcc_known_f64_tails_p(xa_air_l_rcc_cond_tails(tail(e), tail(stk)), fpar, fn_sigs)
        } else if (((hn0 == "let") || (hn0 == "let*")) && pairp(tail(e)) && pairp(tail(tail(e)))) {
            xa_air_l_rcc_known_f64_tails_p(xa_air_l_rcc_push_last(tail(tail(e)), tail(stk)), fpar, fn_sigs)
        } else if al_truthy(&(xa_air_l_rcc_known_f64_p(e, fpar, fn_sigs))) {
            xa_air_l_rcc_known_f64_tails_p(tail(stk), fpar, fn_sigs)
        } else {
            None
        }
    }
}

/// The last body form of every `cond` clause pushed onto `stk`; a clause without a body or a final clause other than
/// `t`/`else` makes the `cond` able to yield nil, so it pushes nil (never an f64).
pub fn xa_air_l_rcc_cond_tails(cls: Val, stk: Val) -> Val {
    if (!pairp(cls)) {
        cons(None, stk)
    } else if (!(pairp(head(cls)) && pairp(tail(head(cls))))) {
        cons(None, stk)
    } else if (tail(cls).is_none() &&
        symbolp(head(head(cls))) &&
        ((symbol_to_string(head(head(cls))) == "t") || (symbol_to_string(head(head(cls))) == "else"))) {
        xa_air_l_rcc_push_last(tail(head(cls)), stk)
    } else {
        xa_air_l_rcc_cond_tails(tail(cls), xa_air_l_rcc_push_last(tail(head(cls)), stk))
    }
}

/// Push the operands of a binary/unary f64 builtin under `shad`: an operand H->L lowering consumes unboxed gets context
/// 'f64 (a binary operand needs every value of the other operand statically f64, else the cold runtime fallback reads
/// the box), the others 'none.
pub fn xa_air_l_rcc_push_f64_args(args: Val, cls: Val, fpar: Val, fn_sigs: Val, shad: Val, stk: Val) -> Val {
    if ((cls == 2) && pairp(args) && pairp(tail(args)) && tail(tail(args)).is_none()) {
        let a = head(args);
        let b = head(tail(args));
        cons(
            cons(
                b,
                cons(
                    if al_truthy(&(xa_air_l_rcc_known_f64_tails_p(vec![a], fpar, fn_sigs))) {
                        sym("f64")
                    } else {
                        sym("none")
                    },
                    shad
                )
            ),
            cons(
                cons(
                    a,
                    cons(
                        if al_truthy(&(xa_air_l_rcc_known_f64_tails_p(vec![b], fpar, fn_sigs))) {
                            sym("f64")
                        } else {
                            sym("none")
                        },
                        shad
                    )
                ),
                stk
            )
        )
    } else if ((cls == 3) && (xa_list_len(args) == 3)) {
        xa_air_l_rcc_push_none_ctx(args, sym("f64"), shad, stk)
    } else if ((cls == 1) && pairp(args) && tail(args).is_none()) {
        cons(cons(head(args), cons(sym("f64"), shad)), stk)
    } else {
        xa_air_l_rcc_push_none(args, shad, stk)
    }
}

/// Push the arguments of a raw-convention call under `shad`: one at a raw-`f64` position gets context 'f64 (the caller
/// unboxes it), the others 'none.
pub fn xa_air_l_rcc_push_call_args(args: Val, ptys: Val, shad: Val, stk: Val) -> Val {
    if (!pairp(args)) {
        stk
    } else {
        xa_air_l_rcc_push_call_args(tail(args), (if pairp(ptys) { tail(ptys) } else { None }), shad, cons(
            cons(
                head(args),
                cons((if (pairp(ptys) && (head(ptys) == "f64")) { sym("f64") } else { sym("none") }), shad)
            ),
            stk
        ))
    }
}

/// Extends `shad` with every binder name introduced by `bs`, marking any rebinding of parameter `p` as `'rebound`.
// local
fn xa_air_l_rcc_bind_shad(bs: Val, p: Val, shad: Val) -> Val {
    if (!pairp(bs)) {
        let n = xa_air_l_dual_binder_name(bs);
        if stringp(n) {
            xa_sb_put(n, (if (n == p) { sym("rebound") } else { true }), shad)
        } else {
            shad
        }
    } else {
        let n = xa_air_l_dual_binder_name(head(bs));
        xa_air_l_rcc_bind_shad(tail(bs), p, if stringp(n) {
            xa_sb_put(n, (if (n == p) { sym("rebound") } else { true }), shad)
        } else {
            shad
        })
    }
}

/// Pushes `let`/`let*` binding initializers (sequentially updating `shad` when `star`) and body forms onto `stk`.
// local
fn xa_air_l_rcc_push_let(bs: Val, star: Val, body: Val, tl: Val, p: Val, shad: Val, oshad: Val, stk: Val) -> Val {
    if (!pairp(bs)) {
        xa_air_l_rcc_push_body(body, tl, shad, stk)
    } else {
        let b = head(bs);
        let isch = (if al_truthy(&(star)) { shad } else { oshad });
        let s1 = (if (pairp(b) && pairp(tail(b))) { xa_air_l_rcc_push_none(tail(b), isch, stk) } else { stk });
        let n = xa_air_l_dual_binder_name(b);
        let nshad = if stringp(n) {
            xa_sb_put(n, (if (n == p) { sym("rebound") } else { true }), shad)
        } else {
            shad
        };
        xa_air_l_rcc_push_let(tail(bs), star, body, tl, p, nshad, oshad, s1)
    }
}

/// Soundness & profitability check for a raw `f64` parameter `p`: true when every unshadowed occurrence in the body is
/// consumed unboxed (an unshadowed f64 builtin operand, a raw-position argument of an unshadowed raw-convention call in
/// `pm`, an unshadowed packed setter lane, or a tail result of a raw-return function when `rraw`, also through the arms
/// of an `if`/`cond` and the tail of a `let` in such a position), so H->L lowering never re-boxes `p` and preserves `eq`
/// object identity. Worklist items are `(expr ctx . shad)`.
pub fn xa_air_l_rcc_uses_ok_p(stk: Val, p: Val, rraw: Val, fpar: Val, pm: Val, fn_sigs: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let it = head(stk);
        let e = head(it);
        let tl = head(tail(it));
        let shad = tail(tail(it));
        let rem = tail(stk);
        if symbolp(e) {
            if ((symbol_to_string(e) == p) &&
                (!(al_eq(xa_sb_get_val(p, shad), sym("rebound")))) &&
                (!(al_eq(tl, sym("f64")))) &&
                (!(al_truthy(&(rraw)) && al_eq(tl, sym("tail"))))) {
                None
            } else {
                xa_air_l_rcc_uses_ok_p(rem, p, rraw, fpar, pm, fn_sigs)
            }
        } else if (!pairp(e)) {
            xa_air_l_rcc_uses_ok_p(rem, p, rraw, fpar, pm, fn_sigs)
        } else if (!symbolp(head(e))) {
            xa_air_l_rcc_uses_ok_p(xa_air_l_rcc_push_none(e, shad, rem), p, rraw, fpar, pm, fn_sigs)
        } else {
            let hn0 = symbol_to_string(head(e));
            let hn = xa_bi_name(hn0);
            let args = tail(e);
            let shd = xa_sb_has_p(hn0, shad);
            let cls = (if al_truthy(&(shd)) { 0 } else { xa_air_l_rcc_f64_op_class(hn, fn_sigs) });
            xa_air_l_rcc_uses_ok_p((if ((hn0 == "quote") || (hn0 == "__xa_vec_lit")) { rem } else { (if (hn0 == "if") { if pairp(args) {
                cons(
                    cons(head(args), cons(sym("none"), shad)),
                    xa_air_l_rcc_push_none_ctx(tail(args), tl, shad, rem)
                )
            } else {
                rem
            } } else { (if (hn0 == "cond") { xa_air_l_rcc_push_clauses_ctx(args, tl, None, shad, rem) } else { (if (hn0 == "case") { if pairp(args) {
                cons(
                    cons(head(args), cons(sym("none"), shad)),
                    xa_air_l_rcc_push_clauses_ctx(tail(args), tl, true, shad, rem)
                )
            } else {
                rem
            } } else { (if ((hn0 == "let") || (hn0 == "let*")) { if pairp(args) {
                xa_air_l_rcc_push_let(head(args), (hn0 == "let*"), tail(args), tl, p, shad, shad, rem)
            } else {
                rem
            } } else { (if ((hn0 == "bind") || (hn0 == "mv-let")) { if (pairp(args) && pairp(tail(args))) {
                cons(
                    cons(nth(1, args), cons(sym("none"), shad)),
                    xa_air_l_rcc_push_body(tail(tail(args)), tl, xa_air_l_rcc_bind_shad(head(args), p, shad), rem)
                )
            } else {
                rem
            } } else { (if (hn0 == "progn") { xa_air_l_rcc_push_body(args, tl, shad, rem) } else { (if ((hn0 == "and") || (hn0 == "or")) { xa_air_l_rcc_push_body(args, (if al_eq(tl, sym("f64")) { sym("none") } else { tl }), shad, rem) } else { (if (hn0 == "lambda") { if pairp(args) {
                {
                    let lbody = if (pairp(tail(args)) && symbolp(nth(1, args)) && (symbol_to_string(nth(1, args)) == "->")) {
                        tail(tail(tail(args)))
                    } else {
                        tail(args)
                    };
                    xa_air_l_rcc_push_none(lbody, xa_air_l_rcc_bind_shad(head(args), p, shad), rem)
                }
            } else {
                rem
            } } else { (if (cls > 0) { xa_air_l_rcc_push_f64_args(args, cls, fpar, fn_sigs, shad, rem) } else { (if ((!al_truthy(&(shd))) && al_truthy(&(xa_air_l_rcc_fset_p(hn, args, fn_sigs)))) { xa_air_l_rcc_push_set_args(args, shad, rem) } else { (if ((!al_truthy(&(shd))) && al_truthy(&(xa_sb_has_p(hn0, pm)))) { xa_air_l_rcc_push_call_args(args, xa_sb_get_val(hn0, pm), shad, rem) } else { xa_air_l_rcc_push_none(args, shad, rem) }) }) }) }) }) }) }) }) }) }) }) }), p, rraw, fpar, pm, fn_sigs)
        }
    }
}

/// True for a 3-argument `f64-vec-set` / `f32-vec-set` builtin call, whose lane value H->L lowering stores unboxed
/// (the packed setter's cold path re-boxes it), so a raw `f64` parameter in that position needs no box.
pub fn xa_air_l_rcc_fset_p(hn: Val, args: Val, fn_sigs: Val) -> Val {
    (
        (
            (hn == "f64-vec-set") ||
            ((hn == "f32-vec-set") || ((hn == "ffi-write-f64") || (hn == "ffi-write-f32")))
        ) &&
        (
            (!(al_truthy(&(xa_sb_has_p(hn, fn_sigs))))) &&
            (
                pairp(args) &&
                (pairp(tail(args)) && (pairp(tail(tail(args))) && tail(tail(tail(args))).is_none()))
            )
        )
    )
}

/// Push the operands of a packed f64/f32 setter under `shad`: the vector and index with context 'none, the lane value 'f64.
pub fn xa_air_l_rcc_push_set_args(args: Val, shad: Val, stk: Val) -> Val {
    cons(
        cons(nth(2, args), cons(sym("f64"), shad)),
        cons(
            cons(head(args), cons(sym("none"), shad)),
            cons(cons(nth(1, args), cons(sym("none"), shad)), stk)
        )
    )
}

/// Push every element of a list with context `ctx` under `shad` (the branches of an `if`).
pub fn xa_air_l_rcc_push_none_ctx(xs: Val, ctx: Val, shad: Val, stk: Val) -> Val {
    if pairp(xs) {
        xa_air_l_rcc_push_none_ctx(tail(xs), ctx, shad, cons(cons(head(xs), cons(ctx, shad)), stk))
    } else {
        stk
    }
}

/// Proven-f64 parameter names of a function: the source names at the `f64` positions of `ptys`.
pub fn xa_air_l_rcc_fpar(names: Val, ptys: Val, acc: Val) -> Val {
    if (names.is_none() || ptys.is_none()) {
        acc
    } else {
        xa_air_l_rcc_fpar(tail(names), tail(ptys), if ((head(ptys) == "f64") && stringp(head(names))) {
            xa_sb_put(head(names), true, acc)
        } else {
            acc
        })
    }
}

/// Re-check each raw position of one function's representation list under parameter shadow map `shad0`; returns the new list.
pub fn xa_air_l_rcc_recheck(names: Val, ptys: Val, body: Val, rraw: Val, fpar: Val, pm: Val, fn_sigs: Val, shad0: Val, acc: Val) -> Val {
    if ptys.is_none() {
        reverse(acc)
    } else {
        let ok = if (!(head(ptys) == "f64")) {
            true
        } else {
            xa_air_l_rcc_uses_ok_p(xa_air_l_rcc_push_body(body, sym("tail"), shad0, None), head(names), rraw, fpar, pm, fn_sigs)
        };
        xa_air_l_rcc_recheck(tail(names), tail(ptys), body, rraw, fpar, pm, fn_sigs, shad0, cons((if al_truthy(&(ok)) { head(ptys) } else { "val" }), acc))
    }
}

/// One pass of the raw-parameter profitability fixpoint over `defs`; returns `(pm . changed)`.
pub fn xa_air_l_rcc_param_pass(defs: Val, pm0: Val, pm: Val, rset: Val, fpars: Val, fn_sigs: Val, changed: Val) -> Val {
    if defs.is_none() {
        cons(pm, changed)
    } else {
        let d = head(defs);
        let nm = nth(0, d);
        let ptys = (if stringp(nm) { xa_sb_get_val(nm, pm) } else { None });
        if ptys.is_none() {
            xa_air_l_rcc_param_pass(tail(defs), pm0, pm, rset, fpars, fn_sigs, changed)
        } else {
            let np = xa_air_l_rcc_recheck(nth(9, d), ptys, nth(4, d), xa_sb_has_p(nm, rset), xa_sb_get_val(nm, fpars), pm, fn_sigs, xa_air_l_dual_bind_names(nth(9, d), HashMap::new()), None);
            let same = (np == ptys);
            xa_air_l_rcc_param_pass(tail(defs), pm0, (if al_truthy(&(same)) { pm } else { (if al_truthy(&(xa_air_l_rcc_any_f64_p(np))) { xa_sb_put(nm, np, pm) } else { map_del(pm, nm) }) }), rset, fpars, fn_sigs, (if al_truthy(&(changed)) { changed } else { (!al_truthy(&(same))) }))
        }
    }
}

/// Greatest fixpoint of raw parameter positions (bounded; on exhaustion no parameter is raw).
pub fn xa_air_l_rcc_param_fix(defs: Val, pm: Val, rset: Val, fpars: Val, fn_sigs: Val, iters: Val) -> Val {
    if (pm.len() == 0) {
        pm
    } else if (iters <= 0) {
        HashMap::new()
    } else {
        let r = xa_air_l_rcc_param_pass(defs, pm, pm, rset, fpars, fn_sigs, None);
        if al_truthy(&(tail(r))) {
            xa_air_l_rcc_param_fix(defs, head(r), rset, fpars, fn_sigs, al_wrap((iters - 1)))
        } else {
            head(r)
        }
    }
}

/// Statically-f64 name sets of every function in `pm`: its proven-f64 parameters plus the let-bound names
/// xa-air-l-rcc-let-fpar finds through select chains up to 32 locals deep (a 4-way heap sift-down tournament is 6 deep).
pub fn xa_air_l_rcc_fpars(defs: Val, pm: Val, fn_sigs: Val, acc: Val) -> Val {
    if defs.is_none() {
        acc
    } else {
        let d = head(defs);
        let nm = nth(0, d);
        let ptys = (if stringp(nm) { xa_sb_get_val(nm, pm) } else { None });
        xa_air_l_rcc_fpars(tail(defs), pm, fn_sigs, if ptys.is_none() {
            acc
        } else {
            xa_sb_put(
                nm,
                xa_air_l_rcc_let_fpar(nth(4, d), xa_air_l_rcc_fpar(nth(9, d), ptys, HashMap::new()), fn_sigs, 32),
                acc
            )
        })
    }
}

/// `fpar` plus the `let` / `let*` names of `body` every binding of which is statically an f64 (an f64 builtin result, a
/// name already in the set, or an `if` / `cond` / `let` all of whose tails are), so a binary f64 operand paired with
/// such a local counts as an unboxed use. A bounded fixpoint follows chains of such locals one link per pass, stopping at
/// a pass that adds nothing; a name bound anywhere to something else stays out. Only profitability depends on it.
pub fn xa_air_l_rcc_let_fpar(body: Val, fpar: Val, fn_sigs: Val, iters: i64) -> Val {
    let r = xa_air_l_rcc_let_scan(vec![body], fpar, fn_sigs, HashMap::new(), HashMap::new());
    let nf = xa_air_l_rcc_let_merge(map_keys(head(r)), tail(r), fpar);
    if ((iters <= 0) || (nf.len() == fpar.len())) {
        nf
    } else {
        xa_air_l_rcc_let_fpar(body, nf, fn_sigs, al_wrap((iters - 1)))
    }
}

/// Adds the names of `ks` absent from `bad` to `fpar`.
pub fn xa_air_l_rcc_let_merge(ks: Val, bad: Val, fpar: Val) -> Val {
    if ks.is_none() {
        fpar
    } else if al_truthy(&(xa_sb_has_p(head(ks), bad))) {
        xa_air_l_rcc_let_merge(tail(ks), bad, fpar)
    } else {
        xa_air_l_rcc_let_merge(tail(ks), bad, xa_sb_put(head(ks), true, fpar))
    }
}

/// Worklist walk over expressions `stk` classifying every `let` / `let*` binding name as statically f64 (`good`) or
/// not (`bad`); returns `(good . bad)`.
pub fn xa_air_l_rcc_let_scan(stk: Val, fpar: Val, fn_sigs: Val, good: Val, bad: Val) -> Val {
    if stk.is_none() {
        cons(good, bad)
    } else {
        let e = head(stk);
        let hn = (if (pairp(e) && symbolp(head(e))) { symbol_to_string(head(e)) } else { "" });
        if (!pairp(e)) {
            xa_air_l_rcc_let_scan(tail(stk), fpar, fn_sigs, good, bad)
        } else if ((hn == "quote") || (hn == "__xa_vec_lit")) {
            xa_air_l_rcc_let_scan(tail(stk), fpar, fn_sigs, good, bad)
        } else if (((hn == "let") || (hn == "let*")) &&
            pairp(tail(e)) &&
            al_truthy(&(xa_air_proper_list_p(head(tail(e)))))) {
            let r = xa_air_l_rcc_let_binds(head(tail(e)), fpar, fn_sigs, good, bad, tail(tail(e)), tail(stk));
            xa_air_l_rcc_let_scan(nth(2, r), fpar, fn_sigs, nth(0, r), nth(1, r))
        } else {
            xa_air_l_rcc_let_scan(xa_air_l_rcc_push_all(e, tail(stk)), fpar, fn_sigs, good, bad)
        }
    }
}

/// Classifies the bindings `bs` of one `let` (see xa-air-l-rcc-let-scan), pushing their inits and the body forms `body`
/// onto `stk`; returns `(good bad stk)`.
pub fn xa_air_l_rcc_let_binds(bs: Val, fpar: Val, fn_sigs: Val, good: Val, bad: Val, body: Val, stk: Val) -> Val {
    if (!pairp(bs)) {
        vec![good, bad, xa_air_l_rcc_push_all(body, stk)]
    } else {
        let b = head(bs);
        let v = (if symbolp(b) { b } else { (if (pairp(b) && pairp(head(b))) { head(head(b)) } else { (if pairp(b) { head(b) } else { None }) }) });
        let nm = (if symbolp(v) { symbol_to_string(v) } else { None });
        let init = (if (pairp(b) && pairp(tail(b))) { head(tail(b)) } else { None });
        let ok = if (!nm.is_none()) {
            if pairp(b) {
                (if pairp(tail(b)) { xa_air_l_rcc_known_f64_tails_p(vec![init], fpar, fn_sigs) } else { None })
            } else {
                None
            }
        } else {
            None
        };
        xa_air_l_rcc_let_binds(tail(bs), fpar, fn_sigs, (if (al_truthy(&(ok)) && (!nm.is_none())) { xa_sb_put(nm, true, good) } else { good }), (if ((!al_truthy(&(ok))) && (!nm.is_none())) { xa_sb_put(nm, true, bad) } else { bad }), body, (if pairp(b) { xa_air_l_rcc_push_all(tail(b), stk) } else { stk }))
    }
}

/// Pushes every element of a (possibly improper) list onto `stk`.
pub fn xa_air_l_rcc_push_all(xs: Val, stk: Val) -> Val {
    if pairp(xs) {
        xa_air_l_rcc_push_all(tail(xs), cons(head(xs), stk))
    } else {
        stk
    }
}

/// Choose the unboxed-f64 representations (original definitions `defs`, final closed-world context `ctx`, at most
/// `fcap` raw parameters per function) and return the updated signature table.
pub fn xa_air_l_rcc_apply(defs: Val, ctx: Val, fcap: Val, fn_sigs: Val) -> Val {
    let sr = xa_air_l_rcc_seed(defs, ctx, HashMap::new(), HashMap::new());
    let pmu = head(sr);
    let pm0 = xa_air_l_rcc_cap_map(map_keys(pmu), pmu, fcap, HashMap::new());
    let rset0 = tail(sr);
    let rset = if (rset0.len() == 0) {
        rset0
    } else {
        xa_air_l_rcc_ret_fix(xa_air_l_rcc_tail_map(defs, rset0, xa_air_l_dual_skip(ctx), HashMap::new()), rset0, al_wrap((rset0.len() + 2)))
    };
    let pm = if (pm0.len() == 0) {
        pm0
    } else {
        {
            let pdefs = xa_air_l_rcc_filter_defs(defs, pmu, None);
            xa_air_l_rcc_param_fix(pdefs, pm0, rset, xa_air_l_rcc_fpars(pdefs, pmu, fn_sigs, HashMap::new()), fn_sigs, al_wrap((pm0.len() + 8)))
        }
    };
    let names = xa_air_l_rcc_union(map_keys(pm), rset);
    if names.is_none() {
        fn_sigs
    } else {
        xa_air_l_rcc_attach_direct(names, pm, rset, fn_sigs)
    }
}

/// Names of `xs` plus the keys of `m` not already in `xs`.
pub fn xa_air_l_rcc_union(xs: Val, m: Val) -> Val {
    xa_air_l_rcc_union_loop(map_keys(m), xa_air_l_rcc_name_set(xs, HashMap::new()), xs)
}

/// Set of names.
pub fn xa_air_l_rcc_name_set(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_air_l_rcc_name_set(tail(xs), xa_sb_put(head(xs), true, acc))
    }
}

/// Append the names not in `seen`.
pub fn xa_air_l_rcc_union_loop(ks: Val, seen: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else if al_truthy(&(xa_sb_has_p(head(ks), seen))) {
        xa_air_l_rcc_union_loop(tail(ks), seen, acc)
    } else {
        xa_air_l_rcc_union_loop(tail(ks), xa_sb_put(head(ks), true, seen), cons(head(ks), acc))
    }
}

/// The `(ptys . rty)` representation of function `nm` in `fn-sigs`, or nil for the boxed convention.
pub fn xa_air_l_rcc_of(nm: Val, fn_sigs: Val) -> Val {
    let sig = (if stringp(nm) { xa_sb_get_val(nm, fn_sigs) } else { None });
    if (pairp(sig) && (xa_list_len(sig) > 5)) {
        nth(5, sig)
    } else {
        None
    }
}

/// True when at least one non-entry definition carries a single-value return guard eligible for return-guard elision.
pub fn xa_air_l_cw_any_retguard_p(defs: Val, tfn: Val) -> Val {
    if defs.is_none() {
        None
    } else if al_truthy(&({
        let d = head(defs);
        (
            (nth(5, d)).is_none() &&
            (
                (!(nth(0, d) == tfn)) &&
                ((nth(2, d) == 1) && (pairp(nth(7, d)) && (tail(nth(7, d))).is_none()))
            )
        )
    })) {
        true
    } else {
        xa_air_l_cw_any_retguard_p(tail(defs), tfn)
    }
}

/// Closed-world guard elision and dual entries over resolved `(fn-sigs defs)`: off under `--trace` and `--no-typecheck`.
pub fn xa_air_l_cw_apply(sd: Val, cmod: Val, tfn: Val) -> Val {
    let fn_sigs = if al_truthy(&(xa_tgt_wasm_p(xa_cmod_target_desc(cmod)))) {
        xa_sb_put(" ?wasm", true, nth(0, sd))
    } else {
        nth(0, sd)
    };
    let defs = nth(1, sd);
    if ((!xa_cmod_trace_fn(cmod).is_none()) || al_truthy(&(xa_cmod_no_typecheck_p(cmod)))) {
        vec![fn_sigs, xa_vlin_sv_strip_defs(defs, cmod)]
    } else {
        let locals = xa_cmod_xcmlocals(cmod);
        let exports = xa_air_l_cw_export_set(xa_cmod_xcmexports(cmod), HashMap::new());
        let cands0 = xa_air_l_cw_cands(defs, locals, exports, tfn, HashMap::new());
        let dset = if al_truthy(&(xa_air_l_dual_on_p(cmod))) {
            xa_air_l_dual_cands(defs, locals, exports, fn_sigs, cmod, tfn, cands0, HashMap::new())
        } else {
            HashMap::new()
        };
        let cands = xa_air_l_dual_merge(map_keys(dset), dset, cands0);
        if ((cands.len() == 0) && (!(al_truthy(&(xa_air_l_cw_any_retguard_p(defs, tfn)))))) {
            vec![fn_sigs, xa_vlin_sv_strip_defs(defs, cmod)]
        } else {
            let sqs = xa_air_l_cw_setq_sets(defs, None);
            let sr = xa_air_l_cwh_solve_fast(
                defs,
                sqs,
                cands,
                fn_sigs,
                xa_cwh_elig(defs, locals, exports, tfn, HashMap::new())
            );
            let res = if (dset.len() > 0) {
                xa_air_l_dual_finish(defs, sqs, sr, dset, fn_sigs, cmod, tfn)
            } else {
                vec![
                    xa_air_l_rcc_apply(defs, head(sr), xa_air_l_rcc_fp_cap(cmod), fn_sigs),
                    xa_cwh_apply_defs(
                        xa_air_l_cw_rewrite_defs(defs, head(sr), tail(sr), cmod, tfn, None),
                        sqs,
                        head(sr)[10],
                        None
                    )
                ]
            };
            cons(map_put(head(res), 0, xa_air_l_cw_setq_map(defs, sqs, HashMap::new())), tail(res))
        }
    }
}

/// True for a single return guard descriptor the inline accessor can test without trapping: none, or one descriptor
/// `xa-air-l-sacc-gk-ok-p` accepts.
pub fn xa_air_l_sacc_rg_ok_p(rgs: Val) -> Val {
    if rgs.is_none() {
        true
    } else if (!pairp(rgs)) {
        None
    } else if (!tail(rgs).is_none()) {
        None
    } else {
        xa_air_l_sacc_gk_ok_p(head(rgs))
    }
}

/// True for a field guard descriptor that the non-trapping test (`xa-air-l-emit-guard-test-br`) and the trapping guard
/// (`xa-air-l-emit-one-retguard-nonopt`) both lower to the accessor's own return check: an `h.is`-testable kind, `int`
/// or `num`, a boxed or raw struct, an ADT, a `pvec`, a tuple, a typed length-indexed vector, a singleton symbol, or a
/// nullable or union of such descriptors. An untestable kind name stays excluded (the two forms would disagree).
pub fn xa_air_l_sacc_gk_ok_p(gk: Val) -> Val {
    if stringp(gk) {
        al_or(xa_air_l_gk_int_p(gk), || xa_air_l_kind_testable_p(xa_air_l_gk_expand(gk)))
    } else if (!pairp(gk)) {
        None
    } else if al_truthy(&(xa_air_l_gk_or_p(gk))) {
        xa_air_l_sacc_gks_ok_p(tail(gk))
    } else if al_eq(head(gk), sym("opt")) {
        xa_air_l_sacc_gk_ok_p(xa_air_l_gk_opt_inner(gk))
    } else {
        if al_eq(head(gk), sym("struct")) {
            true
        } else {
            if al_eq(head(gk), sym("raw-f64-struct")) {
                true
            } else {
                if al_eq(head(gk), sym("raw-i64-struct")) {
                    true
                } else {
                    if al_eq(head(gk), sym("adt")) {
                        true
                    } else {
                        if al_eq(head(gk), sym("pvec")) {
                            true
                        } else {
                            if al_eq(head(gk), sym("tup")) {
                                true
                            } else {
                                al_or(xa_air_l_gk_tvec_p(gk), || xa_air_l_gk_symlit_p(gk))
                            }
                        }
                    }
                }
            }
        }
    }
}

/// True when every member of a union guard's (proper) member list passes `xa-air-l-sacc-gk-ok-p`.
pub fn xa_air_l_sacc_gks_ok_p(ms: Val) -> Val {
    if ms.is_none() {
        true
    } else if (!pairp(ms)) {
        None
    } else if al_truthy(&(xa_air_l_sacc_gk_ok_p(head(ms)))) {
        xa_air_l_sacc_gks_ok_p(tail(ms))
    } else {
        None
    }
}

/// Field slot `k` when the single-form body `body` of a one-parameter definition is `(vec-ref p k)` on its parameter
/// `p` (the builtin, unshadowed by a definition or the parameter of that name) with a fixnum literal `k`, else nil.
pub fn xa_air_l_sacc_body_slot(params: Val, body: Val, fn_sigs: Val) -> Val {
    if ((!pairp(params)) || (!tail(params).is_none()) || (!pairp(body)) || (!tail(body).is_none())) {
        None
    } else {
        let e = head(body);
        if (al_truthy(&(xa_air_proper_list_p(e))) &&
            (xa_list_len(e) == 3) &&
            symbolp(head(e)) &&
            symbolp(nth(1, e)) &&
            al_eq(nth(1, e), head(params)) &&
            (!(al_eq(head(e), head(params)))) &&
            numberp(nth(2, e)) &&
            (!(f64p(nth(2, e)))) &&
            al_truthy(&(xa_air_l_fixnum_fits(nth(2, e))))) {
            let hn = symbol_to_string(head(e));
            if (((hn == "vec-ref") && (!(al_truthy(&(xa_sb_has_p(hn, fn_sigs)))))) ||
                (al_truthy(&(xa_bi_alias_p(hn))) && (xa_bi_name(hn) == "vec-ref"))) {
                nth(2, e)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Accessor descriptor `(k nf tag rguards)` of scanned definition `d`, or nil when it is not an inlinable boxed struct
/// field accessor (one struct parameter, `(vec-ref p k)` body with `1 <= k <= nf`, one pure return, no raw convention).
pub fn xa_air_l_sacc_entry(d: Val, fn_sigs: Val, cmod: Val) -> Val {
    let fname = nth(0, d);
    let fhit = xa_sb_get(fname, xa_cmod_xcmfuns(cmod));
    let ftypes = head(xa_cmod_typtbl(cmod));
    let thit = (if ftypes.is_none() { None } else { xa_sb_get(fname, ftypes) });
    let sig = xa_sb_get_val(fname, fn_sigs);
    let k = if fhit.is_none() {
        None
    } else {
        xa_air_l_sacc_body_slot(nth(2, tail(fhit)), nth(3, tail(fhit)), fn_sigs)
    };
    let pts = (if thit.is_none() { None } else { head(tail(thit)) });
    let desc = if (pairp(pts) && tail(pts).is_none()) {
        xa_air_l_cmod_struct_ret_guard(head(pts), cmod)
    } else {
        None
    };
    if (numberp(k) &&
        pairp(desc) &&
        al_eq(head(desc), sym("struct")) &&
        (k >= 1) &&
        (k <= nth(1, desc)) &&
        (nth(5, d)).is_none() &&
        (xa_list_len(nth(1, d)) == 1) &&
        (nth(2, d) == 1) &&
        pairp(sig) &&
        (xa_list_len(sig) <= 6) &&
        (nth(1, sig) == 1) &&
        (nth(2, sig) == 0) &&
        (xa_air_l_nth_or_nil(sig, 5)).is_none() &&
        al_truthy(&(xa_air_l_sacc_rg_ok_p(nth(7, d))))) {
        vec![k, nth(1, desc), nth(2, desc), nth(7, d)]
    } else {
        None
    }
}

/// Mark the signature of every inlinable boxed struct field accessor among `defs` with its descriptor.
pub fn xa_air_l_sacc_sigs(defs: Val, fn_sigs: Val, cmod: Val) -> Val {
    if defs.is_none() {
        fn_sigs
    } else {
        let e = xa_air_l_sacc_entry(head(defs), fn_sigs, cmod);
        let nm = nth(0, head(defs));
        let sig = (if e.is_none() { None } else { xa_sb_get_val(nm, fn_sigs) });
        xa_air_l_sacc_sigs(tail(defs), if e.is_none() {
            fn_sigs
        } else {
            xa_sb_put(
                nm,
                vec![
                    nth(0, sig),
                    nth(1, sig),
                    nth(2, sig),
                    nth(3, sig),
                    xa_air_l_nth_or_nil(sig, 4),
                    None,
                    sym("sacc"),
                    e
                ],
                fn_sigs
            )
        }, cmod)
    }
}

/// Add -O2 accessor descriptors to the `(fn-sigs defs)` scan result; unchanged without -O2 or types, and in
/// instrumented builds (`--trace`, `--profile`, `--check-contracts`), which keep every call as written.
pub fn xa_air_l_sacc_apply(sd: Val, cmod: Val) -> Val {
    if ((!al_truthy(&(xa_cmod_o2_p(cmod)))) ||
        xa_cmod_typtbl(cmod).is_none() ||
        (!xa_cmod_trace_fn(cmod).is_none()) ||
        al_truthy(&(xa_cmod_no_typecheck_p(cmod))) ||
        (!xa_cmod_xcmprof(cmod).is_none()) ||
        al_truthy(&(xa_cmod_contracts_p(cmod)))) {
        sd
    } else {
        vec![xa_air_l_sacc_sigs(nth(1, sd), nth(0, sd), cmod), nth(1, sd)]
    }
}

/// Attach the `-O2` inter-procedural length facts (`bcetbl`, see `xa-o2-bce-rel-merge`) to the parameters of each
/// `def-` definition they hold for: `(range 0 MAX-FIXNUM)` on a parameter every call passes a non-negative fixnum,
/// `(len-is K)` on one every call passes exactly `K` elements, and one `(len-class "cI")` per group of parameters
/// every call passes equally long values. The facts reach the entry parameters and their `body_0` copies, and every
/// self call (the back edge into either) is one of the calls the analysis checked, so they hold on every entry.
pub fn xa_air_l_bce_apply(sd: Val, cmod: Val) -> Val {
    let bt = (if al_truthy(&(xa_cmod_o2_p(cmod))) { xa_lintbl_bce(xa_cmod_lintbl(cmod)) } else { None });
    if bt.is_none() {
        sd
    } else {
        vec![nth(0, sd), xa_air_l_bce_defs(nth(1, sd), bt, None)]
    }
}

/// Rebuild every definition record that has a `bcetbl` entry.
pub fn xa_air_l_bce_defs(defs: Val, bt: Val, acc: Val) -> Val {
    if defs.is_none() {
        reverse(acc)
    } else {
        let d = head(defs);
        let ent = (if (pairp(d) && stringp(nth(0, d))) { xa_sb_get_val(nth(0, d), bt) } else { None });
        xa_air_l_bce_defs(tail(defs), bt, cons((if pairp(ent) { xa_air_l_bce_def(d, ent) } else { d }), acc))
    }
}

/// One definition record with its parameter specs (slot 1) extended by entry `(ge0s lelens eqls lenks)`.
pub fn xa_air_l_bce_def(d: Val, ent: Val) -> Val {
    let groups = xa_air_l_bce_classes(nth(2, ent), None);
    cons(
        nth(0, d),
        cons(xa_air_l_bce_params(nth(1, d), nth(0, ent), nth(3, ent), groups, None), tail(tail(d)))
    )
}

/// Group the parameter names linked by equal-length pairs `prs` into disjoint, transitively closed classes.
pub fn xa_air_l_bce_classes(prs: Val, groups: Val) -> Val {
    if prs.is_none() {
        groups
    } else {
        xa_air_l_bce_classes(tail(prs), xa_air_l_bce_link(head(head(prs)), tail(head(prs)), groups))
    }
}

/// Merge the classes of names `a` and `b`.
pub fn xa_air_l_bce_link(a: Val, b: Val, groups: Val) -> Val {
    let ga = xa_air_l_bce_group_of(a, groups);
    let gb = xa_air_l_bce_group_of(b, groups);
    if ((!ga.is_none()) && (ga == gb)) {
        groups
    } else {
        cons(
            xa_air_h2l_bce_union(
                (if ga.is_none() { vec![a] } else { ga }),
                (if gb.is_none() { vec![b] } else { gb })
            ),
            xa_air_l_bce_drop_groups(groups, ga, gb, None)
        )
    }
}

/// The class containing `nm`, else nil.
pub fn xa_air_l_bce_group_of(nm: Val, groups: Val) -> Val {
    if groups.is_none() {
        None
    } else if al_truthy(&(xa_air_h2l_bce_mem_p(nm, head(groups)))) {
        head(groups)
    } else {
        xa_air_l_bce_group_of(nm, tail(groups))
    }
}

/// `groups` without classes `ga` and `gb`.
pub fn xa_air_l_bce_drop_groups(groups: Val, ga: Val, gb: Val, acc: Val) -> Val {
    if groups.is_none() {
        reverse(acc)
    } else if ((head(groups) == ga) || (head(groups) == gb)) {
        xa_air_l_bce_drop_groups(tail(groups), ga, gb, acc)
    } else {
        xa_air_l_bce_drop_groups(tail(groups), ga, gb, cons(head(groups), acc))
    }
}

/// Index of the class containing `nm` in `groups`, else nil.
pub fn xa_air_l_bce_group_idx(nm: Val, groups: Val, i: Val) -> Val {
    if groups.is_none() {
        None
    } else if al_truthy(&(xa_air_h2l_bce_mem_p(nm, head(groups)))) {
        i
    } else {
        xa_air_l_bce_group_idx(nm, tail(groups), al_wrap((i + 1)))
    }
}

/// Value paired with name `nm` in an association list of `(name . value)` cells, else nil.
pub fn xa_air_l_bce_assoc(nm: Val, al: Val) -> Val {
    if al.is_none() {
        None
    } else if (head(head(al)) == nm) {
        tail(head(al))
    } else {
        xa_air_l_bce_assoc(nm, tail(al))
    }
}

/// Parameter specs `(name type facts)` with the facts of each name added.
pub fn xa_air_l_bce_params(ps: Val, ge0s: Val, lenks: Val, groups: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        let pn = (if pairp(p) { xa_air_ident_str(nth(0, p)) } else { None });
        let f0 = (if (pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) { nth(2, p) } else { None });
        let lk = (if stringp(pn) { xa_air_l_bce_assoc(pn, lenks) } else { None });
        let gi = (if stringp(pn) { xa_air_l_bce_group_idx(pn, groups, 0) } else { None });
        let f1 = if (stringp(pn) && al_truthy(&(xa_air_h2l_bce_mem_p(pn, ge0s)))) {
            cons(vec!["range", 0, 1152921504606846975], f0)
        } else {
            f0
        };
        let f2 = (if numberp(lk) { cons(vec!["len-is", lk], f1) } else { f1 });
        let f3 = (if numberp(gi) { cons(vec!["len-class", concat("c", number_to_string(gi))], f2) } else { f2 });
        xa_air_l_bce_params(tail(ps), ge0s, lenks, groups, cons((if (al_eq(f3, f0) || (!pairp(tail(p)))) { p } else { vec![nth(0, p), nth(1, p), f3] }), acc))
    }
}

/// Extract function definitions and top-level forms from a compiler module (`cmod`), append `xa_main`,
/// and resolve return arities.
pub fn xa_air_l_scan_cmod(cmod0: Val, top_fn: Val, ext_sigs: Val) -> Val {
    let cmod = xa_bor_cmod_with_ext(xa_rec_cmod_add_preds(xa_rstl_lower_cmod(cmod0)));
    let tfn = (if top_fn.is_none() { "xa_main" } else { (if (stringp(top_fn) && (top_fn.len() > 0)) { top_fn } else { {
        let ts = xa_air_ident_str(top_fn);
        if stringp(ts) {
            ts
        } else {
            "xa_main"
        }
    } }) });
    let tt = xa_cmod_typtbl(cmod);
    let ftypes = (if tt.is_none() { None } else { head(tt) });
    let ffi = xa_cmod_ffi(cmod);
    let exts = (if pairp(ffi) { head(ffi) } else { None });
    let sigs_seed = xa_air_l_cmod_add_externs(exts, (if ext_sigs.is_none() { HashMap::new() } else { ext_sigs }));
    let dr = xa_air_l_cmod_scan_defs_loop(xa_cmod_xcmfunord(cmod), xa_cmod_xcmfuns(cmod), cmod, ftypes, xa_cmod_fncaps(cmod), xa_cmod_trace_fn(cmod), sigs_seed, None);
    if al_truthy(&(xa_air_err_p(dr))) {
        dr
    } else {
        let fn_sigs0 = head(tail(dr));
        let defs_rev = tail(tail(dr));
        let tops = xa_cmod_xcmtops(cmod);
        let sr = if tops.is_none() {
            xa_air_ok(xa_air_l_resolve_retcnts(reverse(defs_rev), fn_sigs0))
        } else {
            xa_air_l_scan_top_loop(tops, fn_sigs0, defs_rev, None, tfn)
        };
        if al_truthy(&(xa_air_err_p(sr))) {
            sr
        } else {
            xa_air_ok(
                xa_air_l_loop_opt_apply(xa_air_l_std_getor_apply(
                    xa_air_l_sacc_apply(xa_air_l_bce_apply(xa_air_l_cw_apply(tail(sr), cmod, tfn), cmod), cmod),
                    cmod
                ), cmod)
            )
        }
    }
}

/// Marks every definition of an `-O2` module for the AIR-L loop pass (field 14: `'acr-preempt` under preemptive ACR,
/// else `t`, wasm32 included via SIMD128); lowering turns it into function attributes.
pub fn xa_air_l_loop_opt_apply(sd: Val, cmod: Val) -> Val {
    let lo0 = if al_truthy(&(xa_cmod_o2_p(cmod))) {
        (if al_truthy(&(xa_cmod_acr_preempt_p(cmod))) { sym("acr-preempt") } else { true })
    } else {
        None
    };
    let lo = if (al_truthy(&(lo0)) && al_truthy(&(xa_cmod_opt_size_p(cmod)))) {
        cons(sym("size"), lo0)
    } else {
        lo0
    };
    let fast = (xa_cmod_fp_contract_key(cmod) == "fp-contract=fast");
    if (al_truthy(&(lo)) || al_truthy(&(fast))) {
        cons(
            nth(0, sd),
            cons(
                xa_air_l_loop_opt_defs(nth(1, sd), (if al_truthy(&(fast)) { cons(sym("fp-contract-fast"), lo) } else { lo }), None),
                tail(tail(sd))
            )
        )
    } else {
        sd
    }
}

/// Tail-recursive definition loop of xa-air-l-loop-opt-apply.
pub fn xa_air_l_loop_opt_defs(defs: Val, tag: Val, acc: Val) -> Val {
    if defs.is_none() {
        reverse(acc)
    } else {
        let d = head(defs);
        xa_air_l_loop_opt_defs(tail(defs), tag, cons(
            append(xa_dws_pad13(d, 0, (if (xa_list_len(d) > 13) { nth(13, d) } else { None }), None), vec![tag]),
            acc
        ))
    }
}

/// Determine module-wide `pureclop` for `cmod` lowering: true when requested because the capability
/// checker (`xa-check-fn-caps-mod`) already validated per-function `!dyn` requirements, so the
/// per-function declared-caps test in `xa-air-l-pure-clo-ok-p` is authoritative even when the
/// module has escaping effectful closures (`" ?xe " = 1`).
pub fn xa_air_l_cmod_pure_clo_p(cmod: Val, pure_clo_verified: Val) -> Val {
    (!pure_clo_verified.is_none())
}

/// Lower an entire compiler module (`cmod`) into a target-independent AIR-H module with converged
/// interprocedural effects.
pub fn xa_air_l_lower_mod_cmod_opts(cmod: Val, top_fn: Val, opts: Val) -> Val {
    let op = xa_air_l_cmod_parse_opts(opts);
    let mod_name = nth(0, op);
    let pure_clo_verified = xa_air_l_cmod_pure_clo_p(cmod, nth(1, op));
    let ext_sigs = nth(2, op);
    let mn = {
        let s = xa_air_ident_str(mod_name);
        if stringp(s) {
            s
        } else {
            "module"
        }
    };
    let tfn = (if top_fn.is_none() { "xa_main" } else { (if (stringp(top_fn) && (top_fn.len() > 0)) { top_fn } else { {
        let ts = xa_air_ident_str(top_fn);
        if stringp(ts) {
            ts
        } else {
            "xa_main"
        }
    } }) });
    let sr = xa_air_l_scan_cmod(cmod, tfn, ext_sigs);
    if al_truthy(&(xa_air_err_p(sr))) {
        sr
    } else {
        let fn_sigs = nth(0, tail(sr));
        let defs = nth(1, tail(sr));
        let cb_map = xa_ffi_collect_callback_map(cmod);
        let has_cb = ((!cb_map.is_none()) && (cb_map.len() > 0));
        let has_ext = al_or(xa_air_l_has_extern_c_sigs_p(fn_sigs), || has_cb);
        let st0 = xa_air_l_mk_st(fn_sigs, xa_air_l_cb_data_tbl(cb_map), None, 0);
        let st0a = xa_air_l_st_set_opts(st0, pure_clo_verified, None, None, tfn);
        let lr = xa_air_l_lower_defs_loop(defs, st0a, None);
        if al_truthy(&(xa_air_err_p(lr))) {
            lr
        } else {
            let fns0 = head(tail(lr));
            let data = tail(tail(lr));
            let fns = xa_air_l_tag_mod_locals(xa_air_l_fix_effects_opts(fns0, None), cmod, tfn, cb_map);
            let mattrs = vec!["target-independent"];
            xa_air_ok(xa_air_mk_mod(mn, data, fns, mattrs))
        }
    }
}

/// Public API: lower module forms to AIR-H with a custom entry function name and pure-closure verification flag.
pub fn xa_air_lower_mod_forms_opts(mod_name: Val, forms: Val, top_fn_name: Val, pure_clo_verified: Val) -> Val {
    xa_air_lower_mod_forms_ext(mod_name, forms, top_fn_name, pure_clo_verified, None)
}

/// Public API: lower module forms to AIR-H with a custom entry function name.
pub fn xa_air_lower_mod_forms(mod_name: Val, forms: Val, top_fn_name: Val) -> Val {
    xa_air_lower_mod_forms_opts(mod_name, forms, top_fn_name, None)
}

/// Public API: lower module forms to AIR-H using the default `xa_main` entry function name.
pub fn xa_air_lower_forms(mod_name: Val, forms: Val) -> Val {
    xa_air_lower_mod_forms(mod_name, forms, "xa_main")
}

/// Public API: parse an ALIEN source string and lower it into an AIR-H module.
pub fn xa_air_lower_str(mod_name: Val, src: Val) -> Val {
    if (!stringp(src)) {
        xa_air_err("air-lower: expected string source")
    } else {
        let forms = xa_std_parse_lisp(src);
        xa_air_lower_forms(mod_name, forms)
    }
}

/// Public API: parse, lower to AIR-H, verify, and pretty-print the module as AIR text.
pub fn xa_air_lower_to_text(mod_name: Val, src: Val) -> Val {
    let lr = xa_air_lower_str(mod_name, src);
    if al_truthy(&(xa_air_err_p(lr))) {
        lr
    } else {
        let mod_ = tail(lr);
        let priv_p = xa_air_v_has_attr_p(xa_air_mod_attrs(mod_), "privileged");
        let vr = xa_air_verify_mod_opts(mod_, priv_p);
        if head(vr).is_none() {
            xa_air_err(xa_air_l_join_errs(nth(1, vr), ""))
        } else {
            xa_air_ok(xa_air_print_mod(mod_))
        }
    }
}

