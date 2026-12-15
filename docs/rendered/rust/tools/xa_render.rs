// [Alien pure view (rust) | 14 fns, 0 structs | 6 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Print CLI usage and flag documentation for `alien-render --help` and return exit code 0.
// !caps: !io
pub fn xar_print_help() -> Val {
    print("Alien -> Python / JS / TS / Rust / Go / Erlang / C++20 / Swift / Kotlin / Compact Alien Pure Code-Review Renderer");
    print("");
    print("Usage: alien-render [options] [<in.aln>]");
    print("  --file <in.aln>     Input Alien source file (or pass positional <in.aln>)");
    print("  --lang <L>           Target: py|python|js|javascript|ts|typescript|rust|rs|go|golang|erl|erlang|cpp|c++|cxx|swift|kotlin|kt|compact|alien (default: py)");
    print("  --out <out-file>     Output file path (default: stdout)");
    print("  --annotate           Emit # Alien: / // Alien: / % Alien: / ; Alien: comments above top-level defs");
    print("  --stats              Emit RENDER stats line (stderr if stdout, stdout if --out)");
    print("  --self-test          Run built-in Python ast.parse, Node --check, gofmt -e, Erlang, C++20 g++, Swift, Kotlin & compact self-test suite");
    print("  --help, -h           Show this help message");
    0
}

/// Normalize CLI `--lang` target aliases (`python`->`py`, `javascript`->`js`, `typescript`->`ts`,
/// `rs`->`rust`, `c++`/`cxx`->`cpp`, `kt`->`kotlin`, `alien`->`compact`).
pub fn xar_norm_lang(raw: Val) -> Val {
    let low = string_downcase(raw);
    if al_truthy(&(xar_str_eq2(low, "py", "python"))) {
        "py"
    } else if al_truthy(&(xar_str_eq2(low, "js", "javascript"))) {
        "js"
    } else if al_truthy(&(xar_str_eq2(low, "ts", "typescript"))) {
        "ts"
    } else if al_truthy(&(xar_str_eq2(low, "rust", "rs"))) {
        "rust"
    } else if al_truthy(&(xar_str_eq2(low, "go", "golang"))) {
        "go"
    } else if al_truthy(&(xar_str_eq2(low, "erl", "erlang"))) {
        "erl"
    } else if ((low == "cpp") || (low == "c++") || (low == "cxx")) {
        "cpp"
    } else if (low == "swift") {
        "swift"
    } else if al_truthy(&(xar_str_eq2(low, "kotlin", "kt"))) {
        "kotlin"
    } else if al_truthy(&(xar_str_eq2(low, "compact", "alien"))) {
        "compact"
    } else {
        None
    }
}

/// Return the default CLI options map (`--lang py`).
pub fn xar_default_opts() -> Val {
    map_put(HashMap::new(), "lang", "py")
}

/// Consume a required string argument following a CLI flag or return a missing-value error.
pub fn xar_take_str(flag: String, rest: XarStrlist, opts: HashMap<Val, Val>, key: String) -> XarParseres {
    if rest.is_none() {
        cons(None, concat("missing value for ", flag))
    } else {
        xar_parse_args_loop(tail(rest), map_put(opts, key, head(rest)))
    }
}

/// Tail-recursive CLI argument parser supporting flags, `--` end-of-options, and a single positional
/// input path.
pub fn xar_parse_args_loop(args: XarStrlist, opts: HashMap<Val, Val>) -> XarParseres {
    if args.is_none() {
        cons(true, opts)
    } else {
        let a = head(args);
        let rest = tail(args);
        if al_truthy(&(xar_str_eq2(a, "--help", "-h"))) {
            xar_parse_args_loop(rest, map_put(opts, "help", true))
        } else if (a == "--file") {
            if (!opts.get("file").is_none()) {
                cons(None, "duplicate --file / input file argument")
            } else {
                xar_take_str(a, rest, opts, "file")
            }
        } else if (a == "--lang") {
            if rest.is_none() {
                cons(None, "missing value for --lang")
            } else {
                let nl = xar_norm_lang(head(rest));
                if nl.is_none() {
                    cons(None, concat("unsupported --lang: ", head(rest)))
                } else {
                    xar_parse_args_loop(tail(rest), map_put(map_put(opts, "lang", nl), "lang-set", true))
                }
            }
        } else if (a == "--out") {
            if (!opts.get("out").is_none()) {
                cons(None, "duplicate --out option")
            } else {
                xar_take_str(a, rest, opts, "out")
            }
        } else if (a == "--annotate") {
            xar_parse_args_loop(rest, map_put(opts, "annotate", true))
        } else if (a == "--stats") {
            xar_parse_args_loop(rest, map_put(opts, "stats", true))
        } else if (a == "--self-test") {
            xar_parse_args_loop(rest, map_put(opts, "self-test", true))
        } else if (a == "--") {
            if rest.is_none() {
                cons(true, opts)
            } else if (tail(rest).is_none() && opts.get("file").is_none()) {
                cons(true, map_put(opts, "file", head(rest)))
            } else {
                cons(None, "unexpected extra positional arguments after --")
            }
        } else if ((a.len() > 0) && (al_at(a, 0) == 45)) {
            cons(None, concat("unknown option: ", a))
        } else {
            if opts.get("file").is_none() {
                xar_parse_args_loop(rest, map_put(opts, "file", a))
            } else {
                cons(None, concat("unexpected positional argument: ", a))
            }
        }
    }
}

/// Format the single-line `RENDER lang=... defuns=... structs=... effectful=... lines=... ms=...`
/// summary for `--stats`.
pub fn xar_format_stats(lang: String, df: i64, st: i64, ef: i64, lines: i64, ms: i64) -> String {
    concat("RENDER lang=", lang, " defuns=", df.to_string(), " structs=", st.to_string(), " effectful=", ef.to_string(), " lines=", lines.to_string(), " ms=", ms.to_string())
}

/// Return true when `p` contains ASCII control bytes (NUL, LF, CR, etc.) unsafe in file paths.
// local
fn xar_path_bad_ctrl_p(p: String, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let c = al_at(p, i);
        ((c < 32) || (c == 127))
    })) {
        true
    } else {
        xar_path_bad_ctrl_p(p, al_wrap((i + 1)), n)
    }
}

/// Strip trailing slashes from a path while preserving `"/"`.
// local
fn xar_strip_slashes(p: String, n: i64) -> String {
    if ((n > 1) && (al_at(p, al_wrap((n - 1))) == 47)) {
        xar_strip_slashes(p, al_wrap((n - 1)))
    } else {
        (&p[0..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Walk every prefix component of `p` via `sys-lstat` and return the first symlinked prefix, or nil.
// local
// !caps: (!fs-ro !try)
fn xar_out_symlink_hit_loop(p: String, i: i64, n: i64) -> Val {
    if (i > n) {
        None
    } else if ((i < n) && (!(al_at(p, i) == 47))) {
        xar_out_symlink_hit_loop(p, al_wrap((i + 1)), n)
    } else {
        let pfx = (&p[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if ((pfx.len() == 0) || (pfx == ".") || (pfx == "..")) {
            xar_out_symlink_hit_loop(p, al_wrap((i + 1)), n)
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
                xar_out_symlink_hit_loop(p, al_wrap((i + 1)), n)
            }
        }
    }
}

/// Return true when two existing paths refer to the same file (via fast stat pre-filter plus `-ef`).
// local
// !caps: (!fs-ro !exec !try)
fn xar_same_file_p(a: String, b: String) -> bool {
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
    } else if (a == b) {
        true
    } else {
        (head(sys_exec(vec!["/bin/sh", "-c", "[ \"$1\" -ef \"$2\" ]", "_", a, b], "")) == 0)
    }
}

/// Validate `--out` against control bytes, symlinks, input aliasing, directories, and non-regular files (e.g. FIFOs); return error string or nil.
// local
// !caps: (!fs-ro !exec !try)
fn xar_validate_out_path(out_path: Val, in_path: String) -> Val {
    if out_path.is_none() {
        None
    } else if ((out_path.len() == 0) || al_truthy(&(xar_path_bad_ctrl_p(out_path, 0, out_path.len())))) {
        concat("invalid --out path: ", out_path)
    } else {
        let p = xar_strip_slashes(out_path, out_path.len());
        let shit = xar_out_symlink_hit_loop(p, (if ((p.len() > 0) && (al_at(p, 0) == 47)) { 1 } else { 0 }), p.len());
        if (!shit.is_none()) {
            concat("Security error: refusing symlinked --out path: ", shit)
        } else if al_truthy(&(xar_same_file_p(out_path, in_path))) {
            concat("refusing to overwrite input file: ", out_path)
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
                concat("--out path is a directory: ", out_path)
            } else if ((!((nth(2, st) & 61440) == 32768)) && (!(out_path == "/dev/null"))) {
                concat("--out path is not a regular file: ", out_path)
            } else {
                None
            }
        }
    }
}

/// Read, parse, and render the input `.aln` file to stdout or `--out`, emitting optional `--stats`,
/// catching render errors cleanly as `alien-render: error:`, and returning CLI exit code 0 or 1.
// !caps: (!io !fs !exec !try)
pub fn xar_run_render_file(opts: HashMap<Val, Val>) -> i64 {
    let in_path = opts.get("file");
    let out_path = opts.get("out");
    let oerr = (if in_path.is_none() { None } else { xar_validate_out_path(out_path, in_path) });
    if in_path.is_none() {
        xar_err("missing --file <in.aln> or <in.aln> (use --help for usage)")
    } else if (!al_truthy(&(xar_try_regular_file_p(in_path)))) {
        xar_err(concat("input file not found: ", in_path))
    } else if (!oerr.is_none()) {
        xar_err(oerr)
    } else {
        let t0 = sys_time_ns();
        let rd = xa_try(
            (|| {
                read_file(in_path)
            })
        );
        if (!(vecp(rd) && al_eq(al_at(rd, 0), sym("ok")))) {
            xar_err(concat("cannot read input file: ", in_path))
        } else {
            let src = al_at(rd, 1);
            let pres = xar_parse_lisp(src);
            if head(pres).is_none() {
                xar_err(concat("parse error in ", in_path, ": ", tail(pres)))
            } else {
                let lang = al_map_get_or(opts, "lang", "py");
                let out_path_2 = opts.get("out");
                let want_ann = opts.get("annotate");
                let want_stats = opts.get("stats");
                let tr = xa_try(
                    (|| {
                        let (out, df, st, ef, lines) = if (lang == "compact") {
                        xar_render_compact_src(src, tail(pres), opts)
                    } else {
                        xar_render_program_src(src, tail(pres), lang, want_ann)
                    };
                        vec![out, df, st, ef, lines]
                    })
                );
                if (!(vecp(tr) && al_eq(al_at(tr, 0), sym("ok")))) {
                    xar_err(concat("render error in ", in_path, ": ", (if vecp(tr) { al_at(tr, 1) } else { tr }).to_string()))
                } else {
                    let res = al_at(tr, 1);
                    let out = al_at(res, 0);
                    let df = al_at(res, 1);
                    let st = al_at(res, 2);
                    let ef = al_at(res, 3);
                    let lines = al_at(res, 4);
                    let ms = xar_ms_since(t0);
                    let st_line = xar_format_stats(lang, df, st, ef, lines, ms);
                    if (!out_path_2.is_none()) {
                        let wr = xa_try(
                            (|| {
                                write_file(out_path_2, out)
                            })
                        );
                        if (!(vecp(wr) && al_eq(al_at(wr, 0), sym("ok")))) {
                            xar_err(concat("cannot write output file: ", out_path_2))
                        } else {
                            if al_truthy(&(want_stats)) {
                                print(st_line);
                            }
                            0
                        }
                    } else {
                        xar_write_stdout(out);
                        if al_truthy(&(want_stats)) {
                            xar_write_stderr(concat(st_line, "\n"));
                        }
                        0
                    }
                }
            }
        }
    }
}

/// Check that a non-empty CLI argument contains only ASCII digits before converting it as a `--st-case` index.
pub fn xar_digits_only_p(s: String, i: i64, n: i64) -> bool {
    if (n == 0) {
        None
    } else if (i >= n) {
        true
    } else if ((al_at(s, i) >= 48) && (al_at(s, i) <= 57)) {
        xar_digits_only_p(s, al_wrap((i + 1)), n)
    } else {
        None
    }
}

/// Exported CLI entrypoint for `alien-render`: parse `sys-argv` and dispatch to `--help`,
/// `--self-test`, or single-file rendering.
// !caps: (!io !fs !exec !actors !try)
pub fn xa_cli_main() -> Val {
    let argv = sys_argv();
    let args = (if argv.is_none() { None } else { tail(argv) });
    if args.is_none() {
        xar_err("no arguments given (use --help for usage)")
    } else if ((head(args) == "--st-case") && pairp(tail(args)) && pairp(tail(tail(args)))) {
        let sidx = head(tail(args));
        if ((sidx.len() > 9) || (!(al_truthy(&(xar_digits_only_p(sidx, 0, sidx.len())))))) {
            xar_err(concat("invalid --st-case index: ", sidx))
        } else {
            let idx = (sidx as i64);
            if ((idx < 1) || (idx > 52)) {
                xar_err(concat("invalid --st-case index (expected 1..52): ", sidx))
            } else if al_truthy(&(xar_st_run_one(idx, nth(2, args)))) {
                0
            } else {
                1
            }
        }
    } else {
        let pres = xar_parse_args_loop(args, xar_default_opts());
        if head(pres).is_none() {
            xar_err(tail(pres))
        } else {
            let opts = tail(pres);
            if al_truthy(&(opts.get("help"))) {
                xar_print_help()
            } else if al_truthy(&(opts.get("self-test"))) {
                if (al_truthy(&(opts.get("file"))) ||
                    al_truthy(&(opts.get("out"))) ||
                    al_truthy(&(opts.get("lang-set"))) ||
                    al_truthy(&(opts.get("annotate"))) ||
                    al_truthy(&(opts.get("stats")))) {
                    xar_err("--self-test cannot be combined with other options or input files")
                } else {
                    xar_run_self_test()
                }
            } else {
                xar_run_render_file(opts)
            }
        }
    }
}

