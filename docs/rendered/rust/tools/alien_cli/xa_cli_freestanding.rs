// [Alien pure view (rust) | 41 fns, 0 structs | 18 effectful]
// effects: sys-exec=3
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

/// Consume a repeatable non-empty string flag (--quoted-def, --source), rejecting control chars.
pub fn xac_take_rep_str(flag: String, rest: XacStrlist, opts: XacOpts, key: String) -> XacResult<Val> {
    if rest.is_none() {
        cons(None, concat("missing value for ", flag))
    } else {
        let val = head(rest);
        if ((val.len() == 0) || al_truthy(&(xac_has_bad_path_ctrl_p(val)))) {
            cons(None, concat("invalid ", flag, " value (empty or contains control characters)"))
        } else {
            xac_parse_args_loop(tail(rest), map_put(opts, key, cons(val, al_map_get_or(opts, key, None))))
        }
    }
}

/// Print freestanding Typed Alien-S compilation and --lean --alien-s passthrough CLI flags.
// !caps: !io
pub fn xac_print_help_freestanding() -> i64 {
    print("");
    print("Freestanding Typed Alien-S (--target x86-64-none / aarch64-none) & --lean --alien-s:");
    print("  --alien-s                 Explicit Typed Alien-S mode (implied on *-none; selects Alien-S in --lean)");
    print("  --quoted-def <d1,d2,...>  Extract Typed Alien-S forms from 0-arg quoted defs in --file (repeatable)");
    print("  --out-bin <path>          Emit flat position-independent machine code bytes");
    print("  --emit-symmap <path>      Emit deterministic symbol/layout/reloc/SHA-256 manifest (.json for JSON)");
    print("  --emit-mir <path>         Emit canonical post-RA MIR dump");
    print("  --base-addr <addr>        Page-aligned virtual load address for --out-elf (decimal or 0x-hex)");
    print("  --phys-addr <addr>        Page-aligned physical load address for --out-elf (required for high-half VA)");
    print("  --entry <leaf>            Entry leaf name for --out-elf e_entry (default: first leaf)");
    print("  --section <name>          Executable section name for --out-obj (default: .text)");
    print("  --sym-prefix <pfx>        Optional symbol prefix for emitted ELF/C/symmap leaf names");
    print("  --leaf-align <1|4|16|32|64> Per-leaf alignment in bytes (default: 32; 1 rejected on aarch64-none)");
    print("  --trap-mode <inline|extern|sym:NAME> Bounds-trap lowering (default: inline; extern/sym: --out-obj only)");
    print("  --allow-priv-isa          Permit target-matching privileged ISA intrinsics (off by default)");
    print("  --allow-fp-simd           Permit hardware popcnt in non-ISR leaves (off by default)");
    print("  --ir-verify-bin <path>    Path to native alien-ir-verify binary for --verify-ir");
    print("  --source <file[:d1,...]>  Repeatable multi-source input for --lean --alien-s (excludes --file)");
    print("  --standalone-leaves       Allow standalone runtime-leaf quoted defs in --lean --alien-s");
    print("  --roots <a,b,...>         Extract only listed roots and transitive callees in --lean --alien-s");
    print("  --emit-prelude            Emit versioned Init-only AlienSModel.lean prelude in --lean --alien-s");
    print("  --import-prelude          Import shared prelude module in --lean --alien-s");
    print("  --prelude-module <Mod>    Override imported prelude module name (requires --import-prelude)");
    print("  --mmio-model <trace|ram>  MMIO semantics for --lean --alien-s (default: trace)");
    print("  --isa-oracle <x86-64|aarch64> Target-gated privileged ISA oracle for --lean --alien-s");
    print("  --model-unchecked-as-checked Model at-unchecked as checked loads in --lean --alien-s");
    print("  --check                   Drift-check extracted Lean output against --out in --lean --alien-s");
    print("  --verify-lean             Run Lean elaboration check on extracted output in --lean --alien-s");
    print("  --lean-exe <path>         Path to lean executable forwarded as alien-lean --lean <path>");
    0
}

/// Map any internal CLI options key back to its user-facing flag spelling for fail-closed diagnostics.
pub fn xac_fs_flag_name(opts: XacOpts, k: String) -> String {
    if (k == "bin") {
        "--out-elf"
    } else if (k == "manifest") {
        "--aln-manifest"
    } else if (k == "o2") {
        "-O2"
    } else if (k == "o1-set") {
        "-O1"
    } else if (k == "debug-info") {
        "-g"
    } else if (k == "warn-mask") {
        "--warn"
    } else if (k == "warn-error") {
        "-Werror"
    } else if (k == "runtime-set") {
        "--runtime"
    } else if (k == "quoted-defs-rev") {
        "--quoted-def"
    } else if (k == "sources-rev") {
        "--source"
    } else if (k == "debug-prefix-map-rev") {
        "--debug-prefix-map"
    } else if (k == "target-set") {
        "--target"
    } else if (k == "freestanding") {
        "--freestanding"
    } else {
        xac_flag_for_key(opts, k)
    }
}

/// Strict positive allowlist of CLI option keys permitted on freestanding (*-none) compile targets.
pub fn xac_fs_allowed_key_p(k: String) -> bool {
    (
        (k == "target") ||
        (
            (k == "target-set") ||
            (
                (k == "alien-s") ||
                (
                    (k == "file") ||
                    (
                        (k == "orig-file") ||
                        (
                            (k == "quoted-defs-rev") ||
                            (
                                (k == "o1-set") ||
                                (
                                    (k == "o2") ||
                                    (
                                        (k == "caps") ||
                                        (
                                            (k == "compiler") ||
                                            (
                                                (k == "ir-verify-bin") ||
                                                (
                                                    (k == "json") ||
                                                    (
                                                        (k == "out-obj") ||
                                                        (
                                                            (k == "bin") ||
                                                            (
                                                                (k == "out-bin") ||
                                                                (
                                                                    (k == "emit-header") ||
                                                                    (
                                                                        (k == "emit-symmap") ||
                                                                        (
                                                                            (k == "emit-mir") ||
                                                                            (
                                                                                (k == "base-addr") ||
                                                                                (
                                                                                    (k == "phys-addr") ||
                                                                                    (
                                                                                        (k == "entry") ||
                                                                                        (
                                                                                            (k == "section") ||
                                                                                            (
                                                                                                (k == "sym-prefix") ||
                                                                                                (
                                                                                                    (k == "leaf-align") ||
                                                                                                    (
                                                                                                        (k == "trap-mode") ||
                                                                                                        ((k == "allow-priv-isa") || ((k == "allow-fp-simd") || (k == "verify-ir")))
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

/// Find the first active option key from keys and return its user-facing flag spelling, or nil.
// local
fn xac_first_active_key(opts: XacOpts, keys: XacStrlist) -> Val {
    if keys.is_none() {
        None
    } else if (!opts.get(head(keys)).is_none()) {
        xac_fs_flag_name(opts, head(keys))
    } else {
        xac_first_active_key(opts, tail(keys))
    }
}

/// Reject freestanding-only or --lean --alien-s-only flags when invoked on a hosted target/mode.
pub fn xac_hosted_fs_flag_err(opts: XacOpts) -> Val {
    let fs_f = xac_first_active_key(opts, vec![
        "out-bin",
        "emit-symmap",
        "emit-mir",
        "base-addr",
        "phys-addr",
        "entry",
        "section",
        "sym-prefix",
        "leaf-align",
        "trap-mode",
        "allow-priv-isa",
        "allow-fp-simd",
        "ir-verify-bin"
    ]);
    let ln_f = xac_first_active_key(opts, vec![
        "sources-rev",
        "standalone-leaves",
        "roots",
        "emit-prelude",
        "import-prelude",
        "prelude-module",
        "mmio-model",
        "isa-oracle",
        "model-unchecked-as-checked",
        "check",
        "verify-lean",
        "lean-exe"
    ]);
    if (!fs_f.is_none()) {
        cons(
            "cli",
            concat(fs_f, " is only valid with freestanding targets (--target x86-64-none or --target aarch64-none)")
        )
    } else if al_truthy(&(opts.get("alien-s"))) {
        cons(
            "cli",
            "--alien-s requires a freestanding target (--target x86-64-none / aarch64-none) or --lean --alien-s"
        )
    } else if (!opts.get("quoted-defs-rev").is_none()) {
        cons(
            "cli",
            "--quoted-def requires a freestanding target (--target x86-64-none / aarch64-none) or --lean --alien-s"
        )
    } else if (!ln_f.is_none()) {
        cons("cli", concat(ln_f, " requires --lean --alien-s"))
    } else {
        None
    }
}

/// Validate --leaf-align (1|4|16|32|64; 1 forbidden on aarch64-none).
// local
fn xac_fs_leaf_align_err(opts: XacOpts) -> Val {
    let la = opts.get("leaf-align");
    let tgt = xac_target_name(opts);
    if la.is_none() {
        None
    } else if ((la == "1") && (tgt == "aarch64-none")) {
        "--leaf-align 1 is not supported on aarch64-none (minimum alignment is 4)"
    } else if ((la == "1") || (la == "4") || (la == "16") || (la == "32") || (la == "64")) {
        None
    } else {
        concat("invalid --leaf-align value: ", la, " (expected 1, 4, 16, 32, or 64)")
    }
}

/// Validate --trap-mode (inline, extern, or sym:<NAME>; extern/sym: allowed only with --out-obj).
// local
fn xac_fs_trap_mode_err(opts: XacOpts) -> Val {
    let tm = opts.get("trap-mode");
    if (tm.is_none() || (tm == "inline")) {
        None
    } else if ((tm == "extern") ||
        (al_truthy(&(xac_starts_with_p(tm, "sym:"))) &&
            (tm.len() > 4) &&
            (!al_truthy(&(xac_has_bad_path_ctrl_p(tm)))))) {
        if opts.get("out-obj").is_none() {
            concat("--trap-mode ", tm, " requires --out-obj")
        } else if ((!opts.get("bin").is_none()) || (!opts.get("out-bin").is_none())) {
            concat("--trap-mode ", tm, " cannot be combined with --out-elf or --out-bin")
        } else {
            None
        }
    } else {
        concat("invalid --trap-mode value: ", tm, " (expected inline, extern, or sym:<NAME>)")
    }
}

/// Validate a list of non-empty control-char-free string option keys, returning the first error or nil.
// local
fn xac_fs_check_str_opts(opts: XacOpts, keys: XacStrlist) -> Val {
    if keys.is_none() {
        None
    } else {
        let k = head(keys);
        let v = opts.get(k);
        if ((!v.is_none()) && ((v.len() == 0) || al_truthy(&(xac_has_bad_path_ctrl_p(v))))) {
            concat("invalid ", xac_fs_flag_name(opts, k), " value (empty or contains control characters)")
        } else {
            xac_fs_check_str_opts(opts, tail(keys))
        }
    }
}

/// Validate all freestanding compile options against the Section 2.2 positive allowlist and flag dependencies.
pub fn xac_fs_validate_opts(opts: XacOpts) -> Val {
    let tgt = xac_target_name(opts);
    let badk = xac_find_bad_opt_key(map_keys(opts), opts, xac_fs_allowed_key_p);
    let caps = opts.get("caps");
    let has_primary = (
        (!opts.get("out-obj").is_none()) ||
        ((!opts.get("bin").is_none()) || (!opts.get("out-bin").is_none()))
    );
    let serr = xac_fs_check_str_opts(opts, vec!["base-addr", "phys-addr", "entry", "section"]);
    if (!badk.is_none()) {
        concat("freestanding target ", tgt, " does not support ", xac_fs_flag_name(opts, badk))
    } else if ((!caps.is_none()) && (!(caps == "none"))) {
        concat("freestanding target ", tgt, " only supports --caps none (got --caps ", caps, ")")
    } else if opts.get("file").is_none() {
        "freestanding compilation requires --file <path>"
    } else if ((opts.get("file").len() == 0) || al_truthy(&(xac_has_bad_path_ctrl_p(opts.get("file"))))) {
        "invalid --file path"
    } else if (!al_truthy(&(has_primary))) {
        "freestanding compilation requires at least one primary output (--out-obj, --out-elf, or --out-bin)"
    } else if ((!opts.get("base-addr").is_none()) && opts.get("bin").is_none()) {
        "--base-addr requires --out-elf"
    } else if ((!opts.get("phys-addr").is_none()) && opts.get("bin").is_none()) {
        "--phys-addr requires --out-elf"
    } else if ((!opts.get("entry").is_none()) && opts.get("bin").is_none()) {
        "--entry requires --out-elf"
    } else if ((!opts.get("section").is_none()) && opts.get("out-obj").is_none()) {
        "--section requires --out-obj"
    } else if ((!opts.get("ir-verify-bin").is_none()) && (!al_truthy(&(opts.get("verify-ir"))))) {
        "--ir-verify-bin requires --verify-ir"
    } else if (!xac_fs_leaf_align_err(opts).is_none()) {
        xac_fs_leaf_align_err(opts)
    } else if (!xac_fs_trap_mode_err(opts).is_none()) {
        xac_fs_trap_mode_err(opts)
    } else if (!serr.is_none()) {
        serr
    } else if ((!opts.get("sym-prefix").is_none()) &&
        al_truthy(&(xac_has_bad_path_ctrl_p(opts.get("sym-prefix"))))) {
        "invalid --sym-prefix value (contains control characters)"
    } else {
        None
    }
}

/// Extract the final filename component of a POSIX path.
// local
fn xac_fs_basename(path: String) -> String {
    let n = path.len();
    let idx = (if (n > 0) { xac_last_slash(path, al_wrap((n - 1))) } else { -1 });
    if (idx < 0) {
        path
    } else {
        (&path[al_wrap((idx + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Collect active freestanding outputs as #(key flag dest) entries in deterministic order.
// local
fn xac_fs_collect_specs(opts: XacOpts, pairs: Vec<XacStrpair>, acc: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if pairs.is_none() {
        reverse(acc)
    } else {
        let p = head(pairs);
        let v = opts.get(head(p));
        xac_fs_collect_specs(opts, tail(pairs), (if v.is_none() { acc } else { cons(vec![head(p), tail(p), v], acc) }))
    }
}

/// Return active freestanding output specs across all 6 output flags.
// local
fn xac_fs_output_specs(opts: XacOpts) -> Vec<Vec<Val>> {
    xac_fs_collect_specs(opts, vec![
        cons("out-obj", "--out-obj"),
        cons("bin", "--out-elf"),
        cons("out-bin", "--out-bin"),
        cons("emit-header", "--emit-header"),
        cons("emit-symmap", "--emit-symmap"),
        cons("emit-mir", "--emit-mir")
    ], None)
}

/// Check whether two paths refer to the same file via raw equality, canonicalized path, or hard link.
// !caps: (!fs-ro !exec !try)
pub fn xac_fs_paths_alias_p(p1: String, p2: String) -> bool {
    if (p1 == p2) {
        true
    } else {
        let r1 = xac_realpath_missing(p1);
        let r2 = xac_realpath_missing(p2);
        if (stringp(r1) && stringp(r2) && (r1 == r2)) {
            true
        } else {
            xac_output_alias_p(p1, p2)
        }
    }
}

/// Validate each output path against empty/control bytes, trailing slashes, symlinks, and directories.
// local
// !caps: (!fs-ro !exec !try)
fn xac_fs_check_out_paths(specs: Vec<Vec<Val>>) -> Val {
    if specs.is_none() {
        None
    } else {
        let sp = head(specs);
        let flag = al_at(sp, 1);
        let out_p = al_at(sp, 2);
        let n = out_p.len();
        if ((n == 0) || al_truthy(&(xac_has_bad_path_ctrl_p(out_p)))) {
            concat("invalid ", flag, " path: ", out_p)
        } else if (al_at(out_p, al_wrap((n - 1))) == 47) {
            concat(flag, " path is a directory: ", out_p)
        } else if al_truthy(&({
            let bn = xac_fs_basename(out_p);
            ((bn.len() == 0) || ((bn == ".") || (bn == "..")))
        })) {
            concat("invalid ", flag, " path: ", out_p)
        } else {
            let shit = xac_path_symlink_hit(out_p);
            if (!shit.is_none()) {
                concat("Security error: refusing symlinked ", flag, " path: ", shit)
            } else if al_truthy(&({
                let st = xac_try_stat(out_p);
                (if al_truthy(&(st)) { nth(3, st) } else { None })
            })) {
                concat(flag, " path is a directory: ", out_p)
            } else if al_truthy(&({
                let lst = xac_try_lstat(out_p);
                (if al_truthy(&(lst)) { (!((nth(2, lst) & 61440) == 32768)) } else { None })
            })) {
                concat("Security error: refusing non-regular ", flag, " path: ", out_p)
            } else {
                xac_fs_check_out_paths(tail(specs))
            }
        }
    }
}

/// Compare one (flag . path) entry against every later entry for path aliasing.
// local
// !caps: (!fs-ro !exec !try)
fn xac_fs_check_alias_one(entry: XacStrpair, rest: Vec<XacStrpair>) -> Val {
    if rest.is_none() {
        None
    } else {
        let other = head(rest);
        if al_truthy(&(xac_fs_paths_alias_p(tail(entry), tail(other)))) {
            concat("path alias: ", head(entry), " and ", head(other), " refer to the same path (", tail(entry), ")")
        } else {
            xac_fs_check_alias_one(entry, tail(rest))
        }
    }
}

/// Pairwise path-alias scan across all active input and output paths.
// local
// !caps: (!fs-ro !exec !try)
fn xac_fs_check_alias_loop(entries: Vec<XacStrpair>) -> Val {
    if entries.is_none() {
        None
    } else {
        let e = xac_fs_check_alias_one(head(entries), tail(entries));
        if (!e.is_none()) {
            e
        } else {
            xac_fs_check_alias_loop(tail(entries))
        }
    }
}

/// Convert #(key flag dest) output specs into (flag . dest) pairs for pairwise alias checking.
// local
fn xac_fs_specs_to_pairs(specs: Vec<Vec<Val>>, acc: Vec<XacStrpair>) -> Vec<XacStrpair> {
    if specs.is_none() {
        reverse(acc)
    } else {
        let sp = head(specs);
        xac_fs_specs_to_pairs(tail(specs), cons(cons(al_at(sp, 1), al_at(sp, 2)), acc))
    }
}

/// Check all freestanding output paths and pairwise aliases across --file and every requested output.
// local
// !caps: (!fs-ro !exec !try)
fn xac_fs_check_paths_and_aliases(opts: XacOpts, specs: Vec<Vec<Val>>) -> Val {
    let oerr = xac_fs_check_out_paths(specs);
    if (!oerr.is_none()) {
        oerr
    } else {
        let out_pairs = xac_fs_specs_to_pairs(specs, None);
        let file_p = opts.get("file");
        let orig_f = opts.get("orig-file");
        let e1 = xac_fs_check_alias_loop(cons(cons("--file", file_p), out_pairs));
        if ((!e1.is_none()) || orig_f.is_none() || (orig_f == file_p)) {
            e1
        } else {
            xac_fs_check_alias_one(cons("--file", orig_f), out_pairs)
        }
    }
}

/// Check that no freestanding output path aliases a resolved tool binary (compiler or alien-ir-verify).
// local
// !caps: (!fs-ro !exec !try)
fn xac_fs_check_tool_alias(specs: Vec<Vec<Val>>, tool_path: String, label: String) -> Val {
    if specs.is_none() {
        None
    } else if al_truthy(&(xac_fs_paths_alias_p(al_at(head(specs), 2), tool_path))) {
        concat(al_at(head(specs), 1), " aliases the ", label, " binary (", tool_path, ")")
    } else {
        xac_fs_check_tool_alias(tail(specs), tool_path, label)
    }
}

/// Pre-dispatch freestanding validation hook called from xa-cli-main before hosted conflict checks.
// !caps: (!fs-ro !exec !try)
pub fn xac_fs_pre_err(opts: XacOpts) -> Val {
    let verr = xac_fs_validate_opts(opts);
    if (!verr.is_none()) {
        cons("cli", verr)
    } else {
        let perr = xac_fs_check_paths_and_aliases(opts, xac_fs_output_specs(opts));
        if (!perr.is_none()) {
            cons("cli", perr)
        } else {
            None
        }
    }
}

/// Clean up every temporary staging directory in dirs.
// local
// !caps: !exec
fn xac_fs_rm_dirs(dirs: XacStrlist) -> Val {
    if dirs.is_none() {
        None
    } else {
        xac_rm_temp_dir(head(dirs));
        xac_fs_rm_dirs(tail(dirs))
    }
}

/// Allocate private sibling staging dirs and paths (#(key flag dest staged)) for every requested output.
// local
// !caps: (!fs-ro !exec !try)
fn xac_fs_stage_alloc(specs: Vec<Vec<Val>>, dmap: XacStrmap, dirs: XacStrlist, used: XacStrset, acc: Vec<Vec<Val>>) -> XacResult<Val> {
    if specs.is_none() {
        cons(true, cons(dirs, reverse(acc)))
    } else {
        let sp = head(specs);
        let dest = al_at(sp, 2);
        let dkey = xac_dirname(dest);
        let bn = xac_fs_basename(dest);
        let existing_sd = dmap.get(dkey);
        let reuse_ok = (stringp(existing_sd) && (!(used.contains_key(xac_path_join(existing_sd, bn)))));
        if al_truthy(&(reuse_ok)) {
            let spath = xac_path_join(existing_sd, bn);
            xac_fs_stage_alloc(tail(specs), dmap, dirs, map_put(used, spath, true), cons(vec![al_at(sp, 0), al_at(sp, 1), dest, spath], acc))
        } else {
            let dr = xac_build_staging_dir(dest);
            if head(dr).is_none() {
                xac_fs_rm_dirs(dirs);
                dr
            } else {
                let sd = tail(dr);
                let spath = xac_path_join(sd, bn);
                let dmap2 = (if existing_sd.is_none() { map_put(dmap, dkey, sd) } else { dmap });
                xac_fs_stage_alloc(tail(specs), dmap2, cons(sd, dirs), map_put(used, spath, true), cons(vec![al_at(sp, 0), al_at(sp, 1), dest, spath], acc))
            }
        }
    }
}

/// Find the staged path for an output key in staged specs, or nil if absent.
// local
fn xac_fs_find_staged(staged: Vec<Vec<Val>>, key: String) -> Val {
    if staged.is_none() {
        None
    } else if (al_at(head(staged), 0) == key) {
        al_at(head(staged), 3)
    } else {
        xac_fs_find_staged(tail(staged), key)
    }
}

/// Append repeated flag/value pairs onto a reversed argv accumulator in original CLI order.
// local
fn xac_fs_push_rep(rev: XacStrlist, flag: String, items: XacStrlist) -> XacStrlist {
    if items.is_none() {
        rev
    } else {
        xac_fs_push_rep(cons(head(items), cons(flag, rev)), flag, tail(items))
    }
}

/// Append staged output flag/path pairs onto a reversed argv accumulator.
// local
fn xac_fs_push_staged(rev: XacStrlist, staged: Vec<Vec<Val>>) -> XacStrlist {
    if staged.is_none() {
        rev
    } else {
        let sp = head(staged);
        xac_fs_push_staged(cons(al_at(sp, 3), cons(al_at(sp, 1), rev)), tail(staged))
    }
}

/// Append a list of optional (key . flag) string options onto a reversed argv accumulator.
// local
fn xac_fs_push_kvs(opts: XacOpts, pairs: Vec<XacStrpair>, rev: XacStrlist) -> XacStrlist {
    if pairs.is_none() {
        rev
    } else {
        let p = head(pairs);
        xac_fs_push_kvs(opts, tail(pairs), xac_push_opt_kv(rev, tail(p), opts.get(head(p))))
    }
}

/// Append a list of optional (key . flag) boolean options onto a reversed argv accumulator.
// local
fn xac_fs_push_flags(opts: XacOpts, pairs: Vec<XacStrpair>, rev: XacStrlist) -> XacStrlist {
    if pairs.is_none() {
        rev
    } else {
        let p = head(pairs);
        xac_fs_push_flags(opts, tail(pairs), xac_push_opt_flag(rev, tail(p), opts.get(head(p))))
    }
}

/// Build the compiler argv for freestanding xa-compile-air-obj-cli using staged output paths.
// local
fn xac_fs_compile_argv(opts: XacOpts, compiler: String, staged: Vec<Vec<Val>>, tmp_mir: Val) -> XacStrlist {
    let r0 = reverse(
        vec![
            compiler,
            "--call",
            "xa-compile-air-obj-cli",
            "--",
            "--target",
            xac_target_name(opts),
            "--file",
            opts.get("file")
        ]
    );
    let r1 = xac_push_opt_flag(r0, "--alien-s", opts.get("alien-s"));
    let r2 = xac_fs_push_rep(r1, "--quoted-def", reverse(al_map_get_or(opts, "quoted-defs-rev", None)));
    let r3 = xac_push_opt_kv(
        cons((if al_truthy(&(opts.get("o2"))) { "-O2" } else { "-O1" }), r2),
        "--caps",
        opts.get("caps")
    );
    let r4 = xac_fs_push_staged(r3, staged);
    let __th_1 = (if (!tmp_mir.is_none()) { xac_push_opt_kv(r4, "--emit-mir", tmp_mir) } else { r4 });
    let __th_2 = xac_fs_push_kvs(opts, vec![
        cons("base-addr", "--base-addr"),
        cons("phys-addr", "--phys-addr"),
        cons("entry", "--entry"),
        cons("section", "--section"),
        cons("sym-prefix", "--sym-prefix"),
        cons("leaf-align", "--leaf-align"),
        cons("trap-mode", "--trap-mode")
    ], __th_1);
    let __th_3 = xac_fs_push_flags(opts, vec![
        cons("allow-priv-isa", "--allow-priv-isa"),
        cons("allow-fp-simd", "--allow-fp-simd"),
        cons("verify-ir", "--verify-ir")
    ], __th_2);
    reverse(__th_3)
}

/// Confirm every requested output was written as a regular staged file before publication.
// local
// !caps: (!fs-ro !try)
fn xac_fs_check_staged_files(staged: Vec<Vec<Val>>) -> Val {
    if staged.is_none() {
        None
    } else if (!(al_truthy(&(xac_regular_file_p(al_at(head(staged), 3)))))) {
        concat("compiler produced no output for ", al_at(head(staged), 1))
    } else {
        xac_fs_check_staged_files(tail(staged))
    }
}

/// Publish every staged output to its destination via atomic sys-rename.
// local
// !caps: (!fs !try)
fn xac_fs_publish_staged(staged: Vec<Vec<Val>>) -> Val {
    if staged.is_none() {
        None
    } else if (!(al_truthy(&(sys_rename(al_at(head(staged), 3), al_at(head(staged), 2)))))) {
        concat("could not publish output: ", al_at(head(staged), 2))
    } else {
        xac_fs_publish_staged(tail(staged))
    }
}

/// Run independent Tier-B alien-ir-verify over the staged MIR dump before publishing any output.
// local
// !caps: (!io !fs !exec !try)
fn xac_fs_run_ir_verify(opts: XacOpts, irv_bin: String, mir_path: String, t0: i64) -> XacResult<i64> {
    if (!al_truthy(&(xac_regular_file_p(mir_path)))) {
        cons(None, xac_err_opts(opts, "verify-ir", "compiler produced no MIR dump for --verify-ir", 1, t0))
    } else {
        let r0 = reverse(vec![irv_bin, "--target", xac_target_name(opts), "--air-file", mir_path, "--strict-unpriv"]);
        let ex = sys_exec(reverse(xac_push_opt_flag(r0, "--allow-priv-isa", opts.get("allow-priv-isa"))), "");
        let rc = nth(0, ex);
        let out = nth(1, ex);
        let err = nth(2, ex);
        let nrc = xac_norm_rc(rc);
        if (rc == 0) {
            cons(true, 0)
        } else {
            let frc = (if (nrc == 0) { 1 } else { nrc });
            cons(
                None,
                if al_truthy(&(opts.get("json"))) {
                    xac_emit_json_err("verify-ir", xac_pick_err_msg(out, err, "alien-ir-verify failed"), frc, t0)
                } else {
                    {
                        xac_forward_io(out, err);
                        frc
                    }
                }
            )
        }
    }
}

/// Execute staged freestanding compile, optional independent MIR verification, and atomic publication.
// local
// !caps: (!io !fs !exec !try)
fn xac_fs_exec_staged(opts: XacOpts, compiler: String, irv_bin: Val, staged: Vec<Vec<Val>>, all_dirs: XacStrlist, tmp_mir: Val, t0: i64) -> i64 {
    let ex = sys_exec(xac_fs_compile_argv(opts, compiler, staged, tmp_mir), "");
    let rc = nth(0, ex);
    let out = nth(1, ex);
    let err = nth(2, ex);
    if (!(rc == 0)) {
        xac_fs_rm_dirs(all_dirs);
        xac_emit_build_fail(opts, out, err, rc, "freestanding compilation failed", t0)
    } else {
        let miss_err = xac_fs_check_staged_files(staged);
        if (!miss_err.is_none()) {
            xac_fs_rm_dirs(all_dirs);
            if al_truthy(&(opts.get("json"))) {
                xac_emit_json_err("compile", xac_pick_err_msg(out, err, miss_err), 1, t0)
            } else {
                xac_forward_io(out, err);
                xac_err(miss_err)
            }
        } else {
            let mir_path = (if al_truthy(&(tmp_mir)) { tmp_mir } else { xac_fs_find_staged(staged, "emit-mir") });
            let iv_res = if al_truthy(&(opts.get("verify-ir"))) {
                xac_fs_run_ir_verify(opts, irv_bin, mir_path, t0)
            } else {
                cons(true, 0)
            };
            if head(iv_res).is_none() {
                xac_fs_rm_dirs(all_dirs);
                tail(iv_res)
            } else {
                let pub_err = xac_fs_publish_staged(staged);
                xac_fs_rm_dirs(all_dirs);
                if (!pub_err.is_none()) {
                    xac_err_opts(opts, "compile", pub_err, 1, t0)
                } else {
                    let primary = al_or(opts.get("out-obj"), || al_or(opts.get("bin"), || opts.get("out-bin")));
                    xac_emit_build_ok(opts, primary, "freestanding", err, t0);
                    0
                }
            }
        }
    }
}

/// Top-level freestanding target dispatcher: validate allowlist/aliases, resolve tools, stage, verify, and publish.
// !caps: (!io !fs !exec !try)
pub fn xac_dispatch_freestanding(opts: XacOpts, self_dir: String, t0: i64) -> i64 {
    let pre = xac_fs_pre_err(opts);
    if (!pre.is_none()) {
        xac_err_opts(opts, head(pre), tail(pre), 1, t0)
    } else {
        let file_p = opts.get("file");
        if (!al_truthy(&(xac_regular_file_p(file_p)))) {
            xac_err_opts(opts, "cli", concat("input file not found: ", file_p), 1, t0)
        } else {
            let specs = xac_fs_output_specs(opts);
            xac_let_ok_with(
                e(xac_err_opts(opts, "compile", e, 1, t0)),
                (compiler(xac_resolve_compiler(opts, self_dir)))(),
                xac_let_ok_with(
                    e(xac_err_opts(opts, "verify-ir", e, 1, t0)),
                    (irv_bin(
                        if al_truthy(&(opts.get("verify-ir"))) {
                            xac_resolve_ir_verify_bin(opts, self_dir)
                        } else {
                            cons(true, None)
                        }
                    ))(),
                    {
                        let t_err = al_or(
                            xac_fs_check_tool_alias(specs, compiler, "compiler"),
                            || (if stringp(irv_bin) { xac_fs_check_tool_alias(specs, irv_bin, "ir verifier") } else { None })
                        );
                        if (!t_err.is_none()) {
                            xac_err_opts(opts, "compile", t_err, 1, t0)
                        } else {
                            xac_let_ok_with(
                                e(xac_err_opts(opts, "compile", e, 1, t0)),
                                (st_pair(xac_fs_stage_alloc(specs, HashMap::new(), None, HashMap::new(), None)))(),
                                {
                                    let sdirs = head(st_pair);
                                    let staged = tail(st_pair);
                                    xac_let_ok_with(
                                        e(
                                            {
                                                xac_fs_rm_dirs(sdirs);
                                                xac_err_opts(opts, "compile", e, 1, t0)
                                            }
                                        ),
                                        (tmir(
                                            if (al_truthy(&(opts.get("verify-ir"))) && opts.get("emit-mir").is_none()) {
                                                xac_let_ok(
                                                    mdir(xac_mktemp_dir("xa_cli_fs_mir"))(),
                                                    cons(true, cons(mdir, xac_path_join(mdir, "verify.mir")))
                                                )
                                            } else {
                                                cons(true, None)
                                            }
                                        ))(),
                                        {
                                            let all_dirs = (if tmir.is_none() { sdirs } else { cons(head(tmir), sdirs) });
                                            let tmp_mir = (if tmir.is_none() { None } else { tail(tmir) });
                                            xac_fs_exec_staged(opts, compiler, irv_bin, staged, all_dirs, tmp_mir, t0)
                                        }
                                    )
                                }
                            )
                        }
                    }
                )
            )
        }
    }
}

/// Positive allowlist of CLI option keys permitted for --lean --alien-s passthrough.
pub fn xac_lean_alien_s_allowed_key_p(k: String) -> bool {
    (
        (k == "lean") ||
        (
            (k == "alien-s") ||
            (
                (k == "file") ||
                (
                    (k == "orig-file") ||
                    (
                        (k == "sources-rev") ||
                        (
                            (k == "quoted-defs-rev") ||
                            (
                                (k == "standalone-leaves") ||
                                (
                                    (k == "roots") ||
                                    (
                                        (k == "lean-out") ||
                                        (
                                            (k == "lean-out-flag") ||
                                            (
                                                (k == "lean-module") ||
                                                (
                                                    (k == "emit-prelude") ||
                                                    (
                                                        (k == "import-prelude") ||
                                                        (
                                                            (k == "prelude-module") ||
                                                            (
                                                                (k == "mmio-model") ||
                                                                (
                                                                    (k == "isa-oracle") ||
                                                                    (
                                                                        (k == "model-unchecked-as-checked") ||
                                                                        (
                                                                            (k == "check") ||
                                                                            (
                                                                                (k == "verify-lean") ||
                                                                                (
                                                                                    (k == "lean-exe") ||
                                                                                    (
                                                                                        (k == "lean-bin") ||
                                                                                        ((k == "stats") || ((k == "target") || ((k == "target-set") || (k == "json"))))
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

/// Validate --target and --isa-oracle consistency for --lean --alien-s (accepting only *-none targets).
// local
fn xac_lean_alien_s_target_err(opts: XacOpts) -> Val {
    let tgt = opts.get("target");
    let oracle = opts.get("isa-oracle");
    if ((!oracle.is_none()) && (!(oracle == "x86-64")) && (!(oracle == "aarch64"))) {
        concat("invalid --isa-oracle value: ", oracle, " (expected x86-64 or aarch64)")
    } else if tgt.is_none() {
        None
    } else if (!al_truthy(&(xac_freestanding_target_p(opts)))) {
        concat("--lean --alien-s does not support hosted --target ", tgt, " (use x86-64-none or aarch64-none)")
    } else if ((tgt == "x86-64-none") && (oracle == "aarch64")) {
        "--target x86-64-none conflicts with --isa-oracle aarch64"
    } else if ((tgt == "aarch64-none") && (oracle == "x86-64")) {
        "--target aarch64-none conflicts with --isa-oracle x86-64"
    } else {
        None
    }
}

/// Find the last index `<= i` of byte `b` in string `s`, or `-1` when absent.
// local
fn xac_rfind_byte(s: String, i: i64, b: i64) -> i64 {
    if (i < 0) {
        -1
    } else if (al_at(s, i) == b) {
        i
    } else {
        xac_rfind_byte(s, al_wrap((i - 1)), b)
    }
}

/// Extract the file path prefix from a --source <path[:defs]> entry (splitting at the last `:`) and check if it aliases out-p.
// local
// !caps: (!fs-ro !exec !try)
fn xac_lean_sources_alias_err(srcs: XacStrlist, out_p: String) -> Val {
    if srcs.is_none() {
        None
    } else {
        let s = head(srcs);
        let colon = xac_rfind_byte(s, al_wrap((s.len() - 1)), 58);
        let p = if (colon > 0) {
            (&s[0..colon] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            s
        };
        if (al_truthy(&(xac_fs_paths_alias_p(s, out_p))) || al_truthy(&(xac_fs_paths_alias_p(p, out_p)))) {
            concat("path alias: --source and --out refer to the same path (", p, ")")
        } else {
            xac_lean_sources_alias_err(tail(srcs), out_p)
        }
    }
}

/// Validate all --lean --alien-s options fail-closed (rejecting --opt, --no-typecheck, --strict-types, hosted --target).
// !caps: (!fs-ro !exec !try)
pub fn xac_lean_alien_s_pre_err(opts: XacOpts) -> Val {
    let terr = xac_lean_alien_s_target_err(opts);
    let badk = xac_find_bad_opt_key(map_keys(opts), opts, xac_lean_alien_s_allowed_key_p);
    let mmio = opts.get("mmio-model");
    let file_p = opts.get("file");
    let srcs = opts.get("sources-rev");
    let out_p = opts.get("lean-out");
    let serr = xac_fs_check_str_opts(opts, vec!["roots", "prelude-module", "lean-exe"]);
    if al_truthy(&(opts.get("no-typecheck"))) {
        cons("lean", "--lean --alien-s cannot be combined with --no-typecheck")
    } else if al_truthy(&(opts.get("strict-types"))) {
        cons("lean", "--lean --alien-s cannot be combined with --strict-types")
    } else if al_truthy(&(opts.get("opt"))) {
        cons("lean", "--lean --alien-s cannot be combined with --opt")
    } else if (!terr.is_none()) {
        cons("lean", terr)
    } else if (!badk.is_none()) {
        cons("lean", concat("--lean --alien-s cannot be combined with ", xac_fs_flag_name(opts, badk)))
    } else if (!serr.is_none()) {
        cons("lean", serr)
    } else if ((!mmio.is_none()) && (!(mmio == "trace")) && (!(mmio == "ram"))) {
        cons("lean", concat("invalid --mmio-model value: ", mmio, " (expected trace or ram)"))
    } else if ((!opts.get("prelude-module").is_none()) && (!al_truthy(&(opts.get("import-prelude"))))) {
        cons("lean", "--prelude-module requires --import-prelude")
    } else if ((!file_p.is_none()) && (!srcs.is_none())) {
        cons("lean", "--file and --source are mutually exclusive")
    } else if ((!al_truthy(&(opts.get("emit-prelude")))) && file_p.is_none() && srcs.is_none()) {
        cons("lean", "--lean --alien-s requires --file <path>, --source <spec>, or --emit-prelude")
    } else if (al_truthy(&(opts.get("check"))) && out_p.is_none()) {
        cons("lean", "--check requires --out <path>")
    } else if ((!opts.get("lean-out-flag").is_none()) && (!(opts.get("lean-out-flag") == "--out"))) {
        cons("lean", concat("--lean --alien-s accepts only --out (got ", opts.get("lean-out-flag"), ")"))
    } else if ((!out_p.is_none()) && ((out_p.len() == 0) || al_truthy(&(xac_has_bad_path_ctrl_p(out_p))))) {
        cons("lean", concat("invalid --out path: ", out_p))
    } else if ((!out_p.is_none()) &&
        (!al_truthy(&(opts.get("check")))) &&
        (!xac_path_symlink_hit(out_p).is_none())) {
        cons("lean", concat("Security error: refusing symlinked --out path: ", xac_path_symlink_hit(out_p)))
    } else if ((!out_p.is_none()) &&
        (!al_truthy(&(opts.get("check")))) &&
        al_truthy(&({
            let st = xac_try_stat(out_p);
            (if al_truthy(&(st)) { nth(3, st) } else { None })
        }))) {
        cons("lean", concat("--out path is a directory: ", out_p))
    } else if ((!file_p.is_none()) && (!out_p.is_none()) && al_truthy(&(xac_fs_paths_alias_p(file_p, out_p)))) {
        cons("lean", concat("path alias: --file and --out refer to the same path (", file_p, ")"))
    } else if ((!srcs.is_none()) &&
        (!out_p.is_none()) &&
        (!((xac_lean_sources_alias_err(srcs, out_p)).is_none()))) {
        cons("lean", xac_lean_sources_alias_err(srcs, out_p))
    } else {
        None
    }
}

/// Build direct alien-lean argv for --lean --alien-s (mapping --lean-exe to alien-lean --lean and forwarding --target as --isa-oracle).
// local
fn xac_lean_alien_s_argv(opts: XacOpts, lean_bin: String) -> XacStrlist {
    let r0 = reverse(vec![lean_bin, "--alien-s"]);
    let r1 = xac_push_opt_kv(r0, "--file", opts.get("file"));
    let r2 = xac_fs_push_rep(r1, "--source", reverse(al_map_get_or(opts, "sources-rev", None)));
    let tgt = opts.get("target");
    let oracle = al_or(
        opts.get("isa-oracle"),
        || (if (tgt == "x86-64-none") { "x86-64" } else { (if (tgt == "aarch64-none") { "aarch64" } else { None }) })
    );
    let opts2 = (if oracle.is_none() { opts } else { map_put(opts, "isa-oracle", oracle) });
    let __th_1 = None;
    let __th_2 = al_map_get_or(opts, "quoted-defs-rev", __th_1);
    let __th_3 = reverse(__th_2);
    let __th_4 = xac_fs_push_rep(r2, "--quoted-def", __th_3);
    let __th_5 = xac_fs_push_kvs(opts2, vec![
        cons("roots", "--roots"),
        cons("lean-out", "--out"),
        cons("lean-module", "--module"),
        cons("prelude-module", "--prelude-module"),
        cons("mmio-model", "--mmio-model"),
        cons("isa-oracle", "--isa-oracle"),
        cons("lean-exe", "--lean")
    ], __th_4);
    let __th_6 = xac_fs_push_flags(opts, vec![
        cons("standalone-leaves", "--standalone-leaves"),
        cons("emit-prelude", "--emit-prelude"),
        cons("import-prelude", "--import-prelude"),
        cons("model-unchecked-as-checked", "--model-unchecked-as-checked"),
        cons("check", "--check"),
        cons("verify-lean", "--verify-lean"),
        cons("stats", "--stats")
    ], __th_5);
    reverse(__th_6)
}

/// Handle --lean --alien-s directly by forwarding all Typed Alien-S flags to build/alien-lean.
// !caps: (!io !fs !exec !try)
pub fn xac_do_lean_alien_s(opts: XacOpts, self_dir: String, t0: i64) -> i64 {
    let pre = xac_lean_alien_s_pre_err(opts);
    if (!pre.is_none()) {
        xac_err_opts(opts, head(pre), tail(pre), 1, t0)
    } else {
        let file_p = opts.get("file");
        if ((!file_p.is_none()) && (!al_truthy(&(xac_regular_file_p(file_p))))) {
            xac_err_opts(opts, "lean", concat("input file not found: ", file_p), 1, t0)
        } else {
            xac_let_ok_with(
                e(xac_err_opts(opts, "lean", e, 1, t0)),
                (lean_bin(xac_resolve_lean_bin(opts, self_dir)))(),
                {
                    let ex = sys_exec(xac_lean_alien_s_argv(opts, lean_bin), "");
                    let rc = nth(0, ex);
                    let out = nth(1, ex);
                    let err = nth(2, ex);
                    let nrc = xac_norm_rc(rc);
                    let label = al_or(xac_orig_label(opts, "file"), || "");
                    if al_truthy(&(opts.get("json"))) {
                        if (rc == 0) {
                            print(
                                bytes_concat(
                                    vec![
                                        "{\"ok\":true,\"stage\":\"lean\",\"file\":",
                                        xac_json_str(label),
                                        ",\"stdout\":",
                                        xac_json_str(out),
                                        ",\"stderr\":",
                                        xac_json_str(err),
                                        ",\"rc\":0,\"ms\":",
                                        xac_format_ms((sys_time_ns() - t0)),
                                        "}"
                                    ]
                                )
                            );
                            0
                        } else {
                            xac_emit_json_err("lean", xac_pick_err_msg(out, err, "alien-lean failed"), nrc, t0)
                        }
                    } else {
                        xac_forward_io(out, err);
                        nrc
                    }
                }
            )
        }
    }
}

