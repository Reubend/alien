// [Alien pure view (rust) | 7 fns, 0 structs | 4 effectful]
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

/// Prints `alien-air-eval` CLI usage and supported flags to stdout and returns exit code 0.
// !caps: !io
pub fn xaire_print_help() -> i64 {
    print("Usage: alien-air-eval [OPTIONS]");
    print("  --self-test           Run built-in AIR-H + AIR-L + fact-check self-test suite");
    print("  --file <path>         Load AIR module from file");
    print("  --eval '<air-mod>'    Load AIR module from string");
    print("  --call <fn>           Entry function (default: xa_main or main)");
    print("  --args '(<arg> ...)'  Optional ALIEN literal args");
    print("  --check-facts         Assert dynamic facts (§4.2) at defs, h.refine & params");
    print("  --fuel <N>            Execution fuel limit (default: 10000000)");
    print("  --expect-trap <KIND>  Exit 0 when execution traps with KIND");
    print("  --help, -h            Show this help message");
    0
}

/// Constructs the default CLI option map (including the default 10,000,000 fuel limit).
pub fn xaire_default_cfg() -> XaaeStrMap {
    let m = HashMap::new();
    let m_2 = map_put(m, "self-test", None);
    let m_3 = map_put(m_2, "file", None);
    let m_4 = map_put(m_3, "eval", None);
    let m_5 = map_put(m_4, "call", None);
    let m_6 = map_put(m_5, "args", None);
    let m_7 = map_put(m_6, "check-facts", None);
    let m_8 = map_put(m_7, "fuel", 10000000);
    let m_9 = map_put(m_8, "expect-trap", None);
    let m_10 = map_put(m_9, "help", None);
    m_10
}

/// Tail-recursively parses CLI flags (`--self-test`, `--file`, `--eval`, `--call`, `--args`,
/// `--check-facts`, `--fuel`, `--expect-trap`, `--help`).
pub fn xaire_parse_cli(args: XaaeStrList, cfg: XaaeStrMap) -> XaaeParseRes {
    if args.is_none() {
        cons(true, cfg)
    } else {
        let a = head(args);
        let rem = tail(args);
        if ((a == "--help") || (a == "-h")) {
            xaire_parse_cli(rem, map_put(cfg, "help", true))
        } else if (a == "--self-test") {
            xaire_parse_cli(rem, map_put(cfg, "self-test", true))
        } else if (a == "--check-facts") {
            xaire_parse_cli(rem, map_put(cfg, "check-facts", true))
        } else if (a == "--file") {
            if rem.is_none() {
                cons(None, "missing value for --file")
            } else {
                xaire_parse_cli(tail(rem), map_put(cfg, "file", head(rem)))
            }
        } else if (a == "--eval") {
            if rem.is_none() {
                cons(None, "missing value for --eval")
            } else {
                xaire_parse_cli(tail(rem), map_put(cfg, "eval", head(rem)))
            }
        } else if (a == "--call") {
            if rem.is_none() {
                cons(None, "missing value for --call")
            } else {
                xaire_parse_cli(tail(rem), map_put(cfg, "call", head(rem)))
            }
        } else if (a == "--args") {
            if rem.is_none() {
                cons(None, "missing value for --args")
            } else {
                xaire_parse_cli(tail(rem), map_put(cfg, "args", head(rem)))
            }
        } else if (a == "--fuel") {
            if rem.is_none() {
                cons(None, "missing value for --fuel")
            } else {
                let fs = head(rem);
                let fv = if ((fs.len() == 0) || (fs.len() > 19) || (al_at(fs, 0) == 45)) {
                    None
                } else {
                    xaire_parse_int_str(fs)
                };
                if (fv.is_none() || (!al_truthy(&(fixnump(fv)))) || (fv < 0)) {
                    cons(None, concat("invalid --fuel value: ", fs))
                } else {
                    xaire_parse_cli(tail(rem), map_put(map_put(cfg, "fuel", fv), "fuel-set", true))
                }
            }
        } else if (a == "--expect-trap") {
            if rem.is_none() {
                cons(None, "missing value for --expect-trap")
            } else {
                xaire_parse_cli(tail(rem), map_put(cfg, "expect-trap", head(rem)))
            }
        } else {
            cons(None, concat("unknown option: ", a))
        }
    }
}

/// Parses the `--args` S-expression string into a proper list of entry arguments, rejecting malformed or dotted lists.
pub fn xaire_parse_cli_args_str(s: Option<String>) -> XaaeParseRes {
    if s.is_none() {
        xaire_ok(None)
    } else {
        let pr = xaire_safe_parse_lisp(s);
        if al_truthy(&(xaire_err_p(pr))) {
            pr
        } else {
            let fs = tail(pr);
            if fs.is_none() {
                xaire_ok(None)
            } else if (tail(fs).is_none() && al_truthy(&(xaire_proper_list_p(head(fs))))) {
                xaire_ok(head(fs))
            } else {
                xaire_err("invalid --args: expected exactly one proper list")
            }
        }
    }
}

/// Prints a CLI usage error to stderr and returns exit code 2.
// !caps: !io
pub fn xaire_usage_err(msg: String) -> i64 {
    print_err(concat("alien-air-eval: error: ", msg));
    2
}

/// Read an AIR module from a regular file, mapping stat/read failures to a CLI diagnostic.
// !caps: (!fs-ro !try)
pub fn xaire_read_cli_file(fp: String) -> XaaeParseRes {
    let r = xa_try(
        (|| {
            let st = sys_stat(fp);
            if st.is_none() {
                xaire_err(concat("file not found: ", fp))
            } else if (!((nth(2, st) & 61440) == 32768)) {
                xaire_err(concat("not a regular file: ", fp))
            } else {
                xaire_ok(read_file(fp))
            }
        })
    );
    if al_eq(al_at(r, 0), sym("ok")) {
        al_at(r, 1)
    } else {
        xaire_err(concat("could not read file: ", fp, ": ", (al_at(r, 1)).to_string()))
    }
}

/// Exported CLI entrypoint dispatching --help, --self-test, or a module run with --expect-trap.
// !caps: (!io !fs-ro !try)
pub fn xa_cli_main() -> i64 {
    let pres = xaire_parse_cli(tail(sys_argv()), xaire_default_cfg());
    if head(pres).is_none() {
        xaire_usage_err(tail(pres))
    } else {
        let cfg = tail(pres);
        if al_truthy(&(cfg.get("help"))) {
            xaire_print_help()
        } else if al_truthy(&(cfg.get("self-test"))) {
            if (al_truthy(&(cfg.get("file"))) ||
                al_truthy(&(cfg.get("eval"))) ||
                al_truthy(&(cfg.get("call"))) ||
                al_truthy(&(cfg.get("args"))) ||
                al_truthy(&(cfg.get("check-facts"))) ||
                al_truthy(&(cfg.get("expect-trap"))) ||
                al_truthy(&(cfg.get("fuel-set")))) {
                xaire_usage_err("--self-test cannot be combined with execution options")
            } else {
                xaire_report_self_tests(xaire_run_all_self_tests(), 0, 0)
            }
        } else if (cfg.get("file").is_none() && cfg.get("eval").is_none()) {
            xaire_usage_err("must specify --self-test, --file <path>, or --eval '<air-module>'")
        } else if ((!cfg.get("file").is_none()) && (!cfg.get("eval").is_none())) {
            xaire_usage_err("cannot specify both --file and --eval")
        } else {
            let src_res = if (!cfg.get("eval").is_none()) {
                xaire_ok(cfg.get("eval"))
            } else {
                xaire_read_cli_file(cfg.get("file"))
            };
            if al_truthy(&(xaire_err_p(src_res))) {
                print_err(concat("alien-air-eval: error: ", tail(src_res)));
                1
            } else {
                let ar = xaire_parse_cli_args_str(cfg.get("args"));
                if al_truthy(&(xaire_err_p(ar))) {
                    xaire_usage_err(tail(ar))
                } else {
                    let res = xaire_run_src(tail(src_res), cfg.get("call"), tail(ar), cfg.get("fuel"), cfg.get("check-facts"));
                    let out = xaire_res_ok_str(res);
                    let exp_trap = cfg.get("expect-trap");
                    print(out);
                    if al_eq(head(res), sym("done")) {
                        if exp_trap.is_none() {
                            0
                        } else {
                            1
                        }
                    } else if al_eq(head(res), sym("trap")) {
                        if ((!exp_trap.is_none()) && (nth(1, res) == exp_trap)) {
                            0
                        } else {
                            1
                        }
                    } else if al_eq(head(res), sym("fact-fail")) {
                        if ((!exp_trap.is_none()) && (exp_trap == "fact-fail")) {
                            0
                        } else {
                            1
                        }
                    } else {
                        1
                    }
                }
            }
        }
    }
}

