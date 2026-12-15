// [Alien pure view (rust) | 40 fns, 0 structs | 18 effectful]
// effects: sys-exec=1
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// The --self-test usage line, counted from the live suites so it cannot drift: AIR/M4b targets, -O2 AIR targets,
/// the AIR regress jobs (each xav-air-reg3-tags source air/m4b/-O2, plus reg_gql and reg_tailfall air/m4b), AIR
/// negatives (including the 2 extra trailing-form and handler-omit checks), gcd units and stub-hoist pass units.
pub fn xav_self_test_usage() -> String {
    concat("  --self-test         Run AIR/MIR (", xav_list_len(xav_air_self_test_targets()).to_string(), "x2+", xav_list_len(xav_air_o2_self_test_targets()).to_string(), "xO2 + ", (al_wrap((al_wrap((3 * xav_list_len(xav_air_reg3_tags()))) + 4))).to_string(), " regress + ", (al_wrap((xav_list_len(xav_air_negative_tests()) + 2))).to_string(), " neg), ", xav_list_len(xav_gcd_unit_cases()).to_string(), " gcd + ", xav_list_len(xav_sh_unit_cases()).to_string(), " stub-hoist + ", xav_list_len(xcl_unit_cases()).to_string(), " ct-leaf units & encoder cross-check")
}

/// Print CLI usage and option descriptions for alien-ir-verify.
// !caps: !io
pub fn xav_print_help() -> Val {
    print("Alien Pure Native AIR/MIR CFG Verifier & 0..179 (177-Opcode) Encoder Cross-Checker");
    print("");
    print("Usage: alien-ir-verify [options]");
    print("  --file <aln>        Dump & verify AIR-H/AIR-L CFG/SSA/P1 and x86-64/AArch64 MIR at -O1 and -O2");
    print("  --lib-dir <dir>     Library modules of a --file importing modules it does not define (flattened by the");
    print("                      sibling alien CLI, modules beside the file first; default: the lib/ beside this tool)");
    print("  --arch <arch>       Target architecture for --file / --air-file: x86-64 (default) or aarch64");
    print("  --target <triple>   Target triple: hosted (x86_64-linux, x86-64-linux, aarch64-linux) or freestanding");
    print("                      (x86-64-none, x86_64-none, x86_64-unknown-none, x86-64-unknown-none, x86_64-none-elf,");
    print("                       aarch64-none, arm64-none, aarch64-unknown-none, aarch64-none-elf)");
    print("  --air-file <dump>   Directly verify a dumped AIR, x86-64 MIR, or AArch64 MIR S-expression file");
    print("  --verify-elf-mir <elf>  Bind a closed packed x86-64 ELF to --air-file <mir> under strict MIR policy");
    print("  --strict-unpriv     Enforce Tier B capability-free MIR policy (reject FFI, JIT, I/O, and effectful closures)");
    print("  --allow-priv-isa    With --strict-unpriv: permit only the narrow Typed Alien-S l.isa MIR lowering matrix");
    print("  --check-encoder     Run exhaustive opcode size + ELF64 vs GAS cross-check");
    print("  --ct-check <fn>:<i,j,...>");
    print("                      Two-level constant-time taint check of <fn> with secret parameters i,j,... over");
    print("                      AIR-L (Level A) and post-RA x86-64 or AArch64 (--arch aarch64) MIR (Level B) of --file");
    print("                      (-O1 and -O2) or --air-file (an xa-air-a64-mir-dump selects the AArch64 model)");
    print("                      Repeatable; one value may also list several specs (a:0s,1s,b:0x). Each report shows");
    print("                      ISA, -O level, function, secret parameters and, per violation, its class and a fix hint;");
    print("                      the exit code is nonzero on any violation, so one line can gate CI");
    print("  --ct-check-all      With --file: check every def whose ;; docblock has a ';; ct-check: <i,j,...>' line");
    print("                      (a ';; ct-declassify' docblock line declassifies that def)");
    print("  --ct-declassify <fn> Allow secret branches in <fn> that only select its returned value (repeatable)");
    print("  --ct-level <a|b|both> Restrict --ct-check to one level (default: both)");
    print("  --ct-leaf <elf>     Decode and audit the machine code of every hand-emitted crypto leaf symbol of a -g");
    print("                      x86-64 or AArch64 ELF: allowlisted opcodes, no secret branches or addresses, wiped");
    print("                      vector registers and stack frame at every ret");
    print("  --ct-leaf-hex <hex> Audit a raw instruction stream for --arch (default x86-64)");
    print("  --leaf <sym>        With --ct-leaf: audit exactly these symbols (repeatable, each must exist); with");
    print("                      --ct-leaf-hex: use the policy of this known leaf");
    print(xav_self_test_usage());
    print("  --selftest          Alias for --self-test");
    print("  --jobs <N>          Parallel worker threads for --self-test (1..16, default: 8)");
    print("  --compiler <path>   Compiler binary (default: next to this executable)");
    print("  --legacy-dump       Accept historical -v1 MIR dump roots (reserved; no gate passes it)");
    print("  --strict-binding    Reject an AArch64 csp-v1 AIR binding the post-emission passes left inconsistent");
    print("  --image <exe>       Verify linked x86-64 ELF against --air-file <dump> (rt-air-v1) or inspect layout with --x64-edge-table");
    print("  --x64-edge-table    Print the x86-64 lowering edge table and check that every row is well formed");
    print("  --verbose, -v       Print per-target verification details");
    print("  --help, -h          Show this help message");
    0
}

/// Default helper binaries are siblings of this executable (kernel view via /proc, symlinks
/// resolved), never CWD-relative: running a tool inside an untrusted checkout must not
/// execute that checkout's build/ binaries.  Explicit --flag <path> overrides still win.
/// Find the index of the final '/' separator in a path string, or -1 if none.
pub fn xav_last_slash(s: String, i: i64) -> i64 {
    if (i < 0) {
        -1
    } else if (al_at(s, i) == 47) {
        i
    } else {
        xav_last_slash(s, al_wrap((i - 1)))
    }
}

/// Resolve the directory containing the running verifier binary via /proc/$PPID/exe.
// !caps: !exec
pub fn xav_self_dir() -> Val {
    let ex = sys_exec(vec!["/bin/sh", "-c", "/bin/readlink -f \"/proc/$PPID/exe\" 2>/dev/null"], "");
    let raw = nth(1, ex);
    let n0 = raw.len();
    let out = if ((n0 > 0) && (al_at(raw, al_wrap((n0 - 1))) == 10)) {
        (&raw[0..al_wrap((n0 - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        raw
    };
    let n = out.len();
    if ((nth(0, ex) == 0) && (n > 1) && (al_at(out, 0) == 47)) {
        let i = xav_last_slash(out, al_wrap((n - 1)));
        if (i > 0) {
            (&out[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            "/"
        }
    } else {
        None
    }
}

/// Build a sibling binary path under the verifier's own install directory.
pub fn xav_default_path(dir: Val, name: String) -> String {
    if dir.is_none() {
        ""
    } else if (dir == "/") {
        concat("/", name)
    } else {
        concat(dir, "/", name)
    }
}

/// Populate the default sibling alien-compiler path when --compiler was not supplied.
// !caps: !exec
pub fn xav_fill_defaults(cfg: XaiCfgMap) -> XaiCfgMap {
    if cfg.get("compiler").is_none() {
        map_put(cfg, "compiler", xav_default_path(xav_self_dir(), "alien-compiler"))
    } else {
        cfg
    }
}

/// Construct the default CLI configuration map before argument parsing.
pub fn xav_default_cfg() -> XaiCfgMap {
    let m = HashMap::new();
    let m_2 = map_put(m, "file", None);
    let m_3 = map_put(m_2, "lib-dir", None);
    let m_4 = map_put(m_3, "air-file", None);
    let m_5 = map_put(m_4, "elf-mir", None);
    let m_6 = map_put(m_5, "check-encoder", None);
    let m_7 = map_put(m_6, "self-test", None);
    let m_8 = map_put(m_7, "compiler", None);
    let m_9 = map_put(m_8, "jobs", 8);
    let m_10 = map_put(m_9, "verbose", None);
    let m_11 = map_put(m_10, "strict-unpriv", None);
    let m_12 = map_put(m_11, "allow-priv-isa", None);
    let m_13 = map_put(m_12, "arch", "x86-64");
    let m_14 = map_put(m_13, "arch-explicit", None);
    let m_15 = map_put(m_14, "arch-val", None);
    let m_16 = map_put(m_15, "target-val", None);
    let m_17 = map_put(m_16, "target-arch", None);
    let m_18 = map_put(m_17, "fs-target", None);
    let m_19 = map_put(m_18, "help", None);
    let m_20 = map_put(m_19, "ct-specs", None);
    let m_21 = map_put(m_20, "ct-declass", None);
    let m_22 = map_put(m_21, "ct-level", "both");
    let m_23 = map_put(m_22, "ct-leaf", None);
    let m_24 = map_put(m_23, "ct-leaf-hex", None);
    let m_25 = map_put(m_24, "leaves", None);
    m_25
}

/// Parse a strictly positive decimal integer string for --jobs (capped at 16 to avoid 61-bit wraparound), returning nil on non-digits or overflow.
pub fn xav_parse_pos_int_loop(s: String, i: i64, n: i64, acc: i64) -> Val {
    if (acc > 16) {
        None
    } else if (i >= n) {
        acc
    } else {
        let c = al_at(s, i);
        if ((c >= 48) && (c <= 57)) {
            xav_parse_pos_int_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + al_wrap((c - 48)))))
        } else {
            None
        }
    }
}

/// Map a supported hosted or freestanding `--target` triple string to `(arch . fs-target-p)`, or nil when unknown.
pub fn xav_parse_target_triple(s: String) -> Option<(String, bool)> {
    if ((s == "x86_64-linux") || (s == "x86-64-linux")) {
        cons("x86-64", None)
    } else if (s == "aarch64-linux") {
        cons("aarch64", None)
    } else if ((s == "x86-64-none") ||
        (s == "x86_64-none") ||
        (s == "x86_64-unknown-none") ||
        (s == "x86-64-unknown-none") ||
        (s == "x86_64-none-elf")) {
        cons("x86-64", true)
    } else if ((s == "aarch64-none") ||
        (s == "arm64-none") ||
        (s == "aarch64-unknown-none") ||
        (s == "aarch64-none-elf")) {
        cons("aarch64", true)
    } else {
        None
    }
}

/// Parse CLI flags and option values into the configuration map, rejecting unknown or incomplete flags.
pub fn xav_parse_args_loop(args: XaiStrList, cfg: XaiCfgMap) -> (bool, Val) {
    if args.is_none() {
        if al_truthy(&(cfg.get("help"))) {
            cons(true, cfg)
        } else if (al_truthy(&(cfg.get("allow-priv-isa"))) && (!al_truthy(&(cfg.get("strict-unpriv"))))) {
            cons(None, "--allow-priv-isa requires --strict-unpriv")
        } else if (al_truthy(&(cfg.get("allow-priv-isa"))) && (!al_truthy(&(cfg.get("fs-target"))))) {
            cons(None, "--allow-priv-isa requires a freestanding *-none --target (x86-64-none or aarch64-none)")
        } else if (al_truthy(&(cfg.get("fs-target"))) && (!al_truthy(&(cfg.get("strict-unpriv"))))) {
            cons(
                None,
                concat("freestanding --target ", cfg.get("target-val").to_string(), " requires --strict-unpriv")
            )
        } else {
            cons(true, cfg)
        }
    } else {
        let a = head(args);
        let rem = tail(args);
        if ((a == "--help") || (a == "-h")) {
            xav_parse_args_loop(rem, map_put(cfg, "help", true))
        } else if (a == "--verbose") {
            xav_parse_args_loop(rem, map_put(cfg, "verbose", true))
        } else if (a == "-v") {
            xav_parse_args_loop(rem, map_put(cfg, "verbose", true))
        } else if (a == "--strict-unpriv") {
            xav_parse_args_loop(rem, map_put(cfg, "strict-unpriv", true))
        } else if (a == "--allow-priv-isa") {
            xav_parse_args_loop(rem, map_put(cfg, "allow-priv-isa", true))
        } else if (a == "--arch") {
            if (rem.is_none() || (!((head(rem) == "x86-64") || (head(rem) == "aarch64")))) {
                cons(None, "invalid --arch value (expected x86-64 or aarch64)")
            } else {
                let av = head(rem);
                let tv = cfg.get("target-val");
                if (!cfg.get("arch-val").is_none()) {
                    cons(None, "duplicate --arch flag")
                } else if ((!tv.is_none()) && (!(av == cfg.get("target-arch")))) {
                    cons(None, concat("--arch ", av, " conflicts with --target ", tv))
                } else if ((!tv.is_none()) && al_truthy(&(cfg.get("fs-target")))) {
                    cons(None, concat("--arch cannot override freestanding --target ", tv))
                } else {
                    xav_parse_args_loop(tail(rem), map_put(map_put(map_put(cfg, "arch", av), "arch-explicit", true), "arch-val", av))
                }
            }
        } else if (a == "--target") {
            let tp = (if pairp(rem) { xav_parse_target_triple(head(rem)) } else { None });
            if tp.is_none() {
                cons(
                    None,
                    "invalid --target value (expected x86_64-linux, x86-64-linux, aarch64-linux, x86-64-none, or aarch64-none)"
                )
            } else {
                let tv = head(rem);
                let av = cfg.get("arch-val");
                if (!cfg.get("target-val").is_none()) {
                    cons(None, "duplicate --target flag")
                } else if ((!av.is_none()) && (!(head(tp) == av))) {
                    cons(None, concat("--target ", tv, " conflicts with --arch ", av))
                } else if ((!av.is_none()) && al_truthy(&(tail(tp)))) {
                    cons(None, concat("--arch cannot be combined with freestanding --target ", tv))
                } else {
                    xav_parse_args_loop(tail(rem), map_put(map_put(map_put(map_put(map_put(cfg, "arch", head(tp)), "arch-explicit", true), "fs-target", tail(tp)), "target-val", tv), "target-arch", head(tp)))
                }
            }
        } else if (a == "--check-encoder") {
            xav_parse_args_loop(rem, map_put(cfg, "check-encoder", true))
        } else if ((a == "--self-test") || (a == "--selftest")) {
            xav_parse_args_loop(rem, map_put(cfg, "self-test", true))
        } else if (a == "--jobs") {
            if rem.is_none() {
                cons(None, "missing value for --jobs")
            } else {
                let sv = head(rem);
                let jv = (if (sv.len() == 0) { None } else { xav_parse_pos_int_loop(sv, 0, sv.len(), 0) });
                if (jv.is_none() || (jv < 1) || (jv > 16)) {
                    cons(None, concat("invalid --jobs value (expected 1..16): ", sv))
                } else {
                    xav_parse_args_loop(tail(rem), map_put(cfg, "jobs", jv))
                }
            }
        } else if (a == "--file") {
            if rem.is_none() {
                cons(None, "missing value for --file")
            } else {
                xav_parse_args_loop(tail(rem), map_put(cfg, "file", head(rem)))
            }
        } else if (a == "--lib-dir") {
            if rem.is_none() {
                cons(None, "missing value for --lib-dir")
            } else {
                xav_parse_args_loop(tail(rem), map_put(cfg, "lib-dir", head(rem)))
            }
        } else if (a == "--air-file") {
            if (rem.is_none() || al_truthy(&(cfg.get("air-file")))) {
                cons(None, "expected one --air-file <dump>")
            } else {
                xav_parse_args_loop(tail(rem), map_put(cfg, "air-file", head(rem)))
            }
        } else if (a == "--verify-elf-mir") {
            if (rem.is_none() || al_truthy(&(cfg.get("elf-mir")))) {
                cons(None, "expected one --verify-elf-mir <elf>")
            } else {
                xav_parse_args_loop(tail(rem), map_put(cfg, "elf-mir", head(rem)))
            }
        } else if (a == "--ct-check") {
            if rem.is_none() {
                cons(None, "missing value for --ct-check")
            } else {
                xav_parse_args_loop(tail(rem), map_put(cfg, "ct-specs", xav_append_fast(cfg.get("ct-specs"), xav_ct_split_specs(head(rem)))))
            }
        } else if (a == "--ct-check-all") {
            xav_parse_args_loop(rem, map_put(cfg, "ct-all", true))
        } else if (a == "--ct-declassify") {
            if rem.is_none() {
                cons(None, "missing value for --ct-declassify")
            } else {
                xav_parse_args_loop(tail(rem), map_put(cfg, "ct-declass", cons(head(rem), cfg.get("ct-declass"))))
            }
        } else if (a == "--ct-level") {
            if (rem.is_none() || (!((head(rem) == "a") || (head(rem) == "b") || (head(rem) == "both")))) {
                cons(None, "invalid --ct-level value (expected a, b or both)")
            } else {
                xav_parse_args_loop(tail(rem), map_put(cfg, "ct-level", head(rem)))
            }
        } else if (a == "--ct-leaf") {
            if rem.is_none() {
                cons(None, "missing value for --ct-leaf")
            } else {
                xav_parse_args_loop(tail(rem), map_put(cfg, "ct-leaf", head(rem)))
            }
        } else if (a == "--ct-leaf-hex") {
            if rem.is_none() {
                cons(None, "missing value for --ct-leaf-hex")
            } else {
                xav_parse_args_loop(tail(rem), map_put(cfg, "ct-leaf-hex", head(rem)))
            }
        } else if (a == "--leaf") {
            if rem.is_none() {
                cons(None, "missing value for --leaf")
            } else {
                xav_parse_args_loop(tail(rem), map_put(cfg, "leaves", xav_append_fast(cfg.get("leaves"), vec![head(rem)])))
            }
        } else if (a == "--compiler") {
            if rem.is_none() {
                cons(None, "missing value for --compiler")
            } else {
                xav_parse_args_loop(tail(rem), map_put(cfg, "compiler", head(rem)))
            }
        } else if (a == "--legacy-dump") {
            xav_parse_args_loop(rem, map_put(cfg, "legacy-dump", true))
        } else if (a == "--strict-binding") {
            xav_parse_args_loop(rem, map_put(cfg, "strict-binding", true))
        } else if (a == "--image") {
            if (rem.is_none() || al_truthy(&(cfg.get("image")))) {
                cons(None, "expected one --image <exe>")
            } else {
                xav_parse_args_loop(tail(rem), map_put(cfg, "image", head(rem)))
            }
        } else if (a == "--x64-edge-table") {
            xav_parse_args_loop(rem, map_put(cfg, "x64-edge-table", true))
        } else {
            cons(None, concat("unknown argument: ", a))
        }
    }
}

/// Clean up the scratch directory, print timed PASS/FAIL summary, and return exit code 0 or 1.
// !caps: (!io !fs-ro !exec)
pub fn xav_finish(td: Val, t0: Val, ok_p: bool, msg: String) -> i64 {
    let _rm = xav_rm_rf(td);
    let ms = xav_ms_since(t0);
    if al_truthy(&(ok_p)) {
        print(concat("IR-VERIFY PASS (", ms.to_string(), " ms): ", msg));
        0
    } else {
        xav_write_stderr(concat("IR-VERIFY FAIL (", ms.to_string(), " ms): ", msg, "\n"));
        1
    }
}

/// Lowercase name of the symbol `x`, or nil.
pub fn xav_sym_name(x: Val) -> Option<String> {
    if symbolp(x) {
        string_downcase(x.to_string())
    } else {
        None
    }
}

/// Explicit-stack collector for module names defined and imported across nested `(module ...)` forms.
// local
fn xav_mod_names_stk(fs: Val, stk: Val, dm: HashMap<String, bool>, im: Vec<Val>) -> (HashMap<String, bool>, Vec<Val>) {
    if (!pairp(fs)) {
        if stk.is_none() {
            cons(dm, im)
        } else {
            xav_mod_names_stk(head(stk), tail(stk), dm, im)
        }
    } else {
        let f = head(fs);
        let rem = tail(fs);
        let h = (if pairp(f) { xav_sym_name(head(f)) } else { None });
        let nm = (if (stringp(h) && pairp(tail(f))) { xav_sym_name(nth(1, f)) } else { None });
        if ((h == "import") && stringp(nm)) {
            xav_mod_names_stk(rem, stk, dm, cons(nm, im))
        } else if ((h == "module") && stringp(nm)) {
            xav_mod_names_stk(tail(tail(f)), (if pairp(rem) { cons(rem, stk) } else { stk }), map_put(dm, nm, true), im)
        } else {
            xav_mod_names_stk(rem, stk, dm, im)
        }
    }
}

/// Module names the forms `fs` define and import, as (defined-set . imported-list).
pub fn xav_mod_names(fs: Val, dm: HashMap<String, bool>, im: Vec<Val>) -> (HashMap<String, bool>, Vec<Val>) {
    xav_mod_names_stk(fs, None, dm, im)
}

/// True when some name of `im` is missing from defined-module set `dm`.
pub fn xav_names_missing_p(im: Val, dm: HashMap<String, bool>) -> bool {
    if im.is_none() {
        None
    } else if dm.contains_key(head(im)) {
        xav_names_missing_p(tail(im), dm)
    } else {
        true
    }
}

/// True when the source file `lp` reads and parses and imports a module that it does not define itself (modules
/// defined in the same file are resolved by the compiler, so such a file is verified as is).
// !caps: (!fs-ro !try)
pub fn xav_file_imports_p(lp: String) -> bool {
    let rf = xa_try(
        (|| -> String {
            read_file(lp)
        })
    );
    if vecp(rf) {
        if al_eq(al_at(rf, 0), sym("ok")) {
            {
                let pr = xa_try(
                    (|| {
                        parse_lisp(al_at(rf, 1))
                    })
                );
                if vecp(pr) {
                    if al_eq(al_at(pr, 0), sym("ok")) {
                        {
                            let r = xav_mod_names(al_at(pr, 1), HashMap::new(), None);
                            xav_names_missing_p(tail(r), head(r))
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

/// Executable `alien` CLI beside the compiler `comp`, else beside this verifier, else nil (never a CWD-relative
/// binary, like every other default helper of this tool).
// !caps: (!fs-ro !exec !try)
pub fn xav_sibling_cli(comp: String) -> Option<String> {
    let i = xav_last_slash(comp, al_wrap((comp.len() - 1)));
    let p1 = (if (i > 0) { concat((&comp[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), "/alien") } else { (if (i == 0) { "/alien" } else { "" }) });
    let p2 = xav_default_path(xav_self_dir(), "alien");
    if ((p1.len() > 0) && al_truthy(&(xav_executable_p(p1)))) {
        p1
    } else if ((p2.len() > 0) && al_truthy(&(xav_executable_p(p2)))) {
        p2
    } else {
        None
    }
}

/// Library directory for flattening imports: --lib-dir, else the `lib` directory beside this verifier's directory (the
/// repository's lib/ for build/alien-ir-verify) when it exists, else nil (modules beside the source only).
// !caps: (!fs-ro !exec !try)
pub fn xav_lib_dir(cfg: XaiCfgMap) -> Option<String> {
    if (!cfg.get("lib-dir").is_none()) {
        cfg.get("lib-dir")
    } else {
        let sd = xav_self_dir();
        let i = (if sd.is_none() { -1 } else { xav_last_slash(sd, al_wrap((sd.len() - 1))) });
        let p = if (i > 0) {
            concat((&sd[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), "/lib")
        } else {
            ""
        };
        let sr = if (p.len() > 0) {
            xa_try(
                (|| {
                    sys_stat(p)
                })
            )
        } else {
            None
        };
        let st = (if (vecp(sr) && al_eq(al_at(sr, 0), sym("ok"))) { al_at(sr, 1) } else { None });
        if ((!st.is_none()) && al_truthy(&(nth(3, st)))) {
            p
        } else {
            None
        }
    }
}

/// The configuration the --file dump steps use. The compiler resolves no module paths, so a source that imports a
/// module it does not define is first flattened to one file by the `alien` CLI (`--expand-macros`, modules beside the
/// source, then the library directory) under `td`; "file" then names that copy and "file-label" the original. Returns
/// (ok . cfg-or-msg).
// !caps: (!fs-ro !exec !try)
pub fn xav_resolve_file_cfg(cfg: XaiCfgMap, td: String) -> (bool, Val) {
    let lp = cfg.get("file");
    if (lp.is_none() ||
        (!al_truthy(&(xav_file_exists_p(lp)))) ||
        (!al_truthy(&(xav_file_imports_p(lp))))) {
        cons(true, cfg)
    } else {
        let cli = xav_sibling_cli(cfg.get("compiler"));
        let ld = xav_lib_dir(cfg);
        let out = xav_path_join(td, "flat_src.aln");
        if cli.is_none() {
            cons(
                None,
                concat(lp, " imports modules, but no alien CLI was found next to the compiler or this verifier")
            )
        } else {
            let (ok, msg) = xav_run_cmd(
    append(
        vec![cli, "--compiler", cfg.get("compiler")],
        (if ld.is_none() { None } else { vec!["--lib-dir", ld] }),
        vec!["--file", lp, "--expand-macros", "--out", out]
    ),
    concat("flatten imports of ", lp)
);
            if al_truthy(&(ok)) {
                cons(true, map_put(map_put(cfg, "file", out), "file-label", lp))
            } else {
                cons(
                    None,
                    (if ld.is_none() { concat(msg, " (pass --lib-dir <dir> for library modules)") } else { msg })
                )
            }
        }
    }
}

/// The --file path to report: the original source when its flattened copy is the one verified.
pub fn xav_file_label(cfg: XaiCfgMap) -> String {
    if cfg.get("file-label").is_none() {
        cfg.get("file")
    } else {
        cfg.get("file-label")
    }
}

/// Verify a source file's AIR-H, AIR-L, and MIR in both baseline and shaken -O2 builds.
// !caps: (!io !fs-ro !exec !try)
pub fn xav_run_file_mode(cfg: XaiCfgMap, td: String, t0: Val) -> i64 {
    let comp = cfg.get("compiler");
    let lp = cfg.get("file");
    let lbl = xav_file_label(cfg);
    if (!al_truthy(&(xav_file_exists_p(lp)))) {
        xav_finish(td, t0, None, concat("source file not found: ", lp))
    } else {
        let rt_tbls = xav_make_rt_tables_opts(cfg.get("strict-unpriv"));
        let (ok1, m1, af1, mf1, mi1) = xav_verify_lisp_air_rt(comp, lp, td, "file_air", None, rt_tbls);
        if ok1.is_none() {
            xav_finish(td, t0, None, concat(lbl, " (AIR): ", m1))
        } else {
            let (ok2, m2, af2, mf2, mi2) = xav_verify_lisp_air_rt(comp, lp, td, "file_m4b", true, rt_tbls);
            if ok2.is_none() {
                xav_finish(td, t0, None, concat(lbl, " (AIR m4b): ", m2))
            } else {
                let (ok3, m3, af3, mf3, mi3) = xav_verify_lisp_air_o2_rt(comp, lp, td, "file_air_o2", rt_tbls);
                if ok3.is_none() {
                    xav_finish(td, t0, None, concat(lbl, " (AIR -O2): ", m3))
                } else {
                    let (ok4, m4, af4, mf4, mi4) = xav_verify_lisp_air_m4b_o2_rt(comp, lp, td, "file_air_m4b_o2", rt_tbls);
                    if ok4.is_none() {
                        xav_finish(td, t0, None, concat(lbl, " (AIR m4b -O2): ", m4))
                    } else {
                        xav_finish(td, t0, true, concat("file=", lbl, " air(air_fns=", af1.to_string(), ",mir_fns=", mf1.to_string(), ",mir_insts=", mi1.to_string(), ")", " air-m4b(air_fns=", af2.to_string(), ",mir_fns=", mf2.to_string(), ",mir_insts=", mi2.to_string(), ")", " air-o2(air_fns=", af3.to_string(), ",mir_fns=", mf3.to_string(), ",mir_insts=", mi3.to_string(), ")", " air-m4b-o2(air_fns=", af4.to_string(), ",mir_fns=", mf4.to_string(), ",mir_insts=", mi4.to_string(), ")"))
                    }
                }
            }
        }
    }
}

/// Source-file mode for the selected --arch, after imports are resolved (xav-resolve-file-cfg).
// !caps: (!io !fs-ro !exec !try)
pub fn xav_run_file_modes(cfg: XaiCfgMap, td: String, t0: Val) -> i64 {
    let rc = xav_resolve_file_cfg(cfg, td);
    if (!al_truthy(&(head(rc)))) {
        xav_finish(td, t0, None, tail(rc))
    } else if (cfg.get("arch") == "aarch64") {
        xav_a64_run_file_mode(tail(rc), td, t0)
    } else {
        xav_run_file_mode(tail(rc), td, t0)
    }
}

/// Split one --ct-check value into specs: a comma at bracket depth 0 starts a new spec only when the next segment
/// names a function ("fn:..."), so "f:0s,1s" stays one spec and "f:0s,1s,g:0x" yields two.
// local
fn xav_ct_split_specs(s: String) -> XaiStrList {
    xav_ct_merge_segs(xav_ct_segs(s, 0, 0, 0, None), None)
}

/// Depth-0 comma segments of s from i (start = current segment start).
// local
fn xav_ct_segs(s: String, i: i64, start: i64, depth: i64, acc: XaiStrList) -> XaiStrList {
    if (i >= s.len()) {
        reverse(cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    } else if (al_at(s, i) == 91) {
        xav_ct_segs(s, al_wrap((i + 1)), start, al_wrap((depth + 1)), acc)
    } else if (al_at(s, i) == 93) {
        xav_ct_segs(s, al_wrap((i + 1)), start, al_wrap((depth - 1)), acc)
    } else if ((al_at(s, i) == 44) && (depth == 0)) {
        xav_ct_segs(s, al_wrap((i + 1)), al_wrap((i + 1)), depth, cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    } else {
        xav_ct_segs(s, al_wrap((i + 1)), start, depth, acc)
    }
}

/// Rejoin segments: a segment with ':' opens a spec, any other segment continues the open spec's index list.
// local
fn xav_ct_merge_segs(segs: XaiStrList, acc: XaiStrList) -> XaiStrList {
    if segs.is_none() {
        reverse(acc)
    } else if (acc.is_none() || (string_find(head(segs), ":", 0) >= 0)) {
        xav_ct_merge_segs(tail(segs), cons(head(segs), acc))
    } else {
        xav_ct_merge_segs(tail(segs), cons(concat(head(acc), ",", head(segs)), tail(acc)))
    }
}

/// Name defined by a trimmed source line "(def name ..." / "(def- name ..." (non-generic headers), else nil.
// local
fn xav_ct_def_name(ln: String) -> Val {
    let k = (if al_truthy(&(xav_str_starts_with_p(ln, "(def "))) { 5 } else { (if al_truthy(&(xav_str_starts_with_p(ln, "(def- "))) { 6 } else { -1 }) });
    if ((k < 0) || (k >= ln.len()) || (al_at(ln, k) == 40)) {
        None
    } else {
        let e = xav_ct_tok_end(ln, k);
        if (e > k) {
            (&ln[k..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            None
        }
    }
}

/// End of the symbol token of s starting at i (stops at whitespace or a paren).
// local
fn xav_ct_tok_end(s: String, i: i64) -> i64 {
    if ((i >= s.len()) ||
        al_truthy(&(xav_is_ws(al_at(s, i)))) ||
        (al_at(s, i) == 40) ||
        (al_at(s, i) == 41)) {
        i
    } else {
        xav_ct_tok_end(s, al_wrap((i + 1)))
    }
}

/// Scan source lines for ';; ct-check: <indices>' and ';; ct-declassify' docblock lines and attach them to the def that
/// follows: (values specs declassified-names orphan-line). An annotation whose docblock does not end at a
/// "(def name" / "(def- name" header is an orphan (orphan-line = its 1-based line, else 0), so it fails closed; an
/// empty or duplicate ';; ct-check:' line returns -line. ';; ct-declassify' must match exactly; at = newest annotation line.
// local
fn xav_ct_annots(lines: XaiStrList, no: i64, at: i64, pend: String, dc: bool, specs: XaiStrList, decl: XaiStrList, orph: i64) -> Val {
    let open_p = (if al_truthy(&(dc)) { dc } else { (pend.len() > 0) });
    if lines.is_none() {
        (reverse(specs), decl, (if ((orph == 0) && al_truthy(&(open_p))) { at } else { orph }))
    } else {
        let ln = xav_trim(head(lines));
        let n1 = al_wrap((no + 1));
        if al_truthy(&(xav_str_starts_with_p(ln, ";; ct-check:"))) {
            let p = xav_trim((&ln[12..ln.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            if ((p.len() == 0) || (pend.len() > 0)) {
                (None, None, al_wrap((0 - n1)))
            } else {
                xav_ct_annots(tail(lines), n1, n1, p, dc, specs, decl, orph)
            }
        } else if (ln == ";; ct-declassify") {
            xav_ct_annots(tail(lines), n1, n1, pend, true, specs, decl, orph)
        } else if al_truthy(&(xav_str_starts_with_p(ln, ";"))) {
            xav_ct_annots(tail(lines), n1, at, pend, dc, specs, decl, orph)
        } else {
            let nm = xav_ct_def_name(ln);
            xav_ct_annots(tail(lines), n1, 0, "", None, (if (stringp(nm) && (pend.len() > 0)) { cons(concat(nm, ":", pend), specs) } else { specs }), (if (stringp(nm) && al_truthy(&(dc))) { cons(nm, decl) } else { decl }), (if ((orph == 0) && nm.is_none() && al_truthy(&(open_p))) { at } else { orph }))
        }
    }
}

/// Add the --ct-check-all source annotations of --file to the spec and declassify lists: (pair ok-p cfg-or-error).
// local
// !caps: (!fs-ro !try)
fn xav_ct_add_annots(cfg: XaiCfgMap) -> (bool, Val) {
    let f = cfg.get("file");
    if (!al_truthy(&(cfg.get("ct-all")))) {
        cons(true, cfg)
    } else if (f.is_none() || (!al_truthy(&(xav_file_exists_p(f))))) {
        cons(None, "--ct-check-all requires an existing --file <aln>")
    } else {
        let rf = xa_try(
            (|| -> String {
                read_file(f)
            })
        );
        if (!(vecp(rf) && al_eq(al_at(rf, 0), sym("ok")))) {
            cons(
                None,
                concat("--ct-check-all: cannot read ", f, ": ", (if vecp(rf) { al_at(rf, 1) } else { rf }).to_string())
            )
        } else {
            let (specs, decl, orph) = xav_ct_annots(xav_split_lines(al_at(rf, 1)), 0, 0, "", None, None, None, 0);
            if (orph < 0) {
                cons(
                    None,
                    concat("--ct-check-all: ", f, ":", (al_wrap((0 - orph))).to_string(), ": empty ';; ct-check:' annotation or a second ", "';; ct-check:' line in the same docblock (put every spec on one line: ';; ct-check: 0s,1s')")
                )
            } else if (orph > 0) {
                cons(
                    None,
                    concat("--ct-check-all: ", f, ":", orph.to_string(), ": ct-check / ct-declassify annotation is not attached to a ", "(def name ...) or (def- name ...) header (the docblock must end directly above it)")
                )
            } else if specs.is_none() {
                cons(None, concat("--ct-check-all: no ';; ct-check: <i,j,...>' docblock annotations in ", f))
            } else {
                cons(
                    true,
                    map_put(map_put(cfg, "ct-specs", xav_append_fast(cfg.get("ct-specs"), specs)), "ct-declass", xav_append_fast(decl, cfg.get("ct-declass")))
                )
            }
        }
    }
}

/// Final CI verdict line over all reports: "CT-CHECK SUMMARY PASS|FAIL: ..." naming the ISA, -O levels and CT levels.
// local
// !caps: !io
fn xav_ct_summary(r: (i64, i64), isa: String, opts: String, lvl: String) -> i64 {
    let n = al_wrap((r.0 + r.1));
    let lv = (if (lvl == "a") { "Level A AIR-L" } else { (if (lvl == "b") { "Level B post-RA MIR" } else { "Level A AIR-L + Level B post-RA MIR" }) });
    print(concat("CT-CHECK SUMMARY ", (if (r.1 == 0) { "PASS" } else { "FAIL" }), ": ", r.0.to_string(), " of ", n.to_string(), " checks passed, ", r.1.to_string(), " failed (isa=", isa, ", ", opts, ", ", lv, ")"));
    if (r.1 == 0) {
        0
    } else {
        1
    }
}

/// Constant-time taint mode: check every --ct-check spec (and --ct-check-all annotation) against --air-file, or against
/// the -O1 and -O2 dumps of --file produced by the compiler; prints a summary and exits 0 only when every check passes.
// !caps: (!io !fs-ro !exec !try)
pub fn xav_run_ct_mode(cfg0: XaiCfgMap, t0: Val) -> i64 {
    let ar = xav_ct_add_annots(cfg0);
    if head(ar).is_none() {
        xav_err(tail(ar))
    } else {
        let cfg = tail(ar);
        let specs = cfg.get("ct-specs");
        let lvl = cfg.get("ct-level");
        let dc = cfg.get("ct-declass");
        let isa = (if (cfg.get("arch") == "aarch64") { "aarch64" } else { "x86-64" });
        if (!cfg.get("air-file").is_none()) {
            xav_ct_summary(xcb_run_dump(cfg.get("air-file"), specs, "dump", lvl, dc, xav_make_rt_tables()), "from dump", "dump", lvl)
        } else if cfg.get("file").is_none() {
            xav_err("--ct-check requires --file <aln> or --air-file <dump>")
        } else if (!al_truthy(&(xav_file_exists_p(cfg.get("file"))))) {
            xav_err(concat("source file not found: ", cfg.get("file")))
        } else if (!al_truthy(&(xav_file_exists_p(cfg.get("compiler"))))) {
            xav_err(concat("compiler not found: ", cfg.get("compiler")))
        } else {
            let td_res = xav_mktemp_dir();
            if head(td_res).is_none() {
                xav_err(tail(td_res))
            } else {
                let rc = xav_resolve_file_cfg(cfg, tail(td_res));
                let r = if al_truthy(&(head(rc))) {
                    xcb_run_file(
                        cfg.get("compiler"),
                        tail(rc).get("file"),
                        tail(td_res),
                        specs,
                        lvl,
                        dc,
                        (isa == "aarch64")
                    )
                } else {
                    None
                };
                xav_rm_rf(tail(td_res));
                if al_truthy(&(head(rc))) {
                    xav_ct_summary(r, isa, "-O1 and -O2", lvl)
                } else {
                    xav_err(tail(rc))
                }
            }
        }
    }
}

/// Dispatch binary binding before the dump-only and CT modes so it cannot accidentally report their PASS.
// local
// !caps: (!io !fs !exec !try)
fn xav_run_elf_mir_mode(cfg: XaiCfgMap, t0: Val) -> i64 {
    let elf = cfg.get("elf-mir");
    let mir = cfg.get("air-file");
    let comp = cfg.get("compiler");
    if (mir.is_none() ||
        (!(cfg.get("arch") == "x86-64")) ||
        al_truthy(&(cfg.get("file"))) ||
        al_truthy(&(cfg.get("check-encoder"))) ||
        al_truthy(&(cfg.get("self-test"))) ||
        al_truthy(&(cfg.get("ct-leaf"))) ||
        al_truthy(&(cfg.get("ct-leaf-hex"))) ||
        al_truthy(&(cfg.get("ct-specs"))) ||
        al_truthy(&(cfg.get("ct-all")))) {
        xav_err("--verify-elf-mir requires --air-file <x86-64 MIR dump> and no other verifier mode")
    } else if (!al_truthy(&(xav_file_exists_p(elf)))) {
        xav_err(concat("ELF file not found: ", elf))
    } else if (!al_truthy(&(xav_file_exists_p(mir)))) {
        xav_err(concat("MIR dump not found: ", mir))
    } else if (!al_truthy(&(xav_executable_p(comp)))) {
        xav_err(concat("encoder compiler not executable: ", comp))
    } else {
        let td = xav_mktemp_dir();
        if (!al_truthy(&(head(td)))) {
            xav_err(tail(td))
        } else {
            let err = xav_elf_bind_files(elf, mir, comp, tail(td));
            xav_finish(tail(td), t0, (err == ""), (if (err == "") { "packed ELF text and jump-table bytes match verified MIR" } else { err }))
        }
    }
}

/// `--x64-edge-table`: print the x86-64 lowering edge table and every runtime name it accounts for as S-expressions
/// (read by tests/compiler/w13_x64_edge_table_test.aln), passing only when every row is well formed; with
/// `--image <exe>` also print the linked-image layout (xav-elf-image-layout) and require a supported one.
// local
// !caps: (!io !fs-ro !exec !try)
fn xav_run_x64_edge_table_mode(cfg: XaiCfgMap, t0: Val) -> i64 {
    let rows = xav_x64_lower_edges();
    let err0 = xav_x64_lower_edges_err(rows);
    let img = cfg.get("image");
    let uerr = (if ((err0 == "") && img.is_none()) { xav_fpre_decoder_unit_tests() } else { "" });
    let img_rf = if (img.is_none() || (!al_truthy(&(xav_file_exists_p(img))))) {
        None
    } else {
        xa_try(
            (|| -> String {
                read_file(img)
            })
        )
    };
    let lay = if (vecp(img_rf) && al_eq(al_at(img_rf, 0), sym("ok"))) {
        xav_elf_image_layout(al_at(img_rf, 1))
    } else {
        None
    };
    let err = (if (!(err0 == "")) { err0 } else { (if (!(uerr == "")) { uerr } else { (if ((!img.is_none()) && (lay.is_none() || (al_at(lay, 0) == 0))) { concat("unsupported linked image layout: ", img) } else { "" }) }) });
    print(
        format_sexp(
            vec![
                sym("x64-lower-edges"),
                cons(sym("rows"), rows),
                cons(sym("names"), xav_x64_lower_edge_names(rows, None))
            ]
        )
    );
    if lay.is_none() {
        None;
    } else {
        print(format_sexp(vec![sym("image-layout"), al_at(lay, 0), al_at(lay, 1), al_at(lay, 2), al_at(lay, 3), al_at(lay, 4)]));
    }
    xav_finish(None, t0, (err == ""), (if (err == "") { concat("x64-edge-table rows=", xav_list_len(rows).to_string()) } else { err }))
}

/// `--air-file <dump> --image <exe>`: verify a linked x86-64 ELF against its `(rt-air-v1 ...)` MIR dump.
// local
// !caps: (!io !fs !exec !try)
fn xav_run_image_mode(cfg: XaiCfgMap, t0: Val) -> i64 {
    let img = cfg.get("image");
    let ap = cfg.get("air-file");
    let comp = cfg.get("compiler");
    if ap.is_none() {
        xav_err("--image requires --air-file <dump> or --x64-edge-table")
    } else if (!al_truthy(&(xav_file_exists_p(img)))) {
        xav_err(concat("ELF image not found: ", img))
    } else if (!al_truthy(&(xav_file_exists_p(ap)))) {
        xav_err(concat("MIR dump not found: ", ap))
    } else if (!al_truthy(&(xav_executable_p(comp)))) {
        xav_err(concat("encoder compiler not executable: ", comp))
    } else {
        let td = xav_mktemp_dir();
        if (!al_truthy(&(head(td)))) {
            xav_err(tail(td))
        } else {
            let err = xav_fpre_verify_image_files(img, ap, comp, tail(td));
            xav_finish(tail(td), t0, (err == ""), (if (err == "") { concat("linked image verified: ", img) } else { err }))
        }
    }
}

/// Decode a dump root form once into `(isa . kind)` (`("x86-64" . "mir")`, `("aarch64" . "mir")`, `("any" . "air")`), or nil.
pub fn xav_dump_root_isa_kind(form: Val) -> Option<(String, String)> {
    if (!pairp(form)) {
        None
    } else {
        let id = xav_air_id(head(form));
        if ((id == "xa-air-mir-dump") || (id == "xa-air-mir-dump-v2")) {
            cons("x86-64", "mir")
        } else if ((id == "xa-air-a64-mir-dump-v2") || (id == "xa-air-a64-mir-dump")) {
            cons("aarch64", "mir")
        } else if (id == "air-module") {
            cons("any", "air")
        } else {
            None
        }
    }
}

/// Verify one parsed dump form with format-preserving `(isa, kind)` binding when `req-arch` is non-nil (`fs-target-p` enforces MIR root).
pub fn xav_verify_dump_form_bound_rt(form: Val, rt_tbls: Vec<Val>, req_arch: Val, fs_target_p: bool) -> (bool, String, i64, i64, i64) {
    let rk = xav_dump_root_isa_kind(form);
    if ((!req_arch.is_none()) && al_truthy(&(fs_target_p)) && (rk.is_none() || (!(tail(rk) == "mir")))) {
        (None, concat("freestanding target ", req_arch.to_string(), " requires a MIR dump (got ", if rk.is_none() {
            (if pairp(form) { head(form).to_string() } else { "non-list" })
        } else {
            tail(rk)
        }, ")"), 0, 0, 0)
    } else if ((!req_arch.is_none()) &&
        (!rk.is_none()) &&
        (!(head(rk) == "any")) &&
        (!(head(rk) == req_arch))) {
        (None, concat("dump root ISA ", head(rk), " does not match requested target/arch ", req_arch.to_string()), 0, 0, 0)
    } else if ((!req_arch.is_none()) &&
        al_truthy(&(fs_target_p)) &&
        (!rk.is_none()) &&
        (tail(rk) == "mir") &&
        (xav_list_len(form) >= 5) &&
        (nth(4, form)).is_none()) {
        (None, concat("freestanding target ", req_arch.to_string(), " requires MIR functions in dump"), 0, 0, 0)
    } else if ((!rk.is_none()) && (head(rk) == "aarch64")) {
        xav_a64_verify_form_rt(form, rt_tbls)
    } else {
        xav_verify_air_form_rt(form, rt_tbls)
    }
}

/// Read, parse once, and verify an `--air-file` dump with optional explicit ISA / freestanding MIR-root binding.
// !caps: (!fs-ro !try)
pub fn xav_verify_air_file_bound_rt(air_path: String, rt_tbls: Vec<Val>, req_arch: Val, fs_target_p: bool) -> (bool, String, i64, i64, i64) {
    if (!al_truthy(&(xav_file_exists_p(air_path)))) {
        (None, concat("AIR file not found: ", air_path), 0, 0, 0)
    } else {
        let rf = xa_try(
            (|| -> String {
                read_file(air_path)
            })
        );
        if (!(vecp(rf) && al_eq(al_at(rf, 0), sym("ok")))) {
            (None, concat("AIR read error in ", air_path, ": ", (al_at(rf, 1)).to_string()), 0, 0, 0)
        } else {
            let pr = try_parse_lisp(al_at(rf, 1));
            if (!(vecp(pr) && al_eq(al_at(pr, 0), sym("ok")))) {
                (None, concat("AIR parse error in ", air_path, ": ", (al_at(pr, 1)).to_string()), 0, 0, 0)
            } else {
                let forms = al_at(pr, 1);
                if forms.is_none() {
                    (None, concat("empty AIR file: ", air_path), 0, 0, 0)
                } else if (!tail(forms).is_none()) {
                    (None, concat("unexpected top-level forms after the AIR dump in ", air_path), 0, 0, 0)
                } else {
                    xav_verify_dump_form_bound_rt(head(forms), rt_tbls, req_arch, fs_target_p)
                }
            }
        }
    }
}

/// Build a D-deep nested `(module mN ...)` form in O(1) stack for `xav-mod-names` regression testing.
// local
fn xav_nest_mod_form(n: i64, inner: Val) -> Val {
    if (n <= 0) {
        inner
    } else {
        xav_nest_mod_form(al_wrap((n - 1)), vec![sym("module"), string_to_symbol(concat("m", n.to_string())), inner])
    }
}

/// Verify explicit-stack O(N) `xav-mod-names` on 2000-deep nested modules and missing-import detection.
// local
fn xav_cli_hardening_ok_p() -> bool {
    let f_ok = vec![xav_nest_mod_form(2000, vec![sym("import"), sym("m1")])];
    let r_ok = xav_mod_names(f_ok, HashMap::new(), None);
    let f_miss = vec![xav_nest_mod_form(2000, vec![sym("import"), sym("ext_mod")])];
    let r_miss = xav_mod_names(f_miss, HashMap::new(), None);
    if (!(al_truthy(&(xav_names_missing_p(tail(r_ok), head(r_ok)))))) {
        xav_names_missing_p(tail(r_miss), head(r_miss))
    } else {
        None
    }
}

/// Exported CLI entrypoint dispatching dump, binary binding, source and self-test modes.
// !caps: (!io !fs !exec !actors !try)
pub fn xa_cli_main() -> Val {
    let t0 = sys_time_ns();
    let pres = xav_parse_args_loop(tail(sys_argv()), xav_default_cfg());
    if head(pres).is_none() {
        xav_err(tail(pres))
    } else {
        let cfg = xav_fill_defaults(tail(pres));
        if al_truthy(&(cfg.get("help"))) {
            xav_print_help()
        } else if (al_truthy(&(cfg.get("x64-edge-table"))) &&
            (al_truthy(&(cfg.get("air-file"))) ||
                al_truthy(&(cfg.get("elf-mir"))) ||
                al_truthy(&(cfg.get("file"))))) {
            xav_err("--x64-edge-table cannot verify a MIR dump or Alien source")
        } else if al_truthy(&(cfg.get("x64-edge-table"))) {
            xav_run_x64_edge_table_mode(cfg, t0)
        } else if al_truthy(&(cfg.get("image"))) {
            xav_run_image_mode(cfg, t0)
        } else if al_truthy(&(cfg.get("elf-mir"))) {
            xav_run_elf_mir_mode(cfg, t0)
        } else if (!cfg.get("ct-leaf").is_none()) {
            if (!al_truthy(&(xav_file_exists_p(cfg.get("ct-leaf"))))) {
                xav_err(concat("ELF file not found: ", cfg.get("ct-leaf")))
            } else {
                xav_finish(None, t0, xcl_run_elf(cfg.get("ct-leaf"), cfg.get("leaves")), concat("ct-leaf ", cfg.get("ct-leaf")))
            }
        } else if (!cfg.get("ct-leaf-hex").is_none()) {
            xav_finish(None, t0, xcl_run_hex(
                cfg.get("ct-leaf-hex"),
                cfg.get("arch"),
                (if cfg.get("leaves").is_none() { None } else { head(cfg.get("leaves")) })
            ), "ct-leaf-hex")
        } else if (al_truthy(&(cfg.get("ct-all"))) || (!cfg.get("ct-specs").is_none())) {
            xav_run_ct_mode(cfg, t0)
        } else if (!cfg.get("air-file").is_none()) {
            let ap = cfg.get("air-file");
            let rt0 = xav_make_rt_tables_opts(cfg.get("strict-unpriv"));
            let rt1 = (if al_truthy(&(cfg.get("allow-priv-isa"))) { xav_rt_with_allow_priv_isa(rt0) } else { rt0 });
            let rt2 = (if al_truthy(&(cfg.get("legacy-dump"))) { xav_a64_csp_legacy_tbls(rt1) } else { rt1 });
            let rt_tbls = (if al_truthy(&(cfg.get("strict-binding"))) { xav_a64_csp_strict_tbls(rt2) } else { rt2 });
            let req_arch = (if al_truthy(&(cfg.get("arch-explicit"))) { cfg.get("arch") } else { None });
            let fs_p = (!cfg.get("fs-target").is_none());
            let (ok, msg, af, mf, mi) = xav_verify_air_file_bound_rt(ap, rt_tbls, req_arch, fs_p);
            if al_truthy(&(ok)) {
                xav_finish(None, t0, true, concat("air-file=", ap, " air_fns=", af.to_string(), " mir_fns=", mf.to_string(), " mir_insts=", mi.to_string()))
            } else {
                xav_finish(None, t0, None, concat(ap, ": ", msg))
            }
        } else if (al_truthy(&(cfg.get("self-test"))) ||
            al_truthy(&(cfg.get("check-encoder"))) ||
            (!cfg.get("file").is_none())) {
            let comp = cfg.get("compiler");
            if (!al_truthy(&(xav_file_exists_p(comp)))) {
                xav_err(concat("compiler not found: ", comp))
            } else {
                let td_res = xav_mktemp_dir();
                if head(td_res).is_none() {
                    xav_err(tail(td_res))
                } else {
                    let td = tail(td_res);
                    if al_truthy(&(cfg.get("self-test"))) {
                        if (!al_truthy(&(xav_cli_hardening_ok_p()))) {
                            xav_finish(td, t0, None, "xav-mod-names deep module regression check failed")
                        } else {
                            let (ok, msg) = xav_run_self_test(comp, td, cfg.get("verbose"), cfg.get("jobs"));
                            xav_finish(td, t0, ok, msg)
                        }
                    } else if al_truthy(&(cfg.get("check-encoder"))) {
                        let (ok, msg) = xav_run_check_encoder(comp, td);
                        xav_finish(td, t0, ok, msg)
                    } else {
                        xav_run_file_modes(cfg, td, t0)
                    }
                }
            }
        } else {
            xav_print_help();
            1
        }
    }
}

