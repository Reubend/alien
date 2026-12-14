// [Alien pure view (rust) | 138 fns, 0 structs | 0 effectful]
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

/// Runtime `equal` compares maps order-insensitively and floats numerically, but Lean's derived structural `=` does not.
/// A typed `equal` may therefore be emitted as `=` only when the compared kind contains no AVal / float / generic
/// payload (those compare through aEqual/aValEq in the untyped path instead).
/// Checks whether a type expression contains no `AVal`, float, or generic payload so Lean `=` matches runtime `equal`.
pub fn xal_type_avalfree_p_with(ty: Val, tpset: Val, smap: Val, dmap: Val, depth: Val) -> Val {
    if (depth <= 0) {
        None
    } else if ty.is_none() {
        None
    } else if symbolp(ty) {
        if ((!tpset.is_none()) && (!((member(ty, tpset)).is_none()))) {
            None
        } else {
            let s = xal_unbang_type_str(ty);
            if ((s == "i64") ||
                (s == "int") ||
                (s == "integer") ||
                (s == "fixnum") ||
                (s == "bool") ||
                (s == "str") ||
                (s == "string") ||
                (s == "i64-vec") ||
                (s == "i32-vec") ||
                (s == "u8-vec")) {
                true
            } else if ((!smap.is_none()) &&
                smap.contains_key(ty) &&
                al_truthy(&(al_at(smap.get(ty), 3))) &&
                (al_at(smap.get(ty), 4)).is_none()) {
                xal_all_avalfree_p_with(al_at(smap.get(ty), 2), None, smap, dmap, al_wrap((depth - 1)))
            } else if ((!dmap.is_none()) && dmap.contains_key(ty) && (al_at(dmap.get(ty), 2)).is_none()) {
                xal_data_avalfree_p_with(al_at(dmap.get(ty), 1), None, smap, dmap, al_wrap((depth - 1)))
            } else {
                None
            }
        }
    } else if (pairp(ty) && al_truthy(&(xal_proper_list_p(ty))) && symbolp(head(ty))) {
        let hd = head(ty);
        let targs = tail(ty);
        let tlen = xal_proper_list_len(tail(ty));
        let hs = xal_unbang_type_str(head(ty));
        if ((string_downcase(hd.to_string()) == "list") && (tlen == 1)) {
            xal_type_avalfree_p_with(head(targs), tpset, smap, dmap, al_wrap((depth - 1)))
        } else if ((((hs == "vec") || (hs == "pvec") || (hs == "?") || (hs == "pid")) && (tlen == 1)) ||
            (((hs == "map") || (hs == "pair")) && (tlen == 2)) ||
            (((hs == "tuple") || (hs == "values")) && (tlen >= 1)) ||
            ((hs == "or") && (tlen >= 2))) {
            None
        } else if ((!smap.is_none()) &&
            smap.contains_key(hd) &&
            al_truthy(&(al_at(smap.get(hd), 3))) &&
            (tlen == xal_proper_list_len(al_at(smap.get(hd), 4)))) {
            if al_truthy(&(xal_all_avalfree_p_with(al_at(smap.get(hd), 2), al_at(smap.get(hd), 4), smap, dmap, al_wrap((depth - 1))))) {
                xal_all_avalfree_p_with(targs, tpset, smap, dmap, al_wrap((depth - 1)))
            } else {
                None
            }
        } else if ((!dmap.is_none()) &&
            dmap.contains_key(hd) &&
            (tlen == xal_proper_list_len(al_at(dmap.get(hd), 2)))) {
            if al_truthy(&(xal_data_avalfree_p_with(al_at(dmap.get(hd), 1), al_at(dmap.get(hd), 2), smap, dmap, al_wrap((depth - 1))))) {
                xal_all_avalfree_p_with(targs, tpset, smap, dmap, al_wrap((depth - 1)))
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

/// Verifies `AVal`/float-freedom across all field types of a struct or variant.
pub fn xal_all_avalfree_p_with(ftypes: Val, tpset: Val, smap: Val, dmap: Val, depth: Val) -> Val {
    if ftypes.is_none() {
        true
    } else if al_truthy(&(xal_type_avalfree_p_with(head(ftypes), tpset, smap, dmap, depth))) {
        xal_all_avalfree_p_with(tail(ftypes), tpset, smap, dmap, depth)
    } else {
        None
    }
}

/// Verifies `AVal`/float-freedom across all variants of a `data` declaration.
pub fn xal_data_avalfree_p_with(vs: Val, tpset: Val, smap: Val, dmap: Val, depth: Val) -> Val {
    if vs.is_none() {
        true
    } else if al_truthy(&(xal_all_avalfree_p_with(al_at(head(vs), 2), tpset, smap, dmap, depth))) {
        xal_data_avalfree_p_with(tail(vs), tpset, smap, dmap, depth)
    } else {
        None
    }
}

/// Checks that every instantiated type-argument kind in a list is free of `AVal` and floats.
pub fn xal_kind_list_avalfree_p(ks: Val, smap: Val, dmap: Val) -> Val {
    if ks.is_none() {
        true
    } else if al_truthy(&(xal_kind_avalfree_p(head(ks), smap, dmap))) {
        xal_kind_list_avalfree_p(tail(ks), smap, dmap)
    } else {
        None
    }
}

/// Determines whether an internal type kind is free of `AVal`/float payloads for sound Lean `=` lowering.
pub fn xal_kind_avalfree_p(k: Val, smap: Val, dmap: Val) -> Val {
    if (al_eq(k, sym("int")) ||
        al_eq(k, sym("bool")) ||
        al_eq(k, sym("str")) ||
        al_eq(k, sym("i64vec")) ||
        al_eq(k, sym("i32vec")) ||
        al_eq(k, sym("u8vec"))) {
        true
    } else if al_truthy(&(xal_list_kind_p(k))) {
        xal_kind_avalfree_p(head(tail(k)), smap, dmap)
    } else if (pairp(k) && al_eq(head(k), sym("struct"))) {
        let sn = head(tail(k));
        let targs = xal_kind_targs(k);
        if ((!smap.is_none()) && smap.contains_key(sn)) {
            if al_truthy(&(xal_all_avalfree_p_with(al_at(smap.get(sn), 2), al_at(smap.get(sn), 4), smap, dmap, 16))) {
                xal_kind_list_avalfree_p(targs, smap, dmap)
            } else {
                None
            }
        } else {
            None
        }
    } else if (pairp(k) && al_eq(head(k), sym("data"))) {
        let tn = head(tail(k));
        let targs = xal_kind_targs(k);
        if ((!dmap.is_none()) && dmap.contains_key(tn)) {
            if al_truthy(&(xal_data_avalfree_p_with(al_at(dmap.get(tn), 1), al_at(dmap.get(tn), 2), smap, dmap, 16))) {
                xal_kind_list_avalfree_p(targs, smap, dmap)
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

/// Checks whether `eq`, `equal` or a numeric comparison is faithfully modelled by Lean's relation on a kind; `equal`
/// on lists/structs/ADTs is excluded (unchecked elements and payloads can make it non-reflexive, V-01/V-05), except a
/// newtype over an `i64`, `str` or `bool` base (`xal-t21a-nt-cmp-kind-p`).
pub fn xal_comparison_kind_p(op: Val, kind: Val, tenv: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("eq") {
        al_eq(kind, sym("bool"))
    } else if __xar_case_k == sym("equal") {
        al_or(
            if (al_eq(kind, sym("int")) ||
                    al_eq(kind, sym("str")) ||
                    al_eq(kind, sym("bool")) ||
                    al_eq(kind, sym("i64vec")) ||
                    al_eq(kind, sym("i32vec")) ||
                    al_eq(kind, sym("u8vec"))) {
                if al_truthy(&(xal_kind_decidable_eq_p(kind, xal_tenv_smap(tenv), xal_tenv_dmap(tenv)))) {
                    xal_kind_avalfree_p(kind, xal_tenv_smap(tenv), xal_tenv_dmap(tenv))
                } else {
                    None
                }
            } else {
                None
            },
            || xal_t21a_nt_cmp_kind_p(sym("equal"), kind, tenv)
        )
    } else {
        al_eq(kind, sym("int"))
    }
}

/// Maps Alien comparison and equality operators to Lean `Prop` relation symbols (`≤`, `<`, `≥`, `>`, `=`).
pub fn xal_contract_cmp_prop_op(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("<=") {
        "≤"
    } else if __xar_case_k == sym("fx<=") {
        "≤"
    } else if __xar_case_k == sym("<") {
        "<"
    } else if __xar_case_k == sym("fx<") {
        "<"
    } else if __xar_case_k == sym(">=") {
        "≥"
    } else if __xar_case_k == sym("fx>=") {
        "≥"
    } else if __xar_case_k == sym(">") {
        ">"
    } else if __xar_case_k == sym("fx>") {
        ">"
    } else if __xar_case_k == sym("=") {
        "="
    } else if __xar_case_k == sym("fx=") {
        "="
    } else if __xar_case_k == sym("eq") {
        "="
    } else if __xar_case_k == sym("equal") {
        "="
    } else {
        None
    }
}

/// Translates a list of contract subterms, optionally checking each against an expected kind.
pub fn xal_contract_term_list(args: Val, vt: Val, tsigs: Val, tenv: Val, expected_k: Val, acc: Val) -> Val {
    if args.is_none() {
        cons(true, reverse(acc))
    } else {
        let r = xal_contract_term(head(args), vt, tsigs, tenv, expected_k);
        if (r.is_none() || ((!expected_k.is_none()) && (!(head(r) == expected_k)))) {
            cons(None, None)
        } else {
            xal_contract_term_list(tail(args), vt, tsigs, tenv, expected_k, cons(tail(r), acc))
        }
    }
}

/// Translates int-operator operands inside a contract (same admissibility as xal-int-args-typed).
pub fn xal_int_args_contract(args: Val, vt: Val, tsigs: Val, tenv: Val, ks: Val, ss: Val) -> Val {
    if args.is_none() {
        cons(true, cons(reverse(ks), reverse(ss)))
    } else {
        let r = xal_contract_term(head(args), vt, tsigs, tenv, sym("int"));
        if (r.is_none() || (!(al_eq(head(r), sym("int")) || al_truthy(&(xal_utd_int_p(head(r))))))) {
            cons(None, None)
        } else {
            xal_int_args_contract(tail(args), vt, tsigs, tenv, cons(head(r), ks), cons(tail(r), ss))
        }
    }
}

/// Translates function call arguments inside a contract against a typed callee's parameter kinds.
pub fn xal_contract_call_args(args: Val, param_kinds: Val, vt: Val, tsigs: Val, tenv: Val, acc: Val) -> Val {
    if (args.is_none() && param_kinds.is_none()) {
        cons(true, reverse(acc))
    } else if (args.is_none() || param_kinds.is_none()) {
        cons(None, None)
    } else {
        let storage = head(param_kinds);
        let base = xal_t14_value_kind(storage);
        let r = xal_contract_term(head(args), vt, tsigs, tenv, base);
        if (r.is_none() || (!(al_truthy(&(xal_kind_boundary_ok_p(head(r), base, true)))))) {
            cons(None, None)
        } else {
            xal_contract_call_args(tail(args), tail(param_kinds), vt, tsigs, tenv, cons(xal_t14_pack(storage, tail(r)), acc))
        }
    }
}

/// Translates `let`/`let*` bindings inside contracts, handling shadowing of the special `result` postcondition symbol.
pub fn xal_contract_let_binds_in(binds: Val, vt: Val, tsigs: Val, tenv: Val, seq_p: Val, bound_set: Val, pnames: Val, vstrs: Val, vt_cur: Val) -> Val {
    if binds.is_none() {
        cons(true, vec![reverse(pnames), reverse(vstrs), vt_cur])
    } else {
        let b = head(binds);
        let lp = (if (pairp(b) && (xal_proper_list_len(b) == 2)) { xal_let_lhs_parts(head(b)) } else { None });
        if (!lp.is_none()) {
            let vsym = al_at(lp, 0);
            let has_ty = al_at(lp, 1);
            let vty = al_at(lp, 2);
            let ek = if has_ty.is_none() {
                None
            } else {
                xal_type_kind(vty, xal_tenv_smap(tenv), xal_tenv_dmap(tenv))
            };
            if (al_truthy(&(has_ty)) && ek.is_none()) {
                cons(None, None)
            } else {
                let ev_vt = (if al_truthy(&(seq_p)) { vt_cur } else { vt });
                let r = xal_contract_term(head(tail(b)), ev_vt, tsigs, tenv, ek);
                if (r.is_none() || ((!ek.is_none()) && (!(head(r) == ek)))) {
                    cons(None, None)
                } else {
                    let vt1 = xal_vt_put_var(vt_cur, vsym, head(r));
                    let vt1f = if (al_truthy(&(xaln_tag_p(r, sym("int")))) &&
                            al_truthy(&(xal_fix61_expr_p(head(tail(b)), ev_vt)))) {
                        xal_vt_mark_fix(vt1, vsym)
                    } else {
                        vt1
                    };
                    let vt1v = xal_vt_bind_i64vec_info_in(vt1f, vsym, head(tail(b)), ev_vt, bound_set);
                    let vt2 = (if al_eq(vsym, sym("result")) { map_put(vt1v, 8, xal_lean_var(vsym)) } else { vt1v });
                    xal_contract_let_binds_in(tail(binds), vt, tsigs, tenv, seq_p, bound_set, cons(xal_lean_var(vsym), pnames), cons(tail(r), vstrs), vt2)
                }
            }
        } else {
            cons(None, None)
        }
    }
}

/// Evaluates a non-empty sequence of pure contract body expressions, returning the final term and discarding prefixes.
pub fn xal_contract_progn_term(exprs: Val, vt: Val, tsigs: Val, tenv: Val, expected_k: Val) -> Val {
    if exprs.is_none() {
        None
    } else if tail(exprs).is_none() {
        xal_contract_term(head(exprs), vt, tsigs, tenv, expected_k)
    } else {
        let r0 = xal_contract_term(head(exprs), vt, tsigs, tenv, None);
        if r0.is_none() {
            None
        } else {
            let rr = xal_contract_progn_term(tail(exprs), vt, tsigs, tenv, expected_k);
            if rr.is_none() {
                None
            } else {
                cons(head(rr), concat("(let _ := ", tail(r0), "; ", tail(rr), ")"))
            }
        }
    }
}

/// Evaluates a non-empty sequence of pure contract body expressions, returning the final Prop and discarding prefixes.
pub fn xal_contract_progn_prop(exprs: Val, vt: Val, tsigs: Val, tenv: Val) -> Val {
    if exprs.is_none() {
        None
    } else if tail(exprs).is_none() {
        xal_contract_prop(head(exprs), vt, tsigs, tenv)
    } else {
        let r0 = xal_contract_term(head(exprs), vt, tsigs, tenv, None);
        if r0.is_none() {
            None
        } else {
            let pr = xal_contract_progn_prop(tail(exprs), vt, tsigs, tenv);
            if pr.is_none() {
                None
            } else {
                concat("(let _ := ", tail(r0), "; ", pr, ")")
            }
        }
    }
}

/// Wrapper around `xal-contract-let-binds-in` collecting the bound-variable set for parallel `let` blocks.
pub fn xal_contract_let_binds(binds: Val, vt: Val, tsigs: Val, tenv: Val, seq_p: Val, pnames: Val, vstrs: Val, vt_cur: Val) -> Val {
    let bound_set = (if al_truthy(&(seq_p)) { None } else { xal_collect_let_bound_set(binds, HashMap::new()) });
    xal_contract_let_binds_in(binds, vt, tsigs, tenv, seq_p, bound_set, pnames, vstrs, vt_cur)
}

/// Resolves a variable name in contract context, mapping `result` to the theorem's `_xa_result` binding unless shadowed.
pub fn xal_contract_var(sym_2: Val, vt: Val) -> Val {
    let result_name = vt.get(8);
    if (al_eq(sym_2, sym("result")) && (!result_name.is_none())) {
        result_name
    } else {
        xal_lean_var(sym_2)
    }
}

/// Translates a contract's f32 input using the same direct integer rounding as the runtime model.
pub fn xal_contract_as_float(expr: Val, vt: Val, tsigs: Val, tenv: Val) -> Val {
    let r = xal_contract_term(expr, vt, tsigs, tenv, sym("float"));
    if r.is_none() {
        None
    } else if al_truthy(&(xaln_tag_p(r, sym("float")))) {
        tail(r)
    } else if al_truthy(&(xaln_tag_p(r, sym("int")))) {
        concat("(aIntToF32Float ", tail(r), ")")
    } else {
        None
    }
}

/// Translates literal float-vector element terms inside contracts, rounding each with `aF32Cast`.
pub fn xal_contract_float_list(xs: Val, vt: Val, tsigs: Val, tenv: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(true, reverse(acc))
    } else {
        let s = xal_contract_as_float(head(xs), vt, tsigs, tenv);
        if s.is_none() {
            cons(None, None)
        } else {
            xal_contract_float_list(tail(xs), vt, tsigs, tenv, cons(concat("(aF32Cast ", s, ")"), acc))
        }
    }
}

/// Translates literal `i32`/`u8` vector element terms inside contracts with optional width wrapping.
pub fn xal_contract_int_list(xs: Val, vt: Val, tsigs: Val, tenv: Val, wrap_fn: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(true, reverse(acc))
    } else {
        let r = xal_contract_term(head(xs), vt, tsigs, tenv, sym("int"));
        if (r.is_none() || (!(al_truthy(&(xaln_tag_p(r, sym("int"))))))) {
            cons(None, None)
        } else {
            xal_contract_int_list(tail(xs), vt, tsigs, tenv, wrap_fn, cons((if wrap_fn.is_none() { tail(r) } else { concat("(", wrap_fn, " ", tail(r), ")") }), acc))
        }
    }
}

/// Translates an Alien expression inside a contract (`requires`/`ensures`/`decreases`) and taints untrusted bools.
pub fn xal_contract_term(expr: Val, vt: Val, tsigs: Val, tenv: Val, expected_k: Val) -> Val {
    let ek = xal_strip_utd(expected_k);
    xal_opt_coerce_res(
        xal_taint_result(expr, tsigs, xal_contract_term_core(expr, vt, tsigs, tenv, ek)),
        ek
    )
}

/// Verify argument kinds and emit the selected ADT constructor.
// local
fn xal_contract_term_adt(hd: Val, args: Val, len_2: Val, vt: Val, tsigs: Val, tenv: Val, expected_k: Val, vmap: Val, smap: Val, dmap: Val) -> Val {
    let vi = vmap.get(hd);
    let tname = al_at(vi, 0);
    let vname = al_at(vi, 1);
    let ftypes = al_at(vi, 3);
    let tps = al_at(vi, 4);
    let cname = concat(xal_lean_type_ident(tname), ".", xal_lean_variant_ident(vname));
    if (!(len_2 == xal_proper_list_len(ftypes))) {
        None
    } else if tps.is_none() {
        if al_truthy(&(xal_any_aval_field_guarded_p(ftypes, None, None, smap, dmap))) {
            None
        } else {
            let fkinds = xal_field_kinds_list(ftypes, smap, dmap, None);
            xal_let_ok_nil(
                (astrs(xal_contract_call_args(args, fkinds, vt, tsigs, tenv, None)))(),
                cons(
                    vec![sym("data"), tname, None],
                    (if astrs.is_none() { cname } else { concat("(", cname, " ", xal_join(astrs, " "), ")") })
                )
            )
        }
    } else {
        let exp_targs = if (pairp(expected_k) &&
                al_truthy(&(xaln_tag_p(expected_k, sym("data")))) &&
                al_eq(head(tail(expected_k)), tname)) {
            xal_kind_targs(expected_k)
        } else {
            None
        };
        if (!exp_targs.is_none()) {
            let tp_env = xal_make_tp_env(tps, exp_targs, HashMap::new());
            if al_truthy(&(xal_any_aval_field_guarded_p(ftypes, tps, tp_env, smap, dmap))) {
                None
            } else {
                let fkinds = xal_field_kinds_list_in(ftypes, tp_env, smap, dmap, None);
                xal_let_ok_nil(
                    (astrs(xal_contract_call_args(args, fkinds, vt, tsigs, tenv, None)))(),
                    {
                        let app = (if astrs.is_none() { cname } else { concat(cname, " ", xal_join(astrs, " ")) });
                        cons(expected_k, concat("(", app, " : ", xal_kind_lean_type(expected_k), ")"))
                    }
                )
            }
        } else {
            let ir = xal_contract_infer_ctor_args(args, ftypes, tps, HashMap::new(), vt, tsigs, tenv, None);
            if head(ir).is_none() {
                None
            } else {
                let tp_env = head(tail(ir));
                let astrs = tail(tail(ir));
                if al_truthy(&(xal_any_aval_field_guarded_p(ftypes, tps, tp_env, smap, dmap))) {
                    None
                } else {
                    xal_let_ok_nil(
                        (tr(xal_resolve_targs_from_map(tps, tp_env, None)))(),
                        {
                            let rk = vec![sym("data"), tname, tr];
                            let app = (if astrs.is_none() { cname } else { concat(cname, " ", xal_join(astrs, " ")) });
                            cons(rk, concat("(", app, " : ", xal_kind_lean_type(rk), ")"))
                        }
                    )
                }
            }
        }
    }
}

/// Check and emit structure construction, field reads, and functional updates.
// local
fn xal_contract_term_struct(hd: Val, args: Val, len_2: Val, vt: Val, tsigs: Val, tenv: Val, expected_k: Val, sop: Val, smap: Val, dmap: Val) -> Val {
    let opinfo = sop.get(hd);
    let okind = al_at(opinfo, 0);
    let sn = al_at(opinfo, 1);
    let tps = al_at(opinfo, 4);
    if al_eq(okind, sym("make")) {
        let ftypes = al_at(opinfo, 3);
        let mkname = concat(xal_lean_type_ident(sn), ".mk");
        if (!(len_2 == xal_proper_list_len(ftypes))) {
            None
        } else if tps.is_none() {
            if al_truthy(&(xal_any_aval_field_guarded_p(ftypes, None, None, smap, dmap))) {
                None
            } else {
                let fkinds = xal_field_kinds_list(ftypes, smap, dmap, None);
                xal_let_ok_nil(
                    (astrs(xal_contract_call_args(args, fkinds, vt, tsigs, tenv, None)))(),
                    cons(
                        vec![sym("struct"), sn, None],
                        (if astrs.is_none() { mkname } else { concat("(", mkname, " ", xal_join(astrs, " "), ")") })
                    )
                )
            }
        } else {
            let exp_targs = if (pairp(expected_k) &&
                    al_truthy(&(xaln_tag_p(expected_k, sym("struct")))) &&
                    al_eq(head(tail(expected_k)), sn)) {
                xal_kind_targs(expected_k)
            } else {
                None
            };
            if (!exp_targs.is_none()) {
                let tp_env = xal_make_tp_env(tps, exp_targs, HashMap::new());
                if al_truthy(&(xal_any_aval_field_guarded_p(ftypes, tps, tp_env, smap, dmap))) {
                    None
                } else {
                    let fkinds = xal_field_kinds_list_in(ftypes, tp_env, smap, dmap, None);
                    xal_let_ok_nil(
                        (astrs(xal_contract_call_args(args, fkinds, vt, tsigs, tenv, None)))(),
                        {
                            let app = (if astrs.is_none() { mkname } else { concat(mkname, " ", xal_join(astrs, " ")) });
                            cons(expected_k, concat("(", app, " : ", xal_kind_lean_type(expected_k), ")"))
                        }
                    )
                }
            } else {
                let ir = xal_contract_infer_ctor_args(args, ftypes, tps, HashMap::new(), vt, tsigs, tenv, None);
                if head(ir).is_none() {
                    None
                } else {
                    let tp_env = head(tail(ir));
                    let astrs = tail(tail(ir));
                    if al_truthy(&(xal_any_aval_field_guarded_p(ftypes, tps, tp_env, smap, dmap))) {
                        None
                    } else {
                        xal_let_ok_nil(
                            (tr(xal_resolve_targs_from_map(tps, tp_env, None)))(),
                            {
                                let rk = vec![sym("struct"), sn, tr];
                                let app = (if astrs.is_none() { mkname } else { concat(mkname, " ", xal_join(astrs, " ")) });
                                cons(rk, concat("(", app, " : ", xal_kind_lean_type(rk), ")"))
                            }
                        )
                    }
                }
            }
        }
    } else if (al_eq(okind, sym("get")) && (len_2 == 1)) {
        let r0 = xal_contract_term(head(args), vt, tsigs, tenv, None);
        if (r0.is_none() ||
            (!pairp(xal_strip_utd(head(r0)))) ||
            (!(al_truthy(&(xaln_tag_p(xal_strip_utd(head(r0)), sym("struct")))))) ||
            (!(al_eq(head(tail(xal_strip_utd(head(r0)))), sn)))) {
            None
        } else {
            let tp_env = xal_make_tp_env(tps, xal_kind_targs(xal_strip_utd(head(r0))), HashMap::new());
            if al_truthy(&(xal_aval_field_guarded_p(al_at(opinfo, 3), tps, tp_env, smap, dmap))) {
                None
            } else {
                let fk0 = xal_field_type_kind_in(al_at(opinfo, 3), tp_env, smap, dmap);
                let fk = (if tps.is_none() { fk0 } else { xal_utd_kind(fk0) });
                cons(fk, concat(tail(r0), ".", xal_lean_ident(al_at(opinfo, 2))))
            }
        }
    } else if (al_eq(okind, sym("set")) && (len_2 == 2)) {
        let r0 = xal_contract_term(nth(0, args), vt, tsigs, tenv, None);
        if (r0.is_none() ||
            (!pairp(xal_strip_utd(head(r0)))) ||
            (!(al_truthy(&(xaln_tag_p(xal_strip_utd(head(r0)), sym("struct")))))) ||
            (!(al_eq(head(tail(xal_strip_utd(head(r0)))), sn)))) {
            None
        } else {
            let tp_env = xal_make_tp_env(tps, xal_kind_targs(xal_strip_utd(head(r0))), HashMap::new());
            if al_truthy(&(xal_aval_field_guarded_p(al_at(opinfo, 3), tps, tp_env, smap, dmap))) {
                None
            } else {
                let fk = xal_field_type_kind_in(al_at(opinfo, 3), tp_env, smap, dmap);
                let r1 = xal_contract_term(nth(1, args), vt, tsigs, tenv, fk);
                if ((!r1.is_none()) && al_truthy(&(xal_kind_boundary_ok_p(head(r1), fk, true)))) {
                    cons(
                        xal_strip_utd(head(r0)),
                        concat("{ ", tail(r0), " with ", xal_lean_ident(al_at(opinfo, 2)), " := ", tail(r1), " }")
                    )
                } else {
                    None
                }
            }
        }
    } else {
        None
    }
}

/// Check i64-vector operations against index, length, and element facts in contracts.
// local
fn xal_contract_term_i64_vectors(hd: Val, args: Val, len_2: Val, vt: Val, tsigs: Val, tenv: Val, expected_k: Val, vmap: Val, sop: Val, smap: Val, dmap: Val) -> Val {
    if al_truthy(&(xal_t21c_vecx_op_p(hd))) {
        xal_t21c_typed_expr(hd, args, len_2, vt, tsigs, tenv, true)
    } else if (al_eq(hd, sym("i64-vec-len")) && (len_2 == 1)) {
        let r = xal_contract_term(head(args), vt, tsigs, tenv, sym("i64vec"));
        if ((!r.is_none()) && al_truthy(&(xaln_tag_p(r, sym("i64vec"))))) {
            cons(sym("int"), concat("(aI64VecLenTyped ", tail(r), ")"))
        } else {
            None
        }
    } else if (al_eq(hd, sym("i64-vec-make")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_i64vec_safe_p(sym("i64-vec-make"), args, vt))))) {
            None
        } else {
            let r0 = xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("int"));
            let r1 = xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int"));
            if ((!r0.is_none()) &&
                (!r1.is_none()) &&
                al_truthy(&(xaln_tag_p(r0, sym("int")))) &&
                al_truthy(&(xaln_tag_p(r1, sym("int"))))) {
                cons(sym("i64vec"), concat("(aI64VecMakeTyped ", tail(r0), " ", tail(r1), ")"))
            } else {
                None
            }
        }
    } else if (al_eq(hd, sym("i64-vec-ref")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_i64vec_safe_p(sym("i64-vec-ref"), args, vt))))) {
            None
        } else {
            let r0 = xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("i64vec"));
            let r1 = xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int"));
            if ((!r0.is_none()) &&
                (!r1.is_none()) &&
                al_truthy(&(xaln_tag_p(r0, sym("i64vec")))) &&
                al_truthy(&(xaln_tag_p(r1, sym("int"))))) {
                cons(sym("int"), concat("(aI64VecRefTyped ", tail(r0), " ", tail(r1), ")"))
            } else {
                None
            }
        }
    } else if (al_eq(hd, sym("i64-vec-set")) && (len_2 == 3)) {
        if (!(al_truthy(&(xal_i64vec_safe_p(sym("i64-vec-set"), args, vt))))) {
            None
        } else {
            let r0 = xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("i64vec"));
            let r1 = xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int"));
            let r2 = xal_contract_term(nth(2, args), vt, tsigs, tenv, sym("int"));
            if ((!r0.is_none()) &&
                (!r1.is_none()) &&
                (!r2.is_none()) &&
                al_truthy(&(xaln_tag_p(r0, sym("i64vec")))) &&
                al_truthy(&(xaln_tag_p(r1, sym("int")))) &&
                al_truthy(&(xaln_tag_p(r2, sym("int"))))) {
                cons(sym("i64vec"), concat("(aI64VecSetTyped ", tail(r0), " ", tail(r1), " ", tail(r2), ")"))
            } else {
                None
            }
        }
    } else if (al_eq(hd, sym("i64-vec-sum")) && (len_2 == 1)) {
        let r = xal_contract_term(head(args), vt, tsigs, tenv, sym("i64vec"));
        if ((!r.is_none()) && al_truthy(&(xaln_tag_p(r, sym("i64vec"))))) {
            cons(sym("int"), concat("(aSumInts ", tail(r), ")"))
        } else {
            None
        }
    } else {
        xal_contract_term_f32_vectors(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, sop, smap, dmap)
    }
}

/// Check f32-vector construction and typed lane operations in contracts.
// local
fn xal_contract_term_f32_vectors(hd: Val, args: Val, len_2: Val, vt: Val, tsigs: Val, tenv: Val, expected_k: Val, vmap: Val, sop: Val, smap: Val, dmap: Val) -> Val {
    if (al_eq(hd, sym("f32-vec-len")) && (len_2 == 1)) {
        let r = xal_contract_term(head(args), vt, tsigs, tenv, sym("f32vec"));
        if ((!r.is_none()) && al_truthy(&(xaln_tag_p(r, sym("f32vec"))))) {
            cons(sym("int"), concat("(aF32VecLenTyped ", tail(r), ")"))
        } else {
            None
        }
    } else if (al_eq(hd, sym("f32-vec-make")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("f32-vec-make"), args, vt))))) {
            None
        } else {
            let r0 = xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("int"));
            let s1 = xal_contract_as_float(nth(1, args), vt, tsigs, tenv);
            if ((!r0.is_none()) && al_truthy(&(xaln_tag_p(r0, sym("int")))) && (!s1.is_none())) {
                cons(sym("f32vec"), concat("(aF32VecMakeTyped ", tail(r0), " ", s1, ")"))
            } else {
                None
            }
        }
    } else if (al_eq(hd, sym("f32-vec-from-list")) && (len_2 == 1)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("f32-vec-from-list"), args, vt))))) {
            None
        } else {
            xal_let_ok_nil(
                lr(xal_literal_list_elems(head(args)))(fr(xal_contract_float_list(lr, vt, tsigs, tenv, None))),
                cons(sym("f32vec"), concat("[", xal_join(fr, ", "), "]"))
            )
        }
    } else if (al_eq(hd, sym("f32-vec-ref")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("f32-vec-ref"), args, vt))))) {
            None
        } else {
            xaln_emit_binop(
                xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("f32vec")),
                xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int")),
                sym("f32vec"),
                sym("int"),
                sym("float"),
                "(aF32VecRefTyped "
            )
        }
    } else if (al_eq(hd, sym("f32-vec-set")) && (len_2 == 3)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("f32-vec-set"), args, vt))))) {
            None
        } else {
            let r0 = xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("f32vec"));
            let r1 = xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int"));
            let s2 = xal_contract_as_float(nth(2, args), vt, tsigs, tenv);
            if ((!r0.is_none()) &&
                (!r1.is_none()) &&
                (!s2.is_none()) &&
                al_truthy(&(xaln_tag_p(r0, sym("f32vec")))) &&
                al_truthy(&(xaln_tag_p(r1, sym("int"))))) {
                cons(sym("f32vec"), concat("(aF32VecSetTyped ", tail(r0), " ", tail(r1), " ", s2, ")"))
            } else {
                None
            }
        }
    } else if (al_eq(hd, sym("f32-vec-add")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("f32-vec-add"), args, vt))))) {
            None
        } else {
            xaln_emit_binop(
                xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("f32vec")),
                xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("f32vec")),
                sym("f32vec"),
                sym("f32vec"),
                sym("f32vec"),
                "(aF32VecAddTyped "
            )
        }
    } else if (al_eq(hd, sym("f32-vec-scale")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("f32-vec-scale"), args, vt))))) {
            None
        } else {
            let r0 = xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("f32vec"));
            let s1 = xal_contract_as_float(nth(1, args), vt, tsigs, tenv);
            if ((!r0.is_none()) && al_truthy(&(xaln_tag_p(r0, sym("f32vec")))) && (!s1.is_none())) {
                cons(sym("f32vec"), concat("(aF32VecScaleTyped ", tail(r0), " ", s1, ")"))
            } else {
                None
            }
        }
    } else if (al_eq(hd, sym("f32-vec-dot")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("f32-vec-dot"), args, vt))))) {
            None
        } else {
            xaln_emit_binop(
                xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("f32vec")),
                xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("f32vec")),
                sym("f32vec"),
                sym("f32vec"),
                sym("float"),
                "(aF32VecDotTyped "
            )
        }
    } else if (al_eq(hd, sym("f32-vec-sum")) && (len_2 == 1)) {
        let r = xal_contract_term(head(args), vt, tsigs, tenv, sym("f32vec"));
        if ((!r.is_none()) && al_truthy(&(xaln_tag_p(r, sym("f32vec"))))) {
            cons(sym("float"), concat("(aF32VecSumTyped ", tail(r), ")"))
        } else {
            None
        }
    } else {
        xal_contract_term_i32_vectors(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, sop, smap, dmap)
    }
}

/// Check signed narrow-vector operations in the contract model.
// local
fn xal_contract_term_i32_vectors(hd: Val, args: Val, len_2: Val, vt: Val, tsigs: Val, tenv: Val, expected_k: Val, vmap: Val, sop: Val, smap: Val, dmap: Val) -> Val {
    if (al_eq(hd, sym("i32-vec-len")) && (len_2 == 1)) {
        let r = xal_contract_term(head(args), vt, tsigs, tenv, sym("i32vec"));
        if ((!r.is_none()) && al_truthy(&(xaln_tag_p(r, sym("i32vec"))))) {
            cons(sym("int"), concat("(aI32VecLenTyped ", tail(r), ")"))
        } else {
            None
        }
    } else if (al_eq(hd, sym("i32-vec-make")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("i32-vec-make"), args, vt))))) {
            None
        } else {
            xaln_emit_binop(
                xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("int")),
                xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int")),
                sym("int"),
                sym("int"),
                sym("i32vec"),
                "(aI32VecMakeTyped "
            )
        }
    } else if (al_eq(hd, sym("i32-vec-from-list")) && (len_2 == 1)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("i32-vec-from-list"), args, vt))))) {
            None
        } else {
            xal_let_ok_nil(
                lr(xal_literal_list_elems(head(args)))(ir(xal_contract_int_list(lr, vt, tsigs, tenv, "aI32Wrap", None))),
                cons(sym("i32vec"), concat("[", xal_join(ir, ", "), "]"))
            )
        }
    } else if (al_eq(hd, sym("i32-vec-ref")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("i32-vec-ref"), args, vt))))) {
            None
        } else {
            xaln_emit_binop(
                xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("i32vec")),
                xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int")),
                sym("i32vec"),
                sym("int"),
                sym("int"),
                "(aI32VecRefTyped "
            )
        }
    } else if (al_eq(hd, sym("i32-vec-set")) && (len_2 == 3)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("i32-vec-set"), args, vt))))) {
            None
        } else {
            let r0 = xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("i32vec"));
            let r1 = xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int"));
            let r2 = xal_contract_term(nth(2, args), vt, tsigs, tenv, sym("int"));
            if ((!r0.is_none()) &&
                (!r1.is_none()) &&
                (!r2.is_none()) &&
                al_truthy(&(xaln_tag_p(r0, sym("i32vec")))) &&
                al_truthy(&(xaln_tag_p(r1, sym("int")))) &&
                al_truthy(&(xaln_tag_p(r2, sym("int"))))) {
                cons(sym("i32vec"), concat("(aI32VecSetTyped ", tail(r0), " ", tail(r1), " ", tail(r2), ")"))
            } else {
                None
            }
        }
    } else if (al_eq(hd, sym("i32-vec-add")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("i32-vec-add"), args, vt))))) {
            None
        } else {
            xaln_emit_binop(
                xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("i32vec")),
                xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("i32vec")),
                sym("i32vec"),
                sym("i32vec"),
                sym("i32vec"),
                "(aI32VecAddTyped "
            )
        }
    } else if (al_eq(hd, sym("i32-vec-dot")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("i32-vec-dot"), args, vt))))) {
            None
        } else {
            xaln_emit_binop(
                xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("i32vec")),
                xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("i32vec")),
                sym("i32vec"),
                sym("i32vec"),
                sym("int"),
                "(aI32VecDotTyped "
            )
        }
    } else if (al_eq(hd, sym("i32-vec-sum")) && (len_2 == 1)) {
        let r = xal_contract_term(head(args), vt, tsigs, tenv, sym("i32vec"));
        if ((!r.is_none()) && al_truthy(&(xaln_tag_p(r, sym("i32vec"))))) {
            cons(sym("int"), concat("(aSumInts ((", tail(r), ").map aI32Wrap))"))
        } else {
            None
        }
    } else {
        xal_contract_term_u8_vectors(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, sop, smap, dmap)
    }
}

/// Check byte-vector operations, including the bounded start index of a search.
// local
fn xal_contract_term_u8_vectors(hd: Val, args: Val, len_2: Val, vt: Val, tsigs: Val, tenv: Val, expected_k: Val, vmap: Val, sop: Val, smap: Val, dmap: Val) -> Val {
    if (al_eq(hd, sym("u8-vec-len")) && (len_2 == 1)) {
        let r = xal_contract_term(head(args), vt, tsigs, tenv, sym("u8vec"));
        if ((!r.is_none()) && al_truthy(&(xaln_tag_p(r, sym("u8vec"))))) {
            cons(sym("int"), concat("(aU8VecLenTyped ", tail(r), ")"))
        } else {
            None
        }
    } else if (al_eq(hd, sym("u8-vec-make")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("u8-vec-make"), args, vt))))) {
            None
        } else {
            xaln_emit_binop(
                xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("int")),
                xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int")),
                sym("int"),
                sym("int"),
                sym("u8vec"),
                "(aU8VecMakeTyped "
            )
        }
    } else if (al_eq(hd, sym("u8-vec-from-list")) && (len_2 == 1)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("u8-vec-from-list"), args, vt))))) {
            None
        } else {
            xal_let_ok_nil(
                lr(xal_literal_list_elems(head(args)))(ir(xal_contract_int_list(lr, vt, tsigs, tenv, "aU8Wrap", None))),
                cons(sym("u8vec"), concat("[", xal_join(ir, ", "), "]"))
            )
        }
    } else if (al_eq(hd, sym("u8-vec-ref")) && (len_2 == 2)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("u8-vec-ref"), args, vt))))) {
            None
        } else {
            xaln_emit_binop(
                xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("u8vec")),
                xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int")),
                sym("u8vec"),
                sym("int"),
                sym("int"),
                "(aU8VecRefTyped "
            )
        }
    } else if (al_eq(hd, sym("u8-vec-set")) && (len_2 == 3)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("u8-vec-set"), args, vt))))) {
            None
        } else {
            let r0 = xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("u8vec"));
            let r1 = xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int"));
            let r2 = xal_contract_term(nth(2, args), vt, tsigs, tenv, sym("int"));
            if ((!r0.is_none()) &&
                (!r1.is_none()) &&
                (!r2.is_none()) &&
                al_truthy(&(xaln_tag_p(r0, sym("u8vec")))) &&
                al_truthy(&(xaln_tag_p(r1, sym("int")))) &&
                al_truthy(&(xaln_tag_p(r2, sym("int"))))) {
                cons(sym("u8vec"), concat("(aU8VecSetTyped ", tail(r0), " ", tail(r1), " ", tail(r2), ")"))
            } else {
                None
            }
        }
    } else if (al_eq(hd, sym("u8-vec-find")) && (len_2 == 3)) {
        if (!(al_truthy(&(xal_vec_safe_p(sym("u8-vec-find"), args, vt))))) {
            None
        } else {
            let r0 = xal_contract_term(nth(0, args), vt, tsigs, tenv, sym("u8vec"));
            let r1 = xal_contract_term(nth(1, args), vt, tsigs, tenv, sym("int"));
            let r2 = xal_contract_term(nth(2, args), vt, tsigs, tenv, sym("int"));
            if ((!r0.is_none()) &&
                (!r1.is_none()) &&
                (!r2.is_none()) &&
                al_truthy(&(xaln_tag_p(r0, sym("u8vec")))) &&
                al_truthy(&(xaln_tag_p(r1, sym("int")))) &&
                al_truthy(&(xaln_tag_p(r2, sym("int"))))) {
                cons(sym("int"), concat("(aU8VecFindTyped ", tail(r0), " ", tail(r1), " ", tail(r2), ")"))
            } else {
                None
            }
        }
    } else if (al_eq(hd, sym("u8-vec-sum")) && (len_2 == 1)) {
        let r = xal_contract_term(head(args), vt, tsigs, tenv, sym("u8vec"));
        if ((!r.is_none()) && al_truthy(&(xaln_tag_p(r, sym("u8vec"))))) {
            cons(sym("int"), concat("(aSumInts ((", tail(r), ").map aU8Wrap))"))
        } else {
            None
        }
    } else {
        xal_contract_term_control(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, sop, smap, dmap)
    }
}

/// Lower null, lengths, branches and scoped contract bindings after primitive dispatch.
// local
fn xal_contract_term_control(hd: Val, args: Val, len_2: Val, vt: Val, tsigs: Val, tenv: Val, expected_k: Val, vmap: Val, sop: Val, smap: Val, dmap: Val) -> Val {
    if (al_eq(hd, sym("null")) && (len_2 == 1)) {
        let r = xal_contract_term(head(args), vt, tsigs, tenv, None);
        if r.is_none() {
            None
        } else if al_truthy(&(xal_list_kind_p(head(r)))) {
            cons(sym("bool"), concat("(", tail(r), ").isEmpty"))
        } else if al_truthy(&(xal_opt_kind_p(head(r)))) {
            cons(sym("bool"), concat("(", tail(r), ").isNone"))
        } else if (pairp(head(r)) && al_eq(head(head(r)), sym("rlist"))) {
            cons(sym("bool"), concat("(decide (", tail(r), " = AVal.nil))"))
        } else {
            None
        }
    } else if ((al_eq(hd, sym("length")) ||
            al_eq(hd, sym("len")) ||
            al_eq(hd, sym("string-length")) ||
            al_eq(hd, sym("vec-len"))) &&
        (len_2 == 1)) {
        let r = xal_contract_term(head(args), vt, tsigs, tenv, None);
        if r.is_none() {
            None
        } else if (al_truthy(&(xaln_tag_p(r, sym("str")))) &&
            (al_eq(hd, sym("len")) || al_eq(hd, sym("string-length")))) {
            cons(sym("int"), concat("(Int.ofNat (", tail(r), ").length)"))
        } else if (al_eq(hd, sym("vec-len")) && al_eq(head(r), sym("bvec"))) {
            cons(sym("int"), concat("(Int.ofNat (", tail(r), ").length)"))
        } else if (((al_eq(hd, sym("length")) || al_eq(hd, sym("len"))) && al_truthy(&(xal_list_kind_p(head(r))))) ||
            (al_eq(hd, sym("len")) && al_truthy(&(xal_typed_vec_len_kind_p(head(r)))))) {
            cons(sym("int"), concat("(Int.ofNat (", tail(r), ").length)"))
        } else if al_truthy(&(xal_t18_aval_kind_p(head(r)))) {
            xal_t18_expr_dispatch(hd, args, len_2, vt, tsigs, tenv, None, expected_k, true)
        } else {
            None
        }
    } else if (al_eq(hd, sym("if")) && (len_2 == 3)) {
        let cond_e = nth(0, args);
        let ov = xal_opt_if_var(cond_e, vt);
        if (!ov.is_none()) {
            let v = al_at(ov, 0);
            let ik = al_at(ov, 1);
            let null_then = al_at(ov, 2);
            let lv = xal_contract_var(v, vt);
            let e_none = (if al_truthy(&(null_then)) { nth(1, args) } else { nth(2, args) });
            let e_some = (if al_truthy(&(null_then)) { nth(2, args) } else { nth(1, args) });
            let vt_some = map_put(vt, v, ik);
            let rn0 = xal_contract_term(e_none, vt, tsigs, tenv, expected_k);
            let exp_s = (if (!expected_k.is_none()) { expected_k } else { (if rn0.is_none() { None } else { head(rn0) }) });
            let rs = xal_contract_term(e_some, vt_some, tsigs, tenv, exp_s);
            let rn = if (rn0.is_none() && (!rs.is_none()) && expected_k.is_none()) {
                xal_contract_term(e_none, vt, tsigs, tenv, head(rs))
            } else {
                rn0
            };
            if ((!rn.is_none()) && (!rs.is_none()) && (!((xal_kind_join(head(rn), head(rs))).is_none()))) {
                cons(
                    xal_kind_join(head(rn), head(rs)),
                    concat("(match ", lv, " with | none => ", tail(rn), " | some ", lv, " => ", tail(rs), ")")
                )
            } else {
                None
            }
        } else {
            let pc = xal_contract_prop(cond_e, vt, tsigs, tenv);
            let vt_t = xal_vt_add_nz_from_pred(cond_e, vt);
            let vt_f = xal_vt_add_nz_from_pred(vec![sym("not"), cond_e], vt);
            let rt0 = xal_contract_term(nth(1, args), vt_t, tsigs, tenv, expected_k);
            let exp_b = (if (!expected_k.is_none()) { expected_k } else { (if rt0.is_none() { None } else { head(rt0) }) });
            let rf = xal_contract_term(nth(2, args), vt_f, tsigs, tenv, exp_b);
            let rt = if (rt0.is_none() && (!rf.is_none()) && expected_k.is_none()) {
                xal_contract_term(nth(1, args), vt_t, tsigs, tenv, head(rf))
            } else {
                rt0
            };
            if ((!pc.is_none()) &&
                (!rt.is_none()) &&
                (!rf.is_none()) &&
                (!((xal_kind_join(head(rt), head(rf))).is_none()))) {
                cons(
                    xal_kind_join(head(rt), head(rf)),
                    concat("(if _h : ", pc, " then ", tail(rt), " else ", tail(rf), ")")
                )
            } else {
                None
            }
        }
    } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) &&
        (len_2 >= 2) &&
        al_truthy(&(xal_proper_list_p(head(args))))) {
        let seq_p = al_eq(hd, sym("let*"));
        xal_let_ok_nil(
            (info(xal_contract_let_binds(head(args), vt, tsigs, tenv, seq_p, None, None, vt)))(),
            {
                let pnames = al_at(info, 0);
                let vstrs = al_at(info, 1);
                let vt2 = al_at(info, 2);
                let rbody = xal_contract_progn_term(tail(args), vt2, tsigs, tenv, expected_k);
                if rbody.is_none() {
                    None
                } else if (al_truthy(&(seq_p)) || pnames.is_none() || tail(pnames).is_none()) {
                    cons(head(rbody), xal_typed_let_star_emit(pnames, vstrs, tail(rbody)))
                } else {
                    cons(head(rbody), xal_emit_par_let_temps(pnames, vstrs, tail(rbody), 0, None))
                }
            }
        )
    } else {
        xal_contract_term_call(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, sop, smap, dmap)
    }
}

/// Resolve a constructor, structure operation, or declared function signature in a contract.
// local
fn xal_contract_term_call(hd: Val, args: Val, len_2: Val, vt: Val, tsigs: Val, tenv: Val, expected_k: Val, vmap: Val, sop: Val, smap: Val, dmap: Val) -> Val {
    if ((!vmap.is_none()) && vmap.contains_key(hd)) {
        xal_contract_term_adt(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, smap, dmap)
    } else if ((!sop.is_none()) && sop.contains_key(hd)) {
        xal_contract_term_struct(hd, args, len_2, vt, tsigs, tenv, expected_k, sop, smap, dmap)
    } else if tsigs.contains_key(hd) {
        let sig = tsigs.get(hd);
        let rk = al_at(sig, 0);
        let pks = al_at(sig, 1);
        let pvlens = al_at(sig, 2);
        if (!(al_truthy(&(xal_call_vlens_ok_p(args, pvlens, vt, tsigs))))) {
            None
        } else {
            xal_let_ok_nil(
                (ra(xal_contract_call_args(args, pks, vt, tsigs, tenv, None)))(),
                {
                    let cname = concat(xal_lean_ident(hd), "_typed");
                    let astrs = ra;
                    cons(rk, (if astrs.is_none() { cname } else { concat("(", cname, " ", xal_join(astrs, " "), ")") }))
                }
            )
        }
    } else {
        xal_t18_expr_dispatch(hd, args, len_2, vt, tsigs, tenv, None, expected_k, true)
    }
}

/// Core contract term translator lowering arithmetic, vectors, structs, ADTs, and typed calls into Lean terms.
pub fn xal_contract_term_core(expr: Val, vt: Val, tsigs: Val, tenv: Val, expected_k: Val) -> Val {
    if numberp(expr) {
        cons(sym("int"), xal_lean_int(expr))
    } else if al_eq(expr, true) {
        cons(sym("bool"), "true")
    } else if expr.is_none() {
        if al_truthy(&(xal_opt_kind_p(expected_k))) {
            cons(expected_k, concat("(none : ", xal_kind_lean_type(expected_k), ")"))
        } else if (pairp(expected_k) && al_eq(head(expected_k), sym("rlist"))) {
            cons(expected_k, "AVal.nil")
        } else {
            cons(sym("bool"), "false")
        }
    } else if stringp(expr) {
        cons(sym("str"), xal_lean_bytes(expr))
    } else if (!xal_t12_symlit_name(expr).is_none()) {
        cons(xal_t12_symset_kind(expr), concat("(AVal.sym ", xal_lean_str(xal_t12_symlit_name(expr)), ")"))
    } else if symbolp(expr) {
        let k = vt.get(expr);
        if (!k.is_none()) {
            cons(k, xal_contract_var(expr, vt))
        } else {
            let vmap = xal_tenv_vmap(tenv);
            if ((!vmap.is_none()) && vmap.contains_key(expr) && (al_at(vmap.get(expr), 2)).is_none()) {
                let vi = vmap.get(expr);
                let tname = al_at(vi, 0);
                let vname = al_at(vi, 1);
                let tps = al_at(vi, 4);
                let cname = concat(xal_lean_type_ident(tname), ".", xal_lean_variant_ident(vname));
                if tps.is_none() {
                    cons(vec![sym("data"), tname, None], cname)
                } else if (pairp(expected_k) &&
                    al_truthy(&(xaln_tag_p(expected_k, sym("data")))) &&
                    al_eq(head(tail(expected_k)), tname)) {
                    cons(expected_k, concat("(", cname, " : ", xal_kind_lean_type(expected_k), ")"))
                } else {
                    None
                }
            } else {
                None
            }
        }
    } else if (!pairp(expr)) {
        None
    } else if (!symbolp(head(expr))) {
        None
    } else if (!al_truthy(&(xal_proper_list_p(expr)))) {
        None
    } else {
        let hd = head(expr);
        let args = tail(expr);
        let len_2 = xal_proper_list_len(args);
        let aop = xal_contract_arith_op(hd);
        let fxop = xal_fx_bin_int_fn(hd);
        let cop = xal_contract_cmp_prop_op(hd);
        let vmap = xal_tenv_vmap(tenv);
        let sop = xal_tenv_sop(tenv);
        let smap = xal_tenv_smap(tenv);
        let dmap = xal_tenv_dmap(tenv);
        if (!aop.is_none()) {
            if ((aop == "Int.fdiv") || (aop == "Int.fmod")) {
                if ((!(len_2 == 2)) || (!(al_truthy(&(xal_div_divisor_safe_p(nth(1, args), vt, None)))))) {
                    None
                } else {
                    xal_let_ok_nil(
                        (ir(xal_int_args_contract(args, vt, tsigs, tenv, None, None)))(),
                        cons(xal_int_arith_kind(head(ir)), xal_int_arith_term(aop, head(ir), tail(ir)))
                    )
                }
            } else if (len_2 == 0) {
                if (aop == "+") {
                    cons(sym("int"), "0")
                } else if (aop == "*") {
                    cons(sym("int"), "1")
                } else {
                    None
                }
            } else if (len_2 == 1) {
                let r = xal_contract_term(head(args), vt, tsigs, tenv, sym("int"));
                if (r.is_none() ||
                    (!(al_truthy(&(xaln_tag_p(r, sym("int")))) || al_truthy(&(xal_utd_int_p(head(r))))))) {
                    None
                } else if (aop == "-") {
                    cons(sym("int"), concat("(0 - ", tail(r), ")"))
                } else {
                    r
                }
            } else {
                xal_let_ok_nil(
                    (ir(xal_int_args_contract(args, vt, tsigs, tenv, None, None)))(),
                    cons(xal_int_arith_kind(head(ir)), xal_int_arith_term(aop, head(ir), tail(ir)))
                )
            }
        } else if (!fxop.is_none()) {
            if (!(al_truthy(&(xal_fix61_expr_list_p(args, vt))))) {
                None
            } else if (al_eq(hd, sym("fx-")) && (len_2 == 1)) {
                let r = xal_contract_term(head(args), vt, tsigs, tenv, sym("int"));
                if (r.is_none() || (!(al_truthy(&(xaln_tag_p(r, sym("int"))))))) {
                    None
                } else {
                    cons(sym("int"), concat("(aFxSubInt 0 ", tail(r), ")"))
                }
            } else if ((al_eq(hd, sym("fx+")) || al_eq(hd, sym("fx*"))) && (len_2 == 1)) {
                let r = xal_contract_term(head(args), vt, tsigs, tenv, sym("int"));
                if (r.is_none() || (!(al_truthy(&(xaln_tag_p(r, sym("int"))))))) {
                    None
                } else {
                    cons(sym("int"), concat("(aFxWrap ", tail(r), ")"))
                }
            } else if al_truthy(&(xal_fx_div_op_p(hd))) {
                if ((!(len_2 == 2)) || (!(al_truthy(&(xal_div_divisor_safe_p(nth(1, args), vt, true)))))) {
                    None
                } else {
                    xal_let_ok_nil(
                        (rs(xal_contract_term_list(args, vt, tsigs, tenv, sym("int"), None)))(),
                        cons(sym("int"), xal_fold_left(fxop, tail(rs), head(rs)))
                    )
                }
            } else if al_truthy(&((if al_truthy(&(xal_int_bin_only_op_p(hd))) { (len_2 == 2) } else { (len_2 >= 2) }))) {
                xal_let_ok_nil(
                    (rs(xal_contract_term_list(args, vt, tsigs, tenv, sym("int"), None)))(),
                    cons(sym("int"), xal_fold_left(fxop, tail(rs), head(rs)))
                )
            } else {
                None
            }
        } else if (!cop.is_none()) {
            let p = xal_contract_prop(expr, vt, tsigs, tenv);
            if p.is_none() {
                None
            } else {
                cons(sym("bool"), concat("(decide (", p, "))"))
            }
        } else if (al_eq(hd, sym("and")) || al_eq(hd, sym("or")) || al_eq(hd, sym("not"))) {
            let p = xal_contract_prop(expr, vt, tsigs, tenv);
            let ko = if al_eq(hd, sym("not")) {
                cons(true, vec![sym("bool")])
            } else {
                xal_contract_bool_operands(args, vt, tsigs, tenv, None)
            };
            if (p.is_none() || head(ko).is_none()) {
                None
            } else {
                cons(
                    (if al_eq(hd, sym("not")) { sym("bool") } else { xal_andor_kind(hd, tail(ko)) }),
                    concat("(decide (", p, "))")
                )
            }
        } else {
            xal_contract_term_i64_vectors(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, sop, smap, dmap)
        }
    }
}

/// Translates a list of contract predicates into Lean `Prop` strings without threading refinements between siblings.
pub fn xal_contract_prop_list(args: Val, vt: Val, tsigs: Val, tenv: Val, acc: Val) -> Val {
    if args.is_none() {
        cons(true, reverse(acc))
    } else {
        let p = xal_contract_prop(head(args), vt, tsigs, tenv);
        if p.is_none() {
            cons(None, None)
        } else {
            xal_contract_prop_list(tail(args), vt, tsigs, tenv, cons(p, acc))
        }
    }
}

/// Translates a conjunction of contract predicates left-to-right, threading earlier facts into `vt` for later conjuncts.
pub fn xal_contract_prop_and_list(args: Val, vt: Val, tsigs: Val, tenv: Val, acc: Val) -> Val {
    if args.is_none() {
        cons(true, reverse(acc))
    } else {
        let p = xal_contract_prop(head(args), vt, tsigs, tenv);
        if p.is_none() {
            cons(None, None)
        } else {
            xal_contract_prop_and_list(tail(args), xal_vt_add_nz_from_pred(head(args), vt), tsigs, tenv, cons(p, acc))
        }
    }
}

/// Emits contract `and` via nested dependent `if _h : ... then ... else False` when later clauses call typed functions.
pub fn xal_contract_prop_and_dep(args: Val, vt: Val, tsigs: Val, tenv: Val) -> Val {
    if args.is_none() {
        "True"
    } else if tail(args).is_none() {
        xal_contract_prop(head(args), vt, tsigs, tenv)
    } else {
        let p1 = xal_contract_prop(head(args), vt, tsigs, tenv);
        if p1.is_none() {
            None
        } else {
            let vt1 = xal_vt_add_nz_from_pred(head(args), vt);
            let p2 = xal_contract_prop_and_dep(tail(args), vt1, tsigs, tenv);
            if p2.is_none() {
                None
            } else {
                concat("(if _h : ", p1, " then ", p2, " else False)")
            }
        }
    }
}

/// Emits contract `or` via nested dependent `if _h : ... then True else ...` so negated earlier clauses refine later calls.
pub fn xal_contract_prop_or_dep(args: Val, vt: Val, tsigs: Val, tenv: Val) -> Val {
    if args.is_none() {
        "False"
    } else if tail(args).is_none() {
        xal_contract_prop(head(args), vt, tsigs, tenv)
    } else {
        let p1 = xal_contract_prop(head(args), vt, tsigs, tenv);
        if p1.is_none() {
            None
        } else {
            let vt1 = xal_vt_add_nz_from_pred(vec![sym("not"), head(args)], vt);
            let p2 = xal_contract_prop_or_dep(tail(args), vt1, tsigs, tenv);
            if p2.is_none() {
                None
            } else {
                concat("(if _h : ", p1, " then True else ", p2, ")")
            }
        }
    }
}

/// Translates a boolean contract formula (`requires`/`ensures`) into a Lean 4 `Prop` expression.
pub fn xal_contract_prop(expr: Val, vt: Val, tsigs: Val, tenv: Val) -> Val {
    if al_eq(expr, true) {
        "True"
    } else if expr.is_none() {
        "False"
    } else if symbolp(expr) {
        let k = vt.get(expr);
        if (al_eq(k, sym("bool")) || al_eq(k, sym("tbool"))) {
            concat(xal_contract_var(expr, vt), " = true")
        } else {
            None
        }
    } else if (!pairp(expr)) {
        None
    } else if (!symbolp(head(expr))) {
        None
    } else if (!al_truthy(&(xal_proper_list_p(expr)))) {
        None
    } else {
        let hd = head(expr);
        let args = tail(expr);
        let len_2 = xal_proper_list_len(args);
        let cop = xal_contract_cmp_prop_op(hd);
        if al_eq(hd, sym("__xal_t18_all")) {
            xal_t18_all_prop(args, vt, tsigs, tenv)
        } else if al_eq(hd, sym("__xal_t18_rec")) {
            xal_t18_rec_prop(args, vt, tsigs, tenv)
        } else if (al_eq(hd, sym("null")) && (len_2 == 1)) {
            let r = xal_contract_term(head(args), vt, tsigs, tenv, None);
            if r.is_none() {
                None
            } else if (pairp(head(r)) && al_eq(head(head(r)), sym("rlist"))) {
                concat("(", tail(r), " = AVal.nil)")
            } else if al_truthy(&(xal_list_kind_p(head(r)))) {
                concat("(", tail(r), ").isEmpty = true")
            } else if al_truthy(&(xal_opt_kind_p(head(r)))) {
                concat("(", tail(r), ").isNone = true")
            } else {
                None
            }
        } else if (!cop.is_none()) {
            if ((!(len_2 == 2)) ||
                (al_truthy(&(xal_fx_cmp_op_p(hd))) && (!(al_truthy(&(xal_fix61_expr_list_p(args, vt))))))) {
                None
            } else {
                let r0a = xal_contract_term(nth(0, args), vt, tsigs, tenv, None);
                let r1 = if (!r0a.is_none()) {
                    xal_contract_term(nth(1, args), vt, tsigs, tenv, head(r0a))
                } else {
                    xal_contract_term(nth(1, args), vt, tsigs, tenv, None)
                };
                let r0 = if (r0a.is_none() && (!r1.is_none())) {
                    xal_contract_term(nth(0, args), vt, tsigs, tenv, head(r1))
                } else {
                    r0a
                };
                if ((!r0.is_none()) &&
                    (!r1.is_none()) &&
                    al_truthy(&(if (al_eq(hd, sym("eq")) || al_eq(hd, sym("equal"))) {
                        al_or(
                            xal_t12_sym_cmp_ok_p(head(r0), head(r1)),
                            || (if (head(r0) == head(r1)) { xal_comparison_kind_p(hd, head(r0), tenv) } else { None })
                        )
                    } else {
                        al_or(
                            xal_int_operand_pair_ok_p(head(r0), head(r1), xal_fx_cmp_op_p(hd)),
                            || (if (head(r0) == head(r1)) { xal_t21a_nt_cmp_kind_p(hd, head(r0), tenv) } else { None })
                        )
                    }))) {
                    let is_fx = xal_fx_cmp_op_p(hd);
                    let s0 = if al_truthy(&(is_fx)) {
                        concat("(aFxWrap ", tail(r0), ")")
                    } else {
                        xal_t21a_nt_cmp_term(head(r0), tail(r0), tenv)
                    };
                    let s1 = if al_truthy(&(is_fx)) {
                        concat("(aFxWrap ", tail(r1), ")")
                    } else {
                        xal_t21a_nt_cmp_term(head(r1), tail(r1), tenv)
                    };
                    concat(s0, " ", cop, " ", s1)
                } else {
                    None
                }
            }
        } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) &&
            (len_2 >= 2) &&
            al_truthy(&(xal_proper_list_p(head(args))))) {
            let seq_p = al_eq(hd, sym("let*"));
            xal_let_ok_nil(
                (info(xal_contract_let_binds(head(args), vt, tsigs, tenv, seq_p, None, None, vt)))(),
                {
                    let pnames = al_at(info, 0);
                    let vstrs = al_at(info, 1);
                    let vt2 = al_at(info, 2);
                    let pbody = xal_contract_progn_prop(tail(args), vt2, tsigs, tenv);
                    if pbody.is_none() {
                        None
                    } else if (al_truthy(&(seq_p)) || pnames.is_none() || tail(pnames).is_none()) {
                        xal_typed_let_star_emit(pnames, vstrs, pbody)
                    } else {
                        xal_emit_par_let_temps(pnames, vstrs, pbody, 0, None)
                    }
                }
            )
        } else if al_eq(hd, sym("and")) {
            if (len_2 == 0) {
                "True"
            } else if (len_2 == 1) {
                xal_contract_prop(head(args), vt, tsigs, tenv)
            } else if al_truthy(&(xal_expr_has_tsigs_call_p(tail(args), tsigs))) {
                xal_contract_prop_and_dep(args, vt, tsigs, tenv)
            } else {
                xal_let_ok_nil(
                    (ps(xal_contract_prop_and_list(args, vt, tsigs, tenv, None)))(),
                    xal_fold_infix("∧", tail(ps), head(ps))
                )
            }
        } else if al_eq(hd, sym("or")) {
            if (len_2 == 0) {
                "False"
            } else if (len_2 == 1) {
                xal_contract_prop(head(args), vt, tsigs, tenv)
            } else if al_truthy(&(xal_expr_has_tsigs_call_p(tail(args), tsigs))) {
                xal_contract_prop_or_dep(args, vt, tsigs, tenv)
            } else {
                xal_let_ok_nil(
                    (ps(xal_contract_prop_list(args, vt, tsigs, tenv, None)))(),
                    xal_fold_infix("∨", tail(ps), head(ps))
                )
            }
        } else if al_eq(hd, sym("not")) {
            if (!(len_2 == 1)) {
                None
            } else {
                let p = xal_contract_prop(head(args), vt, tsigs, tenv);
                if p.is_none() {
                    None
                } else {
                    concat("(¬ (", p, "))")
                }
            }
        } else if (al_eq(hd, sym("if")) && (len_2 == 3)) {
            let cond_e = nth(0, args);
            let ov = xal_opt_if_var(cond_e, vt);
            if (!ov.is_none()) {
                let v = al_at(ov, 0);
                let ik = al_at(ov, 1);
                let null_then = al_at(ov, 2);
                let lv = xal_contract_var(v, vt);
                let e_none = (if al_truthy(&(null_then)) { nth(1, args) } else { nth(2, args) });
                let e_some = (if al_truthy(&(null_then)) { nth(2, args) } else { nth(1, args) });
                let pn = xal_contract_prop(e_none, vt, tsigs, tenv);
                let ps = xal_contract_prop(e_some, map_put(vt, v, ik), tsigs, tenv);
                if ((!pn.is_none()) && (!ps.is_none())) {
                    concat("(match ", lv, " with | none => ", pn, " | some ", lv, " => ", ps, ")")
                } else {
                    None
                }
            } else {
                let pc = xal_contract_prop(cond_e, vt, tsigs, tenv);
                let vt_t = xal_vt_add_nz_from_pred(cond_e, vt);
                let vt_f = xal_vt_add_nz_from_pred(vec![sym("not"), cond_e], vt);
                let pt = xal_contract_prop(nth(1, args), vt_t, tsigs, tenv);
                let pf = xal_contract_prop(nth(2, args), vt_f, tsigs, tenv);
                if ((!pc.is_none()) && (!pt.is_none()) && (!pf.is_none())) {
                    concat("(if _h : ", pc, " then ", pt, " else ", pf, ")")
                } else {
                    None
                }
            }
        } else {
            let rt = xal_contract_term(expr, vt, tsigs, tenv, sym("bool"));
            if al_truthy(&(xal_boolish_p(rt))) {
                concat(tail(rt), " = true")
            } else {
                None
            }
        }
    }
}

/// Emits `(_h_reqN : Prop)` hypothesis binders for a `<name>_spec` theorem while threading preconditions into `vt`.
pub fn xal_contract_req_params(reqs: Val, idx: Val, vt: Val, tsigs: Val, tenv: Val, acc: Val) -> Val {
    if reqs.is_none() {
        cons(true, reverse(acc))
    } else {
        let p = xal_contract_prop(head(reqs), vt, tsigs, tenv);
        if p.is_none() {
            cons(None, None)
        } else {
            xal_contract_req_params(tail(reqs), al_wrap((idx + 1)), xal_vt_add_nz_from_pred(head(reqs), vt), tsigs, tenv, cons(concat("(_h_req", idx.to_string(), " : ", p, ")"), acc))
        }
    }
}

/// Emits auto-discharged `(_h_reqN : Prop := by ...)` precondition binders on recursive/contracted `_typed` functions.
pub fn xal_rec_req_binders(reqs: Val, idx: Val, vt: Val, tsigs: Val, tenv: Val, acc: Val) -> Val {
    if reqs.is_none() {
        cons(true, reverse(acc))
    } else {
        let p = xal_contract_prop(head(reqs), vt, tsigs, tenv);
        if p.is_none() {
            cons(None, None)
        } else {
            xal_rec_req_binders(tail(reqs), al_wrap((idx + 1)), xal_vt_add_nz_from_pred(head(reqs), vt), tsigs, tenv, cons(concat("(_h_req", idx.to_string(), " : ", p, " := ", xal_t18_req_tac(tenv), ")"), acc))
        }
    }
}

/// Generates the ordered list of `_h_req0`, `_h_req1`, ... hypothesis names passed to a `_typed` call in its spec theorem.
pub fn xal_rec_req_names(reqs: Val, idx: Val, acc: Val) -> Val {
    if reqs.is_none() {
        reverse(acc)
    } else {
        xal_rec_req_names(tail(reqs), al_wrap((idx + 1)), cons(concat("_h_req", idx.to_string()), acc))
    }
}

/// Formats encoded Lean parameter variable names separated by spaces for function application.
pub fn xal_fmt_param_names(params: Val, acc: Val) -> Val {
    if params.is_none() {
        xal_join(reverse(acc), " ")
    } else {
        xal_fmt_param_names(tail(params), cons(xal_lean_var(head(params)), acc))
    }
}

/// Iteratively checks whether any expression in a worklist mentions a target symbol (e.g. `result` in `ensures`).
pub fn xal_expr_mentions_sym_work(work: Val, target: Val) -> Val {
    if work.is_none() {
        None
    } else {
        let cur = head(work);
        let rem = tail(work);
        if symbolp(cur) {
            if al_eq(cur, target) {
                true
            } else {
                xal_expr_mentions_sym_work(rem, target)
            }
        } else if pairp(cur) {
            xal_expr_mentions_sym_work(cons(head(cur), cons(tail(cur), rem)), target)
        } else {
            xal_expr_mentions_sym_work(rem, target)
        }
    }
}

/// Collects transitive non-recursive `_typed` callees so non-recursive spec theorems can unfold them via `dsimp only`.
pub fn xal_collect_typed_callees_loop(work: Val, cg: Val, nf: Val, tsigs: Val, visited: Val, acc: Val) -> Val {
    if work.is_none() {
        reverse(acc)
    } else {
        let cur = head(work);
        let rem = tail(work);
        if visited.contains_key(cur) {
            xal_collect_typed_callees_loop(rem, cg, nf, tsigs, visited, acc)
        } else {
            let visited1 = map_put(visited, cur, true);
            let callees = cg.get(cur);
            let work1 = xal_append_fast(callees, rem);
            let acc1 = if (tsigs.contains_key(cur) && (!nf.contains_key(cur))) {
                cons(concat(xal_lean_ident(cur), "_typed"), acc)
            } else {
                acc
            };
            xal_collect_typed_callees_loop(work1, cg, nf, tsigs, visited1, acc1)
        }
    }
}

/// Builds a chain of guarded per-callee `(try unfold <c> at *);` tactic fragments in O(N) time.
// local
fn xal_fmt_try_unfolds_loop(callees: XalStrlist, acc: Val) -> String {
    if callees.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xal_fmt_try_unfolds_loop(tail(callees), cons(concat("(try unfold ", head(callees), " at *); "), acc))
    }
}

/// Builds a chain of guarded per-callee `(try unfold <c> at *);` tactic fragments.
/// `unfold` in Lean 4 is strict and aborts when any listed identifier is absent from
/// the goal, so we must guard each callee individually (a helper called only inside
/// `(requires ...)` lives in `_h_req*` hypotheses, not the goal; `at *` reaches them).
// local
fn xal_fmt_try_unfolds(callees: XalStrlist, acc: String) -> String {
    if callees.is_none() {
        acc
    } else {
        concat(acc, xal_fmt_try_unfolds_loop(callees, None))
    }
}

/// Wave-T11 `i64 <: int` widening: reports whether any type in a list is the fix61-ranged `i64`/`fixnum`.
pub fn xal_any_i64_type_p(tys: Val) -> Val {
    if (!pairp(tys)) {
        None
    } else if al_truthy(&(xal_i64_type_p(head(tys)))) {
        true
    } else {
        xal_any_i64_type_p(tail(tys))
    }
}

/// Reports whether any type in a list is the exact arbitrary-precision `int`.
pub fn xal_any_int_exact_type_p(tys: Val) -> Val {
    if (!pairp(tys)) {
        None
    } else if al_truthy(&(xal_int_exact_type_p(head(tys)))) {
        true
    } else {
        xal_any_int_exact_type_p(tail(tys))
    }
}

/// True exactly where a function widens `i64` into an exact `int` position (an `i64` parameter together with
/// an exact `int` parameter or return type), the only signatures that need the widened fix61 range facts.
pub fn xal_widens_i64_to_int_p(ptypes: Val, ret_ty: Val) -> Val {
    if al_truthy(&(xal_any_i64_type_p(ptypes))) {
        al_or(xal_int_exact_type_p(ret_ty), || xal_any_int_exact_type_p(ptypes))
    } else {
        None
    }
}

/// Emits `(_h_fix61_N : -2^60 <= x /\ x <= 2^60-1)` hypothesis binders carrying each `i64` parameter's runtime
/// range into a `_spec` theorem, so a value widened to the exact `int` keeps its fix61 bounds.  The runtime
/// `aIn61` parameter guard rejects every out-of-range argument before the body runs, so the hypothesis holds
/// on exactly the runs the partial-correctness statement is about.
pub fn xal_fix61_spec_binders(params: Val, ptypes: Val, idx: Val, acc: Val) -> Val {
    if (params.is_none() || (!pairp(ptypes))) {
        reverse(acc)
    } else {
        let p = head(params);
        let ty = head(ptypes);
        xal_fix61_spec_binders(tail(params), tail(ptypes), al_wrap((idx + 1)), if al_truthy(&(xal_i64_type_p(ty))) {
            cons(
                concat("(_h_fix61_", idx.to_string(), " : -1152921504606846976 ≤ ", xal_lean_var(p), " ∧ ", xal_lean_var(p), " ≤ 1152921504606846975)"),
                acc
            )
        } else {
            acc
        })
    }
}

/// Emits a Lean `<name>_spec` theorem (plus `#print axioms`) proving a function's `ensures` contract under its length, record, and `requires` hypotheses.
pub fn xal_try_emit_spec_theorem(lname: Val, nm: Val, params: Val, pkinds: Val, ptypes: Val, ret_ty: Val, vfacts: Val, rfacts: Val, reqs: Val, ens: Val, ret_k: Val, vt0: Val, tsigs: Val, tenv: Val, cg: Val, nf: Val, is_rec: Val, has_reqs: Val) -> Val {
    if ens.is_none() {
        ""
    } else {
        let rparams = xal_contract_req_params(reqs, 0, vt0, tsigs, tenv, None);
        if head(rparams).is_none() {
            ""
        } else {
            let res_binder = "__xal_result";
            let let_binder = (if al_truthy(&(xal_expr_mentions_sym_work(ens, sym("result")))) { res_binder } else { "_" });
            let vt_req = xal_vt_add_nz_from_preds(reqs, vt0);
            let vt_ens = map_put(xal_vt_put_var(vt_req, sym("result"), ret_k), 8, res_binder);
            let ep_res = xal_contract_prop_list(ens, vt_ens, tsigs, tenv, None);
            if head(ep_res).is_none() {
                ""
            } else {
                let eprops = tail(ep_res);
                let ens_prop = if tail(eprops).is_none() {
                    head(eprops)
                } else {
                    xal_fold_infix("∧", tail(eprops), head(eprops))
                };
                let tpstr = xal_fmt_typed_params_loop(params, pkinds, None);
                let vlstrs = xal_vlen_spec_binders(vfacts, 0, None);
                let rcstrs = xal_t18_rec_spec_binders(rfacts, 0, None);
                let fixstrs = if (al_truthy(&(xal_widens_i64_to_int_p(ptypes, ret_ty))) ||
                        al_truthy(&(xal_t18_needs_fix61_p(ptypes, ret_ty, xal_tenv_rmap(tenv))))) {
                    xal_fix61_spec_binders(params, ptypes, 0, None)
                } else {
                    None
                };
                let rstrs = xal_append_fast(vlstrs, xal_append_fast(rcstrs, xal_append_fast(tail(rparams), fixstrs)));
                let all_binders = (if rstrs.is_none() { tpstr } else { (if (tpstr.len() == 0) { xal_join(rstrs, " ") } else { concat(tpstr, " ", xal_join(rstrs, " ")) }) });
                let pnames = xal_fmt_param_names(params, None);
                let vlnames = xal_vlen_arg_names(vfacts, 0, None);
                let rcnames = xal_t18_rec_arg_names(rfacts, 0, None);
                let reqnames = (if al_truthy(&(has_reqs)) { xal_rec_req_names(reqs, 0, None) } else { None });
                let rnames = xal_join(xal_append_fast(vlnames, xal_append_fast(rcnames, reqnames)), " ");
                let call_args = (if ((pnames.len() == 0) && (rnames.len() == 0)) { "" } else { (if (pnames.len() == 0) { rnames } else { (if (rnames.len() == 0) { pnames } else { concat(pnames, " ", rnames) }) }) });
                let call_rhs = if (call_args.len() == 0) {
                    concat(lname, "_typed")
                } else {
                    concat(lname, "_typed ", call_args)
                };
                let sig_binders = (if (all_binders.len() == 0) { "" } else { concat(" ", all_binders) });
                let unfold_callees = if (al_truthy(&(is_rec)) || cg.is_none()) {
                    vec![concat(lname, "_typed")]
                } else {
                    {
                        let c_extra = xal_collect_calls_loop(xal_append_fast(reqs, ens), tsigs, None);
                        xal_collect_typed_callees_loop(xal_append_fast(cg.get(nm), c_extra), cg, nf, tsigs, map_put(HashMap::new(), nm, true), vec![concat(lname, "_typed")])
                    }
                };
                let gargs = xal_t18_grind_args(tenv);
                let proof_tac = if al_truthy(&(is_rec)) {
                    concat("  fun_induction ", call_rhs, " <;> (try simp_all +zetaDelta) <;>\n", "    (repeat (first | rfl | omega | apply And.intro | (split <;> try dsimp only) | simp_all +zetaDelta | (simp only [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega) | (apply Int.mul_pos <;> omega) | (apply Int.mul_nonneg <;> omega) | decide | grind [", gargs, "]));\n", "    all_goals (try omega); all_goals (try (simp_all +zetaDelta; omega)); all_goals (try decide); all_goals (try grind [", gargs, "])\n")
                } else {
                    concat("  ", xal_fmt_try_unfolds(unfold_callees, ""), "\n", "    first\n", "    | rfl\n", "    | omega\n", "    | (simp only [aFxWrap, aFxModVal, aFxHalf] at *; omega)\n", "    | (simp only [aFxWrap, aFxModVal, aFxHalf]; decide)\n", "    | grind (splits := 32)\n", "    | grind [", gargs, "]\n", "    | (dsimp only; grind [aFxWrap_of_bounds, aFxWrap_aFxMulInt, aFxWrap_aFxAddInt, aFxWrap_aFxSubInt, aFxWrap_aFxDivInt, aFxAddInt, aFxSubInt, aFxMulInt_of_small])\n", "    | ((repeat (first | rfl | omega | apply And.intro | (split <;> try dsimp only) | simp_all | (simp only [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega) | (apply Int.mul_pos <;> omega) | (apply Int.mul_nonneg <;> omega) | decide | grind [", gargs, "]));\n", "       all_goals (try omega); all_goals (try (simp_all; omega)); all_goals (try decide); all_goals (try grind [", gargs, "]))\n")
                };
                concat("set_option linter.unusedSimpArgs false in\n", "theorem ", lname, "_spec", sig_binders, " :\n", "    let ", let_binder, " := ", call_rhs, "\n", "    ", ens_prop, " := by\n", proof_tac, "#print axioms ", lname, "_spec\n\n")
            }
        }
    }
}

/// Emits a `@[simp] private theorem __xal_vlen_<name>` recording the exact return length of a non-recursive length-indexed vector helper.
// local
fn xal_try_emit_vlen_theorem(lname: Val, nm: Val, params: Val, pkinds: Val, vfacts: Val, reqs: Val, ret_vlen: Val, vt0: Val, tsigs: Val, tenv: Val, cg: Val, nf: Val, has_reqs: Val) -> Val {
    let rparams = xal_contract_req_params(reqs, 0, vt0, tsigs, tenv, None);
    if head(rparams).is_none() {
        ""
    } else {
        let tpstr = xal_fmt_typed_params_loop(params, pkinds, None);
        let vlstrs = xal_vlen_spec_binders(vfacts, 0, None);
        let rstrs = xal_append_fast(vlstrs, tail(rparams));
        let all_binders = (if rstrs.is_none() { tpstr } else { (if (tpstr.len() == 0) { xal_join(rstrs, " ") } else { concat(tpstr, " ", xal_join(rstrs, " ")) }) });
        let pnames = xal_fmt_param_names(params, None);
        let vlnames = xal_vlen_arg_names(vfacts, 0, None);
        let reqnames = (if al_truthy(&(has_reqs)) { xal_rec_req_names(reqs, 0, None) } else { None });
        let rnames = xal_join(xal_append_fast(vlnames, reqnames), " ");
        let call_args = (if ((pnames.len() == 0) && (rnames.len() == 0)) { "" } else { (if (pnames.len() == 0) { rnames } else { (if (rnames.len() == 0) { pnames } else { concat(pnames, " ", rnames) }) }) });
        let call_rhs = if (call_args.len() == 0) {
            concat(lname, "_typed")
        } else {
            concat(lname, "_typed ", call_args)
        };
        let sig_binders = (if (all_binders.len() == 0) { "" } else { concat(" ", all_binders) });
        let unfold_callees = if cg.is_none() {
            vec![concat(lname, "_typed")]
        } else {
            xal_collect_typed_callees_loop(cg.get(nm), cg, nf, tsigs, map_put(HashMap::new(), nm, true), vec![concat(lname, "_typed")])
        };
        concat("set_option linter.unusedSimpArgs false in\n", "@[simp] private theorem __xal_vlen_", lname, sig_binders, " :\n", "    (", call_rhs, ").length = ", ret_vlen.to_string(), " := by\n", "  dsimp only [", xal_join(unfold_callees, ", "), "]; repeat (first | rfl | (split <;> try dsimp only) | omega | simp_all)\n\n")
    }
}

/// Translates a single `decreases` expression into a Lean well-founded termination measure (`.toNat` or `sizeOf`).
pub fn xal_dec_atom(expr: Val, vt: Val, tsigs: Val, tenv: Val) -> Val {
    let r = xal_typed_expr(expr, vt, tsigs, tenv, None, None);
    if r.is_none() {
        None
    } else {
        let k = head(r);
        let s = tail(r);
        if al_eq(k, sym("int")) {
            if numberp(expr) {
                concat("Int.toNat ", s)
            } else {
                concat(s, ".toNat")
            }
        } else if (al_eq(k, sym("i64vec")) ||
            al_eq(k, sym("i32vec")) ||
            al_eq(k, sym("u8vec")) ||
            al_eq(k, sym("f32vec")) ||
            al_eq(k, sym("f64vec")) ||
            al_eq(k, sym("bvec")) ||
            al_truthy(&(xal_list_kind_p(k))) ||
            (pairp(k) && al_truthy(&(xaln_tag_p(k, sym("data")))))) {
            concat("sizeOf ", s)
        } else {
            None
        }
    }
}

/// `(>= m 0)` obligations for every int-kinded `decreases` measure (list/vector/ADT sizes are never negative).
pub fn xal_dec_nonneg_obligations(decs: Val, vt: Val, tsigs: Val, tenv: Val, acc: Val) -> Val {
    if decs.is_none() {
        reverse(acc)
    } else {
        let r = xal_typed_expr(head(decs), vt, tsigs, tenv, None, None);
        xal_dec_nonneg_obligations(tail(decs), vt, tsigs, tenv, if ((!r.is_none()) && al_eq(head(r), sym("int"))) {
            cons(vec![sym(">="), head(decs), 0], acc)
        } else {
            acc
        })
    }
}

/// Translates all expressions in a `(decreases ...)` clause into Lean termination measure components.
pub fn xal_dec_list(decs: Val, vt: Val, tsigs: Val, tenv: Val, acc: Val) -> Val {
    if decs.is_none() {
        cons(true, reverse(acc))
    } else {
        let a = xal_dec_atom(head(decs), vt, tsigs, tenv);
        if a.is_none() {
            cons(None, None)
        } else {
            xal_dec_list(tail(decs), vt, tsigs, tenv, cons(a, acc))
        }
    }
}

/// Emits Lean `termination_by` and `decreasing_by` clauses from a function's `decreases` measure expressions.
pub fn xal_emit_termination_by(decs: Val, vt: Val, tsigs: Val, tenv: Val) -> Val {
    xal_let_ok_nil(
        (ms(xal_dec_list(decs, vt, tsigs, tenv, None)))(),
        if ms.is_none() {
            None
        } else {
            {
                let meas = (if tail(ms).is_none() { head(ms) } else { concat("(", xal_join(ms, ", "), ")") });
                concat("\ntermination_by ", meas, "\ndecreasing_by all_goals (try simp_wf); first | omega | simp_all | (simp_all; omega)")
            }
        }
    )
}

/// Checks whether any parameter has an inductive `data` type, enabling structural recursion without `decreases`.
pub fn xal_has_data_param_p(pkinds: Val) -> Val {
    if pkinds.is_none() {
        None
    } else {
        let k = head(pkinds);
        if (pairp(k) && al_truthy(&(xaln_tag_p(k, sym("data"))))) {
            true
        } else {
            xal_has_data_param_p(tail(pkinds))
        }
    }
}

/// Removes a list of shadowed type-parameter symbols from a struct/data declaration map.
pub fn xal_map_del_syms(m: Val, syms: Val) -> Val {
    if (syms.is_none() || m.is_none()) {
        m
    } else {
        xal_map_del_syms((if m.contains_key(head(syms)) { map_del(m, head(syms)) } else { m }), tail(syms))
    }
}

/// Extracts a `{fn-sym -> (ret-len . param-vlens)}` map from `tsigs` for return-length propagation in `vt` key 14.
// local
fn xal_tsigs_ret_vlens_loop(ks: Val, tsigs: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let sig = tsigs.get(k);
        let vl = al_at(sig, 3);
        xal_tsigs_ret_vlens_loop(tail(ks), tsigs, (if vl.is_none() { acc } else { map_put(acc, k, cons(vl, al_at(sig, 2))) }))
    }
}

/// Extracts the set of `tsigs` functions declared to return `i64` for `vt` key 15: their results are runtime
/// range-guarded fixnums, so an `fx*` operand may be a call to one.  A function declared `-> int` shares the
/// `'int` KIND but returns an EXACT integer with no 61-bit guard, so entry 4 of its signature marks it exact
/// and it is excluded here.
// local
fn xal_tsigs_fix61_fns_loop(ks: Val, tsigs: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let sig = tsigs.get(k);
        xal_tsigs_fix61_fns_loop(tail(ks), tsigs, if (al_eq(al_at(sig, 0), sym("int")) && (!al_truthy(&(xal_tsig_ret_exact_p(sig))))) {
            map_put(acc, k, true)
        } else {
            acc
        })
    }
}

/// True when a `tsigs` entry records an exact arbitrary-precision `int` return type.
// local
fn xal_tsig_ret_exact_p(sig: Val) -> Val {
    ((sig.len() >= 5) && (!((al_at(sig, 4)).is_none())))
}

/// Build the `(fn-vlens . fn-fix61)` incremental cache once from an existing `tsigs` map.
// local
fn xal_tsigs_make_cache(tsigs: Val) -> Val {
    if (tsigs.is_none() || (tsigs.len() == 0)) {
        cons(HashMap::new(), HashMap::new())
    } else {
        let ks = map_keys(tsigs);
        cons(
            xal_tsigs_ret_vlens_loop(ks, tsigs, HashMap::new()),
            xal_tsigs_fix61_fns_loop(ks, tsigs, HashMap::new())
        )
    }
}

/// Update the `(fn-vlens . fn-fix61)` cache in O(1) when one new typed signature is registered.
// local
fn xal_tsigs_cache_add(cache: Val, nm: Val, sig: Val) -> Val {
    let vl = al_at(sig, 3);
    let vlens = (if vl.is_none() { head(cache) } else { map_put(head(cache), nm, cons(vl, al_at(sig, 2))) });
    let fix61 = if (al_eq(al_at(sig, 0), sym("int")) && (!al_truthy(&(xal_tsig_ret_exact_p(sig))))) {
        map_put(tail(cache), nm, true)
    } else {
        tail(cache)
    };
    cons(vlens, fix61)
}

/// Emits a native `<name>_typed` companion using pre-indexed `tcache = (fn-vlens . fn-fix61)` in O(1) per defun.
// local
fn xal_try_emit_typed_defun_c(d: Val, tsigs: Val, tcache: Val, tenv: Val, cg: Val, nf: Val, is_rec: Val, in_mutual: Val) -> Val {
    let nm = al_at(d, 0);
    let lname = xal_lean_ident(nm);
    let params = al_at(d, 1);
    let body = al_at(d, 2);
    let ptypes = al_at(d, 3);
    let ret_ty = al_at(d, 4);
    let reqs = al_at(d, 6);
    let ens = al_at(d, 7);
    let decs = al_at(d, 8);
    let fn_tparams = al_at(d, 12);
    let has_ens = (!ens.is_none());
    let has_contract = if (!reqs.is_none()) {
        true
    } else {
        (if al_truthy(&(has_ens)) { has_ens } else { (!decs.is_none()) })
    };
    let fail_msg = concat("Lean verify error: cannot extract contract for ", nm.to_string());
    let smap = xal_map_del_syms(xal_tenv_smap(tenv), fn_tparams);
    let dmap = xal_map_del_syms(xal_tenv_dmap(tenv), fn_tparams);
    let tenv1 = if fn_tparams.is_none() {
        tenv
    } else {
        vec![smap, dmap, xal_tenv_vmap(tenv), xal_tenv_sop(tenv), None, xal_tenv_rmap(tenv)]
    };
    let ret_k = if ((!fn_tparams.is_none()) && (!al_truthy(&(has_contract)))) {
        None
    } else {
        xal_type_kind(ret_ty, smap, dmap)
    };
    if (ret_k.is_none() || body.is_none() || (al_truthy(&(is_rec)) && al_truthy(&(in_mutual)))) {
        if al_truthy(&(has_contract)) {
            vec![None, fail_msg, tsigs]
        } else {
            vec![true, "", tsigs]
        }
    } else {
        let pks_res = xal_typed_param_kinds(ptypes, smap, dmap, None);
        if head(pks_res).is_none() {
            if al_truthy(&(has_contract)) {
                vec![None, fail_msg, tsigs]
            } else {
                vec![true, "", tsigs]
            }
        } else {
            let pkinds = tail(pks_res);
            let rec_ok = if (!al_truthy(&(is_rec))) {
                true
            } else {
                (if (!decs.is_none()) { true } else { xal_has_data_param_p(pkinds) })
            };
            if (!al_truthy(&(rec_ok))) {
                if al_truthy(&(has_contract)) {
                    vec![None, fail_msg, tsigs]
                } else {
                    vec![true, "", tsigs]
                }
            } else {
                let allow_big = if pairp(ret_k) {
                    if al_truthy(&(xaln_tag_p(ret_k, sym("struct")))) {
                        (!al_truthy(&(xal_mv_all_i64_p(ptypes))))
                    } else {
                        None
                    }
                } else {
                    None
                };
                let vfacts = xal_vlen_param_facts(params, ptypes, None);
                let rfacts = xal_t18_rec_param_facts(params, ptypes, xal_tenv_rmap(tenv1), None);
                let param_vlens = xal_param_vlens_list(ptypes, None);
                let ret_vlen = xal_packed_vec_type_len(ret_ty);
                let fn_vlens = (if tcache.is_none() { HashMap::new() } else { head(tcache) });
                let fn_fix61 = (if (tcache.is_none() || (!allow_big.is_none())) { HashMap::new() } else { tail(tcache) });
                let vt0a = xal_vt_mark_vlen_params(
                    vfacts,
                    xal_typed_bind_vars(params, pkinds, ptypes, HashMap::new(), allow_big)
                );
                let vt0b = (if (fn_vlens.len() == 0) { vt0a } else { map_put(vt0a, 14, fn_vlens) });
                let vt0 = (if (fn_fix61.len() == 0) { vt0b } else { map_put(vt0b, 15, fn_fix61) });
                let has_reqs = (!reqs.is_none());
                let rr_res = if al_truthy(&(has_reqs)) {
                    xal_rec_req_binders(reqs, 0, vt0, tsigs, tenv1, None)
                } else {
                    cons(true, None)
                };
                if head(rr_res).is_none() {
                    if al_truthy(&(has_contract)) {
                        vec![None, fail_msg, tsigs]
                    } else {
                        vec![true, "", tsigs]
                    }
                } else {
                    let vt = xal_vt_add_nz_from_preds(reqs, vt0);
                    let tsigs_body = map_put(tsigs, nm, vec![ret_k, pkinds, param_vlens, ret_vlen, xal_int_exact_type_p(ret_ty)]);
                    let bres = xal_typed_progn(body, vt, tsigs_body, tenv1, ret_k);
                    if (bres.is_none() ||
                        (!(al_truthy(&(xal_kind_boundary_ok_p(head(bres), ret_k, None))))) ||
                        ((!ret_vlen.is_none()) && (!(xal_progn_exact_vec_len(body, vt, tsigs_body) == ret_vlen)))) {
                        if al_truthy(&(has_contract)) {
                            vec![None, fail_msg, tsigs]
                        } else {
                            vec![true, "", tsigs]
                        }
                    } else {
                        let measure = (if decs.is_none() { "" } else { xal_emit_termination_by(decs, vt, tsigs_body, tenv1) });
                        let term_str = (if al_truthy(&(is_rec)) { measure } else { "" });
                        if measure.is_none() {
                            if al_truthy(&(has_contract)) {
                                vec![None, fail_msg, tsigs]
                            } else {
                                vec![true, "", tsigs]
                            }
                        } else {
                            let tpstr = xal_fmt_typed_params_loop(params, pkinds, None);
                            let vlstrs = xal_vlen_typed_binders(vfacts, 0, None);
                            let rcstrs = xal_t18_rec_typed_binders(rfacts, 0, tenv1, None);
                            let rrstrs = xal_append_fast(vlstrs, xal_append_fast(rcstrs, tail(rr_res)));
                            let all_pstr = (if rrstrs.is_none() { tpstr } else { (if (tpstr.len() == 0) { xal_join(rrstrs, " ") } else { concat(tpstr, " ", xal_join(rrstrs, " ")) }) });
                            let rstr = xal_kind_lean_type(ret_k);
                            let emit_body = tail(bres);
                            let mens = xal_dec_nonneg_obligations(decs, vt0, tsigs_body, tenv1, None);
                            let spec_ens = xal_append_fast(ens, mens);
                            let single_inv = if mens.is_none() {
                                if (xal_proper_list_len(ens) == 1) {
                                    (if pairp(head(ens)) { xal_t18_contract_head_p(head(head(ens))) } else { None })
                                } else {
                                    None
                                }
                            } else {
                                None
                            };
                            let inv_thm = if ((!al_truthy(&(is_rec))) &&
                                    (!(al_truthy(&(xal_str_contains_p(emit_body, "aVecSetChecked"))))) &&
                                    (!(al_truthy(&(xal_str_contains_p(emit_body, "aMapPutChecked"))))) &&
                                    (!al_truthy(&(xal_t21c_checked_body_p(emit_body))))) {
                                xal_t18_emit_inv_theorem(
                                    lname,
                                    params,
                                    pkinds,
                                    ptypes,
                                    ret_ty,
                                    ret_k,
                                    vfacts,
                                    rfacts,
                                    reqs,
                                    vt0,
                                    tsigs_body,
                                    tenv1,
                                    has_reqs,
                                    single_inv
                                )
                            } else {
                                ""
                            };
                            let tsimp_attr = if ((!al_truthy(&(is_rec))) &&
                                    (emit_body.len() < 512) &&
                                    (inv_thm.len() == 0) &&
                                    (!(al_truthy(&(xal_str_contains_p(emit_body, "aVecSetChecked"))))) &&
                                    (!(al_truthy(&(xal_str_contains_p(emit_body, "aMapPutChecked"))))) &&
                                    (!al_truthy(&(xal_t21c_checked_body_p(emit_body))))) {
                                "@[simp] "
                            } else {
                                ""
                            };
                            let tdef = if (all_pstr.len() == 0) {
                                concat(tsimp_attr, "def ", lname, "_typed : ", rstr, " :=\n  ", emit_body, term_str, "\n\n")
                            } else {
                                concat(tsimp_attr, "def ", lname, "_typed ", all_pstr, " : ", rstr, " :=\n  ", emit_body, term_str, "\n\n")
                            };
                            let vlen_thm = if ((!al_truthy(&(is_rec))) && (!al_truthy(&(has_reqs))) && (!ret_vlen.is_none())) {
                                xal_try_emit_vlen_theorem(lname, nm, params, pkinds, vfacts, reqs, ret_vlen, vt0, tsigs_body, tenv1, cg, nf, has_reqs)
                            } else {
                                ""
                            };
                            let spec_thm = xal_try_emit_spec_theorem(lname, nm, params, pkinds, ptypes, ret_ty, vfacts, rfacts, reqs, spec_ens, ret_k, vt0, tsigs_body, tenv1, cg, nf, is_rec, has_reqs);
                            let tsigs_out = if ((!ret_vlen.is_none()) && (vlen_thm.len() == 0)) {
                                map_put(tsigs, nm, vec![ret_k, pkinds, param_vlens, None])
                            } else {
                                tsigs_body
                            };
                            if ((!spec_ens.is_none()) && (spec_thm.len() == 0)) {
                                vec![None, fail_msg, tsigs]
                            } else {
                                vec![true, concat(tdef, vlen_thm, spec_thm, inv_thm), tsigs_out]
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Emits a native `<name>_typed` companion (and optional `<name>_spec` theorem); fails closed if a contracted fn cannot lower.
pub fn xal_try_emit_typed_defun(d: Val, tsigs: Val, tenv: Val, cg: Val, nf: Val, is_rec: Val, in_mutual: Val) -> Val {
    xal_try_emit_typed_defun_c(d, tsigs, xal_tsigs_make_cache(tsigs), tenv, cg, nf, is_rec, in_mutual)
}

/// Attaches (or clears) a declaration's generic type-parameter list in `tenv` so only in-scope type params skip guards.
pub fn xal_tenv_with_tparams(tenv: Val, tps: Val) -> Val {
    if tenv.is_none() {
        None
    } else {
        vec![al_at(tenv, 0), al_at(tenv, 1), al_at(tenv, 2), al_at(tenv, 3), tps, xal_tenv_rmap(tenv)]
    }
}

/// Emits a non-recursive `AVal` function plus optional `_int`, `_typed`, and `_spec` companions using cached `tcache`.
// local
fn xal_emit_nonfuel_defun_c(d: Val, nf: Val, tsigs: Val, tcache: Val, tenv: Val, cg: Val) -> Val {
    let tres = xal_try_emit_typed_defun_c(d, tsigs, tcache, tenv, cg, nf, None, None);
    if (al_at(tres, 0)).is_none() {
        tres
    } else {
        let nm = al_at(d, 0);
        let lname = xal_lean_ident(nm);
        let params = al_at(d, 1);
        let body = al_at(d, 2);
        let smap = xal_tenv_smap(tenv);
        let dmap = xal_tenv_dmap(tenv);
        let tenv_fn = xal_tenv_with_tparams(tenv, al_at(d, 12));
        let doc = xal_emit_defun_doc(d, smap, dmap);
        let pstr = xal_fmt_params_loop(params, "AVal", None);
        let bstr = xal_fn_i64_guard(d, xal_emit_progn(body, nf, None, tenv_fn, params), tenv_fn);
        let head_2 = concat(doc, if (pstr.len() == 0) {
            concat("def ", lname, " : AVal :=\n  ", bstr, "\n\n")
        } else {
            concat("def ", lname, " ", pstr, " : AVal :=\n  ", bstr, "\n\n")
        });
        let ihead = if al_truthy(&(xal_defun_pure_int_p(d))) {
            {
                let ipstr = xal_fmt_params_loop(params, "Int", None);
                let ibstr = xal_emit_int_expr(head(body));
                if (ipstr.len() == 0) {
                    concat("def ", lname, "_int : Int :=\n  ", ibstr, "\n\n")
                } else {
                    concat("def ", lname, "_int ", ipstr, " : Int :=\n  ", ibstr, "\n\n")
                }
            }
        } else {
            ""
        };
        vec![true, concat(head_2, ihead, al_at(tres, 1)), al_at(tres, 2)]
    }
}

/// Emits a non-recursive `AVal` function (with AOT-faithful guards) plus optional `_int`, `_typed`, and `_spec` companions.
pub fn xal_emit_nonfuel_defun(d: Val, nf: Val, tsigs: Val, tenv: Val, cg: Val) -> Val {
    xal_emit_nonfuel_defun_c(d, nf, tsigs, xal_tsigs_make_cache(tsigs), tenv, cg)
}

/// Emits a fuel-indexed recursive `AVal` function matching `fuel` (`0 => AVal.nil | fuel + 1 => ...`) for a `mutual` block.
pub fn xal_emit_mutual_defun(d: Val, nf: Val, tenv: Val) -> Val {
    let nm = al_at(d, 0);
    let lname = xal_lean_ident(nm);
    let params = al_at(d, 1);
    let body = al_at(d, 2);
    let smap = xal_tenv_smap(tenv);
    let dmap = xal_tenv_dmap(tenv);
    let tenv_fn = xal_tenv_with_tparams(tenv, al_at(d, 12));
    let doc = xal_emit_defun_doc(d, smap, dmap);
    let pstr = xal_fmt_params_loop(params, "AVal", None);
    let bstr = xal_fn_i64_guard(d, xal_emit_progn(body, nf, None, tenv_fn, params), tenv_fn);
    let sig = (if (pstr.len() == 0) { "(fuel : Nat)" } else { concat("(fuel : Nat) ", pstr) });
    concat(doc, "def ", lname, " ", sig, " : AVal :=\n", "  match fuel with\n", "  | 0 => AVal.nil\n", "  | fuel + 1 =>\n", "    ", bstr, "\n\n")
}

/// Emits a non-cyclic `AVal` wrapper function that forwards `(fuel : Nat)` to recursive callees without decrementing it.
pub fn xal_emit_wrapper_defun(d: Val, nf: Val, tenv: Val) -> Val {
    let nm = al_at(d, 0);
    let lname = xal_lean_ident(nm);
    let params = al_at(d, 1);
    let body = al_at(d, 2);
    let smap = xal_tenv_smap(tenv);
    let dmap = xal_tenv_dmap(tenv);
    let tenv_fn = xal_tenv_with_tparams(tenv, al_at(d, 12));
    let doc = xal_emit_defun_doc(d, smap, dmap);
    let pstr = xal_fmt_params_loop(params, "AVal", None);
    let bstr = xal_fn_i64_guard(d, xal_emit_progn(body, nf, None, tenv_fn, params), tenv_fn);
    let sig = (if (pstr.len() == 0) { "(fuel : Nat)" } else { concat("(fuel : Nat) ", pstr) });
    concat(doc, "def ", lname, " ", sig, " : AVal :=\n  ", bstr, "\n\n")
}

/// Emit one non-fuel Lean definition inside a scratch arena using cached `tcache`.
// local
fn xal_emit_nonfuel_defun_arena_c(d: Val, nf: Val, tsigs: Val, tcache: Val, tenv: Val, cg: Val) -> Val {
    {
        // with-arena
        let res = xal_emit_nonfuel_defun_c(d, nf, tsigs, tcache, tenv, cg);
        if (al_at(res, 0)).is_none() {
            vec![None, al_at(res, 1), None]
        } else {
            let nm = al_at(d, 0);
            let ts2 = al_at(res, 2);
            let sig = (if ((!(al_eq(ts2, tsigs))) && ts2.contains_key(nm)) { cons(nm, ts2.get(nm)) } else { None });
            vec![true, al_at(res, 1), sig]
        }
    }
}

/// Emit one non-fuel Lean definition inside a scratch arena and return its Lean text plus any newly registered typed signature entry.
pub fn xal_emit_nonfuel_defun_arena(d: Val, nf: Val, tsigs: Val, tenv: Val, cg: Val) -> Val {
    xal_emit_nonfuel_defun_arena_c(d, nf, tsigs, xal_tsigs_make_cache(tsigs), tenv, cg)
}

/// Thread `tcache` across non-fuel defuns so `fn-vlens` and `fn-fix61` update in O(1) per defun.
// local
fn xal_emit_nonfuel_defuns_loop_c(defuns: Val, nf: Val, tsigs: Val, tcache: Val, tenv: Val, cg: Val, acc: Val) -> Val {
    if defuns.is_none() {
        vec![true, bytes_concat(reverse(acc)), tsigs]
    } else {
        let res = xal_emit_nonfuel_defun_arena_c(head(defuns), nf, tsigs, tcache, tenv, cg);
        if (al_at(res, 0)).is_none() {
            vec![None, al_at(res, 1), tsigs]
        } else {
            let sig = al_at(res, 2);
            let tsigs2 = (if sig.is_none() { tsigs } else { map_put(tsigs, head(sig), tail(sig)) });
            let tcache2 = (if sig.is_none() { tcache } else { xal_tsigs_cache_add(tcache, head(sig), tail(sig)) });
            xal_emit_nonfuel_defuns_loop_c(tail(defuns), nf, tsigs2, tcache2, tenv, cg, cons(al_at(res, 1), acc))
        }
    }
}

/// Emits all acyclic non-fuel definitions in topological order while accumulating typed signatures in `tsigs`.
pub fn xal_emit_nonfuel_defuns_loop(defuns: Val, nf: Val, tsigs: Val, tenv: Val, cg: Val, acc: Val) -> Val {
    xal_emit_nonfuel_defuns_loop_c(defuns, nf, tsigs, xal_tsigs_make_cache(tsigs), tenv, cg, acc)
}

/// Emits either a mutual-block (`kind=2`) or wrapper-block list of fuel-indexed `AVal` functions.
pub fn xal_emit_defuns_loop(defuns: Val, kind: Val, nf: Val, tenv: Val, acc: Val) -> Val {
    if defuns.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let s = {
            match kind {
                2 => {
                    xal_emit_mutual_defun(head(defuns), nf, tenv)
                }
                _ => {
                    xal_emit_wrapper_defun(head(defuns), nf, tenv)
                }
            }
        };
        xal_emit_defuns_loop(tail(defuns), kind, nf, tenv, cons(s, acc))
    }
}

/// Attempt typed Lean emission for a recursive or mutual function inside a scratch arena using cached `tcache`.
// local
fn xal_emit_rec_typed_arena_c(d: Val, cyc: Val, cg: Val, nf: Val, tsigs: Val, tcache: Val, tenv: Val) -> Val {
    {
        // with-arena
        let nm = al_at(d, 0);
        let is_rec = cyc.contains_key(nm);
        let in_mut = al_eq(cyc.get(nm), sym("mutual"));
        let res = xal_try_emit_typed_defun_c(d, tsigs, tcache, tenv, cg, nf, is_rec, in_mut);
        if (al_at(res, 0)).is_none() {
            vec![None, al_at(res, 1), None]
        } else {
            let ts2 = al_at(res, 2);
            let sig = (if ((!(al_eq(ts2, tsigs))) && ts2.contains_key(nm)) { cons(nm, ts2.get(nm)) } else { None });
            vec![true, al_at(res, 1), sig]
        }
    }
}

/// Attempt typed Lean emission for a recursive or mutual function inside a scratch arena, returning its Lean text and newly registered signature if accepted.
pub fn xal_emit_rec_typed_arena(d: Val, cyc: Val, cg: Val, nf: Val, tsigs: Val, tenv: Val) -> Val {
    xal_emit_rec_typed_arena_c(d, cyc, cg, nf, tsigs, xal_tsigs_make_cache(tsigs), tenv)
}

/// Thread `tcache` across fuel-indexed defuns so `fn-vlens` and `fn-fix61` update in O(1) per defun.
// local
fn xal_emit_rec_typed_loop_c(defuns: Val, cyc: Val, cg: Val, nf: Val, tsigs: Val, tcache: Val, tenv: Val, acc: Val) -> Val {
    if defuns.is_none() {
        vec![true, bytes_concat(reverse(acc)), tsigs]
    } else {
        let res = xal_emit_rec_typed_arena_c(head(defuns), cyc, cg, nf, tsigs, tcache, tenv);
        if (al_at(res, 0)).is_none() {
            vec![None, al_at(res, 1), tsigs]
        } else {
            let sig = al_at(res, 2);
            let tsigs2 = (if sig.is_none() { tsigs } else { map_put(tsigs, head(sig), tail(sig)) });
            let tcache2 = (if sig.is_none() { tcache } else { xal_tsigs_cache_add(tcache, head(sig), tail(sig)) });
            xal_emit_rec_typed_loop_c(tail(defuns), cyc, cg, nf, tsigs2, tcache2, tenv, cons(al_at(res, 1), acc))
        }
    }
}

/// Attempts to emit native `_typed` companions and `_spec` theorems for fuel-indexed functions (via `decreases` or structural ADT).
pub fn xal_emit_rec_typed_loop(defuns: Val, cyc: Val, cg: Val, nf: Val, tsigs: Val, tenv: Val, acc: Val) -> Val {
    xal_emit_rec_typed_loop_c(defuns, cyc, cg, nf, tsigs, xal_tsigs_make_cache(tsigs), tenv, acc)
}

/// Law / verify-theorem emission
/// Checks whether both sides of a `law`/`verify-theorem` stay within pure-Int arithmetic to select `Int` vs `AVal` binders.
pub fn xal_law_is_int_p(vars: Val, lhs: Val, rhs: Val) -> Val {
    if al_truthy(&(xal_pure_int_expr_p(lhs, vars))) {
        xal_pure_int_expr_p(rhs, vars)
    } else {
        None
    }
}

/// Collects transitive non-fuel user-defined function names called by a law so Lean's `simp` can unfold them safely.
pub fn xal_law_callees_bfs(work: Val, cg: Val, nf: Val, seen: Val, acc: Val) -> Val {
    if work.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(work);
        let rem = tail(work);
        if (seen.contains_key(fn_) || nf.contains_key(fn_)) {
            xal_law_callees_bfs(rem, cg, nf, seen, acc)
        } else {
            let next = cg.get(fn_);
            xal_law_callees_bfs(xal_rev_append(next, rem), cg, nf, map_put(seen, fn_, true), cons(xal_lean_ident(fn_), acc))
        }
    }
}

/// Emits a `theorem law_<name>` equality proof (with `#print axioms`) over either unboxed `Int` or `AVal` parameters.
pub fn xal_emit_law(form: Val, nf: Val, def_map: Val, cg: Val, tenv: Val) -> Val {
    let lname = xal_lean_ident(nth(1, form));
    let vars = nth(2, form);
    let lhs = nth(3, form);
    let rhs = nth(4, form);
    let is_int = if al_truthy(&(xal_proper_list_p(vars))) {
        (if al_truthy(&(xal_all_symbols_p(vars))) { xal_law_is_int_p(vars, lhs, rhs) } else { None })
    } else {
        None
    };
    if al_truthy(&(is_int)) {
        let pstr = xal_fmt_params_loop(vars, "Int", None);
        let lstr = xal_emit_expr(lhs, nf, vars, tenv, vars);
        let rstr = xal_emit_expr(rhs, nf, vars, tenv, vars);
        concat("set_option linter.unusedSimpArgs false in\n", "theorem law_", lname, " ", pstr, " :\n", "    ", lstr, " = ", rstr, " := by\n", "  first\n", "  | simp [Int.mul_add, Int.add_mul, Int.add_assoc, Int.add_comm, Int.mul_comm, Int.mul_assoc]\n", "  | (simp; omega)\n", "#print axioms law_", lname, "\n\n")
    } else {
        let pstr = xal_fmt_params_loop(vars, "AVal", None);
        let lstr = xal_emit_expr(lhs, nf, None, tenv, vars);
        let rstr = xal_emit_expr(rhs, nf, None, tenv, vars);
        let direct = xal_collect_calls_loop(vec![lhs, rhs], def_map, None);
        let unfolds = if direct.is_none() {
            None
        } else {
            xal_law_callees_bfs(direct, cg, nf, HashMap::new(), None)
        };
        if unfolds.is_none() {
            concat("theorem law_", lname, " ", pstr, " :\n", "    ", lstr, " = ", rstr, " := by\n", "  simp\n", "#print axioms law_", lname, "\n\n")
        } else {
            concat("set_option linter.unusedSimpArgs false in\n", "theorem law_", lname, " ", pstr, " :\n", "    ", lstr, " = ", rstr, " := by\n", "  simp [", xal_join(unfolds, ", "), "]\n", "#print axioms law_", lname, "\n\n")
        }
    }
}

/// Emits Lean theorem blocks for all collected `law`, `bidi-law`, and `verify-theorem` declarations.
pub fn xal_emit_laws_loop(laws: Val, nf: Val, def_map: Val, cg: Val, tenv: Val, acc: Val) -> Val {
    if laws.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xal_emit_laws_loop(tail(laws), nf, def_map, cg, tenv, cons(xal_emit_law(head(laws), nf, def_map, cg, tenv), acc))
    }
}

/// Partitions functions into non-fuel, mutual-fuel, and wrapper-fuel buckets for Lean emission ordering.
pub fn xal_split_defuns_loop(defuns: Val, nf: Val, mut_: Val, nonf: Val, mutf: Val, wrapf: Val) -> Val {
    if defuns.is_none() {
        (reverse(nonf), reverse(mutf), reverse(wrapf))
    } else {
        let d = head(defuns);
        let nm = al_at(d, 0);
        if (!nf.contains_key(nm)) {
            xal_split_defuns_loop(tail(defuns), nf, mut_, cons(d, nonf), mutf, wrapf)
        } else if mut_.contains_key(nm) {
            xal_split_defuns_loop(tail(defuns), nf, mut_, nonf, cons(d, mutf), wrapf)
        } else {
            xal_split_defuns_loop(tail(defuns), nf, mut_, nonf, mutf, cons(d, wrapf))
        }
    }
}

/// F6 Audit Validation: Duplicate Match Pattern Vars & Post-Sanitization Identifier Collisions
/// Validates each arm of an `(or ...)` pattern independently against outer pattern variables for duplicates.
pub fn xal_check_dup_pvars_or(arms: Val, seen: Val, vmap: Val, smap: Val) -> Val {
    if arms.is_none() {
        cons(true, seen)
    } else {
        xal_let_ok(
            (r(xal_check_dup_pvars_pat(head(arms), seen, vmap, smap)))(),
            xal_check_dup_pvars_or(tail(arms), seen, vmap, smap)
        )
    }
}

/// Collects the variables one `or` alternative binds (a nested `or` contributes its first alternative), mirroring
/// the compiler's binder-consistency rule.
pub fn xal_or_alt_vars(pat: Val, vmap: Val, acc: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || stringp(pat)) {
        acc
    } else if symbolp(pat) {
        if (al_eq(pat, sym("_")) ||
            ((!vmap.is_none()) && vmap.contains_key(pat) && (al_at(vmap.get(pat), 2)).is_none())) {
            acc
        } else {
            map_put(acc, pat, true)
        }
    } else if (pairp(pat) && al_truthy(&(xal_proper_list_p(pat))) && symbolp(head(pat))) {
        if (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit"))) {
            acc
        } else if al_eq(head(pat), sym("or")) {
            if pairp(tail(pat)) {
                xal_or_alt_vars(head(tail(pat)), vmap, acc)
            } else {
                acc
            }
        } else {
            xal_or_alt_vars_list(tail(pat), vmap, acc)
        }
    } else {
        acc
    }
}

/// Folds `xal-or-alt-vars` over the sub-patterns of a compound pattern.
pub fn xal_or_alt_vars_list(pats: Val, vmap: Val, acc: Val) -> Val {
    if pairp(pats) {
        xal_or_alt_vars_list(tail(pats), vmap, xal_or_alt_vars(head(pats), vmap, acc))
    } else {
        acc
    }
}

/// Tests whether every key of a variable list is present in a variable map.
pub fn xal_keys_in_p(ks: Val, m: Val) -> Val {
    if ks.is_none() {
        true
    } else if m.contains_key(head(ks)) {
        xal_keys_in_p(tail(ks), m)
    } else {
        None
    }
}

/// Rejects an empty `(or)` and `or` alternatives that bind different variables (the compiler's compile errors), so
/// an alternative's body can never silently read an outer binding.
pub fn xal_check_or_alts_sym(arms: Val, vmap: Val) -> Val {
    if arms.is_none() {
        cons(None, "Match error: invalid or-pattern")
    } else {
        let ref_ = xal_or_alt_vars(head(arms), vmap, HashMap::new());
        xal_check_or_alts_sym_loop(tail(arms), vmap, ref_)
    }
}

/// Compares each remaining `or` alternative's bound-variable set with the first alternative's.
pub fn xal_check_or_alts_sym_loop(arms: Val, vmap: Val, ref_: Val) -> Val {
    if arms.is_none() {
        cons(true, None)
    } else {
        let vs = xal_or_alt_vars(head(arms), vmap, HashMap::new());
        if ((vs.len() == ref_.len()) && al_truthy(&(xal_keys_in_p(map_keys(vs), ref_)))) {
            xal_check_or_alts_sym_loop(tail(arms), vmap, ref_)
        } else {
            cons(None, "Match error: or-pattern alternatives must bind identical variables")
        }
    }
}

/// Checks a sequence of sub-patterns for duplicate variable bindings after Lean identifier sanitization.
pub fn xal_check_dup_pvars_list(pats: Val, seen: Val, vmap: Val, smap: Val) -> Val {
    if pats.is_none() {
        cons(true, seen)
    } else {
        xal_let_ok(
            (r(xal_check_dup_pvars_pat(head(pats), seen, vmap, smap)))(),
            xal_check_dup_pvars_list(tail(pats), r, vmap, smap)
        )
    }
}

/// Rejects duplicate pattern variables (including post-sanitization Lean ident collisions) within a single `match` pattern.
pub fn xal_check_dup_pvars_pat(pat: Val, seen: Val, vmap: Val, smap: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || stringp(pat)) {
        cons(true, seen)
    } else if symbolp(pat) {
        if (al_eq(pat, sym("_")) ||
            ((!vmap.is_none()) && vmap.contains_key(pat) && (al_at(vmap.get(pat), 2)).is_none())) {
            cons(true, seen)
        } else {
            let lid = xal_lean_ident(pat);
            if seen.contains_key(lid) {
                cons(
                    None,
                    concat("Match error: duplicate pattern variable '", pat.to_string(), "' (Lean ident '", lid, "')")
                )
            } else {
                cons(true, map_put(seen, lid, pat.to_string()))
            }
        }
    } else if (pairp(pat) && al_truthy(&(xal_proper_list_p(pat))) && symbolp(head(pat))) {
        let hd = head(pat);
        let args = tail(pat);
        if (al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit"))) {
            cons(true, seen)
        } else if al_eq(hd, sym("or")) {
            xal_let_ok(
                (_sym(xal_check_or_alts_sym(args, vmap)))(),
                xal_check_dup_pvars_or(args, seen, vmap, smap)
            )
        } else {
            xal_check_dup_pvars_list(args, seen, vmap, smap)
        }
    } else {
        cons(true, seen)
    }
}

/// Flattens `(or ...)` patterns in `match` clauses into `(vec pat has-guard from-or)` entries for exhaustiveness checking.
pub fn xal_expand_match_clauses_chk_work(work: Val, acc: Val) -> Val {
    if work.is_none() {
        cons(true, reverse(acc))
    } else {
        let item = head(work);
        let cl = al_at(item, 0);
        let from_or = al_at(item, 1);
        let sr = xal_split_match_clause(cl);
        if (al_at(sr, 0)).is_none() {
            cons(None, None)
        } else {
            let pat = al_at(sr, 1);
            let hasg = al_at(sr, 2);
            let top_or = if pairp(pat) {
                (if al_truthy(&(xal_proper_list_p(pat))) { xaln_tag_p(pat, sym("or")) } else { None })
            } else {
                None
            };
            let nested_or = (if (!al_truthy(&(top_or))) { xal_pat_has_or_p(pat) } else { None });
            if (al_truthy(&(top_or)) || al_truthy(&(nested_or))) {
                let alts = (if al_truthy(&(top_or)) { tail(pat) } else { xal_dist_pat_or(pat, 64) });
                if alts.is_none() {
                    cons(None, None)
                } else {
                    xal_expand_match_clauses_chk_work(xal_match_expand_or_tagged_rev(reverse(alts), tail(cl), tail(work)), acc)
                }
            } else {
                xal_expand_match_clauses_chk_work(tail(work), cons(vec![pat, hasg, from_or], acc))
            }
        }
    }
}

/// Tags and expands raw `match` clauses before running the static exhaustiveness check.
pub fn xal_expand_match_clauses_chk(clauses: Val, acc: Val) -> Val {
    xal_expand_match_clauses_chk_work(xal_tag_match_clauses(clauses, None, None), acc)
}

/// Tests whether a pattern matches a literal boolean (`t`, `nil`, `'t`, or `'nil`).
pub fn xal_pat_bool_lit_p(pat: Val) -> Val {
    if pat.is_none() {
        true
    } else {
        if al_eq(pat, true) {
            true
        } else {
            if pairp(pat) {
                if al_truthy(&(xal_proper_list_p(pat))) {
                    if al_truthy(&(xaln_tag_p(pat, sym("quote")))) {
                        ((xal_proper_list_len(pat) == 2) && (head(tail(pat)).is_none() || al_eq(head(tail(pat)), true)))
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
}

/// Structural pattern heads the AVal model lowers itself; they are never ADT constructors, so an unknown-head
/// check must not flag them.
pub fn xal_pat_builtin_head_p(hd: Val) -> Val {
    (
        al_eq(hd, sym("quote")) ||
        (
            al_eq(hd, sym("__xa_vec_lit")) ||
            (
                al_eq(hd, sym("or")) ||
                (al_eq(hd, sym("list")) || (al_eq(hd, sym("cons")) || al_eq(hd, sym("vec"))))
            )
        )
    )
}

/// Validates one `match` pattern head against the declared `data` constructor table (existence and field arity),
/// mirroring the macro expander so a source the Alien compiler refuses cannot be extracted at all.
pub fn xal_check_one_adt_pat(pat: Val, has_adt: Val, vmap: Val, smap: Val) -> Val {
    if vmap.is_none() {
        cons(true, None)
    } else if (symbolp(pat) &&
        (!pat.is_none()) &&
        (!(al_eq(pat, true))) &&
        (!(al_eq(pat, sym("_")))) &&
        (!(al_eq(pat, sym("else")))) &&
        vmap.contains_key(pat) &&
        (!((al_at(vmap.get(pat), 2)).is_none()))) {
        cons(
            None,
            concat("Lean verify error: match variant ", pat.to_string(), " expects ", (xal_proper_list_len(al_at(vmap.get(pat), 2))).to_string(), " fields, got 0")
        )
    } else if (pairp(pat) &&
        al_truthy(&(xal_proper_list_p(pat))) &&
        symbolp(head(pat)) &&
        vmap.contains_key(head(pat))) {
        let k = xal_proper_list_len(al_at(vmap.get(head(pat)), 2));
        let got = xal_proper_list_len(tail(pat));
        if (got == k) {
            cons(true, None)
        } else {
            cons(
                None,
                concat("Lean verify error: match variant ", head(pat).to_string(), " expects ", k.to_string(), " fields, got ", got.to_string())
            )
        }
    } else if (al_truthy(&(has_adt)) &&
        pairp(pat) &&
        al_truthy(&(xal_proper_list_p(pat))) &&
        symbolp(head(pat)) &&
        (!al_truthy(&(xal_pat_builtin_head_p(head(pat))))) &&
        (smap.is_none() || (!smap.contains_key(head(pat))))) {
        cons(None, concat("Lean verify error: unknown match constructor ", head(pat).to_string()))
    } else {
        cons(true, None)
    }
}

/// Audits every expanded `match` arm, including arms earlier clauses already make unreachable, so a malformed or
/// wrong-arity constructor pattern fails closed instead of being silently dropped from the emitted Lean match.
pub fn xal_check_adt_pat_wf(items: Val, has_adt: Val, vmap: Val, smap: Val) -> Val {
    if items.is_none() {
        cons(true, None)
    } else {
        let r = xal_check_one_adt_pat(al_at(head(items), 0), has_adt, vmap, smap);
        if head(r).is_none() {
            r
        } else {
            xal_check_adt_pat_wf(tail(items), has_adt, vmap, smap)
        }
    }
}

/// Identifies the parent `data` type name if a pattern matches a declared ADT constructor.
pub fn xal_pat_adt_type(pat: Val, vmap: Val) -> Val {
    if (symbolp(pat) &&
        (!vmap.is_none()) &&
        vmap.contains_key(pat) &&
        (al_at(vmap.get(pat), 2)).is_none()) {
        al_at(vmap.get(pat), 0)
    } else if (pairp(pat) &&
        al_truthy(&(xal_proper_list_p(pat))) &&
        symbolp(head(pat)) &&
        (!vmap.is_none()) &&
        vmap.contains_key(head(pat))) {
        al_at(vmap.get(head(pat)), 0)
    } else {
        None
    }
}

/// Walks expanded `match` arms to enforce exhaustiveness for ADTs (including nested multi-field ADTs), booleans, and `:when`-guarded matches.
pub fn xal_match_exhaust_step(cls: Val, has_adt: Val, cov_wild: Val, ung_bt: Val, ung_bf: Val, saw_guard: Val, prev_cov: Val, adt_type: Val, mixed_adt: Val, ung_adts: Val, ung_pats: Val, only_bool: Val, tenv: Val) -> Val {
    if cls.is_none() {
        let vmap = xal_tenv_vmap(tenv);
        let dmap = xal_tenv_dmap(tenv);
        let adt_cov = if (!adt_type.is_none()) {
            if (!al_truthy(&(mixed_adt))) {
                if (!dmap.is_none()) {
                    if dmap.contains_key(adt_type) {
                        al_or(
                            xal_all_variants_covered_p(al_at(dmap.get(adt_type), 1), ung_adts),
                            || xal_adt_pats_exhaustive_p(adt_type, reverse(ung_pats), tenv)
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
        } else {
            None
        };
        let bool_cov = if al_truthy(&(only_bool)) {
            (if al_truthy(&(ung_bt)) { ung_bf } else { None })
        } else {
            None
        };
        if al_truthy(&(saw_guard)) {
            if (al_truthy(&(cov_wild)) || al_truthy(&(adt_cov)) || al_truthy(&(bool_cov))) {
                cons(true, None)
            } else {
                cons(None, "Lean verify error: non-exhaustive match (guarded arm requires unguarded fallback)")
            }
        } else if (al_truthy(&(has_adt)) && (!al_truthy(&(cov_wild))) && (!al_truthy(&(adt_cov)))) {
            cons(None, "Lean verify error: non-exhaustive ADT match")
        } else if (al_truthy(&(only_bool)) &&
            (al_truthy(&(ung_bt)) || al_truthy(&(ung_bf))) &&
            (!al_truthy(&(cov_wild))) &&
            (!al_truthy(&(bool_cov)))) {
            cons(None, "Lean verify error: non-exhaustive Bool match")
        } else {
            cons(true, None)
        }
    } else {
        let item = head(cls);
        let pat = al_at(item, 0);
        let hasg = al_at(item, 1);
        let from_or = al_at(item, 2);
        let is_or_t_else = (if al_truthy(&(from_or)) { xal_pat_or_lit_t_p(pat) } else { None });
        if (al_truthy(&(has_adt)) && al_truthy(&(is_or_t_else))) {
            cons(None, "Lean verify error: t inside (or ...) is not an ADT wildcard")
        } else {
            let is_last = tail(cls).is_none();
            let vmap = xal_tenv_vmap(tenv);
            let dmap = xal_tenv_dmap(tenv);
            let irref = (if al_truthy(&(is_or_t_else)) { None } else { xal_pat_irrefutable_p(pat, tenv) });
            let atp = xal_pat_adt_type(pat, vmap);
            let nadt = (if adt_type.is_none() { atp } else { adt_type });
            let nmixed = if al_truthy(&(mixed_adt)) {
                mixed_adt
            } else {
                ((!adt_type.is_none()) && ((!atp.is_none()) && (!(al_eq(adt_type, atp)))))
            };
            let adt_done = if (!nadt.is_none()) {
                if (!al_truthy(&(nmixed))) {
                    if (!dmap.is_none()) {
                        if dmap.contains_key(nadt) {
                            al_or(
                                xal_all_variants_covered_p(al_at(dmap.get(nadt), 1), ung_adts),
                                || xal_adt_pats_exhaustive_p(nadt, reverse(ung_pats), tenv)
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
                    cons(None, "Lean verify error: non-exhaustive match (guarded arm requires unguarded fallback)")
                } else {
                    let nb = if al_truthy(&(only_bool)) {
                        (if al_truthy(&(irref)) { irref } else { xal_pat_bool_lit_p(pat) })
                    } else {
                        None
                    };
                    xal_match_exhaust_step(tail(cls), has_adt, cov_wild, ung_bt, ung_bf, true, now_prev, nadt, nmixed, ung_adts, ung_pats, nb, tenv)
                }
            } else {
                let is_wc = if al_truthy(&(irref)) {
                    irref
                } else {
                    (if al_truthy(&(has_adt)) { ((!al_truthy(&(from_or))) && al_eq(pat, true)) } else { None })
                };
                let bl = xal_pat_bool_lit(pat);
                let nbt = (if al_truthy(&(ung_bt)) { ung_bt } else { al_eq(bl, sym("bool_true")) });
                let nbf = (if al_truthy(&(ung_bf)) { ung_bf } else { al_eq(bl, sym("bool_false")) });
                let cv = xal_pat_top_ctor_covered(pat, tenv);
                let nuadts = (if cv.is_none() { ung_adts } else { map_put(ung_adts, cv, true) });
                let nb = if al_truthy(&(only_bool)) {
                    (if al_truthy(&(is_wc)) { is_wc } else { (!bl.is_none()) })
                } else {
                    None
                };
                xal_match_exhaust_step(tail(cls), has_adt, (if al_truthy(&(cov_wild)) { cov_wild } else { is_wc }), nbt, nbf, saw_guard, now_prev, nadt, nmixed, nuadts, cons(pat, ung_pats), nb, tenv)
            }
        }
    }
}

/// Proves two patterns can never match the same value (different constructors, literals or vector arities at some
/// common position); nil means they may overlap.
pub fn xal_pats_disjoint_p(p1: Val, p2: Val, vmap: Val) -> Val {
    let c1 = xal_pat_ctor_name(p1, vmap);
    let c2 = xal_pat_ctor_name(p2, vmap);
    if ((!c1.is_none()) && (!c2.is_none())) {
        if al_eq(c1, c2) {
            if pairp(p1) {
                (if pairp(p2) { xal_pats_disjoint_list_p(tail(p1), tail(p2), vmap) } else { None })
            } else {
                None
            }
        } else {
            true
        }
    } else if (numberp(p1) && numberp(p2)) {
        (!(p1 == p2))
    } else if (stringp(p1) && stringp(p2)) {
        (!(p1 == p2))
    } else if ((p1.is_none() && al_eq(p2, true)) || (al_eq(p1, true) && p2.is_none())) {
        true
    } else if (pairp(p1) &&
        pairp(p2) &&
        al_eq(head(p1), sym("cons")) &&
        al_eq(head(p2), sym("cons")) &&
        (xal_proper_list_len(p1) == 3) &&
        (xal_proper_list_len(p2) == 3)) {
        xal_pats_disjoint_list_p(tail(p1), tail(p2), vmap)
    } else if (pairp(p1) &&
        pairp(p2) &&
        al_eq(head(p1), sym("vec")) &&
        al_eq(head(p2), sym("vec")) &&
        al_truthy(&(xal_proper_list_p(p1))) &&
        al_truthy(&(xal_proper_list_p(p2)))) {
        if (xal_proper_list_len(p1) == xal_proper_list_len(p2)) {
            xal_pats_disjoint_list_p(tail(p1), tail(p2), vmap)
        } else {
            true
        }
    } else if (pairp(p1) &&
        pairp(p2) &&
        al_eq(head(p1), sym("list")) &&
        al_eq(head(p2), sym("list")) &&
        al_truthy(&(xal_proper_list_p(p1))) &&
        al_truthy(&(xal_proper_list_p(p2)))) {
        if (xal_proper_list_len(p1) == xal_proper_list_len(p2)) {
            xal_pats_disjoint_list_p(tail(p1), tail(p2), vmap)
        } else {
            true
        }
    } else if ((al_truthy(&(xal_pat_seq_kind_p(p1, sym("list")))) &&
            al_truthy(&(xal_pat_seq_kind_p(p2, sym("vec"))))) ||
        (al_truthy(&(xal_pat_seq_kind_p(p1, sym("vec")))) &&
            al_truthy(&(xal_pat_seq_kind_p(p2, sym("list")))))) {
        true
    } else {
        None
    }
}

/// Classifies a pattern as matching only lists (`cons`/`list`) or only vectors (`vec`), so the two never overlap.
pub fn xal_pat_seq_kind_p(p: Val, kind: Val) -> Val {
    if pairp(p) {
        if symbolp(head(p)) {
            if al_eq(kind, sym("vec")) {
                al_eq(head(p), sym("vec"))
            } else {
                (al_eq(head(p), sym("cons")) || al_eq(head(p), sym("list")))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Tests whether some pair of corresponding sub-patterns is disjoint.
pub fn xal_pats_disjoint_list_p(ps1: Val, ps2: Val, vmap: Val) -> Val {
    if ((!pairp(ps1)) || (!pairp(ps2))) {
        None
    } else if al_truthy(&(xal_pats_disjoint_p(head(ps1), head(ps2), vmap))) {
        true
    } else {
        xal_pats_disjoint_list_p(tail(ps1), tail(ps2), vmap)
    }
}

/// Returns the ADT constructor a pattern requires (nullary symbol or constructor head), or nil.
pub fn xal_pat_ctor_name(pat: Val, vmap: Val) -> Val {
    if vmap.is_none() {
        None
    } else if (symbolp(pat) &&
        (!pat.is_none()) &&
        vmap.contains_key(pat) &&
        (al_at(vmap.get(pat), 2)).is_none()) {
        pat
    } else if (pairp(pat) && symbolp(head(pat)) && vmap.contains_key(head(pat))) {
        head(pat)
    } else {
        None
    }
}

/// Tests whether an alternative is disjoint from every alternative in a list.
pub fn xal_pat_disjoint_all_p(p: Val, ps: Val, vmap: Val) -> Val {
    if ps.is_none() {
        true
    } else if al_truthy(&(xal_pats_disjoint_p(p, head(ps), vmap))) {
        xal_pat_disjoint_all_p(p, tail(ps), vmap)
    } else {
        None
    }
}

/// Tests whether the alternatives of an `or` pattern are pairwise disjoint.
pub fn xal_or_alts_disjoint_p(alts: Val, vmap: Val) -> Val {
    if alts.is_none() {
        true
    } else if al_truthy(&(xal_pat_disjoint_all_p(head(alts), tail(alts), vmap))) {
        xal_or_alts_disjoint_p(tail(alts), vmap)
    } else {
        None
    }
}

/// A guarded `or` arm tests its guard only with the first matching alternative (the per-alternative expansion would
/// retry later ones), so a variable-binding guarded `or` must have pairwise disjoint alternatives or fail closed.
pub fn xal_check_guarded_or(pat: Val, hasg: Val, vmap: Val) -> Val {
    if (al_truthy(&(hasg)) &&
        pairp(pat) &&
        al_truthy(&(xal_proper_list_p(pat))) &&
        al_truthy(&(xaln_tag_p(pat, sym("or")))) &&
        ((xal_or_alt_vars(pat, vmap, HashMap::new())).len() > 0) &&
        (!(al_truthy(&(xal_or_alts_disjoint_p(tail(pat), vmap)))))) {
        cons(
            None,
            "Lean verify error: guarded or-pattern alternatives that bind variables must be disjoint"
        )
    } else {
        cons(true, None)
    }
}

/// Checks every arm of a `match` for duplicate pattern variables and queues guards and bodies for nested match checks.
pub fn xal_check_match_dups_clauses(clauses: Val, vmap: Val, smap: Val, stk: Val, tenv: Val) -> Val {
    if clauses.is_none() {
        cons(true, stk)
    } else {
        let cl = head(clauses);
        if (!pairp(cl)) {
            xal_check_match_dups_clauses(tail(clauses), vmap, smap, stk, tenv)
        } else {
            let sr = xal_split_match_clause(cl);
            let pat = (if al_truthy(&(al_at(sr, 0))) { al_at(sr, 1) } else { head(cl) });
            let hasg = (if al_truthy(&(al_at(sr, 0))) { al_at(sr, 2) } else { None });
            let guard = al_at(sr, 3);
            let body = (if al_truthy(&(al_at(sr, 0))) { al_at(sr, 4) } else { tail(cl) });
            xal_let_ok(
                (pr(xal_check_dup_pvars_pat(pat, HashMap::new(), vmap, smap)))(),
                {
                    let stk0 = (if al_truthy(&(hasg)) { cons(guard, stk) } else { stk });
                    let stk1 = (if al_truthy(&(xal_proper_list_p(body))) { xal_rev_append(body, stk0) } else { stk0 });
                    xal_check_match_dups_clauses(tail(clauses), vmap, smap, stk1, tenv)
                }
            )
        }
    }
}

/// Iteratively audits all `match` expressions in a worklist for exhaustiveness and duplicate pattern variables.
pub fn xal_check_match_dups_loop(stk: Val, tenv: Val) -> Val {
    if stk.is_none() {
        cons(true, None)
    } else {
        let expr = head(stk);
        let rem = tail(stk);
        if (!pairp(expr)) {
            xal_check_match_dups_loop(rem, tenv)
        } else {
            let hd = head(expr);
            let vmap = xal_tenv_vmap(tenv);
            let smap = xal_tenv_smap(tenv);
            if (!symbolp(hd)) {
                let stk1 = (if al_truthy(&(xal_proper_list_p(expr))) { xal_rev_append(expr, rem) } else { rem });
                xal_check_match_dups_loop(stk1, tenv)
            } else if (al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit"))) {
                xal_check_match_dups_loop(rem, tenv)
            } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) &&
                pairp(tail(expr))) {
                let binds = head(tail(expr));
                let body = tail(tail(expr));
                let stk1 = (if al_truthy(&(xal_proper_list_p(body))) { xal_rev_append(body, rem) } else { rem });
                let stk2 = (if al_truthy(&(xal_proper_list_p(binds))) { xal_push_bind_vals(binds, stk1) } else { stk1 });
                xal_check_match_dups_loop(stk2, tenv)
            } else if ((al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) &&
                pairp(tail(expr)) &&
                pairp(tail(tail(expr)))) {
                let stk1 = if al_truthy(&(xal_proper_list_p(tail(tail(expr))))) {
                    xal_rev_append(tail(tail(expr)), rem)
                } else {
                    rem
                };
                xal_check_match_dups_loop(stk1, tenv)
            } else if (al_eq(hd, sym("lambda")) && pairp(tail(expr)) && pairp(tail(tail(expr)))) {
                let rest = tail(tail(expr));
                let body = if (pairp(rest) &&
                        al_truthy(&(xal_arrow_sym_p(head(rest)))) &&
                        pairp(tail(rest)) &&
                        pairp(tail(tail(rest)))) {
                    tail(tail(rest))
                } else {
                    rest
                };
                let stk1 = (if al_truthy(&(xal_proper_list_p(body))) { xal_rev_append(body, rem) } else { rem });
                xal_check_match_dups_loop(stk1, tenv)
            } else if (al_eq(hd, sym("match")) && al_truthy(&(xal_proper_list_p(expr))) && pairp(tail(expr))) {
                let cls = tail(tail(expr));
                let er = xal_expand_match_clauses_chk(cls, None);
                if head(er).is_none() {
                    cons(None, "Lean verify error: malformed match clause")
                } else {
                    let hadt = xal_match_has_adt_p(cls, vmap);
                    xal_let_ok(
                        (wfr(
                            if al_truthy(&(xal_t18a_typed_cls_p(cls))) {
                                cons(true, None)
                            } else {
                                xal_check_adt_pat_wf(tail(er), hadt, vmap, smap)
                            }
                        ))(
                            exr(
                                if al_truthy(&(xal_t18a_typed_cls_p(cls))) {
                                    cons(true, None)
                                } else {
                                    xal_match_exhaust_step(tail(er), hadt, None, None, None, None, None, None, None, HashMap::new(), None, true, tenv)
                                }
                            )
                        ),
                        {
                            let stk1 = cons(head(tail(expr)), rem);
                            xal_let_ok(
                                (cr(xal_check_match_dups_clauses(cls, vmap, smap, stk1, tenv)))(),
                                xal_check_match_dups_loop(cr, tenv)
                            )
                        }
                    )
                }
            } else {
                let stk1 = if al_truthy(&(xal_proper_list_p(tail(expr)))) {
                    xal_rev_append(tail(expr), rem)
                } else {
                    rem
                };
                xal_check_match_dups_loop(stk1, tenv)
            }
        }
    }
}

/// Collects all pure function bodies, contracts, law sides, and top-level expressions into a uniform audit worklist.
pub fn xal_collect_match_stk_loop(forms: Val, tmap: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        let drec = xal_parse_defun_form_with(f, tmap);
        if (!drec.is_none()) {
            if al_eq(al_at(drec, 9), sym("effect")) {
                xal_collect_match_stk_loop(tail(forms), tmap, acc)
            } else {
                let acc1 = xal_rev_append(
                    al_at(drec, 6),
                    xal_rev_append(al_at(drec, 7), xal_rev_append(al_at(drec, 8), xal_rev_append(al_at(drec, 2), acc)))
                );
                xal_collect_match_stk_loop(tail(forms), tmap, acc1)
            }
        } else if ((!((xal_parse_defstruct_form_with(f, tmap)).is_none())) ||
            (!xal_parse_data_form(f).is_none()) ||
            (pairp(f) &&
                (al_truthy(&(xaln_tag_p(f, sym("export")))) ||
                    al_truthy(&(xaln_tag_p(f, sym("type")))) ||
                    al_truthy(&(xaln_tag_p(f, sym("extern-c")))) ||
                    al_truthy(&(xaln_tag_p(f, sym("export-c"))))))) {
            xal_collect_match_stk_loop(tail(forms), tmap, acc)
        } else if (pairp(f) &&
            (al_truthy(&(xaln_tag_p(f, sym("law")))) ||
                al_truthy(&(xaln_tag_p(f, sym("bidi-law")))) ||
                al_truthy(&(xaln_tag_p(f, sym("verify-theorem"))))) &&
            (xal_proper_list_len(f) >= 5) &&
            symbolp(head(tail(f)))) {
            xal_collect_match_stk_loop(tail(forms), tmap, cons(nth(3, f), cons(nth(4, f), acc)))
        } else {
            xal_collect_match_stk_loop(tail(forms), tmap, cons(f, acc))
        }
    }
}

/// Top-level entry running pattern-variable uniqueness and match-exhaustiveness audits across a whole program.
pub fn xal_check_match_dups_forms(forms: Val, tmap: Val, tenv: Val) -> Val {
    xal_check_match_dups_loop(xal_collect_match_stk_loop(forms, tmap, None), tenv)
}

/// Ensures a list of parameter, field, or law variable symbols remains pairwise distinct after Lean identifier sanitization.
pub fn xal_check_unique_sanitized_syms(syms: Val, seen: Val, ctx: Val) -> Val {
    if syms.is_none() {
        cons(true, None)
    } else {
        let s = head(syms);
        let lid = xal_lean_ident(s);
        if seen.contains_key(lid) {
            cons(
                None,
                concat("Lean identifier collision in ", ctx, ": '", s.to_string(), "' -> '", lid, "' (conflicts with '", seen.get(lid).to_string(), "')")
            )
        } else {
            xal_check_unique_sanitized_syms(tail(syms), map_put(seen, lid, s), ctx)
        }
    }
}

/// Registers a sanitized top-level Lean name and rejects collisions with earlier top-level or generated sibling names.
pub fn xal_reg_top_name(lid: Val, desc: Val, seen_top: Val, seen_sibs: Val) -> Val {
    if seen_top.contains_key(lid) {
        cons(
            None,
            concat("Lean identifier collision: '", lid, "' (", desc, " conflicts with ", seen_top.get(lid), ")")
        )
    } else if ((!seen_sibs.is_none()) && seen_sibs.contains_key(lid)) {
        cons(
            None,
            concat("Lean identifier collision: '", lid, "' (", desc, " conflicts with generated ", seen_sibs.get(lid), ")")
        )
    } else {
        cons(true, map_put(seen_top, lid, desc))
    }
}

/// Verifies that every generated struct getter and `-with-` updater sanitizes to a unique top-level Lean name.
pub fn xal_check_struct_op_names(sn: Val, fields: Val, seen_top: Val) -> Val {
    if fields.is_none() {
        cons(true, seen_top)
    } else {
        let fn_ = head(fields);
        let an = xal_lean_ident(xal_struct_op_sym_get(sn, fn_));
        let un = xal_lean_ident(xal_struct_op_sym_set(sn, fn_));
        let sl = xal_lean_ident(sn);
        let fl = xal_lean_ident(fn_);
        xal_let_ok(
            (r1(xal_reg_top_name(an, concat("struct accessor ", sl, ".", fl), seen_top, None)))(r2(xal_reg_top_name(un, concat("struct updater ", sl, ".", fl), r1, None))),
            xal_check_struct_op_names(sn, tail(fields), r2)
        )
    }
}

/// Checks that all ADT constructor names and their field names stay collision-free after Lean sanitization,
/// registering each variant name in `seen-top` so collisions with `def` or struct ops fail closed.
pub fn xal_check_variants_sanitized(tname: Val, vs: Val, seen_vars: Val, seen_top: Val) -> Val {
    if vs.is_none() {
        vec![true, seen_vars, seen_top]
    } else {
        let v = head(vs);
        let vn = al_at(v, 0);
        let lv = xal_lean_variant_ident(vn);
        if seen_vars.contains_key(lv) {
            let prev = seen_vars.get(lv);
            vec![
                None,
                concat("Lean identifier collision for data variant '", vn.to_string(), "' -> '", lv, "' (conflicts with '", tail(prev).to_string(), "' in ", head(prev).to_string(), ")"),
                None
            ]
        } else {
            xal_let_ok_or(
                xal_fail_vec3,
                (_fr(xal_check_unique_sanitized_syms(al_at(v, 1), HashMap::new(), concat("variant ", vn.to_string(), " field"))))(top1(xal_reg_top_name(lv, concat("data variant ", vn.to_string(), " of ", tname.to_string()), seen_top, None))),
                xal_check_variants_sanitized(tname, tail(vs), map_put(seen_vars, lv, cons(tname, vn)), top1)
            )
        }
    }
}

/// Audits all struct and data declarations for post-sanitization collisions among types, variants, fields, and struct ops.
pub fn xal_check_tdecls_collisions(tdecls: Val, seen_types: Val, seen_vars: Val, seen_top: Val) -> Val {
    if tdecls.is_none() {
        vec![true, seen_top]
    } else {
        let td = head(tdecls);
        let kind = head(td);
        let rec = tail(td);
        let tn = al_at(rec, 0);
        let lt = xal_lean_type_ident(tn);
        if (seen_types.contains_key(lt) || seen_top.contains_key(lt)) {
            vec![None, concat("Lean identifier collision for type '", tn.to_string(), "' -> '", lt, "'"), None]
        } else {
            let st1 = map_put(seen_types, lt, tn);
            let top1 = map_put(seen_top, lt, concat("type ", tn.to_string()));
            if al_eq(kind, sym("data")) {
                let vr = xal_check_variants_sanitized(tn, al_at(rec, 1), seen_vars, top1);
                if (al_at(vr, 0)).is_none() {
                    vr
                } else {
                    xal_check_tdecls_collisions(tail(tdecls), st1, al_at(vr, 1), al_at(vr, 2))
                }
            } else {
                let fields = al_at(rec, 1);
                xal_let_ok_or(
                    xal_fail_vec3,
                    (fr(xal_check_unique_sanitized_syms(fields, HashMap::new(), concat("struct ", tn.to_string(), " field"))))(),
                    {
                        let mk_ln = xal_lean_ident(xal_struct_op_sym_make(tn));
                        let p_ln = xal_lean_ident(xal_struct_op_sym_pred(tn));
                        xal_let_ok_or(
                            xal_fail_vec3,
                            (r1(xal_reg_top_name(mk_ln, concat("struct ", mk_ln), top1, None)))(
                                r2(xal_reg_top_name(p_ln, concat("struct ", p_ln), r1, None)),
                                r3(xal_check_struct_op_names(tn, fields, r2))
                            ),
                            xal_check_tdecls_collisions(tail(tdecls), st1, seen_vars, r3)
                        )
                    }
                )
            }
        }
    }
}

/// Reserves a generated `_int`, `_typed`, or `_spec` sibling identifier and rejects clashes with any declaration.
pub fn xal_reg_sibling_name(sib: Val, desc: Val, seen_top: Val, seen_sibs: Val) -> Val {
    if seen_top.contains_key(sib) {
        cons(
            None,
            concat("Lean identifier collision: generated ", desc, " '", sib, "' conflicts with ", seen_top.get(sib))
        )
    } else if seen_sibs.contains_key(sib) {
        cons(
            None,
            concat("Lean identifier collision: generated ", desc, " '", sib, "' conflicts with ", seen_sibs.get(sib))
        )
    } else {
        cons(true, map_put(seen_sibs, sib, desc))
    }
}

/// Checks all functions for parameter shadowing of `t`, duplicate sanitized params, and top-level/sibling name clashes.
pub fn xal_check_defuns_collisions(defuns: Val, seen_top: Val, seen_sibs: Val) -> Val {
    if defuns.is_none() {
        vec![true, seen_top, seen_sibs]
    } else {
        let d = head(defuns);
        let nm = al_at(d, 0);
        let lname = xal_lean_ident(nm);
        let params = al_at(d, 1);
        xal_let_ok_or(
            xal_fail_vec3,
            (pr(
                if al_truthy(&(member(true, params))) {
                    cons(None, concat("Lean verify error: parameter shadows t in ", nm.to_string()))
                } else {
                    xal_check_unique_sanitized_syms(params, HashMap::new(), concat("defun ", nm.to_string(), " parameter"))
                }
            ))(
                top1(xal_reg_top_name(lname, concat("defun ", nm.to_string()), seen_top, seen_sibs)),
                sib1(
                    if al_truthy(&(xal_defun_pure_int_p(d))) {
                        xal_reg_sibling_name(concat(lname, "_int"), concat("unboxed ", nm.to_string(), "_int"), top1, seen_sibs)
                    } else {
                        cons(true, seen_sibs)
                    }
                ),
                sib2(
                    if (((al_at(d, 12)).is_none() ||
                                (!((al_at(d, 6)).is_none())) ||
                                (!((al_at(d, 7)).is_none())) ||
                                (!((al_at(d, 8)).is_none()))) &&
                            ((!((al_at(d, 4)).is_none())) ||
                                (!((al_at(d, 6)).is_none())) ||
                                (!((al_at(d, 7)).is_none())) ||
                                (!((al_at(d, 8)).is_none())))) {
                        xal_reg_sibling_name(concat(lname, "_typed"), concat("typed ", nm.to_string(), "_typed"), top1, sib1)
                    } else {
                        cons(true, sib1)
                    }
                ),
                sib3(
                    if (((al_at(d, 12)).is_none() ||
                                (!((al_at(d, 6)).is_none())) ||
                                (!((al_at(d, 7)).is_none())) ||
                                (!((al_at(d, 8)).is_none()))) &&
                            (!((xal_packed_vec_type_len(al_at(d, 4))).is_none()))) {
                        xal_reg_sibling_name(concat("__xal_vlen_", lname), concat("vlen lemma __xal_vlen_", nm.to_string()), top1, sib2)
                    } else {
                        cons(true, sib2)
                    }
                ),
                r3(
                    if (!((al_at(d, 7)).is_none())) {
                        xal_reg_sibling_name(concat(lname, "_spec"), concat("spec theorem ", nm.to_string(), "_spec"), top1, sib3)
                    } else {
                        cons(true, sib3)
                    }
                )
            ),
            xal_check_defuns_collisions(tail(defuns), top1, r3)
        )
    }
}

/// Checks all `law`/`verify-theorem` names (`law_<id>`) and binder lists for post-sanitization Lean collisions.
pub fn xal_check_laws_collisions(laws: Val, seen_top: Val, seen_sibs: Val) -> Val {
    if laws.is_none() {
        cons(true, None)
    } else {
        let f = head(laws);
        let lnm = nth(1, f);
        let vars = nth(2, f);
        let lname = concat("law_", xal_lean_ident(lnm));
        let r0 = xal_reg_top_name(lname, concat("law ", lnm.to_string()), seen_top, seen_sibs);
        if head(r0).is_none() {
            r0
        } else if (al_truthy(&(xal_proper_list_p(vars))) && al_truthy(&(xal_all_symbols_p(vars)))) {
            xal_let_ok(
                (vr(xal_check_unique_sanitized_syms(vars, HashMap::new(), concat("law ", lnm.to_string(), " variable"))))(),
                xal_check_laws_collisions(tail(laws), tail(r0), seen_sibs)
            )
        } else {
            xal_check_laws_collisions(tail(laws), tail(r0), seen_sibs)
        }
    }
}

/// The extractor has a first-order model. Resolve lexical call heads before
/// recognizing operators so an indirect call cannot be modeled as a builtin.
/// Pushes a list of expressions paired with the active lexical variable list onto the first-order scope worklist.
pub fn xal_scope_push(exprs: Val, vars: Val, work: Val) -> Val {
    if exprs.is_none() {
        work
    } else {
        xal_scope_push(tail(exprs), vars, cons(cons(head(exprs), vars), work))
    }
}

/// Queues `let`/`let*` initializer expressions for call-head scope checking, extending lexical vars sequentially for `let*`.
pub fn xal_scope_let(binds: Val, vars: Val, sequential: Val, work: Val) -> Val {
    if binds.is_none() {
        work
    } else {
        let binding = head(binds);
        let vsym = (if pairp(binding) { xal_let_lhs_sym(head(binding)) } else { None });
        let next_vars = (if (al_truthy(&(sequential)) && (!vsym.is_none())) { cons(vsym, vars) } else { vars });
        xal_scope_let(tail(binds), next_vars, sequential, cons(cons(head(tail(binding)), vars), work))
    }
}

/// Adds non-wildcard, non-nullary-ctor variables bound by a `match` pattern to the lexical variable list.
pub fn xal_scope_pattern_vars(pat: Val, vars: Val, vmap: Val) -> Val {
    if (symbolp(pat) &&
        (!pat.is_none()) &&
        (!(al_eq(pat, true))) &&
        (!(al_eq(pat, sym("_")))) &&
        (!(vmap.contains_key(pat) && (al_at(vmap.get(pat), 2)).is_none()))) {
        cons(pat, vars)
    } else if (pairp(pat) &&
        (!(al_truthy(&(xaln_tag_p(pat, sym("quote")))))) &&
        al_truthy(&(xal_proper_list_p(pat)))) {
        xal_scope_pattern_list(tail(pat), vars, vmap)
    } else {
        vars
    }
}

/// Extends a lexical variable list across a list of `match` sub-patterns.
pub fn xal_scope_pattern_list(pats: Val, vars: Val, vmap: Val) -> Val {
    if pats.is_none() {
        vars
    } else {
        xal_scope_pattern_list(tail(pats), xal_scope_pattern_vars(head(pats), vars, vmap), vmap)
    }
}

/// Queues `case` or `match` arm guards and bodies with their lexical pattern bindings for call-head checking.
pub fn xal_scope_clauses(clauses: Val, kind: Val, vars: Val, vmap: Val, work: Val) -> Val {
    if clauses.is_none() {
        work
    } else {
        let clause = head(clauses);
        if al_eq(kind, sym("match")) {
            let sr = xal_split_match_clause(clause);
            let pat = (if al_truthy(&(al_at(sr, 0))) { al_at(sr, 1) } else { head(clause) });
            let hasg = (if al_truthy(&(al_at(sr, 0))) { al_at(sr, 2) } else { None });
            let guard = al_at(sr, 3);
            let body = (if al_truthy(&(al_at(sr, 0))) { al_at(sr, 4) } else { tail(clause) });
            let arm_vars = xal_scope_pattern_vars(pat, vars, vmap);
            let w1 = (if al_truthy(&(hasg)) { cons(cons(guard, arm_vars), work) } else { work });
            xal_scope_clauses(tail(clauses), kind, vars, vmap, xal_scope_push(body, arm_vars, w1))
        } else {
            xal_scope_clauses(tail(clauses), kind, vars, vmap, xal_scope_push(tail(clause), vars, work))
        }
    }
}

/// Queues `cond` clauses for scope checking and rejects unbound `else` (Alien `cond` uses `t` as default).
pub fn xal_scope_cond_clauses(clauses: Val, vars: Val, work: Val) -> Val {
    if clauses.is_none() {
        cons(true, work)
    } else {
        let clause = head(clauses);
        let test = head(clause);
        if al_eq(test, true) {
            cons(true, xal_scope_push(tail(clause), vars, work))
        } else if (al_eq(test, sym("else")) && (!(al_truthy(&(member(sym("else"), vars)))))) {
            cons(None, "Lean verify error: cond requires a binding for else. Use t for the default clause")
        } else {
            xal_scope_cond_clauses(tail(clauses), vars, xal_scope_push(clause, vars, work))
        }
    }
}

/// Rejects indirect calls where a lexically bound variable appears in call-head position (unsupported in first-order model).
pub fn xal_check_call_scope_loop(work: Val, vmap: Val) -> Val {
    if work.is_none() {
        cons(true, None)
    } else {
        let expr = head(head(work));
        let vars = tail(head(work));
        let rest = tail(work);
        if vecp(expr) {
            xal_check_call_scope_loop(rest, vmap)
        } else if (!pairp(expr)) {
            xal_check_call_scope_loop(rest, vmap)
        } else {
            let op = head(expr);
            let args = tail(expr);
            if al_eq(op, sym("quote")) {
                xal_check_call_scope_loop(rest, vmap)
            } else if (al_eq(op, sym("let")) || al_eq(op, sym("par-let")) || al_eq(op, sym("let*"))) {
                let binds = head(args);
                let rhs = xal_scope_let(binds, vars, al_eq(op, sym("let*")), rest);
                let next = xal_scope_push(tail(args), xal_bind_names(binds, vars), rhs);
                xal_check_call_scope_loop(next, vmap)
            } else if (al_eq(op, sym("bind")) || al_eq(op, sym("mv-let"))) {
                xal_check_call_scope_loop(xal_scope_push(tail(tail(args)), xal_append_fast(xal_mv_binder_syms(head(args), None), vars), cons(cons(head(tail(args)), vars), rest)), vmap)
            } else if al_eq(op, sym("lambda")) {
                let li = xal_parse_lambda_form(expr);
                if li.is_none() {
                    xal_check_call_scope_loop(rest, vmap)
                } else {
                    xal_check_call_scope_loop(xal_scope_push(al_at(li, 4), xal_append_fast(al_at(li, 0), vars), rest), vmap)
                }
            } else if (pairp(op) && al_eq(head(op), sym("lambda"))) {
                xal_check_call_scope_loop(cons(cons(op, vars), xal_scope_push(args, vars, rest)), vmap)
            } else if al_eq(op, sym("cond")) {
                let res = xal_scope_cond_clauses(args, vars, rest);
                if al_truthy(&(head(res))) {
                    xal_check_call_scope_loop(tail(res), vmap)
                } else {
                    res
                }
            } else if (al_eq(op, sym("case")) || al_eq(op, sym("match"))) {
                xal_check_call_scope_loop(xal_scope_clauses(tail(args), op, vars, vmap, cons(cons(head(args), vars), rest)), vmap)
            } else if (al_truthy(&(member(op, vars))) && (!al_truthy(&(xal_pure_special_p(op))))) {
                cons(None, concat("Lean verify error: indirect call to local binding ", op.to_string()))
            } else {
                xal_check_call_scope_loop(xal_scope_push(args, vars, rest), vmap)
            }
        }
    }
}

/// Runs first-order call-head scope auditing across every pure function's body and contracts.
pub fn xal_check_defun_scopes(defuns: Val, vmap: Val) -> Val {
    if defuns.is_none() {
        cons(true, None)
    } else {
        let d = head(defuns);
        let params = al_at(d, 1);
        let work = xal_scope_push(al_at(d, 2), params, xal_scope_push(al_at(d, 6), params, xal_scope_push(al_at(d, 7), cons(sym("result"), params), xal_scope_push(al_at(d, 8), params, None))));
        xal_let_ok(
            (res(xal_check_call_scope_loop(work, vmap)))(),
            xal_check_defun_scopes(tail(defuns), vmap)
        )
    }
}

/// Validates law variable lists and runs first-order call-head scope auditing across both sides of every law.
pub fn xal_check_law_scopes(laws: Val, vmap: Val) -> Val {
    if laws.is_none() {
        cons(true, None)
    } else {
        let f = head(laws);
        let vars = nth(2, f);
        xal_let_ok(
            (res(
                if (al_truthy(&(xal_proper_list_p(vars))) && (!(al_truthy(&(member(true, vars)))))) {
                    xal_check_call_scope_loop(xal_scope_push(vec![nth(3, f), nth(4, f)], vars, None), vmap)
                } else {
                    cons(None, "Lean verify error: invalid law variables")
                }
            ))(),
            xal_check_law_scopes(tail(laws), vmap)
        )
    }
}

/// Master hygiene audit checking prelude/type/defun/sibling/law name collisions and lexical call-head shadowing.
pub fn xal_check_lean_collisions(tdecls: Val, defuns: Val, laws: Val, tenv: Val) -> Val {
    let init_top = map_put(map_put(HashMap::new(), "AVal", "prelude type AVal"), "aTrue", "prelude abbrev aTrue");
    let tr = xal_check_tdecls_collisions(tdecls, HashMap::new(), HashMap::new(), init_top);
    if (al_at(tr, 0)).is_none() {
        cons(None, al_at(tr, 1))
    } else {
        let dr = xal_check_defuns_collisions(defuns, al_at(tr, 1), HashMap::new());
        if (al_at(dr, 0)).is_none() {
            cons(None, al_at(dr, 1))
        } else {
            let lr = xal_check_laws_collisions(laws, al_at(dr, 1), al_at(dr, 2));
            let vmap = xal_tenv_vmap(tenv);
            xal_let_ok(
                (dr_scope((if head(lr).is_none() { lr } else { xal_check_defun_scopes(defuns, vmap) })))(),
                xal_check_law_scopes(laws, vmap)
            )
        }
    }
}

/// Checks whether an `eq` operand is a runtime immediate literal (nil, t, symbol, or 61-bit fixnum) with portable pointer identity.
pub fn xal_safe_eq_imm_p(e: Val) -> Val {
    if e.is_none() {
        true
    } else {
        if al_eq(e, true) {
            true
        } else {
            al_or(
                xal_safe_const_for_cmp(e, true),
                || if pairp(e) {
                    if al_truthy(&(xaln_tag_p(e, sym("quote")))) {
                        if pairp(tail(e)) {
                            if tail(tail(e)).is_none() {
                                {
                                    let q = head(tail(e));
                                    if q.is_none() {
                                        true
                                    } else {
                                        (if symbolp(q) { true } else { xal_safe_const_for_cmp(q, true) })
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
            )
        }
    }
}

/// Static literal division/mod by zero & non-immediate eq check across all expressions and contracts
pub fn xal_check_div0_loop(stk: Val) -> Val {
    if stk.is_none() {
        cons(true, None)
    } else {
        let expr = head(stk);
        let rem = tail(stk);
        if vecp(expr) {
            xal_check_div0_loop(rem)
        } else if (!pairp(expr)) {
            xal_check_div0_loop(rem)
        } else {
            let hd = head(expr);
            if (!symbolp(hd)) {
                let stk1 = (if al_truthy(&(xal_proper_list_p(expr))) { xal_rev_append(expr, rem) } else { rem });
                xal_check_div0_loop(stk1)
            } else if (al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit"))) {
                xal_check_div0_loop(rem)
            } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) &&
                pairp(tail(expr))) {
                let binds = head(tail(expr));
                let body = tail(tail(expr));
                let stk1 = (if al_truthy(&(xal_proper_list_p(body))) { xal_rev_append(body, rem) } else { rem });
                let stk2 = (if al_truthy(&(xal_proper_list_p(binds))) { xal_push_bind_vals(binds, stk1) } else { stk1 });
                xal_check_div0_loop(stk2)
            } else if ((al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) &&
                pairp(tail(expr)) &&
                pairp(tail(tail(expr)))) {
                let stk1 = if al_truthy(&(xal_proper_list_p(tail(tail(expr))))) {
                    xal_rev_append(tail(tail(expr)), rem)
                } else {
                    rem
                };
                xal_check_div0_loop(stk1)
            } else if (al_eq(hd, sym("lambda")) && pairp(tail(expr)) && pairp(tail(tail(expr)))) {
                let rest = tail(tail(expr));
                let body = if (pairp(rest) &&
                        al_truthy(&(xal_arrow_sym_p(head(rest)))) &&
                        pairp(tail(rest)) &&
                        pairp(tail(tail(rest)))) {
                    tail(tail(rest))
                } else {
                    rest
                };
                let stk1 = (if al_truthy(&(xal_proper_list_p(body))) { xal_rev_append(body, rem) } else { rem });
                xal_check_div0_loop(stk1)
            } else if al_eq(hd, sym("cond")) {
                xal_check_div0_loop(xal_push_cond_clauses(tail(expr), rem))
            } else if (al_eq(hd, sym("case")) && pairp(tail(expr))) {
                let scrut = head(tail(expr));
                let stk1 = xal_push_case_clauses(tail(tail(expr)), rem);
                xal_check_div0_loop(cons(scrut, stk1))
            } else if (al_eq(hd, sym("match")) && pairp(tail(expr))) {
                let scrut = head(tail(expr));
                let mr = xal_push_match_clauses(tail(tail(expr)), rem);
                let stk1 = (if al_truthy(&(head(mr))) { tail(mr) } else { xal_push_case_clauses(tail(tail(expr)), rem) });
                xal_check_div0_loop(cons(scrut, stk1))
            } else if (al_truthy(&(xal_div_op_p(hd))) &&
                (xal_proper_list_len(expr) == 3) &&
                al_truthy(&(xal_zero_lit_p(nth(2, expr), xal_fx_div_op_p(hd))))) {
                cons(None, "Lean verify error: division/mod by zero")
            } else if (al_eq(hd, sym("eq")) &&
                (xal_proper_list_len(expr) == 3) &&
                (!(al_truthy(&(xal_safe_eq_imm_p(nth(1, expr)))) || al_truthy(&(xal_safe_eq_imm_p(nth(2, expr))))))) {
                cons(
                    None,
                    "Lean verify error: eq requires at least one immediate literal (sym/nil/t/fixnum); use = or equal"
                )
            } else {
                let stk1 = if al_truthy(&(xal_proper_list_p(tail(expr)))) {
                    xal_rev_append(tail(expr), rem)
                } else {
                    rem
                };
                xal_check_div0_loop(stk1)
            }
        }
    }
}

/// Top-level entry running literal div-by-zero and immediate-`eq` checks across all pure forms and contracts.
pub fn xal_check_div0_forms(forms: Val, tmap: Val) -> Val {
    xal_check_div0_loop(xal_collect_match_stk_loop(forms, tmap, None))
}

/// Soundness audit for i64-vec-make / i64-vec-ref / i64-vec-set across BOTH typed & untyped defs
/// Seeds `vt` with known parameter types, 61-bit fixnum facts, and length-indexed vector lengths for the standalone typed-vector safety audit.
pub fn xal_bind_i64_params_only(params: XalSymlist, ptypes: Vec<Val>, vt: HashMap<Val, Val>, smap: Val, dmap: Val, allow_big: bool) -> HashMap<Val, Val> {
    if params.is_none() {
        vt
    } else {
        let p = head(params);
        let pt = al_list_head_or(ptypes, None);
        let k = (if pt.is_none() { None } else { xal_type_kind(pt, smap, dmap) });
        let vt0 = (if k.is_none() { vt } else { map_put(vt, p, k) });
        let vt1 = (if (al_eq(k, sym("int")) && al_truthy(&(xal_int_exact_type_p(pt)))) { xal_vt_mark_exact_int(vt0, p) } else { (if (al_eq(k, sym("int")) && allow_big.is_none()) { xal_vt_mark_fix(vt0, p) } else { vt0 }) });
        let vlen = (if pt.is_none() { None } else { xal_packed_vec_type_len(pt) });
        let vt2 = (if vlen.is_none() { vt1 } else { xal_vt_mark_vlen_exact(vt1, p, vlen) });
        xal_bind_i64_params_only(tail(params), (if pairp(ptypes) { tail(ptypes) } else { None }), vt2, smap, dmap, allow_big)
    }
}

/// Seeds length-indexed packed-vector facts for typed `lambda` parameters during the typed-vector safety audit.
// local
fn xal_bind_lambda_vlen_params(raw: Val, vt: Val) -> Val {
    if raw.is_none() {
        vt
    } else {
        let p = head(raw);
        if (pairp(p) &&
            al_truthy(&(xal_proper_list_p(p))) &&
            (xal_proper_list_len(p) == 2) &&
            symbolp(head(p))) {
            let vl = xal_packed_vec_type_len(head(tail(p)));
            xal_bind_lambda_vlen_params(tail(raw), (if vl.is_none() { vt } else { xal_vt_mark_vlen_exact(vt, head(p), vl) }))
        } else {
            xal_bind_lambda_vlen_params(tail(raw), vt)
        }
    }
}

/// Collects all bound variable symbols from a list of `match` sub-patterns so stale `vt` facts can be cleared.
pub fn xal_collect_pat_vars_list(pats: Val, vmap: Val, acc: Val) -> Val {
    if pats.is_none() {
        acc
    } else {
        xal_collect_pat_vars_list(tail(pats), vmap, xal_collect_pat_vars(head(pats), vmap, acc))
    }
}

/// Collects variable symbols introduced by a `match` pattern (skipping wildcards, quotes, and nullary constructors).
pub fn xal_collect_pat_vars(pat: Val, vmap: Val, acc: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || stringp(pat)) {
        acc
    } else if symbolp(pat) {
        if (al_eq(pat, sym("_")) ||
            ((!vmap.is_none()) && vmap.contains_key(pat) && (al_at(vmap.get(pat), 2)).is_none())) {
            acc
        } else {
            cons(pat, acc)
        }
    } else if (pairp(pat) && al_truthy(&(xal_proper_list_p(pat))) && symbolp(head(pat))) {
        if (al_truthy(&(xaln_tag_p(pat, sym("quote")))) || al_eq(head(pat), sym("__xa_vec_lit"))) {
            acc
        } else {
            xal_collect_pat_vars_list(tail(pat), vmap, acc)
        }
    } else {
        acc
    }
}

/// Extracts bare or type-annotated binder symbols from `mv-let`/`bind`/`lambda` parameter lists.
pub fn xal_extract_bind_syms(raw: Val, acc: Val) -> Val {
    if raw.is_none() {
        acc
    } else {
        let p = head(raw);
        if symbolp(p) {
            xal_extract_bind_syms(tail(raw), cons(p, acc))
        } else if (pairp(p) && symbolp(head(p))) {
            xal_extract_bind_syms(tail(raw), cons(head(p), acc))
        } else {
            xal_extract_bind_syms(tail(raw), acc)
        }
    }
}

/// Runs the typed-vector bounds and domain safety audit over a list of expressions.
pub fn xal_check_i64vec_list(exprs: Val, vt: Val, fn_name: Val, vmap: Val) -> Val {
    if exprs.is_none() {
        cons(true, None)
    } else {
        xal_let_ok(
            (r(xal_check_i64vec_expr(head(exprs), vt, fn_name, vmap)))(),
            xal_check_i64vec_list(tail(exprs), vt, fn_name, vmap)
        )
    }
}

/// Infers lightweight `'int`/`'float` result kinds for untyped `let` bindings during the typed-vector safety audit.
pub fn xal_audit_infer_val_kind(rhs: Val, vt: Val) -> Val {
    if symbolp(rhs) {
        vt.get(rhs)
    } else if (pairp(rhs) && al_truthy(&(xal_proper_list_p(rhs))) && symbolp(head(rhs))) {
        let hd = head(rhs);
        if (al_eq(hd, sym("f32-vec-ref")) ||
            al_eq(hd, sym("f32-vec-dot")) ||
            al_eq(hd, sym("f32-vec-sum"))) {
            sym("float")
        } else if (al_eq(hd, sym("i32-vec-ref")) ||
            al_eq(hd, sym("i32-vec-dot")) ||
            al_eq(hd, sym("i32-vec-sum")) ||
            al_eq(hd, sym("u8-vec-ref")) ||
            al_eq(hd, sym("u8-vec-find")) ||
            al_eq(hd, sym("u8-vec-sum")) ||
            al_eq(hd, sym("i64-vec-ref")) ||
            al_eq(hd, sym("i64-vec-sum")) ||
            al_eq(hd, sym("i32-vec-len")) ||
            al_eq(hd, sym("u8-vec-len")) ||
            al_eq(hd, sym("f32-vec-len")) ||
            al_eq(hd, sym("i64-vec-len")) ||
            al_eq(hd, sym("+")) ||
            al_eq(hd, sym("-")) ||
            al_eq(hd, sym("*")) ||
            al_eq(hd, sym("/")) ||
            al_eq(hd, sym("mod"))) {
            sym("int")
        } else {
            None
        }
    } else {
        None
    }
}

/// Audits `let`/`let*` initializers for safe typed-vector ops while propagating fix61, length, and interval facts.
pub fn xal_check_i64vec_let_binds_in(binds: Val, vt: Val, vt_cur: Val, seq_p: Val, bound_set: Val, fn_name: Val, vmap: Val) -> Val {
    if binds.is_none() {
        cons(true, vt_cur)
    } else {
        let b = head(binds);
        if (pairp(b) && (xal_proper_list_len(b) == 2)) {
            let ev_vt = (if al_truthy(&(seq_p)) { vt_cur } else { vt });
            let vs = (if symbolp(head(b)) { head(b) } else { (if (pairp(head(b)) && symbolp(head(head(b)))) { head(head(b)) } else { None }) });
            let rhs = head(tail(b));
            xal_let_ok(
                (r(xal_check_i64vec_expr(rhs, ev_vt, fn_name, vmap)))(),
                {
                    let vt1 = (if vs.is_none() { vt_cur } else { xal_vt_clear_nz(vt_cur, vs) });
                    let rk = (if vs.is_none() { None } else { xal_audit_infer_val_kind(rhs, ev_vt) });
                    let vt1b = (if rk.is_none() { vt1 } else { map_put(vt1, vs, rk) });
                    let vt2 = if ((!vs.is_none()) && al_truthy(&(xal_fix61_expr_p(rhs, ev_vt)))) {
                        xal_vt_mark_fix(vt1b, vs)
                    } else {
                        vt1b
                    };
                    let vt3 = (if vs.is_none() { vt2 } else { xal_vt_bind_i64vec_info_in(vt2, vs, rhs, ev_vt, bound_set) });
                    xal_check_i64vec_let_binds_in(tail(binds), vt, vt3, seq_p, bound_set, fn_name, vmap)
                }
            )
        } else {
            xal_check_i64vec_let_binds_in(tail(binds), vt, vt_cur, seq_p, bound_set, fn_name, vmap)
        }
    }
}

/// Wrapper around `xal-check-i64vec-let-binds-in` computing the parallel bound-variable set for non-sequential `let`.
pub fn xal_check_i64vec_let_binds(binds: Val, vt: Val, vt_cur: Val, seq_p: Val, fn_name: Val, vmap: Val) -> Val {
    let bound_set = (if al_truthy(&(seq_p)) { None } else { xal_collect_let_bound_set(binds, HashMap::new()) });
    xal_check_i64vec_let_binds_in(binds, vt, vt_cur, seq_p, bound_set, fn_name, vmap)
}

/// Audits `cond` clauses for typed-vector safety, refining `vt` with each branch predicate and its negation.
pub fn xal_check_i64vec_cond(clauses: Val, vt: Val, fn_name: Val, vmap: Val) -> Val {
    if clauses.is_none() {
        cons(true, None)
    } else {
        let cl = head(clauses);
        if (!(pairp(cl) && al_truthy(&(xal_proper_list_p(cl))))) {
            xal_check_i64vec_cond(tail(clauses), vt, fn_name, vmap)
        } else {
            let test = head(cl);
            let body = tail(cl);
            let is_else = al_eq(test, true);
            xal_let_ok(
                (rt(
                    if al_truthy(&(is_else)) {
                        cons(true, None)
                    } else {
                        xal_check_i64vec_expr(test, vt, fn_name, vmap)
                    }
                ))(),
                {
                    let vt_then = (if al_truthy(&(is_else)) { vt } else { xal_vt_add_nz_from_pred(test, vt) });
                    let rb = xal_check_i64vec_list(body, vt_then, fn_name, vmap);
                    if head(rb).is_none() {
                        rb
                    } else if al_truthy(&(is_else)) {
                        cons(true, None)
                    } else {
                        xal_check_i64vec_cond(tail(clauses), xal_vt_add_nz_from_pred(vec![sym("not"), test], vt), fn_name, vmap)
                    }
                }
            )
        }
    }
}

/// Audits `case` and `match` arm guards and bodies for typed-vector safety while clearing shadowed pattern vars.
pub fn xal_check_i64vec_match_clauses(clauses: Val, vt: Val, is_match: Val, fn_name: Val, vmap: Val) -> Val {
    if clauses.is_none() {
        cons(true, None)
    } else {
        let cl = head(clauses);
        if (!(pairp(cl) && al_truthy(&(xal_proper_list_p(cl))))) {
            xal_check_i64vec_match_clauses(tail(clauses), vt, is_match, fn_name, vmap)
        } else if al_truthy(&(is_match)) {
            let sr = xal_split_match_clause(cl);
            if (al_at(sr, 0)).is_none() {
                xal_check_i64vec_match_clauses(tail(clauses), vt, is_match, fn_name, vmap)
            } else {
                let pat = al_at(sr, 1);
                let hasg = al_at(sr, 2);
                let guard = al_at(sr, 3);
                let body = al_at(sr, 4);
                let vt_arm = xal_vt_clear_syms(vt, xal_collect_pat_vars(pat, vmap, None));
                xal_let_ok(
                    (rg(
                        if al_truthy(&(hasg)) {
                            xal_check_i64vec_expr(guard, vt_arm, fn_name, vmap)
                        } else {
                            cons(true, None)
                        }
                    ))(),
                    {
                        let vt_body = (if al_truthy(&(hasg)) { xal_vt_add_nz_from_pred(guard, vt_arm) } else { vt_arm });
                        xal_let_ok(
                            (rb(xal_check_i64vec_list(body, vt_body, fn_name, vmap)))(),
                            xal_check_i64vec_match_clauses(tail(clauses), vt, is_match, fn_name, vmap)
                        )
                    }
                )
            }
        } else {
            xal_let_ok(
                (rb(xal_check_i64vec_list(tail(cl), vt, fn_name, vmap)))(),
                xal_check_i64vec_match_clauses(tail(clauses), vt, is_match, fn_name, vmap)
            )
        }
    }
}

