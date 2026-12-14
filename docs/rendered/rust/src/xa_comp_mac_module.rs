// [Alien pure view (rust) | 208 fns, 0 structs | 0 effectful]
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

/// Merges local module type arities with unqualified imported exported types into one lookup map.
pub fn xa_mod_all_types_env(env: Val) -> Val {
    let typmap = nth(2, env);
    let unqual = nth(4, env);
    let modmap = nth(6, env);
    xa_mod_collect_typs_unqual(xa_avl_keys_stk(vec![unqual], None), unqual, modmap, typmap)
}

/// Populates an AVL map with generic arities of all unqualified imported exported types.
pub fn xa_mod_collect_typs_unqual(ks: Val, unqual: Val, modmap: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let tmod = head(tail(xa_avl_get(k, unqual)));
        let ar = xa_mod_exported_type_arity(tmod, k, modmap);
        if (!ar.is_none()) {
            xa_mod_collect_typs_unqual(tail(ks), unqual, modmap, xa_avl_put(k, ar, acc))
        } else {
            xa_mod_collect_typs_unqual(tail(ks), unqual, modmap, acc)
        }
    }
}

/// Resolves the declared generic type-parameter arity of a bare or alias-qualified type symbol in the
/// current module env.
pub fn xa_mod_type_arity(t0: Val, env: Val) -> Val {
    if symbolp(t0).is_none() {
        None
    } else {
        let nm = string_downcase(t0.to_string());
        let sl = xa_mod_last_slash(nm, 0, -1);
        if (sl < 0) {
            let typmap = xa_mod_all_types_env(env);
            let thit = xa_avl_get(nm, typmap);
            if (!thit.is_none()) {
                tail(thit)
            } else {
                let tophit = xa_avl_get(nm, xa_nth_safe(12, env));
                if tophit.is_none() {
                    None
                } else {
                    tail(tophit)
                }
            }
        } else {
            let pfx = (&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let mem = (&nm[(sl + 1)..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let ahit = xa_avl_get(pfx, nth(5, env));
            if ahit.is_none() {
                None
            } else {
                let rec = tail(ahit);
                let tm = nth(0, rec);
                if ((xa_sb_has_p(mem, nth(2, rec))).is_none() || (xa_sb_has_p(mem, nth(1, rec))).is_none()) {
                    None
                } else {
                    xa_mod_exported_type_arity(tm, mem, nth(6, env))
                }
            }
        }
    }
}

/// Qualifies a `->` return annotation, distinguishing generic type args from `(Type (pred result ...))` refinements.
/// A compound head (an inline spec, `(? spec)`) heads no type application, so `(T pred)` with one and a predicate-shaped
/// `pred` (`xa-ref-ret-pred-form-p`) is a refinement whose head keeps the parameters and `result` in scope too
/// (`xa-mod-rw-type-lex`): qualified with an empty scope, a parameter `lim` read by
/// `-> ((i64 p (funcall lim p)) (< result 10))` became the module helper `m/lim`. A one-field `(record (:a Foo))` is no
/// `(T pred)` either: its field rewritten as a predicate expression, a parameter `Foo` hid the module type `m/Foo`. A type
/// application keeps that scope as well, so a container's element spec still reads a parameter `lim` in `-> (vec (i64 p
/// (funcall lim p)))`, and a container whose element types reach a spec (`xa-mod-ctr-spec-p`) is that type even when the
/// spec reads `result`: as a predicate, `(i64 p (> p (len result)))` had its binder `p` qualified like a module helper.
pub fn xa_mod_rw_ret_sig(rawret: Val, lex: Val, env: Val) -> Val {
    let typmap = xa_mod_all_types_env(env);
    let fntps = xa_nth_safe(11, env);
    if (pairp(rawret) &&
        al_truthy(&(xa_proper_list_p(rawret))) &&
        pairp(tail(rawret)) &&
        tail(tail(rawret)).is_none()) {
        let t0 = head(rawret);
        let p0 = nth(1, rawret);
        let rlex = xa_avl_put("result", true, lex);
        let res_is_tp = ((!fntps.is_none()) && (!((xa_sb_has_p("result", fntps)).is_none())));
        let ment_res = (if res_is_tp.is_none() { xa_ret_mentions_result_p(p0) } else { None });
        if (pairp(t0) && al_truthy(&(xa_ref_ret_pred_form_p(p0, xa_mod_result_tn(env), fntps)))) {
            vec![xa_mod_rw_type_lex(t0, fntps, env, rlex), xa_mod_rw_expr(p0, rlex, env)]
        } else if al_truthy(&(xa_mod_ret_result_p(t0, p0, env, fntps))) {
            vec![xa_mod_rw_type(t0, fntps, env), xa_mod_rw_expr(p0, rlex, env)]
        } else if pairp(p0).is_none() {
            xa_mod_rw_type(rawret, fntps, env)
        } else if symbolp(t0) {
            let ts = string_downcase(t0.to_string());
            if (al_truthy(&(xa_xif_lenvec_ret_p(rawret))) ||
                al_truthy(&(xa_str_in(ts, "values", "fn", "struct", "?", "tuple", "record", "!record")))) {
                xa_mod_rw_type_lex(
                    rawret,
                    fntps,
                    env,
                    (if al_truthy(&(xa_str_in(ts, "values", "?", "record", "!record"))) { rlex } else { None })
                )
            } else {
                let ar = xa_mod_type_arity(t0, env);
                if (((!ar.is_none()) && (ar == 1) && ment_res.is_none()) ||
                    (al_truthy(&(xa_str_in(ts, "list", "vec", "pvec", "!vec", "future", "pid"))) &&
                        ment_res.is_none() &&
                        (xa_ret_pred_head_ctx_p(p0, vec![sym("env"), env])).is_none()) ||
                    al_truthy(&(xa_mod_ctr_spec_p(rawret, fntps, env)))) {
                    xa_mod_rw_type_lex(rawret, fntps, env, rlex)
                } else {
                    vec![xa_mod_rw_type(t0, fntps, env), xa_mod_rw_expr(p0, rlex, env)]
                }
            }
        } else {
            vec![xa_mod_rw_type(t0, fntps, env), xa_mod_rw_expr(p0, rlex, env)]
        }
    } else {
        xa_mod_rw_type_lex(rawret, fntps, env, xa_avl_put("result", true, lex))
    }
}

/// True when the `result` of a two-element `(T result)` return is its predicate rather than a type argument, as
/// alien-eval's `xae-mod-rw-ret-sig` reads it: `T` is a template hole or a symbol heading no wrapper or compound type,
/// and neither a type parameter nor a 0-arity type the module sees is named `result`, the one type a bare `result` can
/// stand for. Qualified as a type, `-> (Port result)` beside an imported `(Result a e)` became `(Port r/result)`.
pub fn xa_mod_ret_result_p(t0: Val, p0: Val, env: Val, tpset: Val) -> Val {
    if symbolp(p0) {
        if (xa_ref_low2(p0) == "result") {
            if al_truthy(&(al_or(
                    xa_mtp_hole_p(t0),
                    || (
                        symbolp(t0) &&
                        (
                            (!t0.is_none()) &&
                            (xa_str_in(xa_ref_low(t0), "values", "fn", "function", "struct", "?", "tuple", "record", "!record")).is_none()
                        )
                    )
                ))) {
                ((xa_sb_has_p("result", tpset)).is_none() && (!(xa_mod_type_arity(p0, env) == 0)))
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

/// The type arities `xa-ref-ret-pred-form-p` reads for a module or template return: `result` at arity 0 when a 0-arity
/// type of that name is in scope (`xa-mod-type-arity`), else none. Read with none, a compound-head `((? Port) result)` or
/// `((record ...) result)` beside a 0-arity `Result` compiled as a refinement inside a module, while the same return at
/// top level is the invalid type it spells.
pub fn xa_mod_result_tn(env: Val) -> Val {
    if (xa_mod_type_arity(sym("result"), env) == 0) {
        xa_avl_put("result", 0, None)
    } else {
        None
    }
}

/// Qualifies field type annotations on a `struct`/`defstruct` or ADT variant while preserving generic type parameters.
/// Extra spec elements and an improper tail are kept verbatim, so the field validator still rejects them after expansion.
pub fn xa_mod_rw_struct_fields(fields: Val, tpset: Val, env: Val, acc: Val) -> Val {
    if fields.is_none() {
        reverse(acc)
    } else if (!pairp(fields)) {
        xa_rev_prepend(acc, fields)
    } else {
        let sp = head(fields);
        if (pairp(sp) && pairp(tail(sp))) {
            xa_mod_rw_struct_fields(tail(fields), tpset, env, cons(
                cons(
                    head(sp),
                    cons(
                        xa_mod_rw_type_lex(nth(1, sp), tpset, env, xa_mod_field_lex(sp)),
                        xa_mod_rw_field_tail(sp, env)
                    )
                ),
                acc
            ))
        } else {
            xa_mod_rw_struct_fields(tail(fields), tpset, env, cons(sp, acc))
        }
    }
}

/// Qualifies ADT variant constructor names with the current module prefix, auto-promotes bare 0-arity type
/// fields in the module's scope before qualifying each variant's field types, and keeps malformed variants
/// and an improper variant tail verbatim for the post-expansion `data` validator.
pub fn xa_mod_rw_data_vars(vars: Val, curmod: Val, alltyps: Val, tpset: Val, env: Val, acc: Val) -> Val {
    if vars.is_none() {
        reverse(acc)
    } else if (!pairp(vars)) {
        xa_rev_prepend(acc, vars)
    } else {
        let v = head(vars);
        if symbolp(v) {
            let vn = string_downcase(v.to_string());
            let nv = (if curmod.is_none() { v } else { string_to_symbol(concat(curmod, concat("/", vn))) });
            xa_mod_rw_data_vars(tail(vars), curmod, alltyps, tpset, env, cons(nv, acc))
        } else if pairp(v) {
            let vn = string_downcase(head(v).to_string());
            let nv = (if curmod.is_none() { head(v) } else { string_to_symbol(concat(curmod, concat("/", vn))) });
            let fspecs = xa_mac_rewrite_fields_type_promote(tail(v), alltyps, tpset, None);
            let rfs = xa_mod_rw_struct_fields(fspecs, tpset, env, None);
            xa_mod_rw_data_vars(tail(vars), curmod, alltyps, tpset, env, cons(cons(nv, rfs), acc))
        } else {
            xa_mod_rw_data_vars(tail(vars), curmod, alltyps, tpset, env, cons(v, acc))
        }
    }
}

/// Qualifies a top-level `struct`/`data` header symbol (or generic `(Name T...)` head) with the current module prefix.
pub fn xa_mod_rw_top_hdr(hdr: Val, curmod: Val) -> Val {
    if curmod.is_none() {
        hdr
    } else if symbolp(hdr) {
        string_to_symbol(concat(curmod, concat("/", string_downcase(hdr.to_string()))))
    } else {
        cons(
            string_to_symbol(concat(curmod, concat("/", string_downcase(head(hdr).to_string())))),
            tail(hdr)
        )
    }
}

/// Attaches a function-scoped type-parameter set to slot 11 of a module rewrite environment so `tparams` stay unprefixed.
pub fn xa_mod_env_with_tpset(env: Val, tpset: Val) -> Val {
    vec![
        xa_nth_safe(0, env),
        xa_nth_safe(1, env),
        xa_nth_safe(2, env),
        xa_nth_safe(3, env),
        xa_nth_safe(4, env),
        xa_nth_safe(5, env),
        xa_nth_safe(6, env),
        xa_nth_safe(7, env),
        xa_nth_safe(8, env),
        xa_nth_safe(9, env),
        xa_nth_safe(10, env),
        tpset,
        xa_nth_safe(12, env),
        xa_nth_safe(13, env)
    ]
}

/// Resolves the trait names of one `(a Ord ...)` constrained type parameter of a `def` header in the module's
/// scope, so a generic constrained by a module trait names the one canonical trait `m/Ord`.
pub fn xa_mod_rw_hdr_tnames(ts: Val, env: Val, acc: Val) -> Val {
    if ts.is_none() {
        reverse(acc)
    } else if (!pairp(ts)) {
        xa_rev_prepend(acc, ts)
    } else {
        xa_mod_rw_hdr_tnames(tail(ts), env, cons((if symbolp(head(ts)) { xa_mod_rw_sym(head(ts), None, None, env) } else { head(ts) }), acc))
    }
}

/// Resolves the trait constraints of one header type parameter, leaving a plain or malformed one untouched.
pub fn xa_mod_rw_hdr_tcon(p: Val, env: Val) -> Val {
    if (pairp(p) && al_truthy(&(xa_proper_list_p(p))) && symbolp(head(p)) && pairp(tail(p))) {
        cons(head(p), xa_mod_rw_hdr_tnames(tail(p), env, None))
    } else {
        p
    }
}

/// Resolves every trait constraint of a `(f (a Ord) !e)` generic header; a plain `f` header has none.
pub fn xa_mod_rw_hdr_tcons(ps: Val, env: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else if (!pairp(ps)) {
        xa_rev_prepend(acc, ps)
    } else if al_truthy(&(xa_trmp_kw_p(head(ps)))) {
        xa_rev_prepend(
            acc,
            cons(
                head(ps),
                xa_mod_rw_where_cons(tail(ps), xa_mod_pimpl_tp_set(reverse(acc), xa_nth_safe(11, env)), env, None)
            )
        )
    } else {
        xa_mod_rw_hdr_tcons(tail(ps), env, cons(xa_mod_rw_hdr_tcon(head(ps), env), acc))
    }
}

/// Resolves the Wave-T15 `:where` constraints of a generic header in the module's scope: each trait name, and
/// the associated type names and types of their arguments, with the header's own type parameters `tpset` kept.
pub fn xa_mod_rw_where_cons(cs: Val, tpset: Val, env: Val, acc: Val) -> Val {
    if pairp(cs).is_none() {
        reverse(acc)
    } else {
        let c = head(cs);
        xa_mod_rw_where_cons(tail(cs), tpset, env, cons(
            (if al_truthy(&(xa_trmp_eq_con_p(c))) { cons(head(c), xa_mod_rw_type_all(tail(c), tpset, env, None)) } else { (if (pairp(c) && al_truthy(&(xa_proper_list_p(c))) && symbolp(head(c)) && (!head(c).is_none())) { cons(xa_mod_rw_sym(head(c), None, None, env), xa_mod_rw_type_all(tail(c), tpset, env, None)) } else { c }) }),
            acc
        ))
    }
}

/// Qualifies every type of a list in the module's scope.
pub fn xa_mod_rw_type_all(ts: Val, tpset: Val, env: Val, acc: Val) -> Val {
    if pairp(ts).is_none() {
        reverse(acc)
    } else {
        xa_mod_rw_type_all(tail(ts), tpset, env, cons(xa_mod_rw_type(head(ts), tpset, env), acc))
    }
}

/// Resolves the trait constraints of a definition header before it is qualified.
pub fn xa_mod_rw_def_hdr_cons(hdr: Val, env: Val) -> Val {
    if (pairp(hdr) && al_truthy(&(xa_proper_list_p(hdr))) && symbolp(head(hdr))) {
        cons(head(hdr), xa_mod_rw_hdr_tcons(tail(hdr), env, None))
    } else {
        hdr
    }
}

/// Rewrites a `def`/`defun` form: qualifies its name, marks non-exported module defs `defun-local`, and
/// qualifies signature/body.
pub fn xa_mod_rw_def_form(f: Val, env: Val) -> Val {
    let curmod = nth(0, env);
    let hn = string_downcase(head(f).to_string());
    let hdr = nth(1, f);
    let isgen = pairp(hdr);
    let hinfo = (if al_truthy(&(isgen)) { xa_parse_fn_hdr(hdr, "Function error") } else { None });
    let lowfn = (if al_truthy(&(isgen)) { nth(0, hinfo) } else { string_downcase(hdr.to_string()) });
    let nhdr = xa_mod_rw_top_hdr(xa_mod_rw_def_hdr_cons(hdr, env), curmod);
    let env1 = if al_truthy(&(isgen)) {
        xa_mod_env_with_tpset(env, xa_str_list_to_avl(nth(2, hinfo), None))
    } else {
        env
    };
    let expmap = (if curmod.is_none() { None } else { nth(0, tail(xa_avl_get(curmod, nth(6, env)))) });
    let isloc = (
        (hn == "def-") ||
        ((hn == "defun-local") || ((!curmod.is_none()) && (xa_sb_has_p(lowfn, expmap)).is_none()))
    );
    let outhd = (if al_truthy(&(isloc)) { sym("defun-local") } else { sym("defun") });
    let pr = xa_mod_rw_params(nth(2, f), None, env1);
    let nparams = nth(0, pr);
    let lex0 = nth(1, pr);
    let sig = xa_split_defun_sig(tail(tail(tail(f))));
    let hasret = nth(0, sig);
    let nret = (if al_truthy(&(hasret)) { xa_mod_rw_ret_sig(nth(1, sig), lex0, env1) } else { None });
    let hascap = nth(2, sig);
    let rawcap = nth(3, sig);
    let nbody = xa_mod_rw_contracts_body(nth(4, sig), lex0, env1, None);
    let withcap = (if al_truthy(&(hascap)) { cons(rawcap, nbody) } else { nbody });
    let nrest = (if al_truthy(&(hasret)) { cons(sym("->"), cons(nret, withcap)) } else { withcap });
    cons(outhd, cons(nhdr, cons(nparams, nrest)))
}

/// Copies module type-arity entries into a temporary `__typ_decl:` AVL table for `xa-mac-struct-fields-in-with`.
pub fn xa_mod_put_tdecls(ks: Val, typmap: Val, stbl: Val) -> Val {
    if ks.is_none() {
        stbl
    } else {
        let k = head(ks);
        let thit = xa_avl_get(k, typmap);
        let ar = (if thit.is_none() { 0 } else { tail(thit) });
        xa_mod_put_tdecls(tail(ks), typmap, xa_avl_put(concat("__typ_decl:", k), vec![true, ar, None], stbl))
    }
}

/// Collects `defmacro` parameter names (including dotted rest args, ignoring `&rest`) into the macro's lexical scope.
pub fn xa_mod_mac_param_lex(ps: Val, lex: Val) -> Val {
    if ps.is_none() {
        lex
    } else if symbolp(ps) {
        xa_avl_put(string_downcase(ps.to_string()), true, lex)
    } else if pairp(ps) {
        let p = head(ps);
        if (symbolp(p) && (string_downcase(p.to_string()) == "&rest").is_none()) {
            xa_mod_mac_param_lex(tail(ps), xa_avl_put(string_downcase(p.to_string()), true, lex))
        } else {
            xa_mod_mac_param_lex(tail(ps), lex)
        }
    } else {
        lex
    }
}

/// the same environment in macro-time mode: templates are qualified and flowing helpers are called through their copies
pub fn xa_mod_env_mt(env: Val) -> Val {
    vec![
        nth(0, env),
        nth(1, env),
        nth(2, env),
        nth(3, env),
        nth(4, env),
        nth(5, env),
        nth(6, env),
        true,
        nth(8, env),
        nth(9, env),
        nth(10, env),
        xa_nth_safe(11, env),
        xa_nth_safe(12, env),
        xa_nth_safe(13, env)
    ]
}

/// names of the module's function definitions that some flowing position names (they get a macro-time copy)
pub fn xa_mfl_copyset(forms: Val, fv: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        acc
    } else {
        let f = head(forms);
        let fn0 = (if (pairp(f) && pairp(tail(f))) { xa_def_hdr_name(nth(1, f)) } else { None });
        xa_mfl_copyset(tail(forms), fv, if (pairp(f) &&
                symbolp(head(f)) &&
                (!fn0.is_none()) &&
                pairp(tail(tail(f))) &&
                al_truthy(&({
                    let hn = string_downcase(head(f).to_string());
                    ((hn == "def") || ((hn == "defun") || ((hn == "def-") || (hn == "defun-local"))))
                })) &&
                (!((xa_sb_has_p(string_downcase(fn0.to_string()), fv)).is_none()))) {
            xa_avl_put(string_downcase(fn0.to_string()), true, acc)
        } else {
            acc
        })
    }
}

/// the macro-time copy of a flowing helper definition: same source, qualified templates, copy-calling, fresh name
pub fn xa_mod_rw_def_copy(f: Val, env: Val) -> Val {
    let curmod = nth(0, env);
    let hdr = nth(1, f);
    let fn0 = xa_def_hdr_name(hdr);
    let lowfn = (if fn0.is_none() { "" } else { string_downcase(fn0.to_string()) });
    if ((!curmod.is_none()) && (!fn0.is_none()) && (!((xa_sb_has_p(lowfn, nth(10, env))).is_none()))) {
        let mhsym = string_to_symbol(concat("__xa_mh_", lowfn));
        let mhhdr = (if pairp(hdr) { cons(mhsym, tail(hdr)) } else { mhsym });
        let cf = xa_mod_rw_def_form(cons(head(f), cons(mhhdr, tail(tail(f)))), xa_mod_env_mt(env));
        cons(sym("defun-local"), tail(cf))
    } else {
        None
    }
}

/// Qualifies a `defmacro` name and rewrites its body in macro-time hygiene mode (`xa-mod-env-mt`).
pub fn xa_mod_rw_defmacro_form(f: Val, env: Val) -> Val {
    if (xa_proper_list_p(f).is_none() || (xa_list_len(f) < 4) || (symbolp(nth(1, f))).is_none()) {
        panic!("{}", "Malformed defmacro: expected (defmacro name (params...) body...)");
    } else {
        let curmod = nth(0, env);
        let fnm = nth(1, f);
        let lowfn = string_downcase(fnm.to_string());
        let nfnm = (if curmod.is_none() { fnm } else { string_to_symbol(concat(curmod, concat("/", lowfn))) });
        let ps = nth(2, f);
        let lex0 = xa_mod_mac_param_lex(ps, None);
        let env2 = if (curmod.is_none() && (nth(4, env)).is_none() && (nth(5, env)).is_none()) {
            env
        } else {
            xa_mod_env_mt(env)
        };
        let nbody = xa_mod_rw_exprs_rev(tail(tail(tail(f))), lex0, env2, None);
        cons(sym("defmacro"), cons(nfnm, cons(ps, nbody)))
    }
}

/// Qualifies the name a `trait` declaration binds inside a module (`Ord` -> `m/Ord`). A declared name is a
/// binder, never a reference, so a `/` written by hand is rejected with the trait pass's own diagnostic: a
/// qualified binder would otherwise claim a name another module owns.
pub fn xa_mod_rw_trait_name(s: Val, curmod: Val) -> Val {
    let nm = string_downcase(s.to_string());
    if (string_find(nm, "/", 0) >= 0) {
        panic!("{}", concat("Trait error: invalid trait name ", nm));
    } else if curmod.is_none() {
        string_to_symbol(nm)
    } else {
        string_to_symbol(concat(curmod, concat("/", nm)))
    }
}

/// Qualifies a method name a `trait` or `impl` block declares inside a module (`cmp` -> `m/cmp`). An impl of
/// another module's trait defines its methods under the module writing it, which is what keeps each impl body
/// with the privacy of its own module; a `/` written by hand is rejected as in a trait declaration.
pub fn xa_mod_rw_method_name(s: Val, curmod: Val, tdisp: Val) -> Val {
    let nm = string_downcase(s.to_string());
    if (string_find(nm, "/", 0) >= 0) {
        panic!("{}", concat("Trait error: invalid method name ", concat(nm, concat(" in trait ", tdisp))));
    } else if curmod.is_none() {
        string_to_symbol(nm)
    } else {
        string_to_symbol(concat(curmod, concat("/", nm)))
    }
}

/// Collects the type-parameter names of a `(Name a)` trait header into a lexical set, so the trait's own type
/// parameter stays unqualified in every method signature.
pub fn xa_mod_tp_set(ps: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        acc
    } else {
        xa_mod_tp_set(tail(ps), if symbolp(head(ps)) {
            xa_avl_put(string_downcase(head(ps).to_string()), true, acc)
        } else {
            acc
        })
    }
}

/// Qualifies the `requires` / `ensures` / `decreases` clauses that may follow a trait method's signature (no body
/// follows them, so unlike a function's contracts every remaining clause is one).
pub fn xa_mod_rw_trait_ctrs(cs: Val, lex: Val, env: Val, acc: Val) -> Val {
    if pairp(cs).is_none() {
        reverse(acc)
    } else {
        let c = head(cs);
        if (pairp(c) && symbolp(head(c)) && al_truthy(&(xa_proper_list_p(c)))) {
            let elex = if (string_downcase(head(c).to_string()) == "ensures") {
                xa_avl_put("result", true, lex)
            } else {
                lex
            };
            xa_mod_rw_trait_ctrs(tail(cs), lex, env, cons(cons(head(c), xa_mod_rw_exprs(tail(c), elex, env)), acc))
        } else {
            xa_mod_rw_trait_ctrs(tail(cs), lex, env, cons(c, acc))
        }
    }
}

/// Qualifies the `-> R [!eff] [contracts ...]` tail of one trait method signature, leaving a malformed tail for
/// the trait validator to report. The return goes through `xa-mod-rw-ret-sig`, as an impl method's does: read as a
/// plain type, a `-> (i64 (pos-p result))` return left `pos-p` bare while the impl's became `m/pos-p`, and every
/// impl was rejected for returning a different type.
pub fn xa_mod_rw_trait_msig(rest: Val, lex: Val, env: Val) -> Val {
    if (
        pairp(rest) &&
        (symbolp(head(rest)) && ((head(rest).to_string() == "->") && pairp(tail(rest))))
    ).is_none() {
        rest
    } else {
        let nret = xa_mod_rw_ret_sig(nth(1, rest), lex, env);
        let tail_2 = tail(tail(rest));
        let has = (if pairp(tail_2) { xa_tr_cap_spec_p(head(tail_2)) } else { None });
        let ctrs = xa_mod_rw_trait_ctrs((if al_truthy(&(has)) { tail(tail_2) } else { tail_2 }), lex, env, None);
        let wcap = (if al_truthy(&(has)) { cons(head(tail_2), ctrs) } else { ctrs });
        cons(head(rest), cons(nret, wcap))
    }
}

/// Qualifies one `(m ((x a) ...) -> R ...)` trait method declaration: its name becomes a member of the enclosing
/// module and every type and contract expression is resolved in the module's scope. A Wave-T11 default method
/// `(def le ((x a) (y a)) -> bool ...)` is qualified like an impl method, so the module prefix lands on the
/// method name (`m/le`, a real exported member) and never on the `def` keyword that heads the entry.
pub fn xa_mod_rw_trait_method(m: Val, curmod: Val, tpset: Val, env: Val, tdisp: Val) -> Val {
    if (xa_tr_chk_trait_entry(m, tdisp)).is_none() {
        m
    } else if al_truthy(&(xa_mod_trait_def_entry_p(m))) {
        xa_mod_rw_impl_method(m, curmod, xa_mod_env_with_tpset(env, tpset), tdisp)
    } else if (if pairp(m) {
        if symbolp(head(m)) {
            if (!head(m).is_none()) {
                (if al_truthy(&(xa_proper_list_p(m))) { pairp(tail(m)) } else { None })
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }).is_none() {
        m
    } else {
        let nm = xa_mod_rw_method_name(head(m), curmod, tdisp);
        let env1 = xa_mod_env_with_tpset(env, tpset);
        let pr = xa_mod_rw_params(nth(1, m), None, env1);
        let nsig = xa_mod_rw_trait_msig(tail(tail(m)), nth(1, pr), env1);
        cons(nm, cons(nth(0, pr), nsig))
    }
}

/// Qualifies every method declaration of one trait, parsing an optional `:super <spec>` clause rather than
/// mistaking the keyword's spec for a method declaration. The spec's trait names resolve in the module's own
/// scope, so `:super (Eq a)` written inside `(module m ...)` becomes `:super (m/Eq a)` and `:super (m1/Eq a)`
/// keeps the one canonical identity of the imported trait; `((Eq a) (Show a))` resolves each entry. Neither the
/// `:super` keyword nor any entry of its spec is ever qualified as a trait method.
pub fn xa_mod_rw_trait_methods(ms: Val, curmod: Val, tpset: Val, env: Val, tdisp: Val, acc: Val) -> Val {
    if pairp(ms).is_none() {
        reverse(acc)
    } else if (al_truthy(&(xa_tr_super_kw_p(head(ms)))) && pairp(tail(ms))) {
        xa_mod_rw_trait_methods(tail(tail(ms)), curmod, tpset, env, tdisp, cons(xa_mod_rw_super_spec(nth(1, ms), env), cons(head(ms), acc)))
    } else if al_truthy(&(xa_trmp_assoc_entry_p(head(ms)))) {
        xa_mod_rw_trait_methods(tail(ms), curmod, tpset, env, tdisp, cons(xa_mod_rw_assoc_decl(head(ms), curmod, env, tdisp), acc))
    } else {
        xa_mod_rw_trait_methods(tail(ms), curmod, tpset, env, tdisp, cons(xa_mod_rw_trait_method(head(ms), curmod, tpset, env, tdisp), acc))
    }
}

/// Resolves the trait names of a `:super` clause spec in the module's scope. A single `(Eq a)` entry and the
/// `((Eq a) (Show a))` list of several are told apart exactly as `xa-tr-split-super` tells them apart, by
/// whether the spec's first element is the trait name or a nested entry; a malformed spec is left for the
/// trait validator to report.
pub fn xa_mod_rw_super_spec(spec: Val, env: Val) -> Val {
    if (if pairp(spec) { xa_proper_list_p(spec) } else { None }).is_none() {
        spec
    } else if symbolp(head(spec)) {
        xa_mod_rw_super_entry(spec, env)
    } else {
        xa_mod_rw_super_list(spec, env, None)
    }
}

/// Resolves each entry of a multi-supertrait `:super` spec.
pub fn xa_mod_rw_super_list(es: Val, env: Val, acc: Val) -> Val {
    if es.is_none() {
        reverse(acc)
    } else if (!pairp(es)) {
        xa_rev_prepend(acc, es)
    } else {
        xa_mod_rw_super_list(tail(es), env, cons(xa_mod_rw_super_entry(head(es), env), acc))
    }
}

/// Resolves one `(Super a)` entry of a `:super` clause: only the trait name is qualified, the declaring trait's
/// own type parameter stays exactly as written.
pub fn xa_mod_rw_super_entry(e: Val, env: Val) -> Val {
    if (pairp(e) && al_truthy(&(xa_proper_list_p(e))) && symbolp(head(e)) && (!head(e).is_none())) {
        cons(xa_mod_rw_sym(head(e), None, None, env), tail(e))
    } else {
        e
    }
}

/// Qualifies a `(trait (Name a) ...)` declaration written inside `(module m ...)`: the trait becomes `m/Name` and
/// each method `m/<method>`, the names an importer of `m` reaches them by, so a trait is exported, kept private
/// and aliased exactly as a struct or a function of the same module is.
pub fn xa_mod_rw_trait_form(f: Val, env: Val) -> Val {
    let curmod = nth(0, env);
    let hdr = (if pairp(tail(f)) { nth(1, f) } else { None });
    let _sh = if (al_truthy(&(xa_proper_list_p(f))) &&
            pairp(hdr) &&
            al_truthy(&(xa_proper_list_p(hdr))) &&
            symbolp(head(hdr))) {
        true
    } else {
        panic!("{}", "Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...)")
    };
    let tdisp = string_downcase(head(hdr).to_string());
    let nname = xa_mod_rw_trait_name(head(hdr), curmod);
    let tpset = xa_mod_tp_set(tail(hdr), None);
    let nms = xa_mod_rw_trait_methods(tail(tail(f)), curmod, tpset, env, tdisp, None);
    cons(head(f), cons(cons(nname, tail(hdr)), nms))
}

/// Qualifies one `(def method ((x T) ...) -> R body)` of an impl block: the method name is qualified by the
/// module writing the impl, and its signature, contracts and body are resolved in that module's scope.
pub fn xa_mod_rw_impl_method(d: Val, curmod: Val, env: Val, tdisp: Val) -> Val {
    if (if pairp(d) {
        if symbolp(head(d)) {
            if al_truthy(&(xa_proper_list_p(d))) {
                if al_truthy(&(xa_str_in(string_downcase(head(d).to_string()), "def", "defun", "def-", "defun-local"))) {
                    (pairp(tail(d)) && (symbolp(nth(1, d)) && ((!((nth(1, d)).is_none())) && pairp(tail(tail(d))))))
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
    }).is_none() {
        d
    } else {
        let nm = xa_mod_rw_method_name(nth(1, d), curmod, tdisp);
        let pr = xa_mod_rw_params(nth(2, d), None, env);
        let lex = nth(1, pr);
        let sig = xa_split_defun_sig(tail(tail(tail(d))));
        let hasret = nth(0, sig);
        let nret = (if al_truthy(&(hasret)) { xa_mod_rw_ret_sig(nth(1, sig), lex, env) } else { None });
        let hascap = nth(2, sig);
        let nbody = xa_mod_rw_contracts_body(nth(4, sig), lex, env, None);
        let withcap = (if al_truthy(&(hascap)) { cons(nth(3, sig), nbody) } else { nbody });
        let nrest = (if al_truthy(&(hasret)) { cons(sym("->"), cons(nret, withcap)) } else { withcap });
        cons(head(d), cons(nm, cons(nth(0, pr), nrest)))
    }
}

/// Qualifies every method of one impl block.
pub fn xa_mod_rw_impl_methods(ds: Val, curmod: Val, env: Val, tdisp: Val, acc: Val) -> Val {
    if pairp(ds).is_none() {
        reverse(acc)
    } else {
        xa_mod_rw_impl_methods(tail(ds), curmod, env, tdisp, cons(
            if al_truthy(&(xa_trmp_assoc_entry_p(head(ds)))) {
                xa_mod_rw_assoc_bind(head(ds), env)
            } else {
                xa_mod_rw_impl_method(head(ds), curmod, env, tdisp)
            },
            acc
        ))
    }
}

/// Qualifies a trait's `(:type Name Bound ...)` entry inside a module: the name becomes the member `m/Name` (the
/// spelling the module's type scope resolves `Name` to) and each bound resolves as a trait.
pub fn xa_mod_rw_assoc_decl(e: Val, curmod: Val, env: Val, tdisp: Val) -> Val {
    if (al_truthy(&(xa_proper_list_p(e))) &&
        pairp(tail(e)) &&
        symbolp(nth(1, e)) &&
        (!((nth(1, e)).is_none()))) {
        cons(
            head(e),
            cons(
                xa_mod_rw_method_name(nth(1, e), curmod, tdisp),
                xa_mod_rw_hdr_tnames(tail(tail(e)), env, None)
            )
        )
    } else {
        e
    }
}

/// Qualifies an impl's `(:type Name T)` binding: the name resolves as a type-scope member, `T` as a type (the
/// impl's own type parameters are already in the environment's type-parameter scope).
pub fn xa_mod_rw_assoc_bind(e: Val, env: Val) -> Val {
    if (al_truthy(&(xa_proper_list_p(e))) &&
        (xa_list_len(e) == 3) &&
        symbolp(nth(1, e)) &&
        (!((nth(1, e)).is_none()))) {
        vec![
            head(e),
            xa_mod_rw_sym(nth(1, e), xa_nth_safe(11, env), true, env),
            xa_mod_rw_type(nth(2, e), xa_nth_safe(11, env), env)
        ]
    } else {
        e
    }
}

/// Qualifies an `(impl ...)` declaration, concrete or parameterized. The two spellings are told apart by the
/// one shared predicate Pass A uses (`xa-tr-pimpl-form-p`), so module flattening and trait lowering can never
/// disagree about which shape a form has.
pub fn xa_mod_rw_impl_form(f: Val, env: Val) -> Val {
    if al_truthy(&(xa_tr_pimpl_form_p(f))) {
        xa_mod_rw_pimpl_form(f, env)
    } else {
        xa_mod_rw_cimpl_form(f, env)
    }
}

/// Qualifies a concrete `(impl (Trait Type) ...)` declaration: the trait name resolves through the module's own
/// declarations and imports to the one canonical identity `m/Trait` (rejecting a trait module `m` keeps private),
/// and the target type through the same type scope every signature uses, so one `(trait, type)` pair names one
/// impl across the whole program wherever either side was declared.
pub fn xa_mod_rw_cimpl_form(f: Val, env: Val) -> Val {
    let curmod = nth(0, env);
    let hdr = (if pairp(tail(f)) { nth(1, f) } else { None });
    let _sh = if (al_truthy(&(xa_proper_list_p(f))) &&
            pairp(hdr) &&
            al_truthy(&(xa_proper_list_p(hdr))) &&
            symbolp(head(hdr)) &&
            pairp(tail(hdr))) {
        true
    } else {
        panic!("{}", "Impl error: expected (impl (Trait Type) (def method ((x T) ...) -> R body) ...)")
    };
    let tdisp = string_downcase(head(hdr).to_string());
    let ntr = xa_mod_rw_sym(head(hdr), None, None, env);
    let ntys = xa_mod_rw_type_all(tail(hdr), None, env, None);
    let nds = xa_mod_rw_impl_methods(tail(tail(f)), curmod, env, tdisp, None);
    cons(head(f), cons(cons(ntr, ntys), nds))
}

/// Qualifies a parameterized `(impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)` declaration, the
/// bare `(impl (a) ...)` spelling of an unconstrained parameter included. The impl's own type parameters are
/// put in scope first, so they stay unqualified in the target type and in every method signature, while each
/// constraint trait, the header trait and the target constructor resolve exactly as in a concrete impl. Before
/// Wave-T11 this form fell into the concrete shape check and failed any program that declared a module.
pub fn xa_mod_rw_pimpl_form(f: Val, env: Val) -> Val {
    let curmod = nth(0, env);
    let tpsraw = nth(1, f);
    let hdr = nth(2, f);
    let _sh = if (al_truthy(&(xa_proper_list_p(f))) &&
            al_truthy(&(xa_proper_list_p(tpsraw))) &&
            al_truthy(&(xa_proper_list_p(hdr))) &&
            symbolp(head(hdr)) &&
            pairp(tail(hdr))) {
        true
    } else {
        panic!("{}", "Impl error: expected (impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)")
    };
    let tpset = xa_mod_pimpl_tp_set(tpsraw, xa_nth_safe(11, env));
    let env1 = xa_mod_env_with_tpset(env, tpset);
    let tdisp = string_downcase(head(hdr).to_string());
    let ntps = xa_mod_rw_pimpl_tps(tpsraw, env, None);
    let ntr = xa_mod_rw_sym(head(hdr), None, None, env);
    let ntys = xa_mod_rw_type_all(tail(hdr), tpset, env1, None);
    let nds = xa_mod_rw_impl_methods(tail(tail(tail(f))), curmod, env1, tdisp, None);
    cons(head(f), cons(ntps, cons(cons(ntr, ntys), nds)))
}

/// Collects the type-parameter names a parameterized impl declares, the bare `a` and the constrained
/// `(a Trait ...)` spellings alike, onto the enclosing type-parameter scope.
pub fn xa_mod_pimpl_tp_set(ps: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        acc
    } else {
        xa_mod_pimpl_tp_set(tail(ps), {
            let p = head(ps);
            if (symbolp(p) && (!p.is_none())) {
                xa_avl_put(string_downcase(p.to_string()), true, acc)
            } else if (pairp(p) && symbolp(head(p)) && (!head(p).is_none())) {
                xa_avl_put(string_downcase(head(p).to_string()), true, acc)
            } else {
                acc
            }
        })
    }
}

/// Resolves the trait names constraining each type parameter of a parameterized impl through the module's
/// scope (and the `:where` constraints after a keyword, as in a generic header), leaving a bare or malformed
/// parameter for the trait validator to report.
pub fn xa_mod_rw_pimpl_tps(ps: Val, env: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else if (!pairp(ps)) {
        xa_rev_prepend(acc, ps)
    } else if al_truthy(&(xa_trmp_kw_p(head(ps)))) {
        xa_rev_prepend(
            acc,
            cons(
                head(ps),
                xa_mod_rw_where_cons(tail(ps), xa_mod_pimpl_tp_set(reverse(acc), xa_nth_safe(11, env)), env, None)
            )
        )
    } else {
        xa_mod_rw_pimpl_tps(tail(ps), env, cons(xa_mod_rw_hdr_tcon(head(ps), env), acc))
    }
}

/// Explicit-stack Pass 2 of module expansion returning `(rewritten-forms . top-unqual)`: flattens `module` bodies,
/// processes `import`s, emits helper copies, and qualifies forms while preserving top-level unqualified imports.
pub fn xa_mod_rw_top_list_u(global_decls: Val, partial: Val, forms: Val, env: Val, stk: Val, acc: Val) -> Val {
    if forms.is_none() {
        if stk.is_none() {
            cons(reverse(acc), nth(4, env))
        } else {
            let top = head(stk);
            xa_mod_rw_top_list_u(global_decls, partial, tail(top), head(top), tail(stk), acc)
        }
    } else {
        let f = head(forms);
        let curmod = nth(0, env);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "module") {
                let mname = string_downcase((nth(1, f)).to_string());
                let mrec = tail(xa_avl_get(mname, nth(6, env)));
                let mfl = xa_mfl_module(tail(tail(f)));
                let menv = vec![
                    mname,
                    nth(1, mrec),
                    nth(2, mrec),
                    nth(3, mrec),
                    None,
                    None,
                    nth(6, env),
                    None,
                    tail(mfl),
                    head(mfl),
                    (if head(mfl).is_none() { None } else { xa_mfl_copyset(tail(tail(f)), head(mfl), None) }),
                    None,
                    xa_nth_safe(12, env),
                    xa_nth_safe(13, env)
                ];
                xa_mod_rw_top_list_u(global_decls, partial, tail(tail(f)), menv, cons(cons(env, tail(forms)), stk), acc)
            } else if (hn == "import") {
                let res = xa_mod_process_import(f, curmod, nth(1, env), nth(4, env), nth(5, env), nth(6, env), partial);
                let nenv = vec![
                    curmod,
                    nth(1, env),
                    nth(2, env),
                    nth(3, env),
                    head(res),
                    tail(res),
                    nth(6, env),
                    None,
                    nth(8, env),
                    nth(9, env),
                    nth(10, env),
                    xa_nth_safe(11, env),
                    xa_nth_safe(12, env),
                    xa_nth_safe(13, env)
                ];
                xa_mod_rw_top_list_u(global_decls, partial, tail(forms), nenv, stk, acc)
            } else if (hn == "export") {
                if curmod.is_none() {
                    xa_mod_rw_top_list_u(global_decls, partial, tail(forms), env, stk, cons(f, acc))
                } else {
                    xa_mod_rw_top_list_u(global_decls, partial, tail(forms), env, stk, acc)
                }
            } else if ((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) {
                let cp = xa_mod_rw_def_copy(f, env);
                xa_mod_rw_top_list_u(global_decls, partial, tail(forms), env, stk, if cp.is_none() {
                    cons(xa_mod_rw_def_form(f, env), acc)
                } else {
                    cons(cp, cons(xa_mod_rw_def_form(f, env), acc))
                })
            } else if (hn == "trait") {
                xa_mod_rw_top_list_u(global_decls, partial, tail(forms), env, stk, cons(xa_mod_rw_trait_form(f, env), acc))
            } else if (hn == "impl") {
                xa_mod_rw_top_list_u(global_decls, partial, tail(forms), env, stk, cons(xa_mod_rw_impl_form(f, env), acc))
            } else if (hn == "defmacro") {
                xa_mod_rw_top_list_u(global_decls, partial, tail(forms), env, stk, cons(xa_mod_rw_defmacro_form(f, env), acc))
            } else if ((hn == "struct") || (hn == "defstruct")) {
                let hinfo = xa_parse_type_hdr(nth(1, f), "Struct error");
                let _pchk = if al_truthy(&(xa_proper_list_p(f))) {
                    true
                } else {
                    panic!("{}", "Struct error: malformed struct form")
                };
                let tpset = xa_str_list_to_avl(nth(2, hinfo), None);
                let alltypmap = xa_mod_all_types_env(env);
                let alltyps = xa_mod_put_tdecls(xa_avl_keys_stk(vec![alltypmap], None), alltypmap, xa_avl_put("__all_tparams", tpset, global_decls));
                let fields0 = xa_mac_struct_fields_in_with(f, alltyps, tpset);
                let fields = xa_mac_rewrite_fields_type_promote(fields0, alltyps, tpset, None);
                let qname = (if curmod.is_none() { nth(0, hinfo) } else { concat(curmod, concat("/", nth(0, hinfo))) });
                let _fchk = xa_mac_validate_fields(fields, "Struct error", qname, None);
                let nhdr = xa_mod_rw_top_hdr(nth(1, f), curmod);
                let nfs = xa_mod_rw_struct_fields(fields, tpset, env, None);
                xa_mod_rw_top_list_u(global_decls, partial, tail(forms), env, stk, cons(cons(head(f), cons(nhdr, nfs)), acc))
            } else if (hn == "data") {
                let hinfo = xa_parse_type_hdr(nth(1, f), "Data error");
                let tpset = xa_str_list_to_avl(nth(2, hinfo), None);
                let alltypmap = xa_mod_all_types_env(env);
                let alltyps = xa_mod_put_tdecls(xa_avl_keys_stk(vec![alltypmap], None), alltypmap, xa_avl_put("__all_tparams", tpset, global_decls));
                let nhdr = xa_mod_rw_top_hdr(nth(1, f), curmod);
                let nvs = xa_mod_rw_data_vars(tail(tail(f)), curmod, alltyps, tpset, env, None);
                xa_mod_rw_top_list_u(global_decls, partial, tail(forms), env, stk, cons(cons(sym("data"), cons(nhdr, nvs)), acc))
            } else if (hn == "type") {
                if (xa_proper_list_p(f).is_none() || (!(xa_list_len(f) == 3))) {
                    panic!("{}", "Type error: expected (type Name Target)");
                } else {
                    let hinfo = xa_parse_type_hdr(nth(1, f), "Type error");
                    let tpset = xa_str_list_to_avl(nth(2, hinfo), None);
                    let nhdr = xa_mod_rw_top_hdr(nth(1, f), curmod);
                    let ntgt = xa_mod_rw_type(nth(2, f), tpset, env);
                    xa_mod_rw_top_list_u(global_decls, partial, tail(forms), env, stk, cons(vec![sym("type"), nhdr, ntgt], acc))
                }
            } else {
                let nf = xa_mod_rw_expr(f, None, env);
                let outf = (if curmod.is_none() { nf } else { vec![sym("__xa_mod_top"), curmod, nf] });
                xa_mod_rw_top_list_u(global_decls, partial, tail(forms), env, stk, cons(outf, acc))
            }
        } else {
            let nf = xa_mod_rw_expr(f, None, env);
            let outf = (if curmod.is_none() { nf } else { vec![sym("__xa_mod_top"), curmod, nf] });
            xa_mod_rw_top_list_u(global_decls, partial, tail(forms), env, stk, cons(outf, acc))
        }
    }
}

/// Records every non-exported `mod/name` symbol of one module into the module-privacy map.
pub fn xa_mod_priv_keys_loop(ks: Val, mname: Val, expmap: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let d = head(ks);
        let nacc = if (xa_sb_has_p(d, expmap)).is_none() {
            xa_avl_put(concat(mname, concat("/", d)), mname, acc)
        } else {
            acc
        };
        xa_mod_priv_keys_loop(tail(ks), mname, expmap, nacc)
    }
}

/// Builds the whole-program privacy map (`mod/name -> owning-mod`) across all declared modules.
pub fn xa_mod_build_privmap_loop(mnames: Val, modmap: Val, acc: Val) -> Val {
    if mnames.is_none() {
        acc
    } else {
        let mname = head(mnames);
        let mrec = tail(xa_avl_get(mname, modmap));
        let expmap = nth(0, mrec);
        let defmap = nth(1, mrec);
        let nacc = xa_mod_priv_keys_loop(xa_avl_keys_stk(vec![defmap], None), mname, expmap, acc);
        xa_mod_build_privmap_loop(tail(mnames), modmap, nacc)
    }
}

/// Increments the authorized definition count for a module-qualified `fn:`/`mac:`/`typ:` key.
pub fn xa_mod_ac_inc(key: Val, acc: Val) -> Val {
    let hit = xa_avl_get(key, acc);
    xa_avl_put(key, (if hit.is_none() { 1 } else { (tail(hit) + 1) }), acc)
}

/// Increments authorized definition counts for a list of generated symbol keys.
pub fn xa_mod_ac_inc_list(keys: Val, acc: Val) -> Val {
    if keys.is_none() {
        acc
    } else {
        xa_mod_ac_inc_list(tail(keys), xa_mod_ac_inc(head(keys), acc))
    }
}

/// Consumes one authorized slot for a module-qualified definition, failing if user/macro code forged an
/// unauthorized `mod/name` def.
pub fn xa_mod_ac_consume(key: Val, acc: Val) -> Val {
    let hit = xa_avl_get(key, acc);
    if (hit.is_none() || (tail(hit) <= 0)) {
        cons(None, acc)
    } else {
        cons(true, xa_avl_put(key, (tail(hit) - 1), acc))
    }
}

/// Generates authorized `fn:` keys for a module-qualified struct's `<name>-<field>` and `<name>-with-<field>` functions
/// (an improper tail is skipped: the expanded declaration is rejected later by the field validator).
pub fn xa_mod_struct_field_keys(sname: Val, fields: Val, acc: Val) -> Val {
    if (!pairp(fields)) {
        acc
    } else {
        let fnm = string_downcase(xa_mac_field_name(head(fields)).to_string());
        xa_mod_struct_field_keys(sname, tail(fields), cons(
            concat("fn:", concat(sname, concat("-", fnm))),
            cons(concat("fn:", concat(sname, concat("-with-", fnm))), acc)
        ))
    }
}

/// Generates the complete list of authorized `fn:` keys (`make-*`, `*-p`, accessors/updaters) for a module struct.
pub fn xa_mod_struct_gen_keys(sname: Val, fields: Val) -> Val {
    let mp = xa_split_mod_prefix(sname);
    let mk = concat("fn:", concat(head(mp), concat("make-", tail(mp))));
    let pr = concat("fn:", concat(sname, "-p"));
    xa_mod_struct_field_keys(sname, fields, vec![mk, pr])
}

/// Generates authorized `fn:` keys for an ADT variant's `<variant>-<field>` accessors, skipping an improper tail that the
/// expanded `data` validator rejects.
pub fn xa_mod_data_field_keys(vname: Val, fspecs: Val, acc: Val) -> Val {
    if (!pairp(fspecs)) {
        acc
    } else {
        let fnm = string_downcase(xa_mac_field_name(head(fspecs)).to_string());
        xa_mod_data_field_keys(vname, tail(fspecs), cons(concat("fn:", concat(vname, concat("-", fnm))), acc))
    }
}

/// Generates authorized `fn:` keys for every ADT variant's constructor, `-p` predicate, and field accessors, tolerating
/// malformed variants (rejected later by the expanded `data` validator).
pub fn xa_mod_data_var_keys(vars: Val, acc: Val) -> Val {
    if (!pairp(vars)) {
        acc
    } else {
        let v = head(vars);
        let vname = string_downcase((if pairp(v) { head(v) } else { v }).to_string());
        let fspecs = (if symbolp(v) { None } else { tail(v) });
        let a1 = cons(concat("fn:", vname), cons(concat("fn:", concat(vname, "-p")), acc));
        xa_mod_data_var_keys(tail(vars), xa_mod_data_field_keys(vname, fspecs, a1))
    }
}

/// Generates the complete list of authorized `fn:` keys for a module-qualified `data` declaration.
pub fn xa_mod_data_gen_keys(tname: Val, vars: Val) -> Val {
    xa_mod_data_var_keys(vars, vec![concat("fn:", concat(tname, "-p"))])
}

/// Associates a module-qualified struct/data type with its expansion-authorized `fn:` keys under `"exp:<tname>"`.
pub fn xa_mod_put_exp_keys(tname: Val, gkeys: Val, acc: Val) -> Val {
    let ehit = xa_avl_get(concat("exp:", tname), acc);
    let prev = (if ehit.is_none() { None } else { tail(ehit) });
    xa_avl_put(concat("exp:", tname), xa_append_fast(gkeys, prev), acc)
}

/// Tallies every legitimate module-qualified function, macro, struct, ADT, trait (`trt:<name>`) and impl (`imp:<module>`,
/// one per impl block a module writes) emitted by `xa-expand-modules` to block forged `/` declarations.
pub fn xa_mod_build_authcounts(stbl: Val, forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            let hn = string_downcase(head(f).to_string());
            if (((hn == "defun") || (hn == "defun-local") || (hn == "def") || (hn == "def-")) &&
                (!((xa_def_hdr_name(nth(1, f))).is_none()))) {
                let low = string_downcase((xa_def_hdr_name(nth(1, f))).to_string());
                if (string_find(low, "/", 0) >= 0) {
                    xa_mod_build_authcounts(stbl, tail(forms), xa_mod_ac_inc(concat("fn:", low), acc))
                } else {
                    xa_mod_build_authcounts(stbl, tail(forms), acc)
                }
            } else if ((hn == "trait") || (hn == "impl")) {
                let names = xa_mod_decl_names(hn, f);
                let own = (if names.is_none() { None } else { xa_tr_name_mod(head(names)) });
                xa_mod_build_authcounts(stbl, tail(forms), (if own.is_none() { acc } else { (if (hn == "trait") { xa_mod_ac_inc(concat("trt:", head(names)), acc) } else { xa_mod_ac_inc(concat("imp:", own), acc) }) }))
            } else if ((hn == "defmacro") && symbolp(nth(1, f))) {
                let low = string_downcase((nth(1, f)).to_string());
                if (string_find(low, "/", 0) >= 0) {
                    xa_mod_build_authcounts(stbl, tail(forms), xa_mod_ac_inc(concat("mac:", low), acc))
                } else {
                    xa_mod_build_authcounts(stbl, tail(forms), acc)
                }
            } else if ((hn == "struct") || (hn == "defstruct")) {
                let hinfo = xa_parse_type_hdr(nth(1, f), "Struct error");
                let sname = nth(0, hinfo);
                if (string_find(sname, "/", 0) >= 0) {
                    let tpset = xa_str_list_to_avl(nth(2, hinfo), None);
                    let fields = xa_mac_struct_fields_in_with(f, stbl, tpset);
                    let gkeys = xa_mod_struct_gen_keys(sname, fields);
                    let __th_1 = acc;
                    let __th_2 = xa_mod_ac_inc(concat("typ:", sname), __th_1);
                    let __th_3 = xa_mod_put_exp_keys(sname, gkeys, __th_2);
                    xa_mod_build_authcounts(stbl, tail(forms), __th_3)
                } else {
                    xa_mod_build_authcounts(stbl, tail(forms), acc)
                }
            } else if (hn == "data") {
                let hinfo = xa_parse_type_hdr(nth(1, f), "Data error");
                let tname = nth(0, hinfo);
                if (string_find(tname, "/", 0) >= 0) {
                    let gkeys = xa_mod_data_gen_keys(tname, tail(tail(f)));
                    let __th_1 = acc;
                    let __th_2 = xa_mod_ac_inc(concat("typ:", tname), __th_1);
                    let __th_3 = xa_mod_put_exp_keys(tname, gkeys, __th_2);
                    xa_mod_build_authcounts(stbl, tail(forms), __th_3)
                } else {
                    xa_mod_build_authcounts(stbl, tail(forms), acc)
                }
            } else if (hn == "type") {
                let hinfo = xa_parse_type_hdr(nth(1, f), "Type error");
                let tname = nth(0, hinfo);
                if (string_find(tname, "/", 0) >= 0) {
                    xa_mod_build_authcounts(stbl, tail(forms), xa_mod_ac_inc(concat("typ:", tname), acc))
                } else {
                    xa_mod_build_authcounts(stbl, tail(forms), acc)
                }
            } else {
                xa_mod_build_authcounts(stbl, tail(forms), acc)
            }
        } else {
            xa_mod_build_authcounts(stbl, tail(forms), acc)
        }
    }
}

/// Collects lowercase symbol names from a top-level import's `:only` list without throwing on malformed input.
pub fn xa_mod_imp_only_set(syms: Val, acc: Val) -> Val {
    if syms.is_none() {
        cons(true, acc)
    } else if (pairp(syms) && symbolp(head(syms)) && (!head(syms).is_none())) {
        xa_mod_imp_only_set(tail(syms), xa_avl_put(string_downcase(head(syms).to_string()), true, acc))
    } else {
        None
    }
}

/// Parses top-level import options to detect unqualified imports (`:as` absent) and any `:only` filter without throwing.
pub fn xa_mod_imp_unqual_opts(opts: Val, hasonly: Val, onlyset: Val) -> Val {
    if opts.is_none() {
        vec![true, hasonly, onlyset]
    } else if symbolp(head(opts)).is_none() {
        None
    } else {
        let ks = string_downcase(head(opts).to_string());
        if (ks == ":as") {
            None
        } else if (ks == ":only") {
            if (al_truthy(&(hasonly)) ||
                pairp(tail(opts)).is_none() ||
                (xa_proper_list_p(nth(1, opts))).is_none()) {
                None
            } else {
                let os = xa_mod_imp_only_set(nth(1, opts), None);
                if os.is_none() {
                    None
                } else {
                    xa_mod_imp_unqual_opts(tail(tail(opts)), true, tail(os))
                }
            }
        } else {
            None
        }
    }
}

/// Adds unqualified-imported exported type declarations from one module into `stbl` for top-level struct parsing.
pub fn xa_mod_imp_add_types(ks: Val, expmap: Val, typmap: Val, hasonly: Val, onlyset: Val, stbl: Val) -> Val {
    if ks.is_none() {
        stbl
    } else {
        let k = head(ks);
        if ((!((xa_sb_has_p(k, expmap)).is_none())) &&
            (hasonly.is_none() || (!((xa_sb_has_p(k, onlyset)).is_none())))) {
            let thit = xa_avl_get(k, typmap);
            let ar = (if thit.is_none() { 0 } else { tail(thit) });
            xa_mod_imp_add_types(tail(ks), expmap, typmap, hasonly, onlyset, xa_avl_put(concat("__typ_decl:", k), vec![true, ar, None], stbl))
        } else {
            xa_mod_imp_add_types(tail(ks), expmap, typmap, hasonly, onlyset, stbl)
        }
    }
}

/// Extends `stbl` with exported type declarations brought into scope by an unqualified top-level `(import ...)`.
pub fn xa_mod_imp_types_step(impform: Val, modmap: Val, stbl: Val) -> Val {
    if (xa_proper_list_p(impform).is_none() ||
        pairp(tail(impform)).is_none() ||
        (symbolp(nth(1, impform))).is_none()) {
        stbl
    } else {
        let mhit = xa_avl_get(string_downcase((nth(1, impform)).to_string()), modmap);
        if mhit.is_none() {
            stbl
        } else {
            let opts = xa_mod_imp_unqual_opts(tail(tail(impform)), None, None);
            if opts.is_none() {
                stbl
            } else {
                let mrec = tail(mhit);
                let typmap = nth(2, mrec);
                xa_mod_imp_add_types(xa_avl_keys_stk(vec![typmap], None), nth(0, mrec), typmap, nth(1, opts), nth(2, opts), stbl)
            }
        }
    }
}

/// Adds the names a top-level `struct`/`data`/`type`/`trait` declaration defines (type or trait name, constructor,
/// predicate, field accessors and updaters) to the top-level definition set, tracking unqualified imported types in
/// source order so single-field structs referencing imported types parse accurately before collision checks.
pub fn xa_mod_top_decl_defs(forms: Val, modmap: Val, stbl: Val, defs: Val) -> Val {
    if forms.is_none() {
        defs
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "import") {
                xa_mod_top_decl_defs(tail(forms), modmap, xa_mod_imp_types_step(f, modmap, stbl), defs)
            } else if ((hn == "struct") || (hn == "defstruct")) {
                let hinfo = xa_parse_type_hdr(nth(1, f), "Struct error");
                let sname = nth(0, hinfo);
                let d0 = xa_avl_put(
                    sname,
                    true,
                    xa_avl_put(concat("make-", sname), true, xa_avl_put(concat(sname, "-p"), true, defs))
                );
                let d1 = if al_truthy(&(xa_proper_list_p(f))) {
                    {
                        let fields = xa_mac_struct_fields_in_with(f, stbl, xa_str_list_to_avl(nth(2, hinfo), None));
                        if al_truthy(&(xa_proper_list_p(fields))) {
                            xa_mod_add_struct_defs(sname, fields, d0)
                        } else {
                            d0
                        }
                    }
                } else {
                    d0
                };
                xa_mod_top_decl_defs(tail(forms), modmap, stbl, d1)
            } else if (hn == "data") {
                let tname = nth(0, xa_parse_type_hdr(nth(1, f), "Data error"));
                xa_mod_top_decl_defs(tail(forms), modmap, stbl, xa_avl_put(tname, true, xa_avl_put(concat(tname, "-p"), true, defs)))
            } else if (hn == "type") {
                let tname = nth(0, xa_parse_type_hdr(nth(1, f), "Type error"));
                xa_mod_top_decl_defs(tail(forms), modmap, stbl, xa_avl_put(tname, true, defs))
            } else if ((hn == "trait") &&
                pairp(nth(1, f)) &&
                symbolp(head(nth(1, f))) &&
                (!((head(nth(1, f))).is_none()))) {
                xa_mod_top_decl_defs(tail(forms), modmap, stbl, xa_avl_put(string_downcase((head(nth(1, f))).to_string()), true, defs))
            } else {
                xa_mod_top_decl_defs(tail(forms), modmap, stbl, defs)
            }
        } else {
            xa_mod_top_decl_defs(tail(forms), modmap, stbl, defs)
        }
    }
}

/// Checks whether `xs` is a proper list of non-empty strings (for validating `__xa_mod_meta` lists).
pub fn xa_mod_valid_str_list_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs).is_none() {
        None
    } else if (stringp(head(xs)) && (head(xs).len() > 0)) {
        xa_mod_valid_str_list_p(tail(xs))
    } else {
        None
    }
}

/// Checks whether `xs` is a proper list of `(name . arity)` pairs with non-empty string names and non-negative fixnum arities.
pub fn xa_mod_valid_typ_list_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs).is_none() {
        None
    } else {
        let e = head(xs);
        if (pairp(e) &&
            stringp(head(e)) &&
            (head(e).len() > 0) &&
            numberp(tail(e)) &&
            al_truthy(&(xa_fixnum_fits(tail(e)))) &&
            (tail(e) >= 0)) {
            xa_mod_valid_typ_list_p(tail(xs))
        } else {
            None
        }
    }
}

/// Validates the shape and invariants of an `(__xa_mod_meta name exps typs nullaries macs)` XIF record.
pub fn xa_mod_valid_meta_p(m: Val) -> Val {
    if pairp(m) {
        if al_truthy(&(xa_proper_list_p(m))) {
            if (xa_list_len(m) == 6) {
                if symbolp(head(m)) {
                    if (string_downcase(head(m).to_string()) == "__xa_mod_meta") {
                        if stringp(nth(1, m)) {
                            if al_truthy(&(xa_mod_valid_name_p(string_downcase(nth(1, m))))) {
                                if al_truthy(&(xa_mod_valid_str_list_p(nth(2, m)))) {
                                    if al_truthy(&(xa_mod_valid_typ_list_p(nth(3, m)))) {
                                        if al_truthy(&(xa_mod_valid_str_list_p(nth(4, m)))) {
                                            xa_mod_valid_str_list_p(nth(5, m))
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
        } else {
            None
        }
    } else {
        None
    }
}

/// Inserts every lowercased string in `xs` into an AVL map bound to `val`.
pub fn xa_mod_avl_from_strs(xs: Val, val: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_mod_avl_from_strs(tail(xs), val, xa_avl_put(string_downcase(head(xs)), val, acc))
    }
}

/// Inserts every `(name . arity)` entry in `xs` into a type-arity AVL map.
pub fn xa_mod_avl_from_typs(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let e = head(xs);
        xa_mod_avl_from_typs(tail(xs), xa_avl_put(string_downcase(head(e)), tail(e), acc))
    }
}

/// Extracts sibling `(__xa_mod_meta ...)` records from XIF metadata into an initial `modmap` for cross-unit imports.
pub fn xa_mod_ifm_mods(ifm: Val, acc: Val) -> Val {
    if ifm.is_none() {
        acc
    } else {
        let m = head(ifm);
        if (pairp(m) && symbolp(head(m)) && (string_downcase(head(m).to_string()) == "__xa_mod_meta")) {
            if xa_mod_valid_meta_p(m).is_none() {
                panic!("{}", "Module error: malformed __xa_mod_meta record");
            } else {
                let mnm = string_downcase(nth(1, m));
                let expmap = xa_mod_avl_from_strs(nth(2, m), true, None);
                let typmap = xa_mod_avl_from_typs(nth(3, m), None);
                let adtset = xa_mod_avl_from_strs(nth(4, m), sym("nullary"), None);
                let macset = xa_mod_avl_from_strs(nth(5, m), true, None);
                let mrec = vec![expmap, expmap, typmap, adtset, macset];
                xa_mod_ifm_mods(tail(ifm), xa_avl_put(mnm, mrec, acc))
            }
        } else {
            xa_mod_ifm_mods(tail(ifm), acc)
        }
    }
}

/// Seeds `mod-exptyps` (module -> exported type-arity AVL map) from pre-seeded sibling module interfaces.
pub fn xa_mod_seed_exptyps(ks: Val, modmap: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let mrec = tail(xa_avl_get(k, modmap));
        let expmap = nth(0, mrec);
        let typmap = nth(2, mrec);
        let exptyps = xa_mod_filter_exp_types(xa_avl_keys_stk(vec![typmap], None), typmap, expmap, None);
        xa_mod_seed_exptyps(tail(ks), modmap, xa_avl_put(k, exptyps, acc))
    }
}

/// Collects exported `(name . arity)` pairs from a module's `typmap` and `expmap`.
pub fn xa_mod_exported_typ_pairs(ks: Val, typmap: Val, expmap: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        let k = head(ks);
        if (!((xa_sb_has_p(k, expmap)).is_none())) {
            xa_mod_exported_typ_pairs(tail(ks), typmap, expmap, cons(cons(k, tail(xa_avl_get(k, typmap))), acc))
        } else {
            xa_mod_exported_typ_pairs(tail(ks), typmap, expmap, acc)
        }
    }
}

/// Collects exported nullary ADT variant names from a module's `adtset` and `expmap`.
pub fn xa_mod_exported_nullaries(ks: Val, adtset: Val, expmap: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        let k = head(ks);
        if ((!((xa_sb_has_p(k, expmap)).is_none())) && al_truthy(&(xa_mod_is_nullary_adt_p(k, adtset)))) {
            xa_mod_exported_nullaries(tail(ks), adtset, expmap, cons(k, acc))
        } else {
            xa_mod_exported_nullaries(tail(ks), adtset, expmap, acc)
        }
    }
}

/// Collects exported `defmacro` names from a module's `macset` and `expmap`.
pub fn xa_mod_exported_macs(ks: Val, expmap: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        let k = head(ks);
        if (!((xa_sb_has_p(k, expmap)).is_none())) {
            xa_mod_exported_macs(tail(ks), expmap, cons(k, acc))
        } else {
            xa_mod_exported_macs(tail(ks), expmap, acc)
        }
    }
}

/// Serializes one module's collected interface `mrec` into an XIF `(__xa_mod_meta ...)` form.
pub fn xa_mod_mrec_to_meta(mname: Val, mrec: Val) -> Val {
    let expmap = nth(0, mrec);
    let typmap = nth(2, mrec);
    let adtset = nth(3, mrec);
    let macset = nth(4, mrec);
    let exps = xa_avl_keys_stk(vec![expmap], None);
    let typs = xa_mod_exported_typ_pairs(xa_avl_keys_stk(vec![typmap], None), typmap, expmap, None);
    let nullaries = xa_mod_exported_nullaries(xa_avl_keys_stk(vec![adtset], None), adtset, expmap, None);
    let macs = xa_mod_exported_macs(xa_avl_keys_stk(vec![macset], None), expmap, None);
    vec![sym("__xa_mod_meta"), mname, exps, typs, nullaries, macs]
}

/// Extracts `(__xa_mod_meta ...)` forms and local module names for all `(module ...)` blocks declared in `forms`.
pub fn xa_mod_extract_metas_loop(forms: Val, modmap: Val, macc: Val, nacc: Val) -> Val {
    if forms.is_none() {
        cons(reverse(macc), reverse(nacc))
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (string_downcase(head(f).to_string()) == "module") &&
            pairp(tail(f)) &&
            symbolp(nth(1, f))) {
            let mname = string_downcase((nth(1, f)).to_string());
            let mhit = xa_avl_get(mname, modmap);
            if mhit.is_none() {
                xa_mod_extract_metas_loop(tail(forms), modmap, macc, nacc)
            } else {
                xa_mod_extract_metas_loop(tail(forms), modmap, cons(xa_mod_mrec_to_meta(mname, tail(mhit)), macc), cons(mname, nacc))
            }
        } else {
            xa_mod_extract_metas_loop(tail(forms), modmap, macc, nacc)
        }
    }
}

/// Computes `(mod-metas . privmap)` for all `(module ...)` blocks declared in a compilation unit, seeded by sibling `ifm`.
pub fn xa_mod_unit_iface(forms: Val, ifm: Val) -> Val {
    let outer_types = xa_mod_ifm_types(ifm, None);
    let seed_mods = xa_mod_ifm_mods(ifm, None);
    let global_types = xa_mod_prescan_types(forms, outer_types);
    let global_decls = xa_mod_put_tdecls(xa_avl_keys_stk(vec![global_types], None), global_types, None);
    let mod_exptyps = xa_mod_prescan_mod_exptyps(
        forms,
        xa_mod_seed_exptyps(xa_avl_keys_stk(vec![seed_mods], None), seed_mods, None)
    );
    let col = xa_mod_collect_loop(forms, seed_mods, None, None, None, global_decls, mod_exptyps);
    let modmap = nth(0, col);
    let ex = xa_mod_extract_metas_loop(forms, modmap, None, None);
    let privmap = xa_mod_build_privmap_loop(tail(ex), modmap, None);
    cons(head(ex), privmap)
}

/// Rewrites generated `defun`/`def` forms that `xa-mod-priv-hit` finds private in `privmap` to `defun-local` so private
/// module struct/data helpers, impl helpers of private traits and specializations of private generics stay unexported.
pub fn xa_mod_localize_priv_defs(forms: Val, privmap: Val, acc: Val) -> Val {
    if privmap.is_none() {
        forms
    } else if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        let nf = if (pairp(f) &&
                symbolp(head(f)) &&
                pairp(tail(f)) &&
                al_truthy(&({
                    let hn = string_downcase(head(f).to_string());
                    ((hn == "defun") || (hn == "def"))
                }))) {
            {
                let fn0 = xa_def_hdr_name(nth(1, f));
                if ((!fn0.is_none()) &&
                    (!((xa_mod_priv_hit(string_downcase(fn0.to_string()), privmap)).is_none()))) {
                    cons(sym("defun-local"), tail(f))
                } else {
                    f
                }
            }
        } else {
            f
        };
        xa_mod_localize_priv_defs(tail(forms), privmap, cons(nf, acc))
    }
}

/// Filters a list of generated `defun` forms to only those `xa-mod-priv-hit` does not find module-private in
/// `privmap` (impl helpers of private traits and specializations of private generics included), returning
/// `(pub-defs . pub-name-set)`.
pub fn xa_mod_filter_pub_defs(defs: Val, privmap: Val, dacc: Val, nset: Val) -> Val {
    if defs.is_none() {
        cons(reverse(dacc), nset)
    } else {
        let f = head(defs);
        let fn0 = (if (pairp(f) && pairp(tail(f))) { xa_def_hdr_name(nth(1, f)) } else { None });
        let low = (if fn0.is_none() { "" } else { string_downcase(fn0.to_string()) });
        if ((!privmap.is_none()) && (!fn0.is_none()) && (!((xa_mod_priv_hit(low, privmap)).is_none()))) {
            xa_mod_filter_pub_defs(tail(defs), privmap, dacc, nset)
        } else {
            xa_mod_filter_pub_defs(tail(defs), privmap, cons(f, dacc), (if fn0.is_none() { nset } else { xa_avl_put(low, true, nset) }))
        }
    }
}

/// Checks whether any public generated function name in `ks` has prefix `pfx` (`"<struct>-"`).
pub fn xa_mod_any_key_prefix_p(ks: Val, pfx: Val, plen: Val) -> Val {
    if ks.is_none() {
        None
    } else if ((head(ks).len() >= plen) &&
        ((&head(ks)[0..plen] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == pfx)) {
        true
    } else {
        xa_mod_any_key_prefix_p(tail(ks), pfx, plen)
    }
}

/// Checks whether any variant constructor, predicate, or field accessor of a `data` meta is publicly exported in `pub-set`.
pub fn xa_mod_any_vmeta_pub_p(vmeta: Val, pub_set: Val, pub_keys: Val) -> Val {
    if vmeta.is_none() {
        None
    } else {
        let vname = string_downcase(head(head(vmeta)));
        let vpfx = concat(vname, "-");
        if ((!((xa_sb_has_p(vname, pub_set)).is_none())) ||
            (!((xa_sb_has_p(concat(vname, "-p"), pub_set)).is_none())) ||
            al_truthy(&(xa_mod_any_key_prefix_p(pub_keys, vpfx, vpfx.len())))) {
            true
        } else {
            xa_mod_any_vmeta_pub_p(tail(vmeta), pub_set, pub_keys)
        }
    }
}

/// Filters XIF1 metas to omit completely private module types unless referenced in an exported function's signature (`sig-types`),
/// keeping `(__xa_data_base name base)` reservations for private `data` ADTs so whole-program tag-base allocation never collides.
pub fn xa_mod_filter_pub_metas(metas: Val, privmap: Val, pub_set: Val, pub_keys: Val, sig_types: Val, acc: Val) -> Val {
    if privmap.is_none() {
        metas
    } else if metas.is_none() {
        reverse(acc)
    } else {
        let m = head(metas);
        let mh = (if (pairp(m) && symbolp(head(m))) { string_downcase(head(m).to_string()) } else { "" });
        let nm = if (pairp(m) && pairp(tail(m)) && stringp(nth(1, m))) {
            string_downcase(nth(1, m))
        } else {
            ""
        };
        let in_sig = ((!sig_types.is_none()) && (!((xa_sb_has_p(nm, sig_types)).is_none())));
        let keep = (if (mh == "__xa_type_meta") { (if (xa_sb_has_p(nm, privmap)).is_none() { true } else { in_sig }) } else { (if al_truthy(&(xa_str_in(mh, "__xa_struct_meta", "__xa_newtype_meta"))) { if ((xa_sb_has_p(nm, privmap)).is_none() || al_truthy(&(in_sig))) {
            true
        } else {
            {
                let mp = xa_split_mod_prefix(nm);
                let mk = concat(head(mp), concat("make-", tail(mp)));
                let spfx = concat(nm, "-");
                if (!((xa_sb_has_p(mk, pub_set)).is_none())) {
                    true
                } else {
                    if (!((xa_sb_has_p(concat(nm, "-p"), pub_set)).is_none())) {
                        true
                    } else {
                        xa_mod_any_key_prefix_p(pub_keys, spfx, spfx.len())
                    }
                }
            }
        } } else { (if (mh == "__xa_data_meta") { if ((xa_sb_has_p(nm, privmap)).is_none() || al_truthy(&(in_sig))) {
            true
        } else {
            if (!((xa_sb_has_p(concat(nm, "-p"), pub_set)).is_none())) {
                true
            } else {
                if pairp(tail(tail(tail(m)))) {
                    xa_mod_any_vmeta_pub_p(nth(3, m), pub_set, pub_keys)
                } else {
                    None
                }
            }
        } } else { true }) }) });
        let acc1 = (if al_truthy(&(keep)) { cons(m, acc) } else { (if ((mh == "__xa_data_meta") && pairp(tail(tail(m)))) { cons(vec![sym("__xa_data_base"), nm, nth(2, m)], acc) } else { acc }) });
        xa_mod_filter_pub_metas(tail(metas), privmap, pub_set, pub_keys, sig_types, acc1)
    }
}

/// Collects XIF type names for field parsing without treating them as local module members.
pub fn xa_mod_ifm_types(ifm: Val, acc: Val) -> Val {
    if ifm.is_none() {
        acc
    } else {
        let m = head(ifm);
        let hn = (if (pairp(m) && symbolp(head(m))) { head(m) } else { None });
        if (hn.is_none() || (hn == sym("__xa_mod_meta")) || (hn == sym("__xa_data_base"))) {
            xa_mod_ifm_types(tail(ifm), acc)
        } else {
            let nm = string_downcase(nth(1, m));
            let arity = (if ((hn == sym("__xa_type_meta")) || (hn == sym("__xa_newtype_meta"))) { nth(2, m) } else { (if (pairp(tail(tail(tail(tail(m))))) && numberp(nth(4, m))) { nth(4, m) } else { 0 }) });
            xa_mod_ifm_types(tail(ifm), xa_avl_put(nm, arity, acc))
        }
    }
}

/// Module-system expander returning `(expanded-forms . top-unqual)` with optional sibling metadata and trait checks.
pub fn xa_expand_modules_if_ext(forms: Val, ifm: Val) -> Val {
    xa_expand_modules_with_mods_ext(forms, xa_mod_ifm_types(ifm, None), xa_mod_ifm_mods(ifm, None), ifm, None)
}

/// Module-system expander with optional sibling type and module metadata and Phase-1 XIF partial-discovery flag.
pub fn xa_expand_modules_if_opt(forms: Val, ifm: Val, partial: Val) -> Val {
    head(xa_expand_modules_with_mods_ext(forms, xa_mod_ifm_types(ifm, None), xa_mod_ifm_mods(ifm, None), ifm, partial))
}

/// Module-system expander with optional sibling type and module metadata for XAO builds.
pub fn xa_expand_modules_if(forms: Val, ifm: Val) -> Val {
    xa_expand_modules_if_opt(forms, ifm, None)
}

/// Flatten modules with outer types and pre-seeded sibling interfaces, rejecting unqualified imports (and module-body
/// bindings, `xa-mod-chk-scope-traits`) that collide with trait methods in `forms` or `tr-ifm`; returns
/// `(expanded-forms . top-unqual)` for macro-wave and XAO checks.
pub fn xa_expand_modules_with_mods_ext(forms: Val, outer_types: Val, seed_mods: Val, tr_ifm: Val, partial: Val) -> Val {
    let global_types = xa_mod_prescan_types(forms, outer_types);
    let global_decls = xa_mod_put_tdecls(xa_avl_keys_stk(vec![global_types], None), global_types, None);
    let seed_exptyps = if seed_mods.is_none() {
        None
    } else {
        xa_mod_seed_exptyps(xa_avl_keys_stk(vec![seed_mods], None), seed_mods, None)
    };
    let mod_exptyps = xa_mod_prescan_mod_exptyps(forms, seed_exptyps);
    let col = xa_mod_collect_loop(forms, seed_mods, None, None, None, global_decls, mod_exptyps);
    let modmap = nth(0, col);
    let toptypes = nth(2, col);
    let topadt = nth(3, col);
    let topdefs = xa_mod_top_decl_defs(forms, modmap, global_decls, nth(1, col));
    let topmfl = (if modmap.is_none() { cons(None, None) } else { xa_mfl_module(forms) });
    let env0 = vec![
        None,
        topdefs,
        toptypes,
        topadt,
        None,
        None,
        modmap,
        None,
        tail(topmfl),
        head(topmfl),
        None,
        None,
        toptypes,
        topadt
    ];
    let rwp = xa_mod_rw_top_list_u(global_decls, partial, forms, env0, None, None);
    let rws = head(rwp);
    let top_unqual = tail(rwp);
    let _tic = xa_tr_chk_unqual_imports(forms, tr_ifm, top_unqual);
    let _msc = xa_mod_chk_scope_traits(forms, tr_ifm, modmap);
    let out = if modmap.is_none() {
        rws
    } else {
        {
            let privmap = xa_mod_build_privmap_loop(xa_avl_keys_stk(vec![modmap], None), modmap, None);
            let authcounts = xa_mod_build_authcounts(global_decls, rws, None);
            cons(vec![sym("__xa_mod_priv_meta"), privmap, authcounts], rws)
        }
    };
    cons(out, top_unqual)
}

/// Flatten modules with outer types and pre-seeded sibling module interfaces available; `partial` defers unknown
/// sibling imports and local/import collisions only during isolated Phase-1 XIF discovery before sibling metas arrive.
pub fn xa_expand_modules_with_mods_opt(forms: Val, outer_types: Val, seed_mods: Val, partial: Val) -> Val {
    head(xa_expand_modules_with_mods_ext(forms, outer_types, seed_mods, None, partial))
}

/// Standalone module expansion has no sibling XIF metadata.
pub fn xa_expand_modules(forms: Val) -> Val {
    xa_expand_modules_if(forms, None)
}

/// Pushes parameter refinement predicates onto a worklist for nested-module or privacy validation (a non-list or dotted
/// parameter list stops the walk, leaving its diagnostic to the frontend shape check).
pub fn xa_mod_push_param_preds(ps: Val, stk: Val) -> Val {
    if (!pairp(ps)) {
        stk
    } else {
        let p = head(ps);
        let ns = (if (pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) { cons(nth(2, p), stk) } else { stk });
        xa_mod_push_param_preds(tail(ps), ns)
    }
}

/// Pushes `case`/`match`/`recv-match` clause bodies onto a validation stack while skipping keys/patterns.
pub fn xa_mod_push_clause_bodies(cls: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let cl = head(cls);
        let ns = if pairp(cl) {
            xa_rev_prepend(tail(cl), xa_rev_prepend(xa_mpat_dflt_exprs(head(cl)), stk))
        } else {
            stk
        };
        xa_mod_push_clause_bodies(tail(cls), ns)
    }
}

/// Pushes all elements (including improper tails) of a list onto a module-validation stack.
pub fn xa_mod_push_any(xs: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else if pairp(xs) {
        xa_mod_push_any(tail(xs), cons(head(xs), stk))
    } else {
        cons(xs, stk)
    }
}

/// Pushes only compound `pairp` elements of a list onto a module-validation stack, skipping atoms inline.
pub fn xa_mod_push_pairs(xs: Val, stk: Val) -> Val {
    if pairp(xs) {
        let el = head(xs);
        xa_mod_push_pairs(tail(xs), (if pairp(el) { cons(el, stk) } else { stk }))
    } else {
        stk
    }
}

/// Case-folded fallback step of `xa-mod-chk-expr-loop` for heads containing uppercase letters or internal `__xa_` prefixes.
pub fn xa_mod_chk_expr_slow(hn: Val, args: Val, rem: Val) -> Val {
    if ((hn == "quote") || (hn == "__xa_vec_lit")) {
        xa_mod_chk_expr_loop(rem)
    } else if (hn == "quasiquote") {
        xa_mod_chk_expr_loop(xa_chk_push_qq_unq_raw((if pairp(args) { vec![cons(head(args), 0)] } else { None }), rem))
    } else if (hn == "defmacro") {
        let mbody = (if (pairp(args) && pairp(tail(args))) { tail(tail(args)) } else { None });
        xa_mod_chk_expr_loop(xa_mod_push_pairs(mbody, rem))
    } else if (hn == "module") {
        panic!("{}", "Module error: module must be at top level");
    } else if (hn == "import") {
        panic!("{}", "Module error: (import ...) is only allowed at top level or inside (module ...)");
    } else if ((hn == "defun") || (hn == "defun-local") || (hn == "def") || (hn == "def-")) {
        if (pairp(args) && pairp(tail(args))) {
            xa_mod_chk_expr_loop(xa_mod_push_param_preds(nth(1, args), xa_mod_push_pairs(tail(tail(args)), rem)))
        } else {
            xa_mod_chk_expr_loop(xa_mod_push_pairs(args, rem))
        }
    } else if ((hn == "struct") || (hn == "defstruct") || (hn == "data") || (hn == "type")) {
        xa_mod_chk_expr_loop(rem)
    } else if ((hn == "let") || (hn == "let*") || (hn == "par-let")) {
        if pairp(args) {
            xa_mod_chk_expr_loop(xa_mod_push_pairs(tail(args), xa_push_mc_rhss_safe(head(args), rem)))
        } else {
            xa_mod_chk_expr_loop(rem)
        }
    } else if (hn == "lambda") {
        if pairp(args) {
            xa_mod_chk_expr_loop(xa_mod_push_pairs(nth(4, xa_parse_lambda_hdr(args)), rem))
        } else {
            xa_mod_chk_expr_loop(rem)
        }
    } else if ((hn == "mv-let") || (hn == "bind")) {
        if (pairp(args) && pairp(tail(args))) {
            xa_mod_chk_expr_loop(cons(nth(1, args), xa_mod_push_pairs(tail(tail(args)), rem)))
        } else {
            xa_mod_chk_expr_loop(xa_mod_push_pairs(args, rem))
        }
    } else if (hn == "__xa_setq") {
        if (pairp(args) && pairp(tail(args))) {
            xa_mod_chk_expr_loop(cons(nth(1, args), rem))
        } else {
            xa_mod_chk_expr_loop(rem)
        }
    } else if ((hn == "match") || (hn == "case")) {
        if pairp(args) {
            xa_mod_chk_expr_loop(cons(head(args), xa_mod_push_clause_bodies(tail(args), rem)))
        } else {
            xa_mod_chk_expr_loop(rem)
        }
    } else if (hn == "recv-match") {
        xa_mod_chk_expr_loop(xa_mod_push_clause_bodies(args, rem))
    } else {
        xa_mod_chk_expr_loop(xa_mod_push_pairs(args, rem))
    }
}

/// Explicit-stack check ensuring `(module ...)` and `(import ...)` never appear nested inside expressions or
/// definitions.
pub fn xa_mod_chk_expr_loop(stk: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if pairp(e).is_none() {
            xa_mod_chk_expr_loop(rem)
        } else {
            let hd = head(e);
            let args = tail(e);
            if symbolp(hd).is_none() {
                xa_mod_chk_expr_loop(xa_mod_push_pairs(e, rem))
            } else {
                let __xar_case_k = hd;
                if __xar_case_k == sym("quote") {
                    xa_mod_chk_expr_loop(rem)
                } else if __xar_case_k == sym("quasiquote") {
                    xa_mod_chk_expr_loop(xa_chk_push_qq_unq_raw((if pairp(args) { vec![cons(head(args), 0)] } else { None }), rem))
                } else if __xar_case_k == sym("defmacro") {
                    let mbody = (if (pairp(args) && pairp(tail(args))) { tail(tail(args)) } else { None });
                    xa_mod_chk_expr_loop(xa_mod_push_pairs(mbody, rem))
                } else if __xar_case_k == sym("module") {
                    panic!("{}", "Module error: module must be at top level");
                } else if __xar_case_k == sym("import") {
                    panic!("{}", "Module error: (import ...) is only allowed at top level or inside (module ...)");
                } else if __xar_case_k == sym("defun") || __xar_case_k == sym("defun-local") || __xar_case_k == sym("def") || __xar_case_k == sym("def-") {
                    if (pairp(args) && pairp(tail(args))) {
                        xa_mod_chk_expr_loop(xa_mod_push_param_preds(nth(1, args), xa_mod_push_pairs(tail(tail(args)), rem)))
                    } else {
                        xa_mod_chk_expr_loop(xa_mod_push_pairs(args, rem))
                    }
                } else if __xar_case_k == sym("struct") || __xar_case_k == sym("defstruct") || __xar_case_k == sym("data") || __xar_case_k == sym("type") {
                    xa_mod_chk_expr_loop(rem)
                } else if __xar_case_k == sym("let") || __xar_case_k == sym("let*") || __xar_case_k == sym("par-let") {
                    if pairp(args) {
                        xa_mod_chk_expr_loop(xa_mod_push_pairs(tail(args), xa_push_mc_rhss_safe(head(args), rem)))
                    } else {
                        xa_mod_chk_expr_loop(rem)
                    }
                } else if __xar_case_k == sym("lambda") {
                    if pairp(args) {
                        xa_mod_chk_expr_loop(xa_mod_push_pairs(nth(4, xa_parse_lambda_hdr(args)), rem))
                    } else {
                        xa_mod_chk_expr_loop(rem)
                    }
                } else if __xar_case_k == sym("mv-let") || __xar_case_k == sym("bind") {
                    if (pairp(args) && pairp(tail(args))) {
                        xa_mod_chk_expr_loop(cons(nth(1, args), xa_mod_push_pairs(tail(tail(args)), rem)))
                    } else {
                        xa_mod_chk_expr_loop(xa_mod_push_pairs(args, rem))
                    }
                } else if __xar_case_k == sym("match") || __xar_case_k == sym("case") {
                    if pairp(args) {
                        xa_mod_chk_expr_loop(cons(head(args), xa_mod_push_clause_bodies(tail(args), rem)))
                    } else {
                        xa_mod_chk_expr_loop(rem)
                    }
                } else if __xar_case_k == sym("recv-match") {
                    xa_mod_chk_expr_loop(xa_mod_push_clause_bodies(args, rem))
                } else {
                    let raw = hd.to_string();
                    let n = raw.len();
                    if ((n > 0) && (!(al_at(raw, 0) == 95)) && (xa_str_has_upper_p(raw, 0, n)).is_none()) {
                        xa_mod_chk_expr_loop(xa_mod_push_pairs(args, rem))
                    } else {
                        xa_mod_chk_expr_slow(string_downcase(raw), args, rem)
                    }
                }
            }
        }
    }
}

/// Pushes non-`import` forms of a top-level `module` body onto the nested-module/import check stack.
pub fn xa_mod_chk_modbody(body: Val, stk: Val) -> Val {
    if body.is_none() {
        stk
    } else {
        let f = head(body);
        let ns = if (pairp(f) && symbolp(head(f)) && (string_downcase(head(f).to_string()) == "import")) {
            stk
        } else {
            cons(f, stk)
        };
        xa_mod_chk_modbody(tail(body), ns)
    }
}

/// Pushes top-level forms (unwrapping top-level `module` bodies and allowing top-level `import`) for nesting validation.
pub fn xa_mod_chk_top_push(forms: Val, stk: Val) -> Val {
    if forms.is_none() {
        stk
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "module") {
                xa_mod_chk_top_push(tail(forms), xa_mod_chk_modbody(tail(tail(f)), stk))
            } else if (hn == "import") {
                xa_mod_chk_top_push(tail(forms), stk)
            } else {
                xa_mod_chk_top_push(tail(forms), cons(f, stk))
            }
        } else {
            xa_mod_chk_top_push(tail(forms), cons(f, stk))
        }
    }
}

/// Preflight gate rejecting misplaced `(module ...)` or `(import ...)` forms anywhere outside top level.
pub fn xa_mod_chk_nested_modimp(forms: Val) -> Val {
    xa_mod_chk_expr_loop(xa_mod_chk_top_push(forms, None))
}

/// Extracts the owning module name before the final `/` of a qualified function name (or nil if top-level).
pub fn xa_mod_priv_of_fn(fnm: Val) -> Val {
    let low = string_downcase(fnm);
    let sl = xa_mod_last_slash(low, 0, -1);
    if (sl < 0) {
        None
    } else {
        (&low[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Walks quoted/quasiquoted data to ensure macro expansions cannot smuggle private `mod/sym` references across modules.
pub fn xa_mod_chk_priv_quote(stk: Val, privmap: Val, ownmod: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let stk0 = (if pairp(stk) { stk } else { vec![stk] });
        let q = head(stk0);
        let rem = tail(stk0);
        if symbolp(q) {
            let _ok = xa_mod_priv_fail(string_downcase(q.to_string()), privmap, ownmod);
            xa_mod_chk_priv_quote(rem, privmap, ownmod)
        } else if pairp(q) {
            xa_mod_chk_priv_quote(cons(head(q), cons(tail(q), rem)), privmap, ownmod)
        } else {
            xa_mod_chk_priv_quote(rem, privmap, ownmod)
        }
    }
}

/// Collects type expressions from typed `(var Type ...)` parameter or `bind`/`mv-let` binder entries.
pub fn xa_mod_push_param_types(ps: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        acc
    } else {
        let p = head(ps);
        xa_mod_push_param_types(tail(ps), (if (pairp(p) && pairp(tail(p))) { cons(nth(1, p), acc) } else { acc }))
    }
}

/// Collects type expressions from typed `((var Type) init)` bindings in `let`/`let*`/`par-let`.
pub fn xa_mod_push_let_lhs_types(bnds: Val, acc: Val) -> Val {
    if pairp(bnds).is_none() {
        acc
    } else {
        let b = head(bnds);
        xa_mod_push_let_lhs_types(tail(bnds), if (pairp(b) && pairp(head(b)) && pairp(tail(head(b)))) {
            cons(nth(1, head(b)), acc)
        } else {
            acc
        })
    }
}

/// Explicit-stack post-expansion privacy enforcer ensuring no code outside a module references its non-exported symbols
/// (checking inline `let`/`lambda`/`bind` type annotations too when `chk-types-p` is non-nil; a dotted tail such as an
/// improper field spec is walked as one more element, leaving its diagnostic to the validators).
pub fn xa_mod_chk_priv_loop_ex(stk: Val, privmap: Val, ownmod: Val, chk_types_p: Val) -> Val {
    if (privmap.is_none() || stk.is_none()) {
        true
    } else {
        let stk0 = (if pairp(stk) { stk } else { vec![stk] });
        let e = head(stk0);
        let rem = tail(stk0);
        if symbolp(e) {
            let _ok = xa_mod_priv_fail(string_downcase(e.to_string()), privmap, ownmod);
            xa_mod_chk_priv_loop_ex(rem, privmap, ownmod, chk_types_p)
        } else if pairp(e).is_none() {
            xa_mod_chk_priv_loop_ex(rem, privmap, ownmod, chk_types_p)
        } else {
            let hd = head(e);
            let args = tail(e);
            if symbolp(hd) {
                let hn = string_downcase(hd.to_string());
                if ((hn == "__xa_vec_lit") || (hn == "quote") || (hn == "quasiquote")) {
                    let _qok = xa_mod_chk_priv_quote(args, privmap, ownmod);
                    xa_mod_chk_priv_loop_ex(rem, privmap, ownmod, chk_types_p)
                } else if ((hn == "let") || (hn == "let*") || (hn == "par-let")) {
                    let _tok = if (al_truthy(&(chk_types_p)) && pairp(args)) {
                        xa_mod_chk_priv_quote(xa_mod_push_let_lhs_types(head(args), None), privmap, ownmod)
                    } else {
                        true
                    };
                    xa_mod_chk_priv_loop_ex(xa_rev_prepend_safe(tail(args), xa_push_mc_rhss_safe(head(args), rem)), privmap, ownmod, chk_types_p)
                } else if (hn == "lambda") {
                    let lh = xa_parse_lambda_hdr(args);
                    let _tok = if al_truthy(&(chk_types_p)) {
                        {
                            let ts0 = xa_mod_push_param_types(nth(0, lh), None);
                            let ts1 = (if al_truthy(&(nth(2, lh))) { cons(nth(3, lh), ts0) } else { ts0 });
                            xa_mod_chk_priv_quote(ts1, privmap, ownmod)
                        }
                    } else {
                        true
                    };
                    xa_mod_chk_priv_loop_ex(xa_rev_prepend_safe(nth(4, lh), rem), privmap, ownmod, chk_types_p)
                } else if ((hn == "mv-let") || (hn == "bind")) {
                    let _tok = if (al_truthy(&(chk_types_p)) && pairp(args)) {
                        xa_mod_chk_priv_quote(xa_mod_push_param_types(head(args), None), privmap, ownmod)
                    } else {
                        true
                    };
                    xa_mod_chk_priv_loop_ex(cons(nth(1, args), xa_rev_prepend_safe(tail(tail(args)), rem)), privmap, ownmod, chk_types_p)
                } else if (hn == "case") {
                    xa_mod_chk_priv_loop_ex(cons(head(args), xa_mod_push_clause_bodies(tail(args), rem)), privmap, ownmod, chk_types_p)
                } else if (hn == "__xa_setq") {
                    xa_mod_chk_priv_loop_ex(cons(head(args), cons(nth(1, args), rem)), privmap, ownmod, chk_types_p)
                } else if (hn == "__xa_uniq") {
                    xa_mod_chk_priv_uniq(args, rem, privmap, ownmod, chk_types_p)
                } else {
                    xa_mod_chk_priv_loop_ex(cons(hd, xa_rev_prepend_safe(args, rem)), privmap, ownmod, chk_types_p)
                }
            } else {
                xa_mod_chk_priv_loop_ex(cons(hd, xa_rev_prepend_safe(args, rem)), privmap, ownmod, chk_types_p)
            }
        }
    }
}

/// Rejects top-level `(export ...)` declarations that try to re-export a private module-qualified symbol (impl helpers
/// and specializations included, through `xa-mod-priv-hit`).
pub fn xa_mod_chk_export_priv(syms: Val, privmap: Val) -> Val {
    if syms.is_none() {
        true
    } else {
        let s = head(syms);
        let _ok = if symbolp(s) {
            {
                let low = string_downcase(s.to_string());
                if (!((xa_mod_priv_hit(low, privmap)).is_none())) {
                    panic!("{}", concat("Module error: cannot export private module symbol ", s.to_string()));
                } else {
                    true
                }
            }
        } else {
            true
        };
        xa_mod_chk_export_priv(tail(syms), privmap)
    }
}

/// Enforces module privacy across a `defun`'s parameter types/predicates, return type/refinement, and body under `ownmod`.
pub fn xa_mod_chk_defun_priv_in_ex(f: Val, privmap: Val, ownmod: Val, chk_types_p: Val) -> Val {
    let fntps = if pairp(nth(1, f)) {
        xa_str_list_to_avl(nth(2, xa_parse_fn_hdr(nth(1, f), "Function error")), None)
    } else {
        None
    };
    let s0 = xa_mod_push_param_preds(nth(2, f), None);
    let sig = xa_split_defun_sig(tail(tail(tail(f))));
    let sp = if al_truthy(&(head(sig))) {
        xa_split_ret_refinement_tp(nth(1, sig), None, None, fntps)
    } else {
        cons(None, None)
    };
    let _tok = if al_truthy(&(chk_types_p)) {
        {
            let ts0 = xa_mod_push_param_types(nth(2, f), None);
            let ts1 = (if (al_truthy(&(head(sig))) && (!head(sp).is_none())) { cons(head(sp), ts0) } else { ts0 });
            xa_mod_chk_priv_quote(ts1, privmap, ownmod)
        }
    } else {
        true
    };
    let s1 = (if (!tail(sp).is_none()) { cons(tail(sp), s0) } else { s0 });
    let s2 = xa_rev_prepend_safe(nth(4, sig), s1);
    xa_mod_chk_priv_loop_ex(s2, privmap, ownmod, chk_types_p)
}

/// Scans expanded forms for `__xa_mod_priv_meta` and `__xa_mod_top` markers to recover `privmap` and `authcounts`.
pub fn xa_mod_find_privmeta(forms: Val, hasmeta: Val, privmap: Val, hasauth: Val, authcounts: Val) -> Val {
    if forms.is_none() {
        vec![hasmeta, privmap, hasauth, authcounts]
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "__xa_mod_priv_meta") {
                let npm = (if privmap.is_none() { nth(1, f) } else { privmap });
                let nha = (if al_truthy(&(hasauth)) { hasauth } else { pairp(tail(tail(f))) });
                let nac = (if (authcounts.is_none() && pairp(tail(tail(f)))) { nth(2, f) } else { authcounts });
                xa_mod_find_privmeta(tail(forms), true, npm, nha, nac)
            } else if (hn == "__xa_mod_top") {
                xa_mod_find_privmeta(tail(forms), true, privmap, hasauth, authcounts)
            } else {
                xa_mod_find_privmeta(tail(forms), hasmeta, privmap, hasauth, authcounts)
            }
        } else {
            xa_mod_find_privmeta(tail(forms), hasmeta, privmap, hasauth, authcounts)
        }
    }
}

/// Rejects definitions emitted inside `__xa_mod_top` whose names contain `/` (forged cross-module definitions): the
/// definition or type name, the variant and field names a declaration derives definitions from
/// (`xa-mod-chk-mtop-members`), and every name a trait, impl or `extern-c` binds (module flattening leaves its own
/// trait and impl declarations unwrapped, so a wrapped one is macro output).
pub fn xa_mod_chk_mtop_inner_def(inner: Val) -> Val {
    if (pairp(inner) && symbolp(head(inner)) && pairp(tail(inner))) {
        let hn = string_downcase(head(inner).to_string());
        if ((hn == "defun") ||
            (hn == "defun-local") ||
            (hn == "def") ||
            (hn == "def-") ||
            (hn == "defmacro")) {
            let fn0 = xa_def_hdr_name(nth(1, inner));
            if (!fn0.is_none()) {
                xa_mod_check_no_slash_sym(fn0, hn)
            } else {
                true
            }
        } else if ((hn == "struct") || (hn == "defstruct") || (hn == "data") || (hn == "type")) {
            let hinfo = xa_parse_type_hdr(
                nth(1, inner),
                (if (hn == "data") { "Data error" } else { (if (hn == "type") { "Type error" } else { "Struct error" }) })
            );
            let tname = nth(0, hinfo);
            if (string_find(tname, "/", 0) >= 0) {
                panic!("{}", concat("Module error: identifier cannot contain '/': ", tname));
            } else {
                xa_mod_chk_mtop_members(hn, inner)
            }
        } else if al_truthy(&(xa_str_in(hn, "trait", "impl", "extern-c"))) {
            xa_mod_chk_names_own(xa_mod_decl_names(hn, inner), None)
        } else {
            true
        }
    } else {
        true
    }
}

/// The lowercase names declaration `f` (head `hn`) binds globally, in order: a trait's name (`""` when its header is
/// malformed) and then its members (`xa-mod-trait-members`), an impl's methods, or an `extern-c` binding.
pub fn xa_mod_decl_names(hn: Val, f: Val) -> Val {
    let a1 = (if pairp(tail(f)) { nth(1, f) } else { None });
    if (hn == "trait") {
        cons(
            if (pairp(a1) && symbolp(head(a1)) && (!head(a1).is_none())) {
                string_downcase(head(a1).to_string())
            } else {
                ""
            },
            reverse(xa_mod_trait_members((if pairp(tail(f)) { tail(tail(f)) } else { None }), None))
        )
    } else if (hn == "impl") {
        reverse(xa_mod_impl_members(tail(f), None))
    } else if (symbolp(a1) && (!a1.is_none())) {
        vec![string_downcase(a1.to_string())]
    } else {
        None
    }
}

/// The lowercase member names trait body `ms` binds, onto `acc` (reversed): each required method `(m ...)`, default
/// method `(def m ...)` and associated type `(:type Name ...)`; the `:super` clause names other traits and is skipped.
pub fn xa_mod_trait_members(ms: Val, acc: Val) -> Val {
    if (!pairp(ms)) {
        acc
    } else if (al_truthy(&(xa_tr_super_kw_p(head(ms)))) && pairp(tail(ms))) {
        xa_mod_trait_members(tail(tail(ms)), acc)
    } else {
        let m = head(ms);
        let s = (if (!pairp(m)) { None } else { (if (al_truthy(&(xa_trmp_assoc_entry_p(m))) || al_truthy(&(xa_mod_trait_def_entry_p(m)))) { xa_nth_safe(1, m) } else { head(m) }) });
        xa_mod_trait_members(tail(ms), (if (symbolp(s) && (!s.is_none())) { cons(string_downcase(s.to_string()), acc) } else { acc }))
    }
}

/// The lowercase names of the method definitions among impl entries `xs`, onto `acc` (reversed), each read as
/// `xa-tr-impl-owner-loop` reads the first (whose module owns the impl).
pub fn xa_mod_impl_members(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        acc
    } else {
        let x = head(xs);
        xa_mod_impl_members(tail(xs), if (pairp(x) &&
                symbolp(head(x)) &&
                (!head(x).is_none()) &&
                al_truthy(&(xa_str_in(string_downcase(head(x).to_string()), "def", "defun", "def-", "defun-local"))) &&
                pairp(tail(x)) &&
                symbolp(nth(1, x)) &&
                (!((nth(1, x)).is_none()))) {
            cons(string_downcase((nth(1, x)).to_string()), acc)
        } else {
            acc
        })
    }
}

/// Rejects the first of `names` (lowercase binder names) that is no member of module `own`: a name carrying `/` must be
/// `own/<member>`, so a top-level declaration (nil `own`) or one that macro output wraps binds `/`-free names only.
pub fn xa_mod_chk_names_own(names: Val, own: Val) -> Val {
    if names.is_none() {
        true
    } else if ((string_find(head(names), "/", 0) >= 0) &&
        (own.is_none() || (!(xa_tr_name_mod(head(names)) == own)))) {
        panic!("{}", concat("Module error: identifier cannot contain '/': ", head(names)));
    } else {
        xa_mod_chk_names_own(tail(names), own)
    }
}

/// The `xa-mod-chk-decl-members` check of a macro-generated declaration `f` (head `hn`, unqualified type) over the
/// member names that are names under every struct reading (`xa-mod-gen-sure-fields`); the guard checks the rest.
pub fn xa_mod_chk_mtop_members(hn: Val, f: Val) -> Val {
    if (hn == "data") {
        xa_mod_chk_variant_members(tail(tail(f)), "")
    } else if (hn == "type") {
        true
    } else {
        xa_mod_chk_no_slash_names(xa_mod_gen_sure_fields(tail(tail(f))))
    }
}

/// Reports whether `nm` is a generated XAO prelude-mangled name `__xam_p<digits>_...`, whose embedded `/` is
/// internal mangling rather than a module qualifier.
pub fn xa_mod_xam_mangled_p(nm: Val) -> Val {
    if (nm.len() >= 8) {
        if ((&nm[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xam_p") {
            {
                let c = al_at(nm, 7);
                ((c >= 48) && (c <= 57))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Owning module of a definition the enforcement pass walks: the module prefix of a `mod/name` definition, or,
/// for an impl helper the trait lowering generated under the shared global naming contract, the module whose
/// `(impl ...)` wrote it, recorded by Pass B under `__xat_own:<helper>`.
pub fn xa_mod_own_of_def(lowfn: Val, hassl: Val, privmap: Val) -> Val {
    if al_truthy(&(hassl)) {
        xa_mod_priv_of_fn(lowfn)
    } else {
        let hit = if (al_truthy(&(xa_tr_impl_helper_p(lowfn))) || al_truthy(&(xa_tr_bimpl_name_p(lowfn)))) {
            xa_avl_get(concat("__xat_own:", lowfn), privmap)
        } else {
            None
        };
        if hit.is_none() {
            None
        } else {
            tail(hit)
        }
    }
}

/// Tests whether a name is one of the `__xat_impl_` helpers the trait lowering owns.
pub fn xa_tr_impl_helper_p(nm: Val) -> Val {
    (
        stringp(nm) &&
        (
            (nm.len() >= 11) &&
            ((&nm[0..11] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xat_impl_")
        )
    )
}

/// Post-expansion module security pass stripping `__xa_mod_*` wrappers, enforcing privacy, and verifying
/// authorized `/` defs (`chk-types-p` enables type-annotation privacy checks before type-alias expansion).
pub fn xa_mod_enforce_loop(forms: Val, privmap: Val, hasauth: Val, authcounts: Val, chk_types_p: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "__xa_mod_priv_meta") {
                xa_mod_enforce_loop(tail(forms), privmap, hasauth, authcounts, chk_types_p, acc)
            } else if (hn == "__xa_type_meta") {
                xa_mod_enforce_loop(tail(forms), privmap, hasauth, authcounts, chk_types_p, cons(f, acc))
            } else if (hn == "__xa_mod_top") {
                let ownmod = nth(1, f);
                let inner = nth(2, f);
                let _ns = xa_mod_chk_mtop_inner_def(inner);
                let _ok = xa_mod_chk_priv_loop_ex(vec![inner], privmap, ownmod, chk_types_p);
                xa_mod_enforce_loop(tail(forms), privmap, hasauth, authcounts, chk_types_p, cons(inner, acc))
            } else if ((hn == "defun") || (hn == "defun-local") || (hn == "def") || (hn == "def-")) {
                let fn0 = (if pairp(tail(f)) { xa_def_hdr_name(nth(1, f)) } else { None });
                if ((!fn0.is_none()) && pairp(tail(tail(f)))) {
                    let lowfn = string_downcase(fn0.to_string());
                    let is_xamp = xa_mod_xam_mangled_p(lowfn);
                    let hassl = ((!al_truthy(&(is_xamp))) && (string_find(lowfn, "/", 0) >= 0));
                    let cr = if (al_truthy(&(hassl)) && al_truthy(&(hasauth))) {
                        xa_mod_ac_consume(concat("fn:", lowfn), authcounts)
                    } else {
                        cons(true, authcounts)
                    };
                    let _auth = if head(cr).is_none() {
                        panic!("{}", concat("Module error: identifier cannot contain '/': ", fn0.to_string()))
                    } else {
                        true
                    };
                    let ownmod = xa_mod_own_of_def(lowfn, hassl, privmap);
                    let _ok = xa_mod_chk_defun_priv_in_ex(f, privmap, ownmod, chk_types_p);
                    let nf = if (((hn == "defun") || (hn == "def")) && (!((xa_mod_priv_hit(lowfn, privmap)).is_none()))) {
                        cons(sym("defun-local"), tail(f))
                    } else {
                        f
                    };
                    xa_mod_enforce_loop(tail(forms), privmap, hasauth, tail(cr), chk_types_p, cons(nf, acc))
                } else {
                    let _ok = xa_mod_chk_priv_loop_ex(vec![f], privmap, None, chk_types_p);
                    xa_mod_enforce_loop(tail(forms), privmap, hasauth, authcounts, chk_types_p, cons(f, acc))
                }
            } else if (hn == "defmacro") {
                if (pairp(tail(f)) && symbolp(nth(1, f))) {
                    let lowfn = string_downcase((nth(1, f)).to_string());
                    let is_xamp = xa_mod_xam_mangled_p(lowfn);
                    let hassl = ((!al_truthy(&(is_xamp))) && (string_find(lowfn, "/", 0) >= 0));
                    let cr = if (al_truthy(&(hassl)) && al_truthy(&(hasauth))) {
                        xa_mod_ac_consume(concat("mac:", lowfn), authcounts)
                    } else {
                        cons(true, authcounts)
                    };
                    let _auth = if head(cr).is_none() {
                        panic!("{}", concat("Module error: identifier cannot contain '/': ", (nth(1, f)).to_string()))
                    } else {
                        true
                    };
                    let ownmod = (if al_truthy(&(hassl)) { xa_mod_priv_of_fn(lowfn) } else { None });
                    let _ok = xa_mod_chk_priv_loop_ex(tail(tail(tail(f))), privmap, ownmod, chk_types_p);
                    xa_mod_enforce_loop(tail(forms), privmap, hasauth, tail(cr), chk_types_p, cons(f, acc))
                } else {
                    let _ok = xa_mod_chk_priv_loop_ex(vec![f], privmap, None, chk_types_p);
                    xa_mod_enforce_loop(tail(forms), privmap, hasauth, authcounts, chk_types_p, cons(f, acc))
                }
            } else if ((hn == "struct") || (hn == "defstruct") || (hn == "data") || (hn == "type")) {
                if pairp(tail(f)) {
                    let hinfo = xa_parse_type_hdr(
                        nth(1, f),
                        (if (hn == "data") { "Data error" } else { (if (hn == "type") { "Type error" } else { "Struct error" }) })
                    );
                    let tname = nth(0, hinfo);
                    let hassl = (string_find(tname, "/", 0) >= 0);
                    let cr = if (al_truthy(&(hassl)) && al_truthy(&(hasauth))) {
                        xa_mod_ac_consume(concat("typ:", tname), authcounts)
                    } else {
                        cons(true, authcounts)
                    };
                    let _auth = if head(cr).is_none() {
                        panic!("{}", concat("Module error: identifier cannot contain '/': ", tname))
                    } else {
                        true
                    };
                    let ownmod = (if al_truthy(&(hassl)) { xa_mod_priv_of_fn(tname) } else { None });
                    let _ok = xa_mod_chk_priv_loop_ex(tail(tail(f)), privmap, ownmod, chk_types_p);
                    xa_mod_enforce_loop(tail(forms), privmap, hasauth, tail(cr), chk_types_p, cons(f, acc))
                } else {
                    let _ok = xa_mod_chk_priv_loop_ex(vec![f], privmap, None, chk_types_p);
                    xa_mod_enforce_loop(tail(forms), privmap, hasauth, authcounts, chk_types_p, cons(f, acc))
                }
            } else if (hn == "export") {
                let _ok = xa_mod_chk_export_priv(tail(f), privmap);
                xa_mod_enforce_loop(tail(forms), privmap, hasauth, authcounts, chk_types_p, cons(f, acc))
            } else if al_truthy(&(xa_str_in(hn, "trait", "impl", "extern-c"))) {
                let names = xa_mod_decl_names(hn, f);
                let own = (if (names.is_none() || (hn == "extern-c")) { None } else { xa_tr_name_mod(head(names)) });
                let _m = xa_mod_chk_names_own(names, own);
                let cr = if (al_truthy(&(own)) && al_truthy(&(hasauth))) {
                    xa_mod_ac_consume((if (hn == "trait") { concat("trt:", head(names)) } else { concat("imp:", own) }), authcounts)
                } else {
                    cons(true, authcounts)
                };
                let _auth = if al_truthy(&(head(cr))) {
                    true
                } else {
                    panic!("{}", concat("Module error: identifier cannot contain '/': ", head(names)))
                };
                let _ok = xa_mod_chk_priv_loop_ex(vec![f], privmap, own, chk_types_p);
                xa_mod_enforce_loop(tail(forms), privmap, hasauth, tail(cr), chk_types_p, cons(f, acc))
            } else if al_truthy(&(xa_str_in(hn, "__xa_struct_meta", "__xa_data_meta", "__xa_newtype_meta"))) {
                if (al_truthy(&(hasauth)) &&
                    pairp(tail(f)) &&
                    stringp(nth(1, f)) &&
                    (xa_trdyn_name_p(nth(1, f))).is_none()) {
                    let tname = nth(1, f);
                    if (string_find(tname, "/", 0) >= 0) {
                        let cr = xa_mod_ac_consume(concat("typ:", tname), authcounts);
                        let _auth = if head(cr).is_none() {
                            panic!("{}", concat("Module error: identifier cannot contain '/': ", tname))
                        } else {
                            true
                        };
                        let ehit = xa_avl_get(concat("exp:", tname), tail(cr));
                        let ac2 = (if ehit.is_none() { tail(cr) } else { xa_mod_ac_inc_list(tail(ehit), tail(cr)) });
                        xa_mod_enforce_loop(tail(forms), privmap, hasauth, ac2, chk_types_p, cons(f, acc))
                    } else {
                        xa_mod_enforce_loop(tail(forms), privmap, hasauth, authcounts, chk_types_p, cons(f, acc))
                    }
                } else {
                    xa_mod_enforce_loop(tail(forms), privmap, hasauth, authcounts, chk_types_p, cons(f, acc))
                }
            } else {
                let _ok = xa_mod_chk_priv_loop_ex(vec![f], privmap, None, chk_types_p);
                xa_mod_enforce_loop(tail(forms), privmap, hasauth, authcounts, chk_types_p, cons(f, acc))
            }
        } else {
            let _ok = xa_mod_chk_priv_loop_ex(vec![f], privmap, None, chk_types_p);
            xa_mod_enforce_loop(tail(forms), privmap, hasauth, authcounts, chk_types_p, cons(f, acc))
        }
    }
}

/// Entry point running post-expansion module privacy and authorization enforcement with explicit `chk-types-p`.
pub fn xa_mod_enforce_privs_opts(forms: Val, chk_types_p: Val) -> Val {
    let mr = xa_mod_find_privmeta(forms, None, None, None, None);
    if (nth(0, mr)).is_none() {
        forms
    } else {
        let _gc = xa_mod_chk_gen_collisions(forms, None);
        xa_mod_enforce_loop(forms, nth(1, mr), nth(2, mr), nth(3, mr), chk_types_p, None)
    }
}

/// Generated-name collision guard. Macro output in a `__xa_mod_top` wrapper defines global names (by design), so a
/// same-named definition with a different form from another scope (a module, or top-level code) would silently rebind
/// the first scope's calls; such a pair is rejected. Tracked: every `/`-free `def`/`def-`/`defun`/`defun-local` name
/// and every helper a `/`-free `struct`/`defstruct`/`data` declaration generates. One scope may repeat a name (last
/// wins) until a second scope binds it; from then on every definition of it, from any scope, must be equivalent. Every
/// declaration's member names are checked for a forged `/` too (`xa-mod-chk-decl-members`).
pub fn xa_mod_chk_gen_collisions(forms: Val, seen: Val) -> Val {
    let units = xa_mod_gen_units(xa_mod_gen_own_all(None, forms, None), None);
    xa_mod_gen_scan(units, units, seen, None, xa_mod_gen_decls(forms, None))
}

/// Prepends `(own . x)` for every form x of `xs` (in order) onto `rest`.
pub fn xa_mod_gen_own_all(own: Val, xs: Val, rest: Val) -> Val {
    xa_append_fast(xa_mod_gen_own_rev(own, xs, None), rest)
}

/// `(own . x)` for each form x of `xs`, preserving order.
pub fn xa_mod_gen_own_rev(own: Val, xs: Val, acc: Val) -> Val {
    if pairp(xs) {
        xa_mod_gen_own_rev(own, tail(xs), cons(cons(own, head(xs)), acc))
    } else {
        reverse(acc)
    }
}

/// Lowercase head of a top-level form with at least one argument, or "".
pub fn xa_mod_gen_head(f: Val) -> Val {
    if (pairp(f) && symbolp(head(f)) && (!head(f).is_none()) && pairp(tail(f))) {
        string_downcase(head(f).to_string())
    } else {
        ""
    }
}

/// The `(own . form)` units of the work list `stk`, in order: a `progn` body is spliced under its owner and the form of
/// a `(__xa_mod_top mod form)` wrapper belongs to module `mod` (nil owns top-level code).
pub fn xa_mod_gen_units(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        reverse(acc)
    } else {
        let u = head(stk);
        let f = tail(u);
        let hn = xa_mod_gen_head(f);
        if ((hn == "__xa_mod_top") && pairp(tail(tail(f)))) {
            xa_mod_gen_units(cons(cons(nth(1, f), nth(2, f)), tail(stk)), acc)
        } else if ((hn == "progn") && al_truthy(&(xa_proper_list_p(f)))) {
            xa_mod_gen_units(xa_mod_gen_own_all(head(u), tail(f), tail(stk)), acc)
        } else {
            xa_mod_gen_units(tail(stk), cons(u, acc))
        }
    }
}

/// Lowercase header name of a definition or type declaration `f`, or "" when it has none.
pub fn xa_mod_gen_hdr_str(f: Val) -> Val {
    let nm0 = xa_def_hdr_name(nth(1, f));
    if (symbolp(nm0) && (!nm0.is_none())) {
        string_downcase(nm0.to_string())
    } else {
        ""
    }
}

/// Folds the guard over `rest`, a suffix of `units`; `seen` and `pins` as in `xa-mod-gen-note`, `decls` the declared
/// types of `xa-mod-gen-decls`.
pub fn xa_mod_gen_scan(rest: Val, units: Val, seen: Val, pins: Val, decls: Val) -> Val {
    if rest.is_none() {
        true
    } else {
        let own = head(head(rest));
        let f = tail(head(rest));
        let hn = xa_mod_gen_head(f);
        let r = (if al_truthy(&(xa_str_in(hn, "def", "def-", "defun", "defun-local"))) { {
            let nm = xa_mod_gen_hdr_str(f);
            if ((nm == "") || (string_find(nm, "/", 0) >= 0)) {
                cons(seen, pins)
            } else {
                xa_mod_gen_note(nm, own, cons((if al_truthy(&(xa_str_in(hn, "def", "defun"))) { sym("def") } else { sym("def-") }), tail(f)), units, seen, pins, decls)
            }
        } } else { (if al_truthy(&(xa_str_in(hn, "struct", "defstruct", "data"))) { {
            let _m = xa_mod_chk_decl_members(hn, f, decls);
            xa_mod_gen_note_all(xa_mod_gen_decl_names(hn, f, decls), own, vec![
                sym("__xa_gen_decl"),
                cons((if (hn == "data") { sym("data") } else { sym("struct") }), tail(f))
            ], units, seen, pins, decls)
        } } else { cons(seen, pins) }) });
        xa_mod_gen_scan(tail(rest), units, head(r), tail(r), decls)
    }
}

/// `xa-mod-gen-note` for each of `names` with one shared `form`; returns `(seen . pins)`.
pub fn xa_mod_gen_note_all(names: Val, own: Val, form: Val, units: Val, seen: Val, pins: Val, decls: Val) -> Val {
    if names.is_none() {
        cons(seen, pins)
    } else {
        let r = xa_mod_gen_note(head(names), own, form, units, seen, pins, decls);
        xa_mod_gen_note_all(tail(names), own, form, units, head(r), tail(r), decls)
    }
}

/// Records definition `form` of global name `nm` from scope `own` (a module name, nil for top-level code); returns
/// `(seen . pins)`. `seen` maps a name to `(first-own shared other-own form)`: while one scope owns the name it may
/// redefine it (last wins); an equivalent definition from another scope makes the name shared, and from then on every
/// definition from any scope must stay equivalent. Anything else raises, naming a scope other than `own`. `pins` is nil
/// until a comparison first needs `(list (xa-mod-gen-pins units nil decls))`.
pub fn xa_mod_gen_note(nm: Val, own: Val, form: Val, units: Val, seen: Val, pins: Val, decls: Val) -> Val {
    let hit = xa_avl_get(nm, seen);
    if hit.is_none() {
        cons(xa_avl_put(nm, vec![own, None, None, form], seen), pins)
    } else if ((nth(1, tail(hit))).is_none() && (own == nth(0, tail(hit)))) {
        cons(xa_avl_put(nm, vec![own, None, None, form], seen), pins)
    } else {
        let e = tail(hit);
        let pins1 = if ((!pins.is_none()) || (nth(3, e) == form)) {
            pins
        } else {
            vec![xa_mod_gen_pins(units, None, decls)]
        };
        if al_truthy(&(xa_mod_gen_same_p(nth(3, e), form, head(pins1)))) {
            cons(
                if al_truthy(&(nth(1, e))) {
                    seen
                } else {
                    xa_avl_put(nm, vec![nth(0, e), true, own, nth(3, e)], seen)
                },
                pins1
            )
        } else {
            panic!("{}", concat("Module error: generated definition `", nm, "` in ", xa_mod_gen_scope(own), " conflicts with the one in ", xa_mod_gen_scope((if (al_truthy(&(nth(1, e))) && (own == nth(0, e))) { nth(2, e) } else { nth(0, e) })), " (macro-generated definition names are global; give each expansion a distinct name)"));
        }
    }
}

/// Diagnostic name of a definition scope: `module NAME`, or `top-level code` for nil.
pub fn xa_mod_gen_scope(own: Val) -> Val {
    if own.is_none() {
        "top-level code"
    } else {
        concat("module ", own.to_string())
    }
}

/// The global helper names (lowercase) a `/`-free struct/defstruct (`hn`) or data declaration `f` generates; nil for a
/// qualified or unnamed one. `decls` as in `xa-mod-gen-sfields`.
pub fn xa_mod_gen_decl_names(hn: Val, f: Val, decls: Val) -> Val {
    let nm = xa_mod_gen_hdr_str(f);
    if ((nm == "") || (string_find(nm, "/", 0) >= 0)) {
        None
    } else if (hn == "data") {
        xa_mod_gen_variant_names(tail(tail(f)), vec![concat(nm, "-p")])
    } else {
        xa_mres_field_names(
            nm,
            xa_mod_gen_sfields(nth(1, f), tail(tail(f)), decls),
            vec![concat("make-", nm), concat(nm, "-p")]
        )
    }
}

/// Field specs of struct specs `r2` (header `hdr`), read as `xa-mac-struct-fields-in-with` does: a lone list spec
/// `(a X)`, or `(a X (pred ...))` with an inline refinement, is the typed field `a` when X is surely a type
/// (`xa-mod-gen-sure-type-p`, with the declared types `decls`); otherwise it may be the old-syntax field list `a X ...`,
/// decided later against the type table, whose names include the typed reading's, so its elements are returned.
pub fn xa_mod_gen_sfields(hdr: Val, r2: Val, decls: Val) -> Val {
    let f0 = (if (pairp(r2) && tail(r2).is_none()) { head(r2) } else { None });
    if (!pairp(f0)) {
        r2
    } else if (symbolp(head(f0)) &&
        pairp(tail(f0)) &&
        al_truthy(&(xa_ref_field_tail_ok_p(tail(tail(f0))))) &&
        al_truthy(&(xa_mod_gen_sure_type_p(nth(1, f0), hdr, decls)))) {
        r2
    } else {
        f0
    }
}

/// Whether field type `x` is a type to the struct reader whatever else the program declares: a type application
/// `(C ...)`, a `/`-qualified name, a `!` name (a unique container or an effect), a builtin type the reader takes bare
/// (`xa-mod-gen-builtin-type-p`), a declared type of `decls` or one of header `hdr`'s type parameters.
pub fn xa_mod_gen_sure_type_p(x: Val, hdr: Val, decls: Val) -> Val {
    if pairp(x) {
        if symbolp(head(x)) {
            (if (!head(x).is_none()) { xa_proper_list_p(x) } else { None })
        } else {
            None
        }
    } else if (symbolp(x) && (!x.is_none())) {
        let s = string_downcase(x.to_string());
        if (string_find(s, "/", 0) >= 0) {
            true
        } else {
            if ((s.len() > 1) && (al_at(s, 0) == 33)) {
                true
            } else {
                al_or(
                    xa_mod_gen_builtin_type_p(s),
                    || if (!((xa_avl_get(s, decls)).is_none())) {
                        true
                    } else {
                        (if pairp(hdr) { xa_mod_gen_sym_in_p(s, tail(hdr)) } else { None })
                    }
                )
            }
        }
    } else {
        None
    }
}

/// Builtin type names the struct reader takes as a bare field type: every primitive name (`xa-prim-type-name-p`, with
/// `num` and `number`, types even when a declaration shadows them) but the keywords `xa-is-type-expr-loop` refuses.
pub fn xa_mod_gen_builtin_type_p(s: Val) -> Val {
    if al_truthy(&(xa_prim_type_name_p(s))) {
        (!(al_truthy(&(xa_str_in(
            s,
            "values",
            "struct",
            "data",
            "type",
            "module",
            "import",
            "t",
            "nil",
            "_",
            "?",
            "or",
            "tuple"
        )))))
    } else {
        None
    }
}

/// The lowercase names (a set) of the struct, defstruct, data and type declarations the struct reader knows as declared
/// types: each written directly at top level or as the form of a `(__xa_mod_top mod form)` wrapper, whose headers
/// `xa-mac-collect-hdrs` registers (a `progn` body is not registered, so its types stay unknown to the reader).
pub fn xa_mod_gen_decls(forms: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else {
        let f0 = head(forms);
        let f = if ((xa_mod_gen_head(f0) == "__xa_mod_top") && pairp(tail(tail(f0)))) {
            nth(2, f0)
        } else {
            f0
        };
        let decl_p = if pairp(f) {
            if symbolp(head(f)) {
                if pairp(tail(f)) {
                    xa_str_in(string_downcase(head(f).to_string()), "struct", "defstruct", "data", "type")
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let nm = (if al_truthy(&(decl_p)) { xa_mod_gen_hdr_str(f) } else { "" });
        xa_mod_gen_decls(tail(forms), (if (nm == "") { acc } else { xa_avl_put(nm, true, acc) }))
    }
}

/// Rejects a forged `/` in a member name of struct/defstruct/data declaration `f` (head `hn`), whose generated
/// constructor, predicate or accessor would define another module's qualified function: every struct field (read with
/// `decls`, `xa-mod-gen-sfields`) and variant field must be `/`-free under any type name, and every variant too under an
/// unqualified type; a module's own flattened `(data m/T m/V ...)` keeps each variant under its type's prefix `m/`.
pub fn xa_mod_chk_decl_members(hn: Val, f: Val, decls: Val) -> Val {
    let nm = xa_mod_gen_hdr_str(f);
    let sl = xa_mod_last_slash(nm, 0, -1);
    if (hn == "data") {
        xa_mod_chk_variant_members(tail(tail(f)), if (sl < 0) {
            ""
        } else {
            (&nm[0..(sl + 1)] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        })
    } else {
        xa_mod_chk_no_slash_names(xa_mod_gen_sfields(nth(1, f), tail(tail(f)), decls))
    }
}

/// Checks data variants `vars` for `xa-mod-chk-decl-members`: a variant name may carry `/` only inside the prefix `pfx`
/// of its qualified type (empty for an unqualified type), and a variant field never.
pub fn xa_mod_chk_variant_members(vars: Val, pfx: Val) -> Val {
    if (!pairp(vars)) {
        true
    } else {
        let v = head(vars);
        let vs = (if pairp(v) { head(v) } else { v });
        let vn = (if (symbolp(vs) && (!vs.is_none())) { string_downcase(vs.to_string()) } else { "" });
        let own_p = (
            (pfx.len() > 0) &&
            (
                (vn.len() >= pfx.len()) &&
                ((&vn[0..pfx.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == pfx)
            )
        );
        let _vn = if (string_find(vn, "/", (if al_truthy(&(own_p)) { pfx.len() } else { 0 })) >= 0) {
            panic!("{}", concat("Module error: identifier cannot contain '/': ", vs.to_string()))
        } else {
            true
        };
        let _vf = (if pairp(v) { xa_mod_chk_no_slash_names(tail(v)) } else { true });
        xa_mod_chk_variant_members(tail(vars), pfx)
    }
}

/// Rejects a `/` in the name of any field spec of `specs` (a bare name or `(name T ...)`).
pub fn xa_mod_chk_no_slash_names(specs: Val) -> Val {
    if (!pairp(specs)) {
        true
    } else {
        let fs = xa_mac_field_name(head(specs));
        let _ok = if (symbolp(fs) && (!fs.is_none()) && (string_find(fs.to_string(), "/", 0) >= 0)) {
            panic!("{}", concat("Module error: identifier cannot contain '/': ", fs.to_string()))
        } else {
            true
        };
        xa_mod_chk_no_slash_names(tail(specs))
    }
}

/// The field specs of struct specs `r2` that name a field however the reader takes a lone list spec: a lone `(a X)` or
/// `(a X (pred ...))` gives only `a` (X is a field only when it is no type, so then it carries no `/`, and only the
/// declared-type-aware guard can tell a refinement from a field); every other spec list is all fields.
pub fn xa_mod_gen_sure_fields(r2: Val) -> Val {
    let f0 = (if (pairp(r2) && tail(r2).is_none()) { head(r2) } else { None });
    if (!pairp(f0)) {
        r2
    } else if (symbolp(head(f0)) && pairp(tail(f0)) && al_truthy(&(xa_ref_field_tail_ok_p(tail(tail(f0)))))) {
        vec![head(f0)]
    } else {
        f0
    }
}

/// Whether some symbol of list `xs` has the lowercase name `s`.
pub fn xa_mod_gen_sym_in_p(s: Val, xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if (symbolp(head(xs)) && (!head(xs).is_none()) && (string_downcase(head(xs).to_string()) == s)) {
        true
    } else {
        xa_mod_gen_sym_in_p(s, tail(xs))
    }
}

/// The `/`-free constructor, predicate and field accessor names of data variants `vars`, onto `acc`.
pub fn xa_mod_gen_variant_names(vars: Val, acc: Val) -> Val {
    if (!pairp(vars)) {
        acc
    } else {
        let v = head(vars);
        let vs = (if pairp(v) { head(v) } else { v });
        let vn = (if (symbolp(vs) && (!vs.is_none())) { string_downcase(vs.to_string()) } else { "" });
        xa_mod_gen_variant_names(tail(vars), (if ((vn == "") || (string_find(vn, "/", 0) >= 0)) { acc } else { (if pairp(v) { xa_mres_vfield_names(vn, tail(v), cons(vn, cons(concat(vn, "-p"), acc))) } else { cons(vn, cons(concat(vn, "-p"), acc)) }) }))
    }
}

/// True when generated definitions `a` and `b` are equal up to a consistent renaming of the gensym ids (`__mg_<id>_`) of
/// their local names, so two expansions of one hygienic macro match. A gensym in `pins` (it names a global or is used as
/// data somewhere) must match exactly: copies that call their own expansion's hidden helper, or compare against their
/// own expansion's quoted tag, never compare equal.
pub fn xa_mod_gen_same_p(a: Val, b: Val, pins: Val) -> Val {
    if (a == b) {
        true
    } else {
        xa_mpm_tokens_eq(
            xa_mod_gen_canon(vec![a], None, None, 0, pins),
            xa_mod_gen_canon(vec![b], None, None, 0, pins)
        )
    }
}

/// `xa-mpm-canon-loop` keeping every symbol of `pins` (lowercase names) as a plain symbol.
pub fn xa_mod_gen_canon(stk: Val, acc: Val, idmap: Val, nid: Val, pins: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if x.is_none() {
            xa_mod_gen_canon(rem, cons(cons("n", None), acc), idmap, nid, pins)
        } else if symbolp(x) {
            let s = x.to_string();
            let ls = string_downcase(s);
            let sp = (if (xa_avl_get(ls, pins)).is_none() { xa_mpm_mg_span(ls) } else { None });
            if sp.is_none() {
                xa_mod_gen_canon(rem, cons(cons("s", s), acc), idmap, nid, pins)
            } else {
                let id = (&s[(head(sp) + 5)..tail(sp)] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let hit = xa_avl_get(id, idmap);
                let k = (if hit.is_none() { nid } else { tail(hit) });
                xa_mod_gen_canon(rem, cons(
                    cons(
                        "g",
                        concat((&s[0..head(sp)] /* approximate: byte-string sub, panics off a UTF-8 boundary */), "__mg_c", k.to_string(), (&s[tail(sp)..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
                    ),
                    acc
                ), (if hit.is_none() { xa_avl_put(id, k, idmap) } else { idmap }), (if hit.is_none() { (nid + 1) } else { nid }), pins)
            }
        } else if pairp(x) {
            xa_mod_gen_canon(cons(head(x), cons(tail(x), rem)), cons(cons("p", None), acc), idmap, nid, pins)
        } else if vecp(x) {
            xa_mod_gen_canon(xa_umac_push_vec(x, 0, x.len(), rem), cons(cons("v", x.len()), acc), idmap, nid, pins)
        } else {
            xa_mod_gen_canon(rem, cons(cons("a", x), acc), idmap, nid, pins)
        }
    }
}

/// The gensym-bearing (`__mg_`) names (lowercase set) that `xa-mod-gen-same-p` must compare exactly, over the top-level
/// `units`: global names (definition names, struct/data type and helper names, read with the declared types `decls`)
/// and every gensym used as data (`xa-mod-gen-pin-walk`); in any other top-level form, every gensym. What is left is a
/// gensym used only as a local name inside one definition, whose consistent renaming keeps the definition's meaning.
pub fn xa_mod_gen_pins(units: Val, acc: Val, decls: Val) -> Val {
    if units.is_none() {
        acc
    } else {
        let f = tail(head(units));
        let hn = xa_mod_gen_head(f);
        xa_mod_gen_pins(tail(units), (if al_truthy(&(xa_str_in(hn, "def", "def-", "defun", "defun-local"))) { xa_mod_gen_pin_walk(vec![cons(f, None)], xa_mod_gen_pin_strs(vec![xa_mod_gen_hdr_str(f)], acc)) } else { (if al_truthy(&(xa_str_in(hn, "struct", "defstruct", "data"))) { xa_mod_gen_pin_walk(vec![cons(f, None)], xa_mod_gen_pin_strs(cons(xa_mod_gen_hdr_str(f), xa_mod_gen_decl_names(hn, f, decls)), acc)) } else { xa_mod_gen_pin_walk(vec![cons(f, true)], acc) }) }), decls)
    }
}

/// Adds each gensym-bearing name of `strs` to the set `acc`.
pub fn xa_mod_gen_pin_strs(strs: Val, acc: Val) -> Val {
    if strs.is_none() {
        acc
    } else if (string_find(head(strs), "__mg_", 0) >= 0) {
        xa_mod_gen_pin_strs(tail(strs), xa_avl_put(head(strs), true, acc))
    } else {
        xa_mod_gen_pin_strs(tail(strs), acc)
    }
}

/// Adds to the set `acc` the lowercase name of every gensym-bearing symbol of the work list `stk` of `(x . data)` items
/// that sits in a data position (`data` non-nil): under `quote`, in a vector literal (a raw vector or its `__xa_vec_lit`
/// form), among `case` keys, as the key of a `(record ...)` / `(!record ...)` field (a map key), or inside a
/// `quasiquote` template, whose depth `data` counts so an evaluated `,x` / `,@x` hole stays code.
pub fn xa_mod_gen_pin_walk(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let x = head(head(stk));
        let d = tail(head(stk));
        let rem = tail(stk);
        let hn = if (pairp(x) && symbolp(head(x)) && (!head(x).is_none())) {
            string_downcase(head(x).to_string())
        } else {
            ""
        };
        if (symbolp(x) && (!x.is_none())) {
            xa_mod_gen_pin_walk(rem, if al_truthy(&(d)) {
                xa_mod_gen_pin_strs(vec![string_downcase(x.to_string())], acc)
            } else {
                acc
            })
        } else if al_truthy(&(xa_str_in(hn, "quote", "__xa_vec_lit"))) {
            xa_mod_gen_pin_walk(cons(cons(tail(x), true), rem), acc)
        } else if (hn == "quasiquote") {
            xa_mod_gen_pin_walk(cons(
                cons(tail(x), (if d.is_none() { 1 } else { (if al_eq(d, true) { true } else { (d + 1) }) })),
                rem
            ), acc)
        } else if (al_truthy(&(xa_str_in(hn, "unquote", "unquote-splicing"))) && numberp(d)) {
            xa_mod_gen_pin_walk(cons(cons(tail(x), (if (d > 1) { (d - 1) } else { None })), rem), acc)
        } else if ((hn == "case") && pairp(tail(x))) {
            xa_mod_gen_pin_walk(cons(cons(nth(1, x), d), xa_mod_gen_pin_clauses(tail(tail(x)), d, rem)), acc)
        } else if al_truthy(&(xa_str_in(hn, "record", "!record"))) {
            xa_mod_gen_pin_walk(xa_mod_gen_pin_rec(tail(x), d, rem), acc)
        } else if pairp(x) {
            xa_mod_gen_pin_walk(cons(cons(head(x), d), cons(cons(tail(x), d), rem)), acc)
        } else if vecp(x) {
            xa_mod_gen_pin_walk(xa_mod_gen_pin_vec(x, 0, x.len(), rem), acc)
        } else {
            xa_mod_gen_pin_walk(rem, acc)
        }
    }
}

/// Pushes the items `its` of a record type onto `rem` for `xa-mod-gen-pin-walk`: each field's key as data, the rest of
/// the field (`:opt` and its type) and every other item (`&open` and a row variable) as `d`.
pub fn xa_mod_gen_pin_rec(its: Val, d: Val, rem: Val) -> Val {
    if (!pairp(its)) {
        cons(cons(its, d), rem)
    } else if pairp(head(its)) {
        xa_mod_gen_pin_rec(tail(its), d, cons(cons(head(head(its)), true), cons(cons(tail(head(its)), d), rem)))
    } else {
        xa_mod_gen_pin_rec(tail(its), d, cons(cons(head(its), d), rem))
    }
}

/// Pushes the elements of vector `v` from index `i` onto `rem` as data items.
pub fn xa_mod_gen_pin_vec(v: Val, i: Val, n: Val, rem: Val) -> Val {
    if (i >= n) {
        rem
    } else {
        xa_mod_gen_pin_vec(v, (i + 1), n, cons(cons(al_at(v, i), true), rem))
    }
}

/// Pushes the `case` clauses `cls` onto `rem` for `xa-mod-gen-pin-walk`: each clause's keys as data, its body as `d`.
pub fn xa_mod_gen_pin_clauses(cls: Val, d: Val, rem: Val) -> Val {
    if (!pairp(cls)) {
        cons(cons(cls, d), rem)
    } else if pairp(head(cls)) {
        xa_mod_gen_pin_clauses(tail(cls), d, cons(cons(head(head(cls)), true), cons(cons(tail(head(cls)), d), rem)))
    } else {
        xa_mod_gen_pin_clauses(tail(cls), d, cons(cons(head(cls), d), rem))
    }
}

/// Non-stripping pre-pass checking module privacy and `authcounts` before alias expansion or between macro waves.
pub fn xa_mod_chk_privs_pre(forms: Val) -> Val {
    let mr = xa_mod_find_privmeta(forms, None, None, None, None);
    if (nth(0, mr)).is_none() {
        true
    } else {
        let _ok = xa_mod_enforce_loop(forms, nth(1, mr), nth(2, mr), nth(3, mr), true, None);
        true
    }
}

/// Entry point running post-expansion module privacy and authorization enforcement whenever module metadata is present.
pub fn xa_mod_enforce_privs(forms: Val) -> Val {
    xa_mod_enforce_privs_opts(forms, true)
}

/// Extracts the function name symbol from either a plain symbol or a generic `(name tp1 ...)` header.
pub fn xa_def_hdr_name(hdr: Val) -> Val {
    if symbolp(hdr) {
        hdr
    } else if (pairp(hdr) && symbolp(head(hdr))) {
        head(hdr)
    } else {
        None
    }
}

/// Fast-path scan checking whether top-level forms or XIF metas contain any `(type ...)` alias definitions.
pub fn xa_ta_has_alias_p(forms: Val, ifm: Val) -> Val {
    if pairp(forms) {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && (string_downcase(head(f).to_string()) == "type")) {
            true
        } else {
            xa_ta_has_alias_p(tail(forms), ifm)
        }
    } else if pairp(ifm) {
        let m = head(ifm);
        if (pairp(m) && symbolp(head(m)) && (string_downcase(head(m).to_string()) == "__xa_type_meta")) {
            true
        } else {
            xa_ta_has_alias_p(None, tail(ifm))
        }
    } else {
        None
    }
}

/// Collects lowercased `struct`/`defstruct`/`data` and XIF meta type names with arities to detect alias collisions.
pub fn xa_ta_collect_sd_loop(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "struct") || (hn == "defstruct") || (hn == "data")) {
                let hinfo = xa_parse_type_hdr(nth(1, f), (if (hn == "data") { "Data error" } else { "Struct error" }));
                xa_ta_collect_sd_loop(tail(forms), xa_ta_sd_mark_nt(nth(0, hinfo), xa_nt_carrier_p(f), xa_avl_put(nth(0, hinfo), nth(1, hinfo), acc)))
            } else if al_truthy(&(xa_nt_meta_form_p(f))) {
                xa_ta_collect_sd_loop(tail(forms), xa_ta_sd_mark_nt(nth(1, f), true, xa_avl_put(nth(1, f), nth(2, f), acc)))
            } else if ((hn == "__xa_struct_meta") || (hn == "__xa_data_meta")) {
                let nt = (if (pairp(tail(tail(tail(tail(f))))) && numberp(nth(4, f))) { nth(4, f) } else { 0 });
                xa_ta_collect_sd_loop(tail(forms), xa_avl_put(nth(1, f), nt, acc))
            } else {
                xa_ta_collect_sd_loop(tail(forms), acc)
            }
        } else {
            xa_ta_collect_sd_loop(tail(forms), acc)
        }
    }
}

/// Adds newtype name `nm` (when `nt-p`, for a carrier struct or a newtype record) to the reserved ` ?nts` name set of
/// `sdmap`, which tells `xa-ta-rw-type` a newtype from a declared struct; `xa-ta-put-decls` skips the key.
pub fn xa_ta_sd_mark_nt(nm: Val, nt_p: Val, sdmap: Val) -> Val {
    if al_truthy(&(nt_p)) {
        xa_avl_put(" ?nts", xa_avl_put(nm, true, xa_sb_get_val(" ?nts", sdmap)), sdmap)
    } else {
        sdmap
    }
}

/// Validates that a `__xa_type_meta` type-parameter list is a proper list of distinct non-reserved strings.
/// An `!e` entry is an EFFECT parameter and is accepted under the same rules a `(type (Handler !e) ...)`
/// header parses, so a cross-unit effect-parameterized alias survives XIF/XAO interface validation.
pub fn xa_ta_valid_tparams_p(tps: Val, seen: Val) -> Val {
    if tps.is_none() {
        true
    } else if pairp(tps).is_none() {
        None
    } else {
        let p = head(tps);
        if stringp(p).is_none() {
            None
        } else {
            let low = string_downcase(p);
            if ((p.len() == 0) || (string_find(p, "/", 0) >= 0)) {
                None
            } else if (al_at(p, 0) == 33) {
                let en = if (low.len() > 1) {
                    (&low[1..low.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                } else {
                    ""
                };
                if ((en.len() == 0) ||
                    (en == "pure") ||
                    al_truthy(&(xa_cap_name_valid_p(en))) ||
                    al_truthy(&(xa_type_fbip_base_p(en))) ||
                    (!((xa_sb_has_p(low, seen)).is_none()))) {
                    None
                } else {
                    xa_ta_valid_tparams_p(tail(tps), xa_avl_put(low, true, seen))
                }
            } else if al_truthy(&(xa_prim_type_name_p(low))) {
                None
            } else if (!((xa_sb_has_p(low, seen)).is_none())) {
                None
            } else {
                xa_ta_valid_tparams_p(tail(tps), xa_avl_put(low, true, seen))
            }
        }
    }
}

/// Validates the shape and invariants of an `(__xa_type_meta name arity tparams target [refined])` XIF record.
/// The optional 6th slot is the Wave-T12 refined-alias marker and may only be `t`: XIF1 carries an alias
/// TARGET but not its refinement predicate, so the marker is what lets an importing unit fail closed.
pub fn xa_ta_valid_meta_p(m: Val) -> Val {
    if pairp(m) {
        if al_truthy(&(xa_proper_list_p(m))) {
            if al_truthy(&(if (xa_list_len(m) == 5) {
                    true
                } else {
                    if (xa_list_len(m) == 6) {
                        (if al_eq(nth(5, m), true) { true } else { xa_ref_mark_shape_p(nth(5, m)) })
                    } else {
                        None
                    }
                })) {
                if symbolp(head(m)) {
                    if (string_downcase(head(m).to_string()) == "__xa_type_meta") {
                        {
                            let nm = nth(1, m);
                            let ar = nth(2, m);
                            let tps = nth(3, m);
                            if stringp(nm) {
                                if (nm.len() > 0) {
                                    if (!(al_at(nm, 0) == 33)) {
                                        if xa_builtin_type_name_p(string_downcase(nm)).is_none() {
                                            if numberp(ar) {
                                                if al_truthy(&(xa_fixnum_fits(ar))) {
                                                    if (ar >= 0) {
                                                        (if al_truthy(&(xa_ta_valid_tparams_p(tps, None))) { (xa_list_len(tps) == ar) } else { None })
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

/// Seeds the type-alias table from sibling-module `(__xa_type_meta name arity tparams target)` XIF records,
/// rejecting malformed records, builtin hijacks, and struct/data collisions.
pub fn xa_ta_seed_metas(ifm: Val, sdmap: Val, tamap: Val) -> Val {
    if ifm.is_none() {
        tamap
    } else {
        let m = head(ifm);
        if (pairp(m) && symbolp(head(m)) && (string_downcase(head(m).to_string()) == "__xa_type_meta")) {
            if xa_ta_valid_meta_p(m).is_none() {
                panic!("{}", "Type error: malformed __xa_type_meta record");
            } else {
                let nm = string_downcase(nth(1, m));
                let ent = if (xa_list_len(m) == 6) {
                    vec![nth(2, m), nth(3, m), nth(4, m), nth(5, m)]
                } else {
                    vec![nth(2, m), nth(3, m), nth(4, m)]
                };
                let prev = xa_avl_get(nm, tamap);
                if (!((xa_sb_has_p(nm, sdmap)).is_none())) {
                    panic!("{}", concat("Type error: type alias ", concat(nm, " conflicts with struct/data definition")));
                } else if ((!prev.is_none()) && (!(tail(prev) == ent))) {
                    panic!("{}", concat("Type error: duplicate type alias ", nm));
                } else {
                    xa_ta_seed_metas(tail(ifm), sdmap, xa_avl_put(nm, ent, tamap))
                }
            }
        } else {
            xa_ta_seed_metas(tail(ifm), sdmap, tamap)
        }
    }
}

/// Collects and validates top-level `(type hdr target)` definitions, rejecting builtins, duplicates, and struct/data collisions.
pub fn xa_ta_collect_aliases(forms: Val, sdmap: Val, tamap: Val, order: Val) -> Val {
    if forms.is_none() {
        cons(tamap, reverse(order))
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && (string_downcase(head(f).to_string()) == "type")) {
            if (xa_proper_list_p(f).is_none() || (!(xa_list_len(f) == 3))) {
                panic!("{}", "Type error: expected (type Name Target)");
            } else {
                let hinfo = xa_parse_type_hdr(nth(1, f), "Type error");
                let tname = nth(0, hinfo);
                let ar = nth(1, hinfo);
                let tps = nth(2, hinfo);
                let tgt = nth(2, f);
                let _effok = xa_validate_tdecl_effs(vec![tgt], xa_hdr_effparams_only(tps, None));
                if ((tname.len() == 0) || (al_at(tname, 0) == 33)) {
                    panic!("{}", concat("Type error: invalid type alias name ", tname));
                } else if (al_at(tname, 0) == 32) {
                    xa_rec_chk_decl_name(tname)
                } else if al_truthy(&(xa_builtin_type_name_p(tname))) {
                    panic!("{}", concat("Type error: cannot redefine builtin type ", tname));
                } else if (!((xa_sb_has_p(tname, tamap)).is_none())) {
                    panic!("{}", concat("Type error: duplicate type alias ", tname));
                } else if (!((xa_sb_has_p(tname, sdmap)).is_none())) {
                    panic!("{}", concat("Type error: type alias ", concat(tname, " conflicts with struct/data definition")));
                } else {
                    xa_ta_collect_aliases(tail(forms), sdmap, xa_avl_put(tname, vec![ar, tps, tgt], tamap), cons(tname, order))
                }
            }
        } else {
            xa_ta_collect_aliases(tail(forms), sdmap, tamap, order)
        }
    }
}

/// Builds an identity substitution map for enclosing generic type parameters so they shadow top-level type aliases.
pub fn xa_ta_tpset_submap(tps: Val, acc: Val) -> Val {
    if tps.is_none() {
        acc
    } else {
        xa_ta_tpset_submap(tail(tps), xa_avl_put(head(tps), string_to_symbol(head(tps)), acc))
    }
}

/// Zips formal type-alias parameters with already-expanded argument types into a fresh capture-avoiding substitution map.
pub fn xa_ta_bind_submap(tps: Val, vals: Val, acc: Val) -> Val {
    if (tps.is_none() || vals.is_none()) {
        acc
    } else {
        xa_ta_bind_submap(tail(tps), tail(vals), xa_avl_put(head(tps), head(vals), acc))
    }
}

/// Explicit-stack type-alias expander enforcing arity, capture-avoiding substitution (wrapping bare 0-arity
/// struct/data names inside alias bodies as `(struct Name)`), cycle detection, and a work bound: `steps0` starts at
/// minus the budget and every visited node (plus every alias application) counts one step until it passes 0.
pub fn xa_ta_exp_eval(texpr: Val, submap: Val, vis: Val, sdmap: Val, tamap: Val, kstk: Val, steps0: Val) -> Val {
    let steps = (steps0 + 1);
    xa_ta_exp_eval_at(texpr, submap, vis, sdmap, tamap, kstk, steps)
}

/// Dispatch body of `xa-ta-exp-eval` for one node once its visit has been charged to `steps`.
pub fn xa_ta_exp_eval_at(texpr: Val, submap: Val, vis: Val, sdmap: Val, tamap: Val, kstk: Val, steps: Val) -> Val {
    if (steps > 0) {
        panic!("{}", "Type error: type alias expansion limit exceeded");
    } else if symbolp(texpr) {
        let low = string_downcase(texpr.to_string());
        let shit = xa_avl_get(low, submap);
        if (!shit.is_none()) {
            xa_ta_exp_cont(tail(shit), sdmap, tamap, kstk, steps)
        } else {
            let ent = xa_sb_get_val(low, tamap);
            if ent.is_none() {
                let arity = (if al_truthy(&(vis)) { xa_sb_get_val(low, sdmap) } else { None });
                if (arity == 0) {
                    xa_ta_exp_cont(vec![sym("struct"), texpr], sdmap, tamap, kstk, steps)
                } else {
                    xa_ta_exp_cont(texpr, sdmap, tamap, kstk, steps)
                }
            } else {
                let _fr = xa_ta_chk_foreign_refined(low, ent);
                let ar = head(ent);
                let tgt = nth(2, ent);
                if (ar > 0) {
                    panic!("{}", concat("Type error: Type alias ", concat(low, concat(" expects ", concat(ar.to_string(), (if (ar == 1) { " type argument, got 0" } else { " type arguments, got 0" }))))));
                } else if (!((xa_sb_has_p(low, vis)).is_none())) {
                    panic!("{}", concat("Type error: cyclic type alias ", low));
                } else {
                    xa_ta_exp_eval(tgt, None, xa_avl_put(low, true, vis), sdmap, tamap, kstk, (steps + 1))
                }
            }
        }
    } else if (pairp(texpr) && al_truthy(&(xa_proper_list_p(texpr))) && symbolp(head(texpr))) {
        let hd = head(texpr);
        let hs = string_downcase(hd.to_string());
        let args = tail(texpr);
        if ((hs == "struct") || (hs == "quote")) {
            xa_ta_exp_cont(texpr, sdmap, tamap, kstk, steps)
        } else if (hs == "fn") {
            let alen = xa_list_len(args);
            if (((alen == 2) || (alen == 3)) && al_truthy(&(xa_proper_list_p(head(args))))) {
                let fps = head(args);
                let fret = nth(1, args);
                let haseff = (alen == 3);
                let feff = (if (alen == 3) { xa_ta_sub_eff(nth(2, args), submap) } else { None });
                if fps.is_none() {
                    xa_ta_exp_eval(fret, submap, vis, sdmap, tamap, cons(vec![2, hd, None, haseff, feff], kstk), steps)
                } else {
                    xa_ta_exp_eval(head(fps), submap, vis, sdmap, tamap, cons(vec![1, hd, None, tail(fps), fret, submap, vis, haseff, feff], kstk), steps)
                }
            } else {
                xa_ta_exp_cont(texpr, sdmap, tamap, kstk, steps)
            }
        } else {
            let ent = xa_sb_get_val(hs, tamap);
            if al_truthy(&(ent)) {
                let _fr = xa_ta_chk_foreign_refined(hs, ent);
                let ar = head(ent);
                let tps = nth(1, ent);
                let tgt = nth(2, ent);
                let got = xa_list_len(args);
                if (!(ar == got)) {
                    panic!("{}", concat("Type error: Type alias ", concat(hs, concat(" expects ", concat(ar.to_string(), concat((if (ar == 1) { " type argument, got " } else { " type arguments, got " }), got.to_string()))))));
                } else if (!((xa_sb_has_p(hs, vis)).is_none())) {
                    panic!("{}", concat("Type error: cyclic type alias ", hs));
                } else if args.is_none() {
                    xa_ta_exp_eval(tgt, None, xa_avl_put(hs, true, vis), sdmap, tamap, kstk, (steps + 1))
                } else {
                    xa_ta_exp_eval(head(args), submap, vis, sdmap, tamap, cons(vec![3, hs, tps, tgt, None, tail(args), submap, vis], kstk), (steps + 1))
                }
            } else if args.is_none() {
                xa_ta_exp_cont(texpr, sdmap, tamap, kstk, steps)
            } else {
                xa_ta_exp_eval(head(args), submap, vis, sdmap, tamap, cons(vec![0, hd, None, tail(args), submap, vis], kstk), steps)
            }
        }
    } else {
        xa_ta_exp_cont(texpr, sdmap, tamap, kstk, steps)
    }
}

/// Continuation machine for `xa-ta-exp-eval` rebuilding expanded type constructors, `fn` signatures, and alias instantiations
/// (a bottom `(4)` frame returns `(value . steps)` so callers can charge the work to a shared budget).
pub fn xa_ta_exp_cont(val: Val, sdmap: Val, tamap: Val, kstk: Val, steps: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 0) {
            let ndone = cons(val, nth(2, fr));
            let todo = nth(3, fr);
            if todo.is_none() {
                xa_ta_exp_cont(cons(nth(1, fr), reverse(ndone)), sdmap, tamap, rem, steps)
            } else {
                xa_ta_exp_eval(head(todo), nth(4, fr), nth(5, fr), sdmap, tamap, cons(vec![0, nth(1, fr), ndone, tail(todo), nth(4, fr), nth(5, fr)], rem), steps)
            }
        } else if (kind == 1) {
            let ndone = cons(val, nth(2, fr));
            let todo = nth(3, fr);
            if todo.is_none() {
                xa_ta_exp_eval(nth(4, fr), nth(5, fr), nth(6, fr), sdmap, tamap, cons(vec![2, nth(1, fr), reverse(ndone), nth(7, fr), nth(8, fr)], rem), steps)
            } else {
                xa_ta_exp_eval(head(todo), nth(5, fr), nth(6, fr), sdmap, tamap, cons(
                    vec![1, nth(1, fr), ndone, tail(todo), nth(4, fr), nth(5, fr), nth(6, fr), nth(7, fr), nth(8, fr)],
                    rem
                ), steps)
            }
        } else if (kind == 2) {
            if al_truthy(&(nth(3, fr))) {
                xa_ta_exp_cont(vec![nth(1, fr), nth(2, fr), val, nth(4, fr)], sdmap, tamap, rem, steps)
            } else {
                xa_ta_exp_cont(vec![nth(1, fr), nth(2, fr), val], sdmap, tamap, rem, steps)
            }
        } else if (kind == 4) {
            cons(val, steps)
        } else {
            let ndone = cons(val, nth(4, fr));
            let todo = nth(5, fr);
            if todo.is_none() {
                let sub1 = xa_ta_bind_submap(nth(2, fr), reverse(ndone), None);
                xa_ta_exp_eval(nth(3, fr), sub1, xa_avl_put(nth(1, fr), true, nth(7, fr)), sdmap, tamap, rem, (steps + 1))
            } else {
                xa_ta_exp_eval(head(todo), nth(6, fr), nth(7, fr), sdmap, tamap, cons(vec![3, nth(1, fr), nth(2, fr), nth(3, fr), ndone, tail(todo), nth(6, fr), nth(7, fr)], rem), steps)
            }
        }
    }
}

/// Per-expansion type size/work cap (`tlim`): 2048 nodes in the Tier-1 sandbox (`nodelim` > 0), 100000 otherwise.
pub fn xa_ta_type_lim(nodelim: Val) -> Val {
    if (nodelim > 0) {
        2048
    } else {
        100000
    }
}

/// Total budget for eagerly expanding every declared alias (used or not): the sandbox node limit, else 1000000.
pub fn xa_ta_total_lim(nodelim: Val) -> Val {
    if (nodelim > 0) {
        nodelim
    } else {
        1000000
    }
}

/// Rejects an expanded type whose tree size (shared alias arguments counted once per occurrence) exceeds `lim`
/// nodes, so every later tree walk over it stays bounded; returns the node count otherwise.
pub fn xa_ta_chk_size(etgt: Val, lim: Val) -> Val {
    let n = (if pairp(etgt) { xa_mac_count_nodes_lim(vec![etgt], 0, lim) } else { 1 });
    if (n > lim) {
        panic!("{}", "Type error: type alias expansion exceeds the type size budget");
    } else {
        n
    }
}

/// Expands all type aliases inside a single surface type expression under active type-parameter shadowing `submap`,
/// bounding both the expansion work and the expanded tree size by `tlim`.
pub fn xa_ta_rw_type(texpr: Val, submap: Val, sdmap: Val, tamap: Val, tlim: Val) -> Val {
    let et = xa_ta_exp_eval(texpr, submap, None, sdmap, tamap, None, (0 - tlim));
    let _n = xa_ta_chk_size(et, tlim);
    let nts = xa_sb_get_val(" ?nts", sdmap);
    if nts.is_none() {
        et
    } else {
        xa_ta_unwrap_nt(et, submap, nts)
    }
}

/// Gives back the nominal `N` for every `(struct N)` reference the expansion wrote for a newtype `N` of the name set
/// `nts`, unless a type variable of `submap` shadows `N` (there the reference keeps the newtype apart from the variable):
/// an alias naming a newtype stands for the newtype, as the bare name does, and not for its carrier struct.
pub fn xa_ta_unwrap_nt(ty: Val, submap: Val, nts: Val) -> Val {
    if pairp(ty).is_none() {
        ty
    } else if (symbolp(head(ty)) && (head(ty).to_string() == "quote")) {
        ty
    } else if (symbolp(head(ty)) &&
        (string_downcase(head(ty).to_string()) == "struct") &&
        pairp(tail(ty)) &&
        tail(tail(ty)).is_none() &&
        symbolp(nth(1, ty)) &&
        (!((nth(1, ty)).is_none()))) {
        let low = string_downcase((nth(1, ty)).to_string());
        if (al_truthy(&(xa_sb_has_p(low, nts))) && (xa_avl_get(low, submap)).is_none()) {
            nth(1, ty)
        } else {
            ty
        }
    } else {
        xa_ta_unwrap_nt_list(ty, submap, nts, None)
    }
}

/// Spine walk of `xa-ta-unwrap-nt`, preserving a dotted tail.
pub fn xa_ta_unwrap_nt_list(xs: Val, submap: Val, nts: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs).is_none() {
        xa_rev_prepend(acc, xs)
    } else {
        xa_ta_unwrap_nt_list(tail(xs), submap, nts, cons(xa_ta_unwrap_nt(head(xs), submap, nts), acc))
    }
}

/// Validates a fully expanded type-alias target expression against declared types and the alias's own `tpset`.
pub fn xa_ta_check_target(etgt: Val, declstbl: Val, tpset: Val) -> Val {
    let _v = xa_norm_type_validate_loop(vec![cons(etgt, None)], declstbl, None, tpset, None);
    if symbolp(etgt) {
        let s = string_downcase(etgt.to_string());
        if ((s.len() > 0) && (al_at(s, 0) == 33)) {
            true
        } else if al_truthy(&(xa_prim_type_name_in_p(s, declstbl, None))) {
            if ((s == "values") ||
                (s == "struct") ||
                (s == "data") ||
                (s == "type") ||
                (s == "module") ||
                (s == "import") ||
                (s == "t") ||
                (s == "nil") ||
                (s == "_") ||
                (s == "?") ||
                (s == "tuple")) {
                panic!("{}", concat("Type error: invalid type alias target ", s));
            } else {
                true
            }
        } else if ((!tpset.is_none()) && (!((xa_sb_has_p(s, tpset)).is_none()))) {
            true
        } else if (!((xa_lookup_tdecl_info(s, declstbl, None)).is_none())) {
            true
        } else {
            panic!("{}", concat("Type error: unknown type ", s));
        }
    } else if pairp(etgt) {
        true
    } else {
        panic!("{}", concat("Type error: invalid type alias target ", etgt.to_string()));
    }
}

/// Eagerly expands every declared alias body to catch unused cycles/arity/unknown-type errors and builds `__xa_type_meta`
/// records. Expansion work plus expanded size of all aliases share one `budget` (each also capped by `tlim`), so even
/// unused declarations (`(type (D1 a) (D0 (D0 a)))` chains) fail fast before any tree walk over their targets.
pub fn xa_ta_validate_all(order: Val, sdmap: Val, declstbl: Val, tamap: Val, strict: Val, tlim: Val, budget: Val, acc: Val) -> Val {
    if order.is_none() {
        reverse(acc)
    } else {
        let nm = head(order);
        let ent = xa_sb_get_val(nm, tamap);
        let ar = nth(0, ent);
        let tps = nth(1, ent);
        let tgt = nth(2, ent);
        let tpset = xa_str_list_to_avl(tps, None);
        let sub0 = xa_ta_tpset_submap(tps, None);
        let vis0 = xa_avl_put(nm, true, None);
        let cap = (if (budget < tlim) { budget } else { tlim });
        let r = xa_ta_exp_eval(tgt, sub0, vis0, sdmap, tamap, vec![vec![4]], (0 - cap));
        let etgt = head(r);
        let used = (cap + tail(r));
        let rest = (budget - used);
        let n = xa_ta_chk_size(etgt, (if (rest < tlim) { rest } else { tlim }));
        let _chk = (if al_truthy(&(strict)) { xa_ta_check_target(etgt, declstbl, tpset) } else { true });
        xa_ta_validate_all(tail(order), sdmap, declstbl, tamap, strict, tlim, (rest - n), cons(vec![sym("__xa_type_meta"), nm, ar, tps, etgt], acc))
    }
}

/// Explicit-stack helper expanding alias types inside a list of expressions.
pub fn xa_ta_rw_expr_list(xs: Val, submap: Val, sdmap: Val, tamap: Val, tlim: Val, kstk: Val) -> Val {
    if xs.is_none() {
        xa_ta_rw_expr_cont(None, submap, sdmap, tamap, tlim, kstk)
    } else {
        xa_ta_rw_expr_eval(head(xs), submap, sdmap, tamap, tlim, cons(vec![0, None, tail(xs)], kstk))
    }
}

/// Explicit-stack helper expanding alias types inside `case`/`match`/`recv-match` clause bodies while keeping keys/patterns intact.
pub fn xa_ta_rw_expr_clauses(cls: Val, isrecv: Val, submap: Val, sdmap: Val, tamap: Val, tlim: Val, kstk: Val) -> Val {
    if cls.is_none() {
        xa_ta_rw_expr_cont(None, submap, sdmap, tamap, tlim, kstk)
    } else {
        let cl0 = head(cls);
        if pairp(cl0).is_none() {
            xa_ta_rw_expr_clauses(tail(cls), isrecv, submap, sdmap, tamap, tlim, kstk)
        } else if (al_truthy(&(isrecv)) &&
            pairp(head(cl0)) &&
            symbolp(head(head(cl0))) &&
            (string_downcase(head(head(cl0)).to_string()) == ":after") &&
            pairp(tail(head(cl0)))) {
            xa_ta_rw_expr_eval(nth(1, head(cl0)), submap, sdmap, tamap, tlim, cons(vec![5, None, tail(cls), tail(cl0), isrecv], kstk))
        } else {
            xa_ta_rw_expr_list(tail(cl0), submap, sdmap, tamap, tlim, cons(vec![4, None, tail(cls), xa_ta_rw_pat(head(cl0), submap, sdmap, tamap, tlim), isrecv], kstk))
        }
    }
}

/// Expands aliases in the typed binders and initializers of an `if-some` / `when-some` binding spec.
pub fn xa_ta_rw_some_spec(spec: Val, submap: Val, sdmap: Val, tamap: Val, tlim: Val) -> Val {
    if (pairp(spec) && symbolp(head(spec))) {
        cons(head(spec), xa_ta_rw_some_inits(tail(spec), submap, sdmap, tamap, tlim, None))
    } else {
        xa_ta_rw_some_ents(spec, submap, sdmap, tamap, tlim, None)
    }
}

/// Rewrites initializer expressions of one binding entry.
pub fn xa_ta_rw_some_inits(es: Val, submap: Val, sdmap: Val, tamap: Val, tlim: Val, acc: Val) -> Val {
    if pairp(es).is_none() {
        xa_rev_prepend(acc, es)
    } else {
        xa_ta_rw_some_inits(tail(es), submap, sdmap, tamap, tlim, cons(xa_ta_rw_expr_eval(head(es), submap, sdmap, tamap, tlim, None), acc))
    }
}

/// Rewrites binding-list entries: typed binder types as types, initializers as expressions.
pub fn xa_ta_rw_some_ents(bs: Val, submap: Val, sdmap: Val, tamap: Val, tlim: Val, acc: Val) -> Val {
    if pairp(bs).is_none() {
        xa_rev_prepend(acc, bs)
    } else {
        let b = head(bs);
        let nb = if pairp(b) {
            cons(
                xa_ta_rw_bnd_lhs(b, submap, sdmap, tamap, tlim),
                xa_ta_rw_some_inits(tail(b), submap, sdmap, tamap, tlim, None)
            )
        } else {
            b
        };
        xa_ta_rw_some_ents(tail(bs), submap, sdmap, tamap, tlim, cons(nb, acc))
    }
}

/// Expands aliases in the types of a clause pattern's type patterns and walks its record defaults as expressions.
pub fn xa_ta_rw_pat(pat: Val, submap: Val, sdmap: Val, tamap: Val, tlim: Val) -> Val {
    if xa_mpat_pslots_p(pat).is_none() {
        pat
    } else {
        xa_mpat_pfill(pat, xa_ta_rw_pslots(xa_mpat_pslots(pat), submap, sdmap, tamap, tlim, None))
    }
}

/// Rewrites pattern slots: types through `xa-ta-rw-type`, defaults through `xa-ta-rw-expr-eval`.
pub fn xa_ta_rw_pslots(slots: Val, submap: Val, sdmap: Val, tamap: Val, tlim: Val, acc: Val) -> Val {
    if slots.is_none() {
        reverse(acc)
    } else {
        let s = head(slots);
        xa_ta_rw_pslots(tail(slots), submap, sdmap, tamap, tlim, cons(
            if (head(s) == "T") {
                xa_ta_rw_type(nth(1, s), submap, sdmap, tamap, tlim)
            } else {
                xa_ta_rw_expr_eval(nth(1, s), submap, sdmap, tamap, tlim, None)
            },
            acc
        ))
    }
}

/// Rewrites a single `let`/`let*`/`par-let` binding LHS to expand any type alias in `((x T) init)`; a malformed typed
/// binder keeps its extra elements or dotted tail so `xa-mac-rw-bnd-type-in` still rejects it.
pub fn xa_ta_rw_bnd_lhs(b: Val, submap: Val, sdmap: Val, tamap: Val, tlim: Val) -> Val {
    if (pairp(b) && pairp(head(b)) && pairp(tail(head(b)))) {
        cons(
            head(head(b)),
            cons(xa_ta_rw_type(nth(1, head(b)), submap, sdmap, tamap, tlim), tail(tail(head(b))))
        )
    } else if pairp(b) {
        head(b)
    } else {
        b
    }
}

/// Tests whether a binding list holds only proper untyped `(name init)` pairs, which `xa-ta-rw-expr-eval` rebuilds
/// unchanged (a typed `((x T) init)` binder or any other shape may be rewritten or rejected).
pub fn xa_ta_rw_bnds_plain_p(bnds: Val) -> Val {
    if bnds.is_none() {
        true
    } else if pairp(bnds).is_none() {
        None
    } else {
        let b = head(bnds);
        if (pairp(b) &&
            pairp(tail(b)) &&
            tail(tail(b)).is_none() &&
            (!(pairp(head(b)) && pairp(tail(head(b)))))) {
            xa_ta_rw_bnds_plain_p(tail(bnds))
        } else {
            None
        }
    }
}

/// Compound-expression step of `xa-rw-need-loop` mode 1, dispatching on the head exactly as `xa-ta-rw-expr-eval` does
/// (symbols are interned case-folded); every form that can carry a type (typed binders, `lambda`, `mv-let`, `bind`,
/// `recv-match`) counts as needing the rewrite.
pub fn xa_ta_rw_need_expr(x: Val, kind: Val, rest: Val, stk: Val) -> Val {
    let hd = head(x);
    let args = tail(x);
    if symbolp(hd).is_none() {
        xa_rw_need_loop(0, x, xa_rw_need_push(kind, rest, stk), 1)
    } else {
        let __xar_case_k = hd;
        if __xar_case_k == sym("quote") || __xar_case_k == sym("quasiquote") {
            xa_rw_need_loop(kind, rest, stk, 1)
        } else if __xar_case_k == sym("let") || __xar_case_k == sym("let*") {
            xa_ta_rw_need_let(args, kind, rest, stk)
        } else if __xar_case_k == sym("par-let") {
            if (pairp(args) && al_truthy(&(xa_mod_bnds_pair_list_p(head(args))))) {
                xa_ta_rw_need_let(args, kind, rest, stk)
            } else {
                xa_rw_need_loop(0, args, xa_rw_need_push(kind, rest, stk), 1)
            }
        } else if __xar_case_k == sym("lambda") || __xar_case_k == sym("mv-let") || __xar_case_k == sym("bind") {
            if pairp(args) {
                true
            } else {
                xa_rw_need_loop(kind, rest, stk, 1)
            }
        } else if __xar_case_k == sym("cond") {
            if args.is_none() {
                xa_rw_need_loop(kind, rest, stk, 1)
            } else {
                xa_rw_need_loop(2, args, xa_rw_need_push(kind, rest, stk), 1)
            }
        } else if __xar_case_k == sym("case") || __xar_case_k == sym("match") {
            if pairp(args) {
                xa_rw_need_loop(4, args, xa_rw_need_push(kind, rest, stk), 1)
            } else {
                xa_rw_need_loop(kind, rest, stk, 1)
            }
        } else if __xar_case_k == sym("recv-match") {
            true
        } else {
            let hn = hd.to_string();
            if al_truthy(&(xa_str_in(hn, "if-some", "when-some", "if-match", "when-match"))) {
                true
            } else if (hn == "__xa_vec_lit") {
                xa_rw_need_loop(kind, rest, stk, 1)
            } else if (hn == "__xa_setq") {
                if pairp(args) {
                    xa_rw_need_loop(0, tail(args), xa_rw_need_push(kind, rest, stk), 1)
                } else {
                    xa_rw_need_loop(kind, rest, stk, 1)
                }
            } else {
                xa_rw_need_loop(0, args, xa_rw_need_push(kind, rest, stk), 1)
            }
        }
    }
}

/// `let`/`let*`/`par-let` step of `xa-ta-rw-need-expr`: plain bindings are scanned (initializers, then the body),
/// anything else needs the rewrite.
pub fn xa_ta_rw_need_let(args: Val, kind: Val, rest: Val, stk: Val) -> Val {
    if (pairp(args) && al_truthy(&(xa_ta_rw_bnds_plain_p(head(args))))) {
        xa_rw_need_loop(1, head(args), xa_rw_need_push(0, tail(args), xa_rw_need_push(kind, rest, stk)), 1)
    } else {
        true
    }
}

/// Explicit-stack expression walker expanding type aliases in typed `let`/`let*`/`par-let` bindings across function bodies.
pub fn xa_ta_rw_expr_eval(expr: Val, submap: Val, sdmap: Val, tamap: Val, tlim: Val, kstk: Val) -> Val {
    if pairp(expr).is_none() {
        xa_ta_rw_expr_cont(expr, submap, sdmap, tamap, tlim, kstk)
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if symbolp(hd).is_none() {
            xa_ta_rw_expr_list(expr, submap, sdmap, tamap, tlim, kstk)
        } else {
            let hn = string_downcase(hd.to_string());
            if ((hn == "quote") || (hn == "__xa_vec_lit") || (hn == "quasiquote")) {
                xa_ta_rw_expr_cont(expr, submap, sdmap, tamap, tlim, kstk)
            } else if ((hn == "let") ||
                (hn == "let*") ||
                ((hn == "par-let") && pairp(args) && al_truthy(&(xa_mod_bnds_pair_list_p(head(args)))))) {
                let bnds = head(args);
                let body = tail(args);
                if bnds.is_none() {
                    xa_ta_rw_expr_list(body, submap, sdmap, tamap, tlim, cons(vec![1, vec![hd, None]], kstk))
                } else {
                    let b0 = head(bnds);
                    let nlhs = xa_ta_rw_bnd_lhs(b0, submap, sdmap, tamap, tlim);
                    xa_ta_rw_expr_eval(nth(1, b0), submap, sdmap, tamap, tlim, cons(vec![2, hd, None, tail(bnds), body, nlhs], kstk))
                }
            } else if (hn == "lambda") {
                if pairp(args) {
                    let lh = xa_parse_lambda_hdr(args);
                    let nps = xa_ta_rw_params(nth(0, lh), submap, sdmap, tamap, tlim, None);
                    let pfx = if al_truthy(&(nth(2, lh))) {
                        vec![hd, nps, sym("->"), xa_ta_rw_type(nth(3, lh), submap, sdmap, tamap, tlim)]
                    } else {
                        vec![hd, nps]
                    };
                    xa_ta_rw_expr_list(nth(4, lh), submap, sdmap, tamap, tlim, cons(vec![1, pfx], kstk))
                } else {
                    xa_ta_rw_expr_cont(expr, submap, sdmap, tamap, tlim, kstk)
                }
            } else if (al_truthy(&(xa_str_in(hn, "if-some", "when-some"))) && pairp(args)) {
                xa_ta_rw_expr_list(tail(args), submap, sdmap, tamap, tlim, cons(vec![1, vec![hd, xa_ta_rw_some_spec(head(args), submap, sdmap, tamap, tlim)]], kstk))
            } else if (al_truthy(&(xa_str_in(hn, "if-match", "when-match"))) && pairp(args)) {
                xa_ta_rw_expr_list(tail(args), submap, sdmap, tamap, tlim, cons(vec![1, vec![hd, xa_ta_rw_pat(head(args), submap, sdmap, tamap, tlim)]], kstk))
            } else if ((hn == "mv-let") || (hn == "bind")) {
                if pairp(args) {
                    let nps = xa_ta_rw_params(head(args), submap, sdmap, tamap, tlim, None);
                    xa_ta_rw_expr_list(tail(args), submap, sdmap, tamap, tlim, cons(vec![1, vec![hd, nps]], kstk))
                } else {
                    xa_ta_rw_expr_cont(expr, submap, sdmap, tamap, tlim, kstk)
                }
            } else if (hn == "__xa_setq") {
                if pairp(args) {
                    xa_ta_rw_expr_list(tail(args), submap, sdmap, tamap, tlim, cons(vec![1, vec![hd, head(args)]], kstk))
                } else {
                    xa_ta_rw_expr_cont(expr, submap, sdmap, tamap, tlim, kstk)
                }
            } else if (hn == "cond") {
                if args.is_none() {
                    xa_ta_rw_expr_cont(expr, submap, sdmap, tamap, tlim, kstk)
                } else {
                    xa_ta_rw_expr_list(head(args), submap, sdmap, tamap, tlim, cons(vec![3, None, tail(args)], cons(vec![1, vec![hd]], kstk)))
                }
            } else if ((hn == "case") || (hn == "match")) {
                if pairp(args) {
                    xa_ta_rw_expr_eval(head(args), submap, sdmap, tamap, tlim, cons(vec![6, hd, tail(args)], kstk))
                } else {
                    xa_ta_rw_expr_cont(expr, submap, sdmap, tamap, tlim, kstk)
                }
            } else if (hn == "recv-match") {
                xa_ta_rw_expr_clauses(args, true, submap, sdmap, tamap, tlim, cons(vec![1, vec![hd]], kstk))
            } else {
                xa_ta_rw_expr_list(args, submap, sdmap, tamap, tlim, cons(vec![1, vec![hd]], kstk))
            }
        }
    }
}

/// Continuation machine for `xa-ta-rw-expr-eval` reconstructing rewritten expression trees.
pub fn xa_ta_rw_expr_cont(val: Val, submap: Val, sdmap: Val, tamap: Val, tlim: Val, kstk: Val) -> Val {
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
                xa_ta_rw_expr_cont(reverse(ndone), submap, sdmap, tamap, tlim, rem)
            } else {
                xa_ta_rw_expr_eval(head(todo), submap, sdmap, tamap, tlim, cons(vec![0, ndone, tail(todo)], rem))
            }
        } else if (kind == 1) {
            xa_ta_rw_expr_cont(xa_append_fast(nth(1, fr), val), submap, sdmap, tamap, tlim, rem)
        } else if (kind == 2) {
            let hd = nth(1, fr);
            let ndone = cons(vec![nth(5, fr), val], nth(2, fr));
            let btodo = nth(3, fr);
            let body = nth(4, fr);
            if btodo.is_none() {
                xa_ta_rw_expr_list(body, submap, sdmap, tamap, tlim, cons(vec![1, vec![hd, reverse(ndone)]], rem))
            } else {
                let bn = head(btodo);
                let nlhs = xa_ta_rw_bnd_lhs(bn, submap, sdmap, tamap, tlim);
                xa_ta_rw_expr_eval(nth(1, bn), submap, sdmap, tamap, tlim, cons(vec![2, hd, ndone, tail(btodo), body, nlhs], rem))
            }
        } else if (kind == 3) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_ta_rw_expr_cont(reverse(ndone), submap, sdmap, tamap, tlim, rem)
            } else {
                xa_ta_rw_expr_list(head(todo), submap, sdmap, tamap, tlim, cons(vec![3, ndone, tail(todo)], rem))
            }
        } else if (kind == 4) {
            let ndone = cons(cons(nth(3, fr), val), nth(1, fr));
            let todo = nth(2, fr);
            let isrecv = nth(4, fr);
            if todo.is_none() {
                xa_ta_rw_expr_cont(reverse(ndone), submap, sdmap, tamap, tlim, rem)
            } else {
                let nxt = head(todo);
                if (al_truthy(&(isrecv)) &&
                    pairp(head(nxt)) &&
                    symbolp(head(head(nxt))) &&
                    (string_downcase(head(head(nxt)).to_string()) == ":after") &&
                    pairp(tail(head(nxt)))) {
                    xa_ta_rw_expr_eval(nth(1, head(nxt)), submap, sdmap, tamap, tlim, cons(vec![5, ndone, tail(todo), tail(nxt), isrecv], rem))
                } else {
                    xa_ta_rw_expr_list(tail(nxt), submap, sdmap, tamap, tlim, cons(vec![4, ndone, tail(todo), xa_ta_rw_pat(head(nxt), submap, sdmap, tamap, tlim), isrecv], rem))
                }
            }
        } else if (kind == 5) {
            xa_ta_rw_expr_list(nth(3, fr), submap, sdmap, tamap, tlim, cons(vec![4, nth(1, fr), nth(2, fr), vec![sym(":after"), val], nth(4, fr)], rem))
        } else {
            xa_ta_rw_expr_clauses(nth(2, fr), None, submap, sdmap, tamap, tlim, cons(vec![1, vec![nth(1, fr), val]], rem))
        }
    }
}

/// Expands type aliases across a function's formal parameter types and any inline refinement predicates; any other
/// shape (extra elements, a dotted entry, a bare-symbol or dotted list tail) is kept verbatim for the later checks.
pub fn xa_ta_rw_params(ps: Val, submap: Val, sdmap: Val, tamap: Val, tlim: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else if (!pairp(ps)) {
        xa_rev_prepend(acc, ps)
    } else {
        let p = head(ps);
        if (pairp(p) && pairp(tail(p))) {
            let nt = xa_ta_rw_type(nth(1, p), submap, sdmap, tamap, tlim);
            let tl = tail(tail(p));
            xa_ta_rw_params(tail(ps), submap, sdmap, tamap, tlim, cons(
                if pairp(tl) {
                    cons(
                        head(p),
                        cons(nt, cons(xa_ta_rw_expr_eval(head(tl), submap, sdmap, tamap, tlim, None), tail(tl)))
                    )
                } else {
                    cons(head(p), cons(nt, tl))
                },
                acc
            ))
        } else {
            xa_ta_rw_params(tail(ps), submap, sdmap, tamap, tlim, cons(p, acc))
        }
    }
}

/// Expands type aliases in a `->` return annotation, separating `(Type (pred result ...))` refinements from parameterized types.
/// A quoted datum is a singleton type, never a predicate (`xa-split-ret-refinement-tp`), so `(Port 'foo)` stays the type
/// application the alias arity check rejects instead of expanding to `(i64 'foo)`.
pub fn xa_ta_rw_ret(rawret: Val, submap: Val, sdmap: Val, tamap: Val, tlim: Val) -> Val {
    if (pairp(rawret) &&
        al_truthy(&(xa_proper_list_p(rawret))) &&
        pairp(tail(rawret)) &&
        tail(tail(rawret)).is_none() &&
        pairp(nth(1, rawret)) &&
        (xa_sym_type_quote_p(nth(1, rawret))).is_none()) {
        let t0 = head(rawret);
        let p0 = nth(1, rawret);
        let res_is_tp = ((!submap.is_none()) && (!((xa_sb_has_p("result", submap)).is_none())));
        let ment_res = (if res_is_tp.is_none() { xa_ret_mentions_result_p(p0) } else { None });
        if symbolp(t0) {
            let ts = string_downcase(t0.to_string());
            if (al_truthy(&(xa_xif_lenvec_ret_p(rawret))) ||
                (ts == "values") ||
                (ts == "fn") ||
                (ts == "struct") ||
                (ts == "?") ||
                (ts == "tuple")) {
                xa_ta_rw_type(rawret, submap, sdmap, tamap, tlim)
            } else if (!((xa_avl_get(ts, tamap)).is_none())) {
                let ar = nth(0, tail(xa_avl_get(ts, tamap)));
                if ((ar == 1) && ment_res.is_none()) {
                    xa_ta_rw_type(rawret, submap, sdmap, tamap, tlim)
                } else {
                    vec![
                        xa_ta_rw_type(t0, submap, sdmap, tamap, tlim),
                        xa_ta_rw_expr_eval(p0, submap, sdmap, tamap, tlim, None)
                    ]
                }
            } else if (!((xa_avl_get(ts, sdmap)).is_none())) {
                let ar = tail(xa_avl_get(ts, sdmap));
                if ((ar == 1) && ment_res.is_none()) {
                    xa_ta_rw_type(rawret, submap, sdmap, tamap, tlim)
                } else {
                    vec![
                        xa_ta_rw_type(t0, submap, sdmap, tamap, tlim),
                        xa_ta_rw_expr_eval(p0, submap, sdmap, tamap, tlim, None)
                    ]
                }
            } else if ((ts == "list") ||
                (ts == "vec") ||
                (ts == "pvec") ||
                (ts == "!vec") ||
                (ts == "future") ||
                (ts == "pid")) {
                if (al_truthy(&(ment_res)) ||
                    al_truthy(&(xa_ret_pred_head_ctx_p(p0, vec![sym("ta"), sdmap, tamap])))) {
                    vec![
                        xa_ta_rw_type(t0, submap, sdmap, tamap, tlim),
                        xa_ta_rw_expr_eval(p0, submap, sdmap, tamap, tlim, None)
                    ]
                } else {
                    xa_ta_rw_type(rawret, submap, sdmap, tamap, tlim)
                }
            } else {
                vec![
                    xa_ta_rw_type(t0, submap, sdmap, tamap, tlim),
                    xa_ta_rw_expr_eval(p0, submap, sdmap, tamap, tlim, None)
                ]
            }
        } else {
            vec![
                xa_ta_rw_type(t0, submap, sdmap, tamap, tlim),
                xa_ta_rw_expr_eval(p0, submap, sdmap, tamap, tlim, None)
            ]
        }
    } else {
        xa_ta_rw_type(rawret, submap, sdmap, tamap, tlim)
    }
}

/// Expands type aliases across `struct`/`defstruct` or ADT variant field type annotations and, as `xa-ta-rw-params` does
/// for a parameter, inside a `(field T pred)` invariant, whose nested `(lambda ((a Pos)) ...)` otherwise reached the
/// generated constructor and accessor contracts with `Pos` unexpanded ("got struct:pos" under `--check-contracts`).
/// Extra spec elements and an improper tail stay verbatim so `xa-mac-validate-fields` still rejects them after this pass.
pub fn xa_ta_rw_struct_fields(fields: Val, submap: Val, sdmap: Val, tamap: Val, tlim: Val, acc: Val) -> Val {
    if fields.is_none() {
        reverse(acc)
    } else if (!pairp(fields)) {
        xa_rev_prepend(acc, fields)
    } else {
        let sp = head(fields);
        if (pairp(sp) && pairp(tail(sp))) {
            let nt = xa_ta_rw_type(nth(1, sp), submap, sdmap, tamap, tlim);
            let tl = tail(tail(sp));
            xa_ta_rw_struct_fields(tail(fields), submap, sdmap, tamap, tlim, cons(
                if pairp(tl) {
                    cons(
                        head(sp),
                        cons(nt, cons(xa_ta_rw_expr_eval(head(tl), submap, sdmap, tamap, tlim, None), tail(tl)))
                    )
                } else {
                    cons(head(sp), cons(nt, tl))
                },
                acc
            ))
        } else {
            xa_ta_rw_struct_fields(tail(fields), submap, sdmap, tamap, tlim, cons(sp, acc))
        }
    }
}

/// Expands type aliases across all variant field lists of a `data` declaration, auto-promoting bare 0-arity
/// declared/alias/builtin/type-param fields first (an improper variant or field tail is kept verbatim).
pub fn xa_ta_rw_data_vars(vars: Val, declstbl: Val, tpset: Val, submap: Val, sdmap: Val, tamap: Val, tlim: Val, acc: Val) -> Val {
    if vars.is_none() {
        reverse(acc)
    } else if (!pairp(vars)) {
        xa_rev_prepend(acc, vars)
    } else {
        let v = head(vars);
        if pairp(v) {
            let fspecs = xa_mac_rewrite_fields_type_promote(tail(v), declstbl, tpset, None);
            xa_ta_rw_data_vars(tail(vars), declstbl, tpset, submap, sdmap, tamap, tlim, cons(cons(head(v), xa_ta_rw_struct_fields(fspecs, submap, sdmap, tamap, tlim, None)), acc))
        } else {
            xa_ta_rw_data_vars(tail(vars), declstbl, tpset, submap, sdmap, tamap, tlim, cons(v, acc))
        }
    }
}

/// Populates a temporary `__typ_decl:` lookup table from struct/data/alias maps for single-field struct parsing.
pub fn xa_ta_put_decls(ks: Val, src: Val, ista: Val, stbl: Val) -> Val {
    if ks.is_none() {
        stbl
    } else if (head(ks) == " ?nts") {
        xa_ta_put_decls(tail(ks), src, ista, stbl)
    } else {
        let k = head(ks);
        let v = tail(xa_avl_get(k, src));
        let ar = (if al_truthy(&(ista)) { nth(0, v) } else { v });
        xa_ta_put_decls(tail(ks), src, ista, xa_avl_put(concat("__typ_decl:", k), vec![true, ar, None], stbl))
    }
}

/// Top-level type-alias expansion driver: strips `(type ...)` forms and expands aliases in all type positions.
pub fn xa_ta_rw_top_loop(forms: Val, sdmap: Val, declstbl: Val, tamap: Val, tlim: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "type") {
                xa_ta_rw_top_loop(tail(forms), sdmap, declstbl, tamap, tlim, acc)
            } else if ((hn == "export") ||
                (hn == "extern-c") ||
                (hn == "export-c") ||
                (hn == "__xa_mod_priv_meta") ||
                (hn == "__xa_struct_meta") ||
                (hn == "__xa_data_meta") ||
                (hn == "__xa_type_meta") ||
                (hn == "__xa_newtype_meta")) {
                xa_ta_rw_top_loop(tail(forms), sdmap, declstbl, tamap, tlim, cons(f, acc))
            } else if (hn == "__xa_mod_top") {
                let ni = xa_ta_rw_expr_eval(nth(2, f), None, sdmap, tamap, tlim, None);
                xa_ta_rw_top_loop(tail(forms), sdmap, declstbl, tamap, tlim, cons(vec![sym("__xa_mod_top"), nth(1, f), ni], acc))
            } else if ((hn == "struct") || (hn == "defstruct")) {
                let hdr = nth(1, f);
                let hinfo = xa_parse_type_hdr(hdr, "Struct error");
                let tps = nth(2, hinfo);
                let tpset = xa_str_list_to_avl(tps, None);
                let sub0 = xa_ta_tpset_submap(tps, None);
                let fields0 = xa_mac_struct_fields_in_with(f, declstbl, tpset);
                let fields = xa_mac_rewrite_fields_type_promote(fields0, declstbl, tpset, None);
                let nfields = xa_ta_rw_struct_fields(fields, sub0, sdmap, tamap, tlim, None);
                xa_ta_rw_top_loop(tail(forms), sdmap, declstbl, tamap, tlim, cons(cons(head(f), cons(hdr, nfields)), acc))
            } else if (hn == "data") {
                let hdr = nth(1, f);
                let hinfo = xa_parse_type_hdr(hdr, "Data error");
                let tps = nth(2, hinfo);
                let tpset = xa_str_list_to_avl(tps, None);
                let sub0 = xa_ta_tpset_submap(tps, None);
                let nvs = xa_ta_rw_data_vars(tail(tail(f)), declstbl, tpset, sub0, sdmap, tamap, tlim, None);
                xa_ta_rw_top_loop(tail(forms), sdmap, declstbl, tamap, tlim, cons(cons(head(f), cons(hdr, nvs)), acc))
            } else if ((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) {
                let hdr = nth(1, f);
                let tps = (if pairp(hdr) { nth(2, xa_parse_fn_hdr(hdr, "Function error")) } else { None });
                let sub0 = xa_ta_tpset_submap(tps, None);
                let nps = xa_ta_rw_params(nth(2, f), sub0, sdmap, tamap, tlim, None);
                let sig = xa_split_defun_sig(tail(tail(tail(f))));
                let hasret = nth(0, sig);
                let nret = (if al_truthy(&(hasret)) { xa_ta_rw_ret(nth(1, sig), sub0, sdmap, tamap, tlim) } else { None });
                let hascap = nth(2, sig);
                let rawcap = nth(3, sig);
                let body = nth(4, sig);
                let nbody = if al_truthy(&(xa_rw_need_loop(0, body, None, 1))) {
                    xa_ta_rw_expr_list(body, sub0, sdmap, tamap, tlim, None)
                } else {
                    body
                };
                let withcap = (if al_truthy(&(hascap)) { cons(rawcap, nbody) } else { nbody });
                let nrest = (if al_truthy(&(hasret)) { cons(sym("->"), cons(nret, withcap)) } else { withcap });
                xa_ta_rw_top_loop(tail(forms), sdmap, declstbl, tamap, tlim, cons(cons(head(f), cons(hdr, cons(nps, nrest))), acc))
            } else {
                xa_ta_rw_top_loop(tail(forms), sdmap, declstbl, tamap, tlim, cons(xa_ta_rw_expr_eval(f, None, sdmap, tamap, tlim, None), acc))
            }
        } else {
            xa_ta_rw_top_loop(tail(forms), sdmap, declstbl, tamap, tlim, cons(f, acc))
        }
    }
}

/// Expands all local and XIF-seeded type aliases across `forms` before struct/data collection and macro expansion.
pub fn xa_expand_type_aliases_if(forms: Val, ifm: Val) -> Val {
    xa_expand_type_aliases_lim(forms, ifm, 0)
}

/// Alias expansion under the size/work budgets selected by `nodelim` (> 0 in the Tier-1 sandbox, 0 for trusted builds),
/// after refinement desugaring has turned every refined alias into a plain alias plus inline refinements.
pub fn xa_expand_type_aliases_lim(forms: Val, ifm: Val, nodelim: Val) -> Val {
    xa_ta_expand_lim_d(xa_ref_desugar_if(forms, ifm), ifm, nodelim)
}

/// Desugared worker of `xa-expand-type-aliases-lim`: collects, validates and expands the unit's plain aliases.
pub fn xa_ta_expand_lim_d(forms: Val, ifm: Val, nodelim: Val) -> Val {
    if (xa_ta_has_alias_p(forms, ifm)).is_none() {
        forms
    } else {
        let sdmap = xa_ta_collect_sd_loop(ifm, xa_ta_collect_sd_loop(forms, None));
        let ta0 = xa_ta_seed_metas(ifm, sdmap, None);
        let col = xa_ta_collect_aliases(forms, sdmap, ta0, None);
        let tamap = head(col);
        let order = tail(col);
        let tlim = xa_ta_type_lim(nodelim);
        let dst0 = xa_ta_put_decls(xa_avl_keys_stk(vec![sdmap], None), sdmap, None, None);
        let dst1 = xa_ta_put_decls(xa_avl_keys_stk(vec![tamap], None), tamap, true, dst0);
        let tmetas = xa_ta_validate_all(order, sdmap, dst0, tamap, true, tlim, xa_ta_total_lim(nodelim), None);
        xa_append_fast(tmetas, xa_ta_rw_top_loop(forms, sdmap, dst1, tamap, tlim, None))
    }
}

/// Fails closed when a type alias seeded from ANOTHER compilation unit carries the legacy bare `t` refinement
/// marker in slot 5 of its `__xa_type_meta` record (an interface that names a refined alias without serializing
/// its predicate). A `(refine ...)` / `(ctr ...)` mark carries the predicate itself; the refinement pass seeded with
/// the same metas (`xa-ref-desugar-if`) has validated it and lowered every use, so expansion proceeds.
pub fn xa_ta_chk_foreign_refined(low: Val, ent: Val) -> Val {
    if (pairp(ent) &&
        (xa_list_len(ent) == 4) &&
        (!((nth(3, ent)).is_none())) &&
        (xa_ref_mark_shape_p(nth(3, ent))).is_none()) {
        panic!("{}", concat("Type error: refined type alias ", concat(low, " is declared in another compilation unit; its refinement predicate does not cross a unit boundary")));
    } else {
        true
    }
}

/// Appends to each `__xa_type_meta` whose alias name has a refinement mark in `names` (`xa-ref-export-marks`) that
/// mark as slot 5, so a sibling unit importing the alias keeps its predicate instead of reading the bare base type.
pub fn xa_ta_mark_refined_metas(metas: Val, names: Val, acc: Val) -> Val {
    if metas.is_none() {
        reverse(acc)
    } else {
        let m = head(metas);
        xa_ta_mark_refined_metas(tail(metas), names, cons(
            if (pairp(m) &&
                    al_truthy(&(xa_proper_list_p(m))) &&
                    (xa_list_len(m) == 5) &&
                    stringp(nth(1, m)) &&
                    (!((xa_sb_get_val(string_downcase(nth(1, m)), names)).is_none()))) {
                xa_append_fast(m, vec![xa_sb_get_val(string_downcase(nth(1, m)), names)])
            } else {
                m
            },
            acc
        ))
    }
}

/// The unit's own `(type ...)` aliases as validated `__xa_type_meta` records (expanded through sibling metas `ifm`),
/// or nil, without rewriting the forms: sibling signature stubs that name a caller-defined alias expand with them.
pub fn xa_ta_own_metas(forms0: Val, ifm: Val) -> Val {
    if (xa_ta_has_alias_p(forms0, None)).is_none() {
        None
    } else {
        xa_ta_mark_refined_metas(xa_ta_own_metas_d(xa_ref_desugar_if(forms0, ifm), ifm), xa_ref_export_marks(forms0, ifm), None)
    }
}

/// Desugared worker of `xa-ta-own-metas`.
pub fn xa_ta_own_metas_d(forms: Val, ifm: Val) -> Val {
    if (xa_ta_has_alias_p(forms, None)).is_none() {
        None
    } else {
        let sdmap = xa_ta_collect_sd_loop(ifm, xa_ta_collect_sd_loop(forms, None));
        let col = xa_ta_collect_aliases(forms, sdmap, xa_ta_seed_metas(ifm, sdmap, None), None);
        let tamap = head(col);
        let dst0 = xa_ta_put_decls(xa_avl_keys_stk(vec![sdmap], None), sdmap, None, None);
        xa_ta_validate_all(tail(col), sdmap, dst0, tamap, None, xa_ta_type_lim(0), xa_ta_total_lim(0), None)
    }
}

/// `xa-ta-xif-expand-if` seeded with sibling XIF metas `ifm` (interface phase 2): foreign aliases and struct/data names
/// take part in expansion and single-field struct parsing, while only the unit's own aliases are returned as metas,
/// each refined one carrying its serialized refinement mark.
pub fn xa_ta_xif_expand_if(forms0: Val, ifm: Val) -> Val {
    let r = xa_ta_xif_expand_d(xa_ref_desugar_if(forms0, ifm), ifm);
    cons(head(r), xa_ta_mark_refined_metas(tail(r), xa_ref_export_marks(forms0, ifm), None))
}

/// Desugared worker of `xa-ta-xif-expand-if`.
pub fn xa_ta_xif_expand_d(forms: Val, ifm: Val) -> Val {
    if (xa_ta_has_alias_p(forms, ifm)).is_none() {
        cons(forms, None)
    } else {
        let sdmap = xa_ta_collect_sd_loop(ifm, xa_ta_collect_sd_loop(forms, None));
        let col = xa_ta_collect_aliases(forms, sdmap, xa_ta_seed_metas(ifm, sdmap, None), None);
        let tamap = head(col);
        let order = tail(col);
        let tlim = xa_ta_type_lim(0);
        let dst0 = xa_ta_put_decls(xa_avl_keys_stk(vec![sdmap], None), sdmap, None, None);
        let dst1 = xa_ta_put_decls(xa_avl_keys_stk(vec![tamap], None), tamap, true, dst0);
        let tmetas = xa_ta_validate_all(order, sdmap, dst0, tamap, None, tlim, xa_ta_total_lim(0), None);
        cons(xa_ta_rw_top_loop(forms, sdmap, dst1, tamap, tlim, None), tmetas)
    }
}

/// Collects structs/ADTs, expands all top-level sugar/match/struct forms under an optional node budget, and
/// enforces privacy.
pub fn xa_expand_macros_body(forms00: Val, nodelim: Val) -> Val {
    xa_expand_macros_post_b(xa_expand_macros_pre_b(forms00, nodelim), nodelim)
}

/// Whole-program expansion up to (not including) trait Pass B: `(res0 pa stbl)`, with `pa` the Pass A result
/// `(forms . ctx)` or nil when the program uses no trait syntax. The Wave-T14 template planner reads `res0`, the one
/// point where every constrained generic is still a template written in fully expanded, module-qualified code.
pub fn xa_expand_macros_pre_b(forms00: Val, nodelim: Val) -> Val {
    let forms0 = xa_ref_desugar(forms00);
    let _pre = xa_mod_chk_privs_pre(forms0);
    let need = xa_tr_needs_p(forms0);
    let pa = (if al_truthy(&(need)) { xa_tr_pass_a(forms0, xa_trat_refined_seed(forms00)) } else { None });
    let forms = xa_expand_type_aliases_lim((if al_truthy(&(need)) { head(pa) } else { forms0 }), None, nodelim);
    let stbl0 = xa_trat_mac_assoc_map(pa, xa_mac_collect_structs(forms, None));
    let stbl = (if (nodelim > 0) { xa_avl_put("__sbx_nodelim", nodelim, stbl0) } else { stbl0 });
    let res0 = {
        let rf = xa_nt_rw_forms(forms, stbl0);
        xa_mac_expand_top_loop(rf, stbl, cons(1, cons(sym("lazy"), rf)), None)
    };
    vec![res0, pa, stbl]
}

/// Finishes a `xa-expand-macros-pre-b` result: Pass B, the sandbox node-budget check and privacy enforcement.
pub fn xa_expand_macros_post_b(pre: Val, nodelim: Val) -> Val {
    let res0 = nth(0, pre);
    let pa = nth(1, pre);
    let res = (if pa.is_none() { res0 } else { xa_tr_pass_b(res0, tail(pa)) });
    let _chk = (if (nodelim > 0) { xa_mac_sbx_chk(res, nth(2, pre)) } else { true });
    xa_mod_enforce_privs_opts(res, None)
}

/// Bounded macro-expansion entry point that skips the pass only when `xa-mac-top-needs-p` finds no expandable forms
/// and `xa-tr-needs-p` finds neither trait syntax nor a binder taking the reserved `__xat_` namespace: a unit of
/// plain `defun` / `defun-local` / `extern-c` forms still reaches Pass A's reserved-name check, so it can never
/// define an impl helper or specialization name another unit links against.
pub fn xa_expand_macros_lim(forms: Val, nodelim: Val) -> Val {
    if (xa_mac_top_needs_p(forms).is_none() && xa_tr_needs_p(forms).is_none()) {
        forms
    } else {
        xa_expand_macros_body(forms, nodelim)
    }
}

/// Unbounded macro-expansion entry point used by whole-program AOT and JIT compilation.
pub fn xa_expand_macros(forms: Val) -> Val {
    xa_expand_macros_lim(forms, 0)
}

/// Returns the module's AIR quote-label table (metadata slot 22): `vec` data label -> list of `(payload . quote-id)`.
pub fn xa_cmod_xcmqlbls(item: Val) -> Val {
    al_at(tail(tail(tail(item))), 22)
}

/// Returns the `-g` debug-info request (nil, or t when the ELF finisher must hand back its layout for DWARF).
pub fn xa_cmod_xcmdbg(item: Val) -> Val {
    al_at(tail(tail(tail(item))), 23)
}

/// Finds the quote id recorded for the data entry whose payload object is `payload` (identity, not contents).
pub fn xa_cmod_qlbl_find(ents: Val, payload: Val) -> Val {
    if ents.is_none() {
        None
    } else if al_eq(head(head(ents)), payload) {
        tail(head(ents))
    } else {
        xa_cmod_qlbl_find(tail(ents), payload)
    }
}

/// Quote id already registered for `vec` data label `lbl` with this payload, or nil; matching the payload object too
/// keeps two data namespaces that reuse one label name inside a module apart.
pub fn xa_cmod_quote_lbl_get(lbl: Val, payload: Val, mod_: Val) -> Val {
    let tbl = xa_cmod_xcmqlbls(mod_);
    if tbl.is_none() {
        None
    } else {
        xa_cmod_qlbl_find(xa_sb_get_val(lbl.to_string(), tbl), payload)
    }
}

/// Registers normalized datum `qval` of `vec` data label `lbl` once per module, returning `(quote-id . mod)`: inlined
/// copies, the out-of-line copy and other functions' references to the label share one `xq_` object, so `eq` holds.
pub fn xa_cmod_add_quote_lbl(lbl: Val, payload: Val, qval: Val, mod_: Val) -> Val {
    let hit = xa_cmod_quote_lbl_get(lbl, payload, mod_);
    if (!hit.is_none()) {
        cons(hit, mod_)
    } else {
        let key = lbl.to_string();
        let pr = xa_cmod_add_quote(qval, mod_);
        let mod2 = tail(pr);
        let v = tail(tail(tail(mod2)));
        let tbl = al_at(v, 22);
        cons(
            head(pr),
            xa_cmod_with_v(
                mod2,
                map_put(v, 22, xa_sb_put(key, cons(cons(payload, head(pr)), xa_sb_get_val(key, tbl)), tbl))
            )
        )
    }
}

/// Pre-registers the quote of one `vec` or finite `f64` data entry so inlined and parallel references share one object.
pub fn xa_cmod_prereg_quote(lbl: Val, kind: Val, payload: Val, mod_: Val) -> Val {
    if (((kind == "vec") ||
            ((kind == "f64") &&
                f64p(payload) &&
                xa_be_x64_float_special_bits(f64_to_str(payload)).is_none())) &&
        (xa_cmod_quote_lbl_get(lbl, payload, mod_)).is_none()) {
        tail(xa_cmod_add_quote_lbl(lbl, payload, xa_be_x64_norm_qval(payload), mod_))
    } else {
        mod_
    }
}

/// `xa-cmod-prereg-quote` for one AIR module data item `(label kind payload)`, run on the parent module before
/// parallel codegen workers fork so every worker resolves the label to the parent's single quote.
pub fn xa_cmod_prereg_quote_item(it: Val, mod_: Val) -> Val {
    xa_cmod_prereg_quote(nth(0, it), (nth(1, it)).to_string(), nth(2, it), mod_)
}

/// Pre-registers the `vec` entries among labels `ks` of `data-map` (label -> `(kind payload)`) in list order.
pub fn xa_cmod_prereg_quote_keys(ks: Val, data_map: Val, mod_: Val) -> Val {
    if ks.is_none() {
        mod_
    } else {
        let e = data_map.get(head(ks));
        xa_cmod_prereg_quote_keys(tail(ks), data_map, if pairp(e) {
            xa_cmod_prereg_quote(head(ks), (nth(0, e)).to_string(), nth(1, e), mod_)
        } else {
            mod_
        })
    }
}

/// Data-map form of `xa-cmod-prereg-quote-item` (canonical `map-keys` order) for parallel codegen paths whose caller
/// holds no module data list.
pub fn xa_cmod_prereg_quote_dm(data_map: Val, mod_: Val) -> Val {
    if data_map.is_none() {
        mod_
    } else {
        xa_cmod_prereg_quote_keys(map_keys(data_map), data_map, mod_)
    }
}

