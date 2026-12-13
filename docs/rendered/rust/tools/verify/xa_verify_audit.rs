// [Alien pure view (rust) | 193 fns, 0 structs | 0 effectful]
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

/// Reject invalid uniqueness prefixes like !i64 (only vec/map/typed-vecs allowed)
pub fn xan_valid_bang_type_p(sym_2: Val) -> Val {
    let s = string_downcase(sym_2.to_string());
    if ((s.len() > 0) && (al_at(s, 0) == 33)) {
        if (s.len() > 1) {
            xan_bang_base_p((&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            None
        }
    } else {
        true
    }
}

/// Return true if a resolved type expression carries a top-level '!' uniqueness sigil.
pub fn xan_type_is_unique_p(ty: Val) -> Val {
    al_or(
        (if symbolp(ty) { xan_sym_bang_p(ty) } else { None }),
        || if pairp(ty) {
            (if symbolp(head(ty)) { xan_sym_bang_p(head(ty)) } else { None })
        } else {
            None
        }
    )
}

/// Construct (? inner) while collapsing nested (? (? T)) into (? T).
pub fn xan_collapse_opt_type(inner: Val) -> Val {
    if (pairp(inner) &&
        al_truthy(&(xan_proper_list_p(inner))) &&
        (xan_proper_list_len(inner) == 2) &&
        symbolp(head(inner)) &&
        (string_downcase(head(inner).to_string()) == "?")) {
        inner
    } else {
        vec![sym("?"), inner]
    }
}

/// Canonicalize built-in primitive type synonym symbols (fixnum -> i64, integer -> int, number -> num, string -> str,
/// etc.) for structural deduplication. Wave-T11 keeps `int` apart from `i64`: `int` is the exact unbounded integer.
pub fn xan_canon_prim_sym(s: Val) -> Val {
    let low = string_downcase(s.to_string());
    if (low == "fixnum") {
        sym("i64")
    } else if (low == "integer") {
        sym("int")
    } else if (low == "number") {
        sym("num")
    } else if (low == "float") {
        sym("f64")
    } else if (low == "boolean") {
        sym("bool")
    } else if (low == "string") {
        sym("str")
    } else if (low == "symbol") {
        sym("sym")
    } else if (low == "vector") {
        sym("vec")
    } else if (low == "function") {
        sym("fn")
    } else if (low == "val") {
        sym("any")
    } else {
        s
    }
}

/// Recursively canonicalize primitive type synonyms across a list of type expressions.
pub fn xan_canon_prim_type_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xan_canon_prim_type_list(tail(xs), cons(xan_canon_prim_type_expr(head(xs)), acc))
    }
}

/// Recursively canonicalize built-in primitive type synonyms inside a type expression for union member deduplication.
pub fn xan_canon_prim_type_expr(ty: Val) -> Val {
    if (ty.is_none() || al_eq(ty, true)) {
        ty
    } else if symbolp(ty) {
        xan_canon_prim_sym(ty)
    } else if (pairp(ty) && al_truthy(&(xan_proper_list_p(ty))) && symbolp(head(ty))) {
        let hd = head(ty);
        let hs = string_downcase(hd.to_string());
        let n = xan_proper_list_len(ty);
        if al_eq(hd, sym("quote")) {
            ty
        } else if (al_eq(hd, sym("__xan_nom")) || (hs == "struct")) {
            ty
        } else if ((hs == "fn") && ((n == 3) || (n == 4)) && al_truthy(&(xan_proper_list_p(head(tail(ty)))))) {
            let ps = xan_canon_prim_type_list(head(tail(ty)), None);
            let rt = xan_canon_prim_type_expr(nth(2, ty));
            if (n == 4) {
                vec![sym("fn"), ps, rt, nth(3, ty)]
            } else {
                vec![sym("fn"), ps, rt]
            }
        } else {
            cons(xan_canon_prim_sym(hd), xan_canon_prim_type_list(tail(ty), None))
        }
    } else {
        ty
    }
}

/// Return true if a type expression equals an element already present in a list.
pub fn xan_type_member_p(ty: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (ty == head(xs)) {
        true
    } else {
        xan_type_member_p(ty, tail(xs))
    }
}

/// Flatten nested (or ...), extract nil and (? T) nullability, reject !unique members, and deduplicate union members.
pub fn xan_flatten_or_types(xs: Val, has_nil: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(true, cons(has_nil, reverse(acc)))
    } else {
        let m = head(xs);
        if m.is_none() {
            xan_flatten_or_types(tail(xs), true, acc)
        } else if al_truthy(&(xan_type_is_unique_p(m))) {
            cons(None, concat("Unique '!' type is not allowed inside (or ...) union: ", m.to_string()))
        } else if (pairp(m) &&
            al_truthy(&(xan_proper_list_p(m))) &&
            symbolp(head(m)) &&
            (string_downcase(head(m).to_string()) == "or")) {
            xan_flatten_or_types(append(tail(m), tail(xs)), has_nil, acc)
        } else if (pairp(m) &&
            al_truthy(&(xan_proper_list_p(m))) &&
            (xan_proper_list_len(m) == 2) &&
            symbolp(head(m)) &&
            (string_downcase(head(m).to_string()) == "?")) {
            xan_flatten_or_types(cons(head(tail(m)), tail(xs)), true, acc)
        } else {
            let cm = xan_canon_prim_type_expr(m);
            if al_truthy(&(xan_type_member_p(cm, acc))) {
                xan_flatten_or_types(tail(xs), has_nil, acc)
            } else {
                xan_flatten_or_types(tail(xs), has_nil, cons(cm, acc))
            }
        }
    }
}

/// Normalize a union's member type list: flatten nested (or ...), dedupe members, collapse (or T nil) -> (? T) and (or T T) -> T.
pub fn xan_normalize_or_type(args: Val) -> Val {
    xan_let_ok(
        (fr(xan_flatten_or_types(args, None, None)))(),
        {
            let has_nil = head(fr);
            let ms = tail(fr);
            if ms.is_none() {
                cons(None, "Union type (or ...) must contain at least one non-nil type")
            } else if tail(ms).is_none() {
                if al_truthy(&(has_nil)) {
                    cons(true, xan_collapse_opt_type(head(ms)))
                } else {
                    cons(true, head(ms))
                }
            } else {
                let u = cons(sym("or"), ms);
                if al_truthy(&(has_nil)) {
                    cons(true, xan_collapse_opt_type(u))
                } else {
                    cons(true, u)
                }
            }
        }
    )
}

/// Validate (or ...) syntactic arguments: each is either nil or a non-unique type expression, with at least one non-nil member.
pub fn xan_or_type_args_p(xs: Val, tmap: Val, tparams: Val, ep_set: Val, allow_nom: Val, seen_nonnull: Val) -> Val {
    if xs.is_none() {
        seen_nonnull
    } else if pairp(xs) {
        let a = head(xs);
        if a.is_none() {
            xan_or_type_args_p(tail(xs), tmap, tparams, ep_set, allow_nom, seen_nonnull)
        } else if al_truthy(&(xan_type_expr_p_in(a, tmap, tparams, ep_set, true, allow_nom, None))) {
            xan_or_type_args_p(tail(xs), tmap, tparams, ep_set, allow_nom, true)
        } else {
            None
        }
    } else {
        None
    }
}

/// Return true if any element in a list of type expressions mentions future or (future T) directly or via struct/data fields.
pub fn xan_type_list_mentions_future_p(xs: Val, smap: Val, dmap: Val, visited: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&(xan_type_mentions_future_p(head(xs), smap, dmap, visited))) {
        true
    } else {
        xan_type_list_mentions_future_p(tail(xs), smap, dmap, visited)
    }
}

/// Return true if any (field-name . field-type) spec mentions future or (future T) directly or transitively.
pub fn xan_fields_mention_future_p(fspecs: Val, smap: Val, dmap: Val, visited: Val) -> Val {
    if fspecs.is_none() {
        None
    } else if al_truthy(&(xan_type_mentions_future_p(tail(head(fspecs)), smap, dmap, visited))) {
        true
    } else {
        xan_fields_mention_future_p(tail(fspecs), smap, dmap, visited)
    }
}

/// Return true if any ADT variant field spec mentions future or (future T) directly or transitively.
pub fn xan_variants_mention_future_p(vs: Val, smap: Val, dmap: Val, visited: Val) -> Val {
    if vs.is_none() {
        None
    } else if al_truthy(&(xan_fields_mention_future_p(tail(head(vs)), smap, dmap, visited))) {
        true
    } else {
        xan_variants_mention_future_p(tail(vs), smap, dmap, visited)
    }
}

/// Return true if a resolved type expression mentions future or (future T) directly or through referenced struct/data fields.
pub fn xan_type_mentions_future_p(ty: Val, smap: Val, dmap: Val, visited: Val) -> Val {
    if symbolp(ty) {
        if (string_downcase(ty.to_string()) == "future") {
            true
        } else if ((!smap.is_none()) && smap.contains_key(ty) && (!visited.contains_key(ty))) {
            xan_fields_mention_future_p(al_at(smap.get(ty), 1), smap, dmap, map_put(visited, ty, true))
        } else if ((!dmap.is_none()) && dmap.contains_key(ty) && (!visited.contains_key(ty))) {
            xan_variants_mention_future_p(al_at(dmap.get(ty), 1), smap, dmap, map_put(visited, ty, true))
        } else {
            None
        }
    } else if (pairp(ty) && al_truthy(&(xan_proper_list_p(ty))) && symbolp(head(ty))) {
        let hd = head(ty);
        let s = string_downcase(hd.to_string());
        if (s == "future") {
            true
        } else if (al_eq(hd, sym("__xan_ref")) && (xan_proper_list_len(ty) >= 4)) {
            xan_type_mentions_future_p(head(tail(ty)), smap, dmap, visited)
        } else if ((al_eq(hd, sym("__xan_nom")) || (s == "struct")) &&
            (xan_proper_list_len(ty) == 2) &&
            symbolp(head(tail(ty)))) {
            xan_type_mentions_future_p(head(tail(ty)), smap, dmap, visited)
        } else if ((s == "fn") &&
            ((xan_proper_list_len(ty) == 3) || (xan_proper_list_len(ty) == 4)) &&
            al_truthy(&(xan_proper_list_p(head(tail(ty)))))) {
            al_or(
                xan_type_list_mentions_future_p(head(tail(ty)), smap, dmap, visited),
                || xan_type_mentions_future_p(nth(2, ty), smap, dmap, visited)
            )
        } else if ((!smap.is_none()) && smap.contains_key(hd)) {
            al_or(
                xan_type_list_mentions_future_p(tail(ty), smap, dmap, visited),
                || if (!visited.contains_key(hd)) {
                    xan_fields_mention_future_p(al_at(smap.get(hd), 1), smap, dmap, map_put(visited, hd, true))
                } else {
                    None
                }
            )
        } else if ((!dmap.is_none()) && dmap.contains_key(hd)) {
            al_or(
                xan_type_list_mentions_future_p(tail(ty), smap, dmap, visited),
                || if (!visited.contains_key(hd)) {
                    xan_variants_mention_future_p(al_at(dmap.get(hd), 1), smap, dmap, map_put(visited, hd, true))
                } else {
                    None
                }
            )
        } else {
            xan_type_list_mentions_future_p(tail(ty), smap, dmap, visited)
        }
    } else {
        None
    }
}

/// Validate that every type argument in a parameterized type list is a well-formed type expression.
pub fn xan_type_expr_list_p(xs: Val, tmap: Val, tparams: Val, ep_set: Val, intarg: Val, allow_nom: Val, allow_val: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        if al_truthy(&(xan_type_expr_p_in(head(xs), tmap, tparams, ep_set, intarg, allow_nom, allow_val))) {
            xan_type_expr_list_p(tail(xs), tmap, tparams, ep_set, intarg, allow_nom, allow_val)
        } else {
            None
        }
    } else {
        None
    }
}

/// Check syntactic well-formedness and arity of a type expression, enforcing top-level-only '!', effect scope, and return-only (values ...).
pub fn xan_type_expr_p_in(expr: Val, tmap: Val, tparams: Val, ep_set: Val, intarg: Val, allow_nom: Val, allow_val: Val) -> Val {
    if symbolp(expr) {
        if (expr.is_none() || al_eq(expr, true)) {
            None
        } else if al_truthy(&(xan_sym_bang_p(expr))) {
            (if intarg.is_none() { xan_valid_bang_type_p(expr) } else { None })
        } else {
            if ((!tparams.is_none()) && tparams.contains_key(expr)) {
                true
            } else {
                al_or(
                    xan_known_prim_type_p(expr),
                    || ((!tmap.is_none()) && (tmap.contains_key(expr) && (xan_tmap_arity(tmap, expr) == 0)))
                )
            }
        }
    } else if (pairp(expr) &&
        al_truthy(&(xan_proper_list_p(expr))) &&
        symbolp(head(expr)) &&
        (!head(expr).is_none()) &&
        (!(al_eq(head(expr), true)))) {
        let hd = head(expr);
        let args = tail(expr);
        let s = string_downcase(hd.to_string());
        let bs = xan_unbang_type_str(hd);
        let n = xan_proper_list_len(args);
        if (al_eq(hd, sym("quote")) && (n == 1)) {
            (if intarg.is_none() { xan_t12_symlit_p(expr) } else { None })
        } else if al_eq(hd, sym("__xan_ref")) {
            if al_truthy(&(allow_nom)) {
                if (n >= 3) {
                    xan_type_expr_p_in(head(args), tmap, tparams, ep_set, intarg, allow_nom, None)
                } else {
                    None
                }
            } else {
                None
            }
        } else if (al_truthy(&(allow_nom)) && al_eq(hd, sym("__xan_nom"))) {
            if (n == 1) {
                if al_truthy(&(xan_name_sym_p(head(args)))) {
                    (
                        (!tmap.is_none()) &&
                        (tmap.contains_key(head(args)) && (xan_tmap_arity(tmap, head(args)) == 0))
                    )
                } else {
                    None
                }
            } else {
                None
            }
        } else if al_truthy(&(xan_sym_bang_p(hd))) {
            if (!intarg.is_none()) {
                None
            } else if (s == "!vec") {
                if al_truthy(&(if (n == 1) {
                        true
                    } else {
                        (if (n == 2) { xan_t12_tylen_slot_p(head(tail(args)), tparams) } else { None })
                    })) {
                    xan_type_expr_p_in(head(args), tmap, tparams, ep_set, true, allow_nom, None)
                } else {
                    None
                }
            } else if (s == "!map") {
                if (n == 2) {
                    xan_type_expr_list_p(args, tmap, tparams, ep_set, true, allow_nom, None)
                } else {
                    None
                }
            } else if al_truthy(&(xan_packed_vec_base_p(bs))) {
                (if (n == 1) { xan_t12_tylen_slot_p(head(args), tparams) } else { None })
            } else {
                None
            }
        } else if al_truthy(&(xan_packed_vec_base_p(s))) {
            (if (n == 1) { xan_t12_tylen_slot_p(head(args), tparams) } else { None })
        } else if (s == "vec") {
            if al_truthy(&(if (n == 1) {
                    true
                } else {
                    (if (n == 2) { xan_t12_tylen_slot_p(head(tail(args)), tparams) } else { None })
                })) {
                xan_type_expr_p_in(head(args), tmap, tparams, ep_set, true, allow_nom, None)
            } else {
                None
            }
        } else if ((s == "list") || (s == "pvec") || (s == "?") || (s == "future") || (s == "pid")) {
            if (n == 1) {
                xan_type_expr_p_in(head(args), tmap, tparams, ep_set, true, allow_nom, None)
            } else {
                None
            }
        } else if (s == "or") {
            if (n >= 2) {
                if al_truthy(&(xan_t12_or_symlits_ok_p(args, intarg.is_none()))) {
                    xan_or_type_args_p(xan_t12_drop_quoted(args, None), tmap, tparams, ep_set, allow_nom, xan_t12_any_quoted_p(args))
                } else {
                    None
                }
            } else {
                None
            }
        } else if ((s == "map") || (s == "pair")) {
            if (n == 2) {
                xan_type_expr_list_p(args, tmap, tparams, ep_set, true, allow_nom, None)
            } else {
                None
            }
        } else if (s == "tuple") {
            if (n >= 1) {
                xan_type_expr_list_p(args, tmap, tparams, ep_set, true, allow_nom, None)
            } else {
                None
            }
        } else if (s == "values") {
            if al_truthy(&(allow_val)) {
                if (n >= 1) {
                    xan_type_expr_list_p(args, tmap, tparams, ep_set, true, allow_nom, None)
                } else {
                    None
                }
            } else {
                None
            }
        } else if (s == "struct") {
            if (n == 1) {
                if al_truthy(&(xan_name_sym_p(head(args)))) {
                    (
                        (!al_truthy(&(xan_sym_bang_p(head(args))))) &&
                        (
                            (!tmap.is_none()) &&
                            (tmap.contains_key(head(args)) && (xan_tmap_arity(tmap, head(args)) == 0))
                        )
                    )
                } else {
                    None
                }
            } else {
                None
            }
        } else if (s == "fn") {
            if ((n == 2) || (n == 3)) {
                if al_truthy(&(xan_proper_list_p(head(args)))) {
                    if al_truthy(&(xan_type_expr_list_p(head(args), tmap, tparams, ep_set, true, allow_nom, None))) {
                        if al_truthy(&(xan_type_expr_p_in(head(tail(args)), tmap, tparams, ep_set, true, allow_nom, true))) {
                            (if (n == 2) { true } else { xan_valid_fn_eff_p(nth(2, args), ep_set) })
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
        } else if ((!tmap.is_none()) && tmap.contains_key(hd) && (xan_tmap_arity(tmap, hd) > 0)) {
            if (n == xan_tmap_arity(tmap, hd)) {
                xan_type_args_p(args, xan_tmap_epflags(tmap, hd), tmap, tparams, ep_set, allow_nom, (if intarg.is_none() { xan_tmap_data_p(tmap, hd) } else { None }))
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

/// Validate the arguments of a declared parameterized type, checking effect binder positions as effects
/// (an in-scope !e, a concrete capability, a capability list, or nil for pure), admitting closed singleton symbol
/// unions directly as top-level `data` type arguments when `allow-data-arg` is true, and all others as nested types.
pub fn xan_type_args_p(args: Val, flags: Val, tmap: Val, tparams: Val, ep_set: Val, allow_nom: Val, allow_data_arg: Val) -> Val {
    if args.is_none() {
        true
    } else if (!pairp(args)) {
        None
    } else if (pairp(flags) && al_truthy(&(head(flags)))) {
        if al_truthy(&(xan_valid_fn_eff_p(head(args), ep_set))) {
            xan_type_args_p(tail(args), tail(flags), tmap, tparams, ep_set, allow_nom, allow_data_arg)
        } else {
            None
        }
    } else {
        if al_truthy(&(al_or(
                (if al_truthy(&(allow_data_arg)) { xan_t12_closed_symset_type_p(head(args)) } else { None }),
                || xan_type_expr_p_in(head(args), tmap, tparams, ep_set, true, allow_nom, None)
            ))) {
            xan_type_args_p(tail(args), (if pairp(flags) { tail(flags) } else { None }), tmap, tparams, ep_set, allow_nom, allow_data_arg)
        } else {
            None
        }
    }
}

/// Check whether a raw top-level syntactic type expression is well-formed (forbidding internal __xan_nom wrappers).
pub fn xan_type_expr_p(expr: Val, tmap: Val, tparams: Val, ep_set: Val, allow_val: Val) -> Val {
    xan_type_expr_p_in(expr, tmap, tparams, ep_set, None, None, allow_val)
}

/// Check whether an alias-expanded type expression is well-formed, permitting internal __xan_nom nominal wrappers.
pub fn xan_type_expr_expanded_p(expr: Val, tmap: Val, tparams: Val, ep_set: Val, allow_val: Val) -> Val {
    xan_type_expr_p_in(expr, tmap, tparams, ep_set, None, true, allow_val)
}

/// Canonicalize type expression into internal kind representation:
/// 'int | 'float | 'bool | 'null | 'str | 'sym | 'slice | 'pid | (cons 'pid msg-k) | 'i64vec | 'i32vec | 'u8vec | 'f32vec | 'f64vec
/// | 'vec | (cons 'vec ek) | 'pvec | (cons 'pvec ek) | 'map | (cons 'map (cons kk vk))
/// | 'pair | (cons 'pair (cons ak bk)) | 'fn | (cons 'fn (cons aks rk))
/// | (cons 'fn-eff (cons eff-list (cons aks rk))) | (cons 'opt inner) | (cons 'union member-ks)
/// | (cons 'tuple elem-ks) | (cons 'values slot-ks)
/// | 'list | (cons 'list elem-k) | (cons 'struct (cons sname args))
/// | (cons 'data (cons dname args)) | (cons 'tparam sym) | 'any
/// Canonicalize a list of type argument expressions into internal semantic kinds with intarg context.
pub fn xan_type_kind_list_in(xs: Val, smap: Val, dmap: Val, tp_bind: Val, intarg: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(true, reverse(acc))
    } else {
        let k = xan_type_kind_in(head(xs), smap, dmap, tp_bind, intarg);
        if k.is_none() {
            cons(None, None)
        } else {
            xan_type_kind_list_in(tail(xs), smap, dmap, tp_bind, intarg, cons(k, acc))
        }
    }
}

/// Flatten and deduplicate union member kinds, pulling nullability into has-nil so (? T) and (or T nil) share one canonical form.
pub fn xan_flatten_union_kinds(ks: Val, has_nil: Val, acc: Val) -> Val {
    if ks.is_none() {
        cons(has_nil, reverse(acc))
    } else {
        let k = head(ks);
        if al_eq(k, sym("null")) {
            xan_flatten_union_kinds(tail(ks), true, acc)
        } else if (pairp(k) && al_eq(head(k), sym("opt"))) {
            xan_flatten_union_kinds(cons(tail(k), tail(ks)), true, acc)
        } else if (pairp(k) && al_eq(head(k), sym("union"))) {
            xan_flatten_union_kinds(append(tail(k), tail(ks)), has_nil, acc)
        } else if al_truthy(&(xan_type_member_p(k, acc))) {
            xan_flatten_union_kinds(tail(ks), has_nil, acc)
        } else {
            xan_flatten_union_kinds(tail(ks), has_nil, cons(k, acc))
        }
    }
}

/// Build a canonical union, optional, or collapsed singleton semantic kind from a non-empty list of member kinds.
pub fn xan_make_union_kind(ks: Val) -> Val {
    let fr = xan_flatten_union_kinds(ks, None, None);
    let has_nil = head(fr);
    let ms = xan_t12_merge_symsets(tail(fr));
    if ms.is_none() {
        if al_truthy(&(has_nil)) {
            sym("null")
        } else {
            None
        }
    } else if tail(ms).is_none() {
        if al_truthy(&(has_nil)) {
            cons(sym("opt"), head(ms))
        } else {
            head(ms)
        }
    } else {
        let u = cons(sym("union"), ms);
        if al_truthy(&(has_nil)) {
            cons(sym("opt"), u)
        } else {
            u
        }
    }
}

/// Canonicalize raw (or ...) member expressions (permitting nil members) into internal kinds for union formation.
pub fn xan_or_member_kinds_in(xs: Val, smap: Val, dmap: Val, tp_bind: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(true, reverse(acc))
    } else {
        let x = head(xs);
        if x.is_none() {
            xan_or_member_kinds_in(tail(xs), smap, dmap, tp_bind, cons(sym("null"), acc))
        } else if al_truthy(&(xan_t12_symlit_p(x))) {
            xan_or_member_kinds_in(tail(xs), smap, dmap, tp_bind, cons(cons(sym("symset"), vec![xan_t12_symlit_name(x)]), acc))
        } else {
            let k = xan_type_kind_in(x, smap, dmap, tp_bind, true);
            if k.is_none() {
                cons(None, None)
            } else {
                xan_or_member_kinds_in(tail(xs), smap, dmap, tp_bind, cons(k, acc))
            }
        }
    }
}

/// Canonicalize a bare type NAME: a bound type parameter, a '!'-unique container, a builtin scalar or container,
/// or a 0-arity declared struct or data type. A user declaration of `num`/`number` shadows the numeric builtin.
// local
fn xan_type_kind_name(expr: Val, smap: Val, dmap: Val) -> Val {
    let s = string_downcase(expr.to_string());
    if (((s == "num") || (s == "number")) &&
        (!smap.is_none()) &&
        smap.contains_key(expr) &&
        (xan_proper_list_len(al_at(smap.get(expr), 0)) == 0)) {
        cons(sym("struct"), cons(expr, None))
    } else if (((s == "num") || (s == "number")) &&
        (!dmap.is_none()) &&
        dmap.contains_key(expr) &&
        (xan_proper_list_len(al_at(dmap.get(expr), 0)) == 0)) {
        cons(sym("data"), cons(expr, None))
    } else if ((s == "i64") || (s == "fixnum")) {
        sym("int")
    } else if ((s == "int") || (s == "integer")) {
        sym("exint")
    } else if ((s == "num") || (s == "number")) {
        sym("num")
    } else if ((s == "f64") || (s == "float")) {
        sym("float")
    } else if ((s == "bool") || (s == "boolean")) {
        sym("bool")
    } else if ((s == "str") || (s == "string")) {
        sym("str")
    } else if ((s == "sym") || (s == "symbol")) {
        sym("sym")
    } else if (s == "slice") {
        sym("slice")
    } else if (s == "strbuf") {
        sym("strbuf")
    } else if (s == "ext-bytes") {
        sym("ext-bytes")
    } else if (s == "mut-bytes") {
        sym("mut-bytes")
    } else if (s == "pid") {
        sym("pid")
    } else if (s == "i64-vec") {
        sym("i64vec")
    } else if (s == "i32-vec") {
        sym("i32vec")
    } else if (s == "u8-vec") {
        sym("u8vec")
    } else if (s == "f32-vec") {
        sym("f32vec")
    } else if (s == "f64-vec") {
        sym("f64vec")
    } else if ((s == "vec") || (s == "vector")) {
        sym("vec")
    } else if (s == "pvec") {
        sym("pvec")
    } else if (s == "map") {
        sym("map")
    } else if (s == "list") {
        sym("list")
    } else if (s == "pair") {
        sym("pair")
    } else if ((s == "fn") || (s == "function")) {
        sym("fn")
    } else if ((s == "any") || (s == "val")) {
        sym("any")
    } else if (s == "future") {
        None
    } else if ((!smap.is_none()) &&
        smap.contains_key(expr) &&
        (xan_proper_list_len(al_at(smap.get(expr), 0)) == 0)) {
        cons(sym("struct"), cons(expr, None))
    } else if ((!dmap.is_none()) &&
        dmap.contains_key(expr) &&
        (xan_proper_list_len(al_at(dmap.get(expr), 0)) == 0)) {
        cons(sym("data"), cons(expr, None))
    } else {
        None
    }
}

/// Canonicalize a symbolic type expression, resolving a bound type parameter and the top-level-only '!' sigil
/// before falling back to the ordinary type-name table. A refined or closed-symbol-union type parameter strips to
/// its runtime base at top-level field position and fails closed inside unchecked nested containers (`intarg` true).
// local
fn xan_type_kind_sym(expr: Val, smap: Val, dmap: Val, tp_bind: Val, intarg: Val) -> Val {
    if ((!tp_bind.is_none()) && tp_bind.contains_key(expr)) {
        let k = tp_bind.get(expr);
        if al_truthy(&(xan_t12_ref_k_p(k))) {
            if al_truthy(&(intarg)) {
                None
            } else {
                xan_t12_ref_k_base(k)
            }
        } else if (al_truthy(&(intarg)) && al_truthy(&(xan_t12_symset_k_p(k)))) {
            None
        } else {
            k
        }
    } else if al_truthy(&(xan_sym_bang_p(expr))) {
        if (al_truthy(&(intarg)) || (!al_truthy(&(xan_valid_bang_type_p(expr))))) {
            None
        } else {
            let s = xan_unbang_type_str(expr);
            if (s == "vec") {
                sym("vec")
            } else if (s == "map") {
                sym("map")
            } else if (s == "strbuf") {
                sym("strbuf")
            } else {
                xan_packed_vec_kind(s)
            }
        }
    } else {
        xan_type_kind_name(expr, smap, dmap)
    }
}

/// Canonicalize a validated type expression into internal kind representation while enforcing top-level-only '!'.
pub fn xan_type_kind_in(expr: Val, smap: Val, dmap: Val, tp_bind: Val, intarg: Val) -> Val {
    if expr.is_none() {
        None
    } else if symbolp(expr) {
        xan_type_kind_sym(expr, smap, dmap, tp_bind, intarg)
    } else if (pairp(expr) && al_truthy(&(xan_proper_list_p(expr))) && symbolp(head(expr))) {
        let hd = head(expr);
        let args = tail(expr);
        let s = string_downcase(hd.to_string());
        let n = xan_proper_list_len(args);
        if (al_eq(hd, sym("quote")) &&
            (n == 1) &&
            intarg.is_none() &&
            al_truthy(&(xan_t12_symlit_p(expr)))) {
            cons(sym("symset"), vec![xan_t12_symlit_name(expr)])
        } else if (al_eq(hd, sym("__xan_ref")) && (n >= 3)) {
            if al_truthy(&(intarg)) {
                None
            } else {
                xan_type_kind_in(head(args), smap, dmap, tp_bind, intarg)
            }
        } else if (al_eq(hd, sym("__xan_nom")) && (n == 1) && symbolp(head(args))) {
            let nm = head(args);
            if ((!smap.is_none()) &&
                smap.contains_key(nm) &&
                (xan_proper_list_len(al_at(smap.get(nm), 0)) == 0)) {
                cons(sym("struct"), cons(nm, None))
            } else if ((!dmap.is_none()) &&
                dmap.contains_key(nm) &&
                (xan_proper_list_len(al_at(dmap.get(nm), 0)) == 0)) {
                cons(sym("data"), cons(nm, None))
            } else {
                None
            }
        } else if al_truthy(&(xan_sym_bang_p(hd))) {
            if (!intarg.is_none()) {
                None
            } else if ((s == "!vec") &&
                ((n == 1) || ((n == 2) && al_truthy(&(xan_t12_tylen_slot_k_p(head(tail(args)))))))) {
                let ek = xan_t18_type_kind_container_elem(head(args), smap, dmap, tp_bind, intarg);
                if ek.is_none() {
                    None
                } else {
                    cons(sym("vec"), ek)
                }
            } else if ((s == "!map") && (n == 2)) {
                let kk = xan_type_kind_in(nth(0, args), smap, dmap, tp_bind, true);
                let vk = xan_t18_type_kind_container_elem(nth(1, args), smap, dmap, tp_bind, intarg);
                if (kk.is_none() || vk.is_none()) {
                    None
                } else {
                    cons(sym("map"), cons(kk, vk))
                }
            } else if (al_truthy(&(xan_packed_vec_base_p(xan_unbang_type_str(hd)))) &&
                (n == 1) &&
                al_truthy(&(xan_t12_tylen_slot_k_p(head(args))))) {
                xan_packed_vec_kind(xan_unbang_type_str(hd))
            } else {
                None
            }
        } else if (al_truthy(&(xan_packed_vec_base_p(s))) &&
            (n == 1) &&
            al_truthy(&(xan_t12_tylen_slot_k_p(head(args))))) {
            xan_packed_vec_kind(s)
        } else if ((s == "?") && (n == 1)) {
            let ik = xan_type_kind_in(head(args), smap, dmap, tp_bind, true);
            if ik.is_none() {
                None
            } else if (pairp(ik) && al_eq(head(ik), sym("opt"))) {
                ik
            } else {
                cons(sym("opt"), ik)
            }
        } else if ((s == "or") && (n >= 2)) {
            let kr = xan_or_member_kinds_in(args, smap, dmap, tp_bind, None);
            if head(kr).is_none() {
                None
            } else {
                let uk = xan_make_union_kind(tail(kr));
                if al_eq(uk, sym("null")) {
                    None
                } else {
                    uk
                }
            }
        } else if ((s == "pid") && (n == 1)) {
            let mk = xan_type_kind_in(head(args), smap, dmap, tp_bind, true);
            if mk.is_none() {
                None
            } else {
                cons(sym("pid"), mk)
            }
        } else if ((s == "tuple") && (n >= 1)) {
            let kr = xan_type_kind_list_in(args, smap, dmap, tp_bind, true, None);
            if head(kr).is_none() {
                None
            } else {
                cons(sym("tuple"), tail(kr))
            }
        } else if ((s == "values") && (n >= 1)) {
            let kr = xan_type_kind_list_in(args, smap, dmap, tp_bind, true, None);
            if head(kr).is_none() {
                None
            } else {
                cons(sym("values"), tail(kr))
            }
        } else if (s == "future") {
            None
        } else if ((s == "list") && (n == 1)) {
            let ek = xan_t18_type_kind_container_elem(head(args), smap, dmap, tp_bind, intarg);
            if ek.is_none() {
                None
            } else {
                cons(sym("list"), ek)
            }
        } else if ((s == "vec") &&
            ((n == 1) || ((n == 2) && al_truthy(&(xan_t12_tylen_slot_k_p(head(tail(args)))))))) {
            let ek = xan_t18_type_kind_container_elem(head(args), smap, dmap, tp_bind, intarg);
            if ek.is_none() {
                None
            } else {
                cons(sym("vec"), ek)
            }
        } else if ((s == "pvec") && (n == 1)) {
            let ek = xan_t18_type_kind_container_elem(head(args), smap, dmap, tp_bind, intarg);
            if ek.is_none() {
                None
            } else {
                cons(sym("pvec"), ek)
            }
        } else if ((s == "map") && (n == 2)) {
            let kk = xan_type_kind_in(nth(0, args), smap, dmap, tp_bind, true);
            let vk = xan_t18_type_kind_container_elem(nth(1, args), smap, dmap, tp_bind, intarg);
            if (kk.is_none() || vk.is_none()) {
                None
            } else {
                cons(sym("map"), cons(kk, vk))
            }
        } else if ((s == "pair") && (n == 2)) {
            let ak = xan_type_kind_in(nth(0, args), smap, dmap, tp_bind, true);
            let bk = xan_type_kind_in(nth(1, args), smap, dmap, tp_bind, true);
            if (ak.is_none() || bk.is_none()) {
                None
            } else {
                cons(sym("pair"), cons(ak, bk))
            }
        } else if ((s == "fn") && ((n == 2) || (n == 3)) && al_truthy(&(xan_proper_list_p(head(args))))) {
            let akr = xan_type_kind_list_in(head(args), smap, dmap, tp_bind, true, None);
            let rk = xan_type_kind_in(head(tail(args)), smap, dmap, tp_bind, true);
            let er = (if (n == 3) { xan_norm_fn_eff_bound(nth(2, args), tp_bind) } else { cons(true, None) });
            if (head(akr).is_none() || rk.is_none() || head(er).is_none()) {
                None
            } else {
                let enorm = tail(er);
                if enorm.is_none() {
                    cons(sym("fn"), cons(tail(akr), rk))
                } else {
                    cons(sym("fn-eff"), cons(enorm, cons(tail(akr), rk)))
                }
            }
        } else if ((s == "struct") &&
            (n == 1) &&
            symbolp(head(args)) &&
            (!smap.is_none()) &&
            smap.contains_key(head(args)) &&
            (xan_proper_list_len(al_at(smap.get(head(args)), 0)) == 0)) {
            cons(sym("struct"), cons(head(args), None))
        } else if ((!smap.is_none()) &&
            smap.contains_key(hd) &&
            (n > 0) &&
            (n == xan_proper_list_len(al_at(smap.get(hd), 0)))) {
            let kr = xan_type_kind_args_in(args, xan_tparam_epflags(al_at(smap.get(hd), 0)), smap, dmap, tp_bind, None, None);
            if head(kr).is_none() {
                None
            } else {
                cons(sym("struct"), cons(hd, tail(kr)))
            }
        } else if ((!dmap.is_none()) &&
            dmap.contains_key(hd) &&
            (n > 0) &&
            (n == xan_proper_list_len(al_at(dmap.get(hd), 0)))) {
            let kr = xan_type_kind_args_in(args, xan_tparam_epflags(al_at(dmap.get(hd), 0)), smap, dmap, tp_bind, intarg.is_none(), None);
            if head(kr).is_none() {
                None
            } else {
                cons(sym("data"), cons(hd, tail(kr)))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Canonicalize a declared type's arguments, turning effect binder positions into opaque `(eff . names)` kinds,
/// preserving refined and closed-symbol-union arguments on top-level `data` types (`allow-data-arg`), and keeping
/// ordinary value arguments as plain kinds.
pub fn xan_type_kind_args_in(args: Val, flags: Val, smap: Val, dmap: Val, tp_bind: Val, allow_data_arg: Val, acc: Val) -> Val {
    if args.is_none() {
        cons(true, reverse(acc))
    } else if (pairp(flags) && al_truthy(&(head(flags)))) {
        let er = xan_norm_fn_eff_bound(head(args), tp_bind);
        if head(er).is_none() {
            cons(None, None)
        } else {
            xan_type_kind_args_in(tail(args), tail(flags), smap, dmap, tp_bind, allow_data_arg, cons(cons(sym("eff"), tail(er)), acc))
        }
    } else {
        let a = head(args);
        let k = (if (al_truthy(&(allow_data_arg)) && symbolp(a) && (!tp_bind.is_none()) && tp_bind.contains_key(a)) { tp_bind.get(a) } else { (if (al_truthy(&(allow_data_arg)) && (!xan_t12_fty_ref(a).is_none())) { {
            let bk = xan_type_kind_in(head(tail(a)), smap, dmap, tp_bind, None);
            let ref_ = xan_t12_fty_ref(a);
            if bk.is_none() {
                None
            } else {
                xan_t12_ref_k_make(bk, al_at(ref_, 0), al_at(ref_, 1))
            }
        } } else { (if (al_truthy(&(allow_data_arg)) && al_truthy(&(xan_t12_closed_symset_type_p(a)))) { xan_t12_symset_kind(xan_t12_closed_symset_names(a)) } else { xan_type_kind_in(a, smap, dmap, tp_bind, true) }) }) });
        if k.is_none() {
            cons(None, None)
        } else {
            xan_type_kind_args_in(tail(args), (if pairp(flags) { tail(flags) } else { None }), smap, dmap, tp_bind, allow_data_arg, cons(k, acc))
        }
    }
}

/// Map a packed vector base name to its internal semantic kind.
pub fn xan_packed_vec_kind(s: Val) -> Val {
    if (s == "i64-vec") {
        sym("i64vec")
    } else if (s == "i32-vec") {
        sym("i32vec")
    } else if (s == "u8-vec") {
        sym("u8vec")
    } else if (s == "f32-vec") {
        sym("f32vec")
    } else if (s == "f64-vec") {
        sym("f64vec")
    } else {
        None
    }
}

/// Normalize one effect token under the active type-parameter bindings: a bound effect parameter contributes the
/// effects it was instantiated with, an unbound one keeps its own name, and a non-effect binding fails closed.
pub fn xan_norm_fn_eff_tok(c: Val, tp_bind: Val, acc: Val) -> Val {
    if ((!tp_bind.is_none()) && tp_bind.contains_key(c)) {
        let k = tp_bind.get(c);
        if (pairp(k) && al_eq(head(k), sym("eff"))) {
            cons(true, xan_norm_fn_eff_list(tail(k), acc))
        } else {
            cons(None, None)
        }
    } else {
        cons(true, xan_insert_str_sorted(string_downcase(c.to_string()), acc))
    }
}

/// Fold a validated effect-token list into a canonical effect-name list, resolving bound effect parameters.
pub fn xan_norm_fn_eff_bound_list(xs: Val, tp_bind: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(true, acc)
    } else {
        let r = xan_norm_fn_eff_tok(head(xs), tp_bind, acc);
        if head(r).is_none() {
            cons(None, None)
        } else {
            xan_norm_fn_eff_bound_list(tail(xs), tp_bind, tail(r))
        }
    }
}

/// Canonicalize a (fn ...) effect annotation while substituting instantiated effect parameters, returning
/// (ok . effect-names) so an effect parameter bound to a non-effect kind leaves the whole type unmodelled.
pub fn xan_norm_fn_eff_bound(eff: Val, tp_bind: Val) -> Val {
    if eff.is_none() {
        cons(true, None)
    } else if symbolp(eff) {
        if (string_downcase(eff.to_string()) == "!pure") {
            cons(true, None)
        } else {
            xan_norm_fn_eff_tok(eff, tp_bind, None)
        }
    } else if pairp(eff) {
        xan_norm_fn_eff_bound_list(eff, tp_bind, None)
    } else {
        cons(true, None)
    }
}

/// Canonicalize a validated top-level syntactic type expression into the verifier's internal kind representation.
pub fn xan_type_kind(expr: Val, smap: Val, dmap: Val, tp_bind: Val) -> Val {
    xan_type_kind_in(expr, smap, dmap, tp_bind, None)
}

/// Return true if a semantic kind represents any tagged vector type ('vec or (vec . elem)), excluding pvec.
pub fn xan_vec_kind_p(k: Val) -> Val {
    (al_eq(k, sym("vec")) || (pairp(k) && al_eq(head(k), sym("vec"))))
}

/// Return true if a semantic kind represents any list type ('list, 'empty-list, or (list . elem)).
pub fn xan_list_kind_p(k: Val) -> Val {
    (
        al_eq(k, sym("list")) ||
        (al_eq(k, sym("empty-list")) || (pairp(k) && al_eq(head(k), sym("list"))))
    )
}

/// Return true if a semantic kind represents a nullable (? T) type.
pub fn xan_opt_kind_p(k: Val) -> Val {
    (pairp(k) && al_eq(head(k), sym("opt")))
}

/// Return true if a semantic kind represents a bare or parameterized pid type ('pid or (pid . M)).
pub fn xan_pid_kind_p(k: Val) -> Val {
    (al_eq(k, sym("pid")) || (pairp(k) && al_eq(head(k), sym("pid"))))
}

/// Return true if a semantic kind represents a normalized union (union k1 k2 ...) type.
pub fn xan_union_kind_p(k: Val) -> Val {
    (pairp(k) && al_eq(head(k), sym("union")))
}

/// Return true if any member kind in a list is 'bool or recursively contains a top-level 'bool alternative.
pub fn xan_kind_list_has_bool_p(ks: Val) -> Val {
    if ks.is_none() {
        None
    } else if al_truthy(&(xan_bool_or_opt_bool_p(head(ks)))) {
        true
    } else {
        xan_kind_list_has_bool_p(tail(ks))
    }
}

/// True for an exact-integer semantic kind. Wave-T11 splits the two integer kinds: `int` is the fix61-bounded
/// `i64` boundary kind and `exint` is the source type `int`, an exact unbounded mathematical integer. They
/// reason identically; they differ only at a runtime boundary, where only `int` assumes or discharges fix61.
pub fn xan_int_k_p(k: Val) -> Val {
    (al_eq(k, sym("int")) || al_eq(k, sym("exint")))
}

/// True for the numeric union kind of the source type `num`, which widens from `i64`, `int` and `f64`. No
/// arithmetic is modelled over it: a `num` operand may be a float, so every numeric op on one fails closed.
pub fn xan_num_k_p(k: Val) -> Val {
    al_eq(k, sym("num"))
}

/// Return true if any member kind in a list is 'int or contains 'int as a union/nullable alternative.
pub fn xan_kind_list_has_int_p(ks: Val) -> Val {
    if ks.is_none() {
        None
    } else if (al_eq(head(ks), sym("int")) || al_truthy(&(xan_kind_opt_or_union_has_int_p(head(ks))))) {
        true
    } else {
        xan_kind_list_has_int_p(tail(ks))
    }
}

/// Return true if a nullable (? ...) or union (union ...) kind admits 'int values requiring fix61 bounds at boundaries.
pub fn xan_kind_opt_or_union_has_int_p(k: Val) -> Val {
    if al_truthy(&(xan_opt_kind_p(k))) {
        (if al_eq(tail(k), sym("int")) { true } else { xan_kind_opt_or_union_has_int_p(tail(k)) })
    } else if al_truthy(&(xan_union_kind_p(k))) {
        xan_kind_list_has_int_p(tail(k))
    } else {
        None
    }
}

/// Return true if a semantic kind represents a fixed-arity (tuple T1 ... TN) type.
pub fn xan_tuple_kind_p(k: Val) -> Val {
    (pairp(k) && al_eq(head(k), sym("tuple")))
}

/// Return true if a semantic kind represents a multi-value (values T1 ... TN) return type.
pub fn xan_values_kind_p(k: Val) -> Val {
    (pairp(k) && al_eq(head(k), sym("values")))
}

/// Return true if any semantic kind in a list is 'any or nests 'any inside a compound type.
pub fn xan_kind_has_any_list_p(ks: Val) -> Val {
    if ks.is_none() {
        None
    } else if al_truthy(&(xan_kind_has_any_p(head(ks)))) {
        true
    } else {
        xan_kind_has_any_list_p(tail(ks))
    }
}

/// Return true if a semantic kind is 'any or nests 'any inside a container, pair, fn, opt, union, pid, tuple, values, struct, or data kind.
pub fn xan_kind_has_any_p(k: Val) -> Val {
    if al_eq(k, sym("any")) {
        true
    } else if (!pairp(k)) {
        None
    } else {
        let tag = head(k);
        if (al_eq(tag, sym("list")) ||
            al_eq(tag, sym("vec")) ||
            al_eq(tag, sym("pvec")) ||
            al_eq(tag, sym("opt")) ||
            al_eq(tag, sym("pid"))) {
            xan_kind_has_any_p(tail(k))
        } else if (al_eq(tag, sym("tuple")) || al_eq(tag, sym("values")) || al_eq(tag, sym("union"))) {
            xan_kind_has_any_list_p(tail(k))
        } else if (al_eq(tag, sym("map")) || al_eq(tag, sym("pair"))) {
            al_or(xan_kind_has_any_p(head(tail(k))), || xan_kind_has_any_p(tail(tail(k))))
        } else if al_eq(tag, sym("fn")) {
            al_or(xan_kind_has_any_list_p(head(tail(k))), || xan_kind_has_any_p(tail(tail(k))))
        } else if al_eq(tag, sym("fn-eff")) {
            al_or(xan_kind_has_any_list_p(head(tail(tail(k)))), || xan_kind_has_any_p(tail(tail(tail(k)))))
        } else if al_eq(tag, sym("ref")) {
            xan_kind_has_any_p(head(tail(k)))
        } else if (al_eq(tag, sym("struct")) || al_eq(tag, sym("data"))) {
            xan_kind_has_any_list_p(tail(tail(k)))
        } else {
            None
        }
    }
}

/// Pointwise strict semantic kind compatibility over two equal-length lists of kinds.
pub fn xan_kind_list_compat_p(as_: Val, es: Val) -> Val {
    if (as_.is_none() && es.is_none()) {
        true
    } else if (as_.is_none() || es.is_none()) {
        None
    } else if al_truthy(&(xan_kind_compat_p(head(as_), head(es)))) {
        xan_kind_list_compat_p(tail(as_), tail(es))
    } else {
        None
    }
}

/// Return true if every member kind in actual-members is compatible with expected.
pub fn xan_kind_all_compat_p(actual_members: Val, expected: Val) -> Val {
    if actual_members.is_none() {
        true
    } else if al_truthy(&(xan_kind_compat_p(head(actual_members), expected))) {
        xan_kind_all_compat_p(tail(actual_members), expected)
    } else {
        None
    }
}

/// Return true if actual is compatible with at least one member kind in expected-members.
pub fn xan_kind_any_compat_p(actual: Val, expected_members: Val) -> Val {
    if expected_members.is_none() {
        None
    } else if al_truthy(&(xan_kind_compat_p(actual, head(expected_members)))) {
        true
    } else {
        xan_kind_any_compat_p(actual, tail(expected_members))
    }
}

/// Check strict semantic kind compatibility (rejecting any/nested-any, supporting null, (? T), (or ...), (pid M), (tuple ...), (values ...), and pure->eff fn).
pub fn xan_kind_compat_p(actual: Val, expected: Val) -> Val {
    if (al_truthy(&(xan_kind_has_any_p(expected))) || al_truthy(&(xan_kind_has_any_p(actual)))) {
        None
    } else if (actual == expected) {
        true
    } else if (al_eq(actual, sym("int")) && al_eq(expected, sym("exint"))) {
        true
    } else if (al_eq(expected, sym("num")) &&
        (al_truthy(&(xan_int_k_p(actual))) || al_eq(actual, sym("float")))) {
        true
    } else if (al_truthy(&(xan_t12_symset_k_p(actual))) && al_eq(expected, sym("sym"))) {
        true
    } else if (al_truthy(&(xan_t12_symset_k_p(actual))) && al_truthy(&(xan_t12_symset_k_p(expected)))) {
        xan_t12_names_subset_p(tail(actual), tail(expected))
    } else if al_truthy(&(xan_union_kind_p(actual))) {
        xan_kind_all_compat_p(tail(actual), expected)
    } else if (al_truthy(&(xan_opt_kind_p(actual))) && al_truthy(&(xan_union_kind_p(expected)))) {
        if al_truthy(&(xan_kind_compat_p(tail(actual), expected))) {
            xan_kind_compat_p(sym("null"), expected)
        } else {
            None
        }
    } else if al_truthy(&(xan_union_kind_p(expected))) {
        xan_kind_any_compat_p(actual, tail(expected))
    } else if (pairp(actual) &&
        al_eq(head(actual), sym("pid")) &&
        pairp(expected) &&
        al_eq(head(expected), sym("pid"))) {
        if al_truthy(&(xan_kind_compat_p(tail(actual), tail(expected)))) {
            xan_kind_compat_p(tail(expected), tail(actual))
        } else {
            None
        }
    } else if (al_eq(actual, sym("empty-list")) && al_truthy(&(xan_list_kind_p(expected)))) {
        true
    } else if (al_eq(actual, sym("null")) &&
        (al_eq(expected, sym("bool")) ||
            al_truthy(&(xan_list_kind_p(expected))) ||
            al_truthy(&(xan_opt_kind_p(expected))))) {
        true
    } else if (al_truthy(&(xan_opt_kind_p(expected))) && al_truthy(&(xan_opt_kind_p(actual)))) {
        xan_kind_compat_p(tail(actual), tail(expected))
    } else if (al_truthy(&(xan_opt_kind_p(expected))) && (!al_truthy(&(xan_opt_kind_p(actual))))) {
        xan_kind_compat_p(actual, tail(expected))
    } else if (al_truthy(&(xan_tuple_kind_p(actual))) && al_truthy(&(xan_tuple_kind_p(expected)))) {
        xan_kind_list_compat_p(tail(actual), tail(expected))
    } else if (al_truthy(&(xan_values_kind_p(actual))) && al_truthy(&(xan_values_kind_p(expected)))) {
        xan_kind_list_compat_p(tail(actual), tail(expected))
    } else if (al_truthy(&(xan_values_kind_p(actual))) && (xan_proper_list_len(tail(actual)) == 1)) {
        xan_kind_compat_p(head(tail(actual)), expected)
    } else if (al_truthy(&(xan_values_kind_p(expected))) && (xan_proper_list_len(tail(expected)) == 1)) {
        xan_kind_compat_p(actual, head(tail(expected)))
    } else if (pairp(actual) &&
        al_eq(head(actual), sym("fn")) &&
        pairp(expected) &&
        al_eq(head(expected), sym("fn-eff"))) {
        (tail(actual) == tail(tail(expected)))
    } else if al_truthy(&(xan_t18_container_widen_compat_p(actual, expected))) {
        true
    } else {
        None
    }
}

/// True for an unvalidated (utd . K) kind.
pub fn xan_utd_p(k: Val) -> Val {
    (pairp(k) && al_eq(head(k), sym("utd")))
}

/// Strip a top-level unvalidated wrapper, leaving validated kinds unchanged.
pub fn xan_strip_utd(k: Val) -> Val {
    if al_truthy(&(xan_utd_p(k))) {
        tail(k)
    } else {
        k
    }
}

/// Kind of a value read from an unchecked position; opaque type parameters and 'any are left unchanged.
pub fn xan_utd_kind(k: Val) -> Val {
    if (k.is_none() || al_eq(k, sym("any")) || al_truthy(&(xan_utd_p(k)))) {
        k
    } else if (pairp(k) && al_eq(head(k), sym("tparam"))) {
        k
    } else {
        cons(sym("utd"), k)
    }
}

/// True for an unvalidated int, which may hold a BigInt, a float, nil or any other value at runtime.
pub fn xan_utd_int_p(k: Val) -> Val {
    (if al_truthy(&(xan_utd_p(k))) { xan_int_k_p(tail(k)) } else { None })
}

/// True for a canonical bool, literal nil, or unvalidated bool, usable only in truthiness positions.
pub fn xan_boolish_kind_p(k: Val) -> Val {
    if al_eq(k, sym("bool")) {
        true
    } else {
        if al_eq(k, sym("null")) {
            true
        } else {
            (if al_truthy(&(xan_utd_p(k))) { al_eq(tail(k), sym("bool")) } else { None })
        }
    }
}

/// True for bool, (? bool), or any union/nullable containing bool, none of which are canonicalized at runtime boundaries (V-04).
pub fn xan_bool_or_opt_bool_p(k: Val) -> Val {
    if al_eq(k, sym("bool")) {
        true
    } else if al_truthy(&(xan_opt_kind_p(k))) {
        xan_bool_or_opt_bool_p(tail(k))
    } else if al_truthy(&(xan_union_kind_p(k))) {
        xan_kind_list_has_bool_p(tail(k))
    } else {
        None
    }
}

/// Unwrap a 1-arg (values T) kind to T while leaving multi-value (values T1 T2 ...) and non-values kinds intact.
pub fn xan_unwrap_single_val(k: Val) -> Val {
    if (al_truthy(&(xan_values_kind_p(k))) && (xan_proper_list_len(tail(k)) == 1)) {
        head(tail(k))
    } else {
        k
    }
}

/// True for a multi-value (values T1 T2 ...) kind with 2 or more slots.
pub fn xan_multi_values_kind_p(k: Val) -> Val {
    (if al_truthy(&(xan_values_kind_p(k))) { (xan_proper_list_len(tail(k)) >= 2) } else { None })
}

/// Pointwise runtime-guarded kind compatibility across equal-length lists of slot kinds.
pub fn xan_kind_guard_list_compat_p(as_: Val, es: Val, allow_bool: Val) -> Val {
    if (as_.is_none() && es.is_none()) {
        true
    } else if (as_.is_none() || es.is_none()) {
        None
    } else if al_truthy(&(xan_kind_guard_compat_p(head(as_), head(es), allow_bool))) {
        xan_kind_guard_list_compat_p(tail(as_), tail(es), allow_bool)
    } else {
        None
    }
}

/// Kind compatibility at a runtime-checked boundary (call arg, ctor/updater field, result): the guard re-validates
/// the top-level shape, so (utd . K) passes where K is expected; unvalidated bool/(? bool) pass only with allow-bool,
/// and unvalidated tuples or non-bool values into (? T) fail closed to prevent V-01/V-02/V-05 laundering.
pub fn xan_kind_guard_compat_p(actual: Val, expected: Val, allow_bool: Val) -> Val {
    if al_truthy(&(xan_kind_compat_p(actual, expected))) {
        true
    } else if (al_truthy(&(xan_values_kind_p(actual))) && al_truthy(&(xan_values_kind_p(expected)))) {
        xan_kind_guard_list_compat_p(tail(actual), tail(expected), allow_bool)
    } else if (al_truthy(&(xan_values_kind_p(actual))) && (xan_proper_list_len(tail(actual)) == 1)) {
        xan_kind_guard_compat_p(head(tail(actual)), expected, allow_bool)
    } else if (al_truthy(&(xan_values_kind_p(expected))) && (xan_proper_list_len(tail(expected)) == 1)) {
        xan_kind_guard_compat_p(actual, head(tail(expected)), allow_bool)
    } else if (al_truthy(&(xan_utd_p(actual))) && (!al_truthy(&(xan_utd_p(expected))))) {
        let inner = tail(actual);
        if al_truthy(&(xan_t18_ref_container_kind_p(expected))) {
            None
        } else if al_truthy(&(xan_tuple_kind_p(inner))) {
            None
        } else if al_truthy(&(xan_opt_kind_p(expected))) {
            if al_truthy(&(allow_bool)) {
                if al_truthy(&(xan_bool_or_opt_bool_p(expected))) {
                    if al_truthy(&((if al_eq(inner, sym("bool")) { true } else { xan_bool_or_opt_bool_p(inner) }))) {
                        xan_kind_compat_p(inner, expected)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else if al_truthy(&(xan_union_kind_p(expected))) {
            if al_truthy(&(allow_bool)) {
                if al_truthy(&(xan_bool_or_opt_bool_p(expected))) {
                    if al_truthy(&((if al_eq(inner, sym("bool")) { true } else { xan_bool_or_opt_bool_p(inner) }))) {
                        xan_kind_compat_p(inner, expected)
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
            if al_truthy(&((if al_truthy(&(allow_bool)) { allow_bool } else { (!(al_eq(inner, sym("bool")))) }))) {
                xan_kind_compat_p(inner, expected)
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Reject a reserved or already-declared struct/data/type name (case-insensitively), then validate its type parameters.
// local
fn xan_check_type_decl(tn: Val, tps: Val, tlow: Val, tmap: Val, seen_low: Val, ctx: Val) -> Val {
    if (al_truthy(&(xan_sym_bang_p(tn))) ||
        al_truthy(&(xan_has_slash_p(tn.to_string()))) ||
        al_truthy(&(xan_reserved_op_p(tn))) ||
        al_truthy(&(xan_decl_reserved_type_name_p(tlow)))) {
        cons(None, concat("Cannot redefine reserved type/op '", tn.to_string(), "'"))
    } else if (tmap.contains_key(tn) || seen_low.contains_key(tlow)) {
        cons(None, concat("Duplicate type declaration '", tn.to_string(), "'"))
    } else {
        xan_validate_tparams(tps, ctx)
    }
}

/// First pass: collect type arities (tmap: sym -> arity) and raw type aliases (amap: sym -> (vec tparams target)),
/// rejecting case-insensitive duplicate type names across struct, data, and type declarations.
pub fn xan_collect_type_arities(forms: Val, tmap: Val, amap: Val, anames: Val, seen_low: Val) -> Val {
    if forms.is_none() {
        cons(true, vec![tmap, amap, reverse(anames)])
    } else {
        let f = head(forms);
        if (pairp(f) && al_truthy(&(xan_proper_list_p(f))) && symbolp(head(f))) {
            let hd = head(f);
            if (al_eq(hd, sym("struct")) || al_eq(hd, sym("defstruct")) || al_eq(hd, sym("data"))) {
                if (xan_proper_list_len(f) < 2) {
                    cons(None, concat("Malformed ", hd.to_string(), " declaration"))
                } else {
                    let hdr = xan_parse_type_header(head(tail(f)));
                    if hdr.is_none() {
                        xan_err_cat("Malformed header in ", hd.to_string())
                    } else {
                        let tn = head(hdr);
                        let tps = tail(hdr);
                        let tlow = string_downcase(tn.to_string());
                        xan_let_ok(
                            (_tc(xan_check_type_decl(tn, tps, tlow, tmap, seen_low, concat(hd.to_string(), " ", tn.to_string()))))(),
                            xan_collect_type_arities(tail(forms), map_put(tmap, tn, (if al_eq(hd, sym("data")) { xan_tmap_entry_data(tps) } else { xan_tmap_entry(tps) })), amap, anames, map_put(seen_low, tlow, true))
                        )
                    }
                }
            } else if al_eq(hd, sym("type")) {
                if (!(xan_proper_list_len(f) == 3)) {
                    cons(None, "Malformed type alias declaration")
                } else {
                    let hdr = xan_parse_type_header(head(tail(f)));
                    if hdr.is_none() {
                        cons(None, "Malformed header in type alias")
                    } else {
                        let tn = head(hdr);
                        let tps = tail(hdr);
                        let tlow = string_downcase(tn.to_string());
                        xan_let_ok(
                            (_tc(xan_check_type_decl(tn, tps, tlow, tmap, seen_low, concat("type ", tn.to_string()))))(),
                            xan_collect_type_arities(tail(forms), map_put(tmap, tn, xan_tmap_entry(tps)), map_put(amap, tn, vec![tps, nth(2, f)]), cons(tn, anames), map_put(seen_low, tlow, true))
                        )
                    }
                }
            } else {
                xan_collect_type_arities(tail(forms), tmap, amap, anames, seen_low)
            }
        } else {
            xan_collect_type_arities(tail(forms), tmap, amap, anames, seen_low)
        }
    }
}

/// Tail-recursively count AST nodes in a type expression up to a cap to prevent exponential alias blowup.
pub fn xan_type_node_count_loop(stk: Val, cnt: Val, cap: Val) -> Val {
    if (cnt > cap) {
        cnt
    } else if stk.is_none() {
        cnt
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if pairp(e) {
            xan_type_node_count_loop(cons(head(e), cons(tail(e), rem)), al_wrap((cnt + 1)), cap)
        } else {
            xan_type_node_count_loop(rem, al_wrap((cnt + 1)), cap)
        }
    }
}

/// Return true if a type expression stays within the 2048-node expansion size bound.
pub fn xan_type_size_ok_p(ty: Val) -> Val {
    (xan_type_node_count_loop(vec![ty], 0, 2048) <= 2048)
}

/// Substitute formal type parameters across a list of type expressions.
pub fn xan_subst_type_list(xs: Val, subst: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xan_subst_type_list(tail(xs), subst, cons(xan_subst_type(head(xs), subst), acc))
    }
}

/// Substitute effect parameters inside a (fn ... eff) annotation, splicing a capability list and dropping a pure
/// argument (`()` or `!pure`), so instantiating an effect-parameterized alias rewrites !e to its actual effects.
pub fn xan_subst_eff_list(xs: Val, subst: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let e = head(xs);
        let r = (if symbolp(e) { al_map_get_or(subst, e, e) } else { e });
        if (r.is_none() || (symbolp(r) && (string_downcase(r.to_string()) == "!pure"))) {
            xan_subst_eff_list(tail(xs), subst, acc)
        } else if (pairp(r) && al_truthy(&(xan_proper_list_p(r)))) {
            xan_subst_eff_list(tail(xs), subst, xan_rev_append(r, acc))
        } else {
            xan_subst_eff_list(tail(xs), subst, cons(r, acc))
        }
    }
}

/// Substitute effect parameters in a function type's effect annotation (a bare token or a capability list).
pub fn xan_subst_eff(eff: Val, subst: Val) -> Val {
    if eff.is_none() {
        None
    } else if symbolp(eff) {
        al_map_get_or(subst, eff, eff)
    } else if (pairp(eff) && al_truthy(&(xan_proper_list_p(eff)))) {
        xan_subst_eff_list(eff, subst, None)
    } else {
        eff
    }
}

/// Capture-avoiding substitution of type parameter bindings into a normalized alias target expression.
pub fn xan_subst_type(ty: Val, subst: Val) -> Val {
    if symbolp(ty) {
        al_map_get_or(subst, ty, ty)
    } else if (pairp(ty) && al_truthy(&(xan_proper_list_p(ty))) && symbolp(head(ty))) {
        let hd = head(ty);
        let hs = string_downcase(hd.to_string());
        let n = xan_proper_list_len(ty);
        if al_eq(hd, sym("quote")) {
            ty
        } else if (al_eq(hd, sym("__xan_nom")) || (hs == "struct")) {
            ty
        } else if (al_truthy(&(xan_sym_bang_p(hd))) &&
            (!(hs == "!vec")) &&
            (!(hs == "!map")) &&
            (!al_truthy(&(xan_packed_vec_base_p(xan_unbang_type_str(hd)))))) {
            xan_subst_eff(ty, subst)
        } else if ((hs == "?") && (n == 2)) {
            xan_collapse_opt_type(xan_subst_type(head(tail(ty)), subst))
        } else if ((hs == "or") && (n >= 3)) {
            let sargs = xan_subst_type_list(tail(ty), subst, None);
            let nr = xan_normalize_or_type(sargs);
            if al_truthy(&(head(nr))) {
                tail(nr)
            } else {
                cons(sym("or"), sargs)
            }
        } else if ((hs == "fn") && ((n == 3) || (n == 4)) && al_truthy(&(xan_proper_list_p(head(tail(ty)))))) {
            let ps = xan_subst_type_list(head(tail(ty)), subst, None);
            let rt = xan_subst_type(nth(2, ty), subst);
            if (n == 4) {
                vec![sym("fn"), ps, rt, xan_subst_eff(nth(3, ty), subst)]
            } else {
                vec![sym("fn"), ps, rt]
            }
        } else {
            cons(hd, xan_subst_type_list(tail(ty), subst, None))
        }
    } else {
        ty
    }
}

/// Normalize a list of type argument expressions against the alias DAG during cycle detection.
pub fn xan_norm_type_expr_list(xs: Val, tmap: Val, amap: Val, tp_set: Val, visiting: Val, norm_map: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(true, cons(reverse(acc), norm_map))
    } else {
        xan_let_ok(
            (r(xan_norm_type_expr(head(xs), tmap, amap, tp_set, visiting, norm_map)))(),
            xan_norm_type_expr_list(tail(xs), tmap, amap, tp_set, visiting, tail(r), cons(head(r), acc))
        )
    }
}

/// Expand a nullary use of a normalized alias record (vec tparams target), rejecting a missing type argument list.
// local
fn xan_alias_nullary(an: Val, narec: Val) -> Val {
    let atps = al_at(narec, 0);
    if (!atps.is_none()) {
        cons(
            None,
            concat("Type alias '", an.to_string(), "' expects ", xan_proper_list_len(atps).to_string(), " type argument(s)")
        )
    } else {
        cons(true, al_at(narec, 1))
    }
}

/// Instantiate a normalized parameterized alias record with expanded arguments, enforcing arity and the size cap.
// local
fn xan_alias_instantiate(an: Val, narec: Val, exp_args: Val) -> Val {
    let atps = al_at(narec, 0);
    if (!(xan_proper_list_len(exp_args) == xan_proper_list_len(atps))) {
        cons(None, concat("Type alias '", an.to_string(), "' arity mismatch"))
    } else {
        let inst = xan_subst_type(al_at(narec, 1), xan_bind_tparams(atps, exp_args, HashMap::new()));
        if (!al_truthy(&(xan_type_size_ok_p(inst)))) {
            cons(None, concat("Type alias expansion size limit exceeded for '", an.to_string(), "'"))
        } else {
            cons(true, inst)
        }
    }
}

/// Unwrap a (__xan_nom T) nominal marker to T so (struct T) names the struct itself; other types pass through.
// local
fn xan_strip_nom(ty: Val) -> Val {
    if (pairp(ty) && (xan_proper_list_len(ty) == 2) && al_eq(head(ty), sym("__xan_nom"))) {
        head(tail(ty))
    } else {
        ty
    }
}

/// Expand all type alias references within a type expression while detecting alias cycles via DFS,
/// wrapping 0-arity nominal struct/data references in (__xan_nom S) so outer type parameters never capture them.
pub fn xan_norm_type_expr(ty: Val, tmap: Val, amap: Val, tp_set: Val, visiting: Val, norm_map: Val) -> Val {
    if symbolp(ty) {
        if ((!tp_set.is_none()) && tp_set.contains_key(ty)) {
            cons(true, cons(ty, norm_map))
        } else if amap.contains_key(ty) {
            xan_let_ok(
                (nm1(xan_norm_one_alias(ty, tmap, amap, visiting, norm_map)))(anorm(xan_alias_nullary(ty, nm1.get(ty)))),
                cons(true, cons(anorm, nm1))
            )
        } else if ((!tmap.is_none()) && tmap.contains_key(ty) && (xan_tmap_arity(tmap, ty) == 0)) {
            cons(true, cons(vec![sym("__xan_nom"), ty], norm_map))
        } else {
            cons(true, cons(ty, norm_map))
        }
    } else if (pairp(ty) && al_truthy(&(xan_proper_list_p(ty))) && symbolp(head(ty))) {
        let hd = head(ty);
        let hs = string_downcase(hd.to_string());
        let args = tail(ty);
        let n = xan_proper_list_len(ty);
        if al_eq(hd, sym("quote")) {
            cons(true, cons(ty, norm_map))
        } else if ((hs == "?") && (n == 2)) {
            xan_let_ok(
                (ir(xan_norm_type_expr(head(args), tmap, amap, tp_set, visiting, norm_map)))(),
                cons(true, cons(xan_collapse_opt_type(head(ir)), tail(ir)))
            )
        } else if ((hs == "or") && (n >= 3)) {
            xan_let_ok(
                (ar(xan_norm_type_expr_list(args, tmap, amap, tp_set, visiting, norm_map, None)))(nr(xan_normalize_or_type(head(ar)))),
                cons(true, cons(nr, tail(ar)))
            )
        } else if ((hs == "fn") && ((n == 3) || (n == 4)) && al_truthy(&(xan_proper_list_p(head(args))))) {
            xan_let_ok(
                (pr(xan_norm_type_expr_list(head(args), tmap, amap, tp_set, visiting, norm_map, None)))(rr(xan_norm_type_expr(head(tail(args)), tmap, amap, tp_set, visiting, tail(pr)))),
                cons(
                    true,
                    cons(
                        if (n == 4) {
                            vec![sym("fn"), head(pr), head(rr), nth(3, ty)]
                        } else {
                            vec![sym("fn"), head(pr), head(rr)]
                        },
                        tail(rr)
                    )
                )
            )
        } else if ((hs == "struct") && (n == 2) && symbolp(head(args))) {
            xan_let_ok(
                (sr(xan_norm_type_expr(head(args), tmap, amap, None, visiting, norm_map)))(),
                cons(true, cons(vec![sym("struct"), xan_strip_nom(head(sr))], tail(sr)))
            )
        } else if amap.contains_key(hd) {
            xan_let_ok(
                (nm1(xan_norm_one_alias(hd, tmap, amap, visiting, norm_map)))(
                    ar(xan_norm_type_expr_list(args, tmap, amap, tp_set, visiting, nm1, None)),
                    inst(xan_alias_instantiate(hd, tail(ar).get(hd), head(ar)))
                ),
                cons(true, cons(inst, tail(ar)))
            )
        } else {
            xan_let_ok(
                (ar(xan_norm_type_expr_list(args, tmap, amap, tp_set, visiting, norm_map, None)))(),
                cons(true, cons(cons(hd, head(ar)), tail(ar)))
            )
        }
    } else {
        cons(true, cons(ty, norm_map))
    }
}

/// Normalize one type alias via memoized DFS, rejecting direct, mutual, parameterized, and nested cycles.
pub fn xan_norm_one_alias(an: Val, tmap: Val, amap: Val, visiting: Val, norm_map: Val) -> Val {
    if visiting.contains_key(an) {
        cons(None, concat("Cyclic type alias involving '", an.to_string(), "'"))
    } else if norm_map.contains_key(an) {
        cons(true, norm_map)
    } else {
        let arec = amap.get(an);
        let tps = al_at(arec, 0);
        let target = al_at(arec, 1);
        let tp_set = xan_mod_bind_syms(tps, HashMap::new());
        xan_let_ok(
            (er(xan_norm_type_expr(target, tmap, amap, tp_set, map_put(visiting, an, true), norm_map)))(),
            {
                let ntgt = head(er);
                let nm1 = tail(er);
                if (!al_truthy(&(xan_type_size_ok_p(ntgt)))) {
                    cons(None, concat("Type alias expansion size limit exceeded for '", an.to_string(), "'"))
                } else if (!(al_truthy(&(xan_type_expr_expanded_p(ntgt, tmap, tp_set, tp_set, true))))) {
                    cons(
                        None,
                        concat("Invalid expanded target type in type alias '", an.to_string(), "': ", ntgt.to_string())
                    )
                } else {
                    cons(true, map_put(nm1, an, vec![tps, ntgt]))
                }
            }
        )
    }
}

/// Verify syntactic well-formedness and arity of every declared type alias target before DAG normalization.
pub fn xan_check_alias_targets(anames: Val, tmap: Val, amap: Val) -> Val {
    if anames.is_none() {
        cons(true, None)
    } else {
        let an = head(anames);
        let arec = amap.get(an);
        let tps = al_at(arec, 0);
        let target = al_at(arec, 1);
        let tp_set = xan_mod_bind_syms(tps, HashMap::new());
        if (!(al_truthy(&(xan_type_expr_p(target, tmap, tp_set, tp_set, true))))) {
            cons(None, concat("Invalid target type in type alias '", an.to_string(), "': ", target.to_string()))
        } else {
            xan_check_alias_targets(tail(anames), tmap, amap)
        }
    }
}

/// Normalize all declared type aliases into an alias-free DAG map, rejecting any cycle.
pub fn xan_norm_all_aliases(anames: Val, tmap: Val, amap: Val, norm_map: Val) -> Val {
    if anames.is_none() {
        cons(true, norm_map)
    } else {
        xan_let_ok(
            (nm1(xan_norm_one_alias(head(anames), tmap, amap, HashMap::new(), norm_map)))(),
            xan_norm_all_aliases(tail(anames), tmap, amap, nm1)
        )
    }
}

/// Validate all type alias targets, reject all cycles, and return the normalized alias-expansion map.
pub fn xan_validate_and_norm_aliases(anames: Val, tmap: Val, amap: Val) -> Val {
    if anames.is_none() {
        cons(true, HashMap::new())
    } else {
        xan_let_ok(
            (_chk(xan_check_alias_targets(anames, tmap, amap)))(),
            xan_norm_all_aliases(anames, tmap, amap, HashMap::new())
        )
    }
}

/// Expand normalized type aliases across a list of type expressions.
pub fn xan_expand_type_list(xs: Val, norm_amap: Val, tp_set: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(true, reverse(acc))
    } else {
        xan_let_ok(
            (r(xan_expand_type(head(xs), norm_amap, tp_set)))(),
            xan_expand_type_list(tail(xs), norm_amap, tp_set, cons(r, acc))
        )
    }
}

/// Expand all normalized type aliases in a type expression with capture-avoiding substitution and size cap.
pub fn xan_expand_type(ty: Val, norm_amap: Val, tp_set: Val) -> Val {
    if symbolp(ty) {
        if ((!tp_set.is_none()) && tp_set.contains_key(ty)) {
            cons(true, ty)
        } else if norm_amap.contains_key(ty) {
            xan_alias_nullary(ty, norm_amap.get(ty))
        } else {
            cons(true, ty)
        }
    } else if (pairp(ty) && al_truthy(&(xan_proper_list_p(ty))) && symbolp(head(ty))) {
        let hd = head(ty);
        let hs = string_downcase(hd.to_string());
        let args = tail(ty);
        let n = xan_proper_list_len(ty);
        if al_eq(hd, sym("__xan_nom")) {
            cons(true, ty)
        } else if al_eq(hd, sym("quote")) {
            cons(true, ty)
        } else if ((hs == "?") && (n == 2)) {
            xan_let_ok(
                (ir(xan_expand_type(head(args), norm_amap, tp_set)))(),
                cons(true, xan_collapse_opt_type(ir))
            )
        } else if ((hs == "or") && (n >= 3)) {
            xan_let_ok(
                (eargs(xan_expand_type_list(args, norm_amap, tp_set, None)))(nr(xan_normalize_or_type(eargs))),
                cons(true, nr)
            )
        } else if ((hs == "fn") && ((n == 3) || (n == 4)) && al_truthy(&(xan_proper_list_p(head(args))))) {
            xan_let_ok(
                (pr(xan_expand_type_list(head(args), norm_amap, tp_set, None)))(rr(xan_expand_type(head(tail(args)), norm_amap, tp_set))),
                cons(true, (if (n == 4) { vec![sym("fn"), pr, rr, nth(3, ty)] } else { vec![sym("fn"), pr, rr] }))
            )
        } else if ((hs == "struct") && (n == 2) && symbolp(head(args))) {
            xan_let_ok(
                (sr(xan_expand_type(head(args), norm_amap, None)))(),
                cons(true, vec![sym("struct"), xan_strip_nom(sr)])
            )
        } else if norm_amap.contains_key(hd) {
            xan_let_ok(
                (exp_args(xan_expand_type_list(args, norm_amap, tp_set, None)))(),
                xan_alias_instantiate(hd, norm_amap.get(hd), exp_args)
            )
        } else {
            xan_let_ok(
                (exp_args(xan_expand_type_list(args, norm_amap, tp_set, None)))(),
                cons(true, cons(hd, exp_args))
            )
        }
    } else {
        cons(true, ty)
    }
}

/// Return true if a type expression is a length-indexed vector form such as (i64-vec N), (!u8-vec N) or (vec T N).
/// The index is today's literal or, since Wave-T12, a length VARIABLE bound by the enclosing generic header.
pub fn xan_tylen_indexed_p(ty: Val, tp_set: Val) -> Val {
    if pairp(ty) {
        if al_truthy(&(xan_proper_list_p(ty))) {
            if symbolp(head(ty)) {
                {
                    let bs = xan_unbang_type_str(head(ty));
                    let n = xan_proper_list_len(tail(ty));
                    al_or(
                        if (bs == "vec") {
                            (if (n == 2) { xan_t12_tylen_slot_p(nth(2, ty), tp_set) } else { None })
                        } else {
                            None
                        },
                        || if al_truthy(&(xan_packed_vec_base_p(bs))) {
                            (if (n == 1) { xan_t12_tylen_slot_p(head(tail(ty)), tp_set) } else { None })
                        } else {
                            None
                        }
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

/// Walk every cons cell of a type expression looking for a length index the verifier would not discharge.
pub fn xan_tylen_free_loop(stk: Val, tp_set: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if (!pairp(e)) {
            xan_tylen_free_loop(rem, tp_set)
        } else if (al_eq(head(e), sym("__xan_ref")) && pairp(tail(e))) {
            xan_tylen_free_loop(cons(head(tail(e)), rem), tp_set)
        } else if al_truthy(&(xan_tylen_indexed_p(e, tp_set))) {
            None
        } else {
            xan_tylen_free_loop(cons(head(e), cons(tail(e), rem)), tp_set)
        }
    }
}

/// Recognize a length index whose base carries no modelled length builtin, which today is exactly the float-lane
/// packed vectors (`(f64-vec N)`, `(f32-vec N)`, and their `!`-unique spellings). The verifier models no float lanes,
/// so such an index can never become a checked obligation and must fail closed instead of passing vacuously.
/// A SYMBOLIC index on a float lane is a well-formed annotation that simply contributes nothing (Wave-T12 #5),
/// so only a LITERAL index on an unmodelled lane keeps today's hard rejection and its exact message.
pub fn xan_tylen_unmodelled_p(ty: Val, tp_set: Val) -> Val {
    if al_truthy(&(xan_tylen_indexed_p(ty, tp_set))) {
        if al_truthy(&(xan_t12_tylen_literal_index_p(ty))) {
            xan_tylen_len_op(xan_unbang_type_str(head(ty))).is_none()
        } else {
            None
        }
    } else {
        None
    }
}

/// Walk every cons cell of a type expression looking for a length index on unmodelled float lanes, so the rejection
/// names its real cause instead of the generic unchecked-index message.
pub fn xan_tylen_unmodelled_loop(stk: Val, tp_set: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if (!pairp(e)) {
            xan_tylen_unmodelled_loop(rem, tp_set)
        } else if (al_eq(head(e), sym("__xan_ref")) && pairp(tail(e))) {
            xan_tylen_unmodelled_loop(cons(head(tail(e)), rem), tp_set)
        } else if al_truthy(&(xan_tylen_unmodelled_p(e, tp_set))) {
            true
        } else {
            xan_tylen_unmodelled_loop(cons(head(e), cons(tail(e), rem)), tp_set)
        }
    }
}

/// True when a type expression nowhere carries a length index the verifier cannot model.
pub fn xan_tylen_modelled_ok_p(ty: Val, tp_set: Val) -> Val {
    (xan_tylen_unmodelled_loop(vec![ty], tp_set)).is_none()
}

/// Enforce that a length index appears only where the verifier turns it into a checked obligation: the top level of
/// a parameter type (implicit requires) or of a def return type (implicit ensures), and only on a base whose length
/// the verifier models. Everywhere else it fails closed, so no field, variant, binder, nested annotation or
/// unmodelled float lane can assert a length nothing proves. In an effectful signature the index is inert:
/// effectful bodies raise no VCs and pure code cannot call them, so nothing assumes it.
pub fn xan_tylen_pos_ok_p(ty: Val, allow_top: Val, tp_set: Val) -> Val {
    if (al_truthy(&(allow_top)) &&
        al_truthy(&(xan_tylen_indexed_p(ty, tp_set))) &&
        (!(al_truthy(&(xan_tylen_unmodelled_p(ty, tp_set)))))) {
        xan_tylen_free_loop(vec![tail(ty)], tp_set)
    } else {
        xan_tylen_free_loop(vec![ty], tp_set)
    }
}

/// Admit an expanded type only if every length index is on a modelled base and sits where the caller discharges it.
// local
fn xan_check_tylen_exp(exp: Val, ctx: Val, allow_len: Val, tp_set: Val) -> Val {
    if (!(al_truthy(&(xan_tylen_modelled_ok_p(exp, tp_set))))) {
        cons(None, concat("Unmodelled float-lane length index in ", ctx, ": ", exp.to_string()))
    } else if (!(al_truthy(&(xan_tylen_pos_ok_p(exp, allow_len, tp_set))))) {
        cons(None, concat("Unchecked vector length index in ", ctx, ": ", exp.to_string()))
    } else {
        cons(true, exp)
    }
}

/// Validate a raw value-position type expression (forbidding top-level (values ...)), expand aliases, and re-validate,
/// admitting a top-level length index only where the caller discharges it.
pub fn xan_resolve_type_expr_in(ty: Val, tmap: Val, norm_amap: Val, tp_set: Val, ep_set: Val, ctx: Val, allow_len: Val) -> Val {
    if (!(al_truthy(&(xan_type_expr_p(ty, tmap, tp_set, ep_set, None))))) {
        let diag = xan_t21c_diagnose_bad_vec_len(ty, tp_set);
        cons(
            None,
            (if (!diag.is_none()) { diag } else { concat("Invalid type in ", ctx, ": ", ty.to_string()) })
        )
    } else {
        xan_let_ok(
            (_rf(xan_t12_check_refine_pos_in(ty, tmap, norm_amap, tp_set, ctx, allow_len)))(exp(xan_t12_expand_type(ty, tmap, norm_amap, tp_set, allow_len))),
            if (!(al_truthy(&(xan_type_expr_expanded_p(exp, tmap, tp_set, ep_set, None))))) {
                cons(None, concat("Invalid expanded type in ", ctx, ": ", exp.to_string()))
            } else {
                xan_check_tylen_exp(exp, ctx, allow_len, tp_set)
            }
        )
    }
}

/// Validate a value-position type expression, rejecting every length index because nothing discharges it here.
pub fn xan_resolve_type_expr(ty: Val, tmap: Val, norm_amap: Val, tp_set: Val, ep_set: Val, ctx: Val) -> Val {
    xan_resolve_type_expr_in(ty, tmap, norm_amap, tp_set, ep_set, ctx, None)
}

/// Validate a function parameter type, where a top-level length index becomes an implicit requires.
pub fn xan_resolve_param_type_expr(ty: Val, tmap: Val, norm_amap: Val, tp_set: Val, ep_set: Val, ctx: Val) -> Val {
    xan_resolve_type_expr_in(ty, tmap, norm_amap, tp_set, ep_set, ctx, true)
}

/// Validate a raw return-position type expression (permitting top-level (values ...)), expand aliases, and re-validate,
/// admitting a top-level length index only where the caller discharges it.
pub fn xan_resolve_ret_type_expr_in(ty: Val, tmap: Val, norm_amap: Val, tp_set: Val, ep_set: Val, ctx: Val, allow_len: Val) -> Val {
    if (!(al_truthy(&(xan_type_expr_p(ty, tmap, tp_set, ep_set, true))))) {
        let diag = xan_t21c_diagnose_bad_vec_len(ty, tp_set);
        cons(
            None,
            if (!diag.is_none()) {
                diag
            } else {
                concat("Invalid return type in ", ctx, ": ", ty.to_string())
            }
        )
    } else {
        xan_let_ok(
            (_rf(xan_t12_check_refine_pos_in(ty, tmap, norm_amap, tp_set, ctx, allow_len)))(exp(xan_t12_expand_type(ty, tmap, norm_amap, tp_set, allow_len))),
            if (!(al_truthy(&(xan_type_expr_expanded_p(exp, tmap, tp_set, ep_set, true))))) {
                cons(None, concat("Invalid expanded return type in ", ctx, ": ", exp.to_string()))
            } else {
                xan_check_tylen_exp(exp, ctx, allow_len, tp_set)
            }
        )
    }
}

/// Validate a return-position type expression, rejecting every length index because nothing discharges it here.
pub fn xan_resolve_ret_type_expr(ty: Val, tmap: Val, norm_amap: Val, tp_set: Val, ep_set: Val, ctx: Val) -> Val {
    xan_resolve_ret_type_expr_in(ty, tmap, norm_amap, tp_set, ep_set, ctx, None)
}

/// Validate a def/defun return type, where a top-level length index becomes an implicit ensures on result.
pub fn xan_resolve_def_ret_type_expr(ty: Val, tmap: Val, norm_amap: Val, tp_set: Val, ep_set: Val, ctx: Val) -> Val {
    xan_resolve_ret_type_expr_in(ty, tmap, norm_amap, tp_set, ep_set, ctx, true)
}

/// Verify that a list of binder/parameter/type-param symbols contains only valid, non-duplicate identifiers.
pub fn xan_check_unique_syms(syms: Val, seen: Val, ctx: Val) -> Val {
    if syms.is_none() {
        cons(true, None)
    } else {
        let s = head(syms);
        if ((!symbolp(s)) || s.is_none() || al_eq(s, true)) {
            cons(None, concat("Invalid binder in ", ctx, ": ", s.to_string()))
        } else if seen.contains_key(s) {
            cons(None, concat("Duplicate binder '", s.to_string(), "' in ", ctx))
        } else {
            xan_check_unique_syms(tail(syms), map_put(seen, s, true), ctx)
        }
    }
}

/// Parse and validate (name type) field specifications for a struct or ADT variant, expanding type aliases.
pub fn xan_parse_field_specs(fs: Val, tmap: Val, norm_amap: Val, tp_set: Val, ctx: Val, seen: Val, acc: Val) -> Val {
    if fs.is_none() {
        cons(true, reverse(acc))
    } else {
        let f = head(fs);
        if (!(pairp(f) && (xan_proper_list_len(f) == 2) && al_truthy(&(xan_name_sym_p(head(f)))))) {
            xan_err_cat("Malformed field spec in ", ctx)
        } else {
            let fnm = head(f);
            let fty = head(tail(f));
            if seen.contains_key(fnm) {
                cons(None, concat("Duplicate field '", fnm.to_string(), "' in ", ctx))
            } else {
                xan_let_ok(
                    (ef(xan_t12_resolve_field_type(fty, tmap, norm_amap, tp_set, ctx)))(),
                    xan_parse_field_specs(tail(fs), tmap, norm_amap, tp_set, ctx, map_put(seen, fnm, true), cons(cons(fnm, ef), acc))
                )
            }
        }
    }
}

/// Parse ADT variant declarations, checking uniqueness, builtin shadowing, and alias-expanded field types.
pub fn xan_parse_data_variants(dname: Val, vs: Val, tmap: Val, norm_amap: Val, tp_set: Val, vmap: Val, acc: Val) -> Val {
    if vs.is_none() {
        cons(true, cons(reverse(acc), vmap))
    } else {
        let v = head(vs);
        if al_truthy(&(xan_name_sym_p(v))) {
            if al_truthy(&(xan_reserved_op_p(v))) {
                cons(None, concat("Data variant cannot shadow builtin '", v.to_string(), "'"))
            } else if vmap.contains_key(v) {
                cons(None, concat("Duplicate data variant '", v.to_string(), "'"))
            } else {
                let vrec = vec![dname, v, None];
                xan_parse_data_variants(dname, tail(vs), tmap, norm_amap, tp_set, map_put(vmap, v, vrec), cons(cons(v, None), acc))
            }
        } else if (pairp(v) &&
            al_truthy(&(xan_proper_list_p(v))) &&
            symbolp(head(v)) &&
            (!head(v).is_none()) &&
            (!(al_eq(head(v), true)))) {
            let vn = head(v);
            if al_truthy(&(xan_reserved_op_p(vn))) {
                cons(None, concat("Data variant cannot shadow builtin '", vn.to_string(), "'"))
            } else if vmap.contains_key(vn) {
                cons(None, concat("Duplicate data variant '", vn.to_string(), "'"))
            } else {
                xan_let_ok(
                    (fr(xan_parse_field_specs(tail(v), tmap, norm_amap, tp_set, concat("variant ", vn.to_string()), HashMap::new(), None)))(),
                    {
                        let vrec = vec![dname, vn, fr];
                        xan_parse_data_variants(dname, tail(vs), tmap, norm_amap, tp_set, map_put(vmap, vn, vrec), cons(cons(vn, fr), acc))
                    }
                )
            }
        } else {
            xan_err_cat("Malformed variant in data ", dname.to_string())
        }
    }
}

/// Detect cyclic struct definitions (struct A -> struct B -> struct A), respecting bound type parameters and __xan_nom refs.
pub fn xan_type_struct_refs(ty: Val, smap: Val, tp_set: Val, acc: Val) -> Val {
    if symbolp(ty) {
        if ((tp_set.is_none() || (!tp_set.contains_key(ty))) && smap.contains_key(ty)) {
            cons(ty, acc)
        } else {
            acc
        }
    } else if (pairp(ty) && al_truthy(&(xan_proper_list_p(ty)))) {
        let hd = head(ty);
        if al_eq(hd, sym("__xan_ref")) {
            xan_type_struct_refs(xan_t12_fty_base(ty), smap, tp_set, acc)
        } else if (symbolp(hd) && (al_eq(hd, sym("__xan_nom")) || (string_downcase(hd.to_string()) == "struct"))) {
            xan_type_struct_refs_list(tail(ty), smap, None, acc)
        } else if (symbolp(hd) &&
            (string_downcase(hd.to_string()) == "fn") &&
            ((xan_proper_list_len(ty) == 3) || (xan_proper_list_len(ty) == 4)) &&
            al_truthy(&(xan_proper_list_p(head(tail(ty)))))) {
            xan_type_struct_refs(nth(2, ty), smap, tp_set, xan_type_struct_refs_list(head(tail(ty)), smap, tp_set, acc))
        } else {
            let acc1 = (if (symbolp(hd) && smap.contains_key(hd)) { cons(hd, acc) } else { acc });
            xan_type_struct_refs_list(tail(ty), smap, tp_set, acc1)
        }
    } else {
        acc
    }
}

/// Collect struct names referenced across a list of type expressions for cycle detection.
pub fn xan_type_struct_refs_list(xs: Val, smap: Val, tp_set: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xan_type_struct_refs_list(tail(xs), smap, tp_set, xan_type_struct_refs(head(xs), smap, tp_set, acc))
    }
}

/// Collect all struct names referenced in a struct's field types.
pub fn xan_struct_fields_refs(fields: Val, smap: Val, tp_set: Val, acc: Val) -> Val {
    if fields.is_none() {
        acc
    } else {
        xan_struct_fields_refs(tail(fields), smap, tp_set, xan_type_struct_refs(tail(head(fields)), smap, tp_set, acc))
    }
}

/// DFS cycle detector rejecting mutually recursive or self-referential struct definitions.
pub fn xan_check_struct_cycle_dfs(sn: Val, smap: Val, visiting: Val, visited: Val) -> Val {
    if visiting.contains_key(sn) {
        cons(None, concat("Cyclic struct definition involving '", sn.to_string(), "'"))
    } else if visited.contains_key(sn) {
        cons(true, visited)
    } else {
        let srec = smap.get(sn);
        let tp_set = xan_mod_bind_syms(al_at(srec, 0), HashMap::new());
        let refs = xan_struct_fields_refs(al_at(srec, 1), smap, tp_set, None);
        xan_check_struct_cycle_refs(refs, smap, map_put(visiting, sn, true), visited, sn)
    }
}

/// Traverse outgoing struct-type reference edges during struct cycle DFS.
pub fn xan_check_struct_cycle_refs(refs: Val, smap: Val, visiting: Val, visited: Val, cur: Val) -> Val {
    if refs.is_none() {
        cons(true, map_put(visited, cur, true))
    } else {
        xan_let_ok(
            (r(xan_check_struct_cycle_dfs(head(refs), smap, visiting, visited)))(),
            xan_check_struct_cycle_refs(tail(refs), smap, visiting, r, cur)
        )
    }
}

/// Verify that no struct definition in the program participates in a value-type cycle.
pub fn xan_check_all_struct_cycles(snames: Val, smap: Val, visited: Val) -> Val {
    if snames.is_none() {
        cons(true, None)
    } else {
        xan_let_ok(
            (r(xan_check_struct_cycle_dfs(head(snames), smap, HashMap::new(), visited)))(),
            xan_check_all_struct_cycles(tail(snames), smap, r)
        )
    }
}

/// Parse a single trailing &rest parameter (bare xs, typed (xs (list T)), or refined (xs (list T) pred)) for def/defun.
pub fn xan_parse_rest_param(tail_2: Val, tmap: Val, norm_amap: Val, tp_set: Val, ep_set: Val, ctx: Val, seen: Val, names: Val, types: Val, has_t: Val, reqs: Val) -> Val {
    if (tail_2.is_none() || (!pairp(tail_2)) || (!tail(tail_2).is_none())) {
        cons(
            None,
            concat("Malformed &rest parameter in ", ctx, ": expected exactly one trailing parameter")
        )
    } else {
        let p = head(tail_2);
        if symbolp(p) {
            if (p.is_none() || al_eq(p, true) || al_truthy(&(xan_rest_kw_p(p)))) {
                xan_err_cat("Invalid &rest parameter name in ", ctx)
            } else if seen.contains_key(p) {
                cons(None, concat("Duplicate parameter '", p.to_string(), "' in ", ctx))
            } else {
                cons(true, vec![reverse(cons(p, names)), reverse(cons(None, types)), has_t, reverse(reqs), true])
            }
        } else if (pairp(p) &&
            ((xan_proper_list_len(p) == 2) || (xan_proper_list_len(p) == 3)) &&
            al_truthy(&(xan_name_sym_p(head(p)))) &&
            (!al_truthy(&(xan_rest_kw_p(head(p)))))) {
            let pn = head(p);
            let pt = head(tail(p));
            if seen.contains_key(pn) {
                cons(None, concat("Duplicate parameter '", pn.to_string(), "' in ", ctx))
            } else {
                xan_let_ok(
                    (ept(xan_resolve_type_expr(pt, tmap, norm_amap, tp_set, ep_set, ctx)))(),
                    if (!al_truthy(&(xan_rest_type_valid_p(ept)))) {
                        cons(
                            None,
                            concat("Invalid &rest parameter type for '", pn.to_string(), "' in ", ctx, ": expected list or (list T), got ", ept.to_string())
                        )
                    } else {
                        {
                            let nreqs = (if (xan_proper_list_len(p) == 3) { cons(nth(2, p), reqs) } else { reqs });
                            cons(true, vec![reverse(cons(pn, names)), reverse(cons(ept, types)), true, reverse(nreqs), true])
                        }
                    }
                )
            }
        } else {
            xan_err_cat("Malformed &rest parameter spec in ", ctx)
        }
    }
}

/// Parse parameters (with optional inline type, inline refinement, and trailing &rest), expanding type aliases.
/// Returns (cons t (vec pnames ptypes has-typed inline-reqs has-rest))
pub fn xan_parse_params(ps: Val, tmap: Val, norm_amap: Val, tp_set: Val, ep_set: Val, ctx: Val, seen: Val, names: Val, types: Val, has_t: Val, reqs: Val) -> Val {
    if ps.is_none() {
        cons(true, vec![reverse(names), reverse(types), has_t, reverse(reqs), None])
    } else if (!pairp(ps)) {
        xan_err_cat("Malformed parameter list in ", ctx)
    } else {
        let p = head(ps);
        if al_truthy(&(xan_rest_kw_p(p))) {
            xan_parse_rest_param(tail(ps), tmap, norm_amap, tp_set, ep_set, ctx, seen, names, types, has_t, reqs)
        } else if symbolp(p) {
            if (p.is_none() || al_eq(p, true)) {
                xan_err_cat("Invalid parameter name in ", ctx)
            } else if seen.contains_key(p) {
                cons(None, concat("Duplicate parameter '", p.to_string(), "' in ", ctx))
            } else {
                xan_parse_params(tail(ps), tmap, norm_amap, tp_set, ep_set, ctx, map_put(seen, p, true), cons(p, names), cons(None, types), has_t, reqs)
            }
        } else if (pairp(p) &&
            ((xan_proper_list_len(p) == 2) || (xan_proper_list_len(p) == 3)) &&
            al_truthy(&(xan_name_sym_p(head(p)))) &&
            (!al_truthy(&(xan_rest_kw_p(head(p)))))) {
            let pn = head(p);
            let pt = head(tail(p));
            if seen.contains_key(pn) {
                cons(None, concat("Duplicate parameter '", pn.to_string(), "' in ", ctx))
            } else {
                xan_let_ok(
                    (ept(xan_resolve_param_type_expr(pt, tmap, norm_amap, tp_set, ep_set, ctx)))(),
                    {
                        let nreqs = (if (xan_proper_list_len(p) == 3) { cons(nth(2, p), reqs) } else { reqs });
                        xan_parse_params(tail(ps), tmap, norm_amap, tp_set, ep_set, ctx, map_put(seen, pn, true), cons(pn, names), cons(ept, types), true, nreqs)
                    }
                )
            }
        } else {
            xan_err_cat("Malformed parameter spec in ", ctx)
        }
    }
}

/// Resolve annotations now, retaining them on binders for the symbolic RHS check.
pub fn xan_norm_let_binds(binds: Val, tmap: Val, norm_amap: Val, tp_set: Val, ep_set: Val, ctx: Val, acc: Val) -> Val {
    if binds.is_none() {
        cons(true, reverse(acc))
    } else if (!pairp(binds)) {
        xan_err_cat("Malformed let bindings in ", ctx)
    } else {
        let b = head(binds);
        let lp = (if (pairp(b) && (xan_proper_list_len(b) == 2)) { xan_let_lhs_parts(head(b)) } else { None });
        if lp.is_none() {
            xan_err_cat("Malformed let binding in ", ctx)
        } else {
            xan_let_ok(
                (nlhs(
                    if symbolp(head(b)) {
                        cons(true, head(lp))
                    } else {
                        xan_let_ok(
                            (ty(xan_resolve_type_expr(tail(lp), tmap, norm_amap, tp_set, ep_set, ctx)))(),
                            cons(true, vec![head(lp), ty])
                        )
                    }
                ))(nrhs(xan_norm_let_expr(head(tail(b)), tmap, norm_amap, tp_set, ep_set, ctx))),
                xan_norm_let_binds(tail(binds), tmap, norm_amap, tp_set, ep_set, ctx, cons(vec![nlhs, nrhs], acc))
            )
        }
    }
}

/// Resolve annotations on typed let/let*/par-let bindings across a list of expressions.
pub fn xan_norm_let_list(xs: Val, tmap: Val, norm_amap: Val, tp_set: Val, ep_set: Val, ctx: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(true, reverse(acc))
    } else {
        xan_let_ok(
            (r(xan_norm_let_expr(head(xs), tmap, norm_amap, tp_set, ep_set, ctx)))(),
            xan_norm_let_list(tail(xs), tmap, norm_amap, tp_set, ep_set, ctx, cons(r, acc))
        )
    }
}

/// Resolve annotations on typed let bindings inside cond clauses.
pub fn xan_norm_let_cond(cls: Val, tmap: Val, norm_amap: Val, tp_set: Val, ep_set: Val, ctx: Val, acc: Val) -> Val {
    if cls.is_none() {
        cons(true, reverse(acc))
    } else {
        let cl = head(cls);
        if (pairp(cl) && al_truthy(&(xan_proper_list_p(cl)))) {
            xan_let_ok(
                (r(xan_norm_let_list(cl, tmap, norm_amap, tp_set, ep_set, ctx, None)))(),
                xan_norm_let_cond(tail(cls), tmap, norm_amap, tp_set, ep_set, ctx, cons(r, acc))
            )
        } else {
            xan_norm_let_cond(tail(cls), tmap, norm_amap, tp_set, ep_set, ctx, cons(cl, acc))
        }
    }
}

/// Resolve annotations on typed let bindings inside case clause bodies while preserving literal keys.
pub fn xan_norm_let_case(cls: Val, tmap: Val, norm_amap: Val, tp_set: Val, ep_set: Val, ctx: Val, acc: Val) -> Val {
    if cls.is_none() {
        cons(true, reverse(acc))
    } else {
        let cl = head(cls);
        if (pairp(cl) && al_truthy(&(xan_proper_list_p(cl))) && pairp(tail(cl))) {
            xan_let_ok(
                (r(xan_norm_let_list(tail(cl), tmap, norm_amap, tp_set, ep_set, ctx, None)))(),
                xan_norm_let_case(tail(cls), tmap, norm_amap, tp_set, ep_set, ctx, cons(cons(head(cl), r), acc))
            )
        } else {
            xan_norm_let_case(tail(cls), tmap, norm_amap, tp_set, ep_set, ctx, cons(cl, acc))
        }
    }
}

/// Resolve annotations on typed let bindings inside match :when guards and clause bodies while preserving patterns.
pub fn xan_norm_let_match(cls: Val, tmap: Val, norm_amap: Val, tp_set: Val, ep_set: Val, ctx: Val, acc: Val) -> Val {
    if cls.is_none() {
        cons(true, reverse(acc))
    } else {
        let cl = head(cls);
        let sr = xan_split_match_clause(cl);
        if (al_at(sr, 0)).is_none() {
            xan_norm_let_match(tail(cls), tmap, norm_amap, tp_set, ep_set, ctx, cons(cl, acc))
        } else {
            xan_let_ok(
                (ng(
                    if al_truthy(&(al_at(sr, 2))) {
                        xan_norm_let_expr(al_at(sr, 3), tmap, norm_amap, tp_set, ep_set, ctx)
                    } else {
                        cons(true, None)
                    }
                ))(nb(xan_norm_let_list(al_at(sr, 4), tmap, norm_amap, tp_set, ep_set, ctx, None))),
                {
                    let ncl = if al_truthy(&(al_at(sr, 2))) {
                        cons(al_at(sr, 1), cons(sym(":when"), cons(ng, nb)))
                    } else {
                        cons(al_at(sr, 1), nb)
                    };
                    xan_norm_let_match(tail(cls), tmap, norm_amap, tp_set, ep_set, ctx, cons(ncl, acc))
                }
            )
        }
    }
}

/// Recursively resolve typed let/let*/par-let binding annotations in an expression, skipping quotes/patterns.
pub fn xan_norm_let_expr(expr: Val, tmap: Val, norm_amap: Val, tp_set: Val, ep_set: Val, ctx: Val) -> Val {
    if (!(pairp(expr) && al_truthy(&(xan_proper_list_p(expr))))) {
        cons(true, expr)
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if (!symbolp(hd)) {
            xan_norm_let_list(expr, tmap, norm_amap, tp_set, ep_set, ctx, None)
        } else if (al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")) || al_eq(hd, sym("__xan_float"))) {
            cons(true, expr)
        } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) && pairp(args)) {
            xan_let_ok(
                (nb(xan_norm_let_binds(head(args), tmap, norm_amap, tp_set, ep_set, ctx, None)))(nbody(xan_norm_let_list(tail(args), tmap, norm_amap, tp_set, ep_set, ctx, None))),
                cons(true, cons(hd, cons(nb, nbody)))
            )
        } else if ((al_eq(hd, sym("bind")) || al_eq(hd, sym("mv-let"))) && pairp(args) && pairp(tail(args))) {
            xan_let_ok(
                (np(xan_norm_let_expr(head(tail(args)), tmap, norm_amap, tp_set, ep_set, ctx)))(nbody(xan_norm_let_list(tail(tail(args)), tmap, norm_amap, tp_set, ep_set, ctx, None))),
                cons(true, cons(hd, cons(head(args), cons(np, nbody))))
            )
        } else if (al_eq(hd, sym("cond")) && pairp(args)) {
            xan_let_ok(
                (nc(xan_norm_let_cond(args, tmap, norm_amap, tp_set, ep_set, ctx, None)))(),
                cons(true, cons(hd, nc))
            )
        } else if (al_eq(hd, sym("case")) && pairp(args)) {
            xan_let_ok(
                (ns(xan_norm_let_expr(head(args), tmap, norm_amap, tp_set, ep_set, ctx)))(nc(xan_norm_let_case(tail(args), tmap, norm_amap, tp_set, ep_set, ctx, None))),
                cons(true, cons(hd, cons(ns, nc)))
            )
        } else if (al_eq(hd, sym("match")) && pairp(args)) {
            xan_let_ok(
                (ns(xan_norm_let_expr(head(args), tmap, norm_amap, tp_set, ep_set, ctx)))(nc(xan_norm_let_match(tail(args), tmap, norm_amap, tp_set, ep_set, ctx, None))),
                cons(true, cons(hd, cons(ns, nc)))
            )
        } else if (al_eq(hd, sym("lambda")) && pairp(args)) {
            if (pairp(tail(args)) &&
                al_truthy(&(xan_arrow_sym_p(head(tail(args))))) &&
                pairp(tail(tail(args)))) {
                xan_let_ok(
                    (nbody(xan_norm_let_list(tail(tail(tail(args))), tmap, norm_amap, tp_set, ep_set, ctx, None)))(),
                    cons(true, cons(hd, cons(head(args), cons(head(tail(args)), cons(nth(2, args), nbody)))))
                )
            } else {
                xan_let_ok(
                    (nbody(xan_norm_let_list(tail(args), tmap, norm_amap, tp_set, ep_set, ctx, None)))(),
                    cons(true, cons(hd, cons(head(args), nbody)))
                )
            }
        } else {
            xan_let_ok(
                (na(xan_norm_let_list(args, tmap, norm_amap, tp_set, ep_set, ctx, None)))(),
                cons(true, cons(hd, na))
            )
        }
    }
}

/// Parse contract clauses (requires / ensures / decreases) before function body
pub fn xan_parse_clauses(rest: Val, reqs: Val, ens: Val, decs: Val) -> Val {
    if rest.is_none() {
        vec![reverse(reqs), reverse(ens), reverse(decs), None]
    } else {
        let f = head(rest);
        if (pairp(f) && al_truthy(&(xan_proper_list_p(f))) && symbolp(head(f))) {
            if al_eq(head(f), sym("requires")) {
                xan_parse_clauses(tail(rest), xan_rev_append(tail(f), reqs), ens, decs)
            } else if al_eq(head(f), sym("ensures")) {
                xan_parse_clauses(tail(rest), reqs, xan_rev_append(tail(f), ens), decs)
            } else if al_eq(head(f), sym("decreases")) {
                xan_parse_clauses(tail(rest), reqs, ens, xan_rev_append(tail(f), decs))
            } else {
                vec![reverse(reqs), reverse(ens), reverse(decs), rest]
            }
        } else {
            vec![reverse(reqs), reverse(ens), reverse(decs), rest]
        }
    }
}

/// Explicit-stack mirror of the compiler's xa-ret-mentions-result-loop: does an unquoted `result` symbol occur
/// anywhere in a form, call heads included (quote and __xa_vec_lit subforms skipped)?
pub fn xan_cc_ret_mentions_result_loop(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if symbolp(e) {
            if (string_downcase(e.to_string()) == "result") {
                true
            } else {
                xan_cc_ret_mentions_result_loop(rem)
            }
        } else if pairp(e) {
            let hd = head(e);
            if (symbolp(hd) &&
                ((string_downcase(hd.to_string()) == "quote") || (hd.to_string() == "__xa_vec_lit"))) {
                xan_cc_ret_mentions_result_loop(rem)
            } else {
                xan_cc_ret_mentions_result_loop(cons(head(e), cons(tail(e), rem)))
            }
        } else {
            xan_cc_ret_mentions_result_loop(rem)
        }
    }
}

/// Mirror of the compiler's xa-ret-pred-head-p (second return-spec item starts with a refinement predicate).
pub fn xan_cc_ret_pred_head_p(p0: Val) -> Val {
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
                                                                                                        ((s == "mapp") || ((s == "numberp") || ((s == "stringp") || (s == "symbolp"))))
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

/// Decide exactly like the compiler's return splitter whether `(T0 P0)` is a refinement (type T0 plus runtime
/// ensures P0), so no contract the compiler emits is dropped (e.g. `(list (fail result))`, V-03).
pub fn xan_cc_ret_split_p(rawret: Val, tmap: Val, tp_set: Val, ep_set: Val) -> Val {
    if (!(pairp(rawret) && (xan_proper_list_len(rawret) == 2) && pairp(head(tail(rawret))))) {
        None
    } else {
        let t0 = head(rawret);
        let p0 = head(tail(rawret));
        let ment = if (!tp_set.contains_key(sym("result"))) {
            xan_cc_ret_mentions_result_loop(vec![p0])
        } else {
            None
        };
        if (!symbolp(t0)) {
            true
        } else {
            let ts = string_downcase(t0.to_string());
            if ((ts == "values") ||
                (ts == "fn") ||
                (ts == "struct") ||
                (ts == "?") ||
                (ts == "or") ||
                (ts == "tuple")) {
                None
            } else if ((!tmap.is_none()) && tmap.contains_key(t0)) {
                if (xan_tmap_arity(tmap, t0) > 0) {
                    ment
                } else {
                    true
                }
            } else if ((ts == "list") ||
                (ts == "vec") ||
                (ts == "pvec") ||
                (ts == "!vec") ||
                (ts == "future") ||
                (ts == "pid")) {
                if ((!al_truthy(&(ment))) &&
                    symbolp(head(p0)) &&
                    (string_downcase(head(p0).to_string()) == "or") &&
                    al_truthy(&(xan_type_expr_p(p0, tmap, tp_set, ep_set, None)))) {
                    None
                } else {
                    (if al_truthy(&(ment)) { ment } else { xan_cc_ret_pred_head_p(p0) })
                }
            } else if al_truthy(&(xan_packed_vec_base_p(xan_unbang_type_str(t0)))) {
                (if al_truthy(&(ment)) { ment } else { xan_cc_ret_pred_head_p(p0) })
            } else {
                true
            }
        }
    }
}

/// Build the implicit length invariant contributed by a length-indexed vector type, or nil when the type carries
/// no length or its element lanes are unmodelled floats (f32-vec/f64-vec stay fail-closed).
pub fn xan_tylen_fact(ty: Val, subj: Val) -> Val {
    if (!(pairp(ty) && al_truthy(&(xan_proper_list_p(ty))) && symbolp(head(ty)))) {
        None
    } else {
        let hd = head(ty);
        let bs = xan_unbang_type_str(hd);
        let n = xan_proper_list_len(tail(ty));
        if ((bs == "vec") && (n == 2) && al_truthy(&(xan_tylen_lit_p(nth(2, ty))))) {
            vec![sym("="), vec![sym("vec-len"), subj], nth(2, ty)]
        } else if (al_truthy(&(xan_packed_vec_base_p(bs))) &&
            (n == 1) &&
            al_truthy(&(xan_tylen_lit_p(head(tail(ty)))))) {
            let op = xan_tylen_len_op(bs);
            if op.is_none() {
                None
            } else {
                vec![sym("="), vec![op, subj], head(tail(ty))]
            }
        } else {
            None
        }
    }
}

/// Collect, in parameter order, the implicit length invariants a function's length-indexed parameter types assume.
pub fn xan_tylen_param_facts(names: Val, types: Val, acc: Val) -> Val {
    if (names.is_none() || types.is_none()) {
        reverse(acc)
    } else {
        let f = xan_tylen_fact(head(types), head(names));
        xan_tylen_param_facts(tail(names), tail(types), (if f.is_none() { acc } else { cons(f, acc) }))
    }
}

/// Build the proof obligation a length-indexed return type adds, so the length is checked rather than assumed.
pub fn xan_tylen_ret_ens(ty: Val) -> Val {
    let f = xan_tylen_fact(ty, sym("result"));
    if f.is_none() {
        None
    } else {
        vec![f]
    }
}

/// Parse a plain or polymorphic def/defun/def-/defun-local form ->
/// (cons t (vec nm pnames ptypes ret-ty cap-mode cap-spec reqs ens decs body fn-tparams fn-eparams has-rest))
pub fn xan_parse_defun(f: Val, tmap: Val, norm_amap: Val) -> Val {
    if (xan_proper_list_len(f) < 4) {
        cons(None, "Malformed def/defun form")
    } else {
        let hdr = xan_parse_def_header(head(tail(f)));
        let ps = nth(2, f);
        if hdr.is_none() {
            cons(None, "Invalid function header")
        } else if al_truthy(&(xan_reserved_op_p(head(hdr)))) {
            cons(None, concat("Cannot redefine builtin/special op '", head(hdr).to_string(), "'"))
        } else if (!al_truthy(&(xan_proper_list_p(ps)))) {
            xan_err_cat("Malformed parameter list in ", head(hdr).to_string())
        } else {
            let nm = head(hdr);
            let raw_ps = tail(hdr);
            xan_let_ok(
                (sp(xan_split_def_params(raw_ps, concat("function ", nm.to_string()))))(),
                {
                    let tps = head(sp);
                    let eps = tail(sp);
                    let tp_set = xan_mod_bind_syms(tps, HashMap::new());
                    let ep_set = xan_mod_bind_syms(eps, HashMap::new());
                    xan_let_ok(
                        (pv(xan_parse_params(ps, tmap, norm_amap, tp_set, ep_set, nm.to_string(), HashMap::new(), None, None, None, None)))(),
                        {
                            let pnames = al_at(pv, 0);
                            let ptypes = al_at(pv, 1);
                            let ireqs = al_at(pv, 3);
                            let has_rest = al_at(pv, 4);
                            let rest0 = tail(tail(tail(f)));
                            let has_ret = if pairp(rest0) {
                                (if al_truthy(&(xan_arrow_sym_p(head(rest0)))) { pairp(tail(rest0)) } else { None })
                            } else {
                                None
                            };
                            let ret_spec = (if al_truthy(&(has_ret)) { head(tail(rest0)) } else { None });
                            let ret_is_ref = (if al_truthy(&(has_ret)) { xan_cc_ret_split_p(ret_spec, tmap, tp_set, ep_set) } else { None });
                            let raw_ret_ty = if al_truthy(&(has_ret)) {
                                (if al_truthy(&(ret_is_ref)) { head(ret_spec) } else { ret_spec })
                            } else {
                                None
                            };
                            let iens = (if al_truthy(&(ret_is_ref)) { vec![head(tail(ret_spec))] } else { None });
                            xan_let_ok(
                                (_amb(
                                    if (al_truthy(&(ret_is_ref)) &&
                                            al_truthy(&(xan_type_expr_p(ret_spec, tmap, tp_set, ep_set, true)))) {
                                        cons(
                                            None,
                                            concat("Ambiguous return spec in ", nm.to_string(), ": the compiler treats it as a refinement because it mentions `result`", " (rename the `result`/`Result` type or alias)")
                                        )
                                    } else {
                                        cons(true, None)
                                    }
                                ))(
                                    ret_ty(
                                        if al_truthy(&(has_ret)) {
                                            xan_resolve_def_ret_type_expr(raw_ret_ty, tmap, norm_amap, tp_set, ep_set, concat("return type of ", nm.to_string()))
                                        } else {
                                            cons(true, None)
                                        }
                                    )
                                ),
                                {
                                    let rest1 = (if al_truthy(&(has_ret)) { tail(tail(rest0)) } else { rest0 });
                                    let has_cap = if pairp(rest1) {
                                        (if al_truthy(&(xan_cap_form_p(head(rest1)))) { pairp(tail(rest1)) } else { None })
                                    } else {
                                        None
                                    };
                                    let cinfo = if al_truthy(&(has_cap)) {
                                        xan_parse_fn_cap_spec(head(rest1), ep_set)
                                    } else {
                                        vec![sym("pure"), None, ""]
                                    };
                                    if (!((al_at(cinfo, 1)).is_none())) {
                                        cons(None, al_at(cinfo, 1))
                                    } else {
                                        xan_let_ok(
                                            (vlr(xan_t12_vlen_sig_facts(pnames, ptypes, ret_ty, tps, nm.to_string())))(
                                                rfp(xan_t12_refine_param_facts_in(ps, norm_amap, tp_set, nm.to_string(), None)),
                                                rfr(xan_t12_refine_ret_ens_in(raw_ret_ty, norm_amap, tp_set, nm.to_string()))
                                            ),
                                            {
                                                let rest2 = (if al_truthy(&(has_cap)) { tail(rest1) } else { rest1 });
                                                let pure_p = al_eq(al_at(cinfo, 0), sym("pure"));
                                                let lreqs = if al_truthy(&(pure_p)) {
                                                    xan_append_fast(xan_t12_implicit_param_facts(pnames, ptypes), xan_append_fast(head(vlr), rfp))
                                                } else {
                                                    None
                                                };
                                                let lens = xan_append_fast(
                                                    if al_truthy(&(pure_p)) {
                                                        xan_append_fast(xan_t12_implicit_ret_ens(ret_ty), tail(vlr))
                                                    } else {
                                                        None
                                                    },
                                                    rfr
                                                );
                                                let clv = xan_parse_clauses(rest2, reverse(xan_append_fast(lreqs, ireqs)), reverse(xan_append_fast(iens, lens)), None);
                                                let reqs = al_at(clv, 0);
                                                let ens = al_at(clv, 1);
                                                let decs = al_at(clv, 2);
                                                let body = al_at(clv, 3);
                                                if body.is_none() {
                                                    cons(None, concat("Empty function body in ", nm.to_string()))
                                                } else {
                                                    xan_let_ok(
                                                        (reqs1(xan_norm_let_list(reqs, tmap, norm_amap, tp_set, ep_set, nm.to_string(), None)))(
                                                            ens1(xan_norm_let_list(ens, tmap, norm_amap, tp_set, ep_set, nm.to_string(), None)),
                                                            decs1(xan_norm_let_list(decs, tmap, norm_amap, tp_set, ep_set, nm.to_string(), None)),
                                                            body1(xan_norm_let_list(body, tmap, norm_amap, tp_set, ep_set, nm.to_string(), None))
                                                        ),
                                                        cons(
                                                            true,
                                                            vec![
                                                                nm,
                                                                pnames,
                                                                ptypes,
                                                                ret_ty,
                                                                al_at(cinfo, 0),
                                                                al_at(cinfo, 2),
                                                                reqs1,
                                                                ens1,
                                                                decs1,
                                                                body1,
                                                                tps,
                                                                eps,
                                                                has_rest
                                                            ]
                                                        )
                                                    )
                                                }
                                            }
                                        )
                                    }
                                }
                            )
                        }
                    )
                }
            )
        }
    }
}

/// Collect all declarations: structs, datas, defuns, laws
/// Returns (cons t (vec smap snames dmap vmap defuns dmap-fns laws effects allowed))
/// Generate module-flattened constructor aliases (mod__make-S) when a struct name contains '__'.
pub fn xan_struct_make_syms_loop(nstr: Val, i: Val, n: Val, acc: Val) -> Val {
    if (al_wrap((i + 1)) >= n) {
        acc
    } else if ((al_at(nstr, i) == 95) && (al_at(nstr, al_wrap((i + 1))) == 95)) {
        let cand = string_to_symbol(concat((&nstr[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), "__make-", (&nstr[al_wrap((i + 2))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)));
        xan_struct_make_syms_loop(nstr, al_wrap((i + 1)), n, cons(cand, acc))
    } else {
        xan_struct_make_syms_loop(nstr, al_wrap((i + 1)), n, acc)
    }
}

/// Return all valid make-S constructor symbol spellings for a struct (plain and module-flattened).
pub fn xan_struct_make_syms(sn: Val) -> Val {
    let nstr = string_downcase(sn.to_string());
    let mk1 = string_to_symbol(concat("make-", nstr));
    cons(mk1, xan_struct_make_syms_loop(nstr, 0, nstr.len(), None))
}

/// Collect generated accessor (S-f) and functional updater (S-with-f) symbols for a struct's fields.
pub fn xan_struct_field_op_syms(nstr: Val, fields: Val, acc: Val) -> Val {
    if fields.is_none() {
        reverse(acc)
    } else {
        let fn_ = string_downcase(head(head(fields)).to_string());
        xan_struct_field_op_syms(nstr, tail(fields), cons(
            string_to_symbol(concat(nstr, "-with-", fn_)),
            cons(string_to_symbol(concat(nstr, "-", fn_)), acc)
        ))
    }
}

/// Collect all auto-generated predicate, constructor, accessor, and updater symbols for a struct.
pub fn xan_struct_op_syms(sn: Val, fields: Val) -> Val {
    let nstr = string_downcase(sn.to_string());
    let mks = xan_struct_make_syms(sn);
    let pr = string_to_symbol(concat(nstr, "-p"));
    xan_append_fast(cons(pr, mks), xan_struct_field_op_syms(nstr, fields, None))
}

/// Collect generated field accessor (V-f) symbols for one ADT variant.
pub fn xan_data_var_field_op_syms(vstr: Val, fspecs: Val, acc: Val) -> Val {
    if fspecs.is_none() {
        reverse(acc)
    } else {
        let fn_ = string_downcase(head(head(fspecs)).to_string());
        xan_data_var_field_op_syms(vstr, tail(fspecs), cons(string_to_symbol(concat(vstr, "-", fn_)), acc))
    }
}

/// Collect constructor, predicate, and field-accessor symbols for all variants of an ADT.
pub fn xan_data_var_op_syms(vars: Val, acc: Val) -> Val {
    if vars.is_none() {
        acc
    } else {
        let v = head(vars);
        let vn = head(v);
        let vstr = string_downcase(vn.to_string());
        let fops = xan_data_var_field_op_syms(vstr, tail(v), None);
        xan_data_var_op_syms(tail(vars), xan_append_fast(acc, cons(vn, cons(string_to_symbol(concat(vstr, "-p")), fops))))
    }
}

/// Collect all auto-generated predicate, constructor, and accessor symbols for a data declaration.
pub fn xan_data_op_syms(dname: Val, vars: Val) -> Val {
    cons(
        string_to_symbol(concat(string_downcase(dname.to_string()), "-p")),
        xan_data_var_op_syms(vars, None)
    )
}

/// Reserve generated struct/ADT operator symbols, failing closed on builtin or user-definition collisions.
pub fn xan_claim_op_syms(ops: Val, used: Val, allowed: Val, ctx: Val) -> Val {
    if ops.is_none() {
        cons(true, cons(used, allowed))
    } else {
        let op = head(ops);
        if al_truthy(&(xan_reserved_op_p(op))) {
            cons(
                None,
                concat("Name collision in ", ctx, ": generated op '", op.to_string(), "' collides with reserved/builtin op")
            )
        } else if used.contains_key(op) {
            cons(
                None,
                concat("Name collision in ", ctx, ": generated op '", op.to_string(), "' collides with existing definition")
            )
        } else {
            xan_claim_op_syms(tail(ops), map_put(used, op, true), map_put(allowed, op, true), ctx)
        }
    }
}

/// Collect and validate all top-level struct, data, type, defun, and law declarations and check struct acyclicity.
pub fn xan_collect_decls(forms: Val, tmap: Val, norm_amap: Val, smap: Val, snames: Val, dmap: Val, vmap: Val, defuns: Val, fnmap: Val, laws: Val, effects: Val, allowed: Val, used: Val) -> Val {
    if forms.is_none() {
        xan_let_ok(
            (cr(xan_check_all_struct_cycles(reverse(snames), smap, HashMap::new())))(),
            cons(
                true,
                vec![smap, reverse(snames), dmap, vmap, reverse(defuns), fnmap, reverse(laws), effects, allowed]
            )
        )
    } else {
        let f = head(forms);
        if ((!pairp(f)) || (!al_truthy(&(xan_proper_list_p(f)))) || (!symbolp(head(f)))) {
            cons(None, "Unsupported non-list top-level form in verified program")
        } else {
            let hd = head(f);
            if (al_eq(hd, sym("struct")) || al_eq(hd, sym("defstruct"))) {
                let hdr = xan_parse_type_header(head(tail(f)));
                let sn = head(hdr);
                let tps = tail(hdr);
                let tchk = xan_validate_tparams(tps, concat("struct ", sn.to_string()));
                if (smap.contains_key(sn) || dmap.contains_key(sn)) {
                    cons(None, concat("Duplicate type definition '", sn.to_string(), "'"))
                } else if head(tchk).is_none() {
                    tchk
                } else {
                    let tp_set = xan_mod_bind_syms(tps, HashMap::new());
                    xan_let_ok(
                        (fr(xan_parse_field_specs(tail(tail(f)), tmap, norm_amap, tp_set, concat("struct ", sn.to_string()), HashMap::new(), None)))(cl(xan_claim_op_syms(xan_struct_op_syms(sn, fr), used, allowed, concat("struct ", sn.to_string())))),
                        {
                            let srec = vec![tps, fr];
                            xan_collect_decls(tail(forms), tmap, norm_amap, map_put(smap, sn, srec), cons(sn, snames), dmap, vmap, defuns, fnmap, laws, effects, tail(cl), head(cl))
                        }
                    )
                }
            } else if al_eq(hd, sym("data")) {
                let hdr = xan_parse_type_header(head(tail(f)));
                let dn = head(hdr);
                let tps = tail(hdr);
                let tchk = xan_validate_tparams(tps, concat("data ", dn.to_string()));
                if (smap.contains_key(dn) || dmap.contains_key(dn)) {
                    cons(None, concat("Duplicate type definition '", dn.to_string(), "'"))
                } else if head(tchk).is_none() {
                    tchk
                } else {
                    let tp_set = xan_mod_bind_syms(tps, HashMap::new());
                    xan_let_ok(
                        (vr(xan_parse_data_variants(dn, tail(tail(f)), tmap, norm_amap, tp_set, vmap, None)))(),
                        {
                            let vlist = head(vr);
                            let vmap1 = tail(vr);
                            let drec = vec![tps, vlist];
                            if vlist.is_none() {
                                cons(None, concat("Data type '", dn.to_string(), "' must have at least one variant"))
                            } else {
                                xan_let_ok(
                                    (cl(xan_claim_op_syms(xan_data_op_syms(dn, vlist), used, allowed, concat("data ", dn.to_string()))))(),
                                    xan_collect_decls(tail(forms), tmap, norm_amap, smap, snames, map_put(dmap, dn, drec), vmap1, defuns, fnmap, laws, effects, tail(cl), head(cl))
                                )
                            }
                        }
                    )
                }
            } else if al_eq(hd, sym("type")) {
                xan_collect_decls(tail(forms), tmap, norm_amap, smap, snames, dmap, vmap, defuns, fnmap, laws, effects, allowed, used)
            } else if al_truthy(&(xan_def_head_p(hd))) {
                xan_let_ok(
                    (d(xan_parse_defun(f, tmap, norm_amap)))(),
                    {
                        let nm = al_at(d, 0);
                        let cap_mode = al_at(d, 4);
                        if (fnmap.contains_key(nm) || used.contains_key(nm)) {
                            cons(
                                None,
                                concat("Name collision: function '", nm.to_string(), "' collides with existing function or struct/data op")
                            )
                        } else if (al_eq(cap_mode, sym("effect")) &&
                            ((!((al_at(d, 6)).is_none())) || (!((al_at(d, 7)).is_none())) || (!((al_at(d, 8)).is_none())))) {
                            cons(
                                None,
                                concat("Verification error in ", nm.to_string(), ": effectful function cannot have requires/ensures/decreases contracts")
                            )
                        } else {
                            let eff1 = (if al_eq(cap_mode, sym("effect")) { map_put(effects, nm, al_at(d, 5)) } else { effects });
                            let all1 = (if al_eq(cap_mode, sym("pure")) { map_put(allowed, nm, true) } else { allowed });
                            xan_collect_decls(tail(forms), tmap, norm_amap, smap, snames, dmap, vmap, cons(d, defuns), map_put(fnmap, nm, d), laws, eff1, all1, map_put(used, nm, true))
                        }
                    }
                )
            } else if (al_eq(hd, sym("law")) || al_eq(hd, sym("bidi-law")) || al_eq(hd, sym("verify-theorem"))) {
                if (!al_truthy(&(xan_law_form_valid_p(f)))) {
                    cons(None, "Malformed law/verify-theorem form")
                } else {
                    let lctx = concat("law ", head(tail(f)).to_string());
                    xan_let_ok(
                        (vchk(xan_check_unique_syms(nth(2, f), HashMap::new(), lctx)))(
                            nlhs(xan_norm_let_expr(nth(3, f), tmap, norm_amap, HashMap::new(), HashMap::new(), lctx)),
                            nrhs(xan_norm_let_expr(nth(4, f), tmap, norm_amap, HashMap::new(), HashMap::new(), lctx))
                        ),
                        {
                            let nf = vec![head(f), head(tail(f)), nth(2, f), nlhs, nrhs];
                            xan_collect_decls(tail(forms), tmap, norm_amap, smap, snames, dmap, vmap, defuns, fnmap, cons(nf, laws), effects, allowed, used)
                        }
                    )
                }
            } else if (al_eq(hd, sym("export")) || al_eq(hd, sym("export-c"))) {
                xan_collect_decls(tail(forms), tmap, norm_amap, smap, snames, dmap, vmap, defuns, fnmap, laws, effects, allowed, used)
            } else if al_eq(hd, sym("extern-c")) {
                let eff1 = if (pairp(tail(f)) && symbolp(head(tail(f)))) {
                    map_put(effects, head(tail(f)), "!ffi")
                } else {
                    effects
                };
                xan_collect_decls(tail(forms), tmap, norm_amap, smap, snames, dmap, vmap, defuns, fnmap, laws, eff1, allowed, used)
            } else {
                cons(None, concat("Unsupported top-level form (", hd.to_string(), ") in verified program"))
            }
        }
    }
}

/// Static Purity + Lexical Shadowing + Duplicate Binder + Match Exhaustiveness Auditor
/// Validate match pattern structure, arities, and (or ...) branch consistency while detecting duplicate binders.
pub fn xan_pat_collect_vars(pat: Val, vmap: Val, smap: Val, seen: Val, ctx: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || stringp(pat)) {
        cons(true, seen)
    } else if symbolp(pat) {
        if (al_eq(pat, sym("_")) || (vmap.contains_key(pat) && (al_at(vmap.get(pat), 2)).is_none())) {
            cons(true, seen)
        } else if seen.contains_key(pat) {
            cons(None, concat("Match error: duplicate pattern variable '", pat.to_string(), "' in ", ctx))
        } else {
            cons(true, map_put(seen, pat, true))
        }
    } else if (pairp(pat) && al_truthy(&(xan_proper_list_p(pat))) && symbolp(head(pat))) {
        let hd = head(pat);
        if (al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")) || al_eq(hd, sym("__xan_float"))) {
            cons(true, seen)
        } else if al_truthy(&(xan_t18a_pat_head_p(hd))) {
            xan_pat_collect_vars_list(tail(pat), vmap, smap, seen, ctx)
        } else if al_eq(hd, sym("or")) {
            if tail(pat).is_none() {
                xan_err_cat("Match error: empty (or) pattern in ", ctx)
            } else {
                xan_pat_check_or_alts(tail(pat), vmap, smap, seen, ctx, None)
            }
        } else if al_eq(hd, sym("cons")) {
            if (!(xan_proper_list_len(tail(pat)) == 2)) {
                xan_err_cat("Match error: cons pattern expects 2 args in ", ctx)
            } else {
                xan_pat_collect_vars_list(tail(pat), vmap, smap, seen, ctx)
            }
        } else if vmap.contains_key(hd) {
            let nf = xan_proper_list_len(al_at(vmap.get(hd), 2));
            if (!(xan_proper_list_len(tail(pat)) == nf)) {
                cons(
                    None,
                    concat("Match error: variant '", hd.to_string(), "' expects ", nf.to_string(), " fields in ", ctx)
                )
            } else {
                xan_pat_collect_vars_list(tail(pat), vmap, smap, seen, ctx)
            }
        } else if smap.contains_key(hd) {
            let nf = xan_proper_list_len(al_at(smap.get(hd), 1));
            if (!(xan_proper_list_len(tail(pat)) == nf)) {
                cons(
                    None,
                    concat("Match error: struct '", hd.to_string(), "' expects ", nf.to_string(), " fields in ", ctx)
                )
            } else {
                xan_pat_collect_vars_list(tail(pat), vmap, smap, seen, ctx)
            }
        } else {
            cons(None, concat("Match error: unknown pattern constructor '", hd.to_string(), "' in ", ctx))
        }
    } else {
        xan_err_cat("Match error: invalid pattern in ", ctx)
    }
}

/// Validate a sequence of nested match sub-patterns while accumulating bound variables.
pub fn xan_pat_collect_vars_list(ps: Val, vmap: Val, smap: Val, seen: Val, ctx: Val) -> Val {
    if ps.is_none() {
        cons(true, seen)
    } else {
        xan_let_ok(
            (r(xan_pat_collect_vars(head(ps), vmap, smap, seen, ctx)))(),
            xan_pat_collect_vars_list(tail(ps), vmap, smap, r, ctx)
        )
    }
}

/// Check that every key in a list is present in a comparison map.
pub fn xan_map_same_keys_loop<K, V>(ks: Vec<K>, m2: HashMap<K, V>) -> bool {
    xan_list_all_p(
        (|x| {
            m2.contains_key(x)
        }),
        ks
    )
}

/// Extract the list of variables bound by a match pattern (excluding wildcards, literals, and nullary ADTs).
pub fn xan_pat_var_list(pat: Val, vmap: Val, acc: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || stringp(pat)) {
        acc
    } else if symbolp(pat) {
        if (al_eq(pat, sym("_")) || (vmap.contains_key(pat) && (al_at(vmap.get(pat), 2)).is_none())) {
            acc
        } else {
            cons(pat, acc)
        }
    } else if (pairp(pat) && al_truthy(&(xan_proper_list_p(pat))) && symbolp(head(pat))) {
        if (al_eq(head(pat), sym("quote")) ||
            al_eq(head(pat), sym("__xa_vec_lit")) ||
            al_eq(head(pat), sym("__xan_float"))) {
            acc
        } else if al_eq(head(pat), sym("or")) {
            if pairp(tail(pat)) {
                xan_pat_var_list(head(tail(pat)), vmap, acc)
            } else {
                acc
            }
        } else {
            xan_pat_var_list_loop(tail(pat), vmap, acc)
        }
    } else {
        acc
    }
}

/// Collect pattern-bound variables across a list of sub-patterns.
pub fn xan_pat_var_list_loop(ps: Val, vmap: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        xan_pat_var_list_loop(tail(ps), vmap, xan_pat_var_list(head(ps), vmap, acc))
    }
}

/// Verify that every branch of an (or ...) pattern binds the exact same set of pattern variables.
pub fn xan_pat_check_or_alts(alts: Val, vmap: Val, smap: Val, outer_seen: Val, ctx: Val, ref_info: Val) -> Val {
    if alts.is_none() {
        cons(true, (if ref_info.is_none() { outer_seen } else { tail(ref_info) }))
    } else {
        xan_let_ok(
            (r(xan_pat_collect_vars(head(alts), vmap, smap, outer_seen, ctx)))(),
            {
                let alt_vars = xan_pat_var_list(head(alts), vmap, None);
                let alt_map = r;
                if ref_info.is_none() {
                    xan_pat_check_or_alts(tail(alts), vmap, smap, outer_seen, ctx, cons(alt_vars, alt_map))
                } else {
                    let ref_vars = head(ref_info);
                    let ref_map = tail(ref_info);
                    if (al_truthy(&(xan_map_same_keys_loop(ref_vars, alt_map))) &&
                        al_truthy(&(xan_map_same_keys_loop(alt_vars, ref_map)))) {
                        xan_pat_check_or_alts(tail(alts), vmap, smap, outer_seen, ctx, ref_info)
                    } else {
                        cons(None, concat("Match error: (or ...) alternatives bind different variables in ", ctx))
                    }
                }
            }
        )
    }
}

/// Return true if a match pattern always succeeds (wildcard or a variable that is not a nullary ADT constructor).
pub fn xan_pat_irrefutable_p(pat: Val, vmap: Val) -> Val {
    if al_eq(pat, sym("_")) {
        true
    } else if al_eq(pat, sym("__xt18a_end")) {
        None
    } else if al_truthy(&(xan_name_sym_p(pat))) {
        (!(vmap.contains_key(pat) && (al_at(vmap.get(pat), 2)).is_none()))
    } else {
        None
    }
}

/// Return the owning ADT name if a pattern matches a declared ADT constructor, else nil.
pub fn xan_pat_adt_type(pat: Val, vmap: Val) -> Val {
    if (symbolp(pat) && vmap.contains_key(pat) && (al_at(vmap.get(pat), 2)).is_none()) {
        al_at(vmap.get(pat), 0)
    } else if (pairp(pat) &&
        al_truthy(&(xan_proper_list_p(pat))) &&
        symbolp(head(pat)) &&
        vmap.contains_key(head(pat))) {
        al_at(vmap.get(head(pat)), 0)
    } else {
        None
    }
}

/// Return the constructor name if a pattern unconditionally covers that variant (nullary or all-irrefutable subpats).
pub fn xan_pat_top_ctor_covered(pat: Val, vmap: Val) -> Val {
    if (symbolp(pat) && vmap.contains_key(pat) && (al_at(vmap.get(pat), 2)).is_none()) {
        pat
    } else if (pairp(pat) &&
        al_truthy(&(xan_proper_list_p(pat))) &&
        symbolp(head(pat)) &&
        vmap.contains_key(head(pat))) {
        if al_truthy(&(xan_all_irref_pats_p(tail(pat), vmap))) {
            head(pat)
        } else {
            None
        }
    } else {
        None
    }
}

/// Check that every sub-pattern in a constructor pattern is irrefutable.
pub fn xan_all_irref_pats_p(ps: Val, vmap: Val) -> Val {
    if ps.is_none() {
        true
    } else {
        if al_truthy(&(xan_pat_irrefutable_p(head(ps), vmap))) {
            xan_all_irref_pats_p(tail(ps), vmap)
        } else {
            None
        }
    }
}

/// Distribute nested `(or ...)` patterns inside constructor arguments into a list of flat patterns (bounded by cap).
pub fn xan_dist_pat_or(pat: Val, cap: Val) -> Val {
    if (cap <= 0) {
        vec![pat]
    } else if (pairp(pat) && al_truthy(&(xan_proper_list_p(pat))) && al_eq(head(pat), sym("or"))) {
        xan_dist_pat_or_alts(tail(pat), cap, None)
    } else if (pairp(pat) &&
        al_truthy(&(xan_proper_list_p(pat))) &&
        symbolp(head(pat)) &&
        (!(al_eq(head(pat), sym("quote"))))) {
        let arg_lists = xan_dist_pat_args(tail(pat), cap);
        xan_wrap_ctor_arg_lists(head(pat), arg_lists, None)
    } else {
        vec![pat]
    }
}

/// Flatten alternatives of an `(or ...)` pattern for nested exhaustiveness distribution.
pub fn xan_dist_pat_or_alts(alts: Val, cap: Val, acc: Val) -> Val {
    if (alts.is_none() || (cap <= 0)) {
        reverse(acc)
    } else {
        let xs = xan_dist_pat_or(head(alts), cap);
        let n = xan_proper_list_len(xs);
        xan_dist_pat_or_alts(tail(alts), al_wrap((cap - n)), xan_rev_append(xs, acc))
    }
}

/// Cartesian-expand constructor argument lists that may contain nested `(or ...)` patterns, bounded by cap.
pub fn xan_dist_pat_args(args: Val, cap: Val) -> Val {
    if args.is_none() {
        vec![None]
    } else {
        let heads = xan_dist_pat_or(head(args), cap);
        let tails = xan_dist_pat_args(tail(args), cap);
        xan_cart_cons_pats(heads, tails, cap, None)
    }
}

/// Prepend each head pattern onto every tail pattern list up to cap total combinations.
pub fn xan_cart_cons_pats(heads: Val, tails: Val, cap: Val, acc: Val) -> Val {
    if (heads.is_none() || (cap <= 0)) {
        reverse(acc)
    } else {
        let row = xan_cons_each_tail(head(heads), tails, cap, None);
        let n = xan_proper_list_len(row);
        xan_cart_cons_pats(tail(heads), tails, al_wrap((cap - n)), xan_rev_append(row, acc))
    }
}

/// Prepend one head pattern onto each tail list up to cap entries.
pub fn xan_cons_each_tail(h: Val, tails: Val, cap: Val, acc: Val) -> Val {
    if (tails.is_none() || (cap <= 0)) {
        reverse(acc)
    } else {
        xan_cons_each_tail(h, tail(tails), al_wrap((cap - 1)), cons(cons(h, head(tails)), acc))
    }
}

/// Wrap each expanded constructor argument list back with its constructor head symbol.
pub fn xan_wrap_ctor_arg_lists(hd: Val, arg_lists: Val, acc: Val) -> Val {
    if arg_lists.is_none() {
        reverse(acc)
    } else {
        xan_wrap_ctor_arg_lists(hd, tail(arg_lists), cons(cons(hd, head(arg_lists)), acc))
    }
}

/// Push each distributed pattern as a coverage item into acc.
pub fn xan_push_or_items(pats: Val, hasg: Val, from_or: Val, acc: Val) -> Val {
    if pats.is_none() {
        acc
    } else {
        xan_push_or_items(tail(pats), hasg, from_or, cons(vec![head(pats), hasg, from_or], acc))
    }
}

/// Flatten top-level and nested (or ...) match patterns into individual (pat has-guard from-or) coverage items.
pub fn xan_expand_or_items(pat: Val, hasg: Val, from_or: Val, acc: Val) -> Val {
    if (pairp(pat) && al_truthy(&(xan_proper_list_p(pat))) && al_eq(head(pat), sym("or"))) {
        xan_expand_or_alts(tail(pat), hasg, acc)
    } else {
        let dpats = xan_dist_pat_or(pat, 64);
        xan_push_or_items(dpats, hasg, (if al_truthy(&(from_or)) { from_or } else { (!tail(dpats).is_none()) }), acc)
    }
}

/// Flatten each alternative of an (or ...) pattern into the coverage item list.
pub fn xan_expand_or_alts(alts: Val, hasg: Val, acc: Val) -> Val {
    if alts.is_none() {
        acc
    } else {
        xan_expand_or_alts(tail(alts), hasg, xan_expand_or_items(head(alts), hasg, true, acc))
    }
}

/// Expand all clauses of a match expression into a flat list of coverage items for exhaustiveness checking.
pub fn xan_expand_match_clauses(cls: Val, acc: Val) -> Val {
    if cls.is_none() {
        cons(true, reverse(acc))
    } else {
        let sr = xan_split_match_clause(head(cls));
        if (al_at(sr, 0)).is_none() {
            cons(None, "Match error: malformed match clause")
        } else {
            xan_expand_match_clauses(tail(cls), xan_expand_or_items(al_at(sr, 1), xan_t18a_real_guard_p(al_at(sr, 2), al_at(sr, 3)), None, acc))
        }
    }
}

/// Return true if every variant of an ADT is present in the covered-variant map.
pub fn xan_all_variants_cov_p(vlist: Val, cov_map: Val) -> Val {
    if vlist.is_none() {
        true
    } else if cov_map.contains_key(head(head(vlist))) {
        xan_all_variants_cov_p(tail(vlist), cov_map)
    } else {
        None
    }
}

/// Return true if any pattern item in a match expression references an ADT constructor.
pub fn xan_items_has_adt_p(items: Val, vmap: Val) -> Val {
    if items.is_none() {
        None
    } else if (!((xan_pat_adt_type(al_at(head(items), 0), vmap)).is_none())) {
        true
    } else {
        xan_items_has_adt_p(tail(items), vmap)
    }
}

/// Classify a literal match pattern as 'bool_true (t/'t), 'bool_false (nil/'nil), or nil.
pub fn xan_pat_bool_lit(pat: Val) -> Val {
    if al_eq(pat, true) {
        sym("bool_true")
    } else if pat.is_none() {
        sym("bool_false")
    } else if (pairp(pat) && (xan_proper_list_len(pat) == 2) && al_eq(head(pat), sym("quote"))) {
        if al_eq(head(tail(pat)), true) {
            sym("bool_true")
        } else if head(tail(pat)).is_none() {
            sym("bool_false")
        } else {
            None
        }
    } else {
        None
    }
}

/// Recursive nested-ADT exhaustiveness checker over unguarded pattern matrix
/// Filter expanded match coverage items down to unguarded patterns for nested-ADT exhaustiveness analysis.
pub fn xan_unguarded_pats(items: Val, acc: Val) -> Val {
    if items.is_none() {
        reverse(acc)
    } else {
        let it = head(items);
        if al_truthy(&(al_at(it, 1))) {
            xan_unguarded_pats(tail(items), acc)
        } else {
            xan_unguarded_pats(tail(items), cons(al_at(it, 0), acc))
        }
    }
}

/// Recursively verify whether a column of unguarded patterns exhausts an ADT (up to nesting depth 12).
pub fn xan_pat_list_exhaustive_p(pats: Val, dmap: Val, vmap: Val, depth: Val) -> Val {
    if ((depth > 12) || pats.is_none()) {
        None
    } else if al_truthy(&(xan_any_irref_in_pats_p(pats, vmap, (depth == 0)))) {
        true
    } else {
        let dname = xan_first_adt_in_pats(pats, vmap);
        if (dname.is_none() || (!dmap.contains_key(dname))) {
            None
        } else {
            xan_all_variants_nested_cov_p(al_at(dmap.get(dname), 1), pats, dmap, vmap, depth)
        }
    }
}

/// Return true if any pattern in a column is irrefutable (or top-level t wildcard).
pub fn xan_any_irref_in_pats_p(pats: Val, vmap: Val, allow_t_wild: Val) -> Val {
    if pats.is_none() {
        None
    } else {
        let p = head(pats);
        if (al_truthy(&(xan_pat_irrefutable_p(p, vmap))) || (al_truthy(&(allow_t_wild)) && al_eq(p, true))) {
            true
        } else {
            xan_any_irref_in_pats_p(tail(pats), vmap, allow_t_wild)
        }
    }
}

/// Find the first ADT type referenced in a pattern column to split nested exhaustiveness by constructor.
pub fn xan_first_adt_in_pats(pats: Val, vmap: Val) -> Val {
    if pats.is_none() {
        None
    } else {
        let a = xan_pat_adt_type(head(pats), vmap);
        if (!a.is_none()) {
            a
        } else {
            xan_first_adt_in_pats(tail(pats), vmap)
        }
    }
}

/// Specialize a pattern column to the sub-pattern rows matching one ADT variant constructor.
pub fn xan_collect_ctor_subpats(vn: Val, nf: Val, pats: Val, acc: Val) -> Val {
    if pats.is_none() {
        reverse(acc)
    } else {
        let p = head(pats);
        if ((nf == 0) && al_eq(p, vn)) {
            xan_collect_ctor_subpats(vn, nf, tail(pats), cons(None, acc))
        } else if (pairp(p) && al_eq(head(p), vn) && (xan_proper_list_len(tail(p)) == nf)) {
            xan_collect_ctor_subpats(vn, nf, tail(pats), cons(tail(p), acc))
        } else {
            xan_collect_ctor_subpats(vn, nf, tail(pats), acc)
        }
    }
}

/// Specialize a multi-column pattern matrix on column-0 ADT constructor `vn` (arity `nf`).
pub fn xan_spec_rows_ctor(vn: Val, nf: Val, rows: Val, vmap: Val, acc: Val) -> Val {
    if rows.is_none() {
        reverse(acc)
    } else {
        let row = head(rows);
        let p0 = head(row);
        let rest = tail(row);
        if ((nf == 0) && al_eq(p0, vn)) {
            xan_spec_rows_ctor(vn, nf, tail(rows), vmap, cons(rest, acc))
        } else if (pairp(p0) && al_eq(head(p0), vn) && (xan_proper_list_len(tail(p0)) == nf)) {
            xan_spec_rows_ctor(vn, nf, tail(rows), vmap, cons(xan_append_fast(tail(p0), rest), acc))
        } else if al_truthy(&(xan_pat_irrefutable_p(p0, vmap))) {
            xan_spec_rows_ctor(vn, nf, tail(rows), vmap, cons(xan_append_fast(xan_repeat_kind(nf, sym("_"), None), rest), acc))
        } else {
            xan_spec_rows_ctor(vn, nf, tail(rows), vmap, acc)
        }
    }
}

/// Keep only matrix rows whose column-0 pattern is irrefutable, dropping column 0.
pub fn xan_filter_irref_col0(rows: Val, vmap: Val, acc: Val) -> Val {
    if rows.is_none() {
        reverse(acc)
    } else {
        let row = head(rows);
        if al_truthy(&(xan_pat_irrefutable_p(head(row), vmap))) {
            xan_filter_irref_col0(tail(rows), vmap, cons(tail(row), acc))
        } else {
            xan_filter_irref_col0(tail(rows), vmap, acc)
        }
    }
}

/// Verify that every variant of an ADT has an exhaustive specialized sub-pattern matrix.
pub fn xan_all_variants_rows_cov_p(vlist: Val, rows: Val, dmap: Val, vmap: Val, depth: Val) -> Val {
    if vlist.is_none() {
        true
    } else {
        let v = head(vlist);
        let vn = head(v);
        let nf = xan_proper_list_len(tail(v));
        let srows = xan_spec_rows_ctor(vn, nf, rows, vmap, None);
        if al_truthy(&(xan_subpat_rows_exhaustive_p(srows, dmap, vmap, al_wrap((depth + 1))))) {
            xan_all_variants_rows_cov_p(tail(vlist), rows, dmap, vmap, depth)
        } else {
            None
        }
    }
}

/// Check whether specialized sub-pattern rows for one ADT constructor are exhaustive (supports multi-column nested ADTs).
pub fn xan_subpat_rows_exhaustive_p(rows: Val, dmap: Val, vmap: Val, depth: Val) -> Val {
    if ((depth > 12) || rows.is_none()) {
        None
    } else if head(rows).is_none() {
        true
    } else if tail(head(rows)).is_none() {
        xan_pat_list_exhaustive_p(xan_map_car(rows, None), dmap, vmap, al_wrap((depth + 1)))
    } else if al_truthy(&(xan_any_all_irref_row_p(rows, vmap))) {
        true
    } else {
        let col0 = xan_map_car(rows, None);
        let dname = xan_first_adt_in_pats(col0, vmap);
        if ((!dname.is_none()) && dmap.contains_key(dname)) {
            xan_all_variants_rows_cov_p(al_at(dmap.get(dname), 1), rows, dmap, vmap, depth)
        } else {
            xan_subpat_rows_exhaustive_p(xan_filter_irref_col0(rows, vmap, None), dmap, vmap, al_wrap((depth + 1)))
        }
    }
}

/// Extract the first element from each sub-pattern row for single-field nested ADT recursion.
pub fn xan_map_car(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xan_map_car(tail(xs), cons(head(head(xs)), acc))
    }
}

/// Check whether at least one multi-field constructor row has exclusively irrefutable field patterns.
pub fn xan_any_all_irref_row_p(rows: Val, vmap: Val) -> Val {
    if rows.is_none() {
        None
    } else if al_truthy(&(xan_all_irref_pats_p(head(rows), vmap))) {
        true
    } else {
        xan_any_all_irref_row_p(tail(rows), vmap)
    }
}

/// Verify that every variant of an ADT has exhaustive specialized sub-pattern rows.
pub fn xan_all_variants_nested_cov_p(vlist: Val, pats: Val, dmap: Val, vmap: Val, depth: Val) -> Val {
    if vlist.is_none() {
        true
    } else {
        let v = head(vlist);
        let vn = head(v);
        let nf = xan_proper_list_len(tail(v));
        let rows = xan_collect_ctor_subpats(vn, nf, pats, None);
        if al_truthy(&(xan_subpat_rows_exhaustive_p(rows, dmap, vmap, depth))) {
            xan_all_variants_nested_cov_p(tail(vlist), pats, dmap, vmap, depth)
        } else {
            None
        }
    }
}

/// Entrypoint for static match exhaustiveness auditing over ADT, Bool, and guarded match arms.
pub fn xan_check_match_exhaust(items: Val, has_adt: Val, cov_wild: Val, ung_bt: Val, ung_bf: Val, saw_guard: Val, prev_cov: Val, adt_ty: Val, mixed_adt: Val, ung_adts: Val, only_bool: Val, dmap: Val, vmap: Val, ctx: Val) -> Val {
    xan_check_match_exhaust_loop(items, items, has_adt, cov_wild, ung_bt, ung_bf, saw_guard, prev_cov, adt_ty, mixed_adt, ung_adts, only_bool, dmap, vmap, ctx)
}

/// Walk expanded match items enforcing guard fallbacks, forbidding t in (or ...), and checking ADT/Bool coverage.
pub fn xan_check_match_exhaust_loop(all_items: Val, items: Val, has_adt: Val, cov_wild: Val, ung_bt: Val, ung_bf: Val, saw_guard: Val, prev_cov: Val, adt_ty: Val, mixed_adt: Val, ung_adts: Val, only_bool: Val, dmap: Val, vmap: Val, ctx: Val) -> Val {
    if items.is_none() {
        let adt_cov = if (!adt_ty.is_none()) {
            if (!al_truthy(&(mixed_adt))) {
                if dmap.contains_key(adt_ty) {
                    al_or(
                        xan_all_variants_cov_p(al_at(dmap.get(adt_ty), 1), ung_adts),
                        || xan_pat_list_exhaustive_p(xan_unguarded_pats(all_items, None), dmap, vmap, 0)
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
        let bool_cov = if al_truthy(&(only_bool)) {
            (if al_truthy(&(ung_bt)) { ung_bf } else { None })
        } else {
            None
        };
        if (al_truthy(&(saw_guard)) &&
            (!al_truthy(&(cov_wild))) &&
            (!al_truthy(&(adt_cov))) &&
            (!al_truthy(&(bool_cov)))) {
            cons(
                None,
                concat("Match error in ", ctx, ": non-exhaustive match (guarded arm requires unguarded fallback)")
            )
        } else if (al_truthy(&(has_adt)) && (!al_truthy(&(cov_wild))) && (!al_truthy(&(adt_cov)))) {
            cons(None, concat("Match error in ", ctx, ": non-exhaustive ADT match"))
        } else if (al_truthy(&(only_bool)) &&
            (al_truthy(&(ung_bt)) || al_truthy(&(ung_bf))) &&
            (!al_truthy(&(cov_wild))) &&
            (!al_truthy(&(bool_cov)))) {
            cons(None, concat("Match error in ", ctx, ": non-exhaustive Bool match"))
        } else {
            cons(true, None)
        }
    } else {
        let it = head(items);
        let pat = al_at(it, 0);
        let hasg = al_at(it, 1);
        let from_or = al_at(it, 2);
        let is_or_te = (if al_truthy(&(from_or)) { al_eq(pat, true) } else { None });
        if (al_truthy(&(has_adt)) && al_truthy(&(is_or_te))) {
            cons(None, concat("Match error in ", ctx, ": t inside (or ...) is not an ADT wildcard"))
        } else {
            let is_last = tail(items).is_none();
            let irref = (if al_truthy(&(is_or_te)) { None } else { xan_pat_irrefutable_p(pat, vmap) });
            let atp = xan_pat_adt_type(pat, vmap);
            let nadt = (if adt_ty.is_none() { atp } else { adt_ty });
            let nmixed = if al_truthy(&(mixed_adt)) {
                mixed_adt
            } else {
                ((!adt_ty.is_none()) && ((!atp.is_none()) && (!(al_eq(adt_ty, atp)))))
            };
            let adt_done = if (!nadt.is_none()) {
                if (!al_truthy(&(nmixed))) {
                    if dmap.contains_key(nadt) {
                        xan_all_variants_cov_p(al_at(dmap.get(nadt), 1), ung_adts)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            };
            let now_prev = if al_truthy(&(prev_cov)) {
                prev_cov
            } else {
                if al_truthy(&(cov_wild)) {
                    cov_wild
                } else {
                    if al_truthy(&(adt_done)) {
                        adt_done
                    } else {
                        if al_truthy(&(only_bool)) {
                            (if al_truthy(&(ung_bt)) { ung_bf } else { None })
                        } else {
                            None
                        }
                    }
                }
            };
            if al_truthy(&(hasg)) {
                if (al_truthy(&(is_last)) && (!al_truthy(&(now_prev)))) {
                    cons(
                        None,
                        concat("Match error in ", ctx, ": non-exhaustive match (guarded arm requires unguarded fallback)")
                    )
                } else {
                    let nb = if al_truthy(&(only_bool)) {
                        (if al_truthy(&(irref)) { irref } else { (!xan_pat_bool_lit(pat).is_none()) })
                    } else {
                        None
                    };
                    xan_check_match_exhaust_loop(all_items, tail(items), has_adt, cov_wild, ung_bt, ung_bf, true, now_prev, nadt, nmixed, ung_adts, nb, dmap, vmap, ctx)
                }
            } else {
                let is_wc = if al_truthy(&(irref)) {
                    irref
                } else {
                    (if al_truthy(&(has_adt)) { ((!al_truthy(&(from_or))) && al_eq(pat, true)) } else { None })
                };
                let bl = xan_pat_bool_lit(pat);
                let nbt = (if al_truthy(&(ung_bt)) { ung_bt } else { al_eq(bl, sym("bool_true")) });
                let nbf = (if al_truthy(&(ung_bf)) { ung_bf } else { al_eq(bl, sym("bool_false")) });
                let cv = xan_pat_top_ctor_covered(pat, vmap);
                let nuadts = (if cv.is_none() { ung_adts } else { map_put(ung_adts, cv, true) });
                let nb = if al_truthy(&(only_bool)) {
                    (if al_truthy(&(is_wc)) { is_wc } else { (!bl.is_none()) })
                } else {
                    None
                };
                xan_check_match_exhaust_loop(all_items, tail(items), has_adt, (if al_truthy(&(cov_wild)) { cov_wild } else { is_wc }), nbt, nbf, saw_guard, now_prev, nadt, nmixed, nuadts, nb, dmap, vmap, ctx)
            }
        }
    }
}

/// Pure expression auditor: purity, value leaks, binder uniqueness, typed bind/lambda validation, builtin shadow, match exhaustiveness
/// Validate typed binder/lambda parameter specs against tmap/norm-amap/tp-set/ep-set, rejecting unique '!' types (even via aliases).
pub fn xan_audit_typed_specs(pspecs: Val, tctx: Val, role: Val, ctx: Val) -> Val {
    if pspecs.is_none() {
        cons(true, None)
    } else {
        let sp = head(pspecs);
        if (!(al_truthy(&(al_at(sp, 1))))) {
            xan_audit_typed_specs(tail(pspecs), tctx, role, ctx)
        } else {
            xan_let_ok(
                (exp(xan_resolve_type_expr(al_at(sp, 2), al_at(tctx, 0), al_at(tctx, 1), al_at(tctx, 2), al_at(tctx, 3), concat(role, " '", (al_at(sp, 0)).to_string(), "' in ", ctx))))(),
                if al_truthy(&(xan_type_is_unique_p(exp))) {
                    cons(
                        None,
                        concat("Unique '!' type is forbidden in ", role, " '", (al_at(sp, 0)).to_string(), "' in ", ctx, ": ", exp.to_string())
                    )
                } else {
                    xan_audit_typed_specs(tail(pspecs), tctx, role, ctx)
                }
            )
        }
    }
}

/// Validate a typed &rest lambda parameter spec against tctx, enforcing list / (list T) shape and non-unique elements.
pub fn xan_audit_rest_spec(has_rest: Val, rsp: Val, tctx: Val, ctx: Val) -> Val {
    if ((!al_truthy(&(has_rest))) || rsp.is_none() || (!(al_truthy(&(al_at(rsp, 1)))))) {
        cons(true, None)
    } else {
        xan_let_ok(
            (exp(xan_resolve_type_expr(al_at(rsp, 2), al_at(tctx, 0), al_at(tctx, 1), al_at(tctx, 2), al_at(tctx, 3), concat("&rest lambda parameter '", (al_at(rsp, 0)).to_string(), "' in ", ctx))))(),
            (if al_truthy(&(xan_type_is_unique_p(exp))) { cons(
                None,
                concat("Unique '!' type is forbidden in &rest lambda parameter '", (al_at(rsp, 0)).to_string(), "' in ", ctx, ": ", exp.to_string())
            ) } else { (if (!al_truthy(&(xan_rest_type_valid_p(exp)))) { cons(
                None,
                concat("Invalid &rest lambda parameter type for '", (al_at(rsp, 0)).to_string(), "' in ", ctx, ": expected list or (list T), got ", exp.to_string())
            ) } else { cons(true, None) }) })
        )
    }
}

/// Split a lambda and audit its parameter, &rest, and return annotations (no unique '!' return), yielding the split vec.
// local
fn xan_audit_lambda_sig(expr: Val, tctx: Val, ctx: Val) -> Val {
    xan_let_ok(
        (lv(xan_split_lambda(expr, ctx)))(
            _pt(xan_audit_typed_specs(al_at(lv, 1), tctx, "lambda parameter", ctx)),
            _rst(xan_audit_rest_spec(al_at(lv, 6), al_at(lv, 7), tctx, ctx)),
            _rt(
                if al_truthy(&(al_at(lv, 3))) {
                    xan_let_ok(
                        (rexp(xan_resolve_ret_type_expr(al_at(lv, 4), al_at(tctx, 0), al_at(tctx, 1), al_at(tctx, 2), al_at(tctx, 3), concat("lambda return type in ", ctx))))(),
                        if al_truthy(&(xan_type_is_unique_p(rexp))) {
                            cons(
                                None,
                                concat("Unique '!' type is forbidden in lambda return type in ", ctx, ": ", rexp.to_string())
                            )
                        } else {
                            cons(true, rexp)
                        }
                    )
                } else {
                    cons(true, None)
                }
            )
        ),
        cons(true, lv)
    )
}

/// Validate embedded typed bind/mv-let, let annotations, and lambda annotations inside let/let*/par-let bindings of effectful bodies.
pub fn xan_audit_eff_let_binds(binds: Val, bnd: Val, seq_p: Val, tctx: Val, ctx: Val) -> Val {
    if (!pairp(binds)) {
        cons(true, bnd)
    } else {
        let b = head(binds);
        let lp = (if (pairp(b) && (xan_proper_list_len(b) == 2)) { xan_let_lhs_parts(head(b)) } else { None });
        if (!lp.is_none()) {
            let nm = head(lp);
            xan_let_ok(
                (_t(
                    if tail(lp).is_none() {
                        cons(true, None)
                    } else {
                        xan_resolve_type_expr(tail(lp), al_at(tctx, 0), al_at(tctx, 1), al_at(tctx, 2), al_at(tctx, 3), concat("let binder '", nm.to_string(), "' in ", ctx))
                    }
                ))(_r(xan_audit_eff_expr(head(tail(b)), bnd, tctx, ctx))),
                {
                    let nbnd = map_put(bnd, nm, true);
                    if al_truthy(&(seq_p)) {
                        xan_audit_eff_let_binds(tail(binds), nbnd, true, tctx, ctx)
                    } else {
                        xan_let_ok(
                            (rr(xan_audit_eff_let_binds(tail(binds), bnd, None, tctx, ctx)))(),
                            cons(true, map_put(rr, nm, true))
                        )
                    }
                }
            )
        } else {
            xan_audit_eff_let_binds(tail(binds), bnd, seq_p, tctx, ctx)
        }
    }
}

/// Validate embedded typed bind/mv-let and lambda annotations across match clauses of effectful bodies.
pub fn xan_audit_eff_match(cls: Val, bnd: Val, tctx: Val, ctx: Val) -> Val {
    if (!pairp(cls)) {
        cons(true, None)
    } else {
        let sr = xan_split_match_clause(head(cls));
        if (al_at(sr, 0)).is_none() {
            xan_audit_eff_match(tail(cls), bnd, tctx, ctx)
        } else {
            let abnd = xan_thread_pat_bind(al_at(sr, 1), bnd);
            xan_let_ok(
                (_gr(
                    if al_truthy(&(al_at(sr, 2))) {
                        xan_audit_eff_expr(al_at(sr, 3), abnd, tctx, ctx)
                    } else {
                        cons(true, None)
                    }
                ))(_br(xan_audit_eff_expr_list(al_at(sr, 4), abnd, tctx, ctx))),
                xan_audit_eff_match(tail(cls), bnd, tctx, ctx)
            )
        }
    }
}

/// Validate embedded typed bind/mv-let and lambda annotations across case branch bodies of effectful functions.
pub fn xan_audit_eff_case(cls: Val, bnd: Val, tctx: Val, ctx: Val) -> Val {
    if (!pairp(cls)) {
        cons(true, None)
    } else {
        let cl = head(cls);
        if (pairp(cl) && al_truthy(&(xan_proper_list_p(cl))) && pairp(tail(cl))) {
            xan_let_ok(
                (_r(xan_audit_eff_expr_list(tail(cl), bnd, tctx, ctx)))(),
                xan_audit_eff_case(tail(cls), bnd, tctx, ctx)
            )
        } else {
            xan_audit_eff_case(tail(cls), bnd, tctx, ctx)
        }
    }
}

/// Validate embedded typed bind/mv-let and lambda annotations across cond clauses of effectful functions.
pub fn xan_audit_eff_cond(cls: Val, bnd: Val, tctx: Val, ctx: Val) -> Val {
    if (!pairp(cls)) {
        cons(true, None)
    } else {
        let cl = head(cls);
        if (pairp(cl) && al_truthy(&(xan_proper_list_p(cl)))) {
            xan_let_ok(
                (_r(xan_audit_eff_expr_list(cl, bnd, tctx, ctx)))(),
                xan_audit_eff_cond(tail(cls), bnd, tctx, ctx)
            )
        } else {
            xan_audit_eff_cond(tail(cls), bnd, tctx, ctx)
        }
    }
}

/// Validate type annotations inside bind/mv-let and lambda forms within effectful function bodies without restricting effects.
pub fn xan_audit_eff_expr_list(xs: Val, bnd: Val, tctx: Val, ctx: Val) -> Val {
    if xs.is_none() {
        cons(true, None)
    } else {
        xan_let_ok(
            (_r(xan_audit_eff_expr(head(xs), bnd, tctx, ctx)))(),
            xan_audit_eff_expr_list(tail(xs), bnd, tctx, ctx)
        )
    }
}

/// Walk an effectful expression solely to validate embedded typed bind/mv-let and lambda annotations.
pub fn xan_audit_eff_expr(expr: Val, bnd: Val, tctx: Val, ctx: Val) -> Val {
    if ((!pairp(expr)) || (!al_truthy(&(xan_proper_list_p(expr))))) {
        cons(true, None)
    } else {
        let hd = head(expr);
        if (!symbolp(hd)) {
            xan_audit_eff_expr_list(expr, bnd, tctx, ctx)
        } else if (al_eq(hd, sym("quote")) ||
            al_eq(hd, sym("__xa_vec_lit")) ||
            al_eq(hd, sym("__xan_float")) ||
            bnd.contains_key(hd)) {
            if bnd.contains_key(hd) {
                xan_audit_eff_expr_list(tail(expr), bnd, tctx, ctx)
            } else {
                cons(true, None)
            }
        } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) &&
            (xan_proper_list_len(expr) >= 3)) {
            xan_let_ok(
                (nbnd(xan_audit_eff_let_binds(head(tail(expr)), bnd, al_eq(hd, sym("let*")), tctx, ctx)))(),
                xan_audit_eff_expr_list(tail(tail(expr)), nbnd, tctx, ctx)
            )
        } else if al_eq(hd, sym("cond")) {
            xan_audit_eff_cond(tail(expr), bnd, tctx, ctx)
        } else if (al_eq(hd, sym("case")) && (xan_proper_list_len(expr) >= 2)) {
            xan_let_ok(
                (_dk(xan_case_validate_clauses(tail(tail(expr)), None, None)))(_sr(xan_audit_eff_expr(head(tail(expr)), bnd, tctx, ctx))),
                xan_audit_eff_case(tail(tail(expr)), bnd, tctx, ctx)
            )
        } else if (al_eq(hd, sym("match")) && (xan_proper_list_len(expr) >= 2)) {
            xan_let_ok(
                (_sr(xan_audit_eff_expr(head(tail(expr)), bnd, tctx, ctx)))(),
                xan_audit_eff_match(tail(tail(expr)), bnd, tctx, ctx)
            )
        } else if (al_eq(hd, sym("bind")) || al_eq(hd, sym("mv-let"))) {
            if (xan_proper_list_len(expr) < 4) {
                cons(None, concat("Malformed ", hd.to_string(), " in ", ctx))
            } else {
                xan_let_ok(
                    (bv(xan_parse_bind_specs(head(tail(expr)), concat(hd.to_string(), " in ", ctx))))(
                        _bt(xan_audit_typed_specs(al_at(bv, 1), tctx, concat(hd.to_string(), " binder"), ctx)),
                        _pr(xan_audit_eff_expr(nth(2, expr), bnd, tctx, ctx))
                    ),
                    xan_audit_eff_expr_list(tail(tail(tail(expr))), xan_mod_bind_syms(al_at(bv, 0), bnd), tctx, ctx)
                )
            }
        } else if al_eq(hd, sym("lambda")) {
            xan_let_ok(
                (lv(xan_audit_lambda_sig(expr, tctx, ctx)))(),
                xan_audit_eff_expr_list(al_at(lv, 5), xan_mod_bind_syms(al_at(lv, 0), bnd), tctx, ctx)
            )
        } else {
            xan_audit_eff_expr_list(tail(expr), bnd, tctx, ctx)
        }
    }
}

/// Audit let/par-let/let* bindings for purity, well-formedness, and duplicate parallel binders.
pub fn xan_audit_let_binds(binds: Val, bnd: Val, seq_p: Val, seen: Val, ctx: Val, allowed: Val, effects: Val, dmap: Val, smap: Val, vmap: Val, tctx: Val) -> Val {
    if binds.is_none() {
        cons(true, bnd)
    } else if (!pairp(binds)) {
        xan_err_cat("Malformed let bindings in ", ctx)
    } else {
        let b = head(binds);
        let lp = (if (pairp(b) && (xan_proper_list_len(b) == 2)) { xan_let_lhs_parts(head(b)) } else { None });
        if lp.is_none() {
            xan_err_cat("Malformed let binding in ", ctx)
        } else {
            let nm = head(lp);
            if ((!al_truthy(&(seq_p))) && seen.contains_key(nm)) {
                cons(None, concat("Duplicate binder '", nm.to_string(), "' in parallel let/par-let in ", ctx))
            } else {
                xan_let_ok(
                    (vr(xan_audit_expr(head(tail(b)), (if al_truthy(&(seq_p)) { bnd } else { bnd }), ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
                    {
                        let nbnd = map_put(bnd, nm, true);
                        if al_truthy(&(seq_p)) {
                            xan_audit_let_binds(tail(binds), nbnd, true, seen, ctx, allowed, effects, dmap, smap, vmap, tctx)
                        } else {
                            xan_let_ok(
                                (rr(xan_audit_let_binds(tail(binds), bnd, None, map_put(seen, nm, true), ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
                                cons(true, map_put(rr, nm, true))
                            )
                        }
                    }
                )
            }
        }
    }
}

/// Run the static purity, hygiene, and exhaustiveness audit over every expression in a list.
pub fn xan_audit_expr_list(xs: Val, bnd: Val, ctx: Val, allowed: Val, effects: Val, dmap: Val, smap: Val, vmap: Val, tctx: Val) -> Val {
    if xs.is_none() {
        cons(true, None)
    } else {
        xan_let_ok(
            (r(xan_audit_expr(head(xs), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
            xan_audit_expr_list(tail(xs), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
        )
    }
}

/// Audit cond clauses, rejecting unbound 'else (Alien cond uses t) and auditing tests/bodies.
pub fn xan_audit_cond_clauses(cls: Val, bnd: Val, ctx: Val, allowed: Val, effects: Val, dmap: Val, smap: Val, vmap: Val, tctx: Val) -> Val {
    if cls.is_none() {
        cons(true, None)
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xan_proper_list_p(cl))) && (xan_proper_list_len(cl) >= 2))) {
            xan_err_cat("Malformed cond clause in ", ctx)
        } else if (al_eq(head(cl), sym("else")) && (!bnd.contains_key(sym("else")))) {
            cons(None, concat("Invalid cond clause in ", ctx, ": cond uses t, not unbound else"))
        } else {
            xan_let_ok(
                (r(xan_audit_expr_list(cl, bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
                xan_audit_cond_clauses(tail(cls), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
            )
        }
    }
}

/// Audit case branch bodies for purity and hygiene.
pub fn xan_audit_case_clauses(cls: Val, bnd: Val, ctx: Val, allowed: Val, effects: Val, dmap: Val, smap: Val, vmap: Val, tctx: Val) -> Val {
    if cls.is_none() {
        cons(true, None)
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xan_proper_list_p(cl))) && (xan_proper_list_len(cl) >= 2))) {
            xan_err_cat("Malformed case clause in ", ctx)
        } else {
            xan_let_ok(
                (r(xan_audit_expr_list(tail(cl), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
                xan_audit_case_clauses(tail(cls), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
            )
        }
    }
}

/// Audit match clause patterns, :when guards, and bodies with pattern variables in scope.
pub fn xan_audit_match_clauses(cls: Val, bnd: Val, ctx: Val, allowed: Val, effects: Val, dmap: Val, smap: Val, vmap: Val, tctx: Val) -> Val {
    if cls.is_none() {
        cons(true, None)
    } else {
        let sr = xan_split_match_clause(head(cls));
        if (al_at(sr, 0)).is_none() {
            xan_err_cat("Match error: malformed match clause in ", ctx)
        } else {
            xan_let_ok(
                (pr(xan_pat_collect_vars(al_at(sr, 1), vmap, smap, HashMap::new(), ctx)))(),
                {
                    let pvars = xan_pat_var_list(al_at(sr, 1), vmap, None);
                    let abnd = xan_mod_bind_syms(pvars, bnd);
                    xan_let_ok(
                        (gr(
                            if al_truthy(&(al_at(sr, 2))) {
                                xan_audit_expr(al_at(sr, 3), abnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
                            } else {
                                cons(true, None)
                            }
                        ))(br(xan_audit_expr_list(al_at(sr, 4), abnd, ctx, allowed, effects, dmap, smap, vmap, tctx))),
                        xan_audit_match_clauses(tail(cls), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
                    )
                }
            )
        }
    }
}

/// Static purity and hygiene auditor rejecting impure ops, effectful/special value leaks, local-var calls, and non-exhaustive matches.
pub fn xan_audit_expr(expr: Val, bnd: Val, ctx: Val, allowed: Val, effects: Val, dmap: Val, smap: Val, vmap: Val, tctx: Val) -> Val {
    if vecp(expr) {
        cons(true, None)
    } else if (!pairp(expr)) {
        if (al_truthy(&(xan_name_sym_p(expr))) && (!bnd.contains_key(expr))) {
            if (al_truthy(&(xan_impure_op_p(expr))) || effects.contains_key(expr)) {
                cons(
                    None,
                    concat("Purity violation in ", ctx, ": effectful op/function cannot be used as value: ", expr.to_string())
                )
            } else if al_truthy(&(xan_special_head_p(expr))) {
                cons(
                    None,
                    concat("Purity violation in ", ctx, ": special form cannot be used as bare value: ", expr.to_string())
                )
            } else if (vmap.contains_key(expr) || allowed.contains_key(expr)) {
                cons(true, None)
            } else {
                cons(true, None)
            }
        } else {
            cons(true, None)
        }
    } else if (!al_truthy(&(xan_proper_list_p(expr)))) {
        xan_err_cat("Improper call form in ", ctx)
    } else {
        let hd = head(expr);
        if (!symbolp(hd)) {
            cons(None, concat("Purity violation in ", ctx, ": non-symbol call head"))
        } else if (al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")) || al_eq(hd, sym("__xan_float"))) {
            cons(true, None)
        } else if al_truthy(&(xan_t18a_expr_head_p(hd))) {
            xan_audit_expr_list(tail(expr), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
        } else if al_truthy(&(xan_impure_op_p(hd))) {
            cons(
                None,
                concat("Purity violation in ", ctx, ": forbidden impure form (", hd.to_string(), " ...)")
            )
        } else if bnd.contains_key(hd) {
            cons(
                None,
                concat("Hygiene violation in ", ctx, ": cannot call local variable '", hd.to_string(), "' in call-head position")
            )
        } else if (al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) {
            if (xan_proper_list_len(expr) < 3) {
                cons(None, concat("Malformed ", hd.to_string(), " in ", ctx))
            } else {
                xan_let_ok(
                    (br(xan_audit_let_binds(head(tail(expr)), bnd, al_eq(hd, sym("let*")), HashMap::new(), ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
                    xan_audit_expr_list(tail(tail(expr)), br, ctx, allowed, effects, dmap, smap, vmap, tctx)
                )
            }
        } else if (al_eq(hd, sym("bind")) || al_eq(hd, sym("mv-let"))) {
            if (xan_proper_list_len(expr) < 4) {
                cons(None, concat("Malformed ", hd.to_string(), " in ", ctx))
            } else {
                xan_let_ok(
                    (bv(xan_parse_bind_specs(head(tail(expr)), concat(hd.to_string(), " in ", ctx))))(_bt(xan_audit_typed_specs(al_at(bv, 1), tctx, concat(hd.to_string(), " binder"), ctx))),
                    {
                        let prod = nth(2, expr);
                        xan_let_ok(
                            (pr(
                                if (pairp(prod) && al_eq(head(prod), sym("values")) && al_truthy(&(xan_proper_list_p(prod)))) {
                                    if tail(prod).is_none() {
                                        cons(None, concat("Malformed (values) in ", ctx, ": requires at least 1 argument"))
                                    } else {
                                        xan_audit_expr_list(tail(prod), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
                                    }
                                } else {
                                    xan_audit_expr(prod, bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
                                }
                            ))(),
                            {
                                let nbnd = xan_mod_bind_syms(al_at(bv, 0), bnd);
                                xan_audit_expr_list(tail(tail(tail(expr))), nbnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
                            }
                        )
                    }
                )
            }
        } else if al_eq(hd, sym("lambda")) {
            xan_let_ok(
                (lv(xan_audit_lambda_sig(expr, tctx, ctx)))(),
                if al_truthy(&(al_at(lv, 6))) {
                    cons(
                        None,
                        concat("Verification error in ", ctx, ": variadic &rest lambda is not modeled in pure verification (fails closed)")
                    )
                } else {
                    {
                        let nbnd = xan_mod_bind_syms(al_at(lv, 0), bnd);
                        xan_audit_expr_list(al_at(lv, 5), nbnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
                    }
                }
            )
        } else if al_eq(hd, sym("values")) {
            if (xan_proper_list_len(tail(expr)) < 1) {
                cons(None, concat("Malformed (values) in ", ctx, ": requires at least 1 argument"))
            } else {
                xan_audit_expr_list(tail(expr), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
            }
        } else if al_eq(hd, sym("cond")) {
            xan_audit_cond_clauses(tail(expr), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
        } else if al_eq(hd, sym("case")) {
            if (xan_proper_list_len(expr) < 2) {
                xan_err_cat("Malformed case in ", ctx)
            } else {
                xan_let_ok(
                    (dk(xan_case_validate_clauses(tail(tail(expr)), None, None)))(sr(xan_audit_expr(head(tail(expr)), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx))),
                    xan_audit_case_clauses(tail(tail(expr)), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
                )
            }
        } else if al_eq(hd, sym("match")) {
            if (xan_proper_list_len(expr) < 2) {
                xan_err_cat("Malformed match in ", ctx)
            } else {
                xan_let_ok(
                    (sr(xan_audit_expr(head(tail(expr)), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)))(items(xan_expand_match_clauses(tail(tail(expr)), None))),
                    {
                        let has_adt = xan_items_has_adt_p(items, vmap);
                        xan_let_ok(
                            (exr(
                                if al_truthy(&(xan_t18a_typed_cls_p(tail(tail(expr))))) {
                                    cons(true, None)
                                } else {
                                    xan_check_match_exhaust(items, has_adt, None, None, None, None, None, None, None, HashMap::new(), true, dmap, vmap, ctx)
                                }
                            ))(),
                            xan_audit_match_clauses(tail(tail(expr)), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
                        )
                    }
                )
            }
        } else if effects.contains_key(hd) {
            cons(
                None,
                concat("Purity violation in ", ctx, ": pure code cannot call effectful function ", hd.to_string())
            )
        } else if (al_eq(hd, sym("ffi-callback")) && (!bnd.contains_key(hd))) {
            cons(
                None,
                concat("Purity violation in ", ctx, ": ffi-callback is an opaque !ffi effect (static C callback address) and is not modeled in pure verification; annotate the function !ffi")
            )
        } else if (al_eq(hd, sym("__xan_nt_bool_id")) ||
            al_truthy(&(xan_pure_special_p(hd))) ||
            al_truthy(&(xan_pure_builtin_p(hd))) ||
            allowed.contains_key(hd)) {
            xan_audit_expr_list(tail(expr), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
        } else {
            cons(
                None,
                concat("Purity/verification error in ", ctx, ": disallowed or unknown op (", hd.to_string(), " ...)")
            )
        }
    }
}

/// Call Graph & Recursion / Mutual-Cycle Analysis
/// Collect user-defined function calls within an expression for call-graph and recursion analysis.
pub fn xan_collect_calls_expr(expr: Val, fnmap: Val, bnd: Val, acc: Val) -> Val {
    if (!pairp(expr)) {
        acc
    } else if (!al_truthy(&(xan_proper_list_p(expr)))) {
        acc
    } else {
        let hd = head(expr);
        if (al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")) || al_eq(hd, sym("__xan_float"))) {
            acc
        } else if (al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) {
            let bs = head(tail(expr));
            let a1 = xan_collect_calls_binds(bs, fnmap, bnd, al_eq(hd, sym("let*")), acc);
            let nb = xan_bind_let_names(bs, bnd);
            xan_collect_calls_list(tail(tail(expr)), fnmap, nb, a1)
        } else if (al_eq(hd, sym("bind")) || al_eq(hd, sym("mv-let"))) {
            let a1 = xan_collect_calls_expr(nth(2, expr), fnmap, bnd, acc);
            let nb = xan_mod_bind_syms(xan_extract_binder_names(head(tail(expr)), None), bnd);
            xan_collect_calls_list(tail(tail(tail(expr))), fnmap, nb, a1)
        } else if al_eq(hd, sym("lambda")) {
            let nb = xan_mod_bind_syms(xan_extract_binder_names(head(tail(expr)), None), bnd);
            let lrest = tail(tail(expr));
            let lbody = if (pairp(lrest) && al_truthy(&(xan_arrow_sym_p(head(lrest)))) && pairp(tail(lrest))) {
                tail(tail(lrest))
            } else {
                lrest
            };
            xan_collect_calls_list(lbody, fnmap, nb, acc)
        } else if al_eq(hd, sym("cond")) {
            xan_collect_calls_cond(tail(expr), fnmap, bnd, acc)
        } else if al_eq(hd, sym("case")) {
            xan_collect_calls_case(tail(tail(expr)), fnmap, bnd, xan_collect_calls_expr(head(tail(expr)), fnmap, bnd, acc))
        } else if al_eq(hd, sym("match")) {
            xan_collect_calls_match(tail(tail(expr)), fnmap, bnd, xan_collect_calls_expr(head(tail(expr)), fnmap, bnd, acc))
        } else {
            let a1 = if (symbolp(hd) && (!bnd.contains_key(hd)) && fnmap.contains_key(hd)) {
                cons(hd, acc)
            } else {
                acc
            };
            xan_collect_calls_list(tail(expr), fnmap, bnd, a1)
        }
    }
}

/// Add all variable names from a let binding list into the lexical shadow map during call collection.
pub fn xan_bind_let_names(bs: Val, bnd: Val) -> Val {
    if bs.is_none() {
        bnd
    } else {
        xan_bind_let_names(tail(bs), map_put(bnd, head(xan_let_lhs_parts(head(head(bs)))), true))
    }
}

/// Collect user function calls inside let/let*/par-let binding RHS expressions.
pub fn xan_collect_calls_binds(bs: Val, fnmap: Val, bnd: Val, seq_p: Val, acc: Val) -> Val {
    if bs.is_none() {
        acc
    } else {
        let b = head(bs);
        let a1 = xan_collect_calls_expr(head(tail(b)), fnmap, bnd, acc);
        let nb = (if al_truthy(&(seq_p)) { map_put(bnd, head(xan_let_lhs_parts(head(b))), true) } else { bnd });
        xan_collect_calls_binds(tail(bs), fnmap, nb, seq_p, a1)
    }
}

/// Collect user function calls across a list of expressions.
pub fn xan_collect_calls_list(xs: Val, fnmap: Val, bnd: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xan_collect_calls_list(tail(xs), fnmap, bnd, xan_collect_calls_expr(head(xs), fnmap, bnd, acc))
    }
}

/// Collect user function calls across all cond clause tests and bodies.
pub fn xan_collect_calls_cond(cls: Val, fnmap: Val, bnd: Val, acc: Val) -> Val {
    if cls.is_none() {
        acc
    } else {
        xan_collect_calls_cond(tail(cls), fnmap, bnd, xan_collect_calls_list(head(cls), fnmap, bnd, acc))
    }
}

/// Collect user function calls across all case branch bodies.
pub fn xan_collect_calls_case(cls: Val, fnmap: Val, bnd: Val, acc: Val) -> Val {
    if cls.is_none() {
        acc
    } else {
        xan_collect_calls_case(tail(cls), fnmap, bnd, xan_collect_calls_list(tail(head(cls)), fnmap, bnd, acc))
    }
}

/// Collect user function calls across match :when guards and bodies.
pub fn xan_collect_calls_match(cls: Val, fnmap: Val, bnd: Val, acc: Val) -> Val {
    if cls.is_none() {
        acc
    } else {
        let sr = xan_split_match_clause(head(cls));
        let __th_1 = if al_truthy(&(al_at(sr, 2))) {
            xan_collect_calls_expr(al_at(sr, 3), fnmap, bnd, acc)
        } else {
            acc
        };
        let __th_2 = xan_collect_calls_list(al_at(sr, 4), fnmap, bnd, __th_1);
        xan_collect_calls_match(tail(cls), fnmap, bnd, __th_2)
    }
}

/// Deduplicate a list of callee symbols while preserving order.
pub fn xan_dedup_syms(xs: Val, seen: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if seen.contains_key(head(xs)) {
        xan_dedup_syms(tail(xs), seen, acc)
    } else {
        xan_dedup_syms(tail(xs), map_put(seen, head(xs), true), cons(head(xs), acc))
    }
}

/// The purity audit already rejected calls from pure functions into effectful
/// functions. Verification also skips effectful bodies, so their edges cannot
/// affect pure recursion or contract checks.
pub fn xan_build_cg(defuns: Val, fnmap: Val, cg: Val) -> Val {
    if defuns.is_none() {
        cg
    } else {
        let d = head(defuns);
        if al_eq(al_at(d, 4), sym("effect")) {
            xan_build_cg(tail(defuns), fnmap, cg)
        } else {
            let nm = al_at(d, 0);
            let bnd = xan_mod_bind_syms(al_at(d, 1), HashMap::new());
            let reqs = al_at(d, 6);
            let ens = al_at(d, 7);
            let decs = al_at(d, 8);
            let c0 = xan_collect_calls_list(al_at(d, 9), fnmap, bnd, None);
            let c1 = (if reqs.is_none() { c0 } else { xan_collect_calls_list(reqs, fnmap, bnd, c0) });
            let c2 = if ens.is_none() {
                c1
            } else {
                xan_collect_calls_list(ens, fnmap, map_put(bnd, sym("result"), true), c1)
            };
            let c3 = (if decs.is_none() { c2 } else { xan_collect_calls_list(decs, fnmap, bnd, c2) });
            let cs = (if tail(c3).is_none() { c3 } else { xan_dedup_syms(c3, HashMap::new(), None) });
            xan_build_cg(tail(defuns), fnmap, (if cs.is_none() { cg } else { map_put(cg, nm, cs) }))
        }
    }
}

/// Gabow's path-based SCC pass uses an explicit DFS stack with pending
/// edge lists and function-name finish markers. The active path holds vertices
/// awaiting a component and candidates holds possible component roots.
pub fn xan_cg_trim_roots(candidates: Val, preorder: Val) -> Val {
    if (cdar(candidates) > preorder) {
        xan_cg_trim_roots(tail(candidates), preorder)
    } else {
        candidates
    }
}

/// Pop an entire multi-node SCC off Gabow's active stack and classify every member as 'mutual.
pub fn xan_cg_close(active: Val, root: Val, seen: Val) -> Val {
    let fn_ = caar(active);
    let rest = tail(active);
    let new_seen = map_put(seen, fn_, sym("mutual"));
    if al_eq(fn_, root) {
        cons(rest, new_seen)
    } else {
        xan_cg_close(rest, root, new_seen)
    }
}

/// Skip Gabow DFS when a function's outgoing edges all point to leaf functions with no outgoing edges.
pub fn xan_cg_nonterminal_edge_p(edges: Val, cg: Val) -> Val {
    if (!edges.is_none()) {
        (if cg.contains_key(head(edges)) { true } else { xan_cg_nonterminal_edge_p(tail(edges), cg) })
    } else {
        None
    }
}

/// A positive preorder is live only within this scan. Finished vertices
/// remain memoized as 'acyclic, 'self, or 'mutual for subsequent roots.
pub fn xan_cg_scan(stack: Val, cg: Val, seen: Val, active: Val, candidates: Val, preorder: Val) -> Val {
    if stack.is_none() {
        seen
    } else if head(stack).is_none() {
        xan_cg_scan(tail(stack), cg, seen, active, candidates, preorder)
    } else if symbolp(head(stack)) {
        let fn_ = head(stack);
        if (!(al_eq(fn_, caar(candidates)))) {
            xan_cg_scan(tail(stack), cg, seen, active, candidates, preorder)
        } else if al_eq(fn_, caar(active)) {
            xan_cg_scan(tail(stack), cg, map_put(seen, fn_, (if al_truthy(&(member(fn_, cg.get(fn_)))) { sym("self") } else { sym("acyclic") })), tail(active), tail(candidates), preorder)
        } else {
            let closed = xan_cg_close(active, fn_, seen);
            xan_cg_scan(tail(stack), cg, tail(closed), head(closed), tail(candidates), preorder)
        }
    } else {
        let edges = head(stack);
        let fn_ = head(edges);
        let rest = cons(tail(edges), tail(stack));
        let index = seen.get(fn_);
        if numberp(index) {
            xan_cg_scan(rest, cg, seen, active, xan_cg_trim_roots(candidates, index), preorder)
        } else if index.is_none() {
            let outgoing = cg.get(fn_);
            if outgoing.is_none() {
                xan_cg_scan(rest, cg, seen, active, candidates, preorder)
            } else {
                let entry = cons(fn_, preorder);
                xan_cg_scan(cons(outgoing, cons(fn_, rest)), cg, map_put(seen, fn_, preorder), cons(entry, active), cons(entry, candidates), al_wrap((preorder + 1)))
            }
        } else {
            xan_cg_scan(rest, cg, seen, active, candidates, preorder)
        }
    }
}

/// Launch Gabow's path-based SCC scan from one unvisited call-graph root function.
pub fn xan_cg_scan_root(fn_: Val, outgoing: Val, cg: Val, seen: Val) -> Val {
    if (!(al_truthy(&(xan_cg_nonterminal_edge_p(outgoing, cg))))) {
        seen
    } else {
        let entry = cons(fn_, 1);
        xan_cg_scan(vec![outgoing, fn_], cg, map_put(seen, fn_, 1), vec![entry], vec![entry], 2)
    }
}

/// Valid typed signatures always have a return annotation. Untyped functions
/// are classified on demand when verification reaches them in source order.
pub fn xan_cg_scan_typed(defuns: Val, cg: Val, seen: Val) -> Val {
    if defuns.is_none() {
        seen
    } else {
        let d = head(defuns);
        let fn_ = al_at(d, 0);
        let next = if (al_eq(al_at(d, 4), sym("effect")) || (al_at(d, 3)).is_none() || seen.contains_key(fn_)) {
            seen
        } else {
            xan_cg_scan_root(fn_, cg.get(fn_), cg, seen)
        };
        xan_cg_scan_typed(tail(defuns), cg, next)
    }
}

