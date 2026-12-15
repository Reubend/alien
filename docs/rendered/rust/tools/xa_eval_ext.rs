// [Alien pure view (rust) | 9 fns, 0 structs | 4 effectful]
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

/// Format a user-facing CLI flag name for an alien-eval mode symbol.
// local
fn xae_mode_flag(m: Val) -> String {
    if al_eq(m, sym("self-test")) {
        "--self-test"
    } else if al_eq(m, sym("eval-file")) {
        "--eval-file"
    } else if al_eq(m, sym("eval-expr")) {
        "--eval"
    } else if al_eq(m, sym("dist-node2")) {
        "--dist-node2"
    } else {
        ""
    }
}

/// Reject conflicting or repeated mode flags, otherwise continue parsing with `new-mode`.
// local
fn xae_cli_set_mode(cur: Val, new_mode: Val) -> Val {
    if cur.is_none() {
        None
    } else {
        vec![
            sym("err"),
            concat("Conflicting mode flags: ", xae_mode_flag(cur), " and ", xae_mode_flag(new_mode))
        ]
    }
}

/// Reject CLI options that the selected mode cannot honor so flags are never silently dropped.
// local
fn xae_cli_mode_err(cfg: Val) -> Val {
    let mode = al_at(cfg, 0);
    let call_fn = al_at(cfg, 2);
    let args_str = al_at(cfg, 3);
    let raw_flag = al_at(cfg, 4);
    let contracts = al_at(cfg, 7);
    if (mode.is_none() || al_eq(mode, sym("err")) || al_eq(mode, sym("help"))) {
        None
    } else if ((!call_fn.is_none()) && (!(al_eq(mode, sym("eval-file"))))) {
        concat("--call cannot be combined with ", xae_mode_flag(mode))
    } else if ((!args_str.is_none()) && (!(al_eq(mode, sym("eval-file"))))) {
        concat("--args cannot be combined with ", xae_mode_flag(mode))
    } else if ((!args_str.is_none()) && call_fn.is_none()) {
        "--args requires --call <fn>"
    } else if ((al_eq(mode, sym("self-test")) || al_eq(mode, sym("dist-node2"))) &&
        (al_truthy(&(raw_flag)) || al_truthy(&(contracts)))) {
        concat((if al_truthy(&(raw_flag)) { "--raw" } else { "--check-contracts" }), " cannot be combined with ", xae_mode_flag(mode))
    } else {
        None
    }
}

/// Parse flags once so a path or argument that spells --check-contracts stays data.
pub fn xae_cli_parse(argv: XaeStrList, mode: Val, eval_file: Val, call_fn: Val, args_str: Val, raw_flag: bool, eval_expr: Val, dist_args: Val, contracts: bool) -> Vec<Val> {
    if argv.is_none() {
        let cfg = vec![mode, eval_file, call_fn, args_str, raw_flag, eval_expr, dist_args, contracts];
        let merr = xae_cli_mode_err(cfg);
        if merr.is_none() {
            cfg
        } else {
            vec![sym("err"), merr]
        }
    } else {
        let a = head(argv);
        let rem = tail(argv);
        if (a == "--") {
            let cfg = vec![mode, eval_file, call_fn, args_str, raw_flag, eval_expr, dist_args, contracts];
            let merr = xae_cli_mode_err(cfg);
            if merr.is_none() {
                cfg
            } else {
                vec![sym("err"), merr]
            }
        } else if ((a == "--gc-size") || (a == "--gc-thresh")) {
            if pairp(rem) {
                xae_cli_parse(tail(rem), mode, eval_file, call_fn, args_str, raw_flag, eval_expr, dist_args, contracts)
            } else {
                vec![sym("err"), concat("Missing value for ", a)]
            }
        } else if ((a == "--gc-stats") || (a == "--profile")) {
            xae_cli_parse(rem, mode, eval_file, call_fn, args_str, raw_flag, eval_expr, dist_args, contracts)
        } else if (a == "--check-contracts") {
            xae_cli_parse(rem, mode, eval_file, call_fn, args_str, raw_flag, eval_expr, dist_args, true)
        } else if ((a == "--help") || (a == "-h")) {
            vec![sym("help")]
        } else if (a == "--self-test") {
            let ce = xae_cli_set_mode(mode, sym("self-test"));
            if ce.is_none() {
                xae_cli_parse(rem, sym("self-test"), eval_file, call_fn, args_str, raw_flag, eval_expr, dist_args, contracts)
            } else {
                ce
            }
        } else if (a == "--raw") {
            xae_cli_parse(rem, mode, eval_file, call_fn, args_str, true, eval_expr, dist_args, contracts)
        } else if (a == "--eval-file") {
            let ce = xae_cli_set_mode(mode, sym("eval-file"));
            if (!ce.is_none()) {
                ce
            } else if pairp(rem) {
                xae_cli_parse(tail(rem), sym("eval-file"), head(rem), call_fn, args_str, raw_flag, eval_expr, dist_args, contracts)
            } else {
                vec![sym("err"), "Missing path for --eval-file"]
            }
        } else if (a == "--call") {
            if pairp(rem) {
                xae_cli_parse(tail(rem), mode, eval_file, head(rem), args_str, raw_flag, eval_expr, dist_args, contracts)
            } else {
                vec![sym("err"), "Missing fn for --call"]
            }
        } else if (a == "--args") {
            if pairp(rem) {
                xae_cli_parse(tail(rem), mode, eval_file, call_fn, head(rem), raw_flag, eval_expr, dist_args, contracts)
            } else {
                vec![sym("err"), "Missing sexp for --args"]
            }
        } else if (a == "--eval") {
            let ce = xae_cli_set_mode(mode, sym("eval-expr"));
            if (!ce.is_none()) {
                ce
            } else if pairp(rem) {
                xae_cli_parse(tail(rem), sym("eval-expr"), eval_file, call_fn, args_str, raw_flag, head(rem), dist_args, contracts)
            } else {
                vec![sym("err"), "Missing expr for --eval"]
            }
        } else if (a == "--dist-node2") {
            let ce = xae_cli_set_mode(mode, sym("dist-node2"));
            if (!ce.is_none()) {
                ce
            } else if (pairp(rem) && pairp(tail(rem)) && pairp(tail(tail(rem)))) {
                xae_cli_parse(tail(tail(tail(rem))), sym("dist-node2"), eval_file, call_fn, args_str, raw_flag, eval_expr, vec![head(rem), head(tail(rem)), nth(2, rem)], contracts)
            } else {
                vec![sym("err"), "Missing args for --dist-node2"]
            }
        } else {
            vec![sym("err"), concat("Unknown CLI option: ", a)]
        }
    }
}

/// Prints an evaluation result either raw (for strings under --raw) or formatted via xae-format-sexp.
// !caps: !io
pub fn xae_print_result(val: Val, raw_flag: Val) -> Val {
    if (al_truthy(&(raw_flag)) && stringp(val)) {
        print(val)
    } else {
        print(xae_format_sexp(val))
    }
}

/// Loads and evaluates a regular source file from disk, optionally invoking --call with parsed --args, and returns a process exit code.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_cli_eval_file(path: Val, call_fn: Val, args_str: Val, raw_flag: Val, contracts: bool) -> Val {
    let st_r = xa_try(
        (|| {
            sys_stat(path)
        })
    );
    if (!(vecp(st_r) && al_eq(al_at(st_r, 0), sym("ok")))) {
        print("Error: cannot read file:", path);
        1
    } else {
        let st = al_at(st_r, 1);
        if st.is_none() {
            print("Error: file not found:", path);
            1
        } else if (al_truthy(&(nth(3, st))) || (!((nth(2, st) & 61440) == 32768))) {
            print("Error: cannot read file:", path);
            1
        } else {
            let rd = xa_try(
                (|| {
                    read_file(path)
                })
            );
            if (!(vecp(rd) && al_eq(al_at(rd, 0), sym("ok")))) {
                print("Error: cannot read file:", path);
                1
            } else {
                let src = al_at(rd, 1);
                let env = map_put((if al_truthy(&(contracts)) { xae_make_env_ct() } else { xae_make_env() }), 17, sym("check-maps"));
                let (load_ok, load_val, env1) = xae_try_run_ex(src, env);
                if (!al_truthy(&(load_ok))) {
                    print("LispError:", load_val);
                    1
                } else if call_fn.is_none() {
                    xae_print_result(load_val, raw_flag);
                    0
                } else if xae_genv_bindings(env1).contains_key(sym("xa-cli-main")) {
                    let call_r = xae_try_call(env1, "xa-cli-main", None);
                    if (!al_truthy(&(head(call_r)))) {
                        print("LispError:", tail(call_r));
                        1
                    } else {
                        let v = tail(call_r);
                        if al_truthy(&(fixnump(v))) {
                            (v & 255)
                        } else {
                            0
                        }
                    }
                } else {
                    let parsed_a = (if args_str.is_none() { cons(true, None) } else { xae_try_parse_args(args_str) });
                    if (!al_truthy(&(head(parsed_a)))) {
                        print("LispError:", tail(parsed_a));
                        1
                    } else {
                        let call_r = xae_try_call(env1, call_fn, tail(parsed_a));
                        if (!al_truthy(&(head(call_r)))) {
                            print("LispError:", tail(call_r));
                            1
                        } else {
                            xae_print_result(tail(call_r), raw_flag);
                            0
                        }
                    }
                }
            }
        }
    }
}

/// Evaluates an inline --eval expression string (honoring --check-contracts and --raw) and returns a process exit code.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_cli_eval_expr(src: Val, raw_flag: Val, contracts: bool) -> Val {
    let env = map_put((if al_truthy(&(contracts)) { xae_make_env_ct() } else { xae_make_env() }), 17, sym("check-maps"));
    let r = xae_try_run(src, env);
    if al_truthy(&(head(r))) {
        xae_print_result(tail(r), raw_flag);
        0
    } else {
        print("LispError:", tail(r));
        1
    }
}

/// Returns the canonical CLI usage line for alien-eval.
pub fn xae_usage_line() -> String {
    "Usage: alien-eval --self-test | --eval-file <path> [--call <fn>] [--args <sexp>] [--raw] [--check-contracts] | --eval <expr> [--raw] [--check-contracts] | --help"
}

/// Standalone CLI entry point for alien-eval dispatching self-test, file/expr evaluation, distributed test worker, and help.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xa_cli_main() -> Val {
    let cfg = xae_cli_parse(tail(sys_argv()), None, None, None, None, None, None, None, None);
    let mode = al_at(cfg, 0);
    if al_eq(mode, sym("self-test")) {
        xae_run_self_test()
    } else if al_eq(mode, sym("eval-file")) {
        xae_cli_eval_file(al_at(cfg, 1), al_at(cfg, 2), al_at(cfg, 3), al_at(cfg, 4), al_at(cfg, 7))
    } else if al_eq(mode, sym("eval-expr")) {
        xae_cli_eval_expr(al_at(cfg, 5), al_at(cfg, 4), al_at(cfg, 7))
    } else if al_eq(mode, sym("dist-node2")) {
        let da = al_at(cfg, 6);
        xae_run_dist_node2(nth(0, da), nth(1, da), nth(2, da))
    } else if al_eq(mode, sym("err")) {
        print("Error:", al_at(cfg, 1));
        1
    } else if al_eq(mode, sym("help")) {
        print(xae_usage_line());
        0
    } else {
        print(xae_usage_line());
        1
    }
}

