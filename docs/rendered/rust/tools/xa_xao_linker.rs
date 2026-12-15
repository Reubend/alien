// [Alien pure view (rust) | 5 fns, 0 structs | 2 effectful]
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

/// Return the single-line CLI usage string for alien-link.
pub fn xal_usage_line() -> String {
    "Usage: alien-link --manifest <file> --out-elf|--out <path> --compiler <path> [--cache-dir <dir>] [--target x86_64-linux|aarch64-linux|aarch64-apple-darwin|aarch64-apple-ios|aarch64-apple-ios-sim|x86_64-pc-windows-msvc] [--workers 0..64] [--bss-size N] [--strict-types|--no-typecheck] [-O2] [--acr|--acr-coop] [--verify-ir] [-g|--debug-info] [--debug-prefix-map OLD=NEW] [--fp-contract=fast|off] [--a64-lse|--no-a64-lse] [--a64-dotprod|--no-a64-dotprod] [--json] | --self-test | --help"
}

/// Check whether the leading CLI argument requests help (--help or -h).
pub fn xal_help_arg_p(cli_args: XalStrlist) -> bool {
    let arg0 = al_list_head_or(cli_args, "");
    ((arg0 == "--help") || (arg0 == "-h"))
}

/// Print full CLI help text covering usage and `-g` / `--debug-prefix-map` target parity.
// local
// !caps: !io
fn xal_print_help() -> Val {
    print(xal_usage_line());
    print("Debug info (-g/--debug-info, --debug-prefix-map OLD=NEW): supported on x86_64-linux, aarch64-linux (ELF64 with synced PT_LOAD/.bss sh_size, including --acr/--acr-coop), aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim (BSD .a + link plan, or macOS clang + dsymutil <out>.dSYM), and x86_64-pc-windows-msvc (COFF .lib + .win64-link.json); Apple Silicon and Win64 reject --acr/--acr-coop.")
}

/// Reject build-only flags combined with `--self-test` (only `--compiler` is accepted with `--self-test`).
// local
fn xal_selftest_extra_flag_err(opts: Vec<Val>) -> String {
    if al_truthy(&(al_at(opts, 10))) {
        "--verify-ir cannot be combined with --self-test"
    } else if (!(al_at(opts, 0) == "")) {
        "--manifest cannot be combined with --self-test"
    } else if (!(al_at(opts, 1) == "")) {
        "--out-elf/--out cannot be combined with --self-test"
    } else if (!(al_at(opts, 3) == "")) {
        "--cache-dir cannot be combined with --self-test"
    } else if (!(al_at(opts, 4) == 0)) {
        "--workers cannot be combined with --self-test"
    } else if (!(al_at(opts, 5) == 180224)) {
        "--bss-size cannot be combined with --self-test"
    } else if al_truthy(&(al_at(opts, 6))) {
        "--json cannot be combined with --self-test"
    } else if (!(al_at(opts, 8) == "x86_64-linux")) {
        "--target cannot be combined with --self-test"
    } else if (!(al_at(opts, 9) == "")) {
        "typecheck/debug flags cannot be combined with --self-test"
    } else if (!(al_vec_get_or(opts, 11, "") == "")) {
        "--fp-contract cannot be combined with --self-test"
    } else if al_truthy(&(al_vec_get_or(opts, 12, None))) {
        "-O2 cannot be combined with --self-test"
    } else if (!(al_vec_get_or(opts, 13, "") == "")) {
        "--acr/--acr-coop cannot be combined with --self-test"
    } else if (!(al_vec_get_or(opts, 14, "") == "")) {
        "--a64-lse/--no-a64-lse cannot be combined with --self-test"
    } else if (!(al_vec_get_or(opts, 15, "") == "")) {
        "--a64-dotprod/--no-a64-dotprod cannot be combined with --self-test"
    } else {
        ""
    }
}

/// Exported standalone alien-link entrypoint: parse CLI args, run --self-test or incremental manifest build, and print stats.
// !caps: (!io !fs !exec !actors !try)
pub fn xa_cli_main() -> i64 {
    let argv = sys_argv();
    let cli_args = (if argv.is_none() { None } else { tail(argv) });
    if al_truthy(&(xal_help_arg_p(cli_args))) {
        xal_print_help();
        0
    } else {
        let (opts, perr) = xal_parse_cli(cli_args, xal_default_cli_opts());
        if al_truthy(&(perr)) {
            print(concat("ERROR: ", perr));
            1
        } else if al_eq(opts, sym("help")) {
            xal_print_help();
            0
        } else if (al_truthy(&(al_at(opts, 7))) && (!(xal_selftest_extra_flag_err(opts) == ""))) {
            print(concat("ERROR: ", xal_selftest_extra_flag_err(opts)));
            1
        } else if al_truthy(&(al_at(opts, 7))) {
            let (stats, serr) = xal_run_self_test_all(al_at(opts, 2));
            if al_truthy(&(serr)) {
                print(concat("FAIL: ", serr));
                1
            } else {
                print(
                    bytes_concat(
                        vec![
                            "[PASS] xa_xao_linker self-test: linked ELF64 (",
                            (al_at(stats, 1)).to_string(),
                            " B, code=",
                            (al_at(stats, 2)).to_string(),
                            " B, data=",
                            (al_at(stats, 3)).to_string(),
                            " B, rel32=",
                            (al_at(stats, 7)).to_string(),
                            ", rel64=",
                            (al_at(stats, 8)).to_string(),
                            ", exports=",
                            (al_at(stats, 6)).to_string(),
                            ") executed with exit code 42!"
                        ]
                    )
                );
                0
            }
        } else {
            let man = al_at(opts, 0);
            let out_elf = al_at(opts, 1);
            let comp = al_at(opts, 2);
            let cdir0 = al_at(opts, 3);
            let workers = al_at(opts, 4);
            let bss_sz = al_at(opts, 5);
            let as_json = al_at(opts, 6);
            let a64_lse = al_vec_get_or(opts, 14, "");
            let a64_dp = al_vec_get_or(opts, 15, "");
            let mode = xal_compiler_build_mode_dp(
                xal_compiler_build_mode_ex(
                    al_at(opts, 9),
                    al_at(opts, 10),
                    al_vec_get_or(opts, 11, ""),
                    al_vec_get_or(opts, 12, None),
                    al_vec_get_or(opts, 13, ""),
                    a64_lse
                ),
                a64_dp
            );
            let target = al_at(opts, 8);
            if ((!(a64_lse == "")) &&
                (!((target == "aarch64-linux") ||
                    (target == "aarch64-apple-darwin") ||
                    (target == "aarch64-apple-ios") ||
                    (target == "aarch64-apple-ios-sim")))) {
                print(concat("ERROR: ", (if (a64_lse == "off") { "--no-a64-lse" } else { "--a64-lse" }), " is only supported on AArch64 targets (aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim)"));
                1
            } else if ((!(a64_dp == "")) &&
                (!((target == "aarch64-linux") ||
                    (target == "aarch64-apple-darwin") ||
                    (target == "aarch64-apple-ios") ||
                    (target == "aarch64-apple-ios-sim")))) {
                print(concat("ERROR: ", (if (a64_dp == "off") { "--no-a64-dotprod" } else { "--a64-dotprod" }), " is only supported on AArch64 targets (aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim)"));
                1
            } else if ((target == "aarch64-apple-darwin") && (!(al_vec_get_or(opts, 13, "") == ""))) {
                print("ERROR: --acr / --acr-coop is not supported on --target aarch64-apple-darwin in alien-link");
                1
            } else if ((man == "") || (out_elf == "") || (comp == "")) {
                print("ERROR: --manifest, --out-elf/--out, and --compiler are required unless --self-test is set");
                1
            } else {
                let cdir = (if (cdir0 == "") { xal_path_join(xal_path_dirname(out_elf), ".xao_cache") } else { cdir0 });
                let (st, berr) = xal_build_manifest_target_tc(man, out_elf, comp, cdir, cons(workers, bss_sz), target, mode);
                if al_truthy(&(berr)) {
                    print(concat("ERROR: ", berr));
                    1
                } else {
                    if al_truthy(&(as_json)) {
                        xal_print_build_json(st);
                    } else {
                        xal_print_build_text(st);
                    }
                    0
                }
            }
        }
    }
}

