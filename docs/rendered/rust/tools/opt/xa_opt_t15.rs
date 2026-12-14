// [Alien pure view (rust) | 82 fns, 0 structs | 0 effectful]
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

/// Wave-T15 reserves every declared name that starts with a space: Alien `|...|` symbols can begin with one, and the
/// checker's record encoding uses space-led names, so no user declaration may ever spell one.
pub fn xao_t15_space_name_p(s: String) -> bool {
    ((s.len() > 0) && (al_at(s, 0) == 32))
}

/// Keyword symbols (`:where`, `:type`, `:opt`, `:host`) are never type parameters, trait names or type names.
pub fn xao_t15_kw_sym_p(x: Val) -> bool {
    if al_truthy(&(xao_non_nil_sym_p(x))) {
        {
            let s = x.to_string();
            ((s.len() > 0) && (al_at(s, 0) == 58))
        }
    } else {
        None
    }
}

/// Case-folded name test used for the reserved Wave-T15 heads and keywords.
// local
fn xao_t15_sym_is_p(x: Val, name: String) -> bool {
    if al_truthy(&(xao_non_nil_sym_p(x))) {
        (string_downcase(x.to_string()) == name)
    } else {
        None
    }
}

/// Recognize the `record` / `!record` type heads of a structural record type.
pub fn xao_t15_rec_head_p(x: Val) -> bool {
    al_or(xao_t15_sym_is_p(x, "record"), || xao_t15_sym_is_p(x, "!record"))
}

/// Shared Wave-T15 parameterized-impl rule (design 2.2): `(impl X Y ...)` is parameterized iff Y is a proper list whose
/// head is a symbol that is neither a def-family head nor a keyword, so `(impl (Seq str) (:type Elem i64) ...)` and
/// `(impl (T i64) (def- ...))` stay concrete while `(impl (a) (Seq (list a)) ...)` is parameterized.
pub fn xao_t15_pimpl_shape_p(f: Val) -> bool {
    if pairp(f) {
        if al_truthy(&(xao_proper_list_p(f))) {
            if (xao_proper_list_len(f) >= 3) {
                {
                    let y = nth(2, f);
                    if pairp(y) {
                        if al_truthy(&(xao_proper_list_p(y))) {
                            if al_truthy(&(xao_non_nil_sym_p(head(y)))) {
                                ((!al_truthy(&(xao_defun_head_p(head(y))))) && (!al_truthy(&(xao_t15_kw_sym_p(head(y))))))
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

/// A trait, impl-variable or type-parameter symbol: a trait name that is also not a keyword.
pub fn xao_t15_tvar_p(x: Val) -> bool {
    (if al_truthy(&(xao_trait_name_p(x))) { (!al_truthy(&(xao_t15_kw_sym_p(x)))) } else { None })
}

/// Validate a list of distinct type variables, at least `min` long.
// local
fn xao_t15_tvars_ok_p(xs: Val, seen: XaoStrSet, n: i64, min_2: i64) -> bool {
    if xs.is_none() {
        (n >= min_2)
    } else if (!pairp(xs)) {
        None
    } else if (!al_truthy(&(xao_t15_tvar_p(head(xs))))) {
        None
    } else {
        let low = string_downcase(head(xs).to_string());
        if seen.contains_key(low) {
            None
        } else {
            xao_t15_tvars_ok_p(tail(xs), map_put(seen, low, true), al_wrap((n + 1)), min_2)
        }
    }
}

/// An impl target position: a non-keyword, non-space-led type name or a symbol-headed type application.
// local
fn xao_t15_impl_target_ok_p(ty: Val) -> bool {
    if al_truthy(&(xao_non_nil_sym_p(ty))) {
        ((!al_truthy(&(xao_t15_kw_sym_p(ty)))) && (!al_truthy(&(xao_t15_space_name_p(ty.to_string())))))
    } else {
        if al_truthy(&(xao_impl_type_expr_ok_p(ty))) {
            if al_truthy(&(xao_t15_impl_target_ok_p(head(ty)))) {
                (!al_truthy(&(xao_t15_rec_head_p(head(ty)))))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Validate every impl target position of an N-ary `(Trait T1 ... Tn)` head.
// local
fn xao_t15_impl_targets_ok_p(ts: Val, n: i64) -> bool {
    if ts.is_none() {
        (n >= 1)
    } else if (!pairp(ts)) {
        None
    } else if al_truthy(&(xao_t18b_eff_arg_p(head(ts)))) {
        (if (n >= 1) { xao_t18b_eff_tail_p(ts) } else { None })
    } else if al_truthy(&(xao_t15_impl_target_ok_p(head(ts)))) {
        xao_t15_impl_targets_ok_p(tail(ts), al_wrap((n + 1)))
    } else {
        None
    }
}

/// An N-ary impl head `(Trait T1 ... Tn)` with N >= 1 well-formed target positions.
pub fn xao_t15_impl_head_ok_p(h: Val) -> bool {
    if pairp(h) {
        if al_truthy(&(xao_proper_list_p(h))) {
            if al_truthy(&(xao_t15_tvar_p(head(h)))) {
                xao_t15_impl_targets_ok_p(tail(h), 0)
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

/// Validate a parameterized impl's variable declarations: bare `a` or `(a Trait ...)`, pairwise distinct, at least one.
// local
fn xao_t15_pimpl_decls_ok_p(ds: Val, seen: XaoStrSet, n: i64) -> bool {
    if ds.is_none() {
        (n > 0)
    } else if (!pairp(ds)) {
        None
    } else {
        let d = head(ds);
        let v = (if pairp(d) { head(d) } else { d });
        if ((!al_truthy(&(xao_t15_tvar_p(v)))) ||
            (pairp(d) && (!al_truthy(&(xao_fn_hdr_constraint_p(d))))) ||
            seen.contains_key(string_downcase(v.to_string()))) {
            None
        } else {
            xao_t15_pimpl_decls_ok_p(tail(ds), map_put(seen, string_downcase(v.to_string()), true), al_wrap((n + 1)))
        }
    }
}

/// Wave-T15 parameterized impl `(impl (tpdecl ...) (Trait P1 ... Pn) member ...)`.
pub fn xao_t15_pimpl_form_p(f: Val) -> bool {
    if pairp(f) {
        if al_eq(head(f), sym("impl")) {
            if al_truthy(&(xao_t15_pimpl_shape_p(f))) {
                if al_truthy(&(al_or(
                        xao_t15_pimpl_decls_ok_p(head(tail(f)), HashMap::new(), 0),
                        || xao_fn_hdr_valid_p(cons(sym("impl"), head(tail(f))))
                    ))) {
                    xao_t15_impl_head_ok_p(nth(2, f))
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

/// Wave-T15 concrete impl `(impl (Trait T1 ... Tn) member ...)`, N >= 1, never the parameterized shape.
pub fn xao_t15_cimpl_form_p(f: Val) -> bool {
    if pairp(f) {
        if al_eq(head(f), sym("impl")) {
            if al_truthy(&(xao_proper_list_p(f))) {
                if (xao_proper_list_len(f) >= 2) {
                    if (!al_truthy(&(xao_t15_pimpl_shape_p(f)))) {
                        xao_t15_impl_head_ok_p(head(tail(f)))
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

/// One `(:type Name Bound ...)` associated type declaration of a trait body, with a non-reserved member name.
pub fn xao_t15_assoc_decl_p(m: Val) -> bool {
    if pairp(m) {
        if al_truthy(&(xao_proper_list_p(m))) {
            if al_truthy(&(xao_t15_sym_is_p(head(m), ":type"))) {
                if pairp(tail(m)) {
                    if al_truthy(&(xao_t15_tvar_p(head(tail(m))))) {
                        xao_t15_tvars_ok_p(tail(tail(m)), HashMap::new(), 0, 0)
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

/// Every keyword-headed trait body entry must be a well-formed associated type declaration; `:super` options and
/// method specs are left to the existing member walkers.
// local
fn xao_t15_trait_body_ok_p(ms: Val) -> bool {
    if ms.is_none() {
        true
    } else if (!pairp(ms)) {
        None
    } else if al_truthy(&(xao_trait_super_kw_p(head(ms)))) {
        xao_t15_trait_body_ok_p((if pairp(tail(ms)) { tail(tail(ms)) } else { None }))
    } else if (pairp(head(ms)) && al_truthy(&(xao_t15_kw_sym_p(head(head(ms)))))) {
        if al_truthy(&(xao_t15_assoc_decl_p(head(ms)))) {
            xao_t15_trait_body_ok_p(tail(ms))
        } else {
            None
        }
    } else {
        xao_t15_trait_body_ok_p(tail(ms))
    }
}

/// Wave-T15 trait declaration `(trait (Name tp1 ... tpN) entry ...)`, N >= 1 distinct type parameters.
pub fn xao_t15_trait_form_p(f: Val) -> bool {
    if pairp(f) {
        if al_eq(head(f), sym("trait")) {
            if al_truthy(&(xao_proper_list_p(f))) {
                if (xao_proper_list_len(f) >= 2) {
                    if pairp(head(tail(f))) {
                        if al_truthy(&(xao_proper_list_p(head(tail(f))))) {
                            if al_truthy(&(xao_t15_tvar_p(head(head(tail(f)))))) {
                                if al_truthy(&(xao_t18b_trait_params_ok_p(tail(head(tail(f))), HashMap::new(), None))) {
                                    xao_t15_trait_body_ok_p(tail(tail(f)))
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
        } else {
            None
        }
    } else {
        None
    }
}

/// Header entries before `:where` (the type, constrained and effect parameters).
pub fn xao_t15_hdr_pre(xs: Vec<Val>) -> Vec<Val> {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xao_t15_sym_is_p(head(xs), ":where"))) {
        None
    } else {
        cons(head(xs), xao_t15_hdr_pre(tail(xs)))
    }
}

/// Header entries after `:where`, or nil when the header has no `:where` tail.
pub fn xao_t15_hdr_where(xs: Vec<Val>) -> Vec<Val> {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xao_t15_sym_is_p(head(xs), ":where"))) {
        if pairp(tail(xs)) {
            tail(xs)
        } else {
            vec![sym(":where")]
        }
    } else {
        xao_t15_hdr_where(tail(xs))
    }
}

/// True when a header tail contains a `:where` marker.
pub fn xao_t15_hdr_has_where_p(xs: Vec<Val>) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xao_t15_sym_is_p(head(xs), ":where"))) {
        true
    } else {
        xao_t15_hdr_has_where_p(tail(xs))
    }
}

/// A type argument of a `:where` constraint: a non-keyword, non-space-led symbol or a symbol-headed type form.
// local
fn xao_t15_ctype_ok_p(ty: Val) -> bool {
    if al_truthy(&(xao_non_nil_sym_p(ty))) {
        ((!al_truthy(&(xao_t15_kw_sym_p(ty)))) && (!al_truthy(&(xao_t15_space_name_p(ty.to_string())))))
    } else if (pairp(ty) && al_truthy(&(xao_proper_list_p(ty))) && al_truthy(&(xao_non_nil_sym_p(head(ty))))) {
        (!al_truthy(&(xao_t15_kw_sym_p(head(ty)))))
    } else {
        None
    }
}

/// Validate every argument of a constraint.
// local
fn xao_t15_ctypes_ok_p(ts: Val, n: i64) -> bool {
    if ts.is_none() {
        (n >= 1)
    } else if (!pairp(ts)) {
        None
    } else if al_truthy(&(xao_t15_ctype_ok_p(head(ts)))) {
        xao_t15_ctypes_ok_p(tail(ts), al_wrap((n + 1)))
    } else {
        None
    }
}

/// Trait or associated type name of a constraint head: a plain name or a module-qualified `M/Name` (design 2.8).
// local
fn xao_t15_chead_p(x: Val) -> bool {
    if al_truthy(&(xao_non_nil_sym_p(x))) {
        if (!(al_eq(x, true))) {
            {
                let s = x.to_string();
                (
                    (s.len() > 0) &&
                    ((!(al_at(s, 0) == 32)) && ((!(al_at(s, 0) == 58)) && (!(al_at(s, 0) == 33))))
                )
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// One `:where` constraint: `(Trait T1 ... Tn)` or an equality `(= (Assoc T ...) T)`.
pub fn xao_t15_constraint_ok_p(c: Val) -> bool {
    if pairp(c) {
        if al_truthy(&(xao_proper_list_p(c))) {
            if al_truthy(&(xao_t15_sym_is_p(head(c), "="))) {
                if al_truthy(&(xao_list_len_eq(c, 3))) {
                    if pairp(head(tail(c))) {
                        if al_truthy(&(xao_proper_list_p(head(tail(c))))) {
                            if al_truthy(&(xao_t15_chead_p(head(head(tail(c)))))) {
                                if al_truthy(&(xao_t15_ctypes_ok_p(tail(head(tail(c))), 0))) {
                                    xao_t15_ctype_ok_p(nth(2, c))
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
                if al_truthy(&(xao_t15_chead_p(head(c)))) {
                    xao_t18b_trait_args_ok_p(tail(c), xao_t15_ctype_ok_p, None)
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

/// Validate a non-empty `:where` tail (an empty one, or any non-constraint entry, is rejected).
// local
fn xao_t15_constraints_ok_p(cs: Val, n: i64) -> bool {
    if cs.is_none() {
        (n > 0)
    } else if (!pairp(cs)) {
        None
    } else if al_truthy(&(xao_t15_constraint_ok_p(head(cs)))) {
        xao_t15_constraints_ok_p(tail(cs), al_wrap((n + 1)))
    } else {
        None
    }
}

/// Validate the `:where` part of a header tail: absent, or present with at least one constraint and at least one
/// header type parameter before it.
pub fn xao_t15_hdr_where_ok_p(xs: Vec<Val>) -> bool {
    if (!al_truthy(&(xao_t15_hdr_has_where_p(xs)))) {
        true
    } else {
        if pairp(xao_t15_hdr_pre(xs)) {
            xao_t15_constraints_ok_p(xao_t15_hdr_where(xs), 0)
        } else {
            None
        }
    }
}

/// Most record types one annotation may nest before it is rejected (design 4.1).
pub fn xao_t15_max_rec_depth() -> Val {
    16
}

/// Record nesting depth of a type form, counted through every subform and capped one past the limit.
pub fn xao_t15_rec_depth(ty: Val, d: i64) -> i64 {
    if (d > xao_t15_max_rec_depth()) {
        d
    } else if (!pairp(ty)) {
        d
    } else {
        let d1 = (if al_truthy(&(xao_t15_rec_head_p(head(ty)))) { al_wrap((d + 1)) } else { d });
        xao_t15_rec_depth_list(tail(ty), d1, d1)
    }
}

/// Maximum nesting depth over a list of subforms.
// local
fn xao_t15_rec_depth_list(xs: Val, d: i64, best: i64) -> i64 {
    if (!pairp(xs)) {
        best
    } else {
        let dx = xao_t15_rec_depth(head(xs), d);
        xao_t15_rec_depth_list(tail(xs), d, (if (dx > best) { dx } else { best }))
    }
}

/// A record key: a keyword symbol with at least one byte after the colon.
pub fn xao_t15_rec_key_p(k: Val) -> bool {
    if al_truthy(&(xao_t15_kw_sym_p(k))) {
        ((k.to_string().len() > 1) && (!(al_truthy(&(xao_t15_sym_is_p(k, ":opt"))))))
    } else {
        None
    }
}

/// Split and validate the entries of `(record field ... [&open [r]])` into the list of field types, or `'bad`.
/// Keys are distinct after case folding, `&open` comes last with at most one row variable, which must be a header
/// type parameter in `tpset`.
pub fn xao_t15_rec_field_types(fs: Vec<Val>, seen: XaoStrSet, tpset: Val, acc: Vec<Val>) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else if (!pairp(fs)) {
        sym("bad")
    } else if al_truthy(&(xao_t15_sym_is_p(head(fs), "&open"))) {
        if tail(fs).is_none() {
            reverse(acc)
        } else if (pairp(tail(fs)) &&
            tail(tail(fs)).is_none() &&
            al_truthy(&(xao_t15_tvar_p(head(tail(fs))))) &&
            (!tpset.is_none()) &&
            tpset.contains_key(string_downcase(head(tail(fs)).to_string()))) {
            reverse(acc)
        } else {
            sym("bad")
        }
    } else {
        let f = head(fs);
        let ok_shape = if pairp(f) {
            if al_truthy(&(xao_proper_list_p(f))) {
                if al_truthy(&(xao_t15_rec_key_p(head(f)))) {
                    al_or(
                        if al_truthy(&(xao_list_len_eq(f, 2))) {
                            (!al_truthy(&(xao_t15_kw_sym_p(head(tail(f))))))
                        } else {
                            None
                        },
                        || if al_truthy(&(xao_list_len_eq(f, 3))) {
                            if al_truthy(&(xao_t15_sym_is_p(head(tail(f)), ":opt"))) {
                                (!(al_truthy(&(xao_t15_kw_sym_p(nth(2, f))))))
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
        };
        let low = (if al_truthy(&(ok_shape)) { string_downcase(head(f).to_string()) } else { "" });
        if ((!al_truthy(&(ok_shape))) || seen.contains_key(low)) {
            sym("bad")
        } else {
            xao_t15_rec_field_types(tail(fs), map_put(seen, low, true), tpset, cons((if al_truthy(&(xao_list_len_eq(f, 2))) { head(tail(f)) } else { nth(2, f) }), acc))
        }
    }
}

/// Validate a record application for xao-type-expr-app-step: returns the field types to push (possibly nil) or
/// `'bad`. `!record` is a top-level-only uniqueness form, exactly like `!map`.
pub fn xao_t15_rec_app_fields(expr: Val, intarg: Val, tpset: Val) -> Val {
    if (al_truthy(&(xao_t15_sym_is_p(head(expr), "!record"))) && (!intarg.is_none())) {
        sym("bad")
    } else if (xao_t15_rec_depth(expr, 0) > xao_t15_max_rec_depth()) {
        sym("bad")
    } else {
        xao_t15_rec_field_types(tail(expr), HashMap::new(), tpset, None)
    }
}

/// Most type nodes one taint scan visits before it gives up and taints (fail closed).
// local
fn xao_t15_taint_budget() -> Val {
    4096
}

/// The alias-map key under which a declared associated type name is registered for taint purposes. Space-led keys
/// can never collide with a declared type (those names are rejected).
pub fn xao_t15_assoc_key(s: String) -> String {
    concat(" assoc:", s)
}

/// Last `/`-separated segment of a lowercased name, so `m/elem` and an import alias `q/elem` resolve like `elem`.
// local
fn xao_t15_name_tail(s: String, i: i64, start: i64) -> String {
    if (i >= s.len()) {
        (&s[start..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else if (al_at(s, i) == 47) {
        xao_t15_name_tail(s, al_wrap((i + 1)), al_wrap((i + 1)))
    } else {
        xao_t15_name_tail(s, al_wrap((i + 1)), start)
    }
}

/// True when a type head or bare type name is a declared associated type, so the type is a projection.
pub fn xao_t15_assoc_name_p(x: Val, aliases: Val) -> bool {
    if al_truthy(&(xao_non_nil_sym_p(x))) {
        if (!aliases.is_none()) {
            {
                let s = string_downcase(x.to_string());
                (
                    aliases.contains_key(xao_t15_assoc_key(s)) ||
                    aliases.contains_key(xao_t15_assoc_key(xao_t15_name_tail(s, 0, 0)))
                )
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Explicit-stack scan over `(type . alias-scope)` pairs. Mode `'taint`: does a type mention `int`/`num` or an
/// associated type (anywhere, so `(? (Elem c))` and `(list Elem)` count)? Mode `'rec`: does it reach a structural
/// record? Mode `'assoc`: does it mention an associated type anywhere? Aliases are followed in their defining module's scope and struct/data definitions through their field
/// specs (so a generic `(Box num)` whose field is `(record (:v a))` is seen). Exhausting the budget answers t, so a
/// pathological annotation can only block rewrites.
// local
fn xao_t15_scan(stk: Vec<Val>, mode: Symbol, visiting: XaoStrSet, budget: i64) -> bool {
    if stk.is_none() {
        None
    } else if (budget <= 0) {
        true
    } else {
        let e = head(head(stk));
        let al = tail(head(stk));
        let rem = tail(stk);
        if pairp(e) {
            if (al_eq(mode, sym("rec")) && al_truthy(&(xao_t15_rec_head_p(head(e))))) {
                true
            } else if (al_truthy(&(member(mode, vec![sym("taint"), sym("assoc")]))) &&
                al_truthy(&(xao_t15_assoc_name_p(head(e), al)))) {
                true
            } else {
                xao_t15_scan(cons(cons(head(e), al), cons(cons(tail(e), al), rem)), mode, visiting, al_wrap((budget - 1)))
            }
        } else if al_truthy(&(xao_non_nil_sym_p(e))) {
            let s = string_downcase(e.to_string());
            if (al_eq(mode, sym("taint")) &&
                ((s == "int") || (s == "integer") || (s == "num") || (s == "number"))) {
                true
            } else if (al_truthy(&(member(mode, vec![sym("taint"), sym("assoc")]))) &&
                al_truthy(&(xao_t15_assoc_name_p(e, al)))) {
                true
            } else if ((!al.is_none()) && al.contains_key(s) && (!visiting.contains_key(s))) {
                let entry = al.get(s);
                let eal = if ((entry.len() > 3) &&
                        vecp(entry) &&
                        (!(symbolp(al_at(entry, 3)))) &&
                        (!((al_at(entry, 3)).is_none()))) {
                    al_at(entry, 3)
                } else {
                    al
                };
                xao_t15_scan(cons(cons(al_at(entry, 2), eal), rem), mode, map_put(visiting, s, true), al_wrap((budget - 1)))
            } else {
                xao_t15_scan(rem, mode, visiting, al_wrap((budget - 1)))
            }
        } else {
            xao_t15_scan(rem, mode, visiting, al_wrap((budget - 1)))
        }
    }
}

/// Taint scan of a list of types under one alias map (see xao-t15-scan).
// local
fn xao_t15_taint_scan(tys: Vec<Val>, aliases: Val, visiting: XaoStrSet, budget: i64) -> bool {
    xao_t15_scan(xao_t15_scoped(tys, aliases, None), sym("taint"), visiting, budget)
}

/// Record-reachability scan of a list of types under one alias map (see xao-t15-scan).
// local
fn xao_t15_has_rec_scan(tys: Vec<Val>, aliases: Val, visiting: XaoStrSet, budget: i64) -> bool {
    xao_t15_scan(xao_t15_scoped(tys, aliases, None), sym("rec"), visiting, budget)
}

/// Pair every type with an alias scope.
// local
fn xao_t15_scoped(tys: Val, al: Val, acc: Val) -> Val {
    if (!pairp(tys)) {
        reverse(acc)
    } else {
        xao_t15_scoped(tail(tys), al, cons(cons(head(tys), al), acc))
    }
}

/// Collect the bound types of a generic alias substitution, so a record body reached through `(Box int)` also sees
/// the `int` bound to its parameter.
// local
fn xao_t15_subst_vals(subst: Val) -> Vec<Val> {
    if (subst.is_none() || (!mapp(subst))) {
        None
    } else {
        xao_t15_subst_vals_loop(map_keys(subst), subst, None)
    }
}

/// Loop of xao-t15-subst-vals.
// local
fn xao_t15_subst_vals_loop(ks: Val, subst: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xao_t15_subst_vals_loop(tail(ks), subst, cons(subst.get(head(ks)), acc))
    }
}

/// Wave-T15 kind of a declared annotation: `'num` when it is an associated type projection (or a bare associated type
/// name) or when it reaches a record whose fields may hold an `int`/`num`, else nil. Field reads (`get` of a record)
/// carry no type of their own in the optimizer, so the whole binder fails closed instead.
pub fn xao_t15_decl_kind(ty: Val, subst: Val, aliases: Val) -> Val {
    if al_truthy(&(xao_t15_assoc_name_p((if pairp(ty) { head(ty) } else { ty }), aliases))) {
        sym("num")
    } else if al_truthy(&(xao_t15_scan(vec![cons(ty, aliases)], sym("assoc"), HashMap::new(), xao_t15_taint_budget()))) {
        sym("num")
    } else if (!(al_truthy(&(xao_t15_has_rec_scan(vec![ty], aliases, HashMap::new(), xao_t15_taint_budget()))))) {
        None
    } else if al_truthy(&(xao_t15_taint_scan(cons(ty, xao_t15_subst_vals(subst)), aliases, HashMap::new(), xao_t15_taint_budget()))) {
        sym("num")
    } else {
        None
    }
}

/// Register the associated type names of one trait body (bare and module-qualified) in an alias map.
// local
fn xao_t15_reg_assoc_members(ms: Val, mpfx: String, aliases: Val) -> Val {
    if (!pairp(ms)) {
        aliases
    } else if al_truthy(&(xao_t15_assoc_decl_p(head(ms)))) {
        let s = string_downcase(head(tail(head(ms))).to_string());
        let a1 = map_put(aliases, xao_t15_assoc_key(s), vec![sym("alias"), None, sym("num")]);
        let a2 = if (mpfx == "") {
            a1
        } else {
            map_put(a1, xao_t15_assoc_key(concat(mpfx, "/", s)), vec![sym("alias"), None, sym("num")])
        };
        xao_t15_reg_assoc_members(tail(ms), mpfx, a2)
    } else {
        xao_t15_reg_assoc_members(tail(ms), mpfx, aliases)
    }
}

/// Register every associated type declared by any trait of a program, module bodies included, so a projection
/// anywhere (bare, qualified or imported) is recognized and tainted.
pub fn xao_t15_reg_assoc(forms: Val, mpfx: String, aliases: Val) -> Val {
    if (!pairp(forms)) {
        aliases
    } else {
        let f = head(forms);
        if (pairp(f) && al_eq(head(f), sym("trait")) && al_truthy(&(xao_proper_list_p(f)))) {
            xao_t15_reg_assoc(tail(forms), mpfx, xao_t15_reg_assoc_members(tail(tail(f)), mpfx, aliases))
        } else if (pairp(f) &&
            al_eq(head(f), sym("module")) &&
            pairp(tail(f)) &&
            symbolp(head(tail(f))) &&
            al_truthy(&(xao_proper_list_p(f)))) {
            xao_t15_reg_assoc(tail(forms), mpfx, xao_t15_reg_assoc(tail(tail(f)), string_downcase(head(tail(f)).to_string()), aliases))
        } else {
            xao_t15_reg_assoc(tail(forms), mpfx, aliases)
        }
    }
}

/// A declaration head whose name is space-led (struct, data, type, defstruct).
// local
fn xao_t15_space_decl_p(f: Val) -> bool {
    if pairp(f) {
        if al_truthy(&(member(head(f), vec![sym("struct"), sym("defstruct"), sym("data"), sym("type"), sym("newtype")]))) {
            if pairp(tail(f)) {
                {
                    let h = (if pairp(head(tail(f))) { head(head(tail(f))) } else { head(tail(f)) });
                    (if al_truthy(&(xao_non_nil_sym_p(h))) { xao_t15_space_name_p(h.to_string()) } else { None })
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

/// True when a program holds a trait or impl the optimizer cannot read (its method names would then fail to shadow
/// same-named builtins) or a reserved space-led declaration: the guarded entry keeps such a program verbatim.
pub fn xao_t15_unsafe_forms_p(forms: Val) -> bool {
    if (!pairp(forms)) {
        None
    } else {
        let f = head(forms);
        if (!pairp(f)) {
            xao_t15_unsafe_forms_p(tail(forms))
        } else if (al_eq(head(f), sym("trait")) && (!al_truthy(&(xao_opt_trait_form_p(f))))) {
            true
        } else if (al_eq(head(f), sym("impl")) &&
            (!al_truthy(&(xao_opt_impl_form_p(f)))) &&
            (!al_truthy(&(xao_opt_param_impl_form_p(f))))) {
            true
        } else if al_truthy(&(xao_t15_space_decl_p(f))) {
            true
        } else if (al_eq(head(f), sym("module")) &&
            pairp(tail(f)) &&
            al_truthy(&(xao_proper_list_p(f))) &&
            al_truthy(&(xao_t15_unsafe_forms_p(tail(tail(f)))))) {
            true
        } else {
            xao_t15_unsafe_forms_p(tail(forms))
        }
    }
}

/// Builtin names the law relies on; any lexical or top-level shadowing of one disables the law at that point.
pub fn xao_t15_litget_names() -> Val {
    vec![
        sym("get"),
        sym("map-get"),
        sym("map"),
        sym("make-map"),
        sym("map-put"),
        sym("put"),
        sym("quote")
    ]
}

/// True when any law builtin is shadowed in `shadow`.
// local
fn xao_t15_litget_shadowed_p(shadow: Val) -> bool {
    xao_t15_any_shadowed_p(xao_t15_litget_names(), shadow)
}

/// Loop of xao-t15-litget-shadowed-p.
// local
fn xao_t15_any_shadowed_p(ns: Val, shadow: Val) -> bool {
    if ns.is_none() {
        None
    } else if shadow.contains_key(head(ns)) {
        true
    } else {
        xao_t15_any_shadowed_p(tail(ns), shadow)
    }
}

/// A literal key: `(quote s)` of a non-nil, non-t symbol; its runtime identity is the case-folded name.
pub fn xao_t15_lit_key_p(k: Val) -> bool {
    if pairp(k) {
        if al_eq(head(k), sym("quote")) {
            if al_truthy(&(xao_list_len_eq(k, 2))) {
                if al_truthy(&(xao_non_nil_sym_p(head(tail(k))))) {
                    (!(al_eq(head(tail(k)), true)))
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

/// Runtime identity of a literal key: the reader interns symbols case-folded, so `':A` and `':a` are one key.
pub fn xao_t15_lit_key_name(k: Val) -> String {
    string_downcase(head(tail(k)).to_string())
}

/// Tail-recursively flatten nested `put`/`map-put` chains onto a literal map base in O(N) time.
// local
fn xao_t15_litmap_entries_loop(m: Val, tail_2: Val) -> Val {
    if (!(pairp(m) && al_truthy(&(xao_proper_list_p(m))))) {
        sym("bad")
    } else if (al_truthy(&(member(head(m), vec![sym("make-map"), sym("map")]))) && tail(m).is_none()) {
        tail_2
    } else if al_eq(head(m), sym("map")) {
        let ps = xao_t15_litmap_pairs(tail(m), None);
        if al_eq(ps, sym("bad")) {
            sym("bad")
        } else {
            xao_append_fast(ps, tail_2)
        }
    } else if (al_truthy(&(member(head(m), vec![sym("map-put"), sym("put")]))) &&
        al_truthy(&(xao_list_len_eq(m, 4))) &&
        al_truthy(&(xao_t15_lit_key_p(nth(2, m))))) {
        xao_t15_litmap_entries_loop(head(tail(m)), cons(cons(nth(2, m), nth(3, m)), tail_2))
    } else {
        sym("bad")
    }
}

/// Flatten a literal map construction into an ordered `((key . value) ...)` list, or `'bad`: `(map 'k v ...)` with
/// an even argument count, `(make-map)`, `(map)`, and `map-put` / `put` chains over one of those.
pub fn xao_t15_litmap_entries(m: Val) -> Val {
    xao_t15_litmap_entries_loop(m, None)
}

/// Pair up the arguments of a `map` literal, every key a literal key.
// local
fn xao_t15_litmap_pairs(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (pairp(xs) && pairp(tail(xs)) && al_truthy(&(xao_t15_lit_key_p(head(xs))))) {
        xao_t15_litmap_pairs(tail(tail(xs)), cons(cons(head(xs), head(tail(xs))), acc))
    } else {
        sym("bad")
    }
}

/// True when no two entries share a runtime key.
// local
fn xao_t15_keys_distinct_p(es: Val, seen: XaoStrSet) -> bool {
    if es.is_none() {
        true
    } else if seen.contains_key(xao_t15_lit_key_name(head(head(es)))) {
        None
    } else {
        xao_t15_keys_distinct_p(tail(es), map_put(seen, xao_t15_lit_key_name(head(head(es))), true))
    }
}

/// True when every value other than the selected key's is pure and total, so dropping it is unobservable.
// local
fn xao_t15_others_droppable_p(es: Val, kn: String, shadow: Val, int_vars: Val, impure_fns: Val) -> bool {
    if es.is_none() {
        true
    } else if (xao_t15_lit_key_name(head(head(es))) == kn) {
        xao_t15_others_droppable_p(tail(es), kn, shadow, int_vars, impure_fns)
    } else if (al_truthy(&(xao_pure_expr_sh_p(tail(head(es)), shadow, impure_fns))) &&
        al_truthy(&(xao_total_expr_p(tail(head(es)), shadow, int_vars)))) {
        xao_t15_others_droppable_p(tail(es), kn, shadow, int_vars, impure_fns)
    } else {
        None
    }
}

/// Value stored under a runtime key name, or `'absent`.
// local
fn xao_t15_entry_for(es: Val, kn: String) -> Val {
    if es.is_none() {
        sym("absent")
    } else if (xao_t15_lit_key_name(head(head(es))) == kn) {
        tail(head(es))
    } else {
        xao_t15_entry_for(tail(es), kn)
    }
}

/// Rewrite one candidate redex `(get M 'k)` / `(map-get M 'k)`: the selected value when every law condition holds,
/// else `'none`. Absent keys are never folded.
pub fn xao_t15_litget_step(e: Val, shadow: Val, int_vars: Val, impure_fns: Val) -> Val {
    if (!(pairp(e) &&
        al_truthy(&(member(head(e), vec![sym("get"), sym("map-get")]))) &&
        al_truthy(&(xao_list_len_eq(e, 3))) &&
        al_truthy(&(xao_t15_lit_key_p(nth(2, e)))) &&
        (!al_truthy(&(xao_t15_litget_shadowed_p(shadow)))))) {
        sym("none")
    } else {
        let es = xao_t15_litmap_entries(head(tail(e)));
        let kn = xao_t15_lit_key_name(nth(2, e));
        if al_eq(es, sym("bad")) {
            sym("none")
        } else if (!(al_truthy(&(xao_t15_keys_distinct_p(es, HashMap::new()))))) {
            sym("none")
        } else if al_eq(xao_t15_entry_for(es, kn), sym("absent")) {
            sym("none")
        } else if (!(al_truthy(&(xao_t15_others_droppable_p(es, kn, shadow, int_vars, impure_fns))))) {
            sym("none")
        } else {
            xao_t15_entry_for(es, kn)
        }
    }
}

/// Binder symbols of a `let`/`let*`/`par-let` binding list.
// local
fn xao_t15_let_binders(bs: Val, shadow: Val) -> Val {
    if (!pairp(bs)) {
        shadow
    } else {
        let s = xao_bind_var_sym(head(bs));
        xao_t15_let_binders(tail(bs), (if al_truthy(&(xao_non_nil_sym_p(s))) { map_put(shadow, s, true) } else { shadow }))
    }
}

/// Every symbol bound by a `match` pattern (including record puns and default binders), entered as `'type`:
/// it shadows a builtin of that name without trusting it as a value.
// local
fn xao_t15_pat_syms(p: Val, shadow: Val) -> Val {
    xao_t15_add_type_syms(xao_collect_match_pat_vars(p, None), shadow)
}

/// Marks a list of bound symbols as `'type` in `shadow` for the literal-get pass.
// local
fn xao_t15_add_type_syms(vs: Val, shadow: Val) -> Val {
    if vs.is_none() {
        shadow
    } else {
        xao_t15_add_type_syms(tail(vs), map_put(shadow, head(vs), sym("type")))
    }
}

/// Marks bound pattern symbols across all clauses of a `match` as `'type` in `shadow`.
// local
fn xao_t15_cls_pat_syms(cls: Val, shadow: Val) -> Val {
    if (!pairp(cls)) {
        shadow
    } else {
        let cl = head(cls);
        xao_t15_cls_pat_syms(tail(cls), (if pairp(cl) { xao_t15_pat_syms(head(cl), shadow) } else { shadow }))
    }
}

/// Names a binding form introduces for its body (let binders, lambda / bind / mv-let parameters, match pattern
/// symbols), or nil for any other form.
pub fn xao_t15_binder_names(e: Val) -> Val {
    if (!(pairp(e) && pairp(tail(e)))) {
        None
    } else if al_truthy(&(member(head(e), vec![sym("let"), sym("let*"), sym("par-let")]))) {
        xao_t15_let_names(head(tail(e)), None)
    } else if al_truthy(&(member(head(e), vec![sym("lambda"), sym("bind"), sym("mv-let")]))) {
        xao_t15_param_names(head(tail(e)), None)
    } else if al_eq(head(e), sym("match")) {
        map_keys(xao_t15_cls_pat_syms(tail(tail(e)), HashMap::new()))
    } else {
        None
    }
}

/// Binder names of a let binding list.
// local
fn xao_t15_let_names(bs: Val, acc: Val) -> Val {
    if (!pairp(bs)) {
        acc
    } else {
        let s = xao_bind_var_sym(head(bs));
        xao_t15_let_names(tail(bs), (if al_truthy(&(xao_non_nil_sym_p(s))) { cons(s, acc) } else { acc }))
    }
}

/// Parameter names of a lambda / bind parameter list (type annotations are not names).
// local
fn xao_t15_param_names(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        acc
    } else {
        let s = xao_param_sym(head(ps));
        xao_t15_param_names(tail(ps), (if al_truthy(&(xao_non_nil_sym_p(s))) { cons(s, acc) } else { acc }))
    }
}

/// Integer facts in force inside a binding form's body: a rebound name loses its outer i64 fact.
pub fn xao_t15_form_iv(e: Val, int_vars: Val) -> Val {
    xao_intvars_del_syms(xao_t15_binder_names(e), int_vars)
}

/// Rewrite the forms of a list iteratively (O(1) stack across wide calls) under one shadow map and depth cap.
// local
fn xao_t15_lg_list_loop(xs: Val, orig: Val, shadow: Val, int_vars: Val, impure_fns: Val, depth: i64, acc: Val, cnt: i64) -> Val {
    if (!pairp(xs)) {
        cons((if (cnt == 0) { orig } else { reverse(acc) }), cnt)
    } else {
        let a = xao_t15_lg_expr_d(head(xs), shadow, int_vars, impure_fns, depth);
        xao_t15_lg_list_loop(tail(xs), orig, shadow, int_vars, impure_fns, depth, cons(head(a), acc), al_wrap((cnt + tail(a))))
    }
}

/// Rewrite the forms of a list under one shadow map, returning `(new-list . count)`.
// local
fn xao_t15_lg_list(xs: Val, shadow: Val, int_vars: Val, impure_fns: Val, depth: i64) -> Val {
    xao_t15_lg_list_loop(xs, xs, shadow, int_vars, impure_fns, depth, None, 0)
}

/// Rewrite the bodies of `match` clauses iteratively (O(1) stack across wide match forms), each under its pattern's binders.
// local
fn xao_t15_lg_clauses_loop(cls: Val, orig: Val, shadow: Val, int_vars: Val, impure_fns: Val, depth: i64, acc: Val, cnt: i64) -> Val {
    if (!pairp(cls)) {
        cons((if (cnt == 0) { orig } else { reverse(acc) }), cnt)
    } else {
        let cl = head(cls);
        let a = if (pairp(cl) && al_truthy(&(xao_proper_list_p(cl)))) {
            {
                let r = xao_t15_lg_list(tail(cl), xao_t15_pat_syms(head(cl), shadow), xao_intvars_del_syms(map_keys(xao_t15_pat_syms(head(cl), HashMap::new())), int_vars), impure_fns, depth);
                cons((if (tail(r) == 0) { cl } else { cons(head(cl), head(r)) }), tail(r))
            }
        } else {
            cons(cl, 0)
        };
        xao_t15_lg_clauses_loop(tail(cls), orig, shadow, int_vars, impure_fns, depth, cons(head(a), acc), al_wrap((cnt + tail(a))))
    }
}

/// Rewrite the bodies of `match` clauses, each under its pattern's binders.
// local
fn xao_t15_lg_clauses(cls: Val, shadow: Val, int_vars: Val, impure_fns: Val, depth: i64) -> Val {
    xao_t15_lg_clauses_loop(cls, cls, shadow, int_vars, impure_fns, depth, None, 0)
}

/// Rewrite a binding form whose binders (in `binder-part`) shadow names for the remaining subforms.
// local
fn xao_t15_lg_binding(e: Val, nskip: i64, sh2: Val, shadow: Val, int_vars: Val, impure_fns: Val, depth: i64) -> Val {
    let head_2 = xao_t15_take(e, nskip);
    let tailf = xao_t15_drop(e, nskip);
    let r = xao_t15_lg_list(tailf, sh2, int_vars, impure_fns, depth);
    if (tail(r) == 0) {
        cons(e, 0)
    } else {
        cons(xao_append_fast(head_2, head(r)), tail(r))
    }
}

/// First `n` elements of a list.
// local
fn xao_t15_take(xs: Val, n: i64) -> Val {
    if ((n <= 0) || (!pairp(xs))) {
        None
    } else {
        cons(head(xs), xao_t15_take(tail(xs), al_wrap((n - 1))))
    }
}

/// The list after its first `n` elements.
// local
fn xao_t15_drop(xs: Val, n: i64) -> Val {
    if ((n <= 0) || (!pairp(xs))) {
        xs
    } else {
        xao_t15_drop(tail(xs), al_wrap((n - 1)))
    }
}

/// Depth-bounded literal-get rewriter (capped at depth 512 so hostile deep ASTs stay untouched without stack overflow).
pub fn xao_t15_lg_expr_d(e: Val, shadow: Val, int_vars: Val, impure_fns: Val, depth: i64) -> Val {
    if (depth >= 512) {
        cons(e, 0)
    } else if (!(pairp(e) && al_truthy(&(xao_proper_list_p(e))))) {
        cons(e, 0)
    } else if (!symbolp(head(e))) {
        xao_t15_lg_list(e, shadow, int_vars, impure_fns, al_wrap((depth + 1)))
    } else if al_eq(head(e), sym("pack-dyn")) {
        xao_t18b_litget_pack_d(e, shadow, int_vars, impure_fns, al_wrap((depth + 1)))
    } else if al_truthy(&(xao_t15_lg_opaque_head_p(head(e)))) {
        cons(e, 0)
    } else if al_truthy(&(member(head(e), vec![sym("let"), sym("let*"), sym("par-let")]))) {
        if pairp(tail(e)) {
            xao_t15_lg_binding(e, 2, xao_t15_let_binders(head(tail(e)), shadow), shadow, xao_t15_form_iv(e, int_vars), impure_fns, al_wrap((depth + 1)))
        } else {
            cons(e, 0)
        }
    } else if al_eq(head(e), sym("lambda")) {
        if (pairp(tail(e)) && al_truthy(&(xao_proper_list_p(head(tail(e)))))) {
            xao_t15_lg_binding(e, 2, xao_shadow_add_params(head(tail(e)), shadow), shadow, xao_t15_form_iv(e, int_vars), impure_fns, al_wrap((depth + 1)))
        } else {
            cons(e, 0)
        }
    } else if al_truthy(&(member(head(e), vec![sym("bind"), sym("mv-let")]))) {
        if (pairp(tail(e)) && pairp(tail(tail(e))) && al_truthy(&(xao_proper_list_p(head(tail(e)))))) {
            xao_t15_lg_binding(e, 3, xao_shadow_add_params(head(tail(e)), shadow), shadow, xao_t15_form_iv(e, int_vars), impure_fns, al_wrap((depth + 1)))
        } else {
            cons(e, 0)
        }
    } else if al_eq(head(e), sym("match")) {
        if pairp(tail(e)) {
            let s = xao_t15_lg_expr_d(head(tail(e)), shadow, int_vars, impure_fns, al_wrap((depth + 1)));
            let c = xao_t15_lg_clauses(tail(tail(e)), shadow, int_vars, impure_fns, al_wrap((depth + 1)));
            if ((tail(s) == 0) && (tail(c) == 0)) {
                cons(e, 0)
            } else {
                cons(cons(sym("match"), cons(head(s), head(c))), al_wrap((tail(s) + tail(c))))
            }
        } else {
            cons(e, 0)
        }
    } else if shadow.contains_key(head(e)) {
        let r = xao_t15_lg_list(tail(e), shadow, int_vars, impure_fns, al_wrap((depth + 1)));
        if (tail(r) == 0) {
            cons(e, 0)
        } else {
            cons(cons(head(e), head(r)), tail(r))
        }
    } else {
        let v = xao_t15_litget_step(e, shadow, int_vars, impure_fns);
        if al_eq(v, sym("none")) {
            let r = xao_t15_lg_list(tail(e), shadow, int_vars, impure_fns, al_wrap((depth + 1)));
            if (tail(r) == 0) {
                cons(e, 0)
            } else {
                cons(cons(head(e), head(r)), tail(r))
            }
        } else {
            let r = xao_t15_lg_expr_d(v, shadow, int_vars, impure_fns, al_wrap((depth + 1)));
            cons(head(r), al_wrap((tail(r) + 1)))
        }
    }
}

/// Rewrite literal-get redexes bottom-up inside one expression, tracking the binders of `let`, `let*`, `par-let`,
/// `lambda`, `bind`, `mv-let` and `match`; quoted data and the forms the optimizer never enters are left alone.
/// Returns `(new-expr . count)`.
pub fn xao_t15_lg_expr(e: Val, shadow: Val, int_vars: Val, impure_fns: Val) -> Val {
    xao_t15_lg_expr_d(e, shadow, int_vars, impure_fns, 0)
}

/// Shadow map in force for the subforms of `e`: the outer map extended by every binder `e` introduces when it is a
/// binding form. The verifier uses it for all subforms; the rewriter never rewrites the subforms outside a binder's
/// scope (initializers, producers), so a verified rewrite always lies inside the scope this map describes.
pub fn xao_t15_form_shadow(e: Val, shadow: Val) -> Val {
    if (!(pairp(e) && pairp(tail(e)))) {
        shadow
    } else if al_truthy(&(member(head(e), vec![sym("let"), sym("let*"), sym("par-let")]))) {
        xao_t15_let_binders(head(tail(e)), shadow)
    } else if al_truthy(&(member(head(e), vec![sym("lambda"), sym("bind"), sym("mv-let")]))) {
        if al_truthy(&(xao_proper_list_p(head(tail(e))))) {
            xao_shadow_add_params(head(tail(e)), shadow)
        } else {
            shadow
        }
    } else if al_eq(head(e), sym("match")) {
        xao_t15_cls_pat_syms(tail(tail(e)), shadow)
    } else {
        shadow
    }
}

/// Heads whose subforms the literal-get rewriter never enters.
pub fn xao_t15_lg_opaque_head_p(h: Val) -> bool {
    (
        symbolp(h) &&
        (!((member(
            h,
            vec![
                sym("quote"),
                sym("quasiquote"),
                sym("unquote"),
                sym("unquote-splicing"),
                sym("->>"),
                sym("module"),
                sym("import"),
                sym("defvar"),
                sym("defmacro"),
                sym("recv-match"),
                sym("if-some"),
                sym("when-some"),
                sym("if-match"),
                sym("when-match")
            ]
        )).is_none()))
    )
}

/// Apply the literal-get law to a def body (a list of forms), returning `(new-body . count)`. The law is disabled
/// outright when any law builtin is shadowed at the def's scope (a parameter or a top-level definition).
pub fn xao_t15_litget_body(body: Val, shadow: Val, int_vars: Val, impure_fns: Val) -> Val {
    if al_truthy(&(xao_t15_litget_shadowed_p(shadow))) {
        cons(body, 0)
    } else {
        xao_t15_lg_list(body, shadow, int_vars, impure_fns, 0)
    }
}

/// Sentinel entry in the builtin-law name map that enables the literal-get law. Its space-led name can never be a
/// law name (custom law names that start with a space are rejected), and it is added only outside both certifying
/// paths (`--emit-lean-proof` and `--equiv-orig`).
pub fn xao_t15_litget_flag() -> Val {
    sym(" litget")
}

/// True when the literal-get law may run for a def: never under the Lean-certificate mode and only when enabled.
pub fn xao_t15_litget_on_p(require_lean_cert: bool, bmap: Val) -> bool {
    (
        (!al_truthy(&(require_lean_cert))) &&
        ((!bmap.is_none()) && bmap.contains_key(xao_t15_litget_flag()))
    )
}

/// One `(:type Name T)` associated type binding of an impl body.
pub fn xao_t15_assoc_binding_p(m: Val) -> bool {
    if pairp(m) {
        if al_truthy(&(xao_proper_list_p(m))) {
            if al_truthy(&(xao_list_len_eq(m, 3))) {
                if al_truthy(&(xao_t15_sym_is_p(head(m), ":type"))) {
                    xao_t15_tvar_p(head(tail(m)))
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

/// Impl members without their associated type bindings, which are declarations rather than calls (so the macro
/// guard must not read them as top-level macro invocations).
pub fn xao_t15_drop_assoc_bindings(ms: Val) -> Val {
    if (!pairp(ms)) {
        None
    } else if al_truthy(&(xao_t15_assoc_binding_p(head(ms)))) {
        xao_t15_drop_assoc_bindings(tail(ms))
    } else {
        cons(head(ms), xao_t15_drop_assoc_bindings(tail(ms)))
    }
}

