// [Alien pure view (rust) | 20 fns, 0 structs | 12 effectful]
// effects: sys-exec=1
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

/// Fail-closed result: every form kept verbatim, defuns counted, rewritten=0 verified=0, no Lean certificate records.
pub fn xao_guard_keep_all(forms: Vec<Val>) -> Val {
    let n = xao_prog_ast_size(forms);
    (forms, vec![xao_count_defuns(forms, 0), 0, 0, n, n, 0], None)
}

/// Guarded optimizer over a precomputed resolution with the literal-get law on outside the certifying modes.
pub fn xao_optimize_program_guarded_res(forms: Vec<Val>, laws: Val, max_iters: i64, node_cap: i64, require_lean_cert: bool, res: Vec<Val>) -> Val {
    xao_optimize_program_guarded_res_lg(forms, laws, max_iters, node_cap, require_lean_cert, res, (!al_truthy(&(require_lean_cert))))
}

/// Guarded optimizer over a precomputed resolution. Fails closed (nothing rewritten) on an unresolved import, on a
/// trait or impl it cannot read or a reserved space-led declaration (Wave-T15), or when a top-level macro call or
/// macro-generating macro (here or in an imported file) may define, or shadow, any built-in; otherwise defs that call
/// known macros are kept verbatim and restored by position. `litget` switches the literal-get law.
pub fn xao_optimize_program_guarded_res_lg(forms: Vec<Val>, laws: Val, max_iters: i64, node_cap: i64, require_lean_cert: bool, res: Vec<Val>, litget: bool) -> Val {
    if (al_truthy(&(al_at(res, 1))) ||
        al_truthy(&(al_at(res, 4))) ||
        al_truthy(&(xao_mod_depth_exceeded_p(forms))) ||
        al_truthy(&(xao_t15_unsafe_forms_p(forms)))) {
        xao_guard_keep_all(forms)
    } else {
        let sc = xao_mg_scan_toplevel(forms, None, al_at(res, 0));
        let macros = tail(sc);
        if al_truthy(&(head(sc))) {
            xao_guard_keep_all(forms)
        } else {
            let mod_exps1 = xao_collect_mod_exports_with_imps(forms, al_at(res, 2));
            let mod_tdecls = (if (res.len() > 5) { al_at(res, 5) } else { HashMap::new() });
            let shadow = xao_shadow_merge(al_at(res, 3), xao_collect_top_shadow(forms, HashMap::new()));
            if (macros.len() == 0) {
                xao_optimize_program_cert_with_shadow_ex_tl(
                    forms,
                    laws,
                    max_iters,
                    node_cap,
                    require_lean_cert,
                    shadow,
                    mod_exps1,
                    mod_tdecls,
                    litget
                )
            } else {
                let (pforms, n) = xao_mg_protect_loop(forms, macros, None, 0);
                if (n == 0) {
                    xao_optimize_program_cert_with_shadow_ex_tl(
                        forms,
                        laws,
                        max_iters,
                        node_cap,
                        require_lean_cert,
                        shadow,
                        mod_exps1,
                        mod_tdecls,
                        litget
                    )
                } else {
                    let (oforms, sv, crecs) = xao_optimize_program_cert_with_shadow_ex_tl(
    pforms,
    laws,
    max_iters,
    node_cap,
    require_lean_cert,
    shadow,
    mod_exps1,
    mod_tdecls,
    litget
);
                    let rr = xao_mg_restore_loop(forms, oforms, macros, None);
                    if head(rr).is_none() {
                        xao_guard_keep_all(forms)
                    } else {
                        let rforms = tail(rr);
                        let onodes = xao_prog_ast_size(forms);
                        let nnodes = (if (al_at(sv, 1) == 0) { onodes } else { xao_prog_ast_size(rforms) });
                        (rforms, vec![al_at(sv, 0), al_at(sv, 1), al_at(sv, 2), onodes, nnodes, al_at(sv, 5)], crecs)
                    }
                }
            }
        }
    }
}

/// Guarded optimizer resolving imports across dir and repeatable lib-dirs, failing closed on any unresolved or malformed import.
// !caps: (!fs-ro !try)
pub fn xao_optimize_program_guarded_ex(forms: Vec<Val>, laws: Val, max_iters: i64, node_cap: i64, require_lean_cert: bool, dir: String, lib_dirs: XaoStrList) -> Val {
    xao_optimize_program_guarded_res(forms, laws, max_iters, node_cap, require_lean_cert, xao_mg_resolve(forms, dir, lib_dirs))
}

/// Protect, optimize, and restore using entry directory dir with no additional --lib-dir search roots.
// !caps: (!fs-ro !try)
pub fn xao_optimize_program_guarded(forms: Vec<Val>, laws: Val, max_iters: i64, node_cap: i64, require_lean_cert: bool, dir: String) -> Val {
    xao_optimize_program_guarded_ex(forms, laws, max_iters, node_cap, require_lean_cert, dir, None)
}

/// one stderr note per custom law (not a built-in) that the differential check cannot evaluate
// !caps: (!io !fs)
pub fn xao_law_notes_loop(laws: Vec<Vec<Val>>, bmap: XaoSymSet) -> Val {
    if laws.is_none() {
        None
    } else {
        if bmap.contains_key(xao_law_name(head(laws))) {
            None;
        } else {
            xao_law_unchecked_note(head(laws));
        }
        xao_law_notes_loop(tail(laws), bmap)
    }
}

/// Format the single-line OPT summary showing defun, rewrite, verified, custom, AST-node, and timing stats.
pub fn xao_format_stats(dcnt: i64, rcnt: i64, vcnt: i64, ucnt: i64, custom: bool, onodes: i64, nnodes: i64, ms: i64) -> String {
    concat("OPT defuns=", dcnt.to_string(), " rewritten=", rcnt.to_string(), " verified=", vcnt.to_string(), (if al_truthy(&(custom)) { concat(" unverified_custom=", ucnt.to_string()) } else { "" }), " orig_nodes=", onodes.to_string(), " opt_nodes=", nnodes.to_string(), " ms=", ms.to_string())
}

/// CLI reader: parse a file, resolve its imports once, then reject dotted code and malformed ->> outside known
/// macro-call arguments (precise unless the guard keeps the program verbatim); returns (t . #(forms res)) or (nil . msg).
// !caps: (!fs-ro !try)
pub fn xao_parse_program_file(in_path: String, lib_dirs: XaoStrList) -> (bool, Val) {
    let rd = xa_try(
        (|| {
            read_file(in_path)
        })
    );
    if (!(al_eq(al_at(rd, 0), sym("ok")))) {
        cons(None, concat("cannot read file: ", in_path))
    } else {
        let src = al_at(rd, 1);
        let r = xao_parse_program_raw(src);
        if head(r).is_none() {
            cons(None, concat("parse error in ", in_path, ": ", tail(r)))
        } else {
            let forms = tail(r);
            let res = xao_mg_resolve(forms, xao_dirname(in_path), lib_dirs);
            let err = xao_check_res(forms, src, res);
            if err.is_none() {
                cons(true, vec![forms, res])
            } else {
                cons(None, concat("parse error in ", in_path, ": ", err))
            }
        }
    }
}

/// Return true when `p` contains ASCII control bytes unsafe in file paths.
// local
fn xao_path_bad_ctrl_p(p: String, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let c = al_at(p, i);
        ((c < 32) || (c == 127))
    })) {
        true
    } else {
        xao_path_bad_ctrl_p(p, al_wrap((i + 1)), n)
    }
}

/// Strip trailing slashes from a path while preserving `"/"`.
// local
fn xao_strip_slashes(p: String, n: i64) -> String {
    if ((n > 1) && (al_at(p, al_wrap((n - 1))) == 47)) {
        xao_strip_slashes(p, al_wrap((n - 1)))
    } else {
        (&p[0..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Walk every prefix component of `p` via `sys-lstat` and return the first symlinked prefix, or nil.
// local
// !caps: (!fs-ro !try)
fn xao_out_symlink_hit_loop(p: String, i: i64, n: i64) -> Val {
    if (i > n) {
        None
    } else if ((i < n) && (!(al_at(p, i) == 47))) {
        xao_out_symlink_hit_loop(p, al_wrap((i + 1)), n)
    } else {
        let pfx = (&p[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if ((pfx.len() == 0) || (pfx == ".") || (pfx == "..")) {
            xao_out_symlink_hit_loop(p, al_wrap((i + 1)), n)
        } else {
            let lr = xa_try(
                (|| {
                    sys_lstat(pfx)
                })
            );
            let st = (if (vecp(lr) && al_eq(al_at(lr, 0), sym("ok"))) { al_at(lr, 1) } else { None });
            if ((!st.is_none()) && ((nth(2, st) & 61440) == 40960)) {
                pfx
            } else {
                xao_out_symlink_hit_loop(p, al_wrap((i + 1)), n)
            }
        }
    }
}

/// Validate an output path (`--out` or `--emit-lean-proof`) against control bytes, symlinks, directories, and non-regular files (e.g. FIFOs).
// local
// !caps: (!fs-ro !try)
fn xao_validate_out_path(flag: String, out_path: Val) -> Val {
    if out_path.is_none() {
        None
    } else if ((out_path.len() == 0) || al_truthy(&(xao_path_bad_ctrl_p(out_path, 0, out_path.len())))) {
        concat("invalid ", flag, " path: ", out_path)
    } else {
        let p = xao_strip_slashes(out_path, out_path.len());
        let shit = xao_out_symlink_hit_loop(p, (if ((p.len() > 0) && (al_at(p, 0) == 47)) { 1 } else { 0 }), p.len());
        if (!shit.is_none()) {
            concat("Security error: refusing symlinked ", flag, " path: ", shit)
        } else {
            let sr = xa_try(
                (|| {
                    sys_stat(out_path)
                })
            );
            let st = (if (vecp(sr) && al_eq(al_at(sr, 0), sym("ok"))) { al_at(sr, 1) } else { None });
            if st.is_none() {
                None
            } else if al_truthy(&(nth(3, st))) {
                concat(flag, " path is a directory: ", out_path)
            } else if ((!((nth(2, st) & 61440) == 32768)) && (!(out_path == "/dev/null"))) {
                concat(flag, " path is not a regular file: ", out_path)
            } else {
                None
            }
        }
    }
}

/// Lexically normalize path `p`, collapsing repeated `/`, `.`, and `..` segments for non-existent path alias detection.
// local
fn xao_norm_path_loop(p: String, i: i64, n: i64, seg_start: i64, abs_p: bool, acc: Vec<String>) -> Vec<String> {
    if (i > n) {
        reverse(acc)
    } else if ((i < n) && (!(al_at(p, i) == 47))) {
        xao_norm_path_loop(p, al_wrap((i + 1)), n, seg_start, abs_p, acc)
    } else {
        let seg = (&p[seg_start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        xao_norm_path_loop(p, al_wrap((i + 1)), n, al_wrap((i + 1)), abs_p, (if ((seg.len() == 0) || (seg == ".")) { acc } else { (if (seg == "..") { (if (pairp(acc) && (!(head(acc) == ".."))) { tail(acc) } else { (if al_truthy(&(abs_p)) { acc } else { cons("..", acc) }) }) } else { cons(seg, acc) }) }))
    }
}

/// Return a canonically formatted lexical path (anchored at CWD when relative) for comparing output paths before either exists.
// local
// !caps: (!fs-ro !try)
fn xao_norm_path(p: String) -> String {
    let raw_abs = ((p.len() > 0) && (al_at(p, 0) == 47));
    let cr = if al_truthy(&(raw_abs)) {
        None
    } else {
        xa_try(
            (|| {
                sys_getcwd()
            })
        )
    };
    let cwd = if (vecp(cr) &&
            al_eq(al_at(cr, 0), sym("ok")) &&
            stringp(al_at(cr, 1)) &&
            ((al_at(cr, 1)).len() > 0) &&
            (al_at(al_at(cr, 1), 0) == 47)) {
        al_at(cr, 1)
    } else {
        None
    };
    let full = (if ((!al_truthy(&(raw_abs))) && (!cwd.is_none())) { concat(cwd, "/", p) } else { p });
    let abs_p = (if al_truthy(&(raw_abs)) { raw_abs } else { (!cwd.is_none()) });
    let segs = xao_norm_path_loop(full, 0, full.len(), 0, abs_p, None);
    let joined = string_join(segs, "/");
    if al_truthy(&(abs_p)) {
        concat("/", joined)
    } else if (joined.len() == 0) {
        "."
    } else {
        joined
    }
}

/// Return true when two paths alias each other (lexically after normalization, or same existing inode via `-ef`).
// local
// !caps: (!fs-ro !exec !try)
fn xao_same_file_p(a: String, b: String) -> bool {
    if (xao_norm_path(a) == xao_norm_path(b)) {
        true
    } else {
        let ra = xa_try(
            (|| {
                sys_stat(a)
            })
        );
        let rb = xa_try(
            (|| {
                sys_stat(b)
            })
        );
        let sa = (if (vecp(ra) && al_eq(al_at(ra, 0), sym("ok"))) { al_at(ra, 1) } else { None });
        let sb = (if (vecp(rb) && al_eq(al_at(rb, 0), sym("ok"))) { al_at(rb, 1) } else { None });
        if (sa.is_none() || sb.is_none()) {
            None
        } else if ((!(nth(0, sa) == nth(0, sb))) ||
            (!(nth(1, sa) == nth(1, sb))) ||
            (!(nth(2, sa) == nth(2, sb)))) {
            None
        } else {
            (head(sys_exec(vec!["/bin/sh", "-c", "[ \"$1\" -ef \"$2\" ]", "_", a, b], "")) == 0)
        }
    }
}

/// Refuse output paths that alias the input file, the custom laws file, or each other.
// local
// !caps: (!fs-ro !exec !try)
fn xao_validate_out_aliases(out_path: Val, lean_proof_path: Val, in_path: Val, laws_path: Val) -> Val {
    if ((!out_path.is_none()) &&
        (!in_path.is_none()) &&
        al_truthy(&(xao_same_file_p(out_path, in_path)))) {
        concat("refusing to overwrite input file: ", out_path)
    } else if ((!lean_proof_path.is_none()) &&
        (!in_path.is_none()) &&
        al_truthy(&(xao_same_file_p(lean_proof_path, in_path)))) {
        concat("refusing to overwrite input file: ", lean_proof_path)
    } else if ((!out_path.is_none()) &&
        (!laws_path.is_none()) &&
        al_truthy(&(xao_same_file_p(out_path, laws_path)))) {
        concat("refusing to overwrite laws file: ", out_path)
    } else if ((!lean_proof_path.is_none()) &&
        (!laws_path.is_none()) &&
        al_truthy(&(xao_same_file_p(lean_proof_path, laws_path)))) {
        concat("refusing to overwrite laws file: ", lean_proof_path)
    } else if ((!out_path.is_none()) &&
        (!lean_proof_path.is_none()) &&
        al_truthy(&(xao_same_file_p(out_path, lean_proof_path)))) {
        concat("--out and --emit-lean-proof must not refer to the same file: ", out_path)
    } else {
        None
    }
}

/// Safely write `text` to `out-path` under `xa-try`, returning nil on success or an error message string.
// local
// !caps: (!fs !try)
fn xao_safe_write_file(out_path: String, text: String) -> Val {
    let wr = xa_try(
        (|| {
            write_file(out_path, text)
        })
    );
    if (vecp(wr) && al_eq(al_at(wr, 0), sym("ok"))) {
        None
    } else {
        concat("cannot write output file: ", out_path)
    }
}

/// Driver for --file mode: load laws, parse program, run guarded optimization, emit Lean cert, write output and stats.
// !caps: (!io !fs !exec !try)
pub fn xao_run_optimize_file(opts: XaoOptsMap) -> i64 {
    let in_path = opts.get("file");
    let laws_path = opts.get("laws");
    let lean_proof_path = opts.get("emit-lean-proof");
    let out_path = opts.get("out");
    let lib_dirs = reverse(opts.get("lib-dirs"));
    let lib_err = xao_validate_lib_dirs(lib_dirs);
    let out_err = al_or(
        xao_validate_out_path("--out", out_path),
        || al_or(
            xao_validate_out_path("--emit-lean-proof", lean_proof_path),
            || xao_validate_out_aliases(out_path, lean_proof_path, in_path, laws_path)
        )
    );
    if in_path.is_none() {
        xao_err("missing --file <in.aln> (or pass --self-test / --list-builtin-laws / --help)")
    } else if (!lib_err.is_none()) {
        xao_err(lib_err)
    } else if (!out_err.is_none()) {
        xao_err(out_err)
    } else if ((!laws_path.is_none()) && (!lean_proof_path.is_none())) {
        xao_err("--laws cannot be combined with --emit-lean-proof: custom uncertified laws cannot be emitted into a Lean 4 certificate")
    } else if (!al_truthy(&(xao_mod_file_p(in_path)))) {
        xao_err(concat("input file not found: ", in_path))
    } else {
        let t0 = sys_time_ns();
        let base_laws = xao_builtin_laws();
        xao_let_ok_or(
            xao_err,
            (laws(
                if laws_path.is_none() {
                    cons(true, base_laws)
                } else {
                    xao_let_ok(claws(xao_load_laws_file(laws_path))(), cons(true, xao_append_fast(base_laws, claws)))
                }
            ))(pf(xao_parse_program_file(in_path, lib_dirs))),
            {
                let iters = opts.get("iters");
                let ncap = opts.get("node-cap");
                let want_stats = opts.get("stats");
                let (oforms, sv, crecs) = xao_optimize_program_guarded_res_lg(al_at(pf, 0), laws, iters, ncap, (!lean_proof_path.is_none()), al_at(pf, 1), (lean_proof_path.is_none() && (!al_truthy(&(opts.get("equiv-orig"))))));
                let dcnt = al_at(sv, 0);
                let rcnt = al_at(sv, 1);
                let vcnt = al_at(sv, 2);
                let onodes = al_at(sv, 3);
                let nnodes = al_at(sv, 4);
                let out_txt = xao_format_out(oforms);
                let ms = xao_ms_since(t0);
                let st_line = xao_format_stats(dcnt, rcnt, vcnt, al_at(sv, 5), (!laws_path.is_none()), onodes, nnodes, ms);
                if (!laws_path.is_none()) {
                    xao_law_notes_loop(laws, xao_builtin_law_names_map());
                }
                if (!laws_path.is_none()) {
                    xao_write_stderr(concat("alien-opt: warning: custom laws from ", laws_path, " are TRUSTED, not proven (only a randomised integer sanity check ran); rewrites that use them are reported as unverified_custom=", (al_at(sv, 5)).to_string(), ", not verified\n"));
                }
                let lerr = if (!lean_proof_path.is_none()) {
                    xao_safe_write_file(lean_proof_path, xao_emit_lean_proof_text(crecs, laws))
                } else {
                    None
                };
                if (!lerr.is_none()) {
                    xao_err(lerr)
                } else if (!out_path.is_none()) {
                    let werr = xao_safe_write_file(out_path, out_txt);
                    if (!werr.is_none()) {
                        xao_err(werr)
                    } else {
                        if al_truthy(&(want_stats)) {
                            print(st_line);
                        }
                        0
                    }
                } else {
                    xao_write_stdout(out_txt);
                    if al_truthy(&(want_stats)) {
                        xao_write_stderr(concat(st_line, "\n"));
                    }
                    0
                }
            }
        )
    }
}

/// Return an error message when `--self-test` is combined with optimization or law-listing options.
// local
fn xao_self_test_conflict_p(opts: XaoOptsMap) -> bool {
    if (!opts.get("file").is_none()) {
        true
    } else {
        if (!opts.get("out").is_none()) {
            true
        } else {
            if (!opts.get("laws").is_none()) {
                true
            } else {
                if (!opts.get("emit-lean-proof").is_none()) {
                    true
                } else {
                    if (!opts.get("lib-dirs").is_none()) {
                        true
                    } else {
                        al_or(
                            opts.get("stats"),
                            || al_or(
                                opts.get("equiv-orig"),
                                || if (!opts.get("self-test-in").is_none()) {
                                    true
                                } else {
                                    al_or(opts.get("list-builtin-laws"), || opts.get("list-builtin-law-definitions"))
                                }
                            )
                        )
                    }
                }
            }
        }
    }
}

/// Exported CLI entrypoint dispatching help, built-in law listing, self-test, and file optimization modes.
// !caps: (!io !fs !exec !actors !try)
pub fn xa_cli_main() -> Val {
    let argv = sys_argv();
    let args = (if argv.is_none() { None } else { tail(argv) });
    if args.is_none() {
        xao_err("no arguments given (use --help for usage)")
    } else {
        xao_let_ok_or(
            xao_err,
            (opts(xao_parse_args_loop(args, xao_default_opts())))(),
            (if al_truthy(&(opts.get("help"))) { xao_print_help() } else { (if al_truthy(&(opts.get("self-test"))) { if al_truthy(&(xao_self_test_conflict_p(opts))) {
                xao_err("--self-test cannot be combined with optimization or law-listing options")
            } else {
                xao_run_self_test()
            } } else { (if al_truthy(&(opts.get("list-builtin-law-definitions"))) { xao_list_builtin_laws(true) } else { (if al_truthy(&(opts.get("list-builtin-laws"))) { xao_list_builtin_laws(None) } else { (if al_truthy(&(opts.get("self-test-in"))) { xao_run_self_test_in_guarded(opts.get("self-test-in")) } else { xao_run_optimize_file(opts) }) }) }) }) })
        )
    }
}

