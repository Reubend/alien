// [Alien pure view (rust) | 42 fns, 0 structs | 8 effectful]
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

/// Print CLI usage and option descriptions for alien-opt.
// !caps: !io
pub fn xao_print_help() -> Val {
    print("Alien Proof-Carrying E-Graph AST Optimizer");
    print("");
    print("Usage: alien-opt [options]");
    print("  --file <in.aln>                 Input Alien source file to optimize");
    print("  --out <out.aln>                 Output optimized Alien path (default: stdout)");
    print("  --lib-dir <dir>                 Module search root for (import ...) (repeatable)");
    print("  --emit-lean-proof <out.lean>    Emit kernel-checkable Lean 4 optimization certificate");
    print("  --laws <laws.aln>              Optional custom (law ...) / (bidi-law ...) file");
    print("  --iters <N>                     Max e-graph saturation iterations (default: 4)");
    print("  --node-cap <N>                  Max e-nodes per expression (default: 250)");
    print("  --stats                         Print OPT stats line");
    print("  --equiv-orig                    Output will be checked by alien-verify --equiv-orig: defer laws it does not model (literal map get)");
    print("  --list-builtin-laws             List built-in rewrite law names (one per line)");
    print("  --list-builtin-law-definitions  List exact built-in law definitions");
    print("  --self-test                     Run built-in verification & parity test suite");
    print("  --help, -h                      Show this help message");
    0
}

/// Serialize a compiled built-in law's patterns and guards for --list-builtin-law-definitions.
pub fn xao_law_definition(law: Val) -> Val {
    vec![
        xao_law_name(law),
        xao_law_bidi(law),
        xao_law_vars(law),
        xao_law_lhs(law),
        xao_law_rhs(law),
        xao_law_fwd_pure(law),
        xao_law_bwd_pure(law),
        xao_law_fwd_reqs(law),
        xao_law_bwd_reqs(law)
    ]
}

/// Print each built-in rewrite law's name or full compiled definition.
// !caps: !io
pub fn xao_print_builtin_laws_loop(laws: Val, definitions: Val) -> Val {
    if laws.is_none() {
        0
    } else {
        let law = head(laws);
        print(
            if al_truthy(&(definitions)) {
                format_sexp(xao_law_definition(law))
            } else {
                xao_law_name(law).to_string()
            }
        );
        xao_print_builtin_laws_loop(tail(laws), definitions)
    }
}

/// Entrypoint for --list-builtin-laws and --list-builtin-law-definitions.
// !caps: !io
pub fn xao_list_builtin_laws(definitions: Val) -> Val {
    xao_print_builtin_laws_loop(xao_builtin_laws(), definitions)
}

/// Construct the default CLI options map (iters=4, node-cap=250, lib-dirs=nil).
pub fn xao_default_opts() -> XaoOptsMap {
    map_put(map_put(map_put(HashMap::new(), "iters", 4), "node-cap", 250), "lib-dirs", None)
}

/// Consume a required string option value during CLI argument parsing.
pub fn xao_take_str(flag: String, rest: XaoStrList, opts: XaoOptsMap, key: String) -> (bool, Val) {
    if rest.is_none() {
        cons(None, concat("missing value for ", flag))
    } else {
        xao_parse_args_loop(tail(rest), map_put(opts, key, head(rest)))
    }
}

/// Consume a repeatable --lib-dir option value, preserving CLI order after reversing on use.
pub fn xao_take_lib_dir(flag: String, rest: XaoStrList, opts: XaoOptsMap) -> (bool, Val) {
    if rest.is_none() {
        cons(None, concat("missing value for ", flag))
    } else {
        let prev = opts.get("lib-dirs");
        xao_parse_args_loop(tail(rest), map_put(opts, "lib-dirs", cons(head(rest), prev)))
    }
}

/// Consume, parse, and range-check a required non-negative integer option value (0..1000000) during CLI argument parsing.
pub fn xao_take_uint(flag: String, rest: XaoStrList, opts: XaoOptsMap, key: String) -> (bool, Val) {
    if rest.is_none() {
        cons(None, concat("missing integer value for ", flag))
    } else {
        let val = xao_parse_uint(head(rest));
        if (val.is_none() || (val > 1000000)) {
            cons(
                None,
                concat("invalid non-negative integer for ", flag, " (expected 0..1000000): ", head(rest))
            )
        } else {
            xao_parse_args_loop(tail(rest), map_put(opts, key, val))
        }
    }
}

/// Parse alien-opt CLI flags and option arguments into an options map.
pub fn xao_parse_args_loop(args: XaoStrList, opts: XaoOptsMap) -> (bool, Val) {
    if args.is_none() {
        cons(true, opts)
    } else {
        let a = head(args);
        let rest = tail(args);
        if ((a == "--help") || (a == "-h")) {
            xao_parse_args_loop(rest, map_put(opts, "help", true))
        } else if (a == "--file") {
            xao_take_str(a, rest, opts, "file")
        } else if (a == "--out") {
            xao_take_str(a, rest, opts, "out")
        } else if (a == "--lib-dir") {
            xao_take_lib_dir(a, rest, opts)
        } else if (a == "--emit-lean-proof") {
            xao_take_str(a, rest, opts, "emit-lean-proof")
        } else if (a == "--laws") {
            xao_take_str(a, rest, opts, "laws")
        } else if (a == "--iters") {
            xao_take_uint(a, rest, opts, "iters")
        } else if (a == "--node-cap") {
            xao_take_uint(a, rest, opts, "node-cap")
        } else if (a == "--stats") {
            xao_parse_args_loop(rest, map_put(opts, "stats", true))
        } else if (a == "--equiv-orig") {
            xao_parse_args_loop(rest, map_put(opts, "equiv-orig", true))
        } else if (a == "--list-builtin-laws") {
            xao_parse_args_loop(rest, map_put(opts, "list-builtin-laws", true))
        } else if (a == "--list-builtin-law-definitions") {
            xao_parse_args_loop(rest, map_put(opts, "list-builtin-law-definitions", true))
        } else if (a == "--self-test-in") {
            xao_take_str(a, rest, opts, "self-test-in")
        } else if (a == "--self-test") {
            xao_parse_args_loop(rest, map_put(opts, "self-test", true))
        } else if (a == "--") {
            if rest.is_none() {
                cons(true, opts)
            } else {
                cons(None, concat("unexpected argument after --: ", head(rest)))
            }
        } else {
            cons(None, concat("unknown argument: ", a))
        }
    }
}

/// Record a macro name in unqualified, module-qualified, and alias-qualified forms for the macro-call guard.
pub fn xao_mg_add_macro(name: Symbol, mname: Val, alias: Val, m: XaoSymSet) -> XaoSymSet {
    let m1 = map_put(m, name, true);
    let m2 = if mname.is_none() {
        m1
    } else {
        map_put(m1, string_to_symbol(concat(mname, "/", name.to_string())), true)
    };
    if alias.is_none() {
        m2
    } else {
        map_put(m2, string_to_symbol(concat(alias, "/", name.to_string())), true)
    }
}

/// Collect all defmacro names defined directly or inside nested (module ...) forms.
pub fn xao_mg_collect(forms: Vec<Val>, mname: Val, alias: Val, m: XaoSymSet) -> XaoSymSet {
    if forms.is_none() {
        m
    } else {
        let f = head(forms);
        if (pairp(f) && al_eq(head(f), sym("defmacro")) && pairp(tail(f)) && symbolp(head(tail(f)))) {
            xao_mg_collect(tail(forms), mname, alias, xao_mg_add_macro(head(tail(f)), mname, alias, m))
        } else if (pairp(f) && al_eq(head(f), sym("module")) && al_truthy(&(xao_proper_list_p(f)))) {
            let subm = if (pairp(tail(f)) && symbolp(head(tail(f)))) {
                string_downcase(head(tail(f)).to_string())
            } else {
                mname
            };
            let sub_al = (if ((!mname.is_none()) && (subm == mname)) { alias } else { None });
            xao_mg_collect(tail(forms), mname, alias, xao_mg_collect(tail(tail(f)), subm, sub_al, m))
        } else {
            xao_mg_collect(tail(forms), mname, alias, m)
        }
    }
}

/// Collect defmacro names from an in-file `(module <target-mname> ...)` definition under both module and `:as` alias prefixes.
pub fn xao_mg_collect_in_file_mod(forms: Vec<Val>, target_mname: String, alias: Val, m: XaoSymSet) -> XaoSymSet {
    if forms.is_none() {
        m
    } else {
        let f = head(forms);
        if (pairp(f) &&
            al_eq(head(f), sym("module")) &&
            al_truthy(&(xao_proper_list_p(f))) &&
            pairp(tail(f)) &&
            symbolp(head(tail(f)))) {
            let subm = string_downcase(head(tail(f)).to_string());
            let m1 = if (subm == target_mname) {
                xao_mg_collect(tail(tail(f)), target_mname, alias, m)
            } else {
                xao_mg_collect_in_file_mod(tail(tail(f)), target_mname, alias, m)
            };
            xao_mg_collect_in_file_mod(tail(forms), target_mname, alias, m1)
        } else {
            xao_mg_collect_in_file_mod(tail(forms), target_mname, alias, m)
        }
    }
}

/// all (import ...) forms, recursing into (module ...) bodies
pub fn xao_mg_imports(forms: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        if (pairp(f) && al_eq(head(f), sym("import"))) {
            xao_mg_imports(tail(forms), cons(f, acc))
        } else if (pairp(f) && al_eq(head(f), sym("module")) && al_truthy(&(xao_proper_list_p(f)))) {
            xao_mg_imports(tail(forms), xao_mg_imports(tail(tail(f)), acc))
        } else {
            xao_mg_imports(tail(forms), acc)
        }
    }
}

/// Check whether an imported module name is already defined inside the current source file.
pub fn xao_mg_in_file_module_p(forms: Vec<Val>, mname: String) -> bool {
    if forms.is_none() {
        None
    } else {
        let f = head(forms);
        if (pairp(f) &&
            al_eq(head(f), sym("module")) &&
            al_truthy(&(xao_proper_list_p(f))) &&
            symbolp(head(tail(f)))) {
            if (string_downcase(head(tail(f)).to_string()) == mname) {
                true
            } else {
                al_or(
                    xao_mg_in_file_module_p(tail(tail(f)), mname),
                    || xao_mg_in_file_module_p(tail(forms), mname)
                )
            }
        } else {
            xao_mg_in_file_module_p(tail(forms), mname)
        }
    }
}

/// Return true if a string contains a '/' separator byte.
pub fn xao_str_has_slash(s: String) -> bool {
    xao_str_has_slash_loop(s, 0)
}

/// Byte-scan loop testing whether a string contains '/'.
pub fn xao_str_has_slash_loop(s: String, i: i64) -> bool {
    if (i >= s.len()) {
        None
    } else if (al_at(s, i) == 47) {
        true
    } else {
        xao_str_has_slash_loop(s, al_wrap((i + 1)))
    }
}

/// Probe candidate search roots in order for a validated module relative path, failing closed on stat I/O errors.
// !caps: (!fs-ro !try)
pub fn xao_mg_find_mod_in_roots(roots: XaoStrList, rel1: String, rel2: Val) -> Val {
    if roots.is_none() {
        None
    } else {
        let root = head(roots);
        let p1 = xao_path_join(root, rel1);
        let r1 = xao_mod_file_probe(p1);
        if al_eq(r1, sym("err")) {
            sym("err")
        } else if al_eq(r1, true) {
            p1
        } else if (!rel2.is_none()) {
            let p2 = xao_path_join(root, rel2);
            let r2 = xao_mod_file_probe(p2);
            if al_eq(r2, sym("err")) {
                sym("err")
            } else if al_eq(r2, true) {
                p2
            } else {
                xao_mg_find_mod_in_roots(tail(roots), rel1, rel2)
            }
        } else {
            xao_mg_find_mod_in_roots(tail(roots), rel1, rel2)
        }
    }
}

/// Locate an external module file across entry-dir and --lib-dir roots using dotted-to-path mapping.
// !caps: (!fs-ro !try)
pub fn xao_mg_find_mod_file(roots: XaoStrList, raw_name: String, mname: String) -> Val {
    let rel1 = xao_mod_name_to_relpath(raw_name);
    let rel2 = (if (raw_name == mname) { None } else { xao_mod_name_to_relpath(mname) });
    xao_mg_find_mod_in_roots(roots, rel1, rel2)
}

/// Collect exported type declarations from an external imported module file (wrapped or bare) into `mod-tdecls`, returning `(ok-p . updated-mod-tdecls)`.
// local
fn xao_collect_ext_mod_tdecls(ext_forms: Vec<Val>, mname: String, mod_tdecls: Val) -> Val {
    let ar = xao_collect_and_validate_aliases_with(ext_forms, HashMap::new(), mod_tdecls);
    if (al_at(ar, 0)).is_none() {
        cons(None, mod_tdecls)
    } else {
        let al = al_at(ar, 1);
        let mt1 = al_at(ar, 2);
        let seen = al_at(ar, 3);
        if al_truthy(&(xao_has_top_module_p(ext_forms, mname))) {
            cons(true, mt1)
        } else {
            let er = xao_collect_mod_body_exps(ext_forms, HashMap::new(), None);
            let exptm = xao_project_exported_tdecls_loop(map_keys(seen), al, head(er), tail(er), HashMap::new());
            cons(true, map_put(mt1, mname, exptm))
        }
    }
}

/// Read and parse one imported module file, reusing a parse already made in this resolution (the same path is
/// imported by many modules and the result depends only on the file): returns (vec ok-p forms pcache).
// local
// !caps: (!fs-ro !try)
fn xao_mg_read_module(path: String, pcache: Val) -> Vec<Val> {
    let hit = al_map_get_or(pcache, path, None);
    if (!hit.is_none()) {
        vec![true, hit, pcache]
    } else {
        let rd = xa_try(
            (|| {
                read_file(path)
            })
        );
        if (!(al_eq(al_at(rd, 0), sym("ok")))) {
            vec![None, None, pcache]
        } else {
            let pr = xao_parse_program_raw(al_at(rd, 1));
            if head(pr).is_none() {
                vec![None, None, pcache]
            } else {
                vec![true, tail(pr), map_put(pcache, path, tail(pr))]
            }
        }
    }
}

/// Resolve (import ...) declarations recursively across entry-dir and --lib-dir roots, returning macros, unresolved flag, exports, leaked top shadows, external strict flag, visited paths, exported module type declarations, and the module parse cache.
// local
// !caps: (!fs-ro !try)
fn xao_mg_import_loop_t(imps: Vec<Val>, forms: Vec<Val>, search_roots: XaoStrList, m: XaoSymSet, unres: bool, mod_exps: XaoModExports, ext_top: XaoShadowSet, ext_strict: bool, visited: XaoStrSet, mod_tdecls: Val, pc: Val) -> (XaoSymSet, bool, XaoModExports, XaoShadowSet, bool, XaoStrSet, Val, Val) {
    if imps.is_none() {
        (m, unres, mod_exps, ext_top, ext_strict, visited, mod_tdecls, pc)
    } else {
        let imp = head(imps);
        let raw_name = if (pairp(tail(imp)) && symbolp(head(tail(imp)))) {
            head(tail(imp)).to_string()
        } else {
            None
        };
        let mname = (if raw_name.is_none() { None } else { string_downcase(raw_name) });
        let opts = if ((!raw_name.is_none()) && al_truthy(&(xao_proper_list_p(imp)))) {
            xao_parse_import_opts_strict(tail(tail(imp)), None, None, None)
        } else {
            vec![None, None, None, None]
        };
        let opts_ok = al_at(opts, 0);
        let alias = al_at(opts, 1);
        if (raw_name.is_none() || opts_ok.is_none() || (!al_truthy(&(xao_valid_mod_name_p(raw_name))))) {
            xao_mg_import_loop_t(tail(imps), forms, search_roots, m, true, mod_exps, ext_top, ext_strict, visited, mod_tdecls, pc)
        } else if al_truthy(&(xao_mg_in_file_module_p(forms, mname))) {
            let m1 = xao_mg_collect_in_file_mod(forms, mname, alias, m);
            xao_mg_import_loop_t(tail(imps), forms, search_roots, m1, unres, mod_exps, ext_top, ext_strict, visited, mod_tdecls, pc)
        } else {
            let path = xao_mg_find_mod_file(search_roots, raw_name, mname);
            if (path.is_none() || al_eq(path, sym("err"))) {
                xao_mg_import_loop_t(tail(imps), forms, search_roots, m, true, mod_exps, ext_top, ext_strict, visited, mod_tdecls, pc)
            } else {
                let rm = xao_mg_read_module(path, pc);
                let pc1 = al_at(rm, 2);
                if (al_at(rm, 0)).is_none() {
                    xao_mg_import_loop_t(tail(imps), forms, search_roots, m, true, mod_exps, ext_top, ext_strict, visited, mod_tdecls, pc1)
                } else {
                    let ext_forms = al_at(rm, 1);
                    let m1 = xao_mg_collect(ext_forms, mname, alias, m);
                    if visited.contains_key(path) {
                        xao_mg_import_loop_t(tail(imps), forms, search_roots, m1, unres, mod_exps, ext_top, ext_strict, visited, mod_tdecls, pc1)
                    } else if (visited.len() >= 256) {
                        xao_mg_import_loop_t(tail(imps), forms, search_roots, m1, true, mod_exps, ext_top, ext_strict, visited, mod_tdecls, pc1)
                    } else {
                        let vis1 = map_put(visited, path, true);
                        let sub_imps = xao_mg_imports(ext_forms, None);
                        let (m2, unres2, me2, et2, es2, vis2, mt2, pc2) = xao_mg_import_loop_t(sub_imps, ext_forms, search_roots, m1, unres, mod_exps, ext_top, ext_strict, vis1, mod_tdecls, pc1);
                        let me3 = xao_collect_ext_mod_exports(ext_forms, mname, me2);
                        let sc_ext = xao_mg_scan_toplevel(ext_forms, es2, m2);
                        let mtr = xao_collect_ext_mod_tdecls(ext_forms, mname, mt2);
                        let es3 = al_or(head(sc_ext), || head(mtr).is_none());
                        let m3 = tail(sc_ext);
                        let et_local = xao_apply_imports_in_body(ext_forms, me3, xao_collect_top_shadow(ext_forms, HashMap::new()));
                        let et3 = xao_shadow_merge_op_only(et2, et_local);
                        xao_mg_import_loop_t(tail(imps), forms, search_roots, m3, unres2, me3, et3, es3, vis2, tail(mtr), pc2)
                    }
                }
            }
        }
    }
}

/// Stack-walk an expression to detect any list headed by a known macro name. Quoted data is walked too: `(quote ...)`
/// is also a case/cond/match clause or a binding named quote, and over-approximating only keeps more defs verbatim.
pub fn xao_mg_walk(stk: Vec<Val>, macros: Val) -> bool {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        if (!pairp(e)) {
            xao_mg_walk(tail(stk), macros)
        } else if (al_eq(head(e), sym("pack-dyn")) && pairp(tail(e))) {
            xao_mg_walk(xao_mg_push_elems(tail(tail(e)), tail(stk)), macros)
        } else if (symbolp(head(e)) && macros.contains_key(head(e))) {
            true
        } else {
            xao_mg_walk(xao_mg_push_elems(e, tail(stk)), macros)
        }
    }
}

/// Push proper list elements onto the macro-guard traversal stack.
pub fn xao_mg_push_elems(l: Val, stk: Vec<Val>) -> Vec<Val> {
    if pairp(l) {
        xao_mg_push_elems(tail(l), cons(head(l), stk))
    } else {
        stk
    }
}

/// Module form shape the optimizer recurses into (shared by the optimizer, the protect pass and the restore pass).
pub fn xao_opt_module_form_p(f: Val) -> bool {
    (
        pairp(f) &&
        (al_eq(head(f), sym("module")) && ((xao_proper_list_len(f) >= 2) && symbolp(head(tail(f)))))
    )
}

/// Trait declaration shape `(trait (TraitName tyvar ...) member-spec ...)` (Wave-T9C, and the Wave-T15 N-ary and
/// associated-type forms): recognized only so the form is kept verbatim and its method names shadow same-named
/// builtins. Any other `trait` form makes the guarded entry keep the whole program verbatim.
pub fn xao_opt_trait_form_p(f: Val) -> bool {
    xao_t15_trait_form_p(f)
}

/// Concrete impl shape `(impl (TraitName T1 ... Tn) member ...)` the optimizer recurses into (shared by the optimizer,
/// defun counting, the protect pass and the restore pass); each implemented type may be any type name, builtins
/// included, or a container application such as `(list i64)`. The Wave-T15 shared rule keeps it apart from the
/// parameterized shape.
pub fn xao_opt_impl_form_p(f: Val) -> bool {
    xao_t15_cimpl_form_p(f)
}

/// Recognize an implemented type in an impl header: a plain type name or a container application such as
/// `(list i64)` or `(pair a b)`, never an empty or non-symbol-headed form.
pub fn xao_impl_type_expr_ok_p(ty: Val) -> bool {
    al_or(
        xao_non_nil_sym_p(ty),
        || if pairp(ty) {
            if al_truthy(&(xao_proper_list_p(ty))) {
                (if pairp(tail(ty)) { xao_non_nil_sym_p(head(ty)) } else { None })
            } else {
                None
            }
        } else {
            None
        }
    )
}

/// Parameterized impl shape `(impl (a (b Trait ...) ...) (TraitName P1 ... Pn) member ...)`: the variable list (bare
/// or trait-bounded) precedes the applied head. Recognized so its members optimize like a plain impl's while the
/// variable list and head are reprinted verbatim; the Wave-T15 shared rule keeps it apart from the concrete shape.
pub fn xao_opt_param_impl_form_p(f: Val) -> bool {
    xao_t15_pimpl_form_p(f)
}

/// Member forms of a recognized impl block: a parameterized impl carries its constraint list and applied head type
/// before the members, a plain Wave-T9C impl only its `(Trait Type)` header.
pub fn xao_impl_member_forms(f: Val) -> Val {
    if al_truthy(&(xao_opt_param_impl_form_p(f))) {
        tail(tail(tail(f)))
    } else {
        tail(tail(f))
    }
}

/// Defun form shape the per-defun optimizer accepts, shared by the top-level branch, impl members and defun counting.
pub fn xao_opt_defun_form_p(f: Val) -> bool {
    if pairp(f) {
        if al_truthy(&(xao_defun_head_p(head(f)))) {
            if (xao_proper_list_len(f) >= 4) {
                if al_truthy(&(xao_fn_hdr_valid_p(head(tail(f))))) {
                    xao_proper_list_p(nth(2, f))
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

/// Def form the optimizer would rewrite whose tail mentions a known macro call, so it must be kept verbatim.
pub fn xao_mg_guarded_def_p(f: Val, macros: Val) -> bool {
    if pairp(f) {
        if al_truthy(&(xao_defun_head_p(head(f)))) {
            if (xao_proper_list_len(f) >= 4) {
                if al_truthy(&(xao_fn_hdr_valid_p(head(tail(f))))) {
                    if al_truthy(&(xao_proper_list_p(nth(2, f)))) {
                        xao_mg_walk(tail(tail(tail(f))), macros)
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

/// Swap each guarded def for a same-header placeholder with an atom body (never rewritten, still shadows its name);
/// returns (values forms count). Nothing in-band marks it: the restore pass matches forms by position.
pub fn xao_mg_protect_loop(forms: Vec<Val>, macros: Val, acc: Vec<Val>, n: i64) -> (Vec<Val>, i64) {
    if forms.is_none() {
        (reverse(acc), n)
    } else {
        let f = head(forms);
        if al_truthy(&(xao_opt_module_form_p(f))) {
            let (sub, n2) = xao_mg_protect_loop(tail(tail(f)), macros, None, n);
            xao_mg_protect_loop(tail(forms), macros, cons(cons(sym("module"), cons(head(tail(f)), sub)), acc), n2)
        } else if al_truthy(&(xao_opt_impl_form_p(f))) {
            let (sub, n2) = xao_mg_protect_loop(tail(tail(f)), macros, None, n);
            xao_mg_protect_loop(tail(forms), macros, cons(cons(sym("impl"), cons(head(tail(f)), sub)), acc), n2)
        } else if al_truthy(&(xao_opt_param_impl_form_p(f))) {
            let (sub, n2) = xao_mg_protect_loop(tail(tail(tail(f))), macros, None, n);
            xao_mg_protect_loop(tail(forms), macros, cons(cons(sym("impl"), cons(head(tail(f)), cons(nth(2, f), sub))), acc), n2)
        } else if al_truthy(&(xao_mg_guarded_def_p(f, macros))) {
            xao_mg_protect_loop(tail(forms), macros, cons(vec![head(f), head(tail(f)), nth(2, f), None], acc), al_wrap((n + 1)))
        } else {
            xao_mg_protect_loop(tail(forms), macros, cons(f, acc), n)
        }
    }
}

/// Walk original and optimized forms in lockstep (the optimizer keeps form count and order), putting every guarded
/// def back verbatim; returns (ok . forms), ok = nil on any shape mismatch so the caller can fail closed.
pub fn xao_mg_restore_loop(forms: Vec<Val>, oforms: Vec<Val>, macros: Val, acc: Vec<Val>) -> (bool, Val) {
    if forms.is_none() {
        if oforms.is_none() {
            cons(true, reverse(acc))
        } else {
            cons(None, None)
        }
    } else if (!pairp(oforms)) {
        cons(None, None)
    } else {
        let f = head(forms);
        let of = head(oforms);
        if al_truthy(&(xao_opt_module_form_p(f))) {
            if (pairp(of) &&
                al_eq(head(of), sym("module")) &&
                pairp(tail(of)) &&
                (head(tail(of)) == head(tail(f)))) {
                let sub = xao_mg_restore_loop(tail(tail(f)), tail(tail(of)), macros, None);
                if al_truthy(&(head(sub))) {
                    xao_mg_restore_loop(tail(forms), tail(oforms), macros, cons(cons(sym("module"), cons(head(tail(f)), tail(sub))), acc))
                } else {
                    sub
                }
            } else {
                cons(None, None)
            }
        } else if al_truthy(&(xao_opt_impl_form_p(f))) {
            if (pairp(of) &&
                al_eq(head(of), sym("impl")) &&
                pairp(tail(of)) &&
                (head(tail(of)) == head(tail(f)))) {
                let sub = xao_mg_restore_loop(tail(tail(f)), tail(tail(of)), macros, None);
                if al_truthy(&(head(sub))) {
                    xao_mg_restore_loop(tail(forms), tail(oforms), macros, cons(cons(sym("impl"), cons(head(tail(f)), tail(sub))), acc))
                } else {
                    sub
                }
            } else {
                cons(None, None)
            }
        } else if al_truthy(&(xao_opt_param_impl_form_p(f))) {
            if (pairp(of) &&
                al_eq(head(of), sym("impl")) &&
                (xao_proper_list_len(of) >= 3) &&
                (head(tail(of)) == head(tail(f))) &&
                (nth(2, of) == nth(2, f))) {
                let sub = xao_mg_restore_loop(tail(tail(tail(f))), tail(tail(tail(of))), macros, None);
                if al_truthy(&(head(sub))) {
                    xao_mg_restore_loop(tail(forms), tail(oforms), macros, cons(cons(sym("impl"), cons(head(tail(f)), cons(nth(2, f), tail(sub)))), acc))
                } else {
                    sub
                }
            } else {
                cons(None, None)
            }
        } else if al_truthy(&(xao_mg_guarded_def_p(f, macros))) {
            xao_mg_restore_loop(tail(forms), tail(oforms), macros, cons(f, acc))
        } else {
            xao_mg_restore_loop(tail(forms), tail(oforms), macros, cons(of, acc))
        }
    }
}

/// Top-level forms that can only define/declare something by themselves.  ANY other top-level form is a
/// macro call (or unknown form) that may itself generate defmacro/def forms alien-opt cannot see, so the whole file
/// then falls back to strict mode (every call head must be a core form/builtin or defined by a literal def here).
pub fn xao_mg_decl_head_p(hd: Symbol) -> bool {
    al_or(
        xao_defun_head_p(hd),
        || (
            al_eq(hd, sym("defmacro")) ||
            (
                al_eq(hd, sym("defstruct")) ||
                (
                    al_eq(hd, sym("struct")) ||
                    (
                        al_eq(hd, sym("data")) ||
                        (
                            al_eq(hd, sym("newtype")) ||
                            (
                                al_eq(hd, sym("type")) ||
                                (
                                    al_eq(hd, sym("module")) ||
                                    (
                                        al_eq(hd, sym("import")) ||
                                        (al_eq(hd, sym("export")) || (al_eq(hd, sym("trait")) || al_eq(hd, sym("impl"))))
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

/// Test whether a form mentions a given symbol anywhere in its tree, vectors included (used to spot macro-generating
/// macros).
pub fn xao_mg_mentions_p(stk: Vec<Val>, sym_2: Symbol) -> bool {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        if pairp(e) {
            xao_mg_mentions_p(cons(head(e), cons(tail(e), tail(stk))), sym_2)
        } else if vecp(e) {
            xao_mg_mentions_p(xao_push_vec_elems(e, al_wrap((e.len() - 1)), tail(stk)), sym_2)
        } else if al_eq(e, sym_2) {
            true
        } else {
            xao_mg_mentions_p(tail(stk), sym_2)
        }
    }
}

/// Every symbol atom under the forms, vectors included (an unquote inside a quasiquoted #(...) is code), is a possible
/// generated macro name.
pub fn xao_mg_add_atoms(stk: Vec<Val>, m: XaoSymSet) -> XaoSymSet {
    if stk.is_none() {
        m
    } else {
        let e = head(stk);
        if pairp(e) {
            xao_mg_add_atoms(cons(head(e), cons(tail(e), tail(stk))), m)
        } else if vecp(e) {
            xao_mg_add_atoms(xao_push_vec_elems(e, al_wrap((e.len() - 1)), tail(stk)), m)
        } else if (symbolp(e) && (!e.is_none())) {
            xao_mg_add_atoms(tail(stk), map_put(m, e, true))
        } else {
            xao_mg_add_atoms(tail(stk), m)
        }
    }
}

/// Returns (cons strict-p macro-map). A form headed by a known macro is a macro call even when its name is a declaration
/// keyword the compiler does not reserve for macros (`type`), so it makes the file strict.
pub fn xao_mg_scan_toplevel(forms: Vec<Val>, strict: bool, m: XaoSymSet) -> (bool, XaoSymSet) {
    if forms.is_none() {
        cons(strict, m)
    } else {
        let f = head(forms);
        if (!pairp(f)) {
            xao_mg_scan_toplevel(tail(forms), strict, m)
        } else if (symbolp(head(f)) && al_eq(head(f), sym("module")) && al_truthy(&(xao_proper_list_p(f)))) {
            let r = xao_mg_scan_toplevel(tail(tail(f)), strict, m);
            xao_mg_scan_toplevel(tail(forms), head(r), tail(r))
        } else if (symbolp(head(f)) &&
            al_eq(head(f), sym("impl")) &&
            (!m.contains_key(head(f))) &&
            al_truthy(&(xao_proper_list_p(f)))) {
            let r = xao_mg_scan_toplevel(xao_t15_drop_assoc_bindings(xao_impl_member_forms(f)), strict, m);
            xao_mg_scan_toplevel(tail(forms), head(r), tail(r))
        } else if (symbolp(head(f)) && al_truthy(&(xao_mg_decl_head_p(head(f)))) && (!m.contains_key(head(f)))) {
            xao_mg_scan_toplevel(tail(forms), if al_truthy(&(strict)) {
                strict
            } else {
                if al_eq(head(f), sym("defmacro")) {
                    xao_mg_mentions_p(vec![tail(f)], sym("defmacro"))
                } else {
                    None
                }
            }, m)
        } else {
            xao_mg_scan_toplevel(tail(forms), true, xao_mg_add_atoms(vec![f], m))
        }
    }
}

/// Iterative O(1)-stack check whether `(module ...)` nesting exceeds max-depth (fail-closed guard against O(D^3) nested-module DoS).
// local
fn xao_mod_depth_work(stk: Vec<(Vec<Val>, i64)>, max_d: i64) -> bool {
    if stk.is_none() {
        None
    } else {
        let it = head(stk);
        let forms = head(it);
        let d = tail(it);
        let rest = tail(stk);
        if (!pairp(forms)) {
            xao_mod_depth_work(rest, max_d)
        } else {
            let f = head(forms);
            let tail_2 = tail(forms);
            if (pairp(f) &&
                al_eq(head(f), sym("module")) &&
                pairp(tail(f)) &&
                al_truthy(&(xao_proper_list_p(f)))) {
                if (d >= max_d) {
                    true
                } else {
                    xao_mod_depth_work(cons(
                        cons(tail(tail(f)), al_wrap((d + 1))),
                        (if pairp(tail_2) { cons(cons(tail_2, d), rest) } else { rest })
                    ), max_d)
                }
            } else {
                xao_mod_depth_work((if pairp(tail_2) { cons(cons(tail_2, d), rest) } else { rest }), max_d)
            }
        }
    }
}

/// True when any `(module ...)` chain in `forms` nests deeper than 16 levels.
pub fn xao_mod_depth_exceeded_p(forms: Vec<Val>) -> bool {
    xao_mod_depth_work(vec![cons(forms, 0)], 16)
}

/// Iterative O(1)-stack defun counter across top-level, module, and impl forms (avoids stack overflow on deep nesting).
// local
fn xao_count_defuns_work(stk: Vec<Vec<Val>>, acc: i64) -> i64 {
    if stk.is_none() {
        acc
    } else {
        let forms = head(stk);
        let rest = tail(stk);
        if (!pairp(forms)) {
            xao_count_defuns_work(rest, acc)
        } else {
            let f = head(forms);
            let tail_2 = tail(forms);
            let r1 = (if pairp(tail_2) { cons(tail_2, rest) } else { rest });
            if (pairp(f) &&
                al_eq(head(f), sym("module")) &&
                (xao_proper_list_len(f) >= 2) &&
                symbolp(head(tail(f)))) {
                xao_count_defuns_work(cons(tail(tail(f)), r1), acc)
            } else if al_truthy(&(xao_opt_impl_form_p(f))) {
                xao_count_defuns_work(cons(tail(tail(f)), r1), acc)
            } else if al_truthy(&(xao_opt_param_impl_form_p(f))) {
                xao_count_defuns_work(cons(tail(tail(tail(f))), r1), acc)
            } else if al_truthy(&(xao_opt_defun_form_p(f))) {
                xao_count_defuns_work(r1, al_wrap((acc + 1)))
            } else {
                xao_count_defuns_work(r1, acc)
            }
        }
    }
}

/// Count valid defun forms at top level and inside modules and impls, parameterized impls included (for fail-closed
/// stats when imports are unresolved).
pub fn xao_count_defuns(forms: Vec<Val>, acc: i64) -> i64 {
    xao_count_defuns_work(vec![forms], acc)
}

/// Resolve imports across dir and repeatable lib-dirs once for the guard and the ->> check:
/// #(macros unresolved-p mod-exports ext-top-shadow ext-strict-p mod-tdecls).
/// Fails closed in O(N) time and O(1) stack if `(module ...)` nesting exceeds 16 levels.
// !caps: (!fs-ro !try)
pub fn xao_mg_resolve(forms: Vec<Val>, dir: String, lib_dirs: XaoStrList) -> Vec<Val> {
    if al_truthy(&(xao_mod_depth_exceeded_p(forms))) {
        vec![HashMap::new(), true, HashMap::new(), HashMap::new(), true, HashMap::new()]
    } else {
        let m0 = xao_mg_collect(forms, None, None, HashMap::new());
        let me0 = xao_collect_mod_exports_with_imps(forms, xao_collect_mod_exports(forms, HashMap::new()));
        let (m1, unres, mod_exps, ext_top, ext_strict, _vis, mod_tdecls, _pc) = xao_mg_import_loop_t(xao_mg_imports(forms, None), forms, cons(dir, lib_dirs), m0, None, me0, HashMap::new(), None, HashMap::new(), HashMap::new(), HashMap::new());
        vec![m1, unres, mod_exps, ext_top, ext_strict, mod_tdecls]
    }
}

