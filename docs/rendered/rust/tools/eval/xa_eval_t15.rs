// [Alien pure view (rust) | 228 fns, 0 structs | 1 effectful]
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

/// True when `s` is a keyword symbol name (`:foo`, length >= 2).
pub fn xae_t15_kw_sym_p(s: String) -> bool {
    ((s.len() > 1) && (al_at(s, 0) == 58))
}

/// True when `s` is a structural record type head (`record` or `!record`).
pub fn xae_t15_record_head_p(s: String) -> bool {
    ((s == "record") || (s == "!record"))
}

/// True when `texpr` is a `(record ...)` or `(!record ...)` list form.
pub fn xae_t15_record_form_p(texpr: Val) -> bool {
    if pairp(texpr) {
        if symbolp(head(texpr)) {
            if (!head(texpr).is_none()) {
                xae_t15_record_head_p(string_downcase(head(texpr).to_string()))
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

/// True when `x` is a `(:type ...)` associated-type declaration or binding entry.
pub fn xae_t15_assoc_form_p(x: Val) -> bool {
    (
        pairp(x) &&
        (
            symbolp(head(x)) &&
            ((!head(x).is_none()) && (string_downcase(head(x).to_string()) == ":type"))
        )
    )
}

/// Rejects a declared type, trait, or associated-type name whose raw spelling (or module base name) starts with a space.
pub fn xae_t15_chk_no_lead_space(raw: String) -> bool {
    let base = tail(xae_split_mod_prefix(raw));
    if (((raw.len() > 0) && (al_at(raw, 0) == 32)) || ((base.len() > 0) && (al_at(base, 0) == 32))) {
        xae_raise(concat("Type error: type name |", raw, "| is reserved: names may not start with a space"))
    } else {
        true
    }
}

/// Validates a struct/data declared type name against leading spaces, keywords, and the reserved `record` builtin.
pub fn xae_t15_chk_decl_type_name(raw: String, errpfx: String) -> bool {
    let _sp = xae_t15_chk_no_lead_space(raw);
    let low = string_downcase(raw);
    let base = tail(xae_split_mod_prefix(low));
    if ((base == "record") || (base == "dyn") || al_truthy(&(xae_t15_kw_sym_p(base)))) {
        xae_raise(concat(errpfx, ": invalid type name ", raw))
    } else {
        true
    }
}

/// Shared Section 2.2 parameterized-impl predicate: parameterized iff the second element is a proper list
/// whose head is a symbol whose base name is none of def/defun/def-/defun-local and is not a keyword.
pub fn xae_t15_impl_par_form_p(args: Val) -> bool {
    if pairp(args) {
        if pairp(tail(args)) {
            if al_truthy(&(xae_proper_list_p(args))) {
                if al_truthy(&(xae_proper_list_p(head(args)))) {
                    {
                        let y = head(tail(args));
                        if pairp(y) {
                            if al_truthy(&(xae_proper_list_p(y))) {
                                if pairp(tail(y)) {
                                    if symbolp(head(y)) {
                                        if (!head(y).is_none()) {
                                            {
                                                let bn = xae_base_name(string_downcase(head(y).to_string()));
                                                (
                                                    (!al_truthy(&(xae_impl_def_head_p(string_to_symbol(bn))))) &&
                                                    (!al_truthy(&(xae_t15_kw_sym_p(bn))))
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
}

/// Parses one constraint inside a `:where` tail: `(Trait T1 ... Tn)` or `(= (Assoc T1 ... Tn) T)`.
// local
fn xae_t15_parse_where_one(c: Val, nstr: String) -> Val {
    if (!(pairp(c) && al_truthy(&(xae_proper_list_p(c))) && symbolp(head(c)) && (!head(c).is_none()))) {
        xae_raise(concat("Type error: malformed :where constraint ", xae_format_sexp(c), " in ", nstr))
    } else {
        let hd = string_downcase(head(c).to_string());
        let n = xae_proper_list_len_loop(c, 0);
        if (hd == "=") {
            if ((n == 3) &&
                pairp(head(tail(c))) &&
                al_truthy(&(xae_proper_list_p(head(tail(c))))) &&
                symbolp(head(head(tail(c)))) &&
                (!head(head(tail(c))).is_none()) &&
                pairp(tail(head(tail(c))))) {
                vec![sym("eq"), string_downcase(head(head(tail(c))).to_string()), tail(head(tail(c))), nth(2, c)]
            } else {
                xae_raise(concat("Type error: malformed equality constraint ", xae_format_sexp(c), " in ", nstr))
            }
        } else if ((n < 2) || al_truthy(&(xae_sym_bang_p(head(c)))) || al_truthy(&(xae_t15_kw_sym_p(hd)))) {
            xae_raise(concat("Type error: malformed :where constraint ", xae_format_sexp(c), " in ", nstr))
        } else {
            vec![sym("trait"), hd, tail(c)]
        }
    }
}

/// Parses a non-empty `:where` tail inside a generic function header.
pub fn xae_t15_parse_where_tail(ps: Val, nstr: String, seen: Val) -> Val {
    if (!pairp(ps)) {
        xae_raise("Type error: :where needs at least one constraint")
    } else {
        xae_t15_parse_where_loop(ps, nstr, None)
    }
}

/// Merges single-parameter `:where (Trait a)` constraints on header type variables into the shorthand constraint alist `cns`.
pub fn xae_t15_merge_unary_wcons(wcons: Val, tpset: Val, cns: Val) -> Val {
    if (!pairp(wcons)) {
        cns
    } else {
        let w = head(wcons);
        let tp = xae_t18b_unary_wcon_tp(w, tpset);
        xae_t15_merge_unary_wcons(tail(wcons), tpset, (if tp.is_none() { cns } else { xae_t15_add_cns_trait(tp, al_at(w, 1), cns) }))
    }
}

/// Adds trait `tr` to `tp`'s constraint list inside `cns`.
// local
fn xae_t15_add_cns_trait(tp: String, tr: String, cns: Val) -> Val {
    if (!pairp(cns)) {
        vec![vec![tp, tr]]
    } else if (head(head(cns)) == tp) {
        if al_truthy(&(xae_eff_member_p(tr, tail(head(cns))))) {
            cns
        } else {
            cons(cons(tp, cons(tr, tail(head(cns)))), tail(cns))
        }
    } else {
        cons(head(cns), xae_t15_add_cns_trait(tp, tr, tail(cns)))
    }
}

/// Accumulates parsed `:where` constraints in declaration order.
// local
fn xae_t15_parse_where_loop(ps: Val, nstr: String, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        xae_t15_parse_where_loop(tail(ps), nstr, cons(xae_t15_parse_where_one(head(ps), nstr), acc))
    }
}

/// Lexicographic byte comparison `a < b` on strings.
// local
fn xae_t15_str_lt_loop(a: String, b: String, i: i64, na: i64, nb: i64) -> bool {
    if (i >= na) {
        (i < nb)
    } else if (i >= nb) {
        None
    } else if (al_at(a, i) == al_at(b, i)) {
        xae_t15_str_lt_loop(a, b, al_wrap((i + 1)), na, nb)
    } else {
        (al_at(a, i) < al_at(b, i))
    }
}

/// True when string `a` sorts lexicographically before string `b`.
// local
fn xae_t15_str_lt_p(a: String, b: String) -> bool {
    xae_t15_str_lt_loop(a, b, 0, a.len(), b.len())
}

/// Inserts one parsed field `#(key opt-p ftype)` into an ascending-by-key sorted list.
// local
fn xae_t15_insert_field(fld: Val, sorted: Val) -> Val {
    if sorted.is_none() {
        vec![fld]
    } else if al_truthy(&(xae_t15_str_lt_p(al_at(fld, 0), al_at(head(sorted), 0)))) {
        cons(fld, sorted)
    } else {
        cons(head(sorted), xae_t15_insert_field(fld, tail(sorted)))
    }
}

/// Parses one field spec `(:key T)` or `(:key :opt T)` into `#(key-str opt-p ftype)`.
// local
fn xae_t15_parse_rec_field(f: Val) -> Val {
    let n = (if pairp(f) { xae_proper_list_len_loop(f, 0) } else { -1 });
    if ((n == 2) && symbolp(head(f)) && (!head(f).is_none())) {
        let ks = string_downcase(head(f).to_string());
        if (!al_truthy(&(xae_t15_kw_sym_p(ks)))) {
            xae_raise(concat("Type error: record key must be a keyword symbol, got ", head(f).to_string()))
        } else {
            vec![ks, None, head(tail(f))]
        }
    } else if ((n == 3) &&
        symbolp(head(f)) &&
        (!head(f).is_none()) &&
        symbolp(head(tail(f))) &&
        (!head(tail(f)).is_none()) &&
        (string_downcase(head(tail(f)).to_string()) == ":opt")) {
        let ks = string_downcase(head(f).to_string());
        if (!al_truthy(&(xae_t15_kw_sym_p(ks)))) {
            xae_raise(concat("Type error: record key must be a keyword symbol, got ", head(f).to_string()))
        } else {
            vec![ks, true, nth(2, f)]
        }
    } else {
        xae_raise(concat("Type error: malformed record field ", xae_format_sexp(f), ", expected (:key T) or (:key :opt T)"))
    }
}

/// Walks record arguments after `record`/`!record`, collecting sorted fields, openness, and optional row variable.
// local
fn xae_t15_parse_rec_args(args: Val, seen: Val, sorted: Val) -> Val {
    if args.is_none() {
        (true, sorted, None)
    } else if (!pairp(args)) {
        xae_raise(concat("Type error: malformed record type tail ", xae_format_sexp(args)))
    } else {
        let a = head(args);
        let rest = tail(args);
        if (symbolp(a) && (!a.is_none()) && (string_downcase(a.to_string()) == "&open")) {
            if rest.is_none() {
                (None, sorted, None)
            } else if (pairp(rest) && tail(rest).is_none() && symbolp(head(rest)) && (!head(rest).is_none())) {
                (None, sorted, string_downcase(head(rest).to_string()))
            } else {
                xae_raise("Type error: &open must end a record type")
            }
        } else if pairp(a) {
            let fld = xae_t15_parse_rec_field(a);
            let ks = al_at(fld, 0);
            if seen.contains_key(ks) {
                xae_raise(concat("Type error: duplicate record key ", ks))
            } else {
                xae_t15_parse_rec_args(rest, map_put(seen, ks, true), xae_t15_insert_field(fld, sorted))
            }
        } else {
            xae_raise(concat("Type error: malformed record field ", xae_format_sexp(a), ", expected (:key T) or (:key :opt T)"))
        }
    }
}

/// Parses a `(record ...)` or `(!record ...)` form into `#(closed fields rowvar is-bang)`.
pub fn xae_t15_parse_record(texpr: Val) -> Val {
    let hd = head(texpr);
    let isb = xae_sym_bang_p(hd);
    let (closed, fields, rvar) = xae_t15_parse_rec_args(tail(texpr), HashMap::new(), None);
    vec![closed, fields, rvar, isb]
}

/// Checks record nesting depth (including through expanded aliases) against the 16-level cap.
// local
fn xae_t15_chk_rec_depth(texpr: Val, smap: Val, tpset: Val, depth: i64) -> bool {
    if (depth > 16) {
        xae_raise("Type error: record type nests deeper than 16 levels")
    } else {
        let et = xae_expand_type(texpr, smap, tpset, HashMap::new(), HashMap::new());
        if al_truthy(&(xae_t15_record_form_p(et))) {
            if (depth >= 16) {
                xae_raise("Type error: record type nests deeper than 16 levels")
            } else {
                let rec = xae_t15_parse_record(et);
                xae_t15_chk_rec_fields_depth(al_at(rec, 1), smap, tpset, al_wrap((depth + 1)))
            }
        } else if al_truthy(&(xae_t12_refine_p(et, smap, tpset))) {
            xae_t15_chk_rec_depth(head(et), smap, tpset, depth)
        } else if al_truthy(&(xae_t12_quote_type_p(et))) {
            true
        } else if (pairp(et) &&
            al_truthy(&(xae_proper_list_p(et))) &&
            symbolp(head(et)) &&
            (!head(et).is_none()) &&
            al_truthy(&({
                let hs = string_downcase(head(et).to_string());
                ((hs == "fn") || (hs == "function"))
            }))) {
            if (pairp(tail(et)) && pairp(tail(tail(et)))) {
                if (pairp(head(tail(et))) && al_truthy(&(xae_proper_list_p(head(tail(et)))))) {
                    xae_t15_chk_list_depth(head(tail(et)), smap, tpset, depth);
                } else {
                    true;
                }
                xae_t15_chk_rec_depth(nth(2, et), smap, tpset, depth)
            } else {
                true
            }
        } else if (pairp(et) && al_truthy(&(xae_proper_list_p(et)))) {
            xae_t15_chk_list_depth(tail(et), smap, tpset, depth)
        } else {
            true
        }
    }
}

/// Checks nesting depth across all parsed field types of a record.
// local
fn xae_t15_chk_rec_fields_depth(fields: Val, smap: Val, tpset: Val, depth: i64) -> bool {
    if fields.is_none() {
        true
    } else {
        xae_t15_chk_rec_depth(al_at(head(fields), 2), smap, tpset, depth);
        xae_t15_chk_rec_fields_depth(tail(fields), smap, tpset, depth)
    }
}

/// Checks nesting depth across elements of a compound non-record type expression.
// local
fn xae_t15_chk_list_depth(xs: Val, smap: Val, tpset: Val, depth: i64) -> bool {
    if xs.is_none() {
        true
    } else {
        xae_t15_chk_rec_depth(head(xs), smap, tpset, depth);
        xae_t15_chk_list_depth(tail(xs), smap, tpset, depth)
    }
}

/// Validates every field type inside a parsed record field list.
// local
fn xae_t15_validate_rec_fields(fields: Val, smap: Val, tpset: Val, effset: Val, depth: i64) -> bool {
    if fields.is_none() {
        true
    } else {
        let ft = al_at(head(fields), 2);
        xae_t21_chk_rec_field_no_lin(ft);
        xae_validate_type_expr(ft, smap, tpset, effset, true, None);
        xae_t15_chk_rec_depth(ft, smap, tpset, al_wrap((depth + 1)));
        xae_t15_validate_rec_fields(tail(fields), smap, tpset, effset, depth)
    }
}

/// Validates `(record ...)` and `(!record ...)` syntax, uniqueness placement, row variable scope, field types, and depth.
pub fn xae_t15_validate_record(texpr: Val, smap: Val, tpset: Val, effset: Val, intarg: Val, isb: Val, depth: i64) -> bool {
    if (al_truthy(&(isb)) && al_truthy(&(intarg))) {
        xae_raise("Type error: uniqueness annotation ! is only allowed at top level")
    } else {
        let rec = xae_t15_parse_record(texpr);
        let fields = al_at(rec, 1);
        let rvar = al_at(rec, 2);
        if ((!rvar.is_none()) && (!(al_truthy(&(xae_lr_tp_p(tpset, rvar)))))) {
            xae_raise(concat("Type error: row variable ", rvar, " is not declared in the header"))
        } else {
            xae_t15_validate_rec_fields(fields, smap, tpset, effset, depth)
        }
    }
}

/// Shape predicate for `xae-type-expr-p` recognizing `(record ...)` and `(!record ...)` without raising.
pub fn xae_t15_record_type_expr_p(expr: Val, smap: Val, tpset: Val) -> bool {
    xae_t15_rec_args_shape_p(tail(expr))
}

/// Checks whether record argument items have the syntactic shape of field specs plus optional trailing `&open [r]`.
// local
fn xae_t15_rec_args_shape_p(args: Val) -> bool {
    if args.is_none() {
        true
    } else if (symbolp(head(args)) &&
        (!head(args).is_none()) &&
        (string_downcase(head(args).to_string()) == "&open")) {
        (
            tail(args).is_none() ||
            (tail(tail(args)).is_none() && (symbolp(head(tail(args))) && (!head(tail(args)).is_none())))
        )
    } else if (pairp(head(args)) &&
        al_truthy(&(xae_proper_list_p(head(args)))) &&
        symbolp(head(head(args))) &&
        (!head(head(args)).is_none()) &&
        al_truthy(&(xae_t15_kw_sym_p(string_downcase(head(head(args)).to_string()))))) {
        let n = xae_proper_list_len_loop(head(args), 0);
        if ((n == 2) ||
                ((n == 3) &&
                    symbolp(head(tail(head(args)))) &&
                    (string_downcase(head(tail(head(args))).to_string()) == ":opt"))) {
            xae_t15_rec_args_shape_p(tail(args))
        } else {
            None
        }
    } else {
        None
    }
}

/// Collects alias references inside a `(record ...)` / `(!record ...)` type expression for cycle checks.
pub fn xae_t15_alias_refs_record(texpr: Val, tpset: Val, smap: Val, acc: Val) -> Val {
    xae_t15_alias_refs_rec_args(tail(texpr), tpset, smap, acc)
}

/// Walks record field specs collecting alias names from field value types.
// local
fn xae_t15_alias_refs_rec_args(args: Val, tpset: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(args)) {
        acc
    } else {
        let a = head(args);
        if (pairp(a) && al_truthy(&(xae_proper_list_p(a)))) {
            let n = xae_proper_list_len_loop(a, 0);
            if (n == 2) {
                xae_t15_alias_refs_rec_args(tail(args), tpset, smap, xae_alias_refs_loop(head(tail(a)), tpset, smap, acc))
            } else if (n == 3) {
                xae_t15_alias_refs_rec_args(tail(args), tpset, smap, xae_alias_refs_loop(nth(2, a), tpset, smap, acc))
            } else {
                xae_t15_alias_refs_rec_args(tail(args), tpset, smap, acc)
            }
        } else {
            xae_t15_alias_refs_rec_args(tail(args), tpset, smap, acc)
        }
    }
}

/// Expands type aliases inside the field types of `(record ...)` / `(!record ...)` while keeping keys and `&open` intact.
pub fn xae_t15_expand_record_in(texpr: Val, smap: Val, tpset: Val, submap: Val, visiting: Val, budget: Val) -> Val {
    let (eargs, asz, b1) = xae_t15_expand_rec_args(tail(texpr), smap, tpset, submap, visiting, budget, None, 0);
    (cons(head(texpr), eargs), al_wrap((1 + asz)), b1)
}

/// Expands field types across the argument list of a record type expression.
// local
fn xae_t15_expand_rec_args(args: Val, smap: Val, tpset: Val, submap: Val, visiting: Val, budget: Val, acc: Val, sz: Val) -> Val {
    if (!pairp(args)) {
        (reverse(acc), sz, budget)
    } else {
        let a = head(args);
        if (pairp(a) &&
            al_truthy(&(xae_proper_list_p(a))) &&
            symbolp(head(a)) &&
            (!head(a).is_none()) &&
            al_truthy(&(xae_t15_kw_sym_p(string_downcase(head(a).to_string()))))) {
            let n = xae_proper_list_len_loop(a, 0);
            if (n == 2) {
                let (et, esz, b1) = xae_expand_type_in(head(tail(a)), smap, tpset, submap, visiting, budget);
                xae_t15_expand_rec_args(tail(args), smap, tpset, submap, visiting, b1, cons(vec![head(a), et], acc), al_wrap((sz + al_wrap((1 + esz)))))
            } else if ((n == 3) && symbolp(head(tail(a))) && (string_downcase(head(tail(a)).to_string()) == ":opt")) {
                let (et, esz, b1) = xae_expand_type_in(nth(2, a), smap, tpset, submap, visiting, budget);
                xae_t15_expand_rec_args(tail(args), smap, tpset, submap, visiting, b1, cons(vec![head(a), head(tail(a)), et], acc), al_wrap((sz + al_wrap((2 + esz)))))
            } else {
                xae_t15_expand_rec_args(tail(args), smap, tpset, submap, visiting, budget, cons(a, acc), al_wrap((sz + 1)))
            }
        } else {
            xae_t15_expand_rec_args(tail(args), smap, tpset, submap, visiting, budget, cons(a, acc), al_wrap((sz + 1)))
        }
    }
}

/// Converts a normalized field descriptor into a canonical printable type token for `"rec:..."` encoding.
// local
fn xae_t15_pt_to_sexp(pt: Val) -> Val {
    if (pt == 0) {
        sym("any")
    } else if (pt == 1) {
        sym("i64")
    } else if al_truthy(&(xae_or_pt_p(pt))) {
        cons(sym("or"), xae_t15_pts_to_sexp(tail(pt), None))
    } else if al_truthy(&(xae_opt_pt_p(pt))) {
        vec![sym("?"), xae_t15_pt_to_sexp(tail(pt))]
    } else if pairp(pt) {
        vec![sym("struct"), head(pt)]
    } else if al_truthy(&(xae_str_pfx_p(pt, "rec:"))) {
        head(parse_lisp((&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
    } else if al_truthy(&(xae_str_pfx_p(pt, "sym:"))) {
        vec![
            sym("quote"),
            string_to_symbol((&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        ]
    } else if al_truthy(&(xae_str_pfx_p(pt, "tup:"))) {
        cons(sym("tuple"), xae_t15_repeat_any(xae_parse_uint_loop(pt, 4, pt.len(), 0), None))
    } else if al_truthy(&(xae_str_pfx_p(pt, "vecn:"))) {
        vec![sym("vec"), sym("any"), xae_parse_uint_loop(pt, 5, pt.len(), 0)]
    } else if al_truthy(&(xae_str_pfx_p(pt, "f64vn:"))) {
        vec![sym("f64-vec"), xae_parse_uint_loop(pt, 6, pt.len(), 0)]
    } else if al_truthy(&(xae_str_pfx_p(pt, "i64vn:"))) {
        vec![sym("i64-vec"), xae_parse_uint_loop(pt, 6, pt.len(), 0)]
    } else if al_truthy(&(xae_str_pfx_p(pt, "f32vn:"))) {
        vec![sym("f32-vec"), xae_parse_uint_loop(pt, 6, pt.len(), 0)]
    } else if al_truthy(&(xae_str_pfx_p(pt, "i32vn:"))) {
        vec![sym("i32-vec"), xae_parse_uint_loop(pt, 6, pt.len(), 0)]
    } else if al_truthy(&(xae_str_pfx_p(pt, "u8vn:"))) {
        vec![sym("u8-vec"), xae_parse_uint_loop(pt, 5, pt.len(), 0)]
    } else if al_truthy(&(xae_t12_lenvar_pt_p(pt))) {
        xae_t21_lenvar_to_sexp(pt)
    } else if al_truthy(&(xae_str_pfx_p(pt, "opt:"))) {
        let inn = xae_opt_inner_pt(pt);
        vec![sym("?"), xae_t15_pt_to_sexp(inn)]
    } else if stringp(pt) {
        string_to_symbol(pt)
    } else {
        sym("any")
    }
}

/// Builds a list of `n` `'any` symbols for canonical `(tuple any ...)` field guard reconstruction.
// local
fn xae_t15_repeat_any(n: i64, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xae_t15_repeat_any(al_wrap((n - 1)), cons(sym("any"), acc))
    }
}

/// Maps `xae-t15-pt-to-sexp` over a list of union member descriptors.
// local
fn xae_t15_pts_to_sexp(pts: Val, acc: Val) -> Val {
    if pts.is_none() {
        reverse(acc)
    } else {
        xae_t15_pts_to_sexp(tail(pts), cons(xae_t15_pt_to_sexp(head(pts)), acc))
    }
}

/// Builds canonical sorted field sexps from parsed record fields for `"rec:<canon>"` runtime guard descriptors.
// local
fn xae_t15_norm_rec_fields(fields: Val, tpset: Val, smap: Val, acc: Val) -> Val {
    if fields.is_none() {
        reverse(acc)
    } else {
        let f = head(fields);
        let ksym = string_to_symbol(al_at(f, 0));
        let optp = al_at(f, 1);
        let fpt = xae_norm_type(al_at(f, 2), tpset, smap);
        let fsexp = xae_t15_pt_to_sexp(fpt);
        let entry = (if al_truthy(&(optp)) { vec![ksym, sym(":opt"), fsexp] } else { vec![ksym, fsexp] });
        xae_t15_norm_rec_fields(tail(fields), tpset, smap, cons(entry, acc))
    }
}

/// Normalizes `(record ...)` / `(!record ...)` to its canonical runtime guard descriptor `"rec:(record ...)"`.
pub fn xae_t15_norm_record(typ: Val, tpset: Val, smap: Val) -> String {
    let rec = xae_t15_parse_record(typ);
    let closed = al_at(rec, 0);
    let fsexps = xae_t15_norm_rec_fields(al_at(rec, 1), tpset, smap, None);
    let body = (if al_truthy(&(closed)) { fsexps } else { append(fsexps, vec![sym("&open")]) });
    concat("rec:", xae_format_sexp(cons(sym("record"), body)))
}

/// Checks all fields of a canonical record guard against map value `v`, counting required and present optional keys.
// local
fn xae_t15_rec_fields_ok_p(fields: Val, v: Val, smap: Val, nreq: i64, nopt: i64) -> Val {
    if fields.is_none() {
        (true, nreq, nopt)
    } else {
        let f = head(fields);
        let ksym = string_to_symbol(al_at(f, 0));
        let optp = al_at(f, 1);
        let fpt = xae_norm_type(al_at(f, 2), HashMap::new(), smap);
        let present = v.contains_key(ksym);
        if ((!al_truthy(&(optp))) && (!al_truthy(&(present)))) {
            (None, 0, 0)
        } else if (!al_truthy(&(present))) {
            xae_t15_rec_fields_ok_p(tail(fields), v, smap, nreq, nopt)
        } else if (!(al_truthy(&(xae_type_ok_p(fpt, v.get(ksym), smap))))) {
            (None, 0, 0)
        } else if al_truthy(&(optp)) {
            xae_t15_rec_fields_ok_p(tail(fields), v, smap, nreq, al_wrap((nopt + 1)))
        } else {
            xae_t15_rec_fields_ok_p(tail(fields), v, smap, al_wrap((nreq + 1)), nopt)
        }
    }
}

/// Evaluates a `"rec:(record ...)"` runtime guard against `v`: checks `mapp`, required keys, present optional keys,
/// and exact key count for closed records (handling both host maps and wrapped nan-maps).
pub fn xae_t15_rec_ok_p(pt: String, v: Val, smap: Val) -> bool {
    if (!al_truthy(&(xae_mapp(v)))) {
        None
    } else {
        let parsed = parse_lisp((&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        let rec = if (pairp(parsed) && al_truthy(&(xae_t15_record_form_p(head(parsed))))) {
            xae_t15_parse_record(head(parsed))
        } else {
            None
        };
        if rec.is_none() {
            None
        } else {
            let bv = (if al_truthy(&(xae_nan_map_p(v))) { xae_nan_map_base(v) } else { v });
            let (ok, nreq, nopt) = xae_t15_rec_fields_ok_p(al_at(rec, 1), bv, smap, 0, 0);
            if al_truthy(&(ok)) {
                ((!(al_truthy(&(al_at(rec, 0))))) || (xae_map_len_val(v) == al_wrap((nreq + nopt))))
            } else {
                None
            }
        }
    }
}

/// Collects refinement predicates for every required and optional field of a record type bound to expression `to`.
// local
fn xae_t15_rec_field_preds(fields: Val, smap: Val, tpset: Val, to: Val, acc: Val) -> Val {
    if fields.is_none() {
        reverse(acc)
    } else {
        let f = head(fields);
        let ksym = string_to_symbol(al_at(f, 0));
        let optp = al_at(f, 1);
        let ft = al_at(f, 2);
        let get_e = vec![sym("map-get"), to, vec![sym("quote"), ksym]];
        let fps = xae_t12_preds_for(ft, smap, tpset, get_e);
        if fps.is_none() {
            xae_t15_rec_field_preds(tail(fields), smap, tpset, to, acc)
        } else if al_truthy(&(optp)) {
            let guarded = vec![
                sym("or"),
                vec![sym("not"), vec![sym("map-has"), to, vec![sym("quote"), ksym]]],
                xae_t12_conj(fps)
            ];
            xae_t15_rec_field_preds(tail(fields), smap, tpset, to, cons(guarded, acc))
        } else {
            xae_t15_rec_field_preds(tail(fields), smap, tpset, to, xae_rev_append(fps, acc))
        }
    }
}

/// True when `texpr` can expand to a record type without raising on an under-applied generic alias.
// local
fn xae_t15_maybe_rec_p(texpr: Val, smap: Val, tpset: Val) -> bool {
    if al_truthy(&(xae_t15_record_form_p(texpr))) {
        true
    } else if (symbolp(texpr) && (!texpr.is_none())) {
        let low = string_downcase(texpr.to_string());
        let arec = (if tpset.contains_key(low) { None } else { xae_lookup_alias(low, smap) });
        ((!arec.is_none()) && (al_at(arec, 0)).is_none())
    } else if (pairp(texpr) &&
        symbolp(head(texpr)) &&
        (!head(texpr).is_none()) &&
        al_truthy(&(xae_proper_list_p(texpr)))) {
        let low = string_downcase(head(texpr).to_string());
        let arec = xae_lookup_alias(low, smap);
        (
            (!arec.is_none()) &&
            (xae_proper_list_len_loop(al_at(arec, 0), 0) == xae_proper_list_len_loop(tail(texpr), 0))
        )
    } else {
        None
    }
}

/// Extracts `--check-contracts` refinement predicates from a record type (including plain and nullable record aliases).
pub fn xae_t15_rec_refine_preds(texpr: Val, smap: Val, tpset: Val, to: Val) -> Val {
    if (!(al_truthy(&(xae_t15_maybe_rec_p(texpr, smap, tpset))))) {
        None
    } else {
        let et = xae_expand_type(texpr, smap, tpset, HashMap::new(), HashMap::new());
        if al_truthy(&(xae_t15_record_form_p(et))) {
            let rec = xae_t15_parse_record(et);
            xae_t15_rec_field_preds(al_at(rec, 1), smap, tpset, to, None)
        } else if (al_truthy(&(xae_t12_opt_type_p(et))) &&
            al_truthy(&(xae_t15_record_form_p(xae_t12_unwrap_opt(et))))) {
            let rec = xae_t15_parse_record(xae_t12_unwrap_opt(et));
            let fps = xae_t15_rec_field_preds(al_at(rec, 1), smap, tpset, to, None);
            if fps.is_none() {
                None
            } else {
                vec![vec![sym("if"), vec![sym("null"), to], true, xae_t12_conj(fps)]]
            }
        } else {
            None
        }
    }
}

/// Registers a module trait's associated type names in `typmap` (with the trait's arity) so module type rewriting
/// qualifies both bare `Elem` and `(Elem c)` projections to `m/Elem` inside and outside the module.
pub fn xae_t15_mod_add_trait_assocs(f: Val, typmap: Val) -> Val {
    let hdr = (if pairp(tail(f)) { head(tail(f)) } else { None });
    let ar = if (pairp(hdr) && al_truthy(&(xae_proper_list_p(hdr)))) {
        xae_t18b_hdr_tp_count(tail(hdr))
    } else {
        1
    };
    let items = (if pairp(tail(f)) { xae_trait_body_items(tail(tail(f))) } else { None });
    xae_t15_mod_add_assocs_loop(items, ar, typmap)
}

/// Spine loop registering each `(:type Name ...)` entry into `typmap`.
// local
fn xae_t15_mod_add_assocs_loop(items: Val, ar: i64, typmap: Val) -> Val {
    if (!pairp(items)) {
        typmap
    } else {
        let it = head(items);
        if (al_truthy(&(xae_t15_assoc_form_p(it))) &&
            pairp(tail(it)) &&
            symbolp(head(tail(it))) &&
            (!head(tail(it)).is_none())) {
            xae_t15_mod_add_assocs_loop(tail(items), ar, map_put(typmap, string_downcase(head(tail(it)).to_string()), ar))
        } else {
            xae_t15_mod_add_assocs_loop(tail(items), ar, typmap)
        }
    }
}

/// Rewrites field types inside `(record ...)` / `(!record ...)` during module flattening, each through
/// `xae-mod-rw-type-lex` under the lexical scope `lex` the record's own check sees (a parameter `lim` stays the local).
pub fn xae_t15_mod_rw_record(texpr: Val, tpset: Val, env: Val, lex: Val) -> Val {
    cons(head(texpr), xae_t15_mod_rw_rec_args(tail(texpr), tpset, env, lex, None))
}

/// Rewrites each record field entry while leaving keyword names, `:opt`, `&open`, and row variables unqualified.
// local
fn xae_t15_mod_rw_rec_args(args: Val, tpset: Val, env: Val, lex: Val, acc: Val) -> Val {
    if (!pairp(args)) {
        reverse(acc)
    } else {
        let a = head(args);
        if (pairp(a) && al_truthy(&(xae_proper_list_p(a)))) {
            let n = xae_proper_list_len_loop(a, 0);
            if (n == 2) {
                xae_t15_mod_rw_rec_args(tail(args), tpset, env, lex, cons(vec![head(a), xae_mod_rw_type_lex(head(tail(a)), tpset, env, lex)], acc))
            } else if ((n == 3) && symbolp(head(tail(a))) && (string_downcase(head(tail(a)).to_string()) == ":opt")) {
                xae_t15_mod_rw_rec_args(tail(args), tpset, env, lex, cons(vec![head(a), head(tail(a)), xae_mod_rw_type_lex(nth(2, a), tpset, env, lex)], acc))
            } else {
                xae_t15_mod_rw_rec_args(tail(args), tpset, env, lex, cons(a, acc))
            }
        } else {
            xae_t15_mod_rw_rec_args(tail(args), tpset, env, lex, cons(a, acc))
        }
    }
}

/// Rewrites a trait associated-type declaration `(:type Name Bound ...)` in module scope.
pub fn xae_t15_mod_rw_assoc_decl(m: Val, curmod: Val, env: Val, tdisp: String) -> Val {
    if (!(al_truthy(&(xae_proper_list_p(m))) &&
        pairp(tail(m)) &&
        symbolp(head(tail(m))) &&
        (!head(tail(m)).is_none()))) {
        m
    } else {
        let nm = xae_mod_qualify_trait_binder(head(tail(m)), curmod, tdisp);
        let bnds = xae_mod_rw_hdr_tnames(tail(tail(m)), env, None);
        cons(head(m), cons(nm, bnds))
    }
}

/// Rewrites an impl associated-type binding `(:type Name T)` in module scope.
pub fn xae_t15_mod_rw_assoc_bind(d: Val, env: Val) -> Val {
    if (!(al_truthy(&(xae_proper_list_p(d))) &&
        (xae_proper_list_len_loop(d, 0) == 3) &&
        symbolp(head(tail(d))) &&
        (!head(tail(d)).is_none()))) {
        d
    } else {
        let nm = xae_mod_rw_sym(head(tail(d)), HashMap::new(), None, env);
        let ty = xae_mod_rw_type(nth(2, d), xae_mod_env_tpset(env), env);
        vec![head(d), nm, ty]
    }
}

/// Rewrites constraints after `:where` in a generic `def` header during module flattening.
pub fn xae_t15_mod_rw_where_list(cs: Val, env: Val, acc: Val) -> Val {
    if (!pairp(cs)) {
        reverse(acc)
    } else {
        let c = head(cs);
        xae_t15_mod_rw_where_list(tail(cs), env, cons(
            if (pairp(c) && al_truthy(&(xae_proper_list_p(c))) && symbolp(head(c)) && (!head(c).is_none())) {
                {
                    let h = string_downcase(head(c).to_string());
                    if ((h == "=") &&
                        (xae_proper_list_len_loop(c, 0) == 3) &&
                        pairp(head(tail(c))) &&
                        symbolp(head(head(tail(c))))) {
                        vec![
                            head(c),
                            cons(
                                xae_mod_rw_sym(head(head(tail(c))), HashMap::new(), None, env),
                                xae_mod_rw_type_list(tail(head(tail(c))), xae_mod_env_tpset(env), env, None)
                            ),
                            xae_mod_rw_type(nth(2, c), xae_mod_env_tpset(env), env)
                        ]
                    } else {
                        cons(
                            xae_mod_rw_sym(head(c), HashMap::new(), None, env),
                            xae_mod_rw_type_list(tail(c), xae_mod_env_tpset(env), env, None)
                        )
                    }
                }
            } else {
                c
            },
            acc
        ))
    }
}

/// True when a trait record has >= 2 type parameters (multi-parameter trait).
pub fn xae_t15_mp_trait_p(trec: Val) -> bool {
    ((trec.len() >= 5) && (pairp(al_at(trec, 4)) && pairp(tail(al_at(trec, 4)))))
}

/// Returns the full type parameter list of a trait record (compatible with Wave-T11 4-slot records).
pub fn xae_t15_trec_tps(trec: Val) -> Val {
    if (trec.len() >= 5) {
        al_at(trec, 4)
    } else {
        vec![al_at(trec, 1)]
    }
}

/// Returns the associated type declarations list of a trait record, or nil.
pub fn xae_t15_trec_assocs(trec: Val) -> Val {
    if (trec.len() >= 6) {
        al_at(trec, 5)
    } else {
        None
    }
}

/// Returns true when a trait body list contains any `(:type ...)` entry.
// local
fn xae_t15_has_assoc_entry_p(xs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xae_t15_assoc_form_p(head(xs)))) {
        true
    } else {
        xae_t15_has_assoc_entry_p(tail(xs))
    }
}

/// True when a `(trait ...)` declaration uses Wave-T15 features (N >= 2 params, `(:type ...)`, or N-ary supertraits).
pub fn xae_t15_trait_needs_mp_p(args: Val) -> bool {
    let hdr = (if pairp(args) { head(args) } else { None });
    let body = (if pairp(args) { tail(args) } else { None });
    let has_sup = if pairp(body) {
        (if al_truthy(&(xae_super_kw_p(head(body)))) { pairp(tail(body)) } else { None })
    } else {
        None
    };
    let items = (if al_truthy(&(has_sup)) { tail(tail(body)) } else { body });
    al_or(
        if pairp(hdr) {
            if al_truthy(&(xae_proper_list_p(hdr))) {
                (xae_proper_list_len_loop(hdr, 0) >= 3)
            } else {
                None
            }
        } else {
            None
        },
        || xae_t15_has_assoc_entry_p(items)
    )
}

/// True when an `(impl ...)` declaration must be handled by the Wave-T15 N-ary / associated-type impl evaluator.
pub fn xae_t15_impl_needs_mp_p(args: Val, smap: Val) -> bool {
    if (!(pairp(args) && al_truthy(&(xae_proper_list_p(args))))) {
        None
    } else {
        let isp = if al_truthy(&(xae_t15_impl_par_form_p(args))) {
            (!(al_truthy(&(xae_impl_plain_hdr_p(head(args), smap)))))
        } else {
            None
        };
        let hdr = (if al_truthy(&(isp)) { head(tail(args)) } else { head(args) });
        let body = (if al_truthy(&(isp)) { tail(tail(args)) } else { tail(args) });
        let tname = if (pairp(hdr) && symbolp(head(hdr)) && (!head(hdr).is_none())) {
            string_downcase(head(hdr).to_string())
        } else {
            ""
        };
        let trec = (if (tname == "") { None } else { xae_lookup_trait(tname, smap) });
        al_or(
            if pairp(hdr) {
                if al_truthy(&(xae_proper_list_p(hdr))) {
                    (xae_proper_list_len_loop(hdr, 0) >= 3)
                } else {
                    None
                }
            } else {
                None
            },
            || al_or(
                xae_t15_has_assoc_entry_p(body),
                || al_or(
                    if (!trec.is_none()) {
                        al_or(xae_t15_mp_trait_p(trec), || (!xae_t15_trec_assocs(trec).is_none()))
                    } else {
                        None
                    },
                    || if (!al_truthy(&(isp))) {
                        if pairp(hdr) {
                            if pairp(tail(hdr)) {
                                {
                                    let et = xae_expand_type(head(tail(hdr)), smap, HashMap::new(), HashMap::new(), HashMap::new());
                                    xae_t15_record_form_p(et)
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
        )
    }
}

/// Prescans all `(:type Name ...)` declarations inside top-level traits so type validation knows projection heads.
pub fn xae_t15_prescan_assocs(forms: Val, smap: Val) -> Val {
    if (!pairp(forms)) {
        smap
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (string_downcase(head(f).to_string()) == "trait") &&
            pairp(tail(f)) &&
            pairp(head(tail(f))) &&
            symbolp(head(head(tail(f))))) {
            let tname = string_downcase(head(head(tail(f))).to_string());
            let ar = xae_t18b_hdr_tp_count(tail(head(tail(f))));
            let items = xae_trait_body_items(tail(tail(f)));
            xae_t15_prescan_assocs(tail(forms), xae_t15_prescan_trait_assocs(items, tname, ar, smap))
        } else {
            xae_t15_prescan_assocs(tail(forms), smap)
        }
    }
}

/// Registers prescanned associated-type projection arities in `smap` under `__trait_at_pre:<name>`.
// local
fn xae_t15_prescan_trait_assocs(items: Val, tname: String, ar: i64, smap: Val) -> Val {
    if (!pairp(items)) {
        smap
    } else {
        let it = head(items);
        if (al_truthy(&(xae_t15_assoc_form_p(it))) &&
            pairp(tail(it)) &&
            symbolp(head(tail(it))) &&
            (!head(tail(it)).is_none())) {
            let anm = string_downcase(head(tail(it)).to_string());
            xae_t15_prescan_trait_assocs(tail(items), tname, ar, map_put(smap, string_to_symbol(concat("__trait_at_pre:", anm)), vec![tname, ar]))
        } else {
            xae_t15_prescan_trait_assocs(tail(items), tname, ar, smap)
        }
    }
}

/// Looks up an associated-type projection record from live or prescanned metadata.
pub fn xae_t15_lookup_assoc(nm: String, smap: Val) -> Val {
    let r = smap.get(string_to_symbol(concat("__trait_at:", nm)));
    if (!r.is_none()) {
        r
    } else {
        smap.get(string_to_symbol(concat("__trait_at_pre:", nm)))
    }
}

/// Validates an associated-type projection `(Assoc T1 ... Tn)` in `xae-validate-type-expr`.
pub fn xae_t15_assoc_proj_valid_p(s: String, args: Val, smap: Val, tpset: Val, effset: Val) -> bool {
    let arec = xae_t15_lookup_assoc(s, smap);
    if arec.is_none() {
        None
    } else {
        let ar = al_at(arec, 1);
        let n = xae_proper_list_len_loop(args, 0);
        if (!(n == ar)) {
            xae_raise(concat("Type error: associated type ", s, " expects ", ar.to_string(), " arguments, got ", n.to_string()))
        } else if (tpset.len() == 0) {
            xae_raise(concat("Type error: projection ", xae_format_sexp(cons(string_to_symbol(s), args)), " used outside a trait-constrained scope"))
        } else {
            xae_validate_type_list(args, smap, tpset, effset, true);
            true
        }
    }
}

/// Shape check for associated-type projections inside `xae-type-expr-p`.
pub fn xae_t15_assoc_proj_shape_p(s: String, args: Val, smap: Val, tpset: Val) -> bool {
    let arec = xae_t15_lookup_assoc(s, smap);
    if (!arec.is_none()) {
        if (xae_proper_list_len_loop(args, 0) == al_at(arec, 1)) {
            xae_type_expr_list_p(args, smap, tpset)
        } else {
            None
        }
    } else {
        None
    }
}

/// Parses N >= 1 trait type parameters, rejecting duplicates, keywords, `!`-effects, builtins, and slashes.
// local
fn xae_t15_parse_trait_tparams(ps: Val, tname: String, seen: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        let p = head(ps);
        if (!(symbolp(p) && (!p.is_none()))) {
            xae_raise(concat("Trait error: invalid type parameter in trait ", tname))
        } else {
            let raw = p.to_string();
            let low = string_downcase(raw);
            if al_truthy(&(xae_sym_bang_p(p))) {
                xae_raise(concat("Trait error: effect parameters are not supported in the header of trait ", tname))
            } else if al_truthy(&(xae_t15_kw_sym_p(low))) {
                xae_raise(concat("Type error: keyword ", low, " is not a type parameter"))
            } else if (al_truthy(&(xae_known_type_sym_p(p))) || (string_find(raw, "/", 0) >= 0)) {
                xae_raise(concat("Trait error: invalid type parameter ", low, " in trait ", tname))
            } else if seen.contains_key(low) {
                xae_raise(concat("Trait error: trait ", tname, " declares type parameter ", low, " twice"))
            } else {
                xae_t15_parse_trait_tparams(tail(ps), tname, map_put(seen, low, true), cons(low, acc))
            }
        }
    }
}

/// Parses a multi-parameter trait header `(Name tp1 tp2 ...)` into `(values tname tps)`.
// local
fn xae_t15_parse_trait_hdr(hdr: Val, smap: Val) -> Val {
    if ((!pairp(hdr)) ||
        (!al_truthy(&(xae_proper_list_p(hdr)))) ||
        (!symbolp(head(hdr))) ||
        head(hdr).is_none() ||
        (!pairp(tail(hdr)))) {
        xae_raise("Trait error: expected (trait (Name a ...) ...)")
    } else {
        let raw = head(hdr).to_string();
        let _sp = xae_t15_chk_no_lead_space(raw);
        let low = string_downcase(raw);
        if (al_truthy(&(xae_sym_bang_p(head(hdr)))) ||
            al_truthy(&(xae_user_type_name_clash_p(string_to_symbol(xae_base_name(low))))) ||
            al_truthy(&(xae_t15_kw_sym_p(xae_base_name(low)))) ||
            (!al_truthy(&(xae_qual_name_ok_p(low))))) {
            xae_raise(concat("Trait error: invalid trait name ", low))
        } else if (!((xae_lookup_trait(low, smap)).is_none())) {
            xae_raise(concat("Trait error: duplicate trait ", low))
        } else if ((!((smap.get(string_to_symbol(concat("__stype:", low)))).is_none())) ||
            (!((smap.get(string_to_symbol(concat("__dtype:", low)))).is_none())) ||
            (!((xae_lookup_alias(low, smap)).is_none()))) {
            xae_raise(concat("Trait error: trait ", low, " conflicts with an existing type"))
        } else {
            (low, xae_t15_parse_trait_tparams(tail(hdr), low, HashMap::new(), None))
        }
    }
}

/// Maps each argument symbol of a supertrait entry `(Super tp1 ...)` to its 0-based index in `tps`.
// local
fn xae_t15_super_arg_idxs(args: Val, tps: Val, sn: String, tname: String, acc: Val) -> Val {
    if (!pairp(args)) {
        reverse(acc)
    } else {
        let a = head(args);
        let alow = (if (symbolp(a) && (!a.is_none())) { string_downcase(a.to_string()) } else { "" });
        let idx = xae_str_index(alow, tps, 0);
        if (idx < 0) {
            xae_raise(concat("Trait error: supertrait ", sn, " of trait ", tname, " must be applied to type parameters of ", tname))
        } else {
            xae_t15_super_arg_idxs(tail(args), tps, sn, tname, cons(idx, acc))
        }
    }
}

/// Parses multi-parameter `:super` entries into `(values super-names super-maps)` where each map is `(super . idx-list)`.
// local
fn xae_t15_parse_supers(es: Val, tname: String, tps: Val, smap: Val, seen: Val, nacc: Val, macc: Val) -> Val {
    if (!pairp(es)) {
        (reverse(nacc), reverse(macc))
    } else {
        let e = head(es);
        if (!(pairp(e) &&
            al_truthy(&(xae_proper_list_p(e))) &&
            symbolp(head(e)) &&
            (!head(e).is_none()) &&
            pairp(tail(e)))) {
            xae_raise(concat("Trait error: malformed supertrait ", xae_format_sexp(e), " in trait ", tname))
        } else {
            let sn = string_downcase(head(e).to_string());
            let strec = xae_lookup_trait(sn, smap);
            let want = (if strec.is_none() { 0 } else { xae_proper_list_len_loop(xae_t15_trec_tps(strec), 0) });
            let got = xae_proper_list_len_loop(tail(e), 0);
            if (sn == tname) {
                xae_raise(concat("Trait error: supertrait cycle: ", tname, " -> ", tname))
            } else if strec.is_none() {
                xae_raise(concat("Trait error: unknown supertrait ", sn, " of trait ", tname))
            } else if (!(want == got)) {
                xae_raise(concat("Type error: trait ", sn, " expects ", want.to_string(), " type arguments, got ", got.to_string()))
            } else {
                let idxs = xae_t15_super_arg_idxs(tail(e), tps, sn, tname, None);
                let skey = concat(sn, ":", xae_format_sexp(idxs));
                if seen.contains_key(skey) {
                    xae_raise(concat("Trait error: duplicate supertrait ", sn, " in trait ", tname))
                } else {
                    xae_t15_parse_supers(tail(es), tname, tps, smap, map_put(seen, skey, true), (if al_truthy(&(xae_eff_member_p(sn, nacc))) { nacc } else { cons(sn, nacc) }), cons(cons(sn, idxs), macc))
                }
            }
        }
    }
}

/// Splits a trait's body items into `(values assoc-entries method-entries)`.
// local
fn xae_t15_split_trait_items(items: Val, aacc: Val, macc: Val) -> Val {
    if (!pairp(items)) {
        (reverse(aacc), reverse(macc))
    } else if al_truthy(&(xae_t15_assoc_form_p(head(items)))) {
        xae_t15_split_trait_items(tail(items), cons(head(items), aacc), macc)
    } else {
        xae_t15_split_trait_items(tail(items), aacc, cons(head(items), macc))
    }
}

/// Parses and validates `(:type Name Bound ...)` entries against the program-wide trait member namespace.
// local
fn xae_t15_parse_assocs(aes: Val, tname: String, tps: Val, tpset: Val, smap: Val, seen: Val, acc: Val) -> Val {
    if (!pairp(aes)) {
        reverse(acc)
    } else {
        let a = head(aes);
        if (!(al_truthy(&(xae_proper_list_p(a))) &&
            pairp(tail(a)) &&
            symbolp(head(tail(a))) &&
            (!head(tail(a)).is_none()))) {
            xae_raise(concat("Trait error: malformed associated type ", xae_format_sexp(a), " in trait ", tname))
        } else {
            let raw = head(tail(a)).to_string();
            let _sp = xae_t15_chk_no_lead_space(raw);
            let anm = string_downcase(raw);
            let base = xae_base_name(anm);
            let bnds = xae_t15_parse_assoc_bounds(tail(tail(a)), anm, tname, smap, None);
            if (al_truthy(&(xae_sym_bang_p(head(tail(a))))) ||
                al_truthy(&(xae_t15_kw_sym_p(base))) ||
                (!al_truthy(&(xae_qual_name_ok_p(anm))))) {
                xae_raise(concat("Trait error: invalid associated type name ", anm, " in trait ", tname))
            } else if (!(al_truthy(&(xae_t15r_assoc_clash(anm, tname, tpset, smap, seen))))) {
                None
            } else {
                xae_t15_parse_assocs(tail(aes), tname, tps, tpset, smap, map_put(seen, anm, true), cons(vec![anm, bnds], acc))
            }
        }
    }
}

/// Validates single-parameter trait bounds listed on `(:type Name Bound ...)`.
// local
fn xae_t15_parse_assoc_bounds(bs: Val, anm: String, tname: String, smap: Val, acc: Val) -> Val {
    if (!pairp(bs)) {
        reverse(acc)
    } else {
        let b = head(bs);
        if (!(symbolp(b) && (!b.is_none()))) {
            xae_raise(concat("Trait error: invalid bound on associated type ", anm, " in trait ", tname))
        } else {
            let bn = string_downcase(b.to_string());
            let btrec = xae_lookup_trait(bn, smap);
            if (btrec.is_none() || al_truthy(&(xae_t15_mp_trait_p(btrec)))) {
                xae_raise(concat("Trait error: associated type bound ", bn, " on ", anm, " must be a 1-parameter trait"))
            } else {
                xae_t15_parse_assoc_bounds(tail(bs), anm, tname, smap, cons(bn, acc))
            }
        }
    }
}

/// Rewrites bare associated type names `Elem` inside a trait into explicit projections `(Elem tp1 ... tpN)`.
// local
fn xae_t15_expand_bare_assoc(texpr: Val, amap: Val, tps: Val) -> Val {
    if (symbolp(texpr) && (!texpr.is_none()) && amap.contains_key(string_downcase(texpr.to_string()))) {
        cons(texpr, xae_t15_syms_of_strs(tps, None))
    } else if (pairp(texpr) && al_truthy(&(xae_proper_list_p(texpr)))) {
        let h = head(texpr);
        if (symbolp(h) && (!h.is_none()) && amap.contains_key(string_downcase(h.to_string()))) {
            cons(h, xae_t15_expand_bare_assoc_list(tail(texpr), amap, tps, None))
        } else {
            cons(
                xae_t15_expand_bare_assoc(h, amap, tps),
                xae_t15_expand_bare_assoc_list(tail(texpr), amap, tps, None)
            )
        }
    } else {
        texpr
    }
}

/// Helper mapping `xae-t15-expand-bare-assoc` over a list.
// local
fn xae_t15_expand_bare_assoc_list(xs: Val, amap: Val, tps: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        xae_t15_expand_bare_assoc_list(tail(xs), amap, tps, cons(xae_t15_expand_bare_assoc(head(xs), amap, tps), acc))
    }
}

/// Converts a list of lowercase strings into symbols.
// local
fn xae_t15_syms_of_strs(ss: Val, acc: Val) -> Val {
    if ss.is_none() {
        reverse(acc)
    } else {
        xae_t15_syms_of_strs(tail(ss), cons(string_to_symbol(head(ss)), acc))
    }
}

/// Builds a lowercase-name map of associated types declared by a trait (plus its supertraits).
// local
fn xae_t15_assoc_map(assocs: Val, acc: Val) -> Val {
    if (!pairp(assocs)) {
        acc
    } else {
        xae_t15_assoc_map(tail(assocs), map_put(acc, al_at(head(assocs), 0), true))
    }
}

/// True when `tp` appears in `texpr` outside associated-type projection arguments.
// local
fn xae_t15_mentions_tp_outside_proj_p(texpr: Val, tp: String, smap: Val) -> bool {
    if (symbolp(texpr) && (!texpr.is_none())) {
        (string_downcase(texpr.to_string()) == tp)
    } else if al_truthy(&(xae_t15_quote_or_eff_p(texpr))) {
        None
    } else if (pairp(texpr) && symbolp(head(texpr)) && (!head(texpr).is_none())) {
        let hs = string_downcase(head(texpr).to_string());
        if (!((xae_t15_lookup_assoc(hs, smap)).is_none())) {
            None
        } else if al_truthy(&(xae_t15_record_head_p(hs))) {
            xae_t15_rec_fields_mention_tp_p(al_at(xae_t15_parse_record(texpr), 1), tp, smap)
        } else {
            xae_t15_list_mentions_tp_p(tail(texpr), tp, smap)
        }
    } else if pairp(texpr) {
        al_or(
            xae_t15_mentions_tp_outside_proj_p(head(texpr), tp, smap),
            || xae_t15_mentions_tp_outside_proj_p(tail(texpr), tp, smap)
        )
    } else {
        None
    }
}

/// True for a quoted singleton or capability list that carries no type variables.
// local
fn xae_t15_quote_or_eff_p(x: Val) -> bool {
    al_or(xae_t12_quote_type_p(x), || xae_sym_bang_p(x))
}

/// Checks whether any field type of a parsed record mentions `tp` outside projections.
// local
fn xae_t15_rec_fields_mention_tp_p(fields: Val, tp: String, smap: Val) -> bool {
    if fields.is_none() {
        None
    } else if al_truthy(&(xae_t15_mentions_tp_outside_proj_p(al_at(head(fields), 2), tp, smap))) {
        true
    } else {
        xae_t15_rec_fields_mention_tp_p(tail(fields), tp, smap)
    }
}

/// Checks whether any element of `xs` mentions `tp` outside projections.
// local
fn xae_t15_list_mentions_tp_p(xs: Val, tp: String, smap: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xae_t15_mentions_tp_outside_proj_p(head(xs), tp, smap))) {
        true
    } else {
        xae_t15_list_mentions_tp_p(tail(xs), tp, smap)
    }
}

/// Checks that a trait method mentions every trait type parameter outside projection arguments.
// local
fn xae_t15_chk_method_mentions_all(tps: Val, params: Val, ret: Val, mlow: String, tname: String, smap: Val) -> bool {
    if (!pairp(tps)) {
        true
    } else {
        let tp = head(tps);
        let ptys = xae_t15_param_tys(params, None);
        let ok = al_or(
            xae_t15_list_mentions_tp_p(ptys, tp, smap),
            || xae_t15_mentions_tp_outside_proj_p(ret, tp, smap)
        );
        if (!al_truthy(&(ok))) {
            xae_raise(concat("Trait error: method ", mlow, " of trait ", tname, " does not mention type parameter ", tp))
        } else {
            xae_t15_chk_method_mentions_all(tail(tps), params, ret, mlow, tname, smap)
        }
    }
}

/// Extracts raw parameter type expressions from `((x T) ...)`.
// local
fn xae_t15_param_tys(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        xae_t15_param_tys(tail(ps), cons(
            (if (pairp(head(ps)) && pairp(tail(head(ps)))) { head(tail(head(ps))) } else { sym("any") }),
            acc
        ))
    }
}

/// Rewrites bare associated type names across a `((x T) ...)` parameter list.
// local
fn xae_t15_expand_params_assoc(ps: Val, amap: Val, tps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        let p = head(ps);
        xae_t15_expand_params_assoc(tail(ps), amap, tps, cons(
            if (pairp(p) && pairp(tail(p))) {
                vec![head(p), xae_t15_expand_bare_assoc(head(tail(p)), amap, tps)]
            } else {
                p
            },
            acc
        ))
    }
}

/// Parses one Wave-T15 trait method (signature or default body) under N >= 1 type parameters and associated types.
// local
fn xae_t15_parse_trait_method(item: Val, tname: String, tps: Val, tpset: Val, amap: Val, seen: Val, smap: Val) -> Val {
    let is_def = (if pairp(item) { xae_impl_def_head_p(head(item)) } else { None });
    let msig = (if al_truthy(&(is_def)) { tail(item) } else { item });
    let n = (if pairp(msig) { xae_proper_list_len_loop(msig, 0) } else { -1 });
    if ((!pairp(msig)) || (!symbolp(head(msig))) || head(msig).is_none()) {
        xae_raise(concat("Trait error: malformed method signature in trait ", tname))
    } else {
        let mraw = head(msig).to_string();
        let mlow = string_downcase(mraw);
        let params0 = (if (n >= 2) { head(tail(msig)) } else { None });
        let arrow = (if (n >= 3) { nth(2, msig) } else { None });
        let ret0 = (if (n >= 4) { nth(3, msig) } else { None });
        let tail_2 = (if (n >= 4) { tail(tail(tail(tail(msig)))) } else { None });
        let has_eff = (if pairp(tail_2) { xae_trait_cap_form_p(head(tail_2)) } else { None });
        let eff = (if al_truthy(&(has_eff)) { head(tail_2) } else { None });
        let rest = (if al_truthy(&(has_eff)) { tail(tail_2) } else { tail_2 });
        let owner = xae_trait_of_method(mlow, smap);
        if ((mraw.len() == 0) ||
            (!al_truthy(&(xae_qual_name_ok_p(mlow)))) ||
            al_truthy(&(xae_sym_bang_p(head(msig))))) {
            xae_raise(concat("Trait error: invalid method name ", mlow, " in trait ", tname))
        } else if (seen.contains_key(mlow) ||
            (!owner.is_none()) ||
            (!((smap.get(string_to_symbol(concat("__trait_at:", mlow)))).is_none()))) {
            xae_raise(concat("Trait error: method ", mlow, " of trait ", tname, " collides with an existing trait member"))
        } else if ((n < 4) || (!symbolp(arrow)) || (!(string_downcase(arrow.to_string()) == "->"))) {
            xae_raise(concat("Trait error: method ", mlow, " of trait ", tname, " must declare a return type"))
        } else if (xae_proper_list_len_loop(params0, 0) < 1) {
            xae_raise(concat("Trait error: method ", mlow, " of trait ", tname, " requires at least 1 parameter"))
        } else if al_truthy(&(xae_params_bind_result_p(params0))) {
            xae_raise(concat("Trait error: method ", mlow, " of trait ", tname, " may not name a parameter result"))
        } else {
            let _rn = xae_chk_reserved_name(string_to_symbol(mlow));
            let _ef = xae_t18b_chk_method_eff(eff, HashMap::new(), mlow, tname);
            let params = xae_t15_expand_params_assoc(params0, amap, tps, None);
            let ret = xae_t15_expand_bare_assoc(ret0, amap, tps);
            let _pc = xae_trait_chk_params(params, mlow, tname, smap, tpset);
            let _rc = xae_validate_and_expand_ret_type(ret, smap, tpset, HashMap::new());
            let _uq = xae_trait_chk_unique(params, ret, mlow, tname);
            let _mn = xae_t15_chk_method_mentions_all(tps, params, ret, mlow, tname, smap);
            let self_ = {
                let si = xae_trait_self_idx(params, head(tps), 0);
                if (si < 0) {
                    0
                } else {
                    si
                }
            };
            let ar = xae_proper_list_len_loop(params, 0);
            if al_truthy(&(is_def)) {
                let (ctrs, body) = xae_trait_split_ctrs(rest, None);
                if (!pairp(body)) {
                    xae_raise(concat("Trait error: default method ", mlow, " of trait ", tname, " has an empty body"))
                } else {
                    vec![mlow, params, ret, eff, self_, ar, ctrs, vec![head(item), body]]
                }
            } else {
                xae_trait_chk_contracts(rest, mlow, tname);
                vec![mlow, params, ret, eff, self_, ar, rest]
            }
        }
    }
}

/// Parses all method entries of a Wave-T15 trait.
// local
fn xae_t15_parse_trait_methods(ms: Val, tname: String, tps: Val, tpset: Val, amap: Val, seen: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(ms)) {
        reverse(acc)
    } else {
        let rec = xae_t15_parse_trait_method(head(ms), tname, tps, tpset, amap, seen, smap);
        xae_t15_parse_trait_methods(tail(ms), tname, tps, tpset, amap, map_put(seen, al_at(rec, 0), true), smap, cons(rec, acc))
    }
}

/// Registers each associated type of a trait in `smap` under `__trait_at:<name>`.
// local
fn xae_t15_reg_assocs(assocs: Val, tname: String, ar: i64, smap: Val) -> Val {
    if (!pairp(assocs)) {
        smap
    } else {
        let a = head(assocs);
        xae_t15_reg_assocs(tail(assocs), tname, ar, map_put(smap, string_to_symbol(concat("__trait_at:", al_at(a, 0))), vec![tname, ar, al_at(a, 1)]))
    }
}

/// Evaluates a Wave-T15 multi-parameter or associated-type `(trait (Name tp1 ...) [:super ...] ...)` declaration.
pub fn xae_t15_eval_trait(args: Val, genv: Val) -> Val {
    let smap = xae_genv_structs(genv);
    let (tname, tps) = xae_t15_parse_trait_hdr(head(args), smap);
    let tpset = xae_tparam_set(tps, HashMap::new());
    let body = tail(args);
    let has_sup = (if pairp(body) { xae_super_kw_p(head(body)) } else { None });
    let sup_es = if al_truthy(&(has_sup)) {
        if (!pairp(tail(body))) {
            xae_raise(concat("Trait error: :super of trait ", tname, " names no supertrait"))
        } else {
            {
                let es = xae_super_spec_entries(head(tail(body)));
                if es.is_none() {
                    xae_raise(concat("Trait error: malformed :super clause in trait ", tname))
                } else {
                    es
                }
            }
        }
    } else {
        None
    };
    let raw_items = (if al_truthy(&(has_sup)) { tail(tail(body)) } else { body });
    let (sups, smaps) = xae_t15_parse_supers(sup_es, tname, tps, smap, HashMap::new(), None, None);
    let (aes, mitems) = xae_t15_split_trait_items(raw_items, None, None);
    if (mitems.is_none() && sups.is_none() && aes.is_none()) {
        xae_raise(concat("Trait error: trait ", tname, " declares no methods"))
    } else {
        let assocs = xae_t15_parse_assocs(aes, tname, tps, tpset, smap, HashMap::new(), None);
        let smap1 = xae_t15_reg_assocs(assocs, tname, xae_proper_list_len_loop(tps, 0), smap);
        let amap = xae_t15_assoc_map(assocs, HashMap::new());
        let ms = xae_t15_parse_trait_methods(mitems, tname, tps, tpset, amap, HashMap::new(), smap1, None);
        let _mm = xae_trait_chk_method_mods(ms, tname);
        let _fr = xae_trait_chk_free(ms, tname, genv);
        let trec = vec![tname, head(tps), ms, sups, tps, assocs, smaps];
        let g1 = xae_genv_with_structs(
            genv,
            map_put(map_put(smap1, sym("__xat_any_trait"), true), xae_trait_key(tname), trec)
        );
        let g2 = xae_trait_register_methods(ms, tname, g1);
        (string_to_symbol(tname), g2)
    }
}

/// Canonical tuple key string for an N-ary concrete impl target tuple (`(i64 str)` -> `"(i64 str)"`).
pub fn xae_t15_tuple_key(tys: Val) -> String {
    if (pairp(tys) && tail(tys).is_none()) {
        head(tys)
    } else {
        concat("(", string_join(tys, " "), ")")
    }
}

/// Splits an impl's member forms into `(values assoc-bindings def-forms)`.
// local
fn xae_t15_split_impl_items(items: Val, bacc: Val, dacc: Val) -> Val {
    if (!pairp(items)) {
        (reverse(bacc), reverse(dacc))
    } else if al_truthy(&(xae_t15_assoc_form_p(head(items)))) {
        xae_t15_split_impl_items(tail(items), cons(head(items), bacc), dacc)
    } else {
        xae_t15_split_impl_items(tail(items), bacc, cons(head(items), dacc))
    }
}

/// True when `texpr` contains any `!`-prefixed uniqueness annotation (ignoring concrete effects in `(fn ... eff)`).
// local
fn xae_t15_has_uniq_bang_p(texpr: Val) -> bool {
    if symbolp(texpr) {
        if al_truthy(&(xae_sym_bang_p(texpr))) {
            (
                (!(al_truthy(&(xae_cap_name_valid_p((&string_downcase(texpr.to_string())[1..texpr.to_string().len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))))) &&
                (!(string_downcase(texpr.to_string()) == "!pure"))
            )
        } else {
            None
        }
    } else if (pairp(texpr) && symbolp(head(texpr)) && (!head(texpr).is_none())) {
        let hs = string_downcase(head(texpr).to_string());
        if al_truthy(&(xae_sym_bang_p(head(texpr)))) {
            true
        } else if ((hs == "fn") || (hs == "function")) {
            if pairp(tail(texpr)) {
                if pairp(tail(tail(texpr))) {
                    al_or(xae_t15_list_has_uniq_p(head(tail(texpr))), || xae_t15_has_uniq_bang_p(nth(2, texpr)))
                } else {
                    None
                }
            } else {
                None
            }
        } else if (hs == "quote") {
            None
        } else {
            xae_t15_list_has_uniq_p(tail(texpr))
        }
    } else if pairp(texpr) {
        al_or(xae_t15_has_uniq_bang_p(head(texpr)), || xae_t15_has_uniq_bang_p(tail(texpr)))
    } else {
        None
    }
}

/// Checks `xae-t15-has-uniq-bang-p` over a list of type expressions.
// local
fn xae_t15_list_has_uniq_p(xs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xae_t15_has_uniq_bang_p(head(xs)))) {
        true
    } else {
        xae_t15_list_has_uniq_p(tail(xs))
    }
}

/// Rejects any refined alias or inline refinement inside an associated type binding.
// local
fn xae_t15_chk_assoc_no_refine(texpr: Val, anm: String, smap: Val, tpset: Val) -> bool {
    if symbolp(texpr) {
        let low = string_downcase(texpr.to_string());
        if ((!tpset.contains_key(low)) && (!((xae_t12_refine_of(texpr, smap, tpset)).is_none()))) {
            xae_raise(concat("Type error: associated type ", anm, " cannot be bound to the refined alias ", texpr.to_string(), "; bind its base type"))
        } else {
            true
        }
    } else if al_truthy(&(xae_t12_refine_p(texpr, smap, tpset))) {
        xae_raise(concat("Type error: associated type ", anm, " cannot be bound to a refined type; bind its base type"))
    } else if pairp(texpr) {
        xae_t15_chk_assoc_no_refine(head(texpr), anm, smap, tpset);
        xae_t15_chk_assoc_no_refine(tail(texpr), anm, smap, tpset)
    } else {
        true
    }
}

/// Validates and collects `(:type Name T)` bindings for an impl, checking completeness, no `!`, no undeclared vars, no refinements.
// local
fn xae_t15_parse_impl_assocs(bs: Val, trec: Val, tname: String, key: String, tpset: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(bs)) {
        xae_t15_chk_all_assocs_bound(xae_t15_trec_assocs(trec), acc, tname, key)
    } else {
        let b = head(bs);
        if (!(al_truthy(&(xae_proper_list_p(b))) &&
            (xae_proper_list_len_loop(b, 0) == 3) &&
            symbolp(head(tail(b))) &&
            (!head(tail(b)).is_none()))) {
            xae_raise(concat("Impl error: malformed associated type binding ", xae_format_sexp(b), " in impl ", tname))
        } else {
            let anm = string_downcase(head(tail(b)).to_string());
            let ty = nth(2, b);
            let decl = xae_t15_find_assoc(xae_t15_trec_assocs(trec), anm);
            if decl.is_none() {
                xae_raise(concat("Impl error: trait ", tname, " has no associated type ", anm))
            } else if acc.contains_key(anm) {
                xae_raise(concat("Impl error: duplicate binding for associated type ", anm, " in impl ", tname))
            } else if (al_truthy(&(xae_t15r_chk_binding(ty, ty, smap))) && al_truthy(&(xae_t15_has_uniq_bang_p(ty)))) {
                xae_raise(concat("Type error: associated type ", anm, " cannot be bound to a unique type"))
            } else {
                xae_validate_type_expr(ty, smap, tpset, HashMap::new(), None, None);
                xae_t15_chk_assoc_no_refine(ty, anm, smap, tpset);
                xae_t15_parse_impl_assocs(tail(bs), trec, tname, key, tpset, smap, map_put(acc, anm, ty))
            }
        }
    }
}

/// Finds an associated type record `#(name bounds)` in a trait's assoc list, or nil.
// local
fn xae_t15_find_assoc(assocs: Val, nm: String) -> Val {
    if (!pairp(assocs)) {
        None
    } else if ((al_at(head(assocs), 0) == nm) || (xae_base_name(al_at(head(assocs), 0)) == xae_base_name(nm))) {
        head(assocs)
    } else {
        xae_t15_find_assoc(tail(assocs), nm)
    }
}

/// Verifies every associated type declared by `tname` is bound in `bmap`.
// local
fn xae_t15_chk_all_assocs_bound(assocs: Val, bmap: Val, tname: String, key: String) -> Val {
    if (!pairp(assocs)) {
        bmap
    } else {
        let anm = al_at(head(assocs), 0);
        if (bmap.contains_key(anm) || bmap.contains_key(xae_base_name(anm))) {
            xae_t15_chk_all_assocs_bound(tail(assocs), bmap, tname, key)
        } else {
            xae_raise(concat("Impl error: impl of trait ", tname, " for ", key, " does not bind associated type ", anm))
        }
    }
}

/// Validates concrete impl target types `T1 ... Tn`, rejecting structural records and unknown types.
// local
fn xae_t15_chk_conc_targets(ts: Val, tname: String, smap: Val, acc: Val) -> Val {
    if (!pairp(ts)) {
        reverse(acc)
    } else {
        let t0 = head(ts);
        let et = xae_expand_type(t0, smap, HashMap::new(), HashMap::new(), HashMap::new());
        if al_truthy(&(xae_t15_record_form_p(et))) {
            xae_raise("Impl error: a structural record type cannot be an impl target; wrap it in a struct")
        } else if (!(symbolp(t0) && (!t0.is_none()))) {
            xae_raise(concat("Impl error: invalid target type ", xae_format_sexp(t0), " for trait ", tname))
        } else {
            let ty = string_downcase(t0.to_string());
            if (!(al_truthy(&(xae_impl_target_ok_p(ty, smap))))) {
                xae_raise(concat("Impl error: invalid target type ", ty, " for trait ", tname))
            } else {
                xae_t15_chk_conc_targets(tail(ts), tname, smap, cons(ty, acc))
            }
        }
    }
}

/// Parses one position of a parameterized impl target tuple into `(conc ty)`, `(ctor head vars)`, or `(var v)`.
// local
fn xae_t15_parse_pat_pos(p: Val, tpset: Val, tname: String, smap: Val, seen: Val) -> Val {
    if (symbolp(p) && (!p.is_none())) {
        let low = string_downcase(p.to_string());
        if tpset.contains_key(low) {
            if seen.contains_key(low) {
                xae_raise(concat("Impl error: impl variable ", low, " occurs twice in the target of trait ", tname))
            } else {
                (vec![sym("var"), low], map_put(seen, low, true), None)
            }
        } else if al_truthy(&(xae_t15_record_form_p(xae_expand_type(p, smap, HashMap::new(), HashMap::new(), HashMap::new())))) {
            xae_raise("Impl error: a structural record type cannot be an impl target; wrap it in a struct")
        } else if al_truthy(&(xae_impl_target_ok_p(low, smap))) {
            (vec![sym("conc"), low], seen, true)
        } else {
            xae_raise(concat("Impl error: invalid target type ", low, " for trait ", tname))
        }
    } else if (pairp(p) && al_truthy(&(xae_proper_list_p(p))) && symbolp(head(p)) && (!head(p).is_none())) {
        let ctor = string_downcase(head(p).to_string());
        if al_truthy(&(xae_t15_record_head_p(ctor))) {
            xae_raise("Impl error: a structural record type cannot be an impl target; wrap it in a struct")
        } else {
            let (kind, arity) = xae_impl_par_ctor(ctor, smap);
            if (kind == "") {
                xae_raise(concat("Impl error: invalid target type ", xae_format_sexp(p), " for trait ", tname))
            } else if (!(xae_proper_list_len_loop(tail(p), 0) == arity)) {
                xae_raise(concat("Impl error: target type ", xae_format_sexp(p), " of impl ", tname, " expects ", arity.to_string(), " type arguments"))
            } else {
                let (vars, seen2) = xae_t15_parse_ctor_vars(tail(p), tpset, tname, seen, None);
                (vec![sym("ctor"), ctor, vars], seen2, true)
            }
        }
    } else {
        xae_raise(concat("Impl error: invalid target type ", xae_format_sexp(p), " for trait ", tname))
    }
}

/// Validates constructor pattern arguments are distinct impl type variables.
// local
fn xae_t15_parse_ctor_vars(args: Val, tpset: Val, tname: String, seen: Val, acc: Val) -> Val {
    if (!pairp(args)) {
        (reverse(acc), seen)
    } else {
        let a = head(args);
        if (!(symbolp(a) && (!a.is_none()))) {
            xae_raise(concat("Impl error: invalid pattern argument ", xae_format_sexp(a), " in impl ", tname))
        } else {
            let low = string_downcase(a.to_string());
            if (!tpset.contains_key(low)) {
                xae_raise(concat("Impl error: undeclared impl variable ", low, " in target of trait ", tname))
            } else if seen.contains_key(low) {
                xae_raise(concat("Impl error: impl variable ", low, " occurs twice in the target of trait ", tname))
            } else {
                xae_t15_parse_ctor_vars(tail(args), tpset, tname, map_put(seen, low, true), cons(low, acc))
            }
        }
    }
}

/// Parses all target positions of a parameterized impl, verifying linearity and at least one anchored position.
// local
fn xae_t15_parse_pat_tuple(ps: Val, tpset: Val, tname: String, smap: Val, seen: Val, anchored: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        if (!al_truthy(&(anchored))) {
            xae_raise(concat("Impl error: impl of ", tname, " must anchor at least one position"))
        } else {
            (reverse(acc), seen)
        }
    } else {
        let (pat, seen2, anch2) = xae_t15_parse_pat_pos(head(ps), tpset, tname, smap, seen);
        xae_t15_parse_pat_tuple(tail(ps), tpset, tname, smap, seen2, (if al_truthy(&(anchored)) { anchored } else { anch2 }), cons(pat, acc))
    }
}

/// True when two target pattern positions unify (var with anything, conc with equal conc, ctor with equal head).
// local
fn xae_t15_pat_pos_overlap_p(p1: Val, p2: Val) -> bool {
    let k1 = al_at(p1, 0);
    let k2 = al_at(p2, 0);
    if (al_eq(k1, sym("var")) || al_eq(k2, sym("var"))) {
        true
    } else if (al_eq(k1, sym("conc")) && al_eq(k2, sym("conc"))) {
        (al_at(p1, 1) == al_at(p2, 1))
    } else if (al_eq(k1, sym("ctor")) && al_eq(k2, sym("ctor"))) {
        (al_at(p1, 1) == al_at(p2, 1))
    } else {
        None
    }
}

/// True when two target pattern tuples of equal arity overlap position-wise.
// local
fn xae_t15_pat_tuple_overlap_p(ts1: Val, ts2: Val) -> bool {
    if (ts1.is_none() && ts2.is_none()) {
        true
    } else if (ts1.is_none() || ts2.is_none()) {
        None
    } else if al_truthy(&(xae_t15_pat_pos_overlap_p(head(ts1), head(ts2)))) {
        xae_t15_pat_tuple_overlap_p(tail(ts1), tail(ts2))
    } else {
        None
    }
}

/// Checks that a new impl's pattern tuple does not overlap any previously registered impl of `tname` (`key` is the
/// new impl's target display, used only in the diagnostic).
// local
fn xae_t15_chk_overlap(pats: Val, key: String, tname: String, smap: Val) -> bool {
    xae_t15_chk_overlap_loop(al_map_get_or(smap, string_to_symbol(concat("__impl_pats:", tname)), None), pats, key, tname)
}

/// Walks existing registered impl entries `#(key pats ...)` checking for position-wise overlap.
// local
fn xae_t15_chk_overlap_loop(entries: Val, pats: Val, key: String, tname: String) -> bool {
    if (!pairp(entries)) {
        true
    } else {
        let e = head(entries);
        if al_truthy(&(xae_t15_pat_tuple_overlap_p(pats, al_at(e, 1)))) {
            xae_raise(concat("Impl error: overlapping impls of trait ", tname, " for ", xae_t15r_tgt_disp(al_at(e, 4)), " and ", key))
        } else {
            xae_t15_chk_overlap_loop(tail(entries), pats, key, tname)
        }
    }
}

/// Formats a pattern tuple into a unique canonical key string (N = 1 constructor uses bare head for Wave-T11 parity).
// local
fn xae_t15_pat_key(pats: Val, acc: Val) -> String {
    if (acc.is_none() &&
        pairp(pats) &&
        tail(pats).is_none() &&
        al_eq(al_at(head(pats), 0), sym("ctor"))) {
        al_at(head(pats), 1)
    } else if (!pairp(pats)) {
        xae_t15_tuple_key(reverse(acc))
    } else {
        let p = head(pats);
        xae_t15_pat_key(tail(pats), cons(
            (if al_eq(al_at(p, 0), sym("conc")) { al_at(p, 1) } else { (if al_eq(al_at(p, 0), sym("var")) { "_" } else { concat("(", al_at(p, 1), ")") }) }),
            acc
        ))
    }
}

/// Substitutes multiple trait type parameters and associated type bindings inside a surface type expression.
// local
fn xae_t15_subst_many(texpr: Val, submap: Val) -> Val {
    if (symbolp(texpr) && (!texpr.is_none())) {
        let low = string_downcase(texpr.to_string());
        if submap.contains_key(low) {
            submap.get(low)
        } else {
            texpr
        }
    } else if (pairp(texpr) && symbolp(head(texpr)) && (!head(texpr).is_none())) {
        let h = string_downcase(head(texpr).to_string());
        if submap.contains_key(concat("at:", h)) {
            submap.get(concat("at:", h))
        } else {
            cons(head(texpr), xae_t15_subst_many_list(tail(texpr), submap, None))
        }
    } else if pairp(texpr) {
        cons(xae_t15_subst_many(head(texpr), submap), xae_t15_subst_many(tail(texpr), submap))
    } else {
        texpr
    }
}

/// Helper mapping `xae-t15-subst-many` over a list.
// local
fn xae_t15_subst_many_list(xs: Val, submap: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        xae_t15_subst_many_list(tail(xs), submap, cons(xae_t15_subst_many(head(xs), submap), acc))
    }
}

/// Builds a substitution map from trait parameter names + associated type bindings to target types.
// local
fn xae_t15_build_submap(tps: Val, targets: Val, abinds: Val, acc: Val) -> Val {
    if ((!pairp(tps)) || (!pairp(targets))) {
        xae_t15_add_assoc_subs(map_keys(abinds), abinds, acc)
    } else {
        xae_t15_build_submap(tail(tps), tail(targets), abinds, map_put(acc, head(tps), head(targets)))
    }
}

/// Adds `at:<assoc>` and bare `<assoc>` entries from an impl's associated type binding map.
// local
fn xae_t15_add_assoc_subs(ks: Val, abinds: Val, acc: Val) -> Val {
    if (!pairp(ks)) {
        acc
    } else {
        let k = head(ks);
        let v = abinds.get(k);
        let b = xae_base_name(k);
        xae_t15_add_assoc_subs(tail(ks), abinds, map_put(map_put(map_put(map_put(acc, k, v), concat("at:", k), v), b, v), concat("at:", b), v))
    }
}

/// Compiles and installs each `(def m ...)` method of a Wave-T15 impl into `genv`, returning `(values tbl genv)`.
// local
fn xae_t15_install_impl_defs(dfs: Val, trec: Val, tname: String, key: String, btp: Val, abinds: Val, genv: Val, tbl: Val) -> Val {
    if (!pairp(dfs)) {
        (tbl, genv)
    } else {
        let d = head(dfs);
        if (!(pairp(d) &&
            al_truthy(&(xae_proper_list_p(d))) &&
            al_truthy(&(xae_impl_def_head_p(head(d)))) &&
            pairp(tail(d)) &&
            symbolp(head(tail(d))) &&
            (!head(tail(d)).is_none()))) {
            xae_raise(concat("Impl error: malformed method definition in impl of trait ", tname))
        } else {
            let mlow = string_downcase(head(tail(d)).to_string());
            let rec = xae_trait_method_rec(al_at(trec, 2), mlow);
            if rec.is_none() {
                xae_raise(concat("Impl error: trait ", tname, " has no method ", mlow))
            } else {
                let mnm = al_at(rec, 0);
                let params_raw = nth(2, d);
                let after = tail(tail(tail(d)));
                let has_ret = xae_return_arrow_p(after);
                let rawret = (if al_truthy(&(has_ret)) { xae_return_type_with_body(after, "impl") } else { None });
                let after1 = (if al_truthy(&(has_ret)) { tail(tail(after)) } else { after });
                let rem = xae_split_defun_cap(after1, HashMap::new());
                let cinfo = xae_split_contracts_loop(rem, None, None, None);
                let body = al_at(cinfo, 3);
                let smap = xae_genv_structs(genv);
                let pinfo = xae_parse_params_with_reqs(params_raw, "impl", smap, btp, HashMap::new());
                let params = al_at(pinfo, 0);
                let preqs = append(al_at(pinfo, 1), al_at(cinfo, 0));
                let clo = xae_make_clo_trc(
                    params,
                    body,
                    None,
                    genv,
                    concat(tname, ":", key, ":", mnm),
                    preqs,
                    al_at(cinfo, 1),
                    al_at(cinfo, 2),
                    xae_opt_pts(xae_params_ptypes(params_raw, btp, smap)),
                    (if al_truthy(&(has_ret)) { xae_ret_marker(rawret, btp, smap) } else { None }),
                    al_at(pinfo, 2),
                    xae_caps_of_def(
                        after1,
                        HashMap::new(),
                        None,
                        (if al_truthy(&(has_ret)) { has_ret } else { xae_caps_typed_params_p(params_raw) }),
                        params_raw,
                        None
                    )
                );
                let ng = xae_env_define_global(xae_impl_fn_sym(tname, key, mnm), clo, genv);
                xae_t15_install_impl_defs(tail(dfs), trec, tname, key, btp, abinds, ng, map_put(tbl, string_to_symbol(mnm), true))
            }
        }
    }
}

/// Installs trait default methods omitted by a Wave-T15 impl after substituting target types and associated bindings.
// local
fn xae_t15_fill_defaults(ms: Val, tname: String, key: String, submap: Val, btp: Val, genv: Val, tbl: Val) -> Val {
    if (!pairp(ms)) {
        (tbl, genv)
    } else {
        let rec = head(ms);
        let mnm = al_at(rec, 0);
        if ((!tbl.get(string_to_symbol(mnm)).is_none()) || (rec.len() < 8) || (!(vecp(al_at(rec, 7))))) {
            xae_t15_fill_defaults(tail(ms), tname, key, submap, btp, genv, tbl)
        } else {
            let dvec = al_at(rec, 7);
            let params_raw = xae_t15_subst_many(al_at(rec, 1), submap);
            let ret_raw = xae_t15_subst_many(al_at(rec, 2), submap);
            let smap = xae_genv_structs(genv);
            let pinfo = xae_parse_params_with_reqs(params_raw, "impl", smap, btp, HashMap::new());
            let clo = xae_make_clo_trc(
                al_at(pinfo, 0),
                al_at(dvec, 1),
                None,
                genv,
                concat(tname, ":", key, ":", mnm),
                al_at(pinfo, 1),
                None,
                None,
                xae_opt_pts(xae_params_ptypes(params_raw, btp, smap)),
                xae_ret_marker(ret_raw, btp, smap),
                al_at(pinfo, 2),
                xae_caps_spec_mask(
                    (if pairp(al_at(dvec, 0)) { head(al_at(dvec, 0)) } else { None }),
                    HashMap::new(),
                    true
                )
            );
            let ng = xae_env_define_global(xae_impl_fn_sym(tname, key, mnm), clo, genv);
            xae_t15_fill_defaults(tail(ms), tname, key, submap, btp, ng, map_put(tbl, string_to_symbol(mnm), true))
        }
    }
}

/// Evaluates a Wave-T15 concrete or parameterized N-ary / associated-type `(impl ...)` declaration.
pub fn xae_t15_eval_impl(args: Val, genv: Val) -> Val {
    let smap = xae_genv_structs(genv);
    let isp = if al_truthy(&(xae_t15_impl_par_form_p(args))) {
        (!(al_truthy(&(xae_impl_plain_hdr_p(head(args), smap)))))
    } else {
        None
    };
    let hdr = (if al_truthy(&(isp)) { head(tail(args)) } else { head(args) });
    let items = (if al_truthy(&(isp)) { tail(tail(args)) } else { tail(args) });
    if (!(pairp(hdr) &&
        al_truthy(&(xae_proper_list_p(hdr))) &&
        symbolp(head(hdr)) &&
        (!head(hdr).is_none()))) {
        xae_raise("Impl error: expected (impl (Trait Type ...) ...)")
    } else {
        let tname = string_downcase(head(hdr).to_string());
        let trec = xae_lookup_trait(tname, smap);
        if trec.is_none() {
            xae_raise(concat("Impl error: unknown trait ", tname))
        } else {
            let tps = xae_t15_trec_tps(trec);
            let want = xae_proper_list_len_loop(tps, 0);
            let got = xae_proper_list_len_loop(tail(hdr), 0);
            if (!(want == got)) {
                xae_raise(concat("Type error: trait ", tname, " expects ", want.to_string(), " type arguments, got ", got.to_string()))
            } else if al_truthy(&(isp)) {
                xae_t15_eval_impl_par(head(args), tail(hdr), items, trec, tname, smap, genv)
            } else {
                xae_t15_eval_impl_conc(tail(hdr), items, trec, tname, smap, genv)
            }
        }
    }
}

/// Evaluates a concrete Wave-T15 impl `(impl (Trait T1 ... Tn) [:type ...] (def ...) ...)`.
// local
fn xae_t15_eval_impl_conc(targets: Val, items: Val, trec: Val, tname: String, smap: Val, genv: Val) -> Val {
    let tys = xae_t15_chk_conc_targets(targets, tname, smap, None);
    let key = xae_t15_tuple_key(tys);
    let pats = xae_t15_conc_pats(tys, None);
    let _ov = xae_t15_chk_overlap(pats, xae_t15r_tgt_disp(targets), tname, smap);
    let (abs_2, dfs) = xae_t15_split_impl_items(items, None, None);
    let abinds = xae_t15_parse_impl_assocs(abs_2, trec, tname, key, HashMap::new(), smap, HashMap::new());
    let submap = xae_t15_build_submap(xae_t15_trec_tps(trec), targets, abinds, HashMap::new());
    let _sg = xae_t15r_chk_mp_sigs(dfs, trec, tname, xae_t15r_tgt_disp(targets), submap, HashMap::new(), smap);
    let (tbl1, g1) = xae_t15_install_impl_defs(dfs, trec, tname, key, HashMap::new(), abinds, genv, HashMap::new());
    let (tbl2, g2) = xae_t15_fill_defaults(al_at(trec, 2), tname, key, submap, HashMap::new(), g1, tbl1);
    let _cm = xae_impl_chk_complete(al_at(trec, 2), tbl2, tname, key);
    let sm0 = xae_genv_structs(g2);
    let old_ps = al_map_get_or(sm0, string_to_symbol(concat("__impl_pats:", tname)), None);
    let ent = vec![key, pats, None, abinds, targets];
    let pend = vec![tname, key, targets, HashMap::new(), None, abinds, trec];
    let sm1 = map_put(map_put(map_put(map_put(sm0, xae_impl_key(tname, key), tbl2), string_to_symbol(concat("__impl_pats:", tname)), cons(ent, old_ps)), string_to_symbol(concat("__impl_at:", tname, ":", key)), abinds), sym("__xat_t15_pending"), cons(pend, al_map_get_or(sm0, sym("__xat_t15_pending"), None)));
    (string_to_symbol(concat(tname, ":", key)), xae_genv_with_structs(g2, sm1))
}

/// Wraps each concrete type name as a `(conc ty)` pattern entry for overlap checking.
// local
fn xae_t15_conc_pats(tys: Val, acc: Val) -> Val {
    if (!pairp(tys)) {
        reverse(acc)
    } else {
        xae_t15_conc_pats(tail(tys), cons(vec![sym("conc"), head(tys)], acc))
    }
}

/// Evaluates a parameterized Wave-T15 impl `(impl (tpdecl ...) (Trait P1 ... Pn) [:type ...] (def ...) ...)`.
// local
fn xae_t15_eval_impl_par(tpdecls: Val, targets: Val, items: Val, trec: Val, tname: String, smap: Val, genv: Val) -> Val {
    let (tps, eps, cns, _wc) = xae_parse_fn_tparams_loop(tpdecls, concat("impl ", tname), HashMap::new(), None, None, None);
    if pairp(eps) {
        xae_raise(concat("Impl error: effect parameters are not supported in impl ", tname))
    } else if tps.is_none() {
        xae_raise(concat("Impl error: parameterized impl of trait ", tname, " declares no type parameters"))
    } else {
        let tpset = xae_tparam_set(tps, HashMap::new());
        let (pats, _seen) = xae_t15_parse_pat_tuple(targets, tpset, tname, smap, HashMap::new(), None, None);
        let key = xae_t15_pat_key(pats, None);
        let _ov = xae_t15_chk_overlap(pats, xae_t15r_tgt_disp(targets), tname, smap);
        let _cv = xae_impl_par_chk_cons(cns, tname, key, smap);
        let (abs_2, dfs) = xae_t15_split_impl_items(items, None, None);
        let abinds = xae_t15_parse_impl_assocs(abs_2, trec, tname, xae_t15r_tgt_disp(targets), tpset, smap, HashMap::new());
        let submap = xae_t15_build_submap(xae_t15_trec_tps(trec), targets, abinds, HashMap::new());
        let _sg = xae_t15r_chk_mp_sigs(dfs, trec, tname, xae_t15r_tgt_disp(targets), submap, tpset, smap);
        let (tbl1, g1) = xae_t15_install_impl_defs(dfs, trec, tname, key, tpset, abinds, genv, HashMap::new());
        let (tbl2, g2) = xae_t15_fill_defaults(al_at(trec, 2), tname, key, submap, tpset, g1, tbl1);
        let _cm = xae_impl_chk_complete(al_at(trec, 2), tbl2, tname, key);
        let sm0 = xae_genv_structs(g2);
        let old_ps = al_map_get_or(sm0, string_to_symbol(concat("__impl_pats:", tname)), None);
        let ent = vec![key, pats, cns, abinds, targets];
        let pend = vec![tname, key, targets, tpset, cns, abinds, trec];
        let sm1 = map_put(map_put(map_put(map_put(sm0, xae_impl_key(tname, key), tbl2), string_to_symbol(concat("__impl_pats:", tname)), cons(ent, old_ps)), string_to_symbol(concat("__impl_at:", tname, ":", key)), abinds), sym("__xat_t15_pending"), cons(pend, al_map_get_or(sm0, sym("__xat_t15_pending"), None)));
        (string_to_symbol(concat(tname, ":", key)), xae_genv_with_structs(g2, sm1))
    }
}

/// Runtime dispatch for multi-parameter trait methods whose trait parameters are determined by argument values.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_t15_disp_mp(trec: Val, tr: String, m: String, arg_vals: Val, smap: Val, genv: Val, d: i64) -> Val {
    let tps = xae_t15_trec_tps(trec);
    let mrec = xae_trait_method_rec(al_at(trec, 2), m);
    let ps = (if mrec.is_none() { None } else { al_at(mrec, 1) });
    let vmap = xae_t15_rt_bind_args(ps, arg_vals, tps, smap, HashMap::new());
    let entries = al_map_get_or(smap, string_to_symbol(concat("__impl_pats:", tr)), None);
    let hit = xae_t15_rt_find_impl(entries, tps, vmap, smap);
    if hit.is_none() {
        xae_raise(concat("Type error: types ", xae_t15_rt_tuple_str(tps, vmap, smap, None), " do not implement trait ", tr))
    } else {
        let key = al_at(hit, 0);
        let fn_ = xae_genv_bindings(genv).get(xae_impl_fn_sym(tr, key, m));
        if (!al_truthy(&(functionp(fn_)))) {
            xae_raise(concat("Type error: impl of trait ", tr, " for ", key, " defines no method ", m))
        } else {
            xae_apply_tail_d(fn_, arg_vals, genv, d)
        }
    }
}

/// Maps each trait type parameter that directly types a parameter to its runtime argument value.
// local
fn xae_t15_rt_bind_args(ps: Val, args: Val, tps: Val, smap: Val, acc: Val) -> Val {
    if ((!pairp(ps)) || (!pairp(args))) {
        acc
    } else {
        let pty = head(tail(head(ps)));
        let v = head(args);
        if (symbolp(pty) &&
            (!pty.is_none()) &&
            al_truthy(&(xae_eff_member_p(string_downcase(pty.to_string()), tps)))) {
            xae_t15_rt_bind_args(tail(ps), tail(args), tps, smap, map_put(acc, string_downcase(pty.to_string()), v))
        } else {
            xae_t15_rt_bind_args(tail(ps), tail(args), tps, smap, acc)
        }
    }
}

/// Formats runtime argument type names for a multi-parameter missing-impl diagnostic.
// local
fn xae_t15_rt_tuple_str(tps: Val, vmap: Val, smap: Val, acc: Val) -> String {
    if (!pairp(tps)) {
        concat("(", string_join(reverse(acc), " "), ")")
    } else {
        let tp = head(tps);
        xae_t15_rt_tuple_str(tail(tps), vmap, smap, cons((if vmap.contains_key(tp) { xae_trait_val_tyname(vmap.get(tp), smap) } else { "?" }), acc))
    }
}

/// Scores how specifically runtime value `v` matches pattern position `pat` (-1 = no match, higher = more specific:
/// exact concrete 4 > proper list/vec/pvec/struct 3 > pair 2 > nullable `?` 1 > blanket var 0).
// local
fn xae_t15_rt_pos_score(pat: Val, v: Val, smap: Val) -> i64 {
    let k = al_at(pat, 0);
    if al_eq(k, sym("var")) {
        0
    } else if al_eq(k, sym("conc")) {
        if (xae_trait_val_tyname(v, smap) == al_at(pat, 1)) {
            4
        } else {
            -1
        }
    } else if al_eq(k, sym("ctor")) {
        let c = al_at(pat, 1);
        if (c == "list") {
            if (v.is_none() || (pairp(v) && al_truthy(&(xae_proper_list_p(v))))) {
                3
            } else {
                -1
            }
        } else if (c == "pair") {
            if pairp(v) {
                2
            } else {
                -1
            }
        } else if (c == "vec") {
            if al_truthy(&(xae_vecp(v))) {
                3
            } else {
                -1
            }
        } else if (c == "pvec") {
            if (al_truthy(&(xae_plain_vec_p(v))) && al_truthy(&(pvecp(v)))) {
                3
            } else {
                -1
            }
        } else if (c == "?") {
            1
        } else {
            if (xae_trait_val_tyname(v, smap) == c) {
                3
            } else {
                -1
            }
        }
    } else {
        -1
    }
}

/// Sums per-position specificity scores for an impl entry, returning -1 if any position fails to match.
// local
fn xae_t15_rt_entry_score(pats: Val, tps: Val, vmap: Val, smap: Val, acc: i64) -> i64 {
    if ((!pairp(pats)) || (!pairp(tps))) {
        acc
    } else if (!vmap.contains_key(head(tps))) {
        -1
    } else {
        let sc = xae_t15_rt_pos_score(head(pats), vmap.get(head(tps)), smap);
        if (sc < 0) {
            -1
        } else {
            xae_t15_rt_entry_score(tail(pats), tail(tps), vmap, smap, al_wrap((acc + sc)))
        }
    }
}

/// Finds the most-specific registered impl entry matching all bound argument positions of a multi-parameter call.
// local
fn xae_t15_rt_find_impl(entries: Val, tps: Val, vmap: Val, smap: Val) -> Val {
    xae_t15_rt_find_best(entries, tps, vmap, smap, None, -1)
}

/// Tracks the highest-scoring matching impl entry across `entries`.
// local
fn xae_t15_rt_find_best(entries: Val, tps: Val, vmap: Val, smap: Val, best: Val, best_sc: i64) -> Val {
    if (!pairp(entries)) {
        best
    } else {
        let sc = xae_t15_rt_entry_score(al_at(head(entries), 1), tps, vmap, smap, 0);
        if (sc > best_sc) {
            xae_t15_rt_find_best(tail(entries), tps, vmap, smap, head(entries), sc)
        } else {
            xae_t15_rt_find_best(tail(entries), tps, vmap, smap, best, best_sc)
        }
    }
}

/// Validates `:where` constraints of a `def` header against declared traits and associated types in `smap`.
pub fn xae_t15_validate_where_cons(wcons: Val, fname: String, tpset: Val, smap: Val) -> bool {
    if (!pairp(wcons)) {
        true
    } else {
        let c = head(wcons);
        if al_eq(al_at(c, 0), sym("trait")) {
            let tr = al_at(c, 1);
            let args = al_at(c, 2);
            let trec = xae_lookup_trait(tr, smap);
            if trec.is_none() {
                xae_raise(concat("Type error: unknown trait ", tr, " in :where of ", fname))
            } else if (!(xae_proper_list_len_loop(args, 0) == xae_proper_list_len_loop(xae_t15_trec_tps(trec), 0))) {
                xae_raise(concat("Type error: trait ", tr, " expects ", (xae_proper_list_len_loop(xae_t15_trec_tps(trec), 0)).to_string(), " type arguments, got ", (xae_proper_list_len_loop(args, 0)).to_string()))
            } else {
                xae_t15_validate_where_cons(tail(wcons), fname, tpset, smap)
            }
        } else {
            let anm = al_at(c, 1);
            let arec = xae_t15_lookup_assoc(anm, smap);
            if arec.is_none() {
                xae_raise(concat("Type error: unknown associated type ", anm, " in :where of ", fname))
            } else {
                xae_t15_validate_where_cons(tail(wcons), fname, tpset, smap)
            }
        }
    }
}

/// Rejects any constrained generic header variable that appears only in `:where` or inside projection arguments.
pub fn xae_t15_chk_def_hdr_and_body(fname: String, tps: Val, cns: Val, wcons: Val, params: Val, has_ret: Val, rawret: Val, body: Val, smap: Val) -> bool {
    let ptys = xae_t15_param_tys(params, None);
    xae_t15_chk_hdr_det_loop(tps, fname, ptys, (if al_truthy(&(has_ret)) { rawret } else { None }), smap)
}

/// Checks each header type variable is determined by parameter types or return type outside projections.
// local
fn xae_t15_chk_hdr_det_loop(tps: Val, fname: String, ptys: Val, rawret: Val, smap: Val) -> bool {
    if (!pairp(tps)) {
        true
    } else {
        let tp = head(tps);
        if (al_truthy(&(xae_t15_list_mentions_tp_p(ptys, tp, smap))) ||
            ((!rawret.is_none()) && al_truthy(&(xae_t15_mentions_tp_outside_proj_p(rawret, tp, smap))))) {
            xae_t15_chk_hdr_det_loop(tail(tps), fname, ptys, rawret, smap)
        } else {
            xae_raise(concat("Type error: type parameter ", tp, " of ", fname, " is not determined by its parameters or result (it appears only in :where or inside projections)"))
        }
    }
}

/// Fast-path gate: true only when the program contains Wave-T15 traits, `:where`, `:type`, or `record`/`!record`.
// local
fn xae_t15_forms_need_p(forms: Val) -> bool {
    if (!pairp(forms)) {
        None
    } else if al_truthy(&(xae_t15_form_uses_p(head(forms)))) {
        true
    } else {
        xae_t15_forms_need_p(tail(forms))
    }
}

/// Bounded recursive scan for any Wave-T15 construct in one top-level form.
// local
fn xae_t15_form_uses_p(x: Val) -> bool {
    if symbolp(x) {
        let low = string_downcase(x.to_string());
        ((low == "record") || ((low == "!record") || ((low == ":where") || (low == ":type"))))
    } else if pairp(x) {
        let h = if (symbolp(head(x)) && (!head(x).is_none())) {
            string_downcase(head(x).to_string())
        } else {
            ""
        };
        if ((h == "trait") &&
            pairp(tail(x)) &&
            pairp(head(tail(x))) &&
            (xae_proper_list_len_loop(head(tail(x)), 0) >= 3)) {
            true
        } else if ((h == "quote") || (h == "quasiquote")) {
            None
        } else {
            al_or(xae_t15_form_uses_p(head(x)), || xae_t15_form_uses_p(tail(x)))
        }
    } else {
        None
    }
}

/// Runs the Wave-T15 static record audit and return-only trait call resolution / stamping pass.
/// Programs using no Wave-T15 features bypass this pass immediately with zero overhead.
pub fn xae_t15_static_and_rewrite(forms: Val, smap: Val) -> Val {
    if (!al_truthy(&(xae_t15_forms_need_p(forms)))) {
        forms
    } else {
        let ctx = xae_t15_collect_prog_ctx(forms, smap);
        let _ra = xae_t15_rec_audit_forms(forms, ctx);
        let rw = xae_t15_stamp_forms(forms, ctx, None);
        rw
    }
}

/// Indexes traits, impls, associated-type bindings, and function signatures for the Wave-T15 static pass.
// local
fn xae_t15_collect_prog_ctx(forms: Val, smap: Val) -> Val {
    xae_t15_collect_loop(forms, smap, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
}

/// Spine walk collecting top-level traits, impls, and typed function signatures into `#(smap traits impls methods fsigs)`.
// local
fn xae_t15_collect_loop(forms: Val, smap: Val, traits: Val, impls: Val, methods: Val, fsigs: Val) -> Val {
    if (!pairp(forms)) {
        vec![smap, traits, impls, methods, fsigs]
    } else {
        let f = head(forms);
        let h = if (pairp(f) && symbolp(head(f)) && (!head(f).is_none())) {
            string_downcase(head(f).to_string())
        } else {
            ""
        };
        if ((h == "trait") && pairp(tail(f)) && pairp(head(tail(f))) && symbolp(head(head(tail(f))))) {
            let tnm = string_downcase(head(head(tail(f))).to_string());
            let tps = xae_t18b_strip_eff_syms(tail(head(tail(f))));
            let body = tail(tail(f));
            let has_sup = if pairp(body) {
                (if al_truthy(&(xae_super_kw_p(head(body)))) { pairp(tail(body)) } else { None })
            } else {
                None
            };
            let sup_es = (if al_truthy(&(has_sup)) { xae_super_spec_entries(head(tail(body))) } else { None });
            let items = (if al_truthy(&(has_sup)) { tail(tail(body)) } else { body });
            let amap = xae_t15_scan_trait_assocs(items, HashMap::new());
            let ms = xae_t15_scan_trait_ms(items, tnm, tps, amap, None);
            let dflts = xae_t15_scan_trait_dflts(items, None);
            let mm2 = xae_t15_reg_method_sigs(ms, tnm, methods);
            xae_t15_collect_loop(tail(forms), smap, map_put(traits, tnm, vec![tnm, tps, ms, sup_es, dflts]), impls, mm2, fsigs)
        } else if ((h == "impl") && pairp(tail(f))) {
            let ni = xae_t15_scan_impl_rec(xae_t15r_chk_rec_targets(tail(f), smap), smap, impls);
            xae_t15_collect_loop(tail(forms), smap, traits, ni, methods, fsigs)
        } else if (((h == "struct") || (h == "defstruct")) && pairp(tail(f))) {
            xae_t15_collect_loop(tail(forms), xae_t15r_reg_struct(f, xae_t18b_reg_struct_ctor(f, smap)), traits, impls, methods, fsigs)
        } else if ((h == "data") && pairp(tail(f))) {
            xae_t15_collect_loop(tail(forms), xae_t15_reg_data_form(f, smap), traits, impls, methods, fsigs)
        } else if (al_truthy(&(xae_impl_def_head_p((if pairp(f) { head(f) } else { None })))) &&
            pairp(tail(f)) &&
            pairp(tail(tail(f)))) {
            let hinfo = xae_parse_fn_hdr(head(tail(f)));
            let fnm = string_downcase((al_at(hinfo, 0)).to_string());
            let ptys = xae_t15_param_tys(nth(2, f), None);
            let after = tail(tail(tail(f)));
            let rty = (if al_truthy(&(xae_return_arrow_p(after))) { head(tail(after)) } else { None });
            xae_t15_collect_loop(tail(forms), smap, traits, impls, methods, map_put(fsigs, fnm, vec![fnm, al_at(hinfo, 1), ptys, rty, al_vec_get_or(hinfo, 6, None), f, al_at(hinfo, 5)]))
        } else {
            xae_t15_collect_loop(tail(forms), smap, traits, impls, methods, fsigs)
        }
    }
}

/// Collects lowercase associated-type names declared by `(:type Name ...)` in a raw trait body.
// local
fn xae_t15_scan_trait_assocs(items: Val, acc: Val) -> Val {
    if (!pairp(items)) {
        acc
    } else {
        let it = head(items);
        xae_t15_scan_trait_assocs(tail(items), if (al_truthy(&(xae_t15_assoc_form_p(it))) &&
                pairp(tail(it)) &&
                symbolp(head(tail(it))) &&
                (!head(tail(it)).is_none())) {
            map_put(acc, string_downcase(head(tail(it)).to_string()), true)
        } else {
            acc
        })
    }
}

/// Lowercases a list of symbols into strings.
// local
fn xae_t15_syms_low(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        xae_t15_syms_low(tail(xs), if (symbolp(head(xs)) && (!head(xs).is_none())) {
            cons(string_downcase(head(xs).to_string()), acc)
        } else {
            acc
        })
    }
}

/// Extracts lightweight `#(mname ptys ret)` method descriptors from raw trait body items, expanding bare assocs.
// local
fn xae_t15_scan_trait_ms(items: Val, tnm: String, tps: Val, amap: Val, acc: Val) -> Val {
    if (!pairp(items)) {
        reverse(acc)
    } else {
        let it = head(items);
        if al_truthy(&(xae_t15_assoc_form_p(it))) {
            xae_t15_scan_trait_ms(tail(items), tnm, tps, amap, acc)
        } else if (pairp(it) &&
            al_truthy(&(xae_impl_def_head_p(head(it)))) &&
            pairp(tail(it)) &&
            pairp(tail(tail(it)))) {
            let mlow = string_downcase(head(tail(it)).to_string());
            let ptys = xae_t15_expand_bare_assoc_list(xae_t15_param_tys(nth(2, it), None), amap, tps, None);
            let after = tail(tail(tail(it)));
            let rty = if al_truthy(&(xae_return_arrow_p(after))) {
                xae_t15_expand_bare_assoc(head(tail(after)), amap, tps)
            } else {
                None
            };
            xae_t15_scan_trait_ms(tail(items), tnm, tps, amap, cons(vec![mlow, ptys, rty], acc))
        } else if (pairp(it) && symbolp(head(it)) && (!head(it).is_none()) && pairp(tail(it))) {
            let mlow = string_downcase(head(it).to_string());
            let ptys = xae_t15_expand_bare_assoc_list(xae_t15_param_tys(head(tail(it)), None), amap, tps, None);
            let after = tail(tail(it));
            let rty = if al_truthy(&(xae_return_arrow_p(after))) {
                xae_t15_expand_bare_assoc(head(tail(after)), amap, tps)
            } else {
                None
            };
            xae_t15_scan_trait_ms(tail(items), tnm, tps, amap, cons(vec![mlow, ptys, rty], acc))
        } else {
            xae_t15_scan_trait_ms(tail(items), tnm, tps, amap, acc)
        }
    }
}

/// Collects raw default `(def ...)` method forms from a trait's body items for impl-time stamping.
// local
fn xae_t15_scan_trait_dflts(items: Val, acc: Val) -> Val {
    if (!pairp(items)) {
        reverse(acc)
    } else {
        let it = head(items);
        xae_t15_scan_trait_dflts(tail(items), (if (pairp(it) && al_truthy(&(xae_impl_def_head_p(head(it))))) { cons(it, acc) } else { acc }))
    }
}

/// Registers each method descriptor under its lowercase method name in `methods`.
// local
fn xae_t15_reg_method_sigs(ms: Val, tnm: String, methods: Val) -> Val {
    if (!pairp(ms)) {
        methods
    } else {
        let m = head(ms);
        xae_t15_reg_method_sigs(tail(ms), tnm, map_put(methods, al_at(m, 0), vec![tnm, al_at(m, 0), al_at(m, 1), al_at(m, 2)]))
    }
}

/// Indexes one raw `(impl ...)` form into `impls` under its lowercase trait name, recording its exact impl tyvar set.
// local
fn xae_t15_scan_impl_rec(args: Val, smap: Val, impls: Val) -> Val {
    let isp = xae_t15_impl_par_form_p(args);
    let hdr = (if al_truthy(&(isp)) { head(tail(args)) } else { head(args) });
    let items = (if al_truthy(&(isp)) { tail(tail(args)) } else { tail(args) });
    let itpset = (if al_truthy(&(isp)) { xae_mod_cs_tp_set(head(args), HashMap::new()) } else { HashMap::new() });
    if (!(pairp(hdr) && symbolp(head(hdr)) && (!head(hdr).is_none()))) {
        impls
    } else {
        let tnm = string_downcase(head(hdr).to_string());
        let targs = xae_t18b_strip_eff_args(tail(hdr));
        let abinds = xae_t15_scan_assoc_binds(items, HashMap::new());
        let key = xae_t15_raw_impl_key(targs, itpset, None);
        let old = al_map_get_or(impls, tnm, None);
        map_put(impls, tnm, cons(vec![key, targs, isp, abinds, itpset], old))
    }
}

/// Computes the canonical key string for a scanned impl target tuple (matching `xae-t15-eval-impl` exactly).
// local
fn xae_t15_raw_impl_key(targs: Val, itpset: Val, acc: Val) -> String {
    if (acc.is_none() &&
        pairp(targs) &&
        tail(targs).is_none() &&
        pairp(head(targs)) &&
        symbolp(head(head(targs)))) {
        string_downcase(head(head(targs)).to_string())
    } else if (!pairp(targs)) {
        xae_t15_tuple_key(reverse(acc))
    } else {
        let a = head(targs);
        xae_t15_raw_impl_key(tail(targs), itpset, cons(
            (if (pairp(a) && symbolp(head(a))) { concat("(", string_downcase(head(a).to_string()), ")") } else { (if (symbolp(a) && (!a.is_none())) { {
                let low = string_downcase(a.to_string());
                if itpset.contains_key(low) {
                    "_"
                } else {
                    low
                }
            } } else { "_" }) }),
            acc
        ))
    }
}

/// Extracts `(:type Name T)` bindings from raw impl items into a lowercase map.
// local
fn xae_t15_scan_assoc_binds(items: Val, acc: Val) -> Val {
    if (!pairp(items)) {
        acc
    } else {
        let it = head(items);
        if (al_truthy(&(xae_t15_assoc_form_p(it))) &&
            (xae_proper_list_len_loop(it, 0) == 3) &&
            symbolp(head(tail(it)))) {
            xae_t15_scan_assoc_binds(tail(items), map_put(acc, string_downcase(head(tail(it)).to_string()), nth(2, it)))
        } else {
            xae_t15_scan_assoc_binds(tail(items), acc)
        }
    }
}

/// Audits top-level forms for Feature B structural record typing rules (R-list and Section 4.8 diagnostics).
// local
fn xae_t15_rec_audit_forms(forms: Val, ctx: Val) -> bool {
    if (!pairp(forms)) {
        true
    } else {
        xae_t15_rec_audit_top(head(forms), ctx);
        xae_t15_rec_audit_forms(tail(forms), ctx)
    }
}

/// Audits one top-level form under an empty local type environment.
// local
fn xae_t15_rec_audit_top(f: Val, ctx: Val) -> bool {
    if (!(pairp(f) && symbolp(head(f)) && (!head(f).is_none()))) {
        xae_t15_rec_expr_ty(f, HashMap::new(), None, ctx);
        true
    } else {
        let h = string_downcase(head(f).to_string());
        if ((h == "type") || (h == "struct") || (h == "defstruct") || (h == "data") || (h == "trait")) {
            true
        } else if (h == "impl") {
            let isp = xae_t15_impl_par_form_p(tail(f));
            let items = (if al_truthy(&(isp)) { tail(tail(tail(f))) } else { tail(tail(f)) });
            xae_t15_rec_audit_impl_items(items, xae_t15r_ctx_ivs(ctx, (if al_truthy(&(isp)) { head(tail(f)) } else { None })))
        } else if al_truthy(&(xae_impl_def_head_p(head(f)))) {
            xae_t15_rec_audit_def(f, ctx)
        } else {
            xae_t15_rec_expr_ty(f, HashMap::new(), None, ctx);
            true
        }
    }
}

/// Audits method bodies inside an `impl` form.
// local
fn xae_t15_rec_audit_impl_items(items: Val, ctx: Val) -> bool {
    if (!pairp(items)) {
        true
    } else {
        if (pairp(head(items)) && al_truthy(&(xae_impl_def_head_p(head(head(items)))))) {
            xae_t15_rec_audit_def(head(items), ctx);
        } else {
            true;
        }
        xae_t15_rec_audit_impl_items(tail(items), ctx)
    }
}

/// Converts a surface type expression into a lightweight static record/map/scalar descriptor.
/// Records become `#(rec closed fields-map rowvar rigidp)`; maps become `#(map k v)`; unknown/any is `'any`.
// local
fn xae_t15_static_ty(texpr: Val, smap: Val, tpset: Val) -> Val {
    if texpr.is_none() {
        sym("any")
    } else {
        let et = xae_expand_type(texpr, smap, tpset, HashMap::new(), HashMap::new());
        if al_truthy(&(xae_t15_record_form_p(et))) {
            let r = xae_t15_parse_record(et);
            let fmap = xae_t15_fields_to_map(al_at(r, 1), smap, tpset, HashMap::new());
            vec![sym("rec"), al_at(r, 0), fmap, al_at(r, 2), true]
        } else if (pairp(et) && symbolp(head(et)) && (!head(et).is_none())) {
            let hs = xae_unbang_type_str(head(et));
            if al_truthy(&(xae_t12_refine_p(et, smap, tpset))) {
                xae_t15_static_ty(head(et), smap, tpset)
            } else if ((hs == "map") && (xae_proper_list_len_loop(tail(et), 0) == 2)) {
                vec![
                    sym("map"),
                    xae_t15_static_ty(head(tail(et)), smap, tpset),
                    xae_t15_static_ty(nth(2, et), smap, tpset)
                ]
            } else if ((hs == "list") || (hs == "vec") || (hs == "pvec")) {
                vec![
                    sym("cont"),
                    hs,
                    (if pairp(tail(et)) { xae_t15_static_ty(head(tail(et)), smap, tpset) } else { sym("any") })
                ]
            } else if (hs == "?") {
                vec![
                    sym("opt"),
                    (if pairp(tail(et)) { xae_t15_static_ty(head(tail(et)), smap, tpset) } else { sym("any") })
                ]
            } else if ((hs == "fn") || (hs == "function")) {
                vec![sym("fn"), ((xae_proper_list_len_loop(tail(et), 0) == 3) && (!((nth(3, et)).is_none())))]
            } else {
                sym("any")
            }
        } else if symbolp(et) {
            let s = string_downcase(et.to_string());
            if (s == "map") {
                sym("bare-map")
            } else if (s == "any") {
                sym("any")
            } else if ((s == "i64") ||
                (s == "int") ||
                (s == "f64") ||
                (s == "num") ||
                (s == "str") ||
                (s == "bool") ||
                (s == "sym")) {
                s
            } else {
                sym("any")
            }
        } else {
            sym("any")
        }
    }
}

/// Builds a key -> `#(optp fty)` map from parsed record field records.
// local
fn xae_t15_fields_to_map(fields: Val, smap: Val, tpset: Val, acc: Val) -> Val {
    if fields.is_none() {
        acc
    } else {
        let f = head(fields);
        xae_t15_fields_to_map(tail(fields), smap, tpset, map_put(acc, al_at(f, 0), vec![al_at(f, 1), xae_t15_static_ty(al_at(f, 2), smap, tpset)]))
    }
}

/// True when `st` is a static record type `#(rec ...)`.
// local
fn xae_t15_rec_ty_p(st: Val) -> bool {
    (vecp(st) && ((st.len() >= 5) && al_eq(al_at(st, 0), sym("rec"))))
}

/// True when `st` (or any field of `st`) carries a definite function effect claim (`!pure`, `!io`, ...).
// local
fn xae_t15_ty_has_eff_claim_p(st: Val) -> bool {
    if (vecp(st) && al_eq(al_at(st, 0), sym("fn"))) {
        al_at(st, 1)
    } else if al_truthy(&(xae_t15_rec_ty_p(st))) {
        xae_t15_rec_fields_have_eff_p(map_keys(al_at(st, 2)), al_at(st, 2))
    } else {
        None
    }
}

/// Checks whether any field in a record's field map has an effect claim.
// local
fn xae_t15_rec_fields_have_eff_p(ks: Val, fmap: Val) -> bool {
    if ks.is_none() {
        None
    } else if al_truthy(&(xae_t15_ty_has_eff_claim_p(al_at(fmap.get(head(ks)), 1)))) {
        true
    } else {
        xae_t15_rec_fields_have_eff_p(tail(ks), fmap)
    }
}

/// True when `st` is a container `(list ...)` / `(vec ...)` / `(pvec ...)` / `(map K V)` containing a record type.
// local
fn xae_t15_nested_rec_cont_p(st: Val) -> bool {
    if (vecp(st) && al_eq(al_at(st, 0), sym("cont"))) {
        al_or(xae_t15_rec_ty_p(al_at(st, 2)), || xae_t15_nested_rec_cont_p(al_at(st, 2)))
    } else if (vecp(st) && al_eq(al_at(st, 0), sym("map"))) {
        al_or(xae_t15_rec_ty_p(al_at(st, 2)), || xae_t15_nested_rec_cont_p(al_at(st, 2)))
    } else {
        None
    }
}

/// Formats declared keys of a record field map as `:a, :b, :c`.
// local
fn xae_t15_declared_keys_str(fmap: Val) -> String {
    string_join(map_keys(fmap), ", ")
}

/// Checks whether static type `act` flows into expected type `exp` (`ctx-kind` is `'let`, `'setq`, or `'boundary`).
// local
fn xae_t15_chk_flow(act: Val, exp: Val, ctx_kind: Symbol) -> bool {
    if (exp.is_none() || al_eq(exp, sym("any"))) {
        true
    } else if al_truthy(&(xae_t15_nested_rec_cont_p(exp))) {
        if (al_eq(act, sym("any")) || al_eq(act, sym("bare-map"))) {
            xae_raise("Type error: cannot cast an untyped value into a container holding a record")
        } else {
            true
        }
    } else if al_truthy(&(xae_t15_rec_ty_p(exp))) {
        if al_truthy(&(xae_t15_rec_ty_p(act))) {
            xae_t15_chk_rec_sub(act, exp)
        } else if (vecp(act) && al_eq(al_at(act, 0), sym("map"))) {
            xae_raise("Type error: (map ...) does not prove the keys of (record ...)")
        } else if (al_eq(act, sym("any")) || al_eq(act, sym("bare-map"))) {
            if (al_eq(ctx_kind, sym("let")) || al_eq(ctx_kind, sym("setq")) || al_eq(ctx_kind, sym("bind"))) {
                xae_raise(concat("Type error: cannot cast an untyped value into (record ...) at a ", xae_t15r_binder_word(ctx_kind), "; pass it through a typed function parameter"))
            } else if (!((al_at(exp, 3)).is_none())) {
                xae_raise("Type error: cannot cast an untyped value into a record with a named row variable")
            } else if al_truthy(&(xae_t15_ty_has_eff_claim_p(exp))) {
                xae_raise("Type error: cannot cast an untyped value into (record ...), whose fields make an effect claim")
            } else {
                true
            }
        } else {
            xae_raise("Type error: expected (record ...)")
        }
    } else if (stringp(act) && stringp(exp)) {
        if ((act == exp) ||
            ((act == "i64") && ((exp == "int") || (exp == "num"))) ||
            ((act == "int") && (exp == "num")) ||
            ((act == "f64") && (exp == "num"))) {
            true
        } else {
            xae_raise(concat("Type error: expected ", exp, ", got ", act))
        }
    } else {
        true
    }
}

/// Checks record subtyping `act <: exp` per Section 4.3 (closed/open, required/optional, field covariance), raising
/// the first failure in the compiler's order (`xa-gtrec-why-rr`): optional-for-required, missing or open-ambiguous keys,
/// extra keys of a closed expectation, an open actual into a closed expectation, then field types.
// local
fn xae_t15_chk_rec_sub(act: Val, exp: Val) -> bool {
    let a_cl = al_at(act, 1);
    let a_fm = al_at(act, 2);
    let e_cl = al_at(exp, 1);
    let e_fm = al_at(exp, 2);
    xae_t15r_chk_optreq(map_keys(e_fm), a_fm, e_fm);
    xae_t15r_chk_missing(map_keys(e_fm), a_cl, a_fm, e_fm);
    if al_truthy(&(e_cl)) {
        xae_t15_chk_rec_no_extra(map_keys(a_fm), e_fm);
    } else {
        true;
    }
    if (al_truthy(&(e_cl)) && (!al_truthy(&(a_cl)))) {
        xae_raise("Type error: open record does not fit a closed record");
    } else {
        true;
    }
    xae_t15_chk_rec_exp_keys(map_keys(e_fm), a_cl, a_fm, e_fm)
}

/// Checks every expected key against actual record `a-fm` (requiredness, optional absent-on-open, field types).
// local
fn xae_t15_chk_rec_exp_keys(ks: Val, a_cl: Val, a_fm: Val, e_fm: Val) -> bool {
    if ks.is_none() {
        true
    } else {
        let k = head(ks);
        let ef = e_fm.get(k);
        let e_opt = al_at(ef, 0);
        let e_ty = al_at(ef, 1);
        let af = a_fm.get(k);
        if af.is_none() {
            if (!al_truthy(&(e_opt))) {
                xae_raise(concat("Type error: record is missing required key ", k))
            } else if (!al_truthy(&(a_cl))) {
                xae_raise(concat("Type error: open record may hold key ", k, " at another type"))
            } else {
                xae_t15_chk_rec_exp_keys(tail(ks), a_cl, a_fm, e_fm)
            }
        } else if (al_truthy(&(al_at(af, 0))) && (!al_truthy(&(e_opt)))) {
            xae_raise(concat("Type error: optional record key ", k, " cannot satisfy required key ", k))
        } else {
            {
                let aty = al_at(af, 1);
                if (stringp(aty) &&
                    stringp(e_ty) &&
                    (!((aty == e_ty) ||
                        ((aty == "i64") && ((e_ty == "int") || (e_ty == "num"))) ||
                        ((aty == "int") && (e_ty == "num")) ||
                        ((aty == "f64") && (e_ty == "num"))))) {
                    xae_raise(concat("Type error: record key ", k, " expects ", e_ty, ", got ", aty));
                } else {
                    xae_t15_chk_flow(aty, e_ty, sym("boundary"));
                }
            }
            xae_t15_chk_rec_exp_keys(tail(ks), a_cl, a_fm, e_fm)
        }
    }
}

/// Rejects any extra key present in `a-fm` that is not declared in closed expected record `e-fm`.
// local
fn xae_t15_chk_rec_no_extra(ks: Val, e_fm: Val) -> bool {
    if ks.is_none() {
        true
    } else if (!e_fm.contains_key(head(ks))) {
        xae_raise(concat("Type error: closed record does not accept key ", head(ks)))
    } else {
        xae_t15_chk_rec_no_extra(tail(ks), e_fm)
    }
}

/// Extracts a lowercase keyword string from a quoted literal key `':kw`, or nil if not a literal keyword.
// local
fn xae_t15_lit_kw(e: Val) -> Val {
    if (pairp(e) &&
        symbolp(head(e)) &&
        (string_downcase(head(e).to_string()) == "quote") &&
        pairp(tail(e)) &&
        tail(tail(e)).is_none() &&
        symbolp(head(tail(e))) &&
        (!head(tail(e)).is_none())) {
        let ks = string_downcase(head(tail(e)).to_string());
        if al_truthy(&(xae_t15_kw_sym_p(ks))) {
            ks
        } else {
            None
        }
    } else {
        None
    }
}

/// Infers a closed literal-mode record type for `(map ':k1 v1 ... ':kn vn)` when all keys are distinct quoted keywords.
// local
fn xae_t15_infer_map_lit(args: Val, env: Val, want: Val, ctx: Val) -> Val {
    if (!pairp(args)) {
        sym("bare-map")
    } else {
        xae_t15_infer_map_lit_loop(args, env, (if al_truthy(&(xae_t15_rec_ty_p(want))) { al_at(want, 2) } else { None }), ctx, HashMap::new())
    }
}

/// Walks key/value pairs of a `map` literal, building a literal-mode record field map or falling back to `'bare-map`.
// local
fn xae_t15_infer_map_lit_loop(args: Val, env: Val, wfmap: Val, ctx: Val, acc: Val) -> Val {
    if args.is_none() {
        vec![sym("rec"), true, acc, None, None]
    } else if (!pairp(tail(args))) {
        sym("bare-map")
    } else {
        let k = xae_t15_lit_kw(head(args));
        if (k.is_none() || acc.contains_key(k)) {
            sym("bare-map")
        } else {
            let fwant = (if ((!wfmap.is_none()) && wfmap.contains_key(k)) { al_at(wfmap.get(k), 1) } else { None });
            let vty = xae_t15_rec_expr_ty(head(tail(args)), env, fwant, ctx);
            xae_t15_infer_map_lit_loop(tail(tail(args)), env, wfmap, ctx, map_put(acc, k, vec![None, vty]))
        }
    }
}

/// Audits one `def` form's body with its declared parameter types and expected return type.
// local
fn xae_t15_rec_audit_def(f: Val, ctx: Val) -> bool {
    let smap = al_at(ctx, 0);
    let hinfo = xae_parse_fn_hdr(head(tail(f)));
    let tpset = xae_t15r_def_tpset(al_at(hinfo, 2), ctx);
    let ps = nth(2, f);
    let env0 = xae_t15_bind_rec_params(ps, smap, tpset, HashMap::new());
    let after = tail(tail(tail(f)));
    let has_ret = xae_return_arrow_p(after);
    let want = (if al_truthy(&(has_ret)) { xae_t15_static_ty(head(tail(after)), smap, tpset) } else { None });
    let after1 = (if al_truthy(&(has_ret)) { tail(tail(after)) } else { after });
    let rem = if (pairp(after1) && pairp(tail(after1)) && al_truthy(&(xae_trait_cap_form_p(head(after1))))) {
        tail(after1)
    } else {
        after1
    };
    let cinfo = xae_split_contracts_loop(rem, None, None, None);
    let body = al_at(cinfo, 3);
    {
        let bty = xae_t15_rec_seq_ty(body, env0, want, ctx);
        if (al_truthy(&(xae_t15_rec_ty_p(want))) && al_truthy(&(xae_t15_rec_ty_p(bty)))) {
            xae_t15_chk_flow(bty, want, sym("boundary"));
        } else {
            xae_t15r_chk_rigid_ret(want, body, env0, tpset, ctx);
        }
    }
    true
}

/// Records `vn -> rty` (or deletes `vn` when `rty` is nil) in the shadow-safe raw-type map stored inside `env`.
// local
fn xae_t15_env_put_raw(env: Val, vn: String, rty: Val) -> Val {
    let re = al_map_get_or(env, sym("__raw_env"), HashMap::new());
    map_put(env, sym("__raw_env"), (if rty.is_none() { map_del(re, vn) } else { map_put(re, vn, rty) }))
}

/// Binds parameter static types and declared raw surface types from `((x T) ...)` into `env`.
// local
fn xae_t15_bind_rec_params(ps: Val, smap: Val, tpset: Val, env: Val) -> Val {
    if (!pairp(ps)) {
        env
    } else {
        let p = head(ps);
        if (pairp(p) && symbolp(head(p)) && (!head(p).is_none()) && pairp(tail(p))) {
            let vn = string_downcase(head(p).to_string());
            xae_t15_bind_rec_params(tail(ps), smap, tpset, xae_t15_env_put_raw(map_put(env, vn, xae_t15_static_ty(head(tail(p)), smap, tpset)), vn, head(tail(p))))
        } else {
            xae_t15_bind_rec_params(tail(ps), smap, tpset, if (symbolp(p) && (!p.is_none())) {
                {
                    let vn = string_downcase(p.to_string());
                    xae_t15_env_put_raw(map_put(env, vn, sym("any")), vn, None)
                }
            } else {
                env
            })
        }
    }
}

/// Audits a sequence of expressions, threading expected type `want` only to the final expression.
// local
fn xae_t15_rec_seq_ty(es: Val, env: Val, want: Val, ctx: Val) -> Val {
    if (!pairp(es)) {
        sym("any")
    } else if tail(es).is_none() {
        xae_t15_rec_expr_ty(head(es), env, want, ctx)
    } else {
        xae_t15_rec_expr_ty(head(es), env, None, ctx);
        xae_t15_rec_seq_ty(tail(es), env, want, ctx)
    }
}

/// Detects `(has r ':k)` / `(map-has r ':k)` on a local record binder `r`, returning `(r-name . key-str)` or nil.
// local
fn xae_t15_has_cond_pair(c: Val, env: Val) -> Val {
    if (pairp(c) &&
        (xae_proper_list_len_loop(c, 0) == 3) &&
        symbolp(head(c)) &&
        al_truthy(&({
            let h = string_downcase(head(c).to_string());
            ((h == "has") || (h == "map-has"))
        })) &&
        symbolp(head(tail(c))) &&
        (!head(tail(c)).is_none())) {
        let rn = string_downcase(head(tail(c)).to_string());
        let rt = al_map_get_or(env, rn, sym("any"));
        let ks = xae_t15_lit_kw(nth(2, c));
        if (al_truthy(&(xae_t15_rec_ty_p(rt))) && (!ks.is_none()) && (al_at(rt, 2)).contains_key(ks)) {
            cons(rn, ks)
        } else {
            None
        }
    } else {
        None
    }
}

/// Narrows optional key `ks` on local record binder `rn` to required inside the true branch of `(if (has r ':k) ...)`.
// local
fn xae_t15_narrow_has_env(pair: Val, env: Val) -> Val {
    if pair.is_none() {
        env
    } else {
        let rn = head(pair);
        let ks = tail(pair);
        let rt = env.get(rn);
        let fmap = al_at(rt, 2);
        let fld = fmap.get(ks);
        map_put(env, rn, vec![
            sym("rec"),
            al_at(rt, 1),
            map_put(fmap, ks, vec![None, al_at(fld, 1)]),
            al_at(rt, 3),
            al_at(rt, 4)
        ])
    }
}

/// Audits one expression for structural record rules, returning its lightweight static type.
// local
fn xae_t15_rec_expr_ty(e: Val, env: Val, want: Val, ctx: Val) -> Val {
    if e.is_none() {
        "bool"
    } else if al_eq(e, true) {
        "bool"
    } else if stringp(e) {
        "str"
    } else if f64p(e) {
        "f64"
    } else if numberp(e) {
        if al_truthy(&(xae_fix61p(e))) {
            "i64"
        } else {
            "int"
        }
    } else if symbolp(e) {
        al_map_get_or(env, string_downcase(e.to_string()), sym("any"))
    } else if (!(pairp(e) && al_truthy(&(xae_proper_list_p(e))) && symbolp(head(e)) && (!head(e).is_none()))) {
        sym("any")
    } else {
        let h = string_downcase(head(e).to_string());
        let args = tail(e);
        if (h == "quote") {
            "sym"
        } else if (h == "pack-dyn") {
            if (pairp(args) && pairp(tail(args))) {
                xae_t15_rec_expr_ty(head(tail(args)), env, None, ctx);
            } else {
                sym("any");
            }
            sym("any")
        } else if ((h == "quasiquote") || (h == "__xa_vec_lit")) {
            sym("any")
        } else if (h == "map") {
            let lt = xae_t15_infer_map_lit(args, env, want, ctx);
            if (al_truthy(&(xae_t15_rec_ty_p(want))) && al_truthy(&(xae_t15_rec_ty_p(lt)))) {
                xae_t15_chk_flow(lt, want, sym("boundary"));
                lt
            } else {
                lt
            }
        } else if ((h == "let") || (h == "let*") || (h == "par-let")) {
            if pairp(args) {
                let env2 = xae_t15_rec_let_bnds(head(args), env, env, (h == "let*"), ctx);
                xae_t15_rec_seq_ty(tail(args), env2, want, ctx)
            } else {
                sym("any")
            }
        } else if ((h == "bind") || (h == "mv-let")) {
            if (pairp(args) && pairp(tail(args))) {
                let vs = head(args);
                let prod = head(tail(args));
                let ptys = xae_t15_rec_mv_prod_tys(prod, env, ctx);
                let env2 = xae_t15_rec_bind_vars(vs, ptys, env, ctx);
                xae_t15_rec_seq_ty(tail(tail(args)), env2, want, ctx)
            } else {
                sym("any")
            }
        } else if (h == "setq") {
            if (xae_proper_list_len_loop(args, 0) == 2) {
                let vn = (if symbolp(head(args)) { string_downcase(head(args).to_string()) } else { "" });
                let vt = al_map_get_or(env, vn, sym("any"));
                let rt = xae_t15_rec_expr_ty(head(tail(args)), env, vt, ctx);
                if al_truthy(&(xae_t15_rec_ty_p(vt))) {
                    xae_t15_chk_flow(rt, vt, sym("setq"));
                } else {
                    true;
                }
                rt
            } else {
                sym("any")
            }
        } else if (h == "if") {
            if (xae_proper_list_len_loop(args, 0) >= 2) {
                let _c = xae_t15_rec_expr_ty(head(args), env, None, ctx);
                let hp = xae_t15_has_cond_pair(head(args), env);
                let t_ty = xae_t15_rec_expr_ty(head(tail(args)), xae_t15_narrow_has_env(hp, env), want, ctx);
                let e_ty = if pairp(tail(tail(args))) {
                    xae_t15_rec_expr_ty(nth(2, args), env, want, ctx)
                } else {
                    "bool"
                };
                if (t_ty == e_ty) {
                    t_ty
                } else {
                    sym("any")
                }
            } else {
                sym("any")
            }
        } else if (h == "progn") {
            xae_t15_rec_seq_ty(args, env, want, ctx)
        } else if ((h == "get") || (h == "map-get")) {
            xae_t15_rec_op_get(args, env, ctx)
        } else if ((h == "get-or") || (h == "map-get-or")) {
            xae_t15_rec_op_get_or(args, env, ctx)
        } else if ((h == "put") || (h == "map-put")) {
            xae_t15_rec_op_put(args, env, ctx)
        } else if ((h == "del") || (h == "map-del")) {
            xae_t15_rec_op_del(args, env, ctx)
        } else if (h == "map-merge") {
            xae_t15_rec_op_merge(args, env, ctx)
        } else if ((h == "has") || (h == "map-has")) {
            xae_t15_rec_walk_args(args, env, ctx);
            "bool"
        } else if ((h == "len") || (h == "map-len")) {
            xae_t15_rec_walk_args(args, env, ctx);
            "i64"
        } else if (((h == "list") || (h == "vec") || (h == "pvec")) &&
            vecp(want) &&
            al_eq(al_at(want, 0), sym("cont")) &&
            (al_at(want, 1) == h) &&
            al_truthy(&(xae_t15_rec_ty_p(al_at(want, 2)))) &&
            al_truthy(&(xae_t15_builtin_head_p(h, env, ctx)))) {
            xae_t15_rec_cont_lit(args, env, want, ctx)
        } else if al_truthy(&(xae_t15r_static_hook_p(h, env, ctx))) {
            xae_t15r_static_hook(h, args, env, ctx)
        } else {
            xae_t15_rec_audit_call(h, args, env, ctx)
        }
    }
}

/// True when a call head names the builtin itself: neither a local binding nor a user definition shadows it.
// local
fn xae_t15_builtin_head_p(h: String, env: Val, ctx: Val) -> bool {
    ((!env.contains_key(h)) && (!((al_at(ctx, 4)).contains_key(h))))
}

/// A `(list e ...)` / `(vec ...)` / `(pvec ...)` literal checked against an expected container of records: every
/// element must itself be a record that flows into the element type (as the compiler's bidirectional check reads
/// it), giving the expected container type; any untyped element leaves the literal untyped (`'any`), which the
/// caller's container flow check then rejects.
// local
fn xae_t15_rec_cont_lit(args: Val, env: Val, want: Val, ctx: Val) -> Val {
    if (!pairp(args)) {
        want
    } else {
        let aty = xae_t15_rec_expr_ty(head(args), env, al_at(want, 2), ctx);
        if al_truthy(&(xae_t15_rec_ty_p(aty))) {
            xae_t15_chk_flow(aty, al_at(want, 2), sym("boundary"));
            xae_t15_rec_cont_lit(tail(args), env, want, ctx)
        } else {
            xae_t15_rec_walk_args(tail(args), env, ctx);
            sym("any")
        }
    }
}

/// Infers per-slot static types for a `bind`/`mv-let` producer (`(values e1 e2 ...)` or single expression).
// local
fn xae_t15_rec_mv_prod_tys(prod: Val, env: Val, ctx: Val) -> Val {
    if (pairp(prod) && symbolp(head(prod)) && (string_downcase(head(prod).to_string()) == "values")) {
        xae_t15_rec_expr_list_tys(tail(prod), env, ctx, None)
    } else {
        vec![xae_t15_rec_expr_ty(prod, env, None, ctx)]
    }
}

/// Audits a list of expressions returning their static types in order.
// local
fn xae_t15_rec_expr_list_tys(es: Val, env: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(es)) {
        reverse(acc)
    } else {
        xae_t15_rec_expr_list_tys(tail(es), env, ctx, cons(xae_t15_rec_expr_ty(head(es), env, None, ctx), acc))
    }
}

/// Checks each `bind`/`mv-let` binder against its producer slot type using `'let` (no-unguarded-cast) context.
// local
fn xae_t15_rec_bind_vars(vs: Val, ptys: Val, env: Val, ctx: Val) -> Val {
    if (!pairp(vs)) {
        env
    } else {
        let v = head(vs);
        let pty = (if pairp(ptys) { head(ptys) } else { sym("any") });
        let rest_ptys = (if pairp(ptys) { tail(ptys) } else { None });
        if (pairp(v) && symbolp(head(v)) && pairp(tail(v))) {
            let vn = string_downcase(head(v).to_string());
            let want = xae_t15_static_ty(head(tail(v)), al_at(ctx, 0), HashMap::new());
            xae_t15_chk_flow(pty, want, sym("bind"));
            xae_t15_rec_bind_vars(tail(vs), rest_ptys, xae_t15_env_put_raw(map_put(env, vn, want), vn, head(tail(v))), ctx)
        } else {
            let vn = (if (symbolp(v) && (!v.is_none())) { string_downcase(v.to_string()) } else { "" });
            xae_t15_rec_bind_vars(tail(vs), rest_ptys, (if (vn == "") { env } else { xae_t15_env_put_raw(map_put(env, vn, pty), vn, None) }), ctx)
        }
    }
}

/// Audits `let`/`let*`/`par-let` binders, enforcing the Section 4.3 no-unguarded-cast rule on typed record binders.
// local
fn xae_t15_rec_let_bnds(bnds: Val, outer: Val, cur: Val, is_star: bool, ctx: Val) -> Val {
    if (!pairp(bnds)) {
        cur
    } else {
        let b = head(bnds);
        let rhs_env = (if al_truthy(&(is_star)) { cur } else { outer });
        if (!(pairp(b) && pairp(tail(b)))) {
            xae_t15_rec_let_bnds(tail(bnds), outer, cur, is_star, ctx)
        } else {
            let lhs = head(b);
            let rhs = head(tail(b));
            if (pairp(lhs) && symbolp(head(lhs)) && pairp(tail(lhs))) {
                let vn = string_downcase(head(lhs).to_string());
                let want = xae_t15_static_ty(head(tail(lhs)), al_at(ctx, 0), HashMap::new());
                let rty = xae_t15_rec_expr_ty(rhs, rhs_env, want, ctx);
                xae_t15_chk_flow(rty, want, sym("let"));
                xae_t15_rec_let_bnds(tail(bnds), outer, xae_t15_env_put_raw(map_put(cur, vn, want), vn, head(tail(lhs))), is_star, ctx)
            } else {
                let vn = (if symbolp(lhs) { string_downcase(lhs.to_string()) } else { "" });
                let rty = xae_t15_rec_expr_ty(rhs, rhs_env, None, ctx);
                let raw_ty = if (vn == "") {
                    None
                } else {
                    xae_t15_infer_raw_ty(rhs, al_map_get_or(rhs_env, sym("__raw_env"), HashMap::new()), ctx)
                };
                xae_t15_rec_let_bnds(tail(bnds), outer, (if (vn == "") { cur } else { xae_t15_env_put_raw(map_put(cur, vn, rty), vn, raw_ty) }), is_star, ctx)
            }
        }
    }
}

/// Audits `(get r k)` / `(map-get r k)` on rigid and literal record types.
// local
fn xae_t15_rec_op_get(args: Val, env: Val, ctx: Val) -> Val {
    if (!(xae_proper_list_len_loop(args, 0) == 2)) {
        sym("any")
    } else {
        let rt = xae_t15_rec_expr_ty(head(args), env, None, ctx);
        let k = xae_t15_lit_kw(head(tail(args)));
        if (al_truthy(&(xae_t15_rec_ty_p(rt))) && (!k.is_none())) {
            let fmap = al_at(rt, 2);
            if fmap.contains_key(k) {
                let fld = fmap.get(k);
                if al_truthy(&(al_at(fld, 0))) {
                    vec![sym("opt"), al_at(fld, 1)]
                } else {
                    al_at(fld, 1)
                }
            } else if al_truthy(&(al_at(rt, 4))) {
                xae_raise(concat("Type error: record has no key ", k, " (declared keys: ", xae_t15_declared_keys_str(fmap), ")"))
            } else {
                "bool"
            }
        } else {
            sym("any")
        }
    }
}

/// Audits `(get-or r k d)` / `(map-get-or r k d)` on rigid and literal record types.
// local
fn xae_t15_rec_op_get_or(args: Val, env: Val, ctx: Val) -> Val {
    if (!(xae_proper_list_len_loop(args, 0) == 3)) {
        sym("any")
    } else {
        let rt = xae_t15_rec_expr_ty(head(args), env, None, ctx);
        let k = xae_t15_lit_kw(head(tail(args)));
        let dty = xae_t15_rec_expr_ty(nth(2, args), env, None, ctx);
        if (al_truthy(&(xae_t15_rec_ty_p(rt))) && (!k.is_none())) {
            let fmap = al_at(rt, 2);
            if fmap.contains_key(k) {
                let fty = al_at(fmap.get(k), 1);
                if ((!((nth(2, args)).is_none())) && stringp(fty) && stringp(dty) && (!(fty == dty))) {
                    xae_raise(concat("Type error: default for record key ", k, " expects ", fty, ", got ", dty))
                } else {
                    fty
                }
            } else if al_truthy(&(al_at(rt, 4))) {
                xae_raise(concat("Type error: record has no key ", k, " (declared keys: ", xae_t15_declared_keys_str(fmap), ")"))
            } else {
                dty
            }
        } else {
            sym("any")
        }
    }
}

/// Audits `(put r k v)` / `(map-put r k v)` on rigid and literal record types.
// local
fn xae_t15_rec_op_put(args: Val, env: Val, ctx: Val) -> Val {
    if (!(xae_proper_list_len_loop(args, 0) == 3)) {
        sym("any")
    } else {
        let rt = xae_t15_rec_expr_ty(head(args), env, None, ctx);
        let k = xae_t15_lit_kw(head(tail(args)));
        let vty = xae_t15_rec_expr_ty(nth(2, args), env, None, ctx);
        if (al_truthy(&(xae_t15_rec_ty_p(rt))) && (!k.is_none())) {
            let fmap = al_at(rt, 2);
            if fmap.contains_key(k) {
                let fty = al_at(fmap.get(k), 1);
                if al_truthy(&(al_at(rt, 4))) {
                    if (stringp(fty) && stringp(vty) && (!(fty == vty))) {
                        xae_raise(concat("Type error: record key ", k, " expects ", fty, ", got ", vty));
                    } else {
                        xae_t15_chk_flow(vty, fty, sym("boundary"));
                    }
                    rt
                } else {
                    vec![sym("rec"), al_at(rt, 1), map_put(fmap, k, vec![None, vty]), al_at(rt, 3), None]
                }
            } else if al_truthy(&(al_at(rt, 4))) {
                xae_raise(concat("Type error: record has no key ", k, " (declared keys: ", xae_t15_declared_keys_str(fmap), ")"))
            } else {
                vec![sym("rec"), al_at(rt, 1), map_put(fmap, k, vec![None, vty]), al_at(rt, 3), None]
            }
        } else {
            sym("any")
        }
    }
}

/// Audits `(del r k)` / `(map-del r k)` on rigid and literal record types, rejecting deletion of required rigid keys.
// local
fn xae_t15_rec_op_del(args: Val, env: Val, ctx: Val) -> Val {
    if (!(xae_proper_list_len_loop(args, 0) == 2)) {
        sym("any")
    } else {
        let rt = xae_t15_rec_expr_ty(head(args), env, None, ctx);
        let k = xae_t15_lit_kw(head(tail(args)));
        if (al_truthy(&(xae_t15_rec_ty_p(rt))) && (!k.is_none())) {
            let fmap = al_at(rt, 2);
            if (!fmap.contains_key(k)) {
                if al_truthy(&(al_at(rt, 4))) {
                    xae_raise(concat("Type error: record has no key ", k, " (declared keys: ", xae_t15_declared_keys_str(fmap), ")"))
                } else {
                    rt
                }
            } else if (al_truthy(&(al_at(rt, 4))) && (!(al_truthy(&(al_at(fmap.get(k), 0)))))) {
                xae_raise(concat("Type error: cannot delete required record key ", k))
            } else if al_truthy(&(al_at(rt, 4))) {
                rt
            } else {
                vec![sym("rec"), al_at(rt, 1), map_del(fmap, k), al_at(rt, 3), None]
            }
        } else {
            sym("any")
        }
    }
}

/// Audits `(map-merge r1 r2)` on two closed records per Section 4.4.
// local
fn xae_t15_rec_op_merge(args: Val, env: Val, ctx: Val) -> Val {
    if (!(xae_proper_list_len_loop(args, 0) == 2)) {
        sym("any")
    } else {
        let r1 = xae_t15_rec_expr_ty(head(args), env, None, ctx);
        let r2 = xae_t15_rec_expr_ty(head(tail(args)), env, None, ctx);
        if (al_truthy(&(xae_t15_rec_ty_p(r1))) &&
            al_truthy(&(xae_t15_rec_ty_p(r2))) &&
            al_truthy(&(al_at(r1, 1))) &&
            al_truthy(&(al_at(r2, 1)))) {
            vec![
                sym("rec"),
                true,
                xae_t15_merge_fmaps(map_keys(al_at(r2, 2)), al_at(r1, 2), al_at(r2, 2)),
                None,
                (if al_truthy(&(al_at(r1, 4))) { al_at(r2, 4) } else { None })
            ]
        } else {
            sym("bare-map")
        }
    }
}

/// Merges two closed record field maps with right-hand precedence for required keys and join for optional right keys.
// local
fn xae_t15_merge_fmaps(ks: Val, f1: Val, f2: Val) -> Val {
    if ks.is_none() {
        f1
    } else {
        let k = head(ks);
        let fld2 = f2.get(k);
        if ((!f1.contains_key(k)) || (!(al_truthy(&(al_at(fld2, 0)))))) {
            xae_t15_merge_fmaps(tail(ks), map_put(f1, k, fld2), f2)
        } else {
            let fld1 = f1.get(k);
            let opt = (if al_truthy(&(al_at(fld1, 0))) { al_at(fld2, 0) } else { None });
            let ty = (if (al_at(fld1, 1) == al_at(fld2, 1)) { al_at(fld1, 1) } else { sym("any") });
            xae_t15_merge_fmaps(tail(ks), map_put(f1, k, vec![opt, ty]), f2)
        }
    }
}

/// Walks argument expressions without expecting a specific record type.
// local
fn xae_t15_rec_walk_args(args: Val, env: Val, ctx: Val) -> Val {
    if (!pairp(args)) {
        true
    } else {
        xae_t15_rec_expr_ty(head(args), env, None, ctx);
        xae_t15_rec_walk_args(tail(args), env, ctx)
    }
}

/// Removes bound keys of `binds` from `tpset`, leaving only still-open variables (such as row variables).
// local
fn xae_t15_rem_tpset(tpset: Val, binds: Val) -> Val {
    xae_t15_rem_keys(map_keys(binds), tpset)
}

/// Deletes each key of `ks` from map `m`.
// local
fn xae_t15_rem_keys(ks: Val, m: Val) -> Val {
    if (!pairp(ks)) {
        m
    } else {
        xae_t15_rem_keys(tail(ks), map_del(m, head(ks)))
    }
}

/// Audits a call to a known top-level function or trait method, substituting type vars and associated-type
/// projections in formal parameter and return types before checking record flows and instantiating row variables.
// local
fn xae_t15_rec_audit_call(h: String, args: Val, env: Val, ctx: Val) -> Val {
    if env.contains_key(h) {
        xae_t15_rec_walk_args(args, env, ctx);
        sym("any")
    } else {
        let smap = al_at(ctx, 0);
        let renv = al_map_get_or(env, sym("__raw_env"), HashMap::new());
        let sig = (al_at(ctx, 4)).get(h);
        let msig = (if sig.is_none() { (al_at(ctx, 3)).get(h) } else { None });
        if (!sig.is_none()) {
            let tps = al_at(sig, 1);
            let tpset = xae_tparam_set(tps, HashMap::new());
            let ptys = al_at(sig, 2);
            let rty_raw = al_at(sig, 3);
            if (!pairp(tps)) {
                let rmap = xae_t15_rec_audit_call_args(args, ptys, env, smap, tpset, ctx, HashMap::new());
                let rty = xae_t15_static_ty(rty_raw, smap, tpset);
                xae_t15_subst_row_ret(rty, rmap)
            } else {
                let atys = xae_t15_infer_arg_tys(args, renv, ctx, None);
                let (_ok, b1) = xae_t15_match_ty_list(ptys, atys, tpset, smap, HashMap::new());
                let ptys2 = (if (b1.len() > 0) { xae_t15_subst_proj_list(ptys, b1, ctx, 0, None) } else { ptys });
                let rty2 = if ((!rty_raw.is_none()) && (b1.len() > 0)) {
                    xae_t15_subst_and_proj(rty_raw, b1, ctx, 0)
                } else {
                    rty_raw
                };
                let tpset2 = xae_t15_rem_tpset(tpset, b1);
                let rmap = xae_t15_rec_audit_call_args(args, ptys2, env, smap, tpset2, ctx, HashMap::new());
                let rty = xae_t15_static_ty(rty2, smap, tpset2);
                xae_t15_subst_row_ret(rty, rmap)
            }
        } else if (!msig.is_none()) {
            let trec = (al_at(ctx, 1)).get(al_at(msig, 0));
            let tps = (if trec.is_none() { None } else { al_at(trec, 1) });
            let tpset = xae_tparam_set(tps, HashMap::new());
            let ptys = al_at(msig, 2);
            let rty_raw = al_at(msig, 3);
            let atys = xae_t15_infer_arg_tys(args, renv, ctx, None);
            let (_ok, b1) = xae_t15_match_ty_list(ptys, atys, tpset, smap, HashMap::new());
            let ptys2 = (if (b1.len() > 0) { xae_t15_subst_proj_list(ptys, b1, ctx, 0, None) } else { ptys });
            let rty2 = if ((!rty_raw.is_none()) && (b1.len() > 0)) {
                xae_t15_subst_and_proj(rty_raw, b1, ctx, 0)
            } else {
                rty_raw
            };
            let tpset2 = xae_t15_rem_tpset(tpset, b1);
            xae_t15_rec_audit_call_args(args, ptys2, env, smap, tpset2, ctx, HashMap::new());
            xae_t15_static_ty(rty2, smap, tpset2)
        } else {
            xae_t15_rec_walk_args(args, env, ctx);
            sym("any")
        }
    }
}

/// Collects fields of `a-fm` not declared in `e-fm` into a row binding `#(closed rem-fmap)` for row variable `rvar`.
// local
fn xae_t15_row_rem_fields(ks: Val, a_fm: Val, e_fm: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        xae_t15_row_rem_fields(tail(ks), a_fm, e_fm, (if e_fm.contains_key(k) { acc } else { map_put(acc, k, a_fm.get(k)) }))
    }
}

/// Instantiates a row variable on a record return type from `rmap`, reconstructing the caller's exact record shape.
// local
fn xae_t15_subst_row_ret(rty: Val, rmap: Val) -> Val {
    if (al_truthy(&(xae_t15_rec_ty_p(rty))) &&
        (!((al_at(rty, 3)).is_none())) &&
        rmap.contains_key(al_at(rty, 3))) {
        let rb = rmap.get(al_at(rty, 3));
        let r_cl = al_at(rb, 0);
        let r_fm = al_at(rb, 1);
        let merged = xae_t15_add_row_fields(map_keys(r_fm), r_fm, al_at(rty, 2));
        vec![sym("rec"), r_cl, merged, None, al_at(rty, 4)]
    } else {
        rty
    }
}

/// Copies disjoint row fields `r-fm` into declared output record field map `out-fm`.
// local
fn xae_t15_add_row_fields(ks: Val, r_fm: Val, out_fm: Val) -> Val {
    if ks.is_none() {
        out_fm
    } else {
        let k = head(ks);
        xae_t15_add_row_fields(tail(ks), r_fm, (if out_fm.contains_key(k) { out_fm } else { map_put(out_fm, k, r_fm.get(k)) }))
    }
}

/// Checks each actual argument against its formal parameter static type and records row variable bindings in `rmap`.
// local
fn xae_t15_rec_audit_call_args(args: Val, ptys: Val, env: Val, smap: Val, tpset: Val, ctx: Val, rmap: Val) -> Val {
    if (!pairp(args)) {
        rmap
    } else {
        let want = (if pairp(ptys) { xae_t15_static_ty(head(ptys), smap, tpset) } else { None });
        let aty = xae_t15_rec_expr_ty(head(args), env, want, ctx);
        let _ok = (if (!want.is_none()) { xae_t15_chk_flow(aty, want, sym("boundary")) } else { true });
        let rmap2 = if (al_truthy(&(xae_t15_rec_ty_p(want))) &&
                (!((al_at(want, 3)).is_none())) &&
                al_truthy(&(xae_t15_rec_ty_p(aty)))) {
            map_put(rmap, al_at(want, 3), vec![
                al_at(aty, 1),
                xae_t15_row_rem_fields(map_keys(al_at(aty, 2)), al_at(aty, 2), al_at(want, 2), HashMap::new())
            ])
        } else {
            rmap
        };
        xae_t15_rec_audit_call_args(tail(args), (if pairp(ptys) { tail(ptys) } else { None }), env, smap, tpset, ctx, rmap2)
    }
}

/// Walks top-level forms stamping resolved multi-parameter / return-only trait calls with their `__xae_b_impl:` helper.
// local
fn xae_t15_stamp_forms(forms: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        reverse(acc)
    } else {
        xae_t15_stamp_forms(tail(forms), ctx, cons(xae_t15_stamp_top(head(forms), ctx), acc))
    }
}

/// Stamps calls inside one top-level form (skipping type/trait declarations and rewriting def/impl bodies).
// local
fn xae_t15_stamp_top(f: Val, ctx: Val) -> Val {
    if (!(pairp(f) && symbolp(head(f)) && (!head(f).is_none()))) {
        xae_t15_stamp_expr(f, HashMap::new(), None, None, ctx)
    } else {
        let h = string_downcase(head(f).to_string());
        if ((h == "type") || (h == "struct") || (h == "defstruct") || (h == "data") || (h == "trait")) {
            f
        } else if (h == "impl") {
            let isp = xae_t15_impl_par_form_p(tail(f));
            let hdr_part = if al_truthy(&(isp)) {
                vec![head(f), head(tail(f)), nth(2, f)]
            } else {
                vec![head(f), head(tail(f))]
            };
            let ihdr = (if al_truthy(&(isp)) { nth(2, f) } else { head(tail(f)) });
            let items = (if al_truthy(&(isp)) { tail(tail(tail(f))) } else { tail(tail(f)) });
            let dflts = (if (!al_truthy(&(isp))) { xae_t15_impl_synth_dflts(ihdr, items, ctx) } else { None });
            if al_truthy(&(isp)) {
                f
            } else {
                append(hdr_part, xae_t15_stamp_impl_items(append(items, dflts), ctx, None))
            }
        } else if al_truthy(&(xae_impl_def_head_p(head(f)))) {
            xae_t15_stamp_def(f, ctx)
        } else {
            xae_t15_stamp_expr(f, HashMap::new(), None, None, ctx)
        }
    }
}

/// Synthesizes stamped concrete default methods omitted by a concrete multi-parameter impl (e.g. Bijection).
// local
fn xae_t15_impl_synth_dflts(ihdr: Val, items: Val, ctx: Val) -> Val {
    if (!(pairp(ihdr) && symbolp(head(ihdr)) && (!head(ihdr).is_none()))) {
        None
    } else {
        let tnm = string_downcase(head(ihdr).to_string());
        let trec = (al_at(ctx, 1)).get(tnm);
        if (trec.is_none() || (!(pairp(tail(al_at(trec, 1))))) || (al_at(trec, 4)).is_none()) {
            None
        } else {
            let tps = al_at(trec, 1);
            let submap = xae_t15_build_submap(tps, tail(ihdr), xae_t15_scan_assoc_binds(items, HashMap::new()), HashMap::new());
            let scope = xae_t15_subst_supers(al_at(trec, 3), submap, None);
            let defined = xae_t15_impl_def_names(items, HashMap::new());
            xae_t15_synth_dflts_loop(al_at(trec, 4), defined, submap, scope, ctx, None)
        }
    }
}

/// Collects lowercase names of `def` members already present in an impl body.
// local
fn xae_t15_impl_def_names(items: Val, acc: Val) -> Val {
    if (!pairp(items)) {
        acc
    } else {
        let it = head(items);
        xae_t15_impl_def_names(tail(items), if (pairp(it) &&
                al_truthy(&(xae_impl_def_head_p(head(it)))) &&
                pairp(tail(it)) &&
                symbolp(head(tail(it)))) {
            map_put(acc, string_downcase(head(tail(it)).to_string()), true)
        } else {
            acc
        })
    }
}

/// Substitutes target types into a trait's `:super` specs to build concrete in-scope `(trait name args)` entries.
// local
fn xae_t15_subst_supers(sups: Val, submap: Val, acc: Val) -> Val {
    if (!pairp(sups)) {
        reverse(acc)
    } else {
        let s = head(sups);
        if (pairp(s) && symbolp(head(s))) {
            xae_t15_subst_supers(tail(sups), submap, cons(
                vec![
                    sym("trait"),
                    string_downcase(head(s).to_string()),
                    xae_t15_subst_many_list(tail(s), submap, None)
                ],
                acc
            ))
        } else {
            xae_t15_subst_supers(tail(sups), submap, acc)
        }
    }
}

/// Instantiates each omitted default method with concrete parameter/return types and stamped body.
// local
fn xae_t15_synth_dflts_loop(dflts: Val, defined: Val, submap: Val, scope: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(dflts)) {
        reverse(acc)
    } else {
        let d = head(dflts);
        let mnm = string_downcase(head(tail(d)).to_string());
        if defined.contains_key(mnm) {
            xae_t15_synth_dflts_loop(tail(dflts), defined, submap, scope, ctx, acc)
        } else {
            let ps = xae_t15_subst_param_specs(nth(2, d), submap, None);
            let after = tail(tail(tail(d)));
            let has_ret = xae_return_arrow_p(after);
            let ret = (if al_truthy(&(has_ret)) { xae_t15_subst_many(head(tail(after)), submap) } else { None });
            let body = (if al_truthy(&(has_ret)) { tail(tail(after)) } else { after });
            let env0 = xae_t15_stamp_bind_params(ps, HashMap::new());
            let sbody = xae_t15_stamp_seq(body, env0, ret, scope, ctx, None);
            let nd = cons(
                head(d),
                cons(
                    head(tail(d)),
                    cons(ps, (if al_truthy(&(has_ret)) { cons(sym("->"), cons(ret, sbody)) } else { sbody }))
                )
            );
            xae_t15_synth_dflts_loop(tail(dflts), defined, submap, scope, ctx, cons(nd, acc))
        }
    }
}

/// Substitutes type variables inside a `((x T) ...)` parameter list without renaming parameter identifiers.
// local
fn xae_t15_subst_param_specs(ps: Val, submap: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        let p = head(ps);
        xae_t15_subst_param_specs(tail(ps), submap, cons(
            if (pairp(p) && pairp(tail(p))) {
                vec![head(p), xae_t15_subst_many(head(tail(p)), submap)]
            } else {
                p
            },
            acc
        ))
    }
}

/// Splits raw `(requires ...)` / `(ensures ...)` / `(decreases ...)` contract forms without stripping their heads.
// local
fn xae_t15_split_raw_contracts(forms: Val, cacc: Val) -> Val {
    if (pairp(forms) &&
        pairp(tail(forms)) &&
        pairp(head(forms)) &&
        symbolp(head(head(forms))) &&
        al_truthy(&({
            let h = string_downcase(head(head(forms)).to_string());
            ((h == "requires") || ((h == "ensures") || (h == "decreases")))
        }))) {
        xae_t15_split_raw_contracts(tail(forms), cons(head(forms), cacc))
    } else {
        (reverse(cacc), forms)
    }
}

/// Stamps calls inside each `def` member of an `impl` form.
// local
fn xae_t15_stamp_impl_items(items: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(items)) {
        reverse(acc)
    } else {
        let it = head(items);
        xae_t15_stamp_impl_items(tail(items), ctx, cons(
            if (pairp(it) && al_truthy(&(xae_impl_def_head_p(head(it))))) {
                xae_t15_stamp_def(it, ctx)
            } else {
                it
            },
            acc
        ))
    }
}

/// Stamps calls inside a `def` body using its parameter types and declared return type as `" ?want"`,
/// preserving all `(requires ...)` / `(ensures ...)` / `(decreases ...)` contract wrappers intact.
// local
fn xae_t15_stamp_def(f: Val, ctx: Val) -> Val {
    let hinfo = xae_parse_fn_hdr(head(tail(f)));
    let tps = al_at(hinfo, 1);
    let wcons = al_vec_get_or(hinfo, 6, None);
    let ps = nth(2, f);
    let env0 = xae_t15_stamp_bind_params(ps, HashMap::new());
    let after = tail(tail(tail(f)));
    let has_ret = xae_return_arrow_p(after);
    let want = (if al_truthy(&(has_ret)) { head(tail(after)) } else { None });
    let after1 = (if al_truthy(&(has_ret)) { tail(tail(after)) } else { after });
    let has_cap = if pairp(after1) {
        (if pairp(tail(after1)) { xae_trait_cap_form_p(head(after1)) } else { None })
    } else {
        None
    };
    let rem = (if al_truthy(&(has_cap)) { tail(after1) } else { after1 });
    if pairp(tps) {
        f
    } else {
        let (raw_ctrs, body) = xae_t15_split_raw_contracts(rem, None);
        let nbody = xae_t15_stamp_seq(body, env0, want, wcons, ctx, None);
        let tail_2 = append(raw_ctrs, nbody);
        let tail2 = (if al_truthy(&(has_cap)) { cons(head(after1), tail_2) } else { tail_2 });
        let tail3 = (if al_truthy(&(has_ret)) { cons(head(after), cons(want, tail2)) } else { tail2 });
        cons(head(f), cons(head(tail(f)), cons(ps, tail3)))
    }
}

/// Binds parameter raw surface type expressions into `env` (mapping untyped params to nil so they still shadow globals).
// local
fn xae_t15_stamp_bind_params(ps: Val, env: Val) -> Val {
    if (!pairp(ps)) {
        env
    } else {
        let p = head(ps);
        if al_truthy(&(xae_rest_marker_p(p))) {
            xae_t15_stamp_bind_params(tail(ps), env)
        } else if (pairp(p) && symbolp(head(p)) && (!head(p).is_none()) && pairp(tail(p))) {
            xae_t15_stamp_bind_params(tail(ps), map_put(env, string_downcase(head(p).to_string()), head(tail(p))))
        } else if (symbolp(p) && (!p.is_none())) {
            xae_t15_stamp_bind_params(tail(ps), map_put(env, string_downcase(p.to_string()), None))
        } else {
            xae_t15_stamp_bind_params(tail(ps), env)
        }
    }
}

/// Threads expected type `want` through a sequence of expressions.
// local
fn xae_t15_stamp_seq(es: Val, env: Val, want: Val, scope: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(es)) {
        reverse(acc)
    } else if tail(es).is_none() {
        reverse(cons(xae_t15_stamp_expr(head(es), env, want, scope, ctx), acc))
    } else {
        xae_t15_stamp_seq(tail(es), env, want, scope, ctx, cons(xae_t15_stamp_expr(head(es), env, None, scope, ctx), acc))
    }
}

/// Lowercase normalized string key for comparing two surface type expressions.
pub fn xae_t15_ty_norm_str(t0: Val) -> String {
    string_downcase(xae_format_sexp(xae_t15_canon_ty(t0)))
}

/// Canonical spelling of a type for comparison: every `(record ...)` / `(!record ...)` inside it lists its fields
/// sorted by key (records are field-order insensitive, as in the compiler), keeping `&open` and its row variable last.
// local
fn xae_t15_canon_ty(t0: Val) -> Val {
    if al_truthy(&(xae_t15_record_form_p(t0))) {
        let r = xae_t15_parse_record(t0);
        cons(
            head(t0),
            append(
                xae_t15_canon_fields(al_at(r, 1), None),
                (if al_truthy(&(al_at(r, 0))) { None } else { (if (al_at(r, 2)).is_none() { vec![sym("&open")] } else { vec![sym("&open"), string_to_symbol(al_at(r, 2))] }) })
            )
        )
    } else if (pairp(t0) && al_truthy(&(xae_proper_list_p(t0)))) {
        xae_t15_canon_list(t0, None)
    } else {
        t0
    }
}

/// Canonicalizes each element of a proper list type form.
// local
fn xae_t15_canon_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xae_t15_canon_list(tail(xs), cons(xae_t15_canon_ty(head(xs)), acc))
    }
}

/// Rebuilds sorted parsed record fields `#(key opt-p ftype)` as `(:key [:opt] T)` forms with canonical field types.
// local
fn xae_t15_canon_fields(fields: Val, acc: Val) -> Val {
    if fields.is_none() {
        reverse(acc)
    } else {
        let f = head(fields);
        let ft = xae_t15_canon_ty(al_at(f, 2));
        let form = if al_truthy(&(al_at(f, 1))) {
            vec![string_to_symbol(al_at(f, 0)), sym(":opt"), ft]
        } else {
            vec![string_to_symbol(al_at(f, 0)), ft]
        };
        xae_t15_canon_fields(tail(fields), cons(form, acc))
    }
}

/// Finds the unique registered impl matching concrete type tuple `targets` for `tnm` (with 1-arg numeric widening).
// local
fn xae_t15_select_impl(tnm: Val, targets: Val, ctx: Val) -> Val {
    let entries = al_map_get_or(al_at(ctx, 2), tnm, None);
    let hit = xae_t15_select_impl_loop(entries, targets);
    if ((!hit.is_none()) ||
        (!pairp(targets)) ||
        (!tail(targets).is_none()) ||
        (!symbolp(head(targets)))) {
        hit
    } else {
        let s = string_downcase(head(targets).to_string());
        if (s == "i64") {
            let h1 = xae_t15_select_impl_loop(entries, vec![sym("int")]);
            if (!h1.is_none()) {
                h1
            } else {
                xae_t15_select_impl_loop(entries, vec![sym("num")])
            }
        } else if ((s == "int") || (s == "f64")) {
            xae_t15_select_impl_loop(entries, vec![sym("num")])
        } else {
            None
        }
    }
}

/// Searches scanned impl entries for an exact concrete or parameterized pattern match using each impl's exact `itpset`.
// local
fn xae_t15_select_impl_loop(entries: Val, targets: Val) -> Val {
    if (!pairp(entries)) {
        None
    } else {
        let e = head(entries);
        let itargs = al_at(e, 1);
        let itpset = al_at(e, 4);
        if al_truthy(&(xae_t15_impl_tuple_match_p(itargs, targets, itpset))) {
            e
        } else {
            xae_t15_select_impl_loop(tail(entries), targets)
        }
    }
}

/// True when impl target tuple `itargs` matches concrete tuple `targets` (only declared impl tyvars act as wildcards).
// local
fn xae_t15_impl_tuple_match_p(itargs: Val, targets: Val, itpset: Val) -> bool {
    if (itargs.is_none() && targets.is_none()) {
        true
    } else if (itargs.is_none() || targets.is_none()) {
        None
    } else {
        let p = head(itargs);
        let a = head(targets);
        if (pairp(p) &&
            pairp(a) &&
            symbolp(head(p)) &&
            symbolp(head(a)) &&
            (string_downcase(head(p).to_string()) == string_downcase(head(a).to_string()))) {
            xae_t15_impl_tuple_match_p(tail(itargs), tail(targets), itpset)
        } else if (symbolp(p) && symbolp(a) && (string_downcase(p.to_string()) == string_downcase(a.to_string()))) {
            xae_t15_impl_tuple_match_p(tail(itargs), tail(targets), itpset)
        } else if (symbolp(p) && (!p.is_none()) && itpset.contains_key(string_downcase(p.to_string()))) {
            xae_t15_impl_tuple_match_p(tail(itargs), tail(targets), itpset)
        } else {
            None
        }
    }
}

/// Resolves still-unbound trait parameters from a unique matching in-scope constraint (Section 2.6 step 3).
// local
fn xae_t15_scope_fill_binds(scope: Val, tnm: String, tps: Val, binds: Val) -> Val {
    let hits = xae_t15_scope_matches(scope, tnm, tps, binds, None);
    if (pairp(hits) && tail(hits).is_none()) {
        xae_t15_bind_tuple(tps, head(hits), binds)
    } else {
        binds
    }
}

/// Collects all in-scope constraint tuples for `tnm` whose already-bound positions agree with `binds`.
// local
fn xae_t15_scope_matches(scope: Val, tnm: String, tps: Val, binds: Val, acc: Val) -> Val {
    if (!pairp(scope)) {
        acc
    } else {
        let c = head(scope);
        if (al_eq(al_at(c, 0), sym("trait")) &&
            (al_at(c, 1) == tnm) &&
            al_truthy(&(xae_t15_tuple_agrees_p(tps, al_at(c, 2), binds)))) {
            xae_t15_scope_matches(tail(scope), tnm, tps, binds, cons(al_at(c, 2), acc))
        } else {
            xae_t15_scope_matches(tail(scope), tnm, tps, binds, acc)
        }
    }
}

/// True when every already-bound parameter in `tps` matches the corresponding position of `cargs`.
// local
fn xae_t15_tuple_agrees_p(tps: Val, cargs: Val, binds: Val) -> bool {
    if (tps.is_none() && cargs.is_none()) {
        true
    } else if (tps.is_none() || cargs.is_none()) {
        None
    } else if (binds.contains_key(head(tps)) &&
        (!(xae_t15_ty_norm_str(binds.get(head(tps))) == xae_t15_ty_norm_str(head(cargs))))) {
        None
    } else {
        xae_t15_tuple_agrees_p(tail(tps), tail(cargs), binds)
    }
}

/// Copies all positions of `cargs` into `binds` for each parameter in `tps`.
// local
fn xae_t15_bind_tuple(tps: Val, cargs: Val, binds: Val) -> Val {
    if ((!pairp(tps)) || (!pairp(cargs))) {
        binds
    } else {
        xae_t15_bind_tuple(tail(tps), tail(cargs), map_put(binds, head(tps), head(cargs)))
    }
}

/// Collects bound types for each trait parameter in `tps`, reporting the Section 2.9 determinacy error if any is unbound.
// local
fn xae_t15_extract_bound_tuple(tps: Val, binds: Val, tnm: String, m: String, acc: Val) -> Val {
    if (!pairp(tps)) {
        reverse(acc)
    } else {
        let tp = head(tps);
        if (!binds.contains_key(tp)) {
            xae_raise(concat("Type error: cannot determine type parameter ", tp, " of trait ", tnm, " at call to ", m, "; annotate the expected result type"))
        } else {
            xae_t15_extract_bound_tuple(tail(tps), binds, tnm, m, cons(binds.get(tp), acc))
        }
    }
}

/// Resolves a multi-parameter trait call using argument types, expected type `want`, and in-scope constraints,
/// stamping the selected impl helper.
// local
fn xae_t15_stamp_trait_call(h: String, args: Val, env: Val, want: Val, scope: Val, ctx: Val) -> Val {
    let smap = al_at(ctx, 0);
    let msig = (al_at(ctx, 3)).get(h);
    let tnm = al_at(msig, 0);
    let trec = (al_at(ctx, 1)).get(tnm);
    let tps = al_at(trec, 1);
    let tpset = xae_tparam_set(tps, HashMap::new());
    let ptys = al_at(msig, 2);
    let rty = al_at(msig, 3);
    let sargs = xae_t15_stamp_call_args(args, None, env, scope, ctx, None);
    let atys = xae_t15_infer_arg_tys(sargs, env, ctx, None);
    let (ok1, b1) = xae_t15_match_ty_list(ptys, atys, tpset, smap, HashMap::new());
    if (!al_truthy(&(ok1))) {
        xae_raise(concat("Type error: argument mismatch in call to trait method ", h))
    } else {
        let (ok2, b2) = if ((!want.is_none()) && (!rty.is_none())) {
    xae_t15_match_ty(rty, want, tpset, smap, b1)
} else {
    (true, b1)
};
        if (!al_truthy(&(ok2))) {
            xae_raise(concat("Type error: expected result type ", xae_format_sexp(want), " does not match trait method ", h))
        } else {
            let b3 = xae_t15_scope_fill_binds(scope, tnm, tps, b2);
            let targets = xae_t15_extract_bound_tuple(tps, b3, tnm, h, None);
            let hit = xae_t15_select_impl(tnm, targets, ctx);
            if hit.is_none() {
                xae_raise(concat("Type error: types ", xae_format_sexp(targets), " do not implement trait ", tnm))
            } else {
                cons(xae_impl_fn_sym(tnm, al_at(hit, 0), h), sargs)
            }
        }
    }
}

/// Infers surface types for a list of stamped call argument expressions.
pub fn xae_t15_infer_arg_tys(args: Val, env: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(args)) {
        reverse(acc)
    } else {
        xae_t15_infer_arg_tys(tail(args), env, ctx, cons(xae_t15_infer_raw_ty(head(args), env, ctx), acc))
    }
}

/// Stamps call arguments, threading declared callee parameter types as expected types.
// local
fn xae_t15_stamp_call_args(args: Val, ptys: Val, env: Val, scope: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(args)) {
        reverse(acc)
    } else {
        let w = (if pairp(ptys) { head(ptys) } else { None });
        xae_t15_stamp_call_args(tail(args), (if pairp(ptys) { tail(ptys) } else { None }), env, scope, ctx, cons(xae_t15_stamp_expr(head(args), env, w, scope, ctx), acc))
    }
}

/// Extracts element expected type from `(? T)` or `(list T)` or `(vec T)`.
// local
fn xae_t15_unwrap_opt_want(want: Val) -> Val {
    if (pairp(want) &&
        symbolp(head(want)) &&
        (string_downcase(head(want).to_string()) == "?") &&
        pairp(tail(want))) {
        head(tail(want))
    } else {
        want
    }
}

/// Stamps `cond` clauses, threading expected type `want` into each clause's tail expression.
// local
fn xae_t15_stamp_cond_cls(cls: Val, env: Val, want: Val, scope: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        reverse(acc)
    } else {
        let cl = head(cls);
        xae_t15_stamp_cond_cls(tail(cls), env, want, scope, ctx, cons(
            if (pairp(cl) && pairp(tail(cl))) {
                cons(
                    xae_t15_stamp_expr(head(cl), env, None, scope, ctx),
                    xae_t15_stamp_seq(tail(cl), env, want, scope, ctx, None)
                )
            } else {
                cl
            },
            acc
        ))
    }
}

/// Stamps `case` arms, threading expected type `want` into each arm's body while leaving key heads untouched.
// local
fn xae_t15_stamp_case_cls(cls: Val, env: Val, want: Val, scope: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        reverse(acc)
    } else {
        let cl = head(cls);
        xae_t15_stamp_case_cls(tail(cls), env, want, scope, ctx, cons(
            if (pairp(cl) && pairp(tail(cl))) {
                cons(head(cl), xae_t15_stamp_seq(tail(cl), env, want, scope, ctx, None))
            } else {
                cl
            },
            acc
        ))
    }
}

/// Stamps `match`/`recv-match` arms, binding pattern variables against `scr-ty` and threading `want` into each arm body.
// local
fn xae_t15_stamp_match_cls(scr_ty: Val, cls: Val, env: Val, want: Val, scope: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        reverse(acc)
    } else {
        let cl = head(cls);
        xae_t15_stamp_match_cls(scr_ty, tail(cls), env, want, scope, ctx, cons(
            if (pairp(cl) && pairp(tail(cl))) {
                {
                    let env2 = xae_t15_bind_pat_env(head(cl), scr_ty, env, ctx);
                    cons(head(cl), xae_t15_stamp_seq(tail(cl), env2, want, scope, ctx, None))
                }
            } else {
                cl
            },
            acc
        ))
    }
}

/// Shadows pattern-bound variable names in `env` as untyped so outer types or globals do not leak inside match arms.
// local
fn xae_t15_shadow_pat_vars(pat: Val, env: Val) -> Val {
    if (symbolp(pat) && (!pat.is_none())) {
        map_put(env, string_downcase(pat.to_string()), None)
    } else if pairp(pat) {
        xae_t15_shadow_pat_vars(tail(pat), xae_t15_shadow_pat_vars(head(pat), env))
    } else {
        env
    }
}

/// Extracts `(values T1 ...)` expected producer type and extended `env` from `bind`/`mv-let` binders.
// local
fn xae_t15_stamp_bind_vars(vs: Val, env: Val, tacc: Val) -> Val {
    if (!pairp(vs)) {
        (cons(sym("values"), reverse(tacc)), env)
    } else {
        let v = head(vs);
        if (pairp(v) && symbolp(head(v)) && pairp(tail(v))) {
            xae_t15_stamp_bind_vars(tail(vs), map_put(env, string_downcase(head(v).to_string()), head(tail(v))), cons(head(tail(v)), tacc))
        } else {
            let vn = (if (symbolp(v) && (!v.is_none())) { string_downcase(v.to_string()) } else { "" });
            xae_t15_stamp_bind_vars(tail(vs), (if (vn == "") { env } else { map_put(env, vn, None) }), cons(sym("any"), tacc))
        }
    }
}

/// Evaluates a projection `(Assoc T1 ... Tn)` at concrete argument tuple `cargs`, returning the bound type or nil.
pub fn xae_t15_eval_assoc_proj(anm: String, cargs: Val, ctx: Val) -> Val {
    let smap = al_at(ctx, 0);
    let arec = xae_t15_lookup_assoc(anm, smap);
    if arec.is_none() {
        None
    } else {
        let tnm = al_at(arec, 0);
        let hit = xae_t15_select_impl(tnm, cargs, ctx);
        if hit.is_none() {
            None
        } else {
            let abinds = al_at(hit, 3);
            let raw_b = (if abinds.contains_key(anm) { abinds.get(anm) } else { abinds.get(xae_base_name(anm)) });
            let itpset = al_at(hit, 4);
            if raw_b.is_none() {
                None
            } else if (itpset.len() == 0) {
                raw_b
            } else {
                let (_ok, sub) = xae_t15_match_ty_list(al_at(hit, 1), cargs, itpset, smap, HashMap::new());
                xae_t15_subst_many(raw_b, sub)
            }
        }
    }
}

/// Checks all `:where` equality constraints `(= (Assoc ...) T)` and trait constraints for a concrete generic call.
// local
fn xae_t15_chk_where_call(wcons: Val, binds: Val, fnm: String, ctx: Val) -> bool {
    if (!pairp(wcons)) {
        true
    } else {
        let c = head(wcons);
        if al_eq(al_at(c, 0), sym("eq")) {
            let anm = al_at(c, 1);
            let cargs = xae_t15_subst_proj_list(al_at(c, 2), binds, ctx, 0, None);
            let want_ty = xae_t15_subst_and_proj(al_at(c, 3), binds, ctx, 0);
            let got_ty = xae_t15_eval_assoc_proj(anm, cargs, ctx);
            if ((!got_ty.is_none()) && (!(xae_t15_ty_norm_str(got_ty) == xae_t15_ty_norm_str(want_ty)))) {
                xae_raise(concat("Type error: (", anm, " ", xae_format_sexp(head(cargs)), ") is ", xae_format_sexp(got_ty), ", but ", fnm, " requires ", xae_format_sexp(want_ty)))
            } else {
                xae_t15_chk_where_call(tail(wcons), binds, fnm, ctx)
            }
        } else {
            let tnm = al_at(c, 1);
            let cargs = xae_t15_subst_proj_list(xae_t18b_strip_eff_args(al_at(c, 2)), binds, ctx, 0, None);
            let hit = xae_t15_select_impl(tnm, cargs, ctx);
            if hit.is_none() {
                xae_raise(concat("Type error: types ", xae_format_sexp(cargs), " do not implement trait ", tnm))
            } else {
                xae_t15_chk_where_call(tail(wcons), binds, fnm, ctx)
            }
        }
    }
}

/// Checks shorthand `(tp Trait ...)` constraints against concrete bindings in `binds`.
// local
fn xae_t15_chk_cns_call(cns: Val, binds: Val, ctx: Val) -> bool {
    if (!pairp(cns)) {
        true
    } else {
        let tp = head(head(cns));
        let trs = tail(head(cns));
        let ty = binds.get(tp);
        if (!ty.is_none()) {
            xae_t15_chk_cns_traits(trs, ty, ctx);
        } else {
            true;
        }
        xae_t15_chk_cns_call(tail(cns), binds, ctx)
    }
}

/// Checks each single-parameter trait in `trs` has an impl for `ty`.
// local
fn xae_t15_chk_cns_traits(trs: Val, ty: Val, ctx: Val) -> bool {
    if (!pairp(trs)) {
        true
    } else if (xae_t15_select_impl(head(trs), vec![ty], ctx)).is_none() {
        xae_raise(concat("Type error: type ", xae_format_sexp(ty), " does not implement trait ", head(trs)))
    } else {
        xae_t15_chk_cns_traits(tail(trs), ty, ctx)
    }
}

/// True when `tp` appears in `cns` or in any constraint of `wcons`.
// local
fn xae_t15_tp_constrained_p(tp: String, cns: Val, wcons: Val) -> bool {
    if (!((xae_tcon_traits_of(cns, tp)).is_none())) {
        true
    } else {
        xae_t15_wcons_mentions_tp_p(wcons, tp)
    }
}

/// Checks whether any constraint in `wcons` mentions lowercase symbol `tp`.
// local
fn xae_t15_wcons_mentions_tp_p(wcons: Val, tp: String) -> bool {
    if (!pairp(wcons)) {
        None
    } else if al_truthy(&({
        let c = head(wcons);
        if al_eq(al_at(c, 0), sym("eq")) {
            al_or(xae_t15_sexp_has_sym_p(al_at(c, 2), tp), || xae_t15_sexp_has_sym_p(al_at(c, 3), tp))
        } else {
            xae_t15_sexp_has_sym_p(al_at(c, 2), tp)
        }
    })) {
        true
    } else {
        xae_t15_wcons_mentions_tp_p(tail(wcons), tp)
    }
}

/// True when `x` contains a symbol matching lowercase `tp`.
// local
fn xae_t15_sexp_has_sym_p(x: Val, tp: String) -> bool {
    if (symbolp(x) && (!x.is_none())) {
        (string_downcase(x.to_string()) == tp)
    } else if pairp(x) {
        al_or(xae_t15_sexp_has_sym_p(head(x), tp), || xae_t15_sexp_has_sym_p(tail(x), tp))
    } else {
        None
    }
}

/// Returns the first constrained type parameter in `tps` that `binds` leaves unbound, or nil.
// local
fn xae_t15_first_unbound_ctps(tps: Val, cns: Val, wcons: Val, binds: Val) -> Val {
    if (!pairp(tps)) {
        None
    } else if (al_truthy(&(xae_t15_tp_constrained_p(head(tps), cns, wcons))) &&
        (!binds.contains_key(head(tps)))) {
        head(tps)
    } else {
        xae_t15_first_unbound_ctps(tail(tps), cns, wcons, binds)
    }
}

/// True when `wcons` carries any equality constraint or non-unary trait constraint (allowing full expected-type fixing).
// local
fn xae_t15_wcons_has_multi_or_eq_p(wcons: Val, tpset: Val) -> bool {
    if (!pairp(wcons)) {
        None
    } else if al_truthy(&({
        let c = head(wcons);
        (
            al_eq(al_at(c, 0), sym("eq")) ||
            (!(pairp(al_at(c, 2)) &&
                (tail(al_at(c, 2))).is_none() &&
                symbolp(head(al_at(c, 2))) &&
                (!((head(al_at(c, 2))).is_none())) &&
                tpset.contains_key(string_downcase((head(al_at(c, 2))).to_string()))))
        )
    })) {
        true
    } else {
        xae_t15_wcons_has_multi_or_eq_p(tail(wcons), tpset)
    }
}

/// Builds the set of return-only type parameters in `tps` (not mentioned in `ptys` outside projections).
// local
fn xae_t15_ret_only_tpset(tps: Val, ptys: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(tps)) {
        acc
    } else {
        xae_t15_ret_only_tpset(tail(tps), ptys, smap, if al_truthy(&(xae_t15_list_mentions_tp_p(ptys, head(tps), smap))) {
            acc
        } else {
            map_put(acc, head(tps), true)
        })
    }
}

/// True when parameter list `ps` includes `&rest`.
// local
fn xae_t15_has_rest_p(ps: Val) -> bool {
    if (!pairp(ps)) {
        None
    } else if al_truthy(&(xae_rest_marker_p(head(ps)))) {
        true
    } else {
        xae_t15_has_rest_p(tail(ps))
    }
}

/// Substitutes and projects parameter specs `((x T) ...)` using `b2`, optionally renaming to fresh `__xat_p<i>` binders.
// local
fn xae_t15_guard_param_specs(ps: Val, b2: Val, tpset: Val, ctx: Val, fresh: bool, idx: i64, acc: Val, nacc: Val) -> Val {
    if (!pairp(ps)) {
        (reverse(acc), reverse(nacc))
    } else {
        let p = head(ps);
        let nm = (if al_truthy(&(fresh)) { string_to_symbol(concat("__xae_g", idx.to_string())) } else { (if pairp(p) { head(p) } else { p }) });
        let raw_t = (if (pairp(p) && pairp(tail(p))) { head(tail(p)) } else { None });
        let sub_t = (if raw_t.is_none() { None } else { xae_t15_subst_and_proj(raw_t, b2, ctx, 0) });
        let smap = al_at(ctx, 0);
        let ok_t = ((!sub_t.is_none()) && (!(al_truthy(&(xae_t15_has_open_ty_p(sub_t, tpset, smap))))));
        let spec = (if al_truthy(&(ok_t)) { vec![nm, xae_t15_strip_bang_ty(sub_t)] } else { nm });
        xae_t15_guard_param_specs(tail(ps), b2, tpset, ctx, fresh, al_wrap((idx + 1)), cons(spec, acc), cons(nm, nacc))
    }
}

/// Builds a typed `(funcall (lambda <gsps> [-> <gret>] <body...>) <sargs...>)` enforcing specialized runtime guards.
// local
fn xae_t15_make_guard_call(gsps: Val, has_ret: Val, ret_sub: Val, body_forms: Val, sargs: Val, tpset: Val, smap: Val) -> Val {
    let ok_r = if al_truthy(&(has_ret)) {
        ((!ret_sub.is_none()) && (!(al_truthy(&(xae_t15_has_open_ty_p(ret_sub, tpset, smap))))))
    } else {
        None
    };
    let lam_tail = if al_truthy(&(ok_r)) {
        cons(sym("->"), cons(xae_t15_strip_bang_ty(ret_sub), body_forms))
    } else {
        body_forms
    };
    cons(sym("funcall"), cons(cons(sym("lambda"), cons(gsps, lam_tail)), sargs))
}

/// Resolves and specializes a call to a constrained generic, rejecting undetermined type arguments, checking `:where`
/// constraints, stamping multi-param calls, and enforcing specialized record/projection runtime guards.
// local
fn xae_t15_stamp_where_call(h: String, sig: Val, args: Val, env: Val, want: Val, scope: Val, ctx: Val) -> Val {
    let smap = al_at(ctx, 0);
    let tps = al_at(sig, 1);
    let tpset = xae_tparam_set(tps, HashMap::new());
    let ptys = al_at(sig, 2);
    let rty = al_at(sig, 3);
    let wcons = al_at(sig, 4);
    let def_f = al_at(sig, 5);
    let cns = al_at(sig, 6);
    let want_ar = xae_proper_list_len_loop(ptys, 0);
    let got_ar = xae_proper_list_len_loop(args, 0);
    if (!(want_ar == got_ar)) {
        xae_raise(concat("Type error: constrained generic ", h, " expects ", want_ar.to_string(), " arguments"))
    } else {
        let sargs = xae_t15_stamp_call_args(args, None, env, scope, ctx, None);
        let atys = xae_t15_infer_arg_tys(sargs, env, ctx, None);
        let (ok1, b1) = xae_t15_match_ty_list(ptys, atys, tpset, smap, HashMap::new());
        if (!al_truthy(&(ok1))) {
            xae_raise(concat("Type error: argument mismatch in call to constrained generic ", h))
        } else {
            let wset = if al_truthy(&(xae_t15_wcons_has_multi_or_eq_p(wcons, tpset))) {
                tpset
            } else {
                xae_t15_ret_only_tpset(tps, ptys, smap, HashMap::new())
            };
            let (_ok2, b2) = if ((!want.is_none()) && (!rty.is_none()) && (wset.len() > 0)) {
    xae_t15_match_ty(rty, want, wset, smap, b1)
} else {
    (true, b1)
};
            let miss = xae_t15_first_unbound_ctps(tps, cns, wcons, b2);
            if (!miss.is_none()) {
                xae_raise(concat("Type error: cannot infer type argument ", miss, " of constrained generic ", h))
            } else {
                let _wc = xae_t15_chk_where_call(wcons, b2, h, ctx);
                let _cc = xae_t15_chk_cns_call(cns, b2, ctx);
                let ps = nth(2, def_f);
                let after = tail(tail(tail(def_f)));
                let has_ret = xae_return_arrow_p(after);
                let raw_ret = (if al_truthy(&(has_ret)) { head(tail(after)) } else { None });
                let ret_sub = (if al_truthy(&(has_ret)) { xae_t15_subst_and_proj(raw_ret, b2, ctx, 0) } else { None });
                let after1 = (if al_truthy(&(has_ret)) { tail(tail(after)) } else { after });
                let has_cap = if pairp(after1) {
                    (if pairp(tail(after1)) { xae_trait_cap_form_p(head(after1)) } else { None })
                } else {
                    None
                };
                let rem = (if al_truthy(&(has_cap)) { tail(after1) } else { after1 });
                let need_g = if (!al_truthy(&(xae_t15_has_rest_p(ps)))) {
                    al_or(
                        xae_t15_list_needs_guard_p(ptys, tpset, smap),
                        || (if al_truthy(&(has_ret)) { xae_t15_needs_guard_ty_p(raw_ret, tpset, smap) } else { None })
                    )
                } else {
                    None
                };
                let (raw_ctrs, body) = xae_t15_split_raw_contracts(rem, None);
                if (al_truthy(&(xae_t15_body_has_mp_call_p(body, ctx))) &&
                    (!(al_truthy(&(xae_t15_body_calls_fn_p(body, h)))))) {
                    let (sps, _pns) = xae_t15_guard_param_specs(ps, b2, tpset, ctx, None, 0, None, None);
                    let benv = xae_t15_stamp_bind_params(sps, HashMap::new());
                    let cscope = xae_t15_subst_wcons_scope(wcons, b2, None);
                    let sbody = xae_t15_stamp_seq(body, benv, ret_sub, cscope, ctx, None);
                    if (al_truthy(&(need_g)) && raw_ctrs.is_none()) {
                        xae_t15_make_guard_call(sps, has_ret, ret_sub, sbody, sargs, tpset, smap)
                    } else {
                        cons(sym("let"), cons(xae_t15_zip_let_bnds(ps, sargs, None), sbody))
                    }
                } else if al_truthy(&(need_g)) {
                    let (gsps, gpns) = xae_t15_guard_param_specs(ps, b2, tpset, ctx, true, 0, None, None);
                    xae_t15_make_guard_call(gsps, has_ret, ret_sub, vec![cons(string_to_symbol(h), gpns)], sargs, tpset, smap)
                } else {
                    cons(string_to_symbol(h), sargs)
                }
            }
        }
    }
}

/// True when every type parameter in `tps` has a concrete binding in `binds`.
pub fn xae_t15_all_tps_bound_p(tps: Val, binds: Val) -> bool {
    if (!pairp(tps)) {
        true
    } else if binds.contains_key(head(tps)) {
        xae_t15_all_tps_bound_p(tail(tps), binds)
    } else {
        None
    }
}

/// Substitutes concrete bindings into `:where` trait constraints for in-body scope resolution.
// local
fn xae_t15_subst_wcons_scope(wcons: Val, binds: Val, acc: Val) -> Val {
    if (!pairp(wcons)) {
        reverse(acc)
    } else {
        let c = head(wcons);
        xae_t15_subst_wcons_scope(tail(wcons), binds, if al_eq(al_at(c, 0), sym("trait")) {
            cons(vec![sym("trait"), al_at(c, 1), xae_t15_subst_many_list(al_at(c, 2), binds, None)], acc)
        } else {
            acc
        })
    }
}

/// True when `expr` mentions any multi-parameter trait method in `ctx`.
// local
fn xae_t15_body_has_mp_call_p(expr: Val, ctx: Val) -> bool {
    if (pairp(expr) && symbolp(head(expr)) && (!head(expr).is_none())) {
        let h = string_downcase(head(expr).to_string());
        al_or(
            if (al_at(ctx, 3)).contains_key(h) {
                {
                    let tr = (al_at(ctx, 1)).get(al_at((al_at(ctx, 3)).get(h), 0));
                    ((!tr.is_none()) && pairp(tail(al_at(tr, 1))))
                }
            } else {
                None
            },
            || xae_t15_body_has_mp_call_p(tail(expr), ctx)
        )
    } else if pairp(expr) {
        al_or(
            xae_t15_body_has_mp_call_p(head(expr), ctx),
            || xae_t15_body_has_mp_call_p(tail(expr), ctx)
        )
    } else {
        None
    }
}

/// True when `expr` calls `fnm` recursively.
// local
fn xae_t15_body_calls_fn_p(expr: Val, fnm: String) -> bool {
    if (symbolp(expr) && (!expr.is_none())) {
        (string_downcase(expr.to_string()) == fnm)
    } else if pairp(expr) {
        al_or(xae_t15_body_calls_fn_p(head(expr), fnm), || xae_t15_body_calls_fn_p(tail(expr), fnm))
    } else {
        None
    }
}

/// Pairs parameter binder names from `ps` with evaluated argument expressions `sargs` into `let` bindings.
// local
fn xae_t15_zip_let_bnds(ps: Val, sargs: Val, acc: Val) -> Val {
    if ((!pairp(ps)) || (!pairp(sargs))) {
        reverse(acc)
    } else {
        let p = head(ps);
        let nm = (if pairp(p) { head(p) } else { p });
        xae_t15_zip_let_bnds(tail(ps), tail(sargs), cons(vec![nm, head(sargs)], acc))
    }
}

/// Stamps expressions, threading `" ?want"` through `let`/`let*`, `bind`/`mv-let`, `if`, `cond`, `case`, `match`, `when`, `progn`, `cons`, `list`, `vec`, `values`, and calls.
// local
fn xae_t15_stamp_expr(e: Val, env: Val, want: Val, scope: Val, ctx: Val) -> Val {
    if (!(pairp(e) && al_truthy(&(xae_proper_list_p(e))) && symbolp(head(e)) && (!head(e).is_none()))) {
        e
    } else {
        let h = string_downcase(head(e).to_string());
        let args = tail(e);
        let w = xae_t15_unwrap_opt_want(want);
        if ((h == "quote") || (h == "quasiquote") || (h == "__xa_vec_lit")) {
            e
        } else if ((h == "pack-dyn") && pairp(args) && pairp(tail(args))) {
            vec![head(e), head(args), xae_t15_stamp_expr(head(tail(args)), env, None, scope, ctx)]
        } else if ((h == "let") || (h == "let*") || (h == "par-let")) {
            if pairp(args) {
                let (nb, env2) = xae_t15_stamp_let_bnds(head(args), env, env, (h == "let*"), scope, ctx, None);
                cons(head(e), cons(nb, xae_t15_stamp_seq(tail(args), env2, want, scope, ctx, None)))
            } else {
                e
            }
        } else if ((h == "bind") || (h == "mv-let")) {
            if (pairp(args) && pairp(tail(args))) {
                let (pwant, env2) = xae_t15_stamp_bind_vars(head(args), env, None);
                cons(
                    head(e),
                    cons(
                        head(args),
                        cons(
                            xae_t15_stamp_expr(head(tail(args)), env, pwant, scope, ctx),
                            xae_t15_stamp_seq(tail(tail(args)), env2, want, scope, ctx, None)
                        )
                    )
                )
            } else {
                e
            }
        } else if (h == "if") {
            if (xae_proper_list_len_loop(args, 0) >= 2) {
                let c2 = xae_t15_stamp_expr(head(args), env, None, scope, ctx);
                let t2 = xae_t15_stamp_expr(head(tail(args)), env, want, scope, ctx);
                if pairp(tail(tail(args))) {
                    vec![head(e), c2, t2, xae_t15_stamp_expr(nth(2, args), env, want, scope, ctx)]
                } else {
                    vec![head(e), c2, t2]
                }
            } else {
                e
            }
        } else if (h == "cond") {
            cons(head(e), xae_t15_stamp_cond_cls(args, env, want, scope, ctx, None))
        } else if (h == "case") {
            if pairp(args) {
                cons(
                    head(e),
                    cons(
                        xae_t15_stamp_expr(head(args), env, None, scope, ctx),
                        xae_t15_stamp_case_cls(tail(args), env, want, scope, ctx, None)
                    )
                )
            } else {
                e
            }
        } else if (h == "match") {
            if pairp(args) {
                let sscr = xae_t15_stamp_expr(head(args), env, None, scope, ctx);
                let scr_ty = xae_t15_infer_raw_ty(sscr, env, ctx);
                cons(head(e), cons(sscr, xae_t15_stamp_match_cls(scr_ty, tail(args), env, want, scope, ctx, None)))
            } else {
                e
            }
        } else if (h == "recv-match") {
            cons(head(e), xae_t15_stamp_match_cls(None, args, env, want, scope, ctx, None))
        } else if ((h == "if-some") || (h == "when-some")) {
            if (pairp(args) && pairp(head(args))) {
                let spec = head(args);
                let env2 = xae_t15_bind_some_env(spec, env, ctx);
                if ((h == "if-some") && pairp(tail(args))) {
                    cons(
                        head(e),
                        cons(
                            spec,
                            cons(
                                xae_t15_stamp_expr(head(tail(args)), env2, want, scope, ctx),
                                xae_t15_stamp_seq(tail(tail(args)), env, want, scope, ctx, None)
                            )
                        )
                    )
                } else {
                    cons(head(e), cons(spec, xae_t15_stamp_seq(tail(args), env2, w, scope, ctx, None)))
                }
            } else {
                e
            }
        } else if ((h == "if-match") || (h == "when-match")) {
            if (pairp(args) && pairp(tail(args))) {
                let sscr = xae_t15_stamp_expr(head(tail(args)), env, None, scope, ctx);
                let scr_ty = xae_t15_infer_raw_ty(sscr, env, ctx);
                let env2 = xae_t15_bind_pat_env(head(args), scr_ty, env, ctx);
                if ((h == "if-match") && pairp(tail(tail(args)))) {
                    cons(
                        head(e),
                        cons(
                            head(args),
                            cons(
                                sscr,
                                cons(
                                    xae_t15_stamp_expr(nth(2, args), env2, want, scope, ctx),
                                    xae_t15_stamp_seq(tail(tail(tail(args))), env, want, scope, ctx, None)
                                )
                            )
                        )
                    )
                } else {
                    cons(
                        head(e),
                        cons(head(args), cons(sscr, xae_t15_stamp_seq(tail(tail(args)), env2, w, scope, ctx, None)))
                    )
                }
            } else {
                e
            }
        } else if ((h == "when") || (h == "unless")) {
            if pairp(args) {
                cons(
                    head(e),
                    cons(
                        xae_t15_stamp_expr(head(args), env, None, scope, ctx),
                        xae_t15_stamp_seq(tail(args), env, want, scope, ctx, None)
                    )
                )
            } else {
                e
            }
        } else if (h == "progn") {
            cons(head(e), xae_t15_stamp_seq(args, env, want, scope, ctx, None))
        } else if ((h == "cons") && (xae_proper_list_len_loop(args, 0) == 2) && pairp(w) && symbolp(head(w))) {
            let wh = string_downcase(head(w).to_string());
            if ((wh == "pair") && (xae_proper_list_len_loop(tail(w), 0) == 2)) {
                vec![
                    head(e),
                    xae_t15_stamp_expr(head(args), env, head(tail(w)), scope, ctx),
                    xae_t15_stamp_expr(head(tail(args)), env, nth(2, w), scope, ctx)
                ]
            } else if ((wh == "list") && pairp(tail(w))) {
                vec![
                    head(e),
                    xae_t15_stamp_expr(head(args), env, head(tail(w)), scope, ctx),
                    xae_t15_stamp_expr(head(tail(args)), env, w, scope, ctx)
                ]
            } else {
                cons(head(e), xae_t15_stamp_call_args(args, None, env, scope, ctx, None))
            }
        } else if (((h == "list") || (h == "vec")) &&
            pairp(w) &&
            symbolp(head(w)) &&
            ((string_downcase(head(w).to_string()) == "list") ||
                (string_downcase(head(w).to_string()) == "vec")) &&
            pairp(tail(w))) {
            cons(head(e), xae_t15_stamp_all_want(args, head(tail(w)), env, scope, ctx, None))
        } else if ((h == "values") &&
            pairp(w) &&
            symbolp(head(w)) &&
            (string_downcase(head(w).to_string()) == "values")) {
            cons(head(e), xae_t15_stamp_call_args(args, tail(w), env, scope, ctx, None))
        } else if ((h == "lambda") && pairp(args)) {
            let ps = head(args);
            let after = tail(args);
            let has_ret = xae_return_arrow_p(after);
            let lwant = (if al_truthy(&(has_ret)) { head(tail(after)) } else { None });
            let body = (if al_truthy(&(has_ret)) { tail(tail(after)) } else { after });
            let env2 = xae_t15_stamp_bind_params(ps, env);
            let nbody = xae_t15_stamp_seq(body, env2, lwant, scope, ctx, None);
            cons(
                head(e),
                cons(ps, (if al_truthy(&(has_ret)) { cons(head(after), cons(lwant, nbody)) } else { nbody }))
            )
        } else if ((!env.contains_key(h)) &&
            (al_at(ctx, 3)).contains_key(h) &&
            al_truthy(&({
                let tr = (al_at(ctx, 1)).get(al_at((al_at(ctx, 3)).get(h), 0));
                ((!tr.is_none()) && pairp(tail(al_at(tr, 1))))
            }))) {
            xae_t15_stamp_trait_call(h, args, env, w, scope, ctx)
        } else {
            let sig = (if env.contains_key(h) { None } else { (al_at(ctx, 4)).get(h) });
            if ((!sig.is_none()) && (pairp(al_at(sig, 4)) || pairp(al_at(sig, 6)))) {
                xae_t15_stamp_where_call(h, sig, args, env, w, scope, ctx)
            } else {
                let ptys = (if ((!sig.is_none()) && (al_at(sig, 1)).is_none()) { al_at(sig, 2) } else { None });
                cons(head(e), xae_t15_stamp_call_args(args, ptys, env, scope, ctx, None))
            }
        }
    }
}

/// Stamps all items in a list with one shared expected element type `ewant`.
// local
fn xae_t15_stamp_all_want(args: Val, ewant: Val, env: Val, scope: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(args)) {
        reverse(acc)
    } else {
        xae_t15_stamp_all_want(tail(args), ewant, env, scope, ctx, cons(xae_t15_stamp_expr(head(args), env, ewant, scope, ctx), acc))
    }
}

/// Stamps `let`/`let*` bindings, threading annotated binder types as expected types into their initializers.
// local
fn xae_t15_stamp_let_bnds(bnds: Val, outer: Val, cur: Val, is_star: bool, scope: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(bnds)) {
        (reverse(acc), cur)
    } else {
        let b = head(bnds);
        let rhs_env = (if al_truthy(&(is_star)) { cur } else { outer });
        if (!(pairp(b) && pairp(tail(b)))) {
            xae_t15_stamp_let_bnds(tail(bnds), outer, cur, is_star, scope, ctx, cons(b, acc))
        } else {
            let lhs = head(b);
            let rhs = head(tail(b));
            if (pairp(lhs) && symbolp(head(lhs)) && pairp(tail(lhs))) {
                let vn = string_downcase(head(lhs).to_string());
                let bty = head(tail(lhs));
                let nrhs = xae_t15_stamp_expr(rhs, rhs_env, bty, scope, ctx);
                xae_t15_stamp_let_bnds(tail(bnds), outer, map_put(cur, vn, bty), is_star, scope, ctx, cons(vec![lhs, nrhs], acc))
            } else {
                let vn = (if (symbolp(lhs) && (!lhs.is_none())) { string_downcase(lhs.to_string()) } else { "" });
                let nrhs = xae_t15_stamp_expr(rhs, rhs_env, None, scope, ctx);
                let ity = (if (vn == "") { None } else { xae_t15_infer_raw_ty(nrhs, rhs_env, ctx) });
                xae_t15_stamp_let_bnds(tail(bnds), outer, (if (vn == "") { cur } else { map_put(cur, vn, ity) }), is_star, scope, ctx, cons(vec![lhs, nrhs], acc))
            }
        }
    }
}

