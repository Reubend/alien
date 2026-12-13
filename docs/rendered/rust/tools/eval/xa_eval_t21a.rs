// [Alien pure view (rust) | 213 fns, 0 structs | 1 effectful]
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

/// Unforgeable marker function tagging the base type of a desugared newtype carrier `(struct Hdr (field (<tag> Base)))`.
pub fn xae_t21a_ntbase_tag() -> Val {
    None
}

/// True when `x` is a carrier base wrapper `(<xae-t21a-ntbase-tag> Base)`.
pub fn xae_t21a_ntbase_p(x: Val) -> bool {
    (
        pairp(x) &&
        (al_eq(head(x), xae_t21a_ntbase_tag) && (pairp(tail(x)) && tail(tail(x)).is_none()))
    )
}

/// True when a struct field-spec list `r2` is a single newtype carrier field `((field (<tag> Base)))`.
pub fn xae_t21a_carrier_r2_p(r2: Val) -> bool {
    if pairp(r2) {
        if tail(r2).is_none() {
            {
                let f0 = head(r2);
                if pairp(f0) {
                    if symbolp(head(f0)) {
                        if (!head(f0).is_none()) {
                            if pairp(tail(f0)) {
                                (if tail(tail(f0)).is_none() { xae_t21a_ntbase_p(head(tail(f0))) } else { None })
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

/// True when `args` of a `(struct ...)` form is a desugared newtype carrier `(Hdr (field (<tag> Base)))`.
pub fn xae_t21a_carrier_args_p(args: Val) -> bool {
    (if pairp(args) { xae_t21a_carrier_r2_p(tail(args)) } else { None })
}

/// True when top-level form `f` is a desugared newtype carrier `(struct Hdr (field (<tag> Base)))`.
pub fn xae_t21a_carrier_p(f: Val) -> bool {
    if pairp(f) {
        if symbolp(head(f)) {
            if (!head(f).is_none()) {
                if (string_downcase(head(f).to_string()) == "struct") {
                    xae_t21a_carrier_args_p(tail(f))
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

/// Unwrap a carrier field list `((field (<tag> Base)))` to `((field Base))` for generic struct field readers.
pub fn xae_t21a_unwrap_carrier_r2(r2: Val) -> Val {
    let f0 = head(r2);
    vec![vec![head(f0), head(tail(head(tail(f0))))]]
}

/// Record newtype base metadata into `smap` during type prescanning when `f` is a desugared newtype carrier.
pub fn xae_t21a_prescan_carrier(f: Val, nm: String, tps: Val, smap: Val) -> Val {
    if (!al_truthy(&(xae_t21a_carrier_p(f)))) {
        smap
    } else {
        let f0 = nth(2, f);
        let field = head(f0);
        let base = head(tail(head(tail(f0))));
        let prev = al_map_get_or(smap, sym("__nt_names"), None);
        map_put(map_put(smap, string_to_symbol(concat("__nt_base:", nm)), vec![tps, base, field]), sym("__nt_names"), cons(nm, prev))
    }
}

/// Rejects non-symbols, booleans, keywords, `!`-prefixed names, reader forms, and internal prefixes.
// local
fn xae_t21a_valid_sym_p(s: Val) -> bool {
    if (symbolp(s).is_none() || s.is_none() || al_eq(s, true)) {
        None
    } else {
        let low = string_downcase(s.to_string());
        let n = low.len();
        if (n == 0) {
            None
        } else if ((low == "nil") || (low == "t")) {
            None
        } else if ((al_at(low, 0) == 58) || (al_at(low, 0) == 33)) {
            None
        } else if ((low == "&rest") ||
            (low == "quote") ||
            (low == "quasiquote") ||
            (low == "unquote") ||
            (low == "unquote-splicing")) {
            None
        } else if (al_truthy(&(xae_str_pfx_p(low, "__xa_"))) ||
            al_truthy(&(xae_str_pfx_p(low, "__xam_"))) ||
            al_truthy(&(xae_str_pfx_p(low, "xa-std-")))) {
            None
        } else {
            true
        }
    }
}

/// Restricts `xae-t21a-valid-sym-p` to unqualified local binder names (no `/`).
// local
fn xae_t21a_valid_binder_p(s: Val) -> bool {
    if al_truthy(&(xae_t21a_valid_sym_p(s))) {
        (string_find(s.to_string(), "/", 0) < 0)
    } else {
        None
    }
}

/// Legal user type or type-parameter identifier: excludes builtins, `_`, and declaration keywords.
// local
fn xae_t21a_valid_type_ident_p(s: Val) -> bool {
    if al_truthy(&(xae_t21a_valid_binder_p(s))) {
        {
            let low = string_downcase(s.to_string());
            (
                (string_find(low, "|", 0) >= 0) ||
                (string_find(
                    "|any|t|nil|_|?|or|tuple|future|i64|int|num|number|fixnum|f64|float|bool|boolean|str|string|sym|symbol|slice|strbuf|f64-vec|i64-vec|f32-vec|i32-vec|u8-vec|vec|vector|pvec|map|pid|pair|list|fn|function|values|struct|defstruct|data|type|newtype|trait|impl|record|dyn|pack-dyn|module|import|export|",
                    concat("|", low, "|"),
                    0
                ) < 0)
            )
        }
    } else {
        None
    }
}

/// Legal `!e` effect parameter in a newtype header (excludes capabilities, `!pure`, `!unique`, and FBIP bases).
// local
fn xae_t21a_valid_eff_param_p(s: Val) -> bool {
    if symbolp(s) {
        if (!s.is_none()) {
            if (!(al_eq(s, true))) {
                {
                    let low = string_downcase(s.to_string());
                    let n = low.len();
                    if (n > 1) {
                        if (al_at(low, 0) == 33) {
                            if (string_find(low, "/", 0) < 0) {
                                {
                                    let tail_2 = (&low[1..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                                    if (!(tail_2 == "pure")) {
                                        if (!(tail_2 == "unique")) {
                                            if (!al_truthy(&(xae_cap_name_valid_p(tail_2)))) {
                                                if (!al_truthy(&(xae_type_fbip_base_p(tail_2)))) {
                                                    if (!(tail_2 == "record")) {
                                                        (if (!(tail_2 == "strbuf")) { xae_t21a_valid_binder_p(string_to_symbol(tail_2)) } else { None })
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

/// Legal base-type symbol: plain or qualified non-reserved symbols, or `!`-prefixed valid symbols (rejecting `!nil`, `!123`).
// local
fn xae_t21a_valid_type_sym_p(s: Val) -> bool {
    if symbolp(s) {
        if (!s.is_none()) {
            if (!(al_eq(s, true))) {
                {
                    let low = string_downcase(s.to_string());
                    let n = low.len();
                    if (n > 0) {
                        if (!(low == "_")) {
                            if (!(al_at(low, 0) == 47)) {
                                if (!(al_at(low, al_wrap((n - 1))) == 47)) {
                                    if (al_at(low, 0) == 33) {
                                        if (n > 1) {
                                            {
                                                let base = (&low[1..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                                                let p = try_parse_lisp(base);
                                                if (!(base == "_")) {
                                                    if (!(al_at(base, 0) == 47)) {
                                                        if al_eq(al_at(p, 0), sym("ok")) {
                                                            if (al_at(p, 1) == vec![string_to_symbol(base)]) {
                                                                xae_t21a_valid_sym_p(string_to_symbol(base))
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
                                        xae_t21a_valid_sym_p(s)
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
}

/// Validates newtype header parameters and rejects duplicates (case-insensitively, including the type name).
// local
fn xae_t21a_check_tparams(ps: Val, seen: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let tp = head(ps);
        let ok = al_or(xae_t21a_valid_type_ident_p(tp), || xae_t21a_valid_eff_param_p(tp));
        let low = if al_truthy(&(ok)) {
            string_downcase(tp.to_string())
        } else {
            xae_raise(concat("newtype: invalid type parameter ", xae_format_sexp(tp)))
        };
        if seen.contains_key(low) {
            xae_raise(concat("newtype: duplicate type parameter ", xae_format_sexp(tp)))
        } else {
            xae_t21a_check_tparams(tail(ps), map_put(seen, low, true), cons(low, acc))
        }
    }
}

/// Validates a newtype header (`Name` or `(Name tp1 ...)`), returning the list of lowercased parameter names.
// local
fn xae_t21a_check_hdr(hdr: Val) -> Val {
    if (symbolp(hdr) && (!hdr.is_none())) {
        if al_truthy(&(xae_t21a_valid_type_ident_p(hdr))) {
            None
        } else {
            xae_raise(concat("newtype: invalid type name ", xae_format_sexp(hdr)))
        }
    } else if (pairp(hdr) &&
        al_truthy(&(xae_proper_list_p(hdr))) &&
        al_truthy(&(xae_t21a_valid_type_ident_p(head(hdr))))) {
        if pairp(tail(hdr)) {
            xae_t21a_check_tparams(tail(hdr), map_put(HashMap::new(), string_downcase(head(hdr).to_string()), true), None)
        } else {
            xae_raise(concat("newtype: generic type header expects at least 1 type parameter ", xae_format_sexp(hdr)))
        }
    } else {
        xae_raise(concat("newtype: invalid type header ", xae_format_sexp(hdr)))
    }
}

/// Raises message 17 if any symbol inside a vector length expression names a header type parameter in `tpset`.
// local
fn xae_t21a_chk_len_expr(e: Val, tpset: Val) -> bool {
    if (symbolp(e) && (!e.is_none())) {
        let low = string_downcase(e.to_string());
        if tpset.contains_key(low) {
            xae_raise(concat("newtype: length parameter ", low, " is not supported in a newtype header"))
        } else {
            true
        }
    } else if pairp(e) {
        xae_t21a_chk_len_expr(head(e), tpset);
        xae_t21a_chk_len_expr(tail(e), tpset)
    } else {
        true
    }
}

/// Recursively scans a newtype base type for any header type parameter used as a vector length index (message 17).
// local
fn xae_t21a_chk_no_len_param(ty: Val, tpset: Val) -> bool {
    if (!(pairp(ty) && al_truthy(&(xae_proper_list_p(ty))) && symbolp(head(ty)) && (!head(ty).is_none()))) {
        true
    } else {
        let hs = xae_unbang_type_str(head(ty));
        let args = tail(ty);
        let n = xae_proper_list_len_loop(args, 0);
        if (((hs == "vec") || (hs == "vector")) && (n == 2)) {
            xae_t21a_chk_no_len_param(head(args), tpset);
            xae_t21a_chk_len_expr(head(tail(args)), tpset)
        } else if (al_truthy(&(xae_typed_vec_head_p(hs))) && (n == 1)) {
            xae_t21a_chk_len_expr(head(args), tpset)
        } else {
            xae_t21a_chk_no_len_list(args, tpset)
        }
    }
}

/// Helper walking child type expressions for `xae-t21a-chk-no-len-param`.
// local
fn xae_t21a_chk_no_len_list(xs: Val, tpset: Val) -> bool {
    if (!pairp(xs)) {
        true
    } else {
        xae_t21a_chk_no_len_param(head(xs), tpset);
        xae_t21a_chk_no_len_list(tail(xs), tpset)
    }
}

/// Validates a `(newtype Hdr Base [field])` form (messages 1-8 and 17) and emits `(struct Hdr (field (<tag> Base)))`.
// local
fn xae_t21a_desugar_one(f: Val) -> Val {
    if ((!al_truthy(&(xae_proper_list_p(f)))) || (!pairp(tail(f))) || (!pairp(tail(tail(f))))) {
        xae_raise("newtype: expected (newtype Name BaseType [field-name])")
    } else {
        let hdr = head(tail(f));
        let base = nth(2, f);
        let rest = tail(tail(tail(f)));
        let tps = xae_t21a_check_hdr(hdr);
        let _bt = if (al_truthy(&(xae_t21a_valid_type_sym_p(base))) ||
                (pairp(base) &&
                    al_truthy(&(xae_proper_list_p(base))) &&
                    al_truthy(&(xae_t21a_valid_type_sym_p(head(base)))) &&
                    pairp(tail(base)))) {
            true
        } else {
            xae_raise(concat("newtype: invalid base type ", xae_format_sexp(base)))
        };
        let field = (if rest.is_none() { sym("val") } else { (if (pairp(rest) && tail(rest).is_none()) { {
            let fn_ = head(rest);
            if (al_truthy(&(xae_t21a_valid_binder_p(fn_))) &&
                (!(fn_.to_string() == "_")) &&
                (!(string_downcase(fn_.to_string()) == "p"))) {
                fn_
            } else {
                xae_raise(concat("newtype: invalid field name ", xae_format_sexp(fn_)))
            }
        } } else { xae_raise("newtype: expected (newtype Name BaseType [field-name])") }) });
        let _nl = if tps.is_none() {
            true
        } else {
            xae_t21a_chk_no_len_param(base, xae_tparam_set(tps, HashMap::new()))
        };
        vec![sym("struct"), hdr, vec![field, vec![xae_t21a_ntbase_tag, base]]]
    }
}

/// True when `hd` names `newtype`, `macros/newtype`, or `<alias>/newtype` for an active `macros` alias in `maliases`.
// local
fn xae_t21a_newtype_head_p(hd: Val, maliases: Val) -> bool {
    if symbolp(hd) {
        if (!hd.is_none()) {
            {
                let s = string_downcase(hd.to_string());
                (
                    (s == "newtype") ||
                    (
                        (s.len() > 8) &&
                        (
                            ((&s[al_wrap((s.len() - 8))..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "/newtype") &&
                            maliases.contains_key((&s[0..al_wrap((s.len() - 8))] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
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

/// True when `forms` defines an explicit `(module macros ...)` declaration.
// local
fn xae_t21a_has_macros_mod_p(forms: Val) -> bool {
    if (!pairp(forms)) {
        None
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (!head(f).is_none()) &&
            (string_downcase(head(f).to_string()) == "module") &&
            pairp(tail(f)) &&
            symbolp(head(tail(f))) &&
            (!head(tail(f)).is_none()) &&
            (string_downcase(head(tail(f)).to_string()) == "macros")) {
            true
        } else {
            xae_t21a_has_macros_mod_p(tail(forms))
        }
    }
}

/// Extract the `:as` alias from an `(import macros ...)` form, returning `(is-macros-import . alias-or-nil)`.
// local
fn xae_t21a_parse_macros_import(f: Val) -> Val {
    if (pairp(f) &&
        symbolp(head(f)) &&
        (!head(f).is_none()) &&
        (string_downcase(head(f).to_string()) == "import") &&
        pairp(tail(f)) &&
        symbolp(head(tail(f))) &&
        (!head(tail(f)).is_none()) &&
        (string_downcase(head(tail(f)).to_string()) == "macros") &&
        al_truthy(&(xae_proper_list_p(f)))) {
        cons(true, xae_t21a_find_as_alias(tail(tail(f))))
    } else {
        cons(None, None)
    }
}

/// Scan import option list for `:as <sym>` and return the lowercased alias string or nil.
// local
fn xae_t21a_find_as_alias(opts: Val) -> Val {
    if (!pairp(opts)) {
        None
    } else if (symbolp(head(opts)) &&
        (!head(opts).is_none()) &&
        (string_downcase(head(opts).to_string()) == ":as") &&
        pairp(tail(opts)) &&
        symbolp(head(tail(opts))) &&
        (!head(tail(opts)).is_none())) {
        string_downcase(head(tail(opts)).to_string())
    } else {
        xae_t21a_find_as_alias(tail(opts))
    }
}

/// Walk `let`/`let*`/`par-let` binding initializers (skipping binding pair heads like `(newtype 5)`) for `xae-t21a-chk-nested`.
// local
fn xae_t21a_chk_nested_bnds(bnds: Val, maliases: Val) -> bool {
    if (!pairp(bnds)) {
        true
    } else {
        let b = head(bnds);
        if (pairp(b) && pairp(tail(b))) {
            xae_t21a_chk_nested_list(tail(b), maliases);
        } else {
            true;
        }
        xae_t21a_chk_nested_bnds(tail(bnds), maliases)
    }
}

/// Reject any nested `(newtype Name Base ...)` declaration (2+ args) in expression position (message 9),
/// while allowing binders, parameters, and 1-arg forms named `newtype`.
// local
fn xae_t21a_chk_nested(e: Val, maliases: Val) -> bool {
    if (!pairp(e)) {
        true
    } else {
        let hd = head(e);
        if (symbolp(hd) && (!hd.is_none())) {
            let hn = string_downcase(hd.to_string());
            if ((hn == "quote") ||
                (hn == "quasiquote") ||
                (hn == "__xa_vec_lit") ||
                (hn == "defmacro") ||
                (hn == "struct") ||
                (hn == "defstruct") ||
                (hn == "data") ||
                (hn == "type")) {
                true
            } else if (((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) &&
                pairp(tail(e)) &&
                pairp(tail(tail(e)))) {
                xae_t21a_chk_nested_list(tail(tail(tail(e))), maliases)
            } else if ((hn == "lambda") && pairp(tail(e))) {
                xae_t21a_chk_nested_list(tail(tail(e)), maliases)
            } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) && pairp(tail(e))) {
                xae_t21a_chk_nested_bnds(head(tail(e)), maliases);
                xae_t21a_chk_nested_list(tail(tail(e)), maliases)
            } else if (al_truthy(&(xae_t21a_newtype_head_p(hd, maliases))) && pairp(tail(e)) && pairp(tail(tail(e)))) {
                xae_raise("newtype: a newtype declaration is only allowed at top level or directly inside a module")
            } else {
                xae_t21a_chk_nested_list(tail(e), maliases)
            }
        } else {
            xae_t21a_chk_nested(hd, maliases);
            xae_t21a_chk_nested_list(tail(e), maliases)
        }
    }
}

/// Walk a list of sub-expressions for `xae-t21a-chk-nested`.
// local
fn xae_t21a_chk_nested_list(xs: Val, maliases: Val) -> bool {
    if (!pairp(xs)) {
        true
    } else {
        xae_t21a_chk_nested(head(xs), maliases);
        xae_t21a_chk_nested_list(tail(xs), maliases)
    }
}

/// Desugar one scope's forms (top level or module body), returning `(values out-forms found-newtype-p)`.
// local
fn xae_t21a_desugar_scope(forms: Val, maliases: Val, has_mm: bool, in_mod: bool, acc: Val, found: bool) -> Val {
    if (!pairp(forms)) {
        (reverse(acc), found)
    } else {
        let f = head(forms);
        if (!pairp(f)) {
            xae_t21a_desugar_scope(tail(forms), maliases, has_mm, in_mod, cons(f, acc), found)
        } else if al_truthy(&(xae_t21a_newtype_head_p(head(f), maliases))) {
            xae_t21a_desugar_scope(tail(forms), maliases, has_mm, in_mod, cons(xae_t21a_desugar_one(f), acc), true)
        } else if ((!al_truthy(&(in_mod))) &&
            symbolp(head(f)) &&
            (!head(f).is_none()) &&
            (string_downcase(head(f).to_string()) == "module") &&
            pairp(tail(f)) &&
            al_truthy(&(xae_proper_list_p(f)))) {
            let (mbody, mfound) = xae_t21a_desugar_scope(tail(tail(f)), map_put(HashMap::new(), "macros", true), has_mm, true, None, None);
            let mbody2 = if (al_truthy(&(mfound)) && (!al_truthy(&(has_mm)))) {
                xae_t21a_strip_macros_imports(mbody, None)
            } else {
                mbody
            };
            xae_t21a_desugar_scope(tail(forms), maliases, has_mm, in_mod, cons(cons(head(f), cons(head(tail(f)), mbody2)), acc), (if al_truthy(&(found)) { found } else { mfound }))
        } else {
            let mi = xae_t21a_parse_macros_import(f);
            if al_truthy(&(head(mi))) {
                let ma2 = (if tail(mi).is_none() { maliases } else { map_put(maliases, tail(mi), true) });
                xae_t21a_desugar_scope(tail(forms), ma2, has_mm, in_mod, cons(f, acc), found)
            } else {
                xae_t21a_chk_nested(f, maliases);
                xae_t21a_desugar_scope(tail(forms), maliases, has_mm, in_mod, cons(f, acc), found)
            }
        }
    }
}

/// Drop synthetic `(import macros ...)` directives when no `(module macros ...)` is defined and newtype was used.
// local
fn xae_t21a_strip_macros_imports(forms: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        reverse(acc)
    } else {
        let mi = xae_t21a_parse_macros_import(head(forms));
        xae_t21a_strip_macros_imports(tail(forms), (if al_truthy(&(head(mi))) { acc } else { cons(head(forms), acc) }))
    }
}

/// Entry point called by `xae-eval-program` to desugar compiler-native `newtype` declarations across top level and modules.
pub fn xae_t21a_desugar_forms(forms: Val) -> Val {
    let has_mm = xae_t21a_has_macros_mod_p(forms);
    let (out, found) = xae_t21a_desugar_scope(forms, map_put(HashMap::new(), "macros", true), has_mm, None, None, None);
    if (al_truthy(&(found)) && (!al_truthy(&(has_mm)))) {
        xae_t21a_strip_macros_imports(out, None)
    } else {
        out
    }
}

/// Extract the base target newtype name of `ty` (unwrapping refinements, `!`, and type aliases), or nil if non-newtype.
// local
fn xae_t21a_base_target(ty: Val, tpset: Val, smap: Val, depth: i64) -> Val {
    if (depth > 32) {
        None
    } else if (symbolp(ty) && (!ty.is_none())) {
        let s = xae_unbang_type_str(ty);
        if tpset.contains_key(s) {
            None
        } else if smap.contains_key(string_to_symbol(concat("__nt_base:", s))) {
            s
        } else if (!((xae_lookup_alias(s, smap)).is_none())) {
            let ar = xae_lookup_alias(s, smap);
            if (al_at(ar, 0)).is_none() {
                xae_t21a_base_target(al_at(ar, 1), HashMap::new(), smap, al_wrap((depth + 1)))
            } else {
                None
            }
        } else {
            None
        }
    } else if (pairp(ty) && symbolp(head(ty)) && (!head(ty).is_none())) {
        let hs = xae_unbang_type_str(head(ty));
        if smap.contains_key(string_to_symbol(concat("__nt_base:", hs))) {
            hs
        } else if al_truthy(&(xae_t12_refine_p(ty, smap, tpset))) {
            xae_t21a_base_target(head(ty), tpset, smap, al_wrap((depth + 1)))
        } else if (!((xae_lookup_alias(hs, smap)).is_none())) {
            let ar = xae_lookup_alias(hs, smap);
            xae_t21a_base_target(al_at(ar, 1), xae_tparam_set(al_at(ar, 0), HashMap::new()), smap, al_wrap((depth + 1)))
        } else {
            None
        }
    } else {
        None
    }
}

/// Slice an ordered cycle path starting at `target`, returning `("a" "b" ... "a")`.
// local
fn xae_t21a_cycle_slice(path: XaeStrList, target: String) -> XaeStrList {
    if (!pairp(path)) {
        vec![target]
    } else if (head(path) == target) {
        append(path, vec![target])
    } else {
        xae_t21a_cycle_slice(tail(path), target)
    }
}

/// True when `target` already appears in `path`.
// local
fn xae_t21a_in_path_p(path: XaeStrList, target: String) -> bool {
    if pairp(path) {
        (if (head(path) == target) { true } else { xae_t21a_in_path_p(tail(path), target) })
    } else {
        None
    }
}

/// Follow newtype base links from `nm`, raising message 16 on any cycle.
// local
fn xae_t21a_check_one_cycle(nm: String, path: XaeStrList, smap: Val) -> bool {
    let rec = smap.get(string_to_symbol(concat("__nt_base:", nm)));
    if rec.is_none() {
        true
    } else {
        let tpset = xae_tparam_set(al_at(rec, 0), HashMap::new());
        let nxt = xae_t21a_base_target(al_at(rec, 1), tpset, smap, 0);
        if nxt.is_none() {
            true
        } else if al_truthy(&(xae_t21a_in_path_p(path, nxt))) {
            xae_raise(concat("newtype: cyclic newtype definition ", string_join(xae_t21a_cycle_slice(path, nxt), " -> ")))
        } else {
            xae_t21a_check_one_cycle(nxt, append(path, vec![nxt]), smap)
        }
    }
}

/// True when a newtype's raw base (or chain target) is `!`-prefixed (affine newtype), following newtype chains with the
/// type aliases of each base expanded as the compiler expands them before it collects newtype bases.
// local
fn xae_t21a_base_affine_p(ty: Val, tpset: Val, smap: Val, depth: i64) -> bool {
    if (depth > 32) {
        None
    } else {
        let ex = xae_t21a_unwrap_nt(xae_t21a_ta_exp(ty, tpset, HashMap::new(), None, smap, 0), tpset, smap);
        let hd = (if (symbolp(ex) && (!ex.is_none())) { ex } else { (if (pairp(ex) && symbolp(head(ex)) && (!head(ex).is_none())) { head(ex) } else { None }) });
        let s = (if hd.is_none() { "" } else { string_downcase(hd.to_string()) });
        if hd.is_none() {
            None
        } else if al_truthy(&(xae_sym_bang_p(hd))) {
            true
        } else if (symbolp(ex) && tpset.contains_key(s)) {
            None
        } else if smap.contains_key(string_to_symbol(concat("__nt_base:", s))) {
            let rec = smap.get(string_to_symbol(concat("__nt_base:", s)));
            xae_t21a_base_affine_p(al_at(rec, 1), xae_tparam_set(al_at(rec, 0), HashMap::new()), smap, al_wrap((depth + 1)))
        } else {
            None
        }
    }
}

/// The nominal `N` for a `(struct N)` the alias expansion wrote for newtype `N`, unless the header parameters `tpset`
/// shadow `N`, as the compiler's `xa-ta-unwrap-nt` gives it back at every use site; any other type is unchanged.
// local
fn xae_t21a_unwrap_nt(ty: Val, tpset: Val, smap: Val) -> Val {
    if (pairp(ty) &&
        symbolp(head(ty)) &&
        (string_downcase(head(ty).to_string()) == "struct") &&
        pairp(tail(ty)) &&
        tail(tail(ty)).is_none() &&
        symbolp(head(tail(ty))) &&
        (!head(tail(ty)).is_none())) {
        let s = string_downcase(head(tail(ty)).to_string());
        if (smap.contains_key(string_to_symbol(concat("__nt_base:", s))) && (!tpset.contains_key(s))) {
            head(tail(ty))
        } else {
            ty
        }
    } else {
        ty
    }
}

/// Type `ty` with its aliases expanded like the compiler's `xa-ta-exp-eval`: an alias becomes its target with the
/// (already expanded) arguments substituted (`sub`), the header parameters `tpset` shadow aliases, and inside an alias
/// body (`inbody`) a bare name of a 0-arity struct, ADT or newtype becomes the capture-free `(struct Name)`, which
/// `xae-t21a-unwrap-nt` turns back into a newtype, so an alias that names a newtype stands for that newtype.
// local
fn xae_t21a_ta_exp(ty: Val, tpset: Val, sub: Val, inbody: bool, smap: Val, depth: i64) -> Val {
    if (depth > 32) {
        ty
    } else if (symbolp(ty) && (!ty.is_none())) {
        let s = string_downcase(ty.to_string());
        let ar = (if (sub.contains_key(s) || tpset.contains_key(s)) { None } else { xae_lookup_alias(s, smap) });
        if sub.contains_key(s) {
            sub.get(s)
        } else if tpset.contains_key(s) {
            ty
        } else if ((!ar.is_none()) && (al_at(ar, 0)).is_none()) {
            xae_t21a_ta_exp(al_at(ar, 1), HashMap::new(), HashMap::new(), true, smap, al_wrap((depth + 1)))
        } else if (al_truthy(&(inbody)) && ar.is_none() && (xae_lookup_tdecl_arity(s, smap) == 0)) {
            vec![sym("struct"), ty]
        } else {
            ty
        }
    } else if (pairp(ty) && al_truthy(&(xae_proper_list_p(ty))) && symbolp(head(ty)) && (!head(ty).is_none())) {
        let hs = string_downcase(head(ty).to_string());
        if ((hs == "struct") || (hs == "quote")) {
            ty
        } else {
            let ar = xae_lookup_alias(hs, smap);
            let args = xae_t21a_ta_exp_list(tail(ty), tpset, sub, inbody, smap, depth, None);
            if ((!ar.is_none()) &&
                (xae_proper_list_len_loop(al_at(ar, 0), 0) == xae_proper_list_len_loop(args, 0))) {
                xae_t21a_ta_exp(al_at(ar, 1), HashMap::new(), xae_t15r_zip_map(al_at(ar, 0), args, HashMap::new()), true, smap, al_wrap((depth + 1)))
            } else {
                cons(head(ty), args)
            }
        }
    } else {
        ty
    }
}

/// Each element of type list `ts` expanded by `xae-t21a-ta-exp`, in order.
// local
fn xae_t21a_ta_exp_list(ts: Val, tpset: Val, sub: Val, inbody: bool, smap: Val, depth: i64, acc: Val) -> Val {
    if (!pairp(ts)) {
        reverse(acc)
    } else {
        xae_t21a_ta_exp_list(tail(ts), tpset, sub, inbody, smap, depth, cons(xae_t21a_ta_exp(head(ts), tpset, sub, inbody, smap, al_wrap((depth + 1))), acc))
    }
}

/// Compute and memoize the erased runtime descriptor `__nt_erased:<nm>` for one newtype (after cycle checks).
// local
fn xae_t21a_erase_one(nm: String, smap: Val) -> Val {
    let ek = string_to_symbol(concat("__nt_erased:", nm));
    if smap.contains_key(ek) {
        smap
    } else {
        let rec = smap.get(string_to_symbol(concat("__nt_base:", nm)));
        if rec.is_none() {
            smap
        } else {
            let tpset = xae_tparam_set(al_at(rec, 0), HashMap::new());
            let base = al_at(rec, 1);
            let nxt = xae_t21a_base_target(base, tpset, smap, 0);
            let sm1 = (if nxt.is_none() { smap } else { xae_t21a_erase_one(nxt, smap) });
            let pt = xae_norm_type(base, tpset, sm1);
            let aff = xae_t21a_base_affine_p(base, tpset, sm1, 0);
            map_put(map_put(sm1, ek, pt), string_to_symbol(concat("__nt_affine:", nm)), aff)
        }
    }
}

/// Check all prescanned newtypes for cycles (message 16) and populate `__nt_erased:<n>` and `__nt_affine:<n>`.
pub fn xae_t21a_finalize_prescan(nt_names: Val, smap: Val) -> Val {
    if nt_names.is_none() {
        smap
    } else {
        let _chk = xae_t21a_check_cycles_all(nt_names, smap);
        xae_t21a_erase_all(nt_names, smap)
    }
}

/// Helper running cycle detection over all prescanned newtype names.
// local
fn xae_t21a_check_cycles_all(nms: Val, smap: Val) -> bool {
    if (!pairp(nms)) {
        true
    } else {
        xae_t21a_check_one_cycle(head(nms), vec![head(nms)], smap);
        xae_t21a_check_cycles_all(tail(nms), smap)
    }
}

/// Helper computing erased runtime descriptors for all prescanned newtype names.
// local
fn xae_t21a_erase_all(nms: Val, smap: Val) -> Val {
    if (!pairp(nms)) {
        smap
    } else {
        xae_t21a_erase_all(tail(nms), xae_t21a_erase_one(head(nms), smap))
    }
}

/// True when `x` is a `&`-prefixed borrow type symbol (`&Buf`, `&Ids`), excluding `&rest` and `&open`.
pub fn xae_t21a_sym_amp_p(x: Val) -> bool {
    if symbolp(x) {
        if (!x.is_none()) {
            {
                let s = string_downcase(x.to_string());
                ((s.len() > 1) && ((al_at(s, 0) == 38) && ((!(s == "&rest")) && (!(s == "&open")))))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True when `hd` is a `!`- or `&`-prefixed symbol whose tail names a declared newtype in `smap`.
pub fn xae_t21a_qual_nt_head_p(hd: Val, smap: Val) -> bool {
    if al_truthy(&(al_or(xae_sym_bang_p(hd), || xae_t21a_sym_amp_p(hd)))) {
        {
            let s = string_downcase(hd.to_string());
            (
                (s.len() > 1) &&
                smap.contains_key(string_to_symbol(concat("__nt_erased:", (&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))
            )
        }
    } else {
        None
    }
}

/// Human-readable erased base name of declared newtype `nm` in `smap` for diagnostics 14 and 15.
pub fn xae_t21a_erased_name(nm: String, smap: Val) -> String {
    let pt = smap.get(string_to_symbol(concat("__nt_erased:", nm)));
    if (pt == 1) {
        "i64"
    } else if (pt == 0) {
        "any"
    } else if pairp(pt) {
        if al_truthy(&(xae_or_pt_p(pt))) {
            "or"
        } else if al_truthy(&(xae_opt_pt_p(pt))) {
            "?"
        } else {
            head(pt).to_string()
        }
    } else if stringp(pt) {
        if al_truthy(&(xae_str_pfx_p(pt, "opt:"))) {
            concat("(? ", (&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), ")")
        } else if al_truthy(&(xae_str_pfx_p(pt, "tup:"))) {
            "tuple"
        } else if al_truthy(&(xae_str_pfx_p(pt, "sym:"))) {
            concat("'", (&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            pt
        }
    } else {
        "any"
    }
}

/// Raise diagnostic 14 (`!N`) or 15 (`&N`) when newtype `tail` does not erase to an FBIP container base.
// local
fn xae_t21a_raise_bad_qual(is_amp: bool, tail_2: String, smap: Val) -> Val {
    let bn = xae_t21a_erased_name(tail_2, smap);
    if al_truthy(&(is_amp)) {
        xae_raise(concat("Type error: &", tail_2, " is not a borrow type: newtype ", tail_2, " erases to ", bn, ", which has no borrowed form"))
    } else {
        xae_raise(concat("Type error: !", tail_2, " is not a unique type: newtype ", tail_2, " erases to ", bn, ", which has no unique form"))
    }
}

/// Validate a bare `!N` or `&N` newtype annotation, enforcing FBIP base eligibility, top-level placement, and 0-arity.
pub fn xae_t21a_validate_qual_sym(is_amp: bool, tail_2: String, smap: Val, intarg: Val) -> bool {
    if ((!al_truthy(&(is_amp))) && al_truthy(&(intarg))) {
        xae_raise("Type error: uniqueness annotation ! is only allowed at top level")
    } else if (al_truthy(&(is_amp)) && al_truthy(&(intarg))) {
        xae_raise(concat("Type error: unknown type &", tail_2))
    } else if (!(al_truthy(&(xae_t21a_qual_nt_ok_p(is_amp, tail_2, smap))))) {
        xae_t21a_raise_bad_qual(is_amp, tail_2, smap)
    } else {
        let ar = xae_lookup_tdecl_arity(tail_2, smap);
        if ((!ar.is_none()) && (ar == 0)) {
            true
        } else {
            xae_raise(concat("Type error: type ", tail_2, " expects ", ar.to_string(), (if (ar == 1) { " type argument, got 0" } else { " type arguments, got 0" })))
        }
    }
}

/// Validate a parameterized `(!N a ...)` or `(&N a ...)` newtype annotation, enforcing FBIP base, arity, and args.
pub fn xae_t21a_validate_qual_app(is_amp: bool, tail_2: String, args: Val, smap: Val, tpset: Val, effset: Val, intarg: Val) -> bool {
    if ((!al_truthy(&(is_amp))) && al_truthy(&(intarg))) {
        xae_raise("Type error: uniqueness annotation ! is only allowed at top level")
    } else if (al_truthy(&(is_amp)) && al_truthy(&(intarg))) {
        xae_raise(concat("Type error: unknown parameterized type &", tail_2))
    } else if (!(al_truthy(&(xae_t21a_qual_nt_ok_p(is_amp, tail_2, smap))))) {
        xae_t21a_raise_bad_qual(is_amp, tail_2, smap)
    } else {
        let ar = xae_lookup_tdecl_arity(tail_2, smap);
        let n = xae_proper_list_len_loop(args, 0);
        if (ar.is_none() || (!(n == ar))) {
            xae_raise(concat("Type error: type ", tail_2, " expects ", ar.to_string(), (if (ar == 1) { " type argument, got " } else { " type arguments, got " }), n.to_string()))
        } else {
            xae_validate_targ_list_pos(
                args,
                xae_lookup_tdecl_params(tail_2, smap),
                None,
                tail_2,
                smap,
                tpset,
                effset
            )
        }
    }
}

/// Rewrite a `!`- or `&`-prefixed type symbol inside a module, qualifying non-builtin user newtype names.
pub fn xae_t21a_mod_rw_qual_sym(texpr: Val, tpset: Val, env: Val) -> Val {
    let s = texpr.to_string();
    let low = string_downcase(s);
    let n = s.len();
    if ((n <= 1) || tpset.contains_key(low)) {
        texpr
    } else {
        let pfx = (&s[0..1] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let tail_2 = (&s[1..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let tlow = (&low[1..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if (al_truthy(&(xae_type_fbip_base_p(tlow))) ||
            (tlow == "record") ||
            (tlow == "strbuf") ||
            (tlow == "rest") ||
            (tlow == "open") ||
            (tlow == "pure") ||
            al_truthy(&(xae_cap_name_valid_p(tlow)))) {
            texpr
        } else {
            let rw = xae_mod_rw_sym(string_to_symbol(tail_2), tpset, true, env);
            if (string_downcase(rw.to_string()) == tlow) {
                texpr
            } else {
                string_to_symbol(concat(pfx, rw.to_string()))
            }
        }
    }
}

/// Extract a let/let* typed binding variable while permitting `!N` / `(!N ...)` newtypes validated by `smap`.
pub fn xae_t21a_extract_bind_lhs(lhs: Val, smap: Val) -> Val {
    if symbolp(lhs) {
        lhs
    } else if (pairp(lhs) && symbolp(head(lhs)) && pairp(tail(lhs)) && tail(tail(lhs)).is_none()) {
        let ty = head(tail(lhs));
        if ((symbolp(ty) && al_truthy(&(xae_t21a_qual_nt_head_p(ty, smap)))) ||
            (pairp(ty) && symbolp(head(ty)) && al_truthy(&(xae_t21a_qual_nt_head_p(head(ty), smap))))) {
            head(lhs)
        } else {
            xae_extract_bind_lhs(lhs)
        }
    } else {
        None
    }
}

/// True when `s` (without leading `!`) names a declared newtype whose erased base is an FBIP container type.
pub fn xae_t21a_bang_nt_ok_p(s: String, smap: Val) -> bool {
    if (!(smap.contains_key(string_to_symbol(concat("__nt_erased:", s))))) {
        None
    } else {
        let pt = smap.get(string_to_symbol(concat("__nt_erased:", s)));
        if stringp(pt) {
            al_or(
                xae_type_fbip_base_p(pt),
                || if (pt == "strbuf") {
                    true
                } else {
                    al_or(
                        xae_str_pfx_p(pt, "rec:"),
                        || al_or(
                            xae_str_pfx_p(pt, "vecn:"),
                            || al_or(
                                xae_str_pfx_p(pt, "i64vn:"),
                                || al_or(
                                    xae_str_pfx_p(pt, "f64vn:"),
                                    || al_or(
                                        xae_str_pfx_p(pt, "f32vn:"),
                                        || al_or(xae_str_pfx_p(pt, "i32vn:"), || xae_str_pfx_p(pt, "u8vn:"))
                                    )
                                )
                            )
                        )
                    )
                }
            )
        } else {
            None
        }
    }
}

/// True when `!N` (an affine container base) or `&N` (any container base with a borrowed form, affine or plain)
/// is admissible for newtype `s`, matching the compiler's messages 14 and 15.
pub fn xae_t21a_qual_nt_ok_p(is_amp: bool, s: String, smap: Val) -> bool {
    if al_truthy(&(xae_t21a_bang_nt_ok_p(s, smap))) {
        if al_truthy(&(is_amp)) {
            is_amp
        } else {
            (!((al_map_get_or(smap, string_to_symbol(concat("__nt_affine:", s)), None)).is_none()))
        }
    } else {
        None
    }
}

/// True when lowercase name `low` is a declared newtype in `smap`.
pub fn xae_t21a_is_newtype_p(low: String, smap: Val) -> bool {
    smap.contains_key(string_to_symbol(concat("__nt_erased:", low)))
}

/// Evaluates a type-pattern runtime test `(: p N)` for declared newtype `low` using its erased base representation
/// (strict `bool` matching `xae-t18-leaf-test`, `t` when base erases to `any`, else `xae-type-ok-p`).
pub fn xae_t21a_type_pat_test(low: String, val: Val, smap: Val) -> bool {
    let pt = smap.get(string_to_symbol(concat("__nt_erased:", low)));
    if ((pt == "bool") || (pt == "opt:bool")) {
        (al_eq(val, true) || val.is_none())
    } else {
        xae_type_ok_p(pt, val, smap)
    }
}

/// Internal evaluator form `(__xae_b_nt_ok_p base-pt expr)` implementing `<n>-p` as the base representation test.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_t21a_eval_nt_ok_p(args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    let (v, ng1) = xae_eval_nt_d(head(tail(args)), lenv, genv, d);
    (xae_type_ok_p(head(args), v, xae_genv_structs(ng1)), ng1)
}

/// Evaluates a desugared newtype carrier `(struct Hdr (field (<tag> Base)))`, binding erased guarded identity helpers.
pub fn xae_t21a_eval_newtype(args: Val, genv: Val) -> Val {
    let hinfo = xae_parse_type_hdr(head(args), "Struct error");
    let nstr = al_at(hinfo, 0);
    let _dchk = xae_chk_struct_redecl(nstr, xae_genv_structs(genv));
    let ntparams = al_at(hinfo, 1);
    let tparams = al_at(hinfo, 2);
    let tpset = xae_tparam_set(tparams, HashMap::new());
    let sname = string_to_symbol(nstr);
    let f0 = head(tail(args));
    let field_sym = head(f0);
    let fstr = string_downcase(field_sym.to_string());
    let base = head(tail(head(tail(f0))));
    let smap = xae_genv_structs(genv);
    let smap0 = xae_smap_add_all_tparams(
        map_put(map_put(map_put(smap, string_to_symbol(concat("__typ_decl:", nstr)), ntparams), string_to_symbol(concat("__typ_params:", nstr)), tparams), string_to_symbol(concat("__stype:", nstr)), true),
        tparams
    );
    let raw_fields = vec![vec![field_sym, base]];
    let _vbase = xae_strip_param_types(raw_fields, "newtype", smap0, tpset);
    let base_pt = if smap0.contains_key(string_to_symbol(concat("__nt_erased:", nstr))) {
        smap0.get(string_to_symbol(concat("__nt_erased:", nstr)))
    } else {
        xae_norm_type(base, tpset, smap0)
    };
    let is_aff = al_map_get_or(smap0, string_to_symbol(concat("__nt_affine:", nstr)), xae_t21a_base_affine_p(base, tpset, smap0, 0));
    let freqs = xae_t12_field_reqs(raw_fields, vec![field_sym], smap0, tpset);
    let fupds = xae_t12_field_upd_reqs(raw_fields, smap0, tpset);
    let fens = xae_t12_preds_for(base, smap0, tpset, sym("result"));
    let tsc = xae_t12_tscope(tpset);
    let mp = xae_split_mod_prefix(nstr);
    let mksym = string_to_symbol(concat(head(mp), "make-", tail(mp)));
    let accsym = string_to_symbol(concat(nstr, "-", fstr));
    let updsym = string_to_symbol(concat(nstr, "-with-", fstr));
    let predsym = string_to_symbol(concat(nstr, "-p"));
    let _rm = xae_chk_reserved_name(mksym);
    let _ra = xae_chk_reserved_name(accsym);
    let _ru = xae_chk_reserved_name(updsym);
    let _rp = xae_chk_reserved_name(predsym);
    let g1 = xae_genv_with_structs(genv, smap0);
    let g2 = xae_env_define_global(
        mksym,
        xae_make_clo_t(
            vec![field_sym],
            vec![field_sym],
            tsc,
            g1,
            mksym.to_string(),
            freqs,
            None,
            None,
            xae_opt_pts(vec![base_pt]),
            None
        ),
        g1
    );
    let g3 = xae_env_define_global(
        accsym,
        xae_make_clo_t(
            vec![sym("__xa_sv")],
            vec![sym("__xa_sv")],
            tsc,
            g2,
            accsym.to_string(),
            None,
            fens,
            None,
            xae_opt_pts(vec![base_pt]),
            None
        ),
        g2
    );
    let g4 = xae_env_define_global(
        updsym,
        xae_make_clo_t(
            vec![sym("__xa_sv"), sym("__xa_snv")],
            vec![sym("__xa_snv")],
            tsc,
            g3,
            updsym.to_string(),
            (if pairp(fupds) { head(fupds) } else { None }),
            None,
            None,
            xae_opt_pts(vec![base_pt, base_pt]),
            None
        ),
        g3
    );
    let g5 = if al_truthy(&(is_aff)) {
        g4
    } else {
        xae_env_define_global(
            predsym,
            xae_make_clo(
                vec![sym("v")],
                vec![vec![sym("__xae_b_nt_ok_p"), base_pt, sym("v")]],
                None,
                g4,
                predsym.to_string()
            ),
            g4
        )
    };
    (sname, g5)
}

/// Generated helper names of newtype `nm` in the finalized prescan `smap`: `make-<n>`, `<n>-p` (not for an affine
/// newtype), `<n>-<field>` and `<n>-with-<field>`, exactly the globals `xae-t21a-eval-newtype` binds.
// local
fn xae_t21a_helper_names(nm: String, smap: Val) -> Val {
    let rec = smap.get(string_to_symbol(concat("__nt_base:", nm)));
    if rec.is_none() {
        None
    } else {
        let fstr = string_downcase((al_at(rec, 2)).to_string());
        let mp = xae_split_mod_prefix(nm);
        let tl = vec![concat(nm, "-", fstr), concat(nm, "-with-", fstr)];
        cons(
            concat(head(mp), "make-", tail(mp)),
            if al_truthy(&(smap.get(string_to_symbol(concat("__nt_affine:", nm))))) {
                tl
            } else {
                cons(concat(nm, "-p"), tl)
            }
        )
    }
}

/// Raises the helper collision diagnostic the compiler raises for generated name `h` of newtype `nm`.
// local
fn xae_t21a_helper_clash(h: String, nm: String) -> Val {
    xae_raise(concat("newtype: helper ", h, " of newtype ", nm, " collides with another definition of ", h, " in this unit"))
}

/// Adds helper names `hs` of newtype `nm` to map `hm` (`helper -> newtype`); a name another newtype or an earlier helper
/// of `nm` itself generates raises (`(newtype Make i64 make)` names its constructor and accessor `make-make`).
// local
fn xae_t21a_helper_put(hs: Val, nm: String, hm: Val) -> Val {
    if (!pairp(hs)) {
        hm
    } else if hm.contains_key(head(hs)) {
        xae_t21a_helper_clash(head(hs), nm)
    } else {
        xae_t21a_helper_put(tail(hs), nm, map_put(hm, head(hs), nm))
    }
}

/// Helper map of the newtype names `nms` in declaration order; a repeated name (`seen`) is skipped, so a redeclared
/// newtype is the duplicate type evaluation reports.
// local
fn xae_t21a_helper_map(nms: Val, smap: Val, hm: Val, seen: Val) -> Val {
    if (!pairp(nms)) {
        hm
    } else if seen.contains_key(head(nms)) {
        xae_t21a_helper_map(tail(nms), smap, hm, seen)
    } else {
        xae_t21a_helper_map(tail(nms), smap, xae_t21a_helper_put(xae_t21a_helper_names(head(nms), smap), head(nms), hm), map_put(seen, head(nms), true))
    }
}

/// Lowercase name of a field or variant spec (a symbol, or the head of a list spec), or "" when it has none.
// local
fn xae_t21a_spec_name(spec: Val) -> String {
    let x = (if pairp(spec) { head(spec) } else { spec });
    if (symbolp(x) && (!x.is_none())) {
        string_downcase(x.to_string())
    } else {
        ""
    }
}

/// Accessor `<s>-<f>` and updater `<s>-with-<f>` names of struct fields `fields`, newest first onto `acc`.
// local
fn xae_t21a_field_names(s: String, fields: Val, acc: Val) -> Val {
    if (!pairp(fields)) {
        acc
    } else {
        let fnm = xae_t21a_spec_name(head(fields));
        xae_t21a_field_names(s, tail(fields), (if (fnm == "") { acc } else { cons(concat(s, "-with-", fnm), cons(concat(s, "-", fnm), acc)) }))
    }
}

/// Constructor `<v>`, predicate `<v>-p` and accessor `<v>-<field>` names of ADT variants `vars`, newest first onto `acc`.
// local
fn xae_t21a_variant_names(vars: Val, acc: Val) -> Val {
    if (!pairp(vars)) {
        acc
    } else {
        let v = head(vars);
        let vn = xae_t21a_spec_name(v);
        xae_t21a_variant_names(tail(vars), if (vn == "") {
            acc
        } else {
            xae_t21a_vfield_names(vn, (if pairp(v) { tail(v) } else { None }), cons(concat(vn, "-p"), cons(vn, acc)))
        })
    }
}

/// Accessor names `<v>-<field>` of one variant's fields, newest first onto `acc`.
// local
fn xae_t21a_vfield_names(v: String, fields: Val, acc: Val) -> Val {
    if (!pairp(fields)) {
        acc
    } else {
        let fnm = xae_t21a_spec_name(head(fields));
        xae_t21a_vfield_names(v, tail(fields), (if (fnm == "") { acc } else { cons(concat(v, "-", fnm), acc) }))
    }
}

/// Helper names a struct or data declaration `f` (head `hn`) binds, in the compiler's emission order (struct: `make-<s>`,
/// `<s>-p`, then each field's accessor and updater; data: `<t>-p`, then each variant's constructor, predicate and
/// accessors), its fields read as `xae-eval-defstruct` reads them (`xae-defstruct-raw-fields` under the header's type
/// parameters); nil for a malformed header or a type named like a newtype, whose redeclaration evaluation reports.
// local
fn xae_t21a_decl_names(hn: String, f: Val, smap: Val) -> Val {
    let hdr = head(tail(f));
    let h = xae_def_hdr_name(hdr);
    let nm = (if h.is_none() { "" } else { string_downcase(h.to_string()) });
    if ((nm == "") || (!((smap.get(string_to_symbol(concat("__nt_base:", nm)))).is_none()))) {
        None
    } else if (hn == "data") {
        reverse(xae_t21a_variant_names(tail(tail(f)), vec![concat(nm, "-p")]))
    } else {
        let mp = xae_split_mod_prefix(nm);
        let tps = (if pairp(hdr) { xae_collect_sym_strs(tail(hdr), None) } else { None });
        reverse(xae_t21a_field_names(nm, xae_defstruct_raw_fields(tail(tail(f)), xae_tparam_set(tps, HashMap::new()), smap), vec![concat(nm, "-p"), concat(head(mp), "make-", tail(mp))]))
    }
}

/// Global names top-level form `f` (head `hn`) binds other than newtype helpers: a `def` family name, or the helpers
/// of a struct or ADT declaration.
// local
fn xae_t21a_form_names(hn: String, f: Val, smap: Val) -> Val {
    if ((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) {
        let nm = xae_def_hdr_name(head(tail(f)));
        if nm.is_none() {
            None
        } else {
            vec![string_downcase(nm.to_string())]
        }
    } else if al_truthy(&(xae_t21a_carrier_p(f))) {
        None
    } else if ((hn == "struct") || (hn == "defstruct") || (hn == "data")) {
        xae_t21a_decl_names(hn, f, smap)
    } else {
        None
    }
}

/// Raises when one of `names` is a generated helper of map `hm`.
// local
fn xae_t21a_chk_names(names: Val, hm: Val) -> bool {
    if (!pairp(names)) {
        true
    } else if hm.contains_key(head(names)) {
        xae_t21a_helper_clash(head(names), hm.get(head(names)))
    } else {
        xae_t21a_chk_names(tail(names), hm)
    }
}

/// Checks every top-level form of `forms` (module wrappers removed, `progn` bodies spliced) against helper map `hm`.
// local
fn xae_t21a_chk_defs(forms: Val, hm: Val, smap: Val) -> bool {
    if (!pairp(forms)) {
        true
    } else {
        let f = head(forms);
        let hn = if (pairp(f) && symbolp(head(f)) && (!head(f).is_none()) && pairp(tail(f))) {
            string_downcase(head(f).to_string())
        } else {
            ""
        };
        if ((hn == "__xa_mod_top") && pairp(tail(tail(f)))) {
            xae_t21a_chk_defs(cons(nth(2, f), tail(forms)), hm, smap)
        } else if ((hn == "progn") && al_truthy(&(xae_proper_list_p(f)))) {
            xae_t21a_chk_defs(append(tail(f), tail(forms)), hm, smap)
        } else {
            let _c = xae_t21a_chk_names(xae_t21a_form_names(hn, f, smap), hm);
            xae_t21a_chk_defs(tail(forms), hm, smap)
        }
    }
}

/// Rejects a program in which a generated newtype helper shares its name with another top-level definition (a `def`,
/// a struct or ADT helper, or another newtype's helper), like the compiler: compiled code erases every call of such a
/// name to the helper while its checker would type the call with the other definition. Every extern-c binding is then
/// checked against all defined functions (`xae-t21a-chk-externs`). `smap` is the finalized prescan.
pub fn xae_t21a_chk_helper_redefs(forms: Val, smap: Val) -> bool {
    let nms = al_map_get_or(smap, sym("__nt_names"), None);
    let hm = if nms.is_none() {
        HashMap::new()
    } else {
        xae_t21a_helper_map(reverse(nms), smap, HashMap::new(), HashMap::new())
    };
    let _h = (if nms.is_none() { true } else { xae_t21a_chk_defs(forms, hm, smap) });
    xae_t21a_chk_externs(forms, hm, smap)
}

/// Raises the compiler's `--out-obj` diagnostic for the first extern-c binding (source order) whose name a top-level
/// definition also takes, as FFI validation finds it among the defined functions: a `def`, a struct, ADT or newtype
/// helper (`hm`), or a public function of the embedded stdlib.
// local
fn xae_t21a_chk_externs(forms: Val, hm: Val, smap: Val) -> bool {
    let ext = al_at(xae_t21a_top_names(forms, smap, vec![None, hm], None), 0);
    if ext.is_none() {
        true
    } else {
        xae_t21a_chk_extern_hits(reverse(ext), al_at(xae_t21a_top_names(forms, smap, vec![None, hm], true), 1))
    }
}

/// Folds top-level `forms` (module wrappers removed, `progn` bodies spliced) into `#(externs defined)`: the extern-c
/// binding names, newest first, and (only when `defs-p`) the set of every other defined function name.
// local
fn xae_t21a_top_names(forms: Val, smap: Val, acc: Val, defs_p: bool) -> Val {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        let hn = if (pairp(f) && symbolp(head(f)) && (!head(f).is_none()) && pairp(tail(f))) {
            string_downcase(head(f).to_string())
        } else {
            ""
        };
        if ((hn == "__xa_mod_top") && pairp(tail(tail(f)))) {
            xae_t21a_top_names(cons(nth(2, f), tail(forms)), smap, acc, defs_p)
        } else if ((hn == "progn") && al_truthy(&(xae_proper_list_p(f)))) {
            xae_t21a_top_names(append(tail(f), tail(forms)), smap, acc, defs_p)
        } else if ((hn == "extern-c") && symbolp(head(tail(f))) && (!head(tail(f)).is_none())) {
            xae_t21a_top_names(tail(forms), smap, vec![cons(head(tail(f)), al_at(acc, 0)), al_at(acc, 1)], defs_p)
        } else if (!al_truthy(&(defs_p))) {
            xae_t21a_top_names(tail(forms), smap, acc, defs_p)
        } else {
            xae_t21a_top_names(tail(forms), smap, vec![al_at(acc, 0), xae_t21a_put_names(xae_t21a_form_names(hn, f, smap), al_at(acc, 1))], defs_p)
        }
    }
}

/// Adds each name of `names` to set `m`.
// local
fn xae_t21a_put_names(names: Val, m: Val) -> Val {
    if (!pairp(names)) {
        m
    } else {
        xae_t21a_put_names(tail(names), map_put(m, head(names), true))
    }
}

/// Raises for the first extern-c binding of `exts` named like a member of `defs` or a public stdlib function.
// local
fn xae_t21a_chk_extern_hits(exts: Val, defs: Val) -> bool {
    if (!pairp(exts)) {
        true
    } else if al_truthy(&({
        let low = string_downcase(head(exts).to_string());
        (if defs.contains_key(low) { true } else { xae_t21a_std_fn_p(low) })
    })) {
        xae_raise(concat("FFI error: extern-c binding ", head(exts).to_string(), " collides with a defined function"))
    } else {
        xae_t21a_chk_extern_hits(tail(exts), defs)
    }
}

/// True for a public function the compiler's embedded stdlib defines in every unit (the `src/xa_stdlib_embed.aln`
/// defuns without an `xa-` prefix), which FFI validation counts among the defined functions.
// local
fn xae_t21a_std_fn_p(low: String) -> bool {
    xae_t21a_str_in_p(low, vec![
        "pvec-empty",
        "pvecp",
        "pvec-len",
        "pvec-ref",
        "pvec-set",
        "pvec-push",
        "map-get-or",
        "get-or",
        "vec-get-or",
        "pvec-get-or",
        "list-head-or",
        "try-parse-lisp"
    ])
}

/// Raises the compiler's `--out-obj` diagnostic when extern-c binding `aname` takes the name of a generated newtype
/// helper of the program (FFI validation finds every helper among the defined functions); returns t otherwise.
pub fn xae_t21a_chk_extern_name(aname: Val, smap: Val) -> bool {
    if al_truthy(&(xae_t21a_helper_of_p(string_downcase(aname.to_string()), al_map_get_or(smap, sym("__nt_names"), None), smap))) {
        xae_raise(concat("FFI error: extern-c binding ", aname.to_string(), " collides with a defined function"))
    } else {
        true
    }
}

/// True when lowercase name `h` is a generated helper of one of the newtype names `nms`.
// local
fn xae_t21a_helper_of_p(h: String, nms: Val, smap: Val) -> bool {
    if pairp(nms) {
        al_or(
            xae_t21a_str_in_p(h, xae_t21a_helper_names(head(nms), smap)),
            || xae_t21a_helper_of_p(h, tail(nms), smap)
        )
    } else {
        None
    }
}

/// True when string `s` is an element of list `xs`.
// local
fn xae_t21a_str_in_p(s: String, xs: Val) -> bool {
    if pairp(xs) {
        (if (head(xs) == s) { true } else { xae_t21a_str_in_p(s, tail(xs)) })
    } else {
        None
    }
}

/// Prefix of the unforgeable specialization names this pass generates (`__xae_b_` is rejected in user source).
pub fn xae_t21n_spec_pfx() -> String {
    "__xae_b_nts:"
}

/// Prefix of the unforgeable `pack-dyn` impl-key marker symbol appended as a third `pack-dyn` operand.
pub fn xae_t21n_key_pfx() -> String {
    "__xae_b_ntkey:"
}

/// Lowercases every symbol of a raw surface type so newtype names compare by their declared lowercase spelling.
pub fn xae_t21n_norm(ty: Val) -> Val {
    if (symbolp(ty) && (!ty.is_none())) {
        string_to_symbol(string_downcase(ty.to_string()))
    } else if pairp(ty) {
        cons(xae_t21n_norm(head(ty)), xae_t21n_norm(tail(ty)))
    } else {
        ty
    }
}

/// True when normalized type `ty` mentions a declared newtype anywhere.
pub fn xae_t21n_ment_p(ty: Val, nts: Val) -> bool {
    if (symbolp(ty) && (!ty.is_none())) {
        nts.contains_key(ty.to_string())
    } else if pairp(ty) {
        al_or(xae_t21n_ment_p(head(ty), nts), || xae_t21n_ment_p(tail(ty), nts))
    } else {
        None
    }
}

/// Expands type aliases (plain and parameterized, at most 16 levels) inside raw type `ty`, so an alias of a newtype
/// is recognized as that newtype.
pub fn xae_t21n_unalias(ty: Val, smap: Val, d: i64) -> Val {
    if (d > 16) {
        ty
    } else if (symbolp(ty) && (!ty.is_none())) {
        let a = xae_lookup_alias(string_downcase(ty.to_string()), smap);
        if (vecp(a) && (!(pairp(al_at(a, 0))))) {
            xae_t21n_unalias(al_at(a, 1), smap, al_wrap((d + 1)))
        } else {
            ty
        }
    } else if (pairp(ty) && symbolp(head(ty)) && (!head(ty).is_none()) && al_truthy(&(xae_proper_list_p(ty)))) {
        let a = xae_lookup_alias(string_downcase(head(ty).to_string()), smap);
        if (vecp(a) &&
            pairp(al_at(a, 0)) &&
            (xae_proper_list_len_loop(al_at(a, 0), 0) == xae_proper_list_len_loop(tail(ty), 0))) {
            xae_t21n_unalias(xae_t15_subst_many(al_at(a, 1), xae_t21n_zip(al_at(a, 0), tail(ty), HashMap::new())), smap, al_wrap((d + 1)))
        } else {
            cons(head(ty), xae_t21n_unalias_list(tail(ty), smap, d, None))
        }
    } else {
        ty
    }
}

/// Maps `xae-t21n-unalias` over a list of types.
pub fn xae_t21n_unalias_list(xs: Val, smap: Val, d: i64, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        xae_t21n_unalias_list(tail(xs), smap, d, cons(xae_t21n_unalias(head(xs), smap, d), acc))
    }
}

/// Static type of expression `e` under `env` (normalized, aliases expanded, specialization substitution applied), or nil.
pub fn xae_t21n_ty(e: Val, env: Val, cx: Val) -> Val {
    let ty = xae_t15_infer_raw_ty(e, env, al_at(cx, 0));
    if ty.is_none() {
        None
    } else {
        xae_t21n_norm(xae_t21n_unalias(xae_t15_subst_many(ty, al_at(cx, 4)), al_at(al_at(cx, 0), 0), 0))
    }
}

/// Static types of a list of expressions.
pub fn xae_t21n_tys(es: Val, env: Val, cx: Val, acc: Val) -> Val {
    if (!pairp(es)) {
        reverse(acc)
    } else {
        xae_t21n_tys(tail(es), env, cx, cons(xae_t21n_ty(head(es), env, cx), acc))
    }
}

/// Declared parameter or binder type `texpr` as an environment entry (normalized, aliases expanded, substitution applied).
pub fn xae_t21n_decl_ty(texpr: Val, cx: Val) -> Val {
    xae_t21n_norm(xae_t21n_unalias(xae_t15_subst_many(texpr, al_at(cx, 4)), al_at(al_at(cx, 0), 0), 0))
}

/// Newtype result of a `[mod/]make-<n>` or `<n>-with-<field>` helper call (`(<n> ...)` of its first operand for a
/// generic newtype), or nil when `h` is no such helper.
pub fn xae_t21n_helper_ty(h: String, args: Val, env: Val, ctx: Val) -> Val {
    let smap = al_at(ctx, 0);
    let mp = xae_split_mod_prefix(h);
    let mk = if al_truthy(&(xae_str_pfx_p(tail(mp), "make-"))) {
        concat(head(mp), (&tail(mp)[5..tail(mp).len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        ""
    };
    if ((!(mk == "")) && smap.contains_key(string_to_symbol(concat("__nt_base:", mk)))) {
        if pairp(al_at(smap.get(string_to_symbol(concat("__nt_base:", mk))), 0)) {
            None
        } else {
            string_to_symbol(mk)
        }
    } else {
        xae_t21n_with_ty(h, string_find(h, "-with-", 0), args, env, ctx)
    }
}

/// Tries each `-with-` split point of `h` from index `i` for a newtype updater `<n>-with-<field>`.
pub fn xae_t21n_with_ty(h: String, i: i64, args: Val, env: Val, ctx: Val) -> Val {
    if (i < 0) {
        None
    } else {
        let smap = al_at(ctx, 0);
        let n = (&h[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let nb = smap.get(string_to_symbol(concat("__nt_base:", n)));
        if ((!nb.is_none()) &&
            ((&h[al_wrap((i + 6))..h.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == string_downcase((al_at(nb, 2)).to_string()))) {
            if pairp(al_at(nb, 0)) {
                if pairp(args) {
                    xae_t15_infer_raw_ty(head(args), env, ctx)
                } else {
                    None
                }
            } else {
                string_to_symbol(n)
            }
        } else {
            xae_t21n_with_ty(h, string_find(h, "-with-", al_wrap((i + 1))), args, env, ctx)
        }
    }
}

/// Entry point from `xae-eval-program`: returns `#(forms default-bodies)`, the rewritten program (generated
/// specializations first) and the map of pre-stamped inherited default method bodies (nil when nothing applies).
pub fn xae_t21n_rewrite(forms: Val, smap: Val) -> Val {
    let nl = al_map_get_or(smap, sym("__nt_names"), None);
    if (!(al_truthy(&(xae_has_trait_p(forms))) && (pairp(nl) || al_truthy(&(xae_t21n_need_p(forms)))))) {
        vec![forms, None]
    } else {
        let t15 = xae_t15_collect_prog_ctx(forms, smap);
        let heads = xae_t21n_name_set(nl, if al_truthy(&(xae_t21n_opt_impls_p(forms))) {
            map_put(HashMap::new(), "?", true)
        } else {
            HashMap::new()
        });
        let cx = vec![
            t15,
            heads,
            xae_t21n_gens(al_at(t15, 4), map_keys(al_at(t15, 4)), HashMap::new()),
            xae_t21n_bimpls(forms, HashMap::new()),
            HashMap::new(),
            HashMap::new(),
            None
        ];
        let out = xae_t21n_top_forms(forms, cx, None);
        let dfl = xae_t21n_dflts(forms, cx, HashMap::new());
        let roots = xae_t21n_scan(vec![out, xae_t21n_map_vals(dfl, map_keys(dfl), None)], HashMap::new());
        let specs = xae_t21n_specs(roots, 1, cx, HashMap::new(), None);
        vec![append(specs, out), (if (dfl.len() == 0) { None } else { dfl })]
    }
}

/// True when a top-level form needs this pass even without newtypes: a parameterized impl (its methods are templates
/// the compiler checks abstractly) or a definition with a generic header.
pub fn xae_t21n_need_p(forms: Val) -> bool {
    if (!pairp(forms)) {
        None
    } else if al_truthy(&({
        let f = xae_unwrap_mod_top(head(forms));
        if pairp(f) {
            al_or(
                (if (xae_top_head(f) == "impl") { xae_t15_impl_par_form_p(tail(f)) } else { None }),
                || if al_truthy(&(xae_impl_def_head_p(head(f)))) {
                    (pairp(tail(f)) && (pairp(head(tail(f))) && pairp(tail(head(tail(f))))))
                } else {
                    None
                }
            )
        } else {
            None
        }
    })) {
        true
    } else {
        xae_t21n_need_p(tail(forms))
    }
}

/// True when a top-level parameterized impl targets the option constructor, `(impl (...) (Trait (? a)) ...)`: run-time
/// dispatch keys on the value, which never shows its option type, so calls at `(? T)` must resolve statically.
pub fn xae_t21n_opt_impls_p(forms: Val) -> bool {
    if (!pairp(forms)) {
        None
    } else if al_truthy(&({
        let f = xae_unwrap_mod_top(head(forms));
        let args = (if pairp(f) { tail(f) } else { None });
        let hdr = if ((xae_top_head(f) == "impl") && al_truthy(&(xae_t15_impl_par_form_p(args)))) {
            head(tail(args))
        } else {
            None
        };
        let tg = if (pairp(hdr) && pairp(tail(hdr)) && tail(tail(hdr)).is_none()) {
            head(tail(hdr))
        } else {
            None
        };
        (pairp(tg) && (symbolp(head(tg)) && ((!head(tg).is_none()) && (head(tg).to_string() == "?"))))
    })) {
        true
    } else {
        xae_t21n_opt_impls_p(tail(forms))
    }
}

/// Set of declared newtype names.
pub fn xae_t21n_name_set(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        acc
    } else {
        xae_t21n_name_set(tail(xs), map_put(acc, head(xs), true))
    }
}

/// Values of map `m` for keys `ks`.
pub fn xae_t21n_map_vals(m: Val, ks: Val, acc: Val) -> Val {
    if (!pairp(ks)) {
        acc
    } else {
        xae_t21n_map_vals(m, tail(ks), cons(m.get(head(ks)), acc))
    }
}

/// Constrained generics (a constraint or `:where` clause) of the T15 signature map, by lowercase name.
pub fn xae_t21n_gens(fsigs: Val, ks: Val, acc: Val) -> Val {
    if (!pairp(ks)) {
        acc
    } else {
        let sig = fsigs.get(head(ks));
        xae_t21n_gens(fsigs, tail(ks), if (pairp(al_at(sig, 1)) && (pairp(al_at(sig, 6)) || pairp(al_at(sig, 4)))) {
            map_put(acc, head(ks), sig)
        } else {
            acc
        })
    }
}

/// Ordered type-parameter names of a parameterized impl's `(a (b Ord) ...)` list.
pub fn xae_t21n_cs_tps(cs: Val, acc: Val) -> Val {
    if (!pairp(cs)) {
        reverse(acc)
    } else if (symbolp(head(cs)) &&
        (!head(cs).is_none()) &&
        (string_downcase(head(cs).to_string()) == ":where")) {
        reverse(acc)
    } else if (symbolp(head(cs)) && (!head(cs).is_none())) {
        xae_t21n_cs_tps(tail(cs), cons(string_downcase(head(cs).to_string()), acc))
    } else if (pairp(head(cs)) && symbolp(head(head(cs))) && (!head(head(cs)).is_none())) {
        xae_t21n_cs_tps(tail(cs), cons(string_downcase(head(head(cs)).to_string()), acc))
    } else {
        xae_t21n_cs_tps(tail(cs), acc)
    }
}

/// Indexes every top-level parameterized impl over one constructor target as `trait|ctor` ->
/// `#(type-params targets items type-param-set constraints)`, `constraints` the raw `(a (b Ord) ...)` list.
pub fn xae_t21n_bimpls(forms: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else {
        let f = xae_unwrap_mod_top(head(forms));
        let args = (if pairp(f) { tail(f) } else { None });
        let hdr = if ((xae_top_head(f) == "impl") && al_truthy(&(xae_t15_impl_par_form_p(args)))) {
            head(tail(args))
        } else {
            None
        };
        let tg = if (pairp(hdr) && pairp(tail(hdr)) && tail(tail(hdr)).is_none()) {
            head(tail(hdr))
        } else {
            None
        };
        xae_t21n_bimpls(tail(forms), if (pairp(hdr) &&
                symbolp(head(hdr)) &&
                (!head(hdr).is_none()) &&
                pairp(tg) &&
                symbolp(head(tg)) &&
                (!head(tg).is_none())) {
            map_put(acc, concat(string_downcase(head(hdr).to_string()), "|", string_downcase(head(tg).to_string())), vec![
                xae_t21n_cs_tps(head(args), None),
                vec![tg],
                tail(tail(args)),
                xae_mod_cs_tp_set(head(args), HashMap::new()),
                head(args)
            ])
        } else {
            acc
        })
    }
}

/// Rewrites every top-level form: definitions and impl methods under their typed parameters, expressions as is.
pub fn xae_t21n_top_forms(forms: Val, cx: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        reverse(acc)
    } else {
        xae_t21n_top_forms(tail(forms), cx, cons(xae_t21n_top(head(forms), cx), acc))
    }
}

/// Rewrites one top-level form; declarations other than definitions and impls are kept verbatim. A parameterized impl's
/// methods are rewritten under the impl's abstract context (xae-t21n-impl-cx).
pub fn xae_t21n_top(f: Val, cx: Val) -> Val {
    let h = xae_top_head(f);
    if al_truthy(&(xae_impl_def_head_p((if pairp(f) { head(f) } else { None })))) {
        xae_t21n_def(f, cx)
    } else if ((h == "impl") && al_truthy(&(xae_proper_list_p(f))) && pairp(tail(f))) {
        if al_truthy(&(xae_t15_impl_par_form_p(tail(f)))) {
            cons(
                head(f),
                cons(
                    head(tail(f)),
                    cons(nth(2, f), xae_t21n_items(tail(tail(tail(f))), xae_t21n_impl_cx(f, cx), None))
                )
            )
        } else {
            cons(head(f), cons(head(tail(f)), xae_t21n_items(tail(tail(f)), cx, None)))
        }
    } else if ((h == "__xa_mod_top") &&
        al_truthy(&(xae_proper_list_p(f))) &&
        (xae_proper_list_len_loop(f, 0) == 3)) {
        vec![head(f), head(tail(f)), xae_t21n_top(nth(2, f), cx)]
    } else if ((h == "struct") ||
        (h == "defstruct") ||
        (h == "data") ||
        (h == "type") ||
        (h == "trait") ||
        (h == "export") ||
        (h == "extern-c") ||
        (h == "export-c") ||
        (h == "law") ||
        (h == "bidi-law") ||
        (h == "verify-theorem") ||
        al_truthy(&(xae_str_pfx_p(h, "__xa_")))) {
        f
    } else {
        xae_t21n_ex(f, HashMap::new(), cx)
    }
}

/// Rewrites the method definitions among an impl's items (associated-type bindings are kept).
pub fn xae_t21n_items(items: Val, cx: Val, acc: Val) -> Val {
    if (!pairp(items)) {
        reverse(acc)
    } else {
        let it = head(items);
        xae_t21n_items(tail(items), cx, cons(
            if (pairp(it) && al_truthy(&(xae_impl_def_head_p(head(it))))) {
                xae_t21n_def(it, cx)
            } else {
                it
            },
            acc
        ))
    }
}

/// Rewrites one `(def name params [-> ret] ...)`: the body, effect clause and contracts are walked under the typed
/// parameters (and, for an unconstrained generic, its open type variables, xae-t21n-open-tvs, or for a template its
/// abstract context, xae-t21n-def-abs), while the header, parameter list and return type stay verbatim.
pub fn xae_t21n_def(f: Val, cx0: Val) -> Val {
    if (!(al_truthy(&(xae_proper_list_p(f))) && (xae_proper_list_len_loop(f, 0) >= 3))) {
        f
    } else {
        let cx = vec![
            al_at(cx0, 0),
            al_at(cx0, 1),
            al_at(cx0, 2),
            al_at(cx0, 3),
            al_at(cx0, 4),
            if pairp(head(tail(f))) {
                xae_t21n_open_tvs(tail(head(tail(f))), HashMap::new())
            } else {
                HashMap::new()
            },
            xae_t21n_def_abs(head(tail(f)), cx0)
        ];
        let ps = nth(2, f);
        let env = xae_t21n_param_env(ps, HashMap::new(), cx);
        let after = tail(tail(tail(f)));
        cons(
            head(f),
            cons(
                head(tail(f)),
                cons(
                    ps,
                    if (al_truthy(&(xae_return_arrow_p(after))) && pairp(tail(after))) {
                        cons(head(after), cons(head(tail(after)), xae_t21n_exs(tail(tail(after)), env, cx, None)))
                    } else {
                        xae_t21n_exs(after, env, cx, None)
                    }
                )
            )
        )
    }
}

/// Abstract context (context slot 6) of a definition with header `hdr`: none inside a specialization (its types are
/// concrete), a constrained generic's own (xae-t21n-abs-ctx), else, for a method of a parameterized impl, the impl's
/// context renamed after the method's template `__xat_bimpl_<trait>_<ctor>_<method>` (xae-t21n-impl-cx).
pub fn xae_t21n_def_abs(hdr: Val, cx: Val) -> Val {
    let a = al_at(cx, 6);
    if ((al_at(cx, 4)).len() > 0) {
        None
    } else if pairp(hdr) {
        if (symbolp(head(hdr)) &&
            (!head(hdr).is_none()) &&
            ((xae_t21n_open_tvs(tail(hdr), HashMap::new())).len() == 0)) {
            xae_t21n_abs_ctx(string_downcase(head(hdr).to_string()), tail(hdr), cx)
        } else {
            None
        }
    } else if ((!a.is_none()) && symbolp(hdr) && (!hdr.is_none())) {
        vec![
            concat(al_at(a, 0), xae_xat_sanitize(xae_base_name(string_downcase(hdr.to_string())))),
            al_at(a, 1),
            al_at(a, 2),
            al_at(a, 3)
        ]
    } else {
        None
    }
}

/// Context under which the methods of parameterized impl `f` are rewritten: every type variable of the impl is
/// abstract, bounded by the impl's own constraints, and the context name is the template prefix of its methods.
pub fn xae_t21n_impl_cx(f: Val, cx: Val) -> Val {
    let hdr = nth(2, f);
    let tg = if (pairp(hdr) && pairp(tail(hdr)) && tail(tail(hdr)).is_none()) {
        head(tail(hdr))
    } else {
        None
    };
    let pfx = if (pairp(hdr) &&
            symbolp(head(hdr)) &&
            (!head(hdr).is_none()) &&
            pairp(tg) &&
            symbolp(head(tg)) &&
            (!head(tg).is_none())) {
        concat("__xat_bimpl_", xae_xat_sanitize(string_downcase(head(hdr).to_string())), "_", xae_xat_sanitize(string_downcase(head(tg).to_string())), "_")
    } else {
        None
    };
    vec![
        al_at(cx, 0),
        al_at(cx, 1),
        al_at(cx, 2),
        al_at(cx, 3),
        al_at(cx, 4),
        al_at(cx, 5),
        (if pfx.is_none() { None } else { xae_t21n_abs_ctx(pfx, head(tail(f)), cx) })
    ]
}

/// Abstract context `#(name bounds facts eqs)` of the template `name` over type-parameter list `xs`: `bounds` maps each
/// type variable (effect parameters skipped) to the supertrait closure of its inline and unary `:where` traits,
/// `facts` keys each other unary `:where` constraint `(Trait T)` (closed the same way) as `trait|t`, and `eqs` maps
/// each `:where` equality `(= Proj Ty)` from normalized projection key to normalized target type.
pub fn xae_t21n_abs_ctx(name: String, xs: Val, cx: Val) -> Val {
    let (bs, ws) = xae_t21n_abs_tps(xs, HashMap::new());
    let (bs2, fs, eqs) = xae_t21n_abs_where(ws, bs, None, HashMap::new());
    vec![
        name,
        xae_t21n_abs_close(map_keys(bs2), bs2, cx, HashMap::new()),
        xae_t21n_fact_close(fs, cx, None),
        eqs
    ]
}

/// Raw bounds of the type parameters before `:where` in `xs`: `(values bounds where-tail)`.
pub fn xae_t21n_abs_tps(xs: Val, bs: Val) -> Val {
    if (!pairp(xs)) {
        (bs, None)
    } else if (symbolp(head(xs)) &&
        (!head(xs).is_none()) &&
        (string_downcase(head(xs).to_string()) == ":where")) {
        (bs, tail(xs))
    } else if (symbolp(head(xs)) && (!head(xs).is_none()) && (!al_truthy(&(xae_sym_bang_p(head(xs)))))) {
        let v = string_downcase(head(xs).to_string());
        xae_t21n_abs_tps(tail(xs), map_put(bs, v, al_map_get_or(bs, v, None)))
    } else if (pairp(head(xs)) && symbolp(head(head(xs))) && (!head(head(xs)).is_none())) {
        let v = string_downcase(head(head(xs)).to_string());
        xae_t21n_abs_tps(tail(xs), map_put(bs, v, append(xae_t21n_tr_names(tail(head(xs)), None), al_map_get_or(bs, v, None))))
    } else {
        xae_t21n_abs_tps(tail(xs), bs)
    }
}

/// Adds the unary trait constraints `(Trait T)` and equality constraints `(= Proj Ty)` of `:where` tail `ws`:
/// unary bounds onto a type variable `T` or `(trait . T)` facts, and equalities into `eqs`. Returns `(values bs fs eqs)`.
pub fn xae_t21n_abs_where(ws: Val, bs: Val, fs: Val, eqs: Val) -> Val {
    if (!pairp(ws)) {
        (bs, fs, eqs)
    } else {
        let w = head(ws);
        let is_eq = if pairp(w) {
            if al_truthy(&(xae_proper_list_p(w))) {
                (
                    (xae_proper_list_len_loop(w, 0) == 3) &&
                    (symbolp(head(w)) && ((!head(w).is_none()) && (head(w).to_string() == "=")))
                )
            } else {
                None
            }
        } else {
            None
        };
        let ta = if ((!al_truthy(&(is_eq))) &&
                pairp(w) &&
                al_truthy(&(xae_proper_list_p(w))) &&
                symbolp(head(w)) &&
                (!head(w).is_none())) {
            xae_t18b_strip_eff_args(tail(w))
        } else {
            None
        };
        let tn = (if (pairp(ta) && tail(ta).is_none()) { xae_t21n_tr_name(head(w)) } else { "" });
        let ty = (if (tn == "") { None } else { xae_t21n_norm(head(ta)) });
        if al_truthy(&(is_eq)) {
            let lhs = xae_t21n_norm(head(tail(w)));
            let rhs = xae_t21n_norm(nth(2, w));
            xae_t21n_abs_where(tail(ws), bs, fs, map_put(eqs, string_downcase(xae_format_sexp(lhs)), rhs))
        } else if (tn == "") {
            xae_t21n_abs_where(tail(ws), bs, fs, eqs)
        } else if (symbolp(ty) && (!ty.is_none()) && bs.contains_key(ty.to_string())) {
            xae_t21n_abs_where(tail(ws), map_put(bs, ty.to_string(), cons(tn, bs.get(ty.to_string()))), fs, eqs)
        } else {
            xae_t21n_abs_where(tail(ws), bs, cons(cons(tn, ty), fs), eqs)
        }
    }
}

/// Lowercase name of one trait entry of a constraint (a symbol or lowercase string), or "" for an effect or a malformed
/// entry.
pub fn xae_t21n_tr_name(x: Val) -> String {
    if stringp(x) {
        if al_truthy(&(xae_str_pfx_p(x, "!"))) {
            ""
        } else {
            x
        }
    } else if (symbolp(x) && (!x.is_none()) && (!al_truthy(&(xae_sym_bang_p(x))))) {
        string_downcase(x.to_string())
    } else {
        ""
    }
}

/// Trait names of the entries `trs` (effects and malformed entries dropped), onto `acc`.
pub fn xae_t21n_tr_names(trs: Val, acc: Val) -> Val {
    if (!pairp(trs)) {
        acc
    } else if (xae_t21n_tr_name(head(trs)) == "") {
        xae_t21n_tr_names(tail(trs), acc)
    } else {
        xae_t21n_tr_names(tail(trs), cons(xae_t21n_tr_name(head(trs)), acc))
    }
}

/// Bounds map with each trait list of the keys `ks` replaced by its supertrait closure (xae-t21n-tr-closure).
pub fn xae_t21n_abs_close(ks: Val, bs: Val, cx: Val, acc: Val) -> Val {
    if (!pairp(ks)) {
        acc
    } else {
        xae_t21n_abs_close(tail(ks), bs, cx, map_put(acc, head(ks), xae_t21n_tr_closure(bs.get(head(ks)), cx, None)))
    }
}

/// Every trait of `trs` and every supertrait of each, onto `acc`.
pub fn xae_t21n_tr_closure(trs: Val, cx: Val, acc: Val) -> Val {
    if (!pairp(trs)) {
        acc
    } else {
        xae_t21n_tr_closure(tail(trs), cx, cons(head(trs), append(xae_t21n_all_sups(head(trs), cx), acc)))
    }
}

/// `trait|type` keys of the `(trait . type)` facts `fs` under the supertrait closure of each trait.
pub fn xae_t21n_fact_close(fs: Val, cx: Val, acc: Val) -> Val {
    if (!pairp(fs)) {
        acc
    } else {
        xae_t21n_fact_close(tail(fs), cx, xae_t21n_fact_keys(xae_t21n_tr_closure(vec![head(head(fs))], cx, None), tail(head(fs)), acc))
    }
}

/// `trait|type` key of each trait of `trs` at type `ty`, onto `acc`.
pub fn xae_t21n_fact_keys(trs: Val, ty: Val, acc: Val) -> Val {
    if (!pairp(trs)) {
        acc
    } else {
        xae_t21n_fact_keys(tail(trs), ty, cons(xae_t21n_fact_key(head(trs), ty), acc))
    }
}

/// Key of constraint `(tn ty)` among an abstract context's facts.
pub fn xae_t21n_fact_key(tn: String, ty: Val) -> String {
    concat(tn, "|", string_downcase(xae_format_sexp(ty)))
}

/// Type variables of an unconstrained generic header's parameter list `(tp ...)` (effect parameters skipped) as a set
/// of lowercase names; an empty map when any parameter carries a constraint or a `:where` clause follows (a constrained
/// generic, whose variables its declared bounds cover). The compiler gives such a variable no trait bounds, so the
/// static checks judge it as a type that implements nothing (xae-t21n-known-ty-p) and never specialize at it.
pub fn xae_t21n_open_tvs(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        acc
    } else if (!(symbolp(head(xs)) && (!head(xs).is_none()))) {
        HashMap::new()
    } else if (string_downcase(head(xs).to_string()) == ":where") {
        HashMap::new()
    } else if al_truthy(&(xae_sym_bang_p(head(xs)))) {
        xae_t21n_open_tvs(tail(xs), acc)
    } else {
        xae_t21n_open_tvs(tail(xs), map_put(acc, string_downcase(head(xs).to_string()), true))
    }
}

/// Extends `env` with a parameter list: `(x T)` binds the declared type, a bare name or `&rest` binder binds nil.
pub fn xae_t21n_param_env(ps: Val, env: Val, cx: Val) -> Val {
    if (symbolp(ps) && (!ps.is_none())) {
        map_put(env, string_downcase(ps.to_string()), None)
    } else if (!pairp(ps)) {
        env
    } else {
        let p = head(ps);
        xae_t21n_param_env(tail(ps), (if (pairp(p) && symbolp(head(p)) && (!head(p).is_none())) { map_put(env, string_downcase(head(p).to_string()), (if pairp(tail(p)) { xae_t21n_decl_ty(head(tail(p)), cx) } else { None })) } else { (if (symbolp(p) && (!p.is_none()) && (!al_truthy(&(xae_rest_marker_p(p))))) { map_put(env, string_downcase(p.to_string()), None) } else { env }) }), cx)
    }
}

/// Positional types from a normalized `bind`/`mv-let` producer type (`(values T1 ...)` -> `(T1 ...)`, else `(T)`).
pub fn xae_t21n_values_tys(pty: Val) -> Val {
    if pty.is_none() {
        None
    } else if (pairp(pty) &&
        al_truthy(&(xae_proper_list_p(pty))) &&
        symbolp(head(pty)) &&
        (string_downcase(head(pty).to_string()) == "values")) {
        tail(pty)
    } else {
        vec![pty]
    }
}

/// Extends `env` with `bind`/`mv-let` parameters, filling bare binders from positional producer types `ptys`.
pub fn xae_t21n_bind_env(ps: Val, ptys: Val, env: Val, cx: Val) -> Val {
    if (symbolp(ps) && (!ps.is_none())) {
        map_put(env, string_downcase(ps.to_string()), (if pairp(ptys) { head(ptys) } else { None }))
    } else if (!pairp(ps)) {
        env
    } else {
        let p = head(ps);
        let pty = (if pairp(ptys) { head(ptys) } else { None });
        xae_t21n_bind_env(tail(ps), (if pairp(ptys) { tail(ptys) } else { None }), (if (pairp(p) && symbolp(head(p)) && (!head(p).is_none())) { map_put(env, string_downcase(head(p).to_string()), (if pairp(tail(p)) { xae_t21n_decl_ty(head(tail(p)), cx) } else { pty })) } else { (if (symbolp(p) && (!p.is_none()) && (!al_truthy(&(xae_rest_marker_p(p))))) { map_put(env, string_downcase(p.to_string()), pty) } else { env }) }), cx)
    }
}

/// Rewrites one expression (see T21A.6).
pub fn xae_t21n_ex(e: Val, env: Val, cx: Val) -> Val {
    if (!(pairp(e) && al_truthy(&(xae_proper_list_p(e))))) {
        e
    } else if (symbolp(head(e)) && (!head(e).is_none())) {
        xae_t21n_form(string_downcase(head(e).to_string()), e, tail(e), env, cx)
    } else {
        xae_t21n_exs(e, env, cx, None)
    }
}

/// Rewrites every expression of a list in order.
pub fn xae_t21n_exs(es: Val, env: Val, cx: Val, acc: Val) -> Val {
    if (!pairp(es)) {
        reverse(acc)
    } else {
        xae_t21n_exs(tail(es), env, cx, cons(xae_t21n_ex(head(es), env, cx), acc))
    }
}

/// Dispatches one symbol-headed form: binders extend or shadow the environment, a single-parameter trait call or a
/// constrained generic call may be resolved, and every other form has its operands rewritten.
pub fn xae_t21n_form(h: String, e: Val, args: Val, env: Val, cx: Val) -> Val {
    if ((h == "quote") || (h == "quasiquote") || (h == "__xa_vec_lit")) {
        e
    } else if ((h == "let") || (h == "let*") || (h == "par-let")) {
        if pairp(args) {
            let (nb, env2) = xae_t21n_let_bnds(head(args), env, env, (h == "let*"), cx, None);
            cons(head(e), cons(nb, xae_t21n_exs(tail(args), env2, cx, None)))
        } else {
            e
        }
    } else if ((h == "bind") || (h == "mv-let")) {
        if (pairp(args) && pairp(tail(args))) {
            let ptys = xae_t21n_values_tys(xae_t21n_ty(head(tail(args)), env, cx));
            let env2 = xae_t21n_bind_env(head(args), ptys, env, cx);
            cons(
                head(e),
                cons(
                    head(args),
                    cons(xae_t21n_ex(head(tail(args)), env, cx), xae_t21n_exs(tail(tail(args)), env2, cx, None))
                )
            )
        } else {
            e
        }
    } else if (h == "lambda") {
        if pairp(args) {
            let env2 = xae_t21n_param_env(head(args), env, cx);
            let after = tail(args);
            cons(
                head(e),
                cons(
                    head(args),
                    if (al_truthy(&(xae_return_arrow_p(after))) && pairp(tail(after))) {
                        cons(head(after), cons(head(tail(after)), xae_t21n_exs(tail(tail(after)), env2, cx, None)))
                    } else {
                        xae_t21n_exs(after, env2, cx, None)
                    }
                )
            )
        } else {
            e
        }
    } else if (h == "match") {
        if pairp(args) {
            cons(
                head(e),
                cons(
                    xae_t21n_ex(head(args), env, cx),
                    xae_t21n_cls(tail(args), env, cx, sym("pat"), xae_t21n_ty(head(args), env, cx), None)
                )
            )
        } else {
            e
        }
    } else if (h == "recv-match") {
        cons(head(e), xae_t21n_cls(args, env, cx, sym("pat"), None, None))
    } else if (h == "case") {
        if pairp(args) {
            cons(
                head(e),
                cons(xae_t21n_ex(head(args), env, cx), xae_t21n_cls(tail(args), env, cx, sym("key"), None, None))
            )
        } else {
            e
        }
    } else if (h == "cond") {
        cons(head(e), xae_t21n_cls(args, env, cx, sym("cond"), None, None))
    } else if ((h == "if-some") || (h == "when-some")) {
        xae_t21n_some(e, args, env, cx)
    } else if ((h == "if-match") || (h == "when-match")) {
        if (pairp(args) && pairp(tail(args))) {
            let env2 = xae_t21n_pat_env(head(args), xae_t21n_ty(head(tail(args)), env, cx), env, cx);
            cons(
                head(e),
                cons(
                    head(args),
                    cons(
                        xae_t21n_ex(head(tail(args)), env, cx),
                        if ((h == "if-match") && pairp(tail(tail(args)))) {
                            cons(xae_t21n_ex(nth(2, args), env2, cx), xae_t21n_exs(tail(tail(tail(args))), env, cx, None))
                        } else {
                            xae_t21n_exs(tail(tail(args)), env2, cx, None)
                        }
                    )
                )
            )
        } else {
            e
        }
    } else if (h == "->>") {
        if pairp(args) {
            cons(
                head(e),
                cons(
                    xae_t21n_ex(head(args), env, cx),
                    xae_t21n_steps(tail(args), xae_t21n_ty(head(args), env, cx), env, cx, None)
                )
            )
        } else {
            e
        }
    } else if (h == "pack-dyn") {
        xae_t21n_pack(e, args, env, cx)
    } else if env.contains_key(h) {
        cons(head(e), xae_t21n_exs(args, env, cx, None))
    } else if al_truthy(&(xae_t21n_sp_method_p(h, cx))) {
        xae_t21n_tcall(e, args, env, cx)
    } else if (al_at(cx, 2)).contains_key(h) {
        xae_t21n_gcall(h, e, args, env, cx)
    } else {
        cons(head(e), xae_t21n_exs(args, env, cx, None))
    }
}

/// Rewrites `let`/`let*`/`par-let` bindings, returning `(values bindings body-env)`; a typed binder takes its declared
/// type and an untyped one the static type of its (unrewritten) initializer.
pub fn xae_t21n_let_bnds(bnds: Val, outer: Val, cur: Val, is_star: bool, cx: Val, acc: Val) -> Val {
    if (!pairp(bnds)) {
        (reverse(acc), cur)
    } else {
        let b = head(bnds);
        let renv = (if al_truthy(&(is_star)) { cur } else { outer });
        if (pairp(b) &&
            pairp(tail(b)) &&
            pairp(head(b)) &&
            symbolp(head(head(b))) &&
            (!head(head(b)).is_none())) {
            xae_t21n_let_bnds(tail(bnds), outer, map_put(cur, string_downcase(head(head(b)).to_string()), (if pairp(tail(head(b))) { xae_t21n_decl_ty(head(tail(head(b))), cx) } else { None })), is_star, cx, cons(cons(head(b), xae_t21n_exs(tail(b), renv, cx, None)), acc))
        } else if (pairp(b) && pairp(tail(b)) && symbolp(head(b)) && (!head(b).is_none())) {
            xae_t21n_let_bnds(tail(bnds), outer, map_put(cur, string_downcase(head(b).to_string()), xae_t21n_ty(head(tail(b)), renv, cx)), is_star, cx, cons(cons(head(b), xae_t21n_exs(tail(b), renv, cx, None)), acc))
        } else if (pairp(b) && symbolp(head(b)) && (!head(b).is_none())) {
            xae_t21n_let_bnds(tail(bnds), outer, map_put(cur, string_downcase(head(b).to_string()), None), is_star, cx, cons(b, acc))
        } else if (symbolp(b) && (!b.is_none())) {
            xae_t21n_let_bnds(tail(bnds), outer, map_put(cur, string_downcase(b.to_string()), None), is_star, cx, cons(b, acc))
        } else {
            xae_t21n_let_bnds(tail(bnds), outer, cur, is_star, cx, cons(b, acc))
        }
    }
}

/// Normalizes newly bound raw surface types in `env1` (differing from `env0`) under `cx`.
// local
fn xae_t21n_norm_env(ks: Val, env0: Val, env1: Val, cx: Val, acc: Val) -> Val {
    if (!pairp(ks)) {
        acc
    } else {
        let k = head(ks);
        let v = env1.get(k);
        xae_t21n_norm_env(tail(ks), env0, env1, cx, if ((!v.is_none()) && (!(env0.contains_key(k) && (env0.get(k) == v)))) {
            map_put(acc, k, xae_t21n_decl_ty(v, cx))
        } else {
            acc
        })
    }
}

/// Binds pattern variables of `pat` against normalized scrutinee type `scr-ty` under `cx`.
// local
fn xae_t21n_pat_env(pat: Val, scr_ty: Val, env: Val, cx: Val) -> Val {
    let env1 = xae_t15_bind_pat_env(pat, scr_ty, env, al_at(cx, 0));
    xae_t21n_norm_env(map_keys(env1), env, env1, cx, env1)
}

/// Rewrites `match`/`recv-match` (`'pat`: pattern variables bind from `scr-ty`), `case` (`'key`: datum keys kept) or `cond`
/// (`'cond`: every element rewritten) clauses.
pub fn xae_t21n_cls(cls: Val, env: Val, cx: Val, mode: Symbol, scr_ty: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        reverse(acc)
    } else {
        let cl = head(cls);
        xae_t21n_cls(tail(cls), env, cx, mode, scr_ty, cons(
            (if (!pairp(cl)) { cl } else { (if al_eq(mode, sym("cond")) { xae_t21n_exs(cl, env, cx, None) } else { (if al_eq(mode, sym("key")) { cons(head(cl), xae_t21n_exs(tail(cl), env, cx, None)) } else { cons(head(cl), xae_t21n_exs(tail(cl), xae_t21n_pat_env(head(cl), scr_ty, env, cx), cx, None)) }) }) }),
            acc
        ))
    }
}

/// Rewrites `(if-some (x e) then [else])` / `(when-some ((x e) ...) body ...)`: binders unwrap `(? T) -> T` sequentially.
pub fn xae_t21n_some(e: Val, args: Val, env: Val, cx: Val) -> Val {
    if (!(pairp(args) && pairp(head(args)))) {
        cons(head(e), xae_t21n_exs(args, env, cx, None))
    } else {
        let spec = head(args);
        let single = (
            (symbolp(head(spec)) && (!head(spec).is_none())) ||
            (
                pairp(head(spec)) &&
                (
                    symbolp(head(head(spec))) &&
                    (
                        pairp(tail(head(spec))) &&
                        (tail(tail(head(spec))).is_none() && (pairp(tail(spec)) && tail(tail(spec)).is_none()))
                    )
                )
            )
        );
        let bs = (if al_truthy(&(single)) { vec![spec] } else { spec });
        let (nbs, env2) = xae_t21n_some_bnds(bs, env, cx, None);
        let nspec = (if al_truthy(&(single)) { head(nbs) } else { nbs });
        if ((string_downcase(head(e).to_string()) == "if-some") && pairp(tail(args))) {
            cons(
                head(e),
                cons(
                    nspec,
                    cons(xae_t21n_ex(head(tail(args)), env2, cx), xae_t21n_exs(tail(tail(args)), env, cx, None))
                )
            )
        } else {
            cons(head(e), cons(nspec, xae_t21n_exs(tail(args), env2, cx, None)))
        }
    }
}

/// Rewrites `if-some`/`when-some` bindings sequentially while extending `env` with declared or unwrapped `(? T)` types.
pub fn xae_t21n_some_bnds(bs: Val, env: Val, cx: Val, acc: Val) -> Val {
    if (!pairp(bs)) {
        (reverse(acc), env)
    } else {
        let b = head(bs);
        if (!(pairp(b) && pairp(tail(b)))) {
            xae_t21n_some_bnds(tail(bs), env, cx, cons(b, acc))
        } else {
            let lhs = head(b);
            let rhs = head(tail(b));
            let nrhs = xae_t21n_exs(tail(b), env, cx, None);
            let env2 = (if (pairp(lhs) && symbolp(head(lhs)) && (!head(lhs).is_none()) && pairp(tail(lhs))) { map_put(env, string_downcase(head(lhs).to_string()), xae_t21n_decl_ty(head(tail(lhs)), cx)) } else { (if (symbolp(lhs) && (!lhs.is_none())) { {
                let rty = xae_t21n_ty(rhs, env, cx);
                let uty = xae_t15_unwrap_opt_ty(rty, al_at(al_at(cx, 0), 0), 0);
                map_put(env, string_downcase(lhs.to_string()), (if uty.is_none() { None } else { xae_t21n_decl_ty(uty, cx) }))
            } } else { env }) });
            xae_t21n_some_bnds(tail(bs), env2, cx, cons(cons(lhs, nrhs), acc))
        }
    }
}

/// True when `h` names a method of a declared single-parameter trait.
pub fn xae_t21n_sp_method_p(h: String, cx: Val) -> bool {
    let t15 = al_at(cx, 0);
    let msig = (al_at(t15, 3)).get(h);
    let tr = (if msig.is_none() { None } else { (al_at(t15, 1)).get(al_at(msig, 0)) });
    ((!tr.is_none()) && (pairp(al_at(tr, 1)) && (tail(al_at(tr, 1))).is_none()))
}

/// Index of the first parameter declared with the trait's own type variable `tp` (the dispatch receiver), or -1.
pub fn xae_t21n_self_idx(ptys: Val, tp: String, i: i64) -> i64 {
    if (!pairp(ptys)) {
        -1
    } else if (symbolp(head(ptys)) &&
        (!head(ptys).is_none()) &&
        (string_downcase(head(ptys).to_string()) == tp)) {
        i
    } else {
        xae_t21n_self_idx(tail(ptys), tp, al_wrap((i + 1)))
    }
}

/// Rewrites a single-parameter trait call `(m arg ...)`: the receiver's static type picks the impl closure (or a
/// parameterized-impl specialization) the compiler would call; an unresolved receiver keeps run-time dispatch.
pub fn xae_t21n_tcall(e: Val, args: Val, env: Val, cx: Val) -> Val {
    let t15 = al_at(cx, 0);
    let msig = (al_at(t15, 3)).get(string_downcase(head(e).to_string()));
    let tnm = al_at(msig, 0);
    let tp = string_downcase((head(al_at((al_at(t15, 1)).get(tnm), 1))).to_string());
    let ptys = al_at(msig, 2);
    let sargs = xae_t21n_exs(args, env, cx, None);
    let si = xae_t21n_self_idx(ptys, tp, 0);
    if ((si < 0) || (!(xae_proper_list_len_loop(args, 0) == xae_proper_list_len_loop(ptys, 0)))) {
        cons(head(e), sargs)
    } else {
        let hit = xae_t21n_disp(tnm, al_at(msig, 1), xae_t21n_ty(nth(si, args), env, cx), cx);
        cons((if hit.is_none() { head(e) } else { hit }), sargs)
    }
}

/// True when trait `tnm` has a concrete (non-parameterized) impl registered under key `k`.
pub fn xae_t21n_conc_impl_p(tnm: String, k: String, entries: Val) -> bool {
    if (!pairp(entries)) {
        None
    } else if ((al_at(head(entries), 0) == k) && (!(al_truthy(&(al_at(head(entries), 2)))))) {
        true
    } else {
        xae_t21n_conc_impl_p(tnm, k, tail(entries))
    }
}

/// Callee symbol of trait method `m` of `tnm` at static receiver type `d`: the newtype's impl closure (a missing impl
/// is the compiler's type error), a specialization of a parameterized impl whose binding mentions an erased head or
/// whose constructor is one (a generic newtype or `?`, so even an inherited default method body resolves at the
/// receiver's type), that impl's closure when the method has no template, or nil to keep run-time dispatch. A
/// structured `d` that mentions an erased head is first checked as the compiler checks the call (xae-t21n-chk-call),
/// since the erased value can no longer show its elements, and one inside a template as the compiler's check copy
/// does (xae-t21n-chk-entail).
pub fn xae_t21n_disp(tnm: String, m: String, d: Val, cx: Val) -> Val {
    let _ab = (if al_truthy(&(xae_t21n_abs_ment_p(d, cx))) { xae_t21n_chk_entail(tnm, d, cx) } else { true });
    if (symbolp(d) && (!d.is_none()) && (al_at(cx, 1)).contains_key(d.to_string())) {
        if al_truthy(&(xae_t21n_conc_impl_p(tnm, d.to_string(), al_map_get_or(al_at(al_at(cx, 0), 2), tnm, None)))) {
            xae_impl_fn_sym(tnm, d.to_string(), m)
        } else {
            xae_raise(concat("Type error: type ", d.to_string(), " does not implement trait ", tnm, " (calling trait method ", m, ")"))
        }
    } else if (pairp(d) && symbolp(head(d)) && (!head(d).is_none())) {
        let hn = head(d).to_string();
        let bi = (al_at(cx, 3)).get(concat(tnm, "|", hn));
        let _ck = (if al_truthy(&(xae_t21n_chk_p(d, tnm, cx))) { xae_t21n_chk_call(tnm, d, cx) } else { true });
        if bi.is_none() {
            None
        } else {
            let (ok, b) = xae_t21n_tg_bind(bi, d, cx);
            let bl = xae_t21n_binds_list(al_at(bi, 0), b, None);
            if ((!al_truthy(&(ok))) || bl.is_none()) {
                None
            } else if ((al_truthy(&(xae_t21n_ment_p(bl, al_at(cx, 1)))) || (al_at(cx, 1)).contains_key(hn)) &&
                (!((xae_t21n_bdef(bi, tnm, m, cx)).is_none()))) {
                string_to_symbol(xae_t21n_spec_name("b", concat(tnm, " ", hn, " ", m), bl))
            } else if (al_at(cx, 1)).contains_key(hn) {
                xae_impl_fn_sym(tnm, hn, m)
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// True when static type `d` is one whose constraints for trait `tn` the static pass checks: it mentions an erased head
/// (a run-time element check cannot see it) or a type variable of the enclosing unconstrained generic (which implements
/// nothing, as in the compiler), has a shape the checks judge (xae-t21n-known-ty-p) and is no `dyn` type (a call on one
/// dispatches through its vtable).
pub fn xae_t21n_chk_p(d: Val, tn: String, cx: Val) -> bool {
    if (!d.is_none()) {
        if al_truthy(&(al_or(xae_t21n_ment_p(d, al_at(cx, 1)), || xae_t21n_open_p(d, al_at(cx, 5))))) {
            if al_truthy(&(xae_t21n_known_ty_p(d, tn, cx))) {
                (!(pairp(d) && al_eq(head(d), sym("dyn"))))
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

/// True when normalized type `ty` is one the static checks for trait `tn` judge as the compiler does: every constructor
/// application `(ctor arg ...)` (Alien has no higher-kinded type variables, so `fn`, option, tuple, record, `dyn` and
/// `future` types are concrete too), a declared newtype, primitive, struct or data name, a type with an impl of `tn` at
/// its key, a built-in type name (xae-t21n-builtin-ty-p), or a type variable of the enclosing unconstrained generic.
/// Only nil (unknown) and the type variables of a constrained generic or impl (covered by their declared bounds) are
/// left to run-time dispatch.
pub fn xae_t21n_known_ty_p(ty: Val, tn: String, cx: Val) -> bool {
    if pairp(ty) {
        if symbolp(head(ty)) {
            (if (!head(ty).is_none()) { xae_proper_list_p(ty) } else { None })
        } else {
            None
        }
    } else if (symbolp(ty) && (!ty.is_none())) {
        let h = ty.to_string();
        if (al_at(cx, 1)).contains_key(h) {
            true
        } else {
            al_or(
                xae_impl_target_ok_p(h, al_at(al_at(cx, 0), 0)),
                || al_or(
                    xae_t21n_conc_impl_p(tn, h, al_map_get_or(al_at(al_at(cx, 0), 2), tn, None)),
                    || al_or(xae_t21n_builtin_ty_p(h), || (al_at(cx, 5)).contains_key(h))
                )
            )
        }
    } else {
        None
    }
}

/// True for a bare built-in type name, including the compiler's `| dyn:<trait>|` nominal. None is an impl target (an
/// impl targets a primitive, struct or data name), so such a type implements no trait, as in the compiler.
pub fn xae_t21n_builtin_ty_p(h: String) -> bool {
    al_or(
        xae_str_pfx_p(h, " dyn:"),
        || al_or(
            xae_str_pfx_p(h, "__struct_ dyn:"),
            || (!((member(
                h,
                vec![
                    "any",
                    "list",
                    "vec",
                    "pvec",
                    "map",
                    "pair",
                    "fn",
                    "function",
                    "tuple",
                    "record",
                    "future",
                    "chan",
                    "ref",
                    "pid",
                    "slice",
                    "strbuf",
                    "bytes",
                    "i64-vec",
                    "f64-vec",
                    "i32-vec",
                    "f32-vec",
                    "u8-vec"
                ]
            )).is_none()))
        )
    )
}

/// True when normalized type `ty` has an impl of trait `tn` as the compiler's `xa-tr-has-impl-p` resolves one: a
/// concrete impl at its key, or the parameterized impl of its constructor whose every constraint holds at the types its
/// target binds (xae-t21n-cs-ok-p, one level deeper); past the compiler's depth cap (16) it has none, and neither has a
/// type variable of the enclosing unconstrained generic. A type the static pass cannot judge (xae-t21n-known-ty-p)
/// passes and is left to run-time dispatch.
pub fn xae_t21n_impl_ok_p(tn: String, ty: Val, cx: Val, d: i64) -> bool {
    let ents = al_map_get_or(al_at(al_at(cx, 0), 2), tn, None);
    if (d > 16) {
        None
    } else if (!(al_truthy(&(xae_t21n_known_ty_p(ty, tn, cx))))) {
        true
    } else if symbolp(ty) {
        if (!((al_at(cx, 5)).contains_key(ty.to_string()))) {
            xae_t21n_conc_impl_p(tn, ty.to_string(), ents)
        } else {
            None
        }
    } else if al_truthy(&(xae_t21n_conc_impl_p(tn, head(ty).to_string(), ents))) {
        true
    } else {
        let bi = (al_at(cx, 3)).get(concat(tn, "|", head(ty).to_string()));
        if (!bi.is_none()) {
            {
                let (ok, bm) = xae_t21n_tg_bind(bi, ty, cx);
                if al_truthy(&(ok)) {
                    xae_t21n_cs_ok_p(al_at(bi, 4), bm, cx, al_wrap((d + 1)), None)
                } else {
                    None
                }
            }
        } else {
            None
        }
    }
}

/// Binding of the type parameters of parameterized impl `bi` at normalized type `ty`, as the compiler's
/// `xa-tr-has-pimpl-p` zips a target `(ctor p ...)` of distinct parameters with the type's arguments, so a parameter at
/// an `any` argument binds `any` (the pattern matcher leaves it unbound, which would skip its constraints). Any other
/// target shape goes through the pattern matcher. Returns `(values ok binding)`.
pub fn xae_t21n_tg_bind(bi: Val, ty: Val, cx: Val) -> Val {
    let tg = head(al_at(bi, 1));
    if (pairp(tg) &&
        al_truthy(&(xae_proper_list_p(ty))) &&
        al_truthy(&(xae_t21n_dist_tps_p(tail(tg), al_at(bi, 3), HashMap::new()))) &&
        (xae_proper_list_len_loop(tail(tg), 0) == xae_proper_list_len_loop(tail(ty), 0))) {
        (true, xae_t21n_zip(tail(tg), tail(ty), HashMap::new()))
    } else {
        xae_t15_match_ty_list(al_at(bi, 1), vec![ty], al_at(bi, 3), al_at(al_at(cx, 0), 0), HashMap::new())
    }
}

/// True when `xs` is a proper list of distinct type parameters of `tpset` (`seen` those already met).
pub fn xae_t21n_dist_tps_p(xs: Val, tpset: Val, seen: Val) -> bool {
    if xs.is_none() {
        true
    } else if (!(pairp(xs) && symbolp(head(xs)) && (!head(xs).is_none()))) {
        None
    } else {
        let s = string_downcase(head(xs).to_string());
        if tpset.contains_key(s) {
            if (!seen.contains_key(s)) {
                xae_t21n_dist_tps_p(tail(xs), tpset, map_put(seen, s, true))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True when every constraint of a parameterized impl's raw constraint list `cs` holds at binding `bm` (type-parameter
/// name to normalized type) at depth `d` (xae-t21n-impl-ok-p, through xae-t21n-cs-walk). With `raise-p` a failing trait
/// raises the compiler's element diagnostic (xae-t21n-no-impl) instead.
pub fn xae_t21n_cs_ok_p(cs: Val, bm: Val, cx: Val, d: i64, raise_p: bool) -> bool {
    xae_t21n_cs_walk(cs, bm, (|trs, bt| {
        xae_t21n_trs_ok_p(trs, bt, cx, d, raise_p)
    }))
}

/// Walks a parameterized impl's raw constraint list `cs` at binding `bm` (type-parameter name to normalized type),
/// calling `chk` with each trait list and the type it constrains: each inline `(tp Trait ...)` and, after `:where`,
/// each constraint `(Trait T)` on one type `T` with the impl's parameters substituted (multi-parameter and equality
/// constraints are left to the impl's own checks). True when every call is.
pub fn xae_t21n_cs_walk(cs: Val, bm: Val, chk: Val) -> bool {
    if (!pairp(cs)) {
        true
    } else if (symbolp(head(cs)) &&
        (!head(cs).is_none()) &&
        (string_downcase(head(cs).to_string()) == ":where")) {
        xae_t21n_wcs_walk(tail(cs), bm, chk)
    } else if (pairp(head(cs)) && symbolp(head(head(cs))) && (!head(head(cs)).is_none())) {
        if al_truthy(&(chk(tail(head(cs)), al_map_get_or(bm, string_downcase(head(head(cs)).to_string()), None)))) {
            xae_t21n_cs_walk(tail(cs), bm, chk)
        } else {
            None
        }
    } else {
        xae_t21n_cs_walk(tail(cs), bm, chk)
    }
}

/// xae-t21n-cs-walk over the constraints `ws` of a `:where` tail.
pub fn xae_t21n_wcs_walk(ws: Val, bm: Val, chk: Val) -> bool {
    if (!pairp(ws)) {
        true
    } else {
        let w = head(ws);
        let ta = if (pairp(w) &&
                al_truthy(&(xae_proper_list_p(w))) &&
                symbolp(head(w)) &&
                (!head(w).is_none()) &&
                (!(head(w).to_string() == "="))) {
            xae_t18b_strip_eff_args(tail(w))
        } else {
            None
        };
        if al_truthy(&(if (!(pairp(ta) && tail(ta).is_none())) {
                true
            } else {
                chk(vec![head(w)], xae_t21n_norm(xae_t15_subst_many(head(ta), bm)))
            })) {
            xae_t21n_wcs_walk(tail(ws), bm, chk)
        } else {
            None
        }
    }
}

/// True when every trait named in `trs` (symbols or lowercase strings; effect names skipped, xae-t21n-tr-name) has an
/// impl at bound type `bt` (xae-t21n-impl-ok-p at depth `d`); with `raise-p` a missing one raises the compiler's element
/// diagnostic.
pub fn xae_t21n_trs_ok_p(trs: Val, bt: Val, cx: Val, d: i64, raise_p: bool) -> bool {
    if (!pairp(trs)) {
        true
    } else {
        let tn = xae_t21n_tr_name(head(trs));
        if ((tn == "") || al_truthy(&(xae_t21n_impl_ok_p(tn, bt, cx, d)))) {
            xae_t21n_trs_ok_p(tail(trs), bt, cx, d, raise_p)
        } else if al_truthy(&(raise_p)) {
            xae_t21n_no_impl(bt, tn)
        } else {
            None
        }
    }
}

/// Raises the compiler's diagnostic for type `ty` lacking an impl of trait `tn`, spelled as the compiler shows it: a
/// type name as itself, any other type as its s-expression, each plain `(dyn T)` as the nominal `| dyn:t|`.
pub fn xae_t21n_no_impl(ty: Val, tn: String) -> bool {
    let dt = xae_t21n_disp_ty(ty);
    xae_raise(concat("Type error: type ", string_downcase((if symbolp(dt) { dt.to_string() } else { xae_format_sexp(dt) })), " does not implement trait ", tn))
}

/// Normalized type `ty` with each `(dyn T)` of a plain trait name `T` replaced by the compiler's nominal `| dyn:t|`.
pub fn xae_t21n_disp_ty(ty: Val) -> Val {
    if (pairp(ty) &&
        al_eq(head(ty), sym("dyn")) &&
        pairp(tail(ty)) &&
        tail(tail(ty)).is_none() &&
        symbolp(head(tail(ty))) &&
        (!head(tail(ty)).is_none())) {
        string_to_symbol(concat(" dyn:", xae_t18b_dyn_nom(head(tail(ty)).to_string())))
    } else if pairp(ty) {
        cons(xae_t21n_disp_ty(head(ty)), xae_t21n_disp_ty(tail(ty)))
    } else {
        ty
    }
}

/// Checks a call of a method of trait `tn` at static receiver type `d` = `(ctor arg ...)` as the compiler's
/// `xa-tr-rw-bmethod` does: a concrete impl over the constructor needs nothing more; else the constructor's
/// parameterized impl must match `d`, every constraint must hold at the types its target binds (the diagnostic names the
/// element type), and every supertrait of `tn` must have an impl at `d` (`xa-tr-chk-conc-supers`). Raises the
/// compiler's type error.
pub fn xae_t21n_chk_call(tn: String, d: Val, cx: Val) -> bool {
    let hn = head(d).to_string();
    if al_truthy(&(xae_t21n_conc_impl_p(tn, hn, al_map_get_or(al_at(al_at(cx, 0), 2), tn, None)))) {
        true
    } else {
        let bi = (al_at(cx, 3)).get(concat(tn, "|", hn));
        if bi.is_none() {
            xae_t21n_no_impl(d, tn)
        } else {
            let (ok, bm) = xae_t21n_tg_bind(bi, d, cx);
            if (!al_truthy(&(ok))) {
                xae_t21n_no_impl(d, tn)
            } else {
                if al_truthy(&(xae_t21n_cs_ok_p(al_at(bi, 4), bm, cx, 0, true))) {
                    xae_t21n_sups_ok_p(xae_t21n_all_sups(tn, cx), d, tn, cx)
                } else {
                    None
                }
            }
        }
    }
}

/// Requires an impl at `d` of every supertrait in `ss` of trait `tn`, raising the compiler's supertrait diagnostic.
pub fn xae_t21n_sups_ok_p(ss: Val, d: Val, tn: String, cx: Val) -> bool {
    if (!pairp(ss)) {
        true
    } else if al_truthy(&(xae_t21n_impl_ok_p(head(ss), d, cx, 0))) {
        xae_t21n_sups_ok_p(tail(ss), d, tn, cx)
    } else {
        xae_raise(concat("Type error: type ", string_downcase(xae_format_sexp(d)), " must implement supertrait ", head(ss), " required by ", tn))
    }
}

/// Every supertrait of trait `tn`, transitively and once each (`tn` excluded), by lowercase name.
pub fn xae_t21n_all_sups(tn: String, cx: Val) -> Val {
    xae_t21n_sups_walk(xae_t21n_sup_list(tn, cx), cx, map_put(HashMap::new(), tn, true), None)
}

/// Lowercase names of the direct supertraits of trait `tn` (nil for an unknown trait).
pub fn xae_t21n_sup_list(tn: String, cx: Val) -> Val {
    let tr = (al_at(al_at(cx, 0), 1)).get(tn);
    if tr.is_none() {
        None
    } else {
        xae_t21n_sup_names(al_at(tr, 3), None)
    }
}

/// Breadth-first walk of supertrait work list `wl` (`vis` the traits seen), accumulating each new trait in `acc`.
pub fn xae_t21n_sups_walk(wl: Val, cx: Val, vis: Val, acc: Val) -> Val {
    if (!pairp(wl)) {
        reverse(acc)
    } else if vis.contains_key(head(wl)) {
        xae_t21n_sups_walk(tail(wl), cx, vis, acc)
    } else {
        xae_t21n_sups_walk(append(tail(wl), xae_t21n_sup_list(head(wl), cx)), cx, map_put(vis, head(wl), true), cons(head(wl), acc))
    }
}

/// Checks a `pack-dyn` for trait `tn` at static type `d` as compiled code does: `d` must have an impl of `tn`
/// (xae-t21n-impl-ok-p, the compiler's `xa-trmp-has-impl-p`), and a structured `d` must pass the call check of `tn` and
/// of every supertrait (xae-t21n-chk-call), whose methods its vtable slots instantiate at `d`.
pub fn xae_t21n_chk_pack(tn: String, d: Val, cx: Val) -> bool {
    if (!(al_truthy(&(xae_t21n_impl_ok_p(tn, d, cx, 0))))) {
        xae_t21n_no_impl(d, tn)
    } else if pairp(d) {
        xae_t21n_chk_calls(cons(tn, xae_t21n_all_sups(tn, cx)), d, cx)
    } else {
        true
    }
}

/// xae-t21n-chk-call of each trait of `trs` at `d`.
pub fn xae_t21n_chk_calls(trs: Val, d: Val, cx: Val) -> bool {
    if (!pairp(trs)) {
        true
    } else {
        if al_truthy(&(xae_t21n_chk_call(head(trs), d, cx))) {
            xae_t21n_chk_calls(tail(trs), d, cx)
        } else {
            None
        }
    }
}

/// True when static type `d` mentions a type variable of the template being rewritten (context slot 6).
pub fn xae_t21n_abs_ment_p(d: Val, cx: Val) -> bool {
    (if (!((al_at(cx, 6)).is_none())) { xae_t21n_open_p(d, al_at(al_at(cx, 6), 1)) } else { None })
}

/// Checks a call of a method of trait `tn` at receiver `d` over the template's own type variables as the compiler's
/// check copy does: first resolves `:where` projection equalities `(= (Assoc a) Ty)`, accepts `(dyn ...)` vtable
/// receivers, and otherwise verifies type-variable bounds or parameterized-impl entailment. Raises the compiler's error.
pub fn xae_t21n_chk_entail(tn: String, d0: Val, cx: Val) -> bool {
    let eqs = if ((!((al_at(cx, 6)).is_none())) && ((al_at(cx, 6)).len() > 3)) {
        al_at(al_at(cx, 6), 3)
    } else {
        HashMap::new()
    };
    let dk = (if pairp(d0) { string_downcase(xae_format_sexp(d0)) } else { "" });
    let d = (if ((!(dk == "")) && eqs.contains_key(dk)) { eqs.get(dk) } else { d0 });
    if (pairp(d) && al_eq(head(d), sym("dyn"))) {
        true
    } else if symbolp(d) {
        xae_t21n_ent_trs(vec![tn], d, cx)
    } else if (!(symbolp(head(d)) && (!head(d).is_none()) && al_truthy(&(xae_proper_list_p(d))))) {
        true
    } else if al_truthy(&(xae_t21n_conc_impl_p(tn, head(d).to_string(), al_map_get_or(al_at(al_at(cx, 0), 2), tn, None)))) {
        true
    } else {
        let bi = (al_at(cx, 3)).get(concat(tn, "|", head(d).to_string()));
        if bi.is_none() {
            xae_t21n_no_impl(d, tn)
        } else {
            let (ok, bm) = xae_t21n_tg_bind(bi, d, cx);
            if al_truthy(&(ok)) {
                xae_t21n_cs_walk(al_at(bi, 4), bm, (|trs, bt| {
                    xae_t21n_ent_trs(trs, bt, cx)
                }))
            } else {
                xae_t21n_no_impl(d, tn)
            }
        }
    }
}

/// Entailment of the traits `trs` at type `bt` inside a template, as the compiler's `xa-tr-chk-entail` judges an element
/// binding there: a type variable of the template must carry each trait among its bounds, a named type must implement
/// it (xae-t21n-impl-ok-p) and a constructor type needs a parameterized impl of it over its constructor (whose own
/// element constraints are checked where an instance is built). Raises the compiler's error for the first that fails.
pub fn xae_t21n_ent_trs(trs: Val, bt: Val, cx: Val) -> bool {
    if (!pairp(trs)) {
        true
    } else {
        let tn = xae_t21n_tr_name(head(trs));
        let bs = al_at(al_at(cx, 6), 1);
        if al_truthy(&((if (tn == "") { true } else { (if (symbolp(bt) && (!bt.is_none()) && bs.contains_key(bt.to_string())) { al_or(
                xae_eff_member_p(tn, bs.get(bt.to_string())),
                || xae_raise(concat("Type error: type parameter ", bt.to_string(), " lacks required trait constraint ", tn))
            ) } else { (if (symbolp(bt) && (!bt.is_none())) { al_or(xae_t21n_impl_ok_p(tn, bt, cx, 0), || xae_t21n_no_impl(bt, tn)) } else { (if (pairp(bt) && symbolp(head(bt)) && (!head(bt).is_none())) { if (al_at(cx, 3)).contains_key(concat(tn, "|", head(bt).to_string())) {
                true
            } else {
                xae_t21n_no_impl(bt, tn)
            } } else { true }) }) }) }))) {
            xae_t21n_ent_trs(tail(trs), bt, cx)
        } else {
            None
        }
    }
}

/// xae-t21n-ent-trs at a constrained generic's binding `bt` when it mentions a type variable of the template; a closed
/// binding is checked when the call runs.
pub fn xae_t21n_ent_open(trs: Val, bt: Val, cx: Val) -> bool {
    if (!(al_truthy(&(xae_t21n_open_p(bt, al_at(al_at(cx, 6), 1)))))) {
        true
    } else {
        xae_t21n_ent_trs(trs, bt, cx)
    }
}

/// Checks a `pack-dyn` for trait `tn` at receiver `d` over the template's own type variables, as the compiler's
/// `xa-trmp-chk-entailed` does: the constraint `(tn d)` must be entailed (xae-t21n-entailed-p).
pub fn xae_t21n_chk_entailed(tn: String, d: Val, cx: Val) -> bool {
    al_or(
        xae_t21n_entailed_p(tn, d, cx, 0),
        || xae_raise(concat("Type error: constraint (", tn, " ", string_downcase(xae_format_sexp(xae_t21n_disp_ty(d))), ") is not entailed in ", al_at(al_at(cx, 6), 0)))
    )
}

/// Entailment of constraint `(tn ty)` inside the template being rewritten, as the compiler's `xa-trmp-entailed-p`
/// decides it: an in-scope `:where` fact or a type variable's bounds, a closed type through its impls
/// (xae-t21n-impl-ok-p), or an open constructor type through the parameterized impl of its constructor whose element
/// constraints are entailed in turn (at most 16 levels deep, the compiler's depth cap).
pub fn xae_t21n_entailed_p(tn: String, ty: Val, cx: Val, d: i64) -> bool {
    let bs = al_at(al_at(cx, 6), 1);
    if (d > 16) {
        None
    } else if al_truthy(&(xae_eff_member_p(xae_t21n_fact_key(tn, ty), al_at(al_at(cx, 6), 2)))) {
        true
    } else if (symbolp(ty) && (!ty.is_none()) && bs.contains_key(ty.to_string())) {
        xae_eff_member_p(tn, bs.get(ty.to_string()))
    } else if (!(al_truthy(&(xae_t21n_open_p(ty, bs))))) {
        xae_t21n_impl_ok_p(tn, ty, cx, 0)
    } else if (pairp(ty) && symbolp(head(ty)) && (!head(ty).is_none()) && al_truthy(&(xae_proper_list_p(ty)))) {
        let bi = (al_at(cx, 3)).get(concat(tn, "|", head(ty).to_string()));
        if (!bi.is_none()) {
            {
                let (ok, bm) = xae_t21n_tg_bind(bi, ty, cx);
                if al_truthy(&(ok)) {
                    xae_t21n_cs_walk(al_at(bi, 4), bm, (|trs, bt| {
                        xae_t21n_ent_all_p(trs, bt, cx, al_wrap((d + 1)))
                    }))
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

/// xae-t21n-entailed-p of every trait of `trs` at type `bt` (effects skipped).
pub fn xae_t21n_ent_all_p(trs: Val, bt: Val, cx: Val, d: i64) -> bool {
    if (!pairp(trs)) {
        true
    } else {
        {
            let tn = xae_t21n_tr_name(head(trs));
            if al_truthy(&((if (tn == "") { true } else { xae_t21n_entailed_p(tn, bt, cx, d) }))) {
                xae_t21n_ent_all_p(tail(trs), bt, cx, d)
            } else {
                None
            }
        }
    }
}

/// Rejects a `pack-dyn` (dyn spec `sp`) whose receiver `d` mentions a type variable of the enclosing unconstrained
/// generic with the compiler's diagnostic (`xa-trdyn-bad-recv-p`), unless it may pack through the one generic instance
/// of blanket impls (`xa-trdyn-erasable-p`): a constructor application whose constructor has, for the trait and every
/// supertrait, a parameterized impl that constrains no element, and a spec with no associated-type binding.
pub fn xae_t21n_chk_open_pack(sp: Val, d: Val, cx: Val) -> bool {
    if ((!(al_truthy(&(xae_t21n_open_p(d, al_at(cx, 5)))))) ||
        ((al_at(sp, 2)).is_none() &&
            pairp(d) &&
            al_truthy(&(xae_t21n_free_impls_p(cons(al_at(sp, 0), xae_t21n_all_sups(al_at(sp, 0), cx)), head(d).to_string(), cx))))) {
        true
    } else {
        xae_raise(concat("Type error: pack-dyn needs a statically known receiver type for trait ", al_at(sp, 0), "; annotate the operand"))
    }
}

/// True when each trait of `trs` has a parameterized impl over constructor `hn` that constrains no element.
pub fn xae_t21n_free_impls_p(trs: Val, hn: String, cx: Val) -> bool {
    if (!pairp(trs)) {
        true
    } else {
        {
            let bi = (al_at(cx, 3)).get(concat(head(trs), "|", hn));
            if (!bi.is_none()) {
                if al_truthy(&(xae_t21n_cs_free_p(al_at(bi, 4)))) {
                    xae_t21n_free_impls_p(tail(trs), hn, cx)
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// True when a parameterized impl's raw constraint list `cs` names no trait or effect: bare type parameters (or `(tp)`)
/// and no `:where` constraint.
pub fn xae_t21n_cs_free_p(cs: Val) -> bool {
    if (!pairp(cs)) {
        true
    } else if (symbolp(head(cs)) &&
        (!head(cs).is_none()) &&
        (string_downcase(head(cs).to_string()) == ":where")) {
        (!pairp(tail(cs)))
    } else if (symbolp(head(cs)) || (pairp(head(cs)) && tail(head(cs)).is_none())) {
        xae_t21n_cs_free_p(tail(cs))
    } else {
        None
    }
}

/// True when normalized type `ty` mentions a name of set `tvs` (a type variable of the enclosing unconstrained generic).
pub fn xae_t21n_open_p(ty: Val, tvs: Val) -> bool {
    if (symbolp(ty) && (!ty.is_none())) {
        tvs.contains_key(ty.to_string())
    } else if pairp(ty) {
        al_or(xae_t21n_open_p(head(ty), tvs), || xae_t21n_open_p(tail(ty), tvs))
    } else {
        None
    }
}

/// Bound types of type parameters `tps` (in order) from binding map `b`, or nil when one is unbound.
pub fn xae_t21n_binds_list(tps: Val, b: Val, acc: Val) -> Val {
    if (!pairp(tps)) {
        reverse(acc)
    } else if b.contains_key(head(tps)) {
        xae_t21n_binds_list(tail(tps), b, cons(xae_t21n_norm(b.get(head(tps))), acc))
    } else {
        None
    }
}

/// Template of method `m` of parameterized impl `bi` of trait `tnm`: the impl's own clause, else the trait's default
/// with the trait's type variable bound to the impl target (the clause the impl inherits), or nil.
pub fn xae_t21n_bdef(bi: Val, tnm: String, m: String, cx: Val) -> Val {
    let own = xae_t21n_item_def(al_at(bi, 2), m);
    if (!own.is_none()) {
        own
    } else {
        let tr = (al_at(al_at(cx, 0), 1)).get(tnm);
        let d = (if tr.is_none() { None } else { xae_t21n_item_def(al_at(tr, 4), m) });
        if (d.is_none() || (!pairp(tail(tail(d))))) {
            None
        } else {
            let tp = string_downcase((head(al_at(tr, 1))).to_string());
            let tg = head(al_at(bi, 1));
            let after = tail(tail(tail(d)));
            cons(
                head(d),
                cons(
                    head(tail(d)),
                    cons(
                        xae_subst_param_types(nth(2, d), tp, tg, None),
                        if (al_truthy(&(xae_return_arrow_p(after))) && pairp(tail(after))) {
                            cons(head(after), cons(xae_subst_tparam(head(tail(after)), tp, tg), tail(tail(after))))
                        } else {
                            after
                        }
                    )
                )
            )
        }
    }
}

/// The `(def m ...)` method item of an impl named `m` (by base name), or nil.
pub fn xae_t21n_item_def(items: Val, m: String) -> Val {
    if (!pairp(items)) {
        None
    } else if al_truthy(&({
        let it = head(items);
        if pairp(it) {
            if al_truthy(&(xae_impl_def_head_p(head(it)))) {
                (
                    pairp(tail(it)) &&
                    (
                        symbolp(head(tail(it))) &&
                        (
                            (!head(tail(it)).is_none()) &&
                            (xae_base_name(string_downcase(head(tail(it)).to_string())) == xae_base_name(m))
                        )
                    )
                )
            } else {
                None
            }
        } else {
            None
        }
    })) {
        head(items)
    } else {
        xae_t21n_item_def(tail(items), m)
    }
}

/// Rewrites a call of constrained generic `h`: a type-parameter binding that mentions a newtype selects a
/// specialization whose body resolves trait calls at those types, as the compiler's monomorphizer does.
pub fn xae_t21n_gcall(h: String, e: Val, args: Val, env: Val, cx: Val) -> Val {
    let sargs = xae_t21n_exs(args, env, cx, None);
    let g = xae_t21n_gspec(h, xae_t21n_tys(args, env, cx, None), cx);
    cons((if g.is_none() { head(e) } else { g }), sargs)
}

/// Specialization callee of constrained generic `h` at argument types `atys`, when the type-parameter binding they
/// give mentions an erased head (nil otherwise, or when the argument count differs from the signature). The binding is
/// matched argument by argument (xae-t21n-gmatch: an unknown or mismatched argument binds nothing but leaves the others,
/// and an `any` argument binds `any`, as the compiler infers it). When it, or the argument types alone, mention an
/// erased head (`(? str)` or `(Id str)` at a parameter `(? b)` or `(Id b)`, which cannot show the `str` it binds at run
/// time), every bound parameter is checked against the generic's constraints (xae-t21n-gen-cs-chk), as the compiler
/// checks the instantiation; inside a template, a binding over the template's own type variables must be entailed by
/// their bounds (xae-t21n-ent-open), as in the compiler's check copy. Only a complete binding that mentions an erased
/// head specializes (its header keeps the constraints of the parameters still dispatched at run time,
/// xae-t21n-ghdr-tps); otherwise the template's run-time dispatch sees the elements.
pub fn xae_t21n_gspec(h: String, atys: Val, cx: Val) -> Val {
    let sig = (al_at(cx, 2)).get(h);
    let tps = al_at(sig, 1);
    let ptys = al_at(sig, 2);
    if (!(xae_proper_list_len_loop(atys, 0) == xae_proper_list_len_loop(ptys, 0))) {
        None
    } else {
        let (ok, b) = xae_t21n_gmatch(ptys, atys, xae_tparam_set(tps, HashMap::new()), al_at(al_at(cx, 0), 0), true, HashMap::new());
        let bl = (if al_truthy(&(ok)) { xae_t21n_binds_list(tps, b, None) } else { None });
        let bc = xae_t21n_fill_unbound(tps, b);
        let _ab = if (!((al_at(cx, 6)).is_none())) {
            xae_t21n_gcs_walk(al_at(sig, 6), al_at(sig, 4), bc, (|trs, bt| {
                xae_t21n_ent_open(trs, bt, cx)
            }))
        } else {
            true
        };
        if (al_truthy(&(xae_t21n_ment_p(bl, al_at(cx, 1)))) ||
            al_truthy(&(xae_t21n_ment_p(atys, al_at(cx, 1))))) {
            xae_t21n_gen_cs_chk(al_at(sig, 6), al_at(sig, 4), bc, cx);
            if al_truthy(&(xae_t21n_ment_p(bl, al_at(cx, 1)))) {
                string_to_symbol(xae_t21n_spec_name("g", h, bl))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Binding `b` with each type parameter of `tps` it leaves unbound mapped to the unknown type `__xae_b_unbound`, which
/// every check skips: a `:where` constraint substituted with it keeps no bare parameter name, which could otherwise
/// read as a type variable of the caller.
pub fn xae_t21n_fill_unbound(tps: Val, b: Val) -> Val {
    if (!pairp(tps)) {
        b
    } else if b.contains_key(head(tps)) {
        xae_t21n_fill_unbound(tail(tps), b)
    } else {
        xae_t21n_fill_unbound(tail(tps), map_put(b, head(tps), sym("__xae_b_unbound")))
    }
}

/// Binding of a constrained generic's type parameters `tpset` from its parameter types `ps` and argument types `as`,
/// matched pair by pair (xae-t21n-gmatch-1) so one unknown (nil) or mismatched argument binds nothing and drops no other
/// argument's binding. Returns `(values ok binding)`, `ok` when every pair matched.
pub fn xae_t21n_gmatch(ps: Val, as_: Val, tpset: Val, smap: Val, ok: bool, b: Val) -> Val {
    if (!pairp(ps)) {
        (ok, b)
    } else {
        let (ok1, b1) = xae_t21n_gmatch_1(head(ps), head(as_), tpset, smap, b);
        xae_t21n_gmatch(tail(ps), tail(as_), tpset, smap, (if al_truthy(&(ok)) { ok1 } else { None }), (if al_truthy(&(ok1)) { b1 } else { b }))
    }
}

/// xae-t15-match-ty of parameter type `p` at argument type `a`, except where `any` meets a type parameter, which
/// binds as the compiler's inference does (the first argument type reaching it wins): an unbound one met at a type
/// mentioning `any` (`any`, `(? any)`, or `any` inside `(Id any)` or `(pair (Id i64) any)`) binds that type, and a bound
/// one keeps its binding at a later type consistent with it when either mentions `any` (xae-t21n-gcons-p; the pattern
/// matcher would compare them as plain types, or leave `any` unbound and skip its constraints). Any other parameter type
/// is matched with such bindings substituted and `(? any)` read as `any`, so `(? c)` at `c := any` accepts an `i64`.
/// A failed pair keeps `b`.
pub fn xae_t21n_gmatch_1(p: Val, a: Val, tpset: Val, smap: Val, b: Val) -> Val {
    let pn = xae_t21n_norm(xae_t21n_unalias(p, smap, 0));
    if (!(al_truthy(&(xae_t21n_any_p(a))) || al_truthy(&(xae_t21n_anyb_p(pn, b))))) {
        xae_t15_match_ty(p, a, tpset, smap, b)
    } else if (symbolp(pn) && (!pn.is_none()) && tpset.contains_key(pn.to_string())) {
        if b.contains_key(pn.to_string()) {
            (xae_t21n_gcons_p(b.get(pn.to_string()), a, smap), b)
        } else {
            (true, map_put(b, pn.to_string(), a))
        }
    } else if (pairp(pn) &&
        pairp(a) &&
        al_truthy(&(xae_proper_list_p(pn))) &&
        al_truthy(&(xae_proper_list_p(a))) &&
        symbolp(head(pn)) &&
        (!head(pn).is_none()) &&
        al_eq(head(pn), head(a)) &&
        (pn.len() == a.len()) &&
        (!tpset.contains_key(head(pn).to_string())) &&
        (xae_t15_lookup_assoc(head(pn).to_string(), smap)).is_none() &&
        (!al_truthy(&(xae_t15_record_form_p(pn))))) {
        let (ok1, b1) = xae_t21n_gmatch(tail(pn), tail(a), tpset, smap, true, b);
        (ok1, (if al_truthy(&(ok1)) { b1 } else { b }))
    } else {
        let ps = xae_t21n_unopt(xae_t21n_anysub(pn, b));
        xae_t15_match_ty((if (ps == pn) { p } else { ps }), a, tpset, smap, b)
    }
}

/// True when normalized type `ty` mentions a type parameter that binding `b` binds to a type mentioning `any`.
pub fn xae_t21n_anyb_p(ty: Val, b: Val) -> bool {
    if (symbolp(ty) && (!ty.is_none())) {
        xae_t21n_any_p(al_map_get_or(b, ty.to_string(), None))
    } else if pairp(ty) {
        al_or(xae_t21n_anyb_p(head(ty), b), || xae_t21n_anyb_p(tail(ty), b))
    } else {
        None
    }
}

/// Normalized type `ty` with each type parameter that binding `b` binds to a type mentioning `any` replaced by it.
pub fn xae_t21n_anysub(ty: Val, b: Val) -> Val {
    if (symbolp(ty) &&
        (!ty.is_none()) &&
        al_truthy(&(xae_t21n_any_p(al_map_get_or(b, ty.to_string(), None))))) {
        b.get(ty.to_string())
    } else if pairp(ty) {
        cons(xae_t21n_anysub(head(ty), b), xae_t21n_anysub(tail(ty), b))
    } else {
        ty
    }
}

/// Gradual consistency of argument type `a` with binding `bt`, as compiled code's argument check reads them: `any` and
/// `(? any)` (a nullable `any`) match any type at any depth, so `(f u (? any) 2)` and `(f u 2 (? any))` both run.
pub fn xae_t21n_gcons_p(bt: Val, a: Val, smap: Val) -> bool {
    let (ok, _b) = xae_t15_match_ty(xae_t21n_unopt(bt), xae_t21n_unopt(a), HashMap::new(), smap, HashMap::new());
    ok
}

/// Normalized type `ty` with every `(? any)` inside it read as `any`.
pub fn xae_t21n_unopt(ty: Val) -> Val {
    if (!(pairp(ty) && al_truthy(&(xae_proper_list_p(ty))))) {
        ty
    } else if (symbolp(head(ty)) &&
        (head(ty).to_string() == "?") &&
        (ty.len() == 2) &&
        al_eq(xae_t21n_unopt(head(tail(ty))), sym("any"))) {
        sym("any")
    } else {
        xae_t21n_unopt_list(ty, None)
    }
}

/// Maps `xae-t21n-unopt` over a list of types.
pub fn xae_t21n_unopt_list(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        xae_t21n_unopt_list(tail(xs), cons(xae_t21n_unopt(head(xs)), acc))
    }
}

/// True when normalized type `ty` mentions the type `any`.
pub fn xae_t21n_any_p(ty: Val) -> bool {
    if (symbolp(ty) && (!ty.is_none())) {
        al_eq(ty, sym("any"))
    } else if pairp(ty) {
        al_or(xae_t21n_any_p(head(ty)), || xae_t21n_any_p(tail(ty)))
    } else {
        None
    }
}

/// Checks a constrained generic's constraints at binding `b` as the compiler's `xa-tr-chk-impls` does, raising the
/// compiler's diagnostic for the first type without an impl (xae-t21n-impl-ok-p, through xae-t21n-gcs-walk).
pub fn xae_t21n_gen_cs_chk(cns: Val, wcons: Val, b: Val, cx: Val) -> bool {
    xae_t21n_gcs_walk(cns, wcons, b, (|trs, bt| {
        xae_t21n_trs_ok_p(trs, bt, cx, 0, true)
    }))
}

/// Walks a constrained generic's constraints at binding `b` (type-parameter name to normalized type), calling `chk` with
/// each trait list and the type it constrains: each `(tp trait ...)` entry of `cns` (inline and unary `:where`
/// constraints, lowercase), then each `:where` trait constraint on one type in `wcons` with the binding substituted.
/// True when every call is.
pub fn xae_t21n_gcs_walk(cns: Val, wcons: Val, b: Val, chk: Val) -> bool {
    if pairp(cns) {
        if al_truthy(&(if (!pairp(head(cns))) {
                true
            } else {
                chk(tail(head(cns)), al_map_get_or(b, head(head(cns)).to_string(), None))
            })) {
            xae_t21n_gcs_walk(tail(cns), wcons, b, chk)
        } else {
            None
        }
    } else if (!pairp(wcons)) {
        true
    } else if al_truthy(&({
        let w = head(wcons);
        (
            vecp(w) &&
            (
                al_eq(al_at(w, 0), sym("trait")) &&
                (
                    pairp(xae_t18b_strip_eff_args(al_at(w, 2))) &&
                    (tail(xae_t18b_strip_eff_args(al_at(w, 2)))).is_none()
                )
            )
        )
    })) {
        if al_truthy(&(chk(vec![al_at(head(wcons), 1)], xae_t21n_norm(xae_t15_subst_many(head(xae_t18b_strip_eff_args(al_at(head(wcons), 2))), b))))) {
            xae_t21n_gcs_walk(None, tail(wcons), b, chk)
        } else {
            None
        }
    } else {
        xae_t21n_gcs_walk(None, tail(wcons), b, chk)
    }
}

/// Rewrites `(pack-dyn spec expr)`: an operand whose parameterized impl binds an erased head (`(Box UserId)`,
/// `(list UserId)`) or has one as its constructor (`(Id i64)`, `(? i64)`) gets the marker list `(key-marker spec ...)` of
/// the specializations its vtable methods call (xae-t21n-pack-specs), as the compiler's monomorphized vtable does;
/// any other newtype or erased-constructor operand with its own impl gets the unforgeable impl-key marker, so its vtable
/// is built from that impl instead of the base type's. An operand type that mentions an erased head is checked first as
/// the compiler checks the pack (xae-t21n-chk-open-pack, then xae-t21n-chk-pack), so a marker always names a statically
/// verified instantiation, and one inside a template must be entailed there (xae-t21n-chk-entailed).
pub fn xae_t21n_pack(e: Val, args: Val, env: Val, cx: Val) -> Val {
    if (!(pairp(args) && pairp(tail(args)) && tail(tail(args)).is_none())) {
        cons(head(e), xae_t21n_exs(args, env, cx, None))
    } else {
        let sx = xae_t21n_ex(head(tail(args)), env, cx);
        let sp = xae_t18b_try_parse_dyn_spec(head(args));
        let d = (if sp.is_none() { None } else { xae_t21n_ty(head(tail(args)), env, cx) });
        let _ab = if ((!sp.is_none()) && al_truthy(&(xae_t21n_abs_ment_p(d, cx)))) {
            xae_t21n_chk_entailed(al_at(sp, 0), d, cx)
        } else {
            true
        };
        let _ck = if ((!sp.is_none()) && al_truthy(&(xae_t21n_chk_p(d, al_at(sp, 0), cx)))) {
            if al_truthy(&(xae_t21n_chk_open_pack(sp, d, cx))) {
                xae_t21n_chk_pack(al_at(sp, 0), d, cx)
            } else {
                None
            }
        } else {
            true
        };
        let k = (if sp.is_none() { "" } else { xae_t21n_pack_key(al_at(sp, 0), d, cx) });
        let ss = (if ((!sp.is_none()) && pairp(d)) { xae_t21n_pack_specs(al_at(sp, 0), d, cx) } else { None });
        if pairp(ss) {
            vec![
                head(e),
                head(args),
                sx,
                cons(string_to_symbol(concat(xae_t21n_key_pfx(), head(d).to_string())), ss)
            ]
        } else if (!(k == "")) {
            vec![head(e), head(args), sx, string_to_symbol(concat(xae_t21n_key_pfx(), k))]
        } else {
            vec![head(e), head(args), sx]
        }
    }
}

/// Impl key a `pack-dyn` of static type `d` must use for trait `tnm`, or "" to keep run-time resolution.
pub fn xae_t21n_pack_key(tnm: String, d: Val, cx: Val) -> String {
    if (symbolp(d) &&
        (!d.is_none()) &&
        (al_at(cx, 1)).contains_key(d.to_string()) &&
        al_truthy(&(xae_t21n_conc_impl_p(tnm, d.to_string(), al_map_get_or(al_at(al_at(cx, 0), 2), tnm, None))))) {
        d.to_string()
    } else if (pairp(d) &&
        symbolp(head(d)) &&
        (!head(d).is_none()) &&
        (al_at(cx, 1)).contains_key(head(d).to_string()) &&
        (al_at(cx, 3)).contains_key(concat(tnm, "|", head(d).to_string())) &&
        (!(al_truthy(&(xae_t21n_ment_p(tail(d), al_at(cx, 1))))))) {
        head(d).to_string()
    } else {
        ""
    }
}

/// Specializations the vtable of a `pack-dyn` at static type `d` = `(ctor arg ...)` calls: for trait `tnm` and each of
/// its supertraits with a parameterized impl `trait|ctor` whose type binding at `d` mentions an erased head (or whose
/// constructor is one), one per method with a template (xae-t21n-bdef). Nil when there is none, so the operand keeps
/// its impl-key marker or run-time resolution.
pub fn xae_t21n_pack_specs(tnm: String, d: Val, cx: Val) -> Val {
    if (!(symbolp(head(d)) && (!head(d).is_none()))) {
        None
    } else {
        xae_t21n_pack_tr_specs(vec![tnm], d, cx, HashMap::new(), None)
    }
}

/// Walks the trait names `trs` (supertraits appended, `vis` the traits seen) collecting method specializations at `d`.
/// A trait's binding `bl` (xae-t21n-tg-bind, so a parameter at an `any` argument binds `any` as for a direct call)
/// emits them only when closed, mentioning no type variable of the enclosing unconstrained generic (slot 5) and none of
/// the enclosing template (slot 6) outside an erased head, or when its impl constrains no element:
/// `xae-t18b-build-thunks` skips the run-time element check of a specialized slot, so every one must name a statically
/// verified instantiation (xae-t21n-pack-cs-ok-p). A template's `(pack-dyn W x)` for an `x` of type `(? b)` therefore
/// keeps the impl-key marker, whose run-time check sees the element `b` stands for; an erased `(? (Id b))` element
/// cannot be seen and is resolved statically (entailed by the template's bounds, xae-t21n-chk-entailed). A binding that
/// mixes both, `((Id a) b)` for an `x` of type `(pair (Id a) b)`, specializes (the erased element must dispatch at
/// `(Id a)`) and adds a check marker naming the impl parameters bound to such bare template variables
/// (xae-t21n-bare-tps), whose elements the specialized slots still check at run time (xae-t21n-pack-slot-chk).
pub fn xae_t21n_pack_tr_specs(trs: Val, d: Val, cx: Val, vis: Val, acc: Val) -> Val {
    if (!pairp(trs)) {
        reverse(acc)
    } else if vis.contains_key(head(trs)) {
        xae_t21n_pack_tr_specs(tail(trs), d, cx, vis, acc)
    } else {
        let tn = head(trs);
        let tr = (al_at(al_at(cx, 0), 1)).get(tn);
        let hn = head(d).to_string();
        let bi = (al_at(cx, 3)).get(concat(tn, "|", hn));
        let bl = if bi.is_none() {
            None
        } else {
            {
                let (ok, b) = xae_t21n_tg_bind(bi, d, cx);
                if al_truthy(&(ok)) {
                    xae_t21n_binds_list(al_at(bi, 0), b, None)
                } else {
                    None
                }
            }
        };
        xae_t21n_pack_tr_specs(append((if tr.is_none() { None } else { xae_t21n_sup_names(al_at(tr, 3), None) }), tail(trs)), d, cx, map_put(vis, tn, true), if ((!tr.is_none()) &&
                (!bl.is_none()) &&
                (al_truthy(&(xae_t21n_ment_p(bl, al_at(cx, 1)))) || (al_at(cx, 1)).contains_key(hn)) &&
                ((!(al_truthy(&(xae_t21n_open_p(bl, al_at(cx, 5)))) ||
                        (al_truthy(&(xae_t21n_abs_ment_p(bl, cx))) &&
                            (!(al_truthy(&(xae_t21n_ment_p(bl, al_at(cx, 1))))))))) ||
                    al_truthy(&(xae_t21n_cs_free_p(al_at(bi, 4))))) &&
                al_truthy(&(xae_t21n_pack_cs_ok_p(al_at(bi, 4), xae_t21n_zip(al_at(bi, 0), bl, HashMap::new()), cx)))) {
            {
                let ms = xae_t21n_pack_m_specs(al_at(tr, 2), bi, tn, hn, bl, cx, acc);
                let cps = if al_truthy(&(xae_t21n_cs_free_p(al_at(bi, 4)))) {
                    None
                } else {
                    xae_t21n_bare_tps(al_at(bi, 0), bl, cx, None)
                };
                if (al_eq(ms, acc) || (!pairp(cps))) {
                    ms
                } else {
                    cons(string_to_symbol(xae_t21n_spec_name("c", concat(tn, " ", hn), cps)), ms)
                }
            }
        } else {
            acc
        })
    }
}

/// Names of the impl parameters `tps` whose binding in `bl` mentions a type variable of the enclosing template (slot 6)
/// and no erased head, so a run-time element check sees exactly the value it stands for.
pub fn xae_t21n_bare_tps(tps: Val, bl: Val, cx: Val, acc: Val) -> Val {
    if (!(pairp(tps) && pairp(bl))) {
        reverse(acc)
    } else {
        xae_t21n_bare_tps(tail(tps), tail(bl), cx, if (al_truthy(&(xae_t21n_abs_ment_p(head(bl), cx))) &&
                (!(al_truthy(&(xae_t21n_ment_p(head(bl), al_at(cx, 1))))))) {
            cons(string_downcase(head(tps).to_string()), acc)
        } else {
            acc
        })
    }
}

/// Prefix of the check markers among a `pack-dyn` operand's specializations (kind "c", never generated as a definition).
pub fn xae_t21n_chk_pfx() -> String {
    concat(xae_t21n_spec_pfx(), "c:")
}

/// Run-time element check of a specialized `pack-dyn` vtable slot (called by `xae-t18b-build-thunks`): when `specs`
/// holds the check marker of trait `otr`'s parameterized impl under key `key` (xae-t21n-pack-tr-specs), the impl's
/// element constraints at the parameters it names are checked at value `v` as xae-trait-par-chk checks them, every other
/// position (an erased element, verified statically) being skipped. True when there is no such marker.
pub fn xae_t21n_pack_slot_chk(specs: Val, otr: String, key: String, v: Val, smap: Val) -> bool {
    if (!pairp(specs)) {
        true
    } else if (!(al_truthy(&(xae_str_pfx_p(head(specs).to_string(), xae_t21n_chk_pfx()))))) {
        xae_t21n_pack_slot_chk(tail(specs), otr, key, v, smap)
    } else {
        let pr = xae_t21n_spec_parse(head(specs).to_string());
        let par = smap.get(xae_impl_par_key(otr, key));
        if (!(al_at(pr, 1) == concat(otr, " ", key))) {
            xae_t21n_pack_slot_chk(tail(specs), otr, key, v, smap)
        } else if par.is_none() {
            true
        } else {
            xae_t21n_par_chk_at(al_at(par, 0), v, al_at(par, 1), xae_t21n_trs_only(al_at(par, 1), al_at(par, 2), al_at(pr, 2), None), otr, key, smap)
        }
    }
}

/// The per-position trait lists `trss` of a parameterized impl's element constraints with every position not named in
/// `ps` emptied (no check there).
pub fn xae_t21n_trs_only(names: Val, trss: Val, ps: Val, acc: Val) -> Val {
    if (!(pairp(names) && pairp(trss))) {
        reverse(acc)
    } else {
        xae_t21n_trs_only(tail(names), tail(trss), ps, cons((if al_truthy(&(xae_t21n_str_mem_p(head(names), ps))) { head(trss) } else { None }), acc))
    }
}

/// True when string `s` is an element of the list of strings `xs`.
pub fn xae_t21n_str_mem_p(s: String, xs: Val) -> bool {
    if pairp(xs) {
        (if (s == head(xs)) { true } else { xae_t21n_str_mem_p(s, tail(xs)) })
    } else {
        None
    }
}

/// xae-trait-par-chk's descriptor walk of value `v` for an impl of constructor kind `kind` at positions `names` with
/// trait lists `trss`, without its supertrait pass (each supertrait's slot is checked on its own).
pub fn xae_t21n_par_chk_at(kind: String, v: Val, names: Val, trss: Val, tr: String, key: String, smap: Val) -> bool {
    if (kind == "list") {
        xae_trait_desc_chk(v, cons(sym("list"), 0), names, trss, tr, key, smap)
    } else if ((kind == "vec") || (kind == "pvec")) {
        xae_trait_desc_chk(v, cons(sym("vec"), 0), names, trss, tr, key, smap)
    } else if (kind == "?") {
        xae_trait_desc_chk(v, cons(sym("opt"), 0), names, trss, tr, key, smap)
    } else if (kind == "pair") {
        xae_trait_desc_chk(v, cons(sym("pair"), cons(0, 1)), names, trss, tr, key, smap)
    } else {
        xae_trait_user_par_chk(v, key, names, trss, tr, smap)
    }
}

/// True when every constraint of a parameterized impl's raw constraint list `cs` holds at binding `bm`: the inline
/// `(tp Trait ...)` entries and the `:where` constraints, each bound type checked to any depth (newtype or not,
/// structured ones through their own parameterized impls, xae-t21n-cs-ok-p); a failing one raises the compiler's
/// diagnostic (as the compiler rejects the instantiation).
pub fn xae_t21n_pack_cs_ok_p(cs: Val, bm: Val, cx: Val) -> bool {
    xae_t21n_cs_ok_p(cs, bm, cx, 0, true)
}

/// Lowercase trait names of raw `(Super a)` supertrait entries.
pub fn xae_t21n_sup_names(es: Val, acc: Val) -> Val {
    if (!pairp(es)) {
        reverse(acc)
    } else if (pairp(head(es)) && symbolp(head(head(es))) && (!head(head(es)).is_none())) {
        xae_t21n_sup_names(tail(es), cons(string_downcase(head(head(es)).to_string()), acc))
    } else {
        xae_t21n_sup_names(tail(es), acc)
    }
}

/// Specialization symbols, at binding `bl`, of the methods `ms` (T15 `#(name ptys ret)` descriptors) of trait `tn`
/// that parameterized impl `bi` over constructor `hn` defines or inherits.
pub fn xae_t21n_pack_m_specs(ms: Val, bi: Val, tn: String, hn: String, bl: Val, cx: Val, acc: Val) -> Val {
    if (!pairp(ms)) {
        acc
    } else {
        xae_t21n_pack_m_specs(tail(ms), bi, tn, hn, bl, cx, if (xae_t21n_bdef(bi, tn, al_at(head(ms), 0), cx)).is_none() {
            acc
        } else {
            cons(
                string_to_symbol(xae_t21n_spec_name("b", concat(tn, " ", hn, " ", al_at(head(ms), 0)), bl)),
                acc
            )
        })
    }
}

/// Unforgeable local `xae-t21n-step-ty` binds the value a `->>` pipeline threads into a step.
pub fn xae_t21n_thr_name() -> String {
    "__xae_b_t21n_thr"
}

/// Rewrites the steps of a `->>` pipeline whose prior value has static type `ct`: a trait-method step receiving it
/// resolves like a direct call, a constrained-generic step instantiated at a newtype becomes its specialization
/// (xae-t21n-gspec), and the step's result type (a trait method's declared result, else xae-t21n-step-ty) feeds the
/// next step.
pub fn xae_t21n_steps(steps: Val, ct: Val, env: Val, cx: Val, acc: Val) -> Val {
    if (!pairp(steps)) {
        reverse(acc)
    } else {
        let s = head(steps);
        let hd = (if (symbolp(s) && (!s.is_none())) { s } else { (if (pairp(s) && al_truthy(&(xae_proper_list_p(s))) && symbolp(head(s)) && (!head(s).is_none())) { head(s) } else { None }) });
        let h = (if hd.is_none() { "" } else { string_downcase(hd.to_string()) });
        let sargs0 = (if pairp(s) { tail(s) } else { None });
        let sargs = (if pairp(s) { xae_t21n_exs(sargs0, env, cx, None) } else { None });
        let glob = ((!(h == "")) && (!env.contains_key(h)));
        let tc = if (al_truthy(&(glob)) && al_truthy(&(xae_t21n_sp_method_p(h, cx)))) {
            xae_t21n_step_call(h, sargs0, ct, env, cx)
        } else {
            None
        };
        let gs = if (al_truthy(&(glob)) && tc.is_none() && (al_at(cx, 2)).contains_key(h)) {
            xae_t21n_gspec(h, append(xae_t21n_tys(sargs0, env, cx, None), vec![ct]), cx)
        } else {
            None
        };
        let callee = (if tc.is_none() { gs } else { head(tc) });
        xae_t21n_steps(tail(steps), (if tc.is_none() { xae_t21n_step_ty(s, ct, env, cx) } else { tail(tc) }), env, cx, cons(
            (if (!callee.is_none()) { (if pairp(s) { cons(callee, sargs) } else { callee }) } else { (if pairp(s) { (if hd.is_none() { xae_t21n_exs(s, env, cx, None) } else { cons(hd, sargs) }) } else { s }) }),
            acc
        ))
    }
}

/// Static type of the `->>` step `s` (a function symbol or a call form) applied to a threaded value of type `ct`: the
/// step call with that value appended as its last operand, typed with the value bound to an unforgeable local.
pub fn xae_t21n_step_ty(s: Val, ct: Val, env: Val, cx: Val) -> Val {
    let v = string_to_symbol(xae_t21n_thr_name());
    let env2 = map_put(env, xae_t21n_thr_name(), ct);
    if (symbolp(s) && (!s.is_none())) {
        xae_t21n_ty(vec![s, v], env2, cx)
    } else if (pairp(s) && al_truthy(&(xae_proper_list_p(s))) && symbolp(head(s)) && (!head(s).is_none())) {
        xae_t21n_ty(append(s, vec![v]), env2, cx)
    } else {
        None
    }
}

/// Resolution of one trait-method `->>` step `(m a ...)` threaded with a value of type `ct`: `(callee-or-nil . result-type)`.
pub fn xae_t21n_step_call(h: String, sargs0: Val, ct: Val, env: Val, cx: Val) -> Val {
    let t15 = al_at(cx, 0);
    let msig = (al_at(t15, 3)).get(h);
    let tnm = al_at(msig, 0);
    let tp = string_downcase((head(al_at((al_at(t15, 1)).get(tnm), 1))).to_string());
    let ptys = al_at(msig, 2);
    let k = xae_proper_list_len_loop(sargs0, 0);
    let si = xae_t21n_self_idx(ptys, tp, 0);
    if ((si < 0) || (!(al_wrap((k + 1)) == xae_proper_list_len_loop(ptys, 0)))) {
        cons(None, None)
    } else {
        let d = (if (si == k) { ct } else { xae_t21n_ty(nth(si, sargs0), env, cx) });
        cons(
            xae_t21n_disp(tnm, al_at(msig, 1), d, cx),
            if (d.is_none() || (al_at(msig, 3)).is_none()) {
                None
            } else {
                xae_t21n_norm(xae_t15_subst_many(al_at(msig, 3), map_put(HashMap::new(), tp, d)))
            }
        )
    }
}

/// Unforgeable name of the specialization of template `id` at type binding `bl` (kind "g": constrained generic `id`;
/// kind "b": the method `"<trait> <ctor> <method>"` of a parameterized impl). The template name is length-prefixed
/// and the binding printed last, so `xae-t21n-spec-parse` recovers all three.
pub fn xae_t21n_spec_name(kind: String, id: String, bl: Val) -> String {
    concat(xae_t21n_spec_pfx(), kind, ":", id.len().to_string(), ":", id, ":", xae_format_sexp(bl))
}

/// Parses a specialization name into `#(kind id binding)`.
pub fn xae_t21n_spec_parse(s: String) -> Val {
    let p = xae_t21n_spec_pfx().len();
    let c = string_find(s, ":", al_wrap((p + 2)));
    let n = ((&s[al_wrap((p + 2))..c] /* approximate: byte-string sub, panics off a UTF-8 boundary */) as i64);
    let b = al_wrap((al_wrap((c + 1)) + n));
    vec![
        (&s[p..al_wrap((p + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
        (&s[al_wrap((c + 1))..b] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
        head(parse_lisp((&s[al_wrap((b + 1))..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
    ]
}

/// Collects into set `acc` every specialization name referenced in the work list `stk` of form trees (check markers,
/// xae-t21n-chk-pfx, name no definition).
pub fn xae_t21n_scan(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if pairp(x) {
            xae_t21n_scan(cons(head(x), cons(tail(x), rem)), acc)
        } else if (symbolp(x) &&
            (!x.is_none()) &&
            al_truthy(&(xae_str_pfx_p(x.to_string(), xae_t21n_spec_pfx()))) &&
            (!(al_truthy(&(xae_str_pfx_p(x.to_string(), xae_t21n_chk_pfx())))))) {
            xae_t21n_scan(rem, map_put(acc, x.to_string(), true))
        } else {
            xae_t21n_scan(rem, acc)
        }
    }
}

/// Names of `ks` not yet in `done`.
pub fn xae_t21n_new_keys(ks: Val, done: Val, acc: Val) -> Val {
    if (!pairp(ks)) {
        reverse(acc)
    } else if done.contains_key(head(ks)) {
        xae_t21n_new_keys(tail(ks), done, acc)
    } else {
        xae_t21n_new_keys(tail(ks), done, cons(head(ks), acc))
    }
}

/// Generates, round by round, every specialization reachable from the names in set `todo`; a chain deeper than the
/// compiler's monomorphization cap (16) fails with its diagnostic.
pub fn xae_t21n_specs(todo: Val, d: i64, cx: Val, done: Val, acc: Val) -> Val {
    let ks = xae_t21n_new_keys(map_keys(todo), done, None);
    if (!pairp(ks)) {
        reverse(acc)
    } else if (d > 16) {
        xae_raise(concat("Type error: trait specialization depth exceeded while instantiating ", al_at(xae_t21n_spec_parse(head(ks)), 1)))
    } else {
        let defs = xae_t21n_gen_all(ks, cx, None);
        xae_t21n_specs(xae_t21n_scan(defs, HashMap::new()), al_wrap((d + 1)), cx, xae_t21n_name_set(ks, done), append(reverse(defs), acc))
    }
}

/// Generates the specialization definitions named by `ks`.
pub fn xae_t21n_gen_all(ks: Val, cx: Val, acc: Val) -> Val {
    if (!pairp(ks)) {
        reverse(acc)
    } else {
        xae_t21n_gen_all(tail(ks), cx, cons(xae_t21n_gen(head(ks), cx), acc))
    }
}

/// Binding map of type-parameter names `tps` to the types of `bl`.
pub fn xae_t21n_zip(tps: Val, bl: Val, acc: Val) -> Val {
    if ((!pairp(tps)) || (!pairp(bl))) {
        acc
    } else {
        xae_t21n_zip(tail(tps), tail(bl), map_put(acc, string_downcase(head(tps).to_string()), head(bl)))
    }
}

/// Header parameters of a `"g"` specialization at binding `bm`: the generic's type and effect parameters `xs`, each
/// inline constraint `(tp Trait ...)` kept for a parameter bound to a type that mentions no erased head (its calls
/// still dispatch at run time, so the entry check and the definition audit need it) and dropped for one bound at an
/// erased head (the specialization resolves its trait calls statically); `:where` and what follows are dropped.
pub fn xae_t21n_ghdr_tps(xs: Val, bm: Val, cx: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else if (symbolp(head(xs)) &&
        (!head(xs).is_none()) &&
        (string_downcase(head(xs).to_string()) == ":where")) {
        reverse(acc)
    } else if (symbolp(head(xs)) && (!head(xs).is_none())) {
        xae_t21n_ghdr_tps(tail(xs), bm, cx, cons(head(xs), acc))
    } else if (pairp(head(xs)) && symbolp(head(head(xs))) && (!head(head(xs)).is_none())) {
        xae_t21n_ghdr_tps(tail(xs), bm, cx, cons(
            if al_truthy(&(xae_t21n_ment_p(al_map_get_or(bm, string_downcase(head(head(xs)).to_string()), None), al_at(cx, 1)))) {
                head(head(xs))
            } else {
                head(xs)
            },
            acc
        ))
    } else {
        xae_t21n_ghdr_tps(tail(xs), bm, cx, acc)
    }
}

/// Splits `"<trait> <ctor> <method>"` at its spaces.
pub fn xae_t21n_split3(s: String) -> Val {
    let i = string_find(s, " ", 0);
    let j = string_find(s, " ", al_wrap((i + 1)));
    vec![
        (&s[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
        (&s[al_wrap((i + 1))..j] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
        (&s[al_wrap((j + 1))..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    ]
}

/// Builds one specialization `(def (name tp ...) params ... body)` whose body is rewritten at its type binding (renamed
/// apart from the template's own type parameters, xae-t21n-uncap).
pub fn xae_t21n_gen(name: String, cx: Val) -> Val {
    let pr = xae_t21n_spec_parse(name);
    let bl = al_at(pr, 2);
    if (al_at(pr, 0) == "g") {
        let sig = (al_at(cx, 2)).get(al_at(pr, 1));
        let f = al_at(sig, 5);
        xae_t21n_spec_def(string_to_symbol(name), xae_t21n_ghdr_tps(tail(head(tail(f))), xae_t21n_zip(al_at(sig, 1), bl, HashMap::new()), cx, None), f, vec![
            al_at(cx, 0),
            al_at(cx, 1),
            al_at(cx, 2),
            al_at(cx, 3),
            xae_t21n_zip(al_at(sig, 1), xae_t21n_uncap(bl, xae_t21n_low_set(al_at(sig, 1), HashMap::new())), HashMap::new()),
            HashMap::new(),
            None
        ])
    } else {
        let ps = xae_t21n_split3(al_at(pr, 1));
        let bi = (al_at(cx, 3)).get(concat(head(ps), "|", head(tail(ps))));
        xae_t21n_spec_def(string_to_symbol(name), xae_t21n_syms(al_at(bi, 0), None), xae_t21n_bdef(bi, head(ps), nth(2, ps), cx), vec![
            al_at(cx, 0),
            al_at(cx, 1),
            al_at(cx, 2),
            al_at(cx, 3),
            xae_t21n_zip(al_at(bi, 0), xae_t21n_uncap(bl, xae_t21n_low_set(al_at(bi, 0), HashMap::new())), HashMap::new()),
            HashMap::new(),
            None
        ])
    }
}

/// Type binding `ty` with every symbol in set `ks` (the specialized template's own type parameters) renamed apart as
/// `__xae_b_tv:<name>`. Such a symbol is a type variable of the template whose body asked for the specialization (the
/// binding is open over it), and the body's environment holds its types already substituted (xae-t21n-decl-ty) while
/// xae-t21n-ty substitutes again: `a` bound to `(? a)` would grow `(? (? a))` without end. The renamed variable stays
/// an unknown type, left to run-time dispatch as before.
pub fn xae_t21n_uncap(ty: Val, ks: Val) -> Val {
    if (symbolp(ty) && (!ty.is_none()) && ks.contains_key(string_downcase(ty.to_string()))) {
        string_to_symbol(concat("__xae_b_tv:", string_downcase(ty.to_string())))
    } else if pairp(ty) {
        cons(xae_t21n_uncap(head(ty), ks), xae_t21n_uncap(tail(ty), ks))
    } else {
        ty
    }
}

/// Set of the lowercase names of `xs` (symbols or strings).
pub fn xae_t21n_low_set(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        acc
    } else {
        xae_t21n_low_set(tail(xs), map_put(acc, string_downcase(head(xs).to_string()), true))
    }
}

/// Symbols of a list of names.
pub fn xae_t21n_syms(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        xae_t21n_syms(tail(xs), cons(string_to_symbol(head(xs)), acc))
    }
}

/// Renames template definition `f` to `nm` (generic over `tps`) after rewriting its body under `cx`.
pub fn xae_t21n_spec_def(nm: Val, tps: Val, f: Val, cx: Val) -> Val {
    let g = xae_t21n_def(f, cx);
    cons(sym("def"), cons((if pairp(tps) { cons(nm, tps) } else { nm }), tail(tail(g))))
}

/// Pre-stamps, for each top-level concrete impl of a single-parameter trait at a newtype, the body of every default
/// method the impl inherits, keyed `trait|type|method` (the runtime builds that default with this body).
pub fn xae_t21n_dflts(forms: Val, cx: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else {
        let f = xae_unwrap_mod_top(head(forms));
        let args = (if pairp(f) { tail(f) } else { None });
        let hdr = if ((xae_top_head(f) == "impl") && pairp(args) && (!al_truthy(&(xae_t15_impl_par_form_p(args))))) {
            head(args)
        } else {
            None
        };
        let tnm = if (pairp(hdr) && symbolp(head(hdr)) && (!head(hdr).is_none())) {
            string_downcase(head(hdr).to_string())
        } else {
            ""
        };
        let tg = if (pairp(hdr) && pairp(tail(hdr)) && tail(tail(hdr)).is_none()) {
            head(tail(hdr))
        } else {
            None
        };
        let tr = (if (tnm == "") { None } else { (al_at(al_at(cx, 0), 1)).get(tnm) });
        xae_t21n_dflts(tail(forms), cx, if ((!tr.is_none()) &&
                symbolp(tg) &&
                (!tg.is_none()) &&
                (al_at(cx, 1)).contains_key(string_downcase(tg.to_string())) &&
                pairp(al_at(tr, 1)) &&
                (tail(al_at(tr, 1))).is_none()) {
            xae_t21n_dflt_ms(al_at(tr, 4), tnm, string_downcase((head(al_at(tr, 1))).to_string()), xae_t21n_norm(tg), tail(args), cx, acc)
        } else {
            acc
        })
    }
}

/// Pre-stamps the inherited defaults among `ds` (raw trait default forms) of one newtype impl with items `items`.
pub fn xae_t21n_dflt_ms(ds: Val, tnm: String, tp: String, tg: Val, items: Val, cx: Val, acc: Val) -> Val {
    if (!pairp(ds)) {
        acc
    } else {
        let d = head(ds);
        let m = if (pairp(tail(d)) && symbolp(head(tail(d))) && (!head(tail(d)).is_none())) {
            string_downcase(head(tail(d)).to_string())
        } else {
            ""
        };
        xae_t21n_dflt_ms(tail(ds), tnm, tp, tg, items, cx, if ((m == "") || (!((xae_t21n_item_def(items, m)).is_none())) || (!pairp(tail(tail(d))))) {
            acc
        } else {
            {
                let cx2 = vec![
                    al_at(cx, 0),
                    al_at(cx, 1),
                    al_at(cx, 2),
                    al_at(cx, 3),
                    map_put(HashMap::new(), tp, tg),
                    HashMap::new(),
                    None
                ];
                let after = tail(tail(tail(d)));
                let tail_2 = (if (pairp(after) && pairp(tail(after))) { tail(tail(after)) } else { None });
                let rest = if (pairp(tail_2) && al_truthy(&(xae_trait_cap_form_p(head(tail_2))))) {
                    tail(tail_2)
                } else {
                    tail_2
                };
                let (_ctrs, body) = xae_trait_split_ctrs(rest, None);
                map_put(acc, concat(tnm, "|", tg.to_string(), "|", m), xae_t21n_exs(body, xae_t21n_param_env(nth(2, d), HashMap::new(), cx2), cx2, None))
            }
        })
    }
}

/// Default method clause an impl inherits: `xae-trait-default-form`, with the body pre-stamped by T21A.6 when the impl
/// target is a newtype, so trait calls inside the inherited body resolve at the newtype as compiled code does.
pub fn xae_t21n_default_form(rec: Val, tp: String, tysym: Val, tname: String, ty: String, smap: Val) -> Val {
    let sb = al_map_get_or(al_map_get_or(smap, sym("__t21n_dflt"), HashMap::new()), concat(tname, "|", ty, "|", al_at(rec, 0)), None);
    if sb.is_none() {
        xae_trait_default_form(rec, tp, tysym)
    } else {
        append(
            vec![
                sym("def"),
                string_to_symbol(al_at(rec, 0)),
                xae_subst_param_types(al_at(rec, 1), tp, tysym, None),
                sym("->"),
                xae_subst_tparam(al_at(rec, 2), tp, tysym)
            ],
            append(al_at(al_at(rec, 7), 0), sb)
        )
    }
}

/// Impl key carried by a `pack-dyn` operand list's unforgeable third marker (a key-marker symbol, or the marker list
/// `(key-marker spec ...)` of xae-t21n-pack), or "" when it has none.
pub fn xae_t21n_pack_okey(args: Val) -> String {
    if (pairp(args) &&
        pairp(tail(args)) &&
        pairp(tail(tail(args))) &&
        tail(tail(tail(args))).is_none()) {
        let m = head(tail(tail(args)));
        if al_truthy(&(xae_t21n_key_sym_p(m))) {
            let s = m.to_string();
            (&s[xae_t21n_key_pfx().len()..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else if (pairp(m) &&
            al_truthy(&(xae_t21n_key_sym_p(head(m)))) &&
            al_truthy(&(xae_t21n_spec_syms_p(tail(m))))) {
            let s = head(m).to_string();
            (&s[xae_t21n_key_pfx().len()..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            ""
        }
    } else {
        ""
    }
}

/// True for an unforgeable `pack-dyn` impl-key marker symbol.
pub fn xae_t21n_key_sym_p(x: Val) -> bool {
    if symbolp(x) {
        (if (!x.is_none()) { xae_str_pfx_p(x.to_string(), xae_t21n_key_pfx()) } else { None })
    } else {
        None
    }
}

/// True when `xs` is a non-empty proper list of unforgeable specialization symbols.
pub fn xae_t21n_spec_syms_p(xs: Val) -> bool {
    if xs.is_none() {
        None
    } else if (!pairp(xs)) {
        None
    } else if (!(symbolp(head(xs)) &&
        (!head(xs).is_none()) &&
        al_truthy(&(xae_str_pfx_p(head(xs).to_string(), xae_t21n_spec_pfx()))))) {
        None
    } else if tail(xs).is_none() {
        true
    } else {
        xae_t21n_spec_syms_p(tail(xs))
    }
}

/// Specialization symbols of a `pack-dyn` operand list's marker list (xae-t21n-pack), or nil for any other operand list.
pub fn xae_t21n_pack_ospecs(args: Val) -> Val {
    if (xae_t21n_pack_okey(args) == "") {
        None
    } else {
        let m = head(tail(tail(args)));
        if pairp(m) {
            tail(m)
        } else {
            None
        }
    }
}

/// The specialization among `specs` of method `mnm` of trait `otr`'s parameterized impl under impl key `key` (the
/// method a vtable slot calls), or nil.
pub fn xae_t21n_pack_slot_fn(specs: Val, otr: String, key: String, mnm: String) -> Val {
    if (!pairp(specs)) {
        None
    } else if al_truthy(&({
        let pr = xae_t21n_spec_parse(head(specs).to_string());
        ((al_at(pr, 0) == "b") && (al_at(pr, 1) == concat(otr, " ", key, " ", mnm)))
    })) {
        head(specs)
    } else {
        xae_t21n_pack_slot_fn(tail(specs), otr, key, mnm)
    }
}

