// [Alien pure view (rust) | 21 fns, 0 structs | 11 effectful]
// effects: sys-exec=22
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

/// Write formatted source bytes directly to stdout (fd 1) without appending an extraneous trailing newline.
// !caps: !io
pub fn xaf_write_stdout(s: String) -> Val {
    if (s.len() == 0) {
        None
    } else {
        write_stdout(s)
    }
}

/// POSIX shell helper checking that no ancestor directory or leaf of `$1` is a symlink (allowing macOS /tmp and /var via os_lnk).
// local
fn xaf_sh_chk_pfx() -> String {
    "chk_pfx() { p=\"$1\"; while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; cur=\"/\"; p=\"${p#/}\"; while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; "
}

/// Check via shell test whether a path is a symlink, traverses a symlinked ancestor, or is a non-regular file so `-i` refuses to clobber it.
// !caps: !exec
pub fn xaf_not_regular_p(path: String) -> bool {
    let ex = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            concat("PATH=/usr/bin:/bin; ", xaf_sh_portable_fns(), xaf_sh_chk_pfx(), "if ! chk_pfx \"$1\" || [ -L \"$1\" ] || [ ! -f \"$1\" ]; then exit 0; else exit 1; fi"),
            "_",
            path
        ],
        ""
    );
    (nth(0, ex) == 0)
}

/// POSIX shell prelude shared with alien/alien-run (GNU coreutils on Linux, BSD userland on macOS): `st FMT ARGS`
/// runs GNU `stat -c FMT` or the BSD `stat -f` translation, `mv_t` replaces a non-directory (`mv -fT` / `mv -fh`),
/// and `cp_mode` copies a mode (`chmod --reference`); the other helpers are unused here.
pub fn xaf_sh_portable_fns() -> String {
    "xp_bsd() { [ ! -e /proc/self ] && [ -f /System/Library/CoreServices/SystemVersion.plist ]; }; st() { _sf=$1; shift; if ! xp_bsd; then stat -c \"$_sf\" \"$@\"; return; fi; _so=; _sa=0; while [ -n \"$_sf\" ]; do case $_sf in %a*) _so=\"$_so@%Mp%Lp\"; _sa=1;; %h*) _so=\"$_so%l\";; %Y*) _so=\"$_so%m\";; %Z*) _so=\"$_so%c\";; %s*) _so=\"$_so%z\";; %f*) _so=\"$_so%Xp\";; %A*) _so=\"$_so%Sp\";; %?*) _so=\"$_so${_sf%\"${_sf#??}\"}\";; *) _so=\"$_so${_sf%\"${_sf#?}\"}\"; _sf=${_sf#?}; continue;; esac; _sf=${_sf#??}; done; if [ \"$_sa\" = 0 ]; then stat -f \"$_so\" \"$@\"; return; fi; _sr=$(stat -f \"$_so\" \"$@\") || return 1; printf '%s\\n' \"$_sr\" | sed 's/@0*\\([0-7]\\)/\\1/g'; }; cm_d() { chmod -- \"0$1\" \"$2\" 2>/dev/null || chmod -- \"$1\" \"$2\"; }; mv_t() { if xp_bsd; then if [ -d \"$2\" ] && [ ! -L \"$2\" ]; then return 1; fi; mv -fh -- \"$1\" \"$2\"; else mv -fT -- \"$1\" \"$2\"; fi; }; cp_mode() { if xp_bsd; then _cm=$(stat -f %Mp%Lp -- \"$1\") && chmod -- \"$_cm\" \"$2\"; else chmod --reference=\"$1\" -- \"$2\"; fi; }; os_lnk() { case $1 in /tmp|/var) ;; *) return 1;; esac; xp_bsd || return 1; _ot=$(readlink -- \"$1\" 2>/dev/null) || return 1; case $_ot in \"private$1\"|\"/private$1\") ;; *) return 1;; esac; [ ! -L /private ] && [ -d \"/private$1\" ] && [ ! -L \"/private$1\" ]; }; sha256_() { if xp_bsd; then shasum -a 256; else sha256sum; fi; }; "
}

/// Return the POSIX shell script that safely writes via temp-file + chmod + atomic rename with symlink/ancestor/hardlink/RO guards.
pub fn xaf_atomic_script() -> String {
    concat("PATH=/usr/bin:/bin; ", xaf_sh_portable_fns(), xaf_sh_chk_pfx(), "if ! chk_pfx \"$1\" || [ -L \"$1\" ] || [ ! -f \"$1\" ]; then echo \"alien-fmt: refusing to overwrite symlink or non-regular file: $1\" >&2; exit 1; fi; if [ \"$(st %h -- \"$1\")\" != 1 ]; then echo \"alien-fmt: refusing to rewrite a file with multiple hard links (rename would break the link): $1\" >&2; exit 1; fi; case \"$(st %A -- \"$1\")\" in ??w*) ;; *) echo \"alien-fmt: refusing to overwrite a read-only file: $1\" >&2; exit 1;; esac; d=$(dirname -- \"$1\"); b=$(basename -- \"$1\"); t=$(mktemp -- \"$d/.${b}.fmt.XXXXXX\") || exit 1; cat > \"$t\" && cp_mode \"$1\" \"$t\" && mv_t \"$t\" \"$1\" || { rm -f -- \"$t\"; exit 1; }")
}

/// Print a runtime diagnostic to stderr without a Lisp backtrace and return exit code 1.
// local
// !caps: !io
fn xaf_fail(msg: String) -> i64 {
    print_err(msg);
    1
}

/// Atomically replace a regular file in place with formatted output via `xaf-atomic-script`, returning (values ok err).
// !caps: (!fs !exec)
pub fn xaf_write_atomic(path: String, out: String) -> Val {
    let ex = sys_exec(vec!["/bin/sh", "-c", xaf_atomic_script(), "_", path], out);
    let rc = nth(0, ex);
    if (rc == 0) {
        (true, None)
    } else {
        (None, concat("alien-fmt write error for ", path, ": ", xaf_trim_right(nth(2, ex))))
    }
}

/// Safely read a regular file under `xa-try`, rejecting stat errors, directories, FIFOs, and non-regular files.
// !caps: (!fs-ro !try)
pub fn xaf_read_source_safe(path: String) -> Val {
    let st_r = xa_try(
        (|| {
            sys_stat(path)
        })
    );
    if (!(vecp(st_r) && al_eq(al_at(st_r, 0), sym("ok")))) {
        (None, concat("cannot stat ", path, ": ", (if vecp(st_r) { al_at(st_r, 1) } else { st_r }).to_string()))
    } else {
        let st = al_at(st_r, 1);
        if st.is_none() {
            (None, concat("cannot read ", path, ": file not found"))
        } else if al_truthy(&(nth(3, st))) {
            (None, concat("cannot read ", path, ": is a directory"))
        } else if (!((nth(2, st) & 61440) == 32768)) {
            (None, concat("cannot read ", path, ": not a regular file"))
        } else {
            let rd = xa_try(
                (|| {
                    read_file(path)
                })
            );
            if (vecp(rd) && al_eq(al_at(rd, 0), sym("ok"))) {
                (true, al_at(rd, 1))
            } else {
                (None, concat("cannot read ", path, ": ", (if vecp(rd) { al_at(rd, 1) } else { rd }).to_string()))
            }
        }
    }
}

/// Format, check, or atomically rewrite each CLI input file while enforcing comment preservation.
// !caps: (!io !fs !exec !try)
pub fn xaf_process_files(files: XafStrlist, in_place: Val, check_only: Val, flags: Vec<Val>, changed_cnt: i64) -> i64 {
    if files.is_none() {
        if (al_truthy(&(check_only)) && (changed_cnt > 0)) {
            xaf_fail(concat("alien-fmt --check: ", changed_cnt.to_string(), " file(s) need formatting"))
        } else {
            0
        }
    } else {
        let path = head(files);
        if (al_truthy(&(in_place)) && al_truthy(&(xaf_not_regular_p(path)))) {
            xaf_fail(concat("alien-fmt: refusing to format symlink or non-regular file in place: ", path))
        } else {
            let (rok, src) = xaf_read_source_safe(path);
            if rok.is_none() {
                xaf_fail(concat("alien-fmt: ", src))
            } else {
                let (ok, chg, out) = xaf_format_source(src, flags);
                if ok.is_none() {
                    xaf_fail(concat("alien-fmt parse error in ", path, ": ", chg))
                } else if ((!(al_eq(src, out))) && (!(al_truthy(&(xaf_check_comments_preserved(src, out)))))) {
                    xaf_fail(concat("alien-fmt internal error: comment drift in ", path))
                } else if al_truthy(&(check_only)) {
                    if al_truthy(&(chg)) {
                        print(concat("[DIFF] ", path));
                        xaf_process_files(tail(files), in_place, check_only, flags, al_wrap((changed_cnt + 1)))
                    } else {
                        xaf_process_files(tail(files), in_place, check_only, flags, changed_cnt)
                    }
                } else if al_truthy(&(in_place)) {
                    if al_truthy(&(chg)) {
                        let (wok, werr) = xaf_write_atomic(path, out);
                        if wok.is_none() {
                            xaf_fail(werr)
                        } else {
                            print(concat("[FMT] ", path, " (", src.len().to_string(), " -> ", out.len().to_string(), " B)"));
                            xaf_process_files(tail(files), in_place, check_only, flags, al_wrap((changed_cnt + 1)))
                        }
                    } else {
                        xaf_process_files(tail(files), in_place, check_only, flags, changed_cnt)
                    }
                } else {
                    let has_more = (!tail(files).is_none());
                    if (al_truthy(&(has_more)) && (out.len() > 0) && (!(al_at(out, -1) == 10))) {
                        xaf_write_stdout(concat(out, "\n"));
                    } else {
                        xaf_write_stdout(out);
                    }
                    xaf_process_files(tail(files), in_place, check_only, flags, changed_cnt)
                }
            }
        }
    }
}

/// Collect all remaining arguments after `--` as literal file paths.
pub fn xaf_parse_cli_files(args: XafStrlist, files: XafStrlist) -> XafStrlist {
    if args.is_none() {
        reverse(files)
    } else {
        xaf_parse_cli_files(tail(args), cons(head(args), files))
    }
}

/// Treat a following option as a missing discovery value, not as a prefix or number.
pub fn xaf_disc_value_missing_p(args: Val) -> Val {
    if tail(args).is_none() {
        true
    } else {
        let next = head(tail(args));
        (
            (next == "-i") ||
            ((next == "-h") || ((next.len() >= 2) && ((al_at(next, 0) == 45) && (al_at(next, 1) == 45))))
        )
    }
}

/// Parse CLI flags (`-i`, `--check`, `--self-test`, `--no-*`, `--fold-*`, `--discover-*`) and file arguments.
/// Slot 6 of dcfg records explicit tuning (slots 4/5 track higher-order vs standard discovery), independently of the tuning values or the discovery mode.
pub fn xaf_parse_cli(args: Val, in_place: Val, check_only: Val, self_test: Val, flags: Val, dcfg: Val, files: Val) -> Val {
    if args.is_none() {
        vec![in_place, check_only, self_test, flags, reverse(files), dcfg]
    } else {
        let a = head(args);
        if (a == "--") {
            vec![in_place, check_only, self_test, flags, xaf_parse_cli_files(tail(args), files), dcfg]
        } else if ((a == "-h") || (a == "--help")) {
            vec![sym("help"), None, None, flags, None, dcfg]
        } else if ((a == "-i") || (a == "--in-place")) {
            xaf_parse_cli(tail(args), true, check_only, self_test, flags, dcfg, files)
        } else if (a == "--check") {
            xaf_parse_cli(tail(args), in_place, true, self_test, flags, dcfg, files)
        } else if (a == "--self-test") {
            xaf_parse_cli(tail(args), in_place, check_only, true, flags, dcfg, files)
        } else if (a == "--no-letstar") {
            xaf_parse_cli(tail(args), in_place, check_only, self_test, map_put(flags, 0, None), dcfg, files)
        } else if (a == "--no-thread") {
            xaf_parse_cli(tail(args), in_place, check_only, self_test, map_put(flags, 1, None), dcfg, files)
        } else if (a == "--no-cond") {
            xaf_parse_cli(tail(args), in_place, check_only, self_test, map_put(flags, 2, None), dcfg, files)
        } else if (a == "--no-and") {
            xaf_parse_cli(tail(args), in_place, check_only, self_test, map_put(flags, 3, None), dcfg, files)
        } else if (a == "--fold-macros") {
            xaf_parse_cli(tail(args), in_place, check_only, self_test, map_put(flags, 4, true), dcfg, files)
        } else if (a == "--fold-discovered") {
            xaf_parse_cli(tail(args), in_place, check_only, self_test, map_put(flags, 5, true), dcfg, files)
        } else if (a == "--discover-macros") {
            xaf_parse_cli(tail(args), in_place, check_only, self_test, flags, map_put(map_put(dcfg, 0, true), 5, true), files)
        } else if (a == "--discover-higher-order") {
            xaf_parse_cli(tail(args), in_place, check_only, self_test, flags, map_put(map_put(dcfg, 0, true), 4, true), files)
        } else if (a == "--discover-prefix") {
            if al_truthy(&(xaf_disc_value_missing_p(args))) {
                vec![sym("usage-error"), "--discover-prefix requires an argument", None, flags, None, dcfg]
            } else {
                let pfx = head(tail(args));
                if (!al_truthy(&(xaf_disc_valid_prefix_p(pfx)))) {
                    vec![sym("usage-error"), concat("invalid --discover-prefix: ", pfx), None, flags, None, dcfg]
                } else {
                    xaf_parse_cli(tail(tail(args)), in_place, check_only, self_test, flags, map_put(map_put(dcfg, 1, pfx), 6, true), files)
                }
            }
        } else if ((a == "--discover-min-gain") || (a == "--discover-max")) {
            if al_truthy(&(xaf_disc_value_missing_p(args))) {
                vec![sym("usage-error"), concat(a, " requires an argument"), None, flags, None, dcfg]
            } else {
                let (ok, v) = xaf_disc_parse_nonneg_int(head(tail(args)));
                if ok.is_none() {
                    vec![sym("usage-error"), concat("invalid ", a, ": ", head(tail(args))), None, flags, None, dcfg]
                } else {
                    let slot = (if (a == "--discover-min-gain") { 2 } else { 3 });
                    xaf_parse_cli(tail(tail(args)), in_place, check_only, self_test, flags, map_put(map_put(dcfg, slot, v), 6, true), files)
                }
            }
        } else if ((a.len() > 1) && (al_at(a, 0) == 45)) {
            vec![sym("usage-error"), concat("unknown option: ", a), None, flags, None, dcfg]
        } else {
            xaf_parse_cli(tail(args), in_place, check_only, self_test, flags, dcfg, cons(a, files))
        }
    }
}

/// Return the one-line CLI usage summary for `alien-fmt`.
pub fn xaf_usage_line() -> String {
    "Usage: alien-fmt [--self-test | -i | --check | --discover-macros | --discover-higher-order] [--no-letstar] [--no-thread] [--no-cond] [--no-and] [--fold-macros | --fold-discovered] [--discover-prefix <pfx>] [--discover-min-gain <n>] [--discover-max <n>] [--] <file.aln ...>"
}

/// Print full CLI help text describing formatting, folding, and discovery options.
// !caps: !io
pub fn xaf_print_help() -> i64 {
    print(xaf_usage_line());
    print("  -i, --in-place   Rewrite files in place (atomic rename; refuses symlinks, non-regular files,");
    print("                   read-only files and files with more than one hard link)");
    print("  --check          Report files that need formatting; exit 1 if any");
    print("  --self-test      Run the built-in self-test");
    print("  --fold-macros    Fold repeated shapes into lib/macros.aln (Tier 1) and in-file macros (Tier 2) calls");
    print("  --fold-discovered  Fold the macros defined at the top of the input (see --discover-macros) back into the code");
    print("  --discover-macros / --discover-higher-order  Choose one; cannot combine with -i, --check, or formatting flags");
    print("  --discover-prefix <pfx>, --discover-min-gain <n>, --discover-max <n>  Tune macro discovery");
    print("  --help, -h       Show this help message");
    0
}

/// Reports CLI usage errors without a Lisp backtrace.
// !caps: !io
pub fn xaf_cli_error(msg: String) -> i64 {
    print_err(concat("alien-fmt: ", msg, " (try --help)"));
    2
}

/// Parse argv using shared CLI defaults; discovery tracks explicit mode/tuning even when values equal defaults.
pub fn xaf_cli_config(args: Val) -> Val {
    xaf_parse_cli(args, None, None, None, vec![true, true, true, true, None, None], vec![None, "auto-mac-", 25, 15, None, None, None], None)
}

/// Reject combinations that would silently ignore a requested CLI action or setting.
pub fn xaf_cli_mode_error(in_place: Val, check_only: Val, self_test: Val, flags: Val, dcfg: Val, files: Val) -> Val {
    let formatting = if (!(al_truthy(&(al_at(flags, 0))))) {
        true
    } else {
        if (!(al_truthy(&(al_at(flags, 1))))) {
            true
        } else {
            if (!(al_truthy(&(al_at(flags, 2))))) {
                true
            } else {
                if (!(al_truthy(&(al_at(flags, 3))))) {
                    true
                } else {
                    al_or(al_at(flags, 4), || al_at(flags, 5))
                }
            }
        }
    };
    let no_pass = (
        (!(al_truthy(&(al_at(flags, 0))))) ||
        (
            (!(al_truthy(&(al_at(flags, 1))))) ||
            ((!(al_truthy(&(al_at(flags, 2))))) || (!(al_truthy(&(al_at(flags, 3))))))
        )
    );
    let discovery = al_at(dcfg, 0);
    let tuning = al_at(dcfg, 6);
    if (al_truthy(&(self_test)) &&
        (al_truthy(&(in_place)) ||
            al_truthy(&(check_only)) ||
            al_truthy(&(discovery)) ||
            al_truthy(&(tuning)) ||
            al_truthy(&(formatting)) ||
            (!files.is_none()))) {
        "--self-test cannot be combined with formatting, discovery, or file arguments"
    } else if (al_truthy(&(in_place)) && al_truthy(&(check_only))) {
        "-i/--in-place and --check are mutually exclusive"
    } else if (al_truthy(&(al_at(flags, 4))) && al_truthy(&(al_at(flags, 5)))) {
        "--fold-macros and --fold-discovered are mutually exclusive"
    } else if (al_truthy(&(al_at(flags, 5))) && al_truthy(&(no_pass))) {
        "--fold-discovered cannot be combined with --no-* formatting flags"
    } else if (al_truthy(&(al_at(dcfg, 4))) && al_truthy(&(al_at(dcfg, 5)))) {
        "--discover-macros and --discover-higher-order are mutually exclusive"
    } else if (al_truthy(&(tuning)) && (!al_truthy(&(discovery)))) {
        "discovery tuning requires --discover-macros or --discover-higher-order"
    } else if (al_truthy(&(discovery)) &&
        (al_truthy(&(in_place)) || al_truthy(&(check_only)) || al_truthy(&(formatting)))) {
        "macro discovery cannot be combined with -i/--in-place, --check, or formatting flags"
    } else if (files.is_none() &&
        (al_truthy(&(in_place)) ||
            al_truthy(&(check_only)) ||
            al_truthy(&(discovery)) ||
            al_truthy(&(formatting)))) {
        "at least one input file is required"
    } else {
        None
    }
}

/// Check self-test conflicts at the parser boundary to avoid recursively invoking the self-test on failure.
pub fn xaf_st_self_test_conflict_p(args: Val) -> Val {
    let cfg = xaf_cli_config(cons("--self-test", args));
    (xaf_cli_mode_error(al_at(cfg, 0), al_at(cfg, 1), al_at(cfg, 2), al_at(cfg, 3), al_at(cfg, 5), al_at(cfg, 4)) == "--self-test cannot be combined with formatting, discovery, or file arguments")
}

/// Checks that parse errors, --check diffs, and discovery parse errors exit 1 cleanly without a Lisp backtrace.
// local
// !caps: (!io !fs !exec !try)
fn xaf_st_cli_clean_errors(self_: String) -> bool {
    let mk = sys_exec(vec!["mktemp", "-d", "/tmp/alien_fmt_ce_XXXXXX"], "");
    let raw_td = (if (nth(0, mk) == 0) { nth(1, mk) } else { "" });
    let td = {
        let n = raw_td.len();
        if ((n > 0) && (al_at(raw_td, al_wrap((n - 1))) == 10)) {
            (&raw_td[0..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            raw_td
        }
    };
    if (td.len() == 0) {
        None
    } else {
        let bad_f = concat(td, "/bad.aln");
        let dirty_f = concat(td, "/dirty.aln");
        let sym_f = concat(td, "/sym.aln");
        let real_d = concat(td, "/reald");
        let sym_d = concat(td, "/symd");
        let anc_f = concat(real_d, "/a.aln");
        let sym_anc_f = concat(sym_d, "/a.aln");
        let _md = sys_mkdir(real_d);
        let _w1 = write_file(bad_f, "(def f (x)\n");
        let _w2 = write_file(dirty_f, "(def f (x) (let ((a 1)) (let ((b 2)) (+ a b))))\n");
        let _w3 = write_file(anc_f, "(def f (x) (let ((a 1)) (let ((b 2)) (+ a b))))\n");
        let _ln = sys_exec(vec!["/bin/ln", "-s", dirty_f, sym_f], "");
        let _ln2 = sys_exec(vec!["/bin/ln", "-s", real_d, sym_d], "");
        let r_bad = sys_exec(vec![self_, bad_f], "");
        let r_chk = sys_exec(vec![self_, "--check", dirty_f], "");
        let r_sym = sys_exec(vec![self_, "-i", sym_f], "");
        let r_anc = sys_exec(vec![self_, "-i", sym_anc_f], "");
        let anc_untouched = (read_file(anc_f) == "(def f (x) (let ((a 1)) (let ((b 2)) (+ a b))))\n");
        let r_dsc = sys_exec(vec![self_, "--discover-macros", bad_f], "");
        let _rm = sys_exec(vec!["rm", "-rf", "--", td], "");
        let no_bt = (|r: Val| -> bool {
            (
                (nth(0, r) == 1) &&
                ((string_find(nth(2, r), "LispError", 0) < 0) && (string_find(nth(2, r), "Backtrace:", 0) < 0))
            )
        });
        let ok = if al_truthy(&(no_bt(r_bad))) {
            if (string_find(nth(2, r_bad), "parse error", 0) >= 0) {
                if al_truthy(&(no_bt(r_chk))) {
                    if (string_find(nth(1, r_chk), "[DIFF]", 0) >= 0) {
                        if al_truthy(&(no_bt(r_sym))) {
                            if (string_find(nth(2, r_sym), "symlink", 0) >= 0) {
                                if al_truthy(&(no_bt(r_anc))) {
                                    if (string_find(nth(2, r_anc), "symlink", 0) >= 0) {
                                        (if al_truthy(&(anc_untouched)) { no_bt(r_dsc) } else { None })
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
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        print(concat((if al_truthy(&(ok)) { "  [PASS] " } else { "[FAIL] " }), "cli-clean-exit-1-no-backtrace"));
        ok
    }
}

/// Checks that discovery cannot mask a conflicting check, rewrite, fold, or self-test request.
// !caps: (!io !fs !exec !try)
pub fn xaf_st_cli_discovery_modes() -> Val {
    let self_ = sys_readlink("/proc/self/exe");
    let r_check = sys_exec(vec![self_, "--check", "--discover-macros", "unused.aln"], "");
    let r_write = sys_exec(vec![self_, "-i", "--discover-higher-order", "unused.aln"], "");
    let r_fold = sys_exec(vec![self_, "--fold-discovered", "--discover-macros", "unused.aln"], "");
    let r_both = sys_exec(vec![self_, "--discover-macros", "--discover-higher-order", "unused.aln"], "");
    let r_reversed = sys_exec(vec![self_, "--discover-higher-order", "--discover-macros", "unused.aln"], "");
    let r_tuning = sys_exec(vec![self_, "--discover-prefix", "foo", "unused.aln"], "");
    let r_empty = sys_exec(vec![self_, "--check"], "");
    let r_fmix1 = sys_exec(vec![self_, "--fold-macros", "--fold-discovered", "unused.aln"], "");
    let r_fmix2 = sys_exec(vec![self_, "--fold-discovered", "--fold-macros", "unused.aln"], "");
    let r_fno1 = sys_exec(vec![self_, "--fold-discovered", "--no-letstar", "unused.aln"], "");
    let r_fno2 = sys_exec(vec![self_, "--no-letstar", "--fold-discovered", "unused.aln"], "");
    let ok = if (nth(0, r_check) == 2) {
        if (string_find(nth(2, r_check), "macro discovery cannot be combined", 0) >= 0) {
            if (nth(0, r_write) == 2) {
                if (string_find(nth(2, r_write), "macro discovery cannot be combined", 0) >= 0) {
                    if (nth(0, r_fold) == 2) {
                        if (string_find(nth(2, r_fold), "macro discovery cannot be combined", 0) >= 0) {
                            if (nth(0, r_both) == 2) {
                                if (string_find(nth(2, r_both), "mutually exclusive", 0) >= 0) {
                                    if (nth(0, r_reversed) == 2) {
                                        if (nth(2, r_reversed) == nth(2, r_both)) {
                                            if (nth(0, r_tuning) == 2) {
                                                if (string_find(nth(2, r_tuning), "discovery tuning requires", 0) >= 0) {
                                                    if (nth(0, r_fmix1) == 2) {
                                                        if (string_find(nth(2, r_fmix1), "mutually exclusive", 0) >= 0) {
                                                            if (nth(0, r_fmix2) == 2) {
                                                                if (nth(2, r_fmix2) == nth(2, r_fmix1)) {
                                                                    if (nth(0, r_fno1) == 2) {
                                                                        if (string_find(nth(2, r_fno1), "cannot be combined", 0) >= 0) {
                                                                            if (nth(0, r_fno2) == 2) {
                                                                                if (nth(2, r_fno2) == nth(2, r_fno1)) {
                                                                                    if al_truthy(&(xaf_st_self_test_conflict_p(vec!["--discover-macros"]))) {
                                                                                        if al_truthy(&(xaf_st_self_test_conflict_p(vec!["--no-letstar"]))) {
                                                                                            if al_truthy(&(xaf_st_self_test_conflict_p(vec!["--discover-prefix", "foo"]))) {
                                                                                                if al_truthy(&(xaf_st_self_test_conflict_p(vec!["--discover-min-gain", "25"]))) {
                                                                                                    (
                                                                                                        (nth(0, r_empty) == 2) &&
                                                                                                        (string_find(nth(2, r_empty), "at least one input file is required", 0) >= 0)
                                                                                                    )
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
    };
    print(concat((if al_truthy(&(ok)) { "  [PASS] " } else { "[FAIL] " }), "cli-discovery-modes-and-empty-check"));
    (if al_truthy(&(ok)) { xaf_st_cli_clean_errors(self_) } else { None })
}

/// Top-level `alien-fmt` CLI entrypoint dispatching help, self-test, macro discovery, and file formatting.
// !caps: (!io !fs !exec !try)
pub fn xa_cli_main() -> i64 {
    let argv = sys_argv();
    let args = (if argv.is_none() { None } else { tail(argv) });
    let cfg = xaf_cli_config(args);
    let in_place = al_at(cfg, 0);
    let check_only = al_at(cfg, 1);
    let self_test = al_at(cfg, 2);
    let flags = al_at(cfg, 3);
    let files = al_at(cfg, 4);
    let dcfg = al_at(cfg, 5);
    if al_eq(in_place, sym("help")) {
        xaf_print_help()
    } else if al_eq(in_place, sym("usage-error")) {
        xaf_cli_error(check_only)
    } else {
        let err = xaf_cli_mode_error(in_place, check_only, self_test, flags, dcfg, files);
        if al_truthy(&(err)) {
            xaf_cli_error(err)
        } else if al_truthy(&(self_test)) {
            xaf_run_self_test()
        } else if files.is_none() {
            print(xaf_usage_line());
            0
        } else if al_truthy(&(al_at(dcfg, 0))) {
            xaf_discover_files(files, dcfg)
        } else {
            xaf_process_files(files, in_place, check_only, (if al_truthy(&(al_at(flags, 5))) { vec![None, None, None, None, true, true] } else { flags }), 0)
        }
    }
}

