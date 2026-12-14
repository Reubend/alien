// [Alien pure view (rust) | 223 fns, 0 structs | 20 effectful]
// effects: xa-jit-call=2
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Check whether an S-expression form is a `(defmacro ...)` definition.
pub fn xa_umac_form_is_defmacro_p(f: Val) -> Val {
    (pairp(f) && (symbolp(head(f)) && (string_downcase(head(f).to_string()) == "defmacro")))
}

/// Iteratively scan top-level forms and nested `(module ...)` blocks to detect any `defmacro` definition.
pub fn xa_umac_has_defmacro_loop(stk: Val) -> Val {
    if pairp(stk).is_none() {
        None
    } else {
        let f = head(stk);
        let rem = tail(stk);
        if al_truthy(&(xa_umac_form_is_defmacro_p(f))) {
            true
        } else if (pairp(f) &&
            symbolp(head(f)) &&
            (string_downcase(head(f).to_string()) == "module") &&
            pairp(tail(f)) &&
            pairp(tail(tail(f)))) {
            xa_umac_has_defmacro_loop(xa_mod_push_any(tail(tail(f)), rem))
        } else {
            xa_umac_has_defmacro_loop(rem)
        }
    }
}

/// Zero-alloc single-pass macro-free pre-scan combining `defmacro` detection, `(progn ...)` declaration rejection, and
/// forbidden `__xam_*` definition checks while preserving exact error precedence (returns `t` if any `defmacro` exists).
// local
fn xa_umac_scan_mf_loop(stk: Val, pg_err: Val, xam_err: Val) -> Val {
    if pairp(stk).is_none() {
        if (!pg_err.is_none()) {
            panic!("{}", pg_err);
        } else if (!xam_err.is_none()) {
            panic!("{}", xam_err);
        } else {
            None
        }
    } else {
        let it = head(stk);
        let in_pg = head(it);
        let f = tail(it);
        let rem = tail(stk);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "defmacro") {
                if al_truthy(&(in_pg)) {
                    if pairp(tail(f)) {
                        let pe = if pg_err.is_none() {
                            concat("defmacro must be a top-level form, not inside (progn ...): ", format_sexp(nth(1, f)))
                        } else {
                            pg_err
                        };
                        xa_umac_scan_mf_loop(rem, pe, xam_err)
                    } else {
                        xa_umac_scan_mf_loop(rem, pg_err, xam_err)
                    }
                } else {
                    true
                }
            } else if (al_truthy(&(in_pg)) && pairp(tail(f)) && ((hn == "trait") || (hn == "impl"))) {
                let pe = if pg_err.is_none() {
                    concat("Trait error: ", concat(hn, " must be a top-level form, not inside (progn ...)"))
                } else {
                    pg_err
                };
                xa_umac_scan_mf_loop(rem, pe, xam_err)
            } else if (pairp(tail(f)) &&
                ((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local"))) {
                let fn_ = xa_def_hdr_name(nth(1, f));
                let xe = if (xam_err.is_none() && (!fn_.is_none()) && al_truthy(&(xa_umac_xam_pfx_p(fn_.to_string())))) {
                    concat("Forbidden internal macro symbol in user code: ", fn_.to_string())
                } else {
                    xam_err
                };
                xa_umac_scan_mf_loop(rem, pg_err, xe)
            } else if ((hn == "module") && pairp(tail(f)) && pairp(tail(tail(f)))) {
                xa_umac_scan_mf_loop(xa_umac_tag_forms(tail(tail(f)), in_pg, rem), pg_err, xam_err)
            } else if ((hn == "progn") && pairp(tail(f))) {
                xa_umac_scan_mf_loop(xa_umac_tag_forms(tail(f), true, rem), pg_err, xam_err)
            } else {
                xa_umac_scan_mf_loop(rem, pg_err, xam_err)
            }
        } else {
            xa_umac_scan_mf_loop(rem, pg_err, xam_err)
        }
    }
}

/// Top-level zero-alloc spine walk avoiding `(nil . f)` tag consing on plain macro-free programs.
// local
fn xa_umac_scan_mf_top(forms: Val, pg_err: Val, xam_err: Val) -> Val {
    if pairp(forms).is_none() {
        if (!pg_err.is_none()) {
            panic!("{}", pg_err);
        } else if (!xam_err.is_none()) {
            panic!("{}", xam_err);
        } else {
            None
        }
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "defmacro") {
                true
            } else if (pairp(tail(f)) &&
                ((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local"))) {
                let fn_ = xa_def_hdr_name(nth(1, f));
                let xe = if (xam_err.is_none() && (!fn_.is_none()) && al_truthy(&(xa_umac_xam_pfx_p(fn_.to_string())))) {
                    concat("Forbidden internal macro symbol in user code: ", fn_.to_string())
                } else {
                    xam_err
                };
                xa_umac_scan_mf_top(rem, pg_err, xe)
            } else if ((hn == "module") && pairp(tail(f)) && pairp(tail(tail(f)))) {
                xa_umac_scan_mf_loop(xa_umac_tag_forms(tail(tail(f)), None, xa_umac_tag_forms(rem, None, None)), pg_err, xam_err)
            } else if ((hn == "progn") && pairp(tail(f))) {
                xa_umac_scan_mf_loop(xa_umac_tag_forms(tail(f), true, xa_umac_tag_forms(rem, None, None)), pg_err, xam_err)
            } else {
                xa_umac_scan_mf_top(rem, pg_err, xam_err)
            }
        } else {
            xa_umac_scan_mf_top(rem, pg_err, xam_err)
        }
    }
}

/// Fast check determining whether a program contains any user `defmacro` requiring native sandbox expansion.
pub fn xa_umac_has_defmacro_p(forms: Val) -> Val {
    xa_umac_has_defmacro_loop(forms)
}

/// Push all elements of a vector literal onto a symbol-scanning worklist.
pub fn xa_umac_push_vec(v: Val, i: Val, n: Val, stk: Val) -> Val {
    if (i >= n) {
        stk
    } else {
        xa_umac_push_vec(v, (i + 1), n, cons(al_at(v, i), stk))
    }
}

/// Check whether a symbol name begins with the expander's reserved `__xam_` prefix.
pub fn xa_umac_xam_pfx_p(s: Val) -> Val {
    (
        (s.len() >= 6) &&
        (
            (al_at(s, 0) == 95) &&
            (
                (al_at(s, 1) == 95) &&
                ((&string_downcase(s)[0..6] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xam_")
            )
        )
    )
}

/// Verify the digit-and-underscore suffix of a compiler-generated `__xam_p<digits>_<name>` hygienic macro parameter.
pub fn xa_umac_xam_pre_digits_p(low: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let c = al_at(low, i);
        if (c == 95) {
            ((i > 7) && ((i + 1) < n))
        } else if ((c >= 48) && (c <= 57)) {
            xa_umac_xam_pre_digits_p(low, (i + 1), n)
        } else {
            None
        }
    }
}

/// Recognize a valid compiler-synthesized `__xam_p<N>_<name>` pre-pass hygienic symbol.
pub fn xa_umac_xam_pre_p(s: Val) -> Val {
    let low = string_downcase(s);
    let n = low.len();
    if (n >= 10) {
        if ((&low[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xam_p") {
            xa_umac_xam_pre_digits_p(low, 7, n)
        } else {
            None
        }
    } else {
        None
    }
}

/// Check whether a symbol violates the reserved `__xam_` namespace (optionally allowing `__xam_p*` placeholders).
pub fn xa_umac_xam_bad_p(s: Val, allow_pre: Val) -> Val {
    if al_truthy(&(xa_umac_xam_pfx_p(s))) {
        (allow_pre.is_none() || xa_umac_xam_pre_p(s).is_none())
    } else {
        None
    }
}

/// Walk user code (lists and vectors) rejecting any forbidden `__xam_*` symbol.
pub fn xa_umac_chk_no_xam_in(stk: Val, allow_pre: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if symbolp(e) {
            if al_truthy(&(xa_umac_xam_bad_p(e.to_string(), allow_pre))) {
                panic!("{}", concat("Forbidden internal macro symbol in user code: ", e.to_string()));
            } else {
                xa_umac_chk_no_xam_in(rem, allow_pre)
            }
        } else if pairp(e) {
            xa_umac_chk_no_xam_in(cons(head(e), cons(tail(e), rem)), allow_pre)
        } else if vecp(e) {
            xa_umac_chk_no_xam_in(xa_umac_push_vec(e, 0, e.len(), rem), allow_pre)
        } else {
            xa_umac_chk_no_xam_in(rem, allow_pre)
        }
    }
}

/// Walk user code rejecting any `__xam_p*` placeholder symbol before hygienic rewriting.
pub fn xa_umac_chk_no_xam_pre_only(stk: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if symbolp(e) {
            if al_truthy(&(xa_umac_xam_pre_p(e.to_string()))) {
                panic!("{}", concat("Forbidden internal macro symbol in user code: ", e.to_string()));
            } else {
                xa_umac_chk_no_xam_pre_only(rem)
            }
        } else if pairp(e) {
            xa_umac_chk_no_xam_pre_only(cons(head(e), cons(tail(e), rem)))
        } else if vecp(e) {
            xa_umac_chk_no_xam_pre_only(xa_umac_push_vec(e, 0, e.len(), rem))
        } else {
            xa_umac_chk_no_xam_pre_only(rem)
        }
    }
}

/// Recognize a capability annotation symbol starting with `!` (such as `!fs` or `!net`).
pub fn xa_umac_cap_atom_p(x: Val) -> Val {
    (symbolp(x) && ((x.to_string().len() > 1) && (al_at(x.to_string(), 0) == 33)))
}

/// Recognize a single `!cap` symbol or parenthesized `(!cap ...)` capability list on a function header.
pub fn xa_umac_cap_spec_p(x: Val) -> Val {
    al_or(xa_umac_cap_atom_p(x), || (if pairp(x) { xa_umac_cap_atom_p(head(x)) } else { None }))
}

/// Predicate identifying core special forms, keywords, and internal prefixes that a user `defmacro` is forbidden to redefine.
pub fn xa_umac_reserved_p(hn: Val) -> Val {
    (
        (hn == "nil") ||
        (
            (hn == "t") ||
            (
                (hn == "quote") ||
                (
                    (hn == "quasiquote") ||
                    (
                        (hn == "dyn") ||
                        (
                            (hn == "pack-dyn") ||
                            (
                                (hn == "unquote") ||
                                (
                                    (hn == "unquote-splicing") ||
                                    (
                                        (hn == "if") ||
                                        (
                                            (hn == "cond") ||
                                            (
                                                (hn == "case") ||
                                                (
                                                    (hn == "match") ||
                                                    (
                                                        (hn == "recv-match") ||
                                                        (
                                                            (hn == "let") ||
                                                            (
                                                                (hn == "let*") ||
                                                                (
                                                                    (hn == "par-let") ||
                                                                    (
                                                                        (hn == "mv-let") ||
                                                                        (
                                                                            (hn == "bind") ||
                                                                            (
                                                                                (hn == "lambda") ||
                                                                                (
                                                                                    (hn == "progn") ||
                                                                                    (
                                                                                        (hn == "and") ||
                                                                                        (
                                                                                            (hn == "or") ||
                                                                                            (
                                                                                                (hn == "def") ||
                                                                                                (
                                                                                                    (hn == "defun") ||
                                                                                                    (
                                                                                                        (hn == "def-") ||
                                                                                                        (
                                                                                                            (hn == "defun-local") ||
                                                                                                            (
                                                                                                                (hn == "defmacro") ||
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
                                                                                                                                            (hn == "module") ||
                                                                                                                                            (
                                                                                                                                                (hn == "import") ||
                                                                                                                                                (
                                                                                                                                                    (hn == "export") ||
                                                                                                                                                    (
                                                                                                                                                        (hn == "law") ||
                                                                                                                                                        (
                                                                                                                                                            (hn == "bidi-law") ||
                                                                                                                                                            (
                                                                                                                                                                (hn == "verify-theorem") ||
                                                                                                                                                                (
                                                                                                                                                                    (hn == "requires") ||
                                                                                                                                                                    (
                                                                                                                                                                        (hn == "ensures") ||
                                                                                                                                                                        (
                                                                                                                                                                            (hn == "decreases") ||
                                                                                                                                                                            (
                                                                                                                                                                                (hn == "setq") ||
                                                                                                                                                                                (
                                                                                                                                                                                    (hn == "defvar") ||
                                                                                                                                                                                    (
                                                                                                                                                                                        (hn == "while") ||
                                                                                                                                                                                        (
                                                                                                                                                                                            (hn == "with-arena") ||
                                                                                                                                                                                            (
                                                                                                                                                                                                (hn == "catch-return") ||
                                                                                                                                                                                                (
                                                                                                                                                                                                    (hn == "return-val") ||
                                                                                                                                                                                                    (
                                                                                                                                                                                                        (hn == "values") ||
                                                                                                                                                                                                        (
                                                                                                                                                                                                            (hn == "future") ||
                                                                                                                                                                                                            (
                                                                                                                                                                                                                (hn == "map") ||
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    (hn == "->>") ||
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        (hn == "if-some") ||
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            (hn == "when-some") ||
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                (hn == "if-match") ||
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    (hn == "when-match") ||
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        (hn == "newtype") ||
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                (hn.len() >= 5) &&
                                                                                                                                                                                                                                                ((&hn[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_")
                                                                                                                                                                                                                                            ) ||
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    (hn.len() >= 6) &&
                                                                                                                                                                                                                                                    ((&hn[0..6] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xam_")
                                                                                                                                                                                                                                                ) ||
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        (hn.len() >= 7) &&
                                                                                                                                                                                                                                                        ((&hn[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa-std-")
                                                                                                                                                                                                                                                    ) ||
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        (hn.len() >= 8) &&
                                                                                                                                                                                                                                                        ((&hn[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa-pvec-")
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
    )
}

/// Parse and validate a `defmacro` parameter list (fixed params plus optional dotted or `&rest` tail), rejecting duplicates/reserved names.
pub fn xa_umac_parse_params_loop(ps: Val, seen: Val, fixed: Val, mname: Val) -> Val {
    if ps.is_none() {
        cons(reverse(fixed), None)
    } else if symbolp(ps) {
        let pn = string_downcase(ps.to_string());
        if ((pn == "nil") ||
            (pn == "t") ||
            (pn == "&rest") ||
            al_truthy(&(xa_umac_xam_pfx_p(pn))) ||
            al_truthy(&(xa_chk_bad_bind_p(pn, None)))) {
            panic!("{}", concat("Invalid defmacro rest parameter in ", mname));
        } else if (!((xa_avl_get(pn, seen)).is_none())) {
            panic!("{}", concat("Duplicate defmacro parameter ", concat(pn, concat(" in ", mname))));
        } else {
            cons(reverse(fixed), ps)
        }
    } else if pairp(ps) {
        let p = head(ps);
        let tl = tail(ps);
        if (symbolp(p).is_none() || p.is_none() || al_eq(p, true)) {
            panic!("{}", concat("Invalid defmacro parameter in ", mname));
        } else {
            let pn = string_downcase(p.to_string());
            if (pn == "&rest") {
                if (pairp(tl).is_none() ||
                    (!tail(tl).is_none()) ||
                    symbolp(head(tl)).is_none() ||
                    head(tl).is_none() ||
                    al_eq(head(tl), true)) {
                    panic!("{}", concat("Malformed &rest parameter in defmacro ", mname));
                } else {
                    let rn = string_downcase(head(tl).to_string());
                    if ((rn == "&rest") ||
                        al_truthy(&(xa_umac_xam_pfx_p(rn))) ||
                        al_truthy(&(xa_chk_bad_bind_p(rn, None)))) {
                        panic!("{}", concat("Invalid &rest parameter name in defmacro ", mname));
                    } else if (!((xa_avl_get(rn, seen)).is_none())) {
                        panic!("{}", concat("Duplicate defmacro parameter ", concat(rn, concat(" in ", mname))));
                    } else {
                        cons(reverse(fixed), head(tl))
                    }
                }
            } else if (al_truthy(&(xa_umac_xam_pfx_p(pn))) || al_truthy(&(xa_chk_bad_bind_p(pn, None)))) {
                panic!("{}", concat("Invalid defmacro parameter ", concat(pn, concat(" in ", mname))));
            } else if (!((xa_avl_get(pn, seen)).is_none())) {
                panic!("{}", concat("Duplicate defmacro parameter ", concat(pn, concat(" in ", mname))));
            } else {
                xa_umac_parse_params_loop(tl, xa_avl_put(pn, true, seen), cons(p, fixed), mname)
            }
        }
    } else {
        panic!("{}", concat("Malformed parameter list in defmacro ", mname));
    }
}

/// Detect an auto-gensym symbol ending with `#` (e.g., `tmp#`) inside a macro quasiquote and return its stem.
pub fn xa_umac_gs_prefix(s: Val) -> Val {
    if symbolp(s).is_none() {
        None
    } else {
        let st = s.to_string();
        let n = st.len();
        if ((n >= 2) && (al_at(st, (n - 1)) == 35)) {
            (&st[0..(n - 1)] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            None
        }
    }
}

/// Element-by-element auto-gensym/unquote rewriter for `__xa_vec_lit` inside quasiquote templates.
pub fn xa_umac_rw_gs_vec(xs: Val, depth: Val, kstk: Val) -> Val {
    if pairp(xs).is_none() {
        xa_umac_rw_gs_cont(xs, kstk)
    } else {
        xa_umac_rw_gs_eval(head(xs), true, depth, cons(vec![4, tail(xs), depth], kstk))
    }
}

/// CPS-style rewriter lowering `foo#` auto-gensyms in quasiquotes to `,(__xam_mg __xam_mid 'foo')` and wrapping splices in `__xam_spl`.
pub fn xa_umac_rw_gs_eval(expr: Val, qqmode: Val, depth: Val, kstk: Val) -> Val {
    if pairp(expr).is_none() {
        if (al_truthy(&(qqmode)) && (depth == 0)) {
            let pfx = xa_umac_gs_prefix(expr);
            if pfx.is_none() {
                xa_umac_rw_gs_cont(expr, kstk)
            } else {
                xa_umac_rw_gs_cont(vec![sym("unquote"), vec![sym("__xam_mg"), sym("__xam_mid"), pfx]], kstk)
            }
        } else {
            xa_umac_rw_gs_cont(expr, kstk)
        }
    } else if al_truthy(&(qqmode)) {
        let hd = head(expr);
        let tl = tail(expr);
        if (symbolp(hd) && (string_downcase(hd.to_string()) == "__xa_vec_lit")) {
            xa_umac_rw_gs_vec(tl, depth, cons(vec![1, hd], kstk))
        } else if (symbolp(hd) &&
            ((string_downcase(hd.to_string()) == "unquote") ||
                (string_downcase(hd.to_string()) == "unquote-splicing")) &&
            pairp(tl) &&
            tail(tl).is_none()) {
            if (depth == 0) {
                xa_umac_rw_gs_eval(head(tl), None, 0, cons(vec![(if (string_downcase(hd.to_string()) == "unquote-splicing") { 3 } else { 2 }), hd], kstk))
            } else {
                xa_umac_rw_gs_eval(head(tl), true, (depth - 1), cons(vec![2, hd], kstk))
            }
        } else if (symbolp(hd) &&
            (string_downcase(hd.to_string()) == "quasiquote") &&
            pairp(tl) &&
            tail(tl).is_none()) {
            xa_umac_rw_gs_eval(head(tl), true, (depth + 1), cons(vec![2, hd], kstk))
        } else {
            xa_umac_rw_gs_eval(hd, true, depth, cons(vec![0, tl, true, depth], kstk))
        }
    } else {
        let hd = head(expr);
        let tl = tail(expr);
        if (symbolp(hd) &&
            ((string_downcase(hd.to_string()) == "quote") ||
                (string_downcase(hd.to_string()) == "__xa_vec_lit"))) {
            xa_umac_rw_gs_cont(expr, kstk)
        } else if (symbolp(hd) &&
            (string_downcase(hd.to_string()) == "quasiquote") &&
            pairp(tl) &&
            tail(tl).is_none()) {
            xa_umac_rw_gs_eval(head(tl), true, 0, cons(vec![2, hd], kstk))
        } else {
            xa_umac_rw_gs_eval(hd, None, 0, cons(vec![0, tl, None, 0], kstk))
        }
    }
}

/// Continuation dispatcher for the CPS auto-gensym/unquote-splicing macro body rewriter.
pub fn xa_umac_rw_gs_cont(val: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 0) {
            xa_umac_rw_gs_eval(nth(1, fr), nth(2, fr), nth(3, fr), cons(vec![1, val], rem))
        } else if (kind == 1) {
            xa_umac_rw_gs_cont(cons(nth(1, fr), val), rem)
        } else if (kind == 3) {
            xa_umac_rw_gs_cont(vec![nth(1, fr), vec![sym("__xam_spl"), val]], rem)
        } else if (kind == 4) {
            xa_umac_rw_gs_vec(nth(1, fr), nth(2, fr), cons(vec![1, val], rem))
        } else {
            xa_umac_rw_gs_cont(vec![nth(1, fr), val], rem)
        }
    }
}

/// Parse the numeric expansion id out of a `__mg_<id>_<pfx>` gensym symbol name (returning `-1` on mismatch).
pub fn xa_umac_parse_mg_id_loop(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        -1
    } else {
        let c = al_at(s, i);
        if (c == 95) {
            if (i > 5) {
                acc
            } else {
                -1
            }
        } else if ((c >= 48) && (c <= 57)) {
            xa_umac_parse_mg_id_loop(s, (i + 1), n, ((acc * 10) + (c - 48)))
        } else {
            -1
        }
    }
}

/// Check one symbol atom for a `__mg_<id>_*` id, updating `best` (generic `>` handles bignum ids safely).
// local
fn xa_umac_max_mg_sym(x: Val, best: Val) -> Val {
    let raw = x.to_string();
    let n = raw.len();
    if ((n > 6) && (al_at(raw, 0) == 95) && (al_at(raw, 1) == 95)) {
        let s = string_downcase(raw);
        if al_truthy(&(string_eq_at(s, 0, "__mg_"))) {
            let v = xa_umac_parse_mg_id_loop(s, 5, n, 0);
            if (v > best) {
                v
            } else {
                best
            }
        } else {
            best
        }
    } else {
        best
    }
}

/// Zero-alloc cdr-spine walker finding the highest `__mg_<id>_*` gensym id without consing two stack frames per pair.
// local
fn xa_umac_max_mg_spine(x: Val, rem: Val, best: Val) -> Val {
    if pairp(x) {
        let a = head(x);
        if pairp(a) {
            xa_umac_max_mg_spine(a, cons(tail(x), rem), best)
        } else if symbolp(a) {
            xa_umac_max_mg_spine(tail(x), rem, xa_umac_max_mg_sym(a, best))
        } else if vecp(a) {
            xa_umac_max_mg_spine(tail(x), xa_umac_push_vec(a, 0, a.len(), rem), best)
        } else {
            xa_umac_max_mg_spine(tail(x), rem, best)
        }
    } else if symbolp(x) {
        xa_umac_max_mg_loop(rem, xa_umac_max_mg_sym(x, best))
    } else if vecp(x) {
        xa_umac_max_mg_loop(xa_umac_push_vec(x, 0, x.len(), rem), best)
    } else {
        xa_umac_max_mg_loop(rem, best)
    }
}

/// Find the highest numeric `__mg_<id>_*` gensym id already present in user source so fresh gensyms never collide.
pub fn xa_umac_max_mg_loop(stk: Val, best: Val) -> Val {
    if stk.is_none() {
        best
    } else {
        xa_umac_max_mg_spine(head(stk), tail(stk), best)
    }
}

/// Collect unique `__mg_<id>_*` symbol names across an AST so cross-wave/batch hygiene checks detect derived collisions.
pub fn xa_umac_mg_uniq_loop(stk: Val, seen: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            let raw = x.to_string();
            let n = raw.len();
            if ((n > 6) && (al_at(raw, 0) == 95) && (al_at(raw, 1) == 95)) {
                let s = string_downcase(raw);
                let v = if ((&s[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__mg_") {
                    xa_umac_parse_mg_id_loop(s, 5, n, 0)
                } else {
                    -1
                };
                if ((v >= 0) && (xa_sb_has_p(s, seen)).is_none()) {
                    xa_umac_mg_uniq_loop(rem, xa_avl_put(s, true, seen), cons(s, acc))
                } else {
                    xa_umac_mg_uniq_loop(rem, seen, acc)
                }
            } else {
                xa_umac_mg_uniq_loop(rem, seen, acc)
            }
        } else if pairp(x) {
            xa_umac_mg_uniq_loop(cons(head(x), cons(tail(x), rem)), seen, acc)
        } else if vecp(x) {
            xa_umac_mg_uniq_loop(xa_umac_push_vec(x, 0, x.len(), rem), seen, acc)
        } else {
            xa_umac_mg_uniq_loop(rem, seen, acc)
        }
    }
}

/// Insert a list of string keys into an AVL set for deduplicating gensym seed lists across batches.
pub fn xa_umac_list_to_avl(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_umac_list_to_avl(tail(xs), xa_avl_put(head(xs), true, acc))
    }
}

/// Collect all literal `__mg_<id>_*` symbol names embedded inside a `defmacro` body so hygiene checks allow them.
pub fn xa_umac_mg_ids_loop(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            let raw = x.to_string();
            let n = raw.len();
            if ((n > 6) && (al_at(raw, 0) == 95) && (al_at(raw, 1) == 95)) {
                let s = string_downcase(raw);
                let v = if ((&s[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__mg_") {
                    xa_umac_parse_mg_id_loop(s, 5, n, 0)
                } else {
                    -1
                };
                xa_umac_mg_ids_loop(rem, (if (v >= 0) { cons(s, acc) } else { acc }))
            } else {
                xa_umac_mg_ids_loop(rem, acc)
            }
        } else if pairp(x) {
            xa_umac_mg_ids_loop(cons(head(x), cons(tail(x), rem)), acc)
        } else if vecp(x) {
            xa_umac_mg_ids_loop(xa_umac_push_vec(x, 0, x.len(), rem), acc)
        } else {
            xa_umac_mg_ids_loop(rem, acc)
        }
    }
}

/// Index generated `<struct>-<field>` and `<struct>-with-<field>` helper names back to their defining `struct` form (a
/// dotted field list stops the walk; `xa-mac-validate-fields` reports it after expansion).
pub fn xa_umac_add_struct_ops(sname: Val, fields: Val, f: Val, hmap: Val) -> Val {
    if (!pairp(fields)) {
        hmap
    } else {
        let fl = head(fields);
        let fn_ = string_downcase((if pairp(fl) { head(fl) } else { fl }).to_string());
        let __th_1 = hmap;
        let __th_2 = xa_avl_put(concat(sname, concat("-", fn_)), f, __th_1);
        let __th_3 = xa_avl_put(concat(sname, concat("-with-", fn_)), f, __th_2);
        xa_umac_add_struct_ops(sname, tail(fields), f, __th_3)
    }
}

/// Index generated ADT constructor variant names back to their defining `data` form.
pub fn xa_umac_add_data_ops(vars: Val, f: Val, hmap: Val) -> Val {
    if vars.is_none() {
        hmap
    } else {
        let v = head(vars);
        let vn = string_downcase((if pairp(v) { head(v) } else { v }).to_string());
        let h1 = xa_avl_put(vn, f, hmap);
        xa_umac_add_data_ops(tail(vars), f, h1)
    }
}

/// Record a struct/data generated op name in `harity` as `-1` (idempotent on existing `-1`, nil on helper collision).
// local
fn xa_umac_fev_put_op(harity: Val, nm: Val) -> Val {
    if harity.is_none() {
        None
    } else if harity.contains_key(nm) {
        if (harity.get(nm) == -1) {
            harity
        } else {
            None
        }
    } else {
        map_put(harity, nm, -1)
    }
}

/// Collect lowercase symbol names of proper list `xs`, returning `(t . names)` or `nil` on non-symbol or dotted input.
// local
fn xa_umac_fev_sym_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(true, reverse(acc))
    } else if (pairp(xs) && symbolp(head(xs)) && (!head(xs).is_none())) {
        xa_umac_fev_sym_list(tail(xs), cons(string_downcase(head(xs).to_string()), acc))
    } else {
        None
    }
}

/// Record generated `<pfx>-<field>` (and `<pfx>-with-<field>` when `with-p`) op names from field list `fs` as `-1`.
// local
fn xa_umac_fev_add_fops(pfx: Val, fs: Val, with_p: Val, harity: Val) -> Val {
    if (harity.is_none() || fs.is_none()) {
        harity
    } else if (!pairp(fs)) {
        None
    } else {
        let fl = head(fs);
        let fsym = (if pairp(fl) { head(fl) } else { fl });
        if ((!symbolp(fsym)) || fsym.is_none()) {
            None
        } else {
            let fn_ = string_downcase(fsym.to_string());
            let h1 = xa_umac_fev_put_op(harity, concat(pfx, concat("-", fn_)));
            xa_umac_fev_add_fops(pfx, tail(fs), with_p, if al_truthy(&(with_p)) {
                xa_umac_fev_put_op(h1, concat(pfx, concat("-with-", fn_)))
            } else {
                h1
            })
        }
    }
}

/// Record generated `<variant>`, `<variant>-p`, and `<variant>-<field>` op names for ADT variants `vs` as `-1`.
// local
fn xa_umac_fev_add_dvars(vs: Val, harity: Val) -> Val {
    if (harity.is_none() || vs.is_none()) {
        harity
    } else if (!pairp(vs)) {
        None
    } else {
        let v = head(vs);
        let vsym = (if pairp(v) { head(v) } else { v });
        if ((!symbolp(vsym)) || vsym.is_none()) {
            None
        } else {
            let vn = string_downcase(vsym.to_string());
            let h1 = xa_umac_fev_put_op(xa_umac_fev_put_op(harity, vn), concat(vn, "-p"));
            xa_umac_fev_add_dvars(tail(vs), (if pairp(v) { xa_umac_fev_add_fops(vn, tail(v), None, h1) } else { h1 }))
        }
    }
}

/// Record generated op names of a `struct`/`defstruct`/`data`/`type` helper declaration into `harity` as `-1`,
/// ensuring direct host macro evaluation fails closed to the sandbox whenever a macro calls or shadows them.
pub fn xa_umac_fev_add_tdecl(hhd: Val, hf: Val, harity: Val) -> Val {
    if (hhd == "type") {
        harity
    } else if (!(pairp(tail(hf)) && al_truthy(&(xa_proper_list_p(hf))))) {
        None
    } else {
        let hdr = nth(1, hf);
        let tsym = (if pairp(hdr) { head(hdr) } else { hdr });
        if ((!symbolp(tsym)) || tsym.is_none()) {
            None
        } else {
            let tn = string_downcase(tsym.to_string());
            if (hhd == "data") {
                if pairp(tail(tail(hf))) {
                    xa_umac_fev_add_dvars(tail(tail(hf)), xa_umac_fev_put_op(harity, concat(tn, "-p")))
                } else {
                    None
                }
            } else {
                let tps = (if pairp(hdr) { xa_umac_fev_sym_list(tail(hdr), None) } else { cons(true, None) });
                if tps.is_none() {
                    None
                } else {
                    let fs = xa_mac_struct_fields_in_with(hf, None, xa_str_list_to_avl(tail(tps), None));
                    let mp = xa_split_mod_prefix(tn);
                    let mknm = concat(head(mp), concat("make-", tail(mp)));
                    let h1 = xa_umac_fev_put_op(xa_umac_fev_put_op(harity, mknm), concat(tn, "-p"));
                    xa_umac_fev_add_fops(tn, fs, true, h1)
                }
            }
        }
    }
}

/// Index pure top-level `def`/`struct`/`data` definitions into value and type maps so macro waves pull only needed helpers.
pub fn xa_umac_index_helpers_in(forms: Val, vmap: Val, tmap: Val, allow_pre: Val) -> Val {
    if forms.is_none() {
        cons(vmap, tmap)
    } else {
        let f = head(forms);
        if (pairp(f) && al_truthy(&(xa_proper_list_p(f))) && symbolp(head(f)) && pairp(tail(f))) {
            let hn = string_downcase(head(f).to_string());
            if (((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) &&
                (xa_list_len(f) >= 4) &&
                (!((xa_def_hdr_name(nth(1, f))).is_none()))) {
                let sig = xa_split_defun_sig(tail(tail(tail(f))));
                let nm = string_downcase((xa_def_hdr_name(nth(1, f))).to_string());
                if (al_truthy(&(nth(2, sig))) || al_truthy(&(xa_umac_xam_bad_p(nm, allow_pre)))) {
                    xa_umac_index_helpers_in(tail(forms), vmap, tmap, allow_pre)
                } else {
                    xa_umac_index_helpers_in(tail(forms), xa_avl_put(nm, f, vmap), tmap, allow_pre)
                }
            } else if ((hn == "type") &&
                (xa_list_len(f) == 3) &&
                (symbolp(nth(1, f)) || (pairp(nth(1, f)) && symbolp(head(nth(1, f)))))) {
                let hinfo = xa_parse_type_hdr(nth(1, f), "Type error");
                let tn = nth(0, hinfo);
                if al_truthy(&(xa_umac_xam_bad_p(tn, allow_pre))) {
                    xa_umac_index_helpers_in(tail(forms), vmap, tmap, allow_pre)
                } else {
                    xa_umac_index_helpers_in(tail(forms), vmap, xa_avl_put(tn, f, tmap), allow_pre)
                }
            } else if (((hn == "struct") || (hn == "defstruct")) &&
                (symbolp(nth(1, f)) || (pairp(nth(1, f)) && symbolp(head(nth(1, f)))))) {
                let hinfo = xa_parse_type_hdr(nth(1, f), "Struct error");
                let sn = nth(0, hinfo);
                if al_truthy(&(xa_umac_xam_bad_p(sn, allow_pre))) {
                    xa_umac_index_helpers_in(tail(forms), vmap, tmap, allow_pre)
                } else {
                    let tpset = xa_str_list_to_avl(nth(2, hinfo), None);
                    let fields = xa_mac_struct_fields_in_with(f, None, tpset);
                    let mp = xa_split_mod_prefix(sn);
                    let mknm = concat(head(mp), concat("make-", tail(mp)));
                    let v1 = xa_avl_put(mknm, f, xa_avl_put(concat(sn, "-p"), f, vmap));
                    let v2 = xa_umac_add_struct_ops(sn, fields, f, v1);
                    let t1 = xa_avl_put(sn, f, tmap);
                    xa_umac_index_helpers_in(tail(forms), v2, t1, allow_pre)
                }
            } else if ((hn == "data") &&
                (xa_list_len(f) >= 3) &&
                (symbolp(nth(1, f)) || (pairp(nth(1, f)) && symbolp(head(nth(1, f)))))) {
                let hinfo = xa_parse_type_hdr(nth(1, f), "Data error");
                let tn = nth(0, hinfo);
                if al_truthy(&(xa_umac_xam_bad_p(tn, allow_pre))) {
                    xa_umac_index_helpers_in(tail(forms), vmap, tmap, allow_pre)
                } else {
                    let v1 = xa_avl_put(concat(tn, "-p"), f, vmap);
                    let v2 = xa_umac_add_data_ops(tail(tail(f)), f, v1);
                    let t1 = xa_avl_put(tn, f, tmap);
                    xa_umac_index_helpers_in(tail(forms), v2, t1, allow_pre)
                }
            } else {
                xa_umac_index_helpers_in(tail(forms), vmap, tmap, allow_pre)
            }
        } else {
            xa_umac_index_helpers_in(tail(forms), vmap, tmap, allow_pre)
        }
    }
}

/// Add one parameter or binding symbol (ignoring `&rest`) into a lexical-shadowing AVL set for macro dependency analysis.
pub fn xa_umac_bind_one_avl(p: Val, lex: Val) -> Val {
    let s = (if pairp(p) { head(p) } else { p });
    if (symbolp(s) && (!s.is_none())) {
        let sn = string_downcase(s.to_string());
        if (sn == "&rest") {
            lex
        } else {
            xa_avl_put(sn, true, lex)
        }
    } else {
        lex
    }
}

/// Add all parameters from a proper or dotted parameter list into a lexical-shadowing AVL set.
pub fn xa_umac_bind_ps_avl(ps: Val, lex: Val) -> Val {
    if ps.is_none() {
        lex
    } else if pairp(ps) {
        xa_umac_bind_ps_avl(tail(ps), xa_umac_bind_one_avl(head(ps), lex))
    } else {
        xa_umac_bind_one_avl(ps, lex)
    }
}

/// Extract pattern-bound variable names (excluding `_`/`nil`/`t`, handling `record` puns/defaults and `(: p T)`)
/// from `match`/`recv-match`/`if-match`/`when-match` patterns into a shadowing AVL set.
pub fn xa_umac_pat_lex_avl(stk: Val, lex: Val) -> Val {
    xa_mod_pat_bind_loop(stk, lex)
}

/// Shadowing set of one clause pattern: a bare top-level `else` catch-all binds nothing (matching
/// `xa-mac-norm-top-else`); any other pattern contributes every variable it binds, nested `else` included.
pub fn xa_umac_clause_pat_lex_avl(pat: Val, lex: Val) -> Val {
    if (symbolp(pat) && (!pat.is_none()) && (string_downcase(pat.to_string()) == "else")) {
        lex
    } else {
        xa_umac_pat_lex_avl(vec![pat], lex)
    }
}

/// Push a proper or dotted list of expressions paired with a lexical-shadowing set onto the symbol-scanner worklist.
pub fn xa_umac_push_lex_list(xs: Val, lex: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else if pairp(xs) {
        xa_umac_push_lex_list(tail(xs), lex, cons(cons(head(xs), lex), stk))
    } else {
        cons(cons(xs, lex), stk)
    }
}

/// Walk a `quasiquote` template tracking nesting depth and queue only evaluated `unquote`/`unquote-splicing` expressions.
pub fn xa_umac_push_qq_unq(stk: Val, lex: Val, out: Val) -> Val {
    if stk.is_none() {
        out
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let e = head(it);
        let d = tail(it);
        if pairp(e).is_none() {
            xa_umac_push_qq_unq(rem, lex, out)
        } else {
            let hd = head(e);
            let tl = tail(e);
            if (symbolp(hd) && (string_downcase(hd.to_string()) == "__xa_vec_lit")) {
                xa_umac_push_qq_unq(xa_chk_push_qq_list(tl, d, rem), lex, out)
            } else if (symbolp(hd) &&
                ((string_downcase(hd.to_string()) == "unquote") ||
                    (string_downcase(hd.to_string()) == "unquote-splicing")) &&
                pairp(tl) &&
                tail(tl).is_none()) {
                if (d == 0) {
                    xa_umac_push_qq_unq(rem, lex, cons(cons(head(tl), lex), out))
                } else {
                    xa_umac_push_qq_unq(cons(cons(head(tl), (d - 1)), rem), lex, out)
                }
            } else if (symbolp(hd) &&
                (string_downcase(hd.to_string()) == "quasiquote") &&
                pairp(tl) &&
                tail(tl).is_none()) {
                xa_umac_push_qq_unq(cons(cons(head(tl), (d + 1)), rem), lex, out)
            } else {
                xa_umac_push_qq_unq(cons(cons(hd, d), cons(cons(tl, d), rem)), lex, out)
            }
        }
    }
}

/// Queue `let`/`let*`/`par-let` binding RHSs with appropriate shadowing and return the extended body lexical set.
pub fn xa_umac_scan_let_bnds(bnds: Val, lex: Val, blex: Val, is_st: Val, stk: Val) -> Val {
    if pairp(bnds).is_none() {
        cons(stk, blex)
    } else {
        let b = head(bnds);
        if (pairp(b) && pairp(tail(b)) && tail(tail(b)).is_none()) {
            let s1 = cons(cons(nth(1, b), (if al_truthy(&(is_st)) { blex } else { lex })), stk);
            let nb = xa_umac_bind_one_avl(head(b), blex);
            xa_umac_scan_let_bnds(tail(bnds), lex, nb, is_st, s1)
        } else {
            let nb = (if pairp(b) { xa_umac_bind_one_avl(head(b), blex) } else { xa_umac_bind_one_avl(b, blex) });
            xa_umac_scan_let_bnds(tail(bnds), lex, nb, is_st, stk)
        }
    }
}

/// Queue all `case` clause bodies (skipping datum heads) for macro-helper reachability scanning.
pub fn xa_umac_scan_case_cls(cls: Val, lex: Val, stk: Val) -> Val {
    if pairp(cls).is_none() {
        stk
    } else {
        let cl = head(cls);
        if pairp(cl) {
            xa_umac_scan_case_cls(tail(cls), lex, xa_umac_push_lex_list(tail(cl), lex, stk))
        } else {
            xa_umac_scan_case_cls(tail(cls), lex, stk)
        }
    }
}

/// Queue non-builtin constructor heads appearing inside `match` patterns so their defining `data`/`struct` forms are pulled in.
pub fn xa_umac_push_pat_ctors(pstk: Val, lex: Val, stk: Val) -> Val {
    if pstk.is_none() {
        stk
    } else {
        let p = head(pstk);
        let rem = tail(pstk);
        if pairp(p).is_none() {
            xa_umac_push_pat_ctors(rem, lex, stk)
        } else {
            let hd = head(p);
            if symbolp(hd).is_none() {
                xa_umac_push_pat_ctors(rem, lex, stk)
            } else {
                let hn = string_downcase(hd.to_string());
                if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                    xa_umac_push_pat_ctors(rem, lex, stk)
                } else if ((hn == "or") ||
                    (hn == "cons") ||
                    (hn == "list") ||
                    (hn == "vec") ||
                    (hn == "and") ||
                    (hn == "as")) {
                    xa_umac_push_pat_ctors(xa_mod_push_any(tail(p), rem), lex, stk)
                } else {
                    xa_umac_push_pat_ctors(xa_mod_push_any(tail(p), rem), lex, cons(cons(hd, lex), stk))
                }
            }
        }
    }
}

/// Queue `match`/`recv-match` clause patterns, `:after` timeouts, and bodies with pattern-bound variables shadowed.
pub fn xa_umac_scan_match_cls(cls: Val, isrecv: Val, lex: Val, stk: Val) -> Val {
    if pairp(cls).is_none() {
        stk
    } else {
        let cl = head(cls);
        if pairp(cl).is_none() {
            xa_umac_scan_match_cls(tail(cls), isrecv, lex, stk)
        } else {
            let pat = head(cl);
            let crem = tail(cl);
            if (al_truthy(&(isrecv)) &&
                pairp(pat) &&
                symbolp(head(pat)) &&
                (string_downcase(head(pat).to_string()) == ":after") &&
                pairp(tail(pat))) {
                xa_umac_scan_match_cls(tail(cls), isrecv, lex, cons(cons(nth(1, pat), lex), xa_umac_push_lex_list(crem, lex, stk)))
            } else {
                let nlex = xa_umac_clause_pat_lex_avl(pat, lex);
                let __th_1 = xa_umac_push_lex_list(xa_mpat_dflt_exprs(pat), lex, xa_umac_push_lex_list(crem, nlex, stk));
                let __th_2 = xa_umac_push_pat_ctors(vec![pat], lex, __th_1);
                xa_umac_scan_match_cls(tail(cls), isrecv, lex, __th_2)
            }
        }
    }
}

/// Queue `if-some`/`when-some` sequential initializers, then/body forms under new binders, and optional else under `lex`.
// local
fn xa_umac_scan_some(hn: Val, args: Val, lex: Val, rem: Val) -> Val {
    let spec = head(args);
    let bs = (if (pairp(spec) && symbolp(head(spec))) { vec![spec] } else { spec });
    let pr = xa_umac_scan_let_bnds(bs, lex, lex, true, rem);
    let rest = tail(args);
    if (hn == "if-some") {
        let s1 = if (pairp(rest) && pairp(tail(rest))) {
            cons(cons(nth(1, rest), lex), head(pr))
        } else {
            head(pr)
        };
        if pairp(rest) {
            cons(cons(head(rest), tail(pr)), s1)
        } else {
            s1
        }
    } else {
        xa_umac_push_lex_list(rest, tail(pr), head(pr))
    }
}

/// Queue `if-match`/`when-match` scrutinee, record defaults, pattern ctors, then/body under pattern binders, and optional else.
// local
fn xa_umac_scan_ifmatch(hn: Val, args: Val, lex: Val, rem: Val) -> Val {
    let pat = head(args);
    let scr = nth(1, args);
    let rest = tail(tail(args));
    let nlex = xa_mod_pat_bind_loop(vec![pat], lex);
    let s0 = if (hn == "if-match") {
        {
            let s1 = (if (pairp(rest) && pairp(tail(rest))) { cons(cons(nth(1, rest), lex), rem) } else { rem });
            if pairp(rest) {
                cons(cons(head(rest), nlex), s1)
            } else {
                s1
            }
        }
    } else {
        xa_umac_push_lex_list(rest, nlex, rem)
    };
    cons(
        cons(scr, lex),
        xa_umac_push_pat_ctors(vec![pat], lex, xa_umac_push_lex_list(xa_mpat_dflt_exprs(pat), lex, s0))
    )
}

/// Collect free symbols referenced in evaluated positions (respecting quotes, quasiquotes, `let`, `lambda`, `match`) for helper reachability.
pub fn xa_umac_scan_eval_syms(stk: Val, out: Val) -> Val {
    if stk.is_none() {
        out
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let e = head(it);
        let lex = tail(it);
        if symbolp(e) {
            let sn = string_downcase(e.to_string());
            if (!((xa_avl_get(sn, lex)).is_none())) {
                xa_umac_scan_eval_syms(rem, out)
            } else {
                xa_umac_scan_eval_syms(rem, cons(sn, out))
            }
        } else if pairp(e).is_none() {
            xa_umac_scan_eval_syms(rem, out)
        } else if symbolp(head(e)).is_none() {
            xa_umac_scan_eval_syms(xa_umac_push_lex_list(e, lex, rem), out)
        } else {
            let hd = head(e);
            let args = tail(e);
            let hn = string_downcase(head(e).to_string());
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                xa_umac_scan_eval_syms(rem, out)
            } else if ((hn == "quasiquote") && pairp(args) && tail(args).is_none()) {
                xa_umac_scan_eval_syms(xa_umac_push_qq_unq(vec![cons(head(args), 0)], lex, rem), out)
            } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) && pairp(args)) {
                let pr = xa_umac_scan_let_bnds(head(args), lex, lex, (hn == "let*"), rem);
                xa_umac_scan_eval_syms(xa_umac_push_lex_list(tail(args), tail(pr), head(pr)), out)
            } else if (((hn == "mv-let") || (hn == "bind")) && pairp(args) && pairp(tail(args))) {
                let nlex = xa_umac_bind_ps_avl(head(args), lex);
                xa_umac_scan_eval_syms(cons(cons(nth(1, args), lex), xa_umac_push_lex_list(tail(tail(args)), nlex, rem)), out)
            } else if ((hn == "lambda") && pairp(args)) {
                let nlex = xa_umac_bind_ps_avl(head(args), lex);
                xa_umac_scan_eval_syms(xa_umac_push_lex_list(tail(args), nlex, rem), out)
            } else if ((hn == "case") && pairp(args)) {
                xa_umac_scan_eval_syms(cons(cons(head(args), lex), xa_umac_scan_case_cls(tail(args), lex, rem)), out)
            } else if ((hn == "match") && pairp(args)) {
                xa_umac_scan_eval_syms(cons(cons(head(args), lex), xa_umac_scan_match_cls(tail(args), None, lex, rem)), out)
            } else if (hn == "recv-match") {
                xa_umac_scan_eval_syms(xa_umac_scan_match_cls(args, true, lex, rem), out)
            } else if (al_truthy(&(xa_str_in(hn, "if-some", "when-some"))) && pairp(args)) {
                xa_umac_scan_eval_syms(xa_umac_scan_some(hn, args, lex, rem), out)
            } else if (al_truthy(&(xa_str_in(hn, "if-match", "when-match"))) && pairp(args) && pairp(tail(args))) {
                xa_umac_scan_eval_syms(xa_umac_scan_ifmatch(hn, args, lex, rem), out)
            } else {
                xa_umac_scan_eval_syms(cons(cons(hd, lex), xa_umac_push_lex_list(args, lex, rem)), out)
            }
        }
    }
}

/// Collect all symbols appearing anywhere (including inside quotes/types/vectors) in an AST subtree.
pub fn xa_umac_all_syms_loop(stk: Val, out: Val) -> Val {
    if stk.is_none() {
        out
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if symbolp(e) {
            xa_umac_all_syms_loop(rem, cons(string_downcase(e.to_string()), out))
        } else if pairp(e) {
            xa_umac_all_syms_loop(cons(head(e), cons(tail(e), rem)), out)
        } else if vecp(e) {
            xa_umac_all_syms_loop(xa_umac_push_vec(e, 0, e.len(), rem), out)
        } else {
            xa_umac_all_syms_loop(rem, out)
        }
    }
}

/// Tag symbol names with `t` (type-namespace lookup) for the macro helper reachability worklist.
pub fn xa_umac_tag_type_syms(syms: Val, acc: Val) -> Val {
    if syms.is_none() {
        acc
    } else {
        xa_umac_tag_type_syms(tail(syms), cons(cons(true, head(syms)), acc))
    }
}

/// Tag symbol names with `nil` (value-namespace lookup) for the macro helper reachability worklist.
pub fn xa_umac_tag_val_syms(syms: Val, acc: Val) -> Val {
    if syms.is_none() {
        acc
    } else {
        xa_umac_tag_val_syms(tail(syms), cons(cons(None, head(syms)), acc))
    }
}

/// Collect type-namespace symbols referenced in a `struct` definition's field annotations.
pub fn xa_umac_struct_field_type_syms(fields: Val, acc: Val) -> Val {
    if pairp(fields).is_none() {
        acc
    } else {
        let fl = head(fields);
        if (pairp(fl) && pairp(tail(fl))) {
            xa_umac_struct_field_type_syms(tail(fields), xa_umac_tag_type_syms(xa_umac_all_syms_loop(vec![nth(1, fl)], None), acc))
        } else {
            xa_umac_struct_field_type_syms(tail(fields), acc)
        }
    }
}

/// Collect type-namespace symbols referenced in a `data` ADT's variant field annotations.
pub fn xa_umac_data_var_type_syms(vars: Val, acc: Val) -> Val {
    if pairp(vars).is_none() {
        acc
    } else {
        let v = head(vars);
        if (pairp(v) && pairp(tail(v))) {
            xa_umac_data_var_type_syms(tail(vars), xa_umac_struct_field_type_syms(tail(v), acc))
        } else {
            xa_umac_data_var_type_syms(tail(vars), acc)
        }
    }
}

/// Collect type-namespace symbols referenced in a function's parameter type annotations.
pub fn xa_umac_param_type_syms(ps: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        acc
    } else {
        let p = head(ps);
        if (pairp(p) && pairp(tail(p))) {
            xa_umac_param_type_syms(tail(ps), xa_umac_tag_type_syms(xa_umac_all_syms_loop(vec![nth(1, p)], None), acc))
        } else {
            xa_umac_param_type_syms(tail(ps), acc)
        }
    }
}

/// Queue parameter refinement-predicate expressions so helpers they invoke are pulled into the macro sandbox.
pub fn xa_umac_param_ref_evals(ps: Val, lex: Val, stk: Val) -> Val {
    if pairp(ps).is_none() {
        stk
    } else {
        let p = head(ps);
        if (pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) {
            xa_umac_param_ref_evals(tail(ps), lex, cons(cons(nth(2, p), lex), stk))
        } else {
            xa_umac_param_ref_evals(tail(ps), lex, stk)
        }
    }
}

/// Check whether a return type annotation carries a refinement predicate.
pub fn xa_umac_ret_ref_p(rt: Val) -> Val {
    (!((tail(xa_split_ret_refinement_in(rt, None, None))).is_none()))
}

/// Collect type-namespace symbols referenced inside a return-type annotation.
pub fn xa_umac_ret_type_syms(rt: Val, acc: Val) -> Val {
    xa_umac_tag_type_syms(xa_umac_all_syms_loop(vec![rt], None), acc)
}

/// Queue a return-type refinement predicate (with `result` shadowed) for macro helper reachability.
pub fn xa_umac_ret_ref_evals(rt: Val, lex: Val, stk: Val) -> Val {
    if al_truthy(&(xa_umac_ret_ref_p(rt))) {
        cons(cons(nth(1, rt), xa_avl_put("result", true, lex)), stk)
    } else {
        stk
    }
}

/// Filter symbols down to ADT constructors so `data` definitions referenced in macro/helper bodies are pulled in.
pub fn xa_umac_filter_data_syms(syms: Val, vmap: Val, acc: Val) -> Val {
    if syms.is_none() {
        acc
    } else {
        let nm = head(syms);
        let hit = xa_avl_get(nm, vmap);
        if ((!hit.is_none()) &&
            pairp(tail(hit)) &&
            symbolp(head(tail(hit))) &&
            (string_downcase(head(tail(hit)).to_string()) == "data")) {
            xa_umac_filter_data_syms(tail(syms), vmap, cons(cons(None, nm), acc))
        } else {
            xa_umac_filter_data_syms(tail(syms), vmap, acc)
        }
    }
}

/// Gather type-annotation, refinement-predicate, and ADT-constructor dependencies of a reachable macro helper form.
pub fn xa_umac_helper_extra_syms(hf: Val, vmap: Val) -> Val {
    let hhd = string_downcase(head(hf).to_string());
    if ((hhd == "struct") || (hhd == "defstruct")) {
        xa_umac_struct_field_type_syms(tail(tail(hf)), None)
    } else if (hhd == "data") {
        xa_umac_data_var_type_syms(tail(tail(hf)), None)
    } else if (hhd == "type") {
        xa_umac_tag_type_syms(xa_umac_all_syms_loop(vec![nth(2, hf)], None), None)
    } else if ((hhd == "def") || (hhd == "defun") || (hhd == "def-") || (hhd == "defun-local")) {
        let sig = xa_split_defun_sig(tail(tail(tail(hf))));
        let hlex = xa_umac_bind_ps_avl(nth(2, hf), None);
        let ts1 = xa_umac_param_type_syms(nth(2, hf), None);
        let ts2 = (if al_truthy(&(head(sig))) { xa_umac_ret_type_syms(nth(1, sig), ts1) } else { ts1 });
        let rstk0 = xa_umac_param_ref_evals(nth(2, hf), hlex, None);
        let rstk = (if al_truthy(&(head(sig))) { xa_umac_ret_ref_evals(nth(1, sig), hlex, rstk0) } else { rstk0 });
        let rsyms = xa_umac_tag_val_syms(xa_umac_scan_eval_syms(rstk, None), ts2);
        let hbody = nth(4, sig);
        xa_umac_filter_data_syms(xa_umac_all_syms_loop(vec![hbody], None), vmap, rsyms)
    } else {
        None
    }
}

/// Transitive reachability closure finding all pure `def`/`struct`/`data` helpers needed by a macro (failing if it depends on an unexpanded macro).
pub fn xa_umac_reach_loop(todo: Val, vmap: Val, tmap: Val, all_mset: Val, vseen: Val, tseen: Val, forms_acc: Val) -> Val {
    if todo.is_none() {
        cons(true, forms_acc)
    } else {
        let it = head(todo);
        let is_treq = head(it);
        let nm = tail(it);
        let rem = tail(todo);
        if al_truthy(&(is_treq)) {
            if (!((xa_avl_get(nm, tseen)).is_none())) {
                xa_umac_reach_loop(rem, vmap, tmap, all_mset, vseen, tseen, forms_acc)
            } else {
                let hit = xa_avl_get(nm, tmap);
                if hit.is_none() {
                    xa_umac_reach_loop(rem, vmap, tmap, all_mset, vseen, xa_avl_put(nm, true, tseen), forms_acc)
                } else {
                    let hf = tail(hit);
                    let hnm0 = string_downcase((if pairp(nth(1, hf)) { head(nth(1, hf)) } else { nth(1, hf) }).to_string());
                    let already = (!((xa_avl_get(hnm0, tseen)).is_none()));
                    let tseen1 = xa_avl_put(nm, true, xa_avl_put(hnm0, true, tseen));
                    let facc1 = (if al_truthy(&(already)) { forms_acc } else { cons(hf, forms_acc) });
                    let hsyms = (if al_truthy(&(already)) { None } else { xa_umac_helper_extra_syms(hf, vmap) });
                    xa_umac_reach_loop(xa_rev_prepend(hsyms, rem), vmap, tmap, all_mset, vseen, tseen1, facc1)
                }
            }
        } else if (!((xa_avl_get(nm, all_mset)).is_none())) {
            cons(None, None)
        } else if (!((xa_avl_get(nm, vseen)).is_none())) {
            xa_umac_reach_loop(rem, vmap, tmap, all_mset, vseen, tseen, forms_acc)
        } else {
            let hit = xa_avl_get(nm, vmap);
            if hit.is_none() {
                xa_umac_reach_loop(rem, vmap, tmap, all_mset, xa_avl_put(nm, true, vseen), tseen, forms_acc)
            } else {
                let hf = tail(hit);
                let hhd = string_downcase(head(hf).to_string());
                let is_type = ((hhd == "struct") || ((hhd == "defstruct") || ((hhd == "data") || (hhd == "type"))));
                let hnm0 = string_downcase((if pairp(nth(1, hf)) { head(nth(1, hf)) } else { nth(1, hf) }).to_string());
                let vseen1 = if al_truthy(&(is_type)) {
                    xa_avl_put(nm, true, vseen)
                } else {
                    xa_avl_put(nm, true, xa_avl_put(hnm0, true, vseen))
                };
                let tseen1 = (if al_truthy(&(is_type)) { xa_avl_put(hnm0, true, tseen) } else { tseen });
                let already = if al_truthy(&(is_type)) {
                    (!((xa_avl_get(hnm0, tseen)).is_none()))
                } else {
                    (!((xa_avl_get(hnm0, vseen)).is_none()))
                };
                let facc1 = (if al_truthy(&(already)) { forms_acc } else { cons(hf, forms_acc) });
                let is_def = ((hhd == "def") || ((hhd == "defun") || ((hhd == "def-") || (hhd == "defun-local"))));
                let hbody = if (al_truthy(&(is_def)) && already.is_none()) {
                    nth(4, xa_split_defun_sig(tail(tail(tail(hf)))))
                } else {
                    None
                };
                let hlex = if (al_truthy(&(is_def)) && already.is_none()) {
                    xa_umac_bind_ps_avl(nth(2, hf), None)
                } else {
                    None
                };
                let hsyms0 = if al_truthy(&(already)) {
                    None
                } else {
                    xa_umac_tag_val_syms(xa_umac_scan_eval_syms(xa_umac_push_lex_list(hbody, hlex, None), None), None)
                };
                let hsyms1 = if (al_truthy(&(is_def)) && already.is_none()) {
                    xa_umac_filter_type_syms(xa_umac_all_syms_loop(vec![hbody], None), tmap, hsyms0)
                } else {
                    hsyms0
                };
                let hsyms = if al_truthy(&(already)) {
                    None
                } else {
                    xa_rev_prepend(xa_umac_helper_extra_syms(hf, vmap), hsyms1)
                };
                xa_umac_reach_loop(xa_rev_prepend(hsyms, rem), vmap, tmap, all_mset, vseen1, tseen1, facc1)
            }
        }
    }
}

/// Deduplicate reachable helper forms across multiple ready macros in the same expansion wave.
pub fn xa_umac_merge_helpers(hfs: Val, hseen: Val, acc: Val) -> Val {
    if hfs.is_none() {
        cons(hseen, acc)
    } else {
        let hf = head(hfs);
        let hhd = string_downcase(head(hf).to_string());
        let is_type = ((hhd == "struct") || ((hhd == "defstruct") || ((hhd == "data") || (hhd == "type"))));
        let hnm0 = string_downcase((if pairp(nth(1, hf)) { head(nth(1, hf)) } else { nth(1, hf) }).to_string());
        let vs = head(hseen);
        let ts = tail(hseen);
        if al_truthy(&(is_type)) {
            if (!((xa_avl_get(hnm0, ts)).is_none())) {
                xa_umac_merge_helpers(tail(hfs), hseen, acc)
            } else {
                xa_umac_merge_helpers(tail(hfs), cons(vs, xa_avl_put(hnm0, true, ts)), cons(hf, acc))
            }
        } else if (!((xa_avl_get(hnm0, vs)).is_none())) {
            xa_umac_merge_helpers(tail(hfs), hseen, acc)
        } else {
            xa_umac_merge_helpers(tail(hfs), cons(xa_avl_put(hnm0, true, vs), ts), cons(hf, acc))
        }
    }
}

/// Validate and collect all top-level `defmacro` definitions, rejecting reserved names, duplicates, capability annotations, and bad params.
pub fn xa_umac_collect_macros(forms: Val, mset: Val, macs: Val) -> Val {
    if forms.is_none() {
        cons(mset, reverse(macs))
    } else {
        let f = head(forms);
        if al_truthy(&(xa_umac_form_is_defmacro_p(f))) {
            if (xa_proper_list_p(f).is_none() || (xa_list_len(f) < 4) || (symbolp(nth(1, f))).is_none()) {
                panic!("{}", "Malformed defmacro: expected (defmacro name (params...) body...)");
            } else {
                let mnm = string_downcase((nth(1, f)).to_string());
                let body = tail(tail(tail(f)));
                if al_truthy(&(xa_umac_reserved_p(mnm))) {
                    panic!("{}", concat("Cannot define defmacro with reserved name: ", mnm));
                } else if (!((xa_avl_get(mnm, mset)).is_none())) {
                    panic!("{}", concat("Duplicate defmacro: ", mnm));
                } else if (pairp(tail(body)) && al_truthy(&(xa_umac_cap_spec_p(head(body))))) {
                    panic!("{}", concat("defmacro must be pure; capability annotations are not allowed on ", mnm));
                } else {
                    let _pchk = xa_umac_parse_params_loop(nth(2, f), None, None, mnm);
                    xa_umac_collect_macros(tail(forms), xa_avl_put(mnm, true, mset), cons(f, macs))
                }
            }
        } else {
            xa_umac_collect_macros(tail(forms), mset, macs)
        }
    }
}

/// Filter symbol names against `tmap` so type aliases and structs referenced in `defmacro`/helper `let` bindings are pulled into the sandbox.
pub fn xa_umac_filter_type_syms(syms: Val, tmap: Val, acc: Val) -> Val {
    if syms.is_none() {
        acc
    } else {
        let nm = head(syms);
        if (!((xa_avl_get(nm, tmap)).is_none())) {
            xa_umac_filter_type_syms(tail(syms), tmap, cons(cons(true, nm), acc))
        } else {
            xa_umac_filter_type_syms(tail(syms), tmap, acc)
        }
    }
}

/// Partition active macros into those ready to compile now (no dependencies on unexpanded macros) and those deferred to later waves.
pub fn xa_umac_split_ready(macs: Val, all_mset: Val, vmap: Val, tmap: Val, ready: Val, defer: Val, hseen: Val, hacc: Val) -> Val {
    if macs.is_none() {
        vec![reverse(ready), reverse(defer), reverse(hacc)]
    } else {
        let mf = head(macs);
        let body = tail(tail(tail(mf)));
        let mlex = xa_umac_bind_ps_avl(nth(2, mf), None);
        let all_s = xa_umac_all_syms_loop(vec![body], None);
        let bsyms0 = xa_umac_tag_val_syms(xa_umac_scan_eval_syms(xa_umac_push_lex_list(body, mlex, None), None), None);
        let bsyms1 = xa_umac_filter_data_syms(all_s, vmap, bsyms0);
        let bsyms = xa_umac_filter_type_syms(all_s, tmap, bsyms1);
        let rr = xa_umac_reach_loop(bsyms, vmap, tmap, all_mset, None, None, None);
        if head(rr).is_none() {
            xa_umac_split_ready(tail(macs), all_mset, vmap, tmap, ready, cons(mf, defer), hseen, hacc)
        } else {
            let mg = xa_umac_merge_helpers(tail(rr), hseen, hacc);
            xa_umac_split_ready(tail(macs), all_mset, vmap, tmap, cons(mf, ready), defer, head(mg), tail(mg))
        }
    }
}

/// Generate `let` bindings extracting fixed and `&rest` macro arguments from `__xam_args` inside a compiled macro function.
pub fn xa_umac_build_bnds(fixed: Val, rest_sym: Val, idx: Val, acc: Val) -> Val {
    if fixed.is_none() {
        reverse(
            if rest_sym.is_none() {
                acc
            } else {
                cons(vec![rest_sym, vec![sym("__xam_drop"), idx, sym("__xam_args")]], acc)
            }
        )
    } else {
        xa_umac_build_bnds(tail(fixed), rest_sym, (idx + 1), cons(vec![head(fixed), vec![sym("nth"), idx, sym("__xam_args")]], acc))
    }
}

/// Lower one `defmacro` form into a sandbox-runnable `(def __xam_m<idx> (__xam_args __xam_mid) ...)` with arity check and gensym rewrite.
pub fn xa_umac_compile_one(idx: Val, mf: Val) -> Val {
    let mname = string_downcase((nth(1, mf)).to_string());
    let ps = xa_umac_parse_params_loop(nth(2, mf), None, None, mname);
    let fixed = head(ps);
    let rest_sym = tail(ps);
    let nfix = xa_list_len(fixed);
    let raw_body = tail(tail(tail(mf)));
    let body0 = (if tail(raw_body).is_none() { head(raw_body) } else { cons(sym("progn"), raw_body) });
    let body1 = xa_umac_rw_gs_eval(body0, None, 0, None);
    let bnds = xa_umac_build_bnds(fixed, rest_sym, 0, None);
    let inner = (if bnds.is_none() { body1 } else { vec![sym("let"), bnds, body1] });
    let chk = if rest_sym.is_none() {
        vec![
            sym("if"),
            vec![sym("not"), vec![sym("fx="), vec![sym("__xam_len"), sym("__xam_args"), 0], nfix]],
            vec![
                sym("error"),
                concat("Macro ", concat(mname, concat(" expects ", concat(nfix.to_string(), " arg(s)"))))
            ],
            inner
        ]
    } else {
        vec![
            sym("if"),
            vec![sym("fx<"), vec![sym("__xam_len"), sym("__xam_args"), 0], nfix],
            vec![
                sym("error"),
                concat("Macro ", concat(mname, concat(" expects at least ", concat(nfix.to_string(), " arg(s)"))))
            ],
            inner
        ]
    };
    let fn_sym = string_to_symbol(concat("__xam_m", idx.to_string()));
    vec![sym("def"), fn_sym, vec![sym("__xam_args"), sym("__xam_mid")], chk]
}

/// The `(<sym> . <mod>)` pairs of every private module symbol of `privmap`, in key order.
pub fn xa_umac_priv_pairs(ks: Val, privmap: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        let vh = xa_avl_get(head(ks), privmap);
        xa_umac_priv_pairs(tail(ks), privmap, (if ((!vh.is_none()) && stringp(tail(vh))) { cons(cons(head(ks), tail(vh)), acc) } else { acc }))
    }
}

/// True when a table key or value fits one `"\n<key>\t<value>"` line (it holds neither a newline nor a tab).
pub fn xa_umac_line_ok_p(s: Val) -> Val {
    ((string_find(s, "\n", 0) < 0) && (string_find(s, "\t", 0) < 0))
}

/// Pack lookup pairs into `(lines . fallback)`: one `"\n<key>\t<value>\n..."` string (O(1) sandbox AST size) of the pairs a
/// line can hold and, in order, the exact quoted pairs of the rest (a `|...|` name with a newline or tab), so the maps
/// `__xam_tables` builds are exact for every name and a name can never forge another entry.
pub fn xa_umac_pack_tab(pairs: Val, lines: Val, fb: Val) -> Val {
    if pairs.is_none() {
        cons((if lines.is_none() { "" } else { xa_join_rev(cons("\n", lines)) }), reverse(fb))
    } else if (al_truthy(&(xa_umac_line_ok_p(head(head(pairs))))) &&
        al_truthy(&(xa_umac_line_ok_p(tail(head(pairs)))))) {
        xa_umac_pack_tab(tail(pairs), cons(tail(head(pairs)), cons("\t", cons(head(head(pairs)), cons("\n", lines)))), fb)
    } else {
        xa_umac_pack_tab(tail(pairs), lines, cons(head(pairs), fb))
    }
}

/// Collect lowercase names of `defmacro` forms appearing before `__xa_xao_unit_sep__` in an XAO prelude-prefixed wave.
pub fn xa_xao_before_sep_macs(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        None
    } else {
        let f = head(forms);
        if (pairp(f) && (head(f) == sym("__xa_xao_unit_sep__"))) {
            acc
        } else if (al_truthy(&(xa_umac_form_is_defmacro_p(f))) && pairp(tail(f)) && symbolp(nth(1, f))) {
            xa_xao_before_sep_macs(tail(forms), xa_avl_put(string_downcase((nth(1, f)).to_string()), true, acc))
        } else {
            xa_xao_before_sep_macs(tail(forms), acc)
        }
    }
}

/// Replace the `authcounts` slot of the first `__xa_mod_priv_meta` record in `forms` after ready macros consume their slots.
pub fn xa_mod_update_privmeta(forms: Val, authcounts: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (string_downcase(head(f).to_string()) == "__xa_mod_priv_meta") &&
            pairp(tail(f)) &&
            pairp(tail(tail(f)))) {
            xa_append_fast(
                reverse(cons(vec![sym("__xa_mod_priv_meta"), nth(1, f), authcounts], acc)),
                tail(forms)
            )
        } else {
            xa_mod_update_privmeta(tail(forms), authcounts, cons(f, acc))
        }
    }
}

/// The walker's lookup dispatchers over the packed tables `ptab` (private symbol -> module) and `mtab` (module macro ->
/// module) of xa-umac-pack-tab and the resolution entries `ral` (xa-umac-mres-table): the table data, `__xam_tables`
/// (three maps each batch builds once into slot 0 of its gensym-owner map via `__xam_gm0`; the third maps each module
/// to its name -> symbol map, which `__xam_mm` pairs with the module) and the O(1) exact, allocation-free
/// `__xam_priv_mod`, `__xam_mac_mod` and `__xam_mres_sym` (first occurrence of a key wins).
pub fn xa_umac_tbl_fns(ptab: Val, mtab: Val, ral: Val) -> Val {
    vec![
        vec![
            sym("def"),
            sym("__xam_gm0"),
            vec![sym("gm")],
            vec![sym("map-put"), sym("gm"), 0, vec![sym("__xam_tables")]]
        ],
        vec![
            sym("def"),
            sym("__xam_mm"),
            vec![sym("m"), sym("gm")],
            vec![
                sym("cons"),
                sym("m"),
                vec![sym("__xam_map_lk"), vec![sym("nth"), 2, vec![sym("map-get"), sym("gm"), 0]], sym("m")]
            ]
        ],
        vec![sym("def"), sym("__xam_ptbl"), None, head(ptab)],
        vec![sym("def"), sym("__xam_pfb"), None, vec![sym("quote"), tail(ptab)]],
        vec![sym("def"), sym("__xam_mtbl"), None, head(mtab)],
        vec![sym("def"), sym("__xam_mfb"), None, vec![sym("quote"), tail(mtab)]],
        vec![sym("def"), sym("__xam_ral"), None, vec![sym("quote"), ral]],
        vec![
            sym("def"),
            sym("__xam_tables"),
            None,
            vec![
                sym("list"),
                vec![
                    sym("__xam_al_map"),
                    vec![sym("__xam_pfb")],
                    vec![sym("__xam_tbl_map"), vec![sym("__xam_ptbl")], 0, vec![sym("make-map")]]
                ],
                vec![
                    sym("__xam_al_map"),
                    vec![sym("__xam_mfb")],
                    vec![sym("__xam_tbl_map"), vec![sym("__xam_mtbl")], 0, vec![sym("make-map")]]
                ],
                vec![sym("__xam_rmap"), vec![sym("__xam_ral")], vec![sym("make-map")]]
            ]
        ],
        vec![
            sym("def"),
            sym("__xam_priv_mod"),
            vec![sym("s"), sym("gm")],
            if ((head(ptab).len() == 0) && tail(ptab).is_none()) {
                None
            } else {
                vec![sym("__xam_map_lk"), vec![sym("nth"), 0, vec![sym("map-get"), sym("gm"), 0]], sym("s")]
            }
        ],
        vec![
            sym("def"),
            sym("__xam_mac_mod"),
            vec![sym("h"), sym("gm")],
            if ((head(mtab).len() == 0) && tail(mtab).is_none()) {
                None
            } else {
                vec![sym("__xam_map_lk"), vec![sym("nth"), 1, vec![sym("map-get"), sym("gm"), 0]], sym("h")]
            }
        ],
        vec![
            sym("def"),
            sym("__xam_mres_sym"),
            vec![sym("mm"), sym("s")],
            if ral.is_none() {
                None
            } else {
                vec![
                    sym("if"),
                    vec![sym("null"), vec![sym("cdr"), sym("mm")]],
                    None,
                    vec![sym("__xam_map_lk"), vec![sym("cdr"), sym("mm")], sym("s")]
                ]
            }
        ]
    ]
}

/// Compile a wave of ready macros plus the generated `__xam_is`, `__xam_call`, `__xam_defids`, `__xam_priv_mod`,
/// `__xam_mac_mod` and `__xam_mres_sym` (over the resolution entries `ral`, see xa-umac-mres-table) dispatchers,
/// consuming `mac:` authcounts and returning `(compiled-fns . updated-authcounts)`. `mmod-acc` collects the reversed
/// `(<macro> . <module>)` pairs of module macros.
pub fn xa_umac_compile_ready(ready: Val, idx: Val, fns_acc: Val, disp_acc: Val, is_acc: Val, ids_acc: Val, privmap: Val, hasauth: Val, authcounts: Val, pre_mset: Val, mmod_acc: Val, ral: Val) -> Val {
    if ready.is_none() {
        let is_fn = vec![sym("def"), sym("__xam_is"), vec![sym("h")], cons(sym("or"), reverse(is_acc))];
        let disp_fn = vec![
            sym("def"),
            sym("__xam_call"),
            vec![sym("h"), sym("a"), sym("m")],
            cons(
                sym("cond"),
                reverse(cons(vec![true, vec![sym("error"), vec![sym("cat"), "Unknown macro: ", sym("h")]]], disp_acc))
            )
        ];
        let ids_fn = vec![
            sym("def"),
            sym("__xam_defids"),
            vec![sym("h")],
            cons(sym("cond"), reverse(cons(vec![true, None], ids_acc)))
        ];
        let pks = (if privmap.is_none() { None } else { xa_avl_keys_stk(vec![privmap], None) });
        let ptab = xa_umac_pack_tab((if pks.is_none() { None } else { xa_umac_priv_pairs(pks, privmap, None) }), None, None);
        let mtab = xa_umac_pack_tab(reverse(mmod_acc), None, None);
        let tbl_fns = xa_umac_tbl_fns(ptab, mtab, ral);
        cons(
            xa_append_fast(reverse(fns_acc), cons(is_fn, cons(disp_fn, cons(ids_fn, tbl_fns)))),
            authcounts
        )
    } else {
        let mf = head(ready);
        let mname = string_downcase((nth(1, mf)).to_string());
        let fn_sym = string_to_symbol(concat("__xam_m", idx.to_string()));
        let fdef = xa_umac_compile_one(idx, mf);
        let dcl = vec![vec![sym("equal"), sym("h"), mname], vec![fn_sym, sym("a"), sym("m")]];
        let icl = vec![sym("equal"), sym("h"), mname];
        let mids = xa_umac_mg_ids_loop(vec![tail(tail(tail(mf)))], None);
        let idcl = vec![vec![sym("equal"), sym("h"), mname], vec![sym("quote"), mids]];
        let is_pre = ((!pre_mset.is_none()) && (!((xa_avl_get(mname, pre_mset)).is_none())));
        let is_xamp = xa_mod_xam_mangled_p(mname);
        let ownm0 = (if (al_truthy(&(is_pre)) || al_truthy(&(is_xamp))) { None } else { xa_mod_priv_of_fn(mname) });
        let mkey = (if ((!ownm0.is_none()) && al_truthy(&(hasauth))) { concat("mac:", mname) } else { None });
        let mhit = (if mkey.is_none() { None } else { xa_avl_get(mkey, authcounts) });
        let _redef = if ((!mhit.is_none()) && (tail(mhit) <= 0)) {
            panic!("{}", concat("Module error: identifier cannot contain '/': ", (nth(1, mf)).to_string()))
        } else {
            true
        };
        let ownm = (if ((!mhit.is_none()) && (tail(mhit) > 0)) { ownm0 } else { None });
        let ac2 = (if ownm.is_none() { authcounts } else { xa_avl_put(mkey, (tail(mhit) - 1), authcounts) });
        let nmmod = (if ownm.is_none() { mmod_acc } else { cons(cons(mname, ownm), mmod_acc) });
        xa_umac_compile_ready(tail(ready), (idx + 1), cons(fdef, fns_acc), cons(dcl, disp_acc), cons(icl, is_acc), cons(idcl, ids_acc), privmap, hasauth, ac2, pre_mset, nmmod, ral)
    }
}

/// `(module . member)` of a lowercase `<mod>/<name>` definition name; nil for an unqualified name, a name with an empty
/// part or an XAO prelude mangling (`__xam_p<n>_...`).
pub fn xa_mres_split(nm: Val) -> Val {
    let sl = xa_mod_last_slash(nm, 0, -1);
    if ((sl < 1) || ((sl + 1) == nm.len()) || al_truthy(&(xa_mod_xam_mangled_p(nm)))) {
        None
    } else {
        cons(
            (&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
            (&nm[(sl + 1)..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        )
    }
}

/// Member part of a lowercase, possibly `<mod>/`-qualified, name.
pub fn xa_mres_member(nm: Val) -> Val {
    let sl = xa_mod_last_slash(nm, 0, -1);
    if (sl < 0) {
        nm
    } else {
        (&nm[(sl + 1)..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// The accessor and updater names `<s>-<field>` and `<s>-with-<field>` of a struct's fields, onto `acc`.
pub fn xa_mres_field_names(s: Val, fields: Val, acc: Val) -> Val {
    if (!pairp(fields)) {
        acc
    } else {
        let fs = xa_mac_field_name(head(fields));
        xa_mres_field_names(s, tail(fields), if (symbolp(fs) && (!fs.is_none())) {
            {
                let fnm = string_downcase(fs.to_string());
                cons(concat(s, concat("-", fnm)), cons(concat(s, concat("-with-", fnm)), acc))
            }
        } else {
            acc
        })
    }
}

/// The accessor names `<v>-<field>` of a data variant's fields, onto `acc`.
pub fn xa_mres_vfield_names(v: Val, fields: Val, acc: Val) -> Val {
    if (!pairp(fields)) {
        acc
    } else {
        let fs = xa_mac_field_name(head(fields));
        xa_mres_vfield_names(v, tail(fields), if (symbolp(fs) && (!fs.is_none())) {
            cons(concat(v, concat("-", string_downcase(fs.to_string()))), acc)
        } else {
            acc
        })
    }
}

/// The constructor, predicate and accessor names of data variants, onto `acc`.
pub fn xa_mres_variant_names(vars: Val, acc: Val) -> Val {
    if (!pairp(vars)) {
        acc
    } else {
        let v = head(vars);
        let vs = (if pairp(v) { head(v) } else { v });
        let vn = if (symbolp(vs) && (!vs.is_none())) {
            xa_mres_member(string_downcase(vs.to_string()))
        } else {
            None
        };
        xa_mres_variant_names(tail(vars), (if vn.is_none() { acc } else { (if pairp(v) { xa_mres_vfield_names(vn, tail(v), cons(vn, cons(concat(vn, "-p"), acc))) } else { cons(vn, cons(concat(vn, "-p"), acc)) }) }))
    }
}

/// The function names a module definition form with head `hn` and member name `nm` binds: the name of a definition, or
/// the helpers a struct/defstruct or data declaration generates.
pub fn xa_mres_form_names(hn: Val, f: Val, nm: Val) -> Val {
    if ((hn == "struct") || (hn == "defstruct")) {
        xa_mres_field_names(nm, tail(tail(f)), vec![concat("make-", nm), concat(nm, "-p")])
    } else if (hn == "data") {
        xa_mres_variant_names(tail(tail(f)), vec![concat(nm, "-p")])
    } else {
        vec![nm]
    }
}

/// Add each of `names` to the set `acc`, skipping macro-time helper copies (`__xa_mh_*`).
pub fn xa_mres_put_all(names: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else if ((head(names).len() >= 8) &&
        ((&head(names)[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_mh_")) {
        xa_mres_put_all(tail(names), acc)
    } else {
        xa_mres_put_all(tail(names), xa_avl_put(head(names), true, acc))
    }
}

/// Index the module function names of the top-level forms: each module maps to the names its own `<mod>/<name>`
/// definitions and struct/data declarations bind. Macro output in a `__xa_mod_top` wrapper defines global names and
/// belongs to no module, so one module's generated definitions never shadow another module's functions.
pub fn xa_mres_index(stk: Val, mods: Val) -> Val {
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
        let hd = (if al_truthy(&(decl)) { xa_def_hdr_name(nth(1, f)) } else { None });
        let sp = if (symbolp(hd) && (!hd.is_none())) {
            xa_mres_split(string_downcase(hd.to_string()))
        } else {
            None
        };
        if ((hn == "progn") && al_truthy(&(xa_proper_list_p(f)))) {
            xa_mres_index(xa_mod_push_any(tail(f), rem), mods)
        } else if sp.is_none() {
            xa_mres_index(rem, mods)
        } else {
            let hit = xa_avl_get(head(sp), mods);
            xa_mres_index(rem, xa_avl_put(
                head(sp),
                xa_mres_put_all(xa_mres_form_names(hn, f, tail(sp)), (if hit.is_none() { None } else { tail(hit) })),
                mods
            ))
        }
    }
}

/// The set of modules owning a macro of `ready` (by its `<mod>/` name prefix; prelude and XAO-mangled macros have none).
pub fn xa_mres_owners(ready: Val, pre_mset: Val, acc: Val) -> Val {
    if ready.is_none() {
        acc
    } else {
        let mname = string_downcase((nth(1, head(ready))).to_string());
        let own = if (((!pre_mset.is_none()) && (!((xa_avl_get(mname, pre_mset)).is_none()))) ||
                al_truthy(&(xa_mod_xam_mangled_p(mname)))) {
            None
        } else {
            xa_mod_priv_of_fn(mname)
        };
        xa_mres_owners(tail(ready), pre_mset, if (own.is_none() || (own.len() == 0) || al_truthy(&(xa_sb_has_p(own, acc)))) {
            acc
        } else {
            xa_avl_put(own, true, acc)
        })
    }
}

/// Prepend the `("<name>" . <mod>/<name>)` entry of each name of `ks` of module `m` onto the entry list `acc`.
pub fn xa_mres_pack_names(m: Val, ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_mres_pack_names(m, tail(ks), cons(cons(head(ks), string_to_symbol(concat(m, concat("/", head(ks))))), acc))
    }
}

/// The `(<mod> . entries)` lists of the function names of each module of `ms` (xa-umac-mres-table).
pub fn xa_mres_pack(ms: Val, mods: Val, acc: Val) -> Val {
    if ms.is_none() {
        acc
    } else {
        let hit = xa_avl_get(head(ms), mods);
        xa_mres_pack(tail(ms), mods, if hit.is_none() {
            acc
        } else {
            cons(
                cons(head(ms), xa_mres_pack_names(head(ms), xa_avl_keys_stk(vec![tail(hit)], None), None)),
                acc
            )
        })
    }
}

/// The resolution entries `__xam_mres_sym` reads: for each module owning a ready macro, `(<mod> . entries)` with a
/// `("<name>" . <mod>/<name>)` pair per function name (xa-mres-index; the qualified symbol is built here, so no symbol
/// constructor runs in the sandbox), or nil when there is none.
pub fn xa_umac_mres_table(forms: Val, ready: Val, pre_mset: Val) -> Val {
    let owners = xa_mres_owners(ready, pre_mset, None);
    if owners.is_none() {
        None
    } else {
        xa_mres_pack(xa_avl_keys_stk(vec![owners], None), xa_mres_index(forms, None), None)
    }
}

/// Return the embedded Stage-0 source string of the sandboxed CPS macro-expansion walker (`__xam_ev`, `__xam_co`, hygiene
/// checks) and of the expansion-site resolver of module macro output (`__xam_mres_out`, the work-stack `__xam_mr`, which
/// runs only when the allocation-free `__xam_mrq` scan finds a name of the module in the output). The symbol walks
/// follow list spines in place and stack only nested lists, so they allocate one cell per nested list at most.
pub fn xa_umac_walker_src() -> Val {
    xa_join_rev(
        {
            let __th_1 = None;
            let __th_2 = cons("(def __xam_mg (mid pfx) (sym (cat \"__mg_\" (str mid) \"_\" pfx)))\n", __th_1);
            let __th_3 = cons(
                "(def __xam_len (xs acc) (if (null xs) acc (if (pairp xs) (__xam_len (cdr xs) (fx+ acc 1)) -1)))\n",
                __th_2
            );
            let __th_4 = cons(
                "(def __xam_spl (x) (if (fx< (__xam_len x 0) 0) (error (cat \"unquote-splicing: expected proper list, got \" (format-sexp x))) x))\n",
                __th_3
            );
            let __th_5 = cons(
                "(def __xam_drop (n xs) (if (or (fx<= n 0) (null xs)) xs (__xam_drop (fx- n 1) (cdr xs))))\n",
                __th_4
            );
            let __th_6 = cons(
                "(def __xam_push_vec (v i n stk) (if (fx>= i n) stk (__xam_push_vec v (fx+ i 1) n (cons (at v i) stk))))\n",
                __th_5
            );
            let __th_7 = cons(
                "(def __xam_mgid_l (s i n acc) (if (fx>= i n) -1 (let ((c (at s i))) (cond ((fx= c 95) (if (fx> i 5) acc -1)) ((and (fx>= c 48) (fx<= c 57)) (__xam_mgid_l s (fx+ i 1) n (+ (* acc 10) (fx- c 48)))) (t -1)))))\n",
                __th_6
            );
            let __th_8 = cons(
                "(def __xam_mg_add (x am) (if (symbolp x) (let ((s (string-downcase (str x)))) (if (and (fx>= (len s) 7) (string-eq-at s 0 \"__mg_\") (>= (__xam_mgid_l s 5 (len s) 0) 0)) (map-put am s t) am)) am))\n",
                __th_7
            );
            let __th_9 = cons(
                "(def __xam_mgc (x rem am) (cond ((pairp x) (let ((a (car x))) (if (or (pairp a) (vecp a)) (__xam_mgc a (cons (cdr x) rem) am) (__xam_mgc (cdr x) rem (__xam_mg_add a am))))) ((vecp x) (let ((r2 (__xam_push_vec x 0 (len x) rem))) (if (null r2) am (__xam_mgc (car r2) (cdr r2) am)))) ((null rem) (__xam_mg_add x am)) (t (__xam_mgc (car rem) (cdr rem) (__xam_mg_add x am)))))\n",
                __th_8
            );
            let __th_10 = cons(
                "(def __xam_mg_collect (stk am) (if (null stk) am (__xam_mgc (car stk) (cdr stk) am)))\n",
                __th_9
            );
            let __th_11 = cons(
                "(def __xam_ids_put (ids am) (if (null ids) am (__xam_ids_put (cdr ids) (map-put am (car ids) t))))\n",
                __th_10
            );
            let __th_12 = cons(
                "(def __xam_derived (s am i n) (cond ((fx>= i n) nil) ((let ((c (at s i))) (not (or (and (fx>= c 48) (fx<= c 57)) (and (fx>= c 97) (fx<= c 122)) (and (fx>= c 65) (fx<= c 90))))) (if (map-has am (sub s 0 i)) t (__xam_derived s am (fx+ i 1) n))) (t (__xam_derived s am (fx+ i 1) n))))\n",
                __th_11
            );
            let __th_13 = cons(
                "(def __xam_ok_bi (sh) (and (fx> (len sh) 7) (string-eq-at sh 0 \"__xa_b_\") (let ((bn (sub sh 7 (len sh)))) (and (fx< (string-find bn \"|\" 0) 0) (fx>= (string-find \"|error|xa-try|read-file|mmap-file|write-file|append-file|bytes-write-file|sys-exec|proc-spawn|proc-write|proc-read-line|proc-wait|print|print-err|write-stdout|read-line|cli-args|sys-argv|sys-time-ns|sys-wall-seconds|sys-stat|sys-readdir|sys-lstat|sys-readlink|sys-getcwd|sys-mkdir|sys-rename|sys-unlink|make-pid|node-listen|node-connect|unix-listen|unix-accept|unix-connect|unix-read-line|unix-read-line-bounded|unix-write|unix-write-bounded|unix-close|shm-ring-attach|shm-ring-call|shm-ring-close|spawn|self|send|recv|recv-timeout|monitor|pmap|xa-write-elf-raw|xa-jit-call|xa-jit-sandbox|xa-jit-sandbox-stats|xa-jit-sandbox-isolated|\" (cat \"|\" (cat bn \"|\")) 0) 0)))))\n",
                __th_12
            );
            let __th_14 = cons(
                "(def __xam_tbl_map (tbl i mp) (let ((e (string-find tbl \"\\n\" (fx+ i 1)))) (if (fx< e 0) mp (let ((tb (string-find tbl \"\\t\" (fx+ i 1)))) (if (or (fx< tb 0) (fx> tb e)) (__xam_tbl_map tbl e mp) (let ((k (sub tbl (fx+ i 1) tb))) (__xam_tbl_map tbl e (if (map-has mp k) mp (map-put mp k (sub tbl (fx+ tb 1) e))))))))))\n",
                __th_13
            );
            let __th_15 = cons(
                "(def __xam_al_map (al mp) (if (null al) mp (__xam_al_map (cdr al) (if (map-has mp (car (car al))) mp (map-put mp (car (car al)) (cdr (car al)))))))\n",
                __th_14
            );
            let __th_16 = cons("(def __xam_map_lk (mp k) (if (map-has mp k) (map-get mp k) nil))\n", __th_15);
            let __th_17 = cons(
                "(def __xam_rmap (rl mp) (if (null rl) mp (__xam_rmap (cdr rl) (if (map-has mp (car (car rl))) mp (map-put mp (car (car rl)) (__xam_al_map (cdr (car rl)) (make-map)))))))\n",
                __th_16
            );
            let __th_18 = cons(
                "(def __xam_sym_in_l (stk target) (if (null stk) nil (let ((x (car stk)) (rem (cdr stk))) (cond ((symbolp x) (if (equal (string-downcase (str x)) target) t (__xam_sym_in_l rem target))) ((pairp x) (__xam_sym_in_l (cons (car x) (cons (cdr x) rem)) target)) ((vecp x) (__xam_sym_in_l (__xam_push_vec x 0 (len x) rem) target)) (t (__xam_sym_in_l rem target))))))\n",
                __th_17
            );
            let __th_19 = cons(
                "(def __xam_chk_out_l (stk args mid am hn gm) (if (null stk) gm (let ((x (car stk)) (rem (cdr stk))) (cond ((symbolp x) (let ((s (string-downcase (str x)))) (cond ((and (fx>= (len s) 5) (or (string-eq-at s 0 \"__xa_\") (and (fx>= (len s) 6) (string-eq-at s 0 \"__xam_\")))) (error (cat \"Macro output cannot emit internal symbol \" (str x)))) ((let ((pm (__xam_priv_mod s gm))) (and (not (null pm)) (not (equal pm (__xam_mac_mod hn gm))) (null (__xam_sym_in_l (list args) s)))) (let ((pm (__xam_priv_mod s gm))) (error (cat \"Module error: symbol \" (cat (sub s (fx+ (len pm) 1) (len s)) (cat \" is not exported by module \" pm)))))) ((and (fx>= (len s) 7) (string-eq-at s 0 \"__mg_\")) (let ((id (__xam_mgid_l s 5 (len s) 0))) (cond ((< id 0) (__xam_chk_out_l rem args mid am hn gm)) ((= id mid) (__xam_chk_out_l rem args mid am hn (map-put gm s mid))) (t (let ((am2 (if (numberp am) (__xam_ids_put (__xam_defids hn) (__xam_mg_collect (list args) (make-map))) am))) (cond ((map-has am2 s) (__xam_chk_out_l rem args mid am2 hn gm)) ((and (__xam_derived s am2 7 (len s)) (let ((ow (map-get gm s))) (or (null ow) (equal ow mid)))) (__xam_chk_out_l rem args mid am2 hn (map-put gm s mid))) (t (error (cat \"Macro output cannot emit reserved gensym symbol \" (str x)))))))))) (t (__xam_chk_out_l rem args mid am hn gm))))) ((pairp x) (if (and (symbolp (car x)) (let ((sh (string-downcase (str (car x))))) (or (equal sh \"__xa_vec_lit\") (__xam_ok_bi sh)))) (__xam_chk_out_l (cons (cdr x) rem) args mid am hn gm) (__xam_chk_out_l (cons (car x) (cons (cdr x) rem)) args mid am hn gm))) ((vecp x) (__xam_chk_out_l (__xam_push_vec x 0 (len x) rem) args mid am hn gm)) ((or (null x) (numberp x) (f64p x) (stringp x)) (__xam_chk_out_l rem args mid am hn gm)) (t (error (cat \"Macro output cannot contain a value with no source syntax: \" (format-sexp x))))))))\n",
                __th_18
            );
            let __th_20 = cons(
                "(def __xam_chk_out (ex args mid hn gm) (cons ex (__xam_chk_out_l (list ex) args mid 0 hn gm)))\n",
                __th_19
            );
            let __th_21 = cons(
                "(def __xam_has_loop (x rem) (cond ((pairp x) (let ((a (car x))) (cond ((pairp a) (__xam_has_loop a (cons (cdr x) rem))) ((and (symbolp a) (__xam_is (string-downcase (str a)))) t) (t (__xam_has_loop (cdr x) rem))))) ((and (symbolp x) (__xam_is (string-downcase (str x)))) t) ((null rem) nil) (t (__xam_has_loop (car rem) (cdr rem)))))\n",
                __th_20
            );
            let __th_22 = cons("(def __xam_has_mac (x) (__xam_has_loop x nil))\n", __th_21);
            let __th_23 = cons(
                "(def __xam_bind_one (p lex) (let ((s (if (pairp p) (car p) p))) (if (and (symbolp s) (not (null s))) (let ((sn (string-downcase (str s)))) (if (equal sn \"&rest\") lex (map-put lex sn t))) lex)))\n",
                __th_22
            );
            let __th_24 = cons(
                "(def __xam_bind_ps (ps lex) (if (null ps) lex (if (pairp ps) (__xam_bind_ps (cdr ps) (__xam_bind_one (car ps) lex)) (__xam_bind_one ps lex))))\n",
                __th_23
            );
            let __th_25 = cons(
                "(def __xam_push_all (xs stk) (cond ((null xs) stk) ((pairp xs) (__xam_push_all (cdr xs) (cons (car xs) stk))) (t (cons xs stk))))\n",
                __th_24
            );
            let __th_26 = cons(
                "(def __xam_pat_lex_l (stk lex) (if (null stk) lex (let ((p (car stk)) (rem (cdr stk))) (cond ((or (null p) (eq p t) (numberp p) (stringp p)) (__xam_pat_lex_l rem lex)) ((symbolp p) (let ((s (string-downcase (str p)))) (if (equal s \"_\") (__xam_pat_lex_l rem lex) (__xam_pat_lex_l rem (map-put lex s t))))) ((pairp p) (let ((hd (car p))) (cond ((and (symbolp hd) (or (equal (string-downcase (str hd)) \"quote\") (equal (string-downcase (str hd)) \"__xa_vec_lit\"))) (__xam_pat_lex_l rem lex)) ((and (symbolp hd) (equal (string-downcase (str hd)) \"record\")) (__xam_pat_lex_l (__xam_pat_rec (cdr p) rem) lex)) ((and (symbolp hd) (equal (str hd) \":\") (fx= (__xam_len p 0) 3)) (__xam_pat_lex_l (cons (nth 1 p) rem) lex)) (t (__xam_pat_lex_l (__xam_push_all (cdr p) rem) lex))))) (t (__xam_pat_lex_l rem lex))))))\n",
                __th_25
            );
            let __th_27 = cons(
                "(def __xam_pat_rec (its rem) (if (null (pairp its)) rem (let* ((it (car its)) (n (if (pairp it) (__xam_len it 0) 0))) (cond ((and (fx= n 1) (symbolp (car it))) (__xam_pat_rec (cdr its) (cons (string-to-symbol (string-downcase (let ((ks (str (car it)))) (if (and (> (len ks) 0) (fx= (at ks 0) 58)) (sub ks 1 (len ks)) ks)))) rem))) ((fx= n 2) (__xam_pat_rec (cdr its) (cons (nth 1 it) rem))) ((or (fx= n 3) (fx= n 4)) (__xam_pat_rec (cdr its) (cons (nth 2 it) rem))) (t (__xam_pat_rec (cdr its) rem))))))\n",
                __th_26
            );
            let __th_28 = cons(
                "(def __xam_ev_bs (bs lex mid tot acc) (if (null (pairp bs)) (list (reverse acc) lex mid tot) (let ((b (car bs))) (if (and (pairp b) (pairp (cdr b))) (let* ((r (__xam_ev (nth 1 b) lex 0 mid tot nil)) (x (if (pairp (car b)) (car (car b)) (car b))) (nlex (if (and (symbolp x) (not (null x))) (map-put lex (string-downcase (str x)) t) lex))) (__xam_ev_bs (cdr bs) nlex (nth 1 r) (nth 2 r) (cons (list (car b) (car r)) acc))) (__xam_ev_bs (cdr bs) lex mid tot (cons b acc))))))\n",
                __th_27
            );
            let __th_29 = cons(
                "(def __xam_ev_bf (hn hd args lex mid tot) (cond ((null (pairp (car args))) (list (cons hd args) mid tot)) ((or (equal hn \"if-some\") (equal hn \"when-some\")) (let* ((spec (car args)) (single (symbolp (car spec))) (r (__xam_ev_bs (if single (list spec) spec) lex mid tot nil)) (nspec (if single (car (car r)) (car r))) (nlex (nth 1 r)) (rest (cdr args))) (if (equal hn \"if-some\") (let* ((tr (if (pairp rest) (__xam_ev (car rest) nlex 0 (nth 2 r) (nth 3 r) nil) (list nil (nth 2 r) (nth 3 r)))) (er (if (pairp rest) (__xam_ev_list (cdr rest) lex (nth 1 tr) (nth 2 tr) nil) (list nil (nth 1 tr) (nth 2 tr))))) (list (cons hd (cons nspec (if (pairp rest) (cons (car tr) (car er)) rest))) (nth 1 er) (nth 2 er))) (let ((br (__xam_ev_list rest nlex (nth 2 r) (nth 3 r) nil))) (list (cons hd (cons nspec (car br))) (nth 1 br) (nth 2 br)))))) ((null (pairp (cdr args))) (list (cons hd args) mid tot)) (t (let* ((pdr (__xam_pd (car args) lex mid tot)) (pat (car pdr)) (nlex (__xam_pat_lex pat lex)) (er (__xam_ev (nth 1 args) lex 0 (nth 1 pdr) (nth 2 pdr) nil)) (rest (cdr (cdr args)))) (if (equal hn \"if-match\") (let* ((tr (if (pairp rest) (__xam_ev (car rest) nlex 0 (nth 1 er) (nth 2 er) nil) (list nil (nth 1 er) (nth 2 er)))) (el (if (pairp rest) (__xam_ev_list (cdr rest) lex (nth 1 tr) (nth 2 tr) nil) (list nil (nth 1 tr) (nth 2 tr))))) (list (cons hd (cons pat (cons (car er) (if (pairp rest) (cons (car tr) (car el)) rest)))) (nth 1 el) (nth 2 el))) (let ((br (__xam_ev_list rest nlex (nth 1 er) (nth 2 er) nil))) (list (cons hd (cons pat (cons (car er) (car br)))) (nth 1 br) (nth 2 br))))))))\n",
                __th_28
            );
            let __th_30 = cons(
                "(def __xam_pat_lex (pat lex) (if (and (symbolp pat) (equal (string-downcase (str pat)) \"else\")) lex (__xam_pat_lex_l (list pat) lex)))\n",
                __th_29
            );
            let __th_31 = cons(
                "(def __xam_pd (p lex mid tot) (cond ((null (pairp p)) (list p mid tot)) ((null (symbolp (car p))) (__xam_pd_l p lex mid tot nil)) ((or (equal (string-downcase (str (car p))) \"quote\") (equal (str (car p)) \"__xa_vec_lit\")) (list p mid tot)) ((equal (string-downcase (str (car p))) \"record\") (__xam_pd_it (cdr p) lex mid tot (list (car p)))) ((and (equal (str (car p)) \":\") (fx= (__xam_len p 0) 3)) (let ((r (__xam_pd (nth 1 p) lex mid tot))) (list (list (car p) (car r) (nth 2 p)) (nth 1 r) (nth 2 r)))) (t (__xam_pd_l p lex mid tot nil))))\n",
                __th_30
            );
            let __th_32 = cons(
                "(def __xam_pd_l (xs lex mid tot acc) (if (null (pairp xs)) (list (append (reverse acc) xs) mid tot) (let ((r (__xam_pd (car xs) lex mid tot))) (__xam_pd_l (cdr xs) lex (nth 1 r) (nth 2 r) (cons (car r) acc)))))\n",
                __th_31
            );
            let __th_33 = cons(
                "(def __xam_pd_it (its lex mid tot acc) (if (null (pairp its)) (list (append (reverse acc) its) mid tot) (let* ((it (car its)) (n (if (pairp it) (__xam_len it 0) 0))) (cond ((fx= n 4) (let ((r (__xam_ev (nth 3 it) lex 0 mid tot nil))) (__xam_pd_it (cdr its) lex (nth 1 r) (nth 2 r) (cons (list (nth 0 it) (nth 1 it) (nth 2 it) (car r)) acc)))) ((fx= n 3) (let ((r (__xam_pd (nth 2 it) lex mid tot))) (__xam_pd_it (cdr its) lex (nth 1 r) (nth 2 r) (cons (list (nth 0 it) (nth 1 it) (car r)) acc)))) ((fx= n 2) (let ((r (__xam_pd (nth 1 it) lex mid tot))) (__xam_pd_it (cdr its) lex (nth 1 r) (nth 2 r) (cons (list (nth 0 it) (car r)) acc)))) (t (__xam_pd_it (cdr its) lex mid tot (cons it acc)))))))\n",
                __th_32
            );
            let __th_34 = cons(
                "(def __xam_cap_p (x) (or (and (symbolp x) (fx> (len (str x)) 1) (fx= (at (str x) 0) 33)) (and (pairp x) (symbolp (car x)) (fx> (len (str (car x))) 1) (fx= (at (str (car x)) 0) 33))))\n",
                __th_33
            );
            let __th_35 = cons(
                "(def __xam_qq_vec (xs depth lex mid tot kstk) (if (null (pairp xs)) (__xam_co xs mid tot kstk) (__xam_qq_ev (car xs) depth lex mid tot (cons (list 17 (cdr xs) depth lex) kstk))))\n",
                __th_34
            );
            let __th_36 = cons(
                "(def __xam_qq_ev (form depth lex mid tot kstk) (if (null (pairp form)) (__xam_co form mid tot kstk) (let ((hd (car form)) (tl (cdr form))) (cond ((and (symbolp hd) (equal (string-downcase (str hd)) \"__xa_vec_lit\")) (__xam_qq_vec tl depth lex mid tot (cons (list 14 hd) kstk))) ((and (symbolp hd) (or (equal (string-downcase (str hd)) \"unquote\") (equal (string-downcase (str hd)) \"unquote-splicing\")) (pairp tl) (null (cdr tl))) (if (fx= depth 0) (__xam_ev (car tl) lex 0 mid tot (cons (list 15 hd) kstk)) (__xam_qq_ev (car tl) (fx- depth 1) lex mid tot (cons (list 15 hd) kstk)))) ((and (symbolp hd) (equal (string-downcase (str hd)) \"quasiquote\") (pairp tl) (null (cdr tl))) (__xam_qq_ev (car tl) (fx+ depth 1) lex mid tot (cons (list 15 hd) kstk))) (t (__xam_qq_ev hd depth lex mid tot (cons (list 13 tl depth lex) kstk)))))))\n",
                __th_35
            );
            let __th_37 = cons(
                "(def __xam_ev_list (xs lex mid tot kstk) (if (null xs) (__xam_co nil mid tot kstk) (__xam_ev (car xs) lex 0 mid tot (cons (list 0 nil (cdr xs) lex) kstk))))\n",
                __th_36
            );
            let __th_38 = cons(
                "(def __xam_ev_let_step (hd nd td body blex is-st olex mid tot kstk) (if (null td) (__xam_ev_list body blex mid tot (cons (list 1 (list hd (reverse nd))) kstk)) (let ((b0 (car td)) (nlex (if is-st blex olex))) (cond ((and (pairp b0) (fx= (__xam_len b0 0) 2)) (__xam_ev (nth 1 b0) nlex 0 mid tot (cons (list 2 hd nd (cdr td) body (car b0) (__xam_bind_one (car b0) blex) is-st olex) kstk))) ((and (pairp b0) (fx= (__xam_len b0 0) 1)) (__xam_ev_let_step hd (cons b0 nd) (cdr td) body (__xam_bind_one (car b0) blex) is-st olex mid tot kstk)) ((symbolp b0) (__xam_ev_let_step hd (cons b0 nd) (cdr td) body (__xam_bind_one b0 blex) is-st olex mid tot kstk)) (t (__xam_ev_list body blex mid tot (cons (list 1 (list hd (append (reverse nd) td))) kstk)))))))\n",
                __th_37
            );
            let __th_39 = cons(
                "(def __xam_ev_let (hd bnds body lex is-star mid tot kstk) (if (or (null bnds) (null (pairp bnds))) (__xam_ev_list body lex mid tot (cons (list 1 (list hd bnds)) kstk)) (__xam_ev_let_step hd nil bnds body lex is-star lex mid tot kstk)))\n",
                __th_38
            );
            let __th_40 = cons(
                "(def __xam_ev_cond (cls lex mid tot kstk) (if (null cls) (__xam_co nil mid tot kstk) (let ((cl (car cls))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list cl lex mid tot (cons (list 5 nil (cdr cls) lex) kstk)) (__xam_co cls mid tot kstk)))))\n",
                __th_39
            );
            let __th_41 = cons(
                "(def __xam_ev_case (cls lex mid tot kstk) (if (null cls) (__xam_co nil mid tot kstk) (let ((cl (car cls))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list (cdr cl) lex mid tot (cons (list 6 nil (cdr cls) (car cl) lex) kstk)) (__xam_co cls mid tot kstk)))))\n",
                __th_40
            );
            let __th_42 = cons(
                "(def __xam_ev_match_cl (cl done rest isrecv lex mid tot kstk) (if (or (null (pairp cl)) (fx< (__xam_len cl 0) 2)) (__xam_co cl mid tot (cons (list 16 done rest isrecv lex) kstk)) (let ((pat (car cl)) (crem (cdr cl))) (cond ((and isrecv (pairp pat) (symbolp (car pat)) (equal (string-downcase (str (car pat))) \":after\") (pairp (cdr pat))) (__xam_ev (nth 1 pat) lex 0 mid tot (cons (list 10 done rest (car pat) crem isrecv lex) kstk))) (t (let* ((pdr (__xam_pd pat lex mid tot)) (pat (car pdr)) (mid (nth 1 pdr)) (tot (nth 2 pdr)) (nlex (__xam_pat_lex pat lex))) (if (and (symbolp (car crem)) (equal (string-downcase (str (car crem))) \":when\") (pairp (cdr crem)) (pairp (cdr (cdr crem)))) (__xam_ev (nth 1 crem) nlex 0 mid tot (cons (list 8 done rest pat (car crem) (cdr (cdr crem)) isrecv lex nlex) kstk)) (__xam_ev_list crem nlex mid tot (cons (list 9 done rest pat nil isrecv lex) kstk)))))))))\n",
                __th_41
            );
            let __th_43 = cons(
                "(def __xam_ev_match (cls isrecv lex mid tot kstk) (if (null cls) (__xam_co nil mid tot kstk) (__xam_ev_match_cl (car cls) nil (cdr cls) isrecv lex mid tot kstk)))\n",
                __th_42
            );
            let __th_44 = cons(
                "(def __xam_ev_tstep (st done rest lex mid tot kstk) (if (and (pairp st) (fx>= (__xam_len st 0) 1)) (if (symbolp (car st)) (__xam_ev_list (cdr st) lex mid tot (cons (list 12 done rest (car st) t lex) kstk)) (__xam_ev_list st lex mid tot (cons (list 12 done rest nil nil lex) kstk))) (__xam_co st mid tot (cons (list 12 done rest nil nil lex) kstk))))\n",
                __th_43
            );
            let __th_45 = cons(
                "(def __xam_ev (expr lex step mid tot kstk) (cond ((null (pairp expr)) (__xam_co expr mid tot kstk)) ((and (fx= step 0) (null (__xam_has_mac expr))) (__xam_co expr mid tot kstk)) ((fx< (__xam_len expr 0) 0) (if (and (symbolp (car expr)) (__xam_is (string-downcase (str (car expr)))) (null (map-has lex (string-downcase (str (car expr)))))) (error (cat \"Malformed macro call: improper argument list in \" (str (car expr)))) (__xam_co expr mid tot kstk))) (t (let ((hd (car expr)) (args (cdr expr))) (if (null (symbolp hd)) (__xam_ev_list expr lex mid tot kstk) (let ((hn (string-downcase (str hd)))) (cond ((or (equal hn \"quote\") (equal hn \"__xa_vec_lit\")) (__xam_co expr mid tot kstk)) ((and (equal hn \"quasiquote\") (pairp args) (null (cdr args))) (__xam_qq_ev (car args) 0 lex mid tot (cons (list 15 hd) kstk))) ((and (__xam_is hn) (null (map-has lex hn))) (cond ((fx>= step 256) (error (cat \"Macro expansion depth limit exceeded in \" hn))) ((fx>= (car tot) 200000) (error \"Macro expansion count limit exceeded\")) (t (let ((cr (__xam_chk_out (__xam_call hn args mid) args mid hn (cdr tot)))) (__xam_ev (__xam_mres_out (car cr) hn lex (cdr cr)) lex (fx+ step 1) (+ mid 1) (cons (fx+ (car tot) 1) (cdr cr)) kstk))))) ((or (equal hn \"let\") (equal hn \"par-let\")) (if (pairp args) (__xam_ev_let hd (car args) (cdr args) lex nil mid tot kstk) (__xam_co expr mid tot kstk))) ((equal hn \"let*\") (if (pairp args) (__xam_ev_let hd (car args) (cdr args) lex t mid tot kstk) (__xam_co expr mid tot kstk))) ((or (equal hn \"bind\") (equal hn \"mv-let\")) (if (and (pairp args) (pairp (cdr args))) (__xam_ev (nth 1 args) lex 0 mid tot (cons (list 3 hd (car args) (cdr (cdr args)) (__xam_bind_ps (car args) lex)) kstk)) (__xam_co expr mid tot kstk))) ((equal hn \"lambda\") (if (pairp args) (let ((aft (cdr args)) (blex (__xam_bind_ps (car args) lex))) (if (and (pairp aft) (symbolp (car aft)) (equal (str (car aft)) \"->\") (pairp (cdr aft))) (__xam_ev_list (cdr (cdr aft)) blex mid tot (cons (list 1 (list hd (car args) (car aft) (nth 1 aft))) kstk)) (__xam_ev_list aft blex mid tot (cons (list 1 (list hd (car args))) kstk)))) (__xam_co expr mid tot kstk))) ((equal hn \"cond\") (__xam_ev_cond args lex mid tot (cons (list 1 (list hd)) kstk))) ((equal hn \"case\") (if (pairp args) (__xam_ev (car args) lex 0 mid tot (cons (list 4 hd (cdr args) lex) kstk)) (__xam_co expr mid tot kstk))) ((equal hn \"match\") (if (pairp args) (__xam_ev (car args) lex 0 mid tot (cons (list 7 hd (cdr args) lex) kstk)) (__xam_co expr mid tot kstk))) ((equal hn \"recv-match\") (__xam_ev_match args t lex mid tot (cons (list 1 (list hd)) kstk))) ((equal hn \"->>\") (if (pairp args) (__xam_ev (car args) lex 0 mid tot (cons (list 11 hd (cdr args) lex) kstk)) (__xam_co expr mid tot kstk))) ((and (pairp args) (or (equal hn \"if-some\") (equal hn \"when-some\") (equal hn \"if-match\") (equal hn \"when-match\"))) (let ((r (__xam_ev_bf hn hd args lex mid tot))) (__xam_co (car r) (nth 1 r) (nth 2 r) kstk))) (t (__xam_ev_list args lex mid tot (cons (list 1 (list hd)) kstk))))))))))\n",
                __th_44
            );
            let __th_46 = cons(
                "(def __xam_co (val mid tot kstk) (if (null kstk) (list val mid tot) (let* ((fr (car kstk)) (rem (cdr kstk)) (k (car fr))) (cond ((fx= k 0) (let ((nd (cons val (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev (car td) (nth 3 fr) 0 mid tot (cons (list 0 nd (cdr td) (nth 3 fr)) rem))))) ((fx= k 1) (__xam_co (append (nth 1 fr) val) mid tot rem)) ((fx= k 2) (__xam_ev_let_step (nth 1 fr) (cons (list (nth 5 fr) val) (nth 2 fr)) (nth 3 fr) (nth 4 fr) (nth 6 fr) (nth 7 fr) (nth 8 fr) mid tot rem)) ((fx= k 3) (__xam_ev_list (nth 3 fr) (nth 4 fr) mid tot (cons (list 1 (list (nth 1 fr) (nth 2 fr) val)) rem))) ((fx= k 4) (__xam_ev_case (nth 2 fr) (nth 3 fr) mid tot (cons (list 1 (list (nth 1 fr) val)) rem))) ((fx= k 5) (let ((nd (cons val (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (let ((cl (car td))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list cl (nth 3 fr) mid tot (cons (list 5 nd (cdr td) (nth 3 fr)) rem)) (__xam_co (append (reverse nd) td) mid tot rem)))))) ((fx= k 6) (let ((nd (cons (cons (nth 3 fr) val) (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (let ((cl (car td))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list (cdr cl) (nth 4 fr) mid tot (cons (list 6 nd (cdr td) (car cl) (nth 4 fr)) rem)) (__xam_co (append (reverse nd) td) mid tot rem)))))) ((fx= k 7) (__xam_ev_match (nth 2 fr) nil (nth 3 fr) mid tot (cons (list 1 (list (nth 1 fr) val)) rem))) ((fx= k 8) (__xam_ev_list (nth 5 fr) (nth 8 fr) mid tot (cons (list 9 (nth 1 fr) (nth 2 fr) (nth 3 fr) (list (nth 4 fr) val) (nth 6 fr) (nth 7 fr)) rem))) ((fx= k 9) (let* ((cl (cons (nth 3 fr) (append (nth 4 fr) val))) (nd (cons cl (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev_match_cl (car td) nd (cdr td) (nth 5 fr) (nth 6 fr) mid tot rem)))) ((fx= k 10) (__xam_ev_list (nth 4 fr) (nth 6 fr) mid tot (cons (list 9 (nth 1 fr) (nth 2 fr) (list (nth 3 fr) val) nil (nth 5 fr) (nth 6 fr)) rem))) ((fx= k 11) (let ((td (nth 2 fr))) (if (null td) (__xam_co (list (nth 1 fr) val) mid tot rem) (__xam_ev_tstep (car td) nil (cdr td) (nth 3 fr) mid tot (cons (list 1 (list (nth 1 fr) val)) rem))))) ((fx= k 12) (let* ((st (if (nth 4 fr) (cons (nth 3 fr) val) val)) (nd (cons st (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev_tstep (car td) nd (cdr td) (nth 5 fr) mid tot rem)))) ((fx= k 13) (__xam_qq_ev (nth 1 fr) (nth 2 fr) (nth 3 fr) mid tot (cons (list 14 val) rem))) ((fx= k 14) (__xam_co (cons (nth 1 fr) val) mid tot rem)) ((fx= k 15) (__xam_co (list (nth 1 fr) val) mid tot rem)) ((fx= k 17) (__xam_qq_vec (nth 1 fr) (nth 2 fr) (nth 3 fr) mid tot (cons (list 14 val) rem))) (t (let ((nd (cons val (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev_match_cl (car td) nd (cdr td) (nth 3 fr) (nth 4 fr) mid tot rem))))))))\n",
                __th_45
            );
            let __th_47 = cons(
                "(def __xam_exp_top_mac (f step mid tot lex) (if (and (pairp f) (symbolp (car f)) (__xam_is (string-downcase (str (car f))))) (cond ((fx< (__xam_len f 0) 0) (error (cat \"Malformed macro call: improper argument list in \" (str (car f))))) ((fx>= step 256) (error (cat \"Macro expansion depth limit exceeded in \" (str (car f))))) ((fx>= (car tot) 200000) (error \"Macro expansion count limit exceeded\")) (t (let* ((hn (string-downcase (str (car f)))) (cr (__xam_chk_out (__xam_call hn (cdr f) mid) (cdr f) mid hn (cdr tot)))) (__xam_exp_top_mac (__xam_mres_out (car cr) hn lex (cdr cr)) (fx+ step 1) (+ mid 1) (cons (fx+ (car tot) 1) (cdr cr)) lex)))) (list f mid tot)))\n",
                __th_46
            );
            let __th_48 = cons(
                "(def __xam_wrap_mtop_onto (own xs acc) (if (null xs) acc (__xam_wrap_mtop_onto own (cdr xs) (cons (list '__xa_mod_top own (car xs)) acc))))\n",
                __th_47
            );
            let __th_49 = cons(
                "(def __xam_exp_ps (ps lex mid tot acc) (if (null ps) (list (reverse acc) mid tot) (let ((p (car ps))) (if (and (pairp p) (fx= (__xam_len p 0) 3)) (let ((r (__xam_ev (nth 2 p) lex 0 mid tot nil))) (__xam_exp_ps (cdr ps) lex (nth 1 r) (nth 2 r) (cons (list (car p) (nth 1 p) (car r)) acc))) (__xam_exp_ps (cdr ps) lex mid tot (cons p acc))))))\n",
                __th_48
            );
            let __th_50 = cons(
                "(def __xam_has_res_l (stk) (if (null stk) nil (let ((x (car stk)) (rem (cdr stk))) (cond ((symbolp x) (if (equal (string-downcase (str x)) \"result\") t (__xam_has_res_l rem))) ((pairp x) (let ((hd (car x))) (if (and (symbolp hd) (or (equal (string-downcase (str hd)) \"quote\") (equal (string-downcase (str hd)) \"__xa_vec_lit\"))) (__xam_has_res_l rem) (__xam_has_res_l (cons (car x) (cons (cdr x) rem)))))) (t (__xam_has_res_l rem))))))\n",
                __th_49
            );
            let __th_51 = cons(
                "(def __xam_pred_head_p (p0) (and (pairp p0) (symbolp (car p0)) (let ((s (string-downcase (str (car p0))))) (or (equal s \"=\") (equal s \"<\") (equal s \">\") (equal s \"<=\") (equal s \">=\") (equal s \"fx=\") (equal s \"fx<\") (equal s \"fx>\") (equal s \"fx<=\") (equal s \"fx>=\") (equal s \"f64=\") (equal s \"f64<\") (equal s \"f64>\") (equal s \"f64<=\") (equal s \"f64>=\") (equal s \"and\") (equal s \"or\") (equal s \"not\") (equal s \"eq\") (equal s \"equal\") (equal s \"null\") (equal s \"pairp\") (equal s \"vecp\") (equal s \"pvecp\") (equal s \"mapp\") (equal s \"numberp\") (equal s \"stringp\") (equal s \"symbolp\") (equal s \"futurep\")))))\n",
                __th_50
            );
            let __th_52 = cons(
                "(def __xam_ret_ref_p (rt) (if (and (pairp rt) (fx= (__xam_len rt 0) 2) (pairp (nth 1 rt))) (let ((t0 (car rt)) (p0 (nth 1 rt))) (if (and (symbolp t0) (not (null t0))) (let ((ts (string-downcase (str t0)))) (cond ((or (equal ts \"values\") (equal ts \"fn\") (equal ts \"function\") (equal ts \"struct\") (equal ts \"?\") (equal ts \"tuple\") (equal ts \"record\") (equal ts \"!record\")) nil) ((or (equal ts \"list\") (equal ts \"vec\") (equal ts \"pvec\") (equal ts \"!vec\") (equal ts \"map\") (equal ts \"!map\") (equal ts \"pair\") (equal ts \"future\")) (or (__xam_has_res_l (list p0)) (__xam_pred_head_p p0))) (t t))) t)) nil))\n",
                __th_51
            );
            let __th_53 = cons(
                "(def __xam_exp_rest (rest lex mid tot) (cond ((and (pairp rest) (symbolp (car rest)) (equal (str (car rest)) \"->\") (pairp (cdr rest)) (pairp (cdr (cdr rest)))) (let* ((rt (nth 1 rest)) (aft (cdr (cdr rest))) (rt2 (if (__xam_ret_ref_p rt) (let ((r0 (__xam_ev (nth 1 rt) (map-put lex \"result\" t) 0 mid tot nil))) (list (list (car rt) (car r0)) (nth 1 r0) (nth 2 r0))) (list rt mid tot))) (rtv (car rt2)) (m1 (nth 1 rt2)) (t1 (nth 2 rt2))) (if (and (pairp aft) (__xam_cap_p (car aft)) (pairp (cdr aft))) (let ((r1 (__xam_ev_list (cdr aft) lex m1 t1 nil))) (list (cons (car rest) (cons rtv (cons (car aft) (car r1)))) (nth 1 r1) (nth 2 r1))) (let ((r1 (__xam_ev_list aft lex m1 t1 nil))) (list (cons (car rest) (cons rtv (car r1))) (nth 1 r1) (nth 2 r1)))))) ((and (pairp rest) (__xam_cap_p (car rest)) (pairp (cdr rest))) (let ((r1 (__xam_ev_list (cdr rest) lex mid tot nil))) (list (cons (car rest) (car r1)) (nth 1 r1) (nth 2 r1)))) (t (__xam_ev_list rest lex mid tot nil))))\n",
                __th_52
            );
            let __th_54 = cons(
                "(def __xam_tl (todo mid tot acc own) (if (null todo) (list (reverse acc) mid tot) (let ((f (car todo)) (rem (cdr todo))) (if (and (pairp f) (symbolp (car f))) (let ((hn (string-downcase (str (car f))))) (cond ((equal hn \"module\") (error \"Macro expansion cannot emit (module ...) declarations\")) ((equal hn \"import\") (error \"Macro expansion cannot emit (import ...) declarations\")) ((equal hn \"defmacro\") (if (and (pairp (cdr f)) (symbolp (nth 1 f)) (__xam_is (string-downcase (str (nth 1 f))))) (__xam_tl rem mid tot acc own) (if (and (__xam_has_mac f) (fx>= (__xam_len f 0) 4)) (let* ((lex (__xam_bind_ps (nth 2 f) (make-map))) (r (__xam_ev_list (cdr (cdr (cdr f))) lex mid tot nil))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (cons (car f) (cons (nth 1 f) (cons (nth 2 f) (car r)))) acc) own)) (__xam_tl rem mid tot (cons f acc) own)))) ((__xam_is hn) (let* ((r (__xam_exp_top_mac f 0 mid tot (__xam_ctx own))) (ef (car r)) (m1 (nth 1 r)) (t1 (nth 2 r))) (if (and (pairp ef) (symbolp (car ef)) (equal (string-downcase (str (car ef))) \"progn\") (fx>= (__xam_len ef 0) 1)) (__xam_tl (append (cdr ef) rem) m1 t1 acc own) (__xam_tl (cons ef rem) m1 t1 acc own)))) ((and (equal hn \"progn\") (fx>= (__xam_len f 0) 1)) (__xam_tl (append (cdr f) rem) mid tot acc own)) ((or (equal hn \"struct\") (equal hn \"defstruct\") (equal hn \"data\") (equal hn \"type\") (equal hn \"trait\") (equal hn \"export\") (equal hn \"extern-c\") (equal hn \"export-c\") (equal hn \"__xa_struct_meta\") (equal hn \"__xa_data_meta\") (equal hn \"__xa_mod_priv_meta\")) (__xam_tl rem mid tot (cons f acc) own)) ((null (__xam_has_mac f)) (__xam_tl rem mid tot (cons f acc) own)) ((and (equal hn \"impl\") (fx>= (__xam_len f 0) 2)) (let* ((r (__xam_tl (cdr (cdr f)) mid tot nil own))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (cons (car f) (cons (nth 1 f) (car r))) acc) own))) ((and (or (equal hn \"def\") (equal hn \"defun\") (equal hn \"def-\") (equal hn \"defun-local\")) (fx>= (__xam_len f 0) 4)) (let* ((ps (nth 2 f)) (lex (__xam_bind_ps ps (__xam_ctx (__xam_def_ctx own (nth 1 f))))) (pr (__xam_exp_ps ps lex mid tot nil)) (rr (__xam_exp_rest (cdr (cdr (cdr f))) lex (nth 1 pr) (nth 2 pr)))) (__xam_tl rem (nth 1 rr) (nth 2 rr) (cons (cons (car f) (cons (nth 1 f) (cons (car pr) (car rr)))) acc) own))) ((and (or (equal hn \"law\") (equal hn \"bidi-law\") (equal hn \"verify-theorem\")) (fx= (__xam_len f 0) 5)) (let* ((lex (__xam_bind_ps (nth 2 f) (__xam_ctx own))) (r1 (__xam_ev (nth 3 f) lex 0 mid tot nil)) (r2 (__xam_ev (nth 4 f) lex 0 (nth 1 r1) (nth 2 r1) nil))) (__xam_tl rem (nth 1 r2) (nth 2 r2) (cons (list (car f) (nth 1 f) (nth 2 f) (car r1) (car r2)) acc) own))) ((and (equal hn \"__xa_mod_top\") (fx= (__xam_len f 0) 3)) (let* ((own2 (nth 1 f)) (inn (nth 2 f)) (r (__xam_tl (list inn) mid tot nil own2))) (__xam_tl rem (nth 1 r) (nth 2 r) (__xam_wrap_mtop_onto own2 (car r) acc) own))) (t (let ((r (__xam_ev f (__xam_ctx own) 0 mid tot nil))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (car r) acc) own))))) (if (null (__xam_has_mac f)) (__xam_tl rem mid tot (cons f acc) own) (let ((r (__xam_ev f (__xam_ctx own) 0 mid tot nil))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (car r) acc) own)))))))\n",
                __th_53
            );
            let __th_55 = cons("(def __xam_top_loop (todo mid tot acc) (__xam_tl todo mid tot acc nil))\n", __th_54);
            let __th_56 = cons(
                "(def __xam_lsl (s i acc) (let ((j (string-find s \"/\" i))) (if (fx< j 0) acc (__xam_lsl s (fx+ j 1) j))))\n",
                __th_55
            );
            let __th_57 = cons(
                "(def __xam_def_ctx (own hdr) (if (not (null own)) own (let ((s (if (pairp hdr) (car hdr) hdr))) (if (or (null s) (null (symbolp s))) nil (let* ((nm (string-downcase (str s))) (i (__xam_lsl nm 0 -1))) (if (or (fx<= i 0) (fx= (string-find (cat nm \"/\") \"/\" (fx+ i 1)) (fx+ i 1)) (fx= (string-find nm \"__xam_\" 0) 0) (fx= (string-find nm \"__xa_mh_\" (fx+ i 1)) (fx+ i 1))) nil (sub nm 0 i)))))))\n",
                __th_56
            );
            let __th_58 = cons("(def __xam_ctx (m) (if (null m) (make-map) (map-put (make-map) 0 m)))\n", __th_57);
            let __th_59 = cons(
                "(def __xam_mrq (x stk mm) (cond ((pairp x) (let ((a (car x))) (cond ((pairp a) (__xam_mrq a (cons (cdr x) stk) mm)) ((and (symbolp a) (not (null a)) (not (null (__xam_mres_sym mm (string-downcase (str a)))))) t) (t (__xam_mrq (cdr x) stk mm))))) ((and (symbolp x) (not (null x)) (not (null (__xam_mres_sym mm (string-downcase (str x)))))) t) ((null stk) nil) (t (__xam_mrq (car stk) (cdr stk) mm))))\n",
                __th_58
            );
            let __th_60 = cons(
                "(def __xam_mres_out (ex hn lex gm) (let ((m (if (map-has lex 0) (map-get lex 0) nil))) (if (and (not (null m)) (equal m (__xam_mac_mod hn gm))) (let ((mm (__xam_mm m gm))) (if (__xam_mrq ex nil mm) (__xam_mr ex lex mm) ex)) ex)))\n",
                __th_59
            );
            let __th_61 = cons(
                "(def __xam_mr_sym (s sc m) (if (null s) s (let ((nm (string-downcase (str s)))) (if (map-has sc nm) s (let ((q (__xam_mres_sym m nm))) (if (null q) s q))))))\n",
                __th_60
            );
            let __th_62 = cons(
                "(def __xam_mr_opq (hn) (or (equal hn \"quote\") (equal hn \"__xa_vec_lit\") (equal hn \"unquote\") (equal hn \"unquote-splicing\") (equal hn \"struct\") (equal hn \"defstruct\") (equal hn \"data\") (equal hn \"type\") (equal hn \"trait\") (equal hn \"impl\") (equal hn \"defmacro\") (equal hn \"module\") (equal hn \"import\") (equal hn \"export\") (equal hn \"export-c\") (equal hn \"extern-c\") (equal hn \"law\") (equal hn \"bidi-law\") (equal hn \"verify-theorem\") (and (fx= (string-find hn \"__xa_\" 0) 0) (fx>= (string-find hn \"meta\" 0) 0))))\n",
                __th_61
            );
            let __th_63 = cons(
                "(def __xam_mr_spf (hn) (or (equal hn \"if\") (equal hn \"and\") (equal hn \"or\") (equal hn \"progn\") (equal hn \"values\") (equal hn \"with-arena\") (equal hn \"catch-return\") (equal hn \"return-val\") (equal hn \"future\") (equal hn \"->>\") (equal hn \"__xa_while\") (equal hn \"__xa_setq\")))\n",
                __th_62
            );
            let __th_64 = cons(
                "(def __xam_mr_ctr (hn) (or (equal hn \"requires\") (equal hn \"ensures\") (equal hn \"decreases\")))\n",
                __th_63
            );
            let __th_65 = cons(
                "(def __xam_mr_revon (racc tl) (if (null racc) tl (__xam_mr_revon (cdr racc) (cons (car racc) tl))))\n",
                __th_64
            );
            let __th_66 = cons(
                "(def __xam_mr_xr (rxs sc wk) (if (null rxs) wk (__xam_mr_xr (cdr rxs) sc (cons (list 0 (car rxs) sc) wk))))\n",
                __th_65
            );
            let __th_67 = cons("(def __xam_mr_xs (xs sc wk) (__xam_mr_xr (reverse xs) sc wk))\n", __th_66);
            let __th_68 = cons(
                "(def __xam_mr_pop (n vs acc) (if (fx<= n 0) (cons acc vs) (__xam_mr_pop (fx- n 1) (cdr vs) (cons (car vs) acc))))\n",
                __th_67
            );
            let __th_69 = cons(
                "(def __xam_mr_pr (rps psc wk) (if (null rps) wk (let ((p (car rps))) (__xam_mr_pr (cdr rps) psc (if (and (pairp p) (pairp (cdr p)) (pairp (cdr (cdr p)))) (cons (list 1 (car p)) (cons (list 1 (nth 1 p)) (cons (list 0 (nth 2 p) psc) (cons (list 1 (cdr (cdr (cdr p)))) (cons (list 4) (cons (list 4) (cons (list 4) wk))))))) (cons (list 1 p) wk))))))\n",
                __th_68
            );
            let __th_70 = cons(
                "(def __xam_mr_ps (ps psc wk) (if (fx< (__xam_len ps 0) 0) (cons (list 1 ps) wk) (__xam_mr_pr (reverse ps) psc (cons (list 2 (__xam_len ps 0) nil) wk))))\n",
                __th_69
            );
            let __th_71 = cons(
                "(def __xam_mr_rt (rt psc wk) (if (__xam_ret_ref_p rt) (cons (list 1 (car rt)) (cons (list 0 (nth 1 rt) (map-put psc \"result\" t)) (cons (list 2 2 nil) wk))) (cons (list 1 rt) wk)))\n",
                __th_70
            );
            let __th_72 = cons(
                "(def __xam_mr_cb (xs psc racc wk) (if (and (pairp xs) (pairp (cdr xs)) (pairp (car xs)) (symbolp (car (car xs))) (fx>= (__xam_len (car xs) 0) 1) (__xam_mr_ctr (string-downcase (str (car (car xs)))))) (__xam_mr_cb (cdr xs) psc (cons (list 6 (car xs) (if (equal (string-downcase (str (car (car xs)))) \"ensures\") (map-put psc \"result\" t) psc)) racc) wk) (__xam_mr_revon racc (__xam_mr_xs xs psc wk))))\n",
                __th_71
            );
            let __th_73 = cons(
                "(def __xam_mr_def (x sc wk) (if (fx< (__xam_len x 0) 3) (cons (list 1 x) wk) (let* ((ps (nth 2 x)) (psc (__xam_bind_ps ps sc)) (rest (cdr (cdr (cdr x)))) (hasr (and (pairp rest) (symbolp (car rest)) (equal (str (car rest)) \"->\") (pairp (cdr rest)) (pairp (cdr (cdr rest))))) (aft (if hasr (cdr (cdr rest)) rest)) (hasc (and (pairp aft) (__xam_cap_p (car aft)) (pairp (cdr aft)))) (tl (__xam_mr_cb (if hasc (cdr aft) aft) psc nil (cons (list 2 (__xam_len x 0) nil) wk))) (tl2 (if hasc (cons (list 1 (car aft)) tl) tl)) (tl3 (if hasr (cons (list 1 (car rest)) (__xam_mr_rt (nth 1 rest) psc tl2)) tl2))) (cons (list 1 (car x)) (cons (list 1 (nth 1 x)) (__xam_mr_ps ps psc tl3))))))\n",
                __th_72
            );
            let __th_74 = cons(
                "(def __xam_mr_lam (x sc wk) (if (fx< (__xam_len x 0) 2) (cons (list 1 x) wk) (let* ((ps (nth 1 x)) (psc (__xam_bind_ps ps sc)) (aft (cdr (cdr x))) (hasr (and (pairp aft) (symbolp (car aft)) (equal (str (car aft)) \"->\") (pairp (cdr aft)))) (tl (__xam_mr_xs (if hasr (cdr (cdr aft)) aft) psc (cons (list 2 (__xam_len x 0) nil) wk))) (tl2 (if hasr (cons (list 1 (car aft)) (cons (list 1 (nth 1 aft)) tl)) tl))) (cons (list 1 (car x)) (__xam_mr_ps ps psc tl2)))))\n",
                __th_73
            );
            let __th_75 = cons(
                "(def __xam_mr_bn (bs osc isstar nsc racc nb x wk) (if (null bs) (__xam_mr_revon racc (cons (list 2 nb nil) (__xam_mr_xs (cdr (cdr x)) nsc (cons (list 2 (__xam_len x 0) nil) wk)))) (let ((b (car bs))) (if (and (pairp b) (fx= (__xam_len b 0) 2)) (__xam_mr_bn (cdr bs) osc isstar (__xam_bind_one (car b) nsc) (cons (list 2 2 nil) (cons (list 0 (nth 1 b) (if isstar nsc osc)) (cons (list 1 (car b)) racc))) (fx+ nb 1) x wk) (__xam_mr_bn (cdr bs) osc isstar (__xam_bind_one b nsc) (cons (list 1 b) racc) (fx+ nb 1) x wk)))))\n",
                __th_74
            );
            let __th_76 = cons(
                "(def __xam_mr_let (x isstar sc wk) (if (or (fx< (__xam_len x 0) 2) (fx< (__xam_len (nth 1 x) 0) 0)) (cons (list 1 x) wk) (__xam_mr_bn (nth 1 x) sc isstar sc (list (list 1 (car x))) 0 x wk)))\n",
                __th_75
            );
            let __th_77 = cons(
                "(def __xam_mr_aft_p (pat) (and (pairp pat) (symbolp (car pat)) (not (null (car pat))) (equal (string-downcase (str (car pat))) \":after\") (pairp (cdr pat))))\n",
                __th_76
            );
            let __th_78 = cons(
                "(def __xam_mr_cl (cl sc mode wk) (cond ((fx< (__xam_len cl 0) 1) (cons (list 1 cl) wk)) ((fx= mode 0) (cons (list 5 cl sc) wk)) ((fx= mode 1) (cons (list 1 (car cl)) (__xam_mr_xs (cdr cl) sc (cons (list 2 (__xam_len cl 0) nil) wk)))) ((and (fx= mode 3) (__xam_mr_aft_p (car cl))) (cons (list 1 (car (car cl))) (cons (list 0 (nth 1 (car cl)) sc) (cons (list 1 (cdr (cdr (car cl)))) (cons (list 4) (cons (list 4) (__xam_mr_xs (cdr cl) sc (cons (list 2 (__xam_len cl 0) nil) wk)))))))) (t (cons (list 1 (car cl)) (__xam_mr_xs (cdr cl) (__xam_pat_lex (car cl) sc) (cons (list 2 (__xam_len cl 0) nil) wk))))))\n",
                __th_77
            );
            let __th_79 = cons(
                "(def __xam_mr_clr (rcls sc mode wk) (if (null rcls) wk (__xam_mr_clr (cdr rcls) sc mode (__xam_mr_cl (car rcls) sc mode wk))))\n",
                __th_78
            );
            let __th_80 = cons(
                "(def __xam_mr_sbn (bs osc nsc racc nb rest isif lenx wk) (if (null bs) (__xam_mr_revon racc (cons (list 2 nb nil) (if (and isif (pairp rest)) (cons (list 0 (car rest) nsc) (__xam_mr_xs (cdr rest) osc (cons (list 2 lenx nil) wk))) (__xam_mr_xs rest nsc (cons (list 2 lenx nil) wk))))) (let ((b (car bs))) (if (and (pairp b) (fx= (__xam_len b 0) 2)) (__xam_mr_sbn (cdr bs) osc (__xam_bind_one (car b) nsc) (cons (list 2 2 nil) (cons (list 0 (nth 1 b) nsc) (cons (list 1 (car b)) racc))) (fx+ nb 1) rest isif lenx wk) (__xam_mr_sbn (cdr bs) osc (__xam_bind_one b nsc) (cons (list 1 b) racc) (fx+ nb 1) rest isif lenx wk)))))\n",
                __th_79
            );
            let __th_81 = cons(
                "(def __xam_mr_some (x isif sc wk) (let ((lx (__xam_len x 0))) (if (or (fx< lx 3) (null (pairp (nth 1 x)))) (cons (list 1 x) wk) (let ((sp (nth 1 x)) (rest (cdr (cdr x)))) (cond ((and (symbolp (car sp)) (fx= (__xam_len sp 0) 2)) (let ((bsc (__xam_bind_one (car sp) sc))) (cons (list 1 (car x)) (cons (list 1 (car sp)) (cons (list 0 (nth 1 sp) sc) (cons (list 2 2 nil) (if (and isif (pairp rest)) (cons (list 0 (car rest) bsc) (__xam_mr_xs (cdr rest) sc (cons (list 2 lx nil) wk))) (__xam_mr_xs rest bsc (cons (list 2 lx nil) wk))))))))) ((fx>= (__xam_len sp 0) 0) (__xam_mr_sbn sp sc sc (list (list 1 (car x))) 0 rest isif lx wk)) (t (cons (list 1 x) wk)))))))\n",
                __th_80
            );
            let __th_82 = cons(
                "(def __xam_mr_ifm (x isif sc wk) (let ((lx (__xam_len x 0))) (if (fx< lx 4) (cons (list 1 x) wk) (let* ((pat (nth 1 x)) (psc (__xam_pat_lex pat sc)) (rest (cdr (cdr (cdr x))))) (cons (list 1 (car x)) (cons (list 1 pat) (cons (list 0 (nth 2 x) sc) (if (and isif (pairp rest)) (cons (list 0 (car rest) psc) (__xam_mr_xs (cdr rest) sc (cons (list 2 lx nil) wk))) (__xam_mr_xs rest psc (cons (list 2 lx nil) wk))))))))))\n",
                __th_81
            );
            let __th_83 = cons(
                "(def __xam_mr_form (x hn sc wk) (cond ((__xam_mr_opq hn) (cons (list 1 x) wk)) ((equal hn \"quasiquote\") (if (fx= (__xam_len x 0) 2) (cons (list 1 (car x)) (cons (list 3 (nth 1 x) 0 sc) (cons (list 2 2 nil) wk))) (cons (list 1 x) wk))) ((or (equal hn \"let\") (equal hn \"let*\") (equal hn \"par-let\")) (__xam_mr_let x (equal hn \"let*\") sc wk)) ((equal hn \"lambda\") (__xam_mr_lam x sc wk)) ((or (equal hn \"bind\") (equal hn \"mv-let\")) (if (fx>= (__xam_len x 0) 3) (cons (list 1 (car x)) (cons (list 1 (nth 1 x)) (cons (list 0 (nth 2 x) sc) (__xam_mr_xs (cdr (cdr (cdr x))) (__xam_bind_ps (nth 1 x) sc) (cons (list 2 (__xam_len x 0) nil) wk))))) (cons (list 1 x) wk))) ((or (equal hn \"if-some\") (equal hn \"when-some\")) (__xam_mr_some x (equal hn \"if-some\") sc wk)) ((or (equal hn \"if-match\") (equal hn \"when-match\")) (__xam_mr_ifm x (equal hn \"if-match\") sc wk)) ((or (equal hn \"def\") (equal hn \"defun\") (equal hn \"def-\") (equal hn \"defun-local\")) (__xam_mr_def x sc wk)) ((equal hn \"cond\") (cons (list 1 (car x)) (__xam_mr_clr (reverse (cdr x)) sc 0 (cons (list 2 (__xam_len x 0) nil) wk)))) ((or (equal hn \"case\") (equal hn \"match\")) (if (fx>= (__xam_len x 0) 2) (cons (list 1 (car x)) (cons (list 0 (nth 1 x) sc) (__xam_mr_clr (reverse (cdr (cdr x))) sc (if (equal hn \"case\") 1 2) (cons (list 2 (__xam_len x 0) nil) wk)))) (cons (list 1 x) wk))) ((equal hn \"recv-match\") (cons (list 1 (car x)) (__xam_mr_clr (reverse (cdr x)) sc 3 (cons (list 2 (__xam_len x 0) nil) wk)))) ((__xam_mr_spf hn) (cons (list 6 x sc) wk)) (t (cons (list 5 x sc) wk))))\n",
                __th_82
            );
            let __th_84 = cons(
                "(def __xam_mr_ex (x sc m wk) (cond ((symbolp x) (cons (list 1 (__xam_mr_sym x sc m)) wk)) ((or (null (pairp x)) (fx< (__xam_len x 0) 0)) (cons (list 1 x) wk)) ((or (null (car x)) (null (symbolp (car x)))) (cons (list 5 x sc) wk)) (t (__xam_mr_form x (string-downcase (str (car x))) sc wk))))\n",
                __th_83
            );
            let __th_85 = cons(
                "(def __xam_mr_qq (q d sc wk) (if (null (pairp q)) (cons (list 1 q) wk) (let* ((hd (car q)) (hn (if (and (symbolp hd) (not (null hd))) (string-downcase (str hd)) \"\")) (one (and (pairp (cdr q)) (null (cdr (cdr q)))))) (cond ((and one (or (equal hn \"unquote\") (equal hn \"unquote-splicing\"))) (cons (list 1 hd) (cons (if (fx= d 0) (list 0 (nth 1 q) sc) (list 3 (nth 1 q) (fx- d 1) sc)) (cons (list 2 2 nil) wk)))) ((and one (equal hn \"quasiquote\")) (cons (list 1 hd) (cons (list 3 (nth 1 q) (fx+ d 1) sc) (cons (list 2 2 nil) wk)))) (t (cons (list 3 hd d sc) (cons (list 3 (cdr q) d sc) (cons (list 4) wk))))))))\n",
                __th_84
            );
            let __th_86 = cons(
                "(def __xam_mr_run (wk vs m) (if (null wk) (car vs) (let* ((it (car wk)) (rem (cdr wk)) (k (car it))) (cond ((fx= k 0) (__xam_mr_run (__xam_mr_ex (nth 1 it) (nth 2 it) m rem) vs m)) ((fx= k 1) (__xam_mr_run rem (cons (nth 1 it) vs) m)) ((fx= k 2) (__xam_mr_run rem (__xam_mr_pop (nth 1 it) vs (nth 2 it)) m)) ((fx= k 3) (__xam_mr_run (__xam_mr_qq (nth 1 it) (nth 2 it) (nth 3 it) rem) vs m)) ((fx= k 4) (__xam_mr_run rem (cons (cons (car (cdr vs)) (car vs)) (cdr (cdr vs))) m)) ((fx= k 5) (__xam_mr_run (__xam_mr_xs (nth 1 it) (nth 2 it) (cons (list 2 (__xam_len (nth 1 it) 0) nil) rem)) vs m)) (t (__xam_mr_run (cons (list 1 (car (nth 1 it))) (__xam_mr_xs (cdr (nth 1 it)) (nth 2 it) (cons (list 2 (__xam_len (nth 1 it) 0) nil) rem))) vs m))))))\n",
                __th_85
            );
            let __th_87 = cons("(def __xam_mr (x sc m) (__xam_mr_run (list (list 0 x sc)) nil m))\n", __th_86);
            let __th_88 = cons(
                "(def __xam_expand_batch_l (pairs mid tot acc) (if (null pairs) (list (reverse acc) mid (car tot)) (let* ((p (car pairs)) (r (__xam_top_loop (list (cdr p)) mid tot nil))) (__xam_expand_batch_l (cdr pairs) (nth 1 r) (nth 2 r) (cons (cons (car p) (car r)) acc)))))\n",
                __th_87
            );
            let __th_89 = cons(
                "(def __xam_expand_batch (pairs start-id start-tot seed-mgs) (__xam_expand_batch_l pairs start-id (cons start-tot (__xam_gm0 (__xam_ids_put seed-mgs (__xam_mg_collect (list pairs) (make-map))))) nil))\n",
                __th_88
            );
            let __th_90 = cons(
                "(def __xam_flat_l (stk out) (if (null stk) out (let ((x (car stk)) (rem (cdr stk))) (cond ((pairp x) (__xam_flat_l (cons (cdr x) (cons (car x) rem)) (cons 0 out))) ((vecp x) (__xam_flat_l (__xam_push_vec x 0 (len x) rem) (cons (fx+ (len x) 1) out))) (t (__xam_flat_l rem (cons (list x) out)))))))\n",
                __th_89
            );
            cons(
                "(def __xam_expand_batch_flat (pairs start-id start-tot seed-mgs) (let ((r (__xam_expand_batch pairs start-id start-tot seed-mgs))) (list (__xam_flat_l (list (car r)) nil) (nth 1 r) (nth 2 r))))\n",
                __th_90
            )
        }
    )
}

/// True when the bytes of `s` from `i` to `n` are all ASCII digits.
pub fn xa_umac_digits_p(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else if ((al_at(s, i) >= 48) && (al_at(s, i) <= 57)) {
        xa_umac_digits_p(s, al_wrap((i + 1)), n)
    } else {
        None
    }
}

/// True for `__xam_m<digits>`, the name of a compiled user macro (xa-umac-compile-one).
pub fn xa_umac_mac_fn_name_p(nm: Val) -> Val {
    if (nm.len() > 7) {
        if ((&nm[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xam_m") {
            xa_umac_digits_p(nm, 7, nm.len())
        } else {
            None
        }
    } else {
        None
    }
}

/// True when `x` is a proper list headed by the symbol named `name` (lowercase).
pub fn xa_umac_shd_head_p(x: Val, name: Val) -> Val {
    if pairp(x) {
        if symbolp(head(x)) {
            if (!head(x).is_none()) {
                if al_truthy(&(xa_proper_list_p(x))) {
                    (string_downcase(head(x).to_string()) == name)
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

/// True when `ps` is a proper list of symbols (a parameter list).
pub fn xa_umac_shd_syms_p(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if (pairp(ps) && symbolp(head(ps))) {
        xa_umac_shd_syms_p(tail(ps))
    } else {
        None
    }
}

/// Add the lowercase names of the symbols of the list `ps` to the set `bnd`.
pub fn xa_umac_shd_bind(ps: Val, bnd: Val) -> Val {
    if pairp(ps).is_none() {
        bnd
    } else if (symbolp(head(ps)) && (!head(ps).is_none())) {
        xa_umac_shd_bind(tail(ps), xa_avl_put(string_downcase(head(ps).to_string()), true, bnd))
    } else {
        xa_umac_shd_bind(tail(ps), bnd)
    }
}

/// Add the lowercase binder names of the `(name init)` bindings `bs` to the set `bnd`.
pub fn xa_umac_shd_bind_bs(bs: Val, bnd: Val) -> Val {
    if bs.is_none() {
        bnd
    } else {
        xa_umac_shd_bind_bs(tail(bs), xa_umac_shd_bind(vec![head(head(bs))], bnd))
    }
}

/// True when `bs` is a proper list of `(name init)` bindings.
pub fn xa_umac_shd_bnds_ok_p(bs: Val) -> Val {
    if bs.is_none() {
        true
    } else if (pairp(bs) &&
        pairp(head(bs)) &&
        al_truthy(&(xa_proper_list_p(head(bs)))) &&
        (xa_list_len(head(bs)) == 2) &&
        symbolp(head(head(bs))) &&
        (!head(head(bs)).is_none())) {
        xa_umac_shd_bnds_ok_p(tail(bs))
    } else {
        None
    }
}

/// True when every clause of `cls` is a proper list of at least one form.
pub fn xa_umac_shd_cls_ok_p(cls: Val) -> Val {
    if cls.is_none() {
        true
    } else if (pairp(cls) && pairp(head(cls)) && al_truthy(&(xa_proper_list_p(head(cls))))) {
        xa_umac_shd_cls_ok_p(tail(cls))
    } else {
        None
    }
}

/// Reverse the list `racc` onto `tl`.
pub fn xa_umac_shd_revon(racc: Val, tl: Val) -> Val {
    if racc.is_none() {
        tl
    } else {
        xa_umac_shd_revon(tail(racc), cons(head(racc), tl))
    }
}

/// The `(0 x bnd)` work items of the expressions `xs`, in order, before `tail` (see xa-umac-shd-run).
pub fn xa_umac_shd_seq(xs: Val, bnd: Val, tail_2: Val) -> Val {
    if xs.is_none() {
        tail_2
    } else {
        xa_umac_shd_revon(xa_umac_shd_seq_rev(xs, bnd, None), tail_2)
    }
}

/// The `(0 x bnd)` work items of `xs` in reverse order.
pub fn xa_umac_shd_seq_rev(xs: Val, bnd: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_umac_shd_seq_rev(tail(xs), bnd, cons(vec![0, head(xs), bnd], acc))
    }
}

/// Work items rebuilding the `(name init)` bindings `bs` before `tail`: each initializer sees `bnd` plus, when `star`
/// (`let*`), the earlier binders.
pub fn xa_umac_shd_bwk(bs: Val, star: Val, bnd: Val, racc: Val, tail_2: Val) -> Val {
    if bs.is_none() {
        xa_umac_shd_revon(racc, tail_2)
    } else {
        let b = head(bs);
        xa_umac_shd_bwk(tail(bs), star, (if al_truthy(&(star)) { xa_umac_shd_bind(vec![head(b)], bnd) } else { bnd }), cons(vec![2, 2], cons(vec![0, nth(1, b), bnd], cons(vec![1, head(b)], racc))), tail_2)
    }
}

/// Work items rebuilding the clauses `cls` (all proper lists) before `tail`; with `keyed` (`case`) a clause's first
/// element is data.
pub fn xa_umac_shd_cls(rcls: Val, keyed: Val, bnd: Val, tail_2: Val) -> Val {
    if rcls.is_none() {
        tail_2
    } else {
        let cl = head(rcls);
        xa_umac_shd_cls(tail(rcls), keyed, bnd, if al_truthy(&(keyed)) {
            cons(vec![1, head(cl)], xa_umac_shd_seq(tail(cl), bnd, cons(vec![2, xa_list_len(cl)], tail_2)))
        } else {
            xa_umac_shd_seq(cl, bnd, cons(vec![2, xa_list_len(cl)], tail_2))
        })
    }
}

/// Queue the rewrite of expression `x` (local names `bnd` bound) onto `wk`. Calls of builtins, `__xam_` functions and
/// `__xa_b_` aliases and the forms `if`/`and`/`or`/`when`/`unless`/`progn`, `let`/`let*`/`par-let` with `(name init)`
/// bindings, `lambda` with a plain parameter list, `cond` and `case` are rewritten; a shadowed builtin head that no
/// local binds becomes its alias. Every other form is kept as written.
pub fn xa_umac_shd_ex(x: Val, bnd: Val, snames: Val, wk: Val) -> Val {
    if (pairp(x).is_none() ||
        symbolp(head(x)).is_none() ||
        head(x).is_none() ||
        xa_proper_list_p(x).is_none()) {
        cons(vec![1, x], wk)
    } else {
        let hn = string_downcase(head(x).to_string());
        let n = xa_list_len(x);
        if ((hn == "let") || (hn == "let*") || (hn == "par-let")) {
            if ((n >= 2) && al_truthy(&(xa_umac_shd_bnds_ok_p(nth(1, x))))) {
                cons(
                    vec![1, head(x)],
                    xa_umac_shd_bwk(nth(1, x), (hn == "let*"), bnd, None, cons(
                        vec![2, xa_list_len(nth(1, x))],
                        xa_umac_shd_seq(tail(tail(x)), xa_umac_shd_bind_bs(nth(1, x), bnd), cons(vec![2, n], wk))
                    ))
                )
            } else {
                cons(vec![1, x], wk)
            }
        } else if (hn == "lambda") {
            if ((n >= 2) &&
                al_truthy(&(xa_umac_shd_syms_p(nth(1, x)))) &&
                (!((n >= 3) && symbolp(nth(2, x)) && ((nth(2, x)).to_string() == "->")))) {
                cons(
                    vec![1, head(x)],
                    cons(
                        vec![1, nth(1, x)],
                        xa_umac_shd_seq(tail(tail(x)), xa_umac_shd_bind(nth(1, x), bnd), cons(vec![2, n], wk))
                    )
                )
            } else {
                cons(vec![1, x], wk)
            }
        } else if (hn == "cond") {
            if al_truthy(&(xa_umac_shd_cls_ok_p(tail(x)))) {
                cons(vec![1, head(x)], xa_umac_shd_cls(reverse(tail(x)), None, bnd, cons(vec![2, n], wk)))
            } else {
                cons(vec![1, x], wk)
            }
        } else if (hn == "case") {
            if ((n >= 2) && al_truthy(&(xa_umac_shd_cls_ok_p(tail(tail(x)))))) {
                cons(
                    vec![1, head(x)],
                    cons(
                        vec![0, nth(1, x), bnd],
                        xa_umac_shd_cls(reverse(tail(tail(x))), true, bnd, cons(vec![2, n], wk))
                    )
                )
            } else {
                cons(vec![1, x], wk)
            }
        } else if ((hn == "if") ||
            (hn == "and") ||
            (hn == "or") ||
            (hn == "when") ||
            (hn == "unless") ||
            (hn == "progn") ||
            al_truthy(&(xa_umac_xam_pfx_p(hn))) ||
            al_truthy(&(xa_bi_alias_p(hn))) ||
            (!xa_builtin_info(hn).is_none())) {
            cons(
                vec![
                    1,
                    if (al_truthy(&(xa_str_in_list_p(hn, snames))) && (xa_avl_get(hn, bnd)).is_none()) {
                        string_to_symbol(concat("__xa_b_", hn))
                    } else {
                        head(x)
                    }
                ],
                xa_umac_shd_seq(tail(x), bnd, cons(vec![2, n], wk))
            )
        } else {
            cons(vec![1, x], wk)
        }
    }
}

/// Explicit-stack engine of xa-umac-shield-forms: work item `(0 x bnd)` rewrites expression `x`, `(1 v)` pushes `v` and
/// `(2 n)` pops the last `n` values into one list; returns the final value.
pub fn xa_umac_shd_run(wk: Val, vs: Val, snames: Val) -> Val {
    if wk.is_none() {
        head(vs)
    } else {
        let it = head(wk);
        let k = head(it);
        if (k == 0) {
            xa_umac_shd_run(xa_umac_shd_ex(nth(1, it), nth(2, it), snames, tail(wk)), vs, snames)
        } else if (k == 1) {
            xa_umac_shd_run(tail(wk), cons(nth(1, it), vs), snames)
        } else {
            let pk = xa_umac_unflat_pop(nth(1, it), vs, None);
            xa_umac_shd_run(tail(wk), cons(head(pk), tail(pk)), snames)
        }
    }
}

/// The shielded expressions `xs` (local names `bnd` bound).
pub fn xa_umac_shd_exprs(xs: Val, bnd: Val, snames: Val) -> Val {
    xa_umac_shd_run(xa_umac_shd_seq(xs, bnd, vec![vec![2, xa_list_len(xs)]]), None, snames)
}

/// True when `bs` are the argument bindings of xa-umac-build-bnds: `(name (nth K __xam_args))` or
/// `(name (__xam_drop K __xam_args))`.
pub fn xa_umac_shd_argbs_p(bs: Val) -> Val {
    if bs.is_none() {
        true
    } else if (pairp(bs) &&
        pairp(head(bs)) &&
        al_truthy(&(xa_proper_list_p(head(bs)))) &&
        (xa_list_len(head(bs)) == 2) &&
        al_truthy(&({
            let e = nth(1, head(bs));
            if al_truthy(&(al_or(xa_umac_shd_head_p(e, "nth"), || xa_umac_shd_head_p(e, "__xam_drop")))) {
                (
                    (xa_list_len(e) == 3) &&
                    (
                        numberp(nth(1, e)) &&
                        (symbolp(nth(2, e)) && (string_downcase((nth(2, e)).to_string()) == "__xam_args"))
                    )
                )
            } else {
                None
            }
        }))) {
        xa_umac_shd_argbs_p(tail(bs))
    } else {
        None
    }
}

/// Shield the argument bindings `bs` (see xa-umac-shd-argbs-p).
pub fn xa_umac_shd_argbs(bs: Val, bnd: Val, snames: Val, acc: Val) -> Val {
    if bs.is_none() {
        reverse(acc)
    } else {
        xa_umac_shd_argbs(tail(bs), bnd, snames, cons(vec![head(head(bs)), head(xa_umac_shd_exprs(tail(head(bs)), bnd, snames))], acc))
    }
}

/// A compiled macro `(defun __xam_m<N> (__xam_args __xam_mid) (if CHECK ERROR INNER))` (xa-umac-compile-one): shield the
/// argument CHECK, the ERROR call and, when INNER is the argument `let` of xa-umac-build-bnds, its initializers; the macro
/// body (INNER or the body of that `let`) stays as written. Any other shape is returned as is.
pub fn xa_umac_shd_macfn(f: Val, bnd: Val, snames: Val) -> Val {
    let e = nth(3, f);
    if ((!(xa_list_len(f) == 4)) ||
        (xa_umac_shd_head_p(e, "if")).is_none() ||
        (!(xa_list_len(e) == 4))) {
        f
    } else {
        let in_ = nth(3, e);
        let in2 = if (al_truthy(&(xa_umac_shd_head_p(in_, "let"))) &&
                (xa_list_len(in_) == 3) &&
                pairp(nth(1, in_)) &&
                al_truthy(&(xa_umac_shd_argbs_p(nth(1, in_))))) {
            vec![head(in_), xa_umac_shd_argbs(nth(1, in_), bnd, snames, None), nth(2, in_)]
        } else {
            in_
        };
        let ce = xa_umac_shd_exprs(vec![nth(1, e), nth(2, e)], bnd, snames);
        vec![head(f), nth(1, f), nth(2, f), vec![head(e), head(ce), nth(1, ce), in2]]
    }
}

/// Shield one top-level form: a generated `__xam_` definition gets aliased builtin call heads (a compiled macro only
/// outside its body); every other form is returned as is.
pub fn xa_umac_shd_top(f: Val, snames: Val) -> Val {
    let hn = if (pairp(f) &&
            symbolp(head(f)) &&
            (!head(f).is_none()) &&
            pairp(tail(f)) &&
            pairp(tail(tail(f))) &&
            al_truthy(&(xa_proper_list_p(f)))) {
        string_downcase(head(f).to_string())
    } else {
        ""
    };
    let nm = if (((hn == "defun") || (hn == "def")) && symbolp(nth(1, f)) && (!((nth(1, f)).is_none()))) {
        string_downcase((nth(1, f)).to_string())
    } else {
        ""
    };
    let ps = (if (nm == "") { None } else { nth(2, f) });
    if (xa_umac_xam_pfx_p(nm).is_none() ||
        al_truthy(&(xa_mod_xam_mangled_p(nm))) ||
        xa_umac_shd_syms_p(ps).is_none()) {
        f
    } else if al_truthy(&(xa_umac_mac_fn_name_p(nm))) {
        xa_umac_shd_macfn(f, xa_umac_shd_bind(ps, None), snames)
    } else {
        cons(
            head(f),
            cons(
                nth(1, f),
                cons(ps, xa_umac_shd_exprs(tail(tail(tail(f))), xa_umac_shd_bind(ps, None), snames))
            )
        )
    }
}

/// Respell the call heads of the builtins `snames` the unit shadows in the generated `__xam_` definitions of the defmacro
/// expander's expanded scratch `forms` to their `__xa_b_` aliases (see the section comment).
pub fn xa_umac_shield_forms(forms: Val, snames: Val) -> Val {
    xa_umac_shd_top_loop(forms, snames, None)
}

/// Shield each top-level form of `forms` (xa-umac-shd-top).
pub fn xa_umac_shd_top_loop(forms: Val, snames: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        xa_umac_shd_top_loop(tail(forms), snames, cons(xa_umac_shd_top(head(forms), snames), acc))
    }
}

/// Build an AVL set of lowercase macro names ready to expand in the current wave.
pub fn xa_umac_ready_set(ready: Val, acc: Val) -> Val {
    if ready.is_none() {
        acc
    } else {
        let mn = string_downcase((nth(1, head(ready))).to_string());
        xa_umac_ready_set(tail(ready), xa_avl_put(mn, true, acc))
    }
}

/// Set ASCII first-byte bit `c` in 61-bit-fixnum-safe triple mask `#(m0 m1 m2 hi-p)`.
// local
fn xa_umac_mask_add_byte(c: Val, m0: Val, m1: Val, m2: Val, hi: Val) -> Val {
    if (c < 60) {
        vec![(m0 | al_wrap((1 << (c & 63)))), m1, m2, hi]
    } else if (c < 120) {
        vec![m0, (m1 | al_wrap((1 << (al_wrap((c - 60)) & 63)))), m2, hi]
    } else if (c < 128) {
        vec![m0, m1, (m2 | al_wrap((1 << (al_wrap((c - 120)) & 63)))), hi]
    } else {
        vec![m0, m1, m2, true]
    }
}

/// Build `#(rset m0 m1 m2 hi lmask lm0 lm1 lm2 lhi)` pre-filter matching length, first byte, and last byte of `ready` macros.
// local
fn xa_umac_build_rmeta(ready: Val, rset: Val, m0: Val, m1: Val, m2: Val, hi: Val) -> Val {
    xa_umac_build_rmeta_ex(ready, rset, m0, m1, m2, hi, 0, 0, 0, 0, None)
}

/// Test whether symbol `s` could match `rmeta`, rejecting non-matching length, first byte, or last byte without hashing `rset`.
// local
fn xa_umac_sym_in_rmeta_p(s: Val, rmeta: Val) -> Val {
    let raw = s.to_string();
    let n = raw.len();
    if (n == 0) {
        xa_sb_has_p("", al_at(rmeta, 0))
    } else if ((al_at(rmeta, 5) & al_wrap((1 << ((if (n < 60) { n } else { 60 }) & 63)))) == 0) {
        None
    } else {
        let c = al_at(raw, 0);
        let cand1 = (if (c < 60) { (!((al_at(rmeta, 1) & al_wrap((1 << (c & 63)))) == 0)) } else { (if (c < 120) { (!((al_at(rmeta, 2) & al_wrap((1 << (al_wrap((c - 60)) & 63)))) == 0)) } else { (if (c < 128) { (!((al_at(rmeta, 3) & al_wrap((1 << (al_wrap((c - 120)) & 63)))) == 0)) } else { al_at(rmeta, 4) }) }) });
        if (!al_truthy(&(cand1))) {
            None
        } else {
            let lc = al_at(raw, al_wrap((n - 1)));
            let cand2 = (if (lc < 60) { (!((al_at(rmeta, 6) & al_wrap((1 << (lc & 63)))) == 0)) } else { (if (lc < 120) { (!((al_at(rmeta, 7) & al_wrap((1 << (al_wrap((lc - 60)) & 63)))) == 0)) } else { (if (lc < 128) { (!((al_at(rmeta, 8) & al_wrap((1 << (al_wrap((lc - 120)) & 63)))) == 0)) } else { al_at(rmeta, 9) }) }) });
            if al_truthy(&(cand2)) {
                let rset = al_at(rmeta, 0);
                al_or(
                    xa_sb_has_p(raw, rset),
                    || if al_truthy(&(xa_str_has_upper_p(raw, 0, n))) {
                        xa_sb_has_p(string_downcase(raw), rset)
                    } else {
                        None
                    }
                )
            } else {
                None
            }
        }
    }
}

/// Fast first-byte-filtered cdr-spine scan checking whether `x` mentions any macro in `rmeta`.
// local
fn xa_umac_mentions_fast_spine(x: Val, rem: Val, rmeta: Val) -> Val {
    if pairp(x) {
        let hd = head(x);
        let tl = tail(x);
        if pairp(hd) {
            xa_umac_mentions_fast_spine(hd, (if tl.is_none() { rem } else { cons(tl, rem) }), rmeta)
        } else if (symbolp(hd) && al_truthy(&(xa_umac_sym_in_rmeta_p(hd, rmeta)))) {
            true
        } else {
            xa_umac_mentions_fast_spine(tl, rem, rmeta)
        }
    } else if (symbolp(x) && al_truthy(&(xa_umac_sym_in_rmeta_p(x, rmeta)))) {
        true
    } else if rem.is_none() {
        None
    } else {
        xa_umac_mentions_fast_spine(head(rem), tail(rem), rmeta)
    }
}

/// Scan one cdr spine for macro name mentions, queuing only nested pairs.
pub fn xa_umac_mentions_spine(x: Val, rem: Val, rset: Val) -> Val {
    if pairp(x) {
        let hd = head(x);
        if pairp(hd) {
            xa_umac_mentions_spine(hd, cons(tail(x), rem), rset)
        } else if (symbolp(hd) && al_truthy(&(xa_sb_has_p(string_downcase(hd.to_string()), rset)))) {
            true
        } else {
            xa_umac_mentions_spine(tail(x), rem, rset)
        }
    } else if (symbolp(x) && al_truthy(&(xa_sb_has_p(string_downcase(x.to_string()), rset)))) {
        true
    } else {
        xa_umac_mentions_any(rem, rset)
    }
}

/// Fast pre-filter checking whether a top-level form mentions any macro name in `rset` before shipping it to the sandbox.
pub fn xa_umac_mentions_any(stk: Val, rset: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        xa_umac_mentions_spine(head(stk), tail(stk), rset)
    }
}

/// First-byte-filtered partition loop avoiding `string-downcase` on 95%+ of AST symbols.
// local
fn xa_umac_partition_fast(forms: Val, rmeta: Val, idx: Val, skel: Val, work: Val) -> Val {
    if forms.is_none() {
        cons(reverse(skel), reverse(work))
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (al_eq(head(f), sym("defmacro")) || (string_downcase(head(f).to_string()) == "defmacro")) &&
            pairp(tail(f)) &&
            symbolp(nth(1, f)) &&
            al_truthy(&(xa_umac_sym_in_rmeta_p(nth(1, f), rmeta)))) {
            xa_umac_partition_fast(tail(forms), rmeta, idx, skel, work)
        } else if al_truthy(&(xa_umac_mentions_fast_spine(f, None, rmeta))) {
            xa_umac_partition_fast(tail(forms), rmeta, al_wrap((idx + 1)), cons(cons(sym("slot"), idx), skel), cons(cons(idx, f), work))
        } else {
            xa_umac_partition_fast(tail(forms), rmeta, idx, cons(cons(sym("keep"), f), skel), work)
        }
    }
}

/// Partition program forms into untouched `(keep . form)` entries, dropped ready `defmacro`s, and `(idx . form)` sandbox work items.
pub fn xa_umac_partition(forms: Val, rset: Val, idx: Val, skel: Val, work: Val) -> Val {
    if forms.is_none() {
        cons(reverse(skel), reverse(work))
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (string_downcase(head(f).to_string()) == "defmacro") &&
            pairp(tail(f)) &&
            symbolp(nth(1, f)) &&
            (!((xa_avl_get(string_downcase((nth(1, f)).to_string()), rset)).is_none()))) {
            xa_umac_partition(tail(forms), rset, idx, skel, work)
        } else if al_truthy(&(xa_umac_mentions_any(vec![f], rset))) {
            xa_umac_partition(tail(forms), rset, (idx + 1), cons(cons(sym("slot"), idx), skel), cons(cons(idx, f), work))
        } else {
            xa_umac_partition(tail(forms), rset, idx, cons(cons(sym("keep"), f), skel), work)
        }
    }
}

/// Take up to `n` work items from the front of the macro-expansion queue for one sandbox batch.
pub fn xa_umac_take_n(xs: Val, n: Val, acc: Val) -> Val {
    if (xs.is_none() || (n <= 0)) {
        cons(reverse(acc), xs)
    } else {
        xa_umac_take_n(tail(xs), (n - 1), cons(head(xs), acc))
    }
}

/// Record expanded `(idx . forms)` results returned by one sandbox batch into the splice lookup AVL map.
pub fn xa_umac_put_batch(pairs: Val, amap: Val) -> Val {
    if pairs.is_none() {
        amap
    } else {
        let p = head(pairs);
        xa_umac_put_batch(tail(pairs), xa_avl_put(head(p).to_string(), tail(p), amap))
    }
}

/// Reconstruct the full program form list by splicing expanded sandbox results back into the skeleton order.
pub fn xa_umac_splice_skel(skel: Val, amap: Val, acc: Val) -> Val {
    if skel.is_none() {
        reverse(acc)
    } else {
        let it = head(skel);
        if al_eq(head(it), sym("keep")) {
            xa_umac_splice_skel(tail(skel), amap, cons(tail(it), acc))
        } else {
            let hit = xa_avl_get(tail(it).to_string(), amap);
            xa_umac_splice_skel(tail(skel), amap, xa_rev_prepend((if hit.is_none() { None } else { tail(hit) }), acc))
        }
    }
}

/// Detect sandbox OOM errors so `xa-umac-exec-batches` can halve the batch size and retry.
pub fn xa_umac_is_oom_err_p(msg: Val) -> Val {
    (stringp(msg) && (msg == "Sandbox memory limit exceeded"))
}

/// Compile-time CPU budget for macro expansion. Every sandbox batch (at most 512 top-level forms) gets
/// xa-umac-batch-fuel (5e7, the runaway-expansion guard) plus xa-umac-site-fuel (1e6) per macro CALL (macro name in
/// head position outside quoted data) in the batch, at most xa-umac-pair-fuel (3e4) per code pair of the batch (so the
/// bonus is also bounded by the source size); each batch also credits that same allowance to the per-compilation pool, which starts at
/// xa-umac-total-fuel (2e8) and is capped at xa-umac-fuel-cap (1e9). So the total scales with the number of macro
/// call sites. Compiling src/xa_compiler_all.aln needs 2.4e6 steps in total (5.5e5 in the largest batch).
pub fn xa_umac_batch_fuel() -> Val {
    50000000
}

/// Return the initial per-compilation macro-expansion CPU step pool (2e8 steps).
pub fn xa_umac_total_fuel() -> Val {
    200000000
}

/// Return the per-macro-call-site fuel allowance (1e6 steps) added to each batch and the total pool.
pub fn xa_umac_site_fuel() -> Val {
    1000000
}

/// Return the hard upper cap (1e9 steps) on the per-compilation macro-expansion fuel pool.
pub fn xa_umac_fuel_cap() -> Val {
    1000000000
}

/// Return the per-code-pair fuel cap (3e4 steps) bounding the macro-site bonus by batch source size.
pub fn xa_umac_pair_fuel() -> Val {
    30000
}

/// Detect sandbox fuel exhaustion errors to report a clear macro step-budget message when the total pool runs dry.
pub fn xa_umac_fuel_err_p(msg: Val) -> Val {
    (stringp(msg) && (msg == "Sandbox fuel limit exceeded"))
}

/// Strip lexical environments from `(expr . lex)` quasiquote-unquote pairs for macro call-site counting.
pub fn xa_umac_unq_forms(ents: Val, acc: Val) -> Val {
    if ents.is_none() {
        acc
    } else {
        xa_umac_unq_forms(tail(ents), cons(head(head(ents)), acc))
    }
}

/// (calls . pairs) of a batch: macro-name occurrences in CALL position outside quote/quasiquote data (the unquote
/// operands of a quasiquote are code), and the number of code pairs (the source size the per-call bonus is bounded by)
pub fn xa_umac_count_sites(stk: Val, rset: Val, n: Val, p: Val) -> Val {
    if stk.is_none() {
        cons(n, p)
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if pairp(x).is_none() {
            xa_umac_count_sites(rem, rset, n, p)
        } else {
            let hd = head(x);
            if (symbolp(hd) &&
                ((string_downcase(hd.to_string()) == "quote") ||
                    (string_downcase(hd.to_string()) == "__xa_vec_lit"))) {
                xa_umac_count_sites(rem, rset, n, (p + 1))
            } else if (symbolp(hd) &&
                (string_downcase(hd.to_string()) == "quasiquote") &&
                pairp(tail(x)) &&
                tail(tail(x)).is_none()) {
                xa_umac_count_sites(xa_umac_unq_forms(xa_umac_push_qq_unq(vec![cons(nth(1, x), 0)], None, None), rem), rset, n, (p + 1))
            } else {
                xa_umac_count_sites(xa_mod_push_any(x, rem), rset, if (symbolp(hd) && (!((xa_avl_get(string_downcase(hd.to_string()), rset)).is_none()))) {
                    (n + 1)
                } else {
                    n
                }, (p + 1))
            }
        }
    }
}

/// Compute a batch's dynamic fuel bonus as `min(calls * site_fuel, pairs * pair_fuel)`.
pub fn xa_umac_allow(stk: Val, rset: Val) -> Val {
    let cp = xa_umac_count_sites(stk, rset, 0, 0);
    let a = (xa_umac_site_fuel() * head(cp));
    let b = (xa_umac_pair_fuel() * tail(cp));
    if (a < b) {
        a
    } else {
        b
    }
}

/// Cold-bootstrap host probe: the Stage-0 VM's `xa-jit-sandbox-stats` is plain `xa-jit-sandbox` (2-slot `#(tag val)`),
/// while every native result carries stats, even the `#(err msg 0 0 ns)` a NUL in the name returns before any compile.
// !caps: !jit
pub fn xa_umac_stage0_host_p() -> Val {
    ((xa_jit_sandbox_stats(None, concat("__xam_probe", bytes_byte(0)), None, "none", 1, 1)).len() == 2)
}

/// Caps of the expander's scratch sandbox: the non-forgeable `xa-macro-scratch-caps` marker on native hosts, else "none"
/// on the Stage-0 VM, whose interpreted sandbox takes only caps strings and never type-checks (the marker is moot).
// !caps: !jit
pub fn xa_umac_scratch_caps() -> Val {
    if al_truthy(&(xa_umac_stage0_host_p())) {
        "none"
    } else {
        xa_macro_scratch_caps()
    }
}

/// One expansion attempt of walker entry `fn` within `min(avail, blim)` steps (a step-budget error when none are left).
// !caps: !jit
pub fn xa_umac_run_batch(bundle: Val, fn_: Val, args: Val, avail: Val, blim: Val) -> Val {
    let cap = (if (avail < blim) { avail } else { blim });
    if (cap <= 0) {
        vec![sym("err"), "Macro expansion step budget exceeded", 0, 0]
    } else {
        xa_jit_sandbox_stats(bundle, fn_, args, xa_umac_scratch_caps(), 67108864, cap)
    }
}

/// Steps a sandbox result reports in its stats slot 2 (0 for the Stage-0 VM's plain `#(tag val)` results).
pub fn xa_umac_res_used(res: Val) -> Val {
    if (vecp(res) && (res.len() > 2) && numberp(al_at(res, 2))) {
        al_at(res, 2)
    } else {
        0
    }
}

/// The sandbox result copy refuses values nested deeper than 256 levels; the batch is then rerun flat.
pub fn xa_umac_depth_err_p(msg: Val) -> Val {
    (
        stringp(msg) &&
        ((msg == "Maximum recursion depth exceeded") || (msg == "Maximum recursion depth exceeded\n"))
    )
}

/// Pop `n` decoder stack values: `(values-in-push-order . rest-of-stack)`.
pub fn xa_umac_unflat_pop(n: Val, vs: Val, acc: Val) -> Val {
    if (n <= 0) {
        cons(acc, vs)
    } else {
        xa_umac_unflat_pop((n - 1), tail(vs), cons(head(vs), acc))
    }
}

/// Decode the postfix tokens of `__xam_flat_l` (`(x)` pushes atom x, 0 conses the top two values, n >= 1 packs the
/// top n - 1 into a vector) on an explicit stack, so any nesting depth rebuilds without native recursion.
pub fn xa_umac_unflat_loop(toks: Val, vs: Val) -> Val {
    if toks.is_none() {
        head(vs)
    } else if pairp(head(toks)) {
        xa_umac_unflat_loop(tail(toks), cons(head(head(toks)), vs))
    } else if (head(toks) == 0) {
        xa_umac_unflat_loop(tail(toks), cons(cons(head(tail(vs)), head(vs)), tail(tail(vs))))
    } else {
        let pk = xa_umac_unflat_pop((head(toks) - 1), vs, None);
        xa_umac_unflat_loop(tail(toks), cons(apply(vec, head(pk)), tail(pk)))
    }
}

/// Run macro-expansion batches inside capability-free (`xa-umac-scratch-caps`) `xa-jit-sandbox-stats`, halving batch
/// size on OOM, rerunning too deeply nested results flat (`__xam_expand_batch_flat`), and accounting fuel.
// !caps: !jit
pub fn xa_umac_exec_batches(bundle: Val, work: Val, cur_id: Val, cur_tot: Val, amap: Val, first_p: Val, bsize: Val, left: Val, rset: Val, seed_mgs: Val) -> Val {
    if (work.is_none() && first_p.is_none()) {
        cons(true, vec![amap, cur_id, cur_tot, left])
    } else {
        let tk = xa_umac_take_n(work, bsize, None);
        let chunk = head(tk);
        let rem = tail(tk);
        let allow = xa_umac_allow(vec![chunk], rset);
        let avail = {
            let a = (left + allow);
            if (a < xa_umac_fuel_cap()) {
                a
            } else {
                xa_umac_fuel_cap()
            }
        };
        let blim = (xa_umac_batch_fuel() + allow);
        let args = vec![chunk, cur_id, cur_tot, seed_mgs];
        let res0 = xa_umac_run_batch(bundle, "__xam_expand_batch", args, avail, blim);
        let used0 = xa_umac_res_used(res0);
        let flat_p = (if (!(al_at(res0, 0) == sym("ok"))) { xa_umac_depth_err_p(al_at(res0, 1)) } else { None });
        let avail1 = (if al_truthy(&(flat_p)) { (avail - used0) } else { avail });
        let res1 = if al_truthy(&(flat_p)) {
            xa_umac_run_batch(bundle, "__xam_expand_batch_flat", args, avail1, blim)
        } else {
            res0
        };
        let res = if (al_truthy(&(flat_p)) && (al_at(res1, 0) == sym("ok"))) {
            vec![sym("ok"), cons(xa_umac_unflat_loop(head(al_at(res1, 1)), None), tail(al_at(res1, 1)))]
        } else {
            res1
        };
        let used = (if al_truthy(&(flat_p)) { (used0 + xa_umac_res_used(res1)) } else { used0 });
        let left2 = (avail - used);
        if (!(al_at(res, 0) == sym("ok"))) {
            let emsg0 = (if stringp(al_at(res, 1)) { al_at(res, 1) } else { format_sexp(al_at(res, 1)) });
            let emsg = if (al_truthy(&(xa_umac_fuel_err_p(emsg0))) && (avail1 < blim)) {
                "Macro expansion step budget exceeded"
            } else {
                emsg0
            };
            let clen = xa_list_len(chunk);
            if ((clen > 1) && al_truthy(&(xa_umac_is_oom_err_p(emsg)))) {
                xa_umac_exec_batches(bundle, work, cur_id, cur_tot, amap, first_p, al_div(clen, 2), left2, rset, seed_mgs)
            } else {
                cons(None, emsg)
            }
        } else {
            let out = al_at(res, 1);
            let pairs = nth(0, out);
            let nid = nth(1, out);
            let ntot = nth(2, out);
            let amap2 = xa_umac_put_batch(pairs, amap);
            let seed2 = if rem.is_none() {
                seed_mgs
            } else {
                xa_umac_mg_uniq_loop(vec![pairs], xa_umac_list_to_avl(seed_mgs, None), seed_mgs)
            };
            xa_umac_exec_batches(bundle, rem, nid, ntot, amap2, None, bsize, left2, rset, seed2)
        }
    }
}

/// Tail-recursive worklist loop checking top-level, `module`, and `progn` forms for forbidden `__xam_*` definitions.
pub fn xa_umac_chk_no_xam_defs_loop(stk: Val) -> Val {
    if pairp(stk).is_none() {
        true
    } else {
        let f = head(stk);
        let rem = tail(stk);
        if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) {
                let fn_ = xa_def_hdr_name(nth(1, f));
                if ((!fn_.is_none()) && al_truthy(&(xa_umac_xam_pfx_p(fn_.to_string())))) {
                    panic!("{}", concat("Forbidden internal macro symbol in user code: ", fn_.to_string()));
                } else {
                    xa_umac_chk_no_xam_defs_loop(rem)
                }
            } else if ((hn == "module") && pairp(tail(tail(f)))) {
                xa_umac_chk_no_xam_defs_loop(xa_mod_push_any(tail(tail(f)), rem))
            } else if (hn == "progn") {
                xa_umac_chk_no_xam_defs_loop(xa_mod_push_any(tail(f), rem))
            } else if ((hn == "__xa_mod_top") && pairp(tail(tail(f)))) {
                xa_umac_chk_no_xam_defs_loop(cons(nth(2, f), rem))
            } else {
                xa_umac_chk_no_xam_defs_loop(rem)
            }
        } else {
            xa_umac_chk_no_xam_defs_loop(rem)
        }
    }
}

/// A user program may not define names in the expander's reserved __xam_ namespace (they would shadow the sandbox
/// walker's helpers) nor hide a `defmacro` in a (progn ...); matches alien-eval's checks and messages.
pub fn xa_umac_chk_no_xam_defs(forms: Val) -> Val {
    let _pg = xa_umac_chk_progn_defmacro_loop(xa_umac_tag_forms(forms, None, None));
    xa_umac_chk_no_xam_defs_loop(forms)
}

/// Push each form of a proper or dotted list onto `stk` as `(in-progn . form)` for `xa-umac-chk-progn-defmacro-loop`.
pub fn xa_umac_tag_forms(xs: Val, in_pg: Val, stk: Val) -> Val {
    if pairp(xs) {
        xa_umac_tag_forms(tail(xs), in_pg, cons(cons(in_pg, head(xs)), stk))
    } else if xs.is_none() {
        stk
    } else {
        cons(cons(in_pg, xs), stk)
    }
}

/// `defmacro`, `trait`, and `impl` are collected only at top level (or, for `defmacro`, directly in a module body), so
/// one inside a user-written `(progn ...)` would silently be dropped or diverge from `alien-eval`: reject it up front
/// (macro-emitted progns are spliced and collected later).
pub fn xa_umac_chk_progn_defmacro_loop(stk: Val) -> Val {
    if pairp(stk).is_none() {
        true
    } else {
        let it = head(stk);
        let f = tail(it);
        let rem = tail(stk);
        if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            let hn = string_downcase(head(f).to_string());
            if (al_truthy(&(head(it))) && (hn == "defmacro")) {
                panic!("{}", concat("defmacro must be a top-level form, not inside (progn ...): ", format_sexp(nth(1, f))));
            } else if (al_truthy(&(head(it))) && ((hn == "trait") || (hn == "impl"))) {
                panic!("{}", concat("Trait error: ", concat(hn, " must be a top-level form, not inside (progn ...)")));
            } else if ((hn == "module") && pairp(tail(tail(f)))) {
                xa_umac_chk_progn_defmacro_loop(xa_umac_tag_forms(tail(tail(f)), head(it), rem))
            } else if (hn == "progn") {
                xa_umac_chk_progn_defmacro_loop(xa_umac_tag_forms(tail(f), true, rem))
            } else {
                xa_umac_chk_progn_defmacro_loop(rem)
            }
        } else {
            xa_umac_chk_progn_defmacro_loop(rem)
        }
    }
}

/// Pre-validate user forms before macro expansion, reusing fused prescan flags `pf` (`>= 0`) to skip absent passes.
// local
fn xa_umac_prep_opts_pf(forms0: Val, allow_stash: Val, ifm: Val, pf: i64) -> Val {
    let forms = (if ((pf >= 0) && ((pf & 1) == 0)) { forms0 } else { xa_norm_vec_lits(forms0) });
    let _chk = if ((pf >= 0) && ((pf & 2) == 0)) {
        true
    } else {
        xa_check_no_internal_syms_only_opts(forms, allow_stash)
    };
    let _chkx = xa_umac_chk_no_xam_defs(forms);
    let _nchk = (if ((pf >= 0) && ((pf & 4) == 0)) { true } else { xa_mod_chk_nested_modimp(forms) });
    let hasm = (if ((pf >= 0) && ((pf & 8) == 0)) { None } else { xa_mod_has_forms_p(forms) });
    let mres = (if al_truthy(&(hasm)) { xa_expand_modules_if_ext(forms, ifm) } else { cons(forms, None) });
    let mforms = head(mres);
    let imp_unqual = tail(mres);
    let _pchk = (if al_truthy(&(hasm)) { xa_mod_enforce_privs(mforms) } else { None });
    let _clash = xa_umac_chk_fn_macro_clash(mforms, xa_umac_top_macro_names(mforms, None));
    let _tmc = xa_tr_chk_macro_collide(mforms, ifm);
    let max_mg = if ((!al_truthy(&(hasm))) && (pf >= 0) && ((pf & 32) == 0)) {
        -1
    } else {
        xa_umac_max_mg_loop(vec![mforms], -1)
    };
    let start_id = (if (max_mg < 0) { 1 } else { (max_mg + 1) });
    let scope = (if al_truthy(&(hasm)) { xa_mod_scope_bind_map(forms, ifm) } else { None });
    vec![hasm, mforms, start_id, imp_unqual, scope, (max_mg < 0)]
}

/// Pre-validate user forms before macro expansion (normalize vec lits, check reserved symbols, expand modules,
/// check fn/macro clashes and trait-method/macro clashes), optionally allowing host stash ops in trusted evaluator
/// builds; returns `(hasm mforms start-id imp-unqual)`.
pub fn xa_umac_prep_opts(forms0: Val, allow_stash: Val, ifm: Val) -> Val {
    xa_umac_prep_opts_pf(forms0, allow_stash, ifm, -1)
}

/// Pre-validate user forms before macro expansion (normalize vec lits, check reserved symbols, expand modules, check fn/macro clashes).
pub fn xa_umac_prep(forms0: Val) -> Val {
    xa_umac_prep_opts(forms0, None, None)
}

/// Collect all top-level `defmacro` names into an AVL set for function/macro name-clash checking.
pub fn xa_umac_top_macro_names(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        if (al_truthy(&(xa_umac_form_is_defmacro_p(f))) && pairp(tail(f)) && symbolp(nth(1, f))) {
            xa_umac_top_macro_names(tail(forms), xa_avl_put(string_downcase((nth(1, f)).to_string()), true, acc))
        } else {
            xa_umac_top_macro_names(tail(forms), acc)
        }
    }
}

/// Reject programs that define the same name as both a function and a macro.
pub fn xa_umac_chk_fn_macro_clash(forms: Val, mset: Val) -> Val {
    if forms.is_none() {
        true
    } else {
        let f = head(forms);
        let fn_ = if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            xa_def_hdr_name(nth(1, f))
        } else {
            None
        };
        if (!fn_.is_none()) {
            let hn = string_downcase(head(f).to_string());
            let nm = string_downcase(fn_.to_string());
            if (((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) &&
                (!((xa_avl_get(nm, mset)).is_none()))) {
                panic!("{}", concat("Name defined as both a function and a macro: ", nm));
            } else {
                xa_umac_chk_fn_macro_clash(tail(forms), mset)
            }
        } else {
            xa_umac_chk_fn_macro_clash(tail(forms), mset)
        }
    }
}

/// Prune compile-time-only private macro helpers (`def-` / `defun-local`) that were
/// pulled into a macro expansion wave and are unreferenced by surviving runtime code.
pub fn xa_umac_priv_def_name(f: Val) -> Val {
    if (pairp(f) &&
        symbolp(head(f)) &&
        pairp(tail(f)) &&
        pairp(tail(tail(f))) &&
        pairp(tail(tail(tail(f))))) {
        let hd = string_downcase(head(f).to_string());
        let fn_ = xa_def_hdr_name(nth(1, f));
        if ((!fn_.is_none()) && ((hd == "def-") || (hd == "defun-local"))) {
            string_downcase(fn_.to_string())
        } else {
            None
        }
    } else {
        None
    }
}

/// Extract the lowercase defined name from any top-level `def`/`defun`/`def-`/`defun-local` form.
pub fn xa_umac_any_def_name(f: Val) -> Val {
    if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
        let hd = string_downcase(head(f).to_string());
        let fn_ = xa_def_hdr_name(nth(1, f));
        if ((!fn_.is_none()) &&
            ((hd == "def") || (hd == "defun") || (hd == "def-") || (hd == "defun-local"))) {
            string_downcase(fn_.to_string())
        } else {
            None
        }
    } else {
        None
    }
}

/// a macro-time helper copy `<mod>/__xa_mh_<name>` stands for the module helper `<mod>/<name>`: when the macro program only reaches
/// the copy, the original may be dead at run time too, so it is a pruning candidate (liveness is still decided by the run-time code)
pub fn xa_umac_mh_orig_name(nm: Val) -> Val {
    let i = string_find(nm, "/__xa_mh_", 0);
    if (i < 0) {
        None
    } else {
        concat((&nm[0..(i + 1)] /* approximate: byte-string sub, panics off a UTF-8 boundary */), (&nm[(i + 9)..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    }
}

/// Record private macro helpers (and their un-mangled `<mod>/<name>` originals) as dead-helper pruning candidates.
pub fn xa_umac_record_priv_helpers(helpers: Val, hset: Val) -> Val {
    if helpers.is_none() {
        hset
    } else {
        let nm = xa_umac_priv_def_name(head(helpers));
        if nm.is_none() {
            xa_umac_record_priv_helpers(tail(helpers), hset)
        } else {
            let orig = xa_umac_mh_orig_name(nm);
            xa_umac_record_priv_helpers(tail(helpers), xa_avl_put(nm, true, (if orig.is_none() { hset } else { xa_avl_put(orig, true, hset) })))
        }
    }
}

/// Check whether any parameter in a definition carries a refinement predicate.
pub fn xa_umac_params_have_ref_p(ps: Val) -> Val {
    if pairp(ps).is_none() {
        None
    } else {
        let p = head(ps);
        if (pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) {
            true
        } else {
            xa_umac_params_have_ref_p(tail(ps))
        }
    }
}

/// Check whether a function carries refinement types or `requires`/`ensures`/`decreases` contracts (disqualifying silent pruning).
pub fn xa_umac_def_has_spec_p(f: Val) -> Val {
    if (pairp(f).is_none() ||
        pairp(tail(f)).is_none() ||
        pairp(tail(tail(f))).is_none() ||
        pairp(tail(tail(tail(f)))).is_none()) {
        None
    } else {
        let sig = xa_split_defun_sig(tail(tail(tail(f))));
        let cs = xa_split_defun_contracts(nth(4, sig), None, None, None);
        al_or(
            xa_umac_params_have_ref_p(nth(2, f)),
            || al_or(
                (if al_truthy(&(head(sig))) { xa_umac_ret_ref_p(nth(1, sig)) } else { None }),
                || ((!((nth(0, cs)).is_none())) || ((!((nth(1, cs)).is_none())) || (!((nth(2, cs)).is_none()))))
            )
        )
    }
}

/// Index uniquely defined, spec-free private macro helpers as pruning candidates while marking duplicates unprunable.
pub fn xa_umac_index_prune_cands(forms: Val, hset: Val, cmap: Val, dups: Val) -> Val {
    if forms.is_none() {
        cons(cmap, dups)
    } else {
        let f = head(forms);
        let anm = xa_umac_any_def_name(f);
        if (anm.is_none() || (xa_avl_get(anm, hset)).is_none()) {
            xa_umac_index_prune_cands(tail(forms), hset, cmap, dups)
        } else {
            let pnm = xa_umac_priv_def_name(f);
            if (pnm.is_none() ||
                al_truthy(&(xa_umac_def_has_spec_p(f))) ||
                (!((xa_avl_get(anm, cmap)).is_none())) ||
                (!((xa_avl_get(anm, dups)).is_none()))) {
                xa_umac_index_prune_cands(tail(forms), hset, cmap, xa_avl_put(anm, true, dups))
            } else {
                xa_umac_index_prune_cands(tail(forms), hset, xa_avl_put(pnm, f, cmap), dups)
            }
        }
    }
}

/// Check whether a top-level form is a non-duplicate prunable private macro helper.
pub fn xa_umac_is_prunable_cand_p(f: Val, cmap: Val, dups: Val) -> Val {
    let nm = xa_umac_priv_def_name(f);
    ((!nm.is_none()) && ((!((xa_avl_get(nm, cmap)).is_none())) && (xa_avl_get(nm, dups)).is_none()))
}

/// Seed liveness pruning with candidate symbols referenced anywhere outside prunable private macro helpers.
pub fn xa_umac_collect_noncand_syms(forms: Val, cmap: Val, dups: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        xa_umac_syms_in_next(forms, cmap, dups, xa_umac_cmap_syms(map_keys(cmap), HashMap::new()), acc)
    }
}

/// Compute the transitive set of private macro helpers still referenced by surviving runtime code.
pub fn xa_umac_live_priv_loop(todo: Val, cmap: Val, dups: Val, live: Val) -> Val {
    if todo.is_none() {
        live
    } else {
        let nm = head(todo);
        let rem = tail(todo);
        let hit = xa_avl_get(nm, cmap);
        if ((!hit.is_none()) && (xa_avl_get(nm, dups)).is_none() && (xa_avl_get(nm, live)).is_none()) {
            let f = tail(hit);
            xa_umac_live_priv_loop(xa_umac_all_syms_loop(vec![tail(tail(f))], rem), cmap, dups, xa_avl_put(nm, true, live))
        } else {
            xa_umac_live_priv_loop(rem, cmap, dups, live)
        }
    }
}

/// Drop unreferenced compile-time-only private macro helpers from the post-expansion form list.
pub fn xa_umac_filter_live_privs(forms: Val, cmap: Val, dups: Val, live: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        if (al_truthy(&(xa_umac_is_prunable_cand_p(f, cmap, dups))) &&
            (xa_avl_get(xa_umac_priv_def_name(f), live)).is_none()) {
            xa_umac_filter_live_privs(tail(forms), cmap, dups, live, acc)
        } else {
            xa_umac_filter_live_privs(tail(forms), cmap, dups, live, cons(f, acc))
        }
    }
}

/// Prune compile-time-only private macro helpers that have no surviving runtime references after all macro waves complete.
pub fn xa_umac_prune_dead_helpers(forms: Val, hset: Val) -> Val {
    if hset.is_none() {
        forms
    } else {
        let idx = xa_umac_index_prune_cands(forms, hset, None, None);
        let cmap = head(idx);
        let dups = tail(idx);
        if cmap.is_none() {
            forms
        } else {
            let seeds = xa_umac_collect_noncand_syms(forms, cmap, dups, None);
            let live = xa_umac_live_priv_loop(seeds, cmap, dups, None);
            xa_umac_filter_live_privs(forms, cmap, dups, live, None)
        }
    }
}

/// Collect metadata `(mmod-al defids-map updated-authcounts)` for ready macros without building sandbox AST functions.
// local
fn xa_umac_ready_meta(ready: Val, hasauth: Val, authcounts: Val, pre_mset: Val, mmod_acc: Val, defids_map: Val) -> Val {
    if ready.is_none() {
        vec![reverse(mmod_acc), defids_map, authcounts]
    } else {
        let mf = head(ready);
        let mname = string_downcase((nth(1, mf)).to_string());
        let mids = xa_umac_mg_ids_loop(vec![tail(tail(tail(mf)))], None);
        let is_pre = ((!pre_mset.is_none()) && (!((xa_avl_get(mname, pre_mset)).is_none())));
        let is_xamp = xa_mod_xam_mangled_p(mname);
        let ownm0 = (if (al_truthy(&(is_pre)) || al_truthy(&(is_xamp))) { None } else { xa_mod_priv_of_fn(mname) });
        let mkey = (if ((!ownm0.is_none()) && al_truthy(&(hasauth))) { concat("mac:", mname) } else { None });
        let mhit = (if mkey.is_none() { None } else { xa_avl_get(mkey, authcounts) });
        let _redef = if ((!mhit.is_none()) && (tail(mhit) <= 0)) {
            panic!("{}", concat("Module error: identifier cannot contain '/': ", (nth(1, mf)).to_string()))
        } else {
            true
        };
        let ownm = (if ((!mhit.is_none()) && (tail(mhit) > 0)) { ownm0 } else { None });
        let ac2 = (if ownm.is_none() { authcounts } else { xa_avl_put(mkey, (tail(mhit) - 1), authcounts) });
        let nmmod = (if ownm.is_none() { mmod_acc } else { cons(cons(mname, ownm), mmod_acc) });
        xa_umac_ready_meta(tail(ready), hasauth, ac2, pre_mset, nmmod, map_put(defids_map, mname, mids))
    }
}

/// Convert an alist of `(k . v)` pairs into a map (first occurrence wins).
// local
fn xa_umac_fw_al_map(al: Val, mp: Val) -> Val {
    if al.is_none() {
        mp
    } else {
        xa_umac_fw_al_map(tail(al), (if mp.contains_key(head(head(al))) { mp } else { map_put(mp, head(head(al)), tail(head(al))) }))
    }
}

/// Build `mod -> (bare-name -> qualified-sym)` resolution map from `ral`.
// local
fn xa_umac_fw_rmap(rl: Val, mp: Val) -> Val {
    if rl.is_none() {
        mp
    } else {
        xa_umac_fw_rmap(tail(rl), if mp.contains_key(head(head(rl))) {
            mp
        } else {
            map_put(mp, head(head(rl)), xa_umac_fw_al_map(tail(head(rl)), HashMap::new()))
        })
    }
}

/// Build `priv-sym -> owning-mod` map from AVL `privmap`.
// local
fn xa_umac_fw_priv_map(privmap: Val) -> Val {
    if privmap.is_none() {
        HashMap::new()
    } else {
        xa_umac_fw_al_map(xa_umac_priv_pairs(xa_avl_keys_stk(vec![privmap], None), privmap, None), HashMap::new())
    }
}

/// Expand one macro call `(hn . args)` via the direct host evaluator under strict input node/depth caps, per-call and
/// cumulative allocation byte caps, and bounded hygiene + module resolution; advances `st` (`#(mid tot gm fuel mem)`).
// local
fn xa_umac_fw_invoke(hn: Val, args: Val, lex: Val, ctx: Val, st: Val) -> Val {
    let mid = al_at(st, 0);
    let tot = al_at(st, 1);
    let gm = al_at(st, 2);
    let fuel = al_at(st, 3);
    let wmem = al_at(st, 4);
    if ((tot >= 200000) ||
        (wmem <= 0) ||
        (!(al_truthy(&(xa_umac_fw_arg_ok_p(vec![cons(args, 0)], 16384, 256)))))) {
        None
    } else {
        let cmem = (if (wmem < 16777216) { wmem } else { 16777216 });
        let ev = xa_fev_call_macro(hn, args, mid, al_at(ctx, 0), fuel, cmem);
        if ev.is_none() {
            None
        } else {
            let ex = nth(1, ev);
            let rem_fuel = nth(2, ev);
            let rem_wmem = al_wrap((wmem - al_wrap((cmem - nth(3, ev)))));
            let bud0 = (if (rem_fuel < 65536) { rem_fuel } else { 65536 });
            let cr = xa_umac_fchk_out_l(vec![cons(ex, 0)], args, mid, 0, hn, ctx, gm, bud0);
            if cr.is_none() {
                None
            } else {
                let mr = xa_umac_fmr_out(ex, hn, lex, ctx);
                let f2 = al_wrap((rem_fuel - al_wrap((bud0 - tail(cr)))));
                if (mr.is_none() || (f2 <= 0) || (rem_wmem <= 0)) {
                    None
                } else {
                    cons(tail(mr), vec![(mid + 1), al_wrap((tot + 1)), head(cr), f2, rem_wmem])
                }
            }
        }
    }
}

/// CPS expression-level macro walker helpers mirroring `__xam_qq_ev`, `__xam_ev_let`, `__xam_ev_cond`, `__xam_ev_case`,
/// `__xam_ev_match`, and `__xam_ev_tstep`; returns `(cons val st)` or `nil` on fallback.
// local
fn xa_umac_fw_qq_ev(form: Val, depth: Val, lex: Val, ctx: Val, st: Val, kstk: Val) -> Val {
    if pairp(form).is_none() {
        xa_umac_fw_co(form, ctx, st, kstk)
    } else {
        let hd = head(form);
        let tl = tail(form);
        if (symbolp(hd) && (string_downcase(hd.to_string()) == "__xa_vec_lit")) {
            if pairp(tl).is_none() {
                xa_umac_fw_co(form, ctx, st, kstk)
            } else {
                xa_umac_fw_qq_ev(head(tl), depth, lex, ctx, st, cons(vec![17, tail(tl), depth, lex], cons(vec![14, hd], kstk)))
            }
        } else if (symbolp(hd) &&
            ((string_downcase(hd.to_string()) == "unquote") ||
                (string_downcase(hd.to_string()) == "unquote-splicing")) &&
            pairp(tl) &&
            tail(tl).is_none()) {
            if (depth == 0) {
                xa_umac_fw_ev(head(tl), lex, 0, ctx, st, cons(vec![15, hd], kstk))
            } else {
                xa_umac_fw_qq_ev(head(tl), al_wrap((depth - 1)), lex, ctx, st, cons(vec![15, hd], kstk))
            }
        } else if (symbolp(hd) &&
            (string_downcase(hd.to_string()) == "quasiquote") &&
            pairp(tl) &&
            tail(tl).is_none()) {
            xa_umac_fw_qq_ev(head(tl), al_wrap((depth + 1)), lex, ctx, st, cons(vec![15, hd], kstk))
        } else {
            xa_umac_fw_qq_ev(hd, depth, lex, ctx, st, cons(vec![13, tl, depth, lex], kstk))
        }
    }
}

/// Queue expression list `xs` onto compiled host walker continuation `kstk`.
// local
fn xa_umac_fw_ev_list(xs: Val, lex: Val, ctx: Val, st: Val, kstk: Val) -> Val {
    if xs.is_none() {
        xa_umac_fw_co(None, ctx, st, kstk)
    } else {
        xa_umac_fw_ev(head(xs), lex, 0, ctx, st, cons(vec![0, None, tail(xs), lex], kstk))
    }
}

/// Step through `let`/`let*`/`par-let` binding initializers in the compiled host walker.
// local
fn xa_umac_fw_let_step(hd: Val, nd: Val, td: Val, body: Val, blex: Val, is_st: Val, olex: Val, ctx: Val, st: Val, kstk: Val) -> Val {
    if td.is_none() {
        xa_umac_fw_ev_list(body, blex, ctx, st, cons(vec![1, vec![hd, reverse(nd)]], kstk))
    } else {
        let b0 = head(td);
        let nlex = (if al_truthy(&(is_st)) { blex } else { olex });
        if (pairp(b0) && (xa_umac_fw_len(b0, 0) == 2)) {
            xa_umac_fw_ev(nth(1, b0), nlex, 0, ctx, st, cons(
                vec![2, hd, nd, tail(td), body, head(b0), xa_umac_fw_bind_one(head(b0), blex), is_st, olex],
                kstk
            ))
        } else if (pairp(b0) && (xa_umac_fw_len(b0, 0) == 1)) {
            xa_umac_fw_let_step(hd, cons(b0, nd), tail(td), body, xa_umac_fw_bind_one(head(b0), blex), is_st, olex, ctx, st, kstk)
        } else if symbolp(b0) {
            xa_umac_fw_let_step(hd, cons(b0, nd), tail(td), body, xa_umac_fw_bind_one(b0, blex), is_st, olex, ctx, st, kstk)
        } else {
            xa_umac_fw_ev_list(body, blex, ctx, st, cons(vec![1, vec![hd, xa_append_fast(reverse(nd), td)]], kstk))
        }
    }
}

/// Expand one `match`/`recv-match` clause in the compiled host walker; returns `nil` on `record` pattern (fallback).
// local
fn xa_umac_fw_match_cl(cl: Val, done: Val, rest: Val, isrecv: Val, lex: Val, ctx: Val, st: Val, kstk: Val) -> Val {
    if (pairp(cl).is_none() || (xa_umac_fw_len(cl, 0) < 2)) {
        xa_umac_fw_co(cl, ctx, st, cons(vec![16, done, rest, isrecv, lex], kstk))
    } else {
        let pat = head(cl);
        let crem = tail(cl);
        if (al_truthy(&(isrecv)) &&
            pairp(pat) &&
            symbolp(head(pat)) &&
            (string_downcase(head(pat).to_string()) == ":after") &&
            pairp(tail(pat))) {
            xa_umac_fw_ev(nth(1, pat), lex, 0, ctx, st, cons(vec![10, done, rest, head(pat), crem, isrecv, lex], kstk))
        } else {
            let nlex = xa_umac_fw_pat_lex(pat, lex);
            if nlex.is_none() {
                None
            } else if (symbolp(head(crem)) &&
                (string_downcase(head(crem).to_string()) == ":when") &&
                pairp(tail(crem)) &&
                pairp(tail(tail(crem)))) {
                xa_umac_fw_ev(nth(1, crem), nlex, 0, ctx, st, cons(vec![8, done, rest, pat, head(crem), tail(tail(crem)), isrecv, lex, nlex], kstk))
            } else {
                xa_umac_fw_ev_list(crem, nlex, ctx, st, cons(vec![9, done, rest, pat, None, isrecv, lex], kstk))
            }
        }
    }
}

/// Expand one `->>` step in the compiled host walker.
// local
fn xa_umac_fw_tstep(tstep: Val, done: Val, rest: Val, lex: Val, ctx: Val, st: Val, kstk: Val) -> Val {
    if (pairp(tstep) && (xa_umac_fw_len(tstep, 0) >= 1)) {
        if symbolp(head(tstep)) {
            xa_umac_fw_ev_list(tail(tstep), lex, ctx, st, cons(vec![12, done, rest, head(tstep), true, lex], kstk))
        } else {
            xa_umac_fw_ev_list(tstep, lex, ctx, st, cons(vec![12, done, rest, None, None, lex], kstk))
        }
    } else {
        xa_umac_fw_co(tstep, ctx, st, cons(vec![12, done, rest, None, None, lex], kstk))
    }
}

/// Compiled host mirror of `__xam_ev`: expands expressions under lexical scope `lex` and returns `(cons val st)` or `nil`.
// local
fn xa_umac_fw_ev(expr: Val, lex: Val, step: Val, ctx: Val, st: Val, kstk: Val) -> Val {
    if pairp(expr).is_none() {
        xa_umac_fw_co(expr, ctx, st, kstk)
    } else if ((step == 0) && (xa_umac_mentions_fast_spine(expr, None, al_at(ctx, 6))).is_none()) {
        xa_umac_fw_co(expr, ctx, st, kstk)
    } else if (xa_umac_fw_len(expr, 0) < 0) {
        if (symbolp(head(expr)) &&
            al_truthy(&(xa_sb_has_p(string_downcase(head(expr).to_string()), al_at(ctx, 1)))) &&
            (!lex.contains_key(string_downcase(head(expr).to_string())))) {
            None
        } else {
            xa_umac_fw_co(expr, ctx, st, kstk)
        }
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if symbolp(hd).is_none() {
            xa_umac_fw_ev_list(expr, lex, ctx, st, kstk)
        } else {
            let hn = string_downcase(hd.to_string());
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                xa_umac_fw_co(expr, ctx, st, kstk)
            } else if ((hn == "quasiquote") && pairp(args) && tail(args).is_none()) {
                xa_umac_fw_qq_ev(head(args), 0, lex, ctx, st, cons(vec![15, hd], kstk))
            } else if (al_truthy(&(xa_sb_has_p(hn, al_at(ctx, 1)))) && (!lex.contains_key(hn))) {
                if (step >= 256) {
                    None
                } else {
                    let r = xa_umac_fw_invoke(hn, args, lex, ctx, st);
                    if r.is_none() {
                        None
                    } else {
                        xa_umac_fw_ev(head(r), lex, al_wrap((step + 1)), ctx, tail(r), kstk)
                    }
                }
            } else if ((hn == "let") || (hn == "par-let") || (hn == "let*")) {
                if pairp(args) {
                    if (head(args).is_none() || pairp(head(args)).is_none()) {
                        xa_umac_fw_ev_list(tail(args), lex, ctx, st, cons(vec![1, vec![hd, head(args)]], kstk))
                    } else {
                        xa_umac_fw_let_step(hd, None, head(args), tail(args), lex, (hn == "let*"), lex, ctx, st, kstk)
                    }
                } else {
                    xa_umac_fw_co(expr, ctx, st, kstk)
                }
            } else if ((hn == "bind") || (hn == "mv-let")) {
                if (pairp(args) && pairp(tail(args))) {
                    xa_umac_fw_ev(nth(1, args), lex, 0, ctx, st, cons(vec![3, hd, head(args), tail(tail(args)), xa_umac_fw_bind_ps(head(args), lex)], kstk))
                } else {
                    xa_umac_fw_co(expr, ctx, st, kstk)
                }
            } else if (hn == "lambda") {
                if pairp(args) {
                    let aft = tail(args);
                    let blex = xa_umac_fw_bind_ps(head(args), lex);
                    if (pairp(aft) && symbolp(head(aft)) && (head(aft).to_string() == "->") && pairp(tail(aft))) {
                        xa_umac_fw_ev_list(tail(tail(aft)), blex, ctx, st, cons(vec![1, vec![hd, head(args), head(aft), nth(1, aft)]], kstk))
                    } else {
                        xa_umac_fw_ev_list(aft, blex, ctx, st, cons(vec![1, vec![hd, head(args)]], kstk))
                    }
                } else {
                    xa_umac_fw_co(expr, ctx, st, kstk)
                }
            } else if (hn == "cond") {
                if args.is_none() {
                    xa_umac_fw_co(vec![hd], ctx, st, kstk)
                } else {
                    let cl = head(args);
                    if (pairp(cl) && (xa_umac_fw_len(cl, 0) >= 1)) {
                        xa_umac_fw_ev_list(cl, lex, ctx, st, cons(vec![5, None, tail(args), lex], cons(vec![1, vec![hd]], kstk)))
                    } else {
                        xa_umac_fw_co(expr, ctx, st, kstk)
                    }
                }
            } else if (hn == "case") {
                if pairp(args) {
                    xa_umac_fw_ev(head(args), lex, 0, ctx, st, cons(vec![4, hd, tail(args), lex], kstk))
                } else {
                    xa_umac_fw_co(expr, ctx, st, kstk)
                }
            } else if (hn == "match") {
                if pairp(args) {
                    xa_umac_fw_ev(head(args), lex, 0, ctx, st, cons(vec![7, hd, tail(args), lex], kstk))
                } else {
                    xa_umac_fw_co(expr, ctx, st, kstk)
                }
            } else if (hn == "recv-match") {
                if args.is_none() {
                    xa_umac_fw_co(vec![hd], ctx, st, kstk)
                } else {
                    xa_umac_fw_match_cl(head(args), None, tail(args), true, lex, ctx, st, cons(vec![1, vec![hd]], kstk))
                }
            } else if (hn == "->>") {
                if pairp(args) {
                    xa_umac_fw_ev(head(args), lex, 0, ctx, st, cons(vec![11, hd, tail(args), lex], kstk))
                } else {
                    xa_umac_fw_co(expr, ctx, st, kstk)
                }
            } else if (pairp(args) && al_truthy(&(xa_str_in(hn, "if-some", "when-some", "if-match", "when-match")))) {
                None
            } else {
                xa_umac_fw_ev_list(args, lex, ctx, st, cons(vec![1, vec![hd]], kstk))
            }
        }
    }
}

/// Continuation dispatcher mirroring `__xam_co`; returns `(cons val st)` or `nil` on fallback.
// local
fn xa_umac_fw_co(val: Val, ctx: Val, st: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        cons(val, st)
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let k = head(fr);
        if (k == 0) {
            let nd = cons(val, nth(1, fr));
            let td = nth(2, fr);
            if td.is_none() {
                xa_umac_fw_co(reverse(nd), ctx, st, rem)
            } else {
                xa_umac_fw_ev(head(td), nth(3, fr), 0, ctx, st, cons(vec![0, nd, tail(td), nth(3, fr)], rem))
            }
        } else if (k == 1) {
            xa_umac_fw_co(xa_append_fast(nth(1, fr), val), ctx, st, rem)
        } else if (k == 2) {
            xa_umac_fw_let_step(nth(1, fr), cons(vec![nth(5, fr), val], nth(2, fr)), nth(3, fr), nth(4, fr), nth(6, fr), nth(7, fr), nth(8, fr), ctx, st, rem)
        } else if (k == 3) {
            xa_umac_fw_ev_list(nth(3, fr), nth(4, fr), ctx, st, cons(vec![1, vec![nth(1, fr), nth(2, fr), val]], rem))
        } else if (k == 4) {
            let cls = nth(2, fr);
            if cls.is_none() {
                xa_umac_fw_co(vec![nth(1, fr), val], ctx, st, rem)
            } else {
                let cl = head(cls);
                if (pairp(cl) && (xa_umac_fw_len(cl, 0) >= 1)) {
                    xa_umac_fw_ev_list(tail(cl), nth(3, fr), ctx, st, cons(vec![6, None, tail(cls), head(cl), nth(3, fr)], cons(vec![1, vec![nth(1, fr), val]], rem)))
                } else {
                    xa_umac_fw_co(xa_append_fast(vec![nth(1, fr), val], cls), ctx, st, rem)
                }
            }
        } else if (k == 5) {
            let nd = cons(val, nth(1, fr));
            let td = nth(2, fr);
            if td.is_none() {
                xa_umac_fw_co(reverse(nd), ctx, st, rem)
            } else {
                let cl = head(td);
                if (pairp(cl) && (xa_umac_fw_len(cl, 0) >= 1)) {
                    xa_umac_fw_ev_list(cl, nth(3, fr), ctx, st, cons(vec![5, nd, tail(td), nth(3, fr)], rem))
                } else {
                    xa_umac_fw_co(xa_append_fast(reverse(nd), td), ctx, st, rem)
                }
            }
        } else if (k == 6) {
            let nd = cons(cons(nth(3, fr), val), nth(1, fr));
            let td = nth(2, fr);
            if td.is_none() {
                xa_umac_fw_co(reverse(nd), ctx, st, rem)
            } else {
                let cl = head(td);
                if (pairp(cl) && (xa_umac_fw_len(cl, 0) >= 1)) {
                    xa_umac_fw_ev_list(tail(cl), nth(4, fr), ctx, st, cons(vec![6, nd, tail(td), head(cl), nth(4, fr)], rem))
                } else {
                    xa_umac_fw_co(xa_append_fast(reverse(nd), td), ctx, st, rem)
                }
            }
        } else if (k == 7) {
            let cls = nth(2, fr);
            if cls.is_none() {
                xa_umac_fw_co(vec![nth(1, fr), val], ctx, st, rem)
            } else {
                xa_umac_fw_match_cl(head(cls), None, tail(cls), None, nth(3, fr), ctx, st, cons(vec![1, vec![nth(1, fr), val]], rem))
            }
        } else if (k == 8) {
            xa_umac_fw_ev_list(nth(5, fr), nth(8, fr), ctx, st, cons(
                vec![9, nth(1, fr), nth(2, fr), nth(3, fr), vec![nth(4, fr), val], nth(6, fr), nth(7, fr)],
                rem
            ))
        } else if (k == 9) {
            let cl = cons(nth(3, fr), xa_append_fast(nth(4, fr), val));
            let nd = cons(cl, nth(1, fr));
            let td = nth(2, fr);
            if td.is_none() {
                xa_umac_fw_co(reverse(nd), ctx, st, rem)
            } else {
                xa_umac_fw_match_cl(head(td), nd, tail(td), nth(5, fr), nth(6, fr), ctx, st, rem)
            }
        } else if (k == 10) {
            xa_umac_fw_ev_list(nth(4, fr), nth(6, fr), ctx, st, cons(vec![9, nth(1, fr), nth(2, fr), vec![nth(3, fr), val], None, nth(5, fr), nth(6, fr)], rem))
        } else if (k == 11) {
            let td = nth(2, fr);
            if td.is_none() {
                xa_umac_fw_co(vec![nth(1, fr), val], ctx, st, rem)
            } else {
                xa_umac_fw_tstep(head(td), None, tail(td), nth(3, fr), ctx, st, cons(vec![1, vec![nth(1, fr), val]], rem))
            }
        } else if (k == 12) {
            let st0 = (if al_truthy(&(nth(4, fr))) { cons(nth(3, fr), val) } else { val });
            let nd = cons(st0, nth(1, fr));
            let td = nth(2, fr);
            if td.is_none() {
                xa_umac_fw_co(reverse(nd), ctx, st, rem)
            } else {
                xa_umac_fw_tstep(head(td), nd, tail(td), nth(5, fr), ctx, st, rem)
            }
        } else if (k == 13) {
            xa_umac_fw_qq_ev(nth(1, fr), nth(2, fr), nth(3, fr), ctx, st, cons(vec![14, val], rem))
        } else if (k == 14) {
            xa_umac_fw_co(cons(nth(1, fr), val), ctx, st, rem)
        } else if (k == 15) {
            xa_umac_fw_co(vec![nth(1, fr), val], ctx, st, rem)
        } else if (k == 17) {
            let xs = nth(1, fr);
            if pairp(xs).is_none() {
                xa_umac_fw_co(cons(val, xs), ctx, st, rem)
            } else {
                xa_umac_fw_qq_ev(head(xs), nth(2, fr), nth(3, fr), ctx, st, cons(vec![17, tail(xs), nth(2, fr), nth(3, fr)], cons(vec![14, val], rem)))
            }
        } else {
            let nd = cons(val, nth(1, fr));
            let td = nth(2, fr);
            if td.is_none() {
                xa_umac_fw_co(reverse(nd), ctx, st, rem)
            } else {
                xa_umac_fw_match_cl(head(td), nd, tail(td), nth(3, fr), nth(4, fr), ctx, st, rem)
            }
        }
    }
}

/// Extract module context from a top-level `def` header (mirror of `__xam_def_ctx`).
// local
fn xa_umac_fw_def_ctx(own: Val, hdr: Val) -> Val {
    if (!own.is_none()) {
        own
    } else {
        let s = (if pairp(hdr) { head(hdr) } else { hdr });
        if (s.is_none() || symbolp(s).is_none()) {
            None
        } else {
            let nm = string_downcase(s.to_string());
            let i = xa_mod_last_slash(nm, 0, -1);
            if ((i <= 0) ||
                (string_find(concat(nm, "/"), "/", al_wrap((i + 1))) == al_wrap((i + 1))) ||
                (string_find(nm, "__xam_", 0) == 0) ||
                (string_find(nm, "__xa_mh_", al_wrap((i + 1))) == al_wrap((i + 1)))) {
                None
            } else {
                (&nm[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            }
        }
    }
}

/// Build initial lexical map carrying optional module owner under integer key `0`.
// local
fn xa_umac_fw_ctx(m: Val) -> Val {
    if m.is_none() {
        HashMap::new()
    } else {
        map_put(HashMap::new(), 0, m)
    }
}

/// Expand parameter refinement predicates in `ps` under `lex`; returns `(cons ps2 st2)` or `nil`.
// local
fn xa_umac_fw_exp_ps(ps: Val, lex: Val, ctx: Val, st: Val, acc: Val) -> Val {
    if ps.is_none() {
        cons(reverse(acc), st)
    } else {
        let p = head(ps);
        if (pairp(p) && (xa_umac_fw_len(p, 0) == 3)) {
            let r = xa_umac_fw_ev(nth(2, p), lex, 0, ctx, st, None);
            if r.is_none() {
                None
            } else {
                xa_umac_fw_exp_ps(tail(ps), lex, ctx, tail(r), cons(vec![head(p), nth(1, p), head(r)], acc))
            }
        } else {
            xa_umac_fw_exp_ps(tail(ps), lex, ctx, st, cons(p, acc))
        }
    }
}

/// Exact mirror of `__xam_has_res_l`: true when `result` appears unquoted inside return refinement candidate `stk`.
// local
fn xa_umac_fw_has_res_l(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            if (string_downcase(x.to_string()) == "result") {
                true
            } else {
                xa_umac_fw_has_res_l(rem)
            }
        } else if pairp(x) {
            let hd = head(x);
            if (symbolp(hd) &&
                ((string_downcase(hd.to_string()) == "quote") ||
                    (string_downcase(hd.to_string()) == "__xa_vec_lit"))) {
                xa_umac_fw_has_res_l(rem)
            } else {
                xa_umac_fw_has_res_l(cons(head(x), cons(tail(x), rem)))
            }
        } else {
            xa_umac_fw_has_res_l(rem)
        }
    }
}

/// Exact mirror of `__xam_ret_ref_p`: true when a 2-element return type `(T pred)` carries an expandable refinement.
// local
fn xa_umac_fw_ret_ref_p(rt: Val) -> Val {
    if (pairp(rt) && (xa_umac_fw_len(rt, 0) == 2) && pairp(nth(1, rt))) {
        let t0 = head(rt);
        let p0 = nth(1, rt);
        if (symbolp(t0) && (!t0.is_none())) {
            let ts = string_downcase(t0.to_string());
            if al_truthy(&(xa_str_in(ts, "values", "fn", "function", "struct", "?", "tuple", "record", "!record"))) {
                None
            } else if al_truthy(&(xa_str_in(ts, "list", "vec", "pvec", "!vec", "map", "!map", "pair", "future"))) {
                al_or(
                    xa_umac_fw_has_res_l(vec![p0]),
                    || if pairp(p0) {
                        if symbolp(head(p0)) {
                            xa_str_in(
                                string_downcase(head(p0).to_string()),
                                "=",
                                "<",
                                ">",
                                "<=",
                                ">=",
                                "fx=",
                                "fx<",
                                "fx>",
                                "fx<=",
                                "fx>=",
                                "f64=",
                                "f64<",
                                "f64>",
                                "f64<=",
                                "f64>=",
                                "and",
                                "or",
                                "not",
                                "eq",
                                "equal",
                                "null",
                                "pairp",
                                "vecp",
                                "pvecp",
                                "mapp",
                                "numberp",
                                "stringp",
                                "symbolp",
                                "futurep"
                            )
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                )
            } else {
                true
            }
        } else {
            true
        }
    } else {
        None
    }
}

/// Expand return refinement + capability + body tail of a `def` form (mirror of `__xam_exp_rest`); returns `(cons rest2 st2)` or `nil`.
// local
fn xa_umac_fw_exp_rest(rest: Val, lex: Val, ctx: Val, st: Val) -> Val {
    if (pairp(rest) &&
        symbolp(head(rest)) &&
        (head(rest).to_string() == "->") &&
        pairp(tail(rest)) &&
        pairp(tail(tail(rest)))) {
        let rt = nth(1, rest);
        let aft = tail(tail(rest));
        let rt2 = if al_truthy(&(xa_umac_fw_ret_ref_p(rt))) {
            {
                let r0 = xa_umac_fw_ev(nth(1, rt), map_put(lex, "result", true), 0, ctx, st, None);
                if r0.is_none() {
                    None
                } else {
                    cons(vec![head(rt), head(r0)], tail(r0))
                }
            }
        } else {
            cons(rt, st)
        };
        if rt2.is_none() {
            None
        } else if (pairp(aft) && al_truthy(&(xa_umac_cap_spec_p(head(aft)))) && pairp(tail(aft))) {
            let r1 = xa_umac_fw_ev_list(tail(aft), lex, ctx, tail(rt2), None);
            if r1.is_none() {
                None
            } else {
                cons(cons(head(rest), cons(head(rt2), cons(head(aft), head(r1)))), tail(r1))
            }
        } else {
            let r1 = xa_umac_fw_ev_list(aft, lex, ctx, tail(rt2), None);
            if r1.is_none() {
                None
            } else {
                cons(cons(head(rest), cons(head(rt2), head(r1))), tail(r1))
            }
        }
    } else if (pairp(rest) && al_truthy(&(xa_umac_cap_spec_p(head(rest)))) && pairp(tail(rest))) {
        let r1 = xa_umac_fw_ev_list(tail(rest), lex, ctx, st, None);
        if r1.is_none() {
            None
        } else {
            cons(cons(head(rest), head(r1)), tail(r1))
        }
    } else {
        xa_umac_fw_ev_list(rest, lex, ctx, st, None)
    }
}

/// Expand a top-level macro call chain (mirror of `__xam_exp_top_mac`); returns `(cons ef st2)` or `nil`.
// local
fn xa_umac_fw_top_mac(f: Val, step: Val, lex: Val, ctx: Val, st: Val) -> Val {
    if (pairp(f) &&
        symbolp(head(f)) &&
        al_truthy(&(xa_sb_has_p(string_downcase(head(f).to_string()), al_at(ctx, 1))))) {
        if ((xa_umac_fw_len(f, 0) < 0) || (step >= 256)) {
            None
        } else {
            let r = xa_umac_fw_invoke(string_downcase(head(f).to_string()), tail(f), lex, ctx, st);
            if r.is_none() {
                None
            } else {
                xa_umac_fw_top_mac(head(r), al_wrap((step + 1)), lex, ctx, tail(r))
            }
        }
    } else {
        cons(f, st)
    }
}

/// Wrap expanded forms `xs` in `(__xa_mod_top own form)` onto `acc`.
// local
fn xa_umac_fw_wrap_mtop(own: Val, xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_umac_fw_wrap_mtop(own, tail(xs), cons(vec![sym("__xa_mod_top"), own, head(xs)], acc))
    }
}

/// Tail-recursive top-level walker mirroring `__xam_tl` with explicit `tk` stack for `impl` and `__xa_mod_top`;
/// returns `(cons forms st)` or `nil` on fallback.
// local
fn xa_umac_fw_tl(todo: Val, acc: Val, own: Val, ctx: Val, st: Val, tk: Val) -> Val {
    if todo.is_none() {
        let done = reverse(acc);
        if tk.is_none() {
            cons(done, st)
        } else {
            let fr = head(tk);
            let rtk = tail(tk);
            if (head(fr) == 0) {
                xa_umac_fw_tl(nth(1, fr), cons(cons(nth(2, fr), cons(nth(3, fr), done)), nth(4, fr)), nth(5, fr), ctx, st, rtk)
            } else {
                xa_umac_fw_tl(nth(1, fr), xa_umac_fw_wrap_mtop(nth(2, fr), done, nth(3, fr)), nth(4, fr), ctx, st, rtk)
            }
        }
    } else {
        let f = head(todo);
        let rem = tail(todo);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "module") ||
                (hn == "import") ||
                (hn == "defmacro") ||
                (hn == "law") ||
                (hn == "bidi-law") ||
                (hn == "verify-theorem")) {
                None
            } else if al_truthy(&(xa_sb_has_p(hn, al_at(ctx, 1)))) {
                let r = xa_umac_fw_top_mac(f, 0, xa_umac_fw_ctx(own), ctx, st);
                if r.is_none() {
                    None
                } else {
                    let ef = head(r);
                    let st1 = tail(r);
                    if (pairp(ef) &&
                        symbolp(head(ef)) &&
                        (string_downcase(head(ef).to_string()) == "progn") &&
                        (xa_umac_fw_len(ef, 0) >= 1)) {
                        xa_umac_fw_tl(xa_append_fast(tail(ef), rem), acc, own, ctx, st1, tk)
                    } else {
                        xa_umac_fw_tl(cons(ef, rem), acc, own, ctx, st1, tk)
                    }
                }
            } else if ((hn == "progn") && (xa_umac_fw_len(f, 0) >= 1)) {
                xa_umac_fw_tl(xa_append_fast(tail(f), rem), acc, own, ctx, st, tk)
            } else if al_truthy(&(xa_str_in(
                hn,
                "struct",
                "defstruct",
                "data",
                "type",
                "trait",
                "export",
                "extern-c",
                "export-c",
                "__xa_struct_meta",
                "__xa_data_meta",
                "__xa_mod_priv_meta"
            ))) {
                xa_umac_fw_tl(rem, cons(f, acc), own, ctx, st, tk)
            } else if (xa_umac_mentions_fast_spine(f, None, al_at(ctx, 6))).is_none() {
                xa_umac_fw_tl(rem, cons(f, acc), own, ctx, st, tk)
            } else if ((hn == "impl") && (xa_umac_fw_len(f, 0) >= 2)) {
                xa_umac_fw_tl(tail(tail(f)), None, own, ctx, st, cons(vec![0, rem, head(f), nth(1, f), acc, own], tk))
            } else if (((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) &&
                (xa_umac_fw_len(f, 0) >= 4)) {
                let ps = nth(2, f);
                let lex = xa_umac_fw_bind_ps(ps, xa_umac_fw_ctx(xa_umac_fw_def_ctx(own, nth(1, f))));
                let pr = xa_umac_fw_exp_ps(ps, lex, ctx, st, None);
                if pr.is_none() {
                    None
                } else {
                    let rr = xa_umac_fw_exp_rest(tail(tail(tail(f))), lex, ctx, tail(pr));
                    if rr.is_none() {
                        None
                    } else {
                        xa_umac_fw_tl(rem, cons(cons(head(f), cons(nth(1, f), cons(head(pr), head(rr)))), acc), own, ctx, tail(rr), tk)
                    }
                }
            } else if ((hn == "__xa_mod_top") && (xa_umac_fw_len(f, 0) == 3)) {
                xa_umac_fw_tl(vec![nth(2, f)], None, nth(1, f), ctx, st, cons(vec![1, rem, nth(1, f), acc, own], tk))
            } else {
                let r = xa_umac_fw_ev(f, xa_umac_fw_ctx(own), 0, ctx, st, None);
                if r.is_none() {
                    None
                } else {
                    xa_umac_fw_tl(rem, cons(head(r), acc), own, ctx, tail(r), tk)
                }
            }
        } else if (xa_umac_mentions_fast_spine(f, None, al_at(ctx, 6))).is_none() {
            xa_umac_fw_tl(rem, cons(f, acc), own, ctx, st, tk)
        } else {
            let r = xa_umac_fw_ev(f, xa_umac_fw_ctx(own), 0, ctx, st, None);
            if r.is_none() {
                None
            } else {
                xa_umac_fw_tl(rem, cons(head(r), acc), own, ctx, tail(r), tk)
            }
        }
    }
}

/// Expand every `(idx . form)` item of `work` directly in host code; returns `(list amap mid tot gm rem-fuel)` or `nil`.
// local
fn xa_umac_fw_work_loop(work: Val, amap: Val, ctx: Val, st: Val) -> Val {
    if work.is_none() {
        vec![amap, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3)]
    } else {
        let p = head(work);
        let r = xa_umac_fw_tl(vec![tail(p)], None, None, ctx, st, None);
        if r.is_none() {
            None
        } else {
            xa_umac_fw_work_loop(tail(work), xa_avl_put(head(p).to_string(), head(r), amap), ctx, tail(r))
        }
    }
}

/// Attempt direct pure host macro expansion for one wave under global fuel budget `left`; returns
/// `(list amap nid ntot gm rem-left)` on success, or `nil` to fall back seamlessly to the sandbox JIT.
// local
fn xa_umac_fast_exec_wave(ready: Val, helpers: Val, work: Val, forms: Val, start_id: Val, privmap: Val, mmod_al: Val, ral: Val, rset: Val, rmeta: Val, defids_map: Val, prev_gm: Val, left: Val) -> Val {
    if (left <= 0) {
        None
    } else {
        let fenv = xa_fev_build_env(ready, helpers, forms);
        if fenv.is_none() {
            None
        } else {
            let wcap = (if (left < 20000000) { left } else { 20000000 });
            let ctx = vec![
                fenv,
                rset,
                xa_umac_fw_priv_map(privmap),
                xa_umac_fw_al_map(mmod_al, HashMap::new()),
                defids_map,
                xa_umac_fw_rmap(ral, HashMap::new()),
                rmeta
            ];
            let gm0 = if (!prev_gm.is_none()) {
                prev_gm
            } else {
                xa_umac_fw_ids_put(
                    xa_umac_mg_uniq_loop(vec![forms], None, None),
                    xa_umac_fw_mgc(work, None, HashMap::new())
                )
            };
            let st0 = vec![start_id, 0, gm0, wcap, 33554432];
            let res = xa_umac_fw_work_loop(work, None, ctx, st0);
            if res.is_none() {
                None
            } else {
                let used = (wcap - nth(4, res));
                let rem_left = (if (left > used) { (left - used) } else { 0 });
                vec![nth(0, res), nth(1, res), nth(2, res), nth(3, res), rem_left]
            }
        }
    }
}

/// Materialize the sandbox bundle `(helpers + compiled macros + walker)` lazily only when the direct host fast path
/// cannot handle a wave (e.g., complex helpers, shadowed builtins, errors, or fuel/depth fallbacks).
// local
fn xa_umac_build_bundle(ready: Val, helpers: Val, privmap: Val, hasauth: Val, authcounts: Val, pre_mset: Val, ral: Val) -> Val {
    let cr_macs = xa_umac_compile_ready(ready, 0, None, None, None, None, privmap, hasauth, authcounts, pre_mset, None, ral);
    let mac_fns = head(cr_macs);
    let walker = xa_std_parse_lisp(xa_umac_walker_src());
    xa_append_fast(helpers, xa_append_fast(mac_fns, walker))
}

/// Plan one macro-expansion wave lazily (without compiling macro ASTs or parsing `xa-umac-walker-src` unless fallback
/// runs); returns `(t . (ready helpers skel work rset privmap hasauth authcounts pre-mset mmod-al ral defids-map forms2 rmeta))`
/// or `(nil . err-msg)`.
// local
fn xa_umac_plan_pass_lazy(forms: Val, allow_pre: Val, ifm: Val) -> Val {
    let _tmc = (if al_truthy(&(allow_pre)) { true } else { xa_tr_chk_macro_collide(forms, ifm) });
    let col = xa_umac_collect_macros(forms, None, None);
    let all_mset = head(col);
    let macs = tail(col);
    let hm = xa_umac_index_helpers_in(forms, None, None, allow_pre);
    let sp = xa_umac_split_ready(macs, all_mset, head(hm), tail(hm), None, None, cons(None, None), None);
    let ready = nth(0, sp);
    let helpers = nth(2, sp);
    if ready.is_none() {
        cons(
            None,
            "Macro dependency cycle: no defmacro can compile without expanding another active defmacro"
        )
    } else {
        let _xchk1 = xa_umac_chk_no_xam_in(ready, allow_pre);
        let _xchk2 = xa_umac_chk_no_xam_in(helpers, allow_pre);
        let pm_info = xa_mod_find_privmeta(forms, None, None, None, None);
        let privmap = nth(1, pm_info);
        let hasauth = nth(2, pm_info);
        let authcounts = (if al_truthy(&(hasauth)) { nth(3, pm_info) } else { None });
        let pre_mset = (if al_truthy(&(allow_pre)) { xa_xao_before_sep_macs(forms, None) } else { None });
        let ral = xa_umac_mres_table(forms, ready, pre_mset);
        let rmeta0 = xa_umac_ready_meta(ready, hasauth, authcounts, pre_mset, None, HashMap::new());
        let mmod_al = nth(0, rmeta0);
        let defids_map = nth(1, rmeta0);
        let ac2 = nth(2, rmeta0);
        let forms2 = (if al_truthy(&(hasauth)) { xa_mod_update_privmeta(forms, ac2, None) } else { forms });
        let rset = xa_umac_ready_set(ready, None);
        let rmeta = xa_umac_build_rmeta(ready, rset, 0, 0, 0, None);
        let part = xa_umac_partition_fast(forms2, rmeta, 0, None, None);
        cons(
            true,
            vec![
                ready,
                helpers,
                head(part),
                tail(part),
                rset,
                privmap,
                hasauth,
                authcounts,
                pre_mset,
                mmod_al,
                ral,
                defids_map,
                forms2,
                rmeta
            ]
        )
    }
}

/// Plan one macro-expansion wave: reject any trait-method/macro collision (catching wave-generated macros), split ready
/// macros, compile dispatchers+walker bundle, and partition forms into work batches.
pub fn xa_umac_plan_pass_if(forms: Val, allow_pre: Val, ifm: Val) -> Val {
    let pl = xa_umac_plan_pass_lazy(forms, allow_pre, ifm);
    if head(pl).is_none() {
        pl
    } else {
        let pi = tail(pl);
        let bundle = xa_umac_build_bundle(nth(0, pi), nth(1, pi), nth(5, pi), nth(6, pi), nth(7, pi), nth(8, pi), nth(10, pi));
        cons(true, vec![bundle, nth(2, pi), nth(3, pi), nth(4, pi), nth(1, pi)])
    }
}

/// Plan a standard macro-expansion wave with `__xam_p*` placeholder names disallowed.
pub fn xa_umac_plan_pass(forms: Val) -> Val {
    xa_umac_plan_pass_if(forms, None, None)
}

/// Internal wave loop threading optional cached gensym-owner map `prev-gm` across consecutive fast-path waves.
// local
// !caps: !jit
fn xa_umac_run_pass_core_gm(forms: Val, start_id: Val, pass_num: Val, allow_pre: Val, hset: Val, left: Val, ifm: Val, seen_unit: Val, imp_unqual: Val, prev_gm: Val) -> Val {
    let uforms = (if al_truthy(&(allow_pre)) { xa_xao_after_sep(forms) } else { forms });
    let seen_unit2 = xa_tr_macro_names(uforms, seen_unit);
    let _tmc = xa_tr_chk_macro_set(uforms, ifm, seen_unit2);
    let _tic = xa_tr_chk_unqual_imports(uforms, ifm, imp_unqual);
    let _tnc = xa_umac_chk_trait_names(uforms, imp_unqual);
    if xa_umac_has_defmacro_p(forms).is_none() {
        cons(true, vec![forms, hset, seen_unit2])
    } else if (pass_num >= 16) {
        cons(None, "Macro expansion meta-pass limit exceeded (max 16)")
    } else {
        let _pchk = (if (pass_num == 0) { xa_mod_chk_privs_pre(uforms) } else { true });
        let plan = xa_umac_plan_pass_lazy(forms, allow_pre, ifm);
        if head(plan).is_none() {
            plan
        } else {
            let pi = tail(plan);
            let ready = nth(0, pi);
            let helpers = nth(1, pi);
            let skel = nth(2, pi);
            let work = nth(3, pi);
            let rset = nth(4, pi);
            let hset2 = xa_umac_record_priv_helpers(helpers, hset);
            let fast = xa_umac_fast_exec_wave(ready, helpers, work, nth(12, pi), start_id, nth(5, pi), nth(9, pi), nth(10, pi), rset, nth(13, pi), nth(11, pi), prev_gm, left);
            if (!fast.is_none()) {
                let nforms = xa_umac_splice_skel(skel, nth(0, fast), None);
                xa_umac_run_pass_core_gm(nforms, nth(1, fast), (pass_num + 1), allow_pre, hset2, nth(4, fast), ifm, seen_unit2, imp_unqual, nth(3, fast))
            } else {
                let bundle = xa_umac_build_bundle(ready, helpers, nth(5, pi), nth(6, pi), nth(7, pi), nth(8, pi), nth(10, pi));
                let smgs = xa_umac_mg_uniq_loop(vec![forms], None, None);
                let bres = xa_umac_exec_batches(bundle, work, start_id, 0, None, true, 512, left, rset, smgs);
                if head(bres).is_none() {
                    bres
                } else {
                    let bo = tail(bres);
                    let nforms = xa_umac_splice_skel(skel, nth(0, bo), None);
                    xa_umac_run_pass_core_gm(nforms, nth(1, bo), (pass_num + 1), allow_pre, hset2, nth(3, bo), ifm, seen_unit2, imp_unqual, None)
                }
            }
        }
    }
}

/// Execute iterative macro-expansion waves (up to 16 passes), preferring the direct pure host fast path when eligible
/// and falling back seamlessly to sandbox batches, tracking every macro name defined in the unit across all waves.
/// Returns `(t final-forms hset seen-unit)` or `(nil . err-msg)`.
// !caps: !jit
pub fn xa_umac_run_pass_core(forms: Val, start_id: Val, pass_num: Val, allow_pre: Val, hset: Val, left: Val, ifm: Val, seen_unit: Val, imp_unqual: Val) -> Val {
    xa_umac_run_pass_core_gm(forms, start_id, pass_num, allow_pre, hset, left, ifm, seen_unit, imp_unqual, None)
}

/// Execute iterative macro-expansion waves (up to 16 passes) in sandbox batches, checking trait/macro collisions
/// against both `forms` and sibling metadata `ifm` on every wave and accumulating private macro helper candidates.
// !caps: !jit
pub fn xa_umac_run_pass_if(forms: Val, start_id: Val, pass_num: Val, allow_pre: Val, hset: Val, left: Val, ifm: Val) -> Val {
    let res = xa_umac_run_pass_core(forms, start_id, pass_num, allow_pre, hset, left, ifm, None, None);
    if head(res).is_none() {
        res
    } else {
        cons(true, cons(nth(0, tail(res)), nth(1, tail(res))))
    }
}

/// Execute iterative macro-expansion waves with no sibling interface metadata.
// !caps: !jit
pub fn xa_umac_run_pass_h(forms: Val, start_id: Val, pass_num: Val, allow_pre: Val, hset: Val, left: Val) -> Val {
    xa_umac_run_pass_if(forms, start_id, pass_num, allow_pre, hset, left, None)
}

/// Exception-safe (`xa-try`) iterative wave loop tracking cumulative macros `seen-all` and top-level unqualified
/// imports `imp-unqual` across every wave and on the final post-expansion forms for daemon/JIT builds. When
/// `mpm-allowed` is non-nil (Tier-1 private-module expansion), any Wave >= 1 macro input introducing a new
/// unqualified non-gensym symbol absent from the original source fails closed so dynamic multi-wave synthesis cannot
/// bypass caller ambient-shadow checks.
// !caps: (!try !jit)
pub fn xa_umac_run_pass_try_mpm(forms: Val, start_id: Val, pass_num: Val, hset: Val, left: Val, seen_all: Val, imp_unqual: Val, mpm_allowed: Val) -> Val {
    let htry = xa_try(
        (|| {
            let seen2 = xa_tr_macro_names(forms, seen_all);
            let _tmc = xa_tr_chk_macro_set(forms, None, seen2);
            let _tic = xa_tr_chk_unqual_imports(forms, None, imp_unqual);
            let _tnc = xa_umac_chk_trait_names(forms, imp_unqual);
            let hasm = xa_umac_has_defmacro_p(forms);
            let _symc = if (al_truthy(&(hasm)) && (pass_num > 0) && (!mpm_allowed.is_none())) {
                xa_mpm_chk_wave_syms_loop(vec![forms], mpm_allowed)
            } else {
                true
            };
            cons(hasm, seen2)
        })
    );
    if (!(al_at(htry, 0) == sym("ok"))) {
        cons(None, (if stringp(al_at(htry, 1)) { al_at(htry, 1) } else { format_sexp(al_at(htry, 1)) }))
    } else if (head(al_at(htry, 1))).is_none() {
        cons(true, cons(forms, hset))
    } else if (pass_num >= 16) {
        cons(None, "Macro expansion meta-pass limit exceeded (max 16)")
    } else {
        let seen2 = tail(al_at(htry, 1));
        let ptry = xa_try(
            (|| {
                let _pchk = (if (pass_num == 0) { xa_mod_chk_privs_pre(forms) } else { true });
                xa_umac_plan_pass_lazy(forms, None, None)
            })
        );
        if (!(al_at(ptry, 0) == sym("ok"))) {
            cons(None, (if stringp(al_at(ptry, 1)) { al_at(ptry, 1) } else { format_sexp(al_at(ptry, 1)) }))
        } else {
            let plan = al_at(ptry, 1);
            if head(plan).is_none() {
                plan
            } else {
                let pi = tail(plan);
                let ready = nth(0, pi);
                let helpers = nth(1, pi);
                let skel = nth(2, pi);
                let work = nth(3, pi);
                let rset = nth(4, pi);
                let hset2 = xa_umac_record_priv_helpers(helpers, hset);
                let ftry = xa_try(
                    (|| {
                        xa_umac_fast_exec_wave(ready, helpers, work, nth(12, pi), start_id, nth(5, pi), nth(9, pi), nth(10, pi), rset, nth(13, pi), nth(11, pi), None, left)
                    })
                );
                let fast = (if (al_at(ftry, 0) == sym("ok")) { al_at(ftry, 1) } else { None });
                if (!fast.is_none()) {
                    let stry = xa_try(
                        (|| {
                            xa_umac_splice_skel(skel, nth(0, fast), None)
                        })
                    );
                    if (!(al_at(stry, 0) == sym("ok"))) {
                        cons(None, (if stringp(al_at(stry, 1)) { al_at(stry, 1) } else { format_sexp(al_at(stry, 1)) }))
                    } else {
                        xa_umac_run_pass_try_mpm(al_at(stry, 1), nth(1, fast), (pass_num + 1), hset2, nth(4, fast), seen2, imp_unqual, mpm_allowed)
                    }
                } else {
                    let btry = xa_try(
                        (|| {
                            xa_umac_build_bundle(ready, helpers, nth(5, pi), nth(6, pi), nth(7, pi), nth(8, pi), nth(10, pi))
                        })
                    );
                    if (!(al_at(btry, 0) == sym("ok"))) {
                        cons(None, (if stringp(al_at(btry, 1)) { al_at(btry, 1) } else { format_sexp(al_at(btry, 1)) }))
                    } else {
                        let smgs = xa_umac_mg_uniq_loop(vec![forms], None, None);
                        let bres = xa_umac_exec_batches(al_at(btry, 1), work, start_id, 0, None, true, 512, left, rset, smgs);
                        if head(bres).is_none() {
                            bres
                        } else {
                            let bo = tail(bres);
                            let stry = xa_try(
                                (|| {
                                    xa_umac_splice_skel(skel, nth(0, bo), None)
                                })
                            );
                            if (!(al_at(stry, 0) == sym("ok"))) {
                                cons(None, (if stringp(al_at(stry, 1)) { al_at(stry, 1) } else { format_sexp(al_at(stry, 1)) }))
                            } else {
                                xa_umac_run_pass_try_mpm(al_at(stry, 1), nth(1, bo), (pass_num + 1), hset2, nth(3, bo), seen2, imp_unqual, mpm_allowed)
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Exception-safe (`xa-try`) iterative wave loop tracking cumulative macros `seen-all` and top-level unqualified
/// imports `imp-unqual` across every wave and on the final post-expansion forms for daemon/JIT builds.
// !caps: (!try !jit)
pub fn xa_umac_run_pass_try_core(forms: Val, start_id: Val, pass_num: Val, hset: Val, left: Val, seen_all: Val, imp_unqual: Val) -> Val {
    xa_umac_run_pass_try_mpm(forms, start_id, pass_num, hset, left, seen_all, imp_unqual, None)
}

/// macro-time helper copies (`<mod>/__xa_mh_<name>`, see xa-mod-rw-def-copy) only serve the macro program: drop them
/// from the expanded program so the run-time code is exactly the module's own definitions
pub fn xa_mh_copy_form_p(f: Val) -> Val {
    let fn_ = if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
        xa_def_hdr_name(nth(1, f))
    } else {
        None
    };
    if (!fn_.is_none()) {
        if al_truthy(&({
                let hn = string_downcase(head(f).to_string());
                ((hn == "def") || ((hn == "defun") || ((hn == "def-") || (hn == "defun-local"))))
            })) {
            (string_find(string_downcase(fn_.to_string()), "/__xa_mh_", 0) >= 0)
        } else {
            None
        }
    } else {
        None
    }
}

/// Filter out `<mod>/__xa_mh_*` macro-time helper copies from an expanded form list.
pub fn xa_mh_strip_loop(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_mh_copy_form_p(head(forms)))) {
        xa_mh_strip_loop(tail(forms), acc)
    } else {
        xa_mh_strip_loop(tail(forms), cons(head(forms), acc))
    }
}

/// Entry point removing module-internal macro-time helper copies after macro expansion finishes.
pub fn xa_mh_strip(forms: Val) -> Val {
    xa_mh_strip_loop(forms, None)
}

/// Privacy map of the `__xa_mod_priv_meta` record that module flattening put in macro-expanded `forms` (nil without
/// modules): enforcement strips the record before struct/data/trait expansion runs, so callers keep the map.
pub fn xa_umac_out_privmap(hasm: Val, forms: Val) -> Val {
    if al_truthy(&(hasm)) {
        nth(1, xa_mod_find_privmeta(forms, None, None, None, None))
    } else {
        None
    }
}

/// Give the helpers struct/data/trait expansion generated after a user-macro expansion stripped `__xa_mod_priv_meta`
/// (`make-*`, predicates, accessors, updaters, impl helpers, specializations of a private generic) the module privacy
/// the final enforcement of a macro-free build gives them, so `--no-macro-cache` matches a warm Tier-1 build byte for
/// byte.
pub fn xa_mod_localize_gen_privs(forms: Val, pm: Val) -> Val {
    xa_mod_localize_priv_defs(forms, pm, None)
}

/// Body of `xa-expand-user-macros-safe-opts` with fused prescan flags `pf` (`>= 0`) after `defmacro` detection.
// local
// !caps: !jit
fn xa_expand_user_macros_safe_body_pf(forms0: Val, allow_stash: Val, ifm: Val, pf: i64) -> Val {
    let pr = xa_umac_prep_opts_pf(forms0, allow_stash, ifm, pf);
    let hasm = nth(0, pr);
    let mforms = nth(1, pr);
    let start_id = nth(2, pr);
    let imp_unqual = nth(3, pr);
    let scope = nth(4, pr);
    let zero_mg = nth(5, pr);
    let res = xa_umac_run_pass_core_gm(mforms, start_id, 0, None, None, xa_umac_total_fuel(), ifm, None, imp_unqual, (if al_truthy(&(zero_mg)) { HashMap::new() } else { None }));
    if head(res).is_none() {
        res
    } else {
        let out0 = nth(0, tail(res));
        let hset = nth(1, tail(res));
        let out1 = (if al_truthy(&(hasm)) { xa_mod_enforce_privs(xa_mh_strip(out0)) } else { out0 });
        let _chk = xa_check_no_internal_ops_opts(out1, allow_stash);
        let _msc = xa_umac_chk_scope_traits(out1, scope);
        let out = xa_umac_prune_dead_helpers(out1, hset);
        cons(true, cons(out, xa_umac_out_privmap(hasm, out0)))
    }
}

/// Body of `xa-expand-user-macros-safe-opts` after `xa-umac-scan-mf-top` already confirmed a `defmacro` is present.
// local
// !caps: !jit
fn xa_expand_user_macros_safe_body(forms0: Val, allow_stash: Val, ifm: Val) -> Val {
    xa_expand_user_macros_safe_body_pf(forms0, allow_stash, ifm, -1)
}

/// Expand all user `defmacro` definitions safely in `--caps none` sandboxes, enforce module privacy, and prune
/// dead private helpers (optionally allowing host stash ops in trusted evaluator builds); returns
/// `(t forms . privmap)` (see `xa-umac-out-privmap`) or `(nil . err-msg)`.
// !caps: !jit
pub fn xa_expand_user_macros_safe_opts(forms0: Val, allow_stash: Val, ifm: Val) -> Val {
    if (xa_umac_scan_mf_top(forms0, None, None)).is_none() {
        cons(true, cons(forms0, None))
    } else {
        xa_expand_user_macros_safe_body(forms0, allow_stash, ifm)
    }
}

/// Daemon-safe (`xa-try`) newtype desugar around `xa-expand-user-macros-try-core`, returning its `(t forms . privmap)`
/// or `(nil . err-msg)`, with macro-generated newtype declarations desugared too.
// !caps: (!try !jit)
pub fn xa_expand_user_macros_try(forms0: Val) -> Val {
    let dtry = xa_try(
        (|| {
            xa_nt_desugar_forms(forms0)
        })
    );
    if (!(al_at(dtry, 0) == sym("ok"))) {
        cons(None, (if stringp(al_at(dtry, 1)) { al_at(dtry, 1) } else { format_sexp(al_at(dtry, 1)) }))
    } else {
        let r = xa_expand_user_macros_try_core(al_at(dtry, 1));
        if head(r).is_none() {
            r
        } else {
            let etry = xa_try(
                (|| {
                    xa_nt_desugar_forms(head(tail(r)))
                })
            );
            if (al_at(etry, 0) == sym("ok")) {
                cons(true, cons(al_at(etry, 1), tail(tail(r))))
            } else {
                cons(None, (if stringp(al_at(etry, 1)) { al_at(etry, 1) } else { format_sexp(al_at(etry, 1)) }))
            }
        }
    }
}

/// Daemon-safe (`xa-try`) entrypoint expanding user macros and returning `(t forms . privmap)` or `(nil . err-msg)`.
// !caps: (!try !jit)
pub fn xa_expand_user_macros_try_core(forms0: Val) -> Val {
    let htry = xa_try(
        (|| {
            xa_umac_has_defmacro_p(forms0)
        })
    );
    if (!(al_at(htry, 0) == sym("ok"))) {
        cons(None, (if stringp(al_at(htry, 1)) { al_at(htry, 1) } else { format_sexp(al_at(htry, 1)) }))
    } else if (al_at(htry, 1)).is_none() {
        let xtry = xa_try(
            (|| {
                xa_umac_chk_no_xam_defs(forms0)
            })
        );
        if (al_at(xtry, 0) == sym("ok")) {
            cons(true, cons(forms0, None))
        } else {
            cons(None, (if stringp(al_at(xtry, 1)) { al_at(xtry, 1) } else { format_sexp(al_at(xtry, 1)) }))
        }
    } else {
        let ptry = xa_try(
            (|| {
                xa_umac_prep(forms0)
            })
        );
        if (!(al_at(ptry, 0) == sym("ok"))) {
            cons(None, (if stringp(al_at(ptry, 1)) { al_at(ptry, 1) } else { format_sexp(al_at(ptry, 1)) }))
        } else {
            let pr = al_at(ptry, 1);
            let hasm = nth(0, pr);
            let mforms = nth(1, pr);
            let start_id = nth(2, pr);
            let imp_unqual = nth(3, pr);
            let scope = nth(4, pr);
            let res = xa_umac_run_pass_try_core(mforms, start_id, 0, None, xa_umac_total_fuel(), None, imp_unqual);
            if head(res).is_none() {
                res
            } else {
                let etry = xa_try(
                    (|| {
                        let out0 = head(tail(res));
                        let hset = tail(tail(res));
                        let out1 = (if al_truthy(&(hasm)) { xa_mod_enforce_privs(xa_mh_strip(out0)) } else { out0 });
                        let _chk = xa_check_no_internal_ops(out1);
                        let _msc = xa_umac_chk_scope_traits(out1, scope);
                        cons(xa_umac_prune_dead_helpers(out1, hset), xa_umac_out_privmap(hasm, out0))
                    })
                );
                if (al_at(etry, 0) == sym("ok")) {
                    cons(true, al_at(etry, 1))
                } else {
                    cons(None, (if stringp(al_at(etry, 1)) { al_at(etry, 1) } else { format_sexp(al_at(etry, 1)) }))
                }
            }
        }
    }
}

/// Top-level user macro expander raising a compile error on expansion failure (optionally allowing host stash ops).
// !caps: !jit
pub fn xa_expand_user_macros_opts(forms0: Val, allow_stash: Val) -> Val {
    xa_expand_user_macros_if(forms0, allow_stash, None)
}

/// Expand user macros (field type names of sibling XIF metadata `ifm` recognized), raising a compile error on failure;
/// returns `(forms . privmap)` for `xa-mod-localize-gen-privs`.
// !caps: !jit
pub fn xa_expand_user_macros_pm(forms0: Val, allow_stash: Val, ifm: Val) -> Val {
    let pf0 = xa_umac_prescan_top(forms0, None, 0);
    let nt_clean = ((pf0 & 20) == 0);
    let forms1 = (if al_truthy(&(nt_clean)) { forms0 } else { xa_nt_desugar_forms(forms0) });
    let pf = (if al_eq(forms1, forms0) { pf0 } else { -1 });
    let spm = None;
    if (xa_umac_scan_mf_top(forms1, None, None)).is_none() {
        cons(forms1, spm)
    } else {
        let r = xa_expand_user_macros_safe_body_pf(forms1, allow_stash, ifm, pf);
        if al_truthy(&(head(r))) {
            cons(
                xa_umac_nt_desugar_fast(head(tail(r))),
                (if tail(tail(r)).is_none() { spm } else { tail(tail(r)) })
            )
        } else {
            panic!("{}", concat("Macro expansion error: ", tail(r)));
        }
    }
}

/// Expand user macros after recognizing field type names supplied by sibling XIF metadata.
// !caps: !jit
pub fn xa_expand_user_macros_if(forms0: Val, allow_stash: Val, ifm: Val) -> Val {
    head(xa_expand_user_macros_pm(forms0, allow_stash, ifm))
}

/// Top-level user macro expander raising a compile error on expansion failure (fast no-op when no `defmacro` exists).
// !caps: !jit
pub fn xa_expand_user_macros(forms0: Val) -> Val {
    xa_expand_user_macros_opts(forms0, None)
}

/// Unified program frontend expansion: runs user macro expansion if `defmacro` is present, else normalizes vec literals and expands modules.
// !caps: !jit
pub fn xa_expand_program(forms0: Val) -> Val {
    xa_expand_program_if(forms0, None)
}

/// Check whether a formatted `f64` string already contains `.`, `e`, or `E` so integer-valued floats get a `.0` suffix.
pub fn xa_fmt_f64_has_dot_exp_p(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let cc = al_at(s, i);
        if ((cc == 46) || (cc == 101) || (cc == 69)) {
            true
        } else {
            xa_fmt_f64_has_dot_exp_p(s, (i + 1), n)
        }
    }
}

/// Format an `f64` value as valid readable Alien source (`1e999`, `-1e999`, or decimal with `.0`), failing closed on
/// `NaN` because Alien's reader has no `NaN` literal (emitting `(f64 "nan")` corrupts quoted data and invites capture).
pub fn xa_fmt_src_f64(x: Val) -> Val {
    if (!(x == x)) {
        panic!("{}", "Cannot serialize f64 NaN as Alien source (no NaN reader literal)");
    } else {
        let s = f64_to_str(x);
        if (s == "inf") {
            "1e999"
        } else if (s == "-inf") {
            "-1e999"
        } else if al_truthy(&(xa_fmt_f64_has_dot_exp_p(s, 0, s.len()))) {
            s
        } else {
            concat(s, ".0")
        }
    }
}

/// Recognize a proper `(__xa_vec_lit ...)` list form so the source printer renders it back as `#(...)`.
pub fn xa_fmt_src_is_veclit_p(v: Val) -> Val {
    if pairp(v).is_none() {
        None
    } else {
        let hd = head(v);
        if symbolp(hd) {
            (if (hd.to_string() == "__xa_vec_lit") { xa_std_proper_list_p(tail(v)) } else { None })
        } else {
            None
        }
    }
}

/// Recognize a proper 2-element `(unquote x)`, `(unquote-splicing x)`, or `(quasiquote x)` form for quasiquote depth tracking.
pub fn xa_fmt_src_is_qq_form_p(v: Val) -> Val {
    if (pairp(v) && symbolp(head(v)) && pairp(tail(v)) && tail(tail(v)).is_none()) {
        let hn = string_downcase(head(v).to_string());
        ((hn == "unquote") || ((hn == "unquote-splicing") || (hn == "quasiquote")))
    } else {
        None
    }
}

/// Return the element printer mode for vectors (`mode` inside `case` keys or quasiquote templates, else `4`).
pub fn xa_fmt_src_vec_mode(mode: Val) -> Val {
    if ((mode == 6) || (mode >= 10)) {
        mode
    } else {
        4
    }
}

/// Push reversed list elements onto the worklist using `(m0 m1 m2)` for indices `0`, `1`, and `>= 2`.
pub fn xa_fmt_src_push_rev_modes(relems: Val, idx: Val, m0: Val, m1: Val, m2: Val, stk: Val) -> Val {
    if relems.is_none() {
        stk
    } else {
        let itm = head(relems);
        let nxt = tail(relems);
        let em = (if (idx == 0) { m0 } else { (if (idx == 1) { m1 } else { m2 }) });
        let s1 = cons(cons(1, cons(em, itm)), stk);
        if nxt.is_none() {
            s1
        } else {
            let s2 = cons(cons(0, " "), s1);
            xa_fmt_src_push_rev_modes(nxt, (idx - 1), m0, m1, m2, s2)
        }
    }
}

/// Push reversed list elements separated by spaces onto the iterative S-expression source-printer worklist.
pub fn xa_fmt_src_push_rev_elems(relems: Val, mode: Val, stk: Val) -> Val {
    if relems.is_none() {
        stk
    } else {
        let itm = head(relems);
        let nxt = tail(relems);
        let s1 = cons(cons(1, cons(mode, itm)), stk);
        if nxt.is_none() {
            s1
        } else {
            let s2 = cons(cons(0, " "), s1);
            xa_fmt_src_push_rev_elems(nxt, mode, s2)
        }
    }
}

/// Push vector elements separated by spaces onto the iterative source-printer worklist using `vmode`.
pub fn xa_fmt_src_push_vec_elems(v: Val, i: Val, vmode: Val, stk: Val) -> Val {
    if (i < 0) {
        stk
    } else {
        let s1 = cons(cons(1, cons(vmode, al_vec_ref(v, i))), stk);
        let s2 = (if (i > 0) { cons(cons(0, " "), s1) } else { s1 });
        xa_fmt_src_push_vec_elems(v, (i - 1), vmode, s2)
    }
}

/// Push an improper dotted-pair tail (` . <tail>`) onto the iterative source-printer worklist.
pub fn xa_fmt_src_pair_tail(tail_2: Val, mode: Val, stk: Val) -> Val {
    if tail_2.is_none() {
        stk
    } else {
        let s1 = cons(cons(1, cons(mode, tail_2)), stk);
        cons(cons(0, " . "), s1)
    }
}

/// Collect a list spine in reverse order with element count and terminating tail, stopping before embedded
/// `__xa_vec_lit` forms (and before dotted `unquote`/`unquote-splicing`/`quasiquote` tails inside quasiquote).
pub fn xa_fmt_src_collect_list(cur: Val, mode: Val, acc: Val, cnt: Val) -> Val {
    if pairp(cur).is_none() {
        vec![acc, cur, cnt]
    } else if al_truthy(&(xa_fmt_src_is_veclit_p(cur))) {
        vec![acc, cur, cnt]
    } else if ((mode >= 10) && (cnt > 0) && al_truthy(&(xa_fmt_src_is_qq_form_p(cur)))) {
        vec![acc, cur, cnt]
    } else {
        xa_fmt_src_collect_list(tail(cur), mode, cons(head(cur), acc), (cnt + 1))
    }
}

/// Compute `(m0 m1 m2)` child modes for a list pair, mirroring `xa-nvl-modes` / `xa-nvl-visit-qq-pair` so
/// code-position `(quote <f64>)` unquotes only in true code mode (never inside quotes, quasiquotes, or `case` keys).
pub fn xa_fmt_src_list_modes(mode: Val, item: Val) -> Val {
    let hd = head(item);
    let tl = tail(item);
    let hn = (if symbolp(hd) { string_downcase(hd.to_string()) } else { "" });
    if (mode >= 10) {
        if (((hn == "unquote") || (hn == "unquote-splicing")) && pairp(tl) && tail(tl).is_none()) {
            let nk = (if (mode == 10) { 1 } else { (mode - 1) });
            vec![1, nk, nk]
        } else if ((hn == "quasiquote") && pairp(tl) && tail(tl).is_none()) {
            vec![1, (mode + 1), (mode + 1)]
        } else {
            vec![mode, mode, mode]
        }
    } else if (mode == 4) {
        vec![4, 4, 4]
    } else if (mode == 6) {
        vec![6, 6, 6]
    } else if (mode == 5) {
        vec![6, 1, 1]
    } else if (hn == "quote") {
        vec![1, 4, 4]
    } else if (hn == "quasiquote") {
        vec![1, 10, 10]
    } else if (hn == "case") {
        vec![1, 1, 5]
    } else {
        vec![1, 1, 1]
    }
}

/// Render a pair form as `#(...)`, `'datum` (unquoting f64 only in true code mode), or a proper/dotted list.
pub fn xa_fmt_src_pair(item: Val, mode: Val, stk: Val, out: Val, lp: Val, rp: Val) -> Val {
    if al_truthy(&(xa_fmt_src_is_veclit_p(item))) {
        let elems = tail(item);
        if elems.is_none() {
            xa_fmt_src_loop(stk, cons("#()", out), lp, rp)
        } else {
            let s1 = cons(cons(0, rp), stk);
            let s2 = xa_fmt_src_push_rev_elems(reverse(elems), xa_fmt_src_vec_mode(mode), s1);
            xa_fmt_src_loop(s2, cons(concat("#", lp), out), lp, rp)
        }
    } else if al_truthy(&(xa_std_is_quote_form(item))) {
        let qval = nth(1, item);
        if ((mode == 1) && f64p(qval)) {
            xa_fmt_src_loop(stk, cons(xa_fmt_src_f64(qval), out), lp, rp)
        } else {
            xa_fmt_src_loop(cons(cons(1, cons(4, qval)), stk), cons("'", out), lp, rp)
        }
    } else {
        let col = xa_fmt_src_collect_list(item, mode, None, 0);
        let relems = nth(0, col);
        let tail_2 = nth(1, col);
        let cnt = nth(2, col);
        let ms = xa_fmt_src_list_modes(mode, item);
        let m0 = nth(0, ms);
        let m1 = nth(1, ms);
        let m2 = nth(2, ms);
        let s1 = cons(cons(0, rp), stk);
        let s2 = xa_fmt_src_pair_tail(tail_2, m2, s1);
        let s3 = xa_fmt_src_push_rev_modes(relems, (cnt - 1), m0, m1, m2, s2);
        xa_fmt_src_loop(s3, cons(lp, out), lp, rp)
    }
}

/// Iterative stack-based S-expression printer turning expanded AST values back into valid Alien source text.
pub fn xa_fmt_src_loop(stk: Val, out: Val, lp: Val, rp: Val) -> Val {
    if stk.is_none() {
        xa_std_join_rev(out)
    } else {
        let top = head(stk);
        let rem = tail(stk);
        let tag = head(top);
        if (tag == 0) {
            xa_fmt_src_loop(rem, cons(tail(top), out), lp, rp)
        } else {
            let payload = tail(top);
            let mode = head(payload);
            let item = tail(payload);
            if item.is_none() {
                xa_fmt_src_loop(rem, cons("nil", out), lp, rp)
            } else if symbolp(item) {
                xa_fmt_src_loop(rem, cons(xa_std_sym_repr(item.to_string()), out), lp, rp)
            } else if f64p(item) {
                xa_fmt_src_loop(rem, cons(xa_fmt_src_f64(item), out), lp, rp)
            } else if numberp(item) {
                xa_fmt_src_loop(rem, cons(item.to_string(), out), lp, rp)
            } else if stringp(item) {
                xa_fmt_src_loop(rem, cons(xa_std_escape_str(item), out), lp, rp)
            } else if vecp(item) {
                let n = item.len();
                if (n == 0) {
                    xa_fmt_src_loop(rem, cons("#()", out), lp, rp)
                } else {
                    let s1 = cons(cons(0, rp), rem);
                    let s2 = xa_fmt_src_push_vec_elems(item, (n - 1), xa_fmt_src_vec_mode(mode), s1);
                    xa_fmt_src_loop(s2, cons(concat("#", lp), out), lp, rp)
                }
            } else if pairp(item) {
                xa_fmt_src_pair(item, mode, rem, out, lp, rp)
            } else {
                xa_fmt_src_loop(rem, cons(format_sexp(item), out), lp, rp)
            }
        }
    }
}

/// Format a sequence of top-level expanded forms separated by blank lines into a source program string.
pub fn xa_fmt_src_prog_loop(forms: Val, acc: Val, lp: Val, rp: Val) -> Val {
    if forms.is_none() {
        xa_std_join_rev(cons("\n", acc))
    } else {
        let job = cons(1, cons(1, head(forms)));
        let fstr = xa_fmt_src_loop(vec![job], None, lp, rp);
        let nxt = tail(forms);
        if nxt.is_none() {
            xa_fmt_src_prog_loop(nxt, cons(fstr, acc), lp, rp)
        } else {
            xa_fmt_src_prog_loop(nxt, cons("\n\n", cons(fstr, acc)), lp, rp)
        }
    }
}

/// Build `#(rset m0 m1 m2 hi lmask lm0 lm1 lm2 lhi)` pre-filter matching length, first byte, and last byte of `ready` macros.
// local
fn xa_umac_build_rmeta_ex(ready: Val, rset: Val, m0: Val, m1: Val, m2: Val, hi: Val, lmask: Val, lm0: Val, lm1: Val, lm2: Val, lhi: Val) -> Val {
    if ready.is_none() {
        vec![rset, m0, m1, m2, hi, lmask, lm0, lm1, lm2, lhi]
    } else {
        let mn = string_downcase((nth(1, head(ready))).to_string());
        let n = mn.len();
        let c = (if (n > 0) { al_at(mn, 0) } else { 0 });
        let lc = (if (n > 0) { al_at(mn, al_wrap((n - 1))) } else { 0 });
        let nlm = (lmask | al_wrap((1 << ((if (n < 60) { n } else { 60 }) & 63))));
        let v1 = xa_umac_mask_add_byte(c, m0, m1, m2, hi);
        let v2 = if ((c >= 97) && (c <= 122)) {
            xa_umac_mask_add_byte(al_wrap((c - 32)), al_at(v1, 0), al_at(v1, 1), al_at(v1, 2), al_at(v1, 3))
        } else {
            v1
        };
        let lv1 = xa_umac_mask_add_byte(lc, lm0, lm1, lm2, lhi);
        let lv2 = if ((lc >= 97) && (lc <= 122)) {
            xa_umac_mask_add_byte(al_wrap((lc - 32)), al_at(lv1, 0), al_at(lv1, 1), al_at(lv1, 2), al_at(lv1, 3))
        } else {
            lv1
        };
        xa_umac_build_rmeta_ex(tail(ready), rset, al_at(v2, 0), al_at(v2, 1), al_at(v2, 2), al_at(v2, 3), nlm, al_at(lv2, 0), al_at(lv2, 1), al_at(lv2, 2), al_at(lv2, 3))
    }
}

