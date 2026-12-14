// [Alien pure view (rust) | 171 fns, 0 structs | 38 effectful]
// effects: sys-exec=9, io=2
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Discovered pure test-assertion macros (via alien-fmt --discover-macros)
/// Invoke a compiled binary's `--call` entrypoint and assert exact trimmed stdout.
// macro
pub fn xat_call_ok(bin: Val, fn_: Val, exp: Val, msg: Val) -> Val {
    vec![sym("xat-expect-ok-exact"), vec![sym("list"), bin, "--call", fn_], exp, msg]
}

/// Invoke a command with two leading flags plus `--call` and assert exact trimmed stdout.
// macro
pub fn xat_cmd_call_ok(bin: Val, arg1: Val, arg2: Val, fn_: Val, exp: Val, msg: Val) -> Val {
    vec![sym("xat-expect-ok-exact"), vec![sym("list"), bin, arg1, arg2, "--call", fn_], exp, msg]
}

/// Expand a table of subprocess assertions into one eager `xat-first-err` chain: `(:ok argv toks label)`, `(:fail ...)`,
/// `(:fail-out ...)` and `(:exact argv exp label)` rows splice into `(list ...)`, `(:lean ref row)` skips row without
/// lean (logged under the row label), and any other form passes through unchanged.
// macro
pub fn xat_checks(rows: Val) -> Val {
    let call = (|fn_, r, toks| {
        vec![fn_, cons(sym("list"), nth(1, r)), toks, nth(3, r)]
    });
    let toks = (|r| {
        if (nth(2, r)).is_none() {
            None
        } else {
            cons(sym("list"), nth(2, r))
        }
    });
    let conv = (|r| {
        let k = (if pairp(r) { head(r) } else { None });
        if al_eq(k, sym(":ok")) {
            call(sym("xat-expect-ok-tokens"), r, toks(r))
        } else if al_eq(k, sym(":fail")) {
            call(sym("xat-expect-fail-tokens"), r, toks(r))
        } else if al_eq(k, sym(":fail-out")) {
            call(sym("xat-expect-fail-stdout-tokens"), r, toks(r))
        } else if al_eq(k, sym(":exact")) {
            call(sym("xat-expect-ok-exact"), r, nth(2, r))
        } else {
            r
        }
    });
    let lean = (|r| {
        if (pairp(r) && al_eq(head(r), sym(":lean"))) {
            vec![sym("if"), vec![sym("xat-lean-skip"), nth(3, nth(2, r)), nth(1, r)], None, conv(nth(2, r))]
        } else {
            conv(r)
        }
    });
    let go = (|self_, xs, acc| {
        if xs.is_none() {
            reverse(acc)
        } else {
            self_(self_, tail(xs), cons(lean(head(xs)), acc))
        }
    });
    vec![sym("xat-first-err"), cons(sym("list"), go(go, rows, None))]
}

/// Bind a `(values ok out ...)` check result and short-circuit to the `out` diagnostic unless `ok`, else evaluate body.
// macro
pub fn xat_bind_ok(vars: Val, call: Val, body: Val) -> Val {
    vec![sym("bind"), vars, call, vec![sym("if"), vec![sym("null"), head(vars)], head(tail(vars)), body]]
}

/// Bind a `(values err ...)` result and short-circuit to `err` when it is non-nil, else evaluate body.
// macro
pub fn xat_bind_err(vars: Val, call: Val, body: Val) -> Val {
    vec![sym("bind"), vars, call, vec![sym("if"), vec![sym("not"), vec![sym("null"), head(vars)]], head(vars), body]]
}

/// Print a phase `[PASS]` banner with the milliseconds elapsed since `t0` and return nil to end an error chain.
// !caps: !io
pub fn xat_pass(t0: Val, name: Val, msg: Val) -> Val {
    print(concat("  [PASS] ", name, " (", xat_ms_since(t0).to_string(), " ms): ", msg));
    None
}

/// Write fixture text to a file under a scratch directory and return its path, so one binding names and populates it.
// !caps: !fs
pub fn xat_put_file(dir: Val, name: Val, text: Val) -> Val {
    let p = xat_path_join(dir, name);
    write_file(p, text);
    p
}

/// Test whether a substring appears anywhere inside a target string.
pub fn xat_contains(hay: Val, needle: Val) -> Val {
    (string_find(hay, needle, 0) >= 0)
}

/// Test whether a string begins with a given prefix.
pub fn xat_startswith(s: Val, pfx: Val) -> Val {
    string_eq_at(s, 0, pfx)
}

/// Test whether a string ends with a given suffix.
pub fn xat_endswith(s: Val, sfx: Val) -> Val {
    let ls = s.len();
    let lf = sfx.len();
    if (ls < lf) {
        None
    } else {
        string_eq_at(s, al_wrap((ls - lf)), sfx)
    }
}

/// Classify ASCII whitespace byte codes (space, tab, LF, CR).
pub fn xat_is_ws_cc(cc: Val) -> Val {
    ((cc == 32) || ((cc == 9) || ((cc == 10) || (cc == 13))))
}

/// Scan backward past trailing LF/CR bytes to normalize subprocess output.
pub fn xat_rstrip_nl_loop(s: Val, end: Val) -> Val {
    if (end <= 0) {
        ""
    } else {
        let cc = al_at(s, al_wrap((end - 1)));
        if ((cc == 10) || (cc == 13)) {
            xat_rstrip_nl_loop(s, al_wrap((end - 1)))
        } else {
            (&s[0..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }
}

/// Strip trailing newline and carriage-return characters from command output.
pub fn xat_rstrip_nl(s: Val) -> Val {
    xat_rstrip_nl_loop(s, s.len())
}

/// Advance past leading ASCII whitespace to find the first non-blank byte offset.
pub fn xat_trim_left(s: Val, idx: Val, n: Val) -> Val {
    if (idx >= n) {
        n
    } else if al_truthy(&(xat_is_ws_cc(al_at(s, idx)))) {
        xat_trim_left(s, al_wrap((idx + 1)), n)
    } else {
        idx
    }
}

/// Retreat past trailing ASCII whitespace to find the end of trimmed text.
pub fn xat_trim_right(s: Val, end: Val, lo: Val) -> Val {
    if (end <= lo) {
        lo
    } else if al_truthy(&(xat_is_ws_cc(al_at(s, al_wrap((end - 1)))))) {
        xat_trim_right(s, al_wrap((end - 1)), lo)
    } else {
        end
    }
}

/// Remove leading and trailing ASCII whitespace for exact output comparisons.
pub fn xat_trim(s: Val) -> Val {
    let n = s.len();
    let lo = xat_trim_left(s, 0, n);
    let hi = xat_trim_right(s, n, lo);
    if (lo >= hi) {
        ""
    } else {
        (&s[lo..hi] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Scan backward for the final `/` separator in a filesystem path.
pub fn xat_last_slash_loop(s: Val, idx: Val) -> Val {
    if (idx < 0) {
        -1
    } else if (al_at(s, idx) == 47) {
        idx
    } else {
        xat_last_slash_loop(s, al_wrap((idx - 1)))
    }
}

/// Drop redundant trailing `/` characters from a non-root directory path.
pub fn xat_strip_trailing_slash(s: Val, end: Val) -> Val {
    if ((end > 1) && (al_at(s, al_wrap((end - 1))) == 47)) {
        xat_strip_trailing_slash(s, al_wrap((end - 1)))
    } else {
        end
    }
}

/// Compute a path's parent directory (returning `..` when relative without a slash).
pub fn xat_dirname(path: Val) -> Val {
    let end = xat_strip_trailing_slash(path, path.len());
    let idx = xat_last_slash_loop(path, al_wrap((end - 1)));
    if (idx < 0) {
        ".."
    } else if (idx == 0) {
        "/"
    } else {
        (&path[0..idx] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Join a directory prefix and child name with a single `/` separator.
pub fn xat_path_join(dir: Val, name: Val) -> Val {
    let n = dir.len();
    if (n == 0) {
        name
    } else if (al_at(dir, al_wrap((n - 1))) == 47) {
        concat(dir, name)
    } else {
        concat(dir, "/", name)
    }
}

/// Advance past contiguous ASCII decimal digits when parsing telemetry counters.
pub fn xat_scan_digits_end(s: Val, idx: Val, n: Val) -> Val {
    if (idx >= n) {
        idx
    } else {
        let cc = al_at(s, idx);
        if ((cc >= 48) && (cc <= 57)) {
            xat_scan_digits_end(s, al_wrap((idx + 1)), n)
        } else {
            idx
        }
    }
}

/// Extract the non-negative decimal integer immediately following a marker (e.g., `GC_COLLECTIONS=`), or -1.
pub fn xat_extract_int_after(s: Val, marker: Val) -> Val {
    let pos = string_find(s, marker, 0);
    if (pos < 0) {
        -1
    } else {
        let st = al_wrap((pos + marker.len()));
        let en = xat_scan_digits_end(s, st, s.len());
        if (en <= st) {
            -1
        } else {
            ((&s[st..en] /* approximate: byte-string sub, panics off a UTF-8 boundary */) as i64)
        }
    }
}

/// Scan backward from the end of trimmed text to locate the start of its last line.
pub fn xat_last_line_loop(s: Val, idx: Val) -> Val {
    if (idx < 0) {
        0
    } else if (al_at(s, idx) == 10) {
        al_wrap((idx + 1))
    } else {
        xat_last_line_loop(s, al_wrap((idx - 1)))
    }
}

/// Extract the final non-empty trimmed line of CLI stdout for result assertions.
pub fn xat_last_nonempty_line(s: Val) -> Val {
    let tr = xat_trim(s);
    let n = tr.len();
    if (n == 0) {
        ""
    } else {
        let st = xat_last_line_loop(tr, al_wrap((n - 1)));
        xat_trim((&tr[st..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    }
}

/// Tail-recursive list length counter avoiding stack overflow and improper-list crashes on large form lists.
pub fn xat_list_len_loop(xs: Val, acc: Val) -> Val {
    if pairp(xs) {
        xat_list_len_loop(tail(xs), al_wrap((acc + 1)))
    } else {
        acc
    }
}

/// Compute proper list length for arity and count checks.
pub fn xat_list_len(xs: Val) -> Val {
    xat_list_len_loop(xs, 0)
}

/// Prepend reversed elements onto a tail list in O(n) time.
pub fn xat_rev_prepend(xs: Val, tail_2: Val) -> Val {
    if xs.is_none() {
        tail_2
    } else {
        xat_rev_prepend(tail(xs), cons(head(xs), tail_2))
    }
}

/// Concatenate two lists tail-recursively without deep call stacks.
pub fn xat_append_list(a: Val, b: Val) -> Val {
    xat_rev_prepend(reverse(a), b)
}

/// Compute non-negative elapsed milliseconds since a `sys-time-ns` timestamp.
// !caps: !io
pub fn xat_ms_since(t0: Val) -> Val {
    let dt = (sys_time_ns() - t0);
    if (dt < 0) {
        0
    } else {
        al_div(dt, 1000000)
    }
}

/// Truncate long diagnostic strings so failure messages stay concise.
pub fn xat_trunc(s: Val, maxn: Val) -> Val {
    if (s.len() <= maxn) {
        s
    } else {
        (&s[0..maxn] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Generate space-separated `pfx0 pfx1 ...` parameter names for stress tests (e.g., 130-arg calls).
pub fn xat_gen_prefixed_loop(pfx: Val, cur: Val, lim: Val, acc: Val) -> Val {
    if (cur >= lim) {
        string_join(reverse(acc), " ")
    } else {
        xat_gen_prefixed_loop(pfx, al_wrap((cur + 1)), lim, cons(concat(pfx, cur.to_string()), acc))
    }
}

/// Generate space-separated integer literals `cur..lim` for generated call sites.
pub fn xat_gen_range_loop(cur: Val, lim: Val, acc: Val) -> Val {
    if (cur > lim) {
        string_join(reverse(acc), " ")
    } else {
        xat_gen_range_loop(al_wrap((cur + 1)), lim, cons(cur.to_string(), acc))
    }
}

/// Verify every required substring appears in output, returning a diagnostic for the first missing token.
pub fn xat_check_all_tokens(s: Val, toks: Val) -> Val {
    if toks.is_none() {
        None
    } else if al_truthy(&(xat_contains(s, head(toks)))) {
        xat_check_all_tokens(s, tail(toks))
    } else {
        concat("missing token: ", head(toks))
    }
}

/// Insert a list of string keys into a HAMT map as a membership set.
pub fn xat_map_put_list(m: Val, xs: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        xat_map_put_list(map_put(m, head(xs), true), tail(xs))
    }
}

/// Check whether a filesystem path exists via `sys-stat`.
// !caps: !fs-ro
pub fn xat_stat_exists(path: Val) -> Val {
    (!sys_stat(path).is_none())
}

/// Probe standard system directories for an executable regular file matching a bare tool name.
// !caps: !fs-ro
pub fn xat_which_loop(name: Val, dirs: Val) -> Val {
    if dirs.is_none() {
        ""
    } else {
        let p = concat(head(dirs), "/", name);
        let st = sys_stat(p);
        if ((!st.is_none()) && (!(al_truthy(&(nth(3, st))))) && (!((nth(2, st) & 73) == 0))) {
            p
        } else {
            xat_which_loop(name, tail(dirs))
        }
    }
}

/// Safely probe `$HOME/.local/bin` for an optional tool only when owned by uid and not group/world-writable.
// !caps: !exec
pub fn xat_which_local(name: Val) -> Val {
    let sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac";
    let ex = sys_exec(vec!["/bin/sh", "-c", sh_cmd, "_", name], "");
    if (head(ex) == 0) {
        head(tail(ex))
    } else {
        ""
    }
}

/// Resolve an optional host tool's absolute path in system dirs or safe `$HOME/.local/bin`, else `""`.
// !caps: (!fs-ro !exec)
pub fn xat_which(name: Val) -> Val {
    let p = xat_which_loop(name, vec!["/usr/bin", "/bin", "/usr/local/bin"]);
    if (p == "") {
        xat_which_local(name)
    } else {
        p
    }
}

/// Recover the active `xa_self_test.*` scratch root from any temporary file path for skip logging.
pub fn xat_td_of(path: Val) -> Val {
    let pos = string_find(path, "xa_self_test.", 0);
    if (pos < 0) {
        ""
    } else {
        let sl = string_find(path, "/", pos);
        if (sl < 0) {
            path
        } else {
            let nxt = al_wrap((sl + 1));
            if al_truthy(&(string_eq_at(path, nxt, "c_"))) {
                let sl2 = string_find(path, "/", nxt);
                if (sl2 < 0) {
                    path
                } else {
                    (&path[0..sl2] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                }
            } else {
                (&path[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            }
        }
    }
}

/// Print a `[SKIP]` notice for a missing optional tool and record it in `skips.log` so it is never counted as PASS.
// !caps: (!io !fs)
pub fn xat_skip(tool: Val, label: Val, ref_path: Val) -> Val {
    let td = xat_td_of(ref_path);
    print(concat("  [SKIP] ", label, (if (tool == "=") { "" } else { concat(": ", tool, " not found") })));
    if (td == "") {
        None;
    } else {
        let lp = concat(td, "/skips.log");
        let old = (if al_truthy(&(xat_stat_exists(lp))) { read_file(lp) } else { "" });
        write_file(lp, concat(old, tool, "|", label, "\n"));
    }
    None
}

/// Read the accumulated `skips.log` entries from a phase's temp directory.
// !caps: !fs
pub fn xat_read_skips(td: Val) -> Val {
    let lp = concat(td, "/skips.log");
    if al_truthy(&(xat_stat_exists(lp))) {
        read_file(lp)
    } else {
        ""
    }
}

/// Count newline-delimited entries in a string (used to tally logged skips).
pub fn xat_count_lines_loop(s: Val, idx: Val, n: Val, acc: Val) -> Val {
    if (idx >= n) {
        acc
    } else {
        xat_count_lines_loop(s, al_wrap((idx + 1)), n, (if (al_at(s, idx) == 10) { al_wrap((acc + 1)) } else { acc }))
    }
}

/// Locate an executable `lean` binary in safe user install directories or PATH for `--verify` checks.
// !caps: !exec
pub fn xat_lean_path() -> Val {
    let sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf '%s' \"$c\"; exit 0; fi; done ;; esac ;; esac; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; fi ;; esac";
    let ex = sys_exec(vec!["/bin/sh", "-c", sh_cmd], "");
    xat_trim(head(tail(ex)))
}

/// Returns t (after printing/logging a [SKIP]) when lean is missing, nil when present.
// !caps: (!io !fs !exec)
pub fn xat_lean_skip(label: Val, ref_path: Val) -> Val {
    if al_truthy(&(xat_has_lean_p())) {
        None
    } else {
        xat_skip("lean", label, ref_path);
        true
    }
}

/// Print the resolved path or `MISSING` status for one optional host dependency.
// !caps: (!io !fs-ro !exec)
pub fn xat_preflight_line(name: Val) -> Val {
    let p = xat_which(name);
    print(concat("  ", name, ": ", (if (p == "") { "MISSING (dependent checks will [SKIP])" } else { p })))
}

/// Iterate over the optional host toolchain list and print each preflight line.
// !caps: (!io !fs-ro !exec)
pub fn xat_preflight_loop(names: Val) -> Val {
    if names.is_none() {
        None
    } else {
        xat_preflight_line(head(names));
        xat_preflight_loop(tail(names))
    }
}

/// Run the startup dependency preflight banner reporting which optional host tools are present.
// !caps: (!io !fs-ro !exec)
pub fn xat_preflight() -> Val {
    print("--- dependency preflight (kernel-only core; these tools are optional) ---");
    xat_preflight_loop(vec!["as", "ld", "objdump", "ldd", "python3", "node", "gcc"]);
    {
        let lp = xat_lean_path();
        print(concat("  lean: ", (if (lp == "") { "MISSING (dependent checks will [SKIP])" } else { lp })));
    }
    print("--- end preflight ---")
}

/// Execute a subprocess and return `(t stdout stderr)` on rc=0 or `(nil diagnostic stdout)` on failure.
// !caps: !exec
pub fn xat_exec_check(argv: Val, stdin_str: Val, label: Val) -> Val {
    let res = sys_exec(argv, stdin_str);
    let rc = head(res);
    let out = head(tail(res));
    let err = nth(2, res);
    if (rc == 0) {
        (true, out, err)
    } else {
        (None, concat(label, " exited rc=", rc.to_string(), " stdout=", xat_trunc(out, 200), " stderr=", xat_trunc(err, 200)), out)
    }
}

/// Assert via `ldd` (or `[SKIP]` if absent) that an emitted ELF binary is fully static with zero libc links.
// !caps: (!io !fs !exec)
pub fn xat_check_ldd_static(bin: Val, label: Val) -> Val {
    let ldd = xat_which("ldd");
    if (ldd == "") {
        xat_skip("ldd", concat(label, " ldd static check"), bin)
    } else {
        let res = sys_exec(vec![ldd, bin], "");
        let comb = string_downcase(concat(head(tail(res)), nth(2, res)));
        if al_truthy(&(xat_contains(comb, "not a dynamic executable"))) {
            None
        } else {
            concat(label, " ldd not static: ", xat_trunc(comb, 200))
        }
    }
}

/// objdump output sanity: a present-but-silent/garbage objdump is a FAILURE, never a pass.
/// Instruction lines look like "  401000:\t48 89 e5 \tmov ..."; require >= xat-min-objdump-insns of them.
/// Minimum disassembled instruction lines required to reject silent or broken `objdump` stubs.
pub fn xat_min_objdump_insns() -> Val {
    4
}

/// Count `objdump` instruction lines (marked by `:\t`) to confirm real disassembly occurred.
pub fn xat_count_insn_lines_loop(s: Val, pos: Val, acc: Val) -> Val {
    let i = string_find(s, ":\t", pos);
    if (i < 0) {
        acc
    } else {
        xat_count_insn_lines_loop(s, al_wrap((i + 2)), al_wrap((acc + 1)))
    }
}

/// "" when the disassembly looks sane, else the failure reason.
pub fn xat_objdump_verdict(out: Val, label: Val) -> Val {
    if al_truthy(&(xat_contains(out, "(bad)"))) {
        concat(label, " objdump found (bad) opcode")
    } else if (xat_count_insn_lines_loop(out, 0, 0) < xat_min_objdump_insns()) {
        concat(label, " objdump produced no usable disassembly (", (xat_count_insn_lines_loop(out, 0, 0)).to_string(), " instruction lines, expected >= ", xat_min_objdump_insns().to_string(), "); tool present but unusable")
    } else {
        ""
    }
}

/// Phase 0 self-check of the verdict logic (stands in for a silent/garbage stub objdump).
pub fn xat_objdump_selfcheck() -> Val {
    let good = concat("x:\n  401000:\t48 89 e5\tmov %rsp,%rbp\n  401003:\t90\tnop\n  401004:\t90\tnop\n  401005:\tc3\tret\n");
    if (xat_objdump_verdict("", "stub") == "") {
        "objdump verdict accepted EMPTY output"
    } else if (xat_objdump_verdict("Disassembly of section .text:\n", "stub") == "") {
        "objdump verdict accepted header-only output"
    } else if (xat_objdump_verdict(concat(good, "  401006:\t(bad)\n"), "stub") == "") {
        "objdump verdict accepted (bad) opcode"
    } else if (!(xat_objdump_verdict(good, "stub") == "")) {
        "objdump verdict rejected plausible disassembly"
    } else {
        None
    }
}

/// Honest PASS-line text: "objdump=0 bad" only when objdump actually ran.
// !caps: (!fs-ro !exec)
pub fn xat_objdump_note() -> Val {
    if (xat_which("objdump") == "") {
        "objdump=SKIPPED"
    } else {
        "objdump=0 bad"
    }
}

/// Disassemble a GAS-built binary with `objdump -d` and verify zero `(bad)` opcodes (or `[SKIP]` if missing).
// !caps: (!io !fs !exec)
pub fn xat_check_objdump_gas(bin: Val, label: Val) -> Val {
    let od = xat_which("objdump");
    if (od == "") {
        xat_skip("objdump", concat(label, " objdump -d"), bin)
    } else {
        let (ok, out, err) = xat_exec_check(vec![od, "-d", bin], "", concat(label, " objdump -d"));
        let v = xat_objdump_verdict(out, concat(label, " -d"));
        if ok.is_none() {
            out
        } else if (v == "") {
            None
        } else {
            v
        }
    }
}

/// Disassemble a direct-emitted ELF binary via `objdump` if installed, else log `[SKIP]`.
// !caps: (!io !fs !exec)
pub fn xat_check_objdump_elf(bin: Val, label: Val) -> Val {
    let od = xat_which("objdump");
    if (od == "") {
        xat_skip("objdump", concat(label, " objdump ELF disassembly"), bin)
    } else {
        xat_check_objdump_elf_run(od, bin, label)
    }
}

/// Read `p_filesz` from the ELF header and disassemble its `.text` slice as raw x86-64 Intel code.
// !caps: (!fs-ro !exec)
pub fn xat_check_objdump_elf_run(od: Val, bin: Val, label: Val) -> Val {
    let raw = read_file(bin);
    let n = raw.len();
    if (n < 176) {
        concat(label, " ELF too small: ", n.to_string())
    } else {
        let p_filesz = bytes_u64_at(raw, 96);
        let stop_arg = concat("--stop-address=", p_filesz.to_string());
        let (ok, out, err) = xat_exec_check(vec![
    od,
    "-D",
    "-b",
    "binary",
    "-m",
    "i386:x86-64",
    "-M",
    "intel",
    "--start-address=176",
    stop_arg,
    bin
], "", concat(label, " objdump binary"));
        let v = xat_objdump_verdict(out, label);
        if ok.is_none() {
            out
        } else if (v == "") {
            None
        } else {
            v
        }
    }
}

/// Invoke the native Alien compiler to compile a `.aln` source file into a standalone ELF64 binary.
// !caps: !exec
pub fn xat_compile_elf(comp: Val, entry: Val, src_path: Val, out_bin: Val, label: Val) -> Val {
    let (ok, out, err) = xat_exec_check(vec![comp, "--call", entry, "--aln-file-arg", src_path, "--out-elf", out_bin], "", label);
    if al_truthy(&(ok)) {
        None
    } else {
        out
    }
}

/// Verify every byte of a daemon socket path is >= 0x20 so control characters cannot corrupt shell or RPC framing.
pub fn xat_dm_path_safe_loop(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else if (al_at(s, i) < 32) {
        None
    } else {
        xat_dm_path_safe_loop(s, al_wrap((i + 1)), n)
    }
}

/// Check that a socket path is a non-empty string free of ASCII control bytes before launching a compiler daemon.
pub fn xat_dm_path_safe_p(s: Val) -> Val {
    if stringp(s) {
        (if (s.len() > 0) { xat_dm_path_safe_loop(s, 0, s.len()) } else { None })
    } else {
        None
    }
}

/// Escape `"` and `\` bytes in a string in linear slices for S-expression daemon RPC requests.
pub fn xat_dm_escape_loop(s: Val, i: Val, n: Val, seg: Val, acc: Val) -> Val {
    if (i >= n) {
        let acc2 = if (i > seg) {
            cons((&s[seg..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
        } else {
            acc
        };
        bytes_concat(reverse(acc2))
    } else {
        let c = al_at(s, i);
        if ((c == 34) || (c == 92)) {
            let acc2 = if (i > seg) {
                cons((&s[seg..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            };
            xat_dm_escape_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons((if (c == 34) { "\\\"" } else { "\\\\" }), acc2))
        } else {
            xat_dm_escape_loop(s, al_wrap((i + 1)), n, seg, acc)
        }
    }
}

/// Escape quotes and backslashes in a path or argument for transmission over the compiler daemon line protocol.
pub fn xat_dm_escape(s: Val) -> Val {
    xat_dm_escape_loop(s, 0, s.len(), 0, None)
}

/// Resolve a potentially relative path against the daemon's recorded working directory `cwd`.
pub fn xat_dm_abs(p: Val, cwd: Val) -> Val {
    if ((p.len() > 0) && (al_at(p, 0) == 47)) {
        p
    } else {
        xat_path_join(cwd, p)
    }
}

/// Send one bounded RPC request over a Unix domain socket and read back a single response line within `timeout-ms`.
// !caps: !net
pub fn xat_dm_rpc(sock: Val, req: Val, timeout_ms: Val) -> Val {
    let fd = unix_connect(sock);
    if fd.is_none() {
        None
    } else {
        let wok = unix_write_bounded(fd, req, 5000);
        let line = (if al_truthy(&(wok)) { unix_read_line_bounded(fd, 65535, timeout_ms) } else { None });
        let _cl = unix_close(fd);
        line
    }
}

/// Gracefully terminate a compiler daemon process (`SIGTERM`, wait up to 500ms, then `SIGKILL`) and unlink its socket and PID files.
// !caps: (!fs !exec)
pub fn xat_dm_kill_pid(pid: Val, sock: Val, pidf: Val) -> Val {
    if (stringp(pid) && (pid.len() > 0)) {
        sys_exec(
            vec![
                "/bin/sh",
                "-c",
                "kill -TERM \"$1\" 2>/dev/null || true; i=0; while kill -0 \"$1\" 2>/dev/null && [ \"$i\" -lt 25 ]; do sleep 0.02; i=$((i+1)); done; kill -0 \"$1\" 2>/dev/null && kill -KILL \"$1\" 2>/dev/null || true",
                "_",
                pid
            ],
            ""
        );
    }
    if (stringp(sock) && (sock.len() > 0) && al_truthy(&(xat_stat_exists(sock)))) {
        sys_unlink(sock);
    }
    if (stringp(pidf) && (pidf.len() > 0) && al_truthy(&(xat_stat_exists(pidf)))) {
        sys_unlink(pidf);
    }
    None
}

/// Spawn a persistent `xa-unix-daemon-serve-air` compiler daemon in `td`, wait for its Unix socket, verify `(ping)` -> `PONG`, and return its handle vector.
// !caps: (!fs !net !exec)
pub fn xat_dm_start(comp: Val, td: Val, tag: Val) -> Val {
    let sock = xat_path_join(td, concat("dm_", tag, ".sock"));
    let pidf = xat_path_join(td, concat("dm_", tag, ".pid"));
    if ((sock.len() > 100) || (!al_truthy(&(xat_dm_path_safe_p(sock))))) {
        None
    } else {
        let sh_cmd = "set -eu; c=$(readlink -f -- \"$1\" 2>/dev/null || printf '%s' \"$1\"); fp=$(stat -Lc '%d:%i:%s:%Y' -- \"$c\" 2>/dev/null); cwd=$(pwd -P); \"$c\" --call xa-unix-daemon-serve-air --arg \"$2\" </dev/null >/dev/null 2>&1 & pid=$!; printf '%s\\n' \"$pid\" > \"$3\"; i=0; while [ ! -S \"$2\" ] && [ \"$i\" -lt 200 ]; do kill -0 \"$pid\" 2>/dev/null || { rm -f -- \"$3\"; exit 1; }; sleep 0.01; i=$((i+1)); done; if [ ! -S \"$2\" ]; then kill -TERM \"$pid\" 2>/dev/null || true; sleep 0.05; kill -KILL \"$pid\" 2>/dev/null || true; rm -f -- \"$2\" \"$3\"; exit 1; fi; printf '%s\\n%s\\n%s\\n' \"$pid\" \"$fp\" \"$cwd\"";
        let ex = sys_exec(vec!["/bin/sh", "-c", sh_cmd, "_", comp, sock, pidf], "");
        if (!(head(ex) == 0)) {
            None
        } else {
            let lines = xat_split_lines_loop(head(tail(ex)), 0, head(tail(ex)).len(), None);
            let pid = (if pairp(lines) { xat_trim(nth(0, lines)) } else { "" });
            let fp = (if (pairp(lines) && pairp(tail(lines))) { xat_trim(nth(1, lines)) } else { "" });
            let cwd = if (pairp(lines) && pairp(tail(lines)) && pairp(tail(tail(lines)))) {
                xat_trim(nth(2, lines))
            } else {
                ""
            };
            if ((pid == "") || (fp == "") || (cwd == "")) {
                xat_dm_kill_pid(pid, sock, pidf);
                None
            } else {
                let pong = xat_dm_rpc(sock, "(ping)\n", 5000);
                if (stringp(pong) && (xat_trim(pong) == "PONG")) {
                    vec![sock, pid, fp, cwd, pidf]
                } else {
                    xat_dm_kill_pid(pid, sock, pidf);
                    None
                }
            }
        }
    }
}

/// Shut down a compiler daemon cleanly via `(quit)` and remove its socket/PID files, falling back to `xat-dm-kill-pid` on failure.
// !caps: (!fs !net !exec)
pub fn xat_dm_stop(dm: Val) -> Val {
    if dm.is_none() {
        None
    } else {
        let sock = al_at(dm, 0);
        let pid = al_at(dm, 1);
        let pidf = al_at(dm, 4);
        let bye = xat_dm_rpc(sock, "(quit)\n", 2000);
        if (stringp(bye) && (xat_trim(bye) == "BYE")) {
            if al_truthy(&(xat_stat_exists(sock))) {
                sys_unlink(sock);
            }
            if al_truthy(&(xat_stat_exists(pidf))) {
                sys_unlink(pidf);
            }
            None
        } else {
            xat_dm_kill_pid(pid, sock, pidf)
        }
    }
}

/// Sweep and kill any orphaned compiler daemon PIDs recorded in `dm_*.pid` files under `td` during suite teardown.
// !caps: !exec
pub fn xat_dm_kill_leftovers(td: Val) -> Val {
    sys_exec(
        vec![
            "/bin/sh",
            "-c",
            "pids=''; for f in \"$1\"/dm_*.pid \"$1\"/c_*/dm_*.pid; do [ -f \"$f\" ] || continue; p=$(cat -- \"$f\" 2>/dev/null || true); case \"$p\" in ''|*[!0-9]*) ;; *) kill -TERM \"$p\" 2>/dev/null || true; pids=\"$pids $p\" ;; esac; rm -f -- \"$f\"; done; if [ -n \"$pids\" ]; then i=0; while [ \"$i\" -lt 25 ]; do alive=0; for p in $pids; do kill -0 \"$p\" 2>/dev/null && alive=1; done; [ \"$alive\" = 0 ] && break; sleep 0.02; i=$((i+1)); done; for p in $pids; do kill -0 \"$p\" 2>/dev/null && kill -KILL \"$p\" 2>/dev/null || true; done; fi",
            "_",
            td
        ],
        ""
    );
    None
}

/// Invoke a standalone cold compiler subprocess (`-O1` packed or `-O2`) to compile `lp` to ELF `bp`, returning `(values ok combined-output)`.
// !caps: !exec
pub fn xat_dm_cold_compile(comp: Val, lp: Val, bp: Val, o2: Val) -> Val {
    let entry = (if al_truthy(&(o2)) { "xa-compile-air-m4b-elf-o2" } else { "xa-compile-air-m4b-elf-packed" });
    let r = sys_exec(vec![comp, "--call", entry, "--aln-file-arg", lp, "--out-elf", bp], "");
    ((head(r) == 0), concat(head(tail(r)), nth(2, r)))
}

/// Compile via warm daemon if live; returns (values ok msg dm-still-healthy).
/// On transport failure / 60s timeout, immediately stops the wedged daemon and returns dm-healthy=nil
/// so callers drop it and avoid cascading 60s stalls.
// !caps: (!fs !net !exec)
pub fn xat_dm_compile_ex(dm: Val, comp: Val, lp: Val, bp: Val, o2: Val) -> Val {
    if dm.is_none() {
        let (ok, msg) = xat_dm_cold_compile(comp, lp, bp, o2);
        (ok, msg, None)
    } else {
        let sock = al_at(dm, 0);
        let fp = al_at(dm, 2);
        let cwd = al_at(dm, 3);
        let alp = xat_dm_abs(lp, cwd);
        let abp = xat_dm_abs(bp, cwd);
        if (!(al_truthy(&(xat_dm_path_safe_p(alp))) &&
            al_truthy(&(xat_dm_path_safe_p(abp))) &&
            al_truthy(&(xat_dm_path_safe_p(cwd))))) {
            let (ok, msg) = xat_dm_cold_compile(comp, lp, bp, o2);
            (ok, msg, true)
        } else {
            let req = concat("(compile-v2 \"", xat_dm_escape(alp), "\" \"", xat_dm_escape(abp), "\" nil t t ", (if al_truthy(&(o2)) { "t" } else { "nil" }), " nil nil nil nil \"", fp, "\" \"", xat_dm_escape(cwd), "\")\n");
            let reply = xat_dm_rpc(sock, req, 60000);
            if (stringp(reply) && al_truthy(&(xat_startswith(reply, "OK ")))) {
                (true, (&reply[3..reply.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), true)
            } else if (stringp(reply) && al_truthy(&(xat_startswith(reply, "ERR ")))) {
                (None, (&reply[4..reply.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), true)
            } else {
                xat_dm_stop(dm);
                let (ok, msg) = xat_dm_cold_compile(comp, lp, bp, o2);
                (ok, msg, None)
            }
        }
    }
}

/// Compile `lp` to ELF `bp` through the daemon when available (falling back to cold compile) and return `(values ok message)`.
// !caps: (!fs !net !exec)
pub fn xat_dm_compile(dm: Val, comp: Val, lp: Val, bp: Val, o2: Val) -> Val {
    let (ok, msg, _h) = xat_dm_compile_ex(dm, comp, lp, bp, o2);
    (ok, msg)
}

/// Compile `lp` to ELF `bp` and return `nil` on success or a labeled truncated error string on failure.
// !caps: (!fs !net !exec)
pub fn xat_dm_compile_elf(dm: Val, comp: Val, lp: Val, bp: Val, o2: Val, label: Val) -> Val {
    let (ok, out) = xat_dm_compile(dm, comp, lp, bp, o2);
    if al_truthy(&(ok)) {
        None
    } else {
        concat(label, " failed: ", xat_trunc(out, 240))
    }
}

/// Assert that compiling `lp` fails with all expected error substrings, re-verifying against a cold compile if daemon error formatting stripped a prefix.
// !caps: (!fs !net !exec)
pub fn xat_dm_expect_fail_tokens(dm: Val, comp: Val, lp: Val, bp: Val, o2: Val, toks: Val, label: Val) -> Val {
    let (ok, comb, _h) = xat_dm_compile_ex(dm, comp, lp, bp, o2);
    if al_truthy(&(ok)) {
        concat(label, " expected non-zero rc, got 0 (out=", xat_trunc(comb, 180), ")")
    } else {
        let miss = xat_check_all_tokens(comb, toks);
        if miss.is_none() {
            None
        } else if dm.is_none() {
            concat(label, " ", miss, " in: ", xat_trunc(comb, 200))
        } else {
            let (ok2, comb2) = xat_dm_cold_compile(comp, lp, bp, o2);
            if al_truthy(&(ok2)) {
                concat(label, " expected non-zero rc, got 0 (out=", xat_trunc(comb2, 180), ")")
            } else {
                let miss2 = xat_check_all_tokens(comb2, toks);
                if miss2.is_none() {
                    None
                } else {
                    concat(label, " ", miss2, " in: ", xat_trunc(comb2, 200))
                }
            }
        }
    }
}

/// Unlink a non-empty file path only if it currently exists on disk.
// !caps: !fs
pub fn xat_safe_unlink(path: Val) -> Val {
    if (stringp(path) && (path.len() > 0) && al_truthy(&(xat_stat_exists(path)))) {
        sys_unlink(path)
    } else {
        None
    }
}

/// Check whether both optional GNU `as` and `ld` tools are installed for GAS-backend parity checks.
// !caps: (!fs-ro !exec)
pub fn xat_gas_available() -> Val {
    ((!(xat_which("as") == "")) && (!(xat_which("ld") == "")))
}

/// Cross-check compiled output against the reference `alien-eval` interpreter when present.
// !caps: (!fs-ro !exec)
pub fn xat_oracle_check(eval_bin: Val, src_path: Val, fn_: Val, args_str: Val, got: Val, label: Val) -> Val {
    if ((eval_bin == "") || xat_stat_exists(eval_bin).is_none()) {
        None
    } else {
        let argv = if (args_str == "") {
            vec![eval_bin, "--eval-file", src_path, "--call", fn_]
        } else {
            vec![eval_bin, "--eval-file", src_path, "--call", fn_, "--args", args_str]
        };
        let res = sys_exec(argv, "");
        let rc = head(res);
        let out = xat_rstrip_nl(head(tail(res)));
        let err = nth(2, res);
        if (!(rc == 0)) {
            concat(label, " eval-oracle rc=", rc.to_string(), " err=", xat_trunc(err, 200))
        } else if (out == got) {
            None
        } else {
            concat(label, " eval-oracle mismatch got=", xat_trunc(got, 160), " oracle=", xat_trunc(out, 160))
        }
    }
}

/// Return the first non-nil error string from a list of check outcomes, or nil if all passed.
pub fn xat_first_err(errs: Val) -> Val {
    if errs.is_none() {
        None
    } else if head(errs).is_none() {
        xat_first_err(tail(errs))
    } else {
        head(errs)
    }
}

/// Return the canonical compiler module concatenation order for assembling `src/xa_compiler_all.aln`.
pub fn xat_compiler_modules() -> Val {
    vec![
        "xa_ir_asm",
        "xa_ir_asm_enc",
        "xa_obj_elf",
        "xa_obj_macho",
        "xa_obj_coff",
        "xa_obj_wasm",
        "xa_stdlib",
        "xa_stdlib_embed",
        "xa_air",
        "xa_air_fmt",
        "xa_air_verify",
        "xa_air_verify_term",
        "xa_air_selftest",
        "xa_air_lower",
        "xa_air_lower_plan",
        "xa_air_lower_expr",
        "xa_air_lower_mod",
        "xa_air_lower_dual",
        "xa_air_lower_h2l",
        "xa_air_lower_h2l_ops",
        "xa_air_lower_h2l_flow",
        "xa_air_lower_tvec",
        "xa_ffi_abi",
        "xa_air_rt",
        "xa_air_rt_expand",
        "xa_air_rt_core",
        "xa_air_rt_core_str",
        "xa_air_rt_link",
        "xa_air_rt_link_b",
        "xa_air_rt_pal",
        "xa_air_rt_pal_ffi",
        "xa_air_rt_pal_lib",
        "xa_air_rt_pal_win",
        "xa_air_rt_w1_num",
        "xa_air_rt_w1_num_big",
        "xa_air_rt_w1_data",
        "xa_air_rt_w1_data_hamt_a",
        "xa_air_rt_w1_data_hamt_b",
        "xa_air_rt_w1_data_str",
        "xa_air_rt_w1_data_pvec",
        "xa_air_rt_w1_data_bytes",
        "xa_air_rt_w1_data_poly",
        "xa_air_rt_w1_data_aead",
        "xa_air_rt_w1_data_blake2b",
        "xa_air_rt_w1_data_sha1",
        "xa_air_rt_w1_data_hmac",
        "xa_air_rt_w1_data_modexp",
        "xa_air_rt_w1_data_siv",
        "xa_air_rt_w1_sys",
        "xa_air_rt_w1_sys_gc",
        "xa_air_rt_w1_sys_gc_b",
        "xa_air_rt_w1_sys_io",
        "xa_air_rt_w1_fd",
        "xa_air_rt_w1_r5",
        "xa_air_rt_w1_uring",
        "xa_air_rt_w2_sb",
        "xa_air_rt_w2_sb_iso",
        "xa_air_rt_w2_par",
        "xa_air_rt_w2_par_lock",
        "xa_air_rt_w2_par_pool",
        "xa_air_rt_w2_par_tcp",
        "xa_air_rt_x64_tmpl",
        "xa_air_rt_x64_tmpl_core",
        "xa_air_rt_x64_tmpl_num",
        "xa_air_rt_x64_tmpl_data",
        "xa_air_rt_x64_tmpl_sys",
        "xa_air_rt_x64_tmpl_sb",
        "xa_air_rt_x64_tmpl_par",
        "xa_air_rt_x64_tmpl_pal",
        "xa_air_opt",
        "xa_air_opt_b",
        "xa_air_opt_airh",
        "xa_air_opt_sroa",
        "xa_air_opt_ipa",
        "xa_air_opt_ipa_ret",
        "xa_air_opt_airl_a",
        "xa_air_opt_airl_a2",
        "xa_air_opt_licm",
        "xa_air_opt_loop",
        "xa_air_opt_loop_vec",
        "xa_air_opt_loop_vec_u8",
        "xa_air_opt_loop_slp",
        "xa_air_opt_loop_bw",
        "xa_air_opt_kb",
        "xa_air_opt_airl_c",
        "xa_air_opt_airl_b",
        "xa_air_opt_pwf",
        "xa_air_opt_selftest",
        "xa_air_ra",
        "xa_air_ra_live",
        "xa_air_ra_alloc",
        "xa_air_ra_emit",
        "xa_be_x64",
        "xa_be_x64_isel_a",
        "xa_be_x64_isel_a2",
        "xa_be_x64_isel_b",
        "xa_be_x64_isel_c",
        "xa_be_x64_term",
        "xa_be_x64_peep",
        "xa_be_x64_peep_b",
        "xa_be_x64_opts_a",
        "xa_be_x64_opts_a2",
        "xa_be_x64_opts_b",
        "xa_be_x64_api",
        "xa_be_x64_api_b",
        "xa_be_x64_selftest_a",
        "xa_be_x64_selftest_b",
        "xa_be_x64_leaf",
        "xa_be_leaf_iv",
        "xa_be_leaf_rw",
        "xa_be_leaf_rw2",
        "xa_be_leaf_rw3",
        "xa_be_leaf_unify",
        "xa_be_leaf_splice",
        "xa_be_leaf_fixtures",
        "xa_be_leaf_tests",
        "xa_be_leaf_frame",
        "xa_be_leaf_mir",
        "xa_be_leaf_a64",
        "xa_be_leaf_unwind",
        "xa_be_leaf_meta",
        "xa_be_leaf_tests_b",
        "xa_be_leaf_tests_c",
        "xa_be_x64_media_leaf",
        "xa_be_x64_r5_leaf",
        "xa_be_a64",
        "xa_be_a64_asm_a",
        "xa_be_a64_asm_b",
        "xa_be_a64_elf",
        "xa_be_a64_abi",
        "xa_be_a64_isel_a",
        "xa_be_a64_isel_b",
        "xa_be_a64_term",
        "xa_be_a64_api_a",
        "xa_be_a64_api_b",
        "xa_be_a64_peep",
        "xa_be_a64_prog_a",
        "xa_be_a64_prog_b",
        "xa_be_a64_media_leaf",
        "xa_be_a64_r5_leaf",
        "xa_be_a64_selftest_a",
        "xa_be_a64_selftest_b",
        "xa_be_wasm",
        "xa_be_wasm_isel",
        "xa_be_wasm_isel_b",
        "xa_be_wasm_vec",
        "xa_be_wasm_vec_b",
        "xa_be_wasm_diet",
        "xa_be_wasm_cfg",
        "xa_be_wasm_media_leaf",
        "xa_be_wasm_r5_leaf",
        "xa_comp_mac",
        "xa_comp_mac_struct",
        "xa_comp_newtype",
        "xa_comp_mac_match",
        "xa_comp_mpat",
        "xa_comp_mac_expand",
        "xa_comp_mac_expand_b",
        "xa_comp_mac_hygiene",
        "xa_comp_mac_module",
        "xa_comp_traits",
        "xa_comp_traits_mono",
        "xa_comp_traits_prepass",
        "xa_comp_traits_mp",
        "xa_comp_traits_at",
        "xa_comp_traits_xu",
        "xa_comp_tref",
        "xa_comp_trdyn",
        "xa_comp_types",
        "xa_comp_types_unify",
        "xa_comp_types_join",
        "xa_comp_types_bipoly",
        "xa_comp_types_apply",
        "xa_comp_types_chk",
        "xa_comp_types_strict",
        "xa_comp_nt_erase",
        "xa_comp_o2",
        "xa_comp_o2_rewrite",
        "xa_comp_o2_fbip",
        "xa_air_opt_r2",
        "xa_air_opt_r3",
        "xa_air_opt_r4",
        "xa_air_opt_lsr",
        "xa_air_opt_r5",
        "xa_air_opt_r6",
        "xa_air_opt_r7",
        "xa_air_opt_r8",
        "xa_comp_o2_noalloc",
        "xa_comp_caps",
        "xa_comp_caps_check",
        "xa_comp_borrow",
        "xa_comp_effclaim",
        "xa_comp_sym",
        "xa_comp_vecn",
        "xa_comp_vecn_lin",
        "xa_comp_vecn_unify",
        "xa_comp_refine",
        "xa_comp_refine_ctr",
        "xa_comp_rec",
        "xa_comp_rec_ty",
        "xa_comp_mty",
        "xa_comp_mod",
        "xa_comp_mod_b",
        "xa_comp_mod_xao",
        "xa_comp_mod_iface",
        "xa_comp_mod_macro",
        "xa_comp_mod_mprelude",
        "xa_comp_mod_mir",
        "xa_comp_mod_tramp",
        "xa_comp_mod_m4b",
        "xa_comp_mod_m4b_b",
        "xa_comp_mod_obj",
        "xa_comp_mod_freestanding",
        "xa_comp_modscope",
        "xa_comp_word",
        "xa_comp_aead_x64",
        "xa_comp_aead_simd_x64",
        "xa_comp_aead_a64",
        "xa_dwarf_cfi",
        "xa_dwarf",
        "xa_dwarf_obj",
        "xa_dwarf_stmt",
        "xa_dwarf_a64",
        "xa_dwarf_loc",
        "xa_acr_driver",
        "xa_acr_x64_switch",
        "xa_acr_a64_switch",
        "xa_acr_links",
        "xa_acr_runtime",
        "xa_acr_runtime_core",
        "xa_acr_runtime_sched",
        "xa_acr_dirty_io",
        "xa_acr_dirty_io_pool",
        "xa_acr_reactor",
        "xa_acr_reactor_uring",
        "xa_acr_reactor_core",
        "xa_acr_reactor_net",
        "xa_acr_reactor_node",
        "xa_acr_reactor_tcp",
        "xa_acr_uring_pbuf",
        "xa_acr_par",
        "xa_acr_pass",
        "xa_acr_compile",
        "xa_acr_compile_a64"
    ]
}

/// Concatenate all compiler module `.aln` sources in order to verify parity with `xa_compiler_all.aln`.
// !caps: !fs-ro
pub fn xat_read_mods_loop(dir: Val, mods: Val, acc: Val) -> Val {
    if mods.is_none() {
        let joined = string_join(reverse(acc), "\n");
        let n = joined.len();
        if ((n > 0) && (al_at(joined, al_wrap((n - 1))) == 10)) {
            joined
        } else {
            concat(joined, "\n")
        }
    } else {
        let p = xat_path_join(dir, concat(head(mods), ".aln"));
        xat_read_mods_loop(dir, tail(mods), cons(read_file(p), acc))
    }
}

/// Names the compiler source may call that tools/bootstrap/stage0_vm.c MUST provide: the cold Stage-0 VM evaluates
/// the compiler source, so a name missing from the VM only fails ~minutes into `make bootstrap`.
/// build/alien-runner (stage0-map-vs-vm) checks every name in this list is a key of the VM primitives table.
pub fn xat_stage0_vm_names() -> Val {
    vec![
        "cons",
        "car",
        "cdr",
        "cadr",
        "cddr",
        "caar",
        "cdar",
        "list",
        "null",
        "not",
        "pairp",
        "symbolp",
        "stringp",
        "numberp",
        "functionp",
        "eq",
        "equal",
        "append",
        "reverse",
        "length",
        "nth",
        "elt",
        "assoc",
        "member",
        "+",
        "-",
        "*",
        "/",
        "mod",
        "<",
        ">",
        "<=",
        ">=",
        "=",
        "string-length",
        "string-ref",
        "substring",
        "string-append",
        "string-downcase",
        "char-code",
        "string-to-symbol",
        "symbol-to-string",
        "string-to-number",
        "number-to-string",
        "funcall",
        "apply",
        "read-file",
        "write-file",
        "read-line",
        "cli-args",
        "format-sexp",
        "format-program",
        "print",
        "print-err",
        "error",
        "vec",
        "vec-ref",
        "vec-set",
        "vec-len",
        "vecp",
        "make-map",
        "map-get",
        "map-put",
        "map-has",
        "map-del",
        "map-len",
        "map-keys",
        "map-merge",
        "map-fold",
        "mapp",
        "fx+",
        "fx-",
        "fx*",
        "fx/",
        "fxmod",
        "fx<",
        "fx>",
        "fx<=",
        "fx>=",
        "fx=",
        "fxand",
        "fxor",
        "fxxor",
        "fxshl",
        "fxshr",
        "char-code-at",
        "string-eq-at",
        "string-find",
        "string-join",
        "bytes-byte",
        "bytes-u32",
        "bytes-u64",
        "bytes-concat",
        "len",
        "at",
        "put",
        "str",
        "sym",
        "int",
        "cat",
        "sub",
        "byte",
        "get",
        "has",
        "del",
        "map",
        "i64-vec-make",
        "i64-vec-from-list",
        "i64-vec-len",
        "i64-vec-ref",
        "i64-vec-set",
        "i64-vec-sum",
        "i64-vecp",
        "f64-vec-len",
        "f64-vec-ref",
        "f64-vec-add",
        "f64-vec-mul",
        "f64-vec-scale",
        "f64-vec-sum",
        "f64-vec-axpy",
        "f64-vec-set",
        "f64",
        "f64->int",
        "f64->str",
        "f64p",
        "f64+",
        "f64-",
        "f64*",
        "f64/",
        "f64sqrt",
        "f64<",
        "f64>",
        "f64=",
        "mmap-file",
        "xa-try",
        "xa-jit-sandbox",
        "xa-jit-sandbox-stats",
        "bytes-byte",
        "bytes-u32",
        "bytes-u64",
        "bytes-concat",
        "pmap",
        "pmap-vec",
        "pfold",
        "force",
        "futurep"
    ]
}

/// Natively provided, never evaluated by the Stage-0 VM (daemon / JIT / sockets / fs / binary XAO7); must NOT be in the VM list.
pub fn xat_stage0_native_only_names() -> Val {
    vec![
        "xa-jit-sandbox-isolated",
        "xa-write-elf-raw",
        "unix-listen",
        "unix-accept",
        "unix-connect",
        "unix-read-line",
        "unix-read-line-bounded",
        "unix-write",
        "unix-write-bounded",
        "unix-close",
        "sys-argv",
        "sys-stat",
        "sys-lstat",
        "sys-readlink",
        "sys-getcwd",
        "sys-rename",
        "sys-unlink",
        "sys-exec",
        "sys-random-bytes",
        "proc-spawn",
        "proc-write",
        "proc-read-line",
        "proc-wait",
        "append-file",
        "write-stdout"
    ]
}

/// Build the combined lookup set of Stage-0 VM primitives and native-only compiler builtins.
pub fn xat_stage0_builtins_map() -> Val {
    xat_map_put_list(xat_map_put_list(HashMap::new(), xat_stage0_vm_names()), xat_stage0_native_only_names())
}

/// Build the lookup set of special forms recognized by the Phase 0 static auditor.
pub fn xat_specials_map() -> Val {
    xat_map_put_list(HashMap::new(), vec![
        "quote",
        "quasiquote",
        "unquote",
        "unquote-splicing",
        "if",
        "let",
        "let*",
        "and",
        "or",
        "cond",
        "case",
        "lambda",
        "progn",
        "catch-return",
        "return-val",
        "values",
        "mv-let",
        "bind",
        "par-let",
        "future",
        "->>"
    ])
}

/// Match top-level function definition heads (`defun`, `defun-local`, `def`, `def-`).
pub fn xat_is_defun_head(hd: Val) -> Val {
    (
        al_eq(hd, sym("defun")) ||
        (al_eq(hd, sym("defun-local")) || (al_eq(hd, sym("def")) || al_eq(hd, sym("def-"))))
    )
}

/// Match the two definition heads a `(trait ...)` body may use for a default method. The private `def-` and
/// `defun-local` heads are not among them (`xa-tr-trait-def-head-p` in `src/xa_comp_traits.aln` is the
/// compiler's own answer), so a trait entry written with one is never audited here as a default method.
pub fn xat_is_trait_def_head(hd: Val) -> Val {
    (al_eq(hd, sym("defun")) || al_eq(hd, sym("def")))
}

/// Match `struct` / `defstruct` definition heads during arity collection.
pub fn xat_is_struct_head(hd: Val) -> Val {
    (al_eq(hd, sym("defstruct")) || al_eq(hd, sym("struct")))
}

/// Match top-level `type` alias declaration heads.
pub fn xat_is_type_head(hd: Val) -> Val {
    al_eq(hd, sym("type"))
}

/// Validate that a `!`-prefixed effect parameter has a non-empty suffix not colliding with builtin caps or unique bases.
pub fn xat_eff_param_valid_p(nm: Val) -> Val {
    if ((nm.len() <= 1) || (!(al_at(nm, 0) == 33))) {
        None
    } else {
        let suf = (&nm[1..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        (!((suf == "io") ||
            (suf == "fs") ||
            (suf == "fs-ro") ||
            (suf == "fs-rw") ||
            (suf == "net") ||
            (suf == "exec") ||
            (suf == "actors") ||
            (suf == "jit") ||
            (suf == "try") ||
            (suf == "dyn") ||
            (suf == "pure") ||
            (suf == "vec") ||
            (suf == "map") ||
            (suf == "i64-vec") ||
            (suf == "f64-vec") ||
            (suf == "f32-vec") ||
            (suf == "i32-vec") ||
            (suf == "u8-vec")))
    }
}

/// Validate that a generic header tail is a proper list of distinct non-reserved type (and optionally effect) parameters.
/// Validate a generic header's type-parameter list: plain names, `!eff` variables when enabled, and Wave-T9C
/// `(a Trait ...)` trait-constraint entries when `allow-con` is set (never on struct/data/type headers).
pub fn xat_tparams_valid_p(tps: Val, seen: Val, allow_eff: Val, allow_con: Val) -> Val {
    if tps.is_none() {
        true
    } else if (pairp(tps) && pairp(head(tps)) && al_truthy(&(allow_con))) {
        let ent = head(tps);
        if (xat_proper_list_p(ent).is_none() ||
            pairp(tail(ent)).is_none() ||
            xat_syms_nonempty_p(ent).is_none()) {
            None
        } else {
            let nm = string_downcase(head(ent).to_string());
            if ((nm == "t") || seen.contains_key(nm) || (al_at(nm, 0) == 33)) {
                None
            } else {
                xat_tparams_valid_p(tail(tps), map_put(seen, nm, true), allow_eff, allow_con)
            }
        }
    } else if (pairp(tps) && (!head(tps).is_none()) && symbolp(head(tps))) {
        let nm = string_downcase(head(tps).to_string());
        if ((nm == "t") || seen.contains_key(nm)) {
            None
        } else if ((nm.len() > 0) && (al_at(nm, 0) == 33)) {
            if (al_truthy(&(allow_eff)) && al_truthy(&(xat_eff_param_valid_p(nm)))) {
                xat_tparams_valid_p(tail(tps), map_put(seen, nm, true), allow_eff, allow_con)
            } else {
                None
            }
        } else {
            xat_tparams_valid_p(tail(tps), map_put(seen, nm, true), allow_eff, allow_con)
        }
    } else {
        None
    }
}

/// Check that every element of a list is a non-nil symbol (a trait-constraint entry carries only names).
pub fn xat_syms_nonempty_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (pairp(xs) && (!head(xs).is_none()) && symbolp(head(xs))) {
        xat_syms_nonempty_p(tail(xs))
    } else {
        None
    }
}

/// Extract the defined symbol from a plain `name` or generic `(name tp1 ...)` header, allowing `!eff` vars and
/// trait constraints when enabled.
pub fn xat_hdr_sym(hdr: Val, allow_eff: Val, allow_con: Val) -> Val {
    if ((!hdr.is_none()) && symbolp(hdr) && (!(string_downcase(hdr.to_string()) == "t"))) {
        hdr
    } else if (pairp(hdr) &&
        (!head(hdr).is_none()) &&
        symbolp(head(hdr)) &&
        (!(string_downcase(head(hdr).to_string()) == "t")) &&
        pairp(tail(hdr)) &&
        al_truthy(&(xat_tparams_valid_p(tail(hdr), HashMap::new(), allow_eff, allow_con)))) {
        head(hdr)
    } else {
        None
    }
}

/// Extract the defined symbol from a `def`/`defun` header, allowing valid `!`-prefixed effect parameters and
/// Wave-T9C `(a Trait ...)` constrained type parameters.
pub fn xat_def_hdr_sym(hdr: Val) -> Val {
    xat_hdr_sym(hdr, true, true)
}

/// Extract the defined symbol from a `type`/`struct`/`data`/`trait` header, allowing Wave-T9B `!e` effect parameters
/// (concrete capability and uniqueness sigils stay rejected by xat-eff-param-valid-p; constraints are def-only).
pub fn xat_type_hdr_sym(hdr: Val) -> Val {
    xat_hdr_sym(hdr, true, None)
}

/// Collect type-parameter names from a generic `(name tp1 ...)` header into a lookup map for struct-field disambiguation.
pub fn xat_hdr_tparams_map_loop(tps: Val, acc: Val) -> Val {
    if pairp(tps).is_none() {
        acc
    } else {
        xat_hdr_tparams_map_loop(tail(tps), (if ((!head(tps).is_none()) && symbolp(head(tps))) { map_put(acc, string_downcase(head(tps).to_string()), true) } else { (if (pairp(head(tps)) && (!head(head(tps)).is_none()) && symbolp(head(head(tps)))) { map_put(acc, string_downcase(head(head(tps)).to_string()), true) } else { acc }) }))
    }
}

/// Build a lookup map of generic type parameters declared on a struct header, or an empty map for plain headers.
pub fn xat_hdr_tparams_map(hdr: Val) -> Val {
    if pairp(hdr) {
        xat_hdr_tparams_map_loop(tail(hdr), HashMap::new())
    } else {
        HashMap::new()
    }
}

/// Recognize type annotations (builtins, generic params, declared aliases/structs, or compound forms) in struct field specs.
pub fn xat_is_type_spec(t0: Val, tpset: Val, tdecls: Val) -> Val {
    if pairp(t0) {
        true
    } else if symbolp(t0) {
        let s = string_downcase(t0.to_string());
        (
            (s == "i64") ||
            (
                (s == "int") ||
                (
                    (s == "integer") ||
                    (
                        (s == "fixnum") ||
                        (
                            (s == "num") ||
                            (
                                (s == "number") ||
                                (
                                    (s == "f64") ||
                                    (
                                        (s == "float") ||
                                        (
                                            (s == "str") ||
                                            (
                                                (s == "string") ||
                                                (
                                                    (s == "sym") ||
                                                    (
                                                        (s == "symbol") ||
                                                        (
                                                            (s == "bool") ||
                                                            (
                                                                (s == "boolean") ||
                                                                (
                                                                    (s == "any") ||
                                                                    (
                                                                        (s == "list") ||
                                                                        (
                                                                            (s == "pair") ||
                                                                            (
                                                                                (s == "vec") ||
                                                                                (
                                                                                    (s == "vector") ||
                                                                                    (
                                                                                        (s == "pvec") ||
                                                                                        (
                                                                                            (s == "!vec") ||
                                                                                            (
                                                                                                (s == "map") ||
                                                                                                (
                                                                                                    (s == "!map") ||
                                                                                                    (
                                                                                                        (s == "slice") ||
                                                                                                        (
                                                                                                            (s == "f64-vec") ||
                                                                                                            (
                                                                                                                (s == "i64-vec") ||
                                                                                                                (
                                                                                                                    (s == "f32-vec") ||
                                                                                                                    (
                                                                                                                        (s == "i32-vec") ||
                                                                                                                        (
                                                                                                                            (s == "u8-vec") ||
                                                                                                                            (
                                                                                                                                (s == "pid") ||
                                                                                                                                (
                                                                                                                                    (s == "bytes") ||
                                                                                                                                    (
                                                                                                                                        (s == "fn") ||
                                                                                                                                        (
                                                                                                                                            (s == "function") ||
                                                                                                                                            (
                                                                                                                                                (s == "?") ||
                                                                                                                                                (
                                                                                                                                                    (s == "tuple") ||
                                                                                                                                                    ((s == "future") || ((s == "values") || (tpset.contains_key(s) || tdecls.contains_key(s))))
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
    } else {
        None
    }
}

/// Normalize both parenthesized and flat `struct`/`defstruct` field declarations into a field list.
pub fn xat_struct_fields(f: Val, tpset: Val, tdecls: Val) -> Val {
    let r2 = tail(tail(f));
    if r2.is_none() {
        None
    } else if tail(r2).is_none() {
        let f0 = head(r2);
        if f0.is_none() {
            None
        } else if pairp(f0) {
            if (symbolp(head(f0)) &&
                pairp(tail(f0)) &&
                tail(tail(f0)).is_none() &&
                al_truthy(&(xat_is_type_spec(nth(1, f0), tpset, tdecls)))) {
                r2
            } else {
                f0
            }
        } else {
            r2
        }
    } else {
        r2
    }
}

/// Register generated `struct-field` (arity 1) and `struct-with-field` (arity 2) helpers in the arity table.
pub fn xat_add_struct_field_arities(nstr: Val, fields: Val, arities: Val, names: Val) -> Val {
    if fields.is_none() {
        (arities, names)
    } else {
        let sp = head(fields);
        let fsym = (if pairp(sp) { head(sp) } else { sp });
        if symbolp(fsym) {
            let fnm = string_downcase(fsym.to_string());
            let acc_nm = concat(nstr, "-", fnm);
            let upd_nm = concat(nstr, "-with-", fnm);
            let a1 = map_put(map_put(arities, acc_nm, 1), upd_nm, 2);
            xat_add_struct_field_arities(nstr, tail(fields), a1, cons(upd_nm, cons(acc_nm, names)))
        } else {
            xat_add_struct_field_arities(nstr, tail(fields), arities, names)
        }
    }
}

/// Recognize the `&rest` marker introducing a function's rest parameter (never a bound variable, never counted in arity).
pub fn xat_rest_marker_p(p: Val) -> Val {
    ((!p.is_none()) && (symbolp(p) && (string_downcase(p.to_string()) == "&rest")))
}

/// Count a parameter list's declared arity, skipping the `&rest` marker so `(a &rest (xs (list T)))` stays arity 2.
pub fn xat_params_arity(ps: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        acc
    } else {
        xat_params_arity(tail(ps), (if al_truthy(&(xat_rest_marker_p(head(ps)))) { acc } else { al_wrap((acc + 1)) }))
    }
}

/// Count only the fixed leading parameters, stopping at `&rest`, and report whether the list declares
/// a variadic tail, so `(a &rest (xs (list T)))` is 1 fixed parameter plus any number of rest arguments.
pub fn xat_params_fixed_arity(ps: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        (acc, None)
    } else if al_truthy(&(xat_rest_marker_p(head(ps)))) {
        (acc, true)
    } else {
        xat_params_fixed_arity(tail(ps), al_wrap((acc + 1)))
    }
}

/// Symbol-table key marking a collected function as variadic, kept out of the function namespace by
/// the embedded space (every auditable definition is a single `xa-` prefixed token).
pub fn xat_varfn_key(nm: Val) -> Val {
    concat("&rest ", nm)
}

/// Check a call's argument count against the collected arity table: a variadic `&rest` callee accepts
/// its fixed leading parameters plus any number of rest arguments, a fixed callee an exact match.
pub fn xat_arity_call_ok_p(nm: Val, got: Val, arities: Val) -> Val {
    let exp = arities.get(nm);
    if arities.contains_key(xat_varfn_key(nm)) {
        (got >= exp)
    } else {
        (got == exp)
    }
}

/// Extract the parameter symbol from either a bare parameter or typed `(name Type [pred])` form, or nil if invalid.
pub fn xat_param_sym(p: Val) -> Val {
    if ((!p.is_none()) && symbolp(p)) {
        p
    } else if (pairp(p) &&
        (!head(p).is_none()) &&
        symbolp(head(p)) &&
        pairp(tail(p)) &&
        (tail(tail(p)).is_none() || (pairp(tail(tail(p))) && tail(tail(tail(p))).is_none()))) {
        head(p)
    } else {
        None
    }
}

/// Extract the bound variable symbol from a bare `x` or typed `(x Type)` let/let* binding LHS, or nil if invalid.
pub fn xat_let_bind_sym(lhs: Val) -> Val {
    if ((!lhs.is_none()) && symbolp(lhs)) {
        lhs
    } else if (pairp(lhs) &&
        (!head(lhs).is_none()) &&
        symbolp(head(lhs)) &&
        pairp(tail(lhs)) &&
        tail(tail(lhs)).is_none()) {
        head(lhs)
    } else {
        None
    }
}

/// Check whether a type annotation carries a `!` uniqueness prefix (symbol, string, or parameterized `(!vec T)`).
pub fn xat_type_is_unique_p(typ: Val) -> Val {
    if symbolp(typ) {
        let s = typ.to_string();
        ((s.len() > 0) && (al_at(s, 0) == 33))
    } else if stringp(typ) {
        ((typ.len() > 0) && (al_at(typ, 0) == 33))
    } else if pairp(typ) {
        let hd = head(typ);
        if symbolp(hd) {
            let s = hd.to_string();
            ((s.len() > 0) && (al_at(s, 0) == 33))
        } else if stringp(hd) {
            ((hd.len() > 0) && (al_at(hd, 0) == 33))
        } else {
            None
        }
    } else {
        None
    }
}

/// Extract the bound variable symbol from a bare `x` or typed `(x Type)` lambda/bind spec, rejecting `!` unique types.
pub fn xat_lam_bind_sym(spec: Val) -> Val {
    if ((!spec.is_none()) && symbolp(spec)) {
        spec
    } else if (pairp(spec) &&
        (!head(spec).is_none()) &&
        symbolp(head(spec)) &&
        pairp(tail(spec)) &&
        tail(tail(spec)).is_none() &&
        (!al_truthy(&(xat_type_is_unique_p(head(tail(spec))))))) {
        head(spec)
    } else {
        None
    }
}

/// Strip an optional `-> ReturnType` annotation from a `lambda` body form list.
pub fn xat_lambda_body(rest: Val) -> Val {
    if (pairp(rest) &&
        symbolp(head(rest)) &&
        (head(rest).to_string() == "->") &&
        pairp(tail(rest)) &&
        pairp(tail(tail(rest)))) {
        tail(tail(rest))
    } else {
        rest
    }
}

/// Strip leading `requires`/`ensures`/`decreases` clauses before auditing a function body.
pub fn xat_strip_contracts(rest: Val) -> Val {
    if (pairp(rest) && pairp(tail(rest))) {
        let f0 = head(rest);
        if (pairp(f0) &&
            symbolp(head(f0)) &&
            al_truthy(&({
                let hn = string_downcase(head(f0).to_string());
                ((hn == "requires") || ((hn == "ensures") || (hn == "decreases")))
            }))) {
            xat_strip_contracts(tail(rest))
        } else {
            rest
        }
    } else {
        rest
    }
}

/// Verify every element of a parenthesized capability clause is a `!`-prefixed symbol in a proper list.
pub fn xat_eff_list_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (pairp(xs) &&
        symbolp(head(xs)) &&
        al_truthy(&({
            let s = head(xs).to_string();
            ((s.len() > 0) && (al_at(s, 0) == 33))
        }))) {
        xat_eff_list_p(tail(xs))
    } else {
        None
    }
}

/// Strip an optional `!cap` or `(!cap ...)` annotation before auditing a function body.
pub fn xat_strip_cap(rest: Val) -> Val {
    if (pairp(rest) && pairp(tail(rest))) {
        let c0 = head(rest);
        if (symbolp(c0) &&
            al_truthy(&({
                let s = c0.to_string();
                ((s.len() > 0) && (al_at(s, 0) == 33))
            }))) {
            tail(rest)
        } else if (pairp(c0) && al_truthy(&(xat_eff_list_p(c0)))) {
            tail(rest)
        } else {
            rest
        }
    } else {
        rest
    }
}

/// Extract the executable body forms of a `def`/`defun` after optional `-> Type`, capabilities, and contracts.
pub fn xat_defun_body(f: Val) -> Val {
    let rest = tail(tail(tail(f)));
    let body0 = if (pairp(rest) &&
            symbolp(head(rest)) &&
            (head(rest).to_string() == "->") &&
            pairp(tail(rest)) &&
            pairp(tail(tail(rest)))) {
        tail(tail(rest))
    } else {
        rest
    };
    xat_strip_contracts(xat_strip_cap(body0))
}

/// Test whether a trait body entry is the Wave-T11 `:super` keyword introducing a supertrait specification.
pub fn xat_super_kw_p(x: Val) -> Val {
    (symbolp(x) && ((!x.is_none()) && (string_downcase(x.to_string()) == ":super")))
}

/// Trait body entries with every `:super <spec>` pair dropped, so method collection and shape checks never read
/// a supertrait specification as a method signature.
pub fn xat_trait_members(ms: Val, acc: Val) -> Val {
    if pairp(ms).is_none() {
        reverse(acc)
    } else if al_truthy(&(xat_super_kw_p(head(ms)))) {
        xat_trait_members((if pairp(tail(ms)) { tail(tail(ms)) } else { None }), acc)
    } else {
        xat_trait_members(tail(ms), cons(head(ms), acc))
    }
}

/// The `(Trait Type)` header of an `(impl ...)` form, skipping a Wave-T11 leading constraint list
/// `((a Ord))` whose first entry is itself a pair, or nil when the form carries no header.
pub fn xat_impl_hdr(f: Val) -> Val {
    if (pairp(f) && (pairp(tail(f)) && pairp(head(tail(f))))).is_none() {
        None
    } else if pairp(head(head(tail(f)))) {
        if pairp(tail(tail(f))) {
            nth(2, f)
        } else {
            None
        }
    } else {
        head(tail(f))
    }
}

/// The method clauses of an `(impl ...)` form, skipping its header and any Wave-T11 leading constraint list.
pub fn xat_impl_clauses_of(f: Val) -> Val {
    if (pairp(f) && (pairp(tail(f)) && pairp(head(tail(f))))).is_none() {
        None
    } else if pairp(head(head(tail(f)))) {
        if pairp(tail(tail(f))) {
            tail(tail(tail(f)))
        } else {
            None
        }
    } else {
        tail(tail(f))
    }
}

/// Register each Wave-T9C trait method signature `(m ((x a) ...) -> T)` as a callable name with its arity, so
/// calls that dispatch through the trait are neither unbound nor mis-arity in the static audit. A Wave-T11
/// default method `(def lt ((x a) ...) -> T body)` registers under its own name, never under `def`.
pub fn xat_add_trait_methods(sigs: Val, arities: Val, names: Val) -> Val {
    xat_add_trait_methods_loop(xat_trait_members(sigs, None), arities, names)
}

/// Fold trait body entries (already `:super`-filtered) into the arity and name tables.
pub fn xat_add_trait_methods_loop(sigs: Val, arities: Val, names: Val) -> Val {
    if pairp(sigs).is_none() {
        (arities, names)
    } else {
        let sg0 = head(sigs);
        let defp = if pairp(sg0) {
            if symbolp(head(sg0)) {
                if (!head(sg0).is_none()) {
                    (if al_truthy(&(xat_is_defun_head(head(sg0)))) { pairp(tail(sg0)) } else { None })
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let nm = (if al_truthy(&(defp)) { xat_def_hdr_sym(head(tail(sg0))) } else { (if pairp(sg0) { head(sg0) } else { None }) });
        let ps = (if al_truthy(&(defp)) { (if pairp(tail(tail(sg0))) { nth(2, sg0) } else { None }) } else { (if pairp(tail(sg0)) { head(tail(sg0)) } else { None }) });
        if ((!nm.is_none()) && symbolp(nm) && (!ps.is_none())) {
            let (ar, _var) = xat_params_fixed_arity(ps, 0);
            xat_add_trait_methods_loop(tail(sigs), map_put(arities, nm.to_string(), ar), cons(nm.to_string(), names))
        } else {
            xat_add_trait_methods_loop(tail(sigs), arities, names)
        }
    }
}

/// Collect declared arities and symbol names for all top-level functions and structs in the compiler source.
pub fn xat_collect_arities_loop(forms: Val, arities: Val, names: Val, tdecls: Val) -> Val {
    if pairp(forms).is_none() {
        (arities, reverse(names))
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f))) {
            if (al_truthy(&(xat_is_defun_head(head(f)))) && pairp(tail(f)) && pairp(tail(tail(f)))) {
                let hsym = xat_def_hdr_sym(head(tail(f)));
                if (!hsym.is_none()) {
                    let (ar, is_var) = xat_params_fixed_arity(nth(2, f), 0);
                    let nm = hsym.to_string();
                    let a1 = map_put(arities, nm, ar);
                    let a2 = (if al_truthy(&(is_var)) { map_put(a1, xat_varfn_key(nm), true) } else { a1 });
                    xat_collect_arities_loop(tail(forms), a2, cons(nm, names), tdecls)
                } else {
                    xat_collect_arities_loop(tail(forms), arities, names, tdecls)
                }
            } else if (al_eq(head(f), sym("trait")) &&
                pairp(tail(f)) &&
                pairp(tail(tail(f))) &&
                (!xat_type_hdr_sym(head(tail(f))).is_none())) {
                let (a1, n1) = xat_add_trait_methods(tail(tail(f)), arities, names);
                xat_collect_arities_loop(tail(forms), a1, n1, tdecls)
            } else if (al_truthy(&(xat_is_struct_head(head(f)))) && pairp(tail(f))) {
                let hsym = xat_type_hdr_sym(head(tail(f)));
                if (!hsym.is_none()) {
                    let nstr = string_downcase(hsym.to_string());
                    let tpset = xat_hdr_tparams_map(head(tail(f)));
                    let fields = xat_struct_fields(f, tpset, tdecls);
                    let mk_nm = concat("make-", nstr);
                    let pr_nm = concat(nstr, "-p");
                    let a0 = map_put(map_put(arities, mk_nm, xat_list_len(fields)), pr_nm, 1);
                    let n0 = cons(pr_nm, cons(mk_nm, names));
                    let (a1, n1) = xat_add_struct_field_arities(nstr, fields, a0, n0);
                    xat_collect_arities_loop(tail(forms), a1, n1, tdecls)
                } else {
                    xat_collect_arities_loop(tail(forms), arities, names, tdecls)
                }
            } else {
                xat_collect_arities_loop(tail(forms), arities, names, tdecls)
            }
        } else {
            xat_collect_arities_loop(tail(forms), arities, names, tdecls)
        }
    }
}

/// Collect top-level `type` and `struct`/`defstruct` declared type names for namespace, uniqueness, and field-type checks.
pub fn xat_collect_type_names_loop(forms: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f))) {
            if (al_truthy(&(xat_is_type_head(head(f)))) &&
                pairp(tail(f)) &&
                pairp(tail(tail(f))) &&
                tail(tail(tail(f))).is_none()) {
                let hsym = xat_type_hdr_sym(head(tail(f)));
                if (!hsym.is_none()) {
                    xat_collect_type_names_loop(tail(forms), cons(string_downcase(hsym.to_string()), acc))
                } else {
                    xat_collect_type_names_loop(tail(forms), acc)
                }
            } else if (al_truthy(&(xat_is_struct_head(head(f)))) && pairp(tail(f))) {
                let hsym = xat_type_hdr_sym(head(tail(f)));
                if (!hsym.is_none()) {
                    xat_collect_type_names_loop(tail(forms), cons(string_downcase(hsym.to_string()), acc))
                } else {
                    xat_collect_type_names_loop(tail(forms), acc)
                }
            } else if (al_eq(head(f), sym("trait")) && pairp(tail(f))) {
                let hsym = xat_type_hdr_sym(head(tail(f)));
                if (!hsym.is_none()) {
                    xat_collect_type_names_loop(tail(forms), cons(string_downcase(hsym.to_string()), acc))
                } else {
                    xat_collect_type_names_loop(tail(forms), acc)
                }
            } else {
                xat_collect_type_names_loop(tail(forms), acc)
            }
        } else {
            xat_collect_type_names_loop(tail(forms), acc)
        }
    }
}

/// Collect duplicate names within a top-level definition list so Phase 0 catches accidental redefinitions.
pub fn xat_find_dup_names_loop(names: Val, seen: Val, bad: Val) -> Val {
    if pairp(names).is_none() {
        reverse(bad)
    } else {
        let nm = head(names);
        if seen.contains_key(nm) {
            xat_find_dup_names_loop(tail(names), seen, cons(nm, bad))
        } else {
            xat_find_dup_names_loop(tail(names), map_put(seen, nm, true), bad)
        }
    }
}

/// Validate bare or typed parameter specs and bind their runtime variable names in the lexical scope map.
pub fn xat_audit_params(params: Val, bmap: Val, fn_: Val, issues: Val) -> Val {
    if params.is_none() {
        (bmap, issues)
    } else if pairp(params).is_none() {
        (bmap, cons(concat(fn_, ":bad_params"), issues))
    } else if al_truthy(&(xat_rest_marker_p(head(params)))) {
        xat_audit_params(tail(params), bmap, fn_, issues)
    } else {
        let ps = xat_param_sym(head(params));
        if ps.is_none() {
            xat_audit_params(tail(params), bmap, fn_, cons(concat(fn_, ":bad_param"), issues))
        } else {
            xat_audit_params(tail(params), map_put(bmap, ps.to_string(), true), fn_, issues)
        }
    }
}

/// Push multiple sub-expressions paired with the same lexical bound map onto the static-audit work stack.
pub fn xat_push_same_bound(exprs: Val, bmap: Val, stk: Val) -> Val {
    if pairp(exprs).is_none() {
        stk
    } else {
        xat_push_same_bound(tail(exprs), bmap, cons(cons(head(exprs), bmap), stk))
    }
}

/// Validate parallel `let` binding pairs (bare or typed), scheduling RHSs under the outer scope while building the body scope.
pub fn xat_audit_let_binds(bnds: Val, oldb: Val, newb: Val, fn_: Val, stk: Val, issues: Val) -> Val {
    if bnds.is_none() {
        (newb, stk, issues)
    } else if pairp(bnds).is_none() {
        (newb, stk, cons(concat(fn_, ":bad_let"), issues))
    } else {
        let b = head(bnds);
        let vsym = if (pairp(b) && pairp(tail(b)) && tail(tail(b)).is_none()) {
            xat_let_bind_sym(head(b))
        } else {
            None
        };
        if vsym.is_none() {
            xat_audit_let_binds(tail(bnds), oldb, newb, fn_, stk, cons(concat(fn_, ":bad_let"), issues))
        } else {
            let vnm = vsym.to_string();
            let rhs = head(tail(b));
            xat_audit_let_binds(tail(bnds), oldb, map_put(newb, vnm, true), fn_, cons(cons(rhs, oldb), stk), issues)
        }
    }
}

/// Validate sequential `let*` binding pairs (bare or typed), extending scope incrementally for each subsequent RHS.
pub fn xat_audit_letstar_binds(bnds: Val, curb: Val, fn_: Val, stk: Val, issues: Val) -> Val {
    if bnds.is_none() {
        (curb, stk, issues)
    } else if pairp(bnds).is_none() {
        (curb, stk, cons(concat(fn_, ":bad_let*"), issues))
    } else {
        let b = head(bnds);
        let vsym = if (pairp(b) && pairp(tail(b)) && tail(tail(b)).is_none()) {
            xat_let_bind_sym(head(b))
        } else {
            None
        };
        if vsym.is_none() {
            xat_audit_letstar_binds(tail(bnds), curb, fn_, stk, cons(concat(fn_, ":bad_let*"), issues))
        } else {
            let vnm = vsym.to_string();
            let rhs = head(tail(b));
            xat_audit_letstar_binds(tail(bnds), map_put(curb, vnm, true), fn_, cons(cons(rhs, curb), stk), issues)
        }
    }
}

/// Push all test and body forms from `cond` clauses onto the static-audit stack.
pub fn xat_audit_cond_push(cls: Val, bmap: Val, stk: Val) -> Val {
    if pairp(cls).is_none() {
        stk
    } else {
        let cl = head(cls);
        if pairp(cl) {
            xat_audit_cond_push(tail(cls), bmap, xat_push_same_bound(cl, bmap, stk))
        } else {
            xat_audit_cond_push(tail(cls), bmap, stk)
        }
    }
}

/// Push only the body expressions of `case` clauses (skipping literal keys) onto the static-audit stack.
pub fn xat_audit_case_push(cls: Val, bmap: Val, stk: Val) -> Val {
    if pairp(cls).is_none() {
        stk
    } else {
        let cl = head(cls);
        if pairp(cl) {
            xat_audit_case_push(tail(cls), bmap, xat_push_same_bound(tail(cl), bmap, stk))
        } else {
            xat_audit_case_push(tail(cls), bmap, stk)
        }
    }
}

/// Validate bare or typed `(x Type)` lambda parameter specs (rejecting duplicates and `!` unique types) into scope,
/// passing over the `&rest` marker so only its trailing binder enters the lambda's lexical scope.
pub fn xat_audit_lam_params(params: Val, bmap: Val, seen: Val, fn_: Val, issues: Val) -> Val {
    if params.is_none() {
        (bmap, issues)
    } else if pairp(params).is_none() {
        (bmap, cons(concat(fn_, ":bad_lambda"), issues))
    } else if al_truthy(&(xat_rest_marker_p(head(params)))) {
        xat_audit_lam_params(tail(params), bmap, seen, fn_, issues)
    } else {
        let ps = xat_lam_bind_sym(head(params));
        if ps.is_none() {
            xat_audit_lam_params(tail(params), bmap, seen, fn_, cons(concat(fn_, ":bad_lambda"), issues))
        } else {
            let pnm = ps.to_string();
            if seen.contains_key(pnm) {
                xat_audit_lam_params(tail(params), bmap, seen, fn_, cons(concat(fn_, ":bad_lambda"), issues))
            } else {
                xat_audit_lam_params(tail(params), map_put(bmap, pnm, true), map_put(seen, pnm, true), fn_, issues)
            }
        }
    }
}

/// Validate and bind bare or typed `(var Type)` target variable names of a `mv-let`/`bind` form.
pub fn xat_audit_mv_vars(vars: Val, bmap: Val, seen: Val, fn_: Val, issues: Val) -> Val {
    if vars.is_none() {
        (bmap, issues)
    } else if pairp(vars).is_none() {
        (bmap, cons(concat(fn_, ":bad_mv_let"), issues))
    } else {
        let vs = xat_lam_bind_sym(head(vars));
        if vs.is_none() {
            xat_audit_mv_vars(tail(vars), bmap, seen, fn_, cons(concat(fn_, ":bad_mv_let"), issues))
        } else {
            let vnm = vs.to_string();
            if seen.contains_key(vnm) {
                xat_audit_mv_vars(tail(vars), bmap, seen, fn_, cons(concat(fn_, ":bad_mv_let"), issues))
            } else {
                xat_audit_mv_vars(tail(vars), map_put(bmap, vnm, true), map_put(seen, vnm, true), fn_, issues)
            }
        }
    }
}

/// Reject special forms that cannot legally appear as `->>` thread steps during static auditing.
pub fn xat_thread_bad_head_p(h: Val) -> Val {
    (
        (h == "quote") ||
        (
            (h == "__xa_vec_lit") ||
            (
                (h == "if") ||
                (
                    (h == "cond") ||
                    (
                        (h == "case") ||
                        (
                            (h == "match") ||
                            (
                                (h == "recv-match") ||
                                (
                                    (h == "if-some") ||
                                    (
                                        (h == "when-some") ||
                                        (
                                            (h == "if-match") ||
                                            (
                                                (h == "when-match") ||
                                                (
                                                    (h == "pack-dyn") ||
                                                    (
                                                        (h == "let") ||
                                                        (
                                                            (h == "let*") ||
                                                            (
                                                                (h == "par-let") ||
                                                                (
                                                                    (h == "mv-let") ||
                                                                    (
                                                                        (h == "bind") ||
                                                                        (
                                                                            (h == "lambda") ||
                                                                            (
                                                                                (h == "progn") ||
                                                                                (
                                                                                    (h == "and") ||
                                                                                    (
                                                                                        (h == "or") ||
                                                                                        (
                                                                                            (h == "def") ||
                                                                                            (
                                                                                                (h == "defun") ||
                                                                                                (
                                                                                                    (h == "def-") ||
                                                                                                    (
                                                                                                        (h == "defun-local") ||
                                                                                                        (
                                                                                                            (h == "struct") ||
                                                                                                            (
                                                                                                                (h == "defstruct") ||
                                                                                                                (
                                                                                                                    (h == "data") ||
                                                                                                                    (
                                                                                                                        (h == "module") ||
                                                                                                                        (
                                                                                                                            (h == "import") ||
                                                                                                                            (
                                                                                                                                (h == "export") ||
                                                                                                                                (
                                                                                                                                    (h == "setq") ||
                                                                                                                                    (
                                                                                                                                        (h == "defvar") ||
                                                                                                                                        (
                                                                                                                                            (h == "while") ||
                                                                                                                                            (
                                                                                                                                                (h == "with-arena") ||
                                                                                                                                                (
                                                                                                                                                    (h == "catch-return") ||
                                                                                                                                                    (
                                                                                                                                                        (h == "return-val") ||
                                                                                                                                                        (
                                                                                                                                                            (h == "values") ||
                                                                                                                                                            (
                                                                                                                                                                (h == "future") ||
                                                                                                                                                                (
                                                                                                                                                                    (h == "map") ||
                                                                                                                                                                    (
                                                                                                                                                                        (h == "->>") ||
                                                                                                                                                                        (
                                                                                                                                                                            (h == "quasiquote") ||
                                                                                                                                                                            ((h == "unquote") || ((h == "unquote-splicing") || ((h == "defmacro") || (h == "newtype"))))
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

/// Check that a list is nil-terminated rather than dotted.
pub fn xat_proper_list_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        xat_proper_list_p(tail(xs))
    } else {
        None
    }
}

/// Audit each `->>` pipeline step for valid heads, no local shadowing, and exact arity (+1 threaded arg).
pub fn xat_audit_thread_steps(fn_: Val, steps: Val, bound: Val, arities: Val, builtins: Val, stk: Val, issues: Val) -> Val {
    if steps.is_none() {
        (stk, issues)
    } else if (!pairp(steps)) {
        (stk, cons(concat(fn_, ":bad_thread"), issues))
    } else {
        let st = head(steps);
        if symbolp(st) {
            let sh = st.to_string();
            let iss1 = (if (st.is_none() || al_truthy(&(xat_thread_bad_head_p(sh)))) { cons(concat(fn_, ":bad_thread:", sh), issues) } else { (if bound.contains_key(sh) { cons(concat(fn_, ":call_local:", sh), issues) } else { (if arities.contains_key(sh) { if al_truthy(&(xat_arity_call_ok_p(sh, 1, arities))) {
                issues
            } else {
                cons(concat(fn_, ":arity:", sh), issues)
            } } else { (if builtins.contains_key(sh) { issues } else { cons(concat(fn_, ":unknown:", sh), issues) }) }) }) });
            xat_audit_thread_steps(fn_, tail(steps), bound, arities, builtins, stk, iss1)
        } else if (pairp(st) && al_truthy(&(xat_proper_list_p(st)))) {
            let shd = head(st);
            let sargs = tail(st);
            if symbolp(shd).is_none() {
                xat_audit_thread_steps(fn_, tail(steps), bound, arities, builtins, xat_push_same_bound(sargs, bound, stk), cons(concat(fn_, ":non_sym_head"), issues))
            } else {
                let sh = shd.to_string();
                let iss1 = (if (shd.is_none() || al_truthy(&(xat_thread_bad_head_p(sh)))) { cons(concat(fn_, ":bad_thread:", sh), issues) } else { (if bound.contains_key(sh) { cons(concat(fn_, ":call_local:", sh), issues) } else { (if arities.contains_key(sh) { if al_truthy(&(xat_arity_call_ok_p(sh, al_wrap((xat_list_len(sargs) + 1)), arities))) {
                    issues
                } else {
                    cons(concat(fn_, ":arity:", sh), issues)
                } } else { (if builtins.contains_key(sh) { issues } else { cons(concat(fn_, ":unknown:", sh), issues) }) }) }) });
                xat_audit_thread_steps(fn_, tail(steps), bound, arities, builtins, xat_push_same_bound(sargs, bound, stk), iss1)
            }
        } else {
            xat_audit_thread_steps(fn_, tail(steps), bound, arities, builtins, stk, cons(concat(fn_, ":bad_thread"), issues))
        }
    }
}

/// Walk a quasiquoted template and push only depth-0 `unquote`/`unquote-splicing` expressions for auditing.
pub fn xat_push_qq_unq(qstk: Val, bound: Val, out: Val) -> Val {
    if qstk.is_none() {
        out
    } else {
        let it = head(qstk);
        let rem = tail(qstk);
        let e = head(it);
        let d = tail(it);
        if pairp(e).is_none() {
            xat_push_qq_unq(rem, bound, out)
        } else {
            let hd = head(e);
            let tl = tail(e);
            if (symbolp(hd) &&
                ((hd.to_string() == "unquote") || (hd.to_string() == "unquote-splicing")) &&
                pairp(tl) &&
                tail(tl).is_none()) {
                if (d == 0) {
                    xat_push_qq_unq(rem, bound, cons(cons(head(tl), bound), out))
                } else {
                    xat_push_qq_unq(cons(cons(head(tl), al_wrap((d - 1))), rem), bound, out)
                }
            } else if (symbolp(hd) && (hd.to_string() == "quasiquote") && pairp(tl) && tail(tl).is_none()) {
                xat_push_qq_unq(cons(cons(head(tl), al_wrap((d + 1))), rem), bound, out)
            } else {
                xat_push_qq_unq(cons(cons(hd, d), cons(cons(tl, d), rem)), bound, out)
            }
        }
    }
}

/// Explicit-stack static auditor checking unbound vars, unknown calls, arity mismatches, and form syntax.
pub fn xat_audit_walk(fn_: Val, stk: Val, arities: Val, builtins: Val, specials: Val, issues: Val) -> Val {
    if stk.is_none() {
        issues
    } else {
        let job = head(stk);
        let rem = tail(stk);
        let expr = head(job);
        let bound = tail(job);
        if (expr.is_none() || al_eq(expr, true) || numberp(expr) || stringp(expr)) {
            xat_audit_walk(fn_, rem, arities, builtins, specials, issues)
        } else if symbolp(expr) {
            let nm = expr.to_string();
            if (bound.contains_key(nm) ||
                arities.contains_key(nm) ||
                builtins.contains_key(nm) ||
                (nm == "t") ||
                (nm == "nil")) {
                xat_audit_walk(fn_, rem, arities, builtins, specials, issues)
            } else {
                xat_audit_walk(fn_, rem, arities, builtins, specials, cons(concat(fn_, ":unbound:", nm), issues))
            }
        } else if pairp(expr).is_none() {
            xat_audit_walk(fn_, rem, arities, builtins, specials, issues)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                xat_audit_walk(fn_, rem, arities, builtins, specials, cons(concat(fn_, ":non_sym_head"), issues))
            } else {
                let h = hd.to_string();
                if (h == "quote") {
                    xat_audit_walk(fn_, rem, arities, builtins, specials, issues)
                } else if (h == "quasiquote") {
                    let s1 = (if pairp(args) { xat_push_qq_unq(vec![cons(head(args), 0)], bound, rem) } else { rem });
                    xat_audit_walk(fn_, s1, arities, builtins, specials, issues)
                } else if ((h == "let") || (h == "par-let")) {
                    if (pairp(args).is_none() ||
                        pairp(tail(args)).is_none() ||
                        (!al_truthy(&(xat_proper_list_p(tail(args)))))) {
                        xat_audit_walk(fn_, rem, arities, builtins, specials, cons(concat(fn_, ":bad_", h), issues))
                    } else {
                        let (nb, stk1, iss1) = xat_audit_let_binds(head(args), bound, bound, fn_, rem, issues);
                        xat_audit_walk(fn_, xat_push_same_bound(tail(args), nb, stk1), arities, builtins, specials, iss1)
                    }
                } else if (h == "let*") {
                    if (pairp(args).is_none() ||
                        pairp(tail(args)).is_none() ||
                        (!al_truthy(&(xat_proper_list_p(tail(args)))))) {
                        xat_audit_walk(fn_, rem, arities, builtins, specials, cons(concat(fn_, ":bad_let*"), issues))
                    } else {
                        let (nb, stk1, iss1) = xat_audit_letstar_binds(head(args), bound, fn_, rem, issues);
                        xat_audit_walk(fn_, xat_push_same_bound(tail(args), nb, stk1), arities, builtins, specials, iss1)
                    }
                } else if ((h == "mv-let") || (h == "bind")) {
                    if (pairp(args).is_none() ||
                        pairp(tail(args)).is_none() ||
                        pairp(tail(tail(args))).is_none() ||
                        (!al_truthy(&(xat_proper_list_p(tail(tail(args))))))) {
                        xat_audit_walk(fn_, rem, arities, builtins, specials, cons(concat(fn_, ":bad_mv_let"), issues))
                    } else {
                        let (nb, iss1) = xat_audit_mv_vars(head(args), bound, HashMap::new(), fn_, issues);
                        xat_audit_walk(fn_, cons(cons(head(tail(args)), bound), xat_push_same_bound(tail(tail(args)), nb, rem)), arities, builtins, specials, iss1)
                    }
                } else if (h == "lambda") {
                    if (pairp(args).is_none() ||
                        pairp(tail(args)).is_none() ||
                        (!al_truthy(&(xat_proper_list_p(tail(args)))))) {
                        xat_audit_walk(fn_, rem, arities, builtins, specials, cons(concat(fn_, ":bad_lambda"), issues))
                    } else {
                        let (nb, iss1) = xat_audit_lam_params(head(args), bound, HashMap::new(), fn_, issues);
                        let rest = tail(args);
                        let has_arrow = (
                            pairp(rest) &&
                            (symbolp(head(rest)) && ((head(rest).to_string() == "->") && pairp(tail(rest))))
                        );
                        if (al_truthy(&(has_arrow)) &&
                            (pairp(tail(tail(rest))).is_none() || al_truthy(&(xat_type_is_unique_p(head(tail(rest))))))) {
                            xat_audit_walk(fn_, rem, arities, builtins, specials, cons(concat(fn_, ":bad_lambda"), iss1))
                        } else {
                            xat_audit_walk(fn_, xat_push_same_bound(xat_lambda_body(rest), nb, rem), arities, builtins, specials, iss1)
                        }
                    }
                } else if (h == "cond") {
                    xat_audit_walk(fn_, xat_audit_cond_push(args, bound, rem), arities, builtins, specials, issues)
                } else if (h == "case") {
                    if pairp(args).is_none() {
                        xat_audit_walk(fn_, rem, arities, builtins, specials, cons(concat(fn_, ":bad_case"), issues))
                    } else {
                        xat_audit_walk(fn_, cons(cons(head(args), bound), xat_audit_case_push(tail(args), bound, rem)), arities, builtins, specials, issues)
                    }
                } else if (h == "->>") {
                    if (pairp(args).is_none() || (!al_truthy(&(xat_proper_list_p(args))))) {
                        xat_audit_walk(fn_, rem, arities, builtins, specials, cons(concat(fn_, ":bad_thread"), issues))
                    } else {
                        let (stk1, iss1) = xat_audit_thread_steps(fn_, tail(args), bound, arities, builtins, cons(cons(head(args), bound), rem), issues);
                        xat_audit_walk(fn_, stk1, arities, builtins, specials, iss1)
                    }
                } else if specials.contains_key(h) {
                    xat_audit_walk(fn_, xat_push_same_bound(args, bound, rem), arities, builtins, specials, issues)
                } else {
                    let arity = arities.get(h);
                    let iss1 = (if bound.contains_key(h) { cons(concat(fn_, ":call_local:", h), issues) } else { (if (!arity.is_none()) { if al_truthy(&(xat_arity_call_ok_p(h, xat_list_len(args), arities))) {
                        issues
                    } else {
                        cons(concat(fn_, ":arity:", h), issues)
                    } } else { (if builtins.contains_key(h) { issues } else { cons(concat(fn_, ":unknown:", h), issues) }) }) });
                    xat_audit_walk(fn_, xat_push_same_bound(args, bound, rem), arities, builtins, specials, iss1)
                }
            }
        }
    }
}

/// Run `xat-audit-walk` across every top-level function body in the assembled compiler source and validate `type` declarations.
pub fn xat_static_audit_loop(forms: Val, arities: Val, builtins: Val, specials: Val, issues: Val) -> Val {
    if forms.is_none() {
        reverse(issues)
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f))) {
            if al_truthy(&(xat_is_defun_head(head(f)))) {
                let hsym = if (pairp(tail(f)) && pairp(tail(tail(f))) && pairp(tail(tail(tail(f))))) {
                    xat_def_hdr_sym(head(tail(f)))
                } else {
                    None
                };
                if hsym.is_none() {
                    xat_static_audit_loop(tail(forms), arities, builtins, specials, cons("def:bad_hdr", issues))
                } else {
                    let fn_ = hsym.to_string();
                    let (b0, iss0) = xat_audit_params(nth(2, f), HashMap::new(), fn_, issues);
                    let body = xat_defun_body(f);
                    let iss0b = if al_truthy(&(xat_proper_list_p(body))) {
                        iss0
                    } else {
                        cons(concat(fn_, ":bad_body"), iss0)
                    };
                    let stk = xat_push_same_bound(body, b0, None);
                    let iss1 = xat_audit_walk(fn_, stk, arities, builtins, specials, iss0b);
                    xat_static_audit_loop(tail(forms), arities, builtins, specials, iss1)
                }
            } else if al_truthy(&(xat_is_type_head(head(f)))) {
                if (pairp(tail(f)) &&
                    pairp(tail(tail(f))) &&
                    tail(tail(tail(f))).is_none() &&
                    (!xat_type_hdr_sym(head(tail(f))).is_none())) {
                    xat_static_audit_loop(tail(forms), arities, builtins, specials, issues)
                } else {
                    xat_static_audit_loop(tail(forms), arities, builtins, specials, cons("type:bad_decl", issues))
                }
            } else if al_truthy(&(xat_is_struct_head(head(f)))) {
                if (pairp(tail(f)) && (!xat_type_hdr_sym(head(tail(f))).is_none())) {
                    xat_static_audit_loop(tail(forms), arities, builtins, specials, issues)
                } else {
                    xat_static_audit_loop(tail(forms), arities, builtins, specials, cons("struct:bad_hdr", issues))
                }
            } else if al_eq(head(f), sym("data")) {
                if (pairp(tail(f)) && (!xat_type_hdr_sym(head(tail(f))).is_none())) {
                    xat_static_audit_loop(tail(forms), arities, builtins, specials, issues)
                } else {
                    xat_static_audit_loop(tail(forms), arities, builtins, specials, cons("data:bad_hdr", issues))
                }
            } else if al_eq(head(f), sym("trait")) {
                if (pairp(tail(f)) &&
                    pairp(head(tail(f))) &&
                    (!xat_type_hdr_sym(head(tail(f))).is_none()) &&
                    pairp(tail(tail(f))) &&
                    al_truthy(&(xat_trait_sigs_ok_p(tail(tail(f)))))) {
                    xat_static_audit_loop(tail(forms), arities, builtins, specials, xat_audit_trait_defaults(xat_trait_members(tail(tail(f)), None), arities, builtins, specials, issues))
                } else {
                    xat_static_audit_loop(tail(forms), arities, builtins, specials, cons("trait:bad_hdr", issues))
                }
            } else if al_eq(head(f), sym("impl")) {
                let ih = xat_impl_hdr(f);
                if (pairp(ih) &&
                    (xat_list_len(ih) == 2) &&
                    (!head(ih).is_none()) &&
                    symbolp(head(ih)) &&
                    (!head(tail(ih)).is_none()) &&
                    (symbolp(head(tail(ih))) ||
                        (pairp(head(tail(ih))) && symbolp(head(head(tail(ih)))) && (!head(head(tail(ih))).is_none()))) &&
                    pairp(xat_impl_clauses_of(f))) {
                    xat_static_audit_loop(tail(forms), arities, builtins, specials, xat_audit_impl_clauses(xat_impl_clauses_of(f), arities, builtins, specials, issues))
                } else {
                    xat_static_audit_loop(tail(forms), arities, builtins, specials, cons("impl:bad_hdr", issues))
                }
            } else {
                xat_static_audit_loop(tail(forms), arities, builtins, specials, issues)
            }
        } else {
            xat_static_audit_loop(tail(forms), arities, builtins, specials, issues)
        }
    }
}

/// Audit the Wave-T11 default method bodies of a trait declaration exactly like impl methods, skipping the bare
/// method signatures beside them (a signature declares no body to audit).
pub fn xat_audit_trait_defaults(ms: Val, arities: Val, builtins: Val, specials: Val, issues: Val) -> Val {
    if pairp(ms).is_none() {
        issues
    } else if (pairp(head(ms)) &&
        symbolp(head(head(ms))) &&
        al_truthy(&(xat_is_trait_def_head(head(head(ms)))))) {
        xat_audit_trait_defaults(tail(ms), arities, builtins, specials, xat_audit_impl_clauses(vec![head(ms)], arities, builtins, specials, issues))
    } else {
        xat_audit_trait_defaults(tail(ms), arities, builtins, specials, issues)
    }
}

/// Audit the method clauses of a Wave-T9C impl declaration exactly like top-level defs: typed parameters bind the
/// body scope, bodies must be proper lists, and every callee must be a known definition or builtin.
pub fn xat_audit_impl_clauses(cls: Val, arities: Val, builtins: Val, specials: Val, issues: Val) -> Val {
    if pairp(cls).is_none() {
        issues
    } else {
        let f = head(cls);
        if (pairp(f) &&
            symbolp(head(f)) &&
            al_truthy(&(xat_is_defun_head(head(f)))) &&
            pairp(tail(f)) &&
            pairp(tail(tail(f))) &&
            pairp(tail(tail(tail(f)))) &&
            (!xat_def_hdr_sym(head(tail(f))).is_none())) {
            let fn_ = xat_def_hdr_sym(head(tail(f))).to_string();
            let (b0, iss0) = xat_audit_params(nth(2, f), HashMap::new(), fn_, issues);
            let body = xat_defun_body(f);
            let iss0b = if al_truthy(&(xat_proper_list_p(body))) {
                iss0
            } else {
                cons(concat(fn_, ":bad_body"), iss0)
            };
            let stk = xat_push_same_bound(body, b0, None);
            xat_audit_impl_clauses(tail(cls), arities, builtins, specials, xat_audit_walk(fn_, stk, arities, builtins, specials, iss0b))
        } else {
            xat_audit_impl_clauses(tail(cls), arities, builtins, specials, cons("impl:bad_method", issues))
        }
    }
}

/// Validate the `(m ((x a) ...) -> T [!eff])` shape of every trait method signature, accepting the Wave-T11
/// `:super <spec>` entries and default `(def m ((x a) ...) -> T body)` methods a trait body may carry.
pub fn xat_trait_sigs_ok_p(sigs: Val) -> Val {
    xat_trait_sigs_ok_loop(xat_trait_members(sigs, None))
}

/// Check the shape of every `:super`-filtered trait body entry.
pub fn xat_trait_sigs_ok_loop(sigs: Val) -> Val {
    if sigs.is_none() {
        true
    } else if (!pairp(sigs)) {
        None
    } else {
        let sg = head(sigs);
        if pairp(sg) {
            if al_truthy(&(xat_proper_list_p(sg))) {
                if (!head(sg).is_none()) {
                    if symbolp(head(sg)) {
                        if pairp(tail(sg)) {
                            if al_truthy(&(if al_truthy(&(xat_is_defun_head(head(sg)))) {
                                    if (!xat_def_hdr_sym(head(tail(sg))).is_none()) {
                                        if pairp(tail(tail(sg))) {
                                            (if al_truthy(&(xat_proper_list_p(nth(2, sg)))) { (xat_list_len(sg) >= 4) } else { None })
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    if al_truthy(&(xat_proper_list_p(head(tail(sg))))) {
                                        (pairp(head(tail(sg))) && (xat_list_len(sg) >= 4))
                                    } else {
                                        None
                                    }
                                })) {
                                xat_trait_sigs_ok_loop(tail(sigs))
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
    }
}

/// Entry point for the Phase 0 static-analysis audit over all parsed compiler forms.
pub fn xat_static_audit(forms: Val, arities: Val) -> Val {
    xat_static_audit_loop(forms, arities, xat_stage0_builtins_map(), xat_specials_map(), None)
}

/// Push only compound expressions: the tail auditor cannot find a direct call in an atom.
pub fn xat_tr_push_all(xs: Val, flag: Val, stk: Val) -> Val {
    if pairp(xs).is_none() {
        stk
    } else {
        let expr = head(xs);
        xat_tr_push_all(tail(xs), flag, (if pairp(expr) { cons(cons(expr, flag), stk) } else { stk }))
    }
}

/// Push a sequential body onto the tail-recursion stack with only the final form inheriting tail position.
pub fn xat_tr_push_seq(xs: Val, tail_flag: Val, stk: Val) -> Val {
    if pairp(xs).is_none() {
        stk
    } else if pairp(tail(xs)).is_none() {
        cons(cons(head(xs), tail_flag), stk)
    } else {
        xat_tr_push_seq(tail(xs), tail_flag, cons(cons(head(xs), None), stk))
    }
}

/// Push `let`/`let*` binding RHSs onto the tail-recursion stack marked non-tail.
pub fn xat_tr_push_let_rhss(bnds: Val, stk: Val) -> Val {
    if pairp(bnds).is_none() {
        stk
    } else {
        let b = head(bnds);
        xat_tr_push_let_rhss(tail(bnds), (if (pairp(b) && pairp(tail(b))) { cons(cons(head(tail(b)), None), stk) } else { stk }))
    }
}

/// Push `cond` tests (non-tail) and clause bodies (inheriting tail status) onto the tail-recursion stack.
pub fn xat_tr_push_cond(cls: Val, tail_flag: Val, stk: Val) -> Val {
    if pairp(cls).is_none() {
        stk
    } else {
        let cl = head(cls);
        if pairp(cl).is_none() {
            xat_tr_push_cond(tail(cls), tail_flag, stk)
        } else {
            let __th_1 = stk;
            let __th_2 = cons(cons(head(cl), None), __th_1);
            let __th_3 = xat_tr_push_seq(tail(cl), tail_flag, __th_2);
            xat_tr_push_cond(tail(cls), tail_flag, __th_3)
        }
    }
}

/// Push `case` clause bodies onto the tail-recursion stack preserving tail status.
pub fn xat_tr_push_case(cls: Val, tail_flag: Val, stk: Val) -> Val {
    if pairp(cls).is_none() {
        stk
    } else {
        let cl = head(cls);
        if pairp(cl).is_none() {
            xat_tr_push_case(tail(cls), tail_flag, stk)
        } else {
            xat_tr_push_case(tail(cls), tail_flag, xat_tr_push_seq(tail(cl), tail_flag, stk))
        }
    }
}

/// Push `->>` steps onto the tail-recursion stack with only the final step inheriting tail position.
pub fn xat_tr_push_thread_steps(steps: Val, tail_flag: Val, stk: Val) -> Val {
    if pairp(steps).is_none() {
        stk
    } else {
        let st = head(steps);
        let form = (if symbolp(st) { vec![st] } else { st });
        let tf = (if pairp(tail(steps)).is_none() { tail_flag } else { None });
        xat_tr_push_thread_steps(tail(steps), tail_flag, cons(cons(form, tf), stk))
    }
}

/// Push the initial expression and steps of a `->>` pipeline onto the tail-recursion audit stack.
pub fn xat_tr_push_thread(args: Val, tail_flag: Val, stk: Val) -> Val {
    if pairp(args).is_none() {
        stk
    } else if pairp(tail(args)).is_none() {
        cons(cons(head(args), tail_flag), stk)
    } else {
        xat_tr_push_thread_steps(tail(args), tail_flag, cons(cons(head(args), None), stk))
    }
}

/// Explicit-stack check returning true if a function contains any direct self-call outside tail position.
pub fn xat_tr_walk(fn_: Val, stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let job = head(stk);
        let rem = tail(stk);
        let expr = head(job);
        let in_tail = tail(job);
        if pairp(expr).is_none() {
            xat_tr_walk(fn_, rem)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                xat_tr_walk(fn_, xat_tr_push_all(expr, None, rem))
            } else {
                let h = hd.to_string();
                if (h == "quote") {
                    xat_tr_walk(fn_, rem)
                } else if (h == "quasiquote") {
                    let s1 = (if pairp(args) { xat_push_qq_unq(vec![cons(head(args), 0)], None, rem) } else { rem });
                    xat_tr_walk(fn_, s1)
                } else if (h == "if") {
                    let s1 = cons(cons(head(args), None), rem);
                    let s2 = (if pairp(tail(args)) { cons(cons(head(tail(args)), in_tail), s1) } else { s1 });
                    let s3 = (if pairp(tail(tail(args))) { cons(cons(nth(2, args), in_tail), s2) } else { s2 });
                    xat_tr_walk(fn_, s3)
                } else if ((h == "let") || (h == "let*") || (h == "par-let")) {
                    let __th_1 = rem;
                    let __th_2 = xat_tr_push_let_rhss(head(args), __th_1);
                    let __th_3 = xat_tr_push_seq(tail(args), in_tail, __th_2);
                    xat_tr_walk(fn_, __th_3)
                } else if ((h == "mv-let") || (h == "bind")) {
                    let s1 = (if pairp(tail(args)) { cons(cons(head(tail(args)), None), rem) } else { rem });
                    let s2 = (if pairp(tail(args)) { xat_tr_push_seq(tail(tail(args)), in_tail, s1) } else { s1 });
                    xat_tr_walk(fn_, s2)
                } else if ((h == "progn") || (h == "and") || (h == "or")) {
                    xat_tr_walk(fn_, xat_tr_push_seq(args, in_tail, rem))
                } else if (h == "cond") {
                    xat_tr_walk(fn_, xat_tr_push_cond(args, in_tail, rem))
                } else if (h == "case") {
                    let s1 = (if pairp(args) { cons(cons(head(args), None), rem) } else { rem });
                    let s2 = (if pairp(args) { xat_tr_push_case(tail(args), in_tail, s1) } else { s1 });
                    xat_tr_walk(fn_, s2)
                } else if (h == "lambda") {
                    xat_tr_walk(fn_, xat_tr_push_all(xat_lambda_body(tail(args)), None, rem))
                } else if (h == "->>") {
                    xat_tr_walk(fn_, xat_tr_push_thread(args, in_tail, rem))
                } else if ((h == fn_) && in_tail.is_none()) {
                    true
                } else {
                    xat_tr_walk(fn_, xat_tr_push_all(args, None, rem))
                }
            }
        }
    }
}

/// Collect all compiler functions that violate the 100% self-tail-recursion Stage-0 invariant.
/// Audit the method clauses of an impl declaration for direct non-tail self-recursion, like any top-level def.
pub fn xat_tr_impl_clauses(cls: Val, bad: Val) -> Val {
    if pairp(cls).is_none() {
        bad
    } else {
        let f = head(cls);
        if (pairp(f) &&
            symbolp(head(f)) &&
            al_truthy(&(xat_is_defun_head(head(f)))) &&
            pairp(tail(f)) &&
            (!xat_def_hdr_sym(head(tail(f))).is_none())) {
            let fn_ = xat_def_hdr_sym(head(tail(f))).to_string();
            let body = xat_defun_body(f);
            xat_tr_impl_clauses(tail(cls), if al_truthy(&(xat_tr_walk(fn_, xat_tr_push_seq(body, true, None)))) {
                cons(fn_, bad)
            } else {
                bad
            })
        } else {
            xat_tr_impl_clauses(tail(cls), bad)
        }
    }
}

/// Collect all compiler functions that violate the 100% self-tail-recursion Stage-0 invariant, impl methods included.
pub fn xat_audit_tail_rec_loop(forms: Val, bad: Val) -> Val {
    if forms.is_none() {
        reverse(bad)
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            al_eq(head(f), sym("impl")) &&
            pairp(tail(f)) &&
            pairp(tail(tail(f)))) {
            xat_audit_tail_rec_loop(tail(forms), xat_tr_impl_clauses(xat_impl_clauses_of(f), bad))
        } else if (pairp(f) &&
            symbolp(head(f)) &&
            al_eq(head(f), sym("trait")) &&
            pairp(tail(f)) &&
            pairp(tail(tail(f)))) {
            xat_audit_tail_rec_loop(tail(forms), xat_tr_impl_clauses(xat_trait_members(tail(tail(f)), None), bad))
        } else if (pairp(f) && symbolp(head(f)) && al_truthy(&(xat_is_defun_head(head(f)))) && pairp(tail(f))) {
            let hsym = xat_def_hdr_sym(head(tail(f)));
            if hsym.is_none() {
                xat_audit_tail_rec_loop(tail(forms), bad)
            } else {
                let fn_ = hsym.to_string();
                let body = xat_defun_body(f);
                let stk = xat_tr_push_seq(body, true, None);
                if al_truthy(&(xat_tr_walk(fn_, stk))) {
                    xat_audit_tail_rec_loop(tail(forms), cons(fn_, bad))
                } else {
                    xat_audit_tail_rec_loop(tail(forms), bad)
                }
            }
        } else {
            xat_audit_tail_rec_loop(tail(forms), bad)
        }
    }
}

/// Entry point verifying zero non-tail direct self-recursion across the compiler source.
pub fn xat_audit_tail_rec(forms: Val) -> Val {
    xat_audit_tail_rec_loop(forms, None)
}

/// Collect any compiler definition violating the strict `xa-` / `make-xa-` namespace prefix invariant.
pub fn xat_check_ns_loop(names: Val, bad: Val) -> Val {
    if pairp(names).is_none() {
        reverse(bad)
    } else {
        let d = head(names);
        if (al_truthy(&(xat_startswith(d, "xa-"))) || al_truthy(&(xat_startswith(d, "make-xa-")))) {
            xat_check_ns_loop(tail(names), bad)
        } else {
            xat_check_ns_loop(tail(names), cons(d, bad))
        }
    }
}

/// Collect any `type`/`struct` declaration name violating the strict `xa-` namespace prefix (disallowing `make-xa-`).
pub fn xat_check_type_ns_loop(tnames: Val, bad: Val) -> Val {
    if pairp(tnames).is_none() {
        reverse(bad)
    } else {
        let d = head(tnames);
        if al_truthy(&(xat_startswith(d, "xa-"))) {
            xat_check_type_ns_loop(tail(tnames), bad)
        } else {
            xat_check_type_ns_loop(tail(tnames), cons(d, bad))
        }
    }
}

/// Advance past ASCII spaces and tabs when scanning sibling tool files for top-level definitions.
pub fn xat_skip_sp(s: Val, idx: Val, n: Val) -> Val {
    if (idx >= n) {
        idx
    } else {
        let cc = al_at(s, idx);
        if ((cc == 32) || (cc == 9)) {
            xat_skip_sp(s, al_wrap((idx + 1)), n)
        } else {
            idx
        }
    }
}

/// Scan to the end of a symbol token in raw source text for fast tool-defun harvesting.
pub fn xat_scan_sym_end(s: Val, idx: Val, n: Val) -> Val {
    if (idx >= n) {
        idx
    } else {
        let cc = al_at(s, idx);
        if ((cc == 32) || (cc == 9) || (cc == 10) || (cc == 13) || (cc == 40) || (cc == 41)) {
            idx
        } else {
            xat_scan_sym_end(s, al_wrap((idx + 1)), n)
        }
    }
}

/// Advance past whitespace and an optional `(` so generic `(def (name a) ...)` tool headers scan `name`.
pub fn xat_scan_def_name_start(s: Val, idx: Val, n: Val) -> Val {
    let i0 = xat_skip_sp(s, idx, n);
    if ((i0 < n) && (al_at(s, i0) == 40)) {
        xat_skip_sp(s, al_wrap((i0 + 1)), n)
    } else {
        i0
    }
}

/// Record a definition at `(`, recognizing the same four literal heads in one scan.
pub fn xat_scan_def_at(txt: Val, pos: Val, n: Val, fname: Val, sib_map: Val) -> Val {
    let kw_len = (if al_truthy(&(string_eq_at(txt, pos, "(def "))) { 5 } else { (if al_truthy(&(string_eq_at(txt, pos, "(defun "))) { 7 } else { (if al_truthy(&(string_eq_at(txt, pos, "(defun-local "))) { 13 } else { (if al_truthy(&(string_eq_at(txt, pos, "(def- "))) { 6 } else { 0 }) }) }) });
    if (kw_len == 0) {
        sib_map
    } else {
        let st = xat_scan_def_name_start(txt, al_wrap((pos + kw_len)), n);
        let en = xat_scan_sym_end(txt, st, n);
        if (en > st) {
            let nm = string_downcase((&txt[st..en] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            if sib_map.contains_key(nm) {
                sib_map
            } else {
                map_put(sib_map, nm, fname)
            }
        } else {
            sib_map
        }
    }
}

/// Walk all newline-anchored definition candidates, preserving the first file for each name.
pub fn xat_scan_def_lines(txt: Val, pos: Val, n: Val, fname: Val, sib_map: Val) -> Val {
    let hit = string_find(txt, "\n(def", pos);
    if (hit < 0) {
        sib_map
    } else {
        let start = al_wrap((hit + 1));
        xat_scan_def_lines(txt, start, n, fname, xat_scan_def_at(txt, start, n, fname, sib_map))
    }
}

/// Harvest definition names at byte zero and after newlines without rescanning for each head.
pub fn xat_scan_file_defuns(txt: Val, fname: Val, sib_map: Val) -> Val {
    let n = txt.len();
    xat_scan_def_lines(txt, 0, n, fname, xat_scan_def_at(txt, 0, n, fname, sib_map))
}

/// Scan every `.aln` file of one tools directory into a map of tool defun names to detect collisions with `src/`.
// !caps: !fs-ro
pub fn xat_scan_siblings_loop(parent_dir: Val, files: Val, sib_map: Val, fcnt: Val) -> Val {
    if files.is_none() {
        (sib_map, fcnt)
    } else {
        let fn_ = head(files);
        if al_truthy(&(xat_endswith(fn_, ".aln"))) {
            let p = xat_path_join(parent_dir, fn_);
            let st = sys_stat(p);
            if ((!st.is_none()) && (nth(3, st)).is_none()) {
                let m2 = xat_scan_file_defuns(read_file(p), fn_, sib_map);
                xat_scan_siblings_loop(parent_dir, tail(files), m2, al_wrap((fcnt + 1)))
            } else {
                xat_scan_siblings_loop(parent_dir, tail(files), sib_map, fcnt)
            }
        } else {
            xat_scan_siblings_loop(parent_dir, tail(files), sib_map, fcnt)
        }
    }
}

/// Fold xat-scan-siblings-loop over every `tools/<subdir>` shard directory (tools/cli holds the macOS compiler
/// entrypoint and tools/scripts holds standalone scripts, so both are skipped), so future tool shards are collision-checked.
// !caps: !fs-ro
pub fn xat_scan_tool_subdirs_loop(tools_dir: Val, entries: Val, sib_map: Val, fcnt: Val) -> Val {
    if entries.is_none() {
        (sib_map, fcnt)
    } else {
        let e = head(entries);
        let p = xat_path_join(tools_dir, e);
        let st = if ((e == "cli") || (e == "scripts") || al_truthy(&(xat_startswith(e, ".")))) {
            None
        } else {
            sys_stat(p)
        };
        if ((!st.is_none()) && al_truthy(&(nth(3, st)))) {
            let (m2, c2) = xat_scan_siblings_loop(p, sys_readdir(p), sib_map, fcnt);
            xat_scan_tool_subdirs_loop(tools_dir, tail(entries), m2, c2)
        } else {
            xat_scan_tool_subdirs_loop(tools_dir, tail(entries), sib_map, fcnt)
        }
    }
}

/// Report any compiler `src/` definition name that collides with a `tools/*.aln` definition.
pub fn xat_find_collisions_loop(names: Val, sib_map: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let d = head(names);
        if sib_map.contains_key(d) {
            xat_find_collisions_loop(tail(names), sib_map, cons(concat(d, "@", sib_map.get(d)), acc))
        } else {
            xat_find_collisions_loop(tail(names), sib_map, acc)
        }
    }
}

/// Embedded-stdlib parity: the xa-std-* names defined by src/xa_stdlib.aln must equal
/// those of the backtick-encoded chunks in src/xa_stdlib_embed.aln (xa-prep-embed-std
/// rejects the compiler's own source otherwise).
/// Recursively collect all string literals inside a parsed `xa-std-*-chunks` definition form.
pub fn xat_collect_strs(f: Val, acc: Val) -> Val {
    if stringp(f) {
        cons(f, acc)
    } else if pairp(f) {
        xat_collect_strs(tail(f), xat_collect_strs(head(f), acc))
    } else {
        acc
    }
}

/// Collect, in source order, every top-level def form whose name starts with the given prefix (e.g. `xa-std-embedded-chunks`).
/// Lets `xa_stdlib_embed.aln` split its embedded chunks across multiple helper defs (`xa-std-embedded-chunks`,
/// `xa-std-embedded-chunks-a`, `xa-std-embedded-chunks-b`, etc.) without losing byte-parity in Phase 0.
pub fn xat_find_def_forms_by_prefix(forms: Val, prefix: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        let hsym = if (pairp(f) && pairp(tail(f)) && symbolp(head(f)) && al_truthy(&(xat_is_defun_head(head(f))))) {
            xat_def_hdr_sym(nth(1, f))
        } else {
            None
        };
        let hit = (if (!hsym.is_none()) { xat_startswith(hsym.to_string(), prefix) } else { None });
        xat_find_def_forms_by_prefix(tail(forms), prefix, (if al_truthy(&(hit)) { cons(f, acc) } else { acc }))
    }
}

/// Fold `xat-collect-strs` over a list of def forms, preserving source order of the collected string literals.
pub fn xat_collect_strs_forms(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        xat_collect_strs_forms(tail(forms), xat_collect_strs(head(forms), acc))
    }
}

/// Decode escaped parens in runs, allocating one substring per run rather than one per byte.
pub fn xat_decode_emb(s: Val, i: Val, n: Val, tick: Val, dollar: Val, acc: Val) -> Val {
    let hit = (if (tick < 0) { dollar } else { (if ((dollar < 0) || (tick < dollar)) { tick } else { dollar }) });
    if (hit < 0) {
        bytes_concat(reverse(cons((&s[i..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)))
    } else {
        let next = al_wrap((hit + 1));
        let tick_p = (hit == tick);
        let acc2 = cons(
            (if al_truthy(&(tick_p)) { "(" } else { ")" }),
            cons((&s[i..hit] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
        );
        xat_decode_emb(s, next, n, (if al_truthy(&(tick_p)) { bytes_find_byte(s, next, 96) } else { tick }), (if al_truthy(&(tick_p)) { dollar } else { bytes_find_byte(s, next, 36) }), acc2)
    }
}

/// Extract all `xa-std-*` definition names from parsed stdlib forms.
pub fn xat_std_def_names(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        if (pairp(f) && pairp(tail(f)) && symbolp(head(f)) && al_truthy(&(xat_is_defun_head(head(f))))) {
            let hsym = xat_def_hdr_sym(nth(1, f));
            if ((!hsym.is_none()) && al_truthy(&(xat_startswith(hsym.to_string(), "xa-std-")))) {
                xat_std_def_names(tail(forms), cons(hsym.to_string(), acc))
            } else {
                xat_std_def_names(tail(forms), acc)
            }
        } else {
            xat_std_def_names(tail(forms), acc)
        }
    }
}

/// Find the first name absent from the indexed side of the embedded-stdlib parity check.
// local
fn xat_first_missing(xs: Vec<String>, ys: HashMap<String, bool>) -> Option<String> {
    if xs.is_none() {
        None
    } else if (!ys.contains_key(head(xs))) {
        head(xs)
    } else {
        xat_first_missing(tail(xs), ys)
    }
}

/// Verify `src/xa_stdlib.aln` and the decoded chunks in `src/xa_stdlib_embed.aln` define the exact same `xa-std-*` set.
/// Accepts a single-def layout (`xa-std-embedded-chunks` / `xa-std-pvec-chunks`) or a multi-def split where
/// the chunk strings are spread across any set of defs whose names start with those prefixes.
// !caps: !fs-ro
pub fn xat_check_std_embed_parity(dir: Val) -> Val {
    let src_forms = xa_std_parse_lisp(read_file(xat_path_join(dir, "xa_stdlib.aln")));
    let emb_forms = xa_std_parse_lisp(read_file(xat_path_join(dir, "xa_stdlib_embed.aln")));
    let c1s = xat_find_def_forms_by_prefix(emb_forms, "xa-std-embedded-chunks", None);
    let c2s = xat_find_def_forms_by_prefix(emb_forms, "xa-std-pvec-chunks", None);
    if (c1s.is_none() || c2s.is_none()) {
        "Phase 0 embedded-stdlib parity: chunk defs not found"
    } else {
        let raw = string_join(reverse(xat_collect_strs_forms(c2s, xat_collect_strs_forms(c1s, None))), "");
        let dec = xat_decode_emb(raw, 0, raw.len(), bytes_find_byte(raw, 0, 96), bytes_find_byte(raw, 0, 36), None);
        let en = xat_std_def_names(xa_std_parse_lisp(dec), None);
        let sn = xat_std_def_names(src_forms, None);
        let m1 = xat_first_missing(en, xat_map_put_list(HashMap::new(), sn));
        let m2 = (if m1.is_none() { xat_first_missing(sn, xat_map_put_list(HashMap::new(), en)) } else { None });
        if al_truthy(&(m1)) {
            concat("Phase 0 embedded-stdlib parity: ", m1, " is in xa_stdlib_embed.aln but missing from xa_stdlib.aln")
        } else if al_truthy(&(m2)) {
            concat("Phase 0 embedded-stdlib parity: ", m2, " is in xa_stdlib.aln but missing from xa_stdlib_embed.aln")
        } else {
            None
        }
    }
}

/// Check whether assembled compiler forms contain any `defmacro` requiring pre-expansion before auditing.
pub fn xat_forms_has_defmacro(forms: Val) -> Val {
    if forms.is_none() {
        None
    } else if (pairp(head(forms)) &&
        symbolp(head(head(forms))) &&
        (string_downcase(head(head(forms)).to_string()) == "defmacro")) {
        true
    } else {
        xat_forms_has_defmacro(tail(forms))
    }
}

/// Verify every `defmacro` in the compiler source obeys the `xa-` namespace prefix.
pub fn xat_check_defmacro_ns(forms: Val) -> Val {
    if forms.is_none() {
        None
    } else if (pairp(head(forms)) &&
        symbolp(head(head(forms))) &&
        (string_downcase(head(head(forms)).to_string()) == "defmacro") &&
        pairp(tail(head(forms))) &&
        symbolp(head(tail(head(forms))))) {
        let nm = string_downcase(head(tail(head(forms))).to_string());
        if al_truthy(&(xat_startswith(nm, "xa-"))) {
            xat_check_defmacro_ns(tail(forms))
        } else {
            nm
        }
    } else {
        xat_check_defmacro_ns(tail(forms))
    }
}

/// Report whether any expected audit finding is absent from an issue list, so a selfcheck can demand several at once.
// local
fn xat_missing_any(xs: Val, names: Val) -> Val {
    if names.is_none() {
        None
    } else if (member(head(names), xs)).is_none() {
        true
    } else {
        xat_missing_any(xs, tail(names))
    }
}

/// Collect a selfcheck fixture's def names (arity table discarded) for namespace and duplicate-name audits.
// local
fn xat_sc_names(forms: Val) -> Val {
    let (_ar, names) = xat_collect_arities_loop(forms, HashMap::new(), None, HashMap::new());
    names
}

/// Statically audit a selfcheck fixture against its own arity table and return the issue list.
// local
fn xat_sc_audit(forms: Val) -> Val {
    let (ar, _names) = xat_collect_arities_loop(forms, HashMap::new(), None, HashMap::new());
    xat_static_audit(forms, ar)
}

/// Parse a known-good auditor fixture and return `(values err arities names tnames)`, where err tags the first
/// false static, non-tail, or namespace finding (nil when the fixture audits clean).
// local
fn xat_sc_positive(tag: Val, src: Val) -> Val {
    let forms = xa_std_parse_lisp(src);
    let tnames = xat_collect_type_names_loop(forms, None);
    let tdecls = xat_map_put_list(HashMap::new(), tnames);
    let (ar, names) = xat_collect_arities_loop(forms, HashMap::new(), None, tdecls);
    let iss = xat_static_audit(forms, ar);
    let tr = xat_audit_tail_rec(forms);
    let ns = xat_append_list(xat_check_ns_loop(names, None), xat_check_type_ns_loop(tnames, None));
    ((if (!iss.is_none()) { concat(tag, " static issues: ", string_join(iss, ", ")) } else { (if (!tr.is_none()) { concat(tag, " false non-tail: ", head(tr)) } else { (if (!ns.is_none()) { concat(tag, " false ns: ", head(ns)) } else { None }) }) }), ar, names, tnames)
}

/// Verify Phase 0 auditor handles Wave 1+2 syntax (generic defs, type aliases, generic structs, typed let/let*/lambda) while still catching real bugs.
pub fn xat_phase0_wave12_selfcheck() -> Val {
    let ok_src = concat("(type xa-Score i64)\n", "(type (xa-Tbl v) (map str v))\n", "(struct (xa-box a) (val a))\n", "(struct xa-sbox (val xa-Score))\n", "(struct xa-ubox (v !vec))\n", "(def (xa-w2-id a) ((x a)) -> a x)\n", "(def- (xa-w2-swap a b) ((p (pair a b))) -> (pair b a) (cons (cdr p) (car p)))\n", "(def (xa-w2-mk a) ((x a)) -> (xa-box a) (make-xa-box x))\n", "(def xa-w2-use ((xs (vec i64)) (u !vec)) -> i64\n", "  (let (((v (!vec i64)) xs)\n", "        ((sb xa-sbox) (make-xa-sbox 1))\n", "        ((ub xa-ubox) (make-xa-ubox u))\n", "        ((f (fn (i64) i64)) (lambda ((k i64)) -> i64 (+ k 1))))\n", "    (let* (((n i64) (vec-len v))\n", "           ((m (!map str i64)) (put (map) \"n\" (funcall f n))))\n", "      (xa-w2-id (+ (xa-sbox-val sb) (+ (vec-len (xa-ubox-v ub)) (get m \"n\")))))))\n");
    let bad_ns_forms = xa_std_parse_lisp("(type BadAlias i64)\n(type (BadGen v) (map str v))\n(type make-xa-bad i64)\n(def (bad-fn a) ((x a)) -> a x)\n");
    let bad_imp_forms = xa_std_parse_lisp("(def xa-imp-p (x . y) x)\n(def xa-imp-l (x) (let ((a 1) . b) a))\n(def xa-imp-b (x) 1 . 2)\n");
    let btr = xat_audit_tail_rec(xa_std_parse_lisp("(def (xa-bad-rec a) ((x a)) -> a (+ 1 (xa-bad-rec x)))\n"));
    let bns = xat_append_list(xat_check_ns_loop(xat_sc_names(bad_ns_forms), None), xat_check_type_ns_loop(xat_collect_type_names_loop(bad_ns_forms, None), None));
    let bvar = xat_sc_audit(xa_std_parse_lisp("(type xa-Env (map str i64))\n(def (xa-bad-var a) ((x a)) -> a (xa-Env y))\n"));
    let blet = xat_sc_audit(xa_std_parse_lisp("(def xa-bad-let () (let (((123 i64) 1)) 1))\n(def xa-empty-let () (let))\n(def xa-nob-let () (let ((a 1))))\n"));
    let btp = xat_static_audit(xa_std_parse_lisp("(type (xa-dup-tp a a) (pair a a))\n(def (xa-bad-tp t) ((x i64)) x)\n"), HashMap::new());
    let bimp = xat_sc_audit(bad_imp_forms);
    let bimp_tr = xat_audit_tail_rec(bad_imp_forms);
    let bdup = xat_find_dup_names_loop(xat_sc_names(xa_std_parse_lisp("(def (xa-dup a) ((x a)) -> a x)\n(def xa-dup (x) x)\n")), HashMap::new(), None);
    let bdupts = xat_find_dup_names_loop(xat_collect_type_names_loop(xa_std_parse_lisp("(type xa-ts i64)\n(struct xa-ts (a i64))\n"), None), HashMap::new(), None);
    let tool_scan = xat_scan_file_defuns("(def (xa-coll a) ((x a)) -> a x)\n", "t.aln", HashMap::new());
    let (ok_err, _ar, ok_names, ok_tnames) = xat_sc_positive("positive", ok_src);
    let ok_dup = xat_find_dup_names_loop(ok_names, HashMap::new(), None);
    let ok_tdup = xat_find_dup_names_loop(ok_tnames, HashMap::new(), None);
    if al_truthy(&(ok_err)) {
        ok_err
    } else if (!ok_dup.is_none()) {
        concat("positive false dup: ", head(ok_dup))
    } else if (!ok_tdup.is_none()) {
        concat("positive false type dup: ", head(ok_tdup))
    } else if (member("xa-bad-rec", btr)).is_none() {
        "missed non-tail self-rec in generic def"
    } else if al_truthy(&(xat_missing_any(bns, vec!["bad-fn", "badalias", "badgen", "make-xa-bad"]))) {
        "missed namespace violation on generic def or type alias"
    } else if al_truthy(&(xat_missing_any(bvar, vec!["xa-bad-var:unknown:xa-env", "xa-bad-var:unbound:y"]))) {
        "missed unknown type-alias call or unbound runtime var"
    } else if al_truthy(&(xat_missing_any(blet, vec!["xa-bad-let:bad_let", "xa-empty-let:bad_let", "xa-nob-let:bad_let"]))) {
        "missed malformed/empty let binding"
    } else if al_truthy(&(xat_missing_any(btp, vec!["type:bad_decl", "def:bad_hdr"]))) {
        "missed duplicate/reserved type parameter"
    } else if (al_truthy(&(xat_missing_any(bimp, vec!["xa-imp-p:bad_params", "xa-imp-l:bad_let", "xa-imp-b:bad_body"]))) ||
        (!bimp_tr.is_none())) {
        "improper list audit mismatch"
    } else if (member("xa-dup", bdup)).is_none() {
        "missed duplicate def across generic/plain headers"
    } else if (member("xa-ts", bdupts)).is_none() {
        "missed type vs struct name collision"
    } else if tool_scan.contains_key("xa-coll").is_none() {
        "missed generic def in tools collision scanner"
    } else {
        None
    }
}

