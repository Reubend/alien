// [Alien pure view (rust) | 196 fns, 0 structs | 1 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Parses a (type Alias ...) or (type (Alias tp1 ...) ...) header into #(name arity tparams), rejecting reserved or invalid names.
pub fn xae_parse_type_alias_hdr(hdr: Val) -> Val {
    if (symbolp(hdr) && (!hdr.is_none())) {
        let raw = hdr.to_string();
        let _sp = xae_t15_chk_no_lead_space(raw);
        let low = string_downcase(raw);
        if ((raw.len() == 0) ||
            al_truthy(&(xae_sym_bang_p(hdr))) ||
            al_truthy(&(xae_user_type_name_clash_p(hdr))) ||
            al_truthy(&(xae_t15_kw_sym_p(low)))) {
            xae_raise(concat("Type error: invalid type alias name ", raw))
        } else {
            vec![low, 0, None]
        }
    } else if pairp(hdr) {
        if (xae_proper_list_len_loop(hdr, 0) < 0) {
            xae_raise("Type error: malformed type alias header")
        } else if ((!symbolp(head(hdr))) || head(hdr).is_none()) {
            xae_raise("Type error: invalid type alias header")
        } else {
            let raw = head(hdr).to_string();
            let _sp = xae_t15_chk_no_lead_space(raw);
            let low = string_downcase(raw);
            if ((raw.len() == 0) ||
                al_truthy(&(xae_sym_bang_p(head(hdr)))) ||
                al_truthy(&(xae_user_type_name_clash_p(head(hdr)))) ||
                al_truthy(&(xae_t15_kw_sym_p(low)))) {
                xae_raise(concat("Type error: invalid type alias name ", raw))
            } else if (!pairp(tail(hdr))) {
                xae_raise(concat("Type error: generic ", low, " expects at least 1 type parameter"))
            } else {
                let tps = xae_parse_tparams_loop(tail(hdr), low, HashMap::new(), None);
                vec![low, xae_proper_list_len_loop(tps, 0), tps]
            }
        }
    } else {
        xae_raise("Type error: invalid type alias header")
    }
}

/// Scans for the rightmost '/' in a qualified name to separate module prefix from local type name.
pub fn xae_split_mod_prefix_loop(s: String, i: i64, last: i64) -> XaeStrPair {
    if (i >= s.len()) {
        if (last < 0) {
            cons("", s)
        } else {
            cons(
                (&s[0..al_wrap((last + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                (&s[al_wrap((last + 1))..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            )
        }
    } else {
        xae_split_mod_prefix_loop(s, al_wrap((i + 1)), (if (al_at(s, i) == 47) { i } else { last }))
    }
}

/// Splits a possibly module-qualified type name into (prefix-with-slash . base-name).
pub fn xae_split_mod_prefix(s: String) -> XaeStrPair {
    xae_split_mod_prefix_loop(s, 0, -1)
}

/// Queries the registered generic type-parameter arity for a declared struct, data type, or type alias.
pub fn xae_lookup_tdecl_arity(nm: String, smap: XaeSymMap) -> Val {
    let hit = smap.get(string_to_symbol(concat("__typ_decl:", nm)));
    if (!hit.is_none()) {
        hit
    } else {
        None
    }
}

/// Queries the ordered formal parameter list (value type vars and `!e` effect vars) of a declared generic type.
pub fn xae_lookup_tdecl_params(nm: String, smap: XaeSymMap) -> Val {
    smap.get(string_to_symbol(concat("__typ_params:", nm)))
}

/// Looks up a registered type alias record #(tparams rhs) by lowercase name, skipping symbol interning when no aliases exist.
pub fn xae_lookup_alias(nm: String, smap: XaeSymMap) -> Val {
    if smap.get(sym("__xae_has_alias")).is_none() {
        None
    } else {
        smap.get(string_to_symbol(concat("__typ_alias:", nm)))
    }
}

/// Collects all alias names referenced across a list of type expressions for cycle detection.
pub fn xae_alias_refs_list(xs: Val, tpset: XaeStrSet, smap: XaeSymMap, acc: XaeStrList) -> XaeStrList {
    if (!pairp(xs)) {
        acc
    } else {
        xae_alias_refs_list(tail(xs), tpset, smap, xae_alias_refs_loop(head(xs), tpset, smap, acc))
    }
}

/// Walks a type expression collecting every referenced type alias name while ignoring bound type parameters.
/// A Wave-T12 singleton contributes nothing and a refinement contributes only its base: the binder is a local
/// binding and the predicates are ordinary value expressions, so neither names a type.
pub fn xae_alias_refs_loop(texpr: Val, tpset: XaeStrSet, smap: XaeSymMap, acc: XaeStrList) -> XaeStrList {
    if texpr.is_none() {
        acc
    } else if symbolp(texpr) {
        if al_truthy(&(xae_sym_bang_p(texpr))) {
            acc
        } else {
            let s = string_downcase(texpr.to_string());
            if (tpset.contains_key(s) || (xae_lookup_alias(s, smap)).is_none()) {
                acc
            } else {
                cons(s, acc)
            }
        }
    } else if al_truthy(&(xae_t12_quote_type_p(texpr))) {
        acc
    } else if al_truthy(&(xae_t18b_dyn_form_p(texpr))) {
        xae_t18b_alias_refs_dyn(texpr, tpset, smap, acc)
    } else if al_truthy(&(xae_t15_record_form_p(texpr))) {
        xae_t15_alias_refs_record(texpr, tpset, smap, acc)
    } else if al_truthy(&(xae_t12_refine_p(texpr, smap, tpset))) {
        xae_alias_refs_loop(head(texpr), tpset, smap, acc)
    } else if (pairp(texpr) &&
        (xae_proper_list_len_loop(texpr, 0) >= 0) &&
        symbolp(head(texpr)) &&
        (!head(texpr).is_none())) {
        let hd = head(texpr);
        let hs = string_downcase(hd.to_string());
        let args = tail(texpr);
        let acc1 = if (al_truthy(&(xae_sym_bang_p(hd))) || (xae_lookup_alias(hs, smap)).is_none()) {
            acc
        } else {
            cons(hs, acc)
        };
        if (((hs == "fn") || (hs == "function")) &&
            pairp(args) &&
            pairp(tail(args)) &&
            (tail(tail(args)).is_none() || tail(tail(tail(args))).is_none())) {
            xae_alias_refs_loop(head(tail(args)), tpset, smap, xae_alias_refs_list(head(args), tpset, smap, acc1))
        } else {
            xae_alias_refs_list(args, tpset, smap, acc1)
        }
    } else if pairp(texpr) {
        xae_alias_refs_loop(tail(texpr), tpset, smap, xae_alias_refs_loop(head(texpr), tpset, smap, acc))
    } else {
        acc
    }
}

/// Runs DFS cycle detection over a list of alias dependency names, threading the completed-node set.
pub fn xae_alias_check_dfs_list(refs: XaeStrList, visiting: XaeStrSet, done: XaeStrSet, smap: XaeSymMap) -> XaeStrSet {
    if refs.is_none() {
        done
    } else {
        xae_alias_check_dfs_list(tail(refs), visiting, xae_alias_check_dfs(head(refs), visiting, done, smap), smap)
    }
}

/// Detects direct or mutual cycles in type alias definitions via DFS and raises a Type error on cycles.
pub fn xae_alias_check_dfs(nm: String, visiting: XaeStrSet, done: XaeStrSet, smap: XaeSymMap) -> XaeStrSet {
    if visiting.contains_key(nm) {
        xae_raise(concat("Type error: cyclic type alias ", nm))
    } else if done.contains_key(nm) {
        done
    } else {
        let arec = xae_lookup_alias(nm, smap);
        if arec.is_none() {
            map_put(done, nm, true)
        } else {
            let tpset = xae_tparam_set(al_at(arec, 0), HashMap::new());
            let rhs = al_at(arec, 1);
            let refs = xae_alias_refs_loop(rhs, tpset, smap, None);
            let done1 = xae_alias_check_dfs_list(refs, map_put(visiting, nm, true), done, smap);
            map_put(done1, nm, true)
        }
    }
}

/// Checks all registered type alias names in a batch for direct or mutual dependency cycles.
pub fn xae_alias_check_all(names: XaeStrList, done: XaeStrSet, smap: XaeSymMap) -> XaeStrSet {
    if names.is_none() {
        done
    } else {
        xae_alias_check_all(tail(names), xae_alias_check_dfs(head(names), HashMap::new(), done, smap), smap)
    }
}

/// True when a closed union's member list has a non-nil member: `nil` only spells nullability, so the
/// all-nil `(or nil nil)` names no type and is rejected exactly as the compiler rejects it.
pub fn xae_union_has_nonnil_p(xs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if (!head(xs).is_none()) {
        true
    } else {
        xae_union_has_nonnil_p(tail(xs))
    }
}

/// Non-nil members of a closed union's member list, in order: a `nil` member only marks the union nullable, so a
/// type-shape test checks the other members alone (`(or nil i64)` is a type, exactly as in the compiler).
pub fn xae_union_nonnil_members(xs: Val, acc: Val) -> Vec<Val> {
    if (!pairp(xs)) {
        reverse(acc)
    } else if head(xs).is_none() {
        xae_union_nonnil_members(tail(xs), acc)
    } else {
        xae_union_nonnil_members(tail(xs), cons(head(xs), acc))
    }
}

/// Validates closed-union members: the nullable `nil` member is allowed, every other member is an ordinary
/// type argument (so a !unique member is rejected like any other nested uniqueness annotation).
pub fn xae_validate_union_members(xs: Val, smap: Val, tpset: Val, effset: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        if head(xs).is_none() {
            true;
        } else {
            xae_validate_type_expr(head(xs), smap, tpset, effset, true, None);
        }
        xae_validate_union_members(tail(xs), smap, tpset, effset)
    } else {
        xae_raise("Type error: malformed type argument list")
    }
}

/// Shape-only closed-union member check for the !-annotation pass, keeping the nullable `nil` member legal.
pub fn xae_validate_union_members_shape(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        if head(xs).is_none() {
            true;
        } else {
            xae_validate_type_expr_bangs_in(head(xs), None, None);
        }
        xae_validate_union_members_shape(tail(xs))
    } else {
        xae_raise("Type error: malformed type argument list")
    }
}

/// Validates every element of a type argument list against declared types, arities, and in-scope type/effect parameters (forbidding nested (values ...)).
pub fn xae_validate_type_list(xs: Val, smap: Val, tpset: Val, effset: Val, intarg: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        xae_validate_type_expr(head(xs), smap, tpset, effset, intarg, None);
        xae_validate_type_list(tail(xs), smap, tpset, effset, intarg)
    } else {
        xae_raise("Type error: malformed type argument list")
    }
}

/// Strictly validates a surface type expression: !-uniqueness, return-only (values ...), builtin/user/alias arities, fn/eff types, and scoped type params.
pub fn xae_validate_type_expr(texpr: Val, smap: Val, tpset: Val, effset: Val, intarg: Val, allow_val: Val) -> Val {
    if texpr.is_none() {
        if al_truthy(&(intarg)) {
            xae_raise("Type error: invalid type argument nil")
        } else {
            true
        }
    } else if symbolp(texpr) {
        let s = string_downcase(texpr.to_string());
        if al_truthy(&(xae_sym_bang_p(texpr))) {
            if ((s.len() > 1) &&
                smap.contains_key(string_to_symbol(concat("__nt_erased:", (&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))) {
                xae_t21a_validate_qual_sym(
                    None,
                    (&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                    smap,
                    intarg
                )
            } else if al_truthy(&(intarg)) {
                xae_raise("Type error: uniqueness annotation ! is only allowed at top level")
            } else if (s == "!record") {
                xae_raise("Type error: !record must be applied as (!record (:k T) ...)")
            } else {
                xae_check_bang_type(texpr);
                true
            }
        } else if (al_truthy(&(xae_t21a_sym_amp_p(texpr))) &&
            smap.contains_key(string_to_symbol(concat("__nt_erased:", (&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))) {
            xae_t21a_validate_qual_sym(
                true,
                (&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                smap,
                intarg
            )
        } else if al_truthy(&(xae_atomic_type_sym_p(texpr))) {
            if (al_truthy(&(intarg)) && ((s == "t") || (s == "nil") || (s == "_"))) {
                xae_raise(concat("Type error: invalid type argument ", s))
            } else {
                true
            }
        } else if al_truthy(&(xae_known_type_sym_p(texpr))) {
            xae_raise(concat("Type error: invalid type expression ", s))
        } else if tpset.contains_key(s) {
            true
        } else {
            let ar = xae_lookup_tdecl_arity(s, smap);
            if ar.is_none() {
                xae_raise(concat("Type error: unknown type ", s))
            } else if (ar == 0) {
                true
            } else {
                xae_raise(concat("Type error: type ", s, " expects ", ar.to_string(), (if (ar == 1) { " type argument, got 0" } else { " type arguments, got 0" })))
            }
        }
    } else if pairp(texpr) {
        if (!((xae_proper_list_len_loop(texpr, 0) >= 0) && symbolp(head(texpr)) && (!head(texpr).is_none()))) {
            xae_raise(concat("Type error: invalid type expression ", xae_format_sexp(texpr)))
        } else {
            let hd = head(texpr);
            let args = tail(texpr);
            let raw_h = string_downcase(hd.to_string());
            let isb = xae_sym_bang_p(hd);
            let isa = xae_t21a_sym_amp_p(hd);
            let is_qnt = if al_truthy(&((if al_truthy(&(isb)) { isb } else { isa }))) {
                (
                    (raw_h.len() > 1) &&
                    smap.contains_key(string_to_symbol(concat("__nt_erased:", (&raw_h[1..raw_h.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))
                )
            } else {
                None
            };
            let s = (if al_truthy(&(is_qnt)) { (&raw_h[1..raw_h.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) } else { (if al_truthy(&(isb)) { xae_check_bang_type(hd) } else { raw_h }) });
            let n = xae_proper_list_len_loop(args, 0);
            if al_truthy(&(is_qnt)) {
                xae_t21a_validate_qual_app(isa, s, args, smap, tpset, effset, intarg)
            } else if al_truthy(&(xae_t12_quote_type_p(texpr))) {
                xae_t12_chk_singleton(texpr);
                true
            } else if al_truthy(&(xae_t15_record_head_p(s))) {
                xae_t15_validate_record(texpr, smap, tpset, effset, intarg, isb, 0)
            } else if al_truthy(&(xae_t12_refine_p(texpr, smap, tpset))) {
                xae_t12_validate_refine(texpr, smap, tpset, effset)
            } else if (al_truthy(&(isb)) && al_truthy(&(intarg))) {
                xae_raise("Type error: uniqueness annotation ! is only allowed at top level")
            } else if (al_truthy(&(isb)) && (s == "vec")) {
                if (n == 1) {
                    xae_validate_type_expr(head(args), smap, tpset, effset, true, None)
                } else if al_truthy(&(xae_vec_len_form_p(args, n, "!vec"))) {
                    xae_t21_chk_len_scope(head(tail(args)), tpset, texpr);
                    xae_validate_type_expr(head(args), smap, tpset, effset, true, None)
                } else {
                    xae_raise("Type error: !vec expects 1 type argument")
                }
            } else if (al_truthy(&(isb)) && (s == "map")) {
                if (!(n == 2)) {
                    xae_raise("Type error: !map expects 2 type arguments")
                } else {
                    xae_validate_type_list(args, smap, tpset, effset, true)
                }
            } else if (al_truthy(&(isb)) && al_truthy(&(xae_typed_vec_head_p(s)))) {
                if al_truthy(&(xae_typed_vec_len_form_p(args, n, concat("!", s)))) {
                    xae_t21_chk_len_scope(head(args), tpset, texpr)
                } else {
                    xae_raise(concat("Type error: uniqueness annotation !", s, " cannot be parameterized"))
                }
            } else if al_truthy(&(isb)) {
                xae_raise(concat("Type error: uniqueness annotation !", s, " cannot be parameterized"))
            } else if (s == "vec") {
                if (n == 1) {
                    xae_validate_type_expr(head(args), smap, tpset, effset, true, None)
                } else if al_truthy(&(xae_vec_len_form_p(args, n, "vec"))) {
                    xae_t21_chk_len_scope(head(tail(args)), tpset, texpr);
                    xae_validate_type_expr(head(args), smap, tpset, effset, true, None)
                } else {
                    xae_raise("Type error: vec expects 1 type argument")
                }
            } else if al_truthy(&(xae_typed_vec_head_p(s))) {
                if al_truthy(&(xae_typed_vec_len_form_p(args, n, s))) {
                    xae_t21_chk_len_scope(head(args), tpset, texpr)
                } else {
                    xae_raise(concat("Type error: type ", s, " expects 0 type arguments, got ", n.to_string()))
                }
            } else if ((s == "list") || (s == "pvec") || (s == "?") || (s == "future")) {
                if (!(n == 1)) {
                    xae_raise(concat("Type error: ", s, " expects 1 type argument"))
                } else {
                    xae_validate_type_expr(head(args), smap, tpset, effset, true, None)
                }
            } else if ((s == "map") || (s == "pair")) {
                if (!(n == 2)) {
                    xae_raise(concat("Type error: ", s, " expects 2 type arguments"))
                } else {
                    xae_validate_type_list(args, smap, tpset, effset, true)
                }
            } else if (s == "pid") {
                if (!(n == 1)) {
                    xae_raise("Type error: pid expects 1 type argument")
                } else {
                    xae_validate_type_expr(head(args), smap, tpset, effset, true, None)
                }
            } else if (s == "or") {
                if (n < 2) {
                    xae_raise("Type error: or expects at least 2 type arguments")
                } else if (!al_truthy(&(xae_union_has_nonnil_p(args)))) {
                    xae_raise("Type error: union type or cannot contain only nil")
                } else {
                    xae_validate_union_members(args, smap, tpset, effset)
                }
            } else if (s == "values") {
                if (!al_truthy(&(allow_val))) {
                    xae_raise(concat("Type error: (values ...) is only allowed as a return type, got ", xae_format_sexp(texpr)))
                } else if (n < 1) {
                    xae_raise("Type error: values expects at least 1 type argument")
                } else {
                    xae_validate_type_list(args, smap, tpset, effset, true)
                }
            } else if (s == "tuple") {
                if (n < 1) {
                    xae_raise("Type error: tuple expects at least 1 type argument")
                } else {
                    xae_validate_type_list(args, smap, tpset, effset, true)
                }
            } else if (s == "struct") {
                if ((!(n == 1)) || (!symbolp(head(args))) || head(args).is_none()) {
                    xae_raise("Type error: invalid struct type specifier")
                } else {
                    true
                }
            } else if (s == "dyn") {
                xae_t18b_validate_dyn_type(args, smap, tpset, effset)
            } else if ((s == "fn") || (s == "function")) {
                if (((!(n == 2)) && (!(n == 3))) || (xae_proper_list_len_loop(head(args), 0) < 0)) {
                    xae_raise(concat("Type error: invalid ", s, " type specifier"))
                } else {
                    xae_validate_type_list(head(args), smap, tpset, effset, true);
                    xae_validate_type_expr(head(tail(args)), smap, tpset, effset, true, true);
                    if (n == 3) {
                        xae_validate_fn_eff(nth(2, args), effset)
                    } else {
                        true
                    }
                }
            } else {
                let ar = xae_lookup_tdecl_arity(s, smap);
                if (!ar.is_none()) {
                    if (!(n == ar)) {
                        xae_raise(concat("Type error: type ", s, " expects ", ar.to_string(), (if (ar == 1) { " type argument, got " } else { " type arguments, got " }), n.to_string()))
                    } else {
                        xae_validate_targ_list_pos(
                            args,
                            xae_lookup_tdecl_params(s, smap),
                            (!((xae_lookup_alias(s, smap)).is_none())),
                            s,
                            smap,
                            tpset,
                            effset
                        )
                    }
                } else if al_truthy(&(xae_t15_assoc_proj_valid_p(s, args, smap, tpset, effset))) {
                    true
                } else if al_truthy(&(xae_known_type_sym_p(hd))) {
                    xae_raise(concat("Type error: type ", s, " expects 0 type arguments, got ", n.to_string()))
                } else {
                    xae_raise(concat("Type error: unknown parameterized type ", s))
                }
            }
        }
    } else {
        xae_raise(concat("Type error: invalid type expression ", xae_format_sexp(texpr)))
    }
}

/// Builds a simultaneous type-parameter substitution map pairing each formal tparam string with (expanded-type . node-size).
pub fn xae_bind_tparam_sub(tps: Val, args: Val, szs: Val, acc: Val) -> Val {
    if (tps.is_none() || args.is_none()) {
        acc
    } else {
        xae_bind_tparam_sub(tail(tps), tail(args), tail(szs), map_put(acc, head(tps), cons(head(args), head(szs))))
    }
}

/// Expands all type aliases across a list of type expressions while threading expanded node sizes and the shared budget.
pub fn xae_expand_type_list_in(xs: Val, smap: Val, tpset: Val, submap: Val, visiting: Val, budget: Val, eacc: Val, szacc: Val, tot_sz: Val) -> Val {
    if xs.is_none() {
        (reverse(eacc), reverse(szacc), tot_sz, budget)
    } else {
        let (et, sz, b1) = xae_expand_type_in(head(xs), smap, tpset, submap, visiting, budget);
        xae_expand_type_list_in(tail(xs), smap, tpset, submap, visiting, b1, cons(et, eacc), cons(sz, szacc), al_wrap((tot_sz + sz)))
    }
}

/// Substitutes effect parameters across a parenthesized effect list, splicing substituted lists and dropping `()` / `!pure`.
pub fn xae_subst_eff_list(xs: Val, submap: Val, acc: Val) -> Val {
    if xs.is_none() {
        if acc.is_none() {
            None
        } else {
            reverse(acc)
        }
    } else {
        let sv = xae_subst_eff(head(xs), submap);
        if (sv.is_none() || (symbolp(sv) && (string_downcase(sv.to_string()) == "!pure"))) {
            xae_subst_eff_list(tail(xs), submap, acc)
        } else if (pairp(sv) && (xae_proper_list_len_loop(sv, 0) >= 0)) {
            xae_subst_eff_list(tail(xs), submap, xae_rev_append(reverse(sv), acc))
        } else {
            xae_subst_eff_list(tail(xs), submap, cons(sv, acc))
        }
    }
}

/// Substitutes effect arguments for declared effect parameters inside a `(fn (A ...) R eff)` effect clause or effect list,
/// flattening nested capability lists and dropping pure identities (`()`, `!pure`).
pub fn xae_subst_eff(eff: Val, submap: Val) -> Val {
    if eff.is_none() {
        None
    } else if (symbolp(eff) && al_truthy(&(xae_sym_bang_p(eff)))) {
        let s = string_downcase(eff.to_string());
        if submap.contains_key(s) {
            head(submap.get(s))
        } else {
            eff
        }
    } else if (pairp(eff) && (xae_proper_list_len_loop(eff, 0) >= 0)) {
        xae_subst_eff_list(eff, submap, None)
    } else {
        eff
    }
}

/// True for one effect item the compiler's xa-fn-eff-syntax-p accepts: `!x` with no `/`, naming a capability, an
/// effect variable or (only when pure-ok) `!pure`, but never a `!vec`-style container sigil.
pub fn xae_alias_eff_item_ok_p(x: Val, pure_ok: bool) -> bool {
    if symbolp(x) {
        if (!x.is_none()) {
            {
                let raw = x.to_string();
                let n = raw.len();
                if (n > 1) {
                    if (al_at(raw, 0) == 33) {
                        if (string_find(raw, "/", 0) < 0) {
                            {
                                let low = string_downcase((&raw[1..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                                if (low == "pure") {
                                    pure_ok
                                } else {
                                    al_or(xae_cap_name_valid_p(low), || (!al_truthy(&(xae_type_fbip_base_p(low)))))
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
}

/// True when every element of an effect list is a non-`!pure` effect item (shape of `(!io !e)`).
pub fn xae_alias_eff_list_ok_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else {
        if al_truthy(&(xae_alias_eff_item_ok_p(head(xs), None))) {
            xae_alias_eff_list_ok_p(tail(xs))
        } else {
            None
        }
    }
}

/// Mirror of the compiler's xa-fn-eff-syntax-p: `()`, `!pure`, `!cap`, `!e`, or a proper list of `!cap`/`!e`.
pub fn xae_alias_eff_syntax_p(eff: Val) -> bool {
    if eff.is_none() {
        true
    } else if symbolp(eff) {
        xae_alias_eff_item_ok_p(eff, true)
    } else if pairp(eff) {
        xae_alias_eff_list_ok_p(eff)
    } else {
        None
    }
}

/// Substitutes a `(fn (A ...) R eff)` effect clause during alias expansion and, like the compiler's xa-ta-sub-eff,
/// rejects a substituted clause that is no longer effect syntax: `(Wrap2 !pure)` with
/// `(type (Wrap2 !e) (Handler (!io !e)))` leaves `(!io !pure)`, and `(Handler i64)` leaves `i64`.
pub fn xae_subst_fn_eff(eff: Val, submap: Val) -> Val {
    let se = xae_subst_eff(eff, submap);
    if ((se == eff) || al_truthy(&(xae_alias_eff_syntax_p(se)))) {
        se
    } else {
        xae_raise("Type error: a type alias effect parameter needs an effect argument")
    }
}

/// Substitutes effect parameters element by element inside an effect-list type argument such as `(!io !e)`, keeping
/// each bound value verbatim (no splicing and no `!pure` dropping), exactly as the compiler expands alias arguments.
pub fn xae_subst_eff_elems(xs: Val, submap: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        let x = head(xs);
        let k = if (symbolp(x) && (!x.is_none()) && al_truthy(&(xae_sym_bang_p(x)))) {
            string_downcase(x.to_string())
        } else {
            ""
        };
        xae_subst_eff_elems(tail(xs), submap, cons((if ((k.len() > 0) && submap.contains_key(k)) { head(submap.get(k)) } else { x }), acc))
    }
}

/// Hygienically expands type aliases with simultaneous substitution, cycle detection, and a shared 4096-node budget.
/// A form whose argument list (or `fn` parameter list) is not a proper list is left unexpanded for the caller's
/// validation to report, so an unvalidated annotation such as `(fn i64 str)` never crashes the walker.
pub fn xae_expand_type_in(texpr: Val, smap: Val, tpset: Val, submap: Val, visiting: Val, budget: Val) -> Val {
    if (budget <= 0) {
        xae_raise("Type error: type alias expansion limit exceeded")
    } else {
        let b0 = al_wrap((budget - 1));
        if texpr.is_none() {
            (None, 1, b0)
        } else if symbolp(texpr) {
            if al_truthy(&(xae_sym_bang_p(texpr))) {
                let bs = string_downcase(texpr.to_string());
                if submap.contains_key(bs) {
                    let ent = submap.get(bs);
                    let sz = tail(ent);
                    if (budget < sz) {
                        xae_raise("Type error: type alias expansion limit exceeded")
                    } else {
                        (head(ent), sz, al_wrap((budget - sz)))
                    }
                } else {
                    (texpr, 1, b0)
                }
            } else {
                let s = string_downcase(texpr.to_string());
                if submap.contains_key(s) {
                    let ent = submap.get(s);
                    let sz = tail(ent);
                    if (budget < sz) {
                        xae_raise("Type error: type alias expansion limit exceeded")
                    } else {
                        (head(ent), sz, al_wrap((budget - sz)))
                    }
                } else if tpset.contains_key(s) {
                    (texpr, 1, b0)
                } else {
                    let arec = xae_lookup_alias(s, smap);
                    if arec.is_none() {
                        (texpr, 1, b0)
                    } else {
                        let tps = al_at(arec, 0);
                        let rhs = al_at(arec, 1);
                        if (!tps.is_none()) {
                            let want = xae_proper_list_len_loop(tps, 0);
                            xae_raise(concat("Type error: type ", s, " expects ", want.to_string(), (if (want == 1) { " type argument, got 0" } else { " type arguments, got 0" })))
                        } else if visiting.contains_key(s) {
                            xae_raise(concat("Type error: cyclic type alias ", s))
                        } else {
                            xae_expand_type_in(rhs, smap, HashMap::new(), HashMap::new(), map_put(visiting, s, true), b0)
                        }
                    }
                }
            }
        } else if (pairp(texpr) && symbolp(head(texpr)) && (!head(texpr).is_none())) {
            let hd = head(texpr);
            let args = tail(texpr);
            let hs = string_downcase(hd.to_string());
            if (xae_proper_list_len_loop(args, 0) < 0) {
                (texpr, 1, b0)
            } else if al_truthy(&(xae_t12_quote_type_p(texpr))) {
                (texpr, 1, b0)
            } else if al_truthy(&(xae_t15_record_form_p(texpr))) {
                xae_t15_expand_record_in(texpr, smap, tpset, submap, visiting, b0)
            } else if al_truthy(&(xae_t12_refine_p(texpr, smap, tpset))) {
                let (eb, bsz, b1) = xae_expand_type_in(head(texpr), smap, tpset, submap, visiting, b0);
                (xae_t12_refine_merge(eb, head(tail(texpr)), tail(tail(texpr)), smap, tpset), al_wrap((bsz + 1)), b1)
            } else if ((hs == "fn") || (hs == "function")) {
                if (!(pairp(args) && (xae_proper_list_len_loop(head(args), 0) >= 0))) {
                    (texpr, 1, b0)
                } else if (pairp(tail(args)) && tail(tail(args)).is_none()) {
                    let (eparams, _pszs, psz, b1) = xae_expand_type_list_in(head(args), smap, tpset, submap, visiting, b0, None, None, 0);
                    let (eret, rsz, b2) = xae_expand_type_in(head(tail(args)), smap, tpset, submap, visiting, b1);
                    (vec![hd, eparams, eret], al_wrap((1 + al_wrap((psz + rsz)))), b2)
                } else if (pairp(tail(args)) && pairp(tail(tail(args))) && tail(tail(tail(args))).is_none()) {
                    let (eparams, _pszs, psz, b1) = xae_expand_type_list_in(head(args), smap, tpset, submap, visiting, b0, None, None, 0);
                    let (eret, rsz, b2) = xae_expand_type_in(head(tail(args)), smap, tpset, submap, visiting, b1);
                    (vec![hd, eparams, eret, xae_subst_fn_eff(nth(2, args), submap)], al_wrap((2 + al_wrap((psz + rsz)))), b2)
                } else {
                    (texpr, 1, b0)
                }
            } else if (hs == "?") {
                if (pairp(args) && tail(args).is_none()) {
                    let (et, esz, b1) = xae_expand_type_in(head(args), smap, tpset, submap, visiting, b0);
                    if (pairp(et) && symbolp(head(et)) && (string_downcase(head(et).to_string()) == "?")) {
                        (et, esz, b1)
                    } else {
                        (vec![hd, et], al_wrap((1 + esz)), b1)
                    }
                } else {
                    (texpr, 1, b0)
                }
            } else if (hs == "struct") {
                if (pairp(args) && tail(args).is_none() && symbolp(head(args))) {
                    let (et, esz, b1) = xae_expand_type_in(head(args), smap, tpset, submap, visiting, b0);
                    ((if symbolp(et) { vec![hd, et] } else { et }), al_wrap((1 + esz)), b1)
                } else {
                    (texpr, 1, b0)
                }
            } else if (hs == "dyn") {
                xae_t18b_expand_dyn_in(texpr, smap, tpset, submap, visiting, b0)
            } else if (al_truthy(&(xae_eff_arg_shape_p(hd))) && (!(al_truthy(&(xae_t21a_qual_nt_head_p(hd, smap)))))) {
                let se = xae_subst_eff_elems(texpr, submap, None);
                let sz = (if pairp(se) { al_wrap((1 + xae_proper_list_len_loop(se, 0))) } else { 1 });
                if (budget < sz) {
                    xae_raise("Type error: type alias expansion limit exceeded")
                } else {
                    (se, sz, al_wrap((budget - sz)))
                }
            } else {
                let arec = (if al_truthy(&(xae_sym_bang_p(hd))) { None } else { xae_lookup_alias(hs, smap) });
                if arec.is_none() {
                    let (eargs, _szs, asz, b1) = xae_expand_type_list_in(args, smap, tpset, submap, visiting, b0, None, None, 0);
                    (cons(hd, eargs), al_wrap((1 + asz)), b1)
                } else {
                    let tps = al_at(arec, 0);
                    let rhs = al_at(arec, 1);
                    let want = xae_proper_list_len_loop(tps, 0);
                    let got = xae_proper_list_len_loop(args, 0);
                    if (!(want == got)) {
                        xae_raise(concat("Type error: type ", hs, " expects ", want.to_string(), (if (want == 1) { " type argument, got " } else { " type arguments, got " }), got.to_string()))
                    } else {
                        let (eargs, eszs, _asz, b1) = xae_expand_type_list_in(args, smap, tpset, submap, visiting, b0, None, None, 0);
                        if visiting.contains_key(hs) {
                            xae_raise(concat("Type error: cyclic type alias ", hs))
                        } else {
                            xae_expand_type_in(rhs, smap, HashMap::new(), xae_bind_tparam_sub(tps, eargs, eszs, HashMap::new()), map_put(visiting, hs, true), b1)
                        }
                    }
                }
            }
        } else {
            (texpr, 1, b0)
        }
    }
}

/// Entry point expanding all type aliases in a type expression under a bounded 4096-node expansion budget.
pub fn xae_expand_type(texpr: Val, smap: Val, tpset: Val, submap: Val, visiting: Val) -> Val {
    let (et, _sz, _rem) = xae_expand_type_in(texpr, smap, tpset, submap, visiting, 4096);
    et
}

/// Validates a surface type expression, expands all type aliases, and re-validates the expanded target type with `allow-val`.
/// The written annotation alone is also checked for a refinement binder naming a type parameter (`xae-t12-chk-binder-tp-own`).
pub fn xae_validate_and_expand_type_opts(texpr: Val, smap: Val, tpset: Val, effset: Val, allow_val: Val) -> Val {
    xae_t12_chk_binder_tp_own(texpr, smap, tpset);
    xae_validate_type_expr(texpr, smap, tpset, effset, None, allow_val);
    let et = xae_expand_type(texpr, smap, tpset, HashMap::new(), HashMap::new());
    xae_validate_type_expr(et, smap, tpset, effset, None, allow_val);
    et
}

/// Validates and expands a non-return surface type expression (forbidding top-level or nested `(values ...)`).
pub fn xae_validate_and_expand_type(texpr: Val, smap: Val, tpset: Val, effset: Val) -> Val {
    xae_validate_and_expand_type_opts(texpr, smap, tpset, effset, None)
}

/// Validates and expands a return-position or type-alias RHS type expression (allowing top-level `(values ...)`).
pub fn xae_validate_and_expand_ret_type(texpr: Val, smap: Val, tpset: Val, effset: Val) -> Val {
    xae_validate_and_expand_type_opts(texpr, smap, tpset, effset, true)
}

/// Rejects an alias-expanded top-level `(values ...)` type in a parameter, binding, binder, or field annotation (a slot
/// holds exactly one value) with the compiler's `xa-chk-not-values-type` message; returns `et` otherwise.
pub fn xae_chk_not_values_type(et: Val) -> Val {
    if (pairp(et) && symbolp(head(et)) && (string_downcase(head(et).to_string()) == "values")) {
        xae_raise(concat("Type error: (values ...) is only allowed as a return type, got ", xae_format_sexp(et)))
    } else {
        et
    }
}

/// Validates and expands a lambda/bind parameter type annotation while rejecting top-level ! uniqueness and `(values ...)`.
pub fn xae_validate_type_nobang(texpr: Val, smap: Val, tpset: Val, effset: Val) -> Val {
    if al_truthy(&(xae_type_has_top_bang_p(texpr))) {
        xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind")
    } else {
        let et = xae_validate_and_expand_type(texpr, smap, tpset, effset);
        if al_truthy(&(xae_type_has_top_bang_p(et))) {
            xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind")
        } else {
            et
        }
    }
}

/// Validates and expands a lambda return type annotation (allowing `(values ...)`, rejecting top-level ! uniqueness).
pub fn xae_validate_ret_type_nobang(texpr: Val, smap: Val, tpset: Val, effset: Val) -> Val {
    if al_truthy(&(xae_type_has_top_bang_p(texpr))) {
        xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind")
    } else {
        let et = xae_validate_and_expand_ret_type(texpr, smap, tpset, effset);
        if al_truthy(&(xae_type_has_top_bang_p(et))) {
            xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind")
        } else {
            et
        }
    }
}

/// Walks elements of a quasiquoted vector literal to validate typed annotations inside depth-0 unquote holes.
pub fn xae_validate_qq_vec_types(v: Val, i: Val, n: Val, depth: Val, smap: Val, tpset: Val, effset: Val) -> Val {
    if (i >= n) {
        true
    } else {
        xae_validate_qq_types(al_at(v, i), depth, smap, tpset, effset);
        xae_validate_qq_vec_types(v, al_wrap((i + 1)), n, depth, smap, tpset, effset)
    }
}

/// Walks quasiquote templates (lists and vectors) to validate typed annotations inside depth-0 unquote holes.
pub fn xae_validate_qq_types(form: Val, depth: Val, smap: Val, tpset: Val, effset: Val) -> Val {
    if vecp(form) {
        xae_validate_qq_vec_types(form, 0, form.len(), depth, smap, tpset, effset)
    } else if (!pairp(form)) {
        true
    } else {
        let hd = head(form);
        let tl = tail(form);
        if (symbolp(hd) &&
            al_truthy(&({
                let hn = string_downcase(hd.to_string());
                ((hn == "unquote") || (hn == "unquote-splicing"))
            })) &&
            pairp(tl) &&
            tail(tl).is_none()) {
            if (depth == 0) {
                xae_validate_expr_types(head(tl), smap, tpset, effset)
            } else {
                xae_validate_qq_types(head(tl), al_wrap((depth - 1)), smap, tpset, effset)
            }
        } else if (symbolp(hd) &&
            (string_downcase(hd.to_string()) == "quasiquote") &&
            pairp(tl) &&
            tail(tl).is_none()) {
            xae_validate_qq_types(head(tl), al_wrap((depth + 1)), smap, tpset, effset)
        } else {
            xae_validate_qq_types(hd, depth, smap, tpset, effset);
            xae_validate_qq_types(tl, depth, smap, tpset, effset)
        }
    }
}

/// Validates typed annotations across both test and body expressions of every cond clause.
pub fn xae_validate_cond_types(cls: Val, smap: Val, tpset: Val, effset: Val) -> Val {
    if (!pairp(cls)) {
        true
    } else {
        let cl = head(cls);
        if pairp(cl) {
            xae_validate_exprs_types(cl, smap, tpset, effset);
        } else {
            xae_validate_expr_types(cl, smap, tpset, effset);
        }
        xae_validate_cond_types(tail(cls), smap, tpset, effset)
    }
}

/// Validates type annotations and initializer expressions across a let/let*/par-let binding list.
pub fn xae_validate_let_bnds_types(bnds: Val, smap: Val, tpset: Val, effset: Val) -> Val {
    if (!pairp(bnds)) {
        true
    } else {
        let b = head(bnds);
        if (pairp(b) && pairp(tail(b)) && tail(tail(b)).is_none()) {
            let lhs = head(b);
            if (pairp(lhs) && symbolp(head(lhs)) && pairp(tail(lhs)) && tail(tail(lhs)).is_none()) {
                xae_chk_not_values_type(xae_validate_and_expand_type(head(tail(lhs)), smap, tpset, effset));
            } else {
                true;
            }
            xae_validate_expr_types(head(tail(b)), smap, tpset, effset);
        } else {
            true;
        }
        xae_validate_let_bnds_types(tail(bnds), smap, tpset, effset)
    }
}

/// Validates typed annotations inside case clause bodies while skipping literal datum keys.
pub fn xae_validate_case_types(cls: Val, smap: Val, tpset: Val, effset: Val) -> Val {
    if (!pairp(cls)) {
        true
    } else {
        let cl = head(cls);
        if pairp(cl) {
            xae_validate_exprs_types(tail(cl), smap, tpset, effset);
        } else {
            true;
        }
        xae_validate_case_types(tail(cls), smap, tpset, effset)
    }
}

/// Validates typed annotations inside match/recv-match guards, bodies, and :after timeouts while skipping patterns.
pub fn xae_validate_match_types(cls: Val, isrecv: Val, smap: Val, tpset: Val, effset: Val) -> Val {
    if (!pairp(cls)) {
        true
    } else {
        let cl = head(cls);
        if pairp(cl) {
            let pat = head(cl);
            let rem = tail(cl);
            if (al_truthy(&(isrecv)) &&
                pairp(pat) &&
                symbolp(head(pat)) &&
                (string_downcase(head(pat).to_string()) == ":after") &&
                pairp(tail(pat))) {
                xae_validate_expr_types(head(tail(pat)), smap, tpset, effset);
                xae_validate_exprs_types(rem, smap, tpset, effset);
            } else if (pairp(rem) &&
                symbolp(head(rem)) &&
                (string_downcase(head(rem).to_string()) == ":when") &&
                pairp(tail(rem))) {
                xae_t18_walk_pat_dflts(
                    pat,
                    (|e| {
                        xae_validate_expr_types(e, smap, tpset, effset)
                    })
                );
                xae_validate_exprs_types(tail(rem), smap, tpset, effset);
            } else {
                xae_t18_walk_pat_dflts(
                    pat,
                    (|e| {
                        xae_validate_expr_types(e, smap, tpset, effset)
                    })
                );
                xae_validate_exprs_types(rem, smap, tpset, effset);
            }
        } else {
            true;
        }
        xae_validate_match_types(tail(cls), isrecv, smap, tpset, effset)
    }
}

/// Recursively validates typed annotations across a list of expressions under the active function tpset and effset.
pub fn xae_validate_exprs_types(exprs: Val, smap: Val, tpset: Val, effset: Val) -> Val {
    if (!pairp(exprs)) {
        true
    } else {
        xae_validate_expr_types(head(exprs), smap, tpset, effset);
        xae_validate_exprs_types(tail(exprs), smap, tpset, effset)
    }
}

/// Walks an expression tree to enforce scoped type/effect parameter and alias validation on nested let/lambda/bind forms.
pub fn xae_validate_expr_types(expr: Val, smap: Val, tpset: Val, effset: Val) -> Val {
    if (!pairp(expr)) {
        true
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if (!symbolp(hd)) {
            xae_validate_exprs_types(expr, smap, tpset, effset)
        } else {
            let hn = string_downcase(hd.to_string());
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                true
            } else if (hn == "quasiquote") {
                if (pairp(args) && tail(args).is_none()) {
                    xae_validate_qq_types(head(args), 0, smap, tpset, effset)
                } else {
                    true
                }
            } else if ((hn == "let") || (hn == "let*") || (hn == "par-let")) {
                if pairp(args) {
                    xae_validate_let_bnds_types(head(args), smap, tpset, effset);
                    xae_validate_exprs_types(tail(args), smap, tpset, effset)
                } else {
                    true
                }
            } else if (hn == "lambda") {
                if pairp(args) {
                    let _ps = xae_parse_lambda_bind_params(head(args), "lambda", smap, tpset, effset);
                    let _pp = xae_t12e_validate_lam_preds(head(args), smap, tpset, effset);
                    let after = tail(args);
                    let has_ret = (pairp(after) && (symbolp(head(after)) && (string_downcase(head(after).to_string()) == "->")));
                    if al_truthy(&(has_ret)) {
                        if (pairp(tail(after)) && pairp(tail(tail(after)))) {
                            let rr = xae_t12e_split_lam_ret(head(tail(after)), smap, tpset);
                            xae_validate_ret_type_nobang(head(rr), smap, tpset, effset);
                            xae_check_ret_values_arity(head(rr), smap, tpset);
                            if tail(rr).is_none() {
                                true;
                            } else {
                                xae_validate_expr_types(tail(rr), smap, tpset, effset);
                            }
                            xae_validate_exprs_types(tail(tail(after)), smap, tpset, effset)
                        } else {
                            xae_raise("lambda -> requires return type and body")
                        }
                    } else {
                        xae_validate_exprs_types(after, smap, tpset, effset)
                    }
                } else {
                    true
                }
            } else if ((hn == "mv-let") || (hn == "bind")) {
                if pairp(args) {
                    xae_parse_lambda_bind_params(head(args), hn, smap, tpset, effset);
                    xae_validate_exprs_types(tail(args), smap, tpset, effset)
                } else {
                    true
                }
            } else if (hn == "values") {
                if (xae_proper_list_len_loop(args, 0) > 8) {
                    xae_raise("values: more than 8 return values not supported")
                } else {
                    xae_validate_exprs_types(args, smap, tpset, effset)
                }
            } else if (hn == "case") {
                if pairp(args) {
                    xae_validate_expr_types(head(args), smap, tpset, effset);
                    xae_validate_case_types(tail(args), smap, tpset, effset)
                } else {
                    true
                }
            } else if (hn == "cond") {
                xae_validate_cond_types(args, smap, tpset, effset)
            } else if (hn == "match") {
                if pairp(args) {
                    xae_validate_expr_types(head(args), smap, tpset, effset);
                    xae_validate_match_types(tail(args), None, smap, tpset, effset)
                } else {
                    true
                }
            } else if (hn == "recv-match") {
                xae_validate_match_types(args, true, smap, tpset, effset)
            } else if ((hn == "if-some") || (hn == "when-some")) {
                xae_t18_validate_some_types(hn, args, smap, tpset, effset)
            } else if ((hn == "if-match") || (hn == "when-match")) {
                xae_t18_validate_ifmatch_types(hn, args, smap, tpset, effset)
            } else if (hn == "pack-dyn") {
                xae_t18b_validate_pack_dyn_expr(args, smap, tpset, effset)
            } else if ((hn == "def") ||
                (hn == "def-") ||
                (hn == "defun") ||
                (hn == "defun-local") ||
                (hn == "struct") ||
                (hn == "defstruct") ||
                (hn == "data") ||
                (hn == "trait") ||
                (hn == "impl") ||
                (hn == "export")) {
                true
            } else {
                xae_validate_exprs_types(args, smap, tpset, effset)
            }
        }
    }
}

/// Validates typed annotations in top-level expressions (descending into top-level progn) using empty tpset and effset.
pub fn xae_validate_top_types(forms: Val, smap: Val) -> Val {
    if forms.is_none() {
        true
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (!head(f).is_none()) &&
            (string_downcase(head(f).to_string()) == "progn") &&
            al_truthy(&(xae_proper_list_p(f)))) {
            xae_validate_top_types(tail(f), smap);
        } else if (pairp(f) &&
            symbolp(head(f)) &&
            (!head(f).is_none()) &&
            (string_downcase(head(f).to_string()) == "type")) {
            true;
        } else {
            xae_validate_expr_types(f, smap, HashMap::new(), HashMap::new());
        }
        xae_validate_top_types(tail(forms), smap)
    }
}

/// Lowercases a type symbol and strips any leading '!' uniqueness sigil.
pub fn xae_unbang_type_str(sym_2: Val) -> Val {
    let s = string_downcase(sym_2.to_string());
    if ((s.len() > 1) && (al_at(s, 0) == 33)) {
        (&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        s
    }
}

/// Checks that every element of a list is a well-formed type expression.
pub fn xae_type_expr_list_p(xs: Val, smap: Val, tpset: Val) -> Val {
    if xs.is_none() {
        true
    } else if (pairp(xs) && al_truthy(&(xae_type_expr_p(head(xs), smap, tpset)))) {
        xae_type_expr_list_p(tail(xs), smap, tpset)
    } else {
        None
    }
}

/// Recognizes valid type expressions so return-type refinements (T pred) are not confused with parameterized types.
pub fn xae_type_expr_p(expr: Val, smap: Val, tpset: Val) -> Val {
    if symbolp(expr) {
        let s = if al_truthy(&(xae_t21a_sym_amp_p(expr))) {
            (&string_downcase(expr.to_string())[1..expr.to_string().len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            xae_unbang_type_str(expr)
        };
        al_or(
            xae_atomic_type_sym_p(expr),
            || al_or(
                (if al_truthy(&(xae_sym_bang_p(expr))) { xae_type_fbip_base_p(s) } else { None }),
                || if tpset.contains_key(string_downcase(expr.to_string())) {
                    true
                } else {
                    {
                        let ar = xae_lookup_tdecl_arity(s, smap);
                        ((!ar.is_none()) && (ar == 0))
                    }
                }
            )
        )
    } else if (pairp(expr) &&
        (xae_proper_list_len_loop(expr, 0) >= 0) &&
        symbolp(head(expr)) &&
        (!head(expr).is_none()) &&
        (!(al_eq(head(expr), true)))) {
        let hd = head(expr);
        let args = tail(expr);
        let raw_s = string_downcase(hd.to_string());
        let is_bang = xae_sym_bang_p(hd);
        let s = xae_unbang_type_str(hd);
        let n = xae_proper_list_len_loop(args, 0);
        if al_truthy(&(xae_t12_quote_type_p(expr))) {
            (!xae_t12_singleton_name(expr).is_none())
        } else if al_truthy(&(xae_t15_record_head_p(s))) {
            xae_t15_record_type_expr_p(expr, smap, tpset)
        } else if al_truthy(&(xae_t12_refine_p(expr, smap, tpset))) {
            xae_type_expr_p(head(expr), smap, tpset)
        } else if (al_truthy(&(is_bang)) && (s == "vec")) {
            if al_truthy(&(if (n == 1) {
                    true
                } else {
                    (if (n == 2) { xae_vec_len_ok_p(head(tail(args))) } else { None })
                })) {
                xae_type_expr_p(head(args), smap, tpset)
            } else {
                None
            }
        } else if (al_truthy(&(is_bang)) && (s == "map")) {
            (if (n == 2) { xae_type_expr_list_p(args, smap, tpset) } else { None })
        } else if (al_truthy(&(is_bang)) && al_truthy(&(xae_typed_vec_head_p(s)))) {
            (if (n == 1) { xae_vec_len_ok_p(head(args)) } else { None })
        } else if ((al_truthy(&(is_bang)) || al_truthy(&(xae_t21a_sym_amp_p(hd)))) &&
            al_truthy(&(xae_t21a_qual_nt_head_p(hd, smap)))) {
            let nt = (&raw_s[1..raw_s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let ar = xae_lookup_tdecl_arity(nt, smap);
            if (!ar.is_none()) {
                if (ar > 0) {
                    (if (n == ar) { xae_targ_list_p(args, smap, tpset) } else { None })
                } else {
                    None
                }
            } else {
                None
            }
        } else if al_truthy(&(is_bang)) {
            None
        } else if (s == "vec") {
            if al_truthy(&(if (n == 1) {
                    true
                } else {
                    (if (n == 2) { xae_vec_len_ok_p(head(tail(args))) } else { None })
                })) {
                xae_type_expr_p(head(args), smap, tpset)
            } else {
                None
            }
        } else if al_truthy(&(xae_typed_vec_head_p(s))) {
            (if (n == 1) { xae_vec_len_ok_p(head(args)) } else { None })
        } else if ((s == "list") || (s == "pvec") || (s == "?") || (s == "future")) {
            (if (n == 1) { xae_type_expr_p(head(args), smap, tpset) } else { None })
        } else if ((s == "map") || (s == "pair")) {
            (if (n == 2) { xae_type_expr_list_p(args, smap, tpset) } else { None })
        } else if (s == "pid") {
            (if (n == 1) { xae_type_expr_p(head(args), smap, tpset) } else { None })
        } else if (s == "or") {
            if (n >= 2) {
                if al_truthy(&(xae_union_has_nonnil_p(args))) {
                    xae_type_expr_list_p(xae_union_nonnil_members(args, None), smap, tpset)
                } else {
                    None
                }
            } else {
                None
            }
        } else if ((s == "values") || (s == "tuple")) {
            (if (n >= 1) { xae_type_expr_list_p(args, smap, tpset) } else { None })
        } else if (s == "struct") {
            (if (n == 1) { xae_type_expr_p(head(args), smap, tpset) } else { None })
        } else if (s == "dyn") {
            xae_t18b_dyn_type_expr_p(args, smap, tpset)
        } else if ((s == "fn") || (s == "function")) {
            if al_truthy(&((if (n == 2) { true } else { (if (n == 3) { xae_fn_eff_shape_p(nth(2, args)) } else { None }) }))) {
                if (xae_proper_list_len_loop(head(args), 0) >= 0) {
                    if al_truthy(&(xae_type_expr_list_p(head(args), smap, tpset))) {
                        xae_type_expr_p(head(tail(args)), smap, tpset)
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
            let ar = xae_lookup_tdecl_arity(raw_s, smap);
            al_or(
                if (!ar.is_none()) {
                    if (ar > 0) {
                        (if (n == ar) { xae_targ_list_p(args, smap, tpset) } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                },
                || xae_t15_assoc_proj_shape_p(raw_s, args, smap, tpset)
            )
        }
    } else {
        None
    }
}

/// Shape check for the arguments of a user-declared parameterized type, allowing effect arguments
/// (`!io`, `!pure`, `!e`, and on aliases `()` / `(!io !fs)`) in effect-parameter positions.
pub fn xae_targ_list_p(xs: Val, smap: Val, tpset: Val) -> bool {
    if xs.is_none() {
        true
    } else if (pairp(xs) &&
        (head(xs).is_none() ||
            al_truthy(&(xae_eff_arg_shape_p(head(xs)))) ||
            al_truthy(&(xae_eff_list_shape_p(head(xs)))) ||
            al_truthy(&(xae_type_expr_p(head(xs), smap, tpset))))) {
        xae_targ_list_p(tail(xs), smap, tpset)
    } else {
        None
    }
}

/// Explicit-stack walk checking whether a return-annotation subform contains an unquoted reference to result.
pub fn xae_ret_mentions_result_loop(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let expr = head(stk);
        let rem = tail(stk);
        if (symbolp(expr) && (!expr.is_none())) {
            if (string_downcase(expr.to_string()) == "result") {
                true
            } else {
                xae_ret_mentions_result_loop(rem)
            }
        } else if pairp(expr) {
            let hd = head(expr);
            if (symbolp(hd) &&
                (!hd.is_none()) &&
                al_truthy(&({
                    let hn = string_downcase(hd.to_string());
                    ((hn == "quote") || (hn == "__xa_vec_lit"))
                }))) {
                xae_ret_mentions_result_loop(rem)
            } else {
                xae_ret_mentions_result_loop(cons(hd, cons(tail(expr), rem)))
            }
        } else {
            xae_ret_mentions_result_loop(rem)
        }
    }
}

/// Detects whether a return-annotation subform mentions result, distinguishing refinement predicates from type args.
pub fn xae_ret_mentions_result_p(expr: Val) -> Val {
    xae_ret_mentions_result_loop(vec![expr])
}

/// Recognizes known refinement predicate head operators to distinguish (list (= x 999)) from invalid (vec (Bogus)).
pub fn xae_ret_pred_head_p(p0: Val) -> Val {
    if pairp(p0) {
        if symbolp(head(p0)) {
            if (!head(p0).is_none()) {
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
                                                                            (s == "f64<=") ||
                                                                            (
                                                                                (s == "f64>=") ||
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

/// True when a form is headed by the symbol `or`, which spells both a closed union type and a predicate disjunction.
pub fn xae_or_head_p(p0: Val) -> bool {
    (
        pairp(p0) &&
        (
            symbolp(head(p0)) &&
            ((!head(p0).is_none()) && (string_downcase(head(p0).to_string()) == "or"))
        )
    )
}

/// True when every member of a closed union's member list reads as a union member type: `nil` (nullability), a
/// nested closed union per `xae-or-type-expr-p`, or a well-formed type expression.
pub fn xae_or_members_type_p(xs: Val, smap: Val, tpset: Val) -> bool {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else if head(xs).is_none() {
        xae_or_members_type_p(tail(xs), smap, tpset)
    } else if al_truthy(&(xae_or_head_p(head(xs)))) {
        if al_truthy(&(xae_or_type_expr_p(head(xs), smap, tpset))) {
            xae_or_members_type_p(tail(xs), smap, tpset)
        } else {
            None
        }
    } else if al_truthy(&(xae_type_expr_p(head(xs), smap, tpset))) {
        xae_or_members_type_p(tail(xs), smap, tpset)
    } else {
        None
    }
}

/// True for a closed-union type expression, so a `-> (list (or i64 str))` annotation is never mistaken for a
/// `(T pred)` return refinement just because `or` also heads refinement predicates. As in the compiler, `nil` members
/// count, so an all-`nil` union such as `(or nil nil)` reads as a union type and type validation rejects it.
pub fn xae_or_type_expr_p(p0: Val, smap: Val, tpset: Val) -> bool {
    if al_truthy(&(xae_or_head_p(p0))) {
        if (xae_proper_list_len_loop(tail(p0), 0) >= 2) {
            xae_or_members_type_p(tail(p0), smap, tpset)
        } else {
            None
        }
    } else {
        None
    }
}

/// Separates a declared return type from an optional refinement predicate attached to a -> annotation: a Wave-T12
/// refinement (an alias such as `Port` or an inline `(i64 r (>= r 0))`) first, then the pre-T12 `(T pred)` shape,
/// whose refined alias base contributes its own predicates too.
pub fn xae_split_ret_refinement(rawret: Val, smap: Val, tpset: Val) -> Val {
    let t12 = xae_t12_ret_refine(rawret, smap, tpset);
    if t12.is_none() {
        xae_t12_ret_alias2(xae_split_ret_refinement_tp(rawret, smap, tpset), smap, tpset)
    } else {
        t12
    }
}

/// Separates a declared return type from an optional refinement predicate (T pred) attached to -> annotations. A quoted
/// datum is a singleton type, never a predicate, as the compiler's `xa-split-ret-refinement-tp` reads it, and neither is
/// an element type reaching a refinement spec (`xae-t12-ctr-spec-p`), even one reading `result`.
pub fn xae_split_ret_refinement_tp(rawret: Val, smap: Val, tpset: Val) -> Val {
    if (pairp(rawret) && (xae_proper_list_len_loop(rawret, 0) == 2)) {
        let t0 = head(rawret);
        let p0 = head(tail(rawret));
        let res_tp = tpset.contains_key("result");
        let res_ty = {
            let ar = xae_lookup_tdecl_arity("result", smap);
            ((!ar.is_none()) && (ar == 0))
        };
        let t0_non_atomic = if symbolp(t0) {
            if (!t0.is_none()) {
                {
                    let ts = string_downcase(t0.to_string());
                    (
                        (ts == "values") ||
                        ((ts == "fn") || ((ts == "function") || ((ts == "struct") || ((ts == "?") || (ts == "tuple")))))
                    )
                }
            } else {
                None
            }
        } else {
            None
        };
        let has_res = (if (!al_truthy(&(res_tp))) { xae_ret_mentions_result_p(p0) } else { None });
        if ((!al_truthy(&(res_tp))) &&
            (!al_truthy(&(res_ty))) &&
            (!al_truthy(&(t0_non_atomic))) &&
            al_eq(p0, sym("result"))) {
            cons(t0, p0)
        } else if ((!pairp(p0)) || al_truthy(&(xae_t12_quote_type_p(p0)))) {
            cons(rawret, None)
        } else if (symbolp(t0) && (!t0.is_none())) {
            let ts = string_downcase(t0.to_string());
            if ((ts == "values") ||
                (ts == "fn") ||
                (ts == "function") ||
                (ts == "struct") ||
                (ts == "?") ||
                (ts == "tuple")) {
                cons(rawret, None)
            } else if ((ts == "list") ||
                (ts == "vec") ||
                (ts == "pvec") ||
                (ts == "!vec") ||
                (ts == "map") ||
                (ts == "!map") ||
                (ts == "pair") ||
                (ts == "future")) {
                if ((al_truthy(&(has_res)) ||
                        (al_truthy(&(xae_ret_pred_head_p(p0))) &&
                            (!(al_truthy(&(xae_or_type_expr_p(p0, smap, tpset))))))) &&
                    (!(al_truthy(&(xae_t12_ctr_spec_p(rawret, smap, tpset)))))) {
                    cons(t0, p0)
                } else {
                    cons(rawret, None)
                }
            } else {
                let ar = xae_lookup_tdecl_arity(ts, smap);
                if ((!ar.is_none()) && (ar > 0)) {
                    if ((ar == 1) && (!al_truthy(&(has_res))) && al_truthy(&(xae_type_expr_p(p0, smap, tpset)))) {
                        cons(rawret, None)
                    } else if al_truthy(&(has_res)) {
                        cons(t0, p0)
                    } else {
                        cons(rawret, None)
                    }
                } else if al_truthy(&(xae_type_expr_p(rawret, smap, tpset))) {
                    cons(rawret, None)
                } else {
                    cons(t0, p0)
                }
            }
        } else {
            cons(t0, p0)
        }
    } else {
        cons(rawret, None)
    }
}

/// Validates lowercase capability names against Alien's supported capability set.
pub fn xae_cap_name_valid_p(low: Val) -> Val {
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
                            (
                                (low == "actors") ||
                                ((low == "jit") || ((low == "try") || ((low == "dyn") || (low == "ffi"))))
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Validates a single !cap or declared !e annotation on a def header, rejecting the removed !pure annotation.
pub fn xae_check_one_cap(sym_2: Val, effset: Val) -> Val {
    if (!symbolp(sym_2)) {
        xae_raise(concat("Unknown capability annotation: ", xae_format_sexp(sym_2)))
    } else {
        let raw = sym_2.to_string();
        if ((raw.len() < 2) || (!(al_at(raw, 0) == 33))) {
            xae_raise(concat("Unknown capability annotation: ", raw))
        } else {
            let low_full = string_downcase(raw);
            let low = (&low_full[1..low_full.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            if (low == "pure") {
                xae_raise("Capability error: functions are pure by default; !pure is removed")
            } else if al_truthy(&(xae_cap_name_valid_p(low))) {
                low
            } else if effset.contains_key(low_full) {
                low_full
            } else {
                xae_raise(concat("Unknown capability annotation: ", raw))
            }
        }
    }
}

/// Validates every capability or declared effect-variable symbol inside a parenthesized (!cap1 !e ...) clause.
pub fn xae_check_cap_list_loop(xs: Val, effset: Val) -> Val {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        xae_raise("Unknown capability annotation: invalid capability list")
    } else {
        xae_check_one_cap(head(xs), effset);
        xae_check_cap_list_loop(tail(xs), effset)
    }
}

/// Validates either a single capability/effect-var symbol or a list of them on a function definition.
pub fn xae_check_cap_spec(c0: Val, effset: Val) -> Val {
    if symbolp(c0) {
        xae_check_one_cap(c0, effset);
        true
    } else if pairp(c0) {
        xae_check_cap_list_loop(c0, effset)
    } else {
        xae_raise("Unknown capability annotation: invalid capability spec")
    }
}

/// Consumes and validates an optional capability/effect-var specification immediately before a function's contracts/body.
pub fn xae_split_defun_cap(rest: Val, effset: Val) -> Val {
    if (pairp(rest) && pairp(tail(rest))) {
        let c0 = head(rest);
        if (al_truthy(&(xae_sym_bang_p(c0))) || (pairp(c0) && al_truthy(&(xae_sym_bang_p(head(c0)))))) {
            xae_check_cap_spec(c0, effset);
            tail(rest)
        } else {
            rest
        }
    } else {
        rest
    }
}

/// Tail-recursively prepends reversed list elements onto a target list.
pub fn xae_rev_append<A>(rxs: Vec<A>, tail_2: Vec<A>) -> Vec<A> {
    if rxs.is_none() {
        tail_2
    } else {
        xae_rev_append(tail(rxs), cons(head(rxs), tail_2))
    }
}

/// Peels leading (requires ...), (ensures ...), and (decreases ...) clauses off a function body.
pub fn xae_split_contracts_loop(forms: Val, reqs_rev: Val, ens_rev: Val, decs_rev: Val) -> Val {
    if (pairp(forms) && pairp(tail(forms)) && pairp(head(forms)) && symbolp(head(head(forms)))) {
        let hd = string_downcase(head(head(forms)).to_string());
        let tail_2 = tail(head(forms));
        if ((hd == "requires") || (hd == "ensures") || (hd == "decreases")) {
            if (!al_truthy(&(xae_proper_list_p(tail_2)))) {
                xae_raise("Malformed expression: improper argument list")
            } else if (hd == "requires") {
                xae_split_contracts_loop(tail(forms), xae_rev_append(tail_2, reqs_rev), ens_rev, decs_rev)
            } else if (hd == "ensures") {
                xae_split_contracts_loop(tail(forms), reqs_rev, xae_rev_append(tail_2, ens_rev), decs_rev)
            } else {
                xae_split_contracts_loop(tail(forms), reqs_rev, ens_rev, xae_rev_append(tail_2, decs_rev))
            }
        } else {
            vec![reverse(reqs_rev), reverse(ens_rev), reverse(decs_rev), forms]
        }
    } else {
        vec![reverse(reqs_rev), reverse(ens_rev), reverse(decs_rev), forms]
    }
}

/// Recognizes the &rest marker that introduces a function's rest parameter in a def/def-/lambda parameter list.
pub fn xae_rest_marker_p(x: Val) -> bool {
    (symbolp(x) && ((!x.is_none()) && (string_downcase(x.to_string()) == "&rest")))
}

/// Checks whether an alias-expanded type expression is a list type, the only annotation a typed &rest binder accepts.
pub fn xae_list_type_p(texpr: Val) -> bool {
    if symbolp(texpr) {
        ((!texpr.is_none()) && (string_downcase(texpr.to_string()) == "list"))
    } else if (pairp(texpr) && symbolp(head(texpr)) && (!head(texpr).is_none())) {
        (
            (string_downcase(head(texpr).to_string()) == "list") &&
            (pairp(tail(texpr)) && tail(tail(texpr)).is_none())
        )
    } else {
        None
    }
}

/// Validates a typed &rest binder's annotation: !unique is rejected outright and the expanded type must stay a list type,
/// so the collected rest arguments always keep their (list T) representation.
pub fn xae_validate_rest_type(texpr: Val, nm: Val, who: String, smap: Val, tpset: Val, effset: Val) -> Val {
    if al_truthy(&(xae_type_has_top_bang_p(texpr))) {
        xae_raise(concat("Type error: &rest parameter ", nm.to_string(), " in ", who, " cannot be a !unique type"))
    } else {
        let et = xae_validate_and_expand_type(texpr, smap, tpset, effset);
        if al_truthy(&(xae_list_type_p(et))) {
            et
        } else {
            xae_raise(concat("Type error: &rest parameter annotation must be a list type (", nm.to_string(), " in ", who, ")"))
        }
    }
}

/// Extracts the single binder that must close a parameter list after &rest, validating a typed
/// (xs (list T)) annotation plus, where the caller admits inline refinements as AOT does, a trailing
/// (xs (list T) pred) predicate; returns the binder name and that predicate (nil when unrefined).
pub fn xae_parse_rest_binder(xs: Val, who: String, smap: Val, tpset: Val, effset: Val, allow_pred: Val) -> Val {
    if ((!pairp(xs)) || (!tail(xs).is_none())) {
        xae_raise(concat("Invalid &rest parameter in ", who, ": &rest expects exactly one trailing parameter"))
    } else {
        let p = head(xs);
        if (symbolp(p) && (!p.is_none()) && (!al_truthy(&(xae_rest_marker_p(p))))) {
            (p, None)
        } else if (pairp(p) &&
            symbolp(head(p)) &&
            (!head(p).is_none()) &&
            pairp(tail(p)) &&
            tail(tail(p)).is_none() &&
            (!al_truthy(&(xae_rest_marker_p(head(p)))))) {
            xae_validate_rest_type(head(tail(p)), head(p), who, smap, tpset, effset);
            (head(p), None)
        } else if (al_truthy(&(allow_pred)) &&
            pairp(p) &&
            symbolp(head(p)) &&
            (!head(p).is_none()) &&
            pairp(tail(p)) &&
            pairp(tail(tail(p))) &&
            tail(tail(tail(p))).is_none() &&
            (!al_truthy(&(xae_rest_marker_p(head(p)))))) {
            xae_validate_rest_type(head(tail(p)), head(p), who, smap, tpset, effset);
            (head(p), nth(2, p))
        } else {
            xae_raise(concat("Invalid &rest parameter in ", who, ": expects symbol or (name (list T))", (if al_truthy(&(allow_pred)) { " or (name (list T) pred)" } else { "" })))
        }
    }
}

/// Strips type annotations from parameter or field declarations while validating and expanding types in scope.
pub fn xae_strip_param_types_loop(xs: Val, who: String, smap: XaeSymMap, tpset: XaeStrSet, acc: XaeSymList) -> XaeSymList {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs) {
        let p = head(xs);
        if symbolp(p) {
            xae_strip_param_types_loop(tail(xs), who, smap, tpset, cons(p, acc))
        } else if (pairp(p) && symbolp(head(p)) && pairp(tail(p)) && tail(tail(p)).is_none()) {
            xae_chk_not_values_type(xae_validate_and_expand_type(head(tail(p)), smap, tpset, tpset));
            xae_strip_param_types_loop(tail(xs), who, smap, tpset, cons(head(p), acc))
        } else {
            xae_raise(concat(who, " expects symbol or (name type), got ", xae_format_sexp(p)))
        }
    } else {
        xae_raise(concat(who, " expects proper list"))
    }
}

/// Extracts bare parameter/field symbol names from an optionally typed declaration list.
pub fn xae_strip_param_types(xs: Val, who: String, smap: XaeSymMap, tpset: XaeStrSet) -> XaeSymList {
    xae_strip_param_types_loop(xs, who, smap, tpset, None)
}

/// Parses def parameters of shape x, (x T), or refined (x T pred), validating types/effects and collecting inline requires;
/// returns #(params reqs rest-idx) where rest-idx is the 0-based fixed-param count or -1 when non-variadic.
pub fn xae_parse_params_with_reqs_loop(xs: Val, who: Val, smap: Val, tpset: Val, effset: Val, pacc: Val, racc: Val, idx: i64) -> Val {
    if xs.is_none() {
        vec![reverse(pacc), reverse(racc), -1]
    } else if pairp(xs) {
        let p = head(xs);
        if al_truthy(&(xae_rest_marker_p(p))) {
            let (rnm, rpred) = xae_parse_rest_binder(tail(xs), who, smap, tpset, effset, true);
            vec![
                reverse(cons(rnm, pacc)),
                reverse((if rpred.is_none() { racc } else { cons(rpred, racc) })),
                idx
            ]
        } else if symbolp(p) {
            xae_parse_params_with_reqs_loop(tail(xs), who, smap, tpset, effset, cons(p, pacc), racc, al_wrap((idx + 1)))
        } else if (pairp(p) && symbolp(head(p)) && pairp(tail(p)) && tail(tail(p)).is_none()) {
            xae_chk_not_values_type(xae_validate_and_expand_type(head(tail(p)), smap, tpset, effset));
            xae_parse_params_with_reqs_loop(tail(xs), who, smap, tpset, effset, cons(head(p), pacc), xae_rev_append(xae_t12_preds_for(head(tail(p)), smap, tpset, head(p)), racc), al_wrap((idx + 1)))
        } else if (pairp(p) &&
            symbolp(head(p)) &&
            pairp(tail(p)) &&
            pairp(tail(tail(p))) &&
            tail(tail(tail(p))).is_none()) {
            xae_chk_not_values_type(xae_validate_and_expand_type(head(tail(p)), smap, tpset, effset));
            xae_parse_params_with_reqs_loop(tail(xs), who, smap, tpset, effset, cons(head(p), pacc), cons(nth(2, p), xae_rev_append(xae_t12_preds_for(head(tail(p)), smap, tpset, head(p)), racc)), al_wrap((idx + 1)))
        } else if (pairp(p) && (!al_truthy(&(xae_proper_list_p(p))))) {
            xae_raise("Malformed expression: improper argument list")
        } else {
            xae_raise("Invalid parameter specification")
        }
    } else {
        xae_raise("Malformed argument list")
    }
}

/// Parses lambda/bind/mv-let binders (bare non-nil symbol or (var Type)), rejecting duplicates, malformed entries, and ! unique types;
/// returns (params . rest-idx) where rest-idx is the fixed-param count before &rest or -1 when non-variadic.
pub fn xae_parse_lambda_bind_params_loop(xs: Val, who: Val, smap: Val, tpset: Val, effset: Val, seen: Val, acc: Val, idx: i64) -> Val {
    if xs.is_none() {
        cons(reverse(acc), -1)
    } else if pairp(xs) {
        let p = head(xs);
        if (al_truthy(&(xae_rest_marker_p(p))) && (who == "lambda")) {
            let (rnm, _rpred) = xae_parse_rest_binder(tail(xs), who, smap, tpset, effset, None);
            let nm = rnm;
            let key = string_downcase(nm.to_string());
            if seen.contains_key(key) {
                xae_raise(concat("Duplicate parameter ", nm.to_string(), " in ", who))
            } else {
                cons(reverse(cons(nm, acc)), idx)
            }
        } else if (symbolp(p) && (!p.is_none())) {
            let key = string_downcase(p.to_string());
            if seen.contains_key(key) {
                xae_raise(concat("Duplicate ", (if (who == "lambda") { "parameter " } else { "variable " }), p.to_string(), " in ", who))
            } else {
                xae_parse_lambda_bind_params_loop(tail(xs), who, smap, tpset, effset, map_put(seen, key, true), cons(p, acc), al_wrap((idx + 1)))
            }
        } else if (pairp(p) &&
            symbolp(head(p)) &&
            (!head(p).is_none()) &&
            pairp(tail(p)) &&
            (tail(tail(p)).is_none() ||
                ((who == "lambda") && pairp(tail(tail(p))) && tail(tail(tail(p))).is_none() && pairp(nth(2, p))))) {
            let nm = head(p);
            let key = string_downcase(nm.to_string());
            if seen.contains_key(key) {
                xae_raise(concat("Duplicate ", (if (who == "lambda") { "parameter " } else { "variable " }), nm.to_string(), " in ", who))
            } else {
                xae_chk_not_values_type(xae_validate_type_nobang(head(tail(p)), smap, tpset, effset));
                xae_parse_lambda_bind_params_loop(tail(xs), who, smap, tpset, effset, map_put(seen, key, true), cons(nm, acc), al_wrap((idx + 1)))
            }
        } else {
            xae_raise(concat(who, " expects symbol or (name type), got ", xae_format_sexp(p)))
        }
    } else {
        xae_raise(concat(who, " expects proper list"))
    }
}

/// Extracts validated bare binder symbol names plus the &rest fixed-param count (-1 when non-variadic) from a lambda param list.
pub fn xae_parse_lambda_params_rest(xs: Val, who: Val, smap: Val, tpset: Val, effset: Val) -> Val {
    xae_parse_lambda_bind_params_loop(xs, who, smap, tpset, effset, HashMap::new(), None, 0)
}

/// Extracts validated bare binder symbol names from a lambda, bind, or mv-let parameter list.
pub fn xae_parse_lambda_bind_params(xs: Val, who: Val, smap: Val, tpset: Val, effset: Val) -> Val {
    head(xae_parse_lambda_params_rest(xs, who, smap, tpset, effset))
}

/// Extracts parameter names, inline refinement predicates, and &rest fixed-param count from a function parameter list.
pub fn xae_parse_params_with_reqs(xs: Val, who: Val, smap: Val, tpset: Val, effset: Val) -> Val {
    xae_parse_params_with_reqs_loop(xs, who, smap, tpset, effset, None, None, 0)
}

/// Runtime type descriptors (mirror of the compiler's normalised types):
///   0 any / 1 i64 (fixnum) / "i64raw" (raw all-i64 struct field: any int64)
///   "int" exact integer (fixnum or BigInt) / "num" any number (fixnum, BigInt or f64)
///   "f64" "bool" "str" "sym" "slice" "f64-vec" "i64-vec" "f32-vec" "i32-vec"
///   "u8-vec" "vec" "pvec" "map" "pid" "pair" "list" "fn" "future" "strbuf"
///   "tup:<N>" fixed-length tuple / "opt:<inner>" nullable type
///   (name-sym . dtype-key-sym)  struct / data type reference
/// Constructs the (name-sym . __dtype:name) runtime type descriptor pair for struct/ADT checks.
pub fn xae_struct_pt(s: String) -> (Symbol, Symbol) {
    cons(string_to_symbol(s), string_to_symbol(concat("__dtype:", s)))
}

/// Normalizes a lowercase atomic type name into the evaluator's compact runtime type descriptor.
pub fn xae_norm_sym_type(s: Val) -> Val {
    if ((s == "any") || (s == "t") || (s == "nil") || (s == "_")) {
        0
    } else if ((s == "i64") || (s == "fixnum")) {
        1
    } else if (s == "int") {
        "int"
    } else if ((s == "num") || (s == "number")) {
        "num"
    } else if ((s == "f64") || (s == "float")) {
        "f64"
    } else if ((s == "bool") || (s == "boolean")) {
        "bool"
    } else if ((s == "str") || (s == "string")) {
        "str"
    } else if ((s == "sym") || (s == "symbol")) {
        "sym"
    } else if ((s == "slice") ||
        (s == "strbuf") ||
        (s == "f64-vec") ||
        (s == "i64-vec") ||
        (s == "f32-vec") ||
        (s == "i32-vec") ||
        (s == "u8-vec")) {
        s
    } else if ((s == "vec") || (s == "vector")) {
        "vec"
    } else if ((s == "pvec") ||
        (s == "map") ||
        (s == "pid") ||
        (s == "pair") ||
        (s == "list") ||
        (s == "future")) {
        s
    } else if ((s == "fn") || (s == "function")) {
        "fn"
    } else {
        xae_struct_pt(s)
    }
}

/// Normalizes an atomic type name in a program's declaration scope. An explicit user `struct` or `data`
/// declaration named `num` or `number` shadows the Wave-T11 numeric builtin, exactly as a `(type Num i64)`
/// alias already does and as the compiler and `lib/semver.aln` expect; every other name is unaffected.
pub fn xae_norm_sym_type_in(s: String, smap: Val) -> Val {
    if smap.contains_key(string_to_symbol(concat("__nt_erased:", s))) {
        smap.get(string_to_symbol(concat("__nt_erased:", s)))
    } else if (((s == "num") || (s == "number")) &&
        (!((smap.get(string_to_symbol(concat("__typ_decl:", s)))).is_none()))) {
        xae_struct_pt(s)
    } else {
        xae_norm_sym_type(s)
    }
}

/// Checks whether a runtime descriptor value is a string starting with the given prefix (zero substring allocation).
pub fn xae_str_pfx_p(s: Val, pfx: String) -> bool {
    (if stringp(s) { string_eq_at(s, 0, pfx) } else { None })
}

/// Recovers the inner runtime descriptor of an "opt:<inner>" nullable descriptor, mirroring xae-type-ok-p's decoding.
pub fn xae_opt_inner_pt(pt: String) -> Val {
    let in_s = (&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
    if (in_s == "i64") {
        1
    } else if ((in_s.len() > 7) &&
        ((&in_s[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "struct:")) {
        xae_struct_pt((&in_s[7..in_s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        in_s
    }
}

/// Recognizes a closed-union (or m ...) runtime descriptor, distinct from (name . __dtype:name) struct pairs.
pub fn xae_or_pt_p(pt: Val) -> bool {
    (pairp(pt) && (al_eq(head(pt), sym("or")) && pairp(tail(pt))))
}

/// Recognizes a nullable closed-union (opt or m ...) runtime descriptor.
pub fn xae_opt_pt_p(pt: Val) -> bool {
    (pairp(pt) && (al_eq(head(pt), sym("opt")) && pairp(tail(pt))))
}

/// Recognizes either union descriptor flavour so diagnostics can print a readable expected type.
pub fn xae_union_pt_p(pt: Val) -> bool {
    al_or(xae_or_pt_p(pt), || xae_opt_pt_p(pt))
}

/// Tests membership of a normalized descriptor in a member list by value equality (union deduplication).
pub fn xae_pt_member_p(pt: Val, xs: Val) -> bool {
    if pairp(xs) {
        (if (pt == head(xs)) { true } else { xae_pt_member_p(pt, tail(xs)) })
    } else {
        None
    }
}

/// Map-backed O(N) union descriptor deduplication preserving first-occurrence declaration order.
// local
fn xae_pt_dedup_seen(xs: Val, seen: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let x = head(xs);
        if seen.contains_key(x) {
            xae_pt_dedup_seen(tail(xs), seen, acc)
        } else {
            xae_pt_dedup_seen(tail(xs), map_put(seen, x, true), cons(x, acc))
        }
    }
}

/// Seed a deduplication map from an initial reversed accumulator list.
// local
fn xae_pt_seed_seen(xs: Val, seen: Val) -> Val {
    if xs.is_none() {
        seen
    } else {
        xae_pt_seed_seen(tail(xs), map_put(seen, head(xs), true))
    }
}

/// Deduplicates union member descriptors while preserving their declaration order.
pub fn xae_pt_dedup(xs: Val, acc: Val) -> Val {
    xae_pt_dedup_seen(xs, xae_pt_seed_seen(acc, HashMap::new()), acc)
}

/// Detects a union member that imposes no runtime check, which makes the whole union unchecked.
pub fn xae_pts_any_trivial_p(pts: Val) -> bool {
    if pairp(pts) {
        al_or(xae_pt_trivial_p(head(pts)), || xae_pts_any_trivial_p(tail(pts)))
    } else {
        None
    }
}

/// Normalizes a (? T) inner descriptor into the union member list, reporting the hoisted nullability separately.
pub fn xae_union_add_member(nt: Val, opt: Val, acc: Val) -> Val {
    if al_truthy(&(xae_or_pt_p(nt))) {
        cons(opt, xae_rev_append(tail(nt), acc))
    } else if al_truthy(&(xae_opt_pt_p(nt))) {
        cons(true, xae_rev_append(tail(tail(nt)), acc))
    } else if (stringp(nt) && al_truthy(&(xae_str_pfx_p(nt, "opt:")))) {
        cons(true, cons(xae_opt_inner_pt(nt), acc))
    } else {
        cons(opt, cons(nt, acc))
    }
}

/// Normalizes every closed-union member, flattening nested unions and hoisting nil/(? T) members into one optional flag.
pub fn xae_norm_union_members(ms: Val, tpset: Val, smap: Val, opt: Val, acc: Val) -> Val {
    if ms.is_none() {
        cons(opt, reverse(acc))
    } else {
        let m = head(ms);
        if (m.is_none() || (symbolp(m) && (string_downcase(m.to_string()) == "nil"))) {
            xae_norm_union_members(tail(ms), tpset, smap, true, acc)
        } else {
            let pr = xae_union_add_member(xae_norm_type(m, tpset, smap), opt, acc);
            xae_norm_union_members(tail(ms), tpset, smap, head(pr), tail(pr))
        }
    }
}

/// Builds the runtime descriptor of a closed union: an unchecked 0 when any member is unchecked, the bare member when
/// one survives deduplication, and an (or ...) / nullable (opt or ...) descriptor otherwise.
pub fn xae_norm_union_type(ms: Val, tpset: Val, smap: Val) -> Val {
    let pr = xae_norm_union_members(ms, tpset, smap, None, None);
    let opt = head(pr);
    let mems = xae_pt_dedup(tail(pr), None);
    if mems.is_none() {
        0
    } else if al_truthy(&(xae_pts_any_trivial_p(mems))) {
        0
    } else if tail(mems).is_none() {
        if al_truthy(&(opt)) {
            xae_norm_opt_type(head(mems))
        } else {
            head(mems)
        }
    } else if al_truthy(&(opt)) {
        cons(sym("opt"), cons(sym("or"), mems))
    } else {
        cons(sym("or"), mems)
    }
}

/// Normalizes the inner runtime descriptor of an optional (? T) type, collapsing nested optionals and preserving nil-compatible types.
pub fn xae_norm_opt_type(inner: Val) -> Val {
    if ((inner == 0) || (inner == "bool") || (inner == "list")) {
        inner
    } else if (inner == 1) {
        "opt:i64"
    } else if al_truthy(&(xae_str_pfx_p(inner, "opt:"))) {
        inner
    } else if stringp(inner) {
        concat("opt:", inner)
    } else if al_truthy(&(xae_or_pt_p(inner))) {
        cons(sym("opt"), inner)
    } else if al_truthy(&(xae_opt_pt_p(inner))) {
        inner
    } else if pairp(inner) {
        concat("opt:struct:", head(inner).to_string())
    } else {
        0
    }
}

/// Normalizes a surface type expression (expanding aliases, stripping !, and erasing generic type params) into a runtime descriptor.
pub fn xae_norm_type(typ0: Val, tpset: Val, smap: Val) -> Val {
    let typ = xae_expand_type(typ0, smap, tpset, HashMap::new(), HashMap::new());
    if typ.is_none() {
        0
    } else if symbolp(typ) {
        let s = string_downcase(typ.to_string());
        if ((s.len() > 1) &&
            ((al_at(s, 0) == 33) ||
                ((al_at(s, 0) == 38) &&
                    smap.contains_key(string_to_symbol(concat("__nt_erased:", (&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))))) {
            xae_norm_sym_type_in((&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), smap)
        } else if tpset.contains_key(s) {
            0
        } else {
            xae_norm_sym_type_in(s, smap)
        }
    } else if (pairp(typ) && symbolp(head(typ))) {
        let hs = xae_unbang_type_str(head(typ));
        if al_truthy(&(xae_t12_quote_type_p(typ))) {
            xae_t12_singleton_pt(typ)
        } else if (hs == "record") {
            xae_t15_norm_record(typ, tpset, smap)
        } else if al_truthy(&(xae_t12_refine_p(typ, smap, tpset))) {
            xae_norm_type(head(typ), tpset, smap)
        } else if (hs == "vec") {
            let as_ = tail(typ);
            if (!(xae_proper_list_len_loop(as_, 0) == 2)) {
                "vec"
            } else if pairp(head(tail(as_))) {
                xae_t21_norm_vec_len("vec", head(tail(as_)))
            } else if al_truthy(&(xae_t12_len_sym_p(head(tail(as_))))) {
                xae_t12_lenvar_pt("vec", head(tail(as_)))
            } else if al_truthy(&(xae_vec_len_ok_p(head(tail(as_))))) {
                concat("vecn:", head(tail(as_)).to_string())
            } else {
                "vec"
            }
        } else if al_truthy(&(xae_typed_vec_head_p(hs))) {
            let as_ = tail(typ);
            if (!(xae_proper_list_len_loop(as_, 0) == 1)) {
                hs
            } else if pairp(head(as_)) {
                xae_t21_norm_vec_len(hs, head(as_))
            } else if al_truthy(&(xae_t12_len_sym_p(head(as_)))) {
                xae_t12_lenvar_pt(hs, head(as_))
            } else if al_truthy(&(xae_vec_len_ok_p(head(as_)))) {
                concat(xae_typed_vec_pfx(hs), head(as_).to_string())
            } else {
                hs
            }
        } else if ((hs == "pvec") || (hs == "list") || (hs == "map") || (hs == "pair") || (hs == "future")) {
            hs
        } else if (hs == "pid") {
            "pid"
        } else if (hs == "or") {
            xae_norm_union_type(tail(typ), tpset, smap)
        } else if ((hs == "fn") || (hs == "function")) {
            "fn"
        } else if (hs == "values") {
            0
        } else if (hs == "tuple") {
            let n = xae_proper_list_len_loop(tail(typ), 0);
            if (n >= 1) {
                concat("tup:", n.to_string())
            } else {
                0
            }
        } else if (hs == "?") {
            xae_norm_opt_type((if pairp(tail(typ)) { xae_norm_type(head(tail(typ)), tpset, smap) } else { 0 }))
        } else if ((hs == "struct") && pairp(tail(typ)) && symbolp(head(tail(typ)))) {
            xae_struct_pt(string_downcase(head(tail(typ)).to_string()))
        } else if (hs == "dyn") {
            xae_t18b_norm_dyn(typ, smap)
        } else if smap.contains_key(string_to_symbol(concat("__nt_erased:", hs))) {
            smap.get(string_to_symbol(concat("__nt_erased:", hs)))
        } else if (al_truthy(&(xae_t21a_sym_amp_p(head(typ)))) &&
            smap.contains_key(string_to_symbol(concat("__nt_erased:", (&hs[1..hs.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))) {
            smap.get(string_to_symbol(concat("__nt_erased:", (&hs[1..hs.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))
        } else {
            xae_struct_pt(hs)
        }
    } else {
        0
    }
}

/// Return-type marker of a declared `-> T`: the normalised type, or "any" for a declared type that needs no check
/// (any/t/nil/bool-like) so the function still truncates its result to ONE value like the compiled modes do;
/// `-> (values ...)` declares multiple results and keeps them (marker nil).
/// Recognizes a (values ...) return-type annotation so multiple return values are not truncated.
pub fn xae_values_type_p(typ: Val) -> Val {
    (pairp(typ) && (symbolp(head(typ)) && (string_downcase(head(typ).to_string()) == "values")))
}

/// Produces the return-type check marker for a def -> annotation, truncating 1-slot (values T) and preserving multi-slot values.
pub fn xae_ret_marker(typ0: Val, tpset: Val, smap: Val) -> Val {
    let typ = xae_expand_type(typ0, smap, tpset, HashMap::new(), HashMap::new());
    if al_truthy(&(xae_values_type_p(typ))) {
        let slots = tail(typ);
        if (pairp(slots) && tail(slots).is_none()) {
            "any"
        } else {
            None
        }
    } else {
        let nt = xae_norm_type(typ, tpset, smap);
        if (nt == 0) {
            "any"
        } else {
            nt
        }
    }
}

/// Normalizes a list of surface return types into runtime descriptors for multi-value lambda return slot checks.
pub fn xae_norm_types_list(ts: Val, tpset: Val, smap: Val, acc: Val) -> Val {
    if ts.is_none() {
        reverse(acc)
    } else {
        xae_norm_types_list(tail(ts), tpset, smap, cons(xae_norm_type(head(ts), tpset, smap), acc))
    }
}

/// Produces the return-type check marker for a lambda -> annotation, matching 74277df AOT: plain normalized type
/// (or "any" for truncation) on single -> T and 1-slot (values T), and (mv pt0 ...) on guarded 2+-slot (values ...).
pub fn xae_lam_ret_marker(typ0: Val, tpset: Val, smap: Val) -> Val {
    let typ = xae_expand_type(typ0, smap, tpset, HashMap::new(), HashMap::new());
    if al_truthy(&(xae_values_type_p(typ))) {
        let slots = tail(typ);
        if (!pairp(slots)) {
            None
        } else if tail(slots).is_none() {
            let nt = xae_norm_type(head(slots), tpset, smap);
            if (nt == 0) {
                "any"
            } else {
                nt
            }
        } else {
            let pts = xae_norm_types_list(slots, tpset, smap, None);
            if al_truthy(&(xae_list_all_p(xae_pt_trivial_p, pts))) {
                None
            } else {
                cons(sym("mv"), pts)
            }
        }
    } else {
        let nt = xae_norm_type(typ, tpset, smap);
        if (nt == 0) {
            "any"
        } else {
            nt
        }
    }
}

/// Checks whether an integer fits in signed 64-bit two's-complement raw i64 range.
pub fn xae_fix64p(v: Val) -> Val {
    (numberp(v) && ((!f64p(v)) && ((v >= -9223372036854775808) && (v <= 9223372036854775807))))
}

/// Parses an unsigned decimal integer suffix starting at index i in s, returning -1 on non-digits or fixnum overflow.
pub fn xae_parse_uint_loop(s: String, i: i64, n: i64, acc: i64) -> i64 {
    if (i >= n) {
        acc
    } else {
        let c = al_at(s, i);
        if ((c >= 48) && (c <= 57)) {
            let d = al_wrap((c - 48));
            if ((acc > 115292150460684697) || ((acc == 115292150460684697) && (d > 5))) {
                -1
            } else {
                xae_parse_uint_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + d)))
            }
        } else {
            -1
        }
    }
}

/// Returns the raw-struct kind ('raw-i64 or 'raw-f64) for a struct tag symbol in smap, or nil for boxed structs and other values.
pub fn xae_raw_struct_kind(tag: Val, smap: Val) -> Val {
    if symbolp(tag) {
        smap.get(string_to_symbol(concat("__raw_tag:", tag.to_string())))
    } else {
        None
    }
}

/// Checks whether every field slot [i..nf] of a raw-i64 or raw-f64 struct vector satisfies its unboxed field representation.
pub fn xae_raw_struct_fields_ok_p(v: Vec<Val>, i: i64, nf: i64, rkind: Symbol) -> bool {
    if (i > nf) {
        true
    } else if al_eq(rkind, sym("raw-i64")) {
        if al_truthy(&(xae_fix64p(al_at(v, i)))) {
            xae_raw_struct_fields_ok_p(v, al_wrap((i + 1)), nf, rkind)
        } else {
            None
        }
    } else if al_eq(rkind, sym("raw-f64")) {
        if f64p(al_at(v, i)) {
            xae_raw_struct_fields_ok_p(v, al_wrap((i + 1)), nf, rkind)
        } else {
            None
        }
    } else {
        true
    }
}

/// Succeeds when a value satisfies at least one member of a closed union, mirroring the compiled union guard.
pub fn xae_union_ok_p(ms: Val, v: Val, smap: Val) -> bool {
    if pairp(ms) {
        al_or(xae_type_ok_p(head(ms), v, smap), || xae_union_ok_p(tail(ms), v, smap))
    } else {
        None
    }
}

/// Collect rendered union member names in O(N) time for `xae-union-name`.
// local
fn xae_union_name_parts(ms: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else {
        xae_union_name_parts(tail(ms), cons(xae_type_expected_name(head(ms)), acc))
    }
}

/// Joins union member names with " | " so a failed union guard can name every accepted alternative.
pub fn xae_union_name(ms: Val, acc: String) -> String {
    let joined = string_join(xae_union_name_parts(ms, None), " | ");
    if (acc == "") {
        joined
    } else if (joined == "") {
        acc
    } else {
        concat(acc, " | ", joined)
    }
}

/// Renders a normalized runtime descriptor as the readable type name used in union type-error diagnostics
/// ("i64 | str", "(? (i64 | str))"), falling back to the descriptor's own spelling for atomic types.
pub fn xae_type_expected_name(pt: Val) -> String {
    if pt.is_none() {
        "any"
    } else if (pt == 0) {
        "any"
    } else if (pt == 1) {
        "i64"
    } else if (pt == "i64raw") {
        "i64"
    } else if al_truthy(&(xae_or_pt_p(pt))) {
        xae_union_name(tail(pt), "")
    } else if al_truthy(&(xae_opt_pt_p(pt))) {
        concat("(? (", xae_type_expected_name(tail(pt)), "))")
    } else if pairp(pt) {
        head(pt).to_string()
    } else if al_truthy(&(xae_t21_vlin_pt_p(pt))) {
        xae_t21_vlin_pt_name(pt)
    } else if al_truthy(&(xae_str_pfx_p(pt, "vecn:"))) {
        concat("(vec _ ", (&pt[5..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), ")")
    } else if al_truthy(&(xae_str_pfx_p(pt, "f64vn:"))) {
        concat("(f64-vec ", (&pt[6..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), ")")
    } else if al_truthy(&(xae_str_pfx_p(pt, "i64vn:"))) {
        concat("(i64-vec ", (&pt[6..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), ")")
    } else if al_truthy(&(xae_str_pfx_p(pt, "f32vn:"))) {
        concat("(f32-vec ", (&pt[6..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), ")")
    } else if al_truthy(&(xae_str_pfx_p(pt, "i32vn:"))) {
        concat("(i32-vec ", (&pt[6..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), ")")
    } else if al_truthy(&(xae_str_pfx_p(pt, "u8vn:"))) {
        concat("(u8-vec ", (&pt[5..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), ")")
    } else if al_truthy(&(xae_str_pfx_p(pt, "opt:"))) {
        concat("(? ", xae_type_expected_name(xae_opt_inner_pt(pt)), ")")
    } else if al_truthy(&(xae_str_pfx_p(pt, "tup:"))) {
        concat("(tuple ", (&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), ")")
    } else if al_truthy(&(xae_str_pfx_p(pt, "sym:"))) {
        concat("'", (&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if al_truthy(&(xae_str_pfx_p(pt, "rec:"))) {
        (&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else if al_truthy(&(xae_str_pfx_p(pt, "dyn:"))) {
        concat("(dyn ", (&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), ")")
    } else if al_truthy(&(xae_t12_lenvar_pt_p(pt))) {
        xae_t12_lenvar_name(pt)
    } else if stringp(pt) {
        pt
    } else {
        "any"
    }
}

/// Evaluates a normalized runtime type guard against a value, matching AOT struct, ADT, tuple, future, optional, and i64 checks.
pub fn xae_type_ok_p(pt: Val, v: Val, smap: Val) -> Val {
    if al_truthy(&(xae_t21_ret_pt_p(pt))) {
        xae_t21_ret_ok_p(pt, v)
    } else if (pt == 0) {
        true
    } else if (pt == "any") {
        true
    } else if (pt == 1) {
        (if numberp(v) { xae_fix61p(v) } else { None })
    } else if (pt == "int") {
        (numberp(v) && (!f64p(v)))
    } else if (pt == "num") {
        (f64p(v) || numberp(v))
    } else if al_truthy(&(xae_or_pt_p(pt))) {
        xae_union_ok_p(tail(pt), v, smap)
    } else if al_truthy(&(xae_opt_pt_p(pt))) {
        (if v.is_none() { true } else { xae_type_ok_p(tail(pt), v, smap) })
    } else if pairp(pt) {
        let st = smap.get(head(pt));
        if ((!st.is_none()) && symbolp(head(st))) {
            let rk = xae_raw_struct_kind(head(st), smap);
            if rk.is_none() {
                if al_truthy(&(xae_plain_vec_p(v))) {
                    ((v.len() == al_wrap((tail(st) + 1))) && al_eq(al_at(v, 0), head(st)))
                } else {
                    None
                }
            } else {
                if al_truthy(&(xae_raw_struct_p(v))) {
                    if al_eq(xae_raw_struct_rkind(v), rk) {
                        {
                            let iv = xae_raw_struct_inner(v);
                            if (iv.len() == al_wrap((tail(st) + 1))) {
                                if al_eq(al_at(iv, 0), head(st)) {
                                    xae_raw_struct_fields_ok_p(iv, 1, tail(st), rk)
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
        } else {
            let dt = smap.get(tail(pt));
            if dt.is_none() {
                true
            } else {
                if al_truthy(&(xae_plain_vec_p(v))) {
                    if (v.len() >= 1) {
                        {
                            let tg = al_at(v, 0);
                            if numberp(tg) {
                                if al_truthy(&(xae_fix61p(tg))) {
                                    ((tg >= head(dt)) && (tg < al_wrap((head(dt) + tail(dt)))))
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
        }
    } else if (pt == "f64") {
        f64p(v)
    } else if (pt == "str") {
        stringp(v)
    } else if (pt == "sym") {
        symbolp(v)
    } else if (pt == "bool") {
        true
    } else if (pt == "list") {
        (v.is_none() || pairp(v))
    } else if (pt == "pair") {
        pairp(v)
    } else if (pt == "fn") {
        (if al_truthy(&(functionp(v))) { (!al_truthy(&(xae_futurep(v)))) } else { None })
    } else if (pt == "future") {
        xae_futurep(v)
    } else if (pt == "vec") {
        xae_vecp(v)
    } else if (pt == "pvec") {
        (if al_truthy(&(xae_plain_vec_p(v))) { pvecp(v) } else { None })
    } else if (pt == "map") {
        xae_mapp(v)
    } else if (pt == "slice") {
        slicep(v)
    } else if (pt == "pid") {
        pidp(v)
    } else if (pt == "i64-vec") {
        i64_vecp(v)
    } else if (pt == "f32-vec") {
        f32_vecp(v)
    } else if (pt == "i32-vec") {
        i32_vecp(v)
    } else if (pt == "u8-vec") {
        u8_vecp(v)
    } else if (pt == "strbuf") {
        strbufp(v)
    } else if (pt == "f64-vec") {
        f64_vecp(v)
    } else if (pt == "i64raw") {
        xae_fix64p(v)
    } else if al_truthy(&(xae_t21_vlin_pt_p(pt))) {
        xae_t21_vlin_kind_ok_p(pt, v)
    } else if al_truthy(&(xae_str_pfx_p(pt, "vecn:"))) {
        let n = xae_parse_uint_loop(pt, 5, pt.len(), 0);
        if (n >= 0) {
            (if al_truthy(&(xae_plain_vec_p(v))) { (v.len() == n) } else { None })
        } else {
            None
        }
    } else if al_truthy(&(xae_str_pfx_p(pt, "f64vn:"))) {
        let n = xae_parse_uint_loop(pt, 6, pt.len(), 0);
        ((n >= 0) && (f64_vecp(v) && (v.len() == n)))
    } else if al_truthy(&(xae_str_pfx_p(pt, "i64vn:"))) {
        let n = xae_parse_uint_loop(pt, 6, pt.len(), 0);
        ((n >= 0) && (i64_vecp(v) && (v.len() == n)))
    } else if al_truthy(&(xae_str_pfx_p(pt, "f32vn:"))) {
        let n = xae_parse_uint_loop(pt, 6, pt.len(), 0);
        ((n >= 0) && (f32_vecp(v) && (v.len() == n)))
    } else if al_truthy(&(xae_str_pfx_p(pt, "i32vn:"))) {
        let n = xae_parse_uint_loop(pt, 6, pt.len(), 0);
        ((n >= 0) && (i32_vecp(v) && (v.len() == n)))
    } else if al_truthy(&(xae_str_pfx_p(pt, "u8vn:"))) {
        let n = xae_parse_uint_loop(pt, 5, pt.len(), 0);
        ((n >= 0) && (u8_vecp(v) && (v.len() == n)))
    } else if al_truthy(&(xae_str_pfx_p(pt, "sym:"))) {
        xae_t12_singleton_ok_p(pt, v)
    } else if al_truthy(&(xae_str_pfx_p(pt, "rec:"))) {
        xae_t15_rec_ok_p(pt, v, smap)
    } else if al_truthy(&(xae_str_pfx_p(pt, "dyn:"))) {
        xae_t18b_dyn_ok_p(pt, v, smap)
    } else if al_truthy(&(xae_t12_lenvar_pt_p(pt))) {
        xae_type_ok_p(xae_t12_lenvar_head(pt), v, smap)
    } else if (stringp(pt) &&
        (pt.len() > 4) &&
        ((&pt[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "tup:")) {
        let tn = xae_parse_uint_loop(pt, 4, pt.len(), 0);
        if (tn >= 1) {
            (if al_truthy(&(xae_plain_vec_p(v))) { (v.len() == tn) } else { None })
        } else {
            None
        }
    } else if (stringp(pt) &&
        (pt.len() > 4) &&
        ((&pt[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "opt:")) {
        if v.is_none() {
            true
        } else {
            let in_s = (&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            if (in_s == "i64") {
                xae_type_ok_p(1, v, smap)
            } else if ((in_s.len() > 7) &&
                ((&in_s[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "struct:")) {
                xae_type_ok_p(xae_struct_pt((&in_s[7..in_s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)), v, smap)
            } else {
                xae_type_ok_p(in_s, v, smap)
            }
        }
    } else {
        true
    }
}

/// Recognizes the Wave-T12 descriptors (singleton symbol literals and length-indexed vectors) whose guard failure
/// names the expected and the actual type, like a union, instead of the bare "Runtime type error".
pub fn xae_t12_named_pt_p(pt: Val) -> bool {
    al_or(xae_str_pfx_p(pt, "sym:"), || xae_t12_lenvar_pt_p(pt))
}

/// Recognizes the Wave-T11 exact-numeric descriptors (int, num and their nullable forms), whose guard failures report
/// "Type error: expected <name>, got <name>" like a union instead of the bare "Runtime type error".
pub fn xae_exact_num_pt_p(pt: Val) -> bool {
    ((pt == "int") || ((pt == "num") || ((pt == "opt:int") || (pt == "opt:num"))))
}

/// Checks all typed call arguments against parameter descriptors, fast-pathing `any` (0) and `i64` (1) inline.
pub fn xae_check_ptypes(pts: Val, vals: Val, smap: Val, cname: Val) -> Val {
    if (pts.is_none() || vals.is_none()) {
        true
    } else {
        let pt = head(pts);
        let v = head(vals);
        if (al_eq(pt, 0) ||
            (al_eq(pt, 1) && al_truthy(&(fixnump(v)))) ||
            al_truthy(&(xae_type_ok_p(pt, v, smap)))) {
            xae_check_ptypes(tail(pts), tail(vals), smap, cname)
        } else if (pt == 1) {
            if (numberp(v) && (!f64p(v))) {
                xae_raise("i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)")
            } else {
                xae_raise(concat("Type error: expected i64, got ", xae_type_name(v)))
            }
        } else if (pt == "i64raw") {
            if (numberp(v) && (!f64p(v))) {
                xae_raise("i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)")
            } else {
                xae_raise(concat("Type error: expected i64, got ", xae_type_name(v)))
            }
        } else if (al_truthy(&(xae_union_pt_p(pt))) ||
            al_truthy(&(xae_exact_num_pt_p(pt))) ||
            al_truthy(&(xae_t12_named_pt_p(pt)))) {
            xae_raise(concat("Type error: expected ", xae_type_expected_name(pt), ", got ", xae_type_name(v)))
        } else {
            xae_raise("Runtime type error")
        }
    }
}

/// Checks a typed lambda's arguments: any failure raises compiled code's newline-free
/// "Type error: lambda parameter <name> failed runtime type check".
pub fn xae_check_lam_ptypes(names: Val, pts: Val, vals: Val, smap: Val) -> Val {
    if (pts.is_none() || vals.is_none() || (!pairp(names))) {
        true
    } else if al_truthy(&(xae_type_ok_p(head(pts), head(vals), smap))) {
        xae_check_lam_ptypes(tail(names), tail(pts), tail(vals), smap)
    } else {
        xae_raise_nonl(concat("Type error: lambda parameter ", head(names).to_string(), " failed runtime type check"))
    }
}

/// Compiled lambdas support at most 8 return values: reject a lambda's `-> (values ...)` return type (after alias expansion)
/// with more slots at load time like the compiler, also in code that never runs (a def's declared type is not limited).
pub fn xae_check_ret_values_arity(typ: Val, smap: Val, tpset: Val) -> Val {
    let x = xae_expand_type(typ, smap, tpset, HashMap::new(), HashMap::new());
    if (al_truthy(&(xae_values_type_p(x))) && (xae_proper_list_len_loop(tail(x), 0) > 8)) {
        xae_raise("values: more than 8 return values not supported")
    } else {
        true
    }
}

/// Recognizes a multi-value lambda return descriptor (mv pt0 pt1 ...), distinct from (struct-name . __dtype:name) pairs.
pub fn xae_mv_pt_p(pt: Val) -> bool {
    (pairp(pt) && (al_eq(head(pt), sym("mv")) && pairp(tail(pt))))
}

/// Recognizes a lambda single `-> T` return descriptor, whose AOT failure wording omits the expected/got detail.
pub fn xae_lam_pt_p(pt: Val) -> bool {
    (pairp(pt) && al_eq(head(pt), xae_lam_ret_tag))
}

/// Validates each slot of a multi-value lambda return, padding missing slots with nil and truncating extras to declared arity.
pub fn xae_check_mv_slots(pts: Val, mvals: Val, idx: i64, smap: Val, acc: Val) -> Val {
    if pts.is_none() {
        reverse(acc)
    } else {
        let v = (if pairp(mvals) { head(mvals) } else { None });
        let rest = (if pairp(mvals) { tail(mvals) } else { None });
        if al_truthy(&(xae_type_ok_p(head(pts), v, smap))) {
            xae_check_mv_slots(tail(pts), rest, al_wrap((idx + 1)), smap, cons(v, acc))
        } else {
            xae_raise_nonl(concat("Type error: lambda return slot ", idx.to_string(), " failed runtime type check"))
        }
    }
}

/// Checks a function's return value against all accumulated tail-chain return-type descriptors, preserving multi-values unless truncated by a return marker.
pub fn xae_check_rets(pend: Val, v: Val, smap: Val, cname: Val) -> Val {
    if pend.is_none() {
        v
    } else {
        let pt = head(pend);
        if al_truthy(&(xae_mv_pt_p(pt))) {
            let mvals = (if al_truthy(&(xae_mvp(v))) { tail(v) } else { vec![v] });
            let trunc = xae_check_mv_slots(tail(pt), mvals, 0, smap, None);
            let nv = (if tail(trunc).is_none() { head(trunc) } else { cons(xae_mv_sentinel, trunc) });
            xae_check_rets(tail(pend), nv, smap, cname)
        } else if al_truthy(&(xae_lam_pt_p(pt))) {
            let sv = xae_single(v);
            if al_truthy(&(xae_type_ok_p(tail(pt), sv, smap))) {
                xae_check_rets(tail(pend), sv, smap, cname)
            } else {
                xae_raise_nonl("Type error: lambda return failed runtime type check")
            }
        } else {
            let sv = xae_single(v);
            if al_truthy(&(xae_type_ok_p(pt, sv, smap))) {
                xae_check_rets(tail(pend), sv, smap, cname)
            } else if ((pt == 1) || (pt == "opt:i64")) {
                if (numberp(sv) && (!f64p(sv))) {
                    xae_raise("i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)")
                } else {
                    xae_raise(concat("Type error: expected i64, got ", xae_type_name(sv)))
                }
            } else if (pt == "i64raw") {
                if (numberp(sv) && (!f64p(sv))) {
                    xae_raise("i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)")
                } else {
                    xae_raise(concat("Type error: expected i64, got ", xae_type_name(sv)))
                }
            } else if (al_truthy(&(xae_union_pt_p(pt))) ||
                al_truthy(&(xae_exact_num_pt_p(pt))) ||
                al_truthy(&(xae_t12_named_pt_p(pt)))) {
                xae_raise(concat("Type error: expected ", xae_type_expected_name(pt), ", got ", xae_type_name(sv)))
            } else {
                xae_raise("Runtime type error")
            }
        }
    }
}

/// Identifies type descriptors (nil, any/0, bool) that impose no runtime representation check.
pub fn xae_pt_trivial_p(pt: Val) -> bool {
    (pt.is_none() || ((pt == 0) || (pt == "bool")))
}

/// Removes existing occurrences of `pt` from a tail frame's pending return-type list for move-to-front dedup.
pub fn xae_pt_remove(pt: Val, xs: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if xs.is_none() {
        reverse(acc)
    } else if (pt == head(xs)) {
        xae_pt_remove(pt, tail(xs), acc)
    } else {
        xae_pt_remove(pt, tail(xs), cons(head(xs), acc))
    }
}

/// Typed return with tail-call preservation using explicit unboxed depth `d` so self-tail loops avoid genv copies,
/// moving each tail return type to the front (deduplicated) to preserve exact inner-to-outer error ordering.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_seq_rt_d(body: Val, lenv: Val, cgenv: Val, rt: Val, cname: Val, d: i64) -> Val {
    let cur = al_at(cgenv, 10);
    if ((!cur.is_none()) && (head(cur) == d)) {
        let ps = tail(cur);
        let g1 = if (pairp(ps) && (al_eq(rt, head(ps)) || (rt == head(ps)))) {
            cgenv
        } else {
            xae_genv_with_chk(cgenv, cons(d, cons(rt, xae_pt_remove(rt, ps, None))))
        };
        if (pairp(body) && tail(body).is_none()) {
            xae_eval_raw_d(head(body), lenv, g1, d)
        } else {
            xae_eval_seq_d(body, lenv, g1, d)
        }
    } else if al_truthy(&(xae_depth_limit_m(d, cgenv))) {
        xae_raise("Maximum recursion depth exceeded")
    } else {
        let nd = al_wrap((d + 1));
        let g1 = xae_genv_with_chk(cgenv, cons(nd, vec![rt]));
        let (res, ng) = if (pairp(body) && tail(body).is_none()) {
    xae_eval_raw_d(head(body), lenv, g1, nd)
} else {
    xae_eval_seq_d(body, lenv, g1, nd)
};
        let pend_pair = al_at(ng, 10);
        let pend = (if (pairp(pend_pair) && (head(pend_pair) == nd)) { tail(pend_pair) } else { vec![rt] });
        let ng1 = (if al_eq(ng, g1) { cgenv } else { xae_genv_with_chk(ng, cur) });
        let res1 = if (pairp(pend) && tail(pend).is_none() && al_eq(head(pend), 1) && al_truthy(&(fixnump(res)))) {
            res
        } else {
            xae_check_rets(pend, res, al_at(ng1, 5), cname)
        };
        (res1, ng1)
    }
}

/// Normalizes a `&rest` binder's annotation to the packed-list runtime descriptor: `0` when unannotated and
/// gradual, else `"list"`. Elements are not checked one by one: a non-rest `(list T)` parameter is guarded
/// the same way in both engines, so checking rest elements here would make `alien-eval` reject gradual
/// programs that compile and run. The annotation is still expanded so an invalid one is rejected.
pub fn xae_norm_rest_ptype(rp: Val, tpset: Val, smap: Val) -> Val {
    if (pairp(rp) && pairp(tail(rp))) {
        let _et = xae_expand_type(head(tail(rp)), smap, tpset, HashMap::new(), HashMap::new());
        "list"
    } else {
        0
    }
}

/// Extracts normalized runtime type descriptors for each parameter in a function signature, mapping a &rest binder's
/// annotation onto the packed-list slot so descriptors stay aligned with the parsed binder names.
pub fn xae_params_ptypes(xs: Val, tpset: Val, smap: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xae_rest_marker_p(head(xs)))) {
        if pairp(tail(xs)) {
            vec![xae_norm_rest_ptype(head(tail(xs)), tpset, smap)]
        } else {
            None
        }
    } else {
        cons(
            if (pairp(head(xs)) && pairp(tail(head(xs)))) {
                xae_norm_type(head(tail(head(xs))), tpset, smap)
            } else {
                0
            },
            xae_params_ptypes(tail(xs), tpset, smap)
        )
    }
}

/// Checks whether every parameter type descriptor is untyped (0) so call-time type checks can be skipped.
pub fn xae_all_trivial_p(pts: Vec<Val>) -> bool {
    xae_list_all_p(
        (|pt| {
            (pt == 0)
        }),
        pts
    )
}

/// Heuristic distinguishing a single typed struct field (f T) from a list of untyped field names.
pub fn xae_field_texpr_p(texpr: Val, tpset: Val, smap: Val) -> Val {
    if al_truthy(&(xae_known_type_sym_p(texpr))) {
        true
    } else if al_truthy(&(xae_sym_bang_p(texpr))) {
        xae_check_bang_type(texpr);
        true
    } else if symbolp(texpr) {
        let low = string_downcase(texpr.to_string());
        (
            (string_find(low, "/", 0) >= 0) ||
            (
                tpset.contains_key(low) ||
                (
                    (!smap.get(texpr).is_none()) ||
                    (
                        (!smap.get(string_to_symbol(low)).is_none()) ||
                        (!((smap.get(string_to_symbol(concat("__typ_decl:", low)))).is_none()))
                    )
                )
            )
        )
    } else if (pairp(texpr) && (xae_proper_list_len_loop(texpr, 0) >= 0) && symbolp(head(texpr))) {
        true
    } else {
        None
    }
}

/// Recognizes nullary builtin/scalar value type names eligible for bare-field auto-promotion,
/// excluding form-head keywords and compound-only type constructors (`?`, `tuple`, `or`, `record`, `dyn`).
pub fn xae_promotable_builtin_p(sp: Val) -> bool {
    if al_truthy(&(xae_atomic_type_sym_p(sp))) {
        {
            let s = string_downcase(sp.to_string());
            ((!(s == "t")) && ((!(s == "nil")) && (!(s == "_"))))
        }
    } else {
        None
    }
}

/// Auto-promotes a bare-symbol field spec whose name is a 0-arity declared type (struct, data, newtype, or
/// type alias), an in-scope value generic type parameter, or a nullary builtin value type to `(<low> <Type>)`,
/// preserving any improper tail verbatim so malformed field lists stay rejected by `xae-validate-fields`.
pub fn xae_rewrite_fields_type_promote(fields: Val, smap: Val, tpset: Val, acc: Val) -> Val {
    if fields.is_none() {
        reverse(acc)
    } else if (!pairp(fields)) {
        xae_rev_onto(acc, fields)
    } else {
        let sp = head(fields);
        let bare = (symbolp(sp) && ((!sp.is_none()) && (!(al_eq(sp, true)))));
        if bare.is_none() {
            xae_rewrite_fields_type_promote(tail(fields), smap, tpset, cons(sp, acc))
        } else {
            let fnm = string_downcase(sp.to_string());
            let ar = xae_lookup_tdecl_arity(fnm, smap);
            let prom = (if (!ar.is_none()) { (ar == 0) } else { (if (tpset.contains_key(fnm) && (fnm.len() > 0) && (!(al_at(fnm, 0) == 33))) { true } else { xae_promotable_builtin_p(sp) }) });
            xae_rewrite_fields_type_promote(tail(fields), smap, tpset, cons((if al_truthy(&(prom)) { vec![string_to_symbol(fnm), sp] } else { sp }), acc))
        }
    }
}

/// Auto-promotes bare-symbol field specs across every ADT variant list in `vs`, preserving improper tails.
pub fn xae_promote_data_variants(vs: Val, smap: Val, tpset: Val, acc: Val) -> Val {
    if vs.is_none() {
        reverse(acc)
    } else if (!pairp(vs)) {
        xae_rev_onto(acc, vs)
    } else if pairp(head(vs)) {
        xae_promote_data_variants(tail(vs), smap, tpset, cons(cons(head(head(vs)), xae_rewrite_fields_type_promote(tail(head(vs)), smap, tpset, None)), acc))
    } else {
        xae_promote_data_variants(tail(vs), smap, tpset, cons(head(vs), acc))
    }
}

/// Normalizes both (struct S (f1 f2)) and (struct S f1 f2) field-list syntaxes into a uniform field list,
/// auto-promoting bare 0-arity declared/builtin/type-param field specs to typed `(name Type)` pairs.
pub fn xae_defstruct_raw_fields(r2: Val, tpset: Val, smap: Val) -> Val {
    let raw = (if (!pairp(r2)) { r2 } else { (if al_truthy(&(xae_t21a_carrier_r2_p(r2))) { xae_t21a_unwrap_carrier_r2(r2) } else { (if (tail(r2).is_none() && (head(r2).is_none() || pairp(head(r2)))) { {
        let f0 = head(r2);
        if f0.is_none() {
            None
        } else if (symbolp(head(f0)) &&
            pairp(tail(f0)) &&
            tail(tail(f0)).is_none() &&
            al_truthy(&(xae_field_texpr_p(head(tail(f0)), tpset, smap)))) {
            vec![f0]
        } else {
            f0
        }
    } } else { r2 }) }) });
    xae_rewrite_fields_type_promote(raw, smap, tpset, None)
}

/// Extracts normalized runtime type descriptors for each declared struct or ADT variant field.
pub fn xae_field_pts(raw_fields: Val, tpset: Val, smap: Val) -> Val {
    if pairp(raw_fields) {
        cons(
            if (pairp(head(raw_fields)) && pairp(tail(head(raw_fields)))) {
                xae_norm_type(head(tail(head(raw_fields))), tpset, smap)
            } else {
                0
            },
            xae_field_pts(tail(raw_fields), tpset, smap)
        )
    } else {
        None
    }
}

/// Detects unboxed all-i64 structs (1..6 fields, non-generic) whose fields accept full 64-bit raw i64s in AOT.
pub fn xae_all_i64_pts_p(pts: Vec<Val>) -> bool {
    xae_list_all_p(
        (|pt| {
            (pt == 1)
        }),
        pts
    )
}

/// Detects unboxed all-f64 structs (1..6 fields, non-generic) matching AOT's xa-raw-f64-struct-p.
pub fn xae_all_f64_pts_p(pts: Vec<Val>) -> bool {
    xae_list_all_p(
        (|pt| {
            (pt == "f64")
        }),
        pts
    )
}

/// Replaces fixnum-i64 descriptors with "i64raw" descriptors for unboxed all-i64 struct constructors and updaters.
pub fn xae_raw_i64_pts(pts: Vec<Val>) -> XaeStrList {
    xae_list_map_acc(
        (|_p| {
            "i64raw"
        }),
        pts,
        None
    )
}

/// Returns nil when all parameter descriptors are trivial so closures omit unnecessary runtime type checks.
pub fn xae_opt_pts(pts: Vec<Val>) -> Vec<Val> {
    if al_truthy(&(xae_all_trivial_p(pts))) {
        None
    } else {
        pts
    }
}

/// Extracts lowercase symbol strings from a generic struct/data tparam list without raising on malformed items.
pub fn xae_collect_sym_strs(xs: Val, acc: XaeStrList) -> XaeStrList {
    if (!pairp(xs)) {
        acc
    } else if (symbolp(head(xs)) && (!head(xs).is_none())) {
        xae_collect_sym_strs(tail(xs), cons(string_downcase(head(xs).to_string()), acc))
    } else {
        xae_collect_sym_strs(tail(xs), acc)
    }
}

/// Keeps only value type-parameter strings (excluding `!e` effect parameters) for the implicit `__all_tparams` scope.
pub fn xae_filter_val_tparams(tps: XaeStrList, acc: XaeStrList) -> XaeStrList {
    if tps.is_none() {
        reverse(acc)
    } else {
        xae_filter_val_tparams(tail(tps), (if al_truthy(&(xae_tparam_is_eff_p(head(tps)))) { acc } else { cons(head(tps), acc) }))
    }
}

/// Records generic struct/data value type-parameter strings in smap under '__all_tparams (matching the compiler's implicit scope).
pub fn xae_smap_add_all_tparams(smap: XaeSymMap, tps: XaeStrList) -> XaeSymMap {
    let vtps = xae_filter_val_tparams(tps, None);
    if vtps.is_none() {
        smap
    } else {
        let cur = al_map_get_or(smap, sym("__all_tparams"), HashMap::new());
        map_put(smap, sym("__all_tparams"), xae_tparam_set(vtps, cur))
    }
}

/// The implicit type-parameter scope of a definition without a generic header: every generic struct and ADT parameter
/// (`__all_tparams`). A name the program also declares as a nullary type (struct, ADT, newtype or alias) keeps its
/// declared meaning outside its own header in type-name positions, as in the compiler (`xa-all-tparams-type-p`), so it
/// stays in scope only as a vector length or record row variable, under its `xae-lr-key`.
pub fn xae_implicit_tpset(smap: XaeSymMap) -> XaeStrSet {
    let all = al_map_get_or(smap, sym("__all_tparams"), HashMap::new());
    xae_implicit_tpset_loop(map_keys(all), smap, all)
}

/// Moves each name of `ks` that `smap` declares as a nullary type from `acc` to its `xae-lr-key`.
pub fn xae_implicit_tpset_loop(ks: Val, smap: XaeSymMap, acc: XaeStrSet) -> XaeStrSet {
    if ks.is_none() {
        acc
    } else if (smap.get(string_to_symbol(concat("__typ_decl:", head(ks)))) == 0) {
        xae_implicit_tpset_loop(tail(ks), smap, map_put(map_del(acc, head(ks)), xae_lr_key(head(ks)), true))
    } else {
        xae_implicit_tpset_loop(tail(ks), smap, acc)
    }
}

/// `tpset` key of an implicit parameter that a declared nullary type shadows in type-name positions
/// (`xae-implicit-tpset`); no type name can spell it, and only the length and row variable checks read it.
pub fn xae_lr_key(nm: String) -> String {
    concat(" lr:", nm)
}

/// True when `nm` is in scope under `tpset` as a vector length or record row variable: a header or implicit
/// parameter, including one a declared nullary type shadows in type-name positions.
pub fn xae_lr_tp_p(tpset: Val, nm: String) -> bool {
    (tpset.contains_key(nm) || tpset.contains_key(xae_lr_key(nm)))
}

/// Builds a lookup set map from a list of keys to erase generic type parameters during normalization.
pub fn xae_tparam_set<K>(tps: Vec<K>, acc: HashMap<K, bool>) -> HashMap<K, bool> {
    if tps.is_none() {
        acc
    } else {
        xae_tparam_set(tail(tps), map_put(acc, head(tps), true))
    }
}

/// Rejects top-level definitions and struct/data-generated bindings that would hijack private stdlib twins or the
/// `__xat_` namespace the monomorphizer reserves for impl helpers and specializations: like the compiler, any name
/// containing `__xat_` is refused (specialization names `<fn>__xat_<type>` included) with its diagnostic.
pub fn xae_chk_reserved_name(nm: Symbol) -> bool {
    let low = string_downcase(nm.to_string());
    if (string_find(low, "__xat_", 0) >= 0) {
        xae_raise(concat("Trait error: forbidden internal compiler name ", low, ": the __xat_ prefix is reserved for trait lowering"))
    } else {
        let __xar_case_k = string_to_symbol(low);
        if __xar_case_k == sym("xa-pvec-ok-p") || __xar_case_k == sym("xa-pvec-len") || __xar_case_k == sym("xa-pvec-ref") || __xar_case_k == sym("xa-std-parse-lisp-try") {
            xae_raise(concat("Reserved internal name: ", nm.to_string()))
        } else {
            true
        }
    }
}

/// Defines typed struct-field accessor (S-f) and functional updater (S-with-f) closures in global scope;
/// `fupds` carries each field's declared refinement invariants, rewritten onto the updater's `__xa_snv` parameter, and
/// `tsc` is the generic struct's type scope those invariants are checked under (`xae-t12-tscope`).
pub fn xae_defstruct_fields_loop(nstr: Val, fields: Val, idx: Val, genv: Val, pts: Val, cpts: Val, rawi64: Val, fupds: Val, tsc: Val) -> Val {
    if fields.is_none() {
        genv
    } else {
        let fstr = head(fields).to_string();
        let accsym = string_to_symbol(concat(nstr, "-", fstr));
        let updsym = string_to_symbol(concat(nstr, "-with-", fstr));
        let _ra = xae_chk_reserved_name(accsym);
        let _ru = xae_chk_reserved_name(updsym);
        let stpt = xae_struct_pt(nstr);
        let g1 = xae_env_define_global(
            accsym,
            xae_make_clo_t(
                vec![sym("v")],
                vec![vec![sym("__xae_b_vec-ref"), sym("v"), idx]],
                None,
                genv,
                accsym.to_string(),
                None,
                None,
                None,
                vec![stpt],
                (if al_truthy(&(rawi64)) { "i64raw" } else { head(pts) })
            ),
            genv
        );
        let g2 = xae_env_define_global(
            updsym,
            xae_make_clo_t(
                vec![sym("__xa_sv"), sym("__xa_snv")],
                vec![vec![sym("__xae_b_vec-set"), sym("__xa_sv"), idx, sym("__xa_snv")]],
                tsc,
                g1,
                updsym.to_string(),
                (if pairp(fupds) { head(fupds) } else { None }),
                None,
                None,
                vec![stpt, head(cpts)],
                None
            ),
            g1
        );
        xae_defstruct_fields_loop(nstr, tail(fields), al_wrap((idx + 1)), g2, tail(pts), tail(cpts), rawi64, (if pairp(fupds) { tail(fupds) } else { None }), tsc)
    }
}

/// Mirrors the compiler's xa-mac-validate-fields with identical messages: every struct/variant field spec is a bare
/// symbol or a 2-element proper (field type) list with a symbol name, and field names are unique case-insensitively.
pub fn xae_validate_fields(fields: Val, pfx: String, ctx: String, seen: XaeStrSet) -> bool {
    if fields.is_none() {
        true
    } else if (!pairp(fields)) {
        xae_raise(concat(pfx, ": malformed field list in ", ctx))
    } else {
        let sp = head(fields);
        if (!(symbolp(sp) || (pairp(sp) && symbolp(head(sp)) && pairp(tail(sp)) && tail(tail(sp)).is_none()))) {
            xae_raise(concat(pfx, ": invalid field specification in ", ctx))
        } else {
            let fnm = string_downcase((if pairp(sp) { head(sp) } else { sp }).to_string());
            if seen.contains_key(fnm) {
                xae_raise(concat(pfx, ": duplicate field name ", fnm, " in ", ctx))
            } else {
                xae_validate_fields(tail(fields), pfx, ctx, map_put(seen, fnm, true))
            }
        }
    }
}

/// Mirrors the compiler's struct header checks: a struct may reuse neither an evaluated data type's name nor an earlier
/// struct's (the `__typ_decl:` prescan entries exist for every declaration, so evaluation-only markers are used).
pub fn xae_chk_struct_redecl(nstr: String, smap: Val) -> bool {
    if (!((smap.get(string_to_symbol(concat("__dtype:", nstr)))).is_none())) {
        xae_raise(concat("Struct error: type ", nstr, " conflicts with existing data type"))
    } else if (!((smap.get(string_to_symbol(concat("__stype:", nstr)))).is_none())) {
        xae_raise(concat("Struct error: duplicate struct type ", nstr))
    } else {
        true
    }
}

/// Evaluates (struct/defstruct ...), registering metadata and binding constructor, predicate, accessors, and updaters.
pub fn xae_eval_defstruct(args: Val, genv: Val) -> Val {
    if (!pairp(args)) {
        xae_raise("defstruct requires struct name")
    } else if al_truthy(&(xae_t21a_carrier_args_p(args))) {
        xae_t21a_eval_newtype(args, genv)
    } else {
        let hinfo = xae_parse_type_hdr(head(args), "Struct error");
        let nstr = al_at(hinfo, 0);
        let _dchk = xae_chk_struct_redecl(nstr, xae_genv_structs(genv));
        let _pchk = if al_truthy(&(xae_proper_list_p(args))) {
            true
        } else {
            xae_raise("Struct error: malformed struct form")
        };
        let ntparams = al_at(hinfo, 1);
        let tparams = al_at(hinfo, 2);
        let tpset = xae_tparam_set(tparams, HashMap::new());
        let sname = string_to_symbol(nstr);
        let smap = xae_genv_structs(genv);
        let smap0 = xae_smap_add_all_tparams(map_put(map_put(smap, string_to_symbol(concat("__typ_decl:", nstr)), ntparams), string_to_symbol(concat("__typ_params:", nstr)), tparams), tparams);
        let r2 = tail(args);
        let raw_fields = xae_defstruct_raw_fields(r2, tpset, smap0);
        let _fchk = xae_validate_fields(raw_fields, "Struct error", nstr, HashMap::new());
        let fields = xae_strip_param_types(raw_fields, "defstruct", smap0, tpset);
        let nf = xae_proper_list_len_loop(fields, 0);
        let pts = xae_field_pts(raw_fields, tpset, smap0);
        let freqs = xae_t12_field_reqs(raw_fields, fields, smap0, tpset);
        let fupds = xae_t12_field_upd_reqs(raw_fields, smap0, tpset);
        let rawi64 = if (ntparams == 0) {
            (if (nf >= 1) { (if (nf <= 6) { xae_all_i64_pts_p(pts) } else { None }) } else { None })
        } else {
            None
        };
        let rawf64 = if (ntparams == 0) {
            (if (nf >= 1) { (if (nf <= 6) { xae_all_f64_pts_p(pts) } else { None }) } else { None })
        } else {
            None
        };
        let cpts = (if al_truthy(&(rawi64)) { xae_raw_i64_pts(pts) } else { pts });
        let tag = string_to_symbol(concat("__struct_", nstr));
        let raw_kind = (if al_truthy(&(rawi64)) { sym("raw-i64") } else { (if al_truthy(&(rawf64)) { sym("raw-f64") } else { None }) });
        let mp = xae_split_mod_prefix(nstr);
        let mksym = string_to_symbol(concat(head(mp), "make-", tail(mp)));
        let predsym = string_to_symbol(concat(nstr, "-p"));
        let _rm = xae_chk_reserved_name(mksym);
        let _rp = xae_chk_reserved_name(predsym);
        let smap1a = map_put(map_put(map_put(smap0, sname, cons(tag, nf)), string_to_symbol(concat("__raw_tag:", tag.to_string())), raw_kind), string_to_symbol(concat("__stype:", nstr)), true);
        let smap1 = if (ntparams == 0) {
            smap1a
        } else {
            xae_evar_register(
                map_put(smap1a, string_to_symbol(concat("__gslots:", nstr)), vec![sym("struct"), xae_gslot_descs(raw_fields, tparams, None)]),
                nstr,
                tparams,
                xae_field_types(raw_fields, None)
            )
        };
        let g1 = {
            let g0 = xae_genv_with_structs(genv, smap1);
            if raw_kind.is_none() {
                g0
            } else {
                map_put(g0, 17, None)
            }
        };
        let g2 = xae_env_define_global(
            mksym,
            if raw_kind.is_none() {
                xae_make_clo_t(
                    fields,
                    vec![cons(sym("__xae_b_vec"), cons(vec![sym("quote"), tag], fields))],
                    xae_t12_tscope(tpset),
                    g1,
                    mksym.to_string(),
                    freqs,
                    None,
                    None,
                    xae_opt_pts(cpts),
                    None
                )
            } else {
                xae_make_raw_ctor(fields, tag, raw_kind, xae_opt_pts(cpts), g1, mksym.to_string(), freqs)
            },
            g1
        );
        let g3 = xae_env_define_global(
            predsym,
            xae_make_clo(
                vec![sym("v")],
                vec![
                    (if al_eq(raw_kind, sym("raw-f64")) { vec![sym("__xae_b_raw-f64-struct-p"), sym("v"), nf, vec![sym("quote"), tag]] } else { (if al_eq(raw_kind, sym("raw-i64")) { vec![sym("__xae_b_raw-i64-struct-p"), sym("v"), nf, vec![sym("quote"), tag]] } else { vec![
                        sym("and"),
                        vec![sym("__xae_b_plain-vec-p"), sym("v")],
                        vec![
                            sym("and"),
                            vec![sym("__xae_b_fx="), vec![sym("__xae_b_vec-len"), sym("v")], al_wrap((nf + 1))],
                            vec![sym("__xae_b_eq"), vec![sym("__xae_b_vec-ref"), sym("v"), 0], vec![sym("quote"), tag]]
                        ]
                    ] }) })
                ],
                None,
                g2,
                predsym.to_string()
            ),
            g2
        );
        let g4 = xae_defstruct_fields_loop(nstr, fields, 1, g3, pts, cpts, rawi64, fupds, xae_t12_tscope(tpset));
        (sname, g4)
    }
}

/// Index of a string in a list of strings, or -1.
pub fn xae_str_index(s: String, xs: Val, i: i64) -> i64 {
    if (!pairp(xs)) {
        -1
    } else if (head(xs) == s) {
        i
    } else {
        xae_str_index(s, tail(xs), al_wrap((i + 1)))
    }
}

/// Slot descriptor of one generic struct/variant field for parameterized-impl element checks: the header index k of a
/// bare type parameter; (list . d) / (vec . d) / (pvec . d) / (map . d) for an element (map: value) of descriptor d;
/// (opt . d) for `(? T)`; (pair d1 . d2); (tup d ...); or -1 for a field no constraint reaches. A `(fn ...)` field
/// holds no inspectable element, so it is deliberately -1 (as are unions and nested user types).
pub fn xae_gslot_desc(texpr: Val, tparams: Val) -> Val {
    if (symbolp(texpr) && (!texpr.is_none())) {
        xae_str_index(string_downcase(texpr.to_string()), tparams, 0)
    } else if (pairp(texpr) &&
        al_truthy(&(xae_proper_list_p(texpr))) &&
        symbolp(head(texpr)) &&
        (!head(texpr).is_none())) {
        let h = xae_unbang_type_str(head(texpr));
        let as_ = tail(texpr);
        if (((h == "list") || (h == "vec") || (h == "pvec")) && pairp(as_)) {
            xae_gslot_wrap(string_to_symbol(h), xae_gslot_desc(head(as_), tparams))
        } else if ((h == "map") && pairp(as_) && pairp(tail(as_))) {
            xae_gslot_wrap(sym("map"), xae_gslot_desc(head(tail(as_)), tparams))
        } else if ((h == "?") && pairp(as_)) {
            xae_gslot_wrap(sym("opt"), xae_gslot_desc(head(as_), tparams))
        } else if ((h == "pair") && pairp(as_) && pairp(tail(as_))) {
            let d1 = xae_gslot_desc(head(as_), tparams);
            let d2 = xae_gslot_desc(head(tail(as_)), tparams);
            if ((d1 == -1) && (d2 == -1)) {
                -1
            } else {
                cons(sym("pair"), cons(d1, d2))
            }
        } else if (h == "tuple") {
            let ds = xae_gslot_descs_of(as_, tparams, None);
            if al_truthy(&(xae_list_all_p(
                (|d| {
                    (d == -1)
                }),
                ds
            ))) {
                -1
            } else {
                cons(sym("tup"), ds)
            }
        } else {
            -1
        }
    } else {
        -1
    }
}

/// Wraps an element descriptor in a container descriptor, or -1 when the element is unconstrained.
pub fn xae_gslot_wrap(kind: Symbol, d: Val) -> Val {
    if (d == -1) {
        -1
    } else {
        cons(kind, d)
    }
}

/// Descriptors of a list of type expressions.
pub fn xae_gslot_descs_of(ts: Val, tparams: Val, acc: Val) -> Val {
    if (!pairp(ts)) {
        reverse(acc)
    } else {
        xae_gslot_descs_of(tail(ts), tparams, cons(xae_gslot_desc(head(ts), tparams), acc))
    }
}

/// Slot descriptors of every declared field in order (an untyped field gets -1).
pub fn xae_gslot_descs(fields: Val, tparams: Val, acc: Val) -> Val {
    if (!pairp(fields)) {
        reverse(acc)
    } else {
        xae_gslot_descs(tail(fields), tparams, cons(
            if (pairp(head(fields)) && pairp(tail(head(fields)))) {
                xae_gslot_desc(head(tail(head(fields))), tparams)
            } else {
                -1
            },
            acc
        ))
    }
}

/// Per-variant slot descriptors of a generic data declaration, in variant (tag) order.
pub fn xae_gslot_variants(vs: Val, tparams: Val, acc: Val) -> Val {
    if (!pairp(vs)) {
        reverse(acc)
    } else {
        xae_gslot_variants(tail(vs), tparams, cons((if pairp(head(vs)) { xae_gslot_descs(tail(head(vs)), tparams, None) } else { None }), acc))
    }
}

/// Computes the polynomial rolling hash over an ADT type name matching the compiler's variant tag base.
pub fn xae_data_hash_loop(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xae_data_hash_loop(s, al_wrap((i + 1)), n, al_mod(((acc * 31) + al_at(s, i)), 100000))
    }
}

/// Allocates an ADT base tag exactly like the compiler's xa-data-alloc-base-loop: the slot 1000 + 64 * hash, linearly
/// probing to the next slot when an earlier data type owns it, so colliding names evaluate with the compiled tags.
pub fn xae_data_alloc_base_loop(h: Val, cnt: Val, smap: Val) -> Val {
    if (cnt >= 100000) {
        xae_raise("Data error: exhausted ADT tag space")
    } else {
        let base = (1000 + (h * 64));
        if (smap.get(string_to_symbol(concat("__data_base:", base.to_string())))).is_none() {
            base
        } else {
            xae_data_alloc_base_loop(al_mod((h + 1), 100000), al_wrap((cnt + 1)), smap)
        }
    }
}

/// Derives an ADT's deterministic integer base tag (1000 + hash*64, reserving a 64-tag slot per type) in declaration
/// order against the data types already evaluated in `smap`.
pub fn xae_data_base_tag(tlow: Val, smap: Val) -> Val {
    xae_data_alloc_base_loop(xae_data_hash_loop(tlow, 0, tlow.len(), 7), 0, smap)
}

/// Defines variant-checked field accessor closures (V-f) for one ADT variant in global scope.
pub fn xae_data_fields_loop(vlow: Val, fields: Val, idx: Val, nf: Val, vtag: Val, genv: Val, pts: Val, tpt: Val) -> Val {
    if fields.is_none() {
        genv
    } else {
        let fstr = string_downcase(head(fields).to_string());
        let accsym = string_to_symbol(concat(vlow, "-", fstr));
        let _ra = xae_chk_reserved_name(accsym);
        let chk = vec![
            sym("and"),
            vec![sym("__xae_b_vecp"), sym("v")],
            vec![
                sym("and"),
                vec![sym("__xae_b_fx="), vec![sym("__xae_b_vec-len"), sym("v")], al_wrap((nf + 1))],
                vec![sym("__xae_b_eq"), vec![sym("__xae_b_vec-ref"), sym("v"), 0], vtag]
            ]
        ];
        let body = vec![
            sym("if"),
            chk,
            vec![sym("__xae_b_vec-ref"), sym("v"), idx],
            vec![sym("__xa_b_error"), concat("ADT accessor tag mismatch: ", vlow, "-", fstr)]
        ];
        let g1 = xae_env_define_global(
            accsym,
            xae_make_clo_t(
                vec![sym("v")],
                vec![body],
                None,
                genv,
                accsym.to_string(),
                None,
                None,
                None,
                vec![tpt],
                head(pts)
            ),
            genv
        );
        xae_data_fields_loop(vlow, tail(fields), al_wrap((idx + 1)), nf, vtag, g1, tail(pts), tpt)
    }
}

/// Mirrors the compiler's per-variant `data` checks in declaration order (malformed variant list, 64-variant cap, variant
/// spec shape, reserved nil/t/_ names, field specs) with identical messages, before duplicate-variant checks.
pub fn xae_data_precheck_loop(tstr: String, variants: Val, k: i64) -> bool {
    if variants.is_none() {
        true
    } else if (!pairp(variants)) {
        xae_raise(concat("Data error: malformed data declaration in ", tstr))
    } else if (k >= 64) {
        xae_raise(concat("Data error: too many variants (max 64) in ", tstr))
    } else {
        let v = head(variants);
        if (!(symbolp(v) || (pairp(v) && al_truthy(&(xae_proper_list_p(v))) && symbolp(head(v))))) {
            xae_raise(concat("Data error: invalid variant spec in ", tstr))
        } else {
            let vlow = string_downcase((if symbolp(v) { v } else { head(v) }).to_string());
            if ((vlow == "nil") || (vlow == "t") || (vlow == "_") || (vlow == "record") || (vlow == ":")) {
                xae_raise(concat("Data error: reserved variant name ", vlow))
            } else {
                xae_validate_fields((if pairp(v) { tail(v) } else { None }), "Data error", concat(tstr, "/", vlow), HashMap::new());
                xae_data_precheck_loop(tstr, tail(variants), al_wrap((k + 1)))
            }
        }
    }
}

/// Validates ADT variant declarations up front (max 64 variants, unique names, valid field types) before mutating genv.
pub fn xae_data_validate_loop(tstr: Val, variants: Val, k: Val, smap: Val, seen: Val, acc: Val, tpset: Val) -> Val {
    if variants.is_none() {
        reverse(acc)
    } else if (!pairp(variants)) {
        xae_raise("data: malformed variant list")
    } else if (k >= 64) {
        xae_raise(concat("Data error: too many variants (max 64) in ", tstr))
    } else {
        let v = head(variants);
        if (!(symbolp(v) || (pairp(v) && symbolp(head(v))))) {
            xae_raise(concat("data: malformed variant ", xae_format_sexp(v)))
        } else {
            let vsym_raw = (if symbolp(v) { v } else { head(v) });
            let vlow = string_downcase(vsym_raw.to_string());
            let vsym = string_to_symbol(vlow);
            if (seen.contains_key(vlow) ||
                (!((smap.get(string_to_symbol(concat("__dvar:", vlow)))).is_none()))) {
                xae_raise(concat("Data error: duplicate variant name ", vlow))
            } else {
                let raw_fields = (if pairp(v) { tail(v) } else { None });
                let fields = xae_strip_param_types(raw_fields, "data", smap, tpset);
                xae_data_validate_loop(tstr, tail(variants), al_wrap((k + 1)), smap, map_put(seen, vlow, true), cons(
                    vec![
                        vsym,
                        fields,
                        xae_field_pts(raw_fields, tpset, smap),
                        xae_t12_field_reqs(raw_fields, fields, smap, tpset)
                    ],
                    acc
                ), tpset)
            }
        }
    }
}

/// Registers each validated ADT variant tag and defines its constructor, variant predicate, and field accessors; `tsc`
/// is the generic ADT's type scope its constructors check field invariants under (`xae-t12-tscope`).
pub fn xae_data_commit_loop(vspecs: Val, base_tag: Val, k: Val, genv: Val, arities_rev: Val, tpt: Val, tsc: Val) -> Val {
    if vspecs.is_none() {
        (reverse(arities_rev), genv)
    } else {
        let spec = head(vspecs);
        let vsym_raw = al_at(spec, 0);
        let vlow = string_downcase(vsym_raw.to_string());
        let vsym = string_to_symbol(vlow);
        let fields = al_at(spec, 1);
        let fpts = al_at(spec, 2);
        let nf = xae_proper_list_len_loop(fields, 0);
        let vtag = (base_tag + k);
        let vpredsym = string_to_symbol(concat(vlow, "-p"));
        let _rv = xae_chk_reserved_name(vsym);
        let _rp = xae_chk_reserved_name(vpredsym);
        let g1 = xae_genv_with_structs(
            genv,
            map_put(map_put(xae_genv_structs(genv), string_to_symbol(concat("__dvar:", vlow)), cons(vtag, nf)), string_to_symbol(concat("__dvar_dt:", vlow)), head(tpt))
        );
        let ctor_body = (if (nf == 0) { vec![vtag] } else { cons(sym("__xae_b_vec"), cons(vtag, fields)) });
        let g2 = xae_env_define_global(
            vsym,
            xae_make_clo_t(
                fields,
                vec![ctor_body],
                tsc,
                g1,
                vlow,
                al_at(spec, 3),
                None,
                None,
                xae_opt_pts(fpts),
                None
            ),
            g1
        );
        let g3 = xae_env_define_global(
            vpredsym,
            xae_make_clo(
                vec![sym("v")],
                vec![
                    vec![
                        sym("and"),
                        vec![sym("__xae_b_vecp"), sym("v")],
                        vec![
                            sym("and"),
                            vec![sym("__xae_b_fx="), vec![sym("__xae_b_vec-len"), sym("v")], al_wrap((nf + 1))],
                            vec![sym("__xae_b_eq"), vec![sym("__xae_b_vec-ref"), sym("v"), 0], vtag]
                        ]
                    ]
                ],
                None,
                g2,
                vpredsym.to_string()
            ),
            g2
        );
        let g4 = xae_data_fields_loop(vlow, fields, 1, nf, vtag, g3, fpts, tpt);
        xae_data_commit_loop(tail(vspecs), base_tag, al_wrap((k + 1)), g4, cons(nf, arities_rev), tpt, tsc)
    }
}

/// Evaluates (data ...), rejecting a duplicate type, allocating its tag base as the compiler does, and defining the type
/// predicate plus all variants.
pub fn xae_eval_data(args: Val, genv: Val) -> Val {
    if (!pairp(args)) {
        xae_raise("data requires type name")
    } else {
        let hinfo = xae_parse_type_hdr(head(args), "Data error");
        let tlow = al_at(hinfo, 0);
        let ntparams = al_at(hinfo, 1);
        let tname = string_to_symbol(tlow);
        let smap = xae_genv_structs(genv);
        let base_tag = xae_data_base_tag(tlow, smap);
        let bkey = string_to_symbol(concat("__data_base:", base_tag.to_string()));
        let bhit = smap.get(string_to_symbol(concat("__dtype:", tlow)));
        if (!bhit.is_none()) {
            xae_raise(concat("Data error: duplicate data type ", tlow))
        } else {
            let _sclash = if (smap.get(string_to_symbol(concat("__stype:", tlow)))).is_none() {
                true
            } else {
                xae_raise(concat("Data error: type ", tlow, " conflicts with existing struct type"))
            };
            let tpredsym = string_to_symbol(concat(tlow, "-p"));
            let _rtp = xae_chk_reserved_name(tpredsym);
            let smap0 = xae_smap_add_all_tparams(map_put(map_put(smap, string_to_symbol(concat("__typ_decl:", tlow)), ntparams), string_to_symbol(concat("__typ_params:", tlow)), al_at(hinfo, 2)), al_at(hinfo, 2));
            let tpset = xae_tparam_set(al_at(hinfo, 2), HashMap::new());
            let _vchk = xae_data_precheck_loop(tlow, tail(args), 0);
            let pvars = xae_promote_data_variants(tail(args), smap0, tpset, None);
            let vspecs = xae_data_validate_loop(tlow, pvars, 0, smap0, HashMap::new(), None, tpset);
            let smapd = map_put(map_put(smap0, bkey, tlow), string_to_symbol(concat("__dtype:", tlow)), cons(base_tag, xae_proper_list_len_loop(vspecs, 0)));
            let g1 = xae_genv_with_structs(
                genv,
                if (ntparams == 0) {
                    smapd
                } else {
                    xae_evar_register(
                        map_put(smapd, string_to_symbol(concat("__gslots:", tlow)), vec![sym("data"), xae_gslot_variants(pvars, al_at(hinfo, 2), None)]),
                        tlow,
                        al_at(hinfo, 2),
                        xae_variant_field_types(pvars, None)
                    )
                }
            );
            let (arities, g2) = xae_data_commit_loop(vspecs, base_tag, 0, g1, None, xae_struct_pt(tlow), xae_t12_tscope(xae_tparam_set(al_at(hinfo, 2), HashMap::new())));
            let nv = xae_proper_list_len_loop(arities, 0);
            let g3 = if (nv == 0) {
                xae_env_define_global(
                    tpredsym,
                    xae_make_clo(vec![sym("v")], vec![None], None, g2, tpredsym.to_string()),
                    g2
                )
            } else {
                xae_env_define_global(
                    tpredsym,
                    xae_make_clo(
                        vec![sym("v")],
                        vec![
                            vec![
                                sym("and"),
                                vec![sym("__xae_b_vecp"), sym("v")],
                                vec![
                                    sym("and"),
                                    vec![sym("__xae_b_fx>="), vec![sym("__xae_b_vec-len"), sym("v")], 1],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("tg"), vec![sym("__xae_b_vec-ref"), sym("v"), 0]]],
                                        vec![
                                            sym("and"),
                                            vec![sym("__xae_b_numberp"), sym("tg")],
                                            vec![
                                                sym("and"),
                                                vec![sym("__xae_b_>="), sym("tg"), base_tag],
                                                vec![sym("__xae_b_<"), sym("tg"), al_wrap((base_tag + nv))]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        None,
                        g2,
                        tpredsym.to_string()
                    ),
                    g2
                )
            };
            (tname, g3)
        }
    }
}

/// Evaluates a (type Alias Target) or (type (Alias T ...) Target) declaration as a no-op returning nil after validation.
pub fn xae_eval_type(args: Val, genv: Val) -> Val {
    if (!(xae_proper_list_len_loop(args, 0) == 2)) {
        xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))")
    } else {
        let hinfo = xae_parse_type_alias_hdr(head(args));
        let aname = al_at(hinfo, 0);
        let ntparams = al_at(hinfo, 1);
        let tparams = al_at(hinfo, 2);
        let rhs = head(tail(args));
        let smap = xae_genv_structs(genv);
        let prev = xae_lookup_alias(aname, smap);
        let decl = xae_lookup_tdecl_arity(aname, smap);
        if ((!prev.is_none()) && (al_at(prev, 0) == tparams) && (al_at(prev, 1) == rhs)) {
            (None, genv)
        } else if (!prev.is_none()) {
            xae_raise(concat("Type error: duplicate type alias ", aname))
        } else if (!decl.is_none()) {
            xae_raise(concat("Type error: duplicate type definition ", aname))
        } else {
            let smap1 = map_put(map_put(map_put(map_put(smap, sym("__xae_has_alias"), true), string_to_symbol(concat("__typ_decl:", aname)), ntparams), string_to_symbol(concat("__typ_params:", aname)), tparams), string_to_symbol(concat("__typ_alias:", aname)), vec![tparams, rhs]);
            let _cyc = xae_alias_check_dfs(aname, HashMap::new(), HashMap::new(), smap1);
            let _val = xae_validate_and_expand_ret_type(rhs, smap1, xae_tparam_set(tparams, HashMap::new()), xae_tparam_set(tparams, HashMap::new()));
            (None, xae_genv_with_structs(genv, smap1))
        }
    }
}

/// Substitutes type variables in `submap` and reduces concrete associated-type projections `(Assoc T ...)`.
pub fn xae_t15_subst_and_proj(texpr: Val, submap: Val, ctx: Val, depth: i64) -> Val {
    if (depth > 16) {
        texpr
    } else if (symbolp(texpr) && (!texpr.is_none())) {
        let low = string_downcase(texpr.to_string());
        if submap.contains_key(low) {
            submap.get(low)
        } else {
            texpr
        }
    } else if (pairp(texpr) &&
        al_truthy(&(xae_proper_list_p(texpr))) &&
        symbolp(head(texpr)) &&
        (!head(texpr).is_none())) {
        let h = string_downcase(head(texpr).to_string());
        if (h == "quote") {
            texpr
        } else if al_truthy(&(xae_t15_record_head_p(h))) {
            cons(head(texpr), xae_t15_subst_proj_rec_args(tail(texpr), submap, ctx, depth, None))
        } else if (!((xae_t15_lookup_assoc(h, al_at(ctx, 0))).is_none())) {
            let sargs = xae_t15_subst_proj_list(tail(texpr), submap, ctx, depth, None);
            let res = xae_t15_eval_assoc_proj(h, sargs, ctx);
            if res.is_none() {
                cons(head(texpr), sargs)
            } else {
                xae_t15_subst_and_proj(res, HashMap::new(), ctx, al_wrap((depth + 1)))
            }
        } else {
            cons(head(texpr), xae_t15_subst_proj_list(tail(texpr), submap, ctx, depth, None))
        }
    } else if pairp(texpr) {
        cons(
            xae_t15_subst_and_proj(head(texpr), submap, ctx, depth),
            xae_t15_subst_and_proj(tail(texpr), submap, ctx, depth)
        )
    } else {
        texpr
    }
}

/// Applies `xae-t15-subst-and-proj` element-wise over a list of type expressions.
pub fn xae_t15_subst_proj_list(xs: Val, submap: Val, ctx: Val, depth: i64, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        xae_t15_subst_proj_list(tail(xs), submap, ctx, depth, cons(xae_t15_subst_and_proj(head(xs), submap, ctx, depth), acc))
    }
}

/// Applies `xae-t15-subst-and-proj` to field types of `(record ...)` / `(!record ...)` while keeping keys and `&open`.
// local
fn xae_t15_subst_proj_rec_args(args: Val, submap: Val, ctx: Val, depth: i64, acc: Val) -> Val {
    if (!pairp(args)) {
        reverse(acc)
    } else {
        let a = head(args);
        if (pairp(a) &&
            al_truthy(&(xae_proper_list_p(a))) &&
            symbolp(head(a)) &&
            (!head(a).is_none()) &&
            al_truthy(&(xae_t15_kw_sym_p(string_downcase(head(a).to_string()))))) {
            let n = xae_proper_list_len_loop(a, 0);
            if (n == 2) {
                xae_t15_subst_proj_rec_args(tail(args), submap, ctx, depth, cons(vec![head(a), xae_t15_subst_and_proj(head(tail(a)), submap, ctx, depth)], acc))
            } else if ((n == 3) && symbolp(head(tail(a))) && (string_downcase(head(tail(a)).to_string()) == ":opt")) {
                xae_t15_subst_proj_rec_args(tail(args), submap, ctx, depth, cons(vec![head(a), head(tail(a)), xae_t15_subst_and_proj(nth(2, a), submap, ctx, depth)], acc))
            } else {
                xae_t15_subst_proj_rec_args(tail(args), submap, ctx, depth, cons(a, acc))
            }
        } else {
            xae_t15_subst_proj_rec_args(tail(args), submap, ctx, depth, cons(a, acc))
        }
    }
}

/// Raw surface type of a quoted datum, matching the native monomorphizer (`xa-tr-quote-ty`).
// local
fn xae_t15_quote_raw_ty(args: Val) -> Val {
    if (!pairp(args)) {
        None
    } else {
        let q = head(args);
        if q.is_none() {
            None
        } else if al_eq(q, true) {
            sym("bool")
        } else if stringp(q) {
            sym("str")
        } else if f64p(q) {
            sym("f64")
        } else if numberp(q) {
            if al_truthy(&(xae_fix61p(q))) {
                sym("i64")
            } else {
                None
            }
        } else if symbolp(q) {
            sym("sym")
        } else {
            None
        }
    }
}

/// The shared non-nil raw type of every element in `args`, or nil when empty, any element is untyped, or two disagree.
// local
fn xae_t15_uniform_raw_ty(args: Val, env: Val, ctx: Val, first: Val) -> Val {
    if (!pairp(args)) {
        first
    } else {
        let ty = xae_t15_infer_raw_ty(head(args), env, ctx);
        if ty.is_none() {
            None
        } else if first.is_none() {
            xae_t15_uniform_raw_ty(tail(args), env, ctx, ty)
        } else if (xae_t15_ty_norm_str(ty) == xae_t15_ty_norm_str(first)) {
            xae_t15_uniform_raw_ty(tail(args), env, ctx, first)
        } else {
            None
        }
    }
}

/// True when every argument in a non-empty list infers the scalar raw type `want`.
// local
fn xae_t15_all_raw_ty_p(args: Val, env: Val, ctx: Val, want: String) -> bool {
    if (!pairp(args)) {
        true
    } else {
        let ty = xae_t15_infer_raw_ty(head(args), env, ctx);
        if ((!ty.is_none()) && (xae_t15_ty_norm_str(ty) == want)) {
            xae_t15_all_raw_ty_p(tail(args), env, ctx, want)
        } else {
            None
        }
    }
}

/// Extends raw-type `env` across `let`/`let*`/`par-let` bindings for expression type inference.
// local
fn xae_t15_infer_let_env(bnds: Val, outer: Val, cur: Val, is_star: bool, ctx: Val) -> Val {
    if (!pairp(bnds)) {
        cur
    } else {
        let b = head(bnds);
        let rhs_env = (if al_truthy(&(is_star)) { cur } else { outer });
        if (!(pairp(b) && pairp(tail(b)))) {
            xae_t15_infer_let_env(tail(bnds), outer, cur, is_star, ctx)
        } else {
            let lhs = head(b);
            let rhs = head(tail(b));
            if (pairp(lhs) && symbolp(head(lhs)) && pairp(tail(lhs))) {
                xae_t15_infer_let_env(tail(bnds), outer, map_put(cur, string_downcase(head(lhs).to_string()), head(tail(lhs))), is_star, ctx)
            } else {
                let vn = (if (symbolp(lhs) && (!lhs.is_none())) { string_downcase(lhs.to_string()) } else { "" });
                xae_t15_infer_let_env(tail(bnds), outer, (if (vn == "") { cur } else { map_put(cur, vn, xae_t15_infer_raw_ty(rhs, rhs_env, ctx)) }), is_star, ctx)
            }
        }
    }
}

/// Infers the raw surface type of the last expression in a non-empty sequence.
// local
fn xae_t15_infer_seq_raw_ty(es: Val, env: Val, ctx: Val) -> Val {
    if (!pairp(es)) {
        None
    } else if tail(es).is_none() {
        xae_t15_infer_raw_ty(head(es), env, ctx)
    } else {
        xae_t15_infer_seq_raw_ty(tail(es), env, ctx)
    }
}

/// Extracts raw field types from an ADT variant's `(field Type)` specs for pattern type binding.
// local
fn xae_t15_data_vftys(fs: Val, acc: Val) -> Val {
    if (!pairp(fs)) {
        reverse(acc)
    } else {
        let fld = head(fs);
        xae_t15_data_vftys(tail(fs), cons((if (pairp(fld) && pairp(tail(fld))) { head(tail(fld)) } else { None }), acc))
    }
}

/// Registers ADT variant constructors and field types from plain or generic `(data ...)` forms into `smap`.
pub fn xae_t15_reg_data_form(f: Val, smap: Val) -> Val {
    if (!pairp(tail(f))) {
        smap
    } else {
        let hdr = head(tail(f));
        if (symbolp(hdr) && (!hdr.is_none())) {
            xae_t15_reg_data_vs(tail(tail(f)), string_downcase(hdr.to_string()), None, smap)
        } else if (pairp(hdr) && symbolp(head(hdr)) && (!head(hdr).is_none())) {
            let hi = xae_parse_type_hdr(hdr, "Data error");
            xae_t15_reg_data_vs(tail(tail(f)), al_at(hi, 0), al_at(hi, 2), smap)
        } else {
            smap
        }
    }
}

/// Registers each variant of an ADT (plain or generic with type params `tps`) into `smap`.
// local
fn xae_t15_reg_data_vs(vs: Val, dn: String, tps: Val, smap: Val) -> Val {
    if (!pairp(vs)) {
        smap
    } else {
        let v = head(vs);
        let vsym = (if (pairp(v) && symbolp(head(v)) && (!head(v).is_none())) { head(v) } else { (if (symbolp(v) && (!v.is_none())) { v } else { None }) });
        let sm2 = if vsym.is_none() {
            smap
        } else {
            {
                let vn = string_downcase(vsym.to_string());
                let ftys = if pairp(v) {
                    xae_t15_data_vftys(xae_rewrite_fields_type_promote(tail(v), smap, xae_tparam_set(tps, HashMap::new()), None), None)
                } else {
                    None
                };
                if tps.is_none() {
                    map_put(map_put(smap, string_to_symbol(concat("__t15_ctor:", vn)), string_to_symbol(dn)), string_to_symbol(concat("__t15_vftys:", vn)), ftys)
                } else {
                    map_put(smap, string_to_symbol(concat("__t15_gvftys:", vn)), vec![dn, tps, ftys])
                }
            }
        };
        xae_t15_reg_data_vs(tail(vs), dn, tps, sm2)
    }
}

/// Unwraps an option surface type `(? T)` (expanding non-generic aliases up to 8 hops) to `T`, else nil.
pub fn xae_t15_unwrap_opt_ty(ty: Val, smap: Val, d: i64) -> Val {
    if (ty.is_none() || (d > 8)) {
        None
    } else if (symbolp(ty) && (!ty.is_none())) {
        let a = xae_lookup_alias(string_downcase(ty.to_string()), smap);
        if (vecp(a) && (!(pairp(al_at(a, 0))))) {
            xae_t15_unwrap_opt_ty(al_at(a, 1), smap, al_wrap((d + 1)))
        } else {
            None
        }
    } else if (pairp(ty) &&
        al_truthy(&(xae_proper_list_p(ty))) &&
        symbolp(head(ty)) &&
        (string_downcase(head(ty).to_string()) == "?") &&
        pairp(tail(ty)) &&
        tail(tail(ty)).is_none()) {
        head(tail(ty))
    } else {
        None
    }
}

/// Sequentially binds `if-some`/`when-some` variables in `env` to their declared type or unwrapped `(? T)` element type.
pub fn xae_t15_bind_some_env(spec: Val, env: Val, ctx: Val) -> Val {
    if (!pairp(spec)) {
        env
    } else {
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
        xae_t15_bind_some_loop(bs, env, ctx)
    }
}

/// Binds each `(lhs rhs)` entry of an `if-some`/`when-some` binding list into `env`.
// local
fn xae_t15_bind_some_loop(bs: Val, env: Val, ctx: Val) -> Val {
    if (!pairp(bs)) {
        env
    } else {
        let b = head(bs);
        if (!(pairp(b) && pairp(tail(b)))) {
            xae_t15_bind_some_loop(tail(bs), env, ctx)
        } else {
            let lhs = head(b);
            let rhs = head(tail(b));
            if (pairp(lhs) && symbolp(head(lhs)) && (!head(lhs).is_none()) && pairp(tail(lhs))) {
                xae_t15_bind_some_loop(tail(bs), map_put(env, string_downcase(head(lhs).to_string()), head(tail(lhs))), ctx)
            } else if (symbolp(lhs) && (!lhs.is_none())) {
                let rty = xae_t15_infer_raw_ty(rhs, env, ctx);
                let uty = xae_t15_unwrap_opt_ty(rty, al_at(ctx, 0), 0);
                xae_t15_bind_some_loop(tail(bs), map_put(env, string_downcase(lhs.to_string()), uty), ctx)
            } else {
                xae_t15_bind_some_loop(tail(bs), env, ctx)
            }
        }
    }
}

/// Instantiates the field types of ADT constructor `hn` against scrutinee type `scr-ty`, or nil when unknown.
// local
fn xae_t15_match_variant_ftys(hn: String, scr_ty: Val, smap: Val) -> Val {
    let plain = smap.get(string_to_symbol(concat("__t15_vftys:", hn)));
    if (!plain.is_none()) {
        plain
    } else {
        let gv = smap.get(string_to_symbol(concat("__t15_gvftys:", hn)));
        if (gv.is_none() ||
            (!(pairp(scr_ty) && al_truthy(&(xae_proper_list_p(scr_ty))) && symbolp(head(scr_ty))))) {
            None
        } else {
            let tps = al_at(gv, 1);
            if ((string_downcase(head(scr_ty).to_string()) == al_at(gv, 0)) &&
                (xae_proper_list_len_loop(tps, 0) == xae_proper_list_len_loop(tail(scr_ty), 0))) {
                xae_t15_subst_list(al_at(gv, 2), xae_t21n_zip(tps, tail(scr_ty), HashMap::new()), None)
            } else {
                None
            }
        }
    }
}

/// Maps `xae-t15-subst-many` over a list of raw field type expressions.
// local
fn xae_t15_subst_list(ts: Val, bm: Val, acc: Val) -> Val {
    if (!pairp(ts)) {
        reverse(acc)
    } else {
        xae_t15_subst_list(tail(ts), bm, cons((if head(ts).is_none() { None } else { xae_t15_subst_many(head(ts), bm) }), acc))
    }
}

/// Zips sub-patterns `pats` with field types `ftys`, extending `env` with typed pattern bindings.
// local
fn xae_t15_bind_pat_zip(pats: Val, ftys: Val, env: Val, smap: Val) -> Val {
    if ((!pairp(pats)) || (!pairp(ftys))) {
        env
    } else {
        xae_t15_bind_pat_zip(tail(pats), tail(ftys), xae_t15_bind_pat_ty(head(pats), head(ftys), env, smap), smap)
    }
}

/// Binds every sub-pattern in `pats` against one uniform element type `ety`.
// local
fn xae_t15_bind_pat_all(pats: Val, ety: Val, env: Val, smap: Val) -> Val {
    if (!pairp(pats)) {
        env
    } else {
        xae_t15_bind_pat_all(tail(pats), ety, xae_t15_bind_pat_ty(head(pats), ety, env, smap), smap)
    }
}

/// Binds pattern variables in `pat` against raw scrutinee type `scr-ty` after shadowing outer names.
pub fn xae_t15_bind_pat_env(pat: Val, scr_ty: Val, env: Val, ctx: Val) -> Val {
    let env0 = xae_t15_shadow_pat_vars(pat, env);
    xae_t15_bind_pat_ty(pat, scr_ty, env0, al_at(ctx, 0))
}

/// Walks pattern `pat` against `scr-ty`, populating typed variable entries in `env`.
// local
fn xae_t15_bind_pat_ty(pat: Val, scr_ty: Val, env: Val, smap: Val) -> Val {
    if (symbolp(pat) && (!pat.is_none())) {
        let s = string_downcase(pat.to_string());
        if ((s == "_") ||
            (s == "t") ||
            (s == "nil") ||
            ((s.len() > 0) && (al_at(s, 0) == 58)) ||
            (!((smap.get(string_to_symbol(concat("__t15_ctor:", s)))).is_none())) ||
            (!((smap.get(string_to_symbol(concat("__dvar:", s)))).is_none()))) {
            env
        } else {
            map_put(env, s, scr_ty)
        }
    } else if (!(pairp(pat) &&
        al_truthy(&(xae_proper_list_p(pat))) &&
        symbolp(head(pat)) &&
        (!head(pat).is_none()))) {
        env
    } else {
        let hn = string_downcase(head(pat).to_string());
        let ps = tail(pat);
        if ((hn == "quote") || (hn == "__xa_vec_lit") || (hn == "or")) {
            env
        } else if ((hn == ":") && pairp(ps) && pairp(tail(ps))) {
            xae_t15_bind_pat_ty(head(ps), head(tail(ps)), env, smap)
        } else if ((hn == "cons") &&
            pairp(ps) &&
            pairp(tail(ps)) &&
            tail(tail(ps)).is_none() &&
            pairp(scr_ty) &&
            al_truthy(&(xae_proper_list_p(scr_ty))) &&
            symbolp(head(scr_ty))) {
            let sh = string_downcase(head(scr_ty).to_string());
            if ((sh == "pair") && pairp(tail(scr_ty)) && pairp(tail(tail(scr_ty)))) {
                xae_t15_bind_pat_ty(head(tail(ps)), nth(2, scr_ty), xae_t15_bind_pat_ty(head(ps), head(tail(scr_ty)), env, smap), smap)
            } else if ((sh == "list") && pairp(tail(scr_ty))) {
                xae_t15_bind_pat_ty(head(tail(ps)), scr_ty, xae_t15_bind_pat_ty(head(ps), head(tail(scr_ty)), env, smap), smap)
            } else {
                env
            }
        } else if (((hn == "list") || (hn == "vec")) &&
            pairp(scr_ty) &&
            al_truthy(&(xae_proper_list_p(scr_ty))) &&
            symbolp(head(scr_ty)) &&
            pairp(tail(scr_ty))) {
            let sh = string_downcase(head(scr_ty).to_string());
            if ((sh == hn) || ((hn == "vec") && (sh == "pvec"))) {
                xae_t15_bind_pat_all(ps, head(tail(scr_ty)), env, smap)
            } else {
                env
            }
        } else {
            let ftys = xae_t15_match_variant_ftys(hn, scr_ty, smap);
            if (!ftys.is_none()) {
                xae_t15_bind_pat_zip(ps, ftys, env, smap)
            } else {
                env
            }
        }
    }
}

/// True when `test` is an unshadowed `t` or `else` default `cond` clause test.
// local
fn xae_t15_cond_default_p(test: Val, env: Val) -> bool {
    if symbolp(test) {
        if (!test.is_none()) {
            {
                let s = string_downcase(test.to_string());
                (((s == "t") || (s == "else")) && (!env.contains_key(s)))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Infers the shared raw surface type of an exhaustive `cond` whose clauses all agree on one non-nil type.
// local
fn xae_t15_infer_cond_raw_ty(cls: Val, env: Val, ctx: Val, first: Val) -> Val {
    if (!pairp(cls)) {
        None
    } else {
        let cl = head(cls);
        let rem = tail(cls);
        if (!(pairp(cl) && al_truthy(&(xae_proper_list_p(cl))) && pairp(tail(cl)))) {
            None
        } else {
            let ty = xae_t15_infer_seq_raw_ty(tail(cl), env, ctx);
            if ty.is_none() {
                None
            } else if ((!first.is_none()) && (!(xae_t15_ty_norm_str(ty) == xae_t15_ty_norm_str(first)))) {
                None
            } else if rem.is_none() {
                if al_truthy(&(xae_t15_cond_default_p(head(cl), env))) {
                    ty
                } else {
                    None
                }
            } else {
                xae_t15_infer_cond_raw_ty(rem, env, ctx, (if first.is_none() { ty } else { first }))
            }
        }
    }
}

/// Extracts the body expression list of a `match` clause `(pat [:when guard] body...)`.
// local
fn xae_t15_match_cl_body(cl: Val) -> Val {
    let rest = tail(cl);
    if (pairp(rest) &&
        symbolp(head(rest)) &&
        (!head(rest).is_none()) &&
        (string_downcase(head(rest).to_string()) == ":when") &&
        pairp(tail(rest))) {
        tail(tail(rest))
    } else {
        rest
    }
}

/// Infers the shared raw surface type of a `match` whose clauses all agree on one non-nil type.
// local
fn xae_t15_infer_match_raw_ty(scr_ty: Val, cls: Val, env: Val, ctx: Val, first: Val) -> Val {
    if (!pairp(cls)) {
        first
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xae_proper_list_p(cl))) && pairp(tail(cl)))) {
            None
        } else {
            let env2 = xae_t15_bind_pat_env(head(cl), scr_ty, env, ctx);
            let ty = xae_t15_infer_seq_raw_ty(xae_t15_match_cl_body(cl), env2, ctx);
            if ty.is_none() {
                None
            } else if ((!first.is_none()) && (!(xae_t15_ty_norm_str(ty) == xae_t15_ty_norm_str(first)))) {
                None
            } else {
                xae_t15_infer_match_raw_ty(scr_ty, tail(cls), env, ctx, (if first.is_none() { ty } else { first }))
            }
        }
    }
}

/// Joins two branch raw surface types when both are non-nil and canonically equal.
// local
fn xae_t15_join_raw_ty(t1: Val, t2: Val) -> Val {
    if ((!t1.is_none()) && (!t2.is_none()) && (xae_t15_ty_norm_str(t1) == xae_t15_ty_norm_str(t2))) {
        t1
    } else {
        None
    }
}

/// Binds `bind`/`mv-let` variables into `env`, preferring explicit `(x T)` annotations over positional `ptys`.
// local
fn xae_t15_infer_bind_env(ps: Val, ptys: Val, env: Val) -> Val {
    if (!pairp(ps)) {
        env
    } else {
        let p = head(ps);
        let pty = (if pairp(ptys) { head(ptys) } else { None });
        xae_t15_infer_bind_env(tail(ps), (if pairp(ptys) { tail(ptys) } else { None }), (if (pairp(p) && symbolp(head(p)) && (!head(p).is_none())) { map_put(env, string_downcase(head(p).to_string()), (if pairp(tail(p)) { head(tail(p)) } else { pty })) } else { (if (symbolp(p) && (!p.is_none())) { map_put(env, string_downcase(p.to_string()), pty) } else { env }) }))
    }
}

/// Infers a conservative raw surface type for a call form, matching the native monomorphizer (no untyped `cons`/`map`/empty `list`).
// local
fn xae_t15_infer_call_raw_ty(h: String, args: Val, env: Val, ctx: Val) -> Val {
    if (h == "quote") {
        xae_t15_quote_raw_ty(args)
    } else if ((h == "pack-dyn") && pairp(args)) {
        vec![sym("dyn"), head(args)]
    } else if (h == "__xa_vec_lit") {
        sym("vec")
    } else if ((h == "let") || (h == "let*") || (h == "par-let")) {
        if pairp(args) {
            xae_t15_infer_seq_raw_ty(tail(args), xae_t15_infer_let_env(head(args), env, env, (h == "let*"), ctx), ctx)
        } else {
            None
        }
    } else if ((h == "bind") || (h == "mv-let")) {
        if (pairp(args) && pairp(tail(args))) {
            let pty = xae_t15_infer_raw_ty(head(tail(args)), env, ctx);
            let ptys = (if pty.is_none() { None } else { (if (pairp(pty) &&
                al_truthy(&(xae_proper_list_p(pty))) &&
                symbolp(head(pty)) &&
                (string_downcase(head(pty).to_string()) == "values")) { tail(pty) } else { vec![pty] }) });
            let env2 = xae_t15_infer_bind_env(head(args), ptys, env);
            xae_t15_infer_seq_raw_ty(tail(tail(args)), env2, ctx)
        } else {
            None
        }
    } else if ((h == "progn") || (h == "with-arena") || (h == "catch-return")) {
        xae_t15_infer_seq_raw_ty(args, env, ctx)
    } else if (h == "if") {
        if (xae_proper_list_len_loop(args, 0) == 3) {
            xae_t15_join_raw_ty(xae_t15_infer_raw_ty(head(tail(args)), env, ctx), xae_t15_infer_raw_ty(nth(2, args), env, ctx))
        } else {
            None
        }
    } else if (h == "cond") {
        xae_t15_infer_cond_raw_ty(args, env, ctx, None)
    } else if ((h == "match") && pairp(args) && pairp(tail(args))) {
        xae_t15_infer_match_raw_ty(xae_t15_infer_raw_ty(head(args), env, ctx), tail(args), env, ctx, None)
    } else if ((h == "if-some") && (xae_proper_list_len_loop(args, 0) == 3)) {
        let env2 = xae_t15_bind_some_env(head(args), env, ctx);
        xae_t15_join_raw_ty(xae_t15_infer_raw_ty(head(tail(args)), env2, ctx), xae_t15_infer_raw_ty(nth(2, args), env, ctx))
    } else if ((h == "when-some") && pairp(args) && pairp(tail(args))) {
        let tb = xae_t15_infer_seq_raw_ty(tail(args), xae_t15_bind_some_env(head(args), env, ctx), ctx);
        if tb.is_none() {
            None
        } else if (!((xae_t15_unwrap_opt_ty(tb, al_at(ctx, 0), 0)).is_none())) {
            tb
        } else {
            vec![sym("?"), tb]
        }
    } else if ((h == "if-match") && (xae_proper_list_len_loop(args, 0) == 4)) {
        let scr_ty = xae_t15_infer_raw_ty(head(tail(args)), env, ctx);
        let env2 = xae_t15_bind_pat_env(head(args), scr_ty, env, ctx);
        xae_t15_join_raw_ty(xae_t15_infer_raw_ty(nth(2, args), env2, ctx), xae_t15_infer_raw_ty(nth(3, args), env, ctx))
    } else if ((h == "when-match") && pairp(args) && pairp(tail(args)) && pairp(tail(tail(args)))) {
        let scr_ty = xae_t15_infer_raw_ty(head(tail(args)), env, ctx);
        let tb = xae_t15_infer_seq_raw_ty(tail(tail(args)), xae_t15_bind_pat_env(head(args), scr_ty, env, ctx), ctx);
        if tb.is_none() {
            None
        } else if (!((xae_t15_unwrap_opt_ty(tb, al_at(ctx, 0), 0)).is_none())) {
            tb
        } else {
            vec![sym("?"), tb]
        }
    } else if ((h == "funcall") &&
        pairp(args) &&
        pairp(head(args)) &&
        symbolp(head(head(args))) &&
        (string_downcase(head(head(args)).to_string()) == "lambda") &&
        pairp(tail(head(args))) &&
        al_truthy(&(xae_return_arrow_p(tail(tail(head(args))))))) {
        head(tail(tail(tail(head(args)))))
    } else if env.contains_key(h) {
        None
    } else {
        let smap = al_at(ctx, 0);
        let sig = (al_at(ctx, 4)).get(h);
        let msig = (if sig.is_none() { (al_at(ctx, 3)).get(h) } else { None });
        if (!sig.is_none()) {
            if (al_at(sig, 1)).is_none() {
                al_at(sig, 3)
            } else {
                let tps = al_at(sig, 1);
                let tpset = xae_tparam_set(tps, HashMap::new());
                let atys = xae_t15_infer_arg_tys(args, env, ctx, None);
                let (ok, b1) = xae_t15_match_ty_list(al_at(sig, 2), atys, tpset, smap, HashMap::new());
                if (al_truthy(&(ok)) &&
                    (!((al_at(sig, 3)).is_none())) &&
                    al_truthy(&(xae_t15_all_tps_bound_p(tps, b1)))) {
                    xae_t15_subst_and_proj(al_at(sig, 3), b1, ctx, 0)
                } else {
                    None
                }
            }
        } else if (!msig.is_none()) {
            let trec = (al_at(ctx, 1)).get(al_at(msig, 0));
            let tps = (if trec.is_none() { None } else { al_at(trec, 1) });
            let tpset = xae_tparam_set(tps, HashMap::new());
            let atys = xae_t15_infer_arg_tys(args, env, ctx, None);
            let (ok, b1) = xae_t15_match_ty_list(al_at(msig, 2), atys, tpset, smap, HashMap::new());
            if (al_truthy(&(ok)) &&
                (!((al_at(msig, 3)).is_none())) &&
                al_truthy(&(xae_t15_all_tps_bound_p(tps, b1)))) {
                xae_t15_subst_and_proj(al_at(msig, 3), b1, ctx, 0)
            } else {
                None
            }
        } else if (!((smap.get(string_to_symbol(concat("__t15_ctor:", h)))).is_none())) {
            smap.get(string_to_symbol(concat("__t15_ctor:", h)))
        } else if (!((smap.get(string_to_symbol(concat("__t15_gctor:", h)))).is_none())) {
            xae_t18b_infer_t15_gctor(smap.get(string_to_symbol(concat("__t15_gctor:", h))), args, env, ctx)
        } else if (pairp(al_map_get_or(smap, sym("__nt_names"), None)) &&
            (!((xae_t21n_helper_ty(h, args, env, ctx)).is_none()))) {
            xae_t21n_helper_ty(h, args, env, ctx)
        } else if ((h.len() > 5) &&
            ((&h[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "make-") &&
            (!((smap.get(string_to_symbol(concat("__stype:", (&h[5..h.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))).is_none())) &&
            (smap.get(string_to_symbol(concat("__typ_decl:", (&h[5..h.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))) == 0)) {
            string_to_symbol((&h[5..h.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else if al_truthy(&({
            let own = xae_xat_dvar_owner(string_to_symbol(h), smap);
            ((!(own == "")) && (smap.get(string_to_symbol(concat("__typ_decl:", own))) == 0))
        })) {
            string_to_symbol(xae_xat_dvar_owner(string_to_symbol(h), smap))
        } else if al_truthy(&(xae_t15r_raw_hook_p(h, smap))) {
            xae_t15r_raw_hook(h, args, env, ctx)
        } else if ((h == "get") || (h == "map-get") || (h == "get-or") || (h == "map-get-or")) {
            xae_t15r_map_rec_read(h, args, env, ctx)
        } else if (h == "list") {
            let u = xae_t15_uniform_raw_ty(args, env, ctx, None);
            if u.is_none() {
                None
            } else {
                vec![sym("list"), u]
            }
        } else if (h == "vec") {
            let u = xae_t15_uniform_raw_ty(args, env, ctx, None);
            if u.is_none() {
                None
            } else {
                vec![sym("vec"), u]
            }
        } else if ((h == "len") ||
            (h == "fx+") ||
            (h == "fx-") ||
            (h == "fx*") ||
            (h == "fx/") ||
            (h == "string-find") ||
            (h == "int") ||
            (h == "byte")) {
            sym("i64")
        } else if ((h == "cat") ||
            (h == "str") ||
            (h == "sub") ||
            (h == "string-downcase") ||
            (h == "string-upcase") ||
            (h == "format-sexp")) {
            sym("str")
        } else if (h == "sym") {
            sym("sym")
        } else if ((h == "f64+") || (h == "f64-") || (h == "f64*") || (h == "f64/") || (h == "float")) {
            sym("f64")
        } else if ((h == "null") ||
            (h == "pairp") ||
            (h == "vecp") ||
            (h == "mapp") ||
            (h == "numberp") ||
            (h == "stringp") ||
            (h == "symbolp") ||
            (h == "f64p") ||
            (h == "not") ||
            (h == "equal") ||
            (h == "eq") ||
            (h == "<") ||
            (h == ">") ||
            (h == "<=") ||
            (h == ">=") ||
            (h == "=") ||
            (h == "fx<") ||
            (h == "fx>") ||
            (h == "fx<=") ||
            (h == "fx>=") ||
            (h == "fx=") ||
            (h == "f64<") ||
            (h == "f64>") ||
            (h == "f64=")) {
            sym("bool")
        } else if (((h == "+") || (h == "-") || (h == "*")) && pairp(args)) {
            if al_truthy(&(xae_t15_all_raw_ty_p(args, env, ctx, "i64"))) {
                sym("i64")
            } else if al_truthy(&(xae_t15_all_raw_ty_p(args, env, ctx, "f64"))) {
                sym("f64")
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Infers a conservative raw surface type for an expression during trait and generic resolution.
pub fn xae_t15_infer_raw_ty(e: Val, env: Val, ctx: Val) -> Val {
    if e.is_none() {
        None
    } else if al_eq(e, true) {
        sym("bool")
    } else if stringp(e) {
        sym("str")
    } else if f64p(e) {
        sym("f64")
    } else if numberp(e) {
        if al_truthy(&(xae_fix61p(e))) {
            sym("i64")
        } else if ((e >= -9223372036854775808) && (e <= 9223372036854775807)) {
            None
        } else {
            sym("int")
        }
    } else if symbolp(e) {
        al_map_get_or(env, string_downcase(e.to_string()), None)
    } else if (pairp(e) && al_truthy(&(xae_proper_list_p(e))) && symbolp(head(e)) && (!head(e).is_none())) {
        xae_t15_infer_call_raw_ty(string_downcase(head(e).to_string()), tail(e), env, ctx)
    } else {
        None
    }
}

/// Builds a lowercase key -> field-type map from parsed record fields for order-independent matching.
// local
fn xae_t15_rec_fmap_raw(flds: Val, acc: Val) -> Val {
    if (!pairp(flds)) {
        acc
    } else {
        xae_t15_rec_fmap_raw(tail(flds), map_put(acc, al_at(head(flds), 0), al_at(head(flds), 2)))
    }
}

/// Matches each field of parsed pattern record `pfs` against actual record field map `afm`.
// local
fn xae_t15_match_rec_fields(pfs: Val, afm: Val, tpset: Val, smap: Val, binds: Val) -> Val {
    if (!pairp(pfs)) {
        (true, binds)
    } else {
        let pf = head(pfs);
        let k = al_at(pf, 0);
        let pt = al_at(pf, 2);
        if afm.contains_key(k) {
            let (ok, b2) = xae_t15_match_ty(pt, afm.get(k), tpset, smap, binds);
            if al_truthy(&(ok)) {
                xae_t15_match_rec_fields(tail(pfs), afm, tpset, smap, b2)
            } else {
                (None, binds)
            }
        } else if al_truthy(&(al_at(pf, 1))) {
            xae_t15_match_rec_fields(tail(pfs), afm, tpset, smap, binds)
        } else {
            (None, binds)
        }
    }
}

/// Expands non-variable, non-projection surface types for matching (stripping refinement wrappers to their base).
// local
fn xae_t15_match_norm(ty: Val, tpset: Val, smap: Val) -> Val {
    let et = if (ty.is_none() ||
            (symbolp(ty) && (!ty.is_none()) && tpset.contains_key(string_downcase(ty.to_string()))) ||
            (pairp(ty) &&
                symbolp(head(ty)) &&
                (!head(ty).is_none()) &&
                (!((xae_t15_lookup_assoc(string_downcase(head(ty).to_string()), smap)).is_none())))) {
        ty
    } else {
        xae_expand_type(ty, smap, tpset, HashMap::new(), HashMap::new())
    };
    if al_truthy(&(xae_t12_refine_p(et, smap, tpset))) {
        head(et)
    } else {
        et
    }
}

/// Checked type-pattern matcher binding variables in `tpset` (skipping projections and matching records by key).
pub fn xae_t15_match_ty(pat: Val, act: Val, tpset: Val, smap: Val, binds: Val) -> Val {
    if (act.is_none() || (symbolp(act) && (string_downcase(act.to_string()) == "any"))) {
        (true, binds)
    } else if (pairp(pat) &&
        symbolp(head(pat)) &&
        (!head(pat).is_none()) &&
        (!((xae_t15_lookup_assoc(string_downcase(head(pat).to_string()), smap)).is_none()))) {
        (true, binds)
    } else if (symbolp(pat) && (!pat.is_none()) && tpset.contains_key(string_downcase(pat.to_string()))) {
        let pl = string_downcase(pat.to_string());
        if binds.contains_key(pl) {
            if (xae_t15_ty_norm_str(binds.get(pl)) == xae_t15_ty_norm_str(act)) {
                (true, binds)
            } else {
                (None, binds)
            }
        } else {
            (true, map_put(binds, pl, act))
        }
    } else {
        let p = xae_t15_match_norm(pat, tpset, smap);
        let a = xae_t15_match_norm(act, HashMap::new(), smap);
        if (symbolp(p) && (!p.is_none())) {
            let pl = string_downcase(p.to_string());
            if ((pl == "any") || (symbolp(a) && (pl == string_downcase(a.to_string())))) {
                (true, binds)
            } else {
                (None, binds)
            }
        } else if (al_truthy(&(xae_t15_record_form_p(p))) && al_truthy(&(xae_t15_record_form_p(a)))) {
            let pr = xae_t15_parse_record(p);
            let ar = xae_t15_parse_record(a);
            xae_t15_match_rec_fields(al_at(pr, 1), xae_t15_rec_fmap_raw(al_at(ar, 1), HashMap::new()), tpset, smap, binds)
        } else if (pairp(p) &&
            pairp(a) &&
            al_truthy(&(xae_proper_list_p(p))) &&
            al_truthy(&(xae_proper_list_p(a))) &&
            (xae_proper_list_len_loop(p, 0) == xae_proper_list_len_loop(a, 0)) &&
            symbolp(head(p)) &&
            symbolp(head(a)) &&
            (string_downcase(head(p).to_string()) == string_downcase(head(a).to_string()))) {
            xae_t15_match_ty_list(tail(p), tail(a), tpset, smap, binds)
        } else {
            (None, binds)
        }
    }
}

/// Matches two lists of surface types element-wise.
pub fn xae_t15_match_ty_list(ps: Val, as_: Val, tpset: Val, smap: Val, binds: Val) -> Val {
    if (!pairp(ps)) {
        (true, binds)
    } else {
        let (ok, b2) = xae_t15_match_ty(head(ps), head(as_), tpset, smap, binds);
        if al_truthy(&(ok)) {
            xae_t15_match_ty_list(tail(ps), tail(as_), tpset, smap, b2)
        } else {
            (None, binds)
        }
    }
}

/// Strips `!` uniqueness annotations from a surface type so a runtime guard lambda passes validation cleanly.
pub fn xae_t15_strip_bang_ty(texpr: Val) -> Val {
    if (symbolp(texpr) && (!texpr.is_none()) && al_truthy(&(xae_sym_bang_p(texpr)))) {
        let s = string_downcase(texpr.to_string());
        if (al_truthy(&(xae_cap_name_valid_p((&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))) ||
            (s == "!pure")) {
            texpr
        } else {
            string_to_symbol((&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        }
    } else if (pairp(texpr) && symbolp(head(texpr)) && (!head(texpr).is_none())) {
        let h = string_downcase(head(texpr).to_string());
        if (h == "quote") {
            texpr
        } else if (h == "!") {
            if pairp(tail(texpr)) {
                xae_t15_strip_bang_ty(head(tail(texpr)))
            } else {
                texpr
            }
        } else {
            cons(xae_t15_strip_bang_ty(head(texpr)), xae_t15_strip_bang_list(tail(texpr), None))
        }
    } else if pairp(texpr) {
        cons(xae_t15_strip_bang_ty(head(texpr)), xae_t15_strip_bang_ty(tail(texpr)))
    } else {
        texpr
    }
}

/// Maps `xae-t15-strip-bang-ty` over a list.
// local
fn xae_t15_strip_bang_list(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        xae_t15_strip_bang_list(tail(xs), cons(xae_t15_strip_bang_ty(head(xs)), acc))
    }
}

/// True when `texpr` still mentions an unbound variable of `tpset` or an unreduced associated-type projection.
pub fn xae_t15_has_open_ty_p(texpr: Val, tpset: Val, smap: Val) -> bool {
    if (symbolp(texpr) && (!texpr.is_none())) {
        tpset.contains_key(string_downcase(texpr.to_string()))
    } else if (pairp(texpr) && symbolp(head(texpr)) && (!head(texpr).is_none())) {
        let h = string_downcase(head(texpr).to_string());
        if (h == "quote") {
            None
        } else if (!((xae_t15_lookup_assoc(h, smap)).is_none())) {
            true
        } else {
            xae_t15_list_has_open_ty_p(tail(texpr), tpset, smap)
        }
    } else if pairp(texpr) {
        al_or(
            xae_t15_has_open_ty_p(head(texpr), tpset, smap),
            || xae_t15_has_open_ty_p(tail(texpr), tpset, smap)
        )
    } else {
        None
    }
}

/// Checks `xae-t15-has-open-ty-p` across a list of type expressions.
// local
fn xae_t15_list_has_open_ty_p(xs: Val, tpset: Val, smap: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xae_t15_has_open_ty_p(head(xs), tpset, smap))) {
        true
    } else {
        xae_t15_list_has_open_ty_p(tail(xs), tpset, smap)
    }
}

/// True when `texpr` contains an associated-type projection or a record referencing a type variable in `tpset`.
pub fn xae_t15_needs_guard_ty_p(texpr: Val, tpset: Val, smap: Val) -> bool {
    if (pairp(texpr) && symbolp(head(texpr)) && (!head(texpr).is_none())) {
        let h = string_downcase(head(texpr).to_string());
        if (h == "quote") {
            None
        } else if (!((xae_t15_lookup_assoc(h, smap)).is_none())) {
            true
        } else if al_truthy(&(xae_t15_record_head_p(h))) {
            xae_t15_has_open_ty_p(texpr, tpset, smap)
        } else {
            xae_t15_list_needs_guard_p(tail(texpr), tpset, smap)
        }
    } else if pairp(texpr) {
        al_or(
            xae_t15_needs_guard_ty_p(head(texpr), tpset, smap),
            || xae_t15_needs_guard_ty_p(tail(texpr), tpset, smap)
        )
    } else {
        None
    }
}

/// Checks `xae-t15-needs-guard-ty-p` across a list of parameter types.
pub fn xae_t15_list_needs_guard_p(xs: Val, tpset: Val, smap: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xae_t15_needs_guard_ty_p(head(xs), tpset, smap))) {
        true
    } else {
        xae_t15_list_needs_guard_p(tail(xs), tpset, smap)
    }
}

