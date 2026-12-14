// [Alien pure view (rust) | 181 fns, 0 structs | 24 effectful]
// effects: sys-exec=9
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

/// Return the length of a proper list, or -1 if the list is dotted/improper.
pub fn xac_proper_list_len_loop(xs: Val, acc: i64) -> i64 {
    if xs.is_none() {
        acc
    } else if pairp(xs) {
        xac_proper_list_len_loop(tail(xs), al_wrap((acc + 1)))
    } else {
        -1
    }
}

/// Test whether an AST node is a symbol beginning with '!' (capability annotation).
pub fn xac_bang_sym_p(x: Val) -> bool {
    if symbolp(x) {
        {
            let s = x.to_string();
            ((s.len() > 0) && (al_at(s, 0) == 33))
        }
    } else {
        None
    }
}

/// Lowercase a symbol name and strip a leading '!' if present.
pub fn xac_unbang_str(sym_2: Symbol) -> String {
    let s = string_downcase(sym_2.to_string());
    if ((s.len() > 1) && (al_at(s, 0) == 33)) {
        (&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        s
    }
}

/// Test whether an AST node is the return-type arrow symbol '->'.
pub fn xac_arrow_sym_p(x: Val) -> bool {
    (symbolp(x) && (string_downcase(x.to_string()) == "->"))
}

/// Check whether a lowercased capability name (including 'dyn') is recognized in function signatures.
pub fn xac_valid_cap_name_p(low: String) -> bool {
    (
        (low == "io") ||
        (
            (low == "fs-ro") ||
            (
                (low == "fs-rw") ||
                (
                    (low == "fs") ||
                    (
                        (low == "net") ||
                        (
                            (low == "exec") ||
                            ((low == "actors") || ((low == "jit") || ((low == "try") || (low == "dyn"))))
                        )
                    )
                )
            )
        )
    )
}

/// Check whether an AST node is a valid '!cap' capability symbol.
pub fn xac_valid_cap_sym_p(x: Val) -> bool {
    (if al_truthy(&(xac_bang_sym_p(x))) { xac_valid_cap_name_p(xac_unbang_str(x)) } else { None })
}

/// Check whether an AST node is a non-empty proper list of valid '!cap' capability symbols.
pub fn xac_valid_cap_list_p(xs: Val) -> bool {
    if (xs.is_none() || (!pairp(xs))) {
        None
    } else if tail(xs).is_none() {
        xac_valid_cap_sym_p(head(xs))
    } else {
        if al_truthy(&(xac_valid_cap_sym_p(head(xs)))) {
            xac_valid_cap_list_p(tail(xs))
        } else {
            None
        }
    }
}

/// Test whether an AST node is a valid capability annotation (single '!cap' or list of them).
pub fn xac_cap_form_p(x: Val) -> bool {
    al_or(xac_valid_cap_sym_p(x), || xac_valid_cap_list_p(x))
}

/// Skip an optional leading capability annotation before a function's contract/body forms.
pub fn xac_skip_cap_spec(forms: Val) -> Val {
    if (pairp(forms) && al_truthy(&(xac_cap_form_p(head(forms)))) && pairp(tail(forms))) {
        tail(forms)
    } else {
        forms
    }
}

/// Check whether a symbol names a built-in primitive or container type in contract/refinement scanning.
pub fn xac_known_prim_type_p(sym_2: Val) -> bool {
    if (!symbolp(sym_2)) {
        None
    } else {
        let s = xac_unbang_str(sym_2);
        (
            (s == "i64") ||
            (
                (s == "int") ||
                (
                    (s == "integer") ||
                    (
                        (s == "fixnum") ||
                        (
                            (s == "num") ||
                            (
                                (s == "number") ||
                                (
                                    (s == "f64") ||
                                    (
                                        (s == "float") ||
                                        (
                                            (s == "bool") ||
                                            (
                                                (s == "boolean") ||
                                                (
                                                    (s == "str") ||
                                                    (
                                                        (s == "string") ||
                                                        (
                                                            (s == "sym") ||
                                                            (
                                                                (s == "symbol") ||
                                                                (
                                                                    (s == "slice") ||
                                                                    (
                                                                        (s == "f64-vec") ||
                                                                        (
                                                                            (s == "i64-vec") ||
                                                                            (
                                                                                (s == "f32-vec") ||
                                                                                (
                                                                                    (s == "i32-vec") ||
                                                                                    (
                                                                                        (s == "u8-vec") ||
                                                                                        (
                                                                                            (s == "vec") ||
                                                                                            (
                                                                                                (s == "vector") ||
                                                                                                (
                                                                                                    (s == "pvec") ||
                                                                                                    (
                                                                                                        (s == "map") ||
                                                                                                        (
                                                                                                            (s == "pid") ||
                                                                                                            (
                                                                                                                (s == "any") ||
                                                                                                                (
                                                                                                                    (s == "val") ||
                                                                                                                    (
                                                                                                                        (s == "list") ||
                                                                                                                        (
                                                                                                                            (s == "pair") ||
                                                                                                                            (
                                                                                                                                (s == "fn") ||
                                                                                                                                ((s == "function") || ((s == "values") || ((s == "struct") || (s == "future"))))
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
}

/// Count the number of type parameters declared on a struct or ADT header form.
pub fn xac_tparam_cnt(hdr: Val) -> i64 {
    if symbolp(hdr) {
        0
    } else if (pairp(hdr) && symbolp(head(hdr)) && pairp(tail(hdr))) {
        let n = xac_proper_list_len_loop(tail(hdr), 0);
        if (n > 0) {
            n
        } else {
            0
        }
    } else {
        0
    }
}

/// Extract the lowercased type name from a struct/data header symbol or parameterized list.
pub fn xac_type_hdr_name(hdr: Val) -> Val {
    if symbolp(hdr) {
        string_downcase(hdr.to_string())
    } else if (pairp(hdr) && symbolp(head(hdr))) {
        string_downcase(head(hdr).to_string())
    } else {
        None
    }
}

/// Find the index of the final '/' byte in a string, scanning forward.
pub fn xac_last_slash_idx(s: String, i: i64, last: i64) -> i64 {
    if (i >= s.len()) {
        last
    } else {
        xac_last_slash_idx(s, al_wrap((i + 1)), (if (al_at(s, i) == 47) { i } else { last }))
    }
}

/// Parse optional :as alias and :only symbol-list clauses from an (import ...) form.
pub fn xac_parse_imp_alias_only(opts: Val, alias: Val, onlys: Vec<Val>, has_only: bool) -> Vec<Val> {
    if opts.is_none() {
        vec![alias, onlys, has_only]
    } else if (!pairp(opts)) {
        vec![alias, onlys, has_only]
    } else {
        let kw = head(opts);
        if (symbolp(kw) && pairp(tail(opts))) {
            let ks = string_downcase(kw.to_string());
            if (ks == ":as") {
                let al = (if symbolp(head(tail(opts))) { string_downcase(head(tail(opts)).to_string()) } else { alias });
                xac_parse_imp_alias_only(tail(tail(opts)), al, onlys, has_only)
            } else if (ks == ":only") {
                let ol = (if (xac_proper_list_len_loop(head(tail(opts)), 0) >= 0) { head(tail(opts)) } else { onlys });
                xac_parse_imp_alias_only(tail(tail(opts)), alias, ol, true)
            } else {
                vec![alias, onlys, has_only]
            }
        } else {
            vec![alias, onlys, has_only]
        }
    }
}

/// Bind imported module type arities into the active type map under qualified and/or unqualified names.
pub fn xac_bind_imported_tkeys(keys: XacStrlist, tm: String, pfx: Val, unqual: bool, tmap: XacStrintmap) -> XacStrintmap {
    if keys.is_none() {
        tmap
    } else {
        let k = head(keys);
        let ar = tmap.get(concat(tm, "/", k));
        if ar.is_none() {
            xac_bind_imported_tkeys(tail(keys), tm, pfx, unqual, tmap)
        } else {
            let t1 = (if (!pfx.is_none()) { map_put(tmap, concat(pfx, "/", k), ar) } else { tmap });
            let t2 = (if al_truthy(&(unqual)) { map_put(t1, k, ar) } else { t1 });
            xac_bind_imported_tkeys(tail(keys), tm, pfx, unqual, t2)
        }
    }
}

/// Collect lowercased string names from a list of symbol AST nodes.
pub fn xac_sym_names_loop(xs: Vec<Val>, acc: XacStrlist) -> XacStrlist {
    if xs.is_none() {
        reverse(acc)
    } else if symbolp(head(xs)) {
        xac_sym_names_loop(tail(xs), cons(string_downcase(head(xs).to_string()), acc))
    } else {
        xac_sym_names_loop(tail(xs), acc)
    }
}

/// Apply an (import ...) form's exported type declarations into the current scope's type map.
pub fn xac_apply_imp_types(f: (Val, Val), cur_mod: Val, tmap: XacStrintmap, mexps: XacOpts, mtyps: XacModtypemap) -> XacStrintmap {
    if (!(pairp(f.1) && symbolp(head(tail(f))))) {
        tmap
    } else {
        let tm = string_downcase(head(tail(f)).to_string());
        let parsed = xac_parse_imp_alias_only(tail(tail(f)), None, None, None);
        let al = al_at(parsed, 0);
        let onlys = al_at(parsed, 1);
        let hason = al_at(parsed, 2);
        let allkeys = {
            let mt = mtyps.get(tm);
            if mt.is_none() {
                None
            } else {
                map_keys(mt)
            }
        };
        let keys = (if al_truthy(&(hason)) { xac_sym_names_loop(onlys, None) } else { allkeys });
        let pfx = (if al.is_none() { tm } else { al });
        let t1 = xac_bind_imported_tkeys(allkeys, tm, pfx, None, tmap);
        if al.is_none() {
            xac_bind_imported_tkeys(keys, tm, None, true, t1)
        } else {
            t1
        }
    }
}

/// Apply top-level (import ...) type bindings to build the effective type map for a scope.
pub fn xac_resolve_imp_tmap_loop(forms: Vec<Val>, cur_mod: Val, tmap: XacStrintmap, mexps: XacOpts, mtyps: XacModtypemap) -> XacStrintmap {
    if forms.is_none() {
        tmap
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (!(pairp(f) && symbolp(head(f)))) {
            xac_resolve_imp_tmap_loop(rem, cur_mod, tmap, mexps, mtyps)
        } else {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "module") && pairp(tail(f)) && symbolp(head(tail(f)))) {
                let mname = string_downcase(head(tail(f)).to_string());
                let mt = mtyps.get(mname);
                let mod_t = if mt.is_none() {
                    tmap
                } else {
                    xac_bind_imported_tkeys(map_keys(mt), mname, None, true, tmap)
                };
                let _sub = xac_resolve_imp_tmap_loop(tail(tail(f)), mname, mod_t, mexps, mtyps);
                xac_resolve_imp_tmap_loop(rem, cur_mod, tmap, mexps, mtyps)
            } else if (hn == "import") {
                xac_resolve_imp_tmap_loop(rem, cur_mod, xac_apply_imp_types(f, cur_mod, tmap, mexps, mtyps), mexps, mtyps)
            } else {
                xac_resolve_imp_tmap_loop(rem, cur_mod, tmap, mexps, mtyps)
            }
        }
    }
}

/// Check whether every element of a list is a well-formed Alien type expression under tmap.
pub fn xac_type_expr_list_p(xs: Val, tmap: XacStrintmap) -> bool {
    if xs.is_none() {
        true
    } else if (pairp(xs) && al_truthy(&(xac_type_expr_p(head(xs), tmap)))) {
        xac_type_expr_list_p(tail(xs), tmap)
    } else {
        None
    }
}

/// Check closed-union members, where the nullable `nil` member is legal beside ordinary type expressions.
pub fn xac_union_member_list_p(xs: Val, tmap: XacStrintmap) -> bool {
    if xs.is_none() {
        true
    } else if (pairp(xs) && (head(xs).is_none() || al_truthy(&(xac_type_expr_p(head(xs), tmap))))) {
        xac_union_member_list_p(tail(xs), tmap)
    } else {
        None
    }
}

/// Recognize a well-formed closed union so `(list (or i64 str))` is read as a type, never as a refinement predicate.
pub fn xac_or_type_expr_p(p0: Val, tmap: XacStrintmap) -> bool {
    if pairp(p0) {
        if symbolp(head(p0)) {
            if (!head(p0).is_none()) {
                (if (string_downcase(head(p0).to_string()) == "or") { xac_type_expr_p(p0, tmap) } else { None })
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

/// Check whether an AST node is a syntactically valid `!cap` or `!e` effect symbol inside a 3-arg `fn` type.
pub fn xac_fn_eff_sym_p(x: Val, allow_pure: bool) -> bool {
    if (!symbolp(x)) {
        None
    } else {
        let raw = x.to_string();
        if (raw.len() > 1) {
            if (al_at(raw, 0) == 33) {
                if (bytes_find_byte(raw, 0, 47) < 0) {
                    {
                        let low = string_downcase((&raw[1..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                        if al_truthy(&((if al_truthy(&(allow_pure)) { allow_pure } else { (!(low == "pure")) }))) {
                            if (low == "pure") {
                                true
                            } else {
                                al_or(
                                    xac_valid_cap_name_p(low),
                                    || (!((low == "vec") ||
                                        (low == "map") ||
                                        (low == "i64-vec") ||
                                        (low == "f64-vec") ||
                                        (low == "f32-vec") ||
                                        (low == "i32-vec") ||
                                        (low == "u8-vec")))
                                )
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
}

/// Check whether a non-empty proper list contains only valid `!cap`/`!e` effect symbols (excluding `!pure`).
pub fn xac_fn_eff_list_p(xs: Val) -> bool {
    if (xs.is_none() || (!pairp(xs))) {
        None
    } else if tail(xs).is_none() {
        xac_fn_eff_sym_p(head(xs), None)
    } else {
        if al_truthy(&(xac_fn_eff_sym_p(head(xs), None))) {
            xac_fn_eff_list_p(tail(xs))
        } else {
            None
        }
    }
}

/// Check whether the 3rd argument of `(fn (A ...) R eff)` is a valid effect annotation (`()`, `!pure`, `!cap`/`!e`, or list).
pub fn xac_fn_eff_syntax_p(eff: Val) -> bool {
    if eff.is_none() {
        true
    } else if symbolp(eff) {
        xac_fn_eff_sym_p(eff, true)
    } else if pairp(eff) {
        xac_fn_eff_list_p(eff)
    } else {
        None
    }
}

/// Largest element count a length-indexed vector type may declare, matching the compiler's static bound.
pub fn xac_vec_len_max() -> i64 {
    1048576
}

/// Check whether an AST node is a usable length index of `(vec T N)` / `(f64-vec N)`: an integer in `0..1048576`.
pub fn xac_vec_len_ok_p(x: Val) -> bool {
    (numberp(x) && ((!f64p(x)) && ((x >= 0) && (x <= xac_vec_len_max()))))
}

/// Recognize the five unboxed typed-array heads that accept a length index, e.g. `(f64-vec 4)`.
pub fn xac_typed_vec_head_p(s: String) -> bool {
    (
        (s == "f64-vec") ||
        ((s == "i64-vec") || ((s == "f32-vec") || ((s == "i32-vec") || (s == "u8-vec"))))
    )
}

/// Check whether every argument of a user-declared parameterized type parses, allowing effect arguments
/// (`(Router !io)`, `(Router !pure)`, `(Router !e)`, `(Handler ())`, `(Handler (!io !fs))`) where bound.
pub fn xac_targ_list_p(xs: Val, tmap: XacStrintmap) -> bool {
    if xs.is_none() {
        true
    } else if (pairp(xs) &&
        (al_truthy(&(xac_fn_eff_syntax_p(head(xs)))) || al_truthy(&(xac_type_expr_p(head(xs), tmap))))) {
        xac_targ_list_p(tail(xs), tmap)
    } else {
        None
    }
}

/// Validate whether an AST form is a recognized primitive, compound, or declared user type expression.
pub fn xac_type_expr_p(expr: Val, tmap: XacStrintmap) -> bool {
    if symbolp(expr) {
        let ls = string_downcase(expr.to_string());
        al_or(xac_known_prim_type_p(expr), || (al_map_get_or(tmap, ls, -1) == 0))
    } else if (pairp(expr) &&
        (xac_proper_list_len_loop(expr, 0) >= 0) &&
        symbolp(head(expr)) &&
        (!head(expr).is_none()) &&
        (!(al_eq(head(expr), true)))) {
        let hd = head(expr);
        let args = tail(expr);
        let hs = string_downcase(hd.to_string());
        let s = xac_unbang_str(hd);
        let n = xac_proper_list_len_loop(args, 0);
        if (s == "vec") {
            if al_truthy(&(if (n == 1) {
                    true
                } else {
                    (if (n == 2) { xac_vec_len_ok_p(head(tail(args))) } else { None })
                })) {
                xac_type_expr_p(head(args), tmap)
            } else {
                None
            }
        } else if al_truthy(&(xac_typed_vec_head_p(s))) {
            (if (n == 1) { xac_vec_len_ok_p(head(args)) } else { None })
        } else if ((hs == "list") || (hs == "pvec") || (hs == "?") || (hs == "future")) {
            (if (n == 1) { xac_type_expr_p(head(args), tmap) } else { None })
        } else if ((hs == "pair") || (s == "map")) {
            (if (n == 2) { xac_type_expr_list_p(args, tmap) } else { None })
        } else if (hs == "pid") {
            (if (n == 1) { xac_type_expr_p(head(args), tmap) } else { None })
        } else if (hs == "or") {
            (if (n >= 2) { xac_union_member_list_p(args, tmap) } else { None })
        } else if (hs == "values") {
            xac_type_expr_list_p(args, tmap)
        } else if (hs == "tuple") {
            (if (n >= 1) { xac_type_expr_list_p(args, tmap) } else { None })
        } else if (hs == "struct") {
            (if (n == 1) { xac_type_expr_p(head(args), tmap) } else { None })
        } else if ((hs == "fn") || (hs == "function")) {
            if al_truthy(&(if (n == 2) {
                    true
                } else {
                    (if (n == 3) { xac_fn_eff_syntax_p(nth(2, args)) } else { None })
                })) {
                if (xac_proper_list_len_loop(head(args), 0) >= 0) {
                    if al_truthy(&(xac_type_expr_list_p(head(args), tmap))) {
                        xac_type_expr_p(head(tail(args)), tmap)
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
            let nt = al_map_get_or(tmap, hs, 0);
            (if (nt > 0) { (if (n == nt) { xac_targ_list_p(args, tmap) } else { None }) } else { None })
        }
    } else {
        None
    }
}

/// Explicit-stack mirror of the compiler's xa-ret-mentions-result-loop: true when an unquoted `result`
/// symbol occurs anywhere in a form, call heads included (skips quote and __xa_vec_lit subforms).
pub fn xac_ret_mentions_result_loop(stk: Vec<Val>) -> bool {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if symbolp(e) {
            if (string_downcase(e.to_string()) == "result") {
                true
            } else {
                xac_ret_mentions_result_loop(rem)
            }
        } else if pairp(e) {
            let hd = head(e);
            if (symbolp(hd) &&
                ((string_downcase(hd.to_string()) == "quote") || (hd.to_string() == "__xa_vec_lit"))) {
                xac_ret_mentions_result_loop(rem)
            } else {
                xac_ret_mentions_result_loop(cons(head(e), cons(tail(e), rem)))
            }
        } else {
            xac_ret_mentions_result_loop(rem)
        }
    }
}

/// Mirror of the compiler's xa-ret-pred-head-p: does a return spec's second item start with a refinement predicate?
pub fn xac_ret_pred_head_p(p0: Val) -> bool {
    if pairp(p0) {
        if symbolp(head(p0)) {
            {
                let s = string_downcase(head(p0).to_string());
                (
                    (s == "=") ||
                    (
                        (s == "<") ||
                        (
                            (s == ">") ||
                            (
                                (s == "<=") ||
                                (
                                    (s == ">=") ||
                                    (
                                        (s == "fx=") ||
                                        (
                                            (s == "fx<") ||
                                            (
                                                (s == "fx>") ||
                                                (
                                                    (s == "fx<=") ||
                                                    (
                                                        (s == "fx>=") ||
                                                        (
                                                            (s == "f64=") ||
                                                            (
                                                                (s == "f64<") ||
                                                                (
                                                                    (s == "f64>") ||
                                                                    (
                                                                        (s == "and") ||
                                                                        (
                                                                            (s == "or") ||
                                                                            (
                                                                                (s == "not") ||
                                                                                (
                                                                                    (s == "eq") ||
                                                                                    (
                                                                                        (s == "equal") ||
                                                                                        (
                                                                                            (s == "null") ||
                                                                                            (
                                                                                                (s == "pairp") ||
                                                                                                (
                                                                                                    (s == "vecp") ||
                                                                                                    (
                                                                                                        (s == "pvecp") ||
                                                                                                        (
                                                                                                            (s == "mapp") ||
                                                                                                            ((s == "numberp") || ((s == "stringp") || ((s == "symbolp") || (s == "futurep"))))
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
        } else {
            None
        }
    } else {
        None
    }
}

/// Mirror the compiler's return splitter (xa-split-ret-refinement-tp): is a 2-element return spec `(T0 P0)` a
/// refinement (runtime ensures P0)? Keeps the anti-skip contract count >= the contracts the compiler emits.
pub fn xac_ret_has_refinement_p(rawret: Val, tmap: XacStrintmap, res_is_tp: bool) -> bool {
    if (pairp(rawret) && (xac_proper_list_len_loop(rawret, 0) == 2)) {
        let t0 = head(rawret);
        let p0 = head(tail(rawret));
        let ment = (if (!al_truthy(&(res_is_tp))) { xac_ret_mentions_result_loop(vec![p0]) } else { None });
        if (!pairp(p0)) {
            None
        } else if (!symbolp(t0)) {
            true
        } else {
            let ts = string_downcase(t0.to_string());
            let ar = al_map_get_or(tmap, ts, -1);
            if ((ts == "values") || (ts == "fn") || (ts == "struct") || (ts == "?") || (ts == "tuple")) {
                None
            } else if ((ts == "or") || (ts == "pid")) {
                (!(al_truthy(&(xac_type_expr_p(rawret, tmap)))))
            } else if (ar > 0) {
                ment
            } else if ((ts == "list") || (ts == "vec") || (ts == "pvec") || (ts == "!vec") || (ts == "future")) {
                if al_truthy(&(ment)) {
                    ment
                } else {
                    if al_truthy(&(xac_ret_pred_head_p(p0))) {
                        (!(al_truthy(&(xac_or_type_expr_p(p0, tmap)))))
                    } else {
                        None
                    }
                }
            } else {
                true
            }
        }
    } else {
        None
    }
}

/// Return true when a function header's type-parameter list declares a parameter named `result` (case-insensitive).
pub fn xac_hdr_result_tparam_p(hdr: Val) -> bool {
    (if pairp(hdr) { xac_sym_list_has_result_p(tail(hdr)) } else { None })
}

/// Scan a (possibly improper) list for a symbol spelled `result` in any letter case, looking inside Wave-T9C
/// `(a Trait ...)` constraint entries so a constrained type parameter named `result` is still seen.
pub fn xac_sym_list_has_result_p(xs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if (symbolp(head(xs)) && (string_downcase(head(xs).to_string()) == "result")) {
        true
    } else if (pairp(head(xs)) &&
        symbolp(head(head(xs))) &&
        (string_downcase(head(head(xs)).to_string()) == "result")) {
        true
    } else {
        xac_sym_list_has_result_p(tail(xs))
    }
}

/// Accept a plain `name` or polymorphic `(name tp ...)` function header (the compiler emits contracts for both).
pub fn xac_def_header_p(hdr: Val) -> bool {
    (symbolp(hdr) || (pairp(hdr) && symbolp(head(hdr))))
}

/// Scan leading requires/ensures/decreases contract clauses to check if any non-empty ensures clause is present.
pub fn xac_split_contracts_has_ens_p(forms: Val, has_ens: bool) -> bool {
    if (pairp(forms) && pairp(tail(forms)) && pairp(head(forms)) && symbolp(head(head(forms)))) {
        let hd = string_downcase(head(head(forms)).to_string());
        if (hd == "ensures") {
            xac_split_contracts_has_ens_p(tail(forms), (if al_truthy(&(has_ens)) { has_ens } else { pairp(tail(head(forms))) }))
        } else if ((hd == "requires") || (hd == "decreases")) {
            xac_split_contracts_has_ens_p(tail(forms), has_ens)
        } else {
            has_ens
        }
    } else {
        has_ens
    }
}

/// Determine whether a top-level function definition (plain or polymorphic header) declares a return refinement or ensures postcondition.
pub fn xac_defun_has_ensures_with(f: Val, tmap: XacStrintmap) -> bool {
    if (pairp(f) &&
        (al_eq(head(f), sym("defun")) ||
            al_eq(head(f), sym("defun-local")) ||
            al_eq(head(f), sym("def")) ||
            al_eq(head(f), sym("def-"))) &&
        (xac_proper_list_len_loop(f, 0) >= 4) &&
        al_truthy(&(xac_def_header_p(head(tail(f)))))) {
        let after = tail(tail(tail(f)));
        let res_tp = xac_hdr_result_tparam_p(head(tail(f)));
        if (pairp(after) && al_truthy(&(xac_arrow_sym_p(head(after))))) {
            if (xac_proper_list_len_loop(after, 0) >= 3) {
                let rawret = head(tail(after));
                if al_truthy(&(xac_ret_has_refinement_p(rawret, tmap, res_tp))) {
                    true
                } else {
                    xac_split_contracts_has_ens_p(xac_skip_cap_spec(tail(tail(after))), None)
                }
            } else {
                None
            }
        } else {
            xac_split_contracts_has_ens_p(xac_skip_cap_spec(after), None)
        }
    } else {
        None
    }
}

/// Test whether a top-level form is a Wave-T9C `(impl (Trait Type) (def m ...) ...)` declaration whose method
/// clauses hold ordinary def bodies the contract and spec scanners must still see.
pub fn xac_is_impl_form_p(f: Val) -> bool {
    (
        pairp(f) &&
        (
            symbolp(head(f)) &&
            ((string_downcase(head(f).to_string()) == "impl") && (pairp(tail(f)) && pairp(head(tail(f)))))
        )
    )
}

/// Ignore symbol and grouped effect arguments when counting value type targets in an impl application.
// local
fn xac_impl_has_type_target_p(args: Val) -> bool {
    if pairp(args) {
        if (head(args).is_none() ||
                al_truthy(&(xac_fn_eff_sym_p(head(args), true))) ||
                (pairp(head(args)) && al_truthy(&(xac_fn_eff_list_p(head(args)))))) {
            xac_impl_has_type_target_p(tail(args))
        } else {
            true
        }
    } else {
        None
    }
}

/// Require a value target in a proper trait application, ignoring its trailing effects.
pub fn xac_impl_constrained_p(f: Val) -> bool {
    if al_truthy(&(xac_is_impl_form_p(f))) {
        if pairp(tail(f)) {
            if pairp(tail(tail(f))) {
                {
                    let y = head(tail(tail(f)));
                    if pairp(y) {
                        if symbolp(head(y)) {
                            if (!head(y).is_none()) {
                                if (xac_proper_list_len_loop(y, 0) >= 2) {
                                    if al_truthy(&(xac_impl_has_type_target_p(tail(y)))) {
                                        {
                                            let h = string_downcase(head(y).to_string());
                                            (!((h == "def") ||
                                                (h == "defun") ||
                                                (h == "def-") ||
                                                (h == "defun-local") ||
                                                ((h.len() > 0) && (al_at(h, 0) == 58))))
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
}

/// Method clauses of an impl declaration (its def forms), skipping a Wave-T11 leading constraint list, or nil
/// for any other form.
pub fn xac_impl_clauses(f: Val) -> Val {
    if (!al_truthy(&(xac_is_impl_form_p(f)))) {
        None
    } else if al_truthy(&(xac_impl_constrained_p(f))) {
        if pairp(tail(tail(f))) {
            tail(tail(tail(f)))
        } else {
            None
        }
    } else {
        tail(tail(f))
    }
}

/// Test whether a form introduces a trait default method: the `def` and `defun` heads a `(trait ...)` body may
/// use. The private `def-` and `defun-local` heads are not among them (`xa-tr-trait-def-head-p` in
/// `src/xa_comp_traits.aln` is the compiler's own answer), so a trait entry written with one is never scanned
/// here as a default method the compiler then rejects.
pub fn xac_def_clause_p(m: Val) -> bool {
    if pairp(m) {
        if symbolp(head(m)) {
            {
                let h = string_downcase(head(m).to_string());
                ((h == "def") || (h == "defun"))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Test whether a trait body entry is the Wave-T11 `:super` keyword introducing a supertrait specification.
pub fn xac_super_kw_p(x: Val) -> bool {
    (symbolp(x) && ((!x.is_none()) && (string_downcase(x.to_string()) == ":super")))
}

/// Test whether a top-level form is a `(trait (Ord a) ...)` declaration, whose Wave-T11 body may carry default
/// `(def ...)` methods the contract and spec scanners must still see.
pub fn xac_is_trait_form_p(f: Val) -> bool {
    (
        pairp(f) &&
        (symbolp(head(f)) && ((string_downcase(head(f).to_string()) == "trait") && pairp(tail(f))))
    )
}

/// Collect the default `(def ...)` methods of a trait body, skipping bare method signatures and every
/// `:super <spec>` pair.
pub fn xac_trait_defs_loop(ms: Val, acc: Val) -> Val {
    if (!pairp(ms)) {
        reverse(acc)
    } else if al_truthy(&(xac_super_kw_p(head(ms)))) {
        xac_trait_defs_loop((if pairp(tail(ms)) { tail(tail(ms)) } else { None }), acc)
    } else if al_truthy(&(xac_def_clause_p(head(ms)))) {
        xac_trait_defs_loop(tail(ms), cons(head(ms), acc))
    } else {
        xac_trait_defs_loop(tail(ms), acc)
    }
}

/// Default method clauses of a trait declaration, or nil for any other form.
pub fn xac_trait_clauses(f: Val) -> Val {
    if al_truthy(&(xac_is_trait_form_p(f))) {
        xac_trait_defs_loop(tail(tail(f)), None)
    } else {
        None
    }
}

/// Count functions with ensures/refinement contracts across top-level and module forms to guard against silent proof skipping.
pub fn xac_count_contracts_loop(forms: Vec<Val>, acc: i64, cur_mod: Val, base_tmap: XacStrintmap, tmap: XacStrintmap, mexps: XacOpts, mtyps: XacModtypemap, ra: XacStrset) -> i64 {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (pairp(f) &&
            al_eq(head(f), sym("module")) &&
            pairp(tail(f)) &&
            symbolp(head(tail(f))) &&
            pairp(tail(tail(f)))) {
            let mname = string_downcase(head(tail(f)).to_string());
            let mt = mtyps.get(mname);
            let mod_t = if mt.is_none() {
                base_tmap
            } else {
                xac_bind_imported_tkeys(map_keys(mt), mname, None, true, base_tmap)
            };
            let sub_cnt = xac_count_contracts_loop(tail(tail(f)), 0, mname, mod_t, mod_t, mexps, mtyps, ra);
            xac_count_contracts_loop(rem, (acc + sub_cnt), cur_mod, base_tmap, tmap, mexps, mtyps, ra)
        } else if (pairp(f) && al_eq(head(f), sym("import"))) {
            let nt = xac_apply_imp_types(f, cur_mod, tmap, mexps, mtyps);
            xac_count_contracts_loop(rem, acc, cur_mod, base_tmap, nt, mexps, mtyps, ra)
        } else if al_truthy(&(xac_is_impl_form_p(f))) {
            let sub_cnt = xac_count_contracts_loop(xac_impl_clauses(f), 0, cur_mod, base_tmap, tmap, mexps, mtyps, ra);
            xac_count_contracts_loop(rem, (acc + sub_cnt), cur_mod, base_tmap, tmap, mexps, mtyps, ra)
        } else if al_truthy(&(xac_is_trait_form_p(f))) {
            let sub_cnt = xac_count_contracts_loop(xac_trait_clauses(f), 0, cur_mod, base_tmap, tmap, mexps, mtyps, ra);
            xac_count_contracts_loop(rem, (acc + sub_cnt), cur_mod, base_tmap, tmap, mexps, mtyps, ra)
        } else {
            xac_count_contracts_loop(rem, if (al_truthy(&(xac_defun_has_ensures_with(f, tmap))) ||
                    al_truthy(&(xac_def_alias_refined_p(f, ra, None)))) {
                (acc + 1)
            } else {
                acc
            }, cur_mod, base_tmap, tmap, mexps, mtyps, ra)
        }
    }
}

/// Collect all declared struct/data/type-alias arities and per-module type sets across a parsed program.
pub fn xac_collect_mod_tdecls_state(forms: Vec<Val>, cur_mod: Val, tmap: XacStrintmap, mtyps: XacModtypemap) -> (XacStrintmap, XacModtypemap) {
    if forms.is_none() {
        cons(tmap, mtyps)
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (!(pairp(f) && symbolp(head(f)))) {
            xac_collect_mod_tdecls_state(rem, cur_mod, tmap, mtyps)
        } else {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "module") && pairp(tail(f)) && symbolp(head(tail(f)))) {
                let mname = string_downcase(head(tail(f)).to_string());
                let sub = xac_collect_mod_tdecls_state(tail(tail(f)), mname, tmap, mtyps);
                xac_collect_mod_tdecls_state(rem, cur_mod, head(sub), tail(sub))
            } else if (((hn == "struct") || (hn == "defstruct") || (hn == "data") || (hn == "type")) &&
                pairp(tail(f))) {
                let nm = xac_type_hdr_name(head(tail(f)));
                if nm.is_none() {
                    xac_collect_mod_tdecls_state(rem, cur_mod, tmap, mtyps)
                } else {
                    let ar = xac_tparam_cnt(head(tail(f)));
                    let t1 = if cur_mod.is_none() {
                        map_put(tmap, nm, ar)
                    } else {
                        map_put(tmap, concat(cur_mod, "/", nm), ar)
                    };
                    let mt1 = if cur_mod.is_none() {
                        mtyps
                    } else {
                        map_put(mtyps, cur_mod, map_put(al_map_get_or(mtyps, cur_mod, HashMap::new()), nm, true))
                    };
                    xac_collect_mod_tdecls_state(rem, cur_mod, t1, mt1)
                }
            } else {
                xac_collect_mod_tdecls_state(rem, cur_mod, tmap, mtyps)
            }
        }
    }
}

/// Parse a source file and count its declared postcondition contracts for --verify completeness checking.
// !caps: !fs-ro
pub fn xac_count_contracts_file(path: String) -> XacResult<Val> {
    xac_let_ok_with(
        e(cons(None, concat("parse error in ", path, ": ", e))),
        forms(xac_parse_lisp(read_file(path)))(),
        {
            let st = xac_collect_mod_tdecls_state(forms, None, HashMap::new(), HashMap::new());
            let base_t = head(st);
            let mtyps = tail(st);
            cons(
                true,
                xac_count_contracts_loop(forms, 0, None, base_t, base_t, HashMap::new(), mtyps, xac_refined_alias_names(forms))
            )
        }
    )
}

/// Check whether any parameter binding in a function signature carries a refinement predicate.
pub fn xac_params_have_refinement_p(params: Val) -> bool {
    if (!pairp(params)) {
        None
    } else {
        let p = head(params);
        if (pairp(p) && (xac_proper_list_len_loop(p, 0) >= 3)) {
            true
        } else {
            xac_params_have_refinement_p(tail(params))
        }
    }
}

/// Scan leading contract clauses to check if any requires, ensures, or decreases specification is present.
pub fn xac_split_contracts_has_any_p(forms: Val, has_c: bool) -> bool {
    if (pairp(forms) && pairp(tail(forms)) && pairp(head(forms)) && symbolp(head(head(forms)))) {
        let hd = string_downcase(head(head(forms)).to_string());
        if ((hd == "ensures") || (hd == "requires") || (hd == "decreases")) {
            xac_split_contracts_has_any_p(tail(forms), (if al_truthy(&(has_c)) { has_c } else { pairp(tail(head(forms))) }))
        } else {
            has_c
        }
    } else {
        has_c
    }
}

/// Determine whether a function definition (plain or polymorphic header) carries any parameter/return refinement or contract clause.
pub fn xac_defun_has_any_contract_with(f: Val, tmap: XacStrintmap) -> bool {
    if (pairp(f) &&
        (al_eq(head(f), sym("defun")) ||
            al_eq(head(f), sym("defun-local")) ||
            al_eq(head(f), sym("def")) ||
            al_eq(head(f), sym("def-"))) &&
        (xac_proper_list_len_loop(f, 0) >= 4) &&
        al_truthy(&(xac_def_header_p(head(tail(f)))))) {
        let params = nth(2, f);
        let after = tail(tail(tail(f)));
        let res_tp = xac_hdr_result_tparam_p(head(tail(f)));
        if al_truthy(&(xac_params_have_refinement_p(params))) {
            true
        } else if (pairp(after) && al_truthy(&(xac_arrow_sym_p(head(after))))) {
            if (xac_proper_list_len_loop(after, 0) >= 3) {
                let rawret = head(tail(after));
                if al_truthy(&(xac_ret_has_refinement_p(rawret, tmap, res_tp))) {
                    true
                } else {
                    xac_split_contracts_has_any_p(xac_skip_cap_spec(tail(tail(after))), None)
                }
            } else {
                None
            }
        } else {
            xac_split_contracts_has_any_p(xac_skip_cap_spec(after), None)
        }
    } else {
        None
    }
}

/// Test whether an AST form is a proof law declaration (law, bidi-law, or verify-theorem).
pub fn xac_is_law_form_p(f: Val) -> bool {
    (
        pairp(f) &&
        (
            symbolp(head(f)) &&
            (
                al_eq(head(f), sym("law")) ||
                (al_eq(head(f), sym("bidi-law")) || al_eq(head(f), sym("verify-theorem")))
            )
        )
    )
}

/// Validate that a law declaration's bound variable list consists of distinct non-boolean symbols.
pub fn xac_law_binders_valid_p(vars: Val, seen: XacSymset) -> bool {
    if vars.is_none() {
        true
    } else {
        if pairp(vars) {
            {
                let v = head(vars);
                if symbolp(v) {
                    if (!v.is_none()) {
                        if (!(al_eq(v, true))) {
                            if (!seen.contains_key(v)) {
                                xac_law_binders_valid_p(tail(vars), map_put(seen, v, true))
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
    }
}

/// Validate the 5-element shape, name, and distinct binder list of a law/bidi-law/verify-theorem form.
pub fn xac_law_form_valid_p(f: Val) -> bool {
    if (xac_proper_list_len_loop(f, 0) == 5) {
        if symbolp(head(tail(f))) {
            if (!head(tail(f)).is_none()) {
                if (!(al_eq(head(tail(f)), true))) {
                    xac_law_binders_valid_p(nth(2, f), HashMap::new())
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

/// Only verification treats top-level laws as proof declarations. Keep the
/// original source for the extractor, optimizer and source fingerprint.
pub fn xac_verify_project_forms(forms: Vec<Val>, acc: Vec<Val>, laws: i64, seen: XacSymset) -> XacResult<Val> {
    if forms.is_none() {
        cons(true, cons(reverse(acc), laws))
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if al_truthy(&(xac_is_law_form_p(f))) {
            if (!al_truthy(&(xac_law_form_valid_p(f)))) {
                cons(
                    None,
                    concat("Malformed ", head(f).to_string(), ": expected (name (vars...) lhs rhs) with valid, distinct variables")
                )
            } else if seen.contains_key(head(tail(f))) {
                cons(None, concat("Duplicate law name '", head(tail(f)).to_string(), "'"))
            } else {
                xac_verify_project_forms(rem, acc, al_wrap((laws + 1)), map_put(seen, head(tail(f)), true))
            }
        } else if (pairp(f) &&
            al_eq(head(f), sym("module")) &&
            (xac_proper_list_len_loop(f, 0) >= 2) &&
            symbolp(head(tail(f)))) {
            xac_let_ok(
                (projected(xac_verify_project_forms(tail(tail(f)), None, 0, HashMap::new())))(),
                xac_verify_project_forms(rem, cons(cons(head(f), cons(head(tail(f)), head(projected))), acc), al_wrap((laws + tail(projected))), seen)
            )
        } else {
            xac_verify_project_forms(rem, cons(f, acc), laws, seen)
        }
    }
}

/// Lowercased base name of a symbol after its last '/' module qualifier.
pub fn xac_sym_base_name(s: Val) -> String {
    let low = string_downcase(s.to_string());
    let i = xac_last_slash_idx(low, 0, -1);
    if (i < 0) {
        low
    } else {
        (&low[al_wrap((i + 1))..low.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Push every element of a vector literal onto an explicit scan stack.
pub fn xac_push_vec_elems(v: Val, i: i64, stk: Vec<Val>) -> Vec<Val> {
    if (i < 0) {
        stk
    } else {
        xac_push_vec_elems(v, al_wrap((i - 1)), cons(al_at(v, i), stk))
    }
}

/// Add the base name of every symbol occurring in a form (quoted data included, conservatively) to a set.
pub fn xac_prune_scan_syms(stk: Vec<Val>, acc: XacStrset) -> XacStrset {
    if stk.is_none() {
        acc
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if symbolp(e) {
            xac_prune_scan_syms(rem, map_put(acc, xac_sym_base_name(e), true))
        } else if pairp(e) {
            xac_prune_scan_syms(cons(head(e), cons(tail(e), rem)), acc)
        } else if vecp(e) {
            xac_prune_scan_syms(xac_push_vec_elems(e, al_wrap((e.len() - 1)), rem), acc)
        } else {
            xac_prune_scan_syms(rem, acc)
        }
    }
}

/// Base name of a def/def-/defun/defun-local form's (plain or polymorphic) header, or nil for other forms.
pub fn xac_prune_def_name(f: Val) -> Val {
    if (pairp(f) &&
        (al_eq(head(f), sym("def")) ||
            al_eq(head(f), sym("def-")) ||
            al_eq(head(f), sym("defun")) ||
            al_eq(head(f), sym("defun-local"))) &&
        (xac_proper_list_len_loop(f, 0) >= 4)) {
        let hdr = head(tail(f));
        if symbolp(hdr) {
            xac_sym_base_name(hdr)
        } else if (pairp(hdr) && symbolp(head(hdr))) {
            xac_sym_base_name(head(hdr))
        } else {
            None
        }
    } else {
        None
    }
}

/// Conservative test: could a def carry any contract (parameter refinement, return refinement, or a
/// requires/ensures/decreases clause)? Such defs are never pruned. The return check deliberately consults no user
/// type map: the compiler's splitter treats a `(type ...)` alias head, or a type its scope cannot see, as a
/// refinement head, so only builtin heads like `(? (list i64))` or `(tuple ...)` are ever judged contract-free.
pub fn xac_prune_maybe_contract_p(f: Val) -> bool {
    let after = tail(tail(tail(f)));
    let res_tp = xac_hdr_result_tparam_p(head(tail(f)));
    al_or(
        xac_params_have_refinement_p(nth(2, f)),
        || al_or(
            if pairp(after) {
                if al_truthy(&(xac_arrow_sym_p(head(after)))) {
                    if pairp(tail(after)) {
                        xac_ret_has_refinement_p(head(tail(after)), HashMap::new(), res_tp)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            },
            || xac_split_contracts_has_any_p(xac_skip_cap_spec(if (pairp(after) && al_truthy(&(xac_arrow_sym_p(head(after)))) && pairp(tail(after))) {
                tail(tail(after))
            } else {
                after
            }), None)
        )
    )
}

/// Is a module-body form a prunable candidate (a contract-free def)?
pub fn xac_prune_candidate_p(f: Val) -> bool {
    ((!xac_prune_def_name(f).is_none()) && (!al_truthy(&(xac_prune_maybe_contract_p(f)))))
}

/// Gather every def form of a program: top level, module bodies, and impl and trait method clauses.
pub fn xac_prune_all_defs(forms: Val, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (!xac_prune_def_name(f).is_none()) {
            xac_prune_all_defs(rem, cons(f, acc))
        } else if (pairp(f) && al_eq(head(f), sym("module")) && pairp(tail(f))) {
            xac_prune_all_defs(rem, xac_prune_all_defs(tail(tail(f)), acc))
        } else if al_truthy(&(xac_is_impl_form_p(f))) {
            xac_prune_all_defs(rem, xac_prune_all_defs(xac_impl_clauses(f), acc))
        } else if al_truthy(&(xac_is_trait_form_p(f))) {
            xac_prune_all_defs(rem, xac_prune_all_defs(xac_trait_clauses(f), acc))
        } else {
            xac_prune_all_defs(rem, acc)
        }
    }
}

/// Is `f` a type declaration (struct, defstruct, data, type, enum or newtype) with a header?
pub fn xac_prune_tdecl_p(f: Val) -> bool {
    if pairp(f) {
        if symbolp(head(f)) {
            if pairp(tail(f)) {
                {
                    let h = string_downcase(head(f).to_string());
                    (
                        (h == "struct") ||
                        (
                            (h == "defstruct") ||
                            ((h == "data") || ((h == "type") || ((h == "enum") || (h == "newtype"))))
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
}

/// Add a declared name to `acc` both as written and with trailing '?'/'!' stripped, the two spellings
/// xac-prune-any-tname-p compares mentioned symbols against.
pub fn xac_prune_put_name(acc: XacStrset, nm: String) -> XacStrset {
    map_put(map_put(acc, nm, true), xac_prune_strip_suffix(nm, nm.len()), true)
}

/// Add the variant names of an ADT or enum body (bare symbols and clause heads) to `acc`.
pub fn xac_prune_variant_names(vs: Val, acc: XacStrset) -> XacStrset {
    if (!pairp(vs)) {
        acc
    } else if symbolp(head(vs)) {
        xac_prune_variant_names(tail(vs), xac_prune_put_name(acc, xac_sym_base_name(head(vs))))
    } else if (pairp(head(vs)) && symbolp(head(head(vs)))) {
        xac_prune_variant_names(tail(vs), xac_prune_put_name(acc, xac_sym_base_name(head(head(vs)))))
    } else {
        xac_prune_variant_names(tail(vs), acc)
    }
}

/// Record one type declaration: an unparameterized `(type NAME body)` alias seen once goes to the alias map;
/// every other declared name (structs, ADTs, enums, newtypes, their variants, parameterized or repeated
/// aliases) goes to `others`. Returns (aliases . others).
pub fn xac_prune_tdecl_add(f: Val, al: HashMap<String, Val>, others: XacStrset) -> (HashMap<String, Val>, XacStrset) {
    let h = string_downcase(head(f).to_string());
    let raw = xac_type_hdr_name(head(tail(f)));
    let nm = (if raw.is_none() { None } else { xac_sym_base_name(raw) });
    let o1 = if ((h == "data") || (h == "enum")) {
        xac_prune_variant_names(tail(tail(f)), others)
    } else {
        others
    };
    if nm.is_none() {
        cons(al, o1)
    } else if ((h == "type") &&
        symbolp(head(tail(f))) &&
        (xac_proper_list_len_loop(f, 0) == 3) &&
        (!al.contains_key(nm))) {
        cons(map_put(al, nm, nth(2, f)), o1)
    } else {
        cons(al, xac_prune_put_name(o1, nm))
    }
}

/// Collect the type declarations of a program at any nesting as (aliases . others) (xac-prune-tdecl-add).
pub fn xac_prune_tdecls(forms: Val, acc: (HashMap<String, Val>, XacStrset)) -> (HashMap<String, Val>, XacStrset) {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (pairp(f) && al_eq(head(f), sym("module")) && pairp(tail(f))) {
            xac_prune_tdecls(rem, xac_prune_tdecls(tail(tail(f)), acc))
        } else if al_truthy(&(xac_prune_tdecl_p(f))) {
            xac_prune_tdecls(rem, xac_prune_tdecl_add(f, acc.0, acc.1))
        } else {
            xac_prune_tdecls(rem, acc)
        }
    }
}

/// Arity a compound plain type head takes: 1 for list/pvec/?/future/vec (a second `vec` argument is a
/// length index), 2 for pair/map, -1 (one or more) for tuple, -2 (two or more) for or, and 0 for every other
/// head (scalars, typed vectors, fn, values, user types), which is never plain.
pub fn xac_prune_head_arity(h: Val) -> i64 {
    if (!symbolp(h)) {
        0
    } else {
        let s = xac_unbang_str(h);
        if ((s == "list") ||
            (s == "pvec") ||
            (s == "?") ||
            (s == "future") ||
            (s == "vec") ||
            (s == "vector")) {
            1
        } else if ((s == "pair") || (s == "map")) {
            2
        } else if (s == "tuple") {
            -1
        } else if (s == "or") {
            -2
        } else {
            0
        }
    }
}

/// Is a type expression built purely from builtin type names, well-formed unions, lists, pairs, maps, tuples
/// and options of them, and the plain aliases `pa` (no refinement, struct, ADT, singleton symbol, literal,
/// function type or length index)?
pub fn xac_prune_plain_type_p(ty: Val, pa: XacStrset) -> bool {
    if symbolp(ty) {
        al_or(xac_known_prim_type_p(ty), || pa.contains_key(xac_sym_base_name(ty)))
    } else if pairp(ty) {
        let ar = xac_prune_head_arity(head(ty));
        let n = xac_proper_list_len_loop(tail(ty), 0);
        if (!(ar == 0)) {
            if al_truthy(&((if (ar > 0) { (n == ar) } else { (n >= al_wrap((0 - ar))) }))) {
                xac_prune_plain_types_p(tail(ty), pa)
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

/// Is every element of a proper list a plain type (xac-prune-plain-type-p)?
pub fn xac_prune_plain_types_p(ts: Val, pa: XacStrset) -> bool {
    if ts.is_none() {
        true
    } else if pairp(ts) {
        if al_truthy(&(xac_prune_plain_type_p(head(ts), pa))) {
            xac_prune_plain_types_p(tail(ts), pa)
        } else {
            None
        }
    } else {
        None
    }
}

/// One pass of the plain-alias fixpoint: add each alias outside `others` whose body is plain under `pa`.
/// Returns (changed . pa).
pub fn xac_prune_pa_pass(names: Vec<String>, al: HashMap<String, Val>, others: XacStrset, pa: XacStrset, changed: bool) -> (bool, XacStrset) {
    if names.is_none() {
        cons(changed, pa)
    } else if ((!pa.contains_key(head(names))) &&
        (!others.contains_key(head(names))) &&
        al_truthy(&(xac_prune_plain_type_p(al.get(head(names)), pa)))) {
        xac_prune_pa_pass(tail(names), al, others, map_put(pa, head(names), true), true)
    } else {
        xac_prune_pa_pass(tail(names), al, others, pa, changed)
    }
}

/// Iterate xac-prune-pa-pass to its fixpoint: the aliases that only rename plain types.
pub fn xac_prune_pa_fix(al: HashMap<String, Val>, others: XacStrset, pa: XacStrset) -> XacStrset {
    let r = xac_prune_pa_pass(map_keys(al), al, others, pa, None);
    if al_truthy(&(head(r))) {
        xac_prune_pa_fix(al, others, tail(r))
    } else {
        tail(r)
    }
}

/// Declared type names that may carry an obligation: every name in `others` plus each alias not in `pa`.
pub fn xac_prune_obl_tnames(names: Vec<String>, pa: XacStrset, acc: XacStrset) -> XacStrset {
    if names.is_none() {
        acc
    } else if pa.contains_key(head(names)) {
        xac_prune_obl_tnames(tail(names), pa, acc)
    } else {
        xac_prune_obl_tnames(tail(names), pa, xac_prune_put_name(acc, head(names)))
    }
}

/// Is every parameter of a def either bare or a two-element `(name type)` with a plain type?
pub fn xac_prune_params_plain_p(ps: Val, pa: XacStrset) -> bool {
    if ps.is_none() {
        true
    } else if (!pairp(ps)) {
        None
    } else if symbolp(head(ps)) {
        xac_prune_params_plain_p(tail(ps), pa)
    } else if (pairp(head(ps)) && pairp(tail(head(ps))) && tail(tail(head(ps))).is_none()) {
        if al_truthy(&(xac_prune_plain_type_p(head(tail(head(ps))), pa))) {
            xac_prune_params_plain_p(tail(ps), pa)
        } else {
            None
        }
    } else {
        None
    }
}

/// Are the parameter annotations and the declared return type (if any) of def `f` all plain?
pub fn xac_prune_sig_plain_p(f: Val, pa: XacStrset) -> bool {
    let after = tail(tail(tail(f)));
    if al_truthy(&(xac_prune_params_plain_p(nth(2, f), pa))) {
        if (!(pairp(after) && al_truthy(&(xac_arrow_sym_p(head(after)))) && pairp(tail(after)))) {
            true
        } else {
            xac_prune_plain_type_p(head(tail(after)), pa)
        }
    } else {
        None
    }
}

/// Drop trailing '?' and '!' bytes from the first `n` bytes of `s`.
pub fn xac_prune_strip_suffix(s: String, n: i64) -> String {
    if ((n > 0) && ((al_at(s, al_wrap((n - 1))) == 63) || (al_at(s, al_wrap((n - 1))) == 33))) {
        xac_prune_strip_suffix(s, al_wrap((n - 1)))
    } else {
        (&s[0..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Is some run of '-'-separated components of `s` starting at byte `i` (ending at or after `j`) in `tn`?
pub fn xac_prune_tname_ends(s: String, i: i64, j: i64, n: i64, tn: XacStrset) -> bool {
    let d = string_find(s, "-", j);
    if (d < 0) {
        tn.contains_key((&s[i..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        if tn.contains_key((&s[i..d] /* approximate: byte-string sub, panics off a UTF-8 boundary */)) {
            true
        } else {
            xac_prune_tname_ends(s, i, al_wrap((d + 1)), n, tn)
        }
    }
}

/// Try every component start of `s` at or after byte `i` for xac-prune-tname-ends.
pub fn xac_prune_tname_starts(s: String, i: i64, n: i64, tn: XacStrset) -> bool {
    if (i > n) {
        None
    } else if al_truthy(&(xac_prune_tname_ends(s, i, i, n, tn))) {
        true
    } else {
        let d = string_find(s, "-", i);
        if (d < 0) {
            None
        } else {
            xac_prune_tname_starts(s, al_wrap((d + 1)), n, tn)
        }
    }
}

/// Does any mentioned symbol name a declared type or contain one as a run of '-'-separated components (after
/// trailing '?'/'!'), the way struct/ADT constructors, accessors and predicates (make-s, s-a, s?) do?
pub fn xac_prune_any_tname_p(syms: Vec<String>, tn: XacStrset) -> bool {
    if syms.is_none() {
        None
    } else if al_truthy(&(xac_prune_tname_starts(head(syms), 0, head(syms).len(), tn))) {
        true
    } else if al_truthy(&({
        let core = xac_prune_strip_suffix(head(syms), head(syms).len());
        xac_prune_tname_starts(core, 0, core.len(), tn)
    })) {
        true
    } else {
        xac_prune_any_tname_p(tail(syms), tn)
    }
}

/// Is any string of `xs` in the set `s`?
pub fn xac_prune_any_in_p(xs: Vec<String>, s: XacStrset) -> bool {
    if xs.is_none() {
        None
    } else if s.contains_key(head(xs)) {
        true
    } else {
        xac_prune_any_in_p(tail(xs), s)
    }
}

/// Is a `let`-family binding list free of non-plain `((name type) value)` annotations?
pub fn xac_prune_binds_plain_p(bs: Val, pa: XacStrset) -> bool {
    if (!pairp(bs)) {
        true
    } else if (pairp(head(bs)) && pairp(head(head(bs)))) {
        if al_truthy(&(xac_prune_params_plain_p(vec![head(head(bs))], pa))) {
            xac_prune_binds_plain_p(tail(bs), pa)
        } else {
            None
        }
    } else {
        xac_prune_binds_plain_p(tail(bs), pa)
    }
}

/// Does a lambda/fn form carry a non-plain parameter or `-> type` annotation?
pub fn xac_prune_lambda_obl_p(e: Val, pa: XacStrset) -> bool {
    if (!pairp(tail(e))) {
        true
    } else {
        if (!(al_truthy(&(xac_prune_params_plain_p(head(tail(e)), pa))))) {
            true
        } else {
            if pairp(tail(tail(e))) {
                if al_truthy(&(xac_arrow_sym_p(head(tail(tail(e)))))) {
                    (
                        (!pairp(tail(tail(tail(e))))) ||
                        (!(al_truthy(&(xac_prune_plain_type_p(head(tail(tail(tail(e)))), pa)))))
                    )
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// Does a def/def-/defun/defun-local form carry an own obligation: a possible contract, a generic header (type
/// or length parameters), or a non-plain signature?
pub fn xac_prune_def_obl_p(e: Val, pa: XacStrset) -> bool {
    al_or(
        xac_prune_maybe_contract_p(e),
        || (pairp(head(tail(e))) || (!(al_truthy(&(xac_prune_sig_plain_p(e, pa))))))
    )
}

/// Does one subform of a def carry a Wave-T12 annotation: a non-plain lambda/let/bind/nested-def annotation,
/// a typed-vector head `(i64-vec ...)`, a `(vec T N)` whose element is a type name, or an `or` with a quoted
/// singleton symbol? Over-approximates on ordinary code (only keeps more defs).
pub fn xac_prune_node_obl_p(e: Val, pa: XacStrset, tn: XacStrset) -> bool {
    let h = (if symbolp(head(e)) { xac_unbang_str(head(e)) } else { "" });
    if (!xac_prune_def_name(e).is_none()) {
        xac_prune_def_obl_p(e, pa)
    } else if ((h == "lambda") || (h == "fn")) {
        xac_prune_lambda_obl_p(e, pa)
    } else if ((h == "let") || (h == "let*") || (h == "letrec") || (h == "letrec*")) {
        (pairp(tail(e)) && (!(al_truthy(&(xac_prune_binds_plain_p(head(tail(e)), pa))))))
    } else if (h == "bind") {
        (pairp(tail(e)) && (!(al_truthy(&(xac_prune_params_plain_p(head(tail(e)), pa))))))
    } else if ((h == "i64-vec") ||
        (h == "f64-vec") ||
        (h == "f32-vec") ||
        (h == "i32-vec") ||
        (h == "u8-vec")) {
        true
    } else if ((h == "vec") || (h == "vector")) {
        if pairp(tail(e)) {
            if pairp(tail(tail(e))) {
                if symbolp(head(tail(e))) {
                    al_or(
                        xac_known_prim_type_p(head(tail(e))),
                        || (
                            pa.contains_key(xac_sym_base_name(head(tail(e)))) ||
                            tn.contains_key(xac_sym_base_name(head(tail(e))))
                        )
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
    } else if (h == "or") {
        xac_prune_has_quoted_sym_p(tail(e))
    } else {
        None
    }
}

/// Does a list contain a quoted symbol element `'s`?
pub fn xac_prune_has_quoted_sym_p(xs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if (pairp(head(xs)) &&
        al_eq(head(head(xs)), sym("quote")) &&
        pairp(tail(head(xs))) &&
        symbolp(head(tail(head(xs))))) {
        true
    } else {
        xac_prune_has_quoted_sym_p(tail(xs))
    }
}

/// Walk every subform (lists, improper tails and vector literals) on an explicit stack, reporting whether any
/// carries a Wave-T12 annotation (xac-prune-node-obl-p).
pub fn xac_prune_walk_obl_p(stk: Vec<Val>, pa: XacStrset, tn: XacStrset) -> bool {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if pairp(e) {
            if al_truthy(&(xac_prune_node_obl_p(e, pa, tn))) {
                true
            } else {
                xac_prune_walk_obl_p(cons(head(e), cons(tail(e), rem)), pa, tn)
            }
        } else if vecp(e) {
            xac_prune_walk_obl_p(xac_push_vec_elems(e, al_wrap((e.len() - 1)), rem), pa, tn)
        } else {
            xac_prune_walk_obl_p(rem, pa, tn)
        }
    }
}

/// Per-def facts for the obligation fixpoint: (vec base-name mentioned-symbols self-obligated), where a def is
/// self-obligated when it or any subform carries an own obligation or annotation (xac-prune-walk-obl-p) or it
/// mentions an obligation-bearing declared type name `tn`.
pub fn xac_prune_def_infos(defs: Vec<Val>, pa: XacStrset, tn: XacStrset, acc: Vec<Val>) -> Vec<Val> {
    if defs.is_none() {
        acc
    } else {
        let f = head(defs);
        let syms = map_keys(xac_prune_scan_syms(vec![f], HashMap::new()));
        let self_ = al_or(xac_prune_walk_obl_p(vec![f], pa, tn), || xac_prune_any_tname_p(syms, tn));
        xac_prune_def_infos(tail(defs), pa, tn, cons(vec![xac_prune_def_name(f), syms, self_], acc))
    }
}

/// One propagation pass: add each def that is self-obligated or mentions an obligated name. Returns (changed . set).
pub fn xac_prune_obl_pass(infos: Vec<Val>, obl: XacStrset, changed: bool) -> (bool, XacStrset) {
    if infos.is_none() {
        cons(changed, obl)
    } else {
        let inf = head(infos);
        let nm = al_at(inf, 0);
        if ((!obl.contains_key(nm)) &&
            (al_truthy(&(al_at(inf, 2))) || al_truthy(&(xac_prune_any_in_p(al_at(inf, 1), obl))))) {
            xac_prune_obl_pass(tail(infos), map_put(obl, nm, true), true)
        } else {
            xac_prune_obl_pass(tail(infos), obl, changed)
        }
    }
}

/// Iterate xac-prune-obl-pass to its fixpoint.
pub fn xac_prune_obl_fix(infos: Vec<Val>, obl: XacStrset) -> XacStrset {
    let r = xac_prune_obl_pass(infos, obl, None);
    if al_truthy(&(head(r))) {
        xac_prune_obl_fix(infos, tail(r))
    } else {
        tail(r)
    }
}

/// Base names of every def that carries, or reaches by mention, a contract or a derived Wave-T12 obligation.
pub fn xac_prune_obligated_names(forms: Vec<Val>) -> XacStrset {
    let td = xac_prune_tdecls(forms, cons(HashMap::new(), HashMap::new()));
    let pa = xac_prune_pa_fix(head(td), tail(td), HashMap::new());
    let tn = xac_prune_obl_tnames(map_keys(head(td)), pa, tail(td));
    xac_prune_obl_fix(xac_prune_def_infos(xac_prune_all_defs(forms, None), pa, tn, None), HashMap::new())
}

/// Is an alias body a refinement `(base binder pred)` over a scalar base or a refined alias in `ra` (with a
/// comparison/logical predicate head), or a plain rename of a refined alias?
pub fn xac_refined_alias_body_p(b: Val, ra: XacStrset) -> bool {
    if symbolp(b) {
        ra.contains_key(xac_sym_base_name(b))
    } else if (pairp(b) &&
        (xac_proper_list_len_loop(b, 0) == 3) &&
        symbolp(head(b)) &&
        symbolp(head(tail(b)))) {
        let h = xac_unbang_str(head(b));
        if ((h == "i64") ||
                (h == "int") ||
                (h == "integer") ||
                (h == "fixnum") ||
                (h == "num") ||
                (h == "number") ||
                (h == "f64") ||
                (h == "float") ||
                ra.contains_key(xac_sym_base_name(head(b)))) {
            xac_ret_pred_head_p(nth(2, b))
        } else {
            None
        }
    } else {
        None
    }
}

/// One pass of the refined-alias fixpoint over the unique aliases outside `others`. Returns (changed . ra).
pub fn xac_ra_pass(names: Vec<String>, al: HashMap<String, Val>, others: XacStrset, ra: XacStrset, changed: bool) -> (bool, XacStrset) {
    if names.is_none() {
        cons(changed, ra)
    } else if ((!ra.contains_key(head(names))) &&
        (!others.contains_key(head(names))) &&
        al_truthy(&(xac_refined_alias_body_p(al.get(head(names)), ra)))) {
        xac_ra_pass(tail(names), al, others, map_put(ra, head(names), true), true)
    } else {
        xac_ra_pass(tail(names), al, others, ra, changed)
    }
}

/// Iterate xac-ra-pass to its fixpoint.
pub fn xac_ra_fix(al: HashMap<String, Val>, others: XacStrset, ra: XacStrset) -> XacStrset {
    let r = xac_ra_pass(map_keys(al), al, others, ra, None);
    if al_truthy(&(head(r))) {
        xac_ra_fix(al, others, tail(r))
    } else {
        tail(r)
    }
}

/// Base names of the uniquely declared refined type aliases of a program (`(type Port (i64 p (>= p 1)))`,
/// chains of them, and renames of them), whose uses synthesize contracts the verifiers report as specs.
pub fn xac_refined_alias_names(forms: Val) -> XacStrset {
    let td = xac_prune_tdecls(forms, cons(HashMap::new(), HashMap::new()));
    xac_ra_fix(head(td), tail(td), HashMap::new())
}

/// Does some `(name type)` parameter of a def use a refined alias in `ra` as its type?
pub fn xac_params_alias_p(ps: Val, ra: XacStrset) -> bool {
    if (!pairp(ps)) {
        None
    } else if (pairp(head(ps)) &&
        pairp(tail(head(ps))) &&
        symbolp(head(tail(head(ps)))) &&
        ra.contains_key(xac_sym_base_name(head(tail(head(ps)))))) {
        true
    } else {
        xac_params_alias_p(tail(ps), ra)
    }
}

/// Does def `f` declare a refined alias (`ra`) as its return type or, when `params` is set, as a parameter
/// type? The counters add such defs so a verifier that silently drops their synthesized contract is caught.
pub fn xac_def_alias_refined_p(f: Val, ra: XacStrset, params: bool) -> bool {
    if (!xac_prune_def_name(f).is_none()) {
        {
            let after = tail(tail(tail(f)));
            al_or(
                if pairp(after) {
                    if al_truthy(&(xac_arrow_sym_p(head(after)))) {
                        (
                            pairp(tail(after)) &&
                            (symbolp(head(tail(after))) && ra.contains_key(xac_sym_base_name(head(tail(after)))))
                        )
                    } else {
                        None
                    }
                } else {
                    None
                },
                || (if al_truthy(&(params)) { xac_params_alias_p(nth(2, f), ra) } else { None })
            )
        }
    } else {
        None
    }
}

/// Is a top-level form a `(module NAME ...)` bundled from an imported library (a member of `libs`)?
pub fn xac_prune_lib_mod_p(f: Val, libs: XacStrset) -> bool {
    (
        pairp(f) &&
        (
            al_eq(head(f), sym("module")) &&
            (pairp(tail(f)) && (symbolp(head(tail(f))) && libs.contains_key(head(tail(f)).to_string())))
        )
    )
}

/// Is `f` prunable in its module: a contract-free def that, outside library modules, also carries no derived
/// obligation (its base name is not in the obligated-name set `obl`)?
/// Under both rules a def using a refined alias in its signature stays, like an inline refinement, so the
/// anti-skip counters (which count such defs) never exceed what the verifiers see.
pub fn xac_prune_cand_in_p(f: Val, lib: bool, obl: XacStrset, ra: XacStrset) -> bool {
    if al_truthy(&(xac_prune_candidate_p(f))) {
        if (!(al_truthy(&(xac_def_alias_refined_p(f, ra, true))))) {
            (if al_truthy(&(lib)) { lib } else { (!obl.contains_key(xac_prune_def_name(f))) })
        } else {
            None
        }
    } else {
        None
    }
}

/// Split top-level forms into (candidates . roots): candidates are the prunable defs directly inside
/// (module ...) forms (xac-prune-cand-in-p); roots are every other form (module export lists excluded).
pub fn xac_prune_split_loop(forms: Vec<Val>, libs: XacStrset, obl: XacStrset, ra: XacStrset, cands: Vec<Val>, roots: Vec<Val>) -> (Vec<Val>, Vec<Val>) {
    if forms.is_none() {
        cons(cands, roots)
    } else {
        let f = head(forms);
        if (pairp(f) && al_eq(head(f), sym("module")) && pairp(tail(f))) {
            let sub = xac_prune_split_body(tail(tail(f)), xac_prune_lib_mod_p(f, libs), obl, ra, cands, roots);
            xac_prune_split_loop(tail(forms), libs, obl, ra, head(sub), tail(sub))
        } else {
            xac_prune_split_loop(tail(forms), libs, obl, ra, cands, cons(f, roots))
        }
    }
}

/// Classify the forms of one module body for xac-prune-split-loop.
pub fn xac_prune_split_body(body: Val, lib: bool, obl: XacStrset, ra: XacStrset, cands: Vec<Val>, roots: Vec<Val>) -> (Vec<Val>, Vec<Val>) {
    if (!pairp(body)) {
        cons(cands, roots)
    } else if al_truthy(&(xac_prune_cand_in_p(head(body), lib, obl, ra))) {
        xac_prune_split_body(tail(body), lib, obl, ra, cons(head(body), cands), roots)
    } else if (pairp(head(body)) && al_eq(head(head(body)), sym("export"))) {
        xac_prune_split_body(tail(body), lib, obl, ra, cands, roots)
    } else {
        xac_prune_split_body(tail(body), lib, obl, ra, cands, cons(head(body), roots))
    }
}

/// One pass of the reachability fixpoint over indexed candidates: keep (and scan) every candidate whose base
/// name is referenced. Returns (changed kept-ids names).
pub fn xac_prune_pass(cands: Vec<Val>, idx: i64, kept_ids: HashMap<i64, bool>, names: XacStrset, changed: bool) -> Vec<Val> {
    if cands.is_none() {
        vec![changed, kept_ids, names]
    } else {
        let f = head(cands);
        let nm = xac_prune_def_name(f);
        if (kept_ids.contains_key(idx) || (!names.contains_key(nm))) {
            xac_prune_pass(tail(cands), al_wrap((idx + 1)), kept_ids, names, changed)
        } else {
            xac_prune_pass(tail(cands), al_wrap((idx + 1)), map_put(kept_ids, idx, true), xac_prune_scan_syms(vec![f], names), true)
        }
    }
}

/// Iterate xac-prune-pass to a fixpoint; returns the final referenced-name set (kept candidates are exactly
/// those whose base name it contains).
pub fn xac_prune_fix(cands: Vec<Val>, kept_ids: HashMap<i64, bool>, names: XacStrset) -> XacStrset {
    let r = xac_prune_pass(cands, 0, kept_ids, names, None);
    if al_truthy(&(al_at(r, 0))) {
        xac_prune_fix(cands, al_at(r, 1), al_at(r, 2))
    } else {
        al_at(r, 2)
    }
}

/// Base names of all candidates (kept or not) for export-list filtering.
pub fn xac_prune_cand_names(cands: Vec<Val>, acc: XacStrset) -> XacStrset {
    if cands.is_none() {
        acc
    } else {
        xac_prune_cand_names(tail(cands), map_put(acc, xac_prune_def_name(head(cands)), true))
    }
}

/// Drop exported names that only refer to pruned defs.
pub fn xac_prune_export_syms(xs: Val, dropped: XacStrset, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(xs)) {
        reverse(acc)
    } else if (symbolp(head(xs)) && dropped.contains_key(xac_sym_base_name(head(xs)))) {
        xac_prune_export_syms(tail(xs), dropped, acc)
    } else {
        xac_prune_export_syms(tail(xs), dropped, cons(head(xs), acc))
    }
}

/// Rewrite one module body, dropping pruned candidate defs and their export entries.
pub fn xac_prune_body(body: Val, lib: bool, obl: XacStrset, ra: XacStrset, kept: XacStrset, dropped: XacStrset, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(body)) {
        reverse(acc)
    } else if (al_truthy(&(xac_prune_cand_in_p(head(body), lib, obl, ra))) &&
        (!kept.contains_key(xac_prune_def_name(head(body))))) {
        xac_prune_body(tail(body), lib, obl, ra, kept, dropped, acc)
    } else if (pairp(head(body)) && al_eq(head(head(body)), sym("export"))) {
        xac_prune_body(tail(body), lib, obl, ra, kept, dropped, cons(cons(sym("export"), xac_prune_export_syms(tail(head(body)), dropped, None)), acc))
    } else {
        xac_prune_body(tail(body), lib, obl, ra, kept, dropped, cons(head(body), acc))
    }
}

/// Rewrite top-level forms with every module body pruned.
pub fn xac_prune_forms_loop(forms: Vec<Val>, libs: XacStrset, obl: XacStrset, ra: XacStrset, kept: XacStrset, dropped: XacStrset, acc: Vec<Val>) -> Vec<Val> {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        xac_prune_forms_loop(tail(forms), libs, obl, ra, kept, dropped, cons(
            if (pairp(f) && al_eq(head(f), sym("module")) && pairp(tail(f))) {
                cons(
                    sym("module"),
                    cons(
                        head(tail(f)),
                        xac_prune_body(tail(tail(f)), xac_prune_lib_mod_p(f, libs), obl, ra, kept, dropped, None)
                    )
                )
            } else {
                f
            },
            acc
        ))
    }
}

/// Names of pruned (unreachable) candidates that no kept candidate shares a base name with.
pub fn xac_prune_dropped(names: Vec<String>, kept: XacStrset, acc: XacStrset) -> XacStrset {
    if names.is_none() {
        acc
    } else if kept.contains_key(head(names)) {
        xac_prune_dropped(tail(names), kept, acc)
    } else {
        xac_prune_dropped(tail(names), kept, map_put(acc, head(names), true))
    }
}

/// Prune a parsed program whose library modules are `libs`: returns (cons pruned-forms dropped-count).
pub fn xac_prune_verify_forms(forms: Vec<Val>, libs: XacStrset) -> (Vec<Val>, i64) {
    let obl = xac_prune_obligated_names(forms);
    let ra = xac_refined_alias_names(forms);
    let sp = xac_prune_split_loop(forms, libs, obl, ra, None, None);
    let cands = head(sp);
    let names0 = xac_prune_scan_syms(tail(sp), HashMap::new());
    let kept = xac_prune_fix(cands, HashMap::new(), names0);
    let dropped = xac_prune_dropped(map_keys(xac_prune_cand_names(cands, HashMap::new())), kept, HashMap::new());
    if map_keys(dropped).is_none() {
        cons(forms, 0)
    } else {
        cons(xac_prune_forms_loop(forms, libs, obl, ra, kept, dropped, None), map_keys(dropped).len())
    }
}

/// Library module names: declared in the bundle, imported by some bundled form, and not declared in the entry.
pub fn xac_prune_lib_filter(mods: Vec<String>, entry_mods: XacStrset, imported: XacStrset, acc: XacStrset) -> XacStrset {
    if mods.is_none() {
        acc
    } else if (imported.contains_key(head(mods)) && (!entry_mods.contains_key(head(mods)))) {
        xac_prune_lib_filter(tail(mods), entry_mods, imported, map_put(acc, head(mods), true))
    } else {
        xac_prune_lib_filter(tail(mods), entry_mods, imported, acc)
    }
}

/// Set of the strings in a list.
pub fn xac_prune_str_set(xs: Vec<String>, acc: XacStrset) -> XacStrset {
    if xs.is_none() {
        acc
    } else {
        xac_prune_str_set(tail(xs), map_put(acc, head(xs), true))
    }
}

/// The exact text the bundler appends for an entry file `raw`: a shebang line blanked to a newline and a
/// final newline added when missing (mirrors xac-concat-pair-contents-loop).
pub fn xac_prune_entry_part(raw: String) -> String {
    let n = raw.len();
    let sb = xac_skip_shebang(raw, n);
    let txt = if (sb > 0) {
        concat("\n", (&raw[sb..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        raw
    };
    let tn = txt.len();
    if ((tn > 0) && (al_at(txt, al_wrap((tn - 1))) == 10)) {
        txt
    } else {
        concat(txt, "\n")
    }
}

/// Library module names from the bundle text and the entry part it ends with: declared in the bundle,
/// imported by some bundled form, and not declared by the entry part. Empty when either side fails to parse.
pub fn xac_prune_lib_mods_text(btxt: String, part: String) -> XacStrset {
    let er = xac_parse_lisp(part);
    let br = xac_parse_lisp(btxt);
    let es = (if al_truthy(&(head(er))) { xac_scan_ast_mods_imports(tail(er)) } else { cons(None, None) });
    let bs = (if al_truthy(&(head(br))) { xac_scan_ast_mods_imports(tail(br)) } else { cons(None, None) });
    if (al_truthy(&(head(es))) && al_truthy(&(head(bs)))) {
        xac_prune_lib_filter(map_keys(al_at(tail(bs), 0)), al_at(tail(es), 0), xac_prune_str_set(al_at(tail(bs), 1), HashMap::new()), HashMap::new())
    } else {
        HashMap::new()
    }
}

/// Names of the modules a bundled verification input took from imported library files. `bundle` is the
/// private staged bundle and `entry-raw` the entry source the bundler held in memory when it wrote that
/// bundle (slot 3 of its record), so no re-read of the entry file is involved. A bundle that does not end
/// with the entry part, an unreadable bundle, or a parse failure yields the empty set (no module is treated
/// as a library; every module gets the obligation-aware rule).
// !caps: (!fs-ro !try)
pub fn xac_prune_lib_mods(bundle: String, entry_raw: Val) -> XacStrset {
    let rb = xa_try(
        (|| {
            read_file(bundle)
        })
    );
    if (al_eq(al_at(rb, 0), sym("ok")) && stringp(al_at(rb, 1)) && stringp(entry_raw)) {
        let btxt = al_at(rb, 1);
        let part = xac_prune_entry_part(entry_raw);
        let lb = btxt.len();
        let lp = part.len();
        if ((lb >= lp) &&
            ((&btxt[al_wrap((lb - lp))..lb] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == part)) {
            xac_prune_lib_mods_text(btxt, part)
        } else {
            HashMap::new()
        }
    } else {
        HashMap::new()
    }
}

/// Library module names for a verify run: empty for a self-contained entry (no bundle record), otherwise
/// xac-prune-lib-mods over the staged bundle and the bundler's in-memory entry text.
// !caps: (!fs-ro !try)
pub fn xac_verify_lib_mods(bundle: String, bpair: Val) -> XacStrset {
    if (pairp(bpair) && vecp(head(bpair)) && (head(bpair).len() >= 4)) {
        xac_prune_lib_mods(bundle, al_at(head(bpair), 3))
    } else {
        HashMap::new()
    }
}

/// Write the pruned extractor input next to `src` (or return `src` unchanged when nothing is pruned), with
/// `libs` the library module names (xac-prune-lib-mods), failing closed unless the pruned program
/// round-trips through the reader.
// !caps: !fs
pub fn xac_prune_verify_file(src: String, libs: XacStrset, dir: String, tag: String) -> XacResult<Val> {
    xac_let_ok_with(
        e(cons(None, concat("parse error in ", src, ": ", e))),
        forms(xac_parse_lisp(read_file(src)))(),
        {
            let pr = xac_prune_verify_forms(forms, libs);
            if (tail(pr) == 0) {
                cons(true, src)
            } else {
                let text = format_program(head(pr));
                let dest = xac_path_join(dir, concat(tag, "_pruned.aln"));
                xac_let_ok(
                    roundtrip(xac_parse_lisp(text))(),
                    if (roundtrip == head(pr)) {
                        {
                            write_file(dest, text);
                            cons(true, dest)
                        }
                    } else {
                        cons(None, "pruned verification source changed a kept form")
                    }
                )
            }
        }
    )
}

/// Strip top-level proof law declarations into a verified round-trippable runtime source file for pure compilation.
// !caps: !fs
pub fn xac_verify_runtime_source(source: String, dir: String) -> XacResult<Val> {
    xac_let_ok_with(
        e(cons(None, concat("parse error in ", source, ": ", e))),
        forms(xac_parse_lisp(read_file(source)))(),
        xac_let_ok(
            (projected(xac_verify_project_forms(forms, None, 0, HashMap::new())))(),
            {
                let laws = tail(projected);
                if (laws == 0) {
                    cons(true, cons(source, laws))
                } else {
                    let runtime_src = xac_path_join(dir, "runtime.aln");
                    let runtime_forms = head(projected);
                    let runtime_text = format_program(runtime_forms);
                    xac_let_ok(
                        roundtrip(xac_parse_lisp(runtime_text))(),
                        if (roundtrip == runtime_forms) {
                            {
                                write_file(runtime_src, runtime_text);
                                cons(true, cons(runtime_src, laws))
                            }
                        } else {
                            cons(None, "runtime source projection changed an executable form")
                        }
                    )
                }
            }
        )
    )
}

/// Count functions with any contract/refinement and top-level law declarations across a parsed program.
pub fn xac_count_native_loop(forms: Vec<Val>, s_acc: i64, l_acc: i64, cur_mod: Val, base_tmap: XacStrintmap, tmap: XacStrintmap, mexps: XacOpts, mtyps: XacModtypemap, ra: XacStrset) -> (i64, i64) {
    if forms.is_none() {
        cons(s_acc, l_acc)
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (pairp(f) &&
            al_eq(head(f), sym("module")) &&
            pairp(tail(f)) &&
            symbolp(head(tail(f))) &&
            pairp(tail(tail(f)))) {
            let mname = string_downcase(head(tail(f)).to_string());
            let mt = mtyps.get(mname);
            let mod_t0 = if mt.is_none() {
                base_tmap
            } else {
                xac_bind_imported_tkeys(map_keys(mt), mname, None, true, base_tmap)
            };
            let mod_t = xac_resolve_imp_tmap_loop(tail(tail(f)), mname, mod_t0, mexps, mtyps);
            let sub = xac_count_native_loop(tail(tail(f)), 0, 0, mname, mod_t, mod_t, mexps, mtyps, ra);
            xac_count_native_loop(rem, (s_acc + head(sub)), (l_acc + tail(sub)), cur_mod, base_tmap, tmap, mexps, mtyps, ra)
        } else if (pairp(f) && al_eq(head(f), sym("import"))) {
            let nt = xac_apply_imp_types(f, cur_mod, tmap, mexps, mtyps);
            xac_count_native_loop(rem, s_acc, l_acc, cur_mod, base_tmap, nt, mexps, mtyps, ra)
        } else if al_truthy(&(xac_is_law_form_p(f))) {
            xac_count_native_loop(rem, s_acc, (l_acc + 1), cur_mod, base_tmap, tmap, mexps, mtyps, ra)
        } else if al_truthy(&(xac_is_impl_form_p(f))) {
            let sub = xac_count_native_loop(xac_impl_clauses(f), 0, 0, cur_mod, base_tmap, tmap, mexps, mtyps, ra);
            xac_count_native_loop(rem, (s_acc + head(sub)), (l_acc + tail(sub)), cur_mod, base_tmap, tmap, mexps, mtyps, ra)
        } else if al_truthy(&(xac_is_trait_form_p(f))) {
            let sub = xac_count_native_loop(xac_trait_clauses(f), 0, 0, cur_mod, base_tmap, tmap, mexps, mtyps, ra);
            xac_count_native_loop(rem, (s_acc + head(sub)), (l_acc + tail(sub)), cur_mod, base_tmap, tmap, mexps, mtyps, ra)
        } else {
            xac_count_native_loop(rem, if (al_truthy(&(xac_defun_has_any_contract_with(f, tmap))) ||
                    al_truthy(&(xac_def_alias_refined_p(f, ra, true)))) {
                (s_acc + 1)
            } else {
                s_acc
            }, l_acc, cur_mod, base_tmap, tmap, mexps, mtyps, ra)
        }
    }
}

/// Parse a source file and count declared specs and laws for --verify-native completeness checks.
// !caps: !fs-ro
pub fn xac_count_native_specs_and_laws_file(path: String) -> XacResult<Val> {
    xac_let_ok_with(
        e(cons(None, concat("parse error in ", path, ": ", e))),
        forms(xac_parse_lisp(read_file(path)))(),
        {
            let st = xac_collect_mod_tdecls_state(forms, None, HashMap::new(), HashMap::new());
            let base_t = head(st);
            let mtyps = tail(st);
            let top_t = xac_resolve_imp_tmap_loop(forms, None, base_t, HashMap::new(), mtyps);
            cons(
                true,
                xac_count_native_loop(forms, 0, 0, None, base_t, top_t, HashMap::new(), mtyps, xac_refined_alias_names(forms))
            )
        }
    )
}

/// Advance past consecutive ASCII decimal digits starting at index i.
pub fn xac_scan_digits_end(s: String, i: i64, n: i64) -> i64 {
    if ((i < n) && (al_at(s, i) >= 48) && (al_at(s, i) <= 57)) {
        xac_scan_digits_end(s, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// Find the first whitespace-delimited key=<uint> metric in tool output.
pub fn xac_extract_stat_uint_loop(text: String, key: String, klen: i64, start: i64) -> Val {
    let hit = xac_str_find_from(text, key, start);
    if (hit < 0) {
        None
    } else {
        let ok_bnd = (if (hit == 0) { true } else { xac_ws_byte_p(al_at(text, al_wrap((hit - 1)))) });
        let dstart = al_wrap((hit + klen));
        if al_truthy(&(ok_bnd)) {
            let dend = xac_scan_digits_end(text, dstart, text.len());
            let num_s = (&text[dstart..dend] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            if ((dend > dstart) && ((dend == text.len()) || al_truthy(&(xac_ws_byte_p(al_at(text, dend)))))) {
                xac_parse_uint(num_s)
            } else {
                xac_extract_stat_uint_loop(text, key, klen, dstart)
            }
        } else {
            xac_extract_stat_uint_loop(text, key, klen, dstart)
        }
    }
}

/// Extract the first unsigned integer metric matching key from verifier or optimizer stats output.
pub fn xac_extract_stat_uint(text: String, key: String) -> Val {
    xac_extract_stat_uint_loop(text, key, key.len(), 0)
}

/// Scan tool output for the last whitespace-delimited key=<uint> metric to resist forged earlier lines.
pub fn xac_extract_stat_uint_last_loop(text: String, key: String, klen: i64, start: i64, last_v: Val) -> Val {
    let hit = xac_str_find_from(text, key, start);
    if (hit < 0) {
        last_v
    } else {
        let ok_bnd = (if (hit == 0) { true } else { xac_ws_byte_p(al_at(text, al_wrap((hit - 1)))) });
        let dstart = al_wrap((hit + klen));
        if al_truthy(&(ok_bnd)) {
            let dend = xac_scan_digits_end(text, dstart, text.len());
            let num_s = (&text[dstart..dend] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let v = if ((dend > dstart) && ((dend == text.len()) || al_truthy(&(xac_ws_byte_p(al_at(text, dend)))))) {
                xac_parse_uint(num_s)
            } else {
                None
            };
            xac_extract_stat_uint_last_loop(text, key, klen, (if v.is_none() { dstart } else { dend }), (if v.is_none() { last_v } else { v }))
        } else {
            xac_extract_stat_uint_last_loop(text, key, klen, dstart, last_v)
        }
    }
}

/// Extract the final unsigned integer metric matching key from verifier or optimizer stats output.
pub fn xac_extract_stat_uint_last(text: String, key: String) -> Val {
    xac_extract_stat_uint_last_loop(text, key, key.len(), 0, None)
}

/// Return the first existing regular file path from a candidate list.
// !caps: (!fs-ro !try)
pub fn xac_probe_regular(paths: XacStrlist) -> Val {
    if paths.is_none() {
        None
    } else if al_truthy(&(xac_regular_file_p(head(paths)))) {
        head(paths)
    } else {
        xac_probe_regular(tail(paths))
    }
}

/// Locate bench/verify/alien_opt_rules.lean relative to the running binary for --verify --opt certification.
// !caps: (!fs-ro !exec !try)
pub fn xac_resolve_opt_rules_lean(self_dir: String) -> Val {
    let d = xac_real_self_dir(self_dir);
    if al_truthy(&(xac_abs_path_p(d))) {
        xac_probe_regular(vec![
            xac_path_join(d, "../bench/verify/alien_opt_rules.lean"),
            xac_path_join(d, "bench/verify/alien_opt_rules.lean")
        ])
    } else {
        None
    }
}

/// Check whether a list of strings contains an exact match for needle.
pub fn xac_str_list_contains_p(xs: XacStrlist, needle: String) -> bool {
    xac_list_contains_p(xs, needle)
}

/// Check whether string s ends with suffix suf.
pub fn xac_str_ends_with_p(s: String, suf: String) -> bool {
    let slen = s.len();
    let suflen = suf.len();
    (
        (slen >= suflen) &&
        ((&s[al_wrap((slen - suflen))..slen] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == suf)
    )
}

/// Check whether string s starts with prefix pfx.
pub fn xac_str_starts_with_p(s: String, pfx: String) -> bool {
    let slen = s.len();
    let plen = pfx.len();
    (
        (slen >= plen) &&
        ((&s[0..plen] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == pfx)
    )
}

/// Tail-recursively count elements of a list matching a pure predicate.
pub fn xac_list_count_p<A>(xs: Vec<A>, pred: impl Fn(A) -> bool, acc: i64) -> i64 {
    if xs.is_none() {
        acc
    } else {
        xac_list_count_p(tail(xs), pred, (if al_truthy(&(pred(head(xs)))) { (acc + 1) } else { acc }))
    }
}

/// Count optimizer soundness theorems matching the opt_*_sound naming convention.
pub fn xac_count_opt_sound_thms(thm_names: XacStrlist, acc: i64) -> i64 {
    xac_list_count_p(thm_names, (|nm| {
        if al_truthy(&(xac_str_starts_with_p(nm, "opt_"))) {
            xac_str_ends_with_p(nm, "_sound")
        } else {
            None
        }
    }), acc)
}

/// Run alien-opt with --emit-lean-proof for --verify --opt, asserting rewritten == verified and disallowing --opt-laws.
// !caps: (!io !fs !exec !try)
pub fn xac_run_opt_for_verify(opts: XacOpts, self_dir: String, src_path: String) -> XacResult<Val> {
    if (!opts.get("opt-laws").is_none()) {
        cons(
            None,
            "--verify --opt does not allow --opt-laws (custom uncertified rewrite laws cannot be kernel-certified)"
        )
    } else {
        xac_let_ok(
            (opt_bin(xac_resolve_opt_bin(opts, self_dir)))(tmp_dir(xac_mktemp_dir("xa_cli_opt"))),
            {
                let tmp_opt = xac_path_join(tmp_dir, "opt.aln");
                let tmp_cert = xac_path_join(tmp_dir, "opt_cert.lean");
                let want_stats = opts.get("opt-stats");
                let cmd = vec![opt_bin, "--file", src_path, "--out", tmp_opt, "--emit-lean-proof", tmp_cert, "--stats"];
                let ex = sys_exec(cmd, "");
                let rc = nth(0, ex);
                let out = nth(1, ex);
                let err = nth(2, ex);
                if ((!(rc == 0)) ||
                    (!al_truthy(&(xac_regular_file_p(tmp_opt)))) ||
                    (!al_truthy(&(xac_regular_file_p(tmp_cert))))) {
                    xac_rm_temp_dir(tmp_dir);
                    if opts.get("json").is_none() {
                        xac_forward_io(out, err);
                    }
                    cons(
                        None,
                        if al_truthy(&(opts.get("json"))) {
                            xac_pick_err_msg(out, err, "alien-opt proof-carrying optimization failed")
                        } else {
                            "alien-opt proof-carrying optimization failed"
                        }
                    )
                } else {
                    let combined = concat(out, "\n", err);
                    let rw = xac_extract_stat_uint(combined, "rewritten=");
                    let vf = xac_extract_stat_uint(combined, "verified=");
                    if (rw.is_none() || vf.is_none() || (!(rw == vf))) {
                        xac_safe_unlink(tmp_opt);
                        xac_safe_unlink(tmp_cert);
                        xac_rm_temp_dir(tmp_dir);
                        cons(
                            None,
                            concat("alien-opt rewrite verification failed (rewritten=", (if rw.is_none() { "missing" } else { rw.to_string() }), ", verified=", (if vf.is_none() { "missing" } else { vf.to_string() }), ")")
                        )
                    } else {
                        if (al_truthy(&(want_stats)) && opts.get("json").is_none()) {
                            xac_write_stdout(out);
                            xac_write_stderr(err);
                        }
                        cons(true, vec![cons(tmp_dir, tmp_opt), rw])
                    }
                }
            }
        )
    }
}

/// Lex Lean 4 source (handling comments, raw/interpolated strings, and guillemets) to collect public theorems, namespace, and forbidden tokens.
pub fn xac_lean_scan_loop(s: String, i: i64, n: i64, thm: i64, thm_names: XacStrlist, forb: XacStrlist, mod_name: String, expect: i64, istk: Vec<i64>) -> Vec<Val> {
    if (i >= n) {
        vec![
            thm,
            reverse(thm_names),
            reverse(forb),
            (if (mod_name.len() == 0) { "AlienExtracted" } else { mod_name })
        ]
    } else {
        let c = al_at(s, i);
        if ((c == 45) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 45)) {
            xac_lean_scan_loop(s, xac_lean_skip_line_comment(s, al_wrap((i + 2)), n), n, thm, thm_names, forb, mod_name, expect, istk)
        } else if ((c == 47) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 45)) {
            xac_lean_scan_loop(s, xac_lean_skip_block_comment(s, al_wrap((i + 2)), n, 1), n, thm, thm_names, forb, mod_name, expect, istk)
        } else if ((c == 194) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 171)) {
            xac_lean_scan_loop(s, al_wrap((i + 2)), n, thm, thm_names, forb, mod_name, expect, istk)
        } else if ((c == 194) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 187)) {
            xac_lean_scan_loop(s, al_wrap((i + 2)), n, thm, thm_names, forb, mod_name, 0, istk)
        } else if ((c == 123) && (!istk.is_none())) {
            xac_lean_scan_loop(s, al_wrap((i + 1)), n, thm, thm_names, forb, mod_name, 0, cons(al_wrap((head(istk) + 1)), tail(istk)))
        } else if ((c == 125) && (!istk.is_none())) {
            if (head(istk) == 0) {
                let ir = xac_lean_skip_interp_str(s, al_wrap((i + 1)), n);
                if al_truthy(&(head(ir))) {
                    xac_lean_scan_loop(s, tail(ir), n, thm, thm_names, forb, mod_name, 0, istk)
                } else {
                    xac_lean_scan_loop(s, tail(ir), n, thm, thm_names, forb, mod_name, 0, tail(istk))
                }
            } else {
                xac_lean_scan_loop(s, al_wrap((i + 1)), n, thm, thm_names, forb, mod_name, 0, cons(al_wrap((head(istk) - 1)), tail(istk)))
            }
        } else if ((c == 33) &&
            (al_wrap((i + 1)) < n) &&
            (al_at(s, al_wrap((i + 1))) == 34) &&
            (i > 0) &&
            al_truthy(&(xac_lean_ident_char_p(al_at(s, al_wrap((i - 1))))))) {
            let ir = xac_lean_skip_interp_str(s, al_wrap((i + 2)), n);
            if al_truthy(&(head(ir))) {
                xac_lean_scan_loop(s, tail(ir), n, thm, thm_names, forb, mod_name, 0, cons(0, istk))
            } else {
                xac_lean_scan_loop(s, tail(ir), n, thm, thm_names, forb, mod_name, 0, istk)
            }
        } else if ((c == 114) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 35)) {
            let hr = xac_lean_count_hashes(s, al_wrap((i + 1)), n, 0);
            let hashes = head(hr);
            let qpos = tail(hr);
            if ((hashes > 0) && (qpos < n) && (al_at(s, qpos) == 34)) {
                xac_lean_scan_loop(s, xac_lean_skip_raw_str(s, al_wrap((qpos + 1)), n, hashes), n, thm, thm_names, forb, mod_name, 0, istk)
            } else {
                let end = xac_lean_scan_ident_end(s, al_wrap((i + 1)), n);
                let tok = (&s[i..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let nforb = (if al_truthy(&(xac_lean_forbidden_tok_p(tok))) { cons(tok, forb) } else { forb });
                if (expect == 1) {
                    xac_lean_scan_loop(s, end, n, (thm + 1), cons(tok, thm_names), nforb, mod_name, 0, istk)
                } else if (expect == 2) {
                    let mn = (if (mod_name.len() == 0) { tok } else { mod_name });
                    xac_lean_scan_loop(s, end, n, thm, thm_names, nforb, mn, 0, istk)
                } else {
                    xac_lean_scan_loop(s, end, n, thm, thm_names, nforb, mod_name, 0, istk)
                }
            }
        } else if (c == 34) {
            xac_lean_scan_loop(s, xac_lean_skip_str(s, al_wrap((i + 1)), n), n, thm, thm_names, forb, mod_name, 0, istk)
        } else if (c == 39) {
            xac_lean_scan_loop(s, xac_lean_skip_char(s, al_wrap((i + 1)), n), n, thm, thm_names, forb, mod_name, 0, istk)
        } else if al_truthy(&(xac_lean_ident_start_p(c))) {
            let end = xac_lean_scan_ident_end(s, al_wrap((i + 1)), n);
            let tok = (&s[i..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let nforb = (if al_truthy(&(xac_lean_forbidden_tok_p(tok))) { cons(tok, forb) } else { forb });
            if (expect == 1) {
                xac_lean_scan_loop(s, end, n, (thm + 1), cons(tok, thm_names), nforb, mod_name, 0, istk)
            } else if (expect == 2) {
                let mn = (if (mod_name.len() == 0) { tok } else { mod_name });
                xac_lean_scan_loop(s, end, n, thm, thm_names, nforb, mn, 0, istk)
            } else if (tok == "private") {
                xac_lean_scan_loop(s, end, n, thm, thm_names, nforb, mod_name, 3, istk)
            } else if (tok == "theorem") {
                xac_lean_scan_loop(s, end, n, thm, thm_names, nforb, mod_name, (if (expect == 3) { 0 } else { 1 }), istk)
            } else if (tok == "namespace") {
                xac_lean_scan_loop(s, end, n, thm, thm_names, nforb, mod_name, 2, istk)
            } else {
                xac_lean_scan_loop(s, end, n, thm, thm_names, nforb, mod_name, 0, istk)
            }
        } else if al_truthy(&(xac_ws_byte_p(c))) {
            xac_lean_scan_loop(s, al_wrap((i + 1)), n, thm, thm_names, forb, mod_name, expect, istk)
        } else {
            xac_lean_scan_loop(s, al_wrap((i + 1)), n, thm, thm_names, forb, mod_name, 0, istk)
        }
    }
}

/// A `<fn>_spec` theorem name: the extracted proof of a declared user contract. Such a theorem is never a
/// synthetic helper, whatever namespace its function lives in.
pub fn xac_spec_suffix_p(tname: String) -> bool {
    (if (tname.len() >= 6) { xac_str_ends_with_p(tname, "_spec") } else { None })
}

/// Identify built-in extracted Lean 4 prelude helper theorems, and the synthetic Wave-T9C `__xat_*`
/// monomorphized trait helpers, excluded from user theorem counts. A `*_spec` theorem is excluded from that
/// exclusion: `__xat_impl_<trait>_<ty>_<method>_spec` proves a contract the user declared on a trait impl
/// method, so dropping it would let the proof-count gate pass a program whose contract was never proved.
pub fn xac_prelude_thm_p(tname: String) -> bool {
    if (tname == "aTruth_aBool") {
        true
    } else {
        if (tname == "aTruth_if_true_nil") {
            true
        } else {
            al_or(
                xac_str_starts_with_p(tname, "__xal_vlen_"),
                || al_or(
                    if al_truthy(&(xac_str_starts_with_p(tname, "__xat_"))) {
                        (!al_truthy(&(xac_spec_suffix_p(tname))))
                    } else {
                        None
                    },
                    || if (tname == "aMapGetList_remove_ne") {
                        true
                    } else {
                        if (tname == "aMapGetOrList_remove_ne") {
                            true
                        } else {
                            if (tname == "aMapAnyDataTagCmp_sym") {
                                true
                            } else {
                                if (tname == "aMapAnyDataTagCmp_str") {
                                    true
                                } else {
                                    if (tname == "aMapAnyDataTagCmp_nil") {
                                        true
                                    } else {
                                        if (tname == "aMapHasList_put_eq") {
                                            true
                                        } else {
                                            if (tname == "aMapHasList_put_ne") {
                                                true
                                            } else {
                                                if (tname == "aMapHasList_remove_eq") {
                                                    true
                                                } else {
                                                    if (tname == "aMapHasList_remove_ne") {
                                                        true
                                                    } else {
                                                        if (tname == "aI64VecLenTyped_set") {
                                                            true
                                                        } else {
                                                            if (tname == "aI32VecLenTyped_set") {
                                                                true
                                                            } else {
                                                                if (tname == "aU8VecLenTyped_set") {
                                                                    true
                                                                } else {
                                                                    if (tname == "aF32VecLenTyped_set") {
                                                                        true
                                                                    } else {
                                                                        if (tname == "aF32VecLenTyped_scale") {
                                                                            true
                                                                        } else {
                                                                            al_or(
                                                                                xac_str_starts_with_p(tname, "__xal_inv_"),
                                                                                || al_or(
                                                                                    xac_prelude_t18_a_p(tname),
                                                                                    || al_or(xac_prelude_t18_b_p(tname), || xac_prelude_t21c_p(tname))
                                                                                )
                                                                            )
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                )
            )
        }
    }
}

/// Identify the Wave-T21C Lean 4 prelude length lemmas of the vector append/push/sub/take/drop/tail builtins,
/// emitted into every extraction and so excluded from user theorem counts.
// local
fn xac_prelude_t21c_p(tname: String) -> bool {
    (
        (tname == "aVecAppend_vec_len") ||
        (
            (tname == "aVecAppend_i64_len") ||
            (
                (tname == "aVecAppend_i32_len") ||
                (
                    (tname == "aVecAppend_u8_len") ||
                    (
                        (tname == "aVecPush_vec_len") ||
                        (
                            (tname == "aVecPush_i64_len") ||
                            (
                                (tname == "aVecPush_i32_len") ||
                                (
                                    (tname == "aVecPush_u8_len") ||
                                    (
                                        (tname == "aVecSub_vec_len") ||
                                        (
                                            (tname == "aVecSub_i64_len") ||
                                            (
                                                (tname == "aVecAppendChecked_length") ||
                                                (
                                                    (tname == "aVecPushChecked_length") ||
                                                    (
                                                        (tname == "aVecPushIntChecked_length") ||
                                                        (
                                                            (tname == "aVecSubChecked_length") ||
                                                            (
                                                                (tname == "aVecTakeChecked_length") ||
                                                                ((tname == "aVecDropChecked_length") || (tname == "aVecTailChecked_length"))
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

/// Identify Wave-T18D Lean 4 prelude helper theorems (first half) excluded from user theorem counts.
// local
fn xac_prelude_t18_a_p(tname: String) -> bool {
    (
        (tname == "aAllElems_getElemOpt") ||
        (
            (tname == "aAllElems_mono") ||
            (
                (tname == "aAllElems_set") ||
                (
                    (tname == "aAllList_append") ||
                    (
                        (tname == "aAllList_car") ||
                        (
                            (tname == "aAllList_cdr") ||
                            (
                                (tname == "aAllList_cons") ||
                                (
                                    (tname == "aAllList_headOr") ||
                                    (
                                        (tname == "aAllList_mono") ||
                                        (
                                            (tname == "aAllList_nth") ||
                                            (
                                                (tname == "aAllList_nthNat") ||
                                                (
                                                    (tname == "aAllList_revAcc") ||
                                                    (
                                                        (tname == "aAllList_reverse") ||
                                                        (
                                                            (tname == "aAllMapPairs_getList") ||
                                                            (
                                                                (tname == "aAllMapPairs_getOrList") ||
                                                                (
                                                                    (tname == "aAllMapPairs_mono") ||
                                                                    (
                                                                        (tname == "aAllMapPairs_remove") ||
                                                                        (
                                                                            (tname == "aAllMapVals_del_isSym") ||
                                                                            (
                                                                                (tname == "aAllMapVals_del_str") ||
                                                                                (
                                                                                    (tname == "aAllMapVals_del_sym") ||
                                                                                    (
                                                                                        (tname == "aAllMapVals_getOr_isSym") ||
                                                                                        (
                                                                                            (tname == "aAllMapVals_getOr_str") ||
                                                                                            (
                                                                                                (tname == "aAllMapVals_getOr_sym") ||
                                                                                                (
                                                                                                    (tname == "aAllMapVals_get_isSym") ||
                                                                                                    (
                                                                                                        (tname == "aAllMapVals_get_str") ||
                                                                                                        (
                                                                                                            (tname == "aAllMapVals_get_sym") ||
                                                                                                            (
                                                                                                                (tname == "aAllMapVals_mono") ||
                                                                                                                (
                                                                                                                    (tname == "aAllMapVals_put_isSym") ||
                                                                                                                    (
                                                                                                                        (tname == "aAllMapVals_put_str") ||
                                                                                                                        (
                                                                                                                            (tname == "aAllMapVals_put_sym") ||
                                                                                                                            (
                                                                                                                                (tname == "aAllVec_getOr") ||
                                                                                                                                (
                                                                                                                                    (tname == "aAllVec_mono") ||
                                                                                                                                    ((tname == "aAllVec_ref") || ((tname == "aAllVec_set") || (tname == "aFix61Pred_in61")))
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

/// Identify Wave-T18D Lean 4 prelude helper theorems (second half) excluded from user theorem counts.
// local
fn xac_prelude_t18_b_p(tname: String) -> bool {
    (
        (tname == "aFix61Pred_noErr") ||
        (
            (tname == "aFix61Pred_unbox") ||
            (
                (tname == "aIntPred_noErr") ||
                (
                    (tname == "aIntPred_unbox") ||
                    (
                        (tname == "aIsMap_del_sym") ||
                        (
                            (tname == "aIsMap_put_sym") ||
                            (
                                (tname == "aKeyEq_sym_disjoint") ||
                                (
                                    (tname == "aKeyEq_sym_iff") ||
                                    (
                                        (tname == "aLenAcc_shift") ||
                                        (
                                            (tname == "aMapGetOrList_of_has") ||
                                            (
                                                (tname == "aMapGetOrList_of_not_has") ||
                                                (
                                                    (tname == "aMapGetOr_sym_of_has") ||
                                                    (
                                                        (tname == "aMapGetOr_sym_of_not_has") ||
                                                        (
                                                            (tname == "aMapGet_del_sym_ne") ||
                                                            (
                                                                (tname == "aMapGet_put_sym_ne") ||
                                                                (
                                                                    (tname == "aMapGet_put_sym_same") ||
                                                                    (
                                                                        (tname == "aMapHasB_del_sym_ne") ||
                                                                        (
                                                                            (tname == "aMapHasB_del_sym_same") ||
                                                                            (
                                                                                (tname == "aMapHasB_put_sym_ne") ||
                                                                                (
                                                                                    (tname == "aMapHasB_put_sym_same") ||
                                                                                    (
                                                                                        (tname == "aMapHasList_remove_imp") ||
                                                                                        (
                                                                                            (tname == "aMapHasList_remove_sym_self") ||
                                                                                            (
                                                                                                (tname == "aMapLenN_del_sym") ||
                                                                                                (
                                                                                                    (tname == "aMapLenN_put_sym") ||
                                                                                                    (
                                                                                                        (tname == "aMapNoDupList_remove") ||
                                                                                                        (
                                                                                                            (tname == "aMapNoDup_del_sym") ||
                                                                                                            (
                                                                                                                (tname == "aMapNoDup_put_sym") ||
                                                                                                                (
                                                                                                                    (tname == "aMapPutChecked_eq") ||
                                                                                                                    (
                                                                                                                        (tname == "aMapRemoveList_len_not_has") ||
                                                                                                                        (
                                                                                                                            (tname == "aMapRemoveList_len_sym_has") ||
                                                                                                                            (
                                                                                                                                (tname == "aStrPred_noErr") ||
                                                                                                                                (
                                                                                                                                    (tname == "aStrPred_unbox") ||
                                                                                                                                    (
                                                                                                                                        (tname == "aSymPred_noErr") ||
                                                                                                                                        ((tname == "aSymPred_val") || ((tname == "aVecLen_set_vec") || (tname == "aVecSetChecked_eq")))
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

/// Identify non-prelude extracted Lean 4 contract specification theorems ending in '_spec'.
pub fn xac_spec_thm_p(tname: String) -> bool {
    if al_truthy(&(xac_spec_suffix_p(tname))) {
        (!al_truthy(&(xac_prelude_thm_p(tname))))
    } else {
        None
    }
}

/// Count extracted user *_spec contract theorems in a scanned Lean 4 file.
pub fn xac_count_spec_thms(thm_names: XacStrlist, acc: i64) -> i64 {
    xac_list_count_p(thm_names, xac_spec_thm_p, acc)
}

/// Count non-prelude theorems in a scanned Lean 4 file.
pub fn xac_count_user_thms(thm_names: XacStrlist, acc: i64) -> i64 {
    xac_list_count_p(thm_names, (|nm| {
        (!al_truthy(&(xac_prelude_thm_p(nm))))
    }), acc)
}

/// Count extracted law_* theorems in a scanned Lean 4 file.
pub fn xac_count_law_thms(thm_names: XacStrlist, acc: i64) -> i64 {
    xac_list_count_p(thm_names, (|nm| {
        xac_str_starts_with_p(nm, "law_")
    }), acc)
}

/// Count theorems that are contract specs or laws, each ONCE (F4): a law named `foo-spec` (theorem `law_foo_spec`)
/// must not satisfy both counts and so mask a contract whose spec theorem the extractor dropped.
pub fn xac_count_spec_or_law_thms(thm_names: XacStrlist, acc: i64) -> i64 {
    xac_list_count_p(thm_names, (|nm| {
        al_or(xac_spec_thm_p(nm), || xac_str_starts_with_p(nm, "law_"))
    }), acc)
}

/// Scan a Lean 4 source buffer inside a fresh arena and return theorem list, forbidden tokens, and namespace.
pub fn xac_lean_scan_tokens(s: Val) -> Vec<Val> {
    if s.is_none() {
        vec![0, None, None, "AlienExtracted"]
    } else {
        {
            // with-arena
            xac_lean_scan_loop(s, 0, s.len(), 0, None, None, "", 0, None)
        }
    }
}

/// Generate '#print axioms <mod>.<thm>' lines for every theorem to be checked by the Lean 4 kernel.
pub fn xac_build_print_axioms_loop(mod_name: String, thm_names: XacStrlist, acc: XacStrlist) -> String {
    if thm_names.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xac_build_print_axioms_loop(mod_name, tail(thm_names), cons(concat("#print axioms ", mod_name, ".", head(thm_names), "\n"), acc))
    }
}

/// Whitelist the three standard Lean 4 kernel axioms (propext, Classical.choice, Quot.sound).
pub fn xac_allowed_axiom_p(ax: String) -> bool {
    ((ax == "propext") || ((ax == "Classical.choice") || (ax == "Quot.sound")))
}

/// Advance past LF, CR, or CRLF at nl to the start index of the following line.
// local
fn xac_next_line_pos(s: String, nl: i64, n: i64) -> i64 {
    if (nl >= n) {
        n
    } else if ((al_at(s, nl) == 13) && (al_wrap((nl + 1)) < n) && (al_at(s, al_wrap((nl + 1))) == 10)) {
        al_wrap((nl + 2))
    } else {
        al_wrap((nl + 1))
    }
}

/// Verify every byte in a reported Lean theorem name is printable non-whitespace without brackets or double quotes.
// local
fn xac_axiom_thm_name_ok_loop(s: String, i: i64, n: i64) -> bool {
    if (i >= n) {
        true
    } else {
        let c = al_at(s, i);
        if ((c <= 32) || (c == 127) || (c == 91) || (c == 93) || (c == 34)) {
            None
        } else {
            xac_axiom_thm_name_ok_loop(s, al_wrap((i + 1)), n)
        }
    }
}

/// Check whether a continuation line starts with horizontal whitespace and holds non-whitespace content.
// local
fn xac_axiom_cont_line_p(line: String) -> bool {
    (
        (line.len() > 0) &&
        (((al_at(line, 0) == 32) || (al_at(line, 0) == 9)) && (xac_trim(line).len() > 0))
    )
}

/// Join bounded indented continuation lines from the opening '[' tail through the closing ']', failing closed on malformed wraps.
// local
fn xac_collect_axiom_body(text: String, seg: String, pos: i64, n: i64, cont_rem: i64, tname: String, acc: XacStrlist) -> XacResult<Val> {
    let nested_lb = xac_str_find_from(seg, "[", 0);
    let rb = xac_str_find_from(seg, "]", 0);
    if (nested_lb >= 0) {
        cons(None, concat("malformed Lean axiom report: nested '[' in ", tname))
    } else if (rb >= 0) {
        if (!(al_wrap((rb + 1)) == seg.len())) {
            cons(None, concat("malformed Lean axiom report: trailing text after ']' in ", tname))
        } else {
            let body = bytes_concat(reverse(cons((&seg[0..rb] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)));
            cons(true, cons(body, pos))
        }
    } else if (cont_rem <= 0) {
        cons(None, concat("malformed Lean axiom report: too many continuation lines in ", tname))
    } else if (pos >= n) {
        cons(None, concat("malformed Lean axiom report: unclosed '[' in ", tname))
    } else {
        let nl2 = xac_find_nl(text, pos, n);
        let cln = (&text[pos..nl2] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let nxt2 = xac_next_line_pos(text, nl2, n);
        if (!al_truthy(&(xac_axiom_cont_line_p(cln)))) {
            cons(None, concat("malformed Lean axiom report: unclosed '[' in ", tname))
        } else {
            xac_collect_axiom_body(text, cln, nxt2, n, al_wrap((cont_rem - 1)), tname, cons("\n", cons(seg, acc)))
        }
    }
}

/// Check whether a trimmed axiom token contains embedded ASCII whitespace (e.g. a missing comma).
// local
fn xac_has_ws_loop(s: String, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else if al_truthy(&(xac_ws_byte_p(al_at(s, i)))) {
        true
    } else {
        xac_has_ws_loop(s, al_wrap((i + 1)), n)
    }
}

/// Parse and validate a non-empty comma-separated Lean 4 axiom list against the allowed axiom whitelist.
pub fn xac_split_check_axioms_loop(s: String, i: i64, n: i64, acc_ok: bool) -> Val {
    if (i > n) {
        acc_ok
    } else {
        let comma = xac_str_find_from(s, ",", i);
        let end = (if (comma < 0) { n } else { comma });
        let item = xac_trim((&s[i..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        let nxt = (if (comma < 0) { al_wrap((n + 1)) } else { al_wrap((comma + 1)) });
        if (item.len() == 0) {
            cons(None, "")
        } else if al_truthy(&(xac_has_ws_loop(item, 0, item.len()))) {
            cons(None, " ")
        } else if al_truthy(&(xac_allowed_axiom_p(item))) {
            xac_split_check_axioms_loop(s, nxt, n, true)
        } else {
            cons(None, item)
        }
    }
}

/// Extract the column-0 single-quoted theorem name ending at pos from a Lean 4 '#print axioms' output line.
pub fn xac_extract_quoted_thm(line: String, pos: i64) -> Val {
    if ((pos <= 1) || (pos >= line.len()) || (!(al_at(line, 0) == 39)) || (!(al_at(line, pos) == 39))) {
        None
    } else {
        let tname = (&line[1..pos] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if al_truthy(&(xac_axiom_thm_name_ok_loop(tname, 0, tname.len()))) {
            tname
        } else {
            None
        }
    }
}

/// Parse all '#print axioms' lines (including bounded multi-line wrapped lists) from Lean 4 output, rejecting malformed reports or forbidden axioms.
pub fn xac_scan_axiom_lines(text: String, i: i64, n: i64, reported: XacStrset) -> XacResult<Val> {
    if (i >= n) {
        cons(true, reported)
    } else {
        let nl = xac_find_nl(text, i, n);
        let line = (&text[i..nl] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let nxt = xac_next_line_pos(text, nl, n);
        let dep_pos = xac_str_find_from(line, "' depends on axioms: [", 0);
        let noax_pos = xac_str_find_from(line, "' does not depend on any axioms", 0);
        if (xac_trim(line).len() == 0) {
            xac_scan_axiom_lines(text, nxt, n, reported)
        } else if (dep_pos >= 0) {
            let tname = xac_extract_quoted_thm(line, dep_pos);
            if tname.is_none() {
                cons(None, concat("malformed Lean axiom report: ", line))
            } else {
                xac_let_ok(
                    (collected(xac_collect_axiom_body(text, (&line[al_wrap((dep_pos + 22))..line.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), nxt, n, 8, tname, None)))(),
                    {
                        let ax_body = head(collected);
                        let next_i = tail(collected);
                        let chk = xac_split_check_axioms_loop(ax_body, 0, ax_body.len(), None);
                        if (!(al_eq(chk, true))) {
                            if (pairp(chk) && (tail(chk).len() == 0)) {
                                cons(None, concat("malformed Lean axiom report: empty axiom entry in ", tname))
                            } else if (pairp(chk) && (tail(chk) == " ")) {
                                cons(None, concat("malformed Lean axiom report: missing comma in ", tname))
                            } else {
                                cons(
                                    None,
                                    concat("forbidden Lean axiom in ", tname, ": ", (if pairp(chk) { tail(chk) } else { ax_body }))
                                )
                            }
                        } else {
                            xac_scan_axiom_lines(text, next_i, n, map_put(reported, tname, true))
                        }
                    }
                )
            }
        } else if (noax_pos >= 0) {
            let tname = xac_extract_quoted_thm(line, noax_pos);
            if (tname.is_none() || (!(al_wrap((noax_pos + 31)) == line.len()))) {
                cons(None, concat("malformed Lean axiom report: ", line))
            } else {
                xac_scan_axiom_lines(text, nxt, n, map_put(reported, tname, true))
            }
        } else {
            cons(None, concat("malformed Lean axiom report: ", line))
        }
    }
}

/// Verify that every expected theorem in mod-name appeared in Lean 4's '#print axioms' output.
pub fn xac_check_all_thms_reported(mod_name: String, thm_names: XacStrlist, reported: XacStrset) -> XacResult<Val> {
    if thm_names.is_none() {
        cons(true, None)
    } else {
        let full = concat(mod_name, ".", head(thm_names));
        if reported.contains_key(full) {
            xac_check_all_thms_reported(mod_name, tail(thm_names), reported)
        } else {
            cons(None, concat("missing Lean #print axioms verification for ", full))
        }
    }
}

/// Confirm Lean 4 reported axioms for every theorem and depended only on whitelisted kernel axioms.
pub fn xac_verify_axioms_output(full_k: String, mod_name: String, thm_names: XacStrlist) -> XacResult<Val> {
    xac_let_ok(
        (reported(xac_scan_axiom_lines(full_k, 0, full_k.len(), HashMap::new())))(),
        xac_check_all_thms_reported(mod_name, thm_names, reported)
    )
}

/// Kernel-check alien_opt_rules.lean and the emitted AlienOptCert Lean certificate with zero sorry/warnings/forbidden axioms.
// !caps: (!fs-ro !exec !try)
pub fn xac_verify_opt_cert(lean_exe: String, opt_dir: String, self_dir: String, expected_rw: i64) -> XacResult<Val> {
    let cert_path = xac_path_join(opt_dir, "opt_cert.lean");
    if (!al_truthy(&(xac_regular_file_p(cert_path)))) {
        cons(None, "alien-opt did not emit Lean proof certificate")
    } else {
        let cert_txt = read_file(cert_path);
        let toks = xac_lean_scan_tokens(cert_txt);
        let thm_names = al_at(toks, 1);
        let thm_cnt = xac_proper_list_len_loop(thm_names, 0);
        let sound_cnt = xac_count_opt_sound_thms(thm_names, 0);
        let forb = al_at(toks, 2);
        let mod_name = al_at(toks, 3);
        if (!forb.is_none()) {
            cons(None, concat("alien-opt Lean certificate contains forbidden token (", head(forb), ")"))
        } else if (!(mod_name == "AlienOptCert")) {
            cons(None, concat("alien-opt Lean certificate has unexpected namespace: ", mod_name))
        } else if ((!(al_truthy(&(xac_str_list_contains_p(thm_names, "opt_cert_laws_certified"))))) ||
            (!(al_truthy(&(xac_str_list_contains_p(thm_names, "opt_cert_steps_certified")))))) {
            cons(None, "alien-opt Lean certificate missing opt_cert_laws_certified / opt_cert_steps_certified")
        } else if ((thm_cnt < (2 + expected_rw)) || (sound_cnt < expected_rw)) {
            cons(
                None,
                concat("alien-opt Lean certificate incomplete: opt_theorems=", thm_cnt.to_string(), " (opt_*_sound=", sound_cnt.to_string(), "), required >= ", (2 + expected_rw).to_string(), " for rewritten=", expected_rw.to_string())
            )
        } else {
            let rules_path = xac_resolve_opt_rules_lean(self_dir);
            if rules_path.is_none() {
                cons(None, "bench/verify/alien_opt_rules.lean not found (required for --verify --opt)")
            } else {
                let rules_toks = xac_lean_scan_tokens(read_file(rules_path));
                let rules_thms = al_at(rules_toks, 1);
                let rules_forb = al_at(rules_toks, 2);
                let rules_mod = al_at(rules_toks, 3);
                if (!rules_forb.is_none()) {
                    cons(None, concat("alien_opt_rules.lean contains forbidden token (", head(rules_forb), ")"))
                } else if ((!(rules_mod == "AlienOptRules")) || rules_thms.is_none()) {
                    cons(None, concat("alien_opt_rules.lean missing AlienOptRules theorems (mod=", rules_mod, ")"))
                } else {
                    let rules_dir = xac_dirname(rules_path);
                    let olean_path = xac_path_join(opt_dir, "alien_opt_rules.olean");
                    let ex_r = sys_exec(vec![lean_exe, "-R", rules_dir, "-o", olean_path, rules_path], "");
                    let rc_r = nth(0, ex_r);
                    let out_r = nth(1, ex_r);
                    let err_r = nth(2, ex_r);
                    let full_r = concat(out_r, "\n", err_r);
                    let bt_sorry = concat("uses ", bytes_byte(96), "sorry", bytes_byte(96));
                    if ((!(rc_r == 0)) || (!al_truthy(&(xac_regular_file_p(olean_path))))) {
                        cons(None, xac_pick_lean_err_msg(out_r, err_r, "Lean 4 compilation of alien_opt_rules.lean failed"))
                    } else if (al_truthy(&(xac_str_contains_p(full_r, "sorryAx"))) ||
                        al_truthy(&(xac_str_contains_p(full_r, "uses 'sorry'"))) ||
                        al_truthy(&(xac_str_contains_p(full_r, bt_sorry)))) {
                        cons(None, "alien_opt_rules.lean output references sorryAx/sorry")
                    } else if al_truthy(&(xac_has_lean_warning_p(full_r))) {
                        cons(None, xac_pick_lean_err_msg(out_r, err_r, "alien_opt_rules.lean emitted a Lean 4 warning"))
                    } else {
                        xac_let_ok_with(
                            e(cons(None, concat("alien_opt_rules.lean axiom check failed: ", e))),
                            (_rules(xac_verify_axioms_output(full_r, rules_mod, rules_thms)))(),
                            {
                                let ex_c = sys_exec(vec!["/usr/bin/env", concat("LEAN_PATH=", opt_dir), lean_exe, cert_path], "");
                                let rc_c = nth(0, ex_c);
                                let out_c = nth(1, ex_c);
                                let err_c = nth(2, ex_c);
                                let full_c = concat(out_c, "\n", err_c);
                                if (!(rc_c == 0)) {
                                    cons(
                                        None,
                                        xac_pick_lean_err_msg(out_c, err_c, "Lean 4 kernel verification of alien-opt certificate failed")
                                    )
                                } else if (al_truthy(&(xac_str_contains_p(full_c, "sorryAx"))) ||
                                    al_truthy(&(xac_str_contains_p(full_c, "uses 'sorry'"))) ||
                                    al_truthy(&(xac_str_contains_p(full_c, bt_sorry)))) {
                                    cons(None, "alien-opt Lean certificate output references sorryAx/sorry")
                                } else if al_truthy(&(xac_has_lean_warning_p(full_c))) {
                                    cons(
                                        None,
                                        xac_pick_lean_err_msg(out_c, err_c, "alien-opt Lean certificate emitted a Lean 4 warning")
                                    )
                                } else {
                                    xac_let_ok_with(
                                        e(cons(None, concat("alien-opt certificate axiom check failed: ", e))),
                                        (_ax(xac_verify_axioms_output(full_c, mod_name, thm_names)))(),
                                        cons(true, thm_cnt)
                                    )
                                }
                            }
                        )
                    }
                }
            }
        }
    }
}

/// Fingerprint the verified source with SHA-256 and print the --verify success report in JSON or text format.
// !caps: (!io !fs !exec)
pub fn xac_emit_verify_ok(opts: XacOpts, path: String, source: String, contracts: i64, theorems: i64, opt_thms: i64, lean_lines: i64, t0: i64) -> i64 {
    let hash_line = xac_macro_digest(read_file(source));
    let ms = xac_format_ms((sys_time_ns() - t0));
    if (hash_line.len() < 64) {
        xac_err_opts(opts, "verify", "could not fingerprint checked source", 1, t0)
    } else {
        let digest = (&hash_line[0..64] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if al_truthy(&(opts.get("json"))) {
            print(
                bytes_concat(
                    vec![
                        "{\"ok\":true,\"stage\":\"verify\",\"file\":",
                        xac_json_str(path),
                        ",\"source_sha256\":",
                        xac_json_str(digest),
                        ",\"optimized_contracts_checked\":",
                        (if al_truthy(&(opts.get("opt"))) { "true" } else { "false" }),
                        ",\"pure\":true,\"caps\":\"none\",\"lean_exit\":0,\"contracts\":",
                        contracts.to_string(),
                        ",\"theorems\":",
                        theorems.to_string(),
                        (if (opt_thms > 0) { concat(",\"opt_theorems\":", opt_thms.to_string()) } else { "" }),
                        ",\"sorry\":0,\"lean_lines\":",
                        lean_lines.to_string(),
                        ",\"ms\":",
                        ms,
                        "}"
                    ]
                )
            );
        } else {
            print(concat("[VERIFIED] ", path, " (SHA-256 ", digest, ")", ": pure --caps none OK, Lean 4 kernel exit=0", ", contracts=", contracts.to_string(), ", theorems=", theorems.to_string(), (if (opt_thms > 0) { concat(", opt_theorems=", opt_thms.to_string()) } else { "" }), ", sorry=0 (", lean_lines.to_string(), " lines) in ", ms, " ms"));
        }
        0
    }
}

/// Extract the (module-helper-pruned) source via alien-lean, check forbidden tokens and theorem counts, append #print axioms, and run the Lean 4 kernel.
// !caps: (!io !fs !exec !try)
pub fn xac_verify_lean_kernel(opts: XacOpts, file_p: String, lean_bin: String, lean_exe: String, work_src: String, libs: XacStrset, contracts_cnt: i64, laws_cnt: i64, opt_thms: i64, t0: i64, emit_ok: bool) -> i64 {
    xac_let_ok_with(
        e(xac_err_opts(opts, "verify", e, 1, t0)),
        lean_dir(xac_mktemp_dir("xa_ver_lean"))(),
        {
            let tmp_lean = xac_path_join(lean_dir, "verify.lean");
            let pr = xac_prune_verify_file(work_src, libs, lean_dir, "lean_input");
            let ex_gen = if al_truthy(&(head(pr))) {
                sys_exec(vec![lean_bin, "--file", tail(pr), "--out", tmp_lean, "--stats"], "")
            } else {
                vec![1, "", tail(pr)]
            };
            let rc_gen = nth(0, ex_gen);
            let out_gen = nth(1, ex_gen);
            let err_gen = nth(2, ex_gen);
            if ((!(rc_gen == 0)) || (!al_truthy(&(xac_regular_file_p(tmp_lean))))) {
                xac_rm_temp_dir(lean_dir);
                xac_err_opts(
                    opts,
                    "verify",
                    xac_pick_err_msg(out_gen, err_gen, "alien-lean failed"),
                    (if (rc_gen == 0) { 1 } else { xac_norm_rc(rc_gen) }),
                    t0
                )
            } else {
                let lean_txt = read_file(tmp_lean);
                let toks = xac_lean_scan_tokens(lean_txt);
                let thm_names = al_at(toks, 1);
                let theorems = xac_count_user_thms(thm_names, 0);
                let spec_theorems = xac_count_spec_thms(thm_names, 0);
                let law_theorems = xac_count_law_thms(thm_names, 0);
                let spec_law_theorems = xac_count_spec_or_law_thms(thm_names, 0);
                let forb = al_at(toks, 2);
                let mod_name = al_at(toks, 3);
                let lean_lines = xac_count_lines(lean_txt);
                if (!forb.is_none()) {
                    xac_rm_temp_dir(lean_dir);
                    xac_err_opts(
                        opts,
                        "verify",
                        concat("Lean proof contains forbidden construct (", head(forb), "): sorry/admit/sorryAx/axiom/opaque/unsafe/implemented_by/extern/partial/native_decide are disallowed"),
                        1,
                        t0
                    )
                } else if (spec_theorems < contracts_cnt) {
                    xac_rm_temp_dir(lean_dir);
                    xac_err_opts(
                        opts,
                        "verify",
                        concat("Lean proof count (", spec_theorems.to_string(), ") < declared contracts (", contracts_cnt.to_string(), ")"),
                        1,
                        t0
                    )
                } else if (law_theorems < laws_cnt) {
                    xac_rm_temp_dir(lean_dir);
                    xac_err_opts(
                        opts,
                        "verify",
                        concat("Lean law proof count (", law_theorems.to_string(), ") < declared laws (", laws_cnt.to_string(), ")"),
                        1,
                        t0
                    )
                } else if (spec_law_theorems < (contracts_cnt + laws_cnt)) {
                    xac_rm_temp_dir(lean_dir);
                    xac_err_opts(
                        opts,
                        "verify",
                        concat("Lean spec+law proof count (", spec_law_theorems.to_string(), ") < declared contracts + laws (", (contracts_cnt + laws_cnt).to_string(), ")"),
                        1,
                        t0
                    )
                } else {
                    if (!thm_names.is_none()) {
                        let ax_cmds = xac_build_print_axioms_loop(mod_name, thm_names, None);
                        write_file(tmp_lean, concat(lean_txt, "\n", ax_cmds));
                    }
                    let ex_k = sys_exec(vec![lean_exe, tmp_lean], "");
                    let rc_k = nth(0, ex_k);
                    let out_k = nth(1, ex_k);
                    let err_k = nth(2, ex_k);
                    xac_rm_temp_dir(lean_dir);
                    if (!(rc_k == 0)) {
                        xac_err_opts(
                            opts,
                            "verify",
                            xac_pick_lean_err_msg(out_k, err_k, "Lean 4 kernel verification failed"),
                            xac_norm_rc(rc_k),
                            t0
                        )
                    } else {
                        let bt_sorry = concat("uses ", bytes_byte(96), "sorry", bytes_byte(96));
                        let full_k = concat(out_k, "\n", err_k);
                        if (al_truthy(&(xac_str_contains_p(full_k, "sorryAx"))) ||
                            al_truthy(&(xac_str_contains_p(full_k, "uses 'sorry'"))) ||
                            al_truthy(&(xac_str_contains_p(full_k, bt_sorry)))) {
                            xac_err_opts(opts, "verify", "Lean 4 verification output references sorryAx/sorry", 1, t0)
                        } else if al_truthy(&(xac_has_lean_warning_p(full_k))) {
                            xac_err_opts(
                                opts,
                                "verify",
                                xac_pick_lean_err_msg(out_k, err_k, "Lean 4 verification emitted a warning"),
                                1,
                                t0
                            )
                        } else {
                            xac_let_ok_with(
                                e(xac_err_opts(opts, "verify", e, 1, t0)),
                                (_ax(xac_verify_axioms_output(full_k, mod_name, thm_names)))(),
                                if al_truthy(&(emit_ok)) {
                                    xac_emit_verify_ok(opts, file_p, work_src, contracts_cnt, theorems, opt_thms, lean_lines, t0)
                                } else {
                                    0
                                }
                            )
                        }
                    }
                }
            }
        }
    )
}

/// Project out proof laws, pure-compile with --caps none, and run Lean 4 kernel verification on a snapshot.
// !caps: (!io !fs !exec !try)
pub fn xac_verify_file(opts: XacOpts, compiler: String, lean_bin: String, lean_exe: String, source: String, libs: XacStrset, label: String, dir: String, contracts_cnt: i64, opt_thms: i64, t0: i64, emit_ok: bool) -> i64 {
    xac_let_ok_with(
        e(xac_err_opts(opts, "verify", e, 1, t0)),
        (runtime_source(xac_verify_runtime_source(source, dir)))(),
        {
            let tmp_bin = xac_path_join(dir, "verify_bin");
            let opts_pure = map_del(map_put(map_put(opts, "caps", "none"), "file", head(runtime_source)), "manifest");
            let _ = xac_safe_unlink(tmp_bin);
            let ex = xac_run_elf_compile(opts_pure, compiler, tmp_bin);
            let rc = head(ex);
            if ((!(rc == 0)) || (!al_truthy(&(xac_regular_file_p(tmp_bin))))) {
                xac_err_opts(
                    opts,
                    "verify",
                    xac_pick_err_msg(head(tail(ex)), nth(2, ex), "pure compilation failed"),
                    (if (rc == 0) { 1 } else { xac_norm_rc(rc) }),
                    t0
                )
            } else {
                xac_verify_lean_kernel(opts, label, lean_bin, lean_exe, source, libs, contracts_cnt, tail(runtime_source), opt_thms, t0, emit_ok)
            }
        }
    )
}

/// Snapshot input source, count contracts, and run --verify (certifying alien-opt + both optimized and original snapshots if --opt).
// !caps: (!io !fs !exec !try)
pub fn xac_verify_snapshot(opts: XacOpts, self_dir: String, compiler: String, lean_bin: String, lean_exe: String, src_file: String, libs: XacStrset, orig_label: String, dir: String, t0: i64) -> i64 {
    xac_let_ok_with(
        e(xac_err_opts(opts, "verify", e, 1, t0)),
        src_bytes(xac_try_read_file(src_file))(),
        {
            let source = xac_path_join(dir, "source.aln");
            let _ = write_file(source, src_bytes);
            xac_let_ok_with(
                e(xac_err_opts(opts, "verify", e, 1, t0)),
                contracts_cnt(xac_count_contracts_file(source))(),
                if opts.get("opt").is_none() {
                    xac_verify_file(opts, compiler, lean_bin, lean_exe, source, libs, orig_label, dir, contracts_cnt, 0, t0, true)
                } else {
                    xac_let_ok_with(
                        e(xac_err_opts(opts, "verify", e, 1, t0)),
                        (opt_info(xac_run_opt_for_verify(opts, self_dir, source)))(),
                        {
                            let opt_pair = al_at(opt_info, 0);
                            let opt_rw = al_at(opt_info, 1);
                            xac_let_ok_with(
                                e(
                                    {
                                        xac_cleanup_opt_pair(opt_pair);
                                        xac_err_opts(opts, "verify", e, 1, t0)
                                    }
                                ),
                                (opt_thms(xac_verify_opt_cert(lean_exe, head(opt_pair), self_dir, opt_rw)))(),
                                {
                                    let rc = xac_verify_file(opts, compiler, lean_bin, lean_exe, tail(opt_pair), libs, orig_label, dir, contracts_cnt, opt_thms, t0, None);
                                    xac_cleanup_opt_pair(opt_pair);
                                    if (rc == 0) {
                                        xac_verify_file(opts, compiler, lean_bin, lean_exe, source, libs, orig_label, dir, contracts_cnt, opt_thms, t0, true)
                                    } else {
                                        rc
                                    }
                                }
                            )
                        }
                    )
                }
            )
        }
    )
}

/// Run alien-opt for --verify-native --opt and independently prove equivalence via alien-verify --equiv-orig.
// !caps: (!io !fs !exec !try)
pub fn xac_run_opt_for_verify_native(opts: XacOpts, self_dir: String, verify_bin: String, src_path: String) -> XacResult<Val> {
    if (!opts.get("opt-laws").is_none()) {
        cons(
            None,
            "--verify-native --opt does not allow --opt-laws (custom uncertified rewrite laws are disallowed)"
        )
    } else {
        xac_let_ok(
            (opt_bin(xac_resolve_opt_bin(opts, self_dir)))(tmp_dir(xac_mktemp_dir("xa_cli_optn"))),
            {
                let tmp_opt = xac_path_join(tmp_dir, "opt.aln");
                let snap_opt = xac_path_join(tmp_dir, "opt_snap.aln");
                let want_stats = opts.get("opt-stats");
                let cmd = vec![opt_bin, "--file", src_path, "--out", tmp_opt, "--stats", "--equiv-orig"];
                let ex = sys_exec(cmd, "");
                let rc = nth(0, ex);
                let out = nth(1, ex);
                let err = nth(2, ex);
                if ((!(rc == 0)) ||
                    (!al_truthy(&(xac_regular_file_p(tmp_opt)))) ||
                    al_truthy(&(xac_symlink_p(tmp_opt)))) {
                    xac_rm_temp_dir(tmp_dir);
                    if opts.get("json").is_none() {
                        xac_forward_io(out, err);
                    }
                    cons(
                        None,
                        if al_truthy(&(opts.get("json"))) {
                            xac_pick_err_msg(out, err, "alien-opt proof-carrying optimization failed")
                        } else {
                            "alien-opt proof-carrying optimization failed"
                        }
                    )
                } else {
                    let _snap = write_file(snap_opt, read_file(tmp_opt));
                    let _unlk = xac_safe_unlink(tmp_opt);
                    let combined = concat(out, "\n", err);
                    let rw = xac_extract_stat_uint_last(combined, "rewritten=");
                    let vf = xac_extract_stat_uint_last(combined, "verified=");
                    if (rw.is_none() || vf.is_none() || (!(rw == vf))) {
                        xac_rm_temp_dir(tmp_dir);
                        cons(
                            None,
                            concat("alien-opt rewrite verification failed (rewritten=", (if rw.is_none() { "missing" } else { rw.to_string() }), ", verified=", (if vf.is_none() { "missing" } else { vf.to_string() }), ")")
                        )
                    } else {
                        let ex_eq = sys_exec(vec![verify_bin, "--equiv-orig", src_path, "--file", snap_opt, "--stats"], "");
                        let rc_eq = nth(0, ex_eq);
                        let out_eq = nth(1, ex_eq);
                        let err_eq = nth(2, ex_eq);
                        let comb_eq = concat(out_eq, "\n", err_eq);
                        let eq_rw = xac_extract_stat_uint_last(comb_eq, "rewritten=");
                        let eq_certs = xac_extract_stat_uint_last(comb_eq, "kernel_certs=");
                        if ((!(rc_eq == 0)) || eq_rw.is_none() || eq_certs.is_none()) {
                            xac_rm_temp_dir(tmp_dir);
                            cons(None, xac_pick_err_msg(out_eq, err_eq, "alien-verify optimizer equivalence proof failed"))
                        } else if (!(rw == eq_rw)) {
                            xac_rm_temp_dir(tmp_dir);
                            cons(
                                None,
                                concat("alien-opt rewrite count mismatch (opt reported rewritten=", rw.to_string(), ", verifier observed rewritten=", eq_rw.to_string(), ")")
                            )
                        } else if ((eq_rw > 0) && (eq_certs == 0)) {
                            xac_rm_temp_dir(tmp_dir);
                            cons(None, "alien-verify optimizer equivalence produced 0 kernel certificates for rewritten defuns")
                        } else {
                            if (al_truthy(&(want_stats)) && opts.get("json").is_none()) {
                                xac_write_stdout(out);
                                xac_write_stderr(err);
                            }
                            cons(true, vec![cons(tmp_dir, snap_opt), eq_rw, eq_certs])
                        }
                    }
                }
            }
        )
    }
}

/// Fingerprint the verified source with SHA-256 and print the --verify-native success report in JSON or text format.
// !caps: (!io !fs !exec)
pub fn xac_emit_verify_native_ok(opts: XacOpts, path: String, source: String, contracts: i64, specs: i64, laws: i64, vcs: i64, certs: i64, opt_rw: i64, opt_certs: i64, t0: i64) -> i64 {
    let hash_line = xac_macro_digest(read_file(source));
    let ms = xac_format_ms((sys_time_ns() - t0));
    if (hash_line.len() < 64) {
        xac_err_opts(opts, "verify-native", "could not fingerprint checked source", 1, t0)
    } else {
        let digest = (&hash_line[0..64] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if al_truthy(&(opts.get("json"))) {
            print(
                bytes_concat(
                    vec![
                        "{\"ok\":true,\"stage\":\"verify-native\",\"backend\":\"native\",\"file\":",
                        xac_json_str(path),
                        ",\"source_sha256\":",
                        xac_json_str(digest),
                        ",\"optimized_contracts_checked\":",
                        (if al_truthy(&(opts.get("opt"))) { "true" } else { "false" }),
                        ",\"pure\":true,\"caps\":\"none\",\"contracts\":",
                        contracts.to_string(),
                        ",\"specs\":",
                        specs.to_string(),
                        ",\"laws\":",
                        laws.to_string(),
                        ",\"vcs\":",
                        vcs.to_string(),
                        ",\"kernel_certs\":",
                        certs.to_string(),
                        (if (opt_rw > 0) { concat(",\"opt_rewrites_verified\":", opt_rw.to_string()) } else { "" }),
                        if al_truthy(&(opts.get("opt"))) {
                            concat(",\"opt_equiv_verified\":true,\"opt_equiv_certs\":", opt_certs.to_string())
                        } else {
                            ""
                        },
                        ",\"ms\":",
                        ms,
                        "}"
                    ]
                )
            );
        } else {
            print(
                concat("[VERIFIED-NATIVE] ", path, " (SHA-256 ", digest, ")", ": pure --caps none OK, native kernel exit=0", ", contracts=", contracts.to_string(), ", specs=", specs.to_string(), ", laws=", laws.to_string(), ", vcs=", vcs.to_string(), ", kernel_certs=", certs.to_string(), (if (opt_rw > 0) { concat(", opt_verified=", opt_rw.to_string()) } else { "" }), if al_truthy(&(opts.get("opt"))) {
                    concat(", opt_equiv_certs=", opt_certs.to_string())
                } else {
                    ""
                }, " in ", ms, " ms")
            );
        }
        0
    }
}

/// Pure-compile projected runtime source with --caps none and invoke alien-verify on the module-helper-pruned source, checking spec/law/VC/cert counts.
// !caps: (!io !fs !exec !try)
pub fn xac_verify_native_file(opts: XacOpts, compiler: String, verify_bin: String, source: String, libs: XacStrset, label: String, dir: String, contracts_cnt: i64, laws_cnt: i64, opt_rw: i64, opt_certs: i64, t0: i64, emit_ok: bool) -> i64 {
    xac_let_ok_with(
        e(xac_err_opts(opts, "verify-native", e, 1, t0)),
        (runtime_source(xac_verify_runtime_source(source, dir)))(),
        {
            let tmp_bin = xac_path_join(dir, "verify_native_bin");
            let opts_pure = map_del(map_put(map_put(opts, "caps", "none"), "file", head(runtime_source)), "manifest");
            let _ = xac_safe_unlink(tmp_bin);
            let ex = xac_run_elf_compile(opts_pure, compiler, tmp_bin);
            let rc = head(ex);
            if ((!(rc == 0)) || (!al_truthy(&(xac_regular_file_p(tmp_bin))))) {
                xac_err_opts(
                    opts,
                    "verify-native",
                    xac_pick_err_msg(head(tail(ex)), nth(2, ex), "pure compilation failed"),
                    (if (rc == 0) { 1 } else { xac_norm_rc(rc) }),
                    t0
                )
            } else {
                let pr = xac_prune_verify_file(source, libs, dir, "native_input");
                let ex_v = if al_truthy(&(head(pr))) {
                    sys_exec(vec![verify_bin, "--file", tail(pr), "--stats"], "")
                } else {
                    vec![1, "", tail(pr)]
                };
                let rc_v = nth(0, ex_v);
                let out_v = nth(1, ex_v);
                let err_v = nth(2, ex_v);
                if (!(rc_v == 0)) {
                    xac_err_opts(
                        opts,
                        "verify-native",
                        xac_pick_err_msg(out_v, err_v, "alien-verify failed"),
                        xac_norm_rc(rc_v),
                        t0
                    )
                } else {
                    let combined = concat(out_v, "\n", err_v);
                    let specs = xac_extract_stat_uint(combined, "specs=");
                    let laws = xac_extract_stat_uint(combined, "laws=");
                    let vcs = xac_extract_stat_uint(combined, "vcs=");
                    let certs = xac_extract_stat_uint(combined, "kernel_certs=");
                    if (specs.is_none() || laws.is_none() || vcs.is_none() || certs.is_none()) {
                        xac_err_opts(opts, "verify-native", "alien-verify did not emit verifiable stats", 1, t0)
                    } else if (specs < contracts_cnt) {
                        xac_err_opts(
                            opts,
                            "verify-native",
                            concat("native verifier spec count (", specs.to_string(), ") < declared contracts (", contracts_cnt.to_string(), ")"),
                            1,
                            t0
                        )
                    } else if (laws < laws_cnt) {
                        xac_err_opts(
                            opts,
                            "verify-native",
                            concat("native verifier law count (", laws.to_string(), ") < declared laws (", laws_cnt.to_string(), ")"),
                            1,
                            t0
                        )
                    } else if al_truthy(&(emit_ok)) {
                        xac_emit_verify_native_ok(opts, label, source, contracts_cnt, specs, laws, vcs, certs, opt_rw, opt_certs, t0)
                    } else {
                        0
                    }
                }
            }
        }
    )
}

/// Snapshot input source, count specs/laws, and run native certification (verifying both optimized and original when --opt is set).
// !caps: (!io !fs !exec !try)
pub fn xac_verify_native_snapshot(opts: XacOpts, self_dir: String, compiler: String, verify_bin: String, src_file: String, libs: XacStrset, orig_label: String, dir: String, t0: i64) -> i64 {
    xac_let_ok_with(
        e(xac_err_opts(opts, "verify-native", e, 1, t0)),
        src_bytes(xac_try_read_file(src_file))(),
        {
            let source = xac_path_join(dir, "source.aln");
            let _ = write_file(source, src_bytes);
            xac_let_ok_with(
                e(xac_err_opts(opts, "verify-native", e, 1, t0)),
                counts(xac_count_native_specs_and_laws_file(source))(),
                {
                    let contracts_cnt = head(counts);
                    let laws_cnt = tail(counts);
                    if opts.get("opt").is_none() {
                        xac_verify_native_file(opts, compiler, verify_bin, source, libs, orig_label, dir, contracts_cnt, laws_cnt, 0, 0, t0, true)
                    } else {
                        xac_let_ok_with(
                            e(xac_err_opts(opts, "verify-native", e, 1, t0)),
                            (opt_info(xac_run_opt_for_verify_native(opts, self_dir, verify_bin, source)))(),
                            {
                                let opt_pair = al_at(opt_info, 0);
                                let opt_rw = al_at(opt_info, 1);
                                let opt_certs = al_at(opt_info, 2);
                                let rc = xac_verify_native_file(opts, compiler, verify_bin, tail(opt_pair), libs, orig_label, dir, contracts_cnt, laws_cnt, opt_rw, opt_certs, t0, None);
                                xac_cleanup_opt_pair(opt_pair);
                                if (rc == 0) {
                                    xac_verify_native_file(opts, compiler, verify_bin, source, libs, orig_label, dir, contracts_cnt, laws_cnt, opt_rw, opt_certs, t0, true)
                                } else {
                                    rc
                                }
                            }
                        )
                    }
                }
            )
        }
    )
}

/// Whitelist option keys permitted alongside --verify-native.
pub fn xac_verify_native_allowed_key_p(k: String) -> bool {
    (
        (k == "lean-out-flag") ||
        (
            (k == "verify-native") ||
            (
                (k == "verify") ||
                (
                    (k == "native") ||
                    (
                        (k == "file") ||
                        (
                            (k == "orig-file") ||
                            (
                                (k == "caps") ||
                                (
                                    (k == "opt") ||
                                    (
                                        (k == "opt-bin") ||
                                        (
                                            (k == "opt-stats") ||
                                            (
                                                (k == "verify-bin") ||
                                                (
                                                    (k == "compiler") ||
                                                    (
                                                        (k == "lib-dir") ||
                                                        (
                                                            (k == "no-macro-cache") ||
                                                            ((k == "json") || ((k == "o2") || ((k == "o1-set") || (k == "strict-types"))))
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

/// Find the first active CLI option key incompatible with --verify-native.
pub fn xac_verify_native_bad_key(ks: XacStrlist, opts: XacOpts) -> Val {
    xac_find_bad_opt_key(ks, opts, xac_verify_native_allowed_key_p)
}

/// Validate that --verify-native is not combined with disallowed laws, manifests, capabilities, or flags.
pub fn xac_verify_native_conflict_err(opts: XacOpts) -> Val {
    if al_truthy(&(opts.get("no-typecheck"))) {
        "--verify-native cannot be combined with --no-typecheck: closed-world and refinement proofs assume a typechecked program"
    } else if al_truthy(&(opts.get("opt-laws"))) {
        "--verify-native requires built-in optimizer laws"
    } else if (!opts.get("manifest").is_none()) {
        "--verify-native does not support --aln-manifest (use --file <path>)"
    } else if ((!opts.get("caps").is_none()) && (!(opts.get("caps") == "none"))) {
        "--verify-native requires --caps none (or omit --caps)"
    } else if (opts.get("opt").is_none() &&
        ((!opts.get("opt-bin").is_none()) || al_truthy(&(opts.get("opt-stats"))))) {
        "--verify-native: --opt-bin and --opt-stats require --opt"
    } else {
        let badk = xac_verify_native_bad_key(map_keys(opts), opts);
        if badk.is_none() {
            None
        } else {
            concat("--verify-native cannot be combined with ", xac_flag_for_key(opts, badk))
        }
    }
}

/// Handle --verify-native / --verify --native: bundle imports, expand macros, resolve tools, and verify in a temp dir.
// !caps: (!io !fs !exec !try)
pub fn xac_do_verify_native(opts: XacOpts, self_dir: String, t0: i64) -> i64 {
    let file_p = opts.get("file");
    let conf_err = xac_verify_native_conflict_err(opts);
    if (!conf_err.is_none()) {
        xac_err_opts(opts, "verify-native", conf_err, 1, t0)
    } else if file_p.is_none() {
        xac_err_opts(opts, "verify-native", "--verify-native requires --file <path>", 1, t0)
    } else if (!al_truthy(&(xac_regular_file_p(file_p)))) {
        xac_err_opts(opts, "verify-native", concat("input file not found: ", file_p), 1, t0)
    } else {
        xac_let_tagged(
            e(xac_err_opts(opts, "verify-native", e, 1, t0)),
            sym("bundled"),
            work_src0,
            bpair,
            xac_prepare_bundled_file(opts, file_p, self_dir),
            xac_let_tagged(
                e(
                    {
                        xac_cleanup_bundle(bpair);
                        xac_err_opts(opts, "verify-native", e, 1, t0)
                    }
                ),
                sym("expanded"),
                work_src,
                mpair,
                xac_maybe_expand_macros(opts, self_dir, work_src0, bpair),
                xac_let_ok_with(
                    e(
                        {
                            xac_cleanup_mac(mpair);
                            xac_cleanup_bundle(bpair);
                            xac_err_opts(opts, "verify-native", e, 1, t0)
                        }
                    ),
                    (compiler(xac_resolve_compiler(opts, self_dir)))(
                        verify_bin(xac_resolve_verify_bin(opts, self_dir)),
                        td(xac_mktemp_dir("xa_verify_nat"))
                    ),
                    {
                        let rc = xac_verify_native_snapshot(opts, self_dir, compiler, verify_bin, work_src, xac_verify_lib_mods(work_src0, bpair), xac_orig_label(opts, "file"), td, t0);
                        xac_rm_temp_dir(td);
                        xac_cleanup_mac(mpair);
                        xac_cleanup_bundle(bpair);
                        rc
                    }
                )
            )
        )
    }
}

/// Handle --verify: route --native to alien-verify, otherwise validate flags, locate Lean 4, and run full Lean kernel verification.
// !caps: (!io !fs !exec !try)
pub fn xac_do_verify(opts: XacOpts, self_dir: String, t0: i64) -> i64 {
    if al_truthy(&(opts.get("native"))) {
        xac_do_verify_native(opts, self_dir, t0)
    } else {
        let file_p = opts.get("file");
        if al_truthy(&(opts.get("no-typecheck"))) {
            xac_err_opts(
                opts,
                "verify",
                "--verify cannot be combined with --no-typecheck: closed-world and refinement proofs assume a typechecked program",
                1,
                t0
            )
        } else if (!opts.get("manifest").is_none()) {
            xac_err_opts(opts, "verify", "--verify does not support --aln-manifest (use --file <path>)", 1, t0)
        } else if file_p.is_none() {
            xac_err_opts(opts, "verify", "--verify requires --file <path>", 1, t0)
        } else if (!al_truthy(&(xac_regular_file_p(file_p)))) {
            xac_err_opts(opts, "verify", concat("input file not found: ", file_p), 1, t0)
        } else if al_truthy(&(xac_non_x64_target_p(opts))) {
            xac_err_opts(
                opts,
                "verify",
                concat("--verify does not support --target ", opts.get("target")),
                1,
                t0
            )
        } else if (!opts.get("xao-cache").is_none()) {
            xac_err_opts(opts, "verify", "--verify does not support --xao-cache", 1, t0)
        } else if ((!opts.get("caps").is_none()) && (!(opts.get("caps") == "none"))) {
            xac_err_opts(opts, "verify", "--verify requires --caps none (or omit --caps)", 1, t0)
        } else if al_truthy(&(opts.get("opt-laws"))) {
            xac_err_opts(opts, "verify", "--verify requires built-in optimizer laws", 1, t0)
        } else {
            xac_let_tagged(
                e(xac_err_opts(opts, "verify", e, 1, t0)),
                sym("bundled"),
                work_src0,
                bpair,
                xac_prepare_bundled_file(opts, file_p, self_dir),
                xac_let_tagged(
                    e(
                        {
                            xac_cleanup_bundle(bpair);
                            xac_err_opts(opts, "verify", e, 1, t0)
                        }
                    ),
                    sym("expanded"),
                    work_src,
                    mpair,
                    xac_maybe_expand_macros(opts, self_dir, work_src0, bpair),
                    xac_let_ok_with(
                        e(
                            {
                                xac_cleanup_mac(mpair);
                                xac_cleanup_bundle(bpair);
                                xac_err_opts(opts, "verify", e, 1, t0)
                            }
                        ),
                        (compiler(xac_resolve_compiler(opts, self_dir)))(lean_bin(xac_resolve_lean_bin(opts, self_dir))),
                        {
                            let lean_exe = xac_probe_lean_exe();
                            if lean_exe.is_none() {
                                xac_cleanup_mac(mpair);
                                xac_cleanup_bundle(bpair);
                                xac_err_opts(
                                    opts,
                                    "verify",
                                    "Lean 4 binary not found on PATH or $HOME/.local/lean4/bin/lean",
                                    1,
                                    t0
                                )
                            } else {
                                xac_let_ok_with(
                                    e(
                                        {
                                            xac_cleanup_mac(mpair);
                                            xac_cleanup_bundle(bpair);
                                            xac_err_opts(opts, "verify", e, 1, t0)
                                        }
                                    ),
                                    td(xac_mktemp_dir("xa_verify"))(),
                                    {
                                        let rc = xac_verify_snapshot(opts, self_dir, compiler, lean_bin, lean_exe, work_src, xac_verify_lib_mods(work_src0, bpair), xac_orig_label(opts, "file"), td, t0);
                                        xac_rm_temp_dir(td);
                                        xac_cleanup_mac(mpair);
                                        xac_cleanup_bundle(bpair);
                                        rc
                                    }
                                )
                            }
                        }
                    )
                )
            )
        }
    }
}

/// Return the 16 MiB cap enforced when snapshotting non-regular stream inputs (pipes, FIFOs, /dev/fd).
pub fn xac_input_cap() -> i64 {
    16777216
}

/// Check whether a string is a 1..9-digit ASCII decimal file descriptor number.
pub fn xac_all_digits_p(s: String) -> bool {
    if (s.len() > 0) {
        (if (s.len() <= 9) { xac_all_digits_loop(s, 0, s.len()) } else { None })
    } else {
        None
    }
}

/// Tail-recursively verify every byte in a string is an ASCII digit ('0'..'9').
pub fn xac_all_digits_loop(s: String, i: i64, n: i64) -> bool {
    if (i >= n) {
        true
    } else if ((al_at(s, i) >= 48) && (al_at(s, i) <= 57)) {
        xac_all_digits_loop(s, al_wrap((i + 1)), n)
    } else {
        None
    }
}

/// Test whether string s starts with literal prefix pfx.
pub fn xac_has_prefix_p(s: String, pfx: String) -> bool {
    (
        (s.len() >= pfx.len()) &&
        ((&s[0..pfx.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == pfx)
    )
}

/// Return (fd-or-nil . stat-or-nil) for p so callers can reuse the sys-stat tuple on ordinary regular files.
// local
// !caps: (!fs-ro !try)
fn xac_stream_fd_with_stat(p: String) -> (Val, Val) {
    if (p == "/dev/stdin") {
        cons("0", None)
    } else if (al_truthy(&(xac_has_prefix_p(p, "/dev/fd/"))) &&
        al_truthy(&(xac_all_digits_p((&p[8..p.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))) {
        cons((&p[8..p.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), None)
    } else if (al_truthy(&(xac_has_prefix_p(p, "/proc/self/fd/"))) &&
        al_truthy(&(xac_all_digits_p((&p[14..p.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))) {
        cons((&p[14..p.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), None)
    } else {
        let st = xac_try_stat(p);
        if ((!st.is_none()) &&
            (!(al_truthy(&(nth(3, st))))) &&
            al_truthy(&({
                let ty = (nth(2, st) & 61440);
                ((ty == 4096) || ((ty == 8192) || (ty == 49152)))
            }))) {
            cons("", st)
        } else {
            cons(None, st)
        }
    }
}

/// fd paths are read through /proc/<our pid>/fd/N (the child sees its own fds
/// on /dev/fd), everything is capped with head -c.
// !caps: !exec
pub fn xac_read_stream(p: String, fdn: String) -> XacResult<String> {
    let cap = xac_input_cap();
    let script = if (fdn.len() > 0) {
        "exec /usr/bin/head -c \"$1\" \"/proc/$PPID/fd/$2\""
    } else {
        "exec /usr/bin/head -c \"$1\" -- \"$2\""
    };
    let ex = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            script,
            "_",
            (al_wrap((cap + 1))).to_string(),
            (if (fdn.len() > 0) { fdn } else { p })
        ],
        ""
    );
    let out = nth(1, ex);
    if (!(nth(0, ex) == 0)) {
        cons(None, concat("cannot read input ", p, ": ", xac_trim(nth(2, ex))))
    } else if (out.len() > cap) {
        cons(None, concat("input ", p, " exceeds ", cap.to_string(), " byte limit"))
    } else {
        cons(true, out)
    }
}

/// -> (ok . #(opts tmpdir file-st)) | (nil . (msg . tmpdir))
/// Snapshot any non-regular stream inputs referenced by the listed CLI option keys into private temp files,
/// returning any cached stat tuple for ordinary --file paths separately so opts stays pure CLI flags.
// !caps: (!fs !exec !try)
pub fn xac_mat_keys(keys: XacStrlist, opts: XacOpts, td: Val) -> XacResult<Val> {
    xac_mat_keys_seen(keys, opts, td, HashMap::new(), None)
}

/// seen: map from normalized stream key to snapshot path so each distinct stream is read once
/// and shared by every option that names it (a pipe cannot be read twice).
// !caps: (!fs !exec !try)
pub fn xac_mat_keys_seen(keys: XacStrlist, opts: XacOpts, td: Val, seen: XacStrmap, file_st: Val) -> XacResult<Val> {
    if keys.is_none() {
        cons(true, vec![opts, td, file_st])
    } else {
        let k = head(keys);
        let p = opts.get(k);
        let sres = if ((!p.is_none()) && stringp(p) && (p.len() > 0)) {
            xac_stream_fd_with_stat(p)
        } else {
            cons(None, None)
        };
        let fdn = head(sres);
        let st = tail(sres);
        if fdn.is_none() {
            let fst1 = (if ((k == "file") && (!st.is_none())) { st } else { file_st });
            xac_mat_keys_seen(tail(keys), opts, td, seen, fst1)
        } else if seen.contains_key(xac_seen_key(p, fdn)) {
            xac_mat_keys_seen(tail(keys), xac_mat_note(k, p, map_put(opts, k, seen.get(xac_seen_key(p, fdn)))), td, seen, file_st)
        } else {
            xac_let_ok_with(
                e(cons(None, cons(e, td))),
                (bytes(xac_read_stream(p, fdn)))(dir((if td.is_none() { xac_mktemp_dir("xa_cli_in") } else { cons(true, td) }))),
                {
                    let dest = xac_path_join(dir, concat(k, ".in"));
                    let w = xa_try(
                        (|| {
                            bytes_write_file(bytes, dest, 384)
                        })
                    );
                    if al_eq(al_at(w, 0), sym("ok")) {
                        xac_mat_keys_seen(tail(keys), xac_mat_note(k, p, map_put(opts, k, dest)), dir, map_put(seen, xac_seen_key(p, fdn), dest), file_st)
                    } else {
                        cons(None, cons(concat("cannot snapshot input ", p), dir))
                    }
                }
            )
        }
    }
}

/// Remember the path the user typed (snapshot paths are temp files).
/// Normalize a stream path or numeric fd into a deduplication key so pipes are never read twice.
pub fn xac_seen_key(p: String, fdn: String) -> String {
    if (fdn.len() > 0) {
        concat("fd:", fdn)
    } else {
        p
    }
}

/// Record the original user-supplied path under 'orig-<key>' before replacing it with a temp snapshot path.
pub fn xac_mat_note(k: String, p: String, opts: XacOpts) -> XacOpts {
    map_put(opts, concat("orig-", k), p)
}

/// Return the user's original path label for an option key, falling back to its current value.
pub fn xac_orig_label(opts: XacOpts, k: String) -> Val {
    al_map_get_or(opts, concat("orig-", k), opts.get(k))
}

