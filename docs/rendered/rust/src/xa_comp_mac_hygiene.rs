// [Alien pure view (rust) | 175 fns, 0 structs | 0 effectful]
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

/// Tests whether an ASCII byte is a valid leading character for a module name segment (`A-Z`, `a-z`, `_`).
pub fn xa_mod_alpha_p(c: Val) -> Val {
    (((c >= 65) && (c <= 90)) || (((c >= 97) && (c <= 122)) || (c == 95)))
}

/// Tests whether an ASCII byte is valid after the first character of a module name segment (alphanumeric, `_`, `-`).
pub fn xa_mod_rest_p(c: Val) -> Val {
    al_or(xa_mod_alpha_p(c), || (((c >= 48) && (c <= 57)) || (c == 45)))
}

/// Tail-recursive character check over positions `1..n-1` of a single module name or alias segment.
pub fn xa_mod_valid_seg_loop(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else if al_truthy(&(xa_mod_rest_p(al_at(s, i)))) {
        xa_mod_valid_seg_loop(s, (i + 1), n)
    } else {
        None
    }
}

/// Validates a single module alias segment (1–64 chars, leading alpha/underscore, rest alphanumeric/`_`/`-`).
pub fn xa_mod_valid_seg_p(s: Val) -> Val {
    if stringp(s) {
        if (s.len() >= 1) {
            if (s.len() <= 64) {
                if al_truthy(&(xa_mod_alpha_p(al_at(s, 0)))) {
                    xa_mod_valid_seg_loop(s, 1, s.len())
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

/// Tail-recursive validator for dotted module names ensuring 1–8 non-empty valid segments separated by `.`.
pub fn xa_mod_valid_name_loop(s: Val, i: Val, n: Val, dotstart: Val, seg_cnt: Val) -> Val {
    if (i >= n) {
        ((i > dotstart) && (seg_cnt <= 8))
    } else {
        let c = al_at(s, i);
        if (c == 46) {
            if ((i == dotstart) || (seg_cnt >= 8)) {
                None
            } else {
                xa_mod_valid_name_loop(s, (i + 1), n, (i + 1), (seg_cnt + 1))
            }
        } else if (i == dotstart) {
            if al_truthy(&(xa_mod_alpha_p(c))) {
                xa_mod_valid_name_loop(s, (i + 1), n, dotstart, seg_cnt)
            } else {
                None
            }
        } else if al_truthy(&(xa_mod_rest_p(c))) {
            xa_mod_valid_name_loop(s, (i + 1), n, dotstart, seg_cnt)
        } else {
            None
        }
    }
}

/// Validates a module name string (1–64 chars, 1–8 dot-separated identifier segments).
pub fn xa_mod_valid_name_p(s: Val) -> Val {
    if stringp(s) {
        if (s.len() >= 1) {
            (if (s.len() <= 64) { xa_mod_valid_name_loop(s, 0, s.len(), 0, 1) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Tail-recursively locates the last `/` byte index in a symbol name (or `-1` if unqualified).
pub fn xa_mod_last_slash(s: Val, i: Val, last: Val) -> Val {
    if (i >= s.len()) {
        last
    } else {
        xa_mod_last_slash(s, (i + 1), (if (al_at(s, i) == 47) { i } else { last }))
    }
}

/// Fast-path scan checking whether top-level forms contain any `module` or `import` declarations.
pub fn xa_mod_has_forms_p(forms: Val) -> Val {
    if forms.is_none() {
        None
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "module") || (hn == "import")) {
                true
            } else {
                xa_mod_has_forms_p(tail(forms))
            }
        } else {
            xa_mod_has_forms_p(tail(forms))
        }
    }
}

/// Validates that a declared or exported identifier is a symbol without `/` and returns its lowercased name.
pub fn xa_mod_check_no_slash_sym(sym_2: Val, what: Val) -> Val {
    if symbolp(sym_2).is_none() {
        panic!("{}", concat("Module error: expected identifier for ", what));
    } else {
        let s = sym_2.to_string();
        if (string_find(s, "/", 0) >= 0) {
            panic!("{}", concat("Module error: identifier cannot contain '/': ", s));
        } else {
            string_downcase(s)
        }
    }
}

/// Lowercase name of a `(trait (Name a) ...)` declaration inside a module, rejecting a hand-written `/`.
pub fn xa_mod_trait_decl_name(f: Val, mname: Val) -> Val {
    let hdr = (if pairp(tail(f)) { nth(1, f) } else { None });
    if (pairp(hdr) && symbolp(head(hdr))) {
        xa_mod_check_no_slash_sym(head(hdr), concat("trait in module ", mname))
    } else {
        panic!("{}", concat("Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...) in module ", mname));
    }
}

/// Recognizes a Wave-T11 default method entry of a trait body, `(def le ((x a) (y a)) -> bool ...)` (also
/// spelled `defun`), whose member name is its second element and not its head. A trait method is always a
/// member of the trait, so the private `def-` and `defun-local` heads are not default method entries and
/// `xa-tr-chk-trait-entry` rejects a trait that uses one.
pub fn xa_mod_trait_def_entry_p(m: Val) -> Val {
    if pairp(m) {
        if symbolp(head(m)) {
            if (!head(m).is_none()) {
                if al_truthy(&(xa_tr_trait_def_head_p(string_downcase(head(m).to_string())))) {
                    (pairp(tail(m)) && (symbolp(nth(1, m)) && (!((nth(1, m)).is_none()))))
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

/// Lowercase method names a module trait declares, each a member of the module callable as `m/<method>`; a
/// default method contributes its own name (`le`), never the `def` head that introduces it, so a defaulted
/// method is exported, kept private and imported exactly as a declared one is. The `:super` clause and its
/// operand name no method and are skipped; a malformed method is left for the trait validator to report.
pub fn xa_mod_trait_method_names(ms: Val, mname: Val, acc: Val) -> Val {
    if pairp(ms).is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_tr_super_kw_p(head(ms)))) {
        xa_mod_trait_method_names((if pairp(tail(ms)) { tail(tail(ms)) } else { None }), mname, acc)
    } else {
        let m = head(ms);
        let _pv = xa_tr_chk_trait_entry(m, concat("in module ", mname));
        let mh = (if al_truthy(&(xa_mod_trait_def_entry_p(m))) { nth(1, m) } else { (if al_truthy(&(xa_trmp_assoc_entry_p(m))) { xa_nth_safe(1, m) } else { (if pairp(m) { head(m) } else { None }) }) });
        xa_mod_trait_method_names(tail(ms), mname, if (symbolp(mh) && (!mh.is_none())) {
            cons(xa_mod_check_no_slash_sym(mh, concat("trait method in module ", mname)), acc)
        } else {
            acc
        })
    }
}

/// Registers a module trait and its methods in the module definition table, so they are qualified, exported,
/// kept private and imported exactly as the module's functions and types are.
pub fn xa_mod_add_trait_defs(names: Val, defmap: Val) -> Val {
    if names.is_none() {
        defmap
    } else {
        xa_mod_add_trait_defs(tail(names), xa_avl_put(head(names), true, defmap))
    }
}

/// Maps each trait a module declares to its method names, so `(export Ord)` exports the trait's methods with it.
pub fn xa_mod_trait_exp_map(body: Val, mname: Val, acc: Val) -> Val {
    if body.is_none() {
        acc
    } else {
        let f = head(body);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (string_downcase(head(f).to_string()) == "trait") &&
            pairp(tail(f))) {
            xa_mod_trait_exp_map(tail(body), mname, xa_avl_put(
                xa_mod_trait_decl_name(f, mname),
                xa_mod_trait_method_names(tail(tail(f)), mname, None),
                acc
            ))
        } else {
            xa_mod_trait_exp_map(tail(body), mname, acc)
        }
    }
}

/// Extends an export list with the methods of every exported trait: exporting a trait exports the interface it
/// declares, while an unexported trait and its methods stay private to the module.
pub fn xa_mod_add_trait_exports(exps: Val, tmap: Val, acc: Val) -> Val {
    if exps.is_none() {
        reverse(acc)
    } else {
        let e = head(exps);
        let hit = xa_avl_get(e, tmap);
        let nacc = (if hit.is_none() { cons(e, acc) } else { xa_rev_prepend(tail(hit), cons(e, acc)) });
        xa_mod_add_trait_exports(tail(exps), tmap, nacc)
    }
}

/// Registers generated `<struct>-<field>` and `<struct>-with-<field>` names in a module's definition table, stopping
/// at an improper tail so the field validator (not a car of a non-pair) reports a malformed field list.
pub fn xa_mod_add_struct_defs(nstr: Val, fields: Val, defmap: Val) -> Val {
    if (!pairp(fields)) {
        defmap
    } else {
        let fnm = string_downcase(xa_mac_field_name(head(fields)).to_string());
        let __th_1 = defmap;
        let __th_2 = xa_avl_put(concat(nstr, concat("-", fnm)), true, __th_1);
        let __th_3 = xa_avl_put(concat(nstr, concat("-with-", fnm)), true, __th_2);
        xa_mod_add_struct_defs(nstr, tail(fields), __th_3)
    }
}

/// Registers generated `<variant>-<field>` accessor names in a module's definition table, stopping at an improper
/// tail so the post-expansion variant validator reports the malformed spec.
pub fn xa_mod_add_data_var_defs(vname: Val, fspecs: Val, defmap: Val) -> Val {
    if (!pairp(fspecs)) {
        defmap
    } else {
        let fnm = string_downcase(xa_mac_field_name(head(fspecs)).to_string());
        xa_mod_add_data_var_defs(vname, tail(fspecs), xa_avl_put(concat(vname, concat("-", fnm)), true, defmap))
    }
}

/// Registers ADT variant constructors, `<variant>-p` predicates, field accessors, and nullary/ctor tags for a module,
/// rejecting a `/` in a variant or field name (an improper variant list is left to the post-expansion `data` validator).
pub fn xa_mod_add_data_vars(tname: Val, vars: Val, defmap: Val, adtset: Val, mname: Val) -> Val {
    if (!pairp(vars)) {
        cons(defmap, adtset)
    } else {
        let v = head(vars);
        let vsym = (if symbolp(v) { v } else { (if pairp(v) { head(v) } else { None }) });
        let vn = xa_mod_check_no_slash_sym(vsym, concat("variant of ", tname));
        let fspecs = (if symbolp(v) { None } else { tail(v) });
        let _fchk = xa_mod_chk_no_slash_names(fspecs);
        let d1 = xa_avl_put(vn, true, xa_avl_put(concat(vn, "-p"), true, defmap));
        let d2 = xa_mod_add_data_var_defs(vn, fspecs, d1);
        let a1 = xa_avl_put(vn, (if fspecs.is_none() { sym("nullary") } else { sym("ctor") }), adtset);
        xa_mod_add_data_vars(tname, tail(vars), d2, a1, mname)
    }
}

/// Collects and validates bare symbol names from an `(export ...)` declaration inside a module.
pub fn xa_mod_add_exports_loop(syms: Val, mname: Val, exps: Val) -> Val {
    if syms.is_none() {
        exps
    } else {
        let nm = xa_mod_check_no_slash_sym(head(syms), concat("export in module ", mname));
        xa_mod_add_exports_loop(tail(syms), mname, cons(nm, exps))
    }
}

/// Prescans a module body to seed `typmap` with all declared struct, data, and type alias arities so single-field structs resolve forward type references.
pub fn xa_mod_prescan_types(body: Val, acc: Val) -> Val {
    if body.is_none() {
        acc
    } else {
        let f = head(body);
        if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "struct") || (hn == "defstruct") || (hn == "data") || (hn == "type")) {
                let hinfo = xa_parse_type_hdr(nth(1, f), "Type error");
                let tn = nth(0, hinfo);
                xa_mod_prescan_types(tail(body), xa_avl_put(tn, nth(1, hinfo), acc))
            } else {
                xa_mod_prescan_types(tail(body), acc)
            }
        } else {
            xa_mod_prescan_types(tail(body), acc)
        }
    }
}

/// Rejects a module-level `type`/`struct`/`data` name that is empty, starts with `!`, or is a builtin type name
/// (`i64`, `str`, `t`, `any`, ...): flattening would rebind it to `<mod>/<name>` in every importer's annotations.
pub fn xa_mod_chk_type_name(tname: Val, mname: Val) -> Val {
    if ((tname.len() == 0) || (al_at(tname, 0) == 33) || al_truthy(&(xa_builtin_type_name_p(tname)))) {
        panic!("{}", concat("Module error: cannot define builtin type name ", concat(tname, concat(" in module ", mname))));
    } else {
        true
    }
}

/// Counts elements of a type-parameter list when every element is a symbol, returning -1 otherwise.
pub fn xa_mod_sym_list_len(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else if (pairp(xs) && symbolp(head(xs)) && (!head(xs).is_none()) && (!(al_eq(head(xs), true)))) {
        xa_mod_sym_list_len(tail(xs), (acc + 1))
    } else {
        -1
    }
}

/// Non-throwing parser for a type header (`Name` or `(Name T ...)`) returning `(name . arity)` or nil.
pub fn xa_mod_try_type_hdr(hdr: Val) -> Val {
    if (symbolp(hdr) && (!hdr.is_none()) && (!(al_eq(hdr, true)))) {
        cons(string_downcase(hdr.to_string()), 0)
    } else if (pairp(hdr) && symbolp(head(hdr)) && (!head(hdr).is_none()) && (!(al_eq(head(hdr), true)))) {
        let n = xa_mod_sym_list_len(tail(hdr), 0);
        if (n >= 0) {
            cons(string_downcase(head(hdr).to_string()), n)
        } else {
            None
        }
    } else {
        None
    }
}

/// Non-throwing prescan of declared struct/data/type arities in a module body for cross-module import hints.
pub fn xa_mod_prescan_types_safe(body: Val, acc: Val) -> Val {
    if body.is_none() {
        acc
    } else {
        let f = head(body);
        if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "struct") || (hn == "defstruct") || (hn == "data") || (hn == "type")) {
                let hi = xa_mod_try_type_hdr(nth(1, f));
                if hi.is_none() {
                    xa_mod_prescan_types_safe(tail(body), acc)
                } else {
                    xa_mod_prescan_types_safe(tail(body), xa_avl_put(head(hi), tail(hi), acc))
                }
            } else {
                xa_mod_prescan_types_safe(tail(body), acc)
            }
        } else {
            xa_mod_prescan_types_safe(tail(body), acc)
        }
    }
}

/// Collects raw exported symbol names from one `(export ...)` clause without throwing on malformed items.
pub fn xa_mod_prescan_exp_syms(syms: Val, acc: Val) -> Val {
    if syms.is_none() {
        acc
    } else if (pairp(syms) && symbolp(head(syms))) {
        xa_mod_prescan_exp_syms(tail(syms), xa_avl_put(string_downcase(head(syms).to_string()), true, acc))
    } else if pairp(syms) {
        xa_mod_prescan_exp_syms(tail(syms), acc)
    } else {
        acc
    }
}

/// Walks a module body collecting all declared export names into an AVL set.
pub fn xa_mod_prescan_mod_exports(body: Val, acc: Val) -> Val {
    if body.is_none() {
        acc
    } else {
        let f = head(body);
        if (pairp(f) && symbolp(head(f)) && (string_downcase(head(f).to_string()) == "export")) {
            xa_mod_prescan_mod_exports(tail(body), xa_mod_prescan_exp_syms(tail(f), acc))
        } else {
            xa_mod_prescan_mod_exports(tail(body), acc)
        }
    }
}

/// Restricts a module's prescanned type arity map to the type names listed in its `(export ...)` clauses.
pub fn xa_mod_filter_exp_types(ks: Val, typmap: Val, expset: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        if (!((xa_sb_has_p(k, expset)).is_none())) {
            xa_mod_filter_exp_types(tail(ks), typmap, expset, xa_avl_put(k, tail(xa_avl_get(k, typmap)), acc))
        } else {
            xa_mod_filter_exp_types(tail(ks), typmap, expset, acc)
        }
    }
}

/// Pre-indexes every module's exported type names/arities so sibling `(import ...)` forms disambiguate 1-field structs.
pub fn xa_mod_prescan_mod_exptyps(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (string_downcase(head(f).to_string()) == "module") &&
            pairp(tail(f)) &&
            symbolp(nth(1, f)) &&
            al_truthy(&(xa_proper_list_p(f)))) {
            let mname = string_downcase((nth(1, f)).to_string());
            if (al_truthy(&(xa_mod_valid_name_p(mname))) && (xa_avl_get(mname, acc)).is_none()) {
                let body = tail(tail(f));
                let typs = xa_mod_prescan_types_safe(body, None);
                let exps = xa_mod_prescan_mod_exports(body, None);
                let exptyps = xa_mod_filter_exp_types(xa_avl_keys_stk(vec![typs], None), typs, exps, None);
                xa_mod_prescan_mod_exptyps(tail(forms), xa_avl_put(mname, exptyps, acc))
            } else {
                xa_mod_prescan_mod_exptyps(tail(forms), acc)
            }
        } else {
            xa_mod_prescan_mod_exptyps(tail(forms), acc)
        }
    }
}

/// Non-throwing option scan for `(import mod ...)` returning `(has-as has-only onlyset)` for field-type hints.
pub fn xa_mod_scan_imp_opts(opts: Val, hasas: Val, hasonly: Val, onlyset: Val) -> Val {
    if pairp(opts).is_none() {
        vec![hasas, hasonly, onlyset]
    } else {
        let kw = head(opts);
        if (!symbolp(kw)) {
            vec![true, None, None]
        } else {
            let ks = string_downcase(kw.to_string());
            if (ks == ":as") {
                if pairp(tail(opts)) {
                    xa_mod_scan_imp_opts(tail(tail(opts)), true, hasonly, onlyset)
                } else {
                    vec![true, None, None]
                }
            } else if (ks == ":only") {
                if (pairp(tail(opts)) && al_truthy(&(xa_proper_list_p(nth(1, opts))))) {
                    xa_mod_scan_imp_opts(tail(tail(opts)), hasas, true, xa_mod_prescan_exp_syms(nth(1, opts), onlyset))
                } else {
                    vec![true, None, None]
                }
            } else {
                vec![true, None, None]
            }
        }
    }
}

/// Copies exported type declarations from an unqualified imported module (optionally filtered by `:only`) into `stbl`.
pub fn xa_mod_put_imp_tdecls(ks: Val, typmap: Val, hasonly: Val, onlyset: Val, stbl: Val) -> Val {
    if ks.is_none() {
        stbl
    } else {
        let k = head(ks);
        if (al_truthy(&(hasonly)) && (xa_sb_has_p(k, onlyset)).is_none()) {
            xa_mod_put_imp_tdecls(tail(ks), typmap, hasonly, onlyset, stbl)
        } else {
            let ar = tail(xa_avl_get(k, typmap));
            xa_mod_put_imp_tdecls(tail(ks), typmap, hasonly, onlyset, xa_avl_put(concat("__typ_decl:", k), vec![true, ar, None], stbl))
        }
    }
}

/// Updates a module body's field-type declaration table when an unqualified `(import mod ...)` brings types in scope.
pub fn xa_mod_scan_imp_decls(impform: Val, mod_exptyps: Val, decls: Val) -> Val {
    if (al_truthy(&(xa_proper_list_p(impform))) && pairp(tail(impform)) && symbolp(nth(1, impform))) {
        let tname = string_downcase((nth(1, impform)).to_string());
        let mhit = xa_avl_get(tname, mod_exptyps);
        if mhit.is_none() {
            decls
        } else {
            let opts = xa_mod_scan_imp_opts(tail(tail(impform)), None, None, None);
            let hasas = nth(0, opts);
            let hasonly = nth(1, opts);
            let onlyset = nth(2, opts);
            let exptyps = tail(mhit);
            if al_truthy(&(hasas)) {
                decls
            } else {
                xa_mod_put_imp_tdecls(xa_avl_keys_stk(vec![exptyps], None), exptyps, hasonly, onlyset, decls)
            }
        }
    } else {
        decls
    }
}

/// Scans a `module` body to collect exports, local defs, type arities, and ADT constructors while forbidding
/// nested modules and a `/` in a definition, type, trait, variant or field name.
pub fn xa_mod_scan_body(body: Val, mname: Val, exps: Val, defmap: Val, typmap: Val, adtset: Val, field_decls: Val, mod_exptyps: Val) -> Val {
    if body.is_none() {
        vec![reverse(exps), defmap, typmap, adtset]
    } else {
        let f = head(body);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "module") {
                panic!("{}", "Module error: nested modules are not allowed");
            } else if (hn == "import") {
                xa_mod_scan_body(tail(body), mname, exps, defmap, typmap, adtset, xa_mod_scan_imp_decls(f, mod_exptyps, field_decls), mod_exptyps)
            } else if (hn == "export") {
                if xa_proper_list_p(f).is_none() {
                    panic!("{}", concat("Module error: invalid export form in module ", mname));
                } else {
                    xa_mod_scan_body(tail(body), mname, xa_mod_add_exports_loop(tail(f), mname, exps), defmap, typmap, adtset, field_decls, mod_exptyps)
                }
            } else if ((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) {
                let hdr = nth(1, f);
                let nm = if pairp(hdr) {
                    {
                        let hi = xa_parse_fn_hdr(hdr, "Function error");
                        xa_mod_check_no_slash_sym(head(hdr), concat(hn, " in module ", mname))
                    }
                } else {
                    xa_mod_check_no_slash_sym(hdr, concat(hn, " in module ", mname))
                };
                xa_mod_scan_body(tail(body), mname, exps, xa_avl_put(nm, true, defmap), typmap, adtset, field_decls, mod_exptyps)
            } else if (hn == "defmacro") {
                let nm = xa_mod_check_no_slash_sym(nth(1, f), concat(hn, " in module ", mname));
                xa_mod_scan_body(tail(body), mname, exps, xa_avl_put(nm, true, defmap), typmap, adtset, field_decls, mod_exptyps)
            } else if ((hn == "struct") || (hn == "defstruct")) {
                if pairp(tail(f)).is_none() {
                    panic!("{}", concat("Module error: invalid struct in module ", mname));
                } else {
                    let hinfo = xa_parse_type_hdr(nth(1, f), "Struct error");
                    let sname = nth(0, hinfo);
                    let _chk = if (string_find(sname, "/", 0) >= 0) {
                        panic!("{}", concat("Module error: struct name cannot contain '/': ", sname))
                    } else {
                        true
                    };
                    let _bchk = xa_mod_chk_type_name(sname, mname);
                    let _pchk = if al_truthy(&(xa_proper_list_p(f))) {
                        true
                    } else {
                        panic!("{}", "Struct error: malformed struct form")
                    };
                    let mp = xa_split_mod_prefix(sname);
                    let tpset = xa_str_list_to_avl(nth(2, hinfo), None);
                    let stbl = xa_mod_put_tdecls(xa_avl_keys_stk(vec![typmap], None), typmap, field_decls);
                    let fields = xa_mac_struct_fields_in_with(f, stbl, tpset);
                    let _fchk = xa_mod_chk_no_slash_names(fields);
                    let d0 = xa_avl_put(
                        sname,
                        true,
                        xa_avl_put(concat("make-", sname), true, xa_avl_put(concat(sname, "-p"), true, defmap))
                    );
                    let d1 = xa_mod_add_struct_defs(sname, fields, d0);
                    xa_mod_scan_body(tail(body), mname, exps, d1, xa_avl_put(sname, nth(1, hinfo), typmap), adtset, field_decls, mod_exptyps)
                }
            } else if (hn == "data") {
                if pairp(tail(f)).is_none() {
                    panic!("{}", concat("Module error: invalid data type in module ", mname));
                } else {
                    let hinfo = xa_parse_type_hdr(nth(1, f), "Data error");
                    let tname = nth(0, hinfo);
                    let _chk = if (string_find(tname, "/", 0) >= 0) {
                        panic!("{}", concat("Module error: data name cannot contain '/': ", tname))
                    } else {
                        true
                    };
                    let _bchk = xa_mod_chk_type_name(tname, mname);
                    let d0 = xa_avl_put(tname, true, xa_avl_put(concat(tname, "-p"), true, defmap));
                    let res = xa_mod_add_data_vars(tname, tail(tail(f)), d0, adtset, mname);
                    xa_mod_scan_body(tail(body), mname, exps, head(res), xa_avl_put(tname, nth(1, hinfo), typmap), tail(res), field_decls, mod_exptyps)
                }
            } else if (hn == "type") {
                if (xa_proper_list_p(f).is_none() || (!(xa_list_len(f) == 3))) {
                    panic!("{}", "Type error: expected (type Name Target)");
                } else {
                    let hinfo = xa_parse_type_hdr(nth(1, f), "Type error");
                    let tname = nth(0, hinfo);
                    let _chk = if (string_find(tname, "/", 0) >= 0) {
                        panic!("{}", concat("Module error: type alias name cannot contain '/': ", tname))
                    } else {
                        true
                    };
                    let _bchk = xa_mod_chk_type_name(tname, mname);
                    xa_mod_scan_body(tail(body), mname, exps, xa_avl_put(tname, true, defmap), xa_avl_put(tname, nth(1, hinfo), typmap), adtset, field_decls, mod_exptyps)
                }
            } else if (hn == "trait") {
                xa_mod_scan_body(tail(body), mname, exps, xa_mod_add_trait_defs(cons(xa_mod_trait_decl_name(f, mname), xa_mod_trait_method_names(tail(tail(f)), mname, None)), defmap), xa_trat_mod_assoc_types(f, typmap), adtset, field_decls, mod_exptyps)
            } else {
                xa_mod_scan_body(tail(body), mname, exps, defmap, typmap, adtset, field_decls, mod_exptyps)
            }
        } else {
            xa_mod_scan_body(tail(body), mname, exps, defmap, typmap, adtset, field_decls, mod_exptyps)
        }
    }
}

/// Verifies every symbol listed in `(export ...)` is actually defined in the module and builds its export AVL set.
pub fn xa_mod_verify_exports(exps: Val, defmap: Val, mname: Val, acc: Val) -> Val {
    if exps.is_none() {
        acc
    } else {
        let e = head(exps);
        if (xa_sb_has_p(e, defmap)).is_none() {
            panic!("{}", concat("Module error: exported symbol ", concat(e, concat(" is not defined in module ", mname))));
        } else {
            xa_mod_verify_exports(tail(exps), defmap, mname, xa_avl_put(e, true, acc))
        }
    }
}

/// Collects the set of `defmacro` names defined inside a module body for import-clash and hygiene checks.
pub fn xa_mod_macro_names(body: Val, acc: Val) -> Val {
    if body.is_none() {
        acc
    } else {
        let f = head(body);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (string_downcase(head(f).to_string()) == "defmacro") &&
            pairp(tail(f)) &&
            symbolp(nth(1, f))) {
            xa_mod_macro_names(tail(body), xa_avl_put(string_downcase((nth(1, f)).to_string()), true, acc))
        } else {
            xa_mod_macro_names(tail(body), acc)
        }
    }
}

/// Pass 1 of module expansion: registers all module interfaces (exports/defs/types/ADTs/macros) and top-level symbols.
pub fn xa_mod_collect_loop(forms: Val, modmap: Val, topdefs: Val, toptypes: Val, topadt: Val, global_decls: Val, mod_exptyps: Val) -> Val {
    if forms.is_none() {
        vec![modmap, topdefs, toptypes, topadt]
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "module") {
                if (xa_proper_list_p(f).is_none() || pairp(tail(f)).is_none() || (symbolp(nth(1, f))).is_none()) {
                    panic!("{}", "Module error: expected (module name ...)");
                } else {
                    let mname = string_downcase((nth(1, f)).to_string());
                    if xa_mod_valid_name_p(mname).is_none() {
                        panic!("{}", concat("Module error: invalid module name ", (nth(1, f)).to_string()));
                    } else if (!((xa_sb_has_p(mname, modmap)).is_none())) {
                        panic!("{}", concat("Module error: duplicate module ", mname));
                    } else {
                        let pretyps = xa_mod_prescan_types(tail(tail(f)), None);
                        let sc = xa_mod_scan_body(tail(tail(f)), mname, None, None, pretyps, None, global_decls, mod_exptyps);
                        let exps = xa_mod_add_trait_exports(nth(0, sc), xa_mod_trait_exp_map(tail(tail(f)), mname, None), None);
                        let defmap = nth(1, sc);
                        let typmap = nth(2, sc);
                        let adtset = nth(3, sc);
                        let expmap = xa_mod_verify_exports(exps, defmap, mname, None);
                        let mrec = vec![expmap, defmap, typmap, adtset, xa_mod_macro_names(tail(tail(f)), None)];
                        xa_mod_collect_loop(tail(forms), xa_avl_put(mname, mrec, modmap), topdefs, toptypes, topadt, global_decls, mod_exptyps)
                    }
                }
            } else if ((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) {
                let hdr = nth(1, f);
                let nm = if pairp(hdr) {
                    {
                        let hi = xa_parse_fn_hdr(hdr, "Function error");
                        xa_mod_check_no_slash_sym(head(hdr), hn)
                    }
                } else {
                    xa_mod_check_no_slash_sym(hdr, hn)
                };
                xa_mod_collect_loop(tail(forms), modmap, xa_avl_put(nm, true, topdefs), toptypes, topadt, global_decls, mod_exptyps)
            } else if (hn == "defmacro") {
                let nm = xa_mod_check_no_slash_sym(nth(1, f), hn);
                xa_mod_collect_loop(tail(forms), modmap, xa_avl_put(nm, true, topdefs), toptypes, topadt, global_decls, mod_exptyps)
            } else if ((hn == "struct") || (hn == "defstruct")) {
                let hinfo = xa_parse_type_hdr(nth(1, f), "Struct error");
                let sname = nth(0, hinfo);
                let _chk = if (string_find(sname, "/", 0) >= 0) {
                    panic!("{}", concat("Module error: identifier cannot contain '/': ", sname))
                } else {
                    true
                };
                xa_mod_collect_loop(tail(forms), modmap, topdefs, xa_avl_put(sname, nth(1, hinfo), toptypes), topadt, global_decls, mod_exptyps)
            } else if (hn == "data") {
                let hinfo = xa_parse_type_hdr(nth(1, f), "Data error");
                let tname = nth(0, hinfo);
                let _chk = if (string_find(tname, "/", 0) >= 0) {
                    panic!("{}", concat("Module error: identifier cannot contain '/': ", tname))
                } else {
                    true
                };
                let res = xa_mod_add_data_vars(tname, tail(tail(f)), topdefs, topadt, "");
                xa_mod_collect_loop(tail(forms), modmap, head(res), xa_avl_put(tname, nth(1, hinfo), toptypes), tail(res), global_decls, mod_exptyps)
            } else if (hn == "type") {
                if (xa_proper_list_p(f).is_none() || (!(xa_list_len(f) == 3))) {
                    panic!("{}", "Type error: expected (type Name Target)");
                } else {
                    let hinfo = xa_parse_type_hdr(nth(1, f), "Type error");
                    let tname = nth(0, hinfo);
                    let _chk = if (string_find(tname, "/", 0) >= 0) {
                        panic!("{}", concat("Module error: identifier cannot contain '/': ", tname))
                    } else {
                        true
                    };
                    xa_mod_collect_loop(tail(forms), modmap, topdefs, xa_avl_put(tname, nth(1, hinfo), toptypes), topadt, global_decls, mod_exptyps)
                }
            } else {
                xa_mod_collect_loop(tail(forms), modmap, topdefs, toptypes, topadt, global_decls, mod_exptyps)
            }
        } else {
            xa_mod_collect_loop(tail(forms), modmap, topdefs, toptypes, topadt, global_decls, mod_exptyps)
        }
    }
}

/// Validates an `:only (...)` import list against the target module's export table.
pub fn xa_mod_parse_only_list(syms: Val, tname: Val, expmap: Val, onlyset: Val) -> Val {
    if syms.is_none() {
        onlyset
    } else {
        let s = xa_mod_check_no_slash_sym(head(syms), concat(":only import of ", tname));
        if (xa_sb_has_p(s, expmap)).is_none() {
            panic!("{}", concat("Module error: symbol ", concat(s, concat(" is not exported by module ", tname))));
        } else {
            xa_mod_parse_only_list(tail(syms), tname, expmap, xa_avl_put(s, true, onlyset))
        }
    }
}

/// Parses `:as <alias>` and `:only (...)` clauses on an `(import ...)` declaration, rejecting duplicates or
/// unknown options.
pub fn xa_mod_parse_imp_opts(opts: Val, tname: Val, expmap: Val, alias: Val, onlyset: Val, hasonly: Val) -> Val {
    if opts.is_none() {
        vec![alias, onlyset, hasonly]
    } else {
        let kw = head(opts);
        if symbolp(kw).is_none() {
            panic!("{}", concat("Module error: invalid import option in import of ", tname));
        } else {
            let ks = string_downcase(kw.to_string());
            if (ks == ":as") {
                if (!alias.is_none()) {
                    panic!("{}", concat("Module error: duplicate :as option in import of ", tname));
                } else if (pairp(tail(opts)).is_none() || (symbolp(nth(1, opts))).is_none()) {
                    panic!("{}", concat("Module error: invalid :as option in import of ", tname));
                } else {
                    let al = string_downcase((nth(1, opts)).to_string());
                    if xa_mod_valid_seg_p(al).is_none() {
                        panic!("{}", concat("Module error: invalid import alias ", (nth(1, opts)).to_string()));
                    } else {
                        xa_mod_parse_imp_opts(tail(tail(opts)), tname, expmap, al, onlyset, hasonly)
                    }
                }
            } else if (ks == ":only") {
                if (al_truthy(&(hasonly)) ||
                    pairp(tail(opts)).is_none() ||
                    (xa_proper_list_p(nth(1, opts))).is_none()) {
                    panic!("{}", concat("Module error: invalid :only option in import of ", tname));
                } else {
                    let os = xa_mod_parse_only_list(nth(1, opts), tname, expmap, None);
                    xa_mod_parse_imp_opts(tail(tail(opts)), tname, expmap, alias, os, true)
                }
            } else {
                panic!("{}", concat("Module error: unknown import option ", ks));
            }
        }
    }
}

/// Binds unqualified imported names, rejecting conflicts with module-local or top-level definitions (deferred in
/// isolated Phase-1 XIF discovery where an unknown sibling type may still be provisional), imported macros, or
/// other imports.
pub fn xa_mod_bind_unqual_keys(keys: Val, tname: Val, curmod: Val, localdefs: Val, unqual: Val, macset: Val, partial: Val) -> Val {
    if keys.is_none() {
        unqual
    } else {
        let k = head(keys);
        if (partial.is_none() && (!curmod.is_none()) && (!((xa_sb_has_p(k, localdefs)).is_none()))) {
            panic!("{}", concat("Module error: ambiguous import of ", concat(k, concat(" conflicts with local definition in ", curmod))));
        } else {
            let _mclash = (if ((!partial.is_none()) || (!curmod.is_none()) || (xa_sb_has_p(k, localdefs)).is_none()) { true } else { (if (!((xa_sb_has_p(k, macset)).is_none())) { panic!("{}", concat("Module error: local definition of ", concat(k, concat(" conflicts with imported macro ", concat(tname, concat("/", k)))))) } else { panic!("{}", concat("Module error: top-level definition of ", concat(k, concat(" conflicts with imported ", concat(tname, concat("/", k)))))) }) });
            let prev = xa_avl_get(k, unqual);
            let nq = concat(tname, concat("/", k));
            if ((!prev.is_none()) && (!(tail(tail(prev)) == nq))) {
                panic!("{}", concat("Module error: ambiguous unqualified import of ", concat(k, concat(" from ", concat(head(tail(prev)), concat(" and ", tname))))));
            } else {
                xa_mod_bind_unqual_keys(tail(keys), tname, curmod, localdefs, xa_avl_put(k, cons(tname, nq), unqual), macset, partial)
            }
        }
    }
}

/// Copies all keys from an AVL set `ks` into `dst` (used to union repeated `:as` `:only` import sets).
pub fn xa_mod_avl_union(ks: Val, dst: Val) -> Val {
    if ks.is_none() {
        dst
    } else {
        xa_mod_avl_union(tail(ks), xa_avl_put(head(ks), true, dst))
    }
}

/// Parses `:as <alias>` and `:only (...)` options on a deferred Phase-1 sibling `(import ...)` without validating export membership yet.
pub fn xa_mod_parse_deferred_imp_opts(opts: Val, tname: Val, alias: Val, hasonly: Val) -> Val {
    if opts.is_none() {
        alias
    } else {
        let kw = head(opts);
        if symbolp(kw).is_none() {
            panic!("{}", concat("Module error: invalid import option in import of ", tname));
        } else {
            let ks = string_downcase(kw.to_string());
            if (ks == ":as") {
                if (!alias.is_none()) {
                    panic!("{}", concat("Module error: duplicate :as option in import of ", tname));
                } else if (pairp(tail(opts)).is_none() || (symbolp(nth(1, opts))).is_none()) {
                    panic!("{}", concat("Module error: invalid :as option in import of ", tname));
                } else {
                    let al = string_downcase((nth(1, opts)).to_string());
                    if xa_mod_valid_seg_p(al).is_none() {
                        panic!("{}", concat("Module error: invalid import alias ", (nth(1, opts)).to_string()));
                    } else {
                        xa_mod_parse_deferred_imp_opts(tail(tail(opts)), tname, al, hasonly)
                    }
                }
            } else if (ks == ":only") {
                if (al_truthy(&(hasonly)) ||
                    pairp(tail(opts)).is_none() ||
                    (xa_proper_list_p(nth(1, opts))).is_none()) {
                    panic!("{}", concat("Module error: invalid :only option in import of ", tname));
                } else {
                    xa_mod_parse_deferred_imp_opts(tail(tail(opts)), tname, alias, true)
                }
            } else {
                panic!("{}", concat("Module error: unknown import option ", ks));
            }
        }
    }
}

/// Processes one `(import mod [:as alias] [:only ...])` form, validating module existence and updating
/// alias/unqualified maps.
pub fn xa_mod_process_import(impform: Val, curmod: Val, localdefs: Val, unqual: Val, aliases: Val, modmap: Val, partial: Val) -> Val {
    if (xa_proper_list_p(impform).is_none() ||
        pairp(tail(impform)).is_none() ||
        (symbolp(nth(1, impform))).is_none()) {
        panic!("{}", "Module error: invalid import declaration");
    } else {
        let tname = string_downcase((nth(1, impform)).to_string());
        if xa_mod_valid_name_p(tname).is_none() {
            panic!("{}", concat("Module error: invalid module name ", (nth(1, impform)).to_string()));
        } else if ((!curmod.is_none()) && (tname == curmod)) {
            panic!("{}", concat("Module error: module cannot import itself: ", curmod));
        } else {
            let mhit = xa_avl_get(tname, modmap);
            if mhit.is_none() {
                if partial.is_none() {
                    panic!("{}", concat("Module error: unknown module ", tname));
                } else {
                    let alias = xa_mod_parse_deferred_imp_opts(tail(tail(impform)), tname, None, None);
                    let apfx = (if alias.is_none() { tname } else { alias });
                    let aprev = xa_avl_get(apfx, aliases);
                    if ((!aprev.is_none()) && (!(head(tail(aprev)) == tname))) {
                        panic!("{}", concat("Module error: duplicate import alias ", apfx));
                    } else {
                        cons(unqual, xa_avl_put(apfx, vec![tname, None, None, true], aliases))
                    }
                }
            } else {
                let mrec = tail(mhit);
                let expmap = nth(0, mrec);
                let opts = xa_mod_parse_imp_opts(tail(tail(impform)), tname, expmap, None, None, None);
                let alias = nth(0, opts);
                let onlyset = nth(1, opts);
                let hasonly = nth(2, opts);
                let allowed = (if al_truthy(&(hasonly)) { onlyset } else { expmap });
                let qallowed = (if alias.is_none() { expmap } else { allowed });
                let apfx = (if alias.is_none() { tname } else { alias });
                let aprev = xa_avl_get(apfx, aliases);
                if ((!aprev.is_none()) && (!(head(tail(aprev)) == tname))) {
                    panic!("{}", concat("Module error: duplicate import alias ", apfx));
                } else {
                    let mqallowed = if aprev.is_none() {
                        qallowed
                    } else {
                        xa_mod_avl_union(xa_avl_keys_stk(vec![nth(1, tail(aprev))], None), qallowed)
                    };
                    let naliases = xa_avl_put(apfx, vec![tname, mqallowed, expmap], aliases);
                    if alias.is_none() {
                        let keys = xa_avl_keys_stk(vec![allowed], None);
                        let nunqual = xa_mod_bind_unqual_keys(keys, tname, curmod, localdefs, unqual, nth(4, mrec), partial);
                        cons(nunqual, naliases)
                    } else {
                        cons(unqual, naliases)
                    }
                }
            }
        }
    }
}

/// Tests whether a module exports a declared `struct` or `data` type of the given name.
pub fn xa_mod_is_exported_type_p(tmod: Val, nm: Val, modmap: Val) -> Val {
    let mhit = xa_avl_get(tmod, modmap);
    if mhit.is_none() {
        None
    } else {
        let mrec = tail(mhit);
        (
            (!((xa_sb_has_p(nm, nth(0, mrec))).is_none())) &&
            (!((xa_sb_has_p(nm, nth(2, mrec))).is_none()))
        )
    }
}

/// Looks up the generic type-parameter arity of an exported type in another module, or nil if not exported.
pub fn xa_mod_exported_type_arity(tmod: Val, nm: Val, modmap: Val) -> Val {
    let mhit = xa_avl_get(tmod, modmap);
    if mhit.is_none() {
        None
    } else {
        let mrec = tail(mhit);
        if (xa_sb_has_p(nm, nth(0, mrec))).is_none() {
            None
        } else {
            let thit = xa_avl_get(nm, nth(2, mrec));
            if thit.is_none() {
                None
            } else {
                tail(thit)
            }
        }
    }
}

/// Tests whether a name is recorded as a nullary ADT variant constructor in an `adtset` table.
pub fn xa_mod_is_nullary_adt_p(nm: Val, adtset: Val) -> Val {
    let hit = xa_avl_get(nm, adtset);
    ((!hit.is_none()) && al_eq(tail(hit), sym("nullary")))
}

/// Checks whether an unqualified name resolves to a local or imported nullary ADT variant (rather than a
/// pattern variable).
pub fn xa_mod_is_adt_ctor_p(nm: Val, unqual: Val, env: Val) -> Val {
    let curmod = nth(0, env);
    let adtset = nth(3, env);
    let modmap = nth(6, env);
    if ((!curmod.is_none()) && al_truthy(&(xa_mod_is_nullary_adt_p(nm, adtset)))) {
        true
    } else {
        let uhit = xa_avl_get(nm, unqual);
        if uhit.is_none() {
            None
        } else {
            let tmod = head(tail(uhit));
            let mhit = xa_avl_get(tmod, modmap);
            if mhit.is_none() {
                None
            } else {
                let mrec = tail(mhit);
                if (!((xa_sb_has_p(nm, nth(0, mrec))).is_none())) {
                    xa_mod_is_nullary_adt_p(nm, nth(3, mrec))
                } else {
                    None
                }
            }
        }
    }
}

/// Resolves and qualifies a symbol reference (value or type) against lexical scope, aliases, local defs, and imports.
pub fn xa_mod_rw_sym(s: Val, lex: Val, istype: Val, env: Val) -> Val {
    if symbolp(s).is_none() {
        s
    } else {
        let nm = string_downcase(s.to_string());
        if ((nm == "/") || (nm == "fx/") || (nm == "f64/")) {
            s
        } else if (istype.is_none() && (!((xa_sb_has_p(nm, lex)).is_none()))) {
            s
        } else if (al_truthy(&(istype)) && (!((xa_sb_has_p(nm, lex)).is_none()))) {
            s
        } else {
            let curmod = nth(0, env);
            let defmap = nth(1, env);
            let typmap = nth(2, env);
            let unqual = nth(4, env);
            let aliases = nth(5, env);
            let modmap = nth(6, env);
            let sl = xa_mod_last_slash(nm, 0, -1);
            if (sl >= 0) {
                let pfx = (&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let mem = (&nm[(sl + 1)..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                if ((pfx.len() == 0) || (mem.len() == 0)) {
                    panic!("{}", concat("Module error: invalid qualified symbol ", nm));
                } else {
                    let ahit = xa_avl_get(pfx, aliases);
                    if ahit.is_none() {
                        let mhit = xa_avl_get(pfx, modmap);
                        if mhit.is_none() {
                            panic!("{}", concat("Module error: undefined alias ", concat(pfx, concat(" in ", nm))));
                        } else if (xa_sb_has_p(mem, nth(0, tail(mhit)))).is_none() {
                            panic!("{}", concat("Module error: symbol ", concat(mem, concat(" is not exported by module ", pfx))));
                        } else {
                            panic!("{}", concat("Module error: module ", concat(pfx, concat(" is not imported for ", nm))));
                        }
                    } else {
                        let rec = tail(ahit);
                        let tm = nth(0, rec);
                        if (pairp(tail(tail(tail(rec)))) && al_truthy(&(nth(3, rec)))) {
                            string_to_symbol(concat(tm, concat("/", mem)))
                        } else if (xa_sb_has_p(mem, nth(2, rec))).is_none() {
                            panic!("{}", concat("Module error: symbol ", concat(mem, concat(" is not exported by module ", tm))));
                        } else if (xa_sb_has_p(mem, nth(1, rec))).is_none() {
                            panic!("{}", concat("Module error: symbol ", concat(mem, concat(" is not imported from module ", tm))));
                        } else {
                            string_to_symbol(concat(tm, concat("/", mem)))
                        }
                    }
                }
            } else if al_truthy(&(istype)) {
                if ((!curmod.is_none()) && (!((xa_sb_has_p(nm, typmap)).is_none()))) {
                    string_to_symbol(concat(curmod, concat("/", nm)))
                } else {
                    let uhit = xa_avl_get(nm, unqual);
                    if ((!uhit.is_none()) && al_truthy(&(xa_mod_is_exported_type_p(head(tail(uhit)), nm, modmap)))) {
                        string_to_symbol(tail(tail(uhit)))
                    } else {
                        s
                    }
                }
            } else if ((!curmod.is_none()) && (!((xa_sb_has_p(nm, defmap)).is_none()))) {
                string_to_symbol(concat(curmod, concat("/", nm)))
            } else {
                let uhit = xa_avl_get(nm, unqual);
                if (!uhit.is_none()) {
                    string_to_symbol(tail(tail(uhit)))
                } else {
                    s
                }
            }
        }
    }
}

/// Explicit-stack helper qualifying all sub-expressions inside a compound type annotation during module rewriting.
pub fn xa_mod_rw_type_list(xs: Val, tpset: Val, env: Val, kstk: Val) -> Val {
    if xs.is_none() {
        xa_mod_rw_type_cont(None, tpset, env, kstk)
    } else {
        xa_mod_rw_type_eval(head(xs), tpset, env, cons(vec![0, None, tail(xs)], kstk))
    }
}

/// Qualifies user-defined type names inside a type expression while preserving `!T` unique annotations and
/// type parameters.
pub fn xa_mod_rw_type_eval(texpr: Val, tpset: Val, env: Val, kstk: Val) -> Val {
    if symbolp(texpr) {
        let s = texpr.to_string();
        if ((s.len() > 1) && ((al_at(s, 0) == 33) || (al_at(s, 0) == 38))) {
            xa_mod_rw_type_cont(xa_nt_mod_rw_prefixed(texpr, tpset, env), tpset, env, kstk)
        } else {
            xa_mod_rw_type_cont(xa_mod_rw_sym(texpr, tpset, true, env), tpset, env, kstk)
        }
    } else if (pairp(texpr) &&
        symbolp(head(texpr)) &&
        (string_downcase(head(texpr).to_string()) == "dyn") &&
        pairp(tail(texpr)) &&
        tail(tail(texpr)).is_none()) {
        xa_mod_rw_type_cont(vec![head(texpr), xa_mod_rw_dyn_spec(nth(1, texpr), tpset, env)], tpset, env, kstk)
    } else if (pairp(texpr) && al_truthy(&(xa_proper_list_p(texpr)))) {
        xa_mod_rw_type_list(texpr, tpset, env, kstk)
    } else {
        xa_mod_rw_type_cont(texpr, tpset, env, kstk)
    }
}

/// Qualifies a `dyn` spec (Wave-T18): the trait name resolves like an impl header's trait, and the argument
/// types (effect arguments stay as written) through the type scope.
pub fn xa_mod_rw_dyn_spec(spec: Val, tpset: Val, env: Val) -> Val {
    if symbolp(spec) {
        xa_mod_rw_sym(spec, None, None, env)
    } else if (pairp(spec) && al_truthy(&(xa_proper_list_p(spec))) && symbolp(head(spec))) {
        cons(xa_mod_rw_sym(head(spec), None, None, env), xa_mod_rw_type_all(tail(spec), tpset, env, None))
    } else {
        spec
    }
}

/// Continuation step of `xa-mod-rw-type-eval` rebuilding rewritten compound type lists.
pub fn xa_mod_rw_type_cont(val: Val, tpset: Val, env: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let ndone = cons(val, nth(1, fr));
        let todo = nth(2, fr);
        if todo.is_none() {
            xa_mod_rw_type_cont(reverse(ndone), tpset, env, rem)
        } else {
            xa_mod_rw_type_eval(head(todo), tpset, env, cons(vec![0, ndone, tail(todo)], rem))
        }
    }
}

/// Entry point qualifying module-scoped type references in a surface type annotation written outside any lexical
/// scope (a top-level `type`, an `impl` header); a refinement spec's predicates see only its binder.
pub fn xa_mod_rw_type(texpr: Val, tpset: Val, env: Val) -> Val {
    xa_mod_rw_type_lex(texpr, tpset, env, None)
}

/// `xa-mod-rw-type` for an annotation written inside lexical scope `lex`: a refinement spec's predicates are qualified
/// as expressions with `lex` and the spec binder in scope, so a predicate naming a parameter or enclosing local that
/// shares a module helper's name keeps reading that local instead of becoming the helper. A spec is read through the
/// nullable `(? T)` and multi-value `(values T ...)` wrappers, the field types of a `(record ...)` and the key and element
/// types of a container the desugaring reads it through (`xa-mod-rw-wrap-types`, `xa-mod-rw-rec-items`,
/// `xa-mod-ctr-type-p`): qualified there as a plain type, `(? (i64 p (pos-p p)))`, `(record (:port (i64 p (pos-p p))))`
/// or `(vec (i64 p (pos-p p)))` left the module helper `pos-p` bare, unbound, or silently the top-level `pos-p` of the
/// same name.
pub fn xa_mod_rw_type_lex(texpr: Val, tpset: Val, env: Val, lex: Val) -> Val {
    if al_truthy(&(xa_mod_wrap_type_p(texpr))) {
        cons(head(texpr), xa_mod_rw_wrap_types(tail(texpr), tpset, env, lex, None))
    } else if al_truthy(&(xa_rec_type_p(texpr))) {
        cons(head(texpr), xa_mod_rw_rec_items(tail(texpr), tpset, env, lex, None))
    } else if al_truthy(&(xa_mod_ctr_type_p(texpr, env))) {
        cons(
            xa_mod_rw_type_eval(head(texpr), tpset, env, None),
            xa_mod_rw_wrap_types(tail(texpr), tpset, env, lex, None)
        )
    } else if al_truthy(&(xa_mod_rspec_shape_p(texpr))) {
        xa_mod_rw_rtype(texpr, tpset, env, lex)
    } else {
        xa_mod_rw_type_eval(texpr, tpset, env, None)
    }
}

/// True for a container annotation whose key and element types may carry refinement specs (`xa-ref-ctr-parts`): a
/// `list`, `vec`, `pvec` or `map` form, unique or length-indexed, whose head names no type the module sees.
pub fn xa_mod_ctr_type_p(texpr: Val, env: Val) -> Val {
    (
        (!((xa_ref_ctr_parts(texpr, None)).is_none())) &&
        (xa_mod_type_arity(head(texpr), env)).is_none()
    )
}

/// True for a container annotation (`xa-mod-ctr-type-p`) whose key or element types reach an inline refinement spec
/// (`xa-mod-rspec-kind` 2) through `(? T)` wrappers, inline record fields and nested containers, the leaves the element
/// checks read (`xa-ref-spec-leaves`): `-> (vec (i64 p (> p (len result))))` is that container type, its spec reading
/// `result`, while `-> (vec (non-empty result))` stays a `(T pred)` return.
pub fn xa_mod_ctr_spec_p(texpr: Val, tpset: Val, env: Val) -> Val {
    if al_truthy(&(xa_mod_ctr_type_p(texpr, env))) {
        xa_mod_spec_leaf_p(tail(texpr), tpset, env, 0)
    } else {
        None
    }
}

/// Worklist worker of `xa-mod-ctr-spec-p` over the types on `stk`, bounded by a node budget (nil past it).
pub fn xa_mod_spec_leaf_p(stk: Val, tpset: Val, env: Val, n: Val) -> Val {
    if (pairp(stk).is_none() || (n > 4096)) {
        None
    } else {
        let u = head(xa_ref_unwrap_opt(head(stk), 0));
        if (al_truthy(&(xa_mod_rspec_shape_p(u))) && (xa_mod_rspec_kind(u, tpset, env) == 2)) {
            true
        } else if al_truthy(&(xa_rec_type_p(u))) {
            xa_mod_spec_leaf_p(xa_ref_rec_leaves(vec![u], tail(stk)), tpset, env, (n + 1))
        } else if al_truthy(&(xa_mod_ctr_type_p(u, env))) {
            xa_mod_spec_leaf_p(xa_append_fast(tail(u), tail(stk)), tpset, env, (n + 1))
        } else {
            xa_mod_spec_leaf_p(tail(stk), tpset, env, (n + 1))
        }
    }
}

/// Qualifies the items of a record type under lexical scope `lex`: the type of a `(:k T)` / `(:k :opt T)` field through
/// `xa-mod-rw-type-lex`, and every other part (a key, the `:opt` marker, `&open` and its row, a malformed item) as a
/// plain type, as before; an improper tail stays verbatim for the record validator.
pub fn xa_mod_rw_rec_items(items: Val, tpset: Val, env: Val, lex: Val, acc: Val) -> Val {
    if pairp(items).is_none() {
        xa_rev_prepend(acc, items)
    } else {
        let a = head(items);
        let n = (if (pairp(a) && al_truthy(&(xa_proper_list_p(a)))) { xa_list_len(a) } else { 0 });
        xa_mod_rw_rec_items(tail(items), tpset, env, lex, cons(
            (if (n == 2) { vec![xa_mod_rw_type_eval(head(a), tpset, env, None), xa_mod_rw_type_lex(nth(1, a), tpset, env, lex)] } else { (if (n == 3) { vec![
                xa_mod_rw_type_eval(head(a), tpset, env, None),
                xa_mod_rw_type_eval(nth(1, a), tpset, env, None),
                xa_mod_rw_type_lex(nth(2, a), tpset, env, lex)
            ] } else { xa_mod_rw_type_eval(a, tpset, env, None) }) }),
            acc
        ))
    }
}

/// Cheap shape gate for a Wave-T12 refinement spec `(Base binder pred ...)` (a symbol base, a symbol binder and only
/// call-shaped predicates), so ordinary type annotations never pay for the module type-arity map.
pub fn xa_mod_rspec_shape_p(texpr: Val) -> Val {
    if pairp(texpr) {
        if symbolp(head(texpr)) {
            if pairp(tail(texpr)) {
                if symbolp(nth(1, texpr)) {
                    if pairp(tail(tail(texpr))) {
                        if al_truthy(&(xa_proper_list_p(texpr))) {
                            xa_ref_preds_shape_p(tail(tail(texpr)))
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

/// Qualifies a refinement spec annotation written inside lexical scope `lex`: the base as a type, and every predicate
/// as an EXPRESSION with `lex` and the binder in scope, so a predicate that calls a module function names that
/// function's qualified symbol while a parameter or local of the same name stays the local (an empty scope rewrote
/// `(def f ((lim i64) (y (i64 p (< p lim))))) ...)` to read the helper `m/lim`). A spec-shaped annotation that is not
/// a refinement (a type application) is qualified as a plain type, exactly as before.
pub fn xa_mod_rw_rtype(texpr: Val, tpset: Val, env: Val, lex: Val) -> Val {
    if (xa_mod_rspec_kind(texpr, tpset, env) == 2) {
        cons(
            xa_mod_rw_type_eval(head(texpr), tpset, env, None),
            cons(
                nth(1, texpr),
                xa_mod_rw_exprs(tail(tail(texpr)), xa_avl_put(xa_ref_low(nth(1, texpr)), true, lex), env)
            )
        )
    } else {
        xa_mod_rw_type_eval(texpr, tpset, env, None)
    }
}

/// `xa-ref-spec-kind` of a spec-shaped module annotation, classified against every type the module sees: its own
/// and unqualified imported types, the top-level types and an alias-qualified head, so `(Box2 Elem (vec Elem))` over
/// a top-level or `:as`-imported two-parameter `Box2` stays a type application rather than a refinement of `Box2`.
/// A qualified or `:as`-imported head of resolved arity 0 (`a/Even`, `ga/Even`) is put in the map as such: absent, it
/// read as a non-atomic base, so a binder sharing any type's name (`p` beside `(struct P ...)`, `str`) turned the spec
/// into a type application that qualified the binder or left the module helper unbound.
pub fn xa_mod_rspec_kind(texpr: Val, tpset: Val, env: Val) -> Val {
    let ar = xa_mod_type_arity(head(texpr), env);
    let top = xa_nth_safe(12, env);
    if (numberp(ar) && (ar > 0)) {
        0
    } else {
        let m = xa_mod_merge_arities(xa_avl_keys_stk(vec![top], None), top, xa_mod_all_types_env(env));
        xa_ref_spec_kind(
            texpr,
            (if (ar == 0) { xa_avl_put(xa_ref_low(head(texpr)), 0, m) } else { m }),
            tpset
        )
    }
}

/// Adds each type arity of `src` that the module map `acc` does not already carry.
pub fn xa_mod_merge_arities(ks: Val, src: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else if (!((xa_avl_get(head(ks), acc)).is_none())) {
        xa_mod_merge_arities(tail(ks), src, acc)
    } else {
        xa_mod_merge_arities(tail(ks), src, xa_avl_put(head(ks), tail(xa_avl_get(head(ks), src)), acc))
    }
}

/// Lexical scope a field type's refinement predicates see: the field's own name, which the generated constructor,
/// accessor and updater contracts all bind.
pub fn xa_mod_field_lex(sp: Val) -> Val {
    if (symbolp(head(sp)) && (!head(sp).is_none())) {
        xa_avl_put(xa_ref_low(head(sp)), true, None)
    } else {
        None
    }
}

/// Qualifies the inline invariant of a `(field T pred)` spec as an expression with the field name in scope, the
/// binder the generated constructor, updater and accessor contracts read; every other spec tail stays verbatim.
pub fn xa_mod_rw_field_tail(sp: Val, env: Val) -> Val {
    let tl = tail(tail(sp));
    if (pairp(tl) &&
        tail(tl).is_none() &&
        pairp(head(tl)) &&
        symbolp(head(sp)) &&
        (!head(sp).is_none())) {
        vec![xa_mod_rw_expr(head(tl), xa_mod_field_lex(sp), env)]
    } else {
        tl
    }
}

/// `xa-mtp-type` for a macro-template annotation inside template scope `sc`: a refinement spec keeps its binder and
/// has every predicate rewritten as template code with `sc` and the binder in scope, so a predicate calling a module
/// helper is qualified like any other template call instead of staying a bare, unbound name. A spec is read through the
/// `(? T)` and `(values T ...)` wrappers, the field types of a `(record ...)` (`xa-mtp-rec-items`) and a container's
/// key and element types (`xa-mod-ctr-type-p`) too, unless a hole stands for part of the element list, and through each
/// item after a hole head `(,ty T ...)`, which the hole may make any of those wrappers (`xa-mtp-hole-items`): read as
/// plain types, `(,ty (i64 p (pos-p p)) i64)` with `,ty` = `values`, a parameter, typed `let` or record field
/// `(,ty (i64 p (pos-p p)))` called a top-level `pos-p` at the use site.
pub fn xa_mtp_rtype(texpr: Val, tpset: Val, mlex: Val, env: Val, sc: Val) -> Val {
    if (pairp(texpr) &&
        al_truthy(&(xa_proper_list_p(texpr))) &&
        al_truthy(&(xa_mtp_hole_p(head(texpr)))) &&
        al_truthy(&(xa_mtp_no_hole_tail_p(tail(texpr))))) {
        cons(
            xa_mtp_hole(head(texpr), mlex, env),
            xa_mtp_hole_items(tail(texpr), tpset, mlex, env, sc, None)
        )
    } else if (al_truthy(&(xa_mod_wrap_type_p(texpr))) && al_truthy(&(xa_mtp_no_hole_tail_p(tail(texpr))))) {
        cons(head(texpr), xa_mtp_wrap_types(tail(texpr), tpset, mlex, env, sc, None))
    } else if (al_truthy(&(xa_rec_type_p(texpr))) &&
        al_truthy(&(xa_proper_list_p(texpr))) &&
        al_truthy(&(xa_mtp_no_hole_tail_p(tail(texpr))))) {
        cons(head(texpr), xa_mtp_rec_items(tail(texpr), tpset, mlex, env, sc, None))
    } else if (al_truthy(&(xa_mod_ctr_type_p(texpr, env))) &&
        al_truthy(&(xa_mtp_no_hole_tail_p(tail(texpr))))) {
        cons(
            xa_mtp_type(head(texpr), tpset, mlex, env),
            xa_mtp_wrap_types(tail(texpr), tpset, mlex, env, sc, None)
        )
    } else if (al_truthy(&(xa_mod_rspec_shape_p(texpr))) && (xa_mod_rspec_kind(texpr, tpset, env) == 2)) {
        cons(
            xa_mtp_type(head(texpr), tpset, mlex, env),
            cons(
                nth(1, texpr),
                xa_mtp_list(tail(tail(texpr)), xa_mtp_bind(nth(1, texpr), sc), mlex, env, tpset)
            )
        )
    } else {
        xa_mtp_type(texpr, tpset, mlex, env)
    }
}

/// Rewrites the items after a hole head `(,ty X ...)`: a keyword-headed `(:k T)` / `(:k :opt T)` record field item as
/// `xa-mtp-rec-items` rewrites one (`,ty` may be `record`), any other item through `xa-mtp-rtype` under template scope
/// `sc`.
pub fn xa_mtp_hole_items(items: Val, tpset: Val, mlex: Val, env: Val, sc: Val, acc: Val) -> Val {
    if pairp(items).is_none() {
        reverse(acc)
    } else {
        let a = head(items);
        xa_mtp_hole_items(tail(items), tpset, mlex, env, sc, cons(
            if (pairp(a) && al_truthy(&(xa_proper_list_p(a))) && (!xa_rec_kw_name(head(a)).is_none())) {
                head(xa_mtp_rec_items(vec![a], tpset, mlex, env, sc, None))
            } else {
                xa_mtp_rtype(a, tpset, mlex, env, sc)
            },
            acc
        ))
    }
}

/// Rewrites the items of a template record type: a `(:k T)` / `(:k :opt T)` field's type through `xa-mtp-rtype` under
/// template scope `sc`, every other part (a key, the `:opt` marker, a hole item, `&open` and its row) as a plain
/// template type, as before.
pub fn xa_mtp_rec_items(items: Val, tpset: Val, mlex: Val, env: Val, sc: Val, acc: Val) -> Val {
    if pairp(items).is_none() {
        reverse(acc)
    } else {
        let a = head(items);
        let n = if (pairp(a) && xa_mtp_hole_p(a).is_none() && al_truthy(&(xa_proper_list_p(a)))) {
            xa_list_len(a)
        } else {
            0
        };
        xa_mtp_rec_items(tail(items), tpset, mlex, env, sc, cons(
            (if (n == 2) { vec![xa_mtp_type(head(a), tpset, mlex, env), xa_mtp_rtype(nth(1, a), tpset, mlex, env, sc)] } else { (if (n == 3) { vec![
                xa_mtp_type(head(a), tpset, mlex, env),
                xa_mtp_type(nth(1, a), tpset, mlex, env),
                xa_mtp_rtype(nth(2, a), tpset, mlex, env, sc)
            ] } else { xa_mtp_type(a, tpset, mlex, env) }) }),
            acc
        ))
    }
}

/// True for the nullable `(? T)` and multi-value `(values T ...)` type wrappers, through which the desugaring reads a
/// refinement spec (`xa-ref-unwrap-opt`, `xa-ref-rw-values-slots`), as proper lists.
pub fn xa_mod_wrap_type_p(texpr: Val) -> Val {
    if pairp(texpr) {
        if al_truthy(&(xa_proper_list_p(texpr))) {
            if pairp(tail(texpr)) {
                {
                    let hs = xa_ref_low2(head(texpr));
                    (((hs == "?") && tail(tail(texpr)).is_none()) || (hs == "values"))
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

/// `xa-mod-rw-type-lex` over the elements of a type wrapper (`xa-mod-wrap-type-p`) under the same lexical scope.
pub fn xa_mod_rw_wrap_types(ts: Val, tpset: Val, env: Val, lex: Val, acc: Val) -> Val {
    if pairp(ts).is_none() {
        reverse(acc)
    } else {
        xa_mod_rw_wrap_types(tail(ts), tpset, env, lex, cons(xa_mod_rw_type_lex(head(ts), tpset, env, lex), acc))
    }
}

/// `xa-mtp-rtype` over the elements of a template type wrapper under the same template scope.
pub fn xa_mtp_wrap_types(ts: Val, tpset: Val, mlex: Val, env: Val, sc: Val, acc: Val) -> Val {
    if pairp(ts).is_none() {
        reverse(acc)
    } else {
        xa_mtp_wrap_types(tail(ts), tpset, mlex, env, sc, cons(xa_mtp_rtype(head(ts), tpset, mlex, env, sc), acc))
    }
}

/// True when no tail of a template element list is an unquote hole, the dotted `(values . ,rest)` shape that
/// `xa-mtp-type` rewrites as one hole.
pub fn xa_mtp_no_hole_tail_p(xs: Val) -> Val {
    if pairp(xs).is_none() {
        true
    } else if al_truthy(&(xa_mtp_hole_p(xs))) {
        None
    } else {
        xa_mtp_no_hole_tail_p(tail(xs))
    }
}

/// Explicit-stack pattern rewriter qualifying struct/ADT heads and nullary variants while collecting bound
/// pattern variables (a bare top-level `else` head binds nothing; a nested `else` is a variable).
pub fn xa_mod_pat_eval(pat: Val, headp: Val, env: Val, pvars: Val, kstk: Val) -> Val {
    if (headp.is_none() && pairp(pat) && al_truthy(&(xa_mpat_rich_p(pat)))) {
        xa_mod_pat_rich(pat, env, pvars, kstk)
    } else if (pat.is_none() || al_eq(pat, true) || numberp(pat) || stringp(pat)) {
        xa_mod_pat_cont(pat, pvars, env, kstk)
    } else if symbolp(pat) {
        let sn = string_downcase(pat.to_string());
        if ((sn == "_") || (sn == "nil") || (sn == "t") || ((sn == "else") && kstk.is_none())) {
            xa_mod_pat_cont(pat, pvars, env, kstk)
        } else if al_truthy(&(headp)) {
            xa_mod_pat_cont(xa_mod_rw_sym(pat, None, None, env), pvars, env, kstk)
        } else if ((xa_mod_last_slash(sn, 0, -1) >= 0) ||
            al_truthy(&(xa_mod_is_adt_ctor_p(sn, nth(4, env), env)))) {
            xa_mod_pat_cont(xa_mod_rw_sym(pat, None, None, env), pvars, env, kstk)
        } else if ((xa_mod_is_nullary_adt_p(sn, nth(3, env))).is_none() &&
            (xa_avl_get(sn, nth(4, env))).is_none() &&
            al_truthy(&(xa_mod_is_nullary_adt_p(sn, xa_nth_safe(13, env))))) {
            xa_mod_pat_cont(pat, pvars, env, kstk)
        } else {
            xa_mod_pat_cont(pat, xa_avl_put(sn, true, pvars), env, kstk)
        }
    } else if pairp(pat).is_none() {
        xa_mod_pat_cont(pat, pvars, env, kstk)
    } else {
        let hd = head(pat);
        if symbolp(hd).is_none() {
            xa_mod_pat_cont(pat, pvars, env, kstk)
        } else {
            let hn = string_downcase(hd.to_string());
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                xa_mod_pat_cont(pat, pvars, env, kstk)
            } else if xa_proper_list_p(tail(pat)).is_none() {
                panic!("{}", (if (hn == "or") { "match: invalid or pattern" } else { "match: invalid pattern list" }));
            } else {
                let nhd = if ((hn == "cons") || (hn == "vec") || (hn == "list") || (hn == "or")) {
                    hd
                } else {
                    xa_mod_rw_sym(hd, None, None, env)
                };
                xa_mod_pat_list(tail(pat), env, pvars, cons(vec![0, vec![nhd]], kstk))
            }
        }
    }
}

/// Rewrites a pattern holding record or type patterns: plain sub-patterns through `xa-mod-pat-eval`, types qualified
/// as types, defaults as expressions in the enclosing scope `pvars`; keys stay literal and puns bind their key name.
pub fn xa_mod_pat_rich(pat: Val, env: Val, pvars: Val, kstk: Val) -> Val {
    let r = xa_mod_pat_rich_slots(xa_mpat_pslots_full(pat), env, pvars, pvars, None);
    xa_mod_pat_cont(xa_mpat_pfill_full(pat, head(r)), tail(r), env, kstk)
}

/// Rewrites the full slots of a rich pattern; returns `(values . pvars)`.
pub fn xa_mod_pat_rich_slots(slots: Val, env: Val, lex: Val, pvars: Val, acc: Val) -> Val {
    if slots.is_none() {
        cons(reverse(acc), pvars)
    } else {
        let s = head(slots);
        let k = head(s);
        let v = nth(1, s);
        if (k == "P") {
            let r = xa_mod_pat_eval(v, None, env, pvars, None);
            xa_mod_pat_rich_slots(tail(slots), env, lex, tail(r), cons(head(r), acc))
        } else if (k == "B") {
            xa_mod_pat_rich_slots(tail(slots), env, lex, xa_avl_put(string_downcase(v.to_string()), true, pvars), cons(v, acc))
        } else if (k == "T") {
            xa_mod_pat_rich_slots(tail(slots), env, lex, pvars, cons(xa_mod_rw_type(v, xa_nth_safe(11, env), env), acc))
        } else {
            xa_mod_pat_rich_slots(tail(slots), env, lex, pvars, cons(xa_mod_rw_expr(v, lex, env), acc))
        }
    }
}

/// Module rewrite of `if-some` / `when-some` / `if-match` / `when-match` with their scoping: each binding-list
/// initializer sees the earlier binders, the then-branch (body) sees every binder, the else-branch none.
pub fn xa_mod_rw_bform(hd: Val, hn: Val, args: Val, lex: Val, env: Val) -> Val {
    if al_truthy(&(xa_str_in(hn, "if-match", "when-match"))) {
        if (pairp(args) && pairp(tail(args))) {
            let pr = xa_mod_pat_eval(head(args), None, env, lex, None);
            let ne = xa_mod_rw_expr(nth(1, args), lex, env);
            let nthen = xa_mod_rw_exprs((if (hn == "if-match") { xa_list_head_n(tail(tail(args)), 1) } else { tail(tail(args)) }), tail(pr), env);
            let nelse = (if (hn == "if-match") { xa_mod_rw_exprs(xa_list_tail_safe(args, 3), lex, env) } else { None });
            cons(hd, cons(head(pr), cons(ne, xa_append_fast(nthen, nelse))))
        } else {
            cons(hd, args)
        }
    } else if pairp(args) {
        let sr = xa_mod_rw_some_spec(head(args), lex, env);
        let nthen = xa_mod_rw_exprs((if (hn == "if-some") { xa_list_head_n(tail(args), 1) } else { tail(args) }), tail(sr), env);
        let nelse = (if (hn == "if-some") { xa_mod_rw_exprs(xa_list_tail_safe(args, 2), lex, env) } else { None });
        cons(hd, cons(head(sr), xa_append_fast(nthen, nelse)))
    } else {
        cons(hd, args)
    }
}

/// First `n` elements of a list.
pub fn xa_list_head_n(xs: Val, n: Val) -> Val {
    xa_list_head_n_acc(xs, n, None)
}

/// Worker of `xa-list-head-n`.
pub fn xa_list_head_n_acc(xs: Val, n: Val, acc: Val) -> Val {
    if ((n <= 0) || pairp(xs).is_none()) {
        reverse(acc)
    } else {
        xa_list_head_n_acc(tail(xs), (n - 1), cons(head(xs), acc))
    }
}

/// Rewrites an `if-some` binding spec (single pair or binding list); returns `(spec . lex-with-binders)`.
pub fn xa_mod_rw_some_spec(spec: Val, lex: Val, env: Val) -> Val {
    if (pairp(spec) && symbolp(head(spec)) && (!head(spec).is_none())) {
        cons(
            cons(head(spec), xa_mod_rw_exprs(tail(spec), lex, env)),
            xa_avl_put(string_downcase(head(spec).to_string()), true, lex)
        )
    } else {
        xa_mod_rw_some_ents(spec, lex, env, None)
    }
}

/// Rewrites binding-list entries `(x e)` / `((x T) e)` in order, each initializer under the earlier binders.
pub fn xa_mod_rw_some_ents(bs: Val, lex: Val, env: Val, acc: Val) -> Val {
    if pairp(bs).is_none() {
        cons(reverse(acc), lex)
    } else {
        let b = head(bs);
        let lhs = (if pairp(b) { head(b) } else { None });
        let x = (if pairp(lhs) { head(lhs) } else { lhs });
        let nlhs = xa_mod_rw_bnd_pair(b, lex, None, env);
        let nb = (if pairp(b) { cons(nlhs, xa_mod_rw_exprs(tail(b), lex, env)) } else { b });
        xa_mod_rw_some_ents(tail(bs), if (symbolp(x) && (!x.is_none())) {
            xa_avl_put(string_downcase(x.to_string()), true, lex)
        } else {
            lex
        }, env, cons(nb, acc))
    }
}

/// Explicit-stack helper rewriting subpattern lists inside compound `match` patterns during module expansion.
pub fn xa_mod_pat_list(xs: Val, env: Val, pvars: Val, kstk: Val) -> Val {
    if xs.is_none() {
        xa_mod_pat_cont(None, pvars, env, kstk)
    } else {
        xa_mod_pat_eval(head(xs), None, env, pvars, cons(vec![1, None, tail(xs)], kstk))
    }
}

/// Continuation step of `xa-mod-pat-eval` reconstructing rewritten patterns and threading collected pattern variables.
pub fn xa_mod_pat_cont(val: Val, pvars: Val, env: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        cons(val, pvars)
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        if (head(fr) == 0) {
            xa_mod_pat_cont(xa_append_fast(nth(1, fr), val), pvars, env, rem)
        } else {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_mod_pat_cont(reverse(ndone), pvars, env, rem)
            } else {
                xa_mod_pat_eval(head(todo), None, env, pvars, cons(vec![1, ndone, tail(todo)], rem))
            }
        }
    }
}

/// Qualifies the type annotation on a typed `let` binder `((x T) init)` while leaving the bound variable name bare; a
/// malformed binder (no type, extra elements, or a dotted tail) keeps its shape so `xa-mac-rw-bnd-type-in` rejects it.
/// The binder's own name is in scope for its spec, as in the check `xa-ref-rw-let-bnds` / `xa-ref-fold-letstar` emit:
/// left out, `(let (((lim (i64 p (= p lim))) x)) ...)` beside a module helper `lim` read the helper `m/lim`.
pub fn xa_mod_rw_bnd_pair(b: Val, lex: Val, tpset: Val, env: Val) -> Val {
    if pairp(b) {
        let lhs = head(b);
        if (pairp(lhs) && pairp(tail(lhs))) {
            let tps = (if tpset.is_none() { xa_nth_safe(11, env) } else { tpset });
            let slex = if (symbolp(head(lhs)) && (!head(lhs).is_none())) {
                xa_avl_put(string_downcase(head(lhs).to_string()), true, lex)
            } else {
                lex
            };
            cons(head(lhs), cons(xa_mod_rw_type_lex(nth(1, lhs), tps, env, slex), tail(tail(lhs))))
        } else {
            lhs
        }
    } else {
        b
    }
}

/// Explicit-stack helper rewriting a list of module expressions under the same lexical scope.
pub fn xa_mod_rw_expr_list(xs: Val, lex: Val, env: Val, kstk: Val) -> Val {
    if xs.is_none() {
        xa_mod_rw_expr_cont(None, lex, env, kstk)
    } else {
        xa_mod_rw_expr_eval(head(xs), lex, env, cons(vec![0, None, tail(xs), lex], kstk))
    }
}

/// Extends a module-rewriting lexical scope AVL set with all variables bound by a `let`/`let*` binding list.
pub fn xa_mod_lex_add_bnds(bnds: Val, set_2: Val) -> Val {
    if bnds.is_none() {
        set_2
    } else {
        let b = head(bnds);
        let nm = if pairp(b) {
            string_downcase(xa_mac_bnd_var(b).to_string())
        } else {
            string_downcase(b.to_string())
        };
        xa_mod_lex_add_bnds(tail(bnds), xa_avl_put(nm, true, set_2))
    }
}

/// Tests whether a `let` binding list consists strictly of 2-element `(lhs rhs)` pairs before module rewriting.
pub fn xa_mod_bnds_pair_list_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs).is_none() {
        None
    } else {
        let b = head(xs);
        if (pairp(b) && pairp(tail(b)) && tail(tail(b)).is_none()) {
            xa_mod_bnds_pair_list_p(tail(xs))
        } else {
            None
        }
    }
}

/// Tests whether `xs` is a proper (nil-terminated) list before module rewriting.
pub fn xa_mod_proper_list_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs).is_none() {
        None
    } else {
        xa_mod_proper_list_p(tail(xs))
    }
}

/// Tests whether `xs` is a proper list whose every element is a non-empty proper list (for cond/case/match clauses).
pub fn xa_mod_all_proper_pairs_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs).is_none() {
        None
    } else if (pairp(head(xs)) && al_truthy(&(xa_mod_proper_list_p(tail(head(xs)))))) {
        xa_mod_all_proper_pairs_p(tail(xs))
    } else {
        None
    }
}

/// ---- flow analysis: which quasiquote nodes / quoted symbols of a module's macros (and of the helper functions
/// whose result reaches a macro result) can become part of an expansion ----
/// fl is t when the value of the expression may reach the macro result (the default for anything the analysis does
/// not positively know to be consumed as data). The only constructs that stop the flow are listed in
/// xa-mfl-consume-p (comparisons, predicates, arithmetic, string builders), conditions of if/cond, case keys and
/// the key/probe arguments of lookups (assoc/member/map-get/get). acc collects the nodes (pairs) that are
/// templates and, as strings, the names of variables and functions that were seen in a flowing position (fv, the
/// set of those names from the previous pass, makes let-bound variables and helper results flow: fixpoint).
/// Builtins that consume arguments as data (predicates, comparisons, arithmetic, string builders), stopping
/// macro-template flow.
pub fn xa_mfl_consume_p(hn: Val) -> Val {
    (
        (hn == "equal") ||
        (
            (hn == "eq") ||
            (
                (hn == "null") ||
                (
                    (hn == "not") ||
                    (
                        (hn == "pairp") ||
                        (
                            (hn == "symbolp") ||
                            (
                                (hn == "numberp") ||
                                (
                                    (hn == "stringp") ||
                                    (
                                        (hn == "atom") ||
                                        (
                                            (hn == "length") ||
                                            (
                                                (hn == "len") ||
                                                (
                                                    (hn == "has") ||
                                                    (
                                                        (hn == "map-has") ||
                                                        (
                                                            (hn == "str") ||
                                                            (
                                                                (hn == "cat") ||
                                                                (
                                                                    (hn == "format-sexp") ||
                                                                    (
                                                                        (hn == "error") ||
                                                                        (
                                                                            (hn == "=") ||
                                                                            (
                                                                                (hn == "<") ||
                                                                                (
                                                                                    (hn == ">") ||
                                                                                    (
                                                                                        (hn == "<=") ||
                                                                                        (
                                                                                            (hn == ">=") ||
                                                                                            (
                                                                                                (hn == "+") ||
                                                                                                (
                                                                                                    (hn == "-") ||
                                                                                                    (
                                                                                                        (hn == "*") ||
                                                                                                        (
                                                                                                            (hn == "/") ||
                                                                                                            (
                                                                                                                (hn == "mod") ||
                                                                                                                (
                                                                                                                    (hn == "fx=") ||
                                                                                                                    (
                                                                                                                        (hn == "fx<") ||
                                                                                                                        ((hn == "fx>") || ((hn == "fx<=") || ((hn == "fx>=") || ((hn == "fx+") || (hn == "fx-")))))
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

/// results are (parts of) their arguments: the arguments flow when the call's value does
pub fn xa_mfl_derive_p(hn: Val) -> Val {
    (
        (hn == "car") ||
        (
            (hn == "cdr") ||
            (
                (hn == "cadr") ||
                (
                    (hn == "cddr") ||
                    (
                        (hn == "caar") ||
                        (
                            (hn == "nth") ||
                            (
                                (hn == "first") ||
                                ((hn == "second") || ((hn == "third") || ((hn == "rest") || (hn == "last"))))
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Table-lookup primitives (`assoc`, `member`, `map-get`, `get`) whose quoted key probes do not flow into macro output.
pub fn xa_mfl_lookup_p(hn: Val) -> Val {
    ((hn == "assoc") || ((hn == "member") || ((hn == "map-get") || (hn == "get"))))
}

/// Pointer-identity (`eq`) list membership check matching AST cons nodes collected by macro-hygiene flow analysis.
pub fn xa_mfl_memq(x: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_eq(x, head(xs)) {
        true
    } else {
        xa_mfl_memq(x, tail(xs))
    }
}

/// Checks whether a symbol appears in the current flowing-names AVL set `fv` during macro-hygiene fixpoint iteration.
pub fn xa_mfl_name_in_p(v: Val, fv: Val) -> Val {
    (
        symbolp(v) &&
        ((!v.is_none()) && (!((xa_sb_has_p(string_downcase(v.to_string()), fv)).is_none())))
    )
}

/// Tests whether any variable in a `bind`/`mv-let` binder list is in the flowing-names set `fv`.
pub fn xa_mfl_names_in_p(vs: Val, fv: Val) -> Val {
    if pairp(vs).is_none() {
        None
    } else if al_truthy(&(xa_mfl_name_in_p(head(vs), fv))) {
        true
    } else {
        xa_mfl_names_in_p(tail(vs), fv)
    }
}

/// Recognizes `(quote ...)` forms during macro-hygiene flow analysis.
pub fn xa_mfl_quote_form_p(x: Val) -> Val {
    (
        pairp(x) &&
        (symbolp(head(x)) && ((string_downcase(head(x).to_string()) == "quote") && pairp(tail(x))))
    )
}

/// Recognizes quoted definition heads (`'def`, `'defun`, `'def-`, `'defun-local`, `'defmacro`) in `(list ...)` builders.
pub fn xa_mfl_definer_quote_p(x: Val) -> Val {
    if al_truthy(&(xa_mfl_quote_form_p(x))) {
        if symbolp(nth(1, x)) {
            {
                let s = string_downcase((nth(1, x)).to_string());
                (
                    (s == "def") ||
                    ((s == "defun") || ((s == "def-") || ((s == "defun-local") || (s == "defmacro"))))
                )
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Thin recursive dispatch helper invoking `xa-mfl-expr` on a subexpression during macro-hygiene flow analysis.
pub fn xa_mfl_sub(e: Val, fl: Val, fv: Val, acc: Val) -> Val {
    xa_mfl_expr(e, fl, fv, acc)
}

/// Folds `xa-mfl-sub` across an expression list under a uniform flow flag `fl`.
pub fn xa_mfl_list(xs: Val, fl: Val, fv: Val, acc: Val) -> Val {
    if pairp(xs) {
        xa_mfl_list(tail(xs), fl, fv, xa_mfl_sub(head(xs), fl, fv, acc))
    } else {
        acc
    }
}

/// lookup arguments: quoted probes are only compared, the other arguments (the table) flow with the call
/// a table that is itself computed (a call) and probed with a quoted key is data: its quoted keys must keep matching the
/// plain probe, so it is not a template and the helpers building it keep their run-time values
/// Recognizes non-quote call expressions so computed lookup tables probed by quoted keys stay unrewritten data.
pub fn xa_mfl_call_form_p(x: Val) -> Val {
    (pairp(x) && (symbolp(head(x)) && (!al_truthy(&(xa_mfl_quote_form_p(x))))))
}

/// Checks whether any argument to a lookup call is a quoted probe literal.
pub fn xa_mfl_any_quote_p(xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xa_mfl_quote_form_p(head(xs)))) {
        true
    } else {
        xa_mfl_any_quote_p(tail(xs))
    }
}

/// Propagates macro-hygiene flow to lookup table arguments while excluding quoted probes and computed tables
/// probed by quotes.
pub fn xa_mfl_lookup_args_in(xs: Val, fl: Val, qp: Val, fv: Val, acc: Val) -> Val {
    if pairp(xs) {
        xa_mfl_lookup_args_in(tail(xs), fl, qp, fv, xa_mfl_sub(head(xs), if al_truthy(&(fl)) {
            (
                (!al_truthy(&(xa_mfl_quote_form_p(head(xs))))) &&
                (!(al_truthy(&(qp)) && al_truthy(&(xa_mfl_call_form_p(head(xs))))))
            )
        } else {
            None
        }, fv, acc))
    } else {
        acc
    }
}

/// Entry point propagating macro-hygiene flow across `assoc`/`member`/`map-get`/`get` call arguments.
pub fn xa_mfl_lookup_args(xs: Val, fl: Val, fv: Val, acc: Val) -> Val {
    xa_mfl_lookup_args_in(xs, fl, xa_mfl_any_quote_p(xs), fv, acc)
}

/// (list 'def 'name ...) builds a definition: the quoted name belongs to the use site
pub fn xa_mfl_list_args(xs: Val, fv: Val, acc: Val) -> Val {
    if (pairp(xs) && al_truthy(&(xa_mfl_definer_quote_p(head(xs)))) && pairp(tail(xs))) {
        xa_mfl_list(tail(tail(xs)), true, fv, xa_mfl_sub(nth(1, xs), (!(al_truthy(&(xa_mfl_quote_form_p(nth(1, xs)))))), fv, acc))
    } else {
        xa_mfl_list(xs, true, fv, acc)
    }
}

/// Explicit-stack walk over a `quasiquote` body propagating macro-hygiene flow to depth-0 unquotes (except
/// quoted `',x` data).
pub fn xa_mfl_qq_loop(stk: Val, fl: Val, fv: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let top = head(stk);
        let q = head(top);
        let depth = tail(top);
        let rem = tail(stk);
        if pairp(q).is_none() {
            xa_mfl_qq_loop(rem, fl, fv, acc)
        } else {
            let hd = head(q);
            let tl = tail(q);
            if (symbolp(hd) && (string_downcase(hd.to_string()) == "__xa_vec_lit")) {
                xa_mfl_qq_loop(xa_chk_push_qq_list(tl, depth, rem), fl, fv, acc)
            } else if (symbolp(hd) &&
                ((string_downcase(hd.to_string()) == "unquote") ||
                    (string_downcase(hd.to_string()) == "unquote-splicing")) &&
                pairp(tl) &&
                tail(tl).is_none()) {
                if (depth == 0) {
                    xa_mfl_qq_loop(rem, fl, fv, xa_mfl_sub(head(tl), fl, fv, acc))
                } else {
                    xa_mfl_qq_loop(cons(cons(head(tl), (depth - 1)), rem), fl, fv, acc)
                }
            } else if (symbolp(hd) &&
                (string_downcase(hd.to_string()) == "quasiquote") &&
                pairp(tl) &&
                tail(tl).is_none()) {
                xa_mfl_qq_loop(cons(cons(head(tl), (depth + 1)), rem), fl, fv, acc)
            } else if (symbolp(hd) &&
                (string_downcase(hd.to_string()) == "quote") &&
                (depth == 0) &&
                pairp(tl) &&
                tail(tl).is_none() &&
                al_truthy(&(xa_mtp_hole_p(head(tl))))) {
                xa_mfl_qq_loop(rem, fl, fv, xa_mfl_sub(nth(1, head(tl)), None, fv, acc))
            } else {
                xa_mfl_qq_loop(cons(cons(hd, depth), cons(cons(tl, depth), rem)), fl, fv, acc)
            }
        }
    }
}

/// Propagates macro-hygiene flow across `cond` clauses, treating tests as non-flowing data and bodies as flowing.
pub fn xa_mfl_clauses(cls: Val, fl: Val, fv: Val, acc: Val) -> Val {
    if pairp(cls).is_none() {
        acc
    } else {
        let cl = head(cls);
        xa_mfl_clauses(tail(cls), fl, fv, (if pairp(cl).is_none() { acc } else { (if pairp(tail(cl)).is_none() { xa_mfl_sub(head(cl), fl, fv, acc) } else { xa_mfl_list(tail(cl), fl, fv, xa_mfl_sub(head(cl), None, fv, acc)) }) }))
    }
}

/// Propagates macro-hygiene flow across `case`/`match`/`recv-match` clause bodies while skipping keys/patterns.
pub fn xa_mfl_body_clauses(cls: Val, fl: Val, fv: Val, acc: Val) -> Val {
    if pairp(cls).is_none() {
        acc
    } else {
        let cl = head(cls);
        xa_mfl_body_clauses(tail(cls), fl, fv, (if pairp(cl) { xa_mfl_list(tail(cl), fl, fv, acc) } else { acc }))
    }
}

/// Propagates macro-hygiene flow into `let`/`let*` initializers only when their bound variable name is in `fv`.
pub fn xa_mfl_let_bnds(bnds: Val, fv: Val, acc: Val) -> Val {
    if pairp(bnds).is_none() {
        acc
    } else {
        let b = head(bnds);
        xa_mfl_let_bnds(tail(bnds), fv, if (pairp(b) && pairp(tail(b))) {
            xa_mfl_sub(nth(1, b), xa_mfl_name_in_p((if pairp(head(b)) { head(head(b)) } else { head(b) }), fv), fv, acc)
        } else {
            acc
        })
    }
}

/// Records flowing call nodes/callees and dispatches argument flow rules for consumer, derive, lookup,
/// `list`, and general calls.
pub fn xa_mfl_call(e: Val, hd: Val, hn: Val, tl: Val, fl: Val, fv: Val, acc: Val) -> Val {
    let acc1 = (if (al_truthy(&(fl)) && (!hd.is_none())) { cons(e, cons(hn, acc)) } else { acc });
    if al_truthy(&(xa_mfl_consume_p(hn))) {
        xa_mfl_list(tl, None, fv, acc1)
    } else if al_truthy(&(xa_mfl_derive_p(hn))) {
        xa_mfl_list(tl, fl, fv, acc1)
    } else if al_truthy(&(xa_mfl_lookup_p(hn))) {
        xa_mfl_lookup_args(tl, fl, fv, acc1)
    } else if ((hn == "map-get-or") || (hn == "get-or")) {
        if (pairp(tl) && pairp(tail(tl))) {
            let acc2 = xa_mfl_lookup_args(vec![head(tl), nth(1, tl)], fl, fv, acc1);
            xa_mfl_list(tail(tail(tl)), fl, fv, acc2)
        } else {
            xa_mfl_list(tl, fl, fv, acc1)
        }
    } else if (hn == "list") {
        xa_mfl_list_args(tl, fv, acc1)
    } else {
        xa_mfl_list(tl, true, fv, acc1)
    }
}

/// Core macro-hygiene flow walker collecting template quasiquotes, flowing quoted symbols, and flowing
/// variable/helper names.
pub fn xa_mfl_expr(e: Val, fl: Val, fv: Val, acc: Val) -> Val {
    if symbolp(e) {
        if (al_truthy(&(fl)) && (!e.is_none())) {
            cons(string_downcase(e.to_string()), acc)
        } else {
            acc
        }
    } else if pairp(e).is_none() {
        acc
    } else {
        let hd = head(e);
        let tl = tail(e);
        if symbolp(hd).is_none() {
            xa_mfl_list(e, true, fv, acc)
        } else {
            let hn = string_downcase(hd.to_string());
            if (hn == "__xa_vec_lit") {
                acc
            } else if (hn == "quote") {
                if (al_truthy(&(fl)) && pairp(tl) && symbolp(head(tl)) && (!head(tl).is_none())) {
                    cons(e, acc)
                } else {
                    acc
                }
            } else if (hn == "quasiquote") {
                if (pairp(tl) && tail(tl).is_none()) {
                    xa_mfl_qq_loop(vec![cons(head(tl), 0)], fl, fv, (if al_truthy(&(fl)) { cons(e, acc) } else { acc }))
                } else {
                    acc
                }
            } else if (hn == "if") {
                if pairp(tl) {
                    xa_mfl_list(tail(tl), fl, fv, xa_mfl_sub(head(tl), None, fv, acc))
                } else {
                    acc
                }
            } else if (hn == "cond") {
                xa_mfl_clauses(tl, fl, fv, acc)
            } else if ((hn == "let") || (hn == "let*") || (hn == "par-let")) {
                if pairp(tl) {
                    xa_mfl_list(tail(tl), fl, fv, xa_mfl_let_bnds(head(tl), fv, acc))
                } else {
                    acc
                }
            } else if ((hn == "bind") || (hn == "mv-let")) {
                if (pairp(tl) && pairp(tail(tl))) {
                    xa_mfl_list(tail(tail(tl)), fl, fv, xa_mfl_sub(nth(1, tl), xa_mfl_names_in_p(head(tl), fv), fv, acc))
                } else {
                    acc
                }
            } else if (hn == "lambda") {
                if pairp(tl) {
                    xa_mfl_list(tail(tl), fl, fv, acc)
                } else {
                    acc
                }
            } else if (hn == "case") {
                if pairp(tl) {
                    xa_mfl_body_clauses(tail(tl), fl, fv, xa_mfl_sub(head(tl), None, fv, acc))
                } else {
                    acc
                }
            } else if (hn == "match") {
                if pairp(tl) {
                    xa_mfl_body_clauses(tail(tl), fl, fv, xa_mfl_sub(head(tl), true, fv, acc))
                } else {
                    acc
                }
            } else if (hn == "recv-match") {
                xa_mfl_body_clauses(tl, fl, fv, acc)
            } else if ((hn == "and") ||
                (hn == "or") ||
                (hn == "progn") ||
                (hn == "values") ||
                (hn == "catch-return") ||
                (hn == "return-val") ||
                (hn == "with-arena") ||
                (hn == "future") ||
                (hn == "->>")) {
                xa_mfl_list(tl, fl, fv, acc)
            } else {
                xa_mfl_call(e, hd, hn, tl, fl, fv, acc)
            }
        }
    }
}

/// Walks a function/macro body sequence so only the final tail expression inherits return flow `t`.
pub fn xa_mfl_body_loop(xs: Val, fv: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        acc
    } else if pairp(tail(xs)).is_none() {
        xa_mfl_sub(head(xs), true, fv, acc)
    } else {
        xa_mfl_body_loop(tail(xs), fv, xa_mfl_sub(head(xs), None, fv, acc))
    }
}

/// the analysable functions of a module: (macro-p name body-forms); macros always return their body's value,
/// helper functions only when some flowing position names them (name in fv)
pub fn xa_mfl_specs(forms: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        xa_mfl_specs(tail(forms), if (pairp(f) && symbolp(head(f)) && pairp(tail(f)) && pairp(tail(tail(f)))) {
            {
                let hn = string_downcase(head(f).to_string());
                if ((hn == "defmacro") && symbolp(nth(1, f))) {
                    cons(vec![true, "", tail(tail(tail(f)))], acc)
                } else if (((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) &&
                    (!((xa_def_hdr_name(nth(1, f))).is_none()))) {
                    cons(
                        vec![
                            None,
                            string_downcase((xa_def_hdr_name(nth(1, f))).to_string()),
                            nth(4, xa_split_defun_sig(tail(tail(tail(f)))))
                        ],
                        acc
                    )
                } else {
                    acc
                }
            }
        } else {
            acc
        })
    }
}

/// Fast-path check reporting whether a module defines at least one `defmacro` needing hygiene flow analysis.
pub fn xa_mfl_has_macro_p(specs: Val) -> Val {
    if specs.is_none() {
        None
    } else if al_truthy(&(head(head(specs)))) {
        true
    } else {
        xa_mfl_has_macro_p(tail(specs))
    }
}

/// Runs one flow-analysis sweep over all module macros plus any helper functions currently in `fv`.
pub fn xa_mfl_pass(specs: Val, fv: Val, acc: Val) -> Val {
    if specs.is_none() {
        acc
    } else {
        let sp = head(specs);
        xa_mfl_pass(tail(specs), fv, if (al_truthy(&(nth(0, sp))) || (!((xa_sb_has_p(nth(1, sp), fv)).is_none()))) {
            xa_mfl_body_loop(nth(2, sp), fv, acc)
        } else {
            acc
        })
    }
}

/// Adds newly discovered flowing variable and helper names from a pass accumulator into the `fv` AVL set.
pub fn xa_mfl_grow(acc: Val, fv: Val) -> Val {
    if acc.is_none() {
        fv
    } else if (stringp(head(acc)) && (xa_sb_has_p(head(acc), fv)).is_none()) {
        xa_mfl_grow(tail(acc), xa_avl_put(head(acc), true, fv))
    } else {
        xa_mfl_grow(tail(acc), fv)
    }
}

/// Filters the pass accumulator down to AST pair nodes proven to flow into macro expansions.
pub fn xa_mfl_nodes(acc: Val, out: Val) -> Val {
    if acc.is_none() {
        out
    } else if pairp(head(acc)) {
        xa_mfl_nodes(tail(acc), cons(head(acc), out))
    } else {
        xa_mfl_nodes(tail(acc), out)
    }
}

/// Iterates `xa-mfl-pass` to a fixpoint over `fv`, returning `(flowing-names . template-nodes)` for the module.
pub fn xa_mfl_fix(specs: Val, fv: Val) -> Val {
    let acc = xa_mfl_pass(specs, fv, None);
    let nf = xa_mfl_grow(acc, fv);
    if al_eq(nf, fv) {
        cons(fv, xa_mfl_nodes(acc, None))
    } else {
        xa_mfl_fix(specs, nf)
    }
}

/// (flowing-names . template-nodes) of a module body (list of forms)
pub fn xa_mfl_module(forms: Val) -> Val {
    let specs = xa_mfl_specs(forms, None);
    if al_truthy(&(xa_mfl_has_macro_p(specs))) {
        xa_mfl_fix(specs, None)
    } else {
        cons(None, None)
    }
}

/// ---- scope-aware template walker ----
/// Recognizes 1-argument `unquote` or `unquote-splicing` template holes inside a quasiquote.
pub fn xa_mtp_hole_p(x: Val) -> Val {
    if pairp(x) {
        if symbolp(head(x)) {
            if pairp(tail(x)) {
                if tail(tail(x)).is_none() {
                    {
                        let hn = string_downcase(head(x).to_string());
                        ((hn == "unquote") || (hn == "unquote-splicing"))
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

/// Rewrites the expression inside a macro-template `,x` or `,@x` hole in the defining macro's lexical environment.
pub fn xa_mtp_hole(x: Val, mlex: Val, env: Val) -> Val {
    vec![head(x), xa_mod_rw_expr(nth(1, x), mlex, env)]
}

/// template data / unsupported shapes: nothing is renamed, only unquote holes are processed
pub fn xa_mtp_opaque(f: Val, mlex: Val, env: Val) -> Val {
    xa_mod_rw_qq_eval(f, 0, mlex, env, None)
}

/// Qualifies a free symbol inside a macro template while leaving unrecognized pre-qualified `other/name`
/// symbols untouched.
pub fn xa_mtp_sym(s: Val, sc: Val, env: Val) -> Val {
    let nm = string_downcase(s.to_string());
    let sl = xa_mod_last_slash(nm, 0, -1);
    if ((sl >= 0) &&
        ((sl <= 0) ||
            (xa_sb_has_p(
                (&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                nth(5, env)
            )).is_none())) {
        s
    } else {
        xa_mod_rw_sym(s, sc, None, env)
    }
}

/// Adds a parameter or binder symbol (ignoring `&rest` and holes) to the template walker's local scope set.
pub fn xa_mtp_bind(x: Val, sc: Val) -> Val {
    let s = (if (pairp(x) && xa_mtp_hole_p(x).is_none()) { head(x) } else { x });
    if (symbolp(s) && (!s.is_none()) && (!(string_downcase(s.to_string()) == "&rest"))) {
        xa_avl_put(string_downcase(s.to_string()), true, sc)
    } else {
        sc
    }
}

/// Reverses accumulated prefix elements onto a dotted or unquoted tail during template list rewriting.
pub fn xa_mtp_rev_onto(acc: Val, tail_2: Val) -> Val {
    if acc.is_none() {
        tail_2
    } else {
        xa_mtp_rev_onto(tail(acc), cons(head(acc), tail_2))
    }
}

/// Thin dispatch helper invoking `xa-mtp-expr-tp` on a template subform with the active type-parameter set.
pub fn xa_mtp_sub(f: Val, sc: Val, mlex: Val, env: Val, tpset: Val) -> Val {
    xa_mtp_expr_tp(f, sc, mlex, env, tpset)
}

/// Rewrites a template list element-by-element while preserving improper tails and unquote-tail holes.
pub fn xa_mtp_list_loop(xs: Val, sc: Val, mlex: Val, env: Val, tpset: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs).is_none() {
        xa_mtp_rev_onto(acc, xs)
    } else if al_truthy(&(xa_mtp_hole_p(xs))) {
        xa_mtp_rev_onto(acc, xa_mtp_hole(xs, mlex, env))
    } else {
        xa_mtp_list_loop(tail(xs), sc, mlex, env, tpset, cons(xa_mtp_sub(head(xs), sc, mlex, env, tpset), acc))
    }
}

/// Entry point rewriting all elements of a code list inside a macro quasiquote template.
pub fn xa_mtp_list(xs: Val, sc: Val, mlex: Val, env: Val, tpset: Val) -> Val {
    xa_mtp_list_loop(xs, sc, mlex, env, tpset, None)
}

/// names a (proper) parameter / variable list binds; nil when the shape is not a plain list of symbols,
/// typed pairs (name type [default]) and unquote holes
pub fn xa_mtp_params_ok(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if pairp(ps).is_none() {
        None
    } else if al_truthy(&(xa_mtp_hole_p(ps))) {
        true
    } else {
        let p = head(ps);
        if (symbolp(p) ||
            al_truthy(&(xa_mtp_hole_p(p))) ||
            (pairp(p) &&
                (symbolp(head(p)) || al_truthy(&(xa_mtp_hole_p(head(p))))) &&
                pairp(tail(p)) &&
                al_truthy(&(xa_proper_list_p(p))) &&
                (xa_list_len(p) <= 3))) {
            xa_mtp_params_ok(tail(ps))
        } else {
            None
        }
    }
}

/// Qualifies a non-hole type symbol inside a macro template while keeping `!T` unique annotations, `tpset` type
/// parameters, and unrecognized pre-qualified `other/T` symbols unprefixed.
pub fn xa_mtp_type_sym(s: Val, tpset: Val, env: Val) -> Val {
    let raw = s.to_string();
    if ((raw.len() > 0) && (al_at(raw, 0) == 33)) {
        s
    } else {
        let nm = string_downcase(raw);
        let sl = xa_mod_last_slash(nm, 0, -1);
        if ((sl >= 0) &&
            ((sl <= 0) ||
                (xa_sb_has_p(
                    (&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                    nth(5, env)
                )).is_none())) {
            s
        } else {
            xa_mod_rw_sym(s, tpset, true, env)
        }
    }
}

/// Explicit-stack evaluator qualifying compound template type annotations while routing unquote holes at any depth
/// through `xa-mtp-hole` in the macro's lexical environment.
pub fn xa_mtp_type_eval(texpr: Val, tpset: Val, mlex: Val, env: Val, kstk: Val) -> Val {
    if al_truthy(&(xa_mtp_hole_p(texpr))) {
        xa_mtp_type_cont(xa_mtp_hole(texpr, mlex, env), tpset, mlex, env, kstk)
    } else if (symbolp(texpr) && (!texpr.is_none())) {
        xa_mtp_type_cont(xa_mtp_type_sym(texpr, tpset, env), tpset, mlex, env, kstk)
    } else if pairp(texpr) {
        xa_mtp_type_eval(head(texpr), tpset, mlex, env, cons(vec![0, None, tail(texpr)], kstk))
    } else {
        xa_mtp_type_cont(texpr, tpset, mlex, env, kstk)
    }
}

/// Continuation step of `xa-mtp-type-eval` rebuilding rewritten compound template type lists and unquote tails.
pub fn xa_mtp_type_cont(val: Val, tpset: Val, mlex: Val, env: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let ndone = cons(val, nth(1, fr));
        let todo = nth(2, fr);
        if todo.is_none() {
            xa_mtp_type_cont(reverse(ndone), tpset, mlex, env, rem)
        } else if al_truthy(&(xa_mtp_hole_p(todo))) {
            xa_mtp_type_cont(xa_mtp_rev_onto(ndone, xa_mtp_hole(todo, mlex, env)), tpset, mlex, env, rem)
        } else if pairp(todo).is_none() {
            xa_mtp_type_cont(xa_mtp_rev_onto(ndone, todo), tpset, mlex, env, rem)
        } else {
            xa_mtp_type_eval(head(todo), tpset, mlex, env, cons(vec![0, ndone, tail(todo)], rem))
        }
    }
}

/// Rewrites a template type annotation recursively so unquote holes at any depth run in the macro's lexical
/// environment while non-hole type names are module-qualified with `tpset` left unprefixed.
pub fn xa_mtp_type(texpr: Val, tpset: Val, mlex: Val, env: Val) -> Val {
    xa_mtp_type_eval(texpr, tpset, mlex, env, None)
}

/// Collects literal parameter binders before any refinement is rewritten, leaving unquote holes opaque.
pub fn xa_mtp_params_scope(ps: Val, sc: Val) -> Val {
    if (pairp(ps).is_none() || al_truthy(&(xa_mtp_hole_p(ps)))) {
        sc
    } else {
        xa_mtp_params_scope(tail(ps), xa_mtp_bind(head(ps), sc))
    }
}

/// Rewrites parameter type annotations and refinements using the full parameter scope for predicates.
pub fn xa_mtp_params_loop(ps: Val, sc: Val, mlex: Val, env: Val, tpset: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else if pairp(ps).is_none() {
        xa_mtp_rev_onto(acc, ps)
    } else if al_truthy(&(xa_mtp_hole_p(ps))) {
        xa_mtp_rev_onto(acc, xa_mtp_hole(ps, mlex, env))
    } else {
        let p = head(ps);
        xa_mtp_params_loop(tail(ps), sc, mlex, env, tpset, cons(
            (if al_truthy(&(xa_mtp_hole_p(p))) { xa_mtp_hole(p, mlex, env) } else { (if pairp(p) { {
                let pn = (if al_truthy(&(xa_mtp_hole_p(head(p)))) { xa_mtp_hole(head(p), mlex, env) } else { head(p) });
                if pairp(tail(tail(p))) {
                    vec![pn, xa_mtp_rtype(nth(1, p), tpset, mlex, env, sc), xa_mtp_sub(nth(2, p), sc, mlex, env, tpset)]
                } else {
                    vec![pn, xa_mtp_rtype(nth(1, p), tpset, mlex, env, sc)]
                }
            } } else { p }) }),
            acc
        ))
    }
}

/// Returns the rewritten binder list and its full lexical scope for the template's body and contracts.
pub fn xa_mtp_params(ps: Val, sc: Val, mlex: Val, env: Val, tpset: Val) -> Val {
    let psc = xa_mtp_params_scope(ps, sc);
    cons(xa_mtp_params_loop(ps, psc, mlex, env, tpset, None), psc)
}

/// Rewrites a `(lambda params [-> ret] body...)` form inside a macro template with parameter scoping, falling back to
/// opaque on exotic shapes.
pub fn xa_mtp_lambda(f: Val, sc: Val, mlex: Val, env: Val, tpset: Val) -> Val {
    if (pairp(tail(f)) && al_truthy(&(xa_mtp_params_ok(nth(1, f))))) {
        let pr = xa_mtp_params(nth(1, f), sc, mlex, env, tpset);
        let rest = tail(tail(f));
        if al_truthy(&(xa_defun_has_ret_p(rest))) {
            cons(
                head(f),
                cons(
                    head(pr),
                    cons(
                        sym("->"),
                        cons(
                            xa_mtp_ret(nth(1, rest), tail(pr), mlex, env, tpset),
                            xa_mtp_list(tail(tail(rest)), tail(pr), mlex, env, tpset)
                        )
                    )
                )
            )
        } else {
            cons(head(f), cons(head(pr), xa_mtp_list(rest, tail(pr), mlex, env, tpset)))
        }
    } else {
        xa_mtp_opaque(f, mlex, env)
    }
}

/// Validates a template def header: a symbol, a hole, or a generic `(name tp...)` whose head is a symbol or hole
/// and whose type parameters are plain symbols.
pub fn xa_mtp_def_hdr_ok(hdr: Val) -> Val {
    if symbolp(hdr) {
        (!hdr.is_none())
    } else if al_truthy(&(xa_mtp_hole_p(hdr))) {
        true
    } else if (pairp(hdr) &&
        al_truthy(&(xa_proper_list_p(hdr))) &&
        pairp(tail(hdr)) &&
        ((symbolp(head(hdr)) && (!head(hdr).is_none())) || al_truthy(&(xa_mtp_hole_p(head(hdr)))))) {
        xa_mtp_syms_p(tail(hdr))
    } else {
        None
    }
}

/// Tests that every element of a proper list is a non-nil symbol (template generic type parameters).
pub fn xa_mtp_syms_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (symbolp(head(xs)) && (!head(xs).is_none())) {
        xa_mtp_syms_p(tail(xs))
    } else {
        None
    }
}

/// Explicit-stack predicate detecting whether a template return-annotation subform mentions `result` outside
/// quoted data and unquote holes.
pub fn xa_mtp_mentions_result_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let expr = head(stk);
        let rem = tail(stk);
        if al_truthy(&(xa_mtp_hole_p(expr))) {
            xa_mtp_mentions_result_p(rem)
        } else if symbolp(expr) {
            if (string_downcase(expr.to_string()) == "result") {
                true
            } else {
                xa_mtp_mentions_result_p(rem)
            }
        } else if pairp(expr) {
            let hd = head(expr);
            if (symbolp(hd) &&
                ((string_downcase(hd.to_string()) == "quote") || (hd.to_string() == "__xa_vec_lit"))) {
                xa_mtp_mentions_result_p(rem)
            } else {
                xa_mtp_mentions_result_p(cons(head(expr), cons(tail(expr), rem)))
            }
        } else {
            xa_mtp_mentions_result_p(rem)
        }
    }
}

/// Mirrors `xa-mod-rw-ret-sig`: decides whether a 2-element `(T P)` template return spec is a refinement
/// `(Type (pred result ...))` rather than a generic type application, handling unquote holes cleanly. A compound
/// non-hole `T` (an inline spec, `(? spec)`) heads no type application, so a predicate-shaped `P` (a call form, a hole
/// or `result` unless a 0-arity type of that name hides it, `xa-ref-ret-pred-form-p`) makes it a refinement; tested
/// after the hole arm, an unquoted `P` left the module helper in `-> ((i64 p (pos-p p)) ,pred)` bare. Behind a hole `T`,
/// a call-form `P` is a refinement unless it reads as a type argument (`xa-mtp-type-call-p`), as alien-eval reads it:
/// `-> (,ty (pos-p x))` qualifies `m/pos-p`, while `(Box Result)`, `(i64 result ...)` or a record field item stay types
/// even though they mention `result`. A one-field `(record (:k T))` is no `(T pred)`: its field rewritten as a predicate,
/// `(:a Foo)` lost the module type. A bare `result` there is the predicate unless a type of that name can stand for it
/// (`xa-mod-ret-result-p`). Nor is a container whose element types reach a spec (`xa-mod-ctr-spec-p`), even when the spec
/// reads `result`: as a predicate, `-> (vec (i64 p (> p (len result))))` had its binder `p` qualified like a helper.
pub fn xa_mtp_ret_refined_p(rawret: Val, env: Val, tpset: Val) -> Val {
    let t0 = head(rawret);
    let p0 = nth(1, rawret);
    let res_is_tp = ((!tpset.is_none()) && (!((xa_sb_has_p("result", tpset)).is_none())));
    let ment_res = (if res_is_tp.is_none() { xa_mtp_mentions_result_p(vec![p0]) } else { None });
    if (pairp(t0) && xa_mtp_hole_p(t0).is_none()) {
        xa_ref_ret_pred_form_p(p0, xa_mod_result_tn(env), tpset)
    } else if al_truthy(&(xa_mod_ret_result_p(t0, p0, env, tpset))) {
        true
    } else if al_truthy(&(xa_mtp_hole_p(p0))) {
        None
    } else if pairp(p0).is_none() {
        None
    } else if al_truthy(&(xa_mtp_hole_p(t0))) {
        al_or(
            xa_ret_pred_head_ctx_p(p0, vec![sym("env"), env]),
            || (xa_mtp_type_call_p(p0, env, tpset)).is_none()
        )
    } else if symbolp(t0) {
        let ts = string_downcase(t0.to_string());
        if al_truthy(&(xa_str_in(ts, "values", "fn", "struct", "?", "tuple", "record", "!record"))) {
            None
        } else if ((xa_mod_type_arity(t0, env) == 1) && ment_res.is_none()) {
            None
        } else if (((ts == "list") ||
                (ts == "vec") ||
                (ts == "pvec") ||
                (ts == "!vec") ||
                (ts == "future") ||
                (ts == "pid")) &&
            ment_res.is_none() &&
            (xa_ret_pred_head_ctx_p(p0, vec![sym("env"), env])).is_none()) {
            None
        } else if al_truthy(&(xa_mod_ctr_spec_p(rawret, tpset, env))) {
            None
        } else {
            true
        }
    } else {
        true
    }
}

/// True when the call form `p0` behind a hole return head `(,ty p0)` reads as a type argument, so `(,ty p0)` is the
/// type application it spells: its head is no symbol (a hole included), an `(or ...)` the predicate test declined (a
/// union of types), a builtin or `!` unique type name, `record`, a keyword (a `(:k T)` field item of `,ty` = `record`),
/// a quoted singleton, a type parameter, or a type the module sees.
pub fn xa_mtp_type_call_p(p0: Val, env: Val, tpset: Val) -> Val {
    let h = head(p0);
    if symbolp(h).is_none() {
        true
    } else {
        if h.is_none() {
            true
        } else {
            al_or(
                xa_ret_pred_head_sym_p(h),
                || al_or(
                    xa_sym_bang_p(h),
                    || al_or(
                        xa_prim_type_name_p(string_downcase(h.to_string())),
                        || al_or(
                            xa_str_in(string_downcase(h.to_string()), "quote", "opt", "record"),
                            || (
                                (!xa_rec_kw_name(h).is_none()) ||
                                (
                                    (!((xa_sb_has_p(string_downcase(h.to_string()), tpset)).is_none())) ||
                                    (!((xa_mod_type_arity(h, env)).is_none()))
                                )
                            )
                        )
                    )
                )
            )
        }
    }
}

/// Rewrites a template def's `->` return spec: a hole in the macro's lexical environment, a refinement as a
/// rewritten type plus a predicate scoped over params and `result`, otherwise a rewritten compound type. The type
/// heading a refinement goes through `xa-mtp-rtype` with that scope as well: rewritten as a plain type, the module
/// helper in `-> ((i64 p (pos-p p)) (< result 10))` stayed bare and called a top-level `pos-p` at the use site. So
/// does every type after a hole head, `(,ty T ...)` (`xa-mtp-rtype`), which `,ty` may make the `(? T)`, `(values T ...)`
/// or `(record ...)` wrapper a spec is read through: `-> (,ty (i64 p (pos-p p)))` left `pos-p` bare for `,ty` = `?`.
pub fn xa_mtp_ret(rawret: Val, sc: Val, mlex: Val, env: Val, tpset: Val) -> Val {
    let two = if pairp(rawret) {
        if al_truthy(&(xa_proper_list_p(rawret))) {
            (pairp(tail(rawret)) && tail(tail(rawret)).is_none())
        } else {
            None
        }
    } else {
        None
    };
    let rsc = xa_avl_put("result", true, sc);
    if al_truthy(&(xa_mtp_hole_p(rawret))) {
        xa_mtp_hole(rawret, mlex, env)
    } else if (al_truthy(&(two)) && al_truthy(&(xa_mtp_ret_refined_p(rawret, env, tpset)))) {
        vec![
            xa_mtp_rtype(head(rawret), tpset, mlex, env, rsc),
            xa_mtp_expr_tp(nth(1, rawret), rsc, mlex, env, tpset)
        ]
    } else {
        xa_mtp_rtype(rawret, tpset, mlex, env, rsc)
    }
}

/// Rewrites leading `requires`/`ensures`/`decreases` clauses of a template `def` body (putting `result` in scope
/// only inside `ensures`), then rewrites the remaining body forms without `result` in scope.
pub fn xa_mtp_contracts_body(xs: Val, sc: Val, mlex: Val, env: Val, tpset: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs).is_none() {
        xa_mtp_rev_onto(acc, xs)
    } else if al_truthy(&(xa_mtp_hole_p(xs))) {
        xa_mtp_rev_onto(acc, xa_mtp_hole(xs, mlex, env))
    } else {
        let f = head(xs);
        if al_truthy(&(xa_mtp_hole_p(f))) {
            xa_mtp_contracts_body(tail(xs), sc, mlex, env, tpset, cons(xa_mtp_hole(f, mlex, env), acc))
        } else if ((!tail(xs).is_none()) && pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "ensures") {
                xa_mtp_contracts_body(tail(xs), sc, mlex, env, tpset, cons(cons(head(f), xa_mtp_list(tail(f), xa_avl_put("result", true, sc), mlex, env, tpset)), acc))
            } else if ((hn == "requires") || (hn == "decreases")) {
                xa_mtp_contracts_body(tail(xs), sc, mlex, env, tpset, cons(cons(head(f), xa_mtp_list(tail(f), sc, mlex, env, tpset)), acc))
            } else {
                xa_mtp_list_loop(xs, sc, mlex, env, tpset, acc)
            }
        } else {
            xa_mtp_list_loop(xs, sc, mlex, env, tpset, acc)
        }
    }
}

/// (def name params [-> ret] [caps] body...) emitted by a template, with a plain, hole, or generic `(name tp...)`
/// header (a nested `defmacro` keeps its plain body): the name belongs to the use site, params scope contracts and
/// body (`result` only in return refinements and `ensures`), and parameter/return/body types thread `tpset`.
pub fn xa_mtp_def(f: Val, sc: Val, mlex: Val, env: Val, tpset: Val) -> Val {
    let hdr = (if pairp(tail(f)) { nth(1, f) } else { None });
    let shape_ok = if pairp(tail(f)) {
        if pairp(tail(tail(f))) {
            if al_truthy(&(xa_mtp_def_hdr_ok(hdr))) {
                if al_truthy(&(if symbolp(hdr) {
                        true
                    } else {
                        al_or(xa_mtp_hole_p(hdr), || (string_downcase(head(f).to_string()) == "defmacro").is_none())
                    })) {
                    xa_mtp_params_ok(nth(2, f))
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
    let isdm = (string_downcase(head(f).to_string()) == "defmacro");
    let sig = (if shape_ok.is_none() { None } else { (if al_truthy(&(isdm)) { vec![None, None, None, None, tail(tail(tail(f)))] } else { xa_split_defun_sig(tail(tail(tail(f)))) }) });
    if al_truthy(&(shape_ok)) {
        let genp = (pairp(hdr) && xa_mtp_hole_p(hdr).is_none());
        let tpset1 = if al_truthy(&(genp)) {
            xa_str_list_to_avl(xa_mtp_tparam_names(tail(hdr), None), tpset)
        } else {
            tpset
        };
        let pr = xa_mtp_params(nth(2, f), sc, mlex, env, tpset1);
        let bsc = tail(pr);
        let nhdr = (if al_truthy(&(xa_mtp_hole_p(hdr))) { xa_mtp_hole(hdr, mlex, env) } else { (if (al_truthy(&(genp)) && al_truthy(&(xa_mtp_hole_p(head(hdr))))) { cons(xa_mtp_hole(head(hdr), mlex, env), tail(hdr)) } else { hdr }) });
        let nret = (if al_truthy(&(nth(0, sig))) { xa_mtp_ret(nth(1, sig), bsc, mlex, env, tpset1) } else { None });
        let nbody = if al_truthy(&(isdm)) {
            xa_mtp_list(nth(4, sig), bsc, mlex, env, tpset1)
        } else {
            xa_mtp_contracts_body(nth(4, sig), bsc, mlex, env, tpset1, None)
        };
        let withcap = if al_truthy(&(nth(2, sig))) {
            cons(xa_mtp_opaque(nth(3, sig), mlex, env), nbody)
        } else {
            nbody
        };
        cons(
            head(f),
            cons(
                nhdr,
                cons(
                    head(pr),
                    (if al_truthy(&(nth(0, sig))) { cons(sym("->"), cons(nret, withcap)) } else { withcap })
                )
            )
        )
    } else {
        xa_mtp_opaque(f, mlex, env)
    }
}

/// Lowercase names of a template def's generic type parameter symbols.
pub fn xa_mtp_tparam_names(tps: Val, acc: Val) -> Val {
    if tps.is_none() {
        reverse(acc)
    } else {
        xa_mtp_tparam_names(tail(tps), cons(string_downcase(head(tps).to_string()), acc))
    }
}

/// Validates that a template `let`/`let*`/`par-let` binding list has recognizable binder shapes before
/// scope-aware rewriting.
pub fn xa_mtp_bnds_ok(bnds: Val) -> Val {
    if bnds.is_none() {
        true
    } else if pairp(bnds).is_none() {
        None
    } else {
        let b = head(bnds);
        if ((symbolp(b) && (!b.is_none())) ||
            al_truthy(&(xa_mtp_hole_p(b))) ||
            (pairp(b) &&
                al_truthy(&(xa_proper_list_p(b))) &&
                pairp(tail(b)) &&
                tail(tail(b)).is_none() &&
                (symbolp(head(b)) ||
                    al_truthy(&(xa_mtp_hole_p(head(b)))) ||
                    (pairp(head(b)) &&
                        (symbolp(head(head(b))) || al_truthy(&(xa_mtp_hole_p(head(head(b)))))) &&
                        pairp(tail(head(b))) &&
                        tail(tail(head(b))).is_none())))) {
            xa_mtp_bnds_ok(tail(bnds))
        } else {
            None
        }
    }
}

/// rewrite the inits of a let-style binding list; returns (rewritten-bindings . scope-for-body). A typed binder's spec
/// sees the binder itself as well (`xa-mod-rw-bnd-pair`).
pub fn xa_mtp_bnds_loop(bnds: Val, sc: Val, isstar: Val, nsc: Val, mlex: Val, env: Val, tpset: Val, acc: Val) -> Val {
    if pairp(bnds).is_none() {
        cons(reverse(acc), nsc)
    } else {
        let b = head(bnds);
        if al_truthy(&(xa_mtp_hole_p(b))) {
            xa_mtp_bnds_loop(tail(bnds), sc, isstar, nsc, mlex, env, tpset, cons(xa_mtp_hole(b, mlex, env), acc))
        } else if pairp(b) {
            let lhs = head(b);
            let init = xa_mtp_sub(nth(1, b), (if al_truthy(&(isstar)) { nsc } else { sc }), mlex, env, tpset);
            let nlhs = (if al_truthy(&(xa_mtp_hole_p(lhs))) { xa_mtp_hole(lhs, mlex, env) } else { (if pairp(lhs) { vec![
                if al_truthy(&(xa_mtp_hole_p(head(lhs)))) {
                    xa_mtp_hole(head(lhs), mlex, env)
                } else {
                    head(lhs)
                },
                xa_mtp_rtype(nth(1, lhs), tpset, mlex, env, xa_mtp_bind(lhs, (if al_truthy(&(isstar)) { nsc } else { sc })))
            ] } else { lhs }) });
            xa_mtp_bnds_loop(tail(bnds), sc, isstar, xa_mtp_bind(lhs, nsc), mlex, env, tpset, cons(vec![nlhs, init], acc))
        } else {
            xa_mtp_bnds_loop(tail(bnds), sc, isstar, xa_mtp_bind(b, nsc), mlex, env, tpset, cons(b, acc))
        }
    }
}

/// Rewrites a template `let`/`let*`/`par-let` with proper parallel/sequential scoping, falling back to
/// opaque on exotic shapes.
pub fn xa_mtp_let(f: Val, sc: Val, mlex: Val, env: Val, tpset: Val) -> Val {
    let bnds = nth(1, f);
    if pairp(tail(f)).is_none() {
        xa_mtp_opaque(f, mlex, env)
    } else if al_truthy(&(xa_mtp_hole_p(bnds))) {
        cons(head(f), cons(xa_mtp_hole(bnds, mlex, env), xa_mtp_list(tail(tail(f)), sc, mlex, env, tpset)))
    } else if al_truthy(&(xa_mtp_bnds_ok(bnds))) {
        let isstar = (string_downcase(head(f).to_string()) == "let*");
        let br = xa_mtp_bnds_loop(bnds, sc, isstar, sc, mlex, env, tpset, None);
        cons(head(f), cons(head(br), xa_mtp_list(tail(tail(f)), tail(br), mlex, env, tpset)))
    } else {
        xa_mtp_opaque(f, mlex, env)
    }
}

/// Rewrites a template `bind`/`mv-let` form, qualifying the producer in outer scope and body in extended binder scope.
pub fn xa_mtp_bind_form(f: Val, sc: Val, mlex: Val, env: Val, tpset: Val) -> Val {
    if (pairp(tail(f)) && pairp(tail(tail(f))) && al_truthy(&(xa_mtp_params_ok(nth(1, f))))) {
        let pr = xa_mtp_params(nth(1, f), sc, mlex, env, tpset);
        cons(
            head(f),
            cons(
                head(pr),
                cons(
                    xa_mtp_sub(nth(2, f), sc, mlex, env, tpset),
                    xa_mtp_list(tail(tail(tail(f))), tail(pr), mlex, env, tpset)
                )
            )
        )
    } else {
        xa_mtp_opaque(f, mlex, env)
    }
}

/// Rewrites all `cond` clauses inside a macro template while preserving unquote-hole clauses and dotted tails.
pub fn xa_mtp_cond_cls(cls: Val, sc: Val, mlex: Val, env: Val, tpset: Val, acc: Val) -> Val {
    if cls.is_none() {
        reverse(acc)
    } else if pairp(cls).is_none() {
        xa_mtp_rev_onto(acc, cls)
    } else if al_truthy(&(xa_mtp_hole_p(cls))) {
        xa_mtp_rev_onto(acc, xa_mtp_hole(cls, mlex, env))
    } else {
        let cl = head(cls);
        xa_mtp_cond_cls(tail(cls), sc, mlex, env, tpset, cons(
            if al_truthy(&(xa_mtp_hole_p(cl))) {
                xa_mtp_hole(cl, mlex, env)
            } else {
                xa_mtp_list(cl, sc, mlex, env, tpset)
            },
            acc
        ))
    }
}

/// Rewrites `case` clause bodies inside a macro template while keeping key datums opaque (only expanding unquote holes).
pub fn xa_mtp_case_cls(cls: Val, sc: Val, mlex: Val, env: Val, tpset: Val, acc: Val) -> Val {
    if cls.is_none() {
        reverse(acc)
    } else if pairp(cls).is_none() {
        xa_mtp_rev_onto(acc, cls)
    } else if al_truthy(&(xa_mtp_hole_p(cls))) {
        xa_mtp_rev_onto(acc, xa_mtp_hole(cls, mlex, env))
    } else {
        let cl = head(cls);
        xa_mtp_case_cls(tail(cls), sc, mlex, env, tpset, cons(
            (if al_truthy(&(xa_mtp_hole_p(cl))) { xa_mtp_hole(cl, mlex, env) } else { (if pairp(cl) { cons(xa_mtp_opaque(head(cl), mlex, env), xa_mtp_list(tail(cl), sc, mlex, env, tpset)) } else { cl }) }),
            acc
        ))
    }
}

/// Explicit-stack check detecting whether a template match pattern contains any `,` or `,@` unquote holes.
pub fn xa_mtp_pat_has_hole(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else if al_truthy(&(xa_mtp_hole_p(head(stk)))) {
        true
    } else if pairp(head(stk)) {
        xa_mtp_pat_has_hole(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    } else {
        xa_mtp_pat_has_hole(tail(stk))
    }
}

/// Variables an opaque (hole-carrying) pattern may bind: every binder symbol (including record pun `(:k)` and
/// `(: pat T)` / `(:k :opt pat [dflt])`) except list heads, quoted data, `_`, `t`, and `nil`.
pub fn xa_mtp_pat_syms(stk: Val, sc: Val) -> Val {
    if stk.is_none() {
        sc
    } else if symbolp(head(stk)) {
        let s = string_downcase(head(stk).to_string());
        if (head(stk).is_none() || (s == "_") || (s == "t")) {
            xa_mtp_pat_syms(tail(stk), sc)
        } else {
            xa_mtp_pat_syms(tail(stk), xa_avl_put(s, true, sc))
        }
    } else if pairp(head(stk)) {
        let p = head(stk);
        let rem = tail(stk);
        if (symbolp(head(p)) && (!head(p).is_none())) {
            let hs = string_downcase(head(p).to_string());
            if ((hs == "quote") || (hs == "__xa_vec_lit")) {
                xa_mtp_pat_syms(rem, sc)
            } else if ((hs == ":") && pairp(tail(p))) {
                xa_mtp_pat_syms(cons(head(tail(p)), rem), sc)
            } else if ((hs.len() > 1) && (al_at(hs, 0) == 58)) {
                if tail(p).is_none() {
                    let pun = (&hs[1..hs.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                    if ((pun == "_") || (pun == "t") || (pun == "nil")) {
                        xa_mtp_pat_syms(rem, sc)
                    } else {
                        xa_mtp_pat_syms(rem, xa_avl_put(pun, true, sc))
                    }
                } else if (pairp(tail(p)) &&
                    symbolp(head(tail(p))) &&
                    (string_downcase(head(tail(p)).to_string()) == ":opt") &&
                    pairp(tail(tail(p)))) {
                    xa_mtp_pat_syms(cons(head(tail(tail(p))), rem), sc)
                } else {
                    xa_mtp_pat_syms(cons(tail(p), rem), sc)
                }
            } else {
                xa_mtp_pat_syms(cons(tail(p), rem), sc)
            }
        } else {
            xa_mtp_pat_syms(cons(head(p), cons(tail(p), rem)), sc)
        }
    } else {
        xa_mtp_pat_syms(tail(stk), sc)
    }
}

/// Rewrites `match`/`recv-match` clauses in a macro template with pattern-bound variables shadowing module bindings.
pub fn xa_mtp_match_cls(cls: Val, isrecv: Val, sc: Val, mlex: Val, env: Val, tpset: Val, acc: Val) -> Val {
    if cls.is_none() {
        reverse(acc)
    } else if pairp(cls).is_none() {
        xa_mtp_rev_onto(acc, cls)
    } else if al_truthy(&(xa_mtp_hole_p(cls))) {
        xa_mtp_rev_onto(acc, xa_mtp_hole(cls, mlex, env))
    } else {
        let cl = head(cls);
        xa_mtp_match_cls(tail(cls), isrecv, sc, mlex, env, tpset, cons(
            (if al_truthy(&(xa_mtp_hole_p(cl))) { xa_mtp_hole(cl, mlex, env) } else { (if pairp(cl).is_none() { cl } else { (if (al_truthy(&(isrecv)) &&
                pairp(head(cl)) &&
                symbolp(head(head(cl))) &&
                (string_downcase(head(head(cl)).to_string()) == ":after") &&
                pairp(tail(head(cl)))) { cons(
                vec![head(head(cl)), xa_mtp_sub(nth(1, head(cl)), sc, mlex, env, tpset)],
                xa_mtp_list(tail(cl), sc, mlex, env, tpset)
            ) } else { (if al_truthy(&(xa_mtp_pat_has_hole(vec![head(cl)]))) { cons(
                xa_mtp_opaque(head(cl), mlex, env),
                xa_mtp_list(tail(cl), xa_mtp_pat_syms(vec![head(cl)], sc), mlex, env, tpset)
            ) } else { {
                let pr = xa_mod_pat_eval(head(cl), None, env, sc, None);
                cons(head(pr), xa_mtp_list(tail(cl), tail(pr), mlex, env, tpset))
            } }) }) }) }),
            acc
        ))
    }
}

/// Qualifies a macro-template call head, rewriting unshadowed control/effectful builtins to unshadowable `__xa_b_*` aliases.
pub fn xa_mtp_call_head(s: Val, sc: Val, env: Val) -> Val {
    let r = xa_mtp_sym(s, sc, env);
    if (symbolp(r) && al_eq(r, s) && (!s.is_none())) {
        let nm = string_downcase(s.to_string());
        if ((xa_sb_has_p(nm, sc)).is_none() && al_truthy(&(xa_mtp_shielded_bi_p(nm)))) {
            string_to_symbol(concat("__xa_b_", nm))
        } else {
            r
        }
    } else {
        r
    }
}

/// Rewrites a template `if-some` or `when-some` form with sequential binder scoping over `then`/body only (not `else`).
pub fn xa_mtp_some_form(f: Val, is_if: Val, sc: Val, mlex: Val, env: Val, tpset: Val) -> Val {
    if pairp(tail(f)).is_none() {
        xa_mtp_opaque(f, mlex, env)
    } else {
        let spec = nth(1, f);
        let rest = tail(tail(f));
        if al_truthy(&(xa_mtp_hole_p(spec))) {
            cons(head(f), cons(xa_mtp_hole(spec, mlex, env), xa_mtp_list(rest, sc, mlex, env, tpset)))
        } else if (pairp(spec) &&
            (symbolp(head(spec)) || al_truthy(&(xa_mtp_hole_p(head(spec))))) &&
            al_truthy(&(xa_proper_list_p(spec))) &&
            (xa_list_len(spec) == 2)) {
            let br = xa_mtp_bnds_loop(vec![spec], sc, true, sc, mlex, env, tpset, None);
            let nspec = head(head(br));
            let bsc = tail(br);
            if (al_truthy(&(is_if)) && pairp(rest)) {
                cons(
                    head(f),
                    cons(
                        nspec,
                        cons(xa_mtp_sub(head(rest), bsc, mlex, env, tpset), xa_mtp_list(tail(rest), sc, mlex, env, tpset))
                    )
                )
            } else {
                cons(head(f), cons(nspec, xa_mtp_list(rest, bsc, mlex, env, tpset)))
            }
        } else if (pairp(spec) && al_truthy(&(xa_mtp_bnds_ok(spec)))) {
            let br = xa_mtp_bnds_loop(spec, sc, true, sc, mlex, env, tpset, None);
            let bsc = tail(br);
            if (al_truthy(&(is_if)) && pairp(rest)) {
                cons(
                    head(f),
                    cons(
                        head(br),
                        cons(xa_mtp_sub(head(rest), bsc, mlex, env, tpset), xa_mtp_list(tail(rest), sc, mlex, env, tpset))
                    )
                )
            } else {
                cons(head(f), cons(head(br), xa_mtp_list(rest, bsc, mlex, env, tpset)))
            }
        } else {
            xa_mtp_opaque(f, mlex, env)
        }
    }
}

/// Rewrites a template `if-match` or `when-match` form, scoping pattern binders over `then`/body only (not `else`).
pub fn xa_mtp_ifmatch_form(f: Val, is_if: Val, sc: Val, mlex: Val, env: Val, tpset: Val) -> Val {
    if (pairp(tail(f)).is_none() || pairp(tail(tail(f))).is_none()) {
        xa_mtp_opaque(f, mlex, env)
    } else {
        let pat = nth(1, f);
        let nscrut = xa_mtp_sub(nth(2, f), sc, mlex, env, tpset);
        let rest = tail(tail(tail(f)));
        let pr = if al_truthy(&(xa_mtp_pat_has_hole(vec![pat]))) {
            cons(xa_mtp_opaque(pat, mlex, env), xa_mtp_pat_syms(vec![pat], sc))
        } else {
            xa_mod_pat_eval(pat, None, env, sc, None)
        };
        let npat = head(pr);
        let psc = tail(pr);
        if (al_truthy(&(is_if)) && pairp(rest)) {
            cons(
                head(f),
                cons(
                    npat,
                    cons(
                        nscrut,
                        cons(xa_mtp_sub(head(rest), psc, mlex, env, tpset), xa_mtp_list(tail(rest), sc, mlex, env, tpset))
                    )
                )
            )
        } else {
            cons(head(f), cons(npat, cons(nscrut, xa_mtp_list(rest, psc, mlex, env, tpset))))
        }
    }
}

/// Core scope-aware macro-template walker qualifying free module symbols while threading `tpset` into nested
/// type annotations and leaving binders, quotes, and decls intact.
pub fn xa_mtp_expr_tp(f: Val, sc: Val, mlex: Val, env: Val, tpset: Val) -> Val {
    if pairp(f).is_none() {
        if (symbolp(f) && (!f.is_none())) {
            xa_mtp_sym(f, sc, env)
        } else {
            f
        }
    } else if al_truthy(&(xa_mtp_hole_p(f))) {
        xa_mtp_hole(f, mlex, env)
    } else if xa_proper_list_p(f).is_none() {
        xa_mtp_opaque(f, mlex, env)
    } else if symbolp(head(f)).is_none() {
        xa_mtp_list(f, sc, mlex, env, tpset)
    } else {
        let hn = string_downcase(head(f).to_string());
        if ((hn == "quote") ||
            (hn == "__xa_vec_lit") ||
            (hn == "quasiquote") ||
            (hn == "unquote") ||
            (hn == "unquote-splicing") ||
            (hn == "struct") ||
            (hn == "defstruct") ||
            (hn == "data") ||
            (hn == "type") ||
            (hn == "module") ||
            (hn == "import") ||
            (hn == "export")) {
            xa_mtp_opaque(f, mlex, env)
        } else if ((hn == "let") || (hn == "let*") || (hn == "par-let")) {
            xa_mtp_let(f, sc, mlex, env, tpset)
        } else if (hn == "lambda") {
            xa_mtp_lambda(f, sc, mlex, env, tpset)
        } else if ((hn == "bind") || (hn == "mv-let")) {
            xa_mtp_bind_form(f, sc, mlex, env, tpset)
        } else if ((hn == "if-some") || (hn == "when-some")) {
            xa_mtp_some_form(f, (hn == "if-some"), sc, mlex, env, tpset)
        } else if ((hn == "if-match") || (hn == "when-match")) {
            xa_mtp_ifmatch_form(f, (hn == "if-match"), sc, mlex, env, tpset)
        } else if ((hn == "def") ||
            (hn == "defun") ||
            (hn == "def-") ||
            (hn == "defun-local") ||
            (hn == "defmacro")) {
            xa_mtp_def(f, sc, mlex, env, tpset)
        } else if (hn == "cond") {
            cons(head(f), xa_mtp_cond_cls(tail(f), sc, mlex, env, tpset, None))
        } else if (hn == "case") {
            if pairp(tail(f)) {
                cons(
                    head(f),
                    cons(
                        xa_mtp_sub(nth(1, f), sc, mlex, env, tpset),
                        xa_mtp_case_cls(tail(tail(f)), sc, mlex, env, tpset, None)
                    )
                )
            } else {
                f
            }
        } else if (hn == "match") {
            if pairp(tail(f)) {
                cons(
                    head(f),
                    cons(
                        xa_mtp_sub(nth(1, f), sc, mlex, env, tpset),
                        xa_mtp_match_cls(tail(tail(f)), None, sc, mlex, env, tpset, None)
                    )
                )
            } else {
                f
            }
        } else if (hn == "recv-match") {
            cons(head(f), xa_mtp_match_cls(tail(f), true, sc, mlex, env, tpset, None))
        } else if ((hn == "if") ||
            (hn == "and") ||
            (hn == "or") ||
            (hn == "progn") ||
            (hn == "__xa_while") ||
            (hn == "catch-return") ||
            (hn == "return-val") ||
            (hn == "values") ||
            (hn == "with-arena") ||
            (hn == "future") ||
            (hn == "->>")) {
            cons(head(f), xa_mtp_list(tail(f), sc, mlex, env, tpset))
        } else {
            cons(xa_mtp_call_head(head(f), sc, env), xa_mtp_list(tail(f), sc, mlex, env, tpset))
        }
    }
}

/// Entry point for scope-aware macro-template expression walking with an initially empty type-parameter set.
pub fn xa_mtp_expr(f: Val, sc: Val, mlex: Val, env: Val) -> Val {
    xa_mtp_expr_tp(f, sc, mlex, env, None)
}

/// names a template defines itself (def/defun/defmacro heads at any depth): they belong to the use site
pub fn xa_mtp_def_names(stk: Val, sc: Val) -> Val {
    if stk.is_none() {
        sc
    } else if pairp(head(stk)).is_none() {
        xa_mtp_def_names(tail(stk), sc)
    } else {
        let x = head(stk);
        let hd = head(x);
        let hn = (if symbolp(hd) { string_downcase(hd.to_string()) } else { "" });
        let sc2 = if (((hn == "def") ||
                    (hn == "defun") ||
                    (hn == "def-") ||
                    (hn == "defun-local") ||
                    (hn == "defmacro")) &&
                pairp(tail(x)) &&
                (!((xa_def_hdr_name(nth(1, x))).is_none()))) {
            xa_avl_put(string_downcase((xa_def_hdr_name(nth(1, x))).to_string()), true, sc)
        } else {
            sc
        };
        xa_mtp_def_names(cons(head(x), cons(tail(x), tail(stk))), sc2)
    }
}

/// Entry point for template hygiene rewriting; pre-seeds scope with names defined by the template so they
/// stay use-site local.
pub fn xa_mod_tpl_root(form: Val, mlex: Val, env: Val) -> Val {
    xa_mtp_expr(form, xa_mtp_def_names(vec![form], None), mlex, env)
}

/// Element-by-element quasiquote rewriter for `__xa_vec_lit` bodies so literal `unquote`/`quasiquote` symbols
/// inside vectors never hijack the tail spine.
pub fn xa_mod_rw_qq_vec(xs: Val, depth: Val, lex: Val, env: Val, kstk: Val) -> Val {
    if pairp(xs).is_none() {
        xa_mod_rw_qq_cont(xs, lex, env, kstk)
    } else {
        xa_mod_rw_qq_eval(head(xs), depth, lex, env, cons(vec![3, tail(xs), depth], kstk))
    }
}

/// Explicit-stack quasiquote rewriter for non-template data: leaves template structure untouched and
/// qualifies depth-0 unquotes.
pub fn xa_mod_rw_qq_eval(form: Val, depth: Val, lex: Val, env: Val, kstk: Val) -> Val {
    if pairp(form).is_none() {
        xa_mod_rw_qq_cont(form, lex, env, kstk)
    } else {
        let hd = head(form);
        let tl = tail(form);
        if (symbolp(hd) && (string_downcase(hd.to_string()) == "__xa_vec_lit")) {
            xa_mod_rw_qq_vec(tl, depth, lex, env, cons(vec![1, hd], kstk))
        } else if (symbolp(hd) &&
            ((string_downcase(hd.to_string()) == "unquote") ||
                (string_downcase(hd.to_string()) == "unquote-splicing")) &&
            pairp(tl) &&
            tail(tl).is_none()) {
            if (depth == 0) {
                xa_mod_rw_qq_cont(vec![hd, xa_mod_rw_expr(head(tl), lex, env)], lex, env, kstk)
            } else {
                xa_mod_rw_qq_eval(head(tl), (depth - 1), lex, env, cons(vec![2, hd], kstk))
            }
        } else if (symbolp(hd) &&
            (string_downcase(hd.to_string()) == "quasiquote") &&
            pairp(tl) &&
            tail(tl).is_none()) {
            xa_mod_rw_qq_eval(head(tl), (depth + 1), lex, env, cons(vec![2, hd], kstk))
        } else {
            xa_mod_rw_qq_eval(hd, depth, lex, env, cons(vec![0, tl, depth], kstk))
        }
    }
}

/// Continuation step of `xa-mod-rw-qq-eval` rebuilding rewritten quasiquote cons trees and nested unquote wrappers.
pub fn xa_mod_rw_qq_cont(val: Val, lex: Val, env: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 0) {
            xa_mod_rw_qq_eval(nth(1, fr), nth(2, fr), lex, env, cons(vec![1, val], rem))
        } else if (kind == 1) {
            xa_mod_rw_qq_cont(cons(nth(1, fr), val), lex, env, rem)
        } else if (kind == 3) {
            xa_mod_rw_qq_vec(nth(1, fr), nth(2, fr), lex, env, cons(vec![1, val], rem))
        } else {
            xa_mod_rw_qq_cont(vec![nth(1, fr), val], lex, env, rem)
        }
    }
}

/// macro-time code (a defmacro body, a macro-time helper copy) calls a flowing module helper through its
/// macro-time copy `<mod>/__xa_mh_<name>`; the helper's own run-time definition is never altered
pub fn xa_mod_rw_csym(s: Val, lex: Val, env: Val, callp: Val) -> Val {
    let r = xa_mod_rw_sym(s, lex, None, env);
    if (al_truthy(&(callp)) &&
        (!((nth(7, env)).is_none())) &&
        (!((nth(0, env)).is_none())) &&
        symbolp(s) &&
        (!s.is_none()) &&
        (!((nth(10, env)).is_none()))) {
        let nm = string_downcase(s.to_string());
        if ((xa_sb_has_p(nm, lex)).is_none() &&
            (!((xa_sb_has_p(nm, nth(10, env))).is_none())) &&
            (string_downcase(r.to_string()) == concat(nth(0, env), concat("/", nm)))) {
            string_to_symbol(concat(nth(0, env), concat("/__xa_mh_", nm)))
        } else {
            r
        }
    } else {
        r
    }
}

/// Main explicit-stack module-expression rewriter resolving imports, aliases, local defs, and hygienic
/// macro-time templates.
pub fn xa_mod_rw_expr_eval(expr: Val, lex: Val, env: Val, kstk: Val) -> Val {
    if pairp(expr).is_none() {
        if symbolp(expr) {
            xa_mod_rw_expr_cont(xa_mod_rw_csym(expr, lex, env, true), lex, env, kstk)
        } else {
            xa_mod_rw_expr_cont(expr, lex, env, kstk)
        }
    } else if xa_mod_proper_list_p(tail(expr)).is_none() {
        xa_mod_rw_expr_cont(expr, lex, env, kstk)
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if symbolp(hd).is_none() {
            xa_mod_rw_expr_list(expr, lex, env, kstk)
        } else {
            let hn = string_downcase(hd.to_string());
            if al_truthy(&(xa_str_in(hn, "if-some", "when-some", "if-match", "when-match"))) {
                xa_mod_rw_expr_cont(xa_mod_rw_bform(hd, hn, args, lex, env), lex, env, kstk)
            } else if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                xa_mod_rw_expr_cont(if ((hn == "quote") &&
                        (!((nth(7, env)).is_none())) &&
                        pairp(args) &&
                        al_truthy(&(xa_mfl_memq(expr, nth(8, env))))) {
                    vec![hd, xa_mtp_sym(head(args), None, env)]
                } else {
                    expr
                }, lex, env, kstk)
            } else if (hn == "quasiquote") {
                if (pairp(args) && tail(args).is_none()) {
                    xa_mod_rw_expr_cont(vec![
                        hd,
                        if ((!((nth(7, env)).is_none())) && al_truthy(&(xa_mfl_memq(expr, nth(8, env))))) {
                            xa_mod_tpl_root(head(args), lex, env)
                        } else {
                            xa_mod_rw_qq_eval(head(args), 0, lex, env, None)
                        }
                    ], lex, env, kstk)
                } else {
                    panic!("{}", "Malformed quasiquote: expects 1 argument");
                }
            } else if (hn == "module") {
                panic!("{}", "Module error: module must be at top level");
            } else if (hn == "import") {
                panic!("{}", "Module error: (import ...) is only allowed at top level or inside (module ...)");
            } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) &&
                pairp(args) &&
                al_truthy(&(xa_mod_bnds_pair_list_p(head(args))))) {
                let bnds = head(args);
                let body = tail(args);
                if bnds.is_none() {
                    xa_mod_rw_expr_list(body, lex, env, cons(vec![1, vec![hd, None]], kstk))
                } else {
                    let b0 = head(bnds);
                    let nlhs = xa_mod_rw_bnd_pair(b0, lex, None, env);
                    xa_mod_rw_expr_eval(nth(1, b0), lex, env, cons(vec![2, hd, None, tail(bnds), body, nlhs, lex, (hn == "let*"), lex], kstk))
                }
            } else if (((hn == "mv-let") || (hn == "bind")) &&
                pairp(args) &&
                pairp(tail(args)) &&
                al_truthy(&(xa_mod_proper_list_p(head(args))))) {
                let pr = xa_mod_rw_params(head(args), lex, env);
                xa_mod_rw_expr_eval(nth(1, args), lex, env, cons(vec![3, hd, nth(0, pr), tail(tail(args)), nth(1, pr)], kstk))
            } else if ((hn == "lambda") && pairp(args) && al_truthy(&(xa_mod_proper_list_p(head(args))))) {
                let lh = xa_parse_lambda_hdr(args);
                let pr = xa_mod_rw_params(nth(0, lh), lex, env);
                let pfx = if al_truthy(&(nth(2, lh))) {
                    vec![hd, nth(0, pr), sym("->"), xa_mod_rw_ret_sig(nth(3, lh), nth(1, pr), env)]
                } else {
                    vec![hd, nth(0, pr)]
                };
                xa_mod_rw_expr_list(nth(4, lh), nth(1, pr), env, cons(vec![1, pfx], kstk))
            } else if ((hn == "case") && pairp(args) && al_truthy(&(xa_mod_all_proper_pairs_p(tail(args))))) {
                xa_mod_rw_expr_eval(head(args), lex, env, cons(vec![4, hd, tail(args), lex], kstk))
            } else if ((hn == "cond") && al_truthy(&(xa_mod_all_proper_pairs_p(args)))) {
                xa_mod_rw_expr_cond(args, lex, env, kstk)
            } else if ((hn == "match") && pairp(args) && al_truthy(&(xa_mod_all_proper_pairs_p(tail(args))))) {
                xa_mod_rw_expr_eval(head(args), lex, env, cons(vec![6, hd, tail(args), lex], kstk))
            } else if ((hn == "recv-match") && al_truthy(&(xa_mod_all_proper_pairs_p(args)))) {
                xa_mod_rw_expr_matchcls(args, true, lex, env, cons(vec![1, vec![hd]], kstk))
            } else if ((hn == "if") ||
                (hn == "and") ||
                (hn == "or") ||
                (hn == "progn") ||
                (hn == "__xa_while") ||
                (hn == "catch-return") ||
                (hn == "return-val") ||
                (hn == "values") ||
                (hn == "with-arena") ||
                (hn == "let") ||
                (hn == "let*") ||
                (hn == "par-let") ||
                (hn == "mv-let") ||
                (hn == "bind") ||
                (hn == "lambda") ||
                (hn == "case") ||
                (hn == "cond") ||
                (hn == "match") ||
                (hn == "recv-match") ||
                (hn == "future") ||
                (hn == "->>")) {
                xa_mod_rw_expr_list(args, lex, env, cons(vec![1, vec![hd]], kstk))
            } else if ((hn == "pack-dyn") && pairp(args)) {
                xa_mod_rw_expr_list(tail(args), lex, env, cons(vec![1, vec![hd, xa_mod_rw_dyn_spec(head(args), xa_nth_safe(11, env), env)]], kstk))
            } else if (hn == "__xa_setq") {
                let v = xa_mod_rw_sym(head(args), lex, None, env);
                xa_mod_rw_expr_list(tail(args), lex, env, cons(vec![1, vec![hd, v]], kstk))
            } else {
                let nhd = xa_mod_rw_csym(hd, lex, env, xa_mfl_memq(expr, nth(8, env)));
                xa_mod_rw_expr_list(args, lex, env, cons(vec![1, vec![nhd]], kstk))
            }
        }
    }
}

/// Explicit-stack helper rewriting every test and body expression of a `cond` form during module qualification.
pub fn xa_mod_rw_expr_cond(cls: Val, lex: Val, env: Val, kstk: Val) -> Val {
    if cls.is_none() {
        xa_mod_rw_expr_cont(vec![sym("cond")], lex, env, kstk)
    } else {
        xa_mod_rw_expr_list(head(cls), lex, env, cons(vec![5, None, tail(cls), lex], cons(vec![1, vec![sym("cond")]], kstk)))
    }
}

/// Explicit-stack helper rewriting `case` clause bodies during module qualification while keeping key datums literal.
pub fn xa_mod_rw_expr_casecls(cls: Val, lex: Val, env: Val, kstk: Val) -> Val {
    if cls.is_none() {
        xa_mod_rw_expr_cont(None, lex, env, kstk)
    } else {
        let cl0 = head(cls);
        xa_mod_rw_expr_list(tail(cl0), lex, env, cons(vec![7, None, tail(cls), head(cl0), lex], kstk))
    }
}

/// Explicit-stack helper qualifying `match`/`recv-match` patterns, `:after` timeouts, and arm bodies with pattern scope.
pub fn xa_mod_rw_expr_matchcls(cls: Val, isrecv: Val, lex: Val, env: Val, kstk: Val) -> Val {
    if cls.is_none() {
        xa_mod_rw_expr_cont(None, lex, env, kstk)
    } else {
        let cl0 = head(cls);
        if (al_truthy(&(isrecv)) &&
            pairp(head(cl0)) &&
            symbolp(head(head(cl0))) &&
            (string_downcase(head(head(cl0)).to_string()) == ":after")) {
            let a0 = head(cl0);
            xa_mod_rw_expr_eval(nth(1, a0), lex, env, cons(vec![9, None, tail(cls), tail(cl0), isrecv, lex], kstk))
        } else {
            let pr = xa_mod_pat_eval(head(cl0), None, env, lex, None);
            let npat = head(pr);
            let clex = tail(pr);
            xa_mod_rw_expr_list(tail(cl0), clex, env, cons(vec![8, None, tail(cls), npat, isrecv, lex], kstk))
        }
    }
}

/// Continuation machine for `xa-mod-rw-expr-eval` reconstructing qualified `let*`, `mv-let`, `case`, `cond`,
/// and `match` forms.
pub fn xa_mod_rw_expr_cont(val: Val, lex: Val, env: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 0) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_mod_rw_expr_cont(reverse(ndone), lex, env, rem)
            } else {
                xa_mod_rw_expr_eval(head(todo), nth(3, fr), env, cons(vec![0, ndone, tail(todo), nth(3, fr)], rem))
            }
        } else if (kind == 1) {
            xa_mod_rw_expr_cont(xa_append_fast(nth(1, fr), val), lex, env, rem)
        } else if (kind == 2) {
            let hd = nth(1, fr);
            let ndone = cons(vec![nth(5, fr), val], nth(2, fr));
            let btodo = nth(3, fr);
            let body = nth(4, fr);
            let curlex = nth(6, fr);
            let isstar = nth(7, fr);
            let baselex = nth(8, fr);
            let vn = string_downcase((xa_mac_bnd_var(vec![nth(5, fr), None])).to_string());
            let nextlex = (if al_truthy(&(isstar)) { xa_avl_put(vn, true, curlex) } else { curlex });
            if btodo.is_none() {
                let rbnds = reverse(ndone);
                let f_lex = (if al_truthy(&(isstar)) { nextlex } else { xa_mod_lex_add_bnds(rbnds, baselex) });
                xa_mod_rw_expr_list(body, f_lex, env, cons(vec![1, vec![hd, rbnds]], rem))
            } else {
                let bn = head(btodo);
                let nlhs = xa_mod_rw_bnd_pair(bn, nextlex, None, env);
                xa_mod_rw_expr_eval(nth(1, bn), nextlex, env, cons(vec![2, hd, ndone, tail(btodo), body, nlhs, nextlex, isstar, baselex], rem))
            }
        } else if (kind == 3) {
            xa_mod_rw_expr_list(nth(3, fr), nth(4, fr), env, cons(vec![1, vec![nth(1, fr), nth(2, fr), val]], rem))
        } else if (kind == 4) {
            xa_mod_rw_expr_casecls(nth(2, fr), nth(3, fr), env, cons(vec![1, vec![nth(1, fr), val]], rem))
        } else if (kind == 5) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_mod_rw_expr_cont(reverse(ndone), lex, env, rem)
            } else {
                xa_mod_rw_expr_list(head(todo), nth(3, fr), env, cons(vec![5, ndone, tail(todo), nth(3, fr)], rem))
            }
        } else if (kind == 6) {
            xa_mod_rw_expr_matchcls(nth(2, fr), None, nth(3, fr), env, cons(vec![1, vec![nth(1, fr), val]], rem))
        } else if (kind == 7) {
            let ncl = cons(nth(3, fr), val);
            let ndone = cons(ncl, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_mod_rw_expr_cont(reverse(ndone), lex, env, rem)
            } else {
                let nxt = head(todo);
                xa_mod_rw_expr_list(tail(nxt), nth(4, fr), env, cons(vec![7, ndone, tail(todo), head(nxt), nth(4, fr)], rem))
            }
        } else if (kind == 8) {
            let ncl = cons(nth(3, fr), val);
            let ndone = cons(ncl, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_mod_rw_expr_cont(reverse(ndone), lex, env, rem)
            } else {
                let nxt = head(todo);
                if (al_truthy(&(nth(4, fr))) &&
                    pairp(head(nxt)) &&
                    symbolp(head(head(nxt))) &&
                    (string_downcase(head(head(nxt)).to_string()) == ":after")) {
                    xa_mod_rw_expr_eval(nth(1, head(nxt)), nth(5, fr), env, cons(vec![9, ndone, tail(todo), tail(nxt), true, nth(5, fr)], rem))
                } else {
                    let pr = xa_mod_pat_eval(head(nxt), None, env, nth(5, fr), None);
                    xa_mod_rw_expr_list(tail(nxt), tail(pr), env, cons(vec![8, ndone, tail(todo), head(pr), nth(4, fr), nth(5, fr)], rem))
                }
            }
        } else {
            let abody = xa_mod_rw_exprs(nth(3, fr), nth(5, fr), env);
            let ncl = cons(vec![sym(":after"), val], abody);
            let ndone = cons(ncl, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_mod_rw_expr_cont(reverse(ndone), lex, env, rem)
            } else {
                let nxt = head(todo);
                let pr = xa_mod_pat_eval(head(nxt), None, env, nth(5, fr), None);
                xa_mod_rw_expr_list(tail(nxt), tail(pr), env, cons(vec![8, ndone, tail(todo), head(pr), true, nth(5, fr)], rem))
            }
        }
    }
}

/// Entry point qualifying all module-scoped references in an expression under a given lexical scope.
pub fn xa_mod_rw_expr(expr: Val, lex: Val, env: Val) -> Val {
    xa_mod_rw_expr_eval(expr, lex, env, None)
}

/// Qualifies a list of expressions under a shared lexical scope during module expansion.
pub fn xa_mod_rw_exprs(xs: Val, lex: Val, env: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        xa_mod_rw_exprs_loop(xs, lex, env, None)
    }
}

/// Tail-recursive driver applying `xa-mod-rw-expr` across a list of expressions.
pub fn xa_mod_rw_exprs_loop(xs: Val, lex: Val, env: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_mod_rw_exprs_loop(tail(xs), lex, env, cons(xa_mod_rw_expr(head(xs), lex, env), acc))
    }
}

/// Adds all parameter names of a `defun`/`lambda` to the lexical scope AVL set before rewriting predicates and bodies
/// (stopping at a bare-symbol or dotted parameter tail, which the post-expansion shape check rejects).
pub fn xa_mod_param_lex_loop(ps: Val, lex: Val) -> Val {
    if (!pairp(ps)) {
        lex
    } else {
        let p = head(ps);
        let nm = string_downcase((if pairp(p) { head(p).to_string() } else { p.to_string() }));
        xa_mod_param_lex_loop(tail(ps), xa_avl_put(nm, true, lex))
    }
}

/// Qualifies parameter type annotations and optional refinement predicates while building the rewritten parameter list;
/// a bare-symbol or dotted parameter tail is kept verbatim so the post-expansion shape check still reports it.
pub fn xa_mod_rw_params_loop(ps: Val, lex: Val, env: Val, acc: Val) -> Val {
    if ps.is_none() {
        vec![reverse(acc), lex]
    } else if (!pairp(ps)) {
        vec![xa_rev_prepend(acc, ps), lex]
    } else {
        xa_mod_rw_params_loop(tail(ps), lex, env, cons(xa_mod_rw_param_spec(head(ps), lex, env), acc))
    }
}

/// Qualifies one `(x T [pred])` parameter's type and refinement predicate, keeping any other shape verbatim (`(x)`,
/// `(x . T)`, extra elements, a dotted tail) so the post-expansion checks reject it exactly as in a module-free program.
pub fn xa_mod_rw_param_spec(p: Val, lex: Val, env: Val) -> Val {
    if (pairp(p) && pairp(tail(p))) {
        let nt = xa_mod_rw_type_lex(nth(1, p), xa_nth_safe(11, env), env, lex);
        let tl = tail(tail(p));
        if pairp(tl) {
            cons(head(p), cons(nt, cons(xa_mod_rw_expr(head(tl), lex, env), tail(tl))))
        } else {
            cons(head(p), cons(nt, tl))
        }
    } else {
        p
    }
}

/// Qualifies a parameter list and returns `(rewritten-params extended-lex-scope)` with parameters in scope
/// for predicates.
pub fn xa_mod_rw_params(ps: Val, lex: Val, env: Val) -> Val {
    let nlex = xa_mod_param_lex_loop(ps, lex);
    xa_mod_rw_params_loop(ps, nlex, env, None)
}

/// Qualifies leading `requires`/`ensures`/`decreases` clauses (adding `result` to scope for `ensures`) and
/// the function body.
pub fn xa_mod_rw_contracts_body(xs: Val, lex: Val, env: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let f = head(xs);
        if ((!tail(xs).is_none()) && pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "ensures") {
                let elex = xa_avl_put("result", true, lex);
                xa_mod_rw_contracts_body(tail(xs), lex, env, cons(cons(head(f), xa_mod_rw_exprs(tail(f), elex, env)), acc))
            } else if ((hn == "requires") || (hn == "decreases")) {
                xa_mod_rw_contracts_body(tail(xs), lex, env, cons(cons(head(f), xa_mod_rw_exprs(tail(f), lex, env)), acc))
            } else {
                xa_mod_rw_exprs_rev(xs, lex, env, acc)
            }
        } else {
            xa_mod_rw_exprs_rev(xs, lex, env, acc)
        }
    }
}

/// Tail-recursively qualifies remaining body forms onto an existing reversed accumulator.
pub fn xa_mod_rw_exprs_rev(xs: Val, lex: Val, env: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_mod_rw_exprs_rev(tail(xs), lex, env, cons(xa_mod_rw_expr(head(xs), lex, env), acc))
    }
}

