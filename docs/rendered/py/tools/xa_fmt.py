# [Alien pure view (python) | 21 fns, 0 structs | 11 effectful]
# effects: sys-exec=22
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Write formatted source bytes directly to stdout (fd 1) without appending an extraneous trailing newline.
# !caps: !io
def xaf_write_stdout(s: str):
    if al_num_eq(al_len(s), 0):
        return None
    else:
        return write_stdout(s)

# POSIX shell helper checking that no ancestor directory or leaf of `$1` is a symlink (allowing macOS /tmp and /var via os_lnk).
# local
def xaf_sh_chk_pfx() -> str:
    return "chk_pfx() { p=\"$1\"; while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; cur=\"/\"; p=\"${p#/}\"; while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; "

# Check via shell test whether a path is a symlink, traverses a symlinked ancestor, or is a non-regular file so `-i` refuses to clobber it.
# !caps: !exec
def xaf_not_regular_p(path: str) -> bool:
    ex = sys_exec(
        [
            "/bin/sh",
            "-c",
            ("PATH=/usr/bin:/bin; " + xaf_sh_portable_fns() + xaf_sh_chk_pfx() + "if ! chk_pfx \"$1\" || [ -L \"$1\" ] || [ ! -f \"$1\" ]; then exit 0; else exit 1; fi"),
            "_",
            path
        ],
        ""
    )
    return al_bool(al_num_eq(nth(0, ex), 0))

# POSIX shell prelude shared with alien/alien-run (GNU coreutils on Linux, BSD userland on macOS): `st FMT ARGS`
# runs GNU `stat -c FMT` or the BSD `stat -f` translation, `mv_t` replaces a non-directory (`mv -fT` / `mv -fh`),
# and `cp_mode` copies a mode (`chmod --reference`); the other helpers are unused here.
def xaf_sh_portable_fns() -> str:
    return "xp_bsd() { [ ! -e /proc/self ] && [ -f /System/Library/CoreServices/SystemVersion.plist ]; }; st() { _sf=$1; shift; if ! xp_bsd; then stat -c \"$_sf\" \"$@\"; return; fi; _so=; _sa=0; while [ -n \"$_sf\" ]; do case $_sf in %a*) _so=\"$_so@%Mp%Lp\"; _sa=1;; %h*) _so=\"$_so%l\";; %Y*) _so=\"$_so%m\";; %Z*) _so=\"$_so%c\";; %s*) _so=\"$_so%z\";; %f*) _so=\"$_so%Xp\";; %A*) _so=\"$_so%Sp\";; %?*) _so=\"$_so${_sf%\"${_sf#??}\"}\";; *) _so=\"$_so${_sf%\"${_sf#?}\"}\"; _sf=${_sf#?}; continue;; esac; _sf=${_sf#??}; done; if [ \"$_sa\" = 0 ]; then stat -f \"$_so\" \"$@\"; return; fi; _sr=$(stat -f \"$_so\" \"$@\") || return 1; printf '%s\\n' \"$_sr\" | sed 's/@0*\\([0-7]\\)/\\1/g'; }; cm_d() { chmod -- \"0$1\" \"$2\" 2>/dev/null || chmod -- \"$1\" \"$2\"; }; mv_t() { if xp_bsd; then if [ -d \"$2\" ] && [ ! -L \"$2\" ]; then return 1; fi; mv -fh -- \"$1\" \"$2\"; else mv -fT -- \"$1\" \"$2\"; fi; }; cp_mode() { if xp_bsd; then _cm=$(stat -f %Mp%Lp -- \"$1\") && chmod -- \"$_cm\" \"$2\"; else chmod --reference=\"$1\" -- \"$2\"; fi; }; os_lnk() { case $1 in /tmp|/var) ;; *) return 1;; esac; xp_bsd || return 1; _ot=$(readlink -- \"$1\" 2>/dev/null) || return 1; case $_ot in \"private$1\"|\"/private$1\") ;; *) return 1;; esac; [ ! -L /private ] && [ -d \"/private$1\" ] && [ ! -L \"/private$1\" ]; }; sha256_() { if xp_bsd; then shasum -a 256; else sha256sum; fi; }; "

# Return the POSIX shell script that safely writes via temp-file + chmod + atomic rename with symlink/ancestor/hardlink/RO guards.
def xaf_atomic_script() -> str:
    return ("PATH=/usr/bin:/bin; " + xaf_sh_portable_fns() + xaf_sh_chk_pfx() + "if ! chk_pfx \"$1\" || [ -L \"$1\" ] || [ ! -f \"$1\" ]; then echo \"alien-fmt: refusing to overwrite symlink or non-regular file: $1\" >&2; exit 1; fi; if [ \"$(st %h -- \"$1\")\" != 1 ]; then echo \"alien-fmt: refusing to rewrite a file with multiple hard links (rename would break the link): $1\" >&2; exit 1; fi; case \"$(st %A -- \"$1\")\" in ??w*) ;; *) echo \"alien-fmt: refusing to overwrite a read-only file: $1\" >&2; exit 1;; esac; d=$(dirname -- \"$1\"); b=$(basename -- \"$1\"); t=$(mktemp -- \"$d/.${b}.fmt.XXXXXX\") || exit 1; cat > \"$t\" && cp_mode \"$1\" \"$t\" && mv_t \"$t\" \"$1\" || { rm -f -- \"$t\"; exit 1; }")

# Print a runtime diagnostic to stderr without a Lisp backtrace and return exit code 1.
# local
# !caps: !io
def xaf_fail(msg: str) -> int:
    print_err(msg)
    return 1

# Atomically replace a regular file in place with formatted output via `xaf-atomic-script`, returning (values ok err).
# !caps: (!fs !exec)
def xaf_write_atomic(path: str, out: str):
    ex = sys_exec(["/bin/sh", "-c", xaf_atomic_script(), "_", path], out)
    rc = nth(0, ex)
    if al_num_eq(rc, 0):
        return (True, None)
    else:
        return (None, ("alien-fmt write error for " + path + ": " + xaf_trim_right(nth(2, ex))))

# Safely read a regular file under `xa-try`, rejecting stat errors, directories, FIFOs, and non-regular files.
# !caps: (!fs-ro !try)
def xaf_read_source_safe(path: str):
    st_r = xa_try((lambda : sys_stat(path)))
    if (not (vecp(st_r) and al_eq(al_at(st_r, 0), sym("ok")))):
        return (None, ("cannot stat " + path + ": " + str((al_at(st_r, 1) if vecp(st_r) else st_r))))
    else:
        st = al_at(st_r, 1)
        if (st is None):
            return (None, ("cannot read " + path + ": file not found"))
        elif al_truthy(nth(3, st)):
            return (None, ("cannot read " + path + ": is a directory"))
        elif (not al_num_eq((nth(2, st) & 61440), 32768)):
            return (None, ("cannot read " + path + ": not a regular file"))
        else:
            rd = xa_try((lambda : read_file(path)))
            if (vecp(rd) and al_eq(al_at(rd, 0), sym("ok"))):
                return (True, al_at(rd, 1))
            else:
                return (None, ("cannot read " + path + ": " + str((al_at(rd, 1) if vecp(rd) else rd))))

# Format, check, or atomically rewrite each CLI input file while enforcing comment preservation.
# !caps: (!io !fs !exec !try)
def xaf_process_files(files: XafStrlist, in_place, check_only, flags: list[Any], changed_cnt: int) -> int:
    if (files is None):
        if (al_truthy(check_only) and (changed_cnt > 0)):
            return xaf_fail(("alien-fmt --check: " + str(changed_cnt) + " file(s) need formatting"))
        else:
            return 0
    else:
        path = head(files)
        if (al_truthy(in_place) and al_truthy(xaf_not_regular_p(path))):
            return xaf_fail(("alien-fmt: refusing to format symlink or non-regular file in place: " + path))
        else:
            rok, src = xaf_read_source_safe(path)
            if (rok is None):
                return xaf_fail(("alien-fmt: " + src))
            else:
                ok, chg, out = xaf_format_source(src, flags)
                if (ok is None):
                    return xaf_fail(("alien-fmt parse error in " + path + ": " + chg))
                elif ((not al_eq(src, out)) and (not al_truthy(xaf_check_comments_preserved(src, out)))):
                    return xaf_fail(("alien-fmt internal error: comment drift in " + path))
                elif al_truthy(check_only):
                    if al_truthy(chg):
                        print(("[DIFF] " + path))
                        return xaf_process_files(tail(files), in_place, check_only, flags, al_wrap((changed_cnt + 1)))
                    else:
                        return xaf_process_files(tail(files), in_place, check_only, flags, changed_cnt)
                elif al_truthy(in_place):
                    if al_truthy(chg):
                        wok, werr = xaf_write_atomic(path, out)
                        if (wok is None):
                            return xaf_fail(werr)
                        else:
                            print(("[FMT] " + path + " (" + str(al_len(src)) + " -> " + str(al_len(out)) + " B)"))
                            return xaf_process_files(tail(files), in_place, check_only, flags, al_wrap((changed_cnt + 1)))
                    else:
                        return xaf_process_files(tail(files), in_place, check_only, flags, changed_cnt)
                else:
                    has_more = al_bool((not (tail(files) is None)))
                    if (al_truthy(has_more) and (al_len(out) > 0) and (not al_num_eq(al_at(out, -1), 10))):
                        xaf_write_stdout((out + "\n"))
                    else:
                        xaf_write_stdout(out)
                    return xaf_process_files(tail(files), in_place, check_only, flags, changed_cnt)

# Collect all remaining arguments after `--` as literal file paths.
def xaf_parse_cli_files(args: XafStrlist, files: XafStrlist) -> XafStrlist:
    if (args is None):
        return reverse(files)
    else:
        return xaf_parse_cli_files(tail(args), cons(head(args), files))

# Treat a following option as a missing discovery value, not as a prefix or number.
def xaf_disc_value_missing_p(args):
    if (tail(args) is None):
        return True
    else:
        next = head(tail(args))
        return (
            al_equal(next, "-i") or
            (
                al_equal(next, "-h") or
                (
                    al_bool((al_len(next) >= 2)) and
                    (al_bool(al_num_eq(al_at(next, 0), 45)) and al_bool(al_num_eq(al_at(next, 1), 45)))
                )
            )
        )

# Parse CLI flags (`-i`, `--check`, `--self-test`, `--no-*`, `--fold-*`, `--discover-*`) and file arguments.
# Slot 6 of dcfg records explicit tuning (slots 4/5 track higher-order vs standard discovery), independently of the tuning values or the discovery mode.
def xaf_parse_cli(args, in_place, check_only, self_test, flags, dcfg, files):
    if (args is None):
        return [in_place, check_only, self_test, flags, reverse(files), dcfg]
    else:
        a = head(args)
        if al_equal(a, "--"):
            return [in_place, check_only, self_test, flags, xaf_parse_cli_files(tail(args), files), dcfg]
        elif (al_equal(a, "-h") or al_equal(a, "--help")):
            return [sym("help"), None, None, flags, None, dcfg]
        elif (al_equal(a, "-i") or al_equal(a, "--in-place")):
            return xaf_parse_cli(tail(args), True, check_only, self_test, flags, dcfg, files)
        elif al_equal(a, "--check"):
            return xaf_parse_cli(tail(args), in_place, True, self_test, flags, dcfg, files)
        elif al_equal(a, "--self-test"):
            return xaf_parse_cli(tail(args), in_place, check_only, True, flags, dcfg, files)
        elif al_equal(a, "--no-letstar"):
            return xaf_parse_cli(tail(args), in_place, check_only, self_test, map_put(flags, 0, None), dcfg, files)
        elif al_equal(a, "--no-thread"):
            return xaf_parse_cli(tail(args), in_place, check_only, self_test, map_put(flags, 1, None), dcfg, files)
        elif al_equal(a, "--no-cond"):
            return xaf_parse_cli(tail(args), in_place, check_only, self_test, map_put(flags, 2, None), dcfg, files)
        elif al_equal(a, "--no-and"):
            return xaf_parse_cli(tail(args), in_place, check_only, self_test, map_put(flags, 3, None), dcfg, files)
        elif al_equal(a, "--fold-macros"):
            return xaf_parse_cli(tail(args), in_place, check_only, self_test, map_put(flags, 4, True), dcfg, files)
        elif al_equal(a, "--fold-discovered"):
            return xaf_parse_cli(tail(args), in_place, check_only, self_test, map_put(flags, 5, True), dcfg, files)
        elif al_equal(a, "--discover-macros"):
            return xaf_parse_cli(tail(args), in_place, check_only, self_test, flags, map_put(map_put(dcfg, 0, True), 5, True), files)
        elif al_equal(a, "--discover-higher-order"):
            return xaf_parse_cli(tail(args), in_place, check_only, self_test, flags, map_put(map_put(dcfg, 0, True), 4, True), files)
        elif al_equal(a, "--discover-prefix"):
            if al_truthy(xaf_disc_value_missing_p(args)):
                return [sym("usage-error"), "--discover-prefix requires an argument", None, flags, None, dcfg]
            else:
                pfx = head(tail(args))
                if (not al_truthy(xaf_disc_valid_prefix_p(pfx))):
                    return [sym("usage-error"), ("invalid --discover-prefix: " + pfx), None, flags, None, dcfg]
                else:
                    return xaf_parse_cli(tail(tail(args)), in_place, check_only, self_test, flags, map_put(map_put(dcfg, 1, pfx), 6, True), files)
        elif (al_equal(a, "--discover-min-gain") or al_equal(a, "--discover-max")):
            if al_truthy(xaf_disc_value_missing_p(args)):
                return [sym("usage-error"), (a + " requires an argument"), None, flags, None, dcfg]
            else:
                ok, v = xaf_disc_parse_nonneg_int(head(tail(args)))
                if (ok is None):
                    return [sym("usage-error"), ("invalid " + a + ": " + head(tail(args))), None, flags, None, dcfg]
                else:
                    slot = (2 if al_equal(a, "--discover-min-gain") else 3)
                    return xaf_parse_cli(tail(tail(args)), in_place, check_only, self_test, flags, map_put(map_put(dcfg, slot, v), 6, True), files)
        elif ((al_len(a) > 1) and al_num_eq(al_at(a, 0), 45)):
            return [sym("usage-error"), ("unknown option: " + a), None, flags, None, dcfg]
        else:
            return xaf_parse_cli(tail(args), in_place, check_only, self_test, flags, dcfg, cons(a, files))

# Return the one-line CLI usage summary for `alien-fmt`.
def xaf_usage_line() -> str:
    return "Usage: alien-fmt [--self-test | -i | --check | --discover-macros | --discover-higher-order] [--no-letstar] [--no-thread] [--no-cond] [--no-and] [--fold-macros | --fold-discovered] [--discover-prefix <pfx>] [--discover-min-gain <n>] [--discover-max <n>] [--] <file.aln ...>"

# Print full CLI help text describing formatting, folding, and discovery options.
# !caps: !io
def xaf_print_help() -> int:
    print(xaf_usage_line())
    print("  -i, --in-place   Rewrite files in place (atomic rename; refuses symlinks, non-regular files,")
    print("                   read-only files and files with more than one hard link)")
    print("  --check          Report files that need formatting; exit 1 if any")
    print("  --self-test      Run the built-in self-test")
    print("  --fold-macros    Fold repeated shapes into lib/macros.aln (Tier 1) and in-file macros (Tier 2) calls")
    print("  --fold-discovered  Fold the macros defined at the top of the input (see --discover-macros) back into the code")
    print("  --discover-macros / --discover-higher-order  Choose one; cannot combine with -i, --check, or formatting flags")
    print("  --discover-prefix <pfx>, --discover-min-gain <n>, --discover-max <n>  Tune macro discovery")
    print("  --help, -h       Show this help message")
    return 0

# Reports CLI usage errors without a Lisp backtrace.
# !caps: !io
def xaf_cli_error(msg: str) -> int:
    print_err(("alien-fmt: " + msg + " (try --help)"))
    return 2

# Parse argv using shared CLI defaults; discovery tracks explicit mode/tuning even when values equal defaults.
def xaf_cli_config(args):
    return xaf_parse_cli(args, None, None, None, [True, True, True, True, None, None], [None, "auto-mac-", 25, 15, None, None, None], None)

# Reject combinations that would silently ignore a requested CLI action or setting.
def xaf_cli_mode_error(in_place, check_only, self_test, flags, dcfg, files):
    formatting = (
        True
        if (not al_truthy(al_at(flags, 0)))
        else (
            True
            if (not al_truthy(al_at(flags, 1)))
            else (
                True
                if (not al_truthy(al_at(flags, 2)))
                else (True if (not al_truthy(al_at(flags, 3))) else al_or(al_at(flags, 4), lambda: al_at(flags, 5)))
            )
        )
    )
    no_pass = (
        al_bool((not al_truthy(al_at(flags, 0)))) or
        (
            al_bool((not al_truthy(al_at(flags, 1)))) or
            (al_bool((not al_truthy(al_at(flags, 2)))) or al_bool((not al_truthy(al_at(flags, 3)))))
        )
    )
    discovery = al_at(dcfg, 0)
    tuning = al_at(dcfg, 6)
    if (al_truthy(self_test) and
        (al_truthy(in_place) or
            al_truthy(check_only) or
            al_truthy(discovery) or
            al_truthy(tuning) or
            al_truthy(formatting) or
            (not (files is None)))):
        return "--self-test cannot be combined with formatting, discovery, or file arguments"
    elif (al_truthy(in_place) and al_truthy(check_only)):
        return "-i/--in-place and --check are mutually exclusive"
    elif (al_truthy(al_at(flags, 4)) and al_truthy(al_at(flags, 5))):
        return "--fold-macros and --fold-discovered are mutually exclusive"
    elif (al_truthy(al_at(flags, 5)) and al_truthy(no_pass)):
        return "--fold-discovered cannot be combined with --no-* formatting flags"
    elif (al_truthy(al_at(dcfg, 4)) and al_truthy(al_at(dcfg, 5))):
        return "--discover-macros and --discover-higher-order are mutually exclusive"
    elif (al_truthy(tuning) and (not al_truthy(discovery))):
        return "discovery tuning requires --discover-macros or --discover-higher-order"
    elif (al_truthy(discovery) and
        (al_truthy(in_place) or al_truthy(check_only) or al_truthy(formatting))):
        return "macro discovery cannot be combined with -i/--in-place, --check, or formatting flags"
    elif ((files is None) and
        (al_truthy(in_place) or al_truthy(check_only) or al_truthy(discovery) or al_truthy(formatting))):
        return "at least one input file is required"
    else:
        return None

# Check self-test conflicts at the parser boundary to avoid recursively invoking the self-test on failure.
def xaf_st_self_test_conflict_p(args):
    cfg = xaf_cli_config(cons("--self-test", args))
    return al_equal(xaf_cli_mode_error(al_at(cfg, 0), al_at(cfg, 1), al_at(cfg, 2), al_at(cfg, 3), al_at(cfg, 5), al_at(cfg, 4)), "--self-test cannot be combined with formatting, discovery, or file arguments")

# Checks that parse errors, --check diffs, and discovery parse errors exit 1 cleanly without a Lisp backtrace.
# local
# !caps: (!io !fs !exec !try)
def xaf_st_cli_clean_errors(self: str) -> bool:
    mk = sys_exec(["mktemp", "-d", "/tmp/alien_fmt_ce_XXXXXX"], "")
    raw_td = (nth(1, mk) if al_num_eq(nth(0, mk), 0) else "")
    td = (
        lambda n:
            (
                al_sub(raw_td, 0, al_wrap((n - 1)))
                if ((n > 0) and al_num_eq(al_at(raw_td, al_wrap((n - 1))), 10))
                else raw_td
            )
    )(al_len(raw_td))
    if al_num_eq(al_len(td), 0):
        return None
    else:
        bad_f = (td + "/bad.aln")
        dirty_f = (td + "/dirty.aln")
        sym_f = (td + "/sym.aln")
        real_d = (td + "/reald")
        sym_d = (td + "/symd")
        anc_f = (real_d + "/a.aln")
        sym_anc_f = (sym_d + "/a.aln")
        _md = sys_mkdir(real_d)
        _w1 = write_file(bad_f, "(def f (x)\n")
        _w2 = write_file(dirty_f, "(def f (x) (let ((a 1)) (let ((b 2)) (+ a b))))\n")
        _w3 = write_file(anc_f, "(def f (x) (let ((a 1)) (let ((b 2)) (+ a b))))\n")
        _ln = sys_exec(["/bin/ln", "-s", dirty_f, sym_f], "")
        _ln2 = sys_exec(["/bin/ln", "-s", real_d, sym_d], "")
        r_bad = sys_exec([self, bad_f], "")
        r_chk = sys_exec([self, "--check", dirty_f], "")
        r_sym = sys_exec([self, "-i", sym_f], "")
        r_anc = sys_exec([self, "-i", sym_anc_f], "")
        anc_untouched = al_equal(read_file(anc_f), "(def f (x) (let ((a 1)) (let ((b 2)) (+ a b))))\n")
        r_dsc = sys_exec([self, "--discover-macros", bad_f], "")
        _rm = sys_exec(["rm", "-rf", "--", td], "")
        no_bt = (lambda r: (
            al_bool(al_num_eq(nth(0, r), 1)) and
            (
                al_bool((string_find(nth(2, r), "LispError", 0) < 0)) and
                al_bool((string_find(nth(2, r), "Backtrace:", 0) < 0))
            )
        ))
        ok = (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (no_bt(r_dsc) if al_truthy(anc_untouched) else None)
                                        if (string_find(nth(2, r_anc), "symlink", 0) >= 0)
                                        else None
                                    )
                                    if al_truthy(no_bt(r_anc))
                                    else None
                                )
                                if (string_find(nth(2, r_sym), "symlink", 0) >= 0)
                                else None
                            )
                            if al_truthy(no_bt(r_sym))
                            else None
                        )
                        if (string_find(nth(1, r_chk), "[DIFF]", 0) >= 0)
                        else None
                    )
                    if al_truthy(no_bt(r_chk))
                    else None
                )
                if (string_find(nth(2, r_bad), "parse error", 0) >= 0)
                else None
            )
            if al_truthy(no_bt(r_bad))
            else None
        )
        print((("  [PASS] " if al_truthy(ok) else "[FAIL] ") + "cli-clean-exit-1-no-backtrace"))
        return ok

# Checks that discovery cannot mask a conflicting check, rewrite, fold, or self-test request.
# !caps: (!io !fs !exec !try)
def xaf_st_cli_discovery_modes():
    self = sys_readlink("/proc/self/exe")
    r_check = sys_exec([self, "--check", "--discover-macros", "unused.aln"], "")
    r_write = sys_exec([self, "-i", "--discover-higher-order", "unused.aln"], "")
    r_fold = sys_exec([self, "--fold-discovered", "--discover-macros", "unused.aln"], "")
    r_both = sys_exec([self, "--discover-macros", "--discover-higher-order", "unused.aln"], "")
    r_reversed = sys_exec([self, "--discover-higher-order", "--discover-macros", "unused.aln"], "")
    r_tuning = sys_exec([self, "--discover-prefix", "foo", "unused.aln"], "")
    r_empty = sys_exec([self, "--check"], "")
    r_fmix1 = sys_exec([self, "--fold-macros", "--fold-discovered", "unused.aln"], "")
    r_fmix2 = sys_exec([self, "--fold-discovered", "--fold-macros", "unused.aln"], "")
    r_fno1 = sys_exec([self, "--fold-discovered", "--no-letstar", "unused.aln"], "")
    r_fno2 = sys_exec([self, "--no-letstar", "--fold-discovered", "unused.aln"], "")
    ok = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                (
                                                                                                    (
                                                                                                        al_bool(al_num_eq(nth(0, r_empty), 2)) and
                                                                                                        al_bool((string_find(nth(2, r_empty), "at least one input file is required", 0) >= 0))
                                                                                                    )
                                                                                                    if al_truthy(xaf_st_self_test_conflict_p(["--discover-min-gain", "25"]))
                                                                                                    else None
                                                                                                )
                                                                                                if al_truthy(xaf_st_self_test_conflict_p(["--discover-prefix", "foo"]))
                                                                                                else None
                                                                                            )
                                                                                            if al_truthy(xaf_st_self_test_conflict_p(["--no-letstar"]))
                                                                                            else None
                                                                                        )
                                                                                        if al_truthy(xaf_st_self_test_conflict_p(["--discover-macros"]))
                                                                                        else None
                                                                                    )
                                                                                    if al_equal(nth(2, r_fno2), nth(2, r_fno1))
                                                                                    else None
                                                                                )
                                                                                if al_num_eq(nth(0, r_fno2), 2)
                                                                                else None
                                                                            )
                                                                            if (string_find(nth(2, r_fno1), "cannot be combined", 0) >= 0)
                                                                            else None
                                                                        )
                                                                        if al_num_eq(nth(0, r_fno1), 2)
                                                                        else None
                                                                    )
                                                                    if al_equal(nth(2, r_fmix2), nth(2, r_fmix1))
                                                                    else None
                                                                )
                                                                if al_num_eq(nth(0, r_fmix2), 2)
                                                                else None
                                                            )
                                                            if (string_find(nth(2, r_fmix1), "mutually exclusive", 0) >= 0)
                                                            else None
                                                        )
                                                        if al_num_eq(nth(0, r_fmix1), 2)
                                                        else None
                                                    )
                                                    if (string_find(nth(2, r_tuning), "discovery tuning requires", 0) >= 0)
                                                    else None
                                                )
                                                if al_num_eq(nth(0, r_tuning), 2)
                                                else None
                                            )
                                            if al_equal(nth(2, r_reversed), nth(2, r_both))
                                            else None
                                        )
                                        if al_num_eq(nth(0, r_reversed), 2)
                                        else None
                                    )
                                    if (string_find(nth(2, r_both), "mutually exclusive", 0) >= 0)
                                    else None
                                )
                                if al_num_eq(nth(0, r_both), 2)
                                else None
                            )
                            if (string_find(nth(2, r_fold), "macro discovery cannot be combined", 0) >= 0)
                            else None
                        )
                        if al_num_eq(nth(0, r_fold), 2)
                        else None
                    )
                    if (string_find(nth(2, r_write), "macro discovery cannot be combined", 0) >= 0)
                    else None
                )
                if al_num_eq(nth(0, r_write), 2)
                else None
            )
            if (string_find(nth(2, r_check), "macro discovery cannot be combined", 0) >= 0)
            else None
        )
        if al_num_eq(nth(0, r_check), 2)
        else None
    )
    print((("  [PASS] " if al_truthy(ok) else "[FAIL] ") + "cli-discovery-modes-and-empty-check"))
    return (xaf_st_cli_clean_errors(self) if al_truthy(ok) else None)

# Top-level `alien-fmt` CLI entrypoint dispatching help, self-test, macro discovery, and file formatting.
# !caps: (!io !fs !exec !try)
def xa_cli_main() -> int:
    argv = sys_argv()
    args = (None if (argv is None) else tail(argv))
    cfg = xaf_cli_config(args)
    in_place = al_at(cfg, 0)
    check_only = al_at(cfg, 1)
    self_test = al_at(cfg, 2)
    flags = al_at(cfg, 3)
    files = al_at(cfg, 4)
    dcfg = al_at(cfg, 5)
    if al_eq(in_place, sym("help")):
        return xaf_print_help()
    elif al_eq(in_place, sym("usage-error")):
        return xaf_cli_error(check_only)
    else:
        err = xaf_cli_mode_error(in_place, check_only, self_test, flags, dcfg, files)
        if al_truthy(err):
            return xaf_cli_error(err)
        elif al_truthy(self_test):
            return xaf_run_self_test()
        elif (files is None):
            print(xaf_usage_line())
            return 0
        elif al_truthy(al_at(dcfg, 0)):
            return xaf_discover_files(files, dcfg)
        else:
            return xaf_process_files(files, in_place, check_only, ([None, None, None, None, True, True] if al_truthy(al_at(flags, 5)) else flags), 0)

