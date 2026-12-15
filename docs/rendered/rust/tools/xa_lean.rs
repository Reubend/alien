// [Alien pure view (rust) | 38 fns, 0 structs | 19 effectful]
// effects: sys-exec=6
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Count CPUs visible to this process, not the caller's OpenMP thread request. Fall back to serial if unknown.
// local
// !caps: (!fs-ro !exec !try)
fn xal_st_cpus() -> i64 {
    if (!al_truthy(&(xal_executable_p("/usr/bin/nproc")))) {
        1
    } else {
        let ex = sys_exec(vec!["/bin/sh", "-c", "unset OMP_NUM_THREADS OMP_THREAD_LIMIT; exec /usr/bin/nproc"], "");
        let raw = xal_trim_right(nth(1, ex));
        let nbytes = raw.len();
        if ((head(ex) == 0) &&
            (nbytes > 0) &&
            (nbytes <= 9) &&
            al_truthy(&(xal_all_digits(raw, 0, nbytes)))) {
            let n = (raw as i64);
            if (n > 0) {
                n
            } else {
                1
            }
        } else {
            1
        }
    }
}

/// Resolves Lean, selects serial or parallel self-test execution, and prints the summary banner with elapsed time.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_run_self_test_in(opts: HashMap<String, Val>, tmp_dir: String) -> i64 {
    let t0 = sys_time_ns();
    let explicit = al_map_get_or(opts, "lean", None);
    let lean_bin = xal_resolve_lean(explicit);
    if ((!explicit.is_none()) && lean_bin.is_none()) {
        xal_err(concat("explicit --lean binary not found or not executable: ", explicit.to_string()))
    } else {
        let cpus = (if lean_bin.is_none() { 1 } else { xal_st_cpus() });
        let cap = (if (cpus >= 48) { 16 } else { 8 });
        let njobs = xal_min2(cpus, xal_min2(cap, al_map_get_or(opts, "jobs", 12)));
        let threads = xal_min2(3, al_wrap(al_div(xal_min2(24, cpus), njobs)));
        let pre_ok = if al_truthy(&(xal_st_prelude_opaque())) {
            (if al_truthy(&(xal_st_t18c_lean_erasure())) { xal_st_mv_boxing() } else { None })
        } else {
            None
        };
        let res = if al_truthy(&(pre_ok)) {
            xal_run_self_test_suites(lean_bin, tmp_dir, njobs, threads)
        } else {
            cons(None, 0)
        };
        let as_res = (if al_truthy(&(pre_ok)) { xal_st_run_alien_s(lean_bin, tmp_dir) } else { cons(None, 0) });
        let all_ok = (if al_truthy(&(head(res))) { head(as_res) } else { None });
        let skips = al_wrap((tail(res) + tail(as_res)));
        let ms = xal_format_ms((sys_time_ns() - t0));
        print(concat("SELF-TEST ", (if (!al_truthy(&(all_ok))) { "FAILED" } else { (if (skips > 0) { concat("PASSED WITH ", skips.to_string(), " SKIPPED CHECKS (suite-level; lean not found; not counted as PASS)") } else { "ALL PASSED" }) }), " in ", ms, " ms"));
        if al_truthy(&(all_ok)) {
            0
        } else {
            1
        }
    }
}

/// Creates a private `0700` temp directory via `mktemp -d`, runs the self-test under `xa-try`, and cleans up unconditionally.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_run_self_test(opts: Val) -> Val {
    let ex = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            "umask 077 && exec /usr/bin/mktemp -d \"$1\"",
            "_",
            "/tmp/alien-lean-test.XXXXXXXX"
        ],
        ""
    );
    let tmp_dir = xal_trim_right(nth(1, ex));
    if ((!(head(ex) == 0)) || (tmp_dir.len() == 0)) {
        xal_err("could not create private Lean self-test directory")
    } else {
        let result = xa_try(
            (|| {
                xal_run_self_test_in(opts, tmp_dir)
            })
        );
        let cleanup = sys_exec(vec!["/usr/bin/rm", "-rf", "--", tmp_dir], "");
        if (!(head(cleanup) == 0)) {
            xal_err("could not remove private Lean self-test directory")
        } else if al_eq(al_at(result, 0), sym("ok")) {
            al_at(result, 1)
        } else {
            xal_err(concat("Lean self-test failed: ", format_sexp(al_at(result, 1))))
        }
    }
}

/// Prints the `alien-lean` CLI usage summary and flags to stdout and returns exit code 0.
// !caps: !io
pub fn xal_print_help() -> Val {
    print("Alien -> Lean 4 Mechanized Pure AST & Typed Alien-S Extractor");
    print("");
    print("Usage: alien-lean [options]");
    print("  --file <in.aln>                  Input source file to translate");
    print("  --out <out.lean>                 Output Lean 4 file path (default: stdout)");
    print("  --module <Name>                  Lean 4 namespace name (default: AlienExtracted / AlienSExtracted)");
    print("  --roots <a,b,...>                Extract only these definitions and their callees");
    print("  --emit-prelude                   Emit standalone shared prelude module");
    print("  --import-prelude                 Import shared prelude instead of inlining it");
    print("  --alien-s                        Extract Typed Alien-S (freestanding / runtime leaves)");
    print("  --source <path[:defs]>           Repeatable Typed Alien-S source file or quoted-def spec");
    print("  --quoted-def <d1,d2,...>         Repeatable quoted-def list for --alien-s --file");
    print("  --standalone-leaves              Runtime-leaf mode (no struct-layout/call-leaf, >6 ABI words)");
    print("  --prelude-module <Mod>           Custom prelude module name (requires --alien-s --import-prelude)");
    print("  --mmio-model <trace|ram>         MMIO model for --alien-s (default: trace)");
    print("  --isa-oracle <x86-64|aarch64>    Enable privileged ISA oracle for --alien-s");
    print("  --model-unchecked-as-checked     Opt-in modeling of at-unchecked as checked Slice.load 1");
    print("  --check                          Compare generated output byte-for-byte with existing --out");
    print("  --verify-lean                    Verify emitted Lean 4 with lean -DwarningAsError=true");
    print("  --lean <path>                    Explicit lean4 binary path for --self-test / --verify-lean");
    print("  --jobs <N>                       Requested Lean workers for --self-test (1..16)");
    print("  --stats                          Print stats line");
    print("  --self-test                      Extract suite & verify live with Lean 4 kernel (0 sorry)");
    print("  --help, -h                       Show this help message");
    0
}

/// Default to a wide-host worker request; execution applies the affinity and thread caps.
pub fn xal_default_opts() -> HashMap<String, Val> {
    map_put(map_put(HashMap::new(), "module", "AlienExtracted"), "jobs", 12)
}

/// Consumes a required string argument following a CLI flag and resumes argument parsing.
pub fn xal_take_str(flag: String, rest: XalStrlist, opts: HashMap<String, Val>, key: String) -> XalRespair {
    if rest.is_none() {
        cons(None, concat("missing value for ", flag))
    } else {
        xal_parse_args_loop(tail(rest), map_put(opts, key, head(rest)))
    }
}

/// Consumes a repeatable string argument and appends it to list `key` in `opts`.
// local
fn xal_take_list(flag: String, rest: XalStrlist, opts: HashMap<String, Val>, key: String) -> XalRespair {
    if rest.is_none() {
        cons(None, concat("missing value for ", flag))
    } else {
        let cur = al_map_get_or(opts, key, None);
        xal_parse_args_loop(tail(rest), map_put(opts, key, xal_append_fast(cur, vec![head(rest)])))
    }
}

/// Tail-recursively parses an integer in 1..16 without BigInt allocation (fails closed as soon as acc > 16).
// local
fn xal_parse_jobs_loop(s: String, i: i64, n: i64, acc: i64) -> Option<i64> {
    if (acc > 16) {
        None
    } else if (i >= n) {
        if (acc >= 1) {
            acc
        } else {
            None
        }
    } else {
        let c = al_at(s, i);
        if ((c >= 48) && (c <= 57)) {
            xal_parse_jobs_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + al_wrap((c - 48)))))
        } else {
            None
        }
    }
}

/// Parses and bounds-checks the `--jobs` worker count string as an integer in `1..16`.
pub fn xal_parse_jobs_str(s: String) -> Option<i64> {
    let n = s.len();
    if (n == 0) {
        None
    } else {
        xal_parse_jobs_loop(s, 0, n, 0)
    }
}

/// Consumes and validates the `--jobs` flag value, returning exit code 2 on missing or out-of-range values.
pub fn xal_take_jobs(rest: XalStrlist, opts: HashMap<String, Val>) -> XalRespair {
    if rest.is_none() {
        cons(None, cons("missing value for --jobs", 2))
    } else {
        let v = xal_parse_jobs_str(head(rest));
        if v.is_none() {
            cons(None, cons(concat("invalid --jobs value (expected integer 1..16): ", head(rest)), 2))
        } else {
            xal_parse_args_loop(tail(rest), map_put(opts, "jobs", v))
        }
    }
}

/// Tail-recursively parses `alien-lean` CLI flags into an options map or an error diagnostic.
pub fn xal_parse_args_loop(args: XalStrlist, opts: HashMap<String, Val>) -> XalRespair {
    if args.is_none() {
        cons(true, opts)
    } else {
        let a = head(args);
        let rest = tail(args);
        if ((a == "--help") || (a == "-h")) {
            xal_parse_args_loop(rest, map_put(opts, "help", true))
        } else if (a == "--file") {
            xal_take_str(a, rest, opts, "file")
        } else if (a == "--out") {
            xal_take_str(a, rest, opts, "out")
        } else if (a == "--module") {
            if rest.is_none() {
                cons(None, "missing value for --module")
            } else {
                xal_parse_args_loop(tail(rest), map_put(map_put(opts, "module", head(rest)), "module-set", true))
            }
        } else if (a == "--roots") {
            xal_take_str(a, rest, opts, "roots")
        } else if (a == "--emit-prelude") {
            xal_parse_args_loop(rest, map_put(opts, "emit-prelude", true))
        } else if (a == "--import-prelude") {
            xal_parse_args_loop(rest, map_put(opts, "import-prelude", true))
        } else if (a == "--alien-s") {
            xal_parse_args_loop(rest, map_put(opts, "alien-s", true))
        } else if (a == "--source") {
            xal_take_list(a, rest, opts, "sources")
        } else if (a == "--quoted-def") {
            xal_take_list(a, rest, opts, "quoted-defs")
        } else if (a == "--standalone-leaves") {
            xal_parse_args_loop(rest, map_put(opts, "standalone-leaves", true))
        } else if (a == "--prelude-module") {
            xal_take_str(a, rest, opts, "prelude-module")
        } else if (a == "--mmio-model") {
            xal_take_str(a, rest, opts, "mmio-model")
        } else if (a == "--isa-oracle") {
            xal_take_str(a, rest, opts, "isa-oracle")
        } else if (a == "--model-unchecked-as-checked") {
            xal_parse_args_loop(rest, map_put(opts, "model-unchecked", true))
        } else if (a == "--check") {
            xal_parse_args_loop(rest, map_put(opts, "check", true))
        } else if (a == "--verify-lean") {
            xal_parse_args_loop(rest, map_put(opts, "verify-lean", true))
        } else if (a == "--lean") {
            xal_take_str(a, rest, opts, "lean")
        } else if (a == "--jobs") {
            xal_take_jobs(rest, opts)
        } else if (a == "--stats") {
            xal_parse_args_loop(rest, map_put(opts, "stats", true))
        } else if (a == "--self-test") {
            xal_parse_args_loop(rest, map_put(opts, "self-test", true))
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

/// Formats the single-line `LEAN defuns=... pure_ok=... lean_lines=... ms=...` metrics output for `--stats`.
pub fn xal_format_stats(dcnt: Val, pure_ok: Val, lcnt: Val, ms: Val) -> Val {
    concat("LEAN defuns=", dcnt.to_string(), " pure_ok=", (if al_truthy(&(pure_ok)) { "t" } else { "nil" }), " lean_lines=", lcnt.to_string(), " ms=", ms.to_string())
}

/// Splits a comma-separated CLI value into non-empty tokens.
// local
fn xal_split_commas(s: String, i: i64, start: i64, acc: Vec<String>) -> Vec<String> {
    if (i == s.len()) {
        reverse(
            if (i > start) {
                cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            }
        )
    } else if (al_at(s, i) == 44) {
        xal_split_commas(s, al_wrap((i + 1)), al_wrap((i + 1)), if (i > start) {
            cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
        } else {
            acc
        })
    } else {
        xal_split_commas(s, al_wrap((i + 1)), start, acc)
    }
}

/// Flattens repeatable `--quoted-def <d1,d2,...>` entries into an ordered list of names, failing on empty entries.
// local
fn xal_as_flatten_qdefs(raws: Vec<String>, acc: Vec<String>) -> XalRespair {
    if raws.is_none() {
        cons(true, acc)
    } else {
        let parts = xal_split_commas(head(raws), 0, 0, None);
        if parts.is_none() {
            cons(None, "--quoted-def requires at least one definition name")
        } else {
            xal_as_flatten_qdefs(tail(raws), xal_append_fast(acc, parts))
        }
    }
}

/// Finds the last occurrence of byte `b` in string `s`, or `-1` if absent.
// local
fn xal_as_rfind_byte(s: String, i: i64, b: i64) -> i64 {
    if (i < 0) {
        -1
    } else if (al_at(s, i) == b) {
        i
    } else {
        xal_as_rfind_byte(s, al_wrap((i - 1)), b)
    }
}

/// Parses one `--source <path>` or `--source <path>:<d1,d2,...>` spec into `(cons path qdef-list)`.
/// Colons inside directory components (before the last `/`) are preserved as part of the path.
// local
fn xal_as_parse_source_spec(spec: String) -> XalRespair {
    let n = spec.len();
    let col = xal_as_rfind_byte(spec, al_wrap((n - 1)), 58);
    let sl = xal_as_rfind_byte(spec, al_wrap((n - 1)), 47);
    if ((col < 0) || (col < sl)) {
        if (n == 0) {
            cons(None, "empty --source path")
        } else {
            cons(true, cons(spec, None))
        }
    } else {
        let p = (&spec[0..col] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let ds = xal_split_commas((&spec[al_wrap((col + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), 0, 0, None);
        if (p.len() == 0) {
            cons(None, concat("empty path in --source ", spec))
        } else if ds.is_none() {
            cons(None, concat("empty quoted-def list in --source ", spec))
        } else {
            cons(true, cons(p, ds))
        }
    }
}

/// Returns directory prefix of `path` (`"."` when `path` has no `/`).
// local
fn xal_as_dirname(path: String) -> String {
    let sl = xal_as_rfind_byte(path, al_wrap((path.len() - 1)), 47);
    if (sl < 0) {
        "."
    } else if (sl == 0) {
        "/"
    } else {
        (&path[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Loads and parses Typed Alien-S forms from one `(path . qdefs)` entry.
// local
// !caps: (!fs-ro !try)
fn xal_as_load_one_source(path: String, qdefs: Vec<String>, standalone_p: bool) -> XalRespair {
    if (!al_truthy(&(xal_regular_file_p(path)))) {
        cons(None, concat("input file not found: ", path))
    } else {
        let rd = xal_safe_read_file(path);
        if head(rd).is_none() {
            rd
        } else {
            let pr = try_parse_lisp(tail(rd));
            if (!(al_eq(al_at(pr, 0), sym("ok")))) {
                cons(None, concat("parse error in ", path, ": ", (al_at(pr, 1)).to_string()))
            } else if al_truthy(&(xal_ast_depth_exceeds_p(vec![cons(al_at(pr, 1), 0)], 2048))) {
                cons(None, concat("parse error in ", path, ": AST nesting depth exceeds maximum (2048)"))
            } else if qdefs.is_none() {
                cons(true, al_at(pr, 1))
            } else {
                xal_as_extract_quoted_defs(al_at(pr, 1), qdefs, standalone_p)
            }
        }
    }
}

/// Loads all `--source` specs in CLI order and concatenates their extracted Typed Alien-S forms.
/// When a raw spec itself names an existing regular file (including a basename containing `:`), loads it whole.
// local
// !caps: (!fs-ro !try)
fn xal_as_load_sources(specs: Vec<String>, standalone_p: bool, acc: Vec<Val>) -> XalRespair {
    if specs.is_none() {
        cons(true, acc)
    } else {
        let raw = head(specs);
        xal_let_ok(
            (sp(
                if ((raw.len() > 0) && al_truthy(&(xal_regular_file_p(raw)))) {
                    cons(true, cons(raw, None))
                } else {
                    xal_as_parse_source_spec(raw)
                }
            ))(fs(xal_as_load_one_source(head(sp), tail(sp), standalone_p))),
            xal_as_load_sources(tail(specs), standalone_p, xal_append_fast(acc, fs))
        )
    }
}

/// Verifies emitted Alien-S Lean source with `lean -DwarningAsError=true` in an isolated private `0700` tmpdir.
// local
// !caps: (!fs !exec !try)
fn xal_as_verify_in_tmp(lean_bin: String, tmp_dir: String, mod_name: String, src: String, import_pre: bool, pre_mod: String, out_path: Option<String>) -> XalRespair {
    let pre_ok = if (!al_truthy(&(import_pre))) {
        cons(true, true)
    } else {
        {
            let pre_lean = concat(tmp_dir, "/", pre_mod, ".lean");
            let pre_olean = concat(tmp_dir, "/", pre_mod, ".olean");
            let pre_src = if (pre_mod == "AlienSModel") {
                cons(true, xal_as_emit_prelude_standalone("AlienSModel"))
            } else {
                {
                    let dir = (if out_path.is_none() { "." } else { xal_as_dirname(out_path) });
                    let cand = concat(dir, "/", pre_mod, ".lean");
                    if al_truthy(&(xal_regular_file_p(cand))) {
                        xal_safe_read_file(cand)
                    } else {
                        cons(None, concat("--verify-lean: custom prelude not found at ", cand))
                    }
                }
            };
            if head(pre_src).is_none() {
                pre_src
            } else {
                let _w = write_file(pre_lean, tail(pre_src));
                let ex = xal_as_run_lean_strict(lean_bin, tmp_dir, pre_lean, None, pre_olean);
                if ((nth(0, ex) == 0) && al_truthy(&(xal_regular_file_p(pre_olean)))) {
                    cons(true, true)
                } else {
                    cons(
                        None,
                        concat("prelude verification failed (rc=", (nth(0, ex)).to_string(), "): ", nth(1, ex), nth(2, ex))
                    )
                }
            }
        }
    };
    if head(pre_ok).is_none() {
        pre_ok
    } else {
        let target = concat(tmp_dir, "/", mod_name, ".lean");
        let _wt = write_file(target, src);
        let ex = xal_as_run_lean_strict(lean_bin, tmp_dir, target, import_pre, None);
        let rc = nth(0, ex);
        let out = nth(1, ex);
        let err = nth(2, ex);
        if (!(rc == 0)) {
            cons(None, concat("Lean verification failed (rc=", rc.to_string(), "):\n", out, err))
        } else if (!(al_truthy(&(xal_st_no_sorry_ax_p(out, err))))) {
            cons(None, "Lean verification failed: sorryAx detected")
        } else {
            cons(true, true)
        }
    }
}

/// Allocates a private `0700` temp directory, runs strict Lean 4 verification, and removes the temp directory unconditionally.
// !caps: (!fs !exec !try)
pub fn xal_as_verify_lean(opts: HashMap<String, Val>, mod_name: String, src: String, import_pre: bool, pre_mod: String) -> XalRespair {
    let explicit = al_map_get_or(opts, "lean", None);
    let lean_bin = xal_resolve_lean(explicit);
    if lean_bin.is_none() {
        if (!explicit.is_none()) {
            cons(None, concat("explicit --lean binary not found or not executable: ", explicit.to_string()))
        } else {
            cons(None, "--verify-lean requires a lean binary (pass --lean <path> or install ~/.local/bin/lean)")
        }
    } else {
        let ex = sys_exec(
            vec![
                "/bin/sh",
                "-c",
                "umask 077 && exec /usr/bin/mktemp -d \"$1\"",
                "_",
                "/tmp/alien-s-verify.XXXXXXXX"
            ],
            ""
        );
        let tmp_dir = xal_trim_right(nth(1, ex));
        if ((!(head(ex) == 0)) || (tmp_dir.len() == 0)) {
            cons(None, "could not create private --verify-lean temp directory")
        } else {
            let res = xa_try(
                (|| {
                    xal_as_verify_in_tmp(lean_bin, tmp_dir, mod_name, src, import_pre, pre_mod, al_map_get_or(opts, "out", None))
                })
            );
            let clean = sys_exec(vec!["/usr/bin/rm", "-rf", "--", tmp_dir], "");
            if (!(head(clean) == 0)) {
                cons(None, "could not remove private --verify-lean temp directory")
            } else if al_eq(al_at(res, 0), sym("ok")) {
                al_at(res, 1)
            } else {
                cons(None, concat("--verify-lean failed: ", format_sexp(al_at(res, 1))))
            }
        }
    }
}

/// Finalizes `--alien-s` output: runs `--verify-lean` and `--check` or writes `--out`/stdout and optional `--stats`.
// local
// !caps: (!io !fs !exec !try)
fn xal_as_finish_output(opts: HashMap<String, Val>, mod_name: String, res: String, import_pre: bool, pre_mod: String, stats: Option<Vec<Val>>, t0: i64) -> i64 {
    let out_path = al_map_get_or(opts, "out", None);
    let check_p = al_map_get_or(opts, "check", None);
    let verify_p = al_map_get_or(opts, "verify-lean", None);
    let want_stats = al_map_get_or(opts, "stats", None);
    let vres = if al_truthy(&(verify_p)) {
        xal_as_verify_lean(opts, mod_name, res, import_pre, pre_mod)
    } else {
        cons(true, true)
    };
    if head(vres).is_none() {
        xal_err(tail(vres))
    } else if al_truthy(&(check_p)) {
        if out_path.is_none() {
            xal_err("--check requires --out <existing.lean>")
        } else if (!al_truthy(&(xal_regular_file_p(out_path)))) {
            xal_err(concat("--check target not found: ", out_path))
        } else {
            let rd = xal_safe_read_file(out_path);
            if head(rd).is_none() {
                xal_err(tail(rd))
            } else if (!(tail(rd) == res)) {
                xal_err(concat("--check drift detected: ", out_path, " differs from freshly extracted Lean 4"))
            } else {
                0
            }
        }
    } else {
        let st_line = if stats.is_none() {
            concat("ALIEN-S prelude=1 lines=", xal_count_lines(res).to_string(), " ms=", xal_ms_since(t0).to_string())
        } else {
            concat("ALIEN-S structs=", (al_at(stats, 0)).to_string(), " leaves=", (al_at(stats, 1)).to_string(), " isr_leaves=", (al_at(stats, 2)).to_string(), " priv_leaves=", (al_at(stats, 3)).to_string(), " lines=", (al_at(stats, 4)).to_string(), " ms=", xal_ms_since(t0).to_string())
        };
        let inputs = {
            let f = al_map_get_or(opts, "file", None);
            let srcs = xal_source_paths(al_map_get_or(opts, "sources", None), None);
            if f.is_none() {
                srcs
            } else {
                cons(f, srcs)
            }
        };
        if (!out_path.is_none()) {
            let werr = xal_safe_write_out(out_path, res, inputs);
            if (!werr.is_none()) {
                xal_err(werr)
            } else {
                if al_truthy(&(want_stats)) {
                    print(st_line);
                }
                0
            }
        } else {
            xal_write_stdout(res);
            if al_truthy(&(want_stats)) {
                xal_write_stderr(concat(st_line, "\n"));
            }
            0
        }
    }
}

/// Validates `--alien-s` CLI options and dispatches prelude emission or Typed Alien-S module extraction.
// local
// !caps: (!io !fs !exec !try)
fn xal_run_alien_s(opts: HashMap<String, Val>) -> i64 {
    let t0 = sys_time_ns();
    let emit_pre = al_map_get_or(opts, "emit-prelude", None);
    let import_pre = al_map_get_or(opts, "import-prelude", None);
    let pre_mod_raw = al_map_get_or(opts, "prelude-module", None);
    let pre_mod = (if pre_mod_raw.is_none() { "AlienSModel" } else { pre_mod_raw });
    let mod_name = (if al_truthy(&(al_map_get_or(opts, "module-set", None))) { al_map_get_or(opts, "module", "AlienSExtracted") } else { (if al_truthy(&(emit_pre)) { "AlienSModel" } else { "AlienSExtracted" }) });
    let mmio_model = al_map_get_or(opts, "mmio-model", "trace");
    let isa_oracle = al_map_get_or(opts, "isa-oracle", None);
    let in_file = al_map_get_or(opts, "file", None);
    let sources = al_map_get_or(opts, "sources", None);
    let qdefs_raw = al_map_get_or(opts, "quoted-defs", None);
    let standalone_p = al_map_get_or(opts, "standalone-leaves", None);
    let explicit_lean = al_map_get_or(opts, "lean", None);
    if ((!explicit_lean.is_none()) && xal_resolve_lean(explicit_lean).is_none()) {
        xal_err(concat("explicit --lean binary not found or not executable: ", explicit_lean.to_string()))
    } else if (!al_truthy(&(xal_as_valid_lean_mod_p(mod_name)))) {
        xal_err(concat("invalid Lean --module name: ", mod_name))
    } else if ((!pre_mod_raw.is_none()) && (!al_truthy(&(import_pre)))) {
        xal_err("--prelude-module requires --import-prelude")
    } else if (!al_truthy(&(xal_as_valid_lean_seg_p(pre_mod)))) {
        xal_err(concat("invalid --prelude-module name (single non-keyword identifier required): ", pre_mod))
    } else if (!((mmio_model == "trace") || (mmio_model == "ram"))) {
        xal_err(concat("invalid --mmio-model (expected trace or ram): ", mmio_model))
    } else if ((!isa_oracle.is_none()) && (!((isa_oracle == "x86-64") || (isa_oracle == "aarch64")))) {
        xal_err(concat("invalid --isa-oracle (expected x86-64 or aarch64): ", isa_oracle))
    } else if al_truthy(&(emit_pre)) {
        if ((!in_file.is_none()) || (!sources.is_none()) || al_truthy(&(import_pre))) {
            xal_err("--emit-prelude cannot be combined with --file, --source, or --import-prelude")
        } else {
            xal_as_finish_output(opts, mod_name, xal_as_emit_prelude_standalone(mod_name), None, pre_mod, None, t0)
        }
    } else if ((!in_file.is_none()) && (!sources.is_none())) {
        xal_err("--file and --source are mutually exclusive")
    } else if ((!sources.is_none()) && (!qdefs_raw.is_none())) {
        xal_err("--quoted-def cannot be combined with --source (use --source <path>:<d1,d2>)")
    } else if (in_file.is_none() && sources.is_none()) {
        xal_err("--alien-s requires --file <in.aln>, --source <path[:defs]>, or --emit-prelude")
    } else {
        let roots_s = al_map_get_or(opts, "roots", None);
        let roots = (if roots_s.is_none() { None } else { xal_split_commas(roots_s, 0, 0, None) });
        if ((!roots_s.is_none()) && roots.is_none()) {
            xal_err("--roots needs at least one name")
        } else {
            let forms_res = (if (!sources.is_none()) { xal_as_load_sources(sources, standalone_p, None) } else { (if qdefs_raw.is_none() { xal_as_load_one_source(in_file, None, standalone_p) } else { {
                let qf = xal_as_flatten_qdefs(qdefs_raw, None);
                if head(qf).is_none() {
                    qf
                } else {
                    xal_as_load_one_source(in_file, tail(qf), standalone_p)
                }
            } }) });
            if head(forms_res).is_none() {
                xal_err(tail(forms_res))
            } else {
                let cfg = map_put(map_put(map_put(map_put(map_put(map_put(map_put(map_put(HashMap::new(), "module", mod_name), "import-prelude", import_pre), "prelude-module", pre_mod), "mmio-model", mmio_model), "isa-oracle", isa_oracle), "standalone-leaves", standalone_p), "model-unchecked", al_map_get_or(opts, "model-unchecked", None)), "roots", roots);
                let ares = xal_as_analyze_module(tail(forms_res), cfg);
                if head(ares).is_none() {
                    xal_err(tail(ares))
                } else {
                    let em = xal_as_emit_module(tail(ares), cfg);
                    xal_as_finish_output(opts, mod_name, al_at(em, 0), import_pre, pre_mod, al_at(em, 1), t0)
                }
            }
        }
    }
}

/// Parses for `--roots` slicing: depth and f64 checks run now, the non-UTF-8 check after pruning (xal-roots-prune).
// local
fn xal_parse_lisp_for_roots(src: String) -> XalRespair {
    let r = try_parse_lisp(src);
    if (!(al_eq(al_at(r, 0), sym("ok")))) {
        cons(None, concat("parse error: ", (al_at(r, 1)).to_string()))
    } else if al_truthy(&(xal_ast_depth_exceeds_p(vec![cons(al_at(r, 1), 0)], 2048))) {
        cons(None, "AST nesting depth exceeds maximum (2048)")
    } else if al_truthy(&(xal_has_f64_p(vec![al_at(r, 1)]))) {
        cons(
            None,
            "float literal is not modelled by the Lean extractor (f64 values are unmodelled; extraction fails closed)"
        )
    } else {
        cons(true, al_at(r, 1))
    }
}

/// Returns an error message when `--self-test` is combined with extraction or `--alien-s` options (only `--lean` and `--jobs` are allowed).
// local
fn xal_check_self_test_conflicts(opts: HashMap<String, Val>) -> Option<String> {
    if (al_truthy(&(al_map_get_or(opts, "file", None))) ||
        al_truthy(&(al_map_get_or(opts, "out", None))) ||
        al_truthy(&(al_map_get_or(opts, "module-set", None))) ||
        al_truthy(&(al_map_get_or(opts, "roots", None))) ||
        al_truthy(&(al_map_get_or(opts, "emit-prelude", None))) ||
        al_truthy(&(al_map_get_or(opts, "import-prelude", None))) ||
        al_truthy(&(al_map_get_or(opts, "alien-s", None))) ||
        al_truthy(&(al_map_get_or(opts, "stats", None))) ||
        al_truthy(&(xal_check_no_alien_s_flags(opts)))) {
        "--self-test cannot be combined with extraction options (only --lean and --jobs are allowed)"
    } else {
        None
    }
}

/// Returns an error message if any `--alien-s`-only option was passed without `--alien-s`.
// local
fn xal_check_no_alien_s_flags(opts: HashMap<String, Val>) -> Option<String> {
    if (!((al_map_get_or(opts, "sources", None)).is_none())) {
        "--source requires --alien-s"
    } else if (!((al_map_get_or(opts, "quoted-defs", None)).is_none())) {
        "--quoted-def requires --alien-s"
    } else if al_truthy(&(al_map_get_or(opts, "standalone-leaves", None))) {
        "--standalone-leaves requires --alien-s"
    } else if (!((al_map_get_or(opts, "prelude-module", None)).is_none())) {
        "--prelude-module requires --alien-s"
    } else if (!((al_map_get_or(opts, "mmio-model", None)).is_none())) {
        "--mmio-model requires --alien-s"
    } else if (!((al_map_get_or(opts, "isa-oracle", None)).is_none())) {
        "--isa-oracle requires --alien-s"
    } else if al_truthy(&(al_map_get_or(opts, "model-unchecked", None))) {
        "--model-unchecked-as-checked requires --alien-s"
    } else if al_truthy(&(al_map_get_or(opts, "check", None))) {
        "--check requires --alien-s"
    } else if al_truthy(&(al_map_get_or(opts, "verify-lean", None))) {
        "--verify-lean requires --alien-s"
    } else {
        None
    }
}

/// Return true when `p` contains ASCII control bytes unsafe in file paths.
// local
fn xal_path_bad_ctrl_p(p: String, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let c = al_at(p, i);
        ((c < 32) || (c == 127))
    })) {
        true
    } else {
        xal_path_bad_ctrl_p(p, al_wrap((i + 1)), n)
    }
}

/// Strip trailing slashes from a path while preserving `"/"`.
// local
fn xal_strip_slashes(p: String, n: i64) -> String {
    if ((n > 1) && (al_at(p, al_wrap((n - 1))) == 47)) {
        xal_strip_slashes(p, al_wrap((n - 1)))
    } else {
        (&p[0..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Walk every prefix component of `p` via `sys-lstat` and return the first symlinked prefix, or nil.
// local
// !caps: (!fs-ro !try)
fn xal_out_symlink_hit_loop(p: String, i: i64, n: i64) -> Val {
    if (i > n) {
        None
    } else if ((i < n) && (!(al_at(p, i) == 47))) {
        xal_out_symlink_hit_loop(p, al_wrap((i + 1)), n)
    } else {
        let pfx = (&p[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if ((pfx.len() == 0) || (pfx == ".") || (pfx == "..")) {
            xal_out_symlink_hit_loop(p, al_wrap((i + 1)), n)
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
                xal_out_symlink_hit_loop(p, al_wrap((i + 1)), n)
            }
        }
    }
}

/// Return true when two existing paths refer to the same file (via fast stat pre-filter plus `-ef`).
// local
// !caps: (!fs-ro !exec !try)
fn xal_same_file_p(a: String, b: String) -> bool {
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

/// Check whether `out-path` aliases any input path in `inputs`.
// local
// !caps: (!fs-ro !exec !try)
fn xal_aliases_any_p(out_path: String, inputs: Val) -> bool {
    if inputs.is_none() {
        None
    } else if (stringp(head(inputs)) && al_truthy(&(xal_same_file_p(out_path, head(inputs))))) {
        true
    } else {
        xal_aliases_any_p(out_path, tail(inputs))
    }
}

/// Validate `--out` against control bytes, symlinks, input aliasing, directories, and non-regular files (e.g. FIFOs); return error string or nil.
// local
// !caps: (!fs-ro !exec !try)
fn xal_validate_out_path(out_path: Val, inputs: Val) -> Val {
    if out_path.is_none() {
        None
    } else if ((out_path.len() == 0) || al_truthy(&(xal_path_bad_ctrl_p(out_path, 0, out_path.len())))) {
        concat("invalid --out path: ", out_path)
    } else {
        let p = xal_strip_slashes(out_path, out_path.len());
        let shit = xal_out_symlink_hit_loop(p, (if ((p.len() > 0) && (al_at(p, 0) == 47)) { 1 } else { 0 }), p.len());
        if (!shit.is_none()) {
            concat("Security error: refusing symlinked --out path: ", shit)
        } else if al_truthy(&(xal_aliases_any_p(out_path, inputs))) {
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

/// Extract path portion from `--source <path[:defs]>` entries for output alias checking (matching `xal-as-parse-source-spec`).
// local
fn xal_source_paths(srcs: Val, acc: Val) -> Val {
    if srcs.is_none() {
        reverse(acc)
    } else {
        let s = head(srcs);
        let n = s.len();
        let c = xal_as_rfind_byte(s, al_wrap((n - 1)), 58);
        let sl = xal_as_rfind_byte(s, al_wrap((n - 1)), 47);
        let p = if ((c > 0) && (c > sl)) {
            (&s[0..c] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            s
        };
        xal_source_paths(tail(srcs), cons(p, cons(s, acc)))
    }
}

/// Write `text` to `out-path` after validating safety, returning nil on success or an error message string.
// local
// !caps: (!fs !fs-ro !exec !try)
fn xal_safe_write_out(out_path: String, text: String, inputs: Val) -> Val {
    let oerr = xal_validate_out_path(out_path, inputs);
    if (!oerr.is_none()) {
        oerr
    } else {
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
}

/// Read `path` under `xa-try`, returning `(cons t content)` or `(cons nil err-msg)`.
// local
// !caps: (!fs-ro !try)
fn xal_safe_read_file(path: String) -> Val {
    let rd = xa_try(
        (|| {
            read_file(path)
        })
    );
    if (vecp(rd) && al_eq(al_at(rd, 0), sym("ok"))) {
        cons(true, al_at(rd, 1))
    } else {
        cons(None, concat("cannot read file: ", path))
    }
}

/// Reads an Alien source file, extracts it to Lean 4, writes to `--out` or stdout, and optionally prints stats.
// !caps: (!io !fs !exec !try)
pub fn xal_run_extract_file(opts: HashMap<String, Val>) -> i64 {
    let in_path = al_map_get_or(opts, "file", None);
    let out_path = al_map_get_or(opts, "out", None);
    let oerr = (if in_path.is_none() { None } else { xal_validate_out_path(out_path, vec![in_path]) });
    if in_path.is_none() {
        xal_err("missing --file <in.aln> (or pass --self-test / --help)")
    } else if (!al_truthy(&(xal_regular_file_p(in_path)))) {
        xal_err(concat("input file not found: ", in_path))
    } else if (!oerr.is_none()) {
        xal_err(oerr)
    } else {
        let t0 = sys_time_ns();
        let roots_s = al_map_get_or(opts, "roots", None);
        let roots = (if roots_s.is_none() { None } else { xal_split_commas(roots_s, 0, 0, None) });
        let rd = xal_safe_read_file(in_path);
        if head(rd).is_none() {
            xal_err(tail(rd))
        } else {
            let src = tail(rd);
            let pres = (if ((!roots_s.is_none()) && roots.is_none()) { cons(None, "--roots needs at least one name") } else { (if roots.is_none() { xal_parse_lisp_guarded(src) } else { xal_parse_lisp_for_roots(src) }) });
            if head(pres).is_none() {
                xal_err(concat("parse error in ", in_path, ": ", tail(pres)))
            } else {
                let mod_name = al_map_get_or(opts, "module", "AlienExtracted");
                let want_stats = al_map_get_or(opts, "stats", None);
                if (!al_truthy(&(xal_as_valid_lean_mod_p(mod_name)))) {
                    xal_err(concat("invalid Lean --module name: ", mod_name))
                } else {
                    let (ok, res, dcnt, lcnt) = xal_translate_program_roots(
    xal_t18c_lean_erase_forms(tail(pres), None),
    mod_name,
    (if al_truthy(&(opts.get("import-prelude"))) { sym("open") } else { None }),
    roots
);
                    if ok.is_none() {
                        xal_err(res)
                    } else {
                        let ms = xal_ms_since(t0);
                        let st_line = xal_format_stats(dcnt, true, lcnt, ms);
                        if (!out_path.is_none()) {
                            let werr = xal_safe_write_out(out_path, res, vec![in_path]);
                            if (!werr.is_none()) {
                                xal_err(werr)
                            } else {
                                if al_truthy(&(want_stats)) {
                                    print(st_line);
                                }
                                0
                            }
                        } else {
                            xal_write_stdout(res);
                            if al_truthy(&(want_stats)) {
                                xal_write_stderr(concat(st_line, "\n"));
                            }
                            0
                        }
                    }
                }
            }
        }
    }
}

/// Emits the standalone shared AlienPrelude.lean module to `--out` or stdout.
// local
// !caps: (!io !fs !exec !try)
fn xal_run_emit_prelude(opts: HashMap<String, Val>) -> i64 {
    let out_path = al_map_get_or(opts, "out", None);
    let res = xal_emit_prelude_standalone();
    if (!out_path.is_none()) {
        let werr = xal_safe_write_out(out_path, res, None);
        if (!werr.is_none()) {
            xal_err(werr)
        } else {
            0
        }
    } else {
        xal_write_stdout(res);
        0
    }
}

/// Exported `alien-lean` CLI entrypoint dispatching `--help`, `--self-test`, `--alien-s`, `--emit-prelude`, and file extraction.
// !caps: (!io !fs !exec !actors !try)
pub fn xa_cli_main() -> Val {
    let argv = sys_argv();
    let args = (if argv.is_none() { None } else { tail(argv) });
    if args.is_none() {
        xal_err("no arguments given (use --help for usage)")
    } else {
        let pres = xal_parse_args_loop(args, xal_default_opts());
        if head(pres).is_none() {
            if pairp(tail(pres)) {
                xal_err_code(head(tail(pres)), tail(tail(pres)))
            } else {
                xal_err(tail(pres))
            }
        } else {
            let opts = tail(pres);
            if al_truthy(&(opts.get("help"))) {
                xal_print_help()
            } else if al_truthy(&(opts.get("self-test"))) {
                let serr = xal_check_self_test_conflicts(opts);
                if (!serr.is_none()) {
                    xal_err(serr)
                } else {
                    xal_run_self_test(opts)
                }
            } else if al_truthy(&(opts.get("alien-s"))) {
                xal_run_alien_s(opts)
            } else {
                let bad = xal_check_no_alien_s_flags(opts);
                if (!bad.is_none()) {
                    xal_err(bad)
                } else if al_truthy(&(opts.get("emit-prelude"))) {
                    xal_run_emit_prelude(opts)
                } else {
                    xal_run_extract_file(opts)
                }
            }
        }
    }
}

