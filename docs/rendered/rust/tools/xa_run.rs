// [Alien pure view (rust) | 2 fns, 0 structs | 1 effectful]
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

/// Exported standalone alien-run entrypoint: parse options, resolve toolchain, and dispatch run or self-test.
// !caps: (!io !fs !exec !try)
pub fn xa_cli_main() -> i64 {
    let argv = sys_argv();
    let argv0 = al_list_head_or(argv, "");
    let args = (if argv.is_none() { None } else { tail(argv) });
    if args.is_none() {
        xar_err("no script given (use --help for usage)", 2)
    } else {
        xar_let_ok_with(
            e(xar_err(e, 2)),
            (opts(xar_parse_args_loop(args, xar_default_opts())))(),
            (if al_truthy(&(al_map_get_or(opts, "help", None))) { xar_print_help() } else { (if al_truthy(&(al_map_get_or(opts, "self-test", None))) { if al_truthy(&(xar_self_test_conflict_p(opts))) {
                xar_err("--self-test cannot be combined with a script or execution options", 2)
            } else {
                {
                    let self_exe = xar_real_self_exe(argv0);
                    let self_dir = (if al_truthy(&(xar_abs_path_p(self_exe))) { xar_dirname(self_exe) } else { "" });
                    let mnts = xar_load_mountinfo();
                    xar_run_self_test(opts, self_exe, self_dir, mnts)
                }
            } } else { (if (al_truthy(&(al_map_get_or(opts, "strict-types", None))) &&
                al_truthy(&(al_map_get_or(opts, "no-typecheck", None)))) { xar_err("--strict-types cannot be combined with --no-typecheck", 2) } else { (if (al_truthy(&(al_map_get_or(opts, "build-only", None))) &&
                al_truthy(&(al_map_get_or(opts, "no-cache", None)))) { xar_err("--build-only cannot be combined with --no-cache", 2) } else { (if (al_map_get_or(opts, "script", None)).is_none() { xar_err("missing <script.aln> (use --help for usage)", 2) } else { {
                let script_path = al_map_get_or(opts, "script", "");
                if ((script_path.len() == 0) || al_truthy(&(xar_has_bad_ctrl_p(script_path)))) {
                    xar_err("invalid script path", 1)
                } else if (!al_truthy(&(xar_regular_file_p(script_path)))) {
                    xar_err(concat("script file not found or not a regular file: ", script_path), 1)
                } else {
                    let self_dir = xar_real_self_dir(argv0);
                    let proc_env = xar_load_proc_env();
                    let proc_st = xar_load_proc_status();
                    let mnts = xar_load_mountinfo();
                    xar_let_ok_with(
                        e(xar_err(e, 1)),
                        (cli(
                            xar_resolve_tool(
                                al_map_get_or(opts, "cli", None),
                                self_dir,
                                vec!["alien"],
                                "alien CLI",
                                "--cli",
                                mnts
                            )
                        ))(
                            compiler(
                                xar_resolve_tool(
                                    al_map_get_or(opts, "compiler", None),
                                    self_dir,
                                    vec!["alien-compiler", "xa_stage2"],
                                    "compiler",
                                    "--compiler",
                                    mnts
                                )
                            )
                        ),
                        {
                            let repo_root = xar_detect_repo_root(self_dir, cli);
                            xar_let_ok_with(
                                e(xar_err(e, 1)),
                                (lib_dir(xar_resolve_lib_dir(al_map_get_or(opts, "lib-dir", None), repo_root)))(),
                                {
                                    let env_no_cache = (xar_getenv(proc_env, "ALIEN_SCRIPT_NO_CACHE") == "1");
                                    let no_cache = al_or(
                                        al_map_get_or(opts, "no-cache", None),
                                        || if al_truthy(&(env_no_cache)) {
                                            (!(al_truthy(&(al_map_get_or(opts, "build-only", None)))))
                                        } else {
                                            None
                                        }
                                    );
                                    if al_truthy(&(no_cache)) {
                                        xar_run_no_cache(opts, cli, compiler, lib_dir)
                                    } else {
                                        xar_run_cached(opts, cli, compiler, lib_dir, repo_root, proc_env, proc_st, mnts)
                                    }
                                }
                            )
                        }
                    )
                }
            } }) }) }) }) })
        )
    }
}

/// Return true when `--self-test` is combined with a script path or script-execution flags (only `--cli`, `--compiler`, and `--gc-size`/`--gc-thresh` are allowed).
// local
fn xar_self_test_conflict_p(opts: XarOpts) -> bool {
    if (!((al_map_get_or(opts, "script", None)).is_none())) {
        true
    } else {
        al_or(
            al_map_get_or(opts, "build-only", None),
            || al_or(
                al_map_get_or(opts, "no-cache", None),
                || al_or(
                    al_map_get_or(opts, "no-typecheck", None),
                    || al_or(
                        al_map_get_or(opts, "strict-types", None),
                        || al_or(
                            al_map_get_or(opts, "o2", None),
                            || al_or(
                                al_map_get_or(opts, "check-contracts", None),
                                || al_or(
                                    al_map_get_or(opts, "fast", None),
                                    || al_or(
                                        al_map_get_or(opts, "shake", None),
                                        || (
                                            (!((al_map_get_or(opts, "caps", None)).is_none())) ||
                                            (
                                                (!((al_map_get_or(opts, "lib-dir", None)).is_none())) ||
                                                (!((al_map_get_or(opts, "cache-dir", None)).is_none()))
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
}

