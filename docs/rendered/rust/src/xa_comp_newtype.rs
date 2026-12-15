// [Alien pure view (rust) | 179 fns, 0 structs | 0 effectful]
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

/// Raises a newtype declaration diagnostic with the exact `Macro expansion error:` prefix the old macro produced.
pub fn xa_nt_err(msg: Val) -> Val {
    panic!("{}", concat("Macro expansion error: newtype: ", msg));
}

/// Lowercased name of a form's head symbol, or nil when the form is not a symbol-headed list.
pub fn xa_nt_head_name(f: Val) -> Val {
    if (pairp(f) && symbolp(head(f)) && (!head(f).is_none())) {
        string_downcase(head(f).to_string())
    } else {
        None
    }
}

/// True when `hn` spells the newtype declaration head in a scope whose `macros` aliases are `als`.
pub fn xa_nt_head_p(hn: Val, als: Val) -> Val {
    if hn.is_none() {
        None
    } else if (hn == "newtype") {
        true
    } else if (hn == "macros/newtype") {
        true
    } else if ((hn.len() > 8) && al_truthy(&(string_eq_at(hn, (hn.len() - 8), "/newtype")))) {
        (!((member(
            (&hn[0..(hn.len() - 8)] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
            als
        )).is_none()))
    } else {
        None
    }
}

/// True when a head name could be a newtype declaration in any scope (the cheap fast-path test).
pub fn xa_nt_head_any_p(hn: Val) -> Val {
    if (!hn.is_none()) {
        if (hn == "newtype") {
            true
        } else {
            (if (hn.len() > 8) { string_eq_at(hn, (hn.len() - 8), "/newtype") } else { None })
        }
    } else {
        None
    }
}

/// Aliases `m` that `(import macros :as m)` forms in one scope bind.
pub fn xa_nt_import_aliases(forms: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        acc
    } else {
        let f = head(forms);
        let al = if ((xa_nt_head_name(f) == "import") &&
                (xa_list_len(f) == 4) &&
                symbolp(nth(1, f)) &&
                (string_downcase((nth(1, f)).to_string()) == "macros") &&
                symbolp(nth(2, f)) &&
                (string_downcase((nth(2, f)).to_string()) == ":as") &&
                symbolp(nth(3, f))) {
            string_downcase((nth(3, f)).to_string())
        } else {
            None
        };
        xa_nt_import_aliases(tail(forms), (if al.is_none() { acc } else { cons(al, acc) }))
    }
}

/// True when some form of one scope's list is headed like a newtype declaration.
pub fn xa_nt_any_top_p(forms: Val) -> Val {
    if pairp(forms).is_none() {
        None
    } else if al_truthy(&(xa_nt_head_any_p(xa_nt_head_cand(head(forms))))) {
        true
    } else {
        xa_nt_any_top_p(tail(forms))
    }
}

/// True when some form of the list, or of a directly nested module body, is headed like a newtype declaration.
pub fn xa_nt_any_p(forms: Val) -> Val {
    if pairp(forms).is_none() {
        None
    } else if al_truthy(&(xa_nt_head_any_p(xa_nt_head_cand(head(forms))))) {
        true
    } else if ((xa_nt_head_cand(head(forms)) == "module") &&
        pairp(tail(head(forms))) &&
        al_truthy(&(xa_nt_any_top_p(tail(tail(head(forms))))))) {
        true
    } else {
        xa_nt_any_p(tail(forms))
    }
}

/// Desugars every newtype declaration at top level and in module bodies; returns `forms` itself when none occurs.
/// A declaration nested anywhere else raises message 9.
pub fn xa_nt_desugar_forms(forms: Val) -> Val {
    let _n = xa_nt_chk_nested(xa_nt_nested_roots(forms, None), None);
    if xa_nt_any_p(forms).is_none() {
        forms
    } else {
        xa_nt_ds_list(forms, xa_nt_import_aliases(forms, None), None)
    }
}

/// Sub-forms of the declaration positions (top level and module bodies) that may not hold a newtype declaration.
pub fn xa_nt_nested_roots(forms: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        acc
    } else if ((xa_nt_head_cand(head(forms)) == "module") &&
        pairp(tail(head(forms))) &&
        al_truthy(&(xa_asm_proper_list_p(head(forms))))) {
        xa_nt_nested_roots(xa_rev_prepend(tail(tail(head(forms))), tail(forms)), acc)
    } else if al_truthy(&(xa_nt_head_any_p(xa_nt_head_cand(head(forms))))) {
        xa_nt_nested_roots(tail(forms), acc)
    } else if (pairp(head(forms)) && al_truthy(&(xa_asm_proper_list_p(head(forms))))) {
        xa_nt_nested_roots(tail(forms), xa_rev_prepend(tail(head(forms)), acc))
    } else {
        xa_nt_nested_roots(tail(forms), acc)
    }
}

/// Pushes the bodies of `case` clauses (never their literal keys) onto `stk`.
pub fn xa_nt_case_bodies(cls: Val, stk: Val) -> Val {
    if pairp(cls).is_none() {
        stk
    } else if (pairp(head(cls)) && al_truthy(&(xa_asm_proper_list_p(head(cls))))) {
        xa_nt_case_bodies(tail(cls), xa_rev_prepend(tail(head(cls)), stk))
    } else {
        xa_nt_case_bodies(tail(cls), stk)
    }
}

/// Downcased head name of a symbol-headed form when its byte length could spell a head the declaration walks test
/// (`case`, `quote`, `module`, `newtype`, `quasiquote` or `<alias>/newtype`), else nil, so most forms skip the downcase.
pub fn xa_nt_head_cand(f: Val) -> Val {
    if (pairp(f) && symbolp(head(f)) && (!head(f).is_none())) {
        let s = head(f).to_string();
        let n = s.len();
        if (((n >= 4) && (n <= 7)) || (n == 10) || ((n > 8) && (al_at(s, (n - 8)) == 47))) {
            string_downcase(s)
        } else {
            None
        }
    } else {
        None
    }
}

/// Raises message 9 on a `newtype`-headed form below declaration position (quoted data skipped), walking proper-list
/// tails `cur` with a stack of pending tails so a nested list costs one cons instead of one per element.
pub fn xa_nt_chk_nested(cur: Val, stk: Val) -> Val {
    if (!pairp(cur)) {
        if stk.is_none() {
            true
        } else {
            xa_nt_chk_nested(head(stk), tail(stk))
        }
    } else if (!pairp(head(cur))) {
        xa_nt_chk_nested(tail(cur), stk)
    } else {
        let e = head(cur);
        let hn = xa_nt_head_cand(e);
        let stk2 = (if tail(cur).is_none() { stk } else { cons(tail(cur), stk) });
        if al_truthy(&(xa_str_in(hn, "quote", "quasiquote"))) {
            xa_nt_chk_nested(tail(cur), stk)
        } else if ((hn == "case") && pairp(tail(e)) && al_truthy(&(xa_asm_proper_list_p(e)))) {
            xa_nt_chk_nested(cons(nth(1, e), xa_nt_case_bodies(tail(tail(e)), None)), stk2)
        } else if (al_truthy(&(xa_nt_head_any_p(hn))) && pairp(tail(e)) && pairp(tail(tail(e)))) {
            xa_nt_nested_err()
        } else if al_truthy(&(xa_asm_proper_list_p(e))) {
            xa_nt_chk_nested(e, stk2)
        } else {
            xa_nt_chk_nested(tail(cur), stk)
        }
    }
}

/// Rewrites one scope's form list, recursing into directly nested module bodies.
pub fn xa_nt_ds_list(forms: Val, als: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        xa_rev_prepend(acc, forms)
    } else {
        let f = head(forms);
        let hn = xa_nt_head_name(f);
        let nf = (if al_truthy(&(xa_nt_head_p(hn, als))) { xa_nt_desugar_form(f) } else { (if ((hn == "module") && pairp(tail(f)) && al_truthy(&(xa_nt_any_top_p(tail(tail(f)))))) { cons(
            head(f),
            cons(nth(1, f), xa_nt_ds_body(tail(tail(f)), xa_nt_import_aliases(tail(tail(f)), None), None))
        ) } else { f }) });
        xa_nt_ds_list(tail(forms), als, cons(nf, acc))
    }
}

/// Rewrites one module body's form list (modules do not nest).
pub fn xa_nt_ds_body(forms: Val, als: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        xa_rev_prepend(acc, forms)
    } else {
        let f = head(forms);
        xa_nt_ds_body(tail(forms), als, cons(
            (if al_truthy(&(xa_nt_head_p(xa_nt_head_name(f), als))) { xa_nt_desugar_form(f) } else { f }),
            acc
        ))
    }
}

/// Old macro `valid-sym-p`: a non-nil symbol that is not a keyword, `!`-name, quote head or reserved prefix.
pub fn xa_nt_valid_sym_p(s: Val) -> Val {
    if (symbolp(s).is_none() || s.is_none() || al_eq(s, true)) {
        None
    } else {
        let low = string_downcase(s.to_string());
        let n = low.len();
        if (n == 0) {
            None
        } else if al_truthy(&(xa_str_in(low, "nil", "t", "&rest", "quote", "quasiquote", "unquote", "unquote-splicing"))) {
            None
        } else if (al_at(low, 0) == 58) {
            None
        } else if (al_at(low, 0) == 33) {
            None
        } else if al_truthy(&(string_eq_at(low, 0, "__xa_"))) {
            None
        } else if al_truthy(&(string_eq_at(low, 0, "__xam_"))) {
            None
        } else if al_truthy(&(string_eq_at(low, 0, "xa-std-"))) {
            None
        } else {
            true
        }
    }
}

/// Old macro `valid-binder-p`: a valid symbol with no module qualifier.
pub fn xa_nt_valid_binder_p(s: Val) -> Val {
    if al_truthy(&(xa_nt_valid_sym_p(s))) {
        (string_find(s.to_string(), "/", 0) < 0)
    } else {
        None
    }
}

/// Old macro `valid-type-ident-p`: a binder that is a bar-quoted name or not a builtin type or form name.
pub fn xa_nt_valid_type_ident_p(s: Val) -> Val {
    if al_truthy(&(xa_nt_valid_binder_p(s))) {
        {
            let low = string_downcase(s.to_string());
            (
                (string_find(low, "|", 0) >= 0) ||
                (string_find(
                    "|any|t|nil|_|?|or|tuple|future|i64|int|fixnum|f64|float|bool|boolean|str|string|sym|symbol|slice|f64-vec|i64-vec|f32-vec|i32-vec|u8-vec|vec|vector|pvec|map|pid|pair|list|fn|function|values|struct|data|type|module|import|",
                    concat("|", concat(low, "|")),
                    0
                ) < 0)
            )
        }
    } else {
        None
    }
}

/// True when `s` (text after a `!`) reads back as a number literal rather than a symbol.
pub fn xa_nt_numeric_text_p(s: Val) -> Val {
    let n = s.len();
    if (n == 0) {
        None
    } else if ((al_at(s, 0) >= 48) && (al_at(s, 0) <= 57)) {
        true
    } else if ((n > 1) &&
        ((al_at(s, 0) == 43) || (al_at(s, 0) == 45) || (al_at(s, 0) == 46)) &&
        (al_at(s, 1) >= 48) &&
        (al_at(s, 1) <= 57)) {
        true
    } else {
        None
    }
}

/// Old macro `valid-type-sym-p`: base symbols including qualified types and `!`-prefixed linear types, never `_`.
pub fn xa_nt_valid_type_sym_p(s: Val) -> Val {
    if symbolp(s) {
        if (!s.is_none()) {
            {
                let low = string_downcase(s.to_string());
                let n = low.len();
                if (n > 0) {
                    if (!(low == "_")) {
                        if (!(al_at(low, 0) == 47)) {
                            if (!(al_at(low, (n - 1)) == 47)) {
                                if (al_at(low, 0) == 33) {
                                    {
                                        let base = (&low[1..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                                        if (n > 1) {
                                            if (!(base == "_")) {
                                                if (!(al_at(base, 0) == 47)) {
                                                    if xa_nt_numeric_text_p(base).is_none() {
                                                        xa_nt_valid_sym_p(string_to_symbol(base))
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
                                    xa_nt_valid_sym_p(s)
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
}

/// Validates header parameters: type identifiers or `!e` effect parameters, unique case-insensitively.
pub fn xa_nt_chk_tparams(ps: Val, seen: Val) -> Val {
    if ps.is_none() {
        true
    } else {
        let tp = head(ps);
        let en = xa_eff_token_name(tp);
        let low = (if stringp(en) { concat("!", en) } else { (if al_truthy(&(xa_nt_valid_type_ident_p(tp))) { string_downcase(tp.to_string()) } else { xa_nt_err(concat("invalid type parameter ", format_sexp(tp))) }) });
        if al_truthy(&(member(low, seen))) {
            xa_nt_err(concat("duplicate type parameter ", format_sexp(tp)))
        } else {
            xa_nt_chk_tparams(tail(ps), cons(low, seen))
        }
    }
}

/// Validates a header as a type identifier or `(Name tp ...)` with at least one unique parameter.
pub fn xa_nt_chk_hdr(hdr: Val) -> Val {
    if symbolp(hdr) {
        if al_truthy(&(xa_nt_valid_type_ident_p(hdr))) {
            true
        } else {
            xa_nt_err(concat("invalid type name ", format_sexp(hdr)))
        }
    } else if (pairp(hdr) &&
        al_truthy(&(xa_asm_proper_list_p(hdr))) &&
        al_truthy(&(xa_nt_valid_type_ident_p(head(hdr))))) {
        if pairp(tail(hdr)) {
            xa_nt_chk_tparams(tail(hdr), vec![string_downcase(head(hdr).to_string())])
        } else {
            xa_nt_err(concat("generic type header expects at least 1 type parameter ", format_sexp(hdr)))
        }
    } else {
        xa_nt_err(concat("invalid type header ", format_sexp(hdr)))
    }
}

/// Validates a base type with the old macro's rule: a valid type symbol or a proper application of one.
pub fn xa_nt_chk_base(base: Val) -> Val {
    if (al_truthy(&(xa_nt_valid_type_sym_p(base))) ||
        (pairp(base) &&
            al_truthy(&(xa_asm_proper_list_p(base))) &&
            al_truthy(&(xa_nt_valid_type_sym_p(head(base)))) &&
            pairp(tail(base)))) {
        true
    } else {
        xa_nt_err(concat("invalid base type ", format_sexp(base)))
    }
}

/// The field name: `val` by default, else one binder other than `p` and `_`.
pub fn xa_nt_chk_field(rest: Val) -> Val {
    if rest.is_none() {
        sym("val")
    } else if (pairp(rest) && tail(rest).is_none()) {
        let f = head(rest);
        if (al_truthy(&(xa_nt_valid_binder_p(f))) &&
            (!(f.to_string() == "_")) &&
            (!(string_downcase(f.to_string()) == "p"))) {
            f
        } else {
            xa_nt_err(concat("invalid field name ", format_sexp(f)))
        }
    } else {
        xa_nt_err("expected (newtype Name BaseType [field-name])")
    }
}

/// Length slot expression of a vector type application (`(vec T N)`, `(vector T N)` or a packed `(f64-vec N)`), else nil.
pub fn xa_nt_len_slot(t0: Val) -> Val {
    let hn0 = xa_nt_head_name(t0);
    let hn = if (stringp(hn0) && (hn0.len() > 1) && (al_at(hn0, 0) == 33)) {
        (&hn0[1..hn0.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        hn0
    };
    if hn.is_none() {
        None
    } else if (al_truthy(&(xa_str_in(hn, "vec", "vector"))) && (xa_list_len(t0) == 3)) {
        nth(2, t0)
    } else if (al_truthy(&(xa_str_in(hn, "f64-vec", "i64-vec", "f32-vec", "i32-vec", "u8-vec"))) &&
        (xa_list_len(t0) == 2)) {
        nth(1, t0)
    } else {
        None
    }
}

/// Explicit-stack walk rejecting any symbol inside a vector length expression that names a header parameter (message 17).
pub fn xa_nt_chk_len_expr(stk: Val, tps: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let e = head(stk);
        if (symbolp(e) && (!e.is_none()) && al_truthy(&(member(string_downcase(e.to_string()), tps)))) {
            xa_nt_err(concat("length parameter ", concat(format_sexp(e), " is not supported in a newtype header")))
        } else if pairp(e) {
            xa_nt_chk_len_expr(cons(head(e), cons(tail(e), tail(stk))), tps)
        } else {
            xa_nt_chk_len_expr(tail(stk), tps)
        }
    }
}

/// Explicit-stack walk rejecting a header parameter used as a vector length anywhere in the base (message 17).
pub fn xa_nt_chk_no_len_param(stk: Val, tps: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let t0 = head(stk);
        let ls = xa_nt_len_slot(t0);
        let _l = (if ls.is_none() { true } else { xa_nt_chk_len_expr(vec![ls], tps) });
        if (pairp(t0) && al_truthy(&(xa_asm_proper_list_p(t0)))) {
            xa_nt_chk_no_len_param(xa_rev_prepend(t0, tail(stk)), tps)
        } else {
            xa_nt_chk_no_len_param(tail(stk), tps)
        }
    }
}

/// Lowercased names of a header's plain type parameters.
pub fn xa_nt_hdr_tparams(hdr: Val, acc: Val) -> Val {
    if pairp(hdr).is_none() {
        reverse(acc)
    } else if (symbolp(head(hdr)) && xa_eff_token_name(head(hdr)).is_none()) {
        xa_nt_hdr_tparams(tail(hdr), cons(string_downcase(head(hdr).to_string()), acc))
    } else {
        xa_nt_hdr_tparams(tail(hdr), acc)
    }
}

/// Validates one declaration and returns its carrier `(struct Hdr (field (__xa_ntbase Base)))`.
pub fn xa_nt_desugar_form(f: Val) -> Val {
    if (if al_truthy(&(xa_asm_proper_list_p(f))) {
        (pairp(tail(f)) && pairp(tail(tail(f))))
    } else {
        None
    }).is_none() {
        xa_nt_err("expected (newtype Name BaseType [field-name])")
    } else {
        let hdr = nth(1, f);
        let base = nth(2, f);
        let _h = xa_nt_chk_hdr(hdr);
        let _b = xa_nt_chk_base(base);
        let field = xa_nt_chk_field(tail(tail(tail(f))));
        let _l = if pairp(hdr) {
            xa_nt_chk_no_len_param(vec![base], xa_nt_hdr_tparams(tail(hdr), None))
        } else {
            true
        };
        vec![sym("struct"), hdr, vec![field, vec![sym("__xa_ntbase"), base]]]
    }
}

/// Declaration arguments the internal-symbol checks read: a carrier's marker is removed, since a carrier is exactly
/// the desugared `newtype` it came from (writing it by hand declares the same newtype).
pub fn xa_nt_decl_args(hn: Val, args: Val) -> Val {
    if (al_truthy(&(xa_str_in(hn, "struct", "defstruct"))) &&
        al_truthy(&(xa_nt_carrier_p(cons(sym("struct"), args))))) {
        let sp = nth(1, args);
        vec![head(args), cons(head(sp), cons(nth(1, nth(1, sp)), tail(tail(sp))))]
    } else {
        args
    }
}

/// A unit's `(forms . privmap)` for the XAO compile paths (`.xme` privacy restored first), newtypes desugared.
pub fn xa_nt_unit(forms0: Val, xme_p: Val) -> Val {
    let u = (if al_truthy(&(xme_p)) { xa_mod_xao_privmeta(forms0) } else { cons(forms0, None) });
    cons(xa_nt_desugar_forms(head(u)), tail(u))
}

/// Raises message 9 for a newtype declaration reached in expression position.
pub fn xa_nt_nested_err() -> Val {
    xa_nt_err("a newtype declaration is only allowed at top level or directly inside a module")
}

/// True when a field type is the carrier marker `(__xa_ntbase Base)`.
pub fn xa_nt_marker_p(t0: Val) -> Val {
    (
        pairp(t0) &&
        (
            symbolp(head(t0)) &&
            ((head(t0).to_string() == "__xa_ntbase") && (pairp(tail(t0)) && tail(tail(t0)).is_none()))
        )
    )
}

/// A field type with the carrier marker removed (`(__xa_ntbase B)` -> `B`).
pub fn xa_nt_strip_marker(t0: Val) -> Val {
    if al_truthy(&(xa_nt_marker_p(t0))) {
        nth(1, t0)
    } else {
        t0
    }
}

/// The single field spec of a carrier struct form, or nil when the form is not a newtype carrier.
pub fn xa_nt_carrier_spec(f: Val) -> Val {
    if (pairp(f) &&
        symbolp(head(f)) &&
        al_truthy(&(xa_str_in(head(f).to_string(), "struct", "defstruct"))) &&
        pairp(tail(f)) &&
        pairp(tail(tail(f))) &&
        tail(tail(tail(f))).is_none()) {
        let sp = nth(2, f);
        if (pairp(sp) && symbolp(head(sp)) && pairp(tail(sp)) && al_truthy(&(xa_nt_marker_p(nth(1, sp))))) {
            sp
        } else {
            None
        }
    } else {
        None
    }
}

/// True when a top-level form is a newtype carrier struct.
pub fn xa_nt_carrier_p(f: Val) -> Val {
    (!xa_nt_carrier_spec(f).is_none())
}

/// Validates a carrier's base and field name like the declaration it stands for (its header may be
/// module-qualified by now); returns it.
pub fn xa_nt_chk_carrier(f: Val) -> Val {
    let sp = xa_nt_carrier_spec(f);
    let _b = xa_nt_chk_base(nth(1, nth(1, sp)));
    let _f = xa_nt_chk_field(vec![head(sp)]);
    f
}

/// The canonical seven-element record `(__xa_newtype_meta name ntparams tparams base field preds)` of a carrier.
pub fn xa_nt_meta(f: Val) -> Val {
    let hdr = nth(1, f);
    let sp = xa_nt_carrier_spec(f);
    let nstr = string_downcase((if pairp(hdr) { head(hdr) } else { hdr }).to_string());
    let tps = (if pairp(hdr) { xa_nt_meta_tparams(tail(hdr), None) } else { None });
    let pred = (if pairp(tail(tail(sp))) { vec![nth(2, sp)] } else { None });
    vec![
        sym("__xa_newtype_meta"),
        nstr,
        xa_list_len(tps),
        tps,
        nth(1, nth(1, sp)),
        string_downcase(head(sp).to_string()),
        pred
    ]
}

/// Lowercased parameter names of a header, effect parameters spelled with their `!`.
pub fn xa_nt_meta_tparams(ps: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        reverse(acc)
    } else {
        let en = xa_eff_token_name(head(ps));
        xa_nt_meta_tparams(tail(ps), cons((if stringp(en) { concat("!", en) } else { string_downcase(head(ps).to_string()) }), acc))
    }
}

/// True when a form is a well-shaped seven-element newtype record.
pub fn xa_nt_meta_form_p(f: Val) -> Val {
    (
        pairp(f) &&
        (
            symbolp(head(f)) &&
            (
                (head(f).to_string() == "__xa_newtype_meta") &&
                ((xa_list_len(f) == 7) && (stringp(nth(1, f)) && numberp(nth(2, f))))
            )
        )
    )
}

/// Records every carrier and imported newtype record of `forms` under ` ?ntmeta:<n>` (the record tail).
pub fn xa_nt_collect_metas(forms: Val, tbl: Val) -> Val {
    if pairp(forms).is_none() {
        tbl
    } else {
        let f = head(forms);
        let m = (if al_truthy(&(xa_nt_carrier_p(f))) { xa_nt_meta(xa_nt_chk_carrier(f)) } else { (if al_truthy(&(xa_nt_meta_form_p(f))) { f } else { None }) });
        xa_nt_collect_metas(tail(forms), (if m.is_none() { tbl } else { xa_sb_put(concat(" ?ntmeta:", nth(1, m)), tail(m), tbl) }))
    }
}

/// Newtype name an erased-base walk steps into from type `t0`, or nil when `t0` names no newtype.
pub fn xa_nt_step_name(t0: Val, tbl: Val) -> Val {
    let s = (if (symbolp(t0) && (!t0.is_none())) { string_downcase(t0.to_string()) } else { (if (pairp(t0) && symbolp(head(t0)) && (!head(t0).is_none())) { string_downcase(head(t0).to_string()) } else { None }) });
    if (stringp(s) && (!((xa_sb_get_val(concat(" ?ntmeta:", s), tbl)).is_none()))) {
        s
    } else {
        None
    }
}

/// True when raw type `t0` mentions one of the header parameter names `tps`.
pub fn xa_nt_mentions_p(stk: Val, tps: Val) -> Val {
    if stk.is_none() {
        None
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        al_truthy(&(member(string_downcase(head(stk).to_string()), tps)))) {
        true
    } else if (pairp(head(stk)) && al_truthy(&(xa_asm_proper_list_p(head(stk))))) {
        xa_nt_mentions_p(xa_rev_prepend(head(stk), tail(stk)), tps)
    } else {
        xa_nt_mentions_p(tail(stk), tps)
    }
}

/// Plain (non-effect) parameter names of a newtype record.
pub fn xa_nt_plain_tps(tps: Val, acc: Val) -> Val {
    if tps.is_none() {
        reverse(acc)
    } else if (stringp(head(tps)) && (head(tps).len() > 0) && (al_at(head(tps), 0) == 33)) {
        xa_nt_plain_tps(tail(tps), acc)
    } else {
        xa_nt_plain_tps(tail(tps), cons(head(tps), acc))
    }
}

/// Formats a cycle path `a -> b -> ... -> a` for message 16.
pub fn xa_nt_fmt_path(path: Val, acc: Val) -> Val {
    if path.is_none() {
        acc
    } else {
        xa_nt_fmt_path(tail(path), (if (acc == "") { head(path) } else { concat(head(path), concat(" -> ", acc)) }))
    }
}

/// Follows a newtype chain from `n` to its erased raw base, rejecting cycles; a base naming a parameter is `any`.
pub fn xa_nt_resolve_chain(n: Val, tbl: Val, seen: Val) -> Val {
    if al_truthy(&(member(n, seen))) {
        xa_nt_err(concat("cyclic newtype definition ", xa_nt_fmt_path(cons(n, seen), "")))
    } else {
        let m = xa_sb_get_val(concat(" ?ntmeta:", n), tbl);
        let tps = nth(2, m);
        let base = nth(3, m);
        let nx = xa_nt_step_name(base, tbl);
        if (!nx.is_none()) {
            xa_nt_resolve_chain_next(nx, base, tps, tbl, cons(n, seen))
        } else if al_truthy(&(xa_nt_affine_raw_p(base))) {
            base
        } else if ((!tps.is_none()) && al_truthy(&(xa_nt_mentions_p(vec![base], xa_nt_plain_tps(tps, None))))) {
            sym("any")
        } else {
            base
        }
    }
}

/// Chain step of `xa-nt-resolve-chain`: the next newtype's erased base (cycles detected first); a step through a
/// parameter-mentioning application of a non-affine newtype erases to `any`.
pub fn xa_nt_resolve_chain_next(nx: Val, base: Val, tps: Val, tbl: Val, seen: Val) -> Val {
    let r = xa_nt_resolve_chain(nx, tbl, seen);
    if (al_truthy(&(xa_nt_affine_raw_p(r))) ||
        tps.is_none() ||
        (xa_nt_mentions_p(vec![base], xa_nt_plain_tps(tps, None))).is_none()) {
        r
    } else {
        sym("any")
    }
}

/// Representation class of an erased raw base: `"f"` for `f64`, `"i"` for `i64`, else `"o"`.
pub fn xa_nt_code_rk(raw: Val) -> Val {
    let s = (if (symbolp(raw) && (!raw.is_none())) { string_downcase(raw.to_string()) } else { "" });
    if al_truthy(&(xa_str_in(s, "f64", "float"))) {
        "f"
    } else if al_truthy(&(xa_str_in(s, "i64", "fixnum"))) {
        "i"
    } else {
        "o"
    }
}

/// True when an erased raw base is an FBIP unique form (`!vec`, `(!vec i64)`), making the newtype affine.
pub fn xa_nt_affine_raw_p(raw: Val) -> Val {
    let h = (if symbolp(raw) { raw } else { (if pairp(raw) { head(raw) } else { None }) });
    (
        symbolp(h) &&
        ((!h.is_none()) && ((h.to_string().len() > 1) && (al_at(h.to_string(), 0) == 33)))
    )
}

/// Seeds ` ?ntrep:<n>` = `(raw rk affine-p)` for every newtype name in `names`.
pub fn xa_nt_seed_reps(names: Val, tbl: Val) -> Val {
    if names.is_none() {
        tbl
    } else {
        let raw = xa_nt_resolve_chain(head(names), tbl, None);
        xa_nt_seed_reps(tail(names), xa_sb_put(
            concat(" ?ntrep:", head(names)),
            vec![raw, xa_nt_code_rk(raw), xa_nt_affine_raw_p(raw)],
            tbl
        ))
    }
}

/// Newtype names declared or imported by `forms`.
pub fn xa_nt_names(forms: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        acc
    } else {
        let f = head(forms);
        xa_nt_names(tail(forms), (if al_truthy(&(xa_nt_carrier_p(f))) { cons(nth(1, xa_nt_meta(f)), acc) } else { (if al_truthy(&(xa_nt_meta_form_p(f))) { cons(nth(1, f), acc) } else { acc }) }))
    }
}

/// Collects every local carrier and imported record of `forms` into the newtype tables of `tbl` (fast no-op).
pub fn xa_nt_collect_bases(forms: Val, tbl: Val) -> Val {
    let names = xa_nt_names(forms, None);
    if names.is_none() {
        tbl
    } else {
        let t1 = xa_sb_put(" ?nt", true, xa_nt_collect_metas(forms, tbl));
        xa_nt_seed_reps(names, t1)
    }
}

/// Header, newtype and body collection in one call, the shared entry of the macro and interface front ends.
pub fn xa_nt_collect_all(forms: Val, stbl: Val, alltp: Val) -> Val {
    xa_nt_collect_bodies(forms, xa_nt_collect_bases(forms, xa_mac_collect_hdrs(forms, stbl, alltp)))
}

/// Struct and ADT body collection over forms whose `!N` / `&N` / affine field types are rewritten first, so a field
/// type naming an affine newtype normalizes like its wrapper (and `!UserId` raises message 14).
pub fn xa_nt_collect_bodies(forms: Val, tbl: Val) -> Val {
    xa_mac_collect_bodies(xa_nt_rw_forms(forms, tbl), tbl)
}

/// Unwraps a module-flattened `(__xa_mod_top owner form)` to its form.
pub fn xa_nt_unwrap_top(f: Val) -> Val {
    if (pairp(f) &&
        symbolp(head(f)) &&
        (head(f).to_string() == "__xa_mod_top") &&
        pairp(tail(f)) &&
        pairp(tail(tail(f)))) {
        nth(2, f)
    } else {
        f
    }
}

/// Newtype record forms of an expanded form list (module wrappers unwrapped).
pub fn xa_nt_meta_forms(forms: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        reverse(acc)
    } else {
        let f = xa_nt_unwrap_top(head(forms));
        xa_nt_meta_forms(tail(forms), (if al_truthy(&(xa_nt_meta_form_p(f))) { cons(f, acc) } else { acc }))
    }
}

/// Registers each record's one-field struct view under ` ?typmeta:<n>` (variance, kinds, effect parameters).
pub fn xa_nt_seed_typmeta(ms: Val, st: Val) -> Val {
    if ms.is_none() {
        st
    } else {
        let m = head(ms);
        let ntp = nth(2, m);
        let tps = nth(3, m);
        let st1 = xa_sb_put(concat(" ?typmeta:", nth(1, m)), vec![ntp, tps, vec![nth(4, m)], None], st);
        let st2 = if ((ntp > 0) || (!((nth(6, m)).is_none()))) {
            xa_sb_put(" ?has_gen", true, st1)
        } else {
            st1
        };
        let oldall = xa_sb_get_val(" ?all_tparams", st2);
        let st3 = if tps.is_none() {
            st2
        } else {
            xa_sb_put(" ?all_tparams", xa_str_list_to_avl(xa_nt_plain_tps(tps, None), oldall), st2)
        };
        xa_nt_seed_typmeta(tail(ms), st3)
    }
}

/// Scan pre-pass seeding of stypes from the expanded forms' newtype records (fast no-op without a record or an imported
/// newtype). A definition sharing its name with a generated helper of a local or imported newtype is rejected first,
/// and the imported names stay in ` ?nt_names`, so erasure rewrites their helper calls in a unit with local newtypes too.
pub fn xa_nt_scan_seed(forms: Val, mod_: Val) -> Val {
    let ms = xa_nt_meta_forms(forms, None);
    let tt = xa_cmod_typtbl(mod_);
    let st = (if tt.is_none() { None } else { head(tail(tt)) });
    let imp = xa_nt_imported_names(st, ms);
    if (ms.is_none() && imp.is_none()) {
        mod_
    } else if ms.is_none() {
        let _hr = xa_nt_chk_helper_redefs(forms, st, None, None, xa_nt_helper_seed(imp, st, None), None, None);
        mod_
    } else {
        let ft = (if tt.is_none() { None } else { head(tt) });
        let st1 = xa_nt_collect_bases(ms, st);
        let _hr = xa_nt_chk_helper_redefs(forms, st1, None, None, xa_nt_helper_seed(imp, st1, None), None, None);
        let st2 = xa_sb_put(" ?nt_names", xa_append_fast(xa_nt_names(ms, None), imp), xa_nt_seed_typmeta(ms, st1));
        xa_cmod_set_typtbl(mod_, vec![ft, st2])
    }
}

/// Newtype names stypes `st` already records (the sibling and imported newtypes the interface pass of a separately
/// compiled unit seeds) that no record of `ms` declares again, so a re-scan never reserves a local newtype's own helpers.
pub fn xa_nt_imported_names(st: Val, ms: Val) -> Val {
    let ns = (if st.is_none() { None } else { xa_sb_get_val(" ?nt_names", st) });
    if pairp(ns).is_none() {
        None
    } else {
        xa_nt_drop_names(ns, xa_nt_names(ms, None), None)
    }
}

/// Names of `ns` that are not members of `local`, in order.
pub fn xa_nt_drop_names(ns: Val, local: Val, acc: Val) -> Val {
    if pairp(ns).is_none() {
        reverse(acc)
    } else if al_truthy(&(member(head(ns), local))) {
        xa_nt_drop_names(tail(ns), local, acc)
    } else {
        xa_nt_drop_names(tail(ns), local, cons(head(ns), acc))
    }
}

/// Helper map `name -> newtype` of the imported newtypes `ns`: their helpers are as reserved in the unit as local ones.
pub fn xa_nt_helper_seed(ns: Val, st: Val, hm: Val) -> Val {
    if ns.is_none() {
        hm
    } else {
        xa_nt_helper_seed(tail(ns), st, xa_air_l_scc_store_eff(xa_nt_helper_names(head(ns), st), head(ns), hm))
    }
}

/// Generated helper names of newtype `n` in emission order: `make-<n>`, `<n>-p` (not for an affine newtype),
/// `<n>-<field>` and `<n>-with-<field>`, the names `xa-nt-expand-decl` defines and `xa-nte-add-helpers` erases.
pub fn xa_nt_helper_names(n: Val, st: Val) -> Val {
    let m = xa_sb_get_val(concat(" ?ntmeta:", n), st);
    let rep = xa_nt_rep(n, st);
    let fld = nth(4, m);
    let mp = xa_split_mod_prefix(n);
    let tl = vec![concat(n, concat("-", fld)), concat(n, concat("-with-", fld))];
    let mk = concat(head(mp), concat("make-", tail(mp)));
    if (pairp(rep) && al_truthy(&(nth(2, rep)))) {
        cons(mk, tl)
    } else {
        cons(mk, cons(concat(n, "-p"), tl))
    }
}

/// Lowercased name of an expanded top-level `defun` / `defun-local` (module wrapper removed), or nil.
pub fn xa_nt_defun_name(f: Val) -> Val {
    if (pairp(f) &&
        symbolp(head(f)) &&
        al_truthy(&(xa_str_in(head(f).to_string(), "defun", "defun-local"))) &&
        pairp(tail(f))) {
        let h = xa_def_hdr_name(nth(1, f));
        if (symbolp(h) && (!h.is_none())) {
            string_downcase(h.to_string())
        } else {
            None
        }
    } else {
        None
    }
}

/// Rejects a unit in which a generated newtype helper shares its name with any other definition (a user `def`, or a
/// struct, ADT or other newtype helper): the checkers would type its calls with that definition while erasure rewrites
/// them to the helper's guard identity. The helpers of a local record directly follow it (`pend`: the names still
/// expected, of newtype `own`); `hm` maps each generated name to its newtype (seeded with the imported newtypes') and
/// `defs` lists every other name, newest first, so the first clashing definition in source order is the one reported
/// (as `alien-eval` reports it). The embedded stdlib block (`instd`) is skipped: a helper may shadow a stdlib name.
pub fn xa_nt_chk_helper_redefs(forms: Val, st: Val, pend: Val, own: Val, hm: Val, defs: Val, instd: Val) -> Val {
    if pairp(forms).is_none() {
        if hm.is_none() {
            true
        } else {
            xa_nt_chk_helper_hits(reverse(defs), hm)
        }
    } else {
        let f = xa_nt_unwrap_top(head(forms));
        let dn = (if al_truthy(&(instd)) { None } else { xa_nt_defun_name(f) });
        if (pairp(f) && (head(f) == sym("__xa_std_begin"))) {
            xa_nt_chk_helper_redefs(tail(forms), st, None, None, hm, defs, true)
        } else if (pairp(f) && (head(f) == sym("__xa_std_end"))) {
            xa_nt_chk_helper_redefs(tail(forms), st, None, None, hm, defs, None)
        } else if al_truthy(&(instd)) {
            xa_nt_chk_helper_redefs(tail(forms), st, None, None, hm, defs, true)
        } else if al_truthy(&(xa_nt_meta_form_p(f))) {
            xa_nt_chk_helper_redefs(tail(forms), st, xa_nt_helper_names(nth(1, f), st), nth(1, f), hm, defs, None)
        } else if (stringp(dn) && pairp(pend) && (dn == head(pend))) {
            if al_truthy(&(xa_sb_has_p(dn, hm))) {
                xa_nt_helper_clash(dn, own)
            } else {
                xa_nt_chk_helper_redefs(tail(forms), st, tail(pend), own, xa_sb_put(dn, own, hm), defs, None)
            }
        } else if stringp(dn) {
            xa_nt_chk_helper_redefs(tail(forms), st, None, None, hm, cons(dn, defs), None)
        } else {
            xa_nt_chk_helper_redefs(tail(forms), st, None, None, hm, defs, None)
        }
    }
}

/// Final step of `xa-nt-chk-helper-redefs`: the first name of `ds` (source order) that is a generated helper raises.
pub fn xa_nt_chk_helper_hits(ds: Val, hm: Val) -> Val {
    if ds.is_none() {
        true
    } else if al_truthy(&(xa_sb_has_p(head(ds), hm))) {
        xa_nt_helper_clash(head(ds), xa_sb_get_val(head(ds), hm))
    } else {
        xa_nt_chk_helper_hits(tail(ds), hm)
    }
}

/// Raises the helper collision diagnostic for generated name `h` of newtype `n`.
pub fn xa_nt_helper_clash(h: Val, n: Val) -> Val {
    xa_nt_err(concat("helper ", concat(h, concat(" of newtype ", concat(n, concat(" collides with another definition of ", concat(h, " in this unit")))))))
}

/// Number of generated helper defuns following a newtype record (three for an affine newtype, which has no `-p`).
pub fn xa_nt_genfn_count(f: Val, mod_: Val) -> Val {
    let tt = xa_cmod_typtbl(mod_);
    let rep = xa_nt_rep(nth(1, f), (if tt.is_none() { None } else { head(tail(tt)) }));
    if (pairp(rep) && al_truthy(&(nth(2, rep)))) {
        3
    } else {
        4
    }
}

/// ` ?ntrep:<n>` record of a newtype name, or nil.
pub fn xa_nt_rep(n: Val, tbl: Val) -> Val {
    if (tbl.is_none() || stringp(n).is_none()) {
        None
    } else {
        xa_sb_get_val(concat(" ?ntrep:", n), tbl)
    }
}

/// Representation test of the erased base on variable `v`: the AIR entry guard for primitives, the declared
/// predicate for a struct or ADT base, `t` when the base erases to `any`.
pub fn xa_nt_rep_test(v: Val, raw: Val, tbl: Val) -> Val {
    let code = xa_norm_type_in(raw, None, None, None, None);
    let pg = (if ((code == 1) || (code == "i64")) { vec![sym("__xa_b_fixnump"), v] } else { (if stringp(code) { xa_air_l_cmod_prim_guard_expr(v, code) } else { None }) });
    if (!pg.is_none()) {
        pg
    } else if (stringp(code) && al_truthy(&(xa_typ_is_struct_p(code)))) {
        vec![
            string_to_symbol(concat((&code[7..code.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), "-p")),
            v
        ]
    } else {
        true
    }
}

/// Raw struct slot read `(refop __xa_sv idx)`, wrapped back into the nominal type when field spec `sp` of a raw
/// struct names a newtype, so accessors, updaters and `match` projections agree with the nominal field type.
pub fn xa_nt_raw_read(refop: Val, idx: Val, sp: Val, stbl: Val) -> Val {
    let rd = vec![refop, sym("__xa_sv"), idx];
    let ft = (if (pairp(sp) && pairp(tail(sp))) { nth(1, sp) } else { None });
    if (symbolp(refop) &&
        al_truthy(&(xa_str_in(refop.to_string(), "__xa_raw_f64_ref", "__xa_raw_i64_ref"))) &&
        (!ft.is_none()) &&
        (!((xa_nt_step_name(ft, stbl)).is_none()))) {
        vec![sym("__xa_ntwrap"), vec![sym("quote"), ft], rd]
    } else {
        rd
    }
}

/// Generic header parameters as `(Name a ...)` symbols for helper headers, or nil for a plain header.
pub fn xa_nt_tpsyms(hdr: Val) -> Val {
    if pairp(hdr) {
        tail(hdr)
    } else {
        None
    }
}

/// Constructor `make-<n>`: wraps its (possibly refined) parameter into the nominal type with a cast.
pub fn xa_nt_mk_fn(nstr: Val, hdr: Val, sp: Val) -> Val {
    let mp = xa_split_mod_prefix(nstr);
    let mksym = string_to_symbol(concat(head(mp), concat("make-", tail(mp))));
    let par = xa_ref_mk_param(vec![head(sp), nth(1, nth(1, sp)), xa_nth_safe(2, sp)]);
    xa_mac_gen_defun(
        mksym,
        xa_nt_tpsyms(hdr),
        vec![xa_nt_strip_nil(par)],
        hdr,
        vec![sym("__xa_ntwrap"), vec![sym("quote"), hdr], head(sp)]
    )
}

/// Drops a trailing nil predicate slot from a three-element parameter spec.
pub fn xa_nt_strip_nil(par: Val) -> Val {
    if (pairp(par) && (xa_list_len(par) == 3) && (nth(2, par)).is_none()) {
        vec![head(par), nth(1, par)]
    } else {
        par
    }
}

/// Accessor `<n>-<field>`: unwraps to the base, ensuring a refinement on `result`.
pub fn xa_nt_acc_fn(nstr: Val, hdr: Val, sp: Val) -> Val {
    let fstr = string_downcase(head(sp).to_string());
    let accsym = string_to_symbol(concat(nstr, concat("-", fstr)));
    let base = nth(1, nth(1, sp));
    let fsp = (if pairp(tail(tail(sp))) { vec![head(sp), base, nth(2, sp)] } else { vec![head(sp), base] });
    xa_mac_gen_defun_pure(
        accsym,
        xa_nt_tpsyms(hdr),
        vec![vec![sym("__xa_sv"), hdr]],
        xa_ref_acc_ret(fsp),
        vec![sym("__xa_ntunwrap"), vec![sym("quote"), base], sym("__xa_sv")]
    )
}

/// Updater `<n>-with-<field>`: rewraps the replacement value, checking its refinement like the constructor.
pub fn xa_nt_with_fn(nstr: Val, hdr: Val, sp: Val) -> Val {
    let fstr = string_downcase(head(sp).to_string());
    let updsym = string_to_symbol(concat(nstr, concat("-with-", fstr)));
    let base = nth(1, nth(1, sp));
    let fsp = (if pairp(tail(tail(sp))) { vec![head(sp), base, nth(2, sp)] } else { vec![head(sp), base] });
    xa_mac_gen_defun(
        updsym,
        xa_nt_tpsyms(hdr),
        vec![vec![sym("__xa_sv"), hdr], xa_ref_upd_param(fsp, sym("__xa_snv"))],
        hdr,
        vec![sym("__xa_ntwrap"), vec![sym("quote"), hdr], sym("__xa_snv")]
    )
}

/// Predicate `<n>-p`: the representation test of the erased base only, never the refinement.
pub fn xa_nt_pred_fn(nstr: Val, raw: Val, tbl: Val) -> Val {
    vec![
        sym("defun"),
        string_to_symbol(concat(nstr, "-p")),
        vec![sym("v")],
        sym("->"),
        sym("bool"),
        xa_nt_rep_test(sym("v"), raw, tbl)
    ]
}

/// Expands one carrier into its record and helpers, consed onto `acc` in expansion order (affine: no `-p`).
pub fn xa_nt_expand_decl(form: Val, stbl: Val, acc: Val) -> Val {
    let hdr = nth(1, form);
    let sp = xa_nt_carrier_spec(form);
    let meta = xa_nt_meta(form);
    let nstr = nth(1, meta);
    let rep = xa_nt_rep(nstr, stbl);
    let raw = (if rep.is_none() { sym("any") } else { head(rep) });
    let a1 = cons(xa_nt_rw_expr(xa_nt_mk_fn(nstr, hdr, sp), stbl), cons(meta, acc));
    let a2 = if (pairp(rep) && al_truthy(&(nth(2, rep)))) {
        a1
    } else {
        cons(xa_nt_pred_fn(nstr, raw, stbl), a1)
    };
    cons(
        xa_nt_rw_expr(xa_nt_with_fn(nstr, hdr, sp), stbl),
        cons(xa_nt_rw_expr(xa_nt_acc_fn(nstr, hdr, sp), stbl), a2)
    )
}

/// Nominal code `"nt:<n>:<rk>"` of a declared newtype name, or nil when `s` names none in `tbl`.
pub fn xa_nt_code(s: Val, tbl: Val) -> Val {
    let rep = xa_nt_rep(s, tbl);
    if rep.is_none() {
        None
    } else {
        concat("nt:", concat(s, concat(":", nth(1, rep))))
    }
}

/// Nominal code of a raw type head (symbol or application), or nil.
pub fn xa_nt_code_of_raw(typ: Val, tbl: Val) -> Val {
    if tbl.is_none() {
        None
    } else if (xa_sb_has_p(" ?nt", tbl)).is_none() {
        None
    } else if (symbolp(typ) && (!typ.is_none())) {
        xa_nt_code(string_downcase(typ.to_string()), tbl)
    } else if (pairp(typ) && symbolp(head(typ)) && (!head(typ).is_none())) {
        xa_nt_code(string_downcase(head(typ).to_string()), tbl)
    } else {
        None
    }
}

/// Code a newtype-headed raw type normalizes to: the nominal code, or the erased base once the module is erased.
pub fn xa_nt_norm_code(typ: Val, tbl: Val) -> Val {
    if al_truthy(&(xa_sb_has_p(" ?nt_erased", tbl))) {
        xa_nte_name_code(string_downcase((if pairp(typ) { head(typ) } else { typ }).to_string()), tbl)
    } else {
        xa_nt_code_of_raw(typ, tbl)
    }
}

/// True for a nominal newtype code string.
pub fn xa_nt_code_p(c: Val) -> Val {
    (if stringp(c) { (if (c.len() > 5) { string_eq_at(c, 0, "nt:") } else { None }) } else { None })
}

/// Newtype name inside a nominal code.
pub fn xa_nt_code_name(c: Val) -> Val {
    let e = (c.len() - 2);
    (&c[3..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// Representation class letter of a nominal code.
pub fn xa_nt_code_cls(c: Val) -> Val {
    (&c[(c.len() - 1)..c.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// True for the two internal casts.
pub fn xa_nt_cast_head_p(hn: Val) -> Val {
    ((hn == "__xa_ntwrap") || (hn == "__xa_ntunwrap"))
}

/// Raw type quoted in a cast's first argument.
pub fn xa_nt_cast_type(args: Val) -> Val {
    let a = head(args);
    if (pairp(a) && symbolp(head(a)) && (head(a).to_string() == "quote")) {
        nth(1, a)
    } else {
        a
    }
}

/// Nominal (or base) code a cast evaluates to, normalized through stypes `st` in the scope of the enclosing generated
/// helper `fn`: its own header parameters erase to `any` even where a declared nullary type shares one's name.
pub fn xa_nt_cast_code(args: Val, st: Val, fn_: Val) -> Val {
    let tps = xa_nt_fn_plain_tps(fn_, st);
    xa_norm_type_in(
        xa_nt_cast_type(args),
        st,
        true,
        (if tps.is_none() { None } else { xa_str_list_to_avl(tps, None) }),
        true
    )
}

/// Plain (non-effect) explicit header parameters of function `fn` (` ?gfntp:<fn>`), or nil.
pub fn xa_nt_fn_plain_tps(fn_: Val, st: Val) -> Val {
    if (st.is_none() || stringp(fn_).is_none()) {
        None
    } else {
        xa_nt_plain_tps(xa_sb_get_val(concat(" ?gfntp:", fn_), st), None)
    }
}

/// Canonical disjointness class of a mono code: `"*"` overlaps every class (a nullable `"opt:..."` code included, as it
/// holds `nil` and its base); the generic checker's `"tuple"` is a `vec`, and a singleton symbol keeps its own class,
/// which `sym` contains (`xa-nt-cls-overlap-p`).
pub fn xa_nt_code_cls_of(c: Val) -> Val {
    if (c == 1) {
        "i"
    } else if ((c == 0) || stringp(c).is_none()) {
        "*"
    } else if (c == "f64") {
        "f"
    } else if (al_truthy(&(xa_str_in(c, "int", "num", "number"))) || al_truthy(&(xa_typ_is_opt_p(c)))) {
        "*"
    } else if al_truthy(&(xa_str_in(c, "sym", "bool"))) {
        "sym"
    } else if al_truthy(&(xa_str_in(c, "list", "pair"))) {
        "pair"
    } else if (al_truthy(&(xa_str_in(c, "vec", "pvec", "tuple"))) ||
        al_truthy(&(xa_typ_is_struct_p(c))) ||
        al_truthy(&(string_eq_at(c, 0, "tup:"))) ||
        al_truthy(&(string_eq_at(c, 0, "vecn:")))) {
        "vec"
    } else if al_truthy(&(xa_typ_rec_code_p(c))) {
        "map"
    } else {
        c
    }
}

/// Disjointness class of one mono member, reading a nominal code through its erased base.
pub fn xa_nt_member_cls(c: Val, st: Val) -> Val {
    if al_truthy(&(xa_nt_code_p(c))) {
        let rep = xa_nt_rep(xa_nt_code_name(c), st);
        if rep.is_none() {
            "*"
        } else {
            xa_nt_code_cls_of(xa_norm_type_in(head(rep), None, None, None, None))
        }
    } else {
        xa_nt_code_cls_of(c)
    }
}

/// Members of a mono code (flattening `(or ...)` and `(opt ...)`, adding `"nil"` for nullable forms).
pub fn xa_nt_members(c: Val) -> Val {
    if (pairp(c) && (al_eq(head(c), sym("or")) || al_eq(head(c), sym("or-inf")))) {
        tail(c)
    } else if (pairp(c) && al_eq(head(c), sym("opt"))) {
        cons("nil", xa_nt_members_inner(tail(c)))
    } else if al_truthy(&(xa_typ_is_opt_p(c))) {
        vec!["nil", xa_typ_opt_inner(c)]
    } else {
        vec![c]
    }
}

/// Members of the inner code of a nullable descriptor.
pub fn xa_nt_members_inner(c: Val) -> Val {
    if (pairp(c) && (al_eq(head(c), sym("or")) || al_eq(head(c), sym("or-inf")))) {
        tail(c)
    } else {
        vec![c]
    }
}

/// First member of `ms` (other than nominal code `self`) whose class overlaps class `cls`, or nil.
pub fn xa_nt_overlap(ms: Val, self_: Val, cls: Val, st: Val) -> Val {
    if ms.is_none() {
        None
    } else if (head(ms) == self_) {
        xa_nt_overlap(tail(ms), self_, cls, st)
    } else if (head(ms) == "nil") {
        if al_truthy(&(xa_str_in(cls, "sym", "pair", "*"))) {
            "nil"
        } else {
            xa_nt_overlap(tail(ms), self_, cls, st)
        }
    } else {
        let mc = xa_nt_member_cls(head(ms), st);
        if al_truthy(&(xa_nt_cls_overlap_p(mc, cls))) {
            head(ms)
        } else {
            xa_nt_overlap(tail(ms), self_, cls, st)
        }
    }
}

/// True when disjointness classes `a` and `b` overlap: equal, either `"*"`, or `sym` beside a singleton symbol.
pub fn xa_nt_cls_overlap_p(a: Val, b: Val) -> Val {
    if (a == "*") {
        true
    } else {
        if (b == "*") {
            true
        } else {
            if (a == b) {
                true
            } else {
                al_or(
                    (if (a == "sym") { xa_sym_lit_p(b) } else { None }),
                    || (if (b == "sym") { xa_sym_lit_p(a) } else { None })
                )
            }
        }
    }
}

/// Message 11 check for `(<n>-p e)` given the argument's static code; returns t when admissible. A predicate that is
/// `t` (`xa-mty-nt-test-all-p`: a record, tuple, length-indexed vector, `bool`, nullable, union or parametric base)
/// tells nothing apart, so it overlaps every class and is admitted only against the newtype itself, like `(: x N)`.
pub fn xa_nt_chk_pred_call(n: Val, targ: Val, st: Val) -> Val {
    let self_ = xa_nt_code(n, st);
    let cls = if al_truthy(&(xa_mty_nt_test_all_p(xa_nte_name_code(n, st)))) {
        "*"
    } else {
        xa_nt_member_cls(self_, st)
    };
    let bad = (if (targ == 0) { 0 } else { xa_nt_overlap(xa_nt_members(targ), self_, cls, st) });
    if bad.is_none() {
        true
    } else {
        panic!("{}", concat("Type error: ", concat(n, concat("-p cannot distinguish ", concat(n, concat(" from ", concat(xa_typ_name(xa_nt_disp(bad)), "; newtypes are erased to their base representation, so test a tagged data type instead")))))));
    }
}

/// Displayable code: a nominal code prints as its newtype name.
pub fn xa_nt_disp(c: Val) -> Val {
    if al_truthy(&(xa_nt_code_p(c))) {
        xa_nt_code_name(c)
    } else {
        c
    }
}

/// Newtype name when `hn` is a `<n>-p` predicate of a non-affine newtype in `st`, else nil.
pub fn xa_nt_pred_name(hn: Val, st: Val) -> Val {
    if (stringp(hn) &&
        (hn.len() > 2) &&
        al_truthy(&(string_eq_at(hn, (hn.len() - 2), "-p"))) &&
        al_truthy(&(xa_sb_has_p(" ?nt", st)))) {
        let n = (&hn[0..(hn.len() - 2)] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let rep = xa_nt_rep(n, st);
        if (pairp(rep) && (nth(2, rep)).is_none()) {
            n
        } else {
            None
        }
    } else {
        None
    }
}

/// Message 12: a newtype predicate used as a first-class value.
pub fn xa_nt_chk_pred_value(hn: Val, st: Val) -> Val {
    let n = xa_nt_pred_name(hn, st);
    if n.is_none() {
        true
    } else {
        panic!("{}", concat("Type error: newtype predicate ", concat(hn, " cannot be used as a value; its answer depends on the static type of its argument")));
    }
}

/// True when a mono code mentions a nominal newtype code anywhere.
pub fn xa_nt_code_has_nt_p(c: Val) -> Val {
    if al_truthy(&(xa_nt_code_p(c))) {
        true
    } else if al_truthy(&(xa_typ_is_opt_p(c))) {
        xa_nt_code_has_nt_p(xa_typ_opt_inner(c))
    } else if pairp(c) {
        xa_nt_list_has_nt_p(tail(c))
    } else {
        None
    }
}

/// List form of `xa-nt-code-has-nt-p`.
pub fn xa_nt_list_has_nt_p(xs: Val) -> Val {
    if pairp(xs).is_none() {
        xa_nt_code_has_nt_p(xs)
    } else if al_truthy(&(xa_nt_code_has_nt_p(head(xs)))) {
        true
    } else {
        xa_nt_list_has_nt_p(tail(xs))
    }
}

/// True when every member code is a known identity (no `any`, unknown or error member).
pub fn xa_nt_all_known_p(ms: Val) -> Val {
    if ms.is_none() {
        true
    } else if ((head(ms) == "nil") || al_truthy(&(xa_nt_known_p(head(ms))))) {
        xa_nt_all_known_p(tail(ms))
    } else {
        None
    }
}

/// True when member code `a` matches any code in `m2` (treating `sym` and singleton `"sym:<name>"` as overlapping).
pub fn xa_nt_member_in_p(a: Val, m2: Val) -> Val {
    if m2.is_none() {
        None
    } else if ((a == head(m2)) || al_truthy(&(xa_sym_mono_compat_p(a, head(m2))))) {
        true
    } else {
        xa_nt_member_in_p(a, tail(m2))
    }
}

/// True when the member lists share a member.
pub fn xa_nt_common_p(m1: Val, m2: Val) -> Val {
    if m1.is_none() {
        None
    } else if al_truthy(&(xa_nt_member_in_p(head(m1), m2))) {
        true
    } else {
        xa_nt_common_p(tail(m1), m2)
    }
}

/// Display name of a mono code for messages 13 and 19: nominal codes print as their newtype name.
pub fn xa_nt_code_disp(c: Val) -> Val {
    let n = xa_nt_ident(c);
    if ((!n.is_none()) && (n == c)) {
        xa_nt_code_name(n)
    } else if (pairp(c) && (al_eq(head(c), sym("or")) || al_eq(head(c), sym("or-inf")))) {
        concat("(or", concat(xa_nt_disp_list(tail(c), ""), ")"))
    } else {
        xa_typ_name(xa_nt_disp(c))
    }
}

/// Space-prefixed display names of member codes.
pub fn xa_nt_disp_list(ms: Val, acc: Val) -> Val {
    if ms.is_none() {
        acc
    } else {
        xa_nt_disp_list(tail(ms), concat(acc, concat(" ", xa_nt_code_disp(head(ms)))))
    }
}

/// The one nominal identity of a mono code (a bare `nt:` code or its nullable form), else nil.
pub fn xa_nt_ident(c: Val) -> Val {
    if al_truthy(&(xa_nt_code_p(c))) {
        c
    } else if (al_truthy(&(xa_typ_is_opt_p(c))) && al_truthy(&(xa_nt_code_p(xa_typ_opt_inner(c))))) {
        xa_typ_opt_inner(c)
    } else if (pairp(c) && al_eq(head(c), sym("opt"))) {
        xa_nt_ident(tail(c))
    } else {
        None
    }
}

/// True when `c` is a known nominal identity (a newtype, struct, ADT or concrete base) other than `any`.
pub fn xa_nt_known_p(c: Val) -> Val {
    ((!(c == 0)) && ((stringp(c) || (c == 1)) && (!(al_truthy(&(xa_str_in(c, "nil", "__err__")))))))
}

/// Message 13 for an equality builtin between two fully known static types with a newtype among them and no
/// member in common (two different identities, `(or UserId str)` against `OrderId`, a newtype against its base).
pub fn xa_nt_chk_eq_call(op: Val, t1: Val, t2: Val) -> Val {
    let m1 = xa_nt_members(t1);
    let m2 = xa_nt_members(t2);
    if ((al_truthy(&(xa_nt_list_has_nt_p(m1))) || al_truthy(&(xa_nt_list_has_nt_p(m2)))) &&
        al_truthy(&(xa_nt_all_known_p(m1))) &&
        al_truthy(&(xa_nt_all_known_p(m2))) &&
        (xa_nt_common_p(m1, m2)).is_none()) {
        xa_nt_eq_err(op, xa_nt_code_disp(t1), xa_nt_code_disp(t2))
    } else {
        true
    }
}

/// Raises message 13 with display names `d1` and `d2`.
pub fn xa_nt_eq_err(op: Val, d1: Val, d2: Val) -> Val {
    panic!("{}", concat("Type error: ", concat(op, concat(" compares ", concat(d1, concat(" with ", concat(d2, "; newtypes are erased to their base representation, so unwrap both sides or compare values of one type")))))));
}

/// Message 13 for `case` literal keys compared against a newtype scrutinee; returns `v` (the exhaustiveness result
/// the caller threads through) when admissible. A nullable `(? N)` scrutinee may still match `nil`.
pub fn xa_nt_chk_case_mono(scrut: Val, cls: Val, env: Val, state: Val, v: Val) -> Val {
    let st = nth(2, state);
    if (st.is_none() || (xa_sb_has_p(" ?nt", st)).is_none()) {
        v
    } else {
        let ts = xa_typ_infer_val(scrut, env, state);
        let n = xa_nt_ident(ts);
        let opt_p = ((!n.is_none()) && (!(n == ts)));
        let lit = (if n.is_none() { None } else { xa_nt_case_lit(cls, opt_p) });
        if lit.is_none() {
            v
        } else {
            xa_nt_eq_err("case", xa_nt_code_name(n), lit)
        }
    }
}

/// Type name of the first disallowed literal key among `case` clauses, else nil.
pub fn xa_nt_case_lit(cls: Val, opt_p: Val) -> Val {
    if pairp(cls).is_none() {
        None
    } else if pairp(head(cls)).is_none() {
        xa_nt_case_lit(tail(cls), opt_p)
    } else {
        let k = xa_nt_lit_kind(head(head(cls)), opt_p);
        if k.is_none() {
            xa_nt_case_lit(tail(cls), opt_p)
        } else {
            k
        }
    }
}

/// Type name of one key inside a `case` key list `(k1 k2 ...)`: `t` is the literal boolean `t`, not a catch-all.
pub fn xa_nt_lit_kind_elem(k: Val, opt_p: Val) -> Val {
    if k.is_none() {
        if al_truthy(&(opt_p)) {
            None
        } else {
            "nil"
        }
    } else if al_eq(k, true) {
        "bool"
    } else if stringp(k) {
        "str"
    } else if (numberp(k) && f64p(k)) {
        "f64"
    } else if numberp(k) {
        "i64"
    } else if symbolp(k) {
        concat("'", string_downcase(k.to_string()))
    } else {
        None
    }
}

/// Type name of a literal `case` key (or the first disallowed literal of a key list): `i64`, `f64`, `str`, `nil`, `bool`, or `'sym`.
pub fn xa_nt_lit_kind(k: Val, opt_p: Val) -> Val {
    if k.is_none() {
        if al_truthy(&(opt_p)) {
            None
        } else {
            "nil"
        }
    } else if al_eq(k, true) {
        None
    } else if stringp(k) {
        "str"
    } else if (numberp(k) && f64p(k)) {
        "f64"
    } else if numberp(k) {
        "i64"
    } else if symbolp(k) {
        let low = string_downcase(k.to_string());
        if al_truthy(&(xa_str_in(low, "else", "otherwise", "default", "t"))) {
            None
        } else {
            concat("'", low)
        }
    } else if (pairp(k) && (xa_nt_head_name(k) == "quote") && pairp(tail(k))) {
        xa_nt_lit_kind_elem(nth(1, k), opt_p)
    } else if pairp(k) {
        xa_nt_lit_kind_list(k, opt_p)
    } else {
        None
    }
}

/// List form of `xa-nt-lit-kind-elem`.
pub fn xa_nt_lit_kind_list(ks: Val, opt_p: Val) -> Val {
    if pairp(ks).is_none() {
        None
    } else {
        let d = xa_nt_lit_kind_elem(head(ks), opt_p);
        if d.is_none() {
            xa_nt_lit_kind_list(tail(ks), opt_p)
        } else {
            d
        }
    }
}

/// Collection builtins that never apply to a newtype implicitly (message 19).
pub fn xa_nt_coll_op_p(hn: Val) -> Val {
    xa_str_in(
        hn,
        "at",
        "len",
        "put",
        "get",
        "has",
        "del",
        "vec-set",
        "vec-ref",
        "vec-len",
        "sub",
        "slice",
        "map-get",
        "map-put",
        "map-has",
        "map-del",
        "string-length",
        "length",
        "first",
        "rest",
        "car",
        "cdr",
        "nth",
        "vec-push",
        "push"
    )
}

/// Message 19: a collection builtin applied to a value of static newtype type.
pub fn xa_nt_chk_coll_call(op: Val, targ: Val, st: Val) -> Val {
    let n = xa_nt_ident(targ);
    if ((!n.is_none()) && (n == targ)) {
        let nm = xa_nt_code_name(n);
        let m = xa_sb_get_val(concat(" ?ntmeta:", nm), st);
        panic!("{}", concat("Type error: ", concat(op, concat(" cannot take newtype ", concat(nm, concat("; unwrap it with ", concat(nm, concat("-", concat((if pairp(m) { nth(4, m) } else { "val" }), " first")))))))));
    } else {
        true
    }
}

/// True for the equality builtins message 13 covers.
pub fn xa_nt_eq_op_p(hn: Val) -> Val {
    xa_str_in(hn, "equal", "eq", "=", "/=", "__xa_b_equal", "__xa_b_eq", "__xa_b_num_eq")
}

/// True when newtype `n` is refined in `st`: its own record or a newtype it is declared over carries a predicate.
pub fn xa_nt_refined_name_p(n: Val, st: Val, seen: Val) -> Val {
    let m = xa_sb_get_val(concat(" ?ntmeta:", n), st);
    if (pairp(m).is_none() || al_truthy(&(member(n, seen)))) {
        None
    } else if (!((nth(5, m)).is_none())) {
        true
    } else {
        let nx = xa_nt_step_name(nth(3, m), st);
        if nx.is_none() {
            None
        } else {
            xa_nt_refined_name_p(nx, st, cons(n, seen))
        }
    }
}

/// Positive effect-claim table seed (`name -> t`, or `acc` when none) of the refined newtypes among the
/// `" ?ntmeta:<n>"` records of `keys` in `st0` whose own record carries a predicate (`xa-gtyp-claim-noms`); a newtype
/// declared over a refined one claims through its base in that table's fixpoint.
pub fn xa_nt_refined_claims(keys: Val, st0: Val, acc: Val) -> Val {
    if keys.is_none() {
        acc
    } else {
        let k = head(keys);
        let m = if (stringp(k) && (k.len() > 9) && al_truthy(&(string_eq_at(k, 0, " ?ntmeta:")))) {
            st0.get(k)
        } else {
            None
        };
        xa_nt_refined_claims(tail(keys), st0, if (pairp(m) && (!((nth(5, m)).is_none()))) {
            xa_avl_put(
                (&k[9..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                true,
                acc
            )
        } else {
            acc
        })
    }
}

/// Variance of argument `idx` of a `("g"/"m" name args)` term for the refined-flow walks: the immutable builtin
/// containers and records are covariant (`'cov`), a `pid` protocol is invariant (`'inv`), and a user generic (struct,
/// ADT or newtype) reads its field-use variance from `" ?tvar"` (`'cov`, `'contra`, `'inv`, or `'none` for a phantom
/// parameter); a position the table does not cover is invariant.
pub fn xa_nt_gref_var(name: Val, idx: Val, st: Val) -> Val {
    if (al_truthy(&(xa_gtrec_name_p(name))) ||
        al_truthy(&(xa_str_in(name, "list", "vec", "pvec", "pair", "tuple", "map", "future")))) {
        sym("cov")
    } else if (name == "pid") {
        sym("inv")
    } else {
        let tv = xa_sb_get_val(" ?tvar", st);
        let vs = (if tv.is_none() { None } else { xa_sb_get_val(name, tv) });
        let v = xa_nth_safe(idx, vs);
        if al_eq(v, sym("cov")) {
            sym("cov")
        } else if al_eq(v, sym("contra")) {
            sym("contra")
        } else if al_eq(v, sym("none")) {
            sym("none")
        } else {
            sym("inv")
        }
    }
}

/// Pushes the arguments `args` of a `("g"/"m" name args)` term onto a polarity worklist of `(term . positive-p)` items
/// read in polarity `pos`, by each position's variance: an invariant one both ways, a contravariant one flipped, a
/// phantom one not at all.
pub fn xa_nt_gref_push_g(name: Val, args: Val, idx: Val, pos: Val, st: Val, rem: Val) -> Val {
    if pairp(args).is_none() {
        rem
    } else {
        let v = xa_nt_gref_var(name, idx, st);
        let a = head(args);
        xa_nt_gref_push_g(name, tail(args), (idx + 1), pos, st, (if al_eq(v, sym("cov")) { cons(cons(a, pos), rem) } else { (if al_eq(v, sym("contra")) { cons(cons(a, (!al_truthy(&(pos)))), rem) } else { (if al_eq(v, sym("none")) { rem } else { cons(cons(a, true), cons(cons(a, None), rem)) }) }) }))
    }
}

/// Pushes every term of the list `xs` onto a polarity worklist as an item of polarity `pos`.
pub fn xa_nt_gref_push_pol(xs: Val, pos: Val, rem: Val) -> Val {
    if pairp(xs).is_none() {
        rem
    } else {
        xa_nt_gref_push_pol(tail(xs), pos, cons(cons(head(xs), pos), rem))
    }
}

/// Refined newtype met at a positive item of the worklist `stk` of `(term . positive-p)` items, or nil. A positive
/// position is one its holder reads a value from (the term itself, `(? T)`, union and `values` members, container
/// elements and record fields, a function result); a function parameter flips the polarity, since the holder supplies
/// that value, and a generic argument follows its variance (`xa-nt-gref-push-g`). Seeded positive, the walk finds where
/// an unknown value would be read as a refined one; seeded negative, where a function inside the term expects one.
pub fn xa_nt_gref_pol(stk: Val, subst: Val, st: Val, n: Val) -> Val {
    if (stk.is_none() || (n > xa_gtyp_size_lim())) {
        None
    } else {
        let d = xa_gtyp_deref(head(head(stk)), subst);
        let pos = tail(head(stk));
        let rem = tail(stk);
        if (al_truthy(&(pos)) &&
            al_truthy(&(xa_nt_code_p(d))) &&
            al_truthy(&(xa_nt_refined_name_p(xa_nt_code_name(d), st, None)))) {
            xa_nt_code_name(d)
        } else if pairp(d).is_none() {
            xa_nt_gref_pol(rem, subst, st, (n + 1))
        } else if (al_truthy(&(pos)) &&
            al_truthy(&(xa_str_in(head(d), "g", "m"))) &&
            stringp(nth(1, d)) &&
            al_truthy(&(xa_nt_refined_name_p(nth(1, d), st, None)))) {
            nth(1, d)
        } else if al_truthy(&(xa_str_in(head(d), "g", "m"))) {
            xa_nt_gref_pol(xa_nt_gref_push_g(nth(1, d), xa_nth_safe(2, d), 0, pos, st, rem), subst, st, (n + 1))
        } else if (head(d) == "fn") {
            xa_nt_gref_pol(cons(
                cons(xa_nth_safe(2, d), pos),
                xa_nt_gref_push_pol(xa_nth_safe(1, d), (!al_truthy(&(pos))), rem)
            ), subst, st, (n + 1))
        } else if al_truthy(&(xa_str_in(head(d), "or", "values"))) {
            xa_nt_gref_pol(xa_nt_gref_push_pol(xa_nth_safe(1, d), pos, rem), subst, st, (n + 1))
        } else if (head(d) == "h") {
            xa_nt_gref_pol(xa_nt_gref_push_pol(xa_nth_safe(2, d), pos, rem), subst, st, (n + 1))
        } else if al_truthy(&(xa_str_in(head(d), "?", "u"))) {
            xa_nt_gref_pol(xa_nt_gref_push_pol(tail(d), pos, rem), subst, st, (n + 1))
        } else if (head(d) == "vn") {
            xa_nt_gref_pol(cons(cons(xa_nth_safe(2, d), pos), rem), subst, st, (n + 1))
        } else {
            xa_nt_gref_pol(rem, subst, st, (n + 1))
        }
    }
}

/// Refined newtype read at a positive position of term `t0` (an unknown value flowing into `t0` would be read there as a
/// refined one), or nil.
pub fn xa_nt_gref_pos(t0: Val, subst: Val, st: Val) -> Val {
    xa_nt_gref_pol(vec![cons(t0, true)], subst, st, 0)
}

/// Refined newtype a function held inside term `t0` expects as an argument (once `t0` is widened to `any`, a bare
/// container or a bare `fn`, any value could be passed there), or nil.
pub fn xa_nt_gref_neg(t0: Val, subst: Val, st: Val) -> Val {
    xa_nt_gref_pol(vec![cons(t0, None)], subst, st, 0)
}

/// True for a bare container or `fn` name, a type that stands for every instance of its shape (its positions unknown).
pub fn xa_nt_gref_bare_name_p(d: Val) -> Val {
    if stringp(d) {
        xa_str_in(d, "vec", "list", "pvec", "pair", "tuple", "map", "fn", "future")
    } else {
        None
    }
}

/// True when bare container or `fn` name `da` (an actual standing for every instance, its positions unknown) meets an
/// expected instance `dk` of a shape it may hold: `vec` or `tuple` against `(vec T)`, `(tuple ...)`, `(vec T N)` or a
/// vector literal, a bare `pair` or `list` against `(list T)` or `(pair A B)`, `map` against `(map K V)` or a record,
/// `fn` against a function type.
pub fn xa_nt_gref_bare_p(da: Val, dk: Val) -> Val {
    if (al_truthy(&(xa_str_in(head(dk), "g", "m"))) && al_truthy(&(xa_str_in(da, "pair", "list")))) {
        xa_str_in(nth(1, dk), "pair", "list")
    } else if (al_truthy(&(xa_str_in(head(dk), "g", "m"))) && al_truthy(&(xa_str_in(da, "vec", "tuple")))) {
        xa_str_in(nth(1, dk), "vec", "tuple")
    } else if (al_truthy(&(xa_str_in(head(dk), "g", "m"))) && (da == "map")) {
        (if (nth(1, dk) == "map") { true } else { xa_gtrec_name_p(nth(1, dk)) })
    } else if al_truthy(&(xa_str_in(head(dk), "g", "m"))) {
        (da == nth(1, dk))
    } else if (head(dk) == "fn") {
        (da == "fn")
    } else if (head(dk) == "vn") {
        xa_str_in(da, "vec", "tuple")
    } else if (head(dk) == "h") {
        (da == nth(1, dk))
    } else {
        None
    }
}

/// Refined newtype the flow of actual `da` into expected `dk` exposes at their top, or nil: an unknown actual (`any`,
/// or a bare name standing for every instance of `dk`'s shape) where `dk` reads a refined value, or a known actual
/// widened to `any` or a bare name while a function it holds expects a refined argument.
pub fn xa_nt_gref_leaf(da: Val, dk: Val, subst: Val, st: Val) -> Val {
    if da.is_none() {
        if dk.is_none() {
            None
        } else {
            xa_nt_gref_pos(dk, subst, st)
        }
    } else if dk.is_none() {
        if pairp(da) {
            xa_nt_gref_neg(da, subst, st)
        } else {
            None
        }
    } else if (pairp(da) && al_truthy(&(xa_nt_gref_bare_name_p(dk)))) {
        xa_nt_gref_neg(da, subst, st)
    } else if (stringp(da) && pairp(dk) && al_truthy(&(xa_nt_gref_bare_p(da, dk)))) {
        xa_nt_gref_pos(dk, subst, st)
    } else {
        None
    }
}

/// Refined newtype the flow of actual term `ta` into expected term `tk` lets an unknown value reach, or nil, checked at
/// the top and at every position the two terms share (`xa-nt-gref-step`), so no unknown value reaches a refined newtype
/// through a container element, record field, union member, option or function result, nor through the parameter of a
/// function once the function is widened. Worklist of `(actual . expected)` pairs.
pub fn xa_nt_gref_hole(stk: Val, subst: Val, st: Val, n: Val) -> Val {
    if (stk.is_none() || (n > xa_gtyp_size_lim())) {
        None
    } else {
        let da = xa_gtyp_deref(head(head(stk)), subst);
        let dk = xa_gtyp_deref(tail(head(stk)), subst);
        let hit = xa_nt_gref_leaf(da, dk, subst, st);
        if hit.is_none() {
            xa_nt_gref_hole(xa_nt_gref_step(da, dk, subst, st, tail(stk)), subst, st, (n + 1))
        } else {
            hit
        }
    }
}

/// Worklist step of `xa-nt-gref-hole` for known terms `da` (actual) and `dk` (expected): pushes the `(actual . expected)`
/// pairs of the positions they share in the direction values flow. A function parameter and a contravariant generic
/// argument flow from the expected side into the actual one, so their pairs are swapped; an actual union meets the
/// expected type with every member, and an expected union every member with the actual (the value may be read as any).
pub fn xa_nt_gref_step(da: Val, dk: Val, subst: Val, st: Val, rem: Val) -> Val {
    if pairp(dk).is_none() {
        rem
    } else if (head(dk) == "?") {
        cons(cons((if (pairp(da) && (head(da) == "?")) { nth(1, da) } else { da }), nth(1, dk)), rem)
    } else if (pairp(da) && (head(da) == "or")) {
        xa_nt_gref_push_pol(nth(1, da), dk, rem)
    } else if (head(dk) == "or") {
        xa_nt_gref_to_each(da, nth(1, dk), rem)
    } else if pairp(da).is_none() {
        rem
    } else if (head(da) == "?") {
        cons(cons(nth(1, da), dk), rem)
    } else if (al_truthy(&(xa_gtrec_term_p(da))) && al_truthy(&(xa_gtrec_term_p(dk)))) {
        xa_nt_gref_rec_pairs(da, dk, subst, rem)
    } else if (al_truthy(&(xa_str_in(head(da), "g", "m"))) &&
        al_truthy(&(xa_str_in(head(dk), "g", "m"))) &&
        (nth(1, da) == nth(1, dk))) {
        xa_nt_gref_zip_g(nth(1, dk), xa_nth_safe(2, da), xa_nth_safe(2, dk), 0, st, rem)
    } else if ((head(da) == "fn") && (head(dk) == "fn")) {
        cons(
            cons(xa_nth_safe(2, da), xa_nth_safe(2, dk)),
            xa_nt_gref_zip(xa_nth_safe(1, dk), xa_nth_safe(1, da), rem)
        )
    } else if ((head(da) == "values") && (head(dk) == "values")) {
        xa_nt_gref_zip(nth(1, da), nth(1, dk), rem)
    } else {
        xa_nt_gref_elems(da, dk, subst, rem)
    }
}

/// Pushes the argument pairs of two applications of one generic `name` in their flow direction: a covariant argument
/// `(a . k)`, a contravariant one `(k . a)`, an invariant one both ways, a phantom one neither.
pub fn xa_nt_gref_zip_g(name: Val, as_: Val, ks: Val, idx: Val, st: Val, rem: Val) -> Val {
    if (pairp(as_).is_none() || pairp(ks).is_none()) {
        rem
    } else {
        let v = xa_nt_gref_var(name, idx, st);
        xa_nt_gref_zip_g(name, tail(as_), tail(ks), (idx + 1), st, (if al_eq(v, sym("cov")) { cons(cons(head(as_), head(ks)), rem) } else { (if al_eq(v, sym("contra")) { cons(cons(head(ks), head(as_)), rem) } else { (if al_eq(v, sym("none")) { rem } else { cons(cons(head(as_), head(ks)), cons(cons(head(ks), head(as_)), rem)) }) }) }))
    }
}

/// Field pairs of two record terms by key, over their flattened views: a shared key pairs its two field types, and a
/// key only the expected record has meets `any` when the actual record is open (its other fields are unknown).
pub fn xa_nt_gref_rec_pairs(da: Val, dk: Val, subst: Val, rem: Val) -> Val {
    let fa = xa_gtrec_flat(da, subst);
    let fk = xa_gtrec_flat(dk, subst);
    let c = xa_gtrec_cmp(xa_gtrec_f_fields(fa), xa_gtrec_f_fields(fk), true, None, None, None);
    xa_obj_wasm_bs(
        nth(1, c),
        if (al_truthy(&(nth(1, fa))) && (nth(2, fa)).is_none()) {
            xa_nt_gref_unknown_fields(nth(3, c), rem)
        } else {
            rem
        }
    )
}

/// Pushes `(any . T)` for the type `T` of every record field of `fs`.
pub fn xa_nt_gref_unknown_fields(fs: Val, rem: Val) -> Val {
    if fs.is_none() {
        rem
    } else {
        xa_nt_gref_unknown_fields(tail(fs), cons(cons(None, nth(2, head(fs))), rem))
    }
}

/// Element view of a sequence term: `("hom" T)` for one element type (`(vec T)`, `(list T)`, `(pvec T)`, a
/// length-indexed `("vn" kind T n)`), `("pos" T1 ...)` per position (a tuple, a literal `("h" ctor (T1 ...))`), else nil.
pub fn xa_nt_gref_seq(d: Val) -> Val {
    if (head(d) == "vn") {
        vec!["hom", xa_nth_safe(2, d)]
    } else if ((head(d) == "h") && pairp(xa_nth_safe(2, d))) {
        cons("pos", nth(2, d))
    } else if (al_truthy(&(xa_str_in(head(d), "g", "m"))) &&
        al_truthy(&(xa_str_in(nth(1, d), "vec", "list", "pvec"))) &&
        pairp(xa_nth_safe(2, d))) {
        vec!["hom", head(nth(2, d))]
    } else if (al_truthy(&(xa_str_in(head(d), "g", "m"))) &&
        (nth(1, d) == "tuple") &&
        pairp(xa_nth_safe(2, d))) {
        cons("pos", nth(2, d))
    } else {
        None
    }
}

/// Element pairs of two known terms of different shapes the checker lets meet: a pair's head and tail against a list,
/// a list against a pair, sequence elements against sequence elements (`xa-nt-gref-seq`: one element type feeds every
/// slot, slots of equal count pair by position, any other slot meets the one element type), and record fields against
/// the value type of a map, either way round.
pub fn xa_nt_gref_elems(da: Val, dk: Val, subst: Val, rem: Val) -> Val {
    if (al_truthy(&(xa_nt_gref_app_p(da, "pair"))) && al_truthy(&(xa_nt_gref_app_p(dk, "list")))) {
        cons(cons(head(nth(2, da)), head(nth(2, dk))), cons(cons(xa_nth_safe(1, nth(2, da)), dk), rem))
    } else if (al_truthy(&(xa_nt_gref_app_p(da, "list"))) && al_truthy(&(xa_nt_gref_app_p(dk, "pair")))) {
        cons(cons(head(nth(2, da)), head(nth(2, dk))), cons(cons(da, xa_nth_safe(1, nth(2, dk))), rem))
    } else if (al_truthy(&(xa_gtrec_term_p(da))) && al_truthy(&(xa_nt_gref_app_p(dk, "map")))) {
        xa_nt_gref_push_pol(xa_gtrec_field_types(xa_gtrec_f_fields(xa_gtrec_flat(da, subst)), None), xa_nth_safe(1, nth(2, dk)), rem)
    } else if (al_truthy(&(xa_nt_gref_app_p(da, "map"))) && al_truthy(&(xa_gtrec_term_p(dk)))) {
        xa_nt_gref_to_each(xa_nth_safe(1, nth(2, da)), xa_gtrec_field_types(xa_gtrec_f_fields(xa_gtrec_flat(dk, subst)), None), rem)
    } else {
        xa_nt_gref_seq_pairs(xa_nt_gref_seq(da), xa_nt_gref_seq(dk), rem)
    }
}

/// True for a `("g"/"m" name (args ...))` application of builtin container `name` with at least one argument.
pub fn xa_nt_gref_app_p(d: Val, name: Val) -> Val {
    if al_truthy(&(xa_str_in(head(d), "g", "m"))) {
        ((nth(1, d) == name) && pairp(xa_nth_safe(2, d)))
    } else {
        None
    }
}

/// Pairs the element views `sa` (actual) and `sk` (expected) of `xa-nt-gref-elems`.
pub fn xa_nt_gref_seq_pairs(sa: Val, sk: Val, rem: Val) -> Val {
    if (sa.is_none() || sk.is_none()) {
        rem
    } else if (head(sk) == "hom") {
        xa_nt_gref_push_pol(tail(sa), nth(1, sk), rem)
    } else if (head(sa) == "hom") {
        xa_nt_gref_to_each(nth(1, sa), tail(sk), rem)
    } else if (xa_list_len(tail(sa)) == xa_list_len(tail(sk))) {
        xa_nt_gref_zip(tail(sa), tail(sk), rem)
    } else {
        rem
    }
}

/// Pushes `(a . k)` for actual term `a` against every expected term `k` of `ks` onto `rem`.
pub fn xa_nt_gref_to_each(a: Val, ks: Val, rem: Val) -> Val {
    if pairp(ks).is_none() {
        rem
    } else {
        xa_nt_gref_to_each(a, tail(ks), cons(cons(a, head(ks)), rem))
    }
}

/// Pushes the pairs of two term lists, position by position, onto `rem`.
pub fn xa_nt_gref_zip(as_: Val, ks: Val, rem: Val) -> Val {
    if (pairp(as_).is_none() || pairp(ks).is_none()) {
        rem
    } else {
        xa_nt_gref_zip(tail(as_), tail(ks), cons(cons(head(as_), head(ks)), rem))
    }
}

/// Message 18 in the generic checker: an actual term `ta` flowing into expected term `tk` lets a value of static type
/// `any` reach a refined newtype (`xa-nt-gref-hole`: directly, at a position the terms share, or through the parameter
/// of a function widened to `any`, a bare `fn` or an `any` parameter); returns t when admissible.
pub fn xa_nt_gchk_refined(ta: Val, tk: Val, state: Val, dyn_: Val) -> Val {
    xa_nt_gchk_refined_in(ta, tk, state[3], head(dyn_))
}

/// `xa-nt-gchk-refined` over symbol table `st` and substitution `subst` (the typed-match analysis holds no state).
pub fn xa_nt_gchk_refined_in(ta: Val, tk: Val, st: Val, subst: Val) -> Val {
    if (st.is_none() || (xa_sb_has_p(" ?nt", st)).is_none()) {
        true
    } else {
        let n = xa_nt_gref_hole(vec![cons(ta, tk)], subst, st, 0);
        if n.is_none() {
            true
        } else {
            let mp = xa_split_mod_prefix(n);
            panic!("{}", concat("Type error: a value of type any cannot flow into refined newtype ", concat(n, concat("; construct it with ", concat(head(mp), concat("make-", tail(mp)))))));
        }
    }
}

/// `xa-nt-gchk-refined` over argument and parameter term lists.
pub fn xa_nt_gchk_refined_args(args: Val, exps: Val, state: Val, dyn_: Val) -> Val {
    if (pairp(args).is_none() || pairp(exps).is_none()) {
        true
    } else {
        let _r = xa_nt_gchk_refined(head(args), head(exps), state, dyn_);
        xa_nt_gchk_refined_args(tail(args), tail(exps), state, dyn_)
    }
}

/// `xa-nt-gchk-refined` of every actual term of `args` against an `any` parameter (a call to an all-`any` signature).
pub fn xa_nt_gchk_refined_unk(args: Val, state: Val, dyn_: Val) -> Val {
    if pairp(args).is_none() {
        true
    } else {
        let _r = xa_nt_gchk_refined(head(args), None, state, dyn_);
        xa_nt_gchk_refined_unk(tail(args), state, dyn_)
    }
}

/// Message 12 for a newtype predicate read as a value (a bare symbol not bound locally); returns t otherwise.
pub fn xa_nt_chk_sym_val(expr: Val, env: Val, st: Val) -> Val {
    if (symbolp(expr) &&
        (!expr.is_none()) &&
        al_truthy(&(xa_sb_has_p(" ?nt", st))) &&
        (xa_sb_has_p(expr.to_string(), env)).is_none()) {
        xa_nt_chk_pred_value(string_downcase(expr.to_string()), st)
    } else {
        true
    }
}

/// Mono-checker newtype rules for one call: `<n>-p` admissibility, nominal equality and refined flow
/// (arguments and the expected result); a module without newtypes returns t at once.
pub fn xa_nt_chk_mono_call(hn: Val, args: Val, expr: Val, env: Val, exp: Val, state: Val) -> Val {
    let st = nth(2, state);
    if (st.is_none() || (xa_sb_has_p(" ?nt", st)).is_none() || al_truthy(&(xa_sb_has_p(hn, env)))) {
        true
    } else {
        let pn = xa_nt_pred_name(hn, st);
        let fhit = xa_sb_get_val(hn, nth(1, state));
        let _p = if ((!pn.is_none()) && pairp(args) && tail(args).is_none()) {
            xa_nt_chk_pred_call(pn, xa_typ_infer_val(head(args), env, state), st)
        } else {
            true
        };
        let _e = if (al_truthy(&(xa_nt_eq_op_p(xa_bi_name(hn)))) &&
                pairp(args) &&
                pairp(tail(args)) &&
                tail(tail(args)).is_none()) {
            xa_nt_chk_eq_call(xa_bi_name(hn), xa_typ_infer_val(head(args), env, state), xa_typ_infer_val(nth(1, args), env, state))
        } else {
            true
        };
        if (fhit.is_none() && pairp(args) && al_truthy(&(xa_nt_coll_op_p(xa_bi_name(hn))))) {
            xa_nt_chk_coll_call(xa_bi_name(hn), xa_typ_infer_val(head(args), env, state), st)
        } else {
            true
        }
    }
}

/// Mono view of one dereferenced generic member term: nominal codes, base codes, `"struct:<n>"`, container heads,
/// `0` for unknown, parametric and unification terms.
pub fn xa_nt_gmember_code(t0: Val, st: Val) -> Val {
    if t0.is_none() {
        0
    } else if (t0 == "i64") {
        1
    } else if stringp(t0) {
        t0
    } else if (pairp(t0) && (head(t0) == "g") && stringp(nth(1, t0))) {
        let c = xa_nt_code(nth(1, t0), st);
        if (!c.is_none()) {
            c
        } else if al_truthy(&(xa_str_in(nth(1, t0), "vec", "list", "pvec", "map", "pair", "tuple"))) {
            nth(1, t0)
        } else if al_truthy(&(xa_gtrec_name_p(nth(1, t0)))) {
            "map"
        } else {
            concat("struct:", nth(1, t0))
        }
    } else if (pairp(t0) && (head(t0) == "fn")) {
        "fn"
    } else {
        0
    }
}

/// Mono union code of a generic term (members of `("or" ...)` and `("?" x)` flattened, `nil` kept).
pub fn xa_nt_gcode(t0: Val, dyn_: Val, st: Val) -> Val {
    let d = xa_gtyp_deref(t0, head(dyn_));
    if (pairp(d) && (head(d) == "?")) {
        cons(sym("or"), cons("nil", xa_nt_gcode_list(vec![nth(1, d)], dyn_, st, None)))
    } else if (pairp(d) && (head(d) == "or") && pairp(tail(d))) {
        cons(sym("or"), xa_nt_gcode_list(nth(1, d), dyn_, st, None))
    } else {
        xa_nt_gmember_code(d, st)
    }
}

/// Member codes of a list of generic terms, flattening nested unions.
pub fn xa_nt_gcode_list(ts: Val, dyn_: Val, st: Val, acc: Val) -> Val {
    if pairp(ts).is_none() {
        reverse(acc)
    } else {
        let c = xa_nt_gcode(head(ts), dyn_, st);
        xa_nt_gcode_list(tail(ts), dyn_, st, if (pairp(c) && al_eq(head(c), sym("or"))) {
            xa_rev_prepend(tail(c), acc)
        } else {
            cons(c, acc)
        })
    }
}

/// Generic-checker newtype rules for one builtin or user call: nominal equality and `<n>-p` admissibility.
pub fn xa_nt_gchk_call(hn: Val, argc: Val, arg_vals: Val, state: Val, dyn_: Val) -> Val {
    let st = state[3];
    if (st.is_none() || (xa_sb_has_p(" ?nt", st)).is_none()) {
        true
    } else if ((argc == 2) && al_truthy(&(xa_nt_eq_op_p(hn)))) {
        xa_nt_chk_eq_call(hn, xa_nt_geq_code(head(arg_vals), dyn_, st), xa_nt_geq_code(nth(1, arg_vals), dyn_, st))
    } else if ((argc == 2) && ((hn == "apply") || (hn == "spawn"))) {
        xa_nt_gchk_apply(head(arg_vals), nth(1, arg_vals), state, dyn_)
    } else if ((argc > 0) &&
        al_truthy(&(xa_nt_coll_op_p(hn))) &&
        (xa_sb_has_p(concat(" ?gfn:", hn), st)).is_none()) {
        xa_nt_chk_coll_call(hn, xa_nt_gcode(head(arg_vals), dyn_, st), st)
    } else if ((argc == 1) && (!((xa_nt_pred_name(hn, st)).is_none()))) {
        let c = xa_nt_gcode(head(arg_vals), dyn_, st);
        xa_nt_chk_pred_call(xa_nt_pred_name(hn, st), (if (pairp(c) && al_truthy(&(member(0, tail(c))))) { 0 } else { c }), st)
    } else {
        true
    }
}

/// Message 18 for `(apply f xs)` and `(spawn f xs)`: an argument list element of unknown type cannot feed a refined
/// newtype parameter of `f`. A heterogeneous list type records its distinct element types, not their positions, so
/// each of them is checked against every parameter; one with no recorded elements holds unknown ones.
pub fn xa_nt_gchk_apply(ft: Val, lt: Val, state: Val, dyn_: Val) -> Val {
    let df = xa_gtyp_deref(ft, head(dyn_));
    let dl = xa_gtyp_deref(lt, head(dyn_));
    let els = (if (pairp(dl) && (head(dl) == "g") && pairp(tail(tail(dl))) && pairp(nth(2, dl))) { vec![head(nth(2, dl))] } else { (if (pairp(dl) && (head(dl) == "h") && pairp(xa_nth_safe(2, dl))) { nth(2, dl) } else { vec![None] }) });
    if (pairp(df) && (head(df) == "fn") && pairp(tail(df))) {
        xa_nt_gchk_refined_els(els, nth(1, df), state, dyn_)
    } else {
        true
    }
}

/// `xa-nt-gchk-refined-all` of every possible element type of `els` against the parameter types `exps`.
pub fn xa_nt_gchk_refined_els(els: Val, exps: Val, state: Val, dyn_: Val) -> Val {
    if pairp(els).is_none() {
        true
    } else {
        let _r = xa_nt_gchk_refined_all(head(els), exps, state, dyn_);
        xa_nt_gchk_refined_els(tail(els), exps, state, dyn_)
    }
}

/// `xa-nt-gchk-refined` of one actual term against every expected term of a list.
pub fn xa_nt_gchk_refined_all(ta: Val, exps: Val, state: Val, dyn_: Val) -> Val {
    if pairp(exps).is_none() {
        true
    } else {
        let _r = xa_nt_gchk_refined(ta, head(exps), state, dyn_);
        xa_nt_gchk_refined_all(ta, tail(exps), state, dyn_)
    }
}

/// Equality view of a generic term: an applied newtype with ground arguments keeps them (`(id user)` and
/// `(id order)` are different identities), everything else is `xa-nt-gcode`.
pub fn xa_nt_geq_code(t0: Val, dyn_: Val, st: Val) -> Val {
    let d = xa_gtyp_deref(t0, head(dyn_));
    if (pairp(d) &&
        (head(d) == "g") &&
        stringp(nth(1, d)) &&
        pairp(tail(tail(d))) &&
        pairp(nth(2, d)) &&
        (!((xa_nt_rep(nth(1, d), st)).is_none()))) {
        let f = xa_gtyp_fmt_eval(d, head(dyn_), None);
        let c = xa_nt_code(nth(1, d), st);
        if ((string_find(f, "?", 0) >= 0) || (string_find(f, "any", 0) >= 0)) {
            c
        } else {
            concat("nt:", concat(xa_nt_strip_struct_pfx(f, ""), (&c[(c.len() - 2)..c.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
        }
    } else {
        xa_nt_gcode(t0, dyn_, st)
    }
}

/// Display text with every `struct:` prefix removed.
pub fn xa_nt_strip_struct_pfx(s: Val, acc: Val) -> Val {
    let i = string_find(s, "struct:", 0);
    if (i < 0) {
        concat(acc, s)
    } else {
        xa_nt_strip_struct_pfx((&s[(i + 7)..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), concat(acc, (&s[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
    }
}

/// Generic term of a cast's quoted raw type, in the scope of the enclosing generated helper: its own header
/// parameters read as their rigid skolems even where a declared nullary type shares one's name.
pub fn xa_nt_gcast_term(args: Val, state: Val) -> Val {
    let st0 = state[3];
    let tps = xa_nt_fn_plain_tps(state[0], st0);
    xa_gtyp_raw_eval(
        xa_nt_cast_type(args),
        (if tps.is_none() { None } else { xa_gtyp_skolem_tmap(tps, None) }),
        st0,
        None
    )
}

/// True for the internal unique wrapper `(__xa_ntu RawNominal BaseBang)`.
pub fn xa_nt_ntu_p(t0: Val) -> Val {
    (
        pairp(t0) &&
        (
            symbolp(head(t0)) &&
            (
                (!head(t0).is_none()) &&
                ((head(t0).to_string() == "__xa_ntu") && (pairp(tail(t0)) && pairp(tail(tail(t0)))))
            )
        )
    )
}

/// True for the internal borrow wrapper `(__xa_ntb RawNominal BaseAmp)`.
pub fn xa_nt_ntb_p(t0: Val) -> Val {
    (
        pairp(t0) &&
        (
            symbolp(head(t0)) &&
            (
                (!head(t0).is_none()) &&
                ((head(t0).to_string() == "__xa_ntb") && (pairp(tail(t0)) && pairp(tail(tail(t0)))))
            )
        )
    )
}

/// The `&` spelling of an FBIP `!` base (`(!vec i64)` -> `(&vec i64)`, `!strbuf` -> `&strbuf`).
pub fn xa_nt_amp_of(b: Val) -> Val {
    let h = (if pairp(b) { head(b) } else { b });
    let a = string_to_symbol(concat("&", (&h.to_string()[1..h.to_string().len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)));
    if pairp(b) {
        cons(a, tail(b))
    } else {
        a
    }
}

/// Rewrites one newtype reference `raw` (symbol or application of newtype `n`) under prefix `pfx`
/// (`""`, `"!"` or `"&"`), raising messages 14 and 15 for a newtype whose base has no unique form.
pub fn xa_nt_rw_ref(n: Val, raw: Val, pfx: Val, stbl: Val) -> Val {
    let rep = xa_nt_rep(n, stbl);
    let aff = (if pairp(rep) { nth(2, rep) } else { None });
    if ((pfx == "!") && aff.is_none()) {
        panic!("{}", concat("Type error: !", concat(n, concat(" is not a unique type: newtype ", concat(n, concat(" erases to ", concat(format_sexp(head(rep)), ", which has no unique form")))))));
    } else if (pfx == "&") {
        let amp = (if pairp(rep) { xa_nt_amp_base(head(rep)) } else { None });
        if amp.is_none() {
            panic!("{}", concat("Type error: &", concat(n, concat(" is not a borrow type: newtype ", concat(n, concat(" erases to ", concat(format_sexp(head(rep)), ", which has no borrowed form")))))));
        } else {
            vec![sym("__xa_ntb"), raw, amp]
        }
    } else if aff.is_none() {
        raw
    } else {
        vec![sym("__xa_ntu"), raw, head(rep)]
    }
}

/// The `!` spelling of a plain container base (`f64-vec` -> `!f64-vec`, `(vec str)` -> `(!vec str)`), or nil for a
/// base that is not a symbol or a proper application headed by one.
pub fn xa_nt_bang_of(b: Val) -> Val {
    if (symbolp(b) && (!b.is_none())) {
        string_to_symbol(concat("!", b.to_string()))
    } else if (pairp(b) && al_truthy(&(xa_asm_proper_list_p(b))) && symbolp(head(b)) && (!head(b).is_none())) {
        cons(string_to_symbol(concat("!", head(b).to_string())), tail(b))
    } else {
        None
    }
}

/// The `&` base of a borrowable erased base: the `&` spelling of an affine `!B`, or of a plain `B` whose `!B` is a
/// well-formed unique type (`vec`, `map`, `record`, `strbuf`, a packed vector); nil for a scalar or other base.
pub fn xa_nt_amp_base(raw: Val) -> Val {
    if al_truthy(&(xa_nt_affine_raw_p(raw))) {
        xa_nt_amp_of(raw)
    } else {
        let bang = xa_nt_bang_of(raw);
        if ((!bang.is_none()) && al_truthy(&(xa_bor_valid_bang_p(bang)))) {
            xa_nt_amp_of(bang)
        } else {
            None
        }
    }
}

/// Newtype name and prefix of a type head symbol (`Buf`, `!Buf`, `&Buf`), as `(n . pfx)`, or nil.
pub fn xa_nt_head_ref(h: Val, stbl: Val) -> Val {
    if (symbolp(h) && (!h.is_none())) {
        let s = string_downcase(h.to_string());
        let c0 = (if (s.len() > 1) { al_at(s, 0) } else { 0 });
        let pfx = (if (c0 == 33) { "!" } else { (if (c0 == 38) { "&" } else { "" }) });
        let n = if (pfx == "") {
            s
        } else {
            (&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        };
        if (xa_nt_rep(n, stbl)).is_none() {
            None
        } else {
            cons(n, pfx)
        }
    } else {
        None
    }
}

/// Rewrites one raw type: affine and prefixed newtype references become internal wrappers; other applications
/// are rewritten argument by argument.
pub fn xa_nt_rw_type(t0: Val, stbl: Val) -> Val {
    if al_truthy(&(xa_nt_marker_p(t0))) {
        t0
    } else if (al_truthy(&(xa_nt_ntu_p(t0))) || al_truthy(&(xa_nt_ntb_p(t0)))) {
        t0
    } else if symbolp(t0) {
        let r = xa_nt_head_ref(t0, stbl);
        if r.is_none() {
            t0
        } else {
            xa_nt_rw_ref(head(r), (if (tail(r) == "") { t0 } else { string_to_symbol(head(r)) }), tail(r), stbl)
        }
    } else if (pairp(t0) && al_truthy(&(xa_asm_proper_list_p(t0)))) {
        let r = xa_nt_head_ref(head(t0), stbl);
        if r.is_none() {
            xa_nt_rw_types(t0, stbl, None)
        } else {
            xa_nt_rw_ref(head(r), (if (tail(r) == "") { t0 } else { cons(string_to_symbol(head(r)), tail(t0)) }), tail(r), stbl)
        }
    } else {
        t0
    }
}

/// Type-rewrites each element of a type application.
pub fn xa_nt_rw_types(ts: Val, stbl: Val, acc: Val) -> Val {
    if ts.is_none() {
        reverse(acc)
    } else {
        xa_nt_rw_types(tail(ts), stbl, cons(xa_nt_rw_type(head(ts), stbl), acc))
    }
}

/// Rewrites the type slot of each `(name T ...)` parameter or field spec of a list.
pub fn xa_nt_rw_params(ps: Val, stbl: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else if pairp(ps).is_none() {
        xa_rev_prepend(acc, ps)
    } else if (pairp(head(ps)) && symbolp(head(head(ps))) && pairp(tail(head(ps)))) {
        let p = head(ps);
        xa_nt_rw_params(tail(ps), stbl, cons(cons(head(p), cons(xa_nt_rw_type(nth(1, p), stbl), tail(tail(p)))), acc))
    } else {
        xa_nt_rw_params(tail(ps), stbl, cons(head(ps), acc))
    }
}

/// Rewrites a definition tail `[-> T] body...`: the return type, then the body expressions.
pub fn xa_nt_rw_tail(rest: Val, stbl: Val) -> Val {
    if (pairp(rest) && symbolp(head(rest)) && (head(rest).to_string() == "->") && pairp(tail(rest))) {
        cons(
            head(rest),
            cons(xa_nt_rw_type(nth(1, rest), stbl), xa_nt_rw_list(tail(tail(rest)), stbl, None))
        )
    } else {
        xa_nt_rw_list(rest, stbl, None)
    }
}

/// Rewrites the typed bindings `((x T) e)` (and the legacy `(x T e)` spelling) of a `let` / `let*` and the
/// initializers of all bindings, so an affine `((b Buf) e)` binder becomes `(__xa_ntu ...)` and is tracked as unique.
pub fn xa_nt_rw_binds(bs: Val, stbl: Val, acc: Val) -> Val {
    if bs.is_none() {
        reverse(acc)
    } else if pairp(bs).is_none() {
        xa_rev_prepend(acc, bs)
    } else if al_truthy(&(xa_nt_typed_bind_p(head(bs)))) {
        let b = head(bs);
        let lhs = head(b);
        xa_nt_rw_binds(tail(bs), stbl, cons(
            cons(
                cons(head(lhs), cons(xa_nt_rw_type(nth(1, lhs), stbl), xa_nt_rw_list(tail(tail(lhs)), stbl, None))),
                xa_nt_rw_list(tail(b), stbl, None)
            ),
            acc
        ))
    } else if (pairp(head(bs)) &&
        al_truthy(&(xa_asm_proper_list_p(head(bs)))) &&
        (xa_list_len(head(bs)) == 3)) {
        let b = head(bs);
        xa_nt_rw_binds(tail(bs), stbl, cons(vec![head(b), xa_nt_rw_type(nth(1, b), stbl), xa_nt_rw_expr(nth(2, b), stbl)], acc))
    } else if pairp(head(bs)) {
        xa_nt_rw_binds(tail(bs), stbl, cons(xa_nt_rw_list(head(bs), stbl, None), acc))
    } else {
        xa_nt_rw_binds(tail(bs), stbl, cons(head(bs), acc))
    }
}

/// True for a typed `let` / `let*` / `par-let` binding `((name T ...) e)`: a proper 2-element list whose binder is `(symbol T ...)`.
pub fn xa_nt_typed_bind_p(b: Val) -> Val {
    if pairp(b) {
        if al_truthy(&(xa_asm_proper_list_p(b))) {
            if (xa_list_len(b) == 2) {
                if pairp(head(b)) {
                    if al_truthy(&(xa_asm_proper_list_p(head(b)))) {
                        ((xa_list_len(head(b)) >= 2) && (symbolp(head(head(b))) && (!head(head(b)).is_none())))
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

/// Rewrites one form: definitions, lambdas, typed bindings (`let`/`let*`/`par-let`/`bind`/`mv-let`) and struct/ADT fields get their type slots rewritten.
pub fn xa_nt_rw_expr(e: Val, stbl: Val) -> Val {
    let hn = xa_nt_head_name(e);
    if pairp(e).is_none() {
        e
    } else if al_truthy(&(xa_str_in(hn, "quote", "quasiquote"))) {
        e
    } else if (al_truthy(&(xa_str_in(hn, "def", "def-", "defun", "defun-local"))) &&
        pairp(tail(e)) &&
        pairp(tail(tail(e)))) {
        cons(
            head(e),
            cons(
                nth(1, e),
                cons(xa_nt_rw_params(nth(2, e), stbl, None), xa_nt_rw_tail(tail(tail(tail(e))), stbl))
            )
        )
    } else if ((hn == "lambda") && pairp(tail(e)) && al_truthy(&(xa_asm_proper_list_p(nth(1, e))))) {
        cons(head(e), cons(xa_nt_rw_params(nth(1, e), stbl, None), xa_nt_rw_tail(tail(tail(e)), stbl)))
    } else if (al_truthy(&(xa_str_in(hn, "let", "let*", "par-let"))) && pairp(tail(e))) {
        cons(head(e), cons(xa_nt_rw_binds(nth(1, e), stbl, None), xa_nt_rw_list(tail(tail(e)), stbl, None)))
    } else if (al_truthy(&(xa_str_in(hn, "bind", "mv-let"))) && pairp(tail(e))) {
        cons(
            head(e),
            cons(xa_nt_rw_params(nth(1, e), stbl, None), xa_nt_rw_list(tail(tail(e)), stbl, None))
        )
    } else if (al_truthy(&(xa_str_in(hn, "struct", "defstruct"))) &&
        pairp(tail(e)) &&
        xa_nt_carrier_p(e).is_none()) {
        cons(head(e), cons(nth(1, e), xa_nt_rw_params(tail(tail(e)), stbl, None)))
    } else if (al_truthy(&(xa_str_in(hn, "data", "defdata"))) &&
        pairp(tail(e)) &&
        al_truthy(&(xa_asm_proper_list_p(e)))) {
        cons(head(e), cons(nth(1, e), xa_nt_rw_variants(tail(tail(e)), stbl, None)))
    } else {
        xa_nt_rw_list(e, stbl, None)
    }
}

/// Rewrites the field types of ADT variants `(V f (g T) ...)` (bare or typed field specs, like struct fields).
pub fn xa_nt_rw_variants(vs: Val, stbl: Val, acc: Val) -> Val {
    if vs.is_none() {
        reverse(acc)
    } else if (pairp(head(vs)) && al_truthy(&(xa_asm_proper_list_p(head(vs))))) {
        xa_nt_rw_variants(tail(vs), stbl, cons(cons(head(head(vs)), xa_nt_rw_vfields(tail(head(vs)), stbl, None)), acc))
    } else {
        xa_nt_rw_variants(tail(vs), stbl, cons(head(vs), acc))
    }
}

/// Variant field entries: typed `(f T)` entries like struct fields, and positional `!N` / `&N` type symbols.
pub fn xa_nt_rw_vfields(fs: Val, stbl: Val, acc: Val) -> Val {
    if pairp(fs).is_none() {
        xa_rev_prepend(acc, fs)
    } else if (symbolp(head(fs)) &&
        (!head(fs).is_none()) &&
        (head(fs).to_string().len() > 1) &&
        ((al_at(head(fs).to_string(), 0) == 33) || (al_at(head(fs).to_string(), 0) == 38))) {
        xa_nt_rw_vfields(tail(fs), stbl, cons(xa_nt_rw_type(head(fs), stbl), acc))
    } else {
        xa_nt_rw_vfields(tail(fs), stbl, cons(head(xa_nt_rw_params(vec![head(fs)], stbl, None)), acc))
    }
}

/// Rewrites each form of a list, keeping an improper tail.
pub fn xa_nt_rw_list(xs: Val, stbl: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs).is_none() {
        xa_rev_prepend(acc, xs)
    } else {
        xa_nt_rw_list(tail(xs), stbl, cons(xa_nt_rw_expr(head(xs), stbl), acc))
    }
}

/// Rewrites top-level forms for newtype `!N`/`&N`/affine-`N` wrappers, auto-promoting bare 0-arity type
/// fields on top-level non-carrier `struct`/`defstruct` and `data` declarations before rewriting their types.
pub fn xa_nt_rw_top_list(forms: Val, stbl: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else if pairp(forms).is_none() {
        xa_rev_prepend(acc, forms)
    } else {
        let e = head(forms);
        let hn = xa_nt_head_name(e);
        let ne = (if (al_truthy(&(xa_str_in(hn, "struct", "defstruct"))) &&
            pairp(tail(e)) &&
            al_truthy(&(xa_asm_proper_list_p(e))) &&
            xa_nt_carrier_p(e).is_none()) { {
            let tpset = xa_str_list_to_avl(nth(2, xa_parse_type_hdr(nth(1, e), "Struct error")), None);
            let fs = xa_mac_rewrite_fields_type_promote(xa_mac_struct_fields_in_with(e, stbl, tpset), stbl, tpset, None);
            cons(head(e), cons(nth(1, e), xa_nt_rw_params(fs, stbl, None)))
        } } else { (if (al_truthy(&(xa_str_in(hn, "data", "defdata"))) &&
            pairp(tail(e)) &&
            al_truthy(&(xa_asm_proper_list_p(e)))) { {
            let tpset = xa_str_list_to_avl(nth(2, xa_parse_type_hdr(nth(1, e), "Data error")), None);
            cons(head(e), cons(nth(1, e), xa_nt_rw_top_variants(tail(tail(e)), stbl, tpset, None)))
        } } else { xa_nt_rw_expr(e, stbl) }) });
        xa_nt_rw_top_list(tail(forms), stbl, cons(ne, acc))
    }
}

/// Rewrites top-level ADT variants, auto-promoting bare 0-arity type fields before newtype type rewriting.
pub fn xa_nt_rw_top_variants(vs: Val, stbl: Val, tpset: Val, acc: Val) -> Val {
    if vs.is_none() {
        reverse(acc)
    } else if pairp(vs).is_none() {
        xa_rev_prepend(acc, vs)
    } else if (pairp(head(vs)) && al_truthy(&(xa_asm_proper_list_p(head(vs))))) {
        let fs = xa_mac_rewrite_fields_type_promote(tail(head(vs)), stbl, tpset, None);
        xa_nt_rw_top_variants(tail(vs), stbl, tpset, cons(cons(head(head(vs)), xa_nt_rw_vfields(fs, stbl, None)), acc))
    } else {
        xa_nt_rw_top_variants(tail(vs), stbl, tpset, cons(head(vs), acc))
    }
}

/// Rewrites `!N`, `&N` and bare affine `N` in every type slot after newtype collection (fast no-op without newtypes).
pub fn xa_nt_rw_forms(forms: Val, stbl: Val) -> Val {
    if (xa_sb_has_p(" ?nt", stbl)).is_none() {
        forms
    } else {
        xa_nt_rw_top_list(forms, stbl, None)
    }
}

/// Newtype name when `hn` is the field accessor of a borrowable newtype (an affine base, or a plain base with a
/// borrowed form) in stypes `st`, else nil.
pub fn xa_nt_affine_acc_name(hn: Val, ns: Val, st: Val) -> Val {
    if ns.is_none() {
        None
    } else if al_truthy(&({
        let n = head(ns);
        let m = xa_sb_get_val(concat(" ?ntmeta:", n), st);
        let rep = xa_nt_rep(n, st);
        if pairp(rep) {
            if pairp(m) {
                if (hn == concat(n, concat("-", nth(4, m)))) {
                    al_or(nth(2, rep), || (!xa_nt_amp_base(head(rep)).is_none()))
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    })) {
        head(ns)
    } else {
        xa_nt_affine_acc_name(hn, tail(ns), st)
    }
}

/// True when `a` is one borrowable newtype field accessor call `(<n>-<field> x)` with exactly one operand and
/// its head is not lexically shadowed in `vars`.
pub fn xa_nt_proj_step_p(a: Val, st: Val, vars: Val) -> Val {
    if pairp(a) {
        if symbolp(head(a)) {
            if (!head(a).is_none()) {
                if pairp(tail(a)) {
                    if tail(tail(a)).is_none() {
                        {
                            let s = head(a).to_string();
                            let low = string_downcase(s);
                            (
                                (xa_sb_has_p(s, vars)).is_none() &&
                                (
                                    (xa_sb_has_p(low, vars)).is_none() &&
                                    (!((xa_nt_affine_acc_name(low, xa_sb_get_val(" ?nt_names", st), st)).is_none()))
                                )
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

/// Variable projected by a chain of unshadowed borrowable newtype field accessors (`(names-val (hi-val h))` -> `h`),
/// or nil.
pub fn xa_nt_proj_root(a: Val, st: Val, vars: Val) -> Val {
    if (xa_nt_proj_step_p(a, st, vars)).is_none() {
        None
    } else if (symbolp(nth(1, a)) && (!((nth(1, a)).is_none()))) {
        nth(1, a)
    } else {
        xa_nt_proj_root(nth(1, a), st, vars)
    }
}

/// True when `a` is a chain of unshadowed borrowable newtype field accessors over one variable: in a borrow position
/// (a read-only builtin operand) it projects that variable in borrow mode instead of consuming it.
pub fn xa_nt_proj_call_p(a: Val, st: Val, vars: Val) -> Val {
    (!((xa_nt_proj_root(a, st, vars)).is_none()))
}

/// Read-only builtin operands with unshadowed borrow-projecting accessor calls replaced by the variable they project.
pub fn xa_nt_unproj_args(args: Val, st: Val, vars: Val, acc: Val) -> Val {
    if (st.is_none() || (xa_sb_has_p(" ?nt", st)).is_none()) {
        args
    } else if pairp(args).is_none() {
        xa_rev_prepend(acc, args)
    } else if al_truthy(&(xa_nt_proj_call_p(head(args), st, vars))) {
        xa_nt_unproj_args(tail(args), st, vars, cons(xa_nt_proj_root(head(args), st, vars), acc))
    } else {
        xa_nt_unproj_args(tail(args), st, vars, cons(head(args), acc))
    }
}

/// Module qualification of a `!`- or `&`-prefixed type symbol: the name after the prefix is qualified like any type
/// name (`!buf` -> `!bufs/buf` for an imported newtype), while builtin `!vec` / `&vec` forms are kept.
pub fn xa_nt_mod_rw_prefixed(texpr: Val, tpset: Val, env: Val) -> Val {
    let s = texpr.to_string();
    let rest = (&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
    let q = if (al_truthy(&(xa_type_fbip_base_p(string_downcase(rest)))) ||
            (string_downcase(rest) == "record")) {
        None
    } else {
        xa_mod_rw_sym(string_to_symbol(rest), tpset, true, env)
    };
    if (q.is_none() || (q.to_string() == rest)) {
        texpr
    } else {
        string_to_symbol(concat((&s[0..1] /* approximate: byte-string sub, panics off a UTF-8 boundary */), q.to_string()))
    }
}

