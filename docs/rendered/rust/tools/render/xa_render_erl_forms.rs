// [Alien pure view (rust) | 51 fns, 0 structs | 0 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits
fn al_f64_trunc(x: f64) -> f64 { f64::trunc(x) }

/// Render termination `(decreases ...)` measures as indented `% decreases:` comments inside Erlang function bodies.
pub fn xar_erl_render_decreases(decs: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if decs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let (es, _u) = xar_erl_expr(head(decs), env, stbl, None, 0);
        xar_erl_render_decreases(tail(decs), env, stbl, cons(concat("    % decreases: ", xar_sanitize_comment(es, None), "\n"), acc))
    }
}

/// Format parameter type annotations into a comma-separated Erlang `-spec` argument list, defaulting untyped slots to `any()`.
pub fn xar_erl_fmt_spec_params(ptypes: Val, acc: Val) -> Val {
    if ptypes.is_none() {
        string_join(reverse(acc), ", ")
    } else {
        xar_erl_fmt_spec_params(tail(ptypes), cons((if head(ptypes).is_none() { "any()" } else { head(ptypes) }), acc))
    }
}

/// Check whether at least one parameter carries a type annotation so `-spec` comments are emitted only when typed.
pub fn xar_erl_has_any_type_p(ptypes: Val) -> Val {
    if ptypes.is_none() {
        None
    } else if (!head(ptypes).is_none()) {
        true
    } else {
        xar_erl_has_any_type_p(tail(ptypes))
    }
}

/// Render a `def`/`defun`/`def-`/`defmacro` as an Erlang function clause with docblocks, `-spec` comments, contracts, and `Result` postcondition checks.
pub fn xar_erl_render_defun(form: Val, is_local: Val, is_macro: Val, env0: Val, stbl: Val, doc: Val, annotate: Val) -> Val {
    let (_fn_sym, raw_fn, tparams0) = xar_split_fn_hdr(head(tail(form)));
    let (tparams_all, evars) = xar_partition_tparams(tparams0);
    let lenvs = xar_t12_len_tparams(form, tparams_all);
    let tparams = xar_t12_strip_len_tps(tparams_all, lenvs, None);
    let raw_ps = head(tail(tail(form)));
    let params = xar_append_fast(
        xar_t15_erl_where_params(head(tail(form))),
        (if al_truthy(&(xar_proper_list_p(raw_ps))) { raw_ps } else { None })
    );
    let rest = tail(tail(tail(form)));
    let kw = xar_erl_env_kw(env0);
    let cm = xar_erl_env_curmod(env0);
    let fn_name = xar_erl_flat_fn_name(raw_fn, cm, kw, stbl);
    let mod_ctx = xar_env_to_mod_ctx(xar_env_with_mod(xar_env_empty("py"), cm, xar_erl_env_aliases(env0), xar_erl_env_unqual(env0)));
    let tpset = xar_t12_tpset_with_lens(
        (if tparams.is_none() { None } else { xar_tparam_strs_to_set(tparams, HashMap::new()) }),
        lenvs
    );
    let evset = (if evars.is_none() { None } else { xar_tparam_strs_to_set(evars, HashMap::new()) });
    let stbl_tp = xar_stbl_with_evset(xar_stbl_with_tpset(stbl, tpset), evset);
    let ann = (if al_truthy(&(annotate)) { xar_erl_annotate_line(form) } else { "" });
    let (has_ret, raw_ret, has_cap, cap_spec, reqs0, ens0, decs, body) = xar_split_defun_parts_ev(rest, evset);
    let (ret_ty_expr, has_rpred, rpred) = if al_truthy(&(has_ret)) {
    xar_split_ret_refinement_tp(raw_ret, stbl_tp, tpset, mod_ctx)
} else {
    (None, None, None)
};
    let fn_env0 = xar_erl_env_make(
        HashMap::new(),
        HashMap::new(),
        kw,
        cm,
        xar_erl_env_aliases(env0),
        xar_erl_env_unqual(env0),
        xar_erl_env_funs(env0),
        xar_erl_env_vars(env0)
    );
    let (pnames, ptypes, param_reqs, uniq_ps, env1) = xar_erl_bind_params_ex(params, is_macro, fn_env0, stbl_tp, None, None, None, None);
    let reqs = xar_append_fast(param_reqs, reqs0);
    let ens = (if al_truthy(&(has_rpred)) { cons(rpred, ens0) } else { ens0 });
    let ret_ty = if al_truthy(&(has_ret)) {
        xar_erl_render_type(ret_ty_expr, env1, stbl_tp, tpset)
    } else {
        None
    };
    let uniq_all = if (al_truthy(&(has_ret)) && al_truthy(&(xar_ty_is_unique_p(ret_ty_expr)))) {
        xar_append_fast(uniq_ps, vec![concat("-> ", ret_ty_expr.to_string())])
    } else {
        uniq_ps
    };
    let spec_cmt = if (al_truthy(&(has_ret)) || al_truthy(&(xar_erl_has_any_type_p(ptypes)))) {
        concat("% -spec ", fn_name, "(", xar_erl_fmt_spec_params(ptypes, None), ") -> ", (if al_truthy(&(has_ret)) { ret_ty } else { "any()" }), ".\n")
    } else {
        ""
    };
    let bounds = xar_tparam_bounds(tparams, xar_hdr_constraints(head(tail(form))), None);
    let benv = vec![HashMap::new(), HashMap::new(), kw, cm, xar_erl_env_aliases(env0), xar_erl_env_unqual(env0)];
    let req_cmt = concat(if al_truthy(&(xar_any_bounds_p(bounds))) {
        concat("% requires: ", xar_sanitize_comment(
            xar_bounds_note_in(xar_pascal_tparams(tparams, kw, None), bounds, benv, stbl, kw, "py", None),
            None
        ), "\n")
    } else {
        ""
    }, xar_t15_erl_where_comment(head(tail(form)), env1, stbl_tp));
    let loc_cmt = (if al_truthy(&(is_macro)) { "% @macro\n" } else { (if al_truthy(&(is_local)) { "% local\n" } else { "" }) });
    let cap_s = (if al_truthy(&(has_cap)) { xar_fmt_cap_spec(cap_spec) } else { (if (!evars.is_none()) { string_join(evars, " ") } else { None }) });
    let cap_cmt = if cap_s.is_none() {
        ""
    } else {
        concat("% !caps: ", xar_sanitize_comment(cap_s, None), "\n")
    };
    let uniq_cmt = if uniq_all.is_none() {
        ""
    } else {
        concat("% !unique: ", xar_sanitize_comment(string_join(uniq_all, ", "), None), "\n")
    };
    let bor_cmt = xar_t21_bor_comment(params, pnames, "% &borrow: ");
    let dec_s = xar_erl_render_decreases(decs, env1, stbl_tp, None);
    let (req_lines, u1) = xar_erl_render_asserts(reqs, "requires", env1, stbl_tp, None);
    let env2 = xar_erl_env_with_used(env1, u1);
    let req_pfx = (if req_lines.is_none() { "" } else { concat(string_join(req_lines, ",\n"), ",\n") });
    if ens.is_none() {
        let (bstr, _u2) = xar_erl_render_body(body, env2, stbl_tp, true, 1);
        concat(ann, doc, loc_cmt, cap_cmt, uniq_cmt, bor_cmt, req_cmt, spec_cmt, fn_name, "(", string_join(pnames, ", "), ") ->\n", dec_s, req_pfx, "    ", bstr, ".\n\n")
    } else {
        let (rvar, env3) = xar_erl_fresh_tmp("Result", env2);
        let (bstr, u2) = xar_erl_render_body(body, env3, stbl_tp, None, 1);
        let ens_env = xar_erl_env_make(
            map_put(xar_erl_env_rmap(env3), "result", rvar),
            u2,
            kw,
            cm,
            xar_erl_env_aliases(env3),
            xar_erl_env_unqual(env3),
            xar_erl_env_funs(env3),
            xar_erl_env_vars(env3)
        );
        let (ens_lines, _u3) = xar_erl_render_asserts(ens, "ensures", ens_env, stbl_tp, None);
        concat(ann, doc, loc_cmt, cap_cmt, uniq_cmt, bor_cmt, req_cmt, spec_cmt, fn_name, "(", string_join(pnames, ", "), ") ->\n", dec_s, req_pfx, "    ", rvar, " = ", bstr, ",\n", string_join(ens_lines, ",\n"), ",\n", "    ", rvar, ".\n\n")
    }
}

/// Struct -> -record(name, {f1, f2}). + non-colliding make_/p/getter/with_ helpers
/// Collect `(raw-field-str . mangled-field-atom)` pairs so getters/updaters derive names from raw
/// Alien field spellings while record patterns match the mangled Erlang field atoms.
pub fn xar_erl_struct_field_pairs(fields: Val, kw: Val, acc: Val) -> Val {
    if (!pairp(fields)) {
        reverse(acc)
    } else {
        let (fsym, _ht, _ty) = xar_split_typed_item(head(fields));
        let raw = fsym.to_string();
        xar_erl_struct_field_pairs(tail(fields), kw, cons(cons(raw, xar_erl_atom_ident(raw, kw)), acc))
    }
}

/// Extract the mangled Erlang field atom list from `(raw . atom)` struct field pairs.
pub fn xar_erl_pair_cdrs(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xar_erl_pair_cdrs(tail(ps), cons(tail(head(ps)), acc))
    }
}

/// Build deduplicated Erlang constructor variable names and `field = Var` record initializer pairs from
/// a struct's field atoms so distinct fields like `a-1` and `a1` never collide in the head pattern.
pub fn xar_erl_struct_ctor_args(fatoms: Val, used: Val, acc_v: Val, acc_p: Val) -> Val {
    if fatoms.is_none() {
        (reverse(acc_v), reverse(acc_p))
    } else {
        let fa = head(fatoms);
        let base = xar_erl_var_base(fa);
        let vn = (if used.contains_key(base) { xar_erl_fresh_var_loop(base, 1, used) } else { base });
        xar_erl_struct_ctor_args(tail(fatoms), map_put(used, vn, true), cons(vn, acc_v), cons(concat(fa, " = ", vn), acc_p))
    }
}

/// Emit non-colliding per-field record getter and functional-update (`with_`) helper functions for an
/// Erlang `-record`, deriving function names from raw Alien field names and threading `seen`.
pub fn xar_erl_struct_field_helpers(rname: Val, sraw: Val, curmod: Val, fentries: Val, kw: Val, stbl: Val, seen: Val, acc: Val) -> Val {
    if fentries.is_none() {
        (bytes_concat(reverse(acc)), seen)
    } else {
        let fraw = head(head(fentries));
        let fa = tail(head(fentries));
        let gfn = xar_erl_flat_fn_name(concat(sraw, "-", fraw), curmod, kw, stbl);
        let wfn = xar_erl_flat_fn_name(concat(sraw, "-with-", fraw), curmod, kw, stbl);
        let gkey = concat("__def_", gfn, "/1");
        let wkey = concat("__def_", wfn, "/2");
        let has_g = seen.contains_key(gkey);
        let gline = (if al_truthy(&(has_g)) { "" } else { concat(gfn, "(#", rname, "{", fa, " = Val}) -> Val.\n") });
        let seen1 = (if al_truthy(&(has_g)) { seen } else { map_put(seen, gkey, true) });
        let has_w = seen1.contains_key(wkey);
        let wline = if al_truthy(&(has_w)) {
            ""
        } else {
            concat(wfn, "(Rec, Val) -> Rec#", rname, "{", fa, " = Val}.\n")
        };
        let seen2 = (if al_truthy(&(has_w)) { seen1 } else { map_put(seen1, wkey, true) });
        xar_erl_struct_field_helpers(rname, sraw, curmod, tail(fentries), kw, stbl, seen2, cons(concat(gline, wline), acc))
    }
}

/// Render `(struct ...)` / `(defstruct ...)` as an Erlang `-record(...)` declaration plus non-colliding
/// `make_*`, `*_p`, getter, and updater helpers (giving a field named `p` priority over `s_p/1` as in Alien).
pub fn xar_erl_render_struct(form: Val, env: Val, stbl: Val, doc: Val, annotate: Val) -> Val {
    let (_ssym, sname_raw, tparams0) = xar_split_type_hdr(head(tail(form)));
    let (tparams, _evs) = xar_partition_tparams(tparams0);
    let kw = xar_erl_env_kw(env);
    let cm = xar_erl_env_curmod(env);
    let rname = xar_erl_flat_fn_name(sname_raw, cm, kw, stbl);
    let mod_ctx = xar_env_to_mod_ctx(xar_env_with_mod(xar_env_empty("py"), cm, xar_erl_env_aliases(env), xar_erl_env_unqual(env)));
    let tpset = xar_tparam_strs_to_set(tparams, HashMap::new());
    let stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams0);
    let fields = xar_struct_fields_ctx(form, stbl_tp, tpset, mod_ctx);
    let fentries = xar_erl_struct_field_pairs(fields, kw, None);
    let fatoms = xar_erl_pair_cdrs(fentries, None);
    let ann = (if al_truthy(&(annotate)) { xar_erl_annotate_line(form) } else { "" });
    let rec_decl = concat(ann, doc, "-record(", rname, ", {", string_join(fatoms, ", "), "}).\n\n");
    let funs = xar_erl_env_funs(env);
    let nfields = xar_proper_list_len(fatoms);
    let mk_fn = xar_erl_flat_fn_name(concat("make-", sname_raw), cm, kw, stbl);
    let p_fn = xar_erl_flat_fn_name(concat(sname_raw, "-p"), cm, kw, stbl);
    let mk_key = concat("__def_", mk_fn, "/", nfields.to_string());
    let p_key = concat("__def_", p_fn, "/1");
    let (vargs, fpairs) = xar_erl_struct_ctor_args(fatoms, HashMap::new(), None, None);
    let has_mk = funs.contains_key(mk_key);
    let mk_line = if al_truthy(&(has_mk)) {
        ""
    } else {
        concat(mk_fn, "(", string_join(vargs, ", "), ") -> #", rname, "{", string_join(fpairs, ", "), "}.\n")
    };
    let seen1 = (if al_truthy(&(has_mk)) { funs } else { map_put(funs, mk_key, true) });
    let (flines, seen2) = xar_erl_struct_field_helpers(rname, sname_raw, cm, fentries, kw, stbl, seen1, None);
    let has_p = seen2.contains_key(p_key);
    let p_line = (if al_truthy(&(has_p)) { "" } else { concat(p_fn, "(X) -> is_record(X, ", rname, ").\n") });
    let seen3 = (if al_truthy(&(has_p)) { seen2 } else { map_put(seen2, p_key, true) });
    let hblock = concat(mk_line, p_line, flines);
    (rec_decl, (if (hblock.len() == 0) { "" } else { concat(hblock, "\n") }), seen3)
}

/// Data ADT -> tagged tuple -type comment/spec
pub fn xar_erl_data_var_type(v: Val, env: Val, stbl: Val, tpset: Val) -> Val {
    let kw = xar_erl_env_kw(env);
    if symbolp(v) {
        concat("{", xar_erl_adt_tag(v.to_string(), kw), "}")
    } else if (!pairp(v)) {
        "any()"
    } else {
        let vraw = head(v).to_string();
        let tag = xar_erl_adt_tag(vraw, kw);
        let ftys = xar_erl_data_field_types(tail(v), env, stbl, tpset, None);
        if ftys.is_none() {
            concat("{", tag, "}")
        } else {
            concat("{", tag, ", ", string_join(ftys, ", "), "}")
        }
    }
}

/// Render the field types of an ADT variant into Erlang Dialyzer type strings, defaulting untyped fields to `any()`.
pub fn xar_erl_data_field_types(fields: Val, env: Val, stbl: Val, tpset: Val, acc: Val) -> Val {
    if (!pairp(fields)) {
        reverse(acc)
    } else {
        let (_fsym, has_ty, ty) = xar_split_typed_item(head(fields));
        xar_erl_data_field_types(tail(fields), env, stbl, tpset, cons((if al_truthy(&(has_ty)) { xar_erl_render_type(ty, env, stbl, tpset) } else { "any()" }), acc))
    }
}

/// Render all variants of a `(data ...)` sum type into `{tag, ...}` Erlang tagged-tuple type expressions.
pub fn xar_erl_data_variants_types(vs: Val, env: Val, stbl: Val, tpset: Val, acc: Val) -> Val {
    if (!pairp(vs)) {
        reverse(acc)
    } else {
        xar_erl_data_variants_types(tail(vs), env, stbl, tpset, cons(xar_erl_data_var_type(head(vs), env, stbl, tpset), acc))
    }
}

/// Convert generic type parameter names into Erlang capitalized type variables for `%% -type` comments.
pub fn xar_erl_tparams_vars(tps: Val, acc: Val) -> Val {
    if tps.is_none() {
        reverse(acc)
    } else {
        xar_erl_tparams_vars(tail(tps), cons(xar_erl_tvar_name(head(tps)), acc))
    }
}

/// Render an algebraic `(data ...)` type as a `%% -type name(Params) :: {tag, ...} | ...` tagged-tuple specification comment.
pub fn xar_erl_render_data(form: Val, env: Val, stbl: Val, doc: Val, annotate: Val) -> Val {
    let (_tsym, tname_raw, tparams0) = xar_split_type_hdr(head(tail(form)));
    let (tparams, _evs) = xar_partition_tparams(tparams0);
    let kw = xar_erl_env_kw(env);
    let cm = xar_erl_env_curmod(env);
    let tatom = xar_erl_flat_fn_name(tname_raw, cm, kw, stbl);
    let tpset = xar_tparam_strs_to_set(tparams, HashMap::new());
    let stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams0);
    let tvars = xar_erl_tparams_vars(tparams, None);
    let vstrs = xar_erl_data_variants_types(tail(tail(form)), env, stbl_tp, tpset, None);
    let ann = (if al_truthy(&(annotate)) { xar_erl_annotate_line(form) } else { "" });
    let rhs = (if vstrs.is_none() { "none()" } else { string_join(vstrs, " | ") });
    concat(ann, doc, "%% -type ", tatom, "(", string_join(tvars, ", "), ") :: ", rhs, ".\n\n")
}

/// Recognize Alien primitive/container names that translate directly to built-in Erlang Dialyzer types.
pub fn xar_erl_prim_type_p(nm: Val) -> Val {
    (
        (nm == "i64") ||
        (
            (nm == "int") ||
            (
                (nm == "fixnum") ||
                (
                    (nm == "num") ||
                    (
                        (nm == "f64") ||
                        (
                            (nm == "float") ||
                            (
                                (nm == "bool") ||
                                (
                                    (nm == "boolean") ||
                                    (
                                        (nm == "str") ||
                                        (
                                            (nm == "string") ||
                                            (
                                                (nm == "slice") ||
                                                (
                                                    (nm == "sym") ||
                                                    (
                                                        (nm == "symbol") ||
                                                        (
                                                            (nm == "pid") ||
                                                            (
                                                                (nm == "any") ||
                                                                (
                                                                    (nm == "val") ||
                                                                    (
                                                                        (nm == "t") ||
                                                                        (
                                                                            (nm == "f64-vec") ||
                                                                            (
                                                                                (nm == "f32-vec") ||
                                                                                (
                                                                                    (nm == "i64-vec") ||
                                                                                    (
                                                                                        (nm == "i32-vec") ||
                                                                                        (
                                                                                            (nm == "u8-vec") ||
                                                                                            (
                                                                                                (nm == "list") ||
                                                                                                (
                                                                                                    (nm == "vec") ||
                                                                                                    (
                                                                                                        (nm == "vector") ||
                                                                                                        ((nm == "pvec") || ((nm == "map") || ((nm == "pair") || ((nm == "tuple") || (nm == "future")))))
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

/// Return the set of built-in Erlang `name/arity` type keys that must not be redefined by user `-type` attributes.
pub fn xar_erl_builtin_type_set() -> Val {
    xar_list_to_set(
        vec![
            "integer/0",
            "string/0",
            "list/0",
            "list/1",
            "map/0",
            "boolean/0",
            "term/0",
            "number/0",
            "node/0",
            "timeout/0",
            "byte/0",
            "char/0",
            "any/0",
            "none/0",
            "tuple/0",
            "atom/0",
            "float/0",
            "binary/0",
            "bitstring/0",
            "pid/0",
            "port/0",
            "reference/0",
            "function/0",
            "fun/0",
            "iolist/0",
            "iodata/0",
            "module/0",
            "mfa/0",
            "arity/0",
            "identifier/0",
            "no_return/0",
            "pos_integer/0",
            "neg_integer/0",
            "non_neg_integer/0",
            "nonempty_list/0",
            "nonempty_list/1",
            "maybe_improper_list/0",
            "maybe_improper_list/2",
            "nonempty_improper_list/2",
            "nonempty_maybe_improper_list/0",
            "nonempty_maybe_improper_list/2",
            "nonempty_string/0",
            "nonempty_binary/0",
            "nonempty_bitstring/0",
            "nil/0",
            "dynamic/0"
        ]
    )
}

/// Check whether a list of type parameter names contains duplicate Erlang variable spellings.
pub fn xar_erl_tparams_dup_p(tps: Val, seen: Val) -> Val {
    if tps.is_none() {
        None
    } else {
        let v = xar_erl_tvar_name(head(tps));
        if seen.contains_key(v) {
            true
        } else {
            xar_erl_tparams_dup_p(tail(tps), map_put(seen, v, true))
        }
    }
}

/// Check whether a lowercased type parameter occurs anywhere inside a proper list of Alien type expressions.
pub fn xar_erl_tvar_used_list_p(tp: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if pairp(xs) {
        if al_truthy(&(xar_erl_tvar_used_p(tp, head(xs)))) {
            true
        } else {
            xar_erl_tvar_used_list_p(tp, tail(xs))
        }
    } else {
        None
    }
}

/// Check whether a lowercased type parameter is actually emitted by `xar-erl-render-type` for `ty`, matching its exact arity rules so unused Erlang `-type` params get `_`-prefixed.
pub fn xar_erl_tvar_used_p(tp: Val, ty: Val) -> Val {
    if al_truthy(&(xar_t15_record_p(ty))) {
        xar_t15_erl_record_tvar_used_p(tp, ty)
    } else if al_truthy(&(xar_t18b_dyn_type_p(ty))) {
        None
    } else if symbolp(ty) {
        let (_isb, nm) = xar_strip_bang(string_downcase(ty.to_string()));
        (nm == tp)
    } else if (pairp(ty) && symbolp(head(ty))) {
        let (_isb, hn) = xar_strip_bang(string_downcase(head(ty).to_string()));
        let args = tail(ty);
        if ((hn == "list") || (hn == "vec") || (hn == "pvec") || (hn == "?")) {
            (if pairp(args) { xar_erl_tvar_used_p(tp, head(args)) } else { None })
        } else if al_truthy(&(xar_str_eq2(hn, "map", "pair"))) {
            al_or(
                (if pairp(args) { xar_erl_tvar_used_p(tp, head(args)) } else { None }),
                || if pairp(args) {
                    (if pairp(tail(args)) { xar_erl_tvar_used_p(tp, head(tail(args))) } else { None })
                } else {
                    None
                }
            )
        } else if al_truthy(&(xar_str_eq2(hn, "values", "tuple"))) {
            (if al_truthy(&(xar_proper_list_p(args))) { xar_erl_tvar_used_list_p(tp, args) } else { None })
        } else if (hn == "future") {
            None
        } else if al_truthy(&(xar_str_eq2(hn, "fn", "function"))) {
            al_or(
                if pairp(args) {
                    if al_truthy(&(xar_proper_list_p(head(args)))) {
                        xar_erl_tvar_used_list_p(tp, head(args))
                    } else {
                        None
                    }
                } else {
                    None
                },
                || if pairp(args) {
                    (if pairp(tail(args)) { xar_erl_tvar_used_p(tp, head(tail(args))) } else { None })
                } else {
                    None
                }
            )
        } else if (hn == "struct") {
            if pairp(args) {
                (if tail(args).is_none() { xar_erl_tvar_used_p(tp, head(args)) } else { None })
            } else {
                None
            }
        } else if (hn == "or") {
            (if al_truthy(&(xar_proper_list_p(args))) { xar_erl_tvar_used_list_p(tp, args) } else { None })
        } else if (hn == "pid") {
            None
        } else {
            (if al_truthy(&(xar_proper_list_p(args))) { xar_erl_tvar_used_list_p(tp, args) } else { None })
        }
    } else {
        None
    }
}

/// Format generic type parameters for an Erlang `-type` header, mapping bare `_` to `_V` and prefixing `_` on parameters unused in the RHS so `erlc` accepts them.
pub fn xar_erl_alias_tparams_vars(tps: Val, ty: Val, acc: Val) -> Val {
    if tps.is_none() {
        reverse(acc)
    } else {
        let tp = head(tps);
        let v0 = xar_erl_tvar_name(tp);
        let v = if (al_truthy(&(xar_erl_tvar_used_p(tp, ty))) || ((v0.len() > 0) && (al_at(v0, 0) == 95))) {
            v0
        } else {
            concat("_", v0)
        };
        xar_erl_alias_tparams_vars(tail(tps), ty, cons(v, acc))
    }
}

/// Validate that every type expression in a list is safe to emit inside a real Erlang `-type` attribute.
pub fn xar_erl_type_safe_list_p(xs: Val, env: Val, stbl: Val, tpset: Val, safe_set: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        if al_truthy(&(xar_erl_type_safe_p(head(xs), env, stbl, tpset, safe_set))) {
            xar_erl_type_safe_list_p(tail(xs), env, stbl, tpset, safe_set)
        } else {
            None
        }
    } else {
        None
    }
}

/// Check whether an Alien type expression references only built-in Erlang types, scoped type vars, and declared safe `-type` aliases.
pub fn xar_erl_type_safe_p(ty: Val, env: Val, stbl: Val, tpset: Val, safe_set: Val) -> Val {
    if al_truthy(&(xar_t15_record_p(ty))) {
        xar_t15_erl_record_safe_p(ty, env, stbl, tpset, safe_set)
    } else if al_truthy(&(xar_t18b_dyn_type_p(ty))) {
        true
    } else if al_truthy(&(xar_t15_projection_trait(ty, stbl))) {
        true
    } else if symbolp(ty) {
        let (isb, nm) = xar_strip_bang(string_downcase(ty.to_string()));
        let raw_sym = if al_truthy(&(isb)) {
            (&ty.to_string()[1..ty.to_string().len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            ty.to_string()
        };
        if ((!tpset.is_none()) && tpset.contains_key(nm)) {
            true
        } else if al_truthy(&(xar_erl_prim_type_p(nm))) {
            true
        } else {
            let (tatom, is_rem) = xar_erl_resolve_type_atom(raw_sym, env, stbl);
            ((!al_truthy(&(is_rem))) && safe_set.contains_key(concat(tatom, "/0")))
        }
    } else if (pairp(ty) && symbolp(head(ty))) {
        let (isb, hn) = xar_strip_bang(string_downcase(head(ty).to_string()));
        let args = tail(ty);
        let raw_hd = if al_truthy(&(isb)) {
            (&head(ty).to_string()[1..head(ty).to_string().len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            head(ty).to_string()
        };
        if ((hn == "list") || (hn == "vec") || (hn == "pvec") || (hn == "?")) {
            if pairp(args) {
                xar_erl_type_safe_p(head(args), env, stbl, tpset, safe_set)
            } else {
                true
            }
        } else if al_truthy(&(xar_str_eq2(hn, "map", "pair"))) {
            if al_truthy(&((if pairp(args) { xar_erl_type_safe_p(head(args), env, stbl, tpset, safe_set) } else { true }))) {
                if (pairp(args) && pairp(tail(args))) {
                    xar_erl_type_safe_p(head(tail(args)), env, stbl, tpset, safe_set)
                } else {
                    true
                }
            } else {
                None
            }
        } else if al_truthy(&(xar_str_eq2(hn, "values", "tuple"))) {
            if al_truthy(&(xar_proper_list_p(args))) {
                xar_erl_type_safe_list_p(args, env, stbl, tpset, safe_set)
            } else {
                None
            }
        } else if (hn == "future") {
            true
        } else if al_truthy(&(xar_str_eq2(hn, "fn", "function"))) {
            if al_truthy(&(if (pairp(args) && al_truthy(&(xar_proper_list_p(head(args))))) {
                    xar_erl_type_safe_list_p(head(args), env, stbl, tpset, safe_set)
                } else {
                    true
                })) {
                if (pairp(args) && pairp(tail(args))) {
                    xar_erl_type_safe_p(head(tail(args)), env, stbl, tpset, safe_set)
                } else {
                    true
                }
            } else {
                None
            }
        } else if (hn == "struct") {
            if (pairp(args) && tail(args).is_none()) {
                xar_erl_type_safe_p(head(args), env, stbl, tpset, safe_set)
            } else {
                true
            }
        } else if (hn == "or") {
            if al_truthy(&(xar_proper_list_p(args))) {
                xar_erl_type_safe_list_p(args, env, stbl, tpset, safe_set)
            } else {
                None
            }
        } else if (hn == "pid") {
            true
        } else if al_truthy(&(xar_prim_vec_head_p(hn))) {
            (xar_prim_vec_len(args) >= 0)
        } else {
            let (tatom, is_rem) = xar_erl_resolve_type_atom(raw_hd, env, stbl);
            let vargs = xar_strip_eff_type_args(args, string_downcase(head(ty).to_string()), stbl, xar_env_to_mod_ctx(env));
            let n = xar_proper_list_len(vargs);
            if (!al_truthy(&(is_rem))) {
                if (n >= 0) {
                    if safe_set.contains_key(concat(tatom, "/", n.to_string())) {
                        xar_erl_type_safe_list_p(vargs, env, stbl, tpset, safe_set)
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
        true
    }
}

/// Collect all `(type ...)` alias declarations across top-level and module forms, skipping duplicates and built-in Erlang type keys.
pub fn xar_erl_collect_type_aliases_loop(forms: Val, env: Val, stbl: Val, pos_pfx: Val, idx: Val, builtins: Val, seen: Val, acc: Val) -> Val {
    if forms.is_none() {
        (reverse(acc), seen)
    } else {
        let f = head(forms);
        let rem = tail(forms);
        let nidx = al_wrap((idx + 1));
        if (!(pairp(f) && symbolp(head(f)))) {
            xar_erl_collect_type_aliases_loop(rem, env, stbl, pos_pfx, nidx, builtins, seen, acc)
        } else {
            let hn = head(f).to_string();
            let flen = xar_proper_list_len(f);
            if (hn == "import") {
                xar_erl_collect_type_aliases_loop(rem, xar_erl_env_apply_import(env, f, stbl), stbl, pos_pfx, nidx, builtins, seen, acc)
            } else if ((hn == "module") && (flen >= 2) && symbolp(head(tail(f)))) {
                let mlow = string_downcase(head(tail(f)).to_string());
                let cpfx = if (pos_pfx == "t:") {
                    concat("m:", idx.to_string(), ":")
                } else {
                    concat(pos_pfx, idx.to_string(), ":")
                };
                let menv = xar_erl_env_with_mod(env, mlow, HashMap::new(), HashMap::new());
                let (sub_entries, seen1) = xar_erl_collect_type_aliases_loop(tail(tail(f)), menv, stbl, cpfx, 0, builtins, seen, None);
                xar_erl_collect_type_aliases_loop(rem, env, stbl, pos_pfx, nidx, builtins, seen1, xar_rev_append(sub_entries, acc))
            } else if (((hn == "type") || (hn == "newtype")) &&
                (flen >= 3) &&
                (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
                let (_tsym, traw, tparams0) = xar_split_type_hdr(head(tail(f)));
                let (tparams, _evs) = xar_partition_tparams(tparams0);
                let kw = xar_erl_env_kw(env);
                let cm = xar_erl_env_curmod(env);
                let tatom = xar_erl_flat_fn_name(traw, cm, kw, stbl);
                let arity = xar_proper_list_len(tparams);
                let ta_key = concat(tatom, "/", arity.to_string());
                let pos_key = concat(pos_pfx, idx.to_string());
                let dup_tp = xar_erl_tparams_dup_p(tparams, HashMap::new());
                let raw_tgt = head(tail(tail(f)));
                let tgt = if (hn == "newtype") {
                    {
                        let (bc, _a) = xar_t21a_unwrap_base(raw_tgt, stbl, xar_env_to_mod_ctx(env));
                        bc
                    }
                } else {
                    raw_tgt
                };
                if (al_truthy(&(dup_tp)) || seen.contains_key(ta_key) || builtins.contains_key(ta_key)) {
                    xar_erl_collect_type_aliases_loop(rem, env, stbl, pos_pfx, nidx, builtins, seen, acc)
                } else {
                    xar_erl_collect_type_aliases_loop(rem, env, stbl, pos_pfx, nidx, builtins, map_put(seen, ta_key, true), cons(vec![ta_key, pos_key, tparams, tgt, env, tparams0], acc))
                }
            } else {
                xar_erl_collect_type_aliases_loop(rem, env, stbl, pos_pfx, nidx, builtins, seen, acc)
            }
        }
    }
}

/// Run one filtering pass over collected Erlang type aliases, retaining only those whose RHS is `erlc`-safe under `safe-set`.
pub fn xar_erl_filter_safe_once(entries: Val, stbl: Val, safe_set: Val, next_set: Val, dropped: Val) -> Val {
    if entries.is_none() {
        (next_set, dropped)
    } else {
        let e = head(entries);
        let ta_key = al_at(e, 0);
        let tparams = al_at(e, 2);
        let target = al_at(e, 3);
        let eenv = al_at(e, 4);
        let tparams0 = (if (e.len() > 5) { al_at(e, 5) } else { tparams });
        if (!safe_set.contains_key(ta_key)) {
            xar_erl_filter_safe_once(tail(entries), stbl, safe_set, next_set, dropped)
        } else {
            let tpset = (if tparams.is_none() { None } else { xar_tparam_strs_to_set(tparams, HashMap::new()) });
            let stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams0);
            if al_truthy(&(xar_erl_type_safe_p(target, eenv, stbl_tp, tpset, safe_set))) {
                xar_erl_filter_safe_once(tail(entries), stbl, safe_set, map_put(next_set, ta_key, true), dropped)
            } else {
                xar_erl_filter_safe_once(tail(entries), stbl, safe_set, next_set, true)
            }
        }
    }
}

/// Compute the greatest fixed point of mutually `erlc`-safe Erlang `-type` aliases.
pub fn xar_erl_compute_safe_types(entries: Val, stbl: Val, safe_set: Val) -> Val {
    let (next_set, dropped) = xar_erl_filter_safe_once(entries, stbl, safe_set, HashMap::new(), None);
    if al_truthy(&(dropped)) {
        xar_erl_compute_safe_types(entries, stbl, next_set)
    } else {
        next_set
    }
}

/// Extract positional keys and ordered `atom/arity` export entries for all `erlc`-safe Erlang type aliases.
pub fn xar_erl_finalize_safe_types(entries: Val, safe_set: Val, safe_pos: Val, exp_acc: Val) -> Val {
    if entries.is_none() {
        (safe_pos, reverse(exp_acc))
    } else {
        let e = head(entries);
        let ta_key = al_at(e, 0);
        let pos_key = al_at(e, 1);
        if safe_set.contains_key(ta_key) {
            xar_erl_finalize_safe_types(tail(entries), safe_set, map_put(safe_pos, pos_key, true), cons(ta_key, exp_acc))
        } else {
            xar_erl_finalize_safe_types(tail(entries), safe_set, safe_pos, exp_acc)
        }
    }
}

/// Render a `(type Alias Target)` or `(type (Alias tp1 ...) Target)` form as a real Erlang `-type` attribute when `erlc`-safe, or a `%% -type` comment otherwise.
pub fn xar_erl_render_type_alias(form: Val, env: Val, stbl: Val, doc: Val, annotate: Val, pos_key: Val) -> Val {
    let (_tsym, tname_raw, tparams0) = xar_split_type_hdr(head(tail(form)));
    let (tparams, _evs) = xar_partition_tparams(tparams0);
    let target_ty = head(tail(tail(form)));
    let kw = xar_erl_env_kw(env);
    let cm = xar_erl_env_curmod(env);
    let tatom = xar_erl_flat_fn_name(tname_raw, cm, kw, stbl);
    let tpset = (if tparams.is_none() { None } else { xar_tparam_strs_to_set(tparams, HashMap::new()) });
    let stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams0);
    let tvars = xar_erl_alias_tparams_vars(tparams, target_ty, None);
    let rhs = xar_erl_render_type(target_ty, env, stbl_tp, tpset);
    let ann = (if al_truthy(&(annotate)) { xar_erl_annotate_line(form) } else { "" });
    let note = if al_truthy(&(xar_t12_refine_p(target_ty, stbl, xar_env_to_mod_ctx(env)))) {
        concat("% ", xar_t12_refine_note(target_ty), "\n")
    } else {
        ""
    };
    let spos = (if stbl.is_none() { None } else { stbl.get("__erl_safe_pos") });
    let pfx = (if ((!spos.is_none()) && spos.contains_key(pos_key)) { "-type " } else { "%% -type " });
    concat(ann, doc, note, pfx, tatom, "(", string_join(tvars, ", "), ") :: ", rhs, ".\n\n")
}

/// Apply (import ...) to Erlang env
pub fn xar_erl_env_apply_import(env: Val, f: Val, stbl: Val) -> Val {
    if (!(pairp(tail(f)) && symbolp(head(tail(f))))) {
        env
    } else {
        let tm = string_downcase(head(tail(f)).to_string());
        let (has_al, alias, has_on, onlys) = xar_parse_import_opts(tail(tail(f)), None, None, None, None);
        let apfx = (if al_truthy(&(has_al)) { string_downcase(alias.to_string()) } else { tm });
        let al1 = map_put(xar_erl_env_aliases(env), apfx, tm);
        let uq0 = xar_erl_env_unqual(env);
        let uq1 = (if (al_truthy(&(has_on)) && al_truthy(&(xar_proper_list_p(onlys)))) { xar_env_add_only(uq0, tm, onlys) } else { (if al_truthy(&(has_al)) { uq0 } else { {
            let exp_all = (if stbl.is_none() { None } else { stbl.get(concat("__mod_exp_all_", tm)) });
            let exps = (if stbl.is_none() { None } else { stbl.get(concat("__mod_exps_", tm)) });
            if ((!al_truthy(&(exp_all))) && (!exps.is_none())) {
                xar_env_add_keys(uq0, tm, map_keys(exps))
            } else {
                let defs = (if stbl.is_none() { None } else { stbl.get(concat("__mod_defs_", tm)) });
                if defs.is_none() {
                    uq0
                } else {
                    xar_env_add_keys(uq0, tm, map_keys(defs))
                }
            }
        } }) });
        xar_erl_env_with_mod(env, xar_erl_env_curmod(env), al1, uq1)
    }
}

/// Top-level walk collecting records, type specs, functions, and stray expressions with positional docblocks and recursive `pos-pfx` keys.
pub fn xar_erl_render_forms_loop(forms: Val, env: Val, stbl: Val, docs: Val, doc_pfx: Val, pos_pfx: Val, idx: Val, annotate: Val, rec_acc: Val, type_acc: Val, fn_acc: Val, top_acc: Val) -> Val {
    if forms.is_none() {
        (rec_acc, type_acc, fn_acc, top_acc)
    } else {
        let f = head(forms);
        let rem = tail(forms);
        let nidx = al_wrap((idx + 1));
        if (!(pairp(f) && symbolp(head(f)))) {
            xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, type_acc, fn_acc, cons(f, top_acc))
        } else {
            let hn = head(f).to_string();
            let flen = xar_proper_list_len(f);
            let doc = xar_render_docblock_for(f, docs, doc_pfx, idx, "erl");
            if ((flen >= 3) &&
                ((((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) &&
                        al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) ||
                    ((hn == "defmacro") && symbolp(head(tail(f)))))) {
                let code = xar_erl_render_defun(f, xar_str_eq2(hn, "def-", "defun-local"), (hn == "defmacro"), env, stbl, doc, annotate);
                xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, type_acc, cons(code, fn_acc), top_acc)
            } else if (al_truthy(&(xar_str_eq2(hn, "struct", "defstruct"))) &&
                (flen >= 2) &&
                (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
                let (rdecl, hcode, funs2) = xar_erl_render_struct(f, env, stbl, doc, annotate);
                let env2 = xar_erl_env_make(
                    xar_erl_env_rmap(env),
                    xar_erl_env_used(env),
                    xar_erl_env_kw(env),
                    xar_erl_env_curmod(env),
                    xar_erl_env_aliases(env),
                    xar_erl_env_unqual(env),
                    funs2,
                    xar_erl_env_vars(env)
                );
                xar_erl_render_forms_loop(rem, env2, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, cons(rdecl, rec_acc), type_acc, (if (hcode.len() == 0) { fn_acc } else { cons(hcode, fn_acc) }), top_acc)
            } else if ((hn == "data") &&
                (flen >= 2) &&
                (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
                let tdecl = xar_erl_render_data(f, env, stbl, doc, annotate);
                xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, cons(tdecl, type_acc), fn_acc, top_acc)
            } else if ((hn == "type") &&
                (flen >= 3) &&
                (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
                let tdecl = xar_erl_render_type_alias(f, env, stbl, doc, annotate, concat(pos_pfx, idx.to_string()));
                xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, cons(tdecl, type_acc), fn_acc, top_acc)
            } else if al_truthy(&(xar_t21a_newtype_form_p(f))) {
                let tdecl = xar_t21a_render_erl_decl(f, env, stbl, doc, annotate, concat(pos_pfx, idx.to_string()));
                xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, cons(tdecl, type_acc), fn_acc, top_acc)
            } else if ((hn == "defvar") && (flen >= 2) && symbolp(head(tail(f)))) {
                let raw = head(tail(f)).to_string();
                let kw = xar_erl_env_kw(env);
                let cm = xar_erl_env_curmod(env);
                let vfn = xar_erl_flat_fn_name(raw, cm, kw, stbl);
                let init = (if (flen >= 3) { head(tail(tail(f))) } else { None });
                let ann = (if al_truthy(&(annotate)) { xar_erl_annotate_line(f) } else { "" });
                let (istr, _u) = xar_erl_expr(init, env, stbl, true, 1);
                let code = concat(ann, vfn, "() ->\n    ", istr, ".\n\n");
                xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, type_acc, cons(code, fn_acc), top_acc)
            } else if al_truthy(&(xar_trait_form_p(f))) {
                let tdecl = xar_erl_render_trait(f, env, stbl, doc, annotate);
                xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, cons(tdecl, type_acc), fn_acc, top_acc)
            } else if al_truthy(&(xar_impl_form_p(f))) {
                let code = xar_erl_render_impl(f, env, stbl, doc, annotate);
                xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, type_acc, cons(code, fn_acc), top_acc)
            } else if (hn == "export") {
                xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, type_acc, fn_acc, top_acc)
            } else if (hn == "extern-c") {
                let code = concat(doc, xar_render_extern_c(f, xar_env_empty_s("erl", stbl), "erl"));
                xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, type_acc, cons(code, fn_acc), top_acc)
            } else if (hn == "export-c") {
                let code = concat(doc, xar_render_export_c(f, xar_env_empty_s("erl", stbl), "erl"));
                xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, type_acc, cons(code, fn_acc), top_acc)
            } else if (hn == "import") {
                let env2 = xar_erl_env_apply_import(env, f, stbl);
                xar_erl_render_forms_loop(rem, env2, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, type_acc, fn_acc, top_acc)
            } else if ((hn == "module") && (flen >= 2) && symbolp(head(tail(f)))) {
                let mraw = head(tail(f)).to_string();
                let mlow = string_downcase(mraw);
                let cpfx = (if (doc_pfx == "t:") { concat("m:", idx.to_string(), ":") } else { "" });
                let pcpfx = if (pos_pfx == "t:") {
                    concat("m:", idx.to_string(), ":")
                } else {
                    concat(pos_pfx, idx.to_string(), ":")
                };
                let mhdr = concat(doc, "% module ", xar_sanitize_comment(mraw, None), "\n\n");
                let menv = xar_erl_env_with_mod(env, mlow, HashMap::new(), HashMap::new());
                let (r1, t1, f1, top1) = xar_erl_render_forms_loop(tail(tail(f)), menv, stbl, docs, cpfx, pcpfx, 0, annotate, rec_acc, type_acc, cons(mhdr, fn_acc), top_acc);
                xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, r1, t1, f1, top1)
            } else {
                xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, type_acc, fn_acc, cons(f, top_acc))
            }
        }
    }
}

/// Scan rendered Erlang code for referenced `al_*` helpers and close transitive helper dependencies (`al_assert` -> `al_truthy`, `al_f64` -> `al_int`).
pub fn xar_erl_helpers_used(body: Val) -> Val {
    let u0 = xar_list_to_set(xar_helpers_used_loop(xar_erl_helper_names(), body, None));
    let u1 = (if u0.contains_key("al_assert") { map_put(u0, "al_truthy", true) } else { u0 });
    let u2 = (if u1.contains_key("al_f64") { map_put(u1, "al_int", true) } else { u1 });
    u2
}

/// Emit minimal Erlang definitions for only the `al_*` Alien semantics helper functions referenced in the rendered module.
pub fn xar_erl_render_helpers(body: Val) -> Val {
    let used = xar_erl_helpers_used(body);
    if map_keys(used).is_none() {
        ""
    } else {
        concat("%% Alien semantics helpers\n\n", xar_cge_m_prelude(
            used,
            "al_truthy"(
                "al_truthy(nil) -> false;\n",
                "al_truthy(false) -> false;\n",
                "al_truthy(_) -> true.\n\n"
            ),
            "al_assert"(
                "al_assert(Cond, Kind) ->\n",
                "    case al_truthy(Cond) of\n",
                "        true -> ok;\n",
                "        false -> erlang:error({contract_failed, Kind})\n",
                "    end.\n\n"
            ),
            "al_div"(
                "al_div(A, B) when is_integer(A), is_integer(B), B =/= 0 ->\n",
                "    Q = A div B,\n",
                "    case (A rem B =/= 0) andalso ((A < 0) =/= (B < 0)) of\n",
                "        true -> Q - 1;\n",
                "        false -> Q\n",
                "    end;\n",
                "al_div(A, B) when is_float(A), is_float(B) ->\n",
                "    A / B.\n\n"
            ),
            "al_mod"(
                "al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->\n",
                "    M = A rem B,\n",
                "    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of\n",
                "        true -> M + B;\n",
                "        false -> M\n",
                "    end.\n\n"
            ),
            "al_wrap"(
                "al_wrap(X) when is_integer(X) ->\n",
                "    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).\n\n"
            ),
            "al_equal"("al_equal(A, B) -> A =:= B.\n\n"),
            "al_eq"("al_eq(A, B) -> A =:= B.\n\n"),
            "al_vec"("al_vec(Xs) -> {al_vec, Xs}.\n\n"),
            "al_at"(
                "al_at(nil, _) -> nil;\n",
                "al_at({al_vec, L}, I) ->\n",
                "    Len = length(L),\n",
                "    K = case I < 0 of true -> Len + I; false -> I end,\n",
                "    lists:nth(K + 1, L);\n",
                "al_at(L, I) when is_list(L) ->\n",
                "    Len = length(L),\n",
                "    K = case I < 0 of true -> Len + I; false -> I end,\n",
                "    lists:nth(K + 1, L).\n\n"
            ),
            "al_map_get_or"(
                "al_map_get_or(M, K, D) when is_map(M) ->\n",
                "    case maps:find(K, M) of\n",
                "        {ok, V} -> V;\n",
                "        error -> D\n",
                "    end;\n",
                "al_map_get_or(_, _, _) -> erlang:error(badarg).\n\n"
            ),
            "al_map_fold"(
                "al_map_fold(Fn, Init, M) when is_function(Fn, 3), is_map(M) ->\n",
                "    maps:fold(fun(K, V, Acc) -> Fn(Acc, K, V) end, Init, M);\n",
                "al_map_fold(_, _, _) -> erlang:error(badarg).\n\n"
            ),
            "al_vec_get_or"(
                "al_vec_get_or({al_vec, L}, I, D) when is_integer(I) ->\n",
                "    Len = length(L),\n",
                "    K = case I < 0 of true -> Len + I; false -> I end,\n",
                "    case K >= 0 andalso K < Len of\n",
                "        true -> lists:nth(K + 1, L);\n",
                "        false -> D\n",
                "    end;\n",
                "al_vec_get_or(_, _, _) -> erlang:error(badarg).\n\n"
            ),
            "al_list_head_or"(
                "al_list_head_or(nil, D) -> D;\n",
                "al_list_head_or([], D) -> D;\n",
                "al_list_head_or([H | _], _) -> H;\n",
                "al_list_head_or(_, _) -> erlang:error(badarg).\n\n"
            ),
            "al_try_parse_lisp"(
                "al_try_parse_lisp(S) when is_list(S) -> alien_rt:try_parse_lisp(S);\n",
                "al_try_parse_lisp(_) -> erlang:error(badarg).\n\n"
            ),
            "al_put"(
                "al_put(M, K, V) when is_map(M) -> maps:put(K, V, M);\n",
                "al_put({al_vec, L}, I, V) ->\n",
                "    Len = length(L),\n",
                "    K = case I < 0 of true -> Len + I; false -> I end,\n",
                "    {Prefix, [_ | Suffix]} = lists:split(K, L),\n",
                "    {al_vec, Prefix ++ [V | Suffix]}.\n\n"
            ),
            "al_len"(
                "al_len(nil) -> 0;\n",
                "al_len({al_vec, L}) -> length(L);\n",
                "al_len(M) when is_map(M) -> map_size(M);\n",
                "al_len(L) when is_list(L) -> length(L);\n",
                "al_len(B) when is_binary(B) -> byte_size(B).\n\n"
            ),
            "al_sub"(
                "al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};\n",
                "al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).\n\n"
            ),
            "al_nth"(
                "al_nth(I, L) when is_list(L), I >= 0 ->\n",
                "    case I < length(L) of\n",
                "        true -> lists:nth(I + 1, L);\n",
                "        false -> nil\n",
                "    end;\n",
                "al_nth(_, _) -> nil.\n\n"
            ),
            "al_cons"("al_cons(H, nil) -> [H];\n", "al_cons(H, T) -> [H | T].\n\n"),
            "al_car"("al_car([H | _]) -> H;\n", "al_car(_) -> nil.\n\n"),
            "al_cdr"("al_cdr([_ | T]) -> T;\n", "al_cdr(_) -> nil.\n\n"),
            "al_str"(
                "al_str(X) when is_integer(X) -> integer_to_list(X);\n",
                "al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);\n",
                "al_str(X) when is_atom(X) -> atom_to_list(X);\n",
                "al_str(X) when is_list(X) -> X;\n",
                "al_str(X) -> lists:flatten(io_lib:format(\"~p\", [X])).\n\n"
            ),
            "al_int"(
                "al_int(X) when is_integer(X) -> X;\n",
                "al_int(X) when is_float(X) -> trunc(X);\n",
                "al_int(S) when is_list(S) ->\n",
                "    case string:to_integer(string:trim(S, leading)) of\n",
                "        {N, _} when is_integer(N) -> N;\n",
                "        _ -> 0\n",
                "    end.\n\n"
            ),
            "al_f64"(
                "al_f64(X) when is_float(X) -> X;\n",
                "al_f64(X) when is_integer(X) ->\n",
                "    try float(X)\n",
                "    catch\n",
                "        error:badarg -> case X < 0 of true -> al_neg_inf; false -> al_inf end;\n",
                "        error:badarith -> case X < 0 of true -> al_neg_inf; false -> al_inf end\n",
                "    end;\n",
                "al_f64(S) when is_list(S) ->\n",
                "    case string:to_float(S) of\n",
                "        {F, _} when is_float(F) -> F;\n",
                "        _ -> al_f64(al_int(S))\n",
                "    end.\n\n"
            ),
            "al_f64_trunc"(
                "al_f64_trunc(X) when X == 0.0 -> X;\n",
                "al_f64_trunc(X) when X < 0.0 -> math:ceil(X);\n",
                "al_f64_trunc(X) -> math:floor(X).\n\n"
            ),
            "al_sym"("al_sym(S) when is_list(S) -> list_to_atom(S);\n", "al_sym(A) when is_atom(A) -> A.\n\n"),
            "al_vec_sum"(
                "al_vec_sum({al_vec, L}) -> lists:sum(L);\n",
                "al_vec_sum(L) when is_list(L) -> lists:sum(L).\n\n"
            ),
            "al_apply"("al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).\n\n"),
            "al_future"(
                "al_future(Thunk) ->\n",
                "    Ref = make_ref(),\n",
                "    Parent = self(),\n",
                "    spawn(fun() -> Parent ! {Ref, Thunk()} end),\n",
                "    {al_future, Ref}.\n\n"
            ),
            "al_force"("al_force({al_future, Ref}) ->\n", "    receive {Ref, Val} -> Val end.\n\n"),
            "al_try"(
                "al_try(Thunk) ->\n",
                "    try {al_vec, [ok, Thunk()]}\n",
                "    catch _:Reason -> {al_vec, [err, Reason]}\n",
                "    end.\n\n"
            ),
            "al_while"(
                "al_while(Cond, Body) ->\n",
                "    case Cond() of\n",
                "        true -> Body(), al_while(Cond, Body);\n",
                "        false -> nil\n",
                "    end.\n\n"
            ),
            "al_pairp"("al_pairp([_ | _]) -> true;\n", "al_pairp(_) -> false.\n\n"),
            "al_null"("al_null(nil) -> true;\n", "al_null([]) -> true;\n", "al_null(_) -> false.\n\n"),
            "al_vecp"("al_vecp({al_vec, _}) -> true;\n", "al_vecp(_) -> false.\n\n"),
            "al_futurep"("al_futurep({al_future, _}) -> true;\n", "al_futurep(_) -> false.\n\n")
        ))
    }
}

/// Render the parameter types of a trait method header for an Erlang callback comment.
pub fn xar_erl_trait_ptys(params: Val, env: Val, stbl: Val, tpset: Val, acc: XarStrlist) -> String {
    if (!pairp(params)) {
        string_join(reverse(acc), ", ")
    } else {
        let (_ps, has_ty, ty) = xar_split_typed_item(head(params));
        xar_erl_trait_ptys(tail(params), env, stbl, tpset, cons((if al_truthy(&(has_ty)) { xar_erl_render_type(ty, env, stbl, tpset) } else { "any()" }), acc))
    }
}

/// Emit one `-callback` comment per trait method, the Erlang reading of the contract each impl meets.
pub fn xar_erl_trait_callbacks(ms: Val, env: Val, stbl: Val, kw: Val, tpset: Val, acc: XarStrlist) -> String {
    if ms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let (mraw, params, has_ret, ret) = xar_trait_method_parts(head(ms));
        xar_erl_trait_callbacks(tail(ms), env, stbl, kw, tpset, cons(
            concat("% -callback ", xar_erl_flat_fn_name(mraw, xar_erl_env_curmod(env), kw, stbl), "(", xar_erl_trait_ptys(params, env, stbl, tpset, None), ") -> ", (if al_truthy(&(has_ret)) { xar_erl_render_type(ret, env, stbl, tpset) } else { "any()" }), ".\n"),
            acc
        ))
    }
}

/// Render a Wave-T9C trait in Erlang: a commented callback block with supertrait and default notes,
/// since the dispatch itself is resolved before any Erlang code exists.
pub fn xar_erl_render_trait(f: Val, env: Val, stbl: Val, doc: Val, annotate: Val) -> Val {
    if al_truthy(&(xar_t15_trait_p(f))) {
        xar_t15_erl_render_trait(f, env, stbl, doc, annotate)
    } else {
        let (traw, tyvar) = xar_trait_hdr(f);
        let kw = xar_erl_env_kw(env);
        let cm = xar_erl_env_curmod(env);
        let tkey = xar_resolve_trait_key_raw(traw, cm, xar_erl_env_aliases(env), xar_erl_env_unqual(env), stbl);
        let tbase = al_map_get_or(stbl, concat("__trait_pascal_", tkey), xar_trait_key_base(tkey, stbl));
        let tname = if ((!cm.is_none()) && (!(al_truthy(&(xar_erl_is_single_mod_p(cm, stbl)))))) {
            concat(xar_erl_mod_atom(cm, kw), "__", tbase)
        } else {
            tbase
        };
        let tpset = (if (tyvar == "") { None } else { xar_tparam_strs_to_set(vec![tyvar], HashMap::new()) });
        let stbl_tp = xar_stbl_with_tpset(stbl, tpset);
        let ann = (if al_truthy(&(annotate)) { xar_erl_annotate_line(f) } else { "" });
        concat(doc, ann, "% ", xar_sanitize_comment(xar_trait_note(tname), None), "\n", xar_t18b_trait_eff_comment(f, "% "), xar_erl_trait_supers_note(f, tname, stbl), xar_erl_trait_callbacks(xar_trait_methods(f), env, stbl_tp, kw, tpset, None), xar_erl_trait_defaults_note(f, kw, stbl), "\n")
    }
}

/// Comment recording a trait's supertraits: every impl of the trait also implements each of them.
pub fn xar_erl_trait_supers_note(f: Val, tname: String, stbl: Val) -> String {
    let sups = xar_map_list(
        xar_trait_super_raws(f),
        (|r| {
            al_map_get_or(stbl, concat("__trait_pascal_", string_downcase(r)), r)
        })
    );
    if sups.is_none() {
        ""
    } else {
        concat("% Supertraits: ", string_join(sups, ", "), " (every ", tname, " impl also implements each).\n")
    }
}

/// Comment marking a trait's default methods as optional callbacks and naming the shared default
/// function an impl that omits one falls back to.
pub fn xar_erl_trait_defaults_note(f: Val, kw: Val, stbl: Val) -> String {
    let ds = xar_trait_defaults(f);
    if ds.is_none() {
        ""
    } else {
        let (traw, _tv) = xar_trait_hdr(f);
        let tlow = string_downcase(traw);
        let arity = (|d| {
            (xar_proper_list_len(xar_strip_rest_marker(head(tail(tail(d))), None))).to_string()
        });
        let opts = xar_map_list(
            ds,
            (|d| {
                concat(xar_erl_flat_fn_name(head(tail(d)).to_string(), None, kw, stbl), "/", arity(d))
            })
        );
        let dfl = xar_map_list(
            ds,
            (|d| {
                concat(xar_erl_flat_fn_name(
                    (xar_trait_default_ref(f, string_downcase(head(tail(d)).to_string()))).to_string(),
                    None,
                    kw,
                    stbl
                ), "/", arity(d))
            })
        );
        concat("% -optional_callbacks([", string_join(opts, ", "), "]).\n", "% Defaults: an impl omitting a method falls back to ", string_join(dfl, ", "), ".\n")
    }
}

/// Append an Erlang first-element guard on `{al_vec, L}` containers so `(vec i64 4)` and
/// `(f64-vec 4)` stay disjoint regardless of impl declaration order.
pub fn xar_erl_vec_elem_guard(base: String, vn: String, elem: String) -> String {
    if (elem == "f64") {
        concat(base, ", (element(2, ", vn, ") =:= [] orelse is_float(hd(element(2, ", vn, "))))")
    } else if (elem == "i64") {
        concat(base, ", (element(2, ", vn, ") =:= [] orelse is_integer(hd(element(2, ", vn, "))))")
    } else if (elem == "bool") {
        concat(base, ", (element(2, ", vn, ") =:= [] orelse is_boolean(hd(element(2, ", vn, "))) orelse hd(element(2, ", vn, ")) =:= nil)")
    } else if (elem == "str") {
        concat(base, ", (element(2, ", vn, ") =:= [] orelse is_list(hd(element(2, ", vn, "))))")
    } else {
        base
    }
}

/// Resolve a concrete impl type head label (`point`, `color`, `m/color`) to its canonical struct or
/// ADT key in `stbl` using Erlang's module scope, aliases, and unqualified imports.
pub fn xar_erl_impl_resolve_tkey(tlab: String, env: Val, stbl: Val) -> Val {
    if (stbl.is_none() || (tlab.len() == 0)) {
        None
    } else {
        let n = tlab.len();
        let sl = xar_last_slash_loop(tlab, 0, n, -1);
        if ((sl > 0) && (al_wrap((sl + 1)) < n)) {
            let pfx = string_downcase((&tlab[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let meml = string_downcase((&tlab[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let al = (if env.is_none() { None } else { xar_erl_env_aliases(env) });
            let tm = (if al.is_none() { pfx } else { al_map_get_or(al, pfx, pfx) });
            let qk = concat(tm, "/", meml);
            if (stbl.contains_key(concat("__is_struct_", qk)) || stbl.contains_key(concat("__adt_vraws_", qk))) {
                qk
            } else {
                None
            }
        } else {
            let cm = (if env.is_none() { None } else { xar_erl_env_curmod(env) });
            let uq = (if env.is_none() { None } else { xar_erl_env_unqual(env) });
            let tm = (if uq.is_none() { None } else { uq.get(tlab) });
            let ck = (if cm.is_none() { None } else { concat(cm, "/", tlab) });
            let uk = (if tm.is_none() { None } else { concat(tm, "/", tlab) });
            if ((!ck.is_none()) &&
                (stbl.contains_key(concat("__is_struct_", ck)) || stbl.contains_key(concat("__adt_vraws_", ck)))) {
                ck
            } else if ((!uk.is_none()) &&
                (stbl.contains_key(concat("__is_struct_", uk)) || stbl.contains_key(concat("__adt_vraws_", uk)))) {
                uk
            } else if (stbl.contains_key(concat("__is_struct_", tlab)) ||
                stbl.contains_key(concat("__adt_vraws_", tlab))) {
                tlab
            } else {
                None
            }
        }
    }
}

/// Build `element(1, X) =:= <tag>` disjuncts for every variant of an Erlang ADT tuple guard.
pub fn xar_erl_adt_tag_checks(vraws: Val, vn: String, kw: Val, acc: Val) -> Val {
    if (!pairp(vraws)) {
        reverse(acc)
    } else {
        let tag = xar_erl_adt_tag(head(vraws), kw);
        xar_erl_adt_tag_checks(tail(vraws), vn, kw, cons(concat("element(1, ", vn, ") =:= ", tag), acc))
    }
}

/// Compute the Erlang record atom for a resolved struct key (`point` or `m/point`).
pub fn xar_erl_struct_key_atom(tkey: String, kw: Val, stbl: Val) -> String {
    let sl = xar_last_slash_loop(tkey, 0, tkey.len(), -1);
    if ((sl > 0) &&
        (al_wrap((sl + 1)) < tkey.len()) &&
        al_truthy(&(xar_mod_has_type_p(
            (&tkey[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
            (&tkey[al_wrap((sl + 1))..tkey.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
            stbl
        )))) {
        xar_erl_flat_fn_name(
            (&tkey[al_wrap((sl + 1))..tkey.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
            (&tkey[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
            kw,
            stbl
        )
    } else {
        xar_erl_flat_fn_name(tkey, None, kw, stbl)
    }
}

/// Erlang guard testing one impl's concrete type (including primitives, nil-inclusive booleans,
/// non-boolean symbols, structs, ADTs, `{al_vec, L}` vectors, and length-indexed vectors), or `""`
/// when the type has no cheap guard and becomes the catch-all.
pub fn xar_erl_type_guard(ty: Val, vn: String, env: Val, stbl: Val) -> String {
    let tlab = xar_ty_head_label(ty);
    let vlen = xar_ty_sized_len(ty);
    let elem = xar_ty_elem_head(ty);
    let kw = (if env.is_none() { None } else { xar_erl_env_kw(env) });
    let tkey = xar_erl_impl_resolve_tkey(tlab, env, stbl);
    let vraws = (if tkey.is_none() { None } else { stbl.get(concat("__adt_vraws_", tkey)) });
    let is_struct = ((!tkey.is_none()) && stbl.contains_key(concat("__is_struct_", tkey)));
    if al_truthy(&(xar_str_eq2(tlab, "i64", "int"))) {
        concat("is_integer(", vn, ")")
    } else if al_truthy(&(xar_str_eq2(tlab, "num", "number"))) {
        concat("is_number(", vn, ")")
    } else if (tlab == "f64") {
        concat("is_float(", vn, ")")
    } else if (tlab == "bool") {
        concat("(is_boolean(", vn, ") orelse ", vn, " =:= nil)")
    } else if ((tlab == "f64-vec") || (tlab == "f32-vec")) {
        let base = concat("is_tuple(", vn, "), tuple_size(", vn, ") =:= 2, element(1, ", vn, ") =:= al_vec, is_list(element(2, ", vn, "))");
        let lchk = (if (vlen >= 0) { concat(", length(element(2, ", vn, ")) =:= ", vlen.to_string()) } else { "" });
        xar_erl_vec_elem_guard(concat(base, lchk), vn, "f64")
    } else if ((tlab == "i64-vec") || (tlab == "i32-vec") || (tlab == "u8-vec")) {
        let base = concat("is_tuple(", vn, "), tuple_size(", vn, ") =:= 2, element(1, ", vn, ") =:= al_vec, is_list(element(2, ", vn, "))");
        let lchk = (if (vlen >= 0) { concat(", length(element(2, ", vn, ")) =:= ", vlen.to_string()) } else { "" });
        xar_erl_vec_elem_guard(concat(base, lchk), vn, "i64")
    } else if ((tlab == "vec") || (tlab == "pvec")) {
        let base = concat("is_tuple(", vn, "), tuple_size(", vn, ") =:= 2, element(1, ", vn, ") =:= al_vec, is_list(element(2, ", vn, "))");
        let lchk = (if (vlen >= 0) { concat(", length(element(2, ", vn, ")) =:= ", vlen.to_string()) } else { "" });
        xar_erl_vec_elem_guard(concat(base, lchk), vn, elem)
    } else if ((tlab == "str") || (tlab == "list")) {
        concat("is_list(", vn, ")")
    } else if (tlab == "sym") {
        concat("is_atom(", vn, ") andalso not is_boolean(", vn, ") andalso ", vn, " =/= nil")
    } else if (tlab == "map") {
        concat("is_map(", vn, ")")
    } else if al_truthy(&(is_struct)) {
        let rname = xar_erl_struct_key_atom(tkey, kw, stbl);
        concat("is_tuple(", vn, "), tuple_size(", vn, ") >= 1, element(1, ", vn, ") =:= ", rname)
    } else if (!vraws.is_none()) {
        let chks = xar_erl_adt_tag_checks(vraws, vn, kw, None);
        if chks.is_none() {
            ""
        } else if tail(chks).is_none() {
            concat("is_tuple(", vn, "), tuple_size(", vn, ") >= 1, ", head(chks))
        } else {
            concat("is_tuple(", vn, "), tuple_size(", vn, ") >= 1, (", string_join(chks, " orelse "), ")")
        }
    } else {
        ""
    }
}

/// Split Erlang impl records into those with a guard and those without, resolving each impl's target
/// type in its own module scope so the unguarded catch-all lands last.
pub fn xar_erl_split_guarded(recs: Val, vn: String, env: Val, stbl: Val, acc_g: Val, acc_u: Val) -> Val {
    if recs.is_none() {
        (reverse(acc_g), reverse(acc_u))
    } else {
        let rec = head(recs);
        let ienv = xar_erl_env_with_mod(env, xar_impl_rec_mod(rec), xar_impl_rec_al(rec), xar_impl_rec_uq(rec));
        let (_tr, ty) = xar_impl_hdr(xar_impl_rec_form(rec));
        if ((xar_erl_type_guard(ty, vn, ienv, stbl)).len() == 0) {
            xar_erl_split_guarded(tail(recs), vn, env, stbl, acc_g, cons(rec, acc_u))
        } else {
            xar_erl_split_guarded(tail(recs), vn, env, stbl, cons(rec, acc_g), acc_u)
        }
    }
}

/// Order Erlang dispatch impl records: every guarded clause first (a `num` impl after the `int`/`i64`/`f64`
/// impls it subsumes), then the single catch-all clause.
pub fn xar_erl_order_impls(recs: Val, vn: String, env: Val, stbl: Val) -> Val {
    let (g, u) = xar_erl_split_guarded(recs, vn, env, stbl, None, None);
    let g2 = xar_num_impls_last(
        g,
        (|r| {
            let (_tr, ty) = xar_impl_hdr(xar_impl_rec_form(r));
            xar_ty_head_label(ty)
        })
    );
    if u.is_none() {
        g2
    } else {
        xar_append_fast(g2, vec![head(u)])
    }
}

/// Erlang variable names of a parameter list, the arguments a dispatch clause threads through.
pub fn xar_erl_param_vars(params: Val, acc: XarStrlist) -> XarStrlist {
    if (!pairp(params)) {
        reverse(acc)
    } else {
        let (psym, _ht, _ty) = xar_split_typed_item(head(params));
        xar_erl_param_vars(tail(params), cons(xar_erl_var_base(psym.to_string()), acc))
    }
}

/// Emit the guarded clauses of an Erlang trait-method dispatcher, resolving each impl record's guard
/// and helper function in that impl's own module scope.
pub fn xar_erl_dispatch_clauses(nm: String, tkey: String, mlow: String, recs: Val, vars: XarStrlist, vn: String, env: Val, kw: Val, stbl: Val, acc: XarStrlist) -> String {
    if recs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let rec = head(recs);
        let f = xar_impl_rec_form(rec);
        let imod = xar_impl_rec_mod(rec);
        let ienv = xar_erl_env_with_mod(env, imod, xar_impl_rec_al(rec), xar_impl_rec_uq(rec));
        let (_traw, ty) = xar_impl_hdr(f);
        let last = tail(recs).is_none();
        let g = (if al_truthy(&(last)) { "" } else { xar_erl_type_guard(ty, vn, ienv, stbl) });
        let call = concat(xar_erl_flat_fn_name(concat(xar_impl_base_raw_in(tkey, imod, ty), "-", mlow), imod, kw, stbl), "(", string_join(vars, ", "), ")");
        let head_2 = concat(nm, "(", string_join(vars, ", "), ")", (if (g.len() == 0) { "" } else { concat(" when ", g) }), " ->\n    ", call, (if al_truthy(&(last)) { ".\n\n" } else { ";\n" }));
        xar_erl_dispatch_clauses(nm, tkey, mlow, tail(recs), vars, vn, env, kw, stbl, cons(head_2, acc))
    }
}

/// Render the Erlang dispatchers of a trait's multi-impl methods under the trait's declaring module.
pub fn xar_erl_trait_dispatchers(mlows: Val, tkey: String, recs: Val, env: Val, stbl: Val, acc: XarStrlist) -> String {
    if mlows.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let mlow = head(mlows);
        let tmod = xar_trait_key_mod(tkey, stbl);
        let kw = xar_erl_env_kw(env);
        let defs = xar_filter(
            recs,
            (|r| {
                xar_impl_has_member_p(xar_impl_rec_form(r), mlow)
            })
        );
        xar_erl_trait_dispatchers(tail(mlows), tkey, recs, env, stbl, if (defs.is_none() ||
                tail(defs).is_none() ||
                (!(al_truthy(&(xar_trait_owns_method_p(tkey, mlow, stbl)))))) {
            acc
        } else {
            {
                let d = head(xar_filter(
                    xar_impl_members(xar_impl_rec_form(head(defs))),
                    (|m| {
                        (string_downcase(xar_impl_member_name(m)) == mlow)
                    })
                ));
                let (params, _hr, _rt) = xar_def_sig_parts(d);
                let vars = xar_erl_param_vars(params, None);
                let didx = xar_trait_dispatch_idx(mlow, xar_trait_form_of(tkey, stbl));
                let vn = (if ((didx < 0) || (didx >= xar_proper_list_len(vars))) { "" } else { nth(didx, vars) });
                let ordered = (if (vn == "") { vec![head(defs)] } else { xar_erl_order_impls(defs, vn, env, stbl) });
                cons(
                    concat("% ", xar_sanitize_comment(
                        concat("Alien resolves trait method ", mlow, " statically; this view dispatches on the implementing argument."),
                        None
                    ), "\n", xar_erl_dispatch_clauses(xar_erl_flat_fn_name(mlow, tmod, kw, stbl), tkey, mlow, ordered, vars, (if (vn == "") { (if vars.is_none() { "X" } else { head(vars) }) } else { vn }), env, kw, stbl, None)),
                    acc
                )
            }
        })
    }
}

/// Render every definition one impl expands to with the ordinary Erlang function renderer.
pub fn xar_erl_render_impl_defs(ds: Val, env: Val, stbl: Val, annotate: Val, acc: XarStrlist) -> String {
    if ds.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xar_erl_render_impl_defs(tail(ds), env, stbl, annotate, cons(
            xar_erl_render_defun(head(ds), None, None, env, stbl, "", if al_truthy(&(annotate)) {
                (!(al_truthy(&(xar_erl_stub_def_p(head(ds), stbl)))))
            } else {
                None
            }),
            acc
        ))
    }
}

/// True when an expanded impl member is a synthesized default stub (named after one of its impl's
/// inherited defaults), which `--annotate` must not present as user source.
pub fn xar_erl_stub_def_p(d: Val, stbl: Val) -> bool {
    let nm = string_downcase(xar_impl_member_name(d));
    al_map_get_or((if stbl.is_none() { HashMap::new() } else { stbl }), concat("__stub_def_", nm), None)
}

/// Render a Wave-T9C impl in Erlang: the per-impl functions in their own module plus, at the trait's
/// last impl, the monomorphic forwarders under the trait's declaring module.
pub fn xar_erl_render_impl(f: Val, env: Val, stbl: Val, doc: Val, annotate: Val) -> Val {
    if al_truthy(&(xar_t15_impl_p(f, env, stbl))) {
        let cm = xar_erl_env_curmod(env);
        let tkey = xar_resolve_trait_key_raw(
            xar_t15_impl_trait(f).to_string(),
            cm,
            xar_erl_env_aliases(env),
            xar_erl_env_unqual(env),
            stbl
        );
        let recs = xar_trait_impl_recs(tkey, stbl);
        let ddisp = if al_truthy(&(xar_impl_is_last_rec_p(f, cm, recs))) {
            xar_t18b_erl_dyn_dispatchers(tkey, recs, env, stbl)
        } else {
            ""
        };
        concat(xar_t15_erl_render_impl(f, env, stbl, doc, annotate), ddisp)
    } else {
        let (traw, ty) = xar_impl_hdr(f);
        let cm = xar_erl_env_curmod(env);
        let kw = xar_erl_env_kw(env);
        let tkey = xar_resolve_trait_key_raw(traw, cm, xar_erl_env_aliases(env), xar_erl_env_unqual(env), stbl);
        let tmod = xar_trait_key_mod(tkey, stbl);
        let tbase = al_map_get_or(stbl, concat("__trait_pascal_", tkey), xar_trait_key_base(tkey, stbl));
        let tname = if ((!tmod.is_none()) && (!(al_truthy(&(xar_erl_is_single_mod_p(tmod, stbl)))))) {
            concat(xar_erl_mod_atom(tmod, kw), "__", tbase)
        } else {
            tbase
        };
        let recs = xar_trait_impl_recs(tkey, stbl);
        let impls = xar_trait_impls(tkey, stbl);
        let is_last = xar_impl_is_last_rec_p(f, cm, recs);
        let ann = (if al_truthy(&(annotate)) { xar_erl_annotate_line(f) } else { "" });
        let mems = xar_impl_renamed_members_in(f, tkey, cm);
        let fwds = (if al_truthy(&(is_last)) { xar_trait_forwarder_defs(tkey, stbl) } else { None });
        let fwd_env = xar_erl_env_with_mod(env, tmod, xar_erl_env_aliases(env), xar_erl_env_unqual(env));
        let disp = if al_truthy(&(is_last)) {
            xar_erl_trait_dispatchers(xar_trait_method_lows(xar_trait_form_of(tkey, stbl), impls), tkey, recs, env, stbl, None)
        } else {
            ""
        };
        let ddisp = (if al_truthy(&(is_last)) { xar_t18b_erl_dyn_dispatchers(tkey, recs, env, stbl) } else { "" });
        concat(doc, ann, "% ", xar_sanitize_comment(concat("Alien impl (", tname, " ", xar_ty_expr_label(ty), ")"), None), "\n", xar_erl_render_impl_defs(mems, env, stbl, annotate, None), xar_erl_render_impl_defs(fwds, fwd_env, stbl, annotate, None), disp, ddisp)
    }
}

/// Full Erlang rendering pipeline combining the Wave-T11 preparation, prescan, injective mangling,
/// single-module naming, records, functions, `al_toplevel/0`, and selective (and checked `num`) helpers.
pub fn xar_render_erl_program_docs(forms0: Val, annotate: Val, cases: Val, docs: Val) -> Val {
    let r = {
        let (forms, info) = xar_t11_prepare(forms0, "erl");
        let stats = xar_prescan_with_cases(forms, cases);
        let df = al_at(stats, 0);
        let st = al_at(stats, 1);
        let ef = al_at(stats, 2);
        let kw = xar_erl_build_mangle(forms, al_at(stats, 7));
        let smod = xar_erl_single_mod(forms);
        let stbl0 = map_put(al_at(stats, 7), "__kw_erl", kw);
        let stbl = (if smod.is_none() { stbl0 } else { map_put(stbl0, "__erl_single_mod", smod) });
        let mod_name = (if smod.is_none() { "alien_mod" } else { xar_erl_mod_atom(smod, kw) });
        let eff = xar_format_effects(stats);
        let banner = concat("% [Alien pure view (erlang) | ", df.to_string(), " fns, ", st.to_string(), " structs | ", ef.to_string(), " effectful]\n", (if eff.is_none() { "" } else { concat("% effects: ", eff, "\n") }));
        let (funs, vars, exps) = xar_erl_collect_funs_loop(
        forms,
        None,
        xar_mod_ctx_empty(None),
        kw,
        stbl,
        HashMap::new(),
        HashMap::new(),
        None,
        HashMap::new()
    );
        let env0 = xar_erl_env_make(
            HashMap::new(),
            HashMap::new(),
            kw,
            None,
            HashMap::new(),
            HashMap::new(),
            funs,
            vars
        );
        let (ta_entries, ta_seen) = xar_erl_collect_type_aliases_loop(forms, env0, stbl, "t:", 0, xar_erl_builtin_type_set(), HashMap::new(), None);
        let safe_keys = xar_erl_compute_safe_types(ta_entries, stbl, ta_seen);
        let (safe_pos, exp_types) = xar_erl_finalize_safe_types(ta_entries, safe_keys, HashMap::new(), None);
        let stbl2 = map_put(stbl, "__erl_safe_pos", safe_pos);
        let (rec_acc, type_acc, fn_acc, top_acc) = xar_erl_render_forms_loop(forms, env0, stbl2, docs, "t:", "t:", 0, annotate, None, None, None, None);
        let top_exprs = reverse(top_acc);
        let top_fn = if top_exprs.is_none() {
            ""
        } else {
            {
                let (tb, _u) = xar_erl_render_body(top_exprs, env0, stbl2, true, 1);
                concat("al_toplevel() ->\n    ", tb, ".\n\n")
            }
        };
        let exps_all = (if top_exprs.is_none() { exps } else { xar_append_fast(exps, vec!["al_toplevel/0"]) });
        let exp_type_line = if exp_types.is_none() {
            ""
        } else {
            concat("-export_type([", string_join(exp_types, ", "), "]).\n")
        };
        let mod_hdr = concat("-module(", mod_name, ").\n", if exps_all.is_none() {
            "-export([]).\n"
        } else {
            concat("-export([", string_join(exps_all, ", "), "]).\n")
        }, exp_type_line, "\n");
        let rec_str = bytes_concat(reverse(rec_acc));
        let type_str = bytes_concat(reverse(type_acc));
        let fn_str = concat(bytes_concat(reverse(fn_acc)), top_fn);
        let helper_str = concat(xar_erl_render_helpers(fn_str), xar_t11_erl_num_helpers(info), xar_t21_erl_prelude(fn_str));
        let out = xar_go_fix_utf8(concat(banner, mod_hdr, rec_str, type_str, fn_str, helper_str));
        vec![out, df, st, ef, xar_count_lines(out)]
    };
    (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3), al_at(r, 4))
}

/// Render parsed Alien forms to Erlang without raw-source docblocks.
pub fn xar_render_erl_program(forms: Val, annotate: Val, cases: Val) -> Val {
    xar_render_erl_program_docs(forms, annotate, cases, HashMap::new())
}

